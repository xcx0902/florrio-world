#pragma once

#include "core/scalar_animation.hpp"
#include "input/keyboard.hpp"
#include "ui/navigation.hpp"
#include "ui/settings.hpp"
#include "ui/settings_browser_preferences.hpp"
#include "ui/settings_chrome.hpp"
#include "ui/settings_credits_links.hpp"
#include "ui/settings_credits_text_content.hpp"
#include "ui/settings_outer.hpp"
#include "ui/settings_scroll_input.hpp"
#include "ui/settings_scroll_layout.hpp"
#include "ui/settings_standard_content_renderer.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace florr::client::ui {

struct SettingsPageCallbacks {
  void* context{};
  void (*open_url)(void*, std::string_view){};
};

struct SettingsModelBinding {
  SettingsModel* model{};
  SettingField field{};
};

// The complete Settings overlay. The owning host supplies only localized
// text, browser URL effects, the live viewport and typed input state; this
// class retains every page/scroll/focus/preference decision.
class SettingsPage {
 public:
  SettingsPage(render::TextMeasurer& measurer,
               render::TextMeasurementHost host,
               core::ScalarClock clock);
  SettingsPage(const SettingsPage&) = delete;
  SettingsPage& operator=(const SettingsPage&) = delete;
  SettingsPage(SettingsPage&&) = delete;
  SettingsPage& operator=(SettingsPage&&) = delete;

  static constexpr input::InputTargetId dropdown_target_id(
      SettingsDropdown kind) noexcept {
    return {0x53534400u + static_cast<std::uint32_t>(kind)};
  }

  void set_chrome_labels(std::string_view title,
                         const std::array<std::string_view, 4>& tabs);
  void set_dropdown_labels(SettingsDropdown kind,
                           SettingsDropdownLabels labels);
  void set_standard_label(SettingField field, std::string_view text);
  void set_language_warning(std::string_view text);
  void set_auto_save_help(std::string_view text);
  void set_credits_text(SettingsCreditsText kind, std::string_view text);
  bool set_translators(std::string_view source);
  void set_credits_link_label(SettingsCreditsLink kind,
                              std::string_view text);
  void bind_preferences(SettingsBrowserPreferences& preferences);
  void set_callbacks(SettingsPageCallbacks callbacks) noexcept {
    callbacks_ = callbacks;
  }
  float panel_alpha() const noexcept { return static_cast<float>(panel_motion_.alpha); }
  SettingsTab selected_tab() const noexcept { return selected_tab_; }
  bool dropdown_open() const noexcept { return open_dropdown_.has_value(); }
  bool rendered() const noexcept { return rendered_; }
  SettingsInputMode input_mode() const noexcept { return input_mode_; }
  float scroll_offset() const noexcept {
    return scroll_[static_cast<std::size_t>(selected_tab_)].motion.displayed.y;
  }

  void frame(render::CanvasCommands& commands, input::InputRegistry& registry,
             SettingsModel& settings, PageSelection& selection,
             const UiViewport& viewport, const SettingsInputFacts& facts,
             bool profile_initialized, double delta_ms,
             const input::PointerFrame& pointer,
             const input::Keyboard& keyboard, input::Point wheel, UiDevice device,
             std::uint32_t surface);

  void release(render::CanvasCommands& commands,
               input::InputRegistry& registry) noexcept;

 private:
  struct ScrollState {
    SettingsScrollMotion motion{};
    SettingsScrollbars scrollbars{};
    SettingsScrollCapture capture{};
    SettingsScrollbarLayout last_scrollbars{};
  };

  struct Layout {
    SettingsOuterMetrics outer{};
    SettingsScrollPageMetrics page{};
    SettingsScrollLayoutMetrics scroll{};
    SettingsStandardContentMetrics standard{};
    SettingsCreditsContentMetrics credits{};
    CheckboxExtent page_size{};
    input::Point panel_origin{};
    input::Point header_origin{};
    input::Point page_origin{};
    SettingsInputMode input_mode{};
    bool touch_layout{};
  };

  void apply_pending_realm() noexcept;
  void apply_pending_language_quality() noexcept;
  void initialize_dropdown_selections() noexcept;
  void capture_sizing(bool touch_layout) noexcept;
  Layout layout_for(SettingsModel& settings, const SettingsInputFacts& facts,
                    const UiViewport& viewport, double delta_ms) noexcept;
  void advance_scroll(ScrollState& scroll, const Layout& layout,
                      const SettingsModel& settings, const UiViewport& viewport,
                      const SettingsInputFacts& facts,
                      input::InputRegistry& registry,
                      const input::PointerFrame& pointer, input::Point wheel,
                      double delta_ms, UiDevice device, bool interactive,
                      bool dropdown_open) noexcept;
  input::ScreenClip screen_clip(const Layout& layout,
                                const UiViewport& viewport) const noexcept;
  void render_links(render::CanvasCommands& commands,
                    input::InputRegistry& registry,
                    render::TextMeasurer& measurer,
                    const SettingsCreditsLinksMetrics& metrics,
                    const SettingsCreditsLinksView& view);

  render::TextMeasurer& measurer_;
  render::TextMeasurementHost host_;
  core::ScalarClock clock_;
  SettingsChrome chrome_;
  SettingsStandardContent standard_;
  SettingsDropdownOwner language_;
  SettingsDropdownOwner realm_;
  SettingsDropdownOwner quality_;
  SettingsCreditsTextContent credits_text_;
  SettingsCreditsLinksOwner credits_links_;
  SettingsBrowserPreferences* preferences_{};
  SettingsPageCallbacks callbacks_{};
  SettingsPanelMotion panel_motion_{};
  SettingsOuterSizing sizing_{};
  SettingsInputMode input_mode_{};
  SettingsTab selected_tab_{SettingsTab::game};
  std::array<ScrollState, 4> scroll_{};
  std::array<SettingsDropdownFocus, 3> dropdown_focus_{};
  std::array<input::PointerTarget, 3> dropdown_targets_{};
  std::array<SettingsModelBinding, 15> model_bindings_{};
  input::PointerTarget scroll_target_{};
  // Reused per-frame pointer views. The registry owns touch contacts; these
  // buffers only adapt their coordinates to the scroll/popup coordinate space.
  std::vector<SettingsScrollPointer> scroll_pointers_{};
  CheckboxCanvasState canvas_state_{};
  std::array<SettingsDropdownPopupRuntime, 3> popup_runtime_{};
  bool sizing_captured_{};
  bool dropdown_initialized_{};
  bool pending_language_{};
  bool pending_realm_{};
  bool pending_quality_{};
  bool rendered_{};
  std::optional<SettingsDropdown> open_dropdown_{};
};

}  // namespace florr::client::ui
