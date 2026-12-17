# PALM–DEPTH · 时间全谱、链间两端锐界与不减大数的解法

A-revival R820–826，2026-12-16 H28，应 A-lead 的 PALM-TIDE 联合复核而写。全篇静态推导，无测试。先给结论：对正交标准化切口计数基，阶 j 的时间谱完全显式；三链以上时除一次阶精确零方向，链间因子的病态程度至多线性，且两端最坏都由两大链加一单件实现。故斜率很大的原公式或极小的格概率不等于标准化相关矩阵本身也指数病态。本文不保证构造高阶正交基、计算右端或还原任务价格的浮点精度。

## R820　对象

q 条非空链，长度 $m_i$，总长 n，等概率取保持各链内部顺序的全交织。$K_i(t)$ 为前 t 槽链 i 的占用量。记 $\downarrow j$ 为降阶乘。对超几何分布 $K_i(t)$ 取各阶正首项正交归一多项式，去常数。由 PALM-TIDE，阶 j 的非空指标恰为

$$
I_j=\{i:j\le \min(m_i,n-m_i)\},\qquad t=j,\ldots,n-j .
$$

不同阶正交，各阶协方差为 $W_j\otimes T_j$。以下固定一阶 $j\ge1$，忽略空集。令

$$
\varepsilon=(-1)^j,\quad R_j(m)=\frac{\binom m j}{\binom{n-m}j},\quad r_i=\sqrt{R_j(m_i)} .
$$

在活链上 $W=W_j$ 对角为 1，异链项为 $\varepsilon r_i r_k$。时间因子 $T=T_j$ 的对角为 1，$t<u$ 时

$$
T(t,u)=\sqrt{\frac{t^{\downarrow j}(n-u)^{\downarrow j}}{u^{\downarrow j}(n-t)^{\downarrow j}}}.
$$

这两个式子的来源是前后时刻均匀抽稀与异链占槽互斥。下文只需这两式。

## R821　时间谱及其特征向量

置 $N=n-2j,\ x=t-j\in[0,N],\ H=j(n+1-j)$。相邻相关数 $\rho_t=T(t,t+1)$ 满足

$$
1-\rho_t^2=H/[(t+1)(n-t)].
$$

由时间相关等于相邻项连乘，

$$
z^\top T^{-1}z=z_j^2+\sum_{t=j}^{n-j-1}\frac{(z_{t+1}-\rho_t z_t)^2}{1-\rho_t^2}.
$$

令 $B_x=(x+j+1)(N-x),\ D_x=x(N-x+j+1)$。展开可知 $H T^{-1}$ 的对角为 $j(j+1)+B_x+D_x$，相邻副对角为 $-\sqrt{B_xD_{x+1}}$。端点 $D_0=B_N=0$，$N=0$ 同样适用。取

$$
\pi_x=\binom{x+j}j\binom{N-x+j}j .
$$

因 $\pi_x B_x=\pi_{x+1}D_{x+1}$，令 $z_x=\sqrt{\pi_x} f(x)$，扣掉标量 $j(j+1)$ 后的算子在 f 坐标为

$$
\mathcal L f=B_x(f(x)-f(x+1))+D_x(f(x)-f(x-1)).
$$

它保持多项式次数，在 $\ell$ 次首项上乘 $\ell(\ell+2j+1)$：用 $D_x-B_x=(j+1)(2x-N)$ 与 $B_x+D_x$ 的二次首项 $-2$ 展开。由于自伴，权 $\pi$ 的 $\ell$ 次正交多项式即为对应特征函数，$\ell=0,\dots,N$ 已满维。配回标量得**全部特征值**

$$
\operatorname{spec} T_j=\left\{\frac{j(n+1-j)}{k(k+1)}:k=j,\ldots,n-j\right\}.
$$

故最大 $(n-j+1)/(j+1)$，最小 $j/(n-j)$，条件数 $(n-j)(n-j+1)/(j(j+1))$。特征值和由望远镜恰为 $n-2j+1$。

## R822　链因子的精确退化

q=1 没有指标；q=2 每个非空阶 $r_1r_2=1$，全矩阵谱为 0、2，每个时刻任删一链即可。

一般 q≥2 的 $j=1$ 有 $W=D-rr^\top$，$D_i=1+r_i^2=n/(n-m_i)$。因 $\sum r_i^2/D_i=1$，核由 $d=D^{-1}r$ 张成，即 $d_i=\sqrt{m_i(n-m_i)}/n$。在 $r^\perp$ 上二次型至少为 $n/(n-1)$ 倍平方模，故非零特征值均不小于 $n/(n-1)$（任意二维子空间与该超平面相交）。$I-W$ 非负且将正向量 d 映为自身，按 d 对角相似后行和为 1，故 W 谱不超过 2。若不删列，$Wx=b$、$d^\top b=0$ 时，先取 $D^{-1}b$ 再正交扣掉 d 方向即为最小欧氏范数解。删任一列虽不改拟合空间，却未必保持该条件数界。

## R823　二阶锐界

设 $q\ge3,\ j\ge2$。令 $a=\lceil(n-1)/2\rceil,\ b=\lfloor(n-1)/2\rfloor$，

$$
\gamma_j=\sqrt{\frac{(a+1-j)(b+1-j)}{(a+1)(b+1)}}\le 1-\frac{2j}{n+1}.
$$

