#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "wire/identity.hpp"
#include "wire/npc_projection.hpp"
#include "wire/projection.hpp"
#include "world/world_snapshot.hpp"

#include <atomic>
#include <future>
#include <iostream>
#include <thread>

using namespace florr;
namespace cc = wire::protocol::client_command;
namespace transport = wire::protocol::transport;
namespace {
void check(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
std::shared_ptr<const world::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
world::GardenMap map(const std::string& name) {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"pipeline"},"grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[512,512],"collision":[],"spawnAreas":[],"checkpoints":[],
      "warps":[{"id":"entry","name":"entry","kind":"warp_destination","x":3072,"y":3072,
                "shape":{"kind":"point","points":[[3072,3072]]}}],
      "respawnAreas":[]})");
}
struct Client {
  app::Session session;
  wire::Codec codec;
  std::vector<app::Bytes> decoded;
  std::uint32_t sequence{}, epoch{}, tick{};
  explicit Client(app::Sessions& sessions) : session(sessions) {}
  void consume(const app::Result& result) {
    check(!result.close, "pipeline client was closed");
    decoded.clear();
    for (const auto& frame : result.frames) {
      decoded.push_back(codec.decode_server(frame));
      wire::Reader reader(decoded.back());
      if (reader.u8() == transport::world_snapshot) {
        epoch = reader.varuint();
        tick = reader.varuint();
      }
    }
  }
  void send(const app::Bytes& value) { consume(session.receive(codec.encode_client(value))); }
  void hello(const std::string& token) {
    send(wire::Writer{}.u8(transport::guest_hello).cstring(wire::identity_build).cstring(token)
             .cstring(wire::identity_build).bytes);
  }
  void request(std::uint32_t command, const app::Bytes& payload = {}) {
    auto body = wire::Writer{}.varuint(++sequence).varuint(command).append(payload).bytes;
    wire::transform_reliable_body(body);
    send(wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes);
  }
  void acknowledge() {
    send(wire::Writer{}.u8(transport::client_world_receipt).varuint(epoch).varuint(tick).bytes);
  }
  core::JsonValue state() const { return core::parse_json(session.diagnostic()); }
  bool contains(const app::Bytes& record) const {
    return std::ranges::any_of(decoded, [&](const auto& bytes) {
      return std::ranges::search(bytes, record).begin() != bytes.end();
    });
  }
};
struct Fixture {
  store::Guests guests{":memory:"};
  core::ManualWallClock clock{1'000'000};
  world::WorldInstance primary;
  app::WorldRouter router;
  app::Sessions sessions;
  Client client;
  std::string token;
  explicit Fixture(std::string name = "garden", std::size_t threads = 2)
      : primary(core::WorldInstanceId(1), map(name), 7, catalog()),
        router(primary, catalog(), threads),
        sessions(guests, &primary, "pipeline-test", &router, {}, &clock), client(sessions) {
    sessions.configure_rewards(primary);
    token = guests.identify("").token;
    client.hello(token);
    client.request(cc::ready, {1});
    router.step(.05);
  }
  void publish(std::function<void()> next = {}) {
    app::Publication item{&client.session};
    sessions.publish({&item, 1}, {true, std::move(next)});
    if (item.error) std::rethrow_exception(item.error);
    client.consume(item.result);
  }
};

void incremental_profiles_match_reloads() {
  store::Guests guests(":memory:");
  app::LogicalSession state;
  state.identity = guests.identify("").token;
  const auto token = state.identity;
  const auto verify = [&] {
    auto fresh = state;
    fresh.cached_profile.reset();
    std::uint64_t version{};
    const auto projected = app::stored_profile(guests, state, *catalog(), nullptr, 100, &version);
    const auto reloaded = app::stored_profile(guests, fresh, *catalog(), nullptr, 100);
    check(version == guests.profile_version(state.identity) &&
              wire::profile_command(projected) == wire::profile_command(reloaded),
          "incremental profile diverged from durable profile");
  };
  verify();
  guests.pickup(token, "card", 5, 0, 3);
  guests.record_mob_defeat(token, "kill", 1, 0, 42);
  guests.record_mob_defeat(token, "kill", 1, 0, 42);
  guests.acknowledge_pickup(token, "card");
  check(guests.change_equipment(token, "equip", store::equipment_operation::equip_from_inventory,
                               {{0, 5, 0}}).committed, "profile equipment fixture failed");
  verify();
  state.name = "New name";
  state.ban_until = 1234;
  check(guests.activate_bonus(token, "bonus", 100).success &&
            guests.active_bonuses(100).at(token) == 2 &&
            guests.active_bonuses(100 + store::Bonus::duration).empty(),
        "bonus snapshot did not follow activation and expiry");
  guests.pickup(token, "more", 5, 0);
  verify();
  for (int i = 0; i < 40; ++i) {
    guests.record_mob_defeat(token, "wrap-" + std::to_string(i), 2, 1, 1);
  }
  verify();
  guests.prune_operations({}, {});
  guests.pickup(token, "after-prune", 5, 0);
  verify();
  state.identity = guests.identify("").token;
  verify();
}

