#pragma once

#include "net/http.hpp"

namespace florr::world {
class WorldCatalog;
}

namespace florr::net {

[[nodiscard]] bool is_account_route(std::string_view target);
[[nodiscard]] AccountResponse handle_account_request(
    std::string_view method, std::string_view target, std::string_view content_type,
    std::string_view body, store::Guests& guests, const world::WorldCatalog* catalog = nullptr);

}  // namespace florr::net
