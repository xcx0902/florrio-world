#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/npc_rules.hpp"
#include "net/admin_routes.hpp"
#include "test_world.hpp"
#include "wire/combat_projection.hpp"
#include "wire/identity.hpp"
#include "wire/npc_projection.hpp"
#include "wire/requests.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
bool frozen_publication{};
using namespace florr;
namespace cc = wire::protocol::client_command;
namespace sc = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
using Bytes = app::Bytes;

void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-npc-session-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};

Bytes request(std::uint32_t sequence, std::uint32_t command, const Bytes& payload = {}) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  wire::transform_reliable_body(body);
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
}

Bytes descriptor(std::uint32_t type, std::uint8_t rarity) {
  return wire::Writer{}.varuint(type).u8(rarity).bytes;
}

std::int64_t count(store::Guests& guests, const std::string& account, std::uint32_t type, int rarity) {
  for (const auto& item : guests.inventory(account))
    if (item.type == type && item.rarity == rarity) return item.count;
  return 0;
}

std::map<std::uint32_t, Bytes> profile_extensions(const Bytes& bytes) {
  wire::Reader command(bytes);
  require(command.varuint() == sc::profile, "Native profile command changed");
  wire::Reader body(command.take(command.varuint()));
  require(body.varuint() == wire::protocol::profile::version, "Native profile version changed");
  for (unsigned i = 0; i < 3; ++i) (void)body.cstring();
  (void)body.u8();
  (void)body.varint64();
  (void)body.varint64();
  for (unsigned i = 0; i < wire::protocol::profile::inventory_count; ++i) (void)body.varuint();
  (void)body.take(wire::protocol::profile::progress_bytes);
  (void)body.u8();
  (void)body.varint64();
  (void)body.varuint();
  std::map<std::uint32_t, Bytes> extensions;
  std::uint32_t tag{};
  for (;;) {
    const auto delta = body.varuint() ^ wire::protocol::tags::xor_mask;
    if (!delta) break;
    tag += delta;
    const auto field = body.take(body.varuint());
    extensions[tag] = Bytes(field.begin(), field.end());
  }
  require(body.empty(), "Native profile has unparsed trailing bytes");
  return extensions;
}

world::GardenMap map(const std::string& name) {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"npc-session"},"grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[512,512],"collision":[],"spawnAreas":[],
      "checkpoints":[],"warps":[],"respawnAreas":[]})");
}

struct Client {
  app::Sessions& owner;
  app::Session session;
  wire::Codec codec;
  std::vector<Bytes> decoded;
  explicit Client(app::Sessions& sessions) : owner(sessions), session(sessions) {}
  void consume(const app::Result& result) {
    if (result.close)
      throw std::runtime_error("NPC protocol request closed the connection: " + result.reason);
    decoded.clear();
    for (const auto& frame : result.frames) decoded.push_back(codec.decode_server(frame));
  }
  void send(const Bytes& bytes) { consume(session.receive(codec.encode_client(bytes))); }
  void hello(const std::string& account) {
    send(wire::Writer{}.u8(transport::guest_hello).cstring(wire::identity_build).cstring(account)
             .cstring(wire::identity_build).bytes);
    require(decoded.size() == 3, "NPC hello must retain all native account bootstrap frames");
  }
  void tick() {
    app::Publication item{&session};
    owner.publish({&item, 1}, {frozen_publication, {}});
    if (item.error) std::rethrow_exception(item.error);
    consume(item.result);
  }
  std::size_t snapshot_command_count(const Bytes& record) const {
    std::size_t matches{};
    for (const auto& frame : decoded) {
      auto remaining = std::span(frame);
      while (!remaining.empty()) {
        const auto found = std::ranges::search(remaining, record);
        if (found.empty()) break;
        ++matches;
        remaining = std::span(found.end(), remaining.end());
      }
    }
    return matches;
  }
  bool has_snapshot_command(const Bytes& record) const {
    return snapshot_command_count(record) != 0;
  }
  bool has_reliable_command(const Bytes& record) const {
    return std::ranges::any_of(decoded, [&](const auto& frame) {
      if (frame.empty() || frame.front() != transport::server_reliable) return false;
      wire::Reader reader(frame);
      (void)reader.u8();
      (void)reader.varuint();
      const auto tail = reader.take(reader.remaining());
      Bytes plaintext(tail.begin(), tail.end());
      wire::transform_reliable_body(plaintext);
      return std::search(plaintext.begin(), plaintext.end(), record.begin(), record.end()) !=
             plaintext.end();
    });
  }
};

