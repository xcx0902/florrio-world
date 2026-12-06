#pragma once

#include "protocol.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace florr::wire {

// Recovered from the 2026-12-06 frozen client. See transport.md.
class Codec {
 public:
  using Bytes = std::vector<std::uint8_t>;
  static constexpr std::uint32_t modulus = protocol::codec::modulus;
  static constexpr std::uint32_t client_tx_initial = protocol::codec::client_tx_initial;
  static constexpr std::uint32_t client_rx_initial = protocol::codec::client_rx_initial;
  static constexpr std::uint32_t next(std::uint32_t& state) {
    state = static_cast<std::uint32_t>((std::uint64_t(state) * protocol::codec::multiplier +
                                       protocol::codec::increment) % modulus);
    return state;
  }

  // One instance per physical socket. Never share state between connections.
  void reset() {
    client_tx_ = client_tx_initial;
    client_rx_ = client_rx_initial;
  }
  Bytes decode_client(std::span<const std::uint8_t> frame) {
    return transform(frame, client_tx_, client_table(), true,
                     protocol::codec::client_rounds_modulus, protocol::codec::client_reserved);
  }
  Bytes encode_server(std::span<const std::uint8_t> frame) {
    return transform(frame, client_rx_, server_table(), false,
                     protocol::codec::server_rounds_modulus, protocol::codec::server_reserved);
  }
  // Useful for fixture producers: same algorithm as the real client's receive.
  Bytes decode_server(std::span<const std::uint8_t> frame) {
    return transform(frame, client_rx_, server_table(), true,
                     protocol::codec::server_rounds_modulus, protocol::codec::server_reserved);
  }
  Bytes encode_client(std::span<const std::uint8_t> frame) {
    return transform(frame, client_tx_, client_table(), false,
                     protocol::codec::client_rounds_modulus, protocol::codec::client_reserved);
  }
  std::uint32_t client_tx_state() const { return client_tx_; }
  std::uint32_t client_rx_state() const { return client_rx_; }

 private:
  using Table = std::array<std::uint8_t, 100>;
  std::uint32_t client_tx_ = client_tx_initial;
  std::uint32_t client_rx_ = client_rx_initial;

  static Table permutation(std::uint32_t state, std::span<const unsigned> reserved) {
    Table table{};
    for (unsigned i = 0; i < table.size(); ++i) {
      table[i] = static_cast<std::uint8_t>(i);
    }
    for (unsigned i = 99; i > 0; --i) {
      std::swap(table[i], table[next(state) % (i + 1)]);
    }
    for (unsigned value : reserved) {
      const auto it = std::find(table.begin(), table.end(), value);
      std::iter_swap(it, table.begin() + value);
    }
    return table;
  }
  static const Table& client_table() {
    static const Table table =
        permutation(protocol::codec::client_permutation_seed,
                    protocol::codec::client_reserved_permutation_order);
    return table;
  }
  static const Table& server_table() {
    static const Table table =
        permutation(protocol::codec::server_permutation_seed,
                    protocol::codec::server_reserved_permutation_order);
    return table;
  }
  static Bytes transform(std::span<const std::uint8_t> frame, std::uint32_t& state,
                         const Table& permutation, bool inverse, unsigned count_modulus,
                         std::span<const unsigned> reserved) {
    if (frame.empty()) {
      throw std::runtime_error("Empty protocol frame");
    }
    Bytes bytes(frame.begin(), frame.end());
    if (std::find(reserved.begin(), reserved.end(), bytes[0]) != reserved.end()) {
      return bytes;
    }
    if (bytes[0] >= permutation.size()) {
      throw std::runtime_error("Opcode outside current permutation");
    }
    auto candidate = state;
    const auto count = next(candidate) % count_modulus + 1;
    Table table = permutation;
    if (inverse) {
      for (unsigned i = 0; i < permutation.size(); ++i) {
        table[permutation[i]] = static_cast<std::uint8_t>(i);
      }
    }
    for (unsigned i = 0; i < count; ++i) {
      bytes[0] = table[bytes[0]];
    }
    std::array<std::uint8_t, protocol::codec::body_key_bytes> key{};
    for (auto& byte : key) {
      byte = static_cast<std::uint8_t>(next(candidate));
    }
    for (std::size_t i = 1; i < bytes.size(); ++i) {
      bytes[i] ^= key[i % key.size()];
    }
    state = candidate;
    return bytes;
  }
};

}  // namespace florr::wire
