#include "wire/codec.hpp"
#include "wire/combat_projection.hpp"
#include "wire/equipment_projection.hpp"
#include "wire/player_settings.hpp"
#include "wire/protocol.hpp"
#include "wire/reader.hpp"
#include "wire/requests.hpp"
#include "wire/writer.hpp"

#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>

namespace wire = florr::wire;
namespace protocol = wire::protocol;
using Bytes = wire::Codec::Bytes;

void require(bool condition, const std::string& message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}
template <class F>
void rejects(F&& action, const std::string& message) {
  bool rejected = false;
  try {
    action();
  } catch (const std::runtime_error&) {
    rejected = true;
  }
  require(rejected, message);
}
Bytes unhex(const std::string& text) {
  if (text == "-") {
    return {};
  }
  require(text.size() % 2 == 0, "Invalid fixture hex");
  Bytes result;
  for (std::size_t i = 0; i < text.size(); i += 2) {
    result.push_back(static_cast<std::uint8_t>(std::stoul(text.substr(i, 2), nullptr, 16)));
  }
  return result;
}
Bytes transform(wire::Codec& codec, const std::string& operation, const Bytes& bytes) {
  if (operation == "encode_client") {
    return codec.encode_client(bytes);
  }
  if (operation == "decode_client") {
    return codec.decode_client(bytes);
  }
  if (operation == "encode_server") {
    return codec.encode_server(bytes);
  }
  if (operation == "decode_server") {
    return codec.decode_server(bytes);
  }
  throw std::runtime_error("Invalid fixture operation");
}

void original_codec_fixtures() {
  std::ifstream input(WORLD_SOURCE_ROOT "/docs/protocol/fixtures/codec-original.tsv");
  require(input.good(), "Missing original Wasm codec fixture");
  std::map<std::string, wire::Codec> chains;
  std::string line;
  std::size_t count = 0;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') {
      continue;
    }
    std::string operation, chain, source_hex, result_hex;
    unsigned valid;
    std::array<std::uint32_t, 2> before{}, after{};
    std::istringstream row(line);
    require(bool(row >> operation >> chain >> valid >> source_hex >> result_hex >> before[0] >>
                 before[1] >> after[0] >> after[1]),
            "Malformed codec fixture");
    auto& codec = chains[operation + '/' + chain];
    const std::string label = operation + '/' + chain;
    require(codec.client_tx_state() == before[0] && codec.client_rx_state() == before[1],
            label + ": wrong state before original sample");
    const auto bytes = unhex(source_hex);
    if (valid) {
      require(transform(codec, operation, bytes) == unhex(result_hex),
              label + ": bytes differ from original Wasm");
      require(codec.client_tx_state() == after[0] && codec.client_rx_state() == after[1],
              label + ": state differs from original Wasm");
    } else {
      rejects([&] { transform(codec, operation, bytes); },
              label + ": invalid local frame accepted");
      require(codec.client_tx_state() == before[0] && codec.client_rx_state() == before[1],
              label + ": rejected frame advanced state");
    }
    ++count;
  }
  require(count == 500, "Incomplete original codec fixture set");
  auto& used = chains.at("encode_client/ordered-frames");
  used.reset();
  require(used.client_tx_state() == wire::Codec::client_tx_initial &&
              used.client_rx_state() == wire::Codec::client_rx_initial,
          "New physical connection did not reset both codec directions");
  std::cout << "Validated " << count << " original Wasm codec samples\n";
}

