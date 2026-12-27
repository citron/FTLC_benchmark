// t039 — Formatage personnalisé C++23
// Catégorie: chaines | C++23: std::formatter, custom type, std::format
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
#include <charconv>
#include <format>
#include <iomanip>
#include <print>
#include <sstream>

struct Coord { int x, y; };
template <> struct std::formatter<Coord> {
  constexpr auto parse(auto& ctx) { return ctx.begin(); }
  auto format(const Coord& c, auto& ctx) const {
    return std::format_to(ctx.out(), "({:+04d},{:+04d})", c.x, c.y);
  }
};
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 15; ++i) {
    auto s = std::format("{}", Coord{i * 7 - 30, i * i % 41});
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
