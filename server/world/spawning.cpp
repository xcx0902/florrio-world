#include "world/world_instance.hpp"

#include "core/clock.hpp"
#include "core/npc_rules.hpp"
#include "world/combat_math.hpp"
#include "world/natural_spawn_rarity.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace florr::world {

namespace {
// Interpolate Garden's difficulty bands. Relative rarity weights and
// population timing are local settings, independent of the client display.
double rarity_center(double difficulty) {
  constexpr std::pair<double, double> centers[] = {{-5, -0.15}, {0, 0.2},  {10, 1.2}, {20, 2.2},
                                                   {30, 3.2},   {45, 4.2}, {65, 5.2}, {75, 5.7}};
  const auto upper = std::upper_bound(std::begin(centers), std::end(centers), difficulty,
                                      [](double value, auto point) { return value < point.first; });
  if (upper == std::begin(centers)) {
    return upper->second;
  }
  if (upper == std::end(centers)) {
    // Continue the 0.05-per-difficulty slope above 75 so Clover luck and positive
    // zone difficulty offsets reduce Mythic share in Ultra zones, while capping
    // at 6.45 (~99% Ultra / ~1% Mythic; Super remains bounded by scale_super).
    return std::min(6.45, centers[std::size(centers) - 1].second + (difficulty - 75.0) * 0.05);
  }
  const auto lower = upper - 1;
  return std::lerp(lower->second, upper->second,
                   (difficulty - lower->first) / (upper->first - lower->first));
}

constexpr auto super = client_rarity(Rarity::super);
using SpawnWeights = std::array<double, super + 1>;

SpawnWeights rarity_weights(double difficulty) {
  const double center = rarity_center(difficulty);
  SpawnWeights weights{};
  for (std::size_t index = 0; index < weights.size(); ++index) {
    const double distance = static_cast<double>(index) - center;
    weights[index] = std::exp(-2.5 * distance * distance);
  }
  return weights;
}

// Spread the Super chance across neighboring endgame zones, especially
// when a short Pyramid layout has only one room at its maximum depth.
double super_weight(const SpawnWeights& weights) {
  return std::sqrt(weights[super] / std::accumulate(weights.begin(), weights.end(), 0.0));
}

void scale_super(SpawnWeights& weights, double scale) {
  const double probability = std::min(0.015, super_weight(weights) * scale);
  const double ordinary = std::accumulate(weights.begin(), weights.begin() + super, 0.0);
  weights[super] = ordinary * probability / (1 - probability);
}

std::optional<Rarity> choose_spawn_rarity(const MobDefinition* mob, SpawnWeights weights,
                                          double sample, const MapSpawnArea& area) {
  if (area.force_rarity) {
    return !mob || mob->rarities[*area.force_rarity] ? area.force_rarity : std::nullopt;
  }
  double total = 0;
  for (const auto& rarity : rarity_registry) {
    if (rarity.kind > Rarity::super) continue;
    auto& weight = weights[rarity.client_id];
    if ((area.max_rarity && rarity.kind > *area.max_rarity) || (mob && !mob->rarities[rarity.kind])) {
      weight = 0;
    }
    total += weight;
  }
  double roll = sample * total;
  for (const auto& rarity : rarity_registry) {
    if (rarity.kind > Rarity::super) continue;
    const double weight = weights[rarity.client_id];
    if (roll < weight) {
      return rarity.kind;
    }
    roll -= weight;
  }
  return std::nullopt;
}

}  // namespace

std::uint32_t WorldInstance::super_cooldown_seconds(Mob kind) const {
  const auto& settings = *super_spawn_settings_;
  const auto custom = settings.overrides.find(client_mob(kind));
  return custom == settings.overrides.end() ? settings.seconds : custom->second;
}

bool WorldInstance::super_spawn_blocked(Mob kind) const {
  const auto found = natural_supers_.find(kind);
  if (found == natural_supers_.end()) return false;
  const auto seconds = super_cooldown_seconds(kind);
  const auto& state = found->second;
  return seconds && (!state.living.empty() || state.remaining(elapsed_, seconds) > 1e-9);
}

void WorldInstance::remove_rare_mob(core::EntityId id, const EntityProfile& value) {
  if (!rare_mob_ids_.erase(id)) return;
  const auto found = natural_supers_.find(value.mob);
  if (found == natural_supers_.end() || !found->second.living.erase(id)) return;
  if (value.health <= 0) found->second.last_death = elapsed_;
}

std::map<Mob, double> WorldInstance::super_cooldowns() const {
  std::map<Mob, double> result;
  for (const auto& [kind, state] : natural_supers_) {
    const auto remaining = state.remaining(elapsed_, super_cooldown_seconds(kind));
    if (state.living.empty() && remaining > 1e-9) result.emplace(kind, remaining);
  }
  return result;
}

std::vector<RareMobPosition> WorldInstance::rare_mobs() const {
  std::vector<RareMobPosition> result;
  result.reserve(rare_mob_ids_.size());
  for (const auto id : rare_mob_ids_) {
    const auto* value = profile(id);
    const auto* body = store_.find(id);
    if (!body || !body->alive || !value || value->health <= 0 || value->owner.valid()) continue;
    result.push_back({id, value->mob, value->rarity, body->position});
  }
  return result;
}

void WorldInstance::balance_super_spawns() {
  super_scale_ = 0;
  double expected{}, peak{};
  for (auto& slot : spawn_slots_) {
    const auto& area = *slot.area;
    const double difficulty = slot.effective_difficulty + (catalog_->rift_mode()
        ? std::clamp(rift_elapsed_ / 60, 0.0, 60.0) : 0);
    slot.rarity_weights = rarity_weights(difficulty);
    const auto& effective_mobs = slot.effective_mobs;
    if (slot.capacity == 0 || area.force_rarity ||
        (area.max_rarity && *area.max_rarity < Rarity::super) ||
        std::ranges::none_of(effective_mobs, [](const auto& choice) {
          return choice.weight > 0.0 && choice.kind != Mob::none &&
                 choice.map_object == MapObjectKind::none;
        })) {
      continue;
    }
    // Pyramid density grows with depth, but crowded rooms usually fit
    // only about six independent heads. Keep the actual spawn limit intact.
    const auto capacity = area.spawn_rectangles.empty()
                              ? slot.capacity
                              : std::min(slot.capacity, 6 * area.spawn_rectangles.size());
    peak = std::max(peak, difficulty);
    expected += static_cast<double>(capacity) * super_weight(slot.rarity_weights);
  }
  // Target one Super per full map refill, before luck, placement and cooldowns.
  // Short Pyramid layouts can end below difficulty 60.
  if (expected == 0 || (peak < 60 && map_->map_id() != "pyramid" &&
                        map_->map_id() != "br/pyramid")) return;
  super_scale_ = 1 / expected;
  for (auto& slot : spawn_slots_) scale_super(slot.rarity_weights, super_scale_);
}

