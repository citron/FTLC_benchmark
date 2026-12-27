// t053 — Fold expressions gauche/droite + min/max
// Catégorie: templates | C++23: fold expressions, parameter packs, binary fold
// AUTO-GENERATED — C++23 conformance / benchmark suite
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

inline constexpr std::uint64_t fnv(std::uint64_t h, std::uint64_t x) {
  return (h ^ (x + 0x9e3779b97f4a7c15ULL)) * 1099511628211ULL;
}
inline constexpr std::uint64_t K = 0x123456789abcdef0ULL;
#include <concepts>

template <typename... Ts>
constexpr std::uint64_t all_ops(Ts... xs) {
  return ((fnv(0x811c9dc5ULL, std::uint64_t(xs)) + ...) ^
          (std::uint64_t{1} * ... * std::uint64_t(xs % 7 + 1)));
}
template <typename T, typename... Ts>
constexpr T first_arg(T a, Ts...) { return a; }
int main() {
  std::uint64_t h = 0;
  for (int i = 1; i <= 10; ++i)
    h = fnv(h, all_ops(i, 2 * i + 1, 3 * i - 2, i % 5));
  std::cout << "h=" << fnv(h, std::uint64_t(first_arg(42, 1, 2, 3))) << "\n";
}
