// t063 — std::string constexpr + parseur
// Catégorie: constexpr | C++23: constexpr std::string, constexpr parse, static_assert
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

constexpr std::uint64_t parse_dec(std::string_view s) {
  std::uint64_t v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return 0;
    v = v * 10 + std::uint64_t(c - '0');
  }
  return v;
}
constexpr std::string itoa(int n) {
  std::string s;
  do { s.push_back(char('0' + n % 10)); n /= 10; } while (n > 0);
  std::ranges::reverse(s);
  return s;
}
static_assert(itoa(12345) == "12345");
static_assert(parse_dec("12345") == 12345);
int main() {
  std::string text;
  for (int i = 0; i < 20; ++i) text += itoa(i * 37 + 5) + ",";
  std::uint64_t h = 0x811c9dc5ULL;
  std::string_view sv(text);
  std::size_t pos = 0;
  while (pos < sv.size()) {
    auto comma = sv.find(',', pos);
    auto tok = sv.substr(pos, comma == std::string_view::npos ? comma : comma - pos);
    h = fnv(h, parse_dec(tok));
    if (comma == std::string_view::npos) break;
    pos = comma + 1;
  }
  std::cout << "h=" << h << "\n";
}
