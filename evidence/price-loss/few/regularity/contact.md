# 满质量辅助解只能向一个方向穿越长度上限

沿用[总定理](theorem.md)的记号。前缀系数 $\sigma=S_i(t)$，后缀损失 $R_m^*(b)$。设 $a,b$ 随 $t$ 满足

$$
\sigma a=J^\infty(a,b)=R_m^*(b).
$$

无长度上限的最坏表用到长度 $L=L^\infty(a,b)$。本节证明

$$
\boxed{\qquad L=t,\quad a<\rho(t)<b\quad\Longrightarrow\quad \frac{dL}{dt}<1.\qquad}
$$

证明分两步。有限个价格的全部信息先用两个单侧弹性不等式移去。余下的二元不等式用[整数区间证书](contact.cpp)检验整个闭矩形。

## 1　实际要核对的导数

以下只在接触处 $L=t$ 代入。记 $v=e^{-L}$，$w=b-a$，$x$ 为最坏表中漏读行的横坐标，

$$
J=J^\infty(a,b),\quad
\theta=\frac{b(1-x)-v}{w}=\frac{v(e^x-1)}{a-v}\in(0,1).
$$

为区分相对导数，设

$$
U=-aJ_a/J,\qquad W=bJ_b/J,\qquad
I=-a L_a/L,\qquad H=-b L_b/L,\qquad
s=t\sigma'/\sigma,\quad B=-b(R_m^*)'/R_m^* .
$$

$U,W,I,H$ 都严格正。前两者由总定理式 (5)，后两者由[三价稿式 (5)](../transitions/three.md) 的独立偏导给出，推导只用内缝驻点，与首尾价格数无关。具体地，写 $c_0=a-v$，有

$$
\begin{aligned}
G&=c_0 b+vw e^x,\qquad D=w(vc_0+a w\theta)+c_0G,\\
-D L_a&=(t-x)G+w\theta(b-v),\\
-D L_b&=c_0(w+a x)+vw[1-(1-x)e^x].
\end{aligned}
$$

联立三条等误差式取对数导数，得到

