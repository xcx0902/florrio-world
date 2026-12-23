#pragma once

#include "entity_record.hpp"
#include "protocol_limits.hpp"

#include <limits>

namespace florr::wire {

// The native Hel table has ten slots: nine leaders and the viewer's own row.
struct ScoreboardEntry {
  std::uint32_t id{}, score{};
  std::string_view name;
};

inline std::uint32_t native_score(std::uint64_t score) {
  return static_cast<std::uint32_t>(
      std::min<std::uint64_t>(score, std::numeric_limits<std::uint32_t>::max()));
}

inline std::vector<std::uint8_t> player_score_delta(std::uint32_t handle, std::uint64_t score) {
  // The native fallback converts f32 to u32 and rejects 2^32. UINT32_MAX
  // rounds up to that value, so retain the largest representable lower float.
  constexpr std::uint32_t maximum_float_score = 0xffffff00u;
  return SparseEntity(handle).f32(protocol::entity_field::player_score,
      static_cast<float>(std::min<std::uint64_t>(score, maximum_float_score))).finish();
}

inline std::vector<std::uint8_t> scoreboard_timer_delta(std::uint32_t handle,
                                                       std::uint32_t remaining,
                                                       std::uint32_t duration) {
  // Original f1568 stores fields64/67 at component18 +92/+180. f2242
  // draws remaining/duration as a bar and formats remaining as a duration via f567.
  return SparseEntity(handle).varuint(64, remaining).varuint(67, duration).finish();
}

// Original f1568 -> f783 installs component 18; f2242 consumes its IDs,
// integer scores, names, row count and alive population. See the native probe.
inline std::vector<std::uint8_t> scoreboard_delta(std::uint32_t handle,
                                                  std::span<const ScoreboardEntry> rows,
                                                  std::uint32_t alive) {
  if (rows.size() > limits::scoreboard_capacity || rows.size() > alive)
    throw std::invalid_argument("Invalid scoreboard population");
  const auto indexed = [&](Writer& writer, const auto& write) {
    for (std::size_t i = 0; i < limits::scoreboard_capacity; ++i) {
      writer.varuint(1 ^ protocol::tags::xor_mask);
      write(writer, i < rows.size() ? rows[i] : ScoreboardEntry{});
    }
    writer.varuint(protocol::tags::end);
  };
  return SparseEntity(handle)
      .field(protocol::entity_field::scoreboard_ids, [&](Writer& writer) {
        indexed(writer, [](Writer& out, const auto& row) { out.u32(row.id); });
      })
      .field(protocol::entity_field::scoreboard_scores, [&](Writer& writer) {
        indexed(writer, [](Writer& out, const auto& row) { out.varuint(row.score); });
      })
      .u8(protocol::entity_field::scoreboard_count, static_cast<std::uint8_t>(rows.size()))
      .varuint(protocol::entity_field::scoreboard_alive, alive)
      .field(protocol::entity_field::scoreboard_names, [&](Writer& writer) {
        indexed(writer, [](Writer& out, const auto& row) { out.cstring(row.name); });
      }).finish();
}

}  // namespace florr::wire
