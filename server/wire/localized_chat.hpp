#pragma once

#include "protocol.hpp"
#include "writer.hpp"

#include <algorithm>
#include <array>
#include <initializer_list>
#include <span>
#include <stdexcept>
#include <string_view>
#include <variant>

namespace florr::wire {

// Numeric dictionary from 52618cae f2390, checked by social-protocol-probe.mjs.
struct ChatKey {
  std::string_view path;
  std::uint32_t id;
};
inline constexpr ChatKey chat_keys[] = {
    {"Chat/CommandError/AlreadyInGuild", 596},
    {"Chat/CommandError/BothInSquadsAlready", 611},
    {"Chat/CommandError/CannotLeaveGuildAsLeader", 603},
    {"Chat/CommandError/GuildCannotKickSelf", 610},
    {"Chat/CommandError/GuildCreateFailed", 602},
    {"Chat/CommandError/GuildFull", 606},
    {"Chat/CommandError/GuildInviteExpired", 609},
    {"Chat/CommandError/GuildTagAlreadyInUse", 601},
    {"Chat/CommandError/InternalError", 583},
    {"Chat/CommandError/Invalid", 560},
    {"Chat/CommandError/InvalidGuildName", 599},
    {"Chat/CommandError/InvalidGuildTag", 600},
    {"Chat/CommandError/InvalidNumArguments", 563},
    {"Chat/CommandError/MustBeLeaderToDoThat", 604},
    {"Chat/CommandError/MustBeLeaderToInvite", 605},
    {"Chat/CommandError/MustHaveFlower", 569},
    {"Chat/CommandError/MustHaveNameToCreateGuild", 597},
    {"Chat/CommandError/MustHaveNameToJoinGuild", 593},
    {"Chat/CommandError/MustLevelToCreateGuild", 598},
    {"Chat/CommandError/NotInGuild", 592},
    {"Chat/CommandError/NotInSquad", 568},
    {"Chat/CommandError/OtherPlayerSquadFull", 612},
    {"Chat/CommandError/PlayerAlreadyInGuild", 607},
    {"Chat/CommandError/PlayerHasPendingGuildInvite", 608},
    {"Chat/CommandError/SquadFull", 595},
    {"Chat/CommandError/SquadIncompatibleLevels", 613},
    {"Chat/CommandError/SquadsNotAllowedInThisMode", 594},
    {"Chat/CommandError/TargetDisconnected", 580},
    {"Chat/CommandError/TargetMustHaveFlower", 582},
    {"Chat/CommandError/TargetNotFound", 581},
    {"Chat/CommandError/TargetSelf", 579},
    {"Chat/DamageDone/Self", 521},
    {"Chat/Gambler/Idle", 670},
    {"Chat/Guild/Created", 551},
    {"Chat/Guild/InviteSent", 553},
    {"Chat/Guild/Invited", 550},
    {"Chat/Guild/Kicked", 556},
    {"Chat/Guild/LeadershipTransferred", 554},
    {"Chat/Guild/Left", 552},
    {"Chat/Guild/MOTDUpdated", 557},
    {"Chat/Guild/NewLeader", 549},
    {"Chat/Guild/PlayerJoined", 547},
    {"Chat/Guild/PlayerLeft", 548},
    {"Chat/Guild/Welcome", 555},
    {"Chat/GuildChannelDisabled", 511},
    {"Chat/GuildChannelNotInGuild", 510},
    {"Chat/Marked", 501},
    {"Chat/MatchEnded", 519},
    {"Chat/MatchEnding", 518},
    {"Chat/MatchWinner", 520},
    {"Chat/MobDefeated", 493},
    {"Chat/MobSpawnedHere", 487},
    {"Chat/MobSpawnedSomewhere", 488},
    {"Chat/Oracle/Idle", 614},
    {"Chat/Oracle/Prediction", 656},
    {"Chat/PetalCraftedNamed", 474},
    {"Chat/PetalCraftedUnnamed", 473},
    {"Chat/PetalFoundNamed", 480},
    {"Chat/PetalFoundUnnamed", 479},
    {"Chat/Revived", 500},
    {"Chat/Spam", 504},
    {"Chat/Squad/Created", 522},
    {"Chat/Squad/Error/AlreadyHasSquad", 536},
    {"Chat/Squad/Error/CannotJoin", 532},
    {"Chat/Squad/Error/Full", 534},
    {"Chat/Squad/Error/InviteExpired", 528},
    {"Chat/Squad/Error/LevelDifference", 533},
    {"Chat/Squad/Error/NotAllowed", 529},
    {"Chat/Squad/Error/PendingInvite", 535},
    {"Chat/Squad/InviteSent", 527},
    {"Chat/Squad/Joined", 523},
    {"Chat/Squad/Left", 524},
    {"Chat/Squad/MemberJoined", 525},
    {"Chat/Squad/MemberLeft", 526},
    {"Chat/SquadChannelNotInSquad", 509},
    {"Chat/TargetDummy/Damaged/1", 666},
    {"Chat/TargetDummy/Damaged/2", 667},
    {"Chat/TargetDummy/Damaged/3", 668},
    {"Chat/TargetDummy/Damaged/4", 669},
    {"Chat/Titan/Idle", 681},
    {"Chat/Trader/Idle", 690},
    {"UI/Squad/Invited2", 1749},
};

inline constexpr std::uint32_t chat_key_id(std::string_view key) {
  const auto entry = std::ranges::lower_bound(chat_keys, key, {}, &ChatKey::path);
  if (entry == std::end(chat_keys) || entry->path != key) {
    throw std::invalid_argument("Unknown native chat key");
  }
  return entry->id;
}

struct ChatMob {
  std::uint32_t type, rarity;
};
struct ChatPetal {
  std::uint32_t type, rarity;
};
using ChatArgument = std::variant<std::int32_t, std::uint32_t, double, std::string_view, ChatMob, ChatPetal>;
using ChatColor = std::array<std::uint8_t, 3>;

// f1538 reads a typed argument vector shared by opcode 7 and chat body variant 1.
inline void write_localized_text(Writer& writer, std::string_view key,
                                 std::span<const ChatArgument> arguments) {
  writer.varuint(chat_key_id(key)).varuint(static_cast<std::uint32_t>(arguments.size()));
  for (const auto& argument : arguments) {
    if (const auto* text = std::get_if<std::string_view>(&argument)) {
      writer.varuint(11).cstring(*text);
    } else if (const auto* value = std::get_if<std::int32_t>(&argument)) {
      writer.varuint(3).varint64(*value);
    } else if (const auto* seed = std::get_if<std::uint32_t>(&argument)) {
      writer.varuint(7).varuint(*seed);
    } else if (const auto* amount = std::get_if<double>(&argument)) {
      writer.varuint(10).f64(*amount);
    } else if (const auto* mob = std::get_if<ChatMob>(&argument)) {
      writer.varuint(12).varuint(mob->type).u8(static_cast<std::uint8_t>(mob->rarity));
    } else {
      const auto petal = std::get<ChatPetal>(argument);
      writer.varuint(15).varuint(petal.type).u8(static_cast<std::uint8_t>(petal.rarity));
    }
  }
}

inline std::vector<std::uint8_t> localized_notice(std::string_view key,
    std::span<const ChatArgument> arguments, ChatColor color) {
  Writer writer;
  writer.varuint(protocol::server_command::localized_notice);
  write_localized_text(writer, key, arguments);
  writer.append(color);
  return std::move(writer.bytes);
}

inline std::vector<std::uint8_t> localized_notice(
    std::string_view key, std::initializer_list<ChatArgument> arguments = {}) {
  const ChatColor color = key.starts_with("Chat/Squad/") || key == "UI/Squad/Invited2"
                              ? ChatColor{255, 148, 201} : ChatColor{255, 210, 120};
  return localized_notice(key, arguments, color);
}

}  // namespace florr::wire
