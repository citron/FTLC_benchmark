"""Spécifications des tests C++23 t001..t050."""

SPECS_A = [
 # ---------------- Conteneurs C++23 ----------------
 dict(id=1, category="conteneurs", title="Histogramme flat_map + LCG",
      features=["std::flat_map", "contains", "structured bindings"],
      code=r"""
int main() {
  std::flat_map<int, int> freq;
  std::uint64_t x = K;
  for (int i = 0; i < 4000; ++i) {
    x = x * 6364136223846793005ULL + 1442695040888963407ULL;
    freq[(x >> 33) % 97]++;
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& [key, count] : freq) {
    if (freq.contains(key)) h = fnv(h, key ^ (std::uint64_t(count) << 17));
  }
  h = fnv(h, freq.size());
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=2, category="conteneurs", title="Crible flat_set + intersects",
      features=["std::flat_set", "ranges::contains", "set algorithms"],
      code=r"""
int main() {
  std::flat_set<int> primes;
  for (int n = 2; n < 1200; ++n) {
    bool ok = true;
    for (int d = 2; d * d <= n; ++d) if (n % d == 0) { ok = false; break; }
    if (ok) primes.insert(n);
  }
  std::flat_set<int> odd;
  for (int n = 3; n < 1200; n += 2) odd.insert(n);
  std::vector<int> common;
  std::ranges::set_intersection(primes, odd, std::back_inserter(common));
  std::uint64_t h = 0x811c9dc5ULL;
  for (int p : common) h = fnv(h, p);
  for (int n = 1000; n < 1200; ++n)
    if (std::ranges::contains(primes, n)) h = fnv(h, n << 3);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=3, category="conteneurs", title="Tenseur 3D mdspan + contraction",
      features=["std::mdspan", "std::extents", "layout_left"],
      code=r"""
int main() {
  constexpr std::size_t A = 8, B = 9, C = 7;
  std::array<double, A * B * C> buf{};
  std::mdspan<double, std::extents<std::size_t, A, B, C>, std::layout_left> t(buf.data());
  for (std::size_t i = 0; i < A; ++i)
    for (std::size_t j = 0; j < B; ++j)
      for (std::size_t k = 0; k < C; ++k)
        t[i, j, k] = double((i * 13 + j * 7 + k * 3) % 31) / 7.0;
  double acc = 0.0;
  for (std::size_t j = 0; j < B; ++j) {
    double s = 0.0;
    for (std::size_t i = 0; i < A; ++i)
      for (std::size_t k = 0; k < C; ++k) s += t[i, j, k] * double(i + k + 1);
    acc += s * s / (1.0 + double(j));
  }
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::bit_cast<std::uint64_t>(acc)) << "\n";
}
"""),
 dict(id=4, category="conteneurs", title="Transposition mdspan layout_stride",
      features=["std::mdspan", "std::layout_stride", "std::dynamic_extent"],
      code=r"""
int main() {
  constexpr std::size_t R = 24, C = 16;
  std::array<int, R * C> data{};
  for (std::size_t i = 0; i < R * C; ++i) data[i] = int((i * 37 + 11) % 101);
  std::mdspan<int, std::extents<std::size_t, R, C>> m(data.data());
  std::array<std::size_t, 2> strides{C, 1};
  std::array<std::size_t, 2> extents{C, R};
  std::mdspan<int, std::extents<std::size_t, C, R>, std::layout_stride>
      tr(data.data(), std::layout_stride::mapping<
         std::extents<std::size_t, C, R>>(std::extents<std::size_t, C, R>{}, strides));
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::size_t j = 0; j < C; ++j)
    for (std::size_t i = 0; i < R; ++i)
      if (tr[j, i] == m[i, j]) h = fnv(h, std::uint64_t(j * R + i) ^ tr[j, i]);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=5, category="conteneurs", title="Parseur std::expected monadique",
      features=["std::expected", "and_then", "transform", "or_else"],
      code=r"""
enum class Err { empty, bad_char, overflow };
std::expected<std::uint64_t, Err> parse_hex(std::string_view s) {
  if (s.empty()) return std::unexpected(Err::empty);
  std::uint64_t v = 0;
  for (char c : s) {
    unsigned d;
    if (c >= '0' && c <= '9') d = unsigned(c - '0');
    else if (c >= 'a' && c <= 'f') d = unsigned(c - 'a' + 10);
    else if (c >= 'A' && c <= 'F') d = unsigned(c - 'A' + 10);
    else return std::unexpected(Err::bad_char);
    if (v > (UINT64_MAX - d) / 16) return std::unexpected(Err::overflow);
    v = v * 16 + d;
  }
  return v;
}
int main() {
  std::vector<std::string_view> toks{"1a2f", "deadbeef", "", "zz", "ffffffffffffffff"};
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto t : toks) {
    auto r = parse_hex(t).and_then([](std::uint64_t v) -> std::expected<std::uint64_t, Err> {
      return v % 3 == 0 ? std::expected<std::uint64_t, Err>(v) : std::unexpected(Err::overflow);
    }).transform([](std::uint64_t v) { return v ^ K; }).or_else([](Err e) -> std::expected<std::uint64_t, Err> {
      return std::uint64_t(e) * 7919ULL;
    });
    h = fnv(h, r.value());
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=6, category="conteneurs", title="Table de symboles expected + flat_map",
      features=["std::expected", "std::flat_map", "insert_or_assign"],
      code=r"""
struct Sym { std::uint64_t val; int depth; };
std::expected<Sym, int> lookup(const std::flat_map<std::string, Sym>& tab, std::string_view k) {
  auto it = tab.find(std::string(k));
  if (it == tab.end()) return std::unexpected(-1);
  return it->second;
}
int main() {
  std::flat_map<std::string, Sym> tab;
  std::uint64_t x = K;
  for (int i = 0; i < 300; ++i) {
    x = x * 6364136223846793005ULL + 1;
    std::string key = "s" + std::to_string((x >> 24) % 60);
    tab.insert_or_assign(key, Sym{x, i % 9});
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 400; ++i) {
    x = x * 6364136223846793005ULL + 1;
    std::string key = "s" + std::to_string((x >> 24) % 80);
    auto r = lookup(tab, key);
    h = fnv(h, r ? (r->val ^ (std::uint64_t(r->depth) << 8)) : std::uint64_t(0xdead));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=7, category="conteneurs", title="Évaluateur d'AST std::variant",
      features=["std::variant", "std::visit", "recursive wrapper"],
      code=r"""
struct Expr;
using Ptr = std::shared_ptr<Expr>;
struct Lit { int v; };
struct Neg { Ptr a; };
struct Add { Ptr a, b; };
struct Mul { Ptr a, b; };
struct Expr : std::variant<Lit, Neg, Add, Mul> {
  using variant::variant;
  int eval() const {
    return std::visit([](const auto& n) -> int {
      using T = std::decay_t<decltype(n)>;
      if constexpr (std::same_as<T, Lit>) return n.v;
      else if constexpr (std::same_as<T, Neg>) return -n.a->eval();
      else if constexpr (std::same_as<T, Add>) return n.a->eval() + n.b->eval();
      else return n.a->eval() * n.b->eval();
    }, static_cast<const variant&>(*this));
  }
};
int main() {
  auto leaf = [](int v) { return Ptr(std::make_shared<Expr>(Lit{v})); };
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i <= 12; ++i) {
    auto e = Ptr(std::make_shared<Expr>(Add{
      Ptr(std::make_shared<Expr>(Mul{leaf(i), leaf(i + 1)})),
      Ptr(std::make_shared<Expr>(Neg{leaf(i * 2)}))
    }));
    h = fnv(h, std::uint64_t(e->eval() + 100000));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=8, category="conteneurs", title="Chaîne std::optional and_then/transform",
      features=["std::optional", "and_then", "transform", "value_or"],
      code=r"""
std::optional<std::uint64_t> safe_div(std::uint64_t a, std::uint64_t b) {
  if (b == 0) return std::nullopt;
  return a / b;
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  std::uint64_t x = K;
  for (int i = 1; i < 600; ++i) {
    x = x * 6364136223846793005ULL + 3;
    auto v = std::optional<std::uint64_t>(x)
      .and_then([i](std::uint64_t a) { return safe_div(a, std::uint64_t(i % 17)); })
      .transform([](std::uint64_t a) { return std::uint64_t((a ^ (a >> 13)) * 0x9e37ULL); })
      .or_else([] { return std::optional<std::uint64_t>(42); })
      .value_or(42);
    h = fnv(h, v);
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=9, category="conteneurs", title="Fenêtres glissantes sur std::span",
      features=["std::span", "dynamic_extent", "subspan"],
      code=r"""
int main() {
  std::array<int, 128> a{};
  std::uint64_t x = K;
  for (auto& v : a) { x = x * 6364136223846793005ULL + 5; v = int((x >> 33) % 251); }
  std::span<int, std::dynamic_extent> s(a);
  std::uint64_t h = 0x811c9dc5ULL;
  for (std::size_t i = 0; i + 8 <= s.size(); ++i) {
    auto w = s.subspan(i, 8);
    int mn = *std::ranges::min_element(w);
    int mx = *std::ranges::max_element(w);
    int sum = std::ranges::fold_left(w, 0, std::plus<>{});
    h = fnv(h, std::uint64_t(mn ^ (mx << 8) ^ (sum << 16)));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=10, category="conteneurs", title="flat_multiset tri décroissant + ranges::to",
      features=["std::flat_multiset", "std::greater", "ranges::to"],
      code=r"""
int main() {
  std::vector<int> raw(400);
  std::uint64_t x = K;
  for (int& v : raw) { x = x * 6364136223846793005ULL + 7; v = int((x >> 32) % 211); }
  std::flat_multiset<int, std::greater<>> ms(raw.begin(), raw.end());
  auto top = ms | std::views::take(40) | std::ranges::to<std::vector<int>>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : top) h = fnv(h, v);
  auto evens = ms | std::views::filter([](int v) { return v % 2 == 0; })
                  | std::ranges::to<std::vector<int>>();
  for (int v : evens) h = fnv(h, v ^ 0x55);
  std::cout << "h=" << h << "\n";
}
"""),
 # ---------------- Ranges & vues ----------------
 dict(id=11, category="ranges", title="Pipeline Collatz filter/transform/fold_left",
      features=["views::filter", "views::transform", "ranges::fold_left"],
      code=r"""
int main() {
  auto steps = [](int n) {
    int c = 0;
    while (n != 1) { n = (n % 2) ? 3 * n + 1 : n / 2; ++c; }
    return c;
  };
  auto rng = std::views::iota(1, 600)
    | std::views::filter([](int n) { return n % 3 != 0 && n % 5 != 0; })
    | std::views::transform(steps);
  int total = std::ranges::fold_left(rng, 0, std::plus<>{});
  int mx = std::ranges::fold_left(rng, 0, [](int a, int b) { return a > b ? a : b; });
  std::cout << "h=" << fnv(fnv(0x811c9dc5ULL, total), mx) << "\n";
}
"""),
 dict(id=12, category="ranges", title="Blocs views::chunk + fold_left par bloc",
      features=["views::chunk", "views::transform", "ranges::fold_left"],
      code=r"""
int main() {
  std::vector<int> v(500);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 9; e = int((x >> 33) % 400); }
  auto chunks = v | std::views::chunk(13)
                  | std::views::transform([](auto ch) {
                      return std::ranges::fold_left(ch, 0, std::bit_xor<>{});
                    });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int c : chunks) h = fnv(h, std::uint64_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=13, category="ranges", title="Moyennes mobiles views::sliding",
      features=["views::sliding", "views::transform", "ranges::fold_left"],
      code=r"""
int main() {
  std::array<int, 120> a{};
  std::uint64_t x = K;
  for (int& e : a) { x = x * 6364136223846793005ULL + 11; e = int((x >> 32) % 500); }
  auto ma = a | std::views::slide(7)
               | std::views::transform([](auto w) {
                   return std::ranges::fold_left(w, 0, std::plus<>{}) / 7;
                 });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : ma) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=14, category="ranges", title="Produit scalaire triple views::zip",
      features=["views::zip", "views::transform", "structured bindings"],
      code=r"""
int main() {
  auto a = std::views::iota(1, 201) | std::ranges::to<std::vector<int>>();
  auto b = a | std::views::transform([](int x) { return x * x % 97; })
             | std::ranges::to<std::vector<int>>();
  auto c = a | std::views::transform([](int x) { return (x * 7 + 3) % 53; })
             | std::ranges::to<std::vector<int>>();
  auto z = std::views::zip(a, b, c)
         | std::views::transform([](const auto& t) {
             auto [x, y, w] = t;
             return x * y - w;
           });
  std::int64_t s = std::ranges::fold_left(z, std::int64_t{0}, std::plus<>{});
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::uint64_t(s)) << "\n";
}
"""),
 dict(id=15, category="ranges", title="Détection de plages views::chunk_by",
      features=["views::chunk_by", "views::transform", "ranges::distance"],
      code=r"""
int main() {
  std::vector<int> v(300);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 13; e = int((x >> 32) % 5); }
  auto runs = v | std::views::chunk_by(std::equal_to<>{})
                | std::views::transform([](auto r) {
                    return int(std::ranges::distance(r)) * int(*r.begin()) + 1;
                  });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int c : runs) h = fnv(h, std::uint64_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=16, category="ranges", title="Aplatissement views::join_with",
      features=["views::join_with", "views::transform", "views::iota"],
      code=r"""
int main() {
  auto groups = std::views::iota(1, 16)
    | std::views::transform([](int n) {
        return std::views::iota(0, n)
             | std::views::transform([n](int k) { return n * 100 + k; });
      });
  auto flat = groups | std::views::join_with(-1);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : flat) h = fnv(h, std::uint64_t(v + 100000));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=17, category="ranges", title="Recherche grid views::cartesian_product",
      features=["views::cartesian_product", "views::filter", "ranges::fold_left"],
      code=r"""
int main() {
  auto xs = std::views::iota(-20, 21);
  auto ys = std::views::iota(-20, 21);
  auto pts = std::views::cartesian_product(xs, ys)
    | std::views::filter([](const auto& p) {
        auto [x, y] = p;
        return x * x + 2 * y * y <= 250 && (x + y) % 3 == 0;
      })
    | std::views::transform([](const auto& p) {
        auto [x, y] = p;
        return x * 31 + y * 17;
      });
  std::int64_t s = std::ranges::fold_left(pts, std::int64_t{0}, std::plus<>{});
  std::cout << "h=" << fnv(0x811c9dc5ULL, std::uint64_t(s)) << "\n";
}
"""),
 dict(id=18, category="ranges", title="Sous-échantillonnage stride + reverse",
      features=["views::stride", "views::reverse", "views::take"],
      code=r"""
int main() {
  auto seq = std::views::iota(0, 1000)
    | std::views::stride(7)
    | std::views::reverse
    | std::views::take(50)
    | std::views::transform([](int n) { return n * n % 1009; });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int v : seq) h = fnv(h, std::uint64_t(v));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=19, category="ranges", title="Différences secondes views::adjacent<3>",
      features=["views::adjacent<3>", "views::transform"],
      code=r"""
int main() {
  std::vector<int> v(80);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 15; e = int((x >> 33) % 997); }
  auto d2 = v | std::views::adjacent<3>
               | std::views::transform([](const auto& t) {
                   auto [a, b, c] = t;
                   return c - 2 * b + a;
                 });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int d : d2) h = fnv(h, std::uint64_t(d + 100000));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=20, category="ranges", title="Pipeline ranges::to map + vues composées",
      features=["ranges::to<std::map>", "views::common", "views::transform"],
      code=r"""
int main() {
  auto seq = std::views::iota(1, 300)
    | std::views::transform([](int n) { return std::pair{n % 19, n * n}; });
  auto grouped = seq | std::ranges::to<std::multimap<int, int>>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& [k, v] : grouped) h = fnv(h, std::uint64_t(k) ^ (std::uint64_t(v) << 11));
  auto cnt = grouped | std::views::keys
                     | std::views::common
                     | std::ranges::to<std::vector<int>>();
  std::cout << "h=" << fnv(h, cnt.size()) << "\n";
}
"""),
 # ---------------- Algorithmes ranges ----------------
 dict(id=21, category="algorithmes", title="Tri ranges avec projections",
      features=["ranges::sort", "ranges::stable_sort", "projections"],
      code=r"""
struct Item { int key; int id; std::uint64_t payload; };
int main() {
  std::vector<Item> v(300);
  std::uint64_t x = K;
  for (int i = 0; i < 300; ++i) {
    x = x * 6364136223846793005ULL + 17;
    v[i] = {int((x >> 32) % 37), i, x};
  }
  std::ranges::stable_sort(v, {}, &Item::key);
  std::uint64_t h = 0x811c9dc5ULL;
  for (const auto& e : v) h = fnv(h, e.payload ^ std::uint64_t(e.id));
  std::ranges::sort(v, std::greater<>{}, &Item::id);
  for (const auto& e : v) h = fnv(h, std::uint64_t(e.key));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=22, category="algorithmes", title="Médiane ranges::nth_element",
      features=["ranges::nth_element", "ranges::is_sorted", "ranges::minmax"],
      code=r"""
int main() {
  std::vector<int> v(501);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 19; e = int((x >> 32) % 10000); }
  auto mid = v.begin() + 250;
  std::ranges::nth_element(v, mid);
  int med = *mid;
  auto [mn, mx] = std::ranges::minmax(v);
  std::ranges::sort(v);
  bool sorted = std::ranges::is_sorted(v);
  std::cout << "h=" << fnv(fnv(fnv(0x811c9dc5ULL, med), std::uint64_t(mx - mn)), sorted) << "\n";
}
"""),
 dict(id=23, category="algorithmes", title="Opérations ensemblistes ranges",
      features=["ranges::set_intersection", "set_difference", "set_union"],
      code=r"""
int main() {
  std::vector<int> a(200), b(200);
  std::uint64_t x = K;
  for (int& e : a) { x = x * 6364136223846793005ULL + 21; e = int((x >> 32) % 300); }
  for (int& e : b) { x = x * 6364136223846793005ULL + 23; e = int((x >> 32) % 300); }
  std::ranges::sort(a); a.erase(std::ranges::unique(a).begin(), a.end());
  std::ranges::sort(b); b.erase(std::ranges::unique(b).begin(), b.end());
  std::vector<int> i, d, u;
  std::ranges::set_intersection(a, b, std::back_inserter(i));
  std::ranges::set_difference(a, b, std::back_inserter(d));
  std::ranges::set_union(a, b, std::back_inserter(u));
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : i) h = fnv(h, e);
  for (int e : d) h = fnv(h, e ^ 0x111);
  for (int e : u) h = fnv(h, e ^ 0x222);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=24, category="algorithmes", title="Rotation et décalages ranges",
      features=["ranges::rotate", "ranges::shift_left", "ranges::shift_right"],
      code=r"""
int main() {
  std::vector<int> v(120);
  std::iota(v.begin(), v.end(), 0);
  std::ranges::rotate(v, v.begin() + 37);
  auto tail = std::ranges::shift_left(v, 20);
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto it = tail.begin(); it != v.end(); ++it) h = fnv(h, std::uint64_t(*it));
  std::ranges::shift_right(v, 15);
  for (int e : v) h = fnv(h, std::uint64_t(e + 7));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=25, category="algorithmes", title="Nettoyage remove/unique/erase",
      features=["ranges::remove", "ranges::unique", "ranges::remove_if"],
      code=r"""
int main() {
  std::vector<int> v(600);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 25; e = int((x >> 32) % 29); }
  v.erase(std::ranges::remove(v, 0).begin(), v.end());
  std::ranges::sort(v);
  v.erase(std::ranges::unique(v).begin(), v.end());
  v.erase(std::ranges::remove_if(v, [](int n) { return n % 3 == 0; }).begin(), v.end());
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : v) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << fnv(h, v.size()) << "\n";
}
"""),
 dict(id=26, category="algorithmes", title="Recherche dichotomique ranges",
      features=["ranges::lower_bound", "upper_bound", "equal_range", "binary_search"],
      code=r"""
int main() {
  std::vector<int> v(400);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 27; e = int((x >> 32) % 800); }
  std::ranges::sort(v);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int q = 0; q < 100; ++q) {
    auto lo = std::ranges::lower_bound(v, q * 8);
    auto hi = std::ranges::upper_bound(v, q * 8);
    auto [f, l] = std::ranges::equal_range(v, q * 8);
    h = fnv(h, std::uint64_t(lo - v.begin()));
    h = fnv(h, std::uint64_t(hi - lo));
    h = fnv(h, std::uint64_t(l - f));
    h = fnv(h, std::ranges::binary_search(v, q * 8));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=27, category="algorithmes", title="minmax_element + projections",
      features=["ranges::minmax_element", "ranges::minmax", "projections"],
      code=r"""
struct P { int x; int y; };
int main() {
  std::vector<P> v(250);
  std::uint64_t x = K;
  for (auto& e : v) {
    x = x * 6364136223846793005ULL + 29;
    e = {int((x >> 32) % 1000), int((x >> 16) % 997)};
  }
  auto [lo, hi] = std::ranges::minmax_element(v, {}, &P::y);
  auto [a, b] = std::ranges::minmax(v, [](const P& l, const P& r) { return l.x < r.x; });
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::uint64_t(lo->y) ^ (std::uint64_t(hi->y) << 10));
  h = fnv(h, std::uint64_t(a.x) ^ (std::uint64_t(b.x) << 10));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=28, category="algorithmes", title="partial_sort + count_if + transform",
      features=["ranges::partial_sort", "ranges::count_if", "ranges::transform"],
      code=r"""
int main() {
  std::vector<int> v(350);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 31; e = int((x >> 33) % 5000); }
  std::ranges::partial_sort(v, v.begin() + 12, std::greater<>{});
  std::vector<int> sq(12);
  std::ranges::transform(v.begin(), v.begin() + 12, sq.begin(), [](int n) { return n * n; });
  auto c = std::ranges::count_if(v, [](int n) { return n % 7 == 0; });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : sq) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << fnv(h, std::uint64_t(c)) << "\n";
}
"""),
 dict(id=29, category="algorithmes", title="copy_if + zip transformation",
      features=["ranges::copy_if", "views::zip", "ranges::transform"],
      code=r"""
int main() {
  auto src = std::views::iota(0, 400) | std::ranges::to<std::vector<int>>();
  std::vector<int> dst;
  std::ranges::copy_if(src, std::back_inserter(dst), [](int n) {
    return std::popcount(std::uint32_t(n)) % 2 == 0;
  });
  std::vector<int> out(dst.size());
  std::ranges::transform(std::views::zip(dst, out), out.begin(), [](const auto& p) {
    auto [a, b] = p; return a ^ (a >> 3);
  });
  std::uint64_t h = 0x811c9dc5ULL;
  for (int e : out) h = fnv(h, std::uint64_t(e));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=30, category="algorithmes", title="Préfixes/suffixes C++23 ranges",
      features=["ranges::starts_with", "ends_with", "contains", "find_last"],
      code=r"""
int main() {
  std::vector<int> v(200);
  std::uint64_t x = K;
  for (int& e : v) { x = x * 6364136223846793005ULL + 33; e = int((x >> 32) % 50); }
  std::vector<int> pre{1, 2, 3}, suf{47, 48, 49};
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::ranges::starts_with(v, pre));
  h = fnv(h, std::ranges::ends_with(v, suf));
  h = fnv(h, std::ranges::contains(v, 25));
  auto it = std::ranges::find_last(v, 25);
  h = fnv(h, std::uint64_t(it.begin() - v.begin()));
  auto sub = std::ranges::search(v, pre);
  h = fnv(h, std::uint64_t(sub.begin() - v.begin()));
  std::cout << "h=" << h << "\n";
}
"""),
 # ---------------- Chaînes & formatage ----------------
 dict(id=31, category="chaines", title="std::format largeur/précision/alignement",
      features=["std::format", "format specs", "formatted_size"],
      code=r"""
int main() {
  std::string s;
  for (int i = 0; i < 30; ++i) {
    s += std::format("{:>6}|{:<6}|{:^6}|{:#08x}|{:.4f}\n",
                     i, i * i, i * 3, unsigned(i * 7919), 1.0 / (i + 1));
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : s) h = fnv(h, std::uint8_t(c));
  h = fnv(h, std::formatted_size("{:>10}", 42));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=32, category="chaines", title="std::println multi-types",
      features=["std::println", "std::format_string"],
      code=r"""
template <typename... Ts>
void emit(std::format_string<Ts...> fmt, Ts&&... args) {
  std::println(fmt, std::forward<Ts>(args)...);
}
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 12; ++i) {
    auto v = fnv(K, std::uint64_t(i));
    emit("row={:03d} val={:x} ratio={:.3f}", i, v, double(i) / 11.0);
    h = fnv(h, v);
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=33, category="chaines", title="resize_and_overwrite C++23",
      features=["std::string::resize_and_overwrite", "charconv"],
      code=r"""
int main() {
  std::string s;
  for (int i = 0; i < 50; ++i) {
    s.resize_and_overwrite(64, [i](char* p, std::size_t n) {
      auto [ptr, ec] = std::to_chars(p, p + n, i * 1000003LL);
      return std::size_t(ptr - p);
    });
  }
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : s) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << fnv(h, s.size()) << "\n";
}
"""),
 dict(id=34, category="chaines", title="Allers-retours std::to_chars/from_chars",
      features=["std::to_chars", "std::from_chars", "chars_format"],
      code=r"""
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  char buf[64];
  for (int i = 1; i < 200; ++i) {
    double x = 1.0 / double(i) + double(i) * 0.125;
    auto [p, ec] = std::to_chars(buf, buf + sizeof(buf), x, std::chars_format::scientific, 12);
    double y = 0.0;
    auto [q, ec2] = std::from_chars(buf, p, y, std::chars_format::scientific);
    if (ec == std::errc{} && ec2 == std::errc{})
      h = fnv(h, std::bit_cast<std::uint64_t>(y));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=35, category="chaines", title="ranges::to<std::string> depuis vues",
      features=["ranges::to<std::string>", "views::transform", "views::filter"],
      code=r"""
int main() {
  auto text = std::views::iota(32, 127)
    | std::views::filter([](int c) { return (c % 3) != 0; })
    | std::views::transform([](int c) { return char(c); })
    | std::ranges::to<std::string>();
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : text) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=36, category="chaines", title="CSV views::split + join_with",
      features=["views::split", "views::join_with", "views::transform"],
      code=r"""
int main() {
  std::string csv = "12,34,56;7,89,10;111,22,33;4,5,6";
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto row : csv | std::views::split(';')) {
    int acc = 0;
    for (auto field : row | std::views::split(',')) {
      int v = 0;
      for (char c : field) v = v * 10 + (c - '0');
      acc = acc * 31 + v;
    }
    h = fnv(h, std::uint64_t(acc));
  }
  auto joined = std::views::iota(1, 8)
    | std::views::transform([](int i) { return std::to_string(i); })
    | std::views::join_with(':');
  for (char c : joined) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=37, category="chaines", title="format_string compilé + escape",
      features=["std::format_string", "std::vformat", ":?"],
      code=r"""
int main() {
  auto fmt = std::format_string<int, std::string_view>("n={:04d} s={:?}");
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) {
    auto s = std::format(fmt, int(i), std::string_view("a\tb\"c"));
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=38, category="chaines", title="std::string_view + views::join",
      features=["std::string_view", "views::join", "views::transform"],
      code=r"""
int main() {
  std::vector<std::string_view> words{"alpha", "beta", "gamma", "delta", "eps"};
  auto joined = words | std::views::transform([](std::string_view w) {
                    return w | std::views::transform([](char c) { return char(c - 32); });
                  }) | std::views::join;
  std::uint64_t h = 0x811c9dc5ULL;
  for (char c : joined) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=39, category="chaines", title="Formatage personnalisé C++23",
      features=["std::formatter", "custom type", "std::format"],
      code=r"""
struct Coord { int x, y; };
template <> struct std::formatter<Coord> {
  constexpr auto parse(auto& ctx) { return ctx.begin(); }
  auto format(const Coord& c, auto& ctx) const {
    return std::format_to(ctx.out(), "({:+04d},{:+04d})", c.x, c.y);
  }
};
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 15; ++i) {
    auto s = std::format("{}", Coord{i * 7 - 30, i * i % 41});
    for (char c : s) h = fnv(h, std::uint8_t(c));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=40, category="chaines", title="istringstream + std::format_to_n",
      features=["std::format_to_n", "std::ostringstream", "std::string_view"],
      code=r"""
int main() {
  char buf[128];
  std::ostringstream os;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 40; ++i) {
    auto [ptr, n] = std::format_to_n(buf, sizeof(buf) - 1, "{:.5e}", double(i) * 1.234567);
    *ptr = '\0';
    os << std::string_view(buf, std::size_t(n)) << ';';
  }
  for (char c : os.str()) h = fnv(h, std::uint8_t(c));
  std::cout << "h=" << h << "\n";
}
"""),
 # ---------------- Concepts & métaprogrammation ----------------
 dict(id=41, category="concepts", title="Concepts contraints + surcharges",
      features=["concept", "requires", "std::integral", "std::ranges::range"],
      code=r"""
template <typename T>
concept SmallInt = std::integral<T> && sizeof(T) <= 4;
template <typename R>
concept IntRange = std::ranges::range<R> && std::integral<std::ranges::range_value_t<R>>;

template <SmallInt T> constexpr std::uint64_t hash_one(T v) { return std::uint64_t(v) * 3 + 1; }
template <std::integral T> constexpr std::uint64_t hash_one(T v) { return std::uint64_t(v) * 7 + 2; }
template <IntRange R> constexpr std::uint64_t hash_all(const R& r) {
  std::uint64_t h = 0x811c9dc5ULL;
  for (auto&& v : r) h = fnv(h, hash_one(v));
  return h;
}
int main() {
  std::array<int, 8> a{1, 2, 3, 4, 5, 6, 7, 8};
  std::array<std::int64_t, 5> b{10, 20, 30, 40, 50};
  std::cout << "h=" << fnv(hash_all(a), hash_all(b)) << "\n";
}
"""),
 dict(id=42, category="concepts", title="requires expressions composées + noexcept",
      features=["requires expression", "compound requirement", "noexcept"],
      code=r"""
template <typename T>
concept AddableNoexcept = requires(T a, T b) {
  { a + b } noexcept -> std::same_as<T>;
  { a += b } -> std::same_as<T&>;
};
template <typename T> requires AddableNoexcept<T>
T fold_add(std::initializer_list<T> xs) { T s{}; for (T x : xs) s += x; return s; }
int main() {
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, std::uint64_t(fold_add<int>({1,2,3,4,5})));
  h = fnv(h, std::uint64_t(fold_add<double>({1.5,2.5,3.5})));
  std::cout << "h=" << h << " c=" << AddableNoexcept<int> << AddableNoexcept<std::string> << "\n";
}
"""),
 dict(id=43, category="concepts", title="Traits de types C++20/23 en static_assert",
      features=["std::same_as", "derived_from", "invocable", "convertible_to"],
      code=r"""
struct Base { virtual ~Base() = default; virtual int f() const = 0; };
struct Derived : Base { int f() const override { return 7; } };
static_assert(std::derived_from<Derived, Base>);
static_assert(std::invocable<decltype(&Derived::f), const Derived&>);
static_assert(std::convertible_to<Derived*, Base*>);
static_assert(std::same_as<std::remove_cvref_t<const int&>, int>);
int main() {
  Derived d; Base& b = d;
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) h = fnv(h, std::uint64_t(b.f() + i));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=44, category="concepts", title="Dispatch conceptuel type_list",
      features=["concepts", "if constexpr", "type list"],
      code=r"""
template <typename... Ts> struct type_list {};
template <typename T, typename List> struct contains_type;
template <typename T, typename... Ts>
struct contains_type<T, type_list<Ts...>> : std::bool_constant<(std::same_as<T, Ts> || ...)> {};
template <typename T> constexpr int rank() {
  if constexpr (std::same_as<T, char>) return 1;
  else if constexpr (std::same_as<T, short>) return 2;
  else if constexpr (std::same_as<T, int>) return 4;
  else if constexpr (std::same_as<T, std::int64_t>) return 8;
  else return 0;
}
int main() {
  using L = type_list<int, double, char>;
  static_assert(contains_type<int, L>::value);
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, rank<char>() + rank<short>() + rank<int>() + rank<std::int64_t>());
  h = fnv(h, contains_type<double, L>::value + 10 * contains_type<float, L>::value);
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=45, category="concepts", title="common_reference / type_identity",
      features=["std::type_identity_t", "std::common_reference_t", "std::remove_cvref_t"],
      code=r"""
template <typename A, typename B>
using Common = std::common_reference_t<std::remove_cvref_t<A>, std::remove_cvref_t<B>>;
template <typename T>
std::type_identity_t<T> scale(T v, double k) { return T(v * k); }
int main() {
  static_assert(std::same_as<Common<int, double>, double>);
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 1; i < 40; ++i) {
    Common<int, double> c = double(i) / 3.0;
    h = fnv(h, std::bit_cast<std::uint64_t>(c));
    h = fnv(h, std::uint64_t(scale(i, 1.25)));
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=46, category="concepts", title="Concepts variadiques all_same/unique",
      features=["fold expressions", "concepts", "static_assert"],
      code=r"""
template <typename T, typename... Ts>
concept AllSame = (std::same_as<T, Ts> && ...);
template <typename T, typename... Ts>
concept AppearsOnce = ((std::same_as<T, Ts> ? 1 : 0) + ...) == 1;
template <typename... Ts>
concept AllIntegral = (std::integral<Ts> && ...);
template <AllIntegral... Ts>
constexpr std::uint64_t pack_hash(Ts... xs) { return (fnv(0x811c9dc5ULL, std::uint64_t(xs)) + ...); }
int main() {
  static_assert(AllSame<int, int, int>);
  static_assert(!AllSame<int, long>);
  static_assert(AppearsOnce<char, char, int, double>);
  static_assert(AllIntegral<int, short, std::uint64_t>);
  std::cout << "h=" << pack_hash(1, 2, 3, 4, 5, 6, 7) << "\n";
}
"""),
 dict(id=47, category="concepts", title="std::is_scoped_enum + std::to_underlying",
      features=["std::is_scoped_enum", "std::to_underlying", "C++23"],
      code=r"""
enum class Color : unsigned char { red = 3, green = 7, blue = 11 };
enum Legacy { A = 1, B = 2 };
static_assert(std::is_scoped_enum_v<Color>);
static_assert(!std::is_scoped_enum_v<Legacy>);
int main() {
  std::array<Color, 4> cs{Color::red, Color::green, Color::blue, Color::red};
  std::uint64_t h = 0x811c9dc5ULL;
  for (Color c : cs) {
    auto u = std::to_underlying(c);
    static_assert(std::same_as<decltype(u), unsigned char>);
    h = fnv(h, u);
  }
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=48, category="concepts", title="Contraintes sur types de rangs et dimensions",
      features=["std::rank", "std::extent", "std::is_bounded_array", "requires"],
      code=r"""
template <typename T>
concept Matrix2D = std::is_bounded_array_v<T> && std::rank_v<T> == 2
               && std::integral<std::remove_all_extents_t<T>>;
template <Matrix2D M>
constexpr std::uint64_t trace(const M& m) {
  std::uint64_t h = 0;
  for (std::size_t i = 0; i < std::extent_v<M, 0>; ++i) h = fnv(h, std::uint64_t(m[i][i]));
  return h;
}
int main() {
  int m[4][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12},{13,14,15,16}};
  static_assert(Matrix2D<decltype(m)>);
  std::cout << "h=" << trace(m) << "\n";
}
"""),
 dict(id=49, category="concepts", title="Subsumption de concepts (surcharge)",
      features=["concept subsumption", "constrained overloads"],
      code=r"""
template <typename T> concept Num = std::integral<T> || std::floating_point<T>;
template <typename T> concept FloatNum = Num<T> && std::floating_point<T>;
constexpr int classify(Num auto) { return 1; }
constexpr int classify(FloatNum auto) { return 2; }
constexpr int classify(std::integral auto) { return 3; }
int main() {
  static_assert(classify(1) == 3);
  static_assert(classify(1.5) == 2);
  std::uint64_t h = 0x811c9dc5ULL;
  h = fnv(h, classify(42) + classify(3.14f) + classify(2.0));
  std::cout << "h=" << h << "\n";
}
"""),
 dict(id=50, category="concepts", title="Métaprogrammation integral_constant fold",
      features=["std::integral_constant", "static_assert", "compile-time fold"],
      code=r"""
template <std::size_t N>
struct Fact : std::integral_constant<std::uint64_t, N * Fact<N - 1>::value> {};
template <> struct Fact<0> : std::integral_constant<std::uint64_t, 1> {};
template <std::size_t... Is>
constexpr std::uint64_t sum_facts(std::index_sequence<Is...>) {
  return (std::uint64_t{0} + ... + Fact<Is>::value);
}
static_assert(Fact<10>::value == 3628800ULL);
int main() {
  constexpr auto s = sum_facts(std::make_index_sequence<12>{});
  std::uint64_t h = 0x811c9dc5ULL;
  for (int i = 0; i < 20; ++i) h = fnv(h, s ^ std::uint64_t(i));
  std::cout << "h=" << h << "\n";
}
"""),
]
