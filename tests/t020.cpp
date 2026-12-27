// t020 — Pipeline ranges::to map + vues composées
// Catégorie: ranges | C++23: ranges::to<std::map>, views::common, views::transform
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
  auto seq = std::views::iota(1, 300)
    | std::views::transform([](int n) { return std::pair{n % 19, n * n}; });
  auto grouped = seq | std::ranges::to<std::multimap<int, int>>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& [k, v] : grouped) h = fnv(h, std::uint64_t(k) ^ (std::uint64_t(v) << 11));
  auto cnt = grouped | std::views::keys
                     | std::views::common
                     | std::ranges::to<std::vector<int>>();
  std::cout << "h=" << fnv(h, cnt.size()) << "\n";
}
