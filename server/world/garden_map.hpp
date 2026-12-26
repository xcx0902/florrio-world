#pragma once

#include "core/math.hpp"
#include "core/spatial.hpp"
#include "world/catalog_types.hpp"
#include "world/map_objects.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace florr::world {

// One solid polygon in Garden map space. Rectangles are a frequent special case
// (the tilesets express most wall pieces as axis-aligned objects), but the
// original maps also contain arbitrary polygons; both retain the exact source
// points rather than being rasterized away.
struct CollisionShape {
  core::Aabb bounds;
  std::vector<core::Vec2> points;
  bool rectangle{};
};

struct MapMobWeight {
  Mob kind;
  double weight;
  std::string source_sid;
  MapObjectKind map_object{MapObjectKind::none};
};

// Original Tiled trigger geometry, separate from physical collision. Point
// portals use an explicit local interaction radius; polygons/ellipses retain
// their exact transformed shape rather than their enclosing rectangle.
struct MapShape {
  struct Point { core::Vec2 location; };
  struct Rectangle { std::array<core::Vec2, 4> points; };
  struct Polygon { std::vector<core::Vec2> points; };
  struct Polyline { std::vector<core::Vec2> points; };
  struct Ellipse { core::Vec2 center, u, v; };
  std::variant<std::monostate, Point, Rectangle, Polygon, Polyline, Ellipse> geometry;
  [[nodiscard]] bool contains(core::Vec2 position, double point_radius = 96) const;
};

struct MapSpawnArea {
  core::Aabb bounds;
  std::vector<core::Vec2> points;
  std::vector<MapMobWeight> mobs;
  double area{};
  double density{1};
  double difficulty{};
  int team{};
  double extra_spawn_delay{};
  std::string id;
  std::optional<Rarity> force_rarity, max_rarity;
  MapShape shape;
  bool point_spawn{};
  // Procedural Pyramid difficulty bands are unions of equal-sized rooms.
  std::vector<core::Aabb> spawn_rectangles;
  std::optional<std::size_t> capacity_override;

  [[nodiscard]] bool contains(core::Vec2 position) const;
  [[nodiscard]] core::Vec2 sample_position(double horizontal, double vertical) const;
};

struct MapCheckpoint {
  core::Aabb bounds;
  core::Vec2 center;
  int level{1};
  std::string id;
  MapShape shape;
  [[nodiscard]] bool contains(core::Vec2 candidate) const { return shape.contains(candidate); }
};

struct MapWarp {
  enum class Kind : std::uint8_t { destination, portal };
  std::string name;
  Kind kind{Kind::destination};
  core::Vec2 position;
  std::string map;
  std::string warp_point;
  std::string id;
  MapShape shape;
  [[nodiscard]] bool contains(core::Vec2 candidate) const { return shape.contains(candidate, 100); }
};

struct MapRespawnArea {
  core::Aabb bounds;
  core::Vec2 center;
  MapShape shape;
};

// A compiled world map. Collision comes from the original tilesets' per-tile
// objectgroups (non-`covers_everything` tiles) plus the map's explicit
// collisions objectgroup; see tools/maps/compile_world.py. This class is
// deliberately independent of wire and of the original-client runtime.
class GardenMap {
 public:
  [[nodiscard]] static GardenMap load(const std::filesystem::path& path,
                                      std::string_view expected_sha256 = {});
  [[nodiscard]] static GardenMap load_from_text(std::string_view text,
                                                std::string_view expected_sha256 = {});
  [[nodiscard]] static GardenMap generate_pyramid(std::uint32_t seed, bool rift = false);

  [[nodiscard]] const std::string& map_id() const { return map_id_; }
  [[nodiscard]] const std::string& source_sha256() const { return source_sha256_; }
  [[nodiscard]] std::uint32_t pyramid_seed() const { return pyramid_seed_; }
  [[nodiscard]] const auto& pyramid_layers() const { return pyramid_layers_; }
  [[nodiscard]] int width() const { return width_; }
  [[nodiscard]] int height() const { return height_; }
  [[nodiscard]] double tile_size() const { return tile_size_; }
  [[nodiscard]] const core::Aabb& bounds() const { return bounds_; }
  [[nodiscard]] const core::Aabb& playable_region() const { return playable_region_; }
  [[nodiscard]] core::Vec2 spawn_point() const { return spawn_; }
  [[nodiscard]] const std::vector<CollisionShape>& collision_shapes() const { return collision_; }
  [[nodiscard]] const std::vector<MapSpawnArea>& spawn_areas() const { return spawn_areas_; }
  [[nodiscard]] const std::vector<MapCheckpoint>& checkpoints() const { return checkpoints_; }
  [[nodiscard]] const std::vector<MapWarp>& warps() const { return warps_; }
  [[nodiscard]] const std::vector<MapRespawnArea>& respawn_areas() const { return respawns_; }

