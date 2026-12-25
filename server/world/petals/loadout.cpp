#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/petals/action.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace florr::world {

const Loadout* WorldInstance::loadout(core::AccountId account) const {
  const auto found = loadouts_.find(account);
  return found == loadouts_.end() ? nullptr : &found->second;
}

void WorldInstance::enqueue_loadout(core::AccountId account, const Loadout& loadout_value) {
  if (!account.valid()) {
    throw std::invalid_argument("Invalid loadout account");
  }
  for (const auto& item : loadout_value) {
    if (item.kind != Petal::none && !catalog_->petal(item.kind).rarities[item.rarity]) {
      throw std::invalid_argument("Loadout item is absent from the catalog");
    }
  }
  pending_loadouts_[account] = loadout_value;
}

TalentEffects WorldInstance::talent_stats(core::AccountId account) const {
  if (catalog_->rift_mode()) {
    TalentEffects result;
    const auto found = rift_slots_.find(account);
    result.slots = found == rift_slots_.end() ? 5 : found->second;
    return result;
  }
  const auto found = talents_.find(account);
  auto result = found == talents_.end() ? TalentEffects{} : found->second.effects;
  if (const auto locked = locked_bandage_slot(account)) {
    result.slots = std::max(result.slots, *locked + 1);
  }
  return result;
}

std::optional<std::size_t> WorldInstance::locked_bandage_slot(core::AccountId account) const {
  const auto* player = players_.find_account(account);
  const auto* flower = player ? profile(player->body) : nullptr;
  if (player && player->phase == sim::PlayerPhase::alive && flower &&
      flower->status.undead_until > 0 && flower->status.undead_slot &&
      *flower->status.undead_slot < active_loadout_slots) {
    return flower->status.undead_slot;
  }
  return {};
}

void WorldInstance::resize_loadout(core::AccountId account, std::size_t before,
                                   std::size_t after) {
  const auto found = loadouts_.find(account);
  if (before == after || found == loadouts_.end()) {
    return;
  }
  Loadout next{};
  for (std::size_t index = 0; index < std::min(before, after); ++index) {
    next[index] = found->second[index];
    next[after + index] = found->second[before + index];
  }
  found->second = next;
}

const TalentSet& WorldInstance::player_talents(core::AccountId account) const {
  static const TalentSet empty;
  if (catalog_->rift_mode()) return empty;
  const auto found = talents_.find(account);
  return found == talents_.end() ? empty : *found->second.nodes;
}

std::uint32_t WorldInstance::player_level(core::AccountId account) const {
  if (catalog_->rift_mode()) return 1;
  const auto found = levels_.find(account);
  return found == levels_.end() ? 1 : found->second;
}

void WorldInstance::enqueue_talents(core::AccountId account, const TalentSet& talents) {
  if (!account.valid()) {
    throw std::invalid_argument("Invalid talent account");
  }
  for (const auto id : talents) {
    if (!talent_definition(id)) {
      throw std::invalid_argument("Unknown talent");
    }
  }
  if (catalog_->rift_mode()) return;
  pending_talents_[account] = talents;
}

void WorldInstance::enqueue_level(core::AccountId account, std::uint32_t level) {
  if (!account.valid() || level < 1 || level > 200) {
    throw std::invalid_argument("Invalid player level");
  }
  if (catalog_->rift_mode()) return;
  pending_levels_[account] = level;
}

