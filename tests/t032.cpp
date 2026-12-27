// t032 — std::println multi-types
// Catégorie: chaines | C++23: std::println, std::format_string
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

template <typename... Ts>
void emit(std::format_string<Ts...> fmt, Ts&&... args) {
  std::println(fmt, std::forward<Ts>(args)...);
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 12; ++i) {
    auto v = fnv(K, std::uint64_t(i));
    emit("row={:03d} val={:x} ratio={:.3f}", i, v, double(i) / 11.0);
    h = fnv(h, v);
  }
  std::cout << "h=" << h << "\n";
}
