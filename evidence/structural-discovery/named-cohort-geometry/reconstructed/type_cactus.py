"""Exact fixed-clock native factorization on a noninterlacing exterior type word.
Physical task labels, costs, DAG, windows, integral 1/1000 S and R all retained.
Reference implementation for bounded local state/slack domains, not a contest solver.
"""
from bisect import bisect_left,bisect_right
from collections import defaultdict
from fractions import Fraction
from itertools import product

def native_template(n,words,starts,types,exterior_seq):
    if len(words)!=len(starts) or any(not b for b in words):raise ValueError("marked words")
    word=[None]*n;labels=dict((v,('E',t)) for v,t in types.items());last=0
    for s,block in zip(starts,words):
        if s<last or s+len(block)>n:raise ValueError("invalid ordered fixed clocks")
        for j,v in enumerate(block):
            if v in labels:raise ValueError("reused task")
            labels[v]=('M',v);word[s+j]=('M',v)
        last=s+len(block)
    if set(labels)!=set(range(n)) or len(exterior_seq)!=word.count(None):raise ValueError("incomplete labels")
    e=iter(exterior_seq);return tuple(('E',next(e)) if u is None else u for u in word),labels

def no_alternation(w):
    arcs=[];last={}
    for j,t in enumerate(w):
        if t in last:arcs.append((last[t],j))
        last[t]=j
    return all(not(a<c<b<d) for a,b in arcs for c,d in arcs)

def interval_peel(w):
    """Elimination sequence of an interval block; neighbor boundary has at most two distinct types."""
    w=list(w);ans=[]
    while w:
        seen={}
        for i,t in enumerate(w):
            if t in seen:seen[t][1]=i;seen[t][2]+=1
            else:seen[t]=[i,i,1]
        picked=next(((t,a,b) for t,(a,b,k) in seen.items() if b-a+1==k),None)
        if picked is None:raise ValueError("not a noncrossing partition")
        t,a,b=picked;nb={w[i] for i in (a-1,b+1) if 0<=i<len(w)};ans.append((t,tuple(sorted(nb))))
        del w[a:b+1]
    return ans

def cmp_score(a,b,Qm,B):
    """Mathematically certified sign(actual score(a)-score(b)); a,b=(C,Gm,Rm).
    Raises rather than guessing if the rational logarithm enclosure has not separated."""
    ca,ga,ra=a;cb,gb,rb=b;h=Qm+ga;k=Qm+gb
    if min(h,k)<=0:
        if h==k==0:return 0  # numerator zero: both native scores zero (ordinary nonzero denominator)
        return 1 if h>0 else -1
    cut=Fraction(ca-cb,B)+Fraction(ra-rb,500000)
    if h==k:return (cut<0)-(cut>0)
    if h<k:return -cmp_score(b,a,Qm,B)
    if cut<=0:return 1
    z=Fraction(h-k,h+k);z2=z*z;s=Fraction(0);power=z
    for j in range(96):
        s+=2*power/(2*j+1);power*=z2
        if s>cut:return 1
        if s+2*power/((2*j+3)*(1-z2))<cut:return -1
    raise ArithmeticError("unseparated finite logarithm enclosure")

def prune(mp):
    """At identical original fee, keep only the nondominated quality/risk staircase."""
    best={};out={}
    for d,g in sorted(mp,key=lambda k:(k[0],-k[1])):
        r,tr=mp[d,g]
        if d not in best or r<best[d]:best[d]=r;out[d,g]=(r,tr)
    return out

