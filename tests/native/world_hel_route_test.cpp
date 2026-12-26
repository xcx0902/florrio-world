#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "net/admin_routes.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"

#include <sqlite3.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace {
using namespace florr;
namespace command = wire::protocol::client_command;

void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("florr-hel-route-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directories(path); }
  ~TemporaryDirectory() { std::filesystem::remove_all(path); }
};

world::GardenMap map(const std::string& name) {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name +
      R"(","source":{"sha256":"hel-route"},"grid":{"width":100,"height":100,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                      "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]})");
}

struct Client {
  app::Sessions& owner;
  app::Session session;
  wire::Codec codec;
  std::uint32_t sequence{};
  explicit Client(app::Sessions& sessions, const std::string& token)
      : owner(sessions), session(sessions) {
    send(wire::Writer{}.u8(wire::protocol::transport::guest_hello)
             .cstring(wire::identity_build).cstring(token).cstring(wire::identity_build).bytes);
  }
  void consume(const app::Result& result) {
    require(!result.close, "Hel native client was rejected");
    for (const auto& frame : result.frames) (void)codec.decode_server(frame);
  }
  void send(const app::Bytes& plain) { consume(session.receive(codec.encode_client(plain))); }
  void request(std::uint32_t id, const app::Bytes& payload = {}) {
    auto body = wire::Writer{}.varuint(++sequence).varuint(id).append(payload).bytes;
    wire::transform_reliable_body(body);
    send(wire::Writer{}.u8(wire::protocol::transport::client_reliable)
             .varuint(0).append(body).bytes);
  }
  void tick() {
    app::Publication item{&session};
    owner.publish({&item, 1});
    if (item.error) std::rethrow_exception(item.error);
    consume(item.result);
    const auto state = core::parse_json(session.diagnostic());
    send(wire::Writer{}.u8(wire::protocol::transport::client_world_receipt).varuint(0)
             .varuint(static_cast<std::uint32_t>(state.at("tick").as_integer())).bytes);
  }
};

struct Fixture {
  std::shared_ptr<const world::WorldCatalog> catalog = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  core::ManualWallClock clock{1800000000000};
  world::WorldInstance garden{core::WorldInstanceId(100), map("garden"), 17, catalog};
  app::WorldRouter router{garden, catalog, 1};
  app::Sessions sessions;
  explicit Fixture(store::Guests& guests) : sessions(guests, &garden, "hel-route", &router, {}, &clock) {
    router.register_map(std::make_shared<world::GardenMap>(map("garden")));
    router.register_map(std::make_shared<world::GardenMap>(map("hel")));
    garden.enqueue_fixture("empty");
  }
  void ready(Client& client) {
    client.request(command::ready, {1});
    router.step(.05);
    client.tick();
  }
  core::LifeId begin_mark(Client& caster, Client& target, world::Rarity rarity) {
    auto* source = router.world_for(target.session.account());
    if (router.world_for(caster.session.account()) != source) {
      const auto* player = router.world_for(caster.session.account())->players().find_account(caster.session.account());
      const auto result = router.transfer(player->account, player->controller, player->life,
                                           source->map().map_id(), "");
      require(result.committed(), "Cannot move Mark caster to the target map");
      caster.tick();
    }
    router.confirm_projection(target.session.account(), *source);
    router.confirm_projection(caster.session.account(), *source);
    world::Loadout petals{};
    petals[0] = {world::Petal::mark, rarity};
    source->enqueue_loadout(caster.session.account(), petals);
    source->enqueue_loadout(target.session.account(), {});
    router.step(.05);
    const auto* casting = source->players().find_account(caster.session.account());
    const auto* corpse = source->players().find_account(target.session.account());
    const auto life = corpse->life;
    source->bodies().find(corpse->body)->position =
        source->bodies().find(casting->body)->position + core::Vec2{80, 0};
    source->enqueue_kill(life);
    router.step(.05);
    return life;
  }
  void finish_mark(core::AccountId account, core::LifeId old_life) {
    for (unsigned step = 0; step < 180; ++step) {
      router.step(.05);
      const auto* player = router.world_for(account)->players().find_account(account);
      if (player && player->life != old_life && player->phase == sim::PlayerPhase::alive) return;
    }
    throw std::runtime_error("Mark did not move/revive the target");
  }
};

