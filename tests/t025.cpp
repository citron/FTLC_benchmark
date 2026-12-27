// t025 — Nettoyage remove/unique/erase
// Catégorie: algorithmes | C++23: ranges::remove, ranges::unique, ranges::remove_if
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
  std::vector<int> v(600);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 25; e = int((x >> 32) % 29); }
  v.erase(std::ranges::remove(v, 0).begin(), v.end());
  std::ranges::sort(v);
  v.erase(std::ranges::unique(v).begin(), v.end());
  v.erase(std::ranges::remove_if(v, [](int n) { return n % 3 == 0; }).begin(), v.end());
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : v) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << fnv(h, v.size()) << "\n";
}
