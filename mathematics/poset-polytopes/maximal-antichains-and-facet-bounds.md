# 极大反链未必截到所有极大链：一个八元素面数反例 / Maximal antichains and facet bounds of order and chain polytopes

**2026-12-26 续篇：** [最小性与完整结构分类：英文论文、复现包、中文说明](facet-gap/README.md)。下文是较早的八点见证；其中“未证明全局最小”的限定描述的是原始工作。续篇给出独立的非枚举最小性证明、25 种结构模板实例和九阶完整普查。

An eight-element counterexample to the upper bound in Theorem 10 of Bhandari et al. (2025), *Gap Between the Number of Facets of the Two Poset Polytopes*. Four maximal chains miss a maximum antichain. The facet gap is 2 and the proposed bound is 1. [DOI 10.1007/s00026-025-00776-9](https://doi.org/10.1007/s00026-025-00776-9) · [arXiv:2405.17646](https://arxiv.org/abs/2405.17646)

这里的八元素偏序给出一个可以从头算的反例。序多面体有 2 个极小元、3 个极大元和 9 条覆盖，故有 14 个余维一面；链多面体有 8 点和 8 条极大链，故有 16 个。两者相差 2。选定的最大基数反链只与其中部分极大链相交，按论文定理 10 右边的公式只能得到 1。**问题是漏计没有穿过反链的链，并非 Stanley 的面数公式出错。** 原八点中再删点不再违反这个右界，不代表全世界都不可能有更小反例。

[English research note](../../notes/poset-facet-gap.md) · [PDF](../../notes/poset-facet-gap.pdf) · [Eight-point verifier](../../tools/verify-poset.py)

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/precedence-order-chain-426.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

**结论。** 一份既有、没有改动的先后表中，可以抽出一个八名偏序：所有极大链都等长，且有一条**最大基数**反链，但 2025 年已刊论文定理 10 的右侧给出“上界”1，实际值为 2。原 426 名偏序本身也有同方向反例：8,169 < 12,557。这不是关于完整比赛可行排列、得分或搜索方法的结论；这里只取原生先后关系的传递闭包。

## 1. 八个实名即可手算

从原有的 426 名表中取 144、8、1、11、110、86、3、7。这里是**先在全图作传递闭包，再限制到这八名**，不是只保留两端都在其中的原始弧。所得覆盖关系恰为：

- 144 和 8 均在 1 下方；1 在 11、110 和 86 下方；
- 另有 144 < 3 < 110，以及 8 < 7 < 86；没有别的覆盖。

该偏序有 8 点、9 条覆盖、2 个极小元和 3 个极大元。8 条极大链全部含 3 名：6 条通过 1，另两条分别通过 3、7。按 [Stanley 的两种偏序多面体](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf)，链多面体有 8+8=16 个余维一面（facet），序多面体有 2+3+9=14 个，差 Δ=2。

A={11,3,7} 是反链，而且是最大基数反链：不交的三条链 {1,11}、{144,3,110}、{8,7,86} 覆盖全八名，所以任何反链至多三名。分别通过 A 中三名的极大链数仅为 2、1、1；另四条没有经过 A。

[Bhandari、Cunningham、Morrell、Oh、Smith，*Gap Between the Number of Facets of the Two Poset Polytopes*，正式出版版定理 10](https://doi.org/10.1007/s00026-025-00776-9) 的右半声称：对任意极大反链 A，Δ ≤ Σ_{v∈A}(u(v)d(v)−1)。u、d 分别数从 v 向上、向下到极大的饱和半链，乘积即经过 v 的极大链数。这里右端为 (2−1)+(1−1)+(1−1)=1 < 2。故该**右半式按所刊量词并不成立**。即使将“极大”加强为“最大基数”，并只看分层、全部极大链等长的偏序，仍有这个反例。没有据此否定左半式或其他论文，也不声称八是最小可能点数。

## 2. 错在何处，怎样修正

反链与一条链**至多**交于一点，并不保证相交。设 c 为极大链总数，M(A) 为与 A 不交的极大链数，e 为覆盖数，m₀、m₁ 为极小、极大元数，n 为总点数，K=e+m₀+m₁−n。两面数公式给 Δ=c−K；互不重复计数给 Σ_A ud=c−M(A)。故刊出右端减 Δ **恰**为 K−|A|−M(A)。八名反例中这是 6−3−4=−1。

加回 M(A) 便给出正确上界。因为 |A|≤K：每个非极小元保留一条入覆盖，所得有根出森林中，原反链各点的叶后裔互不重合。森林叶数 = m₀ + Σ_v max(out_F(v)−1,0)，至多 m₀ + Σ_v max(out_P(v)−1,0)=K。尤其若 A 是每条极大链的横截反链，未修正上界即成立；此条件充分但不总必要。

左半式不受上述反例影响，可在此独立复核。令 p(w)=max(indeg(w)−1,0)，v 的 d(v) 指下半链数。由逐覆盖递推，d(v)−1=Σ_{w≤v}p(w)h(w,v)，其中 h 为覆盖饱和子链数且 h(w,w)=1。对极大元 v 求和得到 c−m₁=Σ_w p(w)u(w)；再减 Σp=e−n+m₀，即得 Δ=Σ_w p(w)(u(w)−1)。对于固定 w，有 Σ_{v∈A,v≥w}h(w,v)(u(v)−1)≤u(w)−1：若无 v 左边为零；否则各条自 w 至顶链至多遇一个 v，且至少减去 1。乘 p(w) 求和即得 Σ_A(d(v)−1)(u(v)−1)≤Δ。这里甚至不要求 A 极大。此论证与原文右半式无关。这里用到的全域精确局部公式及其对偶已见 [Fourier，2026，定理 2.1／注 2.2](https://arxiv.org/pdf/2608.19989)；同文推论 3.1(iii) 也已给出 Δ=2 的星元素分类。八名例中，按其正向公式唯一贡献者是 1 号，权重 (2−1)(3−1)=2。本次交付是针对所刊上界的具体反例与缺失条件，不将一般公式、差二分类或全球发表优先权列为本次发现。

## 3. 回到原有的全部 426 名

先后字段共 835 条原输入弧，闭包中有 17,328 个严格可比较对，覆盖 751 条，极小元/极大元 71/75（含 9 个孤点）。按名数 1..20 的极大链计数为：
9,24,37,93,181,291,447,607,850,1115,1411,1766,1869,1776,1377,773,301,85,15,1。
合计 13,028；序、链多面体各有 897、13,454 个 facet，差 12,557。

从空反链出发，顺着原始实名 1,…,426，仅标记与早先标记全不可比的点。每个未标记名都与某个已标记名可比，所以最后 91 名是包含极大反链（这里无需、亦未声称为最大基数）。它只遇 8,260 条极大链，漏 4,768；上述右端 8,169，低于实际值 4,388。独立验证保留**原覆盖、原极小元与原极大元**，只把标记点的计数清零，逐长度所得遗漏条数为：
0,4,16,33,79,135,211,284,353,403,545,644,742,581,459,190,70,17,2,0。
这不是把标记点从偏序删去，再对新偏序计数。

## 4. 这个原偏序的坐标投影究竟保留了什么

这里 O(P)={0≤x≤1，x_i≤x_j 当 i<j}；C(P)={y≥0，每条链上的和≤1}。任取原实名坐标子集 S，两投影恰为 O(P|S)、C(P|S)：序坐标可用 0 与各已知下方坐标的最大值延拓；链坐标可在其他名上补零。由 [Stanley 的转移定理](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf)，每一投影对在每个正整数倍膨胀下的格点数都相同；用 Ehrhart 互反律，投影体的相对内部及边界格点数也分别相同。这是“投影之后的边界”，不是“把完整多面体的边界投影下去”。归一体积同样相同。

然而面结构不是这些格点计数的函数。由 [Hibi–Li 定理 1.3、2.1](https://arxiv.org/pdf/1208.4029)，至多四名的每对投影均整仿射等价；五名时唯一的禁形是两不可比下名 < 中心 < 两不可比上名。在此表 C(426,5)=114,192,073,260 个五名投影中，恰有 44,283,415 个见到该差异（约 0.03878%）。数法：对每一中心 v，将其严格下方的不可比对数乘以严格上方的不可比对数；每个五名禁形唯有一个中心。197 个中心贡献非零。例 {2,4}<1<{6,11}；1 的两因子分别为 2,575 与 382。

这 44,283,415 份五名禁形不仅顶点数相同，边数也相同，首个不同的面数发生在二维。边数恒等及这一五名类型的两种度序列已有 [Hibi、Li、Sahara、Shikama 的定理与例 1.2](https://arxiv.org/pdf/1508.00187)，这里给固定档案的全部出现次数与直接面计数。对禁形，O 是位于中心坐标两端的两个方形的 join；C 是四维底座上的锥，底座是互补坐标平面里共原点的两个方形的凸包。底座有 7 顶、17 边（两个方形各4边，再加非零顶点之间9条跨边；后者可由在两方形上各自单独取峰值的线性泛函同时暴露）、8 个三维面。欧拉关系给 18 个二维面。两体从顶点到 facet 的 f 向量遂分别是 (8,24,34,24,8) 和 (8,24,35,26,9)。

全 426 维体仍有分片线性同胚，但以凸多胞的满维分片计，任何这样的逐片仿射同胚至少用 15 片：边界映至边界；每一目标 facet 的相对开集不可能全由有限个余维至少二的像盖住。源 facet 与一满维片的共同余维一部分只映到一个超平面，至多对一个目标 facet 作贡献。若有 m 片，13,454 ≤ m·897，而 13,454=15·897−1。不是声称下界可取等。

## 5. 原件与可复核最小数据

固定自有原件 dev-directed-affinity-01，2,202,359 字节，整体 SHA256 20d880b823d0416c312ad0746311d7b8b3ffd99b7a4c11c86bb36a4af415495a。以下只封存原文件内连续的 835 行有向先后数据（6,244 字节，含末行 LF，原顺序）；未另造图、未读取隐测。下段 Python 3 的整数核验从这段原字节重做传递闭包、覆盖、两种极大链计数、完整八名投影与五名计数，不生成任何完整调度词。另一次独立前后拓扑计数也得到相同的面数与反例。

```python
EDGES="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"
from base64 import b64decode
from hashlib import sha256
from itertools import combinations
from zlib import decompress
raw=decompress(b64decode(EDGES))
assert len(raw)==6244 and sha256(raw).hexdigest()=="b76657c793a089a35a6c3ad48a315bef9f2702a979f1b2c102ff1c66c7541b7d"
n=426; R=[0]*n
for line in raw.splitlines():
    i,j=map(int,line.split());R[i-1]|=1<<(j-1)
assert sum(r.bit_count() for r in R)==835
for k in range(n):
    for i in range(n):
        if R[i]>>k&1:R[i]|=R[k]
assert all(not (r>>i&1) for i,r in enumerate(R))
def bits(z):
    while z:
        t=z&-z;yield t.bit_length()-1;z-=t
T=[sum(1<<i for i,r in enumerate(R) if r>>j&1) for j in range(n)]
F=[]
for r in R:
    indirect=0
    for j in bits(r):indirect|=R[j]
    F.append(r&~indirect)
G=[sum(1<<i for i,r in enumerate(F) if r>>j&1) for j in range(n)]
lo=[i for i in range(n) if not T[i]];hi=[i for i in range(n) if not R[i]]
assert (len(lo),len(hi),sum(x.bit_count() for x in F))==(71,75,751)
def lengths(blocked):
    f=[int(i in lo and not(blocked>>i&1)) for i in range(n)];c=[]
    while any(f):
        c.append(sum(f[i] for i in hi))
        f=[0 if blocked>>i&1 else sum(f[j] for j in bits(g)) for i,g in enumerate(G)]
    return c
A=0
for i in range(n):
    if not A&(R[i]|T[i]):A|=1<<i
assert all(not(A&(R[i]|T[i])) if A>>i&1 else bool(A&(R[i]|T[i])) for i in range(n))
c=sum(lengths(0));m=sum(lengths(A))
assert (c,A.bit_count(),m,c-m-A.bit_count())==(13028,91,4768,8169)
S=sum(1<<(i-1) for i in (144,8,1,11,110,86,3,7))
assert {(i+1,j+1) for i in bits(S) for j in bits(R[i]&S) if not R[i]&T[j]&S}=={(144,1),(8,1),(1,11),(1,110),(1,86),(144,3),(3,110),(8,7),(7,86)}
low,high=[0]*n,[0]*n
for i,j in combinations(range(n),2):
    if (R[i]|T[i])>>j&1:continue
    for v in bits(R[i]&R[j]):low[v]+=1
    for v in bits(T[i]&T[j]):high[v]+=1
assert sum(a*b for a,b in zip(low,high))==44283415
assert sum(a>0 and b>0 for a,b in zip(low,high))==197
assert (low[0],high[0])==(2575,382)
print("full facet gap",c+n-len(lo)-len(hi)-sum(x.bit_count() for x in F),
      "putative full upper",c-m-A.bit_count(),"five-name Xs",sum(a*b for a,b in zip(low,high)))
```


## 附：这八个实名已不可再删，违反上界的反链也唯一

对正文这八个原任务的**每个非空真子集**，先限制原图的完整可比较关系，再重计该诱导偏序自身的覆盖、极小元、极大元及极大链。254 个真诱导子序的 **728 个**包含极大反链，没有一个违反[所刊定理 10](https://link.springer.com/article/10.1007/s00026-025-00776-9)的右半。完整八元组的 8 个包含极大反链中，恰有一个违反，即 {3,7,11}，所刊右端减实际面数差为 −1。这证明**当前实名见证对取诱导真子序是极小的**；绝不声称任意七元偏序都不是反例，也不声称这是 426 名中所有违反情形。

|保留名数|诱导子序数|逐一检查的极大反链数|违反数|
|---:|---:|---:|---:|
|1|8|8|0|
|2|28|43|0|
|3|56|115|0|
|4|70|189|0|
|5|56|197|0|
|6|28|128|0|
|7|8|48|0|
|8|1|8|1|

两种核对无一输出竞赛排列：①从正文的九条具名覆盖恢复 15 个严格可比较对，枚举子集，按是否可再加入一个点分别确定极大链、极大反链；②从原存档的 6,244 B、835 条原始弧（SHA256 `b76657c793a089a35a6c3ad48a315bef9f2702a979f1b2c102ff1c66c7541b7d`）在 426 名先后关系中分别查这八个名字的后继，再限制到子集，以覆盖上下两向计数计算每名的 u,d。两者得同一张表及同一个违反者。特别地，删点并不意味着右端与面数差单调，故这里确实检查了所有子集而非只检查八次单删。

以下是第一种可单独复核的短证书；取传递闭包在删点**之前**，重算覆盖在删点**之后**：

```python
from itertools import combinations
V=(144,8,1,11,110,86,3,7)
D={(144,1),(8,1),(1,11),(1,110),(1,86),(144,3),(3,110),(8,7),(7,86)}
for k in V:
    D|={(x,y) for x in V for y in V if (x,k) in D and (k,y) in D}
assert len(D)==15
def subsets(s):
    return (frozenset(t) for k in range(1,len(s)+1) for t in combinations(s,k))
cnt=[0]*9; bad=[]
for S in subsets(V):
    comp=lambda x,y:(x,y) in D or (y,x) in D
    def family(a,wanted):
        return all(comp(x,y)==wanted for x,y in combinations(a,2))
    def maximal(wanted):
        return [a for a in subsets(S) if family(a,wanted)
                and not any(family(a|{v},wanted) for v in S-a)]
    chains=maximal(True); anti=maximal(False)
    covers=sum((a,b) in D and not any((a,k) in D and (k,b) in D for k in S)
               for a in S for b in S)
    lo=sum(not any((b,a) in D for b in S) for a in S)
    hi=sum(not any((a,b) in D for b in S) for a in S)
    gap=len(S)+len(chains)-covers-lo-hi
    for A in anti:
        cnt[len(S)]+=1
        slack=sum(sum(v in c for c in chains)-1 for v in A)-gap
        if slack<0: bad.append((S,A,slack))
assert cnt[1:]==[8,43,115,189,197,128,48,8]
assert bad==[(frozenset(V),frozenset({3,7,11}),-1)]
```

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
