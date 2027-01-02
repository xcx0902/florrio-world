#include "browser/changelog_revision.hpp"
#include "browser/home_background.hpp"
#include "browser/home_floating_petals.hpp"
#include "browser/home_nickname_prompt.hpp"
#include "browser/home_passkey_prompt.hpp"
#include "browser/home_ready_scene.hpp"
#include "browser/home_scene.hpp"
#include "browser/home_toolbar_renderer.hpp"
#include "browser/login_icons.hpp"
#include "browser/oauth2_host.hpp"
#include "browser/settings_preferences_host.hpp"
#include "browser/session_world.hpp"
#include "browser/title_scene.hpp"
#include "core/clock.hpp"
#include "core/changelog.hpp"
#include "core/changelog_read_state.hpp"
#include "core/changelog_source.hpp"
#include "core/frame_lifecycle.hpp"
#include "core/localization.hpp"
#include "core/locale_selection.hpp"
#include "core/account_authorization.hpp"
#include "core/experience.hpp"
#include "core/nickname_input.hpp"
#include "core/passkey_authorization.hpp"
#include "core/oauth2_state.hpp"
#include "core/string_registry.hpp"
#include "net/home_profile.hpp"
#include "net/home_socket_open.hpp"
#include "net/home_transport.hpp"
#include "net/home_world.hpp"
#include "net/nickname_request.hpp"
#include "net/oauth2_request.hpp"
#include "net/settings_profile.hpp"
#include "ui/nickname_submission.hpp"
#include "ui/account_page.hpp"
#include "ui/changelog_page.hpp"
#include "ui/debug_overlay.hpp"
#include "ui/settings_browser_preferences.hpp"
#include "ui/settings_page.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <type_traits>
#include <utility>
#include <unistd.h>

namespace florr::client::browser {
namespace {

struct NicknameInputHost {
  emscripten::val place{emscripten::val::undefined()};
  emscripten::val poll{emscripten::val::undefined()};
  emscripten::val hide{emscripten::val::undefined()};
  emscripten::val set_value{emscripten::val::undefined()};
  emscripten::val selection{emscripten::val::undefined()};
  emscripten::val set_selection{emscripten::val::undefined()};
  emscripten::val focus{emscripten::val::undefined()};
  emscripten::val blur{emscripten::val::undefined()};

  bool ready() const noexcept { return !place.isUndefined(); }
};

struct PasskeyHost {
  emscripten::val create{emscripten::val::undefined()};
  emscripten::val get{emscripten::val::undefined()};
  emscripten::val prevent_silent_access{emscripten::val::undefined()};
  emscripten::val current_user_details{emscripten::val::undefined()};
  emscripten::val unknown_credential{emscripten::val::undefined()};
  emscripten::val clear_external_login{emscripten::val::undefined()};
};

std::vector<std::byte> passkey_bytes(const emscripten::val& value) {
  const auto bytes = emscripten::convertJSArrayToNumberVector<std::uint8_t>(value);
  const auto view = std::as_bytes(std::span(bytes));
  return {view.begin(), view.end()};
}

std::string passkey_string(const emscripten::val& value) {
  const auto bytes = emscripten::convertJSArrayToNumberVector<std::uint8_t>(value);
  return {bytes.begin(), bytes.end()};
}

emscripten::val passkey_browser_bytes(std::span<const std::byte> source) {
  std::vector<std::uint8_t> bytes;
  bytes.reserve(source.size());
  for (const auto byte : source)
    bytes.push_back(std::to_integer<std::uint8_t>(byte));
  return emscripten::val(emscripten::typed_memory_view(bytes.size(), bytes.data()))
      .call<emscripten::val>("slice");
}

class HomeAuthorization {
 public:
  std::uint32_t begin(const std::string& token, std::uint32_t count) {
    return state_.begin(token, count);
  }
  bool policy_response(std::uint32_t generation, unsigned status,
                       const emscripten::val& policy) {
    bool valid = !policy.isNull() && !policy.isUndefined() &&
                 policy.typeOf().as<std::string>() == "object" &&
                 !emscripten::val::global("Array").call<bool>("isArray", policy);
    if (valid) {
      valid = policy["allowGuests"].typeOf().as<std::string>() == "boolean" &&
              (policy["rift"].isUndefined() ||
               policy["rift"].typeOf().as<std::string>() == "boolean");
    }
    const bool guests = valid && policy["allowGuests"].as<bool>();
    const bool rift = valid && !policy["rift"].isUndefined() &&
                      policy["rift"].as<bool>();
    return state_.policy_response(generation, status, valid, guests, rift);
  }
  bool storage_response(std::uint32_t generation, bool available,
                        const std::string& token) {
    return state_.storage_response(generation, available, token);
  }
  bool verification_response(std::uint32_t generation, unsigned status) {
    return state_.verification_response(generation, status);
  }
  bool persistence_response(std::uint32_t generation, bool saved) {
    return state_.persistence_response(generation, saved);
  }
  bool cleanup_response(std::uint32_t generation, bool removed) {
    return state_.link_cleanup_response(generation, removed);
  }
  bool host_failed(std::uint32_t generation) { return state_.host_failed(generation); }
  bool cancel(std::uint32_t generation) { return state_.cancel(generation); }
  std::string credential() const { return std::string(state_.token()); }
  emscripten::val snapshot() const {
    auto result = emscripten::val::object();
    result.set("generation", state_.generation());
    result.set("phase", static_cast<unsigned>(state_.phase()));
    result.set("action", static_cast<unsigned>(state_.action()));
    result.set("error", static_cast<unsigned>(state_.error()));
    result.set("sessionStorage", state_.storage() == core::AuthorizationStorage::session);
    result.set("canStartSession", state_.can_start_session());
    result.set("bearerVerified", state_.bearer_verified());
    result.set("profileReady", state_.profile_ready());
    return result;
  }

