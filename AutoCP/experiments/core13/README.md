# 12 月 13 日主控实验

目标和线上进展以 [账本](../../CF2291A_STATE.md) 和 [复盘](../../CF2291A_REVIEW.md) 为准。实验存档在未跟踪的 `build/cf2291/core13/`，运行下列命令时使用尚不存在的新报告名。所有测试数据均为自造。

## 版本

从仓库根运行，`-B` 用来避免在模块目录中写 Python 缓存。已冻结的文件用新标签生成。

```powershell
python -B AutoCP/experiments/core13/assemble.py demo7 --twin .79 --gate --compete
python -B AutoCP/experiments/core13/relaybuild.py demo8 --compete
python -B AutoCP/experiments/core13/relaybuild.py demo82 --compete --hybrid --longer
python -B AutoCP/experiments/core13/pack.py demo82 demo83
```

- [assemble.py](assemble.py)：V5 加上 `budget13`、`rescue13`、`slot13`，`--plain` 用于去掉这些改动的消融。`--twin` 指定双臂阶段的基本时间份额。`--gate` 开启内部固定位置分流。`--compete` 写到 `AutoCP/CF2291A_<标签>.cpp`，否则写实验目录。
- [relaybuild.py](relaybuild.py)：接收 Flame A2 冻结件 `build/cf2291/relay13/candidateA2.cpp`，先核 SHA-256。A2 本身由工作区 `base.cpp`、B 阶段和新欠边实现构成，整程序版本已直接归档，无须生成器即可重交。[V8](../../CF2291A_v8.cpp) 保留 A2 时间分界，加高压力和稀疏分支。[V8.2](../../CF2291A_v8_2.cpp) 把高温阶段替成双臂，延长欠边时间。
- [pack.py](pack.py)：仅适用于本题这一批代码，非通用 C++ 压缩器。简化后必须编译并对照本地 GCC 13.1 `-O2 -DNDEBUG` 汇编的内容；若结果不一致会中止。Codeforces 实测 65535 字符限制，另为换行转码留空间。提交版 `v7_1`、`v8_1`、`v8_3` 分别对应 `v7`、`v8`、`v8_2` 阅读版。

## 评估

`duel.py` 的数据是新跑，不复用输出。`promote.py` 顺序比较两个固定对手。`--legacy` 指定此前没有使用的 test_v4 生成器种子。留出数据只在版本及门控冻结以后使用。

```powershell
python -B AutoCP/experiments/core13/promote.py v8_3 v7_1 NEW_TAG 123456 --also --legacy 1234
python -B AutoCP/experiments/core13/stats.py NEW_TAGvsv7_1 NEW_TAGvsv5
```

`stats.py` 的区间是对底图有放回抽样的描述，不能校正自造生成族偏离官方分布的问题。同一 `bind` 底图的不同预算先平均。`shapes.py` 改变同一底图的矩阵尺度，它的多个案例也不能作为独立样本。

## 机制与反证

- `probe.py`：`tiles.hpp` 切口分块 DP，断言每一步的切线增量和真实可行性。`tail.py`：通用同起点实验，要求已在 `build/cf2291/core13/` 保留同名 `*.base.out` 的 V5 强解。`fan_test.cpp`、`orbittest.cpp` 为相应入口。外加时间只用于检验潜在空间。
- `checkproject.cpp`：在删除固定位置后的时间轴上做双臂转移，对照原排列重算。`benchtri.py`：根切口三角定价，比较固定种子零温动作、真实费用和时间。`debtprobe.py` 与 `testdebt.py` 生成的本地多输出程序要交给 `tail.py` 并传绝对路径 `--src`，前者 `--modes 1023`，后者 `--modes 63`。
- `online.py`：读取专窗 `result.ps1` 保存的 25 点原始文件，先核实官方三位小数总和再写到 [逐点续表](../../CF2291A_online.csv)。它不提供网络和提交功能。
- `treebuild.py v9 --compete`：V8.2 接入独立 B2 冻结件，删去仅供消融的算法；`pack.py v9 v9_1` 缩短代码并对照汇编。`treetail.py tprobe` 从独立 `v9` 提取测试器，配 `tail.py --modes 255`。模式 0 是正常树，1 关闭长薄，2 截断两步，3～7 按不同频率与宽度补充按端口排序的三切口。`chordbuild.py` 基于 V8.2 而非 V9，四切口使用 `chords.hpp`。
