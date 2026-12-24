#include "app/session.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "net/admin_routes.hpp"
#include "wire/combat_projection.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"
#include "wire/projection.hpp"
#include "wire/pyramid_projection.hpp"
#include "wire/requests.hpp"

#include <sqlite3.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace app = florr::app;
namespace core = florr::core;
namespace wire = florr::wire;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
namespace entity_field = wire::protocol::entity_field;
namespace entity_component = wire::protocol::entity_component;
namespace entity_header = wire::protocol::entity_header;
namespace tags = wire::protocol::tags;
namespace world = florr::world;
bool frozen_publication{};
void check(bool value, const char* message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}
void database_sql(const std::filesystem::path& path, const char* sql) {
  sqlite3* database{};
  check(sqlite3_open(path.string().c_str(), &database) == SQLITE_OK, "Cannot open failure fixture");
  const auto result = sqlite3_exec(database, sql, nullptr, nullptr, nullptr);
  sqlite3_close(database);
  check(result == SQLITE_OK, "Cannot configure database failure fixture");
}
app::Bytes request(std::uint32_t sequence, std::uint32_t command, const app::Bytes& payload = {}) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  for (std::size_t i = 0; i < body.size(); ++i) {
    body[i] ^= wire::reliable_payload_key[i & 255];
  }
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
}
struct Client {
  app::Sessions& owner;
  app::Session session;
  wire::Codec codec;
  std::string connection_token;
  std::vector<app::Bytes> decoded;
  explicit Client(app::Sessions& sessions) : owner(sessions), session(sessions) {}
  void consume(const app::Result& result) {
    check(!result.close, "Native protocol client was rejected");
    decoded.clear();
    for (const auto& frame : result.frames) decoded.push_back(codec.decode_server(frame));
  }
  void send(const app::Bytes& plain) {
    consume(session.receive(codec.encode_client(plain)));
  }
  void hello(const std::string& token) {
    send(wire::Writer{}
             .u8(transport::guest_hello)
             .cstring(wire::identity_build)
             .cstring(token)
             .cstring(wire::identity_build)
             .bytes);
    check(decoded.size() == 3, "Native hello did not return a resume token");
    wire::Reader connection(decoded.back());
    check(connection.u8() == transport::connection_token,
          "Native hello changed its resume token opcode");
    connection_token = connection.cstring(128);
  }
  void tick() {
    app::Publication item{&session};
    owner.publish({&item, 1}, {frozen_publication, {}});
    if (item.error) std::rethrow_exception(item.error);
    consume(item.result);
  }
  bool contains_record(const app::Bytes& record) const {
    return std::any_of(decoded.begin(), decoded.end(), [&](const auto& frame) {
      return !frame.empty() && frame.front() == transport::world_snapshot &&
          std::search(frame.begin(), frame.end(), record.begin(), record.end()) != frame.end();
    });
  }
  void receipt(std::uint32_t tick) {
    send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(tick).bytes);
  }
  core::JsonValue state() const { return core::parse_json(session.diagnostic()); }
};

