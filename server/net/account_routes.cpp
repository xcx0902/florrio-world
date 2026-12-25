#include "net/account_routes.hpp"

#include "core/json.hpp"
#include "world/world_catalog.hpp"

#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace florr::net {
namespace {

std::string format_stat(double value) {
  if (std::trunc(value) == value && std::abs(value) < 9.007199254740992e15) {
    return std::to_string(static_cast<std::int64_t>(value));
  }
  std::ostringstream out;
  out << std::setprecision(12) << value;
  return out.str();
}

std::string summon_stats_json(const world::WorldCatalog* catalog) {
  if (!catalog || catalog->rift_mode()) {
    return {};
  }
  struct Baseline {
    world::Petal kind;
    const char* sid;
    double health;
    double damage;
  };
  constexpr std::array<Baseline, 4> baselines{{
      {world::Petal::stick, "stick", 30.0, 30.0},
      {world::Petal::magic_stick, "magic_stick", 30.0, 30.0},
      {world::Petal::beetle_egg, "beetle_egg", 500.0, 7.0},
      {world::Petal::ant_egg, "ant_egg", 250.0, 6.0},
  }};
  std::string entries;
  for (const auto& item : baselines) {
    const auto& common = catalog->petal(item.kind).rarities[world::Rarity::common];
    if (!common) continue;
    const auto hp = common->attributes.find("mob_health");
    const auto dmg = common->attributes.find("mob_damage");
    if (hp == common->attributes.end() || dmg == common->attributes.end()) continue;
    if (std::abs(hp->second - item.health) < 1e-9 && std::abs(dmg->second - item.damage) < 1e-9) {
      continue;
    }
    if (!entries.empty()) entries += ',';
    entries += '"';
    entries += item.sid;
    entries += "\":[";
    entries += format_stat(hp->second);
    entries += ',';
    entries += format_stat(dmg->second);
    entries += ']';
  }
  if (entries.empty()) {
    return {};
  }
  return ",\"summonStats\":{" + entries + "}";
}

std::string jelly_stats_json(const world::WorldCatalog* catalog) {
  if (!catalog || catalog->rift_mode()) {
    return {};
  }
  const auto& common = catalog->petal(world::Petal::jelly).rarities[world::Rarity::common];
  if (!common) {
    return {};
  }
  const double reload_ms = common->reload_seconds.value_or(10.0) * 1000.0;
  const auto knockback = common->attributes.find("knockback");
  const double knockback_value = knockback == common->attributes.end() ? 300.0 : knockback->second;
  if (std::abs(reload_ms - 10000.0) < 1e-9 && std::abs(knockback_value - 300.0) < 1e-9) {
    return {};
  }
  return ",\"jellyStats\":{\"reloadMs\":" + format_stat(reload_ms) +
         ",\"knockback\":" + format_stat(knockback_value) + "}";
}

std::string mark_lock_json(const world::WorldCatalog* catalog) {
  if (!catalog || catalog->rift_mode()) {
    return {};
  }
  const auto& eternal = catalog->petal(world::Petal::mark).rarities[world::Rarity::eternal];
  if (!eternal) {
    return {};
  }
  const auto lock = eternal->attributes.find("lock_in_hel");
  if (lock == eternal->attributes.end() || std::abs(lock->second - 3600.0) < 1e-9) {
    return {};
  }
  return ",\"markLockSeconds\":" + format_stat(lock->second);
}

}  // namespace

bool is_account_route(std::string_view target) {
  const auto path = route_path(target);
  return path == "/world/accounts/register" || path == "/world/accounts/token" ||
         path == "/world/accounts/reset-password" || path == "/world/accounts/verify" ||
         path == "/world/accounts/policy";
}

AccountResponse handle_account_request(std::string_view method, std::string_view target,
                                       std::string_view content_type, std::string_view body,
                                       store::Guests& guests,
                                       const world::WorldCatalog* catalog) {
  if (!is_account_route(target)) {
    return error(404, "unknown-route");
  }
  if (route_path(target) == "/world/accounts/policy") {
    if (method != "GET") {
      return error(405, "method-not-allowed");
    }
    const auto settings = guests.world_settings();
    return {200, std::string("{\"allowGuests\":") +
                     (settings.allow_guests ? "true" : "false") +
                     ",\"cancelMarkConfinement\":" +
                     (settings.cancel_mark_confinement ? "true" : "false") +
                     summon_stats_json(catalog) + jelly_stats_json(catalog) +
                     mark_lock_json(catalog) + "}"};
  }
  if (method != "POST") {
    return error(405, "method-not-allowed");
  }
  if (auto failure = validate_json_body(body, content_type, 4096)) {
    return *failure;
  }
  core::JsonValue input;
  try {
    input = core::parse_json(body);
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
  if (!input.is_object()) {
    return error(400, "invalid-request");
  }
  if (route_path(target) == "/world/accounts/verify") {
    const auto* token = input.find("token");
    if (!token || !token->is_string()) {
      return error(400, "invalid-request");
    }
    return guests.has_account(token->as_string()) ? AccountResponse{204, {}}
                                                  : error(401, "invalid-token");
  }
  const auto* name = input.find("username");
  const auto* password = input.find("password");
  if (!password || !password->is_string() || (name && !name->is_string())) {
    return error(400, "invalid-request");
  }
  const bool registration = route_path(target) == "/world/accounts/register";
  store::AccountResult account;
  if (route_path(target) == "/world/accounts/reset-password") {
    const auto* token = input.find("token");
    if (!token || !token->is_string()) {
      return error(400, "invalid-request");
    }
    account = guests.reset_password(token->as_string(), password->as_string(),
                                    name ? name->as_string() : "");
  } else {
    if (!name) {
      return error(400, "invalid-request");
    }
    account = registration ? guests.register_account(name->as_string(), password->as_string())
                           : guests.account_token(name->as_string(), password->as_string());
  }
  if (!account.success) {
    const bool unauthorized =
        account.error == "invalid-credentials" || account.error == "invalid-token";
    return error(account.error == "name-taken" ? 409 : unauthorized ? 401 : 400, account.error);
  }
  // Both stored fields use the game's ASCII name alphabet or hexadecimal tokens.
  return {registration ? 201U : 200U, "{\"username\":\"" + account.name + "\",\"token\":\"" +
                                          account.token + "\",\"url\":\"/?token=" + account.token +
                                          "\"}"};
}
}  // namespace florr::net