 private:
  core::AccountAuthorization state_;
};

class HomeApplication {
 public:
  explicit HomeApplication(emscripten::val flush)
      : text_measurer_(text_measurement_host()),
        settings_page_(
            text_measurer_, text_measurement_host(),
            {this, [](void* user) noexcept {
               return static_cast<HomeApplication*>(user)->application_time();
           }}),
        changelog_page_(
            text_measurer_, text_measurement_host(),
            {this, [](void* user) noexcept {
               return static_cast<HomeApplication*>(user)->application_time();
            }}),
        toolbar_renderer_(text_measurer_, catalog_),
        nickname_prompt_(text_measurer_, catalog_),
        passkey_prompt_(text_measurer_, catalog_),
        ready_scene_(text_measurer_, catalog_),
        home_random_(
            {}, {this, [](void* user, std::string_view token) noexcept {
                   auto& app = *static_cast<HomeApplication*>(user);
                   if (app.home_random_word_.isUndefined())
                     app.home_random_device_.emplace(std::string(token));
                 },
                 [](void* user) noexcept {
                   return static_cast<HomeApplication*>(user)
                       ->home_random_word();
                 }}),
        floating_petals_(home_random_, floating_petal_renderers_),
        flush_(std::move(flush)),
        session_world_(world_, application_clock(),
            {this, [](void* raw, std::uint32_t tick, std::uint32_t ack) {
               static_cast<HomeApplication*>(raw)->transport_
                   .consume_snapshot_header(tick, ack);
             }}) {
    catalog_.load_resources(core::resources());
    string_registry_.initialize_resources(core::resources());
    nickname_prompt_.refresh_labels();
    nickname_prompt_.set_native_input_sink({
        this, [](void* user, const HomeNicknameInputPlacement& placement,
                 std::string_view) noexcept {
          static_cast<HomeApplication*>(user)->place_nickname_input(placement);
        }});
    ready_scene_.refresh_labels();
    ready_scene_.set_command_sink({
        this, [](void* user, std::span<const std::byte> command) noexcept {
          return static_cast<HomeApplication*>(user)->transport_.enqueue(command)
              .has_value();
        }});
    refresh_title_labels();
    refresh_settings_labels();
    settings_page_.set_callbacks(
        {this, [](void* user, std::string_view url) {
           auto& app = *static_cast<HomeApplication*>(user);
           if (!app.open_url_.isUndefined()) app.open_url_(std::string(url));
         }});
    changelog_page_.set_callbacks(
        {this, [](void* user) {
           auto& app = *static_cast<HomeApplication*>(user);
           app.ensure_changelog_read_state();
           if (app.changelog_read_state_) {
             app.changelog_read_state_->mark_read();
             app.changelog_attention_ = false;
           }
         }});
    title_.set_state(title_state_);
    configure_toolbar_links();
    HomeSceneProviders home{};
    home.context = this;
    home.draw_home = [](void* user, render::CanvasCommands& commands,
                        std::uint32_t surface, const ui::UiViewport& viewport,
                        double delta_ms) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      app.background_.render(commands, surface, viewport, app.sample_ms_,
                             static_cast<float>(delta_ms));
      const auto* inventory =
          app.profile_ ? &app.profile_->fixed.inventory_counters : nullptr;
      app.floating_petals_rendered_ = app.floating_petals_.frame(
          commands, surface,
          {viewport.scale, 0.0f, 0.0f, viewport.scale, 0.0f, 0.0f},
          viewport.logical, app.sample_ms_, static_cast<float>(delta_ms),
          inventory);
      app.nickname_prompt_.begin_frame();
      app.passkey_prompt_.begin_frame();
      app.ready_scene_.begin_frame();
      app.title_.render(commands, app.scene_.input_registry(), delta_ms);
      const auto passkey_action = app.passkey_prompt_.take_action();
      if (passkey_action != HomePasskeyPromptAction::none) {
        app.last_passkey_action_ = passkey_action;
        app.apply_passkey_effects(
            app.passkey_authorization_.begin_link(app.passkey_environment()));
      }
      const auto action = app.title_.take_action();
      if (action != TitleLoginAction::none) {
        app.last_login_action_ = action;
        if (app.scene_.selected_page() != ui::settings_page)
          app.handle_login_action(action);
      }
    };
    home.draw_toolbar_icon = [](void* user, render::CanvasCommands& commands,
                                const HomeToolbarIconInput& input) noexcept {
      static_cast<HomeApplication*>(user)->toolbar_renderer_.draw_icon(
          commands, input);
    };
    home.draw_toolbar_tooltip = [](
        void* user, render::CanvasCommands&, const HomeToolbarIconInput& input,
        input::Point offset, float alpha) noexcept {
      static_cast<HomeApplication*>(user)->toolbar_renderer_.queue_tooltip(
          input, offset, alpha);
    };
    home.draw_overlay = [](
        void* user, render::CanvasCommands& commands,
        input::InputRegistry& registry, const ui::UiViewport& viewport,
        double delta_ms, std::uint32_t surface) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      auto& settings = app.scene_.settings_state();
      const auto wheel = app.scene_.take_wheel();
      const ui::SettingsInputFacts facts{
          .mobile = app.title_state_.mobile_user_agent,
          .touch_observed = app.touch_observed_,
          .registered_touch_devices = app.touch_device_registered_ ? 1 : 0};
      app.settings_page_.frame(
          commands, registry, settings, app.scene_.page_selection(), viewport,
          facts,
          settings.initialized != 0, delta_ms, app.scene_.pointer_state(),
          app.scene_.keyboard(), wheel, app.scene_.device(), surface);
      app.changelog_page_.frame(
          commands, registry, app.scene_.page_selection(), viewport, delta_ms,
          app.scene_.pointer_state(), wheel, app.scene_.device(), surface,
          facts, app.settings_page_.input_mode());
      const bool touch_layout =
          ui::settings_touch_layout(facts, app.settings_page_.input_mode());
      if (app.scene_.selected_page() == ui::account_page)
        app.ensure_account_page(touch_layout);
      if (app.account_page_) {
        app.account_page_->frame(
            commands, registry, app.scene_.page_selection(), viewport, delta_ms,
            touch_layout, app.title_state_.passkey_capability, surface);
      }
    };
    scene_.set_providers(home);
    TitleSceneProviders title{};
    title.context = this;
    title.measure_text = [](void* user, std::string_view text,
                            float size) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      return app.text_width_(std::string(text), size).as<double>();
    };
    title.font_bounds = [](void* user, float size) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      return app.text_measurer_.font_bounds(size);
    };
    title.draw_login_icon = [](void* user, render::CanvasCommands& commands,
                               std::size_t action, input::Affine transform,
                               float) noexcept {
      static_cast<HomeApplication*>(user)->login_icons_.draw_icon(
          commands, 0, static_cast<TitleLoginAction>(action), transform);
    };
    title.measure_ready = [](void* user,
                             ui::CheckboxConstraints constraints) noexcept {
      return static_cast<HomeApplication*>(user)->ready_scene_.measure(constraints);
    };
    title.draw_ready = [](void* user, render::CanvasCommands& commands,
                          input::InputRegistry& registry, std::uint32_t surface,
                          input::Affine transform) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      app.ready_scene_.render(
          commands, registry, surface, transform,
          app.application_clock(),
          app.scene_.keyboard(), app.scene_.state().shortcuts_allowed);
    };
    title.measure_nickname = [](
        void* user, ui::CheckboxConstraints constraints) noexcept {
      return static_cast<HomeApplication*>(user)->nickname_prompt_.measure(constraints);
    };
    title.draw_nickname = [](
        void* user, render::CanvasCommands& commands,
        input::InputRegistry& registry, std::uint32_t surface,
        input::Affine transform) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      if (app.nickname_prompt_.render(commands, registry, surface, transform))
        app.submit_nickname();
    };
    title.measure_passkey_prompt = [](
        void* user, ui::CheckboxConstraints constraints) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      app.passkey_prompt_.set_provider_button_width(
          app.title_.provider_button_width());
      return app.passkey_prompt_.measure(constraints);
    };
    title.draw_passkey_prompt = [](
        void* user, render::CanvasCommands& commands,
        input::InputRegistry& registry, std::uint32_t surface,
        input::Affine transform) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      app.passkey_prompt_.render(
          commands, registry, surface, transform,
          app.application_clock());
    };
    title_.set_providers(title);
  }

  void refresh_title_labels() {
    constexpr std::array<std::string_view, 10> keys{
        "UI/Login/PlayAsGuest", "UI/Login/SignInPasskey",
        "UI/Login/SignInDiscord", "UI/Login/SignInApple",
        "UI/Login/Linked", "UI/Login/LinkPasskey", "UI/Login/GuestInfo",
        "UI/Title/Connecting", "UI/Title/LoggingIn", "UI/Title/Loading"};
    std::array<std::string*, 10> values{
        &title_state_.guest_text, &title_state_.passkey_text,
        &title_state_.discord_text, &title_state_.apple_text,
        &title_state_.linked_text, &title_state_.link_passkey_text,
        &title_state_.guest_info_text, &title_state_.connecting_text,
        &title_state_.logging_in_text, &title_state_.loading_text};
    for (std::size_t i = 0; i < keys.size(); ++i) {
      const auto result = catalog_.translate(keys[i]);
      if (result.ok()) *values[i] = result.text;
    }
    nickname_prompt_.refresh_labels();
    if (text_host_ready_) passkey_prompt_.refresh_labels();
    ready_scene_.refresh_labels();
    title_.set_state(title_state_);
  }

  void refresh_settings_labels() {
    const auto text = [this](std::string_view key) {
      const auto result = catalog_.translate(key);
      return result.ok() ? result.text : std::string(key);
    };
    std::array<std::string, 4> tabs{
        text("UI/Settings/Game"), text("UI/Settings/Graphics"),
        text("UI/Settings/Controls"), text("UI/Settings/Credits")};
    settings_page_.set_chrome_labels(
        text("UI/Settings/Title"),
        {tabs[0], tabs[1], tabs[2], tabs[3]});
    const std::array<std::string, 3> quality{
        text("UI/Settings/Quality/Low"), text("UI/Settings/Quality/Medium"),
        text("UI/Settings/Quality/High")};
    const std::array<std::string, 3> realm{
        text("UI/Settings/Realms/1"), text("UI/Settings/Realms/2"),
        text("UI/Settings/Realms/3")};
    settings_page_.set_dropdown_labels(
        ui::SettingsDropdown::language,
        {text("UI/Settings/Language"),
         text("UI/Settings/Language/Automatic"),
         {quality[0], quality[1], quality[2]}});
    settings_page_.set_dropdown_labels(
        ui::SettingsDropdown::realm,
        {text("UI/Settings/Realm"), text("UI/Settings/Realms/0"),
         {quality[0], quality[1], quality[2]},
         {realm[0], realm[1], realm[2]}});
    settings_page_.set_dropdown_labels(
        ui::SettingsDropdown::quality,
        {text("UI/Settings/Quality"),
         text("UI/Settings/Language/Automatic"),
         {quality[0], quality[1], quality[2]}});
    for (const auto& descriptor : ui::settings_checkboxes())
      settings_page_.set_standard_label(
          descriptor.field, text(descriptor.translation_key));
    settings_page_.set_language_warning(
        text("UI/Settings/Language/Warning"));
    settings_page_.set_auto_save_help(
        text("UI/Settings/AutoSaveLoadout/Help"));
    for (const auto kind : {ui::SettingsCreditsText::made_by,
                            ui::SettingsCreditsText::game_icons,
                            ui::SettingsCreditsText::twemoji,
                            ui::SettingsCreditsText::tiles,
                            ui::SettingsCreditsText::special_thanks,
                            ui::SettingsCreditsText::translators}) {
      const auto& descriptor = ui::settings_credits_text(kind);
      std::string value;
      if (descriptor.argument.empty()) {
        value = text(descriptor.translation_key);
      } else {
        std::array<net::TranslationArgument, 1> arguments{
            std::string(descriptor.argument)};
        const auto result =
            catalog_.translate(descriptor.translation_key, arguments);
        value = result.ok() ? result.text : std::string(descriptor.translation_key);
      }
      settings_page_.set_credits_text(kind, value);
    }
    for (const auto kind : {ui::SettingsCreditsLink::privacy_policy,
                            ui::SettingsCreditsLink::terms_of_service})
      settings_page_.set_credits_link_label(
          kind, text(ui::settings_credits_link(kind).translation_key));
    (void)settings_page_.set_translators(text("UI/Language/Credits"));
    changelog_page_.set_title(text("UI/Changelog/Title"));
    changelog_page_.set_bottom_label(text("UI/Changelog/Bottom"));
    changelog_page_.set_source(core::changelog_resource(catalog_.locale()));
  }

  void configure_toolbar_links() noexcept {
    std::size_t index = 0;
    for (auto& descriptor : scene_.toolbar().descriptors()) {
      if (descriptor.page == ui::changelog_page) {
        descriptor.context = this;
        descriptor.attention = [](void* context) noexcept {
          auto& app = *static_cast<HomeApplication*>(context);
          app.ensure_changelog_read_state();
          app.changelog_attention_ = app.changelog_read_state_ &&
                                    app.changelog_read_state_->attention();
          return app.changelog_attention_;
        };
      }
      if (descriptor.action_url.empty()) continue;
      if (index >= toolbar_links_.size()) __builtin_trap();
      toolbar_links_[index] =
          ToolbarExternalLink{this, descriptor.action_url};
      descriptor.context = &toolbar_links_[index];
      descriptor.activate = [](void* context) noexcept {
        auto& link = *static_cast<ToolbarExternalLink*>(context);
        link.app->open_external(link.url);
      };
      if (descriptor.slot == 11) {
        // Original QQ eligibility is the cached first two characters of
        // navigator.language being "zh"; it is independent of game locale.
        descriptor.eligibility = [](void* context) noexcept {
          const auto& link = *static_cast<ToolbarExternalLink*>(context);
          return link.app->scene_.state().browser_language_is_zh;
        };
      }
      ++index;
    }
  }

  void open_external(std::string_view url) noexcept {
    if (!open_url_.isUndefined()) open_url_(std::string(url));
  }

  bool set_text_host(emscripten::val width, emscripten::val bounds) {
    if (disposed_ || lifecycle_.initialized() ||
        width.typeOf().as<std::string>() != "function" ||
        bounds.typeOf().as<std::string>() != "function") return false;
    text_width_ = std::move(width);
    font_bounds_ = std::move(bounds);
    passkey_prompt_.refresh_labels();
    text_host_ready_ = true;
    return true;
  }

  bool set_clock_host(emscripten::val read, bool preferred_available) {
    if (disposed_ || lifecycle_.initialized() || !clock_.isUndefined() ||
        read.typeOf().as<std::string>() != "function") return false;
    clock_ = std::move(read);
    preferred_clock_available_ = preferred_available;
    (void)client_clock_.now();
    return true;
  }

  bool set_network_host(emscripten::val send) {
    if (disposed_ || send.typeOf().as<std::string>() != "function") return false;
    send_ = std::move(send);
    return true;
  }

  bool set_network_socket_host(emscripten::val present, emscripten::val ready) {
    if (disposed_ || present.typeOf().as<std::string>() != "function" ||
        ready.typeOf().as<std::string>() != "function") return false;
    network_present_ = std::move(present);
    network_ready_ = std::move(ready);
    return true;
  }

  bool set_open_url_host(emscripten::val open) {
    if (disposed_ || lifecycle_.initialized() || !open_url_.isUndefined() ||
        open.typeOf().as<std::string>() != "function") return false;
    open_url_ = std::move(open);
    return true;
  }

  bool set_settings_preferences_host(
      emscripten::val available, emscripten::val read, emscripten::val write,
      emscripten::val remove, emscripten::val schedule) {
    if (disposed_ || lifecycle_.initialized() || settings_preferences_ ||
        !settings_preferences_host_.set(
            std::move(available), std::move(read), std::move(write),
            std::move(remove), std::move(schedule))) return false;
    local_storage_.emplace(settings_preferences_host_.local_storage_host());
    settings_preferences_.emplace(
        *local_storage_,
        ui::SettingsPreferencesCallbacks{
            this,
            [](void* context, std::uint32_t delay_ms) {
              static_cast<HomeApplication*>(context)
                  ->settings_preferences_host_.schedule_local_save(delay_ms);
            },
            [](void* context,
               const ui::SettingsRealmPreferences& realm) {
              auto& app = *static_cast<HomeApplication*>(context);
              app.prepared_settings_realm_ = realm.realm;
              app.settings_realm_reconnect_requested_ = true;
              // The preference reaction only prepares the next connection.
              // The first frame hook performs the owner restart after the
              // current frame has finished, then the browser I/O pump swaps
              // the socket to the newly discovered endpoint.
              app.owner_refresh_pending_ = true;
            }});
    (void)settings_preferences_->initialize_local_record();
    settings_page_.bind_preferences(*settings_preferences_);
    return true;
  }

  bool settings_local_save_timer() noexcept {
    if (disposed_ || !settings_preferences_) return false;
    (void)settings_preferences_->preferences().save_local_record();
    return true;
  }

  bool set_oauth2_host(
      emscripten::val read_query, emscripten::val contains_callback_query,
      emscripten::val remove_callback_query, emscripten::val encode_component,
      emscripten::val navigate) {
    if (disposed_ || lifecycle_.initialized() || !local_storage_ || oauth2_host_)
      return false;
    for (const auto* callback : {&read_query, &contains_callback_query,
                                &remove_callback_query, &encode_component,
                                &navigate}) {
      if (callback->typeOf().as<std::string>() != "function") return false;
    }
    oauth2_host_.emplace(*local_storage_);
    return oauth2_host_->set(
        std::move(read_query), std::move(contains_callback_query),
        std::move(remove_callback_query), std::move(encode_component),
        std::move(navigate));
  }

  bool set_oauth2_state_host(emscripten::val random_word) {
    if (disposed_ || lifecycle_.initialized() ||
        !oauth2_state_random_.isUndefined() ||
        random_word.typeOf().as<std::string>() != "function")
      return false;
    oauth2_state_random_ = std::move(random_word);
    return true;
  }

  bool set_home_random_host(emscripten::val random_word) {
    if (disposed_ || lifecycle_.initialized() ||
        !home_random_word_.isUndefined() ||
        random_word.typeOf().as<std::string>() != "function")
      return false;
    home_random_word_ = std::move(random_word);
    return true;
  }

  bool set_nickname_input_host(
      emscripten::val place, emscripten::val poll, emscripten::val hide,
      emscripten::val set_value, emscripten::val selection,
      emscripten::val set_selection, emscripten::val focus,
      emscripten::val blur) {
    const auto callable = [](const emscripten::val& value) {
      return value.typeOf().as<std::string>() == "function";
    };
    if (disposed_ || lifecycle_.initialized() || !callable(place) ||
        !callable(poll) || !callable(hide) || !callable(set_value) ||
        !callable(selection) || !callable(set_selection) || !callable(focus) ||
        !callable(blur)) return false;
    nickname_input_host_ = {
        std::move(place), std::move(poll), std::move(hide), std::move(set_value),
        std::move(selection), std::move(set_selection), std::move(focus),
        std::move(blur)};
    return true;
  }

  void browser_viewport(double width, double height) noexcept {
    if (disposed_) return;
    browser_width_ = width;
    browser_height_ = height;
  }

  void nickname_input_focus() noexcept {
    if (disposed_) return;
    nickname_focused_ = true;
  }

  bool set_passkey_host(
      emscripten::val create, emscripten::val get,
      emscripten::val prevent_silent_access,
      emscripten::val current_user_details,
      emscripten::val unknown_credential,
      emscripten::val clear_external_login) {
    if (disposed_ || lifecycle_.initialized()) return false;
    for (const auto* callback : {&create, &get, &prevent_silent_access,
                                &current_user_details, &unknown_credential,
                                &clear_external_login}) {
      if (callback->typeOf().as<std::string>() != "function") return false;
    }
    passkey_host_ = {std::move(create), std::move(get),
                    std::move(prevent_silent_access),
                    std::move(current_user_details),
                    std::move(unknown_credential),
                    std::move(clear_external_login)};
    return true;
  }

  void passkey_get_result(std::uint32_t request_id,
                          const emscripten::val& result) {
    if (disposed_) return;
    std::optional<net::PasskeyAssertion> assertion;
    if (!result.isUndefined() && !result.isNull()) {
      assertion.emplace(net::PasskeyAssertion{
          .client_data = passkey_string(result["clientData"]),
          .authenticator_data = passkey_bytes(result["authenticatorData"]),
          .signature = passkey_bytes(result["signature"]),
          .user_handle = passkey_string(result["userHandle"]),
          .credential_id = passkey_bytes(result["credentialId"])});
    }
    apply_passkey_effects(
        passkey_authorization_.complete_get(request_id, std::move(assertion)));
    refresh_home_state();
    flush_network();
  }

  void passkey_create_result(std::uint32_t request_id,
                             const emscripten::val& result) {
    if (disposed_) return;
    std::optional<net::PasskeyRegistration> registration;
    if (!result.isUndefined() && !result.isNull()) {
      registration.emplace(net::PasskeyRegistration{
          .credential_id = passkey_bytes(result["credentialId"]),
          .algorithm = result["algorithm"].as<std::int32_t>(),
          .public_key = passkey_bytes(result["publicKey"]),
          .client_data = passkey_string(result["clientData"])});
    }
    apply_passkey_effects(passkey_authorization_.complete_create(
        request_id, std::move(registration)));
    refresh_home_state();
    flush_network();
  }

  bool take_native_restart() noexcept {
    return std::exchange(native_restart_pending_, false);
  }

  void begin_native_session(const std::string&,
                            const std::string& connection_token) {
    if (disposed_) return;
    transport_.begin(connection_token);
    if (native_session_started_) reset_native_owner(0);
    else {
      passkey_authorization_.replace_owner(++owner_generation_);
      session_world_.reset(owner_generation_);
      apply_passkey_effects(
          passkey_authorization_.advance(passkey_environment()));
    }
    native_session_started_ = true;
    submit_identity();
    refresh_home_state();
  }

  void reconnect_native_session() {
    if (disposed_) return;
    socket_closed();
    transport_.reconnect();
  }

  bool accept_server(const emscripten::val& response) {
    if (disposed_ || response.isNull() || response.isUndefined() ||
        response.typeOf().as<std::string>() != "object" ||
        emscripten::val::global("Array").call<bool>("isArray", response)) return false;
    for (const auto* field : {"id", "ipv4"}) {
      if (response[field].typeOf().as<std::string>() != "string") return false;
    }
    native_endpoint_ = response["id"].as<std::string>();
    return !native_endpoint_.empty();
  }

  std::string native_endpoint() const { return native_endpoint_; }

  bool socket_opened() {
    if (disposed_ || send_.isUndefined() || network_present_.isUndefined() ||
        network_ready_.isUndefined() || !local_storage_) return false;
    return transport_.opened(
        *local_storage_,
        {this,
         [](void* raw) {
           return static_cast<HomeApplication*>(raw)->socket_present();
         },
         [](void* raw) {
           return static_cast<HomeApplication*>(raw)->socket_ready();
         },
         [](void* raw, std::span<const std::uint8_t> bytes) {
           return static_cast<HomeApplication*>(raw)->send_bytes(bytes);
         }});
  }

  void socket_closed() noexcept {
    if (disposed_) return;
    transport_.closed();
  }

  unsigned socket_message(const emscripten::val& bytes) {
    if (disposed_) return static_cast<unsigned>(net::HomeReceiveStatus::disconnected);
    const auto data = emscripten::convertJSArrayToNumberVector<std::uint8_t>(bytes);
    const bool had_epoch = transport_.has_epoch();
    const auto status = transport_.receive(data,
        {this, [](void* raw) {
           static_cast<HomeApplication*>(raw)->session_world_.consume_snapshots();
         },
         [](void* raw, std::span<const std::uint8_t> receipt) {
           (void)static_cast<HomeApplication*>(raw)->send_bytes(receipt);
         }});
    if (transport_.epoch_changed()) {
      if (had_epoch) reset_native_owner(transport_.epoch(), false);
      else session_world_.replace_epoch(transport_.epoch());
    }
    for (auto& message : transport_.take_messages()) {
      if (!message.effects) continue;
      switch (message.kind) {
        case net::HomeMessageKind::identity:
          if (local_storage_)
            local_storage_->write(net::home_account_token_key, message.text);
          break;
        case net::HomeMessageKind::profile: {
          net::PacketReader reader(message.payload);
          profile_ = net::read_home_profile(reader);
          if (profile_) {
            profile_ready_ = true;
            core::update_experience(experience_, profile_->fixed.header.experience);
            apply_passkey_effects(passkey_authorization_.profile_installed(
                passkey_profile(), title_state_.passkey_capability));
          }
          break;
        }
        case net::HomeMessageKind::passkey_challenge:
          apply_passkey_effects(passkey_authorization_.install_challenge(
              message.payload, passkey_environment()));
          break;
        case net::HomeMessageKind::passkey_unknown_credential:
          apply_passkey_effects(passkey_authorization_.credential_unknown(
              message.payload, title_state_.passkey_capability));
          break;
        case net::HomeMessageKind::authorization_reset:
          reset_authorization();
          break;
        case net::HomeMessageKind::initialize: {
          net::PacketReader settings(message.payload);
          const auto resolution = ui::receive_settings_snapshot(
              scene_.settings_state(), net::read_settings_profile(settings));
          if (resolution == net::SettingsProfileResolution::reply_current) {
            std::array<std::byte, net::settings_profile_max_encoded_bytes + 6> bytes{};
            net::PacketWriter writer(bytes);
            if (net::write_settings_profile_command(
                    writer, ui::settings_snapshot(scene_.settings_state())))
              (void)transport_.enqueue(writer.bytes());
          }
          initialize_received_ = true;
          break;
        }
        case net::HomeMessageKind::settings: {
          net::PacketReader settings(message.payload);
          (void)ui::receive_settings_update(scene_.settings_state(), settings);
          settings_update_received_ = true;
          break;
        }
        case net::HomeMessageKind::nickname_error: {
          if (!message.localized) break;
          const auto& localized = *message.localized;
          const auto key = string_registry_.key_at(localized.key);
          const auto text = catalog_.translate(key, localized.arguments);
          nickname_submission_.receive_error(text.text, application_time(), true);
          break;
        }
        case net::HomeMessageKind::snapshot:
          snapshot_received_ = true;
          session_world_.queue_snapshot(std::move(message.payload));
          session_world_.consume_snapshots();
          break;
        case net::HomeMessageKind::warp_start: {
          auto state = scene_.state();
          state.warp_active = true;
          scene_.set_state(state);
          break;
        }
        case net::HomeMessageKind::warp_end: {
          auto state = scene_.state();
          state.warp_active = false;
          scene_.set_state(state);
          break;
        }
        default:
          break;
      }
    }
    refresh_home_state();
    handoff_settings();
    flush_network();
    return static_cast<unsigned>(status);
  }

  void configure_browser(const std::string& language, bool mobile,
                         bool touch, bool passkey) noexcept {
    if (disposed_) return;
    if (!lifecycle_.initialized()) {
      const auto preference = local_storage_
          ? local_storage_->read("florrio_lang") : std::nullopt;
      const std::optional<std::string_view> preferred = preference
          ? std::optional<std::string_view>(*preference) : std::nullopt;
      (void)catalog_.select_locale(core::select_startup_locale(
          preferred, browser_languages_.empty() ? language : browser_languages_));
      refresh_title_labels();
      refresh_settings_labels();
    }
    title_state_.browser_language_is_zh = language.starts_with("zh");
    title_state_.mobile_user_agent = mobile;
    touch_device_registered_ |= touch;
    title_state_.touch_input = touch_device_registered_ || touch_observed_;
    title_state_.passkey_capability = passkey;
    auto state = scene_.state();
    state.browser_language_is_zh = title_state_.browser_language_is_zh;
    scene_.set_state(state);
    title_.set_state(title_state_);
    refresh_home_state();
  }

  void browser_languages(const std::string& languages) {
    if (!disposed_ && !lifecycle_.initialized()) browser_languages_ = languages;
  }

  void resize(std::int32_t width, std::int32_t height,
              ui::UiDevice device) noexcept {
    if (width <= 0 || height <= 0) return;
    pending_extent_ = {width, height};
    pending_device_ = device;
    surface_pending_ = true;
  }

  bool start(double previous_ms, double first_ms) noexcept {
    if (disposed_ || !text_host_ready_ || pending_extent_.width <= 0 ||
        pending_extent_.height <= 0) return false;
    if (!lifecycle_.initialized()) {
      ensure_changelog_source();
      if (oauth2_host_) {
        (void)oauth2_callbacks_.consume(
            oauth2_host_->callback_host(),
            core::oauth2_provider(core::OAuth2ProviderKind::discord),
            core::oauth2_provider(core::OAuth2ProviderKind::appleid));
        auto state = scene_.state();
        state.identity.oauth2_login_available =
            oauth2_callbacks_.pending().has_value();
        scene_.set_state(state);
        refresh_home_state();
      }
      background_.set_time_origin(clock_.isUndefined()
          ? previous_ms : client_clock_.state().initial_sample);
      floating_petals_.set_time_origin(clock_.isUndefined()
          ? previous_ms : client_clock_.state().initial_sample);
    }
    return lifecycle_.start(previous_ms, first_ms, hooks(),
                            {this, [](void*) noexcept {}}) ==
           core::FrameStatus::completed;
  }

  bool frame(double sample_ms) noexcept {
    if (disposed_) return false;
    return lifecycle_.frame(sample_ms, hooks()) ==
           core::FrameStatus::completed;
  }

  void pointer(float x, float y, bool down, bool pressed, bool released,
               bool secondary_pressed) noexcept {
    if (disposed_) return;
    scene_.pointer({{x * render_scale_, y * render_scale_},
                    down, pressed, released, secondary_pressed});
  }

  void register_touch_device() noexcept {
    if (disposed_) return;
    touch_device_registered_ = true;
    if (!title_state_.touch_input) {
      title_state_.touch_input = true;
      title_.set_state(title_state_);
    }
  }

  void touch(input::TouchPhase phase, std::int32_t identifier,
             float x, float y) noexcept {
    if (disposed_) return;
    register_touch_device();
    touch_events_pending_ = true;
    scene_.touch({phase, {identifier}, {x, y}});
  }

  std::string cursor() const {
    switch (disposed_ ? input::CursorStyle::default_cursor : scene_.cursor()) {
      case input::CursorStyle::pointer: return "pointer";
      case input::CursorStyle::text: return "text";
      default: return "default";
    }
  }

  void wheel(double horizontal, double vertical) noexcept {
    if (!disposed_)
      scene_.wheel(static_cast<float>(horizontal),
                   static_cast<float>(vertical));
  }

  bool key(std::uint32_t code, input::KeyLocation location,
           const std::string& key, bool down) noexcept {
    return !disposed_ && scene_.key({code, location, key}, down);
  }

  void blur() noexcept {
    if (disposed_) return;
    scene_.blur();
  }

  emscripten::val snapshot() const {
    auto result = emscripten::val::object();
    result.set("initialized", lifecycle_.initialized());
    result.set("scheduled", lifecycle_.scheduled());
    result.set("inFrame", lifecycle_.in_frame());
    result.set("frames", frames_);
    result.set("touchDeviceRegistered", touch_device_registered_);
    result.set("touchObserved", touch_observed_);
    result.set("activeTouchContacts",
               static_cast<unsigned>(scene_.input_registry().active_touch_count()));
    result.set("sampleMs", lifecycle_.previous_sample_ms());
    result.set("renderSampleMs", sample_ms_);
    const auto clock = client_clock_.state();
    result.set("clockSourceInitialized", clock.source_initialized);
    result.set("clockSourcePreferred", clock.source_available);
    result.set("clockOriginMs", clock.initial_sample);
    result.set("clockSampleCached", clock.use_cached_sample);
    result.set("page", scene_.selected_page());
    result.set("pixelWidth", scene_.viewport().pixels.width);
    result.set("pixelHeight", scene_.viewport().pixels.height);
    result.set("logicalWidth", scene_.viewport().logical.width);
    result.set("logicalHeight", scene_.viewport().logical.height);
    result.set("scale", scene_.viewport().scale);
    result.set("renderScale", scene_.viewport().render_scale);
    result.set("locale", std::string(catalog_.locale()));
    result.set("debugEnabled", debug_overlay_.enabled());
    result.set("registeredTargets", scene_.input_registry().registration_count());
    result.set("settingsAlpha", scene_.settings_state().alpha);
    result.set("textHostReady", text_host_ready_);
    result.set("titleFontSize", title_.title_font_size());
    result.set("loginWidth", title_.login_width());
    result.set("loginHeight", title_.login_height());
    result.set("loginButtons", title_.visible_button_count());
    result.set("loginAction", static_cast<std::uint32_t>(last_login_action_));
    result.set("identityAction",
               static_cast<std::uint32_t>(identity_submission_.primary));
    result.set("identityFollowup", identity_submission_.submit_oauth2_login);
    result.set("guestSelected", scene_.state().identity.guest_selected);
    result.set("connecting", title_state_.stage == ui::HomeTitleStage::connecting);
    result.set("titleStage", static_cast<unsigned>(title_state_.stage));
    result.set("nicknameRendered", nickname_prompt_.rendered());
    result.set("nicknameWidth", nickname_prompt_.metrics().size.minimum.width);
    result.set("nicknameHeight", nickname_prompt_.metrics().size.minimum.height);
    result.set("nicknameValid", nickname_prompt_.valid());
    result.set("nicknamePending", nickname_submission_.pending());
    result.set("nicknameHasError", !nickname_submission_.error_text(sample_ms_).empty());
    result.set("nicknameInputPresent", nickname_native_present_);
    result.set("nicknameInputFocused", nickname_focused_);
    result.set("nicknameInputBytes", nickname_prompt_.input().size());
    result.set("nicknameInputHeightRelative", fake_landscape());
    const auto& input = nickname_prompt_.native_input_placement();
    result.set("nicknameInputX", input.x);
    result.set("nicknameInputY", input.y);
    result.set("nicknameInputWidth", input.width);
    result.set("nicknameInputHeight", input.height);
    result.set("nicknameLayoutProgress", title_.nickname_layout_progress());
    result.set("nicknameVisualProgress", title_.nickname_visual_progress());
    result.set("passkeyPromptRendered", passkey_prompt_.rendered());
    result.set("passkeyPromptLayoutProgress",
               title_.passkey_prompt_layout_progress());
    result.set("passkeyPromptVisualProgress",
               title_.passkey_prompt_visual_progress());
    result.set("passkeyPromptSkipped", passkey_prompt_.prompt_skipped());
    result.set("passkeyPromptSkipEnabled", passkey_prompt_.skip_enabled());
    result.set("passkeyPromptSkipSeconds", passkey_prompt_.skip_seconds()
        ? emscripten::val(*passkey_prompt_.skip_seconds())
        : emscripten::val::null());
    result.set("passkeyPromptAction", static_cast<unsigned>(last_passkey_action_));
    result.set("passkeyMode", static_cast<unsigned>(passkey_authorization_.mode()));
    result.set("passkeyInFlight", passkey_authorization_.operation_in_flight());
    result.set("passkeyPendingGet", passkey_authorization_.pending_get_count());
    result.set("passkeyPendingCreate", passkey_authorization_.pending_create_count());
    result.set("passkeyChallengeBytes", passkey_authorization_.owner()
        ? passkey_authorization_.owner()->challenge.size() : 0);
    result.set("authorizationOwnerGeneration", owner_generation_);
    result.set("authorizationOwnerRefreshPending", owner_refresh_pending_);
    result.set("readyRendered", ready_scene_.rendered());
    result.set("readyWidth", ready_scene_.metrics().size.minimum.width);
    result.set("readyHeight", ready_scene_.metrics().size.minimum.height);
    result.set("readyLayoutProgress", title_.ready_layout_progress());
    result.set("readyVisualProgress", title_.ready_visual_progress());
    result.set("readyChecked", ready_scene_.toggle_checked());
    result.set("readyBiomeButtons", ready_scene_.biome_button_count());
    result.set("readyGuestLimitation", ready_scene_.metrics().guest.present);
    result.set("readyHelLock", ready_scene_.metrics().locked.present);
    result.set("loginChoicesVisible",
               title_state_.stage == ui::HomeTitleStage::login_choices);
    result.set("socketPhase", static_cast<unsigned>(transport_.phase()));
    result.set("nativeEpoch", transport_.epoch());
    result.set("nativeTick", transport_.tick());
    result.set("requestAck", transport_.request_ack());
    result.set("pendingRequests", transport_.pending_count());
    result.set("hasConnectionToken", !transport_.connection_token().empty());
    result.set("hasAccountData", profile_.has_value());
    result.set("profileReady", profile_ready_);
    result.set("initializeReceived", initialize_received_);
    result.set("settingsInitialized", scene_.settings_state().initialized != 0);
    result.set("settingsUpdateReceived", settings_update_received_);
    const auto& settings = scene_.settings_state();
    result.set("settingsEquipDrops", settings.equip_drops.enabled);
    result.set("settingsScreenShake", settings.screen_shake.enabled);
    result.set("settingsDirty", settings.dirty != 0);
    result.set("settingsQueuedCommands", settings.queue_size);
    result.set("settingsPreferencesInitialized",
               settings_preferences_ && settings_preferences_->initialized());
    result.set("settingsPreferencesQuality", settings_preferences_
        ? settings_preferences_->preferences().state().local.quality : 2u);
    result.set("settingsPreferencesScale", settings_preferences_
        ? settings_preferences_->preferences().state().local.scale : 1.0f);
    result.set("settingsPreferencesDirty", settings_preferences_
        && settings_preferences_->preferences().state().local_save_dirty);
    result.set("settingsPreferencesRealm", settings_preferences_
        ? settings_preferences_->preferences().state().realm.realm : "");
    result.set("settingsPreferencesRealmSelection", settings_preferences_
        ? settings_preferences_->preferences().state().realm.previous_selection
        : 0u);
    result.set("settingsRealmPrepared", prepared_settings_realm_);
    result.set("settingsRealmReconnectRequested",
               settings_realm_reconnect_requested_);
    result.set("settingsPageRendered", settings_page_.rendered());
    result.set("settingsPanelAlpha", settings_page_.panel_alpha());
    result.set("settingsTab",
               static_cast<unsigned>(settings_page_.selected_tab()));
    result.set("settingsDropdownOpen", settings_page_.dropdown_open());
    result.set("settingsScrollY", settings_page_.scroll_offset());
    result.set("changelogPageRendered", changelog_page_.rendered());
    result.set("changelogPanelAlpha", changelog_page_.panel_alpha());
    result.set("changelogScrollY", changelog_page_.scroll_offset());
    result.set("changelogContentHeight", changelog_page_.content_height());
    result.set("changelogAttention", changelog_attention_);
    result.set("changelogReadStateInitialized", changelog_read_state_.has_value());
    result.set("changelogSourceInitialized",
               changelog_source_ && changelog_source_->initialized());
    result.set("changelogAcknowledged",
               changelog_read_state_ && changelog_read_state_->acknowledged());
    result.set("accountPageRendered",
               account_page_ && account_page_->rendered());
    result.set("accountPanelAlpha",
               account_page_ ? account_page_->panel_alpha() : 0.0f);
    result.set("accountScrollY",
               account_page_ ? account_page_->scroll_offset() : 0.0f);
    result.set("accountSupportPinRevealed",
               account_page_ && account_page_->support_pin_revealed());
    result.set("accountReservedHeaderHeight",
               account_page_ ? account_page_->reserved_header_height() : 0.0f);
    const auto links = account_provider_links();
    result.set("accountPasskeyLinked", links.passkey);
    result.set("accountDiscordLinked", links.discord);
    result.set("accountAppleLinked", links.apple);
    result.set("oauth2HostReady", oauth2_host_ && oauth2_host_->ready());
    result.set("oauth2LoginPending", oauth2_callbacks_.pending().has_value());
    result.set("snapshotReceived", snapshot_received_);
    const auto& snapshot = session_world_.last_snapshot();
    result.set("snapshotConsumed", session_world_.has_consumed_snapshot());
    result.set("snapshotsQueued", session_world_.queued_snapshots());
    result.set("snapshotBytesQueued", session_world_.queued_bytes());
    result.set("snapshotPlaybackActive", session_world_.playback().active);
    result.set("snapshotPlaybackMs", session_world_.playback().applied_ms);
    result.set("snapshotsConsumed",
               static_cast<double>(session_world_.consumed_snapshots()));
    result.set("snapshotComplete",
               session_world_.has_consumed_snapshot() && snapshot.complete());
    result.set("snapshotStatus", static_cast<unsigned>(snapshot.status));
    result.set("snapshotEntity", snapshot.entity);
    result.set("snapshotComponent", snapshot.component);
    result.set("snapshotField", snapshot.field);
    result.set("snapshotCursor", snapshot.cursor);
    result.set("homeWorldEpoch", world_.epoch());
    result.set("homeWorldTick", world_.tick());
    result.set("homeWorldEntities", world_.entity_count());
    result.set("homeWorldViews", world_.view_handles().size());
    result.set("firstViewPresent", world_.first_view() != nullptr);
    result.set("firstViewHandle", world_.first_view_handle().value_or(0));
    result.set("firstViewFlags", world_.first_view() ? world_.first_view()->flags : 0);
    const auto& frame = session_world_.frame_state();
    result.set("sceneOwnerGeneration", frame.generation);
    result.set("sceneObservedViewHandle", frame.first_view_handle.value_or(0));
    result.set("sceneObservedFollowHandle", frame.followed_entity.value_or(0));
    result.set("sceneTransitionTarget", frame.transition_target);
    result.set("sceneTransitionProgress", frame.scene_progress);
    result.set("sceneSocketProgress", frame.socket_progress);
    result.set("sceneUsesOffscreen", frame.render_to_offscreen);
    result.set("scenePrimaryLatch", session_world_.latches().primary_latch);
    result.set("sceneFallbackLatch", session_world_.latches().fallback_latch);
    result.set("wireCameraOwners", session_world_.camera_owner_count());
    result.set("transformOwners", session_world_.transforms().size());
    result.set("transformParentRejected",
               session_world_.transform_parent_rejected());
    result.set("wireCameraView", session_world_.wire_camera_view().value_or(0));
    const auto camera = session_world_.wire_camera();
    result.set("wireCameraX", camera ? emscripten::val(camera->x)
                                   : emscripten::val::null());
    result.set("wireCameraY", camera ? emscripten::val(camera->y)
                                   : emscripten::val::null());
    result.set("wireCameraZoom", camera ? emscripten::val(camera->zoom)
                                      : emscripten::val::null());
    result.set("displayedLevel", experience_.displayed_level);
    result.set("unsupportedCommand", transport_.unsupported_command());
    result.set("disconnectReason", transport_.disconnect_reason());
    const auto background = background_.position();
    result.set("backgroundX", background.x);
    result.set("backgroundY", background.y);
    result.set("backgroundTilesRasterized", background_.rasterized_tiles());
    result.set("floatingPetalCount",
               static_cast<unsigned>(floating_petals_.petals().size()));
    result.set("floatingPetalSpawnTimer", floating_petals_.spawn_timer());
    result.set("floatingPetalRandomInitialized",
               home_random_.state().engine_initialized);
    result.set("floatingPetalRandomState", home_random_.state().engine_state);
    result.set("floatingPetalsRendered", floating_petals_rendered_);
    const auto missing = floating_petals_.missing_renderer(
        profile_ ? &profile_->fixed.inventory_counters : nullptr);
    result.set("floatingPetalRendererReady", !missing.has_value());
    result.set("floatingPetalMissingType", missing
        ? emscripten::val(missing->type) : emscripten::val::null());
    result.set("floatingPetalMissingRarity", missing
        ? emscripten::val(missing->rarity) : emscripten::val::null());
    result.set("disposed", disposed_);
    return result;
  }

  void dispose() noexcept {
    if (disposed_) return;
    hide_nickname_input();
    scene_.reset_input();
    settings_page_.release(scene_.commands(), scene_.input_registry());
    changelog_page_.release(scene_.commands(), scene_.input_registry());
    if (account_page_)
      account_page_->release(scene_.commands(), scene_.input_registry());
    scene_.finish_input();
    scene_.commands().clear();
    toolbar_renderer_.release(scene_.commands());
    login_icons_.release(scene_.commands());
    nickname_prompt_.release(scene_.commands());
    passkey_prompt_.release(scene_.commands());
    ready_scene_.release(scene_.commands());
    background_.release(scene_.commands());
    floating_petals_.reset();
    floating_petals_rendered_ = false;
    session_world_.reset(owner_generation_);
    snapshot_received_ = false;
    home_random_device_.reset();
    if (scene_.commands().command_size() != 0) flush_commands();
    settings_preferences_.reset();
    oauth2_host_.reset();
    changelog_read_state_.reset();
    changelog_page_.unbind_document();
    changelog_source_.reset();
    local_storage_.reset();
    settings_preferences_host_.clear();
    disposed_ = true;
    flush_ = emscripten::val::undefined();
    text_width_ = emscripten::val::undefined();
    font_bounds_ = emscripten::val::undefined();
    clock_ = emscripten::val::undefined();
    send_ = emscripten::val::undefined();
    network_present_ = emscripten::val::undefined();
    network_ready_ = emscripten::val::undefined();
    open_url_ = emscripten::val::undefined();
    oauth2_state_random_ = emscripten::val::undefined();
    home_random_word_ = emscripten::val::undefined();
    nickname_input_host_ = {};
    passkey_host_ = {};
    passkey_authorization_.remove_owner();
    oauth2_state_.reset();
  }

 private:
  void ensure_changelog_source() {
    if (!local_storage_) return;
    if (!changelog_source_)
      changelog_source_.emplace(*local_storage_, catalog_.locale());
    changelog_page_.bind_document(changelog_source_->document());
  }

  void ensure_changelog_read_state() {
    if (changelog_read_state_ || !local_storage_) return;
    changelog_read_state_.emplace(
        *local_storage_, catalog_.locale(),
        core::ChangelogRevisionSource{
            this, [](void* user) {
              auto& app = *static_cast<HomeApplication*>(user);
              app.ensure_changelog_source();
              return changelog_revision(app.changelog_source_->document());
            }});
  }

  void ensure_account_page(bool touch_layout) {
    if (account_page_) return;
    account_page_.emplace(
        text_measurer_, catalog_, application_clock(),
        title_.provider_button_width(),
        touch_layout,
        ui::AccountPageCallbacks{
            this,
            [](void* user) noexcept {
              return static_cast<HomeApplication*>(user)->account_content_state();
            },
            [](void* user, render::CanvasCommands& commands,
               std::uint32_t surface, ui::AccountProvider provider,
               const input::Affine& transform) {
              auto& app = *static_cast<HomeApplication*>(user);
              const auto action =
                  provider == ui::AccountProvider::passkey
                      ? TitleLoginAction::passkey
                      : provider == ui::AccountProvider::discord
                          ? TitleLoginAction::discord
                          : TitleLoginAction::apple;
              (void)app.login_icons_.draw_icon(commands, surface, action,
                                               transform);
            },
            [](void* user, ui::AccountProvider provider) {
              static_cast<HomeApplication*>(user)->account_provider_released(
                  provider);
            },
            [](void* user) {
              static_cast<HomeApplication*>(user)->account_sign_out_released();
            }});
    account_page_->refresh_labels();
    account_page_->set_title(catalog_.translate("UI/Login/Title").text);
    account_page_->set_provider_button_width(title_.provider_button_width());
  }

  ui::AccountProviderLinks account_provider_links() const noexcept {
    if (!profile_) return {};
    const auto& fixed = profile_->fixed;
    return {fixed.passkey_linked(), fixed.discord_linked(), fixed.apple_linked()};
  }

  ui::AccountContentState account_content_state() noexcept {
    return {
        .profile = profile_ ? &profile_->fixed.header : nullptr,
        .links = account_provider_links(),
        .passkey_mode = passkey_authorization_.mode(),
    };
  }

  void account_provider_released(ui::AccountProvider provider) noexcept {
    switch (provider) {
      case ui::AccountProvider::passkey:
        if (title_state_.passkey_capability) {
          apply_passkey_effects(
              passkey_authorization_.begin_link(passkey_environment()));
        }
        break;
      case ui::AccountProvider::discord:
      case ui::AccountProvider::apple:
        begin_oauth2_authorization(provider == ui::AccountProvider::discord
            ? core::OAuth2ProviderKind::discord
            : core::OAuth2ProviderKind::appleid);
        break;
    }
    refresh_home_state();
    flush_network();
  }

  void begin_oauth2_authorization(core::OAuth2ProviderKind kind) {
    if (!oauth2_host_ || oauth2_state_random_.isUndefined()) return;
    const auto state = oauth2_state_.generate({
        this,
        [](void* context) noexcept {
          return static_cast<HomeApplication*>(context)
              ->oauth2_state_random_().as<std::uint32_t>();
        }});
    if (state.empty()) return;
    local_storage_->write("cp6_oauth2_state", state);
    const auto url = core::compose_oauth2_authorization_url(
        core::oauth2_provider(kind), state, oauth2_host_->component_encoder());
    oauth2_host_->navigate(url);
  }

  void account_sign_out_released() noexcept {
    reset_authorization();
    refresh_home_state();
    flush_network();
  }

  void reset_authorization() {
    apply_passkey_effects(passkey_authorization_.reset(
        core::PasskeyResetHost{
            this,
            [](void* context) {
              const auto& host =
                  static_cast<HomeApplication*>(context)->passkey_host_;
              if (!host.prevent_silent_access.isUndefined())
                host.prevent_silent_access();
            },
            [](void* context) noexcept {
              return static_cast<HomeApplication*>(context)
                  ->identity_operation_.submitted();
            }}));
  }

  void clear_stored_account_data() noexcept {
    auto state = scene_.state();
    state.identity.oauth2_data_available = false;
    scene_.set_state(state);
    if (local_storage_)
      local_storage_->remove("oauth2_data_DO_NOT_SHARE");
    else if (!passkey_host_.clear_external_login.isUndefined())
      passkey_host_.clear_external_login();
    profile_.reset();
  }

  double application_time() noexcept {
    return clock_.isUndefined() ? sample_ms_ : client_clock_.now();
  }

  std::uint32_t home_random_word() noexcept {
    return home_random_word_.isUndefined()
        ? (*home_random_device_)()
        : home_random_word_().as<std::uint32_t>();
  }

  core::ScalarClock application_clock() noexcept {
    return {this, [](void* user) noexcept {
              return static_cast<HomeApplication*>(user)->application_time();
            }};
  }

  core::PasskeyProfile passkey_profile() const {
    core::PasskeyProfile result;
    result.fresh = profile_ready_;
    result.account_present = profile_.has_value();
    if (profile_) {
      result.suppresses_prompt = profile_->fixed.suppresses_passkey_prompt();
      result.account_handle = profile_->fixed.header.public_handle;
      result.permanent_nickname = profile_->fixed.header.nickname;
    }
    result.localized_guest_name =
        catalog_.translate("UI/Login/GuestName").text;
    return result;
  }

  core::PasskeyEnvironment passkey_environment() const {
    return {title_state_.passkey_capability, passkey_profile()};
  }

  void apply_passkey_effects(core::PasskeyEffects effects) {
    for (auto& effect : effects) {
      std::visit([this](auto& value) {
        using Effect = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<Effect, core::PasskeyGetRequest> ||
                      std::is_same_v<Effect, core::PasskeyCreateRequest>) {
          const auto& host = [&]() -> const emscripten::val& {
            if constexpr (std::is_same_v<Effect, core::PasskeyGetRequest>)
              return passkey_host_.get;
            else return passkey_host_.create;
          }();
          if (host.isUndefined()) {
            if constexpr (std::is_same_v<Effect, core::PasskeyGetRequest>)
              apply_passkey_effects(
                  passkey_authorization_.complete_get(value.request_id, {}));
            else apply_passkey_effects(
                passkey_authorization_.complete_create(value.request_id, {}));
            return;
          }
          auto request = emscripten::val::object();
          request.set("requestId", value.request_id);
          request.set("challenge", passkey_browser_bytes(value.challenge));
          if constexpr (std::is_same_v<Effect, core::PasskeyCreateRequest>) {
            const auto user_id = std::as_bytes(std::span(value.account_handle));
            request.set("userId", passkey_browser_bytes(user_id));
            request.set("name", value.name);
            request.set("displayName", value.display_name);
          }
          host(request);
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeySubmitRegistration> ||
            std::is_same_v<Effect, core::PasskeySubmitAssertion>) {
          const auto size = [&]() {
            if constexpr (
                std::is_same_v<Effect, core::PasskeySubmitRegistration>)
              return net::passkey_registration_size(value.registration);
            else return net::passkey_assertion_size(value.assertion);
          }();
          if (!size || *size > 16 * 1024 * 1024) return;
          std::vector<std::byte> bytes(*size);
          net::PacketWriter writer(bytes);
          const bool written = [&]() {
            if constexpr (
                std::is_same_v<Effect, core::PasskeySubmitRegistration>)
              return net::write_passkey_registration(writer, value.registration);
            else return net::write_passkey_assertion(writer, value.assertion);
          }();
          if (written) (void)transport_.enqueue(writer.bytes());
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyRequestChallenge>) {
          std::array<std::byte, 1> bytes{};
          net::PacketWriter writer(bytes);
          if (net::write_passkey_challenge_request(writer))
            (void)transport_.enqueue(writer.bytes());
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyResetIdentitySubmission>) {
          identity_operation_.reset_submission();
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyResetTransientLogin>) {
          passkey_prompt_.reset_session();
          oauth2_callbacks_.clear_pending();
          auto state = scene_.state();
          state.identity.guest_selected = false;
          state.identity.oauth2_login_available = false;
          state.identity.passkey_login_selected =
              passkey_authorization_.mode() == core::PasskeyMode::sign_in;
          scene_.set_state(state);
          submit_identity();
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyPreventSilentAccess>) {
          if (!passkey_host_.prevent_silent_access.isUndefined())
            passkey_host_.prevent_silent_access();
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyClearExternalLoginAndProfile>) {
          clear_stored_account_data();
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyRefreshOwner>) {
          owner_refresh_pending_ = true;
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyCurrentUserDetails>) {
          if (passkey_host_.current_user_details.isUndefined()) return;
          auto details = emscripten::val::object();
          const auto user_id = std::as_bytes(std::span(value.user_handle));
          details.set("userId", passkey_browser_bytes(user_id));
          details.set("name", value.name);
          details.set("displayName", value.display_name);
          passkey_host_.current_user_details(details);
        } else if constexpr (
            std::is_same_v<Effect, core::PasskeyUnknownCredential>) {
          if (!passkey_host_.unknown_credential.isUndefined())
            passkey_host_.unknown_credential(
                passkey_browser_bytes(value.credential_id));
        }
      }, effect);
    }
  }

  bool fake_landscape() const noexcept {
    return title_state_.mobile_user_agent && browser_width_ < browser_height_;
  }

  void poll_nickname_input() noexcept {
    if (!nickname_native_present_ || !nickname_input_host_.ready()) return;
    const auto change =
        nickname_input_host_.poll(std::string(nickname_prompt_.input()));
    if (change.isUndefined() || change.isNull()) return;
    auto value = core::bound_nickname_input(change["value"].as<std::string>());
    nickname_prompt_.set_input(value.value);
    if (value.rewrite_native_value)
      nickname_input_host_.set_value(value.value);
  }

  void place_nickname_input(
      const HomeNicknameInputPlacement& placement) noexcept {
    if (!nickname_input_host_.ready()) return;
    poll_nickname_input();
    const auto input_length =
        static_cast<std::uint32_t>(nickname_prompt_.input().size());
    nickname_selection_anchor_ =
        std::min(nickname_selection_anchor_, input_length);
    nickname_selection_focus_ =
        std::min(nickname_selection_focus_, input_length);
    auto layout = emscripten::val::object();
    layout.set("initialValue", std::string(nickname_prompt_.input()));
    layout.set("x", placement.x);
    layout.set("y", placement.y);
    layout.set("width", placement.width);
    layout.set("height", placement.height);
    layout.set("framebufferWidth", scene_.viewport().pixels.width);
    layout.set("fontSize", placement.font_size);
    auto color = emscripten::val::object();
    color.set("red", placement.color[0]);
    color.set("green", placement.color[1]);
    color.set("blue", placement.color[2]);
    layout.set("color", color);
    layout.set("padding", placement.padding);
    layout.set("maxLength", placement.max_length);
    layout.set("heightRelative", fake_landscape());
    layout.set("centered", false);
    layout.set("enabled", placement.enabled);
    layout.set("focused", nickname_focused_);
    nickname_native_present_ = true;
    nickname_input_host_.place(layout);
    if (!title_state_.mobile_user_agent && !nickname_focused_) {
      nickname_focused_ = true;
      nickname_input_host_.focus();
    }
    poll_nickname_input();
  }

  void hide_nickname_input() noexcept {
    if (!nickname_native_present_) return;
    nickname_native_present_ = false;
    nickname_input_host_.hide();
  }

  void synchronize_nickname_selection() noexcept {
    poll_nickname_input();
    const auto anchor = static_cast<std::uint32_t>(nickname_prompt_.input().size());
    poll_nickname_input();
    const auto focus = static_cast<std::uint32_t>(nickname_prompt_.input().size());
    if (nickname_selection_anchor_ != anchor || nickname_selection_focus_ != focus) {
      if (nickname_native_present_)
        nickname_input_host_.set_selection(anchor, focus);
      nickname_selection_anchor_ = anchor;
      nickname_selection_focus_ = focus;
    }
    if (!nickname_native_present_) return;
    const auto selection = nickname_input_host_.selection();
    if (selection.isNull() || selection.isUndefined()) return;
    nickname_selection_anchor_ = selection["anchor"].as<std::uint32_t>();
    nickname_selection_focus_ = selection["focus"].as<std::uint32_t>();
  }

  void handle_login_action(TitleLoginAction action) noexcept {
    if (action == TitleLoginAction::discord ||
        action == TitleLoginAction::apple) {
      begin_oauth2_authorization(action == TitleLoginAction::discord
          ? core::OAuth2ProviderKind::discord
          : core::OAuth2ProviderKind::appleid);
      return;
    }
    if (action == TitleLoginAction::passkey) {
      if (!passkey_authorization_.select_sign_in()) return;
    } else if (action != TitleLoginAction::guest) return;
    auto state = scene_.state();
    if (action == TitleLoginAction::guest) state.identity.guest_selected = true;
    state.identity.passkey_login_selected =
        passkey_authorization_.mode() == core::PasskeyMode::sign_in;
    scene_.set_state(state);
    submit_identity();
    refresh_home_state();
  }

  void submit_identity() noexcept {
    auto inputs = scene_.state().identity;
    inputs.active_session_available = native_session_started_;
    const auto submission = identity_operation_.submit(inputs);
    if (submission.primary == net::IdentityAction::none) return;
    identity_submission_ = submission;
    if (identity_submission_.primary == net::IdentityAction::authenticate_passkey) {
      apply_passkey_effects(
          passkey_authorization_.advance(passkey_environment()));
    } else if (identity_submission_.primary == net::IdentityAction::initialize) {
      const std::array command{std::byte{27}};
      (void)transport_.enqueue(command);
    }
    if (identity_submission_.submit_oauth2_login) submit_oauth2_login();
    flush_network();
  }

  void submit_oauth2_login() {
    const auto& pending = oauth2_callbacks_.pending();
    if (!pending) return;
    const net::OAuth2LoginRequest request{
        pending->provider, pending->code, pending->redirect_uri,
        pending->additional};
    const auto size = net::oauth2_login_request_size(request);
    if (!size || *size > 16 * 1024 * 1024) return;
    std::vector<std::byte> bytes(*size);
    net::PacketWriter writer(bytes);
    if (net::write_oauth2_login_request(writer, request))
      (void)transport_.enqueue(writer.bytes());
  }

  void submit_nickname() noexcept {
    poll_nickname_input();
    if (!nickname_prompt_.valid() ||
        !nickname_submission_.begin(application_time()))
      return;
    std::array<std::byte, core::nickname_maximum_bytes + 2> storage{};
    net::PacketWriter writer(storage);
    if (net::write_nickname_request(writer, nickname_prompt_.input()))
      (void)transport_.enqueue(writer.bytes());
    if (!passkey_prompt_required())
      (void)ready_scene_.request_checked(true, application_clock());
  }

  bool passkey_prompt_required() const noexcept {
    return profile_ && ui::home_title_profile_facts(
        profile_->fixed.header.nickname.empty(), experience_.displayed_level,
        profile_->fixed.overrides_nickname_level_threshold(),
        {title_state_.passkey_capability, passkey_prompt_.prompt_skipped(),
         profile_->fixed.suppresses_passkey_prompt()}).passkey_prompt_required;
  }

  void reset_native_owner(std::uint32_t epoch,
                          bool replace_session = true) noexcept {
    ++owner_generation_;
    if (replace_session) session_world_.reset(owner_generation_, epoch);
    else session_world_.replace_epoch(epoch);
    passkey_authorization_.replace_owner(owner_generation_);
    profile_ready_ = false;
    identity_operation_ = {};
    identity_submission_ = {};
    initialize_received_ = false;
    settings_update_received_ = false;
    snapshot_received_ = false;
    auto& settings = scene_.settings_state();
    settings.queue = {};
    settings.queue_head = 0;
    settings.queue_size = 0;
    auto state = scene_.state();
    state.warp_active = false;
    scene_.set_state(state);
    submit_identity();
  }

  void refresh_home_state() noexcept {
    auto state = scene_.state();
    state.scene = session_world_.root_scene_gate();
    state.identity.passkey_login_selected =
        passkey_authorization_.mode() == core::PasskeyMode::sign_in;
    scene_.set_state(state);
    const auto identity = state.identity;
    const auto* view = world_.first_view();
    ui::HomeTitleProfileFacts facts;
    if (profile_) {
      facts = ui::home_title_profile_facts(
          profile_->fixed.header.nickname.empty(), experience_.displayed_level,
          profile_->fixed.overrides_nickname_level_threshold(),
          {title_state_.passkey_capability, passkey_prompt_.prompt_skipped(),
           profile_->fixed.suppresses_passkey_prompt()});
    }
    title_state_.identity = identity;
    const bool nickname_time_needed =
        (identity.oauth2_data_available || identity.oauth2_login_available ||
         identity.passkey_login_selected || identity.guest_selected) &&
        view && profile_ready_ && profile_ && facts.nickname_empty &&
        facts.nickname_required && nickname_submission_.pending();
    title_state_.stage = ui::select_home_title_stage({
        .identity_intent = identity.oauth2_data_available ||
            identity.oauth2_login_available || identity.passkey_login_selected ||
            identity.guest_selected,
        .first_view_present = view != nullptr,
        .profile_fresh = profile_ready_,
        .account_present = profile_.has_value(),
        .profile = facts,
        .nickname_submission = {nickname_submission_.pending(),
                                nickname_submission_.started_ms()},
        .now_ms = nickname_time_needed ? application_time() : 0.0,
        .first_view_flags = view ? view->flags : std::uint8_t{},
    });
    title_.set_selection(identity, title_state_.stage);
    nickname_prompt_.set_error(nickname_submission_.stored_error()
        ? nickname_submission_.error_text(application_time())
        : std::string_view{});
    passkey_prompt_.set_state({
        .browser_supports_passkeys = title_state_.passkey_capability,
        .profile_fresh = profile_ready_,
        .account_present = profile_.has_value(),
        .displayed_level = experience_.displayed_level,
        .profile_suppresses_prompt =
            profile_ && profile_->fixed.suppresses_passkey_prompt(),
        .owner_present = native_session_started_,
        .operation_in_flight = passkey_authorization_.operation_in_flight(),
        .operation = passkey_authorization_.mode() == core::PasskeyMode::link
            ? PasskeyLinkOperation::link_passkey
            : passkey_authorization_.mode() == core::PasskeyMode::sign_in
                ? PasskeyLinkOperation::other : PasskeyLinkOperation::idle,
    });
    const auto* time = world_.time();
    ready_scene_.set_state({
        .owner_present = native_session_started_,
        .first_view_flags =
            view ? std::optional{view->flags} : std::nullopt,
        .profile_fresh = profile_ready_,
        .profile = profile_
            ? std::optional{ui::home_ready_profile_facts(
                  *profile_, experience_.displayed_level)}
            : std::nullopt,
        .nickname = profile_ ? std::string_view{profile_->fixed.header.nickname}
                             : std::string_view{},
        .world_unix_seconds =
            time ? std::optional{time->unix_seconds} : std::nullopt,
    });
    ui::set_readiness(scene_.settings_state(), profile_.has_value(),
                      profile_ready_, scene_.settings_state().initialized);
  }

  void handoff_settings() noexcept {
    auto& settings = scene_.settings_state();
    ui::flush(settings);
    (void)ui::handoff_settings_commands(settings, {
        this, [](void* user, std::span<const std::byte> command) noexcept {
          return static_cast<HomeApplication*>(user)->transport_.enqueue(command)
              .has_value();
        }});
  }

  bool send_bytes(std::span<const std::uint8_t> bytes) {
    return send_(emscripten::val(emscripten::typed_memory_view(
        bytes.size(), bytes.data()))).as<bool>();
  }

  bool socket_ready() {
    return network_ready_().as<bool>();
  }

  bool socket_present() {
    return network_present_().as<bool>();
  }

  void flush_network() {
    if (send_.isUndefined()) return;
    for (const auto& bytes : transport_.take_outgoing()) (void)send_bytes(bytes);
  }

  render::TextMeasurementHost text_measurement_host() noexcept {
    render::TextMeasurementHost host{};
    host.context = this;
    host.width = [](void* user, std::string_view text, float size) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      return app.text_width_(std::string(text), size).as<double>();
    };
    host.font_bounds = [](void* user, float size) noexcept {
      auto& app = *static_cast<HomeApplication*>(user);
      const auto bounds = app.font_bounds_(size);
      return bounds.isUndefined()
                 ? render::fallback_font_bounds(size)
                 : render::FontBounds{bounds["top"].as<float>(),
                                      bounds["bottom"].as<float>()};
    };
    host.native_font_bounds = true;
    return host;
  }

  core::FrameHooks hooks() noexcept {
    return {this,
            [](void* user, const core::FrameTiming&) noexcept {
              auto& app = *static_cast<HomeApplication*>(user);
              if (std::exchange(app.owner_refresh_pending_, false)) {
                app.transport_.begin();
                app.reset_native_owner(0);
                app.native_restart_pending_ = true;
              }
              const auto quality = app.settings_preferences_
                  ? app.settings_preferences_->preferences().state().local.quality : 2u;
              const float scale = ui::render_resolution_scale(quality);
              if (!app.surface_pending_ && scale == app.render_scale_) return;
              app.render_scale_ = scale;
              const ui::PixelExtent pixels{
                  static_cast<std::int32_t>(app.pending_extent_.width * scale),
                  static_cast<std::int32_t>(app.pending_extent_.height * scale)};
              app.scene_.resize(pixels, app.pending_device_, scale);
              app.title_.resize(pixels, app.pending_device_, scale);
              app.surface_pending_ = false;
            },
            [](void* user, const core::FrameTiming& timing) noexcept {
              auto& app = *static_cast<HomeApplication*>(user);
              if (app.nickname_focused_ && !app.nickname_prompt_.rendered()) {
                app.synchronize_nickname_selection();
                app.nickname_focused_ = false;
              }
              app.touch_observed_ |=
                  std::exchange(app.touch_events_pending_, false);
              app.session_world_.observe_transition(
                  app.transport_.phase(), app.scene_.state().warp_active,
                  timing.render_elapsed_ms);
              const ui::SettingsInputFacts facts{
                  .mobile = app.title_state_.mobile_user_agent,
                  .touch_observed = app.touch_observed_,
                  .registered_touch_devices =
                      app.touch_device_registered_ ? 1 : 0};
              app.scene_.dispatch_input(
                  app.fake_landscape(),
                  !ui::settings_touch_layout(
                      facts, app.settings_page_.input_mode()));
            },
            [](void* user, const core::FrameTiming& timing) noexcept {
              auto& app = *static_cast<HomeApplication*>(user);
              app.sample_ms_ = app.clock_.isUndefined()
                  ? timing.sample_ms : app.client_clock_.now();
              const core::CachedClockSample cached(app.client_clock_, app.sample_ms_);
              struct Effects final : SessionFrameEffects {
                HomeApplication& app;
                double delta_ms;
                Effects(HomeApplication& owner, double delta) noexcept
                    : app(owner), delta_ms(delta) {}
                void consume_world() override {
                  app.session_world_.consume_snapshots();
                }
                void flush_transport() override { app.flush_network(); }
                void world_frame() override {
                  app.session_world_.begin_world_frame();
                  app.session_world_.sample_wire_camera();
                }
                void root_ui() override {
                  app.session_world_.advance_root_scene();
                  app.refresh_home_state();
                  app.scene_.frame(delta_ms);
                  if (!app.nickname_prompt_.rendered())
                    app.hide_nickname_input();
                  app.draw_debug(delta_ms);
                  app.toolbar_renderer_.flush_tooltips(
                      app.scene_.commands(), app.scene_.viewport());
                }
              } effects(app, static_cast<double>(timing.render_elapsed_ms));
              dispatch_session_frame(effects);
            },
            [](void* user, const core::FrameTiming&) noexcept {
              auto& app = *static_cast<HomeApplication*>(user);
              app.handoff_settings();
              app.flush_network();
              app.flush_commands();
              ++app.frames_;
            },
            [](void* user, const core::FrameTiming&) noexcept {
              static_cast<HomeApplication*>(user)->scene_.finish_input();
            }};
  }

  void flush_commands() noexcept {
    const auto bytes = scene_.commands().command_bytes();
    flush_(emscripten::val(emscripten::typed_memory_view(
        bytes.size(), reinterpret_cast<const std::uint8_t*>(bytes.data()))));
  }

  void draw_debug(double delta_ms) noexcept {
    const auto* focused = scene_.input_registry().focused_target();
    const bool text_focused = nickname_focused_ ||
        (focused && focused->cursor == input::CursorStyle::text);
    const bool toggle_pressed =
        scene_.keyboard().state(input::keys::semicolon).pressed;
    // Sample the allocator break only when the original formats its timing row.
    const auto memory_kb = debug_overlay_.memory_sample_due(toggle_pressed, text_focused)
        ? reinterpret_cast<std::uintptr_t>(::sbrk(0)) >> 10 : 0;
    debug_overlay_.frame(toggle_pressed,
                         text_focused, application_time(), delta_ms,
                         memory_kb, scene_.viewport());
    if (!debug_overlay_.enabled()) return;
    const auto counts = world_.debug_entity_counts();
    debug_overlay_.render(scene_.commands(), text_measurer_, scene_.viewport(),
        {counts.created, counts.changed, counts.deleted, counts.unknown, counts.total});
  }

  HomeScene scene_;
  struct ToolbarExternalLink {
    HomeApplication* app{};
    std::string_view url{};
  };
  std::array<ToolbarExternalLink, 2> toolbar_links_{};
  HomeBackground background_;
  net::IdentityOperation identity_operation_{};
  net::IdentitySubmission identity_submission_{};
  core::PasskeyAuthorization passkey_authorization_{};
  net::HomeTransport transport_{};
  net::HomeWorld world_{};
  std::optional<net::HomeProfile> profile_;
  core::OAuth2StartupCallbacks oauth2_callbacks_;
  core::ExperienceState experience_{};
  std::string native_endpoint_;
  LoginIconRenderer login_icons_;
  TitleScene title_;
  TitleSceneState title_state_{};
  core::LocalizationCatalog catalog_;
  core::StringRegistry string_registry_;
  render::TextMeasurer text_measurer_;
  ui::SettingsPage settings_page_;
  ui::ChangelogPage changelog_page_;
  ui::DebugOverlay debug_overlay_;
  std::optional<ui::AccountPage> account_page_;
  HomeToolbarRenderer toolbar_renderer_;
  HomeNicknamePrompt nickname_prompt_;
  HomePasskeyPromptScene passkey_prompt_;
  ui::NicknameSubmission nickname_submission_;
  HomeReadyScene ready_scene_;
  std::optional<std::random_device> home_random_device_;
  core::ClientRandom home_random_;
  HomeCirclePetalRendererFactory floating_petal_renderers_;
  HomeFloatingPetals floating_petals_;
  core::FrameLifecycle lifecycle_;
  emscripten::val flush_;
  SessionWorldOwner session_world_;
  emscripten::val text_width_{emscripten::val::undefined()};
  emscripten::val font_bounds_{emscripten::val::undefined()};
  emscripten::val clock_{emscripten::val::undefined()};
  core::ClientClock client_clock_{
      {}, {this,
           [](void* user) noexcept {
             return static_cast<HomeApplication*>(user)->preferred_clock_available_;
           },
           [](void* user, bool) noexcept {
             return static_cast<HomeApplication*>(user)->clock_().as<double>();
           }}};
  emscripten::val send_{emscripten::val::undefined()};
  emscripten::val network_present_{emscripten::val::undefined()};
  emscripten::val network_ready_{emscripten::val::undefined()};
  emscripten::val open_url_{emscripten::val::undefined()};
  emscripten::val oauth2_state_random_{emscripten::val::undefined()};
  emscripten::val home_random_word_{emscripten::val::undefined()};
  SettingsPreferencesHost settings_preferences_host_;
  std::optional<OAuth2Host> oauth2_host_;
  std::optional<core::LocalStorage> local_storage_;
  std::optional<core::ChangelogSource> changelog_source_;
  std::optional<core::ChangelogReadState> changelog_read_state_;
  core::OAuth2StateGenerator oauth2_state_{};
  std::optional<ui::SettingsBrowserPreferences> settings_preferences_;
  std::string prepared_settings_realm_;
  std::string browser_languages_;
  float render_scale_{1.0f};
  NicknameInputHost nickname_input_host_{};
  PasskeyHost passkey_host_{};
  ui::PixelExtent pending_extent_{};
  ui::UiDevice pending_device_{ui::UiDevice::desktop};
  std::uint32_t frames_{};
  std::uint32_t nickname_selection_anchor_{};
  std::uint32_t nickname_selection_focus_{};
  std::uint32_t owner_generation_{};
  double sample_ms_{};
  double browser_width_{};
  double browser_height_{};
  TitleLoginAction last_login_action_{TitleLoginAction::none};
  HomePasskeyPromptAction last_passkey_action_{HomePasskeyPromptAction::none};
  bool text_host_ready_{};
  bool preferred_clock_available_{};
  bool surface_pending_{};
  bool disposed_{};
  bool profile_ready_{};
  bool initialize_received_{};
  bool settings_update_received_{};
  bool snapshot_received_{};
  bool native_session_started_{};
  bool nickname_native_present_{};
  bool nickname_focused_{};
  bool owner_refresh_pending_{};
  bool native_restart_pending_{};
  bool settings_realm_reconnect_requested_{};
  bool changelog_attention_{};
  bool touch_device_registered_{};
  bool touch_events_pending_{};
  bool touch_observed_{};
  bool floating_petals_rendered_{};
};

