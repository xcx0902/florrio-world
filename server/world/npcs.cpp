#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/petals/action.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace florr::world {
namespace {
bool titan_excluded(Petal kind) {
  switch (kind) {
    case Petal::stick:
    case Petal::magic_stick:
    case Petal::beetle_egg:
    case Petal::ant_egg:
    case Petal::corruption:
    case Petal::sacrifice:
    case Petal::pharaoh_crown:
    case Petal::champion_crown:
    case Petal::square:
      return true;
    default:
      return false;
  }
}

double gambler_petal_radius(Petal kind, double fallback) {
  // The Hel recording carries these native radii at every observed rarity.
  switch (kind) {
    case Petal::clover: return 10;
    case Petal::dice: return 14;
    case Petal::chip:
    case Petal::card:
    case Petal::domino: return 13;
    default: return fallback;
  }
}

}  // namespace

void WorldInstance::announce_super_craft() {
  for (const auto entity : npc_ids_) {
    const auto* value = profile(entity);
    const auto* body = store_.find(entity);
    if (!value || !body || value->map_object != MapObjectKind::oracle) continue;
    const auto line = static_cast<std::uint32_t>(rng_.unit(core::RngStream::effects) * 3);
    record(event::NpcChat{event::NpcChat::Topic::oracle_prediction, line}, entity, body->life,
           body->position);
  }
}

void WorldInstance::set_forged_unique_types(std::span<const std::uint32_t> types) {
  std::set<Petal> next;
  for (const auto type : types) {
    if (const auto kind = petal_from_client(type)) next.insert(*kind);
  }
  if (next == forged_unique_types_) return;
  forged_unique_types_ = std::move(next);
  for (const auto entity : npc_ids_) {
    const auto* value = profile(entity);
    if (value && value->map_object == MapObjectKind::titan) configure_npc_equipment(entity);
  }
}

