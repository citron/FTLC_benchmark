// t071 — Generator<T> co_yield + suspend_always
// Catégorie: coroutines | C++23: co_yield, coroutine promise, std::suspend_always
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
struct Generator {
  struct promise_type {
    T value{};
    Generator get_return_object() { return Generator{handle_type::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T v) noexcept { value = v; return {}; }
    void return_void() noexcept {}
    void unhandled_exception() { std::terminate(); }
  };
  using handle_type = std::coroutine_handle<promise_type>;
  handle_type h;
  explicit Generator(handle_type x) : h(x) {}
  Generator(const Generator&) = delete;
  Generator(Generator&& o) noexcept : h(o.h) { o.h = {}; }
  ~Generator() { if (h) h.destroy(); }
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
};
Generator<std::uint64_t> lcg(int n) {
  std::uint64_t x = K;
  for (int i = 0; i < n; ++i) {
    x = x * 6364136223846793005ULL + 1;
    co_yield x >> 32;
  }
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t v : lcg(200)) h = fnv(h, v);
  std::cout << "h=" << h << "\n";
}
