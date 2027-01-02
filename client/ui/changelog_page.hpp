#pragma once

#include "core/changelog.hpp"
#include "core/scalar_animation.hpp"
#include "input/registry.hpp"
#include "render/text_measurement.hpp"
#include "ui/button.hpp"
#include "ui/navigation.hpp"
#include "ui/settings_panel.hpp"
#include "ui/settings_scroll.hpp"
#include "ui/settings_scroll_input.hpp"
#include "ui/settings_scrollbars.hpp"
#include "ui/viewport.hpp"
#include "ui/wrapped_text.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace florr::client::ui {

struct ChangelogPanelMotion {
  float alpha{};
};

struct ChangelogPageCallbacks {
  void* context{};
  void (*mark_read)(void*){};
};

void advance_changelog_panel(ChangelogPanelMotion& motion, float elapsed_ms,
                             bool open) noexcept;
bool changelog_panel_visible(ChangelogPanelMotion motion) noexcept;
bool changelog_panel_interactive(ChangelogPanelMotion motion, bool open) noexcept;

// The typed Changelog overlay. The embedded changelog format is
// parsed into date sections and TAB-prefixed entry lines; line wrapping,
// vertical layout, scrolling, animation, hit testing and drawing stay here.
class ChangelogPage {
 public:
  ChangelogPage(render::TextMeasurer& measurer,
                render::TextMeasurementHost host,
                core::ScalarClock clock);
  ChangelogPage(const ChangelogPage&) = delete;
  ChangelogPage& operator=(const ChangelogPage&) = delete;
  ChangelogPage(ChangelogPage&&) = delete;
  ChangelogPage& operator=(ChangelogPage&&) = delete;

  void set_title(std::string_view title);
  void set_bottom_label(std::string_view text);
  // Standalone callers may supply owned source; the homepage borrows its
  // shared source owner's immutable document instead.
  void set_source(std::string_view source);
  void bind_document(const core::ChangelogDocument& document) noexcept;
  void unbind_document() noexcept;
  void set_callbacks(ChangelogPageCallbacks callbacks) noexcept {
    callbacks_ = callbacks;
  }
  bool rendered() const noexcept { return rendered_; }
  float panel_alpha() const noexcept {
    return static_cast<float>(panel_motion_.alpha);
  }
  float scroll_offset() const noexcept { return scroll_.displayed.y; }
  float content_height() const noexcept { return content_height_; }

  void frame(render::CanvasCommands& commands, input::InputRegistry& registry,
             PageSelection& selection, const UiViewport& viewport,
             double delta_ms, const input::PointerFrame& pointer,
             input::Point wheel, UiDevice device, std::uint32_t surface,
             const SettingsInputFacts& facts = {},
             SettingsInputMode mode = {});
  void release(render::CanvasCommands& commands,
               input::InputRegistry& registry) noexcept;

  static constexpr input::InputTargetId close_target_id{0x43484c53u};

 private:
  struct Section {
    std::string heading;
    std::vector<WrappedText> paragraphs;
    float width{};
    float heading_baseline{};
    float separator_offset{};
  };

  void rebuild_layout();
  void invalidate_layout() noexcept;
  void advance_scroll(const UiViewport& viewport,
                      input::InputRegistry& registry,
                      const input::PointerFrame& pointer, input::Point wheel,
                      double delta_ms, UiDevice device, bool touch_physics,
                      bool interactive,
                      input::Point panel_origin) noexcept;

  render::TextMeasurer& measurer_;
  render::TextMeasurementHost host_;
  core::ScalarClock clock_;
  ChangelogPageCallbacks callbacks_{};
  ChangelogPanelMotion panel_motion_{};
  SettingsScrollMotion scroll_{};
  SettingsScrollbars scrollbars_{};
  SettingsScrollCapture capture_{};
  input::PointerTarget scroll_target_{};
  std::vector<SettingsScrollPointer> scroll_pointers_{};
  SettingsScrollbarLayout last_scrollbars_{};
  ButtonControl close_{};
  CheckboxCanvasState canvas_state_{};
  std::string source_;
  const core::ChangelogDocument* document_{};
  std::string title_;
  std::string bottom_label_;
  std::vector<Section> sections_;
  float layout_width_{};
  float footer_baseline_{};
  float content_height_{};
  bool layout_dirty_{true};
  bool rendered_{};
};

}  // namespace florr::client::ui
