#pragma once

#include "ui/button.hpp"
#include "ui/home_toolbar.hpp"

#include <cstdint>
#include <optional>

namespace florr::client::ui {

struct HomeRootToolbarPlacement {
  input::Point center{};
  input::Point tooltip_offset{};
  float size{};
  float radius{};
  float border_width{};
};

class HomeRootToolbarLayout {
 public:
  explicit HomeRootToolbarLayout(std::int32_t logical_height) noexcept;

  std::optional<HomeRootToolbarPlacement> group_zero(
      float button_scale, float availability_alpha) const noexcept;
  HomeRootToolbarPlacement group_one() const noexcept;

  // f3969 advances after rendering and reloads the availability alpha.
  void advance_group_zero(const HomeRootToolbarPlacement& placement,
                          float availability_alpha) noexcept;
  void advance_group_one() noexcept;

 private:
  float horizontal_x_{32.5f};
  float vertical_y_{};
};

// nullopt omits the item; false retains a disabled gray button.
std::optional<bool> home_toolbar_group_one_eligibility(
    const HomeToolbarDescriptor& descriptor, bool category_gate) noexcept;

ButtonView home_root_toolbar_button(
    std::uint32_t context, const input::Affine& parent,
    const HomeRootToolbarPlacement& placement, ButtonColor color,
    bool interactive, PageId page, PageId selected_page) noexcept;

bool home_toolbar_icon_interacting(
    const input::PointerTarget& target, input::InputGeneration generation,
    const input::PointerTarget* focused) noexcept;

float home_toolbar_tooltip_alpha(float current, bool pointer_current,
                                 bool hovered, PageId page,
                                 PageId selected_page,
                                 double delta_ms) noexcept;

struct HomeToolbarEmphasis {
  float scale{1.0f};
  double rotation_radians{};
};

HomeToolbarEmphasis update_home_toolbar_emphasis(
    float& phase, const HomeToolbarDescriptor& descriptor,
    PageId selected_page, double delta_ms) noexcept;

}  // namespace florr::client::ui