void snapshot_owns_values_and_interest_closure() {
  world::WorldInstance instance(core::WorldInstanceId(1), map("garden"), 1, catalog());
  const core::AccountId account(1);
  instance.enqueue_join(account, core::ConnectionId(1));
  instance.step(.05);
  const auto* player = instance.players().find_account(account);
  const auto body = player->body;
  const auto life = player->life;
  const auto centipede = instance.spawn_mob_from_catalog(world::Mob::centipede,
                                                         world::Rarity::rare, {1400, 1400});
  const auto cog = instance.spawn_petal_from_catalog(life, world::Petal::cog,
                                                      world::Rarity::common, {1800, 1400}, 100, 0);
  (void)cog;
  instance.spawn_drop(world::Petal::basic, world::Rarity::common, {3800, 3800}, account);
  world::WorldSnapshot snapshot(instance, 0);
  const world::WorldRead frozen(&instance, &snapshot);
  for (int x = -100; x < 4300; x += 197) {
    for (int y = -100; y < 4300; y += 331) {
      const core::Vec2 center{static_cast<double>(x), static_cast<double>(y)};
      check(instance.interest_ids(center, core::Vec2{290, 170}) ==
                snapshot.interest_ids(center, {290, 170}), "snapshot AOI changed reference closure");
    }
  }
  const auto position = frozen.bodies().find(body)->position;
  const auto cursor = frozen.event_cursor();
  instance.bodies().find(body)->position = {3000, 3000};
  instance.erase_entity(centipede);
  const auto successor = instance.spawn_mob(world::Mob::rock, {1700, 1700}, 30, 100);
  const world::WorldSnapshot selected(instance, 0,
      world::SnapshotSelection{{centipede, successor, successor, {}}, {}});
  check(selected.entity_count() == 1 && selected.find_body(successor) &&
            !selected.find_body(centipede), "render union captured stale or repeated IDs");
  instance.step(.05);
  check(frozen.bodies().find(body)->position == position, "snapshot retained a mutable body");
  check(frozen.view(centipede).has_value() && !frozen.view(successor),
        "slot reuse replaced the snapshot generation");
  check(frozen.event_cursor() == cursor && frozen.events_after(cursor) == frozen.events().end(),
        "snapshot cursor included later events");
}

void parallel_capture_preserves_sparse_views() {
  world::WorldInstance instance(core::WorldInstanceId(1), map("garden"), 1, catalog());
  app::WorldRouter router(instance, catalog(), 4);
  world::SnapshotSelection selection;
  // Include bodies without views at block boundaries. A missing view must
  // never shift a later block's lookup or fill a slot with the wrong generation.
  for (int i = 0; i < 1300; ++i) {
    const core::Vec2 position{500.0 + i, 1200};
    selection.render.push_back(i % 255 == 0
        ? instance.bodies().insert(core::LifeId(10000 + i), position)
        : instance.spawn_mob(world::Mob::rock, position, 25, 100));
  }
  const world::WorldSnapshot serial(instance, 0, selection);
  const world::WorldSnapshot parallel(instance, 0, selection, router.capture_tasks(4));
  check(serial.entity_count() == 1300 && parallel.entity_count() == 1300 &&
            parallel.view_count() == 1294 && serial.view_count() == parallel.view_count(),
        "parallel freeze lost a body or captured a missing view");
  for (const auto id : selection.render) {
    const auto* expected = serial.find_view(id);
    const auto* actual = parallel.find_view(id);
    check(parallel.find_body(id) && parallel.find_body(id)->id == id &&
              (expected ? actual && actual->id == id && actual->position == expected->position
                        : !actual),
          "parallel freeze changed the entity-to-view mapping");
  }
}

