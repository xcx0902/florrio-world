#pragma once

#include "reader.hpp"
#include "protocol.hpp"
#include "reliable.hpp"
#include "writer.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace florr::wire {

inline constexpr std::string_view identity_build = protocol::build;

struct GuestHello {
  std::string player_id;
};

// Guest transport writer: guest_hello, build C string, persisted cp6_player_id C string,
// build C string. This is the guest identification path, not OAuth.
inline GuestHello parse_guest_hello(std::span<const std::uint8_t> frame) {
  Reader reader(frame);
  if (reader.u8() != protocol::transport::guest_hello) {
    throw std::runtime_error("Expected guest identification");
  }
  const auto protocol_build = reader.cstring(40);
  auto player_id = reader.cstring(128);
  const auto resource_build = reader.cstring(40);
  if (!reader.empty()) {
    throw std::runtime_error("Trailing identification fields");
  }
  if (protocol_build != identity_build || resource_build != identity_build) {
    throw std::runtime_error("Unsupported client build");
  }
  return {std::move(player_id)};
}

// f2357 command identity persists cp6_player_id through the original client.
inline std::vector<std::uint8_t> identity_command(std::string_view token) {
  if (token.empty() || token.size() > 128) {
    throw std::runtime_error("Invalid local guest token");
  }
  return Writer{}.varuint(protocol::server_command::identity).cstring(token).bytes;
}

// These are fixed widths in f2594, independently of the sparse catalog export.
// The meaning of the extra inventory row and individual progress bits is unknown.
struct GuestProfile {
  static constexpr std::size_t gallery_species = protocol::profile::gallery_species;
  static constexpr std::size_t gallery_rarities = 8;

  // Public account ID / resident credential user.id; identity carries the bearer.
  std::string token;
  // The native login UI displays the second string through UI/Login/SupportPIN. The third
  // string is the permanent nickname consumed by the title and HUD.
  std::string support_pin;
  std::string nickname;
  std::int64_t experience{};
  std::array<std::uint32_t, protocol::profile::inventory_count> inventory{};
  std::array<std::uint8_t, protocol::profile::progress_bytes> progress{};
  std::array<std::uint8_t, protocol::profile::talent_bytes> talents{};
  std::array<std::uint32_t, gallery_species * gallery_rarities> mob_defeats{};
  std::uint16_t visited_main_maps{};
  bool has_passkey{};
};

// f2357 command profile -> length-prefixed blob -> f2594 full account.
// f2594's Gallery extension sends an f2592 blob. Each species has an
// eight-rarity presence mask, with absolute counts for set bits in bit order.
inline std::vector<std::uint8_t> profile_command(const GuestProfile& profile) {
  if (profile.token.empty() || profile.token.size() > 128 ||
      profile.support_pin.size() > 96 || profile.nickname.size() > 96) {
    throw std::runtime_error("Invalid local profile strings");
  }
  Writer body;
  body.varuint(protocol::profile::version)
      .cstring(profile.token)
      .cstring(profile.support_pin)
      .cstring(profile.nickname);
  body.u8(0);  // optional u64 absent, following boolean false; next read aligns.
  // The second ZigZag i64 updates the native Level Bar.
  body.varint64(0).varint64(profile.experience);
  for (const auto count : profile.inventory) {
    body.varuint(count);
  }
  body.append(profile.progress);
  body.u8(profile.has_passkey ? 8 : 0);  // Fourth packed profile flag in f2594.
  body.u8(0);       // signed varint zero.
  body.varuint(0);  // consumed but not used by this client build.

  // f2594 accumulates setting tags by (wire varuint XOR tags::xor_mask). Talents are
  // 112 talent bits. Always send all 14 bytes so Reset clears existing bits.
  body.varuint(protocol::profile::talents ^ protocol::tags::xor_mask)
      .varuint(static_cast<std::uint32_t>(profile.talents.size()))
      .append(profile.talents);

  std::array<std::uint8_t, GuestProfile::gallery_species> gallery_masks{};
  Writer gallery_counts;
  for (std::size_t index = 0; index < profile.mob_defeats.size(); ++index) {
    const auto count = profile.mob_defeats[index];
    if (count == 0) continue;
    constexpr auto rarities = GuestProfile::gallery_rarities;
    gallery_masks[index / rarities] |= static_cast<std::uint8_t>(1u << (index % rarities));
    gallery_counts.varuint(count);
  }
  std::uint32_t extension = protocol::profile::talents;
  if (!gallery_counts.bytes.empty()) {
    auto gallery = Writer{}.varuint(static_cast<std::uint32_t>(gallery_masks.size()))
                        .append(gallery_masks).append(gallery_counts.bytes);
    body.varuint((protocol::profile::gallery - extension) ^ protocol::tags::xor_mask)
        .varuint(static_cast<std::uint32_t>(gallery.bytes.size()))
        .append(gallery.bytes);
    extension = protocol::profile::gallery;
  }
  // The visited_maps extension is the native home-map picker's bitset.
  body.varuint((protocol::profile::visited_maps - extension) ^ protocol::tags::xor_mask)
      .varuint(2).u16(profile.visited_main_maps);
  body.varuint(protocol::tags::end);
  Writer result;
  result.varuint(protocol::server_command::profile)
      .varuint(static_cast<std::uint32_t>(body.bytes.size())).append(body.bytes);
  return result.bytes;
}

inline std::vector<std::uint8_t> profile_command(std::string_view token,
                                                 std::string_view nickname) {
  GuestProfile profile;
  profile.token = token;
  profile.nickname = nickname;
  return profile_command(profile);
}

// f2357 command notice: original system-message consumer (UTF-8 C string + RGB).
// Used for explicit feedback on requests outside the W1 implementation.
inline std::vector<std::uint8_t> notice_command(std::string_view message) {
  if (message.size() > 512) {
    throw std::runtime_error("Oversized server notice");
  }
  return Writer{}.varuint(protocol::server_command::notice)
      .cstring(message).u8(255).u8(210).u8(120).bytes;
}

// f4902 transport disconnect + reason. 4 is kProtocolError. Restrict to reasons which
// do not invoke the client's version-reload branch (0 and 1 do).
inline std::vector<std::uint8_t> rejection_frame(std::uint32_t reason = 4) {
  if (reason < 2 || reason > 10) {
    throw std::runtime_error("Unsafe disconnect reason");
  }
  return Writer{}.u8(protocol::transport::disconnect).varuint(reason).bytes;
}

struct ReliableCommand {
  std::uint32_t sequence;
  std::vector<std::uint8_t> command;
};

// Returned bytes are the logical frame. Apply Codec::encode_server once.
inline std::vector<std::uint8_t> reliable_frame(std::uint32_t epoch,
                                                std::span<const ReliableCommand> commands) {
  if (commands.empty()) {
    throw std::runtime_error("Empty reliable command frame");
  }
  Writer body;
  for (const auto& record : commands) {
    if (record.sequence == 0 || record.command.empty()) {
      throw std::runtime_error("Invalid reliable command");
    }
    body.varuint(record.sequence).append(record.command);
  }
  transform_reliable_body(body.bytes);
  return Writer{}.u8(protocol::transport::server_reliable).varuint(epoch).append(body.bytes).bytes;
}

}  // namespace florr::wire
