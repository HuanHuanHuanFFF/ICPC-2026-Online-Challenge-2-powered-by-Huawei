# 两侧延长何时给出精确结果

沿用[二阶估计](NEXT.md)的记号。把 $P_n^*=(d/d_0)P_n(t)$ 和 $Q_m^*=Q_m(t')$ 称为延长后的两侧边界，其中 $g(t')=d$，$d=d_0+\epsilon$。若某个 $n+m=K+1$ 满足 $P_n^*\ge Q_m^*$，则 K 个真实价格足够。这个充分条件的逆在绝大多数固定跨度上最终成立，但对所有跨度统一使用会出错。

**精确分界。** 固定 $0<t\le2$，令 $D_K=D_K(t)$。若在 $d=D_K$ 有

$$
P_n^*<Q_m^*\qquad\text{对每个 }n+m=K+1,
\tag{1}
$$

就称该 K 需要单独处理跨越中央的一步。

* 对每个有理步长 $\omega=\mu/(\lambda+\mu)$，充分大的 K 都不会发生 (1)。
* 对几乎所有 $t$，充分大的 K 也不会发生 (1)。甚至无穷多次出现 (1) 的 $t$ 所成集合的 Hausdorff 维数为零。
* 但这个例外集是 $(0,2]$ 中的稠密 $G_\delta$。任给一个非空开子区间和一个充分大的 K，就能在其中找到某个跨度，使 K 个真实价格恰好够用，而所有同一位置的延长边界都还有严格空隙。

下面同时给出精确的判据。对固定 $t$ 和充分小的正 $\epsilon$，有

$$
\boxed{D_K\le d\iff
  \exists\, n,m\ge1,\quad n+m=K,\quad
  F_\epsilon(P_n^*)\ge Q_m^*.}
\tag{2}
$$

这里 **只有一步** 使用原跨度的实际映射 $F_\epsilon$，左边和右边的其余步仍为临界误差处的边界。这个式子还适用于 (1) 的例外值。比较 [主文式 (4)](../../../knowledge/finite-prices.md)，从共享一个价格改为跨过两个相邻价格，右边的指标和相应少了 1。

## 1. 唯一零宽点张开的两个价格

令 $V=e^{-t}, E=e^t, b=t-a$，并写 $P=p_-=p-d_l\epsilon,\ Q=p_+=p+d_R\epsilon$。这是 $v=V,x=a$ 对应的区间。关键等式为

$$
F_\epsilon(P)=Q,\qquad G_\epsilon(Q)=P.
\tag{3}
$$

但[左延长](NEXT.md)映射 $\mathcal F_d$ 和 $t'$ 处的临界右映射 $G^{t'}$ 都严格越不过这个空档，

