#include "net/bug_routes.hpp"

#include "core/json.hpp"

#include <algorithm>
#include <charconv>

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

std::int64_t integer(std::string_view value, bool zero = false) {
  std::int64_t result{};
  const auto [end, ec] = std::from_chars(value.data(), value.data() + value.size(), result);
  if (ec != std::errc{} || end != value.data() + value.size() || result < (zero ? 0 : 1)) {
    throw core::JsonError("Invalid integer");
  }
  return result;
}

AccountResponse list(std::string_view target, store::Guests& guests,
                     const world::WorldCatalog& catalog) {
  std::int64_t before{};
  std::string status;
  bool seen_before{}, seen_status{};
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
      if (!store::valid_bug_status(status)) {
        return error(400, "invalid-request");
      }
      seen_status = true;
    } else {
      return error(400, "invalid-request");
    }
    query = end == std::string_view::npos ? std::string_view{} : query.substr(end + 1);
  }
  const auto reports = guests.bug_reports(before, status);
  std::string result = "{\"bugs\":[";
  const auto count = std::min<std::size_t>(reports.size(), 50);
  for (std::size_t i = 0; i < count; ++i) {
    const auto& bug = reports[i];
    if (i) {
      result += ',';
    }
    result += "{\"id\":" + quote(std::to_string(bug.id)) + ",\"username\":" + quote(bug.username) +
              ",\"title\":" + quote(bug.title) + ",\"description\":" + quote(bug.description) +
              ",\"status\":" + quote(bug.status) + ",\"createdAt\":" + quote(bug.created_at + "Z") +
              ",\"updatedAt\":" + quote(bug.updated_at + "Z") +
              ",\"version\":" + quote(std::to_string(bug.version)) +
              ",\"replyCount\":" + std::to_string(bug.reply_count) + ",\"reward\":";
    if (bug.reward) {
      const auto kind = world::petal_from_client(bug.reward->type);
      const auto* petal = kind ? catalog.find_petal(*kind) : nullptr;
      result += "{\"type\":" + std::to_string(bug.reward->type) + ",\"name\":" +
                quote(petal ? petal->name : "Petal #" + std::to_string(bug.reward->type)) +
                ",\"rarity\":" + std::to_string(bug.reward->rarity) +
                ",\"count\":1,\"grantedAt\":" + quote(bug.reward->granted_at + "Z") + "}";
    } else {
      result += "null";
    }
    result += "}";
  }
  return {200, result + "],\"nextBefore\":" +
                   (reports.size() > 50 ? quote(std::to_string(reports[49].id)) : "null") + "}"};
}

AccountResponse replies(std::string_view target, std::int64_t id, store::Guests& guests) {
  std::int64_t before{};
  const auto separator = target.find('?');
  if (separator != std::string_view::npos && separator + 1 < target.size()) {
    const auto query = target.substr(separator + 1);
    if (!query.starts_with("before=")) {
      return error(400, "invalid-request");
    }
    before = integer(query.substr(7));
  }
  const auto page = guests.bug_replies(id, before);
  if (!page) {
    return error(404, "unknown-bug");
  }
  std::string result = "{\"replies\":[";
  const auto count = std::min<std::size_t>(page->replies.size(), 50);
  for (std::size_t i = 0; i < count; ++i) {
    const auto& reply = page->replies[i];
    if (i) {
      result += ',';
    }
    result += "{\"id\":" + quote(std::to_string(reply.id)) +
              ",\"username\":" + quote(reply.username) + ",\"content\":" + quote(reply.content) +
              ",\"createdAt\":" + quote(reply.created_at + "Z") + "}";
  }
  return {200,
          result + "],\"total\":" + std::to_string(page->total) + ",\"nextBefore\":" +
              (page->replies.size() > 50 ? quote(std::to_string(page->replies[49].id)) : "null") +
              "}"};
}
}  // namespace

bool is_bug_route(std::string_view target) {
  const auto route = target.substr(0, target.find('?'));
  return route == "/world/bugs" || route.starts_with("/world/bugs/");
}

