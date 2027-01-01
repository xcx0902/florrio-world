#include "app/session.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/overload.hpp"
#include "core/text.hpp"
#include "wire/projection.hpp"
#include "wire/identity.hpp"
#include "wire/localized_chat.hpp"
#include "wire/reader.hpp"
#include "wire/social.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <limits>
#include <sstream>
#include <string_view>
#include <variant>

namespace florr::app {
enum class ChatChannel : std::uint32_t {
  local = 0,
  squad = 1,
  guild = 2,
  whisper = 3,
  map = 4,
  global = 5,
};

using wire::localized_notice;

namespace {
bool is_zh_language(std::string_view lang) {
  return lang.starts_with("zh");
}
}  // namespace
namespace {
// Local server policy. These bounds are independent of unverified official
// level/range thresholds.
constexpr double nearby_radius = 2500;
constexpr auto invitation_lifetime = std::chrono::seconds(60);
constexpr std::array<std::uint8_t, 3> squad_notice_color{255, 148, 201};
constexpr std::array<std::uint8_t, 3> squad_error_color{255, 210, 120};

std::string squad_join_request_sent_text(std::string_view language, std::string_view target) {
  if (language == "zh_CN") return "你申请加入" + std::string(target) + "的小队。";
  if (language == "zh_TW") return "你申請加入" + std::string(target) + "的小隊。";
  if (language == "ja_JP") return std::string(target) + "のスクワッドに参加申請しました。";
  if (language == "pt_BR") return "Você pediu para entrar no time de " + std::string(target) + ".";
  if (language == "ru_RU") {
    return "Вы отправили запрос на вступление в команду игрока " + std::string(target) + ".";
  }
  if (language == "vi_VN") return "Bạn đã xin vào đội của " + std::string(target) + ".";
  return "You requested to join " + std::string(target) + "'s squad.";
}

std::string squad_join_request_received_text(std::string_view language, std::string_view sender) {
  if (language == "zh_CN") return std::string(sender) + "申请加入你的小队。";
  if (language == "zh_TW") return std::string(sender) + "申請加入你的小隊。";
  if (language == "ja_JP") return std::string(sender) + "がスクワッドへの参加を申請しています。";
  if (language == "pt_BR") return std::string(sender) + " pediu para entrar no seu time.";
  if (language == "ru_RU") return std::string(sender) + " просит принять в вашу команду.";
  if (language == "vi_VN") return std::string(sender) + " xin vào đội của bạn.";
  return std::string(sender) + " requested to join your squad.";
}

std::string squad_merge_request_sent_text(std::string_view language, std::string_view target,
                                          std::size_t sender_size, std::size_t target_size) {
  const auto sizes = std::to_string(sender_size) + "+" + std::to_string(target_size);
  if (language == "zh_CN") return "你申请与" + std::string(target) + "的小队合并（" + sizes + "）。";
  if (language == "zh_TW") return "你申請與" + std::string(target) + "的小隊合併（" + sizes + "）。";
  if (language == "ja_JP") {
    return std::string(target) + "のスクワッドに統合を申請しました（" + sizes + "）。";
  }
  if (language == "pt_BR") {
    return "Você pediu para mesclar times com " + std::string(target) + " (" + sizes + ").";
  }
  if (language == "ru_RU") {
    return "Вы отправили запрос на объединение команд с " + std::string(target) + " (" + sizes + ").";
  }
  if (language == "vi_VN") {
    return "Bạn đã xin gộp đội với " + std::string(target) + " (" + sizes + ").";
  }
  return "You requested to merge squads with " + std::string(target) + " (" + sizes + ").";
}

std::string squad_merge_request_received_text(std::string_view language, std::string_view sender,
                                              std::size_t sender_size, std::size_t target_size) {
  const auto sizes = std::to_string(sender_size) + "+" + std::to_string(target_size);
  if (language == "zh_CN") return std::string(sender) + "申请合并小队（" + sizes + "）。";
  if (language == "zh_TW") return std::string(sender) + "申請合併小隊（" + sizes + "）。";
  if (language == "ja_JP") {
    return std::string(sender) + "がスクワッドの統合を申請しています（" + sizes + "）。";
  }
  if (language == "pt_BR") {
    return std::string(sender) + " pediu para mesclar os times (" + sizes + ").";
  }
  if (language == "ru_RU") {
    return std::string(sender) + " предлагает объединить команды (" + sizes + ").";
  }
  if (language == "vi_VN") {
    return std::string(sender) + " xin gộp đội (" + sizes + ").";
  }
  return std::string(sender) + " requested to merge squads (" + sizes + ").";
}

std::string squad_merge_overflow_text(std::string_view language, std::size_t first_size,
                                      std::size_t second_size, std::size_t capacity) {
  const auto sum = std::to_string(first_size) + "+" + std::to_string(second_size) + "=" +
                   std::to_string(first_size + second_size);
  const auto cap = std::to_string(capacity);
  if (language == "zh_CN") {
    return "无法合并小队：合并后总人数（" + sum + "）超过上限 " + cap + " 人。";
  }
  if (language == "zh_TW") {
    return "無法合併小隊：合併後總人數（" + sum + "）超過上限 " + cap + " 人。";
  }
  if (language == "ja_JP") {
    return "スクワッドを統合できません：合計人数（" + sum + "）が上限の" + cap + "人を超えます。";
  }
  if (language == "pt_BR") {
    return "Não é possível mesclar os times: o total (" + sum + ") excede o limite de " + cap + ".";
  }
  if (language == "ru_RU") {
    return "Невозможно объединить команды: всего участников (" + sum + ") больше лимита " + cap + ".";
  }
  if (language == "vi_VN") {
    return "Không thể gộp đội: tổng số thành viên (" + sum + ") vượt quá giới hạn " + cap + ".";
  }
  return "Cannot merge squads: combined size (" + sum + ") exceeds the maximum of " + cap + ".";
}

std::string_view trim(std::string_view value) {
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string_view::npos) return {};
  const auto last = value.find_last_not_of(" \t\r\n");
  return value.substr(first, last - first + 1);
}
struct ChatPost {
  std::string message;
  ChatChannel channel;
  std::string target;
};
struct GuildCreate { std::string name, tag; };
struct GuildInvite { std::string target; };
struct GuildTransfer { std::string target; };
struct GuildMotd { std::string text; };
struct GuildKick { std::string target; };
struct GuildAccept {};
struct GuildLeave {};
struct SquadInviteRequest { std::string target; };
struct SquadAccept {};
struct SquadIgnore {};
struct SquadLeave {};
using SocialRequest =
    std::variant<ChatPost, GuildCreate, GuildInvite, GuildTransfer, GuildMotd, GuildKick,
                 GuildAccept, GuildLeave, SquadInviteRequest, SquadAccept, SquadIgnore, SquadLeave>;

std::optional<SocialRequest> decode_social(std::uint32_t code,
                                           std::span<const std::uint8_t> payload) {
  namespace client = wire::protocol::client_command;
  wire::Reader reader(payload);
  const auto request = [&]() -> std::optional<SocialRequest> {
    switch (code) {
      case client::chat:
        return ChatPost{reader.cstring(), static_cast<ChatChannel>(reader.varuint()), reader.cstring()};
      case client::guild_create: return GuildCreate{reader.cstring(), reader.cstring()};
      case client::guild_invite: return GuildInvite{reader.cstring()};
      case client::guild_transfer: return GuildTransfer{reader.cstring()};
      case client::guild_motd: return GuildMotd{reader.cstring()};
      case client::guild_kick: return GuildKick{reader.cstring()};
      case client::guild_accept: return GuildAccept{};
      case client::guild_leave: return GuildLeave{};
      case client::squad_invite: return SquadInviteRequest{reader.cstring()};
      case client::squad_accept: return SquadAccept{};
      case client::squad_ignore: return SquadIgnore{};
      case client::squad_leave: return SquadLeave{};
      default: return std::nullopt;
    }
  }();
  if (request && !reader.empty()) throw std::runtime_error("Trailing social request fields");
  return request;
}
core::Vec2 social_position(const LogicalSession& state) {
  if (state.world) {
    if (const auto* player = published_world(state)->players().find_account(state.active_account())) {
      if (const auto* body = published_world(state)->bodies().find(player->body)) return body->position;
    }
  }
  return {state.entity_x, state.entity_y};
}
bool nearby(const LogicalSession& first, const LogicalSession& second) {
  return first.world == second.world &&
         (social_position(first) - social_position(second)).squared_length() <=
             nearby_radius * nearby_radius;
}
bool squads_allowed(world::WorldRead world) {
  return world && world->map().map_id() != "hel" && world->map().map_id() != "rift";
}
std::string display_name(const LogicalSession& state) {
  return state.name.empty() ? "Guest" : state.name;
}
std::uint32_t social_id(std::string_view digest) {
  std::uint32_t value{};
  std::from_chars(digest.data(), digest.data() + std::min<std::size_t>(digest.size(), 8),
                  value, 16);
  return value && value != view_handle ? value : 1;
}
enum class GuildAction { other, create, invite };

std::string_view guild_error(GuildAction command, store::SocialError error) {
  using Error = store::SocialError;
  switch (error) {
    case Error::must_be_leader:
    case Error::must_be_leader_or_officer:
      return command == GuildAction::invite ? "Chat/CommandError/MustBeLeaderToInvite"
                                            : "Chat/CommandError/MustBeLeaderToDoThat";
    case Error::already_in_guild:
      return command == GuildAction::invite ? "Chat/CommandError/PlayerAlreadyInGuild"
                                            : "Chat/CommandError/AlreadyInGuild";
    case Error::name_required:
      return command == GuildAction::create ? "Chat/CommandError/MustHaveNameToCreateGuild"
                                            : "Chat/CommandError/MustHaveNameToJoinGuild";
    case Error::leader_cannot_leave: return "Chat/CommandError/CannotLeaveGuildAsLeader";
    case Error::not_in_guild: return "Chat/CommandError/NotInGuild";
    case Error::invalid_guild_name: return "Chat/CommandError/InvalidGuildName";
    case Error::invalid_guild_tag: return "Chat/CommandError/InvalidGuildTag";
    case Error::guild_tag_taken: return "Chat/CommandError/GuildTagAlreadyInUse";
    case Error::guild_full: return "Chat/CommandError/GuildFull";
    case Error::pending_guild_invite: return "Chat/CommandError/PlayerHasPendingGuildInvite";
    case Error::guild_invite_expired: return "Chat/CommandError/GuildInviteExpired";
    case Error::target_not_found:
    case Error::target_not_in_guild: return "Chat/CommandError/TargetNotFound";
    default:
      return command == GuildAction::create ? "Chat/CommandError/GuildCreateFailed"
                                            : "Chat/CommandError/InternalError";
  }
}
}  // namespace

std::shared_ptr<LogicalSession> Sessions::online(const std::string& identity) const {
  const auto found = by_identity_.find(identity);
  if (found == by_identity_.end()) return {};
  auto state = found->second.lock();
  return state && !state->connections.empty() ? state : nullptr;
}
std::shared_ptr<LogicalSession> Sessions::present(const std::string& identity) const {
  const auto found = by_identity_.find(identity);
  if (found == by_identity_.end()) return {};
  auto state = found->second.lock();
  if (!state || !state->world) return {};
  if (!state->connections.empty()) return state;
  return std::chrono::steady_clock::now() - state->last_seen < limits::session_expiry
             ? state
             : nullptr;
}
world::WorldInstance* Sessions::social_world(const LogicalSession& state) const {
  return router_ ? router_->world_for(state.account) : state.world;
}
world::WorldInstance* Sessions::squad_scope(world::WorldInstance* instance) const {
  return router_ ? router_->exterior_world(instance) : instance;
}
bool Sessions::allow_split_squads() const {
  return guests_.cached_world_settings().value->gameplay_tuning.allow_split_squads;
}
bool Sessions::split_single_squad_slot() const {
  return guests_.cached_world_settings().value->gameplay_tuning.split_single_squad_slot;
}
std::size_t Sessions::squad_member_slots(const std::string& identity) const {
  if (split_single_squad_slot()) return 1;
  if (const auto player = present(identity); player && player->is_split()) {
    return std::max<std::size_t>(1, player->split_parts.size());
  }
  return 1;
}
std::size_t Sessions::squad_total_slots(const Squad& squad) const {
  if (split_single_squad_slot()) return squad.members.size();
  std::size_t total{};
  for (const auto& identity : squad.members) {
    total += squad_member_slots(identity);
  }
  return total;
}
bool Sessions::squad_eligible(const LogicalSession& state) const {
  const auto* world = social_world(state);
  return (!state.is_split() || allow_split_squads()) && state.playing && world &&
         squads_allowed(read_world(world));
}
void Sessions::reconcile_squads() {
  const bool allow_split = allow_split_squads();
  std::vector<std::string> departed;
  for (const auto& [identity, id] : squad_members_) {
    const auto player = present(identity);
    if (!player || (!allow_split && player->is_split())) {
      departed.push_back(identity);
      continue;
    }
    auto* world = social_world(*player);
    if (squad_scope(world) != squads_.at(id).scope || !squads_allowed(read_world(world)) ||
        squads_.at(id).members.size() < 2) {
      departed.push_back(identity);
    }
  }
  for (const auto& identity : departed) leave_squad(identity);
  if (allow_split && !split_single_squad_slot()) {
    std::vector<std::string> overflowed;
    for (const auto& [id, squad] : squads_) {
      (void)id;
      auto total = squad_total_slots(squad);
      if (total <= wire::limits::squad_capacity) continue;
      for (auto it = squad.members.rbegin();
           it != squad.members.rend() && total > wire::limits::squad_capacity; ++it) {
        const auto cost = squad_member_slots(*it);
        if (cost > 1) {
          overflowed.push_back(*it);
          total = total > cost ? total - cost : 0;
        }
      }
      for (auto it = squad.members.rbegin();
           it != squad.members.rend() && total > wire::limits::squad_capacity; ++it) {
        if (std::ranges::find(overflowed, *it) != overflowed.end()) continue;
        const auto cost = squad_member_slots(*it);
        overflowed.push_back(*it);
        total = total > cost ? total - cost : 0;
      }
    }
    for (const auto& identity : overflowed) leave_squad(identity);
  }
  const auto now = std::chrono::steady_clock::now();
  std::erase_if(squad_invites_, [&](const auto& entry) {
    if (entry.second.expires <= now) return true;
    if (entry.second.squad && !squads_.contains(entry.second.squad)) return true;
    const auto recipient = present(entry.first);
    const auto inviter = present(entry.second.inviter);
    if (!recipient || !inviter || (!allow_split && (recipient->is_split() || inviter->is_split()))) {
      return true;
    }
    auto* recipient_world = social_world(*recipient);
    auto* inviter_world = social_world(*inviter);
    return !squads_allowed(read_world(recipient_world)) ||
           !squads_allowed(read_world(inviter_world)) ||
           squad_scope(inviter_world) != entry.second.scope ||
           squad_scope(recipient_world) != entry.second.scope;
  });
}
std::vector<std::string> Sessions::squad_roster(const LogicalSession& state) const {
  if (!squads_allowed(read_world(social_world(state)))) return {};
  const auto membership = squad_members_.find(state.identity);
  if (membership == squad_members_.end()) return {};
  const auto& squad = squads_.at(membership->second);
  if (squad_scope(social_world(state)) != squad.scope) return {};
  return squad.members;
}
std::vector<core::AccountId> Sessions::squad_map_members(const LogicalSession& state) const {
  std::vector<core::AccountId> result;
  if (!state.playing || !state.world) return result;
  std::size_t teammates{};
  for (const auto& identity : squad_roster(state)) {
    if (identity != state.identity && teammates++ == wire::limits::squad_capacity) break;
    const auto player = present(identity);
    if (player && player->playing && social_world(*player) == state.world)
      result.push_back(player->account);
  }
  std::sort(result.begin(), result.end());
  return result;
}
std::vector<core::AccountId> Sessions::reward_squad(core::AccountId account) const {
  const auto identity = known_accounts_.find(account);
  if (identity == known_accounts_.end()) return {};
  const auto player = present(identity->second);
  if (!player || !player->playing || !player->world ||
      !squads_allowed(read_world(social_world(*player)))) return {};
  const auto membership = squad_members_.find(identity->second);
  if (membership == squad_members_.end()) return {};
  const auto* current_world = social_world(*player);
  std::vector<core::AccountId> result;
  for (const auto& member : squads_.at(membership->second).members) {
    const auto candidate = present(member);
    if (!candidate || !candidate->playing ||
        !squads_allowed(read_world(social_world(*candidate)))) continue;
    const auto* candidate_world = social_world(*candidate);
    if (candidate_world == current_world) result.push_back(candidate->account);
  }
  std::sort(result.begin(), result.end());
  result.erase(std::unique(result.begin(), result.end()), result.end());
  return result;
}
struct GuildRoster {
  struct Member {
    std::string name, public_id, guild_id;
    core::AccountId account;
    core::WorldInstanceId world;
    std::uint32_t member_social_id{};
    std::uint16_t map{};
    bool officer{};
    bool guild_leader{};
    bool sub_guild{};
    std::size_t group_order{};
    bool operator==(const Member&) const = default;
  };
  std::string id, name, tag, motd, leader;
  std::vector<Member> members;
  std::vector<std::string> own_officers;
  std::vector<std::uint64_t> page_hashes;
  std::map<core::WorldInstanceId, std::vector<core::AccountId>> playing;
  std::map<std::string, store::GuildSquadRule> alliance_squad_rules;
  bool operator==(const GuildRoster&) const = default;

  [[nodiscard]] bool is_own_officer(const std::string& public_id) const {
    return std::binary_search(own_officers.begin(), own_officers.end(), public_id);
  }

  [[nodiscard]] bool allows_incoming_squad_from(const std::string& target_guild_id,
                                                const std::string& inviter_guild_id) const {
    if (target_guild_id.empty() || target_guild_id == inviter_guild_id) return true;
    const auto it = alliance_squad_rules.find(target_guild_id);
    if (it == alliance_squad_rules.end()) return true;
    if (it->second.policy == store::GuildSquadPolicy::open) return true;
    if (it->second.policy == store::GuildSquadPolicy::outbound_only) return false;
    if (it->second.policy == store::GuildSquadPolicy::blacklist) {
      if (inviter_guild_id.empty()) return true;
      return std::find(it->second.blacklist_ids.begin(), it->second.blacklist_ids.end(),
                       inviter_guild_id) == it->second.blacklist_ids.end();
    }
    if (inviter_guild_id.empty()) return false;
    return std::find(it->second.whitelist_ids.begin(), it->second.whitelist_ids.end(),
                     inviter_guild_id) != it->second.whitelist_ids.end();
  }
};

