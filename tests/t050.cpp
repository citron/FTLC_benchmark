// t050 — Métaprogrammation integral_constant fold
// Catégorie: concepts | C++23: std::integral_constant, static_assert, compile-time fold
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
#include <concepts>
#include <type_traits>

template <std::size_t N>
struct Fact : std::integral_constant<std::uint64_t, N * Fact<N - 1>::value> {};
template <> struct Fact<0> : std::integral_constant<std::uint64_t, 1> {};
template <std::size_t... Is>
constexpr std::uint64_t sum_facts(std::index_sequence<Is...>) {
  return (std::uint64_t{0} + ... + Fact<Is>::value);
}
static_assert(Fact<10>::value == 3628800ULL);
int main() {
  constexpr auto s = sum_facts(std::make_index_sequence<12>{});
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) h = fnv(h, s ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