class TypeCactus:
 def __init__(self,w,edges,template,types,O,p,q,L0,S,R,max_states=50000):
    n=self.n=len(w);self.w=tuple(w);self.edges=tuple(edges);self.O=tuple(O);self.p=tuple(p);self.q=tuple(q);self.L0=L0;self.S=S;self.R=R;self.valid=False
    if not n or len(template)!=n or set(types)!=set(range(n)) or len(O)!=n or len(p)!=n or len(q)!=n:raise ValueError("dimensions")
    id={};self.word=word=tuple(id.setdefault(t,len(id)) for t in template);k=self.k=len(id)
    if not no_alternation(word):raise ValueError("crossing types; exact cactus factorization does not apply")
    if any(t not in id for t in types.values()):return
    self.owner=owner=[id[types[v]] for v in range(n)];occ=[[] for _ in range(k)];memb=[[] for _ in range(k)];self.slot=at=[]
    for i,t in enumerate(word):at.append((t,len(occ[t])));occ[t].append(i)
    for v,t in enumerate(owner):memb[t].append(v)
    if any(len(i)!=len(j) for i,j in zip(occ,memb)):return
    self.occ=occ;self.members=memb;self.order=interval_peel(word)
    L=[a for a,b in w];H=[b for a,b in w];pr=[[] for _ in range(n)]
    for u,v in edges:
        i,j=owner[u],owner[v]
        if i==j:pr[v].append(u);continue
        a=bisect_left(occ[i],occ[j][-1])-1;b=bisect_right(occ[j],occ[i][0])
        if a<0 or b>=len(occ[j]):return
        top=occ[i][a];low=occ[j][b]
        if top>=low:raise AssertionError("a noncrossing type pair had two separation cuts")
        H[u]=min(H[u],top);L[v]=max(L[v],low)
    if any(a>b for a,b in zip(L,H)):return
    self.states=states=[]
    for t,group in enumerate(memb):
        pos=occ[t];states.append([]);have=set();current=[]
        def rec(j):
            if j==len(group):
                states[t].append(tuple(current))
                if len(states[t])>max_states:raise RuntimeError("exact local state limit exceeded")
                return
            for v in group:
                if v not in have and L[v]<=pos[j]<=H[v] and all(a in have for a in pr[v]):
                    have.add(v);current.append(v);rec(j+1);current.pop();have.remove(v)
        rec(0)
        if not states[t]:return
    cumO=[sum(O[v] for v in a) for a in memb];cumP=[sum(p[v] for v in a) for a in memb];coO=[[0]*len(a) for a in memb];coP=[[0]*len(a) for a in memb]
    base=L0*sum(p)+sum(o*z for o,z in zip(O,q))
    for i in range(k):
      for j in range(i):
        a,b=(i,j) if occ[i][0]<occ[j][0] else (j,i)
        if occ[a][-1]<occ[b][0]:base+=cumO[a]*cumP[b];continue
        cut=bisect_left(occ[a],occ[b][0]);assert cut and cut<len(occ[a]) and occ[b][-1]<occ[a][cut]
        for z in range(cut):coO[a][z]+=cumP[b]
        for z in range(cut,len(occ[a])):coP[a][z]+=cumO[b]
    self.const=base;inside=[[] for _ in range(k)];seams=defaultdict(list)
    for (t,j),(s,l) in zip(at,at[1:]):
        if t==s:inside[t].append((j,l))
        else:seams[tuple(sorted((t,s)))].append((t,j,s,l))
    self.local=local=[]
    for t,sts in enumerate(states):
        A=[]
        for a in sts:
            pref=0;cost=0;g=0;r=0
            for j,v in enumerate(a):cost+=pref*p[v]+coO[t][j]*O[v]+coP[t][j]*p[v];pref+=O[v]
            for i,j in inside[t]:g+=S(a[i],a[j]);r+=R(a[i],a[j])
            A.append((cost,g,r))
        local.append(A)
    self.pair=pair={}
    for (i,j),terms in seams.items():
        tab={}
        for x,a in enumerate(states[i]):
          for y,b in enumerate(states[j]):
            g=r=0
            for t,z,s,l in terms:
                u,v=(a[z],b[l]) if t==i else (b[z],a[l]);g+=S(u,v);r+=R(u,v)
            tab[x,y]=(g,r)
        pair[i,j]=tab
    self.mins=[min(v[0] for v in t) for t in local];self.floor=base+sum(self.mins);self.valid=True
 def reconstruct(self,choices):
    if len(choices)!=self.k:raise ValueError("one independent local state per type")
    return tuple(self.states[t][choices[t]][j] for t,j in self.slot)
 def raw(self,pi):
    if len(pi)!=self.n or set(pi)!=set(range(self.n)):raise ValueError("not a permutation")
    pos={u:i for i,u in enumerate(pi)}
    if any(self.owner[v]!=self.word[t] or not self.w[v][0]<=t<=self.w[v][1] for t,v in enumerate(pi)) or any(pos[u]>=pos[v] for u,v in self.edges):raise ValueError("not native legal")
    cost=0;pref=self.L0
    for v in pi:cost+=pref*self.p[v]+self.O[v]*self.q[v];pref+=self.O[v]
    return (cost,sum(self.S(u,v) for u,v in zip(pi,pi[1:])),sum(self.R(u,v) for u,v in zip(pi,pi[1:])))
 def separated_fee_witness(self):
    if not self.valid:return None
    x=[min(range(len(v)),key=lambda s:v[s][0]) for v in self.local];pi=self.reconstruct(x)
    assert self.raw(pi)[0]==self.floor;return pi
 def solve(self,cap,Qm,Bnorm=None):
    """Finite exact non-linear optimum; ordinary score's denominator is fixed across this domain.
    Values G and risk are in thousandths, true original hard cap is integral cap.
    Optional Bnorm retains the same scoring function in controlled relaxed-cap comparisons."""
    if Qm<0 or cap<=0:raise ValueError("positive budget and nonnegative base quality")
    if not self.valid or self.floor>cap:return None
    D=cap-self.floor;Bnorm=cap if Bnorm is None else Bnorm;k=self.k;states=self.states
    rank={t:i for i,(t,_) in enumerate(self.order)};buckets=[[] for _ in range(k)]
    for (t,s),tab in self.pair.items():
        u=min((t,s),key=rank.__getitem__)
        buckets[u].append(((t,s),{key:{(0,g):(r,None)} for key,(g,r) in tab.items()}))
    peak=0;profiles=0;combo=0;root=None
    for u,nb in self.order:
        fac=buckets[u];others={v for scope,_ in fac for v in scope if v!=u}
        if others!=set(nb):raise AssertionError("elimination interface differs from the surviving physical word")
        C=(u,)+nb;idx={t:i for i,t in enumerate(C)};spec=[([idx[v] for v in scope],table) for scope,table in fac];msg={}
        for border in product(*(range(len(states[v])) for v in nb)):
            choices={}
            for si,(cu,gu,ru) in enumerate(self.local[u]):
                du=cu-self.mins[u]
                if du>D:continue
                context=(si,)+border;P={(du,gu):(ru,())}
                for sel,F in spec:
                    H=F[tuple(context[z] for z in sel)];out={}
                    for (da,ga),(ra,tra) in P.items():
                        for (db,gb),(rb,trb) in H.items():
                            d=da+db
                            if d>D:continue
                            key=(d,ga+gb);r=ra+rb;combo+=1
                            if key not in out or r<out[key][0]:out[key]=(r,tra if trb is None else tra+(trb,))
                    P=prune(out) if len(out)>4 else out
                    if not P:break
                for key,(r,tr) in P.items():
                    if key not in choices or r<choices[key][0]:choices[key]=(r,(u,si,tr))
            msg[border]=prune(choices);peak=max(peak,len(msg[border]));profiles+=len(msg[border])
        if nb:
            target=min(nb,key=rank.__getitem__);buckets[target].append((nb,msg))
        else:root=msg[()]
    def write(tr):
        work=[tr];ans=[None]*k
        while work:
            u,s,child=work.pop()
            if ans[u] is not None:raise AssertionError("duplicate type state")
            ans[u]=s;work.extend(child)
        if any(v is None for v in ans):raise AssertionError("omitted type state")
        return self.reconstruct(ans)
    if not root:return None
    best=None;maxG=None
    for (d,g),(r,tr) in root.items():
        triple=(self.floor+d,g,r)
        if best is None or cmp_score(triple,best[0],Qm,Bnorm)>0:best=(triple,tr)
        if maxG is None or (g,-r,-d)>(maxG[0][1],-maxG[0][2],self.floor-maxG[0][0]):maxG=(triple,tr)
    pi=write(best[1]);mx=write(maxG[1]);assert self.raw(pi)==best[0] and self.raw(mx)==maxG[0]
    return dict(triple=best[0],word=pi,max_quality_triple=maxG[0],max_quality_word=mx,
                floor=self.floor,slack_cap=D,root_labels=len(root),peak_labels=peak,message_labels=profiles,combined_feasible_labels=combo,
                root_frontier=[(self.floor+d,g,r) for (d,g),(r,_) in root.items()])