const std::shared_ptr<const GuildRoster>& Sessions::guild_roster(const store::Guild& guild) {
  auto& cached = publication_guilds_[&guild];
  if (cached) return cached;
  auto roster = std::make_shared<GuildRoster>();
  roster->id = guild.id;
  roster->name = guild.name;
  roster->tag = guild.display_tag();
  roster->motd = guild.motd;
  roster->leader =
      !guild.leader_public_id.empty() ? guild.leader_public_id : store::public_account_id(guild.leader);
  roster->alliance_squad_rules = guild.alliance_squad_rules;
  const auto& source_members = guild.roster_members();
  roster->members.reserve(source_members.size());
  for (const auto& member : source_members) {
    const auto player = present(member.account);
    const auto* world = player ? social_world(*player) : nullptr;
    auto& entry = roster->members.emplace_back();
    entry.name = member.sub_guild && !member.guild_tag.empty()
                     ? (member.name + " (" + member.guild_tag + ")")
                     : member.name;
    entry.public_id = player                  ? player->public_id
                      : !member.public_id.empty() ? member.public_id
                                                  : store::public_account_id(member.account);
    entry.member_social_id = social_id(entry.public_id);
    entry.guild_id = member.guild_id.empty() ? guild.id : member.guild_id;
    entry.guild_leader = member.guild_leader || (!member.sub_guild && member.account == guild.leader);
    entry.officer = member.officer && !entry.guild_leader;
    entry.sub_guild = member.sub_guild;
    entry.group_order = 0;
    if (entry.officer && entry.guild_id == guild.id) {
      roster->own_officers.push_back(entry.public_id);
    }
    if (player) entry.account = player->account;
    if (world) {
      const auto view = read_world(world);
      entry.world = view->id();
      entry.map = wire::map_resource_kind(view->map().map_id());
      if (player->playing) roster->playing[entry.world].push_back(player->account);
    }
  }
  std::sort(roster->own_officers.begin(), roster->own_officers.end());
  // Sort the alliance roster from the viewer's guild perspective:
  //   0: Main guild leader (always first)
  //   1: Affiliated sub-guild leaders
  //   2: Viewer's own current guild online officers
  //   3: Viewer's own current guild offline officers
  //   4: All other online members (including other guilds' officers), by name
  //   5: All other offline members (including other guilds' officers), by name
  const auto tier_of = [&](const GuildRoster::Member& member) -> std::size_t {
    if (member.guild_leader) return member.sub_guild ? 1 : 0;
    if (member.officer && member.guild_id == guild.id) return member.account.valid() ? 2 : 3;
    return member.account.valid() ? 4 : 5;
  };
  const auto compare_ascii_nocase = [](std::string_view a, std::string_view b) -> int {
    const auto len = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < len; ++i) {
      auto ca = static_cast<unsigned char>(a[i]);
      auto cb = static_cast<unsigned char>(b[i]);
      if (ca >= 'A' && ca <= 'Z') ca = static_cast<unsigned char>(ca - 'A' + 'a');
      if (cb >= 'A' && cb <= 'Z') cb = static_cast<unsigned char>(cb - 'A' + 'a');
      if (ca != cb) return ca < cb ? -1 : 1;
    }
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    return 0;
  };
  std::sort(roster->members.begin(), roster->members.end(),
            [&](const auto& first, const auto& second) {
              const auto ta = tier_of(first);
              const auto tb = tier_of(second);
              if (ta != tb) return ta < tb;
              if (const int cmp = compare_ascii_nocase(first.name, second.name); cmp != 0) {
                return cmp < 0;
              }
              if (first.name != second.name) return first.name < second.name;
              return first.public_id < second.public_id;
            });
  for (auto& [world, accounts] : roster->playing) std::sort(accounts.begin(), accounts.end());
  const auto hash_bytes = [](std::uint64_t& h, std::string_view s) {
    for (const unsigned char ch : s) {
      h ^= ch;
      h *= 1099511628211ull;
    }
    h ^= 0xffu;
    h *= 1099511628211ull;
  };
  const auto total = roster->members.size();
  const auto page_count =
      std::max<std::size_t>(1, (total + wire::limits::guild_capacity - 1) / wire::limits::guild_capacity);
  roster->page_hashes.resize(page_count);
  for (std::size_t p = 0; p < page_count; ++p) {
    std::uint64_t h = 14695981039346656037ull;
    const auto start = p * wire::limits::guild_capacity;
    const auto end = std::min(total, start + wire::limits::guild_capacity);
    for (std::size_t i = start; i < end; ++i) {
      const auto& m = roster->members[i];
      hash_bytes(h, m.name);
      hash_bytes(h, m.public_id);
      h ^= static_cast<std::uint64_t>(m.map);
      h *= 1099511628211ull;
    }
    roster->page_hashes[p] = h;
  }
  cached = std::move(roster);
  return cached;
}

std::vector<core::AccountId> Sessions::guild_map_members(const LogicalSession& state,
                                                        const store::Guild* guild) {
  if (!state.playing || !state.world || !guild) return {};
  const auto& roster = guild_roster(*guild);
  const auto world_id = state.world->id();
  const auto total = roster->members.size();
  if (total <= wire::limits::guild_capacity) {
    const auto found = roster->playing.find(world_id);
    return found == roster->playing.end() ? std::vector<core::AccountId>{} : found->second;
  }
  // Only project minimap flowers for members on the viewer's current guild page
  // (max 100 slots in Component 22), avoiding phantom off-page player entities
  // on 100-200 member guild alliances.
  const auto page_count = std::max<std::size_t>(
      1, (total + wire::limits::guild_capacity - 1) / wire::limits::guild_capacity);
  const auto page = std::min(state.guild_page, page_count - 1);
  const auto start = page * wire::limits::guild_capacity;
  const auto end = std::min(total, start + wire::limits::guild_capacity);
  const auto found = roster->playing.find(world_id);
  if (found == roster->playing.end() || found->second.empty()) return {};
  const auto& world_playing = found->second;
  std::vector<core::AccountId> result;
  result.reserve(std::min(end - start, world_playing.size()));
  for (std::size_t i = start; i < end; ++i) {
    const auto account = roster->members[i].account;
    if (account.valid() &&
        std::binary_search(world_playing.begin(), world_playing.end(), account)) {
      result.push_back(account);
    }
  }
  std::sort(result.begin(), result.end());
  return result;
}
std::optional<std::string> Sessions::social_target(std::string_view target) const {
  target = trim(target);
  if (!target.empty() && target.front() == '@') target.remove_prefix(1);
  if (target.empty()) return std::nullopt;
  if (target.size() == 64) {
    if (const auto account = guests_.account_by_public_id(std::string(target))) return account;
  }
  if (auto exact = guests_.account_by_name(std::string(target))) {
    return exact;
  }
  // Guild roster displays affiliated sub-guild members as "Name (SubGuildTag)".
  // Native client Guild panel Squad invite (f3807 -> f1591) sends that displayed
  // string directly as the target, so accept a verified " (SubGuildTag)" or " (SubGuildName)" suffix.
  if (target.size() >= 4 && target.back() == ')') {
    std::size_t search_end = target.size() - 1;
    while (search_end > 0) {
      const auto open = target.rfind(" (", search_end - 1);
      if (open == std::string_view::npos || open == 0) break;
      const auto raw_name = trim(target.substr(0, open));
      const auto guild_hint = target.substr(open + 2, target.size() - open - 3);
      if (!raw_name.empty() && !guild_hint.empty()) {
        if (auto account = guests_.account_by_name(std::string(raw_name))) {
          if (const auto guild = guests_.guild(*account);
              guild && !guild->parent_guild_id.empty() &&
              (guild->tag == guild_hint || guild->name == guild_hint)) {
            return account;
          }
        }
      }
      search_end = open;
    }
  }
  return std::nullopt;
}
void Sessions::queue_social(LogicalSession& state, Bytes command, std::uint32_t copies) {
  if (!copies) return;
  std::size_t bytes = command.size();
  for (const auto& queued : state.social_outbox) bytes += queued.command.size();
  while (!state.social_outbox.empty() &&
         (state.social_outbox.size() >= limits::maximum_social_outbox_frames ||
          bytes > limits::maximum_social_outbox_bytes)) {
    bytes -= state.social_outbox.front().command.size();
    state.social_dropped += state.social_outbox.front().remaining;
    state.social_outbox.pop_front();
  }
  if (bytes <= limits::maximum_social_outbox_bytes) {
    state.social_outbox.push_back({std::move(command), copies});
  }
}
void Sessions::social_notice(LogicalSession& state, std::string_view message) {
  queue_social(state, wire::notice_command(message));
}

std::size_t Sessions::broadcast_notice(std::string_view message, std::array<std::uint8_t, 3> color) {
  if (!core::valid_message(message, wire::limits::maximum_chat_message_bytes,
                           wire::limits::maximum_chat_message_bytes, true) ||
      trim(message).empty()) {
    throw std::invalid_argument("Invalid system notice");
  }
  return broadcast_chat(wire::notice_command(message, color));
}

namespace {
std::size_t utf8_codepoint_length(unsigned char lead) {
  if (lead < 0x80) return 1;
  if ((lead & 0xE0) == 0xC0) return 2;
  if ((lead & 0xF0) == 0xE0) return 3;
  if ((lead & 0xF8) == 0xF0) return 4;
  return 0;
}

std::uint32_t decode_utf8_codepoint(std::string_view s, std::size_t pos, std::size_t& len) {
  len = utf8_codepoint_length(static_cast<unsigned char>(s[pos]));
  if (len == 0 || pos + len > s.size()) return 0xFFFFFFFFu;
  const auto b0 = static_cast<unsigned char>(s[pos]);
  if (len == 1) return b0;
  std::uint32_t cp = (len == 2) ? (b0 & 0x1Fu) : (len == 3) ? (b0 & 0x0Fu) : (b0 & 0x07u);
  for (std::size_t i = 1; i < len; ++i) {
    const auto bx = static_cast<unsigned char>(s[pos + i]);
    if ((bx & 0xC0) != 0x80) return 0xFFFFFFFFu;
    cp = (cp << 6) | (bx & 0x3Fu);
  }
  if ((len == 2 && cp < 0x80) || (len == 3 && cp < 0x800) || (len == 4 && cp < 0x10000) ||
      cp > 0x10FFFFu || (cp >= 0xD800u && cp <= 0xDFFFu)) {
    return 0xFFFFFFFFu;
  }
  return cp;
}

std::size_t display_width(std::uint32_t cp) {
  if ((cp >= 0x1100 && cp <= 0x115F) || (cp >= 0x2E80 && cp <= 0xA4CF) ||
      (cp >= 0xAC00 && cp <= 0xD7A3) || (cp >= 0xF900 && cp <= 0xFAFF) ||
      (cp >= 0xFE10 && cp <= 0xFE6F) || (cp >= 0xFF00 && cp <= 0xFF60) ||
      (cp >= 0xFFE0 && cp <= 0xFFE6) || (cp >= 0x1F300 && cp <= 0x1FAFF) ||
      (cp >= 0x20000 && cp <= 0x2FFFF)) {
    return 2;
  }
  return 1;
}

std::vector<std::string> wrap_notice_lines(std::string_view raw, std::size_t wrap_columns) {
  constexpr std::size_t kMaxTotalBytes = 2048;
  constexpr std::size_t kMaxLines = 16;
  if (raw.empty() || raw.size() > kMaxTotalBytes) {
    throw std::invalid_argument("Invalid system notice");
  }
  // Normalize CRLF -> LF, replace tabs with 2 spaces, and validate UTF-8 + control chars.
  std::string normalized;
  normalized.reserve(raw.size());
  for (std::size_t i = 0; i < raw.size();) {
    const unsigned char c = static_cast<unsigned char>(raw[i]);
    if (c == '\r') {
      if (i + 1 < raw.size() && raw[i + 1] == '\n') ++i;
      normalized.push_back('\n');
      ++i;
      continue;
    }
    if (c == '\n') {
      normalized.push_back('\n');
      ++i;
      continue;
    }
    if (c == '\t') {
      normalized += "  ";
      ++i;
      continue;
    }
    std::size_t len = 0;
    const auto cp = decode_utf8_codepoint(raw, i, len);
    if (cp == 0xFFFFFFFFu || cp < 0x20u || cp == 0x7Fu || (cp >= 0x80u && cp <= 0x9Fu)) {
      throw std::invalid_argument("Invalid system notice");
    }
    normalized.append(raw.data() + i, len);
    i += len;
  }
  const std::size_t cols = std::clamp<std::size_t>(wrap_columns, 16, 120);
  std::vector<std::string> out;
  std::size_t pos = 0;
  bool any_non_space = false;
  while (pos <= normalized.size()) {
    const auto nl = normalized.find('\n', pos);
    const auto para = std::string_view(normalized)
                          .substr(pos, nl == std::string_view::npos ? normalized.size() - pos
                                                                    : nl - pos);
    pos = (nl == std::string_view::npos) ? normalized.size() + 1 : nl + 1;
    // Trim trailing spaces on each paragraph line.
    std::size_t end = para.size();
    while (end > 0 && para[end - 1] == ' ') --end;
    const auto trimmed = para.substr(0, end);
    if (trimmed.empty()) {
      // Skip leading blank lines; preserve internal blank separator as a single space if room.
      if (!out.empty() && out.size() < kMaxLines) out.emplace_back(" ");
      continue;
    }
    for (char ch : trimmed) {
      if (ch != ' ') {
        any_non_space = true;
        break;
      }
    }
    // Wrap paragraph into display-width bounded lines (and <= maximum_chat_message_bytes).
    std::size_t p = 0;
    while (p < trimmed.size()) {
      if (out.size() >= kMaxLines) throw std::invalid_argument("Too many notice lines");
      std::size_t cur_w = 0;
      std::size_t cur_b = 0;
      std::size_t break_p = p;
      std::size_t last_space_p = std::string_view::npos;
      std::size_t scan = p;
      while (scan < trimmed.size()) {
        std::size_t clen = 0;
        const auto cp = decode_utf8_codepoint(trimmed, scan, clen);
        const auto cw = display_width(cp);
        if ((cur_w + cw > cols || cur_b + clen > wire::limits::maximum_chat_message_bytes) &&
            cur_b > 0) {
          break;
        }
        cur_w += cw;
        cur_b += clen;
        scan += clen;
        break_p = scan;
        if (cp == ' ' || cp == ',' || cp == '.' || cp == ';' || cp == ':' || cp == '!' ||
            cp == '?' || cp == 0xFF0C || cp == 0x3002 || cp == 0xFF01 || cp == 0xFF1F ||
            cp == 0xFF1B || cp == 0x3001) {
          last_space_p = scan;
        }
      }
      if (break_p < trimmed.size() && last_space_p != std::string_view::npos &&
          last_space_p > p && (last_space_p - p) * 2 >= (break_p - p)) {
        break_p = last_space_p;
      }
      std::string piece(trimmed.substr(p, break_p - p));
      while (!piece.empty() && piece.back() == ' ') piece.pop_back();
      if (!piece.empty()) out.push_back(std::move(piece));
      p = break_p;
      while (p < trimmed.size() && trimmed[p] == ' ') ++p;
    }
  }
  while (!out.empty() && out.back() == " ") out.pop_back();
  if (!any_non_space || out.empty()) {
    throw std::invalid_argument("Invalid system notice");
  }
  return out;
}
}  // namespace

Sessions::MultilineNoticeResult Sessions::broadcast_notice_lines(
    std::string_view message, std::array<std::uint8_t, 3> color, std::size_t wrap_columns) {
  const auto lines = wrap_notice_lines(message, wrap_columns);
  std::size_t recipients = 0;
  for (const auto& line : lines) {
    recipients = std::max(recipients, broadcast_chat(wire::notice_command(line, color)));
  }
  return {recipients, lines.size()};
}

std::size_t Sessions::broadcast_chat(const Bytes& command, std::uint32_t copies) {
  std::size_t recipients{};
  for (const auto& [identity, weak] : by_identity_) {
    if (auto state = weak.lock(); state && !state->connections.empty()) {
      queue_social(*state, command, copies);
      ++recipients;
    }
  }
  return recipients;
}

bool Sessions::set_super_craft_chat(const std::string& identity, bool enabled) {
  auto settings = guests_.social_settings(identity);
  settings.super_craft_chat = enabled;
  if (!guests_.save_social_settings(identity, settings)) {
    return false;
  }
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (auto state = found->second.lock()) {
      state->social_settings.super_craft_chat = enabled;
    }
  }
  return true;
}

Sessions::GuildUiState Sessions::guild_ui_state(const std::string& identity) const {
  GuildUiState result;
  const auto guild = guests_.guild(identity);
  if (!guild) return result;
  const auto& roster = guild->roster_members();
  const auto display_for = [](const store::GuildMember& member) {
    return member.sub_guild && !member.guild_tag.empty()
               ? (member.name + " (" + member.guild_tag + ")")
               : member.name;
  };
  result.in_guild = true;
  result.name = guild->name;
  result.tag = guild->tag;
  result.parent_guild_name = guild->parent_guild_name;
  result.parent_guild_tag = guild->parent_guild_tag;
  result.sub_guild_names = guild->sub_guild_names;
  result.total_members = roster.size();
  result.own_members = guild->members.size();
  result.page_count = std::max<std::size_t>(
      1, (result.total_members + wire::limits::guild_capacity - 1) / wire::limits::guild_capacity);
  result.is_leader = guild->leader == identity;
  for (const auto& member : roster) {
    const auto shown = display_for(member);
    const bool same_guild = member.guild_id.empty() || member.guild_id == guild->id;
    if (member.guild_leader || (!member.sub_guild && member.account == guild->leader)) {
      result.leader_names.push_back(shown);
    } else if (member.officer && same_guild) {
      result.officer_names.push_back(shown);
    }
  }
  result.member_names.reserve(guild->members.size());
  result.member_raw_names.reserve(guild->members.size());
  for (const auto& member : guild->members) {
    const auto shown = display_for(member);
    result.member_names.push_back(shown);
    result.member_raw_names.push_back(member.name);
    if (member.account == guild->leader) {
      result.leader_name = shown;
    } else if (member.officer) {
      ++result.officer_count;
      if (member.account == identity) result.is_officer = true;
    }
  }
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (auto state = found->second.lock()) {
      result.page = std::min(state->guild_page, result.page_count - 1);
    }
  }
  return result;
}

