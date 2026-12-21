#include "store/password.hpp"
#include "store/store_limits.hpp"

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include <array>
#include <span>
#include <stdexcept>

namespace florr::store {
namespace {
std::string hex(std::span<const unsigned char> bytes) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result;
  result.reserve(bytes.size() * 2);
  for (const auto byte : bytes) {
    result += digits[byte >> 4];
    result += digits[byte & 15];
  }
  return result;
}

std::string derive(std::string_view password, std::string_view salt) {
  std::array<unsigned char, limits::password_key_bytes> key{};
  // scrypt/1 fixes N=32768, r=8, p=1 and a fixed-size verifier.
  if (EVP_PBE_scrypt(password.data(), password.size(),
                     reinterpret_cast<const unsigned char*>(salt.data()), salt.size(), 32768, 8, 1,
                     limits::password_scrypt_memory_bytes, key.data(), key.size()) != 1) {
    throw std::runtime_error("Password derivation failed");
  }
  const auto result = hex(key);
  OPENSSL_cleanse(key.data(), key.size());
  return result;
}
}  // namespace

bool valid_password(std::string_view password) {
  return password.size() >= limits::password_minimum_bytes &&
         password.size() <= limits::password_maximum_bytes &&
         password.find('\0') == std::string_view::npos;
}

PasswordHash hash_password(std::string_view password) {
  if (!valid_password(password)) {
    throw std::invalid_argument("Invalid password length");
  }
  std::array<unsigned char, limits::password_salt_bytes> salt{};
  if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
    throw std::runtime_error("Password salt generation failed");
  }
  PasswordHash result{hex(salt), {}};
  result.digest = derive(password, result.salt);
  return result;
}

bool verify_password(std::string_view password, const PasswordHash& stored) {
  if (!valid_password(password) ||
      stored.salt.size() != limits::password_salt_bytes * 2 ||
      stored.digest.size() != limits::password_digest_bytes) {
    return false;
  }
  auto candidate = derive(password, stored.salt);
  const bool matches = CRYPTO_memcmp(candidate.data(), stored.digest.data(), candidate.size()) == 0;
  OPENSSL_cleanse(candidate.data(), candidate.size());
  return matches;
}
}  // namespace florr::store
