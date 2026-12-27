// t076 — Générateur de nombres premiers
// Catégorie: coroutines | C++23: co_yield, coroutine + ranges::fold_left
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
    friend bool operator==(const Iter& i, std::default_sentinel_t) { return !i.h || i.h.done(); }
    friend bool operator==(std::default_sentinel_t, const Iter& i) { return !i.h || i.h.done(); }
    Iter& operator++() { h.resume(); return *this; }
    Iter operator++(int) { auto old = *this; h.resume(); return old; }
    T operator*() const { return h.promise().value; }
  };
  Iter begin() { h.resume(); return {h}; }
  std::default_sentinel_t end() { return {}; }
};
Gen<int> primes_upto(int n) {
  for (int p = 2; p <= n; ++p) {
    bool ok = true;
    for (int d = 2; d * d <= p; ++d) if (p % d == 0) { ok = false; break; }
    if (ok) co_yield p;
  }
}
int main() {
  auto g = primes_upto(1000);
  auto view = std::ranges::subrange(g.begin(), g.end());
  std::uint64_t h = std::ranges::fold_left(view, 0x811c9dc5ULL, fnv);
  std::cout << "h=" << h << "\n";
}
