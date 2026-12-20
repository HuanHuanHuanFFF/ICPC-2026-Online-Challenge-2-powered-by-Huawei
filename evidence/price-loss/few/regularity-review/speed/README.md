# 两类满质量横穿速率

保留实际前、后缝完整等误差条件时，归一化速度的最小值为 **2.77752557657553346942…**，三价唯一达到，见[实际价组的锐值](sharp.md)。本页证明仅保留前、后缝弹性条件时的八分之一速率，共用 981 个有理系数检验。

沿用[单缝接触的符号与判据](../contact.md)。在同样的 \(0<t\le2,\ 0<a<\rho<b<1,\ L^\infty(a,b)=t\) 上，保留前缝 \(0\le s<C\) 和后缝 \(B>B_0\) 两个弹性条件。由等误差方程确定的满质量辅助长度满足
\[
\boxed{\quad 1-(L^\infty)'>\frac{b-a}{8\rho}=\frac{td}{8} .\quad}
\]
这是对[锐速率定理](../../../phase-review/contact/README.md)的独立复核。常数最优性仍指该文只保留两个弹性条件的放宽域。本文用和[四元系数证明](../../../phase-review/contact/analytic/README.md)不同的接触曲线方向，在消去 \(\alpha\) 后分别对两个三元多项式判号。

## 1. 调整接触曲线上的方向

在[原单变量证明](../contact.md)第 3 节，把 \(d'=-d/8\) 改为
\[
\kappa=\frac18-\frac{t^2}{48},\qquad d'=-\kappa d,\qquad j=1-\kappa t.
\]
因为 \(\kappa\ge1/24>0\)，在原式 (6) 的导数中，末项变成
\(\kappa d(\xi-td\partial_d e_*)>0\)，故同一个下界 \(z'>-1/[12(1+d)]\) 仍成立。在式 (7) 中沿新方向取 \(X=-ta'/a,\ Y=-tb'/b\)，仍有 \(IX+HY=1\)。将 \(tz'\) 降至 \(-\zeta=-t/[12(1+d)]\)，得到试值
\[
 X_0=A+td(jz-\zeta)/P,\qquad Y_0=A-td(jm+\zeta)/Q .
\]
以下证明
\[
 f_0=(1+U)X_0-WY_0-C>\frac{Ctd}{8-td},\qquad
 g_0=X_0+B_0Y_0-C>\frac{Ctd}{8-td}.
\tag{1}
\]
这已足够。实际接触方向上的 f、g 分别严格大于试值，且由原式 (8) 两个正权重
\[
B_0 I-H,\qquad I W+H(1+U)
\]
的和恰为 \(S_0=I(B_0+W)+HU\)。同式的线性组合给
\[
B_0(1+U)+W-CS_0>S_0 Ctd/(8-td).
\]
即 \(C S_0/[B_0(1+U)+W]<1-td/8\)。[等误差速度式](../../regularity/contact.md)中的实际速度更小。先把 \(B_0\) 增至 B，导数符号由 \(-U[IW+H(1+U)]<0\) 给出。再把 \(C\) 降至 s，比值进一步降低。这里 \(IX+HY=1\) 只用于真实的辅助微分方向。

## 2. 后缝项的多项式

继续用原式 (3) 的 \(l<\alpha<u,\ E_-< E < E_+\)。记
\[
C_+=E_+-t(1-u),\quad r=(1-2\alpha)/t,\quad V=8-td.
\]
因此 \(0<C<C_+,\ r\le1/6\)。将原式 (9) 中 \(j=1-t/8\) 改为 \(j=1-\kappa t\)，得到
\[
\begin{aligned}
\mathcal G&=\frac{\alpha(1-h)Q}{Ctd}\left(g_0-\frac{Ctd}{8-td}\right)\\
&=\alpha(1-h)\left[\frac{j-\zeta td}{P C}-\frac{Q}{V}\right]
+\alpha d m^2-m(r-\beta\kappa)-\frac{\beta}{12(1+d)} .
\end{aligned}
\tag{2}
\]
因 \(\zeta/z\le t/(12\alpha)<j\)，有 \((j-\zeta td)/P\ge j\)。令 \(D=1+d\)。由 \(\alpha/D\le z\le\alpha\)，存在 \(q\in[0,1]\) 使 \(m=\beta+q\alpha d/D\)。记
\[
\begin{aligned}
m_-&=1-u+q l d/D,&m_+&=1-l+q u d/D,\\
h_-&=(1-u)(1-d)-q u d^2/D,&h_+&=(1-l)(1-d)-q l d^2/D .
\end{aligned}
\]
这两对分别是 m 和 \(1-h=\beta-dm\) 的下、上界。因为实际 \(1-h>0\)，首先将 \((j-\zeta td)/(P C)\) 降至 \(j/C_+\)，再使用各端点，得
\[
\mathcal G\ge
h_- l j/C_+-u h_+(1+tdm_+)/V
+l d m_-^2-m_+(1/6-(1-u)\kappa)
-(1-l)/(12D) .
\tag{3}
\]
这里 \(1/6-(1-u)\kappa>0\)。将右边乘 \(D^2 V C_+\)，即第一个多项式 \(\mathcal P_G(t,d,q)\)。

## 3. 单缝项的多项式

### 3.1 保留横坐标和价差的联系

令 \(K_*=k/z,\ b_*=E-\beta/\alpha,\ M=\beta-\kappa-1/(12\alpha)\)。在原式 (11) 中，\(-m/8\) 变为 \(-\kappa m\)，其余代数不动。保留 \(h/P\)，用 \((1+d)z\ge\alpha,\ m-tk>0\)，合并可得
\[
\begin{aligned}
\mathcal F&=\frac{hk}{tdz}\left(f_0-\frac{Ctd}{8-td}\right)\\
&\ge (2-E)/t +mM+rz/\alpha-b_* z m-E z\xi\omega\\
&\qquad +zK_*\left[\frac hP\left(j-\frac t{12\alpha}\right)+\frac t{12\alpha}-1+b_*\right]
-\frac C V(h-zR).
\end{aligned}
\tag{4}
\]
此处 \(K_*=1-zR/h>m\)，\(\xi\le z,\ \omega=(R_0-R)/(A-x)\ge0\)。故 \(b_*\) 在合并式中的总系数严格正。以下用
\[
b_-=E_-+1-1/l,\quad M_u=1-u-\kappa-1/(12u),\quad r_u=1/6-t^2/360.
\]
有 \(b_*\ge b_->0,\ M\ge M_u>0,\ r\ge r_u\)。\(M_u>0\) 也可用原式 (13) 的 \(\Pi_5\)。

对 \(R_0,\omega\) 使用
\[
\begin{aligned}
a_-&=t(1/2-t/12),\qquad a_+=t(1/2-t/16),\\
R_-&=1/2-tu/3-a_+^2/6,\qquad R_+=1/2-a_-/3,\\
R_-&\le R_0\le R_+,\qquad
0<\omega\le\Omega=1/6-a_-/12 .
\end{aligned}
\tag{5}
\]
事实上 \(a_-\le A\le a_+\)，原文的级数 \(1-R_0=1/2+A/3+A^2/8+\cdots\) 从二次项开始相邻比小于 \(1/4\)，故余项至多 \(A^2/6\)。又 \(\omega\le(1-A)B_2'(A)\)，展开后常数与一次项分别为 \(1/6,-A/12\)，后续系数全负。

### 3.2 换参数并消去 \(\alpha\)

用 \(n=\alpha/z-1\)。有 \(0\le n\le d<1\)，故可写 \(d=n+(1-n)y,\ y\in[0,1]\)。令
\[
N=1+n,\qquad H_-=l N+d(N-u),\qquad H_+=u N+d(N-l),\qquad P_+=N-tdl .
\]
于是 \(l/N\le z\le u/N,\ H_-\le hN\le H_+,\ PN\le P_+\)。式 (4) 方括号的下界是
\[
\Delta_-=\frac{H_-}{P_+}\left(j-\frac{t}{12l}\right)
+\frac{t}{12u}-1+b_->0.
\]
确实 \(H_-/P_+\ge l\) 且 \(j-t/(12l)>0\)。将 \(H_-/P_+\) 降为 l 后，所得比[原第 5.2 节](../contact.md)已证为正的 \(D(l,E_-)\) 还大，两者相差
\[
l\,t^3/48-\frac t{12}(1/l-1/u)>0,
\]
这里 \(u-l=t^3/7200,\ l,u>1/3\)。

现在
\[
K_*\ge 1-\frac{u R_+}{H_-}>0,\qquad
h-zR\le\frac{H_+-lR_-}N+\frac{tn u^2\Omega}{N^2}.
\]
前一式用 \(H_-\ge l>1/3\)，后一式用 \(R=R_0-t(\alpha-z)\omega=R_0-tn z\omega\) 以及 \(R_->0\)。又 \(z m\le u(N-u)/N^2\)，因为 \(z<1/2\) 且 \(z(1-z)\) 在此区间递增。

在式 (4) 中先合并两处 \(b_*\) 的贡献并将其替换为 \(b_-\)，再对该式逐项放缩，得到
\[
\begin{aligned}
\mathcal F\ge{}&-t/10 + M_u(N-u)/N+r_u/N-b_-u(N-u)/N^2-E_+(u/N)^2\Omega\\
&+\frac lN\left(1-\frac{uR_+}{H_-}\right)\Delta_-
-\frac{C_+}{V}\left(\frac{H_+-lR_-}{N}+\frac{tnu^2\Omega}{N^2}\right).
\end{aligned}
\tag{6}
\]
将式 (6) 右边乘 \(l u N^2 H_- P_+ V\)，就是第二个多项式 \(\mathcal P_F(t,n,y)\)。

## 4. 有理系数核验

将 t 换成 \(2T,\ 0\le T\le1\)。对式 (3)、(6) 的右边按所述正因子清分母。第一式中用 \(1+d\) 清去 q 所在项的分母，第二式中用 \(N,H_-,P_+\) 清去 n、y 所在项的分母。其余分母分别由 \(C_+,V\) 与 \(l,u,V\) 清除。按各变量在乘积中的次数直接相加得到下表的次数上界。直接展幂再变换也给出相同次数和系数摘要。

| 多项式 | 自变量 | 各变量次数 | 系数数目 | 零项 | 最小正系数 |
|---|---|---|---:|---:|---:|
| \(\mathcal P_G\) | \(T,d,q\) | \(14,4,2\) | 225 | 3 | \(1/84\) |
| \(\mathcal P_F\) | \(T,n,y\) | \(26,6,3\) | 756 | 1 | \(106587311/2582118000000\) |

[核验代码](verify.py)直接使用分式求有理值。对每个次数至多 a 的变量，按[单变量方法](../contact.md)在 \(i/(i+1),\ i=0,\ldots,a\) 做有限差分插值，恢复该变量的 Bernstein 系数。顺次处理三维即可得到全部系数。随后沿三维逐个在另一组点 \((2i+1)/(4a+4)\) 展开 Bernstein 基函数，再与分式直接代值逐一比较。两个点集不交，次数上界给出恒等式。

第一行的零系数恰为前两个下标同时为 0，第二行仅 \((0,0,0)\) 为零。其余系数严格正。因此在 \(T>0\) 的整个范围内，两多项式都严格正。式 (1) 及八分之一速度界成立。

## 5. 未变更方向的尝试与复现

若在本证明中保持 \(\kappa=1/8\)，则式 (6) 的放宽不足。取 \(t=2,\ n=7/10,\ y=0\)，相应多项式值为
\[
-\frac{11204236721050106963243}{47829690000000000000000}<0.
\]
这个参数点取 \(n=d>0\)，由接触方程 \(n=d(1-te_*/z)<d\) 可知它并非真实接触。因而该负值只排除了这条简化证法。[最初预言](PLAN.md)中旧方向配旧导数下界的更强命题，本文没有判定。原速度结论已经由新方向给出。

在本目录运行 **python -B verify.py** 重建[原始结果](values.json)。两份系数摘要按三下标字典序，以逗号分隔下标和最简分数，整数省略分母 1，每行 LF。[文件指纹](SHA256SUMS)按本目录相对路径和 LF 字节计算。