void WorldInstance::set_rift_slots(core::AccountId account, std::size_t slots) {
  if (!account.valid() || slots < 5 || slots > active_loadout_slots) {
    throw std::invalid_argument("Invalid Rift slots");
  }
  if (!catalog_->rift_mode()) return;
  const auto before = talent_stats(account).slots;
  if (before == slots) return;
  rift_slots_[account] = slots;
  resize_loadout(account, before, slots);
  if (const auto* saved = loadout(account); saved && !pending_loadouts_.contains(account)) {
    pending_loadouts_.emplace(account, *saved);
  }
  if (slots < before) {
    const auto* player = players_.find_account(account);
    if (!player) return;
    const auto life = player->life;
    std::vector<core::EntityId> removed;
    for (auto& slot : petal_slots_) {
      if (slot.owner_life != life || slot.loadout_slot < slots || slot.crown_source.valid()) continue;
      remove_petal_summons(slot);
      removed.push_back(slot.entity);
      removed.push_back(slot.placed);
    }
    for (const auto entity : removed) erase_entity(entity);
    erase_petal_slots([&](const auto& slot) {
      return slot.owner_life == life && slot.loadout_slot >= slots && !slot.crown_source.valid();
    });
  }
}

unsigned WorldInstance::petal_copies(core::LifeId life, Petal kind, Rarity rarity,
                                     std::size_t index) const {
  const auto& definition = petal_definition(kind);
  const auto& rules = definition.rarities[rarity];
  const unsigned original = natural_petal_copies(kind, rarity, rules ? &*rules : nullptr);
  const auto* player = players_.find_life(life);
  const auto talent = player ? talent_stats(player->account) : TalentEffects{};
  unsigned copies = original;
  if (definition.stackable && kind != Petal::coral && petal_sid(kind) != "fragment") {
    if (original >= 2) {
      copies += std::min(2u, talent.duplicator);
    }
    if (index == 0 && talent.duplicator >= 3 &&
        (client_rarity(rarity) < 8 || talent.duplicator >= 4)) {
      ++copies;
    }
  }
  return std::min(copies, limits::maximum_petal_copies);
}

unsigned WorldInstance::orbit_copies(core::LifeId life, Petal kind, Rarity rarity,
                                     std::size_t index) const {
  // A burst fires several projectiles from one physical orbit slot.
  if (petal_behavior(kind).ability == PetalAbility::multi_projectile) {
    return 1;
  }
  return petal_copies(life, kind, rarity, index);
}

std::span<const std::size_t> WorldInstance::petal_indices(core::LifeId life) const {
  const auto found = petal_indices_.find(life);
  if (found == petal_indices_.end()) return {};
  return found->second;
}

void WorldInstance::append_petal_slot(PetalSlot slot) {
  petal_slots_.push_back(std::move(slot));
  petal_indices_[petal_slots_.back().owner_life].push_back(petal_slots_.size() - 1);
}

void WorldInstance::sync_champion_petals() {
  using Grant = std::pair<core::EntityId, core::LifeId>;
  std::map<Grant, core::LifeId> desired;
  for (const auto& crown : petal_slots_) {
    if (crown.kind != Petal::champion_crown || !petal_enabled(crown) ||
        petals_disabled(crown.owner_life, crown.kind)) continue;
    const auto* holder = players_.find_life(crown.owner_life);
    const auto* body = holder ? store_.find(holder->body) : nullptr;
    const auto* value = profile(crown.entity);
    if (!body || !value || value->health <= 0) continue;
    const auto& behavior = petal_behavior(crown.kind);
    const double radius = behavior.param("radius", 320);
    const auto limit = static_cast<std::size_t>(std::clamp(behavior.param("limit", 25), 0.0, 25.0));
    std::vector<std::pair<double, core::LifeId>> nearby;
    for (const auto& [account, other] : players_.records()) {
      if (account == holder->account || other.phase != sim::PlayerPhase::alive) continue;
      const auto* recipient = store_.find(other.body);
      if (!recipient) continue;
      const double distance = (recipient->position - body->position).squared_length();
      if (distance <= radius * radius) nearby.emplace_back(distance, other.life);
    }
    const auto count = std::min(limit, nearby.size());
    std::partial_sort(nearby.begin(), nearby.begin() + static_cast<std::ptrdiff_t>(count), nearby.end());
    for (std::size_t i = 0; i < count; ++i)
      desired.emplace(Grant{crown.entity, nearby[i].second}, crown.owner_life);
  }
  erase_petal_slots([&](const auto& slot) {
    if (!slot.crown_source.valid()) return false;
    const auto found = desired.find({slot.crown_source, slot.owner_life});
    if (found != desired.end()) {
      desired.erase(found);
      return false;
    }
    erase_entity(slot.entity);
    return true;
  });
  for (const auto& [grant, holder] : desired) {
    auto slot = make_slot(grant.second, 20, {Petal::basic, Rarity::super}, 0, 1);
    slot.crown_source = grant.first;
    slot.crown_life = holder;
    append_petal_slot(std::move(slot));
    const auto* recipient = players_.find_life(grant.second);
    record(event::ChampionGrant{1}, grant.first, holder, store_.find(recipient->body)->position);
  }
}

