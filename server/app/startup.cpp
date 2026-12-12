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
constexpr char hex_digits[] = "0123456789abcdef";

std::string quote(std::string_view value) {
  std::string out;
  out.reserve(value.size() + 2);
  out.push_back('"');
  for (const char raw : value) {
    const auto byte = static_cast<unsigned char>(raw);
    switch (byte) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\b':
        out += "\\b";
        break;
      case '\f':
        out += "\\f";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\r':
        out += "\\r";
        break;
      case '\t':
        out += "\\t";
        break;
      default:
        if (byte < 0x20) {
          out += "\\u00";
          out.push_back(hex_digits[byte >> 4]);
          out.push_back(hex_digits[byte & 15]);
        } else {
          out.push_back(raw);
        }
        break;
    }
  }
  out.push_back('"');
  return out;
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
  out << "{\"model\":" << quote(runtime.cpu_model) << ",\"logicalCores\":"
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

StartupIdentity load_identity(const std::filesystem::path& data_root) {
  StartupIdentity identity;
  identity.client_path = data_root / "client.json";
  identity.rules_path = data_root / "rules" / "rules.json";
  identity.map_path = data_root / "maps" / "garden.package.json";
  identity.catalog_path = data_root / "catalog" / "catalog.json";
  identity.client = catalog::ClientSnapshot::load(identity.client_path);
  identity.rules = catalog::RulesPackage::load(identity.rules_path);
  identity.map = catalog::MapPackage::load(identity.map_path);
  identity.content =
      std::make_shared<world::WorldCatalog>(world::WorldCatalog::load(identity.catalog_path));
  if (!identity.map.compiled_path || !identity.map.compiled_sha256) {
    throw core::JsonError("The Garden map package has no compiled asset");
  }
  const auto compiled_path = identity.map_path.parent_path() / *identity.map.compiled_path;
  identity.garden = std::make_shared<world::GardenMap>(
      world::GardenMap::load(compiled_path, *identity.map.compiled_sha256));
  identity.runtime_map_sha256 = *identity.map.compiled_sha256;
  const auto world_index_path = data_root / "maps" / "index.json";
  identity.world_index_path = world_index_path;
  if (std::filesystem::exists(world_index_path)) {
    const auto index_bytes = core::read_text_file(world_index_path, 8 * 1024 * 1024);
    identity.world_index_sha256 = core::sha256_hex(index_bytes);
    const auto world_index = core::parse_json(index_bytes);
    identity.world_resource_count = world_index.at("maps").size();
    for (const auto& entry : world_index.at("maps").items()) {
      if (entry.at("enabled").as_bool()) {
        ++identity.enabled_map_count;
      }
      if (entry.at("mapId").as_string() == "garden" && entry.at("enabled").as_bool()) {
        identity.runtime_map_sha256 = entry.at("sha256").as_string();
        identity.garden = std::make_shared<world::GardenMap>(world::GardenMap::load(
            world_index_path.parent_path() / entry.at("compiled").as_string(),
            entry.at("sha256").as_string()));
      }
    }
  }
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
      << ",\"build\":" << quote(identity.client.build)
      << ",\"worldMaps\":{\"index\":" << quote(identity.world_index_path.string())
      << ",\"sha256\":" << quote(identity.world_index_sha256)
      << ",\"gardenCompiledSha256\":" << quote(identity.runtime_map_sha256)
      << ",\"resources\":" << identity.world_resource_count
      << ",\"enabled\":" << identity.enabled_map_count << '}'
      << ",\"revision\":" << quote(build.revision)
      << ",\"revisionDirty\":" << (build.revision_dirty ? "true" : "false")
      << ",\"revisionSource\":" << quote(build.revision_source)
      << ",\"buildType\":" << quote(build.build_type) << ",\"compiler\":" << quote(build.compiler)
      << ",\"client\":{\"build\":" << quote(identity.client.build)
      << ",\"manifest\":" << quote(identity.client.manifest)
      << ",\"manifestSha256\":" << quote(identity.client.manifest_sha256)
      << ",\"verifiedBy\":" << quote(identity.client.verified_by) << '}'
      << ",\"rules\":{\"schema\":" << quote(identity.rules.identity().schema)
      << ",\"id\":" << quote(identity.rules.identity().id)
      << ",\"version\":" << quote(identity.rules.identity().version)
      << ",\"sha256\":" << quote(identity.rules.identity().sha256) << ",\"parameters\":{";
  bool first = true;
  for (const auto& [name, parameter] : identity.rules.parameters()) {
    if (!first) {
      out << ',';
    }
    first = false;
    out << quote(name) << ":{\"value\":" << (parameter.value ? number(*parameter.value) : "null")
        << ",\"unit\":" << quote(parameter.unit) << ",\"status\":" << quote(parameter.status)
        << '}';
  }
  out << "}}"
      << ",\"map\":{\"schema\":" << quote(identity.map.identity.schema)
      << ",\"id\":" << quote(identity.map.identity.id)
      << ",\"version\":" << quote(identity.map.identity.version)
      << ",\"sha256\":" << quote(identity.map.identity.sha256)
      << ",\"status\":" << quote(identity.map.status)
      << ",\"source\":{\"path\":" << quote(identity.map.source_path)
      << ",\"sha256\":" << quote(identity.map.source_sha256)
      << ",\"bytes\":" << identity.map.source_bytes << "},\"compiledSha256\":";
  if (identity.map.compiled_sha256) {
    out << quote(identity.runtime_map_sha256);
  } else {
    out << "null";
  }
  out << ",\"collisionPolygons\":"
      << (identity.garden ? identity.garden->collision_shapes().size() : 0)
      << ",\"playableRegion\":{\"minX\":"
      << (identity.garden ? identity.garden->playable_region().min_x : 0)
      << ",\"minY\":" << (identity.garden ? identity.garden->playable_region().min_y : 0)
      << ",\"maxX\":" << (identity.garden ? identity.garden->playable_region().max_x : 0)
      << ",\"maxY\":" << (identity.garden ? identity.garden->playable_region().max_y : 0) << '}'
      << '}' << ",\"catalog\":{\"schema\":" << quote(identity.content->schema())
      << ",\"version\":" << quote(identity.content->version())
      << ",\"sha256\":" << quote(identity.content->sha256())
      << ",\"petals\":" << identity.content->petal_count()
      << ",\"mobs\":" << identity.content->mob_count()
      << ",\"exportedMobs\":" << identity.content->exported_mob_count() << '}'
      << ",\"coordinateScale\":{\"tileToSimulation\":"
      << quote(core::scale_status_name(mapping.tile_to_sim_scale.status))
      << ",\"simulationToWire\":"
      << quote(core::scale_status_name(mapping.sim_to_wire_scale.status)) << '}'
      << ",\"simulation\":{\"stepMs\":" << milliseconds_field(identity.intervals.simulation_step)
      << ",\"publishMs\":" << milliseconds_field(identity.intervals.publish)
      << ",\"aiMs\":" << milliseconds_field(identity.intervals.ai)
      << ",\"saveBatchMs\":" << milliseconds_field(identity.intervals.save_batch)
      << ",\"maxCatchUpSteps\":" << identity.max_catch_up_steps << '}'
      << ",\"paths\":{\"client\":" << quote(identity.client_path.string())
      << ",\"rules\":" << quote(identity.rules_path.string())
      << ",\"map\":" << quote(identity.map_path.string())
      << ",\"catalog\":" << quote(identity.catalog_path.string()) << "}}";
  return out.str();
}

