# 四等块的相邻换位距离

**结论。** 给定两端 \(A_H A_L B_H B_L\) 和 \(B_H B_L A_H A_L\)，各组 m 项，组内原序保持，高、低输出分别为 \(U>0,0\)，输入单价全为 \(V\)，无先后边、全位置窗。端点费用相同，记预算余量除以 \(UV\) 后下取整并截到 \([0,m^2]\) 的值为 \(\sigma\)。每一个中间排列也必须合预算。对题面 \(1\le m\le125\) 的全部 **659,000** 个整数 \((m,\sigma)\)，最少相邻换位步数恰为

\[
4m^2+2K_2,
\]

其中 \(K_2\) 由[固定预算反解](../../route-stability/braid-review/BUDGET.md)的两项平方根公式给出。原题只验最终排列。这里的沿途限制用于研究两份已知排列之间的路径，不能单独说明怎么找到高分端点。

| 要核对的量词 | 证据 |
|---|---|
| 任意长路与矩形并的等价 | [原始换位词证明](../../../knowledge/braid.md)第 7 节，包含反复撤回和任意任务标签 |
| 题面所有尺寸与余量 | [有限证明](cuts.md)按 t 归纳，用 925 个关键转折覆盖整个参数域。[独立前向审计](../../route-stability/braid-review/DRIFT.md)逐条验证 6,084 条收紧，349 条有更强界，其余相等。 |
| 形式延伸到充分大的 m | [整数三项式](exact.md)给出核心证明和原始标记对的结构。[扩展证明](wider.md)补足小 t 并给出无需计算的有限范围。一般起效规模未知，有限证书独立于该假设。 |
| 旧双三角方案多走多少步 | 在本题面族上，多走 0、2、4、6、8 步的参数数目见 [coverage.txt](coverage.txt)。三种显式构造取优后已达到最小步数。各候选和可达到的节省量见[反解与指定实物词](../../route-stability/braid-review/BUDGET.md)。 |

## 事前预测

只查 [原始换位词的矩形刻画](../../../knowledge/braid.md) 第 7 节。对固定允许面积减先前填格数上限 H，记最少同块标记数为 C。下列预测在新核算前写下。

1. 取 H=m(m−t)−δ、t/m 趋于 (0,1) 内固定常数、0≤δ=O(√m)。复核三段预测 C=T(t)+min(δ²/2,t/2+δ²/8,t)+o(m)，T(t)=t(t+1)/2。重点尝试通过混合列宽、不完整的列先行、末尾同高列来压低第二段。若能找到线性规模的严格节省，就可否定预测。
2. 另检验更强的误差 O(√m)。若存在比这个误差大的偏离，记录其尺度与触发条件。分清 C 对固定 H 的定义及其与预算余量 σ 之间的自洽关系 H=K+σ。
3. 小规模可用第 7 节全部轮廓和矩形并检查，较大规模只核指定构造、整数不等式与上下界，不运行通用求解器、官方程序或线上数据。

初稿在 [exact.md](exact.md)。在额外小规模核算前，预测对所有 \(1\le t\le m-2,\ 0\le\delta<m\)，公式的三项取整上界恰等于最少标记数。还要比对第 7 节给出的所有等号行长。这里故意扩大范围以寻找有限例外。一般定理只要求充分大且 t/m 远离零和一。

另试尺寸单调性。给定任意轮廓，保持两侧标记行长不变并各添一个零，得到长度 \(m+1\) 的轮廓。预测固定 t 和 δ 能从旧表搬到新表，即使要求每个高度改为旧值加一。若成立可望向较小 m 推回整数下界。以最小失败轮廓检验。

## 检验范围和失败的预测

