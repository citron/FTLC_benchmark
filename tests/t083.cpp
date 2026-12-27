// t083 — std::barrier avec completion function
// Catégorie: concurrence | C++23: std::barrier, completion, jthread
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
  constexpr int NT = 3;
  std::atomic<std::uint64_t> rounds{0};
  std::array<std::uint64_t, NT> acc{};
  std::barrier sync(NT, [&] { rounds.fetch_add(1, std::memory_order_relaxed); });
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < NT; ++t) {
      ts.emplace_back([&, t] {
        for (int r = 0; r < 4; ++r) {
          acc[t] = fnv(acc[t], std::uint64_t(t * 31 + r));
          sync.arrive_and_wait();
        }
      });
    }
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto v : acc) h = fnv(h, v);
  std::cout << "h=" << fnv(h, rounds.load()) << "\n";
}
