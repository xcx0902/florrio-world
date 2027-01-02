#pragma once

#include <array>
#include <optional>
#include <string>
#include <string_view>

namespace florr::client::core {

// The language registry accepts these exact codes and aliases. Browser
// candidates replace '-' with '_'; stored preferences are looked up verbatim.
inline std::optional<std::string_view> resolve_locale_code(
    std::string_view code) noexcept {
  constexpr std::array<std::string_view, 7> locales{
      "zh_CN", "zh_TW", "en_US", "vi_VN", "pt_BR", "ja_JP", "ru_RU"};
  constexpr std::array<std::string_view, 7> aliases{
      "", "", "en", "vn", "pt", "ja", "ru"};
  for (std::size_t index = 0; index < locales.size(); ++index)
    if (code == locales[index] || (!aliases[index].empty() && code == aliases[index]))
      return locales[index];
  return std::nullopt;
}

inline std::string_view select_startup_locale(
    std::optional<std::string_view> preference,
    std::string_view browser_languages) {
  if (preference)
    if (const auto selected = resolve_locale_code(*preference)) return *selected;
  while (!browser_languages.empty()) {
    const auto end = browser_languages.find(',');
    std::string candidate(browser_languages.substr(0, end));
    for (auto& character : candidate)
      if (character == '-') character = '_';
    if (const auto selected = resolve_locale_code(candidate)) return *selected;
    if (end == std::string_view::npos) break;
    browser_languages.remove_prefix(end + 1);
  }
  return "en_US";
}

}  // namespace florr::client::core