void field_boundaries() {
  const std::array<std::pair<std::uint32_t, Bytes>, 7> values{{
      {0, {0}},
      {127, {127}},
      {128, {128, 1}},
      {16383, {255, 127}},
      {16384, {128, 128, 1}},
      {0x0fffffffu, {255, 255, 255, 127}},
      {0xffffffffu, {255, 255, 255, 255, 15}},
  }};
  for (const auto& [number, encoded] : values) {
    require(wire::Writer{}.varuint(number).bytes == encoded, "Varuint canonical writer boundary");
    wire::Reader reader(encoded);
    require(reader.varuint() == number && reader.empty(), "Varuint reader boundary");
  }
  for (const auto& invalid : {Bytes{128}, Bytes{255, 255, 255, 255}, Bytes{255, 255, 255, 255, 16},
                              Bytes{128, 128, 128, 128, 128, 0}}) {
    wire::Reader reader(invalid);
    rejects([&] { (void)reader.varuint(); }, "Truncated/overflow varuint accepted");
    require(reader.position() == 0, "Failed varuint consumed bytes");
  }
  const std::array<std::pair<std::int64_t, Bytes>, 3> profile_integers{{
      {-1, {1}},
      {4'294'967'297, {0x82, 0x80, 0x80, 0x80, 0x20}},
      {std::numeric_limits<std::int64_t>::min(),
       {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 1}},
  }};
  for (const auto& [number, encoded] : profile_integers) {
    require(wire::Writer{}.varint64(number).bytes == encoded, "Profile ZigZag writer boundary");
    wire::Reader reader(encoded);
    require(reader.varint64() == number && reader.empty(), "Profile ZigZag reader boundary");
  }
  const Bytes oversized_profile_integer{0x80, 0x80, 0x80, 0x80, 0x80,
                                        0x80, 0x80, 0x80, 0x80, 2};
  wire::Reader oversized(oversized_profile_integer);
  rejects([&] { (void)oversized.varint64(); }, "Overflowing profile integer accepted");
  require(oversized.position() == 0, "Failed profile integer consumed bytes");
  // f1411/f2361 typed-I decoding rotates right17. Float bits stay raw LE.
  const Bytes fields{0x68, 0x24, 0xf0, 0xac, 0x00, 0x00, 0x80, 0x3f, 'a', 'b', 0};
  wire::Reader reader(fields);
  require(reader.u32() == 0x12345678 && reader.f32() == 1.0f && reader.cstring(2) == "ab" &&
              reader.empty(),
          "Rotated integer/raw float/string fields");
  require(wire::Writer{}.u32(0x12345678).f32(1.0f).cstring("ab").bytes == fields,
          "Rotated integer/raw float writer fields");
  require(wire::Writer{}.u8(7).varuint(129).u32(32769).bytes ==
              unhex("07810101000200"),
          "Fluent operations bypassed typed integer rotation");
  require(wire::Writer{}.raw_u32(0x12345678).bytes == unhex("78563412"),
          "Raw component-mask blobs must not rotate");
  const auto raw_mask = unhex("21000000");
  wire::Reader mask_reader(raw_mask);
  require(mask_reader.raw_u32() == 33, "Raw component-mask reader rotated its bits");
  rejects([&] { (void)reader.u8(); }, "Read past end accepted");
  require(reader.position() == fields.size(), "Failed fixed read advanced cursor");
  for (const auto& bad : {Bytes{'a', 'b'}, Bytes{'a', 'b', 'c', 0}}) {
    wire::Reader truncated(bad);
    rejects([&] { (void)truncated.cstring(2); }, "Invalid bounded C string accepted");
    require(truncated.position() == 0, "Failed C string consumed bytes");
  }
  rejects([] { wire::Writer{}.cstring(std::string_view("a\0b", 3)); },
          "Embedded NUL emitted in protocol string");
}

void economy_request_boundaries() {
  const auto frame = [](Bytes body) {
    for (std::size_t i = 0; i < body.size(); ++i) {
      body[i] ^= wire::reliable_payload_key[i & 255];
    }
    return wire::Writer{}.u8(protocol::transport::client_reliable).varuint(0).append(body).bytes;
  };
  // Original writers omit rarity for an empty descriptor; commands share a
  // stream without lengths, so one wrong boundary corrupts every later action.
  auto body = wire::Writer{}
                  .varuint(1)
                  .varuint(protocol::client_command::swap_equipment)
                  .u8(0)
                  .varuint(5)
                  .u8(1)
                  .u8(5)
                  .varuint(0)
                  .varuint(2)
                  .varuint(protocol::client_command::craft)
                  .varuint(5)
                  .varuint(128)
                  .varuint(5)
                  .u8(0)
                  .varuint(3)
                  .varuint(protocol::client_command::select_loadout)
                  .u8(1);
  for (int slot = 0; slot < 20; ++slot) {
    body.varuint(slot < 5 ? 1 : 0);
    if (slot < 5) {
      body.u8(0);
    }
  }
  body.varuint(4)
      .varuint(protocol::client_command::equip_from_inventory)
      .u8(5)
      .varuint(5)
      .u8(1)
      .varuint(5)
      .varuint(protocol::client_command::assign_secondary)
      .u8(0)
      .varuint(0)
      .varuint(6)
      .varuint(protocol::client_command::unequip_to_inventory)
      .u8(5)
      .varuint(5)
      .u8(1);
  const auto batch = wire::parse_client_requests(frame(body.bytes));
  require(batch.records.size() == 6 && !batch.opaque_tail &&
              batch.records[0].payload == Bytes({0, 5, 1, 5, 0}) &&
              batch.records[1].payload == Bytes({5, 128, 1, 5, 0}) &&
              batch.records[4].payload == Bytes({0, 0}) && batch.max_complete_sequence() == 6,
          "Economy descriptor boundaries corrupted the following request");
  const std::array<Bytes, 6> truncated_requests{
      wire::Writer{}.varuint(1).varuint(protocol::client_command::swap_equipment)
          .append(Bytes{0, 5, 0, 5}).bytes,
      wire::Writer{}.varuint(1).varuint(protocol::client_command::craft)
          .append(Bytes{5, 5, 5}).bytes,
      wire::Writer{}.varuint(1).varuint(protocol::client_command::select_loadout)
          .append(Bytes{0, 0}).bytes,
      wire::Writer{}.varuint(1).varuint(protocol::client_command::equip_from_inventory)
          .append(Bytes{0, 5}).bytes,
      wire::Writer{}.varuint(1).varuint(protocol::client_command::assign_secondary)
          .append(Bytes{0, 5}).bytes,
      wire::Writer{}.varuint(1).varuint(protocol::client_command::unequip_to_inventory)
          .append(Bytes{0, 5}).bytes};
  for (const auto& truncated : truncated_requests) {
    rejects([&] { (void)wire::parse_client_requests(frame(truncated)); },
            "Truncated economy request was accepted");
  }
}

void combat_feedback_bytes() {
  const wire::BasicEntity entity{32769, 20736, 24320, 25, 0, "Local guest", 0};
  const auto normal = wire::full_transform_entity(entity, 32771);
  const auto arriving = wire::full_transform_entity(entity, 32771, true);
  require(normal.size() == arriving.size() && normal.size() > 5,
          "Arriving transform changed the full-record schema");
  require(normal[4] == (protocol::entity_header::xor_mask ^ protocol::entity_header::full) &&
              arriving[4] == (protocol::entity_header::xor_mask ^ protocol::entity_header::full ^
                               protocol::entity_header::arriving),
          "Full entity header did not expose the native arrival bit");
  require(std::equal(normal.begin() + 5, normal.end(), arriving.begin() + 5),
          "Arrival flag changed transform or component bytes");
  wire::Equipment equipment;
  for (std::size_t slot = 0; slot < 5; ++slot) equipment[slot] = {1, 0};
  require(wire::health_delta(32769, 25, 100, 2) ==
              unhex("01000200cb01003f0000000201"),
          "Mob health bar flags changed wire layout");
  require(wire::health_delta(32769, 25, 100, 2, 50) ==
              unhex("01000200cb01003f0080000201"),
          "Original health bar flags and normalized shield must remain independent");
  for (const auto [health, amount] :
       {std::pair{100.0, 255u}, std::pair{99.999, 254u}, std::pair{50.0, 127u},
        std::pair{0.001, 1u}, std::pair{0.0, 0u}}) {
    const auto bytes = wire::health_delta(32769, health, 100);
    require(bytes[7] == amount,
            "Health must floor partial bytes without hiding tiny wounds or signaling false death");
  }
  require(wire::entity_render_flags_delta(32769, 1) ==
              unhex("01000200cb011d0101"),
          "Native disappearance flags changed wire layout");
  require(wire::portal_appearance_delta(32780) == unhex("01001800cb0147ffffff01"),
          "Recording portal RGB field changed wire layout");
  require(wire::warp_spin_delta(32769) == unhex("01000200cb01092001"),
          "Recording visible flower spin fields changed wire layout");
  require(wire::warp_departure_delta(32769) == unhex("01000200cb01000006601206000101"),
          "Recording flower departure fields changed wire layout");
  require(wire::warp_spin_delta(32769, 260) == unhex("01000200cb0109a40201") &&
              wire::warp_departure_delta(32769, 260) ==
                  unhex("01000200cb01000006e4021206000101") &&
              wire::warp_departed_delta(32769, 260) == unhex("01000200cb0109c40201"),
          "Sewers transfer must retain source flags through 292,356,324");
  const std::vector<std::vector<std::uint8_t>> closing{wire::warp_transition_command(true)};
  require(wire::snapshot_frame(1, 10, 0, {}, {}, closing) ==
              unhex("01010a00070000000000000000000b0a00000000"),
          "Native transition command must be embedded with its projection tick");
  require(wire::warp_transition_command(false) == unhex("06"),
          "Native transition reset command changed");
  for (const auto type : {63u, 66u, 70u, 83u}) {
    const auto bytes = wire::mob_appearance_delta(32772, type, 2, 3);
    wire::Reader reader(bytes);
    require(reader.u32() == 32772 && reader.u8() == protocol::entity_header::xor_mask &&
                reader.varuint() == protocol::tags::end &&
                reader.varuint() == (protocol::entity_field::flower_flags ^
                                      protocol::tags::xor_mask) &&
                reader.varuint() == (type == 70 ? 1 : 0) &&
                reader.varuint() == ((protocol::entity_field::mob_state -
                                       protocol::entity_field::flower_flags) ^
                                      protocol::tags::xor_mask) && reader.u8() == 0 &&
                reader.varuint() == ((protocol::entity_field::mob_descriptor -
                                       protocol::entity_field::mob_state) ^
                                      protocol::tags::xor_mask) &&
                reader.varuint() == type && reader.u8() == 2 &&
                reader.varuint() == ((protocol::entity_field::mob_flags -
                                       protocol::entity_field::mob_descriptor) ^
                                      protocol::tags::xor_mask) &&
                reader.u8() == 3 &&
                reader.varuint() == protocol::tags::end && reader.empty(),
            "Flower-like mob renderer requires flower state before its mob descriptor");
  }
  require(wire::mob_appearance_delta(32772, 1) == unhex("01000800cb012700160100000001"),
          "Ordinary mobs must retain their component layout");
  for (const auto type : {11u, 56u, 71u}) {
    const auto bytes = wire::mob_appearance_delta(32772, type);
    wire::Reader reader(bytes);
    require(protocol::entity_field::mob_state == 38 && protocol::entity_field::web_flags == 60 &&
                reader.u32() == 32772 && reader.u8() == protocol::entity_header::xor_mask &&
                reader.varuint() == protocol::tags::end && reader.varuint() == 39 &&
                reader.u8() == 0 && reader.varuint() == 22 && reader.varuint() == type &&
                reader.u8() == 0 && reader.varuint() == 0 && reader.u8() == 0 &&
                reader.varuint() == protocol::tags::end && reader.empty(),
            "Attached projectile source must install native mob state and omit Web");
  }
  require(wire::hit_flash_command(32769, 10, 100) == unhex("610100020019"),
          "Hit flash command changed wire layout");
  require(wire::hit_flash_command(32769, std::uint8_t{0}) == unhex("610100020000"),
          "Sponge absorption must emit the native minimum flash rather than omit the command");
  require(wire::damage_number_command(32769, 10) ==
              unhex("05010002000000002041"),
          "Damage number command changed wire layout");
  require(wire::healing_number_command(32769, 10) ==
              unhex("05010002000300002041"),
          "Healing numbers must select the frozen client's pink text kind");
  // Sewers-Battery seq15164, socket page:68090.61, tick3955651, offset775.
  require(wire::combat_number_command(8904033, 2916, 2) == unhex("050f01c2ba0200403645"),
          "Electric damage must retain the recorded cyan native text variant2");
  require(wire::combat_number_command(32769, 0, 4) == unhex("05010002000400000000") &&
              wire::combat_number_command(32769, 0, 5) == unhex("05010002000500000000"),
          "Sewers Miss and Evade must select native text kinds with zero amount");
  require(wire::drop_state_delta(32772, true, 3) ==
              unhex("01000800cb012001030301"),
          "Collected drop count changed wire layout");
  const auto equipped = wire::equipment_delta(32769, equipment);
  require(equipped.size() == 54 && equipped[8] == 1 && equipped[20] == 1 &&
              equipped[22] == 0 &&
              equipped[51] == 0 && equipped[52] == 1 && equipped[53] == 1,
          "Five Basic equipment slots did not use sparse nested descriptors");
  rejects([&] { (void)wire::drop_state_delta(32772, true, 0); },
          "Collected drop accepted an empty stack");
  rejects([&] { (void)wire::hit_flash_command(32769, 0, 100); },
          "Hit flash accepted nonpositive damage");
  rejects([&] { (void)wire::hit_flash_command(0, std::uint8_t{0}); },
          "Minimum hit flash accepted an invalid handle");
  rejects([&] { (void)wire::healing_number_command(32769, 0); },
          "Healing number accepted nonpositive healing");
}

void snapshot_command_boundary() {
  // Original f1437 advances two bytes after both its fresh entity path and its
  // old-tick blockBytes skip. The missing second byte made tag76/cmd36 read as
  // tag36/cmd19 (the low byte of handle0x8093) in the original client.
  const std::array<std::uint32_t, 1> deleted{32770};
  const std::array<Bytes, 1> entities{wire::warp_spin_delta(32769)};
  const std::array<Bytes, 1> commands{wire::damage_number_command(0x8093, 10)};
  const auto frame = wire::snapshot_frame(1, 75, 0, deleted, entities, commands);
  for (const bool replay : {false, true}) {
    wire::Reader reader(frame);
    require(reader.u8() == protocol::transport::world_snapshot && reader.varuint() == 1 &&
                reader.varuint() == 75 && reader.varuint() == 0,
            "Snapshot command boundary fixture header changed");
    const auto block_bytes = reader.varuint();
    const auto block_end = reader.position() + block_bytes;
    if (replay) {
      (void)reader.take(block_bytes);
    } else {
      require(reader.varuint() == 1, "Fresh snapshot deletion count changed");
      for (std::uint32_t byte = 0; byte < protocol::transport::snapshot_deletion_prefix_bytes; ++byte) {
        require(reader.u8() == 0, "Fresh snapshot deletion prefix changed");
      }
      require(reader.u32() == deleted[0], "Fresh snapshot deletion handle changed");
      for (std::uint32_t byte = 0; byte < protocol::transport::snapshot_entity_prefix_bytes; ++byte) {
        require(reader.u8() == 0, "Fresh snapshot entity prefix changed");
      }
      const auto record = reader.take(entities[0].size());
      require(std::equal(record.begin(), record.end(), entities[0].begin()) && reader.u32() == 0,
              "Fresh snapshot entity terminator changed");
    }
    require(reader.position() == block_end && reader.u8() == 0 && reader.u8() == 0 &&
                reader.varuint() == 76 && reader.varuint() == protocol::server_command::combat_number &&
                reader.u32() == 0x8093 && reader.u8() == 0 && reader.f32() == 10 &&
                reader.varuint() == 0 && reader.u8() == 0 && reader.u8() == 0 &&
                reader.varuint() == 0 && reader.empty(),
            "Snapshot skip consumed an embedded command tag or payload");
  }
}

void sewers_second_chance_labels() {
  // Field54 payloads from Sewers seq13523/t3680878 and seq13803/t3680924.
  // The production sparse header includes an explicit empty component stream.
  const auto active = wire::second_chance_status_label(1.465, 1.5, 29.965, 30);
  const auto cooldown = wire::second_chance_status_label(0, 1.5, 28.5, 30);
  require(active == wire::TalentStatusLabel{68, 124} &&
              cooldown == wire::TalentStatusLabel{84, 249},
          "Second Chance status labels lost their native icon or packed progress");
  require(wire::talent_status_delta(51941168, 1, active) ==
              unhex("3106601ecb0139000102447c000101"),
          "Active Second Chance must retain its recorded payload at current field81");
  require(wire::talent_status_delta(51941168, 1, cooldown) ==
              unhex("3106601ecb013900010254f9000101"),
          "Second Chance cooldown must retain its recorded payload at current field81");
  require(wire::talent_status_delta(51941168, 1, std::nullopt) ==
              unhex("3106601ecb013900000101"),
          "Ready Second Chance must remove its optional native status label");
  require(!wire::second_chance_status_label(0, 1.5, 0, 30),
          "Ready Second Chance must not display a cooldown icon");
  require(wire::second_chance_status_label(1.5, 1.5, 30, 30)->progress == 127,
          "Full native status progress must encode lower seven bits as127");
  rejects([&] { (void)wire::talent_status_delta(1, 17, active); },
          "Status label accepted an index outside the native 16-entry array");
  rejects([&] { (void)wire::second_chance_status_label(1, 0, 0, 0); },
          "Status label accepted active time without a duration");
}

void status_bar_label_encoding() {
  require(wire::zigzag_encode(0) == 0 && wire::zigzag_encode(1) == 2 &&
              wire::zigzag_encode(-1) == 1 && wire::zigzag_encode(3) == 6 &&
              wire::zigzag_encode(-122) == 243 && wire::zigzag_encode(-1094) == 2187,
          "ZigZag encoding did not match the native signed status number format");
  const auto decode_label = [](const std::vector<std::uint8_t>& bytes, std::uint32_t expected_handle,
                               std::uint32_t expected_slot, bool& present, std::uint32_t& variant,
                               std::uint32_t& id, std::uint8_t& rarity, std::uint8_t& progress,
                               std::int32_t& number) {
    wire::Reader reader(bytes);
    require(reader.u32() == expected_handle &&
                reader.u8() == protocol::entity_header::xor_mask &&
                reader.varuint() == protocol::tags::end &&
                reader.varuint() == (protocol::entity_field::status_labels ^ protocol::tags::xor_mask),
            "Status delta did not target entity_field::status_labels");
    require(reader.varuint() == (expected_slot ^ protocol::tags::xor_mask),
            "Status delta slot index mismatch");
    present = reader.u8() == 1;
    if (present) {
      variant = reader.varuint();
      id = reader.varuint();
      rarity = variant == 0 ? reader.u8() : 0;
      progress = reader.u8();
      const auto raw = reader.varuint();
      number = static_cast<std::int32_t>((raw >> 1u) ^ (~(raw & 1u) + 1u));
    }
    require(reader.varuint() == protocol::tags::end &&
                reader.varuint() == protocol::tags::end && reader.empty(),
            "Status delta had unexpected trailing bytes");
  };

  bool present{};
  std::uint32_t variant{}, id{};
  std::uint8_t rarity{}, progress{};
  std::int32_t number{};

  const auto dandelion = wire::petal_status_label(15, 15, 30, true, 3);
  require(dandelion && dandelion->number == 3 && dandelion->progress >= 128,
          "Dandelion status label must encode red debuff progress and stack count");
  decode_label(wire::petal_status_delta(99, 2, dandelion), 99, 2,
               present, variant, id, rarity, progress, number);
  require(present && variant == 0 && id == 15 && rarity == 0 && progress == dandelion->progress &&
              number == 3,
          "Dandelion status delta failed round-trip decoding");

  const auto bur = wire::petal_status_label(64, 3, 3, true, -122);
  decode_label(wire::petal_status_delta(99, 3, bur), 99, 3,
               present, variant, id, rarity, progress, number);
  require(present && variant == 0 && id == 64 && rarity == 0 && progress == 255 && number == -122,
          "Bur status delta must round-trip negative armor reduction");

  const auto clover = wire::petal_status_label(55, 1, 1, false, 0, 4);
  decode_label(wire::petal_status_delta(99, 4, clover), 99, 4,
               present, variant, id, rarity, progress, number);
  require(present && variant == 0 && id == 55 && rarity == 4 && progress == 127 && number == 0,
          "Clover status delta must preserve Legendary four-leaf rarity");

  for (const auto kind : {wire::special_status::poison, wire::special_status::pincer_slow,
                          wire::special_status::web_slow, wire::special_status::barrel_radiation}) {
    const auto special = wire::special_status_label(kind, 2, 4, true);
    decode_label(wire::special_status_delta(99, 5, special), 99, 5,
                 present, variant, id, rarity, progress, number);
    require(present && variant == 3 && id == kind && progress == special->progress && number == 0,
            "Special status delta failed variant3 round-trip decoding");
  }
  decode_label(wire::special_status_delta(99, 5, std::nullopt), 99, 5,
               present, variant, id, rarity, progress, number);
  require(!present, "Clearing a special status slot must send presence 0");
  rejects([&] { (void)wire::special_status_label(4, 1, 1, true); },
          "Special status accepted an unknown icon id");
  rejects([&] { (void)wire::special_status_delta(99, 17, std::nullopt); },
          "Special status delta accepted a slot index above 16");
}

void recorded_hit_feedback() {
  std::ifstream input(WORLD_SOURCE_ROOT "/docs/protocol/fixtures/hit-feedback-recorded.tsv");
  require(input.good(), "Missing original recording hit feedback fixtures");
  std::string line;
  std::size_t count{};
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::string recording, flash_hex, number_hex;
    std::uint32_t sequence{}, tick{}, handle{};
    double damage{}, max_health{};
    std::istringstream row(line);
    require(bool(row >> recording >> sequence >> tick >> handle >> damage >> max_health >>
                 flash_hex >> number_hex),
            "Malformed original recording hit feedback fixture");
    const auto label = recording + " seq" + std::to_string(sequence) +
                       " tick" + std::to_string(tick);
    auto flash = unhex(flash_hex), number = unhex(number_hex);
    require(!flash.empty() && flash.front() == 58 && !number.empty() && number.front() == 99,
            label + ": historical fixture command identity changed");
    // Preserve the historical recording. Translate command IDs and typed-I
    // handle bytes with an independent ROTL17 expression for this build.
    flash.front() = protocol::server_command::hit_flash;
    number.front() = protocol::server_command::combat_number;
    const auto rotated = (handle << 17) | (handle >> 15);
    for (unsigned index = 0; index < 4; ++index) {
      flash[index + 1] = number[index + 1] = static_cast<std::uint8_t>(rotated >> (8 * index));
    }
    require(wire::hit_flash_command(handle, damage, max_health) == flash,
            label + ": native flash payload differs from recording");
    require(wire::damage_number_command(handle, damage) == number,
            label + ": native damage number payload differs from recording");
    ++count;
  }
  require(count == 482, "Incomplete original recording hit feedback fixture set");
  std::cout << "Validated " << count << " recorded hit flash/damage number pairs\n";
}

