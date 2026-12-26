#include "app/session.hpp"
#include "test_world.hpp"
#include "app/world_projection.hpp"
#include "core/hash.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"
#include "wire/player_settings.hpp"
#include "wire/requests.hpp"
#include "shop_reader.hpp"
#include <sqlite3.h>

#include <chrono>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>

namespace wire = florr::wire;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
using Bytes = florr::app::Bytes;
namespace {
constexpr std::uint32_t unknown_client_command = 0x7fff;
void require(bool value, const char* message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}
template <class F>
void rejects(F&& action, const char* message) {
  bool failed{};
  try {
    action();
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed, message);
}
struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-session-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};
Bytes hello(std::string_view token = "", std::string_view build = wire::identity_build) {
  return wire::Writer{}
      .u8(transport::guest_hello)
      .cstring(build)
      .cstring(token)
      .cstring(build)
      .bytes;
}
struct Request {
  std::uint32_t sequence, command;
  Bytes payload;
};
Bytes batch(std::uint32_t epoch, std::initializer_list<Request> requests) {
  wire::Writer body;
  for (const auto& request : requests) {
    body.varuint(request.sequence).varuint(request.command).append(request.payload);
  }
  for (std::size_t i = 0; i < body.bytes.size(); ++i) {
    body.bytes[i] ^= wire::reliable_payload_key[i & 255];
  }
  return wire::Writer{}.u8(transport::client_reliable).varuint(epoch).append(body.bytes).bytes;
}
struct Client {
  florr::app::Session session;
  wire::Codec codec;
  std::string connection_token;
  explicit Client(florr::app::Sessions& sessions) : session(sessions) {}
  florr::app::Result send(const Bytes& frame) {
    return session.receive(codec.encode_client(frame));
  }
  std::vector<Bytes> consume(const florr::app::Result& result) {
    std::vector<Bytes> logical;
    for (const auto& frame : result.frames) {
      logical.push_back(codec.decode_server(frame));
    }
    return logical;
  }
  std::string identify(std::string_view token = "") {
    const auto result = send(hello(token));
    require(!result.close && result.frames.size() == 3,
            "Identification did not return profile and baseline");
    const auto logical = consume(result);
    wire::Reader envelope(logical[0]);
    require(envelope.u8() == transport::server_reliable && envelope.varuint() == 0,
            "Unexpected reliable identity envelope");
    auto ciphertext = envelope.take(envelope.remaining());
    Bytes plaintext(ciphertext.begin(), ciphertext.end());
    for (std::size_t i = 0; i < plaintext.size(); ++i) {
      plaintext[i] ^= wire::reliable_payload_key[i & 255];
    }
    wire::Reader commands(plaintext);
    require(commands.varuint() == 1 && commands.varuint() == server_command::identity,
            "Identity command missing");
    const auto identity = commands.cstring(128);
    wire::Reader initial(logical[1]);
    require(initial.u8() == transport::world_snapshot && initial.varuint() == 0 &&
                initial.varuint() == 1 && initial.varuint() == 0,
            "Unexpected initial world baseline/ACK");
    wire::Reader connection(logical[2]);
    require(connection.u8() == transport::connection_token, "Connection resume token missing");
    connection_token = connection.cstring(128);
    require(connection_token.size() == 64 && connection_token != identity && connection.empty(),
            "Connection token must be a separate bounded credential");
    return identity;
  }
  std::uint32_t tick_ack() {
    const auto logical = consume(session.tick());
    const Bytes* world{};
    for (const auto& frame : logical) {
      if (frame.front() == transport::world_snapshot) {
        require(!world, "Ordinary tick emitted more than one world snapshot");
        world = &frame;
      }
    }
    require(world, "Identified connection must publish a tick");
    wire::Reader snapshot(*world);
    require(snapshot.u8() == transport::world_snapshot && snapshot.varuint() == 0 &&
                snapshot.varuint() > 1,
            "Tick changed epoch or did not advance");
    return snapshot.varuint();
  }
};
void password_reset_sessions(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto worker = guests.open_account_store();
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world);
  const auto token = guests.register_account("ResetPetal", "old-password").token;
  Client older(sessions), active(sessions), pool(sessions), unrelated(sessions);
  older.identify(token);
  active.identify(token);
  const auto account = active.session.account();
  unrelated.identify();
  pool.consume(
      pool.send(wire::Writer{}.u8(transport::resume_hello).cstring(active.connection_token).bytes));
  const auto reset = worker->reset_password(token, "new-password");
  require(reset.success && reset.token != token && older.session.publishes() &&
              active.session.publishes() && pool.session.publishes(),
          "Reset must schedule every old physical socket for disconnection");
  require(older.session.tick().close && active.session.tick().close &&
              pool.send(batch(0, {{1, client_command::ready, {1}}})).close &&
              !unrelated.session.tick().close,
          "Revoked documents and pooled sockets must close without affecting other accounts");
  Client resume(sessions);
  require(
      resume.send(wire::Writer{}.u8(transport::resume_hello).cstring(active.connection_token).bytes)
          .close,
      "A connection token must not resume a revoked login");
  Client fresh(sessions);
  require(fresh.identify(reset.token) == reset.token && fresh.session.account() == account,
          "Native identity must persist the new bearer while keeping the same account");
  Client stale(sessions);
  require(stale.identify(token) != token && stale.session.account() != account,
          "Old login tokens must not restore or take over the reset account");
  const auto second = worker->reset_password(reset.token, "next-password");
  require(second.success && fresh.session.tick().close,
          "Sessions authenticated after a reset must be revoked by the next reset too");
}
void request_boundaries() {
  // Craft-All's five real Air selections; counts are not rounded to groups of five.
  for (const auto selected : {25u, 56u, 36u, 23u, 14u, 137u}) {
    const auto craft = wire::Writer{}.varuint(selected).varuint(200).varuint(48).u8(2).bytes;
    const auto parsed = wire::parse_client_requests(
        batch(0, {{1, client_command::craft, craft}, {2, client_command::ready, {1}}}));
    require(parsed.records.size() == 2 && !parsed.opaque_tail &&
                parsed.records[0].payload == craft && parsed.records[1].payload == Bytes{1},
            "Batch counts must retain varuint boundaries before the following request");
    for (std::size_t bytes = 0; bytes < craft.size(); ++bytes) {
      const Bytes truncated(craft.begin(), craft.begin() + bytes);
      rejects(
          [&] {
            (void)wire::parse_client_requests(batch(0, {{1, client_command::craft, truncated}}));
          },
          "Truncated batch craft accepted");
    }
  }
  const auto talents =
      wire::parse_client_requests(batch(0, {{1, client_command::buy_talent, {32}},
                                            {2, client_command::refund_talent, {32}},
                                            {3, client_command::reset_talents, {}},
                                            {4, client_command::initialize, {}}}));
  require(talents.records.size() == 4 && !talents.opaque_tail &&
              talents.records[1].payload == Bytes{32} && talents.records[2].payload.empty(),
          "Talent activation, refund and reset must preserve following request boundaries");
  const Bytes settings{4, 19, 1, 1, 1};
  const auto preferences =
      wire::parse_client_requests(batch(0, {{1, client_command::select_map, {128, 1}},
                                            {2, client_command::settings, settings},
                                            {3, client_command::ready, {1}}}));
  require(preferences.records.size() == 3 && !preferences.opaque_tail &&
              preferences.records[0].payload == Bytes({128, 1}) &&
              preferences.records[1].payload == settings && preferences.max_complete_sequence() == 3,
          "Map selectors or saved settings blocked the following Ready request");
  rejects(
      [&] {
        (void)wire::parse_client_requests(batch(0, {{1, client_command::select_map, {128}}}));
      },
      "Truncated home-map selector accepted");
  rejects(
      [&] { (void)wire::parse_client_requests(batch(0, {{1, client_command::settings, {3, 1}}})); },
      "Truncated saved settings blob accepted");
  rejects(
      [&] { (void)wire::parse_client_requests(batch(0, {{1, client_command::buy_talent, {}}})); },
      "Truncated talent activation accepted");
  rejects(
      [&] {
        (void)wire::parse_client_requests(batch(0, {{1, client_command::refund_talent, {128}}}));
      },
      "Truncated varuint talent refund accepted");
  const auto wide_talent =
      wire::parse_client_requests(batch(0, {{1, client_command::buy_talent, {128, 1}},
                                            {2, client_command::refund_talent, {255, 1}},
                                            {3, client_command::initialize, {}}}));
  require(wide_talent.records.size() == 3 && !wide_talent.opaque_tail &&
              wide_talent.records[0].payload == Bytes({128, 1}) &&
              wide_talent.records[1].payload == Bytes({255, 1}),
          "Talent IDs must consume a varuint rather than one byte");
  const auto metadata = wire::Writer{}.u8(0).cstring("browser").cstring("").cstring("en-US").bytes;
  const Bytes blob{1, 2, 3};
  const auto telemetry =
      wire::Writer{}.varuint(3).append(blob).u8(1).varuint(65535).u32(0).u32(0).bytes;
  const auto frame = batch(0, {{1, client_command::initialize, {}},
                               {2, client_command::client_environment, metadata},
                               {3, client_command::fingerprint, telemetry}});
  const auto parsed = wire::parse_client_requests(frame);
  require(parsed.records.size() == 3 && parsed.max_complete_sequence() == 3 && !parsed.opaque_tail,
          "Current startup requests were not parsed completely");
  require(parsed.records[1].payload == metadata && parsed.records[2].payload == telemetry,
          "Known opaque telemetry fields were not retained exactly");
  const auto ready = Bytes{1};
  const auto aim = wire::Writer{}.u8(4).f32(-1.5707964f).f32(11.0f).u8(255).f32(1.0f).bytes;
  for (const auto buttons : {4u, 132u, 0x10000004u, 0xffffffffu}) {
    const auto input =
        wire::Writer{}.varuint(buttons).f32(-1.5707964f).f32(11.0f).u8(255).f32(1.0f).bytes;
    const auto parsed_input =
        wire::parse_client_requests(batch(0, {{1, client_command::input, input},
                                              {2, client_command::ready, {1}},
                                              {3, client_command::input, aim}}));
    require(parsed_input.records.size() == 3 && !parsed_input.opaque_tail &&
                parsed_input.records[0].payload == input &&
                parsed_input.records[1].payload == Bytes{1} &&
                parsed_input.records[2].payload == aim && parsed_input.max_complete_sequence() == 3,
            "Input button varuint changed the following Ready/input boundary");
    for (std::size_t size = 0; size < input.size(); ++size) {
      const Bytes truncated(input.begin(), input.begin() + size);
      rejects(
          [&] {
            (void)wire::parse_client_requests(batch(0, {{1, client_command::input, truncated}}));
          },
          "Truncated native input accepted");
    }
  }
  // Native idle rendering emits renderer state with an i32 then a u8.
  const Bytes renderer_state{0x03, 0x80, 0x00, 0x00, 0x02};
  const auto idled = wire::parse_client_requests(batch(
      0, {{1, client_command::renderer_state, renderer_state}, {2, client_command::input, aim}}));
  require(idled.records.size() == 2 && !idled.opaque_tail &&
              idled.records[0].payload == renderer_state &&
              idled.records[1].payload == aim &&
              idled.max_complete_sequence() == 2,
          "Periodic renderer state blocked the following reliable input");
  for (std::size_t bytes = 0; bytes < renderer_state.size(); ++bytes) {
    const Bytes truncated(renderer_state.begin(), renderer_state.begin() + bytes);
    rejects(
        [&] {
          wire::parse_client_requests(batch(0, {{1, client_command::renderer_state, truncated}}));
        },
        "Truncated renderer state accepted");
  }
  const auto gameplay = batch(0, {{1, client_command::initialize, {}},
                                  {2, client_command::ready, ready},
                                  {3, client_command::input, aim}});
  const auto parsed_gameplay = wire::parse_client_requests(gameplay);
  require(parsed_gameplay.records.size() == 3 && !parsed_gameplay.opaque_tail &&
              parsed_gameplay.max_complete_sequence() == 3 &&
              parsed_gameplay.records[1].payload == ready &&
              parsed_gameplay.records[2].payload == aim,
          "Ready/aim request boundaries were not retained exactly");
  const auto activation = Bytes{0, 1, 0, 5, 0};
  const auto activated = wire::parse_client_requests(
      batch(0, {{1, client_command::swap_equipment, activation}, {2, client_command::input, aim}}));
  require(activated.records.size() == 2 && !activated.opaque_tail &&
              activated.records[0].payload == activation &&
              activated.max_complete_sequence() == 2,
          "Petal-slot activation blocked the following reliable input");
  for (std::size_t bytes = 0; bytes < activation.size(); ++bytes) {
    const Bytes truncated(activation.begin(), activation.begin() + bytes);
    rejects(
        [&] {
          wire::parse_client_requests(batch(0, {{1, client_command::swap_equipment, truncated}}));
        },
        "Truncated petal-slot activation accepted");
  }
  const auto chat = wire::Writer{}.cstring("hello").varuint(3).cstring("target").bytes;
  const auto chatted = wire::parse_client_requests(
      batch(0, {{1, client_command::chat, chat}, {2, client_command::input, aim}}));
  require(chatted.records.size() == 2 && !chatted.opaque_tail &&
              chatted.records[0].payload == chat &&
              chatted.records[1].payload == aim &&
              chatted.max_complete_sequence() == 2,
          "Chat submission blocked the following reliable input");
  for (std::size_t missing = 1; missing <= chat.size(); ++missing) {
    auto truncated = chat;
    truncated.resize(truncated.size() - missing);
    rejects([&] { wire::parse_client_requests(batch(0, {{1, client_command::chat, truncated}})); },
            "Truncated chat submission accepted");
  }
  const auto nickname = wire::Writer{}.cstring("Tester").bytes;
  const auto named = wire::parse_client_requests(
      batch(0, {{1, client_command::nickname, nickname}, {2, client_command::ready, {1}}}));
  require(named.records.size() == 2 && !named.opaque_tail &&
              named.records[0].payload == nickname && named.records[1].payload == Bytes{1} &&
              named.max_complete_sequence() == 2,
          "Nickname submission blocked the following Ready request");
  for (std::size_t missing = 1; missing <= nickname.size(); ++missing) {
    auto truncated = nickname;
    truncated.resize(truncated.size() - missing);
    rejects(
        [&] { wire::parse_client_requests(batch(0, {{1, client_command::nickname, truncated}})); },
        "Truncated nickname submission accepted");
  }
  // Original f1938 emits 53 periodically, even during ordinary movement.
  // A later input/Abandon must remain parseable and cumulatively acknowledgeable.
  const Bytes scale{0x01, 0x00, 0x80, 0x3f};
  const auto periodic =
      wire::parse_client_requests(batch(0, {{1, client_command::renderer_scale, scale},
                                            {2, client_command::input, aim},
                                            {3, client_command::exit_status, {2}},
                                            {4, client_command::leave_run, {}}}));
  require(periodic.records.size() == 4 && !periodic.opaque_tail &&
              periodic.records[0].payload == scale && periodic.records[2].payload == Bytes{2} &&
              periodic.max_complete_sequence() == 4,
          "Periodic renderer telemetry blocked input or Abandon");
  rejects([&] { wire::parse_client_requests(batch(0, {{1, client_command::exit_status, {}}})); },
          "Truncated exit telemetry accepted");
  for (std::size_t bytes = 0; bytes < scale.size(); ++bytes) {
    const Bytes truncated(scale.begin(), scale.begin() + bytes);
    rejects(
        [&] {
          wire::parse_client_requests(batch(0, {{1, client_command::renderer_scale, truncated}}));
        },
        "Truncated renderer telemetry accepted");
  }
  for (std::size_t missing = 1; missing <= 14; ++missing) {
    auto truncated = gameplay;
    truncated.resize(truncated.size() - missing);
    rejects([&] { wire::parse_client_requests(truncated); },
            "Truncated Ready/aim request accepted");
  }
  const auto loaded_name = wire::Writer{}.cstring("garden").bytes;
  const auto native_additions =
      wire::parse_client_requests(batch(0, {{1, client_command::passkey_challenge, {}},
                                            {2, client_command::world_loaded, loaded_name},
                                            {3, client_command::ready, {1}}}));
  require(native_additions.records.size() == 3 && !native_additions.opaque_tail &&
              native_additions.records[0].payload.empty() &&
              native_additions.records[1].payload == loaded_name &&
              native_additions.max_complete_sequence() == 3,
          "Native challenge or world-load messages blocked the following Ready request");
  auto unterminated_name = loaded_name;
  unterminated_name.pop_back();
  rejects(
      [&] {
        (void)wire::parse_client_requests(
            batch(0, {{1, client_command::world_loaded, unterminated_name}}));
      },
      "Unterminated native world-load string accepted");
  const auto unknown = wire::parse_client_requests(
      batch(0, {{1, client_command::initialize, {}}, {2, unknown_client_command, {17, 18, 19}}}));
  require(unknown.records.size() == 1 && unknown.opaque_tail &&
              unknown.opaque_tail->sequence == 2 &&
              unknown.opaque_tail->command == unknown_client_command &&
              unknown.opaque_tail->bytes == Bytes({17, 18, 19}),
          "Unknown command boundary was guessed instead of preserving the tail");
  for (std::size_t missing = 1; missing <= 8; ++missing) {
    auto truncated = batch(0, {{1, client_command::fingerprint, telemetry}});
    truncated.resize(truncated.size() - missing);
    rejects([&] { wire::parse_client_requests(truncated); },
            "Truncated telemetry timestamp accepted");
  }
  rejects([] { wire::parse_client_ack(Bytes{4, 0, 1, 2}); }, "Receipt trailing bytes accepted");
  rejects([] { wire::parse_resume_hello(Bytes{49, 0}); }, "Empty resume token accepted");
}
std::string reliable_nickname(const Bytes& logical) {
  wire::Reader envelope(logical);
  require(envelope.u8() == transport::server_reliable && envelope.varuint() == 0,
          "Unexpected reliable envelope");
  auto ciphertext = envelope.take(envelope.remaining());
  Bytes plaintext(ciphertext.begin(), ciphertext.end());
  for (std::size_t i = 0; i < plaintext.size(); ++i) {
    plaintext[i] ^= wire::reliable_payload_key[i & 255];
  }
  wire::Reader commands(plaintext);
  (void)commands.varuint();
  require(commands.varuint() == server_command::profile,
          "Nickname update did not use the profile command");
  auto body = commands.take(commands.varuint());
  wire::Reader reader(body);
  require(reader.varuint() == wire::protocol::profile::version, "Unexpected profile version");
  (void)reader.cstring(128);
  (void)reader.cstring(96);
  return reader.cstring(96);
}
wire::GuestProfile reliable_profile(const Bytes& logical) {
  wire::Reader envelope(logical);
  require(envelope.u8() == transport::server_reliable && envelope.varuint() == 0,
          "Unexpected reliable profile envelope");
  auto ciphertext = envelope.take(envelope.remaining());
  Bytes plaintext(ciphertext.begin(), ciphertext.end());
  for (std::size_t index = 0; index < plaintext.size(); ++index) {
    plaintext[index] ^= wire::reliable_payload_key[index & 255];
  }
  wire::Reader commands(plaintext);
  while (!commands.empty()) {
    (void)commands.varuint();
    const auto command = commands.varuint();
    if (command == server_command::identity) {
      (void)commands.cstring(128);
      continue;
    }
    if (command == server_command::notice) {
      (void)commands.cstring(512);
      (void)commands.take(3);
      continue;
    }
    if (command == server_command::settings || command == server_command::initialize) {
      (void)commands.take(commands.varuint());
      continue;
    }
    require(command == server_command::profile, "Unexpected command in reliable profile result");
    wire::Reader body(commands.take(commands.varuint()));
    wire::GuestProfile result;
    require(body.varuint() == wire::protocol::profile::version,
            "Talent state must use the frozen profile version");
    result.token = body.cstring(128);
    result.support_pin = body.cstring(96);
    result.nickname = body.cstring(96);
    require(body.u8() == 0, "Unexpected optional profile header");
    result.stars = body.varint64();
    result.experience = body.varint64();
    for (auto& count : result.inventory) count = body.varuint();
    const auto progress = body.take(result.progress.size());
    std::copy(progress.begin(), progress.end(), result.progress.begin());
    require(body.u8() == 0 && body.u8() == 0 && body.varuint() == 0,
            "Unexpected profile fields before extension tags");
    std::uint32_t tag{};
    bool got_talents{};
    while (!body.empty()) {
      const auto delta = body.varuint() ^ wire::protocol::profile::tag_xor;
      if (delta == 0) break;
      tag += delta;
      wire::Reader extension(body.take(body.varuint()));
      if (tag == wire::protocol::profile::talents) {
        require(extension.remaining() == result.talents.size(),
                "Talent extension must clear and replace all 112 bits");
        const auto bits = extension.take(result.talents.size());
        std::copy(bits.begin(), bits.end(), result.talents.begin());
        got_talents = true;
      } else if (tag == wire::protocol::profile::gallery) {
        require(extension.varuint() == wire::GuestProfile::gallery_species,
                "Gallery extension lost its species width");
        const auto masks = extension.take(wire::GuestProfile::gallery_species);
        for (std::size_t species = 0; species < masks.size(); ++species) {
          for (std::size_t rarity = 0; rarity < wire::GuestProfile::gallery_rarities; ++rarity) {
            if (masks[species] & (1u << rarity)) {
              result.mob_defeats[species * wire::GuestProfile::gallery_rarities + rarity] =
                  extension.varuint();
            }
          }
        }
      } else if (tag == wire::protocol::profile::visited_maps) {
        result.visited_main_maps = extension.u16();
      } else if (tag == wire::protocol::profile::selected_map) {
        result.selected_main_map = extension.varuint();
      } else if (tag == wire::protocol::profile::trader_used_at ||
                 tag == wire::protocol::profile::oracle_used_at) {
        if (extension.u8()) {
          const auto timestamp = extension.f64();
          if (tag == wire::protocol::profile::trader_used_at)
            result.trader_used_at = timestamp;
          else
            result.oracle_used_at = timestamp;
        }
      } else if (tag == wire::protocol::profile::locked_shop) {
        result.locked_shop = florr::test::read_locked_shop(extension);
      } else if (tag == wire::protocol::profile::bonus_activated_at) {
        if (extension.u8()) {
          result.bonus_activated_at = extension.f64();
        }
      } else if (tag == wire::protocol::profile::bonus_streak) {
        result.bonus_streak = extension.varuint();
      } else if (tag == wire::protocol::profile::hel_until) {
        if (extension.u8()) result.hel_until = extension.f64();
      } else if (tag == wire::protocol::profile::crystal_energy) {
        if (extension.u8()) {
          result.crystal_energy_at = extension.f64();
          result.crystal_energy_spent = extension.varint64();
        }
      }
      require(extension.empty(), "Profile extension has unconsumed fields");
    }
    require(got_talents && body.empty(), "Profile lacks talent bits or extension terminator");
    return result;
  }
  throw std::runtime_error("Reliable result lacks a profile command");
}
void talent_session(florr::app::Sessions& sessions, florr::store::Guests& guests) {
  Client client(sessions);
  const auto token = client.identify();
  const auto reply = [&](std::uint32_t sequence, std::uint32_t command, Bytes payload) {
    const auto result = client.send(batch(0, {{sequence, command, std::move(payload)}}));
    require(!result.close && result.frames.size() == 1,
            "Talent operation must deliver an original profile update");
    return reliable_profile(client.consume(result).front());
  };
  const auto rejected = reply(1, client_command::buy_talent, {52});
  require(rejected.talents == std::array<std::uint8_t, 14>{} && guests.talents(token).empty(),
          "A level-one guest purchased a talent without points");
  // Current f1705: 225 cumulative XP reaches level 3 and grants exactly 2 TP.
  guests.record_mob_defeat(token, "talent-session-xp", 7, 1, 225);
  const auto purchased = reply(2, client_command::buy_talent, {32});
  require(purchased.experience == 225 && purchased.talents[4] == 1 &&
              purchased.mob_defeats[7 * wire::GuestProfile::gallery_rarities + 1] == 1 &&
              guests.talents(token) == florr::world::TalentSet{32},
          "Activation must persist talent bits alongside XP and Gallery state");
  const auto version = guests.profile_version(token);
  const auto replayed = client.send(batch(0, {{2, client_command::buy_talent, {32}}}));
  require(!replayed.close && guests.profile_version(token) == version,
          "Repeated reliable activation spent points or changed the profile twice");
  (void)client.consume(replayed);
  const auto unavailable = reply(3, client_command::buy_talent, {33});
  require(unavailable.talents == purchased.talents && guests.talents(token).size() == 1,
          "A dependent talent bypassed the remaining point budget");
  const auto refunded = reply(4, client_command::refund_talent, {32});
  require(refunded.talents == std::array<std::uint8_t, 14>{} && guests.talents(token).empty(),
          "Individual refund must clear original client bits and restore spent points");
  const auto repurchased = reply(5, client_command::buy_talent, {12});
  require(repurchased.talents[1] == 16 && guests.talents(token) == florr::world::TalentSet{12},
          "Refunded points were unavailable for a different talent");

  Client restored(sessions);
  const auto reconnect = restored.send(hello(token));
  require(!reconnect.close && reconnect.frames.size() == 3,
          "Persisted talents prevented a fresh account connection");
  const auto reconnected = reliable_profile(restored.consume(reconnect).front());
  require(reconnected.talents == repurchased.talents && reconnected.experience == 225 &&
              reconnected.mob_defeats == purchased.mob_defeats,
          "Fresh Session lost stored talent bits, XP or Gallery counts");
  const auto reset = restored.send(batch(0, {{1, client_command::reset_talents, {}}}));
  require(!reset.close && reset.frames.size() == 1, "Reset request lacked profile feedback");
  const auto cleared = reliable_profile(restored.consume(reset).front());
  require(cleared.talents == std::array<std::uint8_t, 14>{} &&
              cleared.mob_defeats == purchased.mob_defeats && guests.talents(token).empty(),
          "Reset must clear all selected talents without erasing Gallery progression");
  Client after_reset(sessions);
  const auto reset_reconnect = after_reset.send(hello(token));
  require(!reset_reconnect.close &&
              reliable_profile(after_reset.consume(reset_reconnect).front()).talents ==
                  std::array<std::uint8_t, 14>{},
          "Reset talent state did not survive a fresh Session");
}
void nickname_session(florr::app::Sessions& sessions, florr::store::Guests& guests) {
  Client client(sessions);
  const auto token = client.identify();
  require(guests.name(token).empty(), "Fresh guest unexpectedly had a nickname");
  const auto accepted = client.send(
      batch(0, {{1, client_command::nickname, wire::Writer{}.cstring("Tester").bytes}}));
  require(!accepted.close && accepted.frames.size() == 1,
          "Accepted nickname did not deliver one profile update");
  const auto logical = client.consume(accepted);
  require(logical.size() == 1 && reliable_nickname(logical.front()) == "Tester",
          "Accepted nickname was not delivered through the profile");
  require(guests.name(token) == "Tester", "Accepted nickname was not persisted");

  const auto repeated = client.send(
      batch(0, {{2, client_command::nickname, wire::Writer{}.cstring("Tester").bytes}}));
  require(!repeated.close && repeated.frames.size() == 1 &&
              reliable_nickname(client.consume(repeated).front()) == "Tester",
          "Idempotent nickname retry did not resend the accepted profile");

  const auto changed =
      client.send(batch(0, {{3, client_command::nickname, wire::Writer{}.cstring("Other").bytes}}));
  require(!changed.close && changed.frames.size() == 1,
          "Permanent name change lacked rejection feedback");
  (void)client.consume(changed);
  require(guests.name(token) == "Tester", "A later request replaced the permanent nickname");

  Client second(sessions);
  const auto other = second.identify();
  const auto taken = second.send(
      batch(0, {{1, client_command::nickname, wire::Writer{}.cstring("tester").bytes}}));
  require(!taken.close && taken.frames.size() == 1, "Duplicate nickname lacked feedback");
  (void)second.consume(taken);
  require(guests.name(other).empty(), "Duplicate nickname was committed to a second account");

  const auto invalid =
      second.send(batch(0, {{2, client_command::nickname, wire::Writer{}.cstring("ab").bytes}}));
  require(!invalid.close && invalid.frames.size() == 1, "Invalid nickname lacked feedback");
  (void)second.consume(invalid);
  require(guests.name(other).empty(), "Invalid nickname was committed");
}
void swap_equipment_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  client.identify();
  const auto activation = Bytes{0, 1, 0, 5, 0};
  const auto result = client.send(batch(
      0, {{1, client_command::swap_equipment, activation}, {2, client_command::initialize, {}}}));
  require(!result.close, "Known petal-slot request closed the connection");
  client.consume(result);
  require(client.tick_ack() == 2 &&
              client.session.diagnostic().find("\"unsupportedTypes\":0") != std::string::npos,
          "Known petal-slot request was not cumulatively acknowledged");
}
void chat_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  client.identify();
  const auto chat = wire::Writer{}.cstring("hello").varuint(0).cstring("").bytes;
  const auto aim = wire::Writer{}.u8(4).f32(-1.5707964f).f32(11.0f).u8(255).f32(1.0f).bytes;
  require(client.send(batch(0, {{1, client_command::chat, chat}, {2, client_command::input, aim}}))
              .frames.empty(),
          "Known chat request emitted the unsupported-action notice");
  const auto delivered = client.consume(client.session.tick());
  require(delivered.size() == 2,
          "Chat must be delivered through its native snapshot command");
  require(client.tick_ack() == 2 &&
              client.session.diagnostic().find("\"unsupportedTypes\":0") != std::string::npos,
          "Known chat request was not cumulatively acknowledged");
}
void idle_renderer_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  client.identify();
  const Bytes renderer_state{0x03, 0x80, 0x00, 0x00, 0x02};
  const auto aim = wire::Writer{}.u8(4).f32(-1.5707964f).f32(11.0f).u8(255).f32(1.0f).bytes;
  require(client
              .send(batch(0, {{1, client_command::renderer_state, renderer_state},
                              {2, client_command::input, aim}}))
              .frames.empty(),
          "Periodic renderer state emitted the unsupported-action notice");
  const auto diagnostic = client.session.diagnostic();
  require(client.tick_ack() == 2 &&
              diagnostic.find("\"rendererStateRequests\":1") != std::string::npos &&
              diagnostic.find("\"unsupportedTypes\":0") != std::string::npos,
          "Periodic renderer state was not cumulatively acknowledged");
}
void input_button_boundaries_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  client.identify();
  const auto supported = wire::Writer{}.varuint(132).f32(0).f32(100).u8(255).f32(1).bytes;
  require(supported.size() == 15, "Two-byte input flags fixture is not wider than ordinary input");
  const auto accepted = client.send(
      batch(0, {{1, client_command::input, supported}, {2, client_command::ready, {1}}}));
  require(!accepted.close && accepted.reason.empty() && client.tick_ack() == 2,
          "Supported u8 button flags encoded as varuint blocked the following Ready request");
  const auto unsupported = wire::Writer{}.varuint(0x10000004).f32(0).f32(100).u8(255).f32(1).bytes;
  const auto rejected = client.send(batch(0, {{3, client_command::input, unsupported}}));
  require(rejected.close && rejected.reason == "Unsupported input button flags",
          "Wide native input flags were silently truncated into simulation flags");
}
void unsupported_passkey_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  const auto token = client.identify();
  const auto request =
      batch(0, {{1, client_command::world_loaded, wire::Writer{}.cstring("garden").bytes},
                {2, client_command::passkey_challenge, {}},
                {3, client_command::ready, {1}}});
  const auto result = client.send(request);
  require(!result.close && result.reason.empty() && result.frames.size() == 1,
          "Unsupported Passkey must return one native notice and keep the guest connected");
  const auto decoded = client.consume(result);
  wire::Reader envelope(decoded.front());
  require(envelope.u8() == transport::server_reliable && envelope.varuint() == 0,
          "Passkey feedback did not use the native reliable notice channel");
  const auto encrypted = envelope.take(envelope.remaining());
  Bytes plaintext(encrypted.begin(), encrypted.end());
  for (std::size_t i = 0; i < plaintext.size(); ++i) {
    plaintext[i] ^= wire::reliable_payload_key[i & 255];
  }
  wire::Reader commands(plaintext);
  require(commands.varuint() > 0 && commands.varuint() == server_command::passkey_failed,
          "Unconfigured Passkey must reset the native authentication flow");
  require(commands.varuint() > 0 && commands.varuint() == server_command::notice &&
              commands.cstring() == "Passkey authentication failed. Please try again.",
          "Unconfigured Passkey response changed credentials or omitted the native notice");
  (void)commands.take(3);
  require(commands.empty() && client.tick_ack() == 3 &&
              client.session.diagnostic().find("\"playing\":true") != std::string::npos,
          "Passkey or world-load request blocked the following Ready transition");
  require(client.send(request).frames.empty() && client.tick_ack() == 3,
          "Repeated unsupported Passkey requests repeated feedback or changed the ACK");
  Client restored(sessions);
  require(restored.identify(token) == token,
          "Unsupported Passkey altered the guest account identity");
}

