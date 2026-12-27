// t029 — copy_if + zip transformation
// Catégorie: algorithmes | C++23: ranges::copy_if, views::zip, ranges::transform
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
  auto src = std::views::iota(0, 400) | std::ranges::to<std::vector<int>>();
  std::vector<int> dst;
  std::ranges::copy_if(src, std::back_inserter(dst), [](int n) {
    return std::popcount(std::uint32_t(n)) % 2 == 0;
  });
  std::vector<int> out(dst.size());
  std::ranges::transform(std::views::zip(dst, out), out.begin(), [](const auto& p) {
    auto [a, b] = p; return a ^ (a >> 3);
  });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : out) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << h << "\n";
}