void WorldInstance::set_rift_elapsed(double elapsed) {
  if (!(elapsed >= 0) || !std::isfinite(elapsed)) {
    throw std::invalid_argument("Invalid Rift elapsed time");
  }
  if (!catalog_->rift_mode()) return;
  const auto previous_minute = std::floor(rift_elapsed_ / 60);
  rift_elapsed_ = elapsed;
  if (std::floor(elapsed / 60) != previous_minute) balance_super_spawns();
}

void WorldInstance::update_hel_daily_sacrifice() {
  if (map_->map_id() != "hel" || catalog_->rift_mode()) {
    return;
  }
  const core::SystemWallClock system_clock;
  const auto now_s = (wall_clock_ ? wall_clock_ : &system_clock)->unix_milliseconds() / 1000;
  constexpr std::int64_t utc8_offset_seconds = 8 * 3600;
  constexpr std::int64_t day_seconds = 86400;
  const std::int64_t shifted = now_s + utc8_offset_seconds;
  const std::int64_t day =
      shifted >= 0 ? shifted / day_seconds : (shifted - day_seconds + 1) / day_seconds;
  const std::int64_t day_start = day * day_seconds - utc8_offset_seconds;
  if (!hel_sacrifice_day_ || *hel_sacrifice_day_ < day) {
    const bool rollover = hel_sacrifice_day_.has_value();
    hel_sacrifice_day_ = day;
    hel_sacrifice_spawned_ = false;
    const std::int64_t window_start = rollover ? day_start : std::clamp(now_s, day_start, day_start + day_seconds - 1);
    const std::int64_t window_span = std::max<std::int64_t>(1, day_start + day_seconds - window_start);
    hel_sacrifice_spawn_at_ =
        window_start + static_cast<std::int64_t>(rng_.unit(core::RngStream::ecology) *
                                                 static_cast<double>(window_span));
  }
  if (hel_sacrifice_spawned_ || now_s < hel_sacrifice_spawn_at_) {
    return;
  }
  hel_sacrifice_spawned_ = true;
  const auto active_daily = std::ranges::count_if(drops_, [](const DroppedItem& drop) {
    return drop.kind == Petal::sacrifice && drop.rarity == Rarity::eternal && !drop.owner.valid();
  });
  if (active_daily >= 7 || drops_.size() >= maximum_drops) {
    return;
  }
  std::optional<core::Vec2> chosen;
  if (!map_->spawn_areas().empty()) {
    for (int attempt = 0; attempt < 64 && !chosen; ++attempt) {
      const auto index = static_cast<std::size_t>(
          rng_.unit(core::RngStream::ecology) * static_cast<double>(map_->spawn_areas().size()));
      const auto& area = map_->spawn_areas()[std::min(index, map_->spawn_areas().size() - 1)];
      const auto candidate = area.sample_position(rng_.unit(core::RngStream::ecology),
                                                  rng_.unit(core::RngStream::ecology));
      if (!map_->blocked(candidate, 35) && map_->reachable(candidate, 35)) {
        chosen = candidate;
      }
    }
  }
  if (!chosen) {
    const auto region = map_->playable_region();
    for (int attempt = 0; attempt < 64 && !chosen; ++attempt) {
      const core::Vec2 candidate{
          std::lerp(region.min_x, region.max_x, rng_.unit(core::RngStream::ecology)),
          std::lerp(region.min_y, region.max_y, rng_.unit(core::RngStream::ecology))};
      if (!map_->blocked(candidate, 35)) {
        chosen = candidate;
      }
    }
  }
  const auto position = chosen.value_or(map_->spawn_point());
  const auto entity = spawn_drop(Petal::sacrifice, Rarity::eternal, position, {}, 1);
  if (auto* value = profile(entity)) {
    value->lifetime = 0;
  }
}

