#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/fixture_names.hpp"
#include "world/interactions.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <utility>

namespace florr::world {

namespace {
std::uint64_t first_life(core::WorldInstanceId id) {
  if (!id.valid() || id.value() > 0xffff'ffffULL) {
    throw std::invalid_argument("World identity exceeds life namespace");
  }
  return ((id.value() - 1) << 32) + 1;
}

}  // namespace

WorldInstance::WorldInstance(core::WorldInstanceId id, GardenMap map, std::uint64_t seed,
                             std::shared_ptr<const WorldCatalog> catalog)
    : WorldInstance(id, std::make_shared<const GardenMap>(std::move(map)), seed,
                    std::move(catalog)) {}

WorldInstance::WorldInstance(core::WorldInstanceId id, std::shared_ptr<const GardenMap> map,
                             std::uint64_t seed, std::shared_ptr<const WorldCatalog> catalog)
    : id_(id), map_(std::move(map)), catalog_(std::move(catalog)), lives_(first_life(id)),
      store_(id), authority_(store_, 4096), players_(store_, authority_, id_, lives_), rng_(seed),
      drop_epoch_("replay-" + std::to_string(id.value()) + "-" + std::to_string(seed)),
      entity_index_(map_ ? map_->bounds() : core::Aabb{}, 16, 8),
      entity_query_index_(map_ ? map_->bounds() : core::Aabb{}, 16, 8),
      snapshot_grid_(entity_index_.bounds()) {
  if (!id_.valid() || !map_ || !catalog_) {
    throw std::invalid_argument("WorldInstance requires an identity, map and content catalog");
  }
  store_.set_erase_handler([this](core::EntityId entity) {
    orphaned_entities_.push_back(entity);
    // PlayerRegistry owns a few direct erase paths. Keep the broad phase in
    // sync immediately; WorldInstance-owned erases refresh after their cleanup.
    refresh_entity_query_entry(entity);
  });
  rebuild_spawn_slots();
  authority_.set_movement_filter([this](core::EntityId body, core::Vec2 from, core::Vec2 target) {
    const auto* profile_value = profile(body);
    const double radius = profile_value ? profile_value->radius : player_radius;
    return map_->resolve_move(from, target - from, radius);
  });
}

void WorldInstance::rebuild_spawn_slots() {
  extra_spawn_areas_.clear();
  if (map_->map_id() == "jungle") {
    bool has_super_dummy = false;
    bool has_eternal_dummy = false;
    for (const auto& area : map_->spawn_areas()) {
      if (!area.point_spawn || area.mobs.size() != 1 ||
          area.mobs.front().map_object != MapObjectKind::target_dummy) {
        continue;
      }
      if (area.force_rarity == Rarity::super) has_super_dummy = true;
      if (area.force_rarity == Rarity::eternal) has_eternal_dummy = true;
    }
    if (has_super_dummy && !has_eternal_dummy) {
      // Place an Eternal Target Dummy above the Jungle Super Target Dummy
      // matching the Ultra->Super edge spacing (~1990) and left wall clearance (~777).
      constexpr core::Vec2 eternal_dummy_position{24550.0, 11920.0};
      MapSpawnArea eternal_dummy;
      eternal_dummy.bounds = core::aabb_around(eternal_dummy_position, 0);
      eternal_dummy.points = {eternal_dummy_position};
      eternal_dummy.mobs = {{Mob::none, 1.0, "dummy", MapObjectKind::target_dummy}};
      eternal_dummy.area = 0.0;
      eternal_dummy.density = 0.0;
      eternal_dummy.difficulty = 0.0;
      eternal_dummy.team = 0;
      eternal_dummy.extra_spawn_delay = 0.0;
      eternal_dummy.id = "jungle/12/eternal_dummy";
      eternal_dummy.force_rarity = Rarity::eternal;
      eternal_dummy.shape = {MapShape::Point{eternal_dummy_position}};
      eternal_dummy.point_spawn = true;
      extra_spawn_areas_.push_back(std::move(eternal_dummy));
    }
  }
  spawn_slots_.clear();
  spawn_slots_.reserve(map_->spawn_areas().size() + extra_spawn_areas_.size());
  for (const auto& area : map_->spawn_areas()) {
    spawn_slots_.push_back({&area, area.extra_spawn_delay});
  }
  for (const auto& area : extra_spawn_areas_) {
    spawn_slots_.push_back({&area, area.extra_spawn_delay});
  }
  refresh_spawn_capacities();
}

void WorldInstance::set_spawn_area_settings(std::uint32_t area_per_mob,
                                           std::map<std::string, std::uint32_t> overrides) {
  if (!area_per_mob || std::ranges::any_of(overrides, [](const auto& entry) {
        return entry.first.empty() || !entry.second;
      })) {
    throw std::invalid_argument("Invalid spawn area per mob");
  }
  spawn_area_settings_->area_per_mob = area_per_mob;
  spawn_area_settings_->overrides = std::move(overrides);
  refresh_spawn_capacities();
}

void WorldInstance::refresh_spawn_capacities() {
  const auto custom = spawn_area_settings_->overrides.find(map_->map_id());
  const double area_per_mob = custom == spawn_area_settings_->overrides.end()
                                  ? spawn_area_settings_->area_per_mob : custom->second;
  // Preserve live populations and timers when changing the target. Body segments
  // do not consume independent natural-spawn slots; fixed encounters keep theirs.
  for (auto& slot : spawn_slots_) {
    const auto& area = *slot.area;
    const double capacity =
        std::min(std::max(1.0, std::ceil(area.area / area_per_mob * area.density)),
                 static_cast<double>(maximum_ecology_mobs));
    slot.capacity = area.capacity_override.value_or(static_cast<std::size_t>(capacity));
  }
  balance_super_spawns();
}

std::uint32_t WorldInstance::base_drop_multiplier() const {
  if (use_drop_snapshot_ && drop_rates_tick_ == tick_ && drop_rates_) return drop_rates_->base;
  return base_drop_multiplier_handler_ ? std::max(1u, external_call(base_drop_multiplier_handler_))
                                       : 1u;
}

std::uint32_t WorldInstance::drop_multiplier(core::AccountId account) const {
  if (use_drop_snapshot_ && drop_rates_tick_ == tick_ && drop_rates_) {
    const auto found = drop_rates_->bonuses.find(account);
    return found != drop_rates_->bonuses.end() ? found->second : 1u;
  }
  return std::clamp(external_call([&] { return drop_multiplier_handler_(account); }), 1u, 3u);
}

const PetalDefinition& WorldInstance::petal_definition(Petal kind) const {
  return catalog_->petal(kind);
}

const MobDefinition& WorldInstance::mob_definition(Mob kind) const {
  return catalog_->mob(kind);
}

const PetalRarityRules* WorldInstance::definition_for_rarity(Petal kind, Rarity rarity) const {
  const auto& definition = petal_definition(kind);
  const auto& row = definition.rarities[rarity];
  return row ? &*row : nullptr;
}

void WorldInstance::set_combat_rules(const CombatRules& rules) {
  const double values[]{rules.orbit_speed,        rules.neutral_radius,   rules.attack_radius,
                        rules.defend_radius,      rules.pickup_radius,    rules.mob_speed,
                        rules.mob_aggro_radius,   rules.projectile_speed, rules.projectile_lifetime,
                        rules.respawn_protection};
  for (const auto value : values) {
    if (!std::isfinite(value) || !(value > 0) || value > 10000) {
      throw std::invalid_argument("Invalid local combat rule");
    }
  }
  combat_rules_ = rules;
}

void WorldInstance::set_drop_epoch(std::string epoch) {
  if (epoch.empty() || epoch.size() > 160 || drop_sequence_ != 0) {
    throw std::invalid_argument("Drop epoch must be fixed before the first drop");
  }
  drop_epoch_ = std::move(epoch);
}

void WorldInstance::enqueue_join(core::AccountId account, core::ConnectionId connection) {
  if (!account.valid() || !connection.valid() ||
      join_queue_.size() >= limits::maximum_queue_entries) {
    throw std::invalid_argument("Invalid or saturated world join");
  }
  join_queue_.push_back({account, connection});
}

void WorldInstance::enqueue_leave(core::ConnectionId connection, sim::LeaveKind kind) {
  if (connection.valid() && leave_queue_.size() < limits::maximum_queue_entries) {
    leave_queue_.push_back({connection, kind});
  }
}

bool WorldInstance::enqueue_input(core::ConnectionId connection, core::LifeId life,
                                  const sim::PlayerInput& input) {
  if (!connection.valid() || !life.valid() || !input.finite() ||
      (!input_queue_.contains(connection) &&
       input_queue_.size() >= limits::maximum_queue_entries)) {
    return false;
  }
  auto& slot = input_queue_[connection];
  if (slot.life.valid() && slot.input.sequence > input.sequence) {
    return false;
  }
  slot = {connection, life, input};
  return true;
}

void WorldInstance::enqueue_kill(core::LifeId life) {
  if (life.valid() && kill_queue_.size() < limits::maximum_queue_entries) {
    kill_queue_.push_back(life);
  }
}

void WorldInstance::enqueue_fixture(fixtures::Kind kind) {
  fixture_requested_ = kind;
}

void WorldInstance::enqueue_fixture(std::string_view name) {
  const auto kind = fixtures::parse(name);
  if (!kind) {
    throw std::invalid_argument("Unknown world fixture");
  }
  enqueue_fixture(*kind);
}

void WorldInstance::enqueue_expire(core::AccountId account) {
  if (account.valid() && expire_queue_.size() < limits::maximum_queue_entries) {
    expire_queue_.push_back(account);
  }
}

void WorldInstance::enqueue_respawn(core::ConnectionId connection, core::LifeId life) {
  if (connection.valid() && life.valid() &&
      (respawn_queue_.contains(connection) ||
       respawn_queue_.size() < limits::maximum_queue_entries)) {
    respawn_queue_[connection] = life;
  }
}

void WorldInstance::enqueue_rescue(core::ConnectionId rescuer, core::LifeId rescuer_life,
                                   core::LifeId target_life) {
  if (rescuer.valid() && rescuer_life.valid() && target_life.valid() &&
      rescue_queue_.size() < limits::maximum_queue_entries) {
    rescue_queue_.push_back({rescuer, rescuer_life, target_life});
  }
}

void WorldInstance::enqueue_name(core::AccountId account, std::string name) {
  if (!account.valid()) {
    throw std::invalid_argument("Invalid name account");
  }
  pending_names_[account] = std::move(name);
}

void WorldInstance::rebuild_snapshot(bool bodies_only) {
  snapshot_grid_.clear();
  for (const auto& [id, value] : profiles_) {
    if (!InteractionRules::in_contact_index(value, bodies_only)) {
      continue;
    }
    if (const auto* body = store_.find(id); body && body->alive) {
      snapshot_grid_.insert(id.slot, core::aabb_around(body->position, value.radius));
    }
  }
}

void WorldInstance::step(double dt, const TickTasks& tasks) {
  if (auto finish = step_until_rewards(dt, tasks)) finish();
}

std::function<void()> WorldInstance::step_until_rewards(double dt, const TickTasks& tasks) {
  if (!(dt > 0) || !std::isfinite(dt) || dt > 1.0 ||
      tick_ == std::numeric_limits<std::uint64_t>::max()) {
    throw std::invalid_argument("World step requires a bounded positive interval and tick");
  }
  ++tick_;
  interest_index_state_ = InterestIndex::unavailable;
  pyramid_light_dirty_ = true;
  elapsed_ += dt;
  std::erase_if(psionic_slots_, [&](const auto& entry) {
    return entry.second.until <= elapsed_ + 1e-9;
  });
  // Names are display-only and never change collision or combat. Apply them
  // before this tick's joins so a new player profile carries its nickname.
  for (auto& [account, next] : pending_names_) {
    names_[account] = next;
    if (const auto* player = players_.find_account(account)) {
      if (auto* value = profile(player->body)) {
        value->name = next;
      }
    }
  }
  pending_names_.clear();
  for (const auto& [account, level] : pending_levels_) {
    levels_[account] = level;
  }
  pending_levels_.clear();
  apply_pending_talents();
  apply_pending_loadouts();
  while (!join_queue_.empty()) {
    const auto entry = join_queue_.front();
    join_queue_.pop_front();
    apply_join(entry);
  }
  while (!leave_queue_.empty()) {
    const auto entry = leave_queue_.front();
    leave_queue_.pop_front();
    apply_leave(entry);
  }
  while (!expire_queue_.empty()) {
    const auto account = expire_queue_.front();
    expire_queue_.pop_front();
    expire_account(account);
  }
  remove_orphans();
  if (fixture_requested_) {
    const auto requested = std::move(*fixture_requested_);
    fixture_requested_.reset();
    apply_fixture(requested);
  }
  while (!kill_queue_.empty()) {
    const auto life = kill_queue_.front();
    kill_queue_.pop_front();
    apply_death(life);
  }
  for (const auto& [connection, life] : respawn_queue_) {
    apply_respawn({connection, life});
  }
  respawn_queue_.clear();
  update_pyramid();
  for (auto& [entity, value] : profiles_) {
    if (const auto* body = store_.find(entity)) {
      value.previous_position = body->position;
    }
  }
  // Continuous Web contact is recomputed before either flowers or mobs move;
  // expired/removed webs leave no artificial residual slowing duration.
  refresh_web_slow();
  std::set<core::ConnectionId> advanced_inputs;
  for (const auto& [connection, entry] : input_queue_) {
    if (apply_input(entry, dt)) {
      advanced_inputs.insert(connection);
    }
  }
  input_queue_.clear();
  for (const auto& [account, player] : players_.records()) {
    (void)account;
    if (player.phase != sim::PlayerPhase::alive || !player.controller.valid() ||
        !player.lastInputSequence || player.aimDistance <= 1e-3 ||
        advanced_inputs.contains(player.controller)) {
      continue;
    }
    const sim::PlayerInput held{player.lastInputSequence, 0, player.aimAngle, player.aimDistance};
    (void)apply_input({player.controller, player.life, held}, dt, true);
  }
  update_knockback(dt);
  // Inputs and knockback precede phase-local broad phases, so refresh only
  // bodies moved by these two passes. The shared index is built lazily once and
  // then kept current by movement tracks plus spawn/erase hooks.
  update_statuses(dt);
  update_mana(dt);
  update_petals(dt, tasks);
  pyramid_light_dirty_ = true;
  if (rescue_queue_.size() > 1) {
    // Prefer higher-rarity Yggdrasil (shorter unrevivable lockout) when multiple
    // revivers complete on the same tick.
    std::stable_sort(rescue_queue_.begin(), rescue_queue_.end(),
                     [](const RescueRequest& a, const RescueRequest& b) {
                       return a.cooldown + 1e-9 < b.cooldown;
                     });
  }
  while (!rescue_queue_.empty()) {
    const auto request = rescue_queue_.front();
    rescue_queue_.pop_front();
    const auto* rescuer = players_.find_connection(request.rescuer);
    if (rescuer && rescuer->life == request.rescuer_life &&
        rescue_player(request.rescuer_life, request.target_life, 5, request.cooldown,
                      request.attached) &&
        request.petal.valid()) {
      for (auto& slot : petal_slots_) {
        if (slot.entity == request.petal) {
          const double reload =
              slot.reload_seconds * player_stats(slot.owner_life).reload_multiplier;
          break_petal(slot.entity, PetalBreakCause::yggdrasil_rescue);
          slot.attack_timer = elapsed_ + reload;
          break;
        }
      }
    }
  }
  update_mobs(dt, tasks);
  update_npcs(dt);
  update_projectiles(dt);
  update_ground_petals(dt);
  update_checkpoints();
  resolve_contacts(dt, tasks);
  apply_health_changes();
  update_drops(dt, tasks);
  settle_deaths();
  // Session reward batches never change pickup eligibility in this step.
  // Finish the independent scan before joining the ordered effect queue.
  if (use_drop_snapshot_ && defeat_batch_ && pickup_batch_) {
    collect_drops();
    if (rewards_pending()) {
      return [this] {
        const auto commit = [this] {
          commit_mob_defeats();
          commit_pickups();
        };
        if (callback_dispatcher_) callback_dispatcher_(commit);
        else commit();
        finish_step();
      };
    }
  } else {
    if (!pending_mob_defeats_.empty()) {
      if (callback_dispatcher_) callback_dispatcher_([this] { commit_mob_defeats(); });
      else commit_mob_defeats();
    }
    collect_drops();
    if (!pending_pickups_.empty()) {
      if (callback_dispatcher_) callback_dispatcher_([this] { commit_pickups(); });
      else commit_pickups();
    }
  }
  finish_step();
  return {};
}

void WorldInstance::finish_step() {
  update_spawn_areas();
  // Most ticks and unobserved maps do not publish. Build the post-step
  // index only on the first interest query for this tick.
  interest_index_state_ = InterestIndex::pending;
  pyramid_light_dirty_ = true;
  std::erase_if(last_damage_, [this](const auto& entry) { return !store_.find(entry.first); });
  std::erase_if(contributions_, [this](const auto& entry) { return !store_.find(entry.first); });
}

void WorldInstance::queue_chat(ChatEvent event) {
  if (chat_events_.size() < maximum_event_log) {
    chat_events_.push_back(event);
  }
}

void WorldInstance::record(WorldEventPayload payload, core::EntityId entity, core::LifeId life,
                           core::Vec2 position) {
  if (event_sequence_ == std::numeric_limits<std::uint64_t>::max()) {
    throw std::overflow_error("World event sequence exhausted");
  }
  const auto* entity_profile = profile(entity);
  events_.push_back({tick_, ++event_sequence_, entity, life, position,
                     entity_profile ? entity_profile->health : 0, std::move(payload)});
  if (events_.size() > maximum_event_log) {
    events_.pop_front();
  }
}

std::deque<WorldEvent>::const_iterator WorldInstance::events_after(std::uint64_t cursor) const {
  return std::ranges::upper_bound(events_, cursor, {}, &WorldEvent::sequence);
}

std::string WorldInstance::digest() const {
  std::ostringstream out;
  out << std::setprecision(17);
  out << "world.instance-digest/3\n";
  out << "id " << id_.value() << "\ntick " << tick_ << "\ntime " << elapsed_ << '\n';
  out << "epoch " << drop_epoch_ << '\n';
  for (const auto& [account, player] : players_.records()) {
    out << "player " << account.value() << ' ' << player.controller.value() << ' '
        << player.life.value() << ' ' << static_cast<unsigned>(player.phase) << ' '
        << player.lifeEpoch << ' ' << player.lastInputSequence << ' ' << player.attack << ' '
        << player.defend << ' ' << player.aimAngle << ' ' << player.aimDistance << '\n';
  }
  for (const auto& body : store_.snapshot()) {
    const auto* value = profile(body.id);
    out << "body " << body.id.slot << ' ' << body.id.generation << ' ' << body.life.value() << ' '
        << (value ? entity_kind_name(value->kind) : "?") << ' ' << body.position.x << ' '
        << body.position.y << ' ' << body.alive << ' ' << (value ? value->health : 0) << ' '
        << (value ? value->orbit_phase : 0) << '\n';
    if (value) {
      out << "profile " << value->owner.value() << ' ' << value->owner_life.value() << ' '
          << client_entity_type(value->kind, value->petal, value->mob, value->map_object) << ' '
          << client_rarity(value->rarity) << ' ' << value->radius << ' ' << value->display_radius
          << ' ' << value->max_health << ' ' << value->damage << ' '
          << value->aggro_radius << ' ' << value->velocity.x << ' ' << value->velocity.y << ' '
          << value->lifetime << ' ' << value->next_action_time << ' '
          << value->status.invulnerable_until << ' ' << value->knockback.x << ' '
          << value->knockback.y << ' ' << value->hel_score << '\n';
    }
  }
  for (const auto& slot : petal_slots_) {
    out << "petal " << slot.owner_life.value() << ' ' << slot.entity.slot << ' '
        << slot.entity.generation << ' ' << client_petal(slot.kind) << ' '
        << client_rarity(slot.rarity) << ' ' << slot.phase << ' ' << slot.reload_remaining << ' '
        << slot.active_seconds << '\n';
    for (const auto entity : slot.summons) {
      out << "petal-summon " << entity.slot << ' ' << entity.generation << '\n';
    }
  }
  for (const auto& drop : drops_) {
    out << "drop " << drop.key << ' ' << client_petal(drop.kind) << ' '
        << client_rarity(drop.rarity) << ' ' << drop.count << '\n';
  }
  for (const auto& [entity, contribution] : contributions_) {
    for (const auto& [account, amount] : contribution) {
      out << "contribution " << entity.slot << ' ' << entity.generation << ' ' << account.value()
          << ' ' << amount << '\n';
    }
  }
  out << "event " << event_sequence_ << "\ndrop " << drop_sequence_ << '\n';
  out << "rng " << rng_.seed() << ' ' << rng_.draws(core::RngStream::ecology) << ' '
      << rng_.draws(core::RngStream::effects) << '\n';
  for (const auto& slot : spawn_slots_) {
    out << "spawn " << slot.population << ' ' << slot.next_spawn << '\n';
  }
  return out.str();
}

}  // namespace florr::world
