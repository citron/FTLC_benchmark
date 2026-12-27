// t008 — Chaîne std::optional and_then/transform
// Catégorie: conteneurs | C++23: std::optional, and_then, transform, value_or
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

std::optional<std::uint64_t> safe_div(std::uint64_t a, std::uint64_t b) {
  if (b == 0) return std::nullopt;
  return a / b;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  std::uint64_t x = K;
  for (int i = 1; i < 600; ++i) {
    x = x * 6364136223846793005ULL + 3;
    auto v = std::optional<std::uint64_t>(x)
      .and_then([i](std::uint64_t a) { return safe_div(a, std::uint64_t(i % 17)); })
      .transform([](std::uint64_t a) { return std::uint64_t((a ^ (a >> 13)) * 0x9e37ULL); })
      .or_else([] { return std::optional<std::uint64_t>(42); })
      .value_or(42);
    h = fnv(h, v);
  }
  std::cout << "h=" << h << "\n";
}
