// t036 — CSV views::split + join_with
// Catégorie: chaines | C++23: views::split, views::join_with, views::transform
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
  std::string csv = "12,34,56;7,89,10;111,22,33;4,5,6";
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto row : csv | std::views::split(';')) {
    int acc = 0;
    for (auto field : row | std::views::split(',')) {
      int v = 0;
      for (char c : field) v = v * 10 + (c - '0');
      acc = acc * 31 + v;
    }
    h = fnv(h, std::uint64_t(acc));
  }
  auto joined = std::views::iota(1, 8)
    | std::views::transform([](int i) { return std::to_string(i); })
    | std::views::join_with(':');
  for (char c : joined) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
