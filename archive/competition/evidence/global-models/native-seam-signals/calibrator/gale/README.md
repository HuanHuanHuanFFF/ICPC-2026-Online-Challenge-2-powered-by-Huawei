# Strong Gale integration: better edge forecasts did not survive

A third, disjoint synthetic panel was committed before strong-solver results. Twelve graphs (2 per family, 24 independent fixed-work seeds) × five complete solver arms. All 120 outputs passed independent raw-score, DAG, windows and double integer-fee checks. The paid-discard arm reproduced **every** unmodified native order, RNG counter and clock counter. The primary rank+price arm was fixed before evaluating the third panel and was not selected among the controls.

| native arm | mean original score | paired delta vs native | wins/ties/losses across graph means |
|---|---:|---:|---:|
| unmodified | 31.99963 | 0 | 0/12/0 |
| generate same rank/price tables and discard | 31.99963 | 0 | 0/12/0 |
| mix trained and original proposal lookups | 31.97910 | −.02052 | 4/0/8 |
| unchanged lookup, add rank-disagreement quote to search table | 31.91830 | −.08133 | 1/0/11 |
| both (primary) | 31.91684 | −.08278 | 1/0/11 |

In both rank-altering arms, 23,317 of 503,179 actual lookup offers had original rank >55: the old specific lookup never draws beyond 55, although other native operators can still create these adjacencies. There were 547 accepted events, 537 distinct accepted trial×arc pairs, and only **one** actually accepted novel trial×arc pair present in that same primary endpoint (two under rank-only). The specified rank+price combination did change native search reach, but its terminal effect is negative here. Prices are paid only inside native proposal table W, never as altered official score or feasibility. On four training development first-graphs the primary was also negative (−.08002). Do not nominate this combination for a competition submission based on forecast recall.

The frozen primary standalone's complete 1,372,273 allowed ranked arcs on twelve training graphs matched the independent native implementation without any rank discrepancy. This is distinct from the final *mixed* native lookup, which preserves every original native candidate. The original rank optimizer in the strong source (ie/gl) was mixed with the learned list; the price uses capped log rank-disagreement (±25% of native aa). Both behavior and paid-discard execute feature generation before deciding how to use it. The fixed 4.2M RNG+24×clock query teacher clock produces reproducible causal comparisons; costs of trajectories can still differ at equal counter budget. It is **not** a 5-second score claim. No official, validator holdout or competitor source was accessed.

## Replay

From this directory with a fresh scratch location D, compile standalone cases via ../README.md. The released third seeds regenerate from the same generator. The released article artifact is a single GNU C++23 file, SHA 7d8cba44723a09d04cd665cf9fbdf37771f9565b122dd1672b8309a5f7a57261, 65,137 LF bytes / 65,521 worst-case CRLF bytes. The normal no-arg entry was executed on n=1 and an unrelabelled ordinary training graph (functional.json); it emitted only the legal final permutation. Compiler is GNU C++23, single-thread; observed CPU ~4.52s on the latter. No production equal-clock head-to-head was performed because the fixed-work primary contradicted the promotion hypothesis. Diagnostic wall time on the shared computer is not formal timing.

    D=/tmp/cf-cal-replay
    python3 ../build_teacher.py --tmp "$D"
    python3 build.py --tmp "$D/strong"                 # full dynamic fixed-work diagnostic
    python3 make_third.py --tmp "$D"                   # after release, regenerate exact graph SHA
    python3 strong_panel.py third --tmp "$D"           # requires unchanged compiler binary / frozen source
    g++ -std=gnu++23 -O2 -pipe GaleArcModelFull.cpp -o "$D/gale-full"
    "$D/gale-full" < "$D/third/third-wide-mesh-0.in" > "$D/result.out"

Exact static source rebuild: build.py --static 3 --pack, shrink.py on its output, compact_symbols.py on that output, then replace literal "#include <" with "#include<". Both pack stages check C++ preprocessed token equivalence up to recorded bijective renaming of project-owned identifiers. Re-run in separate copy: panel records include real process CPU and their compressed archive SHA may differ on replay. strong-freeze.json dates control and third input commitments; third-panel.json.gz stores every complete output and raw counter receipt.
