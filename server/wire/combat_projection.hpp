#pragma once

#include "entity_record.hpp"
#include "projection.hpp"
#include "protocol.hpp"
#include "protocol_limits.hpp"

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
  return SparseEntity(handle)
      .field(protocol::entity_field::portal_color, [](Writer& writer) {
        writer.u8(255).u8(255).u8(255);
      }).finish();
}

inline std::vector<std::uint8_t> flower_flags_delta(std::uint32_t handle, std::uint32_t flags) {
  if (!handle) {
    throw std::runtime_error("Invalid flower flags projection");
  }
  return SparseEntity(handle).varuint(protocol::entity_field::flower_flags, flags).finish();
}

// Sewers t3755203 and Battery t4055074 add bit32 to existing flags260.
// f635 owns the visible self-rotation; preserve equipment and face state.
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
  return SparseEntity(handle)
      .u8(protocol::entity_field::render_layer, 6)
      .u8(protocol::entity_field::render_flags, 1)
      .u8(protocol::entity_field::health, 0)
      .varuint(protocol::entity_field::flower_flags, (source_flags & ~96u) | 96u).finish();
}

// Geometry and renderer state are independent. Unlike basic_appearance_delta,
// this does not install flower state.
// The display-name alias follows the selected build's string-slot semantics.
inline std::vector<std::uint8_t> entity_style_delta(std::uint32_t handle,
                                                    const std::string& name = {},
                                                    std::uint8_t render_layer = 0) {
  if (!handle || name.size() > limits::maximum_entity_name_bytes) {
    throw std::runtime_error("Invalid entity style projection");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::render_layer, render_layer)
      .u8(protocol::entity_field::render_flags, 0)
      .cstring(protocol::entity_field::name, name)
      .cstring(protocol::entity_field::name_metadata, "").finish();
}

// Emits render_layer and render_flags without installing component 15 (name).
// Flower-shaped mobs/NPCs that also install component 2 (player) for native
// face rendering (Gambler, Titan, Mecha Flower, Ghost, Trader) must omit
// component 15, or native f2421 (mask 0x404A) draws the Alt player pointer
// chevron above them.
inline std::vector<std::uint8_t> entity_render_style_delta(std::uint32_t handle,
                                                           std::uint8_t render_layer = 0) {
  if (!handle) {
    throw std::runtime_error("Invalid entity render style projection");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::render_layer, render_layer)
      .u8(protocol::entity_field::render_flags, 0).finish();
}

// petal_owner links a petal to its flower independently of its transform.
// The renderer uses this link and layers 15/16 to sort the followed player's petals
// above other flowers and immediately below the followed flower.
inline std::vector<std::uint8_t> petal_owner_delta(std::uint32_t handle,
                                                   std::uint32_t owner_handle) {
  if (!handle || !owner_handle) {
    throw std::runtime_error("Invalid petal owner projection");
  }
  return SparseEntity(handle).u32(protocol::entity_field::petal_owner, owner_handle).finish();
}

// attached_source links an entity's local transform to a carrier. Sewers
// uses the same component for Silverfish's Garbage and attached mob shots.
inline std::vector<std::uint8_t> entity_attachment_delta(std::uint32_t handle,
                                                         std::uint32_t source_handle) {
  if (!handle || handle == source_handle) throw std::runtime_error("Invalid entity attachment");
  return SparseEntity(handle).u32(protocol::entity_field::attached_source, source_handle).finish();
}

// The original decoder stores health/shield as normalized bytes. The death/Continue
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
      static_cast<std::uint8_t>(health > 0 ? std::max(1.0, std::floor(fraction * 255.0)) : 0.0);
  const auto shield_amount = static_cast<std::uint8_t>(
      std::clamp(std::round(shield / max_health * 255.0), 0.0, 255.0));
  return SparseEntity(handle)
      .u8(protocol::entity_field::health, amount)
      .u8(protocol::entity_field::shield, shield_amount)
      .u8(protocol::entity_field::health_flags, flags).finish();
}

