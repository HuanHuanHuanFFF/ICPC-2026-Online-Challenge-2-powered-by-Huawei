# 有限步误差的收敛级数与它的适用边界

[二阶估计](NEXT.md)为每个固定 $0<t\le2$ 给出正的 $K M_K^2$ 修正。进一步的问题是能否补足同次的常数项，继而继续任意多阶。答案取决于[跨越中央的条件](CROSSING.md)。

令 $z=r^n,\ w=\beta^m,\ S=Az+Bw,\ n+m=K+1$。下文只在

$$
\mathcal I_K=\{(n,m):S\le 2 M_K\}
$$

中取最小值。这个集合的大小对固定 $t$ 有界，其中 $z,w$ 各与 $M_K$ 同阶，$m$ 与 K 同阶。记 $d=d_0+\epsilon$，$g(T(\epsilon))=d$。令 $\bar\epsilon_K$ 为两侧延长边界第一次在同一位置相遇的超额损失。即对充分大的 K，取最小的 $\epsilon\ge0$ 使某个 $P_n^*\ge Q_m^*$。只需要 $T$ 的局部定义域。

**结论。** 存在与 K 无关的齐次多项式 $U_j(z,w;m)$，对 $z,w$ 为 $j$ 次，对 $m$ 至多 $j-1$ 次。对大 K，

$$
\bar\epsilon_K=\min_{\mathcal I_K}\sum_{j=1}^\infty U_j(z,w;m).
\tag{1}
$$

各项对固定 $t$ 以收敛级数给出。每个固定 $J\ge1$ 都满足

$$
\bar\epsilon_K-\min_{\mathcal I_K}\sum_{j=1}^J U_j(z,w;m)
=\Theta_{t,J}\big(K^J M_K^{J+1}\big)>0 .
\tag{2}
$$

只要在 $d=D_K$ 已有同位延长边界相遇，$\bar\epsilon_K=D_K-d_0$。因此几乎所有 $t$ 以及每个有理步长的 $t$ 上，(1)、(2) 对真实超额损失最终成立。

但在每个非退化紧区间 $J_0\subset(0,2]$ 内，都有一个稠密 $G_\delta$ 子集，其上

$$
\limsup_{K\to\infty}\frac{\bar\epsilon_K-(D_K-d_0)}{M_K^2}>0.
\tag{3}
$$

在这些跨度上，完整的二次式有无穷多次**高估**真实超额损失，量级达 $M_K^2$。同样有无穷多次低估，量级为 $K^2M_K^3$。这解释了为何对全域直接舍去一个实际空档，在步数项正确之后还可能错一整阶。

## 1. 临界边界的局部解析性

先证明存在实解析函数 $\mathcal A_t,\mathcal B_t$，使所有充分大的 $n,m$ 精确满足

$$
p-P_n(t)=\mathcal A_t(r^n),\qquad
Q_m(t)-p=\mathcal B_t(\beta^m).
\tag{4}
$$

这两个函数在零点都为零，一阶系数分别为 $A,B$。右式对 $t$ 也局部解析。左式对 $t$ 在 1 两侧分别解析，经过 1 时至少连续可微。对每个 $0<t\le2$，可在一个紧邻域内统一使用。

**左侧的初段。** 临界转移 $0<P\le p,\ Q=\mathcal F_{d_0}(P)$ 满足 $P\le Q\le p$。消元后接触式为

$$
H_0=[Pt+(Qe^t-P)x]e^{-x}-(Q-P)x-Pt-d_0(e^t-1)=0,\qquad (H_0)_x=0.
$$

这是[左延长式](NEXT.md)取极小点时的等价写法。$0<x\le1$ 时 $(H_0)_{xx}<0$，$1\le x<t$ 时 $(H_0)_x<0$，见[区间复核](NUMERIC.md)中的导数界。端点不可能最大。因此接触点唯一，$(H_0)_Q=x(e^{t-x}-1)>0$，隐函数定理给出解析性。首价 $P_1=g(t)e^\tau/\tau$，$\tau=\min(t,1)$，在 1 两侧分别解析，一阶导在 1 处一致。

