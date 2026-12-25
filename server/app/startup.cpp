#include "app/startup.hpp"

#include "app/runtime_info.hpp"
#include "catalog/build_info.hpp"
#include "core/clock.hpp"
#include "core/json.hpp"
#include "core/hash.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace florr::app {
namespace {
void write_world_identity(std::ostream& out, const StartupIdentity& identity) {
  const auto& build = catalog::build_info();
  out << ",\"worldMaps\":{\"index\":" << core::quote_json(identity.world_index_path.string())
      << ",\"sha256\":" << core::quote_json(identity.world_index_sha256)
      << ",\"gardenCompiledSha256\":" << core::quote_json(identity.runtime_map_sha256)
      << ",\"resources\":" << identity.world_resource_count
      << ",\"enabled\":" << identity.enabled_map_count << '}'
      << ",\"revision\":" << core::quote_json(build.revision)
      << ",\"revisionDirty\":" << (build.revision_dirty ? "true" : "false");
}

std::string number(double value) {
  if (!std::isfinite(value)) {
    return "null";
  }
  if (std::trunc(value) == value && std::abs(value) < 9.007199254740992e15) {
    return std::to_string(static_cast<std::int64_t>(value));
  }
  std::ostringstream out;
  out << std::setprecision(17) << value;
  return out.str();
}

std::string milliseconds_field(core::Nanoseconds value) {
  return number(static_cast<double>(value) / 1'000'000.0);
}

std::string cpu_record(const CpuUsage& cpu) {
  const auto& runtime = runtime_info();
  std::ostringstream out;
  out << "{\"model\":" << core::quote_json(runtime.cpu_model) << ",\"logicalCores\":"
      << (runtime.logical_cores ? std::to_string(runtime.logical_cores) : "null")
      << ",\"physicalCores\":"
      << (runtime.physical_cores ? std::to_string(runtime.physical_cores) : "null")
      << ",\"usagePercent\":" << (cpu.usage_percent ? number(*cpu.usage_percent) : "null")
      << ",\"sampleWindowMs\":"
      << (cpu.sample_window_ms > 0 ? number(cpu.sample_window_ms) : "null") << ",\"sampleAgeMs\":"
      << (cpu.sample_window_ms > 0 ? number(std::chrono::duration<double, std::milli>(
                                                std::chrono::steady_clock::now() - cpu.sampled_at)
                                                .count())
                                   : "null")
      << ",\"cores\":[";
  bool first = true;
  for (const auto& core : cpu.cores) {
    if (!first) {
      out << ',';
    }
    first = false;
    out << "{\"id\":" << core.id
        << ",\"usagePercent\":" << (core.usage_percent ? number(*core.usage_percent) : "null")
        << '}';
  }
  out << "]}";
  return out.str();
}

std::string cycle_record(const std::optional<PipelineCycle>& cycle) {
  if (!cycle) return "null";
  const auto ms = [](PipelineCycle::Clock::duration elapsed) {
    return number(std::chrono::duration<double, std::milli>(elapsed).count());
  };
  return "{\"cycleMs\":" + ms(cycle->finished - cycle->started) +
         ",\"simulationMs\":" + ms(cycle->simulated - cycle->started) +
         ",\"callbackWaitWithinSimulationMs\":" + ms(cycle->callback_wait) +
         ",\"handoffMs\":" + ms(cycle->collected - cycle->simulated) +
         ",\"routingMs\":" + ms(cycle->routed - cycle->collected) +
         ",\"boundaryMs\":" + ms(cycle->drained - cycle->routed) +
         ",\"publishMs\":" + ms(cycle->finished - cycle->drained) +
         ",\"deferredFrames\":" + std::to_string(cycle->deferred_frames) + "}";
}

std::string timing_record(const TimingSummary& summary) {
  return "{\"budgetMs\":" + number(summary.budget_ms) +
         ",\"samples\":" + std::to_string(summary.samples) +
         ",\"meanMs\":" + (summary.mean_ms ? number(*summary.mean_ms) : "null") +
         ",\"maxMs\":" + (summary.max_ms ? number(*summary.max_ms) : "null") +
         ",\"p50Ms\":" + (summary.p50_ms ? number(*summary.p50_ms) : "null") +
         ",\"p95Ms\":" + (summary.p95_ms ? number(*summary.p95_ms) : "null") +
         ",\"p99Ms\":" + (summary.p99_ms ? number(*summary.p99_ms) : "null") +
         ",\"overBudgetSamples\":" + std::to_string(summary.over_budget_samples) +
         ",\"overBudgetPercent\":" +
         (summary.over_budget_percent ? number(*summary.over_budget_percent) : "null") + "}";
}
}  // namespace

