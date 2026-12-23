# 有限价格网格的指数收敛与振荡前因子 / Finite-price grids and oscillating asymptotics

For arbitrary finite menus in the stated continuous relaxation, the excess worst loss over its all-price limit decays exponentially with the number of fixed prices. The rescaled excess has no limit. This is a statement about finite menu geometry, not a benchmark distribution.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/knowledge/finite-prices.md) · [证据所在目录 / artifacts](../../archive/competition/knowledge/)

## 结论

固定 $0<t\le2$。给定任意非空有限表，行是 $0\le h\le1,\ 0\le x\le t$，真值 $h\exp(-x)$。事先固定 $K$ 个正数，每个 $\alpha$ 读出 $h-\alpha x$ 的全部第一名，含所有并列。把全表真值第一与读出者中真值最好的差称为损失。$D_K(t)$ 表示对有限表取最坏上确界、再对这 $K$ 个常数取下确界。下面省略参数 $t$。

这是[原题读数](supported-points-and-worst-case-loss.md)的**连续放宽**。乘以 100 才是原分。此处不含整数格点、物理词的可实现性或未知输入的生成过程。三行实数表就足以逼出任何一套固定价格的最坏值。我们要问的是，把价格数量从有限推向无限，两个极值之间究竟隔着多少。

记

$$
a=1-\frac{t}{\exp(t)-1},\qquad
p=\frac{1-\exp(-t)}t,\qquad
d_0=p\exp(-a)-\exp(-t).
$$

全部正价的极限恰为 $d_0=g(t)$，每个有限 $K$ 都有 $D_K>d_0$。收敛速度由**两侧不同的三个斜率**决定，

$$
b_-=\frac{\exp(t)-\exp(a)}{t-a},\qquad
c=\frac{\exp(a)-1}{a},\qquad
b_+=\frac{(\exp(t)-1)/t-\exp(a)}{t-a}.
$$

令 $r=c/b_-\in(0,1)$，$s=c/b_+>1$，$\lambda=\log(1/r)$，$\mu=\log s$，$\gamma=\lambda\mu/(\lambda+\mu)$。则

$$
\boxed{\log(D_K-d_0)=-\gamma K+O_t(1).} \tag{1}
$$

还能分辨有界余项。存在只依赖 $t$ 的正数 $A,B$，由第 4 节的极限唯一指定。令 $C=\exp(a)(1/a+1/(t-a))$，则

$$
\boxed{
D_K-d_0\ \sim\
\frac{\displaystyle\min_{n,m\ge1,\ n+m=K+1}
     (A r^n+B s^{-m})}
{C\big[(1-r)^{-1}+(s-1)^{-1}\big]} .
} \tag{2}
$$

$n,m$ 取整数。对所有 $0<t\le2$，$\exp(\gamma K)(D_K-d_0)$ **没有极限**。普通的 K 次方根极限却存在。在 $t=1.998$ 和 $0.998$ 时分别约 0.7302289201 与 0.6953644930。

直观原因可以从一个极端表读出。把可见最高分记 $v$。当 $v$ 很小时，整段罚项都能沿着质量上限 $v\exp(x)$ 走。$v$ 超过 $\exp(-t)$ 后，右端先撞到 $h=1$，允许的跨度就开始变短。两个机制在同一点达到最坏误差。接近此点时，价格要在左右两侧以不同的几何尺度聚集。两侧分配的价格数必须是整数，最后一处衔接的位置决定了首项系数。

## 1. 把有限读数精确化成区间族

对测试损失 $d>0$，令 $0\le v\le1-d$，

$$
L=\min(t,-\log v),\quad \kappa=v\exp(L),\qquad
0\le x\le \min(t,-\log(v+d)),\qquad h=(v+d)\exp(x).
$$

$v=0$ 时取 $L=t$。真值不超过 $v$ 的行所能达到的最大线性读数是 $\max(v,\kappa-\alpha L)$。因为在 $[0,L]$ 上 $v\exp(y)-\alpha y$ 凸，之后质量最多为 1。两端分别由 $(v,0),(\kappa,L)$ 达到。

