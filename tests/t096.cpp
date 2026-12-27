// t096 — Noyau BLAS + [[assume]] C++23
// Catégorie: numerique | C++23: [[assume]], std::span<double>, dot product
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
#include <charconv>
#include <cmath>
#include <complex>
#include <numbers>
#include <random>
#include <stdfloat>

double dot(std::span<const double> a, std::span<const double> b) {
  [[assume(a.size() == b.size())]];
  double s0 = 0.0, s1 = 0.0;
  std::size_t n = a.size() & ~std::size_t(1);
  for (std::size_t i = 0; i < n; i += 2) { s0 += a[i] * b[i]; s1 += a[i+1] * b[i+1]; }
  if (n != a.size()) s0 += a[n] * b[n];
  return s0 + s1;
}
int main() {
  constexpr std::size_t N = 1024;
  std::array<double, N> a{}, b{};
  for (std::size_t i = 0; i < N; ++i) {
    a[i] = double((i * 37 + 11) % 101) / 13.0;
    b[i] = double((i * 19 + 7) % 97) / 11.0;
  }
  double acc = 0.0;
  for (int r = 0; r < 10; ++r) acc += dot(std::span<const double>(a), std::span<const double>(b));
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
