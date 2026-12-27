// t040 — istringstream + std::format_to_n
// Catégorie: chaines | C++23: std::format_to_n, std::ostringstream, std::string_view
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
  char buf[128];
  std::ostringstream os;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 40; ++i) {
    auto [ptr, n] = std::format_to_n(buf, sizeof(buf) - 1, "{:.5e}", double(i) * 1.234567);
    *ptr = '\0';
    os << std::string_view(buf, std::size_t(n)) << ';';
  }
  for (char c : os.str()) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
