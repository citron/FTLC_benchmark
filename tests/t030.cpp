// t030 — Préfixes/suffixes C++23 ranges
// Catégorie: algorithmes | C++23: ranges::starts_with, ends_with, contains, find_last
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
  std::vector<int> v(200);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 33; e = int((x >> 32) % 50); }
  std::vector<int> pre{1, 2, 3}, suf{47, 48, 49};
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::ranges::starts_with(v, pre));
  h = fnv(h, std::ranges::ends_with(v, suf));
  h = fnv(h, std::ranges::contains(v, 25));
  auto it = std::ranges::find_last(v, 25);
  h = fnv(h, std::uint64_t(it.begin() - v.begin()));
  auto sub = std::ranges::search(v, pre);
  h = fnv(h, std::uint64_t(sub.begin() - v.begin()));
  std::cout << "h=" << h << "\n";
}
