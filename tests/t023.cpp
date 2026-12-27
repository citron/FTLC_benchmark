// t023 — Opérations ensemblistes ranges
// Catégorie: algorithmes | C++23: ranges::set_intersection, set_difference, set_union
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
#include <numeric>
#include <set>

int main() {
  std::vector<int> a(200), b(200);
  std::uint64_t x = K;
  for (int& e : a) { x = x * 6364136223846793005ULL + 21; e = int((x >> 32) % 300); }
  for (int& e : b) { x = x * 6364136223846793005ULL + 23; e = int((x >> 32) % 300); }
  std::ranges::sort(a); a.erase(std::ranges::unique(a).begin(), a.end());
  std::ranges::sort(b); b.erase(std::ranges::unique(b).begin(), b.end());
  std::vector<int> i, d, u;
  std::ranges::set_intersection(a, b, std::back_inserter(i));
  std::ranges::set_difference(a, b, std::back_inserter(d));
  std::ranges::set_union(a, b, std::back_inserter(u));
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : i) h = fnv(h, e);
  for (int e : d) h = fnv(h, e ^ 0x111);
  for (int e : u) h = fnv(h, e ^ 0x222);
  std::cout << "h=" << h << "\n";
}
