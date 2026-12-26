#include "world/interactions.hpp"

#include "world/world_instance.hpp"

namespace florr::world {
namespace {

bool orbiting(const EntityProfile& value) {
  return value.kind == EntityKind::petal && (value.orbit || value.web_flight);
}

bool ground_contact(const EntityProfile& value, double now) {
  if (value.kind != EntityKind::petal || value.orbit) {
    return false;
  }
  switch (value.petal) {
    case Petal::pollen:
    case Petal::uranium:
    case Petal::monstera:
      return value.lifetime > now;
    case Petal::honey:
      return true;
    case Petal::wax:
    case Petal::ankh:
      return value.health > 0;
    default:
      return false;
  }
}

// Shots precede petals, then flowers/summons. Attached shots and passive
// Pearls have no attacking pass, so the other participant owns the exchange.
int priority(const EntityProfile& value) {
  if (value.kind == EntityKind::projectile) {
    return value.projectile_attached || value.native_projectile_type == 8 ? 3 : 0;
  }
  return value.kind == EntityKind::petal ? 1 : 2;
}

bool linked(const InteractionRules::Collider& part, const InteractionRules::Collider& other) {
  const auto& value = *part.profile;
  const auto* brain = part.brain;
  if (value.projectile_source == other.id || value.ignore == other.id) {
    return true;
  }
  if (!brain) {
    return false;
  }
  if (value.mob == Mob::leech && brain->attached == other.id) {
    return true;
  }
  if (value.segment && other.profile->kind == EntityKind::mob && brain->segment_index &&
      brain->leader == other.id) {
    return true;
  }
  // Eggs and Flies cross their own living parent, but not their siblings.
  return brain->summoner == other.id &&
         (value.mob == Mob::ant_egg ||
          (value.mob == Mob::fly && other.profile->mob == Mob::garbage));
}

}  // namespace

bool InteractionRules::in_contact_index(const EntityProfile& value, bool bodies_only) {
  // Wax can receive hits. Other ground effects only initiate them.
  if (value.kind == EntityKind::player || value.kind == EntityKind::mob ||
      value.health_owner.valid() ||
      (value.kind == EntityKind::petal && value.petal == Petal::wax)) {
    return true;
  }
  return !bodies_only && value.kind != EntityKind::drop &&
         (value.kind != EntityKind::petal || orbiting(value));
}

bool InteractionRules::contact_layer(const sim::Body& body, const EntityProfile& value) const {
  return body.alive && value.native_projectile_type != 10 &&
         (value.kind != EntityKind::player || value.status.burrow_until <= world_.elapsed_) &&
         !world_.mob_underground(body.id);
}

InteractionRules::Source InteractionRules::contact_source(const sim::Body& body,
                                                          const EntityProfile& value) const {
  Source role = Source::none;
  switch (value.kind) {
    case EntityKind::player:
      role = Source::flower;
      break;
    case EntityKind::mob:
      if (value.mob == Mob::gambler) {
        role = Source::gambler;
      } else if (is_friendly_body(value)) {
        role = Source::summon;
      }
      break;
    case EntityKind::petal: {
      if (!orbiting(value)) {
        if (ground_contact(value, world_.elapsed_)) {
          role = Source::ground;
        }
        break;
      }
      const auto* parent = world_.profile(value.projectile_source);
      if (parent && parent->kind == EntityKind::npc) {
        break;
      }
      if (parent && parent->mob == Mob::gambler) {
        role = Source::gambler_petal;
      } else if (parent && parent->mob == Mob::mecha_flower && value.petal == Petal::cog &&
                 value.hostile) {
        role = Source::hostile_cog;
      } else {
        role = Source::petal;
      }
      break;
    }
    case EntityKind::projectile: {
      if (value.projectile_attached || value.lifetime <= 0 || value.native_projectile_type == 8) {
        break;
      }
      // Native hostile missiles take part as targets, not as a second source.
      if (value.hostile) {
        if (!value.native_projectile_type) {
          role = Source::hostile_projectile;
        }
        break;
      }
      if (!value.owner.valid()) {
        break;
      }
      const auto* parent = world_.profile(value.projectile_source);
      if (value.native_projectile_type ||
          (parent && parent->kind == EntityKind::mob && parent->owner == value.owner)) {
        role = Source::summon_projectile;
      } else if (value.owner_life.valid() &&
                 (value.petal == Petal::missile || value.petal == Petal::magic_missile ||
                  value.petal == Petal::mecha_missile || value.petal == Petal::carrot ||
                  value.petal == Petal::blueberries)) {
        role = Source::petal_projectile;
      } else {
        role = Source::projectile;
      }
      break;
    }
    case EntityKind::drop:
    case EntityKind::npc:
      break;
  }
  return role != Source::none && contact_layer(body, value) ? role : Source::none;
}

std::optional<InteractionRules::Contact>
InteractionRules::damage_contact(Source role, const sim::Body& body, const EntityProfile& source,
                                 const sim::Body& other, const EntityProfile& target) {
  if (body.id == other.id || target.kind == EntityKind::drop ||
      (target.mob == Mob::tomb && target.health <= 0) ||
      (source.native_projectile_type == 13 && target.kind == EntityKind::player) ||
      (target.native_projectile_type == 13 && source.kind == EntityKind::player) ||
      !contact_layer(other, target)) {
    return {};
  }
  if (target.mob == Mob::leech) {
    // An attached head exchanges contact damage once, then drains separately.
    const auto* brain = world_.mob_brains_.find(other.id);
    if (brain && brain->attached == body.id && brain->attachment_tick != world_.tick_) {
      return {};
    }
  }

  const bool cog = target.kind == EntityKind::petal && target.petal == Petal::cog &&
                   target.hostile && target.orbit && target.projectile_source.valid();
  const auto* parent =
      target.orbit && target.hostile ? world_.profile(target.projectile_source) : nullptr;
  const bool gambler_petal = parent && parent->mob == Mob::gambler;
  const bool hostile_projectile =
      target.kind == EntityKind::projectile && target.hostile && target.health > 0 &&
      !target.native_web;
  const bool pvp = pvp_target(source.owner, target);
  switch (role) {
    case Source::none:
      return {};
    case Source::gambler:
      if (!hostile_projectile &&
          (!is_hostile_mob_body(target) || !combat_mob(target) ||
           (target.mob == Mob::gambler && other.id < body.id))) {
        return {};
      }
      break;
    case Source::gambler_petal:
      // Flowers and their followers already queue the reciprocal hits.
      if (cog || gambler_petal) {
        if (target.projectile_source == source.projectile_source ||
            (gambler_petal && other.id < body.id)) {
          return {};
        }
      } else if (!hostile_projectile &&
                 (other.id == source.projectile_source || !is_hostile_mob_body(target) ||
                  !combat_mob(target))) {
        return {};
      }
      break;
    case Source::hostile_cog:
      if (target.owner.valid() || other.id == source.projectile_source ||
          is_mecha_mob(target.mob) || !combat_mob(target)) {
        return {};
      }
      break;
    case Source::ground:
      if (!can_target(AttackSource::effect(source), target, Attack::area)) {
        return {};
      }
      break;
    case Source::hostile_projectile:
      if (target.kind == EntityKind::projectile ||
          (!player_side_target(target) && target.mob != Mob::gambler) ||
          source.projectile_source == other.id) {
        return {};
      }
      break;
    case Source::summon:
    case Source::summon_projectile:
      if (target.kind == EntityKind::mob || target.kind == EntityKind::player) {
        if (!summon_target(source, target)) {
          return {};
        }
        if (role == Source::summon && !pvp && target.owner.valid() && other.id < body.id) {
          return {};
        }
        break;
      }
      [[fallthrough]];
    case Source::flower:
    case Source::petal:
    case Source::petal_projectile:
    case Source::projectile:
      // Mounted missiles have HP even though they have no attacking pass.
      if (!is_hostile_mob_body(target) && !cog && !gambler_petal && !pvp &&
          !(target.kind == EntityKind::projectile && target.hostile && target.health > 0 &&
            !target.native_web)) {
        return {};
      }
      break;
  }
  if (pvp && (priority(source) > priority(target) ||
              (priority(source) == priority(target) && other.id < body.id))) {
    return {};
  }
  if (orbiting(source) && source.petal == Petal::lightning && target.kind != EntityKind::mob &&
      target.kind != EntityKind::player) {
    return {};
  }
  if (source.petal == Petal::glass && source.contact_cooldowns.contains(other.id)) {
    return {};
  }
  if (source.ignore == other.id) {
    return {};
  }
  return Contact{pvp, cog, gambler_petal};
}

bool InteractionRules::solid(const EntityProfile& value) {
  return value.kind == EntityKind::player || value.kind == EntityKind::npc ||
         (value.kind == EntityKind::petal &&
          (value.petal == Petal::moon || value.petal == Petal::wax)) ||
         (value.kind == EntityKind::mob && value.mob != Mob::fire_ant_burrow &&
          value.mob != Mob::termite_mound);
}

bool InteractionRules::blocks_placement(const EntityProfile& value) {
  return solid(value) && value.mob != Mob::ant_hole;
}

std::optional<InteractionRules::Collider>
InteractionRules::collider(const sim::Body& body, const EntityProfile& value) const {
  // Glass has swept damage only; the pentagram is a destination preview.
  if (!body.alive || value.health <= 0 || value.radius <= 0 || value.native_projectile_type == 10 ||
      (value.kind == EntityKind::petal && value.petal == Petal::glass)) {
    return {};
  }
  const bool rigid = solid(value);
  if (!rigid && !orbiting(value) &&
      !(value.kind == EntityKind::projectile && value.lifetime > 0 && !value.native_web &&
        !value.projectile_attached)) {
    return {};
  }
  const auto* brain = world_.mob_brains_.find(body.id);
  if (brain && brain->hatch_time > 0 && brain->hatch_time == world_.elapsed_) {
    return {};
  }
  const bool underground = brain ? brain->underground : value.mob == Mob::worm;
  if (value.status.burrow_until > world_.elapsed_ || (underground && value.mob != Mob::worm)) {
    return {};
  }
  const bool fixed =
      value.projectile_attached ||
      (rigid &&
       ((value.map_object != MapObjectKind::none && value.map_object != MapObjectKind::trader) ||
        value.mob == Mob::ant_hole || value.mob == Mob::rock || value.mob == Mob::cactus ||
        value.mob == Mob::sponge ||
        (value.kind == EntityKind::mob &&
         world_.behavior(value.mob).mechanic("immovable", 0) != 0) ||
        (value.mob == Mob::worm && !underground)));
  return Collider{body.id,
                  &value,
                  brain,
                  rigid,
                  !fixed,
                  underground,
                  value.kind == EntityKind::player && !corrupted(body.life)};
}

InteractionRules::Response InteractionRules::collision(const Collider& left,
                                                       const Collider& right) {
  const auto& a = *left.profile;
  const auto& b = *right.profile;
  if (left.underground != right.underground || (!left.dynamic && !right.dynamic)) {
    return Response::ignore;
  }
  if (a.kind == EntityKind::player && b.kind == EntityKind::player && !pvp_target(a.owner, b)) {
    const auto near_portal = [&](const EntityProfile& player_profile, core::EntityId id) {
      if (player_profile.portal_charging) return true;
      const auto* body = world_.bodies().find(id);
      if (!body) return false;
      constexpr double portal_nocollide_radius = 260.0;
      for (const auto& warp : world_.map().warps()) {
        if ((body->position - warp.position).squared_length() <=
                portal_nocollide_radius * portal_nocollide_radius ||
            warp.shape.contains(body->position, portal_nocollide_radius)) {
          return true;
        }
      }
      return false;
    };
    if (near_portal(a, left.id) || near_portal(b, right.id)) {
      return Response::ignore;
    }
  }
  const auto moon_ally = [&](const EntityProfile& moon, const EntityProfile& other) {
    return moon.kind == EntityKind::petal && moon.petal == Petal::moon && is_friendly_body(other) &&
           !pvp_target(moon.owner, other);
  };
  if (moon_ally(a, b) || moon_ally(b, a)) {
    return Response::ignore;
  }
  if ((a.kind == EntityKind::mob && a.owner.valid() && right.ordinary_flower) ||
      (b.kind == EntityKind::mob && b.owner.valid() && left.ordinary_flower)) {
    return Response::ignore;
  }
  // Sandstorms phase through non-flowers. Ocean-3 Leech bodies cross wild
  // mobs, while their head still meets the full collision radius.
  if ((a.mob == Mob::sandstorm && b.kind != EntityKind::player) ||
      (b.mob == Mob::sandstorm && a.kind != EntityKind::player) ||
      (a.mob == Mob::leech_body && is_hostile_mob_body(b)) ||
      (b.mob == Mob::leech_body && is_hostile_mob_body(a))) {
    return Response::ignore;
  }

  const bool both_mobs = a.kind == EntityKind::mob && b.kind == EntityKind::mob;
  // Garden-3: siblings separate, but summons from other squad members pass
  // through one another. This is physical, independent of PvP attack rights.
  if (both_mobs) {
    if (a.owner.valid() && b.owner.valid() && a.owner != b.owner &&
        !(status_corrupted_account(a.owner) && status_corrupted_account(b.owner)) &&
        squadmates(a.owner, b.owner)) {
      return Response::ignore;
    }
    if ((a.mob == Mob::ant_hole || b.mob == Mob::ant_hole) && a.owner == b.owner) {
      return Response::ignore;
    }
  } else if (a.owner.valid() && a.owner == b.owner && a.petal != Petal::wax &&
             b.petal != Petal::wax) {
    return Response::ignore;
  }

  const auto family_a = a.health_owner.valid() ? a.health_owner : left.id;
  const auto family_b = b.health_owner.valid() ? b.health_owner : right.id;
  if (family_a == family_b || linked(left, right) || linked(right, left)) {
    return Response::ignore;
  }

  // Petals also exchange collision impulses with enemy flowers in PvP.
  const auto pushes = [&](const EntityProfile& effect, const EntityProfile& target) {
    return effect.hostile ? target.kind != EntityKind::projectile &&
                                (player_side_target(target) || target.mob == Mob::gambler)
                          : effect.owner.valid() &&
                                (is_hostile_mob_body(target) ||
                                 (effect.kind == EntityKind::petal &&
                                  target.kind == EntityKind::player &&
                                  pvp_target(effect.owner, target)));
  };
  if ((!left.solid || !right.solid) && (left.solid || !pushes(a, b)) &&
      (right.solid || !pushes(b, a))) {
    return Response::ignore;
  }
  if ((a.map_object == MapObjectKind::target_dummy && b.kind == EntityKind::petal) ||
      (b.map_object == MapObjectKind::target_dummy && a.kind == EntityKind::petal)) {
    return Response::separate;
  }
  return Response::impulse;
}

}  // namespace florr::world
