# 单机复查

起点为 [PLAN](PLAN.md) 所列 dev 输入和上轮原日志。大文件不在仓库。主百秒种子 6067990547，短时根种子 7189214737。读取条件为 `build/cf2291/offline5h` 中有哈希匹配的 `cases` 和 `runs/ref`。若缺，参考[旧离线复现](../../offline5h/REPRODUCE.md)，新跑轨迹的时钟和摘要会不同，不可假定等同归档。所有命令从仓库根目录启动，用独立的 `build/cf2291/offline10h/corridor` 保存大件。压缩阶段脚本先核图和轨迹摘要。评分器单位按题面放大 1,000 倍。

`drive.py` 自动切换工作目录到本目录，子进程开低优先级。启动前核对本批 CPU 账、停机标志和物理可用内存，限额不作跨轮授权。C++ 计时以 Windows 高分辨率时钟计入口到回溯的墙钟，包含被抢占，排除旧轨迹解压。新机应在新计算目录中复建。普通二进制 g++ 13.1.0、Python 3.14、NumPy 2.4.6。

~~~powershell
$d='research/experiments/offline10h/corridor'
$w='build/cf2291/offline10h/corridor'
$b="../../../../$w"
python -B "$d/drive.py" 40 scan.py
python -B "$d/drive.py" 50 pack.py
python -B "$d/drive.py" 50 pack.py --mode roots
$cases=Get-ChildItem "$w/AL262-after" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 test.cpp -o "$b/ribbon.exe"
python -B "$d/drive.py" 40 "$b/ribbon.exe" tiny
foreach ($c in @(75,1500,15000)) {
    python -B "$d/drive.py" 50 "$b/ribbon.exe" assist $c "$b/assist$c.csv" @cases
}
python -B "$d/drive.py" 20 assist.py assist75.csv assist1500.csv assist15000.csv
python -B "$d/mkprobe.py" --build --label c3
$traces=Get-ChildItem "$w/c3" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 chain.cpp -o "$b/chain.exe"
python -B "$d/drive.py" 60 "$b/chain.exe" 250 26 "$b/AL262-roots" "$b/c3.csv" @traces
python -B "$d/drive.py" 20 chain.py c3.csv
python -B "$d/live.py" --build --folder c4b
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 market.cpp -o "$b/market.exe"
python -B "$d/drive.py" 90 "$b/market.exe" "$b/market.csv" @cases
python -B "$d/drive.py" 15 market.py
python -B "$d/drift.py"
python -B "$d/live.py" --label c6 --folder c6a --arms 0 1 2 3 4 5 6 --seed 73226937 --seconds 1.35
~~~

编译命令中的 `$b` 为子进程相对路径。live.py 的 `--summarize` 仅重读结果。已归档同名目录若二进制身份不同会直接停止，不覆盖存量。

后续实验按次序接上。C6 CSV 中为兼容 C4 使用相同列名，`calls` 为触发次数，`good` 为扫描候选弧数，`nodes` 为实际完成轮数，`own` 是重算进程时钟秒，`saved` 为每次调整平均绝对加价除以 σ 后的累计量，无任何直接得分含义。C9 同表中 `calls` 为联合重排次数，`good` 为有真分改善的次数，`rec` 为组合多处的改写数，`nodes` 为截断窗数，`h` 是扫描窗数，`own` 为直接计费秒，`saved` 是即时纪录增益（空算臂为假设值）。

~~~powershell
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 subsets.cpp -o "$b/subsets.exe"
python -B "$d/drive.py" 140 "$b/subsets.exe" 250 "$b/subsets.csv" @cases
python -B "$d/drive.py" 30 subsets.py subsets.csv
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 history.cpp -o "$b/history.exe"
python -B "$d/drive.py" 30 history.py 0
$prior=Get-ChildItem "$w/prior" -Filter "dev0-*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName
python -B "$d/drive.py" 50 "$b/history.exe" 250 "$b/AL262-roots" "$b/early0.csv" @prior
python -B "$d/drive.py" 20 history.py early0.csv
python -B "$d/jointlive.py"
python -B "$d/live.py" --label c9 --folder c9a --arms 0 1 2 3 4 5 --seed 372281109 --seconds 1.35
~~~


