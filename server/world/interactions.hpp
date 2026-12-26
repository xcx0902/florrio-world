#pragma once

#include "sim/entity_store.hpp"
#include "world/entities.hpp"

#include <map>
#include <optional>
#include <vector>

namespace florr::world {

class WorldInstance;

// An effect can retain its side after the emitting entity has disappeared.
// An invalid owner and an owner-agnostic spatial query are distinct cases.
struct AttackSource {
  enum class Side {
    player,
    wild,
    any_player
  };
  Side side;
  core::AccountId owner;

  static AttackSource player(core::AccountId account) { return {Side::player, account}; }
  static AttackSource any_player() { return {Side::any_player, {}}; }
  static AttackSource effect(const EntityProfile& value) {
    return {value.hostile ? Side::wild : Side::player, value.owner};
  }
  static AttackSource owned_or_wild(core::AccountId account) {
    return {account.valid() ? Side::player : Side::wild, account};
  }
};

// One instance per simulation pass. Only the non-const queries can call the
// squad reader; keep those on the ordered side of parallel candidate searches.
class InteractionRules {
 public:
  explicit InteractionRules(const WorldInstance& world);

  // Owner diplomacy is independent of hitboxes. Summons can fight each other
  // on cooperative maps even though their flowers cannot.
  enum class Relation {
    unowned,
    same_owner,
    ally,
    enemy
  };
  [[nodiscard]] Relation relation(core::AccountId first, core::AccountId second) const;
  [[nodiscard]] bool pvp_target(core::AccountId owner, const EntityProfile& target) const;
  [[nodiscard]] bool shares_damage(const EntityProfile& a, const EntityProfile& b);
  [[nodiscard]] bool allows_team_healing() const { return team_healing_; }
  [[nodiscard]] bool allows_revival() const { return !pvp_; }
  [[nodiscard]] bool corrupted(core::LifeId life) const;
  [[nodiscard]] bool status_corrupted(core::LifeId life) const;
  [[nodiscard]] bool status_corrupted_account(core::AccountId account) const;

  enum class Attack {
    direct,
    area,
    chain,
    ground,
    attraction,
    mob_laser,
    mob_aura
  };
  [[nodiscard]] bool can_target(AttackSource source, const EntityProfile& target,
                                Attack attack) const;
  [[nodiscard]] static bool radiation_target(std::optional<core::LifeId> life,
                                             const EntityProfile& target);

  [[nodiscard]] static bool uses_summon_ai(const EntityProfile& mob, const MobBehavior& behavior);
  [[nodiscard]] bool summon_target(const EntityProfile& source, const EntityProfile& target);
  [[nodiscard]] bool wild_target(Mob attacker, const EntityProfile& target) const;
  [[nodiscard]] bool combat_mob(const EntityProfile& target) const;

  // Damage is directed. A successful query owns the entire reciprocal
  // exchange, not just one hit. Geometry and damage amounts belong to callers.
  enum class Source {
    none,
    flower,
    summon,
    gambler,
    petal,
    hostile_cog,
    gambler_petal,
    ground,
    projectile,
    summon_projectile,
    petal_projectile,
    hostile_projectile
  };
  struct Contact {
    bool pvp;
    bool cog;
    bool gambler_petal;
  };
  [[nodiscard]] static bool in_contact_index(const EntityProfile& value, bool bodies_only);
  [[nodiscard]] Source contact_source(const sim::Body& body, const EntityProfile& value) const;
  [[nodiscard]] std::optional<Contact> damage_contact(Source role, const sim::Body& body,
                                                      const EntityProfile& source,
                                                      const sim::Body& other,
                                                      const EntityProfile& target);

  // Physical response is symmetric. Classify each body once before pairing.
  struct Collider {
    core::EntityId id;
    const EntityProfile* profile;
    const MobBrain* brain;
    bool solid;
    bool dynamic;
    bool underground;
    bool ordinary_flower;
  };
  enum class Response {
    ignore,
    separate,
    impulse
  };
  [[nodiscard]] static bool solid(const EntityProfile& value);
  [[nodiscard]] static bool blocks_placement(const EntityProfile& value);
  [[nodiscard]] std::optional<Collider> collider(const sim::Body& body,
                                                 const EntityProfile& value) const;
  [[nodiscard]] Response collision(const Collider& a, const Collider& b);

 private:
  [[nodiscard]] bool squadmates(core::AccountId first, core::AccountId second);
  [[nodiscard]] bool contact_layer(const sim::Body& body, const EntityProfile& value) const;
  [[nodiscard]] static bool player_side_target(const EntityProfile& target);
  [[nodiscard]] bool pvp_candidate(const EntityProfile& target) const;

  const WorldInstance& world_;
  bool pvp_;
  bool team_healing_;
  std::map<core::AccountId, std::vector<core::AccountId>> squads_;
};

}  // namespace florr::world
