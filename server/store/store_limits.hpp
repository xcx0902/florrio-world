#pragma once

#include <cstddef>
#include <cstdint>

namespace florr::store::limits {

inline constexpr std::size_t token_bytes = 128;
inline constexpr std::size_t drop_key_bytes = 256;
inline constexpr std::size_t rules_version_bytes = 128;
inline constexpr std::size_t map_id_bytes = 64;
inline constexpr std::size_t checkpoint_id_bytes = 128;
inline constexpr std::size_t passkey_credential_id_bytes = 2048;
inline constexpr std::size_t passkey_public_key_bytes = 4096;
inline constexpr std::size_t passkey_user_handle_bytes = 128;
inline constexpr std::size_t password_minimum_bytes = 8;
inline constexpr std::size_t password_maximum_bytes = 128;
inline constexpr std::size_t password_salt_bytes = 16;
inline constexpr std::size_t password_digest_bytes = 64;
inline constexpr std::size_t password_key_bytes = 32;
inline constexpr std::size_t password_scrypt_memory_bytes = 64 * 1024 * 1024;
inline constexpr std::size_t operation_key_bytes = 256;
inline constexpr std::size_t maximum_inventory_slots = 20;
inline constexpr std::size_t maximum_active_loadout_slots = 10;
inline constexpr std::size_t maximum_loadout_fields = 64;
inline constexpr std::size_t maximum_area_overrides = 128;
inline constexpr std::size_t maximum_reward_pool_entries = 1180;
inline constexpr std::size_t maximum_field_bytes = 4096;
inline constexpr std::size_t maximum_field_batch_bytes = 8192;
inline constexpr std::size_t maximum_progress_page = 1024;
inline constexpr std::size_t maximum_progress_notice_batch = 128;
inline constexpr std::size_t maximum_social_storage = 1024;
inline constexpr std::size_t maximum_guild_members = 100;
inline constexpr std::size_t maximum_absorb_items = 944;
inline constexpr std::size_t maximum_field_tag = 255;
inline constexpr std::size_t maximum_plinko_path = 65535;
inline constexpr double maximum_npc_time = 1e12;
inline constexpr std::size_t minimum_nickname_bytes = 3;
inline constexpr std::size_t maximum_nickname_bytes = 13;
inline constexpr std::uint32_t default_squad_level_limit = 20;
inline constexpr std::uint32_t maximum_petal_type = 118;
inline constexpr std::uint8_t maximum_rarity = 9;
inline constexpr std::uint8_t maximum_droppable_rarity = 7;
inline constexpr std::uint8_t maximum_shop_discount = 3;
inline constexpr std::int64_t maximum_experience = (std::int64_t{1} << 53) - 1;
inline constexpr std::int64_t maximum_version = 0x7fff'ffff'ffff'ffffLL;

}  // namespace florr::store::limits
