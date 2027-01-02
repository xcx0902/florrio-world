#include "ui/viewport.hpp"

#include <cmath>
#include <limits>

namespace florr::client::ui {
namespace {

std::int32_t logical_extent(std::int32_t pixels, float scale) noexcept {
  const float extent = std::ceil(static_cast<float>(pixels) / scale);
  if (std::abs(extent) < 0x1p+31f) {
    return static_cast<std::int32_t>(extent);
  }
  return std::numeric_limits<std::int32_t>::min();
}

}  // namespace

float render_resolution_scale(std::uint8_t quality) noexcept {
  return quality == 0 ? 0.5f : 1.0f;
}

float ui_viewport_scale(PixelExtent pixels, float render_scale,
                        UiDevice device) noexcept {
  const double vertical = static_cast<double>(pixels.height) / 1080.0;
  const double horizontal = static_cast<double>(pixels.width) / 1920.0;
  const double dominant = vertical > horizontal ? vertical : horizontal;
  const float device_scale = device == UiDevice::phone ? 1.5f : 1.0f;
  const float scale = device_scale * static_cast<float>(dominant);
  if (device != UiDevice::desktop) return scale;
  const float minimum = render_scale * 0.7f;
  return scale < minimum ? minimum : scale;
}

UiViewport make_ui_viewport(PixelExtent pixels, float render_scale,
                            UiDevice device) noexcept {
  const float scale = ui_viewport_scale(pixels, render_scale, device);
  return {pixels,
          {logical_extent(pixels.width, scale),
           logical_extent(pixels.height, scale)},
          scale, render_scale};
}

}  // namespace florr::client::ui
