#pragma once

#include "projection.hpp"
#include "protocol.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace florr::wire {

// portal_color installs the native portal renderer and its rotating polygon
// layers. The Training Grounds recording uses white RGB.
inline std::vector<std::uint8_t> portal_appearance_delta(std::uint32_t handle) {
  if (!handle) {
    throw std::runtime_error("Invalid portal projection");
  }
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::portal_color ^ protocol::tags::xor_mask)
      .u8(255)
      .u8(255)
      .u8(255)
      .varuint(protocol::tags::end)
      .bytes;
}

inline std::vector<std::uint8_t> flower_flags_delta(std::uint32_t handle, std::uint32_t flags) {
  if (!handle) {
    throw std::runtime_error("Invalid flower flags projection");
  }
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::flower_flags ^ protocol::tags::xor_mask)
      .varuint(flags).varuint(protocol::tags::end).bytes;
}

// Sewers t3755203 and Battery t4055074 add bit32 to existing flags260.
// f636 owns the visible self-rotation; preserve equipment and face state.
inline std::vector<std::uint8_t> warp_spin_delta(std::uint32_t handle,
                                                std::uint32_t source_flags = 0) {
  return flower_flags_delta(handle, (source_flags & ~96u) | 32u);
}

// The tick after health0 clears bit32 while retaining the departure bit64.
inline std::vector<std::uint8_t> warp_departed_delta(std::uint32_t handle,
                                                    std::uint32_t source_flags = 0) {
  return flower_flags_delta(handle, (source_flags & ~96u) | 64u);
}

// The native warp commands close/open the circular iris and suppress the death
// UI during transition. Start accompanies source health0; end accompanies spawn.
inline std::vector<std::uint8_t> warp_transition_command(bool departing) {
  return Writer{}.varuint(departing ? protocol::server_command::warp_start :
                                     protocol::server_command::warp_end).bytes;
}

// Garden seq18621 contains three consecutive arcs. The original renderer draws
// its own white zigzag and fades it over 500 ms.
inline std::vector<std::uint8_t> lightning_arc_command(float x1, float y1, float x2, float y2) {
  if (!std::isfinite(x1) || !std::isfinite(y1) || !std::isfinite(x2) || !std::isfinite(y2)) {
    throw std::runtime_error("Invalid lightning arc projection");
  }
  return Writer{}.varuint(protocol::server_command::lightning_arc)
      .f32(x1).f32(y1).f32(x2).f32(y2).bytes;
}

// Sewers t3755237 and Battery t4055110 retain bit32 for the first health0
// projection (flags260|96), before the following tick clears it. This retires
// a source-map image; the destination's life and health are unaffected.
inline std::vector<std::uint8_t> warp_departure_delta(std::uint32_t handle,
                                                     std::uint32_t source_flags = 0) {
  if (!handle) {
    throw std::runtime_error("Invalid warp departure projection");
  }
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::health ^ protocol::tags::xor_mask)
      .u8(0)
      .varuint((protocol::entity_field::flower_flags - protocol::entity_field::health) ^
               protocol::tags::xor_mask)
      .varuint((source_flags & ~96u) | 96u)
      .varuint((protocol::entity_field::render_layer - protocol::entity_field::flower_flags) ^
               protocol::tags::xor_mask)
      .u8(6)
      .varuint((protocol::entity_field::render_flags - protocol::entity_field::render_layer) ^
               protocol::tags::xor_mask)
      .u8(1)
      .varuint(protocol::tags::end)
      .bytes;
}

// Geometry and renderer state are independent. Unlike basic_appearance_delta,
// this does not install flower state.
inline std::vector<std::uint8_t> entity_style_delta(std::uint32_t handle,
                                                    const std::string& name = {},
                                                    std::uint8_t render_layer = 0) {
  if (!handle || name.size() > 96) {
    throw std::runtime_error("Invalid entity style projection");
  }
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::render_layer ^ protocol::tags::xor_mask)
      .u8(render_layer)
      .varuint((protocol::entity_field::render_flags - protocol::entity_field::render_layer) ^
               protocol::tags::xor_mask)
      .u8(0)
      .varuint((protocol::entity_field::name - protocol::entity_field::render_flags) ^
               protocol::tags::xor_mask)
      .cstring(name)
      .varuint((protocol::entity_field::name_metadata - protocol::entity_field::name) ^
               protocol::tags::xor_mask)
      .cstring("")
      .varuint(protocol::tags::end)
      .bytes;
}

