#include "catalog/package.hpp"

#include "core/hash.hpp"
#include "core/json.hpp"

#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace florr::catalog {
namespace {
constexpr std::size_t maximum_package_bytes = 1024 * 1024;

bool is_hex(std::string_view value, std::size_t length) {
  if (value.size() != length) {
    return false;
  }
  for (const auto digit : value) {
    const bool lower = digit >= '0' && digit <= '9';
    const bool alpha = digit >= 'a' && digit <= 'f';
    const bool upper = digit >= 'A' && digit <= 'F';
    if (!lower && !alpha && !upper) {
      return false;
    }
  }
  return true;
}

std::string require_string(const core::JsonValue& object, std::string_view key,
                           std::size_t maximum = 512) {
  const auto& value = object.at(key);
  if (!value.is_string()) {
    throw core::JsonError("Field must be a string: " + std::string(key));
  }
  const auto& text = value.as_string();
  if (text.empty() || text.size() > maximum) {
    throw core::JsonError("Field has an invalid length: " + std::string(key));
  }
  return text;
}

std::string require_hex(const core::JsonValue& object, std::string_view key,
                        std::size_t length) {
  auto value = require_string(object, key, length);
  if (!is_hex(value, length)) {
    throw core::JsonError("Field is not a hexadecimal identity: " + std::string(key));
  }
  return value;
}

core::JsonValue parse_package(const std::filesystem::path& path, std::string& text) {
  text = core::read_text_file(path, maximum_package_bytes);
  return core::parse_json(text);
}

struct LoadedPackage {
  core::JsonValue root;
  std::string text;
};

LoadedPackage open_package(const std::filesystem::path& path, std::string_view schema) {
  LoadedPackage loaded;
  loaded.root = parse_package(path, loaded.text);
  if (!loaded.root.is_object()) {
    throw core::JsonError("Package root must be an object: " + path.string());
  }
  const auto actual = require_string(loaded.root, "schema", 64);
  if (actual != schema) {
    throw core::JsonError("Unsupported package schema '" + actual + "' in " + path.string());
  }
  return loaded;
}
}  // namespace

RulesPackage RulesPackage::load(const std::filesystem::path& path) {
  auto loaded = open_package(path, "world.rules/1");
  RulesPackage package;
  package.identity_.schema = require_string(loaded.root, "schema", 64);
  package.identity_.id = require_string(loaded.root, "packageId", 64);
  package.identity_.version = require_string(loaded.root, "version", 64);
  package.identity_.sha256 = core::sha256_hex(loaded.text);

  const auto& declared = loaded.root.at("parameters");
  if (!declared.is_object()) {
    throw core::JsonError("Rule parameters must be an object");
  }
  for (const auto& [name, entry] : declared.members()) {
    if (!entry.is_object()) {
      throw core::JsonError("Rule parameter must be an object: " + name);
    }
    Parameter parameter;
    parameter.unit = require_string(entry, "unit", 32);
    parameter.status = require_string(entry, "status", 32);
    if (parameter.status != "UNKNOWN" && parameter.status != "LOCAL-CHOICE" &&
        parameter.status != "MEASURED") {
      throw core::JsonError("Unknown rule parameter status: " + parameter.status);
    }
    const auto& raw = entry.at("value");
    if (raw.is_null()) {
      if (parameter.status != "UNKNOWN") {
        throw core::JsonError("Only UNKNOWN parameters may have a null value: " + name);
      }
    } else {
      if (!raw.is_number()) {
        throw core::JsonError("Rule parameter value must be a number: " + name);
      }
      if (parameter.status == "UNKNOWN") {
        throw core::JsonError("UNKNOWN parameter carries a numeric value: " + name);
      }
      parameter.value = raw.as_number();
    }
    if (const auto* note = entry.find("note"); note != nullptr) {
      if (!note->is_string()) {
        throw core::JsonError("Rule parameter note must be a string: " + name);
      }
      parameter.note = note->as_string();
    }
    if (const auto* evidence = entry.find("evidence"); evidence != nullptr) {
      if (!evidence->is_string()) {
        throw core::JsonError("Rule parameter evidence must be a string: " + name);
      }
      parameter.evidence = evidence->as_string();
    }
    if (parameter.status == "LOCAL-CHOICE" && parameter.note.empty()) {
      throw core::JsonError("LOCAL-CHOICE parameter needs a rationale: " + name);
    }
    if (parameter.status == "MEASURED" && parameter.evidence.empty()) {
      throw core::JsonError("MEASURED parameter needs evidence: " + name);
    }
    package.parameters_.emplace(name, std::move(parameter));
  }

  constexpr std::array required{
      std::pair{"simulation.stepMs", "ms"},
      std::pair{"publish.intervalMs", "ms"},
      std::pair{"simulation.maxCatchUpSteps", "steps"},
  };
  for (const auto& [name, unit] : required) {
    const auto& parameter = package.parameter(name);
    if (parameter.unit != unit) {
      throw core::JsonError("Rule parameter unit mismatch: " + std::string(name));
    }
  }

  if (const auto* unknowns = loaded.root.find("unknowns"); unknowns != nullptr) {
    if (!unknowns->is_array()) {
      throw core::JsonError("Rule unknowns must be an array");
    }
    for (const auto& entry : unknowns->items()) {
      if (!entry.is_string() || entry.as_string().empty()) {
        throw core::JsonError("Rule unknown entry must be a non-empty string");
      }
      package.unknowns_.push_back(entry.as_string());
    }
  }
  return package;
}

