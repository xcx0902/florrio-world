#include "app/session.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/hash.hpp"
#include "wire/combat_projection.hpp"
#include "wire/identity.hpp"
#include "wire/localized_chat.hpp"
#include "wire/protocol.hpp"
#include "wire/player_settings.hpp"
#include "world/garden_map.hpp"
#include "shop_reader.hpp"
#include "test_world.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <deque>
#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <stdexcept>

namespace app = florr::app;
namespace core = florr::core;
namespace sim = florr::sim;
namespace wire = florr::wire;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
namespace entity_field = wire::protocol::entity_field;
namespace entity_component = wire::protocol::entity_component;
namespace entity_header = wire::protocol::entity_header;
namespace tags = wire::protocol::tags;
namespace w = florr::world;
using Bytes = app::Bytes;

namespace {
bool frozen_publication{};
void require(bool value, const char* message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}
struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-session-integration-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};
Bytes hello(std::string_view token) {
  return wire::Writer{}
      .u8(transport::guest_hello)
      .cstring(wire::identity_build)
      .cstring(token)
      .cstring(wire::identity_build)
      .bytes;
}
struct Request {
  std::uint32_t sequence{}, command{};
  Bytes payload;
};
Bytes requests(std::initializer_list<Request> records) {
  wire::Writer body;
  for (const auto& request : records) {
    body.varuint(request.sequence).varuint(request.command).append(request.payload);
  }
  for (std::size_t i = 0; i < body.bytes.size(); ++i) {
    body.bytes[i] ^= wire::reliable_payload_key[i & 255];
  }
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body.bytes).bytes;
}
Bytes input(float angle, float distance, std::uint8_t buttons = 4,
            std::uint8_t rotation_control = 255, float zoom = 1) {
  return wire::Writer{}.u8(buttons).f32(angle).f32(distance).u8(rotation_control).f32(zoom).bytes;
}

// This observer reads only the frozen protocol envelope and full profile. The
// live Garden, player authority, pickup transaction and projection are real.
struct Client {
  struct EntityRecord {
    struct TalentStatus {
      std::uint32_t talent{};
      std::uint8_t progress{};
      std::uint32_t variant{};
      std::int32_t number{};
      std::uint8_t rarity{};
    };
    std::uint32_t handle{};
    std::string name;
    std::uint32_t petal_owner{};
    std::uint32_t follow{};
    std::vector<std::uint32_t> split_entities;
    std::uint32_t counter{};
    float x{}, y{}, radius{}, zoom{1}, orbit_speed{};
    float camera_x{}, camera_y{};
    unsigned camera_x_updates{}, camera_y_updates{};
    float petal_reload_multiplier{1};
    float petal_health_bonus{};
    unsigned reload_multiplier_updates{};
    double world_time{};
    double monotonic_time{};
    std::uint32_t mob_type{}, petal_type{}, projectile_source{}, projectile_attachment{}, drop_count{};
    std::uint32_t segment_leader{};
    std::uint32_t death_source_variant{}, death_source_value{};
    std::uint8_t mob_flags{}, projectile_type{}, shield{}, native_web_flags{}, flower_skin{};
    std::uint8_t gaze{}, render_layer{}, style_flags{}, health{}, health_flags{}, collected{}, mob_state{};
    std::uint8_t view_flags{};
    std::uint8_t petal_slot{}, petal_health{}, petal_flags{};
    std::uint8_t mana{}, native_petal_flags{};
    std::uint32_t actions{};
    std::uint32_t level{1};
    std::uint32_t player_rarity{};
    std::uint8_t selected_loadout{};
    std::uint16_t angle{}, recharge_progress{}, effect_flags{};
    bool full{}, arriving{}, player{}, petal{}, drop{}, native_web{}, target_dummy{},
        has_name_component{};
    wire::Equipment equipment{};
    wire::SlotPetals slot_petals{};
    wire::TalentBits talents{};
    std::map<std::uint32_t, TalentStatus> status_labels;
    std::array<std::uint32_t, wire::limits::squad_flower_capacity> squad_flowers{}, squad_ids{};
    std::array<std::uint8_t, wire::limits::squad_flower_capacity> squad_flags{};
    std::array<std::string, wire::limits::squad_flower_capacity> squad_names{}, squad_guild_tags{};
  };
  app::Sessions& owner;
  app::Session session;
  wire::Codec codec;
  std::string identity, connection_token;
  std::uint32_t tick{}, request_ack{};
  std::vector<std::uint32_t> deleted;
  std::array<std::uint32_t, 1190> inventory{};
  std::map<std::uint32_t, std::uint32_t> gallery;
  std::int64_t experience{}, stars{};
  std::optional<wire::ShopOffers> locked_shop;
  std::uint16_t visited_main_maps{};
  wire::PlayerSettings settings;
  wire::TalentBits profile_talents{};
  std::uint64_t profiles{};
  std::vector<std::array<std::uint32_t, 3>> pickup_notices;
  std::vector<std::array<std::uint32_t, 5>> craft_results;
  std::vector<std::string> notices;
  std::vector<std::pair<std::uint32_t, std::vector<std::string>>> localized_notices;
  wire::ChatColor defeat_color{};
  std::vector<std::array<float, 4>> lightning_arcs;
  std::vector<std::uint32_t> snapped_transforms;
  std::vector<std::uint32_t> hit_flashes;
  std::map<std::uint32_t, std::vector<std::uint8_t>> hit_flash_amounts;
  std::map<std::uint32_t, double> damage_numbers;
  std::map<std::uint32_t, std::vector<double>> damage_hits;
  std::map<std::uint32_t, std::vector<std::uint8_t>> damage_kinds;
  std::map<std::uint32_t, double> healing_numbers;
  std::map<std::uint32_t, unsigned> misses, evades;
  bool damage_before_entity{};
  std::map<std::uint32_t, EntityRecord> entities;
  bool closed{};
  explicit Client(app::Sessions& sessions) : owner(sessions), session(sessions) {}

  bool read_combat_feedback(std::uint32_t command, wire::Reader& reader) {
    if (command == server_command::notice) {
      notices.push_back(reader.cstring());
      (void)reader.take(3);
    } else if (command == server_command::localized_notice) {
      auto& notice = localized_notices.emplace_back();
      notice.first = reader.varuint();
      const auto count = reader.varuint();
      for (std::uint32_t i = 0; i < count; ++i) {
        const auto tag = reader.varuint();
        if (tag == 11) {
          notice.second.push_back(reader.cstring());
        } else if (tag == 3) {
          notice.second.push_back(std::to_string(reader.varint64()));
        } else if (tag == 10) {
          notice.second.push_back(std::to_string(reader.f64()));
        } else {
          require(tag == 12 || tag == 15, "Unexpected announcement argument");
          const auto type = reader.varuint();
          notice.second.push_back(std::to_string(type) + "/" + std::to_string(reader.u8()));
        }
      }
      const auto color = reader.take(3);
      if (notice.first == wire::chat_key_id("Chat/MobDefeated")) {
        std::ranges::copy(color, defeat_color.begin());
      }
      if (notice.first == wire::chat_key_id("Chat/DamageDone/Self")) {
        require(std::ranges::equal(color, wire::ChatColor{0x66, 0x66, 0xff}),
                "Personal damage must use #6666ff");
      }
    } else if (command == server_command::hit_flash) {
      const auto handle = reader.u32();
      const auto amount = reader.u8();
      require(handle != 0, "Invalid native hit flash");
      hit_flashes.push_back(handle);
      hit_flash_amounts[handle].push_back(amount);
    } else if (command == server_command::combat_number) {
      const auto handle = reader.u32();
      const auto kind = reader.u8();
      require(handle != 0 && kind <= 5,
              "Unexpected native damage/healing/Miss/Evade variant");
      const auto amount = reader.f32();
      if (kind == 4 || kind == 5) {
        require(amount == 0, "Miss/Evade must retain the recorded zero payload");
        ++(kind == 4 ? misses : evades)[handle];
        return true;
      }
      require(amount > 0, "Invalid native combat amount");
      (kind <= 2 ? damage_numbers : healing_numbers)[handle] += amount;
      if (kind <= 2) {
        damage_hits[handle].push_back(amount);
        damage_kinds[handle].push_back(kind);
        damage_before_entity = damage_before_entity || !entities.contains(handle);
      }
    } else {
      return false;
    }
    return true;
  }

  static void read_sparse_fields(wire::Reader& reader, EntityRecord& entity) {
    std::uint32_t component{};
    while (const auto delta = reader.varuint() ^ tags::xor_mask) {
      component += delta;
      require(component == entity_component::marker || component == entity_component::squad ||
                  component == entity_component::guild ||
                  component == entity_component::admin_channels,
              "Unexpected sparse component");
      if (component == entity_component::marker) {
        entity.target_dummy = true;
      }
    }
    std::uint32_t field{};
    for (;;) {
      const auto encoded = reader.varuint();
      if (encoded == tags::end) {
        break;
      }
      field += encoded ^ tags::xor_mask;
      switch (field) {
        case entity_field::squad_invite:
          if (reader.u8()) (void)reader.cstring();
          break;
        case entity_field::guild_invite:
          if (reader.u8()) {
            (void)reader.cstring();
            (void)reader.cstring();
          }
          break;
        case entity_field::squad_member_flowers:
        case entity_field::squad_member_ids:
        case entity_field::squad_member_flags:
        case entity_field::squad_member_names:
        case entity_field::squad_member_guild_tags: {
          std::uint32_t slot{};
          for (;;) {
            const auto encoded = reader.varuint();
            if (encoded == tags::end) break;
            slot += encoded ^ tags::xor_mask;
            require(slot >= 1 && slot <= wire::limits::squad_flower_capacity,
                    "Squad roster index outside expanded capacity");
            if (field == entity_field::squad_member_flowers) entity.squad_flowers[slot - 1] = reader.u32();
            else if (field == entity_field::squad_member_ids) entity.squad_ids[slot - 1] = reader.u32();
            else if (field == entity_field::squad_member_flags) entity.squad_flags[slot - 1] = reader.u8();
            else if (field == entity_field::squad_member_names) entity.squad_names[slot - 1] = reader.cstring();
            else entity.squad_guild_tags[slot - 1] = reader.cstring();
          }
          break;
        }
        case entity_field::player_level:
          entity.level = reader.varuint();
          break;
        case entity_field::player_rarity:
          entity.player_rarity = reader.varuint();
          break;
        case entity_field::flower_flags:
          entity.actions = reader.varuint();
          break;
        case entity_field::gaze:
          entity.gaze = reader.u8();
          break;
        case entity_field::talents: {
          require(entity.full, "Player talents preceded the new entity's full baseline");
          const auto bits = reader.take(entity.talents.size());
          std::copy(bits.begin(), bits.end(), entity.talents.begin());
          break;
        }
        case entity_field::effect_flags: {
          const auto bytes = reader.take(2);
          entity.effect_flags = static_cast<std::uint16_t>(bytes[0] | (bytes[1] << 8u));
          break;
        }
        case entity_field::assembler_offer:
          if (reader.u8()) {
            require(reader.u8() < 20 && reader.varuint() <= 9, "Invalid native Assembler offer");
          }
          break;
        case entity_field::shop_offers:
          (void)florr::test::read_shop_offers(reader);
          break;
        case entity_field::shop_next_rotation:
          require(reader.f64() > 0, "Invalid native shop rotation deadline");
          break;
        case entity_field::unique_cooldowns: {
          std::uint32_t index{};
          while (const auto delta = reader.varuint() ^ tags::xor_mask) {
            index += delta;
            require(index <= 119, "Invalid native Unique cooldown index");
            // Discard only: unsigned and ZigZag values share the same LEB128 boundary.
            (void)reader.varint64();
          }
          break;
        }
        case entity_field::selected_loadout:
          entity.selected_loadout = reader.u8();
          break;
        case entity_field::equipment:  // Twenty nested equipment descriptors, then their
                                       // terminator.
          entity.player = true;
          for (unsigned slot = 0; slot < 20; ++slot) {
            (void)reader.varuint();
            const auto type = reader.varuint();
            const auto rarity = type ? reader.u8() : std::uint8_t{};
            entity.equipment[slot] = {type, rarity};
          }
          require(reader.varuint() == tags::end, "Equipment descriptor terminator changed");
          break;
        case entity_field::petal_flags:
          entity.native_petal_flags = reader.u8();
          break;
        case entity_field::mana:
          entity.mana = reader.u8();
          break;
        case entity_field::view_flags:
          entity.view_flags = reader.u8();
          break;
        case entity_field::health:
          entity.health = reader.u8();
          break;
        case entity_field::status_labels: {
          std::uint32_t index{};
          for (;;) {
            const auto delta = reader.varuint() ^ tags::xor_mask;
            if (!delta) break;
            index += delta;
            require(index <= 16, "Invalid native status label index");
            const auto present = reader.u8();
            require(present <= 1, "Invalid native optional status label");
            if (!present) {
              entity.status_labels.erase(index);
              continue;
            }
            const auto variant = reader.varuint();
            require(variant == 0 || variant == 2 || variant == 3,
                    "Unexpected status label variant");
            const auto talent = reader.varuint();
            std::uint8_t rarity{};
            if (variant == 0) {
              rarity = reader.u8();
              require(rarity <= 9, "Invalid petal status icon rarity");
            }
            const auto progress = reader.u8();
            const auto raw_number = reader.varuint();
            const auto number = static_cast<std::int32_t>(
                (raw_number >> 1u) ^ (~(raw_number & 1u) + 1u));
            entity.status_labels[index] = {talent, progress, variant, number, rarity};
          }
          break;
        }
        case entity_field::health_flags:
          entity.health_flags = reader.u8();
          break;
        case entity_field::mob_state:
          entity.mob_state = reader.u8();
          break;
        case entity_field::web_flags:
          entity.native_web = true;
          entity.native_web_flags = reader.u8();
          break;
        case entity_field::render_flags:
          entity.style_flags = reader.u8();
          break;
        case entity_field::shield:
          entity.shield = reader.u8();
          break;
        case entity_field::projectile_flags:
          require(reader.u8() == 0, "Unexpected native projectile flags");
          break;
        case entity_field::projectile_type:
          entity.projectile_type = static_cast<std::uint8_t>(reader.varuint());
          break;
        case entity_field::mob_flags:
          entity.mob_flags = reader.u8();
          break;
        case entity_field::segment_leader:
          entity.segment_leader = reader.u32();
          break;
        case entity_field::slot_health:
          entity.petal_health = reader.u8();
          break;
        case entity_field::slot_flags:
          entity.petal_flags = reader.u8();
          break;
        case entity_field::slot_counter:
          entity.counter = reader.varuint();
          break;
        case entity_field::slot_recharge:
          entity.recharge_progress = static_cast<std::uint16_t>(reader.varuint());
          break;
        case entity_field::slot_index:
          entity.petal_slot = reader.u8();
          break;
        case entity_field::slot_petals: {
          std::uint32_t index{};
          while (const auto step = reader.varuint() ^ tags::xor_mask) {
            index += step;
            entity.slot_petals.at(index - 1) = reader.u32();
          }
          break;
        }
        case entity_field::radius:
          entity.radius = reader.f32();
          break;
        case entity_field::orbit_speed:
          entity.orbit_speed = reader.f32();
          break;
        case entity_field::petal_reload_multiplier:
          entity.petal_reload_multiplier = reader.f32();
          ++entity.reload_multiplier_updates;
          break;
        case entity_field::petal_health_bonus:
          entity.petal_health_bonus = reader.f32();
          break;
        case entity_field::view_zoom:
          entity.zoom = reader.f32();
          break;
        case entity_field::unix_seconds:
          entity.world_time = reader.f64();
          break;
        case entity_field::monotonic_milliseconds:
          entity.monotonic_time = reader.f64();
          break;
        case 7u:
          entity.flower_skin = reader.u8();
          break;
        case entity_field::view_follow:
          entity.follow = reader.u32();
          break;
        case 48u: {
          entity.split_entities.clear();
          const auto count = reader.varuint();
          if (count > 0) {
            entity.split_entities.reserve(count);
            for (std::uint32_t i = 0; i < count; ++i) {
              const auto tag = reader.varuint();
              require(tag == (1u ^ tags::xor_mask), "Unexpected split entity tag");
              entity.split_entities.push_back(reader.u32());
            }
            require(reader.varuint() == tags::end, "Split entity list terminator changed");
          }
          break;
        }
        case entity_field::position_y:
          entity.y = reader.f32();
          break;
        case entity_field::position_x:
          entity.x = reader.f32();
          break;
        case entity_field::angle:
          entity.angle = reader.u16();
          break;
        case entity_field::petal_descriptor:
          entity.petal_type = reader.varuint();
          (void)reader.u8();
          entity.petal = true;
          break;
        case entity_field::render_layer:
          entity.render_layer = reader.u8();
          break;
        case entity_field::name:
          entity.name = reader.cstring();
          entity.has_name_component = true;
          break;
        case entity_field::name_metadata:
          (void)reader.cstring();
          entity.has_name_component = true;
          break;
        case entity_field::mob_descriptor:
          entity.mob_type = reader.varuint();
          (void)reader.u8();
          break;
        case entity_field::loot_descriptor:
          (void)reader.varuint();
          (void)reader.varuint();
          (void)reader.u8();
          entity.drop = true;
          break;
        case entity_field::loot_flags:
          entity.collected = reader.u8();
          break;
        case entity_field::loot_count:
          entity.drop_count = reader.varuint();
          break;
        case entity_field::portal_color:
          (void)reader.take(3);  // Native portal RGB.
          break;
        case entity_field::map_resource:
          (void)reader.varuint();
          (void)reader.varuint();
          break;
        case entity_field::petal_owner:
          entity.petal_owner = reader.u32();
          entity.projectile_source = entity.petal_owner;
          break;
        case entity_field::attached_source:
          entity.projectile_attachment = reader.u32();
          break;
        case entity_field::death_source: {
          const auto source = reader.varuint();
          entity.death_source_variant = source;
          if (source == 1) {
            entity.death_source_value = reader.varuint();
            (void)reader.u8();
          } else if (source == 2) {
            entity.death_source_value = reader.varuint();
          } else {
            require(source == 0 && reader.cstring().empty(), "Unexpected death source");
          }
          break;
        }
        case entity_field::camera_y:
          entity.camera_y = reader.f32();
          ++entity.camera_y_updates;
          break;
        case entity_field::camera_x:
          entity.camera_x = reader.f32();
          ++entity.camera_x_updates;
          break;
        default:
          throw std::runtime_error("Unexpected sparse field " + std::to_string(field));
      }
    }
  }

  void read_entity_records(wire::Reader& reader, std::size_t projection_end) {
    for (std::uint32_t byte = 0; byte < transport::snapshot_entity_prefix_bytes; ++byte) {
      require(reader.u8() == 0, "Unexpected entity-section skip byte");
    }
    while (const auto handle = reader.u32()) {
      auto& entity = entities[handle];
      const auto header = reader.u8();
      if (header == entity_header::xor_mask) {
        entity.handle = handle;
        read_sparse_fields(reader, entity);
        continue;
      }
      require(header == (entity_header::xor_mask ^ entity_header::full) ||
                  header ==
                      (entity_header::xor_mask ^ entity_header::full ^ entity_header::arriving),
              "Unexpected full entity header");
      entity = EntityRecord{};
      entity.handle = handle;
      entity.full = true;
      entity.arriving = ((header ^ entity_header::xor_mask) & entity_header::arriving) != 0;
      std::vector<std::uint32_t> components;
      std::uint32_t component{};
      for (;;) {
        const auto encoded = reader.varuint();
        if (encoded == tags::end) {
          break;
        }
        component += encoded ^ tags::xor_mask;
        components.push_back(component);
      }
      for (const auto component_id : components) {
        if (component_id == entity_component::radius) {
          // 52618cae writes the radius flags byte before the radius float.
          (void)reader.u8();
          entity.radius = reader.f32();
        } else if (component_id == entity_component::transform) {
          // 52618cae writes x, y, parent, angle in that order.
          entity.x = reader.f32();
          entity.y = reader.f32();
          (void)reader.u32();
          entity.angle = reader.u16();
        } else {
          throw std::runtime_error("Unexpected full component " +
                                   std::to_string(component_id) + " for handle " +
                                   std::to_string(handle) + " with header " +
                                   std::to_string(header));
        }
      }
    }
    require(reader.position() == projection_end, "World projection block length mismatch");
    for (std::uint32_t byte = 0; byte < transport::snapshot_trailer_bytes; ++byte) {
      require(reader.u8() == 0, "World command prefix changed");
    }
    while (const auto tag = reader.varuint()) {
      require(tag == tick + 1, "Embedded command must belong to this projection");
      const auto command = reader.varuint();
      if (command == server_command::lightning_arc) {
        std::array<float, 4> arc{};
        for (auto& coordinate : arc) coordinate = reader.f32();
        lightning_arcs.push_back(arc);
      } else if (command == server_command::snap_transform) {
        snapped_transforms.push_back(reader.u32());
      } else if (!read_combat_feedback(command, reader)) {
        throw std::runtime_error("Unexpected native world command: " + std::to_string(command));
      }
    }
    require(reader.u8() == 0 &&
                reader.u8() == 0 && reader.varuint() == 0 && reader.empty(),
            "World snapshot trailer changed");
  }

  void read_profile(std::span<const std::uint8_t> payload) {
    wire::Reader profile(payload);
    require(profile.varuint() == wire::protocol::profile::version, "Unexpected profile version");
    const auto token = profile.cstring(128);
    require(!identity.empty() && token == core::sha256_hex("passkey-user/1:" + identity),
            "Profile must expose the public account ID, separate from the guest bearer");
    (void)profile.cstring(96);
    (void)profile.cstring();
    require(profile.u8() == 0, "Unexpected optional profile fields");
    stars = profile.varint64();
    experience = profile.varint64();
    for (auto& count : inventory) {
      count = profile.varuint();
    }
    (void)profile.take(142);
    require(profile.u8() == 0 && profile.u8() == 0 && profile.varuint() == 0,
            "Unexpected profile settings prefix");
    gallery.clear();
    require(profile.varuint() ==
                    (wire::protocol::profile::talents ^ wire::protocol::profile::tag_xor) &&
                profile.varuint() == 14,
            "Profile must supply the native talent bitset");
    const auto talents = profile.take(profile_talents.size());
    std::copy(talents.begin(), talents.end(), profile_talents.begin());
    std::uint32_t tag = wire::protocol::profile::talents;
    for (;;) {
      const auto delta = profile.varuint() ^ wire::protocol::profile::tag_xor;
      if (!delta) break;
      tag += delta;
      wire::Reader extension(profile.take(profile.varuint()));
      if (tag == wire::protocol::profile::gallery) {
        const auto mask_size = extension.varuint();
        require(mask_size == 85, "Unexpected Mob Gallery masks");
        const auto masks = extension.take(mask_size);
        for (std::uint32_t type = 0; type < masks.size(); ++type) {
          for (std::uint32_t rarity = 0; rarity < 8; ++rarity) {
            if (masks[type] & (1u << rarity)) gallery[type * 8 + rarity] = extension.varuint();
          }
        }
      } else if (tag == wire::protocol::profile::visited_maps) {
        visited_main_maps = extension.u16();
      } else if (tag == wire::protocol::profile::selected_map) {
        (void)extension.varuint();
      } else if (tag == wire::protocol::profile::trader_used_at ||
                 tag == wire::protocol::profile::oracle_used_at ||
                 tag == wire::protocol::profile::hel_until) {
        if (extension.u8()) {
          (void)extension.f64();
        }
      } else if (tag == wire::protocol::profile::locked_shop) {
        locked_shop = florr::test::read_locked_shop(extension);
      } else if (tag == wire::protocol::profile::bonus_activated_at) {
        if (extension.u8()) {
          (void)extension.f64();
        }
      } else if (tag == wire::protocol::profile::bonus_streak) {
        (void)extension.varuint();
      } else if (tag == wire::protocol::profile::crystal_energy) {
        if (extension.u8()) {
          (void)extension.f64();
          (void)extension.varint64();
        }
      }
      require(extension.empty(), "Profile extension length mismatch");
    }
    require(profile.empty(), "Profile cursor did not reach the frozen settings terminator");
    ++profiles;
  }
  void observe(const app::Result& result) {
    closed = closed || result.close;
    for (const auto& bytes : result.frames) {
      const auto frame = codec.decode_server(bytes);
      wire::Reader envelope(frame);
      switch (envelope.u8()) {
        case transport::disconnect:
          require(result.close, "Unexpected rejection on a live session");
          break;
        case transport::world_snapshot: {
          require(envelope.varuint() == 0, "World epoch changed unexpectedly");
          tick = envelope.varuint();
          request_ack = envelope.varuint();
          const auto projection_bytes = envelope.varuint();
          const auto projection_end = envelope.position() + projection_bytes;
          const auto count = envelope.varuint();
          for (std::uint32_t byte = 0; byte < transport::snapshot_deletion_prefix_bytes; ++byte) {
            require(envelope.u8() == 0, "Unexpected deletion prefix");
          }
          deleted.clear();
          for (std::uint32_t i = 0; i < count; ++i) {
            const auto handle = envelope.u32();
            deleted.push_back(handle);
            entities.erase(handle);
          }
          read_entity_records(envelope, projection_end);
          break;
        }
        case transport::connection_token:
          connection_token = envelope.cstring(128);
          require(envelope.empty(), "Trailing resume token bytes");
          break;
        case transport::server_reliable: {
          require(envelope.varuint() == 0, "Reliable profile epoch changed");
          const auto encrypted = envelope.take(envelope.remaining());
          Bytes plaintext(encrypted.begin(), encrypted.end());
          for (std::size_t i = 0; i < plaintext.size(); ++i) {
            plaintext[i] ^= wire::reliable_payload_key[i & 255];
          }
          wire::Reader commands(plaintext);
          bool profile_seen = false;
          while (!commands.empty()) {
            require(commands.varuint() != 0, "Reliable sequence must be nonzero");
            const auto command = commands.varuint();
            if (command == server_command::identity) {
              identity = commands.cstring(128);
            } else if (command == server_command::profile) {
              profile_seen = true;
              const auto length = commands.varuint();
              read_profile(commands.take(length));
            } else if (command == server_command::settings) {
              const auto length = commands.varuint();
              const auto body = commands.take(length);
              settings = wire::parse_player_settings(
                  wire::Writer{}.varuint(length).append(body).bytes);
            } else if (command == server_command::initialize) {
              require(commands.varuint() == 0, "Native settings must initialize before restore");
            } else if (command == server_command::pickup_notice) {
              require(!profile_seen, "Pickup notice must precede its absolute profile");
              // Original collected-petal notice: type, rarity, count.
              const auto type = commands.varuint();
              const auto rarity = commands.u8();
              const auto count = commands.varuint();
              pickup_notices.push_back({type, rarity, count});
            } else if (command == server_command::craft_result) {
              const auto success = commands.u8();
              const auto type = commands.varuint();
              const auto rarity = type ? commands.u8() : std::uint8_t{};
              const auto produced = commands.varuint();
              const auto consumed = commands.varuint();
              craft_results.push_back({success, type, rarity, produced, consumed});
            } else if (command == server_command::notice) {
              notices.push_back(commands.cstring());
              (void)commands.take(3);
            } else if (!read_combat_feedback(command, commands)) {
              throw std::runtime_error("Unexpected reliable command in world integration: " +
                                       std::to_string(command));
            }
          }
          break;
        }
        default:
          throw std::runtime_error("Unexpected server envelope in world integration");
      }
    }
  }
  app::Result send(const Bytes& frame) {
    const auto result = session.receive(codec.encode_client(frame));
    observe(result);
    return result;
  }
  void identify(std::string_view token = {}) {
    const auto result = send(hello(token));
    require(!result.close && result.frames.size() == 3 && identity.size() == 64 &&
                connection_token.size() == 64,
            "Guest identification did not return its profile, world and resume token");
    const auto now = std::chrono::duration<double>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    require(entities.at(32771).world_time > now - 5 && entities.at(32771).world_time <= now + 1,
            "The native home-map selector requires a world-time singleton in Unix seconds");
  }
  void receipt(std::uint32_t value) {
    require(
        !send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(value).bytes)
             .close,
        "Valid world receipt closed the connection");
  }
  void publish(bool acknowledge = true) {
    const auto previous = tick;
    app::Publication item{&session};
    owner.publish({&item, 1}, {frozen_publication, {}});
    if (item.error) std::rethrow_exception(item.error);
    const auto& result = item.result;
    observe(result);
    if (result.close || result.frames.empty() || tick <= previous) {
      throw std::runtime_error("Live world stream did not advance: " + result.reason +
                               " previous=" + std::to_string(previous) +
                               " current=" + std::to_string(tick) + " " + session.diagnostic());
    }
    if (acknowledge) {
      receipt(tick);
    }
  }
  core::JsonValue diagnostic() const { return core::parse_json(session.diagnostic()); }
};

w::GardenMap garden() {
  return w::GardenMap::load(std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/garden.compiled.json");
}

std::shared_ptr<const w::WorldCatalog> content_catalog() {
  static const auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return catalog;
}

const sim::PlayerRecord& sole_player(const w::WorldInstance& world) {
  require(world.players().records().size() == 1, "An identity created multiple player records");
  return world.players().records().begin()->second;
}
void advance(w::WorldInstance& world, Client& client, bool acknowledge = true) {
  world.step(0.05);
  client.publish(acknowledge);
}

void ready_resume_before_simulation() {
  florr::store::Guests guests(":memory:");
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  Client primary(sessions);
  primary.identify();
  primary.send(requests({{1, client_command::ready, {1}}}));
  primary.session.disconnect();
  Client resumed(sessions);
  resumed.identity = primary.identity;
  resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(primary.connection_token).bytes);
  require(world.players().records().empty() && resumed.entities.at(32770).view_flags == 4 &&
              resumed.diagnostic().at("fullResyncs").as_integer() == 1,
          "Resume before the join step must not fabricate a flower");
  advance(world, resumed, false);
  const auto& player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(resumed.diagnostic().at("entityHandle").as_integer());
  const auto* body = world.bodies().find(player.body);
  require(body && resumed.entities.at(handle).player && resumed.entities.at(handle).x == body->position.x &&
              resumed.entities.at(32770).view_flags == 0 && resumed.request_ack == 1,
          "The queued Ready must project the actual simulation body");
  resumed.session.disconnect();
  Client rebuilt(sessions);
  rebuilt.identity = resumed.identity;
  rebuilt.send(wire::Writer{}.u8(transport::resume_hello).cstring(primary.connection_token).bytes);
  require(rebuilt.diagnostic().at("fullResyncs").as_integer() == 2 &&
              rebuilt.entities.at(handle).player && rebuilt.entities.at(32770).view_flags == 0 &&
              rebuilt.entities.at(handle).x == body->position.x,
          "Unconfirmed real baseline must rebuild the actual world");
  rebuilt.receipt(rebuilt.tick);
  advance(world, rebuilt);
  require(sole_player(world).life == player.life && rebuilt.entities.at(handle).player,
          "Resume must retain one authoritative life");
}

void pooled_world_replay() {
  florr::store::Guests guests(":memory:");
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  Client publisher(sessions);
  publisher.identify();
  publisher.receipt(publisher.tick);
  Client pooled(sessions);
  pooled.identity = publisher.identity;
  pooled.send(wire::Writer{}.u8(transport::resume_hello).cstring(publisher.connection_token).bytes);
  require(pooled.tick == 0 && pooled.session.tick().frames.empty(),
          "Secondary socket must not advance the publisher's world");
  pooled.entities = publisher.entities;
  pooled.tick = publisher.tick;
  // Leave the real Ready baseline and title-page nickname update unconfirmed.
  publisher.send(requests({{1, client_command::nickname, wire::Writer{}.cstring("Replay").bytes}}));
  pooled.send(requests({{2, client_command::ready, {1}}}));
  advance(world, publisher, false);
  const auto life = sole_player(world).life;
  const auto body = sole_player(world).body;
  const auto handle = static_cast<std::uint32_t>(publisher.diagnostic().at("entityHandle").as_integer());
  const auto previous_x = publisher.entities.at(handle).x;
  pooled.send(requests({{3, client_command::input, input(0, 100, 1)}}));
  for (int i = 0; i < 3; ++i) advance(world, publisher, false);
  require(publisher.entities.at(handle).x > previous_x,
          "Unconfirmed movement must be produced by the real simulation");
  publisher.session.disconnect();
  pooled.publish(false);
  require(pooled.entities.at(handle).x == publisher.entities.at(handle).x,
          "Publisher handoff must replay retained real position deltas");
  require(pooled.entities.at(handle).name == "Replay",
          "Publisher handoff must replay the authoritative player's name");
  require(pooled.profiles > 0, "Publisher handoff must replay unconfirmed profile updates");
  require(pooled.request_ack == 3 && pooled.diagnostic().at("fullResyncs").as_integer() == 0,
          "Publisher handoff must preserve the request ACK without rebuilding a confirmed world");
  pooled.receipt(pooled.tick);
  advance(world, pooled);
  require(sole_player(world).life == life && sole_player(world).body == body,
          "Handoff must not spawn a second life or body");
}

