// t064 — Vecteur transient constexpr
// Catégorie: constexpr | C++23: constexpr std::vector, transient allocation, constexpr fold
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

constexpr std::uint64_t compute() {
  std::vector<std::uint64_t> v;
  for (std::uint64_t i = 0; i < 40; ++i) v.push_back(fnv(K, i));
  std::uint64_t h = 0;
  for (auto x : v) h = fnv(h, x);
  return h;
}
static_assert(compute() != 0);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 6; ++i) h = fnv(h, compute() ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
