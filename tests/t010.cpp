// t010 — flat_multiset tri décroissant + ranges::to
// Catégorie: conteneurs | C++23: std::flat_multiset, std::greater, ranges::to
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
#include <expected>
#include <flat_map>
#include <flat_set>
#include <map>
#include <mdspan>
#include <memory>
#include <optional>
#include <set>
#include <variant>

int main() {
  std::vector<int> raw(400);
  std::uint64_t x = K;
  for (int& v : raw) { x = x * 6364136223846793005ULL + 7; v = int((x >> 32) % 211); }
  std::flat_multiset<int, std::greater<>> ms(raw.begin(), raw.end());
  auto top = ms | std::views::take(40) | std::ranges::to<std::vector<int>>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : top) h = fnv(h, v);
  auto evens = ms | std::views::filter([](int v) { return v % 2 == 0; })
                  | std::ranges::to<std::vector<int>>();
  for (int v : evens) h = fnv(h, v ^ 0x55);
  std::cout << "h=" << h << "\n";
}