Sessions::GuildUiState Sessions::set_guild_page(const std::string& identity, std::size_t page) {
  auto result = guild_ui_state(identity);
  if (!result.in_guild) return result;
  const auto clamped = std::min(page, result.page_count - 1);
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (auto state = found->second.lock()) {
      state->guild_page = clamped;
    }
  }
  result.page = clamped;
  return result;
}

bool Sessions::consume_http_social_credit(const std::string& identity) {
  const auto now = std::chrono::steady_clock::now();
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (auto state = found->second.lock()) {
      state->chat_credit = std::min(
          8.0, state->chat_credit + std::chrono::duration<double>(now - state->chat_refilled).count());
      state->chat_refilled = now;
      if (state->chat_credit < 1.0) {
        return false;
      }
      state->chat_credit -= 1.0;
      return true;
    }
  }
  if (http_social_credits_.size() >= 4096 && !http_social_credits_.contains(identity)) {
    for (auto it = http_social_credits_.begin(); it != http_social_credits_.end();) {
      if (it->second.credit + std::chrono::duration<double>(now - it->second.refilled).count() >=
          8.0) {
        it = http_social_credits_.erase(it);
      } else {
        ++it;
      }
    }
    if (http_social_credits_.size() >= 4096) {
      return false;
    }
  }
  auto [it, inserted] = http_social_credits_.try_emplace(identity, HttpSocialBucket{8.0, now});
  auto& bucket = it->second;
  if (!inserted) {
    bucket.credit = std::min(
        8.0, bucket.credit + std::chrono::duration<double>(now - bucket.refilled).count());
    bucket.refilled = now;
  }
  if (bucket.credit < 1.0) {
    return false;
  }
  bucket.credit -= 1.0;
  return true;
}

Sessions::GuildUiMutation Sessions::set_guild_officer_by_name(const std::string& identity,
                                                              std::string_view target_name,
                                                              bool promote) {
  if (!consume_http_social_credit(identity)) {
    return {false, 429, "too-many-requests", guild_ui_state(identity)};
  }
  const auto target = social_target(target_name);
  if (!target) {
    return {false, 404, "target-not-found", guild_ui_state(identity)};
  }
  const auto outcome = guests_.set_guild_officer(identity, *target, promote);
  if (outcome.committed) {
    const auto updated_name = guests_.name(*target);
    const auto msg = promote ? "[Guild] " + updated_name + " has been promoted to Officer."
                             : "[Guild] " + updated_name + " is no longer an Officer.";
    const auto notice = wire::notice_command(msg, {126, 239, 109});
    if (const auto guild = guests_.guild(identity)) {
      for (const auto& member : guild->roster_members()) {
        if (auto player = present(member.account)) queue_social(*player, notice);
      }
    }
    return {true, 200, {}, guild_ui_state(identity)};
  }
  switch (outcome.error) {
    case store::SocialError::not_in_guild:
      return {false, 403, "not-in-guild", guild_ui_state(identity)};
    case store::SocialError::must_be_leader:
      return {false, 403, "must-be-leader", guild_ui_state(identity)};
    case store::SocialError::target_self:
      return {false, 400, "target-self", guild_ui_state(identity)};
    case store::SocialError::target_not_in_guild:
      return {false, 404, "target-not-found", guild_ui_state(identity)};
    case store::SocialError::officer_limit_reached:
      return {false, 409, "officer-limit-reached", guild_ui_state(identity)};
    case store::SocialError::already_officer:
      return {false, 409, "already-officer", guild_ui_state(identity)};
    case store::SocialError::not_officer:
      return {false, 409, "not-officer", guild_ui_state(identity)};
    default:
      return {false, 400, "invalid-request", guild_ui_state(identity)};
  }
}

Sessions::GuildUiMutation Sessions::leave_guild_ui(const std::string& identity) {
  if (!consume_http_social_credit(identity)) {
    return {false, 429, "too-many-requests", guild_ui_state(identity)};
  }
  const auto previous = guests_.guild(identity);
  const auto outcome = guests_.leave_guild(identity);
  if (outcome.committed) {
    if (auto self = present(identity)) {
      queue_social(*self, localized_notice("Chat/Guild/Left"));
    }
    if (previous) {
      const auto leaving_name = guests_.name(identity);
      const auto notice = localized_notice("Chat/Guild/PlayerLeft", {leaving_name});
      for (const auto& member : previous->roster_members()) {
        if (member.account != identity) {
          if (auto player = present(member.account)) queue_social(*player, notice);
        }
      }
    }
    return {true, 200, {}, guild_ui_state(identity)};
  }
  switch (outcome.error) {
    case store::SocialError::not_in_guild:
      return {false, 403, "not-in-guild", guild_ui_state(identity)};
    case store::SocialError::leader_cannot_leave:
      return {false, 409, "leader-cannot-leave", guild_ui_state(identity)};
    default:
      return {false, 400, "invalid-request", guild_ui_state(identity)};
  }
}

Sessions::GuildUiMutation Sessions::execute_guild_command(const std::string& identity,
                                                          std::string_view command) {
  if (!consume_http_social_credit(identity)) {
    return {false, 429, "too-many-requests", guild_ui_state(identity)};
  }
  const auto found = by_identity_.find(identity);
  if (found == by_identity_.end()) {
    return {false, 409, "session-unavailable", guild_ui_state(identity)};
  }
  auto state = found->second.lock();
  if (!state) {
    return {false, 409, "session-unavailable", guild_ui_state(identity)};
  }
  if (!handle_guild_chat_command(*state, command)) {
    return {false, 400, "invalid-command", guild_ui_state(identity)};
  }
  return {true, 200, {}, guild_ui_state(identity)};
}

Sessions::ChatSpamSummary Sessions::chat_spam_summary(const std::string& identity) const {
  ChatSpamSummary result{};
  if (const auto it = spam_records_.find(identity); it != spam_records_.end()) {
    result.chat_messages = it->second.chat_messages;
    result.chat_spam_hits = it->second.chat_spam_hits;
    result.peak_social_rate = it->second.peak_social_rate;
  }
  if (const auto live = by_identity_.find(identity); live != by_identity_.end()) {
    if (const auto state = live->second.lock()) {
      result.chat_messages = std::max(result.chat_messages, state->chat_messages);
      result.chat_spam_hits = std::max(result.chat_spam_hits, state->chat_spam_hits);
      result.peak_social_rate = std::max(result.peak_social_rate, state->social_peak_per_sec);
    }
  }
  return result;
}

void Sessions::record_social_activity(LogicalSession& state, bool spam_hit,
                                      std::chrono::steady_clock::time_point now) {
  if (state.social_sec_start == std::chrono::steady_clock::time_point{} ||
      now - state.social_sec_start >= std::chrono::seconds(1)) {
    state.social_sec_start = now;
    state.social_sec_count = 1;
  } else if (state.social_sec_count < std::numeric_limits<std::uint32_t>::max()) {
    ++state.social_sec_count;
  }
  state.social_peak_per_sec = std::max(state.social_peak_per_sec, state.social_sec_count);
  if (spam_hit) ++state.chat_spam_hits;
  if (state.chat_spam_hits > 0 || state.social_peak_per_sec >= 3) {
    if (spam_records_.size() >= 4096 && !spam_records_.contains(state.identity)) {
      auto oldest = spam_records_.begin();
      for (auto it = spam_records_.begin(); it != spam_records_.end(); ++it) {
        if (it->second.last_seen < oldest->second.last_seen) oldest = it;
      }
      if (oldest != spam_records_.end()) spam_records_.erase(oldest);
    }
    auto& rec = spam_records_[state.identity];
    rec.chat_messages = std::max(rec.chat_messages, state.chat_messages);
    rec.chat_spam_hits = std::max(rec.chat_spam_hits, state.chat_spam_hits);
    rec.peak_social_rate = std::max(rec.peak_social_rate, state.social_peak_per_sec);
    rec.last_seen = now;
  }
}

bool Sessions::consume_ip_chat_credit(const std::string& ip, bool low_level,
                                      std::chrono::steady_clock::time_point now) {
  if (ip.empty()) return true;
  auto& table = low_level ? ip_low_level_chat_credits_ : ip_chat_credits_;
  const double capacity = low_level ? 4.0 : 20.0;
  const double refill_rate = low_level ? 0.5 : 4.0;
  if (table.size() >= 4096 && !table.contains(ip)) {
    for (auto it = table.begin(); it != table.end();) {
      const double elapsed = std::chrono::duration<double>(now - it->second.refilled).count();
      if (it->second.credit + elapsed * refill_rate >= capacity) {
        it = table.erase(it);
      } else {
        ++it;
      }
    }
    if (table.size() >= 4096) {
      return false;
    }
  }
  auto [it, inserted] = table.try_emplace(ip, HttpSocialBucket{capacity, now});
  auto& bucket = it->second;
  if (!inserted) {
    const double elapsed = std::chrono::duration<double>(now - bucket.refilled).count();
    bucket.credit = std::min(capacity, bucket.credit + elapsed * refill_rate);
    bucket.refilled = now;
  }
  if (bucket.credit < 1.0) {
    return false;
  }
  bucket.credit -= 1.0;
  return true;
}

void Sessions::receive_social(LogicalSession& state, std::uint32_t command,
                               std::span<const std::uint8_t> payload) {
  auto request = decode_social(command, payload);
  if (!request) return;
  reconcile_squads();
  const auto now = std::chrono::steady_clock::now();
  const auto* chat_post = std::get_if<ChatPost>(&*request);
  const bool is_admin = guests_.is_admin(state.identity);
  const bool admin_command =
      chat_post && is_admin &&
      (trim(chat_post->message).starts_with('!') || trim(chat_post->message).starts_with('/'));
  const bool outbound_social =
      (chat_post && !trim(chat_post->message).starts_with('/')) ||
      std::holds_alternative<SquadInviteRequest>(*request) ||
      std::holds_alternative<GuildInvite>(*request) ||
      std::holds_alternative<GuildCreate>(*request);
  if (!state.chat_gameplay_verified && !is_admin && outbound_social) {
    state.chat_gameplay_verified = guests_.has_gameplay_progress(state.identity);
    if (state.chat_gameplay_verified) {
      state.chat_credit = std::max(state.chat_credit, 2.0);
    }
  }
  const bool low_trust_social =
      outbound_social && !is_admin &&
      (!state.chat_gameplay_verified || guests_.level(state.identity) < 10);
  const double credit_cap = low_trust_social ? 2.0 : 8.0;
  const double refill_rate = low_trust_social ? (1.0 / 3.0) : 1.0;
  state.chat_credit = std::min(
      credit_cap,
      state.chat_credit + std::chrono::duration<double>(now - state.chat_refilled).count() *
                              refill_rate);
  state.chat_refilled = now;
  if (!admin_command) {
    if (state.chat_credit < 1) {
      // At most one feedback per refill; repeated flood requests still advance
      // the cumulative receipt and never grow another player's output queue.
      if (outbound_social && !is_admin) record_social_activity(state, true, now);
      if (state.chat_credit >= 0) queue_social(state, localized_notice("Chat/Spam"));
      state.chat_credit = low_trust_social ? -1.5 : -1.0;
      return;
    }
    if (outbound_social && !is_admin &&
        !consume_ip_chat_credit(state.client_ip, low_trust_social, now)) {
      record_social_activity(state, true, now);
      if (state.chat_credit >= 0) queue_social(state, localized_notice("Chat/Spam"));
      state.chat_credit = low_trust_social ? -1.5 : -1.0;
      return;
    }
    if (outbound_social && !is_admin) record_social_activity(state, false, now);
    state.chat_credit -= 1;
  }
  const auto fail_arguments = [&] {
    queue_social(state, localized_notice("Chat/CommandError/InvalidNumArguments"));
  };
  const auto guild_result = [&](const store::SocialResult& result, std::string_view success,
                                GuildAction action = GuildAction::other) {
    queue_social(state, localized_notice(result.committed ? success : guild_error(action, result.error)));
    return result.committed;
  };
  const auto notify_guild = [&](const std::optional<store::Guild>& guild, const Bytes& notice) {
    if (!guild) return;
    for (const auto& member : guild->roster_members()) {
      if (member.account != state.identity) {
        if (auto player = present(member.account)) queue_social(*player, notice);
      }
    }
  };
  const auto resolve_target = [&](std::string_view name, bool kicking = false)
      -> std::optional<std::string> {
    if (trim(name).empty()) {
      fail_arguments();
      return std::nullopt;
    }
    auto target = social_target(name);
    if (!target) {
      queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
    } else if (*target == state.identity) {
      queue_social(state, localized_notice(kicking ? "Chat/CommandError/GuildCannotKickSelf"
                                                    : "Chat/CommandError/TargetSelf"));
      return std::nullopt;
    }
    return target;
  };
  std::visit(core::Overload{
    [&](const ChatPost& post) {
      if (post.channel > ChatChannel::global) {
        social_notice(state, "Invalid chat channel.");
        return;
      }
      chat_message(state, std::string(trim(post.message)), post.channel, post.target);
    },
    [&](const GuildCreate& create) {
      if (create.name.empty() || create.tag.empty()) return fail_arguments();
      if (!is_admin && !guests_.has_passkey(state.identity) &&
          guests_.level(state.identity) < 25) {
        queue_social(state, localized_notice("Chat/CommandError/MustLevelToCreateGuild", {25}));
        return;
      }
      if (!is_admin && !state.chat_gameplay_verified) {
        state.chat_gameplay_verified = guests_.has_gameplay_progress(state.identity);
        if (!state.chat_gameplay_verified) {
          social_notice(state, "Defeat at least one mob before creating a guild.");
          return;
        }
      }
      guild_result(guests_.create_guild(state.identity, create.name, create.tag),
                   "Chat/Guild/Created", GuildAction::create);
    },
    [&](const GuildInvite& invite) {
      const auto target = resolve_target(invite.target);
      if (!target) return;
      auto player = present(*target);
      if (!player || !nearby(state, *player)) {
        queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
        return;
      }
      if (state.world && (!state.playing || !player->playing)) {
        queue_social(state, localized_notice(state.playing ? "Chat/CommandError/TargetMustHaveFlower"
                                                           : "Chat/CommandError/MustHaveFlower"));
        return;
      }
      const auto blocked = guests_.blocked_accounts(*target);
      if (std::find(blocked.begin(), blocked.end(), state.identity) != blocked.end()) {
        queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
        return;
      }
      if (guild_result(guests_.invite_guild(state.identity, *target), "Chat/Guild/InviteSent",
                       GuildAction::invite)) {
        if (const auto guild = guests_.guild(state.identity)) {
          queue_social(*player, localized_notice("Chat/Guild/Invited", {guild->name}));
        }
      }
    },
    [&](const GuildTransfer& transfer) {
      const auto target = resolve_target(transfer.target);
      if (target && guild_result(guests_.transfer_guild(state.identity, *target),
                                 "Chat/Guild/LeadershipTransferred")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/NewLeader", {guests_.name(*target)}));
      }
    },
    [&](const GuildMotd& motd) {
      if (!core::valid_guild_motd(motd.text)) return fail_arguments();
      guild_result(guests_.set_guild_motd(state.identity, motd.text), "Chat/Guild/MOTDUpdated");
    },
    [&](const GuildKick& kick) {
      const auto target = resolve_target(kick.target, true);
      if (!target) return;
      const auto outcome = guests_.kick_guild(state.identity, *target);
      if (outcome.committed) {
        queue_social(state, localized_notice("Chat/Guild/Kicked"));
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/PlayerLeft", {guests_.name(*target)}));
        if (auto player = present(*target)) queue_social(*player, localized_notice("Chat/Guild/Left"));
      } else if (outcome.error == store::SocialError::cannot_kick_officer_or_leader) {
        social_notice(state, "Officers cannot kick the guild leader or other officers.");
      } else if (outcome.error == store::SocialError::target_not_in_guild) {
        const auto guild = guests_.guild(state.identity);
        const bool in_alliance =
            guild && std::ranges::any_of(guild->roster_members(),
                                         [&](const auto& m) { return m.account == *target; });
        if (in_alliance) {
          const bool zh = is_zh_language(state.language);
          social_notice(state, zh ? "只能踢本公会成员；解除隶属请用 /guild-unmerge。"
                                  : "Can only kick own guild members; use /guild-unmerge to detach.");
        } else {
          queue_social(state, localized_notice(guild_error(GuildAction::other, outcome.error)));
        }
      } else {
        queue_social(state, localized_notice(guild_error(GuildAction::other, outcome.error)));
      }
    },
    [&](GuildAccept) {
      if (guild_result(guests_.accept_guild(state.identity), "Chat/Guild/Welcome")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/PlayerJoined", {display_name(state)}));
      }
    },
    [&](GuildLeave) {
      const auto guild = guests_.guild(state.identity);
      if (guild_result(guests_.leave_guild(state.identity), "Chat/Guild/Left")) {
        notify_guild(guild, localized_notice("Chat/Guild/PlayerLeft", {display_name(state)}));
      }
    },
    [&](const SquadInviteRequest& invite) {
      if (const auto target = resolve_target(invite.target)) invite_squad(state, *target);
    },
    [&](SquadAccept) { accept_squad(state); },
    [&](SquadIgnore) { squad_invites_.erase(state.identity); },
    [&](SquadLeave) {
      if (!squad_members_.contains(state.identity)) {
        queue_social(state, localized_notice("Chat/CommandError/NotInSquad"));
      } else {
        leave_squad(state.identity);
      }
    }
  }, *request);
}