  // True when a body disc at `center` with `radius` intersects a solid shape or
  // leaves the map bounds. Candidate lookup goes through the spatial index; the
  // exact polygon test is still run for every candidate.
  [[nodiscard]] bool blocked(core::Vec2 center, double radius) const;
  [[nodiscard]] bool has_line_of_sight(core::Vec2 from, core::Vec2 to) const;
  [[nodiscard]] bool shortcut(core::Vec2 center) const;
  [[nodiscard]] bool petals_disabled(core::Vec2 center) const;
  // Shortcut/resting areas are traversable by flowers, but solid to mobs.
  [[nodiscard]] bool mob_blocked(core::Vec2 center, double radius) const;
  [[nodiscard]] static double mob_wall_radius(double radius);
  // Populate the shared navigation cache before a map starts serving players.
  void prepare_navigation() const;
  // A normal flower can reach this point from a spawn/portal entrance and the
  // destination has clearance for radius. Exact sweeps validate navigation links.
  [[nodiscard]] bool reachable(core::Vec2 center, double radius = 25) const;
  // Applies `delta` from `from`, stopping at first contact and sliding along
  // the surface tangent when possible. A clear starting point remains clear.
  [[nodiscard]] core::Vec2 resolve_move(core::Vec2 from, core::Vec2 delta, double radius) const;
  [[nodiscard]] core::Vec2 resolve_mob_move(core::Vec2 from, core::Vec2 delta, double radius) const;
  struct BounceResult {
    core::Vec2 position;
    core::Vec2 direction;
    bool bounced{};
  };
  // Advances `from` by `delta`, reflecting cleanly off solid map bounds and
  // collision shapes (used by bouncing projectiles such as Carrot).
  [[nodiscard]] BounceResult resolve_bounce(core::Vec2 from, core::Vec2 delta, double radius) const;

 private:
  GardenMap() = default;
  struct CellRange {
    std::size_t first_column, last_column, first_row, last_row;
    [[nodiscard]] std::size_t size() const {
      return (last_column - first_column + 1) * (last_row - first_row + 1);
    }
  };

  void build_index();
  [[nodiscard]] CellRange collision_cells(const core::Aabb& area) const;
  template <typename Predicate>
  [[nodiscard]] bool any_collision(const core::Aabb& area, Predicate&& matches) const;
  void build_navigation() const;
  enum class Movement {
    flower,
    mob,
    clear_flower
  };
  [[nodiscard]] core::Vec2 resolve_movement(core::Vec2 from, core::Vec2 delta, double radius,
                                            Movement movement) const;

  std::string map_id_;
  std::string source_sha256_;
  std::uint32_t pyramid_seed_{};
  std::vector<std::vector<std::uint32_t>> pyramid_layers_;
  int width_{};
  int height_{};
  double tile_size_{512};
  core::Aabb bounds_{};
  core::Aabb playable_region_{};
  core::Vec2 spawn_{};
  std::vector<CollisionShape> collision_;
  std::vector<CollisionShape> shortcuts_, disabled_petals_;
  std::vector<MapSpawnArea> spawn_areas_;
  std::vector<MapCheckpoint> checkpoints_;
  std::vector<MapWarp> warps_;
  std::vector<MapRespawnArea> respawns_;
  std::unique_ptr<core::QuadTree> index_;
  double collision_cell_scale_{};
  std::size_t collision_columns_{}, collision_rows_{};
  std::vector<std::vector<std::size_t>> collision_grid_;
  mutable double navigation_step_{};
  mutable std::size_t navigation_columns_{};
  mutable std::size_t navigation_rows_{};
  mutable std::vector<std::uint8_t> navigation_;
};

}  // namespace florr::world
