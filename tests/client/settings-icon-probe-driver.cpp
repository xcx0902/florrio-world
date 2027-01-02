#include "ui/home_toolbar_icons.hpp"

#include <bit>
#include <cstdint>
#include <iostream>
#include <memory>

int main() {
  using namespace florr::client;
  auto commands = std::make_unique<render::CanvasCommands>();
  std::uint64_t initial, elapsed;
  unsigned interacting;
  while (std::cin >> std::hex >> initial >> elapsed >> interacting) {
    commands->reset();
    ui::SettingsIconState state{.rotation_radians = std::bit_cast<double>(initial)};
    ui::ToolbarIconContext context{.id = 0};
    ui::render_settings_toolbar_icon(
        *commands, context, state,
        {.size = 45.0f,
         .delta_ms = std::bit_cast<double>(elapsed),
         .hovered = interacting != 0});
    std::cout << std::hex << std::bit_cast<std::uint64_t>(state.rotation_radians)
              << '\n';
  }
}
