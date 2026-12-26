#pragma once

#include "core/math.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace florr::core {

// Build once per frozen set of boxes. Each slot is inserted once, so a query
// never needs a visited set. Clamping the cell (not the box) also covers bodies
// and queries outside the map. Only the final intersection uses world units.
class SnapshotGrid {
 public:
  explicit SnapshotGrid(Aabb bounds);
  void clear();
  void insert(std::uint32_t slot, const Aabb& box);
  void query(const Aabb& area, std::vector<std::size_t>& out) const;
  [[nodiscard]] std::size_t owned_bytes() const {
    std::size_t bytes = items_.capacity() * sizeof(Item);
    for (const auto& level : levels_) bytes += level.capacity() * sizeof(std::uint32_t);
    return bytes;
  }

  template <typename Visit>
  void for_each(const Aabb& area, Visit visit) const {
    if (!area.valid()) throw std::invalid_argument("Invalid grid query");
    // A box starts in its indexed cell and reaches at most one cell farther
    // on each axis. Larger boxes live in the next coarser grid.
    auto cells = range(area);
    for (unsigned i = 0; i < active_levels_; ++i) {
      const auto& level = levels_[i];
      if (level.empty()) {
        cells.coarsen();
        continue;
      }
      const auto left = cells.left > 0 ? cells.left - 1 : 0;
      const auto top = cells.top > 0 ? cells.top - 1 : 0;
      for (auto y = top; y <= cells.bottom; ++y) {
        for (auto x = left; x <= cells.right; ++x) {
          auto cursor = level[y * cells.width + x];
          while (cursor) {
            const auto& item = items_[cursor - 1];
            if (item.box.intersects(area)) visit(item.slot);
            cursor = item.next;
          }
        }
      }
      cells.coarsen();
    }
  }
  template <typename Predicate>
  [[nodiscard]] bool any(const Aabb& area, Predicate matches) const {
    if (!area.valid()) throw std::invalid_argument("Invalid grid query");
    auto cells = range(area);
    for (unsigned i = 0; i < active_levels_; ++i) {
      const auto& level = levels_[i];
      if (level.empty()) {
        cells.coarsen();
        continue;
      }
      const auto left = cells.left > 0 ? cells.left - 1 : 0;
      const auto top = cells.top > 0 ? cells.top - 1 : 0;
      for (auto y = top; y <= cells.bottom; ++y) {
        for (auto x = left; x <= cells.right; ++x) {
          auto cursor = level[y * cells.width + x];
          while (cursor) {
            const auto& item = items_[cursor - 1];
            if (item.box.intersects(area) && matches(item.slot)) return true;
            cursor = item.next;
          }
        }
      }
      cells.coarsen();
    }
    return false;
  }

 private:
  struct Item {
    Aabb box;
    std::uint32_t slot;
    std::uint32_t next;
  };
  static constexpr unsigned scale = 4;
  static constexpr unsigned max_width = 128;
  struct Cells {
    unsigned left, top, right, bottom, width;
    void coarsen() {
      left /= scale;
      top /= scale;
      right /= scale;
      bottom /= scale;
      width = (width + scale - 1) / scale;
    }
  };
  [[nodiscard]] unsigned cell(double coordinate, double origin) const {
    return static_cast<unsigned>(std::clamp((coordinate - origin) * inverse_size_,
                                            0.0, static_cast<double>(width_ - 1)));
  }
  [[nodiscard]] Cells range(const Aabb& box) const {
    return {cell(box.min_x, bounds_.min_x), cell(box.min_y, bounds_.min_y),
            cell(box.max_x, bounds_.min_x), cell(box.max_y, bounds_.min_y), width_};
  }
  Aabb bounds_;
  double inverse_size_;
  unsigned width_;
  // At most 128, 32, 8, 2 cells per axis. Every box fits on the last level.
  std::array<std::vector<std::uint32_t>, 4> levels_;
  unsigned active_levels_{};
  std::vector<Item> items_;
};

