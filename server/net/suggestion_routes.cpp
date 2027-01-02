#include "net/suggestion_routes.hpp"

#include "core/json.hpp"

#include <algorithm>
#include <charconv>
#include <optional>

namespace florr::net {
namespace {
bool valid_submission_text(const std::string& text, std::size_t maximum, bool multiline) {
  if (text.empty() || text.size() > maximum || text.find('\0') != std::string::npos) {
    return false;
  }
  bool content{};
  for (const unsigned char c : text) {
    if ((c < 32 && !(multiline && (c == '\n' || c == '\r' || c == '\t'))) || c == 127) {
      return false;
    }
    content = content || c > 32;
  }
  return content;
}

std::int64_t integer(std::string_view value, bool zero = false) {
  std::int64_t result{};
  const auto [end, ec] = std::from_chars(value.data(), value.data() + value.size(), result);
  if (ec != std::errc{} || end != value.data() + value.size() || result < (zero ? 0 : 1)) {
    throw core::JsonError("Invalid integer");
  }
  return result;
}

AccountResponse list(std::string_view target, store::Guests& guests,
                     const world::WorldCatalog& catalog, const std::string& viewer) {
  std::int64_t before{};
  std::string status, category, sort = "new";
  bool mine{};
  bool seen_before{}, seen_status{}, seen_category{}, seen_sort{}, seen_mine{};
  const auto separator = target.find('?');
  auto query =
      separator == std::string_view::npos ? std::string_view{} : target.substr(separator + 1);
  while (!query.empty()) {
    const auto end = query.find('&');
    const auto part = query.substr(0, end);
    if (part.starts_with("before=") && !seen_before) {
      before = integer(part.substr(7));
      seen_before = true;
    } else if (part.starts_with("status=") && !seen_status) {
      status = part.substr(7);
      if (!store::valid_suggestion_status(status)) {
        return error(400, "invalid-request");
      }
      seen_status = true;
    } else if (part.starts_with("category=") && !seen_category) {
      category = part.substr(9);
      if (!store::valid_suggestion_category(category)) {
        return error(400, "invalid-request");
      }
      seen_category = true;
    } else if (part.starts_with("sort=") && !seen_sort) {
      sort = part.substr(5);
      if (sort != "new" && sort != "hot") {
        return error(400, "invalid-request");
      }
      seen_sort = true;
    } else if (part == "mine=1" && !seen_mine) {
      mine = true;
      seen_mine = true;
    } else {
      return error(400, "invalid-request");
    }
    query = end == std::string_view::npos ? std::string_view{} : query.substr(end + 1);
  }
  if (mine && viewer.empty()) {
    return error(401, "invalid-token");
  }
  const auto items = guests.suggestions(before, status, category, sort, viewer, mine);
  std::string result = "{\"suggestions\":[";
  const auto count = std::min<std::size_t>(items.size(), 50);
  for (std::size_t i = 0; i < count; ++i) {
    const auto& item = items[i];
    if (i) {
      result += ',';
    }
    result += "{\"id\":" + core::quote_json(std::to_string(item.id)) +
              ",\"username\":" + core::quote_json(item.username) +
              ",\"title\":" + core::quote_json(item.title) +
              ",\"description\":" + core::quote_json(item.description) +
              ",\"category\":" + core::quote_json(item.category) +
              ",\"status\":" + core::quote_json(item.status) +
              ",\"adminNote\":" + core::quote_json(item.admin_note) +
              ",\"mergedInto\":" +
              (item.merged_into ? core::quote_json(std::to_string(*item.merged_into)) : "null") +
              ",\"votes\":" + std::to_string(item.votes) +
              ",\"voted\":" + (item.voted ? "true" : "false") +
              ",\"version\":" + core::quote_json(std::to_string(item.version)) +
              ",\"createdAt\":" + core::quote_json(item.created_at + "Z") +
              ",\"updatedAt\":" + core::quote_json(item.updated_at + "Z") + ",\"reward\":";
    if (item.reward) {
      const auto kind = world::petal_from_client(item.reward->type);
      const auto* petal = kind ? catalog.find_petal(*kind) : nullptr;
      result += "{\"type\":" + std::to_string(item.reward->type) + ",\"name\":" +
                core::quote_json(petal ? petal->name
                                       : "Petal #" + std::to_string(item.reward->type)) +
                ",\"rarity\":" + std::to_string(item.reward->rarity) +
                ",\"count\":1,\"grantedAt\":" +
                core::quote_json(item.reward->granted_at + "Z") + "}";
    } else {
      result += "null";
    }
    result += "}";
  }
  const bool more = sort != "hot" && items.size() > 50;
  return {200, result + "],\"nextBefore\":" +
                   (more ? core::quote_json(std::to_string(items[49].id)) : "null") + "}"};
}
}  // namespace

bool is_suggestion_route(std::string_view target) {
  const auto route = route_path(target);
  return route == "/world/suggestions" || route.starts_with("/world/suggestions/");
}

AccountResponse handle_suggestion_request(std::string_view method, std::string_view target,
                                          std::string_view authorization,
                                          std::string_view content_type, std::string_view body,
                                          store::Guests& guests,
                                          const world::WorldCatalog& catalog,
                                          AccountRateLimiter* limiter) {
  const auto route = route_path(target);
  const bool collection = route == "/world/suggestions";
  const bool identity = route == "/world/suggestions/me";
  constexpr std::string_view prefix = "/world/suggestions/";
  constexpr std::string_view vote_suffix = "/vote";
  constexpr std::string_view reward_suffix = "/reward";
  const bool vote_route =
      route.ends_with(vote_suffix) && route.size() > prefix.size() + vote_suffix.size();
  const bool reward_route =
      route.ends_with(reward_suffix) && route.size() > prefix.size() + reward_suffix.size();
  if (!is_suggestion_route(target)) {
    return error(404, "unknown-route");
  }
  try {
    if (collection && method == "GET") {
      return list(target, guests, catalog, authenticated_account(authorization, guests));
    }
    if ((identity && method != "GET") || (collection && method != "POST") ||
        (vote_route && method != "POST" && method != "DELETE") ||
        (reward_route && method != "POST") ||
        (!identity && !collection && !vote_route && !reward_route && method != "PATCH" &&
         method != "DELETE")) {
      return error(405, "method-not-allowed");
    }
    const auto actor = authenticated_account(authorization, guests);
    if (actor.empty()) {
      return error(401, "invalid-token");
    }
    if (identity) {
      return {200, "{\"username\":" + core::quote_json(guests.name(actor)) +
                       ",\"isAdmin\":" + (guests.is_admin(actor) ? "true" : "false") + "}"};
    }
    if (is_account_banned(actor, guests)) {
      return error(403, "account-banned");
    }
    if (vote_route) {
      const auto id =
          integer(route.substr(prefix.size(), route.size() - prefix.size() - vote_suffix.size()));
      const auto result = guests.vote_suggestion(actor, id, method == "POST");
      if (!result.error.empty()) {
        return error(result.error == "invalid-token"       ? 401
                     : result.error == "unknown-suggestion" ? 404
                     : result.error == "account-required"   ? 403
                                                            : 400,
                     result.error);
      }
      return {200, "{\"voted\":" + std::string(result.voted ? "true" : "false") +
                       ",\"votes\":" + std::to_string(result.votes) + "}"};
    }
    if ((reward_route || (!identity && !collection && !vote_route && !reward_route)) &&
        !guests.is_admin(actor)) {
      return error(403, "admin-required");
    }
    if (auto failure = validate_json_body(body, content_type, 32768)) {
      return *failure;
    }
    const auto input = core::parse_json(body);
    if (collection) {
      const auto& title = input.at("title").as_string();
      const auto& category = input.at("category").as_string();
      const auto& description = input.at("description").as_string();
      if (!valid_submission_text(title, 300, false) ||
          !store::valid_suggestion_category(category) ||
          !valid_submission_text(description, 12000, true)) {
        return error(400, "invalid-suggestion");
      }
      if (limiter && !guests.is_admin(actor) && !limiter->consume(actor)) {
        return error(429, "too-many-requests");
      }
      const auto created = guests.submit_suggestion(actor, title, category, description);
      if (!created.error.empty()) {
        return error(created.error == "invalid-token" ? 401 : 400, created.error);
      }
      return {201, "{\"id\":" + core::quote_json(std::to_string(created.id)) + "}"};
    }
    if (reward_route) {
      const auto id = integer(
          route.substr(prefix.size(), route.size() - prefix.size() - reward_suffix.size()));
      return mutation_result(guests.reward_suggestion(actor, id));
    }
    const auto id = integer(route.substr(prefix.size()));
    const auto version = integer(input.at("version").as_string(), true);
    if (method == "DELETE") {
      return mutation_result(guests.delete_suggestion(actor, id, version));
    }
    std::optional<std::string> status;
    std::optional<std::string> admin_note;
    bool set_merged{};
    std::optional<std::int64_t> merged_into;
    if (const auto* value = input.find("status")) {
      status = value->as_string();
    }
    if (const auto* value = input.find("adminNote")) {
      admin_note = value->as_string();
    }
    if (const auto* value = input.find("mergedInto")) {
      set_merged = true;
      if (!value->is_null()) {
        merged_into = integer(value->as_string());
      }
    }
    return mutation_result(guests.moderate_suggestion(actor, id, version, status, admin_note,
                                                      set_merged, merged_into));
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
}
}  // namespace florr::net
