// t094 — std::numbers + hypot/lerp
// Catégorie: numerique | C++23: std::numbers, std::hypot, std::lerp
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
  double acc = std::numbers::pi_v<double> + std::numbers::e_v<double> + std::numbers::sqrt2_v<double>;
  for (int i = 1; i <= 100; ++i) {
    double x = double(i) / 13.0;
    acc += std::hypot(x, 1.0 / x) + std::lerp(x, 2.0 * x, 0.25) * std::numbers::ln2_v<double>;
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