$$
-\frac{t a'}a=\frac{s(B+W)}{B(1+U)+W},\qquad
-\frac{t b'}b=\frac{sU}{B(1+U)+W}.
$$

因此 $L'<1$ 只需

$$
B(1+U-CI)+W-C(IW+HU)>0.
\tag{1}
$$

因为[前缀界](left.md)给出 $0\le s<C$。[后缀界](right.md)给出

$$
1+B>\frac{C(1-\rho)}{A(1-b)} .
$$

设该下界为 $1+B_0$，其中 $B_0>0$。式 (1) 的左端也等于

$$
(B+W)(1+U-CI)-U(W+CH).
$$

只需验证 $B=B_0$ 时为正。因为一旦验证成功，$1+U-CI$ 自动为正。

## 2　无量纲参数

令

$$
\alpha=A/t,\qquad d=\frac{b-a}{t\rho},\qquad z=x/t,\qquad
P=1-t d z,\quad Q=1+t d(1-z).
$$

此处 $P,Q$ 专指相对价格，与[低支函数](left.md)无关。由 $b x+a(t-x)=1-v$，得 $a=\rho P,\ b=\rho Q$。令 $z_*=1-v/a$，则 $b x=a z_*+w(1-\theta)$。若 $x\ge z_*$，前式给 $\theta\le1-z_*$，而 $\theta=(1-z_*)(e^x-1)/z_*>1-z_*$，矛盾。因此 $x<1-v/a<1-v/\rho=A$，所以 $0<z<\alpha<1/2$。于是 $b<1$ 给出

$$
0<d<\frac{1-\alpha}{1-z}<1.
$$

再记

$$
c=\alpha-dz,\qquad h=\alpha+d(1-z)=c+d,\qquad
a-v=t\rho c,\quad b-v=t\rho h .
$$

定义 $B_j(u)=\sum_{n\ge0}u^n/(n+j)!$，令 $V_0=1-t\alpha=1/(1+tB_2(t))$。由前面的 $\theta$ 关系，

$$
d\theta=h-Qz,\qquad
c\theta=V_0 z(1+t z B_2(tz)).
$$

两式相加解得

$$
\theta=1-tk,\qquad
k=z-z^2\frac{V_0 B_2(tz)}h,\qquad
(1+d)z=\alpha+t d e,\qquad
e=z^2\left(1-\frac{V_0 B_2(tz)}h\right).
\tag{2}
$$

因为 $V_0 B_2(tz)\le V_0 B_2(t)=\alpha\le h$，故 $0\le e\le z^2$。在整个矩形上，式 (2) 在 $[\alpha/(1+d),\alpha]$ 内唯一确定 $z$。确实，$(1+d)z-\alpha-td e$ 在左端非正、右端非负，且 $e_z\le2z$ 使其导数至少为 $1+d-2td\alpha>0$。因此也可在矩形边界使用连续延拓。

## 3　去掉易消失的因子

置

$$
\begin{aligned}
g_1&=P h+t d c\theta,&
\Delta&=P h^2-t d k(Pd+t c^2),\\
i_1&=(1-z)g_1+d\theta h,&
j_1&=zP h+d t c k(1-tz),\\
u_1&=P\theta(1-z).
\end{aligned}
$$

把第 1 节的偏导除以 $\rho$ 及 $t$ 的相应幂，得到

$$
G=\rho^2t g_1,\qquad D=\rho^3t^2\Delta,\qquad
tI=P i_1/\Delta,\qquad tH=Q j_1/\Delta .
$$

又 $e^x J=(b-v)(1-\theta)$，所以

$$
tU=\frac{u_1}{h k},\qquad
W=\frac{Q z}h=1-\frac{d\theta}h,\qquad
1+B_0=\frac{C(1-\alpha)}{t\alpha(1-h)}.
$$

在实际接触处，$1-h>0$，$\Delta,h,k$ 都严格正。将式 (1) 在 $B=B_0$ 处乘上正因子 $t^2\alpha(1-h)h k\Delta$ 后，就是下面的 $\mathcal F$。

$$
\begin{aligned}
Y_1&=(t h k+u_1)\Delta-C P i_1 h k,\\
Y_2&=(u_1+t d\theta k)\Delta-d\theta k C P i_1,\\
\mathcal F&=C(1-\alpha)Y_1-t\alpha(1-h)Y_2-\alpha(1-h)u_1 C Q j_1 .
\end{aligned}
\tag{3}
$$

该式在两条坐标轴上都恒零。

* $d=0$ 时 $z=\alpha$，$h=\alpha$，$k=k_0=\alpha(1-V_0 B_2(t\alpha))$。恒等式 $C=(1-\alpha)(1/k_0-t)$ 由 $C=(1-A)(t-A)/(A-A(A))$ 直接代入可得。于是 $tU=C/\alpha,\ tI=(1-\alpha)/\alpha,\ tH=W=1$，代入即为零。
* $t=0$ 时 $\alpha=1/2,\ C=2,\ z=1/(2(1+d)),\ h=z+d,\ k=(1-z)^2/(2h)$。式 (3) 代入后为零，也可把 $\mathcal F/(h k\Delta)$ 约成 $2[2z(1+d)-1]/[h(1-z)]$。

因此可直接证明 $\mathcal F/(td)>0$，解决两个坐标轴附近直接舍入会掩盖符号的问题。

## 4　只用整数和阶乘覆盖矩形

[核验程序](contact.cpp)的输入域固定为 $[0,2]\times[0,1]$。以下列出核验逻辑以便逐项复查。

1. 所有区间端点都是 $2^{-40}$ 的整数倍。加减精确，乘除用有符号 128 位整数并向外取整，区间绝对值上限 $10^6$，每次构造都断言。最大乘积小于 $2^{121}$。$B_2,B_3,B_2'$ 都保留原级数至 $n=21$，对 $0\le u\le2$ 余项小于一个刻度，因 $2\cdot22\cdot 2^{22}\cdot2^{40}<24!$。阶乘最大为 $25!$。
2. 对每个闭矩形，先用 $z\in[\alpha/(1+d),\alpha]$，再按式 (2) 反复收紧八次。固定实际 $e$ 时 $(\alpha+t d e)/(1+d)$ 随 $d$ 递减，因为 $t e\le t\alpha^2<\alpha$。每一步都保持所有可能真值。
3. 每个量保留九个区间，分别是 $t,d$ 两个方向的“零点值、当前值、从零点起的差商”三种选择的直积。令 $\partial_1,\partial_2$ 表示这两个差商，和、差按线性计算，乘积按
   $ \partial_1(fg)=f(t,d)\partial_1g+g(0,d)\partial_1 f $
   及交换因子的同式取交集。另一方向同理，连续应用给出混合差商。倒数从 $f\cdot f^{-1}=1$ 的同一公式解出。闭矩形碰轴时，对所有正参数仍有效，轴值按连续极限理解。
4. $\alpha=V_0B_2(t)$，其第一差商 $a_1=V_0(B_3(t)-B_2(t)/2)$。令 $Z=V_0 B_2(tz)$。可直接计算

$$
\begin{aligned}
\partial_1 z&=(a_1+d e)/(1+d),&
\partial_2 z&=(-\alpha+t e)/(1+d),&
\partial_1\partial_2 z&=(e-a_1)/(1+d),\\
\partial_1 Z&=V_0(zB_3(tz)-B_2(t)/2),&
\partial_1\partial_2 Z&=V_0(\partial_2 z)B_2'(\xi),&
tz&\le\xi\le t\alpha.
\end{aligned}
$$

最后一式用一元中值定理。$C$ 的差商取自第 3 节 $k_0$ 的公式。这使式 (3) 全部基本因子都可由正则表达式向外包围。

5. 交替平分 $t,d$ 两轴，直到每个闭矩形的混合差商下界严格正。递归深度达到 24 仍未得到正号即中止失败。实际通过 [96,117 个闭矩形](contact.txt)，最深 19 次，最小正下界为 $36984/2^{40}$。根矩形包含全部可能接触参数。轴上恒等为零，故混合差商正就是 $\mathcal F/(td)>0$。由式 (1) 完成所需的横穿证明。