void checkpoint_and_document_reentry(florr::store::Guests& guests,
                                     const std::shared_ptr<world::WorldCatalog>& catalog) {
  const auto map = [](std::string name) {
    return world::GardenMap::load_from_text(
        R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
        "source":{"sha256":"lifecycle"},"grid":{"width":8,"height":8,"tileWidth":512},
        "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "spawn":[256,256],"collision":[],"spawnAreas":[],
        "checkpoints":[
          {"id":"low","x":768,"y":768,"width":512,"height":512,"center":[1024,1024],"level":1,
           "shape":{"kind":"rectangle","points":[[768,768],[1280,768],[1280,1280],[768,1280]]}},
          {"id":"high","x":1792,"y":768,"width":512,"height":512,"center":[2048,1024],"level":4,
           "shape":{"kind":"rectangle","points":[[1792,768],[2304,768],[2304,1280],[1792,1280]]}}
        ],
        "warps":[{"id":"entrance","name":"entrance","kind":"warp_destination","x":3072,"y":3072,
                  "shape":{"kind":"point","points":[[3072,3072]]}}],
        "respawnAreas":[]})");
  };
  world::WorldInstance garden(core::WorldInstanceId(100), map("garden"), 1, catalog);
  app::WorldRouter router(garden, catalog, 1);
  router.register_map(std::make_shared<world::GardenMap>(map("garden")));
  router.register_map(std::make_shared<world::GardenMap>(map("desert")));
  router.register_map(std::make_shared<world::GardenMap>(map("ant_hell")));
  app::Sessions sessions(guests, &garden, "reentry-test", &router);
  const auto token = guests.identify("").token;
  Client client(sessions);
  client.hello(token);
  const auto account = client.session.account();
  const auto advance = [&](Client& current) {
    router.step(.05);
    current.tick();
    current.receipt(static_cast<std::uint32_t>(current.state().at("tick").as_integer()));
  };
  const auto position = [&] {
    const auto* instance = router.world_for(account);
    const auto* player = instance->players().find_account(account);
    return std::as_const(*instance).bodies().find(player->body)->position;
  };
  const auto visit = [&](core::Vec2 point) {
    auto* instance = router.world_for(account);
    instance->bodies().find(instance->players().find_account(account)->body)->position = point;
    advance(client);
  };
  client.send(request(1, client_command::ready, {1}));
  advance(client);
  visit({2048, 1024});
  visit({1024, 1024});
  check(garden.checkpoint_progress(account)->checkpoint_id == "high",
        "A lower checkpoint replaced the highest checkpoint reached during the run");
  client.send(request(2, client_command::leave_run));
  advance(client);
  client.send(request(3, client_command::ready, {1}));
  advance(client);
  check((position() - core::Vec2{2048, 1024}).length() < 257,
        "Ready after Abandon did not retain the highest checkpoint");
  garden.enqueue_kill(garden.players().find_account(account)->life);
  advance(client);
  client.send(request(4, client_command::continue_after_death));
  advance(client);
  client.send(request(5, client_command::ready, {1}));
  advance(client);
  check((position() - core::Vec2{2048, 1024}).length() < 257,
        "Continue and Ready after death lost the highest checkpoint");
  const auto transfer = [&](std::string destination, std::string key) {
    const auto* player = router.world_for(account)->players().find_account(account);
    const auto result = router.transfer(account, player->controller, player->life,
                                         destination, "entrance", key);
    if (!result.committed()) {
      throw std::runtime_error("Cannot transfer the reentry fixture " + key + ": " +
                               app::transfer_reason_name(result.reason));
    }
    router.confirm_projection(account, *router.world_for(account));
  };
  transfer("desert", "desert-visit");
  check(garden.checkpoint_progress(account) == nullptr,
        "Switching maps must clear the non-destination checkpoint");
  visit({1024, 1024});
  transfer("garden", "garden-return");
  check(garden.checkpoint_progress(account) == nullptr,
        "A source checkpoint must not be carried into the destination map");
  transfer("ant_hell", "submap-entry");
  visit({2048, 1024});
  check(guests.world_progress(token)->map_id == "garden",
        "A submap checkpoint replaced the last main map in durable progress");
  client.send(request(6, client_command::leave_run));
  advance(client);
  client.send(request(7, client_command::ready, {1}));
  advance(client);
  check((position() - core::Vec2{3072, 3072}).length() < 257,
        "Abandon in a submap returned to a different entrance or an interior checkpoint");

  Client replacement(sessions);
  replacement.hello(token);
  check(replacement.state().at("mapId").as_string() == "garden" &&
            !replacement.state().at("playing").as_bool() &&
            replacement.contains_record(wire::map_region_delta(32771, wire::map_resource_kind("garden"))),
        "A refreshed document did not install the last main map's native home background");
  replacement.send(request(1, client_command::ready, {1}));
  advance(replacement);
  check((position() - garden.spawn_point()).length() < 1 &&
            garden.checkpoint_progress(account) == nullptr,
        "Refreshing retained a previous document's checkpoint or submap entrance");
  transfer("desert", "desert-last-main");
  replacement.tick();
  advance(replacement);
  const auto current_life = router.world_for(account)->players().find_account(account)->life;
  const auto before_reconnect = position();
  Client pooled(sessions);
  pooled.send(wire::Writer{}.u8(transport::resume_hello).cstring(replacement.connection_token).bytes);
  replacement.session.disconnect();
  advance(pooled);
  check(pooled.state().at("playing").as_bool() &&
            router.world_for(account)->players().find_account(account)->life == current_life,
        "Closing one pooled socket reset the document's active run");
  pooled.session.disconnect();
  Client recovered(sessions);
  recovered.send(wire::Writer{}.u8(transport::resume_hello).cstring(replacement.connection_token).bytes);
  check(!recovered.contains_record(wire::view_delta(32770, 0, 4)),
        "Reconnect detached the native flower before its replacement life was committed");
  router.step(.05);
  recovered.tick();
  check(recovered.state().at("mapId").as_string() == "desert" &&
            recovered.state().at("playing").as_bool() &&
            router.world_for(account)->players().find_account(account)->life == current_life &&
            (position() - before_reconnect).length() < 1,
        "A brief full-pool disconnect must recover the existing life and position");
  recovered.send(request(2, client_command::leave_run));
  recovered.send(request(3, client_command::select_map, {1}));
  check(guests.world_progress(token)->selected_map == "desert",
        "Selecting the current main map did not persist the client's explicit choice");
  advance(recovered);
  recovered.send(request(4, client_command::ready, {1}));
  advance(recovered);
  transfer("garden", "selected-map-portal");
  recovered.tick();
  Client selected(sessions);
  selected.hello(token);
  check(selected.state().at("mapId").as_string() == "desert" &&
            selected.contains_record(wire::map_region_delta(32771, wire::map_resource_kind("desert"))),
        "A fresh document replaced the explicit home choice with a later portal destination");
  selected.send(request(1, client_command::ready, {1}));
  router.step(.05);
  selected.tick();
  check(selected.contains_record(wire::map_region_delta(32771, wire::map_resource_kind("desert"))),
        "Ready did not reapply the selected map to the native region renderer");

  auto* desert = router.world_for(account);
  selected.send(request(2, client_command::leave_run));
  advance(selected);
  garden.restore_checkpoint(account, {"garden", "high", 4, 1, 0, true});
  desert->restore_checkpoint(account, {"desert", "high", 4, 1, 0, true});
  garden.set_reentry_point(account, core::Vec2{3072, 3072});
  selected.send(request(3, client_command::select_map, {0}));
  check(garden.checkpoint_progress(account) &&
            garden.checkpoint_progress(account)->checkpoint_id == "high" &&
            desert->checkpoint_progress(account) == nullptr,
        "Selecting another map must preserve the destination checkpoint and clear non-destination state");
  selected.send(request(4, client_command::ready, {1}));
  advance(selected);
  check((position() - core::Vec2{2048, 1024}).length() < 257,
        "Selecting another map lost its existing target checkpoint or retained a stale reentry point");
  selected.send(request(5, client_command::leave_run));
  advance(selected);
  selected.send(request(6, client_command::select_map, {1}));
  selected.send(request(7, client_command::ready, {1}));
  advance(selected);
  selected.send(request(8, client_command::leave_run));
  advance(selected);
  desert->restore_checkpoint(account, {"desert", "high", 4, 1, 0, true});
  desert->set_reentry_point(account, core::Vec2{3072, 3072});
  selected.send(request(9, client_command::select_map, {1}));
  selected.send(request(10, client_command::ready, {1}));
  advance(selected);
  check(desert->checkpoint_progress(account) &&
            desert->checkpoint_progress(account)->checkpoint_id == "high" &&
            (position() - core::Vec2{2048, 1024}).length() < 257,
        "Selecting the current map must preserve its checkpoint while clearing the old reentry point");

  world::WorldInstance restarted_garden(core::WorldInstanceId(200), map("garden"), 1, catalog);
  app::WorldRouter restarted_router(restarted_garden, catalog, 1);
  restarted_router.register_map(std::make_shared<world::GardenMap>(map("garden")));
  restarted_router.register_map(std::make_shared<world::GardenMap>(map("desert")));
  app::Sessions restarted_sessions(guests, &restarted_garden, "selected-map-restart", &restarted_router);
  Client restarted(restarted_sessions);
  restarted.hello(token);
  check(restarted.state().at("mapId").as_string() == "desert",
        "A new router failed to restore the persisted main-map selection");
}

