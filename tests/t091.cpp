// t091 — bit_cast + popcount + countl_zero
// Catégorie: numerique | C++23: std::bit_cast, std::popcount, std::countl_zero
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
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 300; ++i) {
    float f = float(i) / 7.0f;
    auto bits = std::bit_cast<std::uint32_t>(f);
    h = fnv(h, std::uint64_t(std::popcount(bits)) ^ (std::countl_zero(bits) << 5));
    h = fnv(h, std::uint64_t(std::countr_zero(bits | 1u)));
  }
  std::cout << "h=" << h << "\n";
}
