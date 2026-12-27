// t099 — mt19937_64 + distribution déterministe
// Catégorie: numerique | C++23: std::mt19937_64, uniform_int_distribution, statistics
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
  std::mt19937_64 rng(0xC0FFEEULL);
  std::uniform_int_distribution<int> d(0, 99);
  std::array<std::uint64_t, 100> hist{};
  for (int i = 0; i < 20000; ++i) ++hist[std::size_t(d(rng))];
  double mean = 0.0, var = 0.0;
  for (std::size_t i = 0; i < hist.size(); ++i) mean += double(i) * double(hist[i]);
  mean /= 20000.0;
  for (std::size_t i = 0; i < hist.size(); ++i) {
    double dx = double(i) - mean;
    var += dx * dx * double(hist[i]);
  }
  var /= 20000.0;
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto c : hist) h = fnv(h, c);
  std::cout << "h=" << fnv(h, std::bit_cast<std::uint64_t>(var)) << "\n";
}
