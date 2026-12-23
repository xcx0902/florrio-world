#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "world/level_stats.hpp"

#include <algorithm>
#include <cstdio>
#include <future>

namespace florr::app {
namespace {
using Clock = TimingWindow::Clock;

void log_slow_reward(const char* phase, const char* operation, std::size_t count,
                     Clock::duration elapsed) {
  if (elapsed >= std::chrono::milliseconds(30)) {
    std::fprintf(stderr, "Slow reward %s operation=%s rows=%zu elapsed_ms=%.2f\n",
                 phase, operation, count, std::chrono::duration<double, std::milli>(elapsed).count());
  }
}

struct CallbackTimer {
  Clock::duration& total;
  const char* operation;
  std::size_t rows{1};
  Clock::time_point start = Clock::now();
  ~CallbackTimer() {
    const auto elapsed = Clock::now() - start;
    total += elapsed;
    log_slow_reward("callback", operation, rows, elapsed);
  }
};

// A slow WAL sync can take several ticks. Only owned values cross to the writer.
template <typename Write>
auto submit_reward(const Sessions::RewardExecutor& executor, const char* operation,
                   std::size_t count, Write write) {
  using Result = std::invoke_result_t<Write, store::Guests&>;
  auto task = std::make_shared<std::packaged_task<Result(store::Guests&)>>(std::move(write));
  auto result = task->get_future().share();
  executor([task, operation, count](store::Guests& writer) {
    const auto start = Clock::now();
    (*task)(writer);
    log_slow_reward("write", operation, count, Clock::now() - start);
  });
  return result;
}

// Keep fast commits visible in the same tick. All maps share one wait budget.
template <typename T>
bool reward_ready(const std::shared_future<T>& pending, const CallbackTimer& timer, bool submitted) {
  const auto remaining = std::chrono::microseconds(500) - timer.total;
  if (!submitted || remaining <= Clock::duration::zero()) {
    return pending.wait_for(Clock::duration::zero()) == std::future_status::ready;
  }
  return pending.wait_until(timer.start + remaining) == std::future_status::ready;
}
}  // namespace

Sessions::~Sessions() {
  if (router_) router_->set_mark_handler({});
}

void Sessions::configure_marks() {
  if (!router_) return;
  router_->set_cancel_mark_confinement(guests_.world_settings().cancel_mark_confinement);
  router_->set_mark_handler([this](core::AccountId account, double until) {
    const auto identity = known_accounts_.find(account);
    if (identity == known_accounts_.end()) return false;
    try {
      rewards_.mark_in_hel(identity->second, until);
      return true;
    } catch (const std::exception&) {
      return false;
    }
  }, clock_);
}

bool Sessions::commit_checkpoint(core::AccountId account,
                                 const world::CheckpointProgress& progress) {
  const auto identity = known_accounts_.find(account);
  if (identity == known_accounts_.end()) {
    return false;
  }
  auto* current_world = router_ ? router_->world_for(account) : world_;
  if (!current_world) {
    return false;
  }
  try {
    rewards_.save_world_progress(identity->second,
                                store::WorldProgress{router_ ? router_->persistent_map(account)
                                                             : current_world->map().map_id(),
                                                     progress.map_id, progress.checkpoint_id,
                                                     progress.tier, progress.last_touched,
                                                     progress.death_count, progress.eligible,
                                                     router_ ? router_->selected_map(account)
                                                             : current_world->map().map_id()});
    return true;
  } catch (const std::exception&) {
    return false;
  }
}

void Sessions::prune_operations() {
  prune();
  std::set<std::string> retryable, recipients;
  if (router_) {
    for (const auto& [map, world] : router_->worlds()) world->collect_retryable_rewards(retryable);
  } else {
    world_->collect_retryable_rewards(retryable);
  }
  for (const auto& [token, state] : sessions_) {
    // The reliable receiver skips acknowledged requests and rejects gaps.
    // Only the very next sequence could have committed before an exception.
    retryable.insert(state->operation_key(state->request_ack + 1));
    if (state->pending_forge) retryable.insert(state->pending_forge->operation);
    if (current(state)) recipients.insert(state->identity);
  }
  guests_.prune_operations(retryable, recipients);
}

void Sessions::configure_rewards(world::WorldInstance& instance) {
  if (forge_projection_dirty_) {
    forged_unique_types_.clear();
    for (const auto& forge : guests_.forge_states()) {
      forged_unique_types_.push_back(forge.type);
    }
  }
  instance.set_forged_unique_types(forged_unique_types_);
  instance.set_reward_batches(
      [this, pending = std::shared_future<void>{}](auto defeats) mutable -> std::optional<bool> {
        CallbackTimer timer{phases.database, "defeat", defeats.size()};
        try {
          if (!reward_executor_) {
            rewards_.record_mob_defeats(defeat_rewards(defeats));
          } else {
            const bool submitted = !pending.valid();
            if (submitted) {
              pending = submit_reward(reward_executor_, "defeat", defeats.size(),
                                      [batch = defeat_rewards(defeats)](store::Guests& writer) {
                                        writer.record_mob_defeats(batch);
                                      });
            }
            if (!reward_ready(pending, timer, submitted)) return std::nullopt;
            std::exchange(pending, {}).get();
          }
          refresh_levels(defeats);
          return true;
        } catch (const std::exception&) {
          return false;
        }
      },
      [this, pending = std::shared_future<std::vector<bool>>{}](auto pickups) mutable
          -> std::optional<std::vector<bool>> {
        CallbackTimer timer{phases.database, "pickup", pickups.size()};
        if (rift_mode()) return rift_pickups(pickups);
        if (!reward_executor_) return rewards_.claim_pickups(pickup_claims(pickups), rules_version_);
        const bool submitted = !pending.valid();
        if (submitted) {
          pending = submit_reward(reward_executor_, "pickup", pickups.size(),
                                  [claims = pickup_claims(pickups), rules = rules_version_](
                                      store::Guests& writer) {
                                    return writer.claim_pickups(claims, rules);
                                  });
        }
        if (!reward_ready(pending, timer, submitted)) return std::nullopt;
        return std::exchange(pending, {}).get();
      });
  instance.set_squad_snapshot_reader([this](core::AccountId account) {
    const auto& snapshot = std::as_const(squad_snapshot_);
    const auto found = snapshot.find(account);
    return found == snapshot.end() ? std::vector<core::AccountId>{} : found->second;
  });
  instance.set_loot_squad_reader([this, &instance](core::AccountId account) {
    const auto& snapshot = std::as_const(loot_squad_snapshot_);
    const auto found = snapshot.find(account);
    if (found == snapshot.end() || found->second.first != &instance) {
      return std::vector<core::AccountId>{};
    }
    return found->second.second;
  });
  instance.set_drop_multiplier_handler([this](auto account) {
    CallbackTimer timer{phases.database, "bonus"};
    return drop_multiplier(account);
  });
  instance.set_base_drop_multiplier_handler([this] {
    CallbackTimer timer{phases.database, "world-settings"};
    return rewards_.world_settings().base_drop_multiplier;
  });
  instance.enable_drop_snapshot();
  instance.set_checkpoint_handler([this](auto account, const auto& progress) {
    CallbackTimer timer{phases.database, "checkpoint"};
    return commit_checkpoint(account, progress);
  });
  instance.set_sacrifice_handler([this](core::AccountId account, const std::string& key,
                                        std::size_t slot, world::Rarity rarity) {
    CallbackTimer timer{phases.database, "sacrifice"};
    const auto identity = known_accounts_.find(account);
    if (identity == known_accounts_.end()) return false;
    const auto outcome = rewards_.consume_equipped(
        identity->second, key, {static_cast<std::uint32_t>(slot),
                                world::client_petal(world::Petal::sacrifice),
                                static_cast<int>(world::client_rarity(rarity))});
    if (!outcome.committed || outcome.replayed) return false;
    const auto found = by_identity_.find(identity->second);
    if (found != by_identity_.end()) {
      if (auto state = found->second.lock()) {
        state->equipment[slot] = {};
      }
    }
    return true;
  });
}

void Sessions::prepare_squads() {
  auto rates = std::make_shared<world::WorldInstance::DropRates>();
  rates->base = std::max(1u, rewards_.world_settings().base_drop_multiplier);
  const auto active = rewards_.active_bonuses(unix_seconds());
  for (const auto& [identity, multiplier] : active) {
    const auto found = by_identity_.find(identity);
    const auto player = found == by_identity_.end() ? nullptr : found->second.lock();
    const auto account = player ? player->account : account_from_token(identity);
    if (known_accounts_.contains(account)) rates->bonuses.emplace(account, multiplier);
  }
  if (router_) {
    for (const auto& [route, instance] : router_->worlds()) {
      instance->prepare_drop_snapshot(rates);
    }
  } else {
    world_->prepare_drop_snapshot(rates);
  }
  reconcile_squads();
  loot_squad_snapshot_.clear();
  for (const auto& [id, squad] : squads_) {
    // A squad can span an entrance, but loot is settled in the actual instance.
    std::map<world::WorldInstance*, std::vector<core::AccountId>> by_world;
    for (const auto& identity : squad.members) {
      if (const auto state = by_identity_.at(identity).lock())
        by_world[social_world(*state)].push_back(state->account);
    }
    for (const auto& [world, accounts] : by_world) {
      for (const auto account : accounts) {
        loot_squad_snapshot_.emplace(account, std::pair{world, accounts});
      }
    }
  }
  squad_snapshot_.clear();
  for (const auto& [identity, squad] : squad_members_) {
    if (const auto member = online(identity)) {
      squad_snapshot_.emplace(member->account, reward_squad(member->account));
    }
  }
}

bool Sessions::commit_pickup(core::AccountId account, const world::DroppedItem& drop) {
  const world::PickupRequest request{account, &drop};
  try {
    return rewards_.claim_pickups(pickup_claims({&request, 1}), rules_version_).front();
  } catch (const std::exception&) {
    return false;
  }
}

std::vector<store::PickupClaim> Sessions::pickup_claims(
    std::span<const world::PickupRequest> requests) {
  std::vector<store::PickupClaim> claims;
  claims.reserve(requests.size());
  for (const auto& [account, item] : requests) {
    const auto identity = known_accounts_.find(account);
    const auto found = identity == known_accounts_.end() ? by_identity_.end()
                                                         : by_identity_.find(identity->second);
    const auto state = found == by_identity_.end() ? nullptr : found->second.lock();
    if (!state || state->account != account ||
        (item->owner.valid() && item->owner != account) || !item->count ||
        item->count > std::numeric_limits<std::uint32_t>::max()) {
      claims.emplace_back();  // Invalid claim, retaining the result position.
      continue;
    }
    claims.push_back({state->identity, item->key, world::client_petal(item->kind),
                      static_cast<int>(world::client_rarity(item->rarity)),
                      static_cast<std::int64_t>(item->count)});
  }
  return claims;
}

std::uint32_t Sessions::drop_multiplier(core::AccountId account) const {
  const auto identity = known_accounts_.find(account);
  return identity == known_accounts_.end()
             ? 1
             : rewards_.bonus(identity->second).multiplier(unix_seconds());
}

bool Sessions::commit_mob_defeat(const world::MobDefeat& defeat) {
  try {
    rewards_.record_mob_defeats(defeat_rewards({&defeat, 1}));
    refresh_levels({&defeat, 1});
    return true;
  } catch (const std::exception&) {
    return false;
  }
}

std::vector<store::DefeatReward> Sessions::defeat_rewards(
    std::span<const world::MobDefeat> defeats) {
  std::vector<store::DefeatReward> rewards;
  rewards.reserve(defeats.size());
  for (const auto& defeat : defeats) {
    const auto identity = known_accounts_.find(defeat.account);
    if (identity == known_accounts_.end()) {
      continue;
    }
    rewards.push_back({identity->second, defeat.key, world::client_mob(defeat.kind),
                       static_cast<std::uint8_t>(world::client_rarity(defeat.rarity)),
                       defeat.experience});
  }
  return rewards;
}

void Sessions::refresh_levels(std::span<const world::MobDefeat> defeats) {
  if (rift_mode()) return;
  std::set<core::AccountId> recipients;
  for (const auto& defeat : defeats) {
    if (known_accounts_.contains(defeat.account)) recipients.insert(defeat.account);
  }
  for (const auto account : recipients) {
    const auto& identity = known_accounts_.at(account);
    const auto found = by_identity_.find(identity);
    const auto state = found == by_identity_.end() ? nullptr : found->second.lock();
    if (!state || !state->world || state->account != account) {
      continue;
    }
    const auto level = world::level_from_experience(rewards_.experience(identity));
    if (router_) {
      router_->enqueue_level(account, level);
    } else {
      state->world->enqueue_level(account, level);
    }
  }
}

}  // namespace florr::app