const Parameter& RulesPackage::parameter(std::string_view name) const {
  const auto found = parameters_.find(name);
  if (found == parameters_.end()) {
    throw core::JsonError("Missing rule parameter: " + std::string(name));
  }
  return found->second;
}

double RulesPackage::numeric_parameter(std::string_view name) const {
  const auto& found = parameter(name);
  if (!found.value) {
    throw core::JsonError("Rule parameter is not numerically established: " +
                          std::string(name));
  }
  return *found.value;
}

core::Intervals RulesPackage::intervals() const {
  const auto milliseconds_of = [this](std::string_view name) {
    const auto value = numeric_parameter(name);
    if (!std::isfinite(value) || value < 1 || value > 86'400'000 ||
        std::trunc(value) != value) {
      throw core::JsonError("Rule interval must be a positive whole millisecond value: " +
                            std::string(name));
    }
    return core::milliseconds(static_cast<std::int64_t>(value));
  };
  core::Intervals intervals;
  intervals.simulation_step = milliseconds_of("simulation.stepMs");
  intervals.publish = milliseconds_of("publish.intervalMs");
  return intervals;
}

std::uint32_t RulesPackage::max_catch_up_steps() const {
  const auto value = numeric_parameter("simulation.maxCatchUpSteps");
  if (!std::isfinite(value) || value < 1 || value > 10'000 || std::trunc(value) != value) {
    throw core::JsonError("simulation.maxCatchUpSteps must be a whole number in [1, 10000]");
  }
  return static_cast<std::uint32_t>(value);
}

core::CoordinateMapping RulesPackage::coordinate_mapping() const {
  const auto scale_of = [this](std::string_view name) {
    const auto& declared = parameter(name);
    const auto status = core::scale_status_from_name(declared.status);
    if (!status) {
      throw core::JsonError("Unknown scale status for " + std::string(name));
    }
    if (*status == core::ScaleStatus::unknown) {
      return core::unknown_scale(declared.note);
    }
    if (!declared.value) {
      throw core::JsonError("Scale has a status but no value: " + std::string(name));
    }
    if (*status == core::ScaleStatus::measured) {
      return core::measured_scale(*declared.value, declared.evidence);
    }
    return core::local_choice_scale(*declared.value, declared.note);
  };
  core::CoordinateMapping mapping;
  mapping.tile_to_sim_scale = scale_of("coordinates.tileToSimulationUnits");
  mapping.sim_to_wire_scale = scale_of("coordinates.simulationToWireUnits");
  return mapping;
}

ClientSnapshot ClientSnapshot::load(const std::filesystem::path& path) {
  auto loaded = open_package(path, "world.client-snapshot/1");
  ClientSnapshot snapshot;
  snapshot.build = require_hex(loaded.root, "build", 40);
  snapshot.manifest = require_string(loaded.root, "manifest", 1024);
  snapshot.manifest_sha256 = require_hex(loaded.root, "manifestSha256", 64);
  snapshot.verified_by = require_string(loaded.root, "verifiedBy", 256);
  return snapshot;
}

}  // namespace florr::catalog
