# 普通03原始先后森林带日期窗：孪生任务之外还留下约10³⁸倍的结构对称

对象是之前封存的 `03-fee-front.in`，SHA256 `6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8`。只用 n=500、248条有向先后边、每个名字的原位置窗。**G** 是同时保留所有原弧和（若使用）每人原窗的实名置换群。**T** 只由交换“直接前驱实名集相同、直接后继实名集相同、窗颜色相同”的两名任务生成。这里比较已固定的组合结构，不读取费用或评分，不产生或判断任何原题答卷。

| 固定结构 | 分量类型数 | 孪生群 `|T|` | 孪生没有解释的倍数 `|G/T|` | 逐点固定多少个原名才足以使群平凡（G；T） |
|---|---:|---:|---:|---:|
| 只用原先后弧 | 21 | 176!·(2!)¹⁸·3! | 44!·9!·(3!)²·2!·4 | **249；195** |
| 同时保留每个绝对位置窗 | 76 | 139!·(2!)¹⁴ | 30!·8!·3!·2 | **189；152** |

表末说的是所需的**最少**实名数（群的基数目），不是任选这么多名字均够。原窗把整个群的十进制位数由389降至282，然而带窗时，所有能从直接同名邻居看出的孪生互换合在一起，仍只占全群的 `1/128339943691530521810591494963200000000`。

**为何确是全群，而非找出几项对称。** 无向化后确有252个连通分量、每个分量都是树，最大树40名。树的中心要么一个点，要么一条边；有向树的中心边两端不能互换，其边尾可作不依赖外部选择的根。自底向上按“根的窗颜色及各类儿子（父子边方向、儿树类型）的重数”鉴别类型。如果某个兄弟类有 q 个同型子树、每棵内部群阶为 A，那么可独立改变各棵内部、也可任意置换整棵，准确因子为 A^q q!。同型连通分量之间用同一规则。因为这是森林，每条原弧都是其传递偏序的覆盖关系；裸弧群也正是裸先后偏序的自同构群。

把固定实名想成互不相同、必须原地保留的记号。若子树自己至少需要 b>0 个固定名才刚性，q个副本每个都各需 b，且各有记号后整树不能互换，故总需 qb；若内部早已刚性，q个副本只需 q−1 个记号，也不能更少。不同兄弟类型的数目相加；对整林同理。这个必要且充分的归纳给出末列。

**非局部的因素具体在哪里。** 带窗后，除单点分量外，能整棵互换的同型分量恰有三类：30份两名弧、8份三名链、3份同向两叶叉，给30!·8!·3!。森林中同一字面邻集的非孤点孪生只能是同向挂在同一邻居上的叶；如有两个公共邻居，就会出现禁有的无向圈。反之，若全群中某个自同构只对换两名，则它固定所有别名，故这两名必有完全相同的外部有向邻集和颜色；二者之间也不可能有弧，否则该弧会被反向。于是 **T 不仅含一批明显的换名，更恰是全群中所有单个对换所生成的子群**。这些叶和同窗孤点的内部变化已经扣过。另外只剩一棵6名分量的非叶枝互换，贡献最后的2。真实编号（一基）为

    153 → 485 → 159 ← 493 ← 171，另有 170 → 159。

六人同窗 [1,500]。同时交换(153,171)及(485,493)保持全部原箭头，单独交换四名中的任一对应对却不能。这是**一个连通分量内部**的对称，不能仅靠换两个同型分量来解释。三类整棵互换与这个唯一分量独立，实际商群为 S₃₀ × S₈ × S₃ × C₂。对无窗版同样核得44份两名弧、9份三链、两类3份三叉、2份四名类型，以及两棵唯一分量内各一项非叶互换。

一份完全不同的上界检查，依次按有向入/出邻居的颜色多重集做细化、给一个未单化的名字加独色，逐次相乘各次颜色类大小。任一群轨道都落在颜色类内，故这是上界而非默认等式；最终两种颜色模型的积分别**精确等于**上述构造出来的全群阶。该机械次序分别固定了252/190名，不是表中最小值的证明。最小值来自前面的必要充分归纳。

**边界。** 有效的群动作确实把满足先后及原窗的词映到同几何约束的词；这不证明它保留真实硬费用或奖分，也不声称额外语义约束不能引入/消除对称。这里不是题目优化、状态替换或候选筛选。独审归纳与六名见证，原始有限账用下列脚本逐数核对。

```python
import hashlib,sys
from pathlib import Path
from collections import Counter,defaultdict
from math import factorial as f,prod
s=Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(s).hexdigest()=='6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8'
s=s.splitlines(); n=int(s[0].split()[0]); mark=1+3*n; m=int(s[mark]);assert (n,m)==(500,248)
P=[set() for i in range(n)];S=[set() for i in range(n)]
for h in s[mark+1:mark+1+m]:
    a,b=(int(x)-1 for x in h.split());P[b].add(a);S[a].add(b)
W=[tuple(map(int,h.split()))for h in s[mark+1+m:]]
N=[P[i]|S[i]for i in range(n)];rem=set(range(n));roots=[]
while rem:
    t=rem.pop();V={t};q=[t]
    while q:
        x=q.pop()
        for v in N[x]-V: V.add(v);rem.remove(v);q.append(v)
    assert sum(len(N[x])for x in V)==2*(len(V)-1)
    deg={x:len(N[x])for x in V};shell={x for x in V if deg[x]==1}
    while len(V)>2:
        V-=shell;nxt=set()
        for x in shell:
            for y in N[x]&V:
                deg[y]-=1
                if deg[y]==1:nxt.add(y)
        shell=nxt
    c=next(iter(V)) if len(V)==1 else next(x for x in V if S[x]&V)
    roots.append(c)
assert len(roots)==252
# Each triple is (rooted type, group size, minimum size of a pointwise base).
def group(kids):
    D=defaultdict(list)
    for key,a,b in kids:D[key].append((a,b))
    A=1;B=0
    for lst in D.values():
        a,b=lst[0];r=len(lst);assert all(h==(a,b)for h in lst)
        A*=f(r)*a**r
        B+=r*b if b else r-1
    return tuple(sorted((k,len(v))for k,v in D.items())),A,B
for t in [False,True]:
    colors=W if t else [()] * n
    def visit(x,pa):
        u=[]
        for y in N[x]-{pa}:
            k,a,b=visit(y,x)
            u.append(((int(y in S[x]),k),a,b))
        types,a,b=group(u)
        return (colors[x],types),a,b
    C,A,B=group([visit(x,-1)for x in roots])
    twins=Counter((colors[i],tuple(sorted(P[i])),tuple(sorted(S[i])))for i in range(n))
    T=prod(f(r)for r in twins.values()); bt=sum(r-1 for r in twins.values())
    assert (B,bt)==((189,152)if t else (249,195))
    assert T==(f(139)*2**14 if t else f(176)*2**18*f(3))
    expected=f(30)*f(8)*f(3)*2 if t else f(44)*f(3)**2*f(9)*f(2)*4
    assert A==T*expected
    print(t,len(C),B,bt,A//T)
```
