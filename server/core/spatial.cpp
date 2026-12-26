#include "core/spatial.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace florr::core {
namespace {
constexpr int maximum_node_index = std::numeric_limits<int>::max();
}

SnapshotGrid::SnapshotGrid(Aabb bounds) : bounds_(bounds) {
  if (!bounds.valid()) throw std::invalid_argument("Invalid grid bounds");
  const double span = std::max(bounds.max_x - bounds.min_x, bounds.max_y - bounds.min_y);
  if (!std::isfinite(span)) throw std::invalid_argument("Invalid grid span");
  const double cell_size = std::max(384.0, span / max_width);
  inverse_size_ = 1.0 / cell_size;
  width_ = static_cast<unsigned>(std::clamp(std::ceil(span * inverse_size_), 1.0,
                                             static_cast<double>(max_width)));
}

void SnapshotGrid::clear() {
  for (unsigned i = 0; i < active_levels_; ++i) {
    std::fill(levels_[i].begin(), levels_[i].end(), 0);
  }
  active_levels_ = 0;
  items_.clear();
}

void SnapshotGrid::insert(std::uint32_t slot, const Aabb& box) {
  if (!box.valid()) throw std::invalid_argument("Invalid grid box");
  auto cells = range(box);
  unsigned level = 0;
  while (cells.right > cells.left + 1 || cells.bottom > cells.top + 1) {
    cells.coarsen();
    ++level;
  }
  auto& heads = levels_[level];
  if (heads.empty()) heads.resize(cells.width * cells.width);
  active_levels_ = std::max(active_levels_, level + 1);
  auto& head = heads[cells.top * cells.width + cells.left];
  items_.push_back({box, slot, head});
  head = static_cast<std::uint32_t>(items_.size());
}

void SnapshotGrid::query(const Aabb& area, std::vector<std::size_t>& out) const {
  out.clear();
  for_each(area, [&](std::uint32_t slot) { out.push_back(slot); });
  std::sort(out.begin(), out.end());
}

QuadTree::QuadTree(Aabb bounds, std::size_t capacity, unsigned max_depth)
    : bounds_(bounds), capacity_(capacity), max_depth_(max_depth) {
  if (!bounds.valid()) {
    throw std::invalid_argument("Quadtree bounds must be finite and ordered");
  }
  if (capacity == 0) {
    throw std::invalid_argument("Quadtree capacity must be positive");
  }
  if (max_depth > 24) {
    throw std::invalid_argument("Quadtree depth is bounded to 24");
  }
  nodes_.push_back(Node{bounds_, {{-1, -1, -1, -1}}, {}, 0});
}

void QuadTree::clear() {
  // Retain each node's item storage across rebuilds.
  for (auto& node : nodes_) {
    node.items.clear();
    node.children = {{-1, -1, -1, -1}};
  }
  free_nodes_.clear();
  for (auto index = nodes_.size(); index > 1; --index) {
    free_nodes_.push_back(static_cast<int>(index - 1));
  }
  locations_.clear();
  size_ = 0;
}

void QuadTree::append(std::size_t node_index, std::size_t id, const Aabb& box) {
  if (locations_.size() <= id) {
    locations_.resize(id + 1);
  }
  auto& items = nodes_[node_index].items;
  items.push_back(Item{id, box});
  locations_[id] = {static_cast<int>(node_index), items.size() - 1};
}

void QuadTree::insert(std::size_t id, const Aabb& box) {
  if (!box.valid()) {
    throw std::invalid_argument("Quadtree body box is invalid");
  }
  if (id < locations_.size() && locations_[id].node >= 0) {
    remove(id);
  }
  insert_at(0, id, box);
  ++size_;
}

int QuadTree::containing_child(std::size_t node_index, const Aabb& box) const {
  const Node& node = nodes_[node_index];
  if (!node.bounds.contains(box)) {
    return -1;
  }
  const auto& split = nodes_[static_cast<std::size_t>(node.children[0])].bounds;
  const bool left = box.max_x <= split.max_x;
  const bool right = box.min_x >= split.max_x;
  const bool top = box.max_y <= split.max_y;
  const bool bottom = box.min_y >= split.max_y;
  // A box that crosses a split or lies on it belongs to the parent.
  if (left == right || top == bottom) {
    return -1;
  }
  return node.children[static_cast<std::size_t>(right) + 2 * static_cast<std::size_t>(bottom)];
}