void WorldInstance::update_spawn_areas() {
  const double player_spawn_exclusion_radius = tick_tuning_.spawn_exclusion_radius;
  const double player_spawn_exclusion_radius_squared =
      player_spawn_exclusion_radius * player_spawn_exclusion_radius;
  if (fixture_spawned_) {
    return;
  }
  if (!ecology_started_) {
    ecology_started_ = true;
  }
  update_hel_daily_sacrifice();

  if (std::ranges::none_of(spawn_slots_, [this](const auto& slot) {
        return slot.population < slot.capacity && slot.next_spawn <= elapsed_;
      })) {
    return;
  }

  struct SpawnPlayer {
    core::Vec2 position;
    double luck;
  };
  std::vector<SpawnPlayer> alive_players;
  // Build once per refill pass; every placement attempt scans only living players.
  players_.for_each_present([&](const auto& player) {
    if (player.phase != sim::PlayerPhase::alive) return;
    const auto* body = store_.find(player.body);
    if (body && body->alive) {
      alive_players.push_back({body->position, 1 + player_stats(player.life).luck});
    }
  });

  // spawn_entity updates the live tree, including every body segment.
  const auto& blockers = live_index();
  const auto existing_npcs = npc_ids_.size();
  auto population = std::size_t{};
  for (const auto& slot : spawn_slots_) {
    population += slot.population;
  }
  const auto fixed_dummy_area = [](const MapSpawnArea& area) {
    return area.point_spawn && area.mobs.size() == 1 &&
           area.mobs.front().map_object == MapObjectKind::target_dummy;
  };
  for (const bool dummy_pass : {true, false}) {
    for (std::size_t index = 0; index < spawn_slots_.size(); ++index) {
      auto& slot = spawn_slots_[index];
      const auto& area = *slot.area;
      if (fixed_dummy_area(area) != dummy_pass) {
        continue;
      }
    const double difficulty = slot.effective_difficulty + (catalog_->rift_mode()
        ? std::clamp(rift_elapsed_ / 60, 0.0, 60.0) : 0);
    if (slot.population >= slot.capacity || slot.next_spawn > elapsed_) {
      continue;
    }
    // Back off failed probes. Successful refills keep only the zone's effective delay.
    slot.next_spawn =
        elapsed_ + std::max(slot.effective_extra_spawn_delay, limits::spawn_retry_seconds);
    const auto& effective_mobs = slot.effective_mobs;
    double total = 0;
    for (const auto& mob : effective_mobs) {
      if (mob.weight > 0.0) total += mob.weight;
    }
    if (total <= 0) {
      continue;
    }

    while (slot.population < slot.capacity && population < maximum_ecology_mobs &&
           store_.size() < maximum_entities - maximum_drops) {
      double roll = rng_.unit(core::RngStream::ecology) * total;
      const auto choice = std::ranges::find_if(effective_mobs, [&roll](const auto& mob) {
        if (mob.weight <= 0.0) return false;
        if (roll < mob.weight) {
          return true;
        }
        roll -= mob.weight;
        return false;
      });
      if (choice == effective_mobs.end()) {
        break;
      }
      if (choice->kind == Mob::none && choice->map_object == MapObjectKind::none) {
        ++slot.unsupported_spawns;
        record(event::SpawnUnsupported{area.id, choice->source_sid}, {}, {}, area.points.front());
        break;
      }
      Mob spawn_kind = choice->kind;
      const auto* definition =
          choice->map_object == MapObjectKind::none ? &catalog_->mob(spawn_kind) : nullptr;
      const bool special = is_npc(choice->map_object);
      if (definition && !area.force_rarity && map_->ghosts_enabled() &&
          spawn_kind != Mob::ghost && spawn_kind != Mob::square) {
        const double rare_variant_roll = rng_.unit(core::RngStream::ecology);
        const Mob replaced = resolve_natural_rare_variant(spawn_kind, rare_variant_roll);
        if (replaced != spawn_kind) {
          spawn_kind = replaced;
          definition = &catalog_->mob(spawn_kind);
        }
      }
      const double rarity_roll =
          definition || special ? rng_.unit(core::RngStream::ecology) : 0;
      const bool super_blocked = definition && super_spawn_blocked(spawn_kind);
      if (super_blocked && area.force_rarity == Rarity::super) break;
      bool spawned = false;
      bool supported = true;
      for (int attempt = 0; attempt < 32 && !spawned; ++attempt) {
        ++slot.attempted_positions;
        core::Vec2 position = area.points.front();
        if (!area.point_spawn) {
          const double horizontal = rng_.unit(core::RngStream::ecology);
          const double vertical = rng_.unit(core::RngStream::ecology);
          position = area.sample_position(horizontal, vertical);
        }
        bool near_player = false;
        double nearby_luck = 0;
        for (const auto& player : alive_players) {
          const auto distance_squared = (player.position - position).squared_length();
          if (distance_squared < player_spawn_exclusion_radius_squared) {
            near_player = true;
            break;
          }
          if (distance_squared <= 3000.0 * 3000.0) {
            nearby_luck += player.luck;
          }
        }
        if (near_player) {
          continue;
        }
        auto weights = slot.rarity_weights;
        if (special) {
          weights = rarity_weights(std::min(difficulty, 75.0));
          if (choice->map_object == MapObjectKind::assembler && difficulty >= 60.0) {
            double total_weight = 0.0;
            for (const double w : weights) total_weight += w;
            // Give high-difficulty Factory rooms a realistic Super Assembler chance
            // (~0.5% at diff 60, ~2% at diff 70+) instead of ~0.22% once per week.
            const double target_super_prob =
                std::clamp(0.005 + (difficulty - 60.0) * 0.0015, 0.005, 0.03);
            const double other_weight = std::max(1e-9, total_weight - weights[super]);
            const double min_super_weight =
                other_weight * (target_super_prob / (1.0 - target_super_prob));
            weights[super] = std::max(weights[super], min_super_weight);
          }
        } else if (nearby_luck > 0 && !area.force_rarity) {
          weights = rarity_weights(difficulty + std::log1p(nearby_luck) / std::log(1.3));
          if (super_scale_ > 0) scale_super(weights, super_scale_);
        }
        if (super_blocked) weights[super] = 0;
        const std::optional<Rarity> selected_rarity = definition || special
            ? choose_spawn_rarity(definition, weights, rarity_roll, area)
            : area.force_rarity.value_or(Rarity::common);
        if (!selected_rarity) {
          ++slot.unsupported_spawns;
          record(event::SpawnUnsupported{area.id, std::string(mob_sid(spawn_kind))},
                 {}, {}, position);
          supported = false;
          break;
        }
        const bool area_allows_eternal = natural_spawn_area_allows_eternal(area);
        const auto* eternal_def =
            definition ? definition
                       : (choice->map_object == MapObjectKind::assembler
                              ? catalog_->find_mob(Mob::assembler)
                              : nullptr);
        const bool has_eternal_data = eternal_def &&
            eternal_def->rarities[Rarity::eternal].has_value();
        const bool roll_for_eternal = *selected_rarity == Rarity::super &&
            has_eternal_data && area_allows_eternal;
        const auto spawn_rarity = resolve_natural_spawn_rarity(
            *selected_rarity, has_eternal_data, area_allows_eternal,
            roll_for_eternal ? rng_.unit(core::RngStream::ecology) : 1.0);
        const auto rarity = spawn_rarity.rarity;
        const double radius = definition
                                  ? sample_mob_radius(spawn_kind, rarity)
                                  : map_object_radius_for_rarity(choice->map_object, rarity);
        // Keep large mobs and Silverfish-carried Garbage outside players' anti-face-spawn radius.
        if (definition && player_spawn_exclusion_radius > 0) {
          double extra_reach = radius;
          const auto carry_kind = catalog_->mob_behavior(spawn_kind).carry_mob;
          if (carry_kind != Mob::none) {
            const double carry_radius =
                radius_for_rarity(mob_definition(carry_kind).simulation_radius, rarity);
            extra_reach += radius + 2.0 * carry_radius;
          }
          const double full_clearance = player_spawn_exclusion_radius + extra_reach;
          const double full_clearance_sq = full_clearance * full_clearance;
          bool too_close = false;
          for (const auto& player : alive_players) {
            if ((player.position - position).squared_length() < full_clearance_sq) {
              too_close = true;
              break;
            }
          }
          if (too_close) {
            continue;
          }
        }
        if (!area.contains(position) ||
            (special ? !map_->reachable(position, std::min(25.0, radius))
                     : !position_available(position, radius, {}, &blockers,
                                           spawn_kind == Mob::worm))) {
          continue;
        }
        core::EntityId entity;
        if (definition) {
          entity = spawn_mob_with_radius(spawn_kind, rarity, position, radius);
          if (auto* spawned_body = store_.find(entity);
              spawned_body && catalog_->mob_behavior(spawn_kind).segment_body == Mob::none) {
            const double heading = rng_.unit(core::RngStream::ecology) * tau;
            spawned_body->facing = {std::cos(heading), std::sin(heading)};
          }
          if (spawn_rarity.consumes_super_slot) {
            natural_supers_[spawn_kind].living.insert(entity);
          }
          announce_spawn(spawn_kind, rarity);
        } else if (special) {
          entity = spawn_npc(choice->map_object, rarity, position,
                             static_cast<std::uint32_t>(rng_.unit(core::RngStream::ecology) *
                                                        core::assembler_recipes.size()));
          // Special spawns only start blocking after this refill pass.
          entity_query_index_.remove(entity.slot);
        } else {
          const auto& object = map_object_definition(choice->map_object);
          const double health = object.health;
          entity =
              spawn_entity(EntityKind::mob, std::string(object.name), position, radius, health);
          auto& object_profile = profiles_.at(entity);
          object_profile.map_object = choice->map_object;
          object_profile.rarity = rarity;
          object_profile.damage =
              object.damage * std::pow(3.0, std::min(8U, client_rarity(rarity)));
          object_profile.armor = target_dummy_armor.at(client_rarity(rarity));
        }
        auto& value = profiles_.at(entity);
        value.spawn_area = index;
        if (definition && choice->kind == Mob::termite_mound) {
          // Wild unentered mounds auto-burst after 5 minutes so unvisited mounds
          // cannot pile up indefinitely and saturate jungle spawn areas.
          value.lifetime = elapsed_ + 300.0;
        }
        ++slot.population;
        ++slot.successful_spawns;
        if (rarity >= Rarity::ultra) {
          ++slot.rare_spawns;
        }
        ++population;
        spawned = true;
        if (trace_) {
          if (special) record(event::NpcSpawn{rarity, area.id}, entity, {}, position);
          else record(event::MobSpawn{rarity, area.id}, entity, {}, position);
          if (rarity >= Rarity::ultra &&
              (!special || choice->map_object == MapObjectKind::assembler)) {
            record(event::RareSpawn{rarity, area.id}, entity, {}, position);
          }
        }
      }
      if (!spawned) {
        if (supported) {
          ++slot.blocked_attempts;
        }
        break;
      }
    }
    if (slot.population >= slot.capacity) {
      slot.next_spawn = elapsed_ + slot.effective_extra_spawn_delay;
    }
    }
  }
  for (auto i = existing_npcs; i < npc_ids_.size(); ++i) refresh_entity_query(npc_ids_[i]);
}

