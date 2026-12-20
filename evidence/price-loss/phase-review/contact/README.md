# 满质量接触的速度余量

审查对象是[高支横穿证明](../../few/regularity/contact.md)和[它的整数证书](../../few/regularity/contact.cpp)。只考虑给定连续读数表。沿用原稿记号，$0<t\le2,\ a<\rho(t)<b<1$，满质量辅助解沿三条等误差式变化，$L$ 为其最坏表所需的长度。

**审查结论。** 原稿式 (1) 到式 (3) 的正因子、双差商的方向与整数外舍入成立。早稿从后缀引理引用 $x<1-v/a$ 时，$a<\rho(2)$ 超出了那条引理的开头设域。作者已在当前版本用直接的两行比较补齐，见下文。原证书用 GCC 13.1.0 加有符号溢出检查重放，通过 96,117 个叶矩形，最大深度 19，最小正下界 $36984/2^{40}$，与[存档结果](../../few/regularity/contact.txt)相符。[逐式审查](AUDIT.md)也核过另一种双差商展开及其 158,288 个矩形。

另从原始接触式出发，给出更强的结论。**在 $L=t$ 处，**

$$
\boxed{\displaystyle
1-\frac{dL}{dt}>\frac{b-a}{8\rho(t)} .}
\tag{A}
$$

常数 $1/8$ 在仅使用两个弹性界 $s\le C,\ B\ge B_0$ 的放宽式中不能提高。未断言有真实的有限价组逼近取等。另有一个在整个辅助矩形上的锐界，记原稿式 (3) 为 $\mathcal F$，则

$$
\boxed{\displaystyle
\frac{\mathcal F_d(2,0)}2
\le \frac{\mathcal F(t,d)}{td}
\le \frac{597}{2048},
\qquad
0.00685744258<\frac{\mathcal F_d(2,0)}2<0.00685744260 .}
\tag{B}
$$

比值在坐标轴上取连续极限，沿 $t$ 严格递减，沿 $d$ 严格递增。即使只需原稿的正号，也可以用下述独立的 [2,494 格普通导数证书](curvature.cpp)验证。

## 1. 直接微分，保留正分母

令 $v=e^{-L}, w=b-a,\ c_0=a-v$。两条接触方程是

$$
bx+a(L-x)+v-1=0,\qquad
c_0[b(1-x)-v]-vw(e^x-1)=0.
$$

写 $\theta=[b(1-x)-v]/w$。对 $(x,L)$ 的雅可比两行分别为
$(w,c_0)$ 和 $(-G,vc_0+aw\theta)$，其中 $G=c_0b+vwe^x$。第二条方程对 $a,b$ 的偏导分别是 $(b-v)\theta,c_0(1-x-\theta)$。于是行列式 $D=w(vc_0+aw\theta)+c_0G$ 严格正，且

$$
-D L_a=(L-x)G+w(b-v)\theta,\qquad
-D L_b=xG+w c_0(1-x-\theta).
$$

后一项等于原稿的 $c_0(w+ax)+vw[1-(1-x)e^x]$。对损失 $J=(v+bx)e^{-x}-v$，沿第一条方程消去 $x$，再用第二条驻点条件，得

$$
-e^xJ_a=\theta(L-x),\qquad e^xJ_b=(1-\theta)x,\qquad
e^xJ=(b-v)(1-\theta).
$$

设 $A=1-t/(e^t-1),\ \rho=(1-e^{-t})/t,\ \alpha=A/t$。上式只用到满质量分支的严格内点接触。为核对跨度限制，令 $z_*=1-v/a$。若 $x\ge z_*$，由 $b x=a z_*+w(1-\theta)$ 得 $\theta\le1-z_*$。但 $\theta=(1-z_*)(e^x-1)/z_*>1-z_*$。故 $x<z_*<A$，这对 $a<\rho(2)$ 同样成立。

把 $U=-aJ_a/J,\ W=bJ_b/J,\ I=-aL_a/L,\ H=-bL_b/L$ 代入等误差式的对数导数。在接触 $L=t$ 处得到

$$
L'=s\,R(B),\qquad
R(B)=\frac{I(B+W)+HU}{B(1+U)+W}.
$$

这里 $s=t\sigma'/\sigma,\ B=-b(R_m^*)'/R_m^*$。分母为正，且

