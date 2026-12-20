# 严格独赢与多层低谷的独立核验

只核对给定的自造变换族。没有在线测试、候选发现或同预算整稿对比。题面口径来自 [CF2291A](https://codeforces.com/contest/2291/problem/A)。

## 两份结论

- [连片翻转的极值、最强真子集间距和十位显示](../../knowledge/seam-amplitude.md)。先写的 [预测](predictions.md) 与 [扩展预测](extension.md) 分开保存。
- [双出现三叉族的非等峰、连续低分段和可达有向跳](tree/RESULT.md)。独立核对 [相邻研究的给定三叉图](../interpolation/ternary.py) 后只改两条有向边。见 [预测](terrace-predictions.md) 和 [两边平分的扩展](tree/BALANCE-PREDICTIONS.md)。

## 复现

从仓库根目录运行，下列常规命令不改写冻结输出。Python 3.10 以上，无需安装依赖。Lean 路径指向 4.33.1 的可执行文件。

~~~text
python -B evidence/seam-amplitude/construct.py
python -B evidence/seam-amplitude/audit.py
python -B evidence/seam-amplitude/extension.py
python -B evidence/seam-amplitude/terrace.py
python -B evidence/seam-amplitude/balance.py
python -B evidence/seam-amplitude/lean_check.py /path/to/lean
python -B evidence/seam-amplitude/check_files.py
~~~

前五项加 --create 可在缺文件时恢复相应输入或报告，已有资料仍须字节相符。gzip 文件比较解压后的原文，压缩字节可能随 Python 与 zlib 版本变化。最后一项仅核对本次冻结的实际文件字节。导出单个未压缩输入可用 python -B evidence/seam-amplitude/construct.py --native opt 250，或直接解开对应 .in.gz。所有压缩输入解压后都是原题 ASCII 格式。

## 连片图

首批 [23 图](cases/) 由 [独立读回脚本](audit.py) 按窗检验，逐任务按上下文计费，另算全部先后对费用，并以全部正费用差验证硬预算。未导入生成脚本。小图 \(k\le10\) 每一角实算。大图实算基角、单翻、相邻双翻与全部类别的见证排列。两种计费等式在这些角都独立核对。格点上的费用只含一次项，质量、风险只含一次项与相邻二次项，故前 \(2k\) 个插值角已决定全部账量。给定首位颜色与 \(h\) 次切换，由 \(k-1\) 个位置挑出 \(h\) 个，因而每类计数精确，合计 \(2^k\)。

共实算 14,265 个不同的输入与排列组合，3,157 个按端点数和切换数区分的类别。每份 500 任务图实算 997 个不同排列，375 类。原分以整数和有理数计算，指数用 26、27 次相邻交错和夹住，断言区间宽度小于 \(10^{-24}\) 原分。显示位的判定也要求整个区间在同一个舍入格内。对等分只接纳原始账户完全相同。核对 249 个 \(k\) 对应的证明常量属于数值复核，不能替代不等式的证明。

|原生输入族|检验用途|
|---|---|
|[opt](cases/opt-250.in.gz)|精确极值，首单翻只低约 \(9.92\cdot10^{-14}\) 原分|
|[quality](cases/quality-250.in.gz)、[risk](cases/risk-250.in.gz)|恒费下只准一个物理账户改变|
|[joint-milli](cases/joint-milli-250.in.gz)|同时改变质量、风险，仍保持恒费|
|[ties](cases/ties-250.in.gz)|去除费用差，出现真子集原分打平|
|[no-mix](cases/no-mix-250.in.gz)|仅去掉混接缝损失，两端原分同 opt，但最左单组已涨 0.39860213073459308|
|[show](cases/show-250.in.gz)、[record](cases/record-250.in.gz)|逐端十位记录的两种口径|
|[rightmost](extra/rightmost-250.in.gz)|只要求所有撤回角严格输，最左单组打平|

首批原始 [逐类账量](accounts.tsv.gz) 和 [分数、实算覆盖及输入 SHA](summary.json)。[扩展脚本](extension.py) 核对原达界族的最强真子集和十位上界，另外核对四份仅要求撤回角输的 [变体及明细](extra/summary.json)。

## 双出现三叉图

[独立检查](terrace.py) 重新构造等峰输入，比对 [原输入 SHA 及记录](../interpolation/ternary.json)。另有四份 [双边旧收益 0.001 的非等峰图](tree/unequal-4.in.gz) 和四份 [双边旧收益 50 的平分图](tree/split-4.in.gz)。[高低峰逐步记录](tree/steps.tsv)、[原窗枚举与路径明细](tree/summary.json)、[平分图读回核对](tree/split.json)。

Lean 重放只在独立临时目录中生成中间产物。原 [Barrier.lean](../interpolation/Barrier.lean) 的 transition、step_obstruction 与 [Terrace.lean](Terrace.lean) 的 nested_trace 均仅依赖 propext、Classical.choice、Quot.sound。前者给出抽象树半径，后者的输入为具体序列，证明嵌套低分段的索引与长度。题面映射、可达延伸、临界跳计数和实数计分没有声称全程形式化。

本地核验所用外部主件为 Barrier.lean 的 SHA-256 cc81e30f4a1800d20fbcb8404c3debaafae733be14483f1fde6e30d2de644da0，ternary.py 的 SHA-256 61631c37175aa8c599d0d7d3bee9c1845f6f063c67c361a508551be101cc3821。专有证据、源码与连片主题的实际 SHA-256 见 [清单](SHA256SUMS)。
