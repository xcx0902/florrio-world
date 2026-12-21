#include "app/session.hpp"
#include "app/world_router.hpp"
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
  broadcast_chat(wire::localized_notice(key, std::span(arguments).first(named ? 2 : 1),
                                         rarity_colors[petal.rarity]), produced);
}

void Sessions::publish_announcements(world::WorldInstance& instance) {
  using Kind = world::ChatEvent::Kind;
  for (const auto& event : instance.take_chat_events()) {
    const auto actor = known_accounts_.find(event.actor);
    const wire::ChatMob mob{world::client_mob(event.mob), world::client_rarity(event.rarity)};
    if (event.kind == Kind::spawned || event.kind == Kind::summoned) {
      const std::string_view special = event.kind == Kind::summoned ? "sacrifice" : "";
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
      continue;
    }
    if (event.kind == Kind::defeated) {
      // Highest individual damage wins attribution. Loot can go to several other squads.
      std::vector<std::string> names;
      const auto add_name = [&](const std::string& identity) {
        const auto player = online(identity);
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
      continue;
    }
    const auto target = known_accounts_.find(event.target);
    if (target == known_accounts_.end()) continue;
    const auto recipient = online(target->second);
    if (!recipient) continue;
    if (event.kind == Kind::damage_done) {
      const std::array<wire::ChatArgument, 2> arguments{event.damage, mob};
      queue_social(*recipient, wire::localized_notice("Chat/DamageDone/Self", arguments, damage_color));
      continue;
    }
    const auto source = actor != known_accounts_.end() ? online(actor->second) : nullptr;
    const auto name = source && !source->name.empty() ? source->name
                      : event.mob == world::Mob::titan ? "Titan" : "Guest";
    queue_social(*recipient, wire::localized_notice(
        event.kind == Kind::revived ? "Chat/Revived" : "Chat/Marked", {name}));
  }
}

}  // namespace florr::app