void saved_loadout_settings() {
  // SwitchMap-MoveAlongBorder-PetalRoot-SaveLoadout, C->S event 5781.
  const auto recorded = unhex(
      "31032e001606210608063a064a064a0632061a0502051d0513050d050d050d050205020502050205"
      "1a0511050000803f0101");
  const auto settings = wire::parse_player_settings(recorded);
  require(settings.loadouts.size() == 1 && settings.loadouts.front().index == 0 &&
              settings.loadouts.front().zoom == 1 && !settings.auto_save &&
              settings.loadouts.front().equipment[0].type == 22 &&
              settings.loadouts.front().equipment[0].rarity == 6 &&
              settings.loadouts.front().equipment[19].type == 17,
          "Recorded preset did not match the original twenty-descriptor settings layout");
  auto encoded = wire::player_settings_command(settings);
  require(encoded.front() == protocol::server_command::settings &&
              Bytes(encoded.begin() + 1, encoded.end()) == recorded,
          "Saved-loadout restoration must preserve recorded native bytes");
  auto merged = settings;
  merged.auto_save = false;
  merged.loadouts.push_back({19, {}, 0});
  encoded = wire::player_settings_command(merged);
  const auto restored = wire::parse_player_settings(
      std::span<const std::uint8_t>(encoded).subspan(1));
  require(restored.loadouts.size() == 2 && restored.loadouts[1].index == 19 &&
              restored.loadouts[1].zoom == 0 && restored.auto_save == false,
          "Sparse saved slots or disabled auto-save did not survive native settings");
  for (std::size_t length = 0; length < recorded.size(); ++length) {
    rejects([&] { (void)wire::parse_player_settings(
        std::span<const std::uint8_t>(recorded).first(length)); },
        "Truncated saved loadout settings accepted");
  }
  rejects([&] { (void)wire::parse_player_settings(unhex("03000100")); },
          "Settings update without an outer terminator accepted");
  rejects([&] { (void)wire::parse_player_settings(unhex("051301020101")); },
          "Nonboolean loadout auto-save accepted");
}

