// t018 — Sous-échantillonnage stride + reverse
// Catégorie: ranges | C++23: views::stride, views::reverse, views::take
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
  auto seq = std::views::iota(0, 1000)
    | std::views::stride(7)
    | std::views::reverse
    | std::views::take(50)
    | std::views::transform([](int n) { return n * n % 1009; });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : seq) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
