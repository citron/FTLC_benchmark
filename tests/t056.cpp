// t056 — Lambda template explicite + init-capture
// Catégorie: templates | C++23: explicit template parameter list, init-capture, mutable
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
  auto acc = [state = std::uint64_t{0}](auto x) mutable {
    state = fnv(state, std::uint64_t(x));
    return state;
  };
  auto cast_sum = []<typename T>(T a, T b) -> T { return a + b; };
  std::uint64_t h = 0;
  for (int i = 0; i < 25; ++i) h = acc(cast_sum.template operator()<int>(i, i * i));
  std::uint64_t h2 = acc(cast_sum.template operator()<double>(1.5, 2.25));
  std::cout << "h=" << fnv(h, h2) << "\n";
}