void private_drop_interest_and_retirement_cursor() {
  world::WorldInstance instance(core::WorldInstanceId(1), map("garden"), 1, catalog());
  const core::AccountId owner(1), other(2);
  const core::Vec2 center{1400, 1400}, extents{200, 200};
  const auto card = instance.spawn_drop(world::Petal::basic, world::Rarity::common, center, owner);
  const auto shared = instance.spawn_drop(world::Petal::basic, world::Rarity::common, center);
  const auto check_interest = [&] {
    const auto all = instance.interest_ids(center, extents);
    check(instance.interest_ids(center, extents, owner) == all &&
              std::ranges::find(all, card) != all.end() &&
              instance.interest_ids(center, extents, other) == std::vector{shared},
          "observer AOI lost a public card or included another player's private card");
  };
  check_interest();
  instance.step(.05);
  check_interest();
  const auto floor = instance.event_cursor();
  const auto second = instance.spawn_drop(world::Petal::basic, world::Rarity::common, center, owner);
  for (int i = 0; i < 12; ++i) instance.step(.05);
  const world::WorldSnapshot snapshot(instance, floor);
  app::PublishViews seed{world::WorldRead(&instance, &snapshot)};
  const auto& events = seed.events(floor);
  check(events.drops.size() == 1, "expected exactly one private drop merge");
  const auto* merge = events.drops.front();
  auto worker = seed.for_worker();
  const auto& indexed = worker.events(floor);
  check(merge->is<world::event::DropMerged>() && (merge->entity == card || merge->entity == second) &&
            indexed.drop_after(merge->entity, floor) == merge &&
            !indexed.drop_after(merge->entity, merge->sequence) && !indexed.drop_after(shared, floor),
        "shared event index replayed an acknowledged or unrelated drop");
}

void selected_snapshot_keeps_current_lives_and_talent_versions() {
  world::WorldInstance instance(core::WorldInstanceId(1), map("garden"), 4, catalog());
  const core::AccountId offline(1), dead(2), departed(3);
  instance.enqueue_join(offline, core::ConnectionId(1));
  instance.enqueue_join(dead, core::ConnectionId(2));
  instance.enqueue_join(departed, core::ConnectionId(3));
  instance.enqueue_talents(offline, {7});
  instance.step(.05);
  const auto first = *instance.players().find_account(offline);
  const auto second = *instance.players().find_account(dead);
  instance.enqueue_leave(first.controller, sim::LeaveKind::disconnected);
  instance.enqueue_kill(second.life);
  instance.enqueue_leave(core::ConnectionId(3), sim::LeaveKind::transfer);
  instance.step(.05);
  world::WorldSnapshot snapshot(instance, instance.event_cursor(),
      world::SnapshotSelection{{first.body, second.body}, {}});
  const world::WorldRead frozen(&instance, &snapshot);
  check(instance.players().find_account(departed) && !snapshot.find_account(departed),
        "selected snapshot retained a departed player");
  check(snapshot.find_account(offline) && !snapshot.find_account(offline)->controller.valid() &&
            snapshot.find_life(second.life) &&
            snapshot.find_life(second.life)->phase == sim::PlayerPhase::dead,
        "selected snapshot lost a disconnected or dead player");
  instance.enqueue_join(offline, core::ConnectionId(4));
  instance.enqueue_talents(offline, {});
  instance.step(.05);
  check(frozen.player_talents(offline).contains(7) && instance.player_talents(offline).empty(),
        "a later talent change mutated the frozen flower");
}

