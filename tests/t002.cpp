// t002 — Crible flat_set + intersects
// Catégorie: conteneurs | C++23: std::flat_set, ranges::contains, set algorithms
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

int main() {
  std::flat_set<int> primes;
  for (int n = 2; n < 1200; ++n) {
    bool ok = true;
    for (int d = 2; d * d <= n; ++d) if (n % d == 0) { ok = false; break; }
    if (ok) primes.insert(n);
  }
  std::flat_set<int> odd;
  for (int n = 3; n < 1200; n += 2) odd.insert(n);
  std::vector<int> common;
  std::ranges::set_intersection(primes, odd, std::back_inserter(common));
  std::uint64_t h = 0x811c9dc5ULL;
  for (int p : common) h = fnv(h, p);
  for (int n = 1000; n < 1200; ++n)
    if (std::ranges::contains(primes, n)) h = fnv(h, n << 3);
  std::cout << "h=" << h << "\n";
}
