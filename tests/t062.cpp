// t062 — Tri constexpr + recherche binaire
// Catégorie: constexpr | C++23: constexpr std::array, constexpr sort, static_assert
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

constexpr auto make_sorted() {
  std::array<int, 32> a{};
  std::uint64_t x = K;
  for (auto& e : a) { x = x * 6364136223846793005ULL + 41; e = int((x >> 32) % 1000); }
  for (std::size_t i = 1; i < a.size(); ++i) {
    int v = a[i]; std::size_t j = i;
    while (j > 0 && a[j - 1] > v) { a[j] = a[j - 1]; --j; }
    a[j] = v;
  }
  return a;
}
constexpr auto SORTED = make_sorted();
static_assert(std::is_sorted(SORTED.begin(), SORTED.end()));
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int q = 0; q < 1000; q += 17) {
    auto it = std::lower_bound(SORTED.begin(), SORTED.end(), q);
    h = fnv(h, std::uint64_t(it - SORTED.begin()) ^ std::uint64_t(q));
  }
  std::cout << "h=" << h << "\n";
}
