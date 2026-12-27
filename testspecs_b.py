"""Spécifications des tests C++23 t051..t100."""

SPECS_B = [
 # ---------------- Templates & lambdas ----------------
 dict(id=51, category="templates", title="Lambda générique + fold sur packs",
      features=["template lambda", "variadic fold", "auto params"],
      code=r"""
int main() {
  auto combine = [](auto init, auto... xs) {
    return (init + ... + xs);
  };
  auto min_all = [](auto first, auto... xs) {
    return std::ranges::min({first, xs...});
  };
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i <= 20; ++i)
    h = fnv(h, std::uint64_t(combine(i, i * 2, i * 3, i * 4, i * 5)));
  h = fnv(h, std::uint64_t(min_all(9, 4, 7, 2, 11, 3)));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=52, category="templates", title="Function templates abrégées auto",
      features=["abbreviated function templates", "concepts", "auto parameter"],
      code=r"""
template <std::integral... Ts>
constexpr std::uint64_t weighted(Ts... xs) {
  std::uint64_t w = 1, h = 0;
  ((h += std::uint64_t(xs) * w, w *= 3), ...);
  return h;
}
constexpr auto twice(std::integral auto x) { return x * 2; }
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 15; ++i) h = fnv(h, weighted(i, i + 1, i + 2, twice(i)));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=53, category="templates", title="Fold expressions gauche/droite + min/max",
      features=["fold expressions", "parameter packs", "binary fold"],
      code=r"""
template <typename... Ts>
constexpr std::uint64_t all_ops(Ts... xs) {
  return ((fnv(0x811c9dc5ULL, std::uint64_t(xs)) + ...) ^
          (std::uint64_t{1} * ... * std::uint64_t(xs % 7 + 1)));
}
template <typename T, typename... Ts>
constexpr T first_arg(T a, Ts...) { return a; }
int main() {
  std::uint64_t h = 0;
  for (int i = 1; i <= 10; ++i)
    h = fnv(h, all_ops(i, 2 * i + 1, 3 * i - 2, i % 5));
  std::cout << "h=" << fnv(h, std::uint64_t(first_arg(42, 1, 2, 3))) << "\n";
}
"""),
 dict(id=54, category="templates", title="NTTP structuré + tableau constexpr",
      features=["class-type NTTP", "std::array", "constexpr"],
      code=r"""
struct Spec { int n; int k; int seed; };
template <Spec S>
struct Sequence {
  std::array<std::uint64_t, S.n> data{};
  constexpr Sequence() {
    std::uint64_t x = std::uint64_t(S.seed);
    for (auto& e : data) { x = x * 6364136223846793005ULL + S.k; e = x >> 32; }
  }
};
constexpr Sequence<Spec{32, 17, 12345}> seq{};
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t v : seq.data) h = fnv(h, v);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=55, category="templates", title="Template-template + constexpr if",
      features=["template template parameter", "if constexpr", "containers"],
      code=r"""
template <std::ranges::range R>
constexpr std::uint64_t sum_container(const R& c) {
  std::uint64_t h = 0;
  if constexpr (requires { c.size(); }) h = std::uint64_t(c.size()) * 131;
  for (const auto& e : c) h = fnv(h, std::uint64_t(e));
  return h;
}
int main() {
  std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6};
  std::array<int, 5> a{7, 1, 8, 2, 8};
  std::cout << "h=" << fnv(sum_container(v), sum_container(a)) << "\n";
}
"""),
 dict(id=56, category="templates", title="Lambda template explicite + init-capture",
      features=["explicit template parameter list", "init-capture", "mutable"],
      code=r"""
int main() {
  auto acc = [state = std::uint64_t{0}](auto x) mutable {
    state = fnv(state, std::uint64_t(x));
    return state;
  };
  auto cast_sum = []<typename T>(T a, T b) -> T { return a + b; };
  std::uint64_t h = 0;
  for (int i = 0; i < 25; ++i) h = acc(cast_sum.template operator()<int>(i, i * i));
  std::uint64_t h2 = acc(cast_sum.template operator()<double>(1.5, 2.25));
  std::cout << "h=" << fnv(h, h2) << "\n";
}
"""),
 dict(id=57, category="templates", title="Récursion de lambda (self parameter C++23)",
      features=["deducing self parameter", "generic lambda", "recursion"],
      code=r"""
