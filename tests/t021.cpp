// t021 — Tri ranges avec projections
// Catégorie: algorithmes | C++23: ranges::sort, ranges::stable_sort, projections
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

struct Item { int key; int id; std::uint64_t payload; };
int main() {
  std::vector<Item> v(300);
  std::uint64_t x = K;
  for (int i = 0; i < 300; ++i) {
    x = x * 6364136223846793005ULL + 17;
    v[i] = {int((x >> 32) % 37), i, x};
  }
  std::ranges::stable_sort(v, {}, &Item::key);
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& e : v) h = fnv(h, e.payload ^ std::uint64_t(e.id));
  std::ranges::sort(v, std::greater<>{}, &Item::id);
  for (const auto& e : v) h = fnv(h, std::uint64_t(e.key));
  std::cout << "h=" << h << "\n";
}
