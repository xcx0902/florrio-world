#include "ui/settings_page.hpp"

#include "input/keyboard.hpp"
#include "render/canvas_commands.hpp"

#include <algorithm>
#include <cmath>
#include <string_view>
#include <utility>

namespace florr::client::ui {
namespace {

constexpr input::InputTargetId scroll_target_id{0x5353434cu};
constexpr float outer_width_floor = 470.0f;
constexpr float outer_padding = 3.0f;
constexpr float page_inset = 10.0f;

input::Affine composed(const input::Affine& parent,
                       const input::Affine& local) noexcept {
  return {
      parent[4] * 0.0f + (parent[0] * local[0] + parent[2] * local[1]),
      parent[5] * 0.0f + (parent[1] * local[0] + parent[3] * local[1]),
      parent[4] * 0.0f + (parent[0] * local[2] + parent[2] * local[3]),
      parent[5] * 0.0f + (parent[1] * local[2] + parent[3] * local[3]),
      parent[4] + (parent[0] * local[4] + parent[2] * local[5]),
      parent[5] + (parent[1] * local[4] + parent[3] * local[5]),
  };
}

input::Affine root_transform(const UiViewport& viewport) noexcept {
  return {viewport.scale, 0.0f, 0.0f, viewport.scale, 0.0f, 0.0f};
}

std::size_t dropdown_index(SettingsDropdown kind) noexcept {
  const auto index = static_cast<std::size_t>(kind);
  if (index >= 3) __builtin_trap();
  return index;
}

std::size_t tab_index(SettingsTab tab) noexcept {
  return static_cast<std::size_t>(tab);
}

bool inside_point(const CheckboxClip& clip, input::Point point) noexcept {
  return !(point.x < clip.left || point.y < clip.top ||
           point.x > clip.left + clip.width ||
           point.y > clip.top + clip.height);
}

bool visible(CheckboxClip clip, input::Point origin,
             CheckboxExtent extent) noexcept {
  return !(clip.left > origin.x + extent.width ||
           clip.left + clip.width < origin.x ||
           clip.top > origin.y + extent.height ||
           clip.top + clip.height < origin.y);
}

bool read_model_setting(void* context) noexcept {
  const auto& binding = *static_cast<const SettingsModelBinding*>(context);
  return value(*binding.model, static_cast<std::uint8_t>(binding.field)) != 0;
}

bool write_model_setting(void* context, bool checked) noexcept {
  const auto& binding = *static_cast<const SettingsModelBinding*>(context);
  return set_field(*binding.model, static_cast<std::uint8_t>(binding.field),
                   checked);
}

std::uint32_t option_index(const SettingsDropdownOwner& owner,
                           std::string_view value) noexcept {
  const auto options = owner.options();
  for (std::size_t index = 0; index < options.size(); ++index) {
    if (owner.kind() == SettingsDropdown::realm) {
      if (const auto* choice =
              std::get_if<SettingsRealmChoice>(&options[index].value);
          choice && choice->realm == value)
        return static_cast<std::uint32_t>(index);
    } else if (owner.kind() == SettingsDropdown::language) {
      if (const auto* choice =
              std::get_if<SettingsLanguageChoice>(&options[index].value);
          choice && choice->locale == value)
        return static_cast<std::uint32_t>(index);
    }
  }
  return 0;
}

std::string_view default_setting_label(SettingField field) noexcept {
  switch (field) {
    case SettingField::equip_drops: return "Equip drops";
    case SettingField::auto_join_squads: return "Auto-join squads";
    case SettingField::show_damage_numbers: return "Show damage numbers";
    case SettingField::receive_squad_invites: return "Receive squad invites";
    case SettingField::hide_other_petals: return "Hide other petals";
    case SettingField::fixed_joystick: return "Fixed joystick";
    case SettingField::screen_shake: return "Screen shake";
    case SettingField::invert_attack: return "Invert attack button";
    case SettingField::invert_defend: return "Invert defend button";
    case SettingField::auto_save_loadout: return "Auto-save loadout";
    case SettingField::live_icons: return "Live icons";
    case SettingField::auto_search_petals:
      return "Search petals when opening inventory";
    case SettingField::movement_helper: return "Movement helper";
    case SettingField::keyboard_movement: return "Keyboard movement";
    case SettingField::touch_controls: return "Touch controls";
  }
  return {};
}

}  // namespace

SettingsPage::SettingsPage(render::TextMeasurer& measurer,
                           render::TextMeasurementHost host,
                           core::ScalarClock clock)
    : measurer_(measurer),
      host_(host),
      clock_(clock),
      chrome_(measurer),
      standard_(measurer, host),
      language_(measurer, SettingsDropdown::language,
                {"Language", "Automatic", {"Low", "Medium", "High"}}, 0),
      realm_(measurer, SettingsDropdown::realm,
             {"Realm", "Automatic", {"Low", "Medium", "High"},
              {"Juliett (US)", "Romeo (EU)", "Sierra (ASIA)"}},
             0),
      quality_(measurer, SettingsDropdown::quality,
               {"Quality", "Automatic", {"Low", "Medium", "High"}}, 2) {
  chrome_.set_labels("Settings", {"Game", "Graphics", "Controls", "Credits"});
  for (const auto& descriptor : settings_checkboxes())
    standard_.set_label(descriptor.field,
                        default_setting_label(descriptor.field));
  standard_.set_language_warning(
      "NOTE: will only take effect after game is restarted");
  standard_.set_auto_save_help(
      "If disabled, press [O] to save current loadout");
  credits_text_.set_text(SettingsCreditsText::made_by,
                         "Made by Matheus Valadares");
  credits_text_.set_text(SettingsCreditsText::game_icons,
                         "Some icons from game-icons.net");
  credits_text_.set_text(SettingsCreditsText::twemoji,
                         "Some icons from twemoji.twitter.com");
  credits_text_.set_text(SettingsCreditsText::tiles,
                         "Some tiles from kenney.nl");
  credits_text_.set_text(SettingsCreditsText::special_thanks,
                         "Special Thanks");
  credits_text_.set_text(SettingsCreditsText::translators, "Translators");
  credits_links_.set_label(SettingsCreditsLink::privacy_policy,
                           "Privacy Policy");
  credits_links_.set_label(SettingsCreditsLink::terms_of_service,
                           "Terms of Service");
  scroll_target_.id = scroll_target_id;
  for (std::size_t index = 0; index < dropdown_targets_.size(); ++index) {
    dropdown_targets_[index].id =
        dropdown_target_id(static_cast<SettingsDropdown>(index));
    const auto base = 0x53535000u + static_cast<std::uint32_t>(index) * 3u;
    popup_runtime_[index].target.id = {base};
    popup_runtime_[index].horizontal_target.id = {base + 1u};
    popup_runtime_[index].vertical_target.id = {base + 2u};
  }
  dropdown_focus_.fill(SettingsDropdownFocus::none);
  scroll_target_.gesture_target = true;
  scroll_target_.accepts_wheel = true;
  const auto checkboxes = settings_checkboxes();
  for (std::size_t index = 0;
       index < checkboxes.size() && index < model_bindings_.size(); ++index)
    model_bindings_[index].field = checkboxes[index].field;
}

void SettingsPage::set_chrome_labels(
    std::string_view title, const std::array<std::string_view, 4>& tabs) {
  chrome_.set_labels(title, tabs);
}

void SettingsPage::set_dropdown_labels(SettingsDropdown kind,
                                       SettingsDropdownLabels labels) {
  switch (kind) {
    case SettingsDropdown::language: language_.set_labels(labels); break;
    case SettingsDropdown::realm: realm_.set_labels(labels); break;
    case SettingsDropdown::quality: quality_.set_labels(labels); break;
  }
}

void SettingsPage::set_standard_label(SettingField field,
                                      std::string_view text) {
  standard_.set_label(field, text);
}

void SettingsPage::set_language_warning(std::string_view text) {
  standard_.set_language_warning(text);
}

void SettingsPage::set_auto_save_help(std::string_view text) {
  standard_.set_auto_save_help(text);
}

void SettingsPage::set_credits_text(SettingsCreditsText kind,
                                    std::string_view text) {
  credits_text_.set_text(kind, text);
}

bool SettingsPage::set_translators(std::string_view source) {
  return credits_text_.set_translators(source);
}

void SettingsPage::set_credits_link_label(SettingsCreditsLink kind,
                                          std::string_view text) {
  credits_links_.set_label(kind, text);
}

void SettingsPage::initialize_dropdown_selections() noexcept {
  if (dropdown_initialized_ || !preferences_) return;
  const auto& state = preferences_->preferences().state();
  quality_.restore_state({state.local.quality, 0, false});
  const auto saved_realm =
      preferences_->store().read(SettingsPreferenceKey::realm);
  realm_.restore_state(
      {saved_realm ? option_index(realm_, *saved_realm) : 0u, 0, false});
  const auto saved_language =
      preferences_->store().read(SettingsPreferenceKey::language);
  language_.restore_state(
      {saved_language ? option_index(language_, *saved_language) : 0u, 0,
       false});
  dropdown_initialized_ = true;
}

void SettingsPage::bind_preferences(SettingsBrowserPreferences& preferences) {
  preferences_ = &preferences;
  if (preferences_->initialized()) initialize_dropdown_selections();
}

void SettingsPage::apply_pending_realm() noexcept {
  if (!pending_realm_) return;
  pending_realm_ = false;
  if (!preferences_) return;
  const auto index = realm_.state().selected;
  const auto options = realm_.options();
  if (index >= options.size()) return;
  if (const auto* choice = std::get_if<SettingsRealmChoice>(&options[index].value))
    (void)preferences_->preferences().select_realm(index, *choice);
}

void SettingsPage::apply_pending_language_quality() noexcept {
  if (!preferences_) {
    pending_language_ = false;
    pending_quality_ = false;
    return;
  }
  if (pending_language_) {
    pending_language_ = false;
    const auto index = language_.state().selected;
    const auto options = language_.options();
    if (index < options.size())
      if (const auto* choice =
              std::get_if<SettingsLanguageChoice>(&options[index].value))
        (void)preferences_->preferences().select_language(*choice);
  }
  if (pending_quality_) {
    pending_quality_ = false;
    (void)preferences_->preferences().select_quality_index(
        quality_.state().selected);
  }
}

void SettingsPage::capture_sizing(bool touch_layout) noexcept {
  chrome_.measure({{outer_width_floor, 0.0f}, {outer_width_floor, 0.0f}},
                  touch_layout);
  sizing_.reserved_header = {0.0f, chrome_.metrics().size.minimum.height};
  sizing_.content_floor = {outer_width_floor, 0.0f};
  sizing_captured_ = true;
}

SettingsPage::Layout SettingsPage::layout_for(
    SettingsModel&, const SettingsInputFacts& facts, const UiViewport& viewport,
    double) noexcept {
  Layout layout;
  layout.input_mode = input_mode_;
  layout.touch_layout = settings_touch_layout(facts, input_mode_);
  if (!sizing_captured_) capture_sizing(layout.touch_layout);
  // Header reservation is captured once, but its live children still follow
  // the current input mode (notably the 25/50-pixel close control).
  chrome_.measure({{outer_width_floor, 0.0f}, {outer_width_floor, 0.0f}},
                  layout.touch_layout);
  const auto trial = place_settings_panel(
      panel_motion_, facts, input_mode_, viewport.logical.width,
      viewport.logical.height, 476.0f);
  const auto outer_content_constraints =
      settings_outer_content_constraints(trial.constraints, sizing_);
  const auto viewport_constraints =
      settings_scroll_view_constraints(selected_tab_, outer_content_constraints);
  const SettingsScrollLayoutStyle style{};
  const auto content_constraints =
      settings_scroll_content_constraints(viewport_constraints, style);
  CheckboxSizeRange content_size{};
  if (selected_tab_ == SettingsTab::credits) {
    layout.credits =
        credits_text_.measure(content_constraints, host_, measurer_);
    content_size = layout.credits.content.size;
  } else {
    const SettingsStandardDropdowns dropdowns{&language_, &realm_, &quality_};
    if (const auto measured = standard_.measure(
            {.tab = selected_tab_,
             .constraints = content_constraints,
             .input_facts = facts,
             .input_mode = input_mode_},
            dropdowns))
      layout.standard = *measured;
    content_size = layout.standard.stack.size;
  }
  layout.scroll =
      measure_settings_scroll_layout(viewport_constraints, content_size, style);
  layout.page = {viewport_constraints, content_constraints, content_size,
                 layout.scroll,
                 settings_scroll_page_size(selected_tab_, layout.scroll)};
  layout.page_size = layout.page.size.minimum;
  layout.outer = measure_settings_outer(
      {.constraints = trial.constraints,
       .sizing = sizing_,
       .content = layout.page.size,
       .touch_layout = layout.touch_layout});
  const auto placement = place_settings_panel(
      panel_motion_, facts, input_mode_, viewport.logical.width,
      viewport.logical.height, layout.outer.size.minimum.width);
  layout.panel_origin = placement.origin;
  // The wrapper centers both stacked children. The selected content owns a
  // separate centered adapter inside its six-pixel padding; on touch layouts
  // that adapter fills the available body while retaining the page's measured
  // dimensions.
  layout.header_origin = {
      layout.panel_origin.x + layout.outer.size.minimum.width * 0.5f -
          chrome_.metrics().size.minimum.width * 0.5f,
      layout.panel_origin.y};
  layout.page_origin = {
      layout.panel_origin.x +
          (layout.outer.size.minimum.width * 0.5f -
           layout.outer.padded_content.minimum.width * 0.5f) +
          outer_padding +
          (layout.outer.selected_content.minimum.width * 0.5f -
           layout.page_size.width * 0.5f),
      layout.panel_origin.y + sizing_.reserved_header.height + outer_padding +
          (layout.outer.selected_content.minimum.height * 0.5f -
           layout.page_size.height * 0.5f)};
  return layout;
}

input::ScreenClip SettingsPage::screen_clip(
    const Layout& layout, const UiViewport& viewport) const noexcept {
  const float page_x = layout.page_origin.x;
  const float page_y = layout.page_origin.y;
  const float left = (page_x + page_inset) * viewport.scale;
  const float top = (page_y + page_inset) * viewport.scale;
  const float right =
      (page_x + page_inset + layout.scroll.viewport.minimum.width) *
      viewport.scale;
  const float bottom =
      (page_y + page_inset + layout.scroll.viewport.minimum.height) *
      viewport.scale;
  return {left, top, right, bottom};
}

void SettingsPage::advance_scroll(
    ScrollState& scroll, const Layout& layout, const SettingsModel&,
    const UiViewport& viewport, const SettingsInputFacts&,
    input::InputRegistry& registry,
    const input::PointerFrame& pointer, input::Point wheel, double delta_ms,
    UiDevice device, bool interactive, bool dropdown_open) noexcept {
  const float page_x = layout.page_origin.x;
  const float page_y = layout.page_origin.y;
  const input::Point viewport_origin{
      (page_x + page_inset) * viewport.scale,
      (page_y + page_inset) * viewport.scale};
  const CheckboxExtent viewport_size{
      layout.scroll.viewport.minimum.width * viewport.scale,
      layout.scroll.viewport.minimum.height * viewport.scale};
  scroll_pointers_.clear();

  const auto valid = [](input::Point point) noexcept {
    return std::isfinite(point.x) && std::isfinite(point.y) &&
           point.x >= 0.0f && point.y >= 0.0f;
  };
  const auto mouse_id =
      SettingsScrollPointerId{SettingsScrollPointerId::Kind::mouse, -1};
  if (pointer.primary_down && valid(pointer.position)) {
    scroll_pointers_.push_back({mouse_id, pointer.position});
  }

  std::optional<SettingsScrollPointer> sole;
  std::size_t owned_touch_count = 0;
  std::optional<SettingsScrollPointer> owned_touch;
  for (const auto& contact : registry.touch_contacts()) {
    if (!contact.gesture_target || contact.gesture_target != &scroll_target_)
      continue;
    const auto id = SettingsScrollPointerId{
        SettingsScrollPointerId::Kind::touch,
        contact.point.identifier.value};
    const SettingsScrollPointer physical{id, contact.point.position};
    scroll_pointers_.push_back(physical);
    ++owned_touch_count;
    owned_touch = physical;
  }

  const std::span<const SettingsScrollPointer> live_span = scroll_pointers_;
  if (interactive && !dropdown_open) {
    if (owned_touch_count == 1 && owned_touch) {
      sole = owned_touch;
    }
  }
  const auto movement = advance_settings_scroll_capture(
      scroll.capture, scroll.motion, {sole, live_span});
  const auto& direct = scroll_target_.pointer;
  const bool direct_interaction =
      settings_scroll_direct_interaction(direct, registry.generation());
  const bool current_input = direct.generation == registry.generation();
  advance_settings_scroll(
      scroll.motion,
      {.viewport = viewport_size,
       .content = layout.scroll.padded_content.minimum,
       .elapsed_ms = delta_ms,
       .touch_physics = layout.touch_layout,
       .current_input = current_input,
       .direct_pointer_interaction = direct_interaction,
       .wheel_target = interactive && !dropdown_open &&
                       registry.wheel_target() == &scroll_target_,
       .wheel_delta = wheel.y,
       .pointer_movement = movement,
       .horizontal_scrollbar_dragged =
           scroll.scrollbars.horizontal.captured.has_value(),
       .vertical_scrollbar_dragged =
           scroll.scrollbars.vertical.captured.has_value(),
       .clock = clock_});
  SettingsScrollbarFrame bars{
      .origin = viewport_origin,
      .viewport = viewport_size,
      .content = layout.scroll.padded_content.minimum,
      .surface_pixels = viewport.pixels,
      .render_scale = viewport.render_scale,
      .device = device,
      .desktop_pointer_available = !layout.touch_layout,
      .elapsed_ms = delta_ms,
      .clock = clock_,
      .pointers = live_span,
  };
  if (interactive && pointer.primary_pressed) {
    if (inside_point(scroll.last_scrollbars.horizontal.bounds,
                     pointer.position) &&
        !layout.touch_layout)
      bars.activated_horizontal = mouse_id;
    if (inside_point(scroll.last_scrollbars.vertical.bounds,
                     pointer.position) &&
        !layout.touch_layout)
      bars.activated_vertical = mouse_id;
  }
  if (interactive && !layout.touch_layout) {
    for (const auto& contact : registry.touch_contacts()) {
      if (!contact.point.newly_started ||
          !contact.gesture_target || contact.gesture_target != &scroll_target_)
        continue;
      const SettingsScrollPointerId id{
          SettingsScrollPointerId::Kind::touch,
          contact.point.identifier.value};
      if (inside_point(scroll.last_scrollbars.horizontal.bounds,
                       contact.point.position))
        bars.activated_horizontal = id;
      if (inside_point(scroll.last_scrollbars.vertical.bounds,
                       contact.point.position))
        bars.activated_vertical = id;
    }
  }
  scroll.last_scrollbars =
      advance_settings_scrollbars(scroll.scrollbars, scroll.motion, bars);
}

void SettingsPage::render_links(
    render::CanvasCommands& commands, input::InputRegistry& registry,
    render::TextMeasurer& measurer, const SettingsCreditsLinksMetrics& metrics,
    const SettingsCreditsLinksView& view) {
  credits_links_.render(
      commands, registry, measurer, metrics, view,
      {this, [](void* context, SettingsCreditsLink kind) {
         auto& page = *static_cast<SettingsPage*>(context);
         if (page.callbacks_.open_url)
           page.callbacks_.open_url(page.callbacks_.context,
                                    settings_credits_link(kind).url);
       }});
}

void SettingsPage::frame(
    render::CanvasCommands& commands, input::InputRegistry& registry,
    SettingsModel& settings, PageSelection& selection,
    const UiViewport& viewport, const SettingsInputFacts& facts,
    bool profile_initialized, double delta_ms,
    const input::PointerFrame& pointer, const input::Keyboard& keyboard,
    input::Point wheel, UiDevice device, std::uint32_t surface) {
  if (static_cast<std::uint32_t>(settings.tab) < 4)
    selected_tab_ = settings.tab;
  if (chrome_.selected_tab() != selected_tab_)
    chrome_.set_selected_tab(selected_tab_);
  reconcile_settings_input_mode(input_mode_, facts, profile_initialized,
                                settings.touch_controls.enabled);
  if (preferences_ && preferences_->initialized() && !dropdown_initialized_)
    initialize_dropdown_selections();
  apply_pending_realm();
  if (settings.alpha < 0.00001f) {
    rendered_ = false;
    settings.page = selection.current;
    return;
  }
  apply_pending_language_quality();
  const bool open = selection.current == settings_page;
  advance_settings_panel(panel_motion_, static_cast<float>(delta_ms), open);
  if (!settings_panel_visible(panel_motion_)) {
    rendered_ = false;
    settings.page = selection.current;
    return;
  }
  const Layout layout = layout_for(settings, facts, viewport, delta_ms);
  const bool interactive = settings_panel_interactive(panel_motion_, open);
  const SettingsStandardDropdowns dropdowns{&language_, &realm_, &quality_};
  const auto changed = [&](SettingsDropdown kind) noexcept {
    if (kind == SettingsDropdown::language) pending_language_ = true;
    else if (kind == SettingsDropdown::realm) pending_realm_ = true;
    else pending_quality_ = true;
  };
  open_dropdown_.reset();
  dropdown_focus_.fill(SettingsDropdownFocus::none);
  for (std::size_t index = 0; index < dropdown_targets_.size(); ++index) {
    const auto kind = static_cast<SettingsDropdown>(index);
    auto& owner = dropdowns.owner(kind);
    auto& runtime = popup_runtime_[index];
    if (!interactive) runtime.release_focus(registry, dropdown_targets_[index]);
    const auto old_selected = owner.state().selected;
    dropdown_focus_[index] =
        owner.advance_control(registry, dropdown_targets_[index], runtime);
    if (old_selected != owner.state().selected) changed(kind);
    if (interactive && SettingsDropdownOwner::owns_focus(dropdown_focus_[index]))
      open_dropdown_ = kind;
  }

  const auto checkboxes = settings_checkboxes();
  for (std::size_t index = 0;
       index < checkboxes.size() && index < model_bindings_.size(); ++index) {
    auto& binding = model_bindings_[index];
    binding.model = &settings;
    standard_.bind(binding.field,
                   {.context = &binding,
                    .read = read_model_setting,
                    .write = write_model_setting,
                    .initialized = settings.initialized != 0});
  }

  auto& scroll = scroll_[tab_index(selected_tab_)];
  advance_scroll(scroll, layout, settings, viewport, facts, registry, pointer,
                 wheel, delta_ms, device, interactive, open_dropdown_.has_value());

  const auto root = root_transform(viewport);
  const auto panel_transform =
      composed(root, {1.0f, 0.0f, 0.0f, 1.0f, layout.panel_origin.x,
                      layout.panel_origin.y});
  const auto page_x = layout.page_origin.x;
  const auto page_y = layout.page_origin.y;
  const auto page_transform =
      composed(root, {1.0f, 0.0f, 0.0f, 1.0f, page_x, page_y});
  const auto geometry = settings_scroll_content_geometry(
      {(page_x + page_inset) * viewport.scale,
       (page_y + page_inset) * viewport.scale},
      {layout.scroll.viewport.minimum.width * viewport.scale,
       layout.scroll.viewport.minimum.height * viewport.scale}, scroll.motion);
  const auto& content_matrix = geometry.transform;
  const auto clip = screen_clip(layout, viewport);

  commands.save(surface);
  if (settings.alpha != 1.0f)
    commands.set_global_alpha(surface, settings.alpha);
  commands.set_transform(surface, panel_transform);
  commands.set_fill_color(surface, 170, 170, 170);
  commands.set_stroke_color(surface, 138, 138, 138);
  commands.set_line_width(surface, 7.0f);
  commands.set_line_join(surface, render::LineJoin::round);
  commands.begin_path(surface);
  commands.rect(surface, {0.0f, 0.0f, layout.outer.size.minimum.width,
                         layout.outer.size.minimum.height});
  commands.fill(surface);
  commands.stroke(surface);

  if (open && interactive) {
    scroll_target_.clip = clip;
    registry.register_target(
        scroll_target_,
        input::rectangle(root, page_x + page_inset, page_y + page_inset,
                         layout.scroll.viewport.minimum.width,
                         layout.scroll.viewport.minimum.height));
  }

  std::optional<SettingsStandardDropdownAnchor> active_anchor;
  if (selected_tab_ != SettingsTab::credits) {
    const auto& metrics = layout.standard;
    if (interactive) {
      float top = 0.0f;
      for (const auto& cell : metrics.stack.content()) {
        if (cell.kind == SettingsContentCellKind::dropdown && cell.dropdown) {
          const auto index = dropdown_index(*cell.dropdown);
          if (metrics.dropdowns[index]) {
            const auto& dropdown = *metrics.dropdowns[index];
            const float left = dropdown.cells[0].size.minimum.width +
                               dropdown.cells[1].size.minimum.width;
            const float width = dropdown.cells[2].size.minimum.width;
            const float height = dropdown.cells[2].size.minimum.height;
            if (visible(geometry.local_clip, {left, top}, {width, height})) {
              auto& target = dropdown_targets_[index];
              target.clip = clip;
              target.cursor = input::CursorStyle::pointer;
              target.accepts_focus = true;
              registry.register_target(
                  target,
                  input::rectangle(content_matrix, left, top, width, height));
            }
          }
        }
        top += cell.size.minimum.height;
      }
    }

    commands.save(surface);
    commands.set_transform(surface, page_transform);
    commands.begin_path(surface);
    commands.rect(surface, {page_inset, page_inset,
                           layout.scroll.viewport.minimum.width,
                           layout.scroll.viewport.minimum.height});
    commands.clip(surface);
    const SettingsStandardContentResult result = standard_.render(
        commands, registry, metrics,
        {.context = surface,
         .transform = content_matrix,
         .clip = geometry.local_clip,
         .clip_origin = {},
         .input_clip = clip,
         .palette = {},
         .canvas_state = canvas_state_,
         .clock = clock_,
         .dropdown_focus = dropdown_focus_,
         .interactive = interactive && !open_dropdown_},
        dropdowns);
    if (interactive && !open_dropdown_) {
      for (const auto& checkbox : result.checkbox_regions()) {
        auto& control = standard_.control(checkbox.field);
        const auto& activation = control.pointer.pointer;
        (void)standard_.activate(
            checkbox.field,
            {activation.generation, activation.primary_released,
             activation.released_touches},
            registry.generation());
      }
    }
    for (const auto& anchor : result.dropdown_anchors())
      if (!active_anchor || anchor.kind == open_dropdown_)
        active_anchor = anchor;
    commands.restore(surface);

    if (open_dropdown_ && active_anchor) {
      const auto index = dropdown_index(*open_dropdown_);
      auto& owner = dropdowns.owner(*open_dropdown_);
      const auto old_selected = owner.state().selected;
      SettingsDropdownPaintContext context{
          .canvas = surface,
          .transform = content_matrix,
          .text_state = canvas_state_,
      };
      const SettingsDropdownPopupResult popup = owner.render_popup(
          commands, context, popup_runtime_[index],
          {.anchor = active_anchor->anchor,
           .focus = dropdown_focus_[index],
           .up = keyboard.state(input::keys::up).pressed,
           .down = keyboard.state(input::keys::down).pressed,
           .style = {.palette = {}},
           .input =
               {.mouse = pointer.position,
                .mouse_held = pointer.primary_down},
           .scroll =
               {.elapsed_ms = delta_ms,
                .touch_physics = layout.touch_layout,
                .wheel_delta = wheel.y,
                .clock = clock_},
           .scrollbars =
               {.surface_pixels = viewport.pixels,
                .render_scale = viewport.render_scale,
                .device = device,
                .elapsed_ms = delta_ms,
                .clock = clock_},
           .registry = &registry});
      if (owner.state().selected != old_selected) changed(*open_dropdown_);
      if (!SettingsDropdownOwner::owns_focus(popup.focus)) {
        popup_runtime_[index].release_focus(registry, dropdown_targets_[index]);
        open_dropdown_.reset();
      }
      if (!open_dropdown_)
        dropdown_focus_.fill(SettingsDropdownFocus::none);
    }
  } else {
    struct LinkRenderContext {
      SettingsPage* page;
      input::InputRegistry* registry;
    } link_context{this, &registry};
    commands.save(surface);
    commands.set_transform(surface, page_transform);
    commands.begin_path(surface);
    commands.rect(surface, {page_inset, page_inset,
                           layout.scroll.viewport.minimum.width,
                           layout.scroll.viewport.minimum.height});
    commands.clip(surface);
    credits_text_.render_text(
        commands, measurer_, host_, layout.credits,
        {.context = surface,
         .transform = content_matrix,
         .clip = geometry.local_clip,
         .clip_origin = {},
         .input_clip = clip,
         .palette = {},
         .canvas_state = canvas_state_},
        {&link_context,
         [](void* opaque, render::CanvasCommands& target,
            render::TextMeasurer& text_measurer,
            const SettingsCreditsLinksMetrics& metrics,
            const SettingsCreditsLinksView& view) {
           auto& context = *static_cast<LinkRenderContext*>(opaque);
           context.page->render_links(target, *context.registry, text_measurer,
                                      metrics, view);
         }});
    commands.restore(surface);
  }

  constexpr input::Affine identity{1, 0, 0, 1, 0, 0};
  commands.set_transform(surface, identity);
  render_settings_scrollbars(
      commands, scroll.last_scrollbars,
      {.surface = surface,
       .transform = identity,
       .synchronized_transform = identity,
       .alpha = settings.alpha,
       .round_cap_cached = false,
       .palette = {}});

  chrome_.render(
      commands, registry,
      {.surface = surface,
       .transform = composed(root, {1.0f, 0.0f, 0.0f, 1.0f,
                                    layout.header_origin.x,
                                    layout.header_origin.y}),
       .tab_color = {138, 138, 138},
       .backdrop_color = {138, 138, 138},
       .interactive = interactive});
  if (const auto tab = chrome_.commit_tab_selection()) {
    selected_tab_ = *tab;
    settings.tab = *tab;
    open_dropdown_.reset();
    dropdown_focus_.fill(SettingsDropdownFocus::none);
    for (std::size_t index = 0; index < dropdown_targets_.size(); ++index)
      popup_runtime_[index].release_focus(registry, dropdown_targets_[index]);
  }
  if (chrome_.take_close_request())
    (void)close_settings_page(selection.current, settings_page, true);
  commands.restore(surface);
  rendered_ = true;
  settings.page = selection.current;
  settings.tab = selected_tab_;
}

void SettingsPage::release(render::CanvasCommands& commands,
                           input::InputRegistry& registry) noexcept {
  chrome_.release(commands, registry);
  standard_.release(registry);
  credits_links_.release(registry);
  registry.forget_target(scroll_target_);
  for (auto& target : dropdown_targets_) registry.forget_target(target);
  for (auto& runtime : popup_runtime_) runtime.release(registry);
}

}  // namespace florr::client::ui
