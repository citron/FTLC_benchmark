// t047 — std::is_scoped_enum + std::to_underlying
// Catégorie: concepts | C++23: std::is_scoped_enum, std::to_underlying, C++23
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

enum class Color : unsigned char { red = 3, green = 7, blue = 11 };
enum Legacy { A = 1, B = 2 };
static_assert(std::is_scoped_enum_v<Color>);
static_assert(!std::is_scoped_enum_v<Legacy>);
int main() {
  std::array<Color, 4> cs{Color::red, Color::green, Color::blue, Color::red};
  std::uint64_t h = 0x811c9dc5ULL;
  for (Color c : cs) {
    auto u = std::to_underlying(c);
    static_assert(std::same_as<decltype(u), unsigned char>);
    h = fnv(h, u);
  }
  std::cout << "h=" << h << "\n";
}
