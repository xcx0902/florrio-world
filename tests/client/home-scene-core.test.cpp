#include "browser/home_scene.hpp"

#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace {

namespace browser = florr::client::browser;
namespace input = florr::client::input;
namespace render = florr::client::render;
namespace ui = florr::client::ui;

struct Observation {
  std::vector<unsigned> order;
  std::vector<std::uint8_t> slots;
  std::vector<input::Affine> transforms;
  std::vector<ui::ButtonColor> colors;
  std::vector<float> alphas;
};

void icon(void* context, render::CanvasCommands&,
          const browser::HomeToolbarIconInput& input) noexcept {
  auto& observed = *static_cast<Observation*>(context);
  observed.order.push_back(3);
  observed.slots.push_back(input.descriptor.slot);
  observed.transforms.push_back(input.button.transform);
  observed.colors.push_back(input.button.color);
  observed.alphas.push_back(input.availability_alpha);
}

void tooltip(void* context, render::CanvasCommands&,
             const browser::HomeToolbarIconInput&, input::Point,
             float) noexcept {
  static_cast<Observation*>(context)->order.push_back(1);
}

ui::ButtonColor color(void* context) noexcept {
  static_cast<Observation*>(context)->order.push_back(2);
  return {142, 107, 181};
}

bool yes(void*) noexcept { return true; }
bool no(void*) noexcept { return false; }

browser::HomeSceneState guest_state() noexcept {
  browser::HomeSceneState result;
  result.identity.guest_selected = true;
  return result;
}

void only(browser::HomeScene& scene, std::span<const std::size_t> slots) {
  for (auto& descriptor : scene.toolbar().descriptors()) descriptor.enabled = false;
  for (const auto slot : slots) scene.toolbar().descriptors()[slot].enabled = true;
}

void step(browser::HomeScene& scene, double delta_ms) {
  scene.dispatch_input();
  scene.frame(delta_ms);
  scene.finish_input();
}

void offline_first_frame() {
  static browser::HomeScene scene(9);
  scene.resize({1280, 720});
  assert(scene.viewport().scale == 0.7f);
  assert(scene.viewport().logical.width == 1829);
  assert(scene.viewport().logical.height == 1029);
  step(scene, 16.0);
  assert(scene.input_registry().registration_count() == 0);
  assert(scene.selected_page() == ui::home_page);
  static render::CanvasCommands expected;
  expected.resize_canvas(9, 1280, 720);
  expected.reset_transform(9);
  expected.set_global_alpha(9, 1.0f);
  expected.clear_canvas(9);
  expected.save(9);
  expected.set_transform(9, {0.7f, 0, 0, 0.7f, 0, 0});
  expected.restore(9);
  assert(scene.commands().command_size() == expected.command_size());
  assert(std::memcmp(scene.commands().command_data(), expected.command_data(),
                     expected.command_size()) == 0);

  expected.clear();
  expected.reset_transform(9);
  expected.set_global_alpha(9, 1.0f);
  expected.clear_canvas(9);
  expected.save(9);
  expected.set_transform(9, {0.7f, 0, 0, 0.7f, 0, 0});
  expected.restore(9);
  scene.resize({1280, 720});
  step(scene, 16.0);
  assert(scene.commands().command_size() == expected.command_size());
  assert(std::memcmp(scene.commands().command_data(), expected.command_data(),
                     expected.command_size()) == 0);

  scene.set_surface(11);
  scene.resize({1920, 1080});
  expected.clear();
  expected.resize_canvas(11, 1920, 1080);
  expected.reset_transform(11);
  expected.set_global_alpha(11, 1.0f);
  expected.clear_canvas(11);
  expected.save(11);
  expected.set_transform(11, {1, 0, 0, 1, 0, 0});
  expected.restore(11);
  step(scene, 16.0);
  assert(scene.commands().command_size() == expected.command_size());
  assert(std::memcmp(scene.commands().command_data(), expected.command_data(),
                     expected.command_size()) == 0);
}

