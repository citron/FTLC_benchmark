// t092 — byteswap C++23 + hash endian-safe
// Catégorie: numerique | C++23: std::byteswap, rotl, C++23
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

std::uint64_t wide_hash(std::uint64_t x) {
  x = std::byteswap(x);
  x ^= std::rotl(x, 27) ^ std::rotr(x, 17);
  return x * 0x9e3779b97f4a7c15ULL;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 300; ++i) h = fnv(h, wide_hash(K ^ std::uint64_t(i)));
  std::uint16_t s = std::byteswap(std::uint16_t{0x1234});
  std::cout << "h=" << fnv(h, s) << "\n";
}