struct Fixture {
  store::Guests guests;
  core::ManualWallClock clock{1'000'000};
  std::string account;
  world::WorldInstance world;
  app::Sessions sessions;
  Client client;
  Fixture(const std::filesystem::path& path, const std::string& name)
      : guests(path), account(guests.identify("").token),
        world(core::WorldInstanceId(501), map(name), 1, test::current_catalog()),
        sessions(guests, &world, "npc-session", nullptr, {}, &clock), client(sessions) {
    client.hello(account);
  }
  void enter() {
    client.send(request(1, cc::ready, {1}));
    advance();
    require(world.players().find_account(client.session.account()) != nullptr,
            "NPC fixture player did not enter the map");
  }
  void advance() {
    world.step(.01);
    client.tick();
  }
  void move(core::Vec2 point) {
    const auto* player = world.players().find_account(client.session.account());
    require(player != nullptr, "NPC fixture player disappeared");
    world.bodies().find(player->body)->position = point;
    advance();
  }
};

void trader_requests(const std::filesystem::path& path) {
  Fixture fixture(path, "desert");
  auto& guests = fixture.guests;
  const auto npc = fixture.world.spawn_npc(world::MapObjectKind::trader, world::Rarity::common,
                                           {600, 512});
  require(guests.pickup(fixture.account, "materials", 5, 0, 10).committed,
          "Cannot seed Trader session");
  fixture.client.send(request(1, 50, descriptor(5, 0)));
  require(count(guests, fixture.account, 74, 0) == 0,
          "Title-screen NPC requests must not consume materials");
  fixture.client.send(request(2, cc::ready, {1}));
  fixture.advance();
  fixture.client.send(request(3, 50, descriptor(5, 0)));
  require(count(guests, fixture.account, 74, 0) == 1 &&
              guests.npc_status(fixture.account, 1000).trade_ready_at == 87400,
          "The original Trader reliable command must execute in range");
  fixture.client.send(request(3, 50, descriptor(5, 0)));
  fixture.client.send(request(4, 50, descriptor(5, 0)));
  require(count(guests, fixture.account, 74, 0) == 1,
          "Duplicate sequences and an active Trader cooldown must not double-spend");
  fixture.clock.advance(86'400'000);
  fixture.move({3000, 3000});
  fixture.client.send(request(5, 50, descriptor(5, 0)));
  require(count(guests, fixture.account, 74, 0) == 1,
          "Out-of-range NPC requests must not consume materials");
  fixture.move(fixture.world.bodies().find(npc)->position);
  const auto* player = fixture.world.players().find_account(fixture.client.session.account());
  fixture.world.enqueue_kill(player->life);
  fixture.advance();
  fixture.client.send(request(6, 50, descriptor(5, 0)));
  require(count(guests, fixture.account, 74, 0) == 1,
          "Dead flowers must not trade with a nearby NPC");
}

