#include "app/session.hpp"
#include "app/world_projection.hpp"
#include "store/guests.hpp"
#include "net/admin_routes.hpp"
#include "wire/identity.hpp"
#include "wire/requests.hpp"
#include "wire/shop.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
using namespace florr;
namespace cc = wire::protocol::client_command;
namespace transport = wire::protocol::transport;
using Bytes = app::Bytes;

void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("world-shop-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() { std::error_code ignored; std::filesystem::remove_all(path, ignored); }
};

Bytes request(std::uint32_t sequence, std::uint32_t command, const Bytes& payload = {}) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  wire::transform_reliable_body(body);
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
}

struct Profile {
  std::int64_t stars{};
  std::optional<wire::ShopOffers> locked_shop;
};

struct Client {
  app::Session session;
  wire::Codec codec;
  std::vector<Bytes> decoded;
  explicit Client(app::Sessions& sessions) : session(sessions) {}
  void consume(const app::Result& result) {
    require(!result.close, "Shop request unexpectedly closed the original protocol connection");
    decoded.clear();
    for (const auto& frame : result.frames) decoded.push_back(codec.decode_server(frame));
  }
  void send(const Bytes& bytes) { consume(session.receive(codec.encode_client(bytes))); }
  void hello(const std::string& account) {
    send(wire::Writer{}.u8(transport::guest_hello).cstring(wire::identity_build).cstring(account)
             .cstring(wire::identity_build).bytes);
  }
  void tick() { consume(session.tick()); }
  bool contains(const Bytes& record) const {
    return std::ranges::any_of(decoded, [&](const auto& frame) {
      return std::search(frame.begin(), frame.end(), record.begin(), record.end()) != frame.end();
    });
  }
  std::optional<Profile> profile(const std::string& account) const {
    const auto id = store::public_account_id(account);
    for (const auto& frame : decoded) {
      if (frame.empty() || frame.front() != transport::server_reliable) continue;
      wire::Reader outer(frame);
      (void)outer.u8();
      (void)outer.varuint();
      const auto bytes = outer.take(outer.remaining());
      Bytes body(bytes.begin(), bytes.end());
      wire::transform_reliable_body(body);
      // The account's public ID occurs only inside its full profile. Start at
      // that unique string to inspect the native fields independently of the
      // preceding reliable command sequence and unrelated bootstrap commands.
      const auto start = std::search(body.begin(), body.end(), id.begin(), id.end());
      if (start == body.end()) continue;
      wire::Reader fields(std::span(body).subspan(static_cast<std::size_t>(start - body.begin())));
      require(fields.cstring() == id, "Projected profile account ID changed");
      (void)fields.cstring();
      (void)fields.cstring();
      require(fields.u8() == 0, "Shop fixture unexpectedly has a ban");
      Profile result;
      result.stars = fields.varint64();
      (void)fields.varint64();
      for (unsigned i = 0; i < wire::protocol::profile::inventory_count; ++i) (void)fields.varuint();
      (void)fields.take(wire::protocol::profile::progress_bytes);
      (void)fields.u8();
      (void)fields.varint64();
      (void)fields.varuint();
      std::uint32_t tag{};
      for (;;) {
        const auto delta = fields.varuint() ^ wire::protocol::tags::xor_mask;
        if (!delta) break;
        tag += delta;
        wire::Reader value(fields.take(fields.varuint()));
        if (tag != wire::protocol::profile::locked_shop) continue;
        if (value.varuint()) {
          result.locked_shop.emplace();
          for (auto& offer : *result.locked_shop) {
            offer.type = value.varuint();
            offer.rarity = value.u8();
            offer.discount = static_cast<std::uint8_t>(value.varuint());
          }
        }
        require(value.empty(), "Locked-shop extension has unexpected trailing data");
      }
      return result;
    }
    return std::nullopt;
  }
};

wire::ShopOffers native_offers(const store::ShopState& shop) {
  require(shop.offers.size() == 10, "Shop session fixture requires ten offers");
  wire::ShopOffers result;
  for (std::size_t i = 0; i < result.size(); ++i) {
    const auto& offer = shop.offers[i];
    result[i] = {offer.type, static_cast<std::uint8_t>(offer.rarity), offer.discount};
  }
  return result;
}

std::int64_t count(store::Guests& guests, const std::string& account, const store::ShopOffer& offer) {
  for (const auto& item : guests.inventory(account))
    if (item.type == offer.type && item.rarity == offer.rarity) return item.count;
  return 0;
}

