#include "app/world_projection.hpp"
#include "wire/scoreboard_projection.hpp"
#include "wire/projection.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>

using namespace florr;
namespace {
void check(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
std::shared_ptr<const world::WorldCatalog> catalog() {
  static const auto value = [] {
    auto result = std::make_shared<world::WorldCatalog>(world::WorldCatalog::load(
        std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
    auto& rock = const_cast<world::MobDefinition&>(result->mob(world::Mob::rock));
    for (auto& drop : rock.drops) for (auto& row : drop.chances) {
      row.fill(0);
      row[0] = 1;
    }
    return result;
  }();
  return value;
}
world::GardenMap map(const std::string& name = "hel") {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"hel-scoreboard"},"grid":{"width":128,"height":128,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "spawn":[512,512],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[]})");
}
struct Fixture {
  world::WorldInstance instance{core::WorldInstanceId(1), map(), 42, catalog()};
  std::vector<world::MobDefeat> defeats;
  explicit Fixture(unsigned count = 1) {
    for (unsigned i = 1; i <= count; ++i) {
      instance.enqueue_loadout(core::AccountId(i), {});
      instance.enqueue_join(core::AccountId(i), core::ConnectionId(i));
    }
    instance.step(.05);
    for (const auto& [account, player] : instance.players().records()) {
      instance.bodies().find(player.body)->position = {512 + account.value() * 100.0, 512};
      auto* value = instance.profile(player.body);
      value->name = "Player " + std::to_string(account.value());
      value->status.invulnerable_until = 1e9;
    }
    instance.set_mob_defeat_handler([this](const auto& defeat) {
      defeats.push_back(defeat);
      return true;
    });
  }
  const sim::PlayerRecord& player(unsigned account) const {
    return *instance.players().find_account(core::AccountId(account));
  }
  std::uint64_t score(unsigned account) const {
    return instance.profile(player(account).body)->hel_score;
  }
  core::EntityId mob(double health = 1000) {
    const auto id = instance.spawn_mob(world::Mob::rock, {4096, 4096}, 30, health);
    instance.profile(id)->damage = instance.profile(id)->armor = 0;
    return id;
  }
  void damage(unsigned account, core::EntityId target, double amount) {
    const auto shot = instance.spawn_entity(world::EntityKind::projectile, "Score fixture",
        instance.bodies().find(target)->position, 1, 1,
        core::AccountId(account), player(account).life);
    instance.profile(shot)->damage = amount;
    instance.profile(shot)->lifetime = instance.elapsed() + 1;
    instance.step(.01);
  }
};
void eligibility_and_no_squad_sharing() {
  Fixture f(6);
  const auto stale_squad = [](core::AccountId) {
    return std::vector{core::AccountId(1), core::AccountId(2), core::AccountId(3),
                       core::AccountId(4), core::AccountId(5), core::AccountId(6)};
  };
  f.instance.set_squad_handler(stale_squad);
  f.instance.set_loot_squad_reader(stale_squad);
  const auto mob = f.mob();
  const std::array damage{300., 250., 200., 150., 50., 49.};
  for (unsigned i = 1; i <= damage.size(); ++i) f.damage(i, mob, damage[i - 1]);
  f.instance.profile(mob)->health = 0;
  f.instance.step(.01);
  check(f.defeats.size() == 4, "Hel XP must retain the ordinary four-place contribution limit");
  const auto xp = f.defeats.front().experience;
  check(xp > 0, "Score fixture needs nonzero catalogue XP");
  for (unsigned i = 1; i <= 6; ++i)
    check(f.score(i) == (i <= 4 ? xp : 0),
          "Hel score must give full mob XP to the same qualifiers as loot, without squad expansion");
  std::set<core::AccountId> owners;
  for (const auto& drop : f.instance.drops()) owners.insert(drop.owner);
  check(owners == std::set{core::AccountId(1), core::AccountId(2), core::AccountId(3),
                           core::AccountId(4)}, "Score and guaranteed private loot recipients diverged");
  const auto uncredited = f.mob(100);
  f.instance.profile(uncredited)->health = 0;
  f.instance.step(.01);
  const auto below = f.mob(100);
  f.damage(5, below, 4.99);
  f.instance.profile(below)->health = 0;
  f.instance.step(.01);
  check(f.defeats.size() == 4 && f.score(5) == 0,
        "Wild deaths and sub-threshold damage must not award score");
  const auto threshold = f.mob(100);
  f.damage(5, threshold, 5);
  f.instance.profile(threshold)->health = 0;
  f.instance.step(.01);
  check(f.score(5) == xp && f.score(6) == 0 && f.defeats.size() == 5,
        "A qualifying player keeps score after a non-player final blow");
}
void retries_and_lifecycle() {
  Fixture f;
  bool commit{};
  std::vector<std::string> attempts;
  f.instance.set_mob_defeat_handler([&](const auto& defeat) {
    attempts.push_back(defeat.key);
    return commit;
  });
  f.damage(1, f.mob(100), 100);
  const auto earned = f.score(1);
  check(earned > 0 && attempts.size() == 1, "Defeat must add score before durable XP completes");
  f.instance.step(.5);
  check(f.score(1) == earned && attempts.size() == 2 && attempts[0] == attempts[1],
        "An XP retry must not repeat score or change its operation key");
  f.instance.enqueue_kill(f.player(1).life);
  f.instance.step(.01);
  check(f.score(1) == 0 && f.instance.hel_scoreboard().alive == 0,
        "Death must clear score and remove the player from the alive table");
  f.instance.enqueue_respawn(core::ConnectionId(1), f.player(1).life);
  f.instance.step(.01);
  commit = true;
  f.instance.step(.5);
  check(f.score(1) == 0 && f.instance.hel_scoreboard().alive == 1,
        "A pending old-life XP commit must not add score to a respawned flower");
  f.instance.profile(f.player(1).body)->hel_score = 42;
  f.instance.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::disconnected);
  f.instance.step(.01);
  check(f.score(1) == 42 && f.instance.hel_scoreboard().alive == 1,
        "A short disconnect must retain the living body and its score");
  f.instance.enqueue_join(core::AccountId(1), core::ConnectionId(2));
  f.instance.step(.01);
  check(f.score(1) == 42, "Reattaching must preserve score");
  f.instance.enqueue_leave(core::ConnectionId(2), sim::LeaveKind::voluntary);
  f.instance.step(.01);
  check(f.instance.hel_scoreboard().alive == 0, "Leaving Hel must remove the score entry");
  f.instance.enqueue_join(core::AccountId(1), core::ConnectionId(3));
  f.instance.step(.01);
  check(f.score(1) == 0, "A new Hel run must start at zero");
  f.instance.profile(f.player(1).body)->hel_score = std::numeric_limits<std::uint64_t>::max() - 1;
  f.damage(1, f.mob(100), 100);
  check(f.score(1) == std::numeric_limits<std::uint64_t>::max(), "Score must saturate without wrapping");
}
void high_rarity_and_dead_contributors() {
  for (const auto rarity : {world::Rarity::super, world::Rarity::eternal}) {
    Fixture f(18);
    const auto mob = f.instance.spawn_mob_from_catalog(world::Mob::rock, rarity, {4096, 4096});
    auto* value = f.instance.profile(mob);
    value->health = value->max_health = 1000;
    value->armor = value->damage = 0;
    for (unsigned i = 1; i <= 18; ++i) f.damage(i, mob, 11);
    f.instance.profile(mob)->health = 0;
    f.instance.step(.01);
    const unsigned winners = rarity == world::Rarity::eternal ? 18 : 15;
    check(f.defeats.size() == winners,
          "Super score must retain fifteen qualifiers; Eternal must retain every 1% qualifier");
    const auto xp = f.defeats.front().experience;
    for (unsigned i = 1; i <= 18; ++i)
      check(f.score(i) == (i <= winners ? xp : 0), "High-rarity score diverged from XP recipients");
  }
  Fixture f;
  const auto mob = f.mob(100);
  f.damage(1, mob, 10);
  f.instance.enqueue_kill(f.player(1).life);
  f.instance.step(.01);
  f.instance.profile(mob)->health = 0;
  f.instance.step(.01);
  check(f.defeats.size() == 1 && f.score(1) == 0 && f.instance.hel_scoreboard().leaders.empty(),
        "A dead contributor retains normal account XP without recreating a dead-life score entry");
}
void transfers_and_rollback() {
  Fixture f;
  auto& hel = f.instance;
  const core::AccountId account(1);
  hel.profile(f.player(1).body)->hel_score = 1234;
  const auto rollback = hel.transfer_snapshot(account);
  check(rollback && hel.detach_transfer(account, rollback->life) &&
            hel.accept_transfer(*rollback, rollback->position), "Cannot simulate refused-transfer rollback");
  check(f.score(1) == 1234 && hel.hel_scoreboard().alive == 1,
        "Rolling a refused transfer back into Hel must retain the run's score");
  world::WorldInstance garden(core::WorldInstanceId(2), map("garden"), 5, catalog());
  const auto outbound = hel.transfer_snapshot(account);
  check(outbound && hel.detach_transfer(account, outbound->life) &&
            garden.accept_transfer(*outbound, {512, 512}), "Cannot transfer from Hel to Garden");
  const auto* traveler = garden.players().find_account(account);
  check(garden.profile(traveler->body)->hel_score == 0 && hel.hel_scoreboard().alive == 0,
        "A committed departure must end the Hel score run");
  const auto inbound = garden.transfer_snapshot(account);
  check(inbound && garden.detach_transfer(account, inbound->life) &&
            hel.accept_transfer(*inbound, {512, 512}), "Cannot return to Hel");
  check(f.score(1) == 0, "Returning to Hel must not restore the previous run's score");
}
void ranking_and_frozen_projection() {
  Fixture f(13);
  for (unsigned i = 1; i <= 13; ++i) {
    f.instance.profile(f.player(i).body)->hel_score = (14 - i) * 1000;
    f.instance.bodies().find(f.player(i).body)->position = i == 13
        ? core::Vec2{512, 512} : core::Vec2{7000, 7000};
  }
  f.instance.profile(f.player(2).body)->hel_score = f.score(1);
  auto board = f.instance.hel_scoreboard();
  check(board.alive == 13 && board.leaders.size() == 9 &&
            board.leaders[0].account == core::AccountId(1) &&
            board.leaders[1].account == core::AccountId(2),
        "The top nine must sort by exact score and use stable account order for ties");
  app::LogicalSession state;
  state.world = &f.instance;
  state.account = core::AccountId(13);
  state.life = f.player(13).life;
  state.body = f.player(13).body;
  state.playing = true;
  const world::WorldSnapshot frozen(f.instance, 0,
      world::SnapshotSelection{{state.body}, {{state.account, {512, 512},
          app::world_interest_extents(state), {state.body}}}});
  state.publication_snapshot = &frozen;
  f.instance.profile(f.player(1).body)->hel_score = 0;
  f.instance.profile(f.player(1).body)->name = "Changed after freeze";
  check(!frozen.find_view(f.player(1).body) &&
            world::WorldRead(&f.instance, &frozen)->hel_scoreboard().leaders[0].score == 13000,
        "Frozen leaderboard must own distant leaders independently of AOI and live state");
  app::PhaseDurations phases;
  app::PublishViews views(app::published_world(state));
  auto records = app::world_baseline_records(state, phases, true, views);
  std::vector<wire::ScoreboardEntry> rows;
  for (const auto& entry : board.leaders)
    rows.push_back({state.hel_score_handles.at(entry.account), wire::native_score(entry.score), entry.name});
  rows.push_back({state.entity_handle, 1000, "Player 13"});
  const auto expected = wire::scoreboard_delta(state.hel_scoreboard_handle, rows, 13);
  check(std::ranges::find(records, expected) != records.end() && state.wire_handles.size() == 1 &&
            state.hel_score_handles.size() == 9,
        "Native table must include nine distant leaders plus self without adding distant world entities");
  const auto stable_aliases = state.hel_score_handles;
  std::vector<app::Bytes> commands;
  records = app::world_delta_records(state, phases, views, commands);
  check(std::ranges::find(records, expected) == records.end() && state.hel_score_handles == stable_aliases,
        "An unchanged scoreboard must retain aliases and avoid retransmission");
  records = app::world_baseline_records(state, phases, true, views);
  check(std::ranges::find(records, expected) != records.end(),
        "A full baseline must resend an unchanged scoreboard");
  state.publication_snapshot = nullptr;
  const auto retired = stable_aliases.at(core::AccountId(1));
  app::PublishViews live(f.instance);
  records = app::world_delta_records(state, phases, live, commands);
  check(!state.hel_score_handles.contains(core::AccountId(1)) &&
            std::ranges::find(state.pending_deletions, retired) != state.pending_deletions.end() &&
            state.allocated_handles.contains(retired),
        "A leader leaving the top nine must queue its alias for acknowledged retirement");
  app::recycle_wire_handles(state, state.pending_deletions);
  state.pending_deletions.clear();
  check(!state.allocated_handles.contains(retired) && !state.reusable_handles.empty(),
        "Acknowledged alias retirement must release the handle");
  const auto table = state.hel_scoreboard_handle;
  const auto aliases = state.hel_score_handles;
  std::vector<std::uint32_t> deleted;
  app::collect_region_deletions(state, deleted);
  check(!state.hel_scoreboard_handle && state.hel_score_handles.empty() &&
            state.last_hel_scoreboard.empty() && std::ranges::find(deleted, table) != deleted.end(),
        "Region cleanup must remove the native scoreboard");
  for (const auto& [body, handle] : aliases)
    check(std::ranges::find(deleted, handle) != deleted.end(), "Region cleanup leaked a scoreboard alias");
  world::WorldInstance garden(core::WorldInstanceId(2), map("garden"), 1, catalog());
  check(garden.hel_scoreboard().leaders.empty(), "Hel scoreboard must not appear on other maps");
}
std::string hex(const app::Bytes& bytes) {
  std::ostringstream out;
  out << std::hex << std::setfill('0');
  for (const auto value : bytes) out << std::setw(2) << unsigned(value);
  return out.str();
}
void fixtures() {
  const auto maximum = std::numeric_limits<std::uint32_t>::max();
  const std::array rows{wire::ScoreboardEntry{32769, 123456789, "自己🌸"},
      wire::ScoreboardEntry{32776, maximum, "A long native scoreboard name"}};
  const std::array initial{wire::player_score_delta(32769, 123456789),
                            wire::scoreboard_delta(32775, rows, 12)};
  const std::array updated{wire::player_score_delta(32769, std::numeric_limits<std::uint64_t>::max()),
                            wire::scoreboard_delta(32775, std::span(rows).subspan(1), 1)};
  const std::array empty{wire::scoreboard_delta(32775, {}, 0)};
  const auto emit = [](const char* name, const auto& bytes, bool comma = true) {
    std::cout << (comma ? "," : "") << '"' << name << "\":\"" << hex(bytes) << '"';
  };
  std::cout << '{';
  emit("initial", wire::snapshot_frame(1, 1, 0, {}, initial), false);
  emit("updated", wire::snapshot_frame(1, 2, 0, {}, updated));
  emit("empty", wire::snapshot_frame(1, 3, 0, {}, empty));
  emit("deleted", wire::snapshot_frame(1, 4, 0, std::array<std::uint32_t, 1>{32775}, {}));
  std::cout << "}\n";
}
}  // namespace
int main(int argc, char** argv) {
  try {
    if (argc == 2 && std::string_view(argv[1]) == "--emit-fixtures") { fixtures(); return 0; }
    eligibility_and_no_squad_sharing();
    retries_and_lifecycle();
    high_rarity_and_dead_contributors();
    transfers_and_rollback();
    ranking_and_frozen_projection();
    std::cout << "Hel score eligibility, lifecycle, frozen ranking and native projection passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
