// t041 — Concepts contraints + surcharges
// Catégorie: concepts | C++23: concept, requires, std::integral, std::ranges::range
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

template <typename T>
concept SmallInt = std::integral<T> && sizeof(T) <= 4;
template <typename R>
concept IntRange = std::ranges::range<R> && std::integral<std::ranges::range_value_t<R>>;

template <SmallInt T> constexpr std::uint64_t hash_one(T v) { return std::uint64_t(v) * 3 + 1; }
template <std::integral T> constexpr std::uint64_t hash_one(T v) { return std::uint64_t(v) * 7 + 2; }
template <IntRange R> constexpr std::uint64_t hash_all(const R& r) {
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto&& v : r) h = fnv(h, hash_one(v));
  return h;
}
int main() {
  std::array<int, 8> a{1, 2, 3, 4, 5, 6, 7, 8};
  std::array<std::int64_t, 5> b{10, 20, 30, 40, 50};
  std::cout << "h=" << fnv(hash_all(a), hash_all(b)) << "\n";
}