void online_rotation_and_requests(const std::filesystem::path& path) {
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  auto map = world::GardenMap::load_from_text(R"({"schema":"world.compiled-map/1","mapId":"garden",
      "source":{"sha256":"shop-session"},"grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[512,512],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]})");
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  sqlite3* fixture{};
  require(sqlite3_open(path.string().c_str(), &fixture) == SQLITE_OK, "Cannot open session fixture");
  require(sqlite3_exec(fixture, "UPDATE world_settings SET daily_login_stars=10000 WHERE id=1",
                       nullptr, nullptr, nullptr) == SQLITE_OK,
          "Cannot configure login gift");
  sqlite3_close(fixture);
  require(guests.pickup(account, "mana-orb", 81, 0, 1).committed, "Cannot seed magic eligibility");
  // 144000 is both a twenty-hour boundary and UTC+8 midnight.
  core::ManualWallClock clock(143'999'000);
  world::WorldInstance world(core::WorldInstanceId(601), std::move(map), 1, catalog);
  app::Sessions sessions(guests, &world, "shop-session", nullptr, {}, &clock);
  Client client(sessions);
  client.hello(account);
  auto profile = client.profile(account);
  const auto initial = guests.shop(account, catalog->shop_rules(), 143999);
  require(profile && profile->stars == 10000 && !profile->locked_shop &&
              client.contains(
                  wire::world_shop_delta(app::region_handle, native_offers(initial), 144000)),
          "Hello must grant daily Stars and install the native shop offers and refresh deadline");
  clock.advance(1000);
  client.tick();
  profile = client.profile(account);
  const auto rotated = guests.shop(account, catalog->shop_rules(), 144000);
  require(profile && profile->stars == 20000 && guests.stars(account) == 20000 &&
              rotated.rotation == 2 &&
              client.contains(
                  wire::world_shop_delta(app::region_handle, native_offers(rotated), 216000)),
          "An online UTC+8 rollover must grant one gift and project the twenty-hour shop rotation");
  client.tick();
  require(guests.stars(account) == 20000, "Further publisher ticks must not repeat the login gift");
  client.send(request(1, cc::lock_shop, {1}));
  profile = client.profile(account);
  require(profile && profile->locked_shop == native_offers(rotated) &&
              guests.shop(account, catalog->shop_rules(), 144000).locked,
          "The native lock request must persist and return its offer in the full profile");
  const auto offer = rotated.offers.front();
  const auto price = store::shop_price(offer, catalog->shop_rules());
  const auto owned = count(guests, account, offer);
  const auto payload = wire::Writer{}.varuint(offer.type).u8(static_cast<std::uint8_t>(offer.rarity))
                           .varuint(offer.discount).bytes;
  client.send(request(2, cc::buy_shop_petal, payload));
  profile = client.profile(account);
  require(
      profile && profile->stars == 20000 - price && count(guests, account, offer) == owned + 1 &&
          profile->locked_shop == native_offers(rotated),
      "A native purchase request must charge once, grant inventory and return the authoritative Stars");
  client.send(request(2, cc::buy_shop_petal, payload));
  require(guests.stars(account) == 20000 - price && count(guests, account, offer) == owned + 1,
          "A duplicate reliable purchase sequence must not be charged again");
  client.send(request(3, cc::lock_shop, {0}));
  profile = client.profile(account);
  require(profile && !profile->locked_shop && !guests.shop(account, catalog->shop_rules(), 144000).locked,
          "The native unlock request must clear the profile's locked-shop extension");
  client.send(request(4, cc::buy_shop_petal,
      wire::Writer{}.varuint(offer.type).u8(static_cast<std::uint8_t>(offer.rarity))
          .varuint((offer.discount + 1) % 4).bytes));
  require(guests.stars(account) == 20000 - price && count(guests, account, offer) == owned + 1,
          "An altered discount in a native request cannot spend Stars or grant a petal");
  client.send(request(5, cc::lock_shop, {2}));
  require(!guests.shop(account, catalog->shop_rules(), 144000).locked,
          "A malformed native lock request must not mutate the lock state");
  require(sqlite3_open(path.string().c_str(), &fixture) == SQLITE_OK, "Cannot reopen shop fixture");
  require(sqlite3_exec(fixture, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr) ==
              SQLITE_OK,
          "Cannot promote shop administrator");
  sqlite3_close(fixture);
  const auto settings = guests.world_settings();
  const auto update = net::handle_admin_request(
      "PUT", "/world/admin/settings", "Bearer " + account, "application/json",
      "{\"version\":\"" + std::to_string(settings.version) +
          "\",\"allowGuests\":true,\"baseDropMultiplier\":1,"
          "\"shopRarityCounts\":[0,0,2,8],\"shopRefreshSeconds\":60}",
      guests, sessions, *catalog, [] { return "{}"; });
  require(update.status == 200, "Cannot configure shop through the admin route");
  clock.advance(5000);
  const auto refreshed = net::handle_admin_request("POST", "/world/admin/shop/refresh",
                                                   "Bearer " + account, "application/json", "{}",
                                                   guests, sessions, *catalog, [] { return "{}"; });
  require(refreshed.status == 200, "Cannot immediately refresh shop through the admin route");
  client.tick();
  const auto manual = guests.shop({}, catalog->shop_rules(), 144005);
  require(manual.next_refresh_at == 144065 &&
              client.contains(
                  wire::world_shop_delta(app::region_handle, native_offers(manual), 144065)),
          "Manual refresh must replace cached native offers and restart the client countdown");
  clock.advance(60000);
  client.tick();
  const auto scheduled = guests.shop({}, catalog->shop_rules(), 144065);
  require(scheduled.rotation == manual.rotation + 1 &&
              client.contains(
                  wire::world_shop_delta(app::region_handle, native_offers(scheduled), 144125)),
          "Online sessions must automatically receive the configured next shop rotation");
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    online_rotation_and_requests(temporary.path / "session.sqlite");
    std::cout << "shop session tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "shop session test failed: " << error.what() << '\n';
    return 1;
  }
}
