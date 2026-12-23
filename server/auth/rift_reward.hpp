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
  [[nodiscard]] std::string issue(std::uint32_t type, int rarity) const;
  [[nodiscard]] static std::optional<RiftReward> verify(
      std::string_view receipt, std::string_view trusted_public_keys);

 private:
  evp_pkey_st* key_{};
};

}  // namespace florr::auth
