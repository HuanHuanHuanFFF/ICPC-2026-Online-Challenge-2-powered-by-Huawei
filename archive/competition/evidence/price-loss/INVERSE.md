# 从遗漏量倒推真冠军的三笔读数

[主界](../../knowledge/price-loss.md)来自二维投影，只看总罚项。如果允许权重在费用、风险之间任意转动，近取等还能迫使它们以几乎唯一的比例出现。下文只在同图给定合法词中比较，也可直接取全部合法排列。允许任意多的正价赢家，含全部并列。

记 $P$ 为真实原分最高值，$V$ 为所有严格正价赢家中的最佳原分。若 $P-V>8.213927$，则任一真冠军满足

$$
\boxed{\begin{aligned}
171.418&\le R_*\le171.515,\\
1.860\cdot10^{-6}&<C_*/B-R_*/499<1.997\cdot10^{-6}.
\end{aligned}}
$$

任务数必为 500。风险只有 **98** 种可能的毫单位值。给定基础质量 $Q$ 和其中一个风险值，增益 $G_*$ 至多剩 **3 个**千分格。令

$$
r=R_*/499,\qquad \rho=10120013/3408509470013,\qquad
\widehat G=(Q+49900)\big[r+(1-r)e^{-1.998+\rho}\big]-Q .
$$

更具体地，$-0.001513<G_*-\widehat G<0.001348$。这是一条接近极限时的必要条件。只看**固定**费险比的价格集合不够支持这里的逆推，关键是下面的逐坐标占优。

[无锚尾段原图](TAIL.md)的冠军风险 171.468，实测两项比例差为 $1.97531525677\cdot10^{-6}$。代入风险和 $Q$ 得 $\widehat G=17155.53879398\ldots$，精确增益是 17155.539。原图证明独立于本推论，例子只用于核对刻度。

## 1. 把所有支持者的松弛量同时记账

写 $c=C/B,\ e=0.002R,\ \beta=0.998,\ h=(Q+G)/U,\ U=Q+49900$，原分为 $100h e^{-(c+e)}$。指数中的 $e$ 用作常数时以下写 $\exp$ 区别。主界已排除 $n<500$。主界式 (1) 用 $d\le49900/U,t\le1.998$ 还给 $U<57729$。

由三项分别定价，存在正价赢家的凸组合，在 $h,-c,-e$ 三个坐标均不劣于真冠军。具体取全体点的凸包中逐坐标不劣于冠军、三项和最高的一点。它是帕累托极大点。从它出发的有限生成方向锥与非负单位单纯形不交，故被某个严格正法向量支持。分解只能使用同一支持面里的赢家。完整分离论证亦见[分块证书](independent/README.md)。以下 $\mathbb E$ 只代表这一组合的权重，不是概率模型假设。

令 $u,z$ 为所有词的最小、最大 $c$，$\nu=V/100$，定义

$$
\begin{aligned}
s&=\min(\beta+z-u,-\log\nu-u),\\
\eta&=\nu\exp(u),\qquad \kappa=\eta\exp(s),\\
x_i&=c_i+e_i-u,\qquad s\theta_i=\min(x_i,s),\qquad
\mu_i=x_i-s\theta_i,\qquad w=\mathbb E\theta_i .
\end{aligned}
$$

显然 $\eta\le1$，$0<\kappa\le1$，$h_i\le \eta\exp(s\theta_i)$。$s=0$ 时 $P\le V$，故下文 $s>0$。令

$$
\begin{aligned}
\delta&= c_*+e_* -u-sw
       = (c_*-\mathbb E c_i)+(e_*-\mathbb E e_i)+\mathbb E\mu_i,\\
S&= \mathbb E[\eta\exp(s\theta_i)-h_i]+\mathbb E h_i-h_*,\\
J&= \mathbb E[1+\theta_i(\exp(s)-1)-\exp(s\theta_i)].
\end{aligned}
$$

右边各项非负。记 $f(s,w)=(w+(1-w)\exp(-s))\exp(-ws)-\exp(-s)$，沿用主界 $g(s)=\max_w f(s,w)$。把三个等式代回原分，得**精确恒等式**

$$
\begin{aligned}
100\exp(-u)g(s)-(P-V)
={}&100\exp(-u)\big[g(s)-f(s,w)+(1-\kappa)f(s,w)\big]\\
&+100\exp(-u-sw)(\eta J+S)+P(\exp(\delta)-1).
\end{aligned} \tag{1}
$$

所有项都非负，因 $f(s,w)\ge0$ 也可由指数函数的弦得到。特别地 $P-V\le100\exp(-u)\kappa g(s)$。总亏量接近极限会同时压缩价格端点偏离、混合弦的弯曲、风险费用的独立余量和原始增益的余量。不能把这些误差各按全额再相加。

## 2. 给余量标价

令 $t_0=1.998-\rho$，$H=1.998-u-s$，$b=u-\rho(1-H)$。因 $H\ge1-z$ 且 $u\ge\rho z$，有 $H,b\ge0$。于是 $s=t_0-(1-\rho)H-b$。取 $\epsilon=0.000000409495$，它严格大于主界与 8.213927 之差。

