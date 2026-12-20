#include "app/world_router.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

using namespace florr;

int main() {
  try {
    const std::filesystem::path root = WORLD_SOURCE_ROOT;
    const auto catalog = std::make_shared<const world::WorldCatalog>(
        world::WorldCatalog::load(root / "data/catalog/catalog.json"));
    world::WorldInstance primary{
        core::WorldInstanceId(1),
        world::GardenMap::load(root / "data/maps/world/garden.compiled.json"), 19, catalog};
    constexpr core::AccountId observer{17};
    constexpr std::size_t confirmations = 4096;
    for (const bool same_account : {false, true}) {
      for (const std::size_t history : {0, 1024, 7713, 16384}) {
        app::WorldRouter router(primary, catalog, 1);
        for (std::size_t i = 0; i < history; ++i) {
          const auto account = same_account ? observer : core::AccountId(100 + i % 128);
          const auto result =
              router.transfer(account, {}, {}, "garden", "", "history-" + std::to_string(i));
          if (result.phase != app::TransferPhase::rejected || result.replayed) {
            throw std::runtime_error("History fixture did not retain a rejected transfer");
          }
        }
        for (std::size_t i = 0; i < 256; ++i) {
          router.confirm_projection(observer, primary);
        }
        const auto started = std::chrono::steady_clock::now();
        for (std::size_t i = 0; i < confirmations; ++i) {
          router.confirm_projection(observer, primary);
        }
        const auto elapsed = std::chrono::steady_clock::now() - started;
        const auto retained = std::min(history, app::WorldRouter::transfer_history_limit);
        if (router.operations().size() != retained) {
          throw std::runtime_error("Confirmation changed retained transfer history");
        }
        const auto total_ms = std::chrono::duration<double, std::milli>(elapsed).count();
        std::cout << "{\"historyScope\":\"" << (same_account ? "same-account" : "other-accounts")
                  << "\",\"history\":" << history << ",\"retained\":" << retained
                  << ",\"confirmations\":" << confirmations << ",\"totalMs\":" << total_ms
                  << ",\"confirmMeanUs\":" << total_ms * 1000 / confirmations << "}" << std::endl;
      }
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
