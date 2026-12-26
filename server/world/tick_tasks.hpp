#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace florr::world {

// Synchronous: all blocks finish before the caller mutates the next phase's state.
// Direct simulation and replay use the inline path.
struct TickTasks {
  using Block = std::function<void(std::size_t)>;
  std::function<void(std::size_t, const Block&)> dispatch;

  template <typename Visit>
  void for_each(std::size_t count, std::size_t grain, Visit visit) const {
    if (!dispatch || count < 2 * grain) {
      for (std::size_t i = 0; i < count; ++i) visit(i);
      return;
    }
    dispatch((count + grain - 1) / grain, [&](std::size_t block) {
      const auto begin = block * grain;
      const auto end = std::min(begin + grain, count);
      for (auto i = begin; i < end; ++i) visit(i);
    });
  }

  // Writes stay local to a block; the caller commits the results in slot order.
  template <typename Result, typename Visit>
  std::vector<Result> collect(std::size_t count, std::size_t grain, Visit visit) const {
    if (!count) return {};
    // The router drains fewer than four blocks inline.
    if (!dispatch || count <= 3 * grain) grain = count;
    std::vector<Result> results((count + grain - 1) / grain);
    for_each(results.size(), 1, [&](std::size_t i) {
      // Keep frequently updated vector sizes off other workers' cache lines.
      Result result{};
      const auto end = std::min(count, (i + 1) * grain);
      for (auto slot = i * grain; slot < end; ++slot) visit(slot, result);
      results[i] = std::move(result);
    });
    return results;
  }
};

}  // namespace florr::world
