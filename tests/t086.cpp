// t086 — compare_exchange CAS spinlock-free
// Catégorie: concurrence | C++23: std::atomic::compare_exchange_weak, fetch_add, jthread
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
  std::atomic<std::uint64_t> acc{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 4; ++t) {
      ts.emplace_back([&, t] {
        for (int i = 0; i < 2000; ++i) {
          std::uint64_t cur = acc.load(std::memory_order_relaxed);
          std::uint64_t nxt;
          do { nxt = cur + fnv(K, std::uint64_t(t * 2000 + i)); }
          while (!acc.compare_exchange_weak(cur, nxt, std::memory_order_acq_rel));
        }
      });
    }
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, acc.load()) << "\n";
}