C10 与 C11 不改正式候选。C10 原件重放断言、C11 自然链真实回补统计均在本地运行。C12 是 dev1 的 4.52 秒筛选，1.35 秒筛选留在 dev0，所有二进制同操作者开发反馈有关。大图输出默认重读缓存，现有版本若重编后哈希变化，应使用新目录。

~~~powershell
python -B "$d/fork.py" --build --folder c10a
python -B "$d/recovery.py" --build --folder c11a
python -B "$d/recovery.py" --folder c11b --split 1 --seed 644933792
python -B "$d/full.py"
python -B "$d/drive.py" 45 g++ -O3 -std=gnu++23 corridor.cpp -o "$b/corridor.exe"
python -B "$d/drive.py" 50 "$b/corridor.exe"
python -B "$d/drive.py" 130 "$b/corridor.exe" 1000000 1 "$b/restrict.csv" @cases
python -B "$d/drive.py" 25 corridor.py restrict.csv
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 geodesic.cpp -o "$b/geodesic.exe"
python -B "$d/drive.py" 140 "$b/geodesic.exe" 10
python -B "$d/drive.py" 30 project.py --write
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 project.cpp -o "$b/project.exe"
python -B "$d/drive.py" 100 "$b/project.exe" "$b/project.csv" "$b/donors.txt" @cases
python -B "$d/drive.py" 25 project.py
python -B "$d/tide.py"
python -B "$d/live.py" --label c16 --folder c16a --arms 0 1 2 3 4 5 --seed 113177339 --seconds 1.60
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 lattice.cpp -o "$b/lattice.exe"
python -B "$d/drive.py" 100 "$b/lattice.exe" 8
python -B "$d/drive.py" 60 "$b/lattice.exe" real "$b/donors.txt"
python -B "$d/full.py" --folder c16b --split 1 --seed 867095722 --modes c16-0 c16-1 c16-2 c16-4
~~~

C16 同表 `calls` 为路径求解次数，`rec` 为累计缓存更新次数，`good` 为单向超过当前最佳者，`nodes` 为总打分标签数，`active` 为进入前缀重组的链数，`over` 为双向取优后胜者，`adopted` 为胜者替换后续链次数，`own` 和 `saved` 与 C9 相同。

硬预算及混合图使用同一份 donors 文本，dev 以外只使用上轮的 116 图压力输入。无须另购软件。

~~~powershell
python -B "$d/drive.py" 40 g++ -std=gnu++23 -O3 pareto.cpp -o "$b/pareto.exe"
python -B "$d/drive.py" 100 "$b/pareto.exe" 50000
python -B "$d/drive.py" 150 "$b/pareto.exe" "$b/donors.txt" "$b/pareto.csv"
python -B "$d/drive.py" 50 pareto.py
python -B "$d/drive.py" 100 "$b/pareto.exe" wide 50000
python -B "$d/drive.py" 150 "$b/pareto.exe" wide "$b/donors.txt" "$b/wider.csv"
python -B "$d/drive.py" 50 pareto.py wider.csv
python -B "$d/verify_orders.py" --official
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 panels.cpp -o "$b/panels.exe"
python -B "$d/drive.py" 70 "$b/panels.exe" 30000
python -B "$d/drive.py" 130 "$b/panels.exe" "$b/panels.csv" "$b/donors.txt" @cases
python -B "$d/drive.py" 25 panels.py
python -B "$d/context.py" --build
$all=Get-ChildItem "$w/c20" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 context.cpp -o "$b/branch.exe"
python -B "$d/drive.py" 90 "$b/branch.exe" "$b/AL262-roots" "$b/c20.csv" @all
python -B "$d/drive.py" 40 context.py --report c20.csv
python -B "$d/drive.py" 45 g++ -O3 -std=gnu++23 replay.cpp -o "$b/replay.exe"
python -B "$d/drive.py" 60 "$b/replay.exe" "$b/AL262-roots" "$b/replay.csv" @all
python -B "$d/drive.py" 20 replay.py replay.csv
python -B "$d/transfer.py"
python -B "$d/live.py" --label c23 --folder c23a --arms 0 1 2 3 4 5 --seed 501309571 --seconds 1.65
~~~


