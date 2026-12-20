# 最先出现的折角区间与全部失效集合的长度

仍然只研究[连续实数表](../formula.md)。在[固定正跨度紧区间](../../phase-review/quadratic/WINDOWS.md)内，大 $K$ 的严格折角段呈指数窄。现在把跨度放到整个 $(0,2]$，包括会随 $K$ 缩向零的部分。以下结论均为解析证明。

## 1　结果

对第 $i=K-j$ 条内缝，$j$ 是右端含右侧交界价在内的价格数。记 $T^-_{K,i},T^+_{K,i}$ 为[两个唯一转换点](../regularity/theorem.md)，开区间长度为 $w_{K,j}$。未出现的区间长度取零，右端超出 2 时按实际交集计。对每个固定 $j\ge1$，充分大的 $K$ 都有完整区间。令

$$
h_j e^{h_j}=2K/j,\qquad t_j=2j h_j/K .
$$

则有

$$
\boxed{\begin{aligned}
T^\pm_{K,K-j}&=t_j+O_j(t_j/K),\\
w_{K,j}&=\frac{3}{4K}\left(\frac{t_j}{4}\right)^j
\frac{h_j}{h_j+1}\left(1+O_j\left(\frac{\log K}{K}\right)\right).
\end{aligned}}
\tag{1}
$$

在固定正跨度上看不到的第一段折角，由右端最后两个价格产生。它独自给出所有严格折角区间总长的主项。更一般地，对任何固定 $J\ge1$，

$$
\sum_{j\ge J} w_{K,j}=w_{K,J}
+O_J\left(\frac{(\log K)^{J+1}}{K^{J+2}}\right).
\tag{2}
$$

令 $E_K$ 是[同位延长失效的集合](../regularity/windows.md)。它还含有末价低于 $e^{-t}$ 的初始区间。写 $L=\log(4/3),\ h=h_1$，则其勒贝格长度为

$$
\boxed{\displaystyle
|E_K|=\frac{2L}K+
\frac1{K^2}\left(\frac{7L}{18}+\frac38\frac{h^2}{h+1}\right)
+O\left(\frac{\log^2 K}{K^3}\right).}
\tag{3}
$$

特别地，去掉初始区间后，剩余长度渐近 $3\log K/(8K^2)$。这两个不同尺度分别来自末缝和最先发生变化的内缝。

## 2　由接触参数生成左右要求

记

$$
\rho=\frac{1-e^{-t}}t,\quad V=e^{-t},\quad A=1-\frac{t}{e^t-1},
\quad \alpha=A/t,\quad q=e^{-A}-1+A,\quad g=\rho q .
$$

$S_i$ 为[不封顶数列](../scales.md)，$\delta_i=1-q/S_i$。在任一转换点，两侧价格 $a,b$ 严格跨过 $\rho$，可见端行是 $(V,0),(1,t)$。令漏读行横坐标为 $x$，定义

$$
d=\frac{b-a}{t\rho},\qquad z=x/t,\qquad
a=\rho(1-tdz),\quad b=\rho(1+td(1-z)).
$$

用 $-$ 指进入折角时的满跨度光滑延拓，用 $+$ 指离开折角时的满质量光滑延拓。两侧都用[交点导数](../regularity/theorem.md)，得到

$$
\alpha+d(1-z)-[1+td(1-z)]z=d\theta,\qquad
\theta_-=\frac{e^{tz}-1}{e^t-1},\qquad
\theta_+=\frac{(1-t\alpha)(e^{tz}-1)}{t(\alpha-dz)}.
\tag{4}
$$

在 $t=d=0$ 周围，所有可去奇点按解析延拓理解。式 (4) 对 $z$ 的导数在原点为 $-1$，从而唯一确定两个解析解 $z_\pm(t,d)$。特别地，

$$
z_\pm(t,0)=\alpha(t),\qquad
z_-(0,d)=1/2,\qquad z_+(0,d)=1/[2(1+d)] .
$$

最后一项也可直接使用[高支归一化式 (2)](../regularity/contact.md)。

令接触损失为 $J=(V+b x)e^{-x}-V$，记 $F=J/g$。该比值解析，且

$$
F(0,d,z)=4(1+2d)z(1-z).
$$

确实，直接展开有