core::EntityId WorldInstance::spawn_npc(MapObjectKind kind, Rarity rarity, core::Vec2 position,
                                        std::uint32_t recipe) {
  if (!is_npc(kind) || recipe >= core::assembler_recipes.size() || !position.finite() ||
      map_->blocked(position, std::min(25.0, map_object_radius_for_rarity(kind, rarity)))) {
    throw std::invalid_argument("Invalid special entity spawn");
  }
  const auto& definition = map_object_definition(kind);
  const auto entity = spawn_entity(EntityKind::npc, std::string(definition.name), position,
                                    map_object_radius_for_rarity(kind, rarity), 1);
  auto& value = profiles_.at(entity);
  value.map_object = kind;
  value.mob = *mob_from_client(definition.client_id);
  value.rarity = rarity;
  value.assembler_recipe = recipe;
  value.npc_origin = position;
  value.npc_next_chat = elapsed_ + 30 + rng_.unit(core::RngStream::effects) * 30;
  if (kind == MapObjectKind::oracle) {
    const double angle = rng_.unit(core::RngStream::ecology) * tau;
    value.velocity = core::Vec2{std::cos(angle), std::sin(angle)} * 18;
    value.next_action_time = elapsed_ + 30 + rng_.unit(core::RngStream::ecology) * 30;
  }
  // The original map gives spawn regions, but does not declare NPC lifetimes.
  // Keep recipe changes separate from player cooldowns and use a local 20-minute cycle.
  if (kind == MapObjectKind::assembler) value.lifetime = elapsed_ + 20 * 60;
  npc_ids_.push_back(entity);
  configure_npc_equipment(entity);
  if (kind == MapObjectKind::assembler) announce_spawn(Mob::assembler, rarity);
  return entity;
}

std::optional<WorldEntityView> WorldInstance::nearby_npc(
    core::AccountId account, std::optional<MapObjectKind> kind) const {
  const auto* player = players_.find_account(account);
  const auto* body = player ? store_.find(player->body) : nullptr;
  if (!player || player->phase != sim::PlayerPhase::alive || !player->controller.valid() ||
      !body || !body->alive) return std::nullopt;
  std::optional<WorldEntityView> closest;
  double nearest = std::numeric_limits<double>::max();
  // A map has at most eight special entities, independent of its ordinary population.
  for (const auto entity : npc_ids_) {
    const auto* value = profile(entity);
    const auto* npc = store_.find(entity);
    if (!value || !npc || !npc->alive || (kind && value->map_object != *kind)) continue;
    const double distance = (npc->position - body->position).squared_length();
    const double reach = value->display_radius + 200;
    const bool room = map_->map_id() == "crystal_room" &&
                      value->map_object == MapObjectKind::crystal;
    if ((room || distance <= reach * reach) && distance < nearest &&
        (room || map_->has_line_of_sight(npc->position, body->position))) {
      closest = view(entity);
      nearest = distance;
    }
  }
  return closest;
}