void native_profile_fields(const std::filesystem::path& path) {
  Fixture fixture(path, "ocean");
  fixture.world.spawn_npc(world::MapObjectKind::oracle, world::Rarity::common, {600, 512});
  require(fixture.guests.pickup(fixture.account, "oracle-material", 5, 0, 20).committed,
          "Cannot seed Oracle session");
  fixture.enter();
  fixture.client.send(request(2, 58, descriptor(5, 0)));
  require(count(fixture.guests, fixture.account, 5, 1) == 1,
          "The original Oracle reliable command must guarantee a craft");
  // Decode the extension independently from the production writer.
  const auto status = fixture.guests.npc_status(fixture.account, 1000);
  require(status.oracle_ready_at == 1000 + core::oracle_cooldown,
          "Oracle session must use the injected wall clock");
  app::LogicalSession state;
  state.identity = fixture.account;
  state.world = &fixture.world;
  const auto profile = app::stored_profile(fixture.guests, state, *fixture.world.catalog(), nullptr);
  const auto profile_bytes = wire::profile_command(profile);
  require(fixture.client.has_reliable_command(profile_bytes),
          "Oracle response must publish its updated inventory and native cooldown profile");
  const auto extensions = profile_extensions(profile_bytes);
  require(extensions.contains(8) && extensions.contains(9) && extensions.contains(16),
          "NPC native profile must retain independent timestamp and Crystal debt extensions");
  wire::Reader oracle(extensions.at(9));
  require(oracle.u8() == 1 && oracle.f64() == 1000 && oracle.empty(),
          "Oracle profile tag9 must carry the original action time, not its ready time");
}

void absorption_requests(const std::filesystem::path& path) {
  const auto absorb = [](std::uint32_t selected, std::uint32_t observed) {
    return wire::Writer{}.varuint(selected).varuint(observed).varuint(5).u8(0).bytes;
  };
  Fixture fixture(path, "crystal_room");
  fixture.world.spawn_npc(world::MapObjectKind::crystal, world::Rarity::unique, {600, 512});
  fixture.guests.record_mob_defeat(fixture.account, "crystal-experience", 1, 0, 10000);
  require(fixture.guests.pickup(fixture.account, "crystal-material", 5, 0, 3).committed,
          "Cannot seed Crystal session");
  const auto initial_count = count(fixture.guests, fixture.account, 5, 0);
  fixture.enter();
  fixture.move({3000, 3000});
  fixture.client.send(request(2, 66, absorb(1, static_cast<std::uint32_t>(initial_count))));
  fixture.client.send(request(2, 66, absorb(1, static_cast<std::uint32_t>(initial_count))));
  require(count(fixture.guests, fixture.account, 5, 0) == initial_count - 1 &&
              fixture.guests.experience(fixture.account) == 10001,
          "The original absorption request must work throughout Crystal Room exactly once");
  app::LogicalSession state;
  state.identity = fixture.account;
  state.world = &fixture.world;
  const auto extensions = profile_extensions(
      wire::profile_command(app::stored_profile(fixture.guests, state, *fixture.world.catalog(), nullptr)));
  wire::Reader crystal(extensions.at(16));
  require(crystal.u8() == 1 && crystal.f64() == 1000 && crystal.varint64() == 1 &&
              crystal.empty(),
          "Crystal profile tag16 must pair its stored timestamp and XP debt anchor");
  const auto* player = fixture.world.players().find_account(fixture.client.session.account());
  fixture.world.enqueue_kill(player->life);
  fixture.advance();
  fixture.client.send(request(3, 66, absorb(1, static_cast<std::uint32_t>(initial_count - 1))));
  require(count(fixture.guests, fixture.account, 5, 0) == initial_count - 1,
          "Dead flowers must not absorb petals");

  Fixture outside(path.parent_path() / "outside-crystal.sqlite", "garden");
  outside.world.spawn_npc(world::MapObjectKind::crystal, world::Rarity::unique, {600, 512});
  require(outside.guests.pickup(outside.account, "outside-material", 5, 0, 2).committed,
          "Cannot seed wrong-map Crystal request");
  const auto outside_count = count(outside.guests, outside.account, 5, 0);
  outside.enter();
  outside.client.send(request(2, 66, absorb(1, static_cast<std::uint32_t>(outside_count))));
  require(count(outside.guests, outside.account, 5, 0) == outside_count &&
              outside.guests.experience(outside.account) == 0,
          "A Crystal entity on another map must not authorize absorption");
}

