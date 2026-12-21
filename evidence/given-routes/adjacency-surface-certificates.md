# 两份真实高分终点也不能共享低亏格的邻接图

把同一原图的若干份**已存**完整答卷叠起来：每个实名任务只保留一个顶点，在至少一份词中紧邻的两个任务之间画一条无向边。去掉方向、首尾哨兵、重复边、边权、位置和时间，未规定平面坐标、旋序，也不要求一层的边连续出现。仍有如下全称障碍：

|同图可任选几份旧词|不重的固定面板数|各面板所证的可定向亏格下界（最小至最大）|
|---:|---:|---:|
|2|144|3–36|
|3|96|13–93|
|4|24|28–129|

每一份单独只是一条路，显然可在平面画。已经不可能把同图**任意两份**真实词共用全部原名和原邻接后画在球面、环面或双柄面上。每一组列出的数字都是严格下证，不是求出的实际最小属；各面板也不作为独立随机样本。264个**原始**简单并图无一触及普通平面必要条件 `m ≤ 3n−6` 的上界，最接近的一组仍少81条边。不可平面并非数边就看得出来。

01号 chain-braid 原图，A、B、2×、8× 四词的原名共500个，原邻接1,413种。四份旧账实际原分分别约 29.81687581、29.83523680、29.73677964、30.06752363。因此，即使把讨论扩大到此物理输入**全部**原分≥29.7367的合法词，任何同时包含其所有实名紧邻的无向图，也不可能在小于129个柄的可定向闭曲面上无交叉嵌入。这个方向只用旧词作合法的正证；没有将有限旧词的边当作全域中仅有的边。任一可平面化的删边集必须删掉至少129种邻接（逐条加回一条边最多需要一个柄）。平面一般位置画法的交叉数也至少129：每个交叉任删其两边之一会得到可平面子图。**没有断言任一单词自身有交叉，或129能取到。**

## 固定边账与证明

原件为 `evidence/given-routes/endpoint-recurrence/far-priority-fee-ledger.tar.gz`（Git `202cf18ef4b50e2ab341b9697b6ac02dad2760c5`）内 `fixed/frozen-endpoints.tar.gz`、`fixed/bills-24.tsv`；各自 SHA256 及96个原输出的逐项校验在末尾。A、B、2×、8×由旧文件规定；每图六个双面板、四个三面板、一个四面板**全部**计入，不按分数、边数或结果挑词。未读线上数据、未生成任何答卷、未寻求画法或最优嵌入。

1. 在原简单连通并图中依次处理实名编号最小的度数≤2顶点。度0或1直接删除；度2时收缩其一条非环边，若两个邻点原已相连则去重复边。这给出原图的一个 **minor**（子式），所以它在任何曲面上的不可嵌入性也适用于原图。所有264个实物子式都是非空、连通、最小度≥3的简单图；无须声称这种处理唯一或可给精确最小属。

2. 对子式记顶点数 `n`、边数 `m`，考察任一胞腔嵌入的面数 `F`。从任意原嵌入也可取图的正则邻域并给边界圈封圆盘，得到欧拉亏格不更高的胞腔嵌入。局部顶点度≥2不允许面边界立即沿上一边折返。若闭走重复顶点并不是简单环，重复点把它切成两个各至少3长的返回段。因此长度3、4、5的面一定是简单环。一个简单环若在两侧都恰是短面，该环每个顶点的两支半边必须占满两侧局部角，迫全环各点度2；在这里不可能。两种短面若都过某边，必来自两条不同的短环。这个论证只用顶点小邻域，不要求曲面可定向；一个长面沿某边的两侧走过也无碍。