分箱、身份与可变长块。C24 的 arm 0 为完整未来排名，1–6 给最大位移 1/2/4/8/16/32 件，7–9 对目标位置分别按 8、32、128 个槽分箱，10–12 用方向平移 4/16/64 再稳定排序，13/14 用 O/p 全图线性斜率，15 为随机 8 件真目标，16 为随机扰动。C25 的 0–3 给最大位移的 2/4/8/16 件的正方向，4–7 反方向，8–11 随机方向，12–15 分别全体方向、全反、移位者随机、全排列打散。C26–27 的 mode 0 为单件一隙，1 大位移任务，2 大位移共同连续块，3 取上一次变化中的任务（若无上次则全平，按位置取前 k），4 取低总邻值的任务。C27 取消相邻件上限，CSV 的 labels 为实际存储有效间隙数，evalRate 为“同隙比较次数”占“有效间隙+同隙比较”的比重，不与 C26 的跳跃比例比较。

~~~powershell
python -B "$d/drive.py" 40 g++ -std=gnu++23 -O3 partial.cpp -o "$b/partial.exe"
python -B "$d/drive.py" 120 "$b/partial.exe" "$b/partial.csv" @cases
python -B "$d/drive.py" 20 partial.py
python -B "$d/signs.py"
python -B "$d/drive.py" 45 g++ -std=gnu++23 -O3 gaps.cpp -o "$b/gaps.exe"
python -B "$d/drive.py" 50 "$b/gaps.exe" 15000
$dev0=Get-ChildItem "$w/AL262-after" -Filter "dev0-*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName
python -B "$d/drive.py" 210 "$b/gaps.exe" 8 1 "$b/gap0.csv" @dev0
python -B "$d/drive.py" 35 gaps.py gap0.csv
python -B "$d/runs.py" --build
python -B "$d/drive.py" 140 "$b/runs.exe" 10 0 "$b/gapall.csv" @cases
python -B "$d/drive.py" 30 gaps.py gapall.csv
python -B "$d/drive.py" 50 g++ -std=gnu++23 -O3 movers.cpp -o "$b/movers.exe"
python -B "$d/drive.py" 120 "$b/movers.exe" "$b/AL262-roots" "$b/movers.csv" @all
python -B "$d/drive.py" 35 movers.py movers.csv
~~~

链内操作对比。C29 的 rec 是重新过线次数，active 为重新过线后又换更深位置且超过根的次数，over 包含触发前已有的全程纪录，不能归因为救援。C30 的 active 改为触发后链峰值严格高于原峰与链首，over 只数触发点之后的新增纪录。saved 在两者中都是中断点到建议重排的累加变化，与最终分差无直接映射。C31 同源分支的 win0–5（以及 gain0–5）分别相对实际所用的双亲、两条回退轨道、再并入链首、该时刻历史最高、全链最高与链首、全链结束时历史最高。

~~~powershell
python -B "$d/latch.py"
python -B "$d/live.py" --label c29 --folder c29a --arms 0 1 2 3 4 5 --seed 12507367 --seconds 1.55
python -B "$d/checklatch.py"
python -B "$d/drive.py" 45 g++ -O3 -std=gnu++23 checkopen.cpp -o "$b/checkopen.exe"
python -B "$d/drive.py" 40 "$b/checkopen.exe"
python -B "$d/floatlive.py"
python -B "$d/live.py" --label c30 --folder c30a --arms 0 1 2 3 4 5 --seed 154731901 --seconds 1.65
python -B "$d/alternative.py" --build --run
~~~

C32 以后，顾及撤销账中断位置，先跑完整 C30 生成器得到本机完整路径模板，再接块压缩。C33 的模式值见 [计划](PLAN.md)，C30–34 对照均共用内部 4.52 秒或预定短时的单线程运行时钟。只用开发输入。

~~~powershell
python -B "$d/full.py" --folder c30b --split 1 --seed 741815283 --modes c30-0 c30-1 c30-2
python -B "$d/drive.py" 50 g++ -O3 -std=gnu++23 blocks.cpp -o "$b/blocks.exe"
python -B "$d/drive.py" 80 "$b/blocks.exe" 50000
python -B "$d/drive.py" 90 "$b/blocks.exe" "$b/block.csv" @cases
python -B "$d/drive.py" 20 blockeval.py
python -B "$d/piecewise.py"
python -B "$d/live.py" --label c33 --folder c33a --arms 0 1 2 3 4 5 --seed 343510781 --seconds 1.65
~~~

C34–35。收集统计信号时以完整图为单位，最后固定与首次引入只是两种会计方法。C34 从 C33 已生成的未压缩源中注入实验记录，必须先跑 C33。