void reliable_session(florr::app::Sessions& sessions) {
  Client client(sessions);
  require(client.session.tick().frames.empty(), "Unidentified connection emitted world state");
  const auto token = client.identify();
  require(token.size() == 64, "Identity command did not contain the generated guest token");
  const auto public_handle = florr::core::sha256_hex("passkey-user/1:" + token);
  const auto metadata = wire::Writer{}.u8(0).cstring("browser").cstring("").cstring("en-US").bytes;
  const auto telemetry = wire::Writer{}.varuint(0).u8(0).varuint(0).u32(0).u32(0).bytes;
  const auto initial = batch(0, {{1, client_command::initialize, {}},
                                 {2, client_command::client_environment, metadata},
                                 {3, client_command::fingerprint, telemetry}});
  const auto startup = client.send(initial);
  require(!startup.close && startup.reason.empty() && startup.frames.size() == 1,
          "Guest initialization did not return the refreshed profile");
  require(reliable_profile(client.consume(startup).front()).token == public_handle,
          "Guest initialization changed the account profile");
  require(client.tick_ack() == 3, "Complete requests were not cumulatively acknowledged");
  require(client.send(initial).frames.empty() && client.tick_ack() == 3,
          "Retransmitted startup requests changed their acknowledgement");
  require(client.session.diagnostic().find("\"acceptedRequests\":3") != std::string::npos &&
              client.session.diagnostic().find("\"duplicateRequests\":3") != std::string::npos,
          "Duplicate reliable requests were reapplied");
  require(client.send(batch(0, {{5, client_command::initialize, {}}})).frames.empty(),
          "Out-of-order initialization emitted a profile before the gap was filled");
  require(client.tick_ack() == 3, "Reliable ACK skipped an unreceived sequence");
  const auto filled = client.send(
      batch(0, {{4, client_command::initialize, {}}, {5, client_command::initialize, {}}}));
  require(!filled.close && filled.frames.size() == 1 &&
              reliable_profile(client.consume(filled).front()).token == public_handle,
          "Ordered initialization did not restore the same profile");
  require(client.tick_ack() == 5, "Reliable retransmit did not fill the sequence gap");
  const auto opaque = batch(0, {{6, unknown_client_command, {8, 8, 8}}});
  const auto notice = client.send(opaque);
  require(!notice.close && !notice.reason.empty() && notice.frames.size() == 1,
          "Unsupported request lacked explicit feedback/log data");
  const auto decoded_notice = client.consume(notice);
  require(decoded_notice[0][0] == transport::server_reliable,
          "Unsupported request did not use the original reliable notice consumer");
  require(client.tick_ack() == 5, "Unknown command was acknowledged without knowing its length");
  require(client.send(opaque).frames.empty() && client.tick_ack() == 5,
          "Unsupported retransmission emitted repeated side effects");
  client.send(batch(1, {{6, client_command::initialize, {}}}));
  client.send(wire::Writer{}.u8(transport::client_reliable_receipt).varuint(1).varuint(1481).bytes);
  require(client.tick_ack() == 5, "Another epoch changed this baseline's acknowledgement");
  client.send(wire::Writer{}.u8(transport::client_reliable_receipt).varuint(0).varuint(1481).bytes);
  require(client.tick_ack() == 5, "Opaque server receipt was interpreted as a request sequence");
  require(
      client.send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(1481).bytes)
              .frames.empty() &&
          client.tick_ack() == 5,
      "Physical world receipt was interpreted as an unsupported application request");
  const auto rejected =
      client.send(batch(0, {{6, client_command::client_environment, Bytes{'x'}}}));
  require(rejected.close &&
              client.consume(rejected) == std::vector<Bytes>({{transport::disconnect, 4}}),
          "Truncated request did not reject with the non-reload protocol reason");
  require(client.session.tick().frames.empty(), "Rejected connection continued publishing state");
  Client restored(sessions);
  require(
      restored.identify(token) == token && restored.tick_ack() == 0,
      "A fresh physical guest connection did not restore identity with a clean transport baseline");
}
void physical_resume(florr::app::Sessions& sessions) {
  Client primary(sessions);
  primary.identify();
  const auto token = primary.connection_token;
  primary.consume(primary.send(batch(0, {{1, client_command::initialize, {}}})));
  require(primary.tick_ack() == 1, "Primary socket did not ACK first request");
  const auto resume = wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes;
  auto check_resume = [](Client& client, const florr::app::Result& result, std::uint32_t ack,
                         bool publisher = false) {
    require(!result.close && !result.frames.empty() && (publisher || result.frames.size() == 1),
            "Resume failed or a nonpublisher emitted reliable effects");
    const auto logical = client.consume(result);
    for (std::size_t i = 0; i + 1 < logical.size(); ++i) {
      require(publisher && logical[i].front() == transport::server_reliable,
              "Publisher resume did not replay retained effects before its tick");
    }
    wire::Reader snapshot(logical.back());
    require(snapshot.u8() == transport::world_snapshot && snapshot.varuint() == 0,
            "Resume did not retain world epoch");
    const auto tick = snapshot.varuint();
    require((publisher ? tick > 1 : tick == 0) && snapshot.varuint() == ack,
            "Resume changed the ordered publisher tick stream or request ACK");
  };
  Client pooled(sessions);
  check_resume(pooled, pooled.send(resume), 1);
  require(pooled.session.tick().frames.empty(), "Pooled sockets duplicated the world tick stream");
  primary.send(batch(0, {{1, client_command::initialize, {}}}));
  pooled.consume(pooled.send(batch(0, {{2, client_command::initialize, {}}})));
  require(primary.tick_ack() == 2, "Round-robin physical requests did not share a cumulative ACK");
  primary.session.disconnect();
  require(pooled.tick_ack() == 2, "Publisher was not transferred when the primary socket closed");
  pooled.session.disconnect();
  Client replacement(sessions);
  check_resume(replacement, replacement.send(resume), 2, true);
  replacement.consume(replacement.send(
      batch(0, {{2, client_command::initialize, {}}, {3, client_command::initialize, {}}})));
  require(replacement.tick_ack() == 3 &&
              replacement.session.diagnostic().find("\"acceptedRequests\":3") !=
                  std::string::npos &&
              replacement.session.diagnostic().find("\"duplicateRequests\":2") != std::string::npos,
          "Physical reconnect reset request sequencing or duplicated a side effect");
  std::vector<std::unique_ptr<Client>> extras;
  for (unsigned i = 0; i < 4; ++i) {
    auto extra = std::make_unique<Client>(sessions);
    check_resume(*extra, extra->send(resume), 3);
    extras.push_back(std::move(extra));
  }
  Client sixth(sessions);
  const auto too_many = sixth.send(resume);
  require(too_many.close &&
              sixth.consume(too_many) == std::vector<Bytes>({{transport::disconnect, 4}}),
          "More than five physical sockets joined one logical session");
  Client unknown(sessions);
  const auto missing =
      unknown.send(wire::Writer{}.u8(transport::resume_hello).cstring("unknown-session").bytes);
  require(missing.close &&
              unknown.consume(missing) == std::vector<Bytes>({{transport::disconnect, 4}}),
          "An unknown connection token created an independent logical world");
}
void world_receipts(florr::app::Sessions& sessions) {
  Client client(sessions);
  client.identify();
  client.tick_ack();
  auto confirmed = [&](unsigned tick) {
    require(client.session.diagnostic().find("\"confirmedTick\":" + std::to_string(tick) + ",") !=
                std::string::npos,
            "World receipt changed the confirmed baseline incorrectly");
  };
  auto receipt = [&](unsigned opcode, unsigned epoch, unsigned tick) {
    require(
        client.send(wire::Writer{}.u8(opcode).varuint(epoch).varuint(tick).bytes).frames.empty(),
        "Physical receipt triggered application feedback");
  };
  confirmed(0);  // Generated snapshots are not acknowledged merely by being queued.
  receipt(transport::client_world_receipt, 0, 2);
  confirmed(2);
  receipt(transport::client_world_receipt, 0, 1);
  confirmed(2);
  receipt(transport::client_world_receipt, 0, 999);
  confirmed(2);
  receipt(transport::client_world_receipt, 1, 3);
  confirmed(2);
  receipt(transport::client_reliable_receipt, 0, 1481);
  confirmed(2);
  client.tick_ack();
  confirmed(2);  // Lost receipt leaves confirmation unchanged.
  receipt(transport::client_world_receipt, 0, 3);
  confirmed(3);
  require(client.session.diagnostic().find("\"olderReceipts\":1") != std::string::npos &&
              client.session.diagnostic().find("\"futureReceipts\":1") != std::string::npos,
          "Stale/future world receipt boundaries were not observable");
}
void rejected_identification(florr::app::Sessions& sessions) {
  for (const auto& frame : {hello("", "wrong-build"), Bytes{48, 'x'}, Bytes{255}, Bytes{}}) {
    Client client(sessions);
    florr::app::Result result;
    if (frame.empty() || frame[0] == 255) {
      result = client.session.receive(frame);
    } else {
      result = client.send(frame);
    }
    require(result.close && !result.reason.empty() &&
                client.consume(result) == std::vector<Bytes>({{transport::disconnect, 4}}),
            "Invalid hello did not fail closed without triggering a version reload");
    require(client.session.tick().frames.empty(), "Rejected hello emitted a world tick");
  }
}

