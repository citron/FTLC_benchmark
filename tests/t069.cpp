// t069 — constinit + constant initialization
// Catégorie: constexpr | C++23: constinit, constexpr, compile-time globals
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

constexpr std::uint64_t table_entry(int i) { return fnv(K, std::uint64_t(i * i + 3)); }
constexpr std::array<std::uint64_t, 16> make_table() {
  std::array<std::uint64_t, 16> t{};
  for (int i = 0; i < 16; ++i) t[i] = table_entry(i);
  return t;
}
constinit std::array<std::uint64_t, 16> TABLE = make_table();
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 200; ++i) h = fnv(h, TABLE[i % 16] ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
