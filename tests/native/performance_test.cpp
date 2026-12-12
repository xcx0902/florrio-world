#include "app/performance.hpp"
#include "app/startup.hpp"
#include "core/json.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace app = florr::app;
using namespace std::chrono_literals;

namespace {
void check(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

void value(std::optional<double> actual, double expected, const char* message) {
  check(actual && std::abs(*actual - expected) < 1e-9, message);
}

void percentiles_and_budget() {
  app::TimingWindow timings;
  const auto now = app::TimingWindow::Clock::time_point(1s);
  const auto empty = timings.summarize(95ms, now);
  check(empty.samples == 0 && !empty.p50_ms && !empty.p95_ms && !empty.p99_ms &&
            !empty.over_budget_percent && empty.budget_ms == 95,
        "empty windows retain the budget and have no invented measurements");
  for (int ms = 100; ms >= 1; --ms) {
    timings.record(std::chrono::milliseconds(ms), now);
  }
  const auto summary = timings.summarize(95ms, now);
  check(summary.samples == 100 && summary.over_budget_samples == 5,
        "only measurements strictly greater than the budget count as overruns");
  value(summary.p50_ms, 50, "p50 uses nearest rank over sorted durations");
  value(summary.p95_ms, 95, "p95 is an observed duration");
  value(summary.p99_ms, 99, "p99 is an observed duration");
  value(summary.mean_ms, 50.5, "mean includes every retained duration");
  value(summary.max_ms, 100, "max exposes spikes hidden beyond p99");
  value(summary.over_budget_percent, 5, "overruns use the same window as the percentiles");
}

void loop_work_and_dispatch() {
  app::LoopTimings loop;
  const auto start = app::TimingWindow::Clock::time_point(1s);
  // Neither a 26 ms simulation nor an 18 ms publish exceeds 40 ms alone.
  loop.record_dispatch(start, start - 3ms);
  loop.record_cycle(start, start + 44ms);
  loop.record_dispatch(start + 47ms, start + 44ms);
  loop.record_cycle(start + 47ms, start + 52ms);
  auto summary = loop.summarize(40ms, start + 52ms);
  check(summary.cycle.samples == 2 && summary.cycle.over_budget_samples == 1,
        "cycle overruns include simulation and publish in the same tick");
  value(summary.tick_interval.mean_ms, 47, "real cadence includes work and event-loop delays");
  value(summary.schedule_delay.max_ms, 3, "timer lateness is measured from its actual deadline");

  loop.reset_dispatch();
  loop.record_cycle(start + 1s, start + 1001ms);
  loop.record_dispatch(start + 2s, start + 2s);
  summary = loop.summarize(40ms, start + 2s);
  check(summary.cycle.samples == 3 && summary.tick_interval.samples == 1,
        "manual cycles count work without treating a pause as a tick interval");
  value(summary.schedule_delay.mean_ms, 2, "an on-time dispatch retains a real zero delay");
  check(loop.summarize(40ms, start + 63s).cycle.samples == 0,
        "loop measurements expire when dispatch stops");
}

void expiry_and_capacity() {
  app::TimingWindow timings;
  const auto start = app::TimingWindow::Clock::time_point(1s);
  timings.record(100ms, start);
  check(timings.summarize(30ms, start + 60s - 1ns).samples == 1,
        "a sample remains available just inside the window");
  check(timings.summarize(30ms, start + 60s).samples == 0,
        "reads expire stale samples even when no new ticks run");
  timings.record(2ms, start + 61s);
  value(timings.summarize(30ms, start + 61s).p99_ms, 2,
        "recording after an idle period removes old measurements");

  app::TimingWindow bounded;
  for (std::size_t i = 0; i < app::TimingWindow::sample_limit + 17; ++i) {
    bounded.record(i < 17 ? 100ms : 1ms, start);
  }
  const auto summary = bounded.summarize(30ms, start);
  check(summary.samples == app::TimingWindow::sample_limit && summary.over_budget_samples == 0,
        "a full window evicts the oldest samples and remains bounded");
  value(summary.p99_ms, 1, "evicted measurements do not affect percentiles");
}

void serialization_and_zeroes() {
  app::TimingWindow tick, publish;
  const auto now = app::TimingWindow::Clock::now();
  tick.record(0ns, now);
  app::HealthMetrics metrics{3, 0, {}};
  metrics.cpu.cores = {{0, std::nullopt}, {7, 0}};
  metrics.cpu.usage_percent = 0;
  metrics.cpu.sample_window_ms = 1000;
  metrics.cpu.sampled_at = now;
  const auto result = florr::core::parse_json(
      app::performance_record(metrics, tick.summarize(20ms, now), publish.summarize(50ms, now)));
  check(result.at("windowMs").as_integer() == 60'000 &&
            result.at("sampleLimit").as_integer() == app::TimingWindow::sample_limit,
        "the response declares its retention window and sample cap");
  check(result.at("worldThreads").as_integer() == 3 &&
            result.at("worldWorkerThreads").as_integer() == 0,
        "effective limits and actual worker counts remain distinct");
  check(result.at("tick").at("p50Ms").as_number() == 0 &&
            result.at("tick").at("meanMs").as_number() == 0 &&
            result.at("tick").at("maxMs").as_number() == 0 &&
            result.at("tick").at("overBudgetPercent").as_number() == 0,
        "zero-duration measurements and zero overruns remain real zeroes");
  check(result.at("publish").at("p99Ms").is_null() &&
            result.at("publish").at("overBudgetPercent").is_null() &&
            result.at("publish").at("budgetMs").as_number() == 50,
        "independent publish windows expose null until a publish has run");
  check(result.at("cycle").at("meanMs").is_null() &&
            result.at("tickInterval").at("maxMs").is_null() &&
            result.at("scheduleDelay").at("samples").as_integer() == 0,
        "unmeasured loop diagnostics remain absent measurements");
  const auto& cpu = result.at("cpu");
  check(cpu.at("usagePercent").as_number() == 0 &&
            cpu.at("cores").at(0).at("usagePercent").is_null() &&
            cpu.at("cores").at(1).at("id").as_integer() == 7 &&
            cpu.at("cores").at(1).at("usagePercent").as_number() == 0,
        "CPU serialization preserves unknown samples, logical ids and idle cores");
}
}  // namespace

int main() {
  try {
    percentiles_and_budget();
    loop_work_and_dispatch();
    expiry_and_capacity();
    serialization_and_zeroes();
    std::cout << "rolling performance statistics contracts passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
