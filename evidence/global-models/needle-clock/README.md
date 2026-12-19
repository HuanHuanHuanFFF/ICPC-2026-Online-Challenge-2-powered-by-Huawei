# 隔针引出的硬预算整链：细分全域的求解器
这不是普通图或可交版本；不识别的输入返回 2。针是窗口被固定到一个位置的真实任务，不是哨兵收益。只在指定结构中从原图识别所有链、所有可移动槽、真实窗、预算盘点，不读取历史答案。

## 为什么不必枚举交织
在相邻可移动槽之间，每隔段固定任务的 O、p 总量相同，记为 F_O、F_p。对可动身份 x 换成 o_x=O_x+F_O、p_x'=p_x+F_p，真实原费就等于可动排列的完整前后对和加固定常数：乘积展开给出固定针的前/后每一项；两端固定针、针—针项及 q 项均与可动顺序无关。

设每条独立可动 DAG 链的总 o/p' 都是同一个 r，而每条非空真前缀的偏差 sum(o_x−r p_x') 严格为正。任意两条链交织的跨链费用相对整段连接的超额，等于每个身份的 p_x' 乘以它出现时另一链已完成部分的前缀偏差，再对两链所有身份求和。偏差只在空/满时为零，故任意严格穿插正耗费；整链任意顺序同原费。当原 B 恰为这一底线，全部原图预算可行排列都由整链拼接。链等长且可动槽之间至少有一只固定针时，所有真实相邻收入/风险正好拆为「链→序段」的指派，原窗口逐名限制许可。链未必是按原始 O/p 判出来的整块。

## 在可行指派内还原真实非线性目标
记现稿 A=Q+G（所有量用题面千分整数）。真实对数切线蕴含任一不差现稿的候选满足线性改善 500000·(G_new−G)−A·(R_new−R)≥0。在整数最优指派下这给出可耗减价上限。对任一指派弧 i→j，它能出现在这个上限内的真完美匹配中，当且仅当「该边减价 + j 回 i 最短路」不超过上限。必要来自置换循环拆解及非负减价；充分为只交换这条回路。按剩余有向连通关系枚举局部匹配，再合并各组真实 G/R 与减价标签，可找到任何线性斜率也无法选中的真实赢家。有 work cutoff 时只能交回候选。

现存 C++ 是可复验研究原件，最后对数比较用 long double，`certificate=1` 表示完成了搜索/自锚流程，不应把极近分舍入说成任意输入的形式化机器认证。数学切线、整数候选集合与原图形状证明是不同层。正式移植前应单独检查极近分比较、零基础分与相同目标的边界。

## 复验
```sh
g++ -std=gnu++23 -O2 needle-clock.cpp -o /tmp/needle
python3 needle-clock-fixture.py varied 158160465 >/tmp/needle.in
/tmp/needle </tmp/needle.in >/tmp/needle.out
python3 needle-clock-fixture.py score /tmp/needle.in /tmp/needle.out
```
用 `counter` 替换 `varied` 得演示不受线性支持的 n=20 实例。实际 GNU++23 两例合法回验在 native-recheck.txt，都恰 C=B。普通域、5 秒等时和线上无结论。领导层回读到的结构自造对照：新 18 图的任意两链交换闭合对照 18/18 胜，平均 +0.35218（+0.12735 到 +0.57329）；非普通图，未把这个对照跑法包装成官方提分。

完整可重建输入的种子：`(BASE + (i+1)*0x9e3779b9)&0xffffffff`，zero BASE=0x6a56ce7d、i=0…11；risk BASE=0x193038ea、i=0…15；varied BASE=0xb5e90242、i=0…17。S/R 无目标植入；`counter` 是刻意构造的反例，不属于这些面板。

`verify-counter.py` independently enumerates all 120 allowable chain assignments of the n=20 fixture, checks original constraints, and certifies the strict winner using rational logarithm bounds. This stricter finite check verifies the pure nonlinear counterexample separately from the C++ implementation.
