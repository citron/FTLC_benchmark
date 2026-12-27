// t027 — minmax_element + projections
// Catégorie: algorithmes | C++23: ranges::minmax_element, ranges::minmax, projections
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

struct P { int x; int y; };
int main() {
  std::vector<P> v(250);
  std::uint64_t x = K;
  for (auto& e : v) {
    x = x * 6364136223846793005ULL + 29;
    e = {int((x >> 32) % 1000), int((x >> 16) % 997)};
  }
  auto [lo, hi] = std::ranges::minmax_element(v, {}, &P::y);
  auto [a, b] = std::ranges::minmax(v, [](const P& l, const P& r) { return l.x < r.x; });
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::uint64_t(lo->y) ^ (std::uint64_t(hi->y) << 10));
  h = fnv(h, std::uint64_t(a.x) ^ (std::uint64_t(b.x) << 10));
  std::cout << "h=" << h << "\n";
}