void rejected_ready_can_retry(const std::filesystem::path& path, bool routed) {
  florr::store::Guests guests(path);
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"garden","source":{"sha256":"test"},
    "grid":{"width":1,"height":1,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":64,"maxY":64},
    "playableRegion":{"minX":0,"minY":0,"maxX":64,"maxY":64},
    "spawn":[32,32],"collision":[],"spawnAreas":[],"checkpoints":[],
    "warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 71, content_catalog());
  const core::AccountId blocker(999);
  world.enqueue_join(blocker, core::ConnectionId(999));
  world.step(.05);
  require(world.players().find_account(blocker) != nullptr, "Spawn blocker did not join");
  app::WorldRouter router(world, content_catalog(), 1);
  app::Sessions sessions(guests, &world, {}, routed ? &router : nullptr);
  Client initial(sessions);
  initial.identify();
  initial.send(requests({{1, client_command::ready, {1}}}));
  initial.publish();
  require(initial.diagnostic().at("playing").as_bool(),
          "Publication before simulation must preserve the queued Ready request");
  initial.session.disconnect();
  Client client(sessions);
  client.identity = initial.identity;
  require(
      !client.send(
                 wire::Writer{}.u8(transport::resume_hello).cstring(initial.connection_token).bytes)
              .close &&
          client.diagnostic().at("playing").as_bool(),
      "Reconnect before simulation must preserve the queued Ready request");
  advance(world, client);
  require(!client.diagnostic().at("playing").as_bool() &&
              client.diagnostic().at("life").as_integer() == 0 &&
              (client.entities.at(32770).view_flags & 4) != 0,
          "Rejected spawn must return to the native Ready state");
  client.send(requests({{2, client_command::ready, {1}}}));
  advance(world, client);
  require(!client.diagnostic().at("playing").as_bool(),
          "A second blocked Ready must remain retryable");
  world.expire_account(blocker);
  client.send(requests({{3, client_command::ready, {1}}}));
  advance(world, client);
  const auto* joined = world.players().find_account(client.session.account());
  require(joined != nullptr, "Ready retry did not create a player record");
  const auto player = *joined;
  require(client.diagnostic().at("playing").as_bool() && player.phase == sim::PlayerPhase::alive &&
              player.life.valid() && world.players().live_count() == 1 &&
              (client.entities.at(32770).view_flags & 4) == 0 &&
              client.diagnostic().at("life").as_integer() ==
                  static_cast<std::int64_t>(player.life.value()),
          "Ready after freeing the spawn must create and project one live body");
  client.send(requests({{4, client_command::leave_run, {}}}));
  advance(world, client);
  world.enqueue_join(blocker, core::ConnectionId(999));
  world.step(.05);
  client.send(requests({{5, client_command::ready, {1}}}));
  advance(world, client);
  require(!client.diagnostic().at("playing").as_bool() &&
              client.diagnostic().at("life").as_integer() == 0,
          "A rejected reentry must not reuse the departed life");
  world.expire_account(blocker);
  client.send(requests({{6, client_command::ready, {1}}}));
  advance(world, client);
  joined = world.players().find_account(client.session.account());
  require(joined && joined->phase == sim::PlayerPhase::alive && joined->life != player.life &&
              world.players().live_count() == 1,
          "A rejected reentry must allow the next Ready without leaving again");
}

void ready_input_death_continue(w::WorldInstance& world, Client& client) {
  client.identify();
  require(client.inventory[10] == 5 && client.inventory[50] == 1 &&
              std::accumulate(client.inventory.begin(), client.inventory.end(), std::uint64_t{}) == 6,
          "Initial profile must contain exactly five Common Basic and one Common Rose");
  client.receipt(client.tick);
  require(world.players().records().empty(), "Identification spawned before the original Ready request");
  require(!client.send(requests({{1, client_command::ready, {1}}})).close, "Ready request failed");
  advance(world, client);
  const auto life = sole_player(world).life;
  const auto entity = sole_player(world).body;
  const auto handle = client.diagnostic().at("entityHandle").as_integer();
  const auto before = world.bodies().find(entity)->position;
  require(sole_player(world).phase == sim::PlayerPhase::alive &&
              client.diagnostic().at("life").as_integer() == static_cast<std::int64_t>(life.value()),
          "Ready did not join the real world and bind projection to its life");
  require(client.entities.at(handle).orbit_speed == 2.5f,
          "Initial player projection must initialize the original rotation dial");

  client.send(requests({{2, client_command::input, input(0, 100, 5, 0)}}));
  advance(world, client);
  require(world.bodies().find(entity)->position.x > before.x && sole_player(world).attack &&
              std::abs(sole_player(world).orbit_speed_control - .3) < 1e-12 &&
              client.entities.at(handle).orbit_speed == .75f &&
              client.request_ack == 2,
          "Input command did not retain movement, attack and native rotation control");

  world.enqueue_kill(life);
  advance(world, client);
  const auto corpse = world.bodies().find(entity)->position;
  require(sole_player(world).phase == sim::PlayerPhase::dead &&
              world.profile(entity)->health == 0 && world.bodies().find(entity) != nullptr,
          "Death must retain a zero-health body for the original Continue UI");
  require(client.entities.at(static_cast<std::uint32_t>(handle)).render_layer == 6,
          "A dead flower must move below loot and living mobs");
  client.send(requests({{3, client_command::input, input(0, 100, 5)}}));
  advance(world, client);
  require(world.bodies().find(entity)->position == corpse && !sole_player(world).attack,
          "Dead input moved the corpse or kept attack active");

  // Continue queues continue_after_death and leave_run, which can reach different ticks.
  client.send(requests({{4, client_command::continue_after_death, {}}}));
  advance(world, client);
  require(client.request_ack == 4 && !client.diagnostic().at("playing").as_bool() &&
              sole_player(world).phase == sim::PlayerPhase::departed && !world.bodies().find(entity),
          "Continue did not immediately leave the dead life and return to Ready");
  require(client.diagnostic().at("entityHandle").as_integer() == handle + 32768 &&
              std::find(client.deleted.begin(), client.deleted.end(), static_cast<std::uint32_t>(handle)) !=
                  client.deleted.end(),
          "Continue did not delete the dead wire generation");
  client.send(requests({{5, client_command::leave_run, {}}}));
  advance(world, client);
  require(client.request_ack == 5 && world.players().live_count() == 0 &&
              client.diagnostic().at("entityHandle").as_integer() == handle + 32768,
          "Continue's follow-up exit request changed the departed life");

  client.send(requests({{6, client_command::ready, {1}}}));
  advance(world, client);
  const auto reborn = sole_player(world).body;
  const auto new_life = sole_player(world).life;
  require(sole_player(world).phase == sim::PlayerPhase::alive && new_life != life &&
              reborn != entity && world.profile(reborn)->health == world.profile(reborn)->max_health &&
              client.diagnostic().at("entityHandle").as_integer() == handle + 32768,
          "Ready did not create a new full-health life after Continue");
  const auto reborn_position = world.bodies().find(reborn)->position;
  client.send(requests({{3, client_command::input, input(0, 100, 5)}}));
  advance(world, client);
  require(world.bodies().find(reborn)->position == reborn_position &&
              sole_player(world).life == new_life && client.request_ack == 6,
          "Replayed dead-life input contaminated the reborn life");
  const sim::PlayerInput stale{999, 5, 0, 100, 255, 1};
  world.enqueue_input(sole_player(world).controller, life, stale);
  advance(world, client);
  require(world.bodies().find(reborn)->position == reborn_position,
          "A delayed old LifeId input acquired the new body");
}

void crowded_map_publish(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(1), garden(), 37, content_catalog());
  app::WorldRouter router(world, content_catalog(), 2);
  app::Sessions sessions(guests, &world, "crowded/1", &router);
  world.enqueue_fixture("empty");
  world.step(.05);
  std::deque<Client> clients;
  for (int i = 0; i < 32; ++i) {
    auto& client = clients.emplace_back(sessions);
    client.identify();
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}},
                          {2, client_command::input, input(0, 0, 5)}}));
  }
  // Inputs sent before the first life is bound are released by publication
  // and must be visible to the next step, including across worker boundaries.
  for (int step = 0; step < 2; ++step) {
    router.step(.05);
    std::vector<app::Publication> batch;
    for (auto& client : clients) batch.push_back({&client.session});
    sessions.publish(batch, {frozen_publication, {}});
    require(router.worker_threads() == 2, "Crowded single map did not use the projection pool");
    for (std::size_t i = 0; i < clients.size(); ++i) {
      if (batch[i].error) std::rethrow_exception(batch[i].error);
      auto& client = clients[i];
      client.observe(batch[i].result);
      client.receipt(client.tick);
      const auto flowers = std::ranges::count_if(client.entities, [](const auto& entry) {
        return entry.second.player;
      });
      require(static_cast<std::size_t>(flowers) == clients.size(),
              "Concurrent observers lost a flower in the shared view");
      if (step == 1) {
        const auto* player = world.players().find_account(client.session.account());
        require(player && player->attack, "Publication lost a queued pre-spawn input");
      }
    }
  }
}

void player_face_visibility(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(17), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions), observer(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto body = sole_player(world).body;
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  actor.publish();
  const auto check_face = [&](std::uint16_t actions, std::uint8_t gaze) {
    const auto& face = actor.entities.at(handle);
    require(face.actions == actions && face.gaze == gaze && face.angle == 0,
            "Controlled flower did not receive upright expression and independent gaze");
    require(std::ranges::any_of(observer.entities, [&](const auto& item) {
              return item.second.player && item.second.actions == actions &&
                     item.second.gaze == gaze && item.second.angle == 0;
            }), "Other player did not receive the flower's expression and gaze");
  };
  check_face(0, 0);
  const auto publish_both = [&] {
    world.step(0.05);
    app::Publication batch[]{{&actor.session}, {&observer.session}};
    sessions.publish(batch, {frozen_publication, {}});
    for (const auto& item : batch) {
      if (item.error) std::rethrow_exception(item.error);
    }
    actor.observe(batch[0].result);
    observer.observe(batch[1].result);
    actor.receipt(actor.tick);
    observer.receipt(observer.tick);
  };
  const auto* flower = world.bodies().find(body);
  world.spawn_drop(w::Petal::basic, w::Rarity::common, flower->position + core::Vec2{200, 0},
                   world.profile(body)->owner, 17);
  actor.send(requests({{2, client_command::input, input(1.57079632679f, 100, 5)}}));
  publish_both();
  const auto private_drop = [](const auto& entry) {
    return entry.second.drop && entry.second.drop_count == 17;
  };
  require(std::ranges::any_of(actor.entities, private_drop) &&
              std::ranges::none_of(observer.entities, private_drop),
          "Shared interest views leaked or suppressed a private drop");
  check_face(1, 64);
  const auto stopped = world.bodies().find(body)->position;
  actor.send(requests({{3, client_command::input, input(1.57079632679f, 0, 6)}}));
  publish_both();
  require(world.bodies().find(body)->position == stopped,
          "Stationary expression test unexpectedly moved the player");
  check_face(2, 64);
  actor.send(requests({{4, client_command::input, input(3.14159265359f, 100, 7)}}));
  publish_both();
  check_face(3, 128);
  actor.send(requests({{5, client_command::input, input(3.14159265359f, 0, 4)}}));
  publish_both();
  check_face(0, 128);
  for (const auto kind : {w::Mob::mecha_flower, w::Mob::gambler, w::Mob::digger}) {
    const auto mob = world.spawn_mob_from_catalog(kind, w::Rarity::common,
        world.bodies().find(body)->position + core::Vec2{300, 0});
    world.profile(mob)->damage = 0;
    world.profile(mob)->status.slow_factor = 0;
    world.profile(mob)->status.slow_until = 10000;
    publish_both();
    for (const auto* viewer : {&actor, &observer}) {
      require(std::ranges::any_of(viewer->entities, [&](const auto& item) {
                return item.second.mob_type == w::client_mob(kind) &&
                       item.second.name.empty() && !item.second.has_name_component;
              }), "Flower-shaped mobs must omit component 15 (name) so native Alt player pointers ignore them");
    }
  }
  {
    const auto ghost = world.spawn_mob_from_catalog(w::Mob::ghost, w::Rarity::rare,
        world.bodies().find(body)->position + core::Vec2{300, 0});
    world.profile(ghost)->damage = 0;
    world.profile(ghost)->status.slow_factor = 0;
    world.profile(ghost)->status.slow_until = 10000;
    const auto sees_ghost = [&](const Client& viewer) {
      return std::ranges::any_of(viewer.entities, [&](const auto& item) {
        return item.second.mob_type == w::client_mob(w::Mob::ghost);
      });
    };
    const auto ghost_basic_count = [&](const Client& viewer) {
      std::uint32_t ghost_handle = 0;
      for (const auto& [h, entity] : viewer.entities) {
        if (entity.mob_type == w::client_mob(w::Mob::ghost)) {
          ghost_handle = h;
          break;
        }
      }
      std::size_t count = 0;
      for (const auto& [h, entity] : viewer.entities) {
        (void)h;
        if (entity.petal_type == w::client_petal(w::Petal::basic) &&
            (ghost_handle == 0 || entity.petal_owner == ghost_handle)) {
          if (entity.petal_owner != handle) ++count;
        }
      }
      return count;
    };
    publish_both();
    require(!sees_ghost(actor) && !sees_ghost(observer) &&
                ghost_basic_count(actor) == 0 && ghost_basic_count(observer) == 0,
            "Ghost and its Basic petals must remain hidden from players without Paranormal Goggles");
    w::Loadout weak_goggles{};
    weak_goggles[0] = {w::Petal::goggles, w::Rarity::common};
    world.enqueue_loadout(actor.session.account(), weak_goggles);
    publish_both();
    require(!sees_ghost(actor) && !sees_ghost(observer) && ghost_basic_count(actor) == 0,
            "Lower-rarity Goggles must not reveal a higher-rarity Ghost or its Basic petals");
    w::Loadout matching_goggles{};
    matching_goggles[0] = {w::Petal::goggles, w::Rarity::rare};
    world.enqueue_loadout(actor.session.account(), matching_goggles);
    publish_both();
    require(std::ranges::any_of(actor.entities, [&](const auto& item) {
              return item.second.mob_type == w::client_mob(w::Mob::ghost) &&
                     item.second.name.empty() && !item.second.has_name_component;
            }), "Matching-rarity Goggles must reveal Ghost without component 15 (name)");
    require(ghost_basic_count(actor) == 7,
            "Matching-rarity Goggles must reveal Rare Ghost's 7 orbiting Basic petals");
    require(!sees_ghost(observer) && ghost_basic_count(observer) == 0,
            "Ghost and its Basic petals must stay hidden from another observer without Goggles");
    world.enqueue_loadout(actor.session.account(), {});
    publish_both();
    require(!sees_ghost(actor) && ghost_basic_count(actor) == 0,
            "Unequipping Goggles must hide Ghost and its Basic petals again");
  }
  require(actor.entities.at(handle).has_name_component,
          "Real player entities must retain component 15 (name)");
}

void projection_arrivals(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(14), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  world.set_gameplay_tuning(core::GameplayTuning::recorded_vanilla());
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);

  const auto player_handle =
      static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  require((client.entities.at(player_handle).effect_flags & 32) != 0 &&
              client.entities.at(player_handle).status_labels.empty(),
          "Entry immunity must project the native yellow bar without a talent label");
  require(std::ranges::none_of(client.entities,
              [](const auto& entry) { return entry.second.petal; }),
          "Entry petals must start recharging instead of appearing immediately");
  for (unsigned tick = 0; tick < 100 && std::ranges::none_of(client.entities,
           [](const auto& entry) { return entry.second.petal; }); ++tick)
    advance(world, client);
  const auto& player = client.entities.at(player_handle);
  std::map<std::uint32_t, core::Vec2> petals;
  for (const auto& [handle, entity] : client.entities) {
    if (!entity.petal) continue;
    const auto distance = std::hypot(entity.x - player.x, entity.y - player.y);
    // A zero-velocity spring toward radius65 overshoots on its first native
    // 50ms update: (.007 * 65^2 / 900 * 50) * 125 * (1 - .992^50).
    // The tolerance covers two float32 coordinates at this map's position.
    constexpr double first_step_distance = 67.93158847650695;
    require(entity.full && !entity.arriving &&
                std::abs(distance - first_step_distance) < .003,
            "New petal did not project the first 50ms spring endpoint");
    petals.emplace(handle, core::Vec2{entity.x, entity.y});
  }
  require(petals.size() == 5, "Initial loadout did not install five petal entities");
  std::map<unsigned, std::uint32_t> linked_slots;
  for (const auto& [handle, entity] : client.entities) {
    if (entity.slot_petals[0]) {
      require(petals.contains(entity.slot_petals[0]), "Live icon linked to an unknown petal");
      linked_slots.emplace(entity.petal_slot, handle);
    }
  }
  require(linked_slots.size() == 5, "Each active slot needs a Live icons link");

  advance(world, client);
  std::size_t moved{};
  for (const auto& [handle, previous] : petals) {
    const auto& entity = client.entities.at(handle);
    moved += std::hypot(entity.x - previous.x, entity.y - previous.y) > .01;
  }
  require(moved == petals.size(),
          "Following tick did not advance the recharge springs");

  const auto broken = world.petal_states().front();
  world.profile(broken.entity)->health = 0;
  advance(world, client);
  for (const auto& [slot, handle] : linked_slots) {
    require((client.entities.at(handle).slot_petals[0] == 0) == (slot == broken.loadout_slot),
            "Breaking a petal must clear only its own Live icons link");
  }

  world.enqueue_fixture("drop");
  advance(world, client);
  std::size_t arriving_drops{};
  for (const auto& [handle, entity] : client.entities) {
    (void)handle;
    arriving_drops += entity.drop && entity.full && entity.arriving;
  }
  require(arriving_drops == 1, "New loot did not use the f1412 arrival header");

  const auto position = world.bodies().find(sole_player(world).body)->position;
  const auto mob = world.spawn_mob(w::Mob::rock, position + core::Vec2{300, 0}, 30, 100);
  advance(world, client);
  const auto visible_mob = std::ranges::find_if(client.entities, [](const auto& entry) {
    return entry.second.mob_type == w::client_mob(w::Mob::rock);
  });
  require(visible_mob != client.entities.end() && visible_mob->second.render_layer == 9 &&
              visible_mob->second.health == 255 && visible_mob->second.health_flags == 2,
          "Rock uses the recorded ground-object layer with native health bars");
  const auto mob_handle = visible_mob->first;
  world.profile(mob)->health = 0;
  advance(world, client);
  const auto& fading_mob = client.entities.at(mob_handle);
  require(fading_mob.health == 0 && fading_mob.health_flags == 0 &&
              (fading_mob.style_flags & 1) != 0,
          "A dying mob must clear its bar in the same update that starts its native fade");
  for (int tick = 0; tick < 9; ++tick) advance(world, client);
  require(!client.entities.contains(mob_handle), "The faded mob must release its wire handle");
}

void leech_health_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(43), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  world.enqueue_fixture("recorded-ocean-jungle");
  advance(world, client);

  const auto check = [&](std::uint8_t health) {
    unsigned heads{}, bodies{};
    for (const auto& [handle, entity] : client.entities) {
      (void)handle;
      if (entity.mob_type == w::client_mob(w::Mob::leech)) {
        ++heads;
        require(entity.health == health && entity.health_flags == 2,
                "Leech head must retain its native health bar");
      } else if (entity.mob_type == w::client_mob(w::Mob::leech_body)) {
        ++bodies;
        require(entity.health == health && entity.health_flags == 4,
                "Leech bodies must share health without native bars or rarity labels");
      }
    }
    require(heads == 1 && bodies == 10, "Leech projection must retain the entire native chain");
  };
  check(255);
  core::EntityId head;
  for (const auto& body : world.bodies().snapshot()) {
    if (world.profile(body.id)->mob == w::Mob::leech) head = body.id;
  }
  require(head.valid(), "Leech health test is missing its authoritative head");
  auto* profile = world.profile(head);
  profile->health = profile->max_health / 2;
  advance(world, client);
  check(127);
}

void petal_damage_feedback(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(24), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto& player = sole_player(world);
  world.enqueue_loadout(player.account, {});
  advance(world, client);

  const auto point = world.bodies().find(player.body)->position + core::Vec2{200, 0};
  const auto petal = world.spawn_entity(w::EntityKind::petal, "Basic", point, 3, 20,
                                       player.account, player.life);
  auto* source = world.profile(petal);
  source->petal = w::Petal::basic;
  source->orbit = true;
  source->health = 10;
  source->damage = 20;
  source->armor = 2;
  const auto mob = world.spawn_mob(w::Mob::rock, point, 5, 100);
  world.profile(mob)->damage = 7;
  world.profile(mob)->armor = 3;
  client.publish();
  std::uint32_t petal_handle{}, mob_handle{};
  for (const auto& [handle, entity] : client.entities) {
    if (std::hypot(entity.x - point.x, entity.y - point.y) > 1) continue;
    if (entity.petal) petal_handle = handle;
    if (entity.mob_type == w::client_mob(w::Mob::rock)) mob_handle = handle;
  }
  require(petal_handle && mob_handle, "Combat targets were not projected before their collision");

  for (const double expected : {9.0}) {
    client.hit_flashes.clear();
    client.damage_numbers.clear();
    // The slotless contact fixture is pushed out on each hit. Force a new
    // overlap so this test continues to isolate native damage feedback.
    world.bodies().find(petal)->position = point;
    advance(world, client);
    require(client.damage_numbers.size() == 1 && client.damage_numbers.contains(mob_handle) &&
                std::abs(client.damage_numbers.at(mob_handle) - expected) < 1e-6,
            "The mob damage number sums both health-scaled hits before the petal breaks");
    require(std::ranges::find(client.hit_flashes, petal_handle) != client.hit_flashes.end() &&
                std::ranges::find(client.hit_flashes, mob_handle) != client.hit_flashes.end(),
            "Petal and mob damage must retain their native hit flash");
  }
  require(!world.profile(petal) && (client.entities.at(petal_handle).style_flags & 1),
          "A broken petal must fade without receiving a damage number on its last hit");
  client.hit_flashes.clear();
  client.damage_numbers.clear();
  client.publish();
  require(client.hit_flashes.empty() && client.damage_numbers.empty(),
          "Publishing the same combat state must not replay damage feedback");
}

void recorded_damage_feedback(const std::filesystem::path& directory) {
  struct Case {
    const char* name;
    double damage, max_health, remaining_health, second_damage;
    std::uint8_t flash;
  };
  // Jungle seq24915, Ocean-2 seq27588, Jungle seq16817 and seq13595.
  const std::array<Case, 4> cases{{
      {"truncate", 11136.9921875, 189540, 189540, 0, 14},
      {"zero", 804.1620483398438, 315900, 315900, 0, 0},
      {"overkill", 22807.412109375, 162000, 100, 0, 35},
      {"multiple", 1912.3026123046875, 19440, 2100, 4460.26123046875, 25},
  }};
  for (const auto& sample : cases) {
    florr::store::Guests guests(directory / (std::string("recorded-damage-") + sample.name + ".sqlite"));
    w::WorldInstance world(core::WorldInstanceId(25), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}}}));
    advance(world, client);
    const auto& player = sole_player(world);
    world.enqueue_loadout(player.account, {});
    advance(world, client);
    const auto point = world.bodies().find(player.body)->position + core::Vec2{200, 0};
    std::vector<core::EntityId> sources;
    for (const double damage : {sample.damage, sample.second_damage}) {
      if (damage <= 0) continue;
      // Reproduce the recorded individual hits for the projection/rounding
      // assertions. A one-shot source avoids generating a fresh ten-hit petal
      // volley when the historical target has zero retaliation damage.
      const auto petal = world.spawn_entity(w::EntityKind::projectile, "recorded hit", point, 3, 100,
                                           player.account, player.life);
      auto* source = world.profile(petal);
      source->petal = w::Petal::basic;
      source->lifetime = 1;
      sources.push_back(petal);
    }
    // Freed equipment slots may be reused in reverse order. Assign the
    // recorded hit order to the authority's stable source ordering.
    std::ranges::sort(sources);
    for (std::size_t i = 0; i < sources.size(); ++i)
      world.profile(sources[i])->damage = i == 0 ? sample.damage : sample.second_damage;
    const auto mob = world.spawn_mob(w::Mob::rock, point, 5, sample.max_health);
    world.profile(mob)->health = sample.remaining_health;
    world.profile(mob)->damage = 0;
    world.profile(mob)->armor = 0;
    // Recorded lethal hits have a living baseline (Jungle seq16807 precedes
    // seq16817). Retain that entity for the native death fade and final number.
    if (sample.damage + sample.second_damage >= sample.remaining_health) client.publish();
    const auto cursor = world.event_cursor();
    // Nonlethal hits deliberately precede the mob's first projection: native
    // combat text must follow the entity update so the client can resolve it.
    advance(world, client);
    std::uint32_t handle{};
    for (const auto& [candidate, entity] : client.entities) {
      if (entity.mob_type == w::client_mob(w::Mob::rock)) handle = candidate;
    }
    if (!handle || client.damage_before_entity) {
      throw std::runtime_error(std::string(sample.name) +
                               ": damage target was not projected before its number, handle=" +
                               std::to_string(handle));
    }
    const std::vector<double> expected_hits = sample.second_damage > 0
        ? std::vector<double>{sample.damage, sample.second_damage}
        : std::vector<double>{sample.damage};
    if (client.damage_hits.size() != 1 || !client.damage_hits.contains(handle) ||
        client.damage_hits.at(handle) != expected_hits) {
      std::string amounts;
      for (const auto& [target, values] : client.damage_hits) {
        amounts += " handle" + std::to_string(target) + ':';
        for (const auto value : values) amounts += ' ' + std::to_string(value);
      }
      throw std::runtime_error(std::string(sample.name) +
                               ": native numbers lost/reordered a complete hit:" + amounts);
    }
    require(client.hit_flash_amounts.at(handle) == std::vector<std::uint8_t>{sample.flash},
            "A projection must flash the first complete hit once, with recorded amount");
    std::size_t hits{};
    double health_loss{};
    for (auto event = world.events_after(cursor); event != world.events().end(); ++event) {
      const auto* health = event->get<w::event::HealthChange>();
      if (event->entity != mob || !health || health->delta >= 0) continue;
      require(hits < expected_hits.size() &&
                  std::abs(health->hit.damage - expected_hits[hits]) < 1e-6,
              "Combat events must retain damage before clipping it to remaining health");
      health_loss -= health->delta;
      ++hits;
    }
    require(hits == expected_hits.size() &&
                std::abs(health_loss - std::min(sample.remaining_health,
                                               sample.damage + sample.second_damage)) < 1e-6,
            "Health accounting must still use actual health loss");
    client.hit_flashes.clear();
    client.damage_numbers.clear();
    client.publish();
    require(client.hit_flashes.empty() && client.damage_numbers.empty(),
            "An unchanged projection must not replay damage numbers or flashes");
  }
}

void shield_and_undead_damage_feedback(const std::filesystem::path& directory) {
  struct Case {
    const char* name;
    w::Mob mob;
    double health, shield;
    bool undead;
    double remaining_health, remaining_shield;
  };
  const std::array<Case, 5> cases{{
      {"full-shield", w::Mob::shell, 1000, 200, false, 1000, 107},
      {"partial-shield", w::Mob::shell, 1000, 50, false, 957, 0},
      {"undead", w::Mob::beetle_mummy, 1, 0, true, 1, 0},
      {"undead-trigger", w::Mob::beetle_mummy, 50, 0, false, 1, 0},
      {"undead-one-hp", w::Mob::beetle_mummy, 1, 0, false, 1, 0},
  }};
  for (const auto& sample : cases) {
    florr::store::Guests guests(directory / (std::string("damage-") + sample.name + ".sqlite"));
    w::WorldInstance world(core::WorldInstanceId(41), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}}}));
    advance(world, client);
    const auto player = sole_player(world);
    world.enqueue_loadout(player.account, {});
    advance(world, client);
    const auto point = world.bodies().find(player.body)->position + core::Vec2{300, 0};
    const auto mob = world.spawn_mob(sample.mob, point, 25, 1000);
    auto* target = world.profile(mob);
    target->health = sample.health;
    target->damage = 0;
    target->armor = 7;
    target->status.shield = target->status.shield_max = sample.shield;
    if (sample.undead) {
      target->status.undead_until = world.elapsed() + 20;
      target->status.undead_duration = 20;
    }
    client.publish();
    std::uint32_t handle{};
    for (const auto& [candidate, entity] : client.entities) {
      if (entity.mob_type == w::client_mob(sample.mob)) handle = candidate;
    }
    require(handle, "Shield and Undead damage targets must have a native baseline");
    const auto projectile = world.spawn_entity(w::EntityKind::projectile, "damage feedback",
                                                point, 100, 100, player.account, player.life);
    auto* source = world.profile(projectile);
    source->petal = w::Petal::basic;
    source->lifetime = 1;
    source->damage = 100;
    advance(world, client);
    require(client.damage_hits[handle] == std::vector<double>{93},
            "Native damage must retain the Armor-adjusted hit before Shield and Undead");
    require(world.profile(mob) &&
                std::abs(world.profile(mob)->health - sample.remaining_health) < 1e-6 &&
                std::abs(world.profile(mob)->status.shield - sample.remaining_shield) < 1e-6,
            "Damage feedback must preserve Shield absorption and Undead health accounting");
    client.damage_numbers.clear();
    client.hit_flashes.clear();
    client.publish();
    require(client.damage_numbers.empty() && client.hit_flashes.empty(),
            "Shield and Undead feedback must not replay on an unchanged projection");
  }
}

void target_dummy_personal_feedback(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(26), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client first(sessions), second(sessions);
  for (auto* client : {&first, &second}) {
    client->identify();
    client->receipt(client->tick);
    client->send(requests({{1, client_command::ready, {1}}}));
    advance(world, *client);
    world.enqueue_loadout(client->session.account(), {});
  }
  world.step(.05);
  first.publish();
  second.publish();
  const auto point = world.spawn_point() + core::Vec2{200, 0};
  const auto dummy = world.spawn_mob(w::Mob::rock, point, 25, 1e9);
  world.profile(dummy)->map_object = w::MapObjectKind::target_dummy;
  const auto rock_point = point + core::Vec2{200, 0};
  const auto rock = world.spawn_mob(w::Mob::rock, rock_point, 25, 1e9);
  for (const auto target : {dummy, rock}) {
    world.profile(target)->damage = 0;
    world.profile(target)->armor = 0;
  }
  const auto hit = [&](Client& owner, core::Vec2 position, double damage) {
    const auto* player = world.players().find_account(owner.session.account());
    const auto source = world.spawn_entity(w::EntityKind::projectile, "dummy hit", position,
                                           3, 100, player->account, player->life);
    auto* profile = world.profile(source);
    profile->petal = w::Petal::basic;
    profile->lifetime = 1;
    profile->damage = damage;
  };
  // Hits precede the first appearance, exercising the new-entity feedback path.
  hit(first, point, 10);
  hit(second, point, 30);
  hit(first, rock_point, 2);
  hit(second, rock_point, 3);
  world.step(.05);
  first.publish();
  second.publish();
  const auto handle_for = [](const Client& client, std::uint32_t type) {
    for (const auto& [handle, entity] : client.entities)
      if (entity.mob_type == type) return handle;
    throw std::runtime_error("Missing dummy feedback target");
  };
  for (const auto* client : {&first, &second}) {
    const auto dummy_handle = handle_for(*client, 57);
    const auto rock_handle = handle_for(*client, w::client_mob(w::Mob::rock));
    require(client->entities.at(dummy_handle).target_dummy &&
                !client->entities.at(rock_handle).target_dummy,
            "Only the dummy must install the native statistics component");
    require(client->damage_hits.at(dummy_handle) ==
                std::vector<double>{client == &first ? 10.0 : 30.0} &&
                client->damage_numbers.at(rock_handle) == (client == &first ? 2 : 3) &&
                !client->damage_before_entity &&
                std::ranges::find(client->hit_flashes, dummy_handle) != client->hit_flashes.end(),
            "Only the viewer's outgoing damage may produce mob or dummy numbers");
  }
  second.hit_flashes.clear();
  hit(first, point, 7);
  world.step(.05);
  first.publish();
  second.publish();
  require(first.damage_hits.at(handle_for(first, 57)) == std::vector<double>{10, 7} &&
              second.damage_hits.at(handle_for(second, 57)) == std::vector<double>{30} &&
              std::ranges::find(second.hit_flashes, handle_for(second, 57)) !=
                  second.hit_flashes.end(),
          "Another player's later hit changed the dummy's personal statistics");
  first.damage_hits.clear();
  second.damage_hits.clear();
  first.publish();
  second.publish();
  require(first.damage_hits.empty() && second.damage_hits.empty(),
          "Dummy statistics must not count unchanged projection replays");
}

void petal_healing_feedback(const std::filesystem::path& path) {
  for (const auto kind : {w::Petal::rose, w::Petal::dahlia, w::Petal::fang,
                          w::Petal::shell, w::Petal::leaf, w::Petal::yucca}) {
    florr::store::Guests guests(path.string() + "-" + std::string(w::petal_sid(kind)));
    w::WorldInstance world(core::WorldInstanceId(25), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}}}));
    advance(world, client);
    const auto& player = sole_player(world);
    world.enqueue_loadout(player.account, {});
    advance(world, client);
    auto rules = world.combat_rules();
    rules.orbit_speed = .001;
    rules.neutral_radius = 200;
    world.set_combat_rules(rules);
    const auto center = world.bodies().find(player.body)->position;
    auto* flower = world.profile(player.body);
    flower->health = flower->max_health - 1.25;
    flower->status.healing_debuffs.emplace_back(.5, world.elapsed() + 10);
    world.spawn_petal_from_catalog(player.life, w::Petal::amulet, w::Rarity::rare,
                                   center, 200, 3.14);
    const auto petal = world.spawn_petal_from_catalog(player.life, kind, w::Rarity::rare,
                                                     center, 200, 0);
    if (kind == w::Petal::fang) {
      const auto point = center + core::Vec2{200, 0};
      world.bodies().find(petal)->position = point;
      const auto mob = world.spawn_mob(w::Mob::rock, point + core::Vec2{0, -25}, 20, 100000);
      world.profile(mob)->damage = 0;
      world.profile(mob)->armor = 0;
    } else if (kind == w::Petal::yucca) {
      world.enqueue_input(player.controller, player.life,
          {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit),
           0.0, 0, 255, 1});
    }
    client.publish();
    client.hit_flashes.clear();
    client.healing_numbers.clear();
    for (unsigned step = 0; step < 80; ++step) advance(world, client);

    const bool instant = kind == w::Petal::rose || kind == w::Petal::dahlia || kind == w::Petal::fang;
    if (instant) {
      require(client.healing_numbers.size() == 1 && client.healing_numbers.contains(32769) &&
                  std::abs(client.healing_numbers.at(32769) - 1.25) < 1e-6,
              "Rose, Dahlia and Fang must publish actual healing as native pink numbers");
      require(std::abs(flower->health - flower->max_health) < 1e-6 && flower->status.shield > 0,
              "Overhealing converted to Amulet shield must stay out of the healing amount");
      require(std::ranges::find(client.hit_flashes, 32769) == client.hit_flashes.end(),
              "Healing must not produce a damage hit flash on its recipient");
    } else {
      require(client.healing_numbers.empty(), "Shield and continuous healing must not publish healing numbers");
      require(kind == w::Petal::shell ? flower->status.shield > 0
                                     : std::abs(flower->health - flower->max_health) < 1e-6,
              "Shield and continuous healing must still apply their normal effects");
    }
    client.healing_numbers.clear();
    client.publish();
    require(client.healing_numbers.empty(), "Publishing the same state must not replay healing feedback");
  }
}

void equipped_lightning_projection(const std::filesystem::path& directory) {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual}) {
    florr::store::Guests guests(directory / ("equipped-lightning-" +
        std::to_string(w::client_rarity(rarity)) + ".sqlite"));
    w::WorldInstance world(core::WorldInstanceId(28), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}}}));
    advance(world, client);
    const auto& player = sole_player(world);
    w::Loadout loadout{};
    loadout[0] = {w::Petal::lightning, rarity};
    world.enqueue_loadout(player.account, loadout);
    world.enqueue_fixture("empty");
    advance(world, client);
    const auto source = world.petal_states().front().entity;
    const auto point = world.bodies().find(player.body)->position + core::Vec2{200, 0};
    world.bodies().find(source)->position = point;
    std::vector<core::EntityId> targets;
    for (unsigned index = 0; index < 3; ++index) {
      const auto target =
          world.spawn_mob(w::Mob::rock, point + core::Vec2{index * 200.0, 0}, 5, 1000);
      world.profile(target)->damage = 0;
      world.profile(target)->armor = 0;
      targets.push_back(target);
    }
    client.publish();
    const auto cursor = world.event_cursor();
    advance(world, client);
    const auto* rules = &*content_catalog()->petal(w::Petal::lightning).rarities[rarity];
    const auto bounces = static_cast<std::size_t>(w::rarity_attribute(rules, "bounces", 0));
    const double damage = w::rarity_attribute(rules, "lightning", 0);
    std::vector<std::array<float, 4>> expected;
    for (auto event = world.events_after(cursor); event != world.events().end(); ++event) {
      const auto* arc = event->get<w::event::LightningArc>();
      if (!arc) continue;
      expected.push_back({static_cast<float>(arc->from.x),
                          static_cast<float>(arc->from.y),
                          static_cast<float>(event->position.x),
                          static_cast<float>(event->position.y)});
    }
    require(!world.profile(source) && expected.size() == bounces &&
                client.lightning_arcs == expected,
            "Equipped Lightning must emit every original arc after its source breaks");
    for (std::size_t index = 0; index < targets.size(); ++index) {
      require(std::abs(world.profile(targets[index])->health -
                       (index < bounces ? 1000 - damage : 1000)) < 1e-6,
              "Equipped Lightning's native effects must accompany real catalog damage");
    }
  }
}

void recorded_native_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(15), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  world.enqueue_fixture("recorded-native");
  advance(world, client);

  const std::array<std::uint32_t, 3> sources{36, 11, 27};
  const std::array<float, 3> radii{16.2f, 16.5f, 10.5f};
  const std::array<std::uint8_t, 3> types{1, 2, 5};
  for (std::size_t index = 0; index < types.size(); ++index) {
    const auto effect = std::find_if(client.entities.begin(), client.entities.end(),
        [&](const auto& entry) { return entry.second.projectile_type == types[index]; });
    require(effect != client.entities.end(), "Recorded native projectile was not projected");
    const auto& entity = effect->second;
    require(!entity.petal && entity.render_layer == (types[index] == 5 ? 11 : 14) &&
                std::abs(entity.radius - radii[index]) < 0.0001 &&
                entity.projectile_source &&
                client.entities.at(entity.projectile_source).mob_type == sources[index],
            "Native projectile lost its recorded radius, layer or mob source");
  }
  const auto web = std::find_if(client.entities.begin(), client.entities.end(),
      [](const auto& entry) { return entry.second.native_web &&
          entry.second.native_web_flags == 0 && entry.second.render_layer == 2; });
  require(web != client.entities.end() && !web->second.petal &&
              web->second.arriving &&
              web->second.native_web_flags == 0 && web->second.style_flags == 8 &&
              client.entities.at(web->second.projectile_source).mob_type == 21,
          "Spider Web did not install native component 28 and its source");
  const auto player_handle =
      static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  const auto electric_web = std::find_if(client.entities.begin(), client.entities.end(),
      [](const auto& entry) { return entry.second.native_web &&
          entry.second.native_web_flags == 3 && entry.second.render_layer == 2; });
  require(electric_web != client.entities.end() && !electric_web->second.petal &&
              electric_web->second.arriving &&
              electric_web->second.style_flags == 8 &&
              electric_web->second.projectile_source == player_handle &&
              std::abs(electric_web->second.radius - 70) < 0.0001,
          "Electric Web did not project its original colored component and flower source");
  require(client.entities.at(player_handle).shield > 0,
          "Shell shield did not reach the original health component");
  require(std::any_of(world.events().begin(), world.events().end(), [](const auto& event) {
            return event.template is<w::event::PetalShield>();
          }), "Fixture did not exercise the actual Shell ability");

  std::vector<std::array<float, 4>> expected;
  for (const auto& event : world.events()) {
    const auto* arc = event.get<w::event::LightningArc>();
    if (!arc) continue;
    expected.push_back({static_cast<float>(arc->from.x),
                        static_cast<float>(arc->from.y),
                        static_cast<float>(event.position.x),
                        static_cast<float>(event.position.y)});
  }
  require(expected.size() == 3 && client.lightning_arcs == expected,
          "Native Lightning command lost actual source/target coordinates");
  for (std::size_t index = 1; index < expected.size(); ++index) {
    require(expected[index - 1][2] == expected[index][0] &&
                expected[index - 1][3] == expected[index][1],
            "Lightning chain coordinates are not continuous");
  }
  advance(world, client);
  require(client.lightning_arcs == expected, "Lightning events were replayed on the next tick");

  std::vector<std::uint32_t> retired;
  for (const auto& [handle, entity] : client.entities) {
    if (entity.projectile_type || entity.native_web || entity.mob_type) retired.push_back(handle);
  }
  world.enqueue_fixture("recorded-native");
  for (unsigned tick = 0; tick < 10; ++tick) advance(world, client);
  for (const auto handle : retired) {
    require(!client.entities.contains(handle), "Replaced native fixture retained a retired generation");
  }
  for (std::size_t index = 0; index < types.size(); ++index) {
    const auto effect = std::find_if(client.entities.begin(), client.entities.end(),
        [&](const auto& entry) { return entry.second.projectile_type == types[index]; });
    require(effect != client.entities.end() && effect->second.projectile_source &&
                client.entities.at(effect->second.projectile_source).mob_type == sources[index],
            "Reused entity slots broke the native effect's new mob source handle");
  }
}