int main() {
  auto ack = [](auto&& self, int m, int n) -> int {
    if (m == 0) return n + 1;
    if (n == 0) return self(self, m - 1, 1);
    return self(self, m - 1, self(self, m, n - 1));
  };
  auto fib = [](auto&& self, int n) -> std::uint64_t {
    if (n < 2) return std::uint64_t(n);
    return self(self, n - 1) + self(self, n - 2);
  };
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 6; ++i) h = fnv(h, std::uint64_t(ack(ack, 2, i)));
  h = fnv(h, fib(fib, 25));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=58, category="templates", title="Alias templates + SFINAE-free concepts",
      features=["alias templates", "dependent types", "type traits"],
      code=r"""
template <typename T> using Vec = std::vector<T>;
template <typename T> using Ptr = std::add_pointer_t<std::remove_cv_t<T>>;
template <typename C> using Elem = std::ranges::range_value_t<C>;
template <std::ranges::range R> requires std::integral<Elem<R>>
constexpr std::uint64_t checksum(const R& r) {
  std::uint64_t h = 0;
  for (Elem<R> e : r) h = fnv(h, std::uint64_t(e));
  return h;
}
int main() {
  Vec<int> v{1, 2, 3, 4, 5};
  Ptr<const int> p = v.data();
  std::cout << "h=" << fnv(checksum(v), std::uint64_t(*p)) << "\n";
}
"""),
 dict(id=59, category="templates", title="CRTP mixin variadique",
      features=["CRTP", "variadic mixins", "static_assert"],
      code=r"""
template <typename Derived>
struct Additive {
  constexpr double twice() const { return 2.0 * static_cast<const Derived&>(*this).value(); }
  constexpr double quadruple() const { return 4.0 * static_cast<const Derived&>(*this).value(); }
};
template <typename... Bases> struct Composed : Bases... {
  constexpr double value() const { return 12.5; }
};
struct M : Additive<M> { constexpr double value() const { return 12.5; } };
struct N : Composed<Additive<N>> {};
int main() {
  M m; N n;
  static_assert(sizeof(M) >= 1 && sizeof(N) >= 1);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 10; ++i)
    h = fnv(h, std::bit_cast<std::uint64_t>(m.twice() * i + n.quadruple()));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=60, category="templates", title="NTTP tableau + structured bindings",
      features=["std::array NTTP", "structured bindings", "template folding"],
      code=r"""
template <std::array<int, 5> A>
constexpr std::uint64_t poly(std::uint64_t x) {
  auto [a, b, c, d, e] = A;
  return (((std::uint64_t(a) * x + b) * x + c) * x + d) * x + e;
}
int main() {
  constexpr auto P = poly<std::array{3, 1, 4, 1, 5}>;
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t x = 0; x < 30; ++x) h = fnv(h, P(x));
  std::cout << "h=" << h << "\n";
}
"""),
 # ---------------- Compile-time / constexpr ----------------
 dict(id=61, category="constexpr", title="consteval + if consteval (C++23)",
      features=["consteval", "if consteval", "immediate functions"],
      code=r"""
consteval std::uint64_t ct_hash(std::uint64_t x) { return fnv(K, x); }
constexpr std::uint64_t dual(std::uint64_t x) {
  if consteval {
    return ct_hash(x);
  } else {
    std::uint64_t h = 0;
    for (int i = 0; i < 4; ++i) h = fnv(h, x + std::uint64_t(i));
    return h;
  }
}
static_assert(dual(7) == ct_hash(7));
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t i = 0; i < 50; ++i) h = fnv(h, dual(i));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=62, category="constexpr", title="Tri constexpr + recherche binaire",
      features=["constexpr std::array", "constexpr sort", "static_assert"],
      code=r"""
constexpr auto make_sorted() {
  std::array<int, 32> a{};
  std::uint64_t x = K;
  for (auto& e : a) { x = x * 6364136223846793005ULL + 41; e = int((x >> 32) % 1000); }
  for (std::size_t i = 1; i < a.size(); ++i) {
    int v = a[i]; std::size_t j = i;
    while (j > 0 && a[j - 1] > v) { a[j] = a[j - 1]; --j; }
    a[j] = v;
  }
  return a;
}
constexpr auto SORTED = make_sorted();
static_assert(std::is_sorted(SORTED.begin(), SORTED.end()));
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int q = 0; q < 1000; q += 17) {
    auto it = std::lower_bound(SORTED.begin(), SORTED.end(), q);
    h = fnv(h, std::uint64_t(it - SORTED.begin()) ^ std::uint64_t(q));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=63, category="constexpr", title="std::string constexpr + parseur",
      features=["constexpr std::string", "constexpr parse", "static_assert"],
      code=r"""
