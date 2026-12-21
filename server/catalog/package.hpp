#pragma once

#include "core/clock.hpp"
#include "core/coordinates.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace florr::catalog {

struct PackageIdentity {
  std::string schema;
  std::string id;
  std::string version;
  std::string sha256;
};

// One declared rule parameter. A parameter may be explicitly UNKNOWN, in which
// case it has no numeric value and runtime code must refuse to use it instead
// of substituting zero.
struct Parameter {
  std::optional<double> value;
  std::string unit;
  std::string status;  // UNKNOWN | LOCAL-CHOICE | MEASURED
  std::string note;
  std::string evidence;
};

class RulesPackage {
 public:
  [[nodiscard]] static RulesPackage load(const std::filesystem::path& path);

  [[nodiscard]] const PackageIdentity& identity() const { return identity_; }
  [[nodiscard]] const std::map<std::string, Parameter, std::less<>>& parameters() const {
    return parameters_;
  }
  [[nodiscard]] const Parameter& parameter(std::string_view name) const;
  [[nodiscard]] double numeric_parameter(std::string_view name) const;
  [[nodiscard]] const std::vector<std::string>& unknowns() const { return unknowns_; }

  [[nodiscard]] core::Intervals intervals() const;
  [[nodiscard]] std::uint32_t max_catch_up_steps() const;
  [[nodiscard]] core::CoordinateMapping coordinate_mapping() const;

 private:
  PackageIdentity identity_;
  std::map<std::string, Parameter, std::less<>> parameters_;
  std::vector<std::string> unknowns_;
};

struct ClientSnapshot {
  std::string build;
  std::string manifest;
  std::string manifest_sha256;
  std::string verified_by;

  [[nodiscard]] static ClientSnapshot load(const std::filesystem::path& path);
};

}  // namespace florr::catalog