void toolbar_order_and_mouse() {
  static browser::HomeScene scene(4);
  Observation observed;
  scene.set_state(guest_state());
  only(scene, std::array<std::size_t, 1>{3});
  auto& descriptor = scene.toolbar().descriptors()[3];
  descriptor.context = &observed;
  descriptor.color = color;
  scene.set_providers({&observed, nullptr, icon, tooltip});
  step(scene, 1000000.0);
  assert((observed.order == std::vector<unsigned>{1, 2, 3}));
  assert((observed.slots == std::vector<std::uint8_t>{3}));
  assert((observed.transforms[0] == input::Affine{1, 0, 0, 1, 32.5f, 32.5f}));
  assert(observed.alphas[0] == 1.0f);
  assert(scene.input_registry().registration_count() == 1);

  scene.pointer({{32.5f, 32.5f}, true, true});
  step(scene, 16.0);
  assert(scene.input_registry().focused_target() != nullptr);
  const auto* focused = scene.input_registry().focused_target();
  assert(scene.selected_page() == ui::home_page);
  scene.pointer({{32.5f, 32.5f}, false, false, true});
  step(scene, 16.0);
  assert(scene.selected_page() == ui::settings_page);
  assert(scene.settings_state().page == ui::settings_page);
  assert(scene.settings_state().alpha > 0.0f);
  scene.pointer({{900, 700}});
  step(scene, 16.0);
  assert(scene.selected_page() == ui::settings_page);
  assert(scene.input_registry().focused_target() == focused);
  assert(ui::home_toolbar_icon_interacting(
      *focused, scene.input_registry().generation(), focused));
  scene.blur();
  assert(scene.input_registry().registration_count() == 1);
  scene.reset_input();
  assert(scene.input_registry().registration_count() == 0);
}

void selected_toolbar_page_remains_clickable_and_switchable() {
  static browser::HomeScene scene;
  scene.set_state(guest_state());
  only(scene, std::array<std::size_t, 3>{3, 4, 9});
  step(scene, 1000000.0);
  const auto click = [&](float x) {
    scene.pointer({{x, 32.5f}, true, true});
    step(scene, 16.0);
    scene.pointer({{x, 32.5f}, false, false, true});
    step(scene, 16.0);
  };
  click(32.5f);
  assert(scene.selected_page() == ui::settings_page);
  click(87.5f);
  assert(scene.selected_page() == ui::account_page);
  click(142.5f);
  assert(scene.selected_page() == ui::changelog_page);
  click(142.5f);
  assert(scene.selected_page() == ui::home_page);
  click(32.5f);
  assert(scene.selected_page() == ui::settings_page);
  click(32.5f);
  assert(scene.selected_page() == ui::home_page);
}

void input_edges_have_frame_tail_ownership() {
  static browser::HomeScene scene;
  scene.set_state(guest_state());
  only(scene, std::array<std::size_t, 1>{3});
  assert(scene.key({27, input::KeyLocation::standard, "Escape"}, true));
  scene.dispatch_input();
  scene.frame(16.0);
  assert(scene.selected_page() == ui::settings_page);
  assert(scene.keyboard().state(input::keys::escape).pressed);
  scene.finish_input();
  assert(!scene.keyboard().state(input::keys::escape).pressed);
  assert(scene.keyboard().state(input::keys::escape).held);
  assert(!scene.key({27, input::KeyLocation::standard, "Escape"}, true));
  step(scene, 16.0);
  assert(scene.selected_page() == ui::settings_page);
  assert(scene.key({27, input::KeyLocation::standard, "Escape"}, false));
  step(scene, 16.0);
  assert(scene.key({27, input::KeyLocation::standard, "Escape"}, true));
  step(scene, 16.0);
  assert(scene.selected_page() == ui::home_page);
  scene.blur();
  assert(!scene.keyboard().state(input::keys::escape).held);
}

