#include "browser/title_scene.hpp"

#include "ui/checkbox.hpp"

#include <algorithm>
#include <array>

namespace florr::client::browser {
namespace {

constexpr float kLoginFontSize = 18.0f;
constexpr float kGuestInfoFontSize = 16.0f;
constexpr float kOutlineRatio = 0.12f;
constexpr float kStatusFontSize = 48.0f;
constexpr std::string_view kGuestInfo =
    "If you already have a guest account in this device,<n/>"
    "signing in will link that account and keep your progress.";
constexpr std::string_view kConnecting = "Connecting...";
constexpr std::string_view kLoggingIn = "Logging in...";
constexpr std::string_view kLoading = "Loading...";

std::string_view text_or(const std::string& text,
                         std::string_view fallback) noexcept {
  return text.empty() ? fallback : std::string_view{text};
}

input::Affine root_transform(const ui::UiViewport& viewport) noexcept {
  return {viewport.scale, 0.0f, 0.0f, viewport.scale, 0.0f, 0.0f};
}

input::Affine translated(input::Affine matrix, float x, float y) noexcept {
  matrix[4] += matrix[0] * x + matrix[2] * y;
  matrix[5] += matrix[1] * x + matrix[3] * y;
  return matrix;
}

input::Affine scaled_about(input::Affine matrix, float x, float y,
                           float scale) noexcept {
  if (static_cast<double>(scale) > 0.9999) return matrix;
  matrix = translated(matrix, x, y);
  for (std::size_t index = 0; index < 4; ++index) matrix[index] *= scale;
  return translated(matrix, -x, -y);
}

bool current_release(const input::PointerTarget& target,
                     const input::InputRegistry& registry) noexcept {
  const auto& pointer = target.pointer;
  return pointer.generation == registry.generation() &&
         (pointer.primary_released || pointer.released_touches != 0);
}

}  // namespace

TitleScene::TitleScene(std::uint32_t surface) noexcept : surface_(surface) {
  buttons_[0].action = TitleLoginAction::guest;
  buttons_[0].color = {29, 209, 41};
  buttons_[1].action = TitleLoginAction::passkey;
  buttons_[1].color = {255, 231, 99};
  buttons_[2].action = TitleLoginAction::discord;
  buttons_[2].color = {88, 101, 242};
  buttons_[3].action = TitleLoginAction::apple;
  buttons_[3].color = {0, 0, 0};
  for (std::size_t index = 0; index < buttons_.size(); ++index)
    buttons_[index].control.target.id = {
        static_cast<std::uint32_t>(0x54495400u + index)};
  rebuild_labels();
  rebuild_guest_info();
  resize({1920, 1080});
}

void TitleScene::resize(ui::PixelExtent pixels, ui::UiDevice device,
                       float render_scale) noexcept {
  device_ = device;
  viewport_ = ui::make_ui_viewport(pixels, render_scale,
                                 device_);
  title_font_size_ =
      state_.mobile_user_agent || state_.touch_input ? 60.0f : 80.0f;
}

void TitleScene::set_state(const TitleSceneState& state) noexcept {
  const bool guest_info_changed = state_.guest_info_text != state.guest_info_text;
  state_ = state;
  title_font_size_ =
      state_.mobile_user_agent || state_.touch_input ? 60.0f : 80.0f;
  rebuild_labels();
  if (guest_info_changed) rebuild_guest_info();
}

void TitleScene::set_selection(const net::IdentityInputs& identity,
                               ui::HomeTitleStage stage) noexcept {
  state_.identity = identity;
  state_.stage = stage;
}

void TitleScene::set_providers(const TitleSceneProviders& providers) noexcept {
  providers_ = providers;
  measurer_.reset();
  if (providers_.measure_text) {
    measurer_.emplace(render::TextMeasurementHost{
        .context = providers_.context,
        .width = providers_.measure_text,
        .font_bounds = providers_.font_bounds,
        .native_font_bounds = providers_.font_bounds != nullptr});
  }
  guest_info_.invalidate_measurements();
}

float TitleScene::measure(std::string_view text, float size) const noexcept {
  if (!providers_.measure_text) __builtin_trap();
  return static_cast<float>(
      providers_.measure_text(providers_.context, text, size));
}

float TitleScene::title_row_height() const noexcept {
  return static_cast<float>(static_cast<double>(title_font_size_) * 1.4);
}

float TitleScene::button_width() const noexcept {
  const std::array<std::string_view, 6> labels{
      text_or(state_.linked_text, "Linked"),
      buttons_[0].label,
      buttons_[2].label,
      buttons_[3].label,
      buttons_[1].label,
      text_or(state_.link_passkey_text, "Add a Passkey")};
  float width = 150.0f;
  for (const auto label : labels) {
    const auto text = ui::measure_checkbox_text(
        {measure(label, kLoginFontSize), kLoginFontSize, kOutlineRatio});
    if (text.width > width) width = text.width;
  }
  return width + 60.0f;
}

void TitleScene::rebuild_labels() noexcept {
  buttons_[0].label = text_or(state_.guest_text, "Play as guest");
  buttons_[1].label = text_or(state_.passkey_text, "Sign in with Passkey");
  buttons_[2].label = text_or(state_.discord_text, "Sign in with Discord");
  buttons_[3].label = text_or(state_.apple_text, "Sign in with Apple");
}

void TitleScene::rebuild_guest_info() noexcept {
  guest_info_ = {};
  std::string_view remaining = text_or(state_.guest_info_text, kGuestInfo);
  // Every recovered GuestInfo translation contains literal text and <n/> only.
  for (;;) {
    const auto newline = remaining.find("<n/>");
    const ui::TextAtom atom{
        remaining.substr(0, newline),
        {kGuestInfoFontSize, {255, 255, 255}, kOutlineRatio, {0, 0, 0}}};
    auto& line = guest_info_.append_line(std::span{&atom, 1});
    line.set_horizontal_alignment(ui::TextHorizontalAlignment::center);
    if (newline == std::string_view::npos) break;
    remaining.remove_prefix(newline + 4);
  }
}

void TitleScene::update_rows(double delta_ms) noexcept {
  passkey_transition_.update(state_.passkey_capability, delta_ms);
  login_transition_.update(state_.stage == ui::HomeTitleStage::login_choices,
                           delta_ms);
  connecting_transition_.update(
      state_.stage == ui::HomeTitleStage::connecting, delta_ms);
  logging_in_transition_.update(
      state_.stage == ui::HomeTitleStage::logging_in, delta_ms);
  loading_transition_.update(state_.stage == ui::HomeTitleStage::loading,
                             delta_ms);
  nickname_transition_.update(state_.stage == ui::HomeTitleStage::nickname,
                              delta_ms, ui::RowTransitionTiming::title_prompt);
  passkey_prompt_transition_.update(
      state_.stage == ui::HomeTitleStage::passkey_required, delta_ms,
      ui::RowTransitionTiming::title_prompt);
  ready_transition_.update(state_.stage == ui::HomeTitleStage::ready, delta_ms,
                           ui::RowTransitionTiming::title_prompt);
}

void TitleScene::render_text(render::CanvasCommands& commands,
                             std::string_view text, float size,
                             input::Affine parent, input::Point origin,
                             bool center) noexcept {
  const ui::CheckboxTextMetrics metrics{measure(text, size), size,
                                       kOutlineRatio};
  const auto bounds = measurer_->font_bounds(size);
  if (center) {
    origin.x = static_cast<float>(
        static_cast<double>(origin.x) -
        static_cast<double>(ui::measure_checkbox_text(metrics).width) * 0.5);
  }
  commands.save(surface_);
  commands.set_transform(surface_, translated(parent, origin.x, origin.y));
  ui::render_checkbox_text(commands, {}, {
      .context = surface_,
      .text = text,
      .metrics = metrics,
      .font_bounds = ui::CheckboxFontBounds{bounds.top, bounds.bottom}});
  commands.restore(surface_);
}

void TitleScene::render_button(render::CanvasCommands& commands,
                               input::InputRegistry& registry,
                               LoginButton& button, input::Affine parent,
                               float center_x, float top,
                               float width, float visual_scale) noexcept {
  const float row_width = width + 10.0f;
  auto transform = translated(parent, center_x - row_width * 0.5f, top);
  transform = scaled_about(transform, row_width * 0.5f, 22.5f, visual_scale);
  transform = translated(transform, 5.0f, 5.0f);
  const ui::ButtonView view{
      surface_, transform, 0.0f, 0.0f, width, 35.0f, 3.0f, 3.0f,
      button.color, {}, state_.stage == ui::HomeTitleStage::login_choices, false};
  commands.save(surface_);
  ui::render_button(commands, registry, &button.control, view);
  if (providers_.draw_login_icon) {
    auto icon_transform = translated(transform, 20.5f, 17.5f);
    const float icon_scale = static_cast<float>(
        static_cast<double>(std::min(width, 35.0f)) * 0.6);
    for (std::size_t index = 0; index < 4; ++index)
      icon_transform[index] *= icon_scale;
    providers_.draw_login_icon(providers_.context, commands,
                               static_cast<std::size_t>(button.action),
                               icon_transform, 1.0f);
  }
  const float text_y = static_cast<float>(
      static_cast<double>(17.5f) +
      static_cast<double>(static_cast<float>(
          static_cast<double>(kLoginFontSize) * -1.4)) * 0.5);
  render_text(commands, button.label, kLoginFontSize, transform,
              {(width + 35.0f) * 0.5f, text_y}, true);
  commands.restore(surface_);
}

void TitleScene::render(render::CanvasCommands& commands,
                        input::InputRegistry& registry,
                        double delta_ms) noexcept {
  visible_count_ = 0;
  login_width_ = 0.0f;
  login_height_ = 0.0f;
  if (!ready()) return;

  update_rows(delta_ms);
  const std::string_view title = text_or(state_.title_text, "florr.io");
  const bool layout_login =
      !(static_cast<double>(login_transition_.layout) < 0.0001);
  const bool show_login =
      static_cast<double>(login_transition_.visual) > 0.0001;
  struct StatusRow {
    const ui::RowTransition& transition;
    std::string_view text;
    float advance{};
  };
  std::array<StatusRow, 3> status_rows{{
      {connecting_transition_, text_or(state_.connecting_text, kConnecting)},
      {logging_in_transition_, text_or(state_.logging_in_text, kLoggingIn)},
      {loading_transition_, text_or(state_.loading_text, kLoading)}}};
  float width = 0.0f;
  float login_wrapper_height = 0.0f;
  ui::TextExtent guest_info_extent{};
  if (layout_login) {
    width = button_width();
    guest_info_extent = guest_info_.measure(*measurer_);
    login_width_ = std::max(width + 10.0f, guest_info_extent.width);
    login_height_ =
        45.0f + 20.0f + passkey_transition_.layout * 45.0f +
        45.0f + 45.0f + guest_info_extent.height;
    login_wrapper_height = 20.0f + login_height_;
  }
  const float login_advance = login_transition_.layout * login_wrapper_height;
  const float status_height =
      static_cast<float>(static_cast<double>(kStatusFontSize) * 1.4);
  float total_height = title_row_height() + login_advance;
  for (auto& row : status_rows) {
    if (!(static_cast<double>(row.transition.layout) < 0.0001))
      row.advance = row.transition.layout * status_height;
    total_height += row.advance;
  }
  float remaining_minimum = std::max(
      static_cast<float>(viewport_.logical.height) - title_row_height(), 0.0f);
  remaining_minimum = std::max(remaining_minimum - login_advance, 0.0f);
  float remaining_maximum = std::max(
      static_cast<float>(viewport_.logical.height) - title_row_height(), 0.0f);
  if (state_.stage == ui::HomeTitleStage::login_choices)
    remaining_maximum =
        std::max(remaining_maximum - login_wrapper_height, 0.0f);
  for (const auto& row : status_rows) {
    remaining_minimum = std::max(remaining_minimum - row.advance, 0.0f);
    if ((&row.transition == &connecting_transition_ &&
         state_.stage == ui::HomeTitleStage::connecting) ||
        (&row.transition == &logging_in_transition_ &&
         state_.stage == ui::HomeTitleStage::logging_in) ||
        (&row.transition == &loading_transition_ &&
         state_.stage == ui::HomeTitleStage::loading)) {
      remaining_maximum = std::max(remaining_maximum - status_height, 0.0f);
    }
  }
  struct ContentRow {
    const ui::RowTransition& transition;
    ui::HomeTitleStage stage;
    ui::CheckboxSizeRange (*measure)(void*, ui::CheckboxConstraints) noexcept;
    void (*draw)(void*, render::CanvasCommands&, input::InputRegistry&,
                 std::uint32_t, input::Affine) noexcept;
    ui::CheckboxConstraints constraints{};
    ui::CheckboxSizeRange size{};
    float advance{};
  };
  std::array<ContentRow, 3> content_rows{{
      {nickname_transition_, ui::HomeTitleStage::nickname,
       providers_.measure_nickname, providers_.draw_nickname},
      {passkey_prompt_transition_, ui::HomeTitleStage::passkey_required,
       providers_.measure_passkey_prompt, providers_.draw_passkey_prompt},
      {ready_transition_, ui::HomeTitleStage::ready,
       providers_.measure_ready, providers_.draw_ready}}};
  for (auto& row : content_rows) {
    if (!(static_cast<double>(row.transition.layout) < 0.0001) && row.measure) {
      row.constraints =
          {{static_cast<float>(viewport_.logical.width), remaining_minimum},
           {static_cast<float>(viewport_.logical.width), remaining_maximum}};
      row.size = row.measure(providers_.context, row.constraints);
      row.advance = row.transition.layout * row.size.minimum.height;
      remaining_minimum = std::max(remaining_minimum - row.advance, 0.0f);
      if (state_.stage == row.stage)
        remaining_maximum =
            std::max(remaining_maximum - row.size.maximum.height, 0.0f);
    }
    total_height += row.advance;
  }
  total_height += 60.0f;
  const float center_x = static_cast<float>(viewport_.logical.width) * 0.5f;
  const float top =
      static_cast<float>(viewport_.logical.height) * 0.5f - total_height * 0.5f;

  commands.save(surface_);
  commands.set_transform(surface_, root_transform(viewport_));
  render_text(commands, "\xc2\xa9 2026 M28 Games", 12.0f,
              root_transform(viewport_),
              {center_x, static_cast<float>(viewport_.logical.height - 30)},
              true);
  render_text(commands, title, title_font_size_, root_transform(viewport_),
              {center_x, top}, true);
  if (show_login) {
    const auto parent =
        scaled_about(root_transform(viewport_), center_x,
                     top + title_row_height() + login_wrapper_height * 0.5f,
                     login_transition_.visual);
    float row_y = top + title_row_height() + 20.0f;
    for (std::size_t index = 0; index < buttons_.size(); ++index) {
      auto& button = buttons_[index];
      const bool passkey = index == 1;
      button.visible =
          !passkey || static_cast<double>(passkey_transition_.visual) > 0.0001;
      if (button.visible) {
        ++visible_count_;
        render_button(commands, registry, button, parent, center_x, row_y, width,
                      passkey ? passkey_transition_.visual : 1.0f);
        if (state_.stage == ui::HomeTitleStage::login_choices &&
            current_release(button.control.target, registry)) {
          pending_action_ = button.action;
          if (providers_.login_action)
            providers_.login_action(providers_.context, pending_action_);
        }
      }
      row_y += passkey ? passkey_transition_.layout * 45.0f : 45.0f;
      if (index == 0) row_y += 20.0f;
    }
    ui::render_text_document(
        commands, *measurer_, guest_info_,
        {.context = surface_,
         .transform = parent,
         .origin = {center_x - guest_info_extent.width * 0.5f, row_y}});
  }
  float status_top = top + title_row_height() + login_advance;
  for (const auto& row : status_rows) {
    if (static_cast<double>(row.transition.visual) > 0.0001) {
      const auto parent = scaled_about(
          root_transform(viewport_), center_x,
          status_top + status_height * 0.5f, row.transition.visual);
      render_text(commands, row.text, kStatusFontSize, parent,
                  {center_x, status_top}, true);
    }
    status_top += row.advance;
  }
  for (const auto& row : content_rows) {
    if (row.draw && static_cast<double>(row.transition.visual) > 0.0001) {
      auto parent = translated(
          root_transform(viewport_),
          center_x - (row.transition.layout * row.size.minimum.width) * 0.5f,
          status_top);
      if (static_cast<double>(row.transition.visual) <= 0.9999 && row.measure) {
        const auto natural = row.measure(providers_.context, row.constraints);
        parent = scaled_about(parent, natural.minimum.width * 0.5f,
                              natural.minimum.height * 0.5f,
                              row.transition.visual);
      }
      row.draw(providers_.context, commands, registry, surface_, parent);
    }
    status_top += row.advance;
  }
  commands.restore(surface_);
}

TitleLoginAction TitleScene::take_action() noexcept {
  const auto result = pending_action_;
  pending_action_ = TitleLoginAction::none;
  return result;
}

}  // namespace florr::client::browser
