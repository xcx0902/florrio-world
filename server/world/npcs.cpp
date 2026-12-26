#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/petals/action.hpp"

#include <algorithm>
#include <array>
#include <cmath>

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
    effective[index].kind = mimic_target(source, effective[index].rarity);
  }
  for (std::size_t index = 0; index < effective.size(); ++index) {
    const auto item = effective[index];
    if (item.kind == Petal::none || petal_definition(item.kind).stackable) continue;
    for (std::size_t other = 0; other < effective.size(); ++other) {
      if (other == index || effective[other].kind != item.kind) continue;
      if (PetalPriority{effective[other].rarity, equipment[other].kind == Petal::mimic, other}
              .beats({item.rarity, equipment[index].kind == Petal::mimic, index})) {
        effective[index] = {};
        break;
      }
    }
  }
  state.speed_multiplier = 1;
  double rotation_bonus{};
  unsigned yin_yang{};
  // NPCs never switch stance. Breaks and reloads keep their place in the ring.
  std::size_t positions{};
  std::array<bool, std::tuple_size_v<NpcEquipment>> separate{};
  for (std::size_t index = 0; index < effective.size(); ++index) {
    const auto& item = effective[index];
    auto& copies = state.petals[index];
    const bool changed = item != state.effective_equipment[index];
    if (changed) {
      for (const auto& petal : copies) {
        if (petal.entity.valid()) erase_entity(petal.entity);
      }
      copies.clear();
    }
    if (item.kind == Petal::none) continue;
    const auto* rules = definition_for_rarity(item.kind, item.rarity);
    if (!rules) continue;
    if (changed && (gambler || !petal_definition(item.kind).passive)) {
      copies.resize(std::min(limits::maximum_petal_copies,
                             natural_petal_copies(item.kind, item.rarity, rules)));
    }
    if (!copies.empty()) {
      separate[index] = separate_orbit_copies(item.kind, item.rarity, rules);
      positions += separate[index] ? copies.size() : 1;
    }
    if (item.kind == Petal::faster) {
      rotation_bonus += rarity_attribute(rules, "rotation_speed", 0);
    }
    if (item.kind == Petal::powder) {
      state.speed_multiplier = std::max(state.speed_multiplier,
                                        1 + rarity_attribute(rules, "movement_speed", 0));
    }
    if (item.kind == Petal::yin_yang) ++yin_yang;
  }
  const OrbitLayout layout(positions);
  std::size_t ordinal{};
  for (std::size_t index = 0; index < effective.size(); ++index) {
    auto& copies = state.petals[index];
    if (copies.empty()) continue;
    for (auto& copy : copies) {
      copy.phase_offset = layout.offset(ordinal);
      if (separate[index]) ++ordinal;
    }
    if (!separate[index]) ++ordinal;
  }
  state.effective_equipment = effective;
  state.rotation_speed = (combat_rules_.orbit_speed + rotation_bonus) * (yin_yang % 2 ? -1 : 1);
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
    const double range = owner_profile->radius + rules.mechanic("corruptionRadius", 1200);
    std::vector<std::size_t> nearby;
    entity_query_->query(core::aabb_around(owner->position, range), nearby);
    for (const auto slot : nearby) {
      const auto* candidate = store_.find_slot(slot);
      auto* flower = candidate ? profile(candidate->id) : nullptr;
      if (!candidate || !candidate->alive || !flower || flower->kind != EntityKind::player ||
          flower->health <= 0 ||
          (candidate->position - owner->position).length() > range + flower->radius) continue;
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
  const PetalOwnerContext context{*owner, interactions, size_multiplier};
  std::map<core::EntityId, DamageEvent> aura_healing;
  bool uranium{};
  for (std::size_t index = 0; index < equipment.size(); ++index) {
    const auto& item = equipment[index];
    if (item.kind == Petal::none) continue;
    uranium = uranium || item.kind == Petal::uranium;
    auto& copies = state->petals[index];
    if (copies.empty()) continue;
    const auto& definition = petal_definition(item.kind);
    const auto* rules = &*definition.rarities[item.rarity];
    const auto& behavior_value = petal_behavior(item.kind);
    const bool support = support_petal(item.kind, behavior_value);
    const bool cluster = copies.size() > 1 && !separate_orbit_copies(item.kind, item.rarity, rules);
    const double radius = ((titan || gambler) && !support ? combat_rules_.attack_radius
                                                         : combat_rules_.neutral_radius) +
                          (owner_profile->radius - player_radius);
    const double reload = rules->reload_seconds.value_or(0);
    for (std::size_t copy = 0; copy < copies.size(); ++copy) {
      auto& slot = copies[copy];
      auto* body = store_.find(slot.entity);
      if (!body && slot.entity.valid()) {
        slot.start_reload(elapsed_, reload);
        if (item.kind == Petal::card) roll_card_suit(slot);
      }
      if (!body && (elapsed_ < slot.ready_at || store_.size() >= maximum_entities - maximum_drops)) {
        continue;
      }
      const double phase = state->phase + slot.phase_offset;
      auto target = orbit_point(owner_profile->previous_position, phase, radius, behavior_value);
      if (cluster) {
        target += cluster_offset(copy, copies.size(), definition.simulation_radius * size_multiplier);
      }
      if (!body) {
        const auto petal_radius = gambler
                                      ? gambler_petal_radius(item.kind, definition.simulation_radius)
                                      : definition.simulation_radius * size_multiplier;
        spawn_equipped_petal(slot, item,
                             {target, petal_radius, std::max(1.0, petal_health(*rules, slot.card_suit)),
                              gambler ? petal_damage(*rules, slot.card_suit) : 0,
                              owner->life, {}, entity, gambler});
        body = store_.find(slot.entity);
      }
      auto* value = profile(slot.entity);
      if (!body || !value) continue;
      value->orbit_radius = radius;
      value->orbit_phase = phase;
      value->previous_position = body->position;
      slot.active_seconds += dt;
      if (titan && support) {
        if (update_support_petal({context, slot, *body, *value, behavior_value, rules, target, dt})) {
          erase_entity(slot.entity);
          slot.start_reload(elapsed_, reload);
        } else {
          refresh_entity_query(slot.entity);
        }
        continue;
      }
      body->position = advance_scaled_orbit(body->position, target, value->orbit_velocity, dt,
                                            size_multiplier);
      body->facing = core::normalized_or(body->position - owner->position, {1, 0}, 1e-9);
      const double activation = rules->activation_seconds.value_or(0);
      if (titan && item.kind == Petal::monstera &&
          slot.active_seconds + 1e-9 >= activation) {
        const double seconds = std::clamp(slot.active_seconds - activation, 0.0, dt);
        const double heal = rarity_attribute(rules, "heal_per_second",
                                             rules->heal_per_second.value_or(
                                                 behavior_value.param("healPerSecond", 0))) * seconds;
        const double range = behavior_value.param("radius", 260) * size_multiplier;
        collect_monstera_heals({entity, {}, owner->life, owner->position, range, heal,
                                interactions, 1, 1, false}, dt, aura_healing);
      }
      refresh_entity_query(slot.entity);
    }
  }
  if (uranium) {
    owner_profile->status.poison_until = elapsed_ + 1;
  }
  for (auto& [recipient, heal] : aura_healing) {
    (void)recipient;
    pending_health_.push_back(std::move(heal));
  }
}
}  // namespace florr::world
