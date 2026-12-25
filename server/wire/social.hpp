#pragma once

#include "core/math.hpp"
#include "entity_record.hpp"
#include "protocol_limits.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace florr::wire {

struct SocialChat {
  std::uint32_t channel{};  // 0 local, 1 squad, 2 guild, 3 whisper, 4 map, 5 global.
  std::string message, sender_name, sender_guild_tag;
  std::uint32_t sender_id{}, sender_flower{}, bubble_region{}, level{};
  std::optional<core::Vec2> bubble_position;
  std::string whisper_target;
};

struct SocialSquadProjection {
  // f2242 resolves field83 through the ECS handle table. Member IDs84 are a
  // separate stable domain shared with the guild roster's IDs73.
  std::array<std::uint32_t, limits::squad_capacity> member_flowers{}, member_ids{};
  std::array<std::string, limits::squad_capacity> member_names{}, member_guild_tags{};
  std::array<std::uint8_t, limits::squad_capacity> member_flags{};
};

struct SocialGuildProjection {
  std::array<std::string, limits::guild_capacity> member_names{}, member_accounts{};
  std::array<std::uint32_t, limits::guild_capacity> member_ids{}, member_flowers{};
  std::array<std::uint8_t, limits::guild_capacity> member_flags{};
  std::array<std::uint16_t, limits::guild_capacity> member_maps{};
  std::string name, tag, motd, leader;
};

struct SocialGuildInvite {
  // f2154 renders the first string as [tag]; f2155 renders the second as name.
  std::string tag, name;
};

namespace social_detail {
template <class Values, class WriteValue>
inline void indexed(Writer& writer, const Values& values, WriteValue write) {
  // Every slot is included so a smaller roster clears stale native members.
  for (const auto& value : values) {
    writer.varuint(1 ^ protocol::tags::xor_mask);
    write(writer, value);
  }
  writer.varuint(protocol::tags::end);
}

inline void string(Writer& writer, const std::string& value,
                   std::size_t limit = limits::maximum_wire_string_bytes) {
  if (value.size() > limit || value.find('\0') != std::string::npos)
    throw std::runtime_error("Invalid social projection string");
  writer.cstring(value);
}

template <class Values>
inline void strings(SparseEntity& entity, std::uint32_t field, const Values& values) {
  entity.field(field, [&](Writer& writer) {
    indexed(writer, values, [](Writer& out, const std::string& value) { string(out, value); });
  });
}

template <class Values>
inline void integers(SparseEntity& entity, std::uint32_t field, const Values& values) {
  entity.field(field, [&](Writer& writer) {
    indexed(writer, values, [](Writer& out, std::uint32_t value) { out.u32(value); });
  });
}

template <class Values>
inline void flags(SparseEntity& entity, std::uint32_t field, const Values& values) {
  entity.field(field, [&](Writer& writer) {
    indexed(writer, values, [](Writer& out, std::uint8_t value) { out.u8(value); });
  });
}
}  // namespace social_detail

// Dedicated private entities can be removed on leave, which also removes their
// native guild/squad component collection entry. Clearing fields keeps the
// component present and therefore is not a substitute for deleting the entity.
inline std::vector<std::uint8_t> social_squad_delta(
    std::uint32_t handle, const SocialSquadProjection& value) {
  SparseEntity entity(handle);
  social_detail::integers(entity, protocol::entity_field::squad_member_flowers, value.member_flowers);
  social_detail::integers(entity, protocol::entity_field::squad_member_ids, value.member_ids);
  social_detail::strings(entity, protocol::entity_field::squad_member_names, value.member_names);
  social_detail::strings(entity, protocol::entity_field::squad_member_guild_tags, value.member_guild_tags);
  social_detail::flags(entity, protocol::entity_field::squad_member_flags, value.member_flags);
  return entity.finish();
}

