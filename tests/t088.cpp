// t088 — std::stop_token annulation coopérative
// Catégorie: concurrence | C++23: std::stop_source, std::stop_token, jthread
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
  std::stop_source src;
  std::atomic<bool> done{false};
  std::uint64_t result = 0;
  std::jthread worker([tok = src.get_token(), &done, &result] {
    std::uint64_t h = 0x811c9dc5ULL;
    for (int i = 0; i < 1000 && !tok.stop_requested(); ++i) h = fnv(h, std::uint64_t(i));
    result = h;
    done.store(true, std::memory_order_release);
  });
  while (!done.load(std::memory_order_acquire)) std::this_thread::yield();
  src.request_stop();
  worker.join();
  std::cout << "h=" << fnv(result, src.stop_possible()) << "\n";
}