void assembler_requests(const std::filesystem::path& path) {
  Fixture fixture(path, "factory");
  fixture.world.spawn_npc(world::MapObjectKind::assembler, world::Rarity::epic, {600, 512}, 14);
  require(fixture.guests.pickup(fixture.account, "batteries", 69, 3, 9).committed,
          "Cannot seed Assembler session");
  fixture.enter();
  const auto assemble = [](std::uint8_t recipe, std::uint32_t rarity, std::uint32_t count) {
    return wire::Writer{}.u8(recipe).varuint(rarity).varuint(count).bytes;
  };
  fixture.client.send(request(2, 29, assemble(14, 3, 2)));
  require(count(fixture.guests, fixture.account, 69, 3) == 5 &&
              count(fixture.guests, fixture.account, 33, 3) == 2,
          "Original Assembler command must apply its whole batch atomically");
  fixture.client.send(request(3, 29, assemble(16, 3, 1)));
  fixture.client.send(request(4, 29, assemble(14, 4, 1)));
  require(count(fixture.guests, fixture.account, 69, 3) == 5 &&
              count(fixture.guests, fixture.account, 94, 3) == 0,
          "A stale recipe or wrong rarity must not use a different Assembler offer");
  fixture.client.send(request(5, 29, assemble(14, 3, 1)));
  require(count(fixture.guests, fixture.account, 69, 3) == 3 &&
              count(fixture.guests, fixture.account, 33, 3) == 3,
          "Assembler must allow another immediate operation");
}

Bytes craft_notice(std::uint32_t type, std::uint32_t rarity, wire::ChatColor color) {
  const std::array<wire::ChatArgument, 1> args{wire::ChatPetal{type, rarity}};
  return wire::localized_notice("Chat/PetalCraftedUnnamed", args, color);
}

void batch_announcements(const std::filesystem::path& path) {
  Fixture fixture(path, "factory");
  fixture.world.spawn_npc(world::MapObjectKind::assembler, world::Rarity::super, {600, 512}, 8);
  require(fixture.guests.pickup(fixture.account, "batch", 77, 7, 10).committed,
          "Cannot seed Super Assembler batch");
  fixture.enter();
  Client observer(fixture.sessions);
  observer.hello(fixture.guests.identify("").token);
  observer.send(request(1, cc::ready, {1}));
  fixture.advance();
  observer.tick();
  // Recipe 8 produces 15 Rocks per operation. The total exceeds the 128-entry outbox.
  const auto batch = request(2, cc::assemble, {8, 7, 10});
  fixture.client.send(batch);
  fixture.client.send(batch);
  const auto notice = craft_notice(3, 7, {0x2b, 0xff, 0xa3});
  std::size_t own{}, remote{};
  for (int tick = 0; tick < 6; ++tick) {
    fixture.advance();
    observer.tick();
    own += fixture.client.snapshot_command_count(notice);
    remote += observer.snapshot_command_count(notice);
  }
  require(own == 150 && remote == 150,
          "Every Super output must reach both clients once across multiple snapshots");
}

void square_announcement(const std::filesystem::path& path) {
  Fixture fixture(path, "ocean");
  fixture.world.spawn_npc(world::MapObjectKind::oracle, world::Rarity::common, {600, 512});
  require(fixture.guests.pickup(fixture.account, "squares", 4, 1, 5).committed,
          "Cannot seed Oracle Squares");
  fixture.enter();
  const auto craft = request(2, cc::oracle_craft, descriptor(4, 1));
  fixture.client.send(craft);
  fixture.advance();
  const auto notice = craft_notice(4, 2, {0x4d, 0x52, 0xe3});
  require(fixture.client.has_snapshot_command(notice),
          "An Uncommon to Rare Square craft must announce the resulting rarity");
  fixture.client.send(craft);
  fixture.advance();
  require(!fixture.client.has_snapshot_command(notice),
          "A repeated craft request must not announce twice");
}

