// t057 — Récursion de lambda (self parameter C++23)
// Catégorie: templates | C++23: deducing self parameter, generic lambda, recursion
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

int main() {
  auto ack = [](auto&& self, int m, int n) -> int {
    if (m == 0) return n + 1;
    if (n == 0) return self(self, m - 1, 1);
    return self(self, m - 1, self(self, m, n - 1));
  };
  auto fib = [](auto&& self, int n) -> std::uint64_t {
    if (n < 2) return std::uint64_t(n);
    return self(self, n - 1) + self(self, n - 2);
  };
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 6; ++i) h = fnv(h, std::uint64_t(ack(ack, 2, i)));
  h = fnv(h, fib(fib, 25));
  std::cout << "h=" << h << "\n";
}
