# -*- coding: utf-8 -*-
"""
两张固定自造原DAG：小环全消失，却有成百上千个独立的高维同调类。

数学对象只取已经封存的每份原图“必须在前”关系的严格传递闭包P。K=ΔP的面是
P的非空链；这不是可行答卷空间，也不包含窗、硬费用、质量或风险。没有生成、
枚举或存储任何竞赛词。表中给约化Betti数 dim H̃_j(K;F₂)，未列次数均为零：
chain-braid-02：3:1、4:1、5:3、6:1。441点的是下行；本行有463原任务。
risk-coupled-02：5:29、6:37、7:324、8:886、9:1453、10:600、11:60。
两图分别总共6与3389个独立模2同调类；原复形的最高面维数却是63、51。原始面数
分别280355891179918775225、24020858780143399332，未逐面生成。两图均连通。
二者的整数Euler示性数χ分别是−1、−342（两种算法复核）。这比仅说有向图没有
有向环更精确：可比边形成的一维环在链复形中都被三角关系填掉，仍留下高维拓扑；
H₁=0不表示基本群已被证明为平凡。F₂的3389不等于有理Betti之和。因每个有理
Betti数≤对应F₂数，且χ与域无关，第二图的5、7、9、11维有理同调秩之和至少343；
又5维至多29、11维至多60，故7维与9维的有理秩之和至少254。第一图至少有2个
奇数维的有理类，也都不是1维。没有判定整数扭结、具体同伦型或任何线上意义。

完整性证法。对原点v及其严格下理想I_v，为每个已定义的增广链复形C(I_v)
的每个约化同调基的真实周代表z引入高一度的生成元y，锚在v，定义∂y=z。
空下理想用 C_−1=F₂，∂=0，所以一个极小点引入一个边界为1的0维元。每个
旧生成元的边界只支撑在它所锚的点的严格下理想。按严格前驱个数的分层归纳，
同层两点互不相干，不需要制造任何全序。对任意下闭集合J，取其中锚的元所得
C(J)与真实增广单纯链复形是准同构：先在每个新元上定义链映射φ(y)=在v上取
φ(z)的锥。其边界正是φ(z)。将J的某个极大点v暂时移去，源相对链的新增元边界
均为零；真实相对链是I_v的增广序复形平移一度（含v的面去v）。因此新元的相对
同调类按上述映射正好给出真实相对同调的基。对点数归纳，应用相对长正合列即得
整体准同构。全部选择都在锚的原下理想中，所以不依赖跨理想的任意新关系。
这只是证明/读取这两张既有抽象偏序的同调，不是一般比赛优化方法。

下面在给定两张原输入及其固定父包SHA上，以整数位运算做F₂消元，沿P及反偏序
Pᵒᵖ各算一遍。反偏序的顶点集/无向链复形完全相同，但实际局部生成元账不同。
逐个已构造的周验证∂²=0。另用原可比关系按面大小求数量，独立核整数Euler；
真实最大链长度也给出忽略更高次数的充分界。检查器不读参赛程序、终点或日志。
运行：nice -n 19 python3 -B fixed_native_order_complex.py /path/to/fixed-native-replay.tar.gz
父包原库路径 evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part*。
"""
import hashlib
import sys
import tarfile
from pathlib import Path

PARENT = "8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede"
SPECS = [
 ("dev-chain-braid-02",463,680,"a2b92303383a235cef7cce95604d066ccd979aeb174c2e2db6202aed9f846f78",
  63,280355891179918775225,-1,{3:1,4:1,5:3,6:1}),
 ("dev-risk-coupled-02",441,2099,"a451be1bd88021e5de584df94c1cd06a0e36d597dae64805d3094a1882d4200d",
  51,24020858780143399332,-342,{5:29,6:37,7:324,8:886,9:1453,10:600,11:60}),
]

def mem(x):
 while x:
  q=x & -x
  yield q.bit_length()-1
  x-=q

def strictly(t, name, n, m, sha):
 raw=t.extractfile("inputs/"+name+".in").read()
 assert hashlib.sha256(raw).hexdigest()==sha
 lines=raw.splitlines()
 assert int(lines[0].split()[0])==n and int(lines[3*n+1])==m
 up=[0]*n; down=[0]*n
 for s in lines[3*n+2:3*n+2+m]:
  a,b=(int(q)-1 for q in s.split())
  assert 0<=a<n and 0<=b<n and a!=b and not(up[a]>>b&1)
  up[a]|=1<<b
 for k in range(n):
  for i,x in enumerate(up):
   if x>>k&1: up[i]|=up[k]
 for i,x in enumerate(up):
  assert not(x>>i&1)
  for j in mem(x): down[j]|=1<<i
 return down,up

def face_numbers(down):
 counts=[1]*len(down); f=[]
 while sum(counts):
  f.append(sum(counts))
  counts=[sum(counts[j] for j in mem(I)) for I in down]
 return f

def adjoin(basis,y):
 while y:
  p=y.bit_length()-1
  if p not in basis:
   basis[p]=y; return y
  y^=basis[p]
 return 0

def betti(down,topdim):
 n=len(down); last=topdim+2
 cells=[[] for _ in range(last+1)]  # slot j stores degree j-1: (anchor,boundary)
 cells[0]=[(-1,0)]
 def sub(I):
  return [[0]]+[[k for k,(a,_) in enumerate(row) if I>>a&1] for row in cells[1:]]+[[]]
 def cycles(idx,j):
  image={}; pivots={}; H=[]
  for k in idx[j+1]: adjoin(image,cells[j+1][k][1])
  for k in idx[j]:
   d=cells[j][k][1]; w=1<<k
   while d:
    p=d.bit_length()-1
    if p not in pivots:
     pivots[p]=(d,w); break
    g,c=pivots[p]; d^=g; w^=c
   else:
    r=adjoin(image,w)
    if r:H.append(r)
  return H
 for size in sorted({I.bit_count() for I in down}):
  for v,I in enumerate(down):
   if I.bit_count()!=size: continue
   idx=sub(I)
   for j in range(last):
    for z in cycles(idx,j):
     if j:
      zz=0
      for k in mem(z): zz^=cells[j][k][1]
      assert zz==0
     cells[j+1].append((v,z))
 full=sub((1<<n)-1)
 H={j-1:len(h) for j in range(last) if (h:=cycles(full,j))}
 assert not cells[-1]  # no hidden top boundary beyond the known maximal face dimension
 return H

def main(fname):
 path=Path(fname); assert hashlib.sha256(path.read_bytes()).hexdigest()==PARENT
 with tarfile.open(path) as t:
  for name,n,m,sha,dim,faces,chi,expected in SPECS:
   down,up=strictly(t,name,n,m,sha)
   f=face_numbers(down); assert len(f)-1==dim and sum(f)==faces
   assert sum(f[::2])-sum(f[1::2])==chi
   for D in (down,up): assert betti(D,dim)==expected
   assert 1+sum((1 if j%2==0 else -1)*v for j,v in expected.items())==chi
   print(name,"faces",faces,"dimension",dim,"Euler",chi,"F2 reduced Betti",expected)

if __name__=="__main__": main(sys.argv[1])
