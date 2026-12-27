// t017 — Recherche grid views::cartesian_product
// Catégorie: ranges | C++23: views::cartesian_product, views::filter, ranges::fold_left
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
  auto xs = std::views::iota(-20, 21);
  auto ys = std::views::iota(-20, 21);
  auto pts = std::views::cartesian_product(xs, ys)
    | std::views::filter([](const auto& p) {
        auto [x, y] = p;
        return x * x + 2 * y * y <= 250 && (x + y) % 3 == 0;
      })
    | std::views::transform([](const auto& p) {
        auto [x, y] = p;
        return x * 31 + y * 17;
      });
  std::int64_t s = std::ranges::fold_left(pts, std::int64_t{0}, std::plus<>{});
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::uint64_t(s)) << "\n";
}