void execute_sql(const std::filesystem::path& path, const char* sql) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open Mark failure fixture");
  const auto result = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
  sqlite3_close(db);
  require(result == SQLITE_OK, "Cannot install Mark failure fixture");
}

void set_cancel_confinement(store::Guests& guests, Fixture& fixture,
                           const std::string& actor, bool cancel) {
  const auto settings = guests.world_settings();
  const auto body = "{\"version\":" + core::quote_json(std::to_string(settings.version)) +
                    ",\"allowGuests\":true,\"baseDropMultiplier\":1,\"cancelMarkConfinement\":" +
                    (cancel ? "true}" : "false}");
  const auto result = net::handle_admin_request(
      "PUT", "/world/admin/settings", "Bearer " + actor, "application/json", body,
      guests, fixture.sessions, *fixture.catalog, {});
  require(result.status == 200, "Cannot update Mark confinement through the admin API");
  require(guests.world_settings().cancel_mark_confinement == cancel,
          "Admin Mark confinement setting was not persisted");
}

void lifecycle_and_restart(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto caster_token = guests.identify("").token;
  const auto target_token = guests.identify("").token;
  double deadline{};
  {
    Fixture fixture(guests);
    Client caster(fixture.sessions, caster_token), target(fixture.sessions, target_token);
    fixture.ready(caster);
    fixture.ready(target);
    const auto account = target.session.account();
    app::LogicalSession projection;
    projection.identity = target_token;
    projection.account = account;
    projection.world = &fixture.garden;
    require(!app::stored_profile(guests, projection, *fixture.garden.catalog(), &fixture.router).hel_until,
            "New account was already confined");
    const auto old_life = fixture.begin_mark(caster, target, world::Rarity::super);
    fixture.finish_mark(account, old_life);
    auto* hel = fixture.router.world_for(account);
    deadline = 1800000300;
    require(hel->map().map_id() == "hel" && fixture.router.hel_until(account) == deadline &&
                guests.hel_until(target_token) == deadline && fixture.router.hel_locked(account),
            "Super Mark did not transfer and persist a five-minute deadline");
    const auto* revived = hel->players().find_account(account);
    require(revived->phase == sim::PlayerPhase::alive && revived->life != old_life &&
                hel->profile(revived->body)->health == hel->profile(revived->body)->max_health &&
                fixture.garden.players().find_account(account)->phase == sim::PlayerPhase::departed,
            "Cross-map Mark lost full revival or left duplicate source authority");
    target.tick();
    require(target.session.active_world() == hel, "Native session did not follow the Mark transfer");
    projection.world = hel;
    const auto profile = app::stored_profile(guests, projection, *hel->catalog(), &fixture.router);
    require(profile.hel_until == deadline && profile.selected_main_map == 4 &&
                (profile.visited_main_maps & 17u) == 17u,
            "Cached profile did not unlock native Hel access and publish its lock timer");
    require(guests.world_progress(target_token)->selected_map == "hel" &&
                guests.world_progress(target_token)->map_id == "hel",
            "Mark did not atomically save home and current main map");
    const auto rejected = fixture.router.transfer(account, revived->controller, revived->life,
                                                    "garden", "", "confined");
    require(!rejected.committed() && rejected.reason == app::TransferReason::hel_locked &&
                !fixture.router.select_start_map(account, "garden"),
            "A confined flower escaped through transfer or home selection");
    target.request(command::leave_run);
    fixture.router.step(.05);
    target.tick();
    target.request(command::select_map, {0});
    require(fixture.router.selected_map(account) == "hel", "Native map request bypassed confinement");
    fixture.ready(target);
    hel->enqueue_kill(hel->players().find_account(account)->life);
    fixture.router.step(.05);
    target.tick();
    target.request(command::continue_after_death);
    fixture.router.step(.05);
    target.tick();
    fixture.ready(target);
    require(fixture.router.world_for(account) == hel && guests.hel_until(target_token) == deadline,
            "Death, Continue or Abandon cleared Hel confinement");

    fixture.clock.advance(100000);
    auto life = fixture.begin_mark(caster, target, world::Rarity::eternal);
    fixture.finish_mark(account, life);
    require(guests.hel_until(target_token) == 1800003700,
            "Eternal Mark in Hel did not reset the deadline to one hour");
    target.tick();
    fixture.clock.advance(1000);
    life = fixture.begin_mark(caster, target, world::Rarity::super);
    fixture.finish_mark(account, life);
    deadline = 1800000401;
    require(guests.hel_until(target_token) == deadline,
            "A new Mark must reset, rather than extend/max, the confinement timer");
    Client replacement(fixture.sessions, target_token);
    require(replacement.session.active_world() == hel && fixture.router.hel_locked(account) &&
                !fixture.router.select_start_map(account, "garden"),
            "Refreshing the document escaped Hel");
  }
  {
    store::Guests reopened(path);
    Fixture restarted(reopened);
    Client target(restarted.sessions, target_token);
    const auto account = target.session.account();
    require(target.session.active_world()->map().map_id() == "hel" &&
                restarted.router.hel_until(account) == deadline && restarted.router.hel_locked(account),
            "A new process/router failed to restore the absolute Mark deadline");
    restarted.clock.advance(static_cast<std::int64_t>((deadline - 1800000000) * 1000) - 1);
    require(restarted.router.hel_locked(account) &&
                !restarted.router.select_start_map(account, "garden"),
            "Confinement expired before its exact wall-clock boundary");
    restarted.clock.advance(1);
    require(!restarted.router.hel_locked(account) && restarted.router.select_start_map(account, "garden") &&
                restarted.router.select_start_map(account, "hel"),
            "Expiry did not allow escape and permanent direct Hel access");
    const auto visited = reopened.visited_maps(target_token);
    require(std::count(visited.begin(), visited.end(), "hel") == 1,
            "Hel discovery was lost or duplicated after restart/expiry");
  }
}

