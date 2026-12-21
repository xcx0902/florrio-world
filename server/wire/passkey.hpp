#pragma once

#include "wire/protocol.hpp"
#include "wire/protocol_limits.hpp"
#include "wire/reader.hpp"
#include "wire/writer.hpp"

#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace florr::wire {

inline std::span<const std::uint8_t> passkey_blob(Reader& reader, std::uint32_t maximum) {
  const auto size = reader.varuint();
  if (size > maximum) {
    throw std::runtime_error("Oversized Passkey field");
  }
  return reader.take(size);
}

inline std::vector<std::uint8_t> passkey_bytes(Reader& reader, std::uint32_t maximum) {
  const auto bytes = passkey_blob(reader, maximum);
  return {bytes.begin(), bytes.end()};
}

struct PasskeyCreate {
  std::vector<std::uint8_t> credential_id, public_key;
  std::int32_t algorithm{};
  std::string client_data;
};

// f4252: length-prefixed blob of raw ID, ZigZag algorithm, SPKI, JSON C string.
inline PasskeyCreate parse_passkey_create(std::span<const std::uint8_t> payload) {
  Reader envelope(payload);
  Reader reader(passkey_blob(envelope, 16384));
  PasskeyCreate result;
  result.credential_id = passkey_bytes(reader, limits::maximum_passkey_bytes);
  const auto encoded = reader.varuint();
  result.algorithm = static_cast<std::int32_t>((encoded >> 1) ^ (0U - (encoded & 1)));
  result.public_key = passkey_bytes(reader, 2048);
  result.client_data = reader.cstring(8192);
  if (!reader.empty() || !envelope.empty() || result.credential_id.empty()) {
    throw std::runtime_error("Invalid Passkey registration fields");
  }
  return result;
}

struct PasskeyGet {
  std::string client_data, user_handle;
  std::vector<std::uint8_t> authenticator_data, signature, credential_id;
};

// f4249: length-prefixed blob; userHandle is UTF-8, not a base64url string.
inline PasskeyGet parse_passkey_get(std::span<const std::uint8_t> payload) {
  Reader envelope(payload);
  Reader reader(passkey_blob(envelope, 16384));
  PasskeyGet result;
  result.client_data = reader.cstring(8192);
  result.authenticator_data = passkey_bytes(reader, 4096);
  result.signature = passkey_bytes(reader, limits::maximum_passkey_bytes);
  result.user_handle = reader.cstring(64);
  result.credential_id = passkey_bytes(reader, limits::maximum_passkey_bytes);
  if (!reader.empty() || !envelope.empty() || result.credential_id.empty()) {
    throw std::runtime_error("Invalid Passkey assertion fields");
  }
  return result;
}

inline std::vector<std::uint8_t>
passkey_challenge_command(std::span<const std::uint8_t> challenge) {
  if (challenge.size() != 32) {
    throw std::runtime_error("Invalid Passkey challenge");
  }
  return Writer{}
      .varuint(protocol::server_command::passkey_challenge)
      .varuint(static_cast<std::uint32_t>(challenge.size()))
      .append(challenge)
      .bytes;
}

}  // namespace florr::wire
