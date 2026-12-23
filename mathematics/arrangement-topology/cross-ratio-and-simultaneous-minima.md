# 交比与过点线性系的同时极小化 / Cross-ratios and simultaneous pencil minima

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-two-minima-crossratio.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

对象仅为两张冻结三型网01、03，同 `fixed-two-nets-uniform-metric-spectrum.tar.gz`（SHA-256 `698eed56746a2abf8a53c190a53b1375b2d7317cbfeea30dd48707b9786f08b8`）。原件的过 $[F]$ 实铅笔由实射影方向 $p$ 参数化；每一支单独遍历正度量时，Lie维数最小为4、最大为124251。旧复几何曾从同一个网得到内蕴249次有理映射 $\phi:\mathbb P^1\to\mathbb P^1$。以下把**旧时分开研究**的两个对象直接联系起来。

**双笔定理。** 给定相异实方向 $p,q$。能否找到**同一个**实正度量，使两笔同时取旧极小值4，恰按以下情形：

* $\phi(p)=\phi(q)$：不能。
* 靶值不同且二者都临界：能；恰一处临界：不能。
* 靶值不同且二者都正则：当且仅当
$$0<\mathcal D_\phi(p,q):=\frac{(p-q)^2\phi'(p)\phi'(q)}{(\phi(p)-\phi(q))^2}<1.$$

式子可在避开四个点的无穷标记后任择实仿射坐标。源、靶独立作射影换坐标均不改其值：Möbius一阶导之积除两点差的平方，本身就是原来两点差平方的倒数。

每个度量**至多**能让同一原网的两支过点笔取到4；这个上界在两份实物上都取到。原01有26个实临界方向、03有18个，且原有限证已证不同临界点靶值均不同，故任取其中两支都可同达极小（分别325、153组），任取三支都不可能。它不宣称这325或153组已列尽全部可行的数学二元组；常规两点由上述导数条件而非临界点数量决定。

## 从三维活动面到一个二阶Gram条件

记 $K=\ker F$，$F=a\wedge b$，$M_p$ 取原过点笔的一个非 $F$ 形式；取原Pfaffian向量 $u_p,v_p$（分别249、248次），原恒等式为
$$M_pu_p=0,\qquad M_pv_p=-Fu_p,\qquad Fv_p=0.$$
$\ker M_p=\mathbb Ru_p$ 且 $u_p\notin K$；$\ker(M_p|_K)=\mathbb Rv_p$。各 $R_p=\langle u_p,v_p\rangle$ 是同一原直纹面的两两不交的射影母线，$u_p$ 在固定250维子空间 $U$ 描绘有理正规曲线，所有 $v_p$ 在补空间 $T$ 内；任意三条不同的 $u_p$ 线线性独立。各 $A,B,F$ 在 $T\times T$ 全零。

固定 $G$，令 $S=K^{\perp_G}$ 即 $\operatorname{im}(G^{-1}F)$。主包证出某一过点笔极小当且仅当其活动空间正好三维。此时活动空间必是 $S\oplus\mathbb R v_p$：其与 $K$ 相交的一线 $L$ 在 $G^{-1}M_p$ 下落回活动空间且与自身垂直，因此映到 $S$，即 $M_p(L)$ 灭 $K$；只可能 $L=\mathbb Rv_p$。全空间的唯一核线 $u_p$ 必在活动空间，因为补在 $K$ 且该处算子可逆。所以 $S$ 含一向量 $z_p=u_p+c_pv_p$。若三支同时极小，把 $S$ 沿 $T$ 投到 $U$ 不会超过二维，却须含三根独立的 $u_p$ 线，不可能。

对两支，$z_p,z_q$ 不成比（母线不交）；又 $S\to V/K$ 为同构，故 $\beta=F(u_p,u_q)$ 必非零。此即靶值不同。当 $\beta\ne0$，任意这样的 $z_p,z_q$ 已张成 $K$ 的补 $S$。在 $V=S\oplus K$ 取正交度量，$G_S$ 可任意；要使两个候选活动三面不再扩大，只需分别检查 $M_p z_q$ 及 $M_q z_p$ 在 $K$ 上的两根协向量。定义 $m_p(x,y)=x^tM_p y$，以及
$$\alpha_p=m_p(z_q,\cdot)|_K,\qquad\alpha_q=m_q(z_p,\cdot)|_K,\quad c=m_p(u_q,v_q),\quad d=m_q(u_p,v_p).$$
在 $v_p,v_q$ 上读两协向量的行向量恰为 $(\beta,c)$ 和 $(d,-\beta)$：混合取值用上述 $M_iv_i=-Fu_i$，加的两项 $c_i v_i$ 不变这些值，因为 $T\times T$ 全零。$M_pz_p$、$M_pv_p$ 都灭 $K$，另一支亦然。故两个三面都不变，当且仅当有某非零标量 $a_0,b_0$ 满足
$$G_K(v_p,\cdot)=a_0\alpha_p,\qquad G_K(v_q,\cdot)=b_0\alpha_q.$$
正定性真正要看的就是
$$\begin{pmatrix}a_0\beta&a_0c\\b_0d&-b_0\beta\end{pmatrix}.$$
若两非对角都零，可各选符号令两对角正；若仅一者零，不可对称；若两者非零，置 $b_0=a_0 c/d$ 后，两对角同正迫 $cd<0$，行列式正又恰迫 $\beta^2+cd>0$。反之只要二阶矩阵对称正定，就在 $\langle v_p,v_q\rangle$ 上取它，并让 $\ker\alpha_p\cap\ker\alpha_q$ 为正交补取任意正度量，得到要求的全部线性等式。可直接选 $c_p=c_q=0$。两个三面果真各为活动三面（其维不能小于3），不是必要条件被误当充分。

## 内蕴有理映射读出 $c,d,\beta$

局部令 $M(x)=B-xA$，$u(x)$ 用同一齐次原向量在此图的取值。微分 $M(x)u(x)=0$，并用 $M(x)v(x)=-F u(x)$ 后得到
$$c=-(p-q)F(u_q,u'_q),\qquad d=-(q-p)F(u_p,u'_p).$$
由 $\phi=[a(u):b(u)]$ 以及 $\beta=F(u_p,u_q)$，两导数皆存在的仿射图上直接约得 $-cd/\beta^2=\mathcal D_\phi(p,q)$；其中 $c=0$ 等价于 $q$ 临界，$d=0$ 等价于 $p$ 临界。代入二阶Gram条件即全部定理。

一个局部读法：若 $p$ 为普通点，则在仿射参数中
$$\mathcal D_\phi(p,p+h)=1+\tfrac16\{\phi,p\}\,h^2+O(h^3),\qquad \{\phi,p\}=\phi'''/\phi'-\tfrac32(\phi''/\phi')^2.$$
故 Schwarzian 的负号使邻近两点可以同时极小，正号则排除；零时不能仅凭这项判断。例如每个简单实临界点附近、但不在临界点上，该导数主部为 $-3/(2h^2)$，因此两份原网也确有非临界的可同达二元组。

26/18实分歧数为旧 `REAL-FIBRES.zh.md`（SHA-256 `434c37ac8d209aed16e5725f746abbe8304cd44f52a648aebadf771d90ba3367`）的既有精确隔离证据；源值互异、根向量与原件指纹见同题主包。本文不算新分数、方向坐标、物理例子或答案，也不把两个数学极小维数当作赛程最优。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
