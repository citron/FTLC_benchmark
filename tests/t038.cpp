// t038 — std::string_view + views::join
// Catégorie: chaines | C++23: std::string_view, views::join, views::transform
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
  std::vector<std::string_view> words{"alpha", "beta", "gamma", "delta", "eps"};
  auto joined = words | std::views::transform([](std::string_view w) {
                    return w | std::views::transform([](char c) { return char(c - 32); });
                  }) | std::views::join;
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : joined) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
