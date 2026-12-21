#include "core/clock.hpp"

#include "core/numeric.hpp"

#include <limits>

namespace florr::core {
namespace {
constexpr Nanoseconds maximum_catch_up_window = milliseconds(24 * 60 * 60);

void validate_intervals(const Intervals& intervals, std::uint32_t max_catch_up_steps) {
  if (!(intervals.simulation_step > 0) || !(intervals.publish > 0)) {
    throw std::invalid_argument("All scheduler intervals must be positive");
  }
  if (max_catch_up_steps == 0) {
    throw std::invalid_argument("The catch-up cap must allow at least one step");
  }
  if (intervals.simulation_step > maximum_catch_up_window ||
      static_cast<Nanoseconds>(max_catch_up_steps) >
          maximum_catch_up_window / intervals.simulation_step) {
    throw std::invalid_argument("Catch-up window exceeds one day");
  }
}
}  // namespace

FixedScheduler::FixedScheduler(Intervals intervals, std::uint32_t max_catch_up_steps)
    : intervals_(intervals), max_catch_up_steps_(max_catch_up_steps) {
  validate_intervals(intervals_, max_catch_up_steps_);
}

AdvanceResult FixedScheduler::advance(Nanoseconds now) {
  AdvanceResult result;
  if (!started_) {
    started_ = true;
    last_now_ = now;
    return result;
  }
  if (now < last_now_) {
    // A monotonic source that moves backwards is a bug or a host suspend with a
    // coarse clock. Re-baseline and never replay the interval as game time.
    ++result.backward_jumps;
    last_now_ = now;
    return result;
  }
  const Nanoseconds delta = now - last_now_;
  last_now_ = now;
  const Nanoseconds cap =
      intervals_.simulation_step * static_cast<Nanoseconds>(max_catch_up_steps_);
  const Nanoseconds applied = delta < cap ? delta : cap;
  if (delta > applied) {
    const Nanoseconds dropped = delta - applied;
    result.resyncs = 1;
    result.discarded_steps = static_cast<std::uint64_t>(dropped / intervals_.simulation_step);
  }
  accumulator_ += applied;
  const auto steps = static_cast<std::uint64_t>(accumulator_ / intervals_.simulation_step);
  accumulator_ %= intervals_.simulation_step;
  // applied is capped, so steps cannot exceed the configured catch-up window;
  // the guard keeps a future configuration change from truncating silently.
  const auto bounded = steps > max_catch_up_steps_ ? std::uint64_t{max_catch_up_steps_} : steps;
  result.steps = static_cast<std::uint32_t>(bounded);
  tick_ = saturating_add(tick_, bounded);
  const Nanoseconds simulated = static_cast<Nanoseconds>(bounded) * intervals_.simulation_step;
  publish_accumulator_ += simulated;
  if (publish_accumulator_ >= intervals_.publish) {
    publish_accumulator_ %= intervals_.publish;
    result.publish = true;
  }
  return result;
}

WallTimer::WallTimer(const WallClock& clock, std::int64_t period_milliseconds)
    : clock_(clock), period_(period_milliseconds) {
  if (period_ <= 0) {
    throw std::invalid_argument("Wall timer period must be positive");
  }
}

bool WallTimer::due() {
  const auto now = clock_.unix_milliseconds();
  if (!started_ || now < last_now_) {
    started_ = true;
    last_now_ = now;
    next_deadline_ = saturating_add(now, period_);
    return false;
  }
  last_now_ = now;
  if (now < next_deadline_) {
    return false;
  }
  next_deadline_ = saturating_add(now, period_);
  return true;
}

}  // namespace florr::core
