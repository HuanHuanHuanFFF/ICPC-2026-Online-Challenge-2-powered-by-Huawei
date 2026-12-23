# 循环群作用的等变 K 指标测试 / Equivariant K-index tests for a cyclic action

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-eight-sixteen-twentyfour.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

仍取原 $G=C_{120}$、$K_m$；对任一 $G$-空间 $X$，记完整整复表示环消失理想
$$
        I(X)=\ker\bigl(R(G)\longrightarrow K_G^0(X)\bigr).
$$
真实 $G$ 箭 $E\to K_m$ 必有 $I(K_m)\subseteq I(E)$。考察**所有**有限自由 $G$-CW 测试空间，不仅是单个维度、单位元或某个指定Euler类：

| 要求 | 原标号最大支撑数的首阈 |
|---|---:|
| 每个有限自由 $E$ 均通过**完整整复表示环理想**的必要检验 | **8** |
| 每个有限自由 $E$ 都有真正的 $G$ 箭到 $K_m$（亦等价于 $EG$ 有箭） | **16** |
| 还要求某个单一**有限维可缩** $G$-CW 源真能到 $K_m$ | **24** |

后两项已由前页证明；各列是不同量词，不要求同一测试空间在三栏扮演一样的对象。这里填第一项，并指出中间的失败能发生在某个**有限维自由透镜球的原球面覆盖**上，虽然没有给出其最小维数。

**$m\ge8$ 的全测试整消灭。** 若 $x\in I(K_m)$，对每个素数 $p\mid120$ 取满Sylow $P$。它的一个原名整轨重心在 $K_m$ 内，故 $\mathrm{res}^G_P x=0$。给定有限自由 $E$，$x$ 的像是 $K^0(E/G)$ 的一个虚束 $z$；拉到 $E/P$ 后为0。对有限覆盖 $E/P\to E/G$ 使用复向量束按纤维取直和的转移及投影公式，就有
$$             [E\times_G \mathbb C[G/P]]\,z=0.$$
有限维CW上的虚秩零理想在每个连通分量都幂零（乘法提高骨架过滤）；故左乘的置换束在 $p$ 局部为单位：它等于秩 $[G:P]$ 的单位加一个幂零元。于是 $z_{(p)}=0$。对 $p\nmid120$ 用平凡子群，$x$ 本来虚秩零；秩120此时也为单位。整阿贝尔群的元素若在所有素局部化均为0则原来为0，故 $z=0$。不要求 $E/G$ 的整K群无挠，也不是把置换束直接写成它的秩。

**$m\le7$ 的同一自由测试。** 用 $P=C_8$ 的原正则窗名和标准字符 $t$。由已证的整表，$b=(1-t^4)(1-t)^4$ 在 $K_7$（因而在任一更低骨架）为零；15个Sylow轨可折到一个轨，所以这说的是整个原120名在 $P$ 作用下的K类。诱导 $w=\mathrm{Ind}_P^G b$ 仍在 $I(K_m)$，限回 $P$ 为 $15b$。取 $G$ 的原循环忠实字符 $x$ 的九重复表示的单位球 $E=S^{17}$，这是自由作用，完整复K消失理想由球余纤维和复Bott等于 $(1-x)^9$（取对偶字符只差单位）。若 $w\in I(E)$，限制到 $P$ 再取本原八次根 $\zeta$ 必有 $15(1-\zeta^4)(1-\zeta)^4\in(1-\zeta)^9$。但在 $\mathbb Z[\zeta]$ 的二进素 $\pi=1-\zeta$ 上，15为单位、$1-\zeta^4=2$ 赋值4，故左侧整赋值恰8，矛盾。于是首阈确为8。

**不是仅有无限源的失败。** 对每个 $8\le m\le15$，若所有有限奇球 $S^{2a-1}$（同一忠实字符的单位球）都有真 $G$ 箭入 $K_m$，取 $S^\infty=EG$，每一有限骨架可包含在一个这样的有限奇球中。前页的有限Postnikov紧性引理将给 $EG\to K_m$，与期刊中最大Sylow的下界16冲突。因此至少一个这样的有限自由球实际没有图。可是刚才第一项保证不仅该球，而是**每一个有限自由 $G$-CW** 的完整整理想检验都不拒绝。更强地，只在 $m=15$ 挑到一个有限反例球就足够：若它能映到更低层，复合原包含便能映到15层。因此存在**同一个**有限自由球在这八个目标全失败而全体环理想都放行。没有把整体环理想的必要性说成完整的等变K理论映射障碍，也未宣称已知最小反例球维数。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
