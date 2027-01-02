#include "net/home_world.hpp"

#include "net/wire/protocol.hpp"

#include <algorithm>
#include <bit>
#include <functional>
#include <limits>

namespace florr::client::net {
namespace {

namespace protocol = ::florr::wire::protocol;
namespace component = protocol::entity_component;
namespace field = protocol::entity_field;
namespace header = protocol::entity_header;

constexpr std::uint32_t entity_slot_mask = (1u << 15) - 1;
constexpr std::uint32_t scene_flags_component = 1;
constexpr std::uint32_t shop_component = 9;
constexpr std::uint32_t time_component = 25;
constexpr std::uint32_t linked_references_component = 27;
constexpr std::uint32_t transform_map_field = 31;
constexpr std::uint32_t linked_parent_field = 100;
constexpr std::uint32_t linked_second_field = 101;
constexpr std::uint32_t supported_header =
    header::full | header::arriving | header::skip_component_list |
    header::component_bitmask;

double read_normalized_float64(PacketReader& reader) noexcept {
  const auto value = reader.read_float64();
  const auto exponent =
      (std::bit_cast<std::uint64_t>(value) >> 52) & 2047u;
  return exponent == 0 || exponent == 2047 ? 0.0 : value;
}

HomeWorldSnapshotStatus view_status(WorldViewDecodeStatus status) noexcept {
  switch (status) {
    case WorldViewDecodeStatus::complete:
      return HomeWorldSnapshotStatus::complete;
    case WorldViewDecodeStatus::unknown_field:
      return HomeWorldSnapshotStatus::unknown_field;
    case WorldViewDecodeStatus::reference_limit:
      return HomeWorldSnapshotStatus::reference_limit;
    case WorldViewDecodeStatus::invalid_reference_index:
      return HomeWorldSnapshotStatus::invalid_reference_index;
  }
  return HomeWorldSnapshotStatus::unknown_field;
}

}  // namespace

void HomeWorld::reset(std::uint32_t epoch) noexcept {
  for (const auto handle : view_handles_) view_observer_.remove(handle);
  for (const auto& [slot, entity] : entities_) {
    if (entity.transform) transform_observer_.remove(entity.handle);
    if (entity.region) region_observer_.remove(entity.handle);
  }
  entities_.clear();
  reference_targets_.clear();
  referencing_.clear();
  view_handles_.clear();
  shop_ = {};
  time_ = {};
  shop_owner_.reset();
  time_owner_.reset();
  epoch_ = epoch;
  tick_ = 0;
  maximum_tick_ = 0;
  acknowledgment_ = 0;
  entity_counts_ = {};
}

HomeWorldEntityCounts HomeWorld::debug_entity_counts() const noexcept {
  auto result = entity_counts_;
  result.total = entities_.size();
  for (const auto& [handle, references] : referencing_)
    if (!resolve(handle)) ++result.unknown;
  return result;
}

const HomeWorldEntity* HomeWorld::resolve(std::uint32_t handle) const noexcept {
  const auto entry =
      entities_.find(static_cast<std::uint16_t>(handle & entity_slot_mask));
  return entry != entities_.end() && entry->second.handle == handle
             ? &entry->second
             : nullptr;
}

const WorldViewState* HomeWorld::first_view() const noexcept {
  if (view_handles_.empty()) return nullptr;
  const auto* entity = resolve(view_handles_.front());
  return entity && entity->view ? &*entity->view : nullptr;
}

std::optional<std::uint32_t> HomeWorld::first_view_handle() const noexcept {
  if (view_handles_.empty()) return std::nullopt;
  return view_handles_.front();
}

void HomeWorld::erase(std::uint32_t handle) noexcept {
  const auto entry =
      entities_.find(static_cast<std::uint16_t>(handle & entity_slot_mask));
  if (entry == entities_.end() || entry->second.handle != handle) return;
  detach_references(handle);
  if (entry->second.transform) transform_observer_.remove(handle);
  if (entry->second.region) region_observer_.remove(handle);
  refresh_references(handle, false);
  const auto index = entry->second.view_pool_index;
  if (index) {
    view_observer_.remove(handle);
    const auto moved = view_handles_.back();
    view_handles_[*index] = moved;
    view_handles_.pop_back();
    if (*index < view_handles_.size()) {
      entities_.at(static_cast<std::uint16_t>(moved & entity_slot_mask))
          .view_pool_index = *index;
    }
  }
  if (shop_owner_ == handle) {
    shop_owner_.reset();
  }
  if (time_owner_ == handle) {
    time_owner_.reset();
  }
  entities_.erase(entry);
}

std::uint32_t& HomeWorld::ReferenceTargets::at(
    ReferenceLocation location) noexcept {
  switch (location.kind) {
    case ReferenceKind::transform_map: return transform_map;
    case ReferenceKind::linked_parent: return linked_parent;
    case ReferenceKind::linked_second: return linked_second;
    case ReferenceKind::view_follow: return view_follow;
    case ReferenceKind::view_entry: return view_entries[location.index];
  }
  __builtin_trap();
}

std::uint32_t& HomeWorld::reference_value(
    HomeWorldEntity& entity, ReferenceLocation location) noexcept {
  switch (location.kind) {
    case ReferenceKind::transform_map: return entity.transform->map_handle;
    case ReferenceKind::linked_parent:
      return entity.linked_references->parent_handle;
    case ReferenceKind::linked_second:
      return entity.linked_references->second_handle;
    case ReferenceKind::view_follow: return entity.view->follow_handle;
    case ReferenceKind::view_entry:
      return entity.view->referenced_entities[location.index];
  }
  __builtin_trap();
}

void HomeWorld::detach_references(std::uint32_t owner) noexcept {
  const auto found = reference_targets_.find(owner);
  if (found == reference_targets_.end()) return;
  for (const auto kind : {ReferenceKind::transform_map,
                          ReferenceKind::linked_parent,
                          ReferenceKind::linked_second,
                          ReferenceKind::view_follow}) {
    const ReferenceLocation location{owner, kind};
    detach_reference(found->second.at(location), location);
  }
  for (std::size_t index = 0; index < found->second.view_entries.size(); ++index) {
    detach_reference(found->second.view_entries[index],
                     {owner, ReferenceKind::view_entry, index});
  }
  reference_targets_.erase(found);
}

std::size_t HomeWorld::ReferenceHash::operator()(
    const ReferenceLocation& location) const noexcept {
  const auto owner = std::hash<std::uint32_t>{}(location.owner);
  const auto kind = static_cast<std::size_t>(location.kind);
  const auto index = std::hash<std::size_t>{}(location.index);
  const auto field = kind ^ (index + 0x9e3779b9u + (kind << 6) + (kind >> 2));
  return owner ^ (field + 0x9e3779b9u + (owner << 6) + (owner >> 2));
}

void HomeWorld::detach_reference(
    std::uint32_t target, ReferenceLocation location) noexcept {
  if (!target) return;
  const auto found = referencing_.find(target);
  if (found == referencing_.end()) return;
  found->second.erase(location);
  if (found->second.empty()) referencing_.erase(found);
}

std::uint32_t HomeWorld::assign_reference(
    ReferenceLocation location, std::uint32_t target) {
  if (target <= entity_slot_mask) target = 0;
  auto& previous = reference_targets_.at(location.owner).at(location);
  if (previous != target) {
    detach_reference(previous, location);
    previous = target;
    if (target) referencing_[target].insert(location);
  }
  return resolve(target) ? target : 0;
}

void HomeWorld::resize_view_references(
    std::uint32_t owner, std::size_t count) {
  auto& entries = reference_targets_.at(owner).view_entries;
  for (std::size_t index = count; index < entries.size(); ++index) {
    detach_reference(entries[index], {owner, ReferenceKind::view_entry, index});
  }
  entries.resize(count);
}

void HomeWorld::refresh_references(
    std::uint32_t target, bool live) noexcept {
  const auto found = referencing_.find(target);
  if (found == referencing_.end()) return;
  for (const auto& location : found->second) {
    auto& entity = entities_.at(static_cast<std::uint16_t>(
        location.owner & entity_slot_mask));
    set_reference_value(entity, location, live ? target : 0);
  }
}

void HomeWorld::set_reference_value(
    HomeWorldEntity& entity, ReferenceLocation location,
    std::uint32_t target) noexcept {
  reference_value(entity, location) = target;
  if (location.kind == ReferenceKind::linked_parent && entity.transform)
    transform_observer_.parent(entity.handle, target);
}

WorldViewReferenceObserver HomeWorld::reference_observer(
    EntityDecodeContext& context) noexcept {
  return {
      &context,
      [](void* raw, std::optional<std::size_t> index,
         std::uint32_t target) noexcept {
        auto& context = *static_cast<EntityDecodeContext*>(raw);
        return context.world.assign_reference(
            {context.owner,
             index ? ReferenceKind::view_entry : ReferenceKind::view_follow,
             index.value_or(0)}, target);
      },
      [](void* raw, std::size_t count) noexcept {
        auto& context = *static_cast<EntityDecodeContext*>(raw);
        context.world.resize_view_references(context.owner, count);
      }};
}

WorldViewObserver HomeWorld::update_observer(
    EntityDecodeContext& context) noexcept {
  return {
      &context,
      [](void* raw, WorldViewField field, const WorldViewState& state,
         WorldViewUpdateMode mode) noexcept {
        auto& context = *static_cast<EntityDecodeContext*>(raw);
        context.world.view_observer_.update(context.owner, field, state, mode);
      }};
}

WorldTransformObserver HomeWorld::transform_observer(
    EntityDecodeContext& context) noexcept {
  WorldTransformObserver observer{};
  observer.context = &context;
  observer.on_change =
      [](void* raw, WorldTransformField field,
         const WorldTransformState& state) noexcept {
        auto& context = *static_cast<EntityDecodeContext*>(raw);
        context.world.transform_observer_.change(
            context.owner, field, state);
      };
  return observer;
}

HomeWorldSnapshotStatus HomeWorld::ensure_component(
    HomeWorldEntity& entity, std::uint32_t id) {
  switch (id) {
    case scene_flags_component:
      if (!entity.scene_flags) entity.scene_flags.emplace();
      break;
    case component::radius:
      if (!entity.radius) entity.radius.emplace();
      break;
    case component::transform:
      if (!entity.transform) {
        entity.transform.emplace();
        reference_targets_.try_emplace(entity.handle);
        transform_observer_.install(entity.handle, entity.linked_references
            ? entity.linked_references->parent_handle : 0);
      }
      break;
    case shop_component:
      if (!entity.has_shop) {
        if (shop_owner_ && *shop_owner_ != entity.handle) {
          return HomeWorldSnapshotStatus::unsupported_component_owner;
        }
        shop_ = {};
        shop_owner_ = entity.handle;
        entity.has_shop = true;
      }
      break;
    case time_component:
      if (!entity.has_time) {
        if (time_owner_ && *time_owner_ != entity.handle) {
          return HomeWorldSnapshotStatus::unsupported_component_owner;
        }
        time_ = {};
        time_owner_ = entity.handle;
        entity.has_time = true;
      }
      break;
    case component::region:
      if (!entity.region) {
        entity.region.emplace();
        region_observer_.install(entity.handle);
      }
      break;
    case component::view:
      if (!entity.view) {
        entity.view.emplace();
        reference_targets_.try_emplace(entity.handle);
        entity.view_pool_index = view_handles_.size();
        view_handles_.push_back(entity.handle);
      }
      break;
    case linked_references_component:
      if (!entity.linked_references) {
        entity.linked_references.emplace();
        reference_targets_.try_emplace(entity.handle);
      }
      break;
    default:
      return HomeWorldSnapshotStatus::unknown_component;
  }
  return HomeWorldSnapshotStatus::complete;
}

HomeWorldSnapshotResult HomeWorld::read_full(
    PacketReader& reader, HomeWorldEntity& entity) {
  if (entity.scene_flags) {
    entity.scene_flags->first = reader.read_byte();
    entity.scene_flags->second = reader.read_byte();
    entity.scene_flags->third = reader.read_byte();
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
  }
  if (entity.radius) {
    entity.radius->flags = reader.read_byte();
    entity.radius->value = reader.read_finite_float32();
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
  }
  if (entity.transform) {
    auto& transform = *entity.transform;
    EntityDecodeContext context{*this, entity.handle};
    const auto observer = transform_observer(context);
    (void)decode_transform_field(reader, transform.position, field::position_x,
                                observer);
    (void)decode_transform_field(reader, transform.position, field::position_y,
                                observer);
    transform.map_handle = assign_reference(
        {entity.handle, ReferenceKind::transform_map}, reader.read_entity_handle());
    (void)decode_transform_field(reader, transform.position, field::angle,
                                observer);
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
  }
  if (entity.has_shop) {
    return {HomeWorldSnapshotStatus::unsupported_full_component, entity.handle,
            shop_component};
  }
  if (entity.region) {
    auto& region = *entity.region;
    region.map_handle = reader.read_entity_handle();
    region.resource_kind =
        static_cast<std::uint16_t>(reader.read_varuint32());
    region.seed = reader.read_varuint32();
    region.flags = reader.read_byte();
    region_observer_.change(entity.handle, region.map_handle,
                            region.resource_kind, region.seed);
    if (reader.failed()) {
      return {HomeWorldSnapshotStatus::malformed, entity.handle,
              component::region};
    }
  }
  if (entity.view) {
    EntityDecodeContext context{*this, entity.handle};
    const auto decoded = decode_view_full(
        reader, *entity.view, update_observer(context), reference_observer(context));
    if (!decoded.complete()) {
      return {view_status(decoded.status), entity.handle, component::view,
              decoded.field};
    }
  }
  if (entity.has_time) {
    return {HomeWorldSnapshotStatus::unsupported_full_component, entity.handle,
            time_component};
  }
  if (entity.linked_references) {
    auto& linked = *entity.linked_references;
    const ReferenceLocation parent{entity.handle, ReferenceKind::linked_parent};
    set_reference_value(entity, parent,
        assign_reference(parent, reader.read_entity_handle()));
    linked.second_handle = assign_reference(
        {entity.handle, ReferenceKind::linked_second}, reader.read_entity_handle());
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
  }
  return {};
}

HomeWorldSnapshotResult HomeWorld::read_sparse(
    PacketReader& reader, HomeWorldEntity& entity) {
  std::uint32_t id = 0;
  for (;;) {
    const auto delta = reader.read_sparse_delta();
    if (!delta) return {};
    id += delta;
    std::uint32_t owner{};
    switch (id) {
      case 1:
      case 2:
      case 3:
        owner = scene_flags_component;
        break;
      case field::radius:
        owner = component::radius;
        break;
      case field::position_x:
      case field::position_y:
      case transform_map_field:
      case field::angle:
        owner = component::transform;
        break;
      case field::shop_offers:
      case field::shop_next_rotation:
        owner = shop_component;
        break;
      case field::unix_seconds:
      case field::monotonic_milliseconds:
        owner = time_component;
        break;
      case field::map_resource:
        owner = component::region;
        break;
      case field::view_follow:
      case field::death_source:
      case field::squad_invite:
      case field::camera_x:
      case 48:
      case field::guild_invite:
      case field::camera_y:
      case field::view_zoom:
      case field::view_flags:
        owner = component::view;
        break;
      case linked_parent_field:
      case linked_second_field:
        owner = linked_references_component;
        break;
      default:
        return {HomeWorldSnapshotStatus::unknown_field, entity.handle, 0, id};
    }
    const auto installed = ensure_component(entity, owner);
    if (installed != HomeWorldSnapshotStatus::complete) {
      return {installed, entity.handle, owner, id};
    }
    switch (owner) {
      case scene_flags_component:
        switch (id) {
          case 1:
            entity.scene_flags->first = reader.read_byte();
            break;
          case 2:
            entity.scene_flags->second = reader.read_byte();
            break;
          case 3:
            entity.scene_flags->third = reader.read_byte();
            break;
        }
        break;
      case component::radius:
        entity.radius->value = reader.read_finite_float32();
        break;
      case component::transform:
        if (id == transform_map_field) {
          entity.transform->map_handle = assign_reference(
              {entity.handle, ReferenceKind::transform_map},
              reader.read_entity_handle());
        } else {
          EntityDecodeContext context{*this, entity.handle};
          (void)decode_transform_field(reader, entity.transform->position, id,
                                      transform_observer(context));
        }
        break;
      case shop_component:
        switch (id) {
          case field::shop_offers:
            for (auto& offer : shop_.offers) {
              offer.descriptor = reader.read_petal_pair();
              offer.discount =
                  static_cast<std::uint8_t>(reader.read_varuint32());
            }
            break;
          case field::shop_next_rotation:
            shop_.next_rotation = read_normalized_float64(reader);
            break;
        }
        break;
      case time_component:
        if (id == field::unix_seconds) {
          time_.unix_seconds = read_normalized_float64(reader);
        } else {
          time_.monotonic_milliseconds = read_normalized_float64(reader);
        }
        break;
      case component::region:
        entity.region->resource_kind =
            static_cast<std::uint16_t>(reader.read_varuint32());
        entity.region->seed = reader.read_varuint32();
        region_observer_.change(entity.handle, entity.region->map_handle,
                                entity.region->resource_kind,
                                entity.region->seed);
        break;
      case component::view: {
        EntityDecodeContext context{*this, entity.handle};
        const auto decoded = decode_view_field(
            reader, *entity.view, id, update_observer(context),
            reference_observer(context));
        if (!decoded.complete()) {
          return {view_status(decoded.status), entity.handle, owner,
                  decoded.field};
        }
        break;
      }
      case linked_references_component: {
        const ReferenceLocation location{
            entity.handle, id == linked_parent_field
                ? ReferenceKind::linked_parent : ReferenceKind::linked_second};
        set_reference_value(entity, location,
            assign_reference(location, reader.read_entity_handle()));
        break;
      }
    }
    if (reader.failed()) {
      return {HomeWorldSnapshotStatus::malformed, entity.handle, owner, id};
    }
  }
}

HomeWorldSnapshotResult HomeWorld::read_record(
    PacketReader& reader, HomeWorldEntity& entity, std::uint8_t flags) {
  if (flags & header::arriving) entity.arriving = true;
  if (flags & ~supported_header) {
    return {HomeWorldSnapshotStatus::unknown_header, entity.handle};
  }
  if (!(flags & header::skip_component_list)) {
    if (flags & header::component_bitmask) {
      const auto mask = reader.read_fixed_u32() & 0x3fffffffu;
      for (std::uint32_t id = 1; id <= 30; ++id) {
        if (!(mask & (1u << (id - 1)))) continue;
        const auto installed = ensure_component(entity, id);
        if (installed != HomeWorldSnapshotStatus::complete) {
          return {installed, entity.handle, id};
        }
      }
    } else {
      std::uint32_t id = 0;
      for (;;) {
        const auto delta = reader.read_sparse_delta();
        if (!delta) break;
        id += delta;
        const auto installed = ensure_component(entity, id);
        if (installed != HomeWorldSnapshotStatus::complete) {
          return {installed, entity.handle, id};
        }
      }
    }
  }
  if (reader.failed()) {
    return {HomeWorldSnapshotStatus::malformed, entity.handle};
  }
  return flags & header::full ? read_full(reader, entity)
                              : read_sparse(reader, entity);
}

HomeWorldSnapshotResult HomeWorld::read_entity_block(PacketReader& reader) {
  entity_counts_ = {};
  const auto deletion_count = reader.read_varuint32();
  (void)reader.read_byte();
  for (std::uint32_t index = 0; index < deletion_count; ++index) {
    const auto handle = reader.read_entity_handle();
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
    if (resolve(handle)) ++entity_counts_.deleted;
    erase(handle);
  }
  (void)reader.read_byte();
  for (;;) {
    const auto handle = reader.read_entity_handle();
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed};
    if (!handle) {
      return reader.remaining() ? HomeWorldSnapshotResult{
                                      HomeWorldSnapshotStatus::malformed}
                                : HomeWorldSnapshotResult{};
    }
    const auto flags =
        static_cast<std::uint8_t>(reader.read_byte() ^ header::xor_mask);
    if (reader.failed()) return {HomeWorldSnapshotStatus::malformed, handle};
    const auto slot =
        static_cast<std::uint16_t>(handle & entity_slot_mask);
    auto [entry, inserted] = entities_.try_emplace(slot);
    if (inserted) {
      ++entity_counts_.created;
      entry->second.handle = handle;
      refresh_references(handle, true);
    } else {
      ++entity_counts_.changed;
    }
    const auto decoded = read_record(reader, entry->second, flags);
    if (!decoded.complete()) return decoded;
  }
}

