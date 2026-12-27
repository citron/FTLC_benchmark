// t014 — Produit scalaire triple views::zip
// Catégorie: ranges | C++23: views::zip, views::transform, structured bindings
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
  auto a = std::views::iota(1, 201) | std::ranges::to<std::vector<int>>();
  auto b = a | std::views::transform([](int x) { return x * x % 97; })
             | std::ranges::to<std::vector<int>>();
  auto c = a | std::views::transform([](int x) { return (x * 7 + 3) % 53; })
             | std::ranges::to<std::vector<int>>();
  auto z = std::views::zip(a, b, c)
         | std::views::transform([](const auto& t) {
             auto [x, y, w] = t;
             return x * y - w;
           });
  std::int64_t s = std::ranges::fold_left(z, std::int64_t{0}, std::plus<>{});
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::uint64_t(s)) << "\n";
}