std::shared_ptr<HomeApplication> create_home_application(
    emscripten::val flush) {
  return std::make_shared<HomeApplication>(std::move(flush));
}

}  // namespace
}  // namespace florr::client::browser

EMSCRIPTEN_BINDINGS(home_browser) {
  using namespace emscripten;
  using florr::client::browser::HomeApplication;
  using florr::client::browser::HomeAuthorization;
  using florr::client::browser::create_home_application;
  using florr::client::input::KeyLocation;
  using florr::client::input::TouchPhase;
  using florr::client::ui::UiDevice;
  enum_<UiDevice>("UiDevice")
      .value("desktop", UiDevice::desktop)
      .value("phone", UiDevice::phone)
      .value("tablet", UiDevice::tablet);
  enum_<KeyLocation>("KeyLocation")
      .value("standard", KeyLocation::standard)
      .value("left", KeyLocation::left)
      .value("right", KeyLocation::right)
      .value("keypad", KeyLocation::keypad);
  enum_<TouchPhase>("TouchPhase")
      .value("begin", TouchPhase::begin)
      .value("end", TouchPhase::end)
      .value("move", TouchPhase::move);
  class_<HomeApplication>("HomeApplication")
      .smart_ptr<std::shared_ptr<HomeApplication>>("HomeApplicationPtr")
      .function("setTextHost", &HomeApplication::set_text_host)
      .function("setClockHost", &HomeApplication::set_clock_host)
      .function("setNetworkHost", &HomeApplication::set_network_host)
      .function("setNetworkSocketHost", &HomeApplication::set_network_socket_host)
      .function("setOpenUrlHost", &HomeApplication::set_open_url_host)
      .function("setSettingsPreferencesHost",
                &HomeApplication::set_settings_preferences_host)
      .function("settingsLocalSaveTimer",
                &HomeApplication::settings_local_save_timer)
      .function("setOAuth2Host", &HomeApplication::set_oauth2_host)
      .function("setOAuth2StateHost", &HomeApplication::set_oauth2_state_host)
      .function("setHomeRandomHost", &HomeApplication::set_home_random_host)
      .function("setNicknameInputHost", &HomeApplication::set_nickname_input_host)
      .function("setPasskeyHost", &HomeApplication::set_passkey_host)
      .function("passkeyGetResult", &HomeApplication::passkey_get_result)
      .function("passkeyCreateResult", &HomeApplication::passkey_create_result)
      .function("takeNativeRestart", &HomeApplication::take_native_restart)
      .function("nicknameInputFocus", &HomeApplication::nickname_input_focus)
      .function("browserViewport", &HomeApplication::browser_viewport)
      .function("beginNativeSession", &HomeApplication::begin_native_session)
      .function("reconnectNativeSession", &HomeApplication::reconnect_native_session)
      .function("acceptServer", &HomeApplication::accept_server)
      .function("nativeEndpoint", &HomeApplication::native_endpoint)
      .function("socketOpened", &HomeApplication::socket_opened)
      .function("socketClosed", &HomeApplication::socket_closed)
      .function("socketMessage", &HomeApplication::socket_message)
      .function("configureBrowser", &HomeApplication::configure_browser)
      .function("browserLanguages", &HomeApplication::browser_languages)
      .function("resize", &HomeApplication::resize)
      .function("start", &HomeApplication::start)
      .function("frame", &HomeApplication::frame)
      .function("pointer", &HomeApplication::pointer)
      .function("registerTouchDevice", &HomeApplication::register_touch_device)
      .function("touch", &HomeApplication::touch)
      .function("cursor", &HomeApplication::cursor)
      .function("wheel", &HomeApplication::wheel)
      .function("key", &HomeApplication::key)
      .function("blur", &HomeApplication::blur)
      .function("snapshot", &HomeApplication::snapshot)
      .function("dispose", &HomeApplication::dispose);
  class_<HomeAuthorization>("HomeAuthorization")
      .constructor<>()
      .function("begin", &HomeAuthorization::begin)
      .function("policyResponse", &HomeAuthorization::policy_response)
      .function("storageResponse", &HomeAuthorization::storage_response)
      .function("verificationResponse", &HomeAuthorization::verification_response)
      .function("persistenceResponse", &HomeAuthorization::persistence_response)
      .function("cleanupResponse", &HomeAuthorization::cleanup_response)
      .function("hostFailed", &HomeAuthorization::host_failed)
      .function("cancel", &HomeAuthorization::cancel)
      .function("credential", &HomeAuthorization::credential)
      .function("snapshot", &HomeAuthorization::snapshot);
  function("createHomeApplication", &create_home_application);
}
