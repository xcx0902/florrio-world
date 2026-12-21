#pragma once

#include "wire/protocol_limits.hpp"
#include "wire/writer.hpp"

#include <array>
#include <cstdint>
#include <optional>

namespace florr::wire {

// Native f2418 case61 resolves the matching pending f725 roll. The optional
// path uses one packed-presence byte followed by an unrotated LE16 value.
inline std::vector<std::uint8_t> plinko_result_command(
    std::uint32_t roll, std::optional<std::uint16_t> path,
    const std::array<std::uint32_t, limits::rarity_slots>& payouts = {}) {
  Writer writer;
  writer.varuint(protocol::server_command::plinko_result).varuint(roll).u8(path ? 1 : 0);
  if (path) writer.u16(*path);
  for (const auto count : payouts) writer.varuint(count);
  return writer.bytes;
}

}  // namespace florr::wire