$$
\frac{J}{\rho t^2}=e^{-tz}
\left[z\left(\alpha-(1-t\alpha)z\frac{e^{tz}-1-tz}{t^2 z^2}\right)+dz(1-z)\right].
$$

令 $g(T)=J$，写 $T=t\tau$。由于 $g(t)/t^2$ 解析且零点值为 $1/8$，$\tau$ 解析并满足 $\tau(0,d)=\sqrt{F(0,d,z)}$，$\tau(t,0)=1$。所需的左、右两个量是

$$
\Delta=1-\frac{1-tdz}F,\qquad
X=\frac{b-\rho(T)}{T}.
\tag{5}
$$

两者都解析，且 $d=0$ 时为零。实际左前缀在 $a$ 处的值为 $a S_i$，所以接触恰要求 $\delta_i=\Delta$。右侧要求下一节处理。

## 3　临界右端每一步额外缩小一个跨度因子

在跨度 $T$、临界损失 $g(T)$ 处，记从右数第 $j$ 个临界价为 $Q_j(T)$，与[临界轨迹](../../phase-review/SERIES.md)相同。定义

$$
\xi_j(T)=\frac{Q_j(T)-\rho(T)}T .
$$

所有有限步均严格大于临界价格，故内部只用 $J^\infty$，末端用 $R(b)=1-b+b\log b$。对足够小的正 $T$，

$$
\xi_1=T(1/8+O(T)),\qquad
\xi_{j+1}=T\,\xi_j\, f(T,\xi_j),\qquad f(0,0)=1/4 ,
\tag{6}
$$

其中 $f$ 为同一个局部解析函数。第一式由 $R(Q_1)=g(T)$ 得到。令 $Q_1=1-Ty$，除以 $T^2$ 后的方程在原点取 $y^2/2=1/8$，取正根再展开一阶即得。

证明第二式。用第 2 节的高支，暂把 $t$ 看作不受限问题真实见证的长度，$T$ 看作指定临界损失对应的跨度。变换 $(t,d)\mapsto(T,X)$ 在原点的雅可比是单位矩阵，因 $\tau(0,0)=1$ 且 $X(0,d)=d+O(d^2)$。所以可由 $T,X$ 局部解析地反解 $t,d$。记 $Y=(a-\rho(T))/T$。在 $d=0$ 时 $Y=0$。在 $t=0$ 时同样有 $Y=0$，因为

$$
\tau_+(0,d)=2(1-z_+(0,d))=1+2d z_+(0,d).
$$

故 $Y=T X f(T,X)$。该接触确为无长度约束时的满质量最大值。正 $d$ 充分小时有 $0<x<t$，$\theta$ 严格在 0 和 1 之间，且 $v=V<a$，由[唯一驻点](../transitions/three.md)可知。对 $X=0$ 处的单支极限，由固定 $J^\infty$ 的隐式微分得

$$
T f(T,0)=\frac{J^\infty_b}{-J^\infty_a}
=\frac{A(T)\big[(e^T-1)/T-e^{A(T)}\big]}
{(T-A(T))(e^{A(T)}-1)}=T/4+O(T^2).
$$

这证明式 (6)。邻域缩小后所有右步的 $X$ 都留在原点附近。

于是固定 $j$ 时，

$$
\xi_j(T)=\frac12(T/4)^j(1+O_j(T)).
\tag{7}
$$

还得到对所有 $j$ 一致的控制。以下 $c,C$ 可为不同的绝对正常数，选定足够小的 $t_0$ 后对 $0<T\le 2t_0$ 有

