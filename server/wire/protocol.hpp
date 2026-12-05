#pragma once

#include <array>
#include <cstdint>
#include <string_view>

// Version-bound IDs recovered from the frozen original client.
// Evidence: reference/2026-12-04/evidence/client-update/agent-wire-report.md
// Final field meanings: reference/2026-12-04/evidence/client-update/semantic-field-corrections.json
// Reliable command IDs, transport opcodes and entity tags are separate namespaces.
namespace florr::wire::protocol {
inline constexpr std::string_view build = "367f7f58cf1d58cdab9c5375804f83d84adb471f";

namespace client_command {
inline constexpr std::uint32_t renderer_state = 9U;
inline constexpr std::uint32_t swap_equipment = 42U;
inline constexpr std::uint32_t craft = 44U;
inline constexpr std::uint32_t select_loadout = 53U;
inline constexpr std::uint32_t equip_from_inventory = 32U;
inline constexpr std::uint32_t assign_secondary = 27U;
inline constexpr std::uint32_t leave_run = 43U;
inline constexpr std::uint32_t unequip_to_inventory = 88U;
inline constexpr std::uint32_t ready = 45U;
inline constexpr std::uint32_t initialize = 17U;
inline constexpr std::uint32_t initialize_reply = 70U;
inline constexpr std::uint32_t buy_talent = 8U;
inline constexpr std::uint32_t client_environment = 28U;
inline constexpr std::uint32_t renderer_scale = 37U;
inline constexpr std::uint32_t select_map = 25U;
inline constexpr std::uint32_t refund_talent = 39U;
inline constexpr std::uint32_t settings = 22U;
inline constexpr std::uint32_t input = 2U;
inline constexpr std::uint32_t nickname = 6U;
inline constexpr std::uint32_t exit_status = 41U;
inline constexpr std::uint32_t fingerprint = 100U;
inline constexpr std::uint32_t continue_after_death = 57U;
inline constexpr std::uint32_t chat = 74U;
inline constexpr std::uint32_t reset_talents = 13U;
inline constexpr std::uint32_t passkey_challenge = 3U;
inline constexpr std::uint32_t passkey_create = 89U;
inline constexpr std::uint32_t passkey_get = 51U;
inline constexpr std::uint32_t world_loaded = 72U;
}  // namespace client_command

namespace server_command {
inline constexpr std::uint32_t identity = 92U;
inline constexpr std::uint32_t profile = 24U;
inline constexpr std::uint32_t notice = 46U;
inline constexpr std::uint32_t pickup_notice = 79U;
inline constexpr std::uint32_t settings = 22U;
inline constexpr std::uint32_t initialize = 70U;
inline constexpr std::uint32_t craft_result = 95U;
inline constexpr std::uint32_t warp_start = 96U;
inline constexpr std::uint32_t warp_end = 14U;
inline constexpr std::uint32_t lightning_arc = 75U;
inline constexpr std::uint32_t hit_flash = 58U;
inline constexpr std::uint32_t combat_number = 99U;
inline constexpr std::uint32_t passkey_challenge = 11U;
inline constexpr std::uint32_t passkey_unknown = 34U;
inline constexpr std::uint32_t passkey_failed = 84U;
}  // namespace server_command

namespace entity_field {
inline constexpr std::uint32_t flower_flags = 15U;
inline constexpr std::uint32_t gaze = 14U;
inline constexpr std::uint32_t talents = 25U;
inline constexpr std::uint32_t equipment = 22U;
inline constexpr std::uint32_t radius = 8U;
inline constexpr std::uint32_t slot_counter = 1U;
inline constexpr std::uint32_t slot_flags = 2U;
inline constexpr std::uint32_t slot_health = 4U;
inline constexpr std::uint32_t slot_recharge = 3U;
inline constexpr std::uint32_t slot_index = 5U;
inline constexpr std::uint32_t position_y = 31U;
inline constexpr std::uint32_t position_x = 29U;
inline constexpr std::uint32_t angle = 32U;
inline constexpr std::uint32_t petal_descriptor = 9U;
inline constexpr std::uint32_t petal_flags = 10U;
inline constexpr std::uint32_t health = 11U;
inline constexpr std::uint32_t shield = 12U;
inline constexpr std::uint32_t health_flags = 13U;
inline constexpr std::uint32_t status_labels = 54U;
inline constexpr std::uint32_t render_flags = 28U;
inline constexpr std::uint32_t render_layer = 27U;
inline constexpr std::uint32_t projectile_flags = 33U;
inline constexpr std::uint32_t projectile_type = 34U;
inline constexpr std::uint32_t name = 80U;
inline constexpr std::uint32_t name_metadata = 81U;
inline constexpr std::uint32_t monotonic_milliseconds = 85U;
inline constexpr std::uint32_t unix_seconds = 83U;
inline constexpr std::uint32_t mob_descriptor = 57U;
inline constexpr std::uint32_t mob_flags = 58U;
inline constexpr std::uint32_t loot_descriptor = 100U;
inline constexpr std::uint32_t loot_flags = 101U;
inline constexpr std::uint32_t loot_count = 102U;
inline constexpr std::uint32_t portal_color = 99U;
inline constexpr std::uint32_t map_resource = 70U;
inline constexpr std::uint32_t attached_source = 44U;
inline constexpr std::uint32_t petal_owner = 43U;
inline constexpr std::uint32_t mob_state = 35U;
inline constexpr std::uint32_t segment_leader = 87U;
inline constexpr std::uint32_t death_source = 65U;
inline constexpr std::uint32_t view_flags = 63U;
inline constexpr std::uint32_t view_zoom = 61U;
inline constexpr std::uint32_t view_follow = 67U;
inline constexpr std::uint32_t camera_y = 68U;
inline constexpr std::uint32_t camera_x = 62U;
inline constexpr std::uint32_t effect_flags = 50U;
inline constexpr std::uint32_t web_flags = 59U;
}  // namespace entity_field

namespace entity_component {
inline constexpr std::uint32_t radius = 2U;
inline constexpr std::uint32_t transform = 7U;
}  // namespace entity_component

namespace entity_header {
inline constexpr std::uint32_t xor_mask = 68U;
inline constexpr std::uint32_t full = 1U;
inline constexpr std::uint32_t arriving = 2U;
inline constexpr std::uint32_t skip_component_list = 8U;
inline constexpr std::uint32_t component_bitmask = 64U;
}  // namespace entity_header

namespace tags {
inline constexpr std::uint32_t xor_mask = 1U;
inline constexpr std::uint32_t end = 1U;
}  // namespace tags

namespace profile {
inline constexpr std::uint32_t version = 12U;
inline constexpr std::uint32_t talents = 1U;
inline constexpr std::uint32_t gallery = 2U;
inline constexpr std::uint32_t visited_maps = 6U;
inline constexpr std::uint32_t tag_xor = 1U;
inline constexpr std::uint32_t tag_end = 1U;
}  // namespace profile

namespace transport {
inline constexpr std::uint32_t world_snapshot = 1U;
inline constexpr std::uint32_t server_reliable = 5U;
inline constexpr std::uint32_t client_reliable = 1U;
inline constexpr std::uint32_t guest_hello = 48U;
inline constexpr std::uint32_t resume_hello = 49U;
inline constexpr std::uint32_t connection_token = 3U;
inline constexpr std::uint32_t disconnect = 0U;
inline constexpr std::uint32_t client_world_receipt = 2U;
inline constexpr std::uint32_t client_reliable_receipt = 4U;
}  // namespace transport

namespace codec {
inline constexpr std::uint32_t multiplier = 128380U;
inline constexpr std::uint32_t increment = 1365U;
inline constexpr std::uint32_t modulus = 2147483456U;
inline constexpr std::uint32_t client_tx_initial = 3075803586U;
inline constexpr std::uint32_t client_rx_initial = 2753352897U;
inline constexpr std::uint32_t client_permutation_seed = 2108451519U;
inline constexpr std::uint32_t server_permutation_seed = 2430902208U;
inline constexpr std::uint32_t client_rounds_modulus = 11U;
inline constexpr std::uint32_t server_rounds_modulus = 1U;
inline constexpr std::uint32_t body_key_bytes = 5U;
inline constexpr std::array<unsigned, 6> client_reserved{3, 48, 64, 65, 66, 67};
inline constexpr std::array<unsigned, 3> server_reserved{0, 4, 64};
inline constexpr std::array<unsigned, 6> client_reserved_permutation_order{3, 66, 64, 65, 67, 48};
inline constexpr std::array<unsigned, 3> server_reserved_permutation_order{0, 64, 4};
}  // namespace codec

}  // namespace florr::wire::protocol
