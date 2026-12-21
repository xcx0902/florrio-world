#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/combat/candidates.hpp"
#include "world/combat/damage.hpp"

#include <algorithm>

namespace florr::world {

void WorldInstance::resolve_contacts(double dt, const TickTasks& tasks) {
  std::optional<EntityQuery> lightning_targets(std::in_place, *this);
  struct Source {
    const sim::Body* body;
    EntityProfile* profile;
    bool orbiting_petal, mob_cog, gambler_petal, ground_pollen, ground_honey, ground_uranium,
        ground_wax;
    bool projectile, summon_projectile, petal_projectile, player, summon, gambler_body;
  };
  std::vector<Source> sources;
  std::vector<core::EntityId> spent_projectiles;
  std::set<core::EntityId> consumed_projectiles;
  std::vector<core::EntityId> broken_petals;
  std::map<core::AccountId, std::vector<core::AccountId>> summon_squads;
  // Damage contacts and body separation use the same pre-impact positions.
  rebuild_snapshot();

  for (auto& [entity, value] : profiles_) {
    auto* first_profile = &value;
    if (first_profile->native_projectile_type == 10) continue;
    const bool orbiting_petal = first_profile->kind == EntityKind::petal &&
                                (first_profile->orbit || first_profile->web_flight);
    const auto* petal_source = orbiting_petal ? profile(first_profile->projectile_source) : nullptr;
    if (petal_source && petal_source->kind == EntityKind::npc) {
      continue;
    }
    const bool mob_cog = orbiting_petal && first_profile->petal == Petal::cog && petal_source &&
                         petal_source->mob == Mob::mecha_flower;
    const bool gambler_petal = orbiting_petal && petal_source &&
                              petal_source->mob == Mob::gambler;
    const bool ground_pollen = first_profile->kind == EntityKind::petal && !first_profile->orbit &&
                               first_profile->petal == Petal::pollen &&
                               first_profile->lifetime > elapsed_;
    const bool ground_honey = first_profile->kind == EntityKind::petal && !first_profile->orbit &&
                              first_profile->petal == Petal::honey;
    const bool ground_uranium = first_profile->kind == EntityKind::petal && !first_profile->orbit &&
                                first_profile->petal == Petal::uranium &&
                                first_profile->lifetime > elapsed_;
    const bool ground_wax = first_profile->kind == EntityKind::petal && !first_profile->orbit &&
                            first_profile->petal == Petal::wax && first_profile->health > 0;
    const bool projectile = first_profile->kind == EntityKind::projectile;
    // Flowers, petals and summons queue both sides of native missile contacts.
    // Hostile missiles and passive Pearls need no duplicate attacking pass.
    if (projectile && first_profile->native_projectile_type != 0 &&
        (first_profile->hostile || first_profile->native_projectile_type == 8)) continue;
    const auto* projectile_source =
        projectile ? profile(first_profile->projectile_source) : nullptr;
    const bool summon_projectile =
        projectile && first_profile->owner.valid() &&
        (first_profile->native_projectile_type != 0 ||
         (projectile_source && projectile_source->kind == EntityKind::mob &&
          projectile_source->owner == first_profile->owner));
    const bool petal_projectile =
        projectile && !summon_projectile && first_profile->owner_life.valid() &&
        (first_profile->petal == Petal::missile || first_profile->petal == Petal::magic_missile ||
         first_profile->petal == Petal::mecha_missile ||
         first_profile->petal == Petal::blueberries);
    const bool player = first_profile->kind == EntityKind::player;
    const bool summon = first_profile->kind == EntityKind::mob && is_friendly_body(*first_profile);
    const bool gambler_body = first_profile->kind == EntityKind::mob &&
                              first_profile->mob == Mob::gambler;
    if (!orbiting_petal && !ground_pollen && !ground_honey && !ground_uranium && !ground_wax &&
        !projectile &&
        !player && !summon && !gambler_body) {
      continue;
    }
    const auto* first = store_.find(entity);
    if (!first || !first->alive) {
      continue;
    }
    if (first_profile->petal == Petal::glass) {
      std::erase_if(first_profile->contact_cooldowns,
                    [&](const auto& pair) { return pair.second <= elapsed_; });
    }
    if (projectile && (first_profile->projectile_attached ||
                       (!first_profile->owner.valid() && !first_profile->hostile))) {
      continue;
    }
    if (projectile && first_profile->lifetime <= 0) {
      continue;
    }

    if ((player &&
         (first_profile->status.burrow_until > elapsed_ || map_->shortcut(first->position))) ||
        mob_underground(entity)) {
      continue;
    }
    sources.push_back({first, first_profile, orbiting_petal, mob_cog, gambler_petal, ground_pollen,
                       ground_honey, ground_uranium, ground_wax, projectile, summon_projectile,
                       petal_projectile, player, summon, gambler_body});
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
      if (source.summon || source.summon_projectile ||
          swept_overlap(previous, first->position, target->previous_position,
                        second->position, first_profile->radius + target->radius)) {
        pool.push_back(slot);
      }
    });
    auto candidates = std::span(pool).subspan(start);
    std::sort(candidates.begin(), candidates.end());
    if (source.projectile) {
      std::stable_sort(candidates.begin(), candidates.end(), [&](auto left, auto right) {
        const auto* left_body = store_.find_slot(left);
        const auto* right_body = store_.find_slot(right);
        return segment_fraction(previous, first->position, left_body->position) <
               segment_fraction(previous, first->position, right_body->position);
      });
    }
  };

  const auto attack_damage = [&](const EntityProfile& value, bool orbiting) {
    double damage = value.damage;
    if (orbiting) {
      damage *= petal_behavior(value.petal).param("damageMultiplier", 1);
    }
    if (value.petal == Petal::triangle) {
      if (const auto* rules = definition_for_rarity(Petal::triangle, value.rarity)) {
        const auto boost_rarity = static_cast<std::uint32_t>(rarity_attribute(
            rules, "triangle_boost_rarity_index", client_rarity(value.rarity)));
        int count = 0;
        for (const auto& slot : petal_slots_) {
          if (slot.owner_life == value.owner_life && petal_enabled(slot) &&
              slot.kind == Petal::triangle && slot.copy_index == 0 &&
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
    const auto& [first, first_profile, orbiting_petal, mob_cog, gambler_petal, ground_pollen,
                 ground_honey, ground_uranium, ground_wax, projectile, summon_projectile,
                 petal_projectile, player, summon, gambler_body] = sources[i];
    const auto entity = first->id;
    if (projectile && consumed_projectiles.contains(entity)) return;
    const bool hostile_projectile = projectile && first_profile->hostile;
    const bool durable_projectile =
        petal_projectile || (projectile && first_profile->native_projectile_type != 0);
    for (const auto candidate : candidates) {
      const auto* second = store_.find_slot(candidate);
      const auto target = second->id;
      const auto* second_profile = profile(target);
      if (!second_profile ||
          second_profile->native_projectile_type == 10 ||
          (second_profile->mob == Mob::tomb && second_profile->health <= 0)) {
        continue;
      }
      if (second_profile->kind == EntityKind::drop) {
        continue;
      }
      if (second_profile->kind == EntityKind::player &&
          (second_profile->status.burrow_until > elapsed_ || map_->shortcut(second->position))) {
        continue;
      }
      if ((first_profile->native_projectile_type == 13 &&
           second_profile->kind == EntityKind::player) ||
          (second_profile->native_projectile_type == 13 && player)) {
        continue;
      }
      if (mob_underground(target)) {
        continue;
      }
      if (second_profile->mob == Mob::leech) {
        const auto* brain = mob_brains_.find(target);
        // Ocean-3: the attaching head exchanges body damage once, then drains
        // its victim once per second without repeated body-contact damage.
        if (brain && brain->attached == entity && brain->attachment_tick != tick_) continue;
      }

      bool valid_target{};
      const bool target_cog = second_profile->kind == EntityKind::petal &&
                              second_profile->petal == Petal::cog && second_profile->hostile &&
                              second_profile->orbit && second_profile->projectile_source.valid();
      const auto* target_petal_source = second_profile->orbit
                                           ? profile(second_profile->projectile_source) : nullptr;
      const bool target_gambler_petal = target_petal_source &&
                                         target_petal_source->mob == Mob::gambler &&
                                         second_profile->hostile;
      const bool enemy_player = pvp_target(first_profile->owner, *second_profile);
      if (gambler_body) {
        valid_target = is_hostile_mob_body(*second_profile) &&
                       second_profile->map_object == MapObjectKind::none &&
                       behavior(second_profile->mob).aggro != MobAggro::npc &&
                       behavior(second_profile->mob).aggro != MobAggro::object &&
                       (second_profile->mob != Mob::gambler || entity < target);
      } else if (gambler_petal) {
        // Flowers, their petals and summons own the reciprocal exchange.
        // The Gambler's pass covers wild bodies and other hostile petals.
        valid_target = (is_hostile_mob_body(*second_profile) &&
                        second_profile->map_object == MapObjectKind::none &&
                        target != first_profile->projectile_source &&
                        behavior(second_profile->mob).aggro != MobAggro::npc &&
                        behavior(second_profile->mob).aggro != MobAggro::object) ||
                       ((target_cog || target_gambler_petal) &&
                        second_profile->projectile_source != first_profile->projectile_source &&
                        (!target_gambler_petal || entity < target));
      } else if (mob_cog && first_profile->hostile) {
        // Friendly bodies run the reciprocal contact below. Wild mobs have no
        // attacker pass, so the hostile Cog owns only their contact exchange.
        valid_target = second_profile->kind == EntityKind::mob && !second_profile->owner.valid() &&
                       target != first_profile->projectile_source &&
                       second_profile->map_object == MapObjectKind::none &&
                       !is_mecha_mob(second_profile->mob) &&
                       behavior(second_profile->mob).aggro != MobAggro::npc &&
                       behavior(second_profile->mob).aggro != MobAggro::object;
      } else if (ground_pollen || ground_honey || ground_uranium || ground_wax) {
        valid_target =
            first_profile->hostile
                ? is_friendly_target_body(*second_profile)
                : is_hostile_mob_body(*second_profile) ||
                      (second_profile->kind == EntityKind::projectile && second_profile->hostile) ||
                      enemy_player;
      } else if (hostile_projectile) {
        valid_target = is_friendly_target_body(*second_profile) &&
                       !(second_profile->kind == EntityKind::petal && !second_profile->orbit &&
                         !second_profile->web_flight && second_profile->petal != Petal::wax) &&
                       second_profile->kind != EntityKind::projectile;
        if (second_profile->kind == EntityKind::player) {
          valid_target = true;
        }
      } else if (summon || first_profile->owner.valid() || player || orbiting_petal) {
        // Mounted seeds/missiles have their own HP, just like released shots.
        // Keeping them out of the attacking-projectile pass must not exclude
        // them from ordinary flower, petal and interceptor damage.
        valid_target = is_hostile_mob_body(*second_profile) || target_cog || target_gambler_petal ||
                       (second_profile->kind == EntityKind::projectile && second_profile->hostile &&
                        second_profile->health > 0 && !second_profile->native_web) || enemy_player;
        if ((summon || summon_projectile) &&
            (second_profile->kind == EntityKind::mob ||
             second_profile->kind == EntityKind::player)) {
          valid_target = summon_target(*first_profile, *second_profile, summon_squads);
          // Each contact already queues both sides of the damage exchange.
          if (summon && !enemy_player && second_profile->owner.valid() && target < entity) {
            continue;
          }
        }
      }
      if (!valid_target) {
        continue;
      }
      if (enemy_player) {
        // One source owns the reciprocal exchange. Shots precede petals, then
        // flowers/summons; attached and passive missiles have no attacking pass.
        const auto priority = [](const EntityProfile& value) {
          if (value.kind == EntityKind::projectile) {
            return value.projectile_attached || value.native_projectile_type == 8 ? 3 : 0;
          }
          if (value.kind == EntityKind::petal) return 1;
          return 2;
        };
        const int first_priority = priority(*first_profile);
        const int second_priority = priority(*second_profile);
        if (first_priority > second_priority ||
            (first_priority == second_priority && target < entity)) {
          continue;
        }
      }
      if (orbiting_petal && first_profile->petal == Petal::lightning &&
          second_profile->kind != EntityKind::mob && second_profile->kind != EntityKind::player) {
        continue;
      }
      if (first_profile->petal == Petal::glass &&
          first_profile->contact_cooldowns.contains(target)) {
        continue;
      }
      if (first_profile->ignore.valid() && first_profile->ignore == target) {
        continue;
      }
      if ((summon || summon_projectile) &&
          !swept_overlap(first_profile->previous_position, first->position,
                         second_profile->previous_position, second->position,
                         first_profile->radius + second_profile->radius)) {
        continue;
      }

      const auto cause = projectile ? DamageCause::projectile_contact
                         : orbiting_petal || ground_pollen || ground_honey || ground_uranium ||
                               ground_wax
                             ? DamageCause::petal_contact
                             : DamageCause::body_contact;
      const auto source_life =
          first_profile->owner_life.valid() ? first_profile->owner_life : first->life;
      record(event::Collision{cause, {first->id, first_profile->owner, source_life}},
             second->id, second->life, second->position);
      if (ground_wax && second_profile->kind == EntityKind::projectile &&
          second_profile->hostile && !second_profile->projectile_attached) {
        if (!consumed_projectiles.insert(target).second) continue;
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
      const bool multihit = (orbiting_petal || petal_projectile) &&
                            first_profile->petal != Petal::glass &&
                            (second_profile->kind == EntityKind::mob ||
                             (enemy_player && second_profile->kind != EntityKind::projectile) ||
                             second_profile->native_projectile_type == 8);
      const bool target_projectile = second_profile->kind == EntityKind::projectile &&
                                     second_profile->native_projectile_type != 0;
      const bool durability_exchange =
          multihit || durable_projectile ||
          ((player || summon || orbiting_petal) && target_projectile);
      hit.amount = durability_exchange ? -damage : -contact_damage(*first_profile, damage);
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
      if ((!multihit || gambler_petal) && first_profile->petal == Petal::dice &&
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
