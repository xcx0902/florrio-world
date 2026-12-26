#include "core/json.hpp"
#include "sim/authority.hpp"
#include "sim/entity_store.hpp"
#include "sim/entity_table.hpp"
#include "sim/replay.hpp"
#include "sim/state_digest.hpp"
#include "world/instances.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sim = florr::sim;
namespace core = florr::core;

namespace {
int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL " << message << '\n';
  }
}
template <class F>
void rejects(F&& action, const std::string& message) {
  bool rejected{};
  try {
    action();
  } catch (const std::exception&) {
    rejected = true;
  }
  check(rejected, message);
}

void entity_generations() {
  sim::EntityStore store(core::WorldInstanceId(1));
  std::vector<core::EntityId> erased;
  store.set_erase_handler([&](core::EntityId id) { erased.push_back(id); });
  const auto first = store.insert(core::LifeId(1), {10, 20});
  check(first.valid() && first.slot == 1 && first.generation == 1, "first body claims slot 1");
  check(store.size() == 1, "store counts the body");
  check(store.find(first) != nullptr, "live identity resolves");

  const auto second = store.insert(core::LifeId(2), {30, 40});
  check(second.slot == 2, "second body claims the next slot");
  check(store.erase(first), "erasing the live generation succeeds");
  check(store.find(first) == nullptr, "erased identity no longer resolves");

  const auto reused = store.insert(core::LifeId(3), {50, 60});
  check(reused.slot == first.slot, "freed slot is reused");
  check(reused.generation == first.generation + 1, "reused slot advances the generation");
  check(!store.erase(first), "a stale generation cannot erase its successor");
  check(store.find(reused) != nullptr, "the successor survives a stale erase");
  check(store.erase(reused) && store.erase(second), "successors erase normally");
  check(store.size() == 0, "store is empty after erasing everything");
  check(erased == std::vector{first, reused, second},
        "erase observer reports successful live generations exactly once");
  const auto silent = store.insert(core::LifeId(4), {60, 70});
  check(store.erase(silent, false) && erased.size() == 3,
        "owner-managed erasure can avoid duplicate observer cleanup");

  // Identities from another world instance are rejected, not silently resolved.
  sim::EntityStore other(core::WorldInstanceId(2));
  const auto foreign = other.insert(core::LifeId(9), {0, 0});
  check(store.find(foreign) == nullptr, "foreign world identity does not resolve");
  check(!store.erase(foreign), "foreign world identity cannot erase");
  sim::EntityTable<int> components;
  components[first] = 42;
  check(!components.find(foreign), "component lookup checks world identity");
  check(components[reused] == 0, "a reused slot starts with a fresh component");
  components.erase(first);
  check(!components.find(first) && components.find(reused), "stale erase preserves the new life");
  std::vector<core::EntityId> visited;
  for (auto& [id, value] : components) {
    visited.push_back(id);
    if (id == reused) {
      components[second] = 7;
      check(components.find(reused) == &value, "directory growth preserves parent references");
      components.erase(id);
    }
  }
  check(visited == std::vector{reused, second} && components.at(second) == 7,
        "iteration visits a new higher slot after erasing the current component");
  rejects([&] { store.insert(core::LifeId(1), {std::nan(""), 0}); },
          "non-finite spawn refused");
  rejects([] { sim::EntityStore invalid(core::WorldInstanceId(0)); },
          "store without a world instance refused");
  check(store.snapshot().empty(), "snapshot of an empty store is empty");
}

