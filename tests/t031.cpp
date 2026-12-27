// t031 — std::format largeur/précision/alignement
// Catégorie: chaines | C++23: std::format, format specs, formatted_size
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
  for (int i = 0; i < 30; ++i) {
    s += std::format("{:>6}|{:<6}|{:^6}|{:#08x}|{:.4f}\n",
                     i, i * i, i * 3, unsigned(i * 7919), 1.0 / (i + 1));
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : s) h = fnv(h, std::uint8_t(c));
  h = fnv(h, std::formatted_size("{:>10}", 42));
  std::cout << "h=" << h << "\n";
}