void crystal_room_document_lifetime(florr::store::Guests& guests,
                                    const std::shared_ptr<world::WorldCatalog>& catalog) {
  const auto map = [](const std::string& name) {
    return world::GardenMap::load_from_text(
        R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
        "source":{"sha256":"crystal-lifetime"},"grid":{"width":8,"height":8,"tileWidth":512},
        "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "spawn":[2048,2048],"collision":[],"spawnAreas":[],
        "checkpoints":[],"warps":[],"respawnAreas":[]})");
  };
  world::WorldInstance garden(core::WorldInstanceId(300), map("garden"), 1, catalog);
  app::WorldRouter router(garden, catalog, 1);
  router.register_map(std::make_shared<world::GardenMap>(map("garden")));
  router.register_map(std::make_shared<world::GardenMap>(map("crystal_room")));
  app::Sessions sessions(guests, &garden, "crystal-lifetime-test", &router);
  const auto token = guests.identify("").token;
  Client initial(sessions);
  initial.hello(token);
  initial.send(request(1, client_command::ready, {1}));
  router.step(.001);
  initial.tick();
  const auto account = initial.session.account();
  const auto private_route = "crystal_room:" + std::to_string(account.value());
  unsigned visits{};
  const auto enter = [&](Client& client) {
    auto* source = router.world_for(account);
    const auto* player = source->players().find_account(account);
    const auto result = router.transfer(account, player->controller, player->life,
                                         "crystal_room", "", "crystal-life-" + std::to_string(++visits));
    check(result.committed(), "Cannot enter the Crystal Room lifecycle fixture");
    auto* room = router.world_for(account);
    router.confirm_projection(account, *room);
    client.tick();
    check(client.session.active_world() == room,
          "Crystal Room did not become the logical session's projected world");
    return room;
  };
  auto* first_room = enter(initial);
  const auto first_life = first_room->players().find_account(account)->life;
  initial.session.disconnect();
  router.step(.001);
  check(router.find_world(private_route) == first_room,
        "Physical disconnect retired the current document's Crystal Room");
  Client recovered(sessions);
  recovered.send(wire::Writer{}.u8(transport::resume_hello).cstring(initial.connection_token).bytes);
  router.step(.001);
  recovered.tick();
  check(router.world_for(account) == first_room &&
            first_room->players().find_account(account)->life == first_life,
        "Physical resume replaced the Crystal Room or its existing life");

  Client replacement(sessions);
  replacement.hello(token);
  check(!initial.session.active_world() && !recovered.session.active_world() &&
            replacement.session.active_world() == &garden,
        "A new document retained the replaced group's private world pointer");
  router.step(.001);
  check(!router.find_world(private_route),
        "A fresh document did not reclaim the abandoned private room");
  check(recovered.state().at("worldInstance").as_integer() == 0,
        "A stale document diagnostic retained a retired private world");
  recovered.send(request(2, client_command::ready, {1}));
  check(recovered.decoded.empty(), "A replaced document still accepted reliable input");
  recovered.tick();
  check(recovered.decoded == std::vector<app::Bytes>{wire::snapshot_frame(
            0, static_cast<std::uint32_t>(recovered.state().at("tick").as_integer()), 1, {}, {})},
        "A replaced document published records beyond its transport heartbeat");
  replacement.send(request(1, client_command::ready, {1}));
  router.step(.001);
  replacement.tick();
  const auto replacement_life = garden.players().find_account(account)->life;
  recovered.session.disconnect();
  router.step(.001);
  check(garden.players().find_account(account)->life == replacement_life &&
            garden.players().find_account(account)->phase == florr::sim::PlayerPhase::alive,
        "Closing a replaced document affected its replacement's current life");

  enter(replacement);
  replacement.send(request(2, client_command::leave_run));
  replacement.send(request(3, client_command::select_map, {0}));
  check(replacement.session.active_world() == &garden,
        "Selecting the home map did not synchronously release the private world reference");
  router.step(.001);
  check(!router.find_world(private_route),
        "Selecting the home map did not reclaim the departed Crystal Room");
  replacement.send(request(4, client_command::ready, {1}));
  router.step(.001);
  replacement.tick();
  check(garden.players().find_account(account)->phase == florr::sim::PlayerPhase::alive,
        "Ready after releasing a private room did not restore one authoritative life");
}

void automatic_portal_projection(florr::store::Guests& guests, app::WorldRouter& router,
                                 world::WorldInstance& garden, app::Sessions& sessions) {
  Client client(sessions);
  client.hello(guests.identify("").token);
  client.send(request(1, client_command::ready, {1}));
  garden.enqueue_fixture("empty");
  router.step(0.05);
  client.tick();
  const auto source = client.state();
  const auto account = client.session.account();
  const auto before = *garden.players().find_account(account);
  const auto handle = static_cast<std::uint32_t>(source.at("entityHandle").as_integer());
  const auto flags = garden.view(before.body)->appearance_flags;
  const auto entrance = std::find_if(garden.map().warps().begin(), garden.map().warps().end(),
      [](const auto& warp) {
        return warp.kind == world::MapWarp::Kind::portal && warp.map == "sewers";
      });
  check(entrance != garden.map().warps().end(), "Automatic session test has no Sewers entrance");
  core::Vec2 outside;
  bool found{};
  for (const core::Vec2 delta : {core::Vec2{512, 0}, {0, -512}, {-512, 0}, {0, 512}}) {
    const auto point = garden.map().resolve_move(entrance->position, delta, 25);
    if (!entrance->contains(point) && !garden.map().blocked(point, 25)) {
      outside = point;
      found = true;
      break;
    }
  }
  check(found, "Automatic session test has no clear entrance exterior");
  const auto receipt = [&] {
    client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
  };
  const auto face = [&] {
    const auto entity = *garden.view(before.body);
    return wire::player_face_delta(handle, entity.attack, entity.defend, entity.facing,
                                  entity.appearance_flags);
  };
  receipt();
  garden.bodies().find(before.body)->position = entrance->position;
  garden.profile(before.body)->status.invulnerable_until = garden.elapsed() + 60;
  router.step(0.0001);
  client.tick();
  check(client.contains_record(face()) &&
            (garden.view(before.body)->appearance_flags & 32u) != 0 &&
            router.world_for(account) == &garden,
        "Source charge did not project native spin while retaining source authority");
  receipt();
  for (unsigned i = 0; i < 8; ++i) router.step(0.05);
  garden.bodies().find(before.body)->position = outside;
  router.step(0.0001);
  client.tick();
  check(client.contains_record(face()) && garden.view(before.body)->appearance_flags == flags &&
            router.world_for(account) == &garden,
        "Canceling entrance charge did not restore the original native flower flags");
  receipt();
  garden.bodies().find(before.body)->position = entrance->position;
  router.step(0.0001);
  client.tick();
  receipt();
  for (unsigned i = 0; i < 19; ++i) router.step(0.05);
  client.tick();
  check(router.world_for(account) == &garden,
        "Automatic entrance committed before its fresh one-second charge");
  receipt();
  const auto before_final_step = entrance->position + core::Vec2{3, 4};
  const auto source_radius = static_cast<float>(garden.view(before.body)->radius);
  garden.bodies().find(before.body)->position = before_final_step;
  router.step(0.05);
  const auto operation = std::find_if(router.operations().begin(), router.operations().end(),
      [&](const auto& entry) {
        return entry.second.account == account && entry.second.source_life == before.life &&
               entry.second.committed();
      });
  check(operation != router.operations().end(), "Completed entrance has no transfer operation");
  const auto final_source_position = operation->second.source_position;
  check((final_source_position - before_final_step).length() > .001,
        "Final entrance tick did not integrate the real source vortex");
  client.tick();
  check(router.world_for(account)->map().map_id() == "sewers" &&
            client.contains_record(wire::warp_departure_delta(handle, flags)) &&
            !client.contains_record(wire::warp_spin_delta(handle, flags)),
        "Completed source charge replayed another spin instead of immediate native departure");
  check(client.contains_record(wire::position_delta(
            {handle, static_cast<float>(final_source_position.x),
             static_cast<float>(final_source_position.y), source_radius, 0, "", 0})) &&
            client.contains_record(wire::camera_delta(32770,
                static_cast<float>(final_source_position.x),
                static_cast<float>(final_source_position.y))),
        "Automatic disappearance lost the last authoritative source position and camera");
  receipt();
  client.tick();
  check(client.contains_record(wire::warp_departed_delta(handle, flags)),
        "Automatic transfer did not retain departure64 after the first health0 flags96 frame");
  client.send(request(2, client_command::leave_run));
}

