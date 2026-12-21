#include "app/session.hpp"
#include "app/world_projection.hpp"
#include "core/text.hpp"
#include "app/world_router.hpp"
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

namespace florr::app {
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
std::pair<std::string_view, std::string_view> word(std::string_view value) {
  value = trim(value);
  const auto space = value.find_first_of(" \t\r\n");
  return space == std::string_view::npos
             ? std::pair{value, std::string_view{}}
             : std::pair{value.substr(0, space), trim(value.substr(space + 1))};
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
  return !world || (world->map().map_id() != "hel" && world->map().map_id() != "rift");
}
std::string display_name(const LogicalSession& state) {
  return state.name.empty() ? "Guest" : state.name;
}
std::uint32_t social_id(std::string_view digest) {
  std::uint32_t value{};
  std::from_chars(digest.data(), digest.data() + 8, value, 16);
  return value ? value : 1;
}
std::string_view guild_error(std::string_view command, std::string_view error) {
  if (error == "must-be-leader") {
    return command == "guild-invite" ? "Chat/CommandError/MustBeLeaderToInvite"
                                     : "Chat/CommandError/MustBeLeaderToDoThat";
  }
  if (error == "already-in-guild") {
    return command == "guild-invite" ? "Chat/CommandError/PlayerAlreadyInGuild"
                                     : "Chat/CommandError/AlreadyInGuild";
  }
  if (error == "name-required") {
    return command == "guild-create" ? "Chat/CommandError/MustHaveNameToCreateGuild"
                                     : "Chat/CommandError/MustHaveNameToJoinGuild";
  }
  if (error == "leader-cannot-leave") return "Chat/CommandError/CannotLeaveGuildAsLeader";
  if (error == "not-in-guild") return "Chat/CommandError/NotInGuild";
  if (error == "invalid-guild-name") return "Chat/CommandError/InvalidGuildName";
  if (error == "invalid-guild-tag") return "Chat/CommandError/InvalidGuildTag";
  if (error == "guild-tag-taken") return "Chat/CommandError/GuildTagAlreadyInUse";
  if (error == "guild-full") return "Chat/CommandError/GuildFull";
  if (error == "pending-guild-invite") return "Chat/CommandError/PlayerHasPendingGuildInvite";
  if (error == "guild-invite-expired") return "Chat/CommandError/GuildInviteExpired";
  if (error == "target-not-found" || error == "target-not-in-guild")
    return "Chat/CommandError/TargetNotFound";
  return command == "guild-create" ? "Chat/CommandError/GuildCreateFailed"
                                   : "Chat/CommandError/InternalError";
}
}  // namespace

