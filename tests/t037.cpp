// t037 — format_string compilé + escape
// Catégorie: chaines | C++23: std::format_string, std::vformat, :?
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
  auto fmt = std::format_string<int, std::string_view>("n={:04d} s={:?}");
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) {
    auto s = std::format(fmt, int(i), std::string_view("a\tb\"c"));
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
