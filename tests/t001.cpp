// t001 — Histogramme flat_map + LCG
// Catégorie: conteneurs | C++23: std::flat_map, contains, structured bindings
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
  std::flat_map<int, int> freq;
  std::uint64_t x = K;
  for (int i = 0; i < 4000; ++i) {
    x = x * 6364136223846793005ULL + 1442695040888963407ULL;
    freq[(x >> 33) % 97]++;
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& [key, count] : freq) {
    if (freq.contains(key)) h = fnv(h, key ^ (std::uint64_t(count) << 17));
  }
  h = fnv(h, freq.size());
  std::cout << "h=" << h << "\n";
}