inline std::vector<std::uint8_t> mana_delta(std::uint32_t handle, double mana, double maximum) {
  if (!handle || !std::isfinite(mana) || !std::isfinite(maximum) || mana < 0 || maximum < 0)
    throw std::runtime_error("Invalid mana projection");
  // Zero hides the native bar. One keeps an empty, positive-capacity pool visible.
  const auto amount = static_cast<std::uint8_t>(
      maximum > 0 ? std::clamp(std::round(mana / maximum * 255), 1.0, 255.0) : 0);
  return SparseEntity(handle).u8(protocol::entity_field::mana, amount).finish();
}

// The death UI reads death_source from view state. Variant 1 is a mob descriptor;
// an empty variant 0 string uses the localized fallback. Sewers seq64911 uses
// variant 2 / value 0 for Poison, consumed by the original death-source enum parser.
inline std::vector<std::uint8_t> death_source_delta(std::uint32_t view_handle,
                                                   std::uint32_t mob = 0,
                                                   std::uint8_t rarity = 0,
                                                   bool poison = false) {
  if (!view_handle || mob > limits::maximum_mob_type || rarity > limits::maximum_rarity) {
    throw std::runtime_error("Invalid death source projection");
  }
  return SparseEntity(view_handle).field(protocol::entity_field::death_source, [&](Writer& writer) {
    if (poison) {
      writer.varuint(2).varuint(0);
    } else if (mob) {
      writer.varuint(1).varuint(mob).u8(rarity);
    } else {
      writer.varuint(0).cstring("");
    }
  }).finish();
}

// render_flags bit 0 starts the native 150 ms
// disappearance animation; retain the entity until that animation completes.
inline std::vector<std::uint8_t> entity_render_flags_delta(std::uint32_t handle,
                                                         std::uint8_t flags) {
  if (!handle) {
    throw std::runtime_error("Invalid entity render flags projection");
  }
  return SparseEntity(handle).u8(protocol::entity_field::render_flags, flags).finish();
}

inline std::vector<std::uint8_t> entity_layer_delta(std::uint32_t handle, std::uint8_t layer) {
  if (!handle) throw std::runtime_error("Invalid entity layer projection");
  return SparseEntity(handle).u8(protocol::entity_field::render_layer, layer).finish();
}

// mob_state controls native mob animation, including Queen Ant's laying bit.
inline std::vector<std::uint8_t> mob_state_delta(std::uint32_t handle, std::uint8_t state) {
  if (!handle) throw std::runtime_error("Invalid mob state projection");
  return SparseEntity(handle).u8(protocol::entity_field::mob_state, state).finish();
}

// segment_leader links the native body segment to its preceding segment.
// Free heads link to zero; an attached Leech head links to its victim.
inline std::vector<std::uint8_t> segment_leader_delta(std::uint32_t handle,
                                                    std::uint32_t leader_handle = 0) {
  if (!handle || handle == leader_handle)
    throw std::runtime_error("Invalid segment leader projection");
  return SparseEntity(handle).u32(protocol::entity_field::segment_leader, leader_handle).finish();
}

// effect_flags is u16le. Masks 8/1 select underground/poison; mask32 is the
// native yellow Second Chance health bar. The health_flags field is stable
// throughout the recorded live flower and is not this state.
inline std::vector<std::uint8_t> entity_effect_flags_delta(std::uint32_t handle,
                                                         std::uint16_t flags) {
  if (!handle || flags > limits::maximum_entity_effect_flags) {
    throw std::runtime_error("Invalid entity effect flags");
  }
  return SparseEntity(handle).u16(protocol::entity_field::effect_flags, flags).finish();
}

struct TalentStatusLabel {
  std::uint8_t talent{};
  std::uint8_t progress{};
  bool operator==(const TalentStatusLabel&) const = default;
};

// The native label reader unpacks the top bit as the background style and doubles
// the lower seven bits into an 8-bit progress value (127 becomes 255). Sewers field54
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

// status_labels is a sparse array of 16 optional status labels. Removing one
// entry leaves the other native statuses intact. Variant2 selects a talent icon;
// its final zigzag integer is zero for the recorded Second Chance labels.
inline std::vector<std::uint8_t> talent_status_delta(
    std::uint32_t handle, std::uint8_t index, std::optional<TalentStatusLabel> label) {
  if (!handle || index == 0 || index > 16) {
    throw std::runtime_error("Invalid native talent status label");
  }
  return SparseEntity(handle).field(protocol::entity_field::status_labels, [&](Writer& writer) {
    writer.varuint(index ^ protocol::tags::xor_mask).u8(label ? 1 : 0);
    if (label) {
      writer.varuint(2).varuint(label->talent).u8(label->progress).varuint(0);
    }
    writer.varuint(protocol::tags::end);
  }).finish();
}