StartupIdentity load_identity(const std::filesystem::path& data_root, bool rift,
                              const std::filesystem::path& world_catalog) {
  if (rift && !world_catalog.empty()) {
    throw core::JsonError("--catalog cannot be used with --rift");
  }
  StartupIdentity identity;
  identity.rift = rift;
  identity.client_path = data_root / "client.json";
  identity.rules_path = data_root / "rules" / "rules.json";
  identity.world_index_path = data_root / "maps" / "index.json";
  identity.catalog_path = world_catalog.empty()
                              ? data_root / "catalog" / (rift ? "rift.json" : "catalog.json")
                              : world_catalog;
  identity.client = catalog::ClientSnapshot::load(identity.client_path);
  identity.rules = catalog::RulesPackage::load(identity.rules_path);
  identity.content =
      std::make_shared<world::WorldCatalog>(world::WorldCatalog::load(identity.catalog_path));
  if (identity.content->client_build() != identity.client.build) {
    throw core::JsonError("Content catalog does not match the selected client");
  }
  if (identity.content->rift_mode() != rift) {
    throw core::JsonError("Content catalog does not match the selected server mode");
  }
  const auto index_bytes = core::read_text_file(identity.world_index_path, 8 * 1024 * 1024);
  identity.world_index_sha256 = core::sha256_hex(index_bytes);
  const auto world_index = core::parse_json(index_bytes);
  if (world_index.at("schema").as_string() != "world.map-index/1" ||
      world_index.at("snapshot").as_string() != identity.client.build.substr(0, 8)) {
    throw core::JsonError("World map index does not match the selected client");
  }
  identity.world_resource_count = world_index.at("maps").size();
  identity.enabled_map_count = world_index.at("enabledMaps").size();
  for (const auto& entry : world_index.at("maps").items()) {
    if (entry.at("mapId").as_string() != (rift ? "br/main" : "garden") ||
        (!rift && !entry.at("enabled").as_bool())) continue;
    if (identity.garden) throw core::JsonError("Duplicate Garden map in world index");
    const auto base = std::filesystem::weakly_canonical(identity.world_index_path.parent_path());
    identity.garden_path = std::filesystem::weakly_canonical(base / entry.at("compiled").as_string());
    const auto relative = identity.garden_path.lexically_relative(base);
    if (relative.empty() || *relative.begin() == "..") {
      throw core::JsonError("World map path leaves the package");
    }
    identity.runtime_map_sha256 = entry.at("sha256").as_string();
    identity.garden_source = entry.at("source").as_string();
    if (identity.runtime_map_sha256.size() != 64) {
      throw core::JsonError("Garden map has no compiled digest");
    }
    identity.garden = std::make_shared<world::GardenMap>(
        world::GardenMap::load(identity.garden_path, identity.runtime_map_sha256));
    if (identity.garden->map_id() != (rift ? "br/main" : "garden") ||
        identity.garden->source_sha256() != entry.at("sourceSha256").as_string()) {
      throw core::JsonError("Garden map identity differs from its index");
    }
  }
  if (!identity.garden) throw core::JsonError("The current world index has no enabled Garden");
  identity.intervals = identity.rules.intervals();
  identity.max_catch_up_steps = identity.rules.max_catch_up_steps();
  // Constructing the scheduler here rejects a rules package whose cadence
  // cannot be scheduled before the host starts listening.
  (void)core::FixedScheduler(identity.intervals, identity.max_catch_up_steps);
  return identity;
}

