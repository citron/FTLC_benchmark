// t022 — Médiane ranges::nth_element
// Catégorie: algorithmes | C++23: ranges::nth_element, ranges::is_sorted, ranges::minmax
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
  std::vector<int> v(501);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 19; e = int((x >> 32) % 10000); }
  auto mid = v.begin() + 250;
  std::ranges::nth_element(v, mid);
  int med = *mid;
  auto [mn, mx] = std::ranges::minmax(v);
  std::ranges::sort(v);
  bool sorted = std::ranges::is_sorted(v);
  std::cout << "h=" << fnv(fnv(fnv(0x811c9dc5ULL, med), std::uint64_t(mx - mn)), sorted) << "\n";
}
