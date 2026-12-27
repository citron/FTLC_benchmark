// t045 — common_reference / type_identity
// Catégorie: concepts | C++23: std::type_identity_t, std::common_reference_t, std::remove_cvref_t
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

template <typename A, typename B>
using Common = std::common_reference_t<std::remove_cvref_t<A>, std::remove_cvref_t<B>>;
template <typename T>
std::type_identity_t<T> scale(T v, double k) { return T(v * k); }
int main() {
  static_assert(std::same_as<Common<int, double>, double>);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 40; ++i) {
    Common<int, double> c = double(i) / 3.0;
    h = fnv(h, std::bit_cast<std::uint64_t>(c));
    h = fnv(h, std::uint64_t(scale(i, 1.25)));
  }
  std::cout << "h=" << h << "\n";
}
