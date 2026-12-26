#pragma once

#include "core/json.hpp"
#include "store/guests.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace florr::net {

struct AccountResponse {
  unsigned status{};
  std::string body;
};

inline std::string_view route_path(std::string_view target) {
  return target.substr(0, target.find('?'));
}

inline AccountResponse error(unsigned status, std::string_view code) {
  return {status, "{\"error\":" + core::quote_json(code) + "}"};
}

inline std::string authenticated_account(std::string_view authorization, store::Guests& guests) {
  constexpr std::string_view prefix = "Bearer ";
  if (!authorization.starts_with(prefix)) {
    return {};
  }
  std::string token(authorization.substr(prefix.size()));
  return guests.account_for_token(token);
}

inline std::optional<AccountResponse>
validate_json_body(std::string_view body, std::string_view content_type, std::size_t limit) {
  if (body.size() > limit) {
    return error(413, "request-too-large");
  }
  if (content_type != "application/json" && !content_type.starts_with("application/json;")) {
    return error(415, "json-required");
  }
  return std::nullopt;
}

inline AccountResponse mutation_result(const store::AdminResult& result) {
  if (result.committed) {
    return {200, "{\"saved\":true}"};
  }
  const auto& code = result.error;
  if (code == "admin-required") {
    return error(403, code);
  }
  if (code == "unknown-user" || code == "unknown-bug") {
    return error(404, code);
  }
  if (code == "version-conflict" || code == "already-rewarded") {
    return error(409, code);
  }
  return error(400, code);
}

}  // namespace florr::net