void side_toolbar_requires_scene_and_native_providers() {
  static browser::HomeScene scene;
  Observation observed;
  auto state = guest_state();
  scene.set_state(state);
  only(scene, std::array<std::size_t, 2>{1, 2});
  scene.set_providers({&observed, nullptr, icon, tooltip});
  step(scene, 1000000.0);
  assert(observed.slots.empty());
  state.scene.current_entry_available = true;
  state.scene.current_scene_available = true;
  scene.set_state(state);
  step(scene, 1000000.0);
  assert(observed.slots.empty());

  auto descriptors = scene.toolbar().descriptors();
  descriptors[1].visibility = yes;
  descriptors[1].eligibility = no;
  descriptors[2].visibility = yes;
  descriptors[2].eligibility = yes;
  step(scene, 1000000.0);
  assert((observed.slots == std::vector<std::uint8_t>{1, 2}));
  assert((observed.order == std::vector<unsigned>{1, 3, 1, 3}));
  assert((observed.transforms[0] == input::Affine{1, 0, 0, 1, 40, 1040}));
  assert((observed.transforms[1] == input::Affine{1, 0, 0, 1, 40, 965}));
  assert((observed.colors[0] == ui::ButtonColor{119, 119, 119}));
  assert(scene.input_registry().registration_count() == 1);

  observed = {};
  descriptors[1].visibility = no;
  step(scene, 16.0);
  assert((observed.slots == std::vector<std::uint8_t>{2}));
  assert(observed.transforms[0][5] == 1040);
}

void group_zero_animation_and_qq_language() {
  static browser::HomeScene scene;
  Observation observed;
  auto state = guest_state();
  scene.set_state(state);
  only(scene, std::array<std::size_t, 2>{3, 11});
  scene.set_providers({&observed, nullptr, icon, tooltip});
  step(scene, 16.0);
  assert((observed.slots == std::vector<std::uint8_t>{3}));
  assert(std::bit_cast<std::uint32_t>(observed.alphas[0]) == 0x3e45748fu);
  const float alpha = observed.alphas[0];
  assert(observed.transforms[0][5] ==
         static_cast<float>(32.5 - (1.0 - static_cast<double>(alpha)) * 177.5));
  state.browser_language_is_zh = true;
  scene.set_state(state);
  observed = {};
  step(scene, 1000000.0);
  assert((observed.slots == std::vector<std::uint8_t>{3, 11}));
  assert(observed.transforms[1][4] == 87.5f);
}

void settings_path_is_retained_across_frames() {
  static browser::HomeScene scene;
  scene.set_state(guest_state());
  only(scene, std::array<std::size_t, 1>{3});
  step(scene, 1000000.0);
  const auto first_size = scene.commands().command_size();
  step(scene, 16.0);
  assert(scene.commands().command_size() < first_size);
  assert(scene.input_registry().registration_count() == 1);
}

void blur_preserves_contacts_and_releases_held_edges() {
  static browser::HomeScene scene;
  input::PointerTarget target{.id = {100}};
  const auto region = input::rectangle(
      {1, 0, 0, 1, 0, 0}, 0, 0, 1920, 1080);
  scene.input_registry().register_target(target, region);
  scene.touch({input::TouchPhase::begin, {7}, {0.2f, 0.2f}});
  scene.blur();
  scene.dispatch_input();
  assert(target.pointer.active_touches == 1);
  assert(scene.input_registry().active_touch_count() == 1);

  scene.input_registry().register_target(target, region);
  scene.pointer({{400, 200}, true, true});
  assert(scene.key({27, input::KeyLocation::standard, "Escape"}, true));
  scene.blur();
  assert((scene.keyboard().state(input::keys::escape) ==
          input::KeyState{false, true, true}));
  assert(!scene.pointer_state().primary_down);
  assert(scene.pointer_state().primary_pressed);
  assert(scene.pointer_state().primary_released);
  scene.dispatch_input();
  assert(target.pointer.primary_released);
  assert(target.pointer.active_touches == 1);
  scene.finish_input();

  scene.input_registry().register_target(target, region);
  scene.touch({input::TouchPhase::end, {7}, {0.2f, 0.2f}});
  scene.dispatch_input();
  assert(target.pointer.active_touches == 0);
  assert(target.pointer.released_touches == 1);
  scene.reset_input();
  assert(scene.input_registry().active_touch_count() == 0);
}

}  // namespace

int main() {
  offline_first_frame();
  toolbar_order_and_mouse();
  selected_toolbar_page_remains_clickable_and_switchable();
  input_edges_have_frame_tail_ownership();
  side_toolbar_requires_scene_and_native_providers();
  group_zero_animation_and_qq_language();
  settings_path_is_retained_across_frames();
  blur_preserves_contacts_and_releases_held_edges();
}
