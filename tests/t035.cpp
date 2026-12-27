// t035 — ranges::to<std::string> depuis vues
// Catégorie: chaines | C++23: ranges::to<std::string>, views::transform, views::filter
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

int main() {
  auto text = std::views::iota(32, 127)
    | std::views::filter([](int c) { return (c % 3) != 0; })
    | std::views::transform([](int c) { return char(c); })
    | std::ranges::to<std::string>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : text) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
