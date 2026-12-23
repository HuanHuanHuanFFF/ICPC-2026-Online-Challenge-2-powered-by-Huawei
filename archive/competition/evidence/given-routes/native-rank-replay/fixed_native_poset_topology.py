# -*- coding: utf-8 -*-
"""
两张既有原图：前后偏序复形的完整（未悬挂）同伦型

不是说两道调度问题的可行答卷空间可缩。下列对象只含原生DAG：把原实名作顶点，有
先后可比关系就连边，每一组两两可比的任务张成整个单形。它是原偏序的序复形K。
位置窗、预算、分数和求解器都不介入；本证既不读取也不生成任何完整排列。

    原图                 K 的实际同伦型（每个系数表示在一点楔合的球面数）
    chain-braid-02       S³ ∨ S⁴ ∨ 3 S⁵ ∨ S⁶
    risk-coupled-02      29 S⁵ ∨ 37 S⁶ ∨ 324 S⁷ ∨ 886 S⁸ ∨ 1453 S⁹ ∨ 600 S¹⁰ ∨ 60 S¹¹

上一份 fixed_native_order_complex.py 以模2边界映射得到对应Betti数；相同Betti数不能
推出这个定理，本证不读取或计算那些边界映射。新定理还给整数同调无挠；正次数普通
上同调类的杯积总为零（任交换系数环）；连通阶分别恰为2和4，首个非平凡同伦群分别
π₃=ℤ、π₅=ℤ²⁹。‘球面楔’指同伦等价，不是逐单形同构、不是各个高阶同伦群均无挠，
更不是对其他原图或真实分数的结论。

中心证书。463名图按下述闭邻域折叠后还剩48名，原名23闭星外恰是互不可比的
265,314,351,458；441名图甚至不用先折叠，原名39闭星已有437名，星外恰是互不可比的
122,273,345,410。各外名v所附的原物是它与星的公共链接L_v。后图的四个L_v全都只含
共同前驱，分别有315、317、264、350名。星内共区是一个实在的锥。压缩整个星以后，
每个v的锥底L_v成为同一个点；没有两个外名可一起组成单形，故**原空间**本身已是
这些ΣL_v的楔和。没有从ΣK的同伦型擅自消去一次悬挂。较小图原封输入有680条弧；
较大图2099条。两份输入的完整原始字节及压缩父包的SHA256均在下面锁定。

归纳中只主张 P(T)：对所到达的非空诱导旗复形，其一次悬挂ΣT是有限球面楔。
用多项式P_T(t)的d次系数记其中(d+1)维球面重数；空多项式表示那次悬挂可缩，
不是说任意这样的T自己可缩。空输入仅用t⁻¹作乘法单位的形式记号。每种有限归约：

  • 闭邻域N[v]⊆N[w]，则w是v链接中的锥点；把v送w、固定其余顶点所得单纯映射
    与恒等相邻（逐面像的并仍是面）。因此删去v前后同伦等价。一个v的整个链接若能
    经这种删除缩到1点，锥在可缩子复形上的附加也不改变同伦型，不需v与单一全局锥点相邻。
  • c个非空互不相连的分量，悬挂后除各分量悬挂外恰多c−1个一维圆。可在每个悬挂
    选一条连接南北极的子弧；这些子弧先构成有两端c条边的图，或反复用两点粘合公式。
  • 图的补图若分成不交的若干连通块，则原旗复形恰为其诱导复形的join。非空有限
    CW复形任选顶点作基点，X*Y ≃ Σ(X∧Y)；故Σ(X*Y) ≃ (ΣX)∧(ΣY)，不要求两个
    因子连通。具体把X*{y₀}和{x₀}*Y组成的可缩子复形（两锥沿一条线段粘合）
    压成点便得到首个等价。分次多项式于是为 t P_X P_Y。此处不宣称X或Y本身是球楔。
  • 若r的可比闭星外为互不相邻的集合O，且当前复形连通，则前述中心论证给实际
    K ≃ ⋁_{v∈O} ΣL_v，因而 P_K=t ∑P_{L_v}。各L_v非空，否则v是单独分量。
  • 若v、w不相邻而开邻域N(v)⊆N(w)，则链接嵌入K−v包含在w的闭星，零伦。
    K由K−v沿这张链接附锥，故 K ≃ (K−v)∨Σ link(v)。原图若连通，删除v仍连通，
    因v的全部邻点都可经w相接。于是 P_K=P_{K−v}+t P_link。
  • 连通且无三元链时没有三角面，其实际同伦型是E−V+1个圆的楔和。
以上仅用有限CW对的余纤维和初等复形运算，参见Allen Hatcher, Algebraic Topology,
Chapter 0（尤其Proposition 0.17及相邻的mapping cone例），
https://pi.math.cornell.edu/~hatcher/AT/AT-doublepage.pdf 。所有具体子集、包含条件、
连接性、原名中心及逐块多项式由下列轻量整数检查直接复算；没有根据一个模2秩反猜球面。
这是一份固定旧数据的纸证加可执行核验，未作Lean形式认证。

复核：python3 -B fixed_native_poset_topology.py /path/to/fixed-native-replay.tar.gz
父包在 evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part*
（若分片则按原顺序合并）；只取两个旧 inputs/*.in 成员。没有外部依赖。
"""
from __future__ import annotations
import collections as co, functools, hashlib, pathlib, sys, tarfile

