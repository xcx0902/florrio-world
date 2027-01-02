#include "core/changelog.hpp"
#include "ui/changelog_page.hpp"

#include <cassert>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string_view>

namespace ui = florr::client::ui;
namespace input = florr::client::input;
namespace render = florr::client::render;

namespace {

struct Host {
  static double width(void*, std::string_view text, float size) noexcept {
    return static_cast<double>(text.size()) * size * 0.5;
  }
  static render::FontBounds bounds(void*, float size) noexcept {
    return {-size * 0.7f, size * 0.2f};
  }
  static std::uint32_t eviction(void*, std::uint32_t) noexcept { return 0; }
  static double now(void*) noexcept { return 1000.0; }

  render::TextMeasurementHost callbacks() noexcept {
    return {.context = this,
            .width = width,
            .font_bounds = bounds,
            .eviction_index = eviction,
            .native_font_bounds = true,
            .cache_measurements = true};
  }
};

struct Fixture {
  Host host;
  render::TextMeasurer measurer{host.callbacks()};
  ui::ChangelogPage page{measurer, host.callbacks(), {&host, Host::now}};
  render::CanvasCommands commands;
  input::InputRegistry registry;
  ui::PageSelection selection{.current = ui::changelog_page};
  ui::UiViewport viewport{
      {.width = 1280, .height = 720},
      {.width = 1829, .height = 1029},
      0.7f};
  std::uint32_t surface{9};
  ui::SettingsInputFacts facts{};
  ui::SettingsInputMode mode{};

  void advance() {
    commands.clear();
    registry.dispatch_frame({});
    page.frame(commands, registry, selection, viewport, 16.0, {}, {},
               ui::UiDevice::desktop, surface, facts, mode);
  }

  void settle() {
    for (unsigned index = 0; index < 100; ++index) advance();
  }

  void frame_with_wheel(input::Point wheel) {
    commands.clear();
    const input::PointerFrame pointer{.position = {140.0f, 140.0f}};
    registry.dispatch_frame(pointer);
    page.frame(commands, registry, selection, viewport, 16.0, pointer, wheel,
               ui::UiDevice::desktop, surface, facts, mode);
  }

  void frame_with_pointer(input::PointerFrame pointer, input::Point wheel = {}) {
    commands.clear();
    page.frame(commands, registry, selection, viewport, 16.0, pointer, wheel,
               ui::UiDevice::desktop, surface, facts, mode);
  }

