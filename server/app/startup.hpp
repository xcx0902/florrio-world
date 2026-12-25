#pragma once

#include "app/performance.hpp"
#include "app/runtime_info.hpp"
#include "catalog/package.hpp"
#include "world/garden_map.hpp"
#include "world/world_catalog.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>

namespace florr::app {

// Everything the host must log before it accepts a socket: build/revision
// identity plus the exact rules, map and client packages it loaded.
struct StartupIdentity {
  bool rift{};
  catalog::ClientSnapshot client;
  catalog::RulesPackage rules;
  std::shared_ptr<world::WorldCatalog> content;
  std::filesystem::path client_path;
  std::filesystem::path rules_path;
  std::filesystem::path garden_path;
  std::filesystem::path catalog_path;
  std::filesystem::path world_index_path;
  std::string world_index_sha256, runtime_map_sha256;
  std::string garden_source;
  std::size_t world_resource_count{}, enabled_map_count{};
  std::shared_ptr<world::GardenMap> garden;
  core::Intervals intervals;
  std::uint32_t max_catch_up_steps{};
};

// Loads the selected client, rules, current world map index and content catalog.
[[nodiscard]] StartupIdentity load_identity(const std::filesystem::path& data_root, bool rift = false,
                                            const std::filesystem::path& world_catalog = {});

[[nodiscard]] std::string startup_record(const StartupIdentity& identity);

struct HealthMetrics {
  std::size_t world_threads{}, world_worker_threads{};
  CpuUsage cpu;
  bool tick_publish_pipeline{};
};

[[nodiscard]] std::string health_record(const StartupIdentity& identity,
                                        const HealthMetrics& metrics = {});

[[nodiscard]] std::string performance_record(const HealthMetrics& metrics,
                                             const TimingSummary& tick,
                                             const TimingSummary& publish,
                                             const LoopTimingSummary& loop = {},
                                             const PhaseSummary& phases = {});

}  // namespace florr::app
