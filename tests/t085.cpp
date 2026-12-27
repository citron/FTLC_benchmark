// t085 — scoped_lock sur table partagée
// Catégorie: concurrence | C++23: std::scoped_lock, std::mutex, std::jthread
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
  std::mutex m1, m2;
  std::array<std::flat_map<int, std::uint64_t>, 4> locals;
  std::array<std::vector<std::uint64_t>, 4> logs;
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 4; ++t) {
      ts.emplace_back([&, t] {
        for (int i = 0; i < 300; ++i) {
          std::scoped_lock lock(m1, m2);
          int k = (t * 300 + i) % 53;
          locals[t][k] = fnv(locals[t][k], std::uint64_t(i + t));
          logs[t].push_back(locals[t][k]);
        }
      });
    }
  }
  std::flat_map<int, std::uint64_t> tab;
  std::vector<std::uint64_t> log;
  for (int t = 0; t < 4; ++t) {
    for (const auto& [k, v] : locals[t]) tab[k] = v;
    log.insert(log.end(), logs[t].begin(), logs[t].end());
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& [k, v] : tab) h = fnv(h, std::uint64_t(k) ^ v);
  for (auto v : log) h = fnv(h, v >> 7);
  std::cout << "h=" << h << "\n";
}
