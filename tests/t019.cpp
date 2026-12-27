// t019 — Différences secondes views::adjacent<3>
// Catégorie: ranges | C++23: views::adjacent<3>, views::transform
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
  std::vector<int> v(80);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 15; e = int((x >> 33) % 997); }
  auto d2 = v | std::views::adjacent<3>
               | std::views::transform([](const auto& t) {
                   auto [a, b, c] = t;
                   return c - 2 * b + a;
                 });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int d : d2) h = fnv(h, std::uint64_t(d + 100000));
  std::cout << "h=" << h << "\n";
}
