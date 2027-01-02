#pragma once

#include <cstdint>

namespace florr::client::ui {

enum class UiDevice {
  desktop,
  phone,
  tablet,
};

struct PixelExtent {
  std::int32_t width{};
  std::int32_t height{};
};

struct UiViewport {
  PixelExtent pixels;
  PixelExtent logical;
  float scale{};
  float render_scale{1.0f};
};

float render_resolution_scale(std::uint8_t quality) noexcept;
float ui_viewport_scale(PixelExtent pixels, float render_scale,
                        UiDevice device) noexcept;
UiViewport make_ui_viewport(PixelExtent pixels, float render_scale,
                            UiDevice device) noexcept;

}  // namespace florr::client::ui