让待检行至少与两端打平所需的价格恰成区间

$$
 I(v,x,d)=[l,R],\qquad
 l=\frac{\kappa-h}{L-x},\qquad R=\frac{h-v}x. \tag{3}
$$

$x=0$ 时 $R=+\infty$。$x=L$ 时 $h>\kappa$，取 $l=-\infty$。下端小于 1，上端至少 $d/t$。因此价格可限在 $[0,1]$，取零的价格一律换成足够小的正数不会失掉覆盖。

**等价性。** 一套价格的最坏损失不超过 $d$，当且仅当它击中全部区间。若有实际损失严格更大，用真实可见最佳值为 $v$，在真冠军相同的 $x$ 处把质量压到 $h$。若有价格击中，此前更高的质量将严格压过所有可见赢家，矛盾。反过来，若有区间未被击中，三行 $(v,0),(\kappa,L),(h,x)$ 已使每个指定价格严格淘汰第三行。因价格有限，略增第三行质量或在质量已满时略减它的罚项，仍全都严格淘汰，于是得到大于 $d$ 的损失。若 $h=1,x=0$ 则它已击中所有正价，不会进入这种情形。

在 $0<x<L$，写

$$
 p(v)=(\kappa-v)/L,\quad
 W=h-v-p(v)x,\quad
 l=p(v)-W/(L-x),\quad R=p(v)+W/x.
$$

若 $l>R$，区间视为空。令 $d=d_0$。$W\ge0$ 且仅在 $v_0=\exp(-t),x=a$ 同时成立时为零。确实，对任意固定 $v$，

$$
\max_{0\le x\le L}\big[(v+p(v)x)\exp(-x)-v\big]
=\kappa g(L)\le g(t).
$$

$g$ 在此区间严格递增，证明见[主界](supported-points-and-worst-case-loss.md)。$v_0$ 两侧分别由 $\kappa<1$ 与 $L<t$ 保证严格。零点处 $h=p$，$W_x=0,W_{xx}=p>0$，且 $0<a<t$。因此全部正价的最坏损失为 $d_0$。下证也可取这三行，把第三行从弦上稍微压低，避免并列。$d>d_0$ 时全部区间有正宽度，紧性保证有限个价格就够。例如每个参数对都有一个价格使两端的比较均严格，该性质在参数对的小邻域上保持。

## 2. 从左右两端定义可接续的边界

设 $d=d_0+\epsilon$，只考虑 $\epsilon\ge0$ 充分小。定义

$$
F_\epsilon(q)=\min(1,\inf_{l>q} R),\qquad
G_\epsilon(q)=\max(0,\sup_{R<q} l).
$$

取值只在 (3) 的区间族内，空集时分别取 1、0。它们均关于 $q$ 不降。定义左右边界

$$
 P_1^\epsilon=\min(1,\inf R),\quad P_{n+1}^\epsilon=F_\epsilon(P_n^\epsilon),
\qquad Q_1^\epsilon=\max(0,\sup l),\quad Q_{m+1}^\epsilon=G_\epsilon(Q_m^\epsilon).
$$

若 $q_1\le\cdots\le q_K$，覆盖条件为 $q_1\le P_1^\epsilon,q_K\ge Q_1^\epsilon$，以及每一对相邻价格满足 $q_{i+1}\le F_\epsilon(q_i)$，等价于 $q_i\ge G_\epsilon(q_{i+1})$。没有击中的闭区间必严格落在某个空档中或躲在两端以外。这也解释了定义里两个**严格**不等号的用处。

第 $n$ 个价格从左数最多能到 $P_n^\epsilon$，从右数第 $m$ 个价格至少为 $Q_m^\epsilon$。同一个位置被计算两次，故 $n+m=K+1$。允许重复价格，左右边界相遇等价于可覆盖，

$$
 P_n^\epsilon\ge Q_m^\epsilon .\tag{4}
$$

充分性可在相遇区间内任取一值。左边序列超过此值的都压平至该值，右边低于此值的都抬平至该值，再拼接。如此任意一次相遇即充分。若有覆盖，则每个对应位置都满足 (4)。

