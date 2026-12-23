# 两链交织：逆序统计与换链统计 / Inversions and descents of two-chain interleavings

A binary word interleaves two fixed chains; inversion count and switch count measure different things. Without windows, two equal chains of length 250 give only 2.32485% linear explanation of switch-count variance from precedence indicators. The conditioning population is part of the result.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/knowledge/interleaving-law.md) · [证据所在目录 / artifacts](../../archive/competition/knowledge/)

给定两条顺序不可改的链 $A_1,\ldots,A_a$ 和 $B_1,\ldots,B_b$，$n=a+b$。一个二元词唯一确定一个排列。先在满足先后、窗和指定前缀的词中均匀抽取，另研究满足整数预算的条件分布。下文“无窗”指除两链本身之外无其他约束，另列的预算除外。记 $I$ 为 B 在 A 前的对数，$D$ 为相邻 BA 数，$J$ 为相邻 AB 数，$T=D+J$。用 $\mathcal B$ 表示题面预算。

**主要结论**

* 知道一个词的全部先后关系就能复原它。只允许这些关系做线性预测时，未解释的邻接方差有[精确正交公式](#任意位置窗下的正交分解)。均衡无窗 $a=b=250$ 时，全部先后指示一起只能线性解释换链数 $T$ 的 **2.32485%** 方差。
* 无窗、链内同质且费用随次序改变时，$C$ 与 $T$ 的协方差为零，$ab>1$ 时二者仍有精确二阶联系。预算把 $I$ 的上限压到 $ab/2-h$，$a/n$ 远离 0 和 1。$h\sim c n^{7/4}$ 时，换链数的均值下降约 $24 c^2\sqrt n$。此时通过率的对数已是负的 $\sqrt n$ 量级。见[硬预算下的连续极限](#无窗硬预算下的连续极限)。
* 把每组 $a$ 个 A 和 $b$ 个 B 限定在本组 $a+b$ 个位置，重复 $m$ 组。预算收紧时，换链次数可以增、减，或在二阶恰好抵消。**唯一抵消的正整数组长是 $(2,2)$**，其换链数均值移动一个标准差所需的预算缺口量级从 $m^{3/4}$ 推迟到 $m^{7/8}$。见[重复窗的方向与尺度](#重复窗的方向与尺度)。
* 预算截断能破坏有限样本的正交公式。无窗同质费用仍有[渐近投影公式](#硬预算下还剩多少非线性波动)。在中心以下 $o(n^2)$ 的面积缺口下，线性解释比例趋于零。在极窄的 $1\ll k\ll n^2$ 面积上限下，未解释比例趋于 $\pi^2/[3(\pi^2-6)]$。

这些是给定族的统计规律。没有生成候选、同预算终局或正式实交结论。极限把数学模型延伸到任意长度，题面限长 500，有限核验单列。与[两链边际的已有结果](../../archive/competition/knowledge/global-pricing.md)相接的是格点处入向和出向的联合分布。

## 从真分到词上的三个随机量

沿用[题面](https://codeforces.com/contest/2291/problem/A)和[本地定义](../../archive/competition/problem/MODEL.md)，用 $p_i$ 表示输入单价。令 $x_{ij}=[B_j\prec A_i]$，则

$$
C=C(A^aB^b)+\sum_{i,j}(O_{B_j}p_{A_i}-O_{A_i}p_{B_j})x_{ij}.
$$

基准词仅用于代数展开，可以违反窗。每条链上的输出长度和输入单价分别恒定时，括号为同一个 $\delta$。若 $\delta>0$，硬预算等价于 $I=\sum x_{ij}\le k=\lfloor(\mathcal B-C(A^aB^b))/\delta\rfloor$。负号时交换链名，零时费用恒定。空条件事件没有条件均值。

若每个有向收益仅依赖两端链名，记四值为 $g_{AA},g_{AB},g_{BA},g_{BB}$。设首尾是否 A 的指示为 $s,t$，则

$$
J=D+s-t,\qquad
G=(a-D-s)g_{AA}+Jg_{AB}+Dg_{BA}+(b-D+t-1)g_{BB}.
$$

$R$ 同式。故 $H=G$ 或 $R$ 均为常数、两个端点指示的线性项和 $\gamma_H T$ 之和，其中 $\gamma_H=(h_{AB}+h_{BA}-h_{AA}-h_{BB})/2$。端点指示本身也是先后关系的仿射函数。该等式对每个词成立，截断后仍成立。

设 $N$ 为全词长度，$\mathcal U=Q+100(N-1)$，$F_*$ 为抽样族大小。$\mathcal U>0$ 时平均真分按

$$
\frac{100}{\mathcal U F_*}
\sum_{\text{词}} \mathbf{1}_{C\le\mathcal B}(Q+G)\exp(-C/\mathcal B-R/500)
$$

计算。条件均分需把 $F_*$ 换成通过数。不能把 $C,G,R$ 的各自均值直接代入指数。此处和实验均比较未作十位小数记录舍入的值。两条链都非空时 $\mathcal U>0$，单任务退化情形照题面。

## 任意位置窗下的正交分解

这一节允许任意有向 $G,R$。**先不加预算截断。** 固定前缀可设成单点位置窗。读到第 $t$ 个字母后，格点 $z=(i,j)$ 记录各链已用个数，$i+j=t$。能否接下一个任务，完全由 $z$ 和该任务决定。于是条件于经过 $z$，合法前半词与后半词是一个笛卡尔积，均匀分布下相互独立。权重若为各条格边权重之积也成立，例如按 $\exp(-C/\mathcal B)$ 加权。

取非首尾的可达点。$X$ 指进入 $z$ 的字母是 A，$Y$ 指离开 $z$ 的字母是 A。令 $\pi_z$ 为经过概率，$u_z,v_z$ 分别为条件于经过后的 $X,Y$ 均值。定义

$$
\psi_z=\mathbf{1}_{\text{经过 }z}(X-u_z)(Y-v_z),\quad
d_z(H)=h_{A_i A_{i+1}}+h_{B_j B_{j+1}}-h_{A_i B_{j+1}}-h_{B_j A_{i+1}} .
$$

若任一方向确定，$\psi_z=0$，无需读取缺失的端点。取 $\mathcal L=\operatorname{span}(1,x_{ij})$ 并在上述分布下作平方误差投影。则

$$
H-\operatorname{proj}_{\mathcal L}H=\sum_z d_z(H)\psi_z,\qquad
\operatorname{Cov}(\text{残差})=
\sum_z\pi_z u_z(1-u_z)v_z(1-v_z)d_zd_z^\top ,
$$

右式的向量 $d_z=(0,d_z(G),d_z(R))^\top$ 按 $C,G,R$ 排列。它也判定任意线性组合在哪些方向能被先后关系完全线性表示。

**证明。** 每个 $x_{ij}$ 取决于时刻 $i+j-1$ 的 A 个数是否小于 $i$。反过来，各时刻的计数指示都是两个阈值之差。格边指示也在 $\mathcal L$ 内，例如 $A_i$ 前恰有 $j$ 个 B 的指示为 $x_{ij}-x_{i,j+1}$，补 $x_{i0}=1,x_{i,b+1}=0$。给定经过 $z$，任何单时刻函数只看其中一半词，因此与 $\psi_z$ 正交。更晚位置的 $\psi_{z'}$ 只看 $z$ 及其后半词，同层不同点互斥，所以各 $\psi_z$ 两两正交。局部的四值函数在 $1,X,Y,XY$ 上展开，$XY$ 系数正是 $d_z$。减去中心乘积后只留下格边函数。最后用条件独立求平方范数即可。

**无窗推论。** 对 $T$ 有 $d_z=-2$。条件于 $z$ 时 $u_z=i/t,\ v_z=(a-i)/(n-t)$。以 $(a)_2=a(a-1)$ 表示下降阶乘，$\mathcal H_k=\sum_{j=1}^k1/j$。当 $a,b\ge2$，

$$
V_{\perp}=\min_{L\in\mathcal L}\operatorname{Var}(T-L)
=4\frac{(a)_2(b)_2}{(n)_4}(n-1)\left(1-\frac{2\mathcal H_{n-1}}n\right),
\qquad
\operatorname{Var}T=\frac{2ab(2ab-n)}{n^2(n-1)} .
$$

第一式由同层超几何计数得到。$i j (a-i)(b-j)$ 的期望为 $(a)_2(b)_2(t)_2(n-t)_2/(n)_4$，再求和 $(1-1/t)(1-1/(n-t))$。第二式可按两处换链指示共享一个槽或互不相交分别求二阶矩，下面也给出整个精确分布。短链不足两个任务时残差为零。两边比例有正下界时 $1-V_\perp/\operatorname{Var}T=O(\log n/n)$。$a=b=250$ 时总方差 124.749499，残差 121.849266。

### 为什么只出现相隔两层的二次项

补边界 $x_{i0}=x_{a+1,j}=1,\ x_{0j}=x_{i,b+1}=0$。直接逐词有

$$
[A_i B_j\text{ 相邻}]=x_{i,j-1}x_{i+1,j}-x_{ij},\qquad
[B_j A_i\text{ 相邻}]=x_{ij}-x_{i-1,j}-x_{i,j+1}+x_{i-1,j}x_{i,j+1}.
$$

例如第一式要求第 $i$ 个 A 前恰有 $j-1$ 个 B，之后第一个任务为 $B_j$。每条同链相邻指示等于 1 减去相应起点的跨链相邻指示和，限该起点有同链后继时。收集后唯一可能的二次项是 $-d_{ij}(H)x_{ij}x_{i+1,j+1}$，两个先后指示分别属于时间 $i+j-1$ 和 $i+j+1$。

在窗、先后和前缀下，消去恒定的变量后这个展开唯一。理由是每个窗都固定一段 $x$ 为 1 或 0，例如 $A_i$ 的位置是 $i+\sum_j x_{ij}$，行内从 1 到 0 单调。$B_j$ 同理，跨链先后也只固定单项。剩余约束只有 $x_{ij}\le x_{i+1,j}$ 和 $x_{ij}\ge x_{i,j+1}$，满足它们的 0/1 阵由每行的 1 数唯一还原成词。对两个均自由的格子 $(i,j),(i+1,j+1)$，它们互不蕴含。令所有被这两项严格蕴含的变量为 1，其余自由变量为 0，两项可独立选，四词均合法。四词的交叉差提取二次系数。去掉二次项后，单格同样可翻转，故仿射系数唯一。

**预算反例。** $a=b=2,\ I\le2$ 留下 AABB、ABAB、ABBA、BAAB。$x_{11}$ 和 $x_{22}$ 各自可变，却不能同时为 1。此时 $T$ 的仿射残差为零，误用独立公式得到 $4/27$。这是二次见证失效的最小长度，因为两个格子同时自由至少需要两条链各有两个任务。

## 无窗单段的有限精确分布

记 $[j]_q=1+\cdots+q^{j-1}$，$[j]_q!=\prod_{i=1}^j[i]_q$。令 $F_{a,b}(q,w)=\sum q^I w^D$。标记任意 $j$ 个 BA，可得

$$
F_{a,b}(q,1+z)=
\sum_{j=0}^{\min(a,b)} z^j q^{j(j+1)/2}
\frac{[n-j]_q!}{[j]_q![a-j]_q![b-j]_q!}.
$$

这个多项式就是 [Dousse–Kim，Theorem 2.2](https://arxiv.org/pdf/1701.07915#page=4) 的矩形内带标记分拆多项式。这里也可直接证明。把每个被标记的 BA 缩为一个新字母 X，按 A、X、B 的顺序数逆序。X 内部贡献 1，两个 X 之间另贡献 1，余下正是三字母逆序。按最后一个字母分类即得上式的高斯多项式系数。标记 AB 时幂次换成 $j(j-1)/2$。

**补齐端点和真分。** 首字母 A、尾字母 B、两件事同时发生的多项式分别为 $F_{a-1,b}$、$F_{a,b-1}$、$F_{a-1,b-1}$，因为删除这些端点既不改变 $I$ 也不改变 $D$。容斥得到 $(I,D,s,t)$ 每个四元组的个数。用前述 $C,G,R$ 公式逐组累加即可算任一预算下的真分分布。若给定固定前缀，其内部和与剩余成员的跨区费用固定。对无窗后缀改用剩余长度，另加前缀末任务与后缀首任务的真实接缝，空后缀没有接缝。

**零协方差不能当独立。** 取 $F=F_{a,b}(q,1)$，以 $q^I$ 加权的期望记为 $\mathbb E_q$。由一次标记，

$$
\mathbb E_q T=(1+q)\frac{[a]_q[b]_q}{[n]_q},\quad
\operatorname{Cov}(T,I)=0,\quad
\operatorname{Cov}\big(T,(I-ab/2)^2\big)=-\frac{ab(ab-1)}{3n}.
$$

令 $q=e^{-\theta}$ 即可从偶函数展开读出后两式。$\mathbb E I=ab/2$，$\operatorname{Var}I=ab(n+1)/12$，来自 A 所占位置的无放回抽样。只有 $ab=1$ 时，上述二阶协方差才消失。若只施加题面中的软费用因子，$\theta=\delta/\mathcal B$。当 $k$ 与 $n^2$ 同阶时 $\theta\le1/k$，$\mathbb E_q T$ 比原均值只差 $O(1/n)$，硬截断的效应可大得多。

### 给定一个方向的换链次数

$D=d$ 有 $\binom ad\binom bd$ 个词。当 $d\ge1$，$I$ 的最小值为 $d(d+1)/2$，最大值为 $ab-d(d-1)/2$。当 $d=0$，唯一的词是 $A^a B^b$，面积为零，这是[最初预测](../../archive/competition/evidence/interleaving-law/PREDICTIONS.md)遗漏的边界。首例 $a=b=1,d=0$，原上端点给 1，实际为 0。这对链长还使 $T$ 恒为 1，与 $I$ 独立。端点之间不保证无缺口，例如 $a=b=2,d=1$ 时只能取 $1,2,4$。

把每个 A 前的 B 数画成高不降的 $a$ 列。正的不同列高有 $d$ 种，最小和与最大和由最矮或最高的连续 $d$ 种高度取得，余列取零或最高。加一列零和一行空白后，列宽与高度增量是两份独立均匀正整数组合，分别把 $a+1,b+1$ 分成 $l=d+1$ 份。设向量为 $X,Y$，从零编号，$I=\sum_{i>j}X_iY_j$。于是

$$
\mathbb E[I\mid D=d]=\frac{d(a+1)(b+1)}{2(d+1)},\qquad
\operatorname{Var}(I\mid D=d)
=\frac{l^2-1}{12}\left(l(\alpha^2 V_b+\beta^2 V_a)+V_aV_b\right),
$$

其中 $\alpha=(a+1)/l,\ \beta=(b+1)/l,\ V_a=(a-d)(a+1)/(l(l+1))$，$V_b$ 同理。令 $P$ 为垂直于全 1 向量的投影。由隔板法对 $X_i-1$ 取一、二阶下降阶乘矩，分别为 $(a-d)/l$ 和 $2(a-d)(a-d-1)/(l(l+1))$，得 $\operatorname{Cov}X=V_aP$。取 $L_{ij}=[i>j]$，有 $\|PL\mathbf1\|^2=\|PL^\top\mathbf1\|^2=l(l^2-1)/12$、$\|PLP\|_F^2=(l^2-1)/12$。展开 $X^\top L Y$ 即得方差。

## 重复窗的方向与尺度

$N=mn$。每组连续的 $a$ 个 A、$b$ 个 B，只能放在本组连续的 $n=a+b$ 个槽内。原分布等于 $m$ 份独立均匀交织。跨组的逆序对数固定为 $ab\binom m2$，因此以下仅用 $S=\sum_{\ell=1}^m I_\ell$ 衡量可变面积。$\mathbb E S=m\mu,\ \mu=ab/2$，单组方差 $\sigma^2=ab(n+1)/12$。

### 组内与接缝

以 $q^S=e^{-\theta S}$ 加权时各组仍独立。首位为 A、末位为 A 的概率分别是 $[a]_q/[n]_q$ 和 $q^b[a]_q/[n]_q$。一次组内的期望换链数为 $H$，一条跨组缝的换链概率为 $J_*$，写成

$$
H=(1+q)\frac{[a]_q[b]_q}{[n]_q},\quad
J_*=(1+q^n)\frac{[a]_q[b]_q}{[n]_q^2},\quad
\tau(\theta)=H+J_*=\frac{2[a]_q[b]_q[n+1]_q}{[n]_q^2}.
$$

全词精确均值是 $m\tau-J_*$，最后一组没有向外接缝。任给硬上限 $k$，$\mathbb E[T\mid S\le k]$ 等于 $F^m(m\tau-J_*)$ 的 0 至 $k$ 次系数之和除以 $F^m$ 的同范围系数之和。公式只有一次计数，未将边界附近的硬筛选当作同参数软加权。

**整条曲线方向。** 对 $\theta>0$，若 $\min(a,b)=1$，$\tau$ 严格增加。若 $a,b\ge2$，$\tau$ 严格减少。令 $x=\theta/2$，$f(t)=t\coth(tx)$。$\log \tau$ 对 $x$ 的导数为

$$
f(a)+f(b)+f(n+1)-2f(n)-f(1).
$$

$f$ 严格凸且二阶导严格递减。事实上 $g(z)=z\coth z$ 有 $g''=2(g-1)/\sinh^2 z>0$，$g'''<0$ 等价于 $z(3+2\sinh^2 z)-3\sinh z\cosh z>0$，左边从零起且导数为 $4\sinh z(z\cosh z-\sinh z)>0$。短链长 1 时导数等于 $f(n-1)+f(n+1)-2f(n)>0$。其余情形由凸性，$f(a)+f(b)$ 至多取 $f(2)+f(n-2)$。令 $\Delta_j=f(j+1)-f(j)$，导数至多为 $(\Delta_n-\Delta_{n-1})-(\Delta_{n-2}-\Delta_1)<0$，因为 $n\ge4$ 且二阶差分递减。

**唯一二阶抵消。** $\tau_0=2ab(n+1)/n^2$，展开双曲正弦得

$$
\tau(\theta)=\tau_0+\frac{\tau_0(n-ab)}{12}\theta^2+O(\theta^4).
$$

正整数解 $ab=n$ 只有 $(2,2)$。此时 $H=1+\operatorname{sech}\theta$，$J_*=(1+\tanh^2\theta)/2$，两者的二次项分别为 $-1/2$ 与 $+1/2$。因此

$$
\tau(\theta)=\frac52-\frac12(1-\operatorname{sech}\theta)^2
=\frac52-\frac{\theta^4}{8}+O(\theta^6).
$$

### 从加权平均转到硬预算

固定 $a,b$，令 $m\to\infty$。记 $\tau-\tau_0$ 的首项为 $b_e\theta^e$，$e=2$ 或 4。以下面积上限 $k$ 都先向下取整。对 $h=m\mu-k\ge0$，若 $h/m^{1-1/(2e)}\to c\ge0$，

$$
\left.\frac{T-m\tau_0}{\sqrt m}\ \right|\ S\le k
\quad\Longrightarrow\quad
\mathcal N\left(b_e(c/\sigma^2)^e,\ \nu\right).
$$

均值、方差也收敛。把 $Z_i$ 取为第 $i$ 组内部换链数加向外一条缝，在无限独立组上 $\nu=\operatorname{Var}Z_1+2\operatorname{Cov}(Z_1,Z_2)$，按未加权分布计算。每条接缝都有两端居中指示的乘积项，各项与所有单组函数及别的乘积正交，因此 $\nu\ge4(ab/n^2)^2>0$。当 $a=b=r$，两端分别公平，接缝与任一单组函数、相邻缝均不相关，故 $\nu=r(r-1)/(2r-1)+1/4$。

**证明。** 对 $\sqrt m\ll h=o(m)$，选 $\theta$ 使倾斜后 $\mathbb E_q S=k$。均值关于 $\theta$ 的导数是负方差，故唯一且 $\theta\sim h/(m\sigma^2)$。在该分布里 $(S-k,T-\mathbb E_qT)/\sqrt m$ 联合趋于正态。把序列切成 $m^{1/4}$ 大小的段，中间隔掉一个 $Z_i$，段独立，舍弃部分的归一化方差趋零。由倒序对称，未加权时 $T$ 与 $S$ 协方差为零，$\theta\to0$ 时极限仍独立。

这里还需在 $S$ 的单点上取条件。对 $S$ 用傅里叶反演，保留 $\exp(t(T-\mathbb E_qT)/\sqrt m)$，$t$ 为有界实数。条件于偶数组，剩余奇数组独立，各组全体词的概率有正下界。$T$ 的小幅指数加权只改变这个下界的常数。单组面积有 0 和 1，故对频率 $u\in[-\pi,\pi]$，被积函数模至多 $C_t\exp(-c_0m\sin^2(u/2))$。其中 $C_t$ 有界可由把 $Z_i$ 按奇偶分开、分别独立，再用柯西不等式得到。缩放 $u$ 后受高斯函数控制，得到联合局部极限。对 $S=k-d,\ d=o(\sqrt m)$，条件下的归一化 $T$ 有同一个居中正态极限，带权单点质量一致为 $O(1/\sqrt m)$。

还原到均匀截断时，每个点再乘 $e^{-\theta d}$，公因子约去。因 $\theta\sqrt m\to\infty$，主要质量落在 $d=O(1/\theta)=o(\sqrt m)$。大于 $M/\theta$ 的带权尾部至多 $C_t m^{-1/2}e^{-M}/(1-e^{-\theta})$，分母只计 $0\le d\le1/\theta$ 即至少为 $c_0m^{-1/2}/(1-e^{-\theta})$。由此可使用上述局部极限和矩收敛，再展开 $m\tau-J_*$ 得结论。$h=O(\sqrt m)$ 时直接取未倾斜联合极限的半空间条件，$T$ 与面积渐近独立即可。若 $h$ 超过所列尺度且仍为 $o(m)$，同一证明给首项位移 $m b_e(h/(m\sigma^2))^e(1+o(1))$。若 $k/m$ 收敛到 $(0,\mu)$ 内一点，$\theta$ 趋于正常数，倾斜分布下 $T/m$ 指数集中，恢复截断只需付 $O(\sqrt m)$ 因子，因此极限为对应的 $\tau(\theta)$。

**有限反例。** 两组 $(2,2)$ 有 36 个词，全体均值 $9/2$。$S\le3$ 的 14 个词均值为 $32/7$，反向升高 $1/14$。单组 $(2,2)$ 的两种严格低于均值的截断均不反向。整条曲线的单调性针对 $\tau$，没有声称有限硬预算下的条件均值单调。

## 无窗硬预算下的连续极限

本节只取一个无窗段。$a/n\to p\in(0,1)$，$\rho=p(1-p)$，$k\to\infty$，$k\le ab/2$，$h=ab/2-k$。令 $X_i$ 记第 $i$ 个槽是否 A，$I=\sum i X_i-a(a+1)/2$。

**中心到中等缺口。** 若 $h\sim c n^{7/4},\ c>0$，则

$$
\left.\frac{T-2ab/n}{\sqrt n}\ \right|\ I\le k
\quad\Longrightarrow\quad\mathcal N(-24c^2,4\rho^2),
\qquad
\frac{\log\Pr(I\le k)}{\sqrt n}\ \longrightarrow\ -\frac{6c^2}{\rho}.
$$

若 $h=o(n^{7/4})$ 则同一标准化下位移为零。若 $n^{7/4}\ll h\ll n^2$ 则均值位移为 $-(24+o(1))h^2/n^3$。在这三档中条件方差都渐近等于 $4\rho^2 n$。

**接近最小费用。** $1\ll k\ll n^2$ 时，令 $w$ 为下文的精确宽度，则

$$
w\sim\sqrt{6k}/\pi,\qquad
\mathbb E[T\mid I\le k]\sim 2w,\qquad
\operatorname{Var}(T\mid I\le k)\sim (2-12/\pi^2)w .
$$

首项均值不能无条件拿来作中心极限定理的中心值。特别地，若 $k<\min(a,b)$，所有可通过的词必定以 A 开头、B 结尾，$T=2D+1$，从而 $\mathbb E[D\mid I\le k]\sim\sqrt{6k}/\pi$。

### 精确居中与条件极限定理

设 $K=a(a+1)/2+k$。取独立的伯努利占位变量，用 $\mathbb P_*$ 表示这个辅助分布，令

$$
P_i=\mathbb P_*(X_i=1)=\frac1{1+\exp(\theta i-\alpha)},\qquad
\sum_i P_i=a,\quad\sum_i i P_i=K,\quad v_i=P_i(1-P_i).
$$

此处 $P_i$ 为占位概率。固定 $\theta$ 时第一式唯一确定 $\alpha$，第二个和对 $\theta$ 的导数为 $-\sum_i v_i(i-\bar i_v)^2$，$\bar i_v$ 为 $v_i$ 加权的均值。$\theta$ 从 0 增至无穷时，面积从 $ab/2$ 严格降至 0，因此参数存在且唯一。定义

$$
m_T=\mathbb E_*T=2\sum_i v_i-v_1-v_n+\sum_{i<n}(P_i-P_{i+1})^2.
$$

设 $k/n^2$ 有极限。没有极限时可取收敛子列。使用以下两种坐标，$x_i=(i-j_0)/w$。

* 极限为正时，$w=n,\ j_0=\lfloor n/2\rfloor$，区间 $\mathcal I=[-1/2,1/2]$。$\theta n\to\lambda<\infty$，$P_i$ 一致趋近 $P(x_i)=(1+\exp(\lambda x_i-\alpha_0))^{-1}$。两个参数由 $\int P=p$ 和 $\int xP=-\lim h/n^2$ 确定，积分均在 $\mathcal I$ 上。与有限和相同的严格单调性保证唯一。
* 极限为零时，$w=1/\theta,\ j_0=a$，$\mathcal I=\mathbb R$，$P(x)=(1+e^x)^{-1}$。此时 $1\ll w\ll n$。若 $\theta n$ 有界，则取子列的连续占位曲线处处在 0 和 1 之间，面积比例严格为正。故 $\theta n\to\infty$。曲线与在 $\alpha/\theta$ 处的阶跃总差至多 $O(1+1/\theta)$。由总个数约束，阶跃位置在 $a+O(1+1/\theta)$，进而 $k=O((1+1/\theta)^2)$，所以 $w\to\infty$。在 $w$ 单位上积分，$\int_{\mathbb R}(P(x-c)-[x\le0])\,dx=c$，故 $(\alpha/\theta-a)/w\to0$。反过来，$\theta n\to\infty$ 只能产生零极限，亦说明了上一档的有界性。

以下 $v=P(1-P)$，$b(x)=2(1-2P(x))$，$l(x)=(1,x)^\top$，$M=\int_{\mathcal I}v\,ll^\top$。则

$$
\left.\frac{T-m_T}{\sqrt w}\ \right|\ I\le k
\ \Longrightarrow\ \mathcal N(0,V),\qquad
V=4\int_{\mathcal I}v^2+\min_{s,t}\int_{\mathcal I}v(x)(b(x)-s-tx)^2\,dx .
$$

一、二阶矩也收敛。若 $h\gg n^{3/2}$，则 $\theta(k-I)$ 在同一条件下趋于均值为 1 的指数分布，与上述正态极限独立。此时还有通过率等价式，其中 $\mathscr H=-\sum(P_i\log P_i+(1-P_i)\log(1-P_i))$。

$$
\Pr(I\le k)\sim
\frac{\exp(\mathscr H)}
{\binom na(1-e^{-\theta})\,2\pi w^2\sqrt{\det M}} .
$$

### 证明

**一、辅助分布的联合极限。** 写 $\eta_i=X_i-P_i$，精确分解

$$
T-m_T=\sum_i b_i\eta_i-2\sum_{i<n}\eta_i\eta_{i+1},
\qquad
b_i=\sum_{j\in\{i-1,i+1\}\cap[1,n]}(1-2P_j).
$$

两个和正交，二次和的不同项也正交。合并向量 $\sum\eta_i(1,x_i)^\top$、一次和和二次和，整体除以 $\sqrt w$。先限制 $|x_i|\le L$，每隔 $\lfloor w^{1/4}\rfloor$ 项删一项，余下分块独立。删去部分归一化方差趋零，各块归一化大小趋零，故联合极限正态。无限区间情形的外尾方差为 $O((1+L^2)e^{-L})$，再令 $L\to\infty$ 即可。一次和部分的协方差是 $1,x,b(x)$ 关于测度 $v\,dx$ 的 Gram 阵，二次和独立于前三个极限变量，方差 $4\int v^2$。在前两个变量取零处条件化即给出 $V$。下步说明格点条件化成立。

**二、两个整数约束的局部极限。** 记 $A=\sum X_i,\ W=\sum i X_i$。对 $(A,W-j_0 A)$ 取频率 $(u,z)\in[-\pi,\pi]^2$，同时保留 $\exp(t(T-m_T)/\sqrt w)$，其中 $t$ 为任一固定实数。被积函数模满足

$$
|\Phi(u,z,t)|\le C_t\exp\!\left(-c\sum_{|j|\le c_1 w}
\sin^2((u+jz)/2)\right)
\le C_t e^{-c'\min(w,wu^2+w^3z^2)} .
$$

第一步，条件于所有奇数位置，偶数位仍独立，$T$ 对它们成为一次函数，系数绝对值至多 2。实指数权只把每个偶数位的对数几率改动 $O(1/\sqrt w)$，在中心一段 $|i-j_0|\le c_1w$ 仍有方差正下界。取伯努利特征函数的模得偶数位的正弦平方和。对另一奇偶性同做，取两个界的几何平均。常数 $C_t$ 有界，因为把换链指示按边下标奇偶分开，各组内部独立、方差和至多 $m_T=O(w)$，有界变量的指数展开和柯西不等式即足够。同样的界适用于单独的居中二次和，其方差和也是 $O(w)$。

第二步，令 $L_0=\lfloor c_1w\rfloor$，正弦平方和等于

$$
\frac{2L_0+1}{2}\left(1-\cos u\,\frac{\sin((2L_0+1)z/2)}{(2L_0+1)\sin(z/2)}\right).
$$

$w|z|$ 很小时展开，得到 $wu^2+w^3z^2$ 同阶下界。$w|z|$ 很大时分数绝对值至多 $1/2$。中间紧区间上分数的极限为绝对值严格小于 1 的正弦比值。于是可在傅里叶反演中缩放 $u$ 为 $w^{-1/2}$，$z$ 为 $w^{-3/2}$。中心部分受可积高斯控制，外围在缩放后总量为 $O(w^2e^{-c'w})$。结合第一步的联合极限与指数矩界，均匀地对 $d=o(w^{3/2})$ 得

$$
w^2\mathbb E_*\!\left[e^{t(T-m_T)/\sqrt w}[A=a,W=K-d]\right]
\longrightarrow \frac{e^{t^2V/2}}{2\pi\sqrt{\det M}} .
$$

左边对所有 $d$ 一致有界。只保留居中二次和时，方差换成 $4\int v^2$。

**三、还原硬预算。** 在 $A=a,W=K-d$ 上，每个词的辅助概率恰为 $e^{-\mathscr H+\theta d}$。所以均匀截断只需对上述单点质量乘 $e^{-\theta d}$ 后从 $d=0$ 求和。$h\gg n^{3/2}$ 时 $\theta w^{3/2}\to\infty$，来自下述小参数展开或 $\theta n$ 有正下界。主要质量在 $d=O(1/\theta)$。$d>M/\theta$ 的带权尾部至多 $C_t w^{-2}e^{-M}/(1-e^{-\theta})$，而分母只计 $0\le d\le1/\theta$ 即至少为 $c_0w^{-2}/(1-e^{-\theta})$。故相对误差为 $O_t(e^{-M})$，先固定 $M$ 取极限再令 $M\to\infty$，得到所列通过率、条件指数矩和独立的指数余量极限。

$h=O(n^{3/2})$ 时直接改用独立同分布的 $P_i=a/n$ 作为辅助分布，只对 $A=a$ 作一维反演。联合特征函数含额外相位 $O(1/\sqrt n)$ 时，利用 $\sin^2(x+y)\ge\sin^2(x)/2-y^2$，额外平方和仅 $O(1)$，仍有一维可积控制。用 $2t$ 的同一界保证指数权一致可积。此时 $b$ 是常数，给定总数后 $T$ 的正态极限只剩二次和，与标准化面积独立。条件 $I\le k$ 概率有正下界，取半空间条件即可。两种辅助分布的 $m_T$ 相差 $O(1)$。下节若需单独的二次和，用 $P_i=a/n$ 定义也足够。若 $h/n^{3/2}$ 振荡，每条子列均可再取比值收敛至有限值或趋于无穷的子列，结论一致。前面重复窗的 $h/\sqrt m$ 同理。

**四、读出常数。** 令 $\rho_n=ab/n^2,\ \lambda_n=n\theta$。$h=o(n^2)$ 时以 $(n+1)/2$ 为对称中心展开，保持 $\sum_i P_i=a$ 的截距关于 $\lambda_n$ 为偶函数。得

$$
\frac{h}{n^2}=\rho_n(1-n^{-2})\frac{\lambda_n}{12}+O(\lambda_n^3),\qquad
m_T=\frac{2ab}n-\frac{24h^2}{n^3}+O(1+h^4/n^7).
$$

第二式用 $\sum v_i=n\rho_n-\sum(P_i-a/n)^2$。此时 $V=4\rho^2$。熵相对常数占位曲线的损失为 $6h^2/(\rho_n n^3)+O(1+n\lambda_n^4)$，来自二元熵的泰勒展开和对称性。在 $h\sim cn^{7/4}$ 处，等价式其余因子只贡献 $O(\log n)$ 的对数。于是得到开头的中心位移与通过率。

极窄预算下，

$$
\frac{k}{w^2}\to 2\int_0^\infty\frac{x}{1+e^x}\,dx=\frac{\pi^2}6 .
$$

积分可展开成两倍交错平方倒数和。$\int v=1,\ \int v^2=1/6,\ \int x^2v=\pi^2/3$，由 $P'=-v$ 换元和分部积分得到。$vb=-2v'$，故 $\int vb=0,\ \int xvb=2,\ \int vb^2=4/3$，代入即得 $m_T\sim2w$ 和 $V=2-12/\pi^2$。

## 硬预算下还剩多少非线性波动

仍在上述无窗、同质费用的条件分布，记 $\mathcal L$ 为全部先后指示与常数的张成。则

$$
\min_{L\in\mathcal L}\mathbb E[(T-L)^2\mid I\le k]
=4\sum_i v_i^2+o(w).
$$

因此在 $h=o(n^2)$ 档，未解释比例趋于 1，即使预算已使均值移动多个标准差也成立。$1\ll k\ll n^2$ 档的比例趋于 $(2/3)/(2-12/\pi^2)=0.850182\ldots$。链名常值的 $G,R$ 在这里有同一残差来源。其联合残差协方差是上述最小误差乘 $(0,\gamma_G,\gamma_R)^\top(0,\gamma_G,\gamma_R)$，包含左上角费用的零行列。

**上界。** 槽占位 $X_i$ 是相邻两层 A 个数之差，属于 $\mathcal L$。减掉 $m_T$ 和一次和后，用上一节对居中二次和的条件二阶矩即得。中心档可用常数占位率 $a/n$，它和精确 $P_i$ 对右边的差为 $o(w)$。

**下界中的有限不等式。** 取若干连续短块，固定每个短块的 A 个数，外面所有位置保持原样。给定这些信息后，先让各块独立均匀地内部交织，记为分布 $U$。截断后才是实际条件分布。设第 $j$ 块可有 $M_j$ 种词，超预算比例为 $\epsilon=\Pr_U(I>k)$。对任何 $L\in\mathcal L$，令 $f=T-L$。每个任务属于哪一块已经固定，$f$ 是常数、单块函数与相邻两块函数之和。令

$$
D_0=1+\sum_j(M_j-1)+\sum_j(M_j-1)(M_{j+1}-1).
$$

每块取常数和 $M_j-1$ 个正交归一的居中函数。保留常数、单块和相邻两块的乘积基后，每个点上基函数平方和为 $D_0$。由柯西不等式 $|f|^2\le D_0\mathbb E_U f^2$，故只要 $\epsilon<1$，

$$
\mathbb E_U[f^2\mid I\le k]\ \ge\
\frac{(1-D_0\epsilon)_+}{1-\epsilon}\,\mathbb E_U f^2
\ \ge\ \frac{(1-D_0\epsilon)_+}{1-\epsilon}\sum_j V_\perp(a_j,b_j).
$$

最后一步用各块的无窗正交公式。不同块的残差独立居中，对接缝也正交，因为固定另一块后接缝只看一个端点。这一步对所有系数同时成立，即使系数随 $n$ 增长也适用。

**通过截断后的短块。** 整段宽度取 $w=n$ 时用全词。若 $w=o(n)$，仅取 $|i-a|\le Mw$ 的连续槽，先固定 $M>0$。把所取部分分成长度为固定整数 $l\ge4$ 的块，余数槽并入冻结部分。下列两个事实说明上述有限下界保留了主项。

1. 在实际条件分布中，辅助独立分布下概率为 $e^{-c w^\beta}$ 的事件仍有概率趋零，$c,\beta>0$。因为还原时权重 $e^{-\theta d}\le1$，分母至少有 $A=a,W=K$ 的概率，量级 $w^{-2}$。这也适用于 $h=O(n^{3/2})$，直接使用精确匹配的辅助分布和双变量局部极限。
2. 在实际条件分布中 $k-I>2w^{3/4}$ 的概率趋于 1。中心档由面积的截断正态极限得到，其余档来自 $\theta(k-I)$ 的指数极限和 $\theta=O(1/w)$。

在辅助分布中，令 $Z$ 为实际位置和减去同一冻结信息下的 $U$ 平均位置和。它是 $O(w)$ 个独立、有界的块贡献之和，单块贡献为块内 $\sum_i(i-\bar i_{\rm 块})X_i$。因 $|P_{i+1}-P_i|\le\theta/4$，每块期望为 $O_l(\theta)$，总期望 $O_{l,M}(1)$。由有界独立和的指数尾界，$|Z|>w^{3/4}$ 的概率至多 $O(e^{-c_{l,M}\sqrt w})$。第一点把该结论转入条件分布。结合第二点，几乎所有冻结信息下，$U$ 的平均位置和至少低于 $K$ 达 $w^{3/4}$。同一尾界作用于 $U$，得到 $\epsilon\le O(e^{-c'_{l,M}\sqrt w})$，而 $D_0=O_{l,M}(w)$。删去超额部分的损失趋零。

坏冻结信息只需有 $o(1)$ 的总概率，因为 $\sum_j V_\perp(a_j,b_j)=O_{l,M}(w)$，并不要求预算边界附近的概率指数小。最后，同样的独立和集中界用于 $\sum_j V_\perp(a_j,b_j)$。每块辅助占位率只差 $o(1)$，可按参数 $P(x)$ 的二项分布算均值。对块长 $l$，

$$
\mathbb E[(a_j)_2(b_j)_2]=(l)_4 P(x)^2(1-P(x))^2+o(1).
$$

把无窗公式逐块相加、除以 $w$，取下极限，得到

$$
4\frac{l-1}{l}\left(1-\frac{2\mathcal H_{l-1}}l\right)
\int_{\text{所取区间}} v(x)^2\,dx .
$$

先令 $l\to\infty$，必要时再令 $M\to\infty$，下界与上界一致。这个证明没有假设截断后的路径在每个格点仍有前后独立性。

## 真分上的一个直接后果

取同链收益、风险为 $g_0,r_0$，跨链为 $g_1,r_1$，四个参数均固定不随 $n$ 改变。记 $\Delta g=g_1-g_0,\ \Delta r=r_1-r_0$。$Q/n$ 有正下界。无窗中等缺口 $h\sim c n^{7/4}$，$c>0$。以 $T_0=2ab/n$、$C=\mathcal B$ 代入真分得参考值 $P_0$，并令 $(Q+(n-1)g_0+\Delta g T_0)/n\to d>0$。设 $Z\sim\mathcal N(-24c^2,4\rho^2)$。条件于通过，

$$
\begin{aligned}
\Delta r\ne0 &:\quad n^{-1/2}\log(\mathrm{Points}/P_0)\Longrightarrow -(\Delta r/500)Z,\\
\Delta r=0 &:\quad n^{1/2}\log(\mathrm{Points}/P_0)\Longrightarrow (\Delta g/d)Z .
\end{aligned}
$$

因为 $0\le1-C/\mathcal B\le(k-I+1)/k=O_{\Pr}(n^{-3/4})$，展开质量对数即得。这里的 $\mathrm{Points}$ 使用未舍入值。对真实长度，仍须按题面逐项计分。尤其当高收益同时伴随更高风险时，换链次数增加并不保证分数上升。

## 证据与边界

在 [480 个任务的自造数据](../../archive/competition/evidence/interleaving-law/finite.json)中，$O_A=0,O_B=1$，各单价和初始输入长度为 1，能力各 40。同链与跨链的收益为 20、80，风险为 0.1、0.8。重复窗各取 $a=b=r$，$k$ 表示除去固定费用后余下的整数预算。表中取 $h$ 为单组标准差乘上相应临界尺度、四舍五入到整数的行。各行来自不同排列族，不能用作算法对比。

| $r$ | 组数 | $k$ | 通过率 | 全词平均 $T$ | 通过后平均 $T$ | 通过后平均真分 |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 240 | 90 | $6.494\times10^{-5}$ | 359.5 | 367.2009 | 15.13827 |
| 2 | 120 | 155 | $7.480\times10^{-10}$ | 299.5 | 298.9348 | 15.31311 |
| 3 | 80 | 299 | $1.548\times10^{-3}$ | 279.5 | 277.8571 | 15.34550 |
| 4 | 60 | 405 | $2.710\times10^{-3}$ | 269.5 | 267.3236 | 15.35742 |

实际无条件平均分还要乘通过率。无窗 $a=b=240$ 时，取 $h=9845$，通过率为 $2.655\times10^{-11}$，平均换链数由 240 降至 218.5368。有限样本中紧预算仍可能反向，尤其不能用中心附近极小的位移判定极限符号。

[复现说明与独立核验](../../archive/competition/evidence/interleaving-law/README.md)覆盖 32,738 个无窗词、14,006 个重复窗词、180 个异质小族以及硬截断投影的 60 个预算。它们检验有限恒等式和不等式，未用作渐近证明。所有方向和常数限于文中给定的分布及假设。

**与公开文献的关系。** 带标记计数的已知出处在上文。固定面积矩形分拆的系数渐近与倾斜方法可对照 [Melczer、Panova、Pemantle](https://www2.math.upenn.edu/~pemantle/papers/rectangles.pdf)。固定整数的普通均匀分拆中，不同部件数的正态极限见 [Goh、Schmutz](https://www.math.drexel.edu/~eschmutz/PAPERS/jct.pdf)。本文另对面积上限、相邻换链、跨窗接缝和先后指示的线性残差作了推导。未作学术优先权断言。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
