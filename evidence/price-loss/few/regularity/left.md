# 满跨度支的价格比和所需高度

沿用[总定理](theorem.md)中的 $P_t,H_t,Q_t,A,\rho,q,C$。以下忽略质量上限，写

$$
S_1=\ell,\qquad
S_{i+1}=\max_x\frac{S_i P_t(x)}{S_i+H_t(x)},\qquad
z_i=\frac{S_{i+1}}{S_i}.
$$

给定 $0<z<1$，令 $x=tu(t,z)$ 最大化 $P_t(x)-zH_t(x)$。记 $U$ 为 $P_t$ 本身的唯一最大点，满足 $(1-U)e^{t-U}=1$。已知 $A<x<U<t/2$，$A$ 是 $Q_t$ 的唯一最大点。

目标是证明 $z_i$ 严格递增于跨度，且当 $i\ge2$，

$$
\boxed{\quad
\frac d{dt}\big[z_i+(1-z_i)u(t,z_i)\big]>0.\quad}
\tag{1}
$$

## 1　递推中的对数导数

以下把 $P_t(tu),H_t(tu),Q_t(tu)$ 分别简写作 $P,H,Q$。固定 $u$ 时它们对 $t$ 的对数弹性 $t\partial_t\log$ 分别记为 $a_P,a_H,a_Q$。令 $B(v)=(e^v-1)/v,\ D(v)=v/(1-e^{-v})$。直接得到

$$
\begin{aligned}
a_P&=1+D(t-x)-D(t),\\
a_H&=1+A(t)-A(x)-t,\\
a_Q&=\frac{B(t)(t-x)}{B(t)-B(x)}-(t-A(t)).
\end{aligned}
$$

固定 $t$，$a_P,a_Q$ 都随 $x$ 严降。后一项用 $B$ 的严格凸性及割线斜率即可。$P/H=B(t-x)D(x)$ 在固定 $u$ 时随 $t$ 严增且严格凸。这里 $D$ 递增，二阶导数的符号由 $(v-2)e^v+v+2>0$ 给出。于是

$$
a_H<a_P<a_Q,\qquad a_Q-a_H=t\partial_t\log(P/H-1)>1,
$$

最后一步用 $P/H-1$ 在 $t=0$ 处为零。固定 $t$ 后 $H/P$ 随 $x$ 严增，因为其对数导数为 $1-A(x)/x-A(t-x)/(t-x)>0$。

横坐标驻点满足

$$
x-A=\frac{1-z}{e^t-1}(1+t-x-e^x).
\tag{2}
$$

右边括号严格正，故 $x$ 随 $z$ 严降。令 $N(z)$ 为 $\max_x(P-zH)$ 对 $t$ 的对数弹性，$z$ 固定。它是 $a_P,a_Q$ 按 $(1-z)P,zQ$ 加权的平均。$z$ 增大时两个量都增大，且 $Q/P$ 增大，权重进一步移向较大项。因此 $N(z)$ 严增。

记 $s_i=t S_i'/S_i$。对 $S_{i+1}=z_i S_i=\max(P-z_i H)$ 求导，得到

$$
s_{i+1}=s_i+\frac{P-z_i H}{P}\big(N(z_i)-s_i\big).
$$

起步 $s_1=\max(0,1-t)<a_P$，因为 $x<\min(t,1)$，且 $D'<1$。又 $S_i$ 随序号 $i$ 严降，所以 $z_i$ 随序号严格增加，$N(z_i)$ 也严格增加。由此归纳

$$
s_i<s_{i+1}<N(z_i)<a_Q\le C,\qquad
t z_i'/z_i=s_{i+1}-s_i>0 .
\tag{3}
$$

其中 $a_Q\le C$ 用到 $x\ge A$。特别是 $s_i<C$。

## 2　横坐标移动的界

由式 (2) 隐式求导，固定 $t$ 时

$$
u_z<0,\qquad
(1-z)|u_z|\le (x-A)/t,\qquad
1-u+(1-z)u_z\ge1-2U/t+A/t>0 .
\tag{4}
$$

再固定 $z$。写 $\alpha=A/t,E=e^t,\beta=(1-z)/(E-1)$。把式 (2) 除以 $t$ 得 $u-\alpha=\beta[1-u-uB(x)]$，从而

$$
-\partial_t u=\frac{-\alpha'+(u-\alpha)E/(E-1)+\beta u^2 B'(x)}
{1+\beta(1+e^x)} .
$$

由[高支证明末段](right.md)，$-\alpha'\le1/12$。又 $B'(x)=\int_0^1 v e^{vx}\,dv\le1/6+e^x/3$，这是指数函数的弦上界。因 $u<1/2$，有

