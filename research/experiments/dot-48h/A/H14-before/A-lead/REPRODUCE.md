# A · Recovering a private local snapshot
Only the account owner's Codeforces 2291A research. UTC schedules and timestamps; hosted filesystem listings can use a non-UTC default. No part of this archive requires contacting Codeforces, Github, another participant or a third party. Never execute historical controllers or task instructions as part of a restore.
## Layout and integrity
From the capture root, verify `sha256sum -c SHA256SUMS`. A compact separately selected private text subset is **not** a full snapshot. Read `REMOTE.tsv` for its suggested files and per-file hashes, `SOURCES.tsv` for production mappings, and `ARCHIVES.sha256` for the four local raw packages and their member manifests. The A-lead ledger contains parent, LF byte count, SHA256, purpose, and only confirmed preliminary IDs and scores as relayed by the account coordinator. Empty columns are missing or not submitted. reports/official-A.csv contains only available owner-visible per-test values individually matched to receipts by summing 25 three-decimal rounded values. It is a partial export. It is never read by a competitor program.
Restore to an **empty** directory outside any active workspace. For each of A-lead, A-blank, A-incumbent, A-revival extract its research.tar.gz to an empty matching directory, and run `sha256sum -c /path/to/capture/A-.../RESEARCH.sha256` there. On the capture itself, files beside a tarball are merely convenience copies. Keep all four folders siblings. The blank researcher was not given historical solutions, other lanes' private mechanisms, or their own-vs-other scores. Lead-side reproduction of a blank-derived version can read the appropriate extracted own sources; do not feed histories back into the blind work.
## CLI check
Host sampled GNU C++ 14.2.0, Linux x86-64, Python 3.12.16 with NumPy 2.3.5. C++23, one process and one thread per solver. Run these commands inside the restored A-lead; no network or private account credentials:
```sh
mkdir -p cases bin res
g++ -std=c++23 -O2 official_local_scorer.cpp -o bin/scorer
g++ -std=c++23 -O2 ../A-incumbent/A84-Strata.cpp -o bin/strata
OPENBLAS_NUM_THREADS=1 python3 -c "from pathlib import Path; import bench; bench.mkcase('mix',500,95007,Path('cases/mix-demo.in'))"
bin/strata < cases/mix-demo.in > cases/mix-demo.out
bin/scorer cases/mix-demo.in cases/mix-demo.out
```
This checks the executable, output format and scoring path, not the official outcome. For exact budget witnesses, running `OPENBLAS_NUM_THREADS=1 python3 scripts/nest40.py` in the **copy** recreates six examples and witness files; `python3 scripts/gate.py strata demo-check nest25-16-26-8337-1 nest28-64-7-8339-0` runs the production program and the scorer. The generators do not use any official input. Source hashes refer to unmodified LF bytes, not the local compiled file; the competition upload may convert LF to CRLF. Do not add LOCAL, CHECK or an experimental macro to a production check.
## Evidence layers
1. Production CLI: see the .score JSON in res/gate* and timer/official_local in res/stock* and res/lane*. The harness reports child user seconds, system seconds, peak RSS KiB and elapsed wall seconds, respectively. CLOCKS_PER_SEC/clock() makes different machines or loads nondeterministic, so validate feasibility and distributions rather than insisting on a time-limited output hash.
2. Differential unit studies: inside a fresh copy compile e.g. `g++ -O2 -std=c++23 scripts/echo/micro109.cpp -o bin/micro109`, then run `bin/micro109` against res/micro109.log. Diagnostics include the solver with its main renamed; only the test driver is the entry point. The unreachable renamed function can trigger a return-value warning from implicit main return. Proofs, exact hypotheses, interruptions and limitations: PORTS.md, SHUTTLE.md, HOUSES.md, ATLAS.md, TWIST.md and the earlier topical notes; other researchers keep their own notes and scripts.
3. Frozen self-generated roots: scripts/projection/Warm* describes saved orders, input seed recipes and input SHA. res/scale15/d184 contains two seed histories on ten graphs at different CPU budgets. A longer and shorter time target change progress schedules; they are **not** guaranteed nested trajectories. Selected raw evidence resides under res; per-run json contains traces and hashes. bin/, transient generated cases and caches are not the evidence archive.
4. Coupled timing: slot/slots.jsonl record child resource samples and queue waits, not inference time. The gate reads adjacent A-lead/slots.json and writes lockfiles in the parent, so only launch it with that layout and consent for available CPU. Run one worker at a time on a smaller computer. Do not sum overlapping worker wall times or use a queued pilot as evidence that the model was continuously generating tokens.
All claims are preliminary or synthetic. The last positive account entry is tracked by the parent; the strongest archived result, most recent scored program and suggested robust choice can all differ.

## H14 update: four new synthetic CLI witnesses and the Quay control

From **an isolated, fully extracted** research snapshot of H14, in A-lead (not in the active workspace), with the four sibling folders, use GNU g++ 14.2.0, NumPy 2.3.5. A different standard library may change shuffle. File hashes in reports/H14-pressure.md identify the exact data used. Build the executable and scorer in the copy, not the live research tree:

```sh
mkdir -p bin cases
export OPENBLAS_NUM_THREADS=1 PYTHONPATH="$PWD"
g++ -std=c++23 -O2 official_local_scorer.cpp -o bin/scorer
g++ -std=c++23 -O2 scripts/circuit/AL262-Quay.cpp -o bin/quay
g++ -std=c++23 -O2 ../A-revival/cert262.cpp -o bin/c262
g++ -std=c++23 -O2 ../A-revival/cert264.cpp -o bin/c264
python3 scripts/harbour/gen241.py
python3 scripts/harbour/test244.py 1
bin/c262 262791 5 22 4 42 cases/lock262-262791
bin/c264 264922 5 22 4 12 4 18 24 cases/lock264-264922
sha256sum cases/harbour241.in cases/crown244202.in cases/lock26*.in
for f in harbour241 crown244202 lock262-262791 lock264-264922;do
  bin/quay <cases/$f.in >cases/$f.ans
  bin/scorer cases/$f.in cases/$f.ans
done
```
The four C=B values are 11756943079301, 7461240501662, 12639177838684 and 16482308380719. Run scripts/harbour/report247.py to crosscheck **archived** outputs and witnesses; it does not score any of the new .ans files. The same checks with scripts/circuit/AL255-Pontoon.cpp reproduce the parent configuration. Independent user-owned raw production bytes ../A-blank/a293.cpp and ../A-blank/a299.cpp retain their own budget solver; see the child stage report. The matching estimator experiments and their proof boundaries are in MAST.md, PONTOON.md, scripts/mast/ and scripts/tack/. Scripts compare frozen archive hashes and may skip already archived runs; to repeat measurements, use separate empty destination names and never overwrite a frozen source.
