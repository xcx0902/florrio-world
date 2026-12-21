#pragma once

#include "app/session.hpp"
#include "wire/identity.hpp"
#include "wire/player_settings.hpp"

namespace florr::app {

core::AccountId account_from_token(std::string_view token);
world::Loadout world_loadout(const wire::Equipment& equipment);
wire::GuestProfile stored_profile(store::Guests& guests, const LogicalSession& state,
                                  const world::WorldCatalog& catalog, const WorldRouter* router, double now = -1,
                                  std::uint64_t* read_version = nullptr);
wire::PlayerSettings stored_settings(store::Guests& guests, const LogicalSession& state);
void enqueue_progression(const LogicalSession& state, store::Guests& guests);

}  // namespace florr::app
