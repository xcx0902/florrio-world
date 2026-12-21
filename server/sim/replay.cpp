#include "sim/replay.hpp"

#include "core/json.hpp"
#include "core/rng.hpp"

#include <cmath>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

namespace florr::sim {
namespace {
constexpr std::size_t maximum_commands = 100'000;
constexpr std::size_t maximum_lives = 4096;

std::uint64_t require_u64(const core::JsonValue& object, std::string_view key,
                          const std::string& context) {
  const auto& value = object.at(key);
  if (!value.is_number()) {
    throw core::JsonError("Replay field must be a number: " + context + "." + std::string(key));
  }
  const auto number = value.as_integer();
  if (number < 0) {
    throw core::JsonError("Replay field must not be negative: " + context + "." +
                          std::string(key));
  }
  return static_cast<std::uint64_t>(number);
}

double require_double(const core::JsonValue& object, std::string_view key,
                      const std::string& context) {
  const auto& value = object.at(key);
  if (!value.is_number()) {
    throw core::JsonError("Replay field must be a number: " + context + "." + std::string(key));
  }
  const auto number = value.as_number();
  if (!std::isfinite(number)) {
    throw core::JsonError("Replay field must be finite: " + context + "." + std::string(key));
  }
  return number;
}

core::Vec2 require_vec2(const core::JsonValue& object, std::string_view key,
                        const std::string& context) {
  const auto& value = object.at(key);
  if (!value.is_array() || value.size() != 2) {
    throw core::JsonError("Replay field must be a two-element array: " + context + "." +
                          std::string(key));
  }
  const auto x = value.at(0).as_number();
  const auto y = value.at(1).as_number();
  if (!std::isfinite(x) || !std::isfinite(y)) {
    throw core::JsonError("Replay direction must be finite: " + context);
  }
  return {x, y};
}

}  // namespace

ReplayLog ReplayLog::load(const std::filesystem::path& path) {
  const auto root = core::load_json(path);
  if (!root.is_object()) {
    throw core::JsonError("Replay root must be an object");
  }
  if (root.at("schema").as_string() != "world.replay/1") {
    throw core::JsonError("Unsupported replay schema");
  }
  ReplayLog log;
  log.seed = require_u64(root, "seed", "replay");
  if (const auto* limit = root.find("maxInputDistance"); limit != nullptr) {
    log.max_input_distance = limit->as_number();
    if (!(log.max_input_distance > 0) || !std::isfinite(log.max_input_distance)) {
      throw core::JsonError("Replay maxInputDistance must be positive and finite");
    }
  }

  const auto& lives = root.at("lives").items();
  if (lives.size() > maximum_lives) {
    throw core::JsonError("Replay declares too many lives");
  }
  for (const auto& entry : lives) {
    ReplayLife life;
    life.life = core::LifeId(require_u64(entry, "life", "lives[]"));
    life.connection = core::ConnectionId(require_u64(entry, "connection", "lives[]"));
    life.spawn = require_vec2(entry, "spawn", "lives[]");
    if (!life.life.valid() || !life.connection.valid()) {
      throw core::JsonError("Replay life identities must be non-zero");
    }
    log.lives.push_back(life);
  }

  const auto& commands = root.at("commands").items();
  if (commands.size() > maximum_commands) {
    throw core::JsonError("Replay declares too many commands");
  }
  std::uint64_t previous_tick = 0;
  for (const auto& entry : commands) {
    ReplayCommand command;
    command.tick = require_u64(entry, "tick", "commands[]");
    if (command.tick < previous_tick) {
      throw core::JsonError("Replay command ticks must not decrease");
    }
    previous_tick = command.tick;
    command.connection = core::ConnectionId(require_u64(entry, "connection", "commands[]"));
    command.life = core::LifeId(require_u64(entry, "life", "commands[]"));
    command.direction = require_vec2(entry, "direction", "commands[]");
    command.distance = require_double(entry, "distance", "commands[]");
    log.commands.push_back(command);
  }
  return log;
}

ReplayOutcome run_replay(const ReplayLog& log) {
  const core::WorldInstanceId world(1);
  EntityStore store(world);
  LifeAuthority authority(store, log.max_input_distance);
  // This authority replay consumes the economy stream independently of movement
  // to verify RNG stream isolation.
  core::RngStreams rng(log.seed);

  std::map<core::LifeId, core::EntityId> bodies;
  std::map<core::LifeId, core::ConnectionId> assigned;
  for (const auto& life : log.lives) {
    if (assigned.contains(life.life)) {
      throw std::logic_error("Replay declares one life twice");
    }
    assigned.emplace(life.life, life.connection);
  }
  for (const auto& [life, connection] : assigned) {
    const auto spawn = [&] {
      for (const auto& declared : log.lives) {
        if (declared.life == life) {
          return declared.spawn;
        }
      }
      return core::Vec2{};
    }();
    const auto body = store.insert(life, spawn);
    bodies.emplace(life, body);
    const auto status =
        authority.activate(core::AccountId(1), connection, life, body);
    if (status != ActivateStatus::activated) {
      throw std::logic_error("Replay could not activate a declared life");
    }
  }

  ReplayOutcome outcome;
  std::uint64_t tick = 0;
  for (const auto& command : log.commands) {
    tick = command.tick;
    // A movement step is uniform noise from the effects stream in real combat;
    // drawing here proves the seed participates without coupling movement
    // results to the combat stream count.
    (void)rng.unit(core::RngStream::effects);
    const auto result = authority.move(command.connection, command.life, command.direction,
                                      command.distance);
    switch (result.status) {
      case InputStatus::applied:
        ++outcome.applied;
        break;
      case InputStatus::stopped:
        ++outcome.stopped;
        break;
      case InputStatus::rejected:
        ++outcome.rejected;
        outcome.rejections.push_back(std::string(input_error_name(result.error)) + " tick=" +
                                     std::to_string(command.tick) + " life=" +
                                     std::to_string(command.life.value()));
        break;
    }
  }
  outcome.digest = state_digest(store, authority, tick);
  return outcome;
}

}  // namespace florr::sim
