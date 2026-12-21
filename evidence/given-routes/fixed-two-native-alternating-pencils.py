#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
# 两张原始500名表：删一个坐标有124,500个例外，删两个反而没有例外

**只谈原表上的交替双线性型。** 固定自有旧输入 `01-chain-braid.in`、`03-fee-front.in`；两图分别成立，不把它们混成一张。对原质量、风险两张表分别用整数毫单位取有向差 `D=M−Mᵀ`；把它们限制在实名零和空间 `V={x∈C⁵⁰⁰: Σxᵢ=0}`，记作 A、B。方向是整个复射影直线上的标量比，有限图记为 B−zA（∞ 对应 A），并不是实际计分系数。零矩阵的标量对不在此列。

**锐结论（每张图）。**
1. **不删名字**：每个非零组合秩都恰为498，根线唯一；没有例外复方向。所有根线在一个250维空间 U 内形成249次有理正规曲线，即适当换坐标后为 `[s²⁴⁹:s²⁴⁸t:…:t²⁴⁹]`。任意不同的250个方向已有250条独立根线。U 是两张交替型唯一的250维共同全迷向空间，即两型在 U×U 上恒为零，不是说 U 都在两型的核里。
2. **删一名 i** 指限制到 `Hᵢ=V∩{xᵢ=0}`。对每个 i 恰有249个互异复方向使此498维限制从满秩降至496；它们既非两份原表的纯方向，也不与任何其他名字的249个方向重合。在整张图上合计 **124,500 个互异的例外方向**，其中至少500个不同的实方向。没有断言实数例外恰有500个，亦不声称它们的符号或实际计分含义。
3. **删任意两个不同名字**：全部124,750种删法，对全部复方向，余下497维上均恰秩496，无例外。在某个名字恰好退化的方向，换另一名先删就恢复了论证。上述单、双删均指同一原交替型的坐标限制，不是提交删过任务的新算例。

4. **两图作为有理数域上的有序型对同时合同，但标着实名坐标时不合同**。存在同一个有理线性换基把01的 A、B 分别精确变成03的 A、B，不须更动两个型的顺序或系数。反之，绝无同时保留500个坐标超平面（即使允许任意重标名次）的这种同构。甚至只对质量型也不行。

旧 `evidence/given-routes/native-500-oriented-ranks.md`（7,543 B，Git blob `9f2daeeb87cfa70a7cbe3bf0321fcb0c54ed01a9`）只分开证明了纯 A、纯 B 的秩、单名/双名删除及两根线不同。那些端点事实不能推出上述结论。本结论也不来自原始图的偏序、矩阵幂、收益表不可约性或以前的计分“pencil”。

## 从有限整数证书到所有复数方向

取 `vᵢ=eᵢ−e₅₀₀`（i=1,…,499）为 V 的整基，某一原有向差 D 变成 `Dᵢⱼ−Dᵢ,₅₀₀−D₅₀₀,ⱼ`。对499阶交替矩阵 `B−zA`，它的符号互补主 Pfaffian 向量 F(z) 有499个坐标，各为次数至多249的整系数多项式；物理第500坐标是前499个之和的相反数。射影齐次化后有以下基本恒等式：F 非零恰好等于秩498，此时它张成核。一个解释是把交替型的第249次外积借定向视为一个向量（与 F 只差固定常数）；在交替型的互相正交二维块基中，恰有249块时只剩下的那条根线，块更少时外积为零。在所用两素域特征均大于249，同样成立。

在素域 p=67,108,859 中构造次数至多249的具名向量多项式 b(z)；构造法本身不须信任。逐项用**原**两个型验证 `B b₀=0, B bⱼ=A bⱼ₋₁ (1≤j≤249), A b₂₄₉=0`。检查 A 的固定498阶主子式非零；故在函数域 Fₚ(z) 原矩阵的秩498，b 与模 p 的 F 成比例。随后证明各 bᵢ 都恰249次、无重根、两两互素，故 b 的所有坐标公因式为1。若 F=c(z)b，则把 c 写作既约分式立即知分母为常数；由两边度数上界和 F≠0，分子也是非零常数。因此这些验算确实落在原整 Pfaffian 上，而非某个偶然得到的替代曲线。

