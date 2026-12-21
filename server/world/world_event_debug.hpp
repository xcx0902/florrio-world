#pragma once

#include "world/world_events.hpp"

namespace florr::world {

// The flat trace format is a diagnostics interface, not a simulation payload.
struct WorldEventDescription {
  std::string cause;
  double value{};
  event::Source source{};
};

[[nodiscard]] std::string_view world_event_name(const WorldEvent& event);
[[nodiscard]] WorldEventDescription describe_world_event(const WorldEvent& event);

}  // namespace florr::world