由主界的单调性得 $z>1-0.00000026$。否则右边用更小的 $u=\rho z$、更大的 $s=\beta+(1-\rho)z$ 仍不足。再得 $u\ge\rho(1-0.00000026)$，代入 $s=1.99799677$ 仍不足，故

$$
1.99799677<s\le t_0,\qquad u<0.00000323.
$$

在这个窄区间上，$g'(s)>0.0159854$，可用
$g'(s)=\exp(-s-a_s)(\exp(a_s)-1-w_s^2(\exp(s)-1))$ 直接向外包围，$a_s=sw_s$。从 $(H,b)=(0,0)$ 沿线段走到实际参数，$100\exp(-u)g(s)$ 对 $H,b$ 两个偏导分别小于 $-1.59,-9.80$。

为定 $w$，令 $v=s(w-w_s)$。有

$$
g(s)-f(s,w)=\frac{1-\exp(-s)}s\exp(-a_s)
[1-(1+v)\exp(-v)].
$$

中括号在两侧各自随距零的距离变大，且至少为 $\exp(-\max(v,0))v^2/2$。外系数乘 $100\exp(-u)$ 大于 21.77。故 $|v|<0.0001941$，从而 $0.343523<w<0.343718$。又由 (1) 得 $\kappa>8.213927/(8.213927+\epsilon)$，所以 $0.135<\eta<0.136$、$P>21$。对 (1) 做保守下界得到

$$
\boxed{9.80b+1.59H+8.21(1-\kappa)+6.76J+50S+21\delta <\epsilon.} \tag{2}
$$

这里 $100\exp(-u)f(s,w)\ge P-V$，故 $1-\kappa$ 前可取 8.21。区间数值和后文系数均由[纯有理复核](inverse.py)检查。

## 3. 分开费用和风险

令 $m_i=\min(\theta_i,1-\theta_i)$。弦差作为 $\theta$ 的凹函数在两端为零，在中点是 $(\exp(s/2)-1)^2/2$。从左右两条半弦得 $m=\mathbb E m_i\le0.341J$。由 $u\le c_i\le1,\ 0\le e_i\le\beta$ 和 $c_i+e_i=u+s\theta_i+\mu_i$，逐项有

$$
\begin{aligned}
-H\theta_i-m_i
 &\le c_i-u-(1-u)\theta_i \le m_i+\mu_i,\\
-1.30m_i &\le e_i-\beta\theta_i \le m_i+\mu_i.
\end{aligned}
$$

例如成本的上侧余量至多是 $(1-u)(1-\theta_i)$ 和 $(\beta-H)\theta_i+\mu_i$ 的较小者。下侧亏量至多是 $(1-u)\theta_i$ 和 $\beta(1-\theta_i)+H\theta_i$ 的较小者。风险上侧同理。风险下侧的系数利用题面格点。若亏量为正则 $e_i\le\beta-0.000002$，所以 $H+s(1-\theta_i)\ge0.000002$。由 (2) 得 $H<0.000000258$，进而 $H\theta_i<0.30(1-\theta_i)$。风险亏量至多是 $\beta\theta_i$ 和 $(1-u)(1-\theta_i)+H\theta_i$ 的较小者，所求成立。

对每式取凸组合后，上侧的 $\mathbb E\mu_i$ 加对应的单项超额至多为 $\delta$。下侧无须付出额外误差。于是

$$
 -1.30m/\beta\le r-w\le (m+\delta)/\beta.
$$

结合 (2) 和 $w$ 的范围，再用 $R_*$ 的千分格，得到第一条结论。又有

$$
\begin{aligned}
c_*-r &\ge (1-w)\rho-[w+(1-w)\rho]H-(1+1/\beta)m-\delta/\beta,\\
c_*-r &\le (1-w)\rho+(1-w)b+(1+1.30/\beta)m+\delta.
\end{aligned}
$$

下界误差各项除以 (2) 的相应系数、取最大者，得不足 $0.21618\epsilon$。上界同理不足 $0.11616\epsilon$。代入 $w$ 范围得到第二条结论。

## 4. 增益还剩几个格点

设 $\ell=\exp(-t_0)$。由定义精确有

$$
h_* - [r+(1-r)\ell]
=(1-w)(\exp(-s)-\ell)
-(1-\kappa)[w+(1-w)\exp(-s)]
-(1-\ell)(r-w)-\eta J-S .
$$

正偏差至多
$0.136(1-w)(H+b)+(0.867\cdot1.30\cdot0.341-0.135)J$。
负偏差的大小至多
$0.434(1-\kappa)+0.867\delta+(0.867\cdot0.341+0.136)J+S$。
分别与 (2) 对比，小于 $0.057\epsilon$ 和 $0.064\epsilon$。乘 $U<57729$ 得到开头的区间。区间总宽小于 $0.002861$，至多放下三个千分格。

证明使用几何分离、凹性与定值有理包围，未用采样作全称推断。[数值证书](inverse.json)由仓库根目录执行以下命令复核。

~~~text
python -B evidence/price-loss/inverse.py
~~~