std::string startup_record(const StartupIdentity& identity) {
  const auto& build = catalog::build_info();
  const auto mapping = identity.rules.coordinate_mapping();
  std::ostringstream out;
  out << "{\"event\":\"startup\""
      << ",\"build\":" << core::quote_json(identity.client.build);
  write_world_identity(out, identity);
  out << ",\"revisionSource\":" << core::quote_json(build.revision_source)
      << ",\"buildType\":" << core::quote_json(build.build_type)
      << ",\"compiler\":" << core::quote_json(build.compiler)
      << ",\"client\":{\"build\":" << core::quote_json(identity.client.build)
      << ",\"manifest\":" << core::quote_json(identity.client.manifest)
      << ",\"manifestSha256\":" << core::quote_json(identity.client.manifest_sha256)
      << ",\"verifiedBy\":" << core::quote_json(identity.client.verified_by) << '}'
      << ",\"rules\":{\"schema\":" << core::quote_json(identity.rules.identity().schema)
      << ",\"id\":" << core::quote_json(identity.rules.identity().id)
      << ",\"version\":" << core::quote_json(identity.rules.identity().version)
      << ",\"sha256\":" << core::quote_json(identity.rules.identity().sha256)
      << ",\"parameters\":{";
  bool first = true;
  for (const auto& [name, parameter] : identity.rules.parameters()) {
    if (!first) {
      out << ',';
    }
    first = false;
    out << core::quote_json(name)
        << ":{\"value\":" << (parameter.value ? number(*parameter.value) : "null")
        << ",\"unit\":" << core::quote_json(parameter.unit)
        << ",\"status\":" << core::quote_json(parameter.status) << '}';
  }
  out << "}}"
      << ",\"map\":{\"schema\":\"world.compiled-map/1\""
      << ",\"id\":" << core::quote_json(identity.garden->map_id())
      << ",\"version\":" << core::quote_json(identity.client.build)
      << ",\"sha256\":" << core::quote_json(identity.runtime_map_sha256)
      << ",\"status\":\"compiled\""
      << ",\"source\":{\"path\":" << core::quote_json(identity.garden_source)
      << ",\"sha256\":" << core::quote_json(identity.garden->source_sha256())
      << "},\"compiledSha256\":" << core::quote_json(identity.runtime_map_sha256)
      << ",\"collisionPolygons\":" << identity.garden->collision_shapes().size()
      << ",\"playableRegion\":{\"minX\":" << identity.garden->playable_region().min_x
      << ",\"minY\":" << identity.garden->playable_region().min_y
      << ",\"maxX\":" << identity.garden->playable_region().max_x
      << ",\"maxY\":" << identity.garden->playable_region().max_y << '}'
      << '}' << ",\"catalog\":{\"schema\":" << core::quote_json(identity.content->schema())
      << ",\"version\":" << core::quote_json(identity.content->version())
      << ",\"sha256\":" << core::quote_json(identity.content->sha256())
      << ",\"petals\":" << identity.content->petal_count()
      << ",\"mobs\":" << identity.content->mob_count()
      << ",\"exportedMobs\":" << identity.content->exported_mob_count() << '}'
      << ",\"coordinateScale\":{\"tileToSimulation\":"
      << core::quote_json(core::scale_status_name(mapping.tile_to_sim_scale.status))
      << ",\"simulationToWire\":"
      << core::quote_json(core::scale_status_name(mapping.sim_to_wire_scale.status)) << '}'
      << ",\"simulation\":{\"stepMs\":" << milliseconds_field(identity.intervals.simulation_step)
      << ",\"publishMs\":" << milliseconds_field(identity.intervals.publish)
      << ",\"maxCatchUpSteps\":" << identity.max_catch_up_steps << '}'
      << ",\"paths\":{\"client\":" << core::quote_json(identity.client_path.string())
      << ",\"rules\":" << core::quote_json(identity.rules_path.string())
      << ",\"map\":" << core::quote_json(identity.garden_path.string())
      << ",\"catalog\":" << core::quote_json(identity.catalog_path.string()) << "}}";
  return out.str();
}