void failed_commit_retries(const std::filesystem::path& path, bool cancel = false) {
  store::Guests guests(path);
  Fixture fixture(guests);
  const auto caster_token = guests.identify("").token, token = guests.identify("").token;
  if (cancel) {
    execute_sql(path, "UPDATE guests SET is_admin=1;");
    set_cancel_confinement(guests, fixture, caster_token, true);
  }
  Client caster(fixture.sessions, caster_token), target(fixture.sessions, token);
  fixture.ready(caster);
  fixture.ready(target);
  execute_sql(path, "CREATE TRIGGER fail_mark BEFORE UPDATE OF version ON profiles "
                    "BEGIN SELECT RAISE(ABORT,'mark failed'); END;");
  const auto account = target.session.account();
  const auto life = fixture.begin_mark(caster, target, world::Rarity::unique);
  const auto version = guests.profile_version(token);
  for (unsigned step = 0; step < 100; ++step) fixture.router.step(.05);
  const auto visited = guests.visited_maps(token);
  require(fixture.router.world_for(account) == &fixture.garden && !fixture.router.hel_locked(account) &&
              guests.hel_until(token) == 0 && guests.profile_version(token) == version &&
              std::find(visited.begin(), visited.end(), "hel") == visited.end(),
          "Failed Mark commit moved the flower or partially saved unlock/deadline/version");
  execute_sql(path, "DROP TRIGGER fail_mark;");
  fixture.finish_mark(account, life);
  require(guests.hel_until(token) == (cancel ? 0 : 1800003600) &&
              fixture.router.hel_locked(account) == !cancel &&
              fixture.router.world_for(account)->map().map_id() == "hel",
          "A failed persistence attempt lost the completed Mark instead of retrying");
}

