#pragma once

#include "core/clock.hpp"
#include "core/json.hpp"
#include "store/guests.hpp"

#include <algorithm>
#include <chrono>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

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

inline double current_unix_seconds() {
  const core::SystemWallClock clock;
  return static_cast<double>(clock.unix_milliseconds()) / 1000.0;
}

inline std::string authenticated_account(std::string_view authorization, store::Guests& guests) {
  constexpr std::string_view prefix = "Bearer ";
  if (!authorization.starts_with(prefix)) {
    return {};
  }
  std::string token(authorization.substr(prefix.size()));
  return guests.account_for_token(token);
}

inline bool is_account_banned(const std::string& account, const store::Guests& guests,
                              double now = -1.0) {
  if (account.empty()) {
    return false;
  }
  return guests.ban_until(account, now >= 0.0 ? now : current_unix_seconds()).has_value();
}

class AccountRateLimiter {
 public:
  using Clock = std::chrono::steady_clock;

  AccountRateLimiter(double capacity, double refill_per_second,
                     std::size_t max_entries = 16384)
      : capacity_(capacity), refill_per_second_(refill_per_second), max_entries_(max_entries) {}

  bool consume(const std::string& account, Clock::time_point now = Clock::now());

 private:
  struct Bucket {
    double tokens{};
    Clock::time_point updated{};
  };

  void prune(Clock::time_point now);

  double capacity_;
  double refill_per_second_;
  std::size_t max_entries_;
  std::mutex mutex_;
  std::unordered_map<std::string, Bucket> entries_;
  Clock::time_point next_prune_{};
};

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
  if (code == "unknown-user" || code == "unknown-bug" || code == "unknown-suggestion") {
    return error(404, code);
  }
  if (code == "version-conflict" || code == "already-rewarded") {
    return error(409, code);
  }
  return error(400, code);
}

}  // namespace florr::net
