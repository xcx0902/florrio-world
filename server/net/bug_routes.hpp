#pragma once

#include "net/account_routes.hpp"
#include "world/world_catalog.hpp"

namespace florr::net {

[[nodiscard]] bool is_bug_route(std::string_view target);
[[nodiscard]] AccountResponse handle_bug_request(std::string_view method, std::string_view target,
                                                 std::string_view authorization,
                                                 std::string_view content_type,
                                                 std::string_view body, store::Guests& guests,
                                                 const world::WorldCatalog& catalog);

}  // namespace florr::net
