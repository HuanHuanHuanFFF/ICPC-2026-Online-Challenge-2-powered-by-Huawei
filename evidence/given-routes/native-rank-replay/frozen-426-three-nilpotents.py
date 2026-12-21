#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""同一个426实名偏序，三种裸关系的整幂和所有域上的Jordan型

唯一数据是 dev-directed-affinity-01 的835条原DAG弧。426个姓名、原文件SHA256
20d880b823d0416c312ad0746311d7b8b3ffd99b7a4c11c86bb36a4af415495a；
弧行6244字节（实名从1开始，LF，原次序正是字典序），SHA256
b76657c793a089a35a6c3ad48a315bef9f2702a979f1b2c102ff1c66c7541b7d。
该段原文已在 evidence/given-routes/precedence-order-chain-426.md 单独压缩封存，不再重复。
R是原始835弧，C是751条盖，T是17,328个严格可比对；均取通常整数0/1矩阵。
三种关系定义的是相同的传递序、相同的最长链（20名），并非相同的线性变换。
只处理旧图的裸关系；不含窗、账单、图上解或任何实测得分。

精确结论。① 任意域上，三者的五次幂两两相似，六次幂却有R与另两者不同，
从七次起每个同次幂又均两两相似。另，C³与T³在任意域相似；C⁴与T⁴当且仅
当特征≠2时相似。这里说的是每个指数上分别存在相似，不是同一个共同变基。
② 特征≠2时，rank(T^k)对所有k不小于rank(C^k)，仅k=1不等。特征2时两条谱
不可比较：k=1两者为296与295，k=4却是140与142。特征3也使某些整数幂降秩，
但不改变C/T之间的上述序关系；没有其它例外素数。三者在所有域的幂零指数均20。
③ 在任意域，三种矩阵没有一对可以写成彼此的标量矩阵多项式。若 D=f(N) 也为
幂零，其常项必0（N幂零）。非零多项式写成 X^j u(X)，其中u(0)非零，那么u(N)
可逆，rank D=rank N^j。三种一次秩295、298、297（特征2下296）彼此不同，全都
大于任何二次及以上的秩（≤224），排除了所有六个方向。零多项式亦不适用。
③仅否定固定基底上的等式，不把①②的秩关系误说成多项式关系。

证明凭据。三种整数幂的有理秩 r_1,…,r_20 见本文件 ranks。所有非1且非0的
Smith因子共用下表：5→2,8→3,9→6,10→2,11→2,12→2,18→2；T另有1→2与
4→(2,2)。其余均是1或0，数目由秩及426阶给定。第20次三者全零。幺模操作
在任意域保持矩阵秩，所以从有理秩减去被该域特征整除的非零因子数，即为该域秩。
幂零矩阵的幂秩序列决定Jordan块（恰长j的块数为r_{j-1}−2r_j+r_{j+1}，r_0=426，
幂零分裂于任意域）。例如五的正倍数上三份秩全同，六次首秩96/95/95，七及以上
任意正倍数又全同。二元域上C⁴和T⁴的两单位差不是舍入。相同整数Smith形只是
左右幺模等价，不能据此宣称存在整系数相似变换。

标准库复核。固定同一原图，先求传递闭包及严格中间点为空的盖，右乘算出精确
整数幂。幂的所有单位主元用可逆整行列加法剥掉；小余块用带余整除同样逐项剥，
并核后项整除关系。此小程序实际计算60个整矩阵，不读取/输出任何任务排列。
独立复算曾按相反乘法次序、另一行列顺序及 SymPy 1.14 的Smith消元重复全部60项，
另用二元异或消元复查幂秩；均一致。不能由这些固定裸图结果推断线上成绩。

