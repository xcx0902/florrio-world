#pragma once

#include "world/world_instance.hpp"

#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace florr::app {

enum class TransferPhase {
  requested,
  reserved,
  detached,
  active,
  completed,
  rejected,
  rolled_back
};
struct TransferOperation {
  std::string key, source, destination, destination_point, reason;
  core::AccountId account;
  core::LifeId source_life, destination_life;
  TransferPhase phase{TransferPhase::requested};
  bool replayed{};
  core::Vec2 source_position;
  std::optional<core::Vec2> source_portal;
  bool source_spin_completed{};
  [[nodiscard]] bool committed() const {
    return phase == TransferPhase::active || phase == TransferPhase::completed;
  }
};
[[nodiscard]] const char* transfer_phase_name(TransferPhase phase);

// One process owns every loaded instance. Routes select resources; account
// ownership is independent of physical sockets and survives socket replacement.
class WorldRouter {
 public:
  explicit WorldRouter(world::WorldInstance& primary,
                       std::shared_ptr<const world::WorldCatalog> catalog = nullptr);
  void load_maps(const std::filesystem::path& index);
  void register_map(std::shared_ptr<const world::GardenMap> map);
  void set_initializer(std::function<void(world::WorldInstance&)> initializer);
  [[nodiscard]] world::WorldInstance* find_world(std::string_view map) const;
  [[nodiscard]] world::WorldInstance* world_for(core::AccountId account) const;
  [[nodiscard]] const auto& worlds() const { return worlds_; }
  [[nodiscard]] const auto& maps() const { return maps_; }
  [[nodiscard]] const auto& operations() const { return operations_; }
  void remember(core::AccountId account, world::WorldInstance& world);
  bool restore_map(core::AccountId account, const std::string& map);
  // The authenticated start-page session checks discovery and idle state.
  bool select_start_map(core::AccountId account, const std::string& map);
  void step(double dt);
  TransferOperation transfer(core::AccountId account, core::ConnectionId connection,
                             core::LifeId expected_life, std::string destination,
                             std::string destination_point, std::string key = {});
  // Ownership commits before delivery; only a receipt for the destination
  // baseline closes the operation. Socket replacement keeps the same owner.
  void confirm_projection(core::AccountId account, const world::WorldInstance& destination);
  // Development helpers still use authority and geometry, never browser state.
  bool position_at_warp(core::AccountId account, std::uint32_t object_id);

 private:
  world::WorldInstance* ensure_world(const std::string& map);
  static std::optional<core::Vec2> safe_point(const world::GardenMap& map, core::Vec2 origin);
  world::WorldInstance& primary_;
  std::shared_ptr<const world::WorldCatalog> catalog_;
  std::function<void(world::WorldInstance&)> initializer_;
  std::map<std::string, std::shared_ptr<const world::GardenMap>> maps_;
  std::map<std::string, world::WorldInstance*> worlds_;
  std::map<std::string, std::unique_ptr<world::WorldInstance>> owned_;
  std::map<core::AccountId, world::WorldInstance*> owners_;
  std::map<std::pair<core::AccountId, std::string>, TransferOperation> operations_;
  std::map<core::AccountId, bool> warp_armed_;
  std::map<core::AccountId, core::LifeId> warp_lives_;
  struct WarpIngress {
    core::LifeId life;
    std::string portal;
    double started{};
  };
  std::map<core::AccountId, WarpIngress> warp_ingress_;
  std::uint64_t next_instance_{2}, next_operation_{1};
};

}  // namespace florr::app