constexpr std::uint64_t parse_dec(std::string_view s) {
  std::uint64_t v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return 0;
    v = v * 10 + std::uint64_t(c - '0');
  }
  return v;
}
constexpr std::string itoa(int n) {
  std::string s;
  do { s.push_back(char('0' + n % 10)); n /= 10; } while (n > 0);
  std::ranges::reverse(s);
  return s;
}
static_assert(itoa(12345) == "12345");
static_assert(parse_dec("12345") == 12345);
int main() {
  std::string text;
  for (int i = 0; i < 20; ++i) text += itoa(i * 37 + 5) + ",";
  std::uint64_t h = 0x811c9dc5ULL;
  std::string_view sv(text);
  std::size_t pos = 0;
  while (pos < sv.size()) {
    auto comma = sv.find(',', pos);
    auto tok = sv.substr(pos, comma == std::string_view::npos ? comma : comma - pos);
    h = fnv(h, parse_dec(tok));
    if (comma == std::string_view::npos) break;
    pos = comma + 1;
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=64, category="constexpr", title="Vecteur transient constexpr",
      features=["constexpr std::vector", "transient allocation", "constexpr fold"],
      code=r"""
constexpr std::uint64_t compute() {
  std::vector<std::uint64_t> v;
  for (std::uint64_t i = 0; i < 40; ++i) v.push_back(fnv(K, i));
  std::uint64_t h = 0;
  for (auto x : v) h = fnv(h, x);
  return h;
}
static_assert(compute() != 0);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 6; ++i) h = fnv(h, compute() ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=65, category="constexpr", title="Mémoïsation consteval par template",
      features=["consteval", "template memoization", "static_assert"],
      code=r"""
template <std::size_t N>
consteval std::uint64_t fib() {
  if constexpr (N < 2) return N;
  else return fib<N - 1>() + fib<N - 2>();
}
static_assert(fib<20>() == 6765);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, fib<15>()); h = fnv(h, fib<20>()); h = fnv(h, fib<25>());
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=66, category="constexpr", title="Table CRC32 constexpr + runtime",
      features=["constexpr table", "bit operations", "static_assert"],
      code=r"""
constexpr auto crc_table = [] {
  std::array<std::uint32_t, 256> t{};
  for (std::uint32_t i = 0; i < 256; ++i) {
    std::uint32_t c = i;
    for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
    t[i] = c;
  }
  return t;
}();
constexpr std::uint32_t crc32(std::string_view s) {
  std::uint32_t c = 0xFFFFFFFFu;
  for (unsigned char b : s) c = crc_table[(c ^ b) & 0xFF] ^ (c >> 8);
  return c ^ 0xFFFFFFFFu;
}
static_assert(crc_table[1] == 0x77073096u);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i <= 40; ++i) h = fnv(h, crc32(std::to_string(i * 7919)));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=67, category="constexpr", title="Noyau numérique dual if consteval",
      features=["if consteval", "consteval", "runtime/compile-time parity"],
      code=r"""
consteval double ct_poly(double x) {
  double r = 0.0;
  for (int i = 6; i >= 0; --i) r = r * x + double(i + 1);
  return r;
}
constexpr double poly(double x) {
  if consteval { return ct_poly(x); }
  double r = 0.0;
  for (int i = 6; i >= 0; --i) r = r * x + double(i + 1);
  return r;
}
static_assert(poly(1.5) == ct_poly(1.5));
int main() {
  double s = 0.0;
  for (int i = 0; i < 200; ++i) s += poly(double(i) / 100.0);
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(s)) << "\n";
}
"""),
 dict(id=68, category="constexpr", title="Produit matriciel constexpr",
      features=["constexpr std::array", "compile-time matrix", "static_assert"],
      code=r"""
