#pragma once

#include "app/session.hpp"

#include <cstddef>
#include <functional>
#include <string>
#include <string_view>

namespace florr::net {

struct DevRequest {
  std::string_view method;
  std::string_view target;
};

struct DevReply {
  bool handled{};
  unsigned status{404};
  std::string body;
};

struct DevSession {
  app::Session& session;
  std::function<void(app::Result)> deliver;
};

enum class ClockMode {
  manual,
  realtime,
  step,
};

// Host services the development routes are allowed to touch. The production
// build links dev_routes_disabled.cpp, which never mentions a route string.
struct DevAccess {
  // Visits game sessions that can publish. Returning false stops the walk.
  std::function<void(const std::function<bool(DevSession&)>&)> each_game_session;
  std::function<std::size_t(std::string_view reason)> close_game_sockets;
  std::function<std::string()> diagnostic;
  std::function<std::string(ClockMode, std::size_t)> clock_control;
  std::function<std::string()> saturate_output;
  std::function<std::string()> kill_world_player;
  std::function<std::string()> respawn_world_player;
  std::function<std::string()> expire_disconnected_sessions;
};

[[nodiscard]] DevReply handle_dev_request(const DevRequest& request, const DevAccess& access);

}  // namespace florr::net
