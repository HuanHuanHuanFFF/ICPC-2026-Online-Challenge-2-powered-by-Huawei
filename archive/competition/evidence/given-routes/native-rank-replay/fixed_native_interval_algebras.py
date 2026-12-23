#!/usr/bin/env python3
"""24份固定原生DAG上，关系的次数不等于同调的维数

对象是旧 native-dags.json.gz 的全部24个原先后偏序。对其中每一对具名端点，
只在闭区间P=[x,y]的极大链长度都一致时称其分次，秩r按覆盖边数而不是任务数计。
有界区间的这一条件也保证其每个子区间分次。计数按(原图,实名x,实名y)，不把同构
区间合并。不含位置窗、预算、质量、风险或任何排列；没有求解、抽样或创设输入。

一、锐反例（图编号零起，任务实名一起）。图01 chain-braid 原名311到262之间
恰有38名，分成两条不互相比的19名链。于是这个40名区间有两个且只有两个从下端
到上端的覆盖单项式，都为20次。每个严格更小的子区间是链，没有任何关系；整个
关联代数却必须把那两个20次单项式认作同一个基元。唯一的最小关系是它们之差
（标量倍除外），不能由低次关系推出。其全局维数却恰为2。全24图的下述有限域内，
不可约关系的最高内部次数恰20；不可把“全局维数2”解释成“二次关系就够了”。

二、全量定理。秩至少2的分次原区间有245,138份。它们任意子开区间的序复形
在秩>=3时都能通过保同伦的闭邻域删除化到有限图（多数已有锥点）。因此均无2维
及以上约化同调，无整数挠。全表只有10个开区间有一维同调，均秩一；所属原区间秩
3,4,5,6,7对应2,3,3,1,1个。同一原开区间只记一次，不按其上层包含次数重复。
对任意域k，245,138份k[P]的全局维数1/2/3各有225,691/19,419/28份。

其中232,591份为二次代数且为Koszul，另12,547份两者均非。在这组原件上二次
与Koszul恰好等价，并非一般代数定理。二次者中有6,900个非链区间；总体最高秩
38是链，非链二次区间最高秩26。二次者全局维数1/2/3分别225,691/6,894/6；
非二次者全局维数2/3分别12,525/22。此处只给命名24份裸偏序的分次区间分类，
不外推到非分次区间、整张偏序或一般调度问题。不是线上成绩或工程收益。

三、数学桥梁及复验。
1. 关联代数的基元用可比端点标记，衔接的基元相乘只留下首尾，端点不衔接则积0。
以顶点幂等元作0次、覆盖边作1次生成时，同端覆盖链单项式之差给出全部关系。
对任意分次区间，Q表示其中每个秩>=3子区间的开内部可比图都连通。Q等价于能用
二次关系生成所有关系。秩2的链只差一个中间名；一般在同端同度上，二次关系
乘上两侧固定项的线性张成，只能在替换一个中间名的链图的各连通分量内取差。
秩>=3若内部断开，单替换至少保留一个内部名，不能跨分量。反之经同一内点的
全链集按其上下子区间归纳相连；可比的两内点可同处一条链。故内部可比图
连通使全部全链连接。更一般，在模去所有真子区间关系后，各个内部连通分量
恰留下一个同端类：经某一点的各全链在该点上下由真子区间关系认同，可比点类
相同；任一真子区间关系延长到全区间，仍共享至少一个固定内点。故首尾区间
最小同端关系数是分量数减一；对秩2也成立。下方E2的最高非零秩为20。
2. 原表自小区间向大计。可比图是序复形的1骨架，其任意团都是一个面。若当前
N[v]包含于N[w]且v!=w，则删v为强同伦等价：把v送w的映射与恒等逐面相邻。
若原内部有锥点可直接收为一点；否则实际删到定点后逐边检查没有三角形，
仅余一维图，再用连通分量数c、边数减点数加c得两个约化Betti数。绝非先
看欧拉数或只模2就宣布可缩。秩2内部是离散点，覆盖的空内部按-1维计。
3. 对有限偏序关联代数，两个不同可比名简单模间的正次Ext同构其开区间
的(i-2)次约化上同调（方向依左右模约定；覆盖对应Ext¹）；其他不同不可比名
无Ext。有限维代数的全局维数由所有简单模对的最高非零Ext度给出。
参见Igusa–Zacharia，https://doi.org/10.1080/00927879008823949 。
全族最高维3被真正的K2,2圈实现，例如图17 [61,35]、图23 [360,280]：
开内部皆为两层各2名，四条跨层覆盖全在。其闭区间先后维数恰2而全局维数3，
并不是格。这是Kim《On the Global Dimension of Incidence Algebras of Finite
Lattices》所区别的非格情形在原有数据内的实物，而非对其定理或首创反例：
https://doi.org/10.1007/s11083-026-09737-0 。
4. Q成立的171,147个秩>=4内部仅4个没有锥点，而这4个也都缩到可缩图。
秩3连通图只可能有顶维H1，秩2只可能顶维H0。任一子开区间的非空链面的链接
是链各相邻元素之间、含两端余段的开区间复形之join，cover处按S^(-1)作单位。
故每个子开区间及其各面链接在低于自身维数处约化同调皆消失，均Cohen–Macaulay。
据Polo/Woodcock定理，全部Q者为Koszul；反向任何Koszul分次代数必二次。
引文：Reiner–Stamate, Adv. Math. 224 (2010), Thm 1.6及§6，
https://arxiv.org/abs/0904.1683 。没有否定上述文献。
本项是严格纸证、固定整表穷尽和原始数据核对，未作Lean形式认证。

运行：python -B fixed_native_interval_algebras.py native-dags.json.gz [01-chain-braid.in]
原弧表Git 02575af3e382c961bb625fe5393b5d9a81c10cf2 (78,971 B)。带可选原件
时还重新核对图01完整输入指纹，并从原字节重读全部731条弧；没有重读其余23张
原输入的完整费用/奖励矩阵。这些矩阵不参与命题。原图编号/原输入SHA均保留在
已固定指纹的弧表中。核验程序只接受这一份已知内容，不输出任何完整词或候选解。
"""
import collections as co, gzip, json, sys, hashlib, pathlib, resource, time
def bits(S):
 while S:
  t=S&-S;yield t.bit_length()-1;S-=t
