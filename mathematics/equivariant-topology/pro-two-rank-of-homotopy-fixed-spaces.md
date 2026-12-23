# 固定同伦空间的自由 pro-2 秩 / Pro-2 rank of fixed homotopy spaces

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-homotopy-fixed-countable-rank.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

上一页把每个原层 $16\le m\le23$ 的 $\pi_1T_m$ 同时识别为 $H=C_U(Q')$，其中 $U$ 是秩91自由pro-2群，$Q'$ 是相对扩张 $D$ 中的十五阶补群。这里把上一页暂留的秩精确算尽：
$$\pi_1 T_m\cong (\text{可数无穷秩自由 pro-2 群})_{\rm abstract}.$$
这是完备群的**底层抽象群**，不是“可数自由离散群”。与 $m\ge24$ 的单连通层形成严格变化。

**任意有限正规覆层的放大。** 取 $K\triangleleft U$ 为特征开子群，$n=[U:K]$。原 $F_7$ 稠密于 $D$，故 $D/K=F_7/(K\cap F_{91})$ 是七环图某有限正则覆叠 $\Gamma_K$ 的甲板群。此图亦为十五顶完全图的 $n$ 重覆，其 Euler 数为 $-90n$。原核中 $K\cap F_{91}$ 的 pro-2 完备正是 $K$：这是有限2指数正规子群，自己的任何有限2指数正规子群在原核各有限陪集下的共轭之交仍为有限2指数正规子群。故 $K/\Phi(K)$ 就是 $H_1(\Gamma_K;\mathbb F_2)$。$Q'$ 在 $D/K$ 中仍有15阶，在覆图上自由；它所诱导的一阶同调作用就是上式的共轭作用，因为任取原 $F_7$ 中的同一有限甲板代表，差在 $K$ 内而仅变一个内自同构。于是奇数度平移平均和图的Euler式给出
$$
 \dim (K/\Phi(K))^{Q'}=1+6n,\qquad \dim K/\Phi(K)=1+90n.
$$
上一页的补群共轭证法同样适用于 $K\rtimes Q'$，表明 $H\cap K=C_K(Q')$ 满到第一个空间。因此它至少需 $1+6n$ 个拓扑生成元。这是每个特征开层的真下界，非从原91维模块的一次计算外推。

**排尽有限秩。** 倘若自由pro-2群 $H$ 有有限秩 $s$，其开子群 $H\cap K$ 的Schreier秩恰是 $1+(s-1)[H:H\cap K]$。于是对每个 $K$ 都有 $6[U:HK]\le s-1$。取一串特征开正规子群降至1（$U$有限生成，存在这样的可数邻域基）。由 $H$ 闭及紧性，$\cap_K HK=H$，有限指数的一致上界逼 $H$ 自己开。现取该邻域基里某 $K\subset H$；$Q'$ 会在整个 $K$ 上点态恒等，与已证的 $1+6n<1+90n$ 矛盾。因此其秩无限。$U$ 可数基紧群，其闭子群 $H$ 有可数稠密集，故至多可数拓扑生成；闭自由pro-2子群定理给其秩正是 $\aleph_0$。数学席独立得到同一覆图、逐层秩下界、Schreier矛盾，且核过甲板作用与共轭作用的识别。

这个计算不要求 $\Gamma$ 在模2意义良好，不将 $H$ 称为离散自由群，也没有向整映射空间高于一阶的群作外推。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