void selected_snapshot_preserves_baseline_and_deltas(const std::string& map_name) {
  world::WorldInstance instance(core::WorldInstanceId(1), map(map_name), 4, catalog());
  const core::AccountId account(1), teammate(2);
  instance.enqueue_join(account, core::ConnectionId(1));
  instance.enqueue_join(teammate, core::ConnectionId(2));
  instance.step(.05);
  const auto player = *instance.players().find_account(account);
  // Keep the enlarged Titan in the AOI but its body and petals away from the test mob.
  instance.bodies().find(player.body)->position = {2048, 2048};
  instance.bodies().find(instance.players().find_account(teammate)->body)->position = {3800, 3800};
  auto mob = instance.spawn_mob_from_catalog(world::Mob::centipede,
                                             world::Rarity::rare, {2936, 2536});
  instance.spawn_petal_from_catalog(player.life, world::Petal::cog,
                                    world::Rarity::common, {3336, 2936}, 100, 0);
  const auto titan = instance.spawn_npc(world::MapObjectKind::titan,
                                       world::Rarity::unique, {512, 512});
  instance.spawn_drop(world::Petal::basic, world::Rarity::common, {3800, 3800}, account);
  if (map_name == "pyramid") {
    const auto* body = std::as_const(instance).bodies().find(mob);
    check(!instance.pyramid_illuminated(body->position, instance.profile(mob)->display_radius),
          "Pyramid AOI fixture must start outside every light circle");
  }
  app::LogicalSession live;
  live.world = &instance;
  live.account = account;
  live.life = player.life;
  live.body = player.body;
  live.playing = true;
  live.squad_accounts = {teammate};
  for (int tick = 0; tick < 20; ++tick) {
    if (tick == 1) {
      check(live.last_entities.contains(mob),
            "teleport fixture must already be visible before its revision changes");
      auto* target = instance.profile(mob);
      check(target != nullptr, "teleport fixture mob must survive until its revision changes");
      ++target->teleport_revision;
    }
    const auto center = std::as_const(instance).bodies().find(player.body)->position;
    const auto extents = app::world_interest_extents(live);
    auto ids = instance.interest_ids(center, extents);
    world::SnapshotSelection selected{ids, {{account, center, extents, ids}}};
    for (const auto& [owner, record] : instance.players().records()) {
      (void)owner;
      selected.render.push_back(record.body);
    }
    for (const auto& [id, handle] : live.wire_handles) {
      (void)handle;
      selected.render.push_back(id);
    }
    for (const auto& [id, retiring] : live.retiring_entities) {
      selected.render.push_back(id);
      selected.render.push_back(retiring.pickup_target);
    }
    world::WorldSnapshot snapshot(instance, live.event_cursor, std::move(selected));
    if (tick == 0) check(snapshot.entity_count() < std::as_const(instance).bodies().size(),
                         "selected snapshot copied unrelated entities");
    auto frozen = live;
    frozen.publication_snapshot = &snapshot;
    app::PhaseDurations phases;
    std::vector<app::Bytes> expected_commands, actual_commands;
    app::PublishViews live_views{app::published_world(live)};
    const auto expected = tick == 0
        ? app::world_baseline_records(live, phases, false, live_views)
        : app::world_delta_records(live, phases, live_views, expected_commands);
    if (tick == 0) check(live.last_entities.contains(mob),
                         "AOI baseline must publish mobs even outside Pyramid light circles");
    if (tick == 0) check(live.last_entities.contains(titan),
                         "AOI baseline must retain the enlarged Titan");
    // The producer moves on before the consumer reads any frozen value.
    instance.bodies().find(player.body)->position.x += 40;
    if (tick == 2) {
      instance.erase_entity(mob);
      mob = instance.spawn_mob(world::Mob::rock, {3236, 2936}, 30, 100);
    }
    instance.step(.05);
    app::PublishViews frozen_views{app::published_world(frozen)};
    const auto actual = tick == 0
        ? app::world_baseline_records(frozen, phases, false, frozen_views)
        : app::world_delta_records(frozen, phases, frozen_views, actual_commands);
    check(actual == expected, "selected snapshot changed baseline/delta protocol records");
    check(actual_commands == expected_commands,
          "selected snapshot changed native teleport commands");
    if (tick == 1) check(expected_commands.size() == 1,
                         "selected snapshot lost the durable teleport revision");
    check(live.wire_handles == frozen.wire_handles &&
              live.pending_deletions == frozen.pending_deletions,
          "selected snapshot changed handle allocation or deletion order");
    check(snapshot.observer_interest(account, center, extents) == ids,
          "selected snapshot did not retain its complete AOI");
    live.event_cursor = world::WorldRead(&instance, &snapshot).event_cursor();
    live.pending_deletions.clear();
  }
}

void publication_keeps_its_camera_and_event_cursor() {
  Fixture fixture;
  const auto* player = fixture.primary.players().find_account(fixture.client.session.account());
  const auto body = player->body;
  const auto floor = fixture.primary.event_cursor();
  fixture.publish([&] {
    fixture.primary.bodies().find(body)->position = {3000, 3000};
    fixture.primary.spawn_drop(world::Petal::basic, world::Rarity::common, {700, 700});
  });
  check(fixture.client.contains(wire::camera_delta(app::view_handle, 512, 512)),
        "publication read a future camera position");
  check(fixture.client.state().at("eventCursor").as_integer() == static_cast<std::int64_t>(floor),
        "publication skipped events produced after freezing");
  fixture.client.acknowledge();
  const auto next_floor = fixture.primary.event_cursor();
  fixture.primary.enqueue_kill(player->life);
  fixture.publish([&] { fixture.router.start_step(.05); });
  fixture.router.wait_step();
  check(fixture.client.contains(wire::camera_delta(app::view_handle, 3000, 3000)),
        "next publication did not advance its camera");
  check(fixture.client.state().at("eventCursor").as_integer() ==
            static_cast<std::int64_t>(next_floor), "concurrent simulation moved the publish cursor");
  check(fixture.primary.players().find_account(player->account)->phase == sim::PlayerPhase::dead,
        "next simulation did not actually overlap publication");
  fixture.publish();
  check(fixture.client.state().at("eventCursor").as_integer() ==
            static_cast<std::int64_t>(fixture.primary.event_cursor()), "later events were lost");
}