// Deterministic quadtree over a fixed world box, adapted from legacy
// engine/sim/quadtree.{hpp,cpp} (commit 2f90eed9). Differences from the source:
//  - boxes are binary64 to match the simulation contract;
//  - query() clears and sorts its result so candidate order never depends on
//    tree shape (the damage-resolution order has to be explicit);
//  - invalid boxes are rejected instead of stored.
//
// Bodies are stored once, in the deepest node whose bounds contain the body
// box. query() returns candidates only; callers still run the exact collision
// predicate, so this index cannot change gameplay results.
class QuadTree {
 public:
  explicit QuadTree(Aabb bounds, std::size_t capacity = 8, unsigned max_depth = 6);

  void clear();
  void insert(std::size_t id, const Aabb& box);
  void remove(std::size_t id);
  void update(std::size_t id, const Aabb& box);
  void compact();
  // Fills `out` with candidate ids intersecting `area`, sorted ascending.
  void query(const Aabb& area, std::vector<std::size_t>& out) const;
  // Filter before sorting when only a small subset of nearby slots can match.
  template <typename Predicate>
  void query_if(const Aabb& area, std::vector<std::size_t>& out, Predicate include) const {
    out.clear();
    (void)any(area, [&](std::size_t slot) {
      if (include(slot)) out.push_back(slot);
      return false;
    });
    std::sort(out.begin(), out.end());
  }
  // Stops at the first matching candidate. The visitation order is unspecified.
  template <typename Predicate>
  [[nodiscard]] bool any(const Aabb& area, Predicate&& matches) const {
    if (!area.valid()) {
      throw std::invalid_argument("Quadtree query box is invalid");
    }
    // Out-of-bounds items stay at the root, so queries outside bounds must
    // still visit it (projectiles can leave the playable map).
    return size_ != 0 && any_at(0, area, matches);
  }

  [[nodiscard]] std::size_t size() const { return size_; }
  [[nodiscard]] std::size_t node_count() const { return nodes_.size() - free_nodes_.size(); }
  [[nodiscard]] const Aabb& bounds() const { return bounds_; }

 private:
  struct Item {
    std::size_t id{};
    Aabb box;
  };
  struct Node {
    Aabb bounds;
    std::array<int, 4> children{{-1, -1, -1, -1}};
    std::vector<Item> items;
    unsigned depth{};

    [[nodiscard]] bool leaf() const { return children[0] < 0; }
  };

  struct Location {
    int node{-1};
    std::size_t offset{};
  };

  [[nodiscard]] int containing_child(std::size_t node_index, const Aabb& box) const;
  void insert_at(std::size_t node_index, std::size_t id, const Aabb& box);
  void split_at(std::size_t node_index);
  template <typename Predicate>
  [[nodiscard]] bool any_at(std::size_t node_index, const Aabb& area, Predicate& matches) const {
    const Node& node = nodes_[node_index];
    for (const Item& item : node.items) {
      if (item.box.intersects(area) && matches(item.id)) {
        return true;
      }
    }
    if (node.leaf()) {
      return false;
    }

    // The caller already tested this node. Within it, only the split lines
    // are needed to identify which child bounds intersect the query.
    const auto& split = nodes_[static_cast<std::size_t>(node.children[0])].bounds;
    const bool left = area.min_x <= split.max_x;
    const bool right = area.max_x >= split.max_x;
    if (area.min_y <= split.max_y) {
      if (left && any_at(static_cast<std::size_t>(node.children[0]), area, matches)) {
        return true;
      }
      if (right && any_at(static_cast<std::size_t>(node.children[1]), area, matches)) {
        return true;
      }
    }
    if (area.max_y >= split.max_y) {
      if (left && any_at(static_cast<std::size_t>(node.children[2]), area, matches)) {
        return true;
      }
      if (right && any_at(static_cast<std::size_t>(node.children[3]), area, matches)) {
        return true;
      }
    }
    return false;
  }
  void compact_at(std::size_t node_index);
  void append(std::size_t node_index, std::size_t id, const Aabb& box);

  std::vector<Node> nodes_;
  std::vector<int> free_nodes_;
  std::vector<Location> locations_;
  Aabb bounds_;
  std::size_t capacity_;
  unsigned max_depth_;
  std::size_t size_{};
};

}  // namespace florr::core