void life_authority() {
  sim::EntityStore store(core::WorldInstanceId(1));
  sim::LifeAuthority authority(store, 100);
  const auto body = store.insert(core::LifeId(1), {0, 0});
  check(authority.activate(core::AccountId(1), core::ConnectionId(1), core::LifeId(1), body) ==
            sim::ActivateStatus::activated,
        "activation binds a connection to its life");
  check(authority.current_life(core::ConnectionId(1)) == core::LifeId(1),
        "current life is reported");
  check(authority.body_of(core::ConnectionId(1)) == body, "body of the connection is reported");

  auto result = authority.move(core::ConnectionId(1), core::LifeId(1), {1, 0}, 10);
  check(result.status == sim::InputStatus::applied, "authorized movement applies");
  check(result.position.x == 10 && result.position.y == 0, "movement used the unit direction");

  // A different connection cannot drive this life.
  result = authority.move(core::ConnectionId(2), core::LifeId(1), {1, 0}, 10);
  check(result.status == sim::InputStatus::rejected &&
            result.error == sim::InputError::unauthorized_connection,
        "unbound connection is rejected");

  // Over-long input is rejected before it moves anything.
  result = authority.move(core::ConnectionId(1), core::LifeId(1), {1, 0}, 101);
  check(result.error == sim::InputError::invalid_distance, "distance beyond the bound rejected");
  check(store.find(body)->position.x == 10, "rejected input did not move the body");

  // Zero direction is an explicit stop, not a NaN-producing normalization.
  result = authority.move(core::ConnectionId(1), core::LifeId(1), {0, 0}, 10);
  check(result.status == sim::InputStatus::stopped, "zero direction stops");

  // A second life on the same connection revokes the previous ticket.
  const auto second = store.insert(core::LifeId(2), {100, 100});
  check(authority.activate(core::AccountId(1), core::ConnectionId(1), core::LifeId(2), second) ==
            sim::ActivateStatus::activated,
        "rebinding to a new life succeeds");
  result = authority.move(core::ConnectionId(1), core::LifeId(1), {1, 0}, 10);
  check(result.error == sim::InputError::stale_life, "old-life input is stale after rebinding");
  check(store.find(body)->position.x == 10, "the old body never moved from the stale input");
  result = authority.move(core::ConnectionId(1), core::LifeId(2), {0, 1}, 5);
  check(result.status == sim::InputStatus::applied, "the new life accepts input");

  // Killing a life keeps its ticket so late input is reported as dead.
  check(authority.kill(core::LifeId(2)), "killing the live life succeeds");
  result = authority.move(core::ConnectionId(1), core::LifeId(2), {1, 0}, 5);
  check(result.error == sim::InputError::dead, "dead body rejects input");

  // Releasing control (disconnect) cannot be resurrected by a late input.
  authority.release(core::ConnectionId(1));
  result = authority.move(core::ConnectionId(1), core::LifeId(2), {1, 0}, 5);
  check(result.error == sim::InputError::unauthorized_connection,
        "released connection has no authority");

  // One life cannot be driven by two connections at once.
  const auto third = store.insert(core::LifeId(3), {0, 0});
  check(authority.activate(core::AccountId(2), core::ConnectionId(3), core::LifeId(3), third) ==
            sim::ActivateStatus::activated,
        "a second connection activates its own life");
  check(authority.activate(core::AccountId(3), core::ConnectionId(4), core::LifeId(3), third) ==
            sim::ActivateStatus::life_owned,
        "a life already owned cannot be stolen");
  const auto unknown = core::EntityId{core::WorldInstanceId(1), 99, 1};
  check(authority.activate(core::AccountId(1), core::ConnectionId(5), core::LifeId(4), unknown) ==
            sim::ActivateStatus::unknown_body,
        "unknown body activation is refused");
  check(authority.activate(core::AccountId(1), core::ConnectionId(5), core::LifeId(4), third) ==
            sim::ActivateStatus::life_mismatch,
        "life/body mismatch is refused");
  rejects([] { sim::LifeAuthority invalid(*(new sim::EntityStore(core::WorldInstanceId(1))), 0); },
          "zero input bound refused");
}