在 $\epsilon=0$，$q<p$ 时 $q<F_0(q)<p$，$q>p$ 时 $p<G_0(q)<q$。内侧严格性来自唯一零宽点与紧性，外侧严格性来自 $x=a$ 且 $v$ 分别略低、略高于 $v_0$ 时的区间（第 3 节给出两端斜率）。同理 $0<P_1^0<p<Q_1^0<1$。因此 $P_n^0$ 从左趋向 $p$，$Q_m^0$ 从右趋向 $p$。若有另一极限，取逼近定义中上下确界的区间，就会在该极限得到另一零宽点。这里和下文的紧性论证可直接用两条不带除法的端点比较，消去 $x=0$ 或 $L=x$ 无穷端点。

**固定步数时** $P_n^\epsilon\to P_n^0,Q_m^\epsilon\to Q_m^0$。一方面 $d$ 增大时每个保留区间只会变宽，参数域只会缩小。另一方面任一严格满足 $l>q$ 的区间可继续用于上估 $F$，即使 $q$ 作趋零扰动。此处 $q\ge0$，故 $h<\kappa\le1$，可容纳对 $d$ 的微增。对 $G$ 只需取 $R<q$ 且 $l>0$ 的区间，理由相同。首步的 $\inf R$ 可取 $v=0,x=\min(1,t)$，有严格质量余量。$\sup l$ 亦由正下端点逼近。归纳即得连续性。故固定有限 $K$ 的两侧在零误差之上仍有一段不能相遇，$D_K>d_0$。

价格的下确界可取到。把价格截入 $[d_0/t,1]$，让 $d$ 下降到 $D_K$。各次覆盖条件在紧立方体中闭且嵌套，取公共解即可。相反，固定有限个正价时若漏掉一行的损失为正，严格淘汰有余量，微增其质量或微降其罚项即可增大损失，所以对表的最坏值通常须写上确界。

## 3. 局部两侧伸缩率

设 $y=v-v_0,\ z=x-a$。$l,R$ 对 $v$ 的两侧导数分别是

| 方向 | $l_v$ | $R_v$ |
|---|---:|---:|
| $y<0$ | $b_-$ | $c$ |
| $y>0$ | $b_+$ | $c$ |

对 $d$ 的导数分别为 $-d_l,d_R$，其中 $d_l=\exp(a)/(t-a),\ d_R=\exp(a)/a$。$x$ 的一阶导数均为零，二阶导数一负一正。这些都是在 $(v_0,a,d_0)$ 直接对 (3) 求导的结果。

严格凸性给 $b_->c>0$。设 $u=(\exp(t)-1)/t>1$，则 $\log u>1-1/u=a$，所以 $b_+>0$。最后 $b_+<c$，因为在右侧对 $W$ 求 $v$ 导数，弦峰高为 $g(-\log v)$，峰处 $x$ 的一阶项为零，故 $W_v=\exp(a)g'(t)/v_0>0$。

把价格 $q$ 改用局部坐标 $u=q-p+d_l\epsilon$。用帽号表示同一平移用于映射的输入和输出。记 $C=d_l+d_R$，$\phi(u)=\max(r u,s u)$。在原点两侧统一有

$$
\widehat F_\epsilon(u)=C\epsilon+\phi(u)+O(u^2+\epsilon^2),\qquad
\widehat G_\epsilon(u)=\phi^{-1}(u-C\epsilon)+O(u^2+\epsilon^2). \tag{5}
$$

**证明。** 写 $B(y)=b_-y$（左）或 $b_+y$（右）。单侧泰勒展开后吸收 $z$ 的交叉项，某个 $c_0>0$ 满足

$$
\widehat l\le B(y)-c_0z^2+O(y^2+\epsilon^2),\qquad
\widehat R\ge C\epsilon+cy+c_0z^2-O(y^2+\epsilon^2).
$$

