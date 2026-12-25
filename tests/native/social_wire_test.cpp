#include "wire/projection.hpp"
#include "wire/social.hpp"
#include "wire/localized_chat.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace florr;

template <class Action>
void rejects(Action action, const char* label) {
  try {
    action();
  } catch (const std::runtime_error&) {
    return;
  }
  throw std::runtime_error(label);
}

std::string hex(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream result;
  result << std::hex << std::setfill('0');
  for (const auto byte : bytes) result << std::setw(2) << static_cast<unsigned>(byte);
  return result.str();
}

void validate() {
  rejects([] {
    wire::SocialChat chat;
    chat.channel = 6;
    wire::chat_message_command(chat);
  }, "Unsupported chat channel accepted");
  rejects([] {
    wire::SocialChat chat;
    chat.message.assign(513, 'a');
    wire::chat_message_command(chat);
  }, "Oversized chat message accepted");
  rejects([] {
    wire::SocialGuildProjection guild;
    guild.member_names[0] = std::string("a\0b", 3);
    wire::social_guild_delta(32769, guild);
  }, "Embedded NUL in guild member accepted");
  rejects([] {
    wire::SocialGuildProjection guild;
    guild.motd.assign(1025, 'a');
    wire::social_guild_delta(32769, guild);
  }, "Oversized guild MOTD accepted");
  rejects([] { wire::social_squad_delta(0, {}); }, "Zero social handle accepted");
  rejects([] {
    wire::social_invites_delta(32769, std::string(129, 'a'), std::nullopt);
  }, "Oversized squad inviter accepted");
  rejects([] {
    wire::SocialGuildProjection guild;
    guild.member_maps[0] = 30;
    wire::social_guild_delta(32769, guild);
  }, "Out-of-range map would abort the native guild roster");
  rejects([] { wire::player_rarity_delta(32769, 10); }, "Invalid player rarity accepted");
}

// The JavaScript protocol probe feeds these actual C++ writer bytes into the
// original frozen Wasm. Validation of destinations/boundaries belongs there;
// this fixture generator deliberately does not mirror the native reader.
void fixtures() {
  std::cout << '{';
  bool first = true;
  const auto emit = [&](const std::string& name, const auto& bytes) {
    if (!first) std::cout << ',';
    first = false;
    std::cout << '"' << name << "\":\"" << hex(bytes) << '"';
  };
  for (const auto& key : wire::chat_keys) {
    emit(std::string(key.path), wire::Writer{}.varuint(wire::chat_key_id(key.path)).bytes);
  }
  const wire::ChatMob ant{5, 7};
  emit("spawn", wire::localized_notice("Chat/MobSpawnedSomewhere", {ant, ""}));
  emit("summon", wire::localized_notice("Chat/MobSpawnedHere", {ant, "sacrifice"}));
  emit("defeat", wire::localized_notice("Chat/MobDefeated", {ant, 2, "A", "B"}));
  emit("damage", wire::localized_notice("Chat/DamageDone/Self", {12345678.5, ant}));
  emit("square", wire::localized_notice("Chat/PetalCraftedNamed", {wire::ChatPetal{4, 2}, "Player"}));
  emit("forge", wire::localized_notice("Chat/PetalCraftedUnnamed", {wire::ChatPetal{5, 9}}));
  emit("revive", wire::localized_notice("Chat/Revived", {"A"}));
  emit("mark", wire::localized_notice("Chat/Marked", {"B"}));
  emit("joined", wire::localized_notice("Chat/Squad/Joined"));
  emit("guild_created", wire::localized_notice("Chat/Guild/Created"));
  emit("trader", wire::localized_notice("Chat/Trader/Idle", {2u}));
  emit("gambler", wire::localized_notice("Chat/Gambler/Idle", {9u}));
  emit("prediction", wire::localized_notice("Chat/Oracle/Prediction", {2u}));
  for (std::uint32_t channel = 0; channel != 6; ++channel) {
    wire::SocialChat chat;
    chat.channel = channel;
    chat.message = "你好🌸 channel-" + std::to_string(channel);
    chat.sender_name = "Sender中文";
    chat.sender_guild_tag.assign(64, 'a');
    chat.sender_id = chat.sender_flower = 32769;
    if (channel % 2 == 0) {
      chat.bubble_position = core::Vec2{123.25, -456.75};
      chat.bubble_region = 32771;
    }
    chat.level = 25;
    chat.whisper_target = channel == 3 ? "Target中文" : "";
    emit("chat" + std::to_string(channel), wire::chat_message_command(chat));
  }
  for (const std::uint32_t level : {1u, 25u, 200u}) {
    emit("level" + std::to_string(level), wire::player_level_delta(32769, level));
  }
  for (const std::uint32_t rarity : {0u, 4u, 9u}) {
    emit("rarity" + std::to_string(rarity), wire::player_rarity_delta(32769, rarity));
  }
  wire::SocialGuildProjection guild;
  guild.name = "Native Guild";
  guild.tag = "NT";
  guild.leader = "first-account";
  guild.motd = "你好<n/>World";
  guild.member_names[0] = "First-中文";
  guild.member_names[99] = "Last🌸";
  guild.member_accounts[0] = "first-account";
  guild.member_accounts[99] = "last-account";
  guild.member_ids[0] = 12345;
  guild.member_ids[99] = 54321;
  guild.member_flags[0] = 39;
  guild.member_flags[99] = 37;
  guild.member_maps[0] = 1;
  guild.member_maps[99] = 2;
  guild.member_flowers[0] = 32771;
  guild.member_flowers[99] = 32772;
  emit("guild", wire::social_guild_delta(32769, guild));
  guild.member_flowers = {};
  emit("guild_flowers_empty", wire::social_guild_delta(32769, guild));
  wire::SocialSquadProjection squad;
  squad.member_flowers[0] = 32771;
  squad.member_flowers[3] = 32772;
  squad.member_ids[0] = 12345;
  squad.member_ids[3] = 54321;
  squad.member_names[0] = "First-中文";
  squad.member_names[3] = "Last🌸";
  squad.member_guild_tags[0] = "FT";
  squad.member_guild_tags[3] = "LT";
  squad.member_flags[0] = 3;
  squad.member_flags[3] = 1;
  emit("squad", wire::social_squad_delta(32770, squad));
  emit("invites", wire::social_invites_delta(32773, "Squad邀请人🌸",
        wire::SocialGuildInvite{"GuildFirst中文", "GuildSecond🌸"}));
  emit("invites_empty", wire::social_invites_delta(32773, std::nullopt, std::nullopt));
  std::cout << "}\n";
}
}  // namespace

int main(int argc, char** argv) {
  try {
    validate();
    if (argc == 2 && std::string_view(argv[1]) == "--emit-fixtures") {
      fixtures();
    } else {
      std::cout << "Social wire validation passed; native destinations are verified by social-protocol-probe.mjs\n";
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
