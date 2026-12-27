// t073 — Co_await récursif sur sous-générateur
// Catégorie: coroutines | C++23: co_await, recursive coroutine, await_suspend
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
struct Gen {
  struct promise_type {
    T value{};
    Gen get_return_object() { return Gen{handle_type::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T v) noexcept { value = v; return {}; }
    void return_void() noexcept {}
    void unhandled_exception() { std::terminate(); }
  };
  using handle_type = std::coroutine_handle<promise_type>;
  handle_type h;
  explicit Gen(handle_type x) : h(x) {}
  Gen(const Gen&) = delete;
  Gen(Gen&& o) noexcept : h(o.h) { o.h = {}; }
  ~Gen() { if (h) h.destroy(); }
  struct Iter {
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    handle_type h;
    bool operator!=(std::default_sentinel_t) const { return h && !h.done(); }
    Iter& operator++() { h.resume(); return *this; }
    Iter operator++(int) { auto old = *this; h.resume(); return old; }
    T operator*() const { return h.promise().value; }
  };
  Iter begin() { h.resume(); return {h}; }
  std::default_sentinel_t end() { return {}; }
  auto operator co_await() {
    struct Awaiter {
      handle_type child;
      bool await_ready() const noexcept { return false; }
      void await_suspend(std::coroutine_handle<>) const noexcept { child.resume(); }
      T await_resume() const noexcept { return child.promise().value; }
    };
    return Awaiter{h};
  }
};
Gen<int> walk(int n) {
  if (n <= 1) { co_yield n; co_return; }
  auto a = walk(n / 2);
  auto b = walk(n - n / 2);
  co_yield co_await a;
  co_yield co_await b;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : walk(97)) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
