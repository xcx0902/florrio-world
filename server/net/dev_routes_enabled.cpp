#include "net/dev_routes.hpp"

#include "world/fixture_names.hpp"

#include <optional>
#include <charconv>
#include <stdexcept>
#include <utility>

namespace florr::net {
namespace {
std::optional<std::string_view> query_value(std::string_view target, std::string_view key) {
  const auto question = target.find('?');
  if (question == std::string_view::npos) {
    return std::nullopt;
  }
  auto query = target.substr(question + 1);
  while (!query.empty()) {
    const auto ampersand = query.find('&');
    const auto part = query.substr(0, ampersand);
    const auto equals = part.find('=');
    if (equals != std::string_view::npos && part.substr(0, equals) == key) {
      return part.substr(equals + 1);
    }
    if (ampersand == std::string_view::npos) {
      break;
    }
    query.remove_prefix(ampersand + 1);
  }
  return std::nullopt;
}

std::optional<ClockMode> clock_mode(std::string_view name) {
  if (name == "manual") return ClockMode::manual;
  if (name == "realtime") return ClockMode::realtime;
  if (name == "step") return ClockMode::step;
  return std::nullopt;
}
}  // namespace

DevReply handle_dev_request(const DevRequest& request, const DevAccess& access) {
  if (request.target == "/world/test/state" && request.method == "GET") {
    return {true, 200, access.diagnostic()};
  }
  if (request.target == "/world/test/saturate" && request.method == "POST" &&
      access.saturate_output) {
    return {true, 200, access.saturate_output()};
  }
  if (request.target == "/world/test/notice" && request.method == "POST") {
    // Development-only fixture: exercise the original notice consumer on a real
    // reliable frame. It does not mutate world, Ready or profile.
    std::size_t delivered = 0;
    access.each_game_session([&](DevSession& target) {
      try {
        target.deliver(target.session.notice("Local development notice"));
        ++delivered;
      } catch (const std::logic_error&) {
      }
      return true;
    });
    return {true, 200, "{\"delivered\":" + std::to_string(delivered) + "}"};
  }
  const auto path = request.target.substr(0, request.target.find('?'));
  if ((path == "/world/test/transfer" || path == "/world/test/fixture" ||
       path == "/world/test/kill" || path == "/world/test/respawn") &&
      request.method == "POST") {
    std::uint64_t group = 0, object = 0, target_group = 0;
    for (const auto& field :
         {std::pair{"group", &group}, {"object", &object}, {"target", &target_group}}) {
      if (const auto text = query_value(request.target, field.first)) {
        const auto parsed =
            std::from_chars(text->data(), text->data() + text->size(), *field.second);
        if (parsed.ec != std::errc{} || parsed.ptr != text->data() + text->size()) {
          return {true, 400, "{\"error\":\"Invalid fixture identity\"}"};
        }
      }
    }
    std::string response = "{\"error\":\"No matching game session\"}";
    app::Session* rescue_target = nullptr;
    if (target_group) {
      access.each_game_session([&](DevSession& candidate) {
        if (candidate.session.group() == target_group) {
          rescue_target = &candidate.session;
        }
        return true;
      });
    }
    access.each_game_session([&](DevSession& selected) {
      if (group && selected.session.group() != group) {
        return true;
      }
      auto* world = selected.session.active_world();
      if (!world) {
        return true;
      }
      if (path == "/world/test/transfer") {
        response = selected.session.request_transfer(
            std::string(query_value(request.target, "map").value_or("")),
            std::string(query_value(request.target, "warp").value_or("")),
            std::string(query_value(request.target, "operation").value_or("")));
      } else if (path == "/world/test/fixture") {
        const auto name = query_value(request.target, "name").value_or("");
        bool ok = true;
        if (name == "warp") {
          ok = selected.session.position_at_warp(static_cast<std::uint32_t>(object));
        } else if (name == "checkpoint") {
          ok = selected.session.position_at_checkpoint(static_cast<std::uint32_t>(object));
        } else if (name == "npc") {
          ok = selected.session.position_at_npc(static_cast<std::uint32_t>(object));
        } else if (name == "rescue") {
          ok = rescue_target && selected.session.prepare_rescue(*rescue_target);
        } else if (name == "rift-protect") {
          const auto* player = world->players().find_account(selected.session.account());
          auto* profile = player ? world->profile(player->body) : nullptr;
          ok = world->catalog()->rift_mode() && player &&
               player->phase == florr::sim::PlayerPhase::alive && profile;
          if (ok) profile->status.invulnerable_until = world->elapsed() + 600;
        } else if (name == "rift-pickup") {
          const auto* player = world->players().find_account(selected.session.account());
          const auto* body = player ? world->bodies().find(player->body) : nullptr;
          ok = world->catalog()->rift_mode() && player &&
               player->phase == florr::sim::PlayerPhase::alive && body;
          if (ok) world->spawn_drop(florr::world::Petal::basic, static_cast<florr::world::Rarity>(1),
                                    body->position, selected.session.account());
        } else if (name == "rift-reward-crown" || name == "rift-reward-basic") {
          const auto* player = world->players().find_account(selected.session.account());
          auto* body = player ? world->bodies().find(player->body) : nullptr;
          ok = world->catalog()->rift_mode() && world->map().map_id() == "br/victory" &&
               player && player->phase == florr::sim::PlayerPhase::alive && body;
          if (ok) body->position = name == "rift-reward-crown"
                                      ? florr::core::Vec2{2560, 3072}
                                      : florr::core::Vec2{1536, 3072};
        } else if (const auto fixture = florr::world::fixtures::parse(name)) {
          world->enqueue_fixture(*fixture);
        } else {
          ok = false;
        }
        response = ok ? "{\"queued\":true}" : "{\"error\":\"Fixture rejected\"}";
      } else {
        for (const auto& [account, player] : world->players().records()) {
          if (account != selected.session.account()) {
            continue;
          }
          if (player.phase == florr::sim::PlayerPhase::alive && path == "/world/test/kill") {
            world->enqueue_kill(player.life);
            response = "{\"life\":" + std::to_string(player.life.value()) + "}";
            break;
          }
          if (player.phase == florr::sim::PlayerPhase::dead && path == "/world/test/respawn") {
            world->enqueue_respawn(player.controller, player.life);
            response = "{\"life\":" + std::to_string(player.life.value()) + "}";
            break;
          }
        }
      }
      return false;
    });
    if (query_value(request.target, "delivery").value_or("") == "disconnect") {
      access.close_game_sockets("Development transfer disconnect");
    }
    return {true, 200, response};
  }
  if (request.target.starts_with("/world/test/clock?") && request.method == "POST" &&
      access.clock_control) {
    const auto mode = clock_mode(query_value(request.target, "mode").value_or(""));
    std::size_t count = 1;
    if (const auto text = query_value(request.target, "steps")) {
      const auto parsed = std::from_chars(text->data(), text->data() + text->size(), count);
      if (parsed.ec != std::errc{} || parsed.ptr != text->data() + text->size() || count == 0 ||
          count > 200) {
        return {true, 400, "{\"error\":\"Invalid step count\"}"};
      }
    }
    if (!mode) {
      return {true, 400, "{\"error\":\"Unknown clock mode\"}"};
    }
    return {true, 200, access.clock_control(*mode, count)};
  }
  if (request.target == "/world/test/kill" && request.method == "POST" &&
      access.kill_world_player) {
    return {true, 200, access.kill_world_player()};
  }
  if (request.target == "/world/test/respawn" && request.method == "POST" &&
      access.respawn_world_player) {
    return {true, 200, access.respawn_world_player()};
  }
  if (request.target == "/world/test/disconnect" && request.method == "POST") {
    // Exercise physical recovery through the real transport. Logical session
    // and world state stay in the host registry.
    const auto closed = access.close_game_sockets("Development physical disconnect");
    return {true, 200, "{\"closed\":" + std::to_string(closed) + "}"};
  }
  if (request.target == "/world/test/expire-sessions" && request.method == "POST" &&
      access.expire_disconnected_sessions) {
    return {true, 200, access.expire_disconnected_sessions()};
  }
  return {};
}

}  // namespace florr::net
