// t046 — Concepts variadiques all_same/unique
// Catégorie: concepts | C++23: fold expressions, concepts, static_assert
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

template <typename T, typename... Ts>
concept AllSame = (std::same_as<T, Ts> && ...);
template <typename T, typename... Ts>
concept AppearsOnce = ((std::same_as<T, Ts> ? 1 : 0) + ...) == 1;
template <typename... Ts>
concept AllIntegral = (std::integral<Ts> && ...);
template <AllIntegral... Ts>
constexpr std::uint64_t pack_hash(Ts... xs) { return (fnv(0x811c9dc5ULL, std::uint64_t(xs)) + ...); }
int main() {
  static_assert(AllSame<int, int, int>);
  static_assert(!AllSame<int, long>);
  static_assert(AppearsOnce<char, char, int, double>);
  static_assert(AllIntegral<int, short, std::uint64_t>);
  std::cout << "h=" << pack_hash(1, 2, 3, 4, 5, 6, 7) << "\n";
}
