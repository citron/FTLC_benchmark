// t059 — CRTP mixin variadique
// Catégorie: templates | C++23: CRTP, variadic mixins, static_assert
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

template <typename Derived>
struct Additive {
  constexpr double twice() const { return 2.0 * static_cast<const Derived&>(*this).value(); }
  constexpr double quadruple() const { return 4.0 * static_cast<const Derived&>(*this).value(); }
};
template <typename... Bases> struct Composed : Bases... {
  constexpr double value() const { return 12.5; }
};
struct M : Additive<M> { constexpr double value() const { return 12.5; } };
struct N : Composed<Additive<N>> {};
int main() {
  M m; N n;
  static_assert(sizeof(M) >= 1 && sizeof(N) >= 1);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 10; ++i)
    h = fnv(h, std::bit_cast<std::uint64_t>(m.twice() * i + n.quadruple()));
  std::cout << "h=" << h << "\n";
}