def fixed_intervals(row):
 n=row['n']; U=[0]*n;D=[0]*n;bit=[1<<i for i in range(n)]
 assert n<=500
 for x,y in row['native_dag']:
  assert 0<=x<n and 0<=y<n and x!=y and not U[x]&bit[y]
  U[x]|=bit[y]
 for j in range(n):
  ty=bit[j]; E=U[j]
  for x in range(n):
   if U[x]&ty: U[x]|=E
 for x in range(n):
  assert not U[x]&bit[x]
  for y in bits(U[x]):D[y]|=bit[x]
 A=[U[x]|D[x] for x in range(n)]
 HC=[0]*n; HD=[0]*n
 rows=[[] for _ in range(n)]
 for x in range(n):
  for y in bits(U[x]):
   I=U[x]&D[y];s=I.bit_count();rows[s].append((x,y,I))
   if not s:HC[x]|=bit[y];HD[y]|=bit[x]
 r=[bytearray(n) for x in range(n)];cl=[bytearray(n) for x in range(n)]
 for col in rows:
  for x,y,I in col:
   if not I:r[x][y]=1;cl[x][y]=1;continue
   nxt=tuple(bits(HC[x]&I));a=r[nxt[0]][y]
   if not a or any(r[z][y]!=a for z in nxt):continue
   d=a+1;r[x][y]=d
   if d<=2:cl[x][y]=1;continue
   if not all(cl[z][y] for z in nxt) or not all(cl[x][z] for z in bits(HD[y]&I)):continue
   # connected component of open interval
   t=I&-I; W=F=t
   while F:
    adj=0
    for z in bits(F):adj|=A[z]
    F=(adj&I)&~W;W|=F
   if W!=I:continue
   cl[x][y]=1
 return n,U,D,r,cl,HC,HD,rows
def geom(I,U,D):
 assert I  # ranks >=3 only
 B={v:(U[v]|D[v]|1<<v) for v in bits(I)}
 if any(I&~N==0 for N in B.values()):return (1,0,'cone')
 S=I
 while True:
  old=S
  for v in bits(S):
   nv=B[v]&S
   if any(nv&~B[w]==0 for w in bits(nv^(1<<v))):S^=1<<v
  if S==old:break
 # G is the 1-skeleton of the strongly equivalent core of the order complex.
 # If no triangle, this core has no higher faces.
 en=0
 for v in bits(S):
  aft=U[v]&S;en+=aft.bit_count()
  for w in bits(aft):assert not aft&D[w]
 c=0;todo=S
 while todo:
  front=todo&-todo;todo^=front;c+=1
  while front:
   reach=0
   for v in bits(front):reach|=B[v]
   front=reach&todo;todo^=front
 return c,en-S.bit_count()+c,'reduce'