记 $A_j=|W_j-I|$ 逐项取绝对值。只需证其谱半径至多 $\gamma_j$。单活链显然；n=4 的 j=2 也只有至多一条活链。先取 j=2，$n\ge5$。此时每条链 $m\le n-2$，可给单件补 $r=0$。令 $\lambda=\gamma_2$。因 $A_2=rr^\top-\operatorname{diag}(r_i^2)$，按对角归一得

$$
A_2\preceq\lambda I\iff
\sum_i f(m_i)\le1,\quad
f(x)=\frac{x(x-1)}{x(x-1)+\lambda(n-x)(n-x-1)} .
$$

非负对称阵最大特征值即控制谱半径，取向量逐项绝对值即可。在 $1\le x\le b$，$f(x)/(x-1)$（端点取延拓）递增：导数符号为 $\lambda n(n-1)-(1+\lambda)x^2$，由 $\lambda\ge1/3$ 足够。且

$$
f(b)/(b-1)\le1/(n-3).
$$

奇数 n 时 $a=b$，$f(b)=1/2$，正取等。偶数 $n=2M\ge6$ 时 $b=M-1$，$\lambda=\sqrt{(M-1)(M-2)/(M(M+1))}$，$f(b)=\lambda/(1+\lambda)$；用 $\lambda\le(M-2)/(M-1)$ 即得。

若全链不长于 b，则 $\sum f\le(n-q)/(n-3)\le1$。否则唯一大链长 x，余下总长 $d=n-x\ge2$ 至少分两条，每条不超 $d-1\le b$。同样的单调性给 $\sum_{\rm 余} f\le f(d-1)$（d=2 时余项全零）。而

$$
f(x)+f(d-1)\le1
\iff R_2(x)R_2(d-1)\le\lambda^2.
$$

右边的积为 $(x-1)(d-2)/[(x+1)d]$。两自变量 $x,d-1$ 和为 $n-1$，乘积在整数平分 a,b 最大；可由 $\log((z-1)/(z+1))$ 的凹性，或直接展开证明。

## R824　所有高阶与同时取等

若至少两活链，每对长度 $x,y$ 满足 $x+y\le n-1$。从 $A_2$ 到 $A_j$ 的对应项每升一阶要乘

$$
\sqrt{\frac{(x-k)(y-k)}{(n-x-k)(n-y-k)}}\quad (k=2,\ldots,j-1).
$$

先增大长度至和为 $n-1$，再用 $\log((z-k)/(z+1-k))$ 凹性，最大在同一整数平分 a,b。故逐项 $A_j\le(\gamma_j/\gamma_2)A_2$，这里右侧取相应主子阵，因子已望远镜。得

$$
1-\gamma_j\le\lambda(W_j)\le1+\gamma_j .
$$

取三条链长度 $(a,b,1)$，两活链的非对角绝对值正是 $\gamma_j$，上下两端同时取等。若 n 偶且 $j=n/2$，则仅一活链，$\gamma_j=0$ 仍然锐。

## R825　线性解法的一项数值防护

$j\ge2,\ q\ge3$。直接用 $1-\varepsilon r_i^2$ 作分母可能恰为零，且最长链的 $r_i$ 可很大。改为最后消最长活链（不必全排序），其他行必 $m_i\le b$，于是

$$
d_i=1-\varepsilon r_i^2\ge 2j/(n+1)\quad (i\text{ 非末}).
$$

已消行集合 E 令 $A=\sum_{k\in E}r_k^2/d_k,\ z=1+\varepsilon A$。当前 Schur 补仍为 $\operatorname{diag}(1-\varepsilon r_i^2)+\varepsilon rr^\top/z$，逐消元可验。第 i 主元及其下列为

$$
p_i=1-r_i^2 A/z,\qquad S_{\ell i}=\varepsilon r_\ell r_i/z \quad(\ell>i).
$$

每个主元 $\ge1-\gamma_j$，因为 Schur 补的二次型是原二次型对已消坐标取最小。偶阶 $z\ge1$，奇阶 $z=1-A\ge(1-\gamma_j)/2$：对已消主子阵按 $\operatorname{diag}(d_k)^{-1/2}$ 两侧缩放，最小特征值为 $1-A$，且 $d_k\le2$。空 E 直接取 1。

下三角单位因子在 $\ell>i$ 时为 $r_\ell \varepsilon r_i/(zp_i)$，所以前代、回代各用一个累计量，整个解每列仅线性。末行不必形成 $d_{\max}$，可直接以 $\sum_{k\in E}(r_{\max}r_k)^2/d_k$ 代替 $r_{\max}^2 A$，每个交叉乘积都不超过 $\gamma_j$。上述只回避指定的巨大量相减与零除，并非完整后向误差证明。

## R826　使用范围

例如每个 $j\ge2$ 的非退化块 $W_j\otimes T_j$，最小特征值至少 $2j^2/[(n+1)(n-j)]$，最大至多 $2(n-j+1)/(j+1)$。取精确正交坐标后，可在全阶直接用 TIDE 的时间双对角与 R825 的链消元；若另做截断或正则化，应明确是不同投影。这里所有谱界针对**均匀交织的标准化切口计数**，不直接转移到原始位置独热列、带额外窗或预算的子集、热搜索的经验分布，更不意味着评分改善。