void termite_mound_projection(florr::store::Guests& guests,
                              const std::shared_ptr<world::WorldCatalog>& catalog,
                              const std::filesystem::path& root) {
  world::WorldInstance garden(
      core::WorldInstanceId(999),
      world::GardenMap::load(root / "data/maps/world/garden.compiled.json"), 1, catalog);
  app::WorldRouter router(garden, catalog, 1);
  router.load_maps(root / "data/maps/index.json");
  app::Sessions sessions(guests, &garden, "mound-projection-test", &router);
  const auto token = guests.identify("").token;
  Client client(sessions);
  client.hello(token);
  client.send(request(1, client_command::ready, {1}));
  garden.enqueue_fixture("empty");
  router.step(0.01);
  client.tick();
  const auto source_tick = static_cast<std::uint32_t>(client.state().at("tick").as_integer());
  client.receipt(source_tick);
  const auto account = client.session.account();
  const auto* player = garden.players().find_account(account);
  garden.spawn_mob_from_catalog(world::Mob::termite_mound, world::Rarity::legendary,
                               garden.bodies().find(player->body)->position);
  router.step(0.001);
  auto* inside = router.world_for(account);
  check(inside != &garden, "Mound touch did not transfer authority");
  const auto listing = florr::net::public_mobs("/world/mobs", sessions, *catalog);
  check(listing.status == 200, "Mob map listing must remain available during a mound encounter");
  const auto maps = core::parse_json(listing.body);
  for (const auto& entry : maps.at("maps").items()) {
    const auto& id = entry.at("id").as_string();
    check(!id.starts_with("mound-") && !id.starts_with("crystal_room"),
          "Mob map listing must hide private encounter instances");
  }
  client.tick();
  const auto arrival = client.state();
  check(arrival.at("mapId").as_string() == "ant_hole3" &&
            router.operations().begin()->second.phase == app::TransferPhase::active,
        "Immediate mound entry did not publish its unconfirmed destination");
  client.receipt(source_tick);
  check(router.operations().begin()->second.phase == app::TransferPhase::active,
        "Exterior receipt completed an unconfirmed mound entry");
  const auto arrival_tick = static_cast<std::uint32_t>(arrival.at("tick").as_integer());
  client.receipt(arrival_tick);
  check(router.operations().begin()->second.phase == app::TransferPhase::completed,
        "Mound baseline receipt did not complete the immediate entry");
  for (const auto& entity : inside->visible_entities()) {
    if (entity.kind == world::EntityKind::mob) inside->erase_entity(entity.id);
  }
  router.step(0.001);
  client.tick();
  const auto returned = client.state();
  check(router.world_for(account) == &garden &&
            returned.at("mapId").as_string() == "garden",
        "Cleared mound did not immediately project the exterior");
  client.receipt(arrival_tick);
  check(std::ranges::any_of(router.operations(), [](const auto& entry) {
          return entry.second.phase == app::TransferPhase::active;
        }), "Interior receipt completed the unconfirmed return");
  client.receipt(static_cast<std::uint32_t>(returned.at("tick").as_integer()));
  check(std::ranges::all_of(router.operations(), [](const auto& entry) {
          return entry.second.phase == app::TransferPhase::completed;
        }), "Exterior baseline receipt did not complete the mound return");

  const auto& checkpoint = garden.map().checkpoints().front();
  garden.restore_checkpoint(account, {"garden", checkpoint.id, checkpoint.level, 1, 0, true});
  unsigned entries{};
  const auto enter_mound = [&](Client& current) {
    ++entries;
    garden.enqueue_fixture("empty");
    router.step(.001);
    current.tick();
    current.receipt(static_cast<std::uint32_t>(current.state().at("tick").as_integer()));
    const auto* outside = garden.players().find_account(account);
    garden.bodies().find(outside->body)->position = garden.spawn_point();
    const auto entrance = garden.spawn_mob_from_catalog(
        world::Mob::termite_mound, world::Rarity::legendary, garden.spawn_point());
    router.step(.001);
    current.tick();
    current.receipt(static_cast<std::uint32_t>(current.state().at("tick").as_integer()));
    if (router.world_for(account) == &garden) {
      throw std::runtime_error("Cannot reenter the mound exit fixture " + std::to_string(entries) +
                               ": " + current.session.diagnostic());
    }
    return entrance;
  };
  auto entrance = enter_mound(client);
  auto* abandoned = router.world_for(account);
  client.send(request(2, client_command::leave_run));
  check(router.world_for(account) == &garden &&
            abandoned->players().find_account(account)->phase == florr::sim::PlayerPhase::departed,
        "Abandon retained the player's mound route or source authority");
  garden.erase_entity(entrance);
  client.send(request(3, client_command::ready, {1}));
  router.step(.001);
  client.tick();
  const auto* rejoined = garden.players().find_account(account);
  check((garden.bodies().find(rejoined->body)->position - checkpoint.center).length() < 257,
        "Ready after abandoning a mound lost the exterior checkpoint");
  client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));

  entrance = enter_mound(client);
  const auto* before_disconnect = router.world_for(account)->players().find_account(account);
  const auto mound_life = before_disconnect->life;
  auto* resumed_mound = router.world_for(account);
  const auto mound_position = resumed_mound->bodies().find(before_disconnect->body)->position;
  client.session.disconnect();
  router.step(.001);
  Client recovered(sessions);
  recovered.send(wire::Writer{}.u8(transport::resume_hello).cstring(client.connection_token).bytes);
  router.step(.001);
  recovered.tick();
  const auto* after_reconnect = resumed_mound->players().find_account(account);
  check(router.world_for(account) == resumed_mound && after_reconnect->life == mound_life &&
            (resumed_mound->bodies().find(after_reconnect->body)->position - mound_position).length() < 1,
        "Automatic reconnect left the mound or replaced its existing life");
  recovered.session.disconnect();
  garden.erase_entity(entrance);
  Client replacement(sessions);
  replacement.hello(token);
  check(router.world_for(account) == &garden && !replacement.state().at("playing").as_bool(),
        "A new document resumed an abandoned mound instead of the selected main map");
  replacement.send(request(1, client_command::ready, {1}));
  router.step(.001);
  replacement.tick();
  check((garden.bodies().find(garden.players().find_account(account)->body)->position -
             garden.spawn_point()).length() < 1 &&
            garden.checkpoint_progress(account) == nullptr,
        "A fresh mound document did not follow the main-map spawn reset rule");
}

