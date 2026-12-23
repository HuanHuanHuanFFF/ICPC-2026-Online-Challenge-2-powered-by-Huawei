# 由关联关系恢复实分歧点 / Recovering real ramification from an incidence relation

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-real-ramification-from-one-relation.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

固定原01或03；以经过该网唯一秩2点 $[F]$ 的**所有实铅笔**为顶点，若两支不同且有一份正定度量使二者 Lie 维数均为4，则连一条无向边。这张抽象图不预留任何名字、系数、坐标、距离、拓扑、导数或数值度量。

**结论：恰有三个图连通分量。** 唯一有限分量在01是完全图 $K_{26}$，在03是 $K_{18}$，其全部顶点恰是旧内蕴 249 次映射 $\phi$ 的实临界方向。另两分量不可数，各自图直径恰2；即使不预选两个射影圆的取向，关系也把普通方向分成两类，对应局部保向、反向（名称可以互换）。因此任意集合层面的重标都不能将两原网的共同极小关系对齐。原来“每支笔单看可线性合同”，遗失的全局信息在一个布尔关系中已经重现。

**证明。** 先任选源、靶实射影线的取向。由双笔充要准则（`net-two-minima-crossratio.zh.md`，私库 blob `1fc232f6b41e64b1f1b15629bc8457699f2227cf`），两临界点靶值不同就连边，所有原临界值互异；一临界一普通不连边。普通点之间，靶值相同就不连；靶值不同只有射影导数满足 $0<\mathcal D_\phi(p,q)<1$ 才连。在同一源仿射图与同一靶仿射图中
$$\mathcal D_\phi(p,q)=\frac{(p-q)^2\phi'(p)\phi'(q)}{(\phi(p)-\phi(q))^2}.$$ 
导数异号必不连。

任取同号的两个普通点 $p,q$（容许其靶值相等）。因旧图的实简单临界数至少18，且临界值互异，可选临界点 $c$ 满足 $\phi(c)$ 与两靶值均不同。$c$ 两侧导数符号相反；沿与 $p,q$ 同号的一侧取靠近 $c$ 的普通点 $z$，则 $\mathcal D_\phi(p,z),\mathcal D_\phi(q,z)$ 都从正侧趋0。故整个充分小的单侧开区间都是二者的公共邻点。这同时说明每个普通点不可数度，同号类是一个直径至多2的分量，且两种符号因简单实临界点都出现。

直径不是1：取任一普通实靶值，旧证给原01的实原像至少23且有向度绝对值5，原03的实原像至少9且有向度绝对值3。因此该纤维中每种局部取向至少各有两点（数目是 $(N\pm\deg_\mathbb R\phi)/2$），同靶值不连，却已有公共邻点。整体三分量和有限度顶点的读回结论随即成立。引用的实分歧与纤维界来自已封 `REAL-FIBRES.zh.md`，SHA-256 `434c37ac8d209aed16e5725f746abbe8304cd44f52a648aebadf771d90ba3367`。没有构造或抽样新的物理输入、顺位或竞赛输出。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
