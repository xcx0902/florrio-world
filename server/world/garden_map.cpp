#include "world/garden_map.hpp"

#include "core/hash.hpp"
#include "core/id.hpp"
#include "core/json.hpp"
#include "core/overload.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <string>

namespace florr::world {
namespace {
constexpr std::size_t maximum_compiled_bytes = 64 * 1024 * 1024;
constexpr std::size_t maximum_polygons = 200'000;
constexpr std::size_t maximum_points = 4'000'000;

const core::JsonValue& require(const core::JsonValue& object, std::string_view key,
                               std::string_view context) {
  const auto* value = object.find(key);
  if (value == nullptr) {
    throw core::JsonError("Missing compiled map field " + std::string(context) + "." +
                          std::string(key));
  }
  return *value;
}
double number(const core::JsonValue& value, std::string_view context) {
  if (!value.is_number() || !std::isfinite(value.as_number())) {
    throw core::JsonError("Compiled map field must be a finite number: " + std::string(context));
  }
  return value.as_number();
}
std::string text(const core::JsonValue& value, std::string_view context, std::size_t limit = 512) {
  if (!value.is_string() || value.as_string().size() > limit) {
    throw core::JsonError("Compiled map field must be a bounded string: " + std::string(context));
  }
  return value.as_string();
}
core::Vec2 point(const core::JsonValue& value, std::string_view context) {
  if (!value.is_array() || value.size() != 2) {
    throw core::JsonError("Compiled map point must have two coordinates: " + std::string(context));
  }
  const core::Vec2 result{number(value.at(0), context), number(value.at(1), context)};
  if (!result.finite()) {
    throw core::JsonError("Compiled map point is not finite: " + std::string(context));
  }
  return result;
}
core::Aabb box(const core::JsonValue& value, std::string_view context) {
  core::Aabb result{number(require(value, "minX", context), context),
                    number(require(value, "minY", context), context),
                    number(require(value, "maxX", context), context),
                    number(require(value, "maxY", context), context)};
  if (!result.valid()) {
    throw core::JsonError("Compiled map box is invalid: " + std::string(context));
  }
  return result;
}
MapShape parse_shape(const core::JsonValue& entry) {
  const auto& raw = require(entry, "shape", "object");
  const auto kind = text(require(raw, "kind", "shape"), "shape.kind", 32);
  if (kind == "ellipse") {
    const MapShape::Ellipse ellipse{point(require(raw, "center", "shape"), "shape.center"),
                                    point(require(raw, "u", "shape"), "shape.u"),
                                    point(require(raw, "v", "shape"), "shape.v")};
    if (std::abs(ellipse.u.x * ellipse.v.y - ellipse.u.y * ellipse.v.x) < 1e-12) {
      throw core::JsonError("Degenerate trigger ellipse");
    }
    return {ellipse};
  }
  const auto& vertices = require(raw, "points", "shape").items();
  const auto vertex = [](const core::JsonValue& value) { return point(value, "shape.points"); };
  if (kind == "point" && vertices.size() == 1) {
    return {MapShape::Point{vertex(vertices.front())}};
  }
  if (kind == "rectangle" && vertices.size() == 4) {
    MapShape::Rectangle rectangle;
    std::ranges::transform(vertices, rectangle.points.begin(), vertex);
    return {rectangle};
  }
  const bool polygon = kind == "polygon" && vertices.size() >= 3;
  if (polygon || (kind == "polyline" && vertices.size() >= 2)) {
    std::vector<core::Vec2> points;
    points.reserve(vertices.size());
    for (const auto& value : vertices) points.push_back(vertex(value));
    if (polygon) return {MapShape::Polygon{std::move(points)}};
    return {MapShape::Polyline{std::move(points)}};
  }
  throw core::JsonError("Invalid trigger shape: " + kind);
}
std::string stable_id(const core::JsonValue& entry) {
  auto id = text(require(entry, "id", "object"), "object.id", 256);
  if (id.empty()) throw core::JsonError("Compiled map object id is empty");
  return id;
}
std::optional<Rarity> optional_rarity(const core::JsonValue& entry, std::string_view key) {
  const auto* value = entry.find(key);
  if (!value || value->is_null()) {
    return {};
  }
  const auto numeric = number(*value, key);
  if (std::trunc(numeric) != numeric) {
    throw core::JsonError("Noninteger spawn rarity");
  }
  const auto rarity = rarity_from_client(static_cast<std::int64_t>(numeric));
  if (!rarity) {
    throw core::JsonError("Spawn rarity outside catalog");
  }
  return rarity;
}
std::string_view trim(std::string_view value) {
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string_view::npos) {
    return {};
  }
  return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

std::vector<MapMobWeight> parse_mob_weights(std::string_view value) {
  struct PoolMember {
    std::string_view sid;
    double weight;
  };
  // Local encounter-weight fits, counting each segmented mob by its head.
  // See docs/protocol/ecology-calibration.md and ecology-recording-audit.json.
  // A pool still contributes exactly its TMJ weight; explicit sid:weight
  // additions retain their original weights and regional concentrations.
  static const std::map<std::string_view, std::vector<PoolMember>> pools{
      {"garden",
       {{"rock", 23}, {"ladybug", 54}, {"bee", 59}, {"ant_baby", 30},
        {"ant_worker", 25}, {"ant_soldier", 39}, {"ant_hole", 2}, {"centipede", 8},
        {"hornet", 43}, {"spider", 30}, {"bumble_bee", 8}, {"dandelion", 7}}},
      // Desert recording fit: docs/protocol/desert-factory-spawn-calibration.md.
      // Owned burrow soldiers and body segments do not contribute weights.
      {"desert",
       {{"scorpion", 483}, {"beetle", 457}, {"sandstorm", 153}, {"cactus", 61},
        {"centipede_desert", 42}, {"fire_ant_burrow", 40}, {"fire_ant_soldier", 31},
        {"ladybug_shiny", 2}, {"beetle_nazar", 1}}},
      // Factory recording fit: all eight regular rooms reference this pool.
      {"factory",
       {{"wasp_mecha", 613}, {"spider_mecha", 516}, {"crab_mecha", 298},
        {"mecha_flower", 108}, {"barrel", 35}}},
      {"ocean", {{"bubble", 1}, {"jellyfish", 1}, {"sponge", 1}, {"shell", 1},
                 {"starfish", 1}, {"crab", 1}, {"leech", 1}}},
      {"jungle",
       {{"bush", 125}, {"leafbug", 165}, {"mantis", 226}, {"firefly", 91},
        {"wasp", 220}, {"centipede_evil", 23}, {"ladybug_dark", 127},
        {"termite_mound", 9.1}, {"leafbug_shiny", 3}}},
      {"sewers", {{"roach", 1}, {"silverfish", 1}, {"garbage", 1}, {"spider", 1},
                  {"moth", 1}}}};
  std::vector<MapMobWeight> choices;
  while (!value.empty()) {
    const auto end = value.find(';');
    const auto entry = trim(value.substr(0, end));
    value = end == std::string_view::npos ? std::string_view{} : value.substr(end + 1);
    if (entry.empty()) {
      continue;
    }
    const auto colon = entry.find(':');
    const auto sid = trim(entry.substr(0, colon));
    double weight = 1;
    if (colon != std::string_view::npos) {
      const auto field = trim(entry.substr(colon + 1));
      if (field.empty()) {
        throw core::JsonError("Missing spawn mob weight");
      }
      const auto [last, error] = std::from_chars(field.data(), field.data() + field.size(), weight);
      if (error != std::errc{} || last != field.data() + field.size() || !std::isfinite(weight) ||
          weight < 0) {
        throw core::JsonError("Invalid spawn mob weight: " + std::string(entry));
      }
    }
    if (const auto pool = pools.find(sid); pool != pools.end()) {
      double pool_weight = 0;
      for (const auto& member : pool->second) pool_weight += member.weight;
      for (const auto& member : pool->second) {
        const auto kind = mob_from_sid(member.sid);
        if (!kind) {
          throw core::JsonError("Invalid configured biome pool member: " + std::string(member.sid));
        }
        choices.push_back(
            {*kind, weight * member.weight / pool_weight, std::string(member.sid)});
      }
    } else if (const auto object = map_object_from_sid(sid)) {
      choices.push_back({Mob::none, weight, std::string(sid), *object});
    } else if (const auto kind = mob_from_sid(sid)) {
      choices.push_back({*kind, weight, std::string(sid)});
    } else {
      throw core::JsonError("Unknown spawn mob or pool: " + std::string(sid));
    }
  }
  return choices;
}

double edge_distance_squared(core::Vec2 value, core::Vec2 first, core::Vec2 second) {
  const auto edge = second - first;
  const auto relative = value - first;
  const double length_squared = edge.squared_length();
  if (!(length_squared > 0)) {
    return relative.squared_length();
  }
  const double t = std::clamp(relative.dot(edge) / length_squared, 0.0, 1.0);
  const auto closest = first + edge * t;
  return (value - closest).squared_length();
}
bool inside_polygon(core::Vec2 value, std::span<const core::Vec2> points) {
  bool inside = false;
  for (std::size_t i = 0, j = points.size() - 1; i < points.size(); j = i++) {
    const auto& left = points[i];
    const auto& right = points[j];
    const bool crosses =
        ((left.y > value.y) != (right.y > value.y)) &&
        (value.x < (right.x - left.x) * (value.y - left.y) / (right.y - left.y) + left.x);
    if (crosses) {
      inside = !inside;
    }
  }
  return inside;
}
bool shape_hits(const CollisionShape& shape, core::Vec2 center, double radius) {
  if (!shape.bounds.intersects(core::aabb_around(center, radius))) {
    return false;
  }
  if (shape.rectangle) {
    const auto closest = core::Vec2{std::clamp(center.x, shape.bounds.min_x, shape.bounds.max_x),
                                    std::clamp(center.y, shape.bounds.min_y, shape.bounds.max_y)};
    if ((center - closest).squared_length() < radius * radius) {
      return true;
    }
    return center.x > shape.bounds.min_x && center.x < shape.bounds.max_x &&
           center.y > shape.bounds.min_y && center.y < shape.bounds.max_y;
  }
  if (inside_polygon(center, shape.points)) {
    return true;
  }
  for (std::size_t i = 0, j = shape.points.size() - 1; i < shape.points.size(); j = i++) {
    if (edge_distance_squared(center, shape.points[j], shape.points[i]) < radius * radius) {
      return true;
    }
  }
  return false;
}

bool swept_circle_hits_edge(core::Vec2 from, core::Vec2 to, double radius, core::Vec2 first,
                            core::Vec2 second) {
  const auto cross = [](core::Vec2 a, core::Vec2 b) { return a.x * b.y - a.y * b.x; };
  const auto path = to - from;
  const auto edge = second - first;
  const double divisor = cross(path, edge);
  if (divisor != 0) {
    const auto relative = first - from;
    const double along_path = cross(relative, edge) / divisor;
    const double along_edge = cross(relative, path) / divisor;
    if (along_path > 0 && along_path < 1 && along_edge >= 0 && along_edge <= 1) {
      return true;
    }
  }
  if (radius == 0) {
    return false;
  }
  const double radius_squared = radius * radius;
  // For disjoint planar segments, the closest pair includes at least one endpoint.
  return edge_distance_squared(first, from, to) < radius_squared ||
         edge_distance_squared(second, from, to) < radius_squared ||
         edge_distance_squared(from, first, second) < radius_squared ||
         edge_distance_squared(to, first, second) < radius_squared;
}

core::Aabb swept_bounds(core::Vec2 from, core::Vec2 to, double radius) {
  return {std::min(from.x, to.x) - radius, std::min(from.y, to.y) - radius,
          std::max(from.x, to.x) + radius, std::max(from.y, to.y) + radius};
}

bool swept_circle_hits(const CollisionShape& shape, core::Vec2 from, core::Vec2 to, double radius) {
  if (shape_hits(shape, to, radius)) {
    return true;
  }
  for (std::size_t i = 0, j = shape.points.size() - 1; i < shape.points.size(); j = i++) {
    if (swept_circle_hits_edge(from, to, radius, shape.points[j], shape.points[i])) {
      return true;
    }
  }
  return false;
}

// A flat wall spanning the whole sweep has no reachable corner. Since the
// disc starts clear and cannot cross the wall on a short step, only the new
// endpoint can reduce its clearance. Keep the same strict tangency test.
struct SweepEdge {
  core::Vec2 first, second;
  bool horizontal_span, vertical_span;