inline std::uint32_t zigzag_encode(std::int32_t value) {
  return (static_cast<std::uint32_t>(value) << 1u) ^
         static_cast<std::uint32_t>(value >> 31);
}

struct PetalStatusLabel {
  std::uint32_t type{};
  std::uint8_t progress{};
  std::int32_t number{};
  std::uint8_t rarity{};
  bool operator==(const PetalStatusLabel&) const = default;
};

inline std::optional<PetalStatusLabel> petal_status_label(
    std::uint32_t type, double remaining, double duration, bool cooldown,
    std::int32_t number = 0, std::uint8_t rarity = 0) {
  if (!type || !std::isfinite(remaining) || !std::isfinite(duration) || remaining < 0 ||
      duration < 0 || (remaining > 0 && duration == 0)) {
    throw std::runtime_error("Invalid petal status");
  }
  if (remaining == 0) return std::nullopt;
  const auto fraction = static_cast<std::uint8_t>(
      std::floor(std::clamp(remaining / duration, 0.0, 1.0) * 255.0) / 2);
  return PetalStatusLabel{type, static_cast<std::uint8_t>(fraction | (cooldown ? 128 : 0)),
                          number, rarity};
}

// Pyramid uses variant0, Common Bandage/Yggdrasil icons regardless of petal rarity.
inline std::vector<std::uint8_t> petal_status_delta(
    std::uint32_t handle, std::uint8_t index, std::optional<PetalStatusLabel> label) {
  if (!handle || index == 0 || index > 16) {
    throw std::runtime_error("Invalid native petal status label");
  }
  return SparseEntity(handle).field(protocol::entity_field::status_labels, [&](Writer& writer) {
    writer.varuint(index ^ protocol::tags::xor_mask).u8(label ? 1 : 0);
    if (label) {
      writer.varuint(0).varuint(label->type).u8(label->rarity).u8(label->progress)
          .varuint(zigzag_encode(label->number));
    }
    writer.varuint(protocol::tags::end);
  }).finish();
}

namespace special_status {
inline constexpr std::uint32_t poison = 0;
inline constexpr std::uint32_t pincer_slow = 1;
inline constexpr std::uint32_t web_slow = 2;
inline constexpr std::uint32_t barrel_radiation = 3;
}  // namespace special_status

struct SpecialStatusLabel {
  std::uint32_t kind{};
  std::uint8_t progress{};
  std::int32_t number{};
  bool operator==(const SpecialStatusLabel&) const = default;
};

inline std::optional<SpecialStatusLabel> special_status_label(
    std::uint32_t kind, double remaining, double duration, bool cooldown,
    std::int32_t number = 0) {
  if (kind > special_status::barrel_radiation || !std::isfinite(remaining) ||
      !std::isfinite(duration) || remaining < 0 || duration < 0 ||
      (remaining > 0 && duration == 0)) {
    throw std::runtime_error("Invalid special status");
  }
  if (remaining == 0) return std::nullopt;
  const auto fraction = static_cast<std::uint8_t>(
      std::floor(std::clamp(remaining / duration, 0.0, 1.0) * 255.0) / 2);
  return SpecialStatusLabel{kind, static_cast<std::uint8_t>(fraction | (cooldown ? 128 : 0)),
                            number};
}

// Variant3 selects native non-entity status icons: 0=Poison (auto purple),
// 1=Hit Slow (boot), 2=Web Slow (cobweb), 3=Barrel Radiation (auto purple).
inline std::vector<std::uint8_t> special_status_delta(
    std::uint32_t handle, std::uint8_t index, std::optional<SpecialStatusLabel> label) {
  if (!handle || index == 0 || index > 16) {
    throw std::runtime_error("Invalid native special status label");
  }
  return SparseEntity(handle).field(protocol::entity_field::status_labels, [&](Writer& writer) {
    writer.varuint(index ^ protocol::tags::xor_mask).u8(label ? 1 : 0);
    if (label) {
      writer.varuint(3).varuint(label->kind).u8(label->progress)
          .varuint(zigzag_encode(label->number));
    }
    writer.varuint(protocol::tags::end);
  }).finish();
}

