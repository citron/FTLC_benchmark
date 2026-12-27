// t061 — consteval + if consteval (C++23)
// Catégorie: constexpr | C++23: consteval, if consteval, immediate functions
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

consteval std::uint64_t ct_hash(std::uint64_t x) { return fnv(K, x); }
constexpr std::uint64_t dual(std::uint64_t x) {
  if consteval {
    return ct_hash(x);
  } else {
    std::uint64_t h = 0;
    for (int i = 0; i < 4; ++i) h = fnv(h, x + std::uint64_t(i));
    return h;
  }
}
static_assert(dual(7) == ct_hash(7));
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t i = 0; i < 50; ++i) h = fnv(h, dual(i));
  std::cout << "h=" << h << "\n";
}
