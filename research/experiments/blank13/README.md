# CF2291A: two-sided seams

[Problem](https://codeforces.com/contest/2291/problem/A). Offline, single-threaded. Sources here; binaries, raw permutations, timing logs and scorer reports under `build/cf2291/blank13/` (denoted by `$b` below).

## Hypothesis

Many good routes are stable against a single rotation. Two rotations that share the same boundary can pay for each other's expensive broken edges. Searching for these pairs need not cost four nested loops.

Write the current local order as `L U | V R`. At seam `i`, let `a=i-|U|`, `c=i+|V|`, and `l,r` be the outer cuts. Try `U L | R V`, optionally leaving either side unchanged. Within each side, legality under precedence and intervals is independent of the other side. No node crosses the seam. Cross-seam token cost is invariant.

For `H = Q+G` at a recent order, use `w(u,v)=S(u,v)−0.002 H R(u,v)` and `β=H/B`. This is the gradient of log-points up to scaling when `H>0`. With indices denoting the agents at those positions, the change in this surrogate is

```
X(l,a) = w(l,a+1)+w(i,l+1)-w(l,l+1)-w(a,a+1)-β(O_U P_L-O_L P_U)
Y(c,r) = w(r,i+1)+w(c,r+1)-w(r,r+1)-w(c,c+1)-β(O_R P_V-O_V P_R)
Δ = X(l,a) + w(a,c+1) + Y(c,r) - w(i,i+1)
```

The no-op on the left uses `a=i, X=0`; similarly on the right `c=i, Y=0`. For each `a` only the best `l` matters; for each `c` only the best `r` matters. The final max-plus join over `a,c` is quadratic in the radius `D`, just like each one-sided scan. `seam::gather` caches the nearest obstruction in the other subblock. Cost is `O(D² + incident edges)` per seam; permutation and prefix updates are linear in the selected span. Random Gumbel noise is attached to each one-sided option, so the join is exact for the perturbed additive objective (not an exact Gibbs sample over pairs). The hard budget and actual points are checked after selection; an over-budget maximizer may hide a feasible runner-up.

## Prototypes

* `fragment.cpp` was the first white-paper implementation: random contraction, DAG/interval masks, row-column residual bounds and inversion charges, capped DFS with transposition table. Its deterministic final stage is retained. The existing v5 was opened only after this prototype ran. v5 already contained related fragment reconstruction.
* `braid.cpp`: stochastic interleaving of up to three subsequences. Useful when a fixed position makes the seam moves disconnected.
* `seam.cpp`: two-sided reconstruction above. `-DONE_SIDE` disallows simultaneous rotations but still optimizes over either side with the same data path, initialization, heat control and polishing. The comparison therefore measures the joint move and its resulting trajectory, not an isolated objective term.
* `tile.cpp`: for each prefix and last endpoint, jointly optimize a tiling into length-one identities and nontrivial rotations. A shared predecessor maximum handles the edge into the rotated tile. Every chain of adjacent rotations within the tile length cap is represented. Full conditional sampling was tested as a separate experiment.
* `final.cpp`: seam with occasional braid transitions and a few deterministic tiling passes before fragment polishing. Contains a tiny exact solver (`n<=10`), optional cost-only mask DP (`n<=21`) and a cost repair heuristic. Very tight budgets at larger `n` have no universal validity guarantee.

## Reproduction

From repository root, `python -B research/experiments/blank13/pack.py` expands `final.cpp` into `$b/standalone.cpp`. `build.py` launches g++ C++23 `-O3` under a Windows job with one processor affinity and a 256 MiB total commit limit. `bench.py` runs solver and scorer serially. Use a fresh tag to avoid overwriting results, e.g.

```powershell
python -B research/experiments/blank13/build.py standalone packed
python -B research/experiments/blank13/bench.py packed newTag '0-*'
```

Run directories contain `results.tsv`, per-instance `*.out`, `*.log`, `*.score`. Each score is from `build/cf2291/score.exe`; `seconds` measures the solver process only, with a five-second kill deadline; `peakKB` is process peak working set. Timed searches vary with CPU scheduling even with a fixed random seed.

## 对照与消融

**推荐先移植 `seam.cpp` 的 `gather` + `step`，单文件完整原型为 `$b/standalone.cpp`。** 完整原型 SHA-256 `5771f3c0972c4f631b9e9b13a5db4f01c7a11030d0e7fa433b8ced97a8bf37d3`，由 `final.cpp` 展开；实际运行 `packed.exe`，g++ 13.1.0 `-std=c++23 -O3`，目标搜索时长 4.25 s。`$b/final/` 24 例全部有效，最大实测 4.2987 s，最大工作集 12,412 KiB。合计 **886.311962**，相对 v5 的 883.118058 增加 **3.193904**（bench0 +1.741305，bench1 +1.452598），19 胜 5 负。最后的交织和确定性铺砖相对纯双侧版仅多 0.076438，12 胜 12 负，且预算多 0.05 s，无证据证明有稳定额外收益。

均为开发集单次计时搜索，测试名来自本地文件；不据此推断正式数据的配比或总分。下表每个非空数据格为 12 例的合计，目标搜索时长 4.20 s。

|版本|bench0|bench1|相对原型的变化|`$b` 中原始输出目录|
|---|---:|---:|---|---|
|v5|440.285420|442.832638|外部对照|`v5`, `v5b`|
|片段重建|434.699219|—|全程受限 DFS|`fr`|
|子序列交织|437.554958|—|两三轨 DP 主搜索|`braid`|
|接缝单侧|441.132144|—|保持同一采样器，每步只能一侧变化|`oneSide`|
|双侧接缝|441.932638|444.302886|允许共同改变中间边|`seam`, `seamb`|

双侧接缝相对 v5 两组分别增加 1.647218 和 1.470248，合计 19 胜 5 负。两组共同改善的有 chains、cluster、corr、cost、dense、mix、risk、sparse；fixed 共同下降。`ONE_SIDE` 消融较双侧少 0.800493，双侧 10 胜、1 平、1 负。已有 v5 的 pivot 采用单枢轴旋转与 Gumbel 扰动，这里要检验的是两个相邻旋转共用一条新边带来的增益。实验对比的是整条轨迹，不能排除反馈温度、实际迭代数和计时随机性影响。

把整段搜索都改成随机铺砖的 `tile` 在 bench0 的 chains、cost、dense、mix、wide 合计 208.926125，同一子集双侧接缝为 210.555435。故只将确定性铺砖作为短收尾。`check.cpp` 的独立小规模检验直接枚举旋转对和铺砖序列，并逐步核对真实费用、窗口、先后约束与增量缓存。

重启恢复：检查了各组原始排列。`v5b` 的汇总表与最后一例 `.score` 被零字节覆盖；使用已保存的控制台输出和完整的原始 `.out` 恢复，只重新评分 `1-wide.out`。重建的总分与先前控制台逐位一致。`compare.py` 校验排列与评分文件的对应数据并打印每组原始输出串接后的 SHA-256。

`$b/comparison.txt` 汇集所有比较。`$b/verification.txt` 含两例题面样例、单点零质量和 `check.cpp` 检查结果。首次穷举检查中，参考路线在回溯后没有刷新分数，修复测试器后通过（仅改 `check.cpp`，没有改求解器）：直接枚举 103,758 个候选对、22,742 个铺砖序列；38,500 次随机更新尝试中执行 11,159 次，逐次核对缓存、费用与合法性。
