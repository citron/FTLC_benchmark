// t067 — Noyau numérique dual if consteval
// Catégorie: constexpr | C++23: if consteval, consteval, runtime/compile-time parity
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

consteval double ct_poly(double x) {
  double r = 0.0;
  for (int i = 6; i >= 0; --i) r = r * x + double(i + 1);
  return r;
}
constexpr double poly(double x) {
  if consteval { return ct_poly(x); }
  double r = 0.0;
  for (int i = 6; i >= 0; --i) r = r * x + double(i + 1);
  return r;
}
static_assert(poly(1.5) == ct_poly(1.5));
int main() {
  double s = 0.0;
  for (int i = 0; i < 200; ++i) s += poly(double(i) / 100.0);
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(s)) << "\n";
}