  void touch_frame(std::span<const input::TouchEvent> events = {},
                   ui::UiDevice device = ui::UiDevice::phone) {
    commands.clear();
    registry.dispatch_frame({}, events);
    page.frame(commands, registry, selection, viewport, 16.0, {}, {}, device,
               surface, facts, mode);
  }
};

void reveal_precision_and_gates() {
  ui::ChangelogPanelMotion motion;
  assert(!ui::changelog_panel_visible(motion));
  assert(!ui::changelog_panel_interactive(motion, true));
  ui::advance_changelog_panel(motion, 16.0f, true);
  assert(motion.alpha > 0.0f && motion.alpha < 0.9f);
  const float first = motion.alpha;
  ui::advance_changelog_panel(motion, -16.0f, true);
  assert(motion.alpha == first);
  ui::advance_changelog_panel(motion, 0.0f, true);
  assert(motion.alpha == first);
  motion.alpha = std::numeric_limits<float>::denorm_min();
  assert(ui::changelog_panel_visible(motion));
  motion.alpha = 0.9f;
  assert(!ui::changelog_panel_interactive(motion, true));
  motion.alpha = std::nextafter(0.9f, 1.0f);
  assert(ui::changelog_panel_interactive(motion, true));
  assert(!ui::changelog_panel_interactive(motion, false));

  // A closed page remains drawable below the Settings page's cutoff.
  static Fixture fixture;
  fixture.settle();
  fixture.selection.current = ui::home_page;
  fixture.settle();
  assert(fixture.page.panel_alpha() > 0.0f);
  assert(fixture.page.panel_alpha() < 0.00001f);
  assert(fixture.page.rendered());
}

void reveal_scroll_layout_and_close() {
  // The page owns wrapped entry lines and four stateful scroll components;
  // keep it off Emscripten's constrained test stack.
  static Fixture fixture;
  fixture.settle();
  assert(fixture.page.rendered());
  assert(fixture.page.panel_alpha() > 0.99f);
  assert(fixture.page.content_height() > 1000.0f);
  assert(fixture.commands.command_size() > 0);

  const float original_height = fixture.page.content_height();
  for (unsigned index = 0; index < 5; ++index)
    fixture.frame_with_wheel({0.0f, 1.0f});
  assert(fixture.page.scroll_offset() > 0.0f);
  assert(fixture.page.scroll_offset() < original_height);

  // Replacing the source rebuilds the typed document and resets old scroll.
  fixture.page.set_source(
      "# comment\n\nJuly 20th 2025\n\tFirst line.\n\tSecond line.\n");
  fixture.advance();
  assert(fixture.page.content_height() < original_height);
  assert(fixture.page.scroll_offset() == 0.0f);

  // Restore the full embedded document and settle the close-control region.
  fixture.page.set_source(
      florr::client::core::changelog_resource("en_US"));
  fixture.settle();
  const input::PointerFrame release{
      .position = {338.5f, 63.4f},
      .primary_down = false,
      .primary_pressed = true,
      .primary_released = true,
  };
  assert(fixture.registry.dispatch_pointer(release,
                                           fixture.registry.generation()));
  assert(fixture.registry.cursor() == input::CursorStyle::pointer);
  fixture.frame_with_pointer(release);
  assert(fixture.selection.current == ui::home_page);
}

void read_callback_precedes_visibility() {
  struct Observation {
    Fixture* fixture{};
    unsigned calls{};
    float alpha{};
  };
  static Fixture fixture;
  Observation observation{&fixture};
  fixture.page.set_callbacks(
      {&observation, [](void* user) {
         auto& value = *static_cast<Observation*>(user);
         ++value.calls;
         value.alpha = value.fixture->page.panel_alpha();
       }});
  fixture.page.frame(fixture.commands, fixture.registry, fixture.selection,
                     fixture.viewport, 0.0, {}, {}, ui::UiDevice::desktop,
                     fixture.surface);
  assert(observation.calls == 1);
  assert(observation.alpha == 0.0f);
  assert(!fixture.page.rendered());
  fixture.advance();
  assert(observation.calls == 2);
  assert(observation.alpha > 0.0f);
  fixture.selection.current = ui::home_page;
  fixture.advance();
  assert(observation.calls == 2);
  fixture.page.set_callbacks({});
}

void shared_document_binding() {
  static Fixture fixture;
  const auto embedded_height = [&] {
    fixture.advance();
    return fixture.page.content_height();
  }();
  const auto document = florr::client::core::parse_changelog("Shared\n\tBody\n");
  fixture.page.bind_document(document);
  fixture.advance();
  assert(fixture.page.content_height() < embedded_height);
  const float shared_height = fixture.page.content_height();
  fixture.frame_with_wheel({0.0f, 1.0f});
  fixture.page.bind_document(document);
  fixture.advance();
  assert(fixture.page.content_height() == shared_height);
  fixture.page.unbind_document();
  fixture.advance();
  assert(fixture.page.content_height() == embedded_height);
  fixture.page.bind_document(document);
  fixture.page.set_source("\n# Empty replacement\n");
  fixture.advance();
  assert(fixture.page.content_height() < shared_height);
}

void original_content_height_fixtures() {
  static Fixture fixture;
  constexpr std::array cases{
      std::pair<std::string_view, float>{"A\n\tBody\n", 117.19999694824219f},
      std::pair<std::string_view, float>{"A\n\tFirst\n\tSecond\n",
                                       136.79998779296875f},
      std::pair<std::string_view, float>{"A\n\t\n", 97.5999984741211f},
      std::pair<std::string_view, float>{"A\n\tFirst\nB\n\tSecond\n",
                                       204.8000030517578f},
      std::pair<std::string_view, float>{"# empty\n", 29.600000381469727f},
  };
  for (const auto& [source, height] : cases) {
    fixture.page.set_source(source);
    fixture.advance();
    assert(fixture.page.content_height() == height);
  }
}

void real_touch_scroll_ownership() {
  static Fixture fixture;
  fixture.facts.mobile = true;
  fixture.viewport = {{844, 390}, {844, 390}, 1.0f};
  for (unsigned frame = 0; frame < 100; ++frame) fixture.touch_frame();
  const input::TouchIdentifier first{-9007199254740991LL};
  const input::TouchIdentifier second{9007199254740991LL};
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::begin, first, {200.0f, 300.0f}}});
  assert(fixture.registry.active_touch_count() == 1);
  const auto* owner = fixture.registry.touch_contacts()[0].gesture_target;
  assert(owner && owner->gesture_target);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::move, first, {200.0f, 220.0f}}});
  assert(fixture.page.scroll_offset() > 0.0f);

  // Ownership persists outside the viewport. Another finger pauses the sole
  // pointer capture; removing it reacquires without a position jump.
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::move, first, {200.0f, 90.0f}}});
  const float outside = fixture.page.scroll_offset();
  assert(outside > 0.0f);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::begin, second, {250.0f, 260.0f}}});
  assert(fixture.registry.active_touch_count() == 2);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::end, second, {250.0f, 260.0f}}});
  assert(fixture.registry.active_touch_count() == 1);
  assert(fixture.registry.touch_contacts()[0].gesture_target == owner);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::end, first, {200.0f, 90.0f}}});
  assert(fixture.registry.active_touch_count() == 0);
  assert(fixture.selection.current == ui::changelog_page);

  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::begin, second, {250.0f, 260.0f}}});
  fixture.page.release(fixture.commands, fixture.registry);
  assert(fixture.registry.active_touch_count() == 1);
  assert(!fixture.registry.touch_contacts()[0].gesture_target);
  assert(!fixture.registry.touch_contacts()[0].click_target);
  fixture.registry.reset();
}

