#include "ui/settings_page.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

namespace ui = florr::client::ui;
namespace input = florr::client::input;
namespace render = florr::client::render;

namespace {
double width(void*, std::string_view text, float size) noexcept {
  return static_cast<double>(text.size()) * size * 0.5;
}
double now(void*) noexcept { return 1000.0; }
}

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream values(line);
    unsigned initial_touch{}, current_touch{};
    int width_logical{}, height_logical{};
    float scale{1.0f}, wheel{};
    values >> initial_touch >> current_touch >> width_logical >> height_logical;
    values >> scale >> wheel;
    render::TextMeasurementHost host{.width = width};
    render::TextMeasurer measurer(host);
    ui::SettingsPage page(measurer, host, {nullptr, now});
    auto commands = std::make_unique<render::CanvasCommands>();
    input::InputRegistry registry;
    input::Keyboard keyboard;
    ui::SettingsModel settings;
    ui::reset(settings);
    settings.alpha = 1;
    settings.tab = ui::SettingsTab::graphics;
    ui::PageSelection selection{.current = ui::settings_page};
    const ui::UiViewport viewport{
        {static_cast<int>(width_logical * scale),
         static_cast<int>(height_logical * scale)},
        {width_logical, height_logical}, scale};
    for (const auto touch : {initial_touch, current_touch}) {
      commands->clear();
      registry.dispatch_frame({});
      page.frame(*commands, registry, settings, selection, viewport,
                 {.mobile = touch != 0}, true, 1000000.0, {}, keyboard, {},
                 ui::UiDevice::desktop, 77);
    }
    if (wheel != 0) {
      input::Point point{};
      for (const auto* target : registry.previous_registrations()) {
        if (target && target->accepts_wheel) {
          point = {(target->region[0].x + target->region[2].x) * 0.5f,
                   (target->region[0].y + target->region[2].y) * 0.5f};
          break;
        }
      }
      commands->clear();
      registry.dispatch_frame({.position = point});
      page.frame(*commands, registry, settings, selection, viewport,
                 {.mobile = current_touch != 0}, true, 16.0,
                 {.position = point}, keyboard, {0, wheel},
                 ui::UiDevice::desktop, 77);
    }
    for (const auto value : commands->command_bytes())
      std::cout << std::hex << std::setfill('0') << std::setw(2)
                << static_cast<unsigned>(value);
    std::cout << ' ' << std::dec << std::setprecision(9)
              << page.scroll_offset() << '\n';
  }
}
