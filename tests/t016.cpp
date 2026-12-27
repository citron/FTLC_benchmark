// t016 — Aplatissement views::join_with
// Catégorie: ranges | C++23: views::join_with, views::transform, views::iota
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
  auto groups = std::views::iota(1, 16)
    | std::views::transform([](int n) {
        return std::views::iota(0, n)
             | std::views::transform([n](int k) { return n * 100 + k; });
      });
  auto flat = groups | std::views::join_with(-1);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : flat) h = fnv(h, std::uint64_t(v + 100000));
  std::cout << "h=" << h << "\n";
}