void native_settings_roundtrip() {
  wire::PlayerSettings preferences;
  preferences.hide_other_petals = true;
  preferences.auto_save = false;
  preferences.extra_fields = {{4, {5, 'e', 'n', '_', 'U', 'S'}},
                              {5, {1}}, {7, {0}}, {16, {1}},
                              {26, {0, 255, 0, 128}}};
  preferences.loadouts.push_back({4, {}, .5f});
  const auto command = wire::player_settings_command(preferences);
  const auto restored = wire::parse_player_settings(
      std::span<const std::uint8_t>(command).subspan(1));
  require(restored.hide_other_petals == true && restored.auto_save == false &&
              restored.loadouts.size() == 1 && restored.loadouts[0].index == 4 &&
              restored.extra_fields.at(4) == preferences.extra_fields.at(4) &&
              restored.extra_fields.at(7) == std::vector<std::uint8_t>{0} &&
              restored.extra_fields.at(26) == preferences.extra_fields.at(26),
          "Native display, control, language and unknown settings must retain exact field bytes");
  auto disabled = restored;
  disabled.hide_other_petals = false;
  const auto changed = wire::player_settings_command(disabled);
  require(wire::parse_player_settings(
              std::span<const std::uint8_t>(changed).subspan(1)).hide_other_petals == false,
          "A typed setting must replace the saved raw value, including false");
  wire::PlayerSettings maximum;
  maximum.extra_fields = {{30, std::vector<std::uint8_t>(4096)},
                          {31, std::vector<std::uint8_t>(4096)}};
  maximum.hide_other_petals = true;
  for (std::uint32_t index = 0; index < 20; ++index) maximum.loadouts.push_back({index, {}, 1});
  const auto maximum_command = wire::player_settings_command(maximum);
  const auto maximum_restored = wire::parse_player_settings(
      std::span<const std::uint8_t>(maximum_command).subspan(1));
  require(maximum_restored.extra_fields.at(30).size() == 4096 &&
              maximum_restored.extra_fields.at(31).size() == 4096 &&
              maximum_restored.loadouts.size() == 20 && maximum_restored.hide_other_petals == true,
          "A complete settings response must fit the persisted byte limit plus loadouts and flags");
  rejects([&] {
    (void)wire::parse_player_settings(unhex("040a010201"));
  }, "Hide other petals must reject values outside the native boolean range");
  preferences.extra_fields[256] = {0};
  rejects([&] { (void)wire::player_settings_command(preferences); },
          "Settings tags outside the bounded native extension space accepted");
  preferences.extra_fields.erase(256);
  preferences.extra_fields[26].resize(4097);
  rejects([&] { (void)wire::player_settings_command(preferences); },
          "Oversized native settings field accepted");
}