void WorldInstance::update_npcs(double dt) {
  std::erase_if(npc_ids_, [&](core::EntityId entity) {
    return !profile(entity) || !store_.find(entity);
  });
  std::vector<core::EntityId> expired;
  EntityQuery targets(*this);
  for (const auto entity : npc_ids_) {
    auto* value = profile(entity);
    auto* body = store_.find(entity);
    if (!value || !body) continue;
    if (value->lifetime > 0 && value->lifetime <= elapsed_) {
      expired.push_back(entity);
      continue;
    }
    update_npc_chat(entity);
    if (value->map_object == MapObjectKind::assembler ||
        value->map_object == MapObjectKind::crystal) continue;
    if (value->map_object == MapObjectKind::oracle) {
      const auto* area = value->spawn_area && *value->spawn_area < spawn_slots_.size()
                             ? spawn_slots_[*value->spawn_area].area : nullptr;
      const auto inside = [&](core::Vec2 point) {
        return area && !area->point_spawn ? area->contains(point)
                                         : (point - value->npc_origin).squared_length() <= 350 * 350;
      };
      const auto drift = [&](core::Vec2 heading, bool schedule = true) {
        value->velocity = core::normalized_or(heading, {1, 0}, 1e-9) * 18;
        if (schedule) {
          value->next_action_time = elapsed_ + 30 + rng_.unit(core::RngStream::ecology) * 30;
        }
      };
      bool rushing = value->velocity.squared_length() > 18 * 18 + 1;
      if (rushing && value->next_action_time <= elapsed_ - dt) {
        const double angle = rng_.unit(core::RngStream::ecology) * tau;
        drift({std::cos(angle), std::sin(angle)});
        rushing = false;
      } else if (!rushing && value->next_action_time <= elapsed_) {
        // LOCAL-CHOICE: alternate 30-60s sine drift with a 10x-speed straight
        // relocation. Original map regions constrain both the destination and path.
        for (unsigned attempt = 0; attempt < 32 && !rushing; ++attempt) {
          const double horizontal = rng_.unit(core::RngStream::ecology);
          const double vertical = rng_.unit(core::RngStream::ecology);
          const double angle = horizontal * tau;
          const auto destination = area && !area->point_spawn
                                       ? area->sample_position(horizontal, vertical)
                                       : value->npc_origin +
                                             core::Vec2{std::cos(angle), std::sin(angle)} *
                                                 (350 * std::sqrt(vertical));
          const auto delta = destination - body->position;
          if (!inside(destination) || delta.squared_length() < 50 * 50 ||
              (map_->resolve_move(body->position, delta, 25) - destination).squared_length() >
                  1e-6) continue;
          bool path_inside = true;
          for (unsigned part = 1; part < 8 && path_inside; ++part) {
            path_inside = inside(body->position + delta * (static_cast<double>(part) / 8));
          }
          if (!path_inside) continue;
          value->velocity = delta / delta.length() * 180;
          value->next_action_time = elapsed_ - dt + delta.length() / 180;
          record(event::NpcReposition{180}, entity, body->life, body->position);
          rushing = true;
        }
        if (!rushing) drift(value->npc_origin - body->position);
      }
      const auto heading = rushing
                               ? value->velocity
                               : core::rotate(value->velocity, std::sin(elapsed_ * .4) * .4);
      const double seconds = rushing
                                 ? std::clamp(value->next_action_time - (elapsed_ - dt), 0.0, dt)
                                 : dt;
      auto next = map_->resolve_move(body->position, heading * seconds, 25);
      if (!inside(next) ||
          ((next - body->position).squared_length() < seconds * seconds && seconds > 1e-9)) {
        drift(value->npc_origin - body->position, rushing);
        next = map_->resolve_move(body->position, value->velocity * dt, 25);
      }
      if (inside(next)) body->position = next;
      body->facing = core::normalized_or(heading, body->facing, 1e-9);
      refresh_entity_query(entity);
      continue;
    }
    const bool roaming = value->map_object == MapObjectKind::trader;
    const auto origin = value->npc_origin;
    if (value->next_action_time <= elapsed_) {
      const double angle = rng_.unit(core::RngStream::ecology) * tau;
      const double speed = roaming ? 55 : 25;
      value->velocity = core::Vec2{std::cos(angle), std::sin(angle)} * speed;
      value->next_action_time = elapsed_ + 2 + rng_.unit(core::RngStream::ecology) * 5;
    }
    const auto* equipped = npc_states_.find(entity);
    const auto heading = core::rotate(value->velocity, std::sin(elapsed_ * .4) * .4) *
                         (equipped ? equipped->speed_multiplier : 1);
    auto next = map_->resolve_move(body->position, heading * dt, 25);
    if ((!roaming && (next - origin).squared_length() > 350 * 350) ||
        (next - body->position).squared_length() < dt * dt) {
      value->velocity = core::normalized_or(origin - body->position, {-1, 0}, 1e-9) *
                        std::max(1.0, value->velocity.length());
      value->next_action_time = elapsed_ + 1;
      next = map_->resolve_move(body->position, value->velocity * dt, 25);
    }
    body->position = next;
    body->facing = core::normalized_or(heading, body->facing, 1e-9);
    refresh_entity_query(entity);
    if (value->map_object == MapObjectKind::titan) {
      const double radius = value->radius;
      std::vector<std::size_t> contacts;
      targets.query(core::aabb_around(body->position, radius + targets.maximum_radius()), contacts);
      for (const auto candidate : contacts) {
        const auto* target = store_.find_slot(candidate);
        const auto* profile_value = target ? profile(target->id) : nullptr;
        if (target && target->alive && profile_value && is_hostile_mob_body(*profile_value)) {
          if (core::overlaps(body->position, radius, target->position, profile_value->radius)) {
            DamageEvent hit;
            hit.target = target->id;
            hit.attacker = entity;
            hit.amount = -1e30;
            hit.kind = DamageKind::true_damage;
            hit.cause = DamageCause::titan_contact;
            apply_damage(hit);
          }
        }
      }
    }
    update_npc_equipment(entity, dt);
  }
  for (const auto entity : expired) erase_entity(entity);
}

std::vector<SpawnAreaStatus> WorldInstance::spawn_area_status() const {
  std::vector<SpawnAreaStatus> result;
  result.reserve(spawn_slots_.size());
  for (const auto& slot : spawn_slots_) {
    result.push_back({slot.capacity, slot.population, slot.next_spawn, slot.attempted_positions,
                      slot.successful_spawns, slot.area->id, slot.blocked_attempts,
                      slot.unsupported_spawns, slot.rare_spawns, slot.default_capacity,
                      slot.effective_difficulty, slot.effective_extra_spawn_delay,
                      slot.has_override});
  }
  return result;
}

core::EntityId WorldInstance::spawn_mob(Mob kind, core::Vec2 position, double radius,
                                        double health) {
  if (map_->shortcut(position)) {
    throw std::invalid_argument("Mobs cannot spawn in a shortcut");
  }
  const auto& definition = mob_definition(kind);
  const auto& first = definition.rarities[Rarity::common];
  const auto entity = spawn_entity(EntityKind::mob, definition.name, position, radius, health);
  auto& value = profiles_.at(entity);
  value.mob = definition.kind;
  if (value.mob == Mob::termite_mound) {
    termite_mound_ids_.insert(entity);
  }
  value.damage = first && first->damage ? *first->damage : 0.0;
  if (first && first->attributes.contains("damage_lightning")) {
    value.damage = first->attributes.at("damage_lightning");
  }
  value.armor = first && first->armor ? *first->armor : 0.0;
  value.aggro_radius = combat_rules_.mob_aggro_radius;
  return entity;
}

void WorldInstance::announce_spawn(Mob kind, Rarity rarity) {
  // Called after placement/ownership is final. Allied summons, body segments
  // and mobs relocated from another world are not new wild spawns.
  if (rarity >= Rarity::super) {
    queue_chat(MobSpawnAnnouncement{{kind, rarity}});
  }
}

core::EntityId WorldInstance::spawn_mob_from_catalog(Mob kind, Rarity rarity, core::Vec2 position) {
  const auto entity = spawn_mob_with_radius(kind, rarity, position, sample_mob_radius(kind, rarity));
  announce_spawn(kind, rarity);
  return entity;
}

std::vector<core::Vec2> WorldInstance::spawn_mobs_at(Mob kind, Rarity rarity,
                                                   core::Vec2 position, std::size_t count) {
  return spawn_mobs_at_tracked(kind, rarity, position, count).positions;
}