constexpr int N = 6;
constexpr auto multiply() {
  std::array<std::array<int, N>, N> a{}, b{}, c{};
  for (int i = 0; i < N; ++i)
    for (int j = 0; j < N; ++j) { a[i][j] = (i + j + 1) % 7; b[i][j] = (i * j + 3) % 5; }
  for (int i = 0; i < N; ++i)
    for (int k = 0; k < N; ++k)
      for (int j = 0; j < N; ++j) c[i][j] += a[i][k] * b[k][j];
  return c;
}
constexpr auto C = multiply();
static_assert(C[0][0] == 63);
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& row : C) for (int v : row) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=69, category="constexpr", title="constinit + constant initialization",
      features=["constinit", "constexpr", "compile-time globals"],
      code=r"""
constexpr std::uint64_t table_entry(int i) { return fnv(K, std::uint64_t(i * i + 3)); }
constexpr std::array<std::uint64_t, 16> make_table() {
  std::array<std::uint64_t, 16> t{};
  for (int i = 0; i < 16; ++i) t[i] = table_entry(i);
  return t;
}
constinit std::array<std::uint64_t, 16> TABLE = make_table();
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 200; ++i) h = fnv(h, TABLE[i % 16] ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=70, category="constexpr", title="std::format compile-time en consteval",
      features=["consteval", "std::formatted_size", "std::format"],
      code=r"""
consteval bool check_fmt() { return std::is_constructible_v<std::format_string<int, int>, const char(&)[12]>; }
static_assert(check_fmt());
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 30; ++i) {
    auto s = std::format("{:#x}:{:05d}", i, i * 7);
    h = fnv(h, std::formatted_size("{:#x}:{:05d}", i, i * 7));
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 # ---------------- Coroutines ----------------
 dict(id=71, category="coroutines", title="Generator<T> co_yield + suspend_always",
      features=["co_yield", "coroutine promise", "std::suspend_always"],
      code=r"""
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
"""),
 dict(id=72, category="coroutines", title="Pipeline de générateurs co_await",
      features=["co_await", "co_yield", "coroutine composition"],
      code=r"""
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
};
Gen<int> source(int n) { for (int i = 1; i <= n; ++i) co_yield i; }
Gen<int> filter(Gen<int> src) {
  for (int v : src) if (v % 3 != 0 && v % 5 != 0) co_yield v;
}
Gen<std::uint64_t> square(Gen<int> src) {
  for (int v : src) co_yield std::uint64_t(v) * v;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::uint64_t v : square(filter(source(300)))) h = fnv(h, v);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=73, category="coroutines", title="Co_await récursif sur sous-générateur",
      features=["co_await", "recursive coroutine", "await_suspend"],
      code=r"""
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
"""),
 dict(id=74, category="coroutines", title="Task<T> avec symmetric transfer",
      features=["co_return", "symmetric transfer", "promise continuation"],
      code=r"""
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
"""),
 dict(id=75, category="coroutines", title="Fibonacci paresseux par coroutine",
      features=["co_yield", "lazy sequence", "ranges consumption"],
      code=r"""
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
};
Gen<std::uint64_t> fibs(int n) {
  std::uint64_t a = 0, b = 1;
  for (int i = 0; i < n; ++i) { co_yield a; auto t = a + b; a = b; b = t; }
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  int k = 0;
  for (std::uint64_t v : fibs(60)) {
    if (v % 2 == 0) h = fnv(h, v);
    ++k;
  }
  std::cout << "h=" << fnv(h, std::uint64_t(k)) << "\n";
}
"""),
 dict(id=76, category="coroutines", title="Générateur de nombres premiers",
      features=["co_yield", "coroutine + ranges::fold_left"],
      code=r"""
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
"""),
 dict(id=77, category="coroutines", title="Promise avec co_await personnalisé",
      features=["custom awaitable", "await_suspend", "co_return"],
      code=r"""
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
"""),
 dict(id=78, category="coroutines", title="Diagonales de matrice par coroutine",
      features=["co_yield", "2D indexing", "generator"],
      code=r"""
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
};
Gen<int> anti_diagonals(const std::vector<int>& m, int n) {
  for (int s = 0; s < 2 * n - 1; ++s)
    for (int i = 0; i < n; ++i) {
      int j = s - i;
      if (j >= 0 && j < n) co_yield m[i * n + j];
    }
}
int main() {
  constexpr int N = 16;
  std::vector<int> m(N * N);
  for (int i = 0; i < N * N; ++i) m[i] = (i * 19 + 3) % 101;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : anti_diagonals(m, N)) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=79, category="coroutines", title="Fusion de deux générateurs triés",
      features=["co_yield", "merge", "coroutine state"],
      code=r"""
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
};
Gen<int> arithmetic(int start, int step, int n) {
  for (int i = 0; i < n; ++i) { co_yield start; start += step; }
}
Gen<int> merge(Gen<int> a, Gen<int> b) {
  auto ia = a.begin(), ib = b.begin();
  auto ea = a.end(), eb = b.end();
  while (ia != ea && ib != eb) {
    if (*ia <= *ib) { co_yield *ia; ++ia; }
    else { co_yield *ib; ++ib; }
  }
  while (ia != ea) { co_yield *ia; ++ia; }
  while (ib != eb) { co_yield *ib; ++ib; }
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : merge(arithmetic(1, 6, 80), arithmetic(2, 9, 60))) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=80, category="coroutines", title="Coroutine + co_await + co_return booléen",
      features=["co_await", "co_return", "suspend_never"],
      code=r"""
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
"""),
 # ---------------- Concurrence ----------------
 dict(id=81, category="concurrence", title="std::jthread + réduction atomique",
      features=["std::jthread", "std::atomic", "deterministic reduction"],
      code=r"""
