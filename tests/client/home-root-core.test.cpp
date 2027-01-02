#include "ui/home_root.hpp"

#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numbers>

namespace {

namespace ui = florr::client::ui;
namespace input = florr::client::input;

struct Gates {
  unsigned visibility_calls{};
  unsigned eligibility_calls{};
  unsigned attention_calls{};
  bool visible{true};
  bool eligible{true};
  bool attention{true};
};

bool visible(void* context) noexcept {
  auto& gates = *static_cast<Gates*>(context);
  ++gates.visibility_calls;
  return gates.visible;
}

bool eligible(void* context) noexcept {
  auto& gates = *static_cast<Gates*>(context);
  ++gates.eligibility_calls;
  return gates.eligible;
}

bool attention(void* context) noexcept {
  auto& gates = *static_cast<Gates*>(context);
  ++gates.attention_calls;
  return gates.attention;
}

void group_zero_layout() {
  ui::HomeRootToolbarLayout layout(1080);
  assert(!layout.group_zero(1.0f, 0.0f));
  assert(!layout.group_zero(1.0f, 0.0001f));
  const auto tiny = layout.group_zero(
      1.0f, std::nextafter(0.0001f, std::numeric_limits<float>::infinity()));
  assert(tiny && tiny->center.x == 32.5f);

  const auto first = layout.group_zero(1.0f, 1.0f);
  assert(first && first->center.x == 32.5f && first->center.y == 32.5f);
  assert(first->size == 45.0f && first->radius == 3.0f);
  assert(first->border_width == 4.0f);
  assert(first->tooltip_offset.x == 0.0f);
  assert(first->tooltip_offset.y == 32.5f);
  assert(layout.group_zero(1.0f, 1.0f)->center.x == 32.5f);

  layout.advance_group_zero(*first, 0.5f);
  const auto second = layout.group_zero(2.0f, 0.5f);
  assert(second && second->center.x == 60.0f);
  assert(second->size == 90.0f && second->center.y == -78.75f);
  assert(second->tooltip_offset.y == 55.0f);
  layout.advance_group_zero(*second, 1.0f);
  assert(layout.group_zero(1.0f, 1.0f)->center.x == 160.0f);

  const auto nonfinite = layout.group_zero(
      1.0f, std::numeric_limits<float>::quiet_NaN());
  assert(nonfinite && std::isnan(nonfinite->center.y));
}

void group_one_layout_and_gates() {
  ui::HomeRootToolbarLayout layout(1080);
  const auto first = layout.group_one();
  assert(first.center.x == 40.0f && first.center.y == 1040.0f);
  assert(first.tooltip_offset.x == 45.0f && first.tooltip_offset.y == 0.0f);
  assert(first.size == 60.0f && first.radius == 4.0f);
  assert(first.border_width == 4.0f);

  ui::HomeToolbarDescriptor descriptor;
  Gates gates;
  descriptor.context = &gates;
  descriptor.visibility = visible;
  descriptor.eligibility = eligible;
  assert(!ui::home_toolbar_group_one_eligibility(descriptor, true));
  assert(gates.visibility_calls == 0 && gates.eligibility_calls == 0);
  descriptor.group = ui::ToolbarGroup::group_one;
  gates.visible = false;
  assert(!ui::home_toolbar_group_one_eligibility(descriptor, true));
  assert(gates.visibility_calls == 1 && gates.eligibility_calls == 0);
  assert(layout.group_one().center.y == 1040.0f);

  gates.visible = true;
  const auto category_denied =
      ui::home_toolbar_group_one_eligibility(descriptor, false);
  assert(category_denied && !*category_denied);
  assert(gates.eligibility_calls == 0);
  layout.advance_group_one();
  assert(layout.group_one().center.y == 965.0f);

  gates.eligible = false;
  const auto item_denied =
      ui::home_toolbar_group_one_eligibility(descriptor, true);
  assert(item_denied && !*item_denied && gates.eligibility_calls == 1);
  descriptor.visibility = nullptr;
  descriptor.eligibility = nullptr;
  assert(*ui::home_toolbar_group_one_eligibility(descriptor, true));
}

void button_geometry() {
  ui::HomeRootToolbarLayout layout(1080);
  const auto placement = layout.group_one();
  const auto button = ui::home_root_toolbar_button(
      7, {2.0f, 3.0f, 4.0f, 5.0f, 11.0f, 13.0f}, placement,
      {119, 119, 119}, false, 5, 5);
  assert(button.context == 7);
  assert((button.transform ==
          input::Affine{2.0f, 3.0f, 4.0f, 5.0f, 4251.0f, 5333.0f}));
  assert(button.x == -30.0f && button.y == -30.0f);
  assert(button.width == 60.0f && button.height == 60.0f);
  assert(button.radius == 4.0f && button.border_width == 4.0f);
  assert(!button.interactive && button.active);
  const auto action = ui::home_root_toolbar_button(
      1, {1, 0, 0, 1, 0, 0}, *layout.group_zero(1.0f, 1.0f),
      {88, 101, 242}, true, ui::home_page, ui::home_page);
  assert(!action.active && action.interactive);
  assert(action.x == -22.5f && action.radius == 3.0f);
}

void tooltip_fade() {
  const float first =
      ui::home_toolbar_tooltip_alpha(0.0f, true, true, 5, 0, 16.0);
  assert(std::bit_cast<std::uint32_t>(first) == 0x3e947337u);
  assert(first > 0.0f && first < 1.0f);
  assert(ui::home_toolbar_tooltip_alpha(first, true, true, 5, 5, 16.0) < first);
  assert(ui::home_toolbar_tooltip_alpha(first, false, true, 5, 0, 16.0) < first);
  assert(ui::home_toolbar_tooltip_alpha(first, true, false, 5, 0, 16.0) < first);
  assert(ui::home_toolbar_tooltip_alpha(0.0f, true, true, 0, 0, 16.0) == first);
  assert(ui::home_toolbar_tooltip_alpha(0.5f, true, true, 5, 0, -16.0) == 0.5f);
  assert(std::isnan(ui::home_toolbar_tooltip_alpha(
      0.0f, true, true, 5, 0, std::numeric_limits<double>::quiet_NaN())));
}

void icon_interaction() {
  input::PointerTarget target;
  input::PointerTarget other;
  const input::InputGeneration frame{2};
  target.pointer.generation = frame;
  assert(!ui::home_toolbar_icon_interacting(target, frame, nullptr));
  assert(!ui::home_toolbar_icon_interacting(target, frame, &other));
  assert(ui::home_toolbar_icon_interacting(target, frame, &target));
  target.pointer.hovered = true;
  assert(ui::home_toolbar_icon_interacting(target, frame, nullptr));
  assert(ui::home_toolbar_icon_interacting(target, frame, &target));
  target.pointer.generation = {1};
  assert(!ui::home_toolbar_icon_interacting(target, frame, nullptr));
  assert(!ui::home_toolbar_icon_interacting(target, frame, &target));
}

void emphasis_animation() {
  ui::HomeToolbarDescriptor descriptor;
  Gates gates;
  descriptor.context = &gates;
  descriptor.attention = attention;
  descriptor.page = 5;
  float phase = 0.25f;
  const auto animated =
      ui::update_home_toolbar_emphasis(phase, descriptor, 0, 250.0);
  assert(phase == 0.5f && animated.scale == 1.1f);
  assert(std::abs(animated.rotation_radians) < 1e-15);
  assert(gates.attention_calls == 1);
  ui::update_home_toolbar_emphasis(phase, descriptor, 0, 750.0);
  assert(phase == 0.25f);

  const auto selected =
      ui::update_home_toolbar_emphasis(phase, descriptor, 5, 16.0);
  assert(selected.scale == 1.0f && selected.rotation_radians == 0.0);
  assert(phase > 0.25f && phase < 1.0f);
  assert(gates.attention_calls == 2);
  gates.attention = false;
  const auto inactive =
      ui::update_home_toolbar_emphasis(phase, descriptor, 0, 16.0);
  assert(inactive.scale == 1.0f && inactive.rotation_radians == 0.0);
  assert(gates.attention_calls == 3);

  descriptor.page = ui::home_page;
  gates.attention = true;
  phase = 0.0f;
  ui::update_home_toolbar_emphasis(phase, descriptor, ui::home_page, 125.0);
  assert(phase == 0.125f && gates.attention_calls == 4);
}

}  // namespace

int main() {
  group_zero_layout();
  group_one_layout_and_gates();
  button_geometry();
  tooltip_fade();
  icon_interaction();
  emphasis_animation();
}
