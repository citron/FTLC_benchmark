# Benchmark : ftlc vs GCC vs LLVM (clang) — 100 tests C++23

Répertoire de travail pour comparer **ftlc**, **GCC** et **LLVM/clang** sur :
- un vérificateur de conformité **C++23** à oracle double (`g++` + `clang++`),
- un benchmark complet de **100 tests C++23 complexes** (compilation, exécution, taille binaire, sortie),
- un contrôle C sur 3 programmes de référence,
- un **rapport HTML autonome** avec infographies **D3.js** aux valeurs exactes (`report.html`).

## Contenu

| Fichier | Rôle |
| ------- | ---- |
| `report.html` | Rapport HTML autonome (D3.js 7.9.0 embarqué, données intégrées) |
| `make_report.py` | Génère `report.html` depuis les résultats JSON/CSV et `report_template.html` |
| `report_template.html` | Structure, CSS et graphiques D3.js du rapport |
| `generate_tests.py`, `testspecs_a.py`, `testspecs_b.py` | Génèrent les 100 tests `tests/t001.cpp`…`t100.cpp` et `results/manifest.json` |
| `conformance.py` | Vérificateur de conformité C++23 (oracle `g++ ≡ clang++`, comparaison `ftlc`) |
| `bench_cpp.py` | Benchmark des 100 tests × `-O0`/`-O3` × 3 compilateurs (médianes répétées) |
| `bench.sh` | Benchmark C initial (`src/*.c`) |
| `src/` | 3 programmes C (`fib.c`, `sieve.c`, `matrix.c`) |
| `tests/` | 100 programmes C++23 (10 catégories × 10 tests) |
| `vendor/d3.min.js` | D3.js 7.9.0 local (rapport hors ligne) |
| `results/` | `manifest.json`, `conformance_O0/O3.json|csv`, `bench_cpp.json|csv`, `benchmark.csv` |

## Catégories de tests (10 × 10)

`conteneurs`, `ranges`, `algorithmes`, `chaines`, `concepts`, `templates`,
`constexpr`, `coroutines`, `concurrence`, `numerique`.

Chaque test imprime une empreinte déterministe (`stdout`), comparée par SHA-256
tronqué à 12 caractères hexadécimaux.

## Compilateurs utilisés

| Nom | Binaire | Variable d'override |
| --- | ------- | ------------------- |
| ftlc | `~/.ftlc/bin/ftlc` (`ftlc 0.4.28 (x64-linux)`) | `FTLC` |
| gcc | `g++` (`GCC 16.2.1`) — `gcc` seul ne lie pas libstdc++ | `GCC` |
| clang | `clang++` (`clang 23.1.5`) | `CLANG` |

`ftlc` n'étant pas dans le `PATH`, les scripts le détectent automatiquement.

## Protocole

1. **Conformité** : `conformance.py`.compile chaque test avec `g++` et `clang++`
   (`-std=c++23 -O{0,3} -pthread`). Un test n'est valide que si les deux sorties
   sont identiques ; `ftlc` doit reproduire exactement cet oracle.
2. **Benchmark C++23** : `bench_cpp.py` effectue 3 compilations indépendantes et
   5 exécutions par couple `(test, -O, compilateur)`, en parallèle sur 8 tâches,
   avec `--cache=off` pour `ftlc`. Les valeurs publiées sont des **médianes** ;
   min, max, taille du binaire, checksum et statut sont conservés dans les JSON/CSV.
3. **Rapport** : `make_report.py` agrège les données et injecte D3.js dans
   `report.html` : matrice de conformité (600 cellules), boîtes de Tukey avec
   points par test, barres par test, nuage compilation × exécution, agrégats par
   catégorie, tableau triable/filtrable et fiche détaillée par test.

## Résultats (100 tests C++23, 8 cœurs, 2026-12-27)

**Conformité : 600 / 600** (`100/100` à `-O0` et `100/100` à `-O3` pour chacun des
trois compilateurs ; aucune divergence de checksum).

| Niveau | Compilateur | Compilation médiane | Compilation min / max | Exécution médiane | Binaire médian |
| ------ | ----------- | ------------------: | --------------------- | -----------------: | --------------: |
| `-O0` | **ftlc** | **37,77 ms** | 12,55 / 213,15 ms | **1,709 ms** | 21 504 o |
| `-O0` | gcc (g++ 16.2.1) | 2 414,32 ms | 1 617,32 / 3 908,57 ms | 3,322 ms | 25 444 o |
| `-O0` | clang (23.1.5) | 3 214,69 ms | 2 375,33 / 5 150,40 ms | 3,173 ms | 28 916 o |
| `-O3` | **ftlc** | **44,38 ms** | 17,07 / 224,31 ms | **1,643 ms** | 14 240 o |
| `-O3` | gcc (g++ 16.2.1) | 2 392,50 ms | 1 594,48 / 6 972,00 ms | 3,405 ms | 16 672 o |
| `-O3` | clang (23.1.5) | 3 298,56 ms | 2 206,16 / 5 161,51 ms | 3,043 ms | 16 604 o |

Ratios des médianes : `ftlc` compile **×63,9 plus vite que gcc** et **×85,1 que clang**
à `-O0`, **×53,9 que gcc** et **×74,3 que clang** à `-O3`. Temps d'exécution :
`ftlc` = 0,51× gcc à `-O0` et 0,48× à `-O3` (médiane). Ces programmes courts ayant
un démarrage de processus non négligeable, ce ratio ne mesure pas isolément le code
généré. Gain par catégorie à `-O3` : de ×31,5 (algorithmes) à ×93,6 (numerique)
face à gcc.

Contrôle C (`src/*.c`) : tous les checksums identiques entre ftlc, gcc et clang.

## Reproduire

```bash
cd ~/Work/ftlc-bench
python3 generate_tests.py
python3 conformance.py -O 0 --jobs 8 --tag O0
python3 conformance.py -O 3 --jobs 8 --tag O3
python3 bench_cpp.py --jobs 8
./bench.sh                 # contrôle C (3 sources, -O0/-O3)
python3 make_report.py
# ouvrir report.html dans un navigateur
```

Options utiles :
```bash
python3 conformance.py -O 3 --only 77-80 --tag check   # diagnostiquer des tests
python3 bench_cpp.py --only coroutines --compiles 5 --runs 10
python3 bench_cpp.py -O 3 --jobs 4
```