void web_flight_projection(const std::filesystem::path& path, w::Petal kind) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(31), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto& player = sole_player(world);
  world.enqueue_loadout(player.account, {});
  advance(world, client);
  const auto center = world.bodies().find(player.body)->position;
  const auto petal = world.spawn_petal_from_catalog(player.life, kind,
      w::Rarity::ultra, center + core::Vec2{58, 0}, 58, 0);
  for (unsigned tick = 0; tick < 12; ++tick) advance(world, client);
  const auto orbiting = std::find_if(client.entities.begin(), client.entities.end(),
      [kind](const auto& entry) { return entry.second.petal_type == w::client_petal(kind); });
  require(orbiting != client.entities.end(), "Web petal did not reach the native consumer");
  const auto handle = orbiting->first;
  auto previous = core::Vec2{orbiting->second.x, orbiting->second.y};
  const auto flower_handle =
      static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  client.send(requests({{2, client_command::input, input(0, 0, 5)}}));
  advance(world, client);
  require(world.profile(petal) && world.profile(petal)->web_flight &&
              client.entities.contains(handle) && client.entities.at(handle).petal &&
              client.entities.at(handle).petal_type == w::client_petal(kind) &&
              client.entities.at(handle).petal_owner == flower_handle &&
              !client.entities.at(handle).projectile_type &&
              !client.entities.at(handle).native_web,
          "Web flight changed its original petal handle, descriptor or owner");
  for (unsigned tick = 0; tick < 4; ++tick) {
    const auto& flying = client.entities.at(handle);
    const auto position = core::Vec2{flying.x, flying.y};
    require((position - previous).length() > 1 &&
                std::none_of(client.entities.begin(), client.entities.end(),
                    [](const auto& entry) { return entry.second.native_web; }),
            "Web skipped its visible flight and immediately deployed a ground net");
    previous = position;
    advance(world, client);
  }
  for (unsigned tick = 0; tick < 18; ++tick) advance(world, client);
  const auto ground = std::find_if(client.entities.begin(), client.entities.end(),
      [kind](const auto& entry) { return entry.second.native_web &&
          entry.second.native_web_flags == (kind == w::Petal::electric_web ? 3 : 1); });
  require(!world.profile(petal) && ground != client.entities.end() &&
              ground->first != handle && !ground->second.petal &&
              ground->second.arriving &&
              ground->second.projectile_source == flower_handle &&
              ground->second.render_layer == 2 && ground->second.style_flags == 8 &&
              std::abs(ground->second.radius - 200) < 1e-5,
          "Landed Ultra Web lost its native unfolding animation, ground component or flower source");
}

void magic_and_missile_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(39), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto flower_handle =
      static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  require(actor.entities.at(flower_handle).mana == 0, "A flower without mana capacity hides its bar");
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
  loadout[1] = {w::Petal::mecha_missile, w::Rarity::rare};
  loadout[2] = {w::Petal::mecha_antennae, w::Rarity::rare};
  loadout[3] = {w::Petal::magic_leaf, w::Rarity::common};
  world.enqueue_loadout(player.account, loadout);
  for (unsigned tick = 0; tick < 80; ++tick) advance(world, actor);
  require(actor.entities.at(flower_handle).mana > 1,
          "Mana regeneration updates the native player's field 11");
  const auto orbiting = std::ranges::find_if(actor.entities, [](const auto& entry) {
    return entry.second.petal_type == w::client_petal(w::Petal::mecha_missile);
  });
  require(orbiting != actor.entities.end() && orbiting->second.native_petal_flags == 0,
          "An orbiting Mecha Missile uses the native gray tracking dot");
  const auto handle = orbiting->first;
  actor.send(requests({{2, client_command::input, input(0, 0, 5)}}));
  advance(world, actor);
  require(actor.entities.contains(handle) && actor.entities.at(handle).render_layer == 14 &&
              actor.entities.at(handle).native_petal_flags == 1 &&
              actor.entities.at(handle).petal_owner == flower_handle &&
              actor.entities.at(handle).style_flags == 0,
          "Missile launch preserves its native handle and owner while updating layer and red dot");
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  const auto launched = std::ranges::find_if(observer.entities, [](const auto& entry) {
    return entry.second.petal_type == w::client_petal(w::Petal::mecha_missile) &&
           entry.second.native_petal_flags == 1;
  });
  require(launched != observer.entities.end() && launched->second.render_layer == 14 &&
              launched->second.petal_owner &&
              observer.entities.at(launched->second.petal_owner).mana > 1,
          "A new observer receives the flying Missile's owner, guidance and mana in its full baseline");
  loadout[2] = {};
  world.enqueue_loadout(player.account, loadout);
  actor.send(requests({{3, client_command::input, input(0, 0, 4)}}));
  advance(world, actor);
  require(actor.entities.at(handle).native_petal_flags == 0,
          "Removing Mecha Antennae clears the native red dot on an existing projectile");
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  require(actor.entities.at(flower_handle).mana == 0,
          "Removing all mana capacity hides the original client's mana bar");
  world.enqueue_loadout(player.account, loadout);
  advance(world, actor);
  require(actor.entities.at(flower_handle).mana > 0,
          "The live flower retains its Mana bar before death");
  world.enqueue_kill(player.life);
  advance(world, actor);
  require(actor.entities.at(flower_handle).mana == 0,
          "Death hides the original client's Mana bar through its native field");
  Client dead_observer(sessions);
  dead_observer.identify();
  dead_observer.receipt(dead_observer.tick);
  dead_observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, dead_observer);
  const auto corpse = std::ranges::find_if(dead_observer.entities, [](const auto& entry) {
    return entry.second.player && entry.second.health == 0;
  });
  require(corpse != dead_observer.entities.end() && corpse->second.mana == 0,
          "A new observer's corpse baseline also hides Mana");
}

void golden_leaf_reload_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(59), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  const auto account = actor.session.account();
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[1] = {w::Petal::golden_leaf, w::Rarity::ultra};
  loadout[2] = {w::Petal::golden_leaf, w::Rarity::common};
  actor.send(requests({{1, client_command::ready, {1}}}));
  world.enqueue_loadout(account, loadout);
  world.enqueue_talents(account, {32});
  advance(world, actor);
  const auto player = sole_player(world);
  const auto flower_handle =
      static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  const auto attribute = [](w::Petal kind, w::Rarity rarity, std::string_view name) {
    return w::rarity_attribute(&*content_catalog()->petal(kind).rarities[rarity], name, 0);
  };
  const double ultra = 1 - attribute(w::Petal::golden_leaf, w::Rarity::ultra, "reload_perc");
  const double common = 1 - attribute(w::Petal::golden_leaf, w::Rarity::common, "reload_perc");
  const auto expect = [&](double multiplier, const char* message) {
    require(std::abs(actor.entities.at(flower_handle).petal_reload_multiplier - multiplier) <
                    1e-6 &&
                std::abs(world.player_stats(player.life).reload_multiplier -
                         multiplier * world.talent_stats(account).reload) < 1e-6,
            message);
  };
  expect(ultra * common,
         "The native baseline must include stacked Golden Leaves without Reload talents");
  auto updates = actor.entities.at(flower_handle).reload_multiplier_updates;
  advance(world, actor);
  require(actor.entities.at(flower_handle).reload_multiplier_updates == updates,
          "Unchanged reload multipliers must not be resent each tick");
  loadout[6] = loadout[1];
  loadout[1] = {};
  world.enqueue_loadout(account, loadout);
  advance(world, actor);
  expect(common, "Moving a Golden Leaf to reserve must remove its tooltip reduction");
  loadout[2] = {};
  world.enqueue_loadout(account, loadout);
  advance(world, actor);
  expect(1, "Removing all active Golden Leaves must explicitly reset the native multiplier to one");
  loadout[1] = loadout[6];
  loadout[2] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[3] = {w::Petal::dead_leaf, w::Rarity::mythic};
  world.enqueue_loadout(account, loadout);
  advance(world, actor);
  const double penalty = 1 + attribute(w::Petal::dead_leaf, w::Rarity::mythic, "reload_perc_inc");
  const double health_bonus =
      attribute(w::Petal::dead_leaf, w::Rarity::mythic, "petal_health_bonus");
  expect(ultra * ultra * penalty,
         "Mimic and Dead Leaf must share the authoritative tooltip multiplier");
  require(std::abs(actor.entities.at(flower_handle).petal_health_bonus - health_bonus) < 1e-6,
          "Dead Leaf must project native field 57 petal_health_bonus for tooltip health");
  updates = actor.entities.at(flower_handle).reload_multiplier_updates;
  world.enqueue_talents(account, {32, 33});
  advance(world, actor);
  expect(ultra * ultra * penalty,
         "Changing Reload talents must not double-apply them in the tooltip");
  require(actor.entities.at(flower_handle).reload_multiplier_updates == updates,
          "Talent-only changes must preserve the equipment multiplier on the wire");
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  const auto seen = std::ranges::find_if(observer.entities, [&](const auto& entry) {
    return entry.second.player &&
           entry.second.equipment[1].type == w::client_petal(w::Petal::golden_leaf);
  });
  require(seen != observer.entities.end() &&
              std::abs(seen->second.petal_reload_multiplier - ultra * ultra * penalty) < 1e-6 &&
              std::abs(seen->second.petal_health_bonus - health_bonus) < 1e-6,
          "A new observer must receive the existing flower's reload multiplier and petal health bonus baseline");
  loadout[3] = {};
  world.enqueue_loadout(account, loadout);
  advance(world, actor);
  require(std::abs(actor.entities.at(flower_handle).petal_health_bonus) < 1e-6,
          "Removing Dead Leaf must explicitly reset field 57 petal_health_bonus to zero");
}

void super_shooter_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(98), garden(), 7, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  world.enqueue_loadout(player.account, {});
  world.profile(player.body)->status.invulnerable_until = 0;
  auto& status = world.profile(player.body)->status;
  status.shield = status.shield_max = 1e12;
  advance(world, actor);
  const auto source = world.spawn_mob_from_catalog(w::Mob::hornet, w::Rarity::super,
      world.bodies().find(player.body)->position + core::Vec2{600, 0});
  world.profile(source)->status.slow_factor = 0;
  world.profile(source)->status.slow_until = 1000;
  // Follow the recoiling mother so this protocol test observes the same
  // entities throughout, independently of the ordinary movement calibration.
  const auto observe = [&] {
    world.bodies().find(player.body)->position =
        world.bodies().find(source)->position - core::Vec2{650, 0};
    advance(world, actor);
  };
  observe();
  const auto projected = std::ranges::find_if(actor.entities, [](const auto& entry) {
    return entry.second.mob_type == w::client_mob(w::Mob::hornet);
  });
  require(projected != actor.entities.end(), "Super Hornet must enter the real native stream");
  const auto handle = projected->first;
  for (unsigned tick = 0; tick < 250 && !(world.view(source)->mob_state & 2); ++tick) {
    observe();
  }
  require(actor.entities.contains(handle), "The warning mother must remain in the summon observer's interest");
  require(actor.entities.at(handle).mob_state == 3,
          "A live summon warning must send the original antenna state bit");
  for (unsigned tick = 0; tick < 30 && (world.view(source)->mob_state & 2); ++tick) {
    observe();
  }
  require(std::ranges::any_of(actor.entities, [&](const auto& entry) {
            return entry.second.mob_type == w::client_mob(w::Mob::hornet) &&
                   entry.second.petal_owner == handle && !entry.second.projectile_attachment;
          }), "The free offspring must publish its recorded native mother relationship");
  for (unsigned tick = 0; tick < 400 && !(world.view(source)->mob_state & 4); ++tick) {
    observe();
  }
  require(actor.entities.contains(handle), "The warning mother must remain in the spin observer's interest");
  require(actor.entities.at(handle).mob_state == 5 &&
              std::ranges::any_of(actor.entities, [&](const auto& entry) {
                return entry.second.projectile_type == 2 &&
                       entry.second.projectile_attachment == handle && entry.second.radius > 100;
              }), "A live spin warning must send state5 with a real attached ordinary missile");
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  world.step(.05);
  for (const auto& [account, joined] : world.players().records()) {
    if (account != player.account) {
      world.bodies().find(joined.body)->position = world.bodies().find(player.body)->position;
    }
  }
  observer.publish();
  require(std::ranges::any_of(world.visible_entities(), [&](const auto& entity) {
            return entity.projectile_source == source && entity.projectile_attached &&
                   entity.radius > 100;
          }), "The joining flower must leave the fixture's ordinary missile intact");
  const auto baseline = std::ranges::find_if(observer.entities, [](const auto& entry) {
    return entry.second.mob_type == w::client_mob(w::Mob::hornet) && entry.second.mob_state == 5;
  });
  require(baseline != observer.entities.end(),
          "Joining during the warning must restore state5 in the baseline");
  require(std::ranges::any_of(observer.entities, [&](const auto& entry) {
                return entry.second.projectile_type == 2 &&
                       entry.second.projectile_attachment == baseline->first;
              }), "Joining during the warning must restore the real missile attachment in the baseline");
  for (unsigned tick = 0; tick < 60 && (world.view(source)->mob_state & 4); ++tick) {
    observe();
  }
  const auto seed = std::ranges::find_if(actor.entities, [&](const auto& entry) {
    return entry.second.projectile_type == 2 && entry.second.projectile_attachment == handle &&
           entry.second.radius < 100;
  });
  require(seed != actor.entities.end(), "The first extra short-mounted missile must reach the native stream");
  const auto missile = seed->first;
  observe();
  require(actor.entities.contains(missile) && actor.entities.contains(handle),
          "The mother and released missile must remain visible for the release assertion");
  require(actor.entities.at(missile).projectile_attachment == 0 &&
              actor.entities.at(missile).petal_owner == handle && actor.entities.at(handle).mob_state == 1,
          "Next-tick release must clear attachment, retain mother ownership and clear the warning");
}

void tomb_opening_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(48), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto tomb = world.spawn_mob_from_catalog(w::Mob::tomb, w::Rarity::common,
                                                world.spawn_point() + core::Vec2{400, 0});
  actor.publish();
  const auto find_tomb = [](const Client& client) {
    return std::ranges::find_if(client.entities, [](const auto& entry) {
      return entry.second.mob_type == w::client_mob(w::Mob::tomb);
    });
  };
  const auto projected = find_tomb(actor);
  require(projected != actor.entities.end() && projected->second.style_flags == 0,
          "A living Tomb must reach the native client with a closed lid");
  const auto handle = projected->first;
  world.profile(tomb)->health /= 2;
  advance(world, actor);
  require(actor.entities.at(handle).health > 0 && actor.entities.at(handle).health < 255 &&
              actor.entities.at(handle).style_flags == 0,
          "Wounding a Tomb must not open its lid");
  world.profile(tomb)->health = 0;
  advance(world, actor);
  require(world.profile(tomb) && actor.entities.at(handle).health == 0 &&
              actor.entities.at(handle).style_flags == 5 &&
              actor.entities.at(handle).mob_flags == 0,
          "The first HP0 Tomb projection must open its native lid with delayed-fade flags");
  const auto deletion_time = world.profile(tomb)->lifetime;
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  const auto observed = find_tomb(observer);
  require(observed != observer.entities.end() && observed->second.health == 0 &&
              observed->second.style_flags == 5,
          "An already-open Tomb must retain the recorded lid flags in a new observer baseline");
  while (world.elapsed() + .05 < deletion_time - 1e-9) {
    advance(world, actor);
  }
  require(world.profile(tomb) && actor.entities.at(handle).style_flags == 5,
          "The Tomb must stay open throughout its retained shell lifetime");
  advance(world, actor);
  require(!world.profile(tomb) && actor.entities.at(handle).style_flags == 1,
          "Tomb shell expiry must retain normal native retirement");
  for (unsigned step = 0; step < 9; ++step) advance(world, actor);
  require(!actor.entities.contains(handle), "Retired Tomb handles must eventually be deleted");
}

void ant_hole_overlap_layers(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(28), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto center = world.spawn_point() + core::Vec2{400, 0};
  const auto hole = world.spawn_mob_from_catalog(w::Mob::ant_hole, w::Rarity::common, center);
  const auto bee = world.spawn_mob_from_catalog(w::Mob::bee, w::Rarity::common, center);
  world.profile(hole)->status.shock_until = world.elapsed() + 10;
  world.profile(bee)->status.shock_until = world.elapsed() + 10;
  const auto check_layers = [&](const Client& client) {
    const auto find_mob = [&](w::Mob kind) {
      return std::ranges::find_if(client.entities, [&](const auto& entry) {
        return entry.second.mob_type == w::client_mob(kind);
      });
    };
    const auto projected_hole = find_mob(w::Mob::ant_hole), projected_bee = find_mob(w::Mob::bee);
    require(projected_hole != client.entities.end() && projected_bee != client.entities.end(),
            "Overlapping hole and Bee must both reach the native client");
    require(projected_hole->second.render_layer == 4 && projected_bee->second.render_layer == 12,
            "The original layer sort must always draw the Bee above the hole");
  };
  for (const double y : {-20., 0., 20.}) {
    world.bodies().find(bee)->position = center + core::Vec2{0, y};
    advance(world, actor);
    check_layers(actor);
  }
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  check_layers(observer);
}

void dandelion_attachment_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(26), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto source = world.spawn_mob_from_catalog(w::Mob::dandelion, w::Rarity::rare,
      world.spawn_point() + core::Vec2{400, 0});
  for (unsigned tick = 0; tick < 2; ++tick) advance(world, actor);
  std::vector<std::uint32_t> seeds;
  std::uint32_t source_handle{};
  for (const auto& [handle, entity] : actor.entities) {
    if (entity.projectile_type != 1) continue;
    source_handle = entity.projectile_source;
    require(entity.full && entity.projectile_attachment == source_handle &&
                actor.entities.at(source_handle).mob_type == 36 && entity.render_layer == 14 &&
                std::abs(entity.radius - 16.2) < .0001 &&
                std::abs(std::hypot(entity.x, entity.y) - 81) < .0001,
            "Dandelion baseline lost the recorded local geometry or attachment links");
    seeds.push_back(handle);
  }
  require(seeds.size() == 10, "Dandelion baseline did not contain ten real native seeds");

  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  for (unsigned tick = 0; tick < 2; ++tick) advance(world, observer);
  require(std::count_if(observer.entities.begin(), observer.entities.end(), [](const auto& entry) {
            const auto& entity = entry.second;
            return entity.projectile_type == 1 && entity.projectile_attachment &&
                entity.projectile_attachment == entity.projectile_source;
          }) == 10, "A late observer missed the native seed attachments");

  world.profile(source)->health = 0;
  for (unsigned tick = 0; tick < 2; ++tick) {
    advance(world, actor);
    observer.publish();
  }
  for (const auto handle : seeds) {
    require(actor.entities.contains(handle) &&
                actor.entities.at(handle).projectile_attachment == 0 &&
                actor.entities.at(handle).projectile_source == source_handle &&
                std::hypot(actor.entities.at(handle).x, actor.entities.at(handle).y) > 1000,
            "Seed release failed to reuse its handle and atomically switch to absolute coordinates");
  }
  require(std::count_if(observer.entities.begin(), observer.entities.end(), [](const auto& entry) {
            return entry.second.projectile_type == 1 && entry.second.projectile_attachment == 0;
          }) == 10, "Observer did not receive the seed attachment removal");
}

void shovel_effect_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(25), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto body = sole_player(world).body;
  const auto account = sole_player(world).account;
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::shovel, w::Rarity::common};
  world.enqueue_loadout(account, loadout);
  advance(world, actor);
  actor.send(requests({{2, client_command::input, input(0, 0, 6)}}));
  // A live equip keeps Shovel's 15-second reload before its defend activation.
  for (unsigned tick = 0; tick < 400 && !(actor.entities.at(handle).effect_flags & 8); ++tick)
    advance(world, actor);
  require(world.view(body)->effect_flags == 8 && actor.entities.at(handle).effect_flags == 8,
          "Shovel did not project its native underground effect when activated");
  actor.send(requests({{3, client_command::input, input(0, 0, 4)}}));
  world.profile(body)->status.poison_dps = 1;
  world.profile(body)->status.poison_until = world.elapsed() + 3;
  for (unsigned tick = 0; tick < 2; ++tick) advance(world, actor);
  require(actor.entities.at(handle).effect_flags == 9,
          "Native poison and underground flags did not compose independently");

  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  require(std::any_of(observer.entities.begin(), observer.entities.end(), [](const auto& entry) {
            return entry.second.player && entry.second.effect_flags == 9;
          }), "A newly joined observer missed the burrowed flower's effect in its full baseline");
  for (unsigned tick = 0; tick < 45; ++tick) {
    advance(world, actor);
    observer.publish();
  }
  require(world.view(body)->effect_flags == 1 && actor.entities.at(handle).effect_flags == 1 &&
              std::none_of(observer.entities.begin(), observer.entities.end(), [](const auto& entry) {
                return entry.second.player && (entry.second.effect_flags & 8);
              }), "Shovel emergence did not preserve poison while clearing the underground flag");
  for (unsigned tick = 0; tick < 20; ++tick) {
    advance(world, actor);
    observer.publish();
  }
  require(actor.entities.at(handle).effect_flags == 0 &&
              std::none_of(observer.entities.begin(), observer.entities.end(), [](const auto& entry) {
                return entry.second.player && entry.second.effect_flags;
              }), "Expired poison did not clear the original tint for both viewers");
}

void sewers_second_chance_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(28), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::antennae, w::Rarity::common};
  world.enqueue_loadout(player.account, loadout);
  world.enqueue_talents(player.account, {84});
  advance(world, actor);
  world.profile(player.body)->status.invulnerable_until = 0;
  world.profile(player.body)->health = 10;
  const auto hit = [&] {
    const auto source = world.spawn_entity(w::EntityKind::projectile, "incoming",
        world.bodies().find(player.body)->position, 1, 100);
    auto* value = world.profile(source);
    value->petal = w::Petal::missile;
    value->hostile = true;
    value->damage = 1000;
    value->lifetime = 1;
  };
  hit();
  advance(world, actor);
  require(world.profile(player.body)->health == 1 &&
              (actor.entities.at(handle).effect_flags & 32) &&
              actor.entities.at(handle).health_flags == 3 &&
              actor.entities.at(handle).status_labels.at(1).talent == 68 &&
              actor.entities.at(handle).status_labels.at(1).progress <= 127,
          "Second Chance must project its native yellow bar and active green-heart progress");
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  require(std::any_of(observer.entities.begin(), observer.entities.end(), [](const auto& item) {
            return item.second.player && (item.second.effect_flags & 32) &&
                item.second.status_labels.contains(1) &&
                item.second.status_labels.at(1).talent == 68;
          }), "A late observer missed the active native Second Chance state");
  for (unsigned tick = 0; tick < 32; ++tick) {
    advance(world, actor);
    observer.publish();
  }
  require(!(actor.entities.at(handle).effect_flags & 32) &&
              actor.entities.at(handle).health_flags == 3 &&
              actor.entities.at(handle).status_labels.at(1).talent == 84 &&
              actor.entities.at(handle).status_labels.at(1).progress >= 128 &&
              std::none_of(observer.entities.begin(), observer.entities.end(), [](const auto& item) {
                return item.second.status_labels.contains(1) && (item.second.effect_flags & 32);
              }), "Second Chance expiry must clear the yellow bar and show native cooldown progress");
  const auto decorations = actor.entities.at(handle).actions & ~3U;
  require(decorations != 0, "Death appearance fixture did not equip a native decoration");
  world.profile(player.body)->status.poison_dps = 1000;
  world.profile(player.body)->status.poison_until = world.elapsed() + 1;
  advance(world, actor);
  require(actor.entities.at(handle).health == 0 && actor.entities.at(handle).health_flags == 2 &&
              actor.entities.at(handle).render_layer == 6 &&
              (actor.entities.at(handle).actions & ~3U) == decorations,
          "Death must retain native decorations while moving the flower to its corpse layer");
  require(world.profile(player.body)->poison_death &&
              actor.entities.at(32770).death_source_variant == 2 &&
              actor.entities.at(32770).death_source_value == 0,
          "A lethal poison tick must use the recorded native Poison death source variant2/value0");
  require(actor.entities.at(handle).status_labels.at(1).talent == 84,
          "The native Second Chance cooldown must remain visible after death");
  for (unsigned tick = 0; tick < 610; ++tick) world.step(.05);
  actor.publish();
  require(actor.entities.at(handle).status_labels.empty(),
          "An expired Second Chance cooldown must remove its native status label");
}

void pyramid_bandage_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(29), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::bandage, w::Rarity::common};
  loadout[1] = {w::Petal::amulet, w::Rarity::legendary};
  loadout[2] = {w::Petal::shell, w::Rarity::common};
  world.enqueue_loadout(player.account, loadout);
  world.enqueue_talents(player.account, {84});
  advance(world, actor);
  world.profile(player.body)->status.invulnerable_until = 0;
  world.profile(player.body)->health = 10;
  const auto lethal = [&] {
    const auto source = world.spawn_entity(w::EntityKind::projectile, "incoming",
        world.bodies().find(player.body)->position, 1, 100);
    auto* value = world.profile(source);
    value->petal = w::Petal::missile;
    value->hostile = true;
    value->damage = 10000;
    value->lifetime = 1;
    advance(world, actor);
  };
  lethal();
  require(world.profile(player.body)->health == 1 &&
              !world.profile(player.body)->status.undead(world.elapsed()),
          "Second Chance must protect the flower before Bandage activates");
  for (unsigned tick = 0; tick < 32; ++tick) advance(world, actor);
  lethal();
  require(world.profile(player.body)->health == 1 &&
              world.profile(player.body)->status.undead(world.elapsed()) &&
              actor.entities.at(handle).effect_flags == 20 &&
              actor.entities.at(handle).health_flags == 3 &&
              actor.entities.at(handle).status_labels.at(1).talent == 84 &&
              actor.entities.at(handle).status_labels.at(2).talent == 103 &&
              actor.entities.at(handle).status_labels.at(2).progress <= 127,
          "Bandage must retain one HP and project the Pyramid native effect and active icon");
  const auto rose = world.spawn_petal_from_catalog(player.life, w::Petal::rose, w::Rarity::common,
      world.bodies().find(player.body)->position, 80, 0);
  lethal();
  for (unsigned tick = 0; tick < 12; ++tick) advance(world, actor);
  require(world.profile(player.body)->health == 1 &&
              world.profile(player.body)->status.shield == 0 && world.profile(rose),
          "Undead must reject further damage, healing and Amulet shield conversion");
  for (unsigned tick = 0; tick < 35; ++tick) advance(world, actor);
  require(world.players().find_life(player.life)->phase == florr::sim::PlayerPhase::dead &&
              actor.entities.at(handle).health == 0 &&
              actor.entities.at(handle).render_layer == 6 &&
              actor.entities.at(handle).effect_flags == 20 &&
              actor.entities.at(handle).status_labels.size() == 2 &&
              actor.entities.at(handle).status_labels.at(1).talent == 30 &&
              actor.entities.at(handle).status_labels.at(1).progress >= 128 &&
              actor.entities.at(handle).status_labels.at(2).talent == 84,
          "Bandage expiry must replace Undead with the compact native Unrevivable icon");
  for (unsigned tick = 0; tick < 610; ++tick) world.step(.05);
  actor.publish();
  require(actor.entities.at(handle).status_labels.empty(),
          "Expired Bandage and talent timers must clear every native status slot");
}

void status_bar_effects_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(30), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  world.enqueue_level(player.account, 75);
  advance(world, actor);
  world.profile(player.body)->status.invulnerable_until = 0;
  world.profile(player.body)->max_health = 100'000;
  world.profile(player.body)->health = 100'000;

  const auto find_label = [&](const Client& viewer, std::uint32_t target_handle,
                              std::uint32_t variant, std::uint32_t id)
      -> const Client::EntityRecord::TalentStatus* {
    const auto entity = viewer.entities.find(target_handle);
    if (entity == viewer.entities.end()) return nullptr;
    for (const auto& [slot, label] : entity->second.status_labels) {
      (void)slot;
      if (label.variant == variant && label.talent == id) return &label;
    }
    return nullptr;
  };
  const auto spawn_hit = [&](auto configure) {
    const auto source = world.spawn_entity(w::EntityKind::projectile, "status-hit",
        world.bodies().find(player.body)->position, 10, 100);
    auto* value = world.profile(source);
    value->petal = w::Petal::missile;
    value->hostile = true;
    value->damage = 1;
    value->lifetime = world.elapsed() + 1.0;
    configure(*value);
    advance(world, actor);
  };

  // 1. Dandelion stacks + pale-yellow sad effect flag + Bur negative armor debuff + Poison + Pincer slow.
  for (int stack = 1; stack <= 3; ++stack) {
    spawn_hit([](w::EntityProfile& value) {
      value.petal = w::Petal::dandelion;
      value.heal_reduction_on_hit = 0.2;
      value.heal_reduction_seconds = 30.0;
    });
    const auto* dandelion = find_label(actor, handle, 0, w::client_petal(w::Petal::dandelion));
    require(dandelion && dandelion->progress >= 128 && dandelion->number == stack &&
                (actor.entities.at(handle).effect_flags & 2) != 0,
            "Dandelion hits must project pale-yellow effect flag and exact stack count");
  }

  spawn_hit([](w::EntityProfile& value) {
    value.petal = w::Petal::bur;
    value.armor_debuff_on_hit = 121.5;
    value.armor_debuff_seconds = 3.0;
  });
  const auto* bur = find_label(actor, handle, 0, w::client_petal(w::Petal::bur));
  require(bur && bur->progress >= 128 && bur->number == -122,
          "Bur armor debuff must project a red Bur status icon with negative reduction");

  spawn_hit([](w::EntityProfile& value) {
    value.poison_on_hit = 20.0;
    value.poison_seconds = 2.0;
    value.slow_on_hit = 0.5;
    value.slow_seconds = 0.8;
  });
  const auto* poison = find_label(actor, handle, 3, wire::special_status::poison);
  const auto* pincer = find_label(actor, handle, 3, wire::special_status::pincer_slow);
  require(poison && poison->progress >= 128 && poison->number == 0 &&
              pincer && pincer->progress >= 128 && pincer->number == 0,
          "Poison and hit-slow must project native variant3 status icons");

  // 2. Hostile ground Web -> Web Slow variant3/2.
  const auto web = world.spawn_entity(w::EntityKind::projectile, "web",
      world.bodies().find(player.body)->position, 40, 100);
  {
    auto* value = world.profile(web);
    value->petal = w::Petal::web;
    value->hostile = true;
    value->native_web = true;
    value->effect_radius = 80;
    value->lifetime = world.elapsed() + 2.0;
  }
  advance(world, actor);
  require(find_label(actor, handle, 3, wire::special_status::web_slow) != nullptr,
          "Hostile Web overlap must project native Web Slow status icon");
  if (auto* web_profile = world.profile(web)) web_profile->lifetime = 0;

  // 3. Uranium radiation, Barrel radiation, Monstera healing, Legendary Clover, Shovel burrow, Corruption.
  w::Loadout loadout{};
  loadout[0] = {w::Petal::uranium, w::Rarity::ultra};
  loadout[1] = {w::Petal::monstera, w::Rarity::legendary};
  loadout[2] = {w::Petal::clover, w::Rarity::legendary};
  loadout[3] = {w::Petal::shovel, w::Rarity::common};
  world.enqueue_loadout(player.account, loadout);
  const auto barrel = world.spawn_mob_from_catalog(w::Mob::barrel, w::Rarity::common,
      world.bodies().find(player.body)->position + core::Vec2{110, 0});
  world.profile(barrel)->health = 500'000;
  world.profile(barrel)->max_health = 500'000;
  world.profile(barrel)->damage = 0;
  const auto poke = world.spawn_entity(w::EntityKind::projectile, "barrel-poke",
      world.bodies().find(barrel)->position, 10, 100, player.account, player.life);
  world.profile(poke)->petal = w::Petal::missile;
  world.profile(poke)->damage = 10;
  world.profile(poke)->lifetime = world.elapsed() + 1.0;
  world.profile(player.body)->status.corrupted_until = world.elapsed() + 15.0;
  world.profile(player.body)->status.corrupted_duration = 15.0;
  for (unsigned tick = 0; tick < 100; ++tick) {
    if (auto* current = world.profile(player.body)) {
      current->max_health = 100'000;
      current->health = 100'000;
    }
    if (auto* barrel_body = world.bodies().find(barrel)) {
      barrel_body->position = world.bodies().find(player.body)->position + core::Vec2{110, 0};
      if (auto* barrel_prof = world.profile(barrel)) barrel_prof->knockback = {};
    }
    advance(world, actor);
  }
  const auto* uranium = find_label(actor, handle, 0, w::client_petal(w::Petal::uranium));
  const auto* barrel_label = find_label(actor, handle, 3, wire::special_status::barrel_radiation);
  const auto* monstera = find_label(actor, handle, 0, w::client_petal(w::Petal::monstera));
  const auto* clover = find_label(actor, handle, 0, w::client_petal(w::Petal::clover));
  const auto* corruption = find_label(actor, handle, 0, w::client_petal(w::Petal::corruption));
  require(uranium && uranium->progress == 255,
          "Uranium radiation must project native Uranium status icon");
  require(world.view(barrel) && (world.view(barrel)->mob_flags & 2) != 0,
          "Barrel fixture did not open its poison aura");
  require(barrel_label && barrel_label->progress == 255,
          "Open Barrel aura must project native variant3 Barrel radiation status icon");
  require(monstera && monstera->progress == 127,
          "Monstera aura must project green Monstera status icon");
  require(clover && clover->progress == 127 && clover->rarity == 4,
          "Legendary Clover must project green four-leaf Clover status icon");
  require(corruption && corruption->progress >= 128,
          "Corruption must project red Corruption timer status icon");

  // 4. Shovel burrow green timer icon.
  actor.send(requests({{2, client_command::input, input(0, 0, 6)}}));
  for (unsigned tick = 0; tick < 360 && !(actor.entities.at(handle).effect_flags & 8); ++tick) {
    if (auto* current = world.profile(player.body)) {
      current->max_health = 100'000;
      current->health = 100'000;
    }
    advance(world, actor);
  }
  const auto* shovel = find_label(actor, handle, 0, w::client_petal(w::Petal::shovel));
  require(shovel && shovel->progress <= 127 && shovel->number == 0,
          "Shovel burrow must project a green Shovel status timer icon");

  // 5. Late observer receives Dandelion stacks & effect flag, then timers clear cleanly on expiry.
  Client observer(sessions);
  observer.identify();
  observer.receipt(observer.tick);
  observer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, observer);
  require(std::any_of(observer.entities.begin(), observer.entities.end(), [&](const auto& entry) {
            if (!entry.second.player) return false;
            const auto* label = find_label(observer, entry.first, 0, w::client_petal(w::Petal::dandelion));
            return (entry.second.effect_flags & 2) != 0 && label && label->number == 3;
          }), "Late observer missed Dandelion stack count and pale-yellow effect flag");

  // 6. Blood Sacrifice appears only while dead with a living sacrifice mob, while Corruption stays.
  world.enqueue_loadout(player.account, {});
  if (auto* barrel_profile = world.profile(barrel)) barrel_profile->health = 0;
  for (unsigned tick = 0; tick < 620; ++tick) {
    if (auto* current = world.profile(player.body)) {
      current->max_health = 100'000;
      current->health = 100'000;
    }
    world.step(.05);
  }
  actor.publish();
  require((actor.entities.at(handle).effect_flags & 2) == 0 &&
              actor.entities.at(handle).status_labels.empty(),
          "Expired status effects must clear every native status bar slot");

  w::Loadout sac{};
  sac[0] = {w::Petal::sacrifice, w::Rarity::super};
  world.enqueue_loadout(player.account, sac);
  for (unsigned tick = 0; tick < 120; ++tick) advance(world, actor);
  world.profile(player.body)->status.corrupted_until = world.elapsed() + 5.0;
  world.profile(player.body)->status.corrupted_duration = 5.0;
  world.enqueue_kill(player.life);
  advance(world, actor);
  const auto* sac_label = find_label(actor, handle, 0, w::client_petal(w::Petal::sacrifice));
  const auto* dead_corr = find_label(actor, handle, 0, w::client_petal(w::Petal::corruption));
  require(sac_label && sac_label->progress == 255 && dead_corr && dead_corr->progress >= 128,
          "Blood Sacrifice and Corruption must display on a dead flower while summon lives");
  // Kill all summoned mobs in the world to confirm Blood Sacrifice clears immediately.
  for (const auto& entity : world.visible_entities()) {
    if (entity.kind == w::EntityKind::mob) {
      if (auto* mob = world.profile(entity.id)) mob->health = 0;
    }
  }
  advance(world, actor);
  require(find_label(actor, handle, 0, w::client_petal(w::Petal::sacrifice)) == nullptr,
          "Blood Sacrifice icon must disappear once its summoned mob dies");
}