用法：python3 -B 此文件.py <原835弧的明文 | 旧原输入 | 上述归档Markdown文件>。
"""
import hashlib,math,sys,time
from pathlib import Path
from itertools import chain

def bits(x):
 while x:
  y=x&-x;yield y.bit_length()-1;x-=y

def SM(a):
 m=len(a);n=len(a[0]) if m else 0;out=[]
 for k in range(min(m,n)):
  best=min(((abs(v),i,j) for i in range(k,m) for j,v in enumerate(a[i]) if j>=k and v),default=None)
  if best is None:break
  _,i,j=best;a[i],a[k]=a[k],a[i]
  for row in a:row[j],row[k]=row[k],row[j]
  while True:
   for i in range(k+1,m):
    if a[i][k]:
     q=a[i][k]//a[k][k];a[i]=[v-q*w for v,w in zip(a[i],a[k])]
     if a[i][k]:a[i],a[k]=a[k],a[i];break
   else:
    for j in range(k+1,n):
     if a[k][j]:
      q=a[k][j]//a[k][k]
      for row in a:row[j]-=q*row[k]
      if a[k][j]:
       for row in a:row[j],row[k]=row[k],row[j]
       break
    else:
     d=abs(a[k][k]);i=next((i for i in range(k+1,m) if any(a[i][j]%d for j in range(k+1,n))),None)
     if i is None:out.append(d);break
     a[k]=[v+w for v,w in zip(a[k],a[i])]
  if out[-1]<1 or (len(out)>1 and out[-1]%out[-2]):raise AssertionError
 return out

def smith(rows):
 a=[z.copy() for z in rows if z];units=0
 while a:
  k=min((i for i,r in enumerate(a) if any(abs(v)==1 for v in r.values())),key=lambda i:len(a[i]),default=None)
  if k is None:break
  row=a.pop(k);j=next(j for j,v in row.items() if abs(v)==1);sgn=row.pop(j);units+=1
  for r in a:
   u=sgn*r.pop(j,0)
   if u:
    for c,z in row.items():
     t=r.get(c,0)-u*z
     if t:r[c]=t
     else:r.pop(c,None)
  a=[r for r in a if r]
 co=sorted(set(chain.from_iterable(r.keys() for r in a)))
 rest=SM([[r.get(j,0) for j in co] for r in a])
 return units+len(rest),tuple(x for x in rest if x>1)

def run(n,A):
 U=A.copy()
 for j in range(n):
  x=1<<j
  for i in range(n):
   if U[i]&x:U[i]|=U[j]
 assert all(not(x>>i&1) for i,x in enumerate(U))
 V=[set() for _ in U];H=[0]*n
 for i,r in enumerate(U):
  for j in bits(r):V[j].add(i)
 for i,r in enumerate(A):
  ds=set(bits(U[i]))
  for j in bits(r):
   if ds.isdisjoint(V[j]):H[i]|=1<<j
 for label,B in [('R',A),('C',H),('T',U)]:
  adj=[tuple(bits(r)) for r in B];pw=[{i:1} for i in range(n)];tab=[]
  for k in range(1,21):
   vp=[]
   for row in pw:
    nr={}
    for j,c in row.items():
     for v in adj[j]:nr[v]=nr.get(v,0)+c
    vp.append(nr)
   pw=vp;tab.append(smith(pw))
  assert not any(pw)
  expected=common.copy()
  if label=='T':expected.update({1:(2,),4:(2,2)})
  assert [r for r,s in tab]==ranks[label] and {i:s for i,(r,s) in enumerate(tab,1) if s}==expected
  assert hashlib.sha256(b''.join(f'{i+1} {j+1}\n'.encode() for i,r in enumerate(B) for j in bits(r))).hexdigest()==relhash[label]
  print(label, [r for r,s in tab],expected)


relhash={'R':'b76657c793a089a35a6c3ad48a315bef9f2702a979f1b2c102ff1c66c7541b7d',
         'C':'704115ba61887a72686c8524b2e1366df274ea1bb8ac295085928d08fcc4b048',
         'T':'7f5c66e1eb9d8d0ea9553b225b43594c214348747d478d4b147a2fba757197e8'}
ranks={'R':[298,224,178,142,116,96,80,66,55,44,35,28,22,17,12,8,5,3,1,0],
       'C':[295,223,177,142,116,95,80,66,55,44,35,28,22,17,12,8,5,3,1,0],
       'T':[297,223,177,142,116,95,80,66,55,44,35,28,22,17,12,8,5,3,1,0]}
common={5:(2,),8:(3,),9:(6,),10:(2,),11:(2,),12:(2,),18:(2,)}
def inputedges(p):
 import re,base64,zlib
 data=Path(p).read_bytes()
 if hashlib.sha256(data).hexdigest()=='20d880b823d0416c312ad0746311d7b8b3ffd99b7a4c11c86bb36a4af415495a':
  r=data.splitlines(keepends=True)
  assert int(r[3*426+1])==835;data=b''.join(r[3*426+2:3*426+2+835])
 if hashlib.sha256(data).hexdigest()!=relhash['R']:
  for token in re.findall(rb'[A-Za-z0-9+/=]{60,}',data):
   try:c=zlib.decompress(base64.b64decode(token))
   except Exception:continue
   if hashlib.sha256(c).hexdigest()==relhash['R']:data=c;break
 assert len(data)==6244 and hashlib.sha256(data).hexdigest()==relhash['R']
 a=[0]*426
 for line in data.splitlines():
  i,j=map(int,line.split());assert 1<=i<=426 and 1<=j<=426
  a[i-1]|=1<<(j-1)
 assert sum(r.bit_count() for r in a)==835
 return a

if __name__=='__main__':run(426,inputedges(sys.argv[1]))
