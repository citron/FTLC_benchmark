// t077 — Promise avec co_await personnalisé
// Catégorie: coroutines | C++23: custom awaitable, await_suspend, co_return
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

struct Ready {
  int v;
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) const noexcept {}
  int await_resume() const noexcept { return v; }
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
Task<std::uint64_t> kernel(int n) {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < n; ++i) h = fnv(h, std::uint64_t(co_await Ready{i * 13}));
  co_return h;
}
int main() {
  std::cout << "h=" << kernel(100).get() << "\n";
}
