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
  catalog::ClientSnapshot client;
  catalog::RulesPackage rules;
  catalog::MapPackage map;
  std::shared_ptr<world::WorldCatalog> content;
  std::filesystem::path client_path;
  std::filesystem::path rules_path;
  std::filesystem::path map_path;
  std::filesystem::path catalog_path;
  std::filesystem::path world_index_path;
  std::string world_index_sha256, runtime_map_sha256;
  std::size_t world_resource_count{}, enabled_map_count{};
  std::shared_ptr<world::GardenMap> garden;
  core::Intervals intervals;
  std::uint32_t max_catch_up_steps{};
};

// Loads data/client.json, data/rules/rules.json, data/maps/garden.package.json
// and data/catalog/catalog.json, then validates the declared cadences.
[[nodiscard]] StartupIdentity load_identity(const std::filesystem::path& data_root);

[[nodiscard]] std::string startup_record(const StartupIdentity& identity);

struct HealthMetrics {
  std::size_t world_threads{}, world_worker_threads{};
  CpuUsage cpu;
};

[[nodiscard]] std::string health_record(const StartupIdentity& identity,
                                        const HealthMetrics& metrics = {});

[[nodiscard]] std::string performance_record(const HealthMetrics& metrics,
                                             const TimingSummary& tick,
                                             const TimingSummary& publish,
                                             const LoopTimingSummary& loop = {});

}  // namespace florr::app
