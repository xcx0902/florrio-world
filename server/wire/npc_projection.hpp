#pragma once

#include "core/math.hpp"
#include "entity_record.hpp"
#include "localized_chat.hpp"
#include "protocol_limits.hpp"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace florr::wire {

namespace npc_interaction {
inline constexpr std::uint16_t trader = 64;
inline constexpr std::uint16_t oracle = 128;
inline constexpr std::uint16_t titan = 256;
inline constexpr std::uint16_t crystal = 512;
}  // namespace npc_interaction

struct AssemblerOffer {
  std::uint8_t recipe{};
  std::uint8_t rarity{};
  bool operator==(const AssemblerOffer&) const = default;
};

struct NpcChat {
  std::uint32_t type{};
  std::string_view key;
  std::uint32_t flower{}, region{};
  std::optional<core::Vec2> position;
  std::uint32_t line{};
};

// f2418 sender-name variant1 resolves the original mob name and green NPC style.
inline std::vector<std::uint8_t> npc_chat_command(const NpcChat& chat) {
  if ((chat.type != 57 && chat.type != 62 && chat.type != 63 && chat.type != 64 &&
       chat.type != 66 && chat.type != 75 && chat.type != 84) ||
      (chat.position && (!chat.position->finite() || !chat.region || !chat.flower))) {
    throw std::runtime_error("Invalid native NPC chat");
  }
  Writer writer;
  writer.varuint(protocol::server_command::chat).u8(0).varuint(0).varuint(1);
  const std::array<ChatArgument, 1> arguments{chat.line};
  write_localized_text(writer, chat.key, std::span(arguments).first(chat.type == 57 ? 0 : 1));
  writer.varuint(1).varuint(chat.type).u8(0).cstring("").u32(0)
      .cstring("").u8(chat.position ? 1 : 0);
  if (chat.position) {
    writer.f32(static_cast<float>(chat.position->x))
        .f32(static_cast<float>(chat.position->y));
  }
  return writer.u32(chat.position ? chat.region : 0)
      .u32(chat.position ? chat.flower : 0).varuint(0).cstring("").bytes;
}

// f3969 selects the existing NPC panel from the followed player's effect flags.
// f1545 reads an optional recipe byte and rarity varuint for the Assembler.
inline std::vector<std::uint8_t> npc_interaction_delta(
    std::uint32_t player, std::uint16_t flags,
    std::optional<AssemblerOffer> assembler = std::nullopt) {
  if (!player || flags > limits::maximum_entity_effect_flags ||
      (assembler && (assembler->recipe > limits::maximum_assembler_recipe ||
                     assembler->rarity > limits::maximum_rarity))) {
    throw std::runtime_error("Invalid native NPC interaction");
  }
  return SparseEntity(player)
      .u16(protocol::entity_field::effect_flags, flags)
      .field(protocol::entity_field::assembler_offer, [assembler](Writer& writer) {
        writer.u8(assembler ? 1 : 0);
        if (assembler) writer.u8(assembler->recipe).varuint(assembler->rarity);
      }).finish();
}

struct UniqueCooldown {
  std::uint32_t type{};
  std::uint64_t expires_at{};
};

// f1568 field117 fills world+23360; each indexed value is unsigned LEB128 u64.
// Include a zero expiry when clearing an already projected cooldown.
inline std::vector<std::uint8_t> unique_cooldowns_delta(
    std::uint32_t world, std::span<const UniqueCooldown> cooldowns) {
  if (!world || cooldowns.size() > limits::maximum_unique_cooldowns) {
    throw std::runtime_error("Invalid Unique cooldowns");
  }
  std::vector<UniqueCooldown> sorted(cooldowns.begin(), cooldowns.end());
  std::sort(sorted.begin(), sorted.end(),
            [](const auto& left, const auto& right) { return left.type < right.type; });
  return SparseEntity(world)
      .field(protocol::entity_field::unique_cooldowns, [&sorted](Writer& writer) {
        std::uint32_t previous{};
        for (auto value : sorted) {
          const auto index = value.type + 1;
          if (value.type > limits::maximum_item_type || index <= previous) {
            throw std::runtime_error("Invalid indexed Unique cooldown");
          }
          writer.varuint((index - previous) ^ protocol::tags::xor_mask);
          do {
            const auto byte = static_cast<std::uint8_t>(value.expires_at & 127u);
            value.expires_at >>= 7;
            writer.u8(byte | (value.expires_at ? 128u : 0u));
          } while (value.expires_at);
          previous = index;
        }
        writer.varuint(protocol::tags::end);
      }).finish();
}

inline std::vector<std::uint8_t> trade_result_command(bool success) {
  return Writer{}.varuint(protocol::server_command::trade_result).u8(success ? 1 : 0).bytes;
}

inline std::vector<std::uint8_t> oracle_craft_result_command(bool success) {
  return Writer{}.varuint(protocol::server_command::oracle_craft_result).u8(success ? 1 : 0).bytes;
}

inline std::vector<std::uint8_t> forge_result_command(bool success) {
  return Writer{}.varuint(protocol::server_command::forge_result).u8(success ? 1 : 0).bytes;
}

inline std::vector<std::uint8_t> assemble_result_command(
    bool success, std::uint8_t recipe, std::uint8_t rarity, std::uint32_t count) {
  if (recipe > limits::maximum_assembler_recipe || rarity > limits::maximum_rarity) {
    throw std::runtime_error("Invalid native Assembler result");
  }
  return Writer{}.varuint(protocol::server_command::assemble_result).u8(success ? 1 : 0)
      .u8(recipe).varuint(rarity).varuint(count).bytes;
}

inline std::vector<std::uint8_t> absorb_result_command(
    std::uint32_t count, std::uint32_t type, std::uint8_t rarity, bool success) {
  if (!type || type > limits::maximum_item_type ||
      rarity > limits::maximum_droppable_rarity) {
    throw std::runtime_error("Invalid native Absorb result");
  }
  return Writer{}.varuint(protocol::server_command::absorb_result).varuint(count)
      .varuint(type).u8(rarity).u8(success ? 1 : 0).bytes;
}

}  // namespace florr::wire
