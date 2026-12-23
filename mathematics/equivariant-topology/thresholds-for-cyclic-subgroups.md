# C120 的循环子群与三类临界阈值 / Thresholds for cyclic subgroups of C120

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-subgroup-thresholds.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

仍取固定原120名上的 16 个循环子群，并非引入新物理实例。$h$ 表示普通无限自由 $EC_d$ 的首个目标支撑数；$c$ 表示某个有限维可缩 $C_d$-CW 源的首阈；$e$ 表示某个总胞数有限的可缩源的首阈。约定若阈值超过原112层，仅表示在原件中无箭；表内120由“单正则轨只有全单形才有全群固定点”记出。按原轨含入与等变折回，三种问题的正反方向均只需一条 $d$ 轨。令 $s$ 为 $d$ 的最大素幂因子；对于 $d=1$ 单独定义三阈皆1。其余各个原子群满足
$$
     h=\min(d,2s), \qquad c=\min(d,3s), \qquad e=d.
$$

|原子群阶 $d$|最大 Sylow 阶 $s$|无限自由 $h$|有限维可缩 $c$|有限胞可缩 $e$|
|---:|---:|---:|---:|---:|
|1|1|1|1|1|
|2|2|2|2|2|
|3|3|3|3|3|
|4|4|4|4|4|
|5|5|5|5|5|
|6|3|6|6|6|
|8|8|8|8|8|
|10|5|10|10|10|
|12|4|8|12|12|
|15|5|10|15|15|
|20|5|10|15|20|
|24|8|16|24|24|
|30|5|10|15|30|
|40|8|16|24|40|
|60|5|10|15|60|
|120|8|16|24|120|

**证明。** 对素幂群，$h\ge d$ 是 [Knudsen–Weinberger, Prop. 4.3](https://doi.org/10.2140/agt.2026.26.1585) 的素群下界，且若有限维可缩源可达，则由自由胞延拓 $EC_d$ 也可先映到这一可缩源，故 $c\ge h$。全轨心给 $d$ 处三个上界。混合阶时，最大 Sylow 是非自正规化的正常真子群，故同一论文给 $h\ge2s$；这时 $d\ge2s$。

对 $d>2s$ 的混合阶，在 $Y=K_{2s}$ 上重复v5的整Tate归纳，**只**要求平凡子群层的顶同调作用整零，不要求与 $j=2s+1$ 有关的任何非平凡层整零。每个 $p\mid d$ 及其每个 $p$ 幂子群直到满Sylow，其 $Y$ 的固定层都是连通的，因为 $2s\ge 2p^{v_p(d)}$。故沿每个纯 $p$ 串先实现所需的 $p$ 整除性，再在全局用各 $[C_d:P]$ 对顶作用作Bezout消去，得到普通零伦的等变自映。一如前附页，对每个有限维自由源可逐骨架用此箭消边，再以有限群的有限Postnikov截面塔得真正 $EC_d\to K_{2s}$。这不是从第 $2s+1$ 到 $2s$ 的相邻降维定理直接套，因为该相邻箭未必存在。

若 $d>2s$，则剩余 $Q=C_{d/s}$ 至少三阶。在 $2s\le m<3s$ 时，原 $K_m$ 的满Sylow固定集是一张 $d/s$ 名的完全图，无 $Q$ 的几何固定点。对任一有限维可缩源，固定集模 $p$ 无环，故其到图的映射可提升万有树而迫 $Q$ 固定点，详见前页。由此 $c\ge\min(d,3s)$；上界来自期刊 Cor. 3.10 与 Thm. 1.2 证明里的有限维模型，也可在全单形处用不动点。有限胞可缩源上的循环生成元Lefschetz数为1，故 $e=d$。

原论文[《On the analog category of finite groups》Theorem 1.1及其脚注](https://msp.org/agt/2026/26-4/agt-v26-n4-p12-s.pdf)特意把 $3$-special 情形从通用极值结论留出。原16子群中的 $C_{12},C_{15},C_{24}$ 真属于这一类（$3\cdot4,3\cdot5,3\cdot8$）。它们在本计算中的普通 $\mathrm{acat}$ 分别为 $7,9,15$，都严格小于各自的阶减一上界 $11,14,23$；但**有限维可缩源**却直到全单形才可达。这里只确认这三个实有的循环群，未把结论推给任意非交换 $3$-special 群，也没有作全文献优先权声明。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
