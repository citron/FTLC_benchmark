#!/usr/bin/env python3
"""Vérificateur de conformité C++23 : gcc (g++) vs clang (clang++) vs ftlc.

Oracle : g++ -std=c++23 -O0. Un test est valide uniquement si clang++ produit
la même sortie que g++ ; ftlc est ensuite comparé à cet oracle commun.
"""
import argparse
import csv
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RES = ROOT / "results"
BUILD = ROOT / "bin" / "conformance"
BUILD.mkdir(parents=True, exist_ok=True)
RES.mkdir(exist_ok=True)

COMPILERS = {
    "gcc": os.environ.get("GCC", "g++"),
    "clang": os.environ.get("CLANG", "clang++"),
    "ftlc": os.environ.get("FTLC", str(Path.home() / ".ftlc/bin/ftlc")),
}

FIELDS = ["id", "file", "category", "title", "compiler", "status",
          "compile_ms", "run_ms", "detail"]


def run_cmd(cmd, timeout=60):
    t0 = time.perf_counter()
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, errors="replace")
    except subprocess.TimeoutExpired:
        return None, None, int((time.perf_counter() - t0) * 1000), "timeout"
    return p.returncode, p, int((time.perf_counter() - t0) * 1000), ""


def compile_and_run(name, bin_path, src, opt, timeout=60):
    exe = BUILD / bin_path
    cmd = [COMPILERS[name], f"-std=c++23", f"-O{opt}", "-o", str(exe), str(src)]
    if name in ("gcc", "clang"):
        cmd.append("-pthread")
    elif name == "ftlc":
        cmd.extend(["-pthread", "--cache=off"])
    rc, p, ms, err = run_cmd(cmd, timeout)
    if rc != 0 or err:
        detail = (p.stderr.strip().splitlines()[0] if p and p.stderr.strip() else err or "compile error")
        return {"status": "compile_fail", "compile_ms": ms, "run_ms": 0, "detail": detail[:300], "output": None}
    t0 = time.perf_counter()
    try:
        r = subprocess.run([str(exe)], capture_output=True, text=True, timeout=timeout, errors="replace")
    except subprocess.TimeoutExpired:
        return {"status": "run_fail", "compile_ms": ms, "run_ms": int((time.perf_counter() - t0) * 1000),
                "detail": "run timeout", "output": None}
    run_ms = int((time.perf_counter() - t0) * 1000)
    if r.returncode != 0:
        return {"status": "run_fail", "compile_ms": ms, "run_ms": run_ms,
                "detail": f"exit {r.returncode}: {r.stderr.strip()[:200]}", "output": None}
    return {"status": "ok", "compile_ms": ms, "run_ms": run_ms, "detail": "", "output": r.stdout.strip()}


def check_one(spec, opt):
    src = ROOT / spec["file"]
    tid = spec["id"]
    rows = []
    results = {}
    for name in ("gcc", "clang", "ftlc"):
        res = compile_and_run(name, f"t{tid:03d}_{name}", src, opt)
        results[name] = res
        rows.append({k: spec[k] for k in ("id", "file", "category", "title")} |
                    {"compiler": name, "status": res["status"],
                     "compile_ms": res["compile_ms"], "run_ms": res["run_ms"],
                     "detail": res["detail"]})
    g, c, f = results["gcc"], results["clang"], results["ftlc"]
    oracle = g["output"] if g["status"] == "ok" else None
    valid = oracle is not None and c["status"] == "ok" and c["output"] == oracle
    if not valid:
        for r in rows:
            if r["status"] == "ok":
                r["status"] = "invalid_test"
                r["detail"] = "gcc/clang disagree or failed"
    elif f["status"] == "ok":
        if f["output"] == oracle:
            f["status"] = "pass"
            f["detail"] = "oracle matched"
        else:
            f["status"] = "output_mismatch"
            f["detail"] = f"got {f['output'][:80]!r} vs {oracle[:80]!r}"
        rows[-1]["status"] = f["status"]
        rows[-1]["detail"] = f["detail"]
    return rows, valid


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-O", dest="opt", type=int, default=0, choices=[0, 1, 2, 3], help="niveau d'optimisation")
    ap.add_argument("--only", type=str, default="", help="filtre: ids (1,2,5-10) ou catégorie")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--tag", type=str, default="", help="suffixe des fichiers de résultats (ex: O3)")
    args = ap.parse_args()

    manifest = json.loads((RES / "manifest.json").read_text())
    if args.only:
        parts = args.only.split(",")
        keep = set()
        for part in parts:
            if "-" in part:
                a, b = part.split("-", 1)
                keep.update(range(int(a), int(b) + 1))
            elif part.isdigit():
                keep.add(int(part))
        manifest = [m for m in manifest
                    if m["id"] in keep or m["category"] == args.only]

    print(f"Conformité C++23 — {len(manifest)} tests, -O{args.opt}, "
          f"oracle=g++ {subprocess.check_output(['g++','--version'],text=True).splitlines()[0]}")
    all_rows = []
    valid_tests = 0
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = {pool.submit(check_one, spec, args.opt): spec for spec in manifest}
        for n, fut in enumerate(as_completed(futs), 1):
            spec = futs[fut]
            rows, valid = fut.result()
            all_rows.extend(rows)
            if valid:
                valid_tests += 1
            if n % 10 == 0 or n == len(manifest):
                print(f"  {n}/{len(manifest)} vérifiés ({valid_tests} oracles valides)", flush=True)

    all_rows.sort(key=lambda r: (r["id"], ["gcc", "clang", "ftlc"].index(r["compiler"])))
    suffix = f"_{args.tag}" if args.tag else ""
    with (RES / f"conformance{suffix}.csv").open("w", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS)
        w.writeheader()
        w.writerows(all_rows)

    summary = {}
    for name in COMPILERS:
        rs = [r for r in all_rows if r["compiler"] == name]
        counts = {}
        for r in rs:
            counts[r["status"]] = counts.get(r["status"], 0) + 1
        summary[name] = {
            "total": len(rs), "counts": counts,
            "pass_rate": round(100.0 * (counts.get("pass", 0) + counts.get("ok", 0)) / max(1, len(rs)), 2),
        }
    (RES / f"conformance{suffix}.json").write_text(json.dumps({
        "opt": args.opt, "oracle": "g++ -std=c++23",
        "valid_tests": valid_tests, "summary": summary, "rows": all_rows,
    }, indent=2, ensure_ascii=False))

    print("\nRésumé :")
    for name, s in summary.items():
        print(f"  {name:6s}: {s['counts']} ({s['pass_rate']} %)")
    bad = [r for r in all_rows if r["status"] == "invalid_test"]
    if bad:
        print(f"\nTests invalides (gcc/clang en désaccord) : {len(bad)//3}")
        for r in bad[:15]:
            if r["compiler"] == "gcc":
                print(f"  t{r['id']:03d}: {r['detail']}")


if __name__ == "__main__":
    main()
