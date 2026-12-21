#pragma once

#include "reader.hpp"
#include "protocol.hpp"
#include "protocol_limits.hpp"
#include "reliable.hpp"
#include "shop.hpp"
#include "writer.hpp"

#include <array>
#include <cstdint>
#include <optional>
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
  auto player_id = reader.cstring(limits::maximum_wire_string_bytes);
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
  if (token.empty() || token.size() > limits::maximum_wire_string_bytes) {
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
  std::optional<std::int64_t> ban_until;
  std::int64_t experience{};
  std::int64_t stars{};
  std::array<std::uint32_t, protocol::profile::inventory_count> inventory{};
  std::array<std::uint8_t, protocol::profile::progress_bytes> progress{};
  std::array<std::uint8_t, protocol::profile::talent_bytes> talents{};
  std::array<std::uint32_t, gallery_species * gallery_rarities> mob_defeats{};
  std::uint16_t visited_main_maps{};
  std::uint8_t selected_main_map{};
  bool has_passkey{};
  std::optional<double> trader_used_at;
  std::optional<double> oracle_used_at;
  std::optional<ShopOffers> locked_shop;
  std::optional<double> bonus_activated_at;
  std::uint32_t bonus_streak{};
  std::optional<double> hel_until;
  std::optional<double> crystal_energy_at;
  std::int64_t crystal_energy_spent{};
};

// f2357 command profile -> length-prefixed blob -> f2594 full account.
// f2594's Gallery extension sends an f2592 blob. Each species has an
// eight-rarity presence mask, with absolute counts for set bits in bit order.
inline std::vector<std::uint8_t> profile_command(const GuestProfile& profile) {
  if (profile.token.empty() || profile.token.size() > limits::maximum_wire_string_bytes ||
      profile.support_pin.size() > limits::maximum_display_name_bytes ||
      profile.nickname.size() > limits::maximum_display_name_bytes) {
    throw std::runtime_error("Invalid local profile strings");
  }
  Writer body;
  body.varuint(protocol::profile::version)
      .cstring(profile.token)
      .cstring(profile.support_pin)
      .cstring(profile.nickname);
  // f2545 reads a packed presence bit, then an unsigned varuint64 expiry in
  // Unix seconds. f2245 treats INT64_MAX as a permanent ban.
  body.u8(profile.ban_until ? 1 : 0);
  if (profile.ban_until) {
    auto until = static_cast<std::uint64_t>(*profile.ban_until);
    while (until >= 128) {
      body.u8(static_cast<std::uint8_t>(until) | 128);
      until >>= 7;
    }
    body.u8(static_cast<std::uint8_t>(until));
    body.u8(0);  // Following packed boolean is false; the next integer aligns.
  }
  // The second ZigZag i64 updates the native Level Bar.
  body.varint64(profile.stars).varint64(profile.experience);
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
  // f2418 tag 7 sets the title background after f3674's two-second click preview.
  // Main map selectors (0..4) fit in one varuint byte.
  body.varuint((protocol::profile::selected_map - protocol::profile::visited_maps) ^
               protocol::tags::xor_mask)
      .varuint(1).u8(profile.selected_main_map);
  auto timestamp = [&body](std::uint32_t tag, std::uint32_t previous,
                           const std::optional<double>& value) {
    body.varuint((tag - previous) ^ protocol::tags::xor_mask)
        .varuint(value ? 9 : 1).u8(value ? 1 : 0);
    if (value) body.f64(*value);
  };
  // f2545 tags 8/9 feed the native Trader and Oracle delay controls.
  timestamp(protocol::profile::trader_used_at, protocol::profile::selected_map,
            profile.trader_used_at);
  timestamp(protocol::profile::oracle_used_at, protocol::profile::trader_used_at,
            profile.oracle_used_at);
  // f2540's shop union uses tag 0 for unlocked, tag 1 plus ten offers for locked.
  Writer locked_shop;
  locked_shop.varuint(profile.locked_shop ? 1 : 0);
  if (profile.locked_shop) write_shop_offers(locked_shop, *profile.locked_shop);
  body.varuint((protocol::profile::locked_shop - protocol::profile::oracle_used_at) ^
               protocol::tags::xor_mask)
      .varuint(static_cast<std::uint32_t>(locked_shop.bytes.size())).append(locked_shop.bytes);
  // f2545 tags 11/12 feed the existing Bonus panel. f1282 reads an optional f64.
  Writer activation;
  activation.u8(profile.bonus_activated_at ? 1 : 0);
  if (profile.bonus_activated_at) activation.f64(*profile.bonus_activated_at);
  const auto streak = Writer{}.varuint(profile.bonus_streak).bytes;
  body.varuint((protocol::profile::bonus_activated_at - protocol::profile::locked_shop) ^
               protocol::tags::xor_mask)
      .varuint(static_cast<std::uint32_t>(activation.bytes.size())).append(activation.bytes);
  body.varuint((protocol::profile::bonus_streak - protocol::profile::bonus_activated_at) ^
               protocol::tags::xor_mask)
      .varuint(static_cast<std::uint32_t>(streak.size())).append(streak);
  // f2545 tag13 feeds the original home-map confinement timer (f64 Unix seconds).
  timestamp(protocol::profile::hel_until, protocol::profile::bonus_streak, profile.hel_until);
  // f2545 tag16 stores the Crystal debt anchor; f2553 decays it against world time.
  Writer energy;
  energy.u8(profile.crystal_energy_at ? 1 : 0);
  if (profile.crystal_energy_at) {
    energy.f64(*profile.crystal_energy_at).varint64(profile.crystal_energy_spent);
  }
  body.varuint((protocol::profile::crystal_energy - protocol::profile::hel_until) ^
               protocol::tags::xor_mask)
      .varuint(static_cast<std::uint32_t>(energy.bytes.size())).append(energy.bytes);
  body.varuint(protocol::tags::end);
  Writer result;
  result.varuint(protocol::server_command::profile)
      .varuint(static_cast<std::uint32_t>(body.bytes.size())).append(body.bytes);
  return result.bytes;
}

// f2357 command notice: original system-message consumer (UTF-8 C string + RGB).
inline std::vector<std::uint8_t> notice_command(
    std::string_view message, std::array<std::uint8_t, 3> color = {255, 210, 120}) {
  if (message.size() > limits::maximum_chat_message_bytes ||
      message.find('\0') != std::string_view::npos) {
    throw std::runtime_error("Invalid server notice");
  }
  return Writer{}.varuint(protocol::server_command::notice)
      .cstring(message).u8(color[0]).u8(color[1]).u8(color[2]).bytes;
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