对每个名字的 bᵢ 与其导数、以及124,750组成对 bᵢ,bⱼ，在该素域中各自求得 gcd=1；所用多项式的最高项、常项全部非零。原整 Fᵢ 的次数相同、对应的两个结式因此模 p 非零，故在 C 上同样没有重根或共同根。纯 B（z=0）与纯 A（z=∞）均无根。每个 Fᵢ 是实系数奇次多项式，故至少有一实根；两两不重才允许把它们相加得到500个不同实方向。在任意方向不可能所有坐标一起为零，从而所有组合确实都有秩498。

500×250 的 b 系数矩阵取前250行，其行列式模 p 在两图均非零（下表），所以整数 F 的250个齐次系数向量线性无关。这正给出 1 的有理正规曲线；任取250不同点用 Vandermonde 行列式，包含∞时以最高项代替相应行。对两个不同方向的根向量，各向量分别在自己那个型中与另一向量配对为零，解两个独立标量方程即知它们在 A、B 中分别配对为零。同方向由交替性。故它们的张成 U 共同全迷向；而任何250维共同全迷向空间必须包含每个型的根线，不然它在模去根线的498维非退化空间里仍有250维全迷向，违反最多249维的维数界。由此 U 唯一，没有共同的非零根向量。

对任意方向若根线不在 Hᵢ 内，则 V 为 Hᵢ 与根线的直和，Hᵢ 上非退化；若在其中，模去根线后 Hᵢ 成为498维非退化空间的超平面，超平面与其辛正交补恰交于一条直线，故原 Hᵢ 上根空间恰2维。奇数次的互素坐标结论即给出 2。任取 i≠j 的同一方向，至少一个坐标不零，先删这个名字得到498维非退化型。再删第二名是其超平面，秩恒496，故 3。没有用任一新任务排列、解或行为读数。

## “不带实名相同、带实名不同”的证明

写 F(z)=Σuₖzᵏ，0≤k≤d=249。它们是有理数域上的独立向量；原矩阵恒等式给 Bu₀=0、Buᵢ=Auᵢ₋₁、Au_d=0。独立的 d 个线性形式 Au₀,…,Au_{d−1} 都在 U 上消失，恰构成 U 的零化子的基。故能在有理数域选 w₁,…,w_d 满足 A(wⱼ,uᵢ₋₁)=δⱼᵢ。相应 B(wⱼ,uᵢ)=δⱼᵢ。U×U 上原已全零。只剩 w 两两的配对可能因图而异。

换 wⱼ 为 wⱼ+Σₖcₖⱼuₖ，不影响以上配对。两型在 W×W 上的改变，逐对为 c_{i−1,j}−c_{j−1,i} 和 c_{i,j}−c_{j,i}（1≤i,j≤d）。这两个反对称表**可同时任意指定**：线性映射有 d(d+1) 个未知量，它的核恰是 c 的2d条反对角线分别常数。确实，两组对称条件合用给 c_{k,j}=c_{j−1,k+1}=c_{k+1,j−1}（k<d,j>1），反之逐反对角线常值显然成立。故像维 d(d−1)，正是两张 d 阶反对称表的维数和。取对应负值即可令两个 W×W 配对同时归零。至此两图的有理基中 A、B 都是同一对只有上述相邻两排 δ 的标准表。如不保留实名，两图的这对裸型确实一样；不需要解出或发布换基矩阵。