void WorldInstance::rebuild_petal_indices() {
  for (auto& [life, indices] : petal_indices_) indices.clear();
  for (std::size_t i = 0; i < petal_slots_.size(); ++i) {
    petal_indices_[petal_slots_[i].owner_life].push_back(i);
  }
  std::erase_if(petal_indices_, [](const auto& item) { return item.second.empty(); });
}

bool WorldInstance::has_orbit_copy(core::LifeId life, std::size_t index, unsigned copy) const {
  return std::ranges::any_of(petal_indices(life), [&](std::size_t i) {
    const auto& slot = petal_slots_[i];
    return slot.loadout_slot == index && slot.copy_index == copy;
  });
}

WorldInstance::PetalSlot WorldInstance::make_slot(core::LifeId life, std::size_t index,
                                                  const LoadoutPetal& item, unsigned copy,
                                                  unsigned copies) {
  PetalSlot slot;
  slot.owner_life = life;
  configure_petal(slot, item.kind, item.rarity);
  slot.mimic = item.kind == Petal::mimic;
  slot.loadout_slot = index;
  slot.copy_index = copy;
  slot.copies = copies;
  slot.entering_orbit = true;
  return slot;
}

void WorldInstance::equip_slot(core::LifeId life, std::size_t index, const LoadoutPetal& item,
                               bool swapped) {
  const unsigned copies = orbit_copies(life, item.kind, item.rarity, index);
  for (unsigned copy = 0; copy < copies; ++copy) {
    auto slot = make_slot(life, index, item, copy, copies);
    if (swapped && !petal_definition(item.kind).passive) {
      slot.pending_swap_reload = true;
    } else if (mana_cost(slot) <= 0 && item.kind != Petal::mimic) {
      materialize_petal(slot);
    }
    append_petal_slot(std::move(slot));
  }
}

Loadout WorldInstance::initial_loadout(core::AccountId account) const {
  if (const auto* saved = loadout(account)) {
    return *saved;
  }
  return {};
}

void WorldInstance::equip_initial_petals(core::LifeId life) {
  const auto* player = players_.find_life(life);
  const auto* body = player ? store_.find(player->body) : nullptr;
  if (!body) {
    return;
  }
  const auto initial = initial_loadout(player->account);
  for (std::size_t index = 0; index < talent_stats(player->account).slots; ++index) {
    const auto& item = initial[index];
    if (item.kind == Petal::none) {
      continue;
    }
    equip_slot(life, index, item, false);
  }
  space_equipped_petals(life, 0);
  resolve_mimics(life);
}

void WorldInstance::recharge_petals(core::LifeId life) {
  const double reload = player_stats(life).reload_multiplier;
  for (auto& slot : petal_slots_) {
    if (slot.owner_life != life) {
      continue;
    }
    remove_petal_summons(slot);
    erase_entity(slot.entity);
    erase_entity(slot.placed);
    slot.entity = {};
    slot.placed = {};
    slot.start_reload(slot.reload_seconds * reload);
    slot.healing_ready = false;
    slot.active_seconds = 0;
    slot.attack_timer = 0;
    slot.ability_timer = 0;
    slot.charges = 0;
    slot.entering_orbit = true;
  }
}