3. 每边 `e=uv`，列经过它的**不同**三、四、五环之周长，并补两个6，取最小二数 a,b。其两侧的两个面的 `1/周长` 之和至多 `1/a+1/b`。还有独立的局部限制：在端点 v，因度≥3，两侧分别紧邻的另两条半边必须不同，记为 vz₁、vz₂。若使用 `u–v–z` 的面周长小于6，则删掉其中两条边，剩余为不经v的 `u,z` 路。该面的周长总至少 `min(6,2+dist_{G−v}(u,z))`（无路取6）。不需求任何旋序：对每个 z 算这个整数下界，把全部不同 z 中**两个最大的倒数**相加，就又得到同一条边两侧的总贡献上界。在 u 端同理。给每边取三种上界的最小者，再求和。每个面长度 ℓ 恰按边侧计入 ℓ 次即总计1，故 `F` 不超过该和的下取整。所有数乘以60都是整数，全程无舍入。

4. 此胞腔嵌入的欧拉亏格为 `2−n+m−F`，可定向时为常用亏格的两倍。01图四词的子式为 `n=498, m=1411`，其中122个三环、408个四环、1,260个五环；上述总贡献为 `39431/60`，所以 `F≤657`，欧拉亏格≥258，可定向亏格≥129。这里已经允许任一种顶点排法及两边在顶点附近的任何旋序。

## 逐图下证

“任二下界”是同图六个下证的最低值；“任三”同理。`n′,m′,F上界` 和最后两列对应四词子式，而 `原n` 是原题人数。

|图|原n|任二下界|任三下界|n′|m′|F上界|欧拉亏格下界|可定向亏格下界|
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
|00|448|26|79|445|1157|479|235|**118**|
|01|500|26|82|498|1411|657|258|**129**|
|02|384|3|13|327|696|315|56|**28**|
|03|500|14|48|452|1022|409|163|**82**|
|04|426|17|57|408|1010|427|177|**89**|
|05|478|16|52|465|1137|511|163|**82**|
|06|448|23|70|425|1089|451|215|**108**|
|07|500|21|71|491|1346|618|239|**120**|
|08|384|8|27|346|805|364|97|**49**|
|09|500|15|51|455|1017|406|158|**79**|
|10|426|23|67|416|1089|462|213|**107**|
|11|478|14|42|438|1028|456|136|**68**|
|12|448|28|82|440|1190|502|250|**125**|
|13|500|11|48|464|1192|568|162|**81**|
|14|384|7|28|350|825|377|100|**50**|
|15|500|12|44|451|976|386|141|**71**|
|16|426|24|74|412|1089|461|218|**109**|
|17|478|7|33|441|1020|452|129|**65**|
|18|448|27|84|441|1201|508|254|**127**|
|19|500|15|42|463|1119|507|151|**76**|
|20|384|6|25|323|733|329|83|**42**|
|21|500|12|48|449|988|387|154|**77**|
|22|426|17|56|408|1031|441|184|**92**|
|23|478|5|30|401|865|374|92|**46**|

## 两份独立整数核验

第一次从每条固定边 u,v 两头的其他邻点出发，分别直接数共同邻点、两侧邻点集间的边，以及这两侧不同邻点的两步共同邻点（排除u,v），得到三至五环数。第二次如下，以二步游走计数和四步矩阵恒等式重新计算，使用独立的逐名收缩实现。两次在全部264组的原大小、子式大小、各阶环数、面贡献分子、面界和亏格界上逐项相同。对固定边 uv 的五环公式可以复核：在删 uv 的图里，取四步 `u,a,x,b,v`，删去 x=u,v，另外唯一会重复的是 a=b，每个共同邻点贡献其度减2。下列脚本只读取固定图的短弧计数，不打印或构造任何新排列。

