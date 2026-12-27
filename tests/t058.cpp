// t058 — Alias templates + SFINAE-free concepts
// Catégorie: templates | C++23: alias templates, dependent types, type traits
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

template <typename T> using Vec = std::vector<T>;
template <typename T> using Ptr = std::add_pointer_t<std::remove_cv_t<T>>;
template <typename C> using Elem = std::ranges::range_value_t<C>;
template <std::ranges::range R> requires std::integral<Elem<R>>
constexpr std::uint64_t checksum(const R& r) {
  std::uint64_t h = 0;
  for (Elem<R> e : r) h = fnv(h, std::uint64_t(e));
  return h;
}
int main() {
  Vec<int> v{1, 2, 3, 4, 5};
  Ptr<const int> p = v.data();
  std::cout << "h=" << fnv(checksum(v), std::uint64_t(*p)) << "\n";
}
