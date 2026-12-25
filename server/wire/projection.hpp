#pragma once

#include "core/math.hpp"
#include "entity_record.hpp"
#include "protocol.hpp"
#include "protocol_limits.hpp"
#include "writer.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace florr::wire {

// The selected build's original world reader consumes this authoritative projection;
// none of these helpers writes browser memory or invokes a client UI handler.
struct BasicEntity {
  std::uint32_t handle{};
  float x{}, y{}, radius{25};
  std::uint16_t angle{};  // one revolution is 65535, not an IEEE double.
  std::string name;
  std::uint32_t flags{};
};

inline void check_projection_entity(const BasicEntity& entity) {
  if (!entity.handle || !std::isfinite(entity.x) || !std::isfinite(entity.y) ||
      !std::isfinite(entity.radius) || entity.radius <= 0 ||
      entity.name.size() > limits::maximum_entity_name_bytes) {
    throw std::runtime_error("Invalid basic entity projection");
  }
}

// Full radius creation initializes the previous radius to its target. Creating it
// through the sparse radius field instead interpolates from zero and can give
// the native renderer a negative inner arc radius on the first rendered frame.
// Build metadata controls component and member order in full_geometry_entity;
// BasicEntity always uses normal (x, y) coordinates.
// Add other presentation components through sparse fields. Other components' full
// schemas remain unsupported until the original reader verifies their bytes.
inline std::vector<std::uint8_t> full_transform_entity(const BasicEntity& entity,
                                                       std::uint32_t parent_handle = 0,
                                                       bool arriving = false) {
  check_projection_entity(entity);
  return full_geometry_entity(entity.handle,
      {0, entity.radius, parent_handle, entity.y, entity.angle, entity.x}, arriving);
}

// The region component is required by the original world renderer.
// Sparse map_resource reads resource kind (u16 carried as varuint), then
// seed (u32 varuint). The current-build name table maps Garden to kind 1.
// The original resource loader lazily loads its embedded map and tiles from this pair.
inline std::vector<std::uint8_t> map_region_delta(std::uint32_t handle, std::uint16_t kind,
                                                  std::uint32_t seed = 1) {
  if (!handle) throw std::runtime_error("Invalid region projection");
  return SparseEntity(handle)
      .field(protocol::entity_field::map_resource, [kind, seed](Writer& writer) {
        writer.varuint(kind).varuint(seed);
      }).finish();
}

inline std::vector<std::uint8_t> rift_mode_delta(std::uint32_t handle, bool enabled) {
  // The original world component's sparse field71 selects its Rift UI and stats.
  return SparseEntity(handle).u8(71, enabled ? 1 : 0).finish();
}

// The world reader's clock fields install the native world singleton. Monotonic milliseconds
// drive Target Dummy DPS, and Unix seconds drive map eligibility deadlines.
// The original home button also requires this component.
// Direct field46/48 consumers: reference/8dc46ade/evidence/runtime/clock-audit.json.
inline std::vector<std::uint8_t> world_time_delta(std::uint32_t handle,
                                                 double monotonic_milliseconds,
                                                 double unix_seconds) {
  if (!handle || !std::isfinite(monotonic_milliseconds) || monotonic_milliseconds < 0 ||
      !std::isfinite(unix_seconds) || unix_seconds < 0) {
    throw std::runtime_error("Invalid world time projection");
  }
  return SparseEntity(handle)
      .f64(protocol::entity_field::unix_seconds, unix_seconds)
      .f64(protocol::entity_field::monotonic_milliseconds, monotonic_milliseconds).finish();
}

// Original resource names, retained in projection-fields.json.
inline std::uint16_t map_resource_kind(std::string_view name) {
  if (name == "br/main") return 22;
  if (name == "br/ant_hell") return 23;
  if (name == "br/factory") return 24;
  if (name == "br/hel") return 25;
  if (name == "br/ocean") return 26;
  if (name == "br/sewers") return 27;
  if (name == "br/pyramid") return 28;
  if (name == "br/victory") return 29;
  if (name == "training_grounds") {
    return 0;
  }
  if (name == "garden") {
    return 1;
  }
  if (name == "desert") {
    return 2;
  }
  if (name == "ocean") {
    return 3;
  }
  if (name == "jungle") {
    return 4;
  }
  if (name == "ant_hell") {
    return 7;
  }
  if (name.size() == 9 && name.starts_with("ant_hole") &&
      name.back() >= '1' && name.back() <= '5') {
    return static_cast<std::uint16_t>(8 + name.back() - '1');
  }
  if (name == "sewers") {
    return 17;
  }
  if (name == "hel") {
    return 16;
  }
  if (name == "factory") {
    return 19;
  }
  if (name == "pyramid") {
    return 20;
  }
  if (name == "crystal_room") {
    return 21;
  }
  throw std::invalid_argument("Map resource is not enabled in this release");
}