void WorldInstance::configure_npc_equipment(core::EntityId entity) {
  auto* value = profile(entity);
  if (!value || (value->map_object != MapObjectKind::trader &&
                              value->map_object != MapObjectKind::titan &&
                              value->mob != Mob::gambler)) return;
  auto equipment =
      value->npc_equipment ? *value->npc_equipment : NpcEquipment{};
  const auto previous = equipment;
  const bool trader = value->map_object == MapObjectKind::trader;
  const bool gambler = value->mob == Mob::gambler;
  static constexpr std::array gambler_petals{
      Petal::clover, Petal::dice, Petal::chip, Petal::card, Petal::domino,
      Petal::chip, Petal::card, Petal::dice, Petal::domino, Petal::chip};
  std::vector<Petal> choices;
  if (!gambler && !trader) {
    for (const auto& definition : catalog_->petals()) {
      if (!titan_excluded(definition.kind) && !forged_unique_types_.contains(definition.kind) &&
          definition.rarities[Rarity::unique]) {
        choices.push_back(definition.kind);
      }
    }
  }
  for (std::size_t index = 0; index < equipment.size(); ++index) {
    if (gambler) {
      const auto& rules = behavior(Mob::gambler);
      const auto count = std::clamp(static_cast<std::size_t>(
          rules.mechanic("petalCountCommon", 5) + rules.mechanic("petalCountPerRarity", 1) *
              client_rarity(value->rarity)), std::size_t{1}, equipment.size());
      if (index >= count) {
        equipment[index] = {};
      } else if (equipment[index].kind == Petal::none) {
        // Complete Hel recording rings establish this rarity progression.
        equipment[index] = {gambler_petals[index], value->rarity};
      }
    } else if (trader) {
      equipment[index] =
          index < 8 ? NpcEquipmentPetal{
                          Petal::coin, *rarity_from_client(static_cast<std::int64_t>(index))}
                    : NpcEquipmentPetal{};
    } else if (equipment[index].kind == Petal::none ||
               forged_unique_types_.contains(equipment[index].kind)) {
      const auto sample = static_cast<std::size_t>(
          rng_.unit(core::RngStream::ecology) * static_cast<double>(choices.size()));
      equipment[index] = choices.empty()
                             ? NpcEquipmentPetal{}
                             : NpcEquipmentPetal{choices[std::min(sample, choices.size() - 1)],
                                                  Rarity::unique};
    }
  }
  auto& state = npc_states_[entity];
  if (value->npc_equipment && equipment == previous) return;
  auto effective = equipment;
  for (std::size_t index = 0; index < effective.size(); ++index) {
    if (equipment[index].kind != Petal::mimic) continue;
    const auto source = equipment[(index + equipment.size() - 1) % equipment.size()].kind;
    effective[index].kind = source == Petal::mimic || source == Petal::corruption
                                ? Petal::none : source;
    if (effective[index].kind != Petal::none &&
        !definition_for_rarity(effective[index].kind, effective[index].rarity)) {
      effective[index] = {};
    }
  }
  for (std::size_t index = 0; index < effective.size(); ++index) {
    const auto item = effective[index];
    if (item.kind == Petal::none || petal_definition(item.kind).stackable) continue;
    for (std::size_t other = 0; other < effective.size(); ++other) {
      if (other == index || effective[other].kind != item.kind) continue;
      const bool mimic = equipment[index].kind == Petal::mimic;
      const bool other_mimic = equipment[other].kind == Petal::mimic;
      if (effective[other].rarity > item.rarity ||
          (effective[other].rarity == item.rarity &&
           ((!other_mimic && mimic) || (other_mimic == mimic && other < index)))) {
        effective[index] = {};
        break;
      }
    }
  }
  for (std::size_t index = 0; index < equipment.size(); ++index) {
    if (value->npc_equipment && effective[index] == state.effective_equipment[index]) continue;
    for (const auto& petal : state.petals[index]) {
      if (petal.entity.valid()) erase_entity(petal.entity);
    }
    state.petals[index].clear();
    const auto& item = effective[index];
    if (item.kind == Petal::none) continue;
    const auto& definition = petal_definition(item.kind);
    const auto* rules = definition_for_rarity(item.kind, item.rarity);
    if (!rules) continue;
    const unsigned copies =
        definition.passive && !gambler
            ? 0
            : petal_behavior(item.kind).ability == PetalAbility::multi_projectile
                ? 1
                : std::min(limits::maximum_petal_copies,
                           natural_petal_copies(item.kind, item.rarity, rules));
    state.petals[index].resize(copies);
  }
  state.effective_equipment = effective;
  state.rotation_speed = combat_rules_.orbit_speed;
  state.speed_multiplier = 1;
  double rotation_bonus{};
  unsigned yin_yang{};
  for (const auto& item : effective) {
    if (item.kind == Petal::none) continue;
    const auto* rules = definition_for_rarity(item.kind, item.rarity);
    if (item.kind == Petal::faster) {
      rotation_bonus += rarity_attribute(rules, "rotation_speed", 0);
    }
    if (item.kind == Petal::powder) {
      state.speed_multiplier = std::max(state.speed_multiplier,
                                        1 + rarity_attribute(rules, "movement_speed", 0));
    }
    if (item.kind == Petal::yin_yang) ++yin_yang;
  }
  state.rotation_speed = (state.rotation_speed + rotation_bonus) * (yin_yang % 2 ? -1 : 1);
  value->npc_equipment = std::make_shared<const NpcEquipment>(equipment);
}

void WorldInstance::update_npc_chat(core::EntityId entity) {
  auto* value = profile(entity);
  const auto* body = store_.find(entity);
  if (!value || !body || elapsed_ < value->npc_next_chat) return;
  using Topic = event::NpcChat::Topic;
  Topic topic;
  unsigned count{};
  if (value->map_object == MapObjectKind::trader) {
    topic = Topic::trader_idle;
    count = 3;
  } else if (value->map_object == MapObjectKind::oracle) {
    topic = Topic::oracle_idle;
    count = 41;
  } else if (value->map_object == MapObjectKind::titan) {
    topic = Topic::titan_idle;
    count = 8;
  } else if (value->mob == Mob::gambler) {
    topic = Topic::gambler_idle;
    count = 10;
  } else {
    return;
  }
  // LOCAL-CHOICE: the wiki records the lines, not their timing or audible range.
  value->npc_next_chat = elapsed_ + 30 + rng_.unit(core::RngStream::effects) * 30;
  const bool listener = std::ranges::any_of(players_.records(), [&](const auto& entry) {
    const auto& player = entry.second;
    const auto* listener_body = store_.find(player.body);
    return player.controller.valid() && player.phase == sim::PlayerPhase::alive &&
           listener_body && (listener_body->position - body->position).squared_length() <= 1800 * 1800;
  });
  if (!listener) return;
  const auto line = static_cast<std::uint32_t>(rng_.unit(core::RngStream::effects) * count);
  record(event::NpcChat{topic, line}, entity, body->life, body->position);
}

