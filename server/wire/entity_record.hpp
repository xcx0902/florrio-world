#pragma once

#include "protocol.hpp"
#include "writer.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace florr::wire {

inline Writer& projection_u16(Writer& writer, std::uint16_t value) {
  return writer.u8(static_cast<std::uint8_t>(value)).u8(static_cast<std::uint8_t>(value >> 8));
}

// Component and field streams share the version's positive-delta encoding.
inline void projection_tags(Writer& writer, std::span<const std::uint32_t> ids) {
  std::uint32_t previous{};
  for (const auto id : ids) {
    if (id <= previous) throw std::runtime_error("Projection tags must increase");
    writer.varuint((id - previous) ^ protocol::tags::xor_mask);
    previous = id;
  }
  writer.varuint(protocol::tags::end);
}

// Callers provide semantic fields in any order. Only this encoder knows the
// sparse header and cumulative tags; changing IDs cannot underflow a delta in a
// gameplay projection helper. Payload bytes stay in one contiguous buffer.
class SparseEntity {
 public:
  explicit SparseEntity(std::uint32_t handle) : handle_(handle) {
    if (!handle) throw std::runtime_error("Invalid sparse entity handle");
  }

  template <class WritePayload>
  SparseEntity& field(std::uint32_t id, WritePayload&& write) {
    if (!id || std::any_of(fields_.begin(), fields_.end(),
                          [id](const Field& field) { return field.id == id; })) {
      throw std::runtime_error("Sparse fields must have distinct positive IDs");
    }
    const auto offset = payload_.bytes.size();
    try {
      std::forward<WritePayload>(write)(payload_);
      if (payload_.bytes.size() == offset)
        throw std::runtime_error("Sparse field payload cannot be empty");
      fields_.push_back({id, offset, payload_.bytes.size() - offset});
    } catch (...) {
      payload_.bytes.resize(offset);
      throw;
    }
    return *this;
  }
  SparseEntity& u8(std::uint32_t id, std::uint8_t value) {
    return field(id, [value](Writer& writer) { writer.u8(value); });
  }
  SparseEntity& u16(std::uint32_t id, std::uint16_t value) {
    return field(id, [value](Writer& writer) { projection_u16(writer, value); });
  }
  SparseEntity& u32(std::uint32_t id, std::uint32_t value) {
    return field(id, [value](Writer& writer) { writer.u32(value); });
  }
  SparseEntity& f32(std::uint32_t id, float value) {
    return field(id, [value](Writer& writer) { writer.f32(value); });
  }
  SparseEntity& f64(std::uint32_t id, double value) {
    return field(id, [value](Writer& writer) { writer.f64(value); });
  }
  SparseEntity& varuint(std::uint32_t id, std::uint32_t value) {
    return field(id, [value](Writer& writer) { writer.varuint(value); });
  }
  SparseEntity& cstring(std::uint32_t id, std::string_view value) {
    return field(id, [value](Writer& writer) { writer.cstring(value); });
  }
  SparseEntity& bytes(std::uint32_t id, std::span<const std::uint8_t> value) {
    return field(id, [value](Writer& writer) { writer.append(value); });
  }

  std::vector<std::uint8_t> finish() {
    std::sort(fields_.begin(), fields_.end(),
              [](const Field& left, const Field& right) { return left.id < right.id; });
    Writer writer;
    writer.u32(handle_).u8(protocol::entity_header::xor_mask).varuint(protocol::tags::end);
    std::uint32_t previous{};
    for (const auto& field : fields_) {
      writer.varuint((field.id - previous) ^ protocol::tags::xor_mask)
          .append(std::span<const std::uint8_t>(payload_.bytes).subspan(field.offset, field.size));
      previous = field.id;
    }
    return writer.varuint(protocol::tags::end).bytes;
  }

 private:
  struct Field {
    std::uint32_t id;
    std::size_t offset, size;
  };
  std::uint32_t handle_;
  Writer payload_;
  std::vector<Field> fields_;
};

struct FullGeometry {
  std::uint8_t radius_flags{};
  float radius{};
  std::uint32_t parent{};
  float y{};
  std::uint16_t angle{};
  float x{};
};

// The member order belongs to the build specification. Its cardinality and
// uniqueness are checked before writing so an incomplete future schema fails
// instead of silently constructing a type-compatible but incorrect body.
inline void write_full_geometry(
    Writer& writer, const FullGeometry& value,
    std::span<const protocol::geometry::Member> members = protocol::geometry::members) {
  using Member = protocol::geometry::Member;
  constexpr std::array required{Member::radius_flags, Member::radius, Member::parent,
                                Member::y, Member::angle, Member::x};
  if (members.size() != required.size())
    throw std::runtime_error("Incomplete full geometry schema");
  for (const auto member : required) {
    if (std::count(members.begin(), members.end(), member) != 1)
      throw std::runtime_error("Invalid full geometry schema");
  }
  for (const auto member : members) {
    switch (member) {
      case Member::radius_flags: writer.u8(value.radius_flags); break;
      case Member::radius: writer.f32(value.radius); break;
      case Member::parent: writer.u32(value.parent); break;
      case Member::y: writer.f32(value.y); break;
      case Member::angle: projection_u16(writer, value.angle); break;
      case Member::x: writer.f32(value.x); break;
    }
  }
}

inline std::vector<std::uint8_t> full_geometry_entity(
    std::uint32_t handle, const FullGeometry& value, bool arriving = false) {
  if (!handle) throw std::runtime_error("Invalid full entity handle");
  Writer writer;
  writer.u32(handle).u8(protocol::entity_header::xor_mask ^ protocol::entity_header::full ^
                        (arriving ? protocol::entity_header::arriving : 0u));
  projection_tags(writer, protocol::geometry::components);
  write_full_geometry(writer, value);
  return writer.bytes;
}

}  // namespace florr::wire
