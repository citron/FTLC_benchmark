// t026 — Recherche dichotomique ranges
// Catégorie: algorithmes | C++23: ranges::lower_bound, upper_bound, equal_range, binary_search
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
#include <numeric>
#include <set>

int main() {
  std::vector<int> v(400);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 27; e = int((x >> 32) % 800); }
  std::ranges::sort(v);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int q = 0; q < 100; ++q) {
    auto lo = std::ranges::lower_bound(v, q * 8);
    auto hi = std::ranges::upper_bound(v, q * 8);
    auto [f, l] = std::ranges::equal_range(v, q * 8);
    h = fnv(h, std::uint64_t(lo - v.begin()));
    h = fnv(h, std::uint64_t(hi - lo));
    h = fnv(h, std::uint64_t(l - f));
    h = fnv(h, std::ranges::binary_search(v, q * 8));
  }
  std::cout << "h=" << h << "\n";
}
