// t087 — std::async map-reduce par blocs
// Catégorie: concurrence | C++23: std::async, std::future, std::launch::async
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

std::uint64_t block(int id, int n) {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < n; ++i) h = fnv(h, std::uint64_t(id * 100000 + i));
  return h;
}
int main() {
  std::vector<std::future<std::uint64_t>> futs;
  for (int t = 0; t < 6; ++t) futs.push_back(std::async(std::launch::async, block, t, 5000));
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto& f : futs) h = fnv(h, f.get());
  std::cout << "h=" << h << "\n";
}
