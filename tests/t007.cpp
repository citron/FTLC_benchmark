// t007 — Évaluateur d'AST std::variant
// Catégorie: conteneurs | C++23: std::variant, std::visit, recursive wrapper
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
#include <expected>
#include <flat_map>
#include <flat_set>
#include <map>
#include <mdspan>
#include <memory>
#include <optional>
#include <set>
#include <variant>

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