// Sponge-Shake records intensity0 for a new absorption. This still invokes
// the native client's minimum-strength flash without normalizing stored debt.
inline std::vector<std::uint8_t> hit_flash_command(std::uint32_t handle,
                                                  std::uint8_t intensity) {
  if (!handle) {
    throw std::runtime_error("Invalid hit flash projection");
  }
  return Writer{}.varuint(protocol::server_command::hit_flash).u32(handle).u8(intensity).bytes;
}

// Jungle/Ocean-2 recordings truncate normalized hit damage and allow amount0.
inline std::vector<std::uint8_t> hit_flash_command(std::uint32_t handle,
                                                  double damage,
                                                  double max_health) {
  if (!handle || !std::isfinite(damage) || !std::isfinite(max_health) ||
      damage <= 0 || max_health <= 0) {
    throw std::runtime_error("Invalid hit flash projection");
  }
  const auto amount = static_cast<std::uint8_t>(
      std::clamp(std::floor(damage / max_health * 255.0), 0.0, 255.0));
  return hit_flash_command(handle, amount);
}

// combat_number reads a handle, text kind, and absolute f32 amount. The original
// client resolves the handle's transform when creating its floating text and
// merges repeated text of the same kind within 200 ms. Kind 0 is damage;
// kind 1 is purple poison RGB (206, 118, 219), kind 2 is cyan, and
// kind 3 is pink healing RGB (255, 148, 201). Sewers confirms kind4=Miss on
// Fly and kind5=Evade on flowers; both carry amount0 and use native labels.
inline std::vector<std::uint8_t> combat_number_command(std::uint32_t handle,
                                                       double amount, std::uint8_t kind) {
  if (!handle || kind > limits::maximum_combat_number_kind || !std::isfinite(amount) ||
      amount < 0 ||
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

// petal_descriptor reads the current petal ID as varuint (stored u8), then
// rarity as u8. It selects the original petal renderer. Use after entity style.
inline std::vector<std::uint8_t> petal_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                        std::uint8_t rarity = 0,
                                                        std::uint8_t flags = 0) {
  if (!handle || type == 0 || type > limits::maximum_item_type ||
      rarity > limits::maximum_rarity) {
    throw std::runtime_error("Invalid petal appearance projection");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::petal_flags, flags)
      .field(protocol::entity_field::petal_descriptor, [type, rarity](Writer& writer) {
        writer.varuint(type).u8(rarity);
      }).finish();
}

inline std::vector<std::uint8_t> petal_flags_delta(std::uint32_t handle, std::uint8_t flags) {
  if (!handle) throw std::runtime_error("Invalid petal flags projection");
  return SparseEntity(handle).u8(protocol::entity_field::petal_flags, flags).finish();
}

// projectile_type selects the native projectile renderer:
// 1 Dandelion, 2 Hornet missile, 3 Scorpion poison missile, 5 Bumble Bee pollen,
// 6 Mantis pea, 7 Wasp missile, 8 Shell pearl, 9 Hel Wasp missile,
// 10 Hel Beetle pentagram, 11 Mecha Wasp missile (Hel recording, 52618cae),
// 13 Broccoli pellet (Coral-Brocolli recording, 212d14f1).
inline std::vector<std::uint8_t> mob_projectile_appearance_delta(
    std::uint32_t handle, std::uint8_t type, std::uint32_t source_handle = 0,
    bool attached = false) {
  if (!handle || (type != 1 && type != 2 && type != 3 && type != 13 &&
                 (type < 5 || type > 11)) ||
      (attached && !source_handle)) {
    throw std::runtime_error("Invalid mob projectile appearance");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::projectile_flags, 0)
      .varuint(protocol::entity_field::projectile_type, type)
      .u32(protocol::entity_field::petal_owner, source_handle)
      .u32(protocol::entity_field::attached_source, attached ? source_handle : 0).finish();
}

// web_flags installs the original Web renderer. Spider trails use byte0,
// style flags8/layer2 and petal_owner. Bit1 selects Electric Web's yellow
// base and cyan pulsing overlay; bit0 identifies a flower's friendly web.
inline std::vector<std::uint8_t> mob_web_appearance_delta(
    std::uint32_t handle, std::uint32_t source_handle = 0, std::uint8_t flags = 0) {
  if (!handle || flags > limits::maximum_entity_flags) {
    throw std::runtime_error("Invalid mob web appearance");
  }
  return SparseEntity(handle)
      .u8(protocol::entity_field::web_flags, flags)
      .u32(protocol::entity_field::petal_owner, source_handle)
      .u32(protocol::entity_field::attached_source, 0).finish();
}

// mob_descriptor installs the original mob renderer, alongside its appearance
// flags and animation state.
inline std::vector<std::uint8_t> mob_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                      std::uint8_t rarity = 0,
                                                      std::uint8_t flags = 0) {
  if (!handle || type == 0 || type > limits::maximum_mob_type ||
      rarity > limits::maximum_rarity || flags > limits::maximum_entity_flags) {
    throw std::runtime_error("Invalid mob appearance projection");
  }
  SparseEntity record(handle);
  // Gambler/Titan/Mecha Flower/Ghost pass flower state to the native flower
  // renderer without a null check. The descriptor alone leaves it null.
  if (type == 63 || type == 66 || type == 70 || type == 83) {
    record.varuint(protocol::entity_field::flower_flags, type == 70 ? 1 : 0);
  }
  record.u8(protocol::entity_field::mob_flags, flags)
      .field(protocol::entity_field::mob_descriptor, [type, rarity](Writer& writer) {
        writer.varuint(type).u8(rarity);
      });
  // The recorded Leech body mask0x80546a lacks the head's animation-state component.
  // Current f6852 uses its presence to locate the head whose mandibles it draws;
  // marking bodies makes their later strokes paint over the real head.
  if (type != 35) record.u8(protocol::entity_field::mob_state, 0);
  // Component19 enables the original client's Total/DPS/Last display and
  // ten-second idle reset; mob_descriptor alone only draws the dummy.
  if (type == 57) {
    constexpr std::array components{protocol::entity_component::marker};
    return record.finish(components);
  }
  return record.finish();
}