WorldInstance::AdminSpawnBatch WorldInstance::spawn_admin_assembler(
    Rarity rarity, core::Vec2 position, std::size_t count, const AdminAssemblerOptions& options) {
  if (count < 1 || count > 100 || !position.finite()) {
    throw std::invalid_argument("Invalid administrative assembler spawn");
  }
  const double radius = map_object_radius_for_rarity(MapObjectKind::assembler, rarity);
  const double clearance = std::min(25.0, radius);
  if (map_->blocked(position, clearance) || !map_->reachable(position, clearance)) {
    throw std::invalid_argument("Invalid administrative spawn point");
  }
  if (options.custom_recipe) {
    const auto& custom = *options.custom_recipe;
    if (custom.inputs.empty() || custom.outputs.empty() ||
        custom.inputs.size() > core::CustomAssemblerRecipe::max_ingredients ||
        custom.outputs.size() > core::CustomAssemblerRecipe::max_ingredients) {
      throw std::invalid_argument("Invalid custom assembler recipe");
    }
  } else if (options.recipe && *options.recipe >= core::assembler_recipes.size()) {
    throw std::invalid_argument("Invalid assembler recipe");
  }
  interest_index_state_ = InterestIndex::unavailable;
  AdminSpawnBatch batch;
  batch.positions.reserve(count);
  batch.entities.reserve(count);
  constexpr double kGoldenAngle = 2.39996322972865332;
  for (std::size_t i = 0; i < count; ++i) {
    if (store_.size() + 1 > maximum_entities) break;
    core::Vec2 spawn_pos = position;
    if (i > 0) {
      const double burst_angle = static_cast<double>(i) * kGoldenAngle;
      const double jitter = std::min(std::max(12.0, radius * 0.4) * std::sqrt(static_cast<double>(i)),
                                     180.0);
      const core::Vec2 candidate = map_->resolve_move(
          position, {std::cos(burst_angle) * jitter, std::sin(burst_angle) * jitter}, clearance);
      if (!map_->blocked(candidate, clearance) && map_->reachable(candidate, clearance) &&
          map_->has_line_of_sight(position, candidate)) {
        spawn_pos = candidate;
      }
    }
    const std::uint32_t preset_recipe =
        options.custom_recipe
            ? 0u
            : options.recipe.value_or(static_cast<std::uint32_t>(
                  rng_.unit(core::RngStream::ecology) * core::assembler_recipes.size()));
    const auto entity = spawn_npc(MapObjectKind::assembler, rarity, spawn_pos, preset_recipe);
    if (!entity.valid()) break;
    auto& value = profiles_.at(entity);
    if (options.custom_recipe) {
      value.assembler_recipe = 20u;
      value.custom_assembler_recipe = options.custom_recipe;
    }
    if (options.ttl_seconds) {
      value.lifetime = *options.ttl_seconds > 0.0 ? elapsed_ + *options.ttl_seconds : 0.0;
    }
    if (options.max_uses && *options.max_uses > 0u) {
      value.assembler_uses_remaining = *options.max_uses;
    }
    refresh_entity_query(entity);
    batch.positions.push_back(store_.find(entity)->position);
    batch.entities.push_back(entity);
  }
  return batch;
}

bool WorldInstance::consume_assembler_uses(core::EntityId entity, std::uint32_t uses) {
  auto* value = profile(entity);
  if (!value || value->map_object != MapObjectKind::assembler || !value->assembler_uses_remaining) {
    return false;
  }
  if (uses >= *value->assembler_uses_remaining) {
    *value->assembler_uses_remaining = 0;
    erase_entity(entity);
    return true;
  }
  *value->assembler_uses_remaining -= uses;
  return false;
}

WorldInstance::AdminSpawnBatch WorldInstance::spawn_mobs_at_tracked(
    Mob kind, Rarity rarity, core::Vec2 position, std::size_t count) {
  if (kind == Mob::assembler) {
    return spawn_admin_assembler(rarity, position, count, {});
  }
  if (count < 1 || count > 100 || !position.finite()) {
    throw std::invalid_argument("Invalid administrative spawn");
  }
  const auto& definition = mob_definition(kind);
  if (!definition.rarities[rarity] || definition.role == MobRole::segment) {
    throw std::invalid_argument("Unavailable administrative mob");
  }
  const double clearance = radius_for_rarity(definition.simulation_radius_max, rarity);
  if (map_->mob_blocked(position, clearance) ||
      !map_->reachable(position, GardenMap::mob_wall_radius(clearance))) {
    throw std::invalid_argument("Invalid administrative spawn point");
  }
  interest_index_state_ = InterestIndex::unavailable;
  AdminSpawnBatch batch;
  batch.positions.reserve(count);
  batch.entities.reserve(count);
  constexpr double kGoldenAngle = 2.39996322972865332;
  for (std::size_t i = 0; i < count; ++i) {
    const auto required = static_cast<std::size_t>(
        std::max(1, catalog_->mob_behavior(kind).segment_count));
    if (store_.size() + required > maximum_entities) break;
    const double radius = sample_mob_radius(kind, rarity);
    core::Vec2 spawn_pos = position;
    double burst_angle = static_cast<double>(i) * kGoldenAngle;
    if (i > 0) {
      // Spawn tightly at the chosen point (never jumping to distant empty rooms
      // or across walls) with a tiny golden-angle jitter so collision & radial
      // burst knockback cleanly pop the stack outward on the next ticks.
      const double jitter =
          std::min(std::max(1.5, radius * 0.08) * std::sqrt(static_cast<double>(i)),
                   std::min(20.0, radius * 0.35));
      const core::Vec2 desired_delta{std::cos(burst_angle) * jitter,
                                     std::sin(burst_angle) * jitter};
      const core::Vec2 candidate = map_->resolve_mob_move(position, desired_delta, radius);
      if (!map_->mob_blocked(candidate, radius) &&
          map_->reachable(candidate, GardenMap::mob_wall_radius(radius)) &&
          map_->has_line_of_sight(position, candidate)) {
        spawn_pos = candidate;
      }
    }
    const auto entity = spawn_mob_with_radius(kind, rarity, spawn_pos, radius);
    if (!entity.valid()) break;
    if (auto* spawned_body = store_.find(entity);
        spawned_body && catalog_->mob_behavior(kind).segment_body == Mob::none) {
      const double heading = rng_.unit(core::RngStream::ecology) * tau;
      spawned_body->facing = {std::cos(heading), std::sin(heading)};
    }
    if (count > 1 && i > 0) {
      if (auto* spawned_profile = profile(entity)) {
        const double burst_speed = std::clamp(radius * 2.2, 140.0, 420.0);
        spawned_profile->knockback +=
            core::Vec2{std::cos(burst_angle), std::sin(burst_angle)} * burst_speed;
      }
    }
    announce_spawn(kind, rarity);
    batch.positions.push_back(store_.find(entity)->position);
    batch.entities.push_back(entity);
  }
  return batch;
}