void WorldInstance::update_npc_equipment(core::EntityId entity, double dt) {
  const InteractionRules interactions(*this);
  auto* owner_profile = profile(entity);
  auto* owner = store_.find(entity);
  auto* state = npc_states_.find(entity);
  if (!owner_profile || !owner || !state || !owner_profile->npc_equipment) return;
  const auto& equipment = state->effective_equipment;
  const bool titan = owner_profile->map_object == MapObjectKind::titan;
  const double size_multiplier = titan ? titan_size_multiplier : 1;
  const bool gambler = owner_profile->mob == Mob::gambler;
  if (gambler && owner_profile->rarity >= Rarity::super && entity_query_) {
    const auto& rules = behavior(Mob::gambler);
    const double range = rules.mechanic("corruptionRadius", 350);
    std::vector<std::size_t> nearby;
    entity_query_->query(core::aabb_around(owner->position, range), nearby);
    for (const auto slot : nearby) {
      const auto* candidate = store_.find_slot(slot);
      auto* flower = candidate ? profile(candidate->id) : nullptr;
      if (!candidate || !candidate->alive || !flower || flower->kind != EntityKind::player ||
          flower->health <= 0 || (candidate->position - owner->position).length() > range) continue;
      const double duration = rules.mechanic("corruptionDurationSeconds", 1);
      flower->status.corrupted_until =
          std::max(flower->status.corrupted_until, elapsed_ + duration);
      flower->status.corrupted_duration =
          std::max(flower->status.corrupted_duration, duration);
      corrupt_summoned_beetles(candidate->life);
      // Corruption removes the native Undead state. Let the ordinary expiry
      // path handle the resulting death, preserving its locked Bandage rules.
      if (flower->status.undead(elapsed_)) flower->status.undead_until = elapsed_;
    }
  }
  state->phase = std::fmod(state->phase + state->rotation_speed * dt, tau);
  std::size_t layout{};
  for (std::size_t index = 0; index < equipment.size(); ++index) {
    if (equipment[index].kind == Petal::none) continue;
    const auto* rules = definition_for_rarity(equipment[index].kind, equipment[index].rarity);
    if (gambler || !petal_definition(equipment[index].kind).passive) {
      layout += separate_orbit_copies(equipment[index].kind, equipment[index].rarity, rules)
                    ? state->petals[index].size() : 1;
    }
  }
  layout = std::max(std::size_t{1}, layout);
  std::size_t ordinal{};
  std::map<core::EntityId, double> aura_healing;
  bool uranium{};
  for (std::size_t index = 0; index < equipment.size(); ++index) {
    const auto& item = equipment[index];
    if (item.kind == Petal::none) continue;
    const auto& definition = petal_definition(item.kind);
    const auto* rules = definition_for_rarity(item.kind, item.rarity);
    const auto& behavior_value = petal_behavior(item.kind);
    uranium = uranium || item.kind == Petal::uranium;
    if (!rules || (definition.passive && !gambler)) continue;
    const bool separate = separate_orbit_copies(item.kind, item.rarity, rules);
    auto& copies = state->petals[index];
    for (std::size_t copy = 0; copy < copies.size(); ++copy) {
      auto& slot = copies[copy];
      const double phase =
          state->phase + tau * static_cast<double>(ordinal) / static_cast<double>(layout);
      if (separate) ++ordinal;
      double radius = titan || gambler ? combat_rules_.attack_radius : combat_rules_.neutral_radius;
      if (behavior_value.ability == PetalAbility::heal_burst ||
          behavior_value.ability == PetalAbility::revive || item.kind == Petal::shell) {
        radius = combat_rules_.neutral_radius;
      }
      radius += owner_profile->radius - player_radius;
      auto target = owner_profile->previous_position +
                    core::Vec2{std::cos(phase), std::sin(phase)} *
                        radius * behavior_value.param("orbitScale", 1);
      if (!separate && copies.size() > 1) {
        const double angle =
            tau * static_cast<double>(copy) / static_cast<double>(copies.size());
        target += core::Vec2{std::cos(angle), std::sin(angle)} * definition.simulation_radius *
                  size_multiplier * (copies.size() == 2 ? 1 : 1.35);
      }
      if (!store_.find(slot.entity)) {
        if (slot.entity.valid()) {
          slot.ready_at = elapsed_ + rules->reload_seconds.value_or(0);
          if (item.kind == Petal::card) {
            slot.card_suit = static_cast<std::uint8_t>(rng_.unit(core::RngStream::effects) * 4);
          }
        }
        slot.entity = {};
        if (elapsed_ < slot.ready_at || store_.size() >= maximum_entities - maximum_drops) continue;
        const auto suit = slot.card_suit;
        const auto health = rules->health4 ? rules->health4->at(suit) : rules->health.value_or(1);
        const auto petal_radius = gambler
                                      ? gambler_petal_radius(item.kind, definition.simulation_radius)
                                      : definition.simulation_radius * size_multiplier;
        const auto petal = spawn_entity(EntityKind::petal, definition.name, target,
                                         petal_radius,
                                         std::max(1.0, health), {}, owner->life);
        auto& value = profiles_.at(petal);
        value.petal = item.kind;
        value.rarity = item.rarity;
        value.orbit = true;
        value.projectile_source = entity;
        value.card_suit = suit;
        if (gambler) {
          value.hostile = true;
          value.damage = rules->damage4 ? rules->damage4->at(suit) : rules->damage.value_or(0);
          if (item.kind == Petal::domino && rules->damage_range) {
            // Native f2727 selects this triangular double-six table from the
            // entity handle. Projection keeps that visible tile and damage equal.
            const auto tile = static_cast<std::uint8_t>(rng_.unit(core::RngStream::effects) * 28);
            value.domino_tile = tile;
            unsigned remainder = tile, first{}, second{};
            for (; first <= 6; ++first) {
              if (remainder <= first) {
                second = remainder;
                break;
              }
              remainder -= first + 1;
            }
            value.damage = rules->damage_range->at(1) * static_cast<double>(first * second) / 36;
          }
          if (item.kind == Petal::chip) value.evasion = rarity_attribute(rules, "evasion", 0);
        }
        slot.entity = petal;
        slot.active_seconds = 0;
      }
      auto* body = store_.find(slot.entity);
      auto* value = profile(slot.entity);
      if (!body || !value) continue;
      value->orbit_radius = radius;
      value->orbit_phase = phase;
      value->previous_position = body->position;
      slot.active_seconds += dt;
      const auto advance = [&](core::Vec2 point) {
        if (!titan) {
          return advance_orbit_spring(body->position, point, value->orbit_velocity, dt);
        }
        // Keep the native spring in unscaled units so the enlarged ring can
        // follow the same angular speed and still reach healing recipients.
        auto velocity = value->orbit_velocity * (1 / size_multiplier);
        const auto offset = advance_orbit_spring(
            {}, (point - body->position) * (1 / size_multiplier), velocity, dt);
        value->orbit_velocity = velocity * size_multiplier;
        return body->position + offset * size_multiplier;
      };
      const auto approach = [&](core::Vec2 point, double contact_radius) {
        const auto before = body->position;
        body->position = advance(point);
        const auto travel = body->position - before;
        const double fraction = travel.squared_length() > 1e-9
                                    ? std::clamp((point - before).dot(travel) /
                                                     travel.squared_length(), 0.0, 1.0) : 0;
        refresh_entity_query(slot.entity);
        return (point - (before + travel * fraction)).length() <= contact_radius;
      };
      const auto consume = [&] {
        erase_entity(slot.entity);
        slot.entity = {};
        slot.ready_at = elapsed_ + rules->reload_seconds.value_or(0);
        slot.active_seconds = 0;
        slot.revive_target = {};
        slot.revive_seconds = 0;
      };
      const double activation = rules->activation_seconds.value_or(0);
      if (titan && slot.active_seconds + 1e-9 >= activation &&
          (behavior_value.ability == PetalAbility::heal_burst || item.kind == Petal::shell)) {
        core::EntityId recipient;
        double best = item.kind == Petal::shell ? std::numeric_limits<double>::max() : 0;
        if (interactions.allows_team_healing()) {
          const double search = behavior_value.param("searchRadius", 220) * size_multiplier;
          for (const auto& [account, player] : players_.records()) {
            (void)account;
            const auto* candidate = store_.find(player.body);
            const auto* candidate_profile = profile(player.body);
            if (player.phase != sim::PlayerPhase::alive || !candidate || !candidate_profile ||
                candidate_profile->status.burrow_until > elapsed_ ||
                candidate_profile->status.undead(elapsed_) ||
                (candidate->position - owner->position).squared_length() > search * search ||
                interactions.corrupted(player.life)) continue;
            double missing = petal_healing_capacity(*candidate_profile, stats(player.life), elapsed_);
            for (const auto& change : pending_health_) {
              if (change.target == player.body && change.amount > 0) missing -= change.amount;
            }
            if ((item.kind == Petal::shell && candidate_profile->status.shield < best) ||
                (item.kind != Petal::shell && missing > best)) {
              best = item.kind == Petal::shell ? candidate_profile->status.shield : missing;
              recipient = player.body;
            }
          }
        }
        const auto* recipient_body = store_.find(recipient);
        auto* recipient_profile = profile(recipient);
        if (recipient_body && recipient_profile) {
          if (approach(recipient_body->position, recipient_profile->radius + value->radius + 2)) {
            if (item.kind == Petal::shell) {
              const double shield = rarity_attribute(rules, "shield", 0);
              recipient_profile->status.shield += shield;
              recipient_profile->status.shield_max =
                  std::max(recipient_profile->status.shield_max, recipient_profile->status.shield);
              record(event::PetalShield{shield, recipient},
                     slot.entity, owner->life, body->position);
            } else {
              const double heal = rules->heal.value_or(0);
              pending_health_.push_back({recipient, slot.entity, {}, owner->life, heal,
                                         DamageKind::true_damage, DamageCause::petal_heal});
              record(event::PetalHeal{heal}, slot.entity, owner->life, body->position);
            }
            consume();
          }
          continue;
        }
      }
      if (titan && behavior_value.ability == PetalAbility::revive && interactions.allows_revival()) {
        const auto eligible = [&](const sim::PlayerRecord* player) {
          return player && player->phase == sim::PlayerPhase::dead && player->controller.valid() &&
                 store_.find(player->body) && !interactions.corrupted(player->life) &&
                 (!unrevivable_until_.contains(player->account) ||
                  unrevivable_until_.at(player->account) <= elapsed_);
        };
        const auto* fallen = players_.find_life(slot.revive_target);
        if (!eligible(fallen)) {
          fallen = nullptr;
          slot.revive_target = {};
          slot.revive_seconds = 0;
          double nearest = behavior_value.param("searchRadius", 220) * size_multiplier;
          for (const auto& [account, player] : players_.records()) {
            (void)account;
            if (!eligible(&player)) continue;
            const double distance = (store_.find(player.body)->position - owner->position).length();
            if (distance < nearest) {
              nearest = distance;
              fallen = &player;
            }
          }
          if (fallen) slot.revive_target = fallen->life;
        }
        const auto* corpse = fallen ? store_.find(fallen->body) : nullptr;
        if (corpse) {
          if (approach(corpse->position, 5)) {
            body->position = corpse->position;
            refresh_entity_query(slot.entity);
            value->orbit_velocity = {};
            slot.revive_seconds += dt;
            if (slot.revive_seconds + 1e-9 >= activation &&
                rescue_player(owner->life, fallen->life, 5,
                               rarity_attribute(rules, "unrevivable_duration", 600), true)) {
              consume();
            }
          }
          continue;
        }
      }
      body->position = advance(target);
      body->facing = core::normalized_or(body->position - owner->position, {1, 0}, 1e-9);
      if (titan && item.kind == Petal::monstera &&
          slot.active_seconds + 1e-9 >= activation) {
        const double seconds = std::clamp(slot.active_seconds - activation, 0.0, dt);
        const double heal = rarity_attribute(rules, "heal_per_second",
                                             rules->heal_per_second.value_or(
                                                 behavior_value.param("healPerSecond", 0))) * seconds;
        const double range = behavior_value.param("radius", 260) * size_multiplier;
        for (const auto& [account, player] : players_.records()) {
          (void)account;
          const auto* recipient = store_.find(player.body);
          auto* recipient_profile = profile(player.body);
          if (player.phase == sim::PlayerPhase::alive && recipient && recipient_profile &&
              (recipient->position - owner->position).squared_length() <= range * range) {
            recipient_profile->status.monstera_heal_until =
                std::max(recipient_profile->status.monstera_heal_until,
                         elapsed_ + std::max(dt * 3.0, 0.25));
            if (petal_healing_capacity(*recipient_profile, stats(player.life), elapsed_) > 0) {
              aura_healing[player.body] = std::max(aura_healing[player.body], heal);
            }
          }
        }
      }
      refresh_entity_query(slot.entity);
    }
    if (!separate) ++ordinal;
  }
  if (uranium) {
    owner_profile->status.poison_until = elapsed_ + 1;
  }
  for (const auto& [recipient, heal] : aura_healing) {
    pending_health_.push_back({recipient, entity, {}, owner->life, heal, DamageKind::true_damage,
                               DamageCause::petal_heal_aura});
  }
}
}  // namespace florr::world
