// t013 — Moyennes mobiles views::sliding
// Catégorie: ranges | C++23: views::sliding, views::transform, ranges::fold_left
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
  std::array<int, 120> a{};
  std::uint64_t x = K;
  for (int& e : a) { x = x * 6364136223846793005ULL + 11; e = int((x >> 32) % 500); }
  auto ma = a | std::views::slide(7)
               | std::views::transform([](auto w) {
                   return std::ranges::fold_left(w, 0, std::plus<>{}) / 7;
                 });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : ma) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
