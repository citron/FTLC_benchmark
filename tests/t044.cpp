// t044 — Dispatch conceptuel type_list
// Catégorie: concepts | C++23: concepts, if constexpr, type list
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

template <typename... Ts> struct type_list {};
template <typename T, typename List> struct contains_type;
template <typename T, typename... Ts>
struct contains_type<T, type_list<Ts...>> : std::bool_constant<(std::same_as<T, Ts> || ...)> {};
template <typename T> constexpr int rank() {
  if constexpr (std::same_as<T, char>) return 1;
  else if constexpr (std::same_as<T, short>) return 2;
  else if constexpr (std::same_as<T, int>) return 4;
  else if constexpr (std::same_as<T, std::int64_t>) return 8;
  else return 0;
}
int main() {
  using L = type_list<int, double, char>;
  static_assert(contains_type<int, L>::value);
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, rank<char>() + rank<short>() + rank<int>() + rank<std::int64_t>());
  h = fnv(h, contains_type<double, L>::value + 10 * contains_type<float, L>::value);
  std::cout << "h=" << h << "\n";
}