$$
(cT)^j\le \xi_j(T)\le (CT)^j,\qquad
\frac{\xi_j'(T)}{\xi_j(T)}=\frac jT+O(j).
\tag{8}
$$

确实，式 (6) 的 $f$ 正且解析。先逐步求导，$\xi_j'$ 前的系数是 $O(T)$，其他项有界，故全部 $\xi_j'$ 一致有界。再对递推取对数导数，每步只能给 $1/T$ 以外的有界修正。

## 4　两种接触分开到二阶才有差别

右端匹配方程为

$$
X_\pm(t,d)=\xi_j\big(T_\pm(t,d)\big),\qquad T_\pm=t\tau_\pm.
\tag{9}
$$

确实，右端从 $b$ 开始的 $j$ 价最坏损失为 $J=g(T)$，故 $b=Q_j(T)$。这里 $T_\pm$ 仅为辅助跨度，区别于实际转换点 $T^\pm_{K,i}$。式 (9) 在原点附近唯一确定正根 $d_\pm(t,j)$。左端对 $d$ 的导数为 $1+O(t+d)$，而右端的导数为 $O(j(2Ct)^j)$，一致趋零，且在 $d=0$ 时右边为 $\xi_j(t)$。因此

$$
d_\pm=\xi_j(t)(1+O(t+j\xi_j(t))),\qquad
\frac{\partial_t d_\pm}{d_\pm}
=\frac jt\big(1+O(t+j\xi_j(t))\big).
\tag{10}
$$

第一式先由单调性得 $d_\pm=O(\xi_j(t))$，再用式 (8) 及 $\tau=1+O(d)$。第二式沿式 (9) 取对数导数。固定 $d$ 时 $\partial_t\log X=O(1),\ \partial_t\log T=1/t+O(d)$，固定 $t$ 时 $\partial_d\log X=1/d+O(1),\ \partial_d\log T=O(1)$，代入即可。

所有足够小跨度的实际转换点都由这些局部根给出。因为接触时 $0<d<2$，由 $b\le1,\ z<1/2$ 即知。又 $g(t)\le J\le R(b)\le R(\rho(t))$，两端比值趋于 1。若 $d$ 有正极限点，在 $t=0$ 的极限式里，低支给 $F=1+2d>1$，高支给 $F=(1+2d)^2/(1+d)^2>1$，均矛盾。高支极限的合法性由[接触证明式 (2)](../regularity/contact.md)保证。故 $d$ 一致趋零。反过来，若 $\delta_i$ 匹配式 (5) 且式 (9) 成立，左侧 $a<\rho$，右侧 $b>\rho$，两侧其余缝都是实际光滑最优支，中间缝恰在对应接触处。因此由唯一等误差解，确为实际转换。

接下来比较两种根。$d=0$ 时 $z_-=z_+=\alpha$，且 $\partial_z F(t,0,\alpha)=0$，因为 $A$ 是 $Q_t$ 的极大点。因此 $F,\tau,X,\Delta$ 在 $d=0$ 处的值和对 $d$ 的一阶导数两支都完全相同。这里对**每个**小 $t$ 都成立。若只在 $t=0$ 匹配一阶导，后面的差就可能被 $td$ 量级的项盖住。

要得出二阶差的主项，只需取 $t=0$。式 (5) 在原点延拓后有

$$
X(0,d)=\frac{d(1-z)+(\tau-1)/2}{\tau},\qquad
\Delta(0,d)=1-\frac1{\tau^2}.
$$

代入两支即得下表，省略 $O(d^3)$。

| 分支 | $\tau(0,d)$ | $X(0,d)$ | $\Delta(0,d)$ |
|---|---|---|---|
| 进入折角 $-$ | $1+d-d^2/2$ | $d-5d^2/4$ | $2d-4d^2$ |
| 离开折角 $+$ | $1+d-d^2$ | $d-d^2$ | $2d-5d^2$ |

写 $\xi=\xi_j(t)$。在相同 $d=O(\xi)$ 处，$X_--X_+=(-1/4+O(t+d))d^2$，而 $\tau_--\tau_+=O(d^2)$，使式 (9) 右边的差至多为 $O(j\xi d^2)$。由单调导数和式 (10)，

$$
d_- - d_+=\big(1/4+O(t+j\xi)\big)\xi^2 .
$$

把两个根分别代入 $\Delta$，记为 $\Delta_j^\pm(t)$。同 $d$ 时两支间已有 $d^2$ 的二阶差，加上根的位移乘一阶导数 2，得到

$$
\boxed{\begin{aligned}
\Delta_j^\pm&=2\xi\big(1+O(t+j\xi)\big),\\
\Delta_j^- -\Delta_j^+&=\big(3/2+O(t+j\xi)\big)\xi^2,\\
\log(\Delta_j^-/\Delta_j^+)&=\big(3/4+O(t+j\xi)\big)\xi .
\end{aligned}}
\tag{11}
$$

两者的对数导数也同式 (10) 第二式。所有估计对 $j$ 一致，且 $j\xi=O(t)$。

## 5　左侧缺口的统一导数

[缺口递推](../scales.md)给出 $r=1-q/P_t(A)$，$-\log r=t/2+O(t^3)$。还需对余项求导，故在此说明正则性。写 $\widetilde Q=Q_t(tu)/t^2,\ \widetilde P=P_t(tu)/t,\ \widetilde q=q/t^2$。对任意当前缺口 $\delta\in[0,1]$，下一缺口为

$$
\delta_{\rm new}=\delta-
t\min_{0<u<1}\frac{\widetilde q-(1-\delta)\widetilde Q}{\widetilde P}.
$$

在 $t=0$，所求最小值的目标为 $1/[8u(1-u)]-(1-\delta)/2$，在 $u=1/2$ 唯一非退化极小。两端一致发散，因此对全部 $\delta\in[0,1]$，充分小 $t$ 时极小点和极小值在邻域内解析。在 $\delta=0$，极小点是 $\alpha(t)$。在 $t=0$，极小点恒为 $1/2=\alpha(0)$。所以极小点相对 $\alpha$ 的位移有因子 $t\delta$。把极小值与 $u=\alpha$ 处的值比较，差有因子 $t^2\delta^2$，即

$$
\delta_{\rm new}=r\delta+t^3\delta^2 f_0(t,\delta)
$$

且 $f_0$ 及一阶导数都有统一界。令 $D_i=\partial_t\log\delta_i$，则

$$
D_{i+1}=D_i+r'/r+O(t^2\delta_i+t^3\delta_i|D_i|).
$$

由于 $\delta_1=1-t/8+O(t^2)$ 且 $\delta_{i+1}\le(1-c t)\delta_i$，几何求和得 $\sum_i\delta_i=O(1/t),\ \sum_i i\delta_i=O(1/t^2)$。先用 $\prod_i(1+C t^3\delta_i)=1+O(t^2)$ 得 $D_i=O(i)$，代回即得

$$
\begin{aligned}
\log\delta_i&=-(i-1)t/2+O(t+i t^3),\\
D_i&=-1/8-(i-1)/2+O(t+i t^2).
\end{aligned}
\tag{12}
$$

特别地，对数比 $\log(\delta_{K-j}/\Delta_j^\pm)$ 的导数至多 $-cK$。

## 6　转换点、宽度与小跨度求和

固定 $j$，在 $t\downarrow0$ 时，$\delta_{K-j}$ 趋于 1，$\Delta_j^\pm$ 趋于零。在小的固定正跨度 $t_0$ 处，$\delta_{K-j}$ 随 $K$ 指数趋零而 $\Delta_j^\pm$ 为正。两方程 $\delta_{K-j}=\Delta_j^\pm$ 都有唯一根，分别为实际两次转换。

在 $t=t_j$，由定义 $K t_j/2=j\log(4/t_j)$。由式 (7)、(11)、(12)，

$$
\log(\delta_{K-j}/\Delta_j^\pm)=O_j(t_j+K t_j^3)=O_j(t_j).
$$

对数比的负导数至少为 $cK$，给出式 (1) 中的位置。把 $t_-=T^-_{K,K-j}$ 代入另一侧，得到

$$
\log\frac{\delta_{K-j}(t_-)}{\Delta_j^+(t_-)}
=\frac38(t_j/4)^j(1+O_j(t_j)).
$$

两端之间的负导数为

$$
K/2+j/t_j+O_j(1+Kt_j^2)
=\frac K2(1+1/h_j)(1+O_j(1/K)).
$$

中值定理给出式 (1) 中的宽度。注意，若省去 $h_j/(1+h_j)$，相对误差可能仍有 $1/\log K$ 量级。

对所有 $j$，只要区间起点 $t_-\le t_0$，它在 $(0,t_0]$ 内的长度就由相同的对数比比较得

$$
w_{K,j}^{\rm small}\le C\xi_j(t_-)/K\le C(Ct_-)^j/K.
$$

即使右端跨出该范围，此式仍成立。因为后一对数比从左端的正值出发，减到零之前不可能在 $(0,t_0]$ 内留得更长。取 $t_0$ 充分小，使 $Ct_0<1$。$j>\sqrt K$ 的总量是 $O(e^{-c\sqrt K})$。对于 $j\le\sqrt K$，在起点有

$$
(c t_-)^j\le\Delta_j^-(t_-)=\delta_{K-j}(t_-)\le e^{-cK t_-}.
$$

若 $t_-\ge1/K$，取对数即得 $t_-\le Cj\log K/K$，反之此界也成立。于是固定 $J$，对 $J+1\le j\le\sqrt K$ 的所有项只需累加

$$
\frac CK\left(\frac{C j\log K}{K}\right)^j .
$$

相邻项之比为 $O(\log K/\sqrt K)$，故总和为 $O_J((\log K)^{J+1}/K^{J+2})$。

## 7　覆盖其余跨度，包括 1 和 2

最后还要排除靠近 1、2 的部分影响总长。这里单用[有限价分支定理](../regularity/theorem.md)，无需把固定紧区间的局部窗口展开延伸到边界。

考虑任一严格折角及其闭端点与 $[t_0,2]$ 的交。记交界价 $a=p_i<\rho<p_{i+1}=b$，$w=b-a$。在跨度 2 时，大于 $\rho(2)$ 的价格比例趋于 $\lambda(2)/(\lambda(2)+\mu(2))<1$，见[分位点证明](../regularity/theorem.md)。每价一旦穿过 $\rho$ 不会返回，故在当前折角上必有 $i\ge cK$。又由[统一缺口上界](../scales.md)，

$$
0\le D_K-g=S_i a-\rho q\le \rho(S_i-q)=O(e^{-cK})
$$

对当前整个范围一致成立。

因此 $a,b$ 一致趋向 $\rho$。否则取子列极限，$a\le\rho\le b$ 且至少一个不等号严格，由间隙严格单调性 $J_t(a,b)>J_t(\rho,\rho)=g$，矛盾。折角上 $b(1-x)-V=\theta w$ 且 $0<\theta<1$，所以 $x-A=O(w)$。又 $b-\rho=w(1-x/t)$。对 $(V+bx)e^{-x}-V$ 在 $x=A,b=\rho$ 展开，有

$$
D_K-g=A e^{-A}(b-\rho)+O(w^2).
$$

因 $1-A/t$ 有正下界，$w=O(e^{-cK})$ 一致成立。

按[总定理第 5 节](../regularity/theorem.md)，令 $z=S_{i+1}/S_i,\ u=X/t$，$X$ 为不封顶横坐标，$b_0$ 为满跨度辅助末价。比较实际价比 $z_a=a/b$，由接触等式得

$$
z_a=\frac{P_t(x)}{S_i+H_t(x)}
\le z=\frac{P_t(X)}{S_i+H_t(X)}.
$$

所以 $1-z=O(w)$，又 $X=A+O(w)$，因为驻点方程在 $z=1$ 非退化。右侧比值对横坐标在 $X$ 处有零导数，故 $z-z_a=O(w^2)$。于是 $1-z\asymp w$。后缀相等值在 $b$ 处为 $b z_a S_i$，在 $b_0$ 处为 $b_0 z S_i$，故 $b_0\le b$。

从折角左界起，辅助高度 $\mathcal H=b_0[z+(1-z)u]/\rho$ 始终至少为 1。由以上比较，

$$
0\le\mathcal H-1\le
\frac b\rho\big[z+(1-z)u-z_a-(1-z_a)x/t\big]=O(w^2).
$$

另一方面，由[严格弹性下界](../regularity/right.md)及[低支单调](../regularity/left.md)，有

$$
t(\log\mathcal H)'\ge A\frac{b_0-\rho}{1-\rho}\ge c(1-z).
$$

最后一步用到 $\mathcal H\ge1,\ u<1/2$。$z$ 随 $t$ 增大，故取当前交集右端的 $w_{\rm end}$，整个交集的导数下界均可用 $c w_{\rm end}$。右端的高度超额至多为 $Cw_{\rm end}^2$，从而交集长度至多 $Cw_{\rm end}=O(e^{-cK})$。最多 $K-1$ 个交集的总长仍为指数小。式 (2) 得证。

由于 $D_K(2)\to g(2)<g(\widehat t)$ 且 $D_K$ 关于跨度非减，[同位延长](../regularity/windows.md)中的定义域限制对充分大 $K$ 在整个范围消失。加上[初始区间展开式 (7)](../transitions/all-k.md)，即
$T_K=2L/K+(7L/18)K^{-2}+O(K^{-3})$，得到式 (3)。

## 8　有限价格数的独立确认

先按[预言](PLAN.md)直接解接触方程，再按[包围计划](enclosure-plan.md)对宽度向内、向外各移动两端。下表是[整数外舍入核验](enclosed.json)的严格宽度界和[十进制试算](checks.json)的近似比值。区间列统一向外舍入。

| $K$ | 首个严格折角的宽度包围 | 试算宽度除以式 (1) 主项，约 |
|---:|---|---:|
| 64 | $[2.46877,2.67451]\cdot10^{-4}$ | 1.004669 |
| 256 | $[2.12218,2.29903]\cdot10^{-5}$ | 0.998773 |
| 1024 | $[1.71575,1.85874]\cdot10^{-6}$ | 0.998938 |

严格核验不假设式 (1) 已在这些价格数上足够准确，也不要求 $t$ 已落入第 3 节的局部解析邻域。以下是[核验程序](enclose.py)使用的全域标量判据。

固定 $K,t$，只看最后内缝的折角。对每个 $0<x<t$ 解

$$
R(b)=(V+b x)e^{-x}-V,\qquad
a=\frac{1-V-b x}{t-x}.
$$

有唯一 $\rho<b<1$。左边随 $b$ 递减、右边递增。在 $b=\rho$ 右边至多为 $g<R(\rho)$，在 $b=1$ 右边为正，因 $x>V(e^x-1)$。写 $w=b-a>0,\ \phi=b(1-x)-V$，则

$$
b'=-\frac{e^{-x}\phi}{-\log b+x e^{-x}},\qquad
a'=-\frac{w+x b'}{t-x},
$$

