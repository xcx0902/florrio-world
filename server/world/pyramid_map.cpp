#include "world/garden_map.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <queue>
#include <utility>
#include <vector>

namespace florr::world {
namespace {

constexpr int maze_size = 15;
constexpr int tile_count = 63;
constexpr double pyramid_tile_size = 512;
constexpr std::uint32_t flip_h = 0x80000000u;
constexpr std::uint32_t flip_v = 0x40000000u;
constexpr std::uint32_t flip_d = 0x20000000u;
constexpr std::array<int, 4> step_x{-1, 1, 0, 0};
constexpr std::array<int, 4> step_y{0, 0, -1, 1};
constexpr std::array<std::uint8_t, 4> edge_bit{1, 2, 4, 8};
constexpr std::array<std::uint8_t, 4> reverse_bit{2, 1, 8, 4};

struct Cell {
  int x;
  int y;
  bool operator==(const Cell&) const = default;
};

constexpr std::size_t node_index(Cell cell) {
  return static_cast<std::size_t>(cell.x * maze_size + cell.y);
}

// These draws and their order are shared with client.wasm f464. Floor textures
// consume randomness before Wilson's walks.
class PyramidRandom {
 public:
  explicit PyramidRandom(std::uint32_t seed) : state_(seed) {}
  std::uint32_t next() {
    state_ = state_ * 6967375561658067861ULL + 3285789864881318194ULL;
    return static_cast<std::uint32_t>(state_ >> 32);
  }