$$
\mathcal F_d(P)<Q,\qquad G^{t'}(Q)>P.
\tag{4}
$$

用[空档支撑线](../WAVE.md)证明。若有遗漏 $l>P,\ R<Q$，可先移动到 $R=Q$ 且 $l>P$ 的点。令

$$
U(x)=\frac{Qx-de^x}{e^x-1},\qquad
\Phi(u)=\begin{cases}
(E-1)u-Pt,&u\le V,\\
1-u+P\log u,&u\ge V.
\end{cases}
$$

遗漏要求 $\Phi(U(x))>(Q-P)x$。然而 $U(a)=V$，$\Phi(V)=(Q-P)a$，且

$$
U'(a)=\frac{Q(1-a)-V}{e^a-1}
=\frac{d_R(1-a)}{e^a-1}\epsilon>0.
$$

$U$ 在 $a$ 的切线给出全域上界。直接由 $U'=(Q(1-x)-U)/(e^x-1)$，在 $U'>0$ 时有 $U''<0$，且任何 $U'$ 的零点只能从正往负穿过。$\Phi$ 连续、凹，在 $V$ 处允许的上支撑斜率包含

$$
\sigma=\frac{Q-P}{U'(a)}=\frac{t(e^a-1)}{b(1-a)}\ ,\qquad
PE-1<\sigma<E-1 .
$$

左边严格性来自 $pE-1=a/(1-a)$ 和 $e^a-1>a$。右边等价于 $e^a<1+b$。为证后者，令 $h(t)=\log((e^t-1)/t)=\log\int_0^1 e^{ty}dy$。$h''$ 为权重正比于 $e^{ty}$ 时 $y$ 的方差，严格为正。于是 $h(t)<t h'(t)=b$，即 $a<t-h(t)=\log(1+b)$。两条上支撑线合成，得 $\Phi(U(x))\le(Q-P)x$，排除了遗漏。稍增或稍减 $v$ 逼近中央区间，得到 (3)。这里 $l_v$ 在两侧均严格正。

若单独延长左式，$x=a$ 处 $\Phi(U(x))-(Q-P)x$ 的导数严格正，稍增 $x$ 后出现严格正的差。若单独用右式，则导数严格负，稍减 $x$ 可得正差。后者可令 $U(x)>e^{-t'}$，因为 $U(a)=V>e^{-t'}$。两种情形均可接着略降 $v$，在相应延长族内获得两个严格不等号，证明 (4)。

## 2. 只保留一个实际空档

下文写 $P_i^\epsilon,Q_j^\epsilon$ 为真实边界。用到[二阶估计前两节](NEXT.md)中的三个事实。

1. $P_i^\epsilon\ge P_i^*$，$Q_j^\epsilon\le Q_j^*$。若 $Q_j^*>p_-+C_0\epsilon^2$，则 $Q_j^\epsilon=Q_j^*$。这里及以下 $C_0$ 可取只依赖 $t$ 的充分大常数。
2. 若 $\mathcal F_d(q)<p_+-C_0\epsilon^2$，则 $F_\epsilon(q)=\mathcal F_d(q)$。事实上，延长族的最小点必须在 $v<V$，因为 $v\ge V$ 时 $R\ge\min_x R(V,x,d)=p_++O_t(\epsilon^2)$。
3. $\mathcal F_d(p_-)=p_++O_t(\epsilon^2)$，$G^{t'}(p_+)=p_-+O_t(\epsilon^2)$。前者由第 2 条、(3) 和 (4) 给出。后者由局部解析式 $G^{t'}(q)=p(t')+\beta(t')(q-p(t'))+O_t((q-p(t'))^2)$ 和 $p(t')=p_--C\epsilon/(s-1)+O_t(\epsilon^2)$ 给出。$\mathcal F_d$ 的斜率有统一正下界，因为最小式内所有线性函数的斜率在 $[0,t]$ 连续且严格正。$G^{t'}$ 在 $p_+$ 附近的右支斜率也有统一正下界，极限为 $\beta>0$。

若 (2) 右边成立，取左 $n$ 步与右 $m$ 步即可。每一边都比实际的极限边界保守，内部每步均满足覆盖不等式。若两边重叠，可压平为同一价格。这个充分性也可直接对实际边界作单调比较。

反过来，若某对同位延长边界 $P_i^*\ge Q_j^*$，$i+j=K+1$，则 $i\ge2$，因为对小 $\epsilon$ 有 $P_1^*<p(t')$。取 $n=i-1,m=j$，由 $F_\epsilon(P_n^*)\ge P_i^*$ 得证。

余下设已覆盖，且每对同位延长边界都严格错开。把价格排序，取首个 $q_i\ge p_-$，并令 $j=K+1-i$。因必须击中 $[p_-,p_+]$，有 $q_i\le p_+$。此前每个 $q_h\le P_h^*$。归纳时只需检查 $P_h^*<p_-$ 的情况，此时由第 2 条知道这一步延长边界等于实际映射值。分两种情形。

* 若 $q_i>P_i^*$，必有 $i\ge2$，且 $F_\epsilon(P_{i-1}^*)>\mathcal F_d(P_{i-1}^*)$。故 $P_i^*\ge p_+-C_0\epsilon^2$。于是 $Q_j^*>P_i^*$ 高于第 1 条的阈值，给出 $Q_j^*=Q_j^\epsilon\le q_i\le p_+$。取 $n=i-1,m=j$。由 $F_\epsilon(P_n^*)\ge q_i$ 以及第 3 条的正斜率得到
  $P_n^*=p_-+O_t(\epsilon^2),\ Q_m^*=p_++O_t(\epsilon^2)$。
* 若 $q_i\le P_i^*<Q_j^*$，则 $Q_j^\epsilon\le q_i<Q_j^*$，因此 $p_-\le q_i\le P_i^*<Q_j^*\le p_-+C_0\epsilon^2$。必有 $j\ge2$，由第 3 条知 $Q_{j-1}^*=p_++O_t(\epsilon^2)$。确实，$Q_{j-1}^*>p(t')$，若它比 $p_+$ 多或少一个充分大的常数乘 $\epsilon^2$，右支的正斜率与单调性就会排除 $Q_j^*$ 落在上面的范围。于是 $Q_{j-1}^*=Q_{j-1}^\epsilon\le q_{i+1}$。取 $n=i,m=j-1$，有 $F_\epsilon(P_n^*)\ge q_{i+1}$。

这证明了 (2)，并得到更强的必要条件。若覆盖且没有同位相遇，则上述相邻位置满足

$$
P_n^*=p_-+O_t(\epsilon^2),\quad Q_m^*=p_++O_t(\epsilon^2),
\qquad n+m=K.
\tag{5}
$$

## 3. 例外只能在指数窄的区间内

现取 $d=D_K$。价格下确界可取到，$\epsilon=M_K/H+O_t(KM_K^2)$。沿用[修正相位](LAW.md)记号，令 $L_0=\lambda+\mu$，$\rho=\lambda/L_0$，$z_0=\beta(1-r)/(1-\beta)$，

$$
\theta_K=\frac{\mu(K+1)+\log(Az_0/B)}{L_0}.
$$

若发生 (1)，由 (5) 和第 2 节第 3 条，相邻两对同位比较
$P_{n+1}^*-Q_m^*$ 和 $P_n^*-Q_{m+1}^*$ 都是 $O_t(\epsilon^2)$。这两对的 $S$ 都是 $O_t(M_K)$，因为到两侧固定点的距离之和是 $O_t(M_K)$，见[二阶估计第 4 节](NEXT.md)。将两式按该节式 (4) 展开并相减得

$$
(1-r)Ar^n-(1-\beta)B\beta^m
=\kappa\,[m(1-\beta)-\beta]B\beta^m\epsilon+O_t(M_K^2).
$$

左边除以 $(1-\beta)B\beta^m$ 恰为 $\exp(L_0(\theta_K-n))-1$，故

$$
\theta_K-n=\frac{\kappa\rho}{L_0 H}K M_K+O_t(M_K).
\tag{6}
$$

这里 $m=\rho K+O_t(1)$，$K^2M_K^2=o_t(M_K)$。右边首项严格正，因此充分大的 K 只能从整数的**右侧**迫近，恰好并列也不行。若 $\omega$ 有理，$\theta_K$ 的小数部分只有有限种取值，排除了无穷多次 (1)。

为处理整个参数域，先说明 $A(t),B(t)$ 在 $(0,2]$ 局部 Lipschitz。[二阶估计第 3 节](NEXT.md)已证 $B$。左侧初值 $P_1(t)=g(t)e^\tau/\tau$，$\tau=\min(t,1)$，局部 Lipschitz。$\mathcal F_{g(t)}$ 在每个固定步所需的局部紧区间内也是如此。将其最小式中的 $x$ 写为 $tw$，两端 $w=0,1$ 的发散在附近参数上一致，故只需在固定闭子区间取光滑函数的最小值。尾端在 $q=p$ 时唯一极小点是 $x=a$。因为 $v\ge V$ 时 $R\ge p$ 且只在该点等号，而 $v<V$ 时 $l=p$ 会强制 $R>p$。沿 $l=p$ 消元，极小点的二阶导为 $R_{xx}-R_v l_{xx}/l_v>0$。局部解析性与无穷乘积的 Lipschitz 估计同右边，因此 $A$ 也满足所需性质。

由[共振审查第 2 节](README.md)，$\lambda'>0,\ \mu'<0$，故 $\omega'<0$。取任意紧区间 $J\subset(0,2]$，则 $\theta_K(t)=(K+1)\omega(t)+\psi(t)$，其中 $\psi$ 为 Lipschitz 函数，而 $-\omega'$ 有严格正下界。于是对大 K，$\theta_K$ 严格下降且
$|\theta_K(t)-\theta_K(u)|\ge c_J K|t-u|$。令 $\eta=\min_J\gamma>0$。对每个会无穷多次发生 (1) 的 $t\in J$，由 (6) 可知无穷多个 K 满足

$$
\mathrm{dist}(\theta_K(t),\mathbb Z)\le e^{-\eta K/2}.
$$

对固定 K，只涉及 $O_J(K)$ 个整数，各自对应长度至多 $2e^{-\eta K/2}/(c_J K)$ 的区间。对任意 $\delta>0$，所有这些长度的 $\delta$ 次幂之和从 K 到无穷的尾和趋于零。这正是 Hausdorff 维数零的覆盖估计。取 $J=[1/h,2]$，$h$ 遍历正整数，得到全域结论。

## 4. 在任意开区间内构造严格例外

取 $0<t_1<t_2\le2$，任选 $\omega(t_2)<\alpha<\omega(t_1)$。令 $n=\lfloor\alpha K\rfloor,\ m=K-n$。选

$$
\epsilon_n(t)=\frac{p-P_n(t)}{P_n(t)/d_0+d_l}>0 .
$$

于是左延长边界精确满足 $P_n^*=p_-$。这是 $t$ 的连续函数，且 $\epsilon_n$ 在 $[t_1,t_2]$ 上一致指数趋零，见左延长映射的收缩率。以下的 $t'$ 由 $g(t')=g(t)+\epsilon_n(t)$ 给出，因此随 $t$ 连续。

在两个固定端点分别有

$$
\epsilon_n\sim \frac{Ar^n}{p/d_0+d_l},\qquad
Q_m(t')-p_+=B\beta^m-
\left(d_R-\frac{p'}{g'}\right)\epsilon_n
+o_t(\beta^m+\epsilon_n).
$$

因为 $\log(\beta^m/r^n)=L_0(n-K\omega)$，这个比值在 $t_1$ 趋零，在 $t_2$ 趋无穷。第二式的 $\epsilon_n$ 系数严格负，所以由连续性，在某个 $t\in(t_1,t_2)$ 有

$$
P_n^*=p_-,\qquad Q_m^*=p_+ .
\tag{7}
$$

第 2 节前两条给出 $P_n^\epsilon=p_-,Q_m^\epsilon=p_+$。这些结论在所取紧区间上对于充分小的 $\epsilon$ 一致成立，因为中心的严格余量、非退化二阶导和两侧斜率均连续，紧区间可用有限多个局部邻域覆盖。由 (3)，真实价格可以覆盖。任何覆盖的第 $n$ 个价格至多 $p_-$，第 $n+1$ 个价格至少 $p_+$。若把误差降到更低，任一这样的价格列都会漏掉 $v=V,x=a$ 的严格缩小区间。更低误差的覆盖也要覆盖当前误差，因此当前 $d$ 恰是 $D_K$。

但 $P_{n+1}^*=\mathcal F_d(p_-)<p_+$，且 $Q_{m+1}^*=G^{t'}(p_+)>p_-$。若有同位相遇在第 $i\le n$ 个位置，从右延长边界构成的后缀会迫使第 $n$ 个价格至少为 $Q_{m+1}^*>p_-$。若相遇在第 $i\ge n+1$ 个位置，从左构成的前缀会迫使第 $n+1$ 个价格至多为 $P_{n+1}^*<p_+$。这都与刚证的约束冲突，故所有同位比较严格错开。这里的前后缀可按主文的拼接方式，在相遇价处截平。

最后，$D_K(t)$ 对 $t$ 是 1-Lipschitz。把全表的罚项按跨度同比伸缩，价格按反比伸缩，保持全部线性第一集合。若跨度变大，全表真值和可见真值的两个最大值都只会降低，降低量均不超过跨度变化，所以它们之差变化至多同样多。表与价格的伸缩都是双射，取上、下确界保持该界。

为使事件对全部 K 有定义，取稍大于 2 的 $\widehat t$，使 $g'>0$ 等严格关系仍成立。令 $E_K$ 为 $D_K(t)<g(\widehat t)$ 且在 $D_K(t)$ 处发生 (1) 的 $t$。对每个固定 $t$，附加限制只会影响有限多个 K。由连续性，$E_K$ 相对开。上面的构造说明每个 $\bigcup_{K\ge N}E_K$ 都稠密。依次选择嵌套的非空闭子区间，分别含在这些开集与上一个区间内部，就知它们的交仍稠密。这证明所述 $G_\delta$ 结论。
