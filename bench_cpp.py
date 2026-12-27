#!/usr/bin/env python3
"""Benchmark complet des 100 tests C++23 : ftlc vs gcc (g++) vs clang (clang++).

Pour chaque test et chaque niveau d'optimisation (-O0, -O3), on mesure :
  - le temps de compilation (médiane de N compilations à cache froid pour ftlc),
  - le temps d'exécution (médiane de M exécutions),
  - la taille du binaire,
  - le checksum SHA-256 de la sortie, comparé à l'oracle g++ -std=c++23 -O0.

Résultats : results/bench_cpp.json et results/bench_cpp.csv.
"""
import argparse
import csv
import hashlib
import json
import os
import platform
import statistics
import subprocess
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RES = ROOT / "results"
BUILD = ROOT / "bin" / "bench"
BUILD.mkdir(parents=True, exist_ok=True)
RES.mkdir(exist_ok=True)

COMPILERS = {
    "ftlc": os.environ.get("FTLC", str(Path.home() / ".ftlc/bin/ftlc")),
    "gcc": os.environ.get("GCC", "g++"),
    "clang": os.environ.get("CLANG", "clang++"),
}
ORDER = ("ftlc", "gcc", "clang")
FIELDS = ["id", "category", "title", "opt", "compiler", "lines",
          "compile_median_ms", "compile_min_ms", "compile_max_ms",
          "run_median_ms", "run_min_ms", "binary_bytes",
          "checksum", "match", "status", "detail"]


def version_of(exe):
    for flag in ("--version", "-version"):
        try:
            p = subprocess.run([exe, flag], capture_output=True, text=True, timeout=10)
            if p.returncode == 0:
                return (p.stdout or p.stderr).strip().splitlines()[0]
        except Exception:
            pass
    return "inconnue"


def median(vals):
    return round(statistics.median(vals), 3) if vals else 0.0


def build_cmd(name, src, opt, exe):
    cmd = [COMPILERS[name], "-std=c++23", f"-O{opt}", "-pthread"]
    if name == "ftlc":
        cmd.append("--cache=off")
    cmd += ["-o", str(exe), str(src)]
    return cmd


def measure_compile(name, src, opt, exe, reps):
    times, err = [], ""
    for _ in range(reps):
        t0 = time.perf_counter()
        try:
            p = subprocess.run(build_cmd(name, src, opt, exe),
                               capture_output=True, text=True, timeout=90, errors="replace")
            ms = (time.perf_counter() - t0) * 1000
        except subprocess.TimeoutExpired:
            return [], "compile timeout"
        if p.returncode != 0:
            err = p.stderr.strip().splitlines()[0][:300] if p.stderr.strip() else "compile error"
            return [], err
        times.append(round(ms, 3))
    return times, ""


def measure_run(exe, reps, oracle):
    times, outs, err = [], [], ""
    for _ in range(reps):
        t0 = time.perf_counter()
        try:
            p = subprocess.run([str(exe)], capture_output=True, text=True, timeout=60, errors="replace")
            ms = (time.perf_counter() - t0) * 1000
        except subprocess.TimeoutExpired:
            return [], "", "run timeout"
        if p.returncode != 0:
            err = p.stderr.strip().splitlines()[0][:300] if p.stderr.strip() else f"exit {p.returncode}"
            return [], "", err
        times.append(round(ms, 3))
        outs.append(hashlib.sha256(p.stdout.encode()).hexdigest()[:12])
    digest = outs[0] if len(set(outs)) == 1 else "NON_DETERMINISTE"
    match = (oracle is None) or (digest == oracle)
    return times, digest, ("sortie non déterministe" if digest == "NON_DETERMINISTE" else "")


