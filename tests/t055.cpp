// t055 — Template-template + constexpr if
// Catégorie: templates | C++23: template template parameter, if constexpr, containers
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

template <std::ranges::range R>
constexpr std::uint64_t sum_container(const R& c) {
  std::uint64_t h = 0;
  if constexpr (requires { c.size(); }) h = std::uint64_t(c.size()) * 131;
  for (const auto& e : c) h = fnv(h, std::uint64_t(e));
  return h;
}
int main() {
  std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6};
  std::array<int, 5> a{7, 1, 8, 2, 8};
  std::cout << "h=" << fnv(sum_container(v), sum_container(a)) << "\n";
}
