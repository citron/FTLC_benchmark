// t097 — Arithmétique vérifiée cmp_less/greater
// Catégorie: numerique | C++23: std::cmp_less, std::cmp_greater, std::in_range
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

template <std::integral A, std::integral B>
bool checked_add(A a, B b, std::int64_t& out) {
  if (!std::in_range<std::int64_t>(a) || !std::in_range<std::int64_t>(b)) return false;
  std::int64_t x = std::int64_t(a), y = std::int64_t(b);
  if (y > 0 && std::cmp_greater(x, INT64_MAX - y)) return false;
  if (y < 0 && std::cmp_less(x, INT64_MIN - y)) return false;
  out = x + y;
  return true;
}
int main() {
  std::int64_t acc = 0;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = -100; i < 100; ++i) {
    std::int64_t r = 0;
    if (checked_add(i * 1000000LL, std::uint32_t(i + 200), r)) h = fnv(h, std::uint64_t(r));
    acc += r;
  }
  std::cout << "h=" << fnv(h, std::uint64_t(acc)) << "\n";
}