$$
R'(B)=-\frac{U[IW+(1+U)H]}{[B(1+U)+W]^2}<0.
$$

因此只需[前缀界](../../few/regularity/left.md) $0\le s<C$ 和[后缀界](../../few/regularity/right.md) $B>B_0$，其中
$C=tq'/q,\ q=e^{-A}-1+A,\ 1+B_0=C(1-\rho)/(A(1-b))$。于是 $L'<C R(B_0)$。

## 2. 与原稿的分子对照

令 $d=w/(t\rho),\ z=x/t,\ P=1-tdz,\ Q=P+td$，
$c=\alpha-dz,\ h=c+d,\ V_0=1-t\alpha$。有 $a=\rho P,\ b=\rho Q,\ v=\rho V_0$，且 $b<1$ 给出 $h<1$，从而 $0<d<(1-\alpha)/(1-z)<1$。定义

$$
B_j(u)=\sum_{i\ge0}\frac{u^i}{(i+j)!},\qquad
Z=V_0 B_2(tz),\quad k=z-z^2 Z/h .
$$

由接触式 $d\theta=h-Qz,\ c\theta=V_0z+tz^2 Z$，相加得 $\theta=1-tk$，再由第一式得

$$
(1+d)z=\alpha+td\,z^2(1-Z/h).
\tag{1}
$$

独立证书保留如下形式，直接来自第 1 节的雅可比。

$$
\begin{aligned}
g&=cQ+d(V_0+t c\theta),&
\Delta&=d(V_0 c+Pd\theta)+cg,\\
i&=(1-z)g+d\theta h,&
j&=c(d+Pz)+d[zV_0-(1-tz)c\theta],&
u&=P\theta(1-z).
\end{aligned}
$$

这里 $G=t\rho^2g,\ D=t^2\rho^3\Delta$。因此
$tI=Pi/\Delta,\ tH=Qj/\Delta,\ tU=u/(hk),\ W=Qz/h$。另设

$$
M=t\alpha(1-h),\qquad N=C(1-\alpha)-M,\qquad B_0=N/M .
$$

分子、分母同时乘正的 $tMhk\Delta$，就有

$$
\begin{aligned}
1-C R(B_0)&=\frac{\mathcal F}{\mathcal D},\\
\mathcal D&=\Delta[N(thk+u)+MtQzk],\\
\mathcal F&=N[(thk+u)\Delta-CPihk]
+MQzk(t\Delta-CPi)-\alpha(1-h)CQju .
\end{aligned}
\tag{2}
$$

换入 $Qz=h-d\theta$ 即为原稿式 (3)。[符号复核](algebra.py)逐式比较雅可比、缩放、上述正因子、原稿及其 CROSS_CHECK 分支。后者的分子等于 $h\mathcal F$。以下在 $0\le t\le2,\ 0\le d\le1$ 上使用 (2) 的无分式形式，**只在实际接触处用 $\mathcal D>0$**。整个矩形允许延伸到 $h\ge1$，在那里不使用 $B_0=N/M$。

## 3. 横坐标在两方向都严格下降

把式 (1) 的左减右记为 $f$，令 $r=Z/h$。对 $0\le z\le\alpha$，$h\ge\alpha$，有 $0<r\le1,\ r_z\ge0$。在 $\alpha/(1+d)$ 和 $\alpha$ 处，$f$ 分别非正、非负。由 $A\le A(2)<3/4$ 得

$$
f_z\ge1+d-2td z>1/2.
$$

故这个根在整个闭矩形上唯一且局部解析。$f_d=z-tz^2(1-r\alpha/h)>0$，所以根随 $d$ 严格下降。

为核 $t$ 方向，使用

$$
\alpha=V_0B_2(t),\qquad V_0=1/B_1(t),\qquad
-\alpha'=1/t^2-1/(4\sinh^2(t/2)).
$$

最后的正量严格递减，证明见[后缀界末段](../../few/regularity/right.md)。由 $e^2>\sum_{j=0}^9 2^j/j!=20947/2835$ 得 $-\alpha'(2)>0.0689$，且 $A(2)>24/35$。特别地

$$
z\le \frac{1}{2(1+d)}.
$$