~~~powershell
python -B "$d/debt.py" 4
python -B "$d/live.py" --label c34 --folder c34a --arms 0 1 2 3 4 5 --seed 857692911 --seconds 1.80
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 lifetime.cpp -o "$b/lifetime.exe"
python -B "$d/drive.py" 50 "$b/lifetime.exe" "$b/lifetime.csv" @cases
python -B "$d/drive.py" 30 lifetime.py
python -B "$d/drive.py" 30 strata.py
~~~

## 直接复核新参考解

从零计算只需依次生成 AL262-roots（前文 pack.py 的 roots 模式）、旧实例及旧日志，不依赖 C1–C35 的算子结果。C36 起的整理脚本还读主控 [T18 旧见证](../evidence/cp-valid.csv) 作逐图对照，仅用于汇总，不作为输入。C36 的候选编号见 [portfolio.cpp](portfolio.cpp)，0/1 双向、2/3 双向带预算支配、4 四种前缀混合、5–7 分别 k 为 3、4、5 的截短区间、8/9 前八块或单任务。两份同命令重复数据各列身份和所有输出须一致，耗时例外。C36 的 3,344 个带预算方向中有 4 个末标签需三阶有理式排除，其余均通过首阶整数式。

~~~powershell
python -B "$d/drive.py" 30 oldpack.py
$all=@(Get-ChildItem "$w/oldpairs" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName)
python -B "$d/drive.py" 55 g++ -std=gnu++23 -O3 portfolio.cpp -o "$b/portfolio.exe"
python -B "$d/drive.py" 140 "$b/portfolio.exe" "$b/AL262-roots" "$b/portfolio.csv" @all
python -B "$d/drive.py" 30 portfolio.py
python -B "$d/frontcheck.py" portfolio
python -B "$d/drive.py" 140 "$b/portfolio.exe" "$b/AL262-roots" "$b/portfolio-cert.csv" @all
python -B "$d/drive.py" 15 leaf.py
python -B "$d/drive.py" 55 g++ -O3 -std=gnu++23 breed.cpp -o "$b/breed.exe"
python -B "$d/drive.py" 350 "$b/breed.exe" 0 18 4 "$b/AL262-roots" "$b/c37" @all
python -B "$d/drive.py" 30 breed.py c37
python -B "$d/frontcheck.py" c37
python -B "$d/drive.py" 55 g++ -O3 -std=gnu++23 multi.cpp -o "$b/multi.exe"
python -B "$d/drive.py" 75 "$b/multi.exe" 12000
python -B "$d/drive.py" 350 "$b/multi.exe" "$b/AL262-roots" "$b/c38" 0 @all
python -B "$d/drive.py" 25 multi.py c38
python -B "$d/frontcheck.py" c38
python -B "$d/drive.py" 60 g++ -O3 -std=gnu++23 tracepop.cpp -o "$b/tracepop.exe"
python -B "$d/tracepop.py"
python -B "$d/frontcheck.py" c39
python -B "$d/integer.py" --make --run
python -B "$d/discharge.py"
python -B "$d/self.py" --make --run
python -B "$d/drive.py" 30 minimum.py
~~~

所有 C39/C40 输入原件都按记录在旧运行 JSON 的哈希检查，图按顺序共用 `one-trace.bin`，不得并行执行同目录两个步骤。C39 时间阶段 1000 包含前 64 份及主链 phase≥2 的所有记录，2000 进一步加入全部较早记录。旧轨迹大件不推送，若无固定摘要对应材料，则可复核已发布真分见证、微例和算法，不能复现该档案上的全域最优声明。C39 全程约 1.64 百万份真实记录，不人为剔除任何低分合法排列。

## 32 纪录尾段

[集成入口](tail.py) 生成全量文本即可，无额外工具。以下是验证命令。C44 的 `paid.py` 用独立时钟细分检查采集和合流的成本，并断言最后一份合法纪录仍位于环内。实际评测时只保留 `integrate(s)` 返回的程序，不含离线插桩。

