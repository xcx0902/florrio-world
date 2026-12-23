#pragma once

#include "net/http.hpp"

namespace florr::app { class Sessions; }

namespace florr::net {
AccountResponse handle_rift_reward_request(std::string_view method, std::string_view path,
                                           std::string_view authorization,
                                           std::string_view content_type, std::string_view body,
                                           store::Guests& guests, app::Sessions& sessions,
                                           std::string_view trusted_public_keys);
}
