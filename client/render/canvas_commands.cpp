#include "render/canvas_commands.hpp"

namespace florr::client::render {
namespace {

constexpr float full_turn = 0x1.921fb6p+2f;

}  // namespace

std::uint32_t CanvasCommands::begin(std::uint8_t opcode) const noexcept {
  if (size_ >= bytes_.size()) __builtin_trap();
  bytes_[size_++] = static_cast<std::byte>(opcode);
  return size_;
}

void CanvasCommands::context(std::uint8_t opcode,
                             std::uint32_t context) const noexcept {
  record(opcode, context);
}

void CanvasCommands::scalar(std::uint8_t opcode, std::uint32_t context,
                            float value) const noexcept {
  record(opcode, context, value);
}

void CanvasCommands::point(std::uint8_t opcode, std::uint32_t context,
                           float x, float y) const noexcept {
  record(opcode, context, x, y);
}

void CanvasCommands::four_scalars(std::uint8_t opcode, std::uint32_t context,
                                  std::array<float, 4> values) const noexcept {
  record(opcode, context, values[0], values[1], values[2], values[3]);
}

void CanvasCommands::six_scalars(std::uint8_t opcode, std::uint32_t context,
                                 std::array<float, 6> values) const noexcept {
  record(opcode, context, values[0], values[1], values[2], values[3],
         values[4], values[5]);
}

void CanvasCommands::byte(std::uint8_t opcode, std::uint32_t context,
                          std::uint8_t value) const noexcept {
  record(opcode, context, value);
}

void CanvasCommands::word(std::uint8_t opcode, std::uint32_t context,
                          std::uint32_t value) const noexcept {
  record(opcode, context, value);
}

void CanvasCommands::color(std::uint8_t opcode, std::uint32_t context,
                           std::uint32_t red, std::uint32_t green,
                           std::uint32_t blue) const noexcept {
  record(opcode, context, static_cast<std::uint8_t>(red),
         static_cast<std::uint8_t>(green), static_cast<std::uint8_t>(blue));
}

void CanvasCommands::save(std::uint32_t context) const noexcept {
  this->context(3, context);
}

void CanvasCommands::restore(std::uint32_t context) const noexcept {
  this->context(4, context);
}

void CanvasCommands::reset_transform(std::uint32_t context) const noexcept {
  this->context(5, context);
}

void CanvasCommands::fill(std::uint32_t context) const noexcept {
  this->context(8, context);
}

void CanvasCommands::stroke(std::uint32_t context) const noexcept {
  this->context(9, context);
}

void CanvasCommands::clip(std::uint32_t context) const noexcept {
  this->context(12, context);
}

void CanvasCommands::begin_path(std::uint32_t context) const noexcept {
  this->context(14, context);
}

void CanvasCommands::close_path(std::uint32_t context) const noexcept {
  this->context(15, context);
}

void CanvasCommands::clear_canvas(std::uint32_t context) const noexcept {
  this->context(17, context);
}

void CanvasCommands::begin_layer(std::uint32_t context) const noexcept {
  this->context(73, context);
}

void CanvasCommands::end_layer(std::uint32_t context) const noexcept {
  this->context(74, context);
}

void CanvasCommands::set_transform(
    std::uint32_t context, std::array<float, 6> matrix) const noexcept {
  six_scalars(6, context, matrix);
}

void CanvasCommands::resize_canvas(std::uint32_t context, std::uint32_t width,
                                   std::uint32_t height) const noexcept {
  surfaces_[context] = {width, height};
  record(7, context, width, height);
}

void CanvasCommands::set_direction(std::uint32_t context,
                                   bool left_to_right) const noexcept {
  byte(2, context, static_cast<std::uint8_t>(left_to_right));
}

void CanvasCommands::set_global_alpha(std::uint32_t context,
                                      float alpha) const noexcept {
  scalar(25, context, alpha);
}

void CanvasCommands::set_line_width(std::uint32_t context,
                                    float width) const noexcept {
  scalar(33, context, width);
}

void CanvasCommands::set_font_size(std::uint32_t context,
                                   float pixels) const noexcept {
  scalar(42, context, pixels);
}

void CanvasCommands::set_text_align(std::uint32_t context,
                                    TextAlign align) const noexcept {
  byte(43, context, static_cast<std::uint8_t>(align));
}

void CanvasCommands::set_line_cap(std::uint32_t context,
                                  LineCap cap) const noexcept {
  byte(44, context, static_cast<std::uint8_t>(cap));
}

void CanvasCommands::set_line_join(std::uint32_t context,
                                   LineJoin join) const noexcept {
  byte(45, context, static_cast<std::uint8_t>(join));
}

void CanvasCommands::set_miter_limit(std::uint32_t context,
                                     float limit) const noexcept {
  scalar(46, context, limit);
}

void CanvasCommands::set_line_dash(std::uint32_t context, float first,
                                   float second) const noexcept {
  record(47, context, first, second);
}

void CanvasCommands::reset_line_dash(std::uint32_t context) const noexcept {
  this->context(48, context);
}

void CanvasCommands::set_line_dash_offset(std::uint32_t context,
                                          float offset) const noexcept {
  scalar(49, context, offset);
}

void CanvasCommands::set_composite_operation(
    std::uint32_t context, CompositeOperation operation) const noexcept {
  byte(50, context, static_cast<std::uint8_t>(operation));
}

void CanvasCommands::set_image_smoothing(std::uint32_t context,
                                         bool enabled) const noexcept {
  byte(52, context, static_cast<std::uint8_t>(enabled));
}

void CanvasCommands::set_fill_color(std::uint32_t context, std::uint32_t red,
                                    std::uint32_t green,
                                    std::uint32_t blue) const noexcept {
  color(21, context, red, green, blue);
}

void CanvasCommands::set_stroke_color(std::uint32_t context,
                                      std::uint32_t red, std::uint32_t green,
                                      std::uint32_t blue) const noexcept {
  color(22, context, red, green, blue);
}

void CanvasCommands::set_fill_gradient(std::uint32_t context,
                                       std::uint32_t gradient) const noexcept {
  word(23, context, gradient);
}

void CanvasCommands::set_stroke_gradient(
    std::uint32_t context, std::uint32_t gradient) const noexcept {
  word(24, context, gradient);
}

void CanvasCommands::move_to(std::uint32_t context, float x,
                             float y) const noexcept {
  point(26, context, x, y);
}

void CanvasCommands::line_to(std::uint32_t context, float x,
                             float y) const noexcept {
  point(27, context, x, y);
}

void CanvasCommands::quadratic_to(
    std::uint32_t context, std::array<float, 4> points) const noexcept {
  four_scalars(28, context, points);
}

void CanvasCommands::bezier_to(
    std::uint32_t context, std::array<float, 6> points) const noexcept {
  six_scalars(29, context, points);
}

void CanvasCommands::rect(std::uint32_t context,
                          std::array<float, 4> bounds) const noexcept {
  four_scalars(16, context, bounds);
}

void CanvasCommands::clear_rect(std::uint32_t context,
                                std::array<float, 4> bounds) const noexcept {
  four_scalars(18, context, bounds);
}

void CanvasCommands::fill_rect(std::uint32_t context,
                               std::array<float, 4> bounds) const noexcept {
  four_scalars(19, context, bounds);
}

void CanvasCommands::stroke_rect(std::uint32_t context,
                                 std::array<float, 4> bounds) const noexcept {
  four_scalars(20, context, bounds);
}

void CanvasCommands::rounded_rect(
    std::uint32_t context, std::array<float, 8> values) const noexcept {
  record(30, context, values[0], values[1], values[2], values[3],
         values[4], values[5], values[6], values[7]);
}

void CanvasCommands::arc(std::uint32_t context, float x, float y,
                         float radius, float start, float end,
                         bool anticlockwise) const noexcept {
  record(31, context, x, y, radius, start, end,
         static_cast<std::uint8_t>(anticlockwise));
}

void CanvasCommands::ellipse(std::uint32_t context, float x, float y,
                             float radius_x, float radius_y,
                             float rotation) const noexcept {
  record(32, context, x, y, radius_x, radius_y, rotation, 0.0f, full_turn,
         std::uint8_t{0});
}

void CanvasCommands::fill_path(std::uint32_t context, std::uint32_t path,
                               FillRule rule) const noexcept {
  record(10, context, path, static_cast<std::uint8_t>(rule));
}

void CanvasCommands::stroke_path(std::uint32_t context,
                                 std::uint32_t path) const noexcept {
  record(11, context, path);
}

void CanvasCommands::quadratic_to_path(
    std::uint32_t context, std::array<float, 4> points) const noexcept {
  four_scalars(68, context, points);
}

std::uint32_t CanvasCommands::create_path() const noexcept {
  const auto id = take_id(next_path_id_, free_paths_, free_path_count_);
  create_path(id);
  return id;
}

void CanvasCommands::create_path(std::uint32_t path) const noexcept {
  record(61, path);
}

void CanvasCommands::release_path(std::uint32_t path) const noexcept {
  record(62, path);
  return_id(free_paths_, free_path_count_, path);
}

void CanvasCommands::path_move_to(std::uint32_t path, float x,
                                  float y) const noexcept {
  record(63, path, x, y);
}

void CanvasCommands::path_line_to(std::uint32_t path, float x,
                                  float y) const noexcept {
  record(64, path, x, y);
}

void CanvasCommands::path_rect(std::uint32_t path,
                               std::array<float, 4> bounds) const noexcept {
  four_scalars(65, path, bounds);
}

void CanvasCommands::path_arc(std::uint32_t path, float x, float y,
                              float radius, float start, float end,
                              bool anticlockwise) const noexcept {
  record(66, path, x, y, radius, start, end,
         static_cast<std::uint8_t>(anticlockwise));
}

void CanvasCommands::path_ellipse(std::uint32_t path, float x, float y,
                                  float radius_x, float radius_y,
                                  float rotation, float start, float end,
                                  bool anticlockwise) const noexcept {
  record(67, path, x, y, radius_x, radius_y, rotation, start, end,
         static_cast<std::uint8_t>(anticlockwise));
}

void CanvasCommands::path_quadratic_to(
    std::uint32_t path, std::array<float, 4> points) const noexcept {
  four_scalars(68, path, points);
}

void CanvasCommands::path_bezier_to(
    std::uint32_t path, std::array<float, 6> points) const noexcept {
  six_scalars(69, path, points);
}

void CanvasCommands::path_close(std::uint32_t path) const noexcept {
  record(70, path);
}

void CanvasCommands::draw_canvas(std::uint32_t context, std::uint32_t canvas,
                                 float x, float y) const noexcept {
  record(34, context, canvas, x, y);
}

void CanvasCommands::draw_canvas(std::uint32_t context, std::uint32_t canvas,
                                 std::array<float, 4> bounds) const noexcept {
  record(35, context, canvas, bounds[0], bounds[1], bounds[2], bounds[3]);
}

void CanvasCommands::draw_canvas(
    std::uint32_t context, std::uint32_t canvas,
    std::array<float, 8> source_and_destination) const noexcept {
  record(36, context, canvas, source_and_destination[0],
         source_and_destination[1], source_and_destination[2],
         source_and_destination[3], source_and_destination[4],
         source_and_destination[5], source_and_destination[6],
         source_and_destination[7]);
}

void CanvasCommands::draw_image(std::uint32_t context,
                                std::uint32_t image) const noexcept {
  record(37, context, image, 0.0f, 0.0f);
}

void CanvasCommands::draw_image(
    std::uint32_t context, std::uint32_t image,
    std::array<float, 4> destination) const noexcept {
  record(38, context, image, destination[0], destination[1], destination[2],
         destination[3]);
}

void CanvasCommands::draw_image(
    std::uint32_t context, std::uint32_t image,
    std::array<float, 8> source_and_destination) const noexcept {
  record(39, context, image, source_and_destination[0],
         source_and_destination[1], source_and_destination[2],
         source_and_destination[3], source_and_destination[4],
         source_and_destination[5], source_and_destination[6],
         source_and_destination[7]);
}

std::uint32_t CanvasCommands::load_image(
    std::string_view source,
    std::span<const std::byte> embedded_bytes) const noexcept {
  if (source.find('\0') != std::string_view::npos ||
      embedded_bytes.size() > 0xffffffffu) __builtin_trap();
  const auto id = take_id(next_image_id_, free_images_, free_image_count_);
  record(71, id);
  append_text_bytes(source);
  append(static_cast<std::uint32_t>(embedded_bytes.size()));
  if (embedded_bytes.size() > bytes_.size() - size_) __builtin_trap();
  if (!embedded_bytes.empty()) {
    std::memcpy(bytes_.data() + size_, embedded_bytes.data(),
                embedded_bytes.size());
    size_ += static_cast<std::uint32_t>(embedded_bytes.size());
  }
  return id;
}

void CanvasCommands::release_image(std::uint32_t image) const noexcept {
  record(72, image);
  return_id(free_images_, free_image_count_, image);
}

std::uint32_t CanvasCommands::create_linear_gradient(
    std::uint32_t context, float x0, float y0, float x1,
    float y1) const noexcept {
  const auto id = take_id(next_gradient_id_, free_gradients_, free_gradient_count_);
  record(56, id, context, x0, y0, x1, y1);
  return id;
}

std::uint32_t CanvasCommands::create_radial_gradient(
    std::uint32_t context, float radius) const noexcept {
  return create_radial_gradient(context, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                radius);
}

std::uint32_t CanvasCommands::create_radial_gradient(
    std::uint32_t context, float x0, float y0, float radius0, float x1,
    float y1, float radius1) const noexcept {
  const auto id = take_id(next_gradient_id_, free_gradients_, free_gradient_count_);
  record(57, id, context, x0, y0, radius0, x1, y1, radius1);
  return id;
}

std::uint32_t CanvasCommands::create_conic_gradient(
    std::uint32_t context, float start, float x, float y) const noexcept {
  const auto id = take_id(next_gradient_id_, free_gradients_, free_gradient_count_);
  record(58, id, context, start, x, y);
  return id;
}

void CanvasCommands::add_gradient_color_stop(
    std::uint32_t gradient, float offset, std::uint32_t red,
    std::uint32_t green, std::uint32_t blue,
    std::uint32_t alpha) const noexcept {
  record(59, gradient, offset, static_cast<std::uint8_t>(red),
         static_cast<std::uint8_t>(green), static_cast<std::uint8_t>(blue),
         static_cast<std::uint8_t>(alpha));
}

void CanvasCommands::release_gradient(std::uint32_t gradient) const noexcept {
  record(60, gradient);
  return_id(free_gradients_, free_gradient_count_, gradient);
}

void CanvasCommands::fill_text(std::uint32_t context, std::string_view text,
                               float x, float y) const noexcept {
  record(40, context, x, y);
  append_text_bytes(text);
}

void CanvasCommands::stroke_text(std::uint32_t context, std::string_view text,
                                 float x, float y) const noexcept {
  record(41, context, x, y);
  append_text_bytes(text);
}

std::uint32_t CanvasCommands::take_id(
    std::uint32_t& next, std::array<std::uint32_t, 4096>& free_ids,
    std::uint32_t& free_count) const noexcept {
  if (free_count != 0) {
    const auto id = free_ids[--free_count];
    return id;
  }
  if (next == 0) __builtin_trap();
  return next++;
}

void CanvasCommands::return_id(std::array<std::uint32_t, 4096>& free_ids,
                               std::uint32_t& free_count,
                               std::uint32_t id) const noexcept {
  if (free_count >= free_ids.size()) __builtin_trap();
  free_ids[free_count++] = id;
}

std::uint32_t CanvasCommands::create_surface(
    std::uint32_t flags, std::uint32_t option, std::uint32_t width,
    std::uint32_t height) const noexcept {
  const auto id = take_id(next_surface_id_, free_surfaces_, free_surface_count_);
  surfaces_[id] = {width, height};
  record(0, id, width, height,
         static_cast<std::uint8_t>(option ? flags | 2 : flags));
  return id;
}

std::uint32_t CanvasCommands::create_surface_from_element(
    std::string_view element_id, bool alpha) const noexcept {
  if (element_id.find('\0') != std::string_view::npos) __builtin_trap();
  const auto id = take_id(next_surface_id_, free_surfaces_, free_surface_count_);
  surfaces_[id] = {};
  record(53, id);
  append_text_bytes(element_id);
  append(static_cast<std::uint8_t>(alpha));
  return id;
}

void CanvasCommands::release_surface(std::uint32_t surface) const noexcept {
  surfaces_.erase(surface);
  record(1, surface);
  return_id(free_surfaces_, free_surface_count_, surface);
}

void CanvasCommands::append_text_bytes(std::string_view text) const noexcept {
  const auto terminator = text.find('\0');
  const auto count = terminator == std::string_view::npos ? text.size() : terminator;
  if (count >= 0xffffffffu) __builtin_trap();
  if (size_ >= bytes_.size() || count > bytes_.size() - size_ - 1u) __builtin_trap();
  if (count != 0) std::memcpy(bytes_.data() + size_, text.data(), count);
  size_ += static_cast<std::uint32_t>(count);
  bytes_[size_++] = std::byte{0};
}

void CanvasCommands::append_text(std::string_view text) const noexcept {
  append_text_bytes(text);
}

}  // namespace florr::client::render