std::string health_record(const StartupIdentity& identity, const HealthMetrics& metrics) {
  const auto& build = catalog::build_info();
  const auto& runtime = runtime_info();
  std::ostringstream out;
  out << "{\"build\":" << core::quote_json(identity.client.build)
      << ",\"buildTime\":" << core::quote_json(build.build_time)
      << ",\"buildType\":" << core::quote_json(build.build_type)
      << ",\"compiler\":" << core::quote_json(build.compiler) << ",\"sourceSha256\":{";
  bool first = true;
  for (const auto& source : build.source_sha256) {
    if (!first) {
      out << ',';
    }
    first = false;
    out << core::quote_json(source.path) << ':' << core::quote_json(source.sha256);
  }
  out << "},\"environment\":{\"os\":" << core::quote_json(runtime.os)
      << ",\"osRelease\":" << core::quote_json(runtime.os_release)
      << ",\"osVersion\":" << core::quote_json(runtime.os_version)
      << ",\"architecture\":" << core::quote_json(runtime.architecture)
      << "},\"cpu\":" << cpu_record(metrics.cpu) << ",\"worldThreads\":"
      << (metrics.world_threads ? std::to_string(metrics.world_threads) : "null")
      << ",\"worldWorkerThreads\":" << metrics.world_worker_threads;
  write_world_identity(out, identity);
  out << ",\"rules\":{\"id\":" << core::quote_json(identity.rules.identity().id)
      << ",\"version\":" << core::quote_json(identity.rules.identity().version)
      << ",\"sha256\":" << core::quote_json(identity.rules.identity().sha256) << '}'
      << ",\"map\":{\"id\":" << core::quote_json(identity.garden->map_id())
      << ",\"version\":" << core::quote_json(identity.client.build)
      << ",\"sha256\":" << core::quote_json(identity.runtime_map_sha256)
      << ",\"status\":\"compiled\",\"collisionPolygons\":"
      << identity.garden->collision_shapes().size()
      << "},\"catalog\":{\"version\":" << core::quote_json(identity.content->version())
      << ",\"sha256\":" << core::quote_json(identity.content->sha256())
      << ",\"petals\":" << identity.content->petal_count()
      << ",\"mobs\":" << identity.content->mob_count() << "}}";
  return out.str();
}

std::string performance_record(const HealthMetrics& metrics, const TimingSummary& tick,
                               const TimingSummary& publish, const LoopTimingSummary& loop,
                               const PhaseSummary& phases) {
  std::string maps;
  for (const auto& [route, summary] : phases.maps) {
    if (!maps.empty()) {
      maps += ',';
    }
    maps += core::quote_json(route) + ":" + timing_record(summary);
  }
  return "{\"windowMs\":" +
         std::to_string(
             std::chrono::duration_cast<std::chrono::milliseconds>(TimingWindow::window).count()) +
         ",\"sampleLimit\":" + std::to_string(TimingWindow::sample_limit) + ",\"worldThreads\":" +
         (metrics.world_threads ? std::to_string(metrics.world_threads) : "null") +
         ",\"worldWorkerThreads\":" + std::to_string(metrics.world_worker_threads) +
         ",\"cpu\":" + cpu_record(metrics.cpu) + ",\"tick\":" + timing_record(tick) +
         ",\"publish\":" + timing_record(publish) + ",\"cycle\":" + timing_record(loop.cycle) +
         ",\"tickInterval\":" + timing_record(loop.tick_interval) +
         ",\"scheduleDelay\":" + timing_record(loop.schedule_delay) +
         ",\"slowestPipelineCycle\":" + cycle_record(loop.slowest_pipeline_cycle) +
         ",\"databaseCallbacks\":" + timing_record(phases.database) +
         ",\"publishProfileRead\":" + timing_record(phases.profile_read) +
         ",\"worldProjection\":" + timing_record(phases.world_projection) +
         ",\"delivery\":" + timing_record(phases.delivery) +
         ",\"publishControl\":" + timing_record(phases.publish_control) +
         ",\"snapshotFreeze\":" + timing_record(phases.freeze) +
         ",\"snapshotRelease\":" + timing_record(phases.snapshot_release) +
         ",\"simulationCallbackWait\":" + timing_record(phases.callback_wait) +
         ",\"boundaryRequestWait\":" + timing_record(phases.boundary_wait) +
         ",\"pipeline\":{\"enabled\":" + (metrics.tick_publish_pipeline ? "true" : "false") +
         ",\"snapshotWorlds\":" + std::to_string(phases.snapshot_worlds) +
         ",\"snapshotEntities\":" + std::to_string(phases.snapshot_entities) +
         ",\"snapshotOwnedBytesEstimate\":" + std::to_string(phases.snapshot_bytes) +
         ",\"boundaryQueuePeak\":" + std::to_string(phases.boundary_queue_peak) + "}" +
         ",\"aoi\":" + timing_record(phases.aoi) +
         ",\"snapshotEncoding\":" + timing_record(phases.encoding) + ",\"maps\":{" + maps + "}}";
}

}  // namespace florr::app