```python
# Python 3.11+; argv[1] = fixed/frozen-endpoints.tar.gz, argv[2] = fixed/bills-24.tsv.
import sys,tarfile,hashlib,csv,io,itertools,collections
from pathlib import Path
a,b=map(Path,sys.argv[1:3])
sha=lambda x:hashlib.sha256(x).hexdigest()
assert sha(a.read_bytes())=='df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a'
assert sha(b.read_bytes())=='1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266'
roles=('A','B','2x','8x')
rows={(int(z['i']),z['label']):z for z in csv.DictReader(io.StringIO(b.read_text()),delimiter='\t')}
assert len(rows)==96
def read(t,i):
 W=[]
 for role in roles:
  raw=t.extractfile('replay/outputs/%02d-%s.out'%(i,role)).read()
  row=rows[i,role];assert sha(raw)==row['order_sha']
  w=list(map(int,raw.split()));n=int(row['n']);assert len(w)==n and set(w)==set(range(1,n+1))
  W.append(w)
 return W
def verify(ws):
 import collections
 adj=collections.defaultdict(set)
 for word in ws:
  for j in range(1,len(word)):
   a,b=word[j-1:j+1]
   adj[a].add(b);adj[b].add(a)
 n0=len(adj);m0=sum(len(z) for z in adj.values())//2
 while 1:
  k=min((v for v,vv in adj.items() if len(vv)<3),default=None)
  if k is None:break
  vv=adj.pop(k)
  for v in vv:adj[v].discard(k);adj[v].update(vv-{v})
 ns=sorted(adj);e=[(v,u) for v in ns for u in adj[v] if u>v]
 n=len(ns);m=len(e);ds={v:len(adj[v]) for v in ns}
 p2={}
 for v in ns:
  p2[v]=collections.Counter(z for x in adj[v] for z in adj[x])
 cyc=[0]*3;cp=0
 for u,v in e:
  t=p2[u][v]
  q=sum(p2[x][v] for x in adj[u])-ds[u]-ds[v]+1
  pent=sum((num-(x in adj[v]))*(p2[v][x]-(x in adj[u])) for x,num in p2[u].items() if x not in (u,v))-sum(ds[x]-2 for x in adj[u]&adj[v])
  assert min(t,q,pent)>=0
  for i,j in enumerate((t,q,pent)):cyc[i]+=j
  best=sorted([3]*min(2,t)+[4]*min(2,q)+[5]*min(2,pent)+[6,6])[:2]
  cp0=sum(60//x for x in best)
  for first,center in ((u,v),(v,u)):
   side=[]
   for last in adj[center]-{first}:
    k=(3 if last in adj[first] else 4 if p2[first][last]>1 else 5 if any(p2[first][z]>(z in adj[center]) for z in adj[last]-{center}) else 6)
    side.append(60//k)
   # minimal degree 3: distinct neighboring halfedges at the two corners
   side.sort(reverse=True);assert len(side)>=2
   cp0=min(cp0,side[0]+side[1])
  cp+=cp0
 f=cp//60;g=2-n+m-f
 assert g>0 and all(v%k==0 for k,v in enumerate(cyc,3))
 return [n0,m0,n,m,*(v//k for k,v in enumerate(cyc,3)),cp,f,g,(g+1)//2]

lines=[]
with tarfile.open(a) as t:
 for i in range(24):
  W=read(t,i)
  for h in (2,3,4):
   for c in itertools.combinations(range(4),h):
    z=verify([W[j] for j in c]);assert z[1]<3*z[0]-6
    lines.append(' '.join(map(str,[i,sum(1<<j for j in c),*z])))
ledger=('\n'.join(lines)+'\n').encode('ascii')
assert len(lines)==264 and len(ledger)==12440
assert sha(ledger)=='d78b1781c3e30daeaf96d40a55bad4cc2f5e139158f16851965d66ebaf1e761b'
print('264 fixed panel receipts: OK')
```

行账顺序为图号、按 A/B/2×/8× 编比特的面板掩码、原人数/边数、子式人数/边数、子式不同3/4/5环数、以60为分母的面贡献分子、整面界、欧拉亏格下界、可定向亏格下界。在本题数据上只判到“不可能低于”，不把曲面复杂度解释为成绩、算法难度或线上增益。
