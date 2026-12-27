// t006 — Table de symboles expected + flat_map
// Catégorie: conteneurs | C++23: std::expected, std::flat_map, insert_or_assign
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

struct Sym { std::uint64_t val; int depth; };
std::expected<Sym, int> lookup(const std::flat_map<std::string, Sym>& tab, std::string_view k) {
  auto it = tab.find(std::string(k));
  if (it == tab.end()) return std::unexpected(-1);
  return it->second;
}
int main() {
  std::flat_map<std::string, Sym> tab;
  std::uint64_t x = K;
  for (int i = 0; i < 300; ++i) {
    x = x * 6364136223846793005ULL + 1;
    std::string key = "s" + std::to_string((x >> 24) % 60);
    tab.insert_or_assign(key, Sym{x, i % 9});
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 400; ++i) {
    x = x * 6364136223846793005ULL + 1;
    std::string key = "s" + std::to_string((x >> 24) % 80);
    auto r = lookup(tab, key);
    h = fnv(h, r ? (r->val ^ (std::uint64_t(r->depth) << 8)) : std::uint64_t(0xdead));
  }
  std::cout << "h=" << h << "\n";
}
