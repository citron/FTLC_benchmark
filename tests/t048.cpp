// t048 — Contraintes sur types de rangs et dimensions
// Catégorie: concepts | C++23: std::rank, std::extent, std::is_bounded_array, requires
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
#include <concepts>
#include <type_traits>

template <typename T>
concept Matrix2D = std::is_bounded_array_v<T> && std::rank_v<T> == 2
               && std::integral<std::remove_all_extents_t<T>>;
template <Matrix2D M>
constexpr std::uint64_t trace(const M& m) {
  std::uint64_t h = 0;
  for (std::size_t i = 0; i < std::extent_v<M, 0>; ++i) h = fnv(h, std::uint64_t(m[i][i]));
  return h;
}
int main() {
  int m[4][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12},{13,14,15,16}};
  static_assert(Matrix2D<decltype(m)>);
  std::cout << "h=" << trace(m) << "\n";
}