void saturated_pool_does_not_block_publication() {
  Fixture fixture;
  fixture.router.register_map(std::make_shared<const world::GardenMap>(map("desert")));
  auto* other = fixture.router.admin_world("desert");
  const auto account = fixture.client.session.account();
  std::promise<void> callback_waiting;
  auto pending = callback_waiting.get_future();
  std::atomic<unsigned> effects{};
  const auto owner = std::this_thread::get_id();
  for (auto* instance : {&fixture.primary, other}) {
    if (!instance->players().find_account(account)) {
      instance->enqueue_loadout(account, {});
      instance->enqueue_join(account, core::ConnectionId(1000));
      instance->step(.05);
    }
    const auto life = instance->players().find_account(account)->life;
    const auto mob = instance->spawn_mob(world::Mob::rock, {1200, 1200}, 20, 1);
    instance->profile(mob)->armor = 0;
    const auto shot = instance->spawn_entity(world::EntityKind::projectile, "Reward fixture",
                                             {1200, 1200}, 1, 1, account, life);
    instance->profile(shot)->damage = 1;
    instance->profile(shot)->lifetime = instance->elapsed() + 1;
    instance->set_base_drop_multiplier_handler([&] {
      check(std::this_thread::get_id() == owner, "callback escaped the session owner");
      ++effects;
      return 1u;
    });
  }
  std::atomic<bool> notified{};
  fixture.router.start_step(.05, [&] {
    if (!notified.exchange(true)) callback_waiting.set_value();
  });
  check(pending.wait_for(std::chrono::seconds(5)) == std::future_status::ready,
        "simulation never reached its callback");
  std::atomic<unsigned> projections{};
  std::array<std::function<void()>, 8> jobs;
  for (auto& job : jobs) job = [&] { ++projections; };
  fixture.router.project(jobs, true);
  check(projections == jobs.size() && effects == 0,
        "projection required executing a session callback concurrently");
  fixture.router.wait_step();
  check(effects == 2, "an external callback was repeated or lost");
}

void shutdown_drains_a_future_step_without_waiting_for_its_deadline() {
  Fixture fixture;
  const auto before = fixture.primary.tick();
  const auto started = std::chrono::steady_clock::now();
  fixture.router.start_step(.05, {}, started + std::chrono::hours(1));
  fixture.router.wait_step(true);
  check(fixture.primary.tick() == before + 1 &&
            std::chrono::steady_clock::now() - started < std::chrono::seconds(2),
        "shutdown waited for a future scheduled tick");
}

void forge_commits_before_freezing_and_next_simulation() {
  Fixture fixture("jungle");
  const double titan_radius = world::map_object_definition(world::MapObjectKind::titan).radius;
  fixture.primary.spawn_npc(world::MapObjectKind::titan, world::Rarity::unique,
                            {512 + titan_radius + 100, 512});
  check(fixture.primary.nearby_npc(fixture.client.session.account(),
                                  world::MapObjectKind::titan).has_value(),
        "forge publication fixture must start within Titan interaction range");
  check(fixture.guests.pickup(fixture.token, "forge-material", 5, 7, 5).committed,
        "cannot seed forge materials");
  fixture.publish();
  fixture.client.acknowledge();
  fixture.client.request(59, wire::Writer{}.varuint(5).u8(7).bytes);
  fixture.clock.advance(5001);
  fixture.publish([&] {
    check(fixture.guests.public_uniques().size() == 1, "forge was not committed before freeze");
    fixture.router.start_step(.05);
  });
  fixture.router.wait_step();
  const auto expected = wire::unique_cooldowns_delta(app::region_handle,
      std::array{wire::UniqueCooldown{5, static_cast<std::uint64_t>(
          std::ceil(fixture.guests.forge_states().front().ready_at))}});
  check(fixture.client.contains(expected), "committed forge cooldown missed its frozen publication");
  fixture.publish([&] { fixture.router.start_step(.05); });
  fixture.router.wait_step();
  check(fixture.guests.public_uniques().size() == 1, "forge executed again in the next publication");
}

