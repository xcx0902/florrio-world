#pragma once

#include <array>
#include <cstdint>

namespace florr::core {

inline constexpr double trader_cooldown = 24 * 60 * 60;
inline constexpr double oracle_cooldown = 28 * 60;
inline constexpr std::uint32_t mjolnir_type = 94;
inline constexpr double mjolnir_unique_cooldown = 3 * 60 * 60;
inline constexpr double crystal_recharge_half_life = 12 * 60 * 60;
inline constexpr std::array<std::uint32_t, 8> oracle_costs{7, 11, 19, 34, 65, 128, 253, 2503};
inline constexpr std::array<std::int64_t, 8> absorb_experience{
    1, 5, 50, 500, 10'000, 500'000, 50'000'000, 5'000'000'000};

struct AssemblerIngredient {
  std::uint32_t type{}, count{};
};

struct AssemblerRecipe {
  std::array<AssemblerIngredient, 3> inputs{};
  std::array<AssemblerIngredient, 2> outputs{};
};

// Recipe IDs and petal constants come from the selected client's f761 table.
// Zero entries terminate each ingredient list.
inline constexpr std::array<AssemblerRecipe, 20> assembler_recipes{{
    {{{{9, 1}, {69, 1}}}, {{{95, 2}}}},
    {{{{55, 1}, {69, 1}, {79, 1}}}, {{{101, 2}}}},
    {{{{79, 1}}}, {{{26, 1}}}},
    {{{{26, 1}}}, {{{79, 1}}}},
    {{{{48, 10}}}, {{{13, 1}}}},
    {{{{49, 1}}}, {{{22, 2}}}},
    {{{{99, 1}}}, {{{22, 2}}}},
    {{{{22, 1}, {39, 1}}}, {{{99, 1}}}},
    {{{{77, 1}}}, {{{3, 15}}}},
    {{{{3, 100'000}}}, {{{77, 1}}}},
    {{{{21, 3}}}, {{{96, 1}}}},
    {{{{17, 1}, {55, 1}}}, {{{100, 1}}}},
    {{{{5, 1}, {2, 1}}}, {{{38, 1}}}},
    {{{{29, 1}, {94, 1}, {79, 1}}}, {{{71, 1}}}},
    {{{{69, 3}}}, {{{69, 1}, {33, 1}}}},
    {{{{69, 1}}}, {{{94, 1}}}},
    {{{{98, 2}}}, {{{94, 1}}}},
    {{{{21, 1}, {2, 1}}}, {{{14, 1}}}},
    {{{{106, 10}}}, {{{37, 1}}}},
    {{{{94, 20}, {98, 1}}}, {{{109, 1}}}},
}};

inline constexpr bool absorbable_petal(std::uint32_t type, int rarity) {
  // f1057's selection gates take precedence over the wiki's exclusion list.
  return type > 0 && type <= 118 && rarity >= 0 && rarity <= 7 && type != 1 && type != 4 &&
         type != 94 && type != 104 && type != 108 && type != 118;
}

inline constexpr bool tradable_petal(std::uint32_t type, int rarity) {
  return type > 0 && type <= 118 && rarity >= 0 && rarity <= 7 && type != 1 && type != 74 &&
         type != 4 && type != 94 && type != 108 && type != 115;
}

inline constexpr bool forgeable_petal(std::uint32_t type) {
  return type > 0 && type <= 118 && type != 104 && type != 108 && type != 118;
}

}  // namespace florr::core
