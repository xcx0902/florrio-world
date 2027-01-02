#include "ui/account_page.hpp"

#include <algorithm>
#include <array>
#include <string_view>

namespace florr::client::ui {
namespace {

input::Affine root_transform(const UiViewport& viewport) noexcept {
  return {viewport.scale, 0.0f, 0.0f, viewport.scale, 0.0f, 0.0f};
}

input::Affine translated(input::Affine matrix, float x, float y) noexcept {
  const auto [a, b, c, d, left, top] = matrix;
  const float zero_x = left * 0.0f;
  const float zero_y = top * 0.0f;
  return {zero_x + a + c * 0.0f, zero_y + b + d * 0.0f,
          zero_x + c + a * 0.0f, zero_y + d + b * 0.0f,
          left + (a * x + c * y), top + (b * x + d * y)};
}

TextDocument link_document(std::string_view source) {
  TextDocument result;
  std::size_t begin = 0;
  while (begin <= source.size()) {
    const auto end = source.find("<n/>", begin);
    const auto line_end = end == std::string_view::npos ? source.size() : end;
    const auto line = source.substr(begin, line_end - begin);
    result.append_line(std::array<TextAtom, 1>{
        TextAtom{line, TextStyle{16.0f, {255, 255, 255}, 0.12f, {}}}});
    if (end == std::string_view::npos) break;
    begin = end + 4;
  }
  return result;
}

}  // namespace

AccountPage::AccountPage(render::TextMeasurer& measurer,
                         core::LocalizationCatalog& catalog,
                         core::ScalarClock clock, float provider_button_width,
                         bool initial_touch_layout,
                         AccountPageCallbacks callbacks)
    : catalog_(catalog),
      callbacks_(callbacks),
      header_(measurer, close_, catalog.translate("UI/Login/Title").text),
      panel_layout_(header_, clock, initial_touch_layout),
      content_(catalog, measurer, pin_reveal_, provider_button_width,
               {.context = callbacks.context,
                .state = callbacks.state,
                .draw_icon = callbacks.draw_icon,
                .provider_released = callbacks.provider_released,
                .sign_out_released = callbacks.sign_out_released}),
      provider_button_width_(provider_button_width) {
  close_.target.id = {0x4143434eu};
  refresh_labels();
}

void AccountPage::set_provider_button_width(float width) noexcept {
  if (!(width > 0.0f)) return;
  if (width == provider_button_width_) return;
  provider_button_width_ = width;
  content_.set_constructed_provider_width(width);
}

void AccountPage::set_title(std::string_view title) {
  header_.set_title(title);
}

void AccountPage::refresh_labels() {
  const auto translate = [this](std::string_view key) {
    return catalog_.translate(key).text;
  };
  content_.set_provider_label(AccountProvider::passkey,
                              translate("UI/Login/SignInPasskey"));
  content_.set_provider_label(AccountProvider::discord,
                              translate("UI/Login/SignInDiscord"));
  content_.set_provider_label(AccountProvider::apple,
                              translate("UI/Login/SignInApple"));
  content_.set_sign_out_label(translate("UI/Login/Logout"));
  content_.set_link_info(link_document(translate("UI/Login/LinkInfo")));
}

void AccountPage::frame(render::CanvasCommands& commands,
                        input::InputRegistry& registry,
                        PageSelection& selection, const UiViewport& viewport,
                        double delta_ms, bool touch_layout, bool passkey_available,
                        std::uint32_t surface) {
  const bool open = selection.current == account_page;
  if (touch_layout != last_touch_layout_ ||
      passkey_available != last_passkey_available_) {
    content_.invalidate_measurements();
    last_touch_layout_ = touch_layout;
    last_passkey_available_ = passkey_available;
  }
  if (open) panel_layout_.update(touch_layout, passkey_available);
  advance_account_panel(motion_, static_cast<float>(delta_ms), open);
  if (!account_panel_visible(motion_)) {
    rendered_ = false;
    return;
  }

  const auto placement = place_account_panel(
      motion_, touch_layout, viewport.logical.width, viewport.logical.height,
      measured_width_);
  const auto content_input = content_.layout_input({
      .constraints = placement.constraints,
      .provider_button_width = provider_button_width_,
      .passkey_layout_progress =
          panel_layout_.content_layout().passkey_transition().layout,
      .passkey_available = passkey_available});
  const auto& panel_metrics =
      panel_layout_.measure(content_input, touch_layout);
  const auto child_constraints = account_panel_content_constraints(
      placement.constraints, panel_layout_.reserved_header());
  auto child_input = content_input;
  child_input.constraints = child_constraints;
  const auto& outer = panel_layout_.content_layout().measure_outer(child_input);
  const auto& content_metrics =
      panel_layout_.content_layout().measure_content(child_input);
  measured_width_ = panel_metrics.size.minimum.width;

  const bool interactive = account_panel_interactive(motion_, open);
  const auto root = root_transform(viewport);
  const auto panel = translated(root, placement.origin.x, placement.origin.y);
  const float panel_width = panel_metrics.size.minimum.width;
  const float panel_height = panel_metrics.size.minimum.height;
  const float header_height = panel_metrics.header.minimum.height;

  commands.save(surface);
  if (motion_.alpha != 1.0f)
    commands.set_global_alpha(surface, motion_.alpha);
  commands.set_transform(surface, panel);
  commands.set_fill_color(surface, 142, 107, 181);
  commands.set_stroke_color(surface, 115, 87, 147);
  commands.set_line_width(surface, 7.0f);
  commands.set_line_join(surface, render::LineJoin::round);
  commands.begin_path(surface);
  commands.rect(surface, {0.0f, 0.0f, panel_width, panel_height});
  commands.fill(surface);
  commands.stroke(surface);

  header_.render(commands, registry,
                 {.surface = surface,
                  .transform = panel,
                  .constraints = {panel_metrics.size.minimum,
                                  panel_metrics.size.maximum},
                  .touch_layout = touch_layout,
                  .interactive = interactive},
                 selection.current);

  const float content_height = std::max(0.0f, panel_height - header_height);
  const input::Point body_alignment{
      touch_layout ? (panel_width - outer.size.minimum.width) * 0.5f : 0.0f,
      touch_layout ? (content_height - outer.size.minimum.height) * 0.5f : 0.0f};
  const auto content_transform =
      translated(panel, body_alignment.x, header_height + body_alignment.y);
  content_.render(
      commands, registry, outer, content_metrics,
      {.surface = surface,
       .transform = content_transform,
       .clip = {0.0f, 0.0f, panel_width, content_height},
       .clip_origin = body_alignment,
       .palette = {},
       .canvas_state = canvas_state_,
       .passkey_visual_progress =
           panel_layout_.content_layout().passkey_transition().visual,
       .provider_button_width = provider_button_width_,
       .interactive = interactive});
  commands.restore(surface);
  rendered_ = true;
}

void AccountPage::release(render::CanvasCommands& commands,
                          input::InputRegistry& registry) noexcept {
  header_.release(commands, registry);
  content_.release(registry);
  rendered_ = false;
}

}  // namespace florr::client::ui
