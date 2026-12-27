// t042 — requires expressions composées + noexcept
// Catégorie: concepts | C++23: requires expression, compound requirement, noexcept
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
concept AddableNoexcept = requires(T a, T b) {
  { a + b } noexcept -> std::same_as<T>;
  { a += b } -> std::same_as<T&>;
};
template <typename T> requires AddableNoexcept<T>
T fold_add(std::initializer_list<T> xs) { T s{}; for (T x : xs) s += x; return s; }
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::uint64_t(fold_add<int>({1,2,3,4,5})));
  h = fnv(h, std::uint64_t(fold_add<double>({1.5,2.5,3.5})));
  std::cout << "h=" << h << " c=" << AddableNoexcept<int> << AddableNoexcept<std::string> << "\n";
}
