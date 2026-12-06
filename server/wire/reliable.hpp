#pragma once

#include "protocol.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

namespace florr::wire {

inline constexpr const auto& reliable_payload_key = protocol::reliable::key;

// The reliable envelope's epoch is outside the XOR body in both directions.
inline void transform_reliable_body(std::span<std::uint8_t> body) {
  for (std::size_t index = 0; index < body.size(); ++index) {
    body[index] ^= reliable_payload_key[index % reliable_payload_key.size()];
  }
}

}  // namespace florr::wire