std::size_t WorldInstance::despawn_mobs(std::span<const core::EntityId> heads) {
  std::set<core::EntityId> requested_roots;
  std::set<core::EntityId> targets;
  for (const auto head : heads) {
    if (!head.valid()) continue;
    requested_roots.insert(head);
    if (store_.find(head) != nullptr) {
      targets.insert(head);
    }
  }
  if (requested_roots.empty()) return 0;
  // Collect all descendants spawned by these heads (Ant Eggs laid by a Queen Ant,
  // Soldier Ants hatched from those eggs, summoned minions, carried mobs, and
  // body segments) even if the original head/egg already died.
  for_each_profile_of_kind(EntityKind::mob, [&](core::EntityId id, const EntityProfile& value) {
    if (targets.contains(id) || store_.find(id) == nullptr) return;
    if (value.spawn_root.valid() && requested_roots.contains(value.spawn_root)) {
      targets.insert(id);
    }
  });
  // Also collect any remaining attached segments, health-linked bodies, or summons.
  bool added = true;
  while (added) {
    added = false;
    for (const auto& [id, brain] : mob_brains_) {
      if (targets.contains(id)) continue;
      const auto* value = profile(id);
      const bool linked_leader = brain.leader.valid() && targets.contains(brain.leader);
      const bool linked_summoner = brain.summoner.valid() &&
                                   (targets.contains(brain.summoner) ||
                                    requested_roots.contains(brain.summoner));
      const bool linked_health =
          value && value->health_owner.valid() && targets.contains(value->health_owner);
      const bool linked_root =
          value && value->spawn_root.valid() && targets.contains(value->spawn_root);
      if ((linked_leader || linked_summoner || linked_health || linked_root) &&
          store_.find(id) != nullptr) {
        targets.insert(id);
        added = true;
      }
    }
  }
  if (targets.empty()) return 0;
  std::size_t removed_mobs{};
  for (const auto entity : targets) {
    const auto* value = profile(entity);
    if (!value || !value->segment) ++removed_mobs;
  }
  interest_index_state_ = InterestIndex::unavailable;
  for (const auto entity : targets) {
    erase_entity(entity);
  }
  return removed_mobs;
}

WorldInstance::AdminEntityCounts WorldInstance::admin_entity_counts() const {
  AdminEntityCounts counts;
  counts.players = players_.present().size();
  counts.rare_mobs = rare_mob_ids_.size();
  counts.drops = drops_.size();
  counts.entities = store_.size();
  for_each_profile_of_kind(EntityKind::mob, [&](core::EntityId id, const EntityProfile& value) {
    if (value.owner_life.valid() || value.map_object != MapObjectKind::none || !store_.find(id)) {
      return;
    }
    const auto* brain = mob_brains_.find(id);
    if ((brain && brain->leader.valid()) || value.health_owner.valid()) return;
    ++counts.mobs;
  });
  return counts;
}

std::size_t WorldInstance::clear_wild_mobs(bool include_rare) {
  std::vector<core::EntityId> heads;
  for_each_profile_of_kind(EntityKind::mob, [&](core::EntityId id, const EntityProfile& value) {
    if (value.owner_life.valid() || value.map_object != MapObjectKind::none || !store_.find(id)) {
      return;
    }
    if (!include_rare && value.rarity >= Rarity::super) return;
    const auto* brain = mob_brains_.find(id);
    if ((brain && brain->leader.valid()) || value.health_owner.valid()) return;
    heads.push_back(id);
  });
  if (heads.empty()) return 0;
  return despawn_mobs(heads);
}

std::size_t WorldInstance::trim_excess_spawn_mobs(std::optional<std::string_view> area_id,
                                                  bool include_rare) {
  std::vector<core::Vec2> player_positions;
  players_.for_each_present([&](const auto& player) {
    if (const auto* body = store_.find(player.body); body && body->alive) {
      player_positions.push_back(body->position);
    }
  });
  struct Candidate {
    core::EntityId id;
    bool engaged{};
    double min_player_dist_sq{};
  };
  std::map<std::size_t, std::vector<Candidate>> by_slot;
  for (const auto& [id, value] : profiles_) {
    if (!value.spawn_area || *value.spawn_area >= spawn_slots_.size()) continue;
    const auto slot_index = *value.spawn_area;
    const auto& slot = spawn_slots_[slot_index];
    if (area_id && slot.area->id != *area_id) continue;
    if (slot.population <= slot.capacity) continue;
    if (value.kind != EntityKind::mob || value.owner_life.valid() ||
        value.map_object != MapObjectKind::none) {
      continue;
    }
    if (!include_rare && value.rarity >= Rarity::super) continue;
    const auto* body = store_.find(id);
    if (!body) continue;
    const auto* brain = mob_brains_.find(id);
    if ((brain && brain->leader.valid()) || value.health_owner.valid()) continue;
    double nearest_sq = std::numeric_limits<double>::max();
    for (const auto& p : player_positions) {
      nearest_sq = std::min(nearest_sq, (body->position - p).squared_length());
    }
    const bool damaged = value.health + 1e-6 < value.max_health || contributions_.contains(id);
    by_slot[slot_index].push_back({id, damaged, nearest_sq});
  }
  std::vector<core::EntityId> heads;
  for (auto& [slot_index, list] : by_slot) {
    const auto& slot = spawn_slots_[slot_index];
    if (slot.population <= slot.capacity) continue;
    const std::size_t excess = slot.population - slot.capacity;
    // Prefer trimming idle/unhurt mobs farthest from any player first.
    std::ranges::sort(list, [](const Candidate& a, const Candidate& b) {
      if (a.engaged != b.engaged) return !a.engaged;
      return a.min_player_dist_sq > b.min_player_dist_sq;
    });
    const std::size_t take = std::min(excess, list.size());
    for (std::size_t i = 0; i < take; ++i) {
      heads.push_back(list[i].id);
    }
  }
  if (heads.empty()) return 0;
  return despawn_mobs(heads);
}

std::size_t WorldInstance::clear_drops(bool include_map_pickups) {
  std::vector<core::EntityId> targets;
  targets.reserve(drops_.size());
  for (const auto& drop : drops_) {
    if (!store_.find(drop.entity)) continue;
    if (!include_map_pickups) {
      if (const auto* value = profile(drop.entity); value && value->map_pickup) continue;
    }
    targets.push_back(drop.entity);
  }
  if (targets.empty()) return 0;
  interest_index_state_ = InterestIndex::unavailable;
  erase_drops(targets);
  return targets.size();
}