**右侧的初段。** 首价 $Q_1>p$ 只可能来自 $v>e^{-t}$，固定 $ve^x$ 时最大值取在 $x=0$。由 $(1-v-g)/(-\log v)$ 的内点最大值可知 $Q_1(1-\log Q_1)=1-g$，解析且唯一。对下一步，给定 $p<Q<1$，求 $P=G^t(Q)$，有 $p<P<Q$。放宽为 $R\le Q$，在 $l$ 有固定正下界处可取极大。所有给出 $l>p$ 的点都在 $v>e^{-t}$。若未用满 $R=Q$，固定 $ve^x$ 略减 $x$ 会使 $l$ 升高，所以极大点用满该限制。此时 $0<x<-\log v$ 且 $(v+g)e^x<1$。严格条件 $R<Q$ 可由略降 $v$ 逼近。

令 $U=(Qx-g e^x)/(e^x-1)$，则接触式为

$$
J=1-U+P\log U-(Q-P)x=0,\qquad J_x=0.
$$

略降 $v$ 仍允许，因此极大点有 $l_v=(P/v-e^x)/(-\log v-x)\ge0$，推出 $P>v=U$。由 $J_x=0$ 知 $U'>0$，故 $U''<0$。在 $U>0,\ U'>0,\ U<P$ 的部分
$J_{xx}=(P/U-1)U''-P(U'/U)^2<0$。这部分是一个区间，因 $U'$ 只能从正穿向负。极大点唯一，$J_P=\log U+x<0$，再次应用隐函数定理。所得局部解析候选仍为真实极大点，因正的上支撑斜率可继续使用[全域切线界](../WAVE.md)。当 $Q\downarrow p$，接触点趋向唯一零宽点，右式在该点的解析延拓见[二阶估计第 3 节](NEXT.md)。

**尾段。** 把临界误差处的距离转移记作 $f_t(x)=\sigma(t)x+O_t(x^2)$，其中 $\sigma$ 是 $r$ 或 $\beta$。它在零点附近对 $t,x$ 解析。以下写出线性化所需的收敛证明。把解析式延到小复邻域。选 $q<1$ 使 $\sup|\sigma|<q$ 且 $q^2<\inf|\sigma|$，缩小邻域后 $|f_t(x)|\le q|x|$。于是

$$
\mathcal L_t(x)=\lim_{i\to\infty} f_t^{\circ i}(x)/\sigma(t)^i
$$

局部一致收敛，因为相邻差至多为常数乘 $|x|^2(q^2/\inf|\sigma|)^i$。极限解析，$\mathcal L_t'(0)=1$，且 $\mathcal L_t(f_t(x))=\sigma(t)\mathcal L_t(x)$。固定足够迟的一步 $N$，令 $z_N$ 为该步的距离。则所有后续距离等于

$$
\mathcal L_t^{-1}\big(C_t \sigma(t)^i\big),\qquad
C_t=\mathcal L_t(z_N)/\sigma(t)^N ,
$$

这里 $i$ 是从首价开始计的绝对编号。$C_t$ 正好是对应的极限常数，给出 (4)。初段的解析性确保了 $C_t$ 的跨度正则性，在 $t=1$ 的左式使用刚才的分段说明。

## 2. 收敛级数为何每次只多一个步数因子

令

$$
L(\epsilon)=\log\beta(T(\epsilon))-\log\beta(t)
=\kappa\epsilon+O_t(\epsilon^2).
$$

用 (4)，延长边界之差精确等于

$$
\Delta=(1+\epsilon/d_0)(p-\mathcal A_t(z))
-p(T(\epsilon))-\mathcal B_{T(\epsilon)}(w e^{m L(\epsilon)}).
\tag{5}
$$

在 $\mathcal I_K$ 内，$\epsilon=O_t(M_K)$ 时有 $\Delta_\epsilon=H+O_t(K M_K)>0$，每对整数在此范围内有唯一相遇根。范围取足够大的固定倍数即可。首项最小者的根为 $M_K/H+O_t(KM_K^2)$。若任何更早的 $\epsilon$ 已能同位相遇，则由[二阶估计第 4 节](NEXT.md)先得 $S=O_t(M_K)$，再得 $S\le M_K+O_t(KM_K^2)$，因此只须考虑 $\mathcal I_K$。

令 $u=mz,\ v=mw,\ \eta=m\epsilon,\ h=1/m$。将 (5) 中的 $z,w,\epsilon$ 分别写成 $hu,hv,h\eta$，并把差除以 $h$。所得函数在 $\eta=u=v=h=0$ 解析。确实，$L(h\eta)/h$ 有可去奇点，原差的每项扣掉常数后都含 $h$。在 $h=0$ 处得到方程

$$
H\eta=Au+Bv e^{\kappa\eta}.
\tag{6}
$$

在 $u=v=\eta=0$ 对 $\eta$ 的导数为 $H>0$，与小 $h$ 无关。故 $\eta=\Xi_t(u,v,h)$ 在共同小邻域解析，$\Xi_t(0,0,h)=0$。

把 $\Xi_t$ 对 $u,v$ 展成齐次项。第 $j$ 项的系数是 $h$ 的至多 $j-1$ 次多项式。可直接逐次隐式代入。除以 $h$ 后的原方程中，每个关于 $(u,v,\eta)$ 的 $k$ 次齐次项，其 $h$ 次数至多 $k-1$，因为 $L(h\eta)/h$ 中的 $\eta^i$ 项只带 $h^{i-1}$。把其中每个 $\eta$ 换成已知较低次项，每增加一次齐次次数，$h$ 的次数至多也增加一。只须除以固定的 $H$，归纳即得。

将每个齐次项乘以 $h$，代回 $u=mz,\ v=mw,\ h=1/m$，得到 $U_j$。$m^{j-1}$ 的系数正是 (6) 解的第 $j$ 次齐次项。对 $z,w>0$，每个这样的齐次多项式都取严格正值。一次项为 $(Az+Bw)/H$，以后每次展开 $Bw\exp(\kappa\eta)/H$，除了非负的其他项，至少有上一阶乘 $\kappa Bw/H$ 的正贡献。这给出所需的正下界。

解析级数对小 $h$ 一致收敛。截去第 $J+1$ 项之后的尾项为 $O_{t,J}(K^{J+1}M_K^{J+2})$，而第 $J+1$ 项在整个 $\mathcal I_K$ 上严格为正且同阶于 $K^J M_K^{J+1}$。上下界在每个候选上同时成立，取最小值不要求选择相同的整数。这就证明了 (1)、(2)。

## 3. 完整的二次式

写 $\mathcal A_t(z)=Az+A_2z^2+\cdots,\ \mathcal B_t(w)=Bw+B_2w^2+\cdots$。用点表示在 $\epsilon=0$ 对 $\epsilon$ 求导，例如 $\dot B=B'(t)/g'(t)$，$\ddot p$ 为 $p(T(\epsilon))$ 的二阶导。直接展开 (5) 得

$$
\begin{aligned}
U_1&=\frac S H,\\
U_2&=\frac{A_2z^2+B_2w^2}H
+\frac S{H^2}\left(\frac{Az}{d_0}+\dot B w+\kappa m B w\right)
+\frac{\ddot p S^2}{2H^3}.
\end{aligned}
\tag{7}
$$

若某侧的临界距离转移为 $f(x)=\sigma x+c_2 x^2+\cdots$、极限常数为 $C_1$，则该侧的 $A_2$ 或 $B_2$ 为 $c_2 C_1^2/(\sigma^2-\sigma)$。比较 (4) 中相邻两步的二次系数即可得到。上式中 $\kappa m B w S/H^2$ 是此前[显式步数项](NEXT.md)。其他三项都没有步数因子。

## 4. 中央双接触的严格二次偏差

取[跨中央证明第 4 节](CROSSING.md)构造的任一跨度，满足 $n+m=K,\ P_n^*=p_-,\ Q_m^*=p_+$。此处 $\epsilon=D_K-d_0$，令 $b=t-a,\ V=e^{-t}$。在 $v=V,\ x=a+\epsilon y$，两价端点有展开

$$
\begin{aligned}
l &=p_-+\epsilon^2 L_2(y)+O_t(\epsilon^3), &
L_2(y)&=-d_l(1+1/b)y-\frac p{2b}y^2,\\
R &=p_++\epsilon^2 T_2(y)+O_t(\epsilon^3), &
T_2(y)&=d_R(1-1/a)y+\frac p{2a}y^2 .
\end{aligned}
$$

这里 $y$ 在固定有界集内。两条曲线在零点的斜率均负，且

$$
\beta<\frac{L_2'(0)}{T_2'(0)}<\frac1r .
$$

事实上中间的比值等于 $a[\sigma/(e^a-1)-1]/b$。用[跨中央证明第 1 节](CROSSING.md)的支撑斜率 $\sigma$，其严格上下界 $p e^t-1$ 与 $e^t-1$ 代入正好给出上述两端。

在左延长族固定 $l=p_-$，可取 $v=V-\epsilon^2 L_2(y)/b_-+O_t(\epsilon^3)$，此时 $R-p_+=\epsilon^2[T_2(y)-rL_2(y)]+O_t(\epsilon^3)$。取固定的小正 $y$，中括号严格负。在右延长族固定 $R=p_+$，取 $v=V-\epsilon^2 T_2(y)/c+O_t(\epsilon^3)$。此时 $l-p_-=\epsilon^2[L_2(y)-\beta T_2(y)]+O_t(\epsilon^3)$。取固定的小负 $y$，中括号严格正。右侧的 $v$ 仍大于 $e^{-T(\epsilon)}$，因为 $V-e^{-T(\epsilon)}$ 为正的一阶量。两者均可用沿 $v$ 的微扰逼近严格条件。

因此两对最接近的同位比较都严格错开至少 $c_t\epsilon^2$，

$$
Q_m^*-P_{n+1}^*\ge c_t\epsilon^2,\qquad
Q_{m+1}^*-P_n^*\ge c_t\epsilon^2.
$$

其余同位比较的距离更大。前面两对的 $S$ 都为 $H\epsilon+O_t(K\epsilon^2)$。$S$ 沿整数位置的二阶差为 $Ar^n(1-r)^2/r+B\beta^m(1-\beta)^2/\beta$，在当前位置同阶于 $\epsilon$。所以其他任何候选的 $S$ 至少多固定正常数乘 $\epsilon$。在 $\mathcal I_K$ 内可用 (5) 得到相应的严格空隙。在 $\mathcal I_K$ 外，若同位空隙小于 $c_t\epsilon^2$，则到两个固定点的距离之和仍是 $O_t(M_K)$，同样推得 $S=H\epsilon+O_t(K\epsilon^2)$，矛盾。

在任意非退化紧区间 $J_0\subset(0,2]$ 上，可把上述正的下界系数换成只依赖 $J_0$ 的正常数。所用临界展开均局部一致，正的严格系数在紧集上有正下界，$t=1$ 两侧可分别处理。于是存在 $c_{J_0}>0$，使每个双接触点都满足

$$
\min_{i+j=K+1}(Q_j^*-P_i^*)>c_{J_0}M_K^2
\qquad\text{在 }d=D_K(t).
$$

这是开条件。用[跨中央证明第 4 节](CROSSING.md)的相同构造，满足该条件无穷多次的点形成稠密 $G_\delta$。在 $\mathcal I_K$ 内，(5) 的 $\epsilon$ 导数统一有界，故此时 $\bar\epsilon_K-\epsilon$ 也至少为正常数乘 $M_K^2$。这证明了 (3)。这些跨度的 $\omega$ 必为无理数，因而也有无穷多个 K 的相位与最近整数保持固定正距离。此时延长相遇式精确，(2) 给出低估。其余子序列上的相反符号来自 (3) 和 $K^2M_K^3=o_t(M_K^2)$。
