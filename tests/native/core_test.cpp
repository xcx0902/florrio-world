#include "core/bytes.hpp"
#include "core/clock.hpp"
#include "core/coordinates.hpp"
#include "core/hash.hpp"
#include "core/id.hpp"
#include "core/json.hpp"
#include "core/math.hpp"
#include "core/numeric.hpp"
#include "core/rng.hpp"
#include "core/spatial.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace core = florr::core;

namespace {
int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL " << message << '\n';
  }
}
template <class F>
void rejects(F&& action, const std::string& message) {
  bool rejected{};
  try {
    action();
  } catch (const std::exception&) {
    rejected = true;
  }
  check(rejected, message);
}

void bytes_contract() {
  core::ByteWriter writer;
  writer.u8(0x12).u16(0x3456).u32(0x789abcde).u64(0x0102030405060708ULL);
  const auto bytes = writer.bytes;
  core::ByteReader reader(bytes);
  check(reader.u8() == 0x12, "u8 round trip");
  check(reader.u16() == 0x3456, "u16 little-endian");
  check(reader.u32() == 0x789abcde, "u32 little-endian");
  check(reader.u64() == 0x0102030405060708ULL, "u64 little-endian");
  check(reader.empty(), "reader consumed the whole frame");

  // Canonical varuint boundaries from the current wire reader.
  for (const std::uint32_t value : {0U, 1U, 127U, 128U, 16383U, 16384U, 0x0fffffffU,
                                    std::uint32_t{0xffffffffU}}) {
    core::ByteWriter encoded;
    encoded.varuint(value);
    core::ByteReader decoded(encoded.bytes);
    check(decoded.varuint() == value && decoded.empty(), "varuint round trip");
  }
  // Five-group value whose fifth group is above 0x0f is an overflow, not a wrap.
  const std::vector<std::uint8_t> overflow{0xff, 0xff, 0xff, 0xff, 0x1f};
  core::ByteReader overflowing(overflow);
  rejects([&] { overflowing.varuint(); }, "varuint high fifth group rejected");
  check(overflowing.position() == 0, "failed varuint leaves the cursor unchanged");
  const std::vector<std::uint8_t> unterminated{0x80, 0x80};
  core::ByteReader truncated(unterminated);
  rejects([&] { truncated.varuint(); }, "unterminated varuint rejected");

  // A failed fixed read never partially consumes.
  core::ByteReader short_frame(std::vector<std::uint8_t>{1, 2});
  rejects([&] { short_frame.u32(); }, "truncated u32 rejected");
  check(short_frame.position() == 0, "failed u32 leaves the cursor unchanged");

  core::ByteWriter named;
  named.cstring("garden");
  core::ByteReader text(named.bytes);
  check(text.cstring() == "garden", "cstring round trip");
  const std::vector<std::uint8_t> no_terminator{'a', 'b'};
  core::ByteReader unterminated_string(no_terminator);
  rejects([&] { unterminated_string.cstring(); }, "unterminated cstring rejected");
}

void numeric_contract() {
  check(core::wire_f32(1.5).value() == 1.5f, "f32 narrowing of a representable value");
  check(!core::wire_f32(std::numeric_limits<double>::quiet_NaN()), "NaN refused for wire");
  check(!core::wire_f32(std::numeric_limits<double>::infinity()), "Inf refused for wire");
  check(!core::wire_f32(1e300), "out-of-f32-range value refused");

  const auto angle = core::normalize_angle(3 * core::pi);
  check(angle && std::abs(std::abs(*angle) - core::pi) < 1e-12,
        "angle wraps to the +/-pi boundary");
  const auto quarter = core::normalize_angle(core::pi / 2);
  check(quarter && std::abs(*quarter - core::pi / 2) < 1e-12, "in-range angle is unchanged");
  check(!core::normalize_angle(std::numeric_limits<double>::infinity()),
        "infinite angle refused");

  check(core::quantize(1.0 / 3.0, 1e6).value() == 333333, "quantize rounds to micro-units");
  check(!core::quantize(std::numeric_limits<double>::quiet_NaN(), 1),
        "non-finite quantize refused");

  const auto clamped = core::clamp_to_disc({10, 0}, 5, 1);
  check(std::abs(clamped.length() - 4) < 1e-12, "disc clamp keeps the direction and radius");
  check(core::overlaps({0, 0}, 1, {1.5, 0}, 1), "overlap predicate");
  check(!core::overlaps({0, 0}, 1, {2.5, 0}, 1), "separated bodies do not overlap");
}

