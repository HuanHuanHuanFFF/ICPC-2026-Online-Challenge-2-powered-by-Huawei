# 横穿速度的八分之一常数也有整段证明

[原接触式](../../../few/regularity/contact.md)考虑连续表中严格跨越临界价的两个价格 $0<a<\rho(t)<b<1$。它们随跨度变化，满足 $\sigma(t)a=J^\infty(a,b)=R_m^*(b)$。在满质量辅助长度 $L^\infty(a,b)=t$ 时，[普通导数证书](../README.md)给出

$$
\boxed{\displaystyle
1-\frac{dL^\infty}{dt}>\frac{b-a}{8\rho(t)}.}
$$

这里用[另一份整段证明](../../../few/regularity-review/contact.md)中的接触曲线再证一次。只须三个多项式在单位立方体上的 Bernstein 系数非负，无需切分区间。该常数对只保留前后缝弹性界的放宽式最优，未断言有真实的有限最优价组逼近取等。

## 1. 同一方向上要多留多少余量

沿用整段证明的全部记号。为便于核对，列出

$$
\begin{gathered}
\alpha=A/t,\quad A=1-t/(e^t-1),\quad \beta=1-\alpha,\quad
d=(b-a)/(t\rho),\quad z=x/t,\quad m=1-z,\\
h=\alpha+d m,\quad P=1-tdz,\quad Q=1+tdm,\quad
a=\rho P,\quad b=\rho Q,\quad j=1-t/8 .
\end{gathered}
$$

$x$ 是最坏接触横坐标。$U,W,I,H$ 为原接触式四个正弹性。前后缝只用 $0\le s<C,\ B>B_0$。沿保持单缝接触的方向 $d'=-d/8$ 取导，写 $X=-ta'/a,\ Y=-tb'/b$，故 $IX+HY=1$。这个方向只用于比较。令

$$
f=(1+U)X-WY-C,\qquad g=X+B_0Y-C,\qquad D_0=B_0(1+U)+W .
$$

由[整段证明式 (8)](../../../few/regularity-review/contact.md)，$B_0I>H$，且

$$
D_0-C[I(B_0+W)+HU]=(B_0I-H) f+[IW+H(1+U)] g .
$$

两权重之和恰为 $I(B_0+W)+HU$，因此只须加强到

$$
f,\ g>\frac{Ctd}{8-td}.
\tag{1}
$$

此时右边的加权和严格超过 $C[I(B_0+W)+HU]td/(8-td)$，所以 $C[I(B_0+W)+HU]/D_0<1-td/8$。实际速度比这个比值更低，见[速度式](../README.md)。

## 2. 略提高横坐标的导数下界

记

$$
R=(1-A)B_2(tz),\quad B_2(y)=(e^y-1-y)/y^2,\quad
k=z-z^2 R/h,\quad e_*=z^2(1-R/h),\quad \xi=z-te_* .
$$

有 $(1+d)z=\alpha+td e_*$ 和 $\xi>0$。下面只把 $z'$ 的下界改成

$$
z'>-\psi,\qquad
\psi=\frac{1/12-t^2/300-dz(1-tz)/8}{1+d}>0 .
\tag{2}
$$

先证 $-\alpha'<1/12-t^2/300$。写 $u=t^2$。由正项级数，

$$
Y_*=(2\sinh(t/2)/t)^2
\le 1+u/12+u^2/330 .
$$

从 $u^2/360$ 起相邻项之比至多 $4/56$。又

$$
(1/12-u/300)(1+u/12+u^2/330)-(1/12+u/330)
=u\left(\frac{23-u}{39600}-\frac{u^2}{99000}\right)>0 .
$$

代入 $-\alpha'=(1-1/Y_*)/u$ 即得。现在 $0<\psi\le 1/[12(1+d)]$，因为 $d<1,z<1/2,t\le2$。用[接触方向导数](../../../few/regularity-review/contact.md)，

