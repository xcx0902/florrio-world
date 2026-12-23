#include "auth/rift_reward.hpp"

#include "core/hash.hpp"
#include "core/clock.hpp"
#include "core/rng.hpp"

#include <openssl/evp.h>

#include <array>
#include <charconv>
#include <span>
#include <stdexcept>
#include <vector>

namespace florr::auth {
namespace {
std::vector<unsigned char> unhex(std::string_view text) {
  if (text.size() % 2) return {};
  const auto digit = [](char c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
  };
  std::vector<unsigned char> bytes(text.size() / 2);
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    const int a = digit(text[2 * i]), b = digit(text[2 * i + 1]);
    if (a < 0 || b < 0) return {};
    bytes[i] = static_cast<unsigned char>(16 * a + b);
  }
  return bytes;
}
std::string hex(std::span<const unsigned char> bytes) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result;
  result.reserve(2 * bytes.size());
  for (const auto byte : bytes) {
    result.push_back(digits[byte >> 4]);
    result.push_back(digits[byte & 15]);
  }
  return result;
}
bool allowed(std::uint32_t type, int rarity) {
  return (type == 1 && rarity == 7) || (type == 118 && rarity == 9);
}
bool trusted(std::string_view key, std::string_view keys) {
  while (!keys.empty()) {
    const auto split = keys.find(',');
    if (keys.substr(0, split) == key) return true;
    if (split == std::string_view::npos) break;
    keys.remove_prefix(split + 1);
  }
  return false;
}
}  // namespace

RiftRewardSigner::RiftRewardSigner(std::string_view private_key) {
  if (private_key.empty()) {
    key_ = EVP_PKEY_Q_keygen(nullptr, nullptr, "ED25519");
  } else {
    const auto raw = unhex(private_key);
    if (raw.size() != 32) throw std::invalid_argument("Rift private key must be 64 lowercase hex digits");
    key_ = EVP_PKEY_new_raw_private_key(EVP_PKEY_ED25519, nullptr, raw.data(), raw.size());
  }
  if (!key_) throw std::runtime_error("Cannot initialize Rift reward signing key");
}
RiftRewardSigner::~RiftRewardSigner() { EVP_PKEY_free(key_); }
std::string RiftRewardSigner::public_key() const {
  std::array<unsigned char, 32> raw{};
  std::size_t size = raw.size();
  if (EVP_PKEY_get_raw_public_key(key_, raw.data(), &size) != 1 || size != raw.size())
    throw std::runtime_error("Cannot export Rift reward public key");
  return hex(raw);
}
std::string RiftRewardSigner::issue(std::uint32_t type, int rarity, std::int64_t now_ms) const {
  if (!allowed(type, rarity)) throw std::invalid_argument("Invalid Rift reward");
  if (now_ms == -1) now_ms = core::SystemWallClock{}.unix_milliseconds();
  if (now_ms < 0) throw std::invalid_argument("Invalid Rift reward issue time");
  const auto message = "R2." + core::random_token() + "." + std::to_string(type) + "." +
                       std::to_string(rarity) + "." + std::to_string(now_ms) + "." + public_key();
  std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(), EVP_MD_CTX_free);
  std::array<unsigned char, 64> signature{};
  std::size_t size = signature.size();
  if (!context || EVP_DigestSignInit(context.get(), nullptr, nullptr, nullptr, key_) != 1 ||
      EVP_DigestSign(context.get(), signature.data(), &size,
                     reinterpret_cast<const unsigned char*>(message.data()), message.size()) != 1 ||
      size != signature.size()) throw std::runtime_error("Cannot sign Rift reward");
  return message + "." + hex(signature);
}
std::optional<RiftReward> RiftRewardSigner::verify(
    std::string_view receipt, std::string_view trusted_public_keys) {
  if (receipt.size() > 320) return {};
  std::array<std::string_view, 7> parts{};
  std::size_t offset{};
  for (std::size_t i = 0; i < parts.size(); ++i) {
    const auto end = receipt.find('.', offset);
    if ((i == parts.size() - 1) != (end == std::string_view::npos)) return {};
    parts[i] = receipt.substr(offset, end == std::string_view::npos ? end : end - offset);
    offset = end + 1;
  }
  if (parts[0] != "R2" || unhex(parts[1]).size() != 32 ||
      !trusted(parts[5], trusted_public_keys)) return {};
  RiftReward reward{std::string(parts[5]) + ":" + std::string(parts[1])};
  const auto parse = [](std::string_view text, auto& output) {
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), output);
    return error == std::errc{} && end == text.data() + text.size();
  };
  if (!parse(parts[2], reward.type) || !parse(parts[3], reward.rarity) ||
      !parse(parts[4], reward.issued_at_ms) || reward.issued_at_ms < 0 ||
      !allowed(reward.type, reward.rarity)) return {};
  const auto raw = unhex(parts[5]), signature = unhex(parts[6]);
  if (raw.size() != 32 || signature.size() != 64) return {};
  std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)> key(
      EVP_PKEY_new_raw_public_key(EVP_PKEY_ED25519, nullptr, raw.data(), raw.size()), EVP_PKEY_free);
  std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(), EVP_MD_CTX_free);
  const auto message = receipt.substr(0, receipt.rfind('.'));
  if (!key || !context || EVP_DigestVerifyInit(context.get(), nullptr, nullptr, nullptr, key.get()) != 1 ||
      EVP_DigestVerify(context.get(), signature.data(), signature.size(),
                       reinterpret_cast<const unsigned char*>(message.data()), message.size()) != 1) return {};
  return reward;
}
}  // namespace florr::auth