void instance_identity() {
  florr::world::InstanceRegistry registry;
  const auto garden = registry.create(core::MapId(1));
  const auto second = registry.create(core::MapId(1));
  check(garden.valid() && second.valid() && !(garden == second),
        "two Garden instances get distinct identities");
  check(registry.map_of(garden) == core::MapId(1), "instance reports its map");
  check(!registry.map_of(core::WorldInstanceId(999)), "unknown instance has no map");
  registry.observe(core::WorldInstanceId(50), core::MapId(2));
  check(registry.create(core::MapId(2)).value() == 51,
        "observed instance identity advances the allocator");
  rejects([&] { registry.observe(core::WorldInstanceId(50), core::MapId(3)); },
          "a restored instance cannot change maps");
  rejects([&] { registry.create(core::MapId(0)); }, "instance needs a valid map");
}

void replay_fixture() {
  const auto path = std::string(WORLD_SOURCE_ROOT) + "/tests/fixtures/authority-replay.json";
  const auto log = sim::ReplayLog::load(path);
  check(log.lives.size() == 2, "fixture declares two lives");
  check(log.commands.size() == 10, "fixture declares ten commands");

  const auto first = sim::run_replay(log);
  const auto second = sim::run_replay(log);
  check(first.digest.sha256 == second.digest.sha256,
        "replaying the same log yields the same state digest");
  check(first.digest.canonical == second.digest.canonical,
        "replaying the same log yields the same canonical state");
  check(first.applied == 6, "six commands applied");
  check(first.stopped == 1, "one zero-direction command stopped");
  check(first.rejected == 3, "three unauthorized/out-of-range commands were rejected");
  check(!first.digest.canonical.empty() && first.digest.sha256.size() == 64,
        "digest is a full SHA-256 hex string");

  // The committed expectation detects an accidental behaviour change. It is
  // regenerated only when a deliberate contract change is recorded in
  // docs/simulation-contract.md.
  const auto expected_path =
      std::string(WORLD_SOURCE_ROOT) + "/tests/fixtures/authority-replay.expected.json";
  std::ifstream input(expected_path);
  check(input.good(), "expected digest fixture exists");
  if (input.good()) {
    std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    const auto root = core::parse_json(text);
    const auto declared = root.at("sha256").as_string();
    check(declared == first.digest.sha256,
          "replay digest matches the committed expectation (got " + first.digest.sha256 +
              ", expected " + declared + ")");
    check(root.at("applied").as_integer() == static_cast<std::int64_t>(first.applied),
          "replay applied count matches the committed expectation");
    check(root.at("rejected").as_integer() == static_cast<std::int64_t>(first.rejected),
          "replay rejected count matches the committed expectation");
  }

  // Changing the seed must not change movement, which never draws from a stream
  // that the seed alters in this log.
  auto reseeded = log;
  reseeded.seed = log.seed + 1;
  check(sim::run_replay(reseeded).digest.sha256 == first.digest.sha256,
        "authority movement is independent of the RNG seed");

  // A digest is a function of the state: a changed coordinate changes it.
  sim::EntityStore store(core::WorldInstanceId(1));
  sim::LifeAuthority authority(store, 100);
  const auto body = store.insert(core::LifeId(1), {1, 2});
  check(authority.activate(core::AccountId(1), core::ConnectionId(1), core::LifeId(1), body) ==
            sim::ActivateStatus::activated,
        "digest fixture activates");
  const auto before = sim::state_digest(store, authority, 3);
  (void)authority.move(core::ConnectionId(1), core::LifeId(1), {1, 0}, 1);
  const auto after = sim::state_digest(store, authority, 3);
  check(before.sha256 != after.sha256, "a moved body changes the digest");
}
}  // namespace

int main() {
  try {
    entity_generations();
    life_authority();
    instance_identity();
    replay_fixture();
  } catch (const std::exception& error) {
    std::cerr << "simulation test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures != 0) {
    std::cerr << failures << " simulation failure(s)\n";
    return 1;
  }
  std::cout << "simulation contracts passed\n";
  return 0;
}
