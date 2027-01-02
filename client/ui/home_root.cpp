#include "ui/home_root.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace florr::client::ui {
namespace {

constexpr double kTooltipFadeRate = 0x1.5ea0304af4705p-6;

input::Affine translated(const input::Affine& parent,
                         input::Point position) noexcept {
  const auto [a, b, c, d, x, y] = parent;
  const float zero_x = x * 0.0f;
  const float zero_y = y * 0.0f;
  return {zero_x + a + c * 0.0f, zero_y + b + d * 0.0f,
          zero_x + c + a * 0.0f, zero_y + d + b * 0.0f,
          x + a * position.x + c * position.y,
          y + b * position.x + d * position.y};
}

}  // namespace

HomeRootToolbarLayout::HomeRootToolbarLayout(
    std::int32_t logical_height) noexcept
    : vertical_y_(static_cast<float>(logical_height) + -30.0f + -10.0f) {}

std::optional<HomeRootToolbarPlacement> HomeRootToolbarLayout::group_zero(
    float button_scale, float availability_alpha) const noexcept {
  if (static_cast<double>(availability_alpha) < 0.0001) return std::nullopt;
  const float size = button_scale * 45.0f;
  const float y = static_cast<float>(
      32.5 - (1.0 - static_cast<double>(availability_alpha)) *
                 static_cast<double>(size + 32.5f + 100.0f));
  return HomeRootToolbarPlacement{{horizontal_x_, y},
                                 {0.0f, size * 0.5f + 10.0f},
                                 size,
                                 3.0f,
                                 4.0f};
}

HomeRootToolbarPlacement HomeRootToolbarLayout::group_one() const noexcept {
  return {{40.0f, vertical_y_}, {45.0f, 0.0f}, 60.0f, 4.0f, 4.0f};
}

void HomeRootToolbarLayout::advance_group_zero(
    const HomeRootToolbarPlacement& placement,
    float availability_alpha) noexcept {
  horizontal_x_ += availability_alpha * (placement.size + 10.0f);
}

void HomeRootToolbarLayout::advance_group_one() noexcept {
  vertical_y_ += -75.0f;
}

std::optional<bool> home_toolbar_group_one_eligibility(
    const HomeToolbarDescriptor& descriptor, bool category_gate) noexcept {
  if (descriptor.group != ToolbarGroup::group_one) return std::nullopt;
  if (descriptor.visibility && !descriptor.visibility(descriptor.context)) {
    return std::nullopt;
  }
  return category_gate &&
         (!descriptor.eligibility ||
          descriptor.eligibility(descriptor.context));
}

ButtonView home_root_toolbar_button(
    std::uint32_t context, const input::Affine& parent,
    const HomeRootToolbarPlacement& placement, ButtonColor color,
    bool interactive, PageId page, PageId selected_page) noexcept {
  ButtonView result;
  result.context = context;
  result.transform = translated(parent, placement.center);
  result.x = placement.size * -0.5f;
  result.y = result.x;
  result.width = placement.size;
  result.height = placement.size;
  result.border_width = placement.border_width;
  result.radius = placement.radius;
  result.color = color;
  result.interactive = interactive;
  result.active = page != home_page && page == selected_page;
  return result;
}

bool home_toolbar_icon_interacting(
    const input::PointerTarget& target, input::InputGeneration generation,
    const input::PointerTarget* focused) noexcept {
  return target.pointer.generation == generation &&
         (target.pointer.hovered || focused == &target);
}

float home_toolbar_tooltip_alpha(float current, bool pointer_current,
                                 bool hovered, PageId page,
                                 PageId selected_page,
                                 double delta_ms) noexcept {
  const bool target = pointer_current && hovered &&
                      (page == home_page || page != selected_page);
  const double start = static_cast<double>(current);
  const double raw = std::expm1(delta_ms * -kTooltipFadeRate);
  const double weight = raw > 0.0 ? 0.0 : std::min(-raw, 1.0);
  double next = (static_cast<double>(target) - start) * weight + start;
  if (weight > 0.0 && next == start) {
    next = std::nextafter(start, static_cast<double>(target));
  }
  return static_cast<float>(next);
}

HomeToolbarEmphasis update_home_toolbar_emphasis(
    float& phase, const HomeToolbarDescriptor& descriptor,
    PageId selected_page, double delta_ms) noexcept {
  const bool selected =
      descriptor.page != home_page && descriptor.page == selected_page;
  if (selected || !descriptor.attention ||
      !descriptor.attention(descriptor.context)) {
    ToolbarAnimationState transition{phase};
    update_home_toolbar_alpha(
        transition, {true, true, true, std::nullopt, delta_ms});
    phase = transition.alpha;
    return {};
  }

  phase = std::fmod(
      static_cast<float>(delta_ms / 1000.0 + static_cast<double>(phase)), 1.0f);
  const float twice = phase + phase;
  const float four_times = twice + twice;
  const double pi = std::numbers::pi_v<double>;
  return {static_cast<float>(
              (std::cos(static_cast<double>(twice) * pi) * -0.5 + 0.5) *
                  0.1 +
              1.0),
          std::sin(static_cast<double>(four_times) * pi) * 0.1};
}

}  // namespace florr::client::ui
