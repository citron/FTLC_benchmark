// t060 — NTTP tableau + structured bindings
// Catégorie: templates | C++23: std::array NTTP, structured bindings, template folding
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

template <std::array<int, 5> A>
constexpr std::uint64_t poly(std::uint64_t x) {
  auto [a, b, c, d, e] = A;
  return (((std::uint64_t(a) * x + b) * x + c) * x + d) * x + e;
}
int main() {
  constexpr auto P = poly<std::array{3, 1, 4, 1, 5}>;
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t x = 0; x < 30; ++x) h = fnv(h, P(x));
  std::cout << "h=" << h << "\n";
}
