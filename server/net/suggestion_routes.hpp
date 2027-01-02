#pragma once

#include "net/http.hpp"
#include "world/world_catalog.hpp"

namespace florr::net {

[[nodiscard]] bool is_suggestion_route(std::string_view target);
[[nodiscard]] AccountResponse handle_suggestion_request(
    std::string_view method, std::string_view target, std::string_view authorization,
    std::string_view content_type, std::string_view body, store::Guests& guests,
    const world::WorldCatalog& catalog, AccountRateLimiter* limiter = nullptr);

}  // namespace florr::net
