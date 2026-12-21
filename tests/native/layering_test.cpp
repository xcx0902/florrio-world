#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Enforces the server's one-way module dependency rule:
//
//   net -> app -> auth/sim/world/store
//   app <-> wire  (through explicit DTOs only)
//   wire reads the frozen snapshot; it never writes authoritative inventory
//   sim/world never read browser memory, an opcode, or a wire parser
//
// The check is on project includes only ("core/...", "wire/...", and so on);
// standard and third-party headers are not governed here.
namespace {
int failures{};

struct Layer {
  std::set<std::string> may_include;
};

const std::map<std::string, Layer>& layers() {
  static const std::map<std::string, Layer> value{
      {"core", {{"core"}}},
      {"sim", {{"core", "sim"}}},
      {"world", {{"core", "sim", "world"}}},
      {"catalog", {{"core", "catalog"}}},
      {"store", {{"core", "store"}}},
      {"auth", {{"auth", "core"}}},
      {"wire", {{"core", "wire"}}},
      {"app", {{"app", "auth", "catalog", "core", "sim", "store", "wire", "world"}}},
      {"net", {{"app", "auth", "catalog", "core", "net", "sim", "store", "wire", "world"}}},
  };
  return value;
}

std::string layer_of(const std::string& relative) {
  // relative is like "server/core/bytes.hpp" or "server/net/dev_routes.hpp".
  const auto slash = relative.find('/', std::string("server/").size());
  if (slash == std::string::npos) {
    return {};
  }
  return relative.substr(std::string("server/").size(),
                         slash - std::string("server/").size());
}

std::vector<std::string> project_includes(const std::filesystem::path& path) {
  std::ifstream input(path);
  if (!input) {
    throw std::runtime_error("Cannot read " + path.string());
  }
  std::vector<std::string> includes;
  std::string line;
  while (std::getline(input, line)) {
    const auto trimmed = line.find_first_not_of(" \t");
    if (trimmed == std::string::npos) {
      continue;
    }
    const auto directive = line.substr(trimmed);
    if (!directive.starts_with("#include \"")) {
      continue;
    }
    const auto closing = directive.find('"', 10);
    if (closing == std::string::npos) {
      continue;
    }
    includes.push_back(directive.substr(10, closing - 10));
  }
  return includes;
}

bool is_project_header(const std::string& include) {
  const auto slash = include.find('/');
  if (slash == std::string::npos) {
    return false;
  }
  return layers().contains(include.substr(0, slash));
}
}  // namespace

int main() {
  try {
    const std::filesystem::path root = WORLD_SOURCE_ROOT;
    const auto server = root / "server";
    if (!std::filesystem::is_directory(server)) {
      std::cerr << "FAIL missing server directory\n";
      return 1;
    }
    std::size_t scanned = 0;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(server)) {
      if (!entry.is_regular_file()) {
        continue;
      }
      const auto extension = entry.path().extension().string();
      if (extension != ".hpp" && extension != ".cpp") {
        continue;
      }
      const auto relative = std::filesystem::relative(entry.path(), root).generic_string();
      if (relative.find("server/.DS_Store") != std::string::npos) {
        continue;
      }
      const auto layer = layer_of(relative);
      const auto found = layers().find(layer);
      if (found == layers().end()) {
        std::cerr << "FAIL unknown layer for " << relative << '\n';
        ++failures;
        continue;
      }
      ++scanned;
      for (const auto& include : project_includes(entry.path())) {
        if (!is_project_header(include)) {
          continue;
        }
        const auto target = include.substr(0, include.find('/'));
        if (!found->second.may_include.contains(target)) {
          std::cerr << "FAIL " << relative << " (layer " << layer << ") includes \"" << include
                    << "\" (layer " << target << ")\n";
          ++failures;
        }
      }
    }

    if (scanned < 20) {
      std::cerr << "FAIL only " << scanned << " files scanned; the layering check is not covering "
                << "the tree\n";
      ++failures;
    }

    // A simulation header must never reach the wire layer, which is the rule
    // that lets the world survive a client build change.
    const auto authority = root / "server/sim/authority.hpp";
    for (const auto& include : project_includes(authority)) {
      if (include.starts_with("wire/")) {
        std::cerr << "FAIL sim/authority.hpp reaches the wire layer\n";
        ++failures;
      }
    }
    std::cout << "layering passed over " << scanned << " source files\n";
  } catch (const std::exception& error) {
    std::cerr << "layering test threw: " << error.what() << '\n';
    return 1;
  }
  return failures == 0 ? 0 : 1;
}
