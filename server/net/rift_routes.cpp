#include "net/rift_routes.hpp"

#include "app/session.hpp"
#include "auth/rift_reward.hpp"

namespace florr::net {
AccountResponse handle_rift_reward_request(std::string_view method, std::string_view path,
                                           std::string_view authorization,
                                           std::string_view content_type, std::string_view body,
                                           store::Guests& guests, app::Sessions& sessions,
                                           std::string_view trusted_public_keys) {
  constexpr std::string_view bearer = "Bearer ";
  if (!authorization.starts_with(bearer)) return error(401, "invalid-token");
  const std::string token(authorization.substr(bearer.size()));
  if (token.size() != 64 || token.find_first_not_of("0123456789abcdef") != std::string::npos)
    return error(401, "invalid-token");
  if (guests.transient()) {
    if (path == "/world/rift/reward" && method == "GET") {
      const auto receipt = sessions.rift_receipt(token);
      return receipt.empty() ? AccountResponse{204, {}}
                             : AccountResponse{200, "{\"receipt\":" + core::quote_json(receipt) + "}"};
    }
    if (path == "/world/rift/reward/ack" && method == "POST") {
      return sessions.acknowledge_rift_receipt(token) ? AccountResponse{204, {}}
                                                     : error(404, "reward-unavailable");
    }
    return error(404, "unknown-route");
  }
  if (path != "/world/rift/redeem") return error(404, "unknown-route");
  if (method != "POST") return error(405, "method-not-allowed");
  const auto account = guests.account_for_token(token);
  if (account.empty()) {
    return error(401, "invalid-token");
  }
  if (auto failure = validate_json_body(body, content_type, 1024)) return *failure;
  core::JsonValue input;
  try { input = core::parse_json(body); }
  catch (const core::JsonError&) { return error(400, "invalid-request"); }
  const auto* receipt = input.is_object() ? input.find("receipt") : nullptr;
  if (!receipt || !receipt->is_string()) return error(400, "invalid-request");
  const auto reward = auth::RiftRewardSigner::verify(receipt->as_string(), trusted_public_keys);
  if (!reward) return error(403, "untrusted-rift-reward");
  if (!reward->valid_at(static_cast<std::int64_t>(sessions.unix_seconds() * 1000)))
    return error(403, "expired-rift-reward");
  const auto result = guests.redeem_rift_reward(account, reward->id, reward->type, reward->rarity,
                                                sessions.unix_seconds());
  if (!result.committed) return error(409, result.error);
  sessions.refresh_admin_profile(account);
  if (reward->type == 118) sessions.invalidate_forge_projection();
  if (!result.displaced_account.empty())
    sessions.refresh_admin_profile(result.displaced_account);
  return {200, std::string("{\"redeemed\":true,\"replayed\":") +
                   (result.replayed ? "true" : "false") + "}"};
}
}