void bandage_equipment_lock(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto identity = guests.identify("").token;
  guests.record_mob_defeat(identity, "bandage-xp", 1, 0, 1'000'000'000);
  for (std::uint32_t id = 7; id <= 11; ++id) {
    require(guests.change_talents(identity, "slots-" + std::to_string(id), id).committed,
            "Cannot unlock Bandage slot fixture");
  }
  require(guests.pickup(identity, "bandage", 103, 4).committed &&
              guests.change_equipment(identity, "bandage-slot",
                  florr::store::equipment_operation::equip_from_inventory, {{7, 103, 4}}).committed &&
              guests.change_equipment(identity, "reserve",
                  florr::store::equipment_operation::assign_secondary, {{10, 5, 0}}).committed,
          "Cannot prepare equipped Bandage");
  w::WorldInstance world(core::WorldInstanceId(36), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify(identity);
  std::uint32_t sequence{};
  const auto send = [&](std::uint32_t command, Bytes payload) {
    actor.send(requests({{++sequence, command, std::move(payload)}}));
  };
  send(client_command::ready, {1});
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  world.profile(player.body)->status.invulnerable_until = 0;
  world.profile(player.body)->health = 10;
  const auto incoming = world.spawn_entity(w::EntityKind::projectile, "incoming",
      world.bodies().find(player.body)->position, 1, 100);
  world.profile(incoming)->petal = w::Petal::missile;
  world.profile(incoming)->hostile = true;
  world.profile(incoming)->damage = 10000;
  world.profile(incoming)->lifetime = 1;
  advance(world, actor);
  require(world.locked_bandage_slot(player.account) == 7 &&
              std::ranges::any_of(actor.entities, [](const auto& entry) {
                return entry.second.petal_slot == 7 && entry.second.petal_flags == 1;
              }),
          "Undead must project the original client's native Bandage lock");
  const auto version = guests.profile_version(identity);
  send(client_command::equip_from_inventory, {7, 1, 0});
  send(client_command::unequip_to_inventory, {7, 103, 4});
  send(client_command::assign_secondary, {7, 5, 0});
  send(client_command::swap_equipment, {7, 103, 4, 10, 5, 0});
  require(guests.profile_version(identity) == version && actor.notices.size() == 4,
          "Direct equipment requests must reject changes to the locked Bandage");
  auto preset = wire::Writer{}.u8(1);
  for (unsigned slot = 0; slot < 20; ++slot) {
    if (slot == 0 || slot == 7) {
      preset.varuint(1).u8(0);
    } else if (slot == 2) {
      preset.varuint(103).u8(4);
    } else if (slot == 10) {
      preset.varuint(5).u8(0);
    } else {
      preset.varuint(0);
    }
  }
  send(client_command::select_loadout, preset.bytes);
  advance(world, actor);
  require(guests.profile_version(identity) == version + 1 && actor.notices.size() == 4 &&
              guests.settings(identity).selected_loadout == 1 &&
              actor.entities.at(handle).equipment[1].type == 0 &&
              actor.entities.at(handle).equipment[2].type == 0 &&
              world.loadout(player.account)->at(1).kind == w::Petal::none &&
              actor.entities.at(handle).equipment[7] == wire::EquippedPetal{103, 4},
          "A preset must switch other slots and keep the only triggered Bandage in place");
  send(client_command::unequip_to_inventory, {0, 1, 0});
  send(client_command::assign_secondary, {11, 1, 0});
  send(client_command::reset_talents, {});
  send(client_command::buy_talent, {7});
  send(client_command::refund_talent, {7});
  advance(world, actor);
  require(guests.talents(identity).empty() && guests.equipment_slots(identity) == 8 &&
              world.talent_stats(player.account).slots == 8 &&
              actor.entities.at(handle).equipment[7] == wire::EquippedPetal{103, 4} &&
              actor.entities.at(handle).equipment[8].type == 5 &&
              actor.entities.at(handle).equipment[9].type == 1 &&
              (actor.entities.at(handle).talents[0] & 128) &&
              (actor.entities.at(handle).talents[1] & 3) == 3,
          "Talent refunds must shrink only through Bandage and preserve both native equipment rows");
  world.enqueue_fixture("disabled-bandage");
  advance(world, actor);
  require((actor.entities.at(handle).effect_flags & 20) == 20 &&
              (actor.entities.at(handle).actions & 32768) &&
              (world.view(player.body)->appearance_flags & 32768) &&
              std::ranges::any_of(actor.entities, [](const auto& entry) {
                return entry.second.petal_slot == 7 && entry.second.petal_flags == 3 &&
                       entry.second.recharge_progress == 0;
              }),
          "Disable must leave the triggered Bandage locked, dark and visibly active");
  world.profile(player.body)->status.undead_until = world.elapsed() + .01;
  advance(world, actor);
  require(world.players().find_life(player.life)->phase == sim::PlayerPhase::dead &&
              guests.equipment_slots(identity) == 5 &&
              actor.entities.at(handle).equipment[5].type == 5 &&
              actor.entities.at(handle).equipment[6].type == 1 &&
              !std::ranges::any_of(actor.entities, [](const auto& entry) {
                return entry.second.petal_flags & 1;
              }) && world.view(player.body)->unrevivable_remaining > 29,
          "Death must immediately finish the stored shrink and remove every native slot lock");
  send(client_command::continue_after_death, {});
  advance(world, actor);
  send(client_command::ready, {1});
  advance(world, actor);
  require(world.view(sole_player(world).body)->unrevivable_remaining == 0,
          "Continue followed by Ready must start a run without the old revival cooldown");
}

void sewers_damage_feedback(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(30), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto flower_handle = static_cast<std::uint32_t>(
      actor.diagnostic().at("entityHandle").as_integer());
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto center = world.bodies().find(player.body)->position;
  const auto mob = world.spawn_mob(w::Mob::rock, center + core::Vec2{300, 0}, 5, 10000);
  world.profile(mob)->damage = 0;
  actor.publish();
  const auto projected = std::ranges::find_if(actor.entities, [](const auto& entry) {
    return entry.second.mob_type == w::client_mob(w::Mob::rock);
  });
  require(projected != actor.entities.end(), "Poison feedback fixture did not project its mob");
  const auto mob_handle = projected->first;
  for (const auto id : {player.body, mob}) {
    auto* value = world.profile(id);
    value->status.invulnerable_until = 0;
    value->status.poison_dps = 10;
    value->status.poison_until = world.elapsed() + 2;
    if (id == mob) {
      value->status.poison_source = player.body;
      value->status.poison_life = player.life;
    }
  }
  const auto health = world.profile(player.body)->health;
  actor.hit_flashes.clear();
  actor.damage_numbers.clear();
  actor.damage_kinds.clear();
  for (unsigned tick = 0; tick < 8; ++tick) advance(world, actor);
  require(world.profile(player.body)->health < health &&
              !actor.damage_numbers.contains(flower_handle) && actor.hit_flashes.empty(),
          "Continuous poison must change flower health without numeric damage or repeated camera impacts");
  require(actor.damage_kinds.at(mob_handle).size() == 8 &&
              std::ranges::all_of(actor.damage_kinds.at(mob_handle), [](auto kind) { return kind == 1; }),
          "Mob poison damage must use the original purple text variant");

  const auto projectile = world.spawn_entity(w::EntityKind::projectile, "incoming", center, 1, 100);
  auto* source = world.profile(projectile);
  source->petal = w::Petal::missile;
  source->hostile = true;
  source->damage = 10;
  source->lifetime = 1;
  actor.hit_flashes.clear();
  advance(world, actor);
  require(std::ranges::find(actor.hit_flashes, flower_handle) != actor.hit_flashes.end() &&
              !actor.damage_numbers.contains(flower_handle),
          "A physical flower impact must retain its flash while omitting numeric damage");
}

void desert_sponge_health_feedback(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(105), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle =
      static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto center = world.bodies().find(player.body)->position;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sponge, w::Rarity::unusual};
  world.enqueue_loadout(player.account, loadout);
  core::EntityId sponge;
  for (unsigned tick = 0; tick < 60 && !sponge.valid(); ++tick) {
    advance(world, actor);
    sponge = world.petal_states().front().entity;
  }
  require(sponge.valid(), "Equipped Sponge must complete its initial recharge");
  world.profile(player.body)->status.invulnerable_until = 0;
  const double full_health = world.profile(player.body)->health;
  const auto hit = [&](w::Petal kind = w::Petal::missile, double damage = 1) {
    const auto projectile = world.spawn_entity(
        w::EntityKind::projectile, "incoming", center, 1, 100);
    auto* source = world.profile(projectile);
    source->petal = kind;
    source->hostile = true;
    source->damage = damage;
    source->lifetime = world.elapsed() + 1;
  };
  actor.hit_flashes.clear();
  actor.hit_flash_amounts.clear();
  hit();
  advance(world, actor);
  require(world.profile(player.body)->health == full_health &&
              world.profile(sponge)->petal_counter > 0 &&
              std::ranges::count(actor.hit_flashes, handle) == 1 &&
              actor.hit_flash_amounts.at(handle) == std::vector<std::uint8_t>{0},
          "Sponge must store the hit while retaining its initial native flower impact");
  actor.hit_flashes.clear();
  actor.hit_flash_amounts.clear();
  advance(world, actor);
  require(world.profile(player.body)->health < full_health &&
              actor.entities.at(handle).health == 254 && actor.hit_flashes.empty(),
          "Tiny Sponge repayment must reveal the nearly full native health bar without flashing");
  for (unsigned tick = 0; tick < 8; ++tick) advance(world, actor);
  require(actor.hit_flashes.empty(), "Continuous Sponge repayment must not shake the camera");
  const double before_shielded_repayment = world.profile(player.body)->health;
  world.profile(player.body)->status.shield = 1;
  world.profile(player.body)->status.shield_max = 1;
  advance(world, actor);
  require(world.profile(player.body)->health == before_shielded_repayment &&
              world.profile(player.body)->status.shield > 0 &&
              world.profile(player.body)->status.shield < 1 && actor.hit_flashes.empty(),
          "Sponge repayment absorbed by a shield must not produce a new impact flash");
  world.profile(player.body)->status.shield = 0;
  const double before_physical_debt = world.profile(sponge)->petal_counter;
  hit(w::Petal::missile, full_health * .25);
  advance(world, actor);
  require(world.profile(sponge)->petal_counter > before_physical_debt &&
              std::ranges::count(actor.hit_flashes, handle) == 1 &&
              actor.hit_flash_amounts.at(handle) == std::vector<std::uint8_t>{0},
          "A large Sponge absorption must use the recorded minimum native flash, not stored damage");
  actor.hit_flashes.clear();
  actor.hit_flash_amounts.clear();
  const double before_hit = world.profile(player.body)->health;
  const double before_debt = world.profile(sponge)->petal_counter;
  hit(w::Petal::blueberries, full_health * .25);
  advance(world, actor);
  require(world.profile(player.body)->health < before_hit &&
              world.profile(sponge)->petal_counter > before_debt &&
              std::ranges::any_of(world.profile(sponge)->sponge_damage,
                                  [](const auto& debt) { return debt.lightning; }) &&
              std::ranges::count(actor.hit_flashes, handle) == 1 &&
              actor.hit_flash_amounts.at(handle) == std::vector<std::uint8_t>{0},
          "Electrical Sponge absorption must retain the minimum flash while earlier debt is repaid");
  actor.hit_flashes.clear();
  actor.hit_flash_amounts.clear();
  advance(world, actor);
  require(actor.hit_flashes.empty(), "Repaying stored Sponge hits must remain free of impact flashes");
  const auto* flower = world.profile(player.body);
  const double before_release = flower->health / flower->max_health;
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  flower = world.profile(player.body);
  require(!world.profile(sponge) && world.petal_states().empty() &&
              flower->health / flower->max_health < before_release &&
              std::ranges::count(actor.hit_flashes, handle) == 1 &&
              actor.hit_flash_amounts.at(handle).front() > 0,
          "Unequipping Sponge must immediately repay its remaining debt with one native hit flash");
  actor.hit_flashes.clear();
  actor.hit_flash_amounts.clear();
  hit(w::Petal::missile, full_health * .25);
  advance(world, actor);
  require(std::ranges::count(actor.hit_flashes, handle) == 1 &&
              actor.hit_flash_amounts.at(handle).front() > 0 &&
              !actor.damage_numbers.contains(handle),
          "A later unabsorbed physical hit must still flash normally");
}

void coral_broccoli_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(106), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto flower_handle =
      static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto equip = [&](w::Petal kind) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::rare};
    world.enqueue_loadout(player.account, loadout);
    for (unsigned tick = 0; tick < 80; ++tick) {
      advance(world, actor);
      const auto slots = world.petal_states();
      if (!slots.empty() && slots.front().entity.valid()) return slots.front().entity;
    }
    throw std::runtime_error("Split petal did not complete its equipped recharge");
  };
  const auto live_petals = [&](w::Petal kind, std::uint8_t depth) {
    std::vector<std::uint32_t> result;
    for (const auto& [handle, value] : actor.entities) {
      if (value.petal && value.petal_type == w::client_petal(kind) &&
          value.native_petal_flags == depth && value.health > 0 && value.style_flags == 0) {
        result.push_back(handle);
      }
    }
    return result;
  };
  const auto coral = equip(w::Petal::coral);
  require(live_petals(w::Petal::coral, 0).size() == 1,
          "Intact Coral must use its existing native petal descriptor");
  world.profile(coral)->health = 0;
  advance(world, actor);
  const auto halves = live_petals(w::Petal::coral, 1);
  require(halves.size() == 2 && std::ranges::all_of(halves, [&](auto handle) {
            const auto& value = actor.entities.at(handle);
            return value.radius > 10.606f && value.radius < 10.607f &&
                   value.petal_owner == flower_handle;
          }),
          "Coral halves must publish the recorded native depth, radius and flower link");
  require(std::ranges::any_of(actor.entities, [&](const auto& entry) {
            const auto& value = entry.second;
            return value.petal_slot == 0 && value.petal_health == 255 &&
                   value.recharge_progress == 65535 &&
                   std::ranges::all_of(halves, [&](auto handle) {
                     return std::ranges::find(value.slot_petals, handle) != value.slot_petals.end();
                   });
          }),
          "The original Coral slot must link both living halves without recharging");
  const auto split_petals = world.petal_slot_status(player.life)[0].petals;
  for (const auto piece : split_petals) {
    if (piece.valid()) world.profile(piece)->health = 0;
  }
  advance(world, actor);
  require(live_petals(w::Petal::coral, 2).size() == 4,
          "Second Coral split must publish four native depth-two pieces");
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto broccoli = equip(w::Petal::broccoli);
  const auto parents = live_petals(w::Petal::broccoli, 0);
  require(parents.size() == 1, "Broccoli must publish before its hit-triggered split");
  world.profile(broccoli)->health = 0;
  advance(world, actor);
  unsigned pellets{};
  for (const auto& [handle, value] : actor.entities) {
    (void)handle;
    if (value.projectile_type != 13 || value.health == 0 || value.style_flags != 0) continue;
    ++pellets;
    require(value.radius == 5 && value.projectile_source == parents.front() &&
                value.projectile_attachment == 0,
            "Native Broccoli pellets must retain the destroyed parent handle without attachment");
  }
  require(pellets == 3, "Broccoli must publish three existing native type-13 projectiles");
}

void sewers_miss_and_evade_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(29), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client actor(sessions);
  actor.identify();
  actor.receipt(actor.tick);
  actor.send(requests({{1, client_command::ready, {1}}}));
  advance(world, actor);
  const auto player = sole_player(world);
  const auto flower_handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  world.enqueue_loadout(player.account, {});
  advance(world, actor);
  const auto point = world.bodies().find(player.body)->position + core::Vec2{300, 0};
  const auto fly = world.spawn_mob(w::Mob::fly, point, 21, 100);
  world.profile(fly)->evasion = 1;
  world.profile(fly)->damage = 0;
  const auto petal = world.spawn_entity(w::EntityKind::petal, "Basic", point, 3, 100,
                                       player.account, player.life);
  world.profile(petal)->petal = w::Petal::basic;
  world.profile(petal)->orbit = true;
  world.profile(petal)->damage = 1;
  advance(world, actor);
  require(!actor.misses.empty() && actor.evades.empty() && !actor.damage_before_entity,
          "A Fly physical dodge must emit native command99 kind4 amount0 after its entity");
  world.erase_entity(petal);
  w::Loadout loadout{};
  loadout[0] = {w::Petal::talisman, w::Rarity::ultra};
  world.enqueue_loadout(player.account, loadout);
  advance(world, actor);
  world.profile(player.body)->status.invulnerable_until = 0;
  for (unsigned tick = 0; tick < 128 && !actor.evades.contains(flower_handle); ++tick) {
    const auto incoming = world.spawn_entity(w::EntityKind::projectile, "incoming",
        world.bodies().find(player.body)->position, 1, 100);
    auto* value = world.profile(incoming);
    value->petal = w::Petal::missile;
    value->hostile = true;
    value->damage = .01;
    value->lifetime = .1;
    advance(world, actor);
  }
  require(actor.evades.contains(flower_handle) && !actor.damage_before_entity,
          "Equipped Talisman must emit native command99 kind5 amount0 on a flower dodge");
}

void abandon_and_reenter(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(13), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  ready_input_death_continue(world, client);
  const auto life = sole_player(world).life;
  const auto body = sole_player(world).body;
  const auto handle = static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  const auto token = client.connection_token;
  const auto scale = wire::Writer{}.f32(1).bytes;
  world.enqueue_kill(life);
  advance(world, client);
  require(sole_player(world).phase == sim::PlayerPhase::dead, "Abandon fixture was not dead");
  client.send(requests({{7, client_command::renderer_scale, scale},
                        {8, client_command::exit_status, {2}},
                        {9, client_command::leave_run, {}}}));
  client.send(requests({{7, client_command::renderer_scale, scale},
                        {8, client_command::exit_status, {2}},
                        {9, client_command::leave_run, {}}}));
  advance(world, client, false);
  require(client.request_ack == 9 && !client.diagnostic().at("playing").as_bool() &&
              sole_player(world).phase == sim::PlayerPhase::departed && !world.bodies().find(body) &&
              world.players().live_count() == 0,
          "Abandon did not retire the controlled life after periodic telemetry");
  require(std::find(client.deleted.begin(), client.deleted.end(), handle) != client.deleted.end() &&
              world.visible_entities().empty(),
          "Abandon retained its player or owned petals");
  client.session.disconnect();
  Client resumed(sessions);
  resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes);
  require(std::find(resumed.deleted.begin(), resumed.deleted.end(), handle) != resumed.deleted.end(),
          "Reconnect failed to replay the unconfirmed Abandon projection");
  resumed.receipt(resumed.tick);
  advance(world, resumed);
  require(world.players().live_count() == 0,
          "Physical recovery on the start page silently rejoined the world");
  resumed.send(requests({{10, client_command::ready, {1}}}));
  advance(world, resumed);
  const auto reborn = sole_player(world).body;
  require(sole_player(world).life != life && reborn != body &&
              sole_player(world).phase == sim::PlayerPhase::alive &&
              world.profile(reborn)->health == world.profile(reborn)->max_health &&
              resumed.diagnostic().at("entityHandle").as_integer() == handle + 32768,
          "Ready after Abandon did not create a fresh full-health life and wire generation");
  resumed.send(requests({{9, client_command::leave_run, {}}}));
  advance(world, resumed);
  require(sole_player(world).body == reborn && world.players().live_count() == 1,
          "A retransmitted Abandon retired the new life");
}

void sacrifice_consumption(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto identity = guests.identify("").token;
  require(guests.pickup(identity, "sacrifice", 108, 7, 2).committed &&
              guests.change_equipment(identity, "active",
                  florr::store::equipment_operation::equip_from_inventory, {{2, 108, 7}}).committed &&
              guests.change_equipment(identity, "reserve",
                  florr::store::equipment_operation::assign_secondary, {{7, 108, 7}}).committed,
          "Cannot prepare active and reserve Sacrifices");
  w::WorldInstance world(core::WorldInstanceId(49), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  sessions.configure_rewards(world);
  Client actor(sessions);
  actor.identify(identity);
  actor.send(requests({{1, client_command::ready, {1}}}));
  world.enqueue_level(actor.session.account(), 75);
  advance(world, actor);
  const auto player = sole_player(world);
  const auto handle = static_cast<std::uint32_t>(actor.diagnostic().at("entityHandle").as_integer());
  const auto version = guests.profile_version(identity);
  world.enqueue_kill(player.life);
  world.enqueue_kill(player.life);
  advance(world, actor);
  require(std::ranges::count_if(world.events(), [](const auto& event) {
            return event.template is<florr::world::event::Sacrifice>();
          }) == 1 && guests.profile_version(identity) == version + 1 &&
              actor.inventory[1087] == 1 && actor.entities.at(handle).equipment[2].type == 0 &&
              actor.entities.at(handle).equipment[7] == wire::EquippedPetal{108, 7} &&
              world.loadout(player.account)->at(2).kind == w::Petal::none,
          "A successful summon must spend exactly the equipped copy and update the native profile");
  require(std::ranges::count_if(actor.localized_notices, [](const auto& notice) {
            return notice.first == wire::chat_key_id("Chat/MobSpawnedHere") &&
                   notice.second.size() == 2 && notice.second[1] == "sacrifice";
          }) == 1, "Sacrifice must announce the summon once using the native special argument");
  Client reloaded(sessions);
  reloaded.identify(identity);
  reloaded.send(requests({{1, client_command::ready, {1}}}));
  advance(world, reloaded);
  require(reloaded.inventory[1087] == 1 && world.loadout(player.account)->at(2).kind == w::Petal::none &&
              world.loadout(player.account)->at(7).kind == w::Petal::sacrifice,
          "Reconnecting restored a spent Sacrifice or lost its reserve");
}

void replacement_pickup_resume(const std::filesystem::path& path, std::string& identity,
                               std::uint32_t quantity = 1) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(11), garden(), 37, content_catalog());
  world.set_drop_epoch("integration-first-boot");
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  sessions.configure_rewards(world);
  Client old(sessions);
  ready_input_death_continue(world, old);
  identity = old.identity;
  const auto old_life = sole_player(world).life;
  const auto old_body = sole_player(world).body;
  const auto old_resume_token = old.connection_token;

  Client current(sessions);
  current.identify(identity);
  current.receipt(current.tick);
  current.send(requests({{1, client_command::ready, {1}}}));
  advance(world, current);
  const auto life = sole_player(world).life;
  const auto body = sole_player(world).body;
  require(life != old_life && body != old_body &&
              world.players().live_count() == 1,
          "A fresh document must replace the previous run with exactly one new life");
  const auto before_stale = world.bodies().find(body)->position;
  const auto stale = old.send(requests({{7, client_command::input, input(0, 100, 5)}}));
  require(!stale.close && stale.frames.empty(),
          "Replaced document input must be ignored without forcing a reconnect");
  Client old_resume(sessions);
  require(
      old_resume.send(wire::Writer{}.u8(transport::resume_hello).cstring(old_resume_token).bytes)
          .close,
      "A replaced group's resume token stole account authority");
  advance(world, current);
  require(world.bodies().find(body)->position == before_stale && sole_player(world).life == life,
          "Old group input or resume changed the current life");
  current.send(requests({{2, client_command::input, input(0, 100)}}));
  advance(world, current);
  require(world.bodies().find(body)->position.x > before_stale.x,
          "New document did not own movement after replacement");

  current.send(requests({{3, client_command::input, input(0, 0)}}));
  advance(world, current);

  const auto position = world.bodies().find(body)->position;
  const auto drop = world.spawn_drop(w::Petal::basic, w::Rarity::unusual,
                                      position + core::Vec2{20, 0}, {}, quantity);
  advance(world, current);
  require(guests.pickup_count() == 0 && world.view(drop).has_value(),
          "A newly landed drop must appear before proximity pickup");
  const auto visible_drop = std::ranges::find_if(current.entities, [](const auto& entry) {
    return entry.second.drop;
  });
  require(visible_drop != current.entities.end() && visible_drop->second.collected == 0 &&
              visible_drop->second.render_layer == 10 && visible_drop->second.drop_count == quantity,
          "The original drop must be projected on the ground layer before pickup");
  const auto drop_handle = visible_drop->first;
  for (int i = 0; i < 6; ++i) world.step(0.05);
  require(guests.pickup_count() == 1 && guests.inventory(identity).size() == 3 &&
              guests.inventory(identity)[1].count == quantity &&
              guests.pending_pickups(identity).size() == 1 &&
              world.drops().empty(),
          "Real world proximity did not commit a unique pickup before removing the drop");
  sessions.prune_operations();
  const auto confirmed_before_profile = current.tick;
  const auto profiles_before = current.profiles;
  current.publish(false);
  require(current.entities.contains(drop_handle) &&
              current.entities.at(drop_handle).collected == 1 &&
              current.entities.at(drop_handle).drop_count == quantity &&
              current.entities.at(drop_handle).x ==
                  static_cast<float>(world.bodies().find(body)->position.x) &&
              current.entities.at(drop_handle).y ==
                  static_cast<float>(world.bodies().find(body)->position.y),
          "Committed loot must retain its native flight toward the collector before deletion");
  // Frozen type-major inventory layout: Basic(type 1), Unusual(rarity 1) is slot 11.
  require(current.profiles == profiles_before + 1 && current.inventory[11] == quantity &&
              std::accumulate(current.inventory.begin(), current.inventory.end(), std::uint64_t{}) ==
                  6 + quantity &&
              guests.pending_pickups(identity).size() == 1,
          "Post-commit profile must contain absolute inventory, with outbox pending until receipt");
  current.receipt(confirmed_before_profile);
  current.receipt(current.tick + 100);
  require(guests.pending_pickups(identity).size() == 1,
          "Older or impossible future receipts acknowledged an undelivered profile");
  current.receipt(current.tick);
  require(guests.pending_pickups(identity).empty(),
          "The actual delivered profile snapshot receipt did not acknowledge its outbox");
  current.publish();
  require(current.profiles == profiles_before + 1 && guests.pickup_count() == 1,
          "Repeating world projections re-sent rewards or changed absolute inventory");

  sessions.prune_operations();
  require(guests.pickup_count() == 0, "Confirmed pickups must be reclaimed between ticks");
  const auto resume_token = current.connection_token;
  current.session.disconnect();
  Client resumed(sessions);
  // A resumed socket reuses the document's identity without another identity command.
  resumed.identity = current.identity;
  require(
      !resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(resume_token).bytes).close,
      "Current physical session could not resume");
  advance(world, resumed);
  require(sole_player(world).life == life && sole_player(world).body == body &&
              world.players().live_count() == 1 && guests.inventory(identity)[1].count == quantity &&
              guests.inventory(identity)[0].count == 5,
          "Physical recovery changed life ownership or duplicated an already committed pickup");
  require(guests.pickup(identity, "last-unconfirmed", 5, 1).committed,
          "Cannot seed an unconfirmed pickup before shutdown");
  resumed.publish(false);
  require(resumed.pickup_notices.size() == 1 && guests.pending_pickups(identity).size() == 1,
          "Shutdown fixture requires an outstanding pickup notification");
}

void busy_session_writer(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  guests.enable_nonblocking_writes();
  w::WorldInstance world(core::WorldInstanceId(41), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions), other(sessions), joining(sessions);
  client.identify();
  other.identify();
  const auto name = wire::Writer{}.cstring("BusyPlayer").bytes;
  const auto batch = requests({{1, client_command::ready, {1}},
                               {2, client_command::nickname, name}});
  const auto encoded = client.codec.encode_client(batch);
  const auto greeting = joining.codec.encode_client(hello(""));
  sqlite3* raw{};
  require(sqlite3_open(path.string().c_str(), &raw) == SQLITE_OK, "Cannot open competing writer");
  std::unique_ptr<sqlite3, decltype(&sqlite3_close)> blocker(raw, sqlite3_close);
  require(sqlite3_exec(raw, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) == SQLITE_OK,
          "Cannot reserve session writer");
  const auto start = std::chrono::steady_clock::now();
  require(client.session.receive(encoded).retry && joining.session.receive(greeting).retry &&
              std::chrono::steady_clock::now() - start < std::chrono::milliseconds(100),
          "A competing commit must defer whole frames without waiting for SQLite");
  other.send(requests({{1, client_command::ready, {1}}, {2, client_command::input, input(0, 50)}}));
  world.step(.05);
  client.publish(false);
  other.publish();
  require(client.request_ack == 0 && other.request_ack == 2 && world.players().live_count() == 1 &&
              guests.name(client.identity).empty(),
          "Busy admission applied a prefix or blocked another client");
  blocker.reset();
  require(guests.pickup(client.identity, "while-queued", 1, 1).committed,
          "Cannot commit a pickup before retrying session feedback");
  client.observe(client.session.receive(encoded));
  require(client.pickup_notices.size() == 1 && client.inventory[11] == 1 &&
              guests.pending_pickups(client.identity).size() == 1,
          "Retried feedback must pair the new inventory with its unconfirmed pickup");
  joining.observe(joining.session.receive(greeting));
  const auto version = guests.profile_version(client.identity);
  client.send(batch);
  world.step(.05);
  client.publish();
  require(!client.closed && client.request_ack == 2 && !joining.identity.empty() &&
              client.pickup_notices.size() == 1 && guests.pending_pickups(client.identity).empty() &&
              guests.name(client.identity) == "BusyPlayer" &&
              guests.profile_version(client.identity) == version,
          "Retry lost codec state, changed request order or repeated a committed write");
}

void slow_reward_writer(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto writer = guests.open_reward_writer();
  w::WorldInstance world(core::WorldInstanceId(41), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  // Hold submitted work until explicitly released, including across new deaths.
  std::deque<app::Sessions::RewardTask> queue;
  sessions.set_reward_executor([&](auto task) { queue.push_back(std::move(task)); });
  sessions.configure_rewards(world);
  Client client(sessions);
  client.identify();
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto player = sole_player(world);
  const auto position = world.bodies().find(player.body)->position;
  const auto drop = world.spawn_drop(w::Petal::basic, w::Rarity::rare, position, player.account);
  for (int i = 0; i < 7; ++i) world.step(.05);
  const auto defeat = [&] {
    const auto point = world.bodies().find(player.body)->position + core::Vec2{45, 0};
    const auto rock = world.spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common, point);
    world.profile(rock)->health = world.profile(rock)->max_health = 1;
    world.profile(rock)->damage = 0;
    world.step(.05);
    require(!world.profile(rock), "Expected a credited rock defeat");
  };
  defeat();
  defeat();
  require(queue.size() == 2 && world.rewards_pending() && world.profile(drop) &&
              guests.pickup_count() == 0 && guests.experience(client.identity) == 0,
          "Slow commits must keep the original batch and let simulation advance");
  const auto finish = [&] {
    require(!queue.empty(), "Missing deferred reward transaction");
    queue.front()(*writer);
    queue.pop_front();
  };
  finish();
  finish();
  world.step(.05);
  require(!world.profile(drop) && guests.pickup_count() == 1 &&
              guests.experience(client.identity) == 1 && queue.size() == 1,
          "A completed defeat must retire only the submitted prefix");
  finish();
  world.step(.05);
  require(!world.rewards_pending() && queue.empty() && guests.experience(client.identity) == 2 &&
              std::ranges::count_if(world.events(), [&](const auto& event) {
                return event.template is<florr::world::event::Pickup>() && event.entity == drop && event.life == player.life;
              }) == 1,
          "Deferred rewards must settle once for the original collector");

  client.publish(false);
  const auto rock_drops = world.drops();
  for (const auto& loot : rock_drops) world.erase_entity(loot.entity);
  const auto retry = world.spawn_drop(w::Petal::basic, w::Rarity::epic,
                                      world.bodies().find(player.body)->position, player.account);
  for (int i = 0; i < 7; ++i) world.step(.05);
  sqlite3* blocker{};
  require(sqlite3_open(path.string().c_str(), &blocker) == SQLITE_OK &&
              sqlite3_exec(blocker, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) == SQLITE_OK,
          "Cannot hold a competing writer during a deferred claim");
  finish();
  client.receipt(client.tick);
  world.step(.05);
  sqlite3_close(blocker);
  require(world.profile(retry) && guests.pickup_count() == 1 &&
              guests.pending_pickups(client.identity).empty(),
          "A busy SQLite writer must defer the claim without blocking in-memory receipts");
  client.receipt(client.tick);
  require(guests.pending_pickups(client.identity).empty(), "A deferred receipt must retry");
  for (int i = 0; i < 12; ++i) world.step(.05);
  finish();
  world.step(.05);
  require(!world.profile(retry) && queue.empty() && guests.pickup_count() == 2,
          "A failed deferred claim must become collectible again");

  const auto contact = world.bodies().find(player.body)->position;
  const auto first = world.spawn_drop(w::Petal::basic, w::Rarity::rare, contact);
  for (int i = 0; i < 7; ++i) world.step(.05);
  const auto second = world.spawn_drop(w::Petal::basic, w::Rarity::rare, contact);
  for (int i = 0; i < 7; ++i) world.step(.05);
  require(queue.size() == 1 && world.profile(first) && world.profile(second),
          "Only one pickup batch per map may be in flight");
  world.bodies().find(player.body)->position += core::Vec2{500, 0};
  finish();
  world.step(.05);
  finish();
  world.step(.05);
  require(!world.profile(first) && !world.profile(second) && guests.pickup_count() == 4 &&
              !world.rewards_pending() && queue.empty(),
          "Leaving pickup range during a slow commit must preserve later contact claims");

  defeat();
  defeat();
  finish();
  sessions.set_reward_executor([&](auto task) { task(*writer); });
  world.finish_rewards();
  require(!world.rewards_pending() && guests.experience(client.identity) == 4,
          "Stopping between ticks must also commit rewards queued behind the last write");
}

void delayed_pickup_receipts(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(31), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  sessions.configure_rewards(world);
  Client client(sessions);
  client.identify();
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto& player = sole_player(world);
  const auto position = world.bodies().find(player.body)->position;
  world.spawn_drop(w::Petal::basic, w::Rarity::unusual, position, player.account);
  world.spawn_drop(w::Petal::basic, w::Rarity::rare, position, player.account);
  sqlite3* writer{};
  require(sqlite3_open(path.string().c_str(), &writer) == SQLITE_OK &&
              sqlite3_exec(writer, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) == SQLITE_OK,
          "Cannot hold a competing reward writer");
  sessions.phases = {};
  for (int i = 0; i < 7; ++i) world.step(.05);
  sqlite3_close(writer);
  require(world.drops().size() == 2 && world.drops().front().pickup_attempted &&
              guests.pending_pickups(client.identity).empty() &&
              sessions.phases.database < std::chrono::milliseconds(100),
          "A busy writer must defer the batch without blocking simulation or consuming drops");
  for (int i = 0; i < 12; ++i) world.step(.05);
  client.publish(false);
  require(world.drops().empty() && guests.pending_pickups(client.identity).size() == 2,
          "The deferred batch must commit exactly once after the writer releases the lock");
  const auto first = client.tick;
  guests.pickup(client.identity, "next", 1, 1);
  client.publish(false);
  client.receipt(first);
  const auto pending = guests.pending_pickups(client.identity);
  require(pending.size() == 1 && pending.front().key == "next",
          "A delayed receipt must retire exactly the profile it observed");
  client.receipt(client.tick);
  require(guests.pending_pickups(client.identity).empty(), "Latest receipt did not drain the queue");

  std::vector<florr::store::PickupClaim> burst;
  for (int i = 0; i < 129; ++i) {
    burst.push_back({client.identity, "burst-" + std::to_string(i), 1, 1, 1});
  }
  guests.claim_pickups(burst, "batch");
  client.publish(false);
  const auto burst_tick = client.tick;
  guests.pickup(client.identity, "after-burst", 1, 1, 3);
  client.publish(false);
  require(client.pickup_notices.size() == 3 + burst.size() + 1 &&
              client.pickup_notices.back()[2] == 3,
          "Unacknowledged pages must not obscure or repeat subsequent pickup notices");
  client.receipt(burst_tick);
  require(guests.pending_pickups(client.identity).size() == 2,
          "One receipt must retire at most one batch");
  client.receipt(client.tick);
  require(guests.pending_pickups(client.identity).empty(), "Cumulative receipt missed the last page");
}

void drop_merge_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(25), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  world.set_pickup_handler([&](auto account, const auto& drop) {
    return sessions.commit_pickup(account, drop);
  });
  Client client(sessions);
  client.identify();
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto player = sole_player(world);
  const auto origin = world.bodies().find(player.body)->position + core::Vec2{300, 0};
  const auto source = world.spawn_drop(w::Petal::basic, w::Rarity::unusual, origin, player.account);
  const auto target = world.spawn_drop(w::Petal::basic, w::Rarity::unusual,
                                       origin + core::Vec2{80, 0}, player.account, 2);
  advance(world, client);
  const auto handle_at = [&](core::Vec2 position) {
    const auto found = std::ranges::find_if(client.entities, [&](const auto& entry) {
      return entry.second.drop && entry.second.x == static_cast<float>(position.x) &&
          entry.second.y == static_cast<float>(position.y);
    });
    require(found != client.entities.end(), "Cannot find the native ground card");
    return found->first;
  };
  const auto source_handle = handle_at(origin);
  const auto target_handle = handle_at(origin + core::Vec2{80, 0});
  world.step(.6);
  client.publish();
  require(!world.view(source) && world.view(target)->drop_count == 3 &&
              client.entities.at(target_handle).drop_count == 3 &&
              client.entities.at(source_handle).collected == 1 &&
              client.entities.at(source_handle).x == client.entities.at(target_handle).x &&
              client.entities.at(source_handle).y == client.entities.at(target_handle).y &&
              guests.pickup_count() == 0,
          "Merging must publish a count delta and native card flight without an inventory claim");
  world.bodies().find(player.body)->position = world.view(target)->position;
  advance(world, client);
  require(guests.pickup_count() == 1 && world.drops().empty() &&
              client.entities.at(target_handle).collected == 1 &&
              client.entities.at(target_handle).drop_count == 3 &&
              client.entities.at(source_handle).collected == 1,
          "Collecting a merge target during its source's flight must credit the stack exactly once");
  require(client.inventory[11] == 3, "The durable inventory must contain all merged copies");

  const auto next_origin = world.bodies().find(player.body)->position + core::Vec2{300, 0};
  world.spawn_drop(w::Petal::basic, w::Rarity::unusual, next_origin, player.account, 2);
  const auto next_target = world.spawn_drop(w::Petal::basic, w::Rarity::unusual,
      next_origin + core::Vec2{80, 0}, player.account, 4);
  advance(world, client);
  const auto next_handle = handle_at(next_origin + core::Vec2{80, 0});
  world.step(.6);
  world.bodies().find(player.body)->position = world.view(next_target)->position;
  world.step(.05);
  client.publish();
  require(client.entities.at(next_handle).collected == 1 &&
              client.entities.at(next_handle).drop_count == 6 &&
              client.inventory[11] == 9 && guests.pickup_count() == 2,
          "Merge and pickup between projections must retain the final native and durable quantity");
}

