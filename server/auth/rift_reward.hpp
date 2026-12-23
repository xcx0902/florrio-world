#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

struct evp_pkey_st;

namespace florr::auth {

struct RiftReward {
  std::string id;
  std::uint32_t type{};
  int rarity{};
  std::int64_t issued_at_ms{};
  static constexpr std::int64_t validity_ms = 10 * 60 * 1000;
  [[nodiscard]] bool valid_at(std::int64_t now_ms) const {
    return issued_at_ms >= 0 && now_ms >= issued_at_ms &&
           now_ms - issued_at_ms < validity_ms;
  }
};

class RiftRewardSigner {
 public:
  // An absent configuration creates a process-local key. Only its public key
  // is logged; operators can pin it on a main server after a match.
  explicit RiftRewardSigner(std::string_view private_key = {});
  ~RiftRewardSigner();
  RiftRewardSigner(const RiftRewardSigner&) = delete;
  RiftRewardSigner& operator=(const RiftRewardSigner&) = delete;
  [[nodiscard]] std::string public_key() const;
  [[nodiscard]] std::string issue(std::uint32_t type, int rarity,
                                  std::int64_t now_ms = -1) const;
  [[nodiscard]] static std::optional<RiftReward> verify(
      std::string_view receipt, std::string_view trusted_public_keys);

 private:
  evp_pkey_st* key_{};
};

}  // namespace florr::auth