int main() {
  constexpr int NT = 4;
  std::array<std::atomic<std::uint64_t>, NT> partials;
  for (auto& p : partials) p.store(0, std::memory_order_relaxed);
  std::vector<std::jthread> ts;
  for (int t = 0; t < NT; ++t) {
    ts.emplace_back([&partials, t] {
      std::uint64_t h = 0x811c9dc5ULL;
      for (int i = 0; i < 10000; ++i) h = fnv(h, std::uint64_t(t * 100000 + i));
      partials[t].store(h, std::memory_order_release);
    });
  }
  ts.clear();
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto& p : partials) h = fnv(h, p.load(std::memory_order_acquire));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=82, category="concurrence", title="std::latch synchronisation",
      features=["std::latch", "std::jthread", "arrive_and_wait"],
      code=r"""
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
"""),
 dict(id=83, category="concurrence", title="std::barrier avec completion function",
      features=["std::barrier", "completion", "jthread"],
      code=r"""
int main() {
  constexpr int NT = 3;
  std::atomic<std::uint64_t> rounds{0};
  std::array<std::uint64_t, NT> acc{};
  std::barrier sync(NT, [&] { rounds.fetch_add(1, std::memory_order_relaxed); });
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < NT; ++t) {
      ts.emplace_back([&, t] {
        for (int r = 0; r < 4; ++r) {
          acc[t] = fnv(acc[t], std::uint64_t(t * 31 + r));
          sync.arrive_and_wait();
        }
      });
    }
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto v : acc) h = fnv(h, v);
  std::cout << "h=" << fnv(h, rounds.load()) << "\n";
}
"""),
 dict(id=84, category="concurrence", title="counting_semaphore producteur/consommateur",
      features=["std::counting_semaphore", "std::mutex", "jthread"],
      code=r"""
int main() {
  std::counting_semaphore<256> slots(0);
  std::mutex mx;
  std::deque<int> q;
  std::uint64_t consumed = 0;
  std::jthread producer([&] {
    for (int i = 0; i < 200; ++i) {
      { std::lock_guard g(mx); q.push_back(i * 37 % 101); }
      slots.release();
    }
  });
  std::jthread consumer([&] {
    for (int i = 0; i < 200; ++i) {
      slots.acquire();
      int v;
      { std::lock_guard g(mx); v = q.front(); q.pop_front(); }
      consumed = fnv(consumed, std::uint64_t(v));
    }
  });
  producer.join(); consumer.join();
  std::cout << "h=" << consumed << "\n";
}
"""),
 dict(id=85, category="concurrence", title="scoped_lock sur table partagée",
      features=["std::scoped_lock", "std::mutex", "std::jthread"],
      code=r"""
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
"""),
 dict(id=86, category="concurrence", title="compare_exchange CAS spinlock-free",
      features=["std::atomic::compare_exchange_weak", "fetch_add", "jthread"],
      code=r"""
int main() {
  std::atomic<std::uint64_t> acc{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 4; ++t) {
      ts.emplace_back([&, t] {
        for (int i = 0; i < 2000; ++i) {
          std::uint64_t cur = acc.load(std::memory_order_relaxed);
          std::uint64_t nxt;
          do { nxt = cur + fnv(K, std::uint64_t(t * 2000 + i)); }
          while (!acc.compare_exchange_weak(cur, nxt, std::memory_order_acq_rel));
        }
      });
    }
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, acc.load()) << "\n";
}
"""),
 dict(id=87, category="concurrence", title="std::async map-reduce par blocs",
      features=["std::async", "std::future", "std::launch::async"],
      code=r"""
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
"""),
 dict(id=88, category="concurrence", title="std::stop_token annulation coopérative",
      features=["std::stop_source", "std::stop_token", "jthread"],
      code=r"""
int main() {
  std::stop_source src;
  std::atomic<bool> done{false};
  std::uint64_t result = 0;
  std::jthread worker([tok = src.get_token(), &done, &result] {
    std::uint64_t h = 0x811c9dc5ULL;
    for (int i = 0; i < 1000 && !tok.stop_requested(); ++i) h = fnv(h, std::uint64_t(i));
    result = h;
    done.store(true, std::memory_order_release);
  });
  while (!done.load(std::memory_order_acquire)) std::this_thread::yield();
  src.request_stop();
  worker.join();
  std::cout << "h=" << fnv(result, src.stop_possible()) << "\n";
}
"""),
 dict(id=89, category="concurrence", title="Algorithme parallèle std::execution::par",
      features=["std::execution::par", "ranges::iota", "transform_reduce"],
      code=r"""
int main() {
  std::vector<std::uint64_t> v(100000);
  std::iota(v.begin(), v.end(), 1);
  std::atomic<std::uint64_t> sum{0};
  std::for_each(std::execution::par, v.begin(), v.end(), [&](std::uint64_t x) {
    sum.fetch_add((x * 2654435761ULL) >> 32, std::memory_order_relaxed);
  });
  std::uint64_t seq = 0;
  for (std::uint64_t x : v) seq += (x * 2654435761ULL) >> 32;
  std::cout << "par_ok=" << (sum.load() == seq) << " h=" << fnv(0x811c9dc5ULL, seq) << "\n";
}
"""),
 dict(id=90, category="concurrence", title="binary_semaphore ping-pong",
      features=["std::binary_semaphore", "jthread", "handshake"],
      code=r"""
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
"""),
 # ---------------- Numérique & bas niveau ----------------
 dict(id=91, category="numerique", title="bit_cast + popcount + countl_zero",
      features=["std::bit_cast", "std::popcount", "std::countl_zero"],
      code=r"""
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 300; ++i) {
    float f = float(i) / 7.0f;
    auto bits = std::bit_cast<std::uint32_t>(f);
    h = fnv(h, std::uint64_t(std::popcount(bits)) ^ (std::countl_zero(bits) << 5));
    h = fnv(h, std::uint64_t(std::countr_zero(bits | 1u)));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=92, category="numerique", title="byteswap C++23 + hash endian-safe",
      features=["std::byteswap", "rotl", "C++23"],
      code=r"""
std::uint64_t wide_hash(std::uint64_t x) {
  x = std::byteswap(x);
  x ^= std::rotl(x, 27) ^ std::rotr(x, 17);
  return x * 0x9e3779b97f4a7c15ULL;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 300; ++i) h = fnv(h, wide_hash(K ^ std::uint64_t(i)));
  std::uint16_t s = std::byteswap(std::uint16_t{0x1234});
  std::cout << "h=" << fnv(h, s) << "\n";
}
"""),
 dict(id=93, category="numerique", title="gcd/lcm + rationnels réduits",
      features=["std::gcd", "std::lcm", "rational arithmetic"],
      code=r"""