在 $z=0$ 两个式子都是双侧估计。求 $\widehat F$ 时先令 $z=0$，取 $y=B^{-1}(u)+M(u^2+\epsilon^2)$，固定 $M$ 充分大，即得严格下端点条件和所需上界。原点本身用极限。反过来，能给出同阶或更低上界的区间必趋向唯一零宽点。若 $\widehat l>u$ 且 $\widehat R\le O(|u|+\epsilon)$，上面两式分别限制负的和正的 $y$，给出 $|y|=O(|u|+\epsilon)$。因此 $B(y)\ge u-O(u^2+\epsilon^2)$，代入 $\widehat R$ 得下界。对 $\widehat G$ 交换上下界的角色，先用 $y=(u-C\epsilon)/c-M(u^2+\epsilon^2)$ 和 $z=0$，其余同理。两片线性函数的斜率均严格正，跨零时的逆也有界，可以沿用同一个二阶余项。至此 (5) 成立。

## 4. 两个极限常数

取 $\epsilon=0$。由 (5)，左右正距离各服从 $v_{j+1}=\sigma v_j+O(v_j^2)$，其中 $\sigma$ 是 $r$ 或 $1/s$，严格介于 0 与 1。它们从不在有限步变零，进入小邻域后至多几何衰减，所以相邻两项之比除以 $\sigma$ 所得的正数列与 1 的差绝对可和。无穷乘积给

$$
A=\lim_{n\to\infty}\frac{p-P_n^0}{r^n}\in(0,\infty),\qquad
B=\lim_{m\to\infty}(Q_m^0-p)s^m\in(0,\infty).
$$

下面用一个误差估计处理步数与 $\epsilon$ 同时取极限。对 $0<\sigma<1$ 的局部比较递推

$$
u_{j+1}=\sigma u_j+c_1\epsilon\ \pm M(u_j^2+\epsilon^2)
$$

从固定的充分迟的第 $N$ 步起，$u_N^\epsilon\to u_N^0$。在足够小的邻域中取 $\sigma<q<\sqrt{\sigma}$，由归纳 $|u_{N+i}|\le q^i|u_N|+O(\epsilon)$。把误差乘以剩余的 $\sigma$ 次幂求和，利用 $q^2<\sigma$，得

$$
u_j=\sigma^{j-N}u_N+
\frac{c_1\epsilon(1-\sigma^{j-N})}{1-\sigma}
+O(\sigma^{j-N}|u_N|^2+\epsilon^2),\qquad j>N.
$$

在 $u_N^0/\sigma^N$ 有有限极限 $L_0$ 时，这给出统一比较式 $L_0\sigma^j+c_1\epsilon/(1-\sigma)+o(\sigma^j+\epsilon)$。含义是先固定 $N$，对任意 $j\to\infty,\epsilon\to0$ 取上下极限，再令 $N$ 变大。比较递推本身从第 $N$ 步开始，结论用于对原序列作单侧夹逼。无需假设跨过零以后沿原来一侧的斜率继续迭代。

记 $U=C/(1-r),\ W=C/(s-1)$。由 (5) 中 $\phi(u)\ge r u,\ \phi^{-1}(v)\le v/s$，分别用上面递推的减号和加号，得到

$$
\begin{aligned}
\widehat P_n^\epsilon&\ge -A r^n+U\epsilon+o(r^n+\epsilon),\\
\widehat Q_m^\epsilon&\le B s^{-m}-W\epsilon+o(s^{-m}+\epsilon).
\end{aligned}\tag{6}
$$

比较递推在小邻域内单调。若实际边界已向有利方向离开该邻域，利用它不回退，单侧比较仍然成立。

## 5. 为什么整数最小式给出首项

令 $M_K=\min_{n+m=K+1}(A r^n+B s^{-m})$。连续平衡两个指数再取最近整数，得 $M_K=\Theta(\exp(-\gamma K))$，最小点两侧的步数都趋于无穷。取任意固定小 $\xi>0$，令 $\epsilon=(1+\xi)M_K/(U+W)$，由 (6) 两侧相遇，所以 $D_K-d_0\le\epsilon$。

