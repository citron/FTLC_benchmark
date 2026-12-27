// t095 — Types flottants étendus C++23
// Catégorie: numerique | C++23: std::float32_t, std::float64_t, <stdfloat>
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
  float f = 1.0f;
  double d = 1.0;
#ifdef __STDCPP_FLOAT32_T__
  std::float32_t f32 = std::float32_t(1.0);
#endif
#ifdef __STDCPP_FLOAT64_T__
  std::float64_t f64 = std::float64_t(1.0);
#endif
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 200; ++i) {
    f += 1.0f / float(i * i + 1);
    d += 1.0 / double(i * i + 1);
#ifdef __STDCPP_FLOAT32_T__
    f32 += std::float32_t(1.0f / std::float32_t(i * i + 1));
#endif
#ifdef __STDCPP_FLOAT64_T__
    f64 += std::float64_t(1.0 / std::float64_t(i * i + 1));
#endif
  }
#ifdef __STDCPP_FLOAT32_T__
  if (f32 <= std::float32_t(1.0)) return 1;
#endif
#ifdef __STDCPP_FLOAT64_T__
  if (f64 <= std::float64_t(1.0)) return 2;
#endif
#ifdef __STDCPP_FLOAT16_T__
  std::float16_t hf = std::float16_t(1.0);
  if (hf <= std::float16_t(0.0)) return 3;
#endif
#ifdef __STDCPP_FLOAT128_T__
  std::float128_t q = std::float128_t(1.0);
  auto qb = std::bit_cast<std::array<std::uint64_t, 2>>(q);
  if (qb[0] == 0 && qb[1] == 0) return 4;
#endif
  std::cout << "h=" << fnv(fnv(h, std::bit_cast<std::uint32_t>(f)),
                            std::bit_cast<std::uint64_t>(d)) << "\n";
}