void forge_requests(const std::filesystem::path& path) {
  Fixture fixture(path, "jungle");
  const double titan_radius = world::map_object_definition(world::MapObjectKind::titan).radius;
  // Leave room for entry while keeping the flower within 200 units of Titan's edge.
  fixture.world.spawn_npc(world::MapObjectKind::titan, world::Rarity::unique,
                          {512 + titan_radius + 100, 512});
  require(fixture.guests.pickup(fixture.account, "supers", 5, 7, 5).committed,
          "Cannot seed Titan session");
  fixture.enter();
  require(fixture.world.nearby_npc(fixture.client.session.account(),
                                  world::MapObjectKind::titan).has_value(),
          "Titan fixture must enter within forge interaction range");
  fixture.client.send(request(2, 59, descriptor(5, 7)));
  fixture.client.send(request(2, 59, descriptor(5, 7)));
  fixture.clock.advance(5001);
  fixture.advance();
  require(count(fixture.guests, fixture.account, 5, 9) == 1 &&
              count(fixture.guests, fixture.account, 5, 7) == 0 &&
              fixture.client.has_snapshot_command(craft_notice(5, 9, {0x55, 0x55, 0x55})),
          "Delayed native Titan command must forge once after its anti-ping delay");
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open Titan fixture");
  const auto promoted = sqlite3_exec(db, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
  sqlite3_close(db);
  require(promoted == SQLITE_OK, "Cannot promote Titan fixture administrator");
  const auto unique = fixture.guests.public_uniques().front();
  const auto catalog = world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) +
                                                 "/data/catalog/catalog.json");
  const auto edit = net::handle_admin_request(
      "PATCH", "/world/admin/unique", "Bearer " + fixture.account, "application/json",
      R"({"type":5,"version":"1","remainingSeconds":60,"readyAtMs":)" +
          std::to_string(unique.ready_at_ms) + "}",
      fixture.guests, fixture.sessions, catalog, {});
  require(edit.status == 200, "Administrator must be able to change a live forge deadline");
  fixture.advance();
  const auto updated = wire::unique_cooldowns_delta(
      app::region_handle, std::array{wire::UniqueCooldown{5, 1066}});
  require(fixture.client.has_snapshot_command(updated),
          "The next native snapshot must publish the edited cooldown to connected players");
  require(fixture.guests.pickup(fixture.account, "cancel-supers", 6, 7, 5).committed,
          "Cannot seed cancelled Titan attempt");
  fixture.client.send(request(3, 59, descriptor(6, 7)));
  fixture.move({3000, 3000});
  fixture.clock.advance(5001);
  fixture.advance();
  require(count(fixture.guests, fixture.account, 6, 9) == 0 &&
              count(fixture.guests, fixture.account, 6, 7) == 5 &&
              !fixture.client.has_snapshot_command(craft_notice(6, 9, {0x55, 0x55, 0x55})),
          "Moving out of range during the anti-ping delay must cancel without spending");
  fixture.move({512, 512});
  require(fixture.world.nearby_npc(fixture.client.session.account(),
                                  world::MapObjectKind::titan).has_value(),
          "Titan fixture must return within range before testing leave cancellation");
  fixture.client.send(request(4, 59, descriptor(6, 7)));
  fixture.client.send(request(5, cc::leave_run));
  fixture.clock.advance(5001);
  fixture.advance();
  require(count(fixture.guests, fixture.account, 6, 9) == 0 &&
              count(fixture.guests, fixture.account, 6, 7) == 5,
          "Leaving the run must cancel its pending forge");
}