def bench_one(spec, opt, compiles, runs, oracle):
    tid, src = spec["id"], ROOT / spec["file"]
    out = []
    for name in ORDER:
        exe = BUILD / f"t{tid:03d}_O{opt}_{name}_{os.getpid()}.exe"
        try:
            ct, err = measure_compile(name, src, opt, exe, compiles)
            if not ct:
                out.append({"id": tid, "category": spec["category"], "title": spec["title"],
                            "opt": opt, "compiler": name, "lines": spec["lines"],
                            "compile_median_ms": None, "compile_min_ms": None, "compile_max_ms": None,
                            "run_median_ms": None, "run_min_ms": None, "binary_bytes": None,
                            "checksum": "", "match": False, "status": "compile_fail", "detail": err})
                continue
            rt, digest, run_err = measure_run(exe, runs, oracle)
            if not rt:
                out.append({"id": tid, "category": spec["category"], "title": spec["title"],
                            "opt": opt, "compiler": name, "lines": spec["lines"],
                            "compile_median_ms": median(ct), "compile_min_ms": min(ct),
                            "compile_max_ms": max(ct), "run_median_ms": None, "run_min_ms": None,
                            "binary_bytes": exe.stat().st_size if exe.exists() else None,
                            "checksum": "", "match": False, "status": "run_fail", "detail": run_err})
                continue
            out.append({"id": tid, "category": spec["category"], "title": spec["title"],
                        "opt": opt, "compiler": name, "lines": spec["lines"],
                        "compile_median_ms": median(ct), "compile_min_ms": min(ct),
                        "compile_max_ms": max(ct), "run_median_ms": median(rt),
                        "run_min_ms": min(rt),
                        "binary_bytes": exe.stat().st_size if exe.exists() else None,
                        "checksum": digest, "match": digest == oracle,
                        "status": "ok" if digest == oracle else "output_mismatch",
                        "detail": run_err})
        finally:
            if exe.exists():
                exe.unlink()
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-O", "--opts", default="0,3", help="niveaux d'optimisation (ex: 0,3)")
    ap.add_argument("--compiles", type=int, default=3, help="répétitions de compilation")
    ap.add_argument("--runs", type=int, default=5, help="répétitions d'exécution")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--only", default="", help="filtre ids (1,2,5-10) ou catégorie")
    args = ap.parse_args()
    opts = [int(x) for x in args.opts.split(",")]
    manifest = json.loads((RES / "manifest.json").read_text())
    if args.only:
        keep = set()
        for part in args.only.split(","):
            if "-" in part:
                a, b = part.split("-", 1)
                keep.update(range(int(a), int(b) + 1))
            elif part.isdigit():
                keep.add(int(part))
        manifest = [m for m in manifest if m["id"] in keep or m["category"] == args.only]

    # Oracle de référence unique : g++ -std=c++23 -O0 (compilé une fois par test).
    def make_oracle(spec):
        exe = BUILD / f"oracle_t{spec['id']:03d}.exe"
        try:
            p = subprocess.run(build_cmd("gcc", ROOT / spec["file"], 0, exe),
                               capture_output=True, text=True, timeout=90)
            if p.returncode != 0:
                raise RuntimeError(f"Oracle failed on t{spec['id']:03d}: {p.stderr[:300]}")
            r = subprocess.run([str(exe)], capture_output=True, text=True, timeout=60)
            return spec["id"], hashlib.sha256(r.stdout.encode()).hexdigest()[:12]
        finally:
            exe.unlink(missing_ok=True)

    oracles = {}
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for tid, digest in pool.map(make_oracle, manifest):
            oracles[tid] = digest

    tasks = [(spec, opt) for spec in manifest for opt in opts]
    total = len(tasks) * len(ORDER)
    print(f"Benchmark C++23 — {len(manifest)} tests × {len(opts)} niveaux × {len(ORDER)} compilateurs "
          f"= {total} mesures ({args.compiles} compilations, {args.runs} exécutions / mesure)", flush=True)
    print(f"Système : {platform.machine()} · {os.cpu_count()} cœurs · {platform.platform()}", flush=True)
    for name in ORDER:
        print(f"  {name:6s}: {version_of(COMPILERS[name])}", flush=True)

    rows = []
    done = 0
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = {pool.submit(bench_one, spec, opt, args.compiles, args.runs, oracles[spec["id"]]): (spec, opt)
                for spec, opt in tasks}
        for fut in as_completed(futs):
            rows.extend(fut.result())
            done += 1
            if done % 20 == 0 or done == len(tasks):
                print(f"  {done}/{len(tasks)} couples test×-O terminés", flush=True)

    rows.sort(key=lambda r: (r["id"], r["opt"], ORDER.index(r["compiler"])))
    with (RES / "bench_cpp.csv").open("w", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS)
        w.writeheader()
        w.writerows(rows)

    meta = {
        "date_utc": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "platform": platform.platform(), "machine": platform.machine(),
        "cpu_count": os.cpu_count(), "opts": opts,
        "compile_reps": args.compiles, "run_reps": args.runs,
        "jobs": args.jobs,
        "oracle": "g++ -std=c++23 -O0 (SHA-256 tronqué à 12 hex)",
        "versions": {name: version_of(COMPILERS[name]) for name in ORDER},
        "flags": {name: build_cmd(name, "SRC", 0, "OUT")[:-2] for name in ORDER},
        "rows": rows,
    }
    (RES / "bench_cpp.json").write_text(json.dumps(meta, indent=2, ensure_ascii=False))

    bad = [r for r in rows if r["status"] != "ok"]
    print(f"\n{len(rows)} mesures — {len(bad)} anomalies")
    for r in bad[:20]:
        print(f"  t{r['id']:03d} -O{r['opt']} {r['compiler']:6s} {r['status']}: {r['detail']}")
    for opt in opts:
        sub = [r for r in rows if r["opt"] == opt and r["status"] == "ok"]
        print(f"  -O{opt} : " + " · ".join(
            f"{c} comp={median([r['compile_median_ms'] for r in sub if r['compiler']==c]):.1f} ms "
            f"run={median([r['run_median_ms'] for r in sub if r['compiler']==c]):.2f} ms"
            for c in ORDER))
    print("Résultats : results/bench_cpp.json, results/bench_cpp.csv")


if __name__ == "__main__":
    main()