void QuadTree::insert_at(std::size_t node_index, std::size_t id, const Aabb& box) {
  if (nodes_[node_index].leaf() &&
      (nodes_[node_index].items.size() < capacity_ ||
       nodes_[node_index].depth >= max_depth_)) {
    append(node_index, id, box);
    return;
  }
  if (nodes_[node_index].leaf()) {
    split_at(node_index);
  }
  const int intersecting = containing_child(node_index, box);
  if (intersecting >= 0) {
    insert_at(static_cast<std::size_t>(intersecting), id, box);
    return;
  }
  // A box that straddles a child boundary stays at this node; it is still
  // returned by every query that intersects it.
  append(node_index, id, box);
}

void QuadTree::split_at(std::size_t node_index) {
  if (node_count() + 4 > static_cast<std::size_t>(maximum_node_index)) {
    throw std::length_error("Quadtree node limit reached");
  }
  const Aabb bounds = nodes_[node_index].bounds;
  const unsigned depth = nodes_[node_index].depth;
  const double mid_x = (bounds.min_x + bounds.max_x) * 0.5;
  const double mid_y = (bounds.min_y + bounds.max_y) * 0.5;
  const std::array<Aabb, 4> child_bounds{{
      {bounds.min_x, bounds.min_y, mid_x, mid_y},
      {mid_x, bounds.min_y, bounds.max_x, mid_y},
      {bounds.min_x, mid_y, mid_x, bounds.max_y},
      {mid_x, mid_y, bounds.max_x, bounds.max_y},
  }};
  std::array<int, 4> children{};
  for (int index = 0; index < 4; ++index) {
    if (free_nodes_.empty()) {
      children[static_cast<std::size_t>(index)] = static_cast<int>(nodes_.size());
      nodes_.push_back(
          Node{child_bounds[static_cast<std::size_t>(index)], {{-1, -1, -1, -1}}, {}, depth + 1});
    } else {
      const int child = free_nodes_.back();
      free_nodes_.pop_back();
      children[static_cast<std::size_t>(index)] = child;
      auto& node = nodes_[static_cast<std::size_t>(child)];
      node.bounds = child_bounds[static_cast<std::size_t>(index)];
      node.depth = depth + 1;
    }
  }
  auto& parent = nodes_[node_index];
  parent.children = children;
  // A full leaf has at most capacity_ items, so redistributing them cannot
  // split a new child. Move contained items and compact the parent in place.
  std::size_t kept = 0;
  for (const auto& item : parent.items) {
    const int child = containing_child(node_index, item.box);
    if (child < 0) {
      parent.items[kept] = item;
      locations_[item.id].offset = kept++;
    } else {
      append(static_cast<std::size_t>(child), item.id, item.box);
    }
  }
  parent.items.resize(kept);
}

void QuadTree::remove(std::size_t id) {
  if (id >= locations_.size() || locations_[id].node < 0) {
    return;
  }
  const auto [node, offset] = locations_[id];
  auto& items = nodes_[static_cast<std::size_t>(node)].items;
  items[offset] = items.back();
  locations_[items[offset].id].offset = offset;
  items.pop_back();
  locations_[id] = {};
  --size_;
}

void QuadTree::update(std::size_t id, const Aabb& box) {
  if (!box.valid()) {
    throw std::invalid_argument("Quadtree body box is invalid");
  }
  if (id < locations_.size() && locations_[id].node >= 0) {
    const auto [node_index, offset] = locations_[id];
    const auto index = static_cast<std::size_t>(node_index);
    Node& node = nodes_[index];
    if ((index == 0 || node.bounds.contains(box)) &&
        (node.leaf() || containing_child(index, box) < 0)) {
      node.items[offset].box = box;
      return;
    }
  }
  insert(id, box);
}

void QuadTree::compact() { compact_at(0); }

void QuadTree::compact_at(std::size_t node_index) {
  const auto children = nodes_[node_index].children;
  if (children[0] < 0) {
    return;
  }
  for (const int child : children) {
    compact_at(static_cast<std::size_t>(child));
  }
  std::size_t count = nodes_[node_index].items.size();
  for (const int child : children) {
    const Node& node = nodes_[static_cast<std::size_t>(child)];
    if (!node.leaf()) {
      return;
    }
    count += node.items.size();
  }
  if (count > capacity_) {
    return;
  }
  for (const int child : children) {
    Node& node = nodes_[static_cast<std::size_t>(child)];
    for (const Item& item : node.items) {
      append(node_index, item.id, item.box);
    }
    node.items.clear();
    free_nodes_.push_back(child);
  }
  nodes_[node_index].children = {{-1, -1, -1, -1}};
}

void QuadTree::query(const Aabb& area, std::vector<std::size_t>& out) const {
  query_if(area, out, [](std::size_t) { return true; });
}

}  // namespace florr::core
