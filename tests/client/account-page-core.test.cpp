#include "core/localization_data.hpp"
#include "ui/account_page.hpp"

#include <cassert>
#include <array>
#include <cstring>
#include <memory>

namespace {
using namespace florr::client;

struct Fixture {
  core::LocalizationCatalog catalog;
  render::TextMeasurer measurer{
      {this,
       [](void*, std::string_view text, float size) noexcept {
         return static_cast<double>(text.size()) * size * 0.5;
       }, nullptr, nullptr, false, true}};
  net::HomeProfileHeader profile;
  input::InputRegistry registry;
  render::CanvasCommands commands;
  ui::PageSelection selection{.current = ui::account_page};
  ui::UiViewport viewport{{844, 390}, {844, 390}, 1.0f};
  std::unique_ptr<ui::AccountPage> page;
  bool touch_layout{true};

  Fixture() {
    catalog.load_resources(core::resources());
    catalog.select_locale("en-US");
    profile.nickname = "Guest";
    page = std::make_unique<ui::AccountPage>(
        measurer, catalog,
        core::ScalarClock{this, [](void*) noexcept { return 1000.0; }},
        250.0f, true,
        ui::AccountPageCallbacks{
            .context = this,
            .state = [](void* user) noexcept {
              return ui::AccountContentState{
                  .profile = &static_cast<Fixture*>(user)->profile};
            }});
  }

  void frame(input::PointerFrame pointer = {}, input::Point wheel = {}) {
    commands.clear();
    registry.dispatch_frame(pointer);
    page->frame(commands, registry, selection, viewport, 16.0, touch_layout, false, 9);
    (void)wheel;
  }
};

void assert_panel_palette(const render::CanvasCommands& commands) {
  const auto bytes = commands.command_bytes();
  std::size_t cursor = 0;
  const auto read_byte = [&]() {
    assert(cursor < bytes.size());
    return static_cast<std::uint8_t>(bytes[cursor++]);
  };
  const auto read_context = [&]() {
    assert(cursor + sizeof(std::uint32_t) <= bytes.size());
    std::uint32_t value;
    std::memcpy(&value, bytes.data() + cursor, sizeof(value));
    cursor += sizeof(value);
    assert(value == 9);
  };
  assert(read_byte() == 3);
  read_context();
  auto opcode = read_byte();
  if (opcode == 25) {
    read_context();
    cursor += sizeof(float);
    opcode = read_byte();
  }
  assert(opcode == 6);
  read_context();
  cursor += sizeof(float) * 6;
  assert(read_byte() == 21);
  read_context();
  assert((std::array{read_byte(), read_byte(), read_byte()} ==
          std::array<std::uint8_t, 3>{142, 107, 181}));
  assert(read_byte() == 22);
  read_context();
  assert((std::array{read_byte(), read_byte(), read_byte()} ==
          std::array<std::uint8_t, 3>{115, 87, 147}));
}
}  // namespace

int main() {
  static Fixture fixture;
  for (unsigned frame = 0; frame < 100; ++frame) fixture.frame();
  assert(fixture.page->rendered());
  assert(fixture.page->panel_alpha() > 0.99f);
  assert_panel_palette(fixture.commands);
  assert(!fixture.registry.previous_registrations().empty());
  for (const auto* target : fixture.registry.previous_registrations())
    assert(!target->gesture_target);
  fixture.frame({.position = {400, 250},
                 .primary_down = true, .primary_pressed = true});
  fixture.frame({.position = {400, 100}, .primary_down = true}, {0, 3});
  assert(fixture.page->scroll_offset() == 0);
  fixture.frame({.position = {400, 100}, .primary_released = true});
  fixture.touch_layout = false;
  fixture.frame();
  assert_panel_palette(fixture.commands);
  fixture.page->release(fixture.commands, fixture.registry);
  assert(fixture.registry.previous_registrations().empty());
}
