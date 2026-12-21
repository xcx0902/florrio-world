#include "app/world_router.hpp"

#include <algorithm>

namespace florr::app {
namespace {
bool termite(world::Mob mob) {
  return mob == world::Mob::termite_baby || mob == world::Mob::termite_worker ||
         mob == world::Mob::termite_soldier || mob == world::Mob::termite_overmind;
}
}  // namespace

WorldRouter::TermiteMound* WorldRouter::open_termite_mound(
    world::WorldInstance& source, core::EntityId entrance) {
  if (const auto existing = termite_mounds_.find(entrance); existing != termite_mounds_.end()) {
    return existing->second.closed ? nullptr : &existing->second;
  }
  const auto* mound = source.profile(entrance);
  const auto* body = std::as_const(source).bodies().find(entrance);
  if (!mound || !body || mound->mob != world::Mob::termite_mound) return nullptr;
  const int tier = world::client_rarity(mound->rarity);
  const auto name = "ant_hole" + std::to_string(5 - std::clamp(tier - 2, 0, 4));
  const auto resource = mound_maps_.find(name);
  if (resource == mound_maps_.end()) return nullptr;
  const auto id = core::WorldInstanceId(next_instance_++);
  auto instance = std::make_unique<world::WorldInstance>(id, resource->second,
      seed_source_ ? seed_source_() : id.value(), catalog_);
  instance->share_spawn_settings(primary_);
  if (initializer_) initializer_(*instance);
  if (!instance->populate_termite_mound(mound->rarity)) return nullptr;
  const auto route = "mound-" + std::to_string(source.id().value()) + "-" +
                     std::to_string(entrance.slot) + "-" + std::to_string(entrance.generation);
  auto* interior = instance.get();
  owned_.emplace(route, std::move(instance));
  worlds_.emplace(route, interior);
  // Sessions can still be publishing their return after the route closes.
  mound_sources_.emplace(interior, &source);
  TermiteMound encounter;
  encounter.source = &source;
  encounter.interior = interior;
  encounter.entrance = entrance;
  encounter.position = body->position;
  encounter.route = route;
  return &termite_mounds_.emplace(entrance, std::move(encounter)).first->second;
}

void WorldRouter::update_termite_mounds() {
  struct Entry {
    world::WorldInstance* source;
    core::EntityId mound;
    core::AccountId account;
    core::ConnectionId connection;
    core::LifeId life;
  };
  std::vector<Entry> entries;
  for (const auto& [route, instance] : worlds_) {
    (void)route;
    if (instance->players().records().empty() || instance->termite_mound_ids().empty()) continue;
    std::vector<world::WorldEntityView> entrances;
    // Preserve slot order for overlapping entrances without rescanning the
    // entire population on the router thread after the simulation barrier.
    for (const auto id : instance->termite_mound_ids()) {
      const auto* value = instance->profile(id);
      if (value && value->mob == world::Mob::termite_mound && value->health > 0) {
        if (auto entity = instance->view(id)) entrances.push_back(std::move(*entity));
      }
    }
    if (entrances.empty()) continue;
    for (const auto& [account, player] : instance->players().records()) {
      if (world_for(account) != instance || player.phase != sim::PlayerPhase::alive ||
          !player.controller.valid() || active_transfers_.contains(account)) {
        continue;
      }
      const auto* body = std::as_const(*instance).bodies().find(player.body);
      if (!body) continue;
      for (const auto& mound : entrances) {
        // Enter by crossing the hole itself, rather than its outer decoration.
        if ((body->position - mound.position).length() <= mound.radius) {
          entries.push_back({instance, mound.id, account, player.controller, player.life});
          break;
        }
      }
    }
  }
  for (const auto& entry : entries) {
    auto* mound = open_termite_mound(*entry.source, entry.mound);
    if (!mound) continue;
    const auto preferred = mound->interior->termite_mound_landing(entry.account);
    if (!preferred) continue;
    const auto operation = transfer_to(entry.account, entry.connection, entry.life, mound->route,
                                       "", "", preferred, true);
    if (!operation.committed()) continue;
    mound->contributions.try_emplace(entry.account, 1);
    mound->participants[operation.destination_life] = entry.account;
    if (mound->deadline == 0) {
      mound->deadline = mound->source->elapsed() +
          catalog_->mob_behavior(world::Mob::termite_mound).mechanic("selfDestructSeconds", 600);
    }
  }
  for (auto& [id, mound] : termite_mounds_) {
    (void)id;
    if (mound.finished || mound.deadline == 0) continue;
    for (const auto& [account, player] : mound.interior->players().records()) {
      if (world_for(account) == mound.interior && player.life.valid()) {
        mound.participants[player.life] = account;
      }
    }
    for (auto event = mound.interior->events_after(mound.event_cursor);
         event != mound.interior->events().end(); ++event) {
      if (const auto* contribution = event->get<world::event::RewardContribution>();
          contribution && contribution->contributor.valid()) {
        mound.contributions[contribution->contributor] += contribution->damage;
      }
    }
    mound.event_cursor = mound.interior->event_cursor();
    mound.interior->credit_diggers(mound.contributions);
    const auto entities = mound.interior->visible_entities();
    if (!mound.closed) {
      mound.cleared = std::none_of(entities.begin(), entities.end(), [](const auto& entity) {
        return termite(entity.mob) && entity.health > 0;
      });
      mound.closed = mound.cleared || !mound.source->profile(mound.entrance) ||
                     mound.source->elapsed() + 1e-9 >= mound.deadline;
    }
    if (!mound.closed) continue;
    for (const auto& [account, player] : mound.interior->players().records()) {
      if (world_for(account) != mound.interior) continue;
      if (player.phase != sim::PlayerPhase::alive || !player.controller.valid() ||
          active_transfers_.contains(account)) {
        continue;
      }
      (void)transfer_to(account, player.controller, player.life,
          mound.source->map().map_id(), "", "", mound.position, true);
    }
    // Return first so the normal reward pipeline sees the recipients' new lives.
    bool living_inside{}, waiting{};
    for (const auto& [account, player] : mound.interior->players().records()) {
      if (world_for(account) != mound.interior) continue;
      waiting = true;
      living_inside = living_inside || player.phase == sim::PlayerPhase::alive;
    }
    if (mound.cleared && !mound.rewarded && !living_inside) {
      mound.source->complete_termite_mound(mound.entrance, mound.contributions);
      mound.rewarded = true;
    }
    if (!mound.cleared) mound.source->erase_entity(mound.entrance);
    // A submitted drop belongs to this instance until its writer confirms it.
    if (mound.interior->rewards_pending()) continue;
    std::map<core::LifeId, core::LifeId> returned_lives;
    for (const auto& [life, account] : mound.participants) {
      const auto* player = mound.source->players().find_account(account);
      if (world_for(account) == mound.source && player &&
          player->phase == sim::PlayerPhase::alive) {
        returned_lives[life] = player->life;
      }
    }
    const bool evacuated = mound.interior->evacuate_termite_mound(
        *mound.source, mound.position, returned_lives);
    if (!waiting && evacuated) {
      // Closed worlds keep stable addresses for sessions still publishing their
      // destination baseline, but no longer advance an abandoned population.
      for (const auto& entity : entities) mound.interior->erase_entity(entity.id);
      worlds_.erase(mound.route);
      mound.finished = true;
    }
  }
}

}  // namespace florr::app
