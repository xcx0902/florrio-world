#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace florr::client::input {

struct NativeKey {
  std::uint32_t value{};

  bool operator==(const NativeKey&) const = default;
};

namespace keys {
inline constexpr NativeKey c{6};
inline constexpr NativeKey x{27};
inline constexpr NativeKey z{29};
inline constexpr NativeKey enter{40};
inline constexpr NativeKey escape{41};
inline constexpr NativeKey semicolon{51};
inline constexpr NativeKey keypad_enter{88};
inline constexpr NativeKey return2{158};
inline constexpr NativeKey left_shift{225};
inline constexpr NativeKey left_alt{226};
inline constexpr NativeKey right_shift{229};
inline constexpr NativeKey right_alt{230};
inline constexpr NativeKey left{79};
inline constexpr NativeKey right{80};
inline constexpr NativeKey down{81};
inline constexpr NativeKey up{82};
}  // namespace keys

enum class KeyLocation : std::uint32_t {
  standard = 0,
  left = 1,
  right = 2,
  keypad = 3,
};

struct BrowserKey {
  std::uint32_t key_code{};
  KeyLocation location{KeyLocation::standard};
  std::string_view key{};
};

std::optional<NativeKey> native_key(const BrowserKey& event) noexcept;

struct KeyState {
  bool held{};
  bool pressed{};
  bool released{};

  bool operator==(const KeyState&) const = default;
};

struct KeyEvent {
  NativeKey key{};
  bool down{};
};

class Keyboard {
 public:
  static constexpr std::size_t key_count = 512;

  bool dispatch(KeyEvent event) noexcept;
  bool dispatch(const BrowserKey& event, bool down) noexcept;
  KeyState state(NativeKey key) const noexcept;
  bool alt_held() const noexcept;
  void finish_frame() noexcept;
  void release_all() noexcept;
  void reset() noexcept;

 private:
  std::array<KeyState, key_count> states_{};
};

}  // namespace florr::client::input
