#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}

std::unique_ptr<w::WorldInstance> fixture(std::string map_id, w::Rarity rarity,
                                         bool double_mark = false, bool sacrifice_target = false) {
  auto text =
      R"({"schema":"world.compiled-map/1","mapId":")" + map_id +
      R"(","source":{"sha256":"mark-test"},
      "grid":{"width":100,"height":100,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                      "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]})";
  if (sacrifice_target) {
    const std::string empty = "\"spawnAreas\":[]";
    text.replace(text.find(empty), empty.size(),
        R"("spawnAreas":[{"id":"sacrifice","points":[[0,0],[6400,0],[6400,6400],[0,6400]],
        "shape":{"kind":"rectangle","points":[[0,0],[6400,0],[6400,6400],[0,6400]]},
        "mobs":"garden","density":0,"difficulty":0,"team":0,"extraSpawnDelay":0}])");
  }
  auto map = w::GardenMap::load_from_text(text);
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(101), std::move(map),
                                                 17, catalog());
  w::Loadout petals{};
  petals[0] = {w::Petal::mark, rarity};
  if (double_mark) petals[1] = petals[0];
  world->enqueue_loadout(core::AccountId(1), petals);
  w::Loadout target_petals{};
  if (sacrifice_target) target_petals[0] = {w::Petal::sacrifice, w::Rarity::common};
  world->enqueue_loadout(core::AccountId(2), target_petals);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world->enqueue_fixture("empty");
  world->step(.05);
  const auto* caster = world->players().find_account(core::AccountId(1));
  const auto* target = world->players().find_account(core::AccountId(2));
  world->bodies().find(target->body)->position =
      world->bodies().find(caster->body)->position + core::Vec2{80, 0};
  world->enqueue_kill(target->life);
  world->step(.05);
  require(world->players().find_account(core::AccountId(2))->phase == sim::PlayerPhase::dead,
          "Mark fixture must expose a corpse");
  return world;
}

void steps(w::WorldInstance& world, unsigned count) {
  for (unsigned index = 0; index < count; ++index) world.step(.05);
}

w::MarkRequest activation(w::WorldInstance& world, unsigned limit = 180) {
  for (unsigned index = 0; index < limit; ++index) {
    auto requests = world.take_mark_requests();
    if (!requests.empty()) {
      require(requests.size() == 1, "Concurrent Marks must complete only once for a corpse");
      return requests.front();
    }
    world.step(.05);
  }
  throw std::runtime_error("Mark did not finish within its exported activation interval");
}

void countdown_and_transfer() {
  auto world = fixture("garden", w::Rarity::super, true);
  const auto* corpse = world->players().find_account(core::AccountId(2));
  const auto old_life = corpse->life;
  require(!world->transfer_snapshot(corpse->account) &&
              !world->mark_transfer_snapshot(corpse->account, old_life) &&
              !world->detach_mark_transfer(corpse->account, old_life),
          "A dead player cannot transfer before a Mark finishes");
  steps(*world, 50);
  require(world->take_mark_requests().empty(), "Super Mark must charge for four seconds");
  const auto* caster = world->players().find_account(core::AccountId(1));
  world->bodies().find(caster->body)->position += core::Vec2{1000, 0};
  const auto request = activation(*world);
  require(request.account == core::AccountId(2) && request.connection == core::ConnectionId(2) &&
              request.life == old_life && request.source_account == core::AccountId(1) &&
              request.rarity == w::Rarity::super && request.confinement_seconds == 300,
          "Completed Mark must carry its exact target, caster and exported five minute confinement");
  require(world->players().find_life(old_life)->phase == sim::PlayerPhase::dead,
          "Cross-map Mark must retain the corpse until transfer commits");
  world->enqueue_join(request.account, core::ConnectionId(20));
  world->step(.05);
  auto transfer = world->mark_transfer_snapshot(request.account, request.life);
  require(transfer && transfer->connection == core::ConnectionId(20) &&
              transfer->health == transfer->max_health && transfer->health > 0 &&
              transfer->undead_remaining == 0 && transfer->unrevivable_remaining == 0 &&
              transfer->mana == 0,
          "Mark snapshot must use current reconnected authority, full health and clear corpse state");
  steps(*world, 140);
  require(world->take_mark_requests().empty(), "Other attached Marks must not duplicate completion");
  require(!world->detach_mark_transfer(request.account, core::LifeId(999)),
          "Mark transfer must reject a stale life");
  require(world->detach_mark_transfer(request.account, request.life) &&
              !world->bodies().find(corpse->body) &&
              world->players().find_account(request.account)->phase == sim::PlayerPhase::departed,
          "Committed Mark transfer must retire its corpse and authority");
  require(!world->mark_transfer_snapshot(request.account, request.life) &&
              !world->detach_mark_transfer(request.account, request.life),
          "A completed Mark transfer cannot be replayed against its old life");
}

