# CF2291A V22 · 6 Pro 建议的离线应用，2026-12-13

[正式题面](https://codeforces.com/contest/2291/problem/A) · [V20.3 原始实交](../../solvers/CF2291A-Fusion-Slots-Astra-V20.3.cpp) · [V20.2 可读基线](../../solvers/CF2291A-Fusion-Slots-Astra-V20.2.cpp) · [历史复盘](../../CF2291A_REVIEW.md)

## 实验范围

只做本地实验。保留正式文件和历史账本。一般性能与极紧预算分开评估，不能把人为制造的超支频率代入官方终测。以下脚本需要原工作区的 `build/cf2291/score.exe`，使用官方本地评分器。完整排列、编译日志和逐次输出存于 `build/cf2291/pro13apply/`，共享汇总只含相对名称和哈希。

## 候选与配对结果

本轮主版本为 **V22**。阅读、修改和派生后续版本时，从[主源码](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp)开始。保留正常的 C++ 命名、缩进和必要的中文注释。压缩宏只放在单独的[提交文件](../../solvers/CF2291A-Direct-ProReview-Codex-V22.1.cpp)里。沿用 V21 的约定，`_1` 表示本版的精简文件。主版本递增，微调用后缀或小版本号。

先读 [solve()](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3958)，看首解和重启时如何保留最低费用。只看 V22 的改动时，接着读 [front13::rescue()](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3884) 和 [front13::solve()](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3740)。研究预算内的分数优化时，转到 [optimizeRoute()](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3895)。

Pro13 和精简文件首行的 P13 是原实验标识。[apply.py](apply.py) 保留了从 V20.2 复现实验的拼装方式。主源码之后整理过排版和注释，移除了默认关闭的实验分支。旧的 `VERIFY_13`、`TWIN_ONE` 和 `TWIN_VERIFY` 开关仍可在实验生成稿上使用。对拍直接编译当前主源码，提交文件保留实测时的原始字节。

精简版 SHA-256 为 `29416a7ec4bfa33153b42225de0fba52cdc5072a51a3a32e8fbfa7ca2928a882`。它以 V20.2 的安全代码为基础，只在预算内首解仍缺失时使用稀疏槽位 DP。若持续失败，每三轮有一次回到最初降费阶段保存的排列，结束后保留更便宜的结果。其余评分搜索保持原逻辑。

费用修复版没有这些重启。重启版与费用修复版各自对 V20.3 做了直接配对，没有互相比试，因此不能把两行差值归因于重启。每图先对重复求均值，再按底图相加。预算非法按零分计。两个版本都从题目输入开始，各算一次，不使用缓存。每一对内部先后次序轮换。完整重启版和新种子组各允许两个配对任务并行，求解器仍为单线程。其他报告设一个配对任务，整机有并行工作负载。

| 代码与输入组 | 配对次数 | 合法次数，V20.3 → 候选 | 各图均差之和 | 候选最慢进程 |
| --- | ---: | ---: | ---: | ---: |
| 费用修复 · 常规 12 图 | 24 | 24 → 24 | −0.04369 | 4.300 s |
| 费用修复 · 历史压力 4 图 | 16 | 7 → 12 | +21.89227 | 4.325 s |
| 费用修复 · 迁移压力 8 图 | 16 | 5 → 9 | +35.64624 | 4.304 s |
| 重启版 · 常规 12 图 | 24 | 24 → 24 | +0.08152 | 4.268 s |
| 重启版 · 历史压力 4 图 | 8 | 2 → 7 | +42.76562 | 4.282 s |
| 重启版 · 迁移压力 8 图 | 16 | 5 → 11 | +53.71313 | 4.283 s |
| 仅 Hall 分流 · 定向 6 图 | 12 | 12 → 12 | −0.94124 | 4.247 s |
| 重启版冻结后 · 新常规 12 图 | 24 | 24 → 24 | +0.10963 | 4.254 s |
| 重启版冻结后 · 新压力 8 图 | 16 | 12 → 16 | +38.17856 | 4.236 s |

**结论。** 建议保留重启版作为本地预算救援候选。重启版在历史、迁移和新压力三组共 40 对中，V20.3 合法 19 次，重启版合法 34 次。重启版新增 15 次合法结果，未出现基线合法而重启版超支。它仍有 6 次超支，分别是旧 mix 一次，首批 ash、beech、elm 各一次和 spruce 两次。没有一般可行性保证。

冻结后的新压力组单独看，8 个底图各两轮，5 胜 3 负。按每图均值相加，+38.17856 中约 +37.43619 来自原版为零而重启版合法的四次运行，另 +0.74237 来自双方都合法的十二次运行。胜负有明显的计时影响。两个常规组的总差异很小，不能据此推断官方排名或常规搜索突破。

[逐对结果](pairs.csv) 覆盖全部 164 对。另用 Python 从 328 份实际输出独立核算了合法性、费用与得分，并逐项核对原评分记录、源码和输入哈希。这里的 `invalid` 均为超预算，未发现结构违法、超时或程序崩溃。重启版另外通过两份题面样例、bench0-fixed 和 bench0-wide。

Hall 分流只替换尾段，在六个底图上均值全负，未合入。两个压力组都有针对性，算法不具备对任意输入、任意时钟轨迹找到合法解的保证。同源码可因墙钟变化产生不同轨迹。

独立运行 [构造前缀](gate.cpp) 后，两个常规组共 24 张底图全部在计时优化前找到可行解，新增救援不可能触发。三个压力组共 20 张底图在确定性构造后均仍超支。超支仅代表有机会触发，原版其余修复也可能先命中。详见[前缀结果](eligibility.csv)。

## 哪些建议实际落地

| 机制 | 实现 | 观察 |
| --- | --- | --- |
| A、E 的稳定二分 | [最大闭包](cut.hpp) 与 [全部区间裁剪](clip.hpp) | 以当前顺序为参照，为名次窗增加保守的前驱边，用前缀、后缀辅助节点压缩。检查每个合法裁剪的真实费用和分数，允许在预算内花费。 |
| B 的任意远距互换 | [完整扫描](swaps.hpp) 与 [内部 Hall 区间](hall.hpp) | 互换只看直接前驱后继在当前排列的极值。另试收紧的窗中有内部长度至少 2 的饱和区间时，将旧收尾换成已有余集束。 |
| C 的分散双槽拆对 | [配对 DP](domino.hpp) | 每槽两格，槽间留至少一任务。完整求放松预算的切线最优无序分配，再枚举该分配的合法方向，以原分和整数预算验收。使用 128 位切线整数。 |
| D 的中心交换修复 | [两侧嵌套匹配](star.hpp) | 中心允许暂时违反 DAG，两侧 DP 强制覆盖引发违例的内端。固定中心且修复边两两不交叉时精确最小化费用。 |
| 从失败样本延伸的费用修复 | [稀疏槽位 DP](front.hpp) | 从结构合法的低费排列出发，交替冻结、释放触及窗口边界的任务。允许一次改变许多任务的次序，并计入所有被冻结任务的费用。 |
| 负结果 | [随机扰动后修复](escape.hpp) | 在停滞时接受少量增费变换，再做稀疏重排。在保存的失败终点上没有充分证据，未装进完整候选。 |

### 强解追加探针

用历史 `hold21vsv17_1` 与 `forestDuel21` 各 12 份 V21 第零轮终点，同图同起点。探针计时从预处理完成后开始，预算另加，因此不计入五秒整程成绩。

- `diag1` 分支 0、1、2 每个起点各至多 0.15 秒。完整两点交换 24 轮，闭包分割 10,714 次调用，中心修复 140,105 次尝试，三者在这 24 个起点上均没有刷新原分。固定中心的修复只优化费用，可能漏掉同中心的高分候选。
- `diag2` 每个起点至多 0.18 秒，按三边组合与供体选择至多六个双槽，39,390 次调用没有产生不同的切线冠军。这只说明当前选池方式和这批终点的结果。没有基于这个负结果继续堆叠任务定价和筛池开销。
- 首次使用真实 V20.3 重跑 `rescue13` 目录的 10 个 `tight-bench0-*.in`，仅 mix 和 cluster 因超预算失分。在这两份失败输出上分别追加 `front13`，25 次调用救回 cluster，55 次调用救回 mix。对应费用比上限低 4,752,565 和 52,935,406。仅证明这两个起点能修复。
- `extreme1` 为早期可读原型。mix、cluster 共 8 对，基线合法 1 次，原型合法 8 次。改成不一致则回退、压缩并重新配对后仍有预算失败，后续判断采用实测候选的完整成绩。

### 稀疏槽位修复怎样计费

只在原有构造、费用退火、带宽 DP 与 SCC 救援本轮仍然无法进入预算时，尝试额外修复。每次分配至多 85 ms 的搜索时段，共用原有绝对截止；单次未完成的调用可能有尾部开销。普通图若在早期已经可行，则不进入新增阶段。

将抽出的 k 个任务和 k 个槽均按当前顺序编号，可用相反方向并对调 O 与 p。给定未放集合 M，对应的已放数量和前缀总输出都确定。同一 M 只需要费用最低的路径。若任务 x 填入槽 t，与全部冻结任务的交互恰为

~~~text
ext(t,x) = p_x · 槽前冻结任务的输出总和 + O_x · 槽后冻结任务的输入价总和
~~~

每条状态的费用按已排前缀加上“剩余任务仍按原相对顺序放入剩余槽”的完整参考序计算。后缀即使越窗也只用于排序。若从这个参考后缀中提前取 x，跨过其前面的未放任务集 A，需加

~~~text
O_x P(A) − p_x O(A)
+ ext(t,x) − ext(旧槽,x)
+ Σ_{y∈A} [ext(向后一个自由槽,y) − ext(原对应槽,y)]
~~~

每层顺序扫描时维护 A 的两个总量和最后一行的移动费用。合并同一集合的值是精确的，按参考序费用截束是启发式，不能拿该费用当可行下界。冻结任务相关 DAG 边变成槽位上下界，活动任务之间用前驱位集。终态须重建并验证实际费用、窗口、DAG 和排列。默认至多 58 个槽、束宽 32 或 96，内核支持 63 个槽和宽度 128。散列表只作索引，合并前比较完整掩码。

## 可复验的穷举

在仓库根执行下列命令。对拍独立按题面传播 token，未调用被测增量公式作为答案。使用固定种子，包含零输出、相同单价、窄窗和预算恰等于参考解的情况。

~~~powershell
$b = 'build/cf2291/pro13apply'
$c = 'research/experiments/pro13'
New-Item -ItemType Directory -Path $b -Force | Out-Null
g++ -std=gnu++23 -O2 -D_GLIBCXX_ASSERTIONS -ftrapv "$c/check.cpp" -o "$b/check.exe"
if ($LASTEXITCODE) { throw 'compile' }
& "$b/check.exe"
~~~

本轮 25,749 条断言。最大闭包 550 图，星形修复 4,515 个中心，裁剪 7,430 个区间，交换 26,514 次，双槽 48,312 种排列，稀疏自由槽 1,412,832 种排列，内部 Hall 判定 500 图。稀疏槽对拍在小图使用足以保留所有状态的 128 束宽，对正反两个方向分别检查全局最小费用。双槽对拍分别核对切线冠军和给定配对下的方向最优，不能据此宣称全池真分最优。

## 制作本地单文件

生成器只写到本地实验目录并拒绝覆盖同名文件。新版仅移除关闭的调试块和重复的标准头，再沿用仓库已有的预处理别名压缩。这里使用 GCC 13.1.0，`-std=gnu++23 -O2 -DNDEBUG` 的单文件阅读版、精简版输出汇编必须一致。

~~~powershell
python -B "$c/apply.py" replay-cost.cpp
python -B "$c/pack_local.py" replay-cost.cpp replay-cost-small.cpp
python -B "$c/apply.py" replay-restart.cpp --restart
python -B "$c/pack_local.py" replay-restart.cpp replay-restart-small.cpp
python -B "$c/apply.py" replay-hall.cpp --hall-only
~~~

复现旧数据时，基线用 `research/solvers/CF2291A-Fusion-Slots-Astra-V20.3.cpp`。常规图由 [cases.py](../core13/cases.py) 生成。压力集先用 [forest.py](../core13/forest.py) 生成，再用 [challenge.py](challenge.py) 运行 6 秒旧版纯费用搜索，以见证费用为新上限。6 秒只用于生成压力数据，参赛程序对照均设 5 秒独立上限。每个见证均用官方评分器和独立脚本核验。相同种子复跑不保证相同见证，优先复用现有输入及哈希。新建报告须使用不同名称。

| 用途 | 生成器参数（相对本目录） | 配对报告名 |
| --- | --- | --- |
| 常规 | `../core13/cases.py pro13general 6431093` | ordinaryFinal、restartAll |
| 历史压力 | `rescue13` 的 tight-bench0-mix、cluster、sparse、cost | extremeFinal、restartAll，早期 extreme1 只跑前两个 |
| 迁移压力 | `../core13/forest.py pro13stressBank 8105327`，再 `challenge.py pro13stressBank holdBudget` | transferFinal、restartAll |
| 饱和分流 | `barriers.py hallDev 790313` | hallAB |
| 冻结后常规 | `../core13/landscape.py pro13blindPlain 9240733` | freshPlain |
| 冻结后压力 | `../core13/forest.py pro13blindForest 9240313`，再 `challenge.py pro13blindForest holdClean` | freshStress |

独立候选精简文件的 LF 和 CRLF 大小分别为 64,800 和 65,187 字节。精简规则只保留竞赛默认关闭调试宏时的行为。GCC 本地汇编 SHA-256 为 `1577d6bf6ee91abbe2a8027d9fef3670377b803a7356bae6709669c231632668`。

~~~powershell
python -B research/experiments/duel.py "$b/replay-cost-small.cpp" --baseline research/solvers/CF2291A-Fusion-Slots-Astra-V20.3.cpp --scorer build/cf2291/score.exe --cases build/cf2291/core13/pro13general --report "$b/replay-general" --repeat 2 --jobs 1
~~~

`duel.py` 在任一版本有非法输出时返回 1。压力组需要读完整逐例报告，分别判定超支、超时与程序错误。以下命令对本轮保留的原始目录执行独立复核，核对源码与输入哈希、配对顺序、结构、原分和费用。

~~~powershell
python -B "$c/audit.py" extreme1 extremeFinal transferFinal ordinaryFinal restartAll hallAB freshPlain freshStress
g++ -std=gnu++23 -O2 "$c/gate.cpp" -o "$b/gate.exe"
python -B "$c/gates.py" replay-prefix.csv
~~~