反向取任意可覆盖且 $\epsilon\to0$ 的价格列。第一个非负平移价格记为第 $n$ 个，从右数是第 $m$ 个，$n+m=K+1$。必有 $n,m\to\infty$，因为任一固定步数的左右边界仍严格在各自一侧，且由单调性首次过零的一步最多到 $\widehat F_\epsilon(0)=O(\epsilon)$。记这个价格为 $u_n$。

- 左侧把每个过渡输入限制为非正，则 (5) 用斜率 $r$ 给出上界。可从第 $N$ 步的 $\widehat P_N^\epsilon$ 起用加号递推作比较。上界先行过零时，真实输入仍非正，按单调性把上界截到 0 只会降低下一步上界。因此 $u_n\le -Ar^n+U\epsilon+o(r^n+\epsilon)$。
- 从右侧靠近它时，所有平移价均非负。因 $\max(0,\phi^{-1}(v))\ge v/s$，反向转移可用斜率 $1/s$ 的减号递推作下界，得 $u_n\ge B s^{-m}-W\epsilon+o(s^{-m}+\epsilon)$。这一步若漏掉非负截断，在折点附近会用错逆斜率。

故 $(U+W)\epsilon\ge Ar^n+Bs^{-m}-o(r^n+s^{-m}+\epsilon)$。取趋近下确界的覆盖，不需要预设最优价格列取得极小值。和上界合并即证 (2)。

令

$$
 n_K=\frac{\mu(K+1)+\log(\lambda A/(\mu B))}{\lambda+\mu}.
$$

这是去掉整数要求的唯一驻点。整数最小值只能取其左右两个整数之一。除去 $\exp(-\gamma K)$ 后，得到关于 $n_K$ 小数部分的连续非恒定周期函数。每个周期中，它是两个严格凸指数和分别在驻点两侧平移后的较小者，一段严格升、一段严格降，故每个水平至多对应两个相位。如果 $\mu/(\lambda+\mu)$ 为无理数，旋转相位稠密。如果是有理数且不等于 $1/2$，至少有三个不同相位周期出现。两者都排除常数极限。

[独立的奇偶相位证明](../../archive/competition/evidence/price-loss/phase-review/README.md)解决了比值恰为 $1/2$ 的情形。它在 $0<t\le2$ 内只有一个解 $t=1.53256620159\ldots$，且 $1.55<\log_s(A/B)<1.57$，两相位仍分开。因此首项系数在**每个**这样的固定跨度上都不收敛。[二阶项](../../archive/competition/evidence/price-loss/phase-review/NEXT.md)还定出了首项低估的方向和量级。

## 6. 单价的刻度

$t=1.998$ 时，单价取 $0<q\le1$，单价赢家罚项高于真冠军时，损失至多 $\max_{0\le u\le t}(1-qu-\exp(-u))$。反过来，赢家以低罚项胜出，损失至多 $q/e$。两行分别用高端满质量和低端零质量，放在线性打平位置附近，就能逼近相应上界。$q>1$ 时仅低端零质量例便给出至少 $1/e$ 的最坏损失。最优单价满足 $1-q+q\log q=q/e$，即 $q=0.4719950774\ldots$，最坏损失约 **17.36372853 原分**。相同放宽下全部正价为 8.21395654 原分。这个单价是事先固定值，和给定父本的位置导数不同。

## 证据与定位

[逐个空档的有理证书](../../archive/competition/evidence/price-loss/WAVE.md)覆盖 $t=0.998,1.998$ 的 53 组，最大 $K=120$。以 $t=1.998$ 为例，四个、八个、二十个事先固定的正价，比允许全部正价时最坏还能分别多丢 1.28697668、0.21597749、0.00388713 原分。到 120 个时剩约 $8.54\cdot10^{-17}$。这是全表最坏值之间的差，不能作为某次搜索的提分曲线。

正权加和只能读到支持点是多目标优化里的经典事实，参见 [Bazgan 等关于加权和的研究](https://link.springer.com/article/10.1007/s00224-021-10066-5)。此处固定了非线性真值和连续读数范围，误差是最佳真值的绝对差。上述整数相位证明由本题的指数型评分导出。未做文献优先权认定。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