void cancellation_and_rift() {
  auto world = fixture("garden", w::Rarity::super);
  steps(*world, 40);
  const auto* corpse = world->players().find_account(core::AccountId(2));
  world->enqueue_respawn(corpse->controller, corpse->life);
  steps(*world, 140);
  require(world->take_mark_requests().empty(), "Respawning before activation must cancel Mark");

  auto rescued = fixture("garden", w::Rarity::super);
  steps(*rescued, 40);
  const auto* caster = rescued->players().find_account(core::AccountId(1));
  corpse = rescued->players().find_account(core::AccountId(2));
  rescued->enqueue_rescue(caster->controller, caster->life, corpse->life);
  steps(*rescued, 140);
  require(rescued->take_mark_requests().empty() &&
              rescued->players().find_account(core::AccountId(2))->phase == sim::PlayerPhase::alive,
          "Yggdrasil revival must release an attached Mark");

  auto rift = fixture("rift", w::Rarity::unique);
  steps(*rift, 140);
  require(rift->take_mark_requests().empty(), "A charged Mark must not transfer a Rift corpse");
  corpse = rift->players().find_account(core::AccountId(2));
  const auto position = rift->bodies().find(corpse->body)->position;
  const auto petals = rift->petal_states();
  require(std::ranges::any_of(petals, [&](const auto& petal) {
            const auto* body = rift->bodies().find(petal.entity);
            return petal.kind == w::Petal::mark && body &&
                   (body->position - position).length() < .01;
          }), "Rift keeps the original Mark body attached after its activation delay");
}

void destruction_and_sacrifice() {
  auto destroyed = fixture("garden", w::Rarity::super);
  steps(*destroyed, 40);
  const auto petals = destroyed->petal_states();
  const auto mark = std::ranges::find_if(petals, [](const auto& petal) {
    return petal.kind == w::Petal::mark;
  });
  require(mark != petals.end() && destroyed->profile(mark->entity),
          "Attached Mark must retain its destructible petal body");
  destroyed->profile(mark->entity)->health = 0;
  steps(*destroyed, 70);
  require(destroyed->take_mark_requests().empty(),
          "Destroying an attached Mark must discard its accumulated activation time");
  activation(*destroyed);

  auto sacrificed = fixture("garden", w::Rarity::unique, false, true);
  core::EntityId summoned;
  for (const auto& event : sacrificed->events()) {
    if (event.template is<florr::world::event::Sacrifice>()) summoned = event.entity;
  }
  auto* mob = sacrificed->profile(summoned);
  require(mob && mob->health > 0, "Sacrifice fixture must retain its summoned mob");
  mob->damage = 0;
  mob->status.shock_until = sacrificed->elapsed() + 100;
  sacrificed->bodies().find(summoned)->position = {6000, 6000};
  steps(*sacrificed, 140);
  require(sacrificed->take_mark_requests().empty(),
          "A living Blood Sacrifice summon must prevent Mark from attaching");
  sacrificed->erase_entity(summoned);
  const auto request = activation(*sacrificed);
  require(request.account == core::AccountId(2),
          "Mark may attach after the Blood Sacrifice summon is gone");
}

