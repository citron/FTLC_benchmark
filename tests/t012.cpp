// t012 — Blocs views::chunk + fold_left par bloc
// Catégorie: ranges | C++23: views::chunk, views::transform, ranges::fold_left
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
  std::vector<int> v(500);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 9; e = int((x >> 33) % 400); }
  auto chunks = v | std::views::chunk(13)
                  | std::views::transform([](auto ch) {
                      return std::ranges::fold_left(ch, 0, std::bit_xor<>{});
                    });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int c : chunks) h = fnv(h, std::uint64_t(c));
  std::cout << "h=" << h << "\n";
}
