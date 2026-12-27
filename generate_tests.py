#!/usr/bin/env python3
"""Génère 100 tests C++23 complexes dans tests/ et un manifeste JSON."""
import json
from pathlib import Path
from testspecs_a import SPECS_A
from testspecs_b import SPECS_B

ROOT = Path(__file__).resolve().parent
TESTS = ROOT / "tests"
TESTS.mkdir(exist_ok=True)

COMMON = """\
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
"""

EXTRA = {
    "conteneurs": "#include <expected>\n#include <flat_map>\n#include <flat_set>\n#include <map>\n#include <mdspan>\n#include <memory>\n#include <optional>\n#include <set>\n#include <variant>\n",
    "ranges": "#include <deque>\n#include <list>\n#include <map>\n#include <numeric>\n#include <set>\n",
    "algorithmes": "#include <numeric>\n#include <set>\n",
    "chaines": "#include <charconv>\n#include <format>\n#include <iomanip>\n#include <print>\n#include <sstream>\n",
    "concepts": "#include <concepts>\n#include <type_traits>\n",
    "templates": "#include <concepts>\n",
    "constexpr": "#include <array>\n#include <format>\n#include <numeric>\n#include <string>\n#include <vector>\n",
    "coroutines": "#include <coroutine>\n#include <memory>\n",
    "concurrence": "#include <atomic>\n#include <deque>\n#include <flat_map>\n#include <barrier>\n#include <chrono>\n#include <execution>\n#include <future>\n#include <latch>\n#include <mutex>\n#include <semaphore>\n#include <stop_token>\n#include <thread>\n",
    "numerique": "#include <charconv>\n#include <cmath>\n#include <complex>\n#include <numbers>\n#include <random>\n#include <stdfloat>\n",
}

specs = SPECS_A + SPECS_B
assert len(specs) == 100, f"expected 100 specs, got {len(specs)}"
assert len({s["id"] for s in specs}) == 100

manifest = []
for s in specs:
    i = s["id"]
    cat = s["category"]
    fname = f"t{i:03d}.cpp"
    header = (f"// t{i:03d} — {s['title']}\n"
              f"// Catégorie: {cat} | C++23: {', '.join(s['features'])}\n")
    content = header + COMMON + EXTRA.get(cat, "") + "\n" + s["code"].strip() + "\n"
    (TESTS / fname).write_text(content, encoding="utf-8")
    manifest.append({
        "id": i, "file": f"tests/{fname}", "title": s["title"],
        "category": cat, "features": s["features"],
        "lines": len(content.splitlines()),
    })

(ROOT / "results" / "manifest.json").write_text(
    json.dumps(manifest, indent=2, ensure_ascii=False), encoding="utf-8")
print(f"Généré {len(manifest)} tests C++23 dans {TESTS}")
