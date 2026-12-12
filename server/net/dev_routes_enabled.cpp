#include "net/dev_routes.hpp"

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

std::optional<app::ProjectionStep> projection_step(std::string_view name) {
  if (name == "delta") {
    return app::ProjectionStep::delta;
  }
  if (name == "delete") {
    return app::ProjectionStep::deleted;
  }
  if (name == "reuse") {
    return app::ProjectionStep::reused;
  }
  if (name == "old-delete") {
    return app::ProjectionStep::old_deleted;
  }
  if (name == "stale") {
    return app::ProjectionStep::stale;
  }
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
        target.deliver(target.session.notice("W1 local notice fixture"));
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
        const auto name = query_value(request.target, "name").value_or("default");
        bool ok = true;
        if (name == "warp") {
          ok = selected.session.position_at_warp(static_cast<std::uint32_t>(object));
        } else if (name == "checkpoint") {
          ok = selected.session.position_at_checkpoint(static_cast<std::uint32_t>(object));
        } else if (name == "rescue") {
          ok = rescue_target && selected.session.prepare_rescue(*rescue_target);
        } else if (name == "default" || name == "empty" || name == "target" || name == "orbit" ||
                   name == "death" || name == "drop" || name == "wall" || name == "flower-mobs" ||
                   name == "recorded-native" || name == "recorded-dandelion" ||
                   name == "recorded-ocean-jungle" || name == "termite-mound" ||
                   name == "recorded-dandelion-death" || name == "recorded-poison-contact" ||
                   name == "recorded-worm" || name == "disabled-petals" ||
                   name == "recorded-sewers-battery") {
          world->enqueue_fixture(std::string(name));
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
    const auto mode = query_value(request.target, "mode").value_or("");
    std::size_t count = 1;
    if (const auto text = query_value(request.target, "steps")) {
      const auto parsed = std::from_chars(text->data(), text->data() + text->size(), count);
      if (parsed.ec != std::errc{} || parsed.ptr != text->data() + text->size() || count == 0 ||
          count > 200) {
        return {true, 400, "{\"error\":\"Invalid step count\"}"};
      }
    }
    if (mode != "manual" && mode != "realtime" && mode != "step") {
      return {true, 400, "{\"error\":\"Unknown clock mode\"}"};
    }
    return {true, 200, access.clock_control(mode, count)};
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
  if (request.target.starts_with("/world/test/projection?")) {
    if (request.method != "POST") {
      return {};
    }
    const auto step_name = query_value(request.target, "step");
    const auto step = step_name ? projection_step(*step_name) : std::nullopt;
    if (!step) {
      return {true, 400, "{\"error\":\"Unknown projection step\"}"};
    }
    const bool lose_delivery = query_value(request.target, "delivery").value_or("") == "disconnect";
    // Forget the consumer's confirmation and replay backlog after committing,
    // so the next resume exercises the full-rebuild recovery path.
    const bool rebuild_recovery = query_value(request.target, "recovery").value_or("") == "rebuild";
    std::size_t published = 0;
    access.each_game_session([&](DevSession& target) {
      if (!target.session.publishes()) {
        return true;
      }
      try {
        auto projection = target.session.project(*step);
        if (rebuild_recovery) {
          target.session.forget_confirmation();
        }
        if (!lose_delivery) {
          target.deliver(std::move(projection));
        }
        ++published;
      } catch (const std::logic_error&) {
      }
      return false;  // The historical fixture controls the first publisher only.
    });
    if (published == 0) {
      return {true, 409, "{\"error\":\"Projection step conflicts with current world\"}"};
    }
    if (lose_delivery) {
      access.close_game_sockets("Development unconfirmed projection disconnect");
    }
    const auto phase = static_cast<unsigned>(*step);
    return {true, 200, "{\"phase\":" + std::to_string(phase) + "}"};
  }
  return {};
}

}  // namespace florr::net
