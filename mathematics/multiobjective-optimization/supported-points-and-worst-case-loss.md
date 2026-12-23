# 正线性标量化会遗漏多少最优值？ / Supported points and the worst loss of scalarization

For the normalized, bounded ordering model described below, all strictly positive linear prices can miss the nonlinear optimum by 8.213927409252… raw units even when all ties are retained. The figure is specific to the model and its units, not a universal Pareto gap.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/knowledge/price-loss.md) · [证据所在目录 / artifacts](../../archive/competition/knowledge/)

把[题面](https://codeforces.com/contest/2291/problem/A)允许的同一张图上的任意非空合法答卷集固定下来。可以是原图的**全部**合法排列。每种严格正价 $aG-bC-cR$ 下，第一名连同并列者全部保留，三权允许独立变化。再用真实原分比较保留集，最高分记 $V$。整个集合的最高分记 $P$。这一定义给价格法一切有利条件，包括无限精细的价格和完全准确的线性比较。

**在原题全部合法排列上，最大可能的原分损失为**

$$
\begin{aligned}
\max(P-V)&={\cal D}\\
 &=100\left[\frac{24224741}{55994284}
 \exp\!\left(-\frac{1171086248851}{3408073460267}-\frac{171466}{500000}\right)
 -\exp(-1.998)\right]\\
 &=8.21392740925238021186\ldots
\end{aligned}
$$

[上界与取等条件](../../archive/competition/evidence/price-loss/chords/rigidity/upper.md)也覆盖同图任意非空子集。[500 任务取等图](../../archive/competition/evidence/price-loss/chords/rigidity/attain.md)上冠军原分为 21.774549874671…，可见最佳为 13.560622465418…，三份价格赢家都错过唯一冠军。[独立复核](../../archive/competition/evidence/price-loss/extreme-audit/equality/README.md)重算了费用格与原生读数。数字均指**单张图未舍入的原分**，不能和多测点线上回执相加。

只允许恰两份价格赢家时，[精确最大值](../../archive/competition/evidence/price-loss/transfer/two-support/README.md)降至 8.21392740925013062355…，差仅约 $2.25\cdot10^{-12}$。第三份赢家的作用是堵上一个让真冠军获得线性支持的价格方向。下文先给不需毫格联立的解析上界及早期逼近构造。

主思路是把两个彼此独立的量分开。一是价格赢者之间允许有多长的空白，二是原题的整数费用、邻接和位置窗允许这段空白多接近最坏的连续弦。后者要求把几乎全免费的答卷和同时吃满质量、风险、费用的另一份答卷放在同一张图上，还要控制**每一个**混合词。

## 1. 用相邻支持点测量空白

令 $U=Q+100(n-1)$，$h=(Q+G)/U$，$T=C/B+0.002R$，原分为 $100h e^{-T}$。$U=0$ 只可能单任务，遗漏量为零。$U>0$ 时 $0\le h\le1$。先只看形如 $\lambda h-T,\ \lambda>0$ 的价格，费用风险比固定且严格正。

在 $(h,T)$ 平面，从最小罚项中质量最高的一点，沿下凸边界走到最大质量中罚项最低的一点。该段中所有点均被某种上述价格支持，首尾也可取有限正价。若 $P>V$，真冠军必在一对相邻支持点的质量之间，而且罚项**严格**高于连线。否则被支配、被支持，或违反下凸性。取这对点为

$$
(h_0,u),\quad (h_1,u+t),\qquad t>0,\quad h_*=(1-w)h_0+w h_1 .
$$

相邻时把共线的实际支持点也逐一计入，不跨过任何一行。$w\in(0,1)$。用连线罚项抬高冠军，用这两端的真实最好分压低 $V$，得

$$
\frac{P-V}{100e^{-u}}<
((1-w)h_0+w h_1)e^{-wt}-\max(h_0,h_1 e^{-t}).
$$

对固定 $h_1$，右边在 $h_0=h_1e^{-t}$ 最大。左右的斜率分别为 $(1-w)e^{-wt}$ 和 $(1-w)e^{-wt}-1$。若另知 $h_1-h_0\le d$，最优 $h_1$ 是 $\min(1,d/(1-e^{-t}))$。再增大 $h_1$ 就必须使 $h_0\ge h_1-d$，沿该边界的斜率为 $e^{-wt}-1<0$。记

$$
\begin{aligned}
w_t &=1/t-1/(e^t-1),\qquad a_t=t w_t,\\
g(t)&=\frac{1-e^{-t}}t e^{-a_t}-e^{-t},\qquad
k(t)=\frac{g(t)}{1-e^{-t}}.
\end{aligned}
$$

微分单变量 $[w+(1-w)e^{-t}]e^{-wt}-e^{-t}$，唯一最大点为 $w_t$。得到

$$
\boxed{P-V<100e^{-u}\min(g(t),d\,k(t)).}\tag{1}
$$

取 $d=1$ 就无需额外条件。两端恰好打平，$h_1$ 如上，中点在 $w_t$，把它的罚项从弦上往上移任意小的正量，可在三行连续表中逼近。可以把中点的费用和风险都设为严格高于凸组合，两端外无任何严格正价支持者。在只限制 $h\in[0,1]$、端点跨度、质量差的连续模型中，界因此是锐的。

若只要相对界，直接用 $h_0\le Ve^u/100$、$h_1\le Ve^{u+t}/100$ 得

$$
P/V\le \max_w(1-w+we^t)e^{-wt}=1+e^t g(t).
$$

这就是两值的 Specht 比，相关经典均值不等式见 [Tominaga, Constants of Reverse Hölder’s Inequality](https://www.kurims.kyoto-u.ac.jp/~kyodo/kokyuroku/contents/pdf/1570-15.pdf)。均值不等式本身是旧结论。本节用到原题特有的 $h\le1$ 和绝对原分，后两节另用物理费比和整数窗。

### 单调性与相同邻接带来的强化

在 $0<t\le2$ 上，$k,g$ 都严格递增。写 $H=(t/(2\sinh(t/2)))^2$，则 $w_t'=(H-1)/t^2<0$，所以 $1/3<w_2\le w_t<1/2$。直接求导，

$$
t^2 k'(t) = H(1-e^{-a_t})-a_t e^{-a_t}.
$$

因为 $a_t>t/3$，

$$
\frac{e^{a_t}-1}{a_t}>1+\frac{t}{6}+\frac{t^2}{54}
>\frac{2(\cosh t-1)}{t^2}=H^{-1}.
$$

末个比较用右边级数的上界 $1+t^2/12+t^4/330$，从 $t^4/360$ 起后项比至多 $4/56$。所以 $k'>0$，且 $g'/g>1/(e^t-1)$。

若这两个支持端点各有 $j$ 条不共同的真实有向邻接，便可取 $d=100j/U$，$t\le |C_1-C_0|/B+0.002j$。恒费全域只能损失不到 **4.816916377300** 分。对小跨度 $g(t)\sim t^2/8,\ k(t)\sim t/8$，更局部的支持弦给出二阶小量。这里比较的必须是夹住被遗漏真冠军的两行，不是随便找到两份相近答卷。

## 2. 整数费用初值排除了部分连续极端

对同图任意两份答卷，忽略窗口、先后和预算，只会使可取的最小费比更小。原题的普适锐界为

$$
\frac{C_{\rm low}}{C_{\rm high}}\ \ge\ \rho
=\frac{10120013}{3408509470013}=0.00000296904353326071\ldots
$$

**证明。** 两个词中较小费用除较大费用。共同固定项越小，比例越小，所以可令 $L_0=q_i=1$。对固定的有序词对，取第一份除第二份，任一 $O_i$ 或 $p_i$ 单独变化时是正分母线性分式函数。把坐标逐个推到使比例不增的盒端点。若初始比例小于 1，分子一直更小。之后还可重新挑两个极端顺序。由交换相邻项，某对贡献的最小值是 $\min(O_i p_j,O_j p_i)$，同时取到全部最小值只需按 $O_i/p_i$ 升序。反序得到最大值。

记 $H=10000,F=50000$。有 $h$ 份输出 $F$，其余零输出。所有零输出项可统一给价 $H$。确实，此时增一份零输出项的价一单位，最小费增加 1，费差增加 $hF$，而费差除以最小费原本小于 $hF$，因为费差最多为 $hF\sum p_i$ 且最小费大于 $\sum p_i$。同理可补零输出高价任务到 500 份。$h=0$ 的比为 1，已排除。设满输出中有 $c$ 份高价。逐对求和得

$$
\begin{aligned}
L&=(500-h)H+h+(H-1)c
+F\left[\frac{h(h+1)}2+(H-1)\frac{c(c-1)}2\right],\\
D&=F[(500-h)Hh+(H-1)c(h-c)].
\end{aligned}
$$

不必遍历参数。令 $L_*,D_*$ 取 $(h,c)=(14,1)$ 的值，$A(h,c)=LD_*-DL_*$。对 $c\ge1$，

$$
A(h,c+1)-A(h,c)=(H-1)[(1+Fc)D_*-F(h-2c-1)L_*]>0 .
$$

括号内用 $c\ge1,h\le500$ 下界为 $170175375674350000$。固定 $c=0,1$ 时关于 $h$ 都是严格凸二次式，在 $h=13,14,15$ 的交叉差依次为

| $c$ | 13 | 14 | 15 |
|---:|---:|---:|---:|
| 0 | 73207035991550000 | 31691921490900000 | 170721787490250000 |
| 1 | 46574615000000000 | 0 | 133970365500000000 |

故 $A\ge0$，规约后的参数表唯一取等为 $(14,1)$。取全窗、空先后、预算 $L_*+D_*$ 即能同时实现这两个顺序。[独立算术复核](../../archive/competition/evidence/price-loss/bounds.py)又将 125750 个整数对按三类连续段重算两遍绝对费。

现在设第 1 节中**高罚项**端的 $C_1/B=z$。即使高罚项端的费用本身更低，仍有 $u\ge\rho z$，$t\le0.998+(1-\rho)z$。由 (1) 得

$$
P-V<100 e^{-\rho z}g(0.998+(1-\rho)z).
$$

其对数导数大于 $(1-\rho)/(e^t-1)-\rho>0$，此处 $t$ 取右式中的跨度上限。代 $z=1$ 得 **8.213927409494498371**。只用 $0\le T\le1.998$ 会得到 8.21395654316804。原题预算不允许费比为零，使用三项固定费用对最终小数有实际影响。

### 接近取等时，两个端点必须长什么样

- $n\le499$，或两端共用哪怕一条真实弧，风险跨度少 1，上界降至 **8.210724296906**。
- 缺千分之一风险也已使上界降至 **8.213924212413**。因此若丢分超过 8.213927，这对端点一定有 500 项、低端每边风险为 0、高端每边风险为 1。它们没有共同邻接。
- $C_1/B\le0.99999$ 时上界为 **8.213911424257**。此外 (1) 之前的固定 $h_1$ 界给 $P-V\le8.213927409495\,h_1$。丢分超过 8.213927 要求总增益缺口 $49900-G_1<0.005$，用到了 $U\le99900$。

这些条件解释了构造中为什么要把所有高边均匀涂满、同时消除两端共同弧。不能只把两端费比做小。

## 3. 为什么可以逼近这个数

[无锚尾段的证明](../../archive/competition/evidence/price-loss/TAIL.md)给出唯一真冠军、任意正价支持及其量化复核。固定奇位锚点使高边在大部分位置上只能由正确身份收取。困难在最后 14 席。一直保留固定锚点，会让廉价端的输出跨过很多锚点，多付必不可少的费用。撤掉又会在连续位置放出新的高收益弧。

解决办法是在高端把最后一批接收者的早、晚名次交错。每条被提前拼起来的高边，两端原来可出现的最早时间加起来都足够早。这样两端的位移之和必大，恰能支付这条边需要承担的费用。全局计数时每个接收者最多承担两次。用这个局部不等式，就可以在不保留锚点的 14 席上一次性控制所有局部调序。

第一张图的唯一真冠军得 21.77454947714726，最佳可见词得 13.56062246541897，差为 8.21392701172829。[独立证明](../../archive/competition/evidence/price-loss/tail-check/README.md)进一步定出唯一亚军。[两端都撤锚](../../archive/competition/evidence/price-loss/chords/physical/README.md)后，一部分收益放回廉价端，使少量输出任务挤进末段无法白拿高边。最后把一份输出任务单独提早，按被它推迟的各个接收任务分摊收益，即得到[阶梯图](../../archive/competition/evidence/price-loss/chords/physical/staircase.md)，它给出早期下界 8.21392740923621。

### 能从丢分量反推出哪些读数

[三账余量恒等式](../../archive/competition/evidence/price-loss/INVERSE.md)把所有正价赢家的凸组合误差分成几项非负量。[两个倾斜平面及定值证书](../../archive/competition/evidence/price-loss/inverse-check/README.md)把原来 98 个可能风险格压到 97 个。若 $P-V>8.213927$，每个真冠军都满足

$$
171.419\le R\le171.515,\qquad
1.86065735\cdot10^{-6}<C/B-R/499<1.99029721\cdot10^{-6}.
$$

给定 $Q,R$ 后，增益最多只剩 **三个**千分格。97 个风险值逐个可达、三格不能改为两格的见证均为[给定子菜单](../../archive/competition/evidence/price-loss/inverse-check/MENUS.md)，未将这两种取等外推到全部合法排列。

## 4. 冠军的种类和落后的分数是两件事

仅两份正价支持者时，沿统一 $Q_i=j/1000$ 变动，曾获严格第一的内点数 $M$ 满足

$$
M\le \left\lceil\min(99800,99800/t)\right\rceil.
$$

这是[已有切线证明](../../archive/competition/evidence/cut-law/transfer/THEOREM.md)中开区间再和 $Q\ge0$ 相交。具体地，若 $\Delta G=G_1-G_0$，则 $\Delta G/t-G_1<Q<\Delta G/t-G_0$。开区间宽度最多 $\Delta G$，正半轴中的上端又至多 $\Delta G/t$。除以 $n/1000$ 即得。无内点可获胜时平凡。

[原生全域取等例](../../archive/competition/evidence/panel-identification/transfer/general/README.md)有 99800 份被价格遗漏的严格冠军。任何达到此数的图都要满足 $t<99800/99799$，所以绝对损失小于 **4.827569564917**。另一个方向，只要某个 $j$ 的丢分超过 8.213927，由上述近取等条件，风险全幅且高端费用率超过 0.99999，低端费用率还须小于 0.00001（否则直接用 $100e^{-0.00001}g(1.998-0.00001)$）。这时 $t>1.99798$，$M\le49951$。**两个极值不能在同一两支持图上兼得。**

更细的[质量格和费比联合前沿](../../archive/competition/evidence/price-loss/angular/contact-edge/FRONTIER.md)对每个 M 都给出松弛模型的准确上确界。原生整图中，若要求至少一次严格领先全部线性支持者 **超过 8 原分**，则 $M$ 的精确最大值为 **53138**。[达界图与独立重读](../../archive/competition/evidence/price-loss/angular/contact-edge/README.md)在 $j=18010$ 的领先为 8.000000879142745 分。这里仍假设同一图合计恰有两份线性支持者。

[逐个原生化](../../archive/competition/evidence/price-loss/transfer/FRONTIER.md)还证明每个 $M=1,\ldots,99800$ 都有完整图恰好实现。逐个指定 $M$ 后能保证损失距离松弛上界不到 0.00589 原分。

## 5. 价格要扫多细，漏掉冠军后还能读到什么

**固定费险比。** 用 $h-\lambda(\omega C/B+R/500)$，对每个 $\omega$ 取全部 $\lambda>0$。要恢复全价的最大损失 $\mathcal D$，[至少要三种比值](../../archive/competition/evidence/price-loss/ratio-gap/README.md)。取
$$
\left\{\frac{4771325132413}{11950041400000},\quad 1,\quad
 \frac{3408073460273}{1260285812500}\right\}
$$
就够。[最小连续区间](../../archive/competition/evidence/price-loss/inverse-check/universal/low-cut/README.md)正是两个外端点围成的闭区间，左右端点的并列都重要。

**具体价格。** 统一用 $h-\lambda C/B-\mu R/500$，此时 $\omega=\lambda/\mu$。若两个系数都要事先选好，恢复全价最坏保证所需的具体价数满足
$$
76\ \le K_{\rm menu}\le98,\qquad K_{\rm full}\le98.
$$
[76 的必要性](../../archive/competition/evidence/price-loss/few/native/README.md)只用同图给定的三、四词菜单，不能直接断言全部合法排列也至少需要这么多。[首个有限证书](../../archive/competition/evidence/price-loss/discrete-net/README.md)与[中心空档的收缩](../../archive/competition/evidence/price-loss/discrete-net/sparse/README.md)分别给出 116、99 个。[98 点证明](../../archive/competition/evidence/price-loss/discrete-net/endpoints/four/README.md)还把全部比值放在最小闭区间内。在这个附加限制下，把三元权重写成互素正整数，三种比值时最大系数至少为 57950880270856，四种时降为 19316960090285。两界均可达到。

**精确取等时的第二档。** 把增益与风险放大一千倍为整数 $g,r$，按
$$
Z=40(C-10118764)+188739707r-4762365(g-1498912)
$$
由小到大排序。若全价损失恰为 $\mathcal D$，[第一档为 0，第二档为 17，之后至少 80](../../archive/competition/evidence/price-loss/chords/price-rank/README.md)。第二档恰是所有真冠军。80 在完整域可达。没有证明这个结论能外推到略低于 $\mathcal D$ 的图。

**单格跳变。** [这对图](../../archive/competition/evidence/price-loss/ratio-gap/ATTAIN.md)上，只把第 17 到 18 项的邻接收益从 44.999 提高到 45.000，原分唯一冠军及其分数都不动，全部正价的损失却从 0 跳到 $\mathcal D$。这也解释了为什么要检查最优面上的第三行、所有并列以及整数缩放。

另一个[完整域大并列实例](../../archive/competition/evidence/price-loss/chords/fan/README.md)里，单格增加千分之一使线性第一名的并集从 $2^{106}+2$ 份缩到 3 份，原分冠军集合始终不变，大小超过 $2^{144}$。若允许任一价格为零、但不全为零，[仍能在只有三份可见者时取等](../../archive/competition/evidence/price-loss/transfer/two-support/axes/README.md)，并能控制[第三份的费用端值](../../archive/competition/evidence/price-loss/transfer/two-support/axes/EXTREMES.md)。

## 6. 恢复最坏界和恢复逐图赢家差多远

[这一对图](../../archive/competition/evidence/price-loss/discrete-net/window/README.md)只把第 17 个任务的最晚位置从 451 收紧到 450。原分唯一冠军及其得分不变。在所有 $0<\omega<3.10379633$ 的每一种价格下，赢家、并列及其读数都不变。这个范围盖住了上面的整个最小充分闭区间。但用所有严格正价，收紧前遗漏 $\mathcal D$，收紧后遗漏 0。因此即使用恢复最坏界的整条最小区间，逐图也可能相差最大值。

**哪些排列在起作用。** 固定低端、高端和原分冠军，在原始达界图的全部合法排列中任意删行。要让冠军成为某个正价的赢家，[必须且只需移走固定的 357 行](../../archive/competition/evidence/price-loss/discrete-net/window/alternates/README.md)。其中原来只有一行是价格赢家。[只删这一行](../../archive/competition/evidence/price-loss/discrete-net/window/reserve/README.md)会有替补。只从这 357 行中删时，[删完之前损失始终为 $\mathcal D$](../../archive/competition/evidence/price-loss/discrete-net/window/reserve/ALL.md)。这解释了为什么收紧一个窗口能发生集合删除一行做不到的事。

**双重变化。** 若所有非对角邻接收益格还可各自改变至多千分之一，则有一个[带符号的整数判据](../../archive/competition/evidence/price-loss/discrete-net/window/perturbation/README.md)。正号总可见，负号总不可见，只有零层需要检查上述同一组 357 行。原分冠军在整个范围内不变。

**看见的价格有多窄。** 不变动收益时，218 处窗口改动任意非空组合产生 434 种合法域。[完整支持区域](../../archive/competition/evidence/price-loss/discrete-net/window/cone/README.md)恰有 52 个嵌套三角形。能让冠军同时严格获胜的[最小整数三元价](../../archive/competition/evidence/price-loss/discrete-net/window/height/README.md)为 $(1676251,1102902,346735)$。另见[整数高度与领先幅度](../../archive/competition/evidence/price-loss/discrete-net/window/height/MARGIN.md)。按两个归一化价格各取二进制小数，[存在一组精确价格](../../archive/competition/evidence/price-loss/discrete-net/window/cone/precision/README.md)只需 30 位，抵御任意方向的半格扰动则要 51 位。这些都是固定表上的数学界，未声称原程序能盲找到这些排列。

**同一个价格算出三种名次。** [两张完整图的逐格实验](../../archive/competition/evidence/price-loss/discrete-net/window/cone/precision/readback/README.md)在 35 位小数给出一组可由 binary64 精确表示的价格。同一词精确为严格第一，三种运算顺序却分别得到并列、落后、获胜。40 位下 371968 个严格命中价格全部用有理舍入、128 位整数和本机浮点复核。只有在这套固定输入、价格尺度和舍入方式下才有这些频数。

## 核对

在仓库根目录执行下列命令。第一条给费比和各个上界，第二条重建并核实固定输入，第三条检查全域不等式、中间三份答卷和原分有理包围。脚本用精确整数和有理数，指数级数取交错的相邻部分和向外舍入。完整数值见[上界](../../archive/competition/evidence/price-loss/bounds.json)、[下界](../../archive/competition/evidence/price-loss/certificate.json)。原始[预测](../../archive/competition/evidence/price-loss/PLAN.md)中超过 5 分成立，超过 10 分被否。

~~~text
python -B evidence/price-loss/bounds.py
python -B evidence/price-loss/tail.py
python -B evidence/price-loss/certificate.py
~~~

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
