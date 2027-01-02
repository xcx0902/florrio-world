#include "browser/home_scene.hpp"

#include "ui/home_toolbar_palette.hpp"

#include <cmath>

namespace florr::client::browser {
namespace {

input::Affine root_transform(const ui::UiViewport& viewport) noexcept {
  return {viewport.scale, 0.0f, 0.0f, viewport.scale, 0.0f, 0.0f};
}

input::Affine emphasis_transform(
    const input::Affine& matrix,
    const ui::HomeToolbarEmphasis& emphasis) noexcept {
  const auto [a, b, c, d, x, y] = matrix;
  const float zero_x = x * 0.0f;
  const float zero_y = y * 0.0f;
  const float scaled_a = zero_x + a * emphasis.scale + c * 0.0f;
  const float scaled_b = zero_y + b * emphasis.scale + d * 0.0f;
  const float scaled_c = zero_x + a * 0.0f + c * emphasis.scale;
  const float scaled_d = zero_y + b * 0.0f + d * emphasis.scale;
  const float cosine = static_cast<float>(std::cos(emphasis.rotation_radians));
  const float sine = static_cast<float>(std::sin(emphasis.rotation_radians));
  return {zero_x + scaled_a * cosine + scaled_c * sine,
          zero_y + scaled_b * cosine + scaled_d * sine,
          zero_x + scaled_c * cosine - scaled_a * sine,
          zero_y + scaled_d * cosine - scaled_b * sine,
          x + a * 0.0f + c * 0.0f,
          y + b * 0.0f + d * 0.0f};
}

}  // namespace

HomeScene::HomeScene(std::uint32_t surface) noexcept : surface_(surface) {
  ui::reset(settings_);
  for (std::size_t slot = 0; slot < controls_.size(); ++slot) {
    controls_[slot].target.id = {static_cast<std::uint32_t>(slot + 1)};
    controls_[slot].target.accepts_focus = true;
  }
  resize({1920, 1080});
}

void HomeScene::resize(ui::PixelExtent pixels, ui::UiDevice device,
                       float render_scale) noexcept {
  surface_extent_dirty_ =
      surface_extent_dirty_ || pixels.width != viewport_.pixels.width ||
      pixels.height != viewport_.pixels.height;
  device_ = device;
  viewport_ =
      ui::make_ui_viewport(pixels, render_scale, device_);
}

void HomeScene::set_surface(std::uint32_t surface) noexcept {
  surface_ = surface;
  surface_extent_dirty_ = true;
}

void HomeScene::set_state(const HomeSceneState& state) noexcept {
  state_ = state;
}

void HomeScene::set_providers(
    const HomeSceneProviders& providers) noexcept {
  providers_ = providers;
}

void HomeScene::pointer(const input::PointerFrame& frame) noexcept {
  pointer_.position = frame.position;
  pointer_.primary_down = frame.primary_down;
  pointer_.primary_pressed |= frame.primary_pressed;
  pointer_.primary_released |= frame.primary_released;
  pointer_.secondary_pressed |= frame.secondary_pressed;
}

void HomeScene::touch(const input::TouchEvent& event) {
  touches_.push_back(event);
}

bool HomeScene::key(const input::BrowserKey& event, bool down) noexcept {
  return keyboard_.dispatch(event, down);
}

void HomeScene::wheel(float horizontal, float vertical) noexcept {
  wheel_.x += horizontal;
  wheel_.y += vertical;
}

input::Point HomeScene::take_wheel() noexcept {
  const auto result = wheel_;
  wheel_ = {};
  return result;
}

void HomeScene::blur() noexcept {
  keyboard_.release_all();
  if (pointer_.primary_down) {
    pointer_.primary_down = false;
    pointer_.primary_released = true;
  }
}

void HomeScene::reset_input() noexcept {
  keyboard_.reset();
  pointer_ = {};
  touches_.clear();
  registry_.reset();
  for (auto& control : controls_) control.target.pointer = {};
}

void HomeScene::dispatch_input(bool rotate_touch_coordinates,
                               bool desktop_pointer) noexcept {
  for (auto& event : touches_) {
    if (rotate_touch_coordinates)
      event.position = {event.position.y, 1.0f - event.position.x};
    event.position.x *= static_cast<float>(viewport_.pixels.width);
    event.position.y *= static_cast<float>(viewport_.pixels.height);
  }
  const auto enter = keyboard_.state(input::keys::enter);
  const auto keypad_enter = keyboard_.state(input::keys::keypad_enter);
  const auto return2 = keyboard_.state(input::keys::return2);
  registry_.dispatch_frame(
      pointer_, touches_,
      {.desktop_pointer = desktop_pointer,
       .dismiss_pressed = keyboard_.state(input::keys::escape).pressed,
       .activation_pressed =
           enter.pressed || keypad_enter.pressed || return2.pressed,
       .activation_held = enter.held || keypad_enter.held || return2.held});
  touches_.clear();
}

bool HomeScene::category_gate(
    const ui::HomeToolbarDescriptor& descriptor) const noexcept {
  auto scene = state_.scene;
  scene.warp_active = state_.warp_active;
  return ui::home_toolbar_category_gate(descriptor.category, scene);
}

bool HomeScene::item_gate(
    const ui::HomeToolbarDescriptor& descriptor) const noexcept {
  if (descriptor.eligibility) {
    return descriptor.eligibility(descriptor.context);
  }
  if (descriptor.slot == 11) return state_.browser_language_is_zh;
  // These original callbacks are non-null. An unattached provider is unknown,
  // not an always-true inventory or world predicate.
  return descriptor.slot > 2 && descriptor.slot != 7 && descriptor.slot != 8;
}

void HomeScene::validate_selection() noexcept {
  for (const auto& descriptor : toolbar_.descriptors()) {
    if (descriptor.page == ui::home_page ||
        descriptor.page != selection_.current) {
      continue;
    }
    if (category_gate(descriptor) && item_gate(descriptor)) {
      continue;
    }
    selection_.current = ui::home_page;
  }
}

bool HomeScene::activate_item(std::size_t slot, bool eligible) noexcept {
  if (!eligible) return false;
  const auto& descriptor = toolbar_.descriptors()[slot];
  const auto& pointer = controls_[slot].target.pointer;
  const bool pointer_activation =
      pointer.generation == registry_.generation() &&
      (pointer.primary_released || pointer.released_touches != 0);
  const bool shortcut_activation =
      state_.shortcuts_allowed && descriptor.shortcut_enabled &&
      keyboard_.state({descriptor.shortcut}).pressed &&
      (descriptor.group == ui::ToolbarGroup::group_one ||
       selection_.current == ui::home_page);
  if (!pointer_activation && !shortcut_activation) return false;
  ui::activate_toolbar_page(selection_, descriptor.page);
  if (descriptor.activate) descriptor.activate(descriptor.context);
  return true;
}

void HomeScene::render_item(
    std::size_t slot, const ui::HomeRootToolbarPlacement& placement,
    bool eligible, double delta_ms) noexcept {
  const auto& descriptor = toolbar_.descriptors()[slot];
  auto parent = root_transform(viewport_);
  if (descriptor.group == ui::ToolbarGroup::group_one) {
    parent[4] = static_cast<float>(
                    (1.0 - static_cast<double>(side_toolbar_.alpha)) * -100.0) *
                viewport_.scale;
  }
  auto button = ui::home_root_toolbar_button(
      surface_, parent, placement, {}, eligible, descriptor.page,
      selection_.current);
  auto& control = controls_[slot];
  const auto& pointer = control.target.pointer;
  const bool pointer_current = pointer.generation == registry_.generation();
  tooltip_alpha_[slot] = ui::home_toolbar_tooltip_alpha(
      tooltip_alpha_[slot], pointer_current, pointer.hovered, descriptor.page,
      selection_.current, delta_ms);

  HomeToolbarIconInput icon{
      descriptor, button, {},
      descriptor.group == ui::ToolbarGroup::group_zero ? toolbar_.alpha(slot)
                                                     : 1.0f,
      attention_phase_[slot], delta_ms,
      ui::home_toolbar_icon_interacting(control.target, registry_.generation(),
                                        registry_.focused_target())};
  const auto tooltip = [&]() noexcept {
    if (providers_.draw_toolbar_tooltip) {
      providers_.draw_toolbar_tooltip(
          providers_.context, commands_, icon, placement.tooltip_offset,
          tooltip_alpha_[slot]);
    }
  };

  commands_.save(surface_);
  if (descriptor.group == ui::ToolbarGroup::group_zero) {
    tooltip();
    icon.emphasis = ui::update_home_toolbar_emphasis(
        attention_phase_[slot], descriptor, selection_.current, delta_ms);
    icon.attention_phase = attention_phase_[slot];
    button.transform = emphasis_transform(button.transform, icon.emphasis);
  }

  activate_item(slot, eligible);
  button.active = descriptor.page != ui::home_page &&
                  descriptor.page == selection_.current;
  const auto color =
      eligible ? ui::home_toolbar_color(descriptor)
               : std::optional<ui::HomeToolbarColor>{{119, 119, 119}};
  if (!color) {
    commands_.restore(surface_);
    return;
  }
  button.color = *color;
  ui::render_button(commands_, registry_, &control, button);

  if (descriptor.group == ui::ToolbarGroup::group_one) {
    tooltip();
    if (!eligible && descriptor.page == selection_.current) {
      selection_.current = ui::home_page;
    }
  }

  if (providers_.draw_toolbar_icon) {
    providers_.draw_toolbar_icon(providers_.context, commands_, icon);
  } else if (descriptor.slot == 3) {
    ui::ToolbarIconContext context;
    context.id = surface_;
    context.local_matrix = button.transform;
    ui::render_settings_toolbar_icon(
        commands_, context, settings_icon_,
        {placement.size, delta_ms, icon.hovered});
  }
  commands_.restore(surface_);
}

void HomeScene::render_toolbar(double delta_ms) noexcept {
  const auto gates =
      ui::home_toolbar_identity_gates(state_.identity, state_.warp_active);
  if (!gates.outer) return;

  if (state_.shortcuts_allowed &&
      keyboard_.state(input::keys::escape).pressed) {
    ui::toggle_settings_page(selection_);
  }
  validate_selection();
  auto scene = state_.scene;
  scene.warp_active = state_.warp_active;
  ui::update_home_toolbar_alpha(
      side_toolbar_,
      {true, true, !ui::home_scene_gate(scene), std::nullopt, delta_ms});

  ui::HomeRootToolbarLayout layout(viewport_.logical.height);
  for (std::size_t slot = 0; slot < toolbar_.descriptors().size(); ++slot) {
    const auto& descriptor = toolbar_.descriptors()[slot];
    if (!descriptor.enabled ||
        descriptor.group != ui::ToolbarGroup::group_zero) {
      continue;
    }
    const bool category = category_gate(descriptor);
    const bool item = gates.live && category && item_gate(descriptor);
    toolbar_.update_alpha(
        slot, {true, gates.live, category, item, delta_ms});
    const auto placement = layout.group_zero(1.0f, toolbar_.alpha(slot));
    if (!placement) continue;
    render_item(slot, *placement, true, delta_ms);
    layout.advance_group_zero(*placement, toolbar_.alpha(slot));
  }

  if (!(static_cast<double>(side_toolbar_.alpha) > 0.0001)) return;
  for (std::size_t slot = 0; slot < toolbar_.descriptors().size(); ++slot) {
    const auto& descriptor = toolbar_.descriptors()[slot];
    if (!descriptor.enabled ||
        descriptor.group != ui::ToolbarGroup::group_one) {
      continue;
    }
    if (!descriptor.visibility ||
        !descriptor.visibility(descriptor.context)) {
      continue;
    }
    const bool eligible = category_gate(descriptor) && item_gate(descriptor);
    render_item(slot, layout.group_one(), eligible, delta_ms);
    layout.advance_group_one();
  }
}

void HomeScene::frame(double delta_ms) noexcept {
  commands_.clear();
  if (surface_extent_dirty_) {
    commands_.resize_canvas(surface_,
                            static_cast<std::uint32_t>(viewport_.pixels.width),
                            static_cast<std::uint32_t>(viewport_.pixels.height));
    surface_extent_dirty_ = false;
  }
  commands_.reset_transform(surface_);
  commands_.set_global_alpha(surface_, 1.0f);
  commands_.clear_canvas(surface_);
  commands_.save(surface_);
  commands_.set_transform(surface_, root_transform(viewport_));
  if (providers_.draw_home) {
    providers_.draw_home(providers_.context, commands_, surface_, viewport_,
                         delta_ms);
  }
  render_toolbar(delta_ms);
  ui::set_page(settings_, selection_.current);
  ui::advance(settings_, static_cast<float>(delta_ms));
  if (providers_.draw_overlay) {
    providers_.draw_overlay(providers_.context, commands_, registry_, viewport_,
                            delta_ms, surface_);
  }
  commands_.restore(surface_);
}

void HomeScene::finish_input() noexcept {
  keyboard_.finish_frame();
  pointer_.primary_pressed = false;
  pointer_.primary_released = false;
  pointer_.secondary_pressed = false;
}

}  // namespace florr::client::browser