double WorldInstance::sample_mob_radius(Mob kind, Rarity rarity, double scale) {
  const auto& definition = mob_definition(kind);
  if (!definition.rarities[rarity]) {
    throw std::invalid_argument("Mob rarity is not present in the catalog: " +
                                std::string(mob_sid(kind)));
  }
  const double common_radius =
      definition.simulation_radius_min == definition.simulation_radius_max
          ? definition.simulation_radius
          : std::lerp(definition.simulation_radius_min, definition.simulation_radius_max,
                      rng_.unit(core::RngStream::ecology));
  return radius_for_rarity(common_radius, rarity) * scale;
}

core::EntityId WorldInstance::spawn_mob_with_radius(Mob kind, Rarity rarity, core::Vec2 position,
                                                    double radius) {
  const auto& definition = mob_definition(kind);
  if (!definition.rarities[rarity]) {
    throw std::invalid_argument("Mob rarity is not present in the catalog: " +
                                std::string(mob_sid(kind)));
  }
  const auto& rules = *definition.rarities[rarity];
  const double health = rules.health.value_or(1.0);
  const auto entity = spawn_mob(kind, position, radius, health);
  auto& value = profiles_.at(entity);
  value.rarity = rarity;
  if (rarity >= Rarity::super) rare_mob_ids_.insert(entity);
  if (kind == Mob::gambler) {
    value.npc_next_chat = elapsed_ + 30 + rng_.unit(core::RngStream::effects) * 30;
    configure_npc_equipment(entity);
  } else if (kind == Mob::ghost) {
    configure_npc_equipment(entity);
  }
  value.damage = rules.damage.value_or(0.0);
  if (rules.attributes.contains("damage_lightning")) {
    value.damage = rules.attributes.at("damage_lightning");
  }
  value.armor = rules.armor.value_or(0.0);
  if (kind == Mob::shell) {
    value.status.shield = value.status.shield_max = health;
  }
  const auto& behavior_value = catalog_->mob_behavior(kind);
  {
    if (behavior_value.mechanic("noContactDamage", 0) != 0) {
      value.damage = 0;
    }
    if (behavior_value.defends(MobDefenseKind::evasion)) {
      value.evasion = std::clamp(behavior_value.mechanic("evasion", 0.9), 0.0, 1.0);
    }
    value.invisible = behavior_value.defends(MobDefenseKind::invisible);
    const bool poison_contact = behavior_value.ability(MobAbilityKind::poison_contact) != nullptr ||
                                behavior_value.ability(MobAbilityKind::poison_aura) != nullptr;
    if (poison_contact) {
      double per_second = 0;
      if (const auto found = rules.attributes.find("poison_per_second");
          found != rules.attributes.end()) {
        per_second = found->second;
      }
      if (per_second > 0) {
        value.poison_on_hit = per_second;
        const auto duration = rules.attributes.find("poison_duration_seconds");
        value.poison_seconds = duration == rules.attributes.end() ? 3.0 : duration->second;
      }
    }
    if (behavior_value.segment_body != Mob::none && behavior_value.segment_count > 1) {
      const auto* index = &live_index();
      core::EntityId leader = entity;
      // Ocean-3 Leech links overlap by 20% of both radii; Centipedes
      // overlap by 1/11. The displayed radius is also the external hitbox.
      const bool centipede =
          kind == Mob::centipede || kind == Mob::centipede_evil ||
          kind == Mob::centipede_desert || kind == Mob::centipede_hel;
      const bool linked = centipede || kind == Mob::leech;
      auto previous = position;
      double previous_radius = radius;
      core::Vec2 direction{-1, 0};
      // Body segments have no catalogue stat rows (status: missing); they
      // inherit the head's complete health, damage and armor instead.
      const double segment_health = std::max(1.0, value.max_health);
      int count = behavior_value.segment_count;
      if (kind == Mob::centipede_hel && rarity <= Rarity::rare &&
          rng_.unit(core::RngStream::ecology) < behavior_value.mechanic("massiveSegmentChance", .01)) {
        // The wiki establishes the rare 50-link ceiling. The chance and
        // distribution are explicit local settings until a capture recovers them.
        const int maximum = std::clamp(static_cast<int>(
            behavior_value.mechanic("massiveSegmentMax", 50)), count, 50);
        if (maximum > count) {
          count += 1 + static_cast<int>(rng_.unit(core::RngStream::ecology) * (maximum - count));
        }
      }
      for (int part = 1; part < count && store_.size() < maximum_entities; ++part) {
        const double segment_radius =
            kind == Mob::centipede_hel ? sample_mob_radius(kind, rarity) : radius;
        const double spacing = (previous_radius + segment_radius) *
                               (centipede ? 1 / 1.1 : kind == Mob::leech ? .8 : 1);
        std::optional<core::Vec2> segment_position;
        if (linked) {
          // Bend around walls and other bodies before falling back to a
          // nearby free point. Only the immediate predecessor may overlap.
          // Hel centipedes use the same placement as the other chain mobs:
          // checking only terrain let their segments spawn inside players.
          for (int i = 0; i < 16; ++i) {
            const int turn = i % 2 ? (i + 1) / 2 : -i / 2;
            const auto heading = core::rotate(direction, turn * tau / 16);
            const auto candidate = previous + heading * spacing;
            if (position_available(candidate, segment_radius, leader, index)) {
              segment_position = candidate;
              direction = heading;
              break;
            }
          }
        }
        if (!segment_position) {
          const auto offset = direction * spacing;
          segment_position = free_near(linked ? previous + offset : position + offset * part,
                                       segment_radius, {}, index);
        }
        if (!segment_position) {
          break;
        }
        const auto segment =
            spawn_mob(behavior_value.segment_body, *segment_position, segment_radius, segment_health);
        {
          auto& segment_profile = profiles_.at(segment);
          segment_profile.rarity = rarity;
          segment_profile.damage = value.damage;
          segment_profile.armor = value.armor;
          segment_profile.invisible = value.invisible;
          segment_profile.segment = true;
          segment_profile.spawn_root = value.spawn_root.valid() ? value.spawn_root : entity;
          if (kind == Mob::leech) {
            segment_profile.health_owner = entity;
          }
        }
        auto& brain = mob_brains_[segment];
        brain.behavior = &catalog_->mob_behavior(behavior_value.segment_body);
        brain.leader = leader;
        if (linked) {
          brain.segment_index = static_cast<std::uint8_t>(part);
          store_.find(segment)->facing =
              core::normalized_or(previous - *segment_position, {1, 0}, 1e-9);
        }
        brain.follow_distance = spacing;
        brain.home = *segment_position;
        previous = *segment_position;
        previous_radius = segment_radius;
        brain.attack_timer = elapsed_ + 0.6;
        leader = segment;
        record(event::MobSegment{static_cast<std::size_t>(part)}, segment, {}, position);
      }
    }
  }
  return entity;
}

}  // namespace florr::world