def analyze(dags):
 P=co.Counter();MH=co.Counter();E2=co.Counter();E3=co.Counter(); q3=[]; exceptions=[]; hi=[]
 for i,row in enumerate(dags):
  assert row['i']==i
  n,U,D,rank,qual,HC,HD,columns=fixed_intervals(row)
  gd=[bytearray(n) for _ in range(n)]
  for col in columns:
   for x,y,I in col:
    r=rank[x][y];Q=bool(qual[x][y])
    if r==0:continue
    if r==1:gd[x][y]=1;continue
    P['pure']+=1; P['q']+=int(Q)
    if Q:
     P['branch']+=int(I.bit_count()!=r-1);P['max_rank']=max(P['max_rank'],r)
     if I.bit_count()!=r-1:P['max_branch_rank']=max(P['max_branch_rank'],r)
    if r==2:c,h,kind=I.bit_count(),0,'atoms'
    else:c,h,kind=geom(I,U,D)
    assert h<=1
    if Q and r>=4:
     P['qr4']+=1
     if kind!='cone':exceptions.append((i,x+1,y+1))
     assert c==1 and h==0
    if c>1:E2[r]+=c-1
    if h:E3[r]+=h
    if r>=20 and c>1:hi.append((i,x+1,y+1,r,c,h))
    g=max(max(gd[a][y] for a in bits(HC[x]&I)),max(gd[x][b] for b in bits(HD[y]&I)),(2 if c>1 else 1),(3 if h else 1))
    gd[x][y]=g;MH[Q,g]+=1
    if Q and h:
     q3.append((i,x+1,y+1))
     lo=I&HC[x];up=I&HD[y]
     assert r==3 and lo.bit_count()==up.bit_count()==2 and not lo&up and lo|up==I
     assert all(U[v]&I==up for v in bits(lo))
    if i==1 and (x,y)==(310,261):
     assert r==20 and I.bit_count()==38 and c==2 and h==0 and g==2
     near=list(bits(HC[x]&I));assert len(near)==2
     K=[I&(U[z]|1<<z) for z in near];assert K[0]&K[1]==0 and K[0]|K[1]==I
     for s in K:assert s.bit_count()==19 and sum((U[z]&s).bit_count() for z in bits(s))==171
     assert all(not U[z]&K[1] for z in bits(K[0])) and all(not U[z]&K[0] for z in bits(K[1]))
 return P,MH,E2,E3,q3,exceptions,hi
if __name__=='__main__':
 t=time.process_time()
 if len(sys.argv) not in (2,3):raise SystemExit('fixed_native_interval_algebras.py native-dags.json.gz [01-chain-braid.in]')
 raw=pathlib.Path(sys.argv[1]).read_bytes()
 assert len(raw)==78971 and hashlib.sha256(raw).hexdigest()=='768faa3ae0ffa93268672064db678cc2489dae190f291a861b79d9693e537d03'
 data=json.loads(gzip.decompress(raw)); assert len(data)==24 and len({q['sha256'] for q in data})==24
 if len(sys.argv)==3:
  native=pathlib.Path(sys.argv[2]).read_bytes();nr=data[1];n=nr['n'];ll=native.splitlines();m=int(ll[1+3*n])
  assert len(native)==3038764 and hashlib.sha256(native).hexdigest()==nr['sha256']=='dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba'
  assert int(ll[0].split()[0])==500 and m==731
  assert sorted(tuple(int(z)-1 for z in L.split()) for L in ll[2+3*n:2+3*n+m])==sorted(map(tuple,nr['native_dag']))
 P,M,E2,E3,q3,four,hi=analyze(data)
 assert dict(P)==dict(pure=245138,q=232591,qr4=171147,branch=6900,max_rank=38,max_branch_rank=26)
 assert dict(M)=={(True,1):225691,(True,2):6894,(True,3):6,(False,2):12525,(False,3):22}
 assert dict(E2)=={2:566,3:769,4:601,5:355,6:137,7:55,8:38,9:9,10:13,11:4,12:3,13:4,14:2,16:1,18:2,20:1}
 assert dict(E3)=={3:2,4:3,5:3,6:1,7:1}
 assert q3==[(17,61,35),(23,360,280)]
 assert four==[(5,170,24),(5,187,99),(17,375,430),(23,14,4)]
 assert hi==[(1,311,262,20,2,0)]
 print('OK',dict(P),dict(M),'Ext2 by interval rank',dict(sorted(E2.items())),'Ext3',dict(sorted(E3.items())))
 print('raw01=',len(sys.argv)==3,'CPU_s',round(time.process_time()-t,6),'maxrss_KiB',resource.getrusage(resource.RUSAGE_SELF).ru_maxrss)
