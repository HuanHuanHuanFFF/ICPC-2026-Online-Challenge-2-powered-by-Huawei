# 小跨度和价格数同时变化时的极限

沿用[有限价公式](formula.md)。$t$ 是连续表的罚项跨度，$K$ 是事先给定的正价数量。这里允许 $K$ 随 $t\downarrow0$ 任意变化。与[固定跨度、价格数趋于无穷的结论](../../../knowledge/finite-prices.md)的量词不同。

记

$$
\begin{aligned}
\rho&=(1-e^{-t})/t,\qquad a=1-t/(e^t-1),\\
q&=\max_x(P_t-H_t)=e^{-a}-1+a=g(t)/\rho,\\
p&=P_t(a),\qquad c=\max_x P_t(x),\qquad
\ell=\min(1,t)e^{-\min(1,t)},\\
Z_h(j)&=1-(1-q/\ell)(1-q/h)^{j-1},\quad h\in\{p,c\}.
\end{aligned}
$$

这里 $p$ 是单变量函数值。与价格主文比较时，主文的临界价格记为本篇的 $\rho$。有 $0<q<p<c<\ell$。

## 1　对全部 K 同时有效的闭合双边界

用 $U_t(\eta)$ 记 $\eta b=R_t(b)$ 处的值，显式公式见[式 (5)](formula.md)。则

$$
\boxed{
\min\bigg\{U_t\left(\frac q{Z_p(K)}\right),\frac{g(t)}{Z_p(K)}\bigg\}
\ \le\ D_K(t)\ \le\
U_t\left(\frac q{Z_c(K)}\right).
}
\tag{1}
$$

**证明。** 不封顶包络 $J_t^0$ 可写成

$$
J_t^0(x,y)=\max_w\big((y-x)P_t(w)+x(P_t(w)-H_t(w))\big).
$$

在 $w=a$ 代入给出下界，分别取两个最大值得到上界。

$$
p(y-x)+qx\le J_t^0(x,y)\le c(y-x)+qx.
\tag{2}
$$

对任意见证价格，若最坏损失不超过 $d$，把每个价截到至多 $\rho$。首价至多 $d/\ell$。内部每个截后相邻缝仍不超过 $d$。右价被截时只会下降，两价都被截时 $J_t(\rho,\rho)=g(t)\le d$。而此时 $J_t=J_t^0$，由式 (2) 归纳得第 $j$ 个截后价格至多 $d Z_p(j)/q$。若末价原来已不超过 $\rho$，与末缝相交得到第一项下界。否则第 $K$ 个截后价恰为 $\rho$，得到第二项下界。

反方向令 $d=U_t(q/Z_c(K))$，直接给出 $p_j=d Z_c(j)/q$。这个升序价组的首缝和末缝都恰为 $d$，中间各缝由 $J_t\le J_t^0$ 和式 (2) 也不超过 $d$。这解释了为什么第一步单独用 $\ell$，不能套用中间缝的 $c$。

## 2　统一相对误差为二阶

令

$$
Z(j)=1-(1-q/\ell)\exp(-(j-1)t/2).
$$

则

$$
\boxed{\displaystyle D_K(t)=
U_t\left(\frac q{Z(K)}\right)\big(1+O(t^2)\big)}
\tag{3}
$$

其中常数对所有正整数 $K$ 一致。

在 $x=tu,\ 0\le u\le1$ 上展开 $P_t,H_t$，或直接代入极大点，有

$$
\begin{aligned}
p,c&=t/4-t^2/16+O(t^3),\\
q&=t^2/8-t^3/16+O(t^4),\\
g(t)&=t^2/8-t^3/8+O(t^4).
\end{aligned}
$$

于是 $-\log(1-q/h)=t/2+O(t^3)$ 对 $h=p,c$ 都成立。对任意 $z\ge0$，函数 $1-e^{-z}$ 凹且零点值为零，故把 $z$ 乘 $1+O(t^2)$，函数值至多改变同阶相对量。将 $Z_h(j)$ 拆成 $q/\ell$ 加上 $(1-q/\ell)(1-(1-q/h)^{j-1})$，就有 $Z_h(j)=Z(j)(1+O(t^2))$ 一致成立。$U_t(\eta)$ 递增且 $U_t(\eta)/\eta$ 递减，故同样的相对控制可传入 $U_t$。