 private:
  std::uint64_t state_;
};

std::pair<Cell, unsigned> neighbor(Cell from, PyramidRandom& random) {
  for (;;) {
    const unsigned direction = random.next() & 3u;
    const Cell result{from.x + step_x[direction], from.y + step_y[direction]};
    if (result.x >= 0 && result.x < maze_size && result.y >= 0 && result.y < maze_size) {
      return {result, direction};
    }
  }
}

using Edges = std::array<std::uint8_t, maze_size * maze_size>;

void connect(Edges& edges, Cell from, Cell to) {
  for (std::size_t direction = 0; direction < step_x.size(); ++direction) {
    if (from.x + step_x[direction] == to.x && from.y + step_y[direction] == to.y) {
      edges[node_index(from)] |= edge_bit[direction];
      edges[node_index(to)] |= reverse_bit[direction];
      return;
    }
  }
}

Edges generate_edges(PyramidRandom& random) {
  std::array<Cell, maze_size * maze_size> cells{};
  for (int index = 0; index < maze_size * maze_size; ++index) {
    cells[static_cast<std::size_t>(index)] = {index % maze_size, index / maze_size};
  }
  for (std::size_t count = cells.size(); count > 0; --count) {
    std::swap(cells[count - 1], cells[random.next() % count]);
  }

  Edges edges{};
  std::array<bool, maze_size * maze_size> visited{};
  visited[node_index({7, 14})] = true;
  std::vector<Cell> walk;
  walk.reserve(cells.size());
  for (auto current = cells.rbegin(); current != cells.rend(); ++current) {
    if (visited[node_index(*current)]) {
      continue;
    }
    walk.assign(1, *current);
    for (;;) {
      const Cell next = neighbor(walk.back(), random).first;
      if (const auto loop = std::find(walk.begin(), walk.end(), next); loop != walk.end()) {
        walk.erase(loop + 1, walk.end());
      } else {
        walk.push_back(next);
      }
      if (visited[node_index(next)]) {
        break;
      }
    }
    for (std::size_t index = 0; index < walk.size(); ++index) {
      visited[node_index(walk[index])] = true;
      if (index + 1 < walk.size()) {
        connect(edges, walk[index], walk[index + 1]);
      }
    }
  }

  for (int count = 0; count < 2; ++count) {
    for (;;) {
      const Cell from{static_cast<int>(random.next() % maze_size),
                      static_cast<int>(random.next() % maze_size)};
      const auto [to, direction] = neighbor(from, random);
      if (!(edges[node_index(from)] & edge_bit[direction])) {
        connect(edges, from, to);
        break;
      }
    }
  }
  return edges;
}

using TileGrid = std::array<std::uint32_t, tile_count * tile_count>;

TileGrid wall_tiles(const Edges& edges) {
  std::array<bool, tile_count * tile_count> occupied{};
  const auto solid = [&](int x, int y) {
    return x < 0 || y < 0 || x >= tile_count || y >= tile_count ||
           occupied[static_cast<std::size_t>(x * tile_count + y)];
  };
  for (int x = 0; x < tile_count; ++x) {
    for (int y = 0; y < tile_count; ++y) {
      bool wall = true;
      if (x >= 3 && y >= 3 && x <= 59 && y <= 59) {
        const Cell node{(x - 3) / 4, (y - 3) / 4};
        const int local_x = (x - 3) & 3, local_y = (y - 3) & 3;
        if (local_x == 0 && local_y == 0) {
          wall = false;
        } else if (local_x == 0) {
          wall = !(edges[node_index(node)] & 8);
        } else if (local_y == 0) {
          wall = !(edges[node_index(node)] & 2);
        }
      }
      occupied[static_cast<std::size_t>(x * tile_count + y)] = wall;
    }
  }

  TileGrid result{};
  for (int y = 0; y < tile_count; ++y) {
    for (int x = 0; x < tile_count; ++x) {
      if (!solid(x, y)) {
        continue;
      }
      const bool west = solid(x - 1, y), east = solid(x + 1, y);
      const bool north = solid(x, y - 1), south = solid(x, y + 1);
      const bool nw = solid(x - 1, y - 1), ne = solid(x + 1, y - 1);
      const bool sw = solid(x - 1, y + 1), se = solid(x + 1, y + 1);
      std::uint32_t tile = 0;
      const int neighbors = static_cast<int>(west) + static_cast<int>(east) +
                            static_cast<int>(north) + static_cast<int>(south);
      if (neighbors == 4) {
        tile = ne ? (flip_h | flip_v | 121u) : (flip_v | 121u);
        if (ne && nw) {
          tile = se ? (sw ? 122u : (flip_h | 121u)) : 121u;
        }
      } else if (neighbors == 3) {
        tile = !west ? (flip_h | 123u)
               : !north ? (flip_d | flip_v | 123u)
                        : (east ? (flip_d | 123u) : 123u);
      } else if (neighbors == 2) {
        if (west && south) {
          tile = flip_v | 124u;
        } else if (west && north) {
          tile = 124u;
        } else if (east && south) {
          tile = flip_h | flip_v | 124u;
        } else if (east && north) {
          tile = flip_h | 124u;
        }
      }
      result[static_cast<std::size_t>(y * tile_count + x)] = tile;
    }
  }
  result[60 * tile_count + 31] = solid(31, 59) ? 123u : (flip_v | 124u);
  result[60 * tile_count + 32] =
      solid(32, 59) ? (flip_h | 123u) : (flip_h | flip_v | 124u);
  for (int y = 61; y < tile_count; ++y) {
    result[static_cast<std::size_t>(y * tile_count + 31)] = 123u;
    result[static_cast<std::size_t>(y * tile_count + 32)] = flip_h | 123u;
  }
  return result;
}

CollisionShape tile_collision(std::uint32_t tile, int x, int y) {
  CollisionShape result;
  switch (tile & 0x1fffffffu) {
    case 121:
      result.points = {{0, 0}, {256, 0}, {256, 130}, {180, 130}, {174, 154},
                       {158, 174}, {130, 180}, {130, 256}, {0, 256}};
      break;
    case 122:
      result.points = {{0, 0}, {256, 0}, {256, 256}, {0, 256}};
      result.rectangle = true;
      break;
    case 123:
      result.points = {{0, 0}, {130, 0}, {130, 256}, {0, 256}};
      result.rectangle = true;
      break;
    case 124:
      result.points = {{0, 0}, {130, 0}, {130, 64}, {140, 86}, {137, 113},
                       {113, 137}, {86, 140}, {64, 130}, {0, 130}};
      break;
    default:
      return result;
  }
  result.bounds = {std::numeric_limits<double>::max(), std::numeric_limits<double>::max(),
                   std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest()};
  for (auto& point : result.points) {
    if (tile & flip_d) {
      std::swap(point.x, point.y);
    }
    if (tile & flip_h) {
      point.x = 256 - point.x;
    }
    if (tile & flip_v) {
      point.y = 256 - point.y;
    }
    point = {x * pyramid_tile_size + point.x * 2, y * pyramid_tile_size + point.y * 2};
    result.bounds.min_x = std::min(result.bounds.min_x, point.x);
    result.bounds.min_y = std::min(result.bounds.min_y, point.y);
    result.bounds.max_x = std::max(result.bounds.max_x, point.x);
    result.bounds.max_y = std::max(result.bounds.max_y, point.y);
  }
  return result;
}

std::array<unsigned, maze_size * maze_size> node_distances(const Edges& edges) {
  std::array<unsigned, maze_size * maze_size> result{};
  std::queue<Cell> pending;
  result[node_index({7, 14})] = 1;
  pending.push({7, 14});
  while (!pending.empty()) {
    const Cell current = pending.front();
    pending.pop();
    for (std::size_t direction = 0; direction < step_x.size(); ++direction) {
      if (!(edges[node_index(current)] & edge_bit[direction])) {
        continue;
      }
      const Cell next{current.x + step_x[direction], current.y + step_y[direction]};
      if (!result[node_index(next)]) {
        result[node_index(next)] = result[node_index(current)] + 1;
        pending.push(next);
      }
    }
  }
  return result;
}

MapShape::Rectangle rectangle_shape(core::Aabb bounds) {
  return {{core::Vec2{bounds.min_x, bounds.min_y}, {bounds.max_x, bounds.min_y},
           {bounds.max_x, bounds.max_y}, {bounds.min_x, bounds.max_y}}};
}

}  // namespace

GardenMap GardenMap::generate_pyramid(std::uint32_t seed, bool rift) {
  GardenMap result;
  result.map_id_ = rift ? "br/pyramid" : "pyramid";
  result.source_sha256_ = "049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42";
  result.pyramid_seed_ = seed;
  result.width_ = result.height_ = tile_count;
  result.tile_size_ = pyramid_tile_size;
  result.bounds_ = result.playable_region_ =
      {0, 0, tile_count * pyramid_tile_size, tile_count * pyramid_tile_size};
  result.spawn_ = {16384, 32128};

  PyramidRandom random(seed);
  auto& floor = result.pyramid_layers_.emplace_back(tile_count * tile_count);
  for (auto& tile : floor) tile = 117u + random.next() % 4;
  const auto edges = generate_edges(random);
  const auto tiles = wall_tiles(edges);
  result.pyramid_layers_.emplace_back(tiles.begin(), tiles.end());
  result.collision_.reserve(tiles.size());
  for (int y = 0; y < tile_count; ++y) {
    for (int x = 0; x < tile_count; ++x) {
      const auto tile = tiles[static_cast<std::size_t>(y * tile_count + x)];
      if (tile) {
        result.collision_.push_back(tile_collision(tile, x, y));
      }
    }
  }

  const auto distances = node_distances(edges);
  std::map<double, std::vector<core::Aabb>> bands;
  for (int y = 0; y < maze_size; ++y) {
    for (int x = 0; x < maze_size; ++x) {
      const auto difficulty = std::floor(distances[node_index({x, y})] * 1.3 / 5) * 5;
      const double min_x = (x * 4 + 2) * pyramid_tile_size;
      const double min_y = (y * 4 + 2) * pyramid_tile_size;
      bands[difficulty].push_back({min_x, min_y, min_x + 1536, min_y + 1536});
    }
  }
  for (auto& [difficulty, rectangles] : bands) {
    MapSpawnArea area;
    area.bounds = rectangles.front();
    for (const auto& rectangle : rectangles) {
      area.bounds.min_x = std::min(area.bounds.min_x, rectangle.min_x);
      area.bounds.min_y = std::min(area.bounds.min_y, rectangle.min_y);
      area.bounds.max_x = std::max(area.bounds.max_x, rectangle.max_x);
      area.bounds.max_y = std::max(area.bounds.max_y, rectangle.max_y);
    }
    const auto rectangle = rectangle_shape(area.bounds);
    area.shape = {rectangle};
    area.points.assign(rectangle.points.begin(), rectangle.points.end());
    area.area = static_cast<double>(rectangles.size()) * 1536 * 1536;
    area.spawn_rectangles = std::move(rectangles);
    area.density = 1.3 * std::clamp(1 + (difficulty - 40) / 10, 1.0, 10.0);
    area.difficulty = difficulty;
    area.id = "pyramid/mobs/" + std::to_string(static_cast<unsigned>(difficulty));
    area.mobs = {{Mob::beetle_mummy, 10, "beetle_mummy"},
                 {Mob::tomb, 1, "tomb"},
                 {Mob::beetle_nazar, 1, "beetle_nazar"}};
    result.spawn_areas_.push_back(std::move(area));
  }
  const auto& deepest = result.spawn_areas_.back();
  MapSpawnArea pharaoh;
  pharaoh.bounds = deepest.bounds;
  pharaoh.points = deepest.points;
  pharaoh.shape = deepest.shape;
  for (const auto& room : deepest.spawn_rectangles) {
    pharaoh.spawn_rectangles.push_back(
        {room.min_x + 512, room.min_y + 512, room.min_x + 1024, room.min_y + 1024});
  }
  pharaoh.area = static_cast<double>(pharaoh.spawn_rectangles.size()) * 512 * 512;
  pharaoh.capacity_override = 1;
  pharaoh.difficulty = deepest.difficulty;
  pharaoh.force_rarity = Rarity::super;
  pharaoh.id = "pyramid/pharaoh";
  pharaoh.mobs = {{Mob::beetle_pharaoh, 1, "beetle_pharaoh"}};
  result.spawn_areas_.push_back(std::move(pharaoh));

  MapWarp portal{rift ? "to_br_main" : "to_desert", MapWarp::Kind::portal, result.spawn_,
                 rift ? "br/main" : "desert", rift ? "to_br_pyramid" : "to_pyramid",
                 rift ? "br/pyramid/to_br_main" : "pyramid/to_desert",
                 {MapShape::Point{result.spawn_}}};
  result.warps_.push_back(std::move(portal));
  const core::Aabb respawn{15872, 31616, 16896, 32640};
  result.respawns_.push_back({respawn, result.spawn_, {rectangle_shape(respawn)}});
  result.build_index();
  return result;
}

}  // namespace florr::world
