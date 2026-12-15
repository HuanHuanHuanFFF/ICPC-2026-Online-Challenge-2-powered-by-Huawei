# E13：强排列上的欠口输运

见 [PLAN.md](PLAN.md) 的事前命题和 [RESULTS.md](RESULTS.md) 的外评、消融与边界。`main.cpp` 是唯一需要编译的翻译单元，另三个 cpp 是本目录内实现，无外部求解器。均为单线程，按一次进程处理一张图编写。模块需要可行起点。

## 复现

从仓库根目录，用 PowerShell、GCC 13.1、Python 3。以下为默认配置，先用无 `EP`、`DEP`、`KK`、`WW` 等实验变量的新 shell。

```powershell
$src = "research/experiments/blankE13"
$dst = "build/cf2291/blankE13"
New-Item -ItemType Directory -Path $dst -Force | Out-Null
$env:TEMP = $env:TMP = (Resolve-Path $dst).Path
g++ -std=c++23 -O3 -mpopcnt -Wall -Wextra "$src/main.cpp" -o "$dst/e13.exe"
cmd /c "build\cf2291\blankE13\e13.exe build\cf2291\core13\scope9\bench0-wide.0.3.out 1 < build\cf2291\bench0-wide.in > build\cf2291\blankE13\check.out"
build/cf2291/score.exe build/cf2291/bench0-wide.in "$dst/check.out"
$env:TRACE = 1
python -B "$src/run.py" e13 repeat1 1 all -s 32
python -B "$src/audit.py" repeat1
python -B "$src/barrier.py"
```

`e13.exe 起点排列文件 搜索秒数`，stdin 题目，stdout 一条 1-based 排列，stderr 统计；计时在读完图、读完起点并验解后开始，按批次检查，有少量超出。`run.py` 串行调用模块及两次 `score.exe`（起点、终点），按标签保留排列、原始输出、`scores.csv`；`audit.py` 独立检查窗口、DAG、预算并用 p 后缀重算评分，生成 `audit.csv`。四主图可省略 `all`。`scores.csv` 的 `arcs` 含两哨兵边，`audit.csv` 的 `new_real_arcs` 不含。时长不是可复现的工作量；同编译器固定 `EP`、放宽时间才适合逐排列比对。

按以下顺序可复现短预算、单链、固定轮数与消融。`EP=36` 意为 Ribbon 扫 36 次或 Flow 单向扫 36 次（双向 18 对），5 秒只是防卡上限。这些标签与默认的定时主试验分开。

```powershell
python -B "$src/run.py" e13 short02 .2 wide cost mix risk tight fixed
$env:EP=1
$env:PACK=0
python -B "$src/run.py" e13 single 3 wide cost
$env:DEP=1
python -B "$src/run.py" e13 shallow 3 wide cost
Remove-Item Env:DEP
Remove-Item Env:PACK
$env:EP=36
python -B "$src/run.py" e13 stable36 5 wide cost mix risk tight fixed
$env:HAUL=0
python -B "$src/run.py" e13 noHaul 5 wide cost
Remove-Item Env:HAUL
$env:TT=0
python -B "$src/run.py" e13 noTwins 5 wide cost
Remove-Item Env:TT
$env:JOIN=0
python -B "$src/run.py" e13 noJoin 5 mix risk tight fixed
Remove-Item Env:JOIN
Remove-Item Env:EP
foreach ($tag in 'short02','single','shallow','stable36','noHaul','noTwins','noJoin') {
    python -B "$src/audit.py" $tag
}
```

## 1. 统一定价

冻结当前解的 `W=Q+G`，给有向边的缺损定价 `D(x,y)=100-S(x,y)+.002 W R(x,y)`。把路径首尾接到同一个哨兵，涉及哨兵的两条边缺损取相同常数（全解比较时相消）。原解第 `i` 条边视作端口 `x_i | x_{i+1}`。使用端口 `i` 的出口和 `j` 的入口接出 `x_i→x_{j+1}` 时，记

```
g[i,j] = (D[i,i] + D[j,j])/2 − D[i,j]
```

完整重连时出入口各用一次，所有 `g` 之和就是旧缺损减新缺损。未闭合状态不支付欠口假边的缺损。总预测收益还要减 `W ΔC / B`。这是对数目标切线估计（上界），只用于搜索；完整解重新算费用、质量与风险并按原目标比较，全程保留最优。`port.cpp` 有公共计分和最初的单欠口对照实现。

## 2. Ribbon：一、双欠口之间的交替环

把顺序视作若干已锁住的有向路径。用一条或两条不计价的虚拟接头暂时把它们排成一条完整路径，以便准确计算**当前摆法**的整笔运输费、先后和位置。无须在每一步都能以随机边闭合并得分。