struct Rat { std::int64_t n, d; };
Rat operator+(Rat a, Rat b) {
  std::int64_t g = std::gcd(a.d, b.d);
  std::int64_t num = a.n * (b.d / g) + b.n * (a.d / g);
  std::int64_t den = std::lcm(a.d, b.d);
  std::int64_t gg = std::gcd(num < 0 ? -num : num, den);
  return {num / gg, den / gg};
}
int main() {
  Rat r{0, 1};
  for (int i = 1; i <= 12; ++i) r = r + Rat{i, i + 7};
  std::cout << "h=" << fnv(fnv(0x811c9dc5ULL, r.n), r.d) << "\n";
}
"""),
 dict(id=94, category="numerique", title="std::numbers + hypot/lerp",
      features=["std::numbers", "std::hypot", "std::lerp"],
      code=r"""
int main() {
  double acc = std::numbers::pi_v<double> + std::numbers::e_v<double> + std::numbers::sqrt2_v<double>;
  for (int i = 1; i <= 100; ++i) {
    double x = double(i) / 13.0;
    acc += std::hypot(x, 1.0 / x) + std::lerp(x, 2.0 * x, 0.25) * std::numbers::ln2_v<double>;
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
"""),
 dict(id=95, category="numerique", title="Types flottants étendus C++23",
      features=["std::float32_t", "std::float64_t", "<stdfloat>"],
      code=r"""
int main() {
  float f = 1.0f;
  double d = 1.0;
#ifdef __STDCPP_FLOAT32_T__
  std::float32_t f32 = std::float32_t(1.0);
#endif
#ifdef __STDCPP_FLOAT64_T__
  std::float64_t f64 = std::float64_t(1.0);
#endif
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 200; ++i) {
    f += 1.0f / float(i * i + 1);
    d += 1.0 / double(i * i + 1);
#ifdef __STDCPP_FLOAT32_T__
    f32 += std::float32_t(1.0f / std::float32_t(i * i + 1));
#endif
#ifdef __STDCPP_FLOAT64_T__
    f64 += std::float64_t(1.0 / std::float64_t(i * i + 1));
#endif
  }
#ifdef __STDCPP_FLOAT32_T__
  if (f32 <= std::float32_t(1.0)) return 1;
#endif
#ifdef __STDCPP_FLOAT64_T__
  if (f64 <= std::float64_t(1.0)) return 2;
#endif
#ifdef __STDCPP_FLOAT16_T__
  std::float16_t hf = std::float16_t(1.0);
  if (hf <= std::float16_t(0.0)) return 3;
#endif
#ifdef __STDCPP_FLOAT128_T__
  std::float128_t q = std::float128_t(1.0);
  auto qb = std::bit_cast<std::array<std::uint64_t, 2>>(q);
  if (qb[0] == 0 && qb[1] == 0) return 4;
#endif
  std::cout << "h=" << fnv(fnv(h, std::bit_cast<std::uint32_t>(f)),
                            std::bit_cast<std::uint64_t>(d)) << "\n";
}
"""),
 dict(id=96, category="numerique", title="Noyau BLAS + [[assume]] C++23",
      features=["[[assume]]", "std::span<double>", "dot product"],
      code=r"""
double dot(std::span<const double> a, std::span<const double> b) {
  [[assume(a.size() == b.size())]];
  double s0 = 0.0, s1 = 0.0;
  std::size_t n = a.size() & ~std::size_t(1);
  for (std::size_t i = 0; i < n; i += 2) { s0 += a[i] * b[i]; s1 += a[i+1] * b[i+1]; }
  if (n != a.size()) s0 += a[n] * b[n];
  return s0 + s1;
}
int main() {
  constexpr std::size_t N = 1024;
  std::array<double, N> a{}, b{};
  for (std::size_t i = 0; i < N; ++i) {
    a[i] = double((i * 37 + 11) % 101) / 13.0;
    b[i] = double((i * 19 + 7) % 97) / 11.0;
  }
  double acc = 0.0;
  for (int r = 0; r < 10; ++r) acc += dot(std::span<const double>(a), std::span<const double>(b));
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
"""),
 dict(id=97, category="numerique", title="Arithmétique vérifiée cmp_less/greater",
      features=["std::cmp_less", "std::cmp_greater", "std::in_range"],
      code=r"""
template <std::integral A, std::integral B>
bool checked_add(A a, B b, std::int64_t& out) {
  if (!std::in_range<std::int64_t>(a) || !std::in_range<std::int64_t>(b)) return false;
  std::int64_t x = std::int64_t(a), y = std::int64_t(b);
  if (y > 0 && std::cmp_greater(x, INT64_MAX - y)) return false;
  if (y < 0 && std::cmp_less(x, INT64_MIN - y)) return false;
  out = x + y;
  return true;
}
int main() {
  std::int64_t acc = 0;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = -100; i < 100; ++i) {
    std::int64_t r = 0;
    if (checked_add(i * 1000000LL, std::uint32_t(i + 200), r)) h = fnv(h, std::uint64_t(r));
    acc += r;
  }
  std::cout << "h=" << fnv(h, std::uint64_t(acc)) << "\n";
}
"""),
 dict(id=98, category="numerique", title="FFT radix-2 sur std::complex",
      features=["std::complex", "std::numbers::pi", "butterfly"],
      code=r"""
void fft(std::vector<std::complex<double>>& a) {
  std::size_t n = a.size();
  for (std::size_t i = 1, j = 0; i < n; ++i) {
    std::size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
  for (std::size_t len = 2; len <= n; len <<= 1) {
    double ang = -2.0 * std::numbers::pi / double(len);
    std::complex<double> wlen(std::cos(ang), std::sin(ang));
    for (std::size_t i = 0; i < n; i += len) {
      std::complex<double> w(1.0);
      for (std::size_t j = 0; j < len / 2; ++j) {
        auto u = a[i + j], v = a[i + j + len / 2] * w;
        a[i + j] = u + v; a[i + j + len / 2] = u - v;
        w *= wlen;
      }
    }
  }
}
int main() {
  constexpr std::size_t N = 256;
  std::vector<std::complex<double>> a(N);
  for (std::size_t i = 0; i < N; ++i) a[i] = {double((i * 17 + 3) % 31), double(i % 11)};
  fft(a);
  double s = 0.0;
  for (const auto& z : a) s += std::abs(z);
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(s)) << "\n";
}
"""),
 dict(id=99, category="numerique", title="mt19937_64 + distribution déterministe",
      features=["std::mt19937_64", "uniform_int_distribution", "statistics"],
      code=r"""
int main() {
  std::mt19937_64 rng(0xC0FFEEULL);
  std::uniform_int_distribution<int> d(0, 99);
  std::array<std::uint64_t, 100> hist{};
  for (int i = 0; i < 20000; ++i) ++hist[std::size_t(d(rng))];
  double mean = 0.0, var = 0.0;
  for (std::size_t i = 0; i < hist.size(); ++i) mean += double(i) * double(hist[i]);
  mean /= 20000.0;
  for (std::size_t i = 0; i < hist.size(); ++i) {
    double dx = double(i) - mean;
    var += dx * dx * double(hist[i]);
  }
  var /= 20000.0;
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto c : hist) h = fnv(h, c);
  std::cout << "h=" << fnv(h, std::bit_cast<std::uint64_t>(var)) << "\n";
}
"""),
 dict(id=100, category="numerique", title="Élimination gaussienne + pivot partiel",
      features=["dense linear solve", "partial pivoting", "std::span"],
      code=r"""
int main() {
  constexpr int N = 40;
  std::array<std::array<double, N + 1>, N> m{};
  std::uint64_t x = K;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      x = x * 6364136223846793005ULL + 101;
      m[i][j] = double(int((x >> 33) % 21) - 10);
    }
    m[i][i] += 40.0;
    m[i][N] = double(i * 7 + 3);
  }
  for (int col = 0; col < N; ++col) {
    int piv = col;
    for (int r = col + 1; r < N; ++r)
      if (std::abs(m[r][col]) > std::abs(m[piv][col])) piv = r;
    std::swap(m[col], m[piv]);
    for (int r = col + 1; r < N; ++r) {
      double f = m[r][col] / m[col][col];
      for (int c = col; c <= N; ++c) m[r][c] -= f * m[col][c];
    }
  }
  std::array<double, N> sol{};
  for (int i = N - 1; i >= 0; --i) {
    double s = m[i][N];
    for (int j = i + 1; j < N; ++j) s -= m[i][j] * sol[j];
    sol[i] = s / m[i][i];
  }
  double acc = 0.0;
  for (int i = 0; i < N; ++i) acc += sol[i] * double(i + 1);
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
"""),
]
