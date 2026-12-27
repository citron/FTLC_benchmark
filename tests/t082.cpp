// t082 — std::latch synchronisation
// Catégorie: concurrence | C++23: std::latch, std::jthread, arrive_and_wait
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
  std::latch done(NT);
  std::array<std::uint64_t, NT> res{};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < NT; ++t) {
      ts.emplace_back([&, t] {
        std::uint64_t h = 0;
        for (int i = 0; i < 5000; ++i) h = fnv(h, std::uint64_t(i + t * 1000));
        res[t] = h;
        done.count_down();
      });
    }
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto v : res) h = fnv(h, v);
  std::cout << "h=" << h << " done=" << (done.try_wait()) << "\n";
}