void hel_revival_and_high_rarity_duration() {
  for (const auto rarity : {w::Rarity::eternal, w::Rarity::unique}) {
    auto world = fixture("hel", rarity);
    world->enqueue_talents(core::AccountId(2), {68, 84});
    const auto* corpse = world->players().find_account(core::AccountId(2));
    const auto old_life = corpse->life;
    const auto old_body = corpse->body;
    const auto old_position = world->bodies().find(old_body)->position;
    require(!world->mark_respawn(old_life), "Hel cannot revive an unfinished Mark");
    const auto request = activation(*world);
    require(request.confinement_seconds == 300,
            "Eternal and inherited Unique Marks must confine for five minutes");
    const auto reserved = world->available_mark_spawn(request.account);
    require(reserved && !world->mark_respawn(old_life, core::Vec2{-10, -10}) &&
                world->players().find_life(old_life)->phase == sim::PlayerPhase::dead,
            "An invalid reservation must leave the marked corpse untouched");
    require(world->mark_respawn(old_life, reserved), "A completed Hel Mark must revive in Hel");
    const auto* revived = world->players().find_account(request.account);
    const auto* body = world->bodies().find(revived->body);
    const auto* value = world->profile(revived->body);
    require(revived->life != old_life && revived->phase == sim::PlayerPhase::alive &&
                !world->bodies().find(old_body) && body && body->alive && value &&
                value->health == value->max_health && value->status.invulnerable_until > world->elapsed() &&
                (body->position - *reserved).length() < .001 &&
                (body->position - old_position).length() > 100 &&
                std::abs(world->view(body->id)->second_chance_cooldown_remaining - 30) < .001 &&
                !world->map().blocked(body->position, value->radius),
            "Hel Mark must create one full-health protected life at a random safe location");
    require(!world->mark_respawn(old_life), "An old Hel Mark cannot revive twice");
  }
}

void hel_random_entry_and_respawn() {
  auto world = fixture("hel", w::Rarity::common);
  const auto account = core::AccountId(3);
  world->enqueue_talents(account, {68});
  world->enqueue_loadout(account, {});
  world->enqueue_join(account, core::ConnectionId(3));
  world->step(.05);
  const auto* player = world->players().find_account(account);
  const auto initial_life = player->life;
  const auto initial = world->bodies().find(player->body)->position;
  require((initial - world->spawn_point()).length() > 100 &&
              std::abs(world->view(player->body)->second_chance_cooldown_remaining - 60) < .001,
          "A fresh Hel entry must use a random location and begin Second Chance cooldown");
  world->enqueue_join(account, core::ConnectionId(30));
  world->step(.05);
  player = world->players().find_account(account);
  require(player->life == initial_life &&
              std::abs(world->view(player->body)->second_chance_cooldown_remaining - 59.95) < .001,
          "Reattaching the same Hel life must preserve its running Second Chance cooldown");
  world->enqueue_kill(initial_life);
  world->step(.05);
  world->enqueue_respawn(player->controller, initial_life);
  world->step(.05);
  player = world->players().find_account(account);
  const auto* body = world->bodies().find(player->body);
  const auto* value = world->profile(player->body);
  require(player->phase == sim::PlayerPhase::alive && player->life != initial_life &&
              body && value && value->health == value->max_health &&
              (body->position - initial).length() > 100 &&
              (body->position - world->spawn_point()).length() > 100 &&
              std::abs(world->view(body->id)->second_chance_cooldown_remaining - 60) < .001 &&
              !world->map().blocked(body->position, value->radius),
          "Ordinary Hel respawn must randomize its location and restart Second Chance cooldown");

  w::WorldInstance destination(core::WorldInstanceId(102), world->map_resource(), 19, catalog());
  auto incoming = world->transfer_snapshot(account);
  require(incoming && world->detach_transfer(account, incoming->life),
          "Hel entry cooldown transfer fixture must have one source authority");
  incoming->second_chance_remaining = 0;
  const auto reserved = destination.available_mark_spawn(account);
  require(reserved && destination.accept_transfer(*incoming, *reserved),
          "A fresh Hel transfer life must be accepted at the reserved spawn");
  const auto* transferred = destination.players().find_account(account);
  require(std::abs(destination.view(transferred->body)->second_chance_cooldown_remaining - 60) < .001,
          "Cross-map Hel entry must start the talent's full Second Chance cooldown");
}
}  // namespace

int main() {
  try {
    countdown_and_transfer();
    cancellation_and_rift();
    destruction_and_sacrifice();
    hel_revival_and_high_rarity_duration();
    hel_random_entry_and_respawn();
    std::cout << "Mark lifecycle checks passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "FAIL: " << error.what() << '\n';
    return 1;
  }
}