void egg_summon_slot_projection(const std::filesystem::path& path, w::Petal kind) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(47), garden(), 43, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto type = w::client_petal(kind);
  require(guests.pickup(client.identity, "egg", type, 0, 1).committed, "Cannot seed Egg equipment");
  const auto equipment = wire::Writer{}.u8(0).varuint(type).u8(0).bytes;
  client.send(requests({{1, client_command::equip_from_inventory, equipment},
                        {2, client_command::ready, {1}}}));
  advance(world, client);
  const auto life = sole_player(world).life;
  const auto shells_ready = [&] {
    return std::ranges::all_of(world.petal_states(), [](const auto& egg) {
      return egg.loadout_slot != 0 || egg.entity.valid();
    });
  };
  const auto recharge_ticks = static_cast<unsigned>(std::ceil(
      *content_catalog()->petal(kind).rarities[w::Rarity::common]->reload_seconds / .05)) + 1;
  for (unsigned tick = 0; tick < recharge_ticks && !shells_ready(); ++tick) advance(world, client);
  require(shells_ready(), "Entry Egg shells must finish recharging before hatching");
  for (const auto& egg : world.petal_states()) {
    if (egg.loadout_slot == 0) world.profile(egg.entity)->health = 0;
  }
  advance(world, client);
  std::vector<core::EntityId> summons;
  for (const auto& entity : world.visible_entities()) {
    auto* value = world.profile(entity.id);
    if (value->kind == w::EntityKind::mob && value->owner_life == life) {
      summons.push_back(entity.id);
      value->health = value->max_health * .5;
    }
  }
  require(summons.size() == (kind == w::Petal::ant_egg ? 4u : 1u), "Egg projection lacks hatchlings");
  advance(world, client);
  const auto slot = std::find_if(client.entities.begin(), client.entities.end(),
      [](const auto& entry) {
        return entry.second.petal_slot == 0 && entry.second.petal_health == 127;
      });
  require(slot != client.entities.end() && slot->second.recharge_progress == 65535,
          "The original slot protocol must show hatchling health with a full ready mask");
  const auto handle = slot->first;
  for (const auto id : summons) world.profile(id)->health = 0;
  advance(world, client);
  require(client.entities.at(handle).recharge_progress == 0 && world.drops().empty(),
          "Hatchling death must start native slot recharge without creating drops");
  advance(world, client);
  require(client.entities.at(handle).recharge_progress > 0 &&
              client.entities.at(handle).recharge_progress < 65535,
          "Native Egg recharge must advance only after hatchling death");
  client.send(requests({{3, client_command::unequip_to_inventory, equipment}}));
  advance(world, client);
  require(client.entities.at(handle).petal_health == 255 &&
              client.entities.at(handle).recharge_progress == 65535,
          "Unequipping must clear the retained native Egg health and recharge state");
}

void equipment_lifecycle(const std::filesystem::path& path) {
  std::string identity;
  {
    florr::store::Guests guests(path);
    w::WorldInstance world(core::WorldInstanceId(13), garden(), 43, content_catalog());
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    identity = client.identity;
    client.send(requests({{1, client_command::ready, {1}}}));
    advance(world, client);
    const auto account = sole_player(world).account;
    const auto life = sole_player(world).life;
    const auto handle =
        static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
    require(client.entities.at(handle).equipment[0].type == 1,
            "Starter equipment was not projected through the original descriptor field");
    client.send(requests({{2, client_command::unequip_to_inventory, {0, 1, 0}},
                          {3, client_command::equip_from_inventory, {0, 5, 0}}}));
    advance(world, client);
    require(world.loadout(account)->at(0).kind == w::Petal::rose &&
                client.entities.at(handle).equipment[0].type == 5 && client.inventory[10] == 5 &&
                client.inventory[50] == 1,
            "Inventory drag replacement must update authoritative and projected equipment");
    const auto slots = world.petal_states();
    require(slots.size() == 5 && std::count_if(slots.begin(), slots.end(),
                                               [](const auto& slot) {
                                                 return slot.kind == w::Petal::rose &&
                                                        !slot.entity.valid() &&
                                                        slot.reload_remaining > 0;
                                               }) == 1,
            "Changed combat petal must replace its old entity and enter recharge");
    const auto active_slot = std::find_if(client.entities.begin(), client.entities.end(),
        [](const auto& entry) { return entry.second.petal_health != 0; });
    require(active_slot != client.entities.end() && active_slot->second.petal_slot == 0 &&
                active_slot->second.recharge_progress < 65535 && active_slot->second.petal_health == 255,
            "A recharging slot must suppress the health mask");
    const auto slot_handle = active_slot->first;
    const auto early = active_slot->second.recharge_progress;
    for (int i = 0; i < 10; ++i) {
      advance(world, client);
    }
    require(client.entities.at(slot_handle).recharge_progress > early &&
                client.entities.at(slot_handle).recharge_progress < 65535 &&
                client.entities.at(slot_handle).petal_health == 255,
            "Recharge must advance while the health mask stays clear");
    for (int i = 0; i < 60 && client.entities.at(slot_handle).recharge_progress < 65535; ++i) {
      advance(world, client);
    }
    const auto equipped = world.petal_states();
    const auto rose = std::find_if(equipped.begin(), equipped.end(), [](const auto& slot) {
      return slot.loadout_slot == 0;
    });
    require(rose != equipped.end() && rose->entity.valid() &&
                client.entities.at(slot_handle).recharge_progress == 65535,
            "Recharge must end when the petal is available");
    auto* rose_profile = world.profile(rose->entity);
    require(rose_profile != nullptr, "A recharged petal must have a combat profile");
    rose_profile->health = rose_profile->max_health * .5;
    advance(world, client);
    require(client.entities.at(slot_handle).petal_health == 127 &&
                client.entities.at(slot_handle).recharge_progress == 65535,
            "An equipped petal at half health must show a half mask with no recharge");
    const auto depleted = rose->entity;
    rose_profile->health = -5;
    advance(world, client);
    require(!world.bodies().find(depleted) &&
                client.entities.at(slot_handle).petal_health == 255 &&
                client.entities.at(slot_handle).recharge_progress == 0,
            "Negative petal health must immediately switch the native slot HUD to recharge");
    advance(world, client);
    require(client.entities.at(slot_handle).recharge_progress > 0 &&
                client.entities.at(slot_handle).recharge_progress < 65535,
            "A petal depleted below zero must keep advancing its recharge");
    client.send(requests({{4, client_command::equip_from_inventory, {5, 5, 0}}}));
    advance(world, client);
    require(!client.notices.empty() && client.entities.at(handle).equipment[5].type == 0,
            "Unavailable inventory copies must be rejected and the loadout corrected");
    client.send(requests({{5, client_command::assign_secondary, {5, 1, 0}},
                          {6, client_command::swap_equipment, {0, 5, 0, 5, 1, 0}}}));
    advance(world, client);
    require(world.loadout(account)->at(0).kind == w::Petal::basic &&
                world.loadout(account)->at(5).kind == w::Petal::rose &&
                client.entities.at(handle).equipment[5].type == 5,
            "Reserve swap must update simulation and both projected equipment rows");
    world.enqueue_kill(life);
    advance(world, client);
    client.send(requests({{7, client_command::continue_after_death, {}}}));
    advance(world, client);
    require(sole_player(world).life != life && world.loadout(account)->at(5).kind == w::Petal::rose,
            "Continue must preserve the saved loadout across a new life");
    require(guests.pickup(identity, "craft-fixture", 5, 0, 5).committed,
            "Cannot seed free craft materials");
    client.send(requests({{8, client_command::craft, {5, 6, 5, 0}}}));
    const auto result = client.craft_results.back();
    require(result[1] == 5 && result[2] == 0 && result[4] >= 1 && result[4] <= 5 &&
                client.inventory[50] == 6 - result[4] && client.inventory[51] == result[3] &&
                guests.equipment(identity).back() == florr::store::EquipmentEntry{5, 5, 0},
            "Craft feedback and full profile must agree without consuming reserve equipment");
    const auto version = guests.profile_version(identity);
    client.send(requests({{8, client_command::craft, {5, 6, 5, 0}}}));
    require(client.craft_results.size() == 1 && guests.profile_version(identity) == version,
            "Reliable request retries cannot consume or roll craft materials twice");
    require(guests.pickup(identity, "batch-fixture", 48, 2, 200).committed,
            "Cannot seed bulk craft materials");
    const auto selected = wire::Writer{}.varuint(137).varuint(200).varuint(48).u8(2).bytes;
    const auto batch_version = guests.profile_version(identity);
    client.send(requests({{9, client_command::craft, selected}}));
    const auto partial = client.craft_results.back();
    require(
        client.craft_results.size() == 2 && partial[1] == 48 && partial[2] == 2 &&
            partial[4] > 132 && partial[4] <= 137 && partial[3] * 5 <= partial[4] &&
            partial[0] == (partial[3] != 0) && client.inventory[482] == 200 - partial[4] &&
            client.inventory[483] == partial[3] &&
            guests.profile_version(identity) == batch_version + 1,
        "A wide partial batch must publish one aggregate feedback and matching absolute profile");
    client.send(requests({{9, client_command::craft, selected}}));
    require(client.craft_results.size() == 2 &&
                guests.profile_version(identity) == batch_version + 1,
            "Retransmitting a batch cannot spend or reroll any part of it");
    const auto remaining = static_cast<std::uint32_t>(client.inventory[482]);
    const auto all = wire::Writer{}.varuint(remaining).varuint(remaining).varuint(48).u8(2).bytes;
    client.send(requests({{10, client_command::craft, all}}));
    const auto complete = client.craft_results.back();
    require(client.craft_results.size() == 3 && client.inventory[482] < 5 &&
                client.inventory[482] == remaining - complete[4] &&
                client.inventory[483] == partial[3] + complete[3] &&
                guests.equipment(identity).back() == florr::store::EquipmentEntry{5, 5, 0},
            "Craft-all must spend only the selected rarity and preserve equipment");
    require(guests.pickup(identity, "square-batch", 4, 1, 250).committed,
            "Cannot seed batch Square materials");
    const auto squares = wire::Writer{}.varuint(250).varuint(250).varuint(4).u8(1).bytes;
    client.send(requests({{11, client_command::craft, squares}}));
    const auto produced = client.craft_results.back()[3];
    client.send(requests({{11, client_command::craft, squares}}));
    for (int tick = 0; tick < 3; ++tick) advance(world, client);
    require(client.craft_results.size() == 4 &&
                std::ranges::count_if(client.localized_notices, [](const auto& notice) {
                  return notice.first == wire::chat_key_id("Chat/PetalCraftedUnnamed") &&
                         notice.second == std::vector<std::string>{"4/2"};
                }) == produced,
            "Craft-all must announce each successful Square once, including after a retry");
  }
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(14), garden(), 47, content_catalog());
  app::Sessions sessions(guests, &world);
  Client restored(sessions);
  restored.identify(identity);
  restored.send(requests({{1, client_command::ready, {1}}}));
  advance(world, restored);
  const auto handle =
      static_cast<std::uint32_t>(restored.diagnostic().at("entityHandle").as_integer());
  require(
      world.loadout(sole_player(world).account)->at(5).kind == w::Petal::rose &&
          restored.entities.at(handle).equipment[5].type == 5,
      "Host restart must restore the saved reserve and active equipment through the real protocol");
}

void saved_loadout_switches(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(26), garden(), 43, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto identity = client.identity;
  client.receipt(client.tick);
  require(client.settings.auto_save == true && client.settings.loadouts.empty(),
          "New accounts must initialize the native auto-save default");
  wire::SavedLoadout basic{0};
  for (unsigned slot = 0; slot < 5; ++slot) basic.equipment[slot] = {1, 0};
  wire::SavedLoadout desired{19};
  desired.equipment[0] = {5, 2};
  desired.equipment[5] = {1, 0};
  desired.zoom = 0.75f;
  wire::PlayerSettings saved{{basic, desired}, false};
  const auto settings_command = wire::player_settings_command(saved);
  const Bytes settings_payload(settings_command.begin() + 1, settings_command.end());
  client.send(
      requests({{1, client_command::settings, settings_payload}, {2, client_command::ready, {1}}}));
  advance(world, client);
  const auto account = sole_player(world).account;
  const auto handle =
      static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  require(world.loadout(account)->at(0).kind == w::Petal::basic &&
              client.entities.at(handle).equipment == basic.equipment &&
              guests.settings(identity).loadouts.size() == 2 &&
              client.settings.auto_save == false,
          "Saving native presets must retain equipment and persist auto-save");
  const auto selection = [](std::uint8_t index, const wire::Equipment& equipment) {
    wire::Writer fields;
    fields.u8(index);
    for (const auto& item : equipment) {
      fields.varuint(item.type);
      if (item.type) fields.u8(item.rarity);
    }
    return fields.bytes;
  };
  auto actual = desired.equipment;
  actual[0].rarity = 0;  // The native client chooses the owned Rose rarity.
  const auto switch_payload = selection(19, actual);
  client.send(requests({{3, client_command::select_loadout, switch_payload}}));
  advance(world, client);
  const auto persisted = guests.settings(identity);
  require(world.loadout(account)->at(0).kind == w::Petal::rose &&
              client.entities.at(handle).selected_loadout == 19 &&
              client.entities.at(handle).equipment == actual &&
              persisted.selected_loadout == 19 && persisted.loadouts.back().equipment.front().rarity == 2,
          "L/K must equip the owned descriptors while retaining the desired saved rarity");
  const auto version = guests.profile_version(identity);
  client.send(requests({{3, client_command::select_loadout, switch_payload},
                        {4, client_command::select_loadout, selection(0, basic.equipment)}}));
  advance(world, client);
  require(guests.profile_version(identity) == version + 1 &&
              client.entities.at(handle).equipment == basic.equipment &&
              guests.settings(identity).selected_loadout == 0,
          "A repeated saved-loadout request must not block or repeat the next selection");
  client.send(requests({{5, client_command::select_loadout, selection(20, actual)},
                        {6, client_command::select_loadout, selection(19, desired.equipment)}}));
  advance(world, client);
  require(client.notices.size() >= 2 && guests.settings(identity).selected_loadout == 0 &&
              client.entities.at(handle).equipment == basic.equipment,
          "Invalid preset indices or unavailable copies changed live equipment");
  client.send(requests({{7, client_command::select_loadout, selection(2, {})}}));
  advance(world, client);
  require(guests.equipment(identity).empty() && guests.settings(identity).selected_loadout == 2 &&
              client.entities.at(handle).selected_loadout == 2 &&
              client.entities.at(handle).equipment == wire::Equipment{},
          "Selecting an empty saved slot must clear the whole native loadout");
  Client restored(sessions);
  restored.identify(identity);
  require(restored.settings.loadouts.size() == 2 && restored.settings.auto_save == false &&
              restored.settings.loadouts.back().index == 19 &&
              restored.settings.loadouts.back().equipment == desired.equipment &&
              restored.settings.loadouts.back().zoom == 0.75f,
          "A fresh document must restore native saved presets, desired rarity and zoom");
  restored.send(requests({{1, client_command::ready, {1}}}));
  advance(world, restored);
  const auto restored_handle =
      static_cast<std::uint32_t>(restored.diagnostic().at("entityHandle").as_integer());
  require(restored.entities.at(restored_handle).selected_loadout == 2 &&
              restored.entities.at(restored_handle).equipment == wire::Equipment{},
          "A fresh document must restore the selected empty preset through the player entity");
  restored.send(requests({{2, client_command::select_loadout, selection(19, actual)}}));
  advance(world, restored);
  Client reopened(sessions);
  reopened.identify(identity);
  reopened.send(requests({{1, client_command::ready, {1}}}));
  advance(world, reopened);
  const auto reopened_handle =
      static_cast<std::uint32_t>(reopened.diagnostic().at("entityHandle").as_integer());
  require(reopened.entities.at(reopened_handle).selected_loadout == 19 &&
              reopened.entities.at(reopened_handle).equipment == actual,
          "A fresh document must restore the selected K-bank preset and its actual equipment");
}

void localized_mob_chat(const std::filesystem::path& path, w::Rarity rarity, wire::ChatColor color) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(50), garden(), 73, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client alice(sessions), bob(sessions), carol(sessions), dana(sessions);
  const auto enter = [&](Client& client, const char* name, unsigned level) {
    const auto token = guests.identify("").token;
    require(guests.set_name(token, name).committed, "Cannot name chat fixture player");
    client.identify(token);
    client.send(requests({{1, client_command::ready, {1}}}));
    world.enqueue_level(client.session.account(), level);
  };
  enter(alice, "Alice", 75);
  enter(bob, "Bobby", 75);
  enter(carol, "Carol", 74);
  enter(dana, "Dana", 75);
  world.step(.05);
  for (auto* client : {&alice, &bob, &carol, &dana}) client->publish();
  alice.send(requests({{2, client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes}}));
  bob.send(requests({{2, client_command::squad_accept, {}}}));
  const auto rock = world.spawn_mob_from_catalog(w::Mob::rock, rarity, {6500, 6500});
  auto* target = world.profile(rock);
  target->health = target->max_health = 100;
  target->damage = target->armor = 0;
  const auto hit = [&](Client& client, double amount) {
    const auto account = client.session.account();
    const auto shot = world.spawn_entity(w::EntityKind::projectile, "chat test",
        world.bodies().find(rock)->position, 1, 1, account, world.players().find_account(account)->life);
    world.profile(shot)->damage = amount;
    world.profile(shot)->lifetime = 1;
    world.step(.05);
  };
  hit(alice, 60);
  world.profile(rock)->status.undead_until = world.elapsed() + 20;
  hit(dana, 500);
  require(world.profile(rock)->health == 40, "Undead must absorb the entire hit");
  world.profile(rock)->status.undead_until = 0;
  hit(alice, 39.5);
  hit(carol, 1);
  const auto mob = std::to_string(w::client_mob(w::Mob::rock)) + "/" +
                   std::to_string(w::client_rarity(rarity));
  for (auto* client : {&alice, &bob, &carol, &dana}) {
    client->publish();
    client->publish();
    const auto messages = [&](std::string_view key) {
      std::vector<std::vector<std::string>> result;
      for (const auto& [id, args] : client->localized_notices) {
        if (id == wire::chat_key_id(key)) result.push_back(args);
      }
      return result;
    };
    using Lines = std::vector<std::vector<std::string>>;
    require(messages("Chat/MobSpawnedHere") == (client == &carol ? Lines{} : Lines{{mob, ""}}),
            "High-rarity spawn notice must reach level 75+ once");
    require(messages("Chat/MobDefeated") == Lines{{mob, "2", "Alice", "Bobby"}},
            "Defeat must credit the highest contributor's squad, regardless of the last hit");
    require(client->defeat_color == color, "Defeat notice must use the mob's rarity color");
    const auto total = client == &alice ? "99.500000" : "0.500000";
    const auto expected = client == &alice || client == &carol ? Lines{{total, mob}} : Lines{};
    require(messages("Chat/DamageDone/Self") == expected,
            "Only contributors receive their own effective damage, including sub-1% hits");
  }
}

void localized_corpse_chat(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(51), garden(), 73, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client source(sessions), target(sessions);
  const auto identity = guests.identify("").token;
  require(guests.set_name(identity, "Alice").committed, "Cannot name corpse chat fixture");
  source.identify(identity);
  target.identify(guests.identify("").token);
  source.send(requests({{1, client_command::ready, {1}}}));
  target.send(requests({{1, client_command::ready, {1}}}));
  world.step(.05);
  source.publish();
  target.publish();
  const auto* actor = world.players().find_account(source.session.account());
  const auto* fallen = world.players().find_account(target.session.account());
  world.bodies().find(fallen->body)->position =
      world.bodies().find(actor->body)->position + core::Vec2{70, 0};
  w::Loadout equipped{};
  equipped[0] = {w::Petal::mark, w::Rarity::super};
  world.enqueue_loadout(actor->account, equipped);
  world.enqueue_kill(fallen->life);
  for (int tick = 0; tick < 50; ++tick) world.step(.05);
  target.publish();
  require(target.localized_notices.empty(), "An incomplete Dark Mark must not notify the target");
  for (int tick = 0; tick < 210; ++tick) world.step(.05);
  target.publish();
  world.enqueue_rescue(actor->controller, actor->life, fallen->life);
  world.step(.05);
  target.publish();
  source.publish();
  require(source.localized_notices.empty() && target.localized_notices.size() == 2 &&
              target.localized_notices[0].first == wire::chat_key_id("Chat/Marked") &&
              target.localized_notices[1].first == wire::chat_key_id("Chat/Revived") &&
              std::ranges::all_of(target.localized_notices, [](const auto& notice) {
                return notice.second == std::vector<std::string>{"Alice"};
              }), "Only the target should receive one named message per completed mark or rescue");
}

void squad_authoritative_status(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(20), garden(), 73, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client alice(sessions), bob(sessions);
  const auto alice_identity = guests.identify("").token;
  const auto bob_identity = guests.identify("").token;
  require(guests.set_name(alice_identity, "Alice").committed &&
              guests.set_name(bob_identity, "Bobby").committed,
          "Cannot name squad projection fixture");
  alice.identify(alice_identity);
  bob.identify(bob_identity);
  alice.send(requests({{1, client_command::ready, {1}}}));
  bob.send(requests({{1, client_command::ready, {1}}}));
  world.step(.05);
  alice.publish();
  bob.publish();
  alice.send(requests({{2, client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes}}));
  bob.send(requests({{2, client_command::squad_accept, {}}}));
  alice.publish();
  require(std::ranges::any_of(alice.localized_notices, [](const auto& notice) {
            return notice.first == wire::chat_key_id("Chat/Squad/InviteSent") &&
                   notice.second == std::vector<std::string>{"Bobby"};
          }), "Native squad fixture invitation failed");
  const auto member = [&]() -> const Client::EntityRecord& {
    const auto found = std::ranges::find_if(alice.entities, [](const auto& entry) {
      return entry.second.squad_names[0] == "Bobby";
    });
    require(found != alice.entities.end(), "Missing native squad roster");
    return found->second;
  };
  const auto* player = world.players().find_account(bob.session.account());
  const auto old_life = player->life;
  world.bodies().find(player->body)->position = {6500, 6500};
  for (unsigned tick = 0; tick < 80; ++tick) world.step(.05);
  alice.publish();
  const auto old_flower = member().squad_flowers[0];
  require(old_flower && member().squad_flags[0] == 5 && alice.entities.contains(old_flower),
          "A distant living squad member must retain its native flower and alive fallback");
  const auto corpse_position = world.bodies().find(player->body)->position;
  world.enqueue_kill(old_life);
  world.step(.05);
  alice.publish();  // Bob has not published his death.
  require(member().squad_flags[0] == 1 && member().squad_flowers[0] == old_flower &&
              alice.entities.contains(old_flower) &&
              alice.entities.at(old_flower).health == 0 &&
              alice.entities.at(old_flower).render_layer == 6 &&
              alice.entities.at(old_flower).x == static_cast<float>(corpse_position.x) &&
              alice.entities.at(old_flower).y == static_cast<float>(corpse_position.y),
          "Squad status must retain the authoritative distant corpse before its member publishes");
  world.enqueue_respawn(player->controller, old_life);
  world.step(.05);
  alice.publish();  // Bob still has the previous logical body.
  require(member().squad_flags[0] == 5 && member().squad_flowers[0] &&
              member().squad_flowers[0] != old_flower &&
              alice.entities.contains(member().squad_flowers[0]),
          "Squad status must resolve the current authoritative flower after an unpublished respawn");
}

void antennae_visibility(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(16), garden(), 59, content_catalog());
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  require(guests.pickup(client.identity, "antennae", 17, 7).committed &&
              guests.pickup(client.identity, "mecha-antennae", 100, 7).committed,
          "Cannot seed vision equipment");
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto player = sole_player(world);
  const auto center = world.bodies().find(player.body)->position;
  const auto far = center + core::Vec2{2000, 0};
  const auto drop = world.spawn_drop(w::Petal::basic, w::Rarity::common, far);
  const auto edge = world.spawn_drop(w::Petal::rose, w::Rarity::common,
                                     center + core::Vec2{1236, 0});
  const auto corner = world.spawn_drop(w::Petal::rose, w::Rarity::common,
                                       center + core::Vec2{1220, 750});
  const auto above = world.spawn_drop(w::Petal::rose, w::Rarity::common,
                                      center + core::Vec2{0, 800});
  const auto outside_corner = world.spawn_drop(w::Petal::rose, w::Rarity::common,
                                               center + core::Vec2{1270, 800});
  const auto visible_at = [&](core::Vec2 position) {
    return std::any_of(client.entities.begin(), client.entities.end(), [&](const auto& entry) {
      return entry.second.drop && entry.second.x == static_cast<float>(position.x) &&
             entry.second.y == static_cast<float>(position.y);
    });
  };
  advance(world, client);
  require(!visible_at(far) && visible_at(world.bodies().find(edge)->position) &&
              visible_at(world.bodies().find(corner)->position) &&
              !visible_at(world.bodies().find(above)->position) &&
              !visible_at(world.bodies().find(outside_corner)->position),
          "Normal vision must cull distant entities and keep bodies intersecting its edge");
  client.send(requests({{2, client_command::input, input(0, 0, 0, 255, 1.2f)}}));
  advance(world, client);
  require(!visible_at(world.bodies().find(edge)->position) &&
              !visible_at(world.bodies().find(corner)->position) && client.entities.at(32770).zoom == 1,
          "Native user zoom must shrink interest without multiplying server camera zoom again");
  const auto zoomed = world.players().find_life(player.life)->camera_zoom;
  world.enqueue_input(player.controller, player.life, {1, 0, 0, 0, 255, 1});
  advance(world, client);
  require(world.players().find_life(player.life)->camera_zoom == zoomed,
          "A stale input sequence must not overwrite accepted camera zoom");
  world.enqueue_input(player.controller, player.life, {3, 0, 0, 0, 255, std::nan("")});
  advance(world, client);
  require(world.players().find_life(player.life)->camera_zoom == zoomed,
          "A non-finite input must not poison camera bounds");
  client.send(requests({{3, client_command::input, input(0, 0, 0, 255, 1)},
                        {4, client_command::equip_from_inventory, {0, 17, 7}}}));
  advance(world, client);
  require(visible_at(far) && client.entities.at(32770).zoom < 1,
          "Equipping Antennae must expand entity selection with the native camera zoom");
  world.bodies().find(drop)->position.x += 20;
  advance(world, client);
  require(visible_at(world.bodies().find(drop)->position),
          "Distant visible entities must continue receiving position deltas");
  client.send(requests({{5, client_command::leave_run, {}}}));
  advance(world, client);
  client.send(requests({{6, client_command::ready, {1}}}));
  advance(world, client);
  require(visible_at(world.bodies().find(drop)->position),
          "Ready with saved Antennae must use expanded interest for the full baseline");
  client.send(requests({{7, client_command::equip_from_inventory, {0, 100, 7}}}));
  advance(world, client);
  require(visible_at(world.bodies().find(drop)->position),
          "Mecha Antennae must expand interest using the same vision calculation");
  client.send(requests({{8, client_command::unequip_to_inventory, {0, 100, 7}}}));
  advance(world, client);
  require(!visible_at(world.bodies().find(drop)->position) && client.entities.at(32770).zoom == 1,
          "Unequipping vision equipment must retire distant entities and restore camera zoom");
  client.send(requests({{9, client_command::input, input(0, 0, 0, 255, 1.2f)}}));
  advance(world, client);
  const auto before_respawn = sole_player(world);
  world.enqueue_kill(before_respawn.life);
  world.step(.05);
  world.enqueue_respawn(before_respawn.controller, before_respawn.life);
  world.step(.05);
  const auto after_respawn = sole_player(world);
  require(after_respawn.life != before_respawn.life && after_respawn.camera_zoom == 1,
          "Respawn must reset the previous life's user camera zoom");
  world.enqueue_input(after_respawn.controller, before_respawn.life, {999, 0, 0, 0, 255, 10});
  world.step(.05);
  require(sole_player(world).camera_zoom == 1,
          "A delayed input for the dead life must not shrink the successor's interest");
}

void antennae_slow_consumer(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(18), garden(), 67, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  require(guests.pickup(client.identity, "wide-view", 100, 7).committed,
          "Cannot seed slow-consumer vision equipment");
  client.send(requests(
      {{1, client_command::equip_from_inventory, {0, 100, 7}}, {2, client_command::ready, {1}}}));
  advance(world, client);
  const auto center = world.bodies().find(sole_player(world).body)->position;
  core::EntityId moving;
  for (unsigned index = 0; index < 4200; ++index) {
    const auto entity = world.spawn_mob(w::Mob::rock,
        center + core::Vec2{1700.0 + index % 70, static_cast<double>(index / 70)}, 30, 75);
    if (!index) moving = entity;
  }
  client.publish(false);
  require(std::count_if(client.entities.begin(), client.entities.end(),
                        [](const auto& entry) { return entry.second.mob_type != 0; }) == 4200,
          "The first wide projection must contain every visible entity before throttling");
  const auto visible = std::find_if(client.entities.begin(), client.entities.end(),
      [&](const auto& entry) { return entry.second.x == static_cast<float>(center.x + 1700) &&
                                     entry.second.y == static_cast<float>(center.y); });
  require(visible != client.entities.end(), "Cannot find the moving wide-view entity");
  const auto handle = visible->first;
  const auto old_x = visible->second.x;
  const auto old_clock = client.entities.at(32771).monotonic_time;
  const auto projection_tick = client.diagnostic().at("lastProjectionTick").as_integer();
  world.bodies().find(moving)->position.x += 100;
  for (unsigned tick = 0; tick < 200; ++tick) client.publish(false);
  require(client.diagnostic().at("pendingProjections").as_integer() == 1 &&
              client.diagnostic().at("lastProjectionTick").as_integer() == projection_tick &&
              client.entities.at(handle).x == old_x && !client.closed &&
              client.entities.at(32771).monotonic_time > old_clock,
          "An unconfirmed wide view must receive bounded heartbeats without changing projection caches");
  client.receipt(client.tick);
  client.publish();
  require(client.entities.at(handle).x == old_x + 100 &&
              client.diagnostic().at("pendingProjections").as_integer() == 0,
          "A cumulative heartbeat receipt must release credit and project the latest position");

  // Small deltas also need a count bound when a consumer never acknowledges.
  for (unsigned tick = 0; tick < 100; ++tick) {
    world.bodies().find(moving)->position.x += 1;
    client.publish(false);
  }
  require(client.diagnostic().at("pendingProjections").as_integer() == 32 && !client.closed,
          "Small unconfirmed deltas must stop at the projection-count credit");
  client.receipt(client.tick);
  client.publish();
  require(client.entities.at(handle).x == static_cast<float>(world.bodies().find(moving)->position.x),
          "Resuming a throttled small stream must not lose changes made while waiting");
}

void antennae_repeated_switches(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"garden","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":51200,"maxY":51200},
    "playableRegion":{"minX":0,"minY":0,"maxX":51200,"maxY":51200},
    "spawn":[20736,24320],"collision":[],"spawnAreas":[],"checkpoints":[],
    "warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(19), std::move(map), 71, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  require(guests.pickup(client.identity, "switching-antennae", 17, 8).committed,
          "Cannot seed switching Antennae");
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto center = world.bodies().find(sole_player(world).body)->position;
  constexpr unsigned mob_count = 4200;
  for (unsigned index = 0; index < mob_count; ++index) {
    world.spawn_mob(w::Mob::rock,
        center + core::Vec2{1700.0 + (index % 70) * 5, (index / 70) * 5.0}, 30, 75);
  }
  std::uint32_t sequence = 1;
  std::map<std::uint32_t, std::uint32_t> previous_generations;
  bool reused_slot{};
  for (unsigned cycle = 0; cycle < 12; ++cycle) {
    client.send(requests({{++sequence, client_command::equip_from_inventory, {0, 17, 8}}}));
    advance(world, client);
    const auto visible_mobs = std::ranges::count_if(client.entities, [](const auto& entry) {
      return entry.second.mob_type != 0;
    });
    require(visible_mobs == mob_count,
            ("Antennae cycle " + std::to_string(cycle) + ": expected " +
             std::to_string(mob_count) + " mobs, got " + std::to_string(visible_mobs) +
             "; zoom=" + std::to_string(client.entities.at(32770).zoom)).c_str());
    std::set<std::uint32_t> slots;
    for (const auto& [handle, entity] : client.entities) {
      require(slots.insert(handle & 32767).second,
              "Each live native entity must own a different wire slot");
      if (!entity.mob_type) continue;
      const auto slot = handle & 32767;
      const auto old = previous_generations.find(slot);
      if (old != previous_generations.end()) {
        require(handle > old->second, "Reusing a wire slot must advance its generation");
        reused_slot = true;
      }
      previous_generations[slot] = handle;
    }
    client.send(requests({{++sequence, client_command::unequip_to_inventory, {0, 17, 8}}}));
    advance(world, client);
    require(std::ranges::none_of(client.entities, [](const auto& entry) {
              return entry.second.mob_type != 0;
            }), "Unequipping Antennae must remove the distant entities");
  }
  require(reused_slot && !client.closed,
          "Repeated Antennae switches must recycle native slots without closing the session");
}

void root_counter_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(17), garden(), 61, content_catalog());
  world.enqueue_fixture("empty");
  world.step(.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto type = w::client_petal(w::Petal::root);
  require(guests.pickup(client.identity, "roots", type, 2, 2).committed,
          "Cannot seed Root equipment");
  const auto equip = [&](std::uint8_t slot) {
    return wire::Writer{}.u8(slot).varuint(type).u8(2).bytes;
  };
  client.send(requests({{1, client_command::equip_from_inventory, equip(0)},
                        {2, client_command::equip_from_inventory, equip(1)},
                        {3, client_command::ready, {1}}}));
  advance(world, client);
  const auto active = std::find_if(client.entities.begin(), client.entities.end(),
      [](const auto& entry) { return entry.second.counter != 0; });
  require(active != client.entities.end() && active->second.petal_slot == 0 &&
              active->second.counter == 1,
          "The native slot must display zero Root layers immediately on Ready");
  require(std::ranges::any_of(client.entities, [](const auto& entry) {
            return entry.second.petal_slot == 1 && entry.second.petal_flags == 0 &&
                entry.second.recharge_progress == 0;
          }), "The duplicate Root must stay fully dark without the special-attack cross");
  const auto handle = active->first;
  const auto root_ready = [&] {
    return std::ranges::any_of(world.petal_states(), [](const auto& slot) {
      return slot.loadout_slot == 0 && slot.entity.valid();
    });
  };
  const auto recharge_ticks = static_cast<unsigned>(std::ceil(
      *content_catalog()->petal(w::Petal::root).rarities[w::Rarity::rare]->reload_seconds / .05)) + 1;
  for (unsigned tick = 0; tick < recharge_ticks && !root_ready(); ++tick) advance(world, client);
  require(root_ready(), "Root must finish entry recharge before growing armor");
  for (int step = 0; step < 45; ++step) advance(world, client);
  require(client.entities.at(handle).counter == 2 &&
              std::count_if(client.entities.begin(), client.entities.end(),
                            [](const auto& entry) { return entry.second.counter != 0; }) == 1,
          "Root growth must update the sole active native slot label without duplicating counters");
  const auto flower = sole_player(world).body;
  world.profile(flower)->status.burrow_until = world.elapsed() + 10;
  for (int step = 0; step < 45; ++step) advance(world, client);
  require(client.entities.at(handle).recharge_progress == 0 &&
              client.entities.at(handle).petal_flags == 0,
          "Ordinary suppression must stay fully dark without the native red cross");
  require(std::ranges::any_of(client.entities, [](const auto& entry) {
            return entry.second.petal_slot == 1 && entry.second.petal_flags == 0 &&
                entry.second.recharge_progress == 0;
          }), "Ordinary suppression must keep the duplicate Unstackable copy fully dark");
  world.profile(flower)->status.burrow_until = 0;
  advance(world, client);
  require(client.entities.at(handle).recharge_progress == 0 &&
              client.entities.at(handle).petal_flags == 0,
          "Re-enabling starts an uncrossed recharge at zero");
  client.send(requests({{4, client_command::unequip_to_inventory, equip(0)},
                        {5, client_command::unequip_to_inventory, equip(1)}}));
  advance(world, client);
  require(client.entities.at(handle).counter == 0,
          "Removing Root must clear its retained native counter through a delta");
  require(std::ranges::none_of(client.entities, [](const auto& entry) {
            return (entry.second.petal_flags & 2) != 0;
          }), "Unequipping a disabled petal must clear the native crossed-slot flag");
}

