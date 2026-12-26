#include "app/session.hpp"
#include "test_world.hpp"
#include "app/world_router.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "wire/identity.hpp"
#include "wire/localized_chat.hpp"
#include "wire/player_settings.hpp"
#include "wire/protocol.hpp"
#include "wire/reader.hpp"
#include "wire/reliable.hpp"
#include "wire/requests.hpp"
#include "wire/social.hpp"
#include "wire/writer.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace app = florr::app;
namespace core = florr::core;
namespace wire = florr::wire;
namespace world = florr::world;
namespace transport = wire::protocol::transport;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
using Bytes = std::vector<std::uint8_t>;
namespace {
void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("world-social-session-" + std::to_string(
          std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directories(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};
struct Message {
  std::string text, sender, guild_tag, whisper_target;
  std::uint32_t key{};
  std::vector<std::string> arguments;
  std::array<std::uint8_t, 3> color{};
  std::uint32_t channel{};
  std::uint32_t sender_id{}, bubble_region{}, bubble_flower{}, level{};
  std::optional<core::Vec2> bubble_position;
  bool chat{};
};
struct Consumer {
  std::uint32_t tick{}, ack{};
  std::vector<Message> messages;
  std::optional<wire::PlayerSettings> settings;
  bool localized(std::string_view key, const std::vector<std::string>& arguments = {}) const {
    const auto id = wire::chat_key_id(key);
    return std::any_of(messages.begin(), messages.end(), [&](const Message& message) {
      return message.key == id && message.arguments == arguments;
    });
  }
  bool has(std::string_view fragment) const {
    return std::any_of(messages.begin(), messages.end(), [&](const Message& message) {
      return message.text.find(fragment) != std::string::npos;
    });
  }
  std::size_t count(std::string_view fragment) const {
    return static_cast<std::size_t>(std::count_if(messages.begin(), messages.end(),
        [&](const Message& message) { return message.text.find(fragment) != std::string::npos; }));
  }
  const Message& message(std::string_view text) const {
    const auto found = std::find_if(messages.begin(), messages.end(),
        [&](const Message& value) { return value.text == text; });
    if (found == messages.end()) throw std::runtime_error("Missing chat message " + std::string(text));
    return *found;
  }
  void command(std::uint32_t id, wire::Reader& reader, bool apply) {
    if (id == server_command::notice) {
      Message message;
      message.text = reader.cstring();
      for (auto& component : message.color) component = reader.u8();
      if (apply) messages.push_back(std::move(message));
    } else if (id == server_command::localized_notice) {
      Message message;
      message.key = reader.varuint();
      const auto count = reader.varuint();
      for (std::uint32_t index = 0; index < count; ++index) {
        const auto tag = reader.varuint();
        if (tag == 11) message.arguments.push_back(reader.cstring());
        else if (tag == 3) message.arguments.push_back(std::to_string(reader.varuint() / 2));
        else throw std::runtime_error("Unexpected social localization argument");
      }
      for (auto& component : message.color) component = reader.u8();
      if (apply) messages.push_back(std::move(message));
    } else if (id == 76) {
      Message message;
      message.chat = true;
      (void)reader.u8();
      message.channel = reader.varuint();
      require(reader.varuint() == 0, "Player chat must use a literal body variant");
      message.text = reader.cstring();
      require(reader.varuint() == 0, "Player chat must use a literal sender variant");
      message.sender = reader.cstring();
      message.guild_tag = reader.cstring();
      message.sender_id = reader.u32();
      (void)reader.cstring();
      if (reader.u8()) message.bubble_position = core::Vec2{reader.f32(), reader.f32()};
      message.bubble_region = reader.u32();
      message.bubble_flower = reader.u32();
      message.level = reader.varuint();
      message.whisper_target = reader.cstring();
      if (apply) messages.push_back(std::move(message));
    } else if (id == server_command::identity) {
      (void)reader.cstring();
    } else if (id == server_command::settings) {
      const auto size = reader.varuint();
      const auto payload = wire::Writer{}.varuint(size).append(reader.take(size)).bytes;
      auto update = wire::parse_player_settings(payload);
      if (apply) settings = std::move(update);
    } else if (id == server_command::profile ||
               id == server_command::initialize || id == server_command::passkey_challenge) {
      (void)reader.take(reader.varuint());
    } else if (id == server_command::warp_start || id == server_command::warp_end) {
      // Cross-map ownership changes also terminate the original warp overlay.
    } else {
      throw std::runtime_error("Unknown social test command " + std::to_string(id));
    }
  }
  void apply(const Bytes& frame) {
    wire::Reader reader(frame);
    const auto opcode = reader.u8();
    if (opcode == transport::server_reliable) {
      require(reader.varuint() == 0, "Social reliable epoch changed");
      const auto encoded = reader.take(reader.remaining());
      Bytes body(encoded.begin(), encoded.end());
      wire::transform_reliable_body(body);
      wire::Reader commands(body);
      while (!commands.empty()) {
        require(commands.varuint() != 0, "Social reliable sequence cannot be zero");
        command(commands.varuint(), commands, true);
      }
    } else if (opcode == transport::world_snapshot) {
      require(reader.varuint() == 0, "Social snapshot epoch changed");
      const auto incoming_tick = reader.varuint();
      ack = std::max(ack, reader.varuint());
      const bool fresh = incoming_tick > tick;
      tick = std::max(tick, incoming_tick);
      // The projection is explicitly length-delimited; this social consumer
      // need not duplicate the entity parser to reach native embedded effects.
      (void)reader.take(reader.varuint());
      (void)reader.take(transport::snapshot_trailer_bytes);
      while (const auto tag = reader.varuint()) {
        require(tag == incoming_tick + 1, "Social effect did not retain its snapshot tick");
        command(reader.varuint(), reader, fresh);
      }
      require(reader.u8() == 0 && reader.u8() == 0 && reader.varuint() == 0 && reader.empty(),
              "Social snapshot trailer changed");
    } else if (opcode == transport::connection_token) {
      (void)reader.cstring();
      require(reader.empty(), "Resume token frame has trailing fields");
    } else {
      throw std::runtime_error("Unexpected social frame " + std::to_string(opcode));
    }
  }
};
Bytes request(std::uint32_t sequence, std::uint32_t command, const Bytes& payload) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  wire::transform_reliable_body(body);
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
}
struct Client {
  app::Session session;
  wire::Codec codec;
  Consumer consumer;
  std::string identity, connection_token;
  std::uint32_t sequence{};
  explicit Client(app::Sessions& sessions) : session(sessions) {}
  std::vector<Bytes> consume(const app::Result& result) {
    require(!result.close, result.reason.empty() ? "Social session unexpectedly closed" : result.reason.c_str());
    std::vector<Bytes> frames;
    for (const auto& encoded : result.frames) {
      auto frame = codec.decode_server(encoded);
      consumer.apply(frame);
      frames.push_back(std::move(frame));
    }
    return frames;
  }
  app::Result send(const Bytes& frame) { return session.receive(codec.encode_client(frame)); }
  void identify(std::string token) {
    identity = std::move(token);
    const auto result = send(wire::Writer{}.u8(transport::guest_hello)
        .cstring(wire::identity_build).cstring(identity).cstring(wire::identity_build).bytes);
    require(result.frames.size() == 3, "Social identification omitted the native baseline");
    const auto frames = consume(result);
    wire::Reader token_frame(frames.back());
    require(token_frame.u8() == transport::connection_token, "Missing social resume token");
    connection_token = token_frame.cstring();
    receipt();
  }
  void resume(const std::string& token) {
    connection_token = token;
    consume(send(wire::Writer{}.u8(transport::resume_hello).cstring(token).bytes));
  }
  Bytes chat_frame(std::uint32_t request_sequence, std::string_view message,
                   std::uint32_t channel = 0, std::string_view target = {}) {
    return request(request_sequence, client_command::chat,
        wire::Writer{}.cstring(message).varuint(channel).cstring(target).bytes);
  }
  void chat(std::string_view message, std::uint32_t channel = 0, std::string_view target = {}) {
    consume(send(chat_frame(++sequence, message, channel, target)));
  }
  void control(std::uint32_t command, const Bytes& payload = {}) {
    consume(send(request(++sequence, command, payload)));
  }
  void settings(const wire::PlayerSettings& update) {
    const auto command = wire::player_settings_command(update);
    wire::Reader fields(command);
    require(fields.varuint() == server_command::settings, "Invalid settings request fixture");
    const auto payload = fields.take(fields.remaining());
    control(client_command::settings, Bytes(payload.begin(), payload.end()));
  }
  std::vector<Bytes> poll(bool acknowledge = true) {
    auto frames = consume(session.tick());
    if (acknowledge) receipt();
    return frames;
  }
  void receipt() {
    if (consumer.tick) consume(send(wire::Writer{}.u8(transport::client_world_receipt)
        .varuint(0).varuint(consumer.tick).bytes));
  }
};
std::unique_ptr<Client> named(app::Sessions& sessions, florr::store::Guests& guests,
                              const std::string& name, std::uint32_t experience = 1000000) {
  const auto token = guests.identify("").token;
  require(guests.set_name(token, name).committed, "Cannot name social fixture account");
  if (experience) guests.record_mob_defeat(token, "social-level:" + token, 1, 0, experience);
  auto result = std::make_unique<Client>(sessions);
  result->identify(token);
  return result;
}
void clear(std::initializer_list<Client*> clients) {
  for (auto* client : clients) { client->poll(); client->consumer.messages.clear(); }
}
void drain(std::initializer_list<Client*> clients) {
  for (auto* client : clients) client->poll();
}
void enter(world::WorldInstance& world, std::initializer_list<Client*> clients) {
  for (auto* client : clients) client->control(client_command::ready, {1});
  world.step(.05);
  drain(clients);
}
std::optional<wire::SocialSquadProjection> squad_update(const std::vector<Bytes>& frames,
                                                       std::uint32_t* handle = nullptr) {
  std::optional<wire::SocialSquadProjection> result;
  for (const auto& frame : frames) {
    wire::Reader reader(frame);
    if (reader.u8() != transport::world_snapshot) continue;
    (void)reader.varuint();
    (void)reader.varuint();
    (void)reader.varuint();
    wire::Reader projection(reader.take(reader.varuint()));
    const auto deleted = projection.varuint();
    (void)projection.take(transport::snapshot_deletion_prefix_bytes + deleted * 4 +
                          transport::snapshot_entity_prefix_bytes);
    const auto entity = projection.u32();
    if (!entity || projection.u8() != wire::protocol::entity_header::xor_mask ||
        projection.varuint() != wire::protocol::tags::end ||
        (projection.varuint() ^ wire::protocol::tags::xor_mask) !=
            wire::protocol::entity_field::squad_member_flowers) continue;
    wire::SocialSquadProjection value;
    const auto indexed = [&](auto& values, auto read) {
      for (auto& item : values) {
        require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
                "Squad projection skipped an indexed member");
        item = read();
      }
      require(projection.varuint() == wire::protocol::tags::end,
              "Squad projection exceeded its native member capacity");
    };
    indexed(value.member_flowers, [&] { return projection.u32(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
            "Squad member IDs did not follow flower handles");
    indexed(value.member_ids, [&] { return projection.u32(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
            "Squad member names did not follow IDs");
    indexed(value.member_names, [&] { return projection.cstring(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
            "Squad guild tags did not follow names");
    indexed(value.member_guild_tags, [&] { return projection.cstring(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
            "Squad member flags did not follow guild tags");
    indexed(value.member_flags, [&] { return projection.u8(); });
    require(projection.varuint() == wire::protocol::tags::end,
            "Squad projection contained an unexpected field");
    result = std::move(value);
    if (handle) *handle = entity;
  }
  return result;
}

void channel_delivery(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  auto eve = named(sessions, guests, "Evelyn");
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("你好🌻 literal {#not-a-format}");
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.has("你好🌻") && bob->consumer.has("你好🌻") && eve->consumer.has("你好🌻"),
          "Local chat did not reach nearby logical sessions");
  require(alice->consumer.message("你好🌻 literal {#not-a-format}").sender_id == 32770,
          "Own chat must identify the view entity for the native yellow sender name");
  bool structured{};
  for (const auto& message : bob->consumer.messages) {
    if (message.chat && message.text.find("你好🌻") != std::string::npos) {
      structured = true;
      require(message.guild_tag.empty() && message.sender_id != 0 && message.sender_id != 32770 &&
                  message.sender == "Alice" && message.channel == 0,
              "Native chat exposed a bearer or lost sender/channel metadata");
    }
  }
  require(structured, "Player chat must reach the original structured chat consumer");
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("private-one", 3, "Bobby");
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.has("private-one") && bob->consumer.has("private-one") && !eve->consumer.has("private-one"),
          "Whisper leaked to a nearby unrelated account");
  require(alice->consumer.message("private-one").sender_id == 32770,
          "The outgoing whisper echo must also use the local view identity");
  bob->chat("private-reply", 3, "Alice");
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.has("private-reply") && !eve->consumer.has("private-reply"),
          "Whisper reply did not retain its recipient scope");
  require(guests.set_blocked(bob->identity, alice->identity, true).committed,
          "Cannot prepare blocked account");
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("blocked-local");
  alice->chat("blocked-private", 3, "Bobby");
  drain({alice.get(), bob.get(), eve.get()});
  require(!bob->consumer.has("blocked-local") && !bob->consumer.has("blocked-private") &&
              eve->consumer.has("blocked-local") && !eve->consumer.has("blocked-private"),
          "Block list did not filter local and private chat independently");
  require(guests.set_blocked(bob->identity, alice->identity, false).committed,
          "Cannot clear blocked account");
  clear({alice.get(), bob.get(), eve.get()});
  const auto duplicate = alice->chat_frame(++alice->sequence, "exactly-once", 5);
  alice->consume(alice->send(duplicate));
  alice->consume(alice->send(duplicate));
  drain({alice.get(), bob.get(), eve.get()});
  require(bob->consumer.count("exactly-once") == 1 && eve->consumer.count("exactly-once") == 1 &&
              alice->consumer.ack == alice->sequence,
          "Repeated reliable chat duplicated its effect or blocked the cumulative receipt");
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("public-id-private", 3, core::sha256_hex("passkey-user/1:" + bob->identity));
  alice->chat("bearer-is-not-a-target", 3, bob->identity);
  drain({alice.get(), bob.get(), eve.get()});
  require(bob->consumer.has("public-id-private") && !bob->consumer.has("bearer-is-not-a-target") &&
              !eve->consumer.has("public-id-private"),
          "Whisper targets confused a public account ID with its secret bearer");
  bob->session.disconnect();
  alice->chat("offline-private", 3, "Bobby");
  drain({alice.get(), eve.get()});
  Client returned(sessions);
  returned.identify(bob->identity);
  returned.poll();
  require(!returned.consumer.has("offline-private") && !eve->consumer.has("offline-private"),
          "An offline whisper was leaked or delivered as fresh chat after a new login");
}

world::GardenMap map(std::string_view id);

void slash_text_and_admin_broadcast(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = florr::test::current_catalog();
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  app::WorldRouter router(garden, catalog);
  router.register_map(std::make_shared<const world::GardenMap>(map("desert")));
  app::Sessions sessions(guests, &garden, "social-test/1", &router);
  auto alice = named(sessions, guests, "Alice");
  {
    sqlite3* db{};
    require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open admin fixture");
    const auto promoted = sqlite3_exec(db, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
    sqlite3_close(db);
    require(promoted == SQLITE_OK, "Cannot promote broadcast fixture");
  }
  auto bob = named(sessions, guests, "Bobby");
  auto eve = named(sessions, guests, "Evelyn");
  const auto remote_account = eve->session.account();
  require(router.select_start_map(remote_account, "desert"), "Cannot select the remote map");
  eve->poll();
  eve->control(client_command::ready, {1});
  router.step(0.05);
  eve->poll();
  const auto* remote = eve->session.active_world();
  const auto* player = remote ? remote->players().find_account(remote_account) : nullptr;
  require(remote && remote->map().map_id() == "desert" && player &&
              player->phase == florr::sim::PlayerPhase::alive,
          "Cannot prepare cross-map broadcast recipient");
  wire::PlayerSettings silent;
  silent.local_chat = false;
  eve->settings(silent);
  clear({alice.get(), bob.get(), eve.get()});

  bob->chat("/guild-create Accidental AC");
  const auto ignored = "/guild-create Legacy LG";
  bob->control(client_command::chat_command, wire::Writer{}.cstring(ignored).bytes);
  drain({alice.get(), bob.get(), eve.get()});
  require(!guests.guild(bob->identity) && bob->consumer.ack == bob->sequence &&
              alice->consumer.message("/guild-create Accidental AC").chat &&
              !alice->consumer.has(ignored) && !bob->consumer.has(ignored),
          "Slash chat executed a command or an ignored text event failed to ACK");
  wire::Writer records;
  records.varuint(++bob->sequence).varuint(client_command::chat_command).cstring(ignored);
  records.varuint(++bob->sequence).varuint(client_command::guild_create).cstring("Native").cstring("NT");
  wire::transform_reliable_body(records.bytes);
  bob->consume(bob->send(wire::Writer{}.u8(transport::client_reliable).varuint(0)
                             .append(records.bytes).bytes));
  drain({bob.get()});
  const auto guild = guests.guild(bob->identity);
  require(guild && guild->name == "Native" && bob->consumer.ack == bob->sequence,
          "The ignored text event interrupted a subsequent guild event in the same batch");

  clear({alice.get(), bob.get(), eve.get()});
  bob->chat("!all ordinary");
  alice->chat("!all announcement");
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.message("!all ordinary").chat && !eve->consumer.has("ordinary"),
          "A non-administrator used the broadcast prefix");
  for (const auto* recipient : {alice.get(), bob.get(), eve.get()}) {
    const auto& message = recipient->consumer.message("[ADMIN] Alice: announcement");
    require(!message.chat && message.color == std::array<std::uint8_t, 3>{255, 0, 0},
            "Administrator !all did not send the original red server-wide notice");
  }
}

void squads_and_guilds(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  auto eve = named(sessions, guests, "Evelyn");
  auto dana = named(sessions, guests, "Dana");
  auto fifth = named(sessions, guests, "Fifth");
  enter(world, {alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Evelyn").bytes);
  eve->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Dana").bytes);
  dana->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
  drain({alice.get(), bob.get(), fifth.get()});
  require(alice->consumer.localized("Chat/Squad/Created") &&
              alice->consumer.localized("Chat/Squad/InviteSent", {"Bobby"}) &&
              alice->consumer.localized("Chat/Squad/MemberJoined", {"Bobby"}) &&
              alice->consumer.localized("Chat/CommandError/SquadFull") &&
              bob->consumer.localized("UI/Squad/Invited2", {"Alice"}) &&
              bob->consumer.localized("Chat/Squad/Joined") &&
              !fifth->consumer.localized("Chat/Squad/MemberJoined", {"Bobby"}),
          "Squad membership notices lost their recipient or localized arguments");
  clear({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
  bob->chat("squad-only", 1);
  drain({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
  require(alice->consumer.has("squad-only") && eve->consumer.has("squad-only") &&
              dana->consumer.has("squad-only") && !fifth->consumer.has("squad-only"),
          "Squad channel or the four-seat limit is incorrect");
  eve->control(client_command::squad_leave);
  drain({alice.get(), bob.get(), eve.get(), dana.get()});
  require(eve->consumer.localized("Chat/Squad/Left") &&
              bob->consumer.localized("Chat/Squad/MemberLeft", {"Evelyn"}),
          "Squad departure did not notify the departing player and squad");
  clear({alice.get(), bob.get(), eve.get(), dana.get()});
  dana->chat("after-leave", 1);
  drain({alice.get(), bob.get(), eve.get(), dana.get()});
  require(alice->consumer.has("after-leave") && !eve->consumer.has("after-leave"),
          "A former squad member retained private squad delivery");

  // Exercise the durable guild through the same authenticated command stream.
  const auto low_token = guests.identify("").token;
  require(guests.set_name(low_token, "LowLevel").committed, "Cannot name low-level fixture");
  Client low(sessions);
  low.identify(low_token);
  low.control(client_command::guild_create, wire::Writer{}.cstring("TooEarly").cstring("TE").bytes);
  drain({&low});
  require(!guests.guild(low_token) &&
              low.consumer.localized("Chat/CommandError/MustLevelToCreateGuild", {"25"}),
          "A guest bypassed the guild creation level requirement");
  fifth->control(client_command::guild_create, wire::Writer{}.cstring("Flowers").cstring("FL").bytes);
  fifth->control(client_command::guild_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::guild_accept);
  drain({alice.get(), bob.get(), fifth.get()});
  require(fifth->consumer.localized("Chat/Guild/Created") &&
              fifth->consumer.localized("Chat/Guild/InviteSent") &&
              fifth->consumer.localized("Chat/Guild/PlayerJoined", {"Bobby"}) &&
              bob->consumer.localized("Chat/Guild/Invited", {"Flowers"}) &&
              bob->consumer.localized("Chat/Guild/Welcome") &&
              !alice->consumer.localized("Chat/Guild/PlayerJoined", {"Bobby"}),
          "Guild invitation, membership or scope lost in localized notices");
  clear({alice.get(), bob.get(), fifth.get()});
  bob->chat("guild-only", 2);
  drain({alice.get(), bob.get(), fifth.get()});
  require(fifth->consumer.has("guild-only") && !alice->consumer.has("guild-only"),
          "Guild chat escaped its persisted membership");
  bob->control(client_command::guild_motd, wire::Writer{}.cstring("denied").bytes);
  drain({bob.get()});
  require(guests.guild(fifth->identity)->motd.empty() &&
              bob->consumer.localized("Chat/CommandError/MustBeLeaderToDoThat"),
          "A guild member changed the leader-only MOTD or missed the rejection");
  std::string long_motd;
  for (unsigned index = 0; index < 220; ++index) long_motd += "花";
  fifth->control(client_command::guild_motd, wire::Writer{}.cstring(long_motd).bytes);
  drain({fifth.get(), bob.get()});
  require(guests.guild(fifth->identity)->motd == long_motd &&
              fifth->consumer.localized("Chat/Guild/MOTDUpdated"),
          "A valid long Unicode MOTD must persist and project without truncation");
  fifth->control(client_command::guild_invite, wire::Writer{}.cstring("Evelyn").bytes);
  eve->control(client_command::guild_accept);
  drain({fifth.get(), eve.get()});
  require(guests.guild(eve->identity) && guests.guild(eve->identity)->id == guests.guild(fifth->identity)->id,
          "The native guild accept request did not consume its invitation");
  fifth->control(client_command::guild_kick, wire::Writer{}.cstring("Evelyn").bytes);
  drain({fifth.get(), eve.get(), bob.get()});
  require(!guests.guild(eve->identity) && fifth->consumer.localized("Chat/Guild/Kicked") &&
              eve->consumer.localized("Chat/Guild/Left") &&
              bob->consumer.localized("Chat/Guild/PlayerLeft", {"Evelyn"}),
          "The native guild kick did not remove and notify the member and guild");
  fifth->control(client_command::guild_transfer, wire::Writer{}.cstring("Bobby").bytes);
  fifth->control(client_command::guild_leave);
  drain({bob.get(), fifth.get()});
  const auto guild = guests.guild(bob->identity);
  require(fifth->consumer.localized("Chat/Guild/LeadershipTransferred") &&
              bob->consumer.localized("Chat/Guild/NewLeader", {"Bobby"}) &&
              bob->consumer.localized("Chat/Guild/PlayerLeft", {"Fifth"}) &&
              fifth->consumer.localized("Chat/Guild/Left"),
          "Guild leadership transfer and departure lost their native notices");
  require(guild && guild->leader == bob->identity && guild->members.size() == 1 &&
              !guests.guild(fifth->identity),
          "Guild transfer and former-leader leave did not commit atomically");
  require(alice->consumer.ack == alice->sequence && bob->consumer.ack == bob->sequence &&
              fifth->consumer.ack == fifth->sequence,
          "Native social controls did not advance their cumulative request receipts");
}

void singleton_squads(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  auto eve = named(sessions, guests, "Evelyn");
  auto dana = named(sessions, guests, "Dana");
  auto fifth = named(sessions, guests, "Fifth");
  enter(world, {alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Dana").bytes);
  dana->control(client_command::squad_accept);
  // A dissolved squad must not hold its last member or any unaccepted invites.
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Evelyn").bytes);
  bob->control(client_command::squad_leave);
  dana->control(client_command::squad_leave);
  clear({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
  alice->chat("singleton-is-solo", 1);
  eve->control(client_command::squad_accept);
  drain({alice.get(), eve.get()});
  require(alice->consumer.localized("Chat/SquadChannelNotInSquad") && eve->consumer.localized("Chat/Squad/Error/InviteExpired"),
          "The last squad member or an invitation retained a dissolved squad");
  fifth->control(client_command::squad_invite, wire::Writer{}.cstring("Alice").bytes);
  alice->control(client_command::squad_accept);
  clear({alice.get(), fifth.get()});
  fifth->chat("new-squad-after-dissolution", 1);
  drain({alice.get(), fifth.get()});
  require(alice->consumer.has("new-squad-after-dissolution"),
          "The last former squad member could not be invited to a new squad");
}

void settings_filtering_and_restart(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const florr::store::SocialSettings disabled{false, false, false, false, false, false};
  const florr::store::SocialSettings enabled{false, true, true, true, true, true};
  std::string alice_identity, bob_identity, eve_identity;
  wire::PlayerSettings disable;
  disable.receive_squad_invites = false;
  disable.local_chat = false;
  disable.whispers = false;
  disable.squad_chat = false;
  disable.guild_chat = false;
  {
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    auto alice = named(sessions, guests, "Alice");
    auto bob = named(sessions, guests, "Bobby");
    auto eve = named(sessions, guests, "Evelyn");
    enter(world, {alice.get(), bob.get(), eve.get()});
    alice_identity = alice->identity; bob_identity = bob->identity; eve_identity = eve->identity;
    bob->settings(disable);
    clear({alice.get(), bob.get(), eve.get()});
    require(guests.social_settings(bob_identity) == disabled,
            "Native settings did not persist the requested social flags");
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
    drain({alice.get(), bob.get()});
    require(alice->consumer.localized("Chat/CommandError/TargetNotFound") && !bob->consumer.localized("UI/Squad/Invited2", {"Alice"}),
            "Disabled squad invitations still reached their recipient");
    wire::PlayerSettings invitations;
    invitations.receive_squad_invites = true;
    bob->settings(invitations);
    require(!guests.social_settings(bob_identity).local_chat &&
                !guests.social_settings(bob_identity).whispers &&
                !guests.social_settings(bob_identity).squad_chat &&
                !guests.social_settings(bob_identity).guild_chat,
            "A sparse invitation setting reset unrelated disabled chat flags");
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
    bob->control(client_command::squad_accept);
    alice->control(client_command::guild_create, wire::Writer{}.cstring("Settings").cstring("ST").bytes);
    alice->control(client_command::guild_invite, wire::Writer{}.cstring("Bobby").bytes);
    bob->control(client_command::guild_accept);
    invitations.receive_squad_invites = false;
    bob->settings(invitations);
    clear({alice.get(), bob.get(), eve.get()});
    alice->chat("muted-local");
    alice->chat("muted-squad", 1);
    alice->chat("muted-guild", 2);
    alice->chat("muted-whisper", 3, "Bobby");
    bob->chat("disabled-outgoing-whisper", 3, "Alice");
    bob->chat("disabled-outgoing-guild", 2);
    eve->chat("unmuted-map", 4);
    eve->chat("unmuted-global", 5);
    drain({alice.get(), bob.get(), eve.get()});
    require(alice->consumer.has("muted-local") && alice->consumer.has("muted-squad") &&
                alice->consumer.has("muted-guild") && eve->consumer.has("muted-local") &&
                !bob->consumer.has("muted-local") && !bob->consumer.has("muted-squad") &&
                !bob->consumer.has("muted-guild") && !bob->consumer.has("muted-whisper") &&
                bob->consumer.has("unmuted-map") && bob->consumer.has("unmuted-global"),
            "Social recipient filters did not follow the native per-channel settings");
    require(bob->consumer.has("Enable whispers in settings") &&
                !alice->consumer.has("disabled-outgoing-whisper") &&
                alice->consumer.has("Whisper target is unavailable") &&
                alice->consumer.ack == alice->sequence && bob->consumer.ack == bob->sequence,
            "Disabled whispers lacked sender feedback, leaked a message or blocked request ACKs");
    require(bob->consumer.localized("Chat/GuildChannelDisabled") &&
                !alice->consumer.has("disabled-outgoing-guild"),
            "Disabled guild chat leaked a message or missed its native feedback");
  }
  {
    // Rebuild the logical session manager so these flags can only come from
    // persisted settings, independently of retained physical-socket state.
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    Client alice(sessions), bob(sessions), eve(sessions);
    alice.identify(alice_identity); bob.identify(bob_identity); eve.identify(eve_identity);
    enter(world, {&alice, &bob, &eve});
    require(bob.consumer.settings && bob.consumer.settings->receive_squad_invites == false &&
                bob.consumer.settings->local_chat == false && bob.consumer.settings->whispers == false &&
                bob.consumer.settings->squad_chat == false && bob.consumer.settings->guild_chat == false,
            "A fresh logical session did not restore native social settings in its baseline");
    clear({&alice, &bob, &eve});
    alice.chat("restored-muted-local");
    alice.chat("restored-muted-guild", 2);
    alice.chat("restored-muted-whisper", 3, "Bobby");
    alice.control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
    bob.chat("restored-disabled-outgoing", 3, "Alice");
    drain({&alice, &bob, &eve});
    require(!bob.consumer.has("restored-muted-local") && !bob.consumer.has("restored-muted-guild") &&
                !bob.consumer.has("restored-muted-whisper") && !bob.consumer.localized("UI/Squad/Invited2", {"Alice"}) &&
                bob.consumer.has("Enable whispers in settings") &&
                alice.consumer.localized("Chat/CommandError/TargetNotFound") &&
                !alice.consumer.has("restored-disabled-outgoing"),
            "Rebuilding logical sessions lost persisted chat filters or invitation preferences");
    wire::PlayerSettings enable;
    enable.receive_squad_invites = true; enable.local_chat = true; enable.whispers = true;
    enable.squad_chat = true; enable.guild_chat = true;
    bob.settings(enable);
    require(guests.social_settings(bob_identity) == enabled,
            "Enabling native social settings did not replace the disabled values");
    alice.control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
    bob.control(client_command::squad_accept);
    clear({&alice, &bob, &eve});
    alice.chat("enabled-local");
    alice.chat("enabled-squad", 1);
    alice.chat("enabled-guild", 2);
    eve.chat("enabled-incoming-whisper", 3, "Bobby");
    bob.chat("enabled-outgoing-whisper", 3, "Alice");
    drain({&alice, &bob, &eve});
    require(bob.consumer.has("enabled-local") && bob.consumer.has("enabled-squad") &&
                bob.consumer.has("enabled-guild") && bob.consumer.has("enabled-incoming-whisper") &&
                alice.consumer.has("enabled-outgoing-whisper") &&
                !eve.consumer.has("enabled-squad") && !eve.consumer.has("enabled-guild") &&
                alice.consumer.ack == alice.sequence && bob.consumer.ack == bob.sequence,
            "Enabling social settings did not restore scoped delivery, invitations and whisper sending");
  }
}

void native_request_boundaries() {
  struct Record { std::uint32_t command; Bytes payload; };
  const std::vector<Record> records{
      {client_command::chat_command, wire::Writer{}.cstring("/help").bytes},
      {client_command::guild_create, wire::Writer{}.cstring("Flowers").cstring("FL").bytes},
      {client_command::guild_invite, wire::Writer{}.cstring("Bobby").bytes},
      {client_command::guild_transfer, wire::Writer{}.cstring("Bobby").bytes},
      {client_command::guild_motd, wire::Writer{}.cstring("你好🌻").bytes},
      {client_command::guild_accept, {}},
      {client_command::guild_leave, {}},
      {client_command::guild_kick, wire::Writer{}.cstring("Bobby").bytes},
      {client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes},
      {client_command::squad_leave, {}},
      {client_command::squad_accept, {}},
      {client_command::squad_ignore, {}},
      {client_command::input, wire::Writer{}.varuint(0).f32(0).f32(0).u8(255).f32(1).bytes}};
  wire::Writer body;
  for (std::size_t i = 0; i < records.size(); ++i) {
    body.varuint(static_cast<std::uint32_t>(i + 1)).varuint(records[i].command).append(records[i].payload);
  }
  wire::transform_reliable_body(body.bytes);
  const auto parsed = wire::parse_client_requests(wire::Writer{}.u8(transport::client_reliable)
      .varuint(0).append(body.bytes).bytes);
  require(!parsed.opaque_tail && parsed.records.size() == records.size() &&
              parsed.max_complete_sequence() == records.size(),
          "Native social request boundaries hid a following movement request");
  for (std::size_t i = 0; i < records.size(); ++i) {
    require(parsed.records[i].command == records[i].command && parsed.records[i].payload == records[i].payload,
            "Native social request parser consumed another record's fields");
  }
}

void validation_and_flood(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  alice->chat(std::string("bad-") + char(0xc0) + char(0xaf));
  alice->chat(std::string(201, 'x'));
  alice->chat("invalid-channel", 99);
  drain({alice.get(), bob.get()});
  require(!bob->consumer.has("bad-") && !bob->consumer.has(std::string(20, 'x')) &&
              !bob->consumer.has("invalid-channel") && alice->consumer.ack == 3,
          "Invalid text/channel reached another player or stopped following requests");
  alice->chat("valid-after-invalid");
  drain({bob.get()});
  require(bob->consumer.has("valid-after-invalid"), "Invalid text poisoned the next valid request");
  for (unsigned i = 0; i < 40; ++i) alice->chat("flood-sample");
  drain({alice.get(), bob.get()});
  require(bob->consumer.count("flood-sample") <= 8 && alice->consumer.ack == alice->sequence,
          "Rate limiting failed or prevented reliable ACK progress");
}

void pooled_handoff(const std::filesystem::path& path) {
  for (const bool confirm_baseline : {false, true}) {
    florr::store::Guests guests(path.string() + (confirm_baseline ? ".confirmed" : ".unconfirmed"));
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    auto primary = named(sessions, guests, "Alice");
    if (!confirm_baseline) {
      // Fresh identity without a receipt exercises the rebuild path after the
      // first chat, while a confirmed identity uses retained-tick replay.
      primary->session.disconnect();
      auto replacement = std::make_unique<Client>(sessions);
      replacement->identity = primary->identity;
      const auto frames = replacement->consume(replacement->send(wire::Writer{}
          .u8(transport::guest_hello).cstring(wire::identity_build).cstring(primary->identity)
          .cstring(wire::identity_build).bytes));
      wire::Reader token(frames.back());
      require(token.u8() == transport::connection_token, "Missing fresh pooled fixture token");
      replacement->connection_token = token.cstring();
      primary = std::move(replacement);
    }
    Client pooled(sessions);
    pooled.identity = primary->identity;
    pooled.resume(primary->connection_token);
    pooled.consumer.tick = primary->consumer.tick;
    require(pooled.session.tick().frames.empty(), "Secondary physical socket published its own social stream");
    pooled.chat("handoff-message", 5);
    primary->poll(false);
    require(primary->consumer.count("handoff-message") == 1,
            "A request arriving on a pooled socket was not delivered by the publisher");
    Consumer already_read = primary->consumer;
    primary->session.disconnect();
    const auto replay = pooled.poll(false);
    require(pooled.consumer.count("handoff-message") == 1,
            "Publisher takeover lost an unconfirmed chat effect");
    for (const auto& frame : replay) already_read.apply(frame);
    require(already_read.count("handoff-message") == 1,
            "Publisher takeover duplicated an already displayed chat effect");
    pooled.receipt();
    pooled.poll();
    require(pooled.consumer.count("handoff-message") == 1,
            "Acknowledged chat was replayed by the successor publisher");
  }
}

void replaced_document(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto old_document = named(sessions, guests, "Alice");
  auto peer = named(sessions, guests, "Bobby");
  Client current_document(sessions);
  current_document.identify(old_document->identity);
  old_document->chat("superseded-document-message", 5);
  current_document.chat("current-document-message", 5);
  drain({old_document.get(), &current_document, peer.get()});
  require(!peer->consumer.has("superseded-document-message") &&
              peer->consumer.count("current-document-message") == 1 &&
              !old_document->consumer.has("current-document-message"),
          "A replaced document retained chat authority or received the current group's private stream");
}

world::GardenMap map(std::string_view id) {
  return world::GardenMap::load_from_text(std::string(R"({
    "schema":"world.compiled-map/1","mapId":")") + std::string(id) + R"(",
    "source":{"sha256":"social-test"},
    "grid":{"width":128,"height":128,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "spawn":[512,512],"collision":[],"spawnAreas":[],
    "checkpoints":[],"warps":[],"respawnAreas":[]})");
}
void hel_forbids_squads(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  world::WorldInstance hel(core::WorldInstanceId(2), map("hel"), 2, catalog);
  app::WorldRouter router(garden, catalog);
  app::Sessions sessions(guests, &garden, "hel-social", &router);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  for (auto* client : {alice.get(), bob.get()}) client->control(client_command::ready, {1});
  garden.step(.05);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  std::uint32_t squad_handle{};
  require(squad_update(alice->poll(), &squad_handle).has_value() && squad_handle,
          "Cannot create native squad projection before entering Hel");
  router.remember(bob->session.account(), hel);
  require(sessions.reward_squad(bob->session.account()).empty(),
          "Hel must immediately block reward sharing before reconciliation");
  bob->poll();
  const auto departed = alice->poll();
  bool deleted_squad{};
  for (const auto& frame : departed) {
    wire::Reader reader(frame);
    if (reader.u8() != transport::world_snapshot) continue;
    (void)reader.varuint(); (void)reader.varuint(); (void)reader.varuint();
    wire::Reader projection(reader.take(reader.varuint()));
    const auto count = projection.varuint();
    (void)projection.take(transport::snapshot_deletion_prefix_bytes);
    for (std::uint32_t i = 0; i < count; ++i) deleted_squad |= projection.u32() == squad_handle;
  }
  require(deleted_squad && sessions.reward_squad(alice->session.account()).empty(),
          "Entering Hel must dissolve the remaining singleton and delete its native squad component");
  clear({alice.get(), bob.get()});
  for (auto* client : {alice.get(), bob.get()}) {
    const auto target = client == alice.get() ? "Bobby" : "Alice";
    client->control(client_command::squad_invite, wire::Writer{}.cstring(target).bytes);
    client->poll();
    require(client->consumer.localized("Chat/CommandError/SquadsNotAllowedInThisMode"),
            "Invitations must reject either sender or recipient being in Hel");
  }
  bob->control(client_command::squad_accept);
  bob->poll();
  require(bob->consumer.localized("Chat/Squad/Error/NotAllowed") &&
              sessions.reward_squad(bob->session.account()).empty(),
          "Accepting an invitation must not create a squad in Hel");
  // Bob is not a squad member while holding this invitation. Entering Hel
  // must invalidate it even if he returns before pressing Accept.
  router.remember(bob->session.account(), garden);
  clear({alice.get(), bob.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->poll();
  require(bob->consumer.localized("UI/Squad/Invited2", {"Alice"}),
          "Cannot create pending non-member invitation");
  router.remember(bob->session.account(), hel);
  bob->poll();
  router.remember(bob->session.account(), garden);
  clear({bob.get()});
  bob->control(client_command::squad_accept);
  bob->poll();
  require(bob->consumer.localized("Chat/Squad/Error/InviteExpired") &&
              sessions.reward_squad(bob->session.account()).empty(),
          "Visiting Hel must discard a pending invitation held by a non-member");

  florr::store::Guests auto_guests(":memory:");
  app::Sessions automatic(auto_guests, &hel);
  auto first = named(automatic, auto_guests, "First");
  auto second = named(automatic, auto_guests, "Second");
  wire::PlayerSettings settings;
  settings.auto_join_squads = true;
  for (auto* client : {first.get(), second.get()}) {
    client->settings(settings);
    client->control(client_command::ready, {1});
  }
  hel.step(.05);
  drain({first.get(), second.get()});
  require(automatic.reward_squad(first->session.account()).empty() &&
              automatic.reward_squad(second->session.account()).empty(),
          "Hel must disable automatic squad matching");
}

void automatic_squads(const std::filesystem::path& path) {
  wire::PlayerSettings automatic, manual;
  automatic.auto_join_squads = true;
  manual.auto_join_squads = false;
  {
    florr::store::Guests guests(":memory:");
    const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
        std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
    world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
    world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
    app::WorldRouter router(garden, catalog, 2);
    app::Sessions sessions(guests, &garden, "social-test/1", &router);
    auto first = named(sessions, guests, "First");
    auto second = named(sessions, guests, "Second");
    auto third = named(sessions, guests, "Third");
    auto fourth = named(sessions, guests, "Fourth");
    for (auto* client : {third.get(), fourth.get()}) {
      router.remember(client->session.account(), desert);
      client->poll();
    }
    enter(garden, {first.get(), second.get()});
    enter(desert, {third.get(), fourth.get()});
    std::vector<app::Publication> batch;
    for (auto* client : {first.get(), third.get(), second.get(), fourth.get()}) {
      client->settings(automatic);
      batch.push_back({&client->session});
    }
    sessions.publish(batch, {true, {}});
    for (const auto& item : batch) if (item.error) std::rethrow_exception(item.error);
    for (const auto& pair : {std::pair{first.get(), second.get()}, std::pair{third.get(), fourth.get()}}) {
      const auto members = sessions.reward_squad(pair.first->session.account());
      require(members.size() == 2 && members == sessions.reward_squad(pair.second->session.account()),
              "Automatic matching must reuse candidates only within the same map");
    }
  }
  {
    florr::store::Guests guests(path.string() + ".proximity");
    const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
        std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
    world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
    world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
    app::WorldRouter router(garden, catalog);
    app::Sessions sessions(guests, &garden, "social-test/1", &router);
    auto alice = named(sessions, guests, "Alice");
    auto bob = named(sessions, guests, "Bobby");
    alice->settings(automatic); bob->settings(automatic);
    clear({alice.get(), bob.get()});
    alice->chat("lobby-is-not-a-squad", 1);
    drain({alice.get(), bob.get()});
    require(!bob->consumer.has("lobby-is-not-a-squad") && alice->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic squads matched clients before they entered play");
    bob->settings(manual);
    alice->control(client_command::ready, {1});
    bob->control(client_command::ready, {1});
    garden.step(0.05);
    clear({alice.get(), bob.get()});
    alice->chat("recipient-auto-disabled", 1);
    drain({alice.get(), bob.get()});
    require(!bob->consumer.has("recipient-auto-disabled") && alice->consumer.localized("Chat/SquadChannelNotInSquad"),
            "An automatic sender matched a player whose auto-join setting was disabled");
    alice->settings(manual); bob->settings(automatic);
    clear({alice.get(), bob.get()});
    bob->chat("sender-auto-disabled", 1);
    drain({alice.get(), bob.get()});
    require(!alice->consumer.has("sender-auto-disabled") && bob->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic matching ignored the candidate's disabled auto-join setting");
    const auto* alice_player = garden.players().find_account(alice->session.account());
    const auto* bob_player = garden.players().find_account(bob->session.account());
    require(alice_player && bob_player && alice_player->body.valid() && bob_player->body.valid(),
            "Automatic squad proximity fixture did not spawn its flowers");
    const auto origin = garden.bodies().find(alice_player->body)->position;
    garden.bodies().find(bob_player->body)->position = {origin.x + 2501, origin.y};
    alice->settings(automatic);
    clear({alice.get(), bob.get()});
    alice->chat("outside-auto-range", 1);
    drain({alice.get(), bob.get()});
    require(!bob->consumer.has("outside-auto-range") && alice->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic squad matching exceeded the authoritative 2500-unit radius");
    garden.bodies().find(bob_player->body)->position = {origin.x + 2500, origin.y};
    clear({alice.get(), bob.get()});
    alice->chat("at-auto-range", 1);
    drain({alice.get(), bob.get()});
    require(alice->consumer.has("at-auto-range") && bob->consumer.has("at-auto-range"),
            "Eligible playing flowers did not automatically join at the inclusive distance boundary");
    bob->control(client_command::squad_leave);
    clear({alice.get(), bob.get()});
    for (unsigned tick = 0; tick < 3; ++tick) drain({alice.get(), bob.get()});
    alice->chat("after-automatic-leave", 1);
    bob->chat("cooldown-prevents-rejoin", 1);
    drain({alice.get(), bob.get()});
    require(!bob->consumer.has("after-automatic-leave") &&
                !alice->consumer.has("cooldown-prevents-rejoin") && bob->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic matching immediately re-added a player after an explicit squad leave");
    auto remote = named(sessions, guests, "Remote");
    router.remember(remote->session.account(), desert);
    remote->poll();
    remote->control(client_command::ready, {1});
    desert.step(0.05);
    remote->settings(automatic);
    clear({alice.get(), bob.get(), remote.get()});
    alice->chat("automatic-map-boundary", 1);
    remote->chat("remote-has-no-auto-squad", 1);
    drain({alice.get(), bob.get(), remote.get()});
    require(!remote->consumer.has("automatic-map-boundary") &&
                !alice->consumer.has("remote-has-no-auto-squad") && remote->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic squads matched flowers belonging to different worlds");
  }
  {
    florr::store::Guests guests(path.string() + ".capacity");
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    auto alice = named(sessions, guests, "Alice");
    auto bob = named(sessions, guests, "Bobby");
    auto eve = named(sessions, guests, "Evelyn");
    auto dana = named(sessions, guests, "Dana");
    auto fifth = named(sessions, guests, "Fifth");
    for (auto* client : {alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()}) {
      client->settings(automatic);
      enter(world, {client});
    }
    clear({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
    alice->chat("four-automatic-seats", 1);
    fifth->chat("fifth-has-no-auto-seat", 1);
    drain({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
    require(alice->consumer.has("four-automatic-seats") && bob->consumer.has("four-automatic-seats") &&
                eve->consumer.has("four-automatic-seats") && dana->consumer.has("four-automatic-seats") &&
                !fifth->consumer.has("four-automatic-seats") &&
                !alice->consumer.has("fifth-has-no-auto-seat") && fifth->consumer.localized("Chat/SquadChannelNotInSquad"),
            "Automatic squads did not fill exactly four seats before rejecting a fifth flower");
  }
  for (const std::uint32_t peer_level : {21u, 22u}) {
    florr::store::Guests guests(path.string() + ".level" + std::to_string(peer_level));
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    auto alice = named(sessions, guests, "Alice", 0);
    auto bob = named(sessions, guests, "Bobby", 0);
    guests.record_mob_defeat(bob->identity, "squad-level-fixture", 1, 0,
        static_cast<std::uint32_t>(core::level_experience_thresholds[peer_level - 1]));
    require(core::level_from_experience(guests.experience(alice->identity)) == 1 &&
                core::level_from_experience(guests.experience(bob->identity)) == peer_level,
            "Automatic squad fixture did not create the expected level difference");
    alice->settings(automatic); bob->settings(automatic);
    enter(world, {alice.get(), bob.get()});
    clear({alice.get(), bob.get()});
    alice->chat("automatic-level-boundary", 1);
    drain({alice.get(), bob.get()});
    require(bob->consumer.has("automatic-level-boundary") == (peer_level == 21),
            "Automatic squad matching failed the inclusive local twenty-level limit");
    if (peer_level == 22) {
      alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
      drain({alice.get(), bob.get()});
      require(alice->consumer.localized("Chat/CommandError/SquadIncompatibleLevels") && !bob->consumer.localized("UI/Squad/Invited2", {"Alice"}),
              "An explicit squad invite bypassed the local maximum twenty-level difference");
    }
  }
}
void configurable_squad_levels(const std::filesystem::path& path) {
  for (const bool automatic : {false, true}) {
    const auto database = path.string() + (automatic ? ".automatic" : ".manual");
    florr::store::Guests guests(database);
    auto world = florr::test::empty_world();
    app::Sessions sessions(guests, &world);
    auto alice = named(sessions, guests, "Alice", 0);
    auto bob = named(sessions, guests, "Bobby",
        static_cast<std::uint32_t>(core::level_experience_thresholds[2]));
    sqlite3* control{};
    require(sqlite3_open(database.c_str(), &control) == SQLITE_OK, "Cannot open squad settings fixture");
    const auto promoted = sqlite3_exec(control, "UPDATE guests SET is_admin=1",
                                      nullptr, nullptr, nullptr);
    sqlite3_close(control);
    require(promoted == SQLITE_OK, "Cannot promote squad settings fixture");
    const auto limit = [&](std::int64_t value) {
      require(guests.admin_update_settings(alice->identity, guests.world_settings().version,
                                           true, 1, std::nullopt, value).committed,
              "Cannot update squad level policy");
    };
    enter(world, {alice.get(), bob.get()});
    if (automatic) {
      limit(0);
      wire::PlayerSettings settings;
      settings.auto_join_squads = true;
      alice->settings(settings);
      bob->settings(settings);
      clear({alice.get(), bob.get()});
      alice->chat("different-levels-rejected", 1);
      drain({alice.get(), bob.get()});
      require(!bob->consumer.has("different-levels-rejected") &&
                  alice->consumer.localized("Chat/SquadChannelNotInSquad"),
              "Automatic matching must use the configured limit instead of the previous default");
      limit(2);
      drain({alice.get(), bob.get()});
      clear({alice.get(), bob.get()});
      alice->chat("live-policy-matched", 1);
      drain({alice.get(), bob.get()});
      require(bob->consumer.has("live-policy-matched"),
              "Increasing the live policy must enable eligible automatic squads without reconnecting");
    } else {
      alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
      drain({alice.get(), bob.get()});
      require(bob->consumer.localized("UI/Squad/Invited2", {"Alice"}), "Cannot create pending squad invitation");
      limit(1);
      clear({alice.get(), bob.get()});
      bob->control(client_command::squad_accept);
      drain({alice.get(), bob.get()});
      require(bob->consumer.localized("Chat/Squad/Error/LevelDifference"),
              "Accepting a pending invite must recheck the current administrator policy");
      alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
      drain({alice.get(), bob.get()});
      require(alice->consumer.localized("Chat/CommandError/SquadIncompatibleLevels"),
              "New invitations must use the configured level difference");
      limit(2);
      clear({alice.get(), bob.get()});
      alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
      bob->control(client_command::squad_accept);
      clear({alice.get(), bob.get()});
      alice->chat("configured-invitation-joined", 1);
      drain({alice.get(), bob.get()});
      require(bob->consumer.has("configured-invitation-joined"),
              "The configured level boundary must permit explicit invitations and acceptance");
    }
  }
}
void cross_map_channels(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
  app::WorldRouter router(garden, catalog);
  app::Sessions sessions(guests, &garden, "social-test/1", &router);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  auto remote = named(sessions, guests, "Remote");
  router.remember(remote->session.account(), desert);
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  remote->control(client_command::ready, {1});
  garden.step(0.05);
  desert.step(0.05);
  clear({alice.get(), bob.get(), remote.get()});
  alice->chat("local-map-boundary");
  alice->chat("map-channel-boundary", 4);
  drain({alice.get(), bob.get(), remote.get()});
  require(bob->consumer.has("local-map-boundary") && bob->consumer.has("map-channel-boundary") &&
              !remote->consumer.has("local-map-boundary") && !remote->consumer.has("map-channel-boundary"),
          "Local or map chat leaked across world ownership");
  const auto& nearby = bob->consumer.message("local-map-boundary");
  require(nearby.bubble_position && nearby.bubble_region == 32771 &&
              nearby.bubble_flower != 0 && nearby.sender_id != 0 && nearby.sender_id != 32770 &&
              nearby.level > 1,
          "Nearby chat must attach the native overhead bubble to the sender's projected flower");
  const auto& own = alice->consumer.message("local-map-boundary");
  require(own.sender_id == 32770 && own.bubble_position &&
              own.bubble_flower != 0 && own.bubble_flower != own.sender_id,
          "Own chat uses the view identity and independently attaches its bubble to the flower");
  alice->chat("global-across-maps", 5);
  alice->chat("whisper-across-maps", 3, "Remote");
  drain({bob.get(), remote.get()});
  require(remote->consumer.has("global-across-maps") && remote->consumer.has("whisper-across-maps") &&
              bob->consumer.has("global-across-maps") && !bob->consumer.has("whisper-across-maps"),
          "Global/whisper delivery did not preserve cross-map scope");
  for (const auto text : {"global-across-maps", "whisper-across-maps"}) {
    const auto& message = remote->consumer.message(text);
    require(!message.bubble_position && !message.bubble_region && !message.bubble_flower,
            "Cross-map chat must not attach a bubble to an unrelated local flower handle");
  }
  drain({alice.get()});
  require(alice->consumer.message("whisper-across-maps").bubble_position.has_value(),
          "A cross-map whisper's sender echo must retain its local overhead bubble");

  // The local range follows authoritative flower positions, independently of
  // sharing one map. Move Bob beyond vision and bring him back without a new
  // account, socket, or map instance.
  clear({alice.get(), bob.get(), remote.get()});
  const auto* bob_player = garden.players().find_account(bob->session.account());
  require(bob_player && bob_player->body.valid(), "Cannot spawn the local chat distance fixture");
  garden.bodies().find(bob_player->body)->position = {6500, 6500};
  garden.step(0.05);
  drain({alice.get(), bob.get()});
  alice->chat("far-local-filter");
  alice->chat("far-map-delivered", 4);
  drain({bob.get(), remote.get()});
  require(!bob->consumer.has("far-local-filter") && bob->consumer.has("far-map-delivered") &&
              !remote->consumer.has("far-map-delivered"),
          "Local range and map channel range were conflated");
  require(!bob->consumer.message("far-map-delivered").bubble_position,
          "Map chat from a flower outside the recipient's projection must not create an overhead bubble");
  const auto* alice_player = garden.players().find_account(alice->session.account());
  require(alice_player && alice_player->body.valid(), "Nearby chat sender has no authoritative flower");
  garden.bodies().find(bob_player->body)->position = garden.bodies().find(alice_player->body)->position;
  garden.step(0.05);
  drain({alice.get(), bob.get()});
  alice->chat("nearby-again");
  drain({bob.get()});
  require(bob->consumer.has("nearby-again"), "Nearby chat did not resume after moving back in range");
  require(bob->consumer.message("nearby-again").bubble_position.has_value(),
          "Overhead bubbles must resume when the sender's flower returns to the projection");

  auto offline = named(sessions, guests, "Offline");
  offline->session.disconnect();
  Client pooled(sessions);
  pooled.resume(alice->connection_token);
  clear({alice.get(), bob.get(), remote.get()});
  const std::string notice = "global-system-notice 中文\nsecond line";
  const std::array<std::uint8_t, 3> color{18, 171, 239};
  require(sessions.broadcast_notice(notice, color) == 3,
          "A global notice must count online logical clients, excluding offline and pooled sockets");
  pooled.poll();
  require(!pooled.consumer.has(notice), "A pooled non-publisher received a duplicate notice");
  alice->poll(false);
  drain({bob.get(), remote.get()});
  for (const auto* client : {alice.get(), bob.get(), remote.get()}) {
    const auto& message = client->consumer.message(notice);
    require(client->consumer.count(notice) == 1 && !message.chat && message.color == color,
            "Opcode 78 lost its RGB bytes or failed to reach a different map exactly once");
  }
  pooled.consumer = alice->consumer;
  alice->session.disconnect();
  pooled.poll();
  require(pooled.consumer.count(notice) == 1,
          "Publisher handoff displayed an already consumed system notice again");
  Client returned(sessions);
  returned.identify(offline->identity);
  returned.poll();
  require(!returned.consumer.has(notice), "A global notice was retained for an offline account");
}
std::vector<std::string> guild_tag_updates(const std::vector<Bytes>& frames) {
  std::vector<std::string> result;
  for (const auto& frame : frames) {
    wire::Reader reader(frame);
    if (reader.u8() != transport::world_snapshot) {
      continue;
    }
    (void)reader.varuint();
    (void)reader.varuint();
    (void)reader.varuint();
    wire::Reader projection(reader.take(reader.varuint()));
    const auto deleted = projection.varuint();
    (void)projection.take(transport::snapshot_deletion_prefix_bytes + deleted * 4 +
                          transport::snapshot_entity_prefix_bytes);
    const auto first = projection.u32();
    if (!first || projection.u8() != wire::protocol::entity_header::xor_mask ||
        projection.varuint() != wire::protocol::tags::end ||
        (projection.varuint() ^ wire::protocol::tags::xor_mask) !=
            wire::protocol::entity_field::name_metadata) {
      continue;
    }
    // Guild tags have their own snapshot, containing only metadata updates.
    for (;;) {
      result.push_back(projection.cstring());
      require(projection.varuint() == wire::protocol::tags::end, "Guild tag has extra fields");
      if (!projection.u32()) {
        break;
      }
      require(projection.u8() == wire::protocol::entity_header::xor_mask &&
                  projection.varuint() == wire::protocol::tags::end &&
                  (projection.varuint() ^ wire::protocol::tags::xor_mask) ==
                      wire::protocol::entity_field::name_metadata,
              "Guild tag snapshot contains another component");
    }
    require(projection.empty(), "Guild tag snapshot contains trailing bytes");
  }
  return result;
}

void guild_tag_cache_invalidation(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  app::Sessions sessions(guests, &garden);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  garden.enqueue_fixture("empty");
  garden.step(.06);
  alice->poll();
  bob->poll();
  const auto tick = garden.tick();
  const auto expect = [&](const std::string& tag) {
    for (auto* client : {alice.get(), bob.get()}) {
      require(guild_tag_updates(client->poll()) == std::vector<std::string>{tag},
              "Every observer must receive the changed guild tag in the same simulation tick");
    }
  };
  require(guests.create_guild(alice->identity, "Flowers", "FL").committed, "Tag create fixture");
  expect("FL");
  require(guests.invite_guild(alice->identity, bob->identity).committed &&
              guests.accept_guild(bob->identity).committed,
          "Tag join fixture");
  expect("FL");
  require(guests.kick_guild(alice->identity, bob->identity).committed, "Tag kick fixture");
  expect("");
  require(guests.leave_guild(alice->identity).committed, "Tag dissolve fixture");
  expect("");
  require(garden.tick() == tick, "Guild tag invalidation must not rely on advancing the world");
  // Another connection has no shared in-memory revision. The next tick must
  // still refresh both positive and absent cached memberships.
  florr::store::Guests other(path);
  require(other.create_guild(bob->identity, "Others", "OT").committed, "External tag fixture");
  garden.step(.06);
  expect("OT");
}

void distant_guild_members(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
  app::WorldRouter router(garden, catalog);
  app::Sessions sessions(guests, &garden, "social-test/1", &router);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  garden.step(0.05);
  const auto bob_body = garden.players().find_account(bob->session.account())->body;
  garden.bodies().find(bob_body)->position = {6500, 6500};
  for (unsigned step = 0; step < 80; ++step) garden.step(0.05);
  const auto count = [&] {
    alice->poll();
    return core::parse_json(alice->session.diagnostic()).at("wireEntities").as_integer();
  };
  const auto solo_count = count();
  require(guests.create_guild(alice->identity, "Flowers", "FL").committed &&
              guests.invite_guild(alice->identity, bob->identity).committed &&
              guests.accept_guild(bob->identity).committed,
          "Cannot create distant guild fixture");
  require(count() == solo_count + 1,
          "A distant same-map guild member must project exactly one flower beyond vision");
  router.remember(bob->session.account(), desert);
  require(count() == solo_count,
          "Guild map markers must follow authoritative map ownership before the traveler publishes");
  router.remember(bob->session.account(), garden);
  require(count() == solo_count + 1, "A returning guild member did not regain their map marker");
  require(guests.leave_guild(bob->identity).committed, "Cannot leave the guild fixture");
  require(count() == solo_count, "A former guild member retained minimap interest");
  require(guests.invite_guild(alice->identity, bob->identity).committed &&
              guests.accept_guild(bob->identity).committed,
          "Cannot rejoin the guild fixture");
  require(count() == solo_count + 1, "Rejoining the guild failed to restore its map marker");
  bob->session.disconnect();
  require(count() == solo_count + 1,
          "A transiently disconnected guild member must keep their map marker until session expiry");
  sessions.expire_disconnected();
  require(count() == solo_count, "An expired offline guild member retained a distant map marker");
}

void distant_squad_and_transfer_replay(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
  app::WorldRouter router(garden, catalog);
  app::Sessions sessions(guests, &garden, "social-test/1", &router);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  garden.step(0.05);
  const auto bob_body = garden.players().find_account(bob->session.account())->body;
  const auto alice_body = garden.players().find_account(alice->session.account())->body;
  const auto origin = garden.bodies().find(alice_body)->position;
  garden.bodies().find(bob_body)->position = {6500, 6500};
  // Petals trail their flower; allow their authoritative anchors to settle
  // before measuring a view with no nearby reference back to Bob's body.
  for (unsigned step = 0; step < 80; ++step) garden.step(0.05);
  alice->poll();
  const auto solo_count = core::parse_json(alice->session.diagnostic()).at("wireEntities").as_integer();
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  alice->poll();
  const auto squad_count = core::parse_json(alice->session.diagnostic()).at("wireEntities").as_integer();
  if (squad_count != solo_count + 1) throw std::runtime_error(
      "Distant squad projection should add one flower: solo=" + std::to_string(solo_count) +
      ", squad=" + std::to_string(squad_count) + ", members=" +
      std::to_string(sessions.reward_squad(alice->session.account()).size()));
  auto members = sessions.reward_squad(alice->session.account());
  require(members.size() == 2 && std::find(members.begin(), members.end(), bob->session.account()) != members.end(),
          "Same-world squad membership was not exposed to reward settlement");
  router.remember(bob->session.account(), desert);
  require(sessions.reward_squad(alice->session.account()).size() == 1,
          "Reward sharing retained a squad member after authoritative map ownership changed");
  bob->poll();
  alice->poll();
  require(sessions.reward_squad(alice->session.account()).empty() &&
              sessions.reward_squad(bob->session.account()).empty(),
          "Changing maps must remove the traveler and dissolve a one-member squad");
  // Returning home keeps the seat while pausing active reward sharing.
  router.remember(bob->session.account(), garden);
  bob->poll();
  auto eve = named(sessions, guests, "Evelyn");
  eve->control(client_command::ready, {1});
  garden.step(0.05);
  garden.bodies().find(bob_body)->position = origin;
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Evelyn").bytes);
  eve->control(client_command::squad_accept);
  require(sessions.reward_squad(alice->session.account()).size() == 3,
          "Cannot re-form the voluntary-exit squad fixture");
  bob->control(client_command::leave_run);
  garden.step(0.05);
  drain({alice.get(), bob.get(), eve.get()});
  require(sessions.reward_squad(alice->session.account()).size() == 2 &&
              sessions.reward_squad(bob->session.account()).empty(),
          "A squad member at home must stop sharing in-game rewards");
  eve->control(client_command::leave_run);
  garden.step(0.05);
  drain({alice.get(), eve.get()});
  require(sessions.reward_squad(alice->session.account()).size() == 1,
          "Returning home must keep the remaining active member in the squad");
  bob->control(client_command::ready, {1});
  eve->control(client_command::ready, {1});
  garden.step(0.05);
  drain({alice.get(), bob.get(), eve.get()});
  require(sessions.reward_squad(alice->session.account()).size() == 3,
          "Ready after Abandon must resume reward sharing in the existing squad");
  garden.bodies().find(garden.players().find_account(bob->session.account())->body)->position =
      {6500, 6500};
  for (unsigned step = 0; step < 80; ++step) garden.step(0.05);
  alice->poll();
  garden.enqueue_kill(garden.players().find_account(bob->session.account())->life);
  garden.step(0.05);
  const auto corpse = garden.players().find_account(bob->session.account())->body;
  require(sessions.reward_squad(alice->session.account()).size() == 3 &&
              sessions.reward_squad(bob->session.account()).size() == 3,
          "A dead flower still in the run must remain in its squad");
  const auto dead_squad = squad_update(alice->poll());
  require(dead_squad.has_value(), "Death did not update the native squad roster");
  const auto dead_name = std::find(dead_squad->member_names.begin(), dead_squad->member_names.end(), "Bobby");
  require(dead_name != dead_squad->member_names.end(), "A corpse still in the run lost its squad marker");
  const auto dead_index = static_cast<std::size_t>(dead_name - dead_squad->member_names.begin());
  require(dead_squad->member_flowers[dead_index] != 0 && dead_squad->member_flags[dead_index] == 1,
          "A distant corpse must retain its native flower link and death portrait");
  bob->poll();
  bob->chat("dead-still-squad-chat", 1);
  alice->poll();
  require(alice->consumer.has("dead-still-squad-chat"), "Death removed active squad chat membership");
  clear({alice.get(), bob.get()});
  bob->control(client_command::continue_after_death);
  garden.step(0.05);
  require(!garden.bodies().find(corpse) && sessions.reward_squad(bob->session.account()).empty(),
          "Continue must remove the corpse and pause reward sharing");
  const auto home_squad = squad_update(alice->poll());
  require(home_squad && home_squad->member_names[dead_index] == "Bobby" &&
              home_squad->member_ids[dead_index] == dead_squad->member_ids[dead_index] &&
              home_squad->member_flowers[dead_index] == 0,
          "Continue must clear only the map link and preserve the teammate's roster slot");
  alice->chat("squad-at-home", 1);
  bob->poll();
  require(bob->consumer.has("squad-at-home"), "A teammate at home lost squad chat");
  bob->control(client_command::ready, {1});
  garden.step(0.05);
  const auto resumed_squad = squad_update(alice->poll());
  drain({bob.get(), eve.get()});
  require(resumed_squad && resumed_squad->member_flowers[dead_index] != 0 &&
              resumed_squad->member_ids[dead_index] == dead_squad->member_ids[dead_index] &&
              sessions.reward_squad(alice->session.account()).size() == 3 &&
              !alice->consumer.localized("Chat/Squad/MemberLeft", {"Bobby"}) &&
              !alice->consumer.localized("Chat/Squad/MemberJoined", {"Bobby"}) &&
              !bob->consumer.localized("Chat/Squad/Joined"),
          "Ready must restore the map link without leaving and rejoining the squad");
  const auto* eve_player = garden.players().find_account(eve->session.account());
  const auto eve_life = eve_player->life;
  garden.enqueue_kill(eve_life);
  garden.step(0.05);
  eve->poll();
  require(sessions.reward_squad(alice->session.account()).size() == 3 &&
              sessions.reward_squad(eve->session.account()).size() == 3,
          "A corpse awaiting rescue lost its active squad seat");
  const auto* alice_player = garden.players().find_account(alice->session.account());
  garden.enqueue_rescue(alice_player->controller, alice_player->life, eve_life);
  garden.step(0.05);
  alice->poll();
  require(garden.players().find_account(eve->session.account())->phase == florr::sim::PlayerPhase::alive &&
              sessions.reward_squad(alice->session.account()).size() == 3,
          "Rescue must retain the original squad before the revived player publishes");
  eve->poll();

  const auto bob_life = garden.players().find_account(bob->session.account())->life;
  Client backup(sessions);
  backup.resume(bob->connection_token);
  bob->session.disconnect();
  garden.step(0.05);
  require(sessions.reward_squad(alice->session.account()).size() == 3,
          "Closing one socket in a pool removed a connected squad member");
  backup.session.disconnect();
  alice->poll();
  require(!alice->consumer.localized("Chat/Squad/MemberLeft", {"Bobby"}) &&
              sessions.reward_squad(alice->session.account()).size() == 3 &&
              sessions.reward_squad(bob->session.account()).size() == 3,
          "A transient physical disconnect must keep the squad member until session expiry");
  alice->chat("during-tab-switch", 1);
  auto reconnected = std::make_unique<Client>(sessions);
  reconnected->identity = bob->identity;
  reconnected->sequence = bob->sequence;
  reconnected->consumer = bob->consumer;
  reconnected->resume(bob->connection_token);
  bob = std::move(reconnected);
  sessions.expire_disconnected();
  garden.step(0.05);
  drain({alice.get(), bob.get(), eve.get()});
  require(sessions.reward_squad(alice->session.account()).size() == 3 &&
              sessions.reward_squad(bob->session.account()).size() == 3 &&
              bob->consumer.has("during-tab-switch") &&
              garden.players().find_account(bob->session.account())->life == bob_life,
          "Resuming the same logical session must preserve squad membership and queued squad chat");
  bob->session.disconnect();
  sessions.expire_disconnected();
  garden.step(0.05);
  alice->poll();
  require(alice->consumer.localized("Chat/Squad/MemberLeft", {"Bobby"}) &&
              sessions.reward_squad(alice->session.account()).size() == 2 &&
              sessions.reward_squad(bob->session.account()).empty(),
          "Expiring a disconnected logical session must remove the squad member and notify the squad");
  Client expired(sessions);
  const auto rejected = expired.send(
      wire::Writer{}.u8(transport::resume_hello).cstring(bob->connection_token).bytes);
  require(rejected.close && rejected.reason == "Unknown or expired connection token",
          "A second disconnect must reschedule expiry and invalidate the old resume token");

  // A map change retires the old world projection while a pooled successor
  // still needs any unread social effect, under the effect's original tick.
  auto primary = named(sessions, guests, "Traveler");
  primary->poll();
  Client pooled(sessions);
  pooled.identity = primary->identity;
  pooled.resume(primary->connection_token);
  pooled.consumer.tick = primary->consumer.tick;
  primary->chat("transfer-unconfirmed-chat", 5);
  primary->poll(false);
  Consumer already_read = primary->consumer;
  require(already_read.count("transfer-unconfirmed-chat") == 1, "Transfer fixture did not publish its chat");
  router.remember(primary->session.account(), desert);
  const auto lost = primary->session.tick();
  require(!lost.close, "Map-change fixture closed its publisher");
  primary->session.disconnect();
  const auto replay = pooled.poll(false);
  require(pooled.consumer.count("transfer-unconfirmed-chat") == 1,
          "Map transfer discarded an unread social effect before publisher handoff");
  for (const auto& frame : replay) already_read.apply(frame);
  require(already_read.count("transfer-unconfirmed-chat") == 1,
          "Map transfer replay duplicated an already displayed social effect");
}

void termite_mound_squad(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const std::filesystem::path root = WORLD_SOURCE_ROOT;
  const auto catalog = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(root / "data/catalog/catalog.json"));
  world::WorldInstance jungle(core::WorldInstanceId(1), map("jungle"), 1, catalog);
  app::WorldRouter router(jungle, catalog, 1);
  router.load_maps(root / "data/maps/index.json");
  app::Sessions sessions(guests, &jungle, "mound-squad", &router);
  auto alice = named(sessions, guests, "Alice");
  auto bob = named(sessions, guests, "Bobby");
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  router.step(0.01);
  drain({alice.get(), bob.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("Bobby").bytes);
  bob->control(client_command::squad_accept);
  drain({alice.get(), bob.get()});

  const auto outside = alice->session.account();
  const auto entering = bob->session.account();
  const core::Vec2 entrance{2500, 2500};
  jungle.bodies().find(jungle.players().find_account(entering)->body)->position = entrance;
  jungle.spawn_mob_from_catalog(world::Mob::termite_mound, world::Rarity::legendary, entrance);
  router.step(0.001);
  auto* interior = router.world_for(entering);
  require(interior != &jungle && router.world_for(outside) == &jungle,
          "Only Bobby should enter the mound");
  sessions.prepare_squads();
  const auto check_member = [](Client& viewer, std::string_view name, bool remote) {
    const auto squad = squad_update(viewer.poll());
    require(squad && squad->member_names[0] == name && squad->member_ids[0] != 0,
            "Mound transfer lost a teammate");
    require(squad->member_flags[0] == 5 && (squad->member_flowers[0] == 0) == remote,
            "Mound teammates should show '?' across instances and a flower together");
    return squad->member_ids[0];
  };
  const auto bob_id = check_member(*alice, "Bobby", true);
  const auto alice_id = check_member(*bob, "Alice", true);
  require(sessions.reward_squad(outside).size() == 1 && sessions.reward_squad(entering).size() == 1,
          "Mound squad shared rewards across instances");
  bob->chat("inside", 1);
  alice->poll();
  require(alice->consumer.has("inside"), "Mound entry interrupted squad chat");

  for (const auto& entity : interior->visible_entities()) {
    if (entity.kind == world::EntityKind::mob) interior->erase_entity(entity.id);
  }
  router.step(0.001);
  require(router.world_for(entering) == &jungle, "Cleared mound did not return Bobby");
  require(check_member(*bob, "Alice", false) == alice_id &&
              check_member(*alice, "Bobby", false) == bob_id &&
              sessions.reward_squad(outside).size() == 2,
          "Mound return did not restore the original squad's local links");
}

void squad_return_capacity_and_maps(const std::filesystem::path& path) {
  {
    florr::store::Guests guests(path.string() + ".capacity");
    const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
        std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
    world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
    app::Sessions sessions(guests, &garden);
    auto alice = named(sessions, guests, "Alice");
    auto bob = named(sessions, guests, "Bobby");
    auto eve = named(sessions, guests, "Evelyn");
    auto dana = named(sessions, guests, "Dana");
    auto fifth = named(sessions, guests, "Fifth");
    for (auto* client : {alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()})
      client->control(client_command::ready, {1});
    garden.step(0.05);
    for (auto* client : {bob.get(), eve.get(), dana.get()}) {
      alice->control(client_command::squad_invite, wire::Writer{}.cstring(
          guests.name(client->identity)).bytes);
      client->control(client_command::squad_accept);
    }
    require(sessions.reward_squad(alice->session.account()).size() == 4, "Cannot fill the death-return fixture");
    drain({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
    garden.enqueue_kill(garden.players().find_account(bob->session.account())->life);
    garden.step(0.05);
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
    fifth->control(client_command::squad_accept);
    require(sessions.reward_squad(alice->session.account()).size() == 4 &&
                sessions.reward_squad(bob->session.account()).size() == 4 &&
                sessions.reward_squad(fifth->session.account()).empty(),
            "A dead flower must occupy its squad seat");
    bob->control(client_command::continue_after_death);
    garden.step(0.05);
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
    fifth->control(client_command::squad_accept);
    require(sessions.reward_squad(alice->session.account()).size() == 3 &&
                sessions.reward_squad(bob->session.account()).empty() &&
                sessions.reward_squad(fifth->session.account()).empty(),
            "A connected teammate at home must still count toward squad capacity");
    bob->control(client_command::ready, {1});
    garden.step(0.05);
    drain({alice.get(), bob.get(), eve.get(), dana.get(), fifth.get()});
    require(sessions.reward_squad(alice->session.account()).size() == 4 &&
                sessions.reward_squad(bob->session.account()).size() == 4 &&
                sessions.reward_squad(fifth->session.account()).empty(),
            "The returning teammate lost their seat in a full squad");
    garden.enqueue_kill(garden.players().find_account(bob->session.account())->life);
    garden.step(0.05);
    bob->poll();
    bob->control(client_command::continue_after_death);
    garden.step(0.05);
    bob->session.disconnect();
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
    fifth->control(client_command::squad_accept);
    require(sessions.reward_squad(fifth->session.account()).empty(),
            "A transiently disconnected teammate at home must retain their seat until session expiry");
    sessions.expire_disconnected();
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
    fifth->control(client_command::squad_accept);
    require(sessions.reward_squad(fifth->session.account()).size() == 4,
            "Expiring a disconnected session from home must free the squad seat");
    Client replacement(sessions);
    replacement.identify(fifth->identity);
    replacement.control(client_command::ready, {1});
    garden.step(0.05);
    require(sessions.reward_squad(replacement.session.account()).empty(),
            "A fresh game document inherited the previous session's squad");
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Fifth").bytes);
    replacement.control(client_command::squad_accept);
    fifth->session.disconnect();
    require(sessions.reward_squad(replacement.session.account()).size() == 4,
            "Closing a replaced document removed the new session's squad membership");
  }
  {
    florr::store::Guests guests(path.string() + ".maps");
    const auto catalog = std::make_shared<const world::WorldCatalog>(world::WorldCatalog::load(
        std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
    world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
    world::WorldInstance desert(core::WorldInstanceId(2), map("desert"), 2, catalog);
    app::WorldRouter router(garden, catalog);
    app::Sessions sessions(guests, &garden, "social-test/1", &router);
    auto alice = named(sessions, guests, "Alice");
    auto bob = named(sessions, guests, "Bobby");
    auto eve = named(sessions, guests, "Evelyn");
    auto target = named(sessions, guests, "Target");
    for (auto* client : {alice.get(), bob.get(), eve.get(), target.get()})
      client->control(client_command::ready, {1});
    garden.step(0.05);
    for (auto* client : {bob.get(), eve.get()}) {
      alice->control(client_command::squad_invite, wire::Writer{}.cstring(
          guests.name(client->identity)).bytes);
      client->control(client_command::squad_accept);
    }
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("Target").bytes);
    router.remember(alice->session.account(), desert);
    target->control(client_command::squad_accept);
    require(sessions.reward_squad(target->session.account()).empty() &&
                sessions.reward_squad(bob->session.account()).size() == 2,
            "An invitation from a traveler must not join a squad across authoritative worlds");
    bob->control(client_command::squad_invite, wire::Writer{}.cstring("Target").bytes);
    router.remember(target->session.account(), desert);
    target->control(client_command::squad_accept);
    require(sessions.reward_squad(target->session.account()).empty() &&
                sessions.reward_squad(bob->session.account()).size() == 2,
            "An unsynchronized invite recipient joined a squad on another map");
    garden.enqueue_kill(garden.players().find_account(bob->session.account())->life);
    garden.step(0.05);
    bob->poll();
    bob->control(client_command::continue_after_death);
    garden.step(0.05);
    router.remember(bob->session.account(), desert);
    bob->poll();
    bob->control(client_command::ready, {1});
    desert.step(0.05);
    drain({bob.get(), eve.get()});
    require(sessions.reward_squad(bob->session.account()).empty() &&
                sessions.reward_squad(eve->session.account()).empty(),
            "Death-return membership survived a change of map");
  }
}

std::optional<wire::SocialGuildProjection> guild_update(const std::vector<Bytes>& frames) {
  std::optional<wire::SocialGuildProjection> result;
  for (const auto& frame : frames) {
    wire::Reader reader(frame);
    if (reader.u8() != transport::world_snapshot) continue;
    (void)reader.varuint();
    (void)reader.varuint();
    (void)reader.varuint();
    wire::Reader projection(reader.take(reader.varuint()));
    const auto deleted = projection.varuint();
    (void)projection.take(transport::snapshot_deletion_prefix_bytes + deleted * 4 +
                          transport::snapshot_entity_prefix_bytes);
    const auto entity = projection.u32();
    if (!entity || projection.u8() != wire::protocol::entity_header::xor_mask ||
        projection.varuint() != wire::protocol::tags::end ||
        (projection.varuint() ^ wire::protocol::tags::xor_mask) !=
            wire::protocol::entity_field::guild_member_names) continue;
    wire::SocialGuildProjection value;
    const auto indexed = [&](auto& values, auto read) {
      for (auto& item : values) {
        require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1,
                "Guild projection skipped an indexed member");
        item = read();
      }
      require(projection.varuint() == wire::protocol::tags::end,
              "Guild projection exceeded its native member capacity");
    };
    indexed(value.member_names, [&] { return projection.cstring(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild IDs out of order");
    indexed(value.member_ids, [&] { return projection.u32(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild name out of order");
    value.name = projection.cstring();
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild flags out of order");
    indexed(value.member_flags, [&] { return projection.u8(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild MOTD out of order");
    value.motd = projection.cstring();
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild maps out of order");
    indexed(value.member_maps, [&] { return static_cast<std::uint16_t>(projection.varuint()); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild leader out of order");
    value.leader = projection.cstring();
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild flowers out of order");
    indexed(value.member_flowers, [&] { return projection.u32(); });
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild tag out of order");
    value.tag = projection.cstring();
    require((projection.varuint() ^ wire::protocol::tags::xor_mask) == 1, "Guild accounts out of order");
    indexed(value.member_accounts, [&] { return projection.cstring(); });
    require(projection.varuint() == wire::protocol::tags::end,
            "Guild projection contained an unexpected field");
    result = std::move(value);
  }
  return result;
}

void disconnected_squad_guild_tags(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "TagAlice");
  auto bob = named(sessions, guests, "TagBobby");
  auto carol = named(sessions, guests, "TagCarol");
  enter(world, {alice.get(), bob.get(), carol.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("TagBobby").bytes);
  bob->control(client_command::squad_accept);
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("TagCarol").bytes);
  carol->control(client_command::squad_accept);
  drain({alice.get(), bob.get(), carol.get()});
  require(sessions.reward_squad(alice->session.account()).size() == 3,
          "Cannot form the guild tag projection fixture squad");
  bob->session.disconnect();
  world.step(0.05);

  const auto leader = guests.identify("").token;
  require(guests.set_name(leader, "TagLeader").committed &&
              guests.create_guild(leader, "BatchTags", "BT").committed &&
              guests.invite_guild(leader, bob->identity).committed &&
              guests.accept_guild(bob->identity).committed,
          "Cannot set a guild tag for the disconnected squad member");
  const auto check_tag = [&](std::string_view expected) {
    app::Publication batch[]{{&alice->session}, {&carol->session}};
    sessions.publish(batch, {.freeze_worlds = true});
    const std::array observers{alice.get(), carol.get()};
    for (std::size_t i = 0; i < observers.size(); ++i) {
      if (batch[i].error) std::rethrow_exception(batch[i].error);
      const auto projection = squad_update(observers[i]->consume(batch[i].result));
      require(projection.has_value(), "Missing shared squad update");
      const auto member = std::find(projection->member_names.begin(),
                                    projection->member_names.end(), "TagBobby");
      require(member != projection->member_names.end() &&
                  projection->member_guild_tags[member - projection->member_names.begin()] ==
                      expected,
              "A disconnected squad member's guild tag was missing or stale");
      observers[i]->receipt();
    }
  };
  check_tag("BT");
  require(guests.leave_guild(bob->identity).committed, "Cannot clear the disconnected member's tag");
  world.step(0.05);
  check_tag("");
}

void pending_invites_and_disconnect_presence(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);

  // 1. Ignoring a solo invite must never leave the inviter stuck in a 1-person squad.
  {
    auto alice = named(sessions, guests, "SoloAlice");
    auto bob = named(sessions, guests, "SoloBobby");
    auto carol = named(sessions, guests, "SoloCarol");
    auto dana = named(sessions, guests, "SoloDana");
    enter(world, {alice.get(), bob.get(), carol.get(), dana.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("SoloBobby").bytes);
    bob->control(client_command::squad_ignore);
    drain({alice.get(), bob.get()});
    require(!alice->consumer.localized("Chat/Squad/Created") &&
                alice->consumer.localized("Chat/Squad/InviteSent", {"SoloBobby"}) &&
                sessions.reward_squad(alice->session.account()).empty(),
            "A pending or ignored solo invite created a ghost single-member squad");
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("SoloDana").bytes);
    dana->control(client_command::squad_accept);
    clear({alice.get(), bob.get(), carol.get(), dana.get()});
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("SoloAlice").bytes);
    alice->control(client_command::squad_accept);
    drain({alice.get(), carol.get(), dana.get()});
    require(!carol->consumer.localized("Chat/CommandError/BothInSquadsAlready") &&
                !carol->consumer.localized("Chat/Squad/Error/AlreadyHasSquad") &&
                sessions.reward_squad(alice->session.account()).size() == 3,
            "Former solo inviter was erroneously reported as already in a squad");
    alice->control(client_command::squad_leave);
    carol->control(client_command::squad_leave);
    drain({alice.get(), carol.get(), dana.get()});
  }

  // 2. Mutual invites between two solo players must succeed without AlreadyHasSquad.
  {
    auto alice = named(sessions, guests, "MutAlice");
    auto bob = named(sessions, guests, "MutBobby");
    enter(world, {alice.get(), bob.get()});
    clear({alice.get(), bob.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("MutBobby").bytes);
    bob->control(client_command::squad_invite, wire::Writer{}.cstring("MutAlice").bytes);
    drain({alice.get(), bob.get()});
    require(!bob->consumer.localized("Chat/Squad/Error/AlreadyHasSquad") &&
                !bob->consumer.localized("Chat/CommandError/BothInSquadsAlready") &&
                alice->consumer.localized("UI/Squad/Invited2", {"MutBobby"}) &&
                bob->consumer.localized("UI/Squad/Invited2", {"MutAlice"}),
            "Mutual solo invites failed with a false already-in-squad error");
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get()});
    require(alice->consumer.localized("Chat/Squad/Created") &&
                sessions.reward_squad(alice->session.account()).size() == 2,
            "Accepting a mutual solo invite did not create the two-member squad");
    alice->control(client_command::squad_leave);
    drain({alice.get(), bob.get()});
  }

  // 3. Multiple outgoing solo invites bind to the squad once the first invitee accepts,
  //    and expire if that squad dissolves before the second invitee accepts.
  {
    auto alice = named(sessions, guests, "MultiAlice");
    auto bob = named(sessions, guests, "MultiBobby");
    auto carol = named(sessions, guests, "MultiCarol");
    enter(world, {alice.get(), bob.get(), carol.get()});
    clear({alice.get(), bob.get(), carol.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("MultiBobby").bytes);
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("MultiCarol").bytes);
    bob->control(client_command::squad_accept);
    carol->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(sessions.reward_squad(alice->session.account()).size() == 3,
            "A second pending solo invite did not join the squad created by the first acceptance");
    alice->control(client_command::squad_leave);
    bob->control(client_command::squad_leave);
    drain({alice.get(), bob.get(), carol.get()});
  }
  {
    auto alice = named(sessions, guests, "DissolveAlice");
    auto bob = named(sessions, guests, "DissolveBobby");
    auto carol = named(sessions, guests, "DissolveCarol");
    enter(world, {alice.get(), bob.get(), carol.get()});
    clear({alice.get(), bob.get(), carol.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("DissolveBobby").bytes);
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("DissolveCarol").bytes);
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(sessions.reward_squad(alice->session.account()).size() == 2 &&
                carol->consumer.localized("UI/Squad/Invited2", {"DissolveAlice"}),
            "Sibling solo invite dissolution fixture did not form the initial squad");
    bob->control(client_command::squad_leave);
    carol->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(carol->consumer.localized("Chat/Squad/Error/InviteExpired") &&
                sessions.reward_squad(alice->session.account()).empty(),
            "Dissolving a squad formed from solo invites did not expire sibling invites");
  }

  // 4. Joining another squad cancels prior outgoing solo invites.
  {
    auto alice = named(sessions, guests, "CancelAlice");
    auto bob = named(sessions, guests, "CancelBobby");
    auto carol = named(sessions, guests, "CancelCarol");
    enter(world, {alice.get(), bob.get(), carol.get()});
    clear({alice.get(), bob.get(), carol.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("CancelBobby").bytes);
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("CancelAlice").bytes);
    drain({alice.get(), bob.get(), carol.get()});
    require(bob->consumer.localized("UI/Squad/Invited2", {"CancelAlice"}) &&
                alice->consumer.localized("UI/Squad/Invited2", {"CancelCarol"}),
            "Outgoing solo invite cancellation fixture did not deliver both invites");
    alice->control(client_command::squad_accept);
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(bob->consumer.localized("Chat/Squad/Error/InviteExpired") &&
                sessions.reward_squad(carol->session.account()).size() == 2 &&
                sessions.reward_squad(bob->session.account()).empty(),
            "Accepting another player's squad invite did not cancel prior outgoing solo invites");
    alice->control(client_command::squad_leave);
    drain({alice.get(), carol.get()});
  }

  // 5. Guild online status and flower marker stay online across transient disconnect
  //    and switch offline only when the logical session expires.
  {
    auto alice = named(sessions, guests, "GuildAlice");
    auto bob = named(sessions, guests, "GuildBobby");
    enter(world, {alice.get(), bob.get()});
    require(guests.create_guild(alice->identity, "Presence", "PR").committed &&
                guests.invite_guild(alice->identity, bob->identity).committed &&
                guests.accept_guild(bob->identity).committed,
            "Cannot create guild presence fixture");
    const auto find_bob = [](const wire::SocialGuildProjection& roster) {
      for (std::size_t i = 0; i < roster.member_names.size(); ++i) {
        if (roster.member_names[i] == "GuildBobby") return i;
      }
      throw std::runtime_error("Missing GuildBobby in guild roster");
    };
    const auto initial_guild = guild_update(alice->poll());
    require(initial_guild.has_value(), "Initial guild roster missing");
    const auto initial_bob = find_bob(*initial_guild);
    require((initial_guild->member_flags[initial_bob] & 4) != 0 &&
                (initial_guild->member_flags[initial_bob] & 32) != 0 &&
                initial_guild->member_flowers[initial_bob] != 0,
            "Connected guild member did not appear online on the same map");
    bob->session.disconnect();
    require(!guild_update(alice->poll()).has_value(),
            "Transient disconnect unexpectedly changed the guild roster to offline");
    sessions.expire_disconnected();
    world.step(0.05);
    const auto expired_guild = guild_update(alice->poll());
    require(expired_guild.has_value(), "Expiring a guild member did not update the guild roster");
    const auto expired_bob = find_bob(*expired_guild);
    require((expired_guild->member_flags[expired_bob] & 4) == 0 &&
                (expired_guild->member_flags[expired_bob] & 32) == 0 &&
                expired_guild->member_flowers[expired_bob] == 0 &&
                expired_guild->member_maps[expired_bob] == 0,
            "Expired guild member did not transition to offline");
  }
}

void chat_sender_color_identities(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);
  auto alice = named(sessions, guests, "ColorAlice");
  auto bob = named(sessions, guests, "ColorBob");
  auto carol = named(sessions, guests, "ColorCarol");
  auto outsider = named(sessions, guests, "ColorOut");
  enter(world, {alice.get(), bob.get(), carol.get(), outsider.get()});

  // Put Alice, Bob and Carol into the same guild "TK"; put only Alice and Bob in a squad.
  alice->control(client_command::guild_create,
                 wire::Writer{}.cstring("ColorGuild").cstring("TK").bytes);
  alice->control(client_command::guild_invite, wire::Writer{}.cstring("ColorBob").bytes);
  bob->control(client_command::guild_accept);
  alice->control(client_command::guild_invite, wire::Writer{}.cstring("ColorCarol").bytes);
  carol->control(client_command::guild_accept);
  drain({alice.get(), bob.get(), carol.get(), outsider.get()});
  alice->control(client_command::squad_invite, wire::Writer{}.cstring("ColorBob").bytes);
  bob->control(client_command::squad_accept);
  world.step(0.05);
  const auto alice_squad = squad_update(alice->poll());
  drain({bob.get(), carol.get(), outsider.get()});
  require(alice_squad.has_value(), "Alice must receive a squad projection containing Bob");
  const auto bob_slot = std::find(alice_squad->member_names.begin(),
                                  alice_squad->member_names.end(), "ColorBob");
  require(bob_slot != alice_squad->member_names.end(), "Bob missing from Alice's squad roster");
  const std::size_t bob_index = static_cast<std::size_t>(bob_slot - alice_squad->member_names.begin());
  const auto bob_squad_id = alice_squad->member_ids[bob_index];
  require(bob_squad_id != 0 && bob_squad_id != 32770 && (alice_squad->member_flags[bob_index] & 1),
          "Squad member ID must be occupied, non-zero, and distinct from view_handle");

  clear({alice.get(), bob.get(), carol.get(), outsider.get()});
  bob->chat("guild-from-squadmate", 2);
  bob->chat("local-from-squadmate", 0);
  bob->chat("squad-from-squadmate", 1);
  carol->chat("local-from-guildmate", 0);
  outsider->chat("local-from-outsider", 0);
  drain({alice.get(), bob.get(), carol.get(), outsider.get()});

  // In Guild, Local and Squad chat, Bob's sender_id must match Alice's squad_member_ids
  // so native f2418 picks squad pink (#ff94c9) ahead of guild cyan (#1fdbde) or default grey.
  for (const auto text : {"guild-from-squadmate", "local-from-squadmate", "squad-from-squadmate"}) {
    const auto& received = alice->consumer.message(text);
    require(received.sender_id == bob_squad_id && received.guild_tag == "TK",
            "Squadmate chat must carry squad_member_ids sender_id and guild tag");
    require(bob->consumer.message(text).sender_id == 32770,
            "Sender echo must keep view_handle for native yellow self color");
  }
  // Carol is a guildmate (not in squad): Local chat must match guild_tag "TK" without matching squad.
  const auto& guild_local = alice->consumer.message("local-from-guildmate");
  require(guild_local.guild_tag == "TK" && guild_local.sender_id != 0 &&
              guild_local.sender_id != 32770 && guild_local.sender_id != bob_squad_id,
          "Guildmate local chat must carry matching guild_tag for native cyan color");
  // Outsider has no guild and is not in squad: guild_tag must be empty for native grey color.
  const auto& outsider_local = alice->consumer.message("local-from-outsider");
  require(outsider_local.guild_tag.empty() && outsider_local.sender_id != 0 &&
              outsider_local.sender_id != 32770 && outsider_local.sender_id != bob_squad_id,
          "Non-guild player local chat must carry empty guild_tag");
}

void admin_chat_commands(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto catalog = florr::test::current_catalog();
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog);
  app::WorldRouter router(garden, catalog);
  router.register_map(std::make_shared<const world::GardenMap>(map("desert")));
  router.register_map(std::make_shared<const world::GardenMap>(map("hel")));
  app::Sessions sessions(guests, &garden, "social-test/1", &router);

  auto alice = named(sessions, guests, "AdminAlice");
  {
    sqlite3* db{};
    require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open admin cmd fixture");
    const auto promoted = sqlite3_exec(db, "UPDATE guests SET is_admin=1", nullptr, nullptr, nullptr);
    sqlite3_close(db);
    require(promoted == SQLITE_OK, "Cannot promote admin cmd fixture");
  }
  auto bob = named(sessions, guests, "CmdBob");
  auto eve = named(sessions, guests, "CmdEve");

  // Put AdminAlice and CmdBob alive in garden; put CmdEve alive in desert.
  require(router.select_start_map(eve->session.account(), "desert"), "Select desert for CmdEve");
  eve->poll();
  alice->control(client_command::ready, {1});
  bob->control(client_command::ready, {1});
  eve->control(client_command::ready, {1});
  router.step(0.05);
  drain({alice.get(), bob.get(), eve.get()});
  clear({alice.get(), bob.get(), eve.get()});

  // 1. Non-admin cannot execute any admin chat command.
  const auto count_super_rocks = [&] {
    std::size_t n{};
    for (const auto& mob : garden.rare_mobs()) {
      if (mob.kind == world::Mob::rock && mob.rarity == world::Rarity::super) ++n;
    }
    return n;
  };
  const auto owned_count = [&](const std::string& token, world::Petal kind, world::Rarity rarity) {
    const auto type = world::client_petal(kind);
    const auto rar = world::client_rarity(rarity);
    for (const auto& item : guests.administrative_inventory(token)) {
      if (item.type == type && item.rarity == rar) return item.count;
    }
    return std::int64_t{0};
  };
  bob->chat("!spawn rock super 2");
  bob->chat("!give CmdBob yinyang ultra 5");
  bob->chat("!giveall all clover super 3");
  bob->chat("!giverandom 2 clover super 3");
  bob->chat("!givestar CmdBob 10k");
  bob->chat("!giveallstar all 10k");
  bob->chat("!giverandomstar 2 10k");
  bob->chat("!ban AdminAlice 1h");
  bob->chat("!unhel CmdEve");
  bob->chat("!tp desert");
  bob->chat("!undo");
  bob->chat("!help");
  drain({alice.get(), bob.get(), eve.get()});
  require(count_super_rocks() == 0 &&
              owned_count(bob->identity, world::Petal::yin_yang, world::Rarity::ultra) == 0 &&
              owned_count(alice->identity, world::Petal::clover, world::Rarity::super) == 0 &&
              !guests.ban_until(alice->identity, sessions.unix_seconds()).has_value() &&
              guests.admin_audit_logs(20).empty(),
          "Non-admin chat must never trigger admin commands or create audit logs");

  // 2. !help delivers private instructions only to the admin.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!help");
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.has("[ADMIN 指令帮助]") && !bob->consumer.has("[ADMIN 指令帮助]"),
          "!help must deliver private instructions only to the admin");

  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!help", 5);  // Global channel must not turn a command into an announcement.
  drain({alice.get(), bob.get(), eve.get()});
  require(alice->consumer.has("[ADMIN 指令帮助]") && !bob->consumer.has("!help") &&
              !eve->consumer.has("!help") && guests.admin_audit_logs(20).empty(),
          "Global admin command must stay private and must not create a notice");

  // 3. !spawn + !undo spawns and despawns surviving mobs.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!spawn rock super 2");
  drain({alice.get(), bob.get(), eve.get()});
  require(count_super_rocks() == 2 && alice->consumer.has("已生成 2 只 Super Rock") &&
              !bob->consumer.has("已生成 2 只"),
          "!spawn must spawn tracked mobs and notify only the admin");
  alice->chat("!undo");
  drain({alice.get(), bob.get()});
  require(count_super_rocks() == 0 && alice->consumer.has("共清除 2 只存活怪物"),
          "!undo must despawn surviving mobs from the admin's latest !spawn");

  // 4. !give (multi-word petal name with quotes or spaces) + !undo.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!give CmdBob \"Yin Yang\" ultra 5");
  drain({alice.get(), bob.get()});
  require(owned_count(bob->identity, world::Petal::yin_yang, world::Rarity::ultra) == 5 &&
              alice->consumer.has("已向 CmdBob 发放 Ultra Yin Yang"),
          "!give must add petals to the target player and record audit");
  alice->chat("!undo");
  drain({alice.get(), bob.get()});
  require(owned_count(bob->identity, world::Petal::yin_yang, world::Rarity::ultra) == 0,
          "!undo must revert !give cleanly");

  // 5. !giveall all & online + !undo (latest and explicit ID).
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!giveall all clover super 3");
  drain({alice.get(), bob.get(), eve.get()});
  require(owned_count(alice->identity, world::Petal::clover, world::Rarity::super) == 3 &&
              owned_count(bob->identity, world::Petal::clover, world::Rarity::super) == 3 &&
              owned_count(eve->identity, world::Petal::clover, world::Rarity::super) == 3,
          "!giveall all must grant petals to every account");
  const auto giveall_id = guests.admin_audit_logs(5).front().id;
  alice->chat("!undo #" + std::to_string(giveall_id));
  drain({alice.get(), bob.get(), eve.get()});
  require(owned_count(alice->identity, world::Petal::clover, world::Rarity::super) == 0 &&
              owned_count(bob->identity, world::Petal::clover, world::Rarity::super) == 0 &&
              owned_count(eve->identity, world::Petal::clover, world::Rarity::super) == 0,
          "!undo #<id> must revert !giveall across every account");

  alice->chat("!giveall online basic mythic 2");
  drain({alice.get(), bob.get(), eve.get()});
  require(owned_count(bob->identity, world::Petal::basic, world::Rarity::mythic) == 2 &&
              owned_count(eve->identity, world::Petal::basic, world::Rarity::mythic) == 2,
          "!giveall online must grant petals to all online players");
  alice->chat("!undo");
  drain({alice.get(), bob.get(), eve.get()});
  require(owned_count(bob->identity, world::Petal::basic, world::Rarity::mythic) == 0 &&
              owned_count(eve->identity, world::Petal::basic, world::Rarity::mythic) == 0,
          "!undo must revert !giveall online");

  // 6. !ban / !unban + self-ban rejection + !undo.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!ban AdminAlice 1h");
  drain({alice.get()});
  require(!guests.ban_until(alice->identity, sessions.unix_seconds()).has_value() &&
              alice->consumer.has("不能封禁自己"),
          "!ban must reject banning self");
  alice->chat("!ban CmdBob 1h");
  drain({alice.get(), bob.get()});
  require(guests.ban_until(bob->identity, sessions.unix_seconds()).has_value(),
          "!ban must ban the target player");
  alice->chat("!unban CmdBob");
  drain({alice.get(), bob.get()});
  require(!guests.ban_until(bob->identity, sessions.unix_seconds()).has_value(),
          "!unban must lift the ban");
  alice->chat("!undo");  // Undo unban -> restores active ban
  drain({alice.get()});
  require(guests.ban_until(bob->identity, sessions.unix_seconds()).has_value(),
          "!undo of !unban must restore previous ban");
  const auto ban_id = [&] {
    for (const auto& entry : guests.admin_audit_logs(10)) {
      if (entry.action == "ban" && entry.undone_at.empty()) return entry.id;
    }
    return std::int64_t{0};
  }();
  require(ban_id > 0, "Active ban audit record must exist");
  alice->chat("!undo " + std::to_string(ban_id));
  drain({alice.get()});
  require(!guests.ban_until(bob->identity, sessions.unix_seconds()).has_value(),
          "!undo of !ban must restore unbanned state");

  // 7. !tp: same-map coordinates, cross-map player, and Chinese map alias.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!tp 1500 1600");
  drain({alice.get()});
  const auto* alice_in_garden = garden.players().find_account(alice->session.account());
  const auto* alice_body = alice_in_garden ? garden.bodies().find(alice_in_garden->body) : nullptr;
  require(alice_body && std::abs(alice_body->position.x - 1500.0) < 1.0 &&
              std::abs(alice_body->position.y - 1600.0) < 1.0,
          "!tp x y must relocate the admin in the current map");

  alice->chat("!tp CmdEve");
  router.step(0.05);
  drain({alice.get(), eve.get()});
  alice->receipt();
  require(alice->session.active_world() &&
              alice->session.active_world()->map().map_id() == "desert",
          "!tp <player> must teleport admin across maps to the target player's world");

  alice->chat("!tp 花园");
  router.step(0.05);
  drain({alice.get()});
  alice->receipt();
  require(alice->session.active_world() &&
              alice->session.active_world()->map().map_id() == "garden",
          "!tp <map alias> must teleport admin back to garden");

  // 8. !unhel: release Hel confinement (stay vs move to garden) + !undo restore.
  clear({alice.get(), bob.get(), eve.get()});
  {
    const auto* eve_in_desert =
        eve->session.active_world()->players().find_account(eve->session.account());
    require(eve_in_desert && eve_in_desert->life.valid(), "CmdEve must be alive before Hel confinement");
    const auto op = router.admin_teleport(eve->session.account(), eve_in_desert->controller,
                                          eve_in_desert->life, "hel", std::nullopt);
    require(op.committed(), "Move CmdEve into Hel for !unhel test");
    router.step(0.05);
    drain({eve.get()});
    eve->receipt();
    require(eve->session.active_world() &&
                eve->session.active_world()->map().map_id() == "hel",
            "CmdEve must be alive in Hel");
    const double deadline = sessions.unix_seconds() + 300;
    guests.mark_in_hel(eve->identity, deadline);
    router.restore_hel_until(eve->session.account(), deadline);
    require(router.hel_locked(eve->session.account()), "CmdEve must be locked in Hel");
  }
  clear({alice.get(), eve.get()});
  alice->chat("!unhel CmdEve stay");
  drain({alice.get(), eve.get()});
  require(!router.hel_locked(eve->session.account()) && guests.hel_until(eve->identity) == 0 &&
              eve->session.active_world()->map().map_id() == "hel",
          "!unhel <player> stay must clear confinement while keeping the player in Hel");
  alice->chat("!undo");
  drain({alice.get(), eve.get()});
  require(router.hel_locked(eve->session.account()) &&
              guests.hel_until(eve->identity) > sessions.unix_seconds(),
          "!undo of !unhel must restore active Hel confinement");
  clear({alice.get(), eve.get()});
  alice->chat("!unhel CmdEve");
  router.step(0.05);
  drain({alice.get(), eve.get()});
  eve->receipt();
  require(!router.hel_locked(eve->session.account()) && guests.hel_until(eve->identity) == 0 &&
              eve->session.active_world() &&
              eve->session.active_world()->map().map_id() == "garden" &&
              eve->consumer.has("解除你的地狱禁足并将你送回花园"),
          "!unhel <player> must clear confinement, move the live player to Garden, and notify them");

  // 9. !giverandom (random N players petal grant) + !undo.
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!giverandom 2 clover super 4");
  drain({alice.get(), bob.get(), eve.get()});
  {
    const auto a = owned_count(alice->identity, world::Petal::clover, world::Rarity::super);
    const auto b = owned_count(bob->identity, world::Petal::clover, world::Rarity::super);
    const auto e = owned_count(eve->identity, world::Petal::clover, world::Rarity::super);
    const int winners = (a == 4 ? 1 : 0) + (b == 4 ? 1 : 0) + (e == 4 ? 1 : 0);
    require(winners == 2 && (a + b + e) == 8 && alice->consumer.has("影响 2 人"),
            "!giverandom 2 must grant the petal to exactly two distinct players");
  }
  alice->chat("!undo");
  drain({alice.get(), bob.get(), eve.get()});
  require(owned_count(alice->identity, world::Petal::clover, world::Rarity::super) == 0 &&
              owned_count(bob->identity, world::Petal::clover, world::Rarity::super) == 0 &&
              owned_count(eve->identity, world::Petal::clover, world::Rarity::super) == 0,
          "!undo must revert !giverandom cleanly");

  // 10. One-click Star commands: !givestar, !giveallstar, !giverandomstar + !undo.
  const auto stars_of = [&](const std::string& token) {
    for (const auto& u : guests.admin_users()) {
      if (u.account == token) return u.stars;
    }
    return std::uint32_t{0};
  };
  const auto s_alice0 = stars_of(alice->identity);
  const auto s_bob0 = stars_of(bob->identity);
  const auto s_eve0 = stars_of(eve->identity);
  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!givestar CmdBob 10k");
  drain({alice.get(), bob.get()});
  require(stars_of(bob->identity) == s_bob0 + 10000 && bob->consumer.has("10000 Stars"),
          "!givestar must add Stars to the target player and notify them");
  alice->chat("!undo");
  drain({alice.get(), bob.get()});
  require(stars_of(bob->identity) == s_bob0, "!undo must revert !givestar");

  alice->chat("!giveallstar all 5w");
  drain({alice.get(), bob.get(), eve.get()});
  require(stars_of(alice->identity) == s_alice0 + 50000 &&
              stars_of(bob->identity) == s_bob0 + 50000 &&
              stars_of(eve->identity) == s_eve0 + 50000,
          "!giveallstar all must grant Stars to every account");
  alice->chat("!undo");
  drain({alice.get(), bob.get(), eve.get()});
  require(stars_of(alice->identity) == s_alice0 && stars_of(bob->identity) == s_bob0 &&
              stars_of(eve->identity) == s_eve0,
          "!undo must revert !giveallstar");

  clear({alice.get(), bob.get(), eve.get()});
  alice->chat("!giverandomstar 2 online 1k");
  drain({alice.get(), bob.get(), eve.get()});
  {
    const auto da = stars_of(alice->identity) - s_alice0;
    const auto db = stars_of(bob->identity) - s_bob0;
    const auto de = stars_of(eve->identity) - s_eve0;
    const int winners = (da == 1000 ? 1 : 0) + (db == 1000 ? 1 : 0) + (de == 1000 ? 1 : 0);
    require(winners == 2 && (da + db + de) == 2000,
            "!giverandomstar 2 online must grant 1000 Stars to exactly two online players");
  }
  alice->chat("!undo");
  drain({alice.get(), bob.get(), eve.get()});
  require(stars_of(alice->identity) == s_alice0 && stars_of(bob->identity) == s_bob0 &&
              stars_of(eve->identity) == s_eve0,
          "!undo must revert !giverandomstar");
}
void dead_join_and_merge_squads(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  app::Sessions sessions(guests, &world);

  // 1. Dead players can invite and accept; home-screen players cannot.
  {
    auto alice = named(sessions, guests, "DeadAlice");
    auto bob = named(sessions, guests, "DeadBobby");
    auto carol = named(sessions, guests, "HomeCarol");
    enter(world, {alice.get(), bob.get()});
    world.enqueue_kill(world.players().find_account(alice->session.account())->life);
    world.enqueue_kill(world.players().find_account(bob->session.account())->life);
    world.step(0.05);
    clear({alice.get(), bob.get(), carol.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("DeadBobby").bytes);
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get()});
    require(sessions.reward_squad(alice->session.account()).size() == 2 &&
                sessions.reward_squad(bob->session.account()).size() == 2,
            "Dead players still in the game must be able to invite and accept squads");
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("DeadAlice").bytes);
    alice->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(carol->consumer.localized("Chat/CommandError/MustHaveFlower") &&
                sessions.reward_squad(alice->session.account()).size() == 2,
            "A home-screen player must not request to join a squad");
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("HomeCarol").bytes);
    carol->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(alice->consumer.localized("Chat/CommandError/TargetMustHaveFlower") &&
                !carol->consumer.localized("UI/Squad/Invited2", {"DeadAlice"}),
            "An in-game player must not invite a home-screen player");
    enter(world, {carol.get()});
    require(sessions.reward_squad(carol->session.account()).empty(),
            "Rejected home-screen requests must not create membership on entering the game");
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("DeadAlice").bytes);
    alice->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(sessions.reward_squad(carol->session.account()).size() == 3,
            "The same join request must succeed after entering the game");
    alice->control(client_command::squad_leave);
    bob->control(client_command::squad_leave);
    drain({alice.get(), bob.get(), carol.get()});
  }

  // Returning home cancels pending invitations for either participant.
  {
    auto alice = named(sessions, guests, "ReturnAlice");
    auto bob = named(sessions, guests, "ReturnBobby");
    enter(world, {alice.get(), bob.get()});
    for (auto* returning : {alice.get(), bob.get()}) {
      clear({alice.get(), bob.get()});
      alice->control(client_command::squad_invite, wire::Writer{}.cstring("ReturnBobby").bytes);
      returning->control(client_command::leave_run);
      bob->control(client_command::squad_accept);
      world.step(0.05);
      drain({alice.get(), bob.get()});
      require(!bob->consumer.localized("Chat/Squad/Joined"),
              "Returning home must prevent accepting a pending squad invitation");
      enter(world, {returning});
      require(sessions.reward_squad(alice->session.account()).empty() &&
                  sessions.reward_squad(bob->session.account()).empty(),
              "A canceled invitation must not create a squad after reentering the game");
    }
  }

  // 2. Solo player requesting to join an existing squad (and full-squad rejection).
  {
    auto alice = named(sessions, guests, "ReqAlice");
    auto bob = named(sessions, guests, "ReqBobby");
    auto carol = named(sessions, guests, "ReqCarol");
    auto dana = named(sessions, guests, "ReqDana");
    auto fifth = named(sessions, guests, "ReqFifth");
    enter(world, {alice.get(), bob.get(), carol.get(), dana.get(), fifth.get()});
    alice->control(client_command::squad_invite, wire::Writer{}.cstring("ReqBobby").bytes);
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get(), dana.get(), fifth.get()});
    clear({alice.get(), bob.get(), carol.get(), dana.get(), fifth.get()});
    // Carol (solo) requests to join Alice+Bob's 2-person squad.
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("ReqBobby").bytes);
    bob->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get()});
    require(sessions.reward_squad(carol->session.account()).size() == 3 &&
                carol->consumer.localized("Chat/Squad/Joined") &&
                alice->consumer.localized("Chat/Squad/MemberJoined", {"ReqCarol"}),
            "Solo player requesting to join a non-full squad must join when accepted");
    // Same-squad invite is rejected.
    clear({alice.get(), carol.get()});
    carol->control(client_command::squad_invite, wire::Writer{}.cstring("ReqAlice").bytes);
    drain({alice.get(), carol.get()});
    require(carol->consumer.localized("Chat/Squad/Error/AlreadyHasSquad"),
            "Inviting an existing squadmate must be rejected");
    // Fill to 4, then Fifth's join request must report OtherPlayerSquadFull.
    dana->control(client_command::squad_invite, wire::Writer{}.cstring("ReqAlice").bytes);
    alice->control(client_command::squad_accept);
    drain({alice.get(), bob.get(), carol.get(), dana.get(), fifth.get()});
    require(sessions.reward_squad(alice->session.account()).size() == 4,
            "Fourth member join request must fill the squad to four");
    clear({fifth.get(), alice.get()});
    fifth->control(client_command::squad_invite, wire::Writer{}.cstring("ReqAlice").bytes);
    drain({fifth.get(), alice.get()});
    require(fifth->consumer.localized("Chat/CommandError/OtherPlayerSquadFull") &&
                sessions.reward_squad(fifth->session.account()).empty(),
            "Requesting to join a full squad must fail with OtherPlayerSquadFull");
    alice->control(client_command::squad_leave);
    bob->control(client_command::squad_leave);
    carol->control(client_command::squad_leave);
    drain({alice.get(), bob.get(), carol.get(), dana.get()});
  }

  // 3. Merging two squads (2+2 succeeds; 3+2 rejected without dissolving either squad).
  {
    auto a1 = named(sessions, guests, "MergeA1");
    auto a2 = named(sessions, guests, "MergeA2");
    auto b1 = named(sessions, guests, "MergeB1");
    auto b2 = named(sessions, guests, "MergeB2");
    auto c1 = named(sessions, guests, "MergeC1");
    enter(world, {a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    a1->control(client_command::squad_invite, wire::Writer{}.cstring("MergeA2").bytes);
    a2->control(client_command::squad_accept);
    b1->control(client_command::squad_invite, wire::Writer{}.cstring("MergeB2").bytes);
    b2->control(client_command::squad_accept);
    drain({a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    clear({a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    // Merge 2+2 -> 4.
    a1->control(client_command::squad_invite, wire::Writer{}.cstring("MergeB1").bytes);
    b1->control(client_command::squad_accept);
    drain({a1.get(), a2.get(), b1.get(), b2.get()});
    require(sessions.reward_squad(a1->session.account()).size() == 4 &&
                sessions.reward_squad(b2->session.account()).size() == 4,
            "Merging two 2-player squads must combine all four members into one squad");
    b2->chat("merged-squad-hello", 1);
    drain({a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    require(a1->consumer.has("merged-squad-hello") && a2->consumer.has("merged-squad-hello") &&
                b1->consumer.has("merged-squad-hello") && !c1->consumer.has("merged-squad-hello"),
            "Squad chat must deliver across all members of a merged squad");
    // Leave B2 to make squad A size 3, then form {B2, C1} size 2: merging 3+2 must be rejected.
    b2->control(client_command::squad_leave);
    b2->control(client_command::squad_invite, wire::Writer{}.cstring("MergeC1").bytes);
    c1->control(client_command::squad_accept);
    drain({a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    clear({a1.get(), a2.get(), b1.get(), b2.get(), c1.get()});
    a1->control(client_command::squad_invite, wire::Writer{}.cstring("MergeB2").bytes);
    drain({a1.get(), b2.get()});
    require(a1->consumer.localized("Chat/CommandError/SquadFull") &&
                sessions.reward_squad(a1->session.account()).size() == 3 &&
                sessions.reward_squad(b2->session.account()).size() == 2,
            "Merging squads exceeding four total members must be rejected cleanly");
  }
}
}  // namespace
int main() {
  try {
    TemporaryDirectory temporary;
    native_request_boundaries();
    channel_delivery(temporary.path / "channels.sqlite");
    slash_text_and_admin_broadcast(temporary.path / "chat-boundary.sqlite");
    squads_and_guilds(temporary.path / "groups.sqlite");
    singleton_squads(temporary.path / "singletons.sqlite");
    settings_filtering_and_restart(temporary.path / "settings.sqlite");
    validation_and_flood(temporary.path / "validation.sqlite");
    pooled_handoff(temporary.path / "handoff.sqlite");
    replaced_document(temporary.path / "replacement.sqlite");
    automatic_squads(temporary.path / "automatic.sqlite");
    hel_forbids_squads(temporary.path / "hel-squads.sqlite");
    configurable_squad_levels(temporary.path / "configured-levels.sqlite");
    cross_map_channels(temporary.path / "maps.sqlite");
    guild_tag_cache_invalidation(temporary.path / "guild-tags.sqlite");
    distant_guild_members(temporary.path / "guild-minimap.sqlite");
    distant_squad_and_transfer_replay(temporary.path / "minimap-transfer.sqlite");
    termite_mound_squad(temporary.path / "mound-squad.sqlite");
    squad_return_capacity_and_maps(temporary.path / "death-return.sqlite");
    pending_invites_and_disconnect_presence(temporary.path / "pending-invites-presence.sqlite");
    disconnected_squad_guild_tags(temporary.path / "disconnected-squad-guild-tags.sqlite");
    chat_sender_color_identities(temporary.path / "chat-sender-color-identities.sqlite");
    admin_chat_commands(temporary.path / "admin-chat-commands.sqlite");
    dead_join_and_merge_squads(temporary.path / "dead-join-merge.sqlite");
    std::cout << "Social channels, membership, validation, duplicate requests and pooled replay passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