- 初始化可以在任意旧边欠账。单欠口时再取两条未动过的旧边，双欠口时只需再取一条旧边。按当前环上的顺序设这三个接头为 `(u,v),(a,w),(b,h)`。改接为 `(u,w),(a,h),(b,v)`，有向路径仍然连通；支付其中一条或两条新边，余下的成为下一层欠口。双欠口的关键是**每拿一个新端口，可以只要求一条新边够好**。也测试全部结清。已付边锁住不再拆。
- 粗筛用稀疏有向邻居表，在 `g` 上加端口稀缺度、近远及运输预估。`HAUL` 比较把 `x_i` 移到 `x_{j+1}` 前和把 `x_{j+1}` 移到 `x_i` 后两种价格，取小并限幅。这只是一种候选优先级，真正重连仍用两块的 `O(C)P(B)−O(B)P(C)` 逐笔入账。全窗且边少时只检查可能带约束的移动位置。默认每个中间摆法也必须合法（硬预算在闭合时检查）。
- 同层两种欠口各自竞争，按未闭合累计收益、开口两端影子价格与短期禁忌筛选。哈希和端口截断是启发式去重。最后一层最多涉及 `2d+1` 个原端口。一次搜索能返回多条可闭合的链，`PACK` 模式用区间 DP 合并原位置支撑不相交者，合并后重验目标。停滞时允许沿略亏的已闭合解走若干轮再回退。
- 单轮主量级约 `O(n²K + d·(w1 K² + w2 K)·检查代价)`，最坏合法性检查需扫描旋转区间及关联 DAG 边。`DEP=12, WW=140, TT=180, KK=8` 是默认深度、两个池宽与邻居数。普通三切重接只是状态转移，决策和结算的单位是整条链。

## 3. Flow：双向跨位输运 DP

窗或偏序较紧时，中间摆法也必须可行会直接封死不少通路。第二核只要求正在搭建的前缀可行。以旧排列的下标作坐标，维护最早未取的 `b`、从 `b` 起 64 位的已取集合和当前尾点。在固定深度 `step`，`b` 由 `step` 和位集的 `popcount` 唯一确定。候选有最早欠项、已取连续段的下一个、方向邻居及强制到期项，位运算检查前驱。取 `z` 时，尚未取且在旧序先于 `z` 的集合记 `A`，新增逆序费用正好为

```
O[z]·P(A) − P[z]·O(A)
```

每个逆序对只计一次。相同位集和尾点合并；束内给未归还的整段数、跨度和端点可接性定价，并为不同第一欠项与尾点留机会。保留可回到原序的状态。位窗限制的是**相对最早未取项**的超前量，路径可以持续很长。

反扫时反转方向、窗口、DAG，费用差翻号。两向各保存若干前缀，换到同一坐标系，若前后不交且中间仅余 0 至 3 个任务则试接。两端之间的逆序已各计一次，合并时需退回一次；真正输出前仍完整验算。`JOIN=48` 为默认每层保留的接合候选数，`JOIN=0` 关闭接合。主循环按候选数和束宽线性增长，双向接合有 `O(n JOIN²)` 对照项。

## 4. 选核和已知限制

对每个任务按当前序固定所有前驱和后继位置，在原窗上夹出可移动区间，平均长度除以 `n` 得可动率。`>0.48` 选 Ribbon，否则选 Flow；不看文件名或点号。可用 `E13_RIBBON=1/0` 强制。阈值只在开发环境试用，不是最优性保证。

Ribbon 的临时连通和合法性、锁边、候选截断、深度上限都可能错过真正有利的改接。Flow 的 64 位截断、定价和束宽会丢掉先亏后赚的调度；同状态只留一个线性化分最高者，在预算很紧时会漏掉可行 Pareto 点。两核均未建立跨生成族泛化，也未处理从零找合法排列。整程接入时应在外层预留读入、验解、尾部时间；模块中的全局缓存按单实例单次调用组织。

## 5. 人造跨越证书

`barrier.py` 生成 `n=m=180` 的简单障碍。起点为恒等排列，首尾固定，其余窗全开，边为 `1→2..n` 和 `n−1→n`。所有 O、p 相同，C 与顺序无关，R 恒为 0。原弧值 70，选奇数 `k` 个间隔为 4 的切口 `c_i`，将 `c_i→c_{(i+1) mod k}+1` 定为 72，其他弧值 0。

任何使用至少一条 0 弧的排列至多赚 `2k<70` 再损失至少 70，不能改进。若只走 70/72 弧，由于首尾固定，每个切口都要提供恰好一个出口、接收恰好一个入口。一个切口用上新弧就迫使下一个也用，即只能全旧或全新。全新时依次来到编号 `0,2,4,... mod k` 的切口，奇数性保证覆盖每段且最终通到末端，故确为唯一严格改善，也是最优。这证明少于 `k` 条变边的任何一次操作都无效。

单轮关掉打包后，原端口数上界为 `2d+1`。测试中 17、25 弧障碍在默认 12 层解开；27、33 弧在 12 层失败，调至恰好 13、16 层分别解开。该例专门检验长链能力，费用退化、可行性近乎无约束，不代表随机开发图上的收益。