若右边低于 $\alpha$，代入 $f$，用 $\alpha\le1/2-0.0689t$ 和 $d/[4(1+d)^2]\le1/16$ 即得非负。若右边较高，直接由 $z\le\alpha$ 得证。

现在固定 $z,d$，写

$$
r=\frac{B_2(tz)}{B_2(t)+d(1-z)B_1(t)}.
$$

$B_1,B_2$ 分别是 $e^{tu}$ 与 $(1-u)e^{tu}$ 在 $[0,1]$ 上的积分。对数导数是相应权重下 $u$ 的均值，故 $(\log B_2)'\ge1/3$，且 $(\log B_2)'\le(\log B_1)'$。前者由均值的导数为方差，后者由额外权重 $1-u$ 递减。因此

$$
1+t\,r_t/r\ge 1+tz/3-(t-A)\ge1-t+7A/6>-1/5.
$$

这里 $z\ge\alpha/2$，$A'\le1/2$，末项在 $t=2$ 仍有严格余量。再由 $r\le1/(1+d)$，得

$$
d z^2(1-r-t r_t)
\le \frac{d}{4(1+d)^2}\left(1+\frac1{5(1+d)}\right)<0.0689 .
$$

最后一项令 $1/(1+d)=1/2+y$，其中 $y\ge0$。展开得 $0.06875+0.0125y-0.275y^2-0.05y^3$，删去负三次项即足够。于是 $f_t=-\alpha'-d z^2(1-r-t r_t)>0$。这就证明了根随 $t$ 也严格下降。给定一个矩形，只需在两个对角点各包一次标量根。

## 4. 一次得到锐界和横穿速度

记 $\mathcal G=8\mathcal F-td\,\mathcal D$。在两条坐标轴上 $\mathcal F=\mathcal G=0$。原稿已给出代入，另由[符号计算](algebra.txt)得到

$$
\mathcal F_t(0,d)=
\frac{d(2d+1)(64d^5+188d^4+208d^3+108d^2+26d+3)}
{192(d+1)^5}.
$$

可用 $\alpha=1/2-t/12+O(t^2), C=2-t/2+O(t^2)$，
$z_0=1/[2(1+d)]$，
$Z=1/2+t(z_0/6-1/4)+O(t^2)$ 与式 (1) 的一次项直接复算。于是
$\mathcal F_{td}(0,0)=1/64,\ \mathcal D(0,0)=1/8,\ \mathcal G_{td}(0,0)=0$。

[普通导数证书](curvature.cpp)核实下表所有严格符号，数值外包围见[输出](curvature.txt)。

| 范围 | 对 $\mathcal F$ 的结论 | 对 $\mathcal G$ 的结论 |
|---|---|---|
| $0\le t\le1,\ 0\le d\le1$ | $\mathcal F_{ttd}<0,\ \mathcal F_{tdd}>0$ | $\mathcal G_{tdd}>0,\ \mathcal G_{ttd}(t,0)>0$ |
| $1\le t\le2,\ 0\le d\le1$ | $\mathcal F_{ttd}<0,\ \mathcal F_{dd}>0$ | $\mathcal G_{dd}>0,\ \mathcal G_{td}(t,0)>0$ |

先看 $\mathcal F$。由 $d=0$ 轴积分，$\mathcal F_{tt}<0$ 对 $d>0$ 成立。由 $t=0$ 轴积分并接上表中后半段，$\mathcal F_{dd}>0$ 对 $t>0$ 成立。因此从零点起的割线斜率分别严格下降和严格上升，$\mathcal F/(td)$ 的两方向单调性成立。对轴上的极限，用 $\mathcal F_{ttd}(t,0)<0$ 与 $\mathcal F_{tdd}(0,d)>0$ 同理。于是精确下界在 $(2,0)$，精确上界在 $(0,1)$，得 (B)。

再看 $\mathcal G$。同样有 $\mathcal G_{dd}>0$ 对 $t>0$ 成立。在 $d=0$ 轴上，从 $\mathcal G_{td}(0,0)=0$ 积分并接上后半段，得 $\mathcal G_{td}(t,0)>0$。再积分即有 $\mathcal G_d(t,0)>0$。故 $t,d>0$ 时 $\mathcal G>0$。在实际接触处

