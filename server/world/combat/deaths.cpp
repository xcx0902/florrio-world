#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/combat/damage.hpp"
#include "world/interactions.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ranges>

namespace florr::world {

void WorldInstance::apply_petal_on_death(core::LifeId life) {
  for (const auto i : petal_indices(life)) {
    const auto& slot = petal_slots_[i];
    if (slot.kind == Petal::none || !petal_enabled(slot) ||
        petals_disabled(life, slot.kind)) {
      continue;
    }
    const auto& behavior_value = petal_behavior(slot.kind);
    if (!behavior_value.defined) {
      continue;
    }
    if (behavior_value.ability != PetalAbility::revive &&
        behavior_value.ability != PetalAbility::undead) {
      continue;
    }
    if (behavior_value.activation != PetalActivation::on_death &&
        behavior_value.activation != PetalActivation::passive) {
      continue;
    }
    record(event::PetalOnDeath{slot.kind}, slot.entity, life, {});
    break;
  }
}

void WorldInstance::settle_deaths(const TickTasks& tasks) {
  // Damage from death effects is queued for the next health pass. Snapshot
  // only depleted IDs in slot order and recheck them after earlier removals.
  using Entities = std::vector<core::EntityId>;
  const auto depleted = tasks.collect<Entities>(profiles_.slot_count(), 2048,
                                                [&](std::size_t slot, Entities& ids) {
    const auto* entry = profiles_.find_slot(slot);
    if (entry && entry->second.health <= 0) ids.push_back(entry->first);
  });
  if (std::ranges::all_of(depleted, [](const auto& ids) { return ids.empty(); })) return;
  std::map<core::EntityId, core::EntityId> depleted_petal_source;
  std::vector<std::uint32_t> dying_mobs;
  for (const auto& block : depleted) {
    for (const auto id : block) {
      const auto& value = profiles_.at(id);
      if (value.kind == EntityKind::mob) {
        if (dying_mobs.empty()) dying_mobs.resize(profiles_.slot_count());
        dying_mobs[id.slot] = id.generation;
      }
      if (value.kind == EntityKind::petal && !value.owner.valid() &&
          value.projectile_source.valid()) {
        depleted_petal_source.emplace(id, value.projectile_source);
      }
    }
  }
  const auto dying = [&](core::EntityId id) {
    return id.generation && id.slot < dying_mobs.size() && dying_mobs[id.slot] == id.generation;
  };
  EntityQuery targets(*this);
  std::vector<std::size_t> nearby;
  bool relationships_ready{};
  std::map<core::EntityId, std::vector<core::EntityId>> shared_segments;
  std::map<core::EntityId, std::vector<core::EntityId>> followers;
  std::map<core::EntityId, std::vector<core::EntityId>> summon_pursuers;
  for (const auto id : depleted | std::views::join) {
    auto* body = store_.find(id);
    const auto* value = profile(id);
    if (!body || !body->alive || !value || value->health > 0) {
      continue;
    }
    const auto kind = value->kind;
    const auto life = body->life;
    const auto position = body->position;

    if (kind == EntityKind::player) {
      if (value->status.undead(elapsed_)) {
        continue;  // Bandage keeps a 0-health flower alive until it expires.
      }
      apply_petal_on_death(life);
      apply_death(life);
      continue;
    }
    if (kind == EntityKind::petal) {
      break_petal(id, PetalBreakCause::contact_damage);
      continue;
    }
    if (kind != EntityKind::mob) {
      erase_entity(id);
      continue;
    }
    if (value->map_object != MapObjectKind::none) {
      record(event::MapObjectDestroyed{value->map_object}, id, life, position);
      erase_entity(id);
      continue;  // Map-only targets never grant mob XP or catalogue drops.
    }
    if (value->health_owner.valid()) {
      erase_entity(id);
      continue;  // Leech body segments never award independent loot or XP.
    }
    auto* found = mob_brains_.find(id);
    if (found && found->tomb_open) {
      continue;
    }
    if (found && found->undead_until > elapsed_) {
      continue;
    }
    if (found && found->behavior) {
      const auto& mob_behavior = *found->behavior;
      if (value->mob == Mob::ant_hole) {
        mob_summon(id, const_cast<EntityProfile&>(*value), *found);
      } else if (value->mob == Mob::dandelion) {
        release_dandelion_missiles(id, const_cast<EntityProfile&>(*value), *found, true);
      }
      if (value->mob == Mob::bubble) {
        // The wiki establishes radial force, but not its radius or magnitude.
        // Keep those local values explicit; this burst does not queue invented damage.
        const double reach = mob_behavior.mechanic("deathKnockbackRadius", value->radius + 150);
        const double impulse = mob_behavior.mechanic("deathKnockbackSpeed", 600);
        targets.query(core::aabb_around(position, reach), nearby);
        for (const auto slot : nearby) {
          const auto* target_body = store_.find_slot(slot);
          if (!target_body || !target_body->alive || target_body->id == id) continue;
          auto& target = profiles_.at(target_body->id);
          if (target.health <= 0 ||
              (target.kind != EntityKind::player && target.kind != EntityKind::mob) ||
              target.mob == Mob::sponge || target.map_object != MapObjectKind::none ||
              (target.kind == EntityKind::mob &&
               behavior(target.mob).mechanic("immovable", 0) != 0)) {
            continue;
          }
          const auto offset = target_body->position - position;
          if (offset.length() > reach + target.radius) {
            continue;
          }
          target.knockback += core::normalized_or(offset, {1, 0}, 1e-9) * impulse;
        }
        record(event::MobKnockbackBurst{reach}, id, life, position);
      }
      if (const auto* explode = mob_behavior.ability(MobAbilityKind::explode_on_death)) {
        const double radius = explode->radius > 0 ? explode->radius : 120;
        targets.query(core::aabb_around(position, radius), nearby);
        for (const auto slot : nearby) {
          const auto* other = store_.find_slot(slot);
          if (!other || !other->alive || other->id == id) {
            continue;
          }
          auto* other_profile = profile(other->id);
          if (!other_profile || other_profile->kind != EntityKind::player) {
            continue;
          }
          const double distance = (other->position - position).length();
          if (distance > radius) {
            continue;
          }
          DamageEvent event;
          event.target = other->id;
          event.attacker = id;
          event.amount = -explode->damage;
          event.cause = DamageCause::explode;
          apply_damage(event);
        }
        record(event::MobExplode{radius}, id, life, position);
      }
      for (const auto& ability : mob_behavior.abilities) {
        if (ability.kind == MobAbilityKind::summon && ability.trigger == MobTrigger::on_death) {
          mob_summon(id, const_cast<EntityProfile&>(*value), *found);
        }
      }
    }

    if (value->mob == Mob::digger && found) {
      if (const auto parent = contributions_.find(found->summoner);
          parent != contributions_.end()) {
        for (const auto& [account, contribution] : parent->second) {
          contributions_[id][account] = std::max(contributions_[id][account], contribution);
        }
      }
    }
    if (found) {
      if (const auto credit = contributions_.find(id); credit != contributions_.end()) {
        for (const auto child : found->summons) {
          if (const auto* dependent = profile(child); dependent && dependent->mob == Mob::digger) {
            for (const auto& [account, contribution] : credit->second) {
              contributions_[child][account] =
                  std::max(contributions_[child][account], contribution);
            }
          }
        }
      }
    }
    const auto damage = last_damage_.find(id);
    const auto detail = damage == last_damage_.end() ? DamageEvent{} : damage->second;
    const auto* killer = detail.owner.valid() ? players_.find_account(detail.owner)
                                              : players_.find_life(detail.attacker_life);
    const auto* killer_body = killer ? store_.find(killer->body) : nullptr;
    const auto* killer_profile = killer ? profile(killer->body) : nullptr;
    const bool living_killer =
        killer && killer->phase == sim::PlayerPhase::alive && killer_body && killer_body->alive &&
        killer_profile && killer_profile->health > 0 &&
        (!detail.attacker_life.valid() || detail.attacker_life == killer->life);
    if (living_killer && value->mob != Mob::beetle_mummy && value->owner != killer->account &&
        !petals_disabled(killer->life)) {
      for (const auto i : petal_indices(killer->life)) {
        const auto& slot = petal_slots_[i];
        if (slot.kind != Petal::totem || !petal_enabled(slot)) {
          continue;
        }
        auto* totem = profile(slot.entity);
        if (!totem || totem->health <= 0) {
          continue;
        }
        const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
        const double duration = rarity_attribute(rules, "duration", 10);
        totem->healing_stack_expiry.push_back(elapsed_ + duration);
        totem->petal_counter = static_cast<double>(totem->healing_stack_expiry.size());
        const auto* totem_body = store_.find(slot.entity);
        record(event::TotemStack{totem->petal_counter, id, killer->account},
               slot.entity, killer->life, totem_body ? totem_body->position : killer_body->position);
      }
    }
    if (!relationships_ready) {
      // Death-created chains have new heads outside this pass's snapshot.
      // Existing dependants only lose links during settlement.
      using Links = std::vector<std::pair<core::EntityId, core::EntityId>>;
      struct Relationships {
        Links shared, following, pursuing;
      };
      const auto links = tasks.collect<Relationships>(profiles_.slot_count(), 1024,
          [&](std::size_t slot, Relationships& found) {
        const auto* entry = profiles_.find_slot(slot);
        if (!entry) return;
        const auto& [other, part] = *entry;
        if (dying(part.health_owner)) found.shared.emplace_back(part.health_owner, other);
        const auto* brain = mob_brains_.find(other);
        if (!brain) return;
        if (dying(brain->leader)) found.following.emplace_back(brain->leader, other);
        if (!dying(brain->target)) return;
        const auto* target = profile(brain->target);
        if (target && target->kind == EntityKind::mob && target->owner.valid()) {
          found.pursuing.emplace_back(brain->target, other);
        }
      });
      for (const auto& block : links) {
        for (const auto& [head, part] : block.shared) shared_segments[head].push_back(part);
        for (const auto& [head, part] : block.following) followers[head].push_back(part);
        for (const auto& [target, mob] : block.pursuing) summon_pursuers[target].push_back(mob);
      }
      relationships_ready = true;
    }
    if (const auto segments = shared_segments.find(id); segments != shared_segments.end()) {
      for (const auto segment : segments->second) {
        erase_entity(segment);
      }
    }
    if (const auto children = followers.find(id); children != followers.end()) {
      for (const auto other : children->second) {
        auto* child = mob_brains_.find(other);
        if (other == id || !child || child->leader != id) {
          continue;
        }
        auto& other_brain = *child;
        other_brain.leader = {};
        const auto* successor = profile(other);
        const auto* successor_behavior = other_brain.behavior;
        const bool retaliates = successor && successor_behavior &&
                                successor_behavior->aggro != MobAggro::passive &&
                                (!successor_behavior->aggro_min_rarity ||
                                 client_rarity(successor->rarity) >=
                                     client_rarity(*successor_behavior->aggro_min_rarity));
        core::EntityId retaliate_target;
        if (living_killer && !aggro_protected(*killer_profile)) {
          retaliate_target = killer->body;
        } else if (!detail.owner.valid() && detail.attacker.valid()) {
          core::EntityId source_id = detail.attacker;
          const auto* source_profile = profile(source_id);
          if (source_profile && source_profile->kind == EntityKind::petal &&
              source_profile->projectile_source.valid()) {
            source_id = source_profile->projectile_source;
            source_profile = profile(source_id);
          } else if (!source_profile) {
            if (const auto prior = depleted_petal_source.find(source_id);
                prior != depleted_petal_source.end()) {
              source_id = prior->second;
              source_profile = profile(source_id);
            }
          }
          const auto* source_body = source_profile ? store_.find(source_id) : nullptr;
          if (source_profile && source_profile->kind == EntityKind::mob &&
              source_profile->mob == Mob::gambler && source_profile->health > 0 &&
              source_body && source_body->alive && !aggro_protected(*source_profile)) {
            retaliate_target = source_id;
          }
        }
        // Garden-SuperHornet: Rare successors keep wandering at25; Epic+
        // successors turn toward the cutter and pursue at300.
        if (retaliate_target.valid() && retaliates) {
          other_brain.target = retaliate_target;
          other_brain.aggro = true;
          other_brain.provoked = true;
          other_brain.memory_until = elapsed_ + aggro_memory_seconds;
          other_brain.sampled_target = {};
          other_brain.movement_velocity = {};
        }
        record(event::MobPromoted{}, other, {}, position);
      }
    }
    record(event::Death{detail.cause, {detail.attacker, detail.owner, detail.attacker_life}},
           id, life, position);
    if (value->owner.valid()) {
      const auto* owner = players_.find_life(value->owner_life);
      const auto* flower = owner ? profile(owner->body) : nullptr;
      const auto* owner_body = owner ? store_.find(owner->body) : nullptr;
      const auto pursuers = summon_pursuers.find(id);
      if (pursuers != summon_pursuers.end() && owner && owner->account == value->owner &&
          owner->phase == sim::PlayerPhase::alive && owner_body && owner_body->alive &&
          flower && flower->health > 0 && !aggro_protected(*flower)) {
        for (const auto pursuer : pursuers->second) {
          auto* brain = mob_brains_.find(pursuer);
          const auto* mob = profile(pursuer);
          if (!brain || brain->target != id || !brain->behavior || !mob || mob->health <= 0 ||
              InteractionRules::uses_summon_ai(*mob, *brain->behavior)) {
            continue;
          }
          brain->target = owner->body;
          brain->aggro = true;
          brain->memory_until = elapsed_ + aggro_memory_seconds;
          brain->attached = {};
          brain->sampled_target = {};
        }
      }
      erase_entity(id);
      continue;
    }
    const auto mob = value->mob;
    const auto rarity = value->rarity;
    const bool high_rarity = rarity >= Rarity::super;
    // Eternal rewards every contributor who meets the damage threshold; the
    // other high rarities still cap individual qualifiers at fifteen.
    const bool unlimited_places = rarity == Rarity::eternal;
    const std::size_t places = high_rarity ? 15 : 4;
    const double minimum_damage = value->max_health * (high_rarity ? 0.01 : 0.05);
    std::vector<std::pair<core::AccountId, double>> ranked;
    const auto& contributions = contributions_[id];
    for (const auto& [account, contribution] : contributions) {
      record(event::RewardContribution{account, contribution}, id, life, position);
      if (contribution > 0 && contribution + 1e-9 >= minimum_damage) {
        ranked.emplace_back(account, contribution);
      }
    }
    if (high_rarity && !value->segment) {
      // Burrows and mounds are defeated through their inhabitants.
      const auto& totals = mob == Mob::fire_ant_burrow || mob == Mob::termite_mound
                               ? contributions : super_damage_[id];
      core::AccountId top_contributor;
      double highest{};
      for (const auto& [account, amount] : totals) {
        if (amount > highest) {
          highest = amount;
          top_contributor = account;
        }
      }
      queue_chat(MobDefeatAnnouncement{{mob, rarity}, top_contributor});
      for (const auto& [account, amount] : totals) {
        if (amount <= 0) continue;
        queue_chat(MobDamageAnnouncement{{mob, rarity}, account, amount});
      }
    }
    // Loot, gallery and XP share the same contribution ranking and squad
    // expansion, including dead or disconnected contributors.
    const auto rank_winners = [places, unlimited_places](auto& scores) {
      const auto winners = unlimited_places ? scores.size() : std::min(places, scores.size());
      std::partial_sort(scores.begin(), scores.begin() + static_cast<std::ptrdiff_t>(winners),
                        scores.end(), [](const auto& left, const auto& right) {
                          return left.second != right.second ? left.second > right.second
                                                             : left.first < right.first;
                        });
      scores.resize(winners);
    };
    rank_winners(ranked);
    std::set<core::AccountId> recipients;
    for (const auto& [account, amount] : ranked) {
      recipients.insert(account);
      if (map_->map_id() == "hel" || catalog_->rift_mode() ||
          (!loot_squad_reader_ && !squad_handler_)) continue;
      const auto members = loot_squad_reader_ ? loot_squad_reader_(account) : squad_for(account);
      for (const auto member : members) {
        if (players_.find_account(member)) recipients.insert(member);
      }
    }
    // Centipede bodies have no exported stat/drop rows, but each segment earns
    // the same rewards as its head, including a body promoted after a cut.
    const auto reward_mob = [mob] {
      switch (mob) {
        case Mob::centipede_body:
          return Mob::centipede;
        case Mob::centipede_evil_body:
          return Mob::centipede_evil;
        case Mob::centipede_desert_body:
          return Mob::centipede_desert;
        case Mob::centipede_hel_body:
          return Mob::centipede_hel;
        default:
          return mob;
      }
    }();
    const auto& definition = mob_definition(reward_mob);
    const bool illuminated = pyramid_illuminated(position, value->radius);
    const auto experience = mob_experience(definition, rarity);
    if (illuminated && (map_->map_id() == "hel" || catalog_->rift_mode())) {
      // Apply once at defeat, independently of durable XP retries. Only this
      // life's living flower retains score; account XP still rewards dead contributors.
      for (const auto account : recipients) {
        const auto* recipient = players_.find_account(account);
        auto* flower = recipient ? profile(recipient->body) : nullptr;
        if (!recipient || recipient->phase != sim::PlayerPhase::alive || !flower) continue;
        flower->hel_score += std::min<std::uint64_t>(
            experience, std::numeric_limits<std::uint64_t>::max() - flower->hel_score);
      }
    }
    if (illuminated && (mob_defeat_handler_ || defeat_batch_)) {
      for (const auto account : recipients) {
        pending_mob_defeats_.push_back({
            account,
            mob,
            rarity,
            drop_epoch_ + ":" + std::to_string(id_.value()) + ":defeat:" + std::to_string(id.slot) +
                ":" + std::to_string(id.generation) + ":account:" + std::to_string(account.value()),
            experience,
        });
      }
    }
    if (mob == Mob::tomb && found) {
      // The empty shell lingers after the defeat.
      if (high_rarity) remove_rare_mob(id, *value);
      found->tomb_open = true;
      found->target = {};
      found->aggro = found->provoked = false;
      found->movement_velocity = {};
      auto& shell = profiles_.at(id);
      shell.lifetime = elapsed_ + found->behavior->mechanic("shellLingerSeconds", 4);
      shell.knockback = {};
      shell.damage = 0;
      shell.status.poison_effects.clear();
      shell.status.poison_dps = 0;
      record(event::MobTombOpen{shell.lifetime - elapsed_}, id, life, position);
    } else {
      erase_entity(id);
    }
    // Wild mob damage never creates a public reward. A player must qualify
    // through the ordinary contribution ranking before any loot is rolled.
    if (!illuminated || recipients.empty()) {
      continue;
    }
    bool capacity_reached{};
    const std::uint64_t tier_multiplier =
        rarity == Rarity::eternal || rarity == Rarity::unique ? 10 : 1;
    const auto base_rolls = tier_multiplier * base_drop_multiplier();
    for (const auto account : recipients) {
      // Rift has one public loot roll, using its leading contributor's petal effects.
      if (catalog_->rift_mode() && account != ranked.front().first) continue;
      const auto* recipient = players_.find_account(account);
      const auto recipient_life = recipient ? recipient->life : core::LifeId{};
      const auto first_drop = drops_.size();
      std::uint32_t multiplier = 1;
      if (account.valid()) {
        if (client_rarity(rarity) <= client_rarity(Rarity::ultra) && drop_multiplier_handler_) {
          multiplier = drop_multiplier(account);
        }
        // Legendary Clover rolls once per rewarded mob and adds one attempt
        // per base copy, alongside the daily Bonus.
        const auto extra_chance = player_stats(recipient_life).extra_drop_chance;
        if (extra_chance > 0 &&
            rng_.unit(core::RngStream::effects) < std::clamp(extra_chance, 0.0, 1.0)) {
          ++multiplier;
        }
      }
      const auto rolls = base_rolls * multiplier;
      std::optional<Rarity> magic_cap;
      for (const auto i : petal_indices(recipient_life)) {
        const auto& slot = petal_slots_[i];
        if (slot.kind == Petal::orb && petal_enabled(slot) &&
            (!magic_cap || slot.rarity > *magic_cap)) {
          magic_cap = slot.rarity;
        }
      }
      if (!definition.drops.empty() &&
          (drops_.size() >= maximum_drops || store_.size() >= maximum_entities)) {
        record(event::DropCapacity{}, id, life, position);
        break;
      }
      std::map<std::pair<Petal, Rarity>, std::uint64_t> quantities;
      std::vector<std::pair<Petal, Rarity>> reward_order;
      for (const auto& loot : definition.drops) {
        // Base multiplier and personal Bonus both add independent rolls,
        // including misses, rarity selection and Orb conversions.
        for (std::uint64_t roll = 0; roll < rolls; ++roll) {
          const auto reward = loot.reward(rarity, rng_.unit(core::RngStream::effects), magic_cap);
          if (!reward) {
            continue;
          }
          const auto [quantity, inserted] = quantities.try_emplace(*reward, 0);
          if (inserted) {
            reward_order.push_back(*reward);
          }
          ++quantity->second;
        }
      }
      // Preserve first-success order while spawning already combined stacks.
      for (const auto& reward : reward_order) {
        auto remaining = quantities.at(reward);
        while (remaining > 0) {
          if (drops_.size() >= maximum_drops || store_.size() >= maximum_entities) {
            record(event::DropCapacity{}, id, life, position);
            capacity_reached = true;
            break;
          }
          const auto count = std::min(
              remaining, static_cast<std::uint64_t>(std::numeric_limits<std::uint32_t>::max()));
          const auto owner = catalog_->rift_mode() ? core::AccountId{} : account;
          const auto drop = spawn_drop(reward.first, reward.second, position, owner, count);
          record(event::DropCreated{count, id, owner}, drop, {}, position);
          remaining -= count;
        }
        if (capacity_reached) {
          break;
        }
      }
      spread_drops(first_drop, position);
      if (capacity_reached) {
        break;
      }
    }
  }
}

}  // namespace florr::world