void identity_contract() {
  core::IdSequence<core::LifeTag> lives;
  const auto first = lives.next();
  check(first.valid() && first.value() == 1, "ID sequence starts at one");
  lives.observe(core::LifeId(40));
  check(lives.next().value() == 41, "observed identity advances the sequence without reuse");

  // Distinct typed IDs cannot be compared or assigned across tags: this is a
  // compile-time property, so only the runtime value semantics are tested here.
  check(!core::LifeId{}.valid(), "default ID is invalid");

  const auto handle = core::WireHandle::from_parts(1, 2);
  check(handle.value() == 65537, "wire handle layout matches slot 1 generation 2");
  check(handle.slot() == 1 && handle.generation() == 2, "wire handle decodes back");
  check(core::WireHandle(32769).slot() == 1, "32769 decodes as slot 1 generation 1");
  rejects([] { core::WireHandle::from_parts(0, 1); }, "slot zero wire handle refused");
  rejects([] { core::WireHandle::from_parts(1, 0); }, "generation zero wire handle refused");
  rejects([] { core::WireHandle::from_parts(40000, 1); }, "out-of-range slot refused");
}

void hash_contract() {
  // FIPS 180-2 test vectors.
  check(core::sha256_hex("") ==
            "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
        "SHA-256 empty vector");
  check(core::sha256_hex("abc") ==
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
        "SHA-256 abc vector");
  check(core::sha256_hex(std::string(1000, 'a')) ==
            "41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3",
        "SHA-256 multi-block vector");
  core::Sha256 streaming;
  streaming.update_text("a");
  streaming.update_text("b");
  streaming.update_text("c");
  const auto digest = streaming.finish();
  check(core::hex_encode(digest) ==
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
        "streaming SHA-256 matches the one-shot digest");
}

