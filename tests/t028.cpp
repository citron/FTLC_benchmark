// t028 — partial_sort + count_if + transform
// Catégorie: algorithmes | C++23: ranges::partial_sort, ranges::count_if, ranges::transform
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
  std::vector<int> v(350);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 31; e = int((x >> 33) % 5000); }
  std::ranges::partial_sort(v, v.begin() + 12, std::greater<>{});
  std::vector<int> sq(12);
  std::ranges::transform(v.begin(), v.begin() + 12, sq.begin(), [](int n) { return n * n; });
  auto c = std::ranges::count_if(v, [](int n) { return n % 7 == 0; });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : sq) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << fnv(h, std::uint64_t(c)) << "\n";
}
