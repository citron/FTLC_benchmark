// t034 — Allers-retours std::to_chars/from_chars
// Catégorie: chaines | C++23: std::to_chars, std::from_chars, chars_format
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
  std::uint64_t h = 0x811c9dc5ULL;
  char buf[64];
  for (int i = 1; i < 200; ++i) {
    double x = 1.0 / double(i) + double(i) * 0.125;
    auto [p, ec] = std::to_chars(buf, buf + sizeof(buf), x, std::chars_format::scientific, 12);
    double y = 0.0;
    auto [q, ec2] = std::from_chars(buf, p, y, std::chars_format::scientific);
    if (ec == std::errc{} && ec2 == std::errc{})
      h = fnv(h, std::bit_cast<std::uint64_t>(y));
  }
  std::cout << "h=" << h << "\n";
}