void global_confinement_setting(const std::filesystem::path& path) {
  std::string caster_token, target_token;
  {
    store::Guests guests(path);
    require(!guests.world_settings().cancel_mark_confinement,
            "New worlds must use the original Mark confinement rules");
    caster_token = guests.identify("").token;
    target_token = guests.identify("").token;
    execute_sql(path, "UPDATE guests SET is_admin=1;");
    Fixture fixture(guests);
    Client caster(fixture.sessions, caster_token), target(fixture.sessions, target_token);
    fixture.ready(caster);
    fixture.ready(target);
    const auto account = target.session.account();
    auto life = fixture.begin_mark(caster, target, world::Rarity::super);
    fixture.finish_mark(account, life);
    target.tick();
    app::LogicalSession projection;
    projection.identity = target_token;
    projection.account = account;
    projection.world = fixture.router.world_for(account);
    require(app::stored_profile(guests, projection, *fixture.catalog, &fixture.router)
                .hel_until.has_value(),
            "Default Mark must publish a native confinement timer");
    const auto version = guests.profile_version(target_token);
    set_cancel_confinement(guests, fixture, caster_token, true);
    require(guests.hel_until(target_token) == 0 && fixture.router.hel_until(account) == 0 &&
                !fixture.router.hel_locked(account) &&
                guests.profile_version(target_token) == version + 1 &&
                !app::stored_profile(guests, projection, *fixture.catalog, &fixture.router).hel_until,
            "Cancelling confinement must immediately clear saved/runtime/native countdowns");
    life = fixture.begin_mark(caster, target, world::Rarity::eternal);
    fixture.finish_mark(account, life);
    target.tick();
    require(guests.hel_until(target_token) == 0 && !fixture.router.hel_locked(account),
            "Mark must still revive in Hel without confinement while cancellation is enabled");
  }
  {
    store::Guests reopened(path);
    require(reopened.world_settings().cancel_mark_confinement,
            "Mark cancellation setting must survive restart");
    Fixture fixture(reopened);
    Client caster(fixture.sessions, caster_token), target(fixture.sessions, target_token);
    fixture.ready(caster);
    fixture.ready(target);
    const auto account = target.session.account();
    auto life = fixture.begin_mark(caster, target, world::Rarity::unique);
    fixture.finish_mark(account, life);
    target.tick();
    require(reopened.hel_until(target_token) == 0 && !fixture.router.hel_locked(account),
            "Restart must apply cancellation to new Unique Marks");
    set_cancel_confinement(reopened, fixture, caster_token, false);
    require(!fixture.router.hel_locked(account),
            "Restoring default rules must not resurrect an old confinement deadline");
    life = fixture.begin_mark(caster, target, world::Rarity::unique);
    fixture.finish_mark(account, life);
    target.tick();
    require(reopened.hel_until(target_token) == 1800003600 && fixture.router.hel_locked(account) &&
                !fixture.router.select_start_map(account, "garden"),
            "Disabling cancellation must restore the inherited one-hour Unique confinement");
    set_cancel_confinement(reopened, fixture, caster_token, true);
    require(fixture.router.select_start_map(account, "garden"),
            "Cancelling active confinement must immediately allow selecting another map");
  }
}

void migration_preserves_confinement(const std::filesystem::path& directory) {
  for (const auto schema : {35, 36}) {
    const auto path = directory / ("schema-" + std::to_string(schema) + ".sqlite");
    std::string token;
    {
      store::Guests guests(path);
      token = guests.identify("").token;
      guests.mark_in_hel(token, 1800000300);
    }
    const auto sql = "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
                     "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
                     "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
                     "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
                     "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
                     "ALTER TABLE shop_rotation DROP COLUMN refreshed_at;"
                     "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
                     "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
                     "DELETE FROM schema_migrations WHERE version>" + std::to_string(schema) +
                     "; PRAGMA user_version=" + std::to_string(schema) + ";";
    execute_sql(path, sql.c_str());
    for (unsigned attempt = 0; attempt < 2; ++attempt) {
      store::Guests migrated(path);
      require(!migrated.world_settings().cancel_mark_confinement &&
                  migrated.hel_until(token) == 1800000300,
              "Upgrading schema 35/36 must preserve active deadlines and default to confinement");
    }
  }
}

void unavailable_hel_stays_confined() {
  auto catalog = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(200), map("garden"), 17, catalog);
  app::WorldRouter router(garden, catalog, 1);
  core::ManualWallClock clock{1800000000000};
  router.set_mark_handler({}, &clock);
  const core::AccountId account(1);
  router.restore_hel_until(account, 1800000300);
  bool rejected{};
  try { router.reset_document(account, "garden"); }
  catch (const std::runtime_error&) { rejected = true; }
  require(rejected && router.hel_locked(account) && !router.select_start_map(account, "garden"),
          "An unavailable Hel map must not let a confined account start in Garden");
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    lifecycle_and_restart(temporary.path / "lifecycle.sqlite");
    failed_commit_retries(temporary.path / "rollback.sqlite");
    failed_commit_retries(temporary.path / "unconfined-rollback.sqlite", true);
    global_confinement_setting(temporary.path / "settings.sqlite");
    migration_preserves_confinement(temporary.path);
    unavailable_hel_stays_confined();
    std::cout << "Hel routing, native home profile, confinement, rollback and restart checks passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
