// t011 — Pipeline Collatz filter/transform/fold_left
// Catégorie: ranges | C++23: views::filter, views::transform, ranges::fold_left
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
#include <deque>
#include <list>
#include <map>
#include <numeric>
#include <set>

int main() {
  auto steps = [](int n) {
    int c = 0;
    while (n != 1) { n = (n % 2) ? 3 * n + 1 : n / 2; ++c; }
    return c;
  };
  auto rng = std::views::iota(1, 600)
    | std::views::filter([](int n) { return n % 3 != 0 && n % 5 != 0; })
    | std::views::transform(steps);
  int total = std::ranges::fold_left(rng, 0, std::plus<>{});
  int mx = std::ranges::fold_left(rng, 0, [](int a, int b) { return a > b ? a : b; });
  std::cout << "h=" << fnv(fnv(0x811c9dc5ULL, total), mx) << "\n";
}
