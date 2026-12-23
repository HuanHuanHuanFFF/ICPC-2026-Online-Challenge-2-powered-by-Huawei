# 01 与 03 两组原始位置窗：同日端点排反，可凭空多出214个把手

仅取两张已封存普通输入的500个实名位置窗；未读取费用、收益、风险、提交、历史答卷或任何新词。所谓**严格交错**是两窗 [a,b],[c,d] 满足 a<c<b<d 或 c<a<d<b。不计同开、同闭、仅触端点或相同窗。以下曲面只是原窗端点时序的数学对象，不是题目实际的图嵌入。

| 原始输入（SHA256） | 确有严格交错的实名对 / 涉及名字 | 500条带面的边界数 | 亏格（把手数） |
|---|---:|---:|---:|
| 01-chain-braid（`dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba`） | 61,106 / 500 | 93 | **204** |
| 03-fee-front（`6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8`） | 1,734 / 90 | 433 | **34** |

**原日期如何变成圆盘边界。** 按日期从小到大沿圆周走，把每个窗的两个端点配为一对，在该对小弧上接一条无扭带。必须把同日的结束放在同日的开始**之前**，否则只触一点的两窗可能被误读为严格交错。独点窗把自己的开、闭两端紧挨放在二者之间。同开日的窗按较迟结束者先开；同闭日按较迟开始者先闭。完全相同的多个窗，开按实名升序、闭按实名降序。逐类看，圆周上两对端点交替出现，当且仅当原窗双严格交错；原件上也逐查了两图各124,750对。

**证明与独立计数。** 记σ为端点循环时序，α配对同一个窗的两个端点。沿带面的一条边界，每次穿过配对带再走到下一个盘周端，故边界数 b 就是 σα 的循环数。曲面连通且可定向，收缩到一顶500边，欧拉示性数为1−500；由 2−2g−b=1−500 得 g=(501−b)/2。01的边界长度分布为 88×2、1×16、2×43、1×244、1×478；03为1×1、428×2、1×7、1×9、1×16、1×111。两者长度和皆1000。第二种算法不走这些置换循环，而把盘周1,000个间隙作顶点、逐条带合并前后两对间隙，得到的分量大小逐项一致。

**这对原窗有什么实际含义？** 删除一条窗带只可能把两条边界合为一条，或把一条拆成两条，且盘还在，连通性不变。因此一次删除使 g 不变或下降1。完全不严格交错的弦图亏格为0（任一非交错配对都有一对圆周相邻的端点，逐对删除可证）。所以**无论拿走哪些少于204 / 34个任务窗，01 / 03剩下的窗仍有严格交错**；要得到真正层叠或互不相交的窗族也是同一下界。没说这些数已经够用，没求删除集合，也没据此改变资格。在03，410个全窗不与谁严格交错，单删这些窗无助降低原来的34。

**一个同源反例。** 在同一份03原输入中，那410个窗的两端全部都是1、500。若把同日起与止都按实名升序，光这410条就会被画成两两交错，误增 `binom(410,2)=83,845` 个根本不存在的交错。就这个子图取端点0,…,819，α(t)=t+410，σα平移411；gcd(820,411)=1，所以错误子图已经有**205**个把手，高于完整原件真实值34。其余90窗再接带不会使该数下降。在两份原件把所有同起、同止均改用名升序（仅改解并列的解释，没有修改原文件）得到：

* 01：71,236 对、9条边界、亏格246，比真实多10,130个交错和42个把手。
* 03：97,230 对、5条边界、亏格248，比真实多95,496个交错和214个把手。

这不是“所有窗口干涉”的下界，也不是分数或技术路线；恰是在两份实际端点数据上排除了把名序当作日期信息的做法。几何席独审同日消歧、单带删除界及410个同窗的错误亏格；本席分别按盘周遍历与边界间隙粘接核两份原件。

```python
# 用原件路径调用；只解析原文件最后n行的窗口。
from pathlib import Path
from collections import Counter
from hashlib import sha256
import sys
def check(path, naive=False):
    raw=Path(path).read_bytes();s=raw.splitlines()
    n=int(s[0].split()[0]);W=[tuple(map(int,h.split()))for h in s[-n:]];event=[]
    for i,(a,b) in enumerate(W):
        if a==b:event.extend(((a,1,i,0,2*i),(a,1,i,1,2*i+1)))
        else:event.extend(((a,2,i if naive else -b,i,2*i),
                           (b,0,i if naive else -a,-i,2*i+1)))
    e=[v[-1] for v in sorted(event)];pos={v:j for j,v in enumerate(e)};N=2*n
    deg=Counter()
    for j,(c,d) in enumerate(W):
        for i,(a,b) in enumerate(W[:j]):
            x,y=pos[2*i],pos[2*i+1]
            inter=(x<pos[2*j]<y)!=(x<pos[2*j+1]<y)
            if not naive:assert inter==(a<c<b<d or c<a<d<b)
            if inter:deg[i]+=1;deg[j]+=1
    parent=list(range(N))
    def root(v):
        while parent[v]!=v:
            parent[v]=parent[parent[v]];v=parent[v]
        return v
    for i in range(n):
        a,b=pos[2*i],pos[2*i+1]
        parent[root((a-1)%N)]=root(b);parent[root((b-1)%N)]=root(a)
    ls=Counter(Counter(root(i)for i in range(N)).values())
    U=set(e);lens=[]
    while U:
        k=0;v=next(iter(U))
        while v in U: U.remove(v);k+=1;v=e[(pos[v^1]+1)%N]
        lens.append(k)
    assert ls==Counter(lens) and sum(lens)==N
    print(sha256(raw).hexdigest(),naive,sum(deg.values())//2,len(deg),
          sorted(ls.items()),len(lens),(1+n-len(lens))//2)
for p in sys.argv[1:]:
    check(p);check(p,True)
```