void WorldInstance::resolve_mimics(core::LifeId life, bool swapped) {
  const auto* player = players_.find_life(life);
  if (!player) {
    return;
  }
  const auto count = talent_stats(player->account).slots;
  std::vector<std::size_t> mimics;
  bool changed = false;
  for (const auto& slot : petal_slots_) {
    if (slot.owner_life == life && slot.mimic && slot.copy_index == 0) {
      mimics.push_back(slot.loadout_slot);
    }
  }
  for (const auto index : mimics) {
    const auto preceding = (index + count - 1) % count;
    const auto source = std::ranges::find_if(petal_slots_, [&](const auto& slot) {
      return slot.owner_life == life && slot.loadout_slot == preceding && slot.copy_index == 0;
    });
    Petal kind = source == petal_slots_.end() || source->mimic || source->kind == Petal::corruption
                     ? Petal::mimic
                     : source->kind;
    const auto original = std::ranges::find_if(petal_slots_, [&](const auto& slot) {
      return slot.owner_life == life && slot.loadout_slot == index && slot.copy_index == 0;
    });
    if (original == petal_slots_.end()) {
      continue;
    }
    const auto rarity = original->rarity;
    if (!petal_definition(kind).rarities[rarity]) {
      kind = Petal::mimic;
    }
    const unsigned copies = orbit_copies(life, kind, rarity, index);
    const auto present = std::ranges::count_if(petal_slots_, [&](const auto& slot) {
      return slot.owner_life == life && slot.loadout_slot == index;
    });
    if (original->kind == kind && present == copies) {
      continue;
    }
    changed = true;
    if (original->kind == kind) {
      const auto phase = original->phase;
      for (unsigned copy = 0; copy < copies; ++copy) {
        if (has_orbit_copy(life, index, copy)) {
          continue;
        }
        auto slot = make_slot(life, index, {kind, rarity}, copy, copies);
        slot.mimic = true;
        slot.phase = phase;
        append_petal_slot(std::move(slot));
      }
      continue;
    }
    const auto phase = original->phase;
    std::vector<core::EntityId> removed;
    for (auto& slot : petal_slots_) {
      if (slot.owner_life == life && slot.loadout_slot == index) {
        remove_petal_summons(slot);
        removed.push_back(slot.entity);
        if (slot.placed.valid()) {
          removed.push_back(slot.placed);
        }
      }
    }
    for (const auto entity : removed) {
      erase_entity(entity);
    }
    erase_petal_slots([&](const auto& slot) {
      return slot.owner_life == life && slot.loadout_slot == index;
    });
    for (unsigned copy = 0; copy < copies; ++copy) {
      auto slot = make_slot(life, index, {kind, rarity}, copy, copies);
      slot.mimic = true;
      slot.phase = phase;
      slot.pending_swap_reload = swapped && !petal_definition(kind).passive;
      append_petal_slot(std::move(slot));
    }
    record(event::Mimic{kind, player->account}, {}, life, store_.find(player->body)->position);
  }
  if (changed) {
    space_equipped_petals(life, 0, true);
  }
}

