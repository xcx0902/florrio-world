#pragma once

#include "app/session.hpp"
#include "net/http.hpp"
#include "world/world_catalog.hpp"

#include <functional>
#include <string>
#include <string_view>

namespace florr::net {

[[nodiscard]] AccountResponse public_mobs(std::string_view path, const app::Sessions& sessions,
                                         const world::WorldCatalog& catalog);
[[nodiscard]] AccountResponse public_shop_pricing(store::Guests& guests,
                                                  const world::WorldCatalog& catalog);
[[nodiscard]] AccountResponse unique_list(std::string_view authorization, store::Guests& guests,
                                          const app::Sessions& sessions,
                                          const world::WorldCatalog& catalog);
[[nodiscard]] bool is_admin_route(std::string_view target);
[[nodiscard]] AccountResponse handle_admin_activity_request(
    std::string_view target, std::string_view authorization, store::Guests& guests,
    const core::ActivityLog* activity_log);
[[nodiscard]] AccountResponse handle_admin_bulk_snapshots_request(
    std::string_view authorization, std::string_view content_type, std::string_view body,
    store::Guests& guests, const std::vector<std::string>& online_identities);
[[nodiscard]] AccountResponse handle_admin_request(std::string_view method, std::string_view target,
                                                   std::string_view authorization,
                                                   std::string_view content_type,
                                                   std::string_view body, store::Guests& guests,
                                                   app::Sessions& sessions,
                                                   const world::WorldCatalog& catalog,
                                                   const std::function<std::string()>& performance);

}  // namespace florr::net