$$
1-L'>1-C R(B_0)=\mathcal F/\mathcal D>td/8=(b-a)/(8\rho).
$$

放宽到 $s=C,B=B_0$ 时，沿正的 $t,d\downarrow0$，
$\mathcal F/(td\,\mathcal D)\to(1/64)/(1/8)=1/8$。这给出所述常数的适用边界。

## 5. 普通导数证书的误差与覆盖

程序只用有符号整数。在 $2^{-42}$ 网格上每步向外取整，各端点的整数绝对值至多 $2^{60}$。加减至多占 $2^{61}$，乘积至多 $2^{120}$，舍入与除法用有符号 128 位数。负数取下整用 $-\lfloor((-x)+y-1)/y\rfloor$，其中 $y>0$。禁止关闭断言。

给定矩形，先用第 3 节的单调性夹住 $z$。二分时若 $f$ 的符号因舍入不明，则用 $f_z>1/2$ 把距离包在两倍残差内。所有初等量都通过 $B_2$ 计算。对 $0\le x\le2$，

$$
\frac{B_2^{(j)}(x)}{j!}=\sum_{n\ge0}
\frac{x^n}{n!\,j!\,(n+j+1)(n+j+2)}.
$$

保留到 $n=21$，余项小于 $2\cdot2^{22}/22!<2^{-42}$。$C$ 用 $k_0=\alpha(1-V_0B_2(t\alpha))$ 与 $C=(1-\alpha)(1/k_0-t)$，在 $t=0$ 不除以 $t$。

对每个量记录总次数至 6 的 Taylor 系数，即 $(i,j)$ 项为普通偏导除以 $i!j!$。乘法作卷积，倒数由乘积恒为 1 逐次得到。为求隐式根，使用

$$
\Psi=h[(1+d)z-\alpha]-td z^2(h-Z)=0.
$$

设某一高次系数暂为零，此时方程左边的同次系数为 $R$，则真实系数为 $-R/\Psi_z$。同次其它未知项不会相互影响。利用根处的等式，

$$
\Psi_z=h(1+d)-2tdz(h-Z)+tdz^2[V_0t B_2'(tz)+d Z/h]>0 .
$$

这些系数在中心点和整个矩形上各算一次。对要判号的 $(i,j)$ 阶偏导除以 $i!j!$，沿中心到矩形中任一点的线段作一元 Taylor 展开，保留低于 $6-i-j$ 次的中心项，最后一阶用全矩形包围。设横纵位移为 $u,v$，原函数系数为 $f_{ab}$，则各项为

$$
\binom{i+a}i\binom{j+b}j f_{i+a,j+b}u^a v^b,\qquad a+b\le6-i-j .
$$

只检验 $d=0$ 的两个偏导时，把 $v$ 固定为中心纵坐标的负值。每格都要求全部相关符号严格，否则继续交替二分。初始深度 10，最深 13，完整覆盖 2,494 个叶矩形。第一版只核 $\mathcal F$ 时从深度 8 可过。加上 $8\mathcal F-td\mathcal D$ 后，粗格高阶项触及保护上限，改从深度 10 起算，没有放宽任何算术限制。

**保留的失败。** 直接要求 $\mathcal F_{td}>0$ 或 $\mathcal F_{tdd}>0$ 在整个矩形成立，都会在 $(2,1)$ 失败，[输出末两行](curvature.txt)已验证它们严格为负。早先手动提出 $t,d$ 两个因子时，还曾把 $N_y=(\alpha-V_0B_2(ty))/(t(1-y))$ 的 $(\alpha N_\alpha-zN_z)/(\alpha-z)$ 误作 $M=V_0[B_2(t\alpha)-B_2(tz)]/[t(\alpha-z)]$。正确值为 $(N_\alpha-zM)/(1-z)$，此路线未用于最终证书。

复核时在本目录运行以下命令。C++ 证书只需支持有符号 128 位整数的编译器。可选的符号核验使用 SymPy 1.14。

~~~text
g++ -std=c++20 -O2 -ftrapv curvature.cpp -o curvature.exe
.\curvature.exe
python -B algebra.py
~~~

[预案](PLAN.md)记录了形成假设与修正的先后。[文件摘要](SHA256SUMS)覆盖本目录的源码、证明和输出。
