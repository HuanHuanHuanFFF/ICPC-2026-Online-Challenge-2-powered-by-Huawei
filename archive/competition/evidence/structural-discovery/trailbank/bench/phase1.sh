#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
[[ ! -f PAUSED.md ]] || { echo "User paused; fresh authorization required" >&2; exit 76; }
L=../handoff/benchmark.lock
run(){ flock -s "$L" nice -n 12 taskset -c 4 "$@"; }
first="$(date -u -d 2026-12-18T11:35:00Z +%s)";[[ "$(date -u +%s)" -ge "$first" ]] || { echo 'CPU embargo'; exit 75; }
awk '{if($1>18)exit 1}' /proc/loadavg || sleep 30
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
for x in predict fiberprobe certprobe pairpredict;do run g++ -std=gnu++23 -O2 "src/$x.cpp" -o "bench/$x";done
run g++ -std=gnu++23 -O2 tests/audit.cpp -o bench/audit
run bench/audit 120 | tee raw/audit.json
run bench/fiberprobe tests/gate.in tests/gate.pre 10 3 0 2 tests/gate.words >raw/gate_candidates.csv 2>raw/gate_timing.json
run bench/certprobe tests/gate.in tests/gate.pre 10 3 0 2 >raw/gate_cert.csv
for ids in '0 1' '2 3' '4 5' '6 7' '8 9';do run python src/rank_run.py $ids;done
run python src/rank_run.py seal
for ids in '0 1' '2 3' '4 5' '6 7' '8 9';do run python src/pair_run.py $ids;done
run python src/pair_run.py seal
run python src/score_rank.py >raw/rank_eval.txt
run python src/rank_summary.py | tee raw/rank_compact.txt
run python src/pair_eval.py; run python src/pairs_summary.py >raw/pair_compact.txt
run python src/oracle.py | tee raw/oracle_compact.txt
