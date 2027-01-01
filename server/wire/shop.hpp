#pragma once

#include "entity_record.hpp"
#include "protocol_limits.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace florr::wire {

struct ShopOffer {
  std::uint32_t type{};
  std::uint8_t rarity{}, discount{};
  bool operator==(const ShopOffer&) const = default;
};
using ShopOffers = std::array<ShopOffer, limits::shop_offer_count>;

// 52618cae f1608 reads exactly ten descriptor/discount pairs. Discount 0 is
// full price; 1, 2 and 3 select 10%, 20% and 50% off; 101..199 encode custom
// (code - 100)% discounts (1%..99%) supported by the adapted client wasm.
inline void write_shop_offers(Writer& writer, const ShopOffers& offers) {
  for (const auto& offer : offers) {
    if (offer.type < 1 || offer.type > limits::maximum_item_type ||
        offer.rarity > limits::maximum_rarity ||
        !limits::is_valid_shop_discount(offer.discount)) {
      throw std::runtime_error("Invalid shop offer");
    }
    writer.varuint(offer.type).u8(offer.rarity).varuint(offer.discount);
  }
}

// Fields 36/37 install the same world singleton as the native clock. The
// next-rotation deadline is a double in Unix seconds (f1568:33649..33991).
inline std::vector<std::uint8_t> world_shop_delta(std::uint32_t handle,
                                                  const ShopOffers& offers,
                                                  double next_rotation_seconds) {
  if (!std::isfinite(next_rotation_seconds) || next_rotation_seconds < 0) {
    throw std::runtime_error("Invalid shop deadline");
  }
  return SparseEntity(handle)
      .field(protocol::entity_field::shop_offers,
             [&offers](Writer& writer) { write_shop_offers(writer, offers); })
      .f64(protocol::entity_field::shop_next_rotation, next_rotation_seconds).finish();
}

}  // namespace florr::wire