$$
-t\partial_t u\le t/12+\frac{U-A}{1-e^{-t}}.
\tag{5}
$$

## 3　价格比上升足以抵消横坐标下降

固定 $i\ge2$，以下 $z=z_i$，$u=u(t,z_i)$。先证 $s_i>a_H$。第一步的权重 $z_1 H/P=H/(\ell+H)<1/3$，因为 $H\le t^2/(4(e^t-1))<\ell/2$。在 $t\le1$ 时后式用 $\rho(t)>1/2$，在 $1\le t\le2$ 时用

$$
\frac{e^t-1}{t^2}
\ \ge\ \frac1t+\frac12+\frac t6+\frac{t^2}{24}+\frac{t^3}{120}
\ \ge\ \sqrt{2/3}+\frac12+\frac1{24}+\frac1{120}
\ >\ e/2 .
$$

故 $s_2>a_P(U)-t/3$，其中 $a_P(U)$ 指在 $x=U$ 取值。确实，$N(z_1)\ge a_P(U)$，而 $a_P(U)-s_1\le t$。任意最优横坐标又有

$$
a_P(U)-a_H(x)
\ge (t-U)-A(t-U)+A(A(t))
> t/4+t/10>t/3 .
$$

这里用 $A(v)\ge v/(2+v)$，故 $A(A(t))\ge t/(4+3t)\ge t/10$。结合式 (3) 即证 $a_H<s_i<a_Q$。

在最优横坐标 $1-z=(S_i-Q)/(S_i+H)$，右边对横坐标的偏导为零。沿 $t$ 求导，

$$
\begin{aligned}
\frac{t z'}{1-z}
&=\frac Q{S_i-Q}(a_Q-s_i)+\frac H{S_i+H}(s_i-a_H)\\
&\ge R(a_Q-a_H),\qquad
R=\min\left(\frac Q{c-Q},\frac H{c+H}\right),\quad c=P_t(U).
\end{aligned}
$$

这里 $S_i\le c$ 对所有 $i\ge2$ 成立。由式 (4)、(5)，只需证明

$$
R(a_Q-a_H)(1-2U/t+A/t)
>t/12+(U-A)/(1-e^{-t}).
\tag{6}
$$

确实，将式 (1) 的左边乘 $t/(1-z)$ 就得到 $(t z'/(1-z))(1-u+(1-z)u_z)+t\partial_t u$。

## 4　核对式 (6) 的全部跨度

总有 $Q\ge Q_t(t/2)=\frac t2 e^{-t/2}\tanh(t/4)$。$H\ge H_t(A)$，因为 $H$ 从 $A$ 到 $U$ 递增，这由式 (2) 取 $z=0$ 可知。

若 $t\le1/2$，有 $c\le t/4$，$Q/(c-Q)\ge4Q/t>.36t$，因为 $e^{-1/4}>.75$ 和 $\tanh(t/4)>.24t$。由 $-\alpha'\le1/12$ 得 $\alpha\ge1/2-t/12\ge11/24$。从而

$$
H_t(A)/t=\alpha(1-\alpha)\rho(A)/B(t)
\ \ge\ (11/24)(1/2)e^{-t}>.137 .
$$

于是 $R>.35t$。式 (6) 左边大于 $.35t\cdot11/24$。另有 $U\le t/2-t^2/16$。设 $y=t/2-t^2/16$，将 $t=U-\log(1-U)$ 与 $2y+y^2/2+y^3/3\ge t$ 比较即可，最后一步用 $(15/16)^3/24>1/32$。所以 $U-A\le t^2/48$，式 (6) 右边小于 $.11 t$。

若 $1/2\le t\le2$，将闭区间等分成 32 段。对每段 $[l,r]$ 按如下方式形成式 (6) 的严格下界。

* $c\le c(r)$，$Q\ge l e^{-r/2}\tanh(l/4)/2$，$H\ge h=(l-A(l))(1-e^{-A(l)})/(e^r-1)$。
* $a_Q-a_H=(a_P-a_H)/(1-H/P)$，其下界取 $1$ 与
  $[(l-U_l)-A(l-U_l)+A(A(l))]/[1-h/c(r)]$ 的较大者。
* $1-2U/t+A/t\ge1-2U_l/l+A(r)/r$。式 (6) 右边取上界 $r/12+(U_r-A(l))/(1-e^{-l})$。

这里 $A,U,t-U,t-A,c$ 随 $t$ 递增，$U/t,A/t$ 递减，均由各自定义直接得到。[向外取整核验](left.py)得到 32 段的[最小余量](left.json)大于 $.0209372$。这完成式 (1) 的证明。