void entity_record_encoding() {
  // Independent 52618cae renderer witnesses: health1, layer27, x29
  // become tags 0, 27 and 3 after sorting and XOR-1 delta encoding.
  const auto expected = unhex("01000200cb0100ff1b06030000a03f01");
  wire::SparseEntity unordered(32769);
  unordered.f32(protocol::entity_field::position_x, 1.25f)
      .u8(protocol::entity_field::health, 255)
      .u8(protocol::entity_field::render_layer, 6);
  require(unordered.finish() == expected,
          "Sparse fields must sort IDs while retaining their own payload bytes");
  require(wire::SparseEntity(32769)
              .u8(protocol::entity_field::render_layer, 6)
              .f32(protocol::entity_field::position_x, 1.25f)
              .u8(protocol::entity_field::health, 255).finish() == expected,
          "Sparse encoding must be independent of semantic insertion order");
  rejects([&] { unordered.u8(protocol::entity_field::health, 0); },
          "Sparse encoding accepted a duplicate field ID");
  require(unordered.finish() == expected, "Rejected duplicate replaced an existing field");
  rejects([&] { unordered.u8(0, 1); }, "Sparse encoding accepted its field terminator");
  rejects([&] { (void)wire::SparseEntity(0); }, "Sparse encoding accepted a null handle");

  using Member = protocol::geometry::Member;
  // The frozen 8dc46ade order is kept as an explicit alternate schema.
  constexpr std::array previous_members{Member::radius, Member::radius_flags, Member::x,
                                        Member::parent, Member::angle, Member::y};
  const wire::FullGeometry value{0, 25, 0x12345678, -2.5f, 0x1234, 1.25f};
  wire::Writer previous;
  wire::write_full_geometry(previous, value, previous_members);
  require(previous.bytes == unhex("0000c841000000a03f6824f0ac3412000020c0"),
          "Alternate member order must retain the selected typed integer encoding");
  wire::Writer current;
  wire::write_full_geometry(current, value);
  require(current.bytes == unhex("000000c8410000a03f000020c06824f0ac3412"),
          "Default full geometry must follow the current build schema");
  auto duplicate_members = previous_members;
  duplicate_members.back() = Member::x;
  wire::Writer invalid;
  rejects([&] { wire::write_full_geometry(invalid, value, duplicate_members); },
          "Full geometry accepted a duplicate or missing semantic member");
  rejects([&] { wire::write_full_geometry(invalid, value,
                                          std::span(previous_members).first(5)); },
          "Full geometry accepted an incomplete build schema");
  require(invalid.bytes.empty(), "Invalid geometry schema emitted a partial payload");
}

