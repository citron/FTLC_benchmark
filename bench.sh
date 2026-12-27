#!/usr/bin/env bash
# Benchmark ftlc vs gcc vs clang (LLVM) : temps de compilation et d'exécution.
set -u

cd "$(dirname "$0")" || exit 1

FTLC_BIN="${FTLC:-$HOME/.ftlc/bin/ftlc}"
GCC_BIN="${GCC:-gcc}"
CLANG_BIN="${CLANG:-clang}"

OPT_LEVELS=("0" "3")
RUNS=3
SOURCES=()

while (($#)); do
  case "$1" in
    -O) OPT_LEVELS=("$2"); shift 2 ;;
    -r) RUNS="$2"; shift 2 ;;
    -h|--help)
      sed -n '2,6p' README.md
      echo "Usage: $0 [-O niveau] [-r repetitions] [fichier.c ...]"
      exit 0 ;;
    *) SOURCES+=("$1"); shift ;;
  esac
done

if ((${#SOURCES[@]} == 0)); then
  mapfile -t SOURCES < <(find src -maxdepth 1 -type f -name '*.c' | sort)
fi

COMPILERS=()
for pair in "ftlc:$FTLC_BIN" "gcc:$GCC_BIN" "clang:$CLANG_BIN"; do
  name="${pair%%:*}"
  bin="${pair#*:}"
  if command -v "$bin" >/dev/null 2>&1; then
    COMPILERS+=("$name:$bin")
  else
    echo "Attention : $name introuvable ($bin), ignoré" >&2
  fi
done

mkdir -p results bin
CSV=results/benchmark.csv
echo "source,compiler,opt,compile_ms,run_ms,checksum" > "$CSV"

now_ms() { date +%s%3N; }

declare -A REFERENCE=()

for src in "${SOURCES[@]}"; do
  base="$(basename "$src" .c)"
  echo "=== $src ==="
  printf "%-8s %-3s %10s %10s  %s\n" "compil." "opt" "compile_ms" "run_ms" "checksum"

  for opt in "${OPT_LEVELS[@]}"; do
    for pair in "${COMPILERS[@]}"; do
      name="${pair%%:*}"
      bin="${pair#*:}"
      out="bin/${base}_${name}_O${opt}"

      # ftlc accepte -O0/-O3 ; gcc/clang aussi.
      t0=$(now_ms)
      if ! "$bin" "-O${opt}" -o "$out" "$src" 2>"bin/${base}_${name}_O${opt}.log"; then
        printf "%-8s %-3s %10s %10s  ERREUR (voir %s)\n" "$name" "$opt" "-" "-" "bin/${base}_${name}_O${opt}.log"
        continue
      fi
      t1=$(now_ms)
      compile_ms=$((t1 - t0))

      # Premier lancement pour le checksum, puis RUNS mesures.
      checksum=$("$out" | sha256sum | cut -c1-12)
      if [[ -z "${REFERENCE[$base]:-}" ]]; then
        REFERENCE[$base]="$checksum"
      elif [[ "$checksum" != "${REFERENCE[$base]}" ]]; then
        checksum="$checksum (!)"
      fi

      total_ms=0
      for ((i = 0; i < RUNS; i++)); do
        s=$(now_ms)
        "$out" > /dev/null
        e=$(now_ms)
        total_ms=$((total_ms + e - s))
      done
      run_ms=$((total_ms / RUNS))

      printf "%-8s %-3s %10d %10d  %s\n" "$name" "$opt" "$compile_ms" "$run_ms" "$checksum"
      printf '%s,%s,%s,%d,%d,%s\n' "$src" "$name" "$opt" "$compile_ms" "$run_ms" "${checksum/ (!)/}" >> "$CSV"
    done
  done
done

echo
echo "Résultats CSV : $CSV"
echo "Versions : $("$FTLC_BIN" --version 2>/dev/null) | $(gcc --version | head -1) | $(clang --version | head -1)"
