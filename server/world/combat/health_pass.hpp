#pragma once

#include "world/interactions.hpp"
#include "world/world_instance.hpp"

#include <tuple>

namespace florr::world {

// A Battery discharge can resolve another batch during a hit. Each invocation
// owns its own scratch buffers, retaliation state and interval budgets.
struct WorldInstance::HealthPass {
  explicit HealthPass(WorldInstance& instance) : world(instance), interactions(instance) {}
  void resolve(std::span<DamageEvent> changes);

 private:
  struct Hit {
    DamageEvent& change;
    sim::Body& body;
    EntityProfile& victim;
  };

  void collect_connections(std::span<const DamageEvent> changes);
  bool connected(const EntityProfile& candidate) const;
  void split_damage(Hit hit);
  bool begin_contact(DamageEvent& change);
  void resolve_hit(Hit hit);
  void heal(Hit hit);

  // A blocked hit skips status effects. A hit reduced to zero can still apply them.
  std::optional<double> hit_multiplier(Hit hit);
  double mitigate_player_hit(Hit hit, double amount);
  double apply_resistance(Hit hit, double amount);
  double absorb_with_petals(Hit hit, double amount);

  void provoke_mob(Hit hit, bool digger_attack);
  void apply_statuses(Hit hit, const TalentEffects& source_talents);
  void commit_damage(Hit hit, double amount, bool digger_attack, double hit_damage);
  void credit_damage(Hit hit, double applied, bool digger_attack, bool healing = true);

  WorldInstance& world;
  InteractionRules interactions;
  bool contact_exchange_active{};
  double contact_retaliation_scale{};
  std::vector<DamageEvent> followups;
  std::set<core::LifeId> psionic_players;
  std::vector<std::size_t> psionic_candidates;
  std::vector<core::EntityId> psionic_neighbors;
  std::vector<const PetalSlot*> absorbers;
  // Different poison sources in the same interval share each Lotus copy's finite DPS budget.
  std::map<std::tuple<core::EntityId, std::size_t, unsigned, double>, double> lotus_budgets;
  // Continuous poison/radiation ticks consume at most one Nazar charge per flower per tick.
  std::map<core::LifeId, core::EntityId> nazar_poison_tick;
};

}  // namespace florr::world