inline std::vector<std::uint8_t> basic_appearance_delta(const BasicEntity& entity,
                                                        std::uint8_t render_layer = 0) {
  check_projection_entity(entity);
  // The original flower renderer requires normalized health and shield bytes.
  // The selected build maps the HUD display string and its metadata separately.
  return SparseEntity(entity.handle)
      .u8(protocol::entity_field::render_layer, render_layer)
      .u8(protocol::entity_field::render_flags, 0)
      .u8(protocol::entity_field::health, 255)
      .u8(protocol::entity_field::shield, 0)
      .varuint(protocol::entity_field::flower_flags, entity.flags)
      .cstring(protocol::entity_field::name, entity.name)
      .cstring(protocol::entity_field::name_metadata, "").finish();
}

// The original player component defaults to level 1 until field 4 is projected.
inline std::vector<std::uint8_t> player_level_delta(std::uint32_t handle, std::uint32_t level) {
  if (!handle || !level || level > 200) {
    throw std::runtime_error("Invalid player level projection");
  }
  return SparseEntity(handle).varuint(protocol::entity_field::player_level, level).finish();
}

inline std::vector<std::uint8_t> player_rarity_delta(std::uint32_t handle, std::uint32_t rarity) {
  if (!handle || rarity > limits::maximum_rarity) {
    throw std::runtime_error("Invalid player rarity projection");
  }
  return SparseEntity(handle).varuint(protocol::entity_field::player_rarity, rarity).finish();
}

// Native player offset48 drives both the rotation dial and its numeric readout.
inline std::vector<std::uint8_t> player_orbit_speed_delta(std::uint32_t handle, float speed) {
  if (!handle || !std::isfinite(speed)) {
    throw std::runtime_error("Invalid player orbit speed projection");
  }
  return SparseEntity(handle).f32(protocol::entity_field::orbit_speed, speed).finish();
}

// 52618cae f1568 field55 writes effects+20; f2464 multiplies the tooltip's
// primary reload by it after applying Reload talents. Exclude those talents here.
inline std::vector<std::uint8_t> player_reload_multiplier_delta(std::uint32_t handle,
                                                                float multiplier) {
  if (!handle || !std::isfinite(multiplier) || multiplier < 0) {
    throw std::runtime_error("Invalid player reload multiplier projection");
  }
  return SparseEntity(handle)
      .f32(protocol::entity_field::petal_reload_multiplier, multiplier)
      .finish();
}

// The flower_flags/gaze fields update the original flower state. Its renderer
// uses action flags (attack=1, defend=2), and converts gaze to radians using
// 2*pi/255, independently of body rotation. Effect tints use effect_flags.
inline std::vector<std::uint8_t> player_face_delta(std::uint32_t handle, bool attack, bool defend,
                                                   core::Vec2 facing,
                                                   std::uint32_t appearance_flags = 0) {
  if (!handle || !facing.finite()) {
    throw std::runtime_error("Invalid player face projection");
  }
  constexpr double tau = 6.28318530717958647692;
  const double turns = std::atan2(facing.y, facing.x) / tau;
  const auto gaze = static_cast<std::uint8_t>(std::round((turns - std::floor(turns)) * 255));
  return SparseEntity(handle)
      .varuint(protocol::entity_field::flower_flags,
               (appearance_flags & ~3u) | (attack ? 1u : 0u) | (defend ? 2u : 0u))
      .u8(protocol::entity_field::gaze, gaze).finish();
}

// The view component populates the world's view collection, one of the original
// client's loading requirements. view_follow resolves a full entity handle.
// Profile state and the other loading gates are satisfied by their own messages.
inline std::vector<std::uint8_t> view_delta(std::uint32_t handle, std::uint32_t follow_handle,
                                            std::uint8_t flags = 0, float zoom = 1) {
  if (!handle || !std::isfinite(zoom) || zoom <= 0) {
    throw std::runtime_error("Invalid view projection");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::view_flags, flags)
      .u32(protocol::entity_field::view_follow, follow_handle)
      .f32(protocol::entity_field::view_zoom, zoom).finish();
}

// The renderer reads the independent interpolated camera center from view state.
// The followed handle alone does not move this camera; leaving these fields at
// zero keeps the player offscreen. Original f1568 resets camera_x/camera_y's
// 120 ms lerp timer unconditionally on every received field (unlike transform
// position_x/position_y, which deduplicates equal floats), so per-tick deltas
// must omit unchanged axes to stay in phase with the flower transform.
inline std::vector<std::uint8_t> camera_delta(std::uint32_t handle,
                                              std::optional<float> x,
                                              std::optional<float> y) {
  if (!handle || (!x && !y) || (x && !std::isfinite(*x)) || (y && !std::isfinite(*y))) {
    throw std::runtime_error("Invalid camera projection");
  }
  SparseEntity sparse(handle);
  if (x) sparse.f32(protocol::entity_field::camera_x, *x);
  if (y) sparse.f32(protocol::entity_field::camera_y, *y);
  return sparse.finish();
}

inline std::vector<std::uint8_t> camera_delta(std::uint32_t handle, float x, float y) {
  return camera_delta(handle, std::optional<float>{x}, std::optional<float>{y});
}