再检查式 (1) 的截断。若较小的下界是 $g/Z_p$，在第一项的交点写 $a_*=R_t^{-1}(U_t(q/Z_p))$。此时 $U_t(q/Z_p)>g/Z_p\ge g$，所以 $a_*\le R_t^{-1}(g)$。由[末缝公式](formula.md)，$R_t^{-1}(g)=1-t/2+O(t^2)$，因为在 $b=e^{-t}$ 处 $R_t(b)\sim t^2/2>g$，而 $1-b+b\log b=(1-b)^2/2+O((1-b)^3)$。故两项下界之比至多

$$
\frac{R_t^{-1}(g)}{\rho}=1+O(t^2).
$$

这就证明式 (3)。

**三个常用推论。**

首先，对所有 $K$ 一致，

$$
D_K(t)=
\frac{t^2}{t+8(1-e^{-(4K-3)t/8})}(1+O(t)).
\tag{4}
$$

因为 $1-q/\ell=e^{-t/8+O(t^2)}$，且 $1-e^{-t}-tb\le R_t(b)\le t(1-b)$。代入相交式，$U_t(\eta)$ 夹在 $\rho\eta t/(\eta+t)$ 与 $\eta t/(\eta+t)$ 之间。

其次，固定 $K$ 时有更精确的

$$
\boxed{D_K(t)=\frac{t}{4K-2}+\frac{K-5}{8(2K-1)}t^2+O_K(t^3).}
\tag{5}
$$

设 $D_K/t=d+e t+O_K(t^2)$。式 (4) 先给 $d=1/(4K-2)$ 和 $O_K(t)$ 的余量。此时最优末价趋向 $1-d<1$，所以全部内缝都走满跨度，末缝也取线性支。相邻价差的极限为 $4d>0$，由式 (7) 的一阶展开即见。更具体地，

$$
J_t^0(x,y)=\frac{t(y-x)}4+\frac{t^2(3x-y)}{16}+O_K(t^3).
$$

这是因为 $w=tu$ 时首项为 $t(y-x)u(1-u)$，最优 $u=1/2+O_K(t)$。首价 $D_K/\ell$、各内缝及末缝等误差。写 $p_j=(4j-3)d+v_jt$，即使暂时把 $e$ 理解为有界的 $(D_K/t-d)/t$，也有

$$
v_1=e+d+O_K(t),\quad v_j-v_{j-1}=4e-(2j-9/2)d+O_K(t),\quad
v_K=-e-1/2+O_K(t).
$$

消去 $v_j$ 得 $e=(K-5)/(8(2K-1))+O_K(t)$，不需预设有解析展开。

最后，若 $K t\to\lambda\in(0,\infty)$，

$$
\frac{D_K(t)}{g(t)}\longrightarrow\frac1{1-e^{-\lambda/2}},
\qquad
p_{\lfloor uK\rfloor}\longrightarrow
\frac{1-e^{-u\lambda/2}}{1-e^{-\lambda/2}}
\quad (0<u\le1).
\tag{6}
$$

第一式直接用式 (4)。此时 $D_K>R_t(\rho)$ 对充分小的 $t$ 成立，因 $R_t(\rho)/g(t)\to1$。故所有最优价都在 $\rho$ 左侧。由式 (2)，各最优价夹在 $D_K Z_c(j)/q$ 与 $D_K Z_p(j)/q$ 之间，得到第二式。[数值对照](scale.json)在 $Kt=1$ 时，$t=10^{-4}$ 的比值落在 $[2.541565493,2.541565494]$。

## 3　末价何时第一次严格超过临界价格

定义

$$
S_1=\ell,\qquad
S_{j+1}=\max_{0\le x\le t}\frac{S_jP_t(x)}{S_j+H_t(x)},\qquad
\delta_j=1-q/S_j.
$$

