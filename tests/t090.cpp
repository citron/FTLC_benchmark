// t090 — binary_semaphore ping-pong
// Catégorie: concurrence | C++23: std::binary_semaphore, jthread, handshake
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
  std::binary_semaphore a_to_b(1), b_to_a(0);
  std::array<std::uint64_t, 1000> seq1{}, seq2{};
  std::jthread t1([&] {
    for (int i = 0; i < 1000; ++i) {
      a_to_b.acquire();
      seq1[i] = fnv(K, std::uint64_t(i * 2 + 1));
      b_to_a.release();
    }
  });
  std::jthread t2([&] {
    for (int i = 0; i < 1000; ++i) {
      b_to_a.acquire();
      seq2[i] = fnv(K, std::uint64_t(i * 3 + 1));
      a_to_b.release();
    }
  });
  t1.join(); t2.join();
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 1000; ++i) { h = fnv(h, seq1[i]); h = fnv(h, seq2[i]); }
  std::cout << "h=" << h << "\n";
}