void banned_session(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto admin = guests.identify("").token;
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open ban fixture");
  const auto rc = sqlite3_exec(db, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
  sqlite3_close(db);
  require(rc == SQLITE_OK, "Cannot configure ban administrator");
  florr::core::ManualWallClock clock(1'000'000);
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world, "ban-test", nullptr, {}, &clock);
  Client client(sessions);
  const auto token = client.identify();
  client.send(batch(0, {{1, client_command::ready, {1}}}));
  world.step(0.05);
  client.consume(client.session.tick());
  require(client.session.diagnostic().find("\"playing\":true") != std::string::npos,
          "Ban fixture did not enter the world");
  auto ban = [&](std::optional<std::int64_t> duration) {
    std::uint64_t version{};
    for (const auto& user : guests.admin_users()) if (user.account == token) version = user.ban_version;
    require(guests.admin_ban_user(admin, token, version, duration,
                                  sessions.unix_seconds()).committed, "Ban mutation failed");
    sessions.refresh_admin_ban(token);
  };
  ban(10);
  require(guests.ban_until(token, 1000) == 1010, "Timed ban expiry was not persisted");
  client.consume(client.session.tick());
  require(client.session.diagnostic().find("\"playing\":false") != std::string::npos,
          "Online ban retained an active life");
  client.send(batch(0, {{2, client_command::ready, {1}},
                        {3, client_command::nickname, wire::Writer{}.cstring("BanBypass").bytes}}));
  require(guests.name(token).empty() &&
              client.session.diagnostic().find("\"playing\":false") != std::string::npos,
          "Banned requests mutated account or started a life");
  Client pooled(sessions);
  pooled.consume(pooled.send(wire::Writer{}.u8(transport::resume_hello)
                                .cstring(client.connection_token).bytes));
  pooled.send(batch(0, {{4, client_command::ready, {1}}}));
  require(pooled.session.diagnostic().find("\"playing\":false") != std::string::npos,
          "Pooled resume bypassed a ban");
  clock.advance(10'000);
  client.consume(client.session.tick());
  require(!guests.ban_until(token, sessions.unix_seconds()), "Timed ban did not expire");
  pooled.send(batch(0, {{5, client_command::ready, {1}}}));
  require(pooled.session.diagnostic().find("\"playing\":true") != std::string::npos,
          "Expired ban still blocked Ready");
  ban(std::nullopt);
  client.consume(client.session.tick());
  Client reloaded(sessions);
  reloaded.identify(token);
  reloaded.send(batch(0, {{1, client_command::ready, {1}}}));
  require(reloaded.session.diagnostic().find("\"playing\":false") != std::string::npos,
          "Fresh login bypassed a permanent ban");
  ban(0);
  reloaded.consume(reloaded.session.tick());
  reloaded.send(batch(0, {{2, client_command::ready, {1}}}));
  require(reloaded.session.diagnostic().find("\"playing\":true") != std::string::npos,
          "Manual unban did not restore Ready");
}
void card_handles_survive_recycling() {
  florr::app::LogicalSession state;
  for (unsigned generation = 0; generation < 8; ++generation) {
    std::array<std::uint32_t, 4> handles{};
    for (std::uint8_t suit = 0; suit < 4; ++suit) {
      handles[suit] = state.allocate_handle(suit);
      require((((handles[suit] >> 15) ^ handles[suit]) & 3) == suit,
              "Card's native handle must display the server's suit across generations");
    }
    require(state.allocated_handles.size() == 4,
            "Choosing suits cannot alias live handles or allocate skipped candidates");
    florr::app::recycle_wire_handles(state, handles);
    const auto available = state.reusable_handles.size();
    florr::app::recycle_wire_handles(state, handles);
    require(state.allocated_handles.empty() && state.reusable_handles.size() == available,
            "Repeated old deletions cannot recycle Card handles twice");
  }
  const auto available = state.reusable_handles.size();
  std::set<std::uint32_t> allocated;
  for (std::size_t index = 0; index < available; ++index) allocated.insert(state.allocate_handle());
  require(allocated.size() == available && state.reusable_handles.empty(),
          "Ordinary entities can use every handle skipped while selecting Card suits");
}
void domino_handles_survive_recycling() {
  florr::app::LogicalSession state;
  for (unsigned generation = 0; generation < 12; ++generation) {
    std::array<std::uint32_t, 28> handles{};
    for (std::uint8_t tile = 0; tile < handles.size(); ++tile) {
      handles[tile] = state.allocate_handle(std::nullopt, tile);
      require((((handles[tile] & 32767u) ^ (handles[tile] >> 15)) % 28u) == tile,
              "Domino's native face must match its damage roll across generations");
    }
    require(state.allocated_handles.size() == handles.size(),
            "Choosing Domino faces cannot alias live handles or consume skipped candidates");
    florr::app::recycle_wire_handles(state, handles);
    const auto available = state.reusable_handles.size();
    florr::app::recycle_wire_handles(state, handles);
    require(state.allocated_handles.empty() && state.reusable_handles.size() == available,
            "Repeated deletions cannot recycle Domino handles twice");
  }
  const auto available = state.reusable_handles.size();
  std::set<std::uint32_t> allocated;
  for (std::size_t index = 0; index < available; ++index) allocated.insert(state.allocate_handle());
  require(allocated.size() == available && state.reusable_handles.empty(),
          "Ordinary entities can use every handle skipped while selecting Domino faces");
}
}  // namespace
int main() {
  try {
    TemporaryDirectory temporary;
    florr::store::Guests guests(temporary.path / "guests.sqlite");
    auto world = florr::test::empty_world();
    florr::app::Sessions sessions(guests, &world);
    request_boundaries();
    card_handles_survive_recycling();
    domino_handles_survive_recycling();
    swap_equipment_session(sessions);
    nickname_session(sessions, guests);
    talent_session(sessions, guests);
    chat_session(sessions);
    idle_renderer_session(sessions);
    input_button_boundaries_session(sessions);
    reliable_session(sessions);
    unsupported_passkey_session(sessions);
    physical_resume(sessions);
    world_receipts(sessions);
    rejected_identification(sessions);
    banned_session(temporary.path / "bans.sqlite");
    password_reset_sessions(temporary.path / "password-reset.sqlite");
    std::cout
        << "Reliable requests, ACK boundaries, pooled physical recovery and protocol rejection passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
