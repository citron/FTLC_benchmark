// t070 — std::format compile-time en consteval
// Catégorie: constexpr | C++23: consteval, std::formatted_size, std::format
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
#include <array>
#include <format>
#include <numeric>
#include <string>
#include <vector>

consteval bool check_fmt() { return std::is_constructible_v<std::format_string<int, int>, const char(&)[12]>; }
static_assert(check_fmt());
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 30; ++i) {
    auto s = std::format("{:#x}:{:05d}", i, i * 7);
    h = fnv(h, std::formatted_size("{:#x}:{:05d}", i, i * 7));
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
