// t004 — Transposition mdspan layout_stride
// Catégorie: conteneurs | C++23: std::mdspan, std::layout_stride, std::dynamic_extent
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
  constexpr std::size_t R = 24, C = 16;
  std::array<int, R * C> data{};
  for (std::size_t i = 0; i < R * C; ++i) data[i] = int((i * 37 + 11) % 101);
  std::mdspan<int, std::extents<std::size_t, R, C>> m(data.data());
  std::array<std::size_t, 2> strides{C, 1};
  std::array<std::size_t, 2> extents{C, R};
  std::mdspan<int, std::extents<std::size_t, C, R>, std::layout_stride>
      tr(data.data(), std::layout_stride::mapping<
         std::extents<std::size_t, C, R>>(std::extents<std::size_t, C, R>{}, strides));
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::size_t j = 0; j < C; ++j)
    for (std::size_t i = 0; i < R; ++i)
      if (tr[j, i] == m[i, j]) h = fnv(h, std::uint64_t(j * R + i) ^ tr[j, i]);
  std::cout << "h=" << h << "\n";
}
