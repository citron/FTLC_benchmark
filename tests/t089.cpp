// t089 — Algorithme parallèle std::execution::par
// Catégorie: concurrence | C++23: std::execution::par, ranges::iota, transform_reduce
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
#include <atomic>
#include <deque>
#include <flat_map>
#include <barrier>
#include <chrono>
#include <execution>
#include <future>
#include <latch>
#include <mutex>
#include <semaphore>
#include <stop_token>
#include <thread>

int main() {
  std::vector<std::uint64_t> v(100000);
  std::iota(v.begin(), v.end(), 1);
  std::atomic<std::uint64_t> sum{0};
  std::for_each(std::execution::par, v.begin(), v.end(), [&](std::uint64_t x) {
    sum.fetch_add((x * 2654435761ULL) >> 32, std::memory_order_relaxed);
  });
  std::uint64_t seq = 0;
  for (std::uint64_t x : v) seq += (x * 2654435761ULL) >> 32;
  std::cout << "par_ok=" << (sum.load() == seq) << " h=" << fnv(0x811c9dc5ULL, seq) << "\n";
}
