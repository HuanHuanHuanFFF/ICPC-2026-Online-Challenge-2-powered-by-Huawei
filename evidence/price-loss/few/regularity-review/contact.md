# 满质量接触的单变量判号证明

本节独立证明[高侧接触判据](../regularity/contact.md)的严格符号，适用范围仍为[给定实表](../formula.md)的 \(0<t\le2\)。核心做法是在满足接触条件的两价上，沿 \(d'=-d/8\) 的方向求导。两个不同的价变动不等式同时成立，就能保证原接触判据为正。最后只需七个单变量多项式的有理系数恒等式，全跨度一次检查。

## 1. 固定一个接触点

沿用[原判据第 1、2 节](../regularity/contact.md)的记号。设 \(L^\infty(a,b)=t\)，\(0<a<\rho<b<1\)，令
\[
v=e^{-t},\quad \rho=(1-v)/t,\quad A=1-v/\rho,\quad
\alpha=A/t,\quad\beta=1-\alpha,\quad
C=t \frac{d}{dt}\log(e^{-A}-1+A).
\]

记 \(x\) 为最坏交点横坐标，\(J=J^\infty(a,b)\)，以及
\[
\theta=\frac{b(1-x)-v}{b-a}=\frac{v(e^x-1)}{a-v},\qquad
U=-aJ_a/J,\quad W=bJ_b/J,\quad
I=-aL^\infty_a/t,\quad H=-bL^\infty_b/t .
\]
四个弹性 \(U,W,I,H\) 都为正。令
\[
1+B_0=\frac{C(1-\rho)}{A(1-b)}.
\]
所要证明的是，对所有 \(B\ge B_0\)，
\[
\mathcal Z=B(1+U)+W-C[I(B+W)+HU]>0 .
\tag{1}
\]
由 \(\mathcal Z=(B+W)(1+U-CI)-U(W+CH)\)，只需证 \(B=B_0\) 且 \(B_0>0\)。如此 \(1+U-CI>0\) 也会自动成立。

记
\[
d=\frac{b-a}{t\rho},\quad z=x/t,\quad m=1-z,\quad
P=1-tdz,\quad Q=1+tdm,\quad c=\alpha-dz,\quad h=\alpha+dm.
\]
有 \(0<d<1,\ 0<z<\alpha<1/2,\ 0<c<h<1\)，且 \(a=\rho P,\ b=\rho Q\)。其中 \(z<\alpha\) 由[原判据第 2 节](../regularity/contact.md)的 \(x<1-v/a<A\) 得出。用 \(a-v=t\rho c,\ b-v=t\rho h\) 及 \(v<a<b<1\) 得 \(0<c<h<1\)，继而 \(d<\beta/m<1\)。

写 \(B_2(s)=(e^s-1-s)/s^2\)，补 \(B_2(0)=1/2\)。用函数
\[
R=(1-A)B_2(tz),\quad R_0=(1-A)B_2(A),\quad
k=z-z^2 R/h,\quad e_*=k-zm=z^2(1-R/h),\quad
\xi=z-te_* .
\]
以下是原接触方程的改写，
\[
\theta=1-tk,\qquad
(1+d)z=\alpha+td e_*,\qquad
\alpha=z+d\xi.
\tag{2}
\]
确实，\(d\theta=h-Qz,\ c\theta=(1-A)z(1+tz B_2(tz))\)，两式相加可求出 \(\theta\)，再代入第一式。反过来，式 (2) 也给出这两式，所以能在接触点附近沿它微分。令
\[
k_0=\alpha(1-R_0),\qquad E=\beta/k_0 .
\]
将 \(t k_0=[1-(1-A)e^A]/A\) 及 \(A'=(1-A)\beta\) 代入 C 的定义，得到 \(C=\beta(1/k_0-t)=E-\beta t\)。

## 2. 整段标量界

下列多项式只用作同一段上的上下界，
\[
l=\frac12-\frac t{12}+\frac{t^3}{800},\qquad
u=\frac12-\frac t{12}+\frac{t^3}{720},\qquad
E_-=2+\frac{23t^2}{250},\qquad E_+=2+\frac{t^2}{10}.
\]
我们有
\[
1/3<l<\alpha<u<1/2,\qquad E_-<E<E_+ .
\tag{3}
\]

### 2.1 横坐标和 E

先说明 \(\alpha\) 的界。写 \(w=t/2\)。幂级数逐项比较给
\[
\left(1+\frac{w^2}3-\frac{w^4}{45}\right)\sinh w
\le w\cosh w
\le\left(1+\frac{w^2}3-\frac{w^4}{45}+\frac{2w^6}{945}\right)\sinh w .
\]
第一步，把 \(w^{2n+1}\) 系数乘 \((2n+1)!\)，比较 \(4n(n-1)/3\) 和 \((2n+1)(2n)(2n-1)(2n-2)/45\) 即可。第二步，\(n\le3\) 系数相等，\(n\ge4\) 时最后一项已压过前一负项，因为 \(2(2n-3)(2n-4)>21\)。于是
\[
u-t^5/30240<\alpha=\frac12+\frac{1/w-\coth w}{2}<u.
\]
在 \(t\le2\) 时 \(1/720-t^2/30240>1/800\)，得所需的 l。还会用到 \(\beta\ge1/2+t/16\) 及 \(A<7/10\)，前者由 \(u\le1/2-t/16\)，后者由 \(t u\) 递增及 \(2u(2)=31/45\) 得出。

记 \(S_-(s)=\sum_{i=0}^4(i+1)s^i/(i+2)!\)，\(S_+(s)=S_-(s)+(8/7)s^5/840\)。由相邻项比值，在 \(0<s<7/10\) 上，
\[
S_-(s)<1-(1-s)B_2(s)=\sum_{i\ge0}\frac{i+1}{(i+2)!}s^i<S_+(s).
\]
从 \(i=5\) 起，其后一项比当前项至多 \((7/48)(7/10)<1/8\)。因此要证式 (3) 的 E 界，只需证
\[
\Pi_1=\frac{1-u-u E_- S_+(tu)}{t^2}>0,\qquad
\Pi_2=\frac{l E_+ S_-(tl)-(1-l)}{t^2}>0 .
\tag{4}
\]
两者的分子在零点都没有常数和一次项，约分后是多项式。所有 \(\Pi_i\) 的正性统一在第 6 节给出。

### 2.2 三个直接推论

其一，
\[
C\beta>A,\qquad C/\alpha<4.
\tag{5}
\]
由式 (3) 可知 \(C>E_--t(1-l)\)，右边在本段递减，末值为 \(791/750>62/59\)。另一方面 \(-1/12\le\alpha'<0\) 见[右侧末节](../regularity/right.md)，因此
\[
(A/\beta)'=(\alpha\beta+t\alpha')/\beta^2>0
\]
使用 \(\alpha\beta\ge2/9>2/12\)。于是 \(A/\beta\le 2u(2)/(1-u(2))=62/59\)。另一方向用 \(\beta\ge1/2+t/16\) 得
\[
C<E_+-t(1/2+t/16)=2-t/2+3t^2/80<2-t/3<4\alpha.
\]

其二，\(m-tk>0\)。确实，\(h<1\) 且 \(R\ge(1-A)/2\)，故
\[
m-tk\ge 1-(1+t)z+t z^2(1-A)/2
\ge \Pi_3=1-(1+t)u+t u^2(1-tu)/2>0.
\]
第二步先将 \(A\) 增至 \(tu\)，再用此二次式在 \(z\le u\le1/2\) 上递减。

其三，
\[
R\le R_0\le \alpha,\qquad
0<\omega:=\frac{R_0-R}{A-x}\le\frac16.
\]
第一组用 \((1-A)B_2(t)=\alpha\)，第二组用 \(B_2'(s)=\int_0^1 v(1-v)e^{sv}\,dv\le e^s/6\) 和 \((1-A)e^A<1\)。特别地 \(0<e_*<z^2,\ 0<\xi<z,\ zm<k<z\)。

## 3. 沿接触曲线选取一个方向

下面只让无长度上限的单缝保持 \(L^\infty(a,b)=t\)，两个价格由式 (2) 给出，不要求这个方向下全组始终等误差。取 \(d'=-d/8\)，撇号沿此曲线对 t 求导。先证
\[
z'>-\frac1{12(1+d)} .
\tag{6}
\]
把 \(e_*\) 暂当作 \((t,z,d)\) 的函数，偏导时其他两个参数保持不动。由 \(e_*=z^2(1-R/h)\)，
\[
\partial_z e_*\le2e_*/z,\quad
d\partial_d e_* =z^2(R/h)\,dm/h\le z^2 R/h,\qquad
\xi-td\partial_d e_*\ge z-tz^2>0 .
\]
另有 \(\partial_t e_*>0\)，因为
\[
-\partial_t\log(R/h)
=\beta-z B_2'(tz)/B_2(tz)+\alpha'/h>0.
\]
确实 \(B_2'/B_2\) 是 \([0,1]\) 上以 \((1-v)e^{sv}\) 加权的 v 均值，导数为方差。在 \(s\le1\) 时它不超过 \((3-e)/(e-2)<1/2\)。同时 \(\beta>1/2,\ z<1/2,\ h>1/3,\ \alpha'\ge-1/12\)。

式 (2) 的 \(z\) 偏导分母 \(1+d-td\partial_z e_*\ge1+d-2tdz>1-d>0\)，给出局部光滑曲线。式 (2) 还原的交点和驻点仍严格满足 \(v<a,\ 0<x<t,\ 0<\theta<1\)，所以由[驻点唯一性](../transitions/three.md)确为满质量辅助接触。对式 (2) 求导，
\[
(1+d-td\partial_z e_*)z'
=\alpha'+d(e_*+t\partial_t e_*)+\frac d8(\xi-td\partial_d e_*).
\]
最后用
\[
\frac{t\,\partial_z e_*}{12(1+d)}
\le \frac{t e_*}{6 z(1+d)}\le e_*,
\]
其中 \(z(1+d)\ge\alpha>1/3\)。这证明式 (6)。

令 \(X=-ta'/a,\ Y=-tb'/b,\ j=1-t/8\)，则
\[
X=A+\frac{td}{P}(jz+tz'),\qquad
Y=A-\frac{td}{Q}(jm-tz'),\qquad
I X+H Y=1.
\tag{7}
\]
末式来自 \(L^\infty(a,b)=t\)。只需得到
\[
B_0 I>H,\qquad f=(1+U)X-WY-C>0,\qquad g=X+B_0Y-C>0 .
\tag{8}
\]
因为式 (7) 保证式 (1) 在 \(B=B_0\) 时的左端恰为
\[
(B_0 I-H) f+[I W+H(1+U)] g .
\]
这里没有要求 \((B_0+W)Y>UX\)。

先证第一个不等式。用[原偏导式](../regularity/contact.md)或直接对交点和驻点两式联立求导。记 \(G=(a-v)b+v(b-a)e^x\)，用 \(v e^x=v+(a-v)\theta\) 得 \(G=t\rho^2(Ph+tdc\theta)\)。于是
\[
\frac HI=\frac ba
\frac{xG+(b-a)(a-v)(1-x-\theta)}
{(t-x)G+(b-a)(b-v)\theta}.
\]
代入 \(x=tz\)，得到
\[
\frac HI=\frac QP
\frac{zPh+dt c k(1-tz)}
{m(Ph+td c\theta)+d\theta h}
<\frac{Qz}{P m}.
\]
交叉相乘后只需 \(k(1-tz)<z\theta\)，这等于 \(k<z\)。又 \(Pm-(1-h)=\alpha-z+d m(1-tz)>0\)，故由式 (5)
\[
1+B_0=\frac{C\beta}{A(1-h)}>\frac1{Pm}=1+\frac{Qz}{P m}.
\]
因此 \(B_0 I>H\)。

剩下的 f 和 g 都随式 (7) 中的 \(tz'\) 严增。对 f 用 \((1+U)/P>W/Q\)，因为 \(P<Q,\ W=Qz/h<1\)。以下用较小的试值
\[
tz'=-\zeta,\qquad \zeta=\frac{t}{12(1+d)}
\]
代入 X、Y，此后得到的量记作 \(f_0,g_0\)。试值不要求满足第三个等式 \(IX+HY=1\)，该等式仅在实际微分方向使用。

## 4. 含后缀系数的 g

令 \(r=(1-2\alpha)/t\le1/6,\ D_*=d m\)。用 \(Qz+P m=1\) 直接合并得
\[
\frac{Q g_0}{td}
=\frac{j-\zeta td}{P}+
\frac{C}{\alpha(1-h)}
\left[m\left(\alpha D_*+\frac\beta8-r\right)-\frac{\beta}{12(1+d)}\right].
\tag{9}
\]
由 \((1+d)z\ge\alpha>1/3\) 得 \(\zeta/z\le t/(12\alpha)<1/2<j\)，所以 \((j-\zeta td)/P\ge j\)。将式 (9) 乘 \(\alpha(1-h)/C\)，由式 (5) 可知下式是严格下界，
\[
\frac j4(\beta-D_*)+\alpha m D_*+
m\left(\beta/8-1/6\right)-\frac{\beta}{12(1+d)} .
\]
现在夹住 \(m\) 于 \(\beta\le m\le\beta+\alpha d/(1+d)\)。正的 \(D_*\) 项用 m 下界，负的一次项用 m 上界，得到
\[
\frac{\beta(4\beta-t)}{32}
+D_*\left[\frac t{32}-(\beta-1/2)^2\right]
+\frac d{1+d}\left[\frac\beta{12}-\alpha(1/6-\beta/8)\right].
\]
第一项至少 \(1/128\)，因为 \(\beta\ge1/2+t/16\)。中间项非负，因为 \(\beta-1/2\le t/12\)。末项至少 \(-1/192\)，因为最后的方括号在 \(\beta\in[1/2,2/3]\) 上随 \(\beta\) 递增，起点为 \(-1/96\)，且 \(d<1\)。故 \(g_0>0\)。

## 5. 含单缝偏导的 f

### 5.1 消去重合点处的相消项

由交点公式，
\[
U=\frac{P\theta m}{t h k},\qquad W=\frac{Qz}h,\qquad
(1+U-W)t h k=\theta(1-c).
\]
最后一式也可用 \(h-Qz=d\theta,\ Pm+td k=1-c\) 核对。代入 \(f_0\) 得
\[
\frac{h k f_0}{tdz}
=\left(j-\frac{\zeta}{z}\right)\frac{h k}{P}
+\frac{j z m-\zeta(m-tk)}{t z}
+\frac{\alpha(1-c)(1-tk)-C h k}{tdz}.
\tag{10}
\]

用 \(\alpha-z=d\xi,\ R_0-R=td\xi\omega\)，有
\[
\begin{aligned}
\alpha k_0-h k
&=\alpha^2(1-R_0)-h z+z^2R\\
&=d[k_0\xi-z(m+\xi R_0+t z\xi\omega)].
\end{aligned}
\]
再用 \(C=\beta(1/k_0-t)\)，可得
\[
\alpha(1-c)(1-tk)-C h k
=d[\alpha z+\beta\xi+(m-\alpha)tk-Ez(m+\xi R_0+t z\xi\omega)] .
\]
将这个等式代入式 (10)，展开 \(\xi=z-te_*\) 并合并，得到
\[
\begin{aligned}
\frac{h k f_0}{tdz}
={}&\left(j-\frac{\zeta}{z}\right)\frac{h k}{P}
-\frac m8-\frac{m-tk}{12(1+d)z}
+(m-\alpha)\frac{k}z\\
&+\frac{2-E}t+\frac{rz}\alpha
-\beta\frac{e_*}z(1-z R_0/k_0)-E z\xi\omega .
\end{aligned}
\tag{11}
\]
此处 \(r=(1-2\alpha)/t\)，与第 4 节相同。

### 5.2 二次式下界

定义下列函数，未写自变量时取 \(s=\alpha,\ y=E\)。
\[
\begin{aligned}
M(s)&=1-s-\tfrac18-\tfrac1{12s},\\
N(s)&=1-sj-(1-s)t/(12s),\\
D(s,y)&=y-(1-s)/s-N(s).
\end{aligned}
\]
写 \(b_*=ER_0=E-\beta/\alpha\)，则 \(D=b_*-N\)。因为 \(D\) 对 s 的偏导为 \(j+(1-t/12)/s^2>0\)，有 \(D>D(l,E_-)>0\)。最后一个符号由第 6 节的 \(\Pi_4=lD(l,E_-)\) 保证。

现将式 (11) 化为二次式的下界。令 \(K_*=k/z\)，则 \(e_*/z=K_*-m\)。用 \(P<1,\ h\ge\alpha,\ \zeta/z\le t/(12\alpha)<j\) 得首项至少
\(\alpha z K_*[j-t/(12\alpha)]\)。第三项用 \(m-tk>0\) 及 \((1+d)z\ge\alpha\)，末项用 \(\xi\le z,\omega\le1/6\)。合并时利用
\[
(m-\alpha)K_*-\beta(K_*-m)(1-zR_0/k_0)
=\beta m-z K_*+b_* z(K_*-m).
\]
于是
\[
\frac{h k f_0}{tdz}
\ge mM+z K_*D-b_*zm+\frac{2-E}t+\frac{rz}\alpha-\frac{E z^2}6.
\]
因为 \(D>0\)，可用 \(K_*=1-zR/h\ge1-z R_0/\alpha\)。代入右端，得到 \(F_0+F_1 z+F_2 z^2\)，其中
\[
F_0=M+(2-E)/t,\quad
F_1=-M-N+r/\alpha,\quad
F_2=b_*-E/6-(R_0/\alpha) D.
\]

### 5.3 在整个横坐标区间判号

上述二次式在 \(0\le z\le\alpha\) 的三个 Bernstein 系数是
\[
\begin{aligned}
T_0&=F_0,\\
T_1&=F_0+\tfrac12\alpha F_1
=(1-\alpha/2)M+(2-E)/t-\alpha N/2+r/2,\\
T_2&=F_0+\alpha F_1+\alpha^2 F_2\\
&=\beta M+\beta^2+r+(2-E)/t+\beta D/E-\alpha(\beta+\alpha/6)E .
\end{aligned}
\tag{12}
\]
最后一步用 \(\alpha(1-R_0)=\beta/E\)。以 \(y=z/\alpha\) 写原二次式，就是 \(T_0(1-y)^2+2T_1y(1-y)+T_2y^2\)。

记 \(b_u=1-u,\ r_u=(1-2u)/t=1/6-t^2/360\)。以下各式的严格正性见第 6 节，
\[
\begin{aligned}
\Pi_5&=u[M(u)-t/10],\\
\Pi_6&=u[(1-u/2)M(u)-t/10-uN(u)/2+r_u/2],\\
\Pi_7&=l u E_+
[b_u M(u)+b_u^2+r_u-t/10+b_u D(l,E_+)/E_+
-u(b_u+u/6)E_+].
\end{aligned}
\tag{13}
\]
由于 \(M(s)\) 在 \(s\ge1/3\) 上递减且 \(M(u)>0\)，而 \(sN(s)=s-s^2j-(1-s)t/12\) 在 \(s\le1/2\) 上递增，式 (3) 立即给 \(T_0>\Pi_5/u,\ T_1>\Pi_6/u\)。

对 \(T_2\)，固定 \(\alpha\) 后，其关于 E 的导数为
\[
-\frac1t+\frac{\beta(\beta/\alpha+N)}{E^2}-\alpha(\beta+\alpha/6)<0 ,
\]
因为 \(\beta/\alpha<2,\ N<1,\ \beta<2/3,\ E\ge2,\ t\le2\)。先将 E 替为 \(E_+\)，再用 \(D(\alpha,E_+)\ge D(l,E_+)>0\)，\(\beta\ge b_u\) 以及 \(\alpha(\beta+\alpha/6)=\alpha(1-5\alpha/6)\) 随 \(\alpha\) 递增，即得 \(T_2>\Pi_7/(l u E_+)\)。至此三个系数全正，\(f_0>0\)。

## 6. 七个正多项式的有理系数恒等式

对每一行的次数上界 n 写
\[
\Pi_i(t)=\sum_{j=0}^{n}b_j {n\choose j}(t/2)^j(1-t/2)^{n-j}.
\]
把 \(t=2y/(1+y)\) 代入并乘 \((1+y)^n\) 时，普通幂展开的 \(y^j\) 系数就是 \(b_j{n\choose j}\)。用式 (4)、(13) 和第 2.2、5.2 节的 \(\Pi_3,\Pi_4\) 逐项展开，结果如下。表中取最小值后才向下取整。

| i | n | 最小系数的 j | \(\lfloor10^6\min b_j\rfloor\) |
|---:|---:|---:|---:|
| 1 | 23 | 23 | 429 |
| 2 | 19 | 13 | 414 |
| 3 | 11 | 11 | 3577 |
| 4 | 7 | 7 | 10866 |
| 5 | 6 | 6 | 30524 |
| 6 | 10 | 10 | 15014 |
| 7 | 16 | 16 | 714 |

[全部 99 个有理系数](bernstein.json)可用 [Python 标准库脚本](bernstein.py) 重算。脚本在 \(y=1,\ldots,n+1\) 以有理数计算上述变换多项式，用前向差分恢复普通幂系数。另取 \(t/2=j/(2n+4),\ j=1,\ldots,n+1\) 直接代回 Bernstein 展开式，检查与原式逐项一致。两个点集不交，核对的两边都是次数至多 n 的多项式，故这些比较验证的是恒等式。正系数给整个闭区间的严格正性。

这完成了式 (8)，进而由式 (1) 及[前后缝界](../regularity/contact.md)得到 \(L'<1\)。所有试方向仅用于接触点的一阶比较。结论覆盖任意有限 K，无需假设某一种真实最优价组曾经过哪条试方向。
