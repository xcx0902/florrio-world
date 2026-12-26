#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/combat/candidates.hpp"
#include "world/combat/damage.hpp"
#include "world/interactions.hpp"

#include <algorithm>
#include <map>

namespace florr::world {

void WorldInstance::resolve_contacts(double dt, const TickTasks& tasks) {
  std::optional<EntityQuery> lightning_targets(std::in_place, *this);
  InteractionRules interactions(*this);
  using Role = InteractionRules::Source;
  struct Source {
    const sim::Body* body;
    EntityProfile* profile;
    Role role;
    bool deferred_sweep() const { return role == Role::summon || role == Role::summon_projectile; }
  };
  std::vector<core::EntityId> spent_projectiles;
  std::set<core::EntityId> consumed_projectiles;
  std::vector<core::EntityId> broken_petals;
  using Sources = std::vector<Source>;
  auto blocks = tasks.collect<Sources>(profiles_.slot_count(), 1024,
                                       [&](std::size_t slot, Sources& block) {
    auto* entry = profiles_.find_slot(slot);
    if (!entry) return;
    auto& [entity, value] = *entry;
    const auto* first = store_.find(entity);
    if (!first) return;
    const auto role = interactions.contact_source(*first, value);
    if (role == Role::none) return;
    if (value.petal == Petal::glass) {
      std::erase_if(value.contact_cooldowns,
                    [&](const auto& pair) { return pair.second <= elapsed_; });
    }
    block.push_back({first, &value, role});
  });
  Sources sources;
  if (!blocks.empty()) {
    sources = std::move(blocks.front());
    std::size_t total = sources.size();
    for (std::size_t i = 1; i < blocks.size(); ++i) total += blocks[i].size();
    sources.reserve(total);
    for (std::size_t i = 1; i < blocks.size(); ++i) {
      sources.insert(sources.end(), blocks[i].begin(), blocks[i].end());
    }
  }

  const auto detect = [&](std::size_t i, auto& pool) {
    const auto& source = sources[i];
    const auto* first = source.body;
    const auto* first_profile = source.profile;
    const auto previous = first_profile->previous_position;
    const double envelope = first_profile->radius + combat_rules_.mob_speed + mob_radius;
    const core::Aabb broad{std::min(previous.x, first->position.x) - envelope,
                           std::min(previous.y, first->position.y) - envelope,
                           std::max(previous.x, first->position.x) + envelope,
                           std::max(previous.y, first->position.y) + envelope};
    const auto start = pool.size();
    snapshot_grid_.for_each(broad, [&](std::uint32_t slot) {
      const auto* second = store_.find_slot(slot);
      if (!second || !second->alive || second == first) return;
      const auto* target = profile(second->id);
      if (!target) return;
      // Summons can request a squad callback before the geometry test. Keep
      // that order even for a near miss. All other sweeps are read-only.
      if (source.deferred_sweep() ||
          swept_overlap(previous, first->position, target->previous_position,
                        second->position, first_profile->radius + target->radius)) {
        pool.push_back(slot);
      }
    });
    auto candidates = std::span(pool).subspan(start);
    std::sort(candidates.begin(), candidates.end());
    if (first_profile->kind == EntityKind::projectile) {
      std::stable_sort(candidates.begin(), candidates.end(), [&](auto left, auto right) {
        const auto* left_body = store_.find_slot(left);
        const auto* right_body = store_.find_slot(right);
        return segment_fraction(previous, first->position, left_body->position) <
               segment_fraction(previous, first->position, right_body->position);
      });
    }
  };

  const auto nearby_bean_ally = [&](const EntityProfile& bean) {
    constexpr double radius = 500;  // Local choice: center-to-center from the wearer.
    const auto& map_id = map_->map_id();
    if (map_id == "hel" || map_id == "battle_royale" ||
        map_id.starts_with("br/") || map_id.starts_with("pvp")) return false;
    const auto* wearer = players_.find_life(bean.owner_life);
    const auto* origin = wearer ? store_.find(wearer->body) : nullptr;
    if (!origin || !origin->alive || interactions.corrupted(bean.owner_life)) return false;
    bool found{};
    snapshot_grid_.for_each(core::aabb_around(origin->position, radius), [&](std::uint32_t slot) {
      if (found) return;
      const auto* body = store_.find_slot(slot);
      const auto* flower = body ? profile(body->id) : nullptr;
      if (!body || !body->alive || !flower || flower->kind != EntityKind::player ||
          flower->health <= 0 ||
          interactions.relation(bean.owner, flower->owner) != InteractionRules::Relation::ally ||
          (body->position - origin->position).squared_length() > radius * radius) return;
      const auto* member = players_.find_life(body->life);
      found = member && member->phase == sim::PlayerPhase::alive && member->controller.valid() &&
              !interactions.corrupted(member->life);
    });
    return found;
  };
  // All contacts in this pass use the same pre-impact positions.
  std::map<core::LifeId, bool> bean_allies;
  const auto attack_damage = [&](const EntityProfile& value, bool orbiting) {
    double damage = value.damage;
    if (orbiting && value.petal == Petal::bean && value.owner.valid()) {
      auto [ally, inserted] = bean_allies.try_emplace(value.owner_life);
      if (inserted) ally->second = nearby_bean_ally(value);
      if (!ally->second) {
        if (const auto* rules = definition_for_rarity(value.petal, value.rarity)) {
          damage = rules->damage_alone.value_or(damage);
        }
      }
    }
    if (orbiting) {
      damage *= petal_behavior(value.petal).param("damageMultiplier", 1);
    }
    if (value.petal == Petal::triangle) {
      if (const auto* rules = definition_for_rarity(Petal::triangle, value.rarity)) {
        const auto boost_rarity = static_cast<std::uint32_t>(rarity_attribute(
            rules, "triangle_boost_rarity_index", client_rarity(value.rarity)));
        int count = 0;
        for (const auto i : petal_indices(value.owner_life)) {
          const auto& slot = petal_slots_[i];
          if (slot.kind == Petal::triangle && petal_enabled(slot) &&
              client_rarity(slot.rarity) == boost_rarity) {
            ++count;
          }
        }
        if (client_rarity(value.rarity) == boost_rarity) {
          count = std::max(0, count - 1);
        }
        damage = rarity_attribute(rules, "triangle_base_damage", value.damage) +
                 rarity_attribute(rules, "triangle_bonus_damage", 0) * count;
      }
    }
    return damage;
  };

  const auto resolve = [&](std::size_t i, std::span<const std::size_t> candidates) {
    const auto& [first, first_profile, role] = sources[i];
    const auto entity = first->id;
    const bool projectile = first_profile->kind == EntityKind::projectile;
    if (projectile && consumed_projectiles.contains(entity)) {
      return;
    }
    const bool player = role == Role::flower;
    const bool summon = role == Role::summon;
    const bool gambler_petal = role == Role::gambler_petal;
    const bool orbiting_petal = first_profile->kind == EntityKind::petal && role != Role::ground;
    const bool ground_pollen = role == Role::ground && first_profile->petal == Petal::pollen;
    const bool ground_wax = role == Role::ground && first_profile->petal == Petal::wax;
    const bool petal_projectile = role == Role::petal_projectile;
    const bool durable_projectile =
        petal_projectile || (projectile && first_profile->native_projectile_type != 0);
    for (const auto candidate : candidates) {
      const auto* second = store_.find_slot(candidate);
      const auto target = second->id;
      const auto* second_profile = profile(target);
      if (!second_profile) {
        continue;
      }
      const auto contact =
          interactions.damage_contact(role, *first, *first_profile, *second, *second_profile);
      if (!contact) {
        continue;
      }
      const auto [enemy_player, target_cog, target_gambler_petal] = *contact;
      if (sources[i].deferred_sweep() &&
          !swept_overlap(first_profile->previous_position, first->position,
                         second_profile->previous_position, second->position,
                         first_profile->radius + second_profile->radius)) {
        continue;
      }

      const auto cause = projectile ? DamageCause::projectile_contact
                         : first_profile->kind == EntityKind::petal ? DamageCause::petal_contact
                                                                    : DamageCause::body_contact;
      const auto source_life =
          first_profile->owner_life.valid() ? first_profile->owner_life : first->life;
      record(event::Collision{cause, {first->id, first_profile->owner, source_life}}, second->id,
             second->life, second->position);
      if (ground_wax && second_profile->kind == EntityKind::projectile &&
          second_profile->hostile && !second_profile->projectile_attached) {
        if (!consumed_projectiles.insert(target).second)
          continue;
        // Wax blocks the shot without dealing damage itself. Native hostile
        // projectiles have no attacker pass, so the ground body owns this hit.
        DamageEvent absorbed;
        absorbed.target = entity;
        absorbed.attacker = target;
        absorbed.owner = second_profile->owner;
        absorbed.attacker_life = second_profile->owner_life;
        absorbed.amount = -second_profile->damage;
        absorbed.kind = DamageKind::physical;
        absorbed.cause = DamageCause::projectile_contact;
        absorbed.poison_dps = second_profile->poison_on_hit;
        absorbed.poison_seconds = second_profile->poison_seconds;
        absorbed.poison_mob = second_profile->mob;
        if (const auto* shooter = profile(second_profile->projectile_source)) {
          absorbed.poison_mob = shooter->mob;
        }
        apply_damage(absorbed);
        spent_projectiles.push_back(target);
        continue;
      }
      if (orbiting_petal && first_profile->petal == Petal::lightning) {
        spawn_lightning(first->id, first_profile->owner, source_life, second->position,
                        first_profile->chain_damage, first_profile->chain_bounces, 260, 0.3,
                        second->id);
        broken_petals.push_back(first->id);
        break;
      }
      if (first_profile->petal == Petal::glass) {
        first_profile->contact_cooldowns[target] = elapsed_ + 1;
      }
      DamageEvent hit;
      hit.target = second->id;
      hit.attacker = first->id;
      hit.owner = first_profile->owner;
      hit.attacker_life = source_life;
      const double damage = attack_damage(*first_profile, orbiting_petal);
      // Petal-Attraction-2 slot durability supports ten exchanges per contact
      // tick (Corn 145800 HP versus Dummy 810 damage); the current Multihitting
      // wiki also states the ten-hit limit. See petal-attraction2.md.
      // Glass retains its explicit per-target cooldown; other projectiles and
      // ground effects retain their own contact/lifetime rules.
      const bool petal_exchange =
          (orbiting_petal || petal_projectile) && first_profile->petal != Petal::glass &&
          (second_profile->kind == EntityKind::mob ||
           (enemy_player && second_profile->kind != EntityKind::projectile) ||
           second_profile->native_projectile_type == 8);
      const bool pvp_body_petal =
          enemy_player && (((first_profile->kind == EntityKind::petal || petal_projectile) &&
                            second_profile->kind == EntityKind::player) ||
                           (player && second_profile->kind == EntityKind::petal));
      // Wax, Jelly, Carrot and PvP flower/petal pairs exchange only once per tick.
      // Keep ordered, current-health durability even for a single exchange.
      const bool multihit =
          petal_exchange && !pvp_body_petal && first_profile->petal != Petal::wax &&
          first_profile->petal != Petal::jelly && first_profile->petal != Petal::carrot &&
          second_profile->petal != Petal::wax && second_profile->petal != Petal::jelly;
      const bool target_projectile = second_profile->kind == EntityKind::projectile &&
                                     second_profile->native_projectile_type != 0;
      const bool durability_exchange =
          petal_exchange || durable_projectile ||
          ((player || summon || role == Role::gambler || orbiting_petal) && target_projectile);
      hit.amount = durability_exchange ? -damage : -contact_damage(*first_profile, damage);
      hit.pvp_body_petal = pvp_body_petal;
      if (durability_exchange) {
        hit.contact_petal = first->id;
        hit.contact_mob = second->id;
      }
      hit.kind = first_profile->petal == Petal::blueberries ||
                         (first_profile->petal == Petal::mjolnir &&
                          first_profile->rarity == Rarity::unique) ||
                         first_profile->mob == Mob::spider_mecha
                     ? DamageKind::lightning
                     : DamageKind::physical;
      if (first_profile->petal == Petal::blueberries) {
        record(event::LightningArc{first->position, -hit.amount,
                 event::LightningArc::Origin::blueberries, {first->id, first_profile->owner, source_life}},
               target, second->life, second->position);

      }
      hit.cause = cause;
      hit.slow_factor = first_profile->slow_on_hit;
      hit.slow_seconds = first_profile->slow_seconds;
      hit.slow_electric = first_profile->slow_electric;
      hit.slow_rarity = first_profile->rarity;
      hit.armor_debuff = first_profile->armor_debuff_on_hit;
      hit.armor_debuff_seconds = first_profile->armor_debuff_seconds;
      hit.armor_debuff_stacks = first_profile->armor_debuff_stacks;
      hit.heal_reduction = first_profile->heal_reduction_on_hit;
      hit.heal_reduction_seconds = first_profile->heal_reduction_seconds;
      hit.poison_dps = first_profile->poison_on_hit;
      hit.poison_seconds = first_profile->poison_seconds;
      hit.poison_mob = first_profile->mob;
      if (const auto* source = profile(first_profile->projectile_source); source) {
        hit.poison_mob = source->mob;
      }
      if (player) {
        const auto talents = talent_stats(first_profile->owner);
        hit.poison_dps = std::max(hit.poison_dps, first_profile->damage * talents.body_poison);
        if (talents.body_poison > 0) {
          hit.poison_seconds = talents.body_poison_seconds;
        }
      }
      if ((!durability_exchange || gambler_petal) && first_profile->petal == Petal::dice &&
          first_profile->owner_life.valid()) {
        double luck = player_stats(first_profile->owner_life).luck;
        if (gambler_petal) {
          luck = rarity_attribute(definition_for_rarity(Petal::clover, first_profile->rarity),
                                  "luck", 0);
        }
        const double chance = std::clamp(0.05 + 0.04 * luck, 0.0, 1.0);
        if (rng_.unit(core::RngStream::effects) < chance) {
          hit.amount *= 35;
          record(event::DiceCritical{-hit.amount}, first->id, first->life, first->position);
        }
      }
      hit.chain = first_profile->chain_bounces;
      hit.chain_damage = first_profile->chain_damage;
      hit.knockback = first_profile->knockback_amount;

      DamageEvent retaliation;
      if (!projectile || durable_projectile) {
        if (durable_projectile || second_profile->kind == EntityKind::mob || target_cog ||
            target_gambler_petal || enemy_player ||
            target_projectile ||
            (ground_pollen && second_profile->damage > 0)) {
          retaliation.target = first->id;
          retaliation.attacker = second->id;
          retaliation.owner = second_profile->owner;
          retaliation.attacker_life =
              second_profile->owner_life.valid() ? second_profile->owner_life : second->life;
          const double retaliation_damage =
              enemy_player ? attack_damage(*second_profile,
                                           second_profile->kind == EntityKind::petal &&
                                               (second_profile->orbit || second_profile->web_flight))
                           : second_profile->damage;
          retaliation.amount = durability_exchange
                                   ? -retaliation_damage
                                   : -contact_damage(*second_profile, retaliation_damage);
          retaliation.pvp_body_petal = pvp_body_petal;
          if (first_profile->petal == Petal::privet) {
            retaliation.amount = -std::max(first_profile->max_health, -retaliation.amount);
          }
          retaliation.kind =
              second_profile->mob == Mob::jellyfish || second_profile->mob == Mob::spider_mecha ||
                      second_profile->petal == Petal::blueberries ||
                      (second_profile->petal == Petal::mjolnir &&
                       second_profile->rarity == Rarity::unique)
                  ? DamageKind::lightning
                  : DamageKind::physical;
          retaliation.cause = target_cog ? DamageCause::cogwheel_contact
                              : enemy_player && second_profile->kind == EntityKind::player
                                  ? DamageCause::body_contact
                              : enemy_player && second_profile->kind == EntityKind::petal
                                  ? DamageCause::petal_contact
                              : second_profile->kind == EntityKind::projectile
                                  ? DamageCause::projectile_contact : DamageCause::mob_contact;
          retaliation.poison_dps = second_profile->poison_on_hit;
          retaliation.poison_seconds = second_profile->poison_seconds;
          retaliation.poison_mob = second_profile->mob;
          if (target_projectile || enemy_player) {
            retaliation.slow_factor = second_profile->slow_on_hit;
            retaliation.slow_seconds = second_profile->slow_seconds;
            retaliation.slow_electric = second_profile->slow_electric;
            retaliation.slow_rarity = second_profile->rarity;
            retaliation.armor_debuff = second_profile->armor_debuff_on_hit;
            retaliation.armor_debuff_seconds = second_profile->armor_debuff_seconds;
            retaliation.armor_debuff_stacks = second_profile->armor_debuff_stacks;
            retaliation.heal_reduction = second_profile->heal_reduction_on_hit;
            retaliation.heal_reduction_seconds = second_profile->heal_reduction_seconds;
            retaliation.knockback = second_profile->knockback_amount;
            retaliation.chain = second_profile->chain_bounces;
            retaliation.chain_damage = second_profile->chain_damage;
          }
          if (enemy_player && second_profile->kind == EntityKind::player) {
            const auto talents = talent_stats(second_profile->owner);
            retaliation.poison_dps = std::max(retaliation.poison_dps,
                                              second_profile->damage * talents.body_poison);
            if (talents.body_poison > 0) {
              retaliation.poison_seconds = talents.body_poison_seconds;
            }
          }
          if (durability_exchange) {
            retaliation.contact_petal = first->id;
            retaliation.contact_mob = second->id;
          }
          if ((player || summon) &&
              (second_profile->mob == Mob::firefly || second_profile->mob == Mob::firefly_magic)) {
            auto* brain = mob_brains_.find(second->id);
            if (brain && elapsed_ + 1e-9 >= brain->lightning_timer) {
              const auto& rules =
                  mob_definition(second_profile->mob).rarities[second_profile->rarity];
              if (rules && rules->attributes.contains("lightning")) {
                const int bounces = static_cast<int>(rarity_attribute(rules, "bounces", 5));
                spawn_lightning(second->id, second_profile->owner, second->life, second->position,
                                rules->attributes.at("lightning"), bounces,
                                brain->behavior->mechanic("lightningChainRadius", 360), 0.35,
                                first->id);
                // Repeated-contact cooldown is not exposed by the capture/wiki.
                brain->lightning_timer =
                    elapsed_ + brain->behavior->mechanic("lightningContactInterval", 1);
              }
            }
          }
        }
      }
      for (int repeat = 0; repeat < (multihit ? 10 : 1); ++repeat) {
        apply_damage(hit);
        if (retaliation.target.valid()) {
          apply_damage(retaliation);
        }
      }
      if (target_projectile && !second_profile->projectile_attached) {
        record(event::ProjectileHit{}, target, second->life, second->position);
      }
      if (projectile) {
        if (durable_projectile) {
          if (first_profile->petal == Petal::carrot) {
            const auto normal = core::normalized_or(
                first->position - second->position, first_profile->velocity * -1, 1e-9);
            const double inward = first_profile->velocity.dot(normal);
            if (inward < 0) {
              first_profile->velocity = first_profile->velocity - normal * (2.0 * inward);
              first_profile->projectile_heading =
                  core::normalized_or(first_profile->velocity, normal, 1e-9);
              const double inertia_inward = first_profile->petal_projectile_inertia.dot(normal);
              if (inertia_inward < 0) {
                first_profile->petal_projectile_inertia =
                    first_profile->petal_projectile_inertia - normal * (2.0 * inertia_inward);
              }
              if (auto* mutable_first = store_.find(first->id)) {
                mutable_first->facing = first_profile->projectile_heading;
              }
            }
          }
          record(event::ProjectileHit{}, first->id, first->life, first->position);
          continue;
        }
        consumed_projectiles.insert(first->id);
        spent_projectiles.push_back(first->id);
        break;
      }
    }
  };
  // Bound scratch memory even if every source covers the entire map. Positions
  // and the grid stay frozen until separation, including between windows.
  constexpr std::size_t slot_budget = 4 * 1024 * 1024;
  const auto window = std::max<std::size_t>(1, slot_budget / (store_.size() + 1));
  for (std::size_t begin = 0; begin < sources.size(); begin += window) {
    const auto count = std::min(window, sources.size() - begin);
    const ContactCandidates<32> hits(tasks, count, [&](std::size_t i, auto& pool) {
      detect(begin + i, pool);
    });
    for (std::size_t i = 0; i < count; ++i) resolve(begin + i, hits[i]);
  }
  lightning_targets.reset();  // Body separation moves targets before on-hit chains.
  resolve_body_collisions(dt, tasks);
  for (const auto entity : spent_projectiles) {
    auto* body = store_.find(entity);
    auto* value = profile(entity);
    if (body) {
      record(event::ProjectileHit{}, entity, body->life, body->position);
      if (value && value->chain_bounces > 0) {
        // Chain lightning travels from the impact.
        // The hit target already queued its own damage above.
      }
    }
    erase_entity(entity);
  }
  for (const auto entity : broken_petals) {
    break_petal(entity, PetalBreakCause::lightning_contact);
  }
}

}  // namespace florr::world
