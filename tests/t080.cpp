// t080 — Coroutine + co_await + co_return booléen
// Catégorie: coroutines | C++23: co_await, co_return, suspend_never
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
#include <coroutine>
#include <memory>

struct ReadyVal {
  int v;
  bool await_ready() noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() noexcept { return v; }
};
template <typename T>
struct Task {
  struct promise_type {
    T value{};
    Task get_return_object() { return Task{handle_type::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(T v) { value = v; }
    void unhandled_exception() { std::terminate(); }
  };
  using handle_type = std::coroutine_handle<promise_type>;
  handle_type h;
  explicit Task(handle_type x) : h(x) {}
  Task(const Task&) = delete;
  Task(Task&& o) noexcept : h(o.h) { o.h = {}; }
  ~Task() { if (h) h.destroy(); }
  T get() const { return h.promise().value; }
};
Task<std::uint64_t> collatz(int n) {
  int steps = 0;
  while (n != 1) { n = (n % 2) ? 3 * n + 1 : n / 2; ++steps; }
  co_return fnv(std::uint64_t(co_await ReadyVal{steps}), std::uint64_t(n));
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i <= 60; ++i) h = fnv(h, collatz(i).get());
  std::cout << "h=" << h << "\n";
}