void updated_projection_layout() {
  // The new reader reordered both IDs and values. Distinct coordinates, clocks,
  // health/recharge bytes and links expose a type-compatible semantic swap.
  const wire::BasicEntity entity{32769, 1.25f, -2.5f, 25, 0x1234, "A", 2};
  const auto full_bytes = wire::full_transform_entity(entity, 32771);
  wire::Reader full(full_bytes);
  require(full.u32() == entity.handle && full.u8() ==
              (protocol::entity_header::xor_mask ^ protocol::entity_header::full) &&
              full.varuint() == (protocol::entity_component::radius ^ protocol::tags::xor_mask) &&
              full.varuint() == ((protocol::entity_component::transform -
                                  protocol::entity_component::radius) ^ protocol::tags::xor_mask) &&
              full.varuint() == protocol::tags::end && full.u8() == 0 &&
              full.f32() == entity.radius && full.f32() == entity.x &&
              full.f32() == entity.y && full.u32() == 32771 &&
              full.u16() == entity.angle && full.empty(),
          "Current full transform must read flags, radius, x, y, parent, angle");

  const auto begin_sparse = [&](wire::Reader& reader) {
    require(reader.u32() == entity.handle && reader.u8() == protocol::entity_header::xor_mask &&
                reader.varuint() == protocol::tags::end,
            "Sparse projection prefix changed");
  };
  const auto position_bytes = wire::position_delta(entity);
  wire::Reader position(position_bytes);
  begin_sparse(position);
  require(position.varuint() == 28 && position.f32() == entity.x &&
              position.varuint() == 0 && position.f32() == entity.y &&
              position.varuint() == 3 && position.u16() == entity.angle &&
              position.varuint() == protocol::tags::end &&
              position.empty(),
          "New sparse position must keep x and y on their renderer axes");

  const auto clock_bytes = wire::world_time_delta(entity.handle, 1500.5, 1700000000.25);
  wire::Reader clock(clock_bytes);
  begin_sparse(clock);
  require(clock.varuint() == (protocol::entity_field::unix_seconds ^ protocol::tags::xor_mask) &&
              clock.f64() == 1700000000.25 &&
              clock.varuint() == ((protocol::entity_field::monotonic_milliseconds -
                                    protocol::entity_field::unix_seconds) ^
                                   protocol::tags::xor_mask) &&
              clock.f64() == 1500.5 && clock.varuint() == protocol::tags::end && clock.empty(),
          "New clock IDs must transmit Unix time before monotonic time");

  const auto view_bytes = wire::view_delta(entity.handle, 32772, 4, 1.5f);
  wire::Reader view(view_bytes);
  begin_sparse(view);
  require(view.varuint() == 45 && view.u32() == 32772 &&
              view.varuint() == 6 && view.f32() == 1.5f &&
              view.varuint() == 0 && view.u8() == 4 && view.varuint() == protocol::tags::end && view.empty(),
          "New view must retain zoom, title flags, and followed handle boundaries");
  const auto camera_bytes = wire::camera_delta(entity.handle, entity.x, entity.y);
  wire::Reader camera(camera_bytes);
  begin_sparse(camera);
  require(camera.varuint() == 46 && camera.f32() == entity.x &&
              camera.varuint() == 2 && camera.f32() == entity.y &&
              camera.varuint() == protocol::tags::end && camera.empty(),
          "New camera fields must send horizontal before vertical coordinates");
  const auto camera_x_only_bytes =
      wire::camera_delta(entity.handle, std::optional<float>{entity.x}, std::nullopt);
  wire::Reader camera_x_only(camera_x_only_bytes);
  begin_sparse(camera_x_only);
  require(camera_x_only.varuint() == (protocol::entity_field::camera_x ^ protocol::tags::xor_mask) &&
              camera_x_only.f32() == entity.x &&
              camera_x_only.varuint() == protocol::tags::end && camera_x_only.empty(),
          "Horizontal-only camera delta must omit camera_y");
  const auto camera_y_only_bytes =
      wire::camera_delta(entity.handle, std::nullopt, std::optional<float>{entity.y});
  wire::Reader camera_y_only(camera_y_only_bytes);
  begin_sparse(camera_y_only);
  require(camera_y_only.varuint() == (protocol::entity_field::camera_y ^ protocol::tags::xor_mask) &&
              camera_y_only.f32() == entity.y &&
              camera_y_only.varuint() == protocol::tags::end && camera_y_only.empty(),
          "Vertical-only camera delta must omit camera_x");
  rejects([&] {
    (void)wire::camera_delta(entity.handle, std::optional<float>{}, std::optional<float>{});
  }, "Empty camera delta must be rejected");

  // 52618cae stores layer27 before flags28, then name58 and metadata59.
  require(wire::entity_style_delta(entity.handle, "A", 6) ==
              unhex("01000200cb011a0600001f4100000001"),
          "Style must retain renderer semantics and the current primary nickname slot");
  require(wire::entity_render_style_delta(entity.handle, 6) ==
              unhex("01000200cb011a06000001"),
          "Render-only style must omit name and name_metadata fields so component 15 is not installed");
  require(wire::petal_slot_delta(entity.handle, 2, 64, 128, true) ==
              unhex("01000200cb0117800100400002000201"),
          "Slot recharge, index, health and flags must follow the current native field order");
  require(wire::petal_slot_delta(entity.handle, 2, 64, 128, true, true) ==
              unhex("01000200cb0117800100400002000301"),
          "Native slot locking must compose with the independent disabled cross");
  // The original transform resolves the attachment link independently of the
  // petal sort owner. See the current original-Wasm field audit.
  require(protocol::entity_field::petal_owner == 101 &&
              protocol::entity_field::attached_source == 100,
          "Current owner and transform parent fields must retain distinct native semantics");
  require(wire::petal_owner_delta(entity.handle, 32772) ==
              unhex("01000200cb01640100080001"),
          "Petal sorting must use the owner field instead of transform attachment");
  require(wire::entity_attachment_delta(entity.handle, 32772) ==
              unhex("01000200cb01650100080001"),
          "Transform attachment must update the native parent without replacing owner");
  require(wire::entity_attachment_delta(entity.handle, 0) ==
              unhex("01000200cb01650000000001"),
          "Detachment must explicitly clear the transform parent");
  require(wire::mob_web_appearance_delta(entity.handle, 32772, 3) ==
              unhex("01000200cb013d032900000000000100080001"),
          "Web component and owner must use the verified native renderer fields");
  require(wire::mob_projectile_appearance_delta(entity.handle, 5, 32772) ==
              unhex("01000200cb01590500000a00000000000100080001"),
          "Projectile owner and attachment fields must retain separate meanings");
  require(wire::mob_state_delta(entity.handle, 1) == unhex("01000200cb01270101"),
          "Mob animation state must use its own component instead of Web");
  require(wire::mob_appearance_delta(entity.handle, 57, 4) ==
              unhex("01000200cb12012700163904000001"),
          "Dummy appearance must install native component19 without a payload");
}