void input_mode_is_independent_of_device() {
  static Fixture fixture;
  fixture.facts.registered_touch_devices = 1;
  fixture.mode.desktop_controls = true;
  fixture.viewport = {{844, 390}, {844, 390}, 1.0f};
  for (unsigned frame = 0; frame < 100; ++frame) fixture.touch_frame();

  // Mouse content dragging never creates a gesture pointer.
  for (const auto pointer : std::array{
           input::PointerFrame{.position = {200, 300}, .primary_down = true,
                               .primary_pressed = true},
           input::PointerFrame{.position = {200, 200}, .primary_down = true},
           input::PointerFrame{.position = {200, 200}, .primary_released = true}}) {
    fixture.registry.dispatch_frame(pointer);
    fixture.frame_with_pointer(pointer);
  }
  assert(fixture.page.scroll_offset() == 0);
  fixture.frame_with_wheel({0, 1});
  assert(fixture.page.scroll_offset() > 0);

  fixture.page.set_source(florr::client::core::changelog_resource("en_US"));
  fixture.touch_frame();
  assert(fixture.page.scroll_offset() == 0);
  fixture.mode.desktop_controls = false;
  fixture.frame_with_wheel({0, 1});
  assert(fixture.page.scroll_offset() == 0);

  // Real touch capture also works in a desktop-sized layout and physics mode.
  fixture.mode.desktop_controls = true;
  const input::TouchIdentifier id{123456789012345LL};
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::begin, id, {200, 300}}}, ui::UiDevice::desktop);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::move, id, {200, 200}}}, ui::UiDevice::desktop);
  assert(fixture.page.scroll_offset() > 0);
  fixture.touch_frame(std::array{input::TouchEvent{
      input::TouchPhase::end, id, {200, 200}}}, ui::UiDevice::desktop);
  fixture.page.release(fixture.commands, fixture.registry);
}

