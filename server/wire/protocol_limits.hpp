#pragma once

#include <cstddef>
#include <cstdint>

namespace florr::wire::limits {

inline constexpr std::size_t squad_capacity = 4;
inline constexpr std::size_t guild_capacity = 100;
inline constexpr std::size_t scoreboard_capacity = 10;
inline constexpr std::size_t shop_offer_count = 10;
inline constexpr std::size_t maximum_loadout_slots = 20;
inline constexpr std::size_t maximum_petal_slots = 10;
inline constexpr std::size_t rarity_slots = 10;
inline constexpr std::size_t maximum_unique_cooldowns = 119;
inline constexpr std::uint32_t maximum_entity_effect_flags = 1023;
inline constexpr std::uint8_t maximum_rarity = 9;
inline constexpr std::uint8_t maximum_droppable_rarity = 7;
inline constexpr std::uint8_t maximum_assembler_recipe = 19;
inline constexpr std::uint32_t maximum_item_type = 118;
inline constexpr std::uint32_t maximum_mob_type = 84;
inline constexpr std::uint32_t maximum_chat_channel = 5;
inline constexpr std::size_t maximum_chat_message_bytes = 512;
inline constexpr std::size_t maximum_display_name_bytes = 96;
inline constexpr std::size_t maximum_nickname_request_bytes = 64;
inline constexpr std::size_t maximum_wire_string_bytes = 128;
inline constexpr std::size_t maximum_guild_motd_bytes = 1024;
inline constexpr std::size_t maximum_guild_tag_bytes = 24;
inline constexpr std::size_t maximum_guild_map_index = 30;
inline constexpr std::size_t maximum_passkey_bytes = 1024;
inline constexpr std::size_t maximum_entity_name_bytes = 96;
inline constexpr std::size_t maximum_request_records = 1024;
inline constexpr std::uint8_t maximum_combat_number_kind = 5;
inline constexpr std::uint8_t maximum_entity_flags = 3;
inline constexpr std::uint8_t maximum_shop_discount = 3;

}  // namespace florr::wire::limits
