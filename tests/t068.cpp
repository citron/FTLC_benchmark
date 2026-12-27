// t068 — Produit matriciel constexpr
// Catégorie: constexpr | C++23: constexpr std::array, compile-time matrix, static_assert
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
#include <array>
#include <format>
#include <numeric>
#include <string>
#include <vector>

constexpr int N = 6;
constexpr auto multiply() {
  std::array<std::array<int, N>, N> a{}, b{}, c{};
  for (int i = 0; i < N; ++i)
    for (int j = 0; j < N; ++j) { a[i][j] = (i + j + 1) % 7; b[i][j] = (i * j + 3) % 5; }
  for (int i = 0; i < N; ++i)
    for (int k = 0; k < N; ++k)
      for (int j = 0; j < N; ++j) c[i][j] += a[i][k] * b[k][j];
  return c;
}
constexpr auto C = multiply();
static_assert(C[0][0] == 63);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& row : C) for (int v : row) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
