#include "world/interactions.hpp"

#include "world/world_instance.hpp"

#include <algorithm>

namespace florr::world {

InteractionRules::InteractionRules(const WorldInstance& world)
    : world_(world), pvp_(world.map().map_id() == "hel" || world.catalog()->rift_mode()),
      team_healing_(!pvp_ && world.map().map_id() != "rift") {}

InteractionRules::Relation InteractionRules::relation(core::AccountId first,
                                                      core::AccountId second) const {
  if (!first.valid() || !second.valid()) {
    return Relation::unowned;
  }
  if (first == second) {
    return Relation::same_owner;
  }
  return pvp_ ? Relation::enemy : Relation::ally;
}

bool InteractionRules::squadmates(core::AccountId first, core::AccountId second) {
  if (!world_.squad_handler_) {
    return false;
  }
  auto [entry, inserted] = squads_.try_emplace(first);
  if (inserted) {
    entry->second = world_.squad_for(first);
  }
  return std::ranges::find(entry->second, second) != entry->second.end();
}

bool InteractionRules::corrupted(core::LifeId life) const {
  // Includes equipped Corruption even when ordinary petal abilities are disabled.
  return (world_.flower_appearance(life) & 512u) != 0;
}

bool InteractionRules::status_corrupted(core::LifeId life) const {
  if (!life.valid()) return false;
  const auto* player = world_.players_.find_life(life);
  const auto* flower = player ? world_.profile(player->body) : nullptr;
  return flower && flower->status.corrupted_until > world_.elapsed_;
}

bool InteractionRules::status_corrupted_account(core::AccountId account) const {
  if (!account.valid()) return false;
  const auto* player = world_.players_.find_account(account);
  const auto* flower = player && player->phase == sim::PlayerPhase::alive
                           ? world_.profile(player->body)
                           : nullptr;
  return flower && flower->status.corrupted_until > world_.elapsed_;
}

bool InteractionRules::shares_damage(const EntityProfile& a, const EntityProfile& b) {
  switch (relation(a.owner, b.owner)) {
    case Relation::unowned:
      return !a.owner.valid() && !b.owner.valid();
    case Relation::same_owner:
      return true;
    case Relation::enemy:
      return false;
    case Relation::ally:
      if (status_corrupted_account(a.owner) && status_corrupted_account(b.owner)) {
        return false;
      }
      return (team_healing_ && !corrupted(a.owner_life) && !corrupted(b.owner_life)) ||
             squadmates(a.owner, b.owner);
  }
  return false;
}

bool InteractionRules::player_side_target(const EntityProfile& target) {
  switch (target.kind) {
    case EntityKind::player:
      return true;
    case EntityKind::mob:
    case EntityKind::projectile:
      return is_friendly_body(target);
    case EntityKind::petal:
      return !target.hostile && target.health > 0 &&
             (target.orbit || target.web_flight || target.petal == Petal::wax);
    case EntityKind::drop:
    case EntityKind::npc:
      return false;
  }
  return false;
}

bool InteractionRules::pvp_candidate(const EntityProfile& target) const {
  // Teleport markers, Broccoli pellets and ground webs are not PvP targets.
  return (pvp_ || status_corrupted_account(target.owner)) && target.owner.valid() &&
         target.native_projectile_type != 10 &&
         target.native_projectile_type != 13 && !target.native_web && player_side_target(target);
}

bool InteractionRules::pvp_target(core::AccountId owner, const EntityProfile& target) const {
  if (!pvp_candidate(target) || !owner.valid() || owner == target.owner) {
    return false;
  }
  if (pvp_) {
    return relation(owner, target.owner) == Relation::enemy;
  }
  // Status-corrupted flowers (e.g. Gambler aura, never Corruption petal alone) can PvP each other.
  return status_corrupted_account(owner) && status_corrupted_account(target.owner);
}

bool InteractionRules::can_target(AttackSource source, const EntityProfile& target,
                                  Attack attack) const {
  const bool wild = source.side == AttackSource::Side::wild;
  switch (attack) {
    // These two mob abilities use PvE sides even in Hel. The aura reaches
    // owned bodies that do not have an ordinary attackable hitbox.
    case Attack::mob_laser:
      return target.kind != EntityKind::petal &&
             (wild ? (player_side_target(target) || target.mob == Mob::gambler)
                   : is_hostile_mob_body(target));
    case Attack::mob_aura:
      return wild ? (is_friendly_body(target) || target.mob == Mob::gambler)
                  : is_hostile_mob_body(target);
    case Attack::attraction:
      if (target.health <= 0 || target.mob == Mob::assembler || target.mob == Mob::termite_mound ||
          target.mob == Mob::fire_ant_burrow) {
        return false;
      }
      [[fallthrough]];
    case Attack::ground:
      if (target.kind != EntityKind::player && target.kind != EntityKind::mob) {
        return false;
      }
      break;
    case Attack::chain:
      if (target.native_projectile_type && (wild ? target.owner.valid() : target.hostile)) {
        return true;
      }
      [[fallthrough]];
    case Attack::area:
      if (!wild && target.kind == EntityKind::projectile && target.hostile) {
        return true;
      }
      break;
    case Attack::direct:
      break;
  }
  if (wild) {
    return player_side_target(target) || target.mob == Mob::gambler;
  }
  return is_hostile_mob_body(target) ||
         (source.side == AttackSource::Side::any_player ? pvp_candidate(target)
                                                        : pvp_target(source.owner, target));
}

bool InteractionRules::radiation_target(std::optional<core::LifeId> life,
                                        const EntityProfile& target) {
  // Radiation includes its own flower and unowned mobs, independent of PvP.
  return (target.kind == EntityKind::player && (!life || target.owner_life == *life)) ||
         (target.kind == EntityKind::mob && !target.owner.valid());
}

bool InteractionRules::uses_summon_ai(const EntityProfile& mob, const MobBehavior& behavior) {
  return mob.owner.valid() || behavior.aggro == MobAggro::ally;
}

bool InteractionRules::summon_target(const EntityProfile& source, const EntityProfile& target) {
  if (target.kind == EntityKind::player) {
    return pvp_target(source.owner, target);
  }
  if (target.kind != EntityKind::mob || target.mob == Mob::termite_mound ||
      target.mob == Mob::assembler) {
    return false;
  }
  if (target.owner.valid()) {
    switch (relation(source.owner, target.owner)) {
      case Relation::unowned:
      case Relation::same_owner:
        return false;
      case Relation::enemy:
        return true;
      case Relation::ally:
        if (status_corrupted_account(source.owner) && status_corrupted_account(target.owner)) {
          return true;
        }
        return !squadmates(source.owner, target.owner);
    }
  }
  if (target.mob == Mob::none) {
    return true;
  }
  const auto aggro = world_.behavior(target.mob).aggro;
  return aggro != MobAggro::ally && aggro != MobAggro::npc;
}

bool InteractionRules::combat_mob(const EntityProfile& target) const {
  if (target.kind != EntityKind::mob || target.map_object != MapObjectKind::none) {
    return false;
  }
  const auto aggro = world_.behavior(target.mob).aggro;
  return aggro != MobAggro::npc && aggro != MobAggro::object;
}

bool InteractionRules::wild_target(Mob attacker, const EntityProfile& target) const {
  if (target.kind == EntityKind::player) {
    return true;
  }
  if (target.kind != EntityKind::mob) {
    return false;
  }
  if (attacker == Mob::mecha_flower && is_mecha_mob(target.mob)) {
    return false;
  }
  return is_friendly_body(target) || target.mob == Mob::gambler ||
         ((attacker == Mob::gambler || attacker == Mob::mecha_flower) && combat_mob(target));
}

}  // namespace florr::world