AccountResponse handle_bug_request(std::string_view method, std::string_view target,
                                   std::string_view authorization, std::string_view content_type,
                                   std::string_view body, store::Guests& guests,
                                   const world::WorldCatalog& catalog) {
  const auto route = target.substr(0, target.find('?'));
  const bool collection = route == "/world/bugs";
  const bool identity = route == "/world/bugs/me";
  constexpr std::string_view prefix = "/world/bugs/";
  constexpr std::string_view suffix = "/replies";
  const bool reply_route = route.ends_with(suffix) && route.size() > prefix.size() + suffix.size();
  constexpr std::string_view reward_suffix = "/reward";
  const bool reward_route =
      route.ends_with(reward_suffix) && route.size() > prefix.size() + reward_suffix.size();
  if (!is_bug_route(target)) {
    return error(404, "unknown-route");
  }
  try {
    if (collection && method == "GET") {
      return list(target, guests, catalog);
    }
    if (reply_route && method == "GET") {
      return replies(
          target,
          integer(route.substr(prefix.size(), route.size() - prefix.size() - suffix.size())),
          guests);
    }
    if ((identity && method != "GET") || (collection && method != "POST") ||
        (reply_route && method != "POST") || (reward_route && method != "POST") ||
        (!identity && !collection && !reply_route && !reward_route && method != "PATCH" &&
         method != "DELETE")) {
      return error(405, "method-not-allowed");
    }
    if (!authorization.starts_with("Bearer ")) {
      return error(401, "invalid-token");
    }
    const std::string actor(authorization.substr(7));
    if (!guests.has_account(actor)) {
      return error(401, "invalid-token");
    }
    if (identity) {
      return {200, "{\"username\":" + quote(guests.name(actor)) +
                       ",\"isAdmin\":" + (guests.is_admin(actor) ? "true" : "false") + "}"};
    }
    if (!collection && !reply_route && !guests.is_admin(actor)) {
      return error(403, "admin-required");
    }
    if (body.size() > 32768) {
      return error(413, "request-too-large");
    }
    if (content_type != "application/json" && !content_type.starts_with("application/json;")) {
      return error(415, "json-required");
    }
    const auto input = core::parse_json(body);
    if (collection) {
      const auto report = guests.report_bug(actor, input.at("title").as_string(),
                                            input.at("description").as_string());
      if (!report.error.empty()) {
        return error(report.error == "invalid-token" ? 401 : 400, report.error);
      }
      return {201, "{\"id\":" + quote(std::to_string(report.id)) + "}"};
    }
    if (reply_route) {
      const auto id =
          integer(route.substr(prefix.size(), route.size() - prefix.size() - suffix.size()));
      const auto reply = guests.reply_to_bug(actor, id, input.at("content").as_string());
      if (!reply.error.empty()) {
        return error(reply.error == "invalid-token" ? 401
                     : reply.error == "unknown-bug" ? 404
                                                    : 400,
                     reply.error);
      }
      return {201, "{\"id\":" + quote(std::to_string(reply.id)) + "}"};
    }
    if (reward_route) {
      const auto id =
          integer(route.substr(prefix.size(), route.size() - prefix.size() - reward_suffix.size()));
      const auto result = guests.reward_bug(actor, id);
      if (result.committed) {
        return {200, "{\"saved\":true}"};
      }
      return error(result.error == "admin-required"     ? 403
                   : result.error == "unknown-bug"      ? 404
                   : result.error == "already-rewarded" ? 409
                                                        : 400,
                   result.error);
    }
    const auto id = integer(route.substr(std::string_view("/world/bugs/").size()));
    const auto version = integer(input.at("version").as_string(), true);
    const auto result = guests.moderate_bug(
        actor, id, version,
        method == "PATCH" ? std::optional(input.at("status").as_string()) : std::nullopt);
    if (result.committed) {
      return {200, "{\"saved\":true}"};
    }
    return error(result.error == "admin-required"     ? 403
                 : result.error == "unknown-bug"      ? 404
                 : result.error == "version-conflict" ? 409
                                                      : 400,
                 result.error);
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
}
}  // namespace florr::net
