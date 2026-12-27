// t052 — Function templates abrégées auto
// Catégorie: templates | C++23: abbreviated function templates, concepts, auto parameter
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

template <std::integral... Ts>
constexpr std::uint64_t weighted(Ts... xs) {
  std::uint64_t w = 1, h = 0;
  ((h += std::uint64_t(xs) * w, w *= 3), ...);
  return h;
}
constexpr auto twice(std::integral auto x) { return x * 2; }
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 15; ++i) h = fnv(h, weighted(i, i + 1, i + 2, twice(i)));
  std::cout << "h=" << h << "\n";
}
