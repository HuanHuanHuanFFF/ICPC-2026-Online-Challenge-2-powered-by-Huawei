# 抽插距离的四角交错差 / Mixed differences of insertion distance

For the specified two-parent slot-flip model on 500 labels, the positive extreme of a mixed difference in insertion distance is 91 and the negative extreme is −228. Different concrete instances attain the two ends.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/knowledge/four-corner-sharp-distance.md) · [证据所在目录 / artifacts](../../archive/competition/knowledge/)

**想知道什么？** 同一对合法父词已经选定。用 A、B 表示两组同步开关，S 表示已经接上的背景。若知道只开 A、只开 B 各须抽出重插多少个任务，能否相加预测一起开的代价？在 500 项的完整规范双亲模型中，相加最多会**少算 91 项**。反方向最多会多算 228 项；两个端点各有不同的真高分原生见证。

**精确定义。** 统一以旧父词给任务编号。U(X)=n−LCS(旧父词,翻 X 的词) 是从旧词得到该角最少需抽出重插的任务数。A、B、S 是同一固定父词对的、两两互不相交的**完整规范原分量**集合；允许同色跨段、多色任意嵌套。记 d=U(S)+U(S∪A∪B)−U(S∪A)−U(S∪B)，即相加模型的有符号误差。对 n≤500 恒有 −228≤d≤91；在 n=500 两端都达到。即使加强为 A、B 都是真高分 H 上完整列同步类、四个角真在 H，两个锐端不变。H 只按该固定立方体内的原窗、DAG、硬费用和不低于较差亲本的原始分数定义。不能在原图上随手倒标一个轴来换正负号。

**+91 怎么看见？** 四组内段宽 24、24、24、23 的同一份原生 n=500 输入（499 个结构任务，加一项固定末尾）有 95 个规范原分量。按原费用和相邻收益算，完整 2^95 个开关组合中恰 8 个过父本线，恰三个真同步类。固定 S，四词最长公共子序列长分别为 191、191、191、100：两个开关分开均不再多搬，一起开却要再搬 91 项。实际 64 对门内词已逐对用二次 LCS 复算。原生 [输入、双亲原包](../../archive/competition/evidence/interpolation/sync-class-dynamics/positive-macro-bounds.tar.gz)（内 `sync-macro-positive/native/lens-500-width24-24-24-23.in.gz` 及同前缀 `-parentA.out`/`-parentB.out`）与[硬门证明原包](../../archive/competition/evidence/interpolation/sync-class-dynamics/positive-macro-bounds.tar.gz)（内 `sync-macro-positive/README.zh.md`）分开保存，大域不是逐角枚举。

**为什么没有 +92？** 证明始终固定同一对分别最优的输入链 P、Q，不在中途换成另一对更有利的平局。它依赖两层：
1. [真实切口的有向行程](../../archive/competition/evidence/interpolation/sync-class-dynamics/sync-macro-signed-runs/SIGNED-RUNS.zh.md)，正文 SHA 0eeb555c…：在共同的背景分量上，P、Q 争用哪些真实任务、各自能进入哪些间隙，用两条共端格路划开。给每次损失同时配上两种相反方向的真实跨口任务；未选任务必须偿还每个切口的净流。由此 d≥93 至少需 505 项，先得到 d≤92。
2. [92 的两种临界形状均不可行](../../archive/competition/evidence/interpolation/sync-class-dynamics/sync-positive92-endpoint/EXCLUDE92.zh.md)，正文 SHA 52ae186c…：若 d=92，500 个实体任务必须由一个背景原分量与收费孔完全占满，只可能正负各 4 孔或各 5 孔。两种形状所需/能有的未选背景分别为 120/116、114/112，均矛盾。定义域中的真 +91 例于是证明上界锐。[独立反证的短比较式原包](../../archive/competition/evidence/interpolation/sync-class-dynamics/sharp-positive-signed-runs.tar.gz)（内 `sync-endpoint-refill-check/README.zh.md`）还给了 12 项反例，说明这步为什么离不开临界无漏项。负端另由[全域下界及原生取等原包](../../archive/competition/evidence/interpolation/sync-class-dynamics/macro-sharp-negative-and-positive-lens.tar.gz)（内 `sync-macro-lenses/GLOBAL-NEGATIVE.zh.md`）给出，不是更换标签得来的。

**不是什么。** +91、−228 的单位是最少重插的任务数，不是原题分数、线上排名、时间收益或任意未给父词全局搜索的保证。也不主张达到某端点就是好的比赛动作。普通历史对到底有没有接近，这一证据与上面的锐界必须分开看。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
