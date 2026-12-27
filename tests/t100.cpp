// t100 — Élimination gaussienne + pivot partiel
// Catégorie: numerique | C++23: dense linear solve, partial pivoting, std::span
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

int main() {
  constexpr int N = 40;
  std::array<std::array<double, N + 1>, N> m{};
  std::uint64_t x = K;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      x = x * 6364136223846793005ULL + 101;
      m[i][j] = double(int((x >> 33) % 21) - 10);
    }
    m[i][i] += 40.0;
    m[i][N] = double(i * 7 + 3);
  }
  for (int col = 0; col < N; ++col) {
    int piv = col;
    for (int r = col + 1; r < N; ++r)
      if (std::abs(m[r][col]) > std::abs(m[piv][col])) piv = r;
    std::swap(m[col], m[piv]);
    for (int r = col + 1; r < N; ++r) {
      double f = m[r][col] / m[col][col];
      for (int c = col; c <= N; ++c) m[r][c] -= f * m[col][c];
    }
  }
  std::array<double, N> sol{};
  for (int i = N - 1; i >= 0; --i) {
    double s = m[i][N];
    for (int j = i + 1; j < N; ++j) s -= m[i][j] * sol[j];
    sol[i] = s / m[i][i];
  }
  double acc = 0.0;
  for (int i = 0; i < N; ++i) acc += sol[i] * double(i + 1);
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