反向，若同构能置换所有 Hᵢ，其对偶必把500个坐标线性形式分别送到一个重排后的标量倍。它们在 V 上的唯一线性关系是总和为0，故500个标量其实都相同，即此同构只是整体缩放乘实名重排。对任何三名字 {i,j,k}，在仅支撑这三名且零和的二维空间上，A 是否恒零由 Dᵢⱼ+Dⱼₖ+Dₖᵢ 是否为零判定。这样的原实名三元组数不能随上述同构改变。原表整数穷点 20,708,500 个无序三名组，质量型在01和03分别为 **206、124**，风险型分别为 **11,251、11,257**。所以对任一单张对应表，实名超平面保留都已不可能。这里不主张还禁止任意交叉混合 A/B 再重新比较。

## 可复核的证书

| 已存原图 | det A 固定498主块 mod p | det K 固定249子式 mod p（仅构造证书用） | 250系数子式 mod p | 独立250个核线子式 mod 65,519 |
|---|---:|---:|---:|---:|
|01-chain-braid|33918614|45188523|7807891|18859|
|03-fee-front|10770619|11794915|52576031|30524|

在较小的另一素数16,777,213上，01有一对坐标多项式发生模素数碰撞，故**不能用那个素数单独定案**。这不是特征零中的反例；67,108,859上的完整非零结式证书已排除。没有推广到所有有限域。

两条独立复核：(a) 另一份 C++ 从原十进制表重读，在65,519域直接对 A+tB 的 t=0,…,249 分别行消元，逐个回代原表，原坐标中250条根线的250阶子式为表中最后一列，完全不依赖构造 b 的递推；只用这列与外积次数，也已单独证得 1 的曲线和恒秩。(b) 不重复两两 gcd：把500个首一坐标多项式全部相乘得124,500次 P，在原素域用独立乘积/余数树分别验 `gcd(bᵢ,P′)=1` 共500项（SymPy 标准多项式 gcd）。两图全部通过；这单独证 P 无重根，等价于各分量自身无重根且互不交，不是随机抽查。

两份原图的原始 SHA256 及字节数：
- 01：3,038,764 B，`dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba`。
- 03：3,238,167 B，`6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8`。

来源为旧24图归档；主树 `evidence/given-routes/endpoint-recurrence/far-priority-fee-ledger.tar.gz` 的 Git blob `202cf18ef4b50e2ab341b9697b6ac02dad2760c5`，内件 `fixed/frozen-endpoints.tar.gz` 的 SHA256 `df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a`。本次直接读取前已落盘且原 SHA 相同的两份完整原输入，只以两张表做代数，未重生输入。原矩阵对角是否为零不影响有向差。未读任何解词或参赛版本，不涉及分数、筛选、状态降维、路径或比赛求解。

