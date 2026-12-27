// t043 — Traits de types C++20/23 en static_assert
// Catégorie: concepts | C++23: std::same_as, derived_from, invocable, convertible_to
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

struct Base { virtual ~Base() = default; virtual int f() const = 0; };
struct Derived : Base { int f() const override { return 7; } };
static_assert(std::derived_from<Derived, Base>);
static_assert(std::invocable<decltype(&Derived::f), const Derived&>);
static_assert(std::convertible_to<Derived*, Base*>);
static_assert(std::same_as<std::remove_cvref_t<const int&>, int>);
int main() {
  Derived d; Base& b = d;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) h = fnv(h, std::uint64_t(b.f() + i));
  std::cout << "h=" << h << "\n";
}