HomeWorldSnapshotResult HomeWorld::apply_snapshot(
    std::span<const std::byte> frame, HomeWorldSnapshotObserver observer) {
  PacketReader reader(frame);
  const auto finish = [&](HomeWorldSnapshotResult result,
                          const PacketReader& at,
                          std::uint32_t base = 0) {
    result.cursor = base + at.cursor();
    result.bit_cursor = at.bit_cursor();
    result.tick = tick_;
    result.acknowledgment = acknowledgment_;
    return result;
  };
  if (frame.size() > std::numeric_limits<std::uint32_t>::max()) {
    return finish({HomeWorldSnapshotStatus::malformed}, reader);
  }
  const auto opcode = reader.read_byte();
  if (reader.failed()) {
    return finish({HomeWorldSnapshotStatus::malformed}, reader);
  }
  if (opcode != protocol::transport::world_snapshot) {
    return finish({HomeWorldSnapshotStatus::unexpected_message}, reader);
  }
  const auto epoch = reader.read_varuint32();
  if (reader.failed()) {
    return finish({HomeWorldSnapshotStatus::malformed}, reader);
  }
  if (epoch != epoch_) {
    return finish({HomeWorldSnapshotStatus::epoch_mismatch}, reader);
  }
  const auto previous_maximum = maximum_tick_;
  tick_ = reader.read_varuint32();
  maximum_tick_ = std::max(maximum_tick_, tick_);
  acknowledgment_ = reader.read_varuint32();
  observer.header(tick_, acknowledgment_);
  const auto block_length = reader.read_varuint32();
  const auto block_start = reader.cursor();
  const auto bytes = reader.read_bytes(block_length);
  if (reader.failed()) {
    return finish({HomeWorldSnapshotStatus::malformed}, reader);
  }
  const bool apply = tick_ > previous_maximum;
  if (apply) {
    PacketReader block(bytes);
    auto decoded = read_entity_block(block);
    decoded.applied_entity_block = true;
    if (block.failed()) decoded.status = HomeWorldSnapshotStatus::malformed;
    if (!decoded.complete()) return finish(decoded, block, block_start);
  }
  (void)reader.read_bytes(protocol::transport::snapshot_trailer_bytes);
  const auto command_tick = reader.read_varuint32();
  if (reader.failed()) {
    return finish({HomeWorldSnapshotStatus::malformed}, reader);
  }
  if (command_tick) {
    HomeWorldSnapshotResult unsupported{
        HomeWorldSnapshotStatus::unsupported_command};
    unsupported.command_tick = command_tick;
    unsupported.applied_entity_block = apply;
    return finish(unsupported, reader);
  }
  (void)reader.read_bytes(2);
  const auto trailing = reader.read_varuint32();
  HomeWorldSnapshotResult result;
  result.applied_entity_block = apply;
  if (reader.failed() || trailing || reader.remaining()) {
    result.status = HomeWorldSnapshotStatus::malformed;
  }
  return finish(result, reader);
}

}  // namespace florr::client::net