void clock_contract() {
  core::FixedScheduler defaults;
  (void)defaults.advance(0);
  auto default_result = defaults.advance(core::milliseconds(29));
  check(default_result.steps == 0 && !default_result.publish,
        "default scheduler waits for the full 30 ms interval");
  for (const int elapsed : {30, 60, 90, 120}) {
    default_result = defaults.advance(core::milliseconds(elapsed));
    check(default_result.steps == 1 && default_result.publish,
          "default scheduler simulates and publishes every 30 ms");
  }

  core::Intervals intervals;
  intervals.simulation_step = core::milliseconds(50);
  intervals.publish = core::milliseconds(100);
  core::FixedScheduler scheduler(intervals, 4);
  auto result = scheduler.advance(0);
  check(result.steps == 0 && !result.publish, "first advance only baselines");
  result = scheduler.advance(core::milliseconds(100));
  check(result.steps == 2, "100 ms produces two 50 ms steps");
  check(result.publish, "publish cadence fires with the simulated time");
  check(scheduler.tick() == 2, "scheduler exposes the simulated tick");

  // A long stall is clamped: four steps at most, then a resync record.
  result = scheduler.advance(core::milliseconds(10'000));
  check(result.steps == 4, "a long stall is clamped to the catch-up cap");
  check(result.resyncs == 1 && result.discarded_steps > 0, "a long stall reports a resync");

  // Backwards time re-baselines instead of replaying.
  const auto before = scheduler.tick();
  result = scheduler.advance(0);
  check(result.steps == 0 && result.backward_jumps == 1, "backwards clock does not replay");
  check(scheduler.tick() == before, "backwards clock does not advance the tick");

  rejects(
      [] {
        core::Intervals invalid;
        invalid.simulation_step = 0;
        core::FixedScheduler rejected(invalid, 1);
      },
      "zero simulation step refused");

  core::ManualWallClock wall(1'000'000);
  core::WallTimer timer(wall, 60'000);
  check(!timer.due(), "wall timer baselines on first check");
  wall.advance(59'999);
  check(!timer.due(), "wall timer is not due before its period");
  wall.advance(1);
  check(timer.due(), "wall timer becomes due at its period");
  wall.advance(600'000);
  check(timer.due(), "a missed wall period fires once, not a backlog");
  check(!timer.due(), "the wall timer does not fire twice in one period");
}

void rng_contract() {
  core::RngStreams left(42);
  core::RngStreams right(42);
  for (int index = 0; index < 16; ++index) {
    check(left.uniform_u64(core::RngStream::combat) ==
              right.uniform_u64(core::RngStream::combat),
          "same seed replays the combat stream");
  }
  core::RngStreams isolated(42);
  (void)isolated.uniform_u64(core::RngStream::ecology);
  check(isolated.uniform_u64(core::RngStream::economy) ==
            core::RngStreams(42).uniform_u64(core::RngStream::economy),
        "drawing from ecology does not move the economy stream");

  core::RngStreams bounded(7);
  for (int index = 0; index < 1000; ++index) {
    check(bounded.below(core::RngStream::effects, 7) < 7, "below() stays in range");
    const double unit = bounded.unit(core::RngStream::economy);
    check(unit >= 0 && unit < 1, "unit() stays in [0,1)");
  }
  rejects([] { core::RngStreams(1).below(core::RngStream::combat, 0); },
          "zero RNG bound refused");

  // Credential entropy is a separate interface from the gameplay streams.
  core::SystemEntropy entropy;
  std::vector<std::uint8_t> material(32);
  entropy.fill(material);
  bool non_zero = false;
  for (const auto byte : material) {
    non_zero = non_zero || byte != 0;
  }
  check(non_zero, "system entropy produces non-zero material");
}

void spatial_contract() {
  core::QuadTree tree(core::Aabb{0, 0, 1000, 1000}, 4, 8);
  for (std::uint32_t index = 1; index <= 200; ++index) {
    const double x = (index * 37) % 980 + 10;
    const double y = (index * 61) % 980 + 10;
    tree.insert(index, core::aabb_around({x, y}, 6));
  }
  check(tree.size() == 200, "quadtree stores every body");

  std::vector<std::size_t> candidates;
  tree.query(core::Aabb{0, 0, 1000, 1000}, candidates);
  check(candidates.size() == 200, "full-box query returns every body");
  check(std::is_sorted(candidates.begin(), candidates.end()), "query results are sorted");

  tree.query(core::Aabb{-100, -100, 0, 0}, candidates);
  check(candidates.empty(), "a disjoint query returns nothing");

  // The index must agree with a brute-force scan for every query.
  bool agree = true;
  for (std::uint32_t round = 0; round < 40; ++round) {
    const double x = (round * 97) % 900;
    const double y = (round * 53) % 900;
    const core::Aabb area{x, y, x + 120, y + 120};
    tree.query(area, candidates);
    std::set<std::size_t> expected;
    for (std::uint32_t index = 1; index <= 200; ++index) {
      const double bx = (index * 37) % 980 + 10;
      const double by = (index * 61) % 980 + 10;
      if (core::aabb_around({bx, by}, 6).intersects(area)) {
        expected.insert(index);
      }
    }
    agree = agree && candidates == std::vector<std::size_t>(expected.begin(), expected.end());
  }
  check(agree, "quadtree query matches brute force");

  tree.remove(1);
  check(tree.size() == 199, "remove drops one body");
  tree.update(2, core::aabb_around({500, 500}, 6));
  tree.compact();
  tree.query(core::Aabb{450, 450, 550, 550}, candidates);
  check(std::find(candidates.begin(), candidates.end(), 2) != candidates.end(),
        "update moves a body to the new area");
  tree.query(core::Aabb{0, 0, 40, 40}, candidates);
  check(std::find(candidates.begin(), candidates.end(), 2) == candidates.end(),
        "the updated body left its old area");
  core::QuadTree moving(core::Aabb{0, 0, 100, 100}, 2, 4);
  moving.insert(1, {10, 10, 11, 11});
  moving.insert(2, {12, 12, 13, 13});
  moving.insert(3, {50, 50, 50, 50});
  moving.remove(1);
  moving.update(2, {14, 14, 15, 15});
  moving.compact();
  moving.insert(4, {79, 79, 80, 80});
  moving.update(3, {50, 55, 51, 56});
  moving.query({50, 54, 50, 57}, candidates);
  check(candidates == std::vector<std::size_t>{3}, "query keeps inclusive split boundaries");
  moving.remove(2);
  moving.insert(4, {90, 90, 91, 91});
  moving.query(moving.bounds(), candidates);
  check(candidates == std::vector<std::size_t>{3, 4} && moving.size() == 2,
        "moving, removing and replacing items after compaction preserves their locations");
  moving.clear();
  check(moving.size() == 0 && moving.node_count() == 1, "clear resets the tree to its root");
  moving.insert(4, {10, 10, 11, 11});
  moving.insert(7, {10, 10, 11, 11});
  moving.insert(8, {89, 89, 90, 90});
  moving.query({9, 9, 12, 12}, candidates);
  check(candidates == std::vector<std::size_t>{4, 7}, "reused nodes retain only new items");
  moving.insert(9, {-200, -200, -190, -190});
  moving.query({-201, -201, -189, -189}, candidates);
  check(candidates == std::vector<std::size_t>{9} &&
            moving.any({-201, -201, -189, -189}, [](std::size_t id) { return id == 9; }),
        "query and early-exit search include bodies wholly outside the root bounds");
  moving.update(8, {200, 200, 210, 210});
  moving.query({210, 210, 220, 220}, candidates);
  check(candidates == std::vector<std::size_t>{8},
        "a body moved outside the map retains inclusive query boundaries");
  moving.remove(8);
  moving.query({200, 200, 220, 220}, candidates);
  check(candidates.empty(), "removing an out-of-bounds body clears its query entry");

  rejects([&] { tree.insert(9, core::Aabb{5, 5, 1, 1}); }, "inverted box refused");
  rejects([&] { tree.query(core::Aabb{0, 0, -1, 10}, candidates); }, "inverted query refused");
}

void snapshot_grid_contract() {
  core::SnapshotGrid grid({0, 0, 49152, 49152});
  std::vector<std::size_t> hits;
  grid.insert(1, {-1, -1, 50000, 50000});
  grid.query({50000, 50000, 51000, 51000}, hits);
  check(hits == std::vector<std::size_t>{1}, "oversized box works with empty finer levels");
  grid.clear();
  std::vector<core::Aabb> boxes{{-100, -100, -10, -10}, {380, 380, 384, 384},
                                {384, 384, 384, 384}, {50000, 50000, 50001, 50001}};
  for (int i = 0; i < 300; ++i) {
    const double x = (i * 7121) % 53000 - 2000;
    const double y = (i * 1931) % 53000 - 2000;
    boxes.push_back(core::aabb_around({x, y}, i % 5 == 0 ? i * 31.0 : i * 2.0));
  }
  for (std::uint32_t i = 0; i < boxes.size(); ++i) grid.insert(i, boxes[i]);
  std::size_t visits{};
  check(grid.any(boxes[80], [&](std::uint32_t slot) {
          ++visits;
          return slot == 80;
        }) && visits > 0,
        "grid any finds a matching slot");
  visits = 0;
  check(!grid.any(boxes[80], [&](std::uint32_t) {
          ++visits;
          return false;
        }) && visits > 0,
        "grid any exhausts candidates when no predicate matches");
  for (const auto& area : boxes) {
    std::vector<std::size_t> expected;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      if (area.intersects(boxes[i])) expected.push_back(i);
    }
    grid.query(area, hits);
    check(hits == expected, "reused grid returns each intersecting slot once in order");
  }
}

void coordinates_contract() {
  core::CoordinateMapping mapping{core::unknown_scale("not measured"), core::unknown_scale("n/a")};
  check(!mapping.tile_to_sim(core::TilePosition{10, 20}), "unknown tile scale refuses conversion");
  check(!mapping.sim_to_wire(100), "unknown wire scale refuses conversion");

  mapping.tile_to_sim_scale = core::local_choice_scale(5, "development only");
  const auto position = mapping.tile_to_sim(core::TilePosition{10, 20});
  check(position && position->x == 50 && position->y == 100, "explicit scale converts");
  const auto back = mapping.sim_to_tile({50, 100});
  check(back && back->x == 10 && back->y == 20, "explicit scale inverts");
  rejects([] { core::local_choice_scale(0, "zero"); }, "zero scale refused");
  rejects([] { core::measured_scale(1, ""); }, "measured scale without evidence refused");
}

void json_contract() {
  const auto parsed = core::parse_json(R"({"a":1,"b":[true,null,"x"],"c":{"d":-2.5}})");
  check(parsed.at("a").as_integer() == 1, "JSON integer");
  check(parsed.at("b").at(0).as_bool(), "JSON boolean");
  check(parsed.at("b").at(1).is_null(), "JSON null");
  check(parsed.at("b").at(2).as_string() == "x", "JSON string");
  check(parsed.at("c").at("d").as_number() == -2.5, "JSON negative fraction");
  check(parsed.find("missing") == nullptr, "missing JSON key reports absence");

  rejects([] { core::parse_json(R"({"a":1,"a":2})"); }, "duplicate JSON key refused");
  rejects([] { core::parse_json(R"({"a":1} trailing)"); }, "trailing JSON data refused");
  rejects([] { core::parse_json(R"({"a":01})"); }, "leading zero refused");
  rejects([] { core::parse_json(R"({"a":1e999})"); }, "non-finite JSON number refused");
  rejects([] { core::parse_json(R"({"a":})"); }, "missing JSON value refused");
  rejects([] { core::parse_json(R"([1,2,3,)"); }, "trailing JSON comma refused");
  std::string deep = "[";
  for (int index = 0; index < 40; ++index) {
    deep += '[';
  }
  rejects([&] { core::parse_json(deep); }, "deeply nested JSON refused");
  check(core::parse_json(R"("\u00e9")").as_string() == "\xc3\xa9", "JSON \\u escape decodes");
}
}  // namespace

int main() {
  bytes_contract();
  numeric_contract();
  identity_contract();
  hash_contract();
  clock_contract();
  rng_contract();
  spatial_contract();
    snapshot_grid_contract();
  coordinates_contract();
  json_contract();
  if (failures != 0) {
    std::cerr << failures << " core contract failure(s)\n";
    return 1;
  }
  std::cout << "core contracts passed\n";
  return 0;
}