std::shared_ptr<LogicalSession> Sessions::online(const std::string& identity) const {
  const auto found = by_identity_.find(identity);
  if (found == by_identity_.end()) return {};
  auto state = found->second.lock();
  return state && !state->connections.empty() ? state : nullptr;
}
world::WorldInstance* Sessions::social_world(const LogicalSession& state) const {
  return router_ ? router_->world_for(state.account) : state.world;
}
world::WorldInstance* Sessions::squad_scope(world::WorldInstance* instance) const {
  return router_ ? router_->exterior_world(instance) : instance;
}
bool Sessions::squad_eligible(const LogicalSession& state) const {
  const auto* world = social_world(state);
  if (!squads_allowed(read_world(world))) return false;
  if (!world) return true;
  const auto* player = read_world(world)->players().find_account(state.account);
  return state.playing && player && player->phase == sim::PlayerPhase::alive;
}
void Sessions::reconcile_squads() {
  std::vector<std::string> departed;
  for (const auto& [identity, id] : squad_members_) {
    const auto player = online(identity);
    if (!player) {
      departed.push_back(identity);
      continue;
    }
    auto* world = social_world(*player);
    if (squad_scope(world) != squads_.at(id).scope || !squads_allowed(read_world(world))) {
      departed.push_back(identity);
    }
  }
  for (const auto& identity : departed) leave_squad(identity);
  std::erase_if(squad_invites_, [&](const auto& entry) {
    const auto recipient = online(entry.first);
    const auto inviter = online(entry.second.inviter);
    return (recipient && !squads_allowed(read_world(social_world(*recipient)))) ||
           (inviter && !squads_allowed(read_world(social_world(*inviter))));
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
    const auto player = online(identity);
    if (player && player->playing && social_world(*player) == state.world)
      result.push_back(player->account);
  }
  std::sort(result.begin(), result.end());
  return result;
}
std::vector<core::AccountId> Sessions::reward_squad(core::AccountId account) const {
  const auto identity = known_accounts_.find(account);
  if (identity == known_accounts_.end()) return {};
  const auto player = online(identity->second);
  if (!player || !player->playing || !player->world ||
      !squads_allowed(read_world(social_world(*player)))) return {};
  const auto membership = squad_members_.find(identity->second);
  if (membership == squad_members_.end()) return {};
  const auto* current_world = social_world(*player);
  std::vector<core::AccountId> result;
  for (const auto& member : squads_.at(membership->second).members) {
    const auto candidate = online(member);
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
    const auto player = online(member.account);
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

void Sessions::receive_social(LogicalSession& state, std::uint32_t command,
                               std::span<const std::uint8_t> payload) {
  reconcile_squads();
  namespace client = wire::protocol::client_command;
  std::string action;
  wire::Reader fields(payload);
  if (command == client::guild_create) {
    const auto name = fields.cstring();
    const auto tag = fields.cstring();
    action = "/guild-create " + name + " " + tag;
  } else if (command == client::guild_invite) action = "/guild-invite " + fields.cstring();
  else if (command == client::guild_transfer) action = "/guild-transfer-leader " + fields.cstring();
  else if (command == client::guild_motd) action = "/guild-motd " + fields.cstring();
  else if (command == client::guild_kick) action = "/guild-kick " + fields.cstring();
  else if (command == client::guild_accept) action = "/guild-accept";
  else if (command == client::guild_leave) action = "/guild-leave";
  else if (command == client::squad_invite) action = "/squad-invite " + fields.cstring();
  else if (command == client::squad_leave) action = "/squad-leave";
  else if (command == client::squad_accept) action = "/squad-accept";
  else if (command == client::squad_ignore) action = "/squad-ignore";
  const bool slash = command == wire::protocol::client_command::chat_command;
  if (command != wire::protocol::client_command::chat && !slash && action.empty()) return;
  if (!action.empty() && !fields.empty()) throw std::runtime_error("Trailing social request fields");
  wire::Reader reader(payload);
  auto text = action.empty() ? reader.cstring() : std::move(action);
  const auto channel = command == client::chat ? reader.varuint() : 0;
  auto target = command == client::chat ? reader.cstring() : std::string{};
  if ((command == client::chat || slash) && !reader.empty())
    throw std::runtime_error("Trailing chat request fields");
  const auto now = std::chrono::steady_clock::now();
  state.chat_credit = std::min(8.0, state.chat_credit +
      std::chrono::duration<double>(now - state.chat_refilled).count());
  state.chat_refilled = now;
  if (state.chat_credit < 1) {
    // At most one feedback per refill; repeated flood requests still advance
    // the cumulative receipt and never grow another player's output queue.
    if (state.chat_credit >= 0) queue_social(state, localized_notice("Chat/Spam"));
    state.chat_credit = -1;
    return;
  }
  state.chat_credit -= 1;
  text = std::string(trim(text));
  const bool is_command = slash || (!text.empty() && text.front() == '/');
  if (!core::valid_message(text, is_command ? 384 : 200, is_command ? 1152 : 512, is_command)) {
    social_notice(state, "Message is empty, too long, or contains invalid text.");
    return;
  }
  if (slash && text.front() != '/') social_notice(state, "Invalid command, type /help to list all commands.");
  else if (text.front() == '/') chat_command(state, text);
  else chat_message(state, std::move(text), channel, std::move(target));
}

void Sessions::chat_message(LogicalSession& state, std::string message, std::uint32_t channel,
                            std::string target) {
  if (guests_.is_admin(state.identity) && message.starts_with("!all ")) {
    if (!core::valid_message(message)) {
      social_notice(state, "Message is empty, too long, or contains invalid text.");
      return;
    }
    const auto text = "[ADMIN] " + display_name(state) + ": " + message.substr(5);
    broadcast_notice(text, {255, 0, 0});
    return;
  }
  if (channel == 5 && guests_.is_admin(state.identity)) {
    if (!core::valid_message(message)) {
      social_notice(state, "Message is empty, too long, or contains invalid text.");
      return;
    }
    const auto text = "[ADMIN] " + display_name(state) + ": " + message;
    broadcast_notice(text, {255, 0, 0});
    return;
  }
  if (state.admin_broadcast && guests_.is_admin(state.identity)) {
    if (!core::valid_message(message)) {
      social_notice(state, "Message is empty, too long, or contains invalid text.");
      return;
    }
    const auto text = "[ADMIN] " + display_name(state) + ": " + message;
    broadcast_notice(text, {255, 0, 0});
    return;
  }
  if (!core::valid_message(message)) {
    social_notice(state, "Message is empty, too long, or contains invalid text.");
    return;
  }
  if (channel > 5) {
    social_notice(state, "Invalid chat channel.");
    return;
  }
  if (channel == 3 && !state.social_settings.whispers) {
    social_notice(state, "Enable whispers in settings before sending one.");
    return;
  }
  std::vector<std::shared_ptr<LogicalSession>> recipients;
  if (channel == 3) {
    const auto identity = social_target(target);
    auto recipient = identity ? online(*identity) : nullptr;
    if (!recipient || recipient.get() == &state) {
      social_notice(state, "Whisper target is unavailable.");
      return;
    }
    recipients.push_back(std::move(recipient));
  } else if (channel == 1) {
    const auto membership = squad_members_.find(state.identity);
    if (membership == squad_members_.end()) {
      queue_social(state, localized_notice("Chat/SquadChannelNotInSquad"));
      return;
    }
    for (const auto& identity : squads_.at(membership->second).members) {
      if (auto recipient = online(identity)) recipients.push_back(std::move(recipient));
    }
  } else if (channel == 2) {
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
      if (auto recipient = online(member.account)) recipients.push_back(std::move(recipient));
    }
  } else {
    for (const auto& [identity, weak] : by_identity_) {
      (void)identity;
      if (auto recipient = weak.lock(); recipient && !recipient->connections.empty() &&
          (channel == 5 || (channel == 4 && recipient->world == state.world) ||
           (channel == 0 && nearby(state, *recipient)))) {
        recipients.push_back(std::move(recipient));
      }
    }
  }
  wire::SocialChat chat;
  chat.channel = channel;
  chat.message = message;
  chat.sender_name = display_name(state);
  chat.sender_account = store::public_account_id(state.identity);
  chat.level = world::level_from_experience(guests_.experience(state.identity));
  if (channel == 3) chat.whisper_target = display_name(*recipients.front());
  std::size_t delivered{};
  for (const auto& recipient : recipients) {
    const auto& settings = recipient->social_settings;
    if ((channel == 0 && !settings.local_chat) || (channel == 1 && !settings.squad_chat) ||
        (channel == 2 && !settings.guild_chat) || (channel == 3 && !settings.whispers)) continue;
    const auto blocked = guests_.blocked_accounts(recipient->identity);
    if (std::find(blocked.begin(), blocked.end(), state.identity) != blocked.end()) continue;
    const auto flower = recipient->world == state.world
                            ? recipient->wire_handles.find(state.body) : recipient->wire_handles.end();
    chat.sender_flower = flower == recipient->wire_handles.end() ? 0 : flower->second;
    // f2418 compares the sender identity with the local view entity, while the
    // overhead bubble independently attaches to the actual flower entity.
    chat.sender_id = recipient.get() == &state ? view_handle : chat.sender_flower;
    chat.bubble_position = state.playing && chat.sender_flower
                               ? std::optional{social_position(state)} : std::nullopt;
    chat.bubble_region = chat.bubble_position ? region_handle : 0;
    queue_social(*recipient, wire::chat_message_command(chat));
    if (channel == 3) recipient->whisper_reply = chat.sender_account;
    ++delivered;
  }
  if (channel == 3) {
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
  auto recipient = online(target);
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
  if (squad_members_.contains(target)) {
    queue_social(state, localized_notice(squad_members_.contains(state.identity)
        ? "Chat/CommandError/BothInSquadsAlready" : "Chat/Squad/Error/AlreadyHasSquad"));
    return false;
  }
  auto membership = squad_members_.find(state.identity);
  if (membership != squad_members_.end() &&
      squads_.at(membership->second).members.size() >= wire::limits::squad_capacity) {
    queue_social(state, localized_notice("Chat/CommandError/SquadFull"));
    return false;
  }
  const auto existing = squad_invites_.find(target);
  if (existing != squad_invites_.end() && existing->second.expires > std::chrono::steady_clock::now()) {
    queue_social(state, localized_notice("Chat/Squad/Error/PendingInvite"));
    return false;
  }
  if (membership == squad_members_.end()) {
    const auto id = next_squad_++;
    squads_.emplace(id, Squad{id, {state.identity}, squad_scope(social_world(state))});
    membership = squad_members_.emplace(state.identity, id).first;
    queue_social(state, localized_notice("Chat/Squad/Created"));
  }
  squad_invites_[target] = {membership->second, state.identity,
                           std::chrono::steady_clock::now() + invitation_lifetime};
  queue_social(state, localized_notice("Chat/Squad/InviteSent", {display_name(*recipient)}));
  queue_social(*recipient, localized_notice("UI/Squad/Invited2", {display_name(state)}));
  return true;
}
void Sessions::join_squad(Squad& squad, LogicalSession& state) {
  const auto joined = localized_notice("Chat/Squad/MemberJoined", {display_name(state)});
  for (const auto& member : squad.members) {
    if (auto recipient = online(member)) queue_social(*recipient, joined);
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
      !squads_.contains(invite->second.squad)) {
    squad_invites_.erase(state.identity);
    queue_social(state, localized_notice("Chat/Squad/Error/InviteExpired"));
    return;
  }
  if (squad_members_.contains(state.identity)) {
    queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    return;
  }
  auto& squad = squads_.at(invite->second.squad);
  if (squad.members.size() >= wire::limits::squad_capacity) {
    queue_social(state, localized_notice("Chat/Squad/Error/Full"));
    return;
  }
  const auto inviter = online(invite->second.inviter);
  if (!inviter) {
    queue_social(state, localized_notice("Chat/CommandError/TargetDisconnected"));
    return;
  }
  const auto inviter_membership = squad_members_.find(invite->second.inviter);
  if (!squad_eligible(state) || !squad_eligible(*inviter) ||
      squad_scope(social_world(state)) != squad.scope || social_world(*inviter) != social_world(state) ||
      inviter_membership == squad_members_.end() || inviter_membership->second != squad.id) {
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
  squad_invites_.erase(invite);
  join_squad(squad, state);
}
void Sessions::match_squad(LogicalSession& state) {
  if (!state.playing || !state.social_settings.auto_join_squads || !squad_eligible(state) ||
      state.squad_auto_after > std::chrono::steady_clock::now() ||
      squad_members_.contains(state.identity) || squad_invites_.contains(state.identity)) return;
  const auto level = world::level_from_experience(guests_.experience(state.identity));
  const auto level_limit = guests_.squad_level_limit();
  const auto blocked = guests_.blocked_accounts(state.identity);
  for (const auto& [identity, weak] : by_identity_) {
    auto candidate = weak.lock();
    if (!candidate || identity == state.identity || candidate->connections.empty() || !candidate->playing ||
        !candidate->social_settings.auto_join_squads || !squad_eligible(*candidate) ||
        social_world(*candidate) != social_world(state) ||
        candidate->squad_auto_after > std::chrono::steady_clock::now() ||
        !nearby(state, *candidate) || squad_invites_.contains(identity) ||
        std::find(blocked.begin(), blocked.end(), identity) != blocked.end()) continue;
    const auto other_level = world::level_from_experience(guests_.experience(identity));
    if (std::max(level, other_level) - std::min(level, other_level) > level_limit) continue;
    const auto other_blocks = guests_.blocked_accounts(identity);
    if (std::find(other_blocks.begin(), other_blocks.end(), state.identity) != other_blocks.end()) continue;
    auto membership = squad_members_.find(identity);
    if (membership != squad_members_.end() &&
        squads_.at(membership->second).members.size() >= wire::limits::squad_capacity) continue;
    if (membership == squad_members_.end()) {
      const auto id = next_squad_++;
      squads_.emplace(id, Squad{id, {identity}, squad_scope(social_world(state))});
      membership = squad_members_.emplace(identity, id).first;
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
  const auto departing = online(identity);
  if (departing) {
    departing->squad_auto_after = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    queue_social(*departing, localized_notice("Chat/Squad/Left"));
  }
  if (!members.empty()) {
    auto name = departing ? display_name(*departing) : guests_.name(identity);
    if (name.empty()) name = "Guest";
    const auto left = localized_notice("Chat/Squad/MemberLeft", {name});
    for (const auto& member : members) {
      if (auto recipient = online(member)) queue_social(*recipient, left);
    }
  }
  if (members.size() < 2) {
    for (const auto& member : members) {
      squad_members_.erase(member);
      if (auto player = online(member))
        player->squad_auto_after = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    }
    squads_.erase(id);
    std::erase_if(squad_invites_, [&](const auto& entry) { return entry.second.squad == id; });
  }
}

void Sessions::chat_command(LogicalSession& state, std::string_view message) {
  const auto [command, arguments] = word(message.substr(1));
  const auto [first, rest] = word(arguments);
  const auto fail_arguments = [&] {
    queue_social(state, localized_notice("Chat/CommandError/InvalidNumArguments"));
  };
  if (command == "help") {
    social_notice(state, "/local /map /global /squad /guild /w <name> <message> /r <message>  (admin: /global = red server-wide)");
    social_notice(state, "/squad-invite <name> /squad-leave /guild-create <name> <tag> /guild-invite <name>");
    social_notice(state, "/guild-transfer-leader <name> /guild-motd <text> /unblock <name> /unblock-all /print-players");
    return;
  }
  constexpr std::array<std::string_view, 6> channel_commands{"local", "squad", "guild", "whisper", "map", "global"};
  for (std::uint32_t channel = 0; channel < channel_commands.size(); ++channel) {
    if (command == channel_commands[channel] || (command == "w" && channel == 3)) {
      if (channel == 3) {
        if (first.empty() || rest.empty()) return fail_arguments();
        chat_message(state, std::string(rest), channel, std::string(first));
      } else chat_message(state, std::string(arguments), channel);
      return;
    }
  }
  if (command == "reply" || command == "r") {
    if (state.whisper_reply.empty()) social_notice(state, "No whisper to reply to.");
    else chat_message(state, std::string(arguments), 3, state.whisper_reply);
    return;
  }
  if (command == "admin") {
    if (!guests_.is_admin(state.identity)) {
      social_notice(state, "Unknown command.");
      return;
    }
    if (!arguments.empty()) {
      const auto text = "[ADMIN] " + display_name(state) + ": " + std::string(arguments);
      const auto recipients = broadcast_notice(text, {255, 0, 0});
      social_notice(state, "Broadcast sent to " + std::to_string(recipients) + " players.");
      return;
    }
    state.admin_broadcast = !state.admin_broadcast;
    social_notice(state, state.admin_broadcast
                             ? "Admin broadcast ON: chat lines now reach every player."
                             : "Admin broadcast OFF: back to nearby chat.");
    return;
  }
  if (command == "squad-create") {
    if (!arguments.empty()) return fail_arguments();
    if (!squads_allowed(read_world(social_world(state)))) {
      queue_social(state, localized_notice("Chat/CommandError/SquadsNotAllowedInThisMode"));
      return;
    }
    if (!squad_eligible(state)) {
      queue_social(state, localized_notice("Chat/CommandError/MustHaveFlower"));
      return;
    }
    if (squad_members_.contains(state.identity)) {
      queue_social(state, localized_notice("Chat/Squad/Error/CannotJoin"));
    } else {
      const auto id = next_squad_++;
      squads_.emplace(id, Squad{id, {state.identity}, squad_scope(social_world(state))});
      squad_members_[state.identity] = id;
      queue_social(state, localized_notice("Chat/Squad/Created"));
    }
    return;
  }
  if (command == "squad-accept") {
    if (!arguments.empty()) return fail_arguments();
    accept_squad(state);
    return;
  }
  if (command == "squad-ignore") {
    if (!arguments.empty()) return fail_arguments();
    squad_invites_.erase(state.identity);
    return;
  }
  if (command == "squad-leave") {
    if (!arguments.empty()) return fail_arguments();
    if (!squad_members_.contains(state.identity)) {
      queue_social(state, localized_notice("Chat/CommandError/NotInSquad"));
    } else {
      leave_squad(state.identity);
    }
    return;
  }
  if (command == "squad-public" || command == "squad-private" || command == "squad-find-public") {
    queue_social(state, localized_notice("Chat/CommandError/Invalid"));
    return;
  }
  const auto guild_result = [&](const store::SocialResult& result, std::string_view success) {
    queue_social(state, localized_notice(result.committed ? success : guild_error(command, result.error)));
    return result.committed;
  };
  const auto notify_guild = [&](const std::optional<store::Guild>& guild, const Bytes& notice) {
    if (!guild) return;
    for (const auto& member : guild->members) {
      if (member.account == state.identity) continue;
      if (auto player = online(member.account)) queue_social(*player, notice);
    }
  };
  if (command == "guild-create") {
    if (first.empty() || rest.empty() || word(rest).second.size()) return fail_arguments();
    if (!guests_.has_passkey(state.identity) &&
        world::level_from_experience(guests_.experience(state.identity)) < 25) {
      queue_social(state, localized_notice("Chat/CommandError/MustLevelToCreateGuild", {25}));
      return;
    }
    const auto result = guests_.create_guild(state.identity, std::string(first), std::string(rest));
    guild_result(result, "Chat/Guild/Created");
    return;
  }
  if (command == "guild-motd") {
    if (!core::valid_guild_motd(arguments)) return fail_arguments();
    const auto result = guests_.set_guild_motd(state.identity, std::string(arguments));
    guild_result(result, "Chat/Guild/MOTDUpdated");
    return;
  }
  if (command == "guild-accept" || command == "guild-leave") {
    if (!arguments.empty()) return fail_arguments();
    if (command == "guild-accept") {
      if (guild_result(guests_.accept_guild(state.identity), "Chat/Guild/Welcome")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/PlayerJoined", {display_name(state)}));
      }
    } else {
      const auto guild = guests_.guild(state.identity);
      if (guild_result(guests_.leave_guild(state.identity), "Chat/Guild/Left")) {
        notify_guild(guild, localized_notice("Chat/Guild/PlayerLeft", {display_name(state)}));
      }
    }
    return;
  }
  if (command == "unblock-all") {
    if (!arguments.empty()) return fail_arguments();
    social_notice(state, "Removed " + std::to_string(guests_.clear_blocks(state.identity)) + " players from block list.");
    return;
  }
  if (command == "print-players") {
    if (!arguments.empty()) return fail_arguments();
    for (const auto& [identity, weak] : by_identity_) {
      if (auto player = weak.lock(); player && !player->connections.empty() && nearby(state, *player))
        social_notice(state, display_name(*player) + " " + store::public_account_id(identity));
    }
    return;
  }
  if (command == "squad-invite" || command == "guild-invite" || command == "guild-kick" ||
      command == "guild-transfer-leader" || command == "block" || command == "unblock") {
    if (first.empty() || !rest.empty()) return fail_arguments();
    const auto target = social_target(first);
    if (!target) {
      queue_social(state, localized_notice("Chat/CommandError/TargetNotFound"));
      return;
    }
    if (*target == state.identity) {
      queue_social(state, localized_notice(command == "guild-kick"
          ? "Chat/CommandError/GuildCannotKickSelf" : "Chat/CommandError/TargetSelf"));
      return;
    }
    if (command == "squad-invite") { invite_squad(state, *target); return; }
    if (command == "guild-invite") {
      auto player = online(*target);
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
      if (guild_result(guests_.invite_guild(state.identity, *target), "Chat/Guild/InviteSent")) {
        if (const auto guild = guests_.guild(state.identity)) {
          queue_social(*player, localized_notice("Chat/Guild/Invited", {guild->name}));
        }
      }
      return;
    }
    if (command == "guild-kick") {
      if (guild_result(guests_.kick_guild(state.identity, *target), "Chat/Guild/Kicked")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/PlayerLeft", {guests_.name(*target)}));
        if (auto player = online(*target)) queue_social(*player, localized_notice("Chat/Guild/Left"));
      }
      return;
    }
    if (command == "guild-transfer-leader") {
      if (guild_result(guests_.transfer_guild(state.identity, *target), "Chat/Guild/LeadershipTransferred")) {
        notify_guild(guests_.guild(state.identity),
                     localized_notice("Chat/Guild/NewLeader", {guests_.name(*target)}));
      }
      return;
    }
    const auto result = guests_.set_blocked(state.identity, *target, command == "block");
    social_notice(state, result.committed ? "Done." : "Action rejected: " + result.error);
    return;
  }
  social_notice(state, "Invalid command, type /help to list all commands.");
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
      else if (profile->second.guild) tag = profile->second.guild->tag;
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
      auto player = online(identity);
      value.member_names[index] = player ? display_name(*player) : guests_.name(identity);
      const auto member = profiles.find(identity);
      if (member == profiles.end()) value.member_guild_tags[index] = guests_.guild_tag(identity);
      else if (member->second.guild) value.member_guild_tags[index] = member->second.guild->tag;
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
    if (auto player = online(invite->second.inviter)) inviter = display_name(*player);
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
