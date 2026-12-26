#include "app/session.hpp"
#include "app/world_router.hpp"
#include "core/overload.hpp"
#include "wire/localized_chat.hpp"

namespace florr::app {
namespace {
// Colors/<rarity> in 52618cae/embedded/i18n/base.txt, indexed by client rarity.
constexpr std::array<wire::ChatColor, world::rarity_count> rarity_colors{{
    {0x7e, 0xef, 0x6d}, {0xff, 0xe6, 0x5d}, {0x4d, 0x52, 0xe3}, {0x86, 0x1f, 0xde},
    {0xde, 0x1f, 0x1f}, {0x1f, 0xdb, 0xde}, {0xff, 0x2b, 0x75}, {0x2b, 0xff, 0xa3},
    {0xee, 0xee, 0xee}, {0x55, 0x55, 0x55},
}};
constexpr wire::ChatColor damage_color{0x66, 0x66, 0xff};
constexpr std::uint32_t spawn_notice_level = 75;

wire::ChatMob chat_mob(world::AnnouncedMob mob) {
  return {world::client_mob(mob.mob), world::client_rarity(mob.rarity)};
}
}  // namespace

void Sessions::announce_craft(const LogicalSession& player, std::uint32_t type, int rarity,
                              std::uint32_t produced) {
  const auto tier = world::rarity_from_client(rarity);
  if (!tier || !produced) return;
  if (*tier >= world::Rarity::super) {
    if (router_) {
      for (const auto& [route, instance] : router_->worlds()) instance->announce_super_craft();
    } else {
      world_->announce_super_craft();
    }
  } else if (type != world::client_petal(world::Petal::square) || *tier < world::Rarity::rare) {
    return;
  }
  const wire::ChatPetal petal{type, world::client_rarity(*tier)};
  const std::array<wire::ChatArgument, 2> arguments{petal, player.name};
  const bool named = !player.name.empty();
  const auto key = named ? "Chat/PetalCraftedNamed" : "Chat/PetalCraftedUnnamed";
  const auto notice = wire::localized_notice(key, std::span(arguments).first(named ? 2 : 1),
                                             rarity_colors[petal.rarity]);
  if (*tier == world::Rarity::super) {
    for (const auto& [identity, weak] : by_identity_) {
      (void)identity;
      if (auto state = weak.lock();
          state && !state->connections.empty() && state->social_settings.super_craft_chat) {
        queue_social(*state, notice, produced);
      }
    }
    return;
  }
  broadcast_chat(notice, produced);
}

void Sessions::publish_announcements(world::WorldInstance& instance) {
  const auto spawn = [&](world::AnnouncedMob announced, std::string_view special) {
    const auto mob = chat_mob(announced);
    const std::array<wire::ChatArgument, 2> arguments{mob, special};
    const auto color = rarity_colors[mob.rarity];
    const auto here = wire::localized_notice("Chat/MobSpawnedHere", arguments, color);
    const auto elsewhere = wire::localized_notice("Chat/MobSpawnedSomewhere", arguments, color);
    for (const auto& [identity, weak] : by_identity_) {
      const auto recipient = weak.lock();
      if (!recipient || recipient->connections.empty()) continue;
      const auto* location = social_world(*recipient);
      if (!location || location->player_level(recipient->account) < spawn_notice_level) continue;
      queue_social(*recipient, location == &instance ? here : elsewhere);
    }
  };
  const auto player_for = [&](core::AccountId account) -> std::shared_ptr<LogicalSession> {
    const auto known = known_accounts_.find(account);
    return known == known_accounts_.end() ? nullptr : present(known->second);
  };
  const auto notify_player = [&](core::AccountId target, core::AccountId source,
                                 std::string_view key, const char* fallback) {
    const auto recipient = player_for(target);
    if (!recipient) return;
    const auto actor = player_for(source);
    queue_social(*recipient, wire::localized_notice(
        key, {actor && !actor->name.empty() ? actor->name : fallback}));
  };
  const auto project = core::Overload{
    [&](const world::MobSpawnAnnouncement& event) { spawn(event.mob, ""); },
    [&](const world::MobSacrificeAnnouncement& event) { spawn(event.mob, "sacrifice"); },
    [&](const world::MobDefeatAnnouncement& event) {
      const auto actor = known_accounts_.find(event.top_contributor);
      const auto mob = chat_mob(event.mob);
      // Highest individual damage wins attribution. Loot can go to several other squads.
      std::vector<std::string> names;
      const auto add_name = [&](const std::string& identity) {
        const auto player = present(identity);
        auto name = player ? player->name : guests_.name(identity);
        if (!name.empty()) names.push_back(std::move(name));
      };
      if (actor != known_accounts_.end()) {
        add_name(actor->second);
        const auto membership = squad_members_.find(actor->second);
        if (membership != squad_members_.end()) {
          const auto& squad = squads_.at(membership->second);
          if (squad.scope == squad_scope(&instance)) {
            for (const auto& member : squad.members) {
              if (member != actor->second) add_name(member);
            }
          }
        }
      }
      std::vector<wire::ChatArgument> arguments{mob, static_cast<std::int32_t>(names.size())};
      for (const auto& name : names) arguments.emplace_back(name);
      broadcast_chat(wire::localized_notice("Chat/MobDefeated", arguments, rarity_colors[mob.rarity]));
    },
    [&](const world::MobDamageAnnouncement& event) {
      if (const auto recipient = player_for(event.contributor)) {
        const std::array<wire::ChatArgument, 2> arguments{event.damage, chat_mob(event.mob)};
        queue_social(*recipient, wire::localized_notice("Chat/DamageDone/Self", arguments, damage_color));
      }
    },
    [&](const world::PlayerRevivedAnnouncement& event) {
      notify_player(event.player, event.rescuer, "Chat/Revived",
                    event.rescuer_mob == world::Mob::titan ? "Titan" : "Guest");
    },
    [&](const world::PlayerMarkedAnnouncement& event) {
      notify_player(event.player, event.marker, "Chat/Marked", "Guest");
    },
    [&](const world::PetalFoundAnnouncement& event) {
      const wire::ChatPetal petal{world::client_petal(event.petal),
                                  world::client_rarity(event.rarity)};
      std::string finder_name;
      if (const auto actor = player_for(event.finder)) {
        finder_name = actor->name;
      } else if (const auto known = known_accounts_.find(event.finder);
                 known != known_accounts_.end()) {
        finder_name = guests_.name(known->second);
      }
      const bool named = !finder_name.empty();
      const std::array<wire::ChatArgument, 2> arguments{petal, finder_name};
      const auto key = named ? "Chat/PetalFoundNamed" : "Chat/PetalFoundUnnamed";
      broadcast_chat(wire::localized_notice(key, std::span(arguments).first(named ? 2 : 1),
                                            rarity_colors[petal.rarity]));
    },
  };
  for (const auto& event : instance.take_chat_events()) {
    std::visit(project, event);
  }
}

}  // namespace florr::app