独立原件内运行说明：`python3 -B fixed-two-native-alternating-pencils.py /path/to/01-chain-braid.in /path/to/03-fee-front.in [--bulk]`。需要 Python、NumPy、C++17；`--bulk` 另需 SymPy，启用全乘积导数的第二种检查。所有计算均是固定原件的证书验算。
"""
from pathlib import Path
from hashlib import sha256
from functools import lru_cache
import numpy as np, sys, math, json
expected={'01-chain-braid.in':'dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba','03-fee-front.in':'6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8'}
@lru_cache(None)
def milli(w):
    a,_,b=w.partition(b'.');assert len(b)<=3
    return 1000*int(a)+int((b+b'000')[:3])
def inv(a,p):
    m=len(a); T=np.hstack([a.copy()%p,np.eye(m,dtype='int64')]);det=1
    for j in range(m):
        nz=np.flatnonzero(T[j:,j])
        if not len(nz):return None,0
        k=j+int(nz[0])
        if k!=j:T[[k,j]]=T[[j,k]];det=-det
        d=int(T[j,j]);det=det*d%p;row=(T[j,j:]*pow(d,-1,p))%p
        mult=T[:,j,None].copy();T[:,j:]=(T[:,j:]-mult*row)%p;T[j,j:]=row
    assert np.array_equal(a@T[:,m:]%p,np.eye(m,dtype='int64'))
    return T[:,m:],det
def det(a,p):
    T=a.copy()%p;m=len(T);f=1
    for j in range(m):
        nz=np.flatnonzero(T[j:,j])
        if not len(nz):return 0
        k=j+int(nz[0])
        if k!=j:T[[k,j]]=T[[j,k]];f=-f
        d=int(T[j,j]);f=f*d%p
        if j+1<m:
            l=(T[j+1:,j,None]*pow(d,-1,p))%p
            T[j+1:,j+1:]=(T[j+1:,j+1:]-l*T[j:j+1,j+1:])%p
    return int(f)
def read(path):
    raw=path.read_bytes()
    assert sha256(raw).hexdigest()==expected[path.name]
    lines=raw.splitlines();n=int(lines[0].split()[0]); assert n==500
    res=[]
    for k in range(2):
        orig=np.asarray([[milli(x) for x in l.split()] for l in lines[n+1+k*n:n+1+(k+1)*n]],dtype='int64')
        assert orig.shape==(500,500)
        d=orig-orig.T
        q=d[:-1,:-1]-d[:-1,-1,None]-d[None,-1,:-1]
        assert not np.any(q+q.T)
        res.append(q)
    return res

import struct
P=67108859
assert all(P%k for k in range(2,math.isqrt(P)+1)) and 500*(P-1)**2 < 2**63
def divisors(A,B):
    p=P; m=498; d=249
    N=A[:-1,:-1]%p
    Z,detN=inv(N,p);assert detN
    r=np.r_[-(Z@(A[:-1,-1]%p))%p,1]
    assert not np.any(A@r%p)
    T=Z@(B[:-1,:-1]%p)%p
    h=Z@(B[:-1,:]@r%p)%p
    K=[h];c=h
    for i in range(d):
        c=T@c%p;K.append(c)
    KK=np.array(K[:d]).T.copy(); U,detK=inv(KK[:d,:],p);assert detK
    a=U@K[d][:d]%p
    assert not np.any((KK@a-K[d])%p)
    # q(z)=z^d - sum a_i z^i; b(z)=r q(z)+adj(zI-T|K)h in the original 499-coordinate basis.
    q=np.r_[-a%p,1]
    b=r[:,None]*q[None,:]%p
    w=h.copy()
    for j in range(d):
        b[:m,d-1-j]=(b[:m,d-1-j]+w)%p
        if j+1<d:w=(T@w+q[d-1-j]*h)%p
    # Verify every coefficient of (B-zA)b(z)=0 directly in the original integer tables.
    y=B@b%p;v=A@b%p
    assert not np.any(y[:,0]) and not np.any(v[:,-1]) and not np.any((y[:,1:]-v[:,:-1])%p)
    b=np.vstack((b,-b.sum(axis=0)%p))
    assert b.shape==(500,250) and b.dtype==np.dtype('int64')
    assert np.all(b[:,d]) and np.all(b[:,0])
    return b,detN,detK

def trim(a):
 while a and a[-1]==0:a.pop()
 return a
def mul(a,b):
 if not a or not b:return []
 n=len(a)+len(b)-1;w=(min(len(a),len(b))*(P-1)**2).bit_length()//8+1
 def pack(t):return int.from_bytes(b''.join(v.to_bytes(w,'little') for v in t),'little')
 prod=(pack(a)*pack(b)).to_bytes(n*w,'little')
 return [int.from_bytes(prod[i:i+w],'little')%P for i in range(0,n*w,w)]
def invser(a,n):
 # inverse of a modulo x^n by exact doubling; constant may be arbitrary nonzero
 g=[pow(a[0],-1,P)]
 while len(g)<n:
  w=min(2*len(g),n); u=mul(a[:w],g)[:w]; u+= [0]*(w-len(u))
  u=[(2-u[0])%P]+[(-v)%P for v in u[1:]]
  g=mul(g,u)[:w]
 return g
def rem(f,g):
 if len(f)<len(g):return f
 k=len(f)-len(g)+1; gr=g[::-1]; q=mul(f[-k:][::-1],invser(gr,k))[:k][::-1]
 prod=mul(q,g)
 assert len(prod)==len(f)
 assert prod[len(g)-1:]==f[len(g)-1:]
 return trim([(x-y)%P for x,y in zip(f[:len(g)-1],prod)])
def run(path):
 packed=path.read_bytes()
 assert len(packed)==500*250*4
 a=list(struct.unpack('<125000I',packed)); assert max(a)<P
 tree=[[a[250*i:250*i+250] for i in range(500)]]
 for r in tree[0]:
  assert len(r)==250 and r[-1] and r[0]
  d=pow(r[-1],-1,P)
  for j in range(len(r)):r[j]=r[j]*d%P
 while len(tree[-1])>1:
  v=tree[-1]; tree.append([mul(v[i],v[i+1]) if i+1<len(v) else v[i] for i in range(0,len(v),2)])
 prod=tree[-1][0];assert len(prod)==124501 and prod[-1]==1
 der=[j*prod[j]%P for j in range(1,len(prod))]; rems=[der]
 for l in range(len(tree)-2,-1,-1):
  rems=[rem(rems[i//2],u) for i,u in enumerate(tree[l])]
 vals=[]
 for f,r in zip(tree[0],rems,strict=True):
  from sympy.polys.galoistools import gf_gcd
  from sympy.polys.domains import ZZ
  g=gf_gcd(f[::-1],r[::-1],P,ZZ);vals.append(len(g)-1)
  # The monic constant gcd must be literally one.
  if len(g)==1: assert g==[1]
 def sha(a):return sha256(struct.pack(f'<{len(a)}I',*a)).hexdigest()
 print(path.name,'coeffs',sha256(packed).hexdigest(),'product',sha(prod),'derivative',sha(der),'row gcd degree counts',{s:vals.count(s) for s in set(vals)},flush=True)
 assert all(d==0 for d in vals)

CC_DIRECT=r'''
// Read only the original two fixed tables. All t below are field scalars, never task words.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using U=uint32_t; constexpr U p=65519; // prime; p^2+p-1 < 2^32
constexpr int N=500, D=N-1, M=250;
using Row=array<U,D>; using Matrix=array<Row,D>;
static Matrix F[2],C;
static array<Row,M>L;
static U inverse(U x){U r=1;for(U a=p-2;a;a>>=1,x=x*x%p)if(a&1)r=r*x%p;return r;}
static U norm(int x){int k=x%(int)p;return U(k<0?k+(int)p:k);}
static int milli(string w){
 auto dot=w.find('.');string d=(dot==string::npos?"":w.substr(dot+1));if(d.size()>3)throw runtime_error("decimal");
 while(d.size()<3)d+="0";return 1000*stoi(w.substr(0,dot))+stoi(d);
}
void read(const char* s){
 ifstream f(s);string line;getline(f,line);istringstream tr(line);int n;tr>>n;if(n!=N)throw runtime_error("n");
 for(int i=0;i<n;i++)getline(f,line);
 static int A[N][N];
 for(int k=0;k<2;k++){
   for(auto &r:A){getline(f,line);istringstream b(line);for(auto&v:r){string w;if(!(b>>w))throw runtime_error("truncated");v=milli(w);}string extra;if(b>>extra)throw runtime_error("extra");}
   uint64_t zero=0;
   for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int e=j+1;e<N;e++)
     zero+=(A[i][j]-A[j][i]+A[j][e]-A[e][j]+A[e][i]-A[i][e]==0);
   cout<<"raw zero 3-name restrictions "<<k<<": "<<zero<<"\n";
   for(int i=0;i<D;i++)for(int j=0;j<D;j++)
      F[k][i][j]=norm(A[i][j]-A[j][i]-A[i][D]+A[D][i]-A[D][j]+A[j][D]);
 }
}
void kernel(U t,Row &x){
 for(int i=0;i<D;i++)for(int j=0;j<D;j++)C[i][j]=(F[0][i][j]+t*F[1][i][j])%p;
 array<int,D> col{}; int r=0,free=-1;
 for(int j=0;j<D;j++){
   int k=r;while(k<D && !C[k][j])k++;
   if(k==D){if(free!=-1)throw runtime_error("radical > 1");free=j;continue;}
   if(r!=k)swap(C[k],C[r]);col[r]=j;U w=inverse(C[r][j]);
   for(k=r+1;k<D;k++)if(C[k][j]){
     U v=C[k][j]*w%p;
     // p^2 >= v*C[r][i], while C[k][i]+p^2 fits unsigned 32.
     for(int i=j+1;i<D;i++)C[k][i]=(C[k][i]+p*p-v*C[r][i])%p;
     C[k][j]=0;
   }
   r++;
 }
 if(r!=D-1||free<0)throw runtime_error("kernel size"); x.fill(0);x[free]=1;
 for(int k=r-1;k>=0;k--){
   int j=col[k];uint64_t z=0;for(int i=j+1;i<D;i++)z+=uint64_t(C[k][i])*x[i];
   x[j]=((p-z%p)*uint64_t(inverse(C[k][j])))%p;
 }
 // Separate check in the two original matrices rather than the echelon copy.
 for(int i=0;i<D;i++){uint64_t u=0,v=0;for(int j=0;j<D;j++){u+=uint64_t(F[0][i][j])*x[j];v+=uint64_t(F[1][i][j])*x[j];}
  if((u%p+t*(v%p))%p)throw runtime_error("wrong nullvector");}
}
U minor(){
 U det=1;for(int j=0;j<M;j++){
   int i=j;while(i<M&&!L[i][j])i++;if(i==M)throw runtime_error("singular fixed 250-square minor");
   if(i!=j){swap(L[i],L[j]);det=det?p-det:0;}U z=L[j][j];det=det*z%p;U w=inverse(z);
   for(i=j+1;i<M;i++){U v=L[i][j]*w%p;for(int k=j+1;k<M;k++)L[i][k]=(L[i][k]+p*p-v*L[j][k])%p;}
 }return det;
}
int main(int argc,char**argv){if(argc!=2)return 2;read(argv[1]);for(U t=0;t<M;t++)kernel(t,L[t]);
 cout<<"prime "<<p<<" ; independent raw 499-coordinate kernels "<<M<<" ; determinant first 250 named coordinates "<<minor()<<"\n";}
'''
CC_GCD=r'''
// Accept only 500*250 uint32 little-endian residues for each fixed graph; read all pairs.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;
using U=uint32_t; using W=uint64_t; constexpr U p=67108859; constexpr int R=500,D=249;
using Poly=array<U,D+1>;
static Poly a[R],deriv;
static U inv(U x){U r=1;for(U v=p-2;v;v>>=1,x=W(x)*x%p)if(v&1)r=W(r)*x%p;return r;}
static int rem(Poly& f,int m,const Poly& g,int n){
    U h=inv(g[n]);
    while(m>=n){
       U c=W(f[m])*h%p;
       for(int k=0;k<n;k++)f[m-n+k]=(f[m-n+k]+W(p)*p-W(c)*g[k])%p;
       for(--m;m>=0 && !f[m];--m){}
    }return m;
}
static int gcddeg(const Poly& A,int m,const Poly& B,int n){
    Poly X=A,Y=B; Poly* x=&X,* y=&Y;
    while(n>0){int k=rem(*x,m,*y,n);m=n;n=k;swap(x,y);}
    return n==0?0:m;
}
int main(int argc,char**argv){
 if(argc!=2)return 2;ifstream f(argv[1],ios::binary);
 for(auto &z:a){for(U &v:z){unsigned char c[4];if(!f.read((char*)c,4))throw runtime_error("truncated");v=U(c[0])+(U(c[1])<<8)+(U(c[2])<<16)+(U(c[3])<<24);if(v>=p)throw runtime_error("residue");}
 if(!z[D] || !z[0])throw runtime_error("degree or root at 0");}
 if(f.get()!=EOF)throw runtime_error("extra bytes");
 int sq=0,bad=0;
 for(int i=0;i<R;i++){
     for(int j=1;j<=D;j++)deriv[j-1]=W(j)*a[i][j]%p;
     if(gcddeg(a[i],D,deriv,D-1)){sq++;}
     for(int j=0;j<i;j++)if(int d=gcddeg(a[i],D,a[j],D)){bad++;cout<<"field collision (names,degree): "<<j+1<<" "<<i+1<<" "<<d<<"\n";}
 }
 cout<<"prime "<<p<<"; 500 individual repeated-factor checks, nonconstant "<<sq<<"; 124750 distinct-row gcd checks, nonconstant "<<bad<<"\n";
 if(sq||bad)return 1;
}
'''

AUDIT={
 '01-chain-braid.in': (33918614, 45188523, 7807891, 18859,'53d78b916bbc1538c5ef91202645e3712ec4218a297000d17ff40177f47b2f56'),
 '03-fee-front.in': (10770619, 11794915, 52576031, 30524,'aaceb18f59ad3c3ed199f56ca5fc40e1a27203d85e06f269c30569f731dd1d36')}
def zeros3(M):
 # The zero-sum restriction on the coordinate plane of each three-name support.
 O=np.pad(M,((0,1),(0,1)))
 return sum(int(np.count_nonzero(np.triu(O[i,i+1:,None]+O[i+1:,i+1:]-O[i,None,i+1:]==0,1))) for i in range(500))
def main():
 import argparse, tempfile, subprocess, shutil
 ap=argparse.ArgumentParser(description='Checks only the two exact named raw inputs; makes no task order.')
 ap.add_argument('paths',nargs=2,type=Path);ap.add_argument('--bulk',action='store_true')
 ns=ap.parse_args()
 if {p.name for p in ns.paths}!=set(AUDIT):ap.error('supply both fixed named raw inputs')
 if not shutil.which('g++'):raise SystemExit('g++ required')
 if not __debug__:raise SystemExit('Run without -O to keep assertions enabled')
 assert all(65519%d for d in range(2,1+math.isqrt(65519)))
 with tempfile.TemporaryDirectory(prefix='fixed-cf-native-forms-') as temp:
  tmp=Path(temp); kernels=tmp/'kernels'; gcds=tmp/'gcds'
  for exe,code in [(kernels,CC_DIRECT),(gcds,CC_GCD)]:
   src=exe.with_suffix('.cpp');src.write_text(code,encoding='utf-8')
   subprocess.run(['g++','-std=c++17','-O3',str(src),'-o',str(exe)],check=True)
  for path in ns.paths:
   A,B=read(path); dN0,dK0,db0,di0,dig=AUDIT[path.name]
   z3=[zeros3(A),zeros3(B)]; assert z3==({"01-chain-braid.in":[206,11251],"03-fee-front.in":[124,11257]})[path.name]
   b,dN,dK=divisors(A,B); db=det(b[:250],P)
   assert dN==dN0 and dK==dK0 and db==db0
   data=b.astype('<u4').tobytes(); assert sha256(data).hexdigest()==dig
   packed=tmp/(path.name+'.coeff');packed.write_bytes(data)
   print(path.name, 'det_N, det_K, det_250 =',dN,dK,db,'polynomial SHA256 =',dig,flush=True)
   direct=subprocess.run([str(kernels),str(path)],check=True,capture_output=True,text=True).stdout.strip()
   assert int(direct.split()[-1])==di0;assert [int(l.split()[-1]) for l in direct.splitlines() if l.startswith("raw zero")]==z3;print(direct,flush=True)
   subprocess.run([str(gcds),str(packed)],check=True)
   if ns.bulk:run(packed)
if __name__=='__main__': main()