  bool hits(core::Vec2 from, core::Vec2 to, double radius) const {
    if (vertical_span) {
      const auto dx = to.x - first.x;
      return dx * dx < radius * radius;
    }
    if (horizontal_span) {
      const auto dy = to.y - first.y;
      return dy * dy < radius * radius;
    }
    return swept_circle_hits_edge(from, to, radius, first, second);
  }
};

constexpr double flower_radius = 25;
enum NavigationCell : std::uint8_t {
  unknown,
  blocked_cell,
  linked_cell,
  clear_cell
};

core::Aabb navigation_clearance(core::Vec2 center, double step) {
  return core::aabb_around(center, step * 0.5 + flower_radius + 1e-6);
}
}  // namespace

bool MapShape::contains(core::Vec2 position, double point_radius) const {
  if (!position.finite() || !(point_radius >= 0)) {
    return false;
  }
  return std::visit(core::Overload{
    [](std::monostate) { return false; },
    [&](const Ellipse& ellipse) {
      const auto& [center, u, v] = ellipse;
      const auto offset = position - center;
      const double determinant = u.x * v.y - u.y * v.x;
      if (std::abs(determinant) < 1e-12) return false;
      const double a = (offset.x * v.y - offset.y * v.x) / determinant;
      const double b = (u.x * offset.y - u.y * offset.x) / determinant;
      return a * a + b * b <= 1;
    },
    [&](const Point& point) { return (position - point.location).length() <= point_radius; },
    [&](const Polyline& line) {
      for (std::size_t i = 1; i < line.points.size(); ++i) {
        if (edge_distance_squared(position, line.points[i - 1], line.points[i]) <=
            point_radius * point_radius) {
          return true;
        }
      }
      return false;
    },
    [&](const auto& polygon) {
      return polygon.points.size() >= 3 && inside_polygon(position, polygon.points);
    },
  }, geometry);
}
bool MapSpawnArea::contains(core::Vec2 position) const {
  if (!spawn_rectangles.empty()) {
    const auto point = core::aabb_around(position, 0);
    return std::ranges::any_of(spawn_rectangles,
                               [&](const auto& rectangle) { return rectangle.contains(point); });
  }
  return shape.contains(position, 1e-6);
}

core::Vec2 MapSpawnArea::sample_position(double horizontal, double vertical) const {
  if (point_spawn) {
    return points.front();
  }
  auto rectangle = bounds;
  if (!spawn_rectangles.empty()) {
    const double coordinate = horizontal * static_cast<double>(spawn_rectangles.size());
    const auto index = std::min(static_cast<std::size_t>(coordinate), spawn_rectangles.size() - 1);
    rectangle = spawn_rectangles[index];
    horizontal = coordinate - static_cast<double>(index);
  }
  return {std::lerp(rectangle.min_x, rectangle.max_x, horizontal),
          std::lerp(rectangle.min_y, rectangle.max_y, vertical)};
}

GardenMap GardenMap::load(const std::filesystem::path& path, std::string_view expected_sha256) {
  const auto text_bytes = core::read_text_file(path, maximum_compiled_bytes);
  return load_from_text(text_bytes, expected_sha256);
}

GardenMap GardenMap::load_from_text(std::string_view text_value, std::string_view expected_sha256) {
  if (!expected_sha256.empty() && core::sha256_hex(text_value) != expected_sha256) {
    throw core::JsonError("Compiled map digest does not match the world index");
  }
  const auto root = core::parse_json(text_value);
  if (!root.is_object()) {
    throw core::JsonError("Compiled map root must be an object");
  }
  if (text(require(root, "schema", "root"), "schema", 64) != "world.compiled-map/1") {
    throw core::JsonError("Unsupported compiled map schema");
  }
  GardenMap map;
  map.map_id_ = text(require(root, "mapId", "root"), "mapId", core::map_id_bytes);
  const auto& source = require(root, "source", "root");
  map.source_sha256_ = text(require(source, "sha256", "source"), "source.sha256", 64);
  const auto& grid = require(root, "grid", "root");
  map.width_ = static_cast<int>(number(require(grid, "width", "grid"), "grid.width"));
  map.height_ = static_cast<int>(number(require(grid, "height", "grid"), "grid.height"));
  map.tile_size_ = number(require(grid, "tileWidth", "grid"), "grid.tileWidth");
  if (map.width_ <= 0 || map.height_ <= 0 || map.width_ > 1024 || map.height_ > 1024 ||
      !(map.tile_size_ > 0) || std::trunc(map.tile_size_) != map.tile_size_) {
    throw core::JsonError("Compiled map grid is invalid");
  }
  map.bounds_ = box(require(root, "bounds", "root"), "bounds");
  map.playable_region_ = box(require(root, "playableRegion", "root"), "playableRegion");
  map.spawn_ = point(require(root, "spawn", "root"), "spawn");
  if (!map.bounds_.contains(core::Aabb{map.spawn_.x, map.spawn_.y, map.spawn_.x, map.spawn_.y})) {
    throw core::JsonError("Compiled map spawn is outside the map bounds");
  }

  const auto& collision = require(root, "collision", "root").items();
  if (collision.size() > maximum_polygons) {
    throw core::JsonError("Compiled map declares too many collision polygons");
  }
  std::size_t points{};
  for (const auto& entry : collision) {
    CollisionShape shape;
    shape.points.reserve(entry.size());
    for (const auto& raw : entry.items()) {
      shape.points.push_back(point(raw, "collision[]"));
      if (++points > maximum_points) {
        throw core::JsonError("Compiled map declares too many collision points");
      }
    }
    if (shape.points.size() < 3) {
      throw core::JsonError("Collision polygon has fewer than three points");
    }
    shape.bounds = {shape.points[0].x, shape.points[0].y, shape.points[0].x, shape.points[0].y};
    for (const auto& value : shape.points) {
      shape.bounds.min_x = std::min(shape.bounds.min_x, value.x);
      shape.bounds.min_y = std::min(shape.bounds.min_y, value.y);
      shape.bounds.max_x = std::max(shape.bounds.max_x, value.x);
      shape.bounds.max_y = std::max(shape.bounds.max_y, value.y);
    }
    if (!shape.bounds.valid()) {
      throw core::JsonError("Collision polygon bounds are invalid");
    }
    shape.rectangle =
        shape.points.size() == 4 && shape.bounds.min_x == shape.points[0].x &&
        shape.bounds.min_y == shape.points[0].y && shape.bounds.max_x == shape.points[1].x &&
        shape.bounds.min_y == shape.points[1].y && shape.bounds.max_x == shape.points[2].x &&
        shape.bounds.max_y == shape.points[2].y && shape.points[3].x == shape.points[0].x &&
        shape.points[3].y == shape.points[2].y;
    map.collision_.push_back(std::move(shape));
  }

  for (const auto& entry : require(root, "spawnAreas", "root").items()) {
    MapSpawnArea area;
    area.bounds = {std::numeric_limits<double>::max(), std::numeric_limits<double>::max(),
                   std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest()};
    for (const auto& raw : require(entry, "points", "spawnAreas[]").items()) {
      area.points.push_back(point(raw, "spawnAreas[].points"));
      area.bounds.min_x = std::min(area.bounds.min_x, area.points.back().x);
      area.bounds.min_y = std::min(area.bounds.min_y, area.points.back().y);
      area.bounds.max_x = std::max(area.bounds.max_x, area.points.back().x);
      area.bounds.max_y = std::max(area.bounds.max_y, area.points.back().y);
    }
    area.point_spawn = area.points.size() == 1;
    if (area.points.size() < 3 && !area.point_spawn) {
      throw core::JsonError("Spawn area polygon has fewer than three points");
    }
    for (std::size_t i = 0, j = area.points.size() - 1; i < area.points.size(); j = i++) {
      area.area += area.points[j].x * area.points[i].y - area.points[j].y * area.points[i].x;
    }
    area.area = std::abs(area.area) / 2;
    area.mobs =
        parse_mob_weights(text(require(entry, "mobs", "spawnAreas[]"), "spawnAreas[].mobs", 512));
    area.density = number(require(entry, "density", "spawnAreas[]"), "spawnAreas[].density");
    area.difficulty =
        number(require(entry, "difficulty", "spawnAreas[]"), "spawnAreas[].difficulty");
    area.team =
        static_cast<int>(number(require(entry, "team", "spawnAreas[]"), "spawnAreas[].team"));
    area.extra_spawn_delay =
        number(require(entry, "extraSpawnDelay", "spawnAreas[]"), "spawnAreas[].extraSpawnDelay");
    area.id = stable_id(entry);
    area.force_rarity = optional_rarity(entry, "forceRarity");
    area.max_rarity = optional_rarity(entry, "maxRarity");
    if (area.force_rarity && area.max_rarity && *area.force_rarity > *area.max_rarity) {
      throw core::JsonError("Forced rarity exceeds maximum rarity");
    }
    area.shape = parse_shape(entry);
    if ((!area.point_spawn && !(area.area > 0)) || !std::isfinite(area.area) || area.density < 0 ||
        area.extra_spawn_delay < 0) {
      throw core::JsonError("Invalid spawn area, density or delay");
    }
    map.spawn_areas_.push_back(std::move(area));
  }

  for (const auto& entry : require(root, "checkpoints", "root").items()) {
    MapCheckpoint checkpoint;
    checkpoint.bounds = {
        number(require(entry, "x", "checkpoints[]"), "checkpoints[].x"),
        number(require(entry, "y", "checkpoints[]"), "checkpoints[].y"),
        number(require(entry, "x", "checkpoints[]"), "checkpoints[].x") +
            number(require(entry, "width", "checkpoints[]"), "checkpoints[].width"),
        number(require(entry, "y", "checkpoints[]"), "checkpoints[].y") +
            number(require(entry, "height", "checkpoints[]"), "checkpoints[].height")};
    checkpoint.center = point(require(entry, "center", "checkpoints[]"), "checkpoints[].center");
    checkpoint.level =
        static_cast<int>(number(require(entry, "level", "checkpoints[]"), "checkpoints[].level"));
    checkpoint.id = stable_id(entry);
    checkpoint.shape = parse_shape(entry);
    if (checkpoint.level < 0 || !checkpoint.bounds.valid()) {
      throw core::JsonError("Invalid checkpoint");
    }
    map.checkpoints_.push_back(checkpoint);
  }
  for (const auto& entry : require(root, "warps", "root").items()) {
    MapWarp warp;
    warp.name = text(require(entry, "name", "warps[]"), "warps[].name", 128);
    if (text(require(entry, "kind", "warps[]"), "warps[].kind", 64) == "warp") {
      warp.kind = MapWarp::Kind::portal;
    }
    warp.position = {number(require(entry, "x", "warps[]"), "warps[].x"),
                     number(require(entry, "y", "warps[]"), "warps[].y")};
    warp.id = stable_id(entry);
    warp.shape = parse_shape(entry);
    const auto* target = entry.find("map");
    if (target != nullptr && target->is_string()) {
      warp.map = target->as_string();
    }
    const auto* point_name = entry.find("warpPoint");
    if (point_name != nullptr && point_name->is_string()) {
      warp.warp_point = point_name->as_string();
    }
    map.warps_.push_back(std::move(warp));
  }
  for (const auto& entry : require(root, "respawnAreas", "root").items()) {
    MapRespawnArea area;
    area.bounds = {number(require(entry, "x", "respawnAreas[]"), "respawnAreas[].x"),
                   number(require(entry, "y", "respawnAreas[]"), "respawnAreas[].y"),
                   number(require(entry, "x", "respawnAreas[]"), "respawnAreas[].x") +
                       number(require(entry, "width", "respawnAreas[]"), "respawnAreas[].width"),
                   number(require(entry, "y", "respawnAreas[]"), "respawnAreas[].y") +
                       number(require(entry, "height", "respawnAreas[]"), "respawnAreas[].height")};
    area.center = point(require(entry, "center", "respawnAreas[]"), "respawnAreas[].center");
    area.shape = parse_shape(entry);
    map.respawns_.push_back(area);
  }
  const auto triggers = [&](std::string_view key, std::vector<CollisionShape>& output) {
    const auto* entries = root.find(key);
    if (!entries) return;
    if (entries->size() > maximum_polygons) throw core::JsonError("Too many map triggers");
    for (const auto& entry : entries->items()) {
      const auto bounds = box(require(entry, "bounds", key), key);
      auto source_shape = parse_shape(entry);
      if (const auto* rect = std::get_if<MapShape::Rectangle>(&source_shape.geometry)) {
        output.push_back({bounds, {rect->points.begin(), rect->points.end()}, true});
      } else if (auto* polygon = std::get_if<MapShape::Polygon>(&source_shape.geometry)) {
        output.push_back({bounds, std::move(polygon->points), false});
      } else {
        throw core::JsonError("Unsupported shortcut/resting shape");
      }
    }
  };
  triggers("shortcuts", map.shortcuts_);
  triggers("disablePetals", map.disabled_petals_);
  map.build_index();
  return map;
}

GardenMap::CellRange GardenMap::collision_cells(const core::Aabb& area) const {
  const auto coordinate = [this](double value, double origin, std::size_t count) {
    return static_cast<std::size_t>(
        std::clamp((value - origin) * collision_cell_scale_, 0.0, static_cast<double>(count - 1)));
  };
  return {coordinate(area.min_x, bounds_.min_x, collision_columns_),
          coordinate(area.max_x, bounds_.min_x, collision_columns_),
          coordinate(area.min_y, bounds_.min_y, collision_rows_),
          coordinate(area.max_y, bounds_.min_y, collision_rows_)};
}

void GardenMap::build_index() {
  index_ = std::make_unique<core::QuadTree>(bounds_, 16, 8);
  for (std::size_t i = 0; i < collision_.size(); ++i) {
    index_->insert(i, collision_[i].bounds);
  }
  index_->compact();
  if (collision_.empty()) {
    return;
  }

  // Most discs and short sweeps touch only a few half-tile cells.
  constexpr double max_grid_axis = 256;
  constexpr std::size_t max_cell_references = 1 << 20;
  const double width = bounds_.max_x - bounds_.min_x;
  const double height = bounds_.max_y - bounds_.min_y;
  if (!(width > 0) || !(height > 0) || !std::isfinite(width) || !std::isfinite(height)) {
    return;
  }
  const double cell_size = std::max(tile_size_ * 0.5, std::max(width, height) / max_grid_axis);
  collision_cell_scale_ = 1.0 / cell_size;
  collision_columns_ = static_cast<std::size_t>(std::ceil(width / cell_size));
  collision_rows_ = static_cast<std::size_t>(std::ceil(height / cell_size));
  collision_grid_.resize(collision_columns_ * collision_rows_);
  std::size_t references = 0;
  for (std::size_t i = 0; i < collision_.size(); ++i) {
    const auto cells = collision_cells(collision_[i].bounds);
    if (cells.size() > max_cell_references - references) {
      // Large shapes can make a grid more expensive than the quadtree.
      collision_grid_.clear();
      return;
    }
    references += cells.size();
    for (auto y = cells.first_row; y <= cells.last_row; ++y) {
      for (auto x = cells.first_column; x <= cells.last_column; ++x) {
        collision_grid_[y * collision_columns_ + x].push_back(i);
      }
    }
  }
}

template <typename Predicate>
bool GardenMap::any_collision(const core::Aabb& area, Predicate&& matches) const {
  if (!collision_grid_.empty()) {
    const auto cells = collision_cells(area);
    if (cells.size() <= 4) {
      for (auto y = cells.first_row; y <= cells.last_row; ++y) {
        for (auto x = cells.first_column; x <= cells.last_column; ++x) {
          for (const auto i : collision_grid_[y * collision_columns_ + x]) {
            const auto& shape = collision_[i];
            if (shape.bounds.intersects(area) && matches(shape)) {
              return true;
            }
          }
        }
      }
      return false;
    }
  }
  return index_->any(area, [&](std::size_t i) { return matches(collision_[i]); });
}

bool GardenMap::has_line_of_sight(core::Vec2 from, core::Vec2 to) const {
  return !any_collision(swept_bounds(from, to, 0), [&](const CollisionShape& shape) {
    return swept_circle_hits(shape, from, to, 0);
  });
}

bool GardenMap::blocked(core::Vec2 center, double radius) const {
  if (!center.finite() || !(radius >= 0) || !std::isfinite(radius)) {
    return true;
  }
  if (center.x - radius < bounds_.min_x || center.x + radius > bounds_.max_x ||
      center.y - radius < bounds_.min_y || center.y + radius > bounds_.max_y) {
    return true;
  }
  return any_collision(core::aabb_around(center, radius), [&](const CollisionShape& shape) {
    return shape_hits(shape, center, radius);
  });
}

bool GardenMap::shortcut(core::Vec2 center) const {
  return center.finite() && std::any_of(shortcuts_.begin(), shortcuts_.end(),
                                      [&](const auto& shape) { return shape_hits(shape, center, 0); });
}

bool GardenMap::petals_disabled(core::Vec2 center) const {
  return shortcut(center) ||
         (center.finite() && std::any_of(disabled_petals_.begin(), disabled_petals_.end(),
                                       [&](const auto& shape) { return shape_hits(shape, center, 0); }));
}

double GardenMap::mob_wall_radius(double radius) {
  // Sewers 3690480 (Roach r90), Jungle 548318 (r150) and Desert 3749210
  // (r120) all put the centre 25 units from a wall. Small mobs fit closer.
  return std::min(radius, flower_radius);
}

bool GardenMap::mob_blocked(core::Vec2 center, double radius) const {
  radius = mob_wall_radius(radius);
  const auto hits = [&](const auto& shape) { return shape_hits(shape, center, radius); };
  return blocked(center, radius) || std::any_of(shortcuts_.begin(), shortcuts_.end(), hits) ||
         std::any_of(disabled_petals_.begin(), disabled_petals_.end(), hits);
}

void GardenMap::build_navigation() const {
  // The original ordinary-map corridors are tile-sized. Eighth-tile samples
  // keep the graph finer than those corridors, and sweeps preserve thin walls.
  navigation_step_ = std::clamp(tile_size_ / 8, 8.0, 64.0);
  const double width = bounds_.max_x - bounds_.min_x;
  const double height = bounds_.max_y - bounds_.min_y;
  navigation_step_ = std::max(navigation_step_, std::max(width, height) / 2048);
  navigation_columns_ = static_cast<std::size_t>(std::ceil(width / navigation_step_));
  navigation_rows_ = static_cast<std::size_t>(std::ceil(height / navigation_step_));
  navigation_.assign(navigation_columns_ * navigation_rows_, unknown);
  const auto point = [&](std::size_t index) {
    return core::Vec2{bounds_.min_x + (static_cast<double>(index % navigation_columns_) + 0.5) *
                                          navigation_step_,
                      bounds_.min_y + (static_cast<double>(index / navigation_columns_) + 0.5) *
                                          navigation_step_};
  };
  std::vector<std::size_t> queue;
  std::vector<core::Vec2> entrances{spawn_};
  for (const auto& area : respawns_) {
    entrances.push_back(area.center);
  }
  for (const auto& warp : warps_) {
    entrances.push_back(warp.position);
  }
  for (const auto entrance : entrances) {
    const auto column =
        static_cast<long>(std::floor((entrance.x - bounds_.min_x) / navigation_step_));
    const auto row = static_cast<long>(std::floor((entrance.y - bounds_.min_y) / navigation_step_));
    const bool entrance_blocked = blocked(entrance, flower_radius);
    std::optional<std::size_t> nearest;
    double nearest_distance = std::numeric_limits<double>::infinity();
    for (long y = row - 2; y <= row + 2; ++y) {
      for (long x = column - 2; x <= column + 2; ++x) {
        if (x < 0 || y < 0 || static_cast<std::size_t>(x) >= navigation_columns_ ||
            static_cast<std::size_t>(y) >= navigation_rows_) {
          continue;
        }
        const auto index =
            static_cast<std::size_t>(y) * navigation_columns_ + static_cast<std::size_t>(x);
        const auto candidate = point(index);
        if (blocked(candidate, flower_radius)) {
          continue;
        }
        if (entrance_blocked) {
          const double distance = (candidate - entrance).squared_length();
          if (distance < nearest_distance) {
            nearest = index;
            nearest_distance = distance;
          }
          continue;
        }
        if (navigation_[index] == linked_cell) {
          continue;
        }
        if ((resolve_movement(entrance, candidate - entrance, flower_radius,
                              Movement::clear_flower) -
             candidate)
                .length() > 1e-6) {
          continue;
        }
        navigation_[index] = linked_cell;
        queue.push_back(index);
      }
    }
    // A malformed entrance can sit in a wall. Its fallback must seed only one
    // connected side, rather than making every nearby sealed pocket reachable.
    if (nearest && navigation_[*nearest] != linked_cell) {
      navigation_[*nearest] = linked_cell;
      queue.push_back(*nearest);
    }
  }
  for (std::size_t head = 0; head < queue.size(); ++head) {
    const auto index = queue[head];
    const auto from = point(index);
    const auto x = index % navigation_columns_;
    const auto y = index / navigation_columns_;
    const std::array<std::size_t, 4> neighbors{
        x > 0 ? index - 1 : index, x + 1 < navigation_columns_ ? index + 1 : index,
        y > 0 ? index - navigation_columns_ : index,
        y + 1 < navigation_rows_ ? index + navigation_columns_ : index};
    for (const auto next : neighbors) {
      if (navigation_[next] != unknown) {
        continue;
      }
      const auto target = point(next);
      if (blocked(target, flower_radius)) {
        navigation_[next] = blocked_cell;
        continue;
      }
      if ((resolve_movement(from, target - from, flower_radius, Movement::clear_flower) - target)
              .length() > 1e-6) {
        continue;
      }
      navigation_[next] = linked_cell;
      queue.push_back(next);
    }
  }
  // A linked cell whose whole box has flower clearance needs no geometric
  // sweep from its center. Leave a margin for rounding at cell boundaries.
  for (const auto index : queue) {
    const auto box = navigation_clearance(point(index), navigation_step_);
    if (bounds_.contains(box) && !any_collision(box, [](const CollisionShape&) { return true; })) {
      navigation_[index] = clear_cell;
    }
  }
}

void GardenMap::prepare_navigation() const {
  if (navigation_.empty()) {
    build_navigation();
  }
}

bool GardenMap::reachable(core::Vec2 center, double radius) const {
  if (!(radius >= 0) || blocked(center, radius)) {
    return false;
  }
  prepare_navigation();
  const auto column = static_cast<long>(std::floor((center.x - bounds_.min_x) / navigation_step_));
  const auto row = static_cast<long>(std::floor((center.y - bounds_.min_y) / navigation_step_));
  // Navigation cells are linked with flower clearance. A smaller mob can
  // legally approach a wall more closely; do not relocate a radius14 Fly just
  // because a radius25 flower would not fit at its centre.
  const double clearance = std::min(flower_radius, radius);
  const auto linked = [&](long x, long y) {
    if (x < 0 || y < 0 || static_cast<std::size_t>(x) >= navigation_columns_ ||
        static_cast<std::size_t>(y) >= navigation_rows_) {
      return false;
    }
    const auto cell = navigation_[static_cast<std::size_t>(y) * navigation_columns_ +
                                  static_cast<std::size_t>(x)];
    if (cell != linked_cell && cell != clear_cell) {
      return false;
    }
    const core::Vec2 from{bounds_.min_x + (static_cast<double>(x) + 0.5) * navigation_step_,
                          bounds_.min_y + (static_cast<double>(y) + 0.5) * navigation_step_};
    const auto delta = center - from;
    const auto end = from + delta;
    if (cell == clear_cell && navigation_clearance(from, navigation_step_)
                                  .contains(swept_bounds(from, end, clearance))) {
      return end == center || (end - center).length() < 1e-6;
    }
    return (resolve_movement(from, delta, clearance, Movement::clear_flower) - center)
               .length() < 1e-6;
  };
  if (linked(column, row)) {
    return true;
  }
  const long neighborhood =
      1 + static_cast<long>(std::ceil((flower_radius - clearance) / navigation_step_));
  for (long y = row - neighborhood; y <= row + neighborhood; ++y) {
    for (long x = column - neighborhood; x <= column + neighborhood; ++x) {
      if ((x != column || y != row) && linked(x, y)) {
        return true;
      }
    }
  }
  return false;
}

core::Vec2 GardenMap::resolve_move(core::Vec2 from, core::Vec2 delta, double radius) const {
  return resolve_movement(from, delta, radius, Movement::flower);
}

core::Vec2 GardenMap::resolve_mob_move(core::Vec2 from, core::Vec2 delta, double radius) const {
  return resolve_movement(from, delta, mob_wall_radius(radius), Movement::mob);
}

core::Vec2 GardenMap::resolve_movement(core::Vec2 from, core::Vec2 delta, double radius,
                                       Movement movement) const {
  if (delta == core::Vec2{} || !std::isfinite(radius) || radius < 0) {
    return from;
  }
  const double length = delta.length();
  const auto target = from + delta;
  if (!(length > 0) || !std::isfinite(length) || !target.finite()) {
    return from;
  }
  const bool check_start = movement != Movement::clear_flower;
  if (check_start && !bounds_.contains(core::aabb_around(from, radius))) {
    return from;
  }
  const bool mob = movement == Movement::mob;
  const auto visit_shapes = [&](const core::Aabb& area, const auto& matches) {
    if (any_collision(area, matches)) return true;
    if (mob) {
      for (const auto* shapes : {&shortcuts_, &disabled_petals_}) {
        for (const auto& shape : *shapes) {
          if (shape.bounds.intersects(area) && matches(shape)) return true;
        }
      }
    }
    return false;
  };
  const auto path_blocked = [&](core::Vec2 start, core::Vec2 end) {
    if (!bounds_.contains(core::aabb_around(end, radius))) {
      return true;
    }
    return visit_shapes(swept_bounds(start, end, radius), [&](const CollisionShape& shape) {
      return swept_circle_hits(shape, start, end, radius);
    });
  };
  // The sweep box contains both endpoint discs. In the usual open path one
  // broad-phase query proves both that the start is free and that we can move.
  if (bounds_.contains(core::aabb_around(target, radius)) &&
      !visit_shapes(swept_bounds(from, target, radius), [&](const CollisionShape& shape) {
        return (check_start && shape_hits(shape, from, radius)) ||
               swept_circle_hits(shape, from, target, radius);
      })) {
    return target;
  }
  if (check_start && (mob ? mob_blocked(from, radius) : blocked(from, radius))) {
    return from;
  }

  const double maximum_step = std::max(radius * 0.5, 1.0);
  // Sweeping each step keeps wall sliding bounded even for large displacements.
  const auto steps = static_cast<int>(std::clamp(std::ceil(length / maximum_step), 1.0, 256.0));
  const core::Vec2 increment = delta / static_cast<double>(steps);
  core::Vec2 position = from;
  std::vector<const CollisionShape*> candidates;
  std::vector<SweepEdge> edges;
  for (int i = 0; i < steps; ++i) {
    const auto before_step = position;
    auto remaining = increment;
    for (unsigned contact = 0; contact < 4; ++contact) {
      if (!path_blocked(position, position + remaining)) {
        position += remaining;
        break;
      }
      // A clear disc moving less than its radius cannot put its centre
      // inside a polygon. Filter its edges once for all 32 prefix tests.
      // Keep the full predicate for longer sweeps, points and box triggers.
      const auto area = swept_bounds(position, position + remaining, radius);
      const bool short_step = remaining.squared_length() < radius * radius;
      candidates.clear();
      edges.clear();
      (void)visit_shapes(area, [&](const CollisionShape& shape) {
        if (!short_step || shape.rectangle) {
          candidates.push_back(&shape);
          return false;
        }
        const auto& points = shape.points;
        for (std::size_t a = 0, b = points.size() - 1; a < points.size(); b = a++) {
          const auto first = points[b];
          const auto second = points[a];
          const auto box = swept_bounds(first, second, 0);
          if (!area.intersects(box)) continue;
          const bool horizontal = first.y == second.y &&
                                  box.min_x <= area.min_x && box.max_x >= area.max_x;
          const bool vertical = first.x == second.x &&
                                box.min_y <= area.min_y && box.max_y >= area.max_y;
          edges.push_back({first, second, horizontal, vertical});
        }
        return false;
      });
      const auto prefix_blocked = [&](double fraction) {
        const auto end = position + remaining * fraction;
        if (!bounds_.contains(core::aabb_around(end, radius))) return true;
        for (const auto& edge : edges) {
          if (edge.hits(position, end, radius)) return true;
        }
        const auto sweep = swept_bounds(position, end, radius);
        return std::ranges::any_of(candidates, [&](const CollisionShape* shape) {
          return shape->bounds.intersects(sweep) &&
                 swept_circle_hits(*shape, position, end, radius);
        });
      };
      double low = 0;
      double high = 1;
      for (int j = 0; j < 32; ++j) {
        const double middle = (low + high) * 0.5;
        if (prefix_blocked(middle)) {
          high = middle;
        } else {
          low = middle;
        }
      }
      // Leave a small clearance so rounding cannot put the next tangent sweep
      // inside the surface it just touched.
      low = std::max(0.0, low - 1e-7 / remaining.length());
      position += remaining * low;
      remaining = remaining * (1 - low);
      const auto before_projection = remaining;
      const auto slide = [&](core::Vec2 normal) {
        const double squared = normal.squared_length();
        if (squared > 0) {
          const double inward = remaining.dot(normal);
          if (inward < 0) remaining = remaining - normal * (inward / squared);
        }
      };
      constexpr double contact_tolerance = 1e-5;
      if (position.x - radius <= bounds_.min_x + contact_tolerance) slide({1, 0});
      if (position.x + radius >= bounds_.max_x - contact_tolerance) slide({-1, 0});
      if (position.y - radius <= bounds_.min_y + contact_tolerance) slide({0, 1});
      if (position.y + radius >= bounds_.max_y - contact_tolerance) slide({0, -1});
      // Project onto the actual edge/vertex tangent, including sloping tile
      // borders. Axis-only retries stop completely when both axes enter a wall.
      (void)visit_shapes(core::aabb_around(position, radius + contact_tolerance),
                          [&](const CollisionShape& shape) {
        for (std::size_t a = 0, b = shape.points.size() - 1; a < shape.points.size(); b = a++) {
          const auto edge = shape.points[a] - shape.points[b];
          const double squared = edge.squared_length();
          const double along = squared > 0
                                   ? std::clamp((position - shape.points[b]).dot(edge) / squared,
                                                0.0, 1.0)
                                   : 0;
          auto normal = position - (shape.points[b] + edge * along);
          if (normal.squared_length() <=
              (radius + contact_tolerance) * (radius + contact_tolerance)) {
            if (along > 0 && along < 1) {
              // At zero radius the clearance vector is tiny; derive the edge
              // normal directly rather than magnifying subtraction roundoff.
              const auto outward = normal;
              normal = {-edge.y, edge.x};
              if (normal.dot(outward) < 0) normal = normal * -1;
            }
            slide(normal);
          }
        }
        return false;
      });
      if (remaining == before_projection || remaining.squared_length() < 1e-18) return position;
    }
    if (position == before_step) break;
  }
  return position;
}

GardenMap::BounceResult GardenMap::resolve_bounce(core::Vec2 from, core::Vec2 delta,
                                                  double radius) const {
  const auto initial_direction = core::normalized_or(delta, {1, 0}, 1e-9);
  if (delta == core::Vec2{} || !std::isfinite(radius) || radius < 0) {
    return {from, initial_direction, false};
  }
  const double total_length = delta.length();
  const auto target = from + delta;
  if (!(total_length > 0) || !std::isfinite(total_length) || !target.finite()) {
    return {from, initial_direction, false};
  }
  const auto path_blocked = [&](core::Vec2 start, core::Vec2 end) {
    if (!bounds_.contains(core::aabb_around(end, radius))) {
      return true;
    }
    return any_collision(swept_bounds(start, end, radius), [&](const CollisionShape& shape) {
      return swept_circle_hits(shape, start, end, radius);
    });
  };
  // Fast path: unobstructed open flight requires only a single broad-phase query.
  if (bounds_.contains(core::aabb_around(target, radius)) &&
      !any_collision(swept_bounds(from, target, radius), [&](const CollisionShape& shape) {
        return shape_hits(shape, from, radius) || swept_circle_hits(shape, from, target, radius);
      })) {
    return {target, initial_direction, false};
  }
  const auto opposing_normal = [&](core::Vec2 pos, double tolerance, core::Vec2 dir) {
    core::Vec2 sum{};
    const auto accumulate = [&](core::Vec2 raw) {
      const double squared = raw.squared_length();
      if (!(squared > 1e-18)) return;
      const auto unit = raw * (1.0 / std::sqrt(squared));
      if (dir.dot(unit) < -1e-9) {
        sum += unit;
      }
    };
    if (pos.x - radius <= bounds_.min_x + tolerance) accumulate({1, 0});
    if (pos.x + radius >= bounds_.max_x - tolerance) accumulate({-1, 0});
    if (pos.y - radius <= bounds_.min_y + tolerance) accumulate({0, 1});
    if (pos.y + radius >= bounds_.max_y - tolerance) accumulate({0, -1});
    (void)any_collision(core::aabb_around(pos, radius + tolerance),
                        [&](const CollisionShape& shape) {
      for (std::size_t a = 0, b = shape.points.size() - 1; a < shape.points.size(); b = a++) {
        const auto edge = shape.points[a] - shape.points[b];
        const double squared = edge.squared_length();
        const double along =
            squared > 0 ? std::clamp((pos - shape.points[b]).dot(edge) / squared, 0.0, 1.0) : 0;
        auto normal = pos - (shape.points[b] + edge * along);
        if (normal.squared_length() <= (radius + tolerance) * (radius + tolerance)) {
          if (along > 0 && along < 1) {
            const auto outward = normal;
            normal = {-edge.y, edge.x};
            if (normal.dot(outward) < 0) normal = normal * -1;
          }
          accumulate(normal);
        }
      }
      return false;
    });
    return core::normalized_or(sum, {}, 1e-9);
  };

  core::Vec2 position = from;
  auto current_dir = initial_direction;
  double remaining = total_length;
  bool bounced = false;
  if (blocked(from, radius)) {
    const auto normal = opposing_normal(from, std::max(1.0, radius), current_dir);
    if (normal.squared_length() > 1e-12) {
      const double inward = current_dir.dot(normal);
      if (inward < 0) {
        current_dir = core::normalized_or(current_dir - normal * (2.0 * inward), normal, 1e-9);
        bounced = true;
      }
    }
    return {from + current_dir * remaining, current_dir, bounced};
  }
  for (int bounce = 0; bounce < 4 && remaining > 1e-6; ++bounce) {
    const auto step_delta = current_dir * remaining;
    if (!path_blocked(position, position + step_delta)) {
      position += step_delta;
      break;
    }
    double low = 0.0;
    double high = 1.0;
    for (int iter = 0; iter < 28; ++iter) {
      const double mid = (low + high) * 0.5;
      if (path_blocked(position, position + step_delta * mid)) {
        high = mid;
      } else {
        low = mid;
      }
    }
    const double safe_low = std::max(0.0, low - 1e-5 / remaining);
    position += step_delta * safe_low;
    remaining *= (1.0 - safe_low);
    const double probe = std::max(1e-3, remaining * (high - safe_low) + 1e-3);
    auto normal = opposing_normal(position, probe, current_dir);
    if (normal.squared_length() <= 1e-12) {
      normal = current_dir * -1;
    }
    const double inward = current_dir.dot(normal);
    if (inward < 0) {
      current_dir = core::normalized_or(current_dir - normal * (2.0 * inward), normal, 1e-9);
      bounced = true;
    } else {
      break;
    }
  }
  return {position, current_dir, bounced};
}

}  // namespace florr::world
