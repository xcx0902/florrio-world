#pragma once

#include "render/canvas_commands.hpp"
#include "render/text_measurement.hpp"
#include "ui/checkbox.hpp"
#include "ui/viewport.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <string_view>

namespace florr::client::ui {

struct DebugEntityCounts {
  std::size_t created{};
  std::size_t changed{};
  std::size_t deleted{};
  std::size_t unknown{};
  std::size_t total{};
};

class DebugOverlay {
 public:
  [[nodiscard]] bool memory_sample_due(bool toggle_pressed,
                                       bool text_focused) const noexcept {
    const bool visible = enabled_ != (toggle_pressed && !text_focused);
    return visible && previous_sample_present_ && format_frame_ == 9;
  }

  void frame(bool toggle_pressed, bool text_focused, double now,
             double delta_ms, std::size_t memory_kb,
             const UiViewport& viewport) noexcept {
    if (toggle_pressed && !text_focused) enabled_ = !enabled_;
    timing_visible_ = enabled_ && previous_sample_present_;
    if (timing_visible_) {
      if (sample_count_ == samples_.size()) {
        std::move(samples_.begin() + 1, samples_.end(), samples_.begin());
        --sample_count_;
      }
      const float elapsed = static_cast<float>(now - previous_sample_);
      samples_[sample_count_++] = elapsed;
      const double target = std::min(1000.0 / static_cast<double>(elapsed), 1000.0);
      const double raw = std::expm1(delta_ms * -0x1.93630aa0b9d5ap-9);
      const double weight = raw > 0.0 ? 0.0 : std::min(-raw, 1.0);
      const double current = static_cast<double>(fps_);
      double next = (target - current) * weight + current;
      if (weight > 0.0 && next == current) next = std::nextafter(current, target);
      fps_ = static_cast<float>(next);
      if (++format_frame_ == 10) {
        format_frame_ = 0;
        float minimum = elapsed, maximum = elapsed;
        for (std::size_t i = 0; i < sample_count_; ++i) {
          if (minimum > samples_[i]) minimum = samples_[i];
          if (maximum < samples_[i]) maximum = samples_[i];
        }
        const float count = static_cast<float>(sample_count_);
        float average{};
        std::size_t i{};
        if (sample_count_ & 1u) average = samples_[i++] / count + 0.0f;
        for (; i < sample_count_; i += 2)
          average = samples_[i + 1] / count + samples_[i] / count + average;
        std::snprintf(timing_.data(), timing_.size(),
            "%zu KB - %dx%d - %.1f/%.1f/%.1f ms (min/avg/max) - %.1f fps",
            memory_kb, viewport.pixels.width, viewport.pixels.height,
            static_cast<double>(minimum), static_cast<double>(average),
            static_cast<double>(maximum), static_cast<double>(fps_));
      }
    }
    previous_sample_ = now;
    previous_sample_present_ = true;
  }

  void render(render::CanvasCommands& commands, render::TextMeasurer& measurer,
              const UiViewport& viewport, DebugEntityCounts entities,
              std::uint32_t surface = 0) noexcept {
    if (!enabled_) return;
    float y = static_cast<float>(viewport.logical.height - 20);
    if (timing_visible_) {
      draw_line(commands, measurer, viewport, timing_.data(), y, surface);
      y -= 14.0f;
    }
    std::array<char, 160> line{};
    std::snprintf(line.data(), line.size(), "%zu ctxs (%zum pxls)",
                  commands.surface_count(),
                  static_cast<std::size_t>(commands.surface_pixel_count() / 1048576u));
    draw_line(commands, measurer, viewport, line.data(), y, surface);
    y -= 14.0f;
    std::snprintf(line.data(), line.size(),
        "entities %zu/%zu/%zu/%zu/%zu new/chg/del/unk/total",
        entities.created, entities.changed, entities.deleted,
        entities.unknown, entities.total);
    draw_line(commands, measurer, viewport, line.data(), y, surface);
    y -= 14.0f;
    draw_line(commands, measurer, viewport, "Build Dec  6 2026 23:46:04", y, surface);
  }

  [[nodiscard]] bool enabled() const noexcept { return enabled_; }
  [[nodiscard]] std::size_t sample_count() const noexcept { return sample_count_; }
  [[nodiscard]] std::string_view timing_text() const noexcept { return timing_.data(); }

 private:
  static void draw_line(render::CanvasCommands& commands,
                        render::TextMeasurer& measurer,
                        const UiViewport& viewport, std::string_view line,
                        float y, std::uint32_t surface) noexcept {
    render::MeasuredText text(line, 12.0f);
    const float width = measurer.width(text);
    // The text owner includes four pixels of outline padding. Its original
    // root placement adds that padding back, then leaves a six-pixel inset.
    const float x = static_cast<float>(viewport.logical.width) - width - 6.0f;
    const float scale = viewport.scale;
    render_measured_checkbox_text(commands, {}, measurer, text,
        {.context = surface, .outline_ratio = 0.12f,
         .pending_transform = input::Affine{scale, 0.0f, 0.0f, scale,
                                            x * scale, y * scale}});
  }

  std::array<float, 101> samples_{};
  std::array<char, 256> timing_{};
  double previous_sample_{};
  std::size_t sample_count_{};
  unsigned format_frame_{};
  float fps_{};
  bool enabled_{};
  bool previous_sample_present_{};
  bool timing_visible_{};
};

}  // namespace florr::client::ui