$$
\begin{aligned}
(1+d-td\partial_z e_*)(z'+\psi)
={}&\alpha'+1/12-t^2/300\\
&+d(e_*+t\partial_t e_*-t\psi\partial_z e_*)\\
&+\frac d8(\xi-td\partial_d e_*-z(1-tz)).
\end{aligned}
$$

第一行严格正，第二行用 $\partial_t e_*>0,\ \partial_z e_*\le2e_*/z$ 与 $z(1+d)\ge\alpha>1/3$ 得正。末行用 $d\partial_d e_*\le z^2R/h$ 得非负。左边的首因子严格正。这就证明了 (2)。

以下将 $X,Y$ 分别降至

$$
X_0=A+td(jz-t\psi)/P,\qquad
Y_0=A-td(jm+t\psi)/Q .
$$

$f,g$ 同时严格降低，记新值为 $f_0,g_0$。对 $f$ 的单调性只需 $(1+U)/P>W/Q$，对 $g$ 直接成立。**不**把 $IX+HY=1$ 用到这组试值上。

## 3. 两个下界均只用整段标量估计

记 $E=C+\beta t,\ R_0=(1-A)B_2(A),\ r=(1-2\alpha)/t$。用[整段证明式 (3)](../../../few/regularity-review/contact.md)的

$$
\tfrac12-t/12+t^3/800\le\alpha\le\tfrac12-t/12+t^3/720,\qquad
E\le E_+=2+t^2/10,\quad C_+=E_+-\beta t .
$$

先看 $g_0$。在整段证明式 (9) 中把试值 $-1/[12(1+d)]$ 换为 $-\psi$，得到

$$
\frac{\alpha(1-h)Q}{Ctd}\left(g_0-\frac{Ctd}{8-td}\right)
=\alpha(1-h)\left[\frac{j-t^2d\psi}{PC}-\frac Q{8-td}\right]
+m(\alpha d m+\beta/8-r)-\beta\psi .
$$

因为 $t\psi/z\le t/(12\alpha)<j$，方括号中第一项至少为 $j/C_+$。由实际接触处的 $h<1$，替换后仍为下界。

对 $f_0$，记 $K_*=k/z$ 和 $b_*=E-\beta/\alpha=E R_0$。按整段证明式 (10)、(11) 合并，先保留 $h/P$ 和 $(1+d)z$ 中的全部信息，得

$$
\begin{aligned}
\frac{hk}{tdz}\left(f_0-\frac{Ctd}{8-td}\right)
={}&m(\beta-1/8-\psi/z)-b_*zm+(2-E)/t+rz/\alpha-Ez\xi\omega\\
&+K_*\left[z(b_*-1)+t\psi+(jz-t\psi)\frac hP-\frac{hC}{8-td}\right],\\
\omega={}&(R_0-R)/(A-tz).
\end{aligned}
\tag{3}
$$

这个表达式对 $E$ 严格递减，固定其余输入并代入 $C=E-\beta t$ 后，偏导为
$-1/t-z\xi\omega+z(K_*-m)-K_*h/(8-td)<0$。因为 $0<K_*-m<z<1/2$。故可用 $E_+$ 代替。再用

$$
\xi\le z,\qquad
\omega\le\Omega=(1-A)(1/6+A/12+A^2/30).
$$

后一界由 $B_2'(A)$ 的级数得到。从 $A^2/40$ 起相邻项的比不超过 $1/4$，因为 $A<7/10$。最后 $R\ge(1-A)/2$，且 $R\le R_0\le1-\beta/(\alpha E_+)$。因此对 (3) 的仿射参数 $K_*$ 只要分别代入

$$
K_{\rm lo}=1-\frac{z(\alpha E_+-\beta)}{h\alpha E_+},
\qquad K_{\rm hi}=1-\frac{z(1-A)}{2h}.
$$

不需要假设方括号的符号。

## 4. 三个多项式在整域的严格正性

先有 $z\le1/[2(1+d)]$。确实，$(1+d)z-tdz^2\le\alpha$，而左边在 $z\le1/2$ 严格递增，代入 $1/[2(1+d)]$ 得 $1/2-td/[4(1+d)^2]\ge1/2-t/16>\alpha$。实际 $h<1$ 且 $\alpha>1/3$，给出
$d(1+2d)/[2(1+d)]<2/3$，故 $d<11/12$。以四个独立参数 $T,D,\lambda,\nu\in[0,1]$ 写

$$
t=2T,\quad d=11D/12,\qquad
\alpha=\tfrac12-t/12+t^3(9+\nu)/7200,\quad
q=1+\lambda d,\quad z=\alpha/q.
$$

由于 $\alpha/(1+d)\le z\le\alpha$，该取值范围覆盖所需参数。以下符号只为逐项比对代码。记

$$
\begin{gathered}
m_1=q-\alpha,\quad P_1=q-td\alpha,\quad Q_1=q+tdm_1,\quad
h_1=\alpha q+dm_1,\quad B_1=E_+\alpha-\beta,\quad R_1=8-td,\\
\eta=q^2(1/12-t^2/300)-d\alpha(q-t\alpha)/8,\qquad
r=1/6-2t^2(9+\nu)/7200.
\end{gathered}
$$

于是 $\eta=q^2(1+d)\psi$。对 $g_0$ 的下界乘 $q^2(1+d)R_1C_+$ 得

$$
G=\alpha(q-h_1)(1+d)(jqR_1-C_+Q_1)
+C_+R_1\big[(1+d)m_1(\alpha d m_1+q(\beta/8-r))-\beta\eta\big] .
$$

对 $f_0$ 的下界分两行清分母。第一行乘 $\alpha q^2(1+d)$，第二行方括号乘 $q^2(1+d)P_1 R_1$，得到

$$
\begin{aligned}
U_1&=\alpha(1+d)
[m_1(q(\beta-1/8)-B_1)-q^2t/10+rq-E_+\alpha^2\Omega]-m_1\eta,\\
W_1&=R_1\{P_1[q(1+d)(B_1-\alpha)+t\eta]
+h_1[j\alpha q(1+d)-t\eta]\}-C_+h_1q(1+d)P_1 .
\end{aligned}
$$

代入两个 $K_*$ 端点后，剩下要验证

$$
\begin{aligned}
F_{\rm lo}&=U_1 E_+h_1 P_1 R_1+(E_+h_1-B_1)\alpha W_1>0,\\
F_{\rm hi}&=U_1 h_1 P_1 R_1+(h_1-(1-A)\alpha/2)\alpha W_1>0 .
\end{aligned}
$$

所有清除的分母严格正。[有理系数脚本](coefficients.py)从普通幂系数开始，沿四个坐标各做一次 Bernstein 变换。单个坐标若次数为 $n$，从幂系数 $a_j$ 得

$$
b_k=\sum_{j=0}^k a_j\binom{k}j/\binom nj.
$$

程序全程只用整数分子和公共正分母，变换后再按基函数 $\binom nk x^k(1-x)^{n-k}$ 展回普通幂，核对全部系数。得到[如下计数](results.txt)。

| 量 | 四个次数 | 全部系数 | 零系数 | 严格正 |
|---|---|---:|---:|---:|
| $G$ | 15, 5, 2, 4 | 1,440 | 15 | 1,425 |
| $F_{\rm lo}$ | 33, 7, 5, 8 | 14,688 | 54 | 14,634 |
| $F_{\rm hi}$ | 31, 7, 5, 8 | 13,824 | 54 | 13,770 |

三个式子的零系数都恰好是前两个指标同时为零，其余系数全部严格正。因此只要 $T,D$ 不同时为零，三个式子都严格正。由此得到 (1) 及开头的速度界。从仓库根运行 **python -B evidence/price-loss/phase-review/contact/analytic/coefficients.py** 可重放。另见[预案](PLAN.md)。
