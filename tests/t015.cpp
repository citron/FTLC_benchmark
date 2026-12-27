// t015 — Détection de plages views::chunk_by
// Catégorie: ranges | C++23: views::chunk_by, views::transform, ranges::distance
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
  std::vector<int> v(300);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 13; e = int((x >> 32) % 5); }
  auto runs = v | std::views::chunk_by(std::equal_to<>{})
                | std::views::transform([](auto r) {
                    return int(std::ranges::distance(r)) * int(*r.begin()) + 1;
                  });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int c : runs) h = fnv(h, std::uint64_t(c));
  std::cout << "h=" << h << "\n";
}
