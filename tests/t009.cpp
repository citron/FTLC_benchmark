// t009 — Fenêtres glissantes sur std::span
// Catégorie: conteneurs | C++23: std::span, dynamic_extent, subspan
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
  std::array<int, 128> a{};
  std::uint64_t x = K;
  for (auto& v : a) { x = x * 6364136223846793005ULL + 5; v = int((x >> 33) % 251); }
  std::span<int, std::dynamic_extent> s(a);
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::size_t i = 0; i + 8 <= s.size(); ++i) {
    auto w = s.subspan(i, 8);
    int mn = *std::ranges::min_element(w);
    int mx = *std::ranges::max_element(w);
    int sum = std::ranges::fold_left(w, 0, std::plus<>{});
    h = fnv(h, std::uint64_t(mn ^ (mx << 8) ^ (sum << 16)));
  }
  std::cout << "h=" << h << "\n";
}
