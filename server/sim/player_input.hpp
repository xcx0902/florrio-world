#pragma once

#include "core/math.hpp"

#include <cmath>
#include <cstdint>
#include <optional>

namespace florr::sim {

// Original f1976's recovered field layout (one reliable record):
//   u32 varuint buttons, f32 angle, f32 distance, u8 rotation control, f32 zoom.
// Ordinary button flags occupy one byte, yielding a 14-byte payload. The wire
// parser preserves wider values; the session rejects unsupported bits above u8
// instead of narrowing them into simulation inputs.
// Original f1976 maps bit 0 to attack (Space/primary mouse), bit 1 to defend
// (Shift/secondary mouse), and bit 2 to an unfinished tutorial. Completed
// accounts legitimately send 0/2; bit 2 is never a simulation readiness gate.
inline constexpr std::uint8_t input_attack_bit = 0x01;
inline constexpr std::uint8_t input_defend_bit = 0x02;
inline constexpr std::uint8_t input_baseline_bit = 0x04;  // Historical name for the tutorial bit.

struct PlayerInput {
  std::uint32_t sequence{};
  std::uint8_t buttons{};
  double angle{};     // radians, atan2(y, x) in simulation space
  double distance{};  // client distance scalar; 100 is the local full-speed scale
  // f1976 truncates clamp(rotation setting, 0, 1) * 255. The native setting
  // defaults to 1; /rot-speed 0 retains 30% of the flower's rotation speed.
  std::uint8_t field3{255};
  double zoom{1};

  [[nodiscard]] bool attack() const { return (buttons & input_attack_bit) != 0; }
  [[nodiscard]] bool defend() const { return (buttons & input_defend_bit) != 0; }
  [[nodiscard]] bool baseline() const { return (buttons & input_baseline_bit) != 0; }
  [[nodiscard]] double orbit_speed_multiplier() const {
    return 0.3 + 0.7 * static_cast<double>(field3) / 255.0;
  }
  [[nodiscard]] bool finite() const {
    return std::isfinite(angle) && std::isfinite(distance) && std::isfinite(zoom);
  }
  [[nodiscard]] bool moving(double minimum_distance) const {
    return finite() && distance > minimum_distance;
  }
  // Native input carries a relative polar vector: angle is the direction from the
  // player to the cursor and distance is its length in simulation units. The
  // original client scales its predicted speed by distance/100. This is a
  // relative vector, not an absolute world position and not a speed scalar.
  [[nodiscard]] std::optional<core::Vec2> direction() const {
    if (!finite()) {
      return std::nullopt;
    }
    return core::Vec2{std::cos(angle), std::sin(angle)};
  }
};

enum class InputApplyStatus : std::uint8_t { applied, stopped, rejected };

enum class InputApplyError : std::uint8_t {
  none,
  invalid_input,
  unauthorized_connection,
  stale_life,
  superseded,
  dead,
  wrong_world,
  invalid_distance,
};

[[nodiscard]] inline const char* input_apply_error_name(InputApplyError error) {
  switch (error) {
    case InputApplyError::none:
      return "none";
    case InputApplyError::invalid_input:
      return "invalid-input";
    case InputApplyError::unauthorized_connection:
      return "unauthorized-connection";
    case InputApplyError::stale_life:
      return "stale-life";
    case InputApplyError::superseded:
      return "superseded";
    case InputApplyError::dead:
      return "dead";
    case InputApplyError::wrong_world:
      return "wrong-world";
    case InputApplyError::invalid_distance:
      return "invalid-distance";
  }
  return "unknown";
}

}  // namespace florr::sim