void equipment_visibility(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(15), garden(), 53, content_catalog());
  app::Sessions sessions(guests, &world);
  Client owner(sessions), viewer(sessions);
  const auto identity = guests.identify("").token;
  guests.record_mob_defeat(identity, "level-visibility-xp", 1, 0, 1000);
  owner.identify(identity);
  owner.send(requests({{1, client_command::ready, {1}}}));
  advance(world, owner);
  viewer.identify();
  viewer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, owner);
  viewer.publish();
  const auto viewer_handle = viewer.diagnostic().at("entityHandle").as_integer();
  const auto other = std::find_if(viewer.entities.begin(), viewer.entities.end(),
      [&](const auto& entry) { return entry.second.player && entry.first != viewer_handle; });
  require(other != viewer.entities.end() && other->second.equipment[0].type == 1,
          "Another player must initially project their saved starter equipment");
  const auto initial_level = world.player_level(owner.session.account());
  require(initial_level > 1 && other->second.level == initial_level,
          "Another player's initial projection must include their saved level");
  world.enqueue_level(owner.session.account(), initial_level + 1);
  advance(world, owner);
  viewer.publish();
  require(other->second.level == initial_level + 1,
          "Another player's level change must reach existing viewers without respawning");
  const auto viewer_life = world.players().find_account(viewer.session.account())->life;
  for (unsigned tick = 0; tick < 100 && std::ranges::count_if(
      world.petal_states(), [&](const auto& slot) {
        return slot.owner_life == viewer_life && slot.entity.valid();
      }) < 5; ++tick) {
    advance(world, owner);
    viewer.publish();
  }
  require(other->second.render_layer == 16 && viewer.entities.at(viewer_handle).render_layer == 16 &&
              std::count_if(viewer.entities.begin(), viewer.entities.end(), [&](const auto& entry) {
                const auto& petal = entry.second;
                return petal.petal && petal.render_layer == 15 && petal.petal_owner == viewer_handle;
              }) == 5,
          "The viewer's petals must use the owner's flower for native draw ordering");
  owner.send(requests({{2, client_command::equip_from_inventory, {0, 5, 0}}}));
  advance(world, owner);
  viewer.publish();
  require(other->second.equipment[0].type == 5 && other->second.equipment[1].type == 1,
          "Equipment changes must reach other players through a delta without a full respawn");
  guests.record_mob_defeat(owner.identity, "talent-visibility-xp", 1, 0, 10000);
  owner.send(requests({{3, client_command::buy_talent, {7}}}));
  advance(world, owner);
  viewer.publish();
  const auto owner_handle =
      static_cast<std::uint32_t>(owner.diagnostic().at("entityHandle").as_integer());
  require(owner.entities.at(owner_handle).talents[0] == 128 &&
              other->second.talents == owner.entities.at(owner_handle).talents,
          "Loadout talent bits must reach both the owner and other players' world components");
  owner.send(requests({{4, client_command::reset_talents, {}}}));
  advance(world, owner);
  viewer.publish();
  require(owner.entities.at(owner_handle).talents == wire::TalentBits{} &&
              other->second.talents == wire::TalentBits{},
          "Reset must clear retained world talent bits for every viewer");
  require(other->second.player_rarity == 0, "Starter equipment must use the Common level color");
  require(guests.pickup(identity, "level-color-rare", 1, 2).committed &&
              guests.pickup(identity, "level-color-legendary", 5, 4).committed &&
              guests.pickup(identity, "level-color-reserve", 1, 7).committed,
          "Cannot seed level color equipment");
  owner.send(requests({{5, client_command::equip_from_inventory, {0, 1, 2}},
                       {6, client_command::equip_from_inventory, {1, 5, 4}},
                       {7, client_command::equip_from_inventory, {10, 1, 7}}}));
  advance(world, owner);
  viewer.publish();
  require(other->second.player_rarity == 4 && owner.entities.at(owner_handle).player_rarity == 4,
          "Level color must use the highest active equipped rarity, excluding reserve slots");
  // A newly entering viewer must receive the same rarity in its full baseline.
  Client newcomer(sessions);
  newcomer.identify();
  newcomer.send(requests({{1, client_command::ready, {1}}}));
  advance(world, owner);
  newcomer.publish();
  require(std::any_of(newcomer.entities.begin(), newcomer.entities.end(), [&](const auto& entry) {
    return entry.second.player && entry.second.level == initial_level + 1 &&
           entry.second.player_rarity == 4;
  }), "A new viewer must receive the equipped level color without waiting for an equipment delta");
  owner.send(requests({{8, client_command::unequip_to_inventory, {1, 5, 4}}}));
  advance(world, owner);
  viewer.publish();
  require(other->second.player_rarity == 2, "Unequipping the highest rarity must reveal the next rarity");
  owner.send(requests({{9, client_command::unequip_to_inventory, {0, 1, 2}},
                       {10, client_command::unequip_to_inventory, {2, 1, 0}},
                       {11, client_command::unequip_to_inventory, {3, 1, 0}},
                       {12, client_command::unequip_to_inventory, {4, 1, 0}}}));
  advance(world, owner);
  viewer.publish();
  require(other->second.player_rarity == 0 &&
              owner.entities.at(owner_handle).player_rarity == 0,
          "An empty active loadout must return to Common even with a Super petal in reserve");
}

void mob_gallery_and_progression(const std::filesystem::path& path) {
  std::string identity;
  {
    florr::store::Guests guests(path);
    w::WorldInstance world(core::WorldInstanceId(19), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(0.05);
    app::Sessions sessions(guests, &world);
    unsigned deliveries = 0;
    world.set_mob_defeat_handler([&](const auto& defeat) {
      // Lose the first successful acknowledgement to exercise the world's retry.
      return sessions.commit_mob_defeat(defeat) && ++deliveries != 1;
    });
    Client winner(sessions);
    winner.identify();
    winner.receipt(winner.tick);
    winner.send(requests({{1, client_command::ready, {1}}}));
    advance(world, winner);
    identity = winner.identity;
    const auto player = sole_player(world).body;
    const auto defeat_rock = [&](w::Rarity rarity) {
      const auto position = world.bodies().find(player)->position;
      const auto rock = world.spawn_mob_from_catalog(w::Mob::rock, rarity,
                                                     position + core::Vec2{45, 0});
      world.profile(rock)->health = world.profile(rock)->max_health = 1;
      world.profile(rock)->damage = 0;
      // The defeat bookkeeping under test is independent of Armor; a Common
      // petal cannot penetrate an Epic Rock's catalog Armor otherwise.
      world.profile(rock)->armor = 0;
      advance(world, winner);
      require(!world.bodies().find(rock), "Contact did not defeat the low-HP Rock");
    };
    defeat_rock(w::Rarity::common);
    sessions.prune_operations();
    for (int tick = 0; tick < 12; ++tick) advance(world, winner);
    require(deliveries == 2 && winner.experience == 1 && guests.experience(identity) == 1,
            "Retrying a committed defeat must credit its experience only once");
    defeat_rock(w::Rarity::common);
    defeat_rock(w::Rarity::unusual);
    require(winner.experience == 4,
            "A missing XP row must use the rarity fallback");
    defeat_rock(w::Rarity::epic);
    require(winner.experience == 26 && guests.experience(identity) == 26,
            "Combat must publish cumulative catalog XP in the native profile");

    const auto uncredited = world.spawn_mob(w::Mob::rock,
        world.bodies().find(player)->position + core::Vec2{180, 0}, 30, 1);
    world.profile(uncredited)->health = 0;
    advance(world, winner);
    require(winner.experience == 26 && guests.experience(identity) == 26,
            "A defeat without a player contribution must not award experience");
    require(world.player_level(sole_player(world).account) == 2 &&
                world.profile(player)->max_health == w::level_base_stats(2).health &&
                world.profile(player)->damage == w::level_base_stats(2).body_damage,
            "Committed combat XP must update authoritative level health and body damage");
    require(winner.entities.at(winner.diagnostic().at("entityHandle").as_integer()).level == 2,
            "Combat level-up must update the native player component");
    require(winner.gallery.at(8) == 2,
            "Two real kills did not update the native Gallery slot");
    const auto fresh = guests.identify("").token;
    require(guests.mob_defeats(fresh).empty() && guests.experience(fresh) == 0,
            "Kill rewards must be credited to the winning account only");
  }
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(20), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client reconnect(sessions);
  reconnect.identify(identity);
  reconnect.receipt(reconnect.tick);
  reconnect.send(requests({{1, client_command::ready, {1}}}));
  advance(world, reconnect);
  require(reconnect.gallery.at(8) == 2,
          "Fresh account profile did not restore Gallery counts after host restart");
  require(reconnect.experience == 26,
          "Rejoining with the same account must restore native profile XP after host restart");
  require(reconnect.entities.at(reconnect.diagnostic().at("entityHandle").as_integer()).level == 2,
          "Rejoining must restore the native player component's saved level");
  const auto body = sole_player(world).body;
  require(world.player_level(sole_player(world).account) == 2 &&
              world.profile(body)->max_health == w::level_base_stats(2).health &&
              world.profile(body)->damage == w::level_base_stats(2).body_damage,
          "Host restart must derive authoritative base stats from persisted XP");
}

void pharaoh_gallery_and_progression(const std::filesystem::path& path) {
  std::string identity;
  std::uint64_t experience{};
  constexpr auto gallery_index = 78 * 8 + 7;
  {
    florr::store::Guests guests(path);
    w::WorldInstance world(core::WorldInstanceId(21), garden(), 37, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    sessions.configure_rewards(world);
    Client winner(sessions);
    winner.identify();
    winner.receipt(winner.tick);
    winner.send(requests({{1, client_command::ready, {1}}}));
    advance(world, winner);
    identity = winner.identity;
    const auto player = sole_player(world);
    world.profile(player.body)->status.invulnerable_until = 10000;
    const auto position = world.bodies().find(player.body)->position + core::Vec2{800, 0};
    const auto pharaoh = world.spawn_mob_from_catalog(w::Mob::beetle_pharaoh, w::Rarity::super,
                                                     position);
    auto* target = world.profile(pharaoh);
    target->status.slow_factor = 0;
    target->status.slow_until = 10000;
    const auto shot = world.spawn_entity(w::EntityKind::projectile, "Gallery test", position,
                                         1, 1, player.account, player.life);
    world.profile(shot)->damage = target->max_health * 2;
    world.profile(shot)->lifetime = world.elapsed() + 1;
    advance(world, winner);
    require(world.profile(pharaoh) && world.profile(pharaoh)->status.undead(world.elapsed()),
            "Pharaoh must enter its native Undead phase before reward settlement");
    require(!winner.gallery.contains(gallery_index), "An Undead Pharaoh is not defeated yet");
    for (unsigned tick = 0; tick < 180; ++tick) advance(world, winner);
    require(!world.profile(pharaoh) && winner.gallery.contains(gallery_index) &&
                winner.gallery.at(gallery_index) == 1,
            "Defeating Pharaoh must unlock its original Gallery entry");
    experience = guests.experience(identity);
    require(experience > 0 && winner.experience == experience,
            "A loot-qualified Pharaoh defeat also awards and publishes XP");
  }
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(22), garden(), 37, content_catalog());
  app::Sessions sessions(guests, &world);
  Client reconnect(sessions);
  reconnect.identify(identity);
  reconnect.receipt(reconnect.tick);
  reconnect.send(requests({{1, client_command::ready, {1}}}));
  advance(world, reconnect);
  require(reconnect.gallery.contains(gallery_index) && reconnect.gallery.at(gallery_index) == 1 &&
              reconnect.experience == experience,
          "Pharaoh Gallery credit and XP must survive a host restart");
}

void restart_profile(const std::filesystem::path& path, const std::string& identity) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(12), garden(), 37, content_catalog());
  world.set_drop_epoch("integration-second-boot");
  app::Sessions sessions(guests, &world);
  Client restored(sessions);
  restored.identify(identity);
  restored.receipt(restored.tick);
  require(restored.identity == identity && restored.inventory[11] == 1 &&
              restored.inventory[10] == 5 && restored.inventory[50] == 1 &&
              restored.inventory[51] == 1 && guests.profile_version(identity) == 3 &&
              guests.pickup_count() == 0 &&
              restored.pickup_notices.empty() &&
              guests.pending_pickups(identity).empty(),
          "Restart did not restore the committed inventory through the actual profile protocol");
}

std::string create_admin(florr::store::Guests& guests, const std::filesystem::path& path) {
  const auto admin = guests.identify("").token;
  sqlite3* fixture{};
  require(sqlite3_open(path.string().c_str(), &fixture) == SQLITE_OK,
          "Cannot open administrator fixture");
  const auto configured =
      sqlite3_exec(fixture, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
  sqlite3_close(fixture);
  require(configured == SQLITE_OK, "Cannot configure database administrator");
  return admin;
}

void high_level_progression(const std::filesystem::path& path) {
  florr::store::Guests guests(path, false, {.level_cap = 320});
  const auto admin = create_admin(guests, path);
  require(guests.admin_update_settings(admin, 0, true, 1, std::nullopt, std::nullopt, 200).committed,
          "Cannot start one XP short of level 201");
  w::WorldInstance world(core::WorldInstanceId(34), garden(), 37, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::WorldRouter router(world, content_catalog(), 1);
  app::Sessions sessions(guests, &world, {}, &router);
  sessions.configure_rewards(world);
  const auto join = [&](Client& client, std::string_view identity) {
    client.identify(identity);
    client.receipt(client.tick);
    client.send(requests({{1, client_command::ready, {1}}}));
    router.step(0.05);
    client.publish();
    return static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  };
  Client client(sessions);
  const auto handle = join(client, {});
  const auto player = sole_player(world);
  require(client.entities.at(handle).level == 200 &&
              client.experience + 1 == core::level_experience_thresholds[200],
          "Initial level must put the player at the old level boundary");

  const auto earn_one_xp = [&] {
    const auto position = world.bodies().find(player.body)->position;
    const auto rock = world.spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common,
                                                   position + core::Vec2{45, 0});
    world.profile(rock)->health = world.profile(rock)->max_health = 1;
    world.profile(rock)->damage = world.profile(rock)->armor = 0;
    router.step(0.05);  // Reward settlement queues the new level until the step finishes.
    router.step(0.05);
    client.publish();
  };
  earn_one_xp();
  require(world.player_level(player.account) == 201 && client.entities.at(handle).level == 201 &&
              client.experience == core::level_experience_thresholds[200],
          "Combat XP must carry the player past level 200 through the world router");

  constexpr auto max_level = core::level_experience_thresholds.size();
  require(guests.admin_merge_user(admin, client.identity, {}, max_level).committed,
          "Administrator could not set the maximum level");
  sessions.refresh_admin_profile(client.identity);
  router.step(0.05);
  client.publish();
  require(world.player_level(player.account) == max_level &&
              client.entities.at(handle).level == max_level,
          "An online profile change must reach the maximum level");
  earn_one_xp();
  require(world.player_level(player.account) == max_level &&
              client.experience == core::level_experience_thresholds.back() + 1,
          "Combat rewards must still settle at the maximum level");
  client.session.disconnect();
  router.step(0.05);
  Client reconnect(sessions);
  const auto restored = join(reconnect, client.identity);
  require(reconnect.experience == client.experience &&
              reconnect.entities.at(restored).level == max_level,
          "A new login must restore a maximum-level profile");
}

void admin_profile_refresh(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto admin = create_admin(guests, path);
  w::WorldInstance world(core::WorldInstanceId(33), garden(), 43, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  require(sessions.online_map(client.identity) == std::optional<std::string>{"garden"},
          "An identified client must appear online before Ready");
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto account = sole_player(world).account;
  const auto handle =
      static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
  require(guests
              .admin_update_user(admin, client.identity, guests.profile_version(client.identity),
                                 {{1, 0, 2}}, 20)
              .committed,
          "Administrator profile update failed");
  sessions.refresh_admin_profile(client.identity);
  advance(world, client);
  require(world.player_level(account) == 20 && client.entities.at(handle).level == 20 &&
              client.inventory[10] == 2 && client.entities.at(handle).equipment[1].type == 1 &&
              client.entities.at(handle).equipment[2].type == 0,
          "Admin changes must update world level, native profile and surplus equipment together");

  const auto connection_token = client.connection_token;
  client.session.disconnect();
  world.step(0.05);
  require(!sessions.online_map(client.identity), "A disconnected logical session must be offline");
  require(guests
              .admin_update_user(admin, client.identity, guests.profile_version(client.identity),
                                 {{1, 0, 0}}, 3)
              .committed,
          "Offline administrator profile update failed");
  sessions.refresh_admin_profile(client.identity);
  Client resumed(sessions);
  resumed.identity = client.identity;
  resumed.entities = client.entities;
  resumed.tick = client.tick;
  resumed.inventory = client.inventory;
  require(!resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(connection_token).bytes)
               .close,
          "Admin edit prevented physical session recovery");
  advance(world, resumed);
  require(world.player_level(account) == 3 &&
              world.loadout(account)->at(0).kind == w::Petal::none && resumed.inventory[10] == 0 &&
              resumed.entities.at(handle).equipment[0].type == 0 &&
              sessions.online_map(client.identity).has_value(),
          "A retained offline session must resume with the edited profile and loadout");
}
void hide_other_petals(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(25), garden(), 79, content_catalog());
  app::Sessions sessions(guests, &world);
  Client owner(sessions), viewer(sessions);
  owner.identify();
  viewer.identify();
  owner.send(requests({{1, client_command::ready, {1}}}));
  viewer.send(requests({{1, client_command::ready, {1}}}));
  for (unsigned tick = 0; tick < 60; ++tick) {
    advance(world, owner);
    viewer.publish();
  }
  const auto viewer_handle =
      static_cast<std::uint32_t>(viewer.diagnostic().at("entityHandle").as_integer());
  const auto petals = [&](const Client& client, bool own) {
    const auto handle =
        static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
    return std::ranges::count_if(client.entities, [&](const auto& entry) {
      return entry.second.petal && entry.second.petal_owner &&
             (entry.second.petal_owner == handle) == own;
    });
  };
  require(petals(viewer, true) == 5 && petals(viewer, false) == 5,
          "Nearby players must initially display both sets of petals");
  const auto send_setting = [&](Client& client, std::uint32_t sequence, bool enabled) {
    wire::PlayerSettings settings;
    settings.hide_other_petals = enabled;
    const auto command = wire::player_settings_command(settings);
    wire::Reader reader(command);
    require(reader.varuint() == server_command::settings, "Settings command changed");
    const auto payload = reader.take(reader.remaining());
    require(!client.send(requests({{sequence, client_command::settings,
                                   Bytes(payload.begin(), payload.end())}})).close,
            "Native petal visibility setting must be accepted");
  };
  send_setting(viewer, 2, true);
  advance(world, owner);
  viewer.publish();
  require(petals(viewer, true) == 5 && petals(viewer, false) == 0 &&
              viewer.entities.at(viewer_handle).player &&
              std::ranges::count_if(viewer.entities, [](const auto& entry) {
                return entry.second.player;
              }) == 2 &&
              petals(owner, false) == 5,
          "Hiding other petals must immediately retire only that viewer's other-player petals");
  require(viewer.settings.hide_other_petals == true &&
              guests.settings(viewer.identity).hide_other_petals,
          "Native petal visibility must round-trip through account settings");
  send_setting(viewer, 3, false);
  advance(world, owner);
  viewer.publish();
  require(petals(viewer, true) == 5 && petals(viewer, false) == 5,
          "Showing other petals must reinstall their native baselines and owner links");
  send_setting(viewer, 4, true);
  advance(world, owner);
  viewer.publish();
  const auto identity = viewer.identity;
  viewer.session.disconnect();
  world.step(.05);
  Client reloaded(sessions);
  reloaded.identify(identity);
  require(reloaded.settings.hide_other_petals == true,
          "A fresh document must restore the saved native visibility checkbox before Ready");
  reloaded.send(requests({{1, client_command::ready, {1}}}));
  advance(world, owner);
  reloaded.publish();
  require(petals(reloaded, false) == 0,
          "The initial world baseline must respect the restored petal visibility setting");
}

void hide_other_petals_exceptions(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  Client owner(sessions), viewer(sessions);
  owner.identify();
  viewer.identify();
  const auto equip = [&](std::string op_prefix, std::initializer_list<w::Petal> kinds) {
    std::vector<florr::store::EquipmentEntry> updates;
    std::uint32_t slot = 0;
    for (const auto kind : kinds) {
      const auto type = w::client_petal(kind);
      if (kind != w::Petal::basic) {
        require(guests.pickup(owner.identity, op_prefix + "-drop-" + std::to_string(slot),
                              type, 8).committed,
                "Hide-other-petals exception fixture must grant test petals");
      }
      updates.push_back({slot++, type, kind == w::Petal::basic ? 0 : 8});
    }
    while (slot < 5) updates.push_back({slot++, 0u, 0u});
    require(guests.change_equipment(owner.identity, op_prefix + "-equip",
                florr::store::equipment_operation::select_loadout, updates).committed,
            "Hide-other-petals exception fixture must equip test petals");
    sessions.refresh_admin_profile(owner.identity);
  };
  owner.send(requests({{1, client_command::ready, {1}}}));
  viewer.send(requests({{1, client_command::ready, {1}}}));
  world.step(.05);
  const auto* owner_record = world.players().find_account(owner.session.account());
  const auto* viewer_record = world.players().find_account(viewer.session.account());
  world.bodies().find(owner_record->body)->position = {4096, 4096};
  world.bodies().find(viewer_record->body)->position = {4240, 4096};
  {
    wire::PlayerSettings settings;
    settings.hide_other_petals = true;
    const auto command = wire::player_settings_command(settings);
    wire::Reader reader(command);
    (void)reader.varuint();
    const auto payload = reader.take(reader.remaining());
    require(!viewer.send(requests({{2, client_command::settings,
                                    Bytes(payload.begin(), payload.end())}})).close,
            "Viewer must accept Hide other petals");
  }
  const auto advance_both = [&](unsigned ticks, double dt = 0.05) {
    for (unsigned i = 0; i < ticks; ++i) {
      world.step(dt);
      owner.publish();
      viewer.publish();
    }
  };
  const auto viewer_sees_other_petal = [&](const Client& client, w::Petal kind) {
    const auto self_handle =
        static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
    const auto type = w::client_petal(kind);
    return std::ranges::any_of(client.entities, [&](const auto& entry) {
      return entry.second.petal && entry.second.petal_type == type &&
             entry.second.petal_owner && entry.second.petal_owner != self_handle;
    });
  };
  const auto viewer_sees_other_web = [&](const Client& client, std::uint8_t flags) {
    const auto self_handle =
        static_cast<std::uint32_t>(client.diagnostic().at("entityHandle").as_integer());
    return std::ranges::any_of(client.entities, [&](const auto& entry) {
      return entry.second.native_web && entry.second.native_web_flags == flags &&
             entry.second.projectile_source && entry.second.projectile_source != self_handle;
    });
  };

  // Batch 1: ordinary Basic must stay hidden while Bulb, Mark, Yggdrasil and Moon remain visible.
  equip("batch1", {w::Petal::basic, w::Petal::bulb, w::Petal::mark, w::Petal::yggdrasil, w::Petal::moon});
  advance_both(2100);
  require(!viewer_sees_other_petal(viewer, w::Petal::basic) &&
              viewer_sees_other_petal(viewer, w::Petal::bulb) &&
              viewer_sees_other_petal(viewer, w::Petal::mark) &&
              viewer_sees_other_petal(viewer, w::Petal::yggdrasil) &&
              viewer_sees_other_petal(viewer, w::Petal::moon),
          "Hide other petals must hide Basic while keeping Bulb, Mark, Yggdrasil and Moon visible");

  // Fresh reconnect baseline must preserve the same exception visibility.
  const auto viewer_id = viewer.identity;
  viewer.session.disconnect();
  world.step(.05);
  Client reloaded(sessions);
  reloaded.identify(viewer_id);
  reloaded.send(requests({{1, client_command::ready, {1}}}));
  world.step(.05);
  const auto* reloaded_record = world.players().find_account(reloaded.session.account());
  world.bodies().find(reloaded_record->body)->position = {4240, 4096};
  world.step(.05);
  owner.publish();
  reloaded.publish();
  require(!viewer_sees_other_petal(reloaded, w::Petal::basic) &&
              viewer_sees_other_petal(reloaded, w::Petal::bulb) &&
              viewer_sees_other_petal(reloaded, w::Petal::mark) &&
              viewer_sees_other_petal(reloaded, w::Petal::yggdrasil) &&
              viewer_sees_other_petal(reloaded, w::Petal::moon),
          "Initial world baseline must keep exception petals visible when Hide other petals is saved");

  // Batch 2: Wax plus ground-deployed Monstera, Honey and Ankh must remain visible while Basic stays hidden.
  equip("batch2", {w::Petal::basic, w::Petal::wax, w::Petal::monstera, w::Petal::honey, w::Petal::ankh});
  for (unsigned i = 0; i < 700; ++i) {
    world.step(0.05);
    owner.publish();
    reloaded.publish();
  }
  owner.send(requests({{2, client_command::input, input(0, 0, 5)}}));
  for (unsigned i = 0; i < 20; ++i) {
    world.step(0.05);
    owner.publish();
    reloaded.publish();
  }
  owner.send(requests({{3, client_command::input, input(0, 0, 4)}}));
  world.step(0.05);
  owner.publish();
  reloaded.publish();
  require(!viewer_sees_other_petal(reloaded, w::Petal::basic) &&
              viewer_sees_other_petal(reloaded, w::Petal::wax) &&
              viewer_sees_other_petal(reloaded, w::Petal::monstera) &&
              viewer_sees_other_petal(reloaded, w::Petal::honey) &&
              viewer_sees_other_petal(reloaded, w::Petal::ankh),
          "Hide other petals must keep Wax, Monstera, Honey and Ankh visible after ground deployment");

  // Batch 3: Web and Electric Web must remain visible both while orbiting and once deployed as ground webs.
  equip("batch3", {w::Petal::basic, w::Petal::web, w::Petal::electric_web});
  for (unsigned i = 0; i < 80; ++i) {
    world.step(0.05);
    owner.publish();
    reloaded.publish();
  }
  require(!viewer_sees_other_petal(reloaded, w::Petal::basic) &&
              viewer_sees_other_petal(reloaded, w::Petal::web) &&
              viewer_sees_other_petal(reloaded, w::Petal::electric_web),
          "Hide other petals must keep orbiting Web and Electric Web visible");
  owner.send(requests({{4, client_command::input, input(0, 0, 5)}}));
  for (unsigned i = 0; i < 25; ++i) {
    world.step(0.05);
    owner.publish();
    reloaded.publish();
  }
  require(!viewer_sees_other_petal(reloaded, w::Petal::basic) &&
              viewer_sees_other_web(reloaded, 1) &&
              viewer_sees_other_web(reloaded, 3),
          "Hide other petals must keep deployed Web and Electric Web ground nets visible");
}

void crown_virtual_petals(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  Client holder(sessions), recipient(sessions), observer(sessions);
  for (auto* client : {&holder, &recipient, &observer}) {
    client->identify();
    require(guests.change_equipment(client->identity, "empty",
                florr::store::equipment_operation::select_loadout, {{0, 0, 0}}).committed,
            "Crown fixture clears ordinary loadouts");
  }
  require(guests.pickup(holder.identity, "crown", 118, 9).committed &&
              guests.change_equipment(holder.identity, "equip-crown",
                  florr::store::equipment_operation::select_loadout, {{0, 118, 9}}).committed,
          "The persistent main-server Unique Crown must be equippable");
  for (auto* client : {&holder, &recipient, &observer}) {
    sessions.refresh_admin_profile(client->identity);
    client->send(requests({{1, client_command::ready, {1}}}));
  }
  world.step(.05);
  const auto* owner = world.players().find_account(holder.session.account());
  const auto* target = world.players().find_account(recipient.session.account());
  const auto* viewer = world.players().find_account(observer.session.account());
  world.bodies().find(owner->body)->position = {4096, 4096};
  world.bodies().find(target->body)->position = {4256, 4096};
  world.bodies().find(viewer->body)->position = {4096, 4256};
  for (unsigned i = 0; i < 60; ++i) {
    advance(world, holder);
    recipient.publish();
    observer.publish();
  }
  const auto virtual_petals = [&] {
    std::vector<w::PetalStateView> result;
    for (const auto& slot : world.petal_states())
      if (slot.kind == w::Petal::basic && slot.loadout_slot >= w::active_loadout_slots)
        result.push_back(slot);
    return result;
  };
  auto granted = virtual_petals();
  require(granted.size() == 2 && world.drops().empty(),
          "Crown gives surrounding flowers virtual petals, never inventory drops");
  for (const auto& slot : granted) {
    const auto* petal = world.profile(slot.entity);
    require(petal && petal->rarity == w::Rarity::super &&
                petal->owner == owner->account && petal->owner_life == owner->life,
            "Every virtual Super Basic belongs to the Crown holder");
  }
  const auto owner_handle =
      static_cast<std::uint32_t>(holder.diagnostic().at("entityHandle").as_integer());
  const auto basics = [](const Client& client) {
    return std::ranges::count_if(client.entities, [](const auto& entry) {
      return entry.second.petal && entry.second.petal_type == 1;
    });
  };
  require(basics(recipient) == 2 && std::ranges::all_of(recipient.entities, [&](const auto& entry) {
            return !entry.second.petal || entry.second.petal_type != 1 ||
                   (entry.second.petal_owner &&
                    recipient.entities.at(entry.second.petal_owner).player);
          }), "Virtual petals use original-client petal rendering and flower owner links");
  const auto hide = [&](Client& client) {
    wire::PlayerSettings settings;
    settings.hide_other_petals = true;
    const auto command = wire::player_settings_command(settings);
    wire::Reader reader(command);
    (void)reader.varuint();
    const auto payload = reader.take(reader.remaining());
    client.send(requests({{2, client_command::settings, Bytes(payload.begin(), payload.end())}}));
  };
  for (auto* client : {&holder, &recipient, &observer}) hide(*client);
  advance(world, holder); recipient.publish(); observer.publish();
  require(basics(holder) == 2 && basics(recipient) == 0 && basics(observer) == 0 &&
              std::ranges::all_of(holder.entities, [&](const auto& entry) {
                return !entry.second.petal || entry.second.petal_type != 1 ||
                       entry.second.petal_owner == owner_handle;
              }), "Hide other petals shows Crown Basics only to the Crown holder");
  const auto source = granted.front().entity;
  const auto mob = world.spawn_mob(w::Mob::rock, world.bodies().find(source)->position, 1, 1e9);
  world.profile(mob)->damage = world.profile(mob)->armor = 0;
  world.step(.000001);
  require(std::ranges::any_of(world.events(), [&](const auto& event) {
    const auto* hit = event.template get<w::event::HealthChange>();
    return event.entity == mob && hit && hit->delta < 0 && hit->hit.source.entity == source &&
           hit->hit.source.account == owner->account && hit->hit.source.life == owner->life;
  }), "Virtual petal damage credits the Crown holder, not its orbit recipient");
  world.erase_entity(mob);
  const auto retained = virtual_petals().front().entity;
  world.enqueue_loadout(target->account, {});
  world.step(.05);
  require(virtual_petals().size() == 2 && world.profile(retained) &&
              (*world.loadout(target->account))[0].kind == w::Petal::none &&
              !world.petal_slot_status(target->life)[0].petals[0].valid(),
          "Recipient loadout changes cannot remove virtual petals or expose a loadout widget");
  world.bodies().find(target->body)->position = {6000, 6000};
  world.step(.05);
  require(virtual_petals().size() == 1 && !world.profile(retained),
          "Leaving the Crown radius removes the recipient's virtual petal");
  for (unsigned i = 0; i < 28; ++i) {
    const core::AccountId account(1000 + i);
    world.enqueue_loadout(account, {});
    world.enqueue_join(account, core::ConnectionId(1000 + i));
  }
  world.step(.05);
  for (unsigned i = 0; i < 28; ++i) {
    const auto* player = world.players().find_account(core::AccountId(1000 + i));
    const double angle = 6.283185307179586 * i / 28;
    world.bodies().find(player->body)->position =
        core::Vec2{4096, 4096} + core::Vec2{std::cos(angle), std::sin(angle)} * 230;
  }
  world.step(.05);
  require(virtual_petals().size() == 25, "Crown grants to at most 25 surrounding flowers");
  world.enqueue_loadout(owner->account, {});
  world.step(.05);
  require(virtual_petals().empty(), "Unequipping Crown retires every virtual grant immediately");
}

void camera_axis_sparse_projection(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(41), garden(), 41, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  client.receipt(client.tick);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto& view = client.entities.at(32770);
  require(view.camera_x_updates > 0 && view.camera_y_updates > 0,
          "World baseline must initialize both camera axes");

  // Move diagonally (down-left, like holding A+S): both camera axes update.
  auto x_before = view.camera_x_updates;
  auto y_before = view.camera_y_updates;
  client.send(requests({{2, client_command::input, input(2.3561945f, 1000.f)}}));
  advance(world, client);
  require(view.camera_x_updates == x_before + 1 && view.camera_y_updates == y_before + 1,
          "Diagonal movement must update both camera axes");

  // Release S while holding A (pure left, angle = pi): only camera_x should update;
  // re-sending unchanged camera_y resets the original client's 120 ms camera lerp.
  const auto settled_y = view.camera_y;
  x_before = view.camera_x_updates;
  y_before = view.camera_y_updates;
  client.send(requests({{3, client_command::input, input(3.14159265f, 1000.f)}}));
  for (int i = 0; i < 4; ++i) {
    advance(world, client);
  }
  require(view.camera_x_updates == x_before + 4 && view.camera_y_updates == y_before &&
              view.camera_y == settled_y,
          "Pure horizontal movement must omit unchanged camera_y");

  // Move purely vertically (angle = pi/2): only camera_y should update.
  const auto settled_x = view.camera_x;
  x_before = view.camera_x_updates;
  y_before = view.camera_y_updates;
  client.send(requests({{4, client_command::input, input(1.57079633f, 1000.f)}}));
  for (int i = 0; i < 4; ++i) {
    advance(world, client);
  }
  require(view.camera_x_updates == x_before && view.camera_y_updates == y_before + 4 &&
              view.camera_x == settled_x,
          "Pure vertical movement must omit unchanged camera_x");

  // Stop completely: neither camera axis should update.
  x_before = view.camera_x_updates;
  y_before = view.camera_y_updates;
  client.send(requests({{5, client_command::input, input(0.f, 0.f)}}));
  advance(world, client);
  require(view.camera_x_updates == x_before && view.camera_y_updates == y_before,
          "Stationary flower must not emit camera updates");
}

void super_craft_chat_toggle(const std::filesystem::path& path) {
  std::string muted_id;
  {
    florr::store::Guests guests(path);
    w::WorldInstance world(core::WorldInstanceId(51), garden(), 79, content_catalog());
    world.enqueue_fixture("empty");
    world.step(.05);
    app::Sessions sessions(guests, &world);
    Client crafter(sessions), muted(sessions), viewer(sessions);
    const auto enter = [&](Client& client, const char* name) {
      const auto token = guests.identify("").token;
      require(guests.set_name(token, name).committed, "Cannot name Super Craft toggle player");
      client.identify(token);
      client.send(requests({{1, client_command::ready, {1}}}));
      world.enqueue_level(client.session.account(), 75);
    };
    enter(crafter, "Crafter");
    enter(muted, "Muted");
    enter(viewer, "Viewer");
    muted_id = muted.identity;
    world.step(.05);
    for (auto* client : {&crafter, &muted, &viewer}) client->publish();

    require(sessions.set_super_craft_chat(muted.identity, false) &&
                !guests.social_settings(muted.identity).super_craft_chat &&
                guests.social_settings(viewer.identity).super_craft_chat,
            "Disabling Super Craft chat must persist without affecting other accounts");

    // Seed enough Ultra Basic (type 1, rarity 6) to guarantee at least one Super (rarity 7),
    // plus Unusual Square (type 4, rarity 1) to craft Rare Square (rarity 2).
    require(guests.pickup(crafter.identity, "super-mats", 1, 6, 4000).committed &&
                guests.pickup(crafter.identity, "square-mats", 4, 1, 250).committed,
            "Cannot seed Super Craft toggle materials");
    const auto super_craft = wire::Writer{}.varuint(4000).varuint(4000).varuint(1).u8(6).bytes;
    crafter.send(requests({{2, client_command::craft, super_craft}}));
    const auto super_produced = crafter.craft_results.back()[3];
    require(super_produced > 0, "Expected at least one Super Basic crafted");
    const auto square_craft = wire::Writer{}.varuint(250).varuint(250).varuint(4).u8(1).bytes;
    crafter.send(requests({{3, client_command::craft, square_craft}}));
    const auto square_produced = crafter.craft_results.back()[3];
    require(square_produced > 0, "Expected at least one Rare Square crafted");

    // Spawn a Super mob to verify Super mob broadcasts remain unaffected.
    (void)world.spawn_mob_from_catalog(w::Mob::rock, w::Rarity::super, {6500, 6500});
    world.step(.05);
    for (int tick = 0; tick < 3; ++tick) {
      for (auto* client : {&crafter, &muted, &viewer}) client->publish();
    }
    const auto count_petal = [](const Client& client, std::string_view petal_arg) {
      return std::ranges::count_if(client.localized_notices, [&](const auto& notice) {
        return notice.first == wire::chat_key_id("Chat/PetalCraftedNamed") &&
               notice.second.size() == 2 && notice.second[0] == petal_arg &&
               notice.second[1] == "Crafter";
      });
    };
    const auto count_key = [](const Client& client, std::string_view key) {
      return std::ranges::count_if(client.localized_notices, [&](const auto& notice) {
        return notice.first == wire::chat_key_id(key);
      });
    };
    require(count_petal(viewer, "1/7") == super_produced &&
                count_petal(crafter, "1/7") == super_produced &&
                count_petal(muted, "1/7") == 0,
            "Disabling Super Craft chat must suppress Super craft notices only for that account");
    require(count_petal(viewer, "4/2") == square_produced &&
                count_petal(muted, "4/2") == square_produced &&
                count_key(muted, "Chat/MobSpawnedHere") == 1,
            "Disabling Super Craft chat must not suppress Rare Square crafts or Super mob spawns");

    // Re-enabling immediately restores Super craft notices for the same session.
    require(sessions.set_super_craft_chat(muted.identity, true) &&
                guests.social_settings(muted.identity).super_craft_chat,
            "Re-enabling Super Craft chat failed");
    require(guests.pickup(crafter.identity, "super-mats-2", 1, 6, 4000).committed,
            "Cannot seed second Super batch");
    crafter.send(requests({{4, client_command::craft, super_craft}}));
    const auto second_super = crafter.craft_results.back()[3];
    require(second_super > 0, "Expected second Super Basic crafted");
    for (int tick = 0; tick < 3; ++tick) {
      for (auto* client : {&crafter, &muted, &viewer}) client->publish();
    }
    require(count_petal(muted, "1/7") == second_super &&
                count_petal(viewer, "1/7") == super_produced + second_super,
            "Re-enabling Super Craft chat must restore Super craft notices immediately");
    require(sessions.set_super_craft_chat(muted.identity, false),
            "Persist final disabled preference for restart check");
  }
  florr::store::Guests reopened(path);
  require(!reopened.social_settings(muted_id).super_craft_chat,
          "Disabled Super Craft chat preference must survive host restart");
}

