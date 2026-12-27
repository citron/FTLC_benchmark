// t033 — resize_and_overwrite C++23
// Catégorie: chaines | C++23: std::string::resize_and_overwrite, charconv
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
  std::string s;
  for (int i = 0; i < 50; ++i) {
    s.resize_and_overwrite(64, [i](char* p, std::size_t n) {
      auto [ptr, ec] = std::to_chars(p, p + n, i * 1000003LL);
      return std::size_t(ptr - p);
    });
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : s) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << fnv(h, s.size()) << "\n";
}
