// t081 — std::jthread + réduction atomique
// Catégorie: concurrence | C++23: std::jthread, std::atomic, deterministic reduction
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
  constexpr int NT = 4;
  std::array<std::atomic<std::uint64_t>, NT> partials;
  for (auto& p : partials) p.store(0, std::memory_order_relaxed);
  std::vector<std::jthread> ts;
  for (int t = 0; t < NT; ++t) {
    ts.emplace_back([&partials, t] {
      std::uint64_t h = 0x811c9dc5ULL;
      for (int i = 0; i < 10000; ++i) h = fnv(h, std::uint64_t(t * 100000 + i));
      partials[t].store(h, std::memory_order_release);
    });
  }
  ts.clear();
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto& p : partials) h = fnv(h, p.load(std::memory_order_acquire));
  std::cout << "h=" << h << "\n";
}