void transfer_waits_for_the_boundary_and_fences_old_receipts() {
  Fixture fixture;
  fixture.router.register_map(std::make_shared<const world::GardenMap>(map("desert")));
  fixture.publish();
  const auto source_tick = fixture.client.tick;
  fixture.client.acknowledge();
  const auto account = fixture.client.session.account();
  const auto source = *fixture.primary.players().find_account(account);
  fixture.publish([&] { fixture.router.start_step(.05); });
  bool rejected{};
  try {
    fixture.router.transfer(account, source.controller, source.life, "desert", "entry", "blocked");
  } catch (const std::logic_error&) { rejected = true; }
  bool receipt_rejected{};
  try { fixture.router.confirm_projection(account, fixture.primary); }
  catch (const std::logic_error&) { receipt_rejected = true; }
  fixture.router.wait_step();
  check(rejected && receipt_rejected && fixture.router.world_for(account) == &fixture.primary,
        "transfer mutated authority during simulation");
  const auto first = fixture.router.transfer(account, source.controller, source.life,
                                              "desert", "entry", "pipeline-transfer");
  check(first.committed(), "boundary transfer failed");
  fixture.publish([&] { fixture.router.start_step(.05); });
  fixture.router.wait_step();
  fixture.client.send(wire::Writer{}.u8(transport::client_world_receipt)
                          .varuint(fixture.client.epoch).varuint(source_tick).bytes);
  check(fixture.router.operations().at({account, "pipeline-transfer"}).phase == app::TransferPhase::active,
        "old source receipt completed the destination transfer");
  const auto replay = fixture.router.transfer(account, source.controller, source.life,
                                               "desert", "entry", "pipeline-transfer");
  check(replay.replayed && replay.destination_life == first.destination_life,
        "transfer replay created another destination life");
  check(fixture.client.state().at("mapId").as_string() == "desert",
        "publication failed to synchronize the destination");
}

void respawn_during_departure_keeps_destination_input_fenced() {
  Fixture fixture;
  fixture.router.register_map(std::make_shared<const world::GardenMap>(map("desert")));
  fixture.publish();
  fixture.client.acknowledge();
  const auto account = fixture.client.session.account();
  const auto source = *fixture.primary.players().find_account(account);
  check(fixture.router.transfer(account, source.controller, source.life,
      "desert", "entry", "respawn-during-departure").committed(), "test transfer failed");
  fixture.publish();
  auto* destination = fixture.router.world_for(account);
  const auto arrival = *destination->players().find_account(account);
  destination->enqueue_kill(arrival.life);
  fixture.router.step(.05);
  destination->enqueue_respawn(arrival.controller, arrival.life);
  fixture.router.step(.05);
  check(destination->players().find_account(account)->life != arrival.life,
        "destination did not respawn during departure");
  fixture.publish();
  fixture.client.acknowledge();  // Only departure/clock data has been displayed.
  fixture.client.request(cc::input,
      wire::Writer{}.varuint(4).f32(0).f32(100).u8(255).f32(1).bytes);
  fixture.publish([&] { fixture.router.start_step(.05); });
  fixture.router.wait_step();
  check(destination->players().find_account(account)->lastInputSequence == 0,
        "a departure receipt authorized input to an unseen respawned destination");
  check(fixture.router.operations().at({account, "respawn-during-departure"}).phase ==
            app::TransferPhase::active, "departure receipt completed destination transfer");
}
}  // namespace

int main() {
  try {
    incremental_profiles_match_reloads();
    snapshot_owns_values_and_interest_closure();
    parallel_capture_preserves_sparse_views();
    private_drop_interest_and_retirement_cursor();
    selected_snapshot_keeps_current_lives_and_talent_versions();
    selected_snapshot_preserves_baseline_and_deltas("garden");
    selected_snapshot_preserves_baseline_and_deltas("pyramid");
    publication_keeps_its_camera_and_event_cursor();
    saturated_pool_does_not_block_publication();
    shutdown_drains_a_future_step_without_waiting_for_its_deadline();
    forge_commits_before_freezing_and_next_simulation();
    transfer_waits_for_the_boundary_and_fences_old_receipts();
    respawn_during_departure_keeps_destination_input_fenced();
    std::cout << "frozen publication pipeline passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
