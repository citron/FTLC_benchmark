// t024 — Rotation et décalages ranges
// Catégorie: algorithmes | C++23: ranges::rotate, ranges::shift_left, ranges::shift_right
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
  std::vector<int> v(120);
  std::iota(v.begin(), v.end(), 0);
  std::ranges::rotate(v, v.begin() + 37);
  auto tail = std::ranges::shift_left(v, 20);
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto it = tail.begin(); it != v.end(); ++it) h = fnv(h, std::uint64_t(*it));
  std::ranges::shift_right(v, 15);
  for (int e : v) h = fnv(h, std::uint64_t(e + 7));
  std::cout << "h=" << h << "\n";
}