bool Sessions::handle_guild_chat_command(LogicalSession& state, std::string_view message) {
  const auto text = trim(message);
  if (!text.starts_with('/')) return false;
  std::vector<std::string> tokens;
  std::size_t pos = 0;
  while (pos < text.size()) {
    while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t')) ++pos;
    if (pos >= text.size()) break;
    const auto start = pos;
    while (pos < text.size() && text[pos] != ' ' && text[pos] != '\t') ++pos;
    tokens.emplace_back(text.substr(start, pos - start));
  }
  if (tokens.empty()) return false;
  auto lower_ascii = [](std::string value) {
    for (auto& ch : value) {
      if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    return value;
  };
  const auto cmd = lower_ascii(tokens[0]);
  const bool is_officer_cmd = cmd == "/officer" || cmd == "/promote" || cmd == "/demote";
  const bool is_officers_cmd = cmd == "/officers";
  const bool is_gkick_cmd = cmd == "/gkick";
  const bool is_guild_page_cmd = cmd == "/guild-page";
  const bool is_guild_leave_cmd = cmd == "/guild-leave" || cmd == "/gleave";
  const bool is_guild_merge_cmd = cmd == "/guild-merge" || cmd == "/gmerge";
  const bool is_guild_merge_accept_cmd =
      cmd == "/guild-merge-accept" || cmd == "/gmerge-accept" ||
      (is_guild_merge_cmd && tokens.size() == 2 && lower_ascii(tokens[1]) == "accept");
  const bool is_guild_merge_decline_cmd =
      cmd == "/guild-merge-decline" || cmd == "/gmerge-decline" ||
      (is_guild_merge_cmd && tokens.size() == 2 && lower_ascii(tokens[1]) == "decline");
  const bool is_guild_merge_cancel_cmd =
      cmd == "/guild-merge-cancel" || cmd == "/gmerge-cancel" ||
      (is_guild_merge_cmd && tokens.size() == 2 && lower_ascii(tokens[1]) == "cancel");
  const bool is_guild_unmerge_cmd = cmd == "/guild-unmerge" || cmd == "/gunmerge";
  const bool is_guild_squad_cmd = cmd == "/guild-squad" || cmd == "/gsquad";
  if (!is_officer_cmd && !is_officers_cmd && !is_gkick_cmd && !is_guild_page_cmd &&
      !is_guild_leave_cmd && !is_guild_merge_cmd && !is_guild_merge_accept_cmd &&
      !is_guild_merge_decline_cmd && !is_guild_merge_cancel_cmd && !is_guild_unmerge_cmd &&
      !is_guild_squad_cmd) {
    return false;
  }

  const auto notify_guild_all = [&](const std::optional<store::Guild>& guild, const Bytes& notice) {
    if (!guild) return;
    for (const auto& member : guild->roster_members()) {
      if (auto player = present(member.account)) queue_social(*player, notice);
    }
  };

  if (is_guild_squad_cmd) {
    const bool zh = is_zh_language(state.language);
    const auto guild = guests_.guild(state.identity);
    if (!guild) {
      queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
      return true;
    }
    const bool is_main_with_subs =
        guild->parent_guild_id.empty() && !guild->sub_guild_names.empty();
    const auto policy_text = [&](store::GuildSquadPolicy p) -> std::string {
      switch (p) {
        case store::GuildSquadPolicy::open:
          return zh ? "开放（所有公会均可向本会发起组队）" : "Open (any guild can invite)";
        case store::GuildSquadPolicy::outbound_only:
          return zh ? "单向（仅本会可向外组队，禁止他会向本会发起组队）"
                    : "Outbound-only (other guilds cannot invite us)";
        case store::GuildSquadPolicy::whitelist:
          return zh ? "白名单（仅白名单公会可向本会发起组队）"
                    : "Whitelist (only whitelisted guilds can invite us)";
        case store::GuildSquadPolicy::blacklist:
          return zh ? "黑名单（禁止黑名单公会向本会发起组队，其余允许）"
                    : "Blacklist (blocks blacklisted guilds, allows all others)";
      }
      return "Open";
    };
    const auto policy_short = [&](store::GuildSquadPolicy p, bool lang_zh) -> std::string {
      switch (p) {
        case store::GuildSquadPolicy::open:
          return lang_zh ? "开放" : "Open";
        case store::GuildSquadPolicy::outbound_only:
          return lang_zh ? "单向" : "Outbound-only";
        case store::GuildSquadPolicy::whitelist:
          return lang_zh ? "白名单" : "Whitelist";
        case store::GuildSquadPolicy::blacklist:
          return lang_zh ? "黑名单" : "Blacklist";
      }
      return "Open";
    };
    const auto join_labels = [&](const std::vector<std::string>& labels) -> std::string {
      if (labels.empty()) return zh ? "无" : "none";
      std::string out;
      for (std::size_t i = 0; i < labels.size(); ++i) {
        if (i > 0) out += ", ";
        out += labels[i];
      }
      return out;
    };
    const auto split_comma_queries = [](std::string_view raw) {
      std::vector<std::string> out;
      std::string cur;
      auto flush = [&] {
        std::size_t s = 0;
        while (s < cur.size() && (cur[s] == ' ' || cur[s] == '\t')) ++s;
        std::size_t e = cur.size();
        while (e > s && (cur[e - 1] == ' ' || cur[e - 1] == '\t')) --e;
        if (e > s) out.emplace_back(cur.substr(s, e - s));
        cur.clear();
      };
      for (std::size_t i = 0; i < raw.size();) {
        if (raw[i] == ',') {
          flush();
          ++i;
        } else if (i + 2 < raw.size() && static_cast<unsigned char>(raw[i]) == 0xEF &&
                   static_cast<unsigned char>(raw[i + 1]) == 0xBC &&
                   static_cast<unsigned char>(raw[i + 2]) == 0x8C) {
          flush();
          i += 3;
        } else {
          cur.push_back(raw[i++]);
        }
      }
      flush();
      return out;
    };
    const auto is_action_token = [&](const std::string& raw) {
      const auto l = lower_ascii(raw);
      return l == "status" || l == "list" || l == "open" || l == "off" || l == "only" ||
             l == "outbound" || l == "outbound_only" || l == "oneway" || l == "whitelist" ||
             l == "wl" || l == "blacklist" || l == "bl" || l == "allow" || l == "add" ||
             l == "remove" || l == "rm" || l == "del" || l == "unallow" || l == "block" ||
             l == "deny" || l == "ban" || l == "unblock" || l == "undeny" || l == "unban" ||
             l == "clear" || l == "clear-whitelist" || l == "clear-wl" ||
             l == "clear-blacklist" || l == "clear-bl" || l == "clear-all" || raw == "状态" ||
             raw == "查看" || raw == "开放" || raw == "关闭" || raw == "单向" || raw == "白名单" ||
             raw == "黑名单" || raw == "允许" || raw == "添加" || raw == "移除" || raw == "拉黑" ||
             raw == "禁止" || raw == "取消拉黑" || raw == "解禁" || raw == "清空" ||
             raw == "清空白名单" || raw == "清空黑名单";
    };
    const auto usage = [&] {
      social_notice(
          state,
          zh ? "[公会组队] 用法：/guild-squad [all|subs|for 子公会] <open|only|whitelist|blacklist|allow|remove|block|unblock|clear|status> [公会TAG/名]"
             : "[Guild Squad] Usage: /guild-squad [all|subs|for sub1,sub2] <open|only|whitelist|blacklist|allow|remove|block|unblock|clear|status> [guild]");
      if (is_main_with_subs) {
        social_notice(
            state,
            zh ? "[公会组队] 主公会批量示例：/guild-squad all block IX | /guild-squad subs block IX | /guild-squad for Tomo,Occ block IX | /guild-squad all status"
               : "[Guild Squad] Batch examples: /guild-squad all block IX | /guild-squad subs block IX | /guild-squad for Tomo,Occ block IX | /guild-squad all status");
      }
    };
    const auto report_error = [&](store::SocialError err, const std::string& unknown_q = {}) {
      switch (err) {
        case store::SocialError::not_in_guild:
          queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
          break;
        case store::SocialError::must_be_leader:
          queue_social(state, localized_notice("Chat/CommandError/MustBeLeaderToDoThat"));
          break;
        case store::SocialError::main_guild_required:
          social_notice(
              state,
              zh ? "[公会组队] 只有主公会会长才能批量设置附属子公会的组队规则。"
                 : "[Guild Squad] Only the main guild leader can batch-configure affiliated sub-guilds.");
          break;
        case store::SocialError::sub_guild_not_found:
          if (!unknown_q.empty()) {
            social_notice(
                state,
                (zh ? "[公会组队] 未在本联盟内找到指定子公会："
                    : "[Guild Squad] Affiliated guild not found: ") +
                    unknown_q);
          } else {
            social_notice(state, zh ? "[公会组队] 当前主公会没有可设置的附属子公会。"
                                    : "[Guild Squad] No affiliated sub-guilds found.");
          }
          break;
        case store::SocialError::guild_not_found:
          social_notice(
              state,
              (zh ? "[公会组队] 未找到目标公会（可填公会 TAG、公会名或会长名）"
                  : "[Guild Squad] Guild not found (use guild tag, name, or leader)") +
                  (unknown_q.empty() ? std::string(".") : (": " + unknown_q)));
          break;
        case store::SocialError::cannot_whitelist_own_guild:
          social_notice(
              state,
              zh ? "[公会组队] 本公会成员始终可互相组队，不能将自身加入白名单或黑名单。"
                 : "[Guild Squad] Own guild is always allowed and cannot be whitelisted or blacklisted.");
          break;
        default:
          queue_social(state, localized_notice("Chat/CommandError/InternalError"));
          break;
      }
    };

    // Parse optional batch scope prefix: all / subs / sub [targets] / for <targets>.
    store::GuildSquadScope scope = store::GuildSquadScope::self;
    std::vector<std::string> scope_queries;
    std::size_t idx = 1;
    if (idx < tokens.size()) {
      const auto first_raw = tokens[idx];
      const auto first_low = lower_ascii(first_raw);
      if (first_low == "all" || first_low == "alliance" || first_raw == "全部" ||
          first_raw == "全盟") {
        scope = store::GuildSquadScope::alliance;
        ++idx;
      } else if (first_low == "subs" || first_raw == "附属" || first_raw == "子公会" ||
                 first_raw == "全部子公会") {
        scope = store::GuildSquadScope::sub_guilds;
        ++idx;
      } else if (first_low == "sub" &&
                 (idx + 1 >= tokens.size() || is_action_token(tokens[idx + 1]))) {
        scope = store::GuildSquadScope::sub_guilds;
        ++idx;
      } else if (first_low == "for" || first_low == "target" || first_low == "guild" ||
                 first_low == "sub" || first_raw == "指定") {
        ++idx;
        std::string raw_selector;
        while (idx < tokens.size() && !is_action_token(tokens[idx])) {
          if (!raw_selector.empty()) raw_selector += ' ';
          raw_selector += tokens[idx++];
        }
        scope_queries = split_comma_queries(raw_selector);
        if (scope_queries.empty()) {
          usage();
          return true;
        }
        scope = store::GuildSquadScope::selected;
      }
    }

    const auto scope_name = [&]() -> const char* {
      switch (scope) {
        case store::GuildSquadScope::self:
          return "self";
        case store::GuildSquadScope::alliance:
          return "alliance";
        case store::GuildSquadScope::sub_guilds:
          return "sub_guilds";
        case store::GuildSquadScope::selected:
          return "selected";
      }
      return "self";
    };

    const bool is_status =
        idx >= tokens.size() || lower_ascii(tokens[idx]) == "status" ||
        lower_ascii(tokens[idx]) == "list" || tokens[idx] == "状态" || tokens[idx] == "查看";
    if (is_status) {
      if (scope == store::GuildSquadScope::self) {
        social_notice(state, (zh ? "[公会组队] 当前策略：" : "[Guild Squad] Policy: ") +
                                 policy_text(guild->squad_policy));
        social_notice(state, (zh ? "[公会组队] 白名单：" : "[Guild Squad] Whitelist: ") +
                                 join_labels(guild->squad_whitelist_labels));
        social_notice(state, (zh ? "[公会组队] 黑名单：" : "[Guild Squad] Blacklist: ") +
                                 join_labels(guild->squad_blacklist_labels));
        usage();
        return true;
      }
      const auto ov = guests_.guild_squad_overview(state.identity, scope, scope_queries);
      if (!ov.ok) {
        report_error(ov.error, ov.unknown_query);
        return true;
      }
      social_notice(
          state,
          (zh ? "[公会组队] 策略总览（" : "[Guild Squad] Policy overview (") +
              std::to_string(ov.entries.size()) + (zh ? " 个公会）：" : " guilds):"));
      for (const auto& entry : ov.entries) {
        std::string line = "[" + entry.tag + "] " + entry.name +
                           (!entry.sub_guild ? (zh ? " (主)" : " (Main)") : "") + ": " +
                           policy_short(entry.policy, zh);
        if (!entry.whitelist_labels.empty()) {
          line += (zh ? " | 白: " : " | WL: ") + join_labels(entry.whitelist_labels);
        }
        if (!entry.blacklist_labels.empty()) {
          line += (zh ? " | 黑: " : " | BL: ") + join_labels(entry.blacklist_labels);
        }
        social_notice(state, line);
      }
      return true;
    }

    const auto notify_batch_leaders = [&](const store::GuildSquadPolicyResult& res,
                                          const std::string& zh_detail,
                                          const std::string& en_detail) {
      if (res.affected_leader_accounts.empty()) return;
      const auto actor_name = guests_.name(state.identity);
      for (const auto& leader_account : res.affected_leader_accounts) {
        if (auto leader_player = present(leader_account)) {
          const bool lzh = is_zh_language(leader_player->language);
          social_notice(
              *leader_player,
              lzh ? ("[公会组队] 主公会会长 " + actor_name + " 已批量更新你的公会组队设置：" +
                     zh_detail)
                  : ("[Guild Squad] Main guild leader " + actor_name +
                     " updated your guild's squad policy: " + en_detail));
        }
      }
    };
    const auto format_batch_prefix = [&](const store::GuildSquadPolicyResult& res) -> std::string {
      if (scope == store::GuildSquadScope::self) return {};
      std::string out = (zh ? "已批量更新 " : "Updated ") +
                        std::to_string(res.affected_guild_labels.size()) +
                        (zh ? " 个公会（" : " guild(s) (") +
                        join_labels(res.affected_guild_labels);
      if (!res.skipped_self_labels.empty()) {
        out += (zh ? "；已跳过目标自身：" : "; skipped self: ") +
               join_labels(res.skipped_self_labels);
      }
      out += zh ? "）：" : "): ";
      return out;
    };

    const auto sub_raw = tokens[idx];
    const auto sub = lower_ascii(sub_raw);

    if (sub == "open" || sub == "off" || sub_raw == "开放" || sub_raw == "关闭") {
      const auto res = guests_.set_guild_squad_policy(
          state.identity, store::GuildSquadPolicy::open, scope, scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      log_activity(state, "guild_squad_policy",
                   std::string("{\"policy\":\"open\",\"scope\":\"") + scope_name() +
                       "\",\"affected\":" + std::to_string(res.affected_guild_labels.size()) + "}");
      social_notice(
          state,
          (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
              (zh ? "已切换为开放模式（允许所有公会向本会发起组队）。" : "Policy set to Open."));
      notify_batch_leaders(res, "开放模式。", "Open.");
      return true;
    }
    if (sub == "only" || sub == "outbound" || sub == "outbound_only" || sub == "oneway" ||
        sub_raw == "单向") {
      const auto res = guests_.set_guild_squad_policy(
          state.identity, store::GuildSquadPolicy::outbound_only, scope, scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      log_activity(state, "guild_squad_policy",
                   std::string("{\"policy\":\"outbound_only\",\"scope\":\"") + scope_name() +
                       "\",\"affected\":" + std::to_string(res.affected_guild_labels.size()) + "}");
      social_notice(
          state,
          (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
              (zh ? "已切换为单向模式（仅本会可向外发起组队，他会不可拉本会）。"
                  : "Policy set to Outbound-Only (other guilds cannot invite us)."));
      notify_batch_leaders(res, "单向模式（禁止他会向本会发起组队）。", "Outbound-Only.");
      return true;
    }
    if (sub == "whitelist" || sub == "wl" || sub_raw == "白名单") {
      const auto res = guests_.set_guild_squad_policy(
          state.identity, store::GuildSquadPolicy::whitelist, scope, scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      log_activity(state, "guild_squad_policy",
                   std::string("{\"policy\":\"whitelist\",\"scope\":\"") + scope_name() +
                       "\",\"affected\":" + std::to_string(res.affected_guild_labels.size()) + "}");
      std::string msg = (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
                        (zh ? "已切换为白名单模式。" : "Policy set to Whitelist.");
      if (scope == store::GuildSquadScope::self) {
        msg += (zh ? "当前白名单：" : " Allowed: ") + join_labels(res.whitelist_labels);
      }
      social_notice(state, msg);
      notify_batch_leaders(res, "白名单模式。", "Whitelist.");
      return true;
    }
    if (sub == "blacklist" || sub == "bl" || sub_raw == "黑名单") {
      const auto res = guests_.set_guild_squad_policy(
          state.identity, store::GuildSquadPolicy::blacklist, scope, scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      log_activity(state, "guild_squad_policy",
                   std::string("{\"policy\":\"blacklist\",\"scope\":\"") + scope_name() +
                       "\",\"affected\":" + std::to_string(res.affected_guild_labels.size()) + "}");
      std::string msg = (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
                        (zh ? "已切换为黑名单模式。" : "Policy set to Blacklist.");
      if (scope == store::GuildSquadScope::self) {
        msg += (zh ? "当前黑名单：" : " Blocked: ") + join_labels(res.blacklist_labels);
      }
      social_notice(state, msg);
      notify_batch_leaders(res, "黑名单模式。", "Blacklist.");
      return true;
    }
    if (sub == "clear" || sub == "clear-whitelist" || sub == "clear-wl" ||
        sub == "clear-blacklist" || sub == "clear-bl" || sub == "clear-all" ||
        sub_raw == "清空" || sub_raw == "清空白名单" || sub_raw == "清空黑名单") {
      store::GuildSquadListKind kind = store::GuildSquadListKind::whitelist;
      if (sub == "clear-blacklist" || sub == "clear-bl" || sub_raw == "清空黑名单") {
        kind = store::GuildSquadListKind::blacklist;
      } else if (sub == "clear-whitelist" || sub == "clear-wl" || sub_raw == "清空白名单") {
        kind = store::GuildSquadListKind::whitelist;
      } else if (sub == "clear-all") {
        kind = store::GuildSquadListKind::both;
      } else if (idx + 1 < tokens.size()) {
        const auto arg = lower_ascii(tokens[idx + 1]);
        const auto& arg_raw = tokens[idx + 1];
        if (arg == "blacklist" || arg == "bl" || arg == "block" || arg_raw == "黑名单") {
          kind = store::GuildSquadListKind::blacklist;
        } else if (arg == "whitelist" || arg == "wl" || arg == "allow" || arg_raw == "白名单") {
          kind = store::GuildSquadListKind::whitelist;
        } else if (arg == "all" || arg == "both" || arg_raw == "全部") {
          kind = store::GuildSquadListKind::both;
        }
      } else {
        if (guild->squad_policy == store::GuildSquadPolicy::blacklist) {
          kind = store::GuildSquadListKind::blacklist;
        } else if (guild->squad_policy == store::GuildSquadPolicy::whitelist) {
          kind = store::GuildSquadListKind::whitelist;
        } else {
          kind = store::GuildSquadListKind::both;
        }
      }
      const auto res = guests_.update_guild_squad_list(state.identity, kind, {}, false, true, scope,
                                                       scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      const char* kind_str = kind == store::GuildSquadListKind::blacklist
                                 ? "blacklist"
                                 : (kind == store::GuildSquadListKind::both ? "both" : "whitelist");
      log_activity(state, "guild_squad_policy",
                   std::string("{\"action\":\"clear\",\"list\":\"") + kind_str + "\",\"scope\":\"" +
                       scope_name() + "\",\"affected\":" +
                       std::to_string(res.affected_guild_labels.size()) + "}");
      const std::string zh_cleared =
          kind == store::GuildSquadListKind::blacklist
              ? "已清空黑名单。"
              : (kind == store::GuildSquadListKind::both ? "已清空白名单与黑名单。" : "已清空白名单。");
      const std::string en_cleared =
          kind == store::GuildSquadListKind::blacklist
              ? "Blacklist cleared."
              : (kind == store::GuildSquadListKind::both ? "Whitelist & blacklist cleared."
                                                         : "Whitelist cleared.");
      social_notice(state, (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
                               (zh ? zh_cleared : en_cleared));
      notify_batch_leaders(res, zh_cleared, en_cleared);
      return true;
    }

    const bool is_allow = (sub == "allow" || sub == "add" || sub_raw == "允许" || sub_raw == "添加");
    const bool is_remove =
        (sub == "remove" || sub == "rm" || sub == "del" || sub == "unallow" || sub_raw == "移除");
    const bool is_block =
        (sub == "block" || sub == "deny" || sub == "ban" || sub_raw == "拉黑" || sub_raw == "禁止");
    const bool is_unblock = (sub == "unblock" || sub == "undeny" || sub == "unban" ||
                             sub_raw == "取消拉黑" || sub_raw == "解禁");
    if (is_allow || is_remove || is_block || is_unblock) {
      if (idx + 1 >= tokens.size()) {
        usage();
        return true;
      }
      std::string raw_targets;
      for (std::size_t i = idx + 1; i < tokens.size(); ++i) {
        if (i > idx + 1) raw_targets += ' ';
        raw_targets += tokens[i];
      }
      const auto target_queries = split_comma_queries(raw_targets);
      if (target_queries.empty()) {
        usage();
        return true;
      }
      const bool is_bl = (is_block || is_unblock);
      const bool add = (is_allow || is_block);
      const auto list_kind =
          is_bl ? store::GuildSquadListKind::blacklist : store::GuildSquadListKind::whitelist;
      const auto res = guests_.update_guild_squad_list(state.identity, list_kind, target_queries,
                                                       add, false, scope, scope_queries);
      if (!res.committed) {
        report_error(res.error, res.unknown_query);
        return true;
      }
      const char* action_str =
          is_bl ? (add ? "block" : "unblock") : (add ? "allow" : "remove");
      log_activity(state, "guild_squad_policy",
                   std::string("{\"action\":\"") + action_str + "\",\"scope\":\"" + scope_name() +
                       "\",\"affected\":" + std::to_string(res.affected_guild_labels.size()) +
                       ",\"targetTag\":" + core::quote_json(res.target_guild_tag) +
                       ",\"targetName\":" + core::quote_json(res.target_guild_name) + "}");
      const auto targets_joined = join_labels(res.target_guild_labels);
      std::string zh_detail;
      std::string en_detail;
      if (is_bl) {
        zh_detail = add ? ("已将 " + targets_joined + " 加入黑名单（已启用黑名单模式）。")
                        : ("已将 " + targets_joined + " 移出黑名单。");
        en_detail = add ? ("Blacklisted " + targets_joined + " (blacklist mode active).")
                        : ("Unblocked " + targets_joined + ".");
      } else {
        zh_detail = add ? ("已将 " + targets_joined + " 加入白名单（已启用白名单模式）。")
                        : ("已将 " + targets_joined + " 移出白名单。");
        en_detail = add ? ("Whitelisted " + targets_joined + " (whitelist mode active).")
                        : ("Removed " + targets_joined + " from whitelist.");
      }
      std::string msg =
          (zh ? "[公会组队] " : "[Guild Squad] ") + format_batch_prefix(res) +
          (zh ? zh_detail : en_detail);
      if (scope == store::GuildSquadScope::self) {
        if (is_bl) {
          msg += (zh ? "当前黑名单：" : " Blocked: ") + join_labels(res.blacklist_labels);
        } else {
          msg += (zh ? "当前白名单：" : " Allowed: ") + join_labels(res.whitelist_labels);
        }
      }
      social_notice(state, msg);
      notify_batch_leaders(res, zh_detail, en_detail);
      return true;
    }
    usage();
    return true;
  }

  if (is_guild_unmerge_cmd) {
    const bool zh = is_zh_language(state.language);
    std::string sub_query;
    if (tokens.size() >= 2) {
      for (std::size_t i = 1; i < tokens.size(); ++i) {
        if (i > 1) sub_query += ' ';
        sub_query += tokens[i];
      }
    }
    const auto unmerged = guests_.unmerge_guild(state.identity, sub_query);
    if (!unmerged.committed) {
      switch (unmerged.error) {
        case store::SocialError::not_in_guild:
          queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
          break;
        case store::SocialError::must_be_leader:
          queue_social(state, localized_notice("Chat/CommandError/MustBeLeaderToDoThat"));
          break;
        case store::SocialError::guild_not_affiliated:
          social_notice(state, zh ? "[公会合并] 当前公会没有隶属关系。"
                                  : "[Guild Merge] No affiliated guild to detach.");
          break;
        case store::SocialError::sub_guild_required:
        case store::SocialError::sub_guild_not_found: {
          std::string list;
          for (std::size_t i = 0; i < unmerged.available_sub_guilds.size(); ++i) {
            if (i > 0) list += ", ";
            list += unmerged.available_sub_guilds[i];
          }
          social_notice(state, zh ? "[公会合并] 请指定附属公会：/guild-unmerge <名|TAG|会长>"
                                  : "[Guild Merge] Specify sub-guild: /guild-unmerge <name|tag|leader>");
          if (!list.empty()) {
            social_notice(state, (zh ? "[公会合并] 当前附属：" : "[Guild Merge] Affiliated: ") + list);
          }
          break;
        }
        default:
          queue_social(state, localized_notice(guild_error(GuildAction::other, unmerged.error)));
          break;
      }
      return true;
    }
    log_activity(state, "guild_unmerge",
                 "{\"sub\":" + core::quote_json(unmerged.source_guild_name) +
                     ",\"parent\":" + core::quote_json(unmerged.target_guild_name) + "}");
    for (const auto& account : unmerged.alliance_accounts) {
      if (auto player = present(account)) {
        player->guild_page = 0;
        const bool mzh = is_zh_language(player->language);
        const auto msg =
            mzh ? "[公会合并] [" + unmerged.source_guild_tag + "] " +
                      unmerged.source_guild_name + " 已与 [" + unmerged.target_guild_tag + "] " +
                      unmerged.target_guild_name + " 解除隶属。"
                : "[Guild Merge] [" + unmerged.source_guild_tag + "] " +
                      unmerged.source_guild_name + " detached from [" + unmerged.target_guild_tag +
                      "] " + unmerged.target_guild_name + ".";
        queue_social(*player, wire::notice_command(msg, {255, 224, 102}));
      }
    }
    return true;
  }

  if (is_guild_merge_cmd || is_guild_merge_accept_cmd || is_guild_merge_decline_cmd ||
      is_guild_merge_cancel_cmd) {
    const auto now = std::chrono::steady_clock::now();
    std::erase_if(guild_merge_requests_, [&](const auto& entry) {
      return entry.second.expires <= now;
    });
    const bool zh = is_zh_language(state.language);
    if (is_guild_merge_cancel_cmd) {
      std::size_t cancelled = 0;
      for (auto it = guild_merge_requests_.begin(); it != guild_merge_requests_.end();) {
        if (it->second.initiator == state.identity) {
          if (auto target_session = present(it->first)) {
            const bool tzh = is_zh_language(target_session->language);
            social_notice(*target_session,
                          tzh ? "[公会合并] 对方会长已取消隶属合并申请。"
                              : "[Guild Merge] The initiating leader cancelled the affiliation request.");
          }
          it = guild_merge_requests_.erase(it);
          ++cancelled;
        } else {
          ++it;
        }
      }
      social_notice(state, cancelled > 0
                               ? (zh ? "[公会合并] 已取消你发起的合并申请。"
                                     : "[Guild Merge] Cancelled your pending guild merge request.")
                               : (zh ? "[公会合并] 当前没有待处理的合并申请。"
                                     : "[Guild Merge] You have no pending guild merge request."));
      return true;
    }
    if (is_guild_merge_decline_cmd) {
      const auto it = guild_merge_requests_.find(state.identity);
      if (it == guild_merge_requests_.end()) {
        social_notice(state, zh ? "[公会合并] 当前没有收到有效的合并申请。"
                                : "[Guild Merge] No active guild merge request to decline.");
        return true;
      }
      const auto initiator = it->second.initiator;
      guild_merge_requests_.erase(it);
      social_notice(state, zh ? "[公会合并] 已拒绝公会合并申请。"
                              : "[Guild Merge] Declined the guild merge request.");
      if (auto init_session = present(initiator)) {
        const bool izh = is_zh_language(init_session->language);
        social_notice(*init_session,
                      izh ? "[公会合并] " + state.name + " 拒绝了你的公会合并申请。"
                          : "[Guild Merge] " + state.name + " declined your guild merge request.");
      }
      return true;
    }
    if (is_guild_merge_accept_cmd) {
      const auto it = guild_merge_requests_.find(state.identity);
      if (it == guild_merge_requests_.end()) {
        social_notice(state, zh ? "[公会合并] 当前没有收到有效的合并申请（可能已过期）。"
                                : "[Guild Merge] No active guild merge request (it may have expired).");
        return true;
      }
      const auto req = it->second;
      const auto initiator_guild = guests_.guild(req.initiator);
      const auto target_guild = guests_.guild(state.identity);
      if (!initiator_guild || !target_guild || initiator_guild->id != req.initiator_guild_id ||
          target_guild->id != req.target_guild_id || initiator_guild->leader != req.initiator ||
          target_guild->leader != state.identity) {
        guild_merge_requests_.erase(it);
        social_notice(state, zh ? "[公会合并] 公会或会长信息已变动，合并申请已失效。"
                                : "[Guild Merge] Guild or leadership changed; merge request expired.");
        return true;
      }
      const auto merged = guests_.merge_guilds(req.initiator, state.identity);
      if (!merged.committed) {
        if (merged.error == store::SocialError::guild_full) {
          social_notice(state,
                        zh ? "[公会合并] 合并失败：联盟总人数超过上限（" +
                                 std::to_string(store::limits::maximum_guild_members) + " 人）。"
                           : "[Guild Merge] Failed: combined alliance members exceed the limit (" +
                                 std::to_string(store::limits::maximum_guild_members) + ").");
        } else if (merged.error == store::SocialError::guild_already_affiliated) {
          social_notice(state, zh ? "[公会合并] 合并失败：一方已是隶属公会，不支持多层嵌套。"
                                  : "[Guild Merge] Failed: one of the guilds is already affiliated (nested sub-guilds are not allowed).");
        } else if (merged.error == store::SocialError::guild_has_affiliates) {
          social_notice(state, zh ? "[公会合并] 合并失败：贵公会已拥有隶属公会，需先解除后再挂靠其他公会。"
                                  : "[Guild Merge] Failed: your guild already has affiliated sub-guilds; detach them first.");
        } else {
          queue_social(state, localized_notice(guild_error(GuildAction::other, merged.error)));
        }
        return true;
      }
      guild_merge_requests_.erase(it);
      std::erase_if(guild_merge_requests_, [&](const auto& entry) {
        return entry.first == req.initiator || entry.second.initiator == state.identity ||
               entry.second.initiator == req.initiator;
      });
      log_activity(state, "guild_merge",
                   "{\"sub\":" + core::quote_json(merged.source_guild_name) +
                       ",\"parent\":" + core::quote_json(merged.target_guild_name) +
                       ",\"members\":" + std::to_string(merged.migrated_accounts.size()) + "}");
      for (const auto& account : merged.alliance_accounts) {
        if (auto player = present(account)) {
          player->guild_page = 0;
          const bool mzh = is_zh_language(player->language);
          const auto line1 =
              mzh ? "[公会合并] [" + merged.source_guild_tag + "] " +
                        merged.source_guild_name + " 已成为 [" + merged.target_guild_tag + "] " +
                        merged.target_guild_name + " 的附属公会！"
                  : "[Guild Merge] [" + merged.source_guild_tag + "] " +
                        merged.source_guild_name + " is now a sub-guild of [" +
                        merged.target_guild_tag + "] " + merged.target_guild_name + "!";
          const auto line2 =
              mzh ? "[公会合并] 共用列表与公会聊天，随时可用 /guild-unmerge 解除。"
                  : "[Guild Merge] Shared roster & chat; use /guild-unmerge to detach.";
          queue_social(*player, wire::notice_command(line1, {126, 239, 109}));
          queue_social(*player, wire::notice_command(line2, {126, 239, 109}));
        }
      }
      return true;
    }
    // /guild-merge <target_leader>
    if (tokens.size() != 2) {
      social_notice(state, zh ? "用法：/guild-merge <对方会长昵称>"
                              : "Usage: /guild-merge <target_leader>");
      social_notice(state, zh ? "同意 /guild-merge-accept | 拒绝 -decline | 取消 -cancel | 解除 /guild-unmerge"
                              : "/guild-merge-accept | -decline | -cancel | /guild-unmerge");
      return true;
    }
    const auto my_guild = guests_.guild(state.identity);
    if (!my_guild) {
      queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
      return true;
    }
    if (my_guild->leader != state.identity) {
      queue_social(state, localized_notice("Chat/CommandError/MustBeLeaderToDoThat"));
      return true;
    }
    if (!my_guild->parent_guild_id.empty()) {
      social_notice(state, zh ? "[公会合并] 隶属公会不能再接收下级隶属公会。"
                              : "[Guild Merge] An affiliated sub-guild cannot accept its own sub-guilds.");
      return true;
    }
    const auto target = social_target(tokens[1]);
    if (!target) {
      queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
      return true;
    }
    if (*target == state.identity) {
      queue_social(state, localized_notice("Chat/CommandError/TargetSelf"));
      return true;
    }
    auto target_session = present(*target);
    if (!target_session) {
      social_notice(state, zh ? "[公会合并] 目标会长当前不在线。"
                              : "[Guild Merge] Target leader is not online.");
      return true;
    }
    const auto target_guild = guests_.guild(*target);
    if (!target_guild || target_guild->leader != *target) {
      social_notice(state, zh ? "[公会合并] 对方不是其他公会的会长。"
                              : "[Guild Merge] Target player is not a guild leader.");
      return true;
    }
    if (target_guild->id == my_guild->id) {
      social_notice(state, zh ? "[公会合并] 你们已在同一个公会中。"
                              : "[Guild Merge] You are already in the same guild.");
      return true;
    }
    if (!target_guild->parent_guild_id.empty()) {
      social_notice(state, zh ? "[公会合并] 对方公会已是其他公会的隶属公会。"
                              : "[Guild Merge] Target guild is already affiliated with another guild.");
      return true;
    }
    if (!target_guild->sub_guild_names.empty()) {
      social_notice(state, zh ? "[公会合并] 对方公会下已有隶属公会，不支持多层嵌套。"
                              : "[Guild Merge] Target guild already has sub-guilds; nested affiliation is not allowed.");
      return true;
    }
    const auto combined_size = my_guild->roster_members().size() + target_guild->members.size();
    if (combined_size > store::limits::maximum_guild_members) {
      social_notice(state,
                    zh ? "[公会合并] 无法发起：联盟总人数（" + std::to_string(combined_size) +
                             "）超过上限 " + std::to_string(store::limits::maximum_guild_members) + " 人。"
                       : "[Guild Merge] Cannot affiliate: combined alliance size (" +
                             std::to_string(combined_size) + ") exceeds limit " +
                             std::to_string(store::limits::maximum_guild_members) + ".");
      return true;
    }
    guild_merge_requests_[*target] = GuildMergeRequest{
        state.identity, my_guild->id, target_guild->id, now + std::chrono::minutes(5)};
    social_notice(
        state,
        zh ? "[公会合并] 已向 [" + target_guild->tag + "] " + target_guild->name + " (" +
                 target_session->name + ") 发送附属合并申请（5分钟有效）。"
           : "[Guild Merge] Sent sub-guild invite to [" + target_guild->tag + "] " +
                 target_guild->name + " (" + target_session->name + ", 5m).");
    const bool tzh = is_zh_language(target_session->language);
    queue_social(
        *target_session,
        wire::notice_command(
            tzh ? "[公会合并] [" + my_guild->tag + "] " + my_guild->name + " (" + state.name +
                      ") 邀请贵公会成为附属公会。"
                : "[Guild Merge] [" + my_guild->tag + "] " + my_guild->name + " (" + state.name +
                      ") invited your guild as sub-guild.",
            {255, 224, 102}));
    queue_social(
        *target_session,
        wire::notice_command(
            tzh ? "[公会合并] 输入 /guild-merge-accept 同意，或 /guild-merge-decline 拒绝（5分钟有效）。"
                : "[Guild Merge] Type /guild-merge-accept or /guild-merge-decline (5m).",
            {255, 224, 102}));
    return true;
  }

  if (is_guild_leave_cmd) {
    const auto previous = guests_.guild(state.identity);
    const auto outcome = guests_.leave_guild(state.identity);
    if (outcome.committed) {
      queue_social(state, localized_notice("Chat/Guild/Left"));
      if (previous) {
        const auto notice = localized_notice("Chat/Guild/PlayerLeft", {state.name});
        for (const auto& member : previous->members) {
          if (member.account != state.identity) {
            if (auto player = present(member.account)) queue_social(*player, notice);
          }
        }
      }
    } else if (outcome.error == store::SocialError::leader_cannot_leave) {
      queue_social(state, localized_notice("Chat/CommandError/GuildLeaderCannotLeave"));
    } else {
      queue_social(state, localized_notice(guild_error(GuildAction::other, outcome.error)));
    }
    return true;
  }

  if (is_officers_cmd || is_guild_page_cmd) {
    const auto guild = guests_.guild(state.identity);
    if (!guild) {
      queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
      return true;
    }
    const auto total = guild->roster_members().size();
    const auto page_count = std::max<std::size_t>(
        1, (total + wire::limits::guild_capacity - 1) / wire::limits::guild_capacity);
    if (is_guild_page_cmd && tokens.size() >= 2) {
      std::size_t requested{};
      const auto& arg = tokens[1];
      const auto [end, ec] = std::from_chars(arg.data(), arg.data() + arg.size(), requested);
      if (ec != std::errc{} || end != arg.data() + arg.size() || requested < 1 ||
          requested > page_count) {
        social_notice(state, "页码无效，当前公会共有 " + std::to_string(page_count) + " 页。");
        return true;
      }
      state.guild_page = requested - 1;
      social_notice(state, "已切换公会成员列表至第 " + std::to_string(requested) + "/" +
                               std::to_string(page_count) + " 页（共 " + std::to_string(total) +
                               "/" + std::to_string(store::limits::maximum_guild_members) + " 人）。");
      return true;
    }
    std::string leader_name;
    std::vector<std::string> officers;
    for (const auto& member : guild->members) {
      if (member.account == guild->leader) leader_name = member.name;
      else if (member.officer) officers.push_back(member.name);
    }
    std::string summary = "[" + guild->display_tag() + "] " + guild->name + " | 成员 " +
                          std::to_string(total) + "/" +
                          std::to_string(store::limits::maximum_guild_members) + " | 官员 " +
                          std::to_string(officers.size()) + "/" +
                          std::to_string(store::limits::maximum_guild_officers) + " | 会长: " +
                          leader_name;
    social_notice(state, summary);
    if (!guild->parent_guild_name.empty()) {
      social_notice(state, "主公会: [" + guild->parent_guild_tag + "] " + guild->parent_guild_name);
    } else if (!guild->sub_guild_names.empty()) {
      std::string subs_line = "附属公会: ";
      for (std::size_t i = 0; i < guild->sub_guild_names.size(); ++i) {
        if (i > 0) subs_line += ", ";
        subs_line += guild->sub_guild_names[i];
      }
      social_notice(state, subs_line);
    }
    if (!officers.empty()) {
      std::string off_line = "官员: ";
      for (std::size_t i = 0; i < officers.size(); ++i) {
        if (i > 0) off_line += ", ";
        off_line += officers[i];
      }
      social_notice(state, off_line);
    }
    if (guild->squad_policy != store::GuildSquadPolicy::open) {
      std::string sq_line = guild->squad_policy == store::GuildSquadPolicy::outbound_only
                                ? "跨会组队: 单向（仅本会可向外发起）"
                                : (guild->squad_policy == store::GuildSquadPolicy::blacklist
                                       ? "跨会组队: 黑名单"
                                       : "跨会组队: 白名单");
      const auto& active_labels = guild->squad_policy == store::GuildSquadPolicy::blacklist
                                      ? guild->squad_blacklist_labels
                                      : guild->squad_whitelist_labels;
      if (!active_labels.empty()) {
        sq_line += " [";
        for (std::size_t i = 0; i < active_labels.size(); ++i) {
          if (i > 0) sq_line += ", ";
          sq_line += active_labels[i];
        }
        sq_line += "]";
      }
      social_notice(state, sq_line);
    }
    return true;
  }

  if (is_gkick_cmd) {
    if (tokens.size() != 2) {
      social_notice(state, "用法：/gkick <成员昵称>");
      return true;
    }
    const auto target = social_target(tokens[1]);
    if (!target) {
      queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
      return true;
    }
    if (*target == state.identity) {
      queue_social(state, localized_notice("Chat/CommandError/GuildCannotKickSelf"));
      return true;
    }
    const auto outcome = guests_.kick_guild(state.identity, *target);
    if (outcome.committed) {
      queue_social(state, localized_notice("Chat/Guild/Kicked"));
      const auto target_name = guests_.name(*target);
      if (const auto guild = guests_.guild(state.identity)) {
        for (const auto& member : guild->roster_members()) {
          if (member.account != state.identity) {
            if (auto player = present(member.account)) {
              queue_social(*player, localized_notice("Chat/Guild/PlayerLeft", {target_name}));
            }
          }
        }
      }
      if (auto player = present(*target)) queue_social(*player, localized_notice("Chat/Guild/Left"));
    } else if (outcome.error == store::SocialError::cannot_kick_officer_or_leader) {
      social_notice(state, "官员不能踢出会长或其他官员。");
    } else if (outcome.error == store::SocialError::target_not_in_guild) {
      const auto guild = guests_.guild(state.identity);
      const bool in_alliance =
          guild && std::ranges::any_of(guild->roster_members(),
                                       [&](const auto& m) { return m.account == *target; });
      if (in_alliance) {
        const bool zh = is_zh_language(state.language);
        social_notice(state, zh ? "只能踢本公会成员；解除隶属请用 /guild-unmerge。"
                                : "Can only kick own guild members; use /guild-unmerge to detach.");
      } else {
        queue_social(state, localized_notice(guild_error(GuildAction::other, outcome.error)));
      }
    } else {
      queue_social(state, localized_notice(guild_error(GuildAction::other, outcome.error)));
    }
    return true;
  }

  // /officer add/remove <name>, /promote <name>, /demote <name>
  bool promote = false;
  std::string target_arg;
  if (cmd == "/promote" || cmd == "/demote") {
    if (tokens.size() != 2) {
      social_notice(state, "用法：" + cmd + " <成员昵称>");
      return true;
    }
    promote = cmd == "/promote";
    target_arg = tokens[1];
  } else {
    if (tokens.size() != 3) {
      social_notice(state, "用法：/officer add <昵称> | /officer remove <昵称> | /officers");
      return true;
    }
    const auto sub = lower_ascii(tokens[1]);
    if (sub == "add" || sub == "promote") {
      promote = true;
    } else if (sub == "remove" || sub == "rm" || sub == "demote") {
      promote = false;
    } else {
      social_notice(state, "用法：/officer add <昵称> | /officer remove <昵称> | /officers");
      return true;
    }
    target_arg = tokens[2];
  }
  const auto target = social_target(target_arg);
  if (!target) {
    queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
    return true;
  }
  const auto outcome = guests_.set_guild_officer(state.identity, *target, promote);
  if (outcome.committed) {
    const auto target_name = guests_.name(*target);
    const auto msg = promote ? "[Guild] " + target_name + " has been promoted to Officer."
                             : "[Guild] " + target_name + " is no longer an Officer.";
    notify_guild_all(guests_.guild(state.identity),
                     wire::notice_command(msg, {126, 239, 109}));
    return true;
  }
  switch (outcome.error) {
    case store::SocialError::not_in_guild:
      queue_social(state, localized_notice("Chat/CommandError/NotInGuild"));
      break;
    case store::SocialError::must_be_leader:
      queue_social(state, localized_notice("Chat/CommandError/MustBeLeaderToDoThat"));
      break;
    case store::SocialError::target_self:
      queue_social(state, localized_notice("Chat/CommandError/TargetSelf"));
      break;
    case store::SocialError::target_not_in_guild:
      queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
      break;
    case store::SocialError::officer_limit_reached:
      social_notice(state, "公会官员已达上限（" +
                               std::to_string(store::limits::maximum_guild_officers) + " 人）。");
      break;
    case store::SocialError::already_officer:
      social_notice(state, "该成员已经是公会官员。");
      break;
    case store::SocialError::not_officer:
      social_notice(state, "该成员当前不是公会官员。");
      break;
    default:
      queue_social(state, localized_notice("Chat/CommandError/InternalError"));
      break;
  }
  return true;
}

void Sessions::chat_message(LogicalSession& state, std::string message, ChatChannel channel,
                            const std::string& target) {
  if (!core::valid_message(message)) {
    social_notice(state, "Message is empty, too long, or contains invalid text.");
    return;
  }
  // Recognized commands are private even if the global channel is selected.
  if (message.starts_with('!') && handle_admin_chat_command(state, message)) {
    return;
  }
  if (message.starts_with('/') && handle_guild_chat_command(state, message)) {
    return;
  }
  if (message.starts_with('/') && handle_native_admin_slash_command(state, message)) {
    return;
  }
  const bool is_admin = guests_.is_admin(state.identity);
  if ((channel == ChatChannel::global || channel == ChatChannel::map) && !is_admin) {
    social_notice(state, channel == ChatChannel::global
                             ? "Global broadcasts require administrator permission."
                             : "Map broadcasts require administrator permission.");
    return;
  }
  if ((channel == ChatChannel::local || channel == ChatChannel::whisper ||
       channel == ChatChannel::guild) &&
      state.world && !state.playing && !is_admin) {
    record_social_activity(state, true, std::chrono::steady_clock::now());
    queue_social(state, localized_notice("Chat/CommandError/MustHaveFlower"));
    return;
  }
  if (channel == ChatChannel::whisper && !state.social_settings.whispers) {
    social_notice(state, "Enable whispers in settings before sending one.");
    return;
  }
  std::vector<std::shared_ptr<LogicalSession>> recipients;
  if (channel == ChatChannel::whisper) {
    const auto identity = social_target(target);
    auto recipient = identity ? online(*identity) : nullptr;
    if (!recipient || recipient.get() == &state) {
      social_notice(state, "Whisper target is unavailable.");
      return;
    }
    recipients.push_back(std::move(recipient));
  } else if (channel == ChatChannel::squad) {
    const auto membership = squad_members_.find(state.identity);
    if (membership == squad_members_.end()) {
      queue_social(state, localized_notice("Chat/SquadChannelNotInSquad"));
      return;
    }
    if (state.world && !state.playing && !is_admin) {
      queue_social(state, localized_notice("Chat/CommandError/MustHaveFlower"));
      return;
    }
    for (const auto& identity : squads_.at(membership->second).members) {
      if (auto recipient = present(identity)) recipients.push_back(std::move(recipient));
    }
  } else if (channel == ChatChannel::guild) {
    const auto guild = guests_.guild(state.identity);
    if (!guild) {
      queue_social(state, localized_notice("Chat/GuildChannelNotInGuild"));
      return;
    }
    if (!state.social_settings.guild_chat) {
      queue_social(state, localized_notice("Chat/GuildChannelDisabled"));
      return;
    }
    for (const auto& member : guild->roster_members()) {
      if (auto recipient = present(member.account)) recipients.push_back(std::move(recipient));
    }
  } else {
    for (const auto& [identity, weak] : by_identity_) {
      (void)identity;
      if (auto recipient = weak.lock(); recipient && !recipient->connections.empty() &&
          (channel == ChatChannel::global ||
           (channel == ChatChannel::map && recipient->world == state.world) ||
           (channel == ChatChannel::local && nearby(state, *recipient)))) {
        recipients.push_back(std::move(recipient));
      }
    }
  }
  if ((channel == ChatChannel::local || channel == ChatChannel::whisper) && !is_admin &&
      !guests_.has_credentials(state.identity)) {
    const auto sender_level = guests_.level(state.identity);
    const bool has_other_recipient = std::any_of(
        recipients.begin(), recipients.end(),
        [&](const auto& recipient) { return recipient && recipient.get() != &state; });
    if (has_other_recipient) {
      if (sender_level < 4) {
        queue_social(state, localized_notice("Chat/GuestTooChatty", {4}));
        return;
      }
      if (!state.chat_gameplay_verified) {
        state.chat_gameplay_verified = guests_.has_gameplay_progress(state.identity);
        if (!state.chat_gameplay_verified) {
          social_notice(state, "Defeat at least one mob before chatting with other players as a guest.");
          return;
        }
      }
    }
  }
  wire::SocialChat chat;
  chat.channel = static_cast<std::uint32_t>(channel);
  chat.message = message;
  chat.sender_name = display_name(state);
  chat.sender_guild_tag = guests_.guild_tag(state.identity);
  chat.level = guests_.level(state.identity);
  if (channel == ChatChannel::whisper) chat.whisper_target = display_name(*recipients.front());
  const auto sender_social_id = social_id(
      state.public_id.empty() ? store::public_account_id(state.identity) : state.public_id);
  std::size_t delivered{};
  for (const auto& recipient : recipients) {
    const auto& settings = recipient->social_settings;
    if ((channel == ChatChannel::local && !settings.local_chat) ||
        (channel == ChatChannel::squad && !settings.squad_chat) ||
        (channel == ChatChannel::guild && !settings.guild_chat) ||
        (channel == ChatChannel::whisper && !settings.whispers)) continue;
    const auto blocked = guests_.blocked_accounts(recipient->identity);
    if (std::find(blocked.begin(), blocked.end(), state.identity) != blocked.end()) continue;
    const auto flower = recipient->world == state.world
                            ? recipient->wire_handles.find(state.body) : recipient->wire_handles.end();
    chat.sender_flower = flower == recipient->wire_handles.end() ? 0 : flower->second;
    // f2418 compares sender_id with the local view entity (own yellow) and with
    // squad_member_ids (teammate pink), while the overhead bubble independently
    // attaches to sender_flower.
    chat.sender_id = recipient.get() == &state ? view_handle : sender_social_id;
    chat.bubble_position = state.playing && chat.sender_flower
                               ? std::optional{social_position(state)} : std::nullopt;
    chat.bubble_region = chat.bubble_position ? region_handle : 0;
    queue_social(*recipient, wire::chat_message_command(chat));
    ++delivered;
  }
  if (channel == ChatChannel::whisper) {
    if (!delivered) social_notice(state, "Whisper target is unavailable.");
    else {
      chat.sender_flower = state.playing ? state.entity_handle : 0;
      chat.sender_id = view_handle;
      chat.bubble_position = state.playing ? std::optional{social_position(state)} : std::nullopt;
      chat.bubble_region = chat.bubble_position ? region_handle : 0;
      queue_social(state, wire::chat_message_command(chat));
    }
  }
  if (channel == ChatChannel::global) {
    guests_.admin_record_audit(
        state.identity, "notice",
        "全服聊天（" + std::to_string(delivered) + " 人接收）：" + message,
        "Global", "全服频道", false, "");
  }
  log_activity(state, "chat",
               "{\"channel\":" + std::to_string(static_cast<std::uint32_t>(channel)) +
                   ",\"delivered\":" + std::to_string(delivered) +
                   (target.empty() ? std::string{} : ",\"target\":" + core::quote_json(target)) +
                   ",\"msg\":" + core::quote_json(message) + "}");
  ++state.chat_messages;
}

bool Sessions::invite_squad(LogicalSession& state, const std::string& target) {
  auto recipient = present(target);
  if (!recipient) {
    queue_social(state, localized_notice("Chat/CommandError/TargetDisconnected"));
    return false;
  }
  if (!squads_allowed(read_world(social_world(state))) ||
      !squads_allowed(read_world(social_world(*recipient)))) {
    queue_social(state, localized_notice("Chat/CommandError/SquadsNotAllowedInThisMode"));
    return false;
  }
  if (!allow_split_squads()) {
    if (state.is_split()) {
      queue_social(state, localized_notice("Chat/Squad/Error/SplittedCannotSquad"));
      return false;
    }
    if (recipient->is_split()) {
      queue_social(state, localized_notice("Chat/Squad/Error/CannotInviteSplitted"));
      return false;
    }
  }
  if (!squad_eligible(state)) {
    queue_social(state, localized_notice("Chat/CommandError/MustHaveFlower"));
    return false;
  }
  if (!squad_eligible(*recipient)) {
    queue_social(state, localized_notice("Chat/CommandError/TargetMustHaveFlower"));
    return false;
  }
  if (social_world(state) != social_world(*recipient) ||
      !recipient->social_settings.receive_squad_invites) {
    queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
    return false;
  }
  const auto blocked = guests_.blocked_accounts(target);
  if (std::find(blocked.begin(), blocked.end(), state.identity) != blocked.end()) {
    queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
    return false;
  }
  if (!guests_.guild_allows_incoming_squad(target, state.identity)) {
    const bool zh = is_zh_language(state.language);
    queue_social(
        state,
        wire::notice_command(
            zh ? "[公会组队] 对方公会已设置组队限制（单向/白名单/黑名单），无法向其发起组队。"
               : "[Guild Squad] Target guild's squad policy does not allow invites from your guild.",
            squad_error_color));
    return false;
  }
  const auto level = guests_.level(state.identity);
  const auto target_level = guests_.level(target);
  if (std::max(level, target_level) - std::min(level, target_level) > guests_.squad_level_limit()) {
    queue_social(state, localized_notice("Chat/CommandError/SquadIncompatibleLevels"));
    return false;
  }
  if (target == state.identity) {
    queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    return false;
  }
  const auto membership = squad_members_.find(state.identity);
  const auto target_membership = squad_members_.find(target);
  const bool sender_in_squad = membership != squad_members_.end();
  const bool target_in_squad = target_membership != squad_members_.end();
  std::size_t sender_size = 1;
  std::size_t target_size = 1;
  const std::size_t sender_slots =
      sender_in_squad ? squad_total_slots(squads_.at(membership->second))
                      : squad_member_slots(state.identity);
  const std::size_t target_slots =
      target_in_squad ? squad_total_slots(squads_.at(target_membership->second))
                      : squad_member_slots(target);
  if (sender_in_squad && target_in_squad) {
    if (membership->second == target_membership->second) {
      queue_social(state, localized_notice("Chat/Squad/Error/AlreadyHasSquad"));
      return false;
    }
    sender_size = squads_.at(membership->second).members.size();
    target_size = squads_.at(target_membership->second).members.size();
    if (sender_size + target_size > wire::limits::squad_capacity ||
        sender_slots + target_slots > wire::limits::squad_capacity) {
      if (sender_size >= wire::limits::squad_capacity ||
          sender_slots >= wire::limits::squad_capacity) {
        queue_social(state, localized_notice("Chat/CommandError/SquadFull"));
      } else if (target_size >= wire::limits::squad_capacity ||
                 target_slots >= wire::limits::squad_capacity) {
        queue_social(state, localized_notice("Chat/CommandError/OtherPlayerSquadFull"));
      } else {
        queue_social(state, wire::notice_command(
                                squad_merge_overflow_text(state.language,
                                                          std::max(sender_size, sender_slots),
                                                          std::max(target_size, target_slots),
                                                          wire::limits::squad_capacity),
                                squad_error_color));
      }
      return false;
    }
  } else if (sender_in_squad) {
    sender_size = squads_.at(membership->second).members.size();
    if (sender_size + 1 > wire::limits::squad_capacity ||
        sender_slots + target_slots > wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/CommandError/SquadFull"));
      return false;
    }
  } else if (target_in_squad) {
    target_size = squads_.at(target_membership->second).members.size();
    if (target_size + 1 > wire::limits::squad_capacity ||
        target_slots + sender_slots > wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/CommandError/OtherPlayerSquadFull"));
      return false;
    }
  } else if (sender_slots + target_slots > wire::limits::squad_capacity) {
    queue_social(state, localized_notice("Chat/CommandError/SquadFull"));
    return false;
  }
  const auto existing = squad_invites_.find(target);
  if (existing != squad_invites_.end() && existing->second.expires > std::chrono::steady_clock::now()) {
    queue_social(state, localized_notice("Chat/Squad/Error/PendingInvite"));
    return false;
  }
  const auto squad_id = sender_in_squad ? membership->second : std::uint64_t{0};
  squad_invites_[target] = {squad_id, state.identity, squad_scope(social_world(state)),
                           std::chrono::steady_clock::now() + invitation_lifetime};
  if (sender_in_squad && target_in_squad) {
    queue_social(state, wire::notice_command(
                            squad_merge_request_sent_text(state.language, display_name(*recipient),
                                                          sender_size, target_size),
                            squad_notice_color));
    queue_social(*recipient, wire::notice_command(
                                 squad_merge_request_received_text(
                                     recipient->language, display_name(state), sender_size, target_size),
                                 squad_notice_color));
  } else if (!sender_in_squad && target_in_squad) {
    queue_social(state, wire::notice_command(
                            squad_join_request_sent_text(state.language, display_name(*recipient)),
                            squad_notice_color));
    queue_social(*recipient, wire::notice_command(
                                 squad_join_request_received_text(recipient->language, display_name(state)),
                                 squad_notice_color));
  } else {
    queue_social(state, localized_notice("Chat/Squad/InviteSent", {display_name(*recipient)}));
    queue_social(*recipient, localized_notice("UI/Squad/Invited2", {display_name(state)}));
  }
  return true;
}
void Sessions::join_squad(Squad& squad, LogicalSession& state) {
  squad_invites_.erase(state.identity);
  std::erase_if(squad_invites_, [&](const auto& entry) {
    return entry.second.inviter == state.identity && entry.second.squad == 0;
  });
  const auto joined = localized_notice("Chat/Squad/MemberJoined", {display_name(state)});
  for (const auto& member : squad.members) {
    if (auto recipient = present(member)) queue_social(*recipient, joined);
  }
  squad.members.push_back(state.identity);
  squad_members_[state.identity] = squad.id;
  queue_social(state, localized_notice("Chat/Squad/Joined"));
}
void Sessions::accept_squad(LogicalSession& state) {
  const bool allow_split = allow_split_squads();
  if (!allow_split && state.is_split()) {
    squad_invites_.erase(state.identity);
    queue_social(state, localized_notice("Chat/Squad/Error/SplittedCannotSquad"));
    return;
  }
  if (!squads_allowed(read_world(social_world(state)))) {
    squad_invites_.erase(state.identity);
    queue_social(state, localized_notice("Chat/Squad/Error/NotAllowed"));
    return;
  }
  const auto invite = squad_invites_.find(state.identity);
  if (invite == squad_invites_.end() || invite->second.expires <= std::chrono::steady_clock::now() ||
      (invite->second.squad && !squads_.contains(invite->second.squad))) {
    squad_invites_.erase(state.identity);
    queue_social(state, localized_notice("Chat/Squad/Error/InviteExpired"));
    return;
  }
  const auto inviter = present(invite->second.inviter);
  if (!inviter) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/CommandError/TargetDisconnected"));
    return;
  }
  if (!allow_split && inviter->is_split()) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/CannotInviteSplitted"));
    return;
  }
  const auto inviter_membership = squad_members_.find(invite->second.inviter);
  const auto inviter_squad_id = invite->second.squad
                                    ? invite->second.squad
                                    : (inviter_membership != squad_members_.end()
                                           ? inviter_membership->second
                                           : std::uint64_t{0});
  if (invite->second.squad &&
      (inviter_membership == squad_members_.end() ||
       inviter_membership->second != invite->second.squad)) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    return;
  }
  const auto recipient_membership = squad_members_.find(state.identity);
  const auto recipient_squad_id =
      recipient_membership != squad_members_.end() ? recipient_membership->second : std::uint64_t{0};
  if (inviter_squad_id && recipient_squad_id && inviter_squad_id == recipient_squad_id) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    return;
  }
  const std::size_t inviter_slots =
      inviter_squad_id ? squad_total_slots(squads_.at(inviter_squad_id))
                       : squad_member_slots(inviter->identity);
  const std::size_t recipient_slots =
      recipient_squad_id ? squad_total_slots(squads_.at(recipient_squad_id))
                         : squad_member_slots(state.identity);
  if (inviter_squad_id && recipient_squad_id) {
    const auto inviter_size = squads_.at(inviter_squad_id).members.size();
    const auto recipient_size = squads_.at(recipient_squad_id).members.size();
    if (inviter_size + recipient_size > wire::limits::squad_capacity ||
        inviter_slots + recipient_slots > wire::limits::squad_capacity) {
      squad_invites_.erase(invite);
      if (inviter_size < wire::limits::squad_capacity &&
          recipient_size < wire::limits::squad_capacity &&
          inviter_slots < wire::limits::squad_capacity &&
          recipient_slots < wire::limits::squad_capacity) {
        queue_social(state, wire::notice_command(
                                squad_merge_overflow_text(state.language,
                                                          std::max(recipient_size, recipient_slots),
                                                          std::max(inviter_size, inviter_slots),
                                                          wire::limits::squad_capacity),
                                squad_error_color));
      } else {
        queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      }
      return;
    }
  } else if (inviter_squad_id) {
    if (squads_.at(inviter_squad_id).members.size() + 1 > wire::limits::squad_capacity ||
        inviter_slots + recipient_slots > wire::limits::squad_capacity) {
      squad_invites_.erase(invite);
      queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      return;
    }
  } else if (recipient_squad_id) {
    if (squads_.at(recipient_squad_id).members.size() + 1 > wire::limits::squad_capacity ||
        recipient_slots + inviter_slots > wire::limits::squad_capacity) {
      squad_invites_.erase(invite);
      queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      return;
    }
  } else if (inviter_slots + recipient_slots > wire::limits::squad_capacity) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/Full"));
    return;
  }
  if (!squad_eligible(state) || !squad_eligible(*inviter) ||
      squad_scope(social_world(state)) != invite->second.scope ||
      social_world(*inviter) != social_world(state) ||
      (inviter_squad_id && squads_.at(inviter_squad_id).scope != invite->second.scope) ||
      (recipient_squad_id && squads_.at(recipient_squad_id).scope != invite->second.scope)) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    return;
  }
  if (!guests_.guild_allows_incoming_squad(state.identity, inviter->identity)) {
    squad_invites_.erase(invite);
    const bool zh = is_zh_language(state.language);
    queue_social(
        state,
        wire::notice_command(
            zh ? "[公会组队] 当前公会已禁止对方公会发起的组队邀请。"
               : "[Guild Squad] Your guild's squad policy no longer allows this invite.",
            squad_error_color));
    return;
  }
  const auto level = guests_.level(state.identity);
  const auto inviter_level = guests_.level(inviter->identity);
  if (std::max(level, inviter_level) - std::min(level, inviter_level) > guests_.squad_level_limit()) {
    squad_invites_.erase(invite);
    queue_social(state, localized_notice("Chat/Squad/Error/LevelDifference"));
    return;
  }
  const auto scope = invite->second.scope;
  squad_invites_.erase(invite);
  if (inviter_squad_id && recipient_squad_id) {
    auto moved = squads_.at(recipient_squad_id).members;
    squads_.erase(recipient_squad_id);
    std::erase_if(squad_invites_, [&](const auto& entry) {
      return entry.second.squad == recipient_squad_id;
    });
    auto& merged = squads_.at(inviter_squad_id);
    for (const auto& member_id : moved) {
      squad_invites_.erase(member_id);
      std::erase_if(squad_invites_, [&](const auto& entry) {
        return entry.second.inviter == member_id && entry.second.squad == 0;
      });
      auto member_session = present(member_id);
      auto name = member_session ? display_name(*member_session) : guests_.name(member_id);
      if (name.empty()) name = "Guest";
      const auto joined = localized_notice("Chat/Squad/MemberJoined", {name});
      for (const auto& existing_member : merged.members) {
        if (auto recipient = present(existing_member)) queue_social(*recipient, joined);
      }
      merged.members.push_back(member_id);
      squad_members_[member_id] = merged.id;
      if (member_session) queue_social(*member_session, localized_notice("Chat/Squad/Joined"));
    }
    return;
  }
  if (!inviter_squad_id && recipient_squad_id) {
    join_squad(squads_.at(recipient_squad_id), *inviter);
    return;
  }
  auto squad_id = inviter_squad_id;
  if (!squad_id) {
    squad_id = next_squad_++;
    squads_.emplace(squad_id, Squad{squad_id, {inviter->identity}, scope});
    squad_members_.emplace(inviter->identity, squad_id);
    squad_invites_.erase(inviter->identity);
    for (auto& [recipient_identity, pending] : squad_invites_) {
      (void)recipient_identity;
      if (pending.inviter == inviter->identity && pending.squad == 0) {
        pending.squad = squad_id;
      }
    }
    queue_social(*inviter, localized_notice("Chat/Squad/Created"));
  }
  join_squad(squads_.at(squad_id), state);
}
void Sessions::match_squad(LogicalSession& state, const store::PublishProfiles& profiles) {
  const bool allow_split = allow_split_squads();
  if ((!allow_split && state.is_split()) || !state.social_settings.auto_join_squads ||
      !state.playing || state.squad_auto_after > std::chrono::steady_clock::now() ||
      squad_members_.contains(state.identity) || squad_invites_.contains(state.identity)) return;
  const auto alive = [&](const LogicalSession& session, const world::WorldInstance* world) {
    if (!world) return false;
    const auto view = read_world(world);
    if (session.is_split()) {
      for (const auto& part : session.split_parts) {
        const auto* player = view->players().find_account(part.account);
        if (player && player->phase == sim::PlayerPhase::alive) return true;
      }
      return false;
    }
    const auto* player = view->players().find_account(session.account);
    return player && player->phase == sim::PlayerPhase::alive;
  };
  const auto* current = social_world(state);
  if (!squads_allowed(read_world(current)) || !alive(state, current)) return;
  if (!publication_candidates_) {
    // Preserve by_identity_ order inside each map. Only presence and life
    // are frozen; earlier matches can change membership and invitations.
    SquadCandidates candidates;
    for (const auto& [identity, weak] : by_identity_) {
      auto candidate = weak.lock();
      if (!candidate || (!allow_split && candidate->is_split()) || !candidate->playing ||
          candidate->connections.empty() || !candidate->social_settings.auto_join_squads) continue;
      const auto* instance = social_world(*candidate);
      if (alive(*candidate, instance)) candidates[instance].push_back(std::move(candidate));
    }
    publication_candidates_ = std::move(candidates);
  }
  const auto found = publication_candidates_->find(current);
  if (found == publication_candidates_->end()) return;
  const auto level_limit = guests_.squad_level_limit();
  const auto self_slots = squad_member_slots(state.identity);
  const auto self_profile_it = profiles.find(state.identity);
  const auto* self_profile = self_profile_it != profiles.end() ? &self_profile_it->second : nullptr;
  const auto guild_allows = [&](const std::string& target_id, const store::PublishProfile* target_p,
                                const std::string& inviter_id,
                                const store::PublishProfile* inviter_p) -> bool {
    if (target_id == inviter_id) return true;
    if (target_p && inviter_p) {
      if (!target_p->guild) return true;
      const auto roster_it = publication_guilds_.find(target_p->guild.get());
      if (roster_it != publication_guilds_.end() && roster_it->second) {
        const std::string& inviter_guild_id = inviter_p->guild ? inviter_p->guild->id : std::string{};
        return roster_it->second->allows_incoming_squad_from(inviter_guild_id, target_p->guild->id);
      }
    }
    return guests_.guild_allows_incoming_squad(target_id, inviter_id);
  };
  const auto is_blocked_in = [](const std::vector<std::string>& list, const std::string& id) {
    return std::binary_search(list.begin(), list.end(), id);
  };
  std::optional<std::uint32_t> level;
  std::vector<std::string> fallback_blocked;
  const std::vector<std::string>* blocked_ptr = self_profile ? &self_profile->blocked : nullptr;
  const auto now = std::chrono::steady_clock::now();
  for (const auto& candidate : found->second) {
    const auto& identity = candidate->identity;
    if (identity == state.identity || candidate->connections.empty() ||
        candidate->squad_auto_after > now ||
        !nearby(state, *candidate) || squad_invites_.contains(identity)) continue;
    auto membership = squad_members_.find(identity);
    if (membership != squad_members_.end()) {
      const auto& squad = squads_.at(membership->second);
      if (squad.members.size() + 1 > wire::limits::squad_capacity ||
          squad_total_slots(squad) + self_slots > wire::limits::squad_capacity) continue;
    } else if (squad_member_slots(identity) + self_slots > wire::limits::squad_capacity) {
      continue;
    }
    if (!level) {
      level = self_profile ? self_profile->level : guests_.level(state.identity);
      if (!blocked_ptr) {
        fallback_blocked = guests_.blocked_accounts(state.identity);
        blocked_ptr = &fallback_blocked;
      }
    }
    if (is_blocked_in(*blocked_ptr, identity)) continue;
    const auto other_profile_it = profiles.find(identity);
    const auto* other_profile = other_profile_it != profiles.end() ? &other_profile_it->second : nullptr;
    const auto other_level = other_profile ? other_profile->level : guests_.level(identity);
    if (std::max(*level, other_level) - std::min(*level, other_level) > level_limit) continue;
    if (other_profile) {
      if (is_blocked_in(other_profile->blocked, state.identity)) continue;
    } else {
      const auto other_blocks = guests_.blocked_accounts(identity);
      if (std::find(other_blocks.begin(), other_blocks.end(), state.identity) != other_blocks.end()) {
        continue;
      }
    }
    if (!guild_allows(identity, other_profile, state.identity, self_profile) ||
        !guild_allows(state.identity, self_profile, identity, other_profile)) {
      continue;
    }
    if (membership == squad_members_.end()) {
      const auto id = next_squad_++;
      squads_.emplace(id, Squad{id, {identity}, squad_scope(social_world(state))});
      membership = squad_members_.emplace(identity, id).first;
      std::erase_if(squad_invites_, [&](const auto& entry) {
        return entry.second.inviter == identity && entry.second.squad == 0;
      });
      queue_social(*candidate, localized_notice("Chat/Squad/Created"));
    }
    join_squad(squads_.at(membership->second), state);
    return;
  }
}
void Sessions::cancel_squad_invites(const std::string& identity) {
  squad_invites_.erase(identity);
  std::erase_if(squad_invites_, [&](const auto& entry) { return entry.second.inviter == identity; });
}
std::vector<std::string> Sessions::squad_members_for(const std::string& identity) const {
  const auto it = squad_members_.find(identity);
  if (it == squad_members_.end()) return {};
  const auto sq = squads_.find(it->second);
  return sq == squads_.end() ? std::vector<std::string>{} : sq->second.members;
}

void Sessions::cancel_restart_squad_member(const std::string& identity) {
  for (auto it = restored_squad_waiting_.begin(); it != restored_squad_waiting_.end();) {
    if (it->second == identity) it = restored_squad_waiting_.erase(it);
    else ++it;
  }
  for (auto it = pending_restart_squads_.begin(); it != pending_restart_squads_.end();) {
    std::erase(it->second.members, identity);
    if (it->second.members.size() < 2) {
      restored_squad_ids_.erase(it->first);
      restored_squad_waiting_.erase(it->first);
      it = pending_restart_squads_.erase(it);
    } else {
      ++it;
    }
  }
}

Sessions::RestartSquadOutcome Sessions::restore_restart_squad(LogicalSession& state) {
  const auto key = state.restart_recovery_squad_key;
  state.restart_recovery_squad_key = 0;
  if (!key || rift_mode()) return RestartSquadOutcome::none;
  prune_restart_recovery(unix_seconds());
  const auto rec_it = pending_restart_squads_.find(key);
  if (rec_it == pending_restart_squads_.end()) return RestartSquadOutcome::none;
  const auto& rec = rec_it->second;
  if (std::ranges::find(rec.members, state.identity) == rec.members.end()) {
    return RestartSquadOutcome::none;
  }
  if (!squad_eligible(state) || squad_members_.contains(state.identity)) {
    return RestartSquadOutcome::none;
  }
  auto* scope = squad_scope(social_world(state));
  if (!scope || scope->map().map_id() != rec.scope) {
    return RestartSquadOutcome::none;
  }
  const auto original_rank = [&](const std::string& id) -> std::size_t {
    const auto pos = std::ranges::find(rec.members, id);
    return pos == rec.members.end() ? rec.members.size()
                                    : static_cast<std::size_t>(pos - rec.members.begin());
  };
  const auto reorder_by_original = [&](Squad& squad) {
    std::stable_sort(squad.members.begin(), squad.members.end(),
                     [&](const std::string& a, const std::string& b) {
                       return original_rank(a) < original_rank(b);
                     });
  };
  const auto self_slots = squad_member_slots(state.identity);

  // Case 1: Restored squad is already live with >= 2 teammates -> join it directly.
  if (const auto live_it = restored_squad_ids_.find(key); live_it != restored_squad_ids_.end()) {
    if (const auto sq_it = squads_.find(live_it->second); sq_it != squads_.end()) {
      auto& squad = sq_it->second;
      if (squad.scope == scope &&
          squad.members.size() + 1 <= wire::limits::squad_capacity &&
          squad_total_slots(squad) + self_slots <= wire::limits::squad_capacity) {
        join_squad(squad, state);
        reorder_by_original(squad);
        return RestartSquadOutcome::joined;
      }
      return RestartSquadOutcome::none;
    }
    restored_squad_ids_.erase(live_it);
  }

  // Case 2: One earlier teammate is waiting -> form the restored squad now.
  if (const auto wait_it = restored_squad_waiting_.find(key);
      wait_it != restored_squad_waiting_.end() && wait_it->second != state.identity) {
    const auto partner = present(wait_it->second);
    if (partner && partner->playing && squad_eligible(*partner) &&
        !squad_members_.contains(partner->identity) &&
        squad_scope(social_world(*partner)) == scope &&
        squad_member_slots(partner->identity) + self_slots <= wire::limits::squad_capacity) {
      const auto squad_id = next_squad_++;
      std::vector<std::string> members{partner->identity, state.identity};
      if (original_rank(state.identity) < original_rank(partner->identity)) {
        std::swap(members[0], members[1]);
      }
      squads_.emplace(squad_id, Squad{squad_id, members, scope});
      squad_members_[partner->identity] = squad_id;
      squad_members_[state.identity] = squad_id;
      squad_invites_.erase(partner->identity);
      squad_invites_.erase(state.identity);
      restored_squad_ids_[key] = squad_id;
      restored_squad_waiting_.erase(wait_it);
      queue_social(*partner, localized_notice("Chat/Squad/Created"));
      queue_social(*partner, localized_notice("Chat/Squad/MemberJoined", {display_name(state)}));
      queue_social(state, localized_notice("Chat/Squad/Joined"));
      return RestartSquadOutcome::joined;
    }
    restored_squad_waiting_.erase(wait_it);
  }

  // Case 3: First returning member of this squad -> park in waiting map until a teammate returns.
  restored_squad_waiting_[key] = state.identity;
  return RestartSquadOutcome::waiting;
}

void Sessions::leave_squad(const std::string& identity) {
  cancel_squad_invites(identity);
  const auto membership = squad_members_.find(identity);
  if (membership == squad_members_.end()) return;
  cancel_restart_squad_member(identity);
  const auto id = membership->second;
  auto& members = squads_.at(id).members;
  std::erase(members, identity);
  squad_members_.erase(membership);
  const auto departing = present(identity);
  if (departing) {
    departing->squad_auto_after = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    queue_social(*departing, localized_notice("Chat/Squad/Left"));
  }
  if (!members.empty()) {
    auto name = departing ? display_name(*departing) : guests_.name(identity);
    if (name.empty()) name = "Guest";
    const auto left = localized_notice("Chat/Squad/MemberLeft", {name});
    for (const auto& member : members) {
      if (auto recipient = present(member)) queue_social(*recipient, left);
    }
  }
  if (members.size() < 2) {
    for (const auto& member : members) {
      squad_members_.erase(member);
      if (auto player = present(member))
        player->squad_auto_after = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    }
    squads_.erase(id);
    std::erase_if(squad_invites_, [&](const auto& entry) { return entry.second.squad == id; });
  }
}

void Sessions::prepare_social_finish(std::span<Publication> batch,
                                     const store::PublishProfiles& profiles) {
  const auto now = std::chrono::steady_clock::now();
  std::erase_if(squad_invites_, [now](const auto& entry) { return entry.second.expires <= now; });
  publication_guild_revision_ = guests_.guild_revision();
  publication_offline_names_.clear();
  // Pre-build every active guild roster and per-map guild tag table once on the
  // main thread so per-session social projection can run read-only in parallel
  // without ever touching SQLite or contending on Guests::mutex_.
  for (const auto& [identity, profile] : profiles) {
    (void)identity;
    if (profile.guild) {
      (void)guild_roster(*profile.guild);
    }
  }
  for (const auto& [key, state] : sessions_) {
    (void)key;
    if (!state || !state->world) continue;
    if (!publication_worlds_.empty() && !state->publication_snapshot) continue;
    const auto view = published_world(*state);
    const auto world_id = view->id();
    auto& cache = guild_tag_cache_[world_id];
    const auto tick = view->tick();
    if (cache.tick != tick || cache.revision != publication_guild_revision_) {
      cache = {tick, publication_guild_revision_, {}};
    }
    const auto profile = profiles.find(state->identity);
    const auto tag = profile != profiles.end() ? profile->second.guild_tag()
                                               : guests_.guild_tag(state->identity);
    cache.tags.insert_or_assign(state->account, tag);
    if (state->is_split()) {
      for (const auto& part : state->split_parts) {
        if (part.account.valid()) {
          cache.tags.insert_or_assign(part.account, tag);
        }
      }
    }
  }
  for (auto& item : batch) {
    if (item.error || item.result.close || !item.session || !item.session->publishes() ||
        !current(item.session->state_)) {
      continue;
    }
    auto& state = *item.session->state_;
    if (state.rift_close || state.pending.size() >= 32) continue;
    if (!squads_allowed(read_world(social_world(state)))) leave_squad(state.identity);
    match_squad(state, profiles);
  }
  for (const auto& [id, squad] : squads_) {
    (void)id;
    for (const auto& member_identity : squad.members) {
      if (!present(member_identity) && !publication_offline_names_.contains(member_identity)) {
        publication_offline_names_.emplace(member_identity, guests_.name(member_identity));
      }
    }
  }
}

LogicalSession::PendingProjection Sessions::project_guild_tags(
    LogicalSession& state, const store::PublishProfiles& profiles) const {
  LogicalSession::PendingProjection result;
  if (state.visible_flowers.empty()) return result;
  const auto world_id = state.world ? published_world(state)->id() : core::WorldInstanceId{};
  const auto cache_it = guild_tag_cache_.find(world_id);
  const auto* cached_tags = cache_it != guild_tag_cache_.end() ? &cache_it->second.tags : nullptr;
  for (const auto& [owner, handle] : state.visible_flowers) {
    std::string fallback_tag;
    const std::string* tag_ptr = nullptr;
    if (cached_tags) {
      if (const auto found = cached_tags->find(owner); found != cached_tags->end()) {
        tag_ptr = &found->second;
      }
    }
    if (!tag_ptr) {
      std::string identity_key;
      if (const auto identity = known_accounts_.find(owner); identity != known_accounts_.end()) {
        identity_key = identity->second;
      }
      if (identity_key.empty()) continue;
      const auto profile = profiles.find(identity_key);
      if (profile == profiles.end()) fallback_tag = guests_.guild_tag(identity_key);
      else fallback_tag = profile->second.guild_tag();
      tag_ptr = &fallback_tag;
    }
    const auto& tag = *tag_ptr;
    const auto previous = state.guild_tag_projection.find(handle);
    if (previous == state.guild_tag_projection.end() ? tag.empty() : previous->second == tag) {
      continue;
    }
    // f1247 copies metadata+24 to appearance+48; f1554 formats it as [%.*s].
    result.records.push_back(wire::SparseEntity(handle)
        .cstring(wire::protocol::entity_field::name_metadata, tag).finish());
    if (tag.empty()) state.guild_tag_projection.erase(previous);
    else state.guild_tag_projection[handle] = tag;
  }
  return result;
}

LogicalSession::PendingProjection Sessions::project_social(
    LogicalSession& state, const store::PublishProfiles& profiles,
    BandwidthCounters& bandwidth) const {
  LogicalSession::PendingProjection result;
  append_admin_channels(state, result.records);
  if (!state.administrator && state.admin_channels_handle) {
    result.deleted.push_back(state.admin_channels_handle);
    state.admin_channels_handle = 0;
  }
  const auto changed = [&](std::uint32_t component, Bytes bytes) {
    auto& previous = state.social_projection[component];
    if (previous != bytes) {
      previous = bytes;
      result.records.push_back(std::move(bytes));
    }
  };
  const auto remove = [&](std::uint32_t component, std::uint32_t& handle) {
    if (handle) result.deleted.push_back(handle);
    handle = 0;
    state.social_projection.erase(component);
  };
  const auto& profile = profiles.at(state.identity);
  if (const auto& guild = profile.guild) {
    if (!state.guild_handle) state.guild_handle = state.allocate_handle();
    const auto& roster = publication_guilds_.at(guild.get());
    const auto world = state.world ? published_world(state)->id() : core::WorldInstanceId{};
    const auto total = roster->members.size();
    const auto page_count = std::max<std::size_t>(
        1, (total + wire::limits::guild_capacity - 1) / wire::limits::guild_capacity);
    const auto page = std::min(state.guild_page, page_count - 1);
    state.guild_page = page;
    const auto start = page * wire::limits::guild_capacity;
    const auto count =
        start < total ? std::min(total - start, wire::limits::guild_capacity) : std::size_t{};
    const bool viewer_is_leader = guild->leader == state.identity;
    const bool viewer_is_officer = !viewer_is_leader && roster->is_own_officer(state.public_id);
    std::vector<std::uint32_t> flowers(count);
    std::vector<std::uint8_t> member_flags(count);
    const bool has_guild_accounts = state.world && !state.guild_accounts.empty();
    for (std::size_t index = 0; index < count; ++index) {
      const auto& member = roster->members[start + index];
      const auto account = member.account;
      if (has_guild_accounts && world.valid() && member.world == world && account.valid() &&
          std::binary_search(state.guild_accounts.begin(), state.guild_accounts.end(), account)) {
        if (const auto* flower = published_world(state)->players().find_account(account)) {
          const auto handle = state.wire_handles.find(flower->body);
          if (handle != state.wire_handles.end()) flowers[index] = handle->second;
        }
      }
      const bool is_leader = member.guild_leader;
      const bool is_officer = member.officer && !is_leader;
      const bool same_guild = member.guild_id == guild->id;
      const bool show_officer = is_officer && same_guild;
      const bool can_kick =
          same_guild && member.public_id != state.public_id &&
          (viewer_is_leader || (viewer_is_officer && !is_leader && !is_officer));
      const bool can_squad = world.valid() && member.world == world &&
                             member.public_id != state.public_id &&
                             roster->allows_incoming_squad_from(member.guild_id, guild->id);
      // Bit 1 (2): native badge; bit 2 (4): online; bit 3 (8): officer row (own guild only);
      // bit 5 (32): native Squad button; bit 6 (64): Kick button disabled/greyed out.
      member_flags[index] = static_cast<std::uint8_t>(
          1 | ((is_leader || show_officer) ? 2 : 0) | (member.account.valid() ? 4 : 0) |
          (show_officer ? 8 : 0) | (can_squad ? 32 : 0) | (!can_kick ? 64 : 0));
    }
    const auto same_projected_page = [&]() -> bool {
      if (!state.social_projection.contains(22) || !state.projected_roster) return false;
      if (state.projected_guild_page != page || state.projected_guild_flowers != flowers ||
          state.projected_guild_flags != member_flags) {
        return false;
      }
      const auto& prev = *state.projected_roster;
      const auto& prev_leader = state.projected_guild_officer ? state.public_id : prev.leader;
      const auto& cur_leader = viewer_is_officer ? state.public_id : roster->leader;
      if (prev.name != roster->name || prev.tag != roster->tag || prev.motd != roster->motd ||
          prev_leader != cur_leader) {
        return false;
      }
      const auto prev_count =
          start < prev.members.size()
              ? std::min(prev.members.size() - start, wire::limits::guild_capacity)
              : std::size_t{};
      if (prev_count != count) return false;
      if (page < prev.page_hashes.size() && page < roster->page_hashes.size() &&
          prev.page_hashes[page] == roster->page_hashes[page]) {
        return true;
      }
      for (std::size_t i = 0; i < count; ++i) {
        const auto& a = prev.members[start + i];
        const auto& b = roster->members[start + i];
        if (a.name != b.name || a.public_id != b.public_id || a.map != b.map) return false;
      }
      return true;
    };
    if (!same_projected_page()) {
      auto value = std::make_shared<wire::SocialGuildProjection>();
      value->name = roster->name;
      value->tag = roster->tag;
      value->motd = roster->motd;
      // Grant officers the native client's Kick UI while keeping leader-only
      // rules enforced server-side.
      value->leader = viewer_is_officer ? state.public_id : roster->leader;
      for (std::size_t index = 0; index < count; ++index) {
        const auto& member = roster->members[start + index];
        value->member_names[index] = member.name;
        value->member_accounts[index] = member.public_id;
        value->member_ids[index] = member.member_social_id;
        value->member_flags[index] = member_flags[index];
        value->member_maps[index] = member.map;
        value->member_flowers[index] = flowers[index];
      }
      if (state.social_projection.contains(22) && state.projected_guild_value) {
        auto diff =
            wire::social_guild_diff_delta(state.guild_handle, *state.projected_guild_value, *value);
        if (!diff.empty()) {
          bandwidth.guild_bytes += diff.size();
          result.records.push_back(std::move(diff));
        }
      } else {
        auto full = wire::social_guild_delta(state.guild_handle, *value);
        bandwidth.guild_bytes += full.size();
        state.social_projection[22] = {1};
        result.records.push_back(std::move(full));
      }
      state.projected_guild_value = std::move(value);
      state.projected_roster = roster;
      state.projected_guild_world = world;
      state.projected_guild_flowers = std::move(flowers);
      state.projected_guild_flags = std::move(member_flags);
      state.projected_guild_page = page;
      state.projected_guild_officer = viewer_is_officer;
      state.projected_guild_leader = viewer_is_leader;
    }
  } else {
    remove(22, state.guild_handle);
    state.projected_roster.reset();
    state.projected_guild_value.reset();
    state.projected_guild_flowers.clear();
    state.projected_guild_flags.clear();
    state.guild_page = 0;
    state.projected_guild_page = 0;
    state.projected_guild_officer = false;
    state.projected_guild_leader = false;
  }
  const auto membership = squad_members_.find(state.identity);
  if (membership != squad_members_.end()) {
    if (!state.squad_handle) state.squad_handle = state.allocate_handle();
    wire::SocialSquadProjection value;
    const auto members = squad_roster(state);
    std::vector<std::string> others;
    others.reserve(members.size());
    for (const auto& identity : members) {
      if (identity != state.identity) others.push_back(identity);
    }
    const std::size_t teammate_count = std::min(others.size(), wire::limits::squad_capacity);
    std::size_t extra_slots = wire::limits::squad_capacity - teammate_count;
    std::size_t index{};
    for (std::size_t m = 0; m < teammate_count && index < wire::limits::squad_capacity; ++m) {
      const auto& identity = others[m];
      auto player = present(identity);
      std::string name;
      if (player) {
        name = display_name(*player);
      } else if (const auto cached = publication_offline_names_.find(identity);
                 cached != publication_offline_names_.end()) {
        name = cached->second;
      } else {
        name = guests_.name(identity);
      }
      const auto member = profiles.find(identity);
      const auto guild_tag = member == profiles.end() ? guests_.guild_tag(identity)
                                                      : member->second.guild_tag();
      const auto base_public_id = player ? player->public_id : store::public_account_id(identity);
      const auto* world = player ? social_world(*player) : nullptr;
      const bool same_world = player && player->playing && world && world == state.world;
      auto emit_slot = [&](std::size_t part_idx, const sim::PlayerRecord* flower, bool alive_flag) {
        if (index >= wire::limits::squad_capacity) return;
        value.member_names[index] = name;
        value.member_guild_tags[index] = guild_tag;
        value.member_ids[index] =
            part_idx == 0 ? social_id(base_public_id)
                          : social_id(base_public_id + "#" + std::to_string(part_idx));
        // With no flower, f869 renders '?' for flags 5 and a death portrait for 1.
        // A different instance hides both the flower and its life state.
        value.member_flags[index] = world && world != state.world ? 5 : 1;
        if (same_world && flower) {
          if (alive_flag) value.member_flags[index] = 5;
          if (const auto handle = state.wire_handles.find(flower->body);
              handle != state.wire_handles.end()) {
            value.member_flowers[index] = handle->second;
          }
        }
        ++index;
      };
      if (same_world && player->is_split() && player->split_parts.size() > 1) {
        const auto view = read_world(world);
        std::vector<std::pair<std::size_t, const sim::PlayerRecord*>> parts;
        parts.reserve(player->split_parts.size());
        for (std::size_t part_idx = 0; part_idx < player->split_parts.size(); ++part_idx) {
          if (const auto* rec = view->players().find_account(player->split_parts[part_idx].account)) {
            parts.emplace_back(part_idx, rec);
          }
        }
        if (parts.empty()) {
          emit_slot(0, nullptr, false);
        } else if (extra_slots > 0 && parts.size() > 1) {
          const std::size_t emit_count = std::min(parts.size(), 1 + extra_slots);
          extra_slots -= (emit_count - 1);
          if (emit_count < parts.size()) {
            const auto active_part = player->active_split_part;
            std::stable_sort(parts.begin(), parts.end(), [&](const auto& a, const auto& b) {
              const bool a_alive = a.second->phase == sim::PlayerPhase::alive;
              const bool b_alive = b.second->phase == sim::PlayerPhase::alive;
              if (a_alive != b_alive) return a_alive;
              const bool a_active = a.first == active_part;
              const bool b_active = b.first == active_part;
              if (a_active != b_active) return a_active;
              return a.first < b.first;
            });
            parts.resize(emit_count);
            std::sort(parts.begin(), parts.end(),
                      [](const auto& a, const auto& b) { return a.first < b.first; });
          }
          for (std::size_t k = 0; k < emit_count; ++k) {
            const auto [part_idx, rec] = parts[k];
            emit_slot(part_idx, rec, rec->phase == sim::PlayerPhase::alive);
          }
        } else {
          const auto* flower = view->players().find_account(player->active_account());
          bool any_alive = flower && flower->phase == sim::PlayerPhase::alive;
          if (!any_alive) {
            for (const auto& [part_idx, rec] : parts) {
              (void)part_idx;
              if (rec->phase == sim::PlayerPhase::alive) {
                flower = rec;
                any_alive = true;
                break;
              }
            }
          }
          if (!flower) flower = parts.front().second;
          emit_slot(0, flower, any_alive);
        }
      } else {
        const sim::PlayerRecord* flower =
            same_world ? read_world(world)->players().find_account(player->account) : nullptr;
        emit_slot(0, flower, flower && flower->phase == sim::PlayerPhase::alive);
      }
    }
    if (!state.social_projection.contains(23) || !state.projected_squad_value ||
        *state.projected_squad_value != value) {
      auto encoded = wire::social_squad_delta(state.squad_handle, value);
      state.social_projection[23] = {1};
      state.projected_squad_value = std::make_shared<wire::SocialSquadProjection>(std::move(value));
      result.records.push_back(std::move(encoded));
    }
  } else {
    remove(23, state.squad_handle);
    state.projected_squad_value.reset();
  }
  std::optional<std::string> inviter;
  if (const auto invite = squad_invites_.find(state.identity); invite != squad_invites_.end()) {
    if (auto player = present(invite->second.inviter)) inviter = display_name(*player);
  }
  std::optional<wire::SocialGuildInvite> guild_invite;
  if (!profile.invite_tag.empty()) {
    guild_invite = wire::SocialGuildInvite{profile.invite_tag, profile.invite_name};
  }
  if (inviter || guild_invite || state.social_projection.contains(13))
    changed(13, wire::social_invites_delta(view_handle, inviter, guild_invite));
  std::size_t bytes{};
  while (!state.social_outbox.empty() &&
         result.commands.size() < limits::maximum_social_batch_commands &&
         bytes < limits::maximum_social_batch_bytes) {
    // Expand batch crafts within the snapshot budget, keeping one queued copy per output type.
    auto& next = state.social_outbox.front();
    bytes += next.command.size();
    if (next.remaining > 1) {
      result.commands.push_back(next.command);
      --next.remaining;
    } else {
      result.commands.push_back(std::move(next.command));
      state.social_outbox.pop_front();
    }
  }
  return result;
}
}  // namespace florr::app