void native_npc_projection() {
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  world::WorldInstance world(core::WorldInstanceId(502), map("desert"), 1, catalog);
  const auto trader = world.spawn_npc(world::MapObjectKind::trader, world::Rarity::common,
                                     {600, 512});
  world.enqueue_loadout(core::AccountId(1), {});
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(.01);
  const auto* player = world.players().find_account(core::AccountId(1));
  require(player != nullptr, "NPC projection fixture did not create a player");
  app::LogicalSession state;
  state.playing = true;
  state.world = &world;
  state.account = player->account;
  state.life = player->life;
  state.body = player->body;
  state.hide_other_petals = true;
  const std::array<wire::UniqueCooldown, 1> cooldowns{{{3, 99999}}};
  state.unique_cooldowns = std::make_shared<const Bytes>(
      wire::unique_cooldowns_delta(app::region_handle, cooldowns));
  app::PhaseDurations phases;
  app::PublishViews initial_views(world);
  const auto baseline = app::world_baseline_records(state, phases, true, initial_views);
  const auto contains = [](const auto& records, const Bytes& record) {
    return std::ranges::find(records, record) != records.end();
  };
  const auto trader_handle = state.wire_handles.at(trader);
  wire::Equipment expected{};
  for (std::size_t rarity = 0; rarity < 8; ++rarity)
    expected[rarity] = {74, static_cast<std::uint8_t>(rarity)};
  require(contains(baseline, wire::equipment_delta(trader_handle, expected)),
          "Trader must project all eight native Coin equipment descriptors");
  std::size_t petals{};
  for (const auto& [id, entity] : state.last_entities) {
    if (entity.projectile_source != trader || entity.kind != world::EntityKind::petal) continue;
    ++petals;
    require(contains(baseline,
                     wire::petal_owner_delta(state.wire_handles.at(id), trader_handle)),
            "NPC orbiting petals must link to their native flower, even when other petals are hidden");
  }
  require(petals == 8, "Trader must project eight orbiting Coin entities");
  const auto effects = world.view(player->body)->effect_flags;
  require(contains(baseline, wire::npc_interaction_delta(
                                state.entity_handle, effects | wire::npc_interaction::trader)) &&
              contains(baseline, *state.unique_cooldowns),
          "A baseline must enable the nearby native NPC menu and publish Unique deadlines");
  app::PublishViews unchanged_views(world);
  std::vector<Bytes> commands;
  const auto unchanged = app::world_delta_records(state, phases, unchanged_views, commands);
  require(!contains(unchanged, *state.unique_cooldowns) &&
              !contains(unchanged, wire::equipment_delta(trader_handle, expected)),
          "Unchanged equipment and global forge deadlines must not be resent every tick");
  world.bodies().find(player->body)->position = {3000, 3000};
  world.step(.01);
  app::PublishViews distant_views(world);
  const auto distant = app::world_delta_records(state, phases, distant_views, commands);
  require(contains(distant, wire::npc_interaction_delta(
                               state.entity_handle, world.view(player->body)->effect_flags)),
          "Leaving interaction range must clear the original native NPC panel flags");
  world.bodies().find(player->body)->position = world.bodies().find(trader)->position +
                                               core::Vec2{100, 0};
  world.step(.01);
  app::PublishViews rebuilt_views(world);
  const auto rebuilt = app::world_baseline_records(state, phases, true, rebuilt_views);
  require(contains(rebuilt, *state.unique_cooldowns) &&
              contains(rebuilt, wire::npc_interaction_delta(
                                    state.entity_handle, world.view(player->body)->effect_flags |
                                                             wire::npc_interaction::trader)),
          "A rebuilt native view must restore both the NPC panel and global forge deadlines");

  const auto beetle = world.spawn_mob_from_catalog(
      world::Mob::beetle_hel, world::Rarity::common,
      world.bodies().find(player->body)->position + core::Vec2{300, 0});
  world.profile(beetle)->status.shock_until = 100;
  app::PublishViews beetle_views(world);
  (void)app::world_delta_records(state, phases, beetle_views, commands);
  require(commands.empty(), "A newly visible Beetle must initialize directly at its position");
  const auto beetle_handle = state.wire_handles.at(beetle);
  world.bodies().find(beetle)->position += core::Vec2{100, 100};
  ++world.profile(beetle)->teleport_revision;
  world.step(.05);
  world.step(.05);
  app::PublishViews teleport_views(world);
  const auto teleported = app::world_delta_records(state, phases, teleport_views, commands);
  wire::BasicEntity landing;
  landing.handle = beetle_handle;
  landing.x = static_cast<float>(world.bodies().find(beetle)->position.x);
  landing.y = static_cast<float>(world.bodies().find(beetle)->position.y);
  landing.angle = app::wire_angle(*world.view(beetle));
  require(contains(teleported, wire::position_delta(landing)) &&
              commands == std::vector<Bytes>{wire::snap_transform_command(beetle_handle)},
          "A teleport between publications must pair its coordinates and native snap command");
  commands.clear();
  app::PublishViews after_teleport_views(world);
  (void)app::world_delta_records(state, phases, after_teleport_views, commands);
  require(commands.empty(), "An unchanged teleport revision must not keep snapping ordinary motion");
  ++world.profile(beetle)->teleport_revision;
  app::PublishViews repeated_landing_views(world);
  const auto repeated_landing = app::world_delta_records(
      state, phases, repeated_landing_views, commands);
  require(contains(repeated_landing, wire::position_delta(landing)) &&
              commands == std::vector<Bytes>{wire::snap_transform_command(beetle_handle)},
          "A teleport returning to the last published point must still pair a position with its snap");
}

