# 以固定参考点作切线定价，一次比较能损失多少？ / Loss under tangent scalarization

Retain the fixed reference point and the true-best of all linear winners. The sign of the penalty difference separates two modes of loss; the note gives sharp bounds under its prescribed normalization. It does not assume that an implementation enumerates the menu.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/knowledge/parent-prices.md) · [证据所在目录 / artifacts](../../archive/competition/knowledge/)

固定原题同一张图的合法排列集合，含给定父本 $P$。比较所有答卷时，按父本的质量取分母，先保留线性第一及全部并列，再把它们与父本一起按原分取最好。这里给出这种**一次比较**的准确全域最坏值。不声称原代码会列出整张表、恰好选用这个父本，或只有这一次机会。

令 $X=Q+G,\ U=Q+100(n-1),\ h=X/U,\ T=C/B+0.002R$。真分为 $100 h\exp(-T)$。按 $h-\alpha T$ 作线性比较。考虑两种 $\alpha$，

- 正质量父本处的切线，$\alpha=X_P/U$。
- 分母最低取 1，$\alpha=\max(1,X_P)/U$。

它们对应[历史计分审计](../../archive/competition/knowledge/score-audit.md)中不同作用域出现的线性式。若只有一个任务，遗漏量为零。以下均有 $n\ge2$。

## 1. 父本本来就强时的保护

令 $q=h_P\exp(-T_P)$，即原分除以 100。$q\le\alpha\le1$。记 $A$ 为真冠军，$W$ 为按原分打破线性并列后留下的赢家，$V$ 为加上父本后的最佳原分。令 $t$ 是总罚项的上限，先取原题放宽值 $1.998$。

**两种相反的失误。** 若 $T_W>T_A$，设 $u=T_W-T_A$，有 $h_A\le h_W-\alpha u$，故

$$
\frac{P_{\rm best}-V}{100}
\le (1-\alpha u-\exp(-u))_+ \le 1-\alpha b-\exp(-b),\quad
b=\min(t,-\log\alpha).
$$

第一步保留高罚项的 $W$ 自身，利用 $h_W\le1$，共同因子 $\exp(-T_A)$ 至多为 1。若 $T_W<T_A$，置 $u=T_A-T_W$，$z=h_W\exp(-T_W)$，则 $h_A\le h_W+\alpha u$。因此

$$
\frac{P_{\rm best}-V}{100}
\le (z+\alpha u)\exp(-u)-\max(z,q)
\le \alpha\exp(-1+q/\alpha)-q.
$$

第二步先在 $z=q$ 取最大值，后在 $u=1-q/\alpha$ 取最大值。两边罚项相同时原分比较不会颠倒。

在连续读数放宽中，固定未截断的父本质量 $\alpha$ 和原分 $100q$，上述两界的较大者就是最坏上确界。第一类取 $(h_W,T_W)=(1,b)$、$(h_A,T_A)=(1-\alpha b-\varepsilon,0)$。$W$ 的线性读数不小于父本，且它的真值至少为 $\alpha\ge q$。第二类取 $(h_W,T_W)=(q,0)$、$(h_A,T_A)=(\alpha-\varepsilon,1-q/\alpha)$，因 $1-T_P\le\exp(-T_P)$，$W$ 同样不输父本。只在界为正时需要这样的逼近。

如果只知道父本真值 $q$，第一界在 $\alpha=q$ 时最大，第二界在 $\alpha=1$ 时最大。$q\ge \exp(-t)$ 时 $1+q\log q\ge\exp(q-1)$，由两边相减的导数不正且在 1 取零可知。$q<\exp(-t)$ 时第一界至少 $1-(1+t)\exp(-t)>1/e$，第二界至多 $1/e$。因此合并成一条锐界

$$
\frac{P_{\rm best}-V}{100}\le
\begin{cases}
1-tq-\exp(-t), &q<\exp(-t),\\
1-q+q\log q, &q\ge\exp(-t).
\end{cases}
$$

这里取 $t=1.998$。这一放宽允许父本罚项为零。原生实例中 $C>0$，还有三位小数的格点限制，所以下面重新求整数极值。

## 2. 两个原生精确最大值

用[原生费用比](supported-points-and-worst-case-loss.md) $\rho=10120013/3408509470013$。即使对集合取原图的**全部**合法排列，原题的最大绝对原分损失也恰为

| 父本分母 | 精确最大损失 | 数值 |
|---|---|---:|
| 正的 $X_P$ | $100[(1-2/49900001)\exp(-\rho)-\exp(-1.998)]$ | 86.4390766226644 |
| $\max(1,X_P)$ | $100[(1-1998/49901000)\exp(-\rho)-\exp(-1.998)]$ | 86.4350767147793 |

**上界。** $T_W\le T_A$ 时由第 1 节至多 $100/e$。若 $0<T_W-T_A\le1.997$，至多 $100(1-\exp(-1.997))$，也小于上表两值。余下 $T_W-T_A>1.997$。写整数 $p=1000X_P$，$N=49900000$。原生量 $1000U\le N+p$。