void wheel_owner_and_release_are_distinct() {
  static Fixture fixture;
  fixture.settle();
  auto wheel_frame = [&](input::PointerFrame pointer) {
    fixture.registry.dispatch_frame(pointer);
    fixture.frame_with_pointer(pointer, {0, 1});
  };
  wheel_frame({.position = {800, 600}});
  assert(fixture.page.scroll_offset() == 0);
  wheel_frame({.position = {140, 140}, .primary_down = true,
               .primary_pressed = true});
  assert(fixture.page.scroll_offset() == 0);
  wheel_frame({.position = {140, 140}, .primary_released = true});
  assert(fixture.page.scroll_offset() > 0);
}

void scrollbar_drag_ends_when_mouse_is_released() {
  static Fixture fixture;
  std::string source = "July 20th 2025\n";
  for (unsigned i = 0; i < 40; ++i) source += "\tBody line.\n";
  fixture.page.set_source(source);
  fixture.settle();
  const auto frame = [&](input::PointerFrame pointer) {
    fixture.registry.dispatch_frame(pointer);
    fixture.frame_with_pointer(pointer);
  };
  frame({.position = {350.0f, 94.0f}, .primary_down = true,
         .primary_pressed = true});
  frame({.position = {350.0f, 120.0f}, .primary_down = true});
  frame({.position = {350.0f, 120.0f}, .primary_released = true});
  assert(fixture.page.scroll_offset() > 0);
  for (unsigned i = 0; i < 100; ++i)
    frame({.position = {350.0f, 120.0f}});
  const float released = fixture.page.scroll_offset();
  for (unsigned i = 0; i < 100; ++i)
    frame({.position = {350.0f, 300.0f}});
  assert(fixture.page.scroll_offset() == released);
}

void wheel_arbitration_across_overlapping_controllers() {
  static Fixture fixture;
  fixture.settle();
  input::PointerTarget foreground{.id = {100}, .accepts_wheel = true};
  const input::PointerFrame pointer{.position = {140, 140}};
  const auto region = input::rectangle(
      {1, 0, 0, 1, 0, 0}, 100, 100, 100, 100);
  fixture.registry.register_target(foreground, region);
  fixture.registry.dispatch_frame(pointer);
  assert(fixture.registry.wheel_target() == &foreground);
  fixture.frame_with_pointer(pointer, {0, 1});
  assert(fixture.page.scroll_offset() == 0);

  // A topmost ordinary control may own the mouse without owning the wheel.
  foreground.accepts_wheel = false;
  fixture.registry.register_target(foreground, region);
  fixture.registry.dispatch_frame(pointer);
  assert(fixture.registry.selected_target() == foreground.id);
  assert(fixture.registry.wheel_target() != &foreground);
  assert(fixture.registry.wheel_target() != nullptr);
  fixture.frame_with_pointer(pointer, {0, 1});
  assert(fixture.page.scroll_offset() > 0);
  fixture.registry.forget_target(foreground);
  fixture.page.release(fixture.commands, fixture.registry);
  assert(!fixture.registry.wheel_target());
}

}  // namespace

int main() {
  reveal_precision_and_gates();
  reveal_scroll_layout_and_close();
  read_callback_precedes_visibility();
  shared_document_binding();
  original_content_height_fixtures();
  real_touch_scroll_ownership();
  input_mode_is_independent_of_device();
  wheel_owner_and_release_are_distinct();
  scrollbar_drag_ends_when_mouse_is_released();
  wheel_arbitration_across_overlapping_controllers();
  return 0;
}