PARENT = '8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede'
SPECS = [
    ('dev-chain-braid-02',463,680,'a2b92303383a235cef7cce95604d066ccd979aeb174c2e2db6202aed9f846f78'),
    ('dev-risk-coupled-02',441,2099,'a451be1bd88021e5de584df94c1cd06a0e36d597dae64805d3094a1882d4200d')]
def ids(x):
    while x:
        v=x&-x; yield v.bit_length()-1;x-=v

def polyadd(a,b,shift=0):
    ans=co.Counter(dict(a));ans.update({d+shift:c for d,c in b});return tuple(sorted((d,c) for d,c in ans.items() if c))
def polymul(a,b):
    ans=co.Counter()
    for i,p in a:
        for j,q in b:
            ans[i+j+1]+=p*q
    return tuple(sorted((d,c) for d,c in ans.items() if c))
def read(tf,name,n,m,sha):
    raw=tf.extractfile('inputs/'+name+'.in').read()
    assert hashlib.sha256(raw).hexdigest()==sha
    lines=raw.splitlines();assert int(lines[0].split()[0])==n and int(lines[1+3*n])==m
    U=[0]*n;D=[0]*n
    for line in lines[2+3*n:2+3*n+m]:
        x,y=[int(q)-1 for q in line.split()]
        assert x!=y and not(U[x]>>y&1)
        U[x]|=1<<y
    for y in range(n):
        for x in range(n):
            if U[x]>>y&1:U[x]|=U[y]
    for x,row in enumerate(U):
        assert not(row>>x&1)
        for y in ids(row):D[y]|=1<<x
    return D,U

