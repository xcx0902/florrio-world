#include "core/locale_selection.hpp"
#include "input/keyboard.hpp"
#include "render/canvas_commands.hpp"
#include "ui/debug_overlay.hpp"
#include "ui/viewport.hpp"

#include <cassert>
#include <string>

using namespace florr::client;

int main() {
  assert(core::select_startup_locale("zh_TW", "en-US") == "zh_TW");
  assert(core::select_startup_locale("pt", "zh-CN") == "pt_BR");
  assert(core::select_startup_locale("zh-CN", "ja-JP,en-US") == "ja_JP");
  assert(core::select_startup_locale({}, "fr-FR,zh-TW,en-US") == "zh_TW");
  assert(core::select_startup_locale({}, "EN-us,vi,en-GB") == "en_US");
  assert(core::select_startup_locale({}, "vn") == "vi_VN");
  const auto high = ui::make_ui_viewport({1280, 720}, 1.0f, ui::UiDevice::desktop);
  const auto low = ui::make_ui_viewport({640, 360}, 0.5f, ui::UiDevice::desktop);
  assert(high.logical.width == low.logical.width);
  assert(high.logical.height == low.logical.height);
  assert(high.scale * 0.5f == low.scale);
  assert(low.render_scale == 0.5f);

  ui::DebugOverlay overlay;
  input::Keyboard keyboard;
  assert(!overlay.memory_sample_due(false, false));
  overlay.frame(false, false, 0, 16, 123, high);
  assert(keyboard.dispatch({186, input::KeyLocation::standard, ";"}, true));
  overlay.frame(keyboard.state(input::keys::semicolon).pressed, true, 16, 16, 123, high);
  assert(!overlay.enabled());
  keyboard.finish_frame();
  assert(!keyboard.dispatch({186, input::KeyLocation::standard, ";"}, true));
  assert(!keyboard.state(input::keys::semicolon).pressed);
  keyboard.dispatch({186, input::KeyLocation::standard, ";"}, false);
  keyboard.dispatch({186, input::KeyLocation::standard, ";"}, true);
  overlay.frame(keyboard.state(input::keys::semicolon).pressed, false, 32, 16, 123, high);
  assert(overlay.enabled());
  assert(overlay.timing_text().empty());
  for (int frame = 1; frame <= 9; ++frame) {
    assert(overlay.memory_sample_due(false, false) == (frame == 9));
    assert(!overlay.memory_sample_due(true, false));
    overlay.frame(false, false, 32 + frame * 16, 16, 123, high);
  }
  assert(overlay.timing_text().starts_with("123 KB - 1280x720 - 16.0/16.0/16.0 ms"));
  const auto formatted = std::string(overlay.timing_text());
  overlay.frame(true, false, 192, 16, 123, high);
  assert(!overlay.enabled());
  assert(!overlay.memory_sample_due(false, false));
  overlay.frame(false, false, 10000, 16, 123, high);
  overlay.frame(true, false, 10016, 16, 123, high);
  assert(overlay.timing_text() == formatted);
  for (int frame = 1; frame <= 200; ++frame)
    overlay.frame(false, false, 10016 + frame * 16, 16, 123, high);
  assert(overlay.sample_count() == 101);

  static render::CanvasCommands commands;
  commands.resize_canvas(0, 1280, 720);
  const auto surface = commands.create_surface(0, 0, 32, 16);
  assert(commands.surface_count() == 2);
  assert(commands.surface_pixel_count() == 1280u * 720u + 32u * 16u);
  commands.clear();
  assert(commands.surface_count() == 2);
  commands.resize_canvas(surface, 64, 32);
  assert(commands.surface_pixel_count() == 1280u * 720u + 64u * 32u);
  commands.release_surface(surface);
  assert(commands.surface_count() == 1);
  commands.reset();
  assert(commands.surface_count() == 0);
}
