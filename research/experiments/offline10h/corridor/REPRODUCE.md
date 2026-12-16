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