void WorldInstance::space_equipped_petals(core::LifeId life, double phase, bool preserve_phase) {
  std::map<std::size_t, std::vector<PetalSlot*>> equipped;
  std::size_t yin_yangs{};
  for (const auto i : petal_indices(life)) {
    auto& slot = petal_slots_[i];
    if (slot.kind == Petal::yin_yang && slot.copy_index == 0) ++yin_yangs;
    if ((slot.loadout_slot < active_loadout_slots || slot.crown_source.valid()) &&
        !petal_definition(slot.kind).passive && slot.kind != Petal::moon &&
        slot.kind != Petal::wax &&
        !((slot.kind == Petal::beetle_egg || slot.kind == Petal::ant_egg) &&
          !store_.find(slot.entity) && !slot.summons.empty())) {
      equipped[slot.loadout_slot].push_back(&slot);
    }
  }
  if (equipped.empty()) {
    return;
  }
  const auto* owner_player = players_.find_life(life);
  const bool attacking = owner_player && owner_player->attack;
  std::size_t orbit_positions = 0;
  for (const auto& [index, slots] : equipped) {
    (void)index;
    const auto& slot = *slots.front();
    const bool separate = separate_orbit_copies(
        slot.kind, slot.rarity, definition_for_rarity(slot.kind, slot.rarity), attacking);
    orbit_positions += separate ? slots.size() : 1;
  }
  const auto minimum_layers = yin_yangs / 2 + 1;
  const auto columns = std::max<std::size_t>(1, orbit_positions / minimum_layers);
  const double step = tau / static_cast<double>(columns);
  double initial_phase = preserve_phase ? equipped.begin()->second.front()->phase : phase;
  if (preserve_phase) {
    bool anchored = false;
    // Prefer a living survivor, then a recharging survivor. New slots must
    // never move the whole orbit merely because they sort before that anchor.
    for (const bool require_body : {true, false}) {
      std::size_t orbit_index = 0;
      for (const auto& [index, slots] : equipped) {
        (void)index;
        const auto& first = *slots.front();
        const bool separate = separate_orbit_copies(
            first.kind, first.rarity, definition_for_rarity(first.kind, first.rarity), attacking);
        for (const auto* slot : slots) {
          if (!slot->entering_orbit && (!require_body || store_.find(slot->entity))) {
            initial_phase = slot->phase - step * static_cast<double>(orbit_index % columns);
            anchored = true;
            break;
          }
          if (separate) {
            ++orbit_index;
          }
        }
        if (anchored) {
          break;
        }
        if (!separate) {
          ++orbit_index;
        }
      }
      if (anchored) {
        break;
      }
    }
  }
  std::size_t orbit_index = 0;
  for (auto& [index, slots] : equipped) {
    (void)index;
    const auto& first = *slots.front();
    const bool separate = separate_orbit_copies(
        first.kind, first.rarity, definition_for_rarity(first.kind, first.rarity), attacking);
    for (auto* slot : slots) {
      slot->phase =
          std::fmod(initial_phase + step * static_cast<double>(orbit_index % columns), tau);
      if (auto* value = profile(slot->entity)) {
        value->orbit_phase = slot->phase;
      }
      slot->entering_orbit = false;
      if (separate) {
        ++orbit_index;
      }
    }
    if (!separate) {
      ++orbit_index;
    }
  }
}

void WorldInstance::apply_pending_talents() {
  for (const auto& [account, talents] : pending_talents_) {
    if (player_talents(account) == talents) {
      continue;
    }
    const auto previous_slots = talent_stats(account).slots;
    talents_.insert_or_assign(account, ActiveTalents(talents));
    if (locked_bandage_slot(account)) {
      resize_loadout(account, previous_slots, talent_stats(account).slots);
    }
    if (const auto* player = players_.find_account(account);
        player && player->phase == sim::PlayerPhase::alive) {
      const auto life = player->life;
      const auto effects = talent_stats(account);
      std::vector<core::EntityId> removed;
      std::optional<core::Vec2> ankh_teleport;
      for (auto& slot : petal_slots_) {
        if (slot.owner_life != life || slot.crown_source.valid()) {
          continue;
        }
        const auto copies = orbit_copies(life, slot.kind, slot.rarity, slot.loadout_slot);
        slot.copies = copies;
        if (slot.loadout_slot >= effects.slots || slot.copy_index >= copies) {
          if (slot.kind == Petal::ankh && slot.placed.valid()) {
            if (const auto* placed_body = store_.find(slot.placed)) {
              ankh_teleport = placed_body->position;
            }
          }
          remove_petal_summons(slot);
          removed.push_back(slot.entity);
          removed.push_back(slot.placed);
          continue;
        }
      }
      for (const auto entity : removed) {
        erase_entity(entity);
      }
      erase_petal_slots([&](const auto& slot) {
        if (slot.owner_life != life || slot.crown_source.valid()) {
          return false;
        }
        return slot.loadout_slot >= effects.slots || slot.copy_index >= slot.copies;
      });
      if (ankh_teleport) {
        teleport_to_ankh(life, *ankh_teleport);
      }
      const auto* saved = loadout(account);
      const auto* body = store_.find(player->body);
      if (saved && body) {
        for (std::size_t index = 0; index < effects.slots; ++index) {
          const auto item = (*saved)[index];
          if (item.kind == Petal::none) {
            continue;
          }
          const auto copies = orbit_copies(life, item.kind, item.rarity, index);
          for (unsigned copy = 0; copy < copies; ++copy) {
            if (has_orbit_copy(life, index, copy)) {
              continue;
            }
            if (item.kind == Petal::mimic &&
                std::ranges::any_of(petal_slots_, [&](const auto& slot) {
                  return slot.owner_life == life && slot.loadout_slot == index;
                })) {
              continue;
            }
            append_petal_slot(make_slot(life, index, item, copy, copies));
          }
        }
        space_equipped_petals(life, 0, true);
        resolve_mimics(life);
      }
      recompute_player_stats(life);
      recharge_petals(life);
    }
  }
  pending_talents_.clear();
}