// Sparse fields auto-install their owning component. An empty component stream
// preserves existing components; omitted fields preserve their previous value.
// Sparse position fields use normal (x, y) coordinates; see full_transform_entity
// for the recovered full-record order and its browser evidence.
inline std::vector<std::uint8_t> position_delta(const BasicEntity& entity) {
  check_projection_entity(entity);
  // This fixed, already sorted field set is the most frequent world delta.
  using namespace protocol::entity_field;
  static_assert(position_x < position_y && position_y < angle);
  Writer writer;
  writer.reserve(24);
  writer.u32(entity.handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(position_x ^ protocol::tags::xor_mask).f32(entity.x)
      .varuint((position_y - position_x) ^ protocol::tags::xor_mask).f32(entity.y)
      .varuint((angle - position_y) ^ protocol::tags::xor_mask).u16(entity.angle)
      .varuint(protocol::tags::end);
  return writer.take();
}

// Original command83 calls f2547: consume the pending position/angle and set
// interpolation starts to their targets. Embed after position records in one snapshot.
inline std::vector<std::uint8_t> snap_transform_command(std::uint32_t handle) {
  if (!handle) throw std::runtime_error("Invalid transform snap projection");
  return Writer{}.varuint(protocol::server_command::snap_transform).u32(handle).bytes;
}

inline std::vector<std::uint8_t> radius_delta(std::uint32_t handle, float radius) {
  if (!handle || !std::isfinite(radius) || radius <= 0) {
    throw std::runtime_error("Invalid radius projection");
  }
  return SparseEntity(handle).f32(protocol::entity_field::radius, radius).finish();
}

// The packet handler strips world_snapshot/epoch before queueing to the world reader,
// which reads tick, input ACK and the byte length of the whole deletion/entity block.
// The command consumer skips that
// block for an already-read tick before parsing embedded commands. Counting
// only deletions makes an old snapshot's entity bytes look like commands.
inline std::vector<std::uint8_t>
snapshot_frame(std::uint32_t epoch, std::uint32_t tick, std::uint32_t input_ack,
               std::span<const std::uint32_t> deleted,
               std::span<const std::vector<std::uint8_t>> entities,
               std::span<const std::vector<std::uint8_t>> commands = {}) {
  if (deleted.size() > 32767 || entities.size() > 32767) {
    throw std::runtime_error("Oversized local world projection");
  }
  Writer deletion;
  deletion.reserve(5 + protocol::transport::snapshot_deletion_prefix_bytes + deleted.size() * 4);
  deletion.varuint(static_cast<std::uint32_t>(deleted.size()));
  for (std::uint32_t byte = 0; byte < protocol::transport::snapshot_deletion_prefix_bytes; ++byte) {
    deletion.u8(0);
  }
  for (const auto handle : deleted) {
    if (!handle) {
      throw std::runtime_error("Cannot delete the entity terminator");
    }
    deletion.u32(handle);
  }
  std::uint64_t projection_bytes = deletion.bytes.size() +
      protocol::transport::snapshot_entity_prefix_bytes + sizeof(std::uint32_t);
  for (const auto& record : entities) {
    if (record.size() < 6) {
      throw std::runtime_error("Invalid projected entity record");
    }
    projection_bytes += record.size();
    if (projection_bytes > std::numeric_limits<std::uint32_t>::max()) {
      throw std::runtime_error("Oversized local world projection");
    }
  }
  Writer writer;
  writer.reserve(32 + projection_bytes + protocol::transport::snapshot_trailer_bytes);
  writer.u8(protocol::transport::world_snapshot)
      .varuint(epoch)
      .varuint(tick)
      .varuint(input_ack)
      .varuint(static_cast<std::uint32_t>(projection_bytes))
      .append(deletion.bytes);
  // The original world reader has separate reserved prefixes before and after
  // deleted handles. Their sizes are version facts, independent of the trailer.
  for (std::uint32_t byte = 0; byte < protocol::transport::snapshot_entity_prefix_bytes; ++byte) {
    writer.u8(0);
  }
  for (const auto& record : entities) {
    writer.append(record);
  }
  // The command consumer reads embedded commands after the entity terminator. A tag
  // of tick+1 applies an effect only when that projection is newer than the
  // consumer's previous maximum tick (recording seq18300: 41671345 -> tick41671344).
  // The versioned trailer is outside projection_bytes, including on old-tick skips.
  writer.u32(0);
  for (std::uint32_t byte = 0; byte < protocol::transport::snapshot_trailer_bytes; ++byte) {
    writer.u8(0);
  }
  for (const auto& command : commands) {
    if (command.empty() || tick == std::numeric_limits<std::uint32_t>::max()) {
      throw std::runtime_error("Invalid embedded projection command");
    }
    writer.varuint(tick + 1).append(command);
  }
  // Command terminator, two skipped bytes, then the trailing varuint. The consumer's
  // XOR restoration ends at this cursor; all of these bytes must be present.
  writer.varuint(0).u8(0).u8(0).varuint(0);
  return writer.bytes;
}

}  // namespace florr::wire