~~~powershell
python -B "$d/drive.py" 40 g++ -O3 -std=gnu++23 tailcheck.cpp -o "$b/tailcheck.exe"
python -B "$d/drive.py" 60 "$b/tailcheck.exe" 10000
python -B "$d/drive.py" 40 tailcheck.py --pack
$archive=@(Get-ChildItem "$w/c43" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName)
python -B "$d/drive.py" 50 "$b/tailcheck.exe" "$b/AL262-roots" "$b/c43.csv" @archive
python -B "$d/drive.py" 20 tailcheck.py
python -B "$d/paid.py" --build --run
python -B "$d/drive.py" 50 g++ -O3 -std=gnu++23 guards.cpp -o "$b/guards.exe"
python -B "$d/drive.py" 25 "$b/guards.exe"
python -B "$d/clean.py" --build --run
~~~

[C45](guards.cpp) 覆盖不存在合法根、单件、质量为零、环覆盖、时间退出、硬预算舍弃和真实标签碰撞。独立 AL262 尾段的 clean.py 是本次单件研究样本和发布压缩对照，**不替换主控带防超支逻辑的发布版本**。

## 放宽前缀支撑

先完成上文 C39 及 C43 轨迹打包。下面 C47 至 C51 的临时文件仍只占用一图。整数证书和可表达性以指定旧档案为准。重放若以新轨迹替代，部分断言或文件名可能不再适用。脚本按本轮档案作回归测试。

~~~powershell
$all=@(Get-ChildItem "$w/oldpairs" -Filter "*.bin" | Sort-Object Name | Select-Object -ExpandProperty FullName)
python -B "$d/drive.py" 55 g++ -std=gnu++23 -O3 jump.cpp -o "$b/jump.exe"
python -B "$d/drive.py" 35 "$b/jump.exe" 1600
python -B "$d/drive.py" 110 "$b/jump.exe" 4 "$b/AL262-roots" "$b/c43" "$b/c47" @all
python -B "$d/drive.py" 15 jump.py c47
python -B "$d/frontcheck.py" c47
python -B "$d/drive.py" 15 space.py
python -B "$d/drive.py" 50 g++ -std=gnu++23 -O3 islands.cpp -o "$b/islands.exe"
python -B "$d/drive.py" 30 "$b/islands.exe" 2200
python -B "$d/islands.py"
python -B "$d/frontcheck.py" c48
python -B "$d/islandcert.py"
python -B "$d/triple.py" --build
python -B "$d/frontcheck.py" c50
python -B "$d/tripleproof.py"
python -B "$d/drive.py" 40 width.py
python -B "$d/hops.py" --build --limit 80
python -B "$d/frontcheck.py" c53
python -B "$d/drive.py" 35 support.py
python -B "$d/drive.py" 35 limits.py
python -B "$d/unseen.py" --build
python -B "$d/scales.py" --build
~~~

[C50 逐图前沿索引](data/frontier-index.csv) 指明最优序来源，按 case 查 [原 H5](../../offline5h/findings/reference/frontier.jsonl)、[C39](data/c39-verified.csv)、[C48](data/c48-verified.csv)、[C50](data/c50-verified.csv) 的 order 列，每项为从 1 起的任务号。每图只能计一次。c50.csv 一图可能有多次 attempt，最后一次 root 对应索引分值。c51.csv 的 order 是被三次式排除的反例，不能当作候选。frontcheck.py 调用的原评分器源码位于 build/cf2291/files/local_scorer.cpp，脚本校验 SHA-256。若只有已发布见证与输入，可将指定 order 写成一行空格分隔整数，用该图旧本地评分器复查，无需先跑长时间搜索。

C54、C55 的 arc、slot、prefix、move、transition 列记录缺失项的数量，零表示逐项均已见。C56 的模型 0、2、4 对应原始、加 .05 位置、再加 .2 费用，奇数模型用同一代价的完整指派约化费。C57 在相同计算中对单件前驱改用位计数，另开 6–29 号费用组合，参数见 [汇总表](data/scales-summary.csv)。C56/57 取末状态时固定初始求解器与种子，求候选时不使用目标断点。计时列单位为 ns，汇总为 ms。

C58 依赖 C57 本地生成的单件版源。总耗时报告来自 [usage.py](usage.py) 按进程名称分组，只有本机留存账本时才能重算。仓库材料的快速核对只运行最后一条命令即可。

~~~powershell
python -B "$d/shortlist.py" --build
python -B "$d/usage.py"
python -B "$d/review.py"
~~~

[review.py](review.py) 只读仓库文件，核查路径、脚本可解析性、尾段指纹、64 图见证与索引、两个残余叶的有理不等式及 128 份实钟记录。它不枚举域，也不替代有图输入的官方本地评分器。
