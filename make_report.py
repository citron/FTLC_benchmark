#!/usr/bin/env python3
"""Génère report.html : rapport autonome avec infographies D3.js précises.

Agrège : manifest.json, conformance_O0.json, conformance_O3.json,
bench_cpp.json et benchmark.csv (contrôle C), puis injecte les données et
vendor/d3.min.js dans report_template.html.
"""
import csv
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RES = ROOT / "results"


def load(name, default=None):
    p = RES / name
    return json.loads(p.read_text()) if p.exists() else default


def main():
    manifest = load("manifest.json", [])
    conformance = {}
    for opt in (0, 3):
        d = load(f"conformance_O{opt}.json") or load("conformance.json")
        conformance[str(opt)] = [
            {"opt": opt, **{k: r[k] for k in ("id", "category", "title", "compiler", "status",
                                               "compile_ms", "run_ms", "detail")}}
            for r in d["rows"]
        ] if d else []

    bench = load("bench_cpp.json", {"rows": []})
    c_rows = []
    c_csv = RES / "benchmark.csv"
    if c_csv.exists():
        with c_csv.open() as fh:
            c_rows = list(csv.DictReader(fh))
        for r in c_rows:
            r["opt"] = int(r["opt"])
            r["compile_ms"] = int(r["compile_ms"])
            r["run_ms"] = int(r["run_ms"])

    sources = {m["id"]: (ROOT / m["file"]).read_text() for m in manifest if (ROOT / m["file"]).exists()}
    data = {"manifest": manifest, "conformance": conformance, "bench": bench,
            "c_bench": c_rows, "sources": sources}
    tpl = (ROOT / "report_template.html").read_text()
    d3 = (ROOT / "vendor" / "d3.min.js").read_text()
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("</", "<\\/")
    html = tpl.replace("/*__D3__*/", d3).replace("/*__DATA__*/", payload)
    out = ROOT / "report.html"
    out.write_text(html)
    print(f"Rapport généré : {out} ({out.stat().st_size / 1024:.1f} KiB) — "
          f"{len(manifest)} tests, {len(bench.get('rows', []))} mesures C++23, {len(c_rows)} mesures C")


if __name__ == "__main__":
    main()