// petal_owner links a petal to its flower independently of its transform.
// The renderer uses this link and layers 15/16 to sort the followed player's petals
// above other flowers and immediately below the followed flower.
inline std::vector<std::uint8_t> petal_owner_delta(std::uint32_t handle,
                                                   std::uint32_t owner_handle) {
  if (!handle || !owner_handle) {
    throw std::runtime_error("Invalid petal owner projection");
  }
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::petal_owner ^ protocol::tags::xor_mask)
      .u32(owner_handle).varuint(protocol::tags::end).bytes;
}

// Current f1434 field44 links an entity's local transform to a carrier. Sewers
// uses the same component for Silverfish's Garbage and attached mob shots.
inline std::vector<std::uint8_t> entity_attachment_delta(std::uint32_t handle,
                                                         std::uint32_t source_handle) {
  if (!handle || handle == source_handle) throw std::runtime_error("Invalid entity attachment");
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::attached_source ^ protocol::tags::xor_mask)
      .u32(source_handle).varuint(protocol::tags::end).bytes;
}

// f1434 stores health/shield as normalized bytes. The original death/Continue
// UI tests health == 0.
// The client consumes normalized health/shield bytes, not absolute values.
inline std::vector<std::uint8_t> health_delta(std::uint32_t handle, double health,
                                              double max_health,
                                              std::uint8_t flags = 0, double shield = 0) {
  if (!handle || !std::isfinite(health) || !std::isfinite(max_health) || max_health <= 0 ||
      health < 0 || health > max_health || !std::isfinite(shield) || shield < 0) {
    throw std::runtime_error("Invalid health projection");
  }
  const auto fraction = std::clamp(health / max_health, 0.0, 1.0);
  const auto amount =
      static_cast<std::uint8_t>(health > 0 ? std::max(1.0, std::round(fraction * 255.0)) : 0.0);
  const auto shield_amount = static_cast<std::uint8_t>(
      std::clamp(std::round(shield / max_health * 255.0), 0.0, 255.0));
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::health ^ protocol::tags::xor_mask)
      .u8(amount)
      .varuint((protocol::entity_field::shield - protocol::entity_field::health) ^
               protocol::tags::xor_mask)
      .u8(shield_amount)
      .varuint((protocol::entity_field::health_flags - protocol::entity_field::shield) ^
               protocol::tags::xor_mask)
      .u8(flags)
      .varuint(protocol::tags::end)
      .bytes;
}

// The death UI reads death_source from view state. Variant 1 is a mob descriptor;
// an empty variant 0 string uses the localized fallback. Sewers seq64911 uses
// variant 2 / value 0 for Poison, consumed by the original f1963 enum parser.
inline std::vector<std::uint8_t> death_source_delta(std::uint32_t view_handle,
                                                   std::uint32_t mob = 0,
                                                   std::uint8_t rarity = 0,
                                                   bool poison = false) {
  if (!view_handle || mob > 84 || rarity >= 10) {
    throw std::runtime_error("Invalid death source projection");
  }
  auto writer = Writer{}.u32(view_handle).u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::death_source ^ protocol::tags::xor_mask);
  if (poison) {
    writer.varuint(2).varuint(0);
  } else if (mob) {
    writer.varuint(1).varuint(mob).u8(rarity);
  } else {
    writer.varuint(0).cstring("");
  }
  return writer.varuint(protocol::tags::end).bytes;
}

// render_flags bit 0 starts the native 150 ms
// disappearance animation; retain the entity until that animation completes.
inline std::vector<std::uint8_t> entity_render_flags_delta(std::uint32_t handle,
                                                         std::uint8_t flags) {
  if (!handle) {
    throw std::runtime_error("Invalid entity render flags projection");
  }
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::render_flags ^ protocol::tags::xor_mask)
      .u8(flags).varuint(protocol::tags::end).bytes;
}

inline std::vector<std::uint8_t> entity_layer_delta(std::uint32_t handle, std::uint8_t layer) {
  if (!handle) throw std::runtime_error("Invalid entity layer projection");
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::render_layer ^ protocol::tags::xor_mask)
      .u8(layer).varuint(protocol::tags::end).bytes;
}

// mob_state controls native mob animation, including Queen Ant's laying bit.
inline std::vector<std::uint8_t> mob_state_delta(std::uint32_t handle, std::uint8_t state) {
  if (!handle) throw std::runtime_error("Invalid mob state projection");
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::mob_state ^ protocol::tags::xor_mask)
      .u8(state).varuint(protocol::tags::end).bytes;
}

