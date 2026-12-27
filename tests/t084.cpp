// t084 — counting_semaphore producteur/consommateur
// Catégorie: concurrence | C++23: std::counting_semaphore, std::mutex, jthread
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
  std::counting_semaphore<256> slots(0);
  std::mutex mx;
  std::deque<int> q;
  std::uint64_t consumed = 0;
  std::jthread producer([&] {
    for (int i = 0; i < 200; ++i) {
      { std::lock_guard g(mx); q.push_back(i * 37 % 101); }
      slots.release();
    }
  });
  std::jthread consumer([&] {
    for (int i = 0; i < 200; ++i) {
      slots.acquire();
      int v;
      { std::lock_guard g(mx); v = q.front(); q.pop_front(); }
      consumed = fnv(consumed, std::uint64_t(v));
    }
  });
  producer.join(); consumer.join();
  std::cout << "h=" << consumed << "\n";
}
