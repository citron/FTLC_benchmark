// t003 — Tenseur 3D mdspan + contraction
// Catégorie: conteneurs | C++23: std::mdspan, std::extents, layout_left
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
  constexpr std::size_t A = 8, B = 9, C = 7;
  std::array<double, A * B * C> buf{};
  std::mdspan<double, std::extents<std::size_t, A, B, C>, std::layout_left> t(buf.data());
  for (std::size_t i = 0; i < A; ++i)
    for (std::size_t j = 0; j < B; ++j)
      for (std::size_t k = 0; k < C; ++k)
        t[i, j, k] = double((i * 13 + j * 7 + k * 3) % 31) / 7.0;
  double acc = 0.0;
  for (std::size_t j = 0; j < B; ++j) {
    double s = 0.0;
    for (std::size_t i = 0; i < A; ++i)
      for (std::size_t k = 0; k < C; ++k) s += t[i, j, k] * double(i + k + 1);
    acc += s * s / (1.0 + double(j));
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