// f1434 full component bit23 and sparse field87 both populate entity+104.
// Leech/Centipede heads link to zero; each body links to the preceding segment.
inline std::vector<std::uint8_t> segment_leader_delta(std::uint32_t handle,
                                                    std::uint32_t leader_handle = 0) {
  if (!handle || handle == leader_handle)
    throw std::runtime_error("Invalid segment leader projection");
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::segment_leader ^ protocol::tags::xor_mask)
      .u32(leader_handle).varuint(protocol::tags::end).bytes;
}

// effect_flags is u16le. Masks 8/1 select underground/poison; mask32 is the
// native yellow Second Chance health bar (current f1238 -> f1456). Health
// field13 is stable throughout the recorded live flower and is not this state.
inline std::vector<std::uint8_t> entity_effect_flags_delta(std::uint32_t handle,
                                                         std::uint16_t flags) {
  if (!handle || flags > 1023) throw std::runtime_error("Invalid entity effect flags");
  auto writer = Writer{}.u32(handle).u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::effect_flags ^ protocol::tags::xor_mask);
  projection_u16(writer, flags);
  return writer.varuint(protocol::tags::end).bytes;
}

struct TalentStatusLabel {
  std::uint8_t talent{};
  std::uint8_t progress{};
  bool operator==(const TalentStatusLabel&) const = default;
};

// f1967 unpacks the top bit as the background style and doubles the lower
// seven bits into an 8-bit progress value (127 becomes 255). Sewers field54
// uses talent68 while Second Chance is active, then talent84 during cooldown.
inline std::optional<TalentStatusLabel> second_chance_status_label(
    double active_remaining, double active_duration,
    double cooldown_remaining, double cooldown_duration) {
  if (!std::isfinite(active_remaining) || !std::isfinite(active_duration) ||
      !std::isfinite(cooldown_remaining) || !std::isfinite(cooldown_duration) ||
      active_remaining < 0 || active_duration < 0 || cooldown_remaining < 0 ||
      cooldown_duration < 0 || (active_remaining > 0 && active_duration == 0) ||
      (cooldown_remaining > 0 && cooldown_duration == 0)) {
    throw std::runtime_error("Invalid Second Chance status");
  }
  const bool active = active_remaining > 0;
  if (!active && cooldown_remaining == 0) return std::nullopt;
  const double progress = active ? active_remaining / active_duration
                                 : cooldown_remaining / cooldown_duration;
  const auto fraction = static_cast<std::uint8_t>(
      std::floor(std::clamp(progress, 0.0, 1.0) * 255.0) / 2);
  return TalentStatusLabel{static_cast<std::uint8_t>(active ? 68 : 84),
      static_cast<std::uint8_t>(fraction | (active ? 0 : 128))};
}

// Native field54 is a sparse array of 16 optional status labels. Removing one
// entry leaves the other native statuses intact. Variant2 selects a talent icon;
// its final zigzag integer is zero for the recorded Second Chance labels.
inline std::vector<std::uint8_t> talent_status_delta(
    std::uint32_t handle, std::uint8_t index, std::optional<TalentStatusLabel> label) {
  if (!handle || index == 0 || index > 16) {
    throw std::runtime_error("Invalid native talent status label");
  }
  auto writer = Writer{}.u32(handle).u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::status_labels ^ protocol::tags::xor_mask)
      .varuint(index ^ protocol::tags::xor_mask).u8(label ? 1 : 0);
  if (label) {
    writer.varuint(2).varuint(label->talent).u8(label->progress).varuint(0);
  }
  return writer.varuint(protocol::tags::end).varuint(protocol::tags::end).bytes;
}

// Jungle/Ocean-2 recordings truncate normalized hit damage and allow amount0.
// The native client still flashes at its minimum strength when amount is zero.
inline std::vector<std::uint8_t> hit_flash_command(std::uint32_t handle,
                                                  double damage,
                                                  double max_health) {
  if (!handle || !std::isfinite(damage) || !std::isfinite(max_health) ||
      damage <= 0 || max_health <= 0) {
    throw std::runtime_error("Invalid hit flash projection");
  }
  const auto amount = static_cast<std::uint8_t>(
      std::clamp(std::floor(damage / max_health * 255.0), 0.0, 255.0));
  return Writer{}.varuint(protocol::server_command::hit_flash).u32(handle).u8(amount).bytes;
}

