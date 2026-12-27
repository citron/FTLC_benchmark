// t054 — NTTP structuré + tableau constexpr
// Catégorie: templates | C++23: class-type NTTP, std::array, constexpr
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
#include <concepts>

struct Spec { int n; int k; int seed; };
template <Spec S>
struct Sequence {
  std::array<std::uint64_t, S.n> data{};
  constexpr Sequence() {
    std::uint64_t x = std::uint64_t(S.seed);
    for (auto& e : data) { x = x * 6364136223846793005ULL + S.k; e = x >> 32; }
  }
};
constexpr Sequence<Spec{32, 17, 12345}> seq{};
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t v : seq.data) h = fnv(h, v);
  std::cout << "h=" << h << "\n";
}
