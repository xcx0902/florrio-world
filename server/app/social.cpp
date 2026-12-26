#include "app/session.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/overload.hpp"
#include "core/text.hpp"
#include "wire/projection.hpp"
#include "wire/identity.hpp"
#include "wire/localized_chat.hpp"
#include "wire/reader.hpp"
#include "wire/social.hpp"
#include "world/level_stats.hpp"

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
// Local server policy. These bounds are independent of unverified official
// level/range thresholds.
constexpr double nearby_radius = 2500;
constexpr auto invitation_lifetime = std::chrono::seconds(60);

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
    if (const auto* player = published_world(state)->players().find_account(state.account)) {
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
bool Sessions::squad_eligible(const LogicalSession& state) const {
  const auto* world = social_world(state);
  return state.playing && world && squads_allowed(read_world(world));
}
void Sessions::reconcile_squads() {
  std::vector<std::string> departed;
  for (const auto& [identity, id] : squad_members_) {
    const auto player = present(identity);
    if (!player) {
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
  const auto now = std::chrono::steady_clock::now();
  std::erase_if(squad_invites_, [&](const auto& entry) {
    if (entry.second.expires <= now) return true;
    if (entry.second.squad && !squads_.contains(entry.second.squad)) return true;
    const auto recipient = present(entry.first);
    const auto inviter = present(entry.second.inviter);
    if (!recipient || !inviter) return true;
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
    std::string name, public_id;
    core::AccountId account;
    core::WorldInstanceId world;
    std::uint16_t map{};
    bool operator==(const Member&) const = default;
  };
  std::string name, tag, motd, leader;
  std::vector<Member> members;
  std::map<core::WorldInstanceId, std::vector<core::AccountId>> playing;
  bool operator==(const GuildRoster&) const = default;
};

const std::shared_ptr<const GuildRoster>& Sessions::guild_roster(const store::Guild& guild) {
  auto& cached = publication_guilds_[&guild];
  if (cached) return cached;
  auto roster = std::make_shared<GuildRoster>();
  roster->name = guild.name;
  roster->tag = guild.tag;
  roster->motd = guild.motd;
  roster->leader = store::public_account_id(guild.leader);
  roster->members.reserve(guild.members.size());
  for (const auto& member : guild.members) {
    const auto player = present(member.account);
    const auto* world = player ? social_world(*player) : nullptr;
    auto& entry = roster->members.emplace_back();
    entry.name = member.name;
    entry.public_id = player ? player->public_id : store::public_account_id(member.account);
    if (player) entry.account = player->account;
    if (world) {
      const auto view = read_world(world);
      entry.world = view->id();
      entry.map = wire::map_resource_kind(view->map().map_id());
      if (player->playing) roster->playing[entry.world].push_back(player->account);
    }
  }
  // The store supplies case-insensitive name order. Keep that order within
  // each presence tier and share the sorted roster across this publication.
  const auto rank = [&](const GuildRoster::Member& member) {
    return member.public_id == roster->leader ? 0 : member.account.valid() ? 1 : 2;
  };
  std::stable_sort(roster->members.begin(), roster->members.end(),
                   [&](const auto& first, const auto& second) { return rank(first) < rank(second); });
  for (auto& [world, accounts] : roster->playing) std::sort(accounts.begin(), accounts.end());
  cached = std::move(roster);
  return cached;
}

std::vector<core::AccountId> Sessions::guild_map_members(const LogicalSession& state,
                                                        const store::Guild* guild) {
  if (!state.playing || !state.world || !guild) return {};
  const auto& playing = guild_roster(*guild)->playing;
  const auto found = playing.find(state.world->id());
  return found == playing.end() ? std::vector<core::AccountId>{} : found->second;
}
std::optional<std::string> Sessions::social_target(std::string_view target) const {
  target = trim(target);
  if (!target.empty() && target.front() == '@') target.remove_prefix(1);
  if (target.empty()) return std::nullopt;
  if (target.size() == 64) {
    if (const auto account = guests_.account_by_public_id(std::string(target))) return account;
  }
  return guests_.account_by_name(std::string(target));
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

void Sessions::receive_social(LogicalSession& state, std::uint32_t command,
                               std::span<const std::uint8_t> payload) {
  auto request = decode_social(command, payload);
  if (!request) return;
  reconcile_squads();
  const auto now = std::chrono::steady_clock::now();
  state.chat_credit = std::min(8.0, state.chat_credit +
      std::chrono::duration<double>(now - state.chat_refilled).count());
  state.chat_refilled = now;
  const auto* chat_post = std::get_if<ChatPost>(&*request);
  const bool admin_command = chat_post && trim(chat_post->message).starts_with('!') &&
                             guests_.is_admin(state.identity);
  if (!admin_command) {
    if (state.chat_credit < 1) {
      // At most one feedback per refill; repeated flood requests still advance
      // the cumulative receipt and never grow another player's output queue.
      if (state.chat_credit >= 0) queue_social(state, localized_notice("Chat/Spam"));
      state.chat_credit = -1;
      return;
    }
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
    for (const auto& member : guild->members) {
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
      if (!guests_.has_passkey(state.identity) &&
          world::level_from_experience(guests_.experience(state.identity)) < 25) {
        queue_social(state, localized_notice("Chat/CommandError/MustLevelToCreateGuild", {25}));
        return;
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
      if (target && guild_result(guests_.kick_guild(state.identity, *target), "Chat/Guild/Kicked")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/PlayerLeft", {guests_.name(*target)}));
        if (auto player = present(*target)) queue_social(*player, localized_notice("Chat/Guild/Left"));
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
  const bool broadcast_prefix = message.starts_with("!all ");
  if ((broadcast_prefix || channel == ChatChannel::global) && guests_.is_admin(state.identity)) {
    const auto text = "[ADMIN] " + display_name(state) + ": " +
                      (broadcast_prefix ? message.substr(5) : message);
    const auto recipients = broadcast_notice(text, {255, 0, 0});
    guests_.admin_record_audit(
        state.identity, "notice",
        "聊天通告（" + std::to_string(recipients) + " 人在线）：" +
            (broadcast_prefix ? message.substr(5) : message),
        "#ff0000", "系统通知", false, "");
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
    for (const auto& member : guild->members) {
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
  wire::SocialChat chat;
  chat.channel = static_cast<std::uint32_t>(channel);
  chat.message = message;
  chat.sender_name = display_name(state);
  chat.sender_guild_tag = guests_.guild_tag(state.identity);
  chat.level = world::level_from_experience(guests_.experience(state.identity));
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
  const auto level = world::level_from_experience(guests_.experience(state.identity));
  const auto target_level = world::level_from_experience(guests_.experience(target));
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
  if (membership != squad_members_.end() && target_membership != squad_members_.end()) {
    if (membership->second == target_membership->second) {
      queue_social(state, localized_notice("Chat/Squad/Error/AlreadyHasSquad"));
      return false;
    }
    const auto sender_size = squads_.at(membership->second).members.size();
    const auto target_size = squads_.at(target_membership->second).members.size();
    if (sender_size + target_size > wire::limits::squad_capacity) {
      queue_social(state, localized_notice(target_size >= wire::limits::squad_capacity
                                               ? "Chat/CommandError/OtherPlayerSquadFull"
                                               : "Chat/CommandError/SquadFull"));
      return false;
    }
  } else if (membership != squad_members_.end()) {
    if (squads_.at(membership->second).members.size() >= wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/CommandError/SquadFull"));
      return false;
    }
  } else if (target_membership != squad_members_.end()) {
    if (squads_.at(target_membership->second).members.size() >= wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/CommandError/OtherPlayerSquadFull"));
      return false;
    }
  }
  const auto existing = squad_invites_.find(target);
  if (existing != squad_invites_.end() && existing->second.expires > std::chrono::steady_clock::now()) {
    queue_social(state, localized_notice("Chat/Squad/Error/PendingInvite"));
    return false;
  }
  const auto squad_id = membership == squad_members_.end() ? 0 : membership->second;
  squad_invites_[target] = {squad_id, state.identity, squad_scope(social_world(state)),
                           std::chrono::steady_clock::now() + invitation_lifetime};
  queue_social(state, localized_notice("Chat/Squad/InviteSent", {display_name(*recipient)}));
  queue_social(*recipient, localized_notice("UI/Squad/Invited2", {display_name(state)}));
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
  if (inviter_squad_id && recipient_squad_id) {
    if (squads_.at(inviter_squad_id).members.size() +
            squads_.at(recipient_squad_id).members.size() >
        wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      return;
    }
  } else if (inviter_squad_id) {
    if (squads_.at(inviter_squad_id).members.size() >= wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      return;
    }
  } else if (recipient_squad_id) {
    if (squads_.at(recipient_squad_id).members.size() >= wire::limits::squad_capacity) {
      queue_social(state, localized_notice("Chat/Squad/Error/Full"));
      return;
    }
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
  const auto level = world::level_from_experience(guests_.experience(state.identity));
  const auto inviter_level = world::level_from_experience(guests_.experience(inviter->identity));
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
void Sessions::match_squad(LogicalSession& state) {
  if (!state.social_settings.auto_join_squads || !state.playing ||
      state.squad_auto_after > std::chrono::steady_clock::now() ||
      squad_members_.contains(state.identity) || squad_invites_.contains(state.identity)) return;
  const auto alive = [&](const LogicalSession& session, const world::WorldInstance* world) {
    const auto* player = world ? read_world(world)->players().find_account(session.account) : nullptr;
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
      if (!candidate || !candidate->playing || candidate->connections.empty() ||
          !candidate->social_settings.auto_join_squads) continue;
      const auto* instance = social_world(*candidate);
      if (alive(*candidate, instance)) candidates[instance].push_back(std::move(candidate));
    }
    publication_candidates_ = std::move(candidates);
  }
  const auto found = publication_candidates_->find(current);
  if (found == publication_candidates_->end()) return;
  const auto level_limit = guests_.squad_level_limit();
  std::optional<std::uint32_t> level;
  std::vector<std::string> blocked;
  for (const auto& candidate : found->second) {
    const auto& identity = candidate->identity;
    if (identity == state.identity || candidate->connections.empty() ||
        candidate->squad_auto_after > std::chrono::steady_clock::now() ||
        !nearby(state, *candidate) || squad_invites_.contains(identity)) continue;
    auto membership = squad_members_.find(identity);
    if (membership != squad_members_.end() &&
        squads_.at(membership->second).members.size() >= wire::limits::squad_capacity) continue;
    if (!level) {
      level = world::level_from_experience(guests_.experience(state.identity));
      blocked = guests_.blocked_accounts(state.identity);
    }
    if (std::find(blocked.begin(), blocked.end(), identity) != blocked.end()) continue;
    const auto other_level = world::level_from_experience(guests_.experience(identity));
    if (std::max(*level, other_level) - std::min(*level, other_level) > level_limit) continue;
    const auto other_blocks = guests_.blocked_accounts(identity);
    if (std::find(other_blocks.begin(), other_blocks.end(), state.identity) != other_blocks.end()) continue;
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
void Sessions::leave_squad(const std::string& identity) {
  cancel_squad_invites(identity);
  const auto membership = squad_members_.find(identity);
  if (membership == squad_members_.end()) return;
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

LogicalSession::PendingProjection Sessions::project_guild_tags(
    LogicalSession& state, const store::PublishProfiles& profiles) {
  LogicalSession::PendingProjection result;
  auto& cache = guild_tag_cache_[state.world ? published_world(state)->id() : core::WorldInstanceId{}];
  const auto tick = state.world ? published_world(state)->tick() : 0;
  const auto revision = publication_guild_revision_;
  if (cache.tick != tick || cache.revision != revision) {
    cache = {tick, revision, {}};
  }
  for (const auto& [owner, handle] : state.visible_flowers) {
    // Include absent guilds: crowded views otherwise repeat the same SQL read
    // once per observer. Membership writes invalidate this publish-tick cache.
    auto tag_entry = cache.tags.find(owner);
    if (tag_entry == cache.tags.end()) {
      const auto identity = known_accounts_.find(owner);
      if (identity == known_accounts_.end()) continue;
      const auto profile = profiles.find(identity->second);
      std::string tag;
      if (profile == profiles.end()) tag = guests_.guild_tag(identity->second);
      else tag = profile->second.guild_tag();
      tag_entry = cache.tags.emplace(owner, std::move(tag)).first;
    }
    const auto& tag = tag_entry->second;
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
    LogicalSession& state, const store::PublishProfiles& profiles) {
  std::erase_if(squad_invites_, [](const auto& entry) {
    return entry.second.expires <= std::chrono::steady_clock::now();
  });
  if (!squads_allowed(read_world(social_world(state)))) leave_squad(state.identity);
  match_squad(state);
  LogicalSession::PendingProjection result;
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
    const auto& roster = guild_roster(*guild);
    const auto world = state.world ? published_world(state)->id() : core::WorldInstanceId{};
    const auto count = std::min(roster->members.size(), wire::limits::guild_capacity);
    std::vector<std::uint32_t> flowers(count);
    for (std::size_t index = 0; index < count; ++index) {
      const auto account = roster->members[index].account;
      if (!state.world || !std::binary_search(state.guild_accounts.begin(),
                                               state.guild_accounts.end(), account)) continue;
      if (const auto* flower = published_world(state)->players().find_account(account)) {
        const auto handle = state.wire_handles.find(flower->body);
        if (handle != state.wire_handles.end()) flowers[index] = handle->second;
      }
    }
    if (!state.social_projection.contains(22) || !state.projected_roster ||
        state.projected_guild_world != world || state.projected_guild_flowers != flowers ||
        *state.projected_roster != *roster) {
      wire::SocialGuildProjection value;
      value.name = roster->name;
      value.tag = roster->tag;
      value.motd = roster->motd;
      value.leader = roster->leader;
      for (std::size_t index = 0; index < count; ++index) {
        const auto& member = roster->members[index];
        value.member_names[index] = member.name;
        value.member_accounts[index] = member.public_id;
        value.member_ids[index] = social_id(member.public_id);
        value.member_flags[index] = 1 | (member.public_id == roster->leader ? 2 : 0) |
            (member.account.valid() ? 4 : 0) | (world.valid() && member.world == world ? 32 : 0);
        value.member_maps[index] = member.map;
        value.member_flowers[index] = flowers[index];
      }
      changed(22, wire::social_guild_delta(state.guild_handle, value));
      state.projected_roster = roster;
      state.projected_guild_world = world;
      state.projected_guild_flowers = std::move(flowers);
    }
  } else {
    remove(22, state.guild_handle);
    state.projected_roster.reset();
    state.projected_guild_flowers.clear();
  }
  const auto membership = squad_members_.find(state.identity);
  if (membership != squad_members_.end()) {
    if (!state.squad_handle) state.squad_handle = state.allocate_handle();
    wire::SocialSquadProjection value;
    const auto members = squad_roster(state);
    std::size_t index{};
    for (const auto& identity : members) {
      if (identity == state.identity) continue;
      if (index == wire::limits::squad_capacity) break;
      auto player = present(identity);
      value.member_names[index] = player ? display_name(*player) : guests_.name(identity);
      const auto member = profiles.find(identity);
      if (member == profiles.end()) value.member_guild_tags[index] = guests_.guild_tag(identity);
      else value.member_guild_tags[index] = member->second.guild_tag();
      value.member_ids[index] = social_id(player ? player->public_id : store::public_account_id(identity));
      const auto* world = player ? social_world(*player) : nullptr;
      // With no flower, f869 renders '?' for flags 5 and a death portrait for 1.
      // A different instance hides both the flower and its life state.
      value.member_flags[index] = world && world != state.world ? 5 : 1;
      if (player && player->playing && world && world == state.world) {
        // A member's logical life/body can lag death or respawn until that
        // member publishes. Resolve the same authority used by minimap interest.
        const auto* flower = read_world(world)->players().find_account(player->account);
        if (flower) {
          if (flower->phase == sim::PlayerPhase::alive) value.member_flags[index] = 5;
          if (const auto handle = state.wire_handles.find(flower->body);
              handle != state.wire_handles.end())
            value.member_flowers[index] = handle->second;
        }
      }
      ++index;
    }
    changed(23, wire::social_squad_delta(state.squad_handle, value));
  } else remove(23, state.squad_handle);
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