class Cert:
    def __init__(self,D,U):
        self.D=D;self.U=U;self.g=[a|b for a,b in zip(D,U)]
        self.ng=[g|1<<x for x,g in enumerate(self.g)];self.ic=[~g for g in self.ng]
        self.I=(1<<len(D))-1;self.count=co.Counter();self.unknown=set()
    @staticmethod
    def components(G,S):
        out=[]
        while S:
            f=S&-S;s=f;S^=f
            while f:
                e=0
                for v in ids(f):e|=G[v]
                f=e&S;s|=f;S^=f
            out.append(s)
        return out
    @functools.lru_cache(None)
    def strong(self,S):
        T=S
        while True:
            for v in ids(T):
                A=self.g[v]&T
                if any(not(A&~self.ng[w]) for w in ids(A)):
                    T^=1<<v;break
            else:return T
    @functools.lru_cache(None)
    def signature(self,S):
        # empty has a single reduced homology generator in degree -1 for the identity join convention.
        if not S:return ((-1,1),)
        if S&(S-1)==0:return ()
        T=self.strong(S)
        if T!=S:
            self.count['strong']+=1
            return self.signature(T)
        K=self.components(self.g,S)
        if len(K)>1:
            self.count['union']+=1; r=((0,len(K)-1),)
            for t in K:
                a=self.signature(t)
                if a is None:return None
                r=polyadd(r,a)
            return r
        J=self.components(self.ic,S)
        if len(J)>1:
            self.count['join']+=1;r=((-1,1),)
            for t in J:
                a=self.signature(t)
                if a is None:return None
                r=polymul(r,a)
            return r
        # Connected triangle-free complexes already are graphs.
        if not any((self.U[v]&S) and (self.D[v]&S) for v in ids(S)):
            d=1-S.bit_count()+sum((self.U[v]&S).bit_count() for v in ids(S))
            assert d>=0;self.count['circle']+=1
            return ((1,d),) if d else ()
        for x in sorted(ids(S), key=lambda v:(S&self.ic[v]).bit_count()):
            O=S&self.ic[x]
            if all(not(self.g[y]&O) for y in ids(O)):
                self.count['star']+=1;r=()
                for y in ids(O):
                    s=S&self.g[x]&self.g[y]
                    assert s # S connected, O independent
                    a=self.signature(s)
                    if a is None:return None
                    r=polyadd(r,a,1)
                return r
        for v in ids(S):
            A=S&self.g[v]
            if any(not(A&~self.g[w]) for w in ids(S&self.ic[v])):
                self.count['dom']+=1
                h=self.signature(S^(1<<v));a=self.signature(A)
                if h is None or a is None:return None
                return polyadd(h,a,1)
        # A vertex with a collapsible link can be removed.
        for v in ids(S):
            A=S&self.g[v];T=self.strong(A)
            if T and T&(T-1)==0:
                self.count['link']+=1;return self.signature(S^(1<<v))
        self.unknown.add(S);return None

def main(path):
    assert hashlib.sha256(path.read_bytes()).hexdigest()==PARENT
    with tarfile.open(path) as t:
        for spec in SPECS:
            name,n,*_=spec
            D,U=read(t,*spec)
            c=Cert(D,U); r=(23 if n==463 else 39)-1
            S=c.strong(c.I) if n==463 else c.I
            assert S.bit_count()==(48 if n==463 else 441) and S>>r&1
            assert len(c.components(c.g,S))==1
            O=S&c.ic[r]; outside=[v+1 for v in ids(O)]
            assert outside==([265,314,351,458] if n==463 else [122,273,345,410])
            assert all(not(c.g[v]&O) for v in ids(O))
            per={}; total=()
            for v in ids(O):
                L=S&c.g[r]&c.g[v]
                assert L
                if n==441:assert L==D[r]&D[v] and not(U[r]&U[v])
                p=c.signature(L)
                assert p is not None
                per[v+1]=p
                total=polyadd(total,p,1)
            if n==463:
                assert per=={265:((2,1),(4,1)),314:(),351:((3,1),),458:((4,2),(5,1))}
                expected=((3,1),(4,1),(5,3),(6,1))
            else:
                assert per=={122:((4,8),(5,7),(6,81),(7,175),(8,325),(9,60)),
                             273:((4,11),(5,11),(6,126),(7,300),(8,541),(9,61)),
                             345:((5,12),(6,50),(7,88),(8,72),(9,30)),
                             410:((4,10),(5,7),(6,67),(7,323),(8,515),(9,449),(10,60))}
                assert [(S&c.g[r]&c.g[v]).bit_count() for v in ids(O)]==[315,317,264,350]
                expected=((5,29),(6,37),(7,324),(8,886),(9,1453),(10,600),(11,60))
            assert not c.unknown and total==expected
            print(name, 'center',r+1,'outside',outside,'actual wedge',total,'verified rules',dict(sorted(c.count.items())))
            c.signature.cache_clear();c.strong.cache_clear()

if __name__=='__main__':main(pathlib.Path(sys.argv[1]))