std::string health_record(const StartupIdentity& identity, const HealthMetrics& metrics) {
  const auto& build = catalog::build_info();
  const auto& runtime = runtime_info();
  std::ostringstream out;
  out << "{\"build\":" << quote(identity.client.build) << ",\"stage\":\"W3.1-W3.6\""
      << ",\"buildTime\":" << quote(build.build_time)
      << ",\"buildType\":" << quote(build.build_type) << ",\"compiler\":" << quote(build.compiler)
      << ",\"sourceSha256\":{";
  bool first = true;
  for (const auto& source : build.source_sha256) {
    if (!first) {
      out << ',';
    }
    first = false;
    out << quote(source.path) << ':' << quote(source.sha256);
  }
  out << "},\"environment\":{\"os\":" << quote(runtime.os)
      << ",\"osRelease\":" << quote(runtime.os_release)
      << ",\"osVersion\":" << quote(runtime.os_version)
      << ",\"architecture\":" << quote(runtime.architecture)
      << "},\"cpu\":" << cpu_record(metrics.cpu) << ",\"worldThreads\":"
      << (metrics.world_threads ? std::to_string(metrics.world_threads) : "null")
      << ",\"worldWorkerThreads\":" << metrics.world_worker_threads
      << ",\"worldMaps\":{\"index\":" << quote(identity.world_index_path.string())
      << ",\"sha256\":" << quote(identity.world_index_sha256)
      << ",\"gardenCompiledSha256\":" << quote(identity.runtime_map_sha256)
      << ",\"resources\":" << identity.world_resource_count
      << ",\"enabled\":" << identity.enabled_map_count << '}'
      << ",\"revision\":" << quote(build.revision)
      << ",\"revisionDirty\":" << (build.revision_dirty ? "true" : "false")
      << ",\"rules\":{\"id\":" << quote(identity.rules.identity().id)
      << ",\"version\":" << quote(identity.rules.identity().version)
      << ",\"sha256\":" << quote(identity.rules.identity().sha256) << '}'
      << ",\"map\":{\"id\":" << quote(identity.map.identity.id)
      << ",\"version\":" << quote(identity.map.identity.version)
      << ",\"sha256\":" << quote(identity.map.identity.sha256)
      << ",\"status\":" << quote(identity.map.status) << ",\"collisionPolygons\":"
      << (identity.garden ? identity.garden->collision_shapes().size() : 0)
      << "},\"catalog\":{\"version\":" << quote(identity.content->version())
      << ",\"sha256\":" << quote(identity.content->sha256())
      << ",\"petals\":" << identity.content->petal_count()
      << ",\"mobs\":" << identity.content->mob_count() << "}}";
  return out.str();
}

std::string performance_record(const HealthMetrics& metrics, const TimingSummary& tick,
                               const TimingSummary& publish, const LoopTimingSummary& loop) {
  return "{\"windowMs\":" +
         std::to_string(
             std::chrono::duration_cast<std::chrono::milliseconds>(TimingWindow::window).count()) +
         ",\"sampleLimit\":" + std::to_string(TimingWindow::sample_limit) + ",\"worldThreads\":" +
         (metrics.world_threads ? std::to_string(metrics.world_threads) : "null") +
         ",\"worldWorkerThreads\":" + std::to_string(metrics.world_worker_threads) +
         ",\"cpu\":" + cpu_record(metrics.cpu) + ",\"tick\":" + timing_record(tick) +
         ",\"publish\":" + timing_record(publish) + ",\"cycle\":" + timing_record(loop.cycle) +
         ",\"tickInterval\":" + timing_record(loop.tick_interval) +
         ",\"scheduleDelay\":" + timing_record(loop.schedule_delay) + "}";
}

}  // namespace florr::app
