# -*- coding: utf-8 -*-
"""
同一张242任务原物理接触图，两种整数记账；坏接触数完全相同，零度却相差41。

固定来源：旧 evidence/interpolation/ternary.py 的 Instance(4)（Git a1c23099f49721799a9dd7431614b04302654212），
及 ternary.json（Git cf2ea8e02f7b3f90fc5be031d2ad8e06e2f2375f）所报原输入 SHA256
6f55e86856e3d3af0288fa8dfaff6052f008aba002bb17859d5ba13d08361583；
knowledge/nested-barriers.md §1,3（Git ca9d544801dbbf54fdf27136c19aa7966b35262b）。
这里仅将原始固定接触关系作为数学对象；没有重新生成输入，没有生成或枚举参赛词。
辅助对角链的划分与本轮数值席的条件相关研究共用，后者不等于本文的原物理邻接表。

121个配对符号是全三叉四层树节点。每一内点p与左/中/右子l,m,r给四条无向异组
接触 p–l–m–r–p；40环各自贡献4条。81个叶子各有一次组内自接触。A是只留160条
异组接触的121阶对称0–1邻接矩阵。D仅在81个叶的对角存1（按原单次接触计，
不是有些图论度数定义下的2）。每一份原方向状态中，自接触永不异色，故A和A+D
逐状态给出相同的坏接触个数，覆盖完整2^121原生域。若读“好接触总数”则加回81
个常量；需保留原题归一化分母，本文不对删后重新归一化的模型作等价主张。

                         A                         A+D
 Smith正常形         80个1，41个0             107个1，1个2，13个4
 实惯性（正,负,零）   (40,40,41)                (84,37,0)
 行列式              0                         −2^27
 因而整余核           Z^41                      Z/2 ⊕ (Z/4)^13

一、裸骨架。对每环取t=e_p+e_m、s=e_l+e_r，汇成121×80矩阵B。直接逐格有
A=B diag(J,…,J) Bᵀ，J=[[0,1],[1,0]]。B的列是两种辅助边(p,m),(l,r)
各端点之和，不是物理接触边。只沿中子向下即看出它们组成41个不交路径：根中链
含5点，另外分别有1、3、9、27条含8、6、4、2点的链。各路径的点上交替取±号，
其列就变成普通有向关联列；每路径删去一端行余下三角子式行列式为±1。因此
有整数幺模U令UB=[I;0]。UAUᵀ是40个J直和41个零；每条辅助链的逐点交替值
形成一个原始整数核向量，且41个向量支撑不交。这不是见到部分相同叶邻居的
局部计数，也不是原物理图的41个连通分量（原图连通）。
旧 edge-observability.md 已给裸图的一组60边匹配，这本身并非本文新结果。图为
二分图，两边数61、60（左右子反色，中子同色），故其零型的结构秩为120，
与实际等权邻接秩80不同；此处只说明原数据，并不标名、寻找或交付任何匹配。

二、物理自接触也记账。自底往上做整数同余。三个子树严格后代已剥离时，各根
有效对角相同为x；它们的子块C=[[x,1,0],[1,x,1],[0,1,x]]以v=(1,0,1)连父。
Cw=v的解w=(x,−2,x)/(x²−2)在本图实际出现的x=1,2,−2上均为整数。
父基向量减去w的子向量是幺模基变换，精确分开C，使父对角（原0）变成
−2x/(x²−2)。四层有效值依次为1→2→−2→2→−2。故整矩阵同余于27个C(1)、
9个C(2)、3个C(−2)、1个C(2)及末根[−2]的直和。det C=x(x²−2)，而其右上
两行两列有单位子式。因此27底块均幺模，后13块的Smith形均为(1,1,4)，
末根贡献2。惯性也可直接核：每块实特征值x−√2、x、x+√2。
结论只关于两种实际接触记账的整数/实代数，不把零方向当可行任务移动，
不据此构造、选择或预测竞赛解。下面只核固定物理图的裸矩阵与叶对角，
使用无除法余数的行列式与独立mod4消元，不接触求解器。
"""
from collections import Counter
def mat(h):
 n=(3**(h+1)-1)//2; k=(3**h-1)//2
 a=[[0]*n for _ in range(n)]
 for v in range(k):
  l,m,r=3*v+1,3*v+2,3*v+3
  for i,j in [(v,l),(l,m),(m,r),(r,v)]:assert a[i][j]==a[j][i]==0;a[i][j]=a[j][i]=1
 return a,k
def det(a):
 b=[row.copy() for row in a]; n=len(b);sgn=1;d=1
 for k in range(n-1):
  p=next((r for r in range(k,n) if b[r][k]),None)
  if p is None:return 0
  if p!=k:b[p],b[k]=b[k],b[p];sgn=-sgn
  u=b[k][k]
  for i in range(k+1,n):
   w=b[i][k]
   for j in range(k+1,n):
    num=u*b[i][j]-w*b[k][j];q,r=divmod(num,d);assert not r;b[i][j]=q
   b[i][k]=0
  d=u
 return sgn*b[-1][-1]
def rank2(rows):
 basis={}
 for x in rows:
  while x:
   p=x.bit_length()-1
   if p not in basis:basis[p]=x;break
   x^=basis[p]
 return len(basis)
def mod4(a):
 b=[[x%4 for x in r] for r in a];n=len(b);d=0
 while d<n:
  hit=next(((i,j) for i in range(d,n) for j in range(d,n) if b[i][j]%2),None)
  if hit is None:break
  i,j=hit;b[d],b[i]=b[i],b[d]
  if j!=d:
   for row in b:row[d],row[j]=row[j],row[d]
  u=b[d][d]
  for i in range(d+1,n):
   v=(u*b[i][d])%4
   if v:
    for j in range(d,n):b[i][j]=(b[i][j]-v*b[d][j])%4
  d+=1
 rem=[sum((v//2)<<j for j,v in enumerate(row[d:])) for row in b[d:]]
 return d,rank2(rem)
for h in range(1,5):
 a,k=mat(h);n=len(a);print(h,n,k,'A',mod4(a),end='; ')
 for i in range(k,n):a[i][i]=1
 print('+D',det(a),mod4(a))
