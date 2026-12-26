#include "world/world_snapshot.hpp"

#include <bit>
#include <cmath>

namespace florr::world {

WorldSnapshot::WorldSnapshot(const WorldInstance& world, std::uint64_t event_floor,
                             std::optional<SnapshotSelection> selection, const TickTasks& tasks)
    : map_(world.map_resource()), id_(world.id()), tick_(world.tick()),
      revision_(world.map_revision()), cursor_(world.event_cursor()), elapsed_(world.elapsed()),
      changing_(world.pyramid_changing()), selected_(selection.has_value()), grid_(map_->bounds()) {
  world.prepare_visibility();
  hel_scoreboard_ = world.hel_scoreboard();
  slots_.resize(world.profiles_.slot_count());
  if (selection) {
    // An observer's previous handles can name a retired generation. Mark
    // only live IDs, then capture the union in deterministic slot order.
    std::size_t count{};
    for (const auto id : selection->render) {
      if (id.slot < slots_.size() && slots_[id.slot]) continue;
      if (!world.store_.find(id)) continue;
      if (id.slot >= slots_.size()) slots_.resize(id.slot + 1);
      slots_[id.slot] = 1;
      ++count;
    }
    entities_.reserve(count);
    for (auto& interest : selection->interests) {
      interests_.emplace(interest.account, std::move(interest));
    }
  } else {
    entities_.reserve(world.store_.size());
  }
  const auto capture = [&](const sim::Body& body) {
    Entity value;
    value.body = body;
    // Selected snapshots already own each observer's complete AOI.
    if (!selected_) {
      if (const auto* profile = world.profile(body.id)) {
        value.display_radius = profile->display_radius;
        value.segment = profile->segment || profile->mob == Mob::leech;
        if (const auto* brain = world.mob_brains_.find(body.id)) {
          value.leader = brain->attached.valid() ? brain->attached : brain->leader;
        }
        if (profile->projectile_attached ||
            (profile->kind == EntityKind::petal && profile->petal == Petal::cog)) {
          value.attachment = profile->projectile_source;
        }
        if (profile->kind == EntityKind::petal || profile->kind == EntityKind::projectile) {
          if (const auto* owner = world.players_.find_life(profile->owner_life)) {
            value.owner = owner->body;
          } else if (const auto* source = world.profile(profile->projectile_source);
                     source && source->kind == EntityKind::npc) {
            value.owner = profile->projectile_source;
          }
        }
        grid_.insert(body.id.slot, core::aabb_around(body.position, value.display_radius));
      }
    }
    if (body.id.slot >= slots_.size()) slots_.resize(body.id.slot + 1);
    slots_[body.id.slot] = static_cast<std::uint32_t>(entities_.size() + 1);
    entities_.push_back(std::move(value));
  };
  if (selection) {
    for (std::size_t slot = 1; slot < slots_.size(); ++slot) {
      if (slots_[slot]) capture(*world.store_.find_slot(slot));
    }
  } else world.store_.for_each(capture);
  // Allocate and fill the large view payloads on their workers. Each block
  // owns a disjoint entity range; no second copy or concurrent vector growth.
  views_.resize((entities_.size() + block_size - 1) / block_size);
  tasks.for_each(views_.size(), 1, [&](std::size_t block) {
    const auto begin = block * block_size;
    const auto end = std::min(begin + block_size, entities_.size());
    ViewBlock result;
    result.values.reserve(end - begin);
    for (auto i = begin; i < end; ++i) {
      auto& value = entities_[i];
      if (auto view = world.view(value.body.id)) {
        value.illuminated = world.pyramid_illuminated(value.body.position, view->radius);
        value.view = static_cast<std::uint32_t>(begin + result.values.size() + 1);
        result.name_bytes += result.values.emplace_back(std::move(*view)).name.capacity();
      }
    }
    views_[block] = std::move(result);
  });
  for (const auto& block : views_) view_count_ += block.values.size();
  const auto capture_player = [&](const sim::PlayerRecord& record) {
    const auto account = record.account;
    auto& value = players_.try_emplace(account).first->second;
    value.record = record;
    value.stats = world.player_stats(record.life);
    value.effects = world.talent_stats(account);
    if (const auto found = world.talents_.find(account); found != world.talents_.end()) {
      value.talents = found->second.nodes;
    }
    if (const auto* equipped = world.loadout(account)) value.loadout = *equipped;
    value.slots = world.petal_slot_status(record.life);
    value.npc = world.nearby_npc(account);
    if (const auto* death = world.profile(record.body)) {
      value.death.emplace();
      value.death->poison_death = death->poison_death;
      value.death->killer_mob = death->killer_mob;
    }
    value.pyramid_map = world.pyramid_has_map(account);
    if (record.life.valid()) lives_.emplace(record.life, account);
  };
  if (selected_) {
    world.players_.for_each_present(capture_player);
  } else {
    for (const auto& [account, record] : world.players_.records()) capture_player(record);
  }
  events_.insert(events_.end(), world.events_after(event_floor), world.events().end());
}

const WorldSnapshot::Entity* WorldSnapshot::entity(core::EntityId id) const {
  if (id.slot >= slots_.size() || !slots_[id.slot]) return nullptr;
  const auto& value = entities_[slots_[id.slot] - 1];
  return value.body.id == id ? &value : nullptr;
}
const WorldEntityView* WorldSnapshot::find_view(core::EntityId id) const {
  const auto* value = entity(id);
  if (!value || !value->view) return nullptr;
  const auto index = value->view - 1;
  return &views_[index / block_size].values[index % block_size];
}
const sim::Body* WorldSnapshot::find_body(core::EntityId id) const {
  const auto* value = entity(id);
  return value ? &value->body : nullptr;
}
const WorldSnapshot::Player* WorldSnapshot::player(core::AccountId id) const {
  const auto found = players_.find(id);
  return found == players_.end() ? nullptr : &found->second;
}
const WorldSnapshot::Player* WorldSnapshot::player(core::LifeId id) const {
  const auto found = lives_.find(id);
  return found == lives_.end() ? nullptr : player(found->second);
}
const sim::PlayerRecord* WorldSnapshot::find_account(core::AccountId id) const {
  const auto* value = player(id);
  return value ? &value->record : nullptr;
}
const sim::PlayerRecord* WorldSnapshot::find_life(core::LifeId id) const {
  const auto* value = player(id);
  return value ? &value->record : nullptr;
}
bool WorldSnapshot::illuminated(core::EntityId id) const {
  const auto* value = entity(id);
  return value && value->illuminated;
}

std::vector<core::EntityId> WorldSnapshot::interest_ids(core::Vec2 center,
                                                       core::Vec2 half_extents) const {
  if (selected_) throw std::logic_error("Selected snapshots require an observer AOI");
  const core::Aabb bounds{center.x - half_extents.x, center.y - half_extents.y,
                          center.x + half_extents.x, center.y + half_extents.y};
  std::vector<std::uint64_t> selected((slots_.size() + 63) / 64);
  const auto select = [&](core::EntityId id) {
    if (!entity(id)) return false;
    auto& word = selected[id.slot / 64];
    const auto bit = std::uint64_t{1} << (id.slot % 64);
    const bool fresh = !(word & bit);
    word |= bit;
    return fresh;
  };
  std::vector<core::EntityId> walked;
  grid_.for_each(bounds, [&](std::size_t slot) {
    const auto& value = entities_[slots_[slot] - 1];
    const auto offset = value.body.position - center;
    const core::Vec2 gap{std::max(0.0, std::abs(offset.x) - half_extents.x),
                         std::max(0.0, std::abs(offset.y) - half_extents.y)};
    if (gap.squared_length() > value.display_radius * value.display_radius) return;
    select(value.body.id);
    if (value.segment) {
      auto segment = value.body.id;
      while (std::ranges::find(walked, segment) == walked.end()) {
        walked.push_back(segment);
        const auto* part = entity(segment);
        if (!part || !entity(part->leader)) break;
        segment = part->leader;
        select(segment);
      }
    }
    select(value.attachment);
    select(value.owner);
  });
  std::vector<core::EntityId> result;
  for (std::size_t i = 0; i < selected.size(); ++i) {
    for (auto word = selected[i]; word; word &= word - 1) {
      const auto slot = i * 64 + static_cast<std::size_t>(std::countr_zero(word));
      result.push_back(entities_[slots_[slot] - 1].body.id);
    }
  }
  return result;
}

std::vector<core::EntityId> WorldSnapshot::observer_interest(core::AccountId account,
    core::Vec2 center, core::Vec2 half_extents) const {
  if (!selected_) return interest_ids(center, half_extents);
  const auto found = interests_.find(account);
  if (found == interests_.end() || found->second.center.x != center.x ||
      found->second.center.y != center.y || found->second.half_extents.x != half_extents.x ||
      found->second.half_extents.y != half_extents.y) {
    throw std::logic_error("Publication observer changed after freezing");
  }
  return found->second.ids;
}

std::size_t WorldSnapshot::owned_bytes() const {
  // Excludes allocator headers and shared immutable map and talent resources.
  std::size_t bytes = sizeof(*this) + entities_.capacity() * sizeof(Entity) +
                      views_.capacity() * sizeof(ViewBlock) +
                      slots_.capacity() * sizeof(std::uint32_t) +
                      players_.size() * (sizeof(Player) + 4 * sizeof(void*)) +
                      lives_.size() * (sizeof(core::LifeId) + sizeof(core::AccountId) +
                                       4 * sizeof(void*)) +
                      events_.size() * sizeof(WorldEvent);
  for (const auto& block : views_) {
    bytes += block.values.capacity() * sizeof(WorldEntityView) + block.name_bytes;
  }
  bytes += hel_scoreboard_.leaders.capacity() * sizeof(HelScoreEntry);
  for (const auto& leader : hel_scoreboard_.leaders) bytes += leader.name.capacity();
  for (const auto& event : events_) bytes += world_event_owned_bytes(event);
  for (const auto& [account, interest] : interests_) {
    (void)account;
    bytes += sizeof(interest) + 4 * sizeof(void*) + interest.ids.capacity() * sizeof(core::EntityId);
  }
  return bytes + grid_.owned_bytes();
}

std::deque<WorldEvent>::const_iterator WorldRead::events_after(std::uint64_t cursor) const {
  const auto& values = events();
  return std::upper_bound(values.begin(), values.end(), cursor,
                           [](auto sequence, const auto& event) { return sequence < event.sequence; });
}
std::optional<WorldEntityView> WorldRead::view(core::EntityId id) const {
  if (!frozen_) return live_->view(id);
  const auto* value = frozen_->find_view(id);
  return value ? std::optional(*value) : std::nullopt;
}
const Loadout* WorldRead::loadout(core::AccountId account) const {
  if (!frozen_) return live_->loadout(account);
  const auto* value = frozen_->player(account);
  return value && value->loadout ? &*value->loadout : nullptr;
}
const TalentSet& WorldRead::player_talents(core::AccountId account) const {
  if (!frozen_) return live_->player_talents(account);
  static const TalentSet empty;
  const auto* value = frozen_->player(account);
  return value && value->talents ? *value->talents : empty;
}
TalentEffects WorldRead::talent_stats(core::AccountId account) const {
  if (!frozen_) return live_->talent_stats(account);
  const auto* value = frozen_->player(account);
  return value ? value->effects : TalentEffects{};
}
PlayerStats WorldRead::player_stats(core::LifeId life) const {
  if (!frozen_) return live_->player_stats(life);
  const auto* value = frozen_->player(life);
  return value ? value->stats : PlayerStats{};
}
bool WorldRead::pyramid_has_map(core::AccountId account) const {
  if (!frozen_) return live_->pyramid_has_map(account);
  const auto* value = frozen_->player(account);
  return value && value->pyramid_map;
}
std::array<PetalSlotStatus, active_loadout_slots> WorldRead::petal_slot_status(core::LifeId life) const {
  if (!frozen_) return live_->petal_slot_status(life);
  const auto* value = frozen_->player(life);
  return value ? value->slots : std::array<PetalSlotStatus, active_loadout_slots>{};
}
std::optional<WorldEntityView> WorldRead::nearby_npc(core::AccountId account) const {
  if (!frozen_) return live_->nearby_npc(account);
  const auto* value = frozen_->player(account);
  return value ? value->npc : std::nullopt;
}
const EntityProfile* WorldRead::profile(core::EntityId id) const {
  if (!frozen_) return live_->profile(id);
  const auto* body = frozen_->find_body(id);
  const auto* value = body ? frozen_->player(body->life) : nullptr;
  return value && value->record.body == id && value->death ? &*value->death : nullptr;
}

}  // namespace florr::world
