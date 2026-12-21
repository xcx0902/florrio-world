#pragma once

#include <chrono>
#include <cstdint>
#include <stdexcept>

namespace florr::core {

using Nanoseconds = std::int64_t;

[[nodiscard]] constexpr Nanoseconds milliseconds(std::int64_t value) {
  return value * 1'000'000;
}

// Separate real-world clock for deadlines that must survive a paused or
// suspended process (daily challenge, shop rotation, credential expiry).
class WallClock {
 public:
  virtual ~WallClock() = default;
  [[nodiscard]] virtual std::int64_t unix_milliseconds() const = 0;
};

class SystemWallClock final : public WallClock {
 public:
  [[nodiscard]] std::int64_t unix_milliseconds() const override {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
  }
};

class ManualWallClock final : public WallClock {
 public:
  explicit ManualWallClock(std::int64_t start = 0) : now_(start) {}
  [[nodiscard]] std::int64_t unix_milliseconds() const override { return now_; }
  void advance(std::int64_t amount) { now_ += amount; }

 private:
  std::int64_t now_{};
};

// Independently configured cadences. Every value here is a LOCAL-CHOICE
// engineering default until the matching original-server behaviour is
// recovered; the rules package marks each one with its status.
struct Intervals {
  Nanoseconds simulation_step{milliseconds(30)};
  Nanoseconds publish{milliseconds(30)};
};

// Keep the original phase through short overruns. A prolonged stall rebases
// the schedule instead of replaying an unbounded backlog of simulation steps.
inline std::chrono::steady_clock::time_point next_step_deadline(
    std::chrono::steady_clock::time_point previous, std::chrono::steady_clock::time_point now,
    Nanoseconds step, std::uint32_t catch_up_limit) {
  const auto interval = std::chrono::nanoseconds(step);
  const auto next = previous + interval;
  return now - next >= interval * catch_up_limit ? now : next;
}

struct AdvanceResult {
  std::uint32_t steps{};
  bool publish{};
  // Non-zero when a stall exceeded the catch-up cap. The scheduler then
  // resynchronises instead of replaying an unbounded backlog of ticks.
  std::uint64_t resyncs{};
  std::uint64_t discarded_steps{};
  std::uint64_t backward_jumps{};
};

// Fixed-step accumulator with an explicit catch-up cap.
//  - the first advance only establishes the baseline;
//  - a backwards clock reading is counted and re-baselined, never replayed;
//  - a long pause is clamped, counted, and reported as a resync;
//  - publish cadence advances only by simulated time, so a paused
//    process cannot emit a burst of "catch-up" work.
class FixedScheduler {
 public:
  explicit FixedScheduler(Intervals intervals = {}, std::uint32_t max_catch_up_steps = 8);

  [[nodiscard]] AdvanceResult advance(Nanoseconds now);

  [[nodiscard]] std::uint64_t tick() const { return tick_; }

 private:
  Intervals intervals_;
  std::uint32_t max_catch_up_steps_;
  Nanoseconds last_now_{};
  Nanoseconds accumulator_{};
  Nanoseconds publish_accumulator_{};
  std::uint64_t tick_{};
  bool started_{};
};

// Real-world periodic deadline. A missed period is skipped, not queued: after a
// suspend the timer reports at most one due event and continues from now.
class WallTimer {
 public:
  WallTimer(const WallClock& clock, std::int64_t period_milliseconds);

  [[nodiscard]] bool due();

 private:
  const WallClock& clock_;
  std::int64_t period_;
  std::int64_t last_now_{};
  std::int64_t next_deadline_{};
  bool started_{};
};

}  // namespace florr::core