void ankh_teleport_camera_sync(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  w::WorldInstance world(core::WorldInstanceId(42), garden(), 42, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client mover(sessions);
  Client observer(sessions);
  mover.identify();
  observer.identify();
  mover.receipt(mover.tick);
  observer.receipt(observer.tick);
  const auto ankh_type = w::client_petal(w::Petal::ankh);
  require(guests.pickup(mover.identity, "ankh", ankh_type, 4).committed,
          "Grant Legendary Ankh to mover");
  mover.send(requests({{1, client_command::ready, {1}}}));
  observer.send(requests({{1, client_command::ready, {1}}}));
  const auto step_both = [&] {
    world.step(0.05);
    mover.publish();
    observer.publish();
  };
  step_both();

  const auto mover_account = mover.session.account();
  const auto* mover_record = world.players().find_account(mover_account);
  const auto* observer_record = world.players().find_account(observer.session.account());
  require(mover_record && observer_record, "Both players must join the world");
  const core::Vec2 ankh_spot = world.bodies().find(mover_record->body)->position;
  // Place observer nearby so mover stays in observer's interest before and after teleport.
  world.bodies().find(observer_record->body)->position = ankh_spot + core::Vec2{150, 0};

  // Equip Ankh in slot 0 and wait for reload + activation to place it on the ground.
  mover.send(requests({{2, client_command::equip_from_inventory,
                        wire::Writer{}.u8(0).varuint(ankh_type).u8(4).bytes},
                       {3, client_command::input, input(0, 0, 5)}}));
  for (int i = 0; i < 360; ++i) {
    step_both();
  }
  core::EntityId placed_ankh;
  for (const auto& entity : world.visible_entities()) {
    const auto* profile = world.profile(entity.id);
    if (profile && profile->owner_life == mover_record->life &&
        profile->petal == w::Petal::ankh && !profile->orbit) {
      placed_ankh = entity.id;
      break;
    }
  }
  require(placed_ankh.valid(), "Ankh must place itself on the ground after activation");
  const auto placed_pos = world.bodies().find(placed_ankh)->position;

  // Move mover to the right of Ankh, then unequip Ankh to trigger teleport back left.
  world.bodies().find(mover_record->body)->position = placed_pos + core::Vec2{300, 0};
  step_both();
  mover.snapped_transforms.clear();
  observer.snapped_transforms.clear();

  mover.send(requests({{4, client_command::unequip_to_inventory,
                        wire::Writer{}.u8(0).varuint(ankh_type).u8(4).bytes}}));
  step_both();

  const auto& mover_view = mover.entities.at(32770);
  const auto mover_self_handle = mover_view.follow;
  require(mover_self_handle != 0, "Mover view must follow mover flower");
  const auto& mover_flower = mover.entities.at(mover_self_handle);
  require(std::abs(mover_flower.x - static_cast<float>(placed_pos.x)) < 1.f &&
              std::abs(mover_flower.y - static_cast<float>(placed_pos.y)) < 1.f &&
              std::abs(mover_view.camera_x - mover_flower.x) < 1e-3f &&
              std::abs(mover_view.camera_y - mover_flower.y) < 1e-3f,
          "Ankh teleport must update own flower position and camera together to the Ankh");
  require(std::ranges::find(mover.snapped_transforms, mover_self_handle) ==
              mover.snapped_transforms.end(),
          "Own flower must not receive snap_transform so it stays in phase with the 120 ms camera lerp");

  std::uint32_t mover_in_observer{};
  for (const auto& [handle, record] : observer.entities) {
    if (record.player && handle != observer.entities.at(32770).follow) {
      mover_in_observer = handle;
      break;
    }
  }
  require(mover_in_observer != 0 &&
              std::ranges::find(observer.snapped_transforms, mover_in_observer) !=
                  observer.snapped_transforms.end(),
          "Other observers must still receive snap_transform for the teleported flower");
}

void auto_switch_talents_and_hide_low_rarity_drops(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  const auto identity = guests.identify("").token;
  guests.record_mob_defeat(identity, "seed-xp", 1, 0, 50000000);
  require(guests.pickup(identity, "seed-rose", 5, 0, 6).committed, "Seed roses");
  client.identify(identity);
  client.send(requests({{1, client_command::ready, {1}}}));
  advance(world, client);
  const auto body = world.players().find_account(client.session.account())->body;
  const auto origin = world.bodies().find(body)->position;

  // Spawn Epic (below Legendary), Legendary, and Mythic drops nearby.
  world.spawn_drop(w::Petal::basic, w::Rarity::epic, origin + core::Vec2{220, 0},
                   client.session.account(), 11);
  world.spawn_drop(w::Petal::basic, w::Rarity::legendary, origin + core::Vec2{240, 0},
                   client.session.account(), 12);
  world.spawn_drop(w::Petal::basic, w::Rarity::mythic, origin + core::Vec2{260, 0},
                   client.session.account(), 13);
  advance(world, client);
  const auto has_drop = [&](std::uint32_t count) {
    return std::ranges::any_of(client.entities, [&](const auto& entry) {
      return entry.second.drop && entry.second.drop_count == count;
    });
  };
  require(has_drop(11) && has_drop(12) && has_drop(13),
          "All drop rarities must be visible before hiding drops below Legendary");

  require(sessions.set_ui_preferences(identity, std::nullopt, true),
          "Enable hide_low_rarity_drops");
  advance(world, client);
  require(!has_drop(11) && has_drop(12) && has_drop(13),
          "Hiding drops below Legendary must hide Epic while keeping Legendary and Mythic visible");

  require(sessions.set_ui_preferences(identity, std::nullopt, false),
          "Disable hide_low_rarity_drops");
  advance(world, client);
  require(has_drop(11) && has_drop(12) && has_drop(13),
          "Disabling hide_low_rarity_drops must immediately restore Epic drops");

  // Save Talent Preset 0 = 6 slots + Health 1/2 ({7, 12, 13}) and Preset 1 = Reload 1/2 ({32, 33}).
  require(guests.save_talent_preset(identity, 0, florr::core::TalentSet{7, 12, 13}, false) &&
              guests.save_talent_preset(identity, 1, florr::core::TalentSet{32, 33}, false),
          "Seed two talent presets");
  const auto applied = sessions.mutate_talent_preset(identity, "load", 0);
  require(applied.ok && applied.active_slot == 0 &&
              guests.talents(identity) == florr::core::TalentSet{7, 12, 13},
          "Loading talent preset 0 via session API must apply immediately");
  advance(world, client);
  require(guests.equipment_slots(identity) == 6, "Preset 0 must unlock 6 equipment slots");

  // Enable auto_switch_talents and switch loadouts via native select_loadout.
  require(sessions.set_ui_preferences(identity, true, std::nullopt),
          "Enable auto_switch_talents");
  auto selection = [](std::uint8_t index, const wire::Equipment& equipment) {
    wire::Writer fields;
    fields.u8(index);
    for (const auto& item : equipment) {
      fields.varuint(item.type);
      if (item.type) fields.u8(item.rarity);
    }
    return fields.bytes;
  };
  wire::Equipment eq1{};
  eq1[0] = {5, 0};
  client.send(requests({{2, client_command::select_loadout, selection(1, eq1)}}));
  advance(world, client);
  require(guests.talents(identity) == florr::core::TalentSet{32, 33} &&
              guests.ui_preferences(identity).active_talent_preset == 1 &&
              guests.equipment_slots(identity) == 5,
          "Switching to Loadout 1 must auto-switch to Talent Preset 1");

  // Switching back to Loadout 0 with a 6th petal in slot 5 must unlock slot 5 via Preset 0 FIRST.
  wire::Equipment eq0{};
  for (std::size_t i = 0; i < 6; ++i) eq0[i] = {5, 0};
  client.send(requests({{3, client_command::select_loadout, selection(0, eq0)}}));
  advance(world, client);
  require(guests.talents(identity) == florr::core::TalentSet{7, 12, 13} &&
              guests.ui_preferences(identity).active_talent_preset == 0 &&
              guests.equipment_slots(identity) == 6 &&
              guests.equipment(identity).size() == 6,
          "Switching to Loadout 0 must restore 6-slot Talent Preset 0 before equipping all 6 petals");

  // Second-bank loadouts (K+5 = slot 14, K+0 = slot 19), auto-save on switch, trailing
  // SaveSettings race protection, unrelated Settings toggles, and O (save-current).
  require(guests.save_talent_preset(identity, 14, florr::core::TalentSet{32, 33}, false) &&
              guests.save_talent_preset(identity, 19, florr::core::TalentSet{7, 12}, false),
          "Seed K-bank talent presets (slots 14 and 19)");
  // Switch to K+5 (slot 14) with auto_save enabled: must auto-save outgoing slot 0, then load 14.
  client.send(requests({{4, client_command::select_loadout, selection(14, eq1)}}));
  advance(world, client);
  require(guests.talents(identity) == florr::core::TalentSet{32, 33} &&
              guests.ui_preferences(identity).active_talent_preset == 14,
          "Switching to K-bank Loadout 14 must auto-switch to Talent Preset 14");

  // Simulate trailing Order-2 auto-save SaveSettings for outgoing slot 0 right after select_loadout(14):
  // must NOT overwrite slot 0's saved talents ({7, 12, 13}) with slot 14's newly loaded talents ({32, 33})!
  {
    wire::SavedLoadout trailing0{0};
    trailing0.equipment = eq0;
    wire::PlayerSettings trailing{{trailing0}};
    const auto cmd = wire::player_settings_command(trailing);
    const Bytes payload(cmd.begin() + 1, cmd.end());
    client.send(requests({{5, client_command::settings, payload}}));
    advance(world, client);
    const auto presets_after = guests.talent_presets(identity);
    const auto p0 = std::ranges::find_if(presets_after, [](const auto& p) { return p.slot == 0; });
    require(p0 != presets_after.end() && p0->talents == florr::core::TalentSet{7, 12, 13} &&
                guests.ui_preferences(identity).active_talent_preset == 14,
            "Trailing SaveSettings for outgoing loadout after select_loadout must not clobber old preset");
  }

  // Editing talents (buy / refund) while on an active preset slot immediately auto-saves into
  // that active preset slot, and toggling an unrelated setting (hide_other_petals) keeps it intact.
  {
    florr::store::SavedLoadout seed14;
    seed14.index = 14;
    seed14.equipment = {{0, 5, 0}};
    require(guests.save_settings(identity, "seed-loadout-14", {seed14},
                                 std::nullopt, std::nullopt, {})
                .committed,
            "Persist loadout 14 before testing auto-save and unrelated Settings toggle");
    wire::SavedLoadout unchanged14{14};
    unchanged14.equipment = eq1;
    wire::PlayerSettings toggle{{unchanged14}};
    toggle.hide_other_petals = true;
    const auto cmd = wire::player_settings_command(toggle);
    const Bytes payload(cmd.begin() + 1, cmd.end());
    // Buy one extra talent while active_talent_preset == 14: must immediately auto-save into slot 14.
    client.send(requests({{6, client_command::buy_talent, wire::Writer{}.varuint(7).bytes}}));
    advance(world, client);
    {
      const auto presets_after_buy = guests.talent_presets(identity);
      const auto p14 =
          std::ranges::find_if(presets_after_buy, [](const auto& p) { return p.slot == 14; });
      require(p14 != presets_after_buy.end() && p14->talents == florr::core::TalentSet{7, 32, 33},
              "Buying a talent while active_talent_preset=14 must auto-save directly into slot 14");
    }
    client.send(requests({{7, client_command::settings, payload}}));
    advance(world, client);
    const auto presets_after = guests.talent_presets(identity);
    const auto p14 = std::ranges::find_if(presets_after, [](const auto& p) { return p.slot == 14; });
    require(p14 != presets_after.end() && p14->talents == florr::core::TalentSet{7, 32, 33} &&
                guests.ui_preferences(identity).active_talent_preset == 14,
            "Unrelated Settings toggle must preserve the active loadout talent preset");
  }

  // Pressing O (save-current) while on K-bank slot 14 remains consistent with slot 14.
  {
    const auto saved = sessions.mutate_talent_preset(identity, "save-current", 0);
    require(saved.ok && saved.active_slot == 14, "save-current must target K-bank loadout 14");
    const auto p14 = std::ranges::find_if(saved.presets, [](const auto& p) { return p.slot == 14; });
    require(p14 != saved.presets.end() && p14->talents == florr::core::TalentSet{7, 32, 33},
            "save-current must store current talents under active K-bank loadout 14");
  }

  // Switching to an unsaved loadout (slot 15) must clear active_talent_preset to -1 instead of
  // leaving slot 14 active, and switching to slot 19 must apply slot 19's preset.
  client.send(requests({{8, client_command::select_loadout, selection(15, eq1)}}));
  advance(world, client);
  require(guests.ui_preferences(identity).active_talent_preset == -1,
          "Switching to an unsaved loadout must clear active_talent_preset");
  client.send(requests({{9, client_command::select_loadout, selection(19, eq0)}}));
  advance(world, client);
  require(guests.talents(identity) == florr::core::TalentSet{7, 12} &&
              guests.ui_preferences(identity).active_talent_preset == 19,
          "Switching to K+0 (slot 19) must auto-switch to Talent Preset 19");
}

// Soul Splitter clones must inherit the owner's talents (and therefore slot count)
// when they spawn, when a rarity upgrade adds a third flower, and after the clone
// has died and is re-materialised by a later sync.
void soul_splitter_clone_inherits_talents(const std::filesystem::path& database) {
  florr::store::Guests guests(database);
  w::WorldInstance world(core::WorldInstanceId(710), garden(), 710, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto splitter_type = w::client_petal(w::Petal::splitter);
  const auto rose_type = w::client_petal(w::Petal::rose);
  guests.record_mob_defeat(client.identity, "split-inherit-xp", 1, 0, 500000);
  require(guests.change_talents(client.identity, "split-inherit-talent", 7).committed,
          "Unlock the sixth talent slot before splitting");
  require(guests.pickup(client.identity, "split-inherit-super", splitter_type, 7, 1).committed &&
              guests.pickup(client.identity, "split-inherit-eternal", splitter_type, 8, 1).committed &&
              guests.pickup(client.identity, "split-inherit-rose", rose_type, 7, 6).committed,
          "Grant two Soul Splitters and six Roses");
  sessions.refresh_admin_profile(client.identity);
  std::uint32_t sequence = 1;
  client.send(requests({
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(1).varuint(rose_type).u8(7).bytes},
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(2).varuint(rose_type).u8(7).bytes},
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(3).varuint(rose_type).u8(7).bytes},
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(4).varuint(rose_type).u8(7).bytes},
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(5).varuint(rose_type).u8(7).bytes},
      {sequence++, client_command::ready, {1}},
  }));
  advance(world, client);
  advance(world, client);
  const auto account = client.session.account();
  const auto check = [&](std::size_t count, const char* message) {
    const auto parts = world.split_parts(account);
    require(parts.size() == count, message);
    for (const auto part : parts) {
      const auto talents = world.player_talents(part);
      const auto* loadout = world.loadout(part);
      const auto filled = loadout ? static_cast<std::size_t>(std::ranges::count_if(
                             *loadout, [](const auto& slot) { return slot.kind != w::Petal::none; }))
                                  : 0;
      std::string detail = " [talents=";
      for (const auto id : talents) detail += std::to_string(id) + ",";
      detail += " slots=" + std::to_string(world.talent_stats(part).slots) +
                " filled=" + std::to_string(filled) + "]";
      // Part 0 keeps the full six-petal loadout; a clone only projects its splitter copy.
      if (!(talents == core::TalentSet{7} && world.talent_stats(part).slots == 6 &&
            filled == (part == parts[0] ? 6u : 1u))) {
        throw std::runtime_error(std::string(message) + detail);
      }
    }
  };
  check(2, "A fresh Soul Splitter clone must inherit the owner's talents and six slots");

  // Switching control must project the clone's talents to the client.
  client.send(requests({{sequence++, client_command::assign_secondary,
                        wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  advance(world, client);
  require(client.profile_talents[0] == 0x80,
          "The controlled clone must project the inherited Slots talent to the client");

  // Upgrading the splitter to Eternal adds a third flower; it must inherit too.
  client.send(requests({{sequence++, client_command::equip_from_inventory,
                        wire::Writer{}.u8(0).varuint(splitter_type).u8(8).bytes}}));
  advance(world, client);
  advance(world, client);
  check(3, "The Eternal Soul Splitter's third flower must inherit talents and six slots");

  // A clone that dies is re-materialised by the next split sync with the same talents.
  const auto parts = world.split_parts(account);
  const auto* victim = world.players().find_account(parts[2]);
  require(victim && victim->body.valid(), "The third flower must exist before it dies");
  if (auto* victim_profile = world.profile(victim->body)) {
    victim_profile->health = 0;
    victim_profile->status.invulnerable_until = 0;
  }
  for (int step = 0; step < 400; ++step) {
    advance(world, client);
    if (world.split_parts(account).size() == 3) {
      if (const auto* reborn = world.players().find_account(parts[2]);
          reborn && reborn->phase != sim::PlayerPhase::dead && reborn->body.valid() &&
          reborn->life != victim->life) {
        break;
      }
    }
  }
  check(3, "A re-materialised clone must keep the inherited talents and six slots");
}

// Talents bought for a clone are stored with the account: after the whole split group dies
// and the player re-enters from Ready, the clone is re-created with those talents (and the
// slot count they grant) instead of falling back to the primary flower's talents. A clone
// whose player deliberately clears its talents must stay empty across the same cycle.
void soul_splitter_clone_talents_persist_across_death(const std::filesystem::path& database) {
  florr::store::Guests guests(database);
  w::WorldInstance world(core::WorldInstanceId(711), garden(), 711, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto splitter_type = w::client_petal(w::Petal::splitter);
  guests.record_mob_defeat(client.identity, "split-persist-xp", 1, 0, 500000);
  require(guests.change_talents(client.identity, "split-persist-primary", 7).committed,
          "Give the primary flower a talent the clone must not inherit after clearing");
  require(guests.pickup(client.identity, "split-persist-splitter", splitter_type, 7, 1).committed,
          "Grant a Super Soul Splitter");
  sessions.refresh_admin_profile(client.identity);
  std::uint32_t sequence = 1;
  client.send(requests({
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
      {sequence++, client_command::ready, {1}},
  }));
  advance(world, client);
  advance(world, client);
  const auto account = client.session.account();
  require(world.split_parts(account).size() == 2, "Super Soul Splitter must spawn two flowers");
  require(guests.split_talents(client.identity).empty(),
          "A fresh account stores no clone talents");

  // Switch control to the clone and buy it a cheap talent; it already inherited Slots.
  client.send(requests({{sequence++, client_command::assign_secondary,
                        wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  advance(world, client);
  const auto parts = world.split_parts(account);
  client.send(requests({{sequence++, client_command::buy_talent,
                        wire::Writer{}.varuint(52).bytes}}));
  advance(world, client);
  require(world.player_talents(parts[1]) == core::TalentSet{7, 52} &&
              world.talent_stats(parts[1]).slots == 6,
          "The clone must own the talents bought for it");
  const auto stored = guests.split_talents(client.identity);
  require(stored.size() > 1 && stored[1] && *stored[1] == core::TalentSet{7, 52},
          "Clone talents must be persisted for split part 1");
  require(world.player_talents(parts[0]) == core::TalentSet{7},
          "Buying clone talents must not change the primary flower's talents");

  // Kill the whole group; Continue returns the player to Ready and re-entering splits again.
  const auto kill_group = [&] {
    for (const auto& part : world.split_parts(account)) {
      if (const auto* rec = world.players().find_account(part)) world.enqueue_kill(rec->life);
    }
    advance(world, client);
    client.send(requests({{sequence++, client_command::continue_after_death, {}}}));
    advance(world, client);
    require(!client.diagnostic().at("playing").as_bool(),
            "Continue must return the dead split group to Ready");
    client.send(requests({{sequence++, client_command::ready, {1}}}));
    advance(world, client);
    advance(world, client);
  };
  kill_group();
  const auto reborn = world.split_parts(account);
  require(reborn.size() == 2, "Re-entering must split the flower again");
  require(world.player_talents(reborn[0]) == core::TalentSet{7},
          "The re-entered primary flower must keep its own talents");
  require(world.player_talents(reborn[1]) == core::TalentSet{7, 52} &&
              world.talent_stats(reborn[1]).slots == 6,
          "The re-created clone must keep its persisted talents and six slots");

  // Deliberately clear the clone's talents, then die and re-enter: the saved empty set must
  // be preserved instead of falling back to the primary flower's Slots talent.
  client.send(requests({{sequence++, client_command::assign_secondary,
                        wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  advance(world, client);
  client.send(requests({{sequence++, client_command::reset_talents, {}}}));
  advance(world, client);
  require(world.player_talents(reborn[1]).empty() &&
              world.player_talents(reborn[0]) == core::TalentSet{7},
          "Resetting the clone's talents must only clear the clone");
  const auto cleared = guests.split_talents(client.identity);
  require(cleared.size() > 1 && cleared[1] && cleared[1]->empty(),
          "A deliberately cleared clone must persist an empty talent set");
  kill_group();
  const auto after_clear = world.split_parts(account);
  require(after_clear.size() == 2, "Re-entering after clearing clone talents must split again");
  require(world.player_talents(after_clear[0]) == core::TalentSet{7},
          "The primary flower keeps its talents after the clone was cleared");
  require(world.player_talents(after_clear[1]).empty(),
          "A cleared clone must stay empty after death instead of inheriting primary talents");
}

void soul_splitter_progression_budget(const std::filesystem::path& database) {
  const auto run_case = [&](const std::filesystem::path& db_path, std::uint32_t level_cap,
                            std::uint32_t tp_multiplier, bool expect_cost2_allowed) {
    florr::store::Guests guests(db_path, false, florr::core::Progression{level_cap, tp_multiplier});
    w::WorldInstance world(core::WorldInstanceId(709), garden(), 709, content_catalog());
    world.enqueue_fixture("empty");
    world.step(0.05);
    app::Sessions sessions(guests, &world);
    Client client(sessions);
    client.identify();
    const auto splitter_type = w::client_petal(w::Petal::splitter);
    // Grant raw XP well beyond level 2 (~Lv 34 uncapped) to ensure level_cap is enforced.
    guests.record_mob_defeat(client.identity, "split-cap-xp", 1, 0, 500000);
    require(guests.pickup(client.identity, "split-cap-petal", splitter_type, 7, 1).committed,
            "Grant Super Soul Splitter");
    sessions.refresh_admin_profile(client.identity);
    std::uint32_t sequence = 1;
    client.send(requests({
        {sequence++, client_command::equip_from_inventory,
         wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
        {sequence++, client_command::ready, {1}},
    }));
    advance(world, client);
    advance(world, client);
    const auto parts = world.split_parts(client.session.account());
    require(parts.size() == 2, "Super Soul Splitter must spawn two flowers");
    // Switch control to sibling part 1.
    client.send(requests({{sequence++, client_command::assign_secondary,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
    advance(world, client);
    // Talent 12 (health1) costs 2 TP; base_talent_points(2) == 1.
    client.send(requests({{sequence++, client_command::buy_talent,
                           wire::Writer{}.varuint(12).bytes}}));
    advance(world, client);
    if (expect_cost2_allowed) {
      require(world.player_talents(parts[1]) == core::TalentSet{12},
              "Soul Splitter sibling must respect multiplied talent points (tp_multiplier=2)");
    } else {
      require(world.player_talents(parts[1]).empty(),
              "Soul Splitter sibling must not exceed capped level talent budget despite higher raw XP");
      // Talent 52 (petal_rotation1) costs 1 TP and must still be allowed at level_cap=2.
      client.send(requests({{sequence++, client_command::buy_talent,
                             wire::Writer{}.varuint(52).bytes}}));
      advance(world, client);
      require(world.player_talents(parts[1]) == core::TalentSet{52},
              "Soul Splitter sibling must allow talents within capped level budget");
    }
  };
  run_case(database.string() + ".capped", 2, 1, false);
  run_case(database.string() + ".multiplied", 2, 2, true);
}

void soul_splitter_talent_preset(const std::filesystem::path& database) {
  florr::store::Guests guests(database);
  w::WorldInstance world(core::WorldInstanceId(702), garden(), 702, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  Client client(sessions);
  client.identify();
  const auto splitter_type = w::client_petal(w::Petal::splitter);
  const auto rose_type = w::client_petal(w::Petal::rose);
  guests.record_mob_defeat(client.identity, "splitter-preset-xp", 1, 0, 500000);
  require(guests.pickup(client.identity, "splitter-preset", splitter_type, 7, 1).committed &&
              guests.pickup(client.identity, "splitter-preset-rose", rose_type, 7, 1).committed &&
              guests.save_talent_preset(client.identity, 0, core::TalentSet{7}, false),
          "Prepare Soul Splitter and a six-slot talent preset");
  sessions.refresh_admin_profile(client.identity);
  std::uint32_t sequence = 1;
  client.send(requests({
      {sequence++, client_command::equip_from_inventory,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
      {sequence++, client_command::ready, {1}},
  }));
  advance(world, client);
  advance(world, client);
  const auto account = client.session.account();
  const auto parts = world.split_parts(account);
  require(parts.size() == 2 && world.talent_stats(parts[0]).slots == 5 &&
              world.talent_stats(parts[1]).slots == 5,
          "Soul Splitter preset test must begin with two five-slot flowers");
  const auto cycle = [&] {
    client.send(requests({{sequence++, client_command::assign_secondary,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
    advance(world, client);
  };
  cycle();
  client.send(requests({{sequence++, client_command::buy_talent,
                         wire::Writer{}.varuint(12).bytes}}));
  advance(world, client);
  require(world.player_talents(parts[0]).empty() &&
              world.player_talents(parts[1]) == core::TalentSet{12},
          "Only the controlled sibling must gain Health 1");

  const auto loaded = sessions.mutate_talent_preset(client.identity, "load", 0);
  require(loaded.ok && loaded.active_slot == 0, "Load primary flower talent preset");
  advance(world, client);
  require(world.player_talents(parts[0]) == core::TalentSet{7} &&
              world.talent_stats(parts[0]).slots == 6 &&
              world.player_talents(parts[1]) == core::TalentSet{12} &&
              world.talent_stats(parts[1]).slots == 5,
          "Loading a preset while controlling a sibling must update only the primary flower");
  cycle();
  client.send(requests({{sequence++, client_command::equip_from_inventory,
                         wire::Writer{}.u8(5).varuint(rose_type).u8(7).bytes}}));
  advance(world, client);
  const auto primary_handle = client.entities.at(32770).follow;
  require(world.player_talents(parts[0]) == core::TalentSet{7} &&
              world.talent_stats(parts[0]).slots == 6 &&
              world.loadout(parts[0])->at(5).kind == w::Petal::rose &&
              client.entities.at(primary_handle).equipment[5] == wire::EquippedPetal{rose_type, 7},
          "Switching to the primary flower must retain the loaded preset and allow its sixth petal");
  cycle();
  require(world.player_talents(parts[0]) == core::TalentSet{7} &&
              world.player_talents(parts[1]) == core::TalentSet{12} &&
              world.talent_stats(parts[1]).slots == 5 &&
              world.loadout(parts[0])->at(5).kind == w::Petal::rose &&
              world.loadout(parts[1])->at(5).kind == w::Petal::none,
          "Switching back must preserve the primary preset and the sibling's independent five-slot build");

  require(guests.save_talent_preset(client.identity, 1, core::TalentSet{}, false) &&
              sessions.set_ui_preferences(client.identity, true, std::nullopt),
          "Prepare a five-slot preset and enable loadout talent auto-switching");
  const auto select_loadout = [&](std::uint8_t index, bool six_slots) {
    wire::Equipment equipment{};
    equipment[0] = {splitter_type, 7};
    if (six_slots) equipment[5] = {rose_type, 7};
    wire::Writer selection;
    selection.u8(index);
    for (const auto& item : equipment) {
      selection.varuint(item.type);
      if (item.type) selection.u8(item.rarity);
    }
    client.send(requests({{sequence++, client_command::select_loadout, selection.bytes}}));
    advance(world, client);
  };
  const auto primary_has_preset = [&](const core::TalentSet& talents, std::size_t slots,
                                      int preset) {
    return world.split_parts(account).size() == 2 &&
           guests.ui_preferences(client.identity).active_talent_preset == preset &&
           world.player_talents(parts[0]) == talents &&
           world.talent_stats(parts[0]).slots == slots &&
           world.player_talents(parts[1]) == core::TalentSet{12} &&
           world.talent_stats(parts[1]).slots == 5 &&
           world.loadout(parts[0])->at(0).kind == w::Petal::splitter;
  };
  cycle();
  select_loadout(1, false);
  require(primary_has_preset({}, 5, 1),
          "The split primary must auto-switch to its five-slot loadout preset");
  select_loadout(0, true);
  require(primary_has_preset(core::TalentSet{7}, 6, 0) &&
              world.loadout(parts[0])->at(5).kind == w::Petal::rose,
          "The split primary must unlock its sixth slot before applying a six-slot loadout");
  select_loadout(1, false);
  require(primary_has_preset({}, 5, 1) &&
              world.loadout(parts[0])->at(5).kind == w::Petal::none,
          "Returning to a five-slot loadout must preserve the sibling's independent talents");

  select_loadout(0, true);
  // Switching a sibling's loadout must not switch or overwrite its saved talent build,
  // the primary flower's build, or the primary's talent presets.
  cycle();
  select_loadout(1, false);
  require(world.player_talents(parts[0]) == core::TalentSet{7} &&
              world.player_talents(parts[1]) == core::TalentSet{12} &&
              guests.ui_preferences(client.identity).active_talent_preset == 0 &&
              guests.talent_presets(client.identity).size() == 2,
          "A sibling loadout switch must leave both flowers' talents untouched");
  require(guests.split_talents(client.identity).size() > 1 &&
              guests.split_talents(client.identity)[1] == std::optional<core::TalentSet>{core::TalentSet{12}},
          "A sibling loadout switch must preserve its persisted talent build");
  const auto saved_presets = guests.talent_presets(client.identity);
  const auto saved_preset = [&](std::uint32_t slot) -> std::optional<core::TalentSet> {
    const auto found = std::ranges::find_if(
        saved_presets, [&](const auto& preset) { return preset.slot == slot; });
    return found == saved_presets.end() ? std::nullopt : std::optional<core::TalentSet>{found->talents};
  };
  require(saved_preset(0) == std::optional<core::TalentSet>{core::TalentSet{7}} &&
              saved_preset(1) == std::optional<core::TalentSet>{core::TalentSet{}},
          "A sibling loadout switch must not overwrite the primary's saved talent presets");
  cycle();
  select_loadout(0, true);
  client.send(requests({{sequence++, client_command::swap_equipment,
                         wire::Writer{}.u8(0).varuint(splitter_type).u8(7)
                             .u8(5).varuint(rose_type).u8(7).bytes}}));
  advance(world, client);
  require(world.split_parts(account).size() == 2 &&
              world.loadout(parts[0])->at(5).kind == w::Petal::splitter,
          "Moving Soul Splitter to the unlocked sixth primary slot must preserve the split");
  const auto pickup_notices = client.pickup_notices.size();
  require(guests.pickup(client.identity, "splitter-unacked-notice", 1, 0, 1).committed,
          "Prepare an unacknowledged pickup notice before merging split flowers");
  client.publish(false);
  require(client.pickup_notices.size() == pickup_notices + 1 &&
              !guests.pending_pickups(client.identity).empty(),
          "The pickup notice must be sent without acknowledging its durable delivery");
  require(sessions.mutate_talent_preset(client.identity, "load", 1).ok,
          "Load a five-slot preset while Soul Splitter occupies the sixth slot");
  world.step(0.05);
  client.publish(false);
  const auto profiles_after_unsplit = client.profiles;
  world.step(0.05);
  client.publish(false);
  require(world.split_parts(account).empty() &&
              client.entities.at(32770).split_entities.empty() &&
              world.talent_stats(account).slots == 5 &&
              std::ranges::none_of(*world.loadout(account), [](const auto& petal) {
                return petal.kind == w::Petal::splitter;
              }),
          "Shrinking away the primary Soul Splitter slot must merge all sibling flowers");
  require(client.profiles > profiles_after_unsplit &&
              std::ranges::all_of(client.profile_talents, [](auto bits) { return bits == 0; }) &&
              client.pickup_notices.size() == pickup_notices + 1,
          "The post-merge primary profile must refresh without duplicating an unacknowledged pickup notice");
  client.receipt(client.tick);
  require(guests.pending_pickups(client.identity).empty(),
          "The final receipt must acknowledge the retained pickup notice");
}

void soul_splitter_mechanics(const std::filesystem::path& database) {
  florr::store::Guests guests(database);
  w::WorldInstance world(core::WorldInstanceId(701), garden(), 701, content_catalog());
  world.enqueue_fixture("empty");
  world.step(0.05);
  app::Sessions sessions(guests, &world);
  sessions.configure_rewards(world);

  Client player_a(sessions), player_b(sessions);
  player_a.identify();
  player_b.identify();
  player_a.receipt(player_a.tick);
  player_b.receipt(player_b.tick);

  const auto splitter_type = w::client_petal(w::Petal::splitter);
  const auto rose_type = w::client_petal(w::Petal::rose);
  const auto mimic_type = w::client_petal(w::Petal::mimic);
  const auto ygg_type = w::client_petal(w::Petal::yggdrasil);
  const auto mark_type = w::client_petal(w::Petal::mark);

  // Give player A level-50 XP, 1 Super Splitter, 1 Eternal Splitter, 2 Roses, 1 Mimic, 1 Yggdrasil.
  // Give player B level-50 XP (compatible squad level!) and 1 Super Dark Mark.
  guests.record_mob_defeat(player_a.identity, "splitter-xp-a", 1, 0, 500000);
  guests.record_mob_defeat(player_b.identity, "splitter-xp-b", 1, 0, 500000);
  require(guests.pickup(player_a.identity, "splitter-super", splitter_type, 7, 1).committed,
          "Grant Super Splitter");
  require(guests.pickup(player_a.identity, "splitter-eternal", splitter_type, 8, 1).committed,
          "Grant Eternal Splitter");
  require(guests.pickup(player_a.identity, "splitter-roses", rose_type, 7, 2).committed,
          "Grant Roses");
  require(guests.pickup(player_a.identity, "splitter-mimic", mimic_type, 7, 1).committed,
          "Grant Mimic");
  require(guests.pickup(player_a.identity, "splitter-ygg", ygg_type, 7, 1).committed,
          "Grant Yggdrasil");
  require(guests.pickup(player_b.identity, "splitter-mark", mark_type, 7, 1).committed,
          "Grant Dark Mark");
  sessions.refresh_admin_profile(player_a.identity);
  sessions.refresh_admin_profile(player_b.identity);

  std::uint32_t seq_a = 1;
  std::uint32_t seq_b = 1;
  player_a.send(requests({
      {seq_a++, client_command::nickname, wire::Writer{}.cstring("SplitAlpha").bytes},
      {seq_a++, client_command::ready, {1}},
  }));
  player_b.send(requests({
      {seq_b++, client_command::nickname, wire::Writer{}.cstring("SplitBeta").bytes},
      {seq_b++, client_command::ready, {1}},
  }));
  const auto step_both = [&] {
    world.step(0.04);
    player_a.publish();
    player_b.publish();
    player_a.receipt(player_a.tick);
    player_b.receipt(player_b.tick);
  };
  step_both();
  step_both();

  // Form a squad first so we verify default allow_split_squads=true keeps split players in the squad
  // and split_single_squad_slot=true counts split parts as 1 slot.
  player_a.send(requests({{seq_a++, client_command::squad_invite,
                           wire::Writer{}.cstring("SplitBeta").bytes}}));
  player_b.send(requests({{seq_b++, client_command::squad_accept, {}}}));
  step_both();

  // 1. Equip Super Soul Splitter in slot 0 -> splits into 2 parts + projects field 48,
  //    stays in squad by default, and projects BOTH split bodies to squadmate for minimap.
  player_a.send(requests({{seq_a++, client_command::equip_from_inventory,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  step_both();
  step_both();
  const auto acc_a = player_a.session.account();
  const auto parts_2 = world.split_parts(acc_a);
  require(parts_2.size() == 2, "Super Soul Splitter must split into exactly 2 parts");
  const auto& view_a = player_a.entities.at(32770);
  require(view_a.split_entities.size() == 1 &&
              view_a.follow != 0 &&
              view_a.split_entities[0] != view_a.follow,
          "Native view field 48 must publish only the non-followed sibling handle for Super Splitter");
  const auto handle_part0 = view_a.follow;
  const auto handle_part1 = view_a.split_entities[0];
  require(player_a.entities.at(handle_part0).flower_skin == 9 &&
              player_a.entities.at(handle_part1).flower_skin == 10,
          "Super Soul Splitter must set native field 7 skins 9 and 10 for its two fractured halves");
  require(sessions.reward_squad(acc_a).size() == 2,
          "Split player must stay in squad when allow_split_squads=true (default)");
  {
    // Verify squadmate B sees both fractured skins (9 and 10) AND receives both split
    // flowers inside native SQUAD[4] spare slots so both appear in the Squad HUD/nameplates/minimap.
    bool saw_skin9 = false, saw_skin10 = false;
    std::uint32_t b_handle9 = 0, b_handle10 = 0;
    for (const auto& [h, ent] : player_b.entities) {
      if (ent.flower_skin == 9) { saw_skin9 = true; b_handle9 = h; }
      if (ent.flower_skin == 10) { saw_skin10 = true; b_handle10 = h; }
    }
    require(saw_skin9 && saw_skin10,
            "Squadmate must receive both split sibling bodies (skins 9 & 10) for minimap sync");
    bool squad_has_9 = false, squad_has_10 = false;
    for (const auto& [h, ent] : player_b.entities) {
      (void)h;
      for (const auto member_flower : ent.squad_flowers) {
        if (member_flower == b_handle9) squad_has_9 = true;
        if (member_flower == b_handle10) squad_has_10 = true;
      }
    }
    require(squad_has_9 && squad_has_10,
            "Squadmate's native SQUAD component must include both split flowers when spare slots exist");
  }

  // Verify single-slot accounting (4 players including split player A fit in 1 squad)
  // AND live Admin tuning toggles (split_single_squad_slot=false, allow_split_squads=false).
  {
    Client player_c(sessions), player_d(sessions);
    player_c.identify();
    player_d.identify();
    player_c.receipt(player_c.tick);
    player_d.receipt(player_d.tick);
    guests.record_mob_defeat(player_c.identity, "splitter-xp-c", 1, 0, 500000);
    guests.record_mob_defeat(player_d.identity, "splitter-xp-d", 1, 0, 500000);
    sessions.refresh_admin_profile(player_c.identity);
    sessions.refresh_admin_profile(player_d.identity);
    std::uint32_t seq_c = 1, seq_d = 1;
    player_c.send(requests({
        {seq_c++, client_command::nickname, wire::Writer{}.cstring("SplitGamma").bytes},
        {seq_c++, client_command::ready, {1}},
    }));
    player_d.send(requests({
        {seq_d++, client_command::nickname, wire::Writer{}.cstring("SplitDelta").bytes},
        {seq_d++, client_command::ready, {1}},
    }));
    const auto step_all = [&] {
      world.step(0.04);
      player_a.publish();
      player_b.publish();
      player_c.publish();
      player_d.publish();
      player_a.receipt(player_a.tick);
      player_b.receipt(player_b.tick);
      player_c.receipt(player_c.tick);
      player_d.receipt(player_d.tick);
    };
    step_all();
    player_a.send(requests({{seq_a++, client_command::squad_invite,
                             wire::Writer{}.cstring("SplitGamma").bytes}}));
    player_c.send(requests({{seq_c++, client_command::squad_accept, {}}}));
    step_all();
    player_a.send(requests({{seq_a++, client_command::squad_invite,
                             wire::Writer{}.cstring("SplitDelta").bytes}}));
    player_d.send(requests({{seq_d++, client_command::squad_accept, {}}}));
    step_all();
    require(sessions.reward_squad(acc_a).size() == 4,
            "With split_single_squad_slot=true, a split player occupies 1 slot so 4 players fit");

    // Promote accounts temporarily in the test database to test live Admin tuning toggles.
    {
      sqlite3* fixture{};
      require(sqlite3_open(database.string().c_str(), &fixture) == SQLITE_OK,
              "Open database for admin promotion");
      const auto rc =
          sqlite3_exec(fixture, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
      sqlite3_close(fixture);
      require(rc == SQLITE_OK, "Promote admin for tuning test");
    }
    auto apply_tuning = [&](const core::GameplayTuning& next_tuning, const char* label) {
      const auto s = guests.world_settings(false);
      require(guests
                  .admin_update_settings(player_a.identity, s.version, s.allow_guests,
                                         s.base_drop_multiplier, std::nullopt, std::nullopt,
                                         std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                         std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                         std::nullopt, std::nullopt, next_tuning)
                  .committed,
              label);
      sessions.reload_gameplay_tuning();
    };
    auto tuning = guests.world_settings(false).gameplay_tuning;
    tuning.split_single_squad_slot = false;
    apply_tuning(tuning, "Update split_single_squad_slot=false");
    step_all();
    // Squad had 4 players with A costing 2 slots (total 5 > 4), so reconcile_squads must trim A.
    require(sessions.reward_squad(acc_a).empty() &&
                sessions.reward_squad(player_b.session.account()).size() == 3,
            "Disabling split_single_squad_slot live must trim overflowing split member from 4-player squad");
    // Now B/C/D have 3 slots; inviting split player A (2 slots -> 3+2=5 > 4) must fail as full!
    player_b.localized_notices.clear();
    player_b.send(requests({{seq_b++, client_command::squad_invite,
                             wire::Writer{}.cstring("SplitAlpha").bytes}}));
    step_all();
    require(std::ranges::any_of(player_b.localized_notices, [](const auto& n) {
              return n.first == wire::chat_key_id("Chat/CommandError/SquadFull");
            }),
            "With split_single_squad_slot=false, inviting a 2-part split player into a 3-slot squad must fail as full");

    // Disable allow_split_squads live -> invites in both directions must fail with native keys 538 & 539.
    tuning = guests.world_settings(false).gameplay_tuning;
    tuning.allow_split_squads = false;
    tuning.split_single_squad_slot = true;
    apply_tuning(tuning, "Update allow_split_squads=false");
    player_a.localized_notices.clear();
    player_b.localized_notices.clear();
    player_a.send(requests({{seq_a++, client_command::squad_invite,
                             wire::Writer{}.cstring("SplitBeta").bytes}}));
    player_b.send(requests({{seq_b++, client_command::squad_invite,
                             wire::Writer{}.cstring("SplitAlpha").bytes}}));
    step_all();
    require(std::ranges::any_of(player_a.localized_notices, [](const auto& n) {
              return n.first == wire::chat_key_id("Chat/Squad/Error/SplittedCannotSquad");
            }),
            "When allow_split_squads=false, split player inviting to squad must receive SplittedCannotSquad (538)");
    require(std::ranges::any_of(player_b.localized_notices, [](const auto& n) {
              return n.first == wire::chat_key_id("Chat/Squad/Error/CannotInviteSplitted");
            }),
            "When allow_split_squads=false, inviting a split player to squad must receive CannotInviteSplitted (539)");

    // Restore defaults (allow_split_squads=true, split_single_squad_slot=true) and leave squad on B/C/D.
    tuning = guests.world_settings(false).gameplay_tuning;
    tuning.allow_split_squads = true;
    tuning.split_single_squad_slot = true;
    apply_tuning(tuning, "Restore split squad defaults");
    player_b.send(requests({{seq_b++, client_command::squad_leave, {}}}));
    player_c.send(requests({{seq_c++, client_command::squad_leave, {}}}));
    player_d.send(requests({{seq_d++, client_command::squad_leave, {}}}));
    step_all();
  }

  // 2. Equip Mimic in slot 1 (after Splitter in slot 0) -> Mimic must NOT copy Splitter.
  player_a.send(requests({{seq_a++, client_command::equip_from_inventory,
                           wire::Writer{}.u8(1).varuint(mimic_type).u8(7).bytes}}));
  step_both();
  {
    bool mimic_stayed_mimic = false;
    const auto p0_life = world.players().find_account(parts_2[0])->life;
    for (const auto& petal : world.petal_states()) {
      if (petal.owner_life == p0_life && petal.loadout_slot == 1) {
        require(petal.kind == w::Petal::mimic, "Mimic must not copy Soul Splitter");
        mimic_stayed_mimic = true;
      }
    }
    require(mimic_stayed_mimic, "Mimic petal slot must remain active as Mimic");
  }

  // 3. Equip both owned Roses on Part 0 (slots 1 & 2) and keep Mimic in slot 3, then click Splitter
  //    (assign_secondary) -> control switches to Part 1 while handles remain stable AND Part 1's
  //    projected profile inventory deducts Part 0's equipped Roses & Mimic (without double-deducting
  //    the single shared primary Soul Splitter).
  player_a.send(requests({
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(1).varuint(rose_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(2).varuint(rose_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(3).varuint(mimic_type).u8(7).bytes},
      {seq_a++, client_command::assign_secondary,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
  }));
  step_both();
  require(player_a.entities.at(32770).follow == handle_part1 &&
              player_a.entities.at(32770).split_entities.size() == 1 &&
              player_a.entities.at(32770).split_entities[0] == handle_part0,
          "Clicking equipped Splitter must switch view_follow to Part 1 and list only Part 0 in field 48");
  // Part 0 is projected in view field 48 wearing [Splitter, Rose, Rose, Mimic->Rose], so native
  // f581 subtracts 2 Splitters (Part 0 + Part 1), 3 Roses (2 Roses + Mimic-as-Rose), and 0 Mimics.
  // Profile sends Splitter=2 (1+1), Rose=3 (2+1 Mimic compensation), Mimic=0 (1-1) so f721 shows 0 free!
  require(player_a.inventory[wire::inventory_slot_index(mimic_type, 7)] == 0 &&
              player_a.inventory[wire::inventory_slot_index(rose_type, 7)] == 3 &&
              player_a.inventory[wire::inventory_slot_index(splitter_type, 7)] == 2,
          "Part 1's profile inventory must compensate Part 0's projected Splitter/Mimic for native f581");

  // 4. Shared inventory pool: Part 1 cannot equip a 3rd Rose or a 2nd Mimic when Part 0 wears them.
  player_a.notices.clear();
  player_a.send(requests({
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(1).varuint(rose_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(2).varuint(mimic_type).u8(7).bytes},
  }));
  step_both();
  require(std::ranges::any_of(player_a.notices, [](const auto& m) {
            return m.find("item-not-available") != std::string::npos;
          }),
          "Shared inventory must reject exceeding owned count across split parts");

  // Independent talents: buy health1 (12) on Part 1 only.
  player_a.send(requests({{seq_a++, client_command::buy_talent, wire::Writer{}.varuint(12).bytes}}));
  step_both();
  require(world.player_talents(parts_2[1]).contains(12) &&
              !world.player_talents(parts_2[0]).contains(12),
          "Each split flower must maintain independent talents");

  // Move Part 1 right with input -> Part 1 moves while Part 0 remains stationary.
  const auto p0_pos_before = world.bodies().find(world.players().find_account(parts_2[0])->body)->position;
  const auto p1_pos_before = world.bodies().find(world.players().find_account(parts_2[1])->body)->position;
  player_a.send(requests({{seq_a++, client_command::input, input(0.0f, 100.0f, 0)}}));
  for (int i = 0; i < 6; ++i) step_both();
  const auto p0_pos_after = world.bodies().find(world.players().find_account(parts_2[0])->body)->position;
  const auto p1_pos_after = world.bodies().find(world.players().find_account(parts_2[1])->body)->position;
  require(p1_pos_after.x > p1_pos_before.x + 20.0 &&
              std::abs(p0_pos_after.x - p0_pos_before.x) < 1.0,
          "Input must move only the active split flower");

  // Cycle back to Part 0 via equip_from_inventory on Splitter.
  player_a.send(requests({{seq_a++, client_command::equip_from_inventory,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  step_both();
  require(player_a.entities.at(32770).follow == handle_part0,
          "Selecting Splitter again from inventory must cycle control back to Part 0");

  // Free 1 Rose and Mimic on Part 0, switch to Part 1 -> Part 1's projected inventory immediately
  // reflects the freed petals (Rose=1, Mimic=1) and Part 1 can equip both!
  player_a.send(requests({
      {seq_a++, client_command::unequip_to_inventory,
       wire::Writer{}.u8(2).varuint(rose_type).u8(7).bytes},
      {seq_a++, client_command::unequip_to_inventory,
       wire::Writer{}.u8(3).varuint(mimic_type).u8(7).bytes},
      {seq_a++, client_command::assign_secondary,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
  }));
  step_both();
  // Part 0 is a projected sibling in view field 48 wearing 1 Rose, so native f581 subtracts
  // Part 0's 1 Rose on the client; profile sends the full 2 owned Roses (2 - 1 = 1 visible)
  // and 1 Mimic (not worn by Part 0 -> 1 visible).
  require(player_a.inventory[wire::inventory_slot_index(rose_type, 7)] == 2 &&
              player_a.inventory[wire::inventory_slot_index(mimic_type, 7)] == 1,
          "Unequipping petals on Part 0 must avoid double-subtracting Part 0's projected Rose in Part 1's profile");
  player_a.send(requests({
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(1).varuint(rose_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(2).varuint(mimic_type).u8(7).bytes},
  }));
  step_both();
  require(world.loadout(parts_2[1]) && (*world.loadout(parts_2[1]))[1].kind == w::Petal::rose &&
              (*world.loadout(parts_2[1]))[2].kind == w::Petal::mimic,
          "Part 1 must be able to equip freed petals from shared inventory");
  // Switching back to Part 0: Part 1 wears [Splitter, Rose, Mimic] where Mimic projects as Rose
  // over wire. Profile hides Mimic (0) and adds +1 to Rose (2 owned + 1 Mimic compensation = 3)
  // so client f581 computes 3 - 1 (Part 0 Rose) - 2 (Part 1 Rose+Mimic) = 0 available Roses!
  player_a.send(requests({{seq_a++, client_command::assign_secondary,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  step_both();
  require(player_a.inventory[wire::inventory_slot_index(mimic_type, 7)] == 0 &&
              player_a.inventory[wire::inventory_slot_index(rose_type, 7)] == 3,
          "Part 0's profile inventory must hide Part 1's Mimic and compensate +1 for the mimicked Rose so f581 shows exact free counts");
  player_a.send(requests({{seq_a++, client_command::assign_secondary,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes}}));
  step_both();

  // 5. Tether auto-follow: pull Part 0 far away from active Part 1 (> 1200u) -> Part 0 follows.
  {
    auto* p0_body = world.bodies().find(world.players().find_account(parts_2[0])->body);
    auto* p1_body = world.bodies().find(world.players().find_account(parts_2[1])->body);
    p0_body->position = p1_body->position + core::Vec2{2000.0, 0.0};
    const double initial_dist = (p0_body->position - p1_body->position).length();
    for (int i = 0; i < 15; ++i) step_both();
    const double pulled_dist = (world.bodies().find(world.players().find_account(parts_2[0])->body)->position -
                                world.bodies().find(world.players().find_account(parts_2[1])->body)->position)
                                   .length();
    require(pulled_dist < initial_dist - 200.0,
            "Split part beyond max tether distance must automatically follow");
  }

  // 6. Mutual revival: switch to Part 0, equip Yggdrasil, wait for Yggdrasil reload (100s),
  //    place near Part 1, kill Part 1 -> Part 0's Yggdrasil revives Part 1!
  player_a.send(requests({
      {seq_a++, client_command::assign_secondary,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(2).varuint(ygg_type).u8(7).bytes},
  }));
  step_both();
  {
    for (int i = 0; i < 220; ++i) world.step(0.5);
    auto* p0_body = world.bodies().find(world.players().find_account(parts_2[0])->body);
    auto* p1_body = world.bodies().find(world.players().find_account(parts_2[1])->body);
    p1_body->position = p0_body->position + core::Vec2{60.0, 0.0};
    world.enqueue_kill(world.players().find_account(parts_2[1])->life);
    bool revived = false;
    for (int i = 0; i < 60; ++i) {
      world.step(0.1);
      if (const auto* rec = world.players().find_account(parts_2[1]);
          rec && rec->phase == sim::PlayerPhase::alive) {
        revived = true;
        break;
      }
    }
    step_both();
    require(revived, "Living split half with Yggdrasil must revive its dead sibling half");
  }

  // 7. Dark Mark on secondary Part 1 sends the entire base account to Hel.
  player_b.send(requests({{seq_b++, client_command::equip_from_inventory,
                           wire::Writer{}.u8(0).varuint(mark_type).u8(7).bytes}}));
  player_a.send(requests({{seq_a++, client_command::unequip_to_inventory,
                           wire::Writer{}.u8(2).varuint(ygg_type).u8(7).bytes}}));
  step_both();
  {
    for (int i = 0; i < 20; ++i) world.step(0.5);
    auto* p0_body = world.bodies().find(world.players().find_account(parts_2[0])->body);
    auto* p1_body = world.bodies().find(world.players().find_account(parts_2[1])->body);
    auto* pb_body = world.bodies().find(world.players().find_account(player_b.session.account())->body);
    p1_body->position = p0_body->position + core::Vec2{120.0, 0.0};
    pb_body->position = p1_body->position + core::Vec2{50.0, 0.0};
    world.enqueue_kill(world.players().find_account(parts_2[1])->life);
    bool marked_owner = false;
    for (int i = 0; i < 120; ++i) {
      world.step(0.1);
      for (const auto& req : world.take_mark_requests()) {
        if (req.account == acc_a) {
          marked_owner = true;
          break;
        }
      }
      if (marked_owner) break;
    }
    step_both();
    require(marked_owner, "Dark Marking a secondary split part must emit MarkRequest for base account");
  }

  // 8. Fresh run with Eternal Soul Splitter in non-zero slot 3 -> 3 split parts with matching
  //    default Splitter slot, smooth camera glide + held movement carryover, cycle 0->1->2->0,
  //    and clean unsplit (verified under both live and --frozen publication).
  player_a.send(requests({{seq_a++, client_command::leave_run, {}}}));
  step_both();
  step_both();
  player_a.send(requests({
      {seq_a++, client_command::unequip_to_inventory,
       wire::Writer{}.u8(0).varuint(splitter_type).u8(7).bytes},
      {seq_a++, client_command::equip_from_inventory,
       wire::Writer{}.u8(3).varuint(splitter_type).u8(8).bytes},
      {seq_a++, client_command::ready, {1}},
  }));
  step_both();
  step_both();
  const auto parts_3 = world.split_parts(acc_a);
  require(parts_3.size() == 3, "Eternal Soul Splitter must split into 3 parts");
  require(world.loadout(parts_3[1]) && (*world.loadout(parts_3[1]))[3].kind == w::Petal::splitter &&
              (*world.loadout(parts_3[1]))[0].kind == w::Petal::none &&
              world.loadout(parts_3[2]) && (*world.loadout(parts_3[2]))[3].kind == w::Petal::splitter,
          "Sibling split parts must place Soul Splitter in the same slot as the main flower");
  const auto& view_3 = player_a.entities.at(32770);
  require(view_3.split_entities.size() == 2 && view_3.follow != 0 &&
              view_3.split_entities[0] != view_3.follow &&
              view_3.split_entities[1] != view_3.follow &&
              view_3.split_entities[0] != view_3.split_entities[1],
          "Eternal Soul Splitter must publish only the 2 non-followed sibling handles in view field 48");
  const auto h0 = view_3.follow;
  const auto h1 = view_3.split_entities[0];
  const auto h2 = view_3.split_entities[1];
  require(player_a.entities.at(h0).flower_skin == 11 &&
              player_a.entities.at(h1).flower_skin == 12 &&
              player_a.entities.at(h2).flower_skin == 13,
          "Eternal Soul Splitter must set native field 7 skins 11, 12, and 13 for its three fractured thirds");
  // Hold movement right on Part 0, then switch to Part 1 -> Part 1 must inherit held motion cleanly.
  const auto part1_before_switch =
      world.bodies().find(world.players().find_account(parts_3[1])->body)->position;
  player_a.send(requests({{seq_a++, client_command::input, input(0.0f, 100.0f, 0)}}));
  step_both();
  player_a.send(requests({{seq_a++, client_command::assign_secondary,
                           wire::Writer{}.u8(3).varuint(splitter_type).u8(8).bytes}}));
  for (int i = 0; i < 4; ++i) step_both();
  const auto part1_after_switch =
      world.bodies().find(world.players().find_account(parts_3[1])->body)->position;
  require(part1_after_switch.x > part1_before_switch.x + 10.0,
          "Switching split parts while holding movement must continue moving the newly controlled body");
  require(player_a.entities.at(32770).follow == h1 &&
              player_a.entities.at(32770).split_entities == std::vector<std::uint32_t>({h0, h2}),
          "First click on Eternal Splitter must select part 1 and list parts 0 and 2 in field 48");
  player_a.send(requests({{seq_a++, client_command::assign_secondary,
                           wire::Writer{}.u8(3).varuint(splitter_type).u8(8).bytes}}));
  step_both();
  require(player_a.entities.at(32770).follow == h2 &&
              player_a.entities.at(32770).split_entities == std::vector<std::uint32_t>({h0, h1}),
          "Second click on Eternal Splitter must select part 2 and list parts 0 and 1 in field 48");
  player_a.send(requests({{seq_a++, client_command::assign_secondary,
                           wire::Writer{}.u8(3).varuint(splitter_type).u8(8).bytes}}));
  step_both();
  require(player_a.entities.at(32770).follow == h0 &&
              player_a.entities.at(32770).split_entities == std::vector<std::uint32_t>({h1, h2}),
          "Third click on Eternal Splitter must wrap to part 0 and list parts 1 and 2 in field 48");

  // Unequip Splitter -> merges cleanly back to 1 flower, resets skin to 0, and clears field 48.
  player_a.send(requests({{seq_a++, client_command::unequip_to_inventory,
                           wire::Writer{}.u8(3).varuint(splitter_type).u8(8).bytes}}));
  step_both();
  step_both();
  require(world.split_parts(acc_a).empty() &&
              player_a.entities.at(32770).split_entities.empty() &&
              player_a.entities.at(32770).follow == h0 &&
              player_a.inventory[wire::inventory_slot_index(mimic_type, 7)] == 1 &&
              player_a.inventory[wire::inventory_slot_index(rose_type, 7)] == 2 &&
              player_a.entities.at(h0).flower_skin == 0,
          "Unequipping Soul Splitter must merge back to 1 flower, reset field 7 skin to 0, and clear view field 48");

  // 9. Unique (rarity=9) Soul Splitter squad HUD projection across 2-, 3-, and 4-player squads:
  //    - 2-player squad (A+B): B receives all 3 split flowers (skins 11, 12, 13) in SQUAD[4].
  //    - 3-player squad (A+B+C): B receives all 3 of A's split flowers + C (4/4 slots).
  //    - 4-player squad (A+B+C+D): B receives 2 of A's split flowers + C + D (4/4 slots),
  //      and when Part 0 dies, living Parts 1 and 2 are prioritized instead of showing dead Part 0.
  require(guests.pickup(player_a.identity, "splitter-q", splitter_type, 9, 1).committed,
          "Grant Unique Soul Splitter");
  player_a.send(requests({{seq_a++, client_command::equip_from_inventory,
                           wire::Writer{}.u8(0).varuint(splitter_type).u8(9).bytes}}));
  step_both();
  step_both();
  const auto parts_q = world.split_parts(acc_a);
  require(parts_q.size() == 3, "Unique Soul Splitter must split into 3 parts");

  auto count_squad_skins_for_b = [&](const Client& viewer) {
    std::vector<std::uint8_t> skins;
    for (const auto& [h, ent] : viewer.entities) {
      (void)h;
      for (const auto member_flower : ent.squad_flowers) {
        if (!member_flower) continue;
        if (const auto it = viewer.entities.find(member_flower);
            it != viewer.entities.end() && it->second.flower_skin >= 11 &&
            it->second.flower_skin <= 13) {
          skins.push_back(it->second.flower_skin);
        }
      }
    }
    std::sort(skins.begin(), skins.end());
    return skins;
  };

  // Form 2-player squad (A + B)
  player_a.send(requests({{seq_a++, client_command::squad_invite,
                           wire::Writer{}.cstring("SplitBeta").bytes}}));
  player_b.send(requests({{seq_b++, client_command::squad_accept, {}}}));
  step_both();
  step_both();
  require(count_squad_skins_for_b(player_b) == std::vector<std::uint8_t>({11, 12, 13}),
          "In a 2-player squad, teammate must receive all 3 Unique Soul Splitter parts (skins 11, 12, 13) in SQUAD[4]");

  {
    Client player_c(sessions), player_d(sessions);
    player_c.identify();
    player_d.identify();
    player_c.receipt(player_c.tick);
    player_d.receipt(player_d.tick);
    guests.record_mob_defeat(player_c.identity, "q-splitter-xp-c", 1, 0, 500000);
    guests.record_mob_defeat(player_d.identity, "q-splitter-xp-d", 1, 0, 500000);
    sessions.refresh_admin_profile(player_c.identity);
    sessions.refresh_admin_profile(player_d.identity);
    std::uint32_t seq_c = 1, seq_d = 1;
    player_c.send(requests({
        {seq_c++, client_command::nickname, wire::Writer{}.cstring("QGamma").bytes},
        {seq_c++, client_command::ready, {1}},
    }));
    player_d.send(requests({
        {seq_d++, client_command::nickname, wire::Writer{}.cstring("QDelta").bytes},
        {seq_d++, client_command::ready, {1}},
    }));
    const auto step_q4 = [&] {
      world.step(0.04);
      player_a.publish();
      player_b.publish();
      player_c.publish();
      player_d.publish();
      player_a.receipt(player_a.tick);
      player_b.receipt(player_b.tick);
      player_c.receipt(player_c.tick);
      player_d.receipt(player_d.tick);
    };
    step_q4();
    // 3-player squad (A + B + C): B still sees all 3 of A + C = 4/4 slots.
    player_a.send(requests({{seq_a++, client_command::squad_invite,
                             wire::Writer{}.cstring("QGamma").bytes}}));
    player_c.send(requests({{seq_c++, client_command::squad_accept, {}}}));
    step_q4();
    step_q4();
    require(sessions.reward_squad(acc_a).size() == 3, "Q squad must now have 3 players");
    require(count_squad_skins_for_b(player_b) == std::vector<std::uint8_t>({11, 12, 13}),
            "In a 3-player squad with 1 split player, teammate must see all 3 Unique split parts + 1 teammate (4/4)");

    // 4-player squad (A + B + C + D): expanded SQUAD[16] holds ALL 3 parts of A + C + D (5 flowers)!
    player_a.send(requests({{seq_a++, client_command::squad_invite,
                             wire::Writer{}.cstring("QDelta").bytes}}));
    player_d.send(requests({{seq_d++, client_command::squad_accept, {}}}));
    step_q4();
    step_q4();
    require(sessions.reward_squad(acc_a).size() == 4, "Q squad must now have 4 players");
    require(count_squad_skins_for_b(player_b) == std::vector<std::uint8_t>({11, 12, 13}),
            "In a 4-player squad, expanded SQUAD[16] must deliver all 3 Q split parts plus all teammates");

    // Kill Part 0 (skin 11) -> all 3 split parts stay tracked in SQUAD[16], with Part 0 marked dead and primary slot promoting living Part 1.
    const auto* part0_rec = world.players().find_account(parts_q[0]);
    require(part0_rec != nullptr, "Part 0 must exist");
    world.enqueue_kill(part0_rec->life);
    step_q4();
    step_q4();
    require(count_squad_skins_for_b(player_b) == std::vector<std::uint8_t>({11, 12, 13}),
            "When Part 0 dies in expanded SQUAD[16], all 3 split parts remain recognized as squadmates");
  }
}

void equip_drops_setting_toggle(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  sessions.configure_rewards(world);
  Client client(sessions);
  const auto identity = guests.identify("").token;
  client.identify(identity);
  // Unequip all 5 starter Basic petals so slots 0..4 are empty.
  std::uint32_t seq = 1;
  for (std::uint8_t slot = 0; slot < 5; ++slot) {
    client.send(requests({{seq++, client_command::unequip_to_inventory,
                           wire::Writer{}.u8(slot).varuint(1).u8(0).bytes}}));
  }
  require(guests.equipment(identity).empty(),
          "Unequipping all 5 starter Basic petals must leave equipment empty before equipDrops check");
  client.send(requests({{seq++, client_command::ready, {1}}}));
  advance(world, client);
  const auto body = world.players().find_account(client.session.account())->body;
  const auto pos = world.bodies().find(body)->position;

  // 1. Default equipDrops=true: picking up an Epic Rose auto-equips it into slot 0.
  world.spawn_drop(w::Petal::rose, w::Rarity::epic, pos, client.session.account(), 1);
  for (int i = 0; i < 10; ++i) advance(world, client);
  require(world.drops().empty(), "Epic Rose drop must be picked up before checking auto-equip");
  const auto eq1 = guests.equipment(identity);
  require(eq1.size() == 1 && eq1[0].slot == 0 && eq1[0].type == 5 && eq1[0].rarity == 3,
          "Default equipDrops=true must auto-equip a picked-up drop into an empty active slot");

  // 2. Send settings update setting tag 3 (equip_drops) = false.
  wire::PlayerSettings off;
  off.equip_drops = false;
  const auto encoded_settings = wire::player_settings_command(off);
  const app::Bytes settings_payload(encoded_settings.begin() + 1, encoded_settings.end());
  client.send(requests({{seq++, client_command::settings, settings_payload}}));
  advance(world, client);
  require(!guests.settings(identity).equip_drops,
          "Player settings tag 3 must persist equip_drops=false");

  // 3. Picking up a Rare Stinger with equipDrops=false must NOT auto-equip into slot 1.
  world.spawn_drop(w::Petal::stinger, w::Rarity::rare, pos, client.session.account(), 1);
  for (int i = 0; i < 10; ++i) advance(world, client);
  require(world.drops().empty(), "Rare Stinger drop must be picked up with equipDrops=false");
  const auto eq2 = guests.equipment(identity);
  require(eq2.size() == 1 && eq2[0].slot == 0 && eq2[0].type == 5,
          "With equipDrops=false, picked-up drops must remain in inventory without auto-equipping");
}
}  // namespace

int main(int argc, char** argv) {
  florr::world::WorldInstance::enable_event_diagnostics();
  frozen_publication = argc == 2 && std::string_view(argv[1]) == "--frozen";
  try {
    TemporaryDirectory temporary;
    if (argc == 2 && std::string_view(argv[1]) == "--split-only") {
      soul_splitter_clone_inherits_talents(temporary.path / "soul-splitter-inherit.sqlite");
      soul_splitter_clone_talents_persist_across_death(
          temporary.path / "soul-splitter-persist.sqlite");
      soul_splitter_progression_budget(temporary.path / "soul-splitter-budget.sqlite");
      soul_splitter_talent_preset(temporary.path / "soul-splitter-preset.sqlite");
      std::cout << "world_session_test: split subset passed\n";
      return 0;
    }
    rejected_ready_can_retry(temporary.path / "rejected-ready.sqlite", false);
    rejected_ready_can_retry(temporary.path / "rejected-ready-routed.sqlite", true);
    ready_resume_before_simulation();
    pooled_world_replay();
    crowded_map_publish(temporary.path / "crowded.sqlite");
    player_face_visibility(temporary.path / "faces.sqlite");
    abandon_and_reenter(temporary.path / "abandon.sqlite");
    sacrifice_consumption(temporary.path / "sacrifice.sqlite");
    const auto database = temporary.path / "world.sqlite";
    std::string identity;
    replacement_pickup_resume(database, identity);
    std::string bonus_identity;
    replacement_pickup_resume(temporary.path / "bonus-pickup.sqlite", bonus_identity, 3);
    busy_session_writer(temporary.path / "busy-session.sqlite");
    slow_reward_writer(temporary.path / "slow-rewards.sqlite");
    delayed_pickup_receipts(temporary.path / "delayed-pickup.sqlite");
    drop_merge_projection(temporary.path / "drop-merge.sqlite");
    projection_arrivals(temporary.path / "projection-arrivals.sqlite");
    leech_health_projection(temporary.path / "leech-health.sqlite");
    petal_damage_feedback(temporary.path / "petal-damage-feedback.sqlite");
    recorded_damage_feedback(temporary.path);
    shield_and_undead_damage_feedback(temporary.path);
    target_dummy_personal_feedback(temporary.path / "target-dummy.sqlite");
    petal_healing_feedback(temporary.path / "petal-healing-feedback.sqlite");
    equipped_lightning_projection(temporary.path);
    recorded_native_projection(temporary.path / "recorded-native.sqlite");
    web_flight_projection(temporary.path / "web-flight.sqlite", w::Petal::web);
    web_flight_projection(temporary.path / "electric-web-flight.sqlite", w::Petal::electric_web);
    magic_and_missile_projection(temporary.path / "magic-missile.sqlite");
    golden_leaf_reload_projection(temporary.path / "golden-leaf-reload.sqlite");
    super_shooter_projection(temporary.path / "super-shooter.sqlite");
    tomb_opening_projection(temporary.path / "tomb-opening.sqlite");
    ant_hole_overlap_layers(temporary.path / "ant-hole-layers.sqlite");
    dandelion_attachment_projection(temporary.path / "dandelion-attachment.sqlite");
    shovel_effect_projection(temporary.path / "shovel.sqlite");
    sewers_second_chance_projection(temporary.path / "second-chance.sqlite");
    pyramid_bandage_projection(temporary.path / "bandage.sqlite");
    status_bar_effects_projection(temporary.path / "status-bar-effects.sqlite");
    bandage_equipment_lock(temporary.path / "bandage-lock.sqlite");
    sewers_damage_feedback(temporary.path / "sewers-damage.sqlite");
    desert_sponge_health_feedback(temporary.path / "desert-sponge.sqlite");
    coral_broccoli_projection(temporary.path / "coral-broccoli.sqlite");
    sewers_miss_and_evade_projection(temporary.path / "miss-evade.sqlite");
    restart_profile(database, identity);
    high_level_progression(temporary.path / "high-level.sqlite");
    admin_profile_refresh(temporary.path / "admin-profile.sqlite");
    equipment_lifecycle(temporary.path / "equipment.sqlite");
    egg_summon_slot_projection(temporary.path / "beetle-egg.sqlite", w::Petal::beetle_egg);
    egg_summon_slot_projection(temporary.path / "ant-egg.sqlite", w::Petal::ant_egg);
    saved_loadout_switches(temporary.path / "saved-loadouts.sqlite");
    localized_mob_chat(temporary.path / "super-chat.sqlite", w::Rarity::super, {0x2b, 0xff, 0xa3});
    localized_mob_chat(temporary.path / "eternal-chat.sqlite", w::Rarity::eternal, {0xee, 0xee, 0xee});
    localized_corpse_chat(temporary.path / "localized-corpse-chat.sqlite");
    super_craft_chat_toggle(temporary.path / "super-craft-chat-toggle.sqlite");
    squad_authoritative_status(temporary.path / "squad-status.sqlite");
    antennae_visibility(temporary.path / "antennae.sqlite");
    antennae_slow_consumer(temporary.path / "antennae-slow-consumer.sqlite");
    antennae_repeated_switches(temporary.path / "antennae-switches.sqlite");
    root_counter_projection(temporary.path / "root-counter.sqlite");
    equipment_visibility(temporary.path / "equipment-visibility.sqlite");
    hide_other_petals(temporary.path / "hide-other-petals.sqlite");
    hide_other_petals_exceptions(temporary.path / "hide-other-petals-exceptions.sqlite");
    crown_virtual_petals(temporary.path / "crown-virtual-petals.sqlite");
    camera_axis_sparse_projection(temporary.path / "camera-axis-sparse.sqlite");
    ankh_teleport_camera_sync(temporary.path / "ankh-teleport-camera.sqlite");
    soul_splitter_progression_budget(temporary.path / "soul-splitter-budget.sqlite");
    soul_splitter_talent_preset(temporary.path / "soul-splitter-preset.sqlite");
    soul_splitter_clone_inherits_talents(temporary.path / "soul-splitter-inherit.sqlite");
    soul_splitter_clone_talents_persist_across_death(
        temporary.path / "soul-splitter-persist.sqlite");
    soul_splitter_mechanics(temporary.path / "soul-splitter.sqlite");
    mob_gallery_and_progression(temporary.path / "gallery.sqlite");
    pharaoh_gallery_and_progression(temporary.path / "pharaoh-gallery.sqlite");
    auto_switch_talents_and_hide_low_rarity_drops(temporary.path / "talent-presets-and-drops.sqlite");
    equip_drops_setting_toggle(temporary.path / "equip-drops.sqlite");
    std::cout
        << "Real Garden sessions: Ready, input, Continue, replacement, pickup ACK and restart passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
