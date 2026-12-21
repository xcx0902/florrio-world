#include "core/json.hpp"
#include "world/world_event_debug.hpp"
#include "world/world_instance.hpp"

#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <string>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
int failures{};
void check(bool condition, const char* message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
std::unique_ptr<w::WorldInstance> make_world() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3200,3200],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":3100,"y":3100,"width":200,"height":200,"center":[3200,3200],
                    "shape":{"kind":"rectangle","points":[[3100,3100],[3300,3100],[3300,3300],[3100,3300]]}}]
  })");
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(94),
                                                  std::move(map), 7, catalog());
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(.03);
  return result;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
void approach_and_strafe() {
  for (const auto kind : {w::Mob::mantis, w::Mob::wasp}) {
    auto world = make_world();
    const auto flower = player(*world).body;
    world->profile(flower)->status.invulnerable_until = 100;
    const auto origin = world->bodies().find(flower)->position;
    const auto mob = world->spawn_mob_from_catalog(kind, w::Rarity::common,
                                                   origin - core::Vec2{500, 0});
    world->profile(mob)->damage = 0;
    world->step(.03);
    // Mantis locks immediately. Sample free movement between its bursts.
    if (kind == w::Mob::mantis) {
      for (unsigned tick = 0; tick < 60; ++tick) {
        world->step(.03);
        for (const auto& view : world->visible_entities()) {
          if (view.projectile_source == mob) world->erase_entity(view.id);
        }
      }
    }
    world->bodies().find(mob)->position = origin - core::Vec2{800, 0};
    auto previous = world->bodies().find(mob)->position;
    world->step(.03);
    check(world->bodies().find(mob)->position.x > previous.x,
          "a distant shooter advances toward its target");
    const double standoff = 500 + world->profile(mob)->radius + world->profile(flower)->radius;
    world->bodies().find(mob)->position = origin - core::Vec2{standoff - 30, 0};
    bool tangent{};
    const unsigned free_ticks = kind == w::Mob::mantis ? 32 : 16;
    for (unsigned tick = 0; tick < free_ticks; ++tick) {
      previous = world->bodies().find(mob)->position;
      world->step(.03);
      const auto* body = world->bodies().find(mob);
      const auto toward = core::normalized_or(origin - body->position, {1, 0}, 1e-9);
      const auto travel = body->position - previous;
      if (std::abs(travel.length() / .03 - 50) < 5 && body->facing.dot(toward) > .99 &&
          std::abs(travel.dot(toward)) < .12) tangent = true;
    }
    check(tangent, "nearby shooters strafe at about 50 while their heads track the target");
  }
}
void wasp_windup_and_recoil() {
  auto world = make_world();
  const auto flower = player(*world).body;
  world->profile(flower)->status.invulnerable_until = 100;
  const auto center = world->bodies().find(flower)->position;
  const auto wasp = world->spawn_mob_from_catalog(w::Mob::wasp, w::Rarity::common,
      center - core::Vec2{500, 0});
  world->profile(wasp)->status.slow_factor = 0;
  world->profile(wasp)->status.slow_until = 100;
  world->step(.01);
  world->bodies().find(wasp)->position = center - core::Vec2{750, 0};
  double windup{}, release{};
  core::Vec2 shot;
  for (unsigned tick = 0; tick < 120 && release == 0; ++tick) {
    const auto before = world->bodies().find(wasp)->position;
    world->step(.01);
    for (const auto& event : world->events()) {
      if (event.entity != wasp) continue;
      if (event.template is<florr::world::event::MobShotWindup>() && windup == 0) {
        windup = world->elapsed();
        shot = world->bodies().find(wasp)->facing * -1;
      }
      if (event.template is<florr::world::event::MobAttack>() && release == 0) {
        release = world->elapsed();
        const double travel = (world->bodies().find(wasp)->position - before).dot(shot);
        check(std::abs(travel + 400 * .125 * (1 - std::pow(.992, 10))) < 1e-6,
              "Wasp's 400 recoil already moves its body on the release frame");
      }
    }
  }
  check(windup > 0 && std::abs(release - windup - .2) < 1e-6,
        "Wasp can begin firing beyond 620 and releases after its .2-second turn");
  check(world->bodies().find(wasp)->facing.dot(shot) < -.99,
        "Wasp holds its locked rear-facing direction at release");
  for (unsigned tick = 0; tick < 12; ++tick) world->step(.01);
  check(world->bodies().find(wasp)->facing.dot(shot) > .99,
        "Wasp resumes target facing after the total .3-second hold");
}
void shooter_lock_hysteresis() {
  for (const auto kind : {w::Mob::mantis, w::Mob::wasp}) {
    for (const auto rarity : {w::Rarity::common, w::Rarity::legendary}) {
      auto world = make_world();
      const auto flower = player(*world).body;
      world->profile(flower)->status.invulnerable_until = 100;
      const auto center = world->bodies().find(flower)->position;
      const double acquisition = rarity == w::Rarity::common ? 500 : 1500;
      const double retained = rarity == w::Rarity::common ? 800 : 2200;
      const double escaped = rarity == w::Rarity::common ? 1100 : 3100;
      const auto mob = world->spawn_mob_from_catalog(kind, rarity,
          center - core::Vec2{retained, 0});
      auto* profile = world->profile(mob);
      profile->damage = 0;
      profile->status.slow_factor = 0;
      profile->status.slow_until = 100;
      const auto place_at = [&](double distance) {
        // Invulnerability preserves health, but real peas can still knock
        // the flower back. All range assertions follow its current centre.
        world->bodies().find(mob)->position =
            world->bodies().find(flower)->position - core::Vec2{distance, 0};
      };
      const auto verify = [&](bool condition, const char* message) {
        if (!condition) {
          const auto* source = world->bodies().find(mob);
          const auto* target = world->bodies().find(flower);
          std::cerr << "lock diagnostic: " << (kind == w::Mob::mantis ? "Mantis" : "Wasp")
                    << '/' << (rarity == w::Rarity::common ? "Common" : "Legendary")
                    << " state=" << static_cast<int>(world->view(mob)->mob_state)
                    << " source=" << source->position.x << ',' << source->position.y
                    << " flower=" << target->position.x << ',' << target->position.y
                    << " distance=" << (target->position-source->position).length()
                    << " health=" << world->profile(flower)->health
                    << " alive=" << target->alive << " invisible=" << world->profile(flower)->invisible
                    << " elapsed=" << world->elapsed() << '\n';
          for (const auto& event : world->events()) {
            if (event.entity == mob && event.template is<florr::world::event::MobDisengage>()) {
              std::cerr << event.tick << ' ' << world_event_name(event) << ' ' << describe_world_event(event).value << ' ' << describe_world_event(event).cause << '\n';
            }
          }
        }
        check(condition, message);
      };
      world->step(.03);
      verify(world->view(mob)->mob_state == 0,
            "an idle shooter does not acquire a flower in its wider retention band");
      place_at(acquisition);
      world->step(.03);
      if (rarity == w::Rarity::legendary) world->step(.03);  // Half-rate AI can skip one tick.
      verify(world->view(mob)->mob_state == 1,
            "Common and Legendary shooters acquire flowers at their recorded body-size range");
      for (unsigned tick = 0; tick < 300; ++tick) {
        // Hold the observed distance while attacks/recoil continue normally.
        // Nine seconds rules out the former six-second acquisition-radius timer.
        place_at(retained);
        world->step(.03);
        verify(world->view(mob)->mob_state == 1,
              "a shooter keeps its flower outside acquisition range without a timed drop");
      }
      place_at(escaped);
      world->step(.03);
      verify(world->view(mob)->mob_state == 0,
            "escaping the wider retention range releases the lock immediately");
      place_at(retained);
      world->step(.03);
      verify(world->view(mob)->mob_state == 0,
            "losing a lock does not permit reacquisition in the retention-only band");
      place_at(acquisition);
      world->step(.03);
      if (rarity == w::Rarity::legendary) world->step(.03);  // 1500 units is half rate.
      verify(world->view(mob)->mob_state == 1, "entering sight reacquires the flower");
      world->profile(flower)->invisible = true;
      world->step(.03);
      verify(world->view(mob)->mob_state == 0,
            "range hysteresis does not preserve an invisible target");
    }
  }
}
void natural_standoff_keeps_lock() {
  for (const auto kind : {w::Mob::mantis, w::Mob::wasp}) {
    auto world = make_world();
    const auto flower = player(*world).body;
    world->profile(flower)->status.invulnerable_until = 100;
    const auto center = world->bodies().find(flower)->position;
    const auto mob = world->spawn_mob_from_catalog(kind, w::Rarity::common,
        center - core::Vec2{500, 0});
    world->profile(mob)->damage = 0;
    world->step(.03);
    const double distance = 500 + world->profile(mob)->radius + world->profile(flower)->radius;
    world->bodies().find(mob)->position = center - core::Vec2{distance, 0};
    for (unsigned tick = 0; tick < 300; ++tick) {
      world->step(.03);
      check(world->view(mob)->mob_state == 1,
            "normal strafing, windup and recoil never cancel a stationary flower's lock");
    }
  }
}
core::Vec2 point(const core::JsonValue& value) {
  return {value.at(0).as_number(), value.at(1).as_number()};
}
void mantis_burst_in_retention_band() {
  auto world = make_world();
  const auto flower = player(*world).body;
  world->profile(flower)->status.invulnerable_until = 100;
  const auto center = world->bodies().find(flower)->position;
  const auto source = center - core::Vec2{500, 0};
  const auto mantis = world->spawn_mob_from_catalog(w::Mob::mantis, w::Rarity::common, source);
  world->profile(mantis)->status.slow_factor = 0;
  world->profile(mantis)->status.slow_until = 100;
  std::set<core::EntityId> observed;
  unsigned shots{};
  constexpr double dt = .01;
  const double decay = std::pow(.992, dt*1000);
  for (unsigned tick = 0; tick < 180 && shots < 3; ++tick) {
    world->bodies().find(mantis)->position = source;
    world->step(dt);
    std::vector<core::EntityId> consumed;
    for (const auto& view : world->visible_entities()) {
      if (view.native_projectile_type != 6 || view.projectile_source != mantis ||
          !observed.insert(view.id).second) continue;
      ++shots;
      const auto* payload = world->profile(view.id);
      check(std::abs((view.position-source).length() -
                     (600*dt + 1400*.125*(1-decay))) < 1e-6,
            "Mantis peas start at the previous source centre and advance on their birth tick");
      check(std::abs(payload->velocity.length() - (600+1400*decay)) < 1e-6,
            "Mantis pea launch boost starts at 2000 and decays toward cruise 600");
      consumed.push_back(view.id);
    }
    for (const auto id : consumed) world->erase_entity(id);
    if (shots > 0) {
      world->bodies().find(flower)->position = source + core::Vec2{shots == 1 ? 800.0 : 970.0, 0};
    }
  }
  check(shots == 3,
        "Mantis completes its three-pea burst as its flower retreats beyond the former 620 cap");
  check(world->view(mantis)->mob_state == 1,
        "a retreating flower remains locked while the last pea is emitted in the retention band");
}
void recorded_mantis_flight() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/jungle-mantis-flight.json");
  double maximum_error{};
  for (const auto& flight : fixture.at("flights").items()) {
    auto world = make_world();
    const auto& previous = flight.at("sourcePrevious");
    const auto initial = point(previous.at("position"));
    const auto& rows = flight.at("samples").items();
    const double angle = rows.front().at("angleU16").as_number() * 2*std::acos(-1.0) / 65536;
    const core::Vec2 aim{std::cos(angle), std::sin(angle)};
    const auto shot = world->spawn_entity(w::EntityKind::projectile, "Mantis", {2000, 2000}, 7, 100);
    auto* payload = world->profile(shot);
    payload->petal = w::Petal::peas;
    payload->native_projectile_type = 6;
    payload->hostile = true;
    payload->lifetime = 3;
    payload->projectile_heading = aim;
    payload->projectile_cruise_speed = 600;
    payload->projectile_speed_response = 8;
    payload->velocity = aim*2000;
    double previous_time = previous.at("serverSeconds").as_number();
    for (const auto& row : rows) {
      const double time = row.at("serverSeconds").as_number();
      world->step(time-previous_time);
      previous_time = time;
      const auto expected = core::Vec2{2000, 2000} + point(row.at("position")) - initial;
      maximum_error = std::max(maximum_error,
          (world->bodies().find(shot)->position-expected).length());
    }
  }
  check(maximum_error < .1,
        "six real Mantis pea launch windows reproduce native positions within quantization error");
}
void recorded_wasp_flight() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/jungle-wasp-flight.json");
  const auto& rows = fixture.at("samples").items();
  const double release = rows.front().at("serverSeconds").as_number();
  const double birth = fixture.at("birth").at("serverSeconds").as_number();
  const double launch_dt = release - fixture.at("previousReleaseClock").as_number();
  const double angle = rows.front().at("angleU16").as_number() * 2 * std::acos(-1.0) / 65536;
  const core::Vec2 aim{std::cos(angle), std::sin(angle)};
  auto world = make_world();
  const auto initial = point(rows.front().at("position"));
  const auto shot = world->spawn_entity(w::EntityKind::projectile, "Wasp", {2000, 2000}, 13.2, 100);
  auto* payload = world->profile(shot);
  payload->petal = w::Petal::missile;
  payload->native_projectile_type = 7;
  payload->hostile = true;
  payload->lifetime = 3;
  payload->projectile_heading = aim;
  payload->projectile_cruise_speed = 600;
  payload->projectile_curve_amplitude = 1;
  payload->projectile_curve_frequency = 300 / fixture.at("bodyRadius").as_number();
  payload->projectile_curve_phase = (release - birth) * payload->projectile_curve_frequency;
  payload->projectile_age = launch_dt;
  payload->petal_projectile_inertia = aim * (1400 * std::pow(.992, launch_dt * 1000));
  payload->velocity = aim * 2000;
  double previous_time = release;
  double maximum_error{};
  for (std::size_t index = 1; index < rows.size(); ++index) {
    const auto& row = rows[index];
    const double time = row.at("serverSeconds").as_number();
    world->step(time - previous_time);
    previous_time = time;
    const auto expected = core::Vec2{2000, 2000} + point(row.at("position")) - initial;
    maximum_error = std::max(maximum_error,
        (world->bodies().find(shot)->position - expected).length());
    const double facing = row.at("angleU16").as_number() * 2 * std::acos(-1.0) / 65536;
    check(world->bodies().find(shot)->facing.dot({std::cos(facing), std::sin(facing)}) > .999,
          "native missile facing combines curved cruise with straight inertia");
  }
  check(maximum_error < 2,
        "mounted-clock curve and launch boost reproduce the recorded Wasp trajectory");
}
}  // namespace

int main() {
  approach_and_strafe();
  wasp_windup_and_recoil();
  shooter_lock_hysteresis();
  natural_standoff_keeps_lock();
  mantis_burst_in_retention_band();
  recorded_mantis_flight();
  recorded_wasp_flight();
  return failures ? 1 : 0;
}
