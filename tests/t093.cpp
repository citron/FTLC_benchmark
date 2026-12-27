// t093 — gcd/lcm + rationnels réduits
// Catégorie: numerique | C++23: std::gcd, std::lcm, rational arithmetic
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

struct Rat { std::int64_t n, d; };
Rat operator+(Rat a, Rat b) {
  std::int64_t g = std::gcd(a.d, b.d);
  std::int64_t num = a.n * (b.d / g) + b.n * (a.d / g);
  std::int64_t den = std::lcm(a.d, b.d);
  std::int64_t gg = std::gcd(num < 0 ? -num : num, den);
  return {num / gg, den / gg};
}
int main() {
  Rat r{0, 1};
  for (int i = 1; i <= 12; ++i) r = r + Rat{i, i + 7};
  std::cout << "h=" << fnv(fnv(0x811c9dc5ULL, r.n), r.d) << "\n";
}
