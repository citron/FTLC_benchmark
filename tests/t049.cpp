// t049 — Subsumption de concepts (surcharge)
// Catégorie: concepts | C++23: concept subsumption, constrained overloads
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
#include <type_traits>

template <typename T> concept Num = std::integral<T> || std::floating_point<T>;
template <typename T> concept FloatNum = Num<T> && std::floating_point<T>;
constexpr int classify(Num auto) { return 1; }
constexpr int classify(FloatNum auto) { return 2; }
constexpr int classify(std::integral auto) { return 3; }
int main() {
  static_assert(classify(1) == 3);
  static_assert(classify(1.5) == 2);
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, classify(42) + classify(3.14f) + classify(2.0));
  std::cout << "h=" << h << "\n";
}
