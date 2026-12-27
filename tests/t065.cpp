// t065 — Mémoïsation consteval par template
// Catégorie: constexpr | C++23: consteval, template memoization, static_assert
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

template <std::size_t N>
consteval std::uint64_t fib() {
  if constexpr (N < 2) return N;
  else return fib<N - 1>() + fib<N - 2>();
}
static_assert(fib<20>() == 6765);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, fib<15>()); h = fnv(h, fib<20>()); h = fnv(h, fib<25>());
  std::cout << "h=" << h << "\n";
}