inline std::vector<std::uint8_t> mob_flags_delta(std::uint32_t handle, std::uint8_t flags) {
  if (!handle || flags > limits::maximum_entity_flags) {
    throw std::runtime_error("Invalid mob flags projection");
  }
  return SparseEntity(handle).u8(protocol::entity_field::mob_flags, flags).finish();
}

// loot_descriptor reads a variant tag. Variant 0 is the petal ID/rarity pair;
// variant 1 is not emitted.
inline std::vector<std::uint8_t> drop_appearance_delta(std::uint32_t handle, std::uint32_t type,
                                                       std::uint8_t rarity = 0) {
  if (!handle || type == 0 || type > limits::maximum_item_type ||
      rarity > limits::maximum_rarity) {
    throw std::runtime_error("Invalid drop appearance projection");
  }
  return SparseEntity(handle)
      .field(protocol::entity_field::loot_descriptor, [type, rarity](Writer& writer) {
        writer.varuint(0).varuint(type).u8(rarity);
      }).finish();
}

// loot_flags/loot_count hold collected state and stack count. The recorded
// pickup also changes position; the native transform supplies the flight.
inline std::vector<std::uint8_t> drop_state_delta(std::uint32_t handle,
                                                 bool collected,
                                                 std::uint32_t count = 1) {
  if (!handle || !count) {
    throw std::runtime_error("Invalid drop state projection");
  }
  return SparseEntity(handle)
      .varuint(protocol::entity_field::loot_count, count)
      .u8(protocol::entity_field::loot_flags, collected ? 1 : 0).finish();
}

// f2594 stores 1190 inventory varuints. Native consumers address each
// type's ten rarity counts as base + type*40 + rarity*4; type 0 is reserved.
inline std::size_t inventory_slot_index(std::uint32_t type, std::uint8_t rarity) {
  if (type == 0 || type > limits::maximum_item_type || rarity > limits::maximum_rarity) {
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