void scorpion_projectile_projection(florr::store::Guests& guests,
                                    const std::shared_ptr<world::WorldCatalog>& catalog,
                                    const std::filesystem::path& root) {
  world::WorldInstance instance(
      core::WorldInstanceId(999),
      world::GardenMap::load(root / "data/maps/world/garden.compiled.json"), 1, catalog);
  app::Sessions sessions(guests, &instance, "scorpion-projection-test");
  Client client(sessions);
  client.hello(guests.identify("").token);
  client.send(request(1, client_command::ready, {1}));
  instance.enqueue_fixture("empty");
  instance.step(0.05);
  client.tick();
  client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
  const auto* player = instance.players().find_account(client.session.account());
  instance.profile(player->body)->status.invulnerable_until = 0;
  auto& status = instance.profile(player->body)->status;
  status.shield = status.shield_max = 1e12;
  const auto position = instance.bodies().find(player->body)->position;
  const auto mob = instance.spawn_mob_from_catalog(
      world::Mob::scorpion, world::Rarity::common, position + core::Vec2{500, 0});
  instance.step(0.05);
  core::EntityId tail;
  for (const auto& entity : instance.visible_entities()) {
    if (entity.projectile_source == mob && entity.native_projectile_type == 3)
      tail = entity.id;
  }
  check(tail.valid() && instance.profile(tail)->projectile_attached,
        "Scorpion projection fixture has no mounted tail");
  client.tick();

  // Read the actual native projectile component sequence from the live session,
  // including the source link. A type3 reject previously broke Desert baselines.
  constexpr auto first_link = std::min(entity_field::petal_owner, entity_field::attached_source);
  constexpr auto second_link = std::max(entity_field::petal_owner, entity_field::attached_source);
  const auto prefix = wire::Writer{}.u8(entity_header::xor_mask).varuint(tags::end)
      .varuint(entity_field::projectile_type ^ tags::xor_mask).varuint(3)
      .varuint((entity_field::projectile_flags - entity_field::projectile_type) ^ tags::xor_mask)
      .u8(0)
      .varuint((first_link - entity_field::projectile_flags) ^ tags::xor_mask).bytes;
  std::uint32_t tail_handle{}, source_handle{};
  for (const auto& frame : client.decoded) {
    if (frame.empty() || frame.front() != transport::world_snapshot) continue;
    const auto found = std::search(frame.begin(), frame.end(), prefix.begin(), prefix.end());
    if (found == frame.end() || found - frame.begin() < 4 || frame.end() - found < 18) continue;
    wire::Reader identity{
        std::span(frame).subspan(static_cast<std::size_t>(found - frame.begin() - 4))};
    tail_handle = identity.u32();
    wire::Reader appearance{
        std::span(frame).subspan(static_cast<std::size_t>(found - frame.begin()) + prefix.size())};
    source_handle = appearance.u32();
    check(appearance.varuint() ==
              ((second_link - first_link) ^ tags::xor_mask) &&
              appearance.u32() == source_handle && appearance.varuint() == tags::end,
          "Scorpion native type3 lost its attached source");
    break;
  }
  check(tail_handle && source_handle &&
            client.contains_record(wire::mob_appearance_delta(source_handle, 22, 0)),
        "A real Scorpion did not project its native type3 tail beside its source mob");
  client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
  bool released{};
  for (unsigned i = 0; i < 60; ++i) {
    // Observe the first release before a later projectile collision can retire
    // the handle. Keep the real target in range while the initial timer runs.
    instance.bodies().find(mob)->position = position + core::Vec2{500, 0};
    instance.bodies().find(player->body)->position = position;
    instance.step(0.05);
    const auto* projectile = instance.profile(tail);
    check(projectile != nullptr, "Scorpion tail died before its release was observed");
    if (projectile->projectile_attached) continue;
    released = true;
    client.tick();
    // Native shots re-publish their projectile components, clearing attached_source;
    // standalone entity_attachment_delta is reserved for carried mob entities.
    check(client.contains_record(
              wire::mob_projectile_appearance_delta(tail_handle, 3, source_handle, false)),
          "Scorpion release did not detach the same native tail handle");
    break;
  }
  check(released, "Scorpion did not release its tail at the live target within three seconds");
  check(instance.profile(mob) != nullptr, "Scorpion projection fixture lost its source");
}