- [小表穷举](small.cpp) 枚举 \(m=3,\ldots,9,\ 1\le t\le m-2,\ 0\le\delta<m\) 的全部 196 组目标。对两组整数轮廓先用单格面积与总缺额排除不可能者，再按全部可到达的下闭表检查。只需标记数不超过候选值的轮廓。目标按 H 递减排序，故在某个阈值已不可行的固定轮廓，不必再测更紧的阈值。[数值记录](small.txt)没有公式失效，但形状在 \(m=6\) 首次出现额外等号。例 \(t=\delta=3\) 可用三列同高取等，见 [wider.md 第 5 节](wider.md)。
- [增维反例](lifting.py) 直接按每个矩形的所有整数格求面积并，对指定轮廓从满表向后逐格检查。\((m,t,\delta)=(4,2,0)\) 的一份轮廓，允许上限从 8 改成 15 后，直接增维却需要 16。这个例子的旧轮廓没有达到最少标记数。另一个 \(m=6\) 例即使旧轮廓已经最优也会失败，但该例 \(H<K\)，只反驳纯矩形表的原样增维。脚本另按实际换位词核了三列同高例在 \(m=6,7,8,9,51,125\) 的费用。[原始输出](lifting.txt) 含每条词的 SHA-256。
- [逆向有限检查](cuts.cpp) 仅生成对固定参数族的下界账本，无参赛程序或题面输入接口。按每个尺寸的乘积界起算，每次有严格收紧就在 [cuts.tsv](cuts.tsv) 记录一行。[cuts.txt](cuts.txt) 是执行摘要。逐个改变尺寸不能保证旧的中间排列仍然可用，跨尺寸证明只放宽必要不等式。
- [coverage.py](coverage.py) 独立展开尺寸与首项分组，按顺序检查每行的适用范围、归纳前提和覆盖情况，再比较单调反解和平方根闭式。它不重算门槛本身。门槛数值由[另一套前向程序](../../route-stability/braid-review/drift_check.py)核验。距离表指纹按 m 升序、再按 \(\sigma\) 升序，将 m、\(\sigma\)、最小步数以单空格隔开，每行以 LF 结尾并作 ASCII 编码。
- [Drift.lean](Drift.lean) 形式化了[跨尺寸必要式](cuts.md)的核心。给定左、右列的价格约束、截断位置的宽度条件和面积前提，Drift.cut 给出式 (2)。[Counting.lean](Counting.lean) 检查了 [wider.md](wider.md) 中若干有限整数分类的末端不等式。[两份](Drift.txt)[公理记录](Counting.txt)只含 propext、Classical.choice、Quot.sound。未形式化整条任意路径、充分大 m 的估计或数值枚举。

## 重放

在仓库根目录运行，单线程，只需 Python 标准库、C++17 和 Lean Std。现场版本为 Python 3.14.0、GCC 13.1.0、Lean 4.33.1。开启断言。下面的比较以逐行文本为准，避免不同系统的换行影响核对。

~~~powershell
$dir = "evidence/braid/limits"
foreach ($name in @("small", "cuts")) {
    $exe = Join-Path $env:TEMP ("braid-" + [guid]::NewGuid() + ".exe")
    try {
        g++ -std=c++17 -O3 -Wall -Wextra "$dir/$name.cpp" -o $exe
        if ($LASTEXITCODE -ne 0) { throw "compile failed" }
        $actual = @(& $exe)
        if ($LASTEXITCODE -ne 0) { throw "finite verification failed" }
        $suffix = if ($name -eq "cuts") { "tsv" } else { "txt" }
        $expected = @(Get-Content -Encoding utf8 -LiteralPath "$dir/$name.$suffix")
        if (Compare-Object $expected $actual -SyncWindow 0) { throw "replay mismatch" }
    } finally {
        if (Test-Path -LiteralPath $exe) { Remove-Item -LiteralPath $exe }
    }
}
python -B "$dir/coverage.py"
python -B "$dir/lifting.py"
lean -j1 "$dir/Counting.lean"
lean -j1 "$dir/Drift.lean"
~~~

[SHA256SUMS](SHA256SUMS) 以仓库根目录为相对路径，覆盖本目录源码、证明、原始输出和说明。旧见证程序 [witness.py](../witness.py) 的指纹见[原清单](../SHA256SUMS)。