void ocean_jungle_native_fields() {
  // Ocean-2 head/body masks differ by mask bit8. State byte0 still installs
  // the native head marker, so bodies must omit the field entirely.
  for (const auto type : {34u, 35u}) {
    const auto bytes = wire::mob_appearance_delta(32769, type, 2);
    wire::Reader reader(bytes);
    require(reader.u32() == 32769 && reader.u8() == protocol::entity_header::xor_mask &&
                reader.varuint() == protocol::tags::end,
            "Leech appearance must retain its sparse header");
    if (type == 34) {
      require(reader.varuint() == (protocol::entity_field::mob_state ^ protocol::tags::xor_mask) &&
                  reader.u8() == 0,
              "Leech head must install its native animation-state marker");
    }
    const auto preceding = type == 34 ? protocol::entity_field::mob_state : 0u;
    require(reader.varuint() == ((protocol::entity_field::mob_descriptor - preceding) ^ protocol::tags::xor_mask) &&
                reader.varuint() == type && reader.u8() == 2 &&
                reader.varuint() == ((protocol::entity_field::mob_flags -
                                       protocol::entity_field::mob_descriptor) ^ protocol::tags::xor_mask) &&
                reader.u8() == 0,
            "Leech descriptor and flags must retain their native component");
    require(reader.varuint() == protocol::tags::end && reader.empty(),
            "Leech body must omit animation state while retaining descriptor and flags");
  }

  // Current field102 reads a typed u32 entity handle, independently of the
  // field101 petal-owner link and the field100 attachment link.
  require(protocol::entity_field::segment_leader == 102,
          "Segment link must retain the original sparse field ID");
  require(wire::segment_leader_delta(32769, 0x12345678) ==
              unhex("01000200cb01676824f0ac01"),
          "Segment leader must use a fixed four-byte little-endian handle");
  require(wire::segment_leader_delta(32769) == unhex("01000200cb01670000000001"),
          "Segment heads must expose the native component with a null leader");
  rejects([&] { (void)wire::segment_leader_delta(0, 32769); },
          "Segment link accepted a null entity");
  rejects([&] { (void)wire::segment_leader_delta(32769, 32769); },
          "Segment link accepted a self cycle");

  // Jungle native6/7 and Ocean-2 native8 were observed in full mask0x4ea.
  // Sparse projection must select the same native factories and preserve the
  // Wasp missile's source after its separate transform attachment is cleared.
  require(wire::mob_projectile_appearance_delta(32769, 6, 32772) ==
              unhex("01000200cb01590600000a00000000000100080001"),
          "Mantis pea must select native projectile type6");
  require(wire::mob_projectile_appearance_delta(32769, 7, 32772, true) ==
              unhex("01000200cb01590700000a01000800000100080001"),
          "Mounted Wasp missile must retain both source and attachment");
  require(wire::mob_projectile_appearance_delta(32769, 7, 32772) ==
              unhex("01000200cb01590700000a00000000000100080001"),
          "Fired Wasp missile must retain its source while detaching");
  require(wire::mob_projectile_appearance_delta(32769, 8, 32772) ==
              unhex("01000200cb01590800000a00000000000100080001"),
          "Shell pearl must select native projectile type8");
  require(wire::mob_projectile_appearance_delta(32769, 11, 32772, true) ==
              unhex("01000200cb01590b00000a01000800000100080001"),
          "Mounted Mecha Wasp missile must select native projectile type11");
  require(wire::mob_web_appearance_delta(32769, 32772, 2) ==
              unhex("01000200cb013d022900000000000100080001"),
          "Mecha Spider's hostile Electric Web must retain native web flags2");
  rejects([&] { (void)wire::mob_projectile_appearance_delta(32769, 7, 0, true); },
          "Mounted missile accepted a null attachment source");
}