撇号均对 $x$ 求导。实际折角必满足 $0<\phi<w$。现在限于试验跨度 $t<1$。$\phi$ 的每个零点都从正向负穿过。$\phi-w=a-V-bx$ 的每个零点也从正向负穿过，因在 $\phi=w$ 时 $0<-x b'<w<b$，可得 $a'<0,\ (V+bx)'>0$。故 $0<\phi<w$ 的部分是单个区间，其上 $a',b'<0$。再要求 $a>0$ 仍是区间。其上 $\theta=\phi/w$ 严降，因为

$$
w\theta'=(1-x-\theta)b'+\theta a'-b<0
$$

用到 $-x b'<b$。所以 $R(b)/a$ 严增，低侧折角条件 $\theta\ge(e^x-1)/(e^t-1)$ 给出一个右边界，高侧条件 $\theta\le V(e^x-1)/(a-V)$ 在 $a>V$ 时给出一个左边界。$a\le V$ 时高侧条件自动满足。

在折角上必有 $S_{K-1}=R(b)/a$。反过来，若此式成立并满足两侧条件，所有缝都可取真实等误差解。$S_{K-1}$ 由[两条几何界](../scales.md)直接包围。对预测区间向内移动宽度 $2\%$ 得到的两个跨度，各给两个有理 $x$。它们均满足两侧严格折角条件，且 $R(b)/a$ 分别在 $S_{K-1}$ 的包围下方、上方。因此两处都确实是严格折角。对向外移动的左试点，给低侧条件已违反且 $R(b)/a<S_{K-1}$ 的 $x$。若满足匹配等式则 $x$ 还要更大，仍违反低侧条件。对向外移动的右试点反向论证。由[单向转换定理](../regularity/theorem.md)，得到两个真实界点的包围。

复算只用 Python 标准库。从仓库根运行

~~~powershell
python -B evidence/price-loss/few/first-window/replay.py
~~~

[辅助试算](contact_limit.py)还检验了 $j=1,2,3$ 与 $t=.01,.001,.0001$ 的九组局部比值。依次为 $2\xi/(t/4)^j,\Delta_j^-/(2\xi),\Delta_j^+/(2\xi),(\Delta_j^--\Delta_j^+)/\xi^2,\log(\Delta_j^-/\Delta_j^+)/(t/4)^j$。在 $t=.0001$ 时各自与极限 $1,1,1,3/2,3/8$ 的偏差均小于 $.001$。这些十进制试点不参与解析证明。
