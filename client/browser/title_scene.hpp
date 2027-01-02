#pragma once

#include "input/registry.hpp"
#include "net/identity_operation.hpp"
#include "render/canvas_commands.hpp"
#include "render/text_measurement.hpp"
#include "ui/button.hpp"
#include "ui/home_title_stage.hpp"
#include "ui/row_transition.hpp"
#include "ui/text_document.hpp"
#include "ui/viewport.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace florr::client::browser {

// The homepage title/login stack. Background resources and provider-owned
// icons are composed outside this module.
enum class TitleLoginAction : std::uint8_t {
  none,
  guest,
  passkey,
  discord,
  apple,
};

struct TitleSceneState {
  net::IdentityInputs identity{};
  bool browser_language_is_zh{};
  bool mobile_user_agent{};
  bool touch_input{};
  bool passkey_capability{};
  ui::HomeTitleStage stage{ui::HomeTitleStage::login_choices};
  std::string title_text{};
  std::string guest_text{};
  std::string passkey_text{};
  std::string discord_text{};
  std::string apple_text{};
  std::string linked_text{};
  std::string link_passkey_text{};
  std::string guest_info_text{};
  std::string connecting_text{};
  std::string logging_in_text{};
  std::string loading_text{};
};

struct TitleSceneProviders {
  void* context{};
  double (*measure_text)(void*, std::string_view, float) noexcept{};
  render::FontBounds (*font_bounds)(void*, float) noexcept{};
  // Called after the typed login button frame has been laid out.  The provider
  // owns icon assets and URL/credential integration; no heap layout is exposed.
  void (*draw_login_icon)(void*, render::CanvasCommands&, std::size_t,
                          input::Affine, float) noexcept{};
  void (*login_action)(void*, TitleLoginAction) noexcept{};
  ui::CheckboxSizeRange (*measure_ready)(
      void*, ui::CheckboxConstraints) noexcept{};
  void (*draw_ready)(void*, render::CanvasCommands&, input::InputRegistry&,
                     std::uint32_t, input::Affine) noexcept{};
  ui::CheckboxSizeRange (*measure_nickname)(
      void*, ui::CheckboxConstraints) noexcept{};
  void (*draw_nickname)(void*, render::CanvasCommands&, input::InputRegistry&,
                        std::uint32_t, input::Affine) noexcept{};
  ui::CheckboxSizeRange (*measure_passkey_prompt)(
      void*, ui::CheckboxConstraints) noexcept{};
  void (*draw_passkey_prompt)(void*, render::CanvasCommands&,
                              input::InputRegistry&, std::uint32_t,
                              input::Affine) noexcept{};
};

class TitleScene {
 public:
  explicit TitleScene(std::uint32_t surface = 0) noexcept;

  void set_surface(std::uint32_t surface) noexcept { surface_ = surface; }
  void resize(ui::PixelExtent pixels,
              ui::UiDevice device = ui::UiDevice::desktop,
              float render_scale = 1.0f) noexcept;
  void set_state(const TitleSceneState& state) noexcept;
  void set_selection(const net::IdentityInputs& identity,
                     ui::HomeTitleStage stage) noexcept;
  void set_providers(const TitleSceneProviders& providers) noexcept;

  void render(render::CanvasCommands& commands, input::InputRegistry& registry,
              double delta_ms) noexcept;
  TitleLoginAction take_action() noexcept;

  [[nodiscard]] float title_font_size() const noexcept { return title_font_size_; }
  [[nodiscard]] float login_width() const noexcept { return login_width_; }
  [[nodiscard]] float login_height() const noexcept { return login_height_; }
  [[nodiscard]] bool ready() const noexcept { return measurer_.has_value(); }
  [[nodiscard]] float passkey_layout_progress() const noexcept {
    return passkey_transition_.layout;
  }
  [[nodiscard]] float passkey_visual_progress() const noexcept {
    return passkey_transition_.visual;
  }
  [[nodiscard]] float login_layout_progress() const noexcept {
    return login_transition_.layout;
  }
  [[nodiscard]] float login_visual_progress() const noexcept {
    return login_transition_.visual;
  }
  [[nodiscard]] float connecting_layout_progress() const noexcept {
    return connecting_transition_.layout;
  }
  [[nodiscard]] float connecting_visual_progress() const noexcept {
    return connecting_transition_.visual;
  }
  [[nodiscard]] float logging_in_layout_progress() const noexcept {
    return logging_in_transition_.layout;
  }
  [[nodiscard]] float logging_in_visual_progress() const noexcept {
    return logging_in_transition_.visual;
  }
  [[nodiscard]] float loading_layout_progress() const noexcept {
    return loading_transition_.layout;
  }
  [[nodiscard]] float loading_visual_progress() const noexcept {
    return loading_transition_.visual;
  }
  [[nodiscard]] float ready_layout_progress() const noexcept {
    return ready_transition_.layout;
  }
  [[nodiscard]] float ready_visual_progress() const noexcept {
    return ready_transition_.visual;
  }
  [[nodiscard]] float nickname_layout_progress() const noexcept {
    return nickname_transition_.layout;
  }
  [[nodiscard]] float nickname_visual_progress() const noexcept {
    return nickname_transition_.visual;
  }
  [[nodiscard]] float passkey_prompt_layout_progress() const noexcept {
    return passkey_prompt_transition_.layout;
  }
  [[nodiscard]] float passkey_prompt_visual_progress() const noexcept {
    return passkey_prompt_transition_.visual;
  }
  [[nodiscard]] float provider_button_width() const noexcept {
    return button_width();
  }
  [[nodiscard]] std::size_t visible_button_count() const noexcept {
    return visible_count_;
  }

 private:
  struct LoginButton {
    ui::ButtonControl control{};
    std::string_view label{};
    TitleLoginAction action{TitleLoginAction::none};
    ui::ButtonColor color{};
    bool visible{};
  };

  void rebuild_labels() noexcept;
  void rebuild_guest_info() noexcept;
  void update_rows(double delta_ms) noexcept;
  float measure(std::string_view text, float size) const noexcept;
  float title_row_height() const noexcept;
  float button_width() const noexcept;
  void render_text(render::CanvasCommands& commands, std::string_view text,
                   float size, input::Affine parent, input::Point origin,
                   bool center) noexcept;
  void render_button(render::CanvasCommands& commands,
                     input::InputRegistry& registry, LoginButton& button,
                     input::Affine parent,
                     float center_x, float top, float width,
                     float visual_scale) noexcept;

  std::uint32_t surface_{};
  ui::UiViewport viewport_{};
  ui::UiDevice device_{ui::UiDevice::desktop};
  TitleSceneState state_{};
  TitleSceneProviders providers_{};
  std::optional<render::TextMeasurer> measurer_{};
  ui::TextDocument guest_info_{};
  std::array<LoginButton, 4> buttons_{};
  TitleLoginAction pending_action_{TitleLoginAction::none};
  float title_font_size_{80.0f};
  float login_width_{};
  float login_height_{};
  ui::RowTransition passkey_transition_{};
  ui::RowTransition login_transition_{};
  ui::RowTransition connecting_transition_{};
  ui::RowTransition logging_in_transition_{};
  ui::RowTransition loading_transition_{};
  ui::RowTransition nickname_transition_{};
  ui::RowTransition passkey_prompt_transition_{};
  ui::RowTransition ready_transition_{};
  std::size_t visible_count_{};
};

}  // namespace florr::client::browser
