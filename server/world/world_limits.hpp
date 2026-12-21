#pragma once

#include <cstddef>
#include <cstdint>

namespace florr::world::limits {

// Deterministic simulation geometry and resource ceilings.
inline constexpr double player_radius = 25;
inline constexpr double mob_radius = 30;
inline constexpr double default_missile_speed = 320;
inline constexpr double default_missile_lifetime = 3.0;
inline constexpr double tau = 6.28318530717958647692;
inline constexpr double velocity_epsilon = 2.220446049250313e-16;
inline constexpr double spring_damping_per_ms = 0.992;
inline constexpr double spring_integral_ms = 125;
inline constexpr double spring_drag_scale = 124.99999999999989;
inline constexpr double orbit_acceleration = 0.007;
inline constexpr std::size_t maximum_event_log = 2048;
inline constexpr std::size_t maximum_reward_batch = 128;
inline constexpr std::size_t maximum_drops = 102400;
inline constexpr std::size_t maximum_entities = 819200;
inline constexpr std::size_t maximum_ecology_mobs = 409600;
inline constexpr std::size_t maximum_queue_entries = 1024;
inline constexpr std::size_t active_loadout_slots = 10;
inline constexpr unsigned maximum_petal_copies = 32;
inline constexpr double mob_drop_lifetime = 90;
inline constexpr double death_pickup_radius = 1000;
inline constexpr double drop_merge_radius = 150;
inline constexpr double drop_retry_seconds = 0.5;
inline constexpr double drop_action_cooldown_seconds = 0.3;

// Pyramid lifecycle and lighting.
inline constexpr double pyramid_shift_interval = 7200;
inline constexpr double pyramid_shift_warning = 10;
inline constexpr double pyramid_map_spawn_interval = 300;
inline constexpr std::size_t pyramid_map_limit = 5;
inline constexpr double pyramid_flower_light = 200;
inline constexpr double pyramid_summon_light = 150;
inline constexpr double pyramid_drop_light = 25;
inline constexpr double pyramid_light_fringe = 25;

// Spawn and navigation guards.
inline constexpr unsigned spawn_random_attempts = 2048;
inline constexpr unsigned transfer_random_attempts = 128;
inline constexpr unsigned termite_grid_stride_divisor = 8;
inline constexpr unsigned pyramid_spawn_attempts = 32;
inline constexpr double spawn_retry_seconds = 4;
inline constexpr std::size_t interest_grid_width = 48;
inline constexpr std::uint32_t default_area_per_mob = 1'000'000;
inline constexpr std::uint32_t garden_area_per_mob = 1'100'000;
inline constexpr std::uint32_t jungle_area_per_mob = 1'050'000;
inline constexpr std::uint32_t pyramid_area_per_mob = 700'000;

}  // namespace florr::world::limits