void updated_identity_layout() {
  wire::GuestProfile profile;
  profile.token = "test";
  profile.selected_main_map = 1;
  const auto bytes = wire::profile_command(profile);
  wire::Reader command(bytes);
  require(command.varuint() == protocol::server_command::profile,
          "Profile used the old reliable command ID");
  const auto body_length = command.varuint();
  wire::Reader body(command.take(body_length));
  require(command.empty() && body.varuint() == protocol::profile::version &&
              body.cstring() == "test" && body.cstring().empty() && body.cstring().empty() &&
              body.u8() == 0 && body.varint64() == 0 && body.varint64() == 0,
          "Version-12 profile prefix changed");
  for (std::size_t index = 0; index < profile.inventory.size(); ++index) {
    require(body.varuint() == 0, "Profile inventory boundary changed");
  }
  (void)body.take(profile.progress.size());
  require(body.u8() == 0 && body.varint64() == 0 && body.varuint() == 0 &&
              body.varuint() == (protocol::profile::talents ^ protocol::tags::xor_mask) &&
              body.varuint() == profile.talents.size(),
          "hasPasskey=false must share the existing packed flags byte");
  (void)body.take(profile.talents.size());
  require(body.varuint() == ((protocol::profile::visited_maps - protocol::profile::talents) ^
                              protocol::tags::xor_mask) &&
              body.varuint() == 2 && body.u16() == 0 &&
              body.varuint() == ((protocol::profile::selected_map -
                                 protocol::profile::visited_maps) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.varuint() == 1 &&
              body.varuint() == ((protocol::profile::trader_used_at -
                                 protocol::profile::selected_map) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.u8() == 0 &&
              body.varuint() == ((protocol::profile::oracle_used_at -
                                 protocol::profile::trader_used_at) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.u8() == 0 &&
              body.varuint() == ((protocol::profile::locked_shop -
                                 protocol::profile::oracle_used_at) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.varuint() == 0 &&
              body.varuint() == ((protocol::profile::bonus_activated_at -
                                 protocol::profile::locked_shop) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.u8() == 0 &&
              body.varuint() == ((protocol::profile::bonus_streak -
                                 protocol::profile::bonus_activated_at) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.varuint() == 0 &&
              body.varuint() == ((protocol::profile::hel_until -
                                 protocol::profile::bonus_streak) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.u8() == 0 &&
              body.varuint() == ((protocol::profile::crystal_energy -
                                 protocol::profile::hel_until) ^ protocol::tags::xor_mask) &&
              body.varuint() == 1 && body.u8() == 0 &&
              body.varuint() == protocol::tags::end && body.empty(),
          "Profile extensions moved after the Passkey flag");
  const std::array<wire::ReliableCommand, 1> commands{{{1, wire::identity_command("guest")}}};
  require(wire::reliable_frame(0, commands) == unhex("050068d8ddba68be6fef"),
          "Reliable payload must use the updated original-client static key");
}

int main() {
  try {
    original_codec_fixtures();
    field_boundaries();
    economy_request_boundaries();
    combat_feedback_bytes();
    snapshot_command_boundary();
    sewers_second_chance_labels();
    status_bar_label_encoding();
    recorded_hit_feedback();
    saved_loadout_settings();
    native_settings_roundtrip();
    entity_record_encoding();
    updated_projection_layout();
    ocean_jungle_native_fields();
    updated_identity_layout();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