void pyramid_native_projection(florr::store::Guests& guests,
                               const std::shared_ptr<world::WorldCatalog>& catalog) {
  constexpr std::uint32_t map_handle = 32771;
  auto map = world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":"pyramid",
      "source":{"sha256":"pyramid-projection"},"grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[1000,1000],"collision":[],"spawnAreas":[],"checkpoints":[],
      "warps":[],"respawnAreas":[]})");
  world::WorldInstance instance(core::WorldInstanceId(988), std::move(map), 77, catalog);
  app::Sessions sessions(guests, &instance, "pyramid-projection");
  Client first(sessions), second(sessions);
  const auto token = guests.identify("").token;
  first.hello(token);
  first.send(request(1, client_command::ready, {1}));
  instance.enqueue_fixture("empty");
  instance.step(.01);
  first.tick();
  check(first.contains_record(wire::map_region_delta(32771, 20, 0)) &&
            first.contains_record(wire::map_changing_delta(32771, false)) &&
            first.contains_record(wire::pyramid_map_command(~map_handle)),
        "Pyramid baseline must use native map kind20, seed and warning state");
  const auto receipt = [](Client& client) {
    client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
  };
  receipt(first);
  second.hello(guests.identify("").token);
  second.send(request(1, client_command::ready, {1}));
  instance.step(.01);
  first.tick();
  second.tick();
  receipt(first);
  receipt(second);
  const auto* player = instance.players().find_account(first.session.account());
  const auto origin = std::as_const(instance).bodies().find(player->body)->position;
  const auto* observer = instance.players().find_account(second.session.account());
  instance.bodies().find(observer->body)->position = origin + core::Vec2{0, 700};
  const auto mob = instance.spawn_mob_from_catalog(
      world::Mob::tomb, world::Rarity::common, origin + core::Vec2{900, 0});
  const auto pickup = instance.spawn_map_pickup(origin + core::Vec2{120, 0});
  instance.step(.4);
  first.tick();
  const auto appearance = wire::map_pickup_appearance_delta(1);
  check(first.contains_record(app::Bytes(appearance.begin() + 4, appearance.end())),
        "A Map must use the native special-loot descriptor");
  const auto tomb = wire::mob_appearance_delta(1, world::client_mob(world::Mob::tomb), 0);
  check(!instance.pyramid_illuminated(instance.bodies().find(mob)->position,
                                     instance.profile(mob)->display_radius) &&
            first.contains_record(app::Bytes(tomb.begin() + 4, tomb.end())),
        "Pyramid must transmit unlit mobs in the AOI for the native darkness renderer");
  receipt(first);
  instance.bodies().find(player->body)->position = origin + core::Vec2{120, 0};
  instance.step(.01);
  first.tick();
  second.tick();
  check(!instance.profile(pickup) && instance.pyramid_has_map(first.session.account()) &&
            !instance.pyramid_has_map(second.session.account()) &&
            first.contains_record(wire::pyramid_map_command(map_handle)) &&
            !second.contains_record(wire::pyramid_map_command(map_handle)),
        "Only the flower touching Map may unlock its native minimap");
  receipt(first);
  receipt(second);
  instance.bodies().find(player->body)->position = origin + core::Vec2{650, 0};
  instance.step(.01);
  first.tick();
  check(instance.pyramid_illuminated(instance.bodies().find(mob)->position,
                                    instance.profile(mob)->display_radius) &&
            !first.contains_record(app::Bytes(tomb.begin() + 4, tomb.end())),
        "Illumination must not re-create a mob already in the AOI");
  receipt(first);
  instance.begin_pyramid_shift();
  first.tick();
  check(first.contains_record(wire::map_changing_delta(32771, true)),
        "Sand warning must use the original region changing field");
  receipt(first);
  const auto life = player->life;
  for (unsigned i = 0; i < 11; ++i) instance.step(1);
  first.tick();
  check(first.contains_record(wire::map_region_delta(32771, 20, instance.map().pyramid_seed())) &&
            first.contains_record(wire::map_changing_delta(32771, false)) &&
            first.contains_record(wire::pyramid_map_command(~map_handle)) &&
            instance.players().find_account(first.session.account())->life == life &&
            !instance.profile(mob),
        "A sand shift must publish the new native maze without replacing the flower's life");
  receipt(first);
  instance.spawn_map_pickup(std::as_const(instance).bodies().find(player->body)->position);
  instance.step(.4);
  first.tick();
  check(first.contains_record(wire::pyramid_map_command(map_handle)),
        "A new Map must unlock the replacement maze");
  first.session.disconnect();
  Client resumed(sessions);
  resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(first.connection_token).bytes);
  check(resumed.contains_record(wire::pyramid_map_command(map_handle)),
        "An unconfirmed Map command must survive ordered projection replay");
  receipt(resumed);
  // A new document for the same account may leave before confirming its
  // initial world. Reconnect through the normal consumer rebuild path.
  Client fresh(sessions);
  fresh.hello(token);
  fresh.send(request(1, client_command::ready, {1}));
  instance.step(.05);
  fresh.tick();
  fresh.session.disconnect();
  Client rebuilt(sessions);
  rebuilt.send(wire::Writer{}.u8(transport::resume_hello).cstring(fresh.connection_token).bytes);
  check(rebuilt.state().at("fullResyncs").as_integer() == 1 &&
            rebuilt.contains_record(wire::pyramid_map_command(map_handle)),
        "A full reconnect rebuild must restore the player's Map command");
  const auto account = rebuilt.session.account();
  rebuilt.send(request(2, client_command::leave_run));
  instance.step(.05);
  check(instance.pyramid_has_map(account), "Abandoning a run lost the current maze's Map");
  instance.expire_account(account);
  check(instance.pyramid_has_map(account), "A fresh document lost the current maze's Map");
  instance.begin_pyramid_shift();
  for (unsigned i = 0; i < 11; ++i) instance.step(1);
  check(!instance.pyramid_has_map(account), "The maze reset retained a departed player's Map");
}

