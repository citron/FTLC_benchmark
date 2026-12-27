// t051 — Lambda générique + fold sur packs
// Catégorie: templates | C++23: template lambda, variadic fold, auto params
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

int main() {
  auto combine = [](auto init, auto... xs) {
    return (init + ... + xs);
  };
  auto min_all = [](auto first, auto... xs) {
    return std::ranges::min({first, xs...});
  };
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i <= 20; ++i)
    h = fnv(h, std::uint64_t(combine(i, i * 2, i * 3, i * 4, i * 5)));
  h = fnv(h, std::uint64_t(min_all(9, 4, 7, 2, 11, 3)));
  std::cout << "h=" << h << "\n";
}
