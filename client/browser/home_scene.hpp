#pragma once

#include "input/keyboard.hpp"
#include "input/registry.hpp"
#include "net/identity_operation.hpp"
#include "render/canvas_commands.hpp"
#include "ui/button.hpp"
#include "ui/home_authorization_gates.hpp"
#include "ui/home_root.hpp"
#include "ui/home_toolbar.hpp"
#include "ui/home_toolbar_icons.hpp"
#include "ui/navigation.hpp"
#include "ui/settings.hpp"
#include "ui/viewport.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace florr::client::browser {

struct HomeSceneState {
  net::IdentityInputs identity{};
  ui::HomeSceneGateInput scene{};
  bool warp_active{};
  bool shortcuts_allowed{true};
  bool browser_language_is_zh{};
};

struct HomeToolbarIconInput {
  const ui::HomeToolbarDescriptor& descriptor;
  const ui::ButtonView& button;
  ui::HomeToolbarEmphasis emphasis{};
  float availability_alpha{};
  float attention_phase{};
  double delta_ms{};
  bool hovered{};
};

struct HomeSceneProviders {
  void* context{};
  void (*draw_home)(void*, render::CanvasCommands&, std::uint32_t,
                    const ui::UiViewport&, double) noexcept{};
  void (*draw_toolbar_icon)(void*, render::CanvasCommands&,
                            const HomeToolbarIconInput&) noexcept{};
  void (*draw_toolbar_tooltip)(void*, render::CanvasCommands&,
                               const HomeToolbarIconInput&,
                               input::Point offset, float alpha) noexcept{};
  void (*draw_overlay)(void*, render::CanvasCommands&, input::InputRegistry&,
                       const ui::UiViewport&, double,
                       std::uint32_t) noexcept{};
};

// The homepage root composition. Page and title-scene owners attach their
// resource-backed renderers through typed providers.
class HomeScene {
 public:
  explicit HomeScene(std::uint32_t surface = 0) noexcept;

  void resize(ui::PixelExtent pixels,
              ui::UiDevice device = ui::UiDevice::desktop,
              float render_scale = 1.0f) noexcept;
  void set_surface(std::uint32_t surface) noexcept;
  void set_state(const HomeSceneState& state) noexcept;
  void set_providers(const HomeSceneProviders& providers) noexcept;

  // Pointer coordinates are framebuffer pixels, matching ButtonView transforms.
  void pointer(const input::PointerFrame& frame) noexcept;
  // Browser touch coordinates stay normalized until the frame's resize commits.
  void touch(const input::TouchEvent& event);
  bool key(const input::BrowserKey& event, bool down) noexcept;
  void wheel(float horizontal, float vertical) noexcept;
  input::Point take_wheel() noexcept;
  void blur() noexcept;
  void reset_input() noexcept;
  void dispatch_input(bool rotate_touch_coordinates = false,
                      bool desktop_pointer = true) noexcept;
  void frame(double delta_ms) noexcept;
  void finish_input() noexcept;

  const render::CanvasCommands& commands() const noexcept { return commands_; }
  render::CanvasCommands& commands() noexcept { return commands_; }
  const ui::UiViewport& viewport() const noexcept { return viewport_; }
  ui::PageId selected_page() const noexcept { return selection_.current; }
  ui::PageSelection& page_selection() noexcept { return selection_; }
  const input::PointerFrame& pointer_state() const noexcept { return pointer_; }
  ui::UiDevice device() const noexcept { return device_; }
  const HomeSceneState& state() const noexcept { return state_; }
  const ui::SettingsModel& settings_state() const noexcept { return settings_; }
  ui::SettingsModel& settings_state() noexcept { return settings_; }
  ui::HomeToolbarModel& toolbar() noexcept { return toolbar_; }
  const ui::HomeToolbarModel& toolbar() const noexcept { return toolbar_; }
  const input::Keyboard& keyboard() const noexcept { return keyboard_; }
  const input::InputRegistry& input_registry() const noexcept { return registry_; }
  input::InputRegistry& input_registry() noexcept { return registry_; }
  [[nodiscard]] input::CursorStyle cursor() const noexcept {
    return registry_.cursor();
  }

 private:
  void validate_selection() noexcept;
  void render_toolbar(double delta_ms) noexcept;
  void render_item(std::size_t slot,
                   const ui::HomeRootToolbarPlacement& placement,
                   bool eligible, double delta_ms) noexcept;
  bool activate_item(std::size_t slot, bool eligible) noexcept;
  bool category_gate(const ui::HomeToolbarDescriptor& descriptor) const noexcept;
  bool item_gate(const ui::HomeToolbarDescriptor& descriptor) const noexcept;

  render::CanvasCommands commands_{};
  input::InputRegistry registry_{};
  input::Keyboard keyboard_{};
  input::PointerFrame pointer_{};
  std::vector<input::TouchEvent> touches_{};
  input::Point wheel_{};
  ui::HomeToolbarModel toolbar_{};
  ui::PageSelection selection_{};
  ui::SettingsModel settings_{};
  ui::UiViewport viewport_{};
  ui::UiDevice device_{ui::UiDevice::desktop};
  HomeSceneState state_{};
  HomeSceneProviders providers_{};
  std::array<ui::ButtonControl, 12> controls_{};
  std::array<float, 12> tooltip_alpha_{};
  std::array<float, 12> attention_phase_{};
  ui::ToolbarAnimationState side_toolbar_{};
  ui::SettingsIconState settings_icon_{};
  std::uint32_t surface_{};
  bool surface_extent_dirty_{true};
};

}  // namespace florr::client::browser
