#include "net/admin_routes.hpp"

#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"

#include <charconv>
#include <limits>

namespace florr::net {
namespace {
AccountResponse error(unsigned status, const std::string& code) {
  return {status, "{\"error\":\"" + code + "\"}"};
}

std::string quote(std::string_view value) {
  std::string result = "\"";
  constexpr char hex[] = "0123456789abcdef";
  for (const unsigned char c : value) {
    if (c == '"' || c == '\\') {
      result += '\\';
      result += static_cast<char>(c);
    } else if (c < 32) {
      result += "\\u00";
      result += hex[c >> 4];
      result += hex[c & 15];
    } else {
      result += static_cast<char>(c);
    }
  }
  return result + '"';
}

std::string inventory_json(const std::vector<store::InventoryEntry>& inventory) {
  std::string result = "[";
  for (const auto& item : inventory) {
    if (result.size() > 1) {
      result += ',';
    }
    result += "{\"type\":" + std::to_string(item.type) +
              ",\"rarity\":" + std::to_string(item.rarity) +
              ",\"count\":" + std::to_string(item.count) + "}";
  }
  return result + ']';
}

std::string user_json(const store::AdminUser& user, const app::Sessions& sessions) {
  const auto map = sessions.online_map(user.account);
  return "{\"id\":" + quote(core::sha256_hex("passkey-user/1:" + user.account)) +
         ",\"name\":" + quote(user.name) + ",\"createdAt\":" + quote(user.created_at) +
         ",\"isAdmin\":" + (user.administrator ? "true" : "false") +
         ",\"online\":" + (map ? "true" : "false") + ",\"map\":" + quote(map ? *map : user.map_id) +
         ",\"guild\":" +
         (user.guild_id.empty()
              ? "null"
              : "{\"id\":" + quote(user.guild_id) + ",\"name\":" + quote(user.guild_name) +
                    ",\"tag\":" + quote(user.guild_tag) + "}") +
         ",\"level\":" + std::to_string(core::level_from_experience(user.experience)) +
         ",\"experience\":" + std::to_string(user.experience) +
         ",\"version\":" + quote(std::to_string(user.version)) + "}";
}

std::uint64_t version_of(const core::JsonValue& input) {
  const auto& value = input.at("version").as_string();
  std::uint64_t result{};
  const auto [end, ec] = std::from_chars(value.data(), value.data() + value.size(), result);
  if (ec != std::errc{} || end != value.data() + value.size() || value.empty() ||
      result >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    throw core::JsonError("Invalid version");
  }
  return result;
}

std::vector<store::InventoryEntry> inventory_of(const core::JsonValue& value,
                                                const world::WorldCatalog& catalog) {
  if (!value.is_array() || value.size() > 1180) {
    throw core::JsonError("Invalid inventory");
  }
  std::vector<store::InventoryEntry> result;
  for (const auto& item : value.items()) {
    const auto type = item.at("type").as_integer();
    const auto rarity = item.at("rarity").as_integer();
    const auto count = item.at("count").as_integer();
    const auto petal = world::petal_from_client(type);
    if (!petal || rarity < 0 || rarity > 9 || count < 0 ||
        count > std::numeric_limits<std::uint32_t>::max()) {
      throw core::JsonError("Invalid inventory item");
    }
    const auto* definition = catalog.find_petal(*petal);
    if (count && (!definition || !definition->rarities[static_cast<world::Rarity>(rarity)])) {
      throw core::JsonError("Unavailable petal rarity");
    }
    result.push_back({static_cast<std::uint32_t>(type), static_cast<int>(rarity), count});
  }
  return result;
}

AccountResponse mutation_result(const store::AdminResult& result) {
  if (result.committed) {
    return {200, "{\"saved\":true}"};
  }
  return error(result.error == "admin-required"     ? 403
               : result.error == "unknown-user"     ? 404
               : result.error == "version-conflict" ? 409
                                                    : 400,
               result.error);
}
}  // namespace

bool is_admin_route(std::string_view target) {
  const auto path = target.substr(0, target.find('?'));
  return path == "/world/admin" || path.starts_with("/world/admin/");
}

AccountResponse handle_admin_request(std::string_view method, std::string_view target,
                                     std::string_view authorization, std::string_view content_type,
                                     std::string_view body, store::Guests& guests,
                                     app::Sessions& sessions, const world::WorldCatalog& catalog,
                                     const std::function<std::string()>& performance) {
  if (!is_admin_route(target)) {
    return error(404, "unknown-route");
  }
  if (!authorization.starts_with("Bearer ")) {
    return error(401, "invalid-token");
  }
  const std::string actor(authorization.substr(7));
  if (!guests.has_account(actor)) {
    return error(401, "invalid-token");
  }
  if (!guests.is_admin(actor)) {
    return error(403, "admin-required");
  }
  const auto route = target.substr(0, target.find('?'));
  if (route == "/world/admin/performance") {
    return method == "GET" ? AccountResponse{200, performance()} : error(405, "method-not-allowed");
  }
  if (method == "GET") {
    if (route == "/world/admin/settings") {
      const auto settings = guests.world_settings(true);
      return {200, "{\"version\":" + quote(std::to_string(settings.version)) +
                       ",\"allowGuests\":" + (settings.allow_guests ? "true" : "false") +
                       ",\"baseDropMultiplier\":" + std::to_string(settings.base_drop_multiplier) +
                       ",\"bugRewardPool\":" + inventory_json(settings.bug_reward_pool) + "}"};
    }
    if (route == "/world/admin/users") {
      std::string result = "{\"users\":[";
      for (const auto& user : guests.admin_users()) {
        if (result.back() != '[') {
          result += ',';
        }
        result += user_json(user, sessions);
      }
      return {200, result + "]}"};
    }
    if (route == "/world/admin/starter-grant") {
      const auto grant = guests.starter_grant();
      return {200, "{\"version\":" + quote(std::to_string(grant.version)) +
                       ",\"inventory\":" + inventory_json(grant.inventory) + "}"};
    }
    if (route == "/world/admin/catalog") {
      std::string result =
          "{\"maxLevel\":" + std::to_string(core::level_experience_thresholds.size()) +
          ",\"petals\":[";
      for (const auto& petal : catalog.petals()) {
        if (result.back() != '[') {
          result += ',';
        }
        result += "{\"type\":" + std::to_string(world::client_petal(petal.kind)) +
                  ",\"name\":" + quote(petal.name) + ",\"rarities\":[";
        for (const auto& rarity : world::rarity_registry) {
          if (!petal.rarities[rarity.kind]) {
            continue;
          }
          if (result.back() != '[') {
            result += ',';
          }
          result += std::to_string(rarity.client_id);
        }
        result += "]}";
      }
      return {200, result + "]}"};
    }
    constexpr std::string_view prefix = "/world/admin/users/";
    if (route.starts_with(prefix)) {
      const auto id = route.substr(prefix.size());
      for (const auto& user : guests.admin_users()) {
        if (core::sha256_hex("passkey-user/1:" + user.account) == id) {
          auto result = user_json(user, sessions);
          result.pop_back();
          return {200, result + ",\"inventory\":" + inventory_json(guests.inventory(user.account)) +
                           "}"};
        }
      }
      return error(404, "unknown-user");
    }
    return error(404, "unknown-route");
  }
  const bool notice = route == "/world/admin/notices" && method == "POST";
  if (method != "PATCH" && method != "PUT" && !notice) {
    return error(405, "method-not-allowed");
  }
  if (body.size() > 131072) {
    return error(413, "request-too-large");
  }
  if (content_type != "application/json" && !content_type.starts_with("application/json;")) {
    return error(415, "json-required");
  }
  try {
    const auto input = core::parse_json(body);
    if (notice) {
      const auto& message = input.at("message").as_string();
      const auto& color = input.at("color").as_string();
      if (color.size() != 7 || color.front() != '#') {
        return error(400, "invalid-color");
      }
      std::uint32_t rgb{};
      const auto [end, ec] =
          std::from_chars(color.data() + 1, color.data() + color.size(), rgb, 16);
      if (ec != std::errc{} || end != color.data() + color.size()) {
        return error(400, "invalid-color");
      }
      try {
        const auto recipients = sessions.broadcast_notice(
            message, {static_cast<std::uint8_t>(rgb >> 16), static_cast<std::uint8_t>(rgb >> 8),
                      static_cast<std::uint8_t>(rgb)});
        return {200, "{\"recipients\":" + std::to_string(recipients) + "}"};
      } catch (const std::invalid_argument&) {
        return error(400, "invalid-notice");
      }
    }
    const auto version = version_of(input);
    if (route == "/world/admin/settings" && method == "PUT") {
      const auto* pool = input.find("bugRewardPool");
      return mutation_result(guests.admin_update_settings(
          actor, version, input.at("allowGuests").as_bool(),
          input.at("baseDropMultiplier").as_integer(),
          pool ? std::optional(inventory_of(*pool, catalog)) : std::nullopt));
    }
    if (route == "/world/admin/starter-grant" && method == "PUT") {
      return mutation_result(guests.admin_update_starter(
          actor, version, inventory_of(input.at("inventory"), catalog)));
    }
    constexpr std::string_view prefix = "/world/admin/users/";
    if (route.starts_with(prefix) && method == "PATCH") {
      const auto account = guests.account_by_public_id(std::string(route.substr(prefix.size())));
      if (!account) {
        return error(404, "unknown-user");
      }
      std::optional<std::uint32_t> level;
      if (const auto* value = input.find("level")) {
        const auto number = value->as_integer();
        if (number < 1 ||
            number > static_cast<std::int64_t>(core::level_experience_thresholds.size())) {
          return error(400, "invalid-level");
        }
        level = static_cast<std::uint32_t>(number);
      }
      std::vector<store::InventoryEntry> inventory;
      if (const auto* value = input.find("inventory")) {
        inventory = inventory_of(*value, catalog);
      }
      if (!level && inventory.empty()) {
        return error(400, "empty-update");
      }
      const auto result = guests.admin_update_user(actor, *account, version, inventory, level);
      if (result.committed) {
        sessions.refresh_admin_profile(*account);
      }
      return mutation_result(result);
    }
    return error(404, "unknown-route");
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
}

}  // namespace florr::net
