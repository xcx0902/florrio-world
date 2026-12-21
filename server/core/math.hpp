#pragma once

#include <cmath>
#include <optional>

namespace florr::core {

// Simulation-space vector. Coordinates are binary64 inside the server; the
// original client receives f32 (see numeric.hpp). Whether the official server
// uses f32 or f64 is not established, so the precision choice is local and
// recorded in docs/simulation-contract.md.
struct Vec2 {
  double x{};
  double y{};

  friend constexpr bool operator==(const Vec2&, const Vec2&) = default;
  [[nodiscard]] constexpr Vec2 operator+(Vec2 other) const {
    return {x + other.x, y + other.y};
  }
  [[nodiscard]] constexpr Vec2 operator-(Vec2 other) const {
    return {x - other.x, y - other.y};
  }
  [[nodiscard]] constexpr Vec2 operator*(double scale) const {
    return {x * scale, y * scale};
  }
  [[nodiscard]] constexpr Vec2 operator/(double scale) const {
    return {x / scale, y / scale};
  }
  constexpr Vec2& operator+=(Vec2 other) {
    x += other.x;
    y += other.y;
    return *this;
  }
  constexpr Vec2& operator-=(Vec2 other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  [[nodiscard]] double length() const { return std::hypot(x, y); }
  [[nodiscard]] double squared_length() const { return x * x + y * y; }
  [[nodiscard]] bool finite() const { return std::isfinite(x) && std::isfinite(y); }
  [[nodiscard]] double dot(Vec2 other) const { return x * other.x + y * other.y; }
};

[[nodiscard]] constexpr Vec2 rotate(Vec2 value, double cosine, double sine) {
  return {value.x * cosine - value.y * sine, value.x * sine + value.y * cosine};
}

[[nodiscard]] inline Vec2 rotate(Vec2 value, double radians) {
  return rotate(value, std::cos(radians), std::sin(radians));
}

// Unit vector, or the fallback when the input is zero, non-finite, or shorter
// than the caller's threshold. Callers pass an explicit threshold because the
// official "stop" threshold is not recovered yet.
[[nodiscard]] inline Vec2 normalized_or(Vec2 value, Vec2 fallback, double minimum_length) {
  const double length = value.length();
  if (!value.finite() || !(length > minimum_length)) {
    return fallback;
  }
  return {value.x / length, value.y / length};
}

// Project a point onto the closed disc of `arena_radius - body_radius` around
// the origin. This is the shape used by the local Garden fixture; Garden's real
// walkable area comes from the map collision overlay, not this helper.
[[nodiscard]] inline Vec2 clamp_to_disc(Vec2 point, double arena_radius, double body_radius) {
  if (!point.finite() || !(arena_radius > 0) || !(body_radius >= 0)) {
    return {};
  }
  const double limit = arena_radius > body_radius ? arena_radius - body_radius : 0;
  if (point.length() <= limit) {
    return point;
  }
  const auto direction = normalized_or(point, {1, 0}, 0);
  return direction * limit;
}

[[nodiscard]] inline bool overlaps(Vec2 left, double left_radius, Vec2 right, double right_radius) {
  if (!(left_radius >= 0) || !(right_radius >= 0)) {
    return false;
  }
  return (left - right).length() < left_radius + right_radius;
}

// Axis-aligned box in simulation space. Invalid boxes (non-finite bounds or a
// negative extent) are rejected by the spatial index instead of being silently
// clamped.
struct Aabb {
  double min_x{};
  double min_y{};
  double max_x{};
  double max_y{};

  [[nodiscard]] bool valid() const {
    return std::isfinite(min_x) && std::isfinite(min_y) && std::isfinite(max_x) &&
           std::isfinite(max_y) && min_x <= max_x && min_y <= max_y;
  }
  [[nodiscard]] bool intersects(const Aabb& other) const {
    return min_x <= other.max_x && max_x >= other.min_x && min_y <= other.max_y &&
           max_y >= other.min_y;
  }
  [[nodiscard]] bool contains(const Aabb& other) const {
    return min_x <= other.min_x && max_x >= other.max_x && min_y <= other.min_y &&
           max_y >= other.max_y;
  }
};

[[nodiscard]] inline Aabb aabb_around(Vec2 center, double radius) {
  return {center.x - radius, center.y - radius, center.x + radius, center.y + radius};
}

}  // namespace florr::core
