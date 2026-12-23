# 补空间的楔和型与乘积型 / Wedge versus product in fixed complements

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-sum-difference-wedge-product.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

原01、03的实正度量锥 $\mathcal P\cong\mathbb R^{124750}$；$D_p$ 表示该网过 $F$ 的第 $p$ 支铅笔恰取最小 Lie 维数4的**全部正度量**。这里“避开两个极小”指从 $\mathcal P$ 删去两者的**并**，不是只删二者同时极小的交集，也不是要求生成满代数。记 $p=-1,q=1$，即固定原和、差两支 $\langle F,B+A\rangle,\langle F,B-A\rangle$。则
$$\begin{aligned}
01:\quad&\mathcal P\setminus(D_p\cup D_q)\ \simeq\ S^{991}\vee S^{991},\\
03:\quad&\mathcal P\setminus(D_p\cup D_q)\ \simeq\ S^{991}\times S^{991}.
\end{aligned}$$
这是**真实同伦型**，未声称同胚。两个固定三型网每一支有序笔按相同系数均可合同，甚至每一支的极小度量空间自身亦相同；差异在是否能同时实现，以及这些度量族如何相遇。

## 子流形和横截性

由主包过 $F$ 的完整被动层分解，$D_p$ 是闭光滑子流形，余维 $4\times248=992$。将原 $K=\ker F$ 写成496维辛补 $H$ 加根线 $r$，496维被动面恰是图 $H\to r$；给其与三维 $M_p$ 正交补各任取正度量（三维活动总是满转动），得到所有 $D_p$。底为 $\mathbb R^{496}$，可缩，正度量纤维分别维123256、6。因此 $D_p\cong\mathbb R^{123758}$，另一 $D_q$ 亦然（此处 $\cong$ 可取微分同胚）。

令 $a=123758$，$m=124750$。已签名的原系数求值包 `net-named-two-pencils.tar.gz`（Git `8219b8cc8085ee1ed3d3ad66535578b33012d083`）给01两者不相交、03两者正则允许相交。二级Gram准则给后者 $D_p\cap D_q\cong\mathbb R^{b}$，$b=122766=2a-m$。为避免单从维数猜横截，以下核对微分。

取固定补 $\langle u_p,u_q\rangle$ 于 $K$，任意 $S=K^{\perp_G}$ 的图坐标为 $u_p\mapsto X\in K$、$u_q\mapsto Y\in K$。加 $G_S,G_K$ 即正度量的局部光滑自由坐标。$D_p$ 的独立条件是 $X\in\mathbb Rv_p$（496条）以及 $G_K(v_p,\cdot)$ 比例于 $\alpha_p=M_p(u_q+Y,\cdot)|_K$（496条）；因 $\alpha_p(v_p)=\beta\ne0$，该行的比例由对角 $G_K(v_p,v_p)$ 光滑而唯一确定。$D_q$ 互换 $p,q$，要求 $Y\in\mathbb Rv_q$。先安排 $X,Y$ 两组独立线约束后，所剩的两行各自在495维补方向上的条目均为独立自由坐标，分别被定出。余下的共同非对角条目须同时满足
$$G_K(v_p,v_q)=\tfrac{c}{\beta}G_K(v_p,v_p)=-\tfrac{d}{\beta}G_K(v_q,v_q).$$
在允许的正则情形 $c,d\ne0$，此三坐标内有两个**线性独立**条件；总数恰 $2\cdot496+2\cdot495+2=1984$，所以相交真正横截。若两者皆临界则 $c=d=0$，此处只剩一个条件，交余维1983，不可假装横截。

## 由交集到补空间的整同伦型

对两闭半代数集 $D_p,D_q$，紧支 Mayer–Vietoris 可用同时三角化或闭覆盖的常层短正合。每个 $D_i\cong\mathbb R^a$。01无交，故紧支上同调仅 $H_c^a=\mathbb Z^2$。03有交 $\mathbb R^b$，$b+1<a$，故另外恰添 $H_c^{b+1}=\mathbb Z$。Alexander 对偶给补空间 $\widetilde H_{991}=\mathbb Z^2$；03另有且仅有 $\widetilde H_{1982}=\mathbb Z$。补空间均单连通（分层一般位置，余维992）。

01取两支独立正向法向小球的经线球，以路径联至公共基点。两球给出同调同构的楔和映射（各自在对应子流形的亚历山大链环类上取单位，在另一类取零）。03取一相交点，横截坐标为 $\mathbb R^b\times\mathbb R^{992}\times\mathbb R^{992}$，两族分别由最后两块中的一块为零给出。两块中各取小经线球，得到到全局补中的乘积球映射。它在991阶给两个整经线基；在1982阶也给单位：分别避单一 $D_i$ 的全局链环上同调类限制到小产品，恰为两因子对偶的单位生成元，相乘后在产品基本类配 $\pm1$。故该产品基本类在全局唯一的 $\mathbb Z$ 中本原，而非多重。两边均有CW同伦型，单连通的同调 Whitehead 定理遂给上列楔／积对照。

## 临界方向的另一种固定拓扑

只取原 $r=26$（01）或 $r=18$（03）个实临界方向。每个 $D_i$ 可缩，每两者的交按双临界Gram计算同胚 $\mathbb R^{122767}$，也可缩；任三者交空（投到原249次正规曲线的三条不同核线线性独立）。有限闭半代数覆盖可同时三角化成子复形覆盖，交与并的包含是余纤维；故并空间的同伦型是覆盖神经，即 $K_r$，分别为300或136个圆的楔和。这个结论是**度量空间本身**的同伦型，区别于先前仅关于参数图上的有限连通块。若改问这些临界极小族之并的**补**，同一闭覆盖的紧支上同调直接给约化整同调：991阶 $\mathbb Z^r$，1981阶 $\mathbb Z^{\binom r2}$，其余为零；不从此宣称该补又是特定的楔或积。

全部原件、符号、源表与交比判别来自此前既有同题文件，未生成或测试任何物理题、任务顺位、竞赛答案或分数。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