$S_j>q$ 且严格递减。确实，取 $x=a$ 即得严格下界 $q$，又因 $P_t-H_t\le q<S_j$，整个比值都严格小于 $S_j$。若忽略内缝的质量封顶，把每个 $J$ 换成 $J^0$，当末价是 $b$ 时前 $j$ 条缝的最佳上限恰为 $S_jb$。这是第 3 节二价相交论证的直接归纳。于是

$$
\boxed{\quad p_K>\rho\quad\Longleftrightarrow\quad
S_K<R_t(\rho)/\rho
\quad\Longleftrightarrow\quad
\delta_K<\delta_*:=1-g(t)/R_t(\rho).\quad}
\tag{7}
$$

因为未封顶的等误差价组若末价不超过 $\rho$，就同时是实际等误差价组。反过来，若实际末价不超过 $\rho$，所有内缝本来就等于未封顶值。等号时末价恰为 $\rho$，所以严格不等号不能删。

以下写 $r=1-q/p$，$\Lambda=-\log r$。由式 (2)，

$$
\delta_1 r^{j-1}\le\delta_j\le\delta_1(1-q/c)^{j-1}.
$$

这两个有理区间幂估计就足以核对[表内 13 个跨度](threshold.json)的确切门槛 $K_+$。例如

| $t$ | 1.998 | 1.44 | 0.998 | 0.25 | 0.1 | 0.01 | 0.001 | 0.0001 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| $K_+$ | 1 | 2 | 3 | 18 | 62 | 1061 | 15204 | 198072 |

对于小 $t$，把 $\log\delta_j$ 在相邻整数之间线性插值，记达到 $\log\delta_*$ 的唯一实数为 $J_*$。则 $K_+=\lfloor J_*\rfloor+1$ 且

$$
\boxed{J_*=\frac{\log(2/t)}{\Lambda}+\frac43-\frac{17}{96}t+O(t^2)
 =\frac2t\log(2/t)+\frac43+O(t\log(1/t)).}
\tag{8}
$$

位数接近整数时仍需式 (7)，不可把误差删掉再取整。

### 门槛展开证明

设 $P=P_t,\ H=H_t,\ Q=P-H$，当前缺口为 $\delta$。下一缺口满足

$$
\delta'-r\delta
=\max_{0<x<t}\frac{(1-\delta)(Q(x)-q)+\delta(q/p)(P(x)-p)}{P(x)}.
\tag{9}
$$

在 $x=a$ 分子为零。其导数为 $\delta(q/p)P'(a)=\delta(t^2/48+O(t^3))$，这里 $P'(a)=t/24+O(t^2)$。在整个 $[0,t]$ 上，$Q''=-1+O(t)$，$(q/p)P''=-1+O(t)$，故分子二阶导数也为 $-1+O(t)$，余项对 $0\le\delta\le1$ 一致。分子为正只可能在 $|x-a|=O(\delta t^2)$。此处 $P=t/4+O(t^2)$。以二次抛物线的最大值为上界，再以 $x=a+\delta t^2/48$ 为下界，得

$$
\delta'=r\delta+\frac{t^3\delta^2}{1152}+O(t^4\delta^2).
$$

由几何上界知 $\sum_j\delta_j=O(1/t)$。逐项取对数求和，先得 $\delta_j=\delta_1r^{j-1}(1+O(t^2))$ 一致成立，再将它代回误差和，

$$
\log\delta_j=
\log\delta_1-(j-1)\Lambda+\frac{t^2}{576}(1-r^{j-1})+O(t^3).
$$

线性插值后右边的几何项产生的额外误差为 $O(t^4)$，故实指标也可用此式。由初始量和末价阈值直接展开，

$$
\begin{aligned}
\log\delta_1&=-t/8-9t^2/128+O(t^3),\\
\delta_*&=t/2-7t^2/48+t^3/32+O(t^4),\\
\log\delta_*&=\log(t/2)-7t/24+23t^2/1152+O(t^3).
\end{aligned}
$$

在门槛处 $r^{J_*-1}=O(t)$，故 $(J_*-1)\Lambda=\log(2/t)+t/6-17t^2/192+O(t^3)$。再用 $\Lambda=t/2+O(t^3)$ 得式 (8)。