int main(int argc, char** argv) {
  frozen_publication = argc == 2 && std::string_view(argv[1]) == "--frozen";
  const auto database =
      std::filesystem::temp_directory_path() /
      ("world-route-session-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".sqlite");
  try {
    const auto root = std::filesystem::path(WORLD_SOURCE_ROOT);
    std::string token;
    {
      florr::store::Guests guests(database);
      token = guests.identify("").token;
      auto catalog = std::make_shared<world::WorldCatalog>(
          world::WorldCatalog::load(root / "data/catalog/catalog.json"));
      world::WorldInstance garden(
          core::WorldInstanceId(1),
          world::GardenMap::load(root / "data/maps/world/garden.compiled.json"), 1, catalog);
      app::WorldRouter router(garden, catalog);
      router.load_maps(root / "data/maps/index.json");
      // Destination ecology is an expensive first-tick setup. Run it when the
      // instance is created, before the session starts its wall-clock transfer
      // animation, so an initialization pause cannot masquerade as a fade ACK.
      router.set_initializer([](world::WorldInstance& instance) {
        instance.step(0.05);
        instance.step(0.05);
      });
      app::Sessions sessions(guests, &garden, "route-test", &router);
      Client client(sessions);
      client.hello(token);
      client.send(request(1, client_command::ready, {1}));
      router.step(0.05);
      // The second tick releases each Ant Hole's initial ant population.
      router.step(0.05);
      client.tick();
      const auto source = client.state();
      const auto account = client.session.account();
      const auto old_life =
          core::LifeId(static_cast<std::uint64_t>(source.at("life").as_integer()));
      check(old_life.valid(), "Ready did not create a life");
      const auto source_handle = static_cast<std::uint32_t>(source.at("entityHandle").as_integer());
      std::uint32_t source_flags{};
      for (const auto& entity : garden.visible_entities()) {
        if (entity.life == old_life && entity.kind == world::EntityKind::player) {
          source_flags = (entity.appearance_flags & ~3u) | (entity.attack ? 1u : 0u) |
                         (entity.defend ? 2u : 0u);
          break;
        }
      }
      client.receipt(static_cast<std::uint32_t>(source.at("tick").as_integer()));
      database_sql(
          database,
          "CREATE TRIGGER fail_transfer_progress BEFORE UPDATE ON world_progress BEGIN SELECT RAISE(ABORT,'injected'); END;");
      auto operation =
          core::parse_json(client.session.request_transfer("desert", "", "route-test-1"));
      check(operation.at("status").as_string() == "active", "Session transfer failed");
      client.tick();
      check(client.contains_record(wire::warp_spin_delta(source_handle, source_flags)),
            "Transfer did not start the native source flower spin");
      const auto arrival = client.state();
      check(arrival.at("worldProgressPending").as_bool() &&
                guests.world_progress(token)->map_id == "garden",
            "Failed durable destination update was not retained for retry");
      check(arrival.at("mapId").as_string() == "desert" &&
                arrival.at("life").as_integer() != source.at("life").as_integer(),
            "Transfer did not replace map and life atomically");
      auto* destination = router.world_for(account);
      const auto* player = destination->players().find_account(account);
      const auto body_id = player->body;
      const auto before = std::as_const(*destination).bodies().find(body_id)->position;
      // A late source ACK cannot authorize input in the new map.
      client.receipt(static_cast<std::uint32_t>(source.at("tick").as_integer()));
      client.send(request(2, client_command::input,
                          wire::Writer{}.u8(4).f32(0).f32(100).u8(0).f32(1).bytes));
      // A publisher tick must not revive a deferred source input either.
      client.tick();
      router.step(0.05);
      check(std::as_const(*destination).bodies().find(body_id)->position == before,
            "Source receipt authorized movement in the destination");
      check(router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "Source receipt closed an unconfirmed destination operation");
      client.receipt(static_cast<std::uint32_t>(arrival.at("tick").as_integer()));
      check(router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "A receipt completed the transfer while destination persistence was failing");
      client.tick();
      client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
      check(router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "Departure animation receipt completed the destination operation");
      // The publisher can emit more than its 32-frame replay credit during
      // the source animation. Its receipts must retire source records while
      // the destination baseline still gates input and transfer completion.
      for (unsigned i = 0; i < 64; ++i) {
        client.tick();
        client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
      }
      check(client.state().at("pendingProjections").as_integer() == 0 &&
                router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "Departure receipts did not retire consumed projections independently of authority");
      client.send(request(3, client_command::input,
                          wire::Writer{}.u8(4).f32(0).f32(100).u8(0).f32(1).bytes));
      router.step(0.05);
      check(std::as_const(*destination).bodies().find(body_id)->position == before,
            "Departure animation receipt authorized destination movement");
      std::this_thread::sleep_for(std::chrono::milliseconds(1000));
      client.tick();
      check(client.contains_record(wire::warp_departure_delta(source_handle, source_flags)),
            "Departure omitted the recorded health0 flags32|64 projection");
      client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
      check(router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "Fade receipt completed the transfer before the destination baseline");
      client.tick();
      check(client.contains_record(wire::warp_departed_delta(source_handle, source_flags)),
            "Following departure tick did not clear only the source spin flag");
      std::this_thread::sleep_for(std::chrono::milliseconds(1040));
      client.tick();
      client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
      check(router.operations().at({account, "route-test-1"}).phase == app::TransferPhase::active,
            "Destination baseline receipt completed an unsaved transfer");
      database_sql(database, "DROP TRIGGER fail_transfer_progress");
      client.tick();
      client.receipt(static_cast<std::uint32_t>(client.state().at("tick").as_integer()));
      check(!client.state().at("worldProgressPending").as_bool() &&
                guests.world_progress(token)->map_id == "desert",
            "Destination progress did not commit after the transient failure cleared");
      check(router.operations().at({account, "route-test-1"}).phase ==
                app::TransferPhase::completed,
            "Destination receipt did not complete the transfer operation");
      client.send(request(4, client_command::input,
                          wire::Writer{}.u8(4).f32(0).f32(100).u8(0).f32(1).bytes));
      router.step(0.05);
      check(std::as_const(*destination).bodies().find(body_id)->position != before,
            "Confirmed destination did not accept current input");
      check(garden.authority().move(core::ConnectionId(1), old_life, {1, 0}, 10).status ==
                florr::sim::InputStatus::rejected,
            "Source life retained movement authority");
      auto duplicate =
          core::parse_json(client.session.request_transfer("desert", "", "route-test-1"));
      check(duplicate.at("replayed").as_bool() && duplicate.at("status").as_string() == "completed",
            "Repeated operation mutated the destination a second time");
      const auto inventory_before = guests.inventory(token);
      auto failure =
          core::parse_json(client.session.request_transfer("br/pyramid", "", "route-test-bad"));
      check(failure.at("status").as_string() == "rejected" &&
                router.world_for(account) == destination &&
                destination->players().find_account(account)->body == body_id &&
                guests.inventory(token).size() == inventory_before.size(),
            "Rejected destination changed a life or inventory owner");
      // Portals discover maps without changing the client's selected start map.
      Client replacement(sessions);
      replacement.hello(token);
      check(replacement.state().at("mapId").as_string() == "garden" &&
                guests.world_progress(token)->selected_map == "garden",
            "New document used the last portal destination instead of the selected main map");
      check(guests.world_progress(token)->map_id == "garden",
            "Fresh document ownership was not persisted");
      check(guests.visited_maps(token) == std::vector<std::string>({"desert", "garden"}),
            "Transfers must remember each reached map exactly once");
      replacement.send(request(1, client_command::select_map, {2}));
      check(replacement.state().at("mapId").as_string() == "garden" &&
                guests.visited_maps(token).size() == 2,
            "Home selector unlocked an unvisited Ocean");
      replacement.send(request(2, client_command::select_map, {4}));
      check(replacement.state().at("mapId").as_string() == "garden",
            "Home selector accepted an unavailable Hel");
      replacement.send(request(3, client_command::select_map, {0}));
      check(replacement.state().at("mapId").as_string() == "garden" &&
                !replacement.state().at("playing").as_bool() &&
                replacement.state().at("life").as_integer() == 0 &&
                destination->players().find_account(account)->phase == florr::sim::PlayerPhase::departed &&
                guests.world_progress(token)->map_id == "garden",
            "Home selection must change the durable map and immediately release the old life");
      // Switching twice before a simulation tick must not expire the eventual
      // destination's new Ready or leave a source join queued in another map.
      replacement.send(request(4, client_command::select_map, {1}));
      replacement.send(request(5, client_command::select_map, {0}));
      replacement.send(request(6, client_command::select_map, {0}));
      replacement.send(request(7, client_command::ready, {1}));
      router.step(0.05);
      replacement.tick();
      replacement.tick();
      check(garden.players().find_account(account)->phase == florr::sim::PlayerPhase::alive &&
                garden.loadout(account) && garden.loadout(account)->at(0).kind == world::Petal::basic &&
                destination->players().find_account(account)->phase == florr::sim::PlayerPhase::departed,
            "Rapid home switches lost Ready/equipment or duplicated an active player");
      replacement.send(request(8, client_command::select_map, {1}));
      check(replacement.state().at("mapId").as_string() == "garden" &&
                guests.world_progress(token)->map_id == "garden",
            "A live run must not bypass portals with the home-map selector");
      replacement.send(request(9, client_command::leave_run));
      replacement.send(request(10, client_command::select_map, {1}));
      replacement.send(request(11, client_command::select_map, {0}));
      replacement.send(request(12, client_command::ready, {1}));
      router.step(0.05);
      replacement.tick();
      replacement.tick();
      check(garden.players().find_account(account)->phase == florr::sim::PlayerPhase::alive,
            "An old queued leave deleted the new life after a home-map round trip");
      const auto leaving = core::parse_json(
          replacement.session.request_transfer("desert", "", "home-during-transfer"));
      check(leaving.at("status").as_string() == "active", "Cannot set up home during transfer");
      replacement.send(request(13, client_command::leave_run));
      replacement.send(request(14, client_command::select_map, {0}));
      check(replacement.state().at("mapId").as_string() == "garden" &&
                router.operations().at({account, "home-during-transfer"}).phase ==
                    app::TransferPhase::completed,
            "Home selection left a committed transfer blocking the next run");

      Client pending(sessions);
      pending.hello(token);
      pending.send(request(1, client_command::select_map, {1}));
      pending.session.disconnect();
      Client resumed(sessions);
      resumed.send(
          wire::Writer{}.u8(transport::resume_hello).cstring(pending.connection_token).bytes);
      check(resumed.state().at("fullResyncs").as_integer() == 1,
            "An unconfirmed home-map switch did not rebuild on resume");
      resumed.tick();
      const auto resumed_tick = static_cast<std::uint32_t>(resumed.state().at("tick").as_integer());
      check(resumed.decoded == std::vector<app::Bytes>{
                wire::snapshot_frame(0, resumed_tick, 1, {}, {})},
            "Resume installed the same full home region/view twice");

      // This account has no queued-join PlayerRecord in Desert yet. Its old
      // leave must still be cancelled when the first Ready is replaced.
      resumed.send(request(2, client_command::ready, {1}));
      resumed.send(request(3, client_command::leave_run));
      resumed.send(request(4, client_command::select_map, {0}));
      resumed.send(request(5, client_command::select_map, {1}));
      resumed.send(request(6, client_command::ready, {1}));
      router.step(0.05);
      resumed.tick();
      resumed.tick();
      check(destination->players().find_account(account)->phase == florr::sim::PlayerPhase::alive,
            "A leave queued before the first join deleted the eventual Ready");
      Client visitor(sessions);
      const auto visiting_token = guests.identify("").token;
      visitor.hello(visiting_token);
      visitor.send(request(1, client_command::ready, {1}));
      router.step(0.05);
      check(visitor.session.active_world() == &garden && resumed.session.active_world() == destination,
            "Batch fixture requires two active maps");
      app::Publication batch[]{{&resumed.session}, {&visitor.session}};
      sessions.publish(batch);
      for (const auto& item : batch) {
        if (item.error) std::rethrow_exception(item.error);
      }
      resumed.consume(batch[0].result);
      visitor.consume(batch[1].result);
      check(!resumed.decoded.empty() && !visitor.decoded.empty() &&
                visitor.state().at("life").as_integer() > 0,
            "Parallel publication lost a map's baseline or delta");
      resumed.send(request(7, client_command::leave_run));
      resumed.send(request(8, client_command::select_map, {0}));
      const auto before_visit = guests.profile_version(visiting_token);
      const auto first_visit = core::parse_json(
          visitor.session.request_transfer("desert", "", "first-visit-home"));
      check(first_visit.at("status").as_string() == "active", "Cannot set up first visit");
      visitor.send(request(2, client_command::leave_run));
      visitor.tick();
      check(guests.profile_version(visiting_token) == before_visit + 1 &&
                visitor.decoded.size() == 2,
            "First arrival followed by immediate home did not deliver an updated visited-map profile");
      wire::Reader profile_envelope(visitor.decoded.front());
      check(profile_envelope.u8() == transport::server_reliable && profile_envelope.varuint() == 0,
            "Visited-map update did not use the native reliable profile channel");
      const auto encrypted = profile_envelope.take(profile_envelope.remaining());
      app::Bytes profile_bytes(encrypted.begin(), encrypted.end());
      for (std::size_t i = 0; i < profile_bytes.size(); ++i)
        profile_bytes[i] ^= wire::reliable_payload_key[i & 255];
      wire::Reader profile_update(profile_bytes);
      check(profile_update.varuint() > 0 && profile_update.varuint() == server_command::profile,
            "Native home did not receive the reached maps before showing the selector");
      checkpoint_and_document_reentry(guests, catalog);
      crystal_room_document_lifetime(guests, catalog);
      automatic_portal_projection(guests, router, garden, sessions);
      termite_mound_projection(guests, catalog, root);
      scorpion_projectile_projection(guests, catalog, root);
      pyramid_native_projection(guests, catalog);
    }
    {
      florr::store::Guests guests(database);
      check(guests.world_progress(token)->map_id == "garden" && guests.visited_maps(token).size() == 2,
            "Restart lost the selected home map or reached maps");
    }
    std::filesystem::remove(database);
    std::cout << "World routing, receipt fence, document replacement and progress restart passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    std::filesystem::remove(database);
    return 1;
  }
}
