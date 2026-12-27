// t074 — Task<T> avec symmetric transfer
// Catégorie: coroutines | C++23: co_return, symmetric transfer, promise continuation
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

template <typename T>
struct Task {
  struct promise_type {
    T value{};
    std::coroutine_handle<> cont{};
    Task get_return_object() { return Task{handle_type::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    struct Final {
      std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept {
        return h.promise().cont ? h.promise().cont : std::noop_coroutine();
      }
      bool await_ready() noexcept { return false; }
      void await_resume() noexcept {}
    };
    Final final_suspend() noexcept { return {}; }
    void return_value(T v) { value = v; }
    void unhandled_exception() { std::terminate(); }
  };
  using handle_type = std::coroutine_handle<promise_type>;
  handle_type h;
  explicit Task(handle_type x) : h(x) {}
  Task(const Task&) = delete;
  ~Task() { if (h) h.destroy(); }
  T get() {
    h.resume();
    return h.promise().value;
  }
  auto operator co_await() {
    struct A {
      handle_type c;
      bool await_ready() const noexcept { return false; }
      void await_suspend(std::coroutine_handle<> caller) noexcept { c.promise().cont = caller; c.resume(); }
      T await_resume() const noexcept { return c.promise().value; }
    };
    return A{h};
  }
};
Task<int> leaf(int n) { co_return n * n + 1; }
Task<int> parent() {
  int a = co_await leaf(7);
  int b = co_await leaf(11);
  co_return a + b;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) h = fnv(h, std::uint64_t(parent().get() + i));
  std::cout << "h=" << h << "\n";
}