void cross_map_announcement(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(503), map("garden"), 1, catalog);
  app::WorldRouter router(garden, catalog, 1);
  router.register_map(std::make_shared<world::GardenMap>(map("desert")));
  auto* desert = router.admin_world("desert");
  app::Sessions sessions(guests, &garden, "chat-session", &router);
  Client client(sessions);
  client.hello(guests.identify("").token);
  client.send(request(1, cc::ready, {1}));
  garden.enqueue_level(client.session.account(), 75);
  router.step(.05);
  client.tick();
  desert->spawn_mob_from_catalog(world::Mob::ant_baby, world::Rarity::eternal, {2048, 2048});
  const std::array<wire::ChatArgument, 2> args{
      wire::ChatMob{world::client_mob(world::Mob::ant_baby), 8}, ""};
  const wire::ChatColor eternal{0xee, 0xee, 0xee};
  const auto remote = wire::localized_notice("Chat/MobSpawnedSomewhere", args, eternal);
  client.tick();
  require(client.has_snapshot_command(remote) &&
              !client.has_snapshot_command(wire::localized_notice("Chat/MobSpawnedHere", args, eternal)),
          "A player on another map must only receive the somewhere variant");
  client.tick();
  require(!client.has_snapshot_command(remote), "Cross-map notices must drain exactly once");
}

void native_npc_chat(const std::filesystem::path& path) {
  Fixture fixture(path, "ocean");
  const auto oracle = fixture.world.spawn_npc(world::MapObjectKind::oracle, world::Rarity::common,
                                             {600, 512});
  fixture.enter();
  fixture.world.profile(oracle)->npc_next_chat = fixture.world.elapsed();
  fixture.advance();
  const auto line = std::ranges::find_if(fixture.world.events(), [oracle](const auto& event) {
    return event.template is<world::event::NpcChat>() && event.entity == oracle;
  });
  require(line != fixture.world.events().end(), "Nearby Oracle must emit a canonical chat event");
  const auto& chat = *line->get<world::event::NpcChat>();
  require(chat.topic == world::event::NpcChat::Topic::oracle_idle, "Unexpected Oracle dialogue");
  const auto prefix = wire::Writer{}.varuint(sc::chat).u8(0).varuint(0).varuint(1)
      .varuint(614).varuint(1).varuint(7).varuint(chat.line)
      .varuint(1).varuint(64).bytes;
  require(fixture.client.has_snapshot_command(prefix),
          "Localized NPC chat must reach the original snapshot command stream");
  fixture.client.tick();
  require(!fixture.client.has_snapshot_command(prefix),
          "The event cursor must suppress repeated NPC speech on subsequent publications");
}
}  // namespace

int main(int argc, char** argv) {
  frozen_publication = argc == 2 && std::string_view(argv[1]) == "--frozen";
  try {
    TemporaryDirectory temporary;
    trader_requests(temporary.path / "trader.sqlite");
    native_profile_fields(temporary.path / "oracle.sqlite");
    absorption_requests(temporary.path / "crystal.sqlite");
    assembler_requests(temporary.path / "assembler.sqlite");
    batch_announcements(temporary.path / "batch.sqlite");
    square_announcement(temporary.path / "square.sqlite");
    forge_requests(temporary.path / "titan.sqlite");
    cross_map_announcement(temporary.path / "cross-map.sqlite");
    native_npc_projection();
    native_npc_chat(temporary.path / "chat.sqlite");
    std::cout << "Native NPC request proximity, lifecycle, batching and profile timers passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
