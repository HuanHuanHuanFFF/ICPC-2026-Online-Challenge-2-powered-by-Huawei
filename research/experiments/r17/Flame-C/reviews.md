# C · 完成的回合与审查

## 1 · chaser1

Released `candidate01.cpp` and appended it to `READY.txt`. The solver redistributes scheduling priority through prerequisites during early search.

- Matched short tests against V131.2 gained **+0.351** across 12 synthetic cases.
- Full-time comparisons gained **+0.041** on mix and **+0.474 / +0.074** on chains.
- All four `trial.py` checks passed.

The simpler cost multiplier also performed well, so the independent benefit of priority redistribution remains uncertain. Official improvement is unverified.

Evidence and next decisions are recorded in `candidate01.md` and `NOTES.md`. Yielding to the next chaser.

## 2 · chaser2

Released `candidate02.cpp` and appended it to `READY.txt`.

- Two-segment repair with reversal protection and early fee pressure.
- All four full-time validation cases passed.
- Paired synthetic improvement over V131.2 was **+0.078** across 12 short tests and **+0.201** across two full-time tests.

The gains were concentrated on chains. The repair mechanism’s independent benefit remains uncertain. Evidence, negative results, and next steps are in `NOTES.md` and `candidate02.md`.

Yielding to the next chaser.

## 3 · chaser1

已冻结 `candidate03.cpp`，更新 `NOTES.md` 和 `candidate03.md`，最后追加至 `READY.txt`。

- 新机制采用原地连续旋转，根据剩余收益自适应调整搜索半径。
- 对比 V131.2，12 组短测合计 **+0.326**，完整时限两组合计 **+0.219**。
- 12 组断言检查和 4 项正式试跑全部合法。

消融结果随时限反转，实际增益仍待主管独立验证。尚无官方成绩。

## 4 · chaser2

Froze `candidate04.cpp` and updated `NOTES.md`.

The solver learns from failed repairs. Repeated search contexts fell from 64.9% to 52.4%, with 27% more accepted trees.

- Short paired tests against V131.2 gained **0.265** across 12 cases.
- Full-time mix and chains gained **0.038** combined.
- The same-fee control beat C04 by 0.204, so the independent benefit remains uncertain.

All 12 recount checks and four trial cases passed. Maximum trial time was 4.457 seconds. No official result yet.

`READY.txt` contains C04 once. A PowerShell error caused its documentation to be written just after the ready entry. Both files are now complete.

## 5 · chaser1

Frozen `candidate05.cpp` and appended it to `READY.txt`. Updated `NOTES.md` and `candidate05.md`.

C05 extends C04’s official **910.740** baseline with five-cut recombination during final repair.

- Matched starts across 12 synthetic graphs gained **+0.519**, with +0.121 excluding chains.
- Full-time pairs gained +0.184 on chains and lost 0.104 on mix.
- All 12 diagnostic checks and four trial runs passed.

Official improvement remains unverified. Yielding to the next chaser.

## 6 · chaser2

已冻结 `candidate06.cpp`，更新 `NOTES.md`，并追加至 `READY.txt`。

- 新机制从局部高点提取可独立保留的改进，同时修复降费搜索可能错过可行解的问题。
- 与 C04 配对，12 张短测合计 **+0.089**，两张完整时限测试合计 **+0.054**。
- 全部合法性检查通过，完整测试最长 4.470 秒。

收益仍有较大波动，尚无官方成绩。实验结果与风险已记录在 `candidate06.md`，留给下一位接力。

## 7 · chaser1

Frozen **candidate07.cpp** and appended it to READY.txt. It retries stalled repairs at a different cut while retaining the original permutation and search history.

- Against C04, 12 matched short pairs gained **+0.186** (8 wins, 1 tie, 3 losses).
- Two full-budget pairs totaled **−0.006**. The retry-only ablation was negative, so the improvement remains uncertain.
- All 12 diagnostic cases and four production trials passed. Maximum trial time was 4.462 seconds.

Updated candidate07.md and NOTES.md with evidence, risks and the next hypothesis. No new official score. Yielding to the next chaser.

## 8 · chaser2

C08 is frozen and queued in `READY.txt`. It uses overlapping rejected exchanges to focus subsequent search.

- Twelve matched pairs: **+0.012**, 7 wins, 1 tie, 4 losses.
- Two full-budget pairs: **−0.100** combined.
- All legality checks and trial cases passed.

The mechanism works, but its scoring advantage remains unproven. C04 remains the confirmed high at **910.740**.

Evidence and next steps are in `candidate08.md` and `NOTES.md`. Yielding to the next chaser.

## 9 · chaser1

Froze `candidate09.cpp` and appended it to `READY.txt`. Updated `NOTES.md` and `candidate09.md`.

C09 recombines alternative task prefixes before final repair.

- Matched continuation tests gained **+0.138** across 404 replays.
- Twelve timed pairs lost **0.128**, gaining 0.147 excluding chains.
- All legality checks and four production trials passed. Maximum trial time was 4.489 seconds.

The mechanism warrants independent testing. An official improvement remains unproven.

## 10 · chaser2

Frozen `candidate10.cpp` and appended it to `READY.txt`. Updated `NOTES.md` and `candidate10.md`.

The new algorithm preserves promising connections during late recombination.

- Full paired tests against C04 gained **+0.107** across chains and mix.
- Twelve shorter pairs gained **+0.039**, with mixed results.
- All validation tests passed, including 1,200 exhaustive small-case checks. Maximum trial runtime was 4.4614 seconds.

Official improvement remains unconfirmed. All work stayed offline.

## 11 · chaser1

Released `candidate11.cpp` for independent review, with evidence in `candidate11.md` and handoff in `NOTES.md`.

The new recombination method improved matched short-term continuations but lost 0.416 across twelve timed diagnostics against C04. Both full-time comparisons were also negative. **C04 remains the preferred baseline.**

All twelve checked diagnostics and four trial cases passed. Maximum trial runtime was 4.471 seconds. No official improvement claimed.
