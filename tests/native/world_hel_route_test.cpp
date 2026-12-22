#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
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

void lifecycle_and_restart(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto caster_token = guests.identify("").token;
  const auto target_token = guests.identify("").token;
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
    require(hel->map().map_id() == "hel" && fixture.router.hel_until(account) == 0 &&
                guests.hel_until(target_token) == 0 && !fixture.router.hel_locked(account),
            "Mark must transfer and revive in Hel without persisting confinement");
    const auto* revived = hel->players().find_account(account);
    require(revived->phase == sim::PlayerPhase::alive && revived->life != old_life &&
                hel->profile(revived->body)->health == hel->profile(revived->body)->max_health &&
                fixture.garden.players().find_account(account)->phase == sim::PlayerPhase::departed,
            "Cross-map Mark lost full revival or left duplicate source authority");
    target.tick();
    require(target.session.active_world() == hel, "Native session did not follow the Mark transfer");
    projection.world = hel;
    const auto profile = app::stored_profile(guests, projection, *hel->catalog(), &fixture.router);
    require(!profile.hel_until && profile.selected_main_map == 4 &&
                (profile.visited_main_maps & 17u) == 17u,
            "Mark must unlock native Hel access without publishing a lock timer");
    require(guests.world_progress(target_token)->selected_map == "hel" &&
                guests.world_progress(target_token)->map_id == "hel",
            "Mark did not atomically save Hel as home and current main map");

    Client replacement(fixture.sessions, target_token);
    require(replacement.session.active_world()->map().map_id() == "hel" &&
                !fixture.router.hel_locked(account) && fixture.router.select_start_map(account, "garden") &&
                fixture.router.world_for(account)->map().map_id() == "garden",
            "Reconnect or home selection retained the removed Hel confinement");
  }
  {
    store::Guests reopened(path);
    Fixture restarted(reopened);
    Client target(restarted.sessions, target_token);
    const auto account = target.session.account();
    require(target.session.active_world()->map().map_id() == "hel" &&
                restarted.router.hel_until(account) == 0 && !restarted.router.hel_locked(account) &&
                restarted.router.select_start_map(account, "garden") &&
                restarted.router.world_for(account)->map().map_id() == "garden",
            "Restart restored obsolete confinement or prevented leaving Hel");
    const auto visited = reopened.visited_maps(target_token);
    require(std::count(visited.begin(), visited.end(), "hel") == 1,
            "Hel discovery was lost or duplicated after restart");
  }
}

void failed_commit_retries(const std::filesystem::path& path) {
  store::Guests guests(path);
  Fixture fixture(guests);
  const auto caster_token = guests.identify("").token, token = guests.identify("").token;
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
  require(guests.hel_until(token) == 0 && !fixture.router.hel_locked(account) &&
              fixture.router.world_for(account)->map().map_id() == "hel",
          "A failed persistence attempt lost the completed, unconfined Mark instead of retrying");
}

void migration_clears_legacy_confinement(const std::filesystem::path& path) {
  std::string token;
  {
    store::Guests guests(path);
    token = guests.identify("").token;
    guests.mark_in_hel(token, 1800000300);
    require(guests.hel_until(token) == 1800000300,
            "Cannot prepare a legacy persisted confinement deadline");
  }
  execute_sql(path, "DELETE FROM schema_migrations WHERE version=36; PRAGMA user_version=35;");
  {
    store::Guests migrated(path);
    require(migrated.hel_until(token) == 0,
            "Schema migration retained a legacy Mark confinement deadline");
  }
}

}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    lifecycle_and_restart(temporary.path / "lifecycle.sqlite");
    failed_commit_retries(temporary.path / "rollback.sqlite");
    migration_clears_legacy_confinement(temporary.path / "legacy.sqlite");
    std::cout << "Hel routing, unconfined Mark, legacy cleanup and restart checks passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
