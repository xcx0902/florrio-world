#pragma once

#include "entity_record.hpp"
#include "protocol.hpp"
#include "protocol_limits.hpp"
#include "writer.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace florr::wire {

struct EquippedPetal {
  std::uint32_t type{};
  std::uint8_t rarity{};
  bool operator==(const EquippedPetal&) const = default;
};
using Equipment = std::array<EquippedPetal, protocol::profile::equipment_slots>;
using TalentBits = std::array<std::uint8_t, protocol::profile::talent_bytes>;
using SlotPetals = std::array<std::uint32_t, 8>;

// f1554's talents field replaces flower-state bits at +32. Unlike account
// settings tag 1, this world field is exactly 14 raw bytes without a length.
// The original Loadout UI reads these bits to size the main/reserve slots.
inline std::vector<std::uint8_t> player_talents_delta(std::uint32_t handle,
                                                     const TalentBits& talents) {
  if (!handle) throw std::runtime_error("Invalid player talent handle");
  return SparseEntity(handle).bytes(protocol::entity_field::talents, talents).finish();
}

// f1554's equipment field updates the flower's twenty packed descriptors.
// Its nested sparse stream uses one-based indices and XOR-1 deltas,
// independently of the outer field stream. Zero type has no rarity byte.
inline std::vector<std::uint8_t> equipment_delta(std::uint32_t handle,
                                                 const Equipment& equipment,
                                                 std::optional<std::uint8_t> selected = std::nullopt) {
  if (!handle || (selected && *selected >= limits::maximum_loadout_slots))
    throw std::runtime_error("Invalid equipment handle or loadout index");
  auto entity = SparseEntity(handle);
  entity.field(protocol::entity_field::equipment, [&](Writer& writer) {
    for (const auto& item : equipment) {
      if (item.type > limits::maximum_item_type || item.rarity > limits::maximum_rarity) {
        throw std::runtime_error("Invalid equipment descriptor");
      }
      writer.varuint(1u ^ protocol::tags::xor_mask).varuint(item.type);
      if (item.type) writer.u8(item.rarity);
    }
    writer.varuint(protocol::tags::end);
  });
  // f1568 stores field15 at player+172. f3969 initializes the native preset
  // selector from that byte before rendering the followed flower's loadout.
  if (selected) entity.u8(protocol::entity_field::selected_loadout, *selected);
  return entity.finish();
}

// f2049 draws the health mask from slot_health and the rotating recharge fill
// from slot_recharge. A zero health byte is read as full.
inline std::vector<std::uint8_t> petal_slot_delta(std::uint32_t handle, std::uint8_t slot,
                                                std::uint8_t health, std::uint16_t recharge,
                                                bool disabled = false, bool locked = false) {
  if (!handle || slot >= limits::maximum_petal_slots) {
    throw std::runtime_error("Invalid petal slot projection");
  }
  // Native Loadout checks bit0 before moving/removing a slot; bit1 draws its cross.
  return SparseEntity(handle)
      .u8(protocol::entity_field::slot_index, slot)
      .u8(protocol::entity_field::slot_health, health)
      .varuint(protocol::entity_field::slot_recharge, recharge)
      .u8(protocol::entity_field::slot_flags, (locked ? 1 : 0) | (disabled ? 2 : 0)).finish();
}

// Live icons resolves these handles against the viewer's petal entities.
// Omitted copies keep their previous links, so a broken copy needs an explicit zero.
inline std::vector<std::uint8_t> petal_slot_links_delta(std::uint32_t handle,
                                                      const SlotPetals& previous,
                                                      const SlotPetals& current) {
  return SparseEntity(handle).field(protocol::entity_field::slot_petals, [&](Writer& writer) {
    std::uint32_t last{};
    for (std::uint32_t i = 0; i < current.size(); ++i) {
      if (current[i] == previous[i]) continue;
      writer.varuint((i + 1 - last) ^ protocol::tags::xor_mask).u32(current[i]);
      last = i + 1;
    }
    writer.varuint(protocol::tags::end);
  }).finish();
}

// f1554's slot_counter stores a varuint in the slot state. f2049
// hides zero and otherwise draws value-1 above the petal. The SwitchMap-
// MoveAlongBorder-PetalRoot-SaveLoadout recording seq6993 sends 3 for 2 layers.
inline std::vector<std::uint8_t> petal_slot_counter_delta(
    std::uint32_t handle, std::optional<std::uint32_t> counter) {
  if (!handle || counter == std::numeric_limits<std::uint32_t>::max()) {
    throw std::runtime_error("Invalid petal slot counter projection");
  }
  return SparseEntity(handle)
      .varuint(protocol::entity_field::slot_counter, counter ? *counter + 1 : 0).finish();
}

}  // namespace florr::wire
