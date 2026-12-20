# 满质量支的弹性不等式

沿用[总定理](theorem.md)记号。$0<s\le2,\ a=\rho(s)$，任意 $a<b<1$。满质量、长度不受限的损失记为 $J=J^\infty(a,b)$。有

$$
\boxed{\displaystyle
\frac{J-aJ_a-bJ_b}{J}>\frac{C(s)}{A(s)}.}
\tag{1}
$$

固定两价比，同步把两价按 $\rho(s)$ 缩放，$J/g(s)$ 随 $s$ 严格增加。两价趋于重合时式 (1) 取极限等号。对于末缝 $R(a)=1-a+a\log a$ 也有严格的 $(R-aR')/R>C(s)/A(s)$。

## 1　用两段实际长度改写

记最坏两端为 $(v,0),(1,L)$，其中 $v=e^{-L}$。交点横坐标 $x$，右侧长度 $y=L-x$，$r=e^{-y}$。由[交点极值](../transitions/three.md)，

$$
bx+ay=1-v,\quad
\theta=\frac{b(1-x)-v}{b-a}=\frac{r-v}{a-v}\in(0,1).
$$

尤其 $r<a$。又有 $1-ay=v+bx>a$。按总定理式 (5) 求偏导并代入，得到

$$
e^x J=1-ay-r=(b-v)(1-\theta),\qquad
e^x(J-aJ_a-bJ_b)=\theta(1-a).
\tag{2}
$$

固定 $a$，引入

$$
z=1-v/a,\qquad c=1-r/a,\qquad d=1/a-1-y,\qquad D=d/c .
$$

此处 $0<c<z<1,\ 0<d<1/a-1+\log a$。于是

$$
\theta=1-c/z,\qquad 1-ay-r=a(c+d),\qquad
\frac ba=1+D z,
$$

$$
x=\log\frac{1-c}{1-z},\qquad x(1+D z)=z+d .
\tag{3}
$$

最后一式只剩一个自由参数 $d$，因为
$c=1-e^{-1/a+1+d}/a$。对每个允许的 $d$，以 $z$ 为变量，末式左减右在 $z=c$ 处为负，在 $z\to1$ 时趋正无穷，导数为

$$
\frac{z(1+D)}{1-z}+Dx>0.
$$

故根唯一且随 $d$ 光滑，能一直延拓至 $d=0$。这一步无需预设原始价 $b$ 与 $d$ 间的单调性。

## 2　比值的严格变化

对 $d>0$，有 $x<z$。否则由 $x-z=D(c-xz)$ 得 $c\ge xz\ge z^2$，而 $c=1-(1-z)e^x<1-(1-z)(1+z)=z^2$，矛盾。

对式 (3) 沿 $d$ 求导，用 $c'=-(1-c)$ 及 $cD'=1+D(1-c)$，有

$$
-z'=\frac{z(D+xD')}{z(1+D)/(1-z)+D x}
<\frac{z(1-z)}c.
$$

最后一步交叉相乘后，余量正好是 $z-x+D(z-c)(1-x)>0$。因此

$$
\frac{d}{dd}\log\frac{\theta}{c+d}
=\frac{1-c+cz'/z}{z-c}-\frac c{c+d}
>1-\frac c{c+d}>0 .
$$

由式 (2)，所求左边为 $(1-a)\theta/[a(c+d)]$，因此严格大于 $d=0$ 的值。

当 $d=0$ 时，$y=1/a-1=s-A(s)$，式 (3) 给 $x=z=A(s)$。于是

$$
v=e^{-s}=a(1-A),\quad
\theta=(1-A)(e^A-1)/A,\quad
J=a q .
$$

代回式 (2)，比值化为

$$
\frac{(s-A)(1-A)(1-e^{-A})}{Aq}
=\frac{C(s)}{A(s)},
$$

等号使用 $s A'=(1-A)(s-A)$。这证明式 (1)。取 $d\uparrow 1/a-1+\log a$，有 $c\to0$ 且 $\theta<1$。由严格递增性，其上界
$(1-a)/(1-a+a\log a)$ 也严格大于初值。这正是末缝的比值。

## 3　后缀和一个更强的下界

从 $a=\rho(s)$ 起增加 $m$ 个价格，最优后缀损失记为 $R_m^*(a)$。所有后续价格都在 $(a,1)$，各缝分别使用 $J^\infty$ 和 $R$。令

$$
B_m(a)=-a(R_m^*)'(a)/R_m^*(a).
$$

则

$$
\boxed{\quad 1+B_m(a)>C(s)/A(s).\quad}
\tag{4}
$$

确实，按[正权重式](theorem.md)对所有等误差缝求导。由于内部价格偏导加权和为零，求 $a$ 方向微分时，可把各后续价格的微分改为与首价同步的相对变化。于是 $1+B_m$ 是各个式 (1) 左边及末缝同类量的正权重平均。后续缝较低一价写成 $\rho(r)$ 时有 $r\le s$，且 $C(r)/A(r)\ge C(s)/A(s)$。由此得到式 (4)，同时证明 $R_m^*(\rho(s))/g(s)$ 的对数导数严格正。

式 (1) 还直接推出初始预言。若 $0<u<1$ 固定，$b=\rho(us)$，则 $-s b'/b=A(us)<A(s)$。相对同步缩放，较高价格下降得更慢，且 $J_b>0$。所以 $J^\infty(\rho(s),\rho(us))/g(s)$ 同样严格递增。

以下增强供[满质量接触](contact.md)使用。若 $\rho(t)<b<1$，则

$$
\boxed{\displaystyle
1+B_m(b)>\frac{C(t)(1-\rho(t))}{A(t)(1-b)}.}
\tag{5}
$$

只需证明 $C(t)(1-\rho(t))/A(t)$ 递减。$C$ 递减见[锐归一化](../transitions/all-k.md)。令

$$
\alpha=A(t)/t,\qquad
v_*=-\alpha'=1/t^2-1/(2\sinh(t/2))^2.
$$

$v_*$ 从 $1/12$ 严格递减。求导化为 $(\sinh u/u)^3>\cosh u,\ u=t/2$。取对数求导后等价于 $u(3+2\sinh^2 u)>3\sinh u\cosh u$，两侧之差的导数为 $4\sinh u(u\cosh u-\sinh u)>0$。

因为 $(1-\rho)/A=\rho(1-\alpha)/\alpha$，其对数导数是

$$
-\alpha+\frac{v_*}{\alpha(1-\alpha)}<0 .
$$

对最后的符号，在 $[0,1.5]$ 以 $\alpha(1.5)^2(1-\alpha(1.5))>1/12$ 判断。在 $[1.5,2]$ 用 $\alpha(2)^2(1-\alpha(2))>v_*(1.5)$。两个严格不等式均由[有理算术](left.py)核对。令 $b=\rho(r)$，则 $r<t$，式 (4) 立即给式 (5)。
