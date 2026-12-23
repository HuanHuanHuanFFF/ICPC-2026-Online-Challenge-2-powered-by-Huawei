# 临界补空间中可由球面表示的同调类 / Spherical classes in the critical complement

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-critical-complement-wedge.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

仍只研究冻结的01、03两张499维实形式网。记正度量空间为 $M=\mathbb R^{124750}$（正定锥经矩阵对数），$D_i$ 是第 $i$ 支实临界过点铅笔恰取最小 Lie 维数4的度量族，$r$ 在01为26、03为18。前件 `net-sum-difference-wedge-product.zh.md`（Git `c64bfe8319c2fc5b3ce7ff3155bfd441c3ea4136`）只给出其并的补空间同调。现在有实际的整同伦等价：
$$
M\setminus\bigcup_{i=1}^{r}D_i\quad\simeq\quad
\bigvee^{r} S^{991}\;\vee\;\bigvee^{\binom r2}S^{1981}.
$$
因而两个原物的高球分别为325和153个。它们与横截相交的正则两支所给的乘积顶类（1982阶）不同。

**1．临界对干净相交，但不横截。** 置 $c=992,m=124750,a=m-c,b=m-2c+1$。各 $D_i\cong\mathbb R^a$，每两者的交 $E_{ij}\cong\mathbb R^b$，无三交，皆闭半代数。由前件的度量坐标，先各自安排 $X\in\mathbb Rv_i,Y\in\mathbb Rv_j$ 两组独立线条件（各496），再有两个各495维的独立行约束，最后两个Gram行在共同非对角项都要求其为零；既有两条临界导数为零，确只有一个独立微分。合计1983，恰为 $E_{ij}$ 实余维。故整个交上 $T_i\cap T_j=TE_{ij}$，不是仅从交集的维数猜测干净性。

在每个交点，两子流形的局部模型因而是
$$\mathbb R^b\times (\mathbb R^{c-1}_x\oplus\mathbb R^{c-1}_y\oplus\mathbb R_z),\qquad D_i:\ x=z=0,\quad D_j:\ y=z=0.$$
例如分别以 $(e,x),(e,y)$ 参数化两子流形使其在 $x=y=0$ 处为同一 $e$；在环境一张仿射图把两参数化相加减掉共同参数化，再加最后一个补方向 $z$。因切空间干净，原点导数可逆，逆函数定理给所写坐标。邻域可缩小以避开其余有限个闭族。

**2．一对的第二个关联次数是球形的。** 小乘积球邻域的补径向缩到 $S^{2c-2}$ 去掉赤道 $S^{2c-3}$ 内的两个不交坐标 $S^{c-2}$，记被去掉的并为 $Z$。赤道补由 $x,y$ 单位化，缩到 $S^{c-2}\times S^{c-2}$。整球补等价其赤道补的非约化悬挂：在经纬坐标 $(v,t)$ 中，令连续函数 $h(v)\in[0,1/2]$ 恰在 $Z$ 取零；用 $t>-h(v)$ 与 $t<h(v)$ 两个开集（各含其极点）覆盖，上下集沿纬度收至极点，交集沿纬度缩回赤道补。悬挂积的分裂
$$\Sigma(A\times B)\simeq\Sigma A\vee\Sigma B\vee\Sigma(A\wedge B)$$
于是给一张局部 $S^{2c-3}=S^{1981}$ 的连续映射，代表当地最高约化同调的**整生成元**。这一步排除了只知全局同调而杯积或附着映射仍未知的漏洞。

**3．局部球在全局取单位，而非若干倍。** 小开邻域 $U$ 到 $M$ 的包含，在Alexander对偶下把补的同调映为坏集紧支上同调的开嵌延零；同样可用定向流形的相对同调及其紧支对偶看自然性。有限闭覆盖的紧支Mayer–Vietoris是自然的：无三交，在所涉阶 $H_c^{b+1}(\bigcup D_i)$ 正好来自 $\bigoplus_{i<j} H_c^b(E_{ij})$ 的连接同构，因 $b,b+1<a$。在所选小邻域只有该二体，延零 $H_c^b(U\cap E_{ij})\to H_c^b(E_{ij})$ 是连通定向 $b$ 维流形的顶类单位，其他二体分量为零。故每个上述局部高球都给相应的**全局整基**。在各 $D_i$ 避开所有二交的点，用普通法向经球同理得到991阶整基。

最后把所有球用补中的路径接到同一基点。所成楔和映射由前件的完整同调计算成为整同调同构；补由余维992的一般位置单连通，且具CW同伦型，故由单连通同调Whitehead定理为同伦等价。同法对任意临界子集成立（将 $r$ 换成子集大小）。任取两支因此有三类可辨：不相容时为两低球的楔，正则且相容时为两低球的积，双临界时为两低球加一个1981球的楔。这里始终指避开所指定的各支极小，不是满代数度量的全体，也没有物理输入、答卷或比分。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