在第一种分母下，线性次序迫使 $1000(X_W-X_A)\ge p+1$，因此 $h_W-h_A\ge2/(N+1)$。在第二种分母下，$p\le1000$ 时差至少 1998 毫单位，故 $h_W-h_A\ge1998/(N+1000)$。$p\ge1001$ 时，$1.997p/(N+p)>1998/(N+1000)$。把对应的比例下界记 $c$，令 $z=C_W/B$。原分损失除以 100 至多

$$
 (1-c)\exp(-\rho z)-\exp(-0.998-z).
$$

这里先将 $h_W$ 抬到 1，再用费用比和风险跨度。右边严格随 $z$ 增大，取 $z=1$ 得到两条精确界。

**同一类实体同时封闭两界。** 500 个任务，全窗，无先后，$L_0=q_i=1$。1 至 486 零输出、输入价 10000。487 至 500 输出 50000，487 价格 10000，其余价格 1。预算 3408509470013。自然序费用恰为 10120013，反序费用恰等于预算，所有排列均合预算。

父本取先奇后偶，两种输入的基础质量总和分别为 0.001 与 1，全部放在首项。每条反序弧给 $(S,R)=(100,1)$。自然序弧给 $(100,0)$，只在 $1\to2$ 一条扣除 0.002 或 1.998。其余弧全零。因此父本没有任何邻接增益。反序的线性值严格胜过自然序。只用自然序和反序弧的全排列是无向路径的两种遍历，所以其余排列至少少 100 增益，线性上也没有竞争力。自然序的真实质量仅差一点、费用全域最低、风险为零，严格胜过所有其他词。反序真分约为 13.5606224654，也高于父本。于是上下界同时达到。

这是一个极弱父本的极端机制。在该图上真冠军本身能被其他正价选到。[全部正价的最大损失](supported-points-and-worst-case-loss.md)在 8.214 分以内。不可把两种数学极值混为一个实现的预期损失。

[正分母实例](../../archive/competition/evidence/price-loss/tangent-1.in.gz)和[截断分母实例](../../archive/competition/evidence/price-loss/tangent-1000.in.gz)由 [tangent.py](../../archive/competition/evidence/price-loss/tangent.py) 固定，按历史独立计分器读回三个排列。[原始读数与有理包围](../../archive/competition/evidence/price-loss/tangent.json)同时检查舍入和误差大小。

## 3. 同样的错位在已有答卷里出现多大

[冻结范围](../../archive/competition/evidence/price-loss/records/SCOPE.md)中 130 张自造图有 18187 份图内不同的既有答卷。每一份各作一次父本，同图其余答卷保持不变。所有 $X_P\ge1$，两种分母完全相同。无须浮点判断谁赢。若 $A$ 是真冠军，使其线性可见的分母区间为

$$
\max_{T_j>T_A}\frac{X_j-X_A}{T_j-T_A}
\ \le X_P\le\
\min_{T_j<T_A}\frac{X_j-X_A}{T_j-T_A}.
$$

只用正分母，不存在的端点放开。脚本对每个父本另作全行整数线性比较，再用有理指数界复算真实名次、并列和回退。结果如下。

| 取样范围 | 父词 | 回退后仍少分 | 涉及图 | 最大差 |
|---|---:|---:|---:|---:|
| 全部 | 18187 | 805 | 22 | 0.10969731556 |
| 仅原始对角全零的图 | 12559 | 805 | 22 | 0.10969731556 |
| 每图至少十词 | 18024 | 805 | 22 | 0.10969731556 |
| 去掉内部状态等来源后，同口径重选 | 14461 | 805 | 22 | 0.10969731556 |
| 全部图中各取真分前 10%，向上取整含并列 | 1884 | 12 | 3 | 0.00078171851 以下 |

806 次未选到真冠军，其中有一次父本自己就是冠军，回退救回。其余 805 次的分母**全部低于区间左端**。156 次差过 0.01，29 次差过 0.1。固定每个不同父本一票，平均差 0.00048144。每图内平均后再给每图同权，降到 0.00017373。

例如 bench0-sparse 的一份父本 $X_P=26769.576$，比真冠军价格区间左端 $30195.8797$ 低。父本得 18.9415187790，读到的词得 31.6977605719，真冠军得 31.8074578874。那份读到的词确实进步很大，仍漏掉 0.1096973156。

**一个出乎预期的整表现象。** 每个表中已出现的最大 $X$ 恰好都落在对应区间。拿这个量作分母，130 张完整表均可读到各自的冠军。该现象是看到逐父词数据后的发现。它对删词并不稳定。详见[为什么四张表只删一份就会错](../../archive/competition/evidence/price-loss/CHAIN.md)。

**证据边界。** 上面没有运行求解器。多次实跑、固定工作量输出与内部状态都可能经过筛选，并且没有证据表明同一时刻算法拥有这张大表。计数只回答在这些给定读数上施加一次线性比较的静态问题，不是实跑出错率或线上增益。原始对角异常、来源标签及排除标准沿用冻结范围。预言见[事先记录](../../archive/competition/evidence/price-loss/PLAN.md)。在根目录以 Python 3.10 以上运行

~~~text
python -B evidence/price-loss/tangent.py
python -B evidence/price-loss/parents.py
~~~

[逐图界及最大差证人](../../archive/competition/evidence/price-loss/parents.json)与[比较脚本](../../archive/competition/evidence/price-loss/parents.py)配套。每张图保留全部父词到保留者的确定性结果指纹。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
