#include "app/session.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"
#include "wire/player_settings.hpp"
#include "wire/requests.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>

namespace wire = florr::wire;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
namespace entity_field = wire::protocol::entity_field;
namespace entity_component = wire::protocol::entity_component;
namespace entity_header = wire::protocol::entity_header;
namespace tags = wire::protocol::tags;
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
    require(logical.size() == 1, "Identified connection must publish a tick");
    wire::Reader snapshot(logical.front());
    require(snapshot.u8() == transport::world_snapshot && snapshot.varuint() == 0 &&
                snapshot.varuint() > 1,
            "Tick changed epoch or did not advance");
    return snapshot.varuint();
  }
};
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
    (void)body.varint64();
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
  const auto metadata = wire::Writer{}.u8(0).cstring("browser").cstring("").cstring("en-US").bytes;
  const auto telemetry = wire::Writer{}.varuint(0).u8(0).varuint(0).u32(0).u32(0).bytes;
  const auto initial = batch(0, {{1, client_command::initialize, {}},
                                 {2, client_command::client_environment, metadata},
                                 {3, client_command::fingerprint, telemetry}});
  require(client.send(initial).frames.empty(), "Known startup requests emitted an error notice");
  require(client.tick_ack() == 3, "Complete requests were not cumulatively acknowledged");
  require(client.send(initial).frames.empty() && client.tick_ack() == 3,
          "Retransmitted startup requests changed their acknowledgement");
  require(client.session.diagnostic().find("\"acceptedRequests\":3") != std::string::npos &&
              client.session.diagnostic().find("\"duplicateRequests\":3") != std::string::npos,
          "Duplicate reliable requests were reapplied");
  client.send(batch(0, {{5, client_command::initialize, {}}}));
  require(client.tick_ack() == 3, "Reliable ACK skipped an unreceived sequence");
  client.send(batch(0, {{4, client_command::initialize, {}}, {5, client_command::initialize, {}}}));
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
  primary.send(batch(0, {{1, client_command::initialize, {}}}));
  require(primary.tick_ack() == 1, "Primary socket did not ACK first request");
  const auto resume = wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes;
  auto check_resume = [](Client& client, const florr::app::Result& result, std::uint32_t ack,
                         bool publisher = false) {
    require(!result.close && result.frames.size() == 1,
            "Resume reapplied identity/profile or failed");
    const auto logical = client.consume(result);
    wire::Reader snapshot(logical.front());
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
  pooled.send(batch(0, {{2, client_command::initialize, {}}}));
  require(primary.tick_ack() == 2, "Round-robin physical requests did not share a cumulative ACK");
  primary.session.disconnect();
  require(pooled.tick_ack() == 2, "Publisher was not transferred when the primary socket closed");
  pooled.session.disconnect();
  Client replacement(sessions);
  check_resume(replacement, replacement.send(resume), 2, true);
  replacement.send(
      batch(0, {{2, client_command::initialize, {}}, {3, client_command::initialize, {}}}));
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
void projection_lifecycle(florr::app::Sessions& sessions) {
  using Step = florr::app::ProjectionStep;
  Client client(sessions);
  client.identify();
  // The baseline is the original start page: no local player is projected
  // until the Ready request (with a single 1) is accepted.
  require(client.session.diagnostic().find("\"playing\":false") != std::string::npos,
          "Identified session did not start on the start page");
  require(client.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
          "Ready request produced an out-of-band reply");
  const auto spawn = client.consume(client.session.tick());
  require(spawn.size() == 1 && client.session.diagnostic().find("\"playing\":true") !=
                                   std::string::npos,
          "Ready request did not commit the world spawn");
  {
    wire::Reader reader(spawn.front());
    require(reader.u8() == transport::world_snapshot && reader.varuint() == 0 &&
                reader.varuint() == 2 && reader.varuint() == 1,
            "Spawn did not use the next tick and cumulative request ACK");
  }
  auto rejects_step = [&](Step step) {
    bool failed{};
    try {
      client.session.project(step);
    } catch (const std::logic_error&) {
      failed = true;
    }
    require(failed, "Projection accepted an out-of-order or repeated lifecycle step");
  };
  auto snapshot = [&](Step step, std::uint32_t tick, std::vector<std::uint32_t> expected_deleted) {
    const auto logical = client.consume(client.session.project(step));
    require(logical.size() == 1, "Projection did not publish exactly one snapshot");
    wire::Reader reader(logical.front());
    require(reader.u8() == transport::world_snapshot && reader.varuint() == 0 &&
                reader.varuint() == tick && reader.varuint() == 1,
            "Projection changed epoch/ACK or failed to advance its logical tick");
    const auto projection_length = reader.varuint();
    const auto projection_end = reader.position() + projection_length;
    require(reader.varuint() == expected_deleted.size() && reader.u8() == 0,
            "Wrong projection deletion count");
    for (const auto handle : expected_deleted) {
      require(reader.u32() == handle, "Deletion used the wrong handle generation");
    }
    require(reader.u8() == 0, "Projection section boundary is invalid");
    constexpr auto trailer_bytes = transport::snapshot_trailer_bytes + 4;
    require(reader.remaining() >= 4 + trailer_bytes,
            "Projection lost its entity terminator or reader trailer");
    const auto records = reader.take(reader.remaining() - trailer_bytes);
    require(reader.position() == projection_end, "Projection block length is invalid");
    for (std::uint32_t byte = 0; byte < transport::snapshot_trailer_bytes; ++byte) {
      require(reader.u8() == 0, "Projection command prefix changed");
    }
    require(reader.varuint() == 0 && reader.u8() == 0 && reader.u8() == 0 &&
                reader.varuint() == 0 && reader.empty(),
            "Projection trailer can advance the client beyond its frame");
    return Bytes(records.begin(), records.end());
  };
  rejects_step(Step::deleted);
  const auto moved = snapshot(Step::delta, 3, {});
  wire::Reader delta(moved);
  // Sparse fields follow the current field-ID order: horizontal, vertical, angle.
  require(delta.u32() == 32769 && delta.u8() == entity_header::xor_mask &&
              delta.varuint() == tags::end &&
              delta.varuint() == (entity_field::position_x ^ tags::xor_mask) &&
              delta.f32() == 20896 &&
              delta.varuint() ==
                  ((entity_field::position_y - entity_field::position_x) ^ tags::xor_mask) &&
              delta.f32() == 24400 &&
              delta.varuint() ==
                  ((entity_field::angle - entity_field::position_y) ^ tags::xor_mask) &&
              delta.u16() == 0 && delta.varuint() == tags::end,
          "Sparse delta lost the current handle or position");
  rejects_step(Step::delta);
  const auto removed = snapshot(Step::deleted, 4, {32769});
  auto follow = [](std::span<const std::uint8_t> bytes, std::uint32_t handle) {
    wire::Reader view(bytes);
    require(view.u32() == 32770 && view.u8() == entity_header::xor_mask &&
                view.varuint() == tags::end &&
                view.varuint() == (entity_field::view_flags ^ tags::xor_mask) &&
                view.u8() == 0 &&
                view.varuint() ==
                    ((entity_field::view_follow - entity_field::view_flags) ^ tags::xor_mask) &&
                view.u32() == handle &&
                view.varuint() ==
                    ((entity_field::view_zoom - entity_field::view_follow) ^ tags::xor_mask) &&
                view.f32() == 1 && view.varuint() == tags::end && view.u32() == 0 &&
                view.empty(),
            "View retained a stale resolved generation");
  };
  follow(removed, 0);
  rejects_step(Step::deleted);
  const auto recreated = snapshot(Step::reused, 5, {});
  wire::Reader full(recreated);
  require(full.u32() == 65537 && full.u8() == (entity_header::xor_mask ^ entity_header::full) &&
              full.varuint() == (entity_component::radius ^ tags::xor_mask) &&
              full.varuint() ==
                  ((entity_component::transform - entity_component::radius) ^ tags::xor_mask) &&
              full.varuint() == tags::end && full.u8() == 0 && full.f32() == 25 &&
              full.u32() == 32771 && full.f32() == 20616 && full.f32() == 24360 &&
              full.u16() == 0,
          "Reuse did not initialize the new generation's radius and region position");
  require((65537u & 32767u) == (32769u & 32767u) && 65537u != 32769u,
          "Fixture did not reuse a slot with a new generation");
  require(recreated.size() >= 23, "Recreated snapshot lost its view record");
  follow(std::span<const std::uint8_t>(recreated).last(23), 65537);
  rejects_step(Step::reused);
  require(client.session.diagnostic().find("\"projectionPhase\":3") != std::string::npos &&
              client.session.diagnostic().find("\"entityHandle\":65537") != std::string::npos,
          "Logical world did not retain the new generation");
  require(snapshot(Step::old_deleted, 6, {32769}) == Bytes({0, 0, 0, 0}),
          "Old-generation deletion changed the current entity records");
  const auto stale = snapshot(Step::stale, 5, {65537});
  require(!stale.empty() && client.session.diagnostic().find("\"tick\":6,") != std::string::npos &&
              client.session.diagnostic().find("\"entityX\":20616.000000") != std::string::npos,
          "Stale test frame changed authoritative world state");
  rejects_step(Step::stale);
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
// A small independent consumer for the W1 presentation subset. Its retained
// state intentionally misses the queued change, then applies only the resume
// result. This catches an empty resume frame that header-only checks accept.
struct RetainedWorld {
  struct Position {
    float x{}, y{}, radius{};
    std::uint32_t parent{};
  };
  std::map<std::uint32_t, Position> players;
  std::uint32_t map_id{65535}, seed{}, follow{}, tick{}, request_ack{};
  std::uint8_t view_flags{};
  float camera_x{}, camera_y{};
  unsigned records_read{};
  std::vector<std::uint32_t> deleted;
  void apply(const Bytes& frame) {
    wire::Reader reader(frame);
    require(reader.u8() == transport::world_snapshot && reader.varuint() == 0,
            "Recovery changed world epoch");
    const auto next_tick = reader.varuint();
    request_ack = reader.varuint();
    const auto projection_size = reader.varuint();
    const auto projection_end = reader.position() + projection_size;
    deleted.clear();
    records_read = 0;
    if (next_tick <= tick) {
      // The original decoder skips this block, including full records, when a
      // pooled socket replays a projection whose receipt has not arrived yet.
      (void)reader.take(projection_size);
      for (std::uint32_t byte = 0; byte < transport::snapshot_trailer_bytes; ++byte) {
        require(reader.u8() == 0, "Duplicate snapshot command prefix changed");
      }
      require(reader.varuint() == 0 && reader.u8() == 0 &&
                  reader.u8() == 0 && reader.varuint() == 0 && reader.empty(),
              "Duplicate snapshot block did not end at its commands");
      return;
    }
    tick = next_tick;
    const auto count = reader.varuint();
    require(reader.u8() == 0, "Recovery deletion alignment changed");
    for (unsigned i = 0; i < count; ++i) {
      const auto handle = reader.u32();
      deleted.push_back(handle);
      players.erase(handle);
    }
    require(reader.u8() == 0, "Recovery deletion boundary changed");
    while (const auto handle = reader.u32()) {
      ++records_read;
      const auto header = reader.u8();
      if (header == (entity_header::xor_mask ^ entity_header::full)) {
        require(reader.varuint() == (entity_component::radius ^ tags::xor_mask) &&
                    reader.varuint() == ((entity_component::transform - entity_component::radius) ^
                                         tags::xor_mask) &&
                    reader.varuint() == tags::end,
                "Recovery full omitted radius or transform component");
        require(reader.u8() == 0, "Recovery changed full radius flags");
        Position position;
        position.radius = reader.f32();
        // The current full transform stores parent, horizontal, vertical, angle.
        position.parent = reader.u32();
        position.x = reader.f32();
        position.y = reader.f32();
        require(reader.u16() == 0 && position.radius == 25,
                "Recovery radius/angle was not initialized");
        if (handle != 32771) {
          // A full record installs one slot: the original client's table is
          // indexed by the low 15 handle bits, so a new generation replaces the
          // previous one instead of coexisting with it.
          std::erase_if(players, [handle](const auto& entry) {
            return (entry.first & 32767u) == (handle & 32767u);
          });
          players[handle] = position;
        }
        continue;
      }
      require(header == entity_header::xor_mask && reader.varuint() == tags::end,
              "Unexpected recovery record schema");
      std::uint32_t field{};
      while (const auto delta = reader.varuint() ^ tags::xor_mask) {
        field += delta;
        switch (field) {
          case entity_field::flower_flags:
            (void)reader.varuint();
            break;
          case entity_field::position_y:
            require(players.contains(handle), "Sparse vertical update targeted an absent player");
            players.at(handle).y = reader.f32();
            break;
          case entity_field::position_x:
            require(players.contains(handle), "Sparse horizontal update targeted an absent player");
            players.at(handle).x = reader.f32();
            break;
          case entity_field::angle:
            (void)reader.u8();
            (void)reader.u8();
            break;  // u16le angle, one revolution = 65535
          case entity_field::health:
            require(reader.u8() == 255, "Recovery lost full health");
            break;
          case entity_field::shield:
            require(reader.u8() == 0, "Recovery granted an unearned shield");
            break;
          case entity_field::render_flags:
          case entity_field::render_layer:
            (void)reader.u8();
            break;
          case entity_field::name:
          case entity_field::name_metadata:
            (void)reader.cstring();
            break;
          case entity_field::monotonic_milliseconds:
          case entity_field::unix_seconds:
            require(reader.f64() > 0, "Recovery lost the native world-time singleton");
            break;
          case entity_field::map_resource:
            map_id = reader.varuint();
            seed = reader.varuint();
            break;
          case entity_field::view_flags:
            view_flags = reader.u8();
            require(view_flags == 0, "Recovery changed the in-game view gate");
            break;
          case entity_field::view_zoom:
            require(reader.f32() == 1, "Recovery changed zoom");
            break;
          case entity_field::view_follow:
            follow = reader.u32();
            break;
          case entity_field::camera_y:
            camera_y = reader.f32();
            break;
          case entity_field::camera_x:
            camera_x = reader.f32();
            break;
          default:
            throw std::runtime_error("Unexpected recovery sparse field " + std::to_string(field));
        }
      }
    }
    require(reader.position() == projection_end, "Recovery projection block length mismatch");
    for (std::uint32_t byte = 0; byte < transport::snapshot_trailer_bytes; ++byte) {
      require(reader.u8() == 0, "Recovery command prefix changed");
    }
    require(reader.varuint() == 0 && reader.u8() == 0 && reader.u8() == 0 &&
                reader.varuint() == 0 && reader.empty(),
            "Recovery frame lost its complete trailer");
  }
};
void pooled_resume_projection_order(florr::app::Sessions& sessions) {
  for (const bool handshake_first : {false, true}) {
    Client primary(sessions);
    primary.identify();
    require(primary.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
            "Ready request produced an out-of-band reply");
    Client pooled(sessions);
    const auto handshake = pooled.consume(pooled.send(
        wire::Writer{}.u8(transport::resume_hello).cstring(primary.connection_token).bytes));
    require(handshake.size() == 1 && pooled.session.tick().frames.empty(),
            "Pooled handshake started a second publisher");
    require(primary.session.diagnostic().find("\"tick\":1,") != std::string::npos &&
                primary.session.diagnostic().find("\"resyncCount\":0,") != std::string::npos,
            "Pooled handshake advanced world time or rebuilt the shared projection");
    const auto baseline = primary.consume(primary.session.tick());
    require(baseline.size() == 1, "Publisher did not commit the queued spawn baseline");
    RetainedWorld retained;
    retained.map_id = 1;
    retained.seed = 1;
    retained.tick = 1;  // The original start-page baseline has already arrived.
    if (handshake_first) retained.apply(handshake.front());
    retained.apply(baseline.front());
    if (!handshake_first) retained.apply(handshake.front());
    require(retained.tick == 2 && retained.players.size() == 1 &&
                retained.players.contains(32769) && retained.follow == 32769 &&
                retained.map_id == 1 && retained.seed == 1,
            "Cross-socket delivery order skipped the publisher's structural baseline");
    // The native client still receipts tick zero on the new physical socket.
    require(!pooled.send(wire::Writer{}.u8(transport::client_world_receipt)
                             .varuint(0).varuint(0).bytes).close,
            "The pooled handshake receipt closed its physical socket");
    const auto delta = primary.consume(primary.session.project(florr::app::ProjectionStep::delta));
    require(delta.size() == 1, "Publisher lost its projection stream after pool admission");
    retained.apply(delta.front());
    require(retained.tick == 3 && retained.players.at(32769).x == 20896 &&
                retained.players.at(32769).y == 24400,
            "A pooled handshake caused a missing baseline or a gap before the next delta");
  }
}
void pooled_publisher_handoff(florr::app::Sessions& sessions) {
  using Step = florr::app::ProjectionStep;
  for (unsigned phase = 0; phase <= 3; ++phase) {
    Client primary(sessions);
    primary.identify();
    require(primary.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
            "Ready request produced an out-of-band reply");
    Client pooled(sessions);
    const auto admitted = pooled.consume(pooled.send(
        wire::Writer{}.u8(transport::resume_hello).cstring(primary.connection_token).bytes));
    require(admitted.size() == 1, "Pooled successor did not receive its handshake");
    RetainedWorld missed;
    missed.map_id = 1;
    missed.seed = 1;
    missed.tick = 1;
    missed.apply(admitted.front());
    const auto spawn = primary.consume(primary.session.tick());
    require(spawn.size() == 1, "Ready spawn did not publish one snapshot");
    auto already_read = missed;
    already_read.apply(spawn.front());
    if (phase) {
      missed.apply(spawn.front());
      primary.send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(2).bytes);
    }
    const auto nickname = std::string("PooledReplay") + std::to_string(phase);
    const auto profile = primary.consume(primary.send(
        batch(0, {{2, client_command::nickname, wire::Writer{}.cstring(nickname).bytes}})));
    require(profile.size() == 1 && reliable_profile(profile.front()).nickname == nickname,
            "Handoff fixture did not leave an unconfirmed profile delivery");
    std::vector<Bytes> late_frames;
    for (unsigned step = 1; step <= phase; ++step) {
      const auto emitted = primary.consume(primary.session.project(static_cast<Step>(step)));
      require(emitted.size() == 1, "Handoff fixture did not publish one projection");
      already_read.apply(emitted.front());
      late_frames.push_back(emitted.front());
    }
    primary.session.disconnect();
    // No new hello occurs: the already-admitted socket's first tick must run
    // the same recovery barrier as a reconnect before it commits any new delta.
    const auto recovery = pooled.consume(pooled.session.tick());
    require(recovery.size() == (phase ? phase + 2 : 2),
            "Pooled publisher takeover omitted the profile or pending world barrier");
    require(reliable_profile(recovery.front()).nickname == nickname,
            "Pooled publisher takeover corrupted its existing physical codec order");
    std::vector<std::uint32_t> recovered_deletions;
    for (std::size_t index = 1; index < recovery.size(); ++index) {
      missed.apply(recovery[index]);
      already_read.apply(recovery[index]);
      if (phase) {
        require(already_read.records_read == 0 && already_read.deleted.empty(),
                "Pooled takeover applied an already-read projection twice");
      }
      recovered_deletions.insert(recovered_deletions.end(), missed.deleted.begin(),
                                missed.deleted.end());
    }
    const auto expected_handle = phase >= 3 ? 65537u : 32769u;
    const auto expected_x = phase >= 3 ? 20616.f : phase ? 20896.f : 20736.f;
    const auto expected_y = phase >= 3 ? 24360.f : phase ? 24400.f : 24320.f;
    require(missed.tick == 3 + phase && missed.request_ack == 2 && missed.map_id == 1 &&
                missed.seed == 1 && missed.camera_x == expected_x && missed.camera_y == expected_y,
            "Pooled takeover did not recover the authoritative world before advancing time");
    if (phase == 2) {
      require(missed.players.empty() && already_read.players.empty() && missed.follow == 0 &&
                  recovered_deletions == std::vector<std::uint32_t>{32769},
              "Pooled takeover lost an unconfirmed entity deletion");
    } else {
      require(missed.players.size() == 1 && already_read.players.size() == 1 &&
                  missed.players.contains(expected_handle) &&
                  already_read.players.contains(expected_handle) && missed.follow == expected_handle &&
                  missed.players.at(expected_handle).x == expected_x &&
                  missed.players.at(expected_handle).y == expected_y,
              "Pooled takeover lost an unconfirmed baseline, delta or entity generation");
    }
    // Old TCP data may finish arriving after the takeover, but every such
    // projection is already included in the successor's replay barrier.
    for (const auto& late : late_frames) {
      missed.apply(late);
      require(missed.records_read == 0 && missed.deleted.empty() && missed.tick == 3 + phase,
              "Late previous-publisher data rolled back the recovered world");
    }
    pooled.send(wire::Writer{}.u8(transport::client_world_receipt)
                    .varuint(0).varuint(missed.tick).bytes);
    const auto next = pooled.consume(pooled.session.tick());
    require(next.size() == 1, "Pooled successor stopped after its recovery barrier");
    missed.apply(next.front());
    require(missed.tick == 4 + phase && missed.records_read == 0,
            "Pooled successor duplicated its recovered baseline on the next tick");
  }
}
void unconfirmed_projection_resume(florr::app::Sessions& sessions) {
  using Step = florr::app::ProjectionStep;
  for (unsigned phase = 0; phase <= 3; ++phase) {
    Client primary(sessions);
    const auto identity = primary.identify();
    const auto token = primary.connection_token;
    // Cross the original start page first: the spawn itself is also a
    // projection whose confirmation state must survive the physical close.
    require(primary.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
            "Ready request produced an out-of-band reply");
    RetainedWorld retained;
    // The original client keeps the start page's Garden asset across the
    // spawn delta; the local consumer starts from that same retained state.
    retained.map_id = 1;
    retained.seed = 1;
    {
      const auto spawn = primary.consume(primary.session.tick());
      require(spawn.size() == 1, "Ready spawn did not publish one snapshot");
      retained.apply(spawn.front());
      require(retained.view_flags == 0 && retained.players.contains(32769) &&
                  retained.follow == 32769,
              "Ready spawn did not install the player and clear the start-page gate");
    }
    primary.send(batch(0, {{2, client_command::initialize, {}},
                           {3, client_command::initialize, {}},
                           {4, client_command::initialize, {}}}));
    if (phase) {
      primary.send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(2).bytes);
    }
    auto already_read = retained;
    // Deliver to just one consumer without acknowledging. The missed consumer
    // needs replay; the other must skip the very same delta/delete/full reuse.
    for (unsigned step = 1; step <= phase; ++step) {
      const auto emitted = primary.consume(primary.session.project(static_cast<Step>(step)));
      already_read.apply(emitted.front());
    }
    primary.session.disconnect();
    Client resumed(sessions);
    const auto result =
        resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes);
    require(!result.close, "Recovery replayed reliable identity/profile effects");
    const auto logical = resumed.consume(result);
    // Original projection ticks plus a fresh heartbeat let both consumers
    // converge, even when the publisher and pooled socket race each other.
    require(logical.size() == (phase ? phase + 1 : 1),
            "Recovery did not replay one frame per unconfirmed projection");
    std::vector<std::uint32_t> replayed_deleted;
    for (const auto& frame : logical) {
      retained.apply(frame);
      already_read.apply(frame);
      if (phase) {
        require(already_read.records_read == 0 && already_read.deleted.empty(),
                "An already-read projection was applied twice on socket resume");
      }
      replayed_deleted.insert(replayed_deleted.end(), retained.deleted.begin(),
                              retained.deleted.end());
    }
    // Phase 0 has no unconfirmed projection to replay, so the resume is one
    // empty tick; each later phase replays one committed frame per projection.
    const auto expected_tick = 3u + phase;
    const auto tick_message =
        "Resume did not replay its pending projections with the retained request ACK (" +
        std::to_string(retained.tick) + " != " + std::to_string(expected_tick) + ", ack " +
        std::to_string(retained.request_ack) + ", map " + std::to_string(retained.map_id) +
        ", seed " + std::to_string(retained.seed) + ")";
    require(retained.tick == expected_tick && retained.request_ack == 4 && retained.map_id == 1 &&
                retained.seed == 1,
            tick_message.c_str());
    const auto expected_handle = phase >= 3 ? 65537u : 32769u;
    const auto expected_x = phase >= 3 ? 20616.f : phase ? 20896.f : 20736.f;
    const auto expected_y = phase >= 3 ? 24360.f : phase ? 24400.f : 24320.f;
    require(retained.camera_x == expected_x && retained.camera_y == expected_y,
            "Recovery camera did not match the authoritative position");
    if (phase == 2) {
      require(retained.players.empty() && retained.follow == 0 &&
                  replayed_deleted == std::vector<std::uint32_t>{32769},
              "Missed deletion retained a player or stale camera reference");
    } else {
      require(
          retained.players.size() == 1 && retained.players.contains(expected_handle) &&
              retained.follow == expected_handle &&
              retained.players.at(expected_handle).x == expected_x &&
              retained.players.at(expected_handle).y == expected_y &&
              retained.players.at(expected_handle).parent == 32771,
          "Missed projection did not recover the authoritative generation, position, parent and view");
      if (phase == 3) {
        require(replayed_deleted == std::vector<std::uint32_t>{32769},
                "Reuse recovery omitted the obsolete generation deletion");
      }
    }
    require(resumed.session.diagnostic().find("\"resyncCount\":1,") != std::string::npos &&
                resumed.session.diagnostic().find("\"acceptedRequests\":4,") != std::string::npos,
            "Projection recovery repeated accepted requests or lacked diagnostics");
    const auto recovery_tick = retained.tick;
    resumed.send(
        wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(recovery_tick).bytes);
    resumed.session.disconnect();
    Client confirmed(sessions);
    const auto confirmed_frames = confirmed.consume(
        confirmed.send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes));
    require(confirmed_frames.size() == 1, "Confirmed resume emitted duplicate reliable commands");
    retained.apply(confirmed_frames.front());
    require(retained.tick == recovery_tick + 1 && retained.request_ack == 4 &&
                retained.deleted.empty() && retained.records_read == 0 &&
                confirmed.session.diagnostic().find("\"resyncCount\":1,") != std::string::npos,
            "A confirmed projection was unnecessarily replayed");
    Client independent(sessions);
    require(independent.identify(identity) == identity && independent.tick_ack() == 0 &&
                independent.session.diagnostic().find("\"resyncCount\":0,") != std::string::npos,
            "One connection's pending projection polluted a fresh logical baseline");
  }
}
void profile_pending_projection_resume(florr::app::Sessions& sessions) {
  for (const bool confirmed_spawn : {false, true}) {
    const auto nickname = confirmed_spawn ? "ReplayDelta" : "ReplayBuild";
    Client primary(sessions);
    primary.identify();
    const auto token = primary.connection_token;
    require(primary.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
            "Ready request produced an out-of-band reply");
    RetainedWorld retained;
    retained.map_id = 1;
    retained.seed = 1;
    const auto spawn = primary.consume(primary.session.tick());
    require(spawn.size() == 1, "Ready spawn did not publish one snapshot");
    retained.apply(spawn.front());
    if (confirmed_spawn) {
      primary.send(wire::Writer{}.u8(transport::client_world_receipt).varuint(0).varuint(2).bytes);
    }
    // Leave a profile delivery and a projection unconfirmed together. Resume
    // prepends the profile to either a full rebuild or retained delta replay.
    const auto named = primary.consume(primary.send(
        batch(0, {{2, client_command::nickname, wire::Writer{}.cstring(nickname).bytes}})));
    require(named.size() == 1 && reliable_profile(named.front()).nickname == nickname,
            "Profile delivery was not pending before reconnect");
    (void)primary.consume(primary.session.project(florr::app::ProjectionStep::delta));
    primary.session.disconnect();

    Client resumed(sessions);
    const auto result =
        resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes);
    require(!result.close && result.frames.size() == (confirmed_spawn ? 3u : 2u),
            "Resume omitted the pending profile or world projections");
    // This client starts with a fresh codec and consumes every wire frame in
    // actual delivery order. Encoding before prepending the profile corrupts
    // its epoch and the following snapshot, even though opcodes still match.
    const auto logical = resumed.consume(result);
    require(reliable_profile(logical.front()).nickname == nickname,
            "Resume codec order corrupted the pending profile");
    for (std::size_t index = 1; index < logical.size(); ++index) {
      retained.apply(logical[index]);
    }
    require(retained.request_ack == 2 && retained.players.contains(32769) &&
                retained.players.at(32769).x == 20896 && retained.players.at(32769).y == 24400 &&
                retained.camera_x == 20896 && retained.camera_y == 24400,
            "Resume codec order corrupted the rebuilt or replayed projection");
    const auto next = resumed.consume(resumed.session.tick());
    require(next.size() == 1, "Resume stopped publishing after the replay");
    retained.apply(next.front());
  }
}
void ready_before_spawn_resume(florr::app::Sessions& sessions) {
  Client primary(sessions);
  primary.identify();
  const auto token = primary.connection_token;
  require(primary.send(batch(0, {{1, client_command::ready, {1}}})).frames.empty(),
          "Ready request produced an out-of-band reply");
  // Disconnect after the authoritative transition but before its spawn tick is
  // committed. An unconfirmed resume must rebuild the spawned world once, and
  // the following publisher tick must not duplicate the player full record.
  primary.session.disconnect();
  Client resumed(sessions);
  const auto rebuild = resumed.consume(
      resumed.send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes));
  require(rebuild.size() == 1, "Unconfirmed Ready resume did not rebuild one world");
  RetainedWorld retained;
  retained.apply(rebuild.front());
  require(retained.players.contains(32769) && retained.follow == 32769 &&
              retained.view_flags == 0 && retained.map_id == 1,
          "Ready resume rebuild did not install the spawned world");
  const auto next = resumed.consume(resumed.session.tick());
  require(next.size() == 1, "Spawned resume stopped publishing");
  retained.apply(next.front());
  require(retained.players.size() == 1 && retained.records_read == 0,
          "Spawn was duplicated after the rebuild already installed the player");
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
}  // namespace
int main() {
  try {
    TemporaryDirectory temporary;
    florr::store::Guests guests(temporary.path / "guests.sqlite");
    florr::app::Sessions sessions(guests);
    request_boundaries();
    swap_equipment_session(sessions);
    nickname_session(sessions, guests);
    talent_session(sessions, guests);
    chat_session(sessions);
    idle_renderer_session(sessions);
    input_button_boundaries_session(sessions);
    reliable_session(sessions);
    unsupported_passkey_session(sessions);
    physical_resume(sessions);
    projection_lifecycle(sessions);
    world_receipts(sessions);
    pooled_resume_projection_order(sessions);
    pooled_publisher_handoff(sessions);
    unconfirmed_projection_resume(sessions);
    profile_pending_projection_resume(sessions);
    ready_before_spawn_resume(sessions);
    rejected_identification(sessions);
    std::cout
        << "Reliable requests, ACK boundaries, pooled physical recovery and protocol rejection passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
