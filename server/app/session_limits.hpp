#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>

namespace florr::app::limits {

inline constexpr std::size_t maximum_sessions = 1024;
inline constexpr auto session_expiry = std::chrono::minutes(5);
inline constexpr std::size_t maximum_reliable_commands = 1024;
inline constexpr std::size_t maximum_reliable_bytes = 256 * 1024;
inline constexpr std::size_t maximum_profile_deliveries = 32;
inline constexpr std::size_t maximum_projection_pending_records = 32;
inline constexpr std::size_t maximum_projection_retained_records = 8192;
inline constexpr std::size_t maximum_projection_retained_bytes = 256 * 1024;
inline constexpr std::size_t maximum_unsupported_requests = 32;
inline constexpr std::size_t maximum_physical_connections = 5;
inline constexpr std::size_t maximum_inbound_frame_bytes = 64 * 1024;
inline constexpr std::size_t maximum_simulation_threads = 64;
inline constexpr std::size_t entities_per_worker_helper = 512;
inline constexpr std::uint32_t rift_duration_seconds = 3600;

inline constexpr std::uint32_t first_player_entity_handle = 32769;
inline constexpr std::uint32_t first_dynamic_entity_handle = 32772;
inline constexpr std::uint32_t maximum_entity_handle = 65535;
inline constexpr std::uint32_t player_handle_generation_stride = 32768;
inline constexpr std::uint32_t domino_tile_count = 28;
inline constexpr double default_transfer_source_radius = 25;

inline constexpr std::size_t maximum_websocket_frame_bytes = 1024 * 1024;
inline constexpr std::size_t maximum_outgoing_queue_bytes = 4 * 1024 * 1024;
inline constexpr std::size_t maximum_outgoing_frames = 128;
inline constexpr std::size_t maximum_deferred_frames = 8;
inline constexpr std::size_t maximum_deferred_bytes = 64 * 1024;
inline constexpr std::size_t maximum_social_outbox_frames = 128;
inline constexpr std::size_t maximum_social_outbox_bytes = 64 * 1024;
inline constexpr std::size_t maximum_social_batch_commands = 32;
inline constexpr std::size_t maximum_social_batch_bytes = 16 * 1024;

inline constexpr std::size_t transfer_key_bytes = 128;
inline constexpr std::size_t transfer_destination_bytes = 64;
inline constexpr std::size_t transfer_point_bytes = 128;

}  // namespace florr::app::limits