inline std::vector<std::uint8_t> social_guild_delta(
    std::uint32_t handle, const SocialGuildProjection& value) {
  SparseEntity entity(handle);
  social_detail::strings(entity, protocol::entity_field::guild_member_names, value.member_names);
  social_detail::integers(entity, protocol::entity_field::guild_member_ids, value.member_ids);
  social_detail::flags(entity, protocol::entity_field::guild_member_flags, value.member_flags);
  entity.field(protocol::entity_field::guild_name, [&](Writer& writer) {
    social_detail::string(writer, value.name, limits::maximum_display_name_bytes);
  });
  entity.field(protocol::entity_field::guild_motd, [&](Writer& writer) {
    social_detail::string(writer, value.motd, limits::maximum_guild_motd_bytes);
  });
  entity.field(protocol::entity_field::guild_tag, [&](Writer& writer) {
    social_detail::string(writer, value.tag, limits::maximum_guild_tag_bytes);
  });
  entity.field(protocol::entity_field::guild_member_maps, [&](Writer& writer) {
    social_detail::indexed(writer, value.member_maps,
                          [](Writer& out, std::uint16_t map) {
                            if (map >= limits::maximum_guild_map_index) {
                              throw std::runtime_error("Invalid guild member map");
                            }
                            out.varuint(map);
                          });
  });
  social_detail::integers(entity, protocol::entity_field::guild_member_flowers, value.member_flowers);
  entity.field(protocol::entity_field::guild_leader, [&](Writer& writer) { social_detail::string(writer, value.leader); });
  social_detail::strings(entity, protocol::entity_field::guild_member_accounts, value.member_accounts);
  return entity.finish();
}

inline std::vector<std::uint8_t> social_invites_delta(
    std::uint32_t view_handle, const std::optional<std::string>& squad_inviter,
    const std::optional<SocialGuildInvite>& guild_invite) {
  SparseEntity entity(view_handle);
  entity.field(protocol::entity_field::squad_invite, [&](Writer& writer) {
    writer.u8(squad_inviter ? 1 : 0);
    if (squad_inviter) social_detail::string(writer, *squad_inviter);
  });
  entity.field(protocol::entity_field::guild_invite, [&](Writer& writer) {
    writer.u8(guild_invite ? 1 : 0);
    if (guild_invite) {
      social_detail::string(writer, guild_invite->tag);
      social_detail::string(writer, guild_invite->name);
    }
  });
  return entity.finish();
}

// Frozen 52618cae f2418 case76 -> the native chat ring. Both variants use
// literal-string tag0: player input must never enter the localization parser.
// Packed booleans are aligned by the following non-boolean field. The two
// optional effects therefore occupy separate bytes in this layout. The second
// effect is the overhead bubble: position, map region, then attached flower.
inline std::vector<std::uint8_t> chat_message_command(const SocialChat& chat) {
  if (chat.channel > limits::maximum_chat_channel ||
      chat.message.size() > limits::maximum_chat_message_bytes ||
      chat.sender_name.size() > limits::maximum_display_name_bytes ||
      chat.sender_guild_tag.size() > limits::maximum_wire_string_bytes ||
      chat.whisper_target.size() > limits::maximum_wire_string_bytes) {
    throw std::runtime_error("Invalid social chat projection");
  }
  if (chat.bubble_position && (!chat.bubble_position->finite() || !chat.bubble_region)) {
    throw std::runtime_error("Invalid social chat bubble");
  }
  Writer writer;
  writer.varuint(protocol::server_command::chat)
      .u8(0).varuint(chat.channel)
      .varuint(0).cstring(chat.message)
      .varuint(0).cstring(chat.sender_name)
      .cstring(chat.sender_guild_tag).u32(chat.sender_id)
      .cstring(chat.message).u8(chat.bubble_position ? 1 : 0);
  if (chat.bubble_position) {
    writer.f32(static_cast<float>(chat.bubble_position->x))
        .f32(static_cast<float>(chat.bubble_position->y));
  }
  return writer.u32(chat.bubble_region)
      .u32(chat.bubble_position ? chat.sender_flower : 0)
      .varuint(chat.level).cstring(chat.whisper_target).bytes;
}

}  // namespace florr::wire