// combat_number reads a handle, text kind, and absolute f32 amount. The original
// client resolves the handle's transform when creating its floating text and
// merges repeated text of the same kind within 200 ms. Kind 0 is damage;
// kind 1 is purple poison RGB (206, 118, 219), kind 2 is cyan, and
// kind 3 is pink healing RGB (255, 148, 201). Sewers confirms kind4=Miss on
// Fly and kind5=Evade on flowers; both carry amount0 and use native labels.
inline std::vector<std::uint8_t> combat_number_command(std::uint32_t handle,
                                                       double amount, std::uint8_t kind) {
  if (!handle || kind > 5 || !std::isfinite(amount) || amount < 0 ||
      (kind < 4 && amount == 0) ||
      amount > std::numeric_limits<float>::max()) {
    throw std::runtime_error("Invalid combat number projection");
  }
  return Writer{}.varuint(protocol::server_command::combat_number)
      .u32(handle).u8(kind).f32(static_cast<float>(amount)).bytes;
}

inline std::vector<std::uint8_t> damage_number_command(std::uint32_t handle,
                                                       double amount) {
  return combat_number_command(handle, amount, 0);
}

inline std::vector<std::uint8_t> healing_number_command(std::uint32_t handle,
                                                        double amount) {
  return combat_number_command(handle, amount, 3);
}

// Position is deliberately resolved by the frozen client, from the retained
// entity. Keep the adapter for callers that also hold the authoritative impact.
inline std::vector<std::uint8_t> damage_number_command(std::uint32_t handle,
                                                       double amount,
                                                       double x, double y) {
  if (!std::isfinite(x) || !std::isfinite(y)) {
    throw std::runtime_error("Invalid damage number position");
  }
  return damage_number_command(handle, amount);
}

// petal_descriptor reads the current petal ID as varuint (stored u8), then
// rarity as u8. It selects the original petal renderer. Use after entity style.
inline std::vector<std::uint8_t> petal_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                        std::uint8_t rarity = 0) {
  if (!handle || type == 0 || type > 118 || rarity >= 10) {
    throw std::runtime_error("Invalid petal appearance projection");
  }
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::petal_descriptor ^ protocol::tags::xor_mask)
      .varuint(type)
      .u8(rarity)
      .varuint((protocol::entity_field::petal_flags - protocol::entity_field::petal_descriptor) ^
               protocol::tags::xor_mask)
      .u8(0)
      .varuint(protocol::tags::end)
      .bytes;
}

// projectile_type selects the native projectile renderer:
// 1 Dandelion, 2 Hornet missile, 5 Bumble Bee pollen,
// 6 Mantis pea, 7 Wasp missile, 8 Shell pearl (Jungle/Ocean-2 0x4ea).
inline std::vector<std::uint8_t> mob_projectile_appearance_delta(
    std::uint32_t handle, std::uint8_t type, std::uint32_t source_handle = 0,
    bool attached = false) {
  if (!handle || (type != 1 && type != 2 && (type < 5 || type > 8)) ||
      (attached && !source_handle)) {
    throw std::runtime_error("Invalid mob projectile appearance");
  }
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::projectile_flags ^ protocol::tags::xor_mask).u8(0)
      .varuint((protocol::entity_field::projectile_type - protocol::entity_field::projectile_flags) ^
               protocol::tags::xor_mask)
      .u8(type)
      .varuint((protocol::entity_field::petal_owner - protocol::entity_field::projectile_type) ^
               protocol::tags::xor_mask)
      .u32(source_handle)
      .varuint((protocol::entity_field::attached_source - protocol::entity_field::petal_owner) ^
               protocol::tags::xor_mask)
      .u32(attached ? source_handle : 0).varuint(protocol::tags::end).bytes;
}

// web_flags installs the original Web renderer. Spider trails use byte0,
// style flags8/layer2 and petal_owner. Byte3 selects Electric Web's yellow
// base and cyan pulsing overlay.
inline std::vector<std::uint8_t> mob_web_appearance_delta(
    std::uint32_t handle, std::uint32_t source_handle = 0, std::uint8_t flags = 0) {
  if (!handle || flags > 3) throw std::runtime_error("Invalid mob web appearance");
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::petal_owner ^ protocol::tags::xor_mask)
      .u32(source_handle)
      .varuint((protocol::entity_field::attached_source - protocol::entity_field::petal_owner) ^
               protocol::tags::xor_mask)
      .u32(0)
      .varuint((protocol::entity_field::web_flags - protocol::entity_field::attached_source) ^
               protocol::tags::xor_mask)
      .u8(flags).varuint(protocol::tags::end).bytes;
}

