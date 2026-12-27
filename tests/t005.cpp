// t005 — Parseur std::expected monadique
// Catégorie: conteneurs | C++23: std::expected, and_then, transform, or_else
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
#include <expected>
#include <flat_map>
#include <flat_set>
#include <map>
#include <mdspan>
#include <memory>
#include <optional>
#include <set>
#include <variant>

enum class Err { empty, bad_char, overflow };
std::expected<std::uint64_t, Err> parse_hex(std::string_view s) {
  if (s.empty()) return std::unexpected(Err::empty);
  std::uint64_t v = 0;
  for (char c : s) {
    unsigned d;
    if (c >= '0' && c <= '9') d = unsigned(c - '0');
    else if (c >= 'a' && c <= 'f') d = unsigned(c - 'a' + 10);
    else if (c >= 'A' && c <= 'F') d = unsigned(c - 'A' + 10);
    else return std::unexpected(Err::bad_char);
    if (v > (UINT64_MAX - d) / 16) return std::unexpected(Err::overflow);
    v = v * 16 + d;
  }
  return v;
}
int main() {
  std::vector<std::string_view> toks{"1a2f", "deadbeef", "", "zz", "ffffffffffffffff"};
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto t : toks) {
    auto r = parse_hex(t).and_then([](std::uint64_t v) -> std::expected<std::uint64_t, Err> {
      return v % 3 == 0 ? std::expected<std::uint64_t, Err>(v) : std::unexpected(Err::overflow);
    }).transform([](std::uint64_t v) { return v ^ K; }).or_else([](Err e) -> std::expected<std::uint64_t, Err> {
      return std::uint64_t(e) * 7919ULL;
    });
    h = fnv(h, r.value());
  }
  std::cout << "h=" << h << "\n";
}