void WorldInstance::apply_pending_loadouts() {
  // Apply committed account loadouts at a tick boundary; unchanged slots keep
  // their health/reload timers, so swapping cannot heal unrelated petals.
  for (auto& [account, next] : pending_loadouts_) {
    if (const auto locked = locked_bandage_slot(account)) {
      next[*locked] = initial_loadout(account)[*locked];
    }
    const auto* player = players_.find_account(account);
    const auto* body = player ? store_.find(player->body) : nullptr;
    if (player && body && player->phase == sim::PlayerPhase::alive) {
      std::optional<core::Vec2> ankh_teleport;
      for (std::size_t index = 0; index < talent_stats(account).slots; ++index) {
        const auto found =
            std::find_if(petal_slots_.begin(), petal_slots_.end(), [&](const auto& slot) {
              return slot.owner_life == player->life && slot.loadout_slot == index;
            });
        if (found != petal_slots_.end() &&
            (found->mimic ? Petal::mimic : found->kind) == next[index].kind &&
            found->rarity == next[index].rarity) {
          continue;
        }
        std::vector<core::EntityId> removed;
        for (auto& slot : petal_slots_) {
          if (slot.owner_life == player->life && slot.loadout_slot == index) {
            remove_petal_summons(slot);
            removed.push_back(slot.entity);
            if (slot.kind == Petal::ankh && slot.placed.valid()) {
              if (const auto* placed_body = store_.find(slot.placed)) {
                ankh_teleport = placed_body->position;
              }
              removed.push_back(slot.placed);
            } else if (slot.kind == Petal::wax || slot.kind == Petal::honey) {
              removed.push_back(slot.placed);
            }
          }
        }
        for (const auto entity : removed) {
          const auto* value = profile(entity);
          if (value && petal_behavior(value->petal).ability == PetalAbility::web &&
              !value->native_web) {
            break_petal(entity, PetalBreakCause::web_unequipped);
          } else {
            erase_entity(entity);
          }
        }
        erase_petal_slots([&](const auto& slot) {
          return slot.owner_life == player->life && slot.loadout_slot == index;
        });
        if (next[index].kind != Petal::none) {
          equip_slot(player->life, index, next[index], true);
        }
      }
      space_equipped_petals(player->life, 0, true);
      resolve_mimics(player->life, /*swapped=*/true);
      if (ankh_teleport) {
        teleport_to_ankh(player->life, *ankh_teleport);
      }
    }
    loadouts_[account] = next;
  }
  pending_loadouts_.clear();
}

}  // namespace florr::world
