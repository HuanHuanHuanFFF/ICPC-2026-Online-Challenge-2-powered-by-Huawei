# 正定内积的例外分支有限性 / Exceptional branches for a fixed positive definite metric

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-every-metric-finite-exceptions.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

本文同属已封存的 `fixed-two-nets-uniform-metric-spectrum.tar.gz` （SHA-256 `698eed56746a2abf8a53c190a53b1375b2d7317cbfeea30dd48707b9786f08b8`）。不计算任何铅笔根或新的度量坐标。两份原网、两支固定来源和三种原形式同主包。

**命题。** 任一份原网，固定**任意**正定内积 $G$。所有不生成满 $\mathfrak{so}(499,G)$ 的实铅笔总共只有有限支。避 $[F]$ 的至多一支见主包。对过 $[F]$ 的铅笔用 $2k_\theta$ 记完全被 $F$ 灭掉的最大共同还原空间的维数（没有例外时为0），则有全度量共同成立的上界
$$\sum_{\theta\in\mathbb {RP}^1} k_\theta\ \le\ 58261.$$
这个数是有证明的界，**并非**例外的实际数量，更不宣称可取等。旧文只给每一支固定笔的泛度量、本轮主包给泛度量的所有笔；这里倒转量词，排除任何一个“坏掉一整束”的正度量。

## 1. 固定任何 $G$ 后，整条参数线不会失效

令 $C_\theta=G^{-1}M_\theta$，$M_\theta=sB-tA$，$\theta=[s:t]$。固定 $B_1,B_2$ 为 $G^{-1}\operatorname{im}F$ 的一组基（下标是两根固定向量名）；$K=\ker F$。$\mathcal S_\theta$ 是包含 $B_1,B_2$ 的最小 $C_\theta$-不变空间，亦即 $C_\theta^i B_b$ ($0\le i<499,\ b=1,2$) 的线性张成。在实正定空间中 $\mathcal S_\theta^{\perp_G}$ 正是被动空间；依原秩2引理，不满当且仅当此空间非零。以下改到复数域，只用于证明有限性；不把复对称双线性型误认为正定，也不套用实紧Lie分类。

如果存在无限多支实例外，则上述张成的所有499阶子式作为二元齐次多项式均恒为零。于是在复有理函数域上 $\mathcal E=\mathcal S^{\perp_G}$ 真为正秩 $r$，包含于固定 $K_\mathbb C$，且在 $C_\theta$ 下不变（交替性）。它确定到 Grassmann 的有理映射；平滑完备曲线 $\mathbb P^1$ 到射影 Grassmann 的有理映射可逐点延至全曲线，比如各点把子式的公共零因子除净。拉回普适子丛得秩 $r$ 的 $E\subseteq K_\mathbb C\otimes\mathcal O$。不变性是闭条件，而 $C_\theta$ 对 $s,t$ 线性，因此得到丛映射 $E\to E\otimes\mathcal O(1)$。原固定证书给的不只实点：每个**复** $\theta$ 都满足 $\ker M_\theta$ 是不在 $K_\mathbb C$ 内的一条线。因此这个丛映射每点都单射，行列式就给 $\mathcal O(r)$ 的一个处处不零截面。这在 $r>0$ 的射影直线上不可能，矛盾。故在函数域上 $\mathcal S$ 已是全空间，真实例外只有有限个。

## 2. 用原核直纹面把重数上界压到 58,261

在同一复有理函数域上，若两个向量及其 $C_\theta$ 幂的第一次线性关系发生于最高幂次 $q$，则来自次数1至 $q$ 的项各剥去一层 $C_\theta$，得到非零向量 $z(\theta)$ 落在 $\{C_\theta^i B_b:0\le i<q, b=1,2\}$ 张成中，且 $C_\theta z$ 落在 $\langle B_1,B_2\rangle$。非零性由第一次关系保证。因此 $M_\theta z\in\operatorname{im}F$。原证给
$$R_\theta=M_\theta^{-1}(\operatorname{im}F)=\langle u(\theta),v(\theta)\rangle,$$
其中 $u,v$ 的249次、248次系数分别张成互补的250维、249维固定空间 $U,T$。等式也可直接由 $M_\theta u=0,M_\theta v=-Fu$ 及 $\operatorname{im}M_\theta\cap\operatorname{im}F$ 是一线得出。

任何固定复线性子空间 $L$ 若泛参数时都遇到 $R_\theta$ 的非零点，维数至少249：若沿 $T$ 投到 $U$ 的交点分量泛为非零，那么 $\operatorname{pr}_U L$ 包含 $u(\theta)$ 稠密集的线，故张满 $U$；若该分量恒零，则 $L$ 自身包含 $v(\theta)$ 的全张成 $T$。而 $C_\theta^i B_b$ 的系数是次数 $i$ 的二元齐次向量，能在全部参数下承载这些 $z(\theta)$ 的固定空间至多 $2\sum_{i=0}^{q-1}(i+1)=q(q+1)$ 维。因此 $q\ge16$。这是**原来的高次核直纹面**对固定任意正度量仍然有效的限制，不是另造指示点。

依次按幂次取张成，其逐层维数新增量非增：$C_\theta$ 把相邻两个商满射到下一商。起始2、总和499，故有长度 $r_2=q$ 层各新增2，然后各新增1，至 $r_1$ 层为止，$r_1+r_2=499$。从本有的齐次列中选线性无关基，其行列式给一个不恒零的齐次二元式，次数
$$D=\binom{r_1}2+\binom{r_2}2\le\binom{483}2+\binom{16}2=116523.$$
在任何实点 $\theta$，若被动空间 $2k_\theta$ 维，这套列的秩至多 $499-2k_\theta$，故其行列式至少消失 $2k_\theta$ 重（用局部仿射参数，在该点对值矩阵作常数行列变换即可）。所有实项目根的重数和不超过次数，得所示界。证明未要求固定度量上选出的任何一个种子向量自己循环，也未枚举、估计或输出任何具体参数根或竞赛结果。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