// mob_descriptor installs the original mob renderer, alongside its appearance
// flags and animation state.
inline std::vector<std::uint8_t> mob_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                      std::uint8_t rarity = 0,
                                                      std::uint8_t flags = 0) {
  if (!handle || type == 0 || type > 84 || rarity >= 10 || flags > 3) {
    throw std::runtime_error("Invalid mob appearance projection");
  }
  auto writer = Writer{}.u32(handle).u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end);
  std::uint32_t previous_field{};
  // Gambler/Titan/Mecha Flower/Ghost pass flower state to the native flower
  // renderer without a null check. The descriptor alone leaves it null.
  if (type == 63 || type == 66 || type == 70 || type == 83) {
    writer.varuint(protocol::entity_field::flower_flags ^ protocol::tags::xor_mask).varuint(0);
    previous_field = protocol::entity_field::flower_flags;
  }
  // Leech body mask0x80546a lacks the head's animation-state component.
  // f6380 uses its presence to locate the head whose mandibles it draws;
  // marking bodies makes their later strokes paint over the real head.
  if (type != 35) {
    writer.varuint((protocol::entity_field::mob_state - previous_field) ^
                   protocol::tags::xor_mask).u8(0);
    previous_field = protocol::entity_field::mob_state;
  }
  return writer.varuint((protocol::entity_field::mob_descriptor - previous_field) ^
               protocol::tags::xor_mask)
      .varuint(type)
      .u8(rarity)
      .varuint((protocol::entity_field::mob_flags - protocol::entity_field::mob_descriptor) ^
               protocol::tags::xor_mask)
      .u8(flags)
      .varuint(protocol::tags::end)
      .bytes;
}

// loot_descriptor reads a variant tag. Variant 0 is the petal ID/rarity pair;
// variant 1 is not emitted.
inline std::vector<std::uint8_t> drop_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                       std::uint8_t rarity = 0) {
  if (!handle || type == 0 || type > 118 || rarity >= 10) {
    throw std::runtime_error("Invalid drop appearance projection");
  }
  return Writer{}
      .u32(handle)
      .u8(protocol::entity_header::xor_mask)
      .varuint(protocol::tags::end)
      .varuint(protocol::entity_field::loot_descriptor ^ protocol::tags::xor_mask)
      .varuint(0)
      .varuint(type)
      .u8(rarity)
      .varuint(protocol::tags::end)
      .bytes;
}

// loot_flags/loot_count hold collected state and stack count. The recorded
// pickup also changes position; the native transform supplies the flight.
inline std::vector<std::uint8_t> drop_state_delta(std::uint32_t handle,
                                                 bool collected,
                                                 std::uint32_t count = 1) {
  if (!handle || !count) {
    throw std::runtime_error("Invalid drop state projection");
  }
  return Writer{}.u32(handle).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end)
      .varuint(protocol::entity_field::loot_flags ^ protocol::tags::xor_mask)
      .u8(collected ? 1 : 0)
      .varuint((protocol::entity_field::loot_count - protocol::entity_field::loot_flags) ^
               protocol::tags::xor_mask)
      .varuint(count).varuint(protocol::tags::end).bytes;
}

// f1720 stores 1190 inventory varuints. Native consumers address each
// type's ten rarity counts as base + type*40 + rarity*4; type 0 is reserved.
inline std::size_t inventory_slot_index(std::uint32_t type, std::uint8_t rarity) {
  if (type == 0 || type > 118 || rarity >= 10) {
    throw std::runtime_error("Invalid inventory projection slot");
  }
  return static_cast<std::size_t>(type) * 10 + rarity;
}

// pickup_notice adds a collected-petal entry to the original UI's tree.
// It does not mutate the authoritative inventory array.
// Publish once through the existing reliable sequence, after durable commit;
// send the absolute profile separately to establish the inventory counts.
inline std::vector<std::uint8_t> pickup_notice_command(std::uint32_t type,
                                                      std::uint8_t rarity,
                                                      std::uint32_t count = 1) {
  (void)inventory_slot_index(type, rarity);
  if (!count) {
    throw std::runtime_error("Invalid pickup notice count");
  }
  return Writer{}.varuint(protocol::server_command::pickup_notice)
      .varuint(type).u8(rarity).varuint(count).bytes;
}

}  // namespace florr::wire
