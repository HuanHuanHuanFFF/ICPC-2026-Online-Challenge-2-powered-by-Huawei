# CHECKS 01 | source-preserving private CF2291A research record


## verify_T521.py

<!-- EXACT_SOURCE {"name":"verify_T521.py","bytes":3089,"sha256":"d958087a61c3c1c8dec658c13a6c08cb93a883fa068515a1f2dfb46566160f67"} -->
~~~~python
"""Audit an existing offline10h/evidence/t105-blind.jsonl. No solver or network."""
from collections import Counter, defaultdict
import json, sys

def decode(bins, und, coarse):
    k=len(bins); seen=set(); fixed={}; rings=[]
    for start in range(k):
        if start in seen: continue
        c=[start]; prev,u=start,min(und[start])
        while u!=start:
            c.append(u)
            prev,u=u,next((v for v in und[u] if v!=prev),prev)
        seen.update(c)
        if len(c)==2:
            fixed[c[0]],fixed[c[1]]=c[1],c[0]
        else:
            assert len(c)>=3
            rings.append(c)
    def entry(a,b):
        return ((a,b),1) if a<b else ((b,a),-1)
    rem=Counter()
    for (a,b),v in coarse.items():
        if a!=b:
            pair,sign=entry(a,b); rem[pair]+=sign*v
    cols=[]
    for c in rings:
        row=Counter()
        for x,y in zip(c,c[1:]+c[:1]):
            if bins[x]!=bins[y]:
                pair,sign=entry(bins[x],bins[y]);row[pair]+=sign
        cols.append({q:v for q,v in row.items() if v})
    left=set(range(len(rings))); chosen={}
    while True:
        owners=defaultdict(list)
        for j in left:
            for q in cols[j]: owners[q].append(j)
        found=next(((q,v[0]) for q,v in owners.items() if len(v)==1),None)
        if found is None: break
        q,j=found
        assert abs(rem[q])==abs(cols[j][q])
        s=rem[q]//cols[j][q]; chosen[j]=s;left.remove(j)
        for q,v in cols[j].items():rem[q]-=s*v
    if any(rem.values()) or any(cols[x] for x in left): raise ValueError('nonzero residual; this certificate does not close')
    unknown=sorted(left); out=[]
    for mask in range(1<<len(unknown)):
        sig={**chosen,**{j:(1 if mask>>p&1 else -1) for p,j in enumerate(unknown)}}
        f=[-1]*k
        for i,v in fixed.items(): f[i]=v
        for j,c in enumerate(rings):
            for p,x in enumerate(c): f[x]=c[(p+sig[j])%len(c)]
        assert Counter((bins[i],bins[f[i]]) for i in range(k))==coarse
        seen=set();v=0
        while v not in seen:seen.add(v);v=(f[v]+1)%k
        if v==0 and len(seen)==k: out.append(f)
    return out,len(rings),len(unknown)

def analyse(z):
    bins=z['bins']; o=z['order']; k=len(bins); assert z['width']==4 and sorted(o)==list(range(k+1)) and o[0]==0 and o[-1]==k
    truth=[-1]*k
    for a,b in zip(o,o[1:]): truth[a]=b-1
    assert sorted(truth)==list(range(k)) and all(i!=v for i,v in enumerate(truth))
    und=[[] for _ in range(k)]; coarse=Counter()
    for i,j in enumerate(truth):
        und[i].append(j); und[j].append(i);coarse[bins[i],bins[j]]+=1
    # Discard orientation and all other original fields before calling decode.
    out,long,u=decode(bins,und,coarse)
    assert out==[truth]
    return z['case'],z['key'],k,long,u,1<<u,len(out)

if __name__=='__main__':
    with open(sys.argv[1],encoding='utf-8-sig') as f: rows=[analyse(json.loads(x)) for x in f if x.strip()]
    for row in rows:print(*row,sep=',')
    print('rows / active / long / unresolved / checked / single:', len(rows),*(sum(v[i] for v in rows) for i in (2,3,4,5,6)))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T522.py

<!-- EXACT_SOURCE {"name":"verify_T522.py","bytes":1833,"sha256":"3f2ce79fba278abe4b749df59c8da6176de653a2779942af83c7f1cd70554820"} -->
~~~~python
"""Static label-swap audit on existing R t105-blind JSONL; no solver, no external data."""
from collections import Counter
from itertools import combinations
import json, sys

def audit(z):
    b,o=z['bins'],z['order'];n=len(b)
    f=[None]*n
    for i,j in zip(o,o[1:]):f[i]=j-1
    assert o[0]==0 and o[-1]==n and sorted(f)==list(range(n))
    def integer_undirected(p):
        return tuple(sorted((min(i,j),max(i,j)) for i,j in enumerate(p)))
    def tour(p):
        seen=[]; pos={};i=0
        while i not in pos:pos[i]=len(seen);seen.append(i);i=(p[i]+1)%n
        assert i==0
        return pos
    U=integer_undirected(f);tau=Counter((b[i],b[j]) for i,j in enumerate(f))
    pos=tour(f);assert len(pos)==n
    swaps=same=broken=0;tags=set();dd=Counter()
    for a,j in combinations(range(n),2):
        if b[a]!=b[j]:continue
        swaps+=1;s=lambda i:j if i==a else a if i==j else i
        g=[s(f[s(i)]) for i in range(n)]
        assert Counter((b[i],b[t]) for i,t in enumerate(g))==tau
        # (a,j] in original physical cyclic order.
        inside=lambda i:0<(pos[i]-pos[a])%n<=(pos[j]-pos[a])%n
        full=len(tour(g))==n
        assert full==(inside((a+1)%n)!=inside((j+1)%n))
        if g==f:same+=1;continue
        if not full:broken+=1;continue
        u=integer_undirected(g);d=sum(i!=j for i,j in zip(f,g))
        assert u!=U and u not in tags and d in (3,4) # observed, not a general law
        tags.add(u);dd[d]+=1
    assert swaps==same+broken+len(tags)
    return swaps,same,broken,len(tags),dd[3],dd[4]

if __name__=='__main__':
    stream=sys.stdin if len(sys.argv)==1 else open(sys.argv[1],encoding='utf-8-sig')
    rows=[audit(json.loads(x)) for x in stream if x.strip()]
    print('samples/swaps/identical/not-full/other-named-graph/d3/d4:')
    print(len(rows),*(sum(x) for x in zip(*rows)))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T523.py

<!-- EXACT_SOURCE {"name":"verify_T523.py","bytes":2476,"sha256":"9433f4241bac90cf3ec091a6c1efcbd112af88274995cd1338c18d64b1077fc7"} -->
~~~~python
"""Check the 12 existing R/T59 complete teachers against R/T105's shape packets.
Usage: python verify_T523.py t59-proof.jsonl t105-blind.jsonl. Does not judge, solve, or use a network.
"""
from collections import Counter
from itertools import combinations
from statistics import median
import json,sys

def load(p):
    with open(p,encoding='utf-8-sig') as f: return [json.loads(s) for s in f if s.strip()]
def nextmap(p):
    return dict(zip([-1]+p,p+[-1]))
def audit(z,packet):
    root,T=z['root'],z['target'];n=len(root);X=nextmap(root);Y=nextmap(T)
    tails=[-1]+root;heads=root+[-1]
    cuts=[i for i,u in enumerate(tails) if X[u]!=Y[u]]
    rank_of_head={heads[t]:j for j,t in enumerate(cuts)}
    f=[rank_of_head[Y[tails[t]]] for t in cuts];k=len(cuts);bins=[t//4 for t in cuts];o=packet['order']
    assert bins==packet['bins'] and all(f[i]==j-1 for i,j in zip(o,o[1:]))
    seen=set();result=[];slot={v:i for i,v in enumerate([-1]+T)}
    for a,b in combinations(range(k),2):
        if bins[a]!=bins[b]:continue
        sw=lambda i:b if i==a else a if i==b else i
        g=[sw(f[sw(i)]) for i in range(k)]
        ids=[t for t in range(k) if f[t]!=g[t]]
        if not ids: continue
        h=0;cc=0
        while True:
            h=(g[h]+1)%k;cc+=1
            if h==0:break
        if cc!=k:continue
        assert tuple(g) not in seen;seen.add(tuple(g))
        s=sorted(slot[tails[cuts[i]]] for i in ids);d=len(s)
        assert d in (3,4)
        i,j,l,m=s[0],s[1],s[-2],s[-1]
        Q=T[:i]+T[l:m]+T[j:l]+T[i:j]+T[m:]
        V=X.copy()
        for u,jj in enumerate(g):V[tails[cuts[u]]]=heads[cuts[jj]]
        assert V==nextmap(Q)
        B,C,D=j-i,l-j,m-l
        if b==a+1:
            assert d==4 and cuts[b]-cuts[a] in (B,C,D)
        result.append((d,b-a,m-i,B,C,D))
    return result

if __name__=='__main__':
    p=load(sys.argv[1]);b=load(sys.argv[2])
    d={(x['case'],x['tag']):x for x in p}
    rows=[u for q in b for u in audit(d[q['case'],q['key']],q)]
    four=[x for x in rows if x[0]==4];adj=[x for x in rows if x[1]==1]
    print('all/3cuts/4cuts/median_span/max_span:',len(rows),len(rows)-len(four),len(four),median(x[2] for x in rows),max(x[2] for x in rows))
    print('4cuts/arm>16/both>16/arm>32/both>32:',len(four),*(sum(fun(x[3],x[5])>t for x in four) for t in (16,32) for fun in (max,min)))
    print('adjacent/arm<=3/middle-only<=3:',len(adj),sum(min(x[3],x[5])<=3 for x in adj),sum(min(x[3],x[5])>3 and x[4]<=3 for x in adj))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T525.py

<!-- EXACT_SOURCE {"name":"verify_T525.py","bytes":4630,"sha256":"f4686aecc1f785ae637e17e1886bcb895af823e29fc8505df69b9d95f2825bc9"} -->
~~~~python
"""Reproduce T525's explicit words. No solver/network. Optional arguments:
   python verify_T525.py PATH/t59-proof.jsonl PATH/t105-blind.jsonl
"""
import json, math, sys
from collections import Counter
from itertools import product

def outgoing(word):
    n=len(word); assert sorted(word)==list(range(n))
    d=[0]*n
    for i,v in enumerate(word):d[v]=word[(i+1)%n]
    return d

def cycles(nxt):
    assert sorted(nxt)==list(range(len(nxt)))
    seen=set();out=[]
    for s in range(len(nxt)):
        if s in seen:continue
        w=[];v=s
        while v not in seen:seen.add(v);w.append(v);v=nxt[v]
        assert v==s;out.append(w)
    return out

def changed_traffic(f,w=4):
    return Counter((i//w,j//w) for i,j in enumerate(f) if i!=j)

def alter(h,pairs,bits):
    n=len(h);f=[(j-1)%n for j in h];pi=list(range(n))
    for (a,b),bit in zip(pairs,bits):
        assert a//4==b//4 and f[a]!=a and f[b]!=b
        if bit:pi[a],pi[b]=b,a
    g=[pi[f[pi[i]]] for i in range(n)]
    assert {i for i,v in enumerate(f) if i!=v}=={i for i,v in enumerate(g) if i!=v}
    assert changed_traffic(f)==changed_traffic(g)
    assert sorted(map(len,cycles(f)))==sorted(map(len,cycles(g)))
    return [(v+1)%n for v in g]

def wire(r):
    fix=['Z0','Z1','Z2','Z3'];P=fix[:];H=fix[:];pairs=[]
    for i in range(r):
        P.extend((f'a{i}',f'U{i}',f'b{i}',f'V{i}'))
        pairs.append((4+4*i,6+4*i));j=(i+1)%r
        H.extend((f'a{i}',f'x{j}',f'U{j}',f'b{i}',f'y{j}',f'V{j}'))
    P.extend(f'x{i}' for i in range(r));P.extend(f'y{i}' for i in range(r));P.append('F');H.append('F')
    ix={v:i for i,v in enumerate(P)}
    return outgoing([ix[x] for x in H]),pairs

def task_edges(nxt):
    c=cycles(nxt);assert len(c)==1 and c[0][0]==0
    w=c[0][1:];return set(zip(w,w[1:]))

def synthetic():
    h=outgoing([0,3,4,2,6,7,9,5,8,1]);ss=[(0,1),(4,5),(8,9)]
    vals=[sorted(map(len,cycles(alter(h,ss,[(m>>j)&1 for j in range(3)])))) for m in range(8)]
    assert list(map(len,vals))==[1,3,3,3,3,3,3,1]
    print('minimum n=9:',vals)
    for r in (2,3,4,82):
        h,pairs=wire(r);n=len(h)-1
        cases=list(product((0,1),repeat=r)) if r<10 else [[0]*r,[1]*r,[1]+[0]*(r-1),[int(i<41) for i in range(r)],[int(i%2==0) for i in range(r)]]
        counts=[]
        for bits in cases:
            nxt=alter(h,pairs,bits)
            br=sum(bits[i]!=bits[(i+1)%r] for i in range(r))
            c=cycles(nxt);counts.append(len(c))
            assert len(c)==1+br
            assert sorted(map(len,c[1:]))==[3]*br and len(c[0])==len(h)-3*br
            assert sum(a!=b for a,b in zip(nxt,h))==4*sum(bits)
            assert nxt[0]==1 and nxt[n]==0
        print('r,n,number tested,cycle counts:',r,n,len(cases),counts)
        if r==82:
            end=alter(h,pairs,[1]*r);only=task_edges(end)-task_edges(h)
            assert len(only)==328
            # Actual sum of the prescribed ordered-pair rewards in both full problem words.
            ga=100*len(task_edges(h)&only);gb=100*len(task_edges(end)&only)
            def score(g):
                # Q=n; true C=n and B=n; zero total risk.
                return 100*(n+g)/(n+100*(n-1))*math.exp(-1)
            delta=score(gb)-score(ga)
            assert abs(delta-24.134822126616747)<1e-12
            print('start score, end score, difference:',score(ga),score(gb),delta)

def original(t59,blind):
    def load(p):
        with open(p,encoding='utf-8-sig') as f:return [json.loads(s) for s in f if s.strip()]
    real={(z['case'],z['tag']):z for z in load(t59)}
    packets={(z['case'],z['key']):z for z in load(blind)}
    specs=[
        ('dev3-chains8480','T43_8',[(20,21),(22,23),(27,29)],[[481],[3,8,470],[2,19,460],[2,8,471],[7,9,465],[3,9,469],[7,12,462],[481]]),
        ('dev3-free400','T43_2',[(6,7),(59,60),(73,74)],[[401],[44,101,256],[34,160,207],[34,101,266],[11,39,351],[11,44,346],[39,155,207],[401]])]
    for case,key,rankpairs,expected in specs:
        p=packets[case,key];z=real[case,key];assert p['root']==z['root']
        pos={v:i for i,v in enumerate([-1]+z['root'])}
        h=outgoing([pos[v] for v in [-1]+z['target']]);n=len(h)
        f=[(y-1)%n for y in h];cuts=[i for i,j in enumerate(f) if i!=j]
        assert [x//4 for x in cuts]==p['bins']
        for a,b in zip(p['order'],p['order'][1:]):assert f[cuts[a]]==cuts[b-1]
        pp=[(cuts[a],cuts[b]) for a,b in rankpairs]
        actual=[sorted(map(len,cycles(alter(h,pp,[(m>>i)&1 for i in range(3)])))) for m in range(8)]
        assert actual==expected
        print('archived',case,key,pp,actual)

if __name__=='__main__':
    synthetic()
    if len(sys.argv)==3:original(*sys.argv[1:])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T526_T528.py

<!-- EXACT_SOURCE {"name":"verify_T526_T528.py","bytes":4411,"sha256":"142a34dcbc457ad350364e0e93d3a8fd13ab543ff7162fddec261eea35810d80"} -->
~~~~python
"""Bounded checks for M T526–T528. No network/solver. Optional original t59-proof.jsonl."""
import json, sys
from collections import deque
from itertools import product
from math import exp
from verify_T525 import cycles, outgoing, alter, task_edges

def weighted(weights):
    r=len(weights);P=['Z','z1','z2','z3'];H=P[:];all_extra=[]
    for i,w in enumerate(weights):
        extra=[f'e{i}_{j}' for j in range(w-3)];all_extra+=extra
        j=(i+1)%r
        P += [f'a{i}',f'U{i}',f'b{i}',f'V{i}']
        H += [f'a{i}',f'x{j}',f'U{j}']+extra+[f'b{i}',f'y{j}',f'V{j}']
    P += [f'x{i}' for i in range(r)]+[f'y{i}' for i in range(r)]+all_extra+['F'];H+=['F']
    ix={v:i for i,v in enumerate(P)}
    return outgoing([ix[x] for x in H]),[(ix[f'a{i}'],ix[f'b{i}']) for i in range(r)],ix

def min_peak(values):
    end=len(values)-1;nb=end.bit_length()
    for z in sorted(set(values)):
        parent={0:None};todo=deque([0])
        while todo:
            u=todo.popleft()
            if u==end:
                path=[]
                while u is not None:path.append(u);u=parent[u]
                return z,path[::-1]
            for i in range(nb):
                v=u^(1<<i)
                if v not in parent and values[v]<=z:parent[v]=u;todo.append(v)
    raise AssertionError

def formulas():
    for W in ([245,245],[162]*3,[3,9,6,4],[3,7,4,3,10,5],[3]*82):
        r=len(W);h,pp,ix=weighted(W);mass=[]
        cases=[[int(m>>i&1) for i in range(r)] for m in range(1<<r)] if r<10 else [[0]*r,[1]*r,[int(i<41) for i in range(r)]]
        for bits in cases:
            ws=[w for i,w in enumerate(W) if bits[i]!=bits[(i+1)%r]]
            c=cycles(alter(h,pp,bits))
            assert c[0][0]==0 and sorted(map(len,c[1:]))==sorted(ws)
            mass.append(len(h)-len(c[0]))
        if r<10:assert min_peak(mass)[0]==min(W)+max(W)
        print('ring n,r,lightest+heaviest:',len(h)-1,r,min(W)+max(W))
    r=82;h,pp,ix=weighted([3]*r);n=len(h)-1
    final=alter(h,pp,[1]*r);bonus=task_edges(final)-task_edges(h)
    last=None;scores=[]
    for l in range(r+1):
        edges=alter(h,pp,[int(j<l) for j in range(r)])
        if 0<l<r:
            u,v,w=ix['V0'],ix['U0'],ix[f'U{l}']
            edges[u],edges[v],edges[w]=edges[v],edges[w],edges[u]
        word=cycles(edges);assert len(word)==1 and word[0][1]==1 and word[0][-1]==ix['F']
        if last is not None:assert sum(a!=b for a,b in zip(last,edges))==7
        G=100*len(task_edges(edges)&bonus);assert G==400*l
        scores.append(100*(n+G)/(n+100*(n-1))*exp(-1));last=edges
    assert all(v>u for u,v in zip(scores,scores[1:]))
    print('fixed bridge: states, actual log-free raw increment, total:',len(scores),scores[1]-scores[0],scores[-1]-scores[0])

def originals(path):
    with open(path,encoding='utf-8-sig') as s:data={(z['case'],z['tag']):z for z in map(json.loads,s) if z}
    expected=[
        ('dev3-chains8480','T43_8',[(20,21),(22,23),(27,29)],[0,11,21,10,16,12,19,0],11),
        ('dev3-free400','T43_2',[(6,7),(59,60),(73,74)],[0,145,194,135,50,55,194,0],55),
        ('dev3-free400','T43_2',[(89,90),(103,104),(125,127)],[0,176,126,176,55,121,122,0],121)]
    for row,(case,k,rr,truth,best) in enumerate(expected):
        z=data[case,k];index={v:i for i,v in enumerate([-1]+z['root'])};H=[index[t] for t in [-1]+z['target']]
        h=outgoing(H);N=len(h);f=[(j-1)%N for j in h];cuts=[i for i,v in enumerate(f) if i!=v];ss=[(cuts[a],cuts[b]) for a,b in rr]
        ds=[]
        for mask in range(8):
            words=cycles(alter(h,ss,[int(mask>>i&1) for i in range(3)]))
            assert words[0][0]==0 and len(words[0])==max(map(len,words))
            ds.append(N-len(words[0]))
        assert ds==truth and min_peak(ds)[0]==best
        if row==2:
            inv={v:i for i,v in enumerate(f)};ed=[v for A in ss for v in (A,tuple(inv[x] for x in A))]
            pos={v:i for i,v in enumerate(H)}
            def Cross(A,B):
                a,b=A
                return int((0<(pos[B[0]]-pos[a])%N<(pos[b]-pos[a])%N) != (0<(pos[B[1]]-pos[a])%N<(pos[b]-pos[a])%N))
            M=[''.join(str(0 if i==j else Cross(x,y)) for j,y in enumerate(ed)) for i,x in enumerate(ed)]
            assert M==['000100','000001','000010','100000','001000','010000']
        print('actual fixed triple, required peak:',case,rr,min_peak(ds))
if __name__=='__main__':
    formulas()
    if len(sys.argv)>1:originals(sys.argv[1])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T529_tiny.py

<!-- EXACT_SOURCE {"name":"verify_T529_tiny.py","bytes":4836,"sha256":"39989733d440c62ef549406972df7059556313a2a3a3d000fed071d510d2a546"} -->
~~~~python
"""T529 check on seven constant tiny examples; not a contest solver or benchmark."""
from collections import deque
from heapq import heappush, heappop
from itertools import product

O=(0,6,1,4,9,0,3,2,7); p=(0,2,7,3,1,9,5,4,6); q=(0,3,1,4,1,5,9,2,6)
def rot(w,j):return w[j:]+w[:j]
def inner(w):
    s=c=0
    for v in w:c+=s*p[v];s+=O[v]
    return c

def min_at_each(W,offset,wins,internal,a,ilo,ihi,check):
    d=len(W);index={v:j for j,v in enumerate(W)}
    diff=[0]*(d+1)
    def mark(lo,hi):diff[lo]+=1;diff[hi+1]-=1
    for v,t in internal:
        l=(index[v]+1)%d;u=index[t]
        if l<=u:mark(l,u)
        else:mark(l,d-1);mark(0,u)
    mx=deque();mn=deque();prices=[];bad=0;f=inner(W)
    ptotal=sum(p[v] for v in W);ototal=sum(O[v] for v in W)
    for t in range(2*d-1):
        lo,hi=wins[W[t%d]];av,bv=lo-t,hi-t;j=t-d+1
        while mx and mx[-1][1]<=av:mx.pop()
        while mn and mn[-1][1]>=bv:mn.pop()
        mx.append((t,av));mn.append((t,bv))
        while mx[0][0]<j:mx.popleft()
        while mn[0][0]<j:mn.popleft()
        if j<0:continue
        bad+=diff[j]
        L=j-offset-1+mx[0][1];U=j-offset-1+mn[0][1]
        # A separate naive two-sided test for this small validation file only.
        wr=rot(W,j);rank={v:k+1 for k,v in enumerate(wr)}
        assert bad==sum(rank[s]>=rank[t] for s,t in internal)
        assert L==max(wins[x][0]-offset-rank[x] for x in W)
        assert U==min(wins[x][1]-offset-rank[x] for x in W)
        assert f==inner(wr);check[0]+=1
        L=max(L,ilo);U=min(U,ihi)
        if not bad and L<=U:prices.append((L,U,f,j))
        front=W[j];f+=ototal*p[front]-O[front]*ptotal
    prices.sort();ch=[];ans={};j=0
    for i in range(ilo,ihi+1):
        while j<len(prices) and prices[j][0]<=i:
            l,u,c,t=prices[j];heappush(ch,(c,t,u));j+=1
        while ch and ch[0][2]<i:heappop(ch)
        if ch:ans[i]=(ch[0][0],ch[0][1])
    return ans

def factor(A,B,C,wins,E):
    n=len(A)+len(B)+len(C);a=len(A);k0=3*sum(p[1:n+1])+sum(O[v]*q[v] for v in range(1,n+1))
    slot={v:t+1 for t,v in enumerate(A)};check=[0];best=None
    for X,Y in ((B,C),(C,B)):
        lo,hi=0,a;sx,sy=set(X),set(Y);ex=[];ey=[]
        for t,v in enumerate(A,1):
            l,r=wins[v];e=l<=t<=r;d=l<=t+len(X)+len(Y)<=r
            if not e:hi=min(hi,t-1)
            if not d:lo=max(lo,t)
        for u,v in E:
            if u in slot and v in slot:
                if slot[u]>=slot[v]:lo,hi=1,0
            elif u in slot:lo=max(lo,slot[u])
            elif v in slot:hi=min(hi,slot[v]-1)
            elif u in sy and v in sx:lo,hi=1,0
            elif u in sx and v in sx:ex.append((u,v))
            elif u in sy and v in sy:ey.append((u,v))
        xx=min_at_each(X,0,wins,ex,a,lo,hi,check)
        yy=min_at_each(Y,len(X),wins,ey,a,lo,hi,check)
        base=k0+inner(A)+sum(O[v] for v in X)*sum(p[v] for v in Y)
        PX=sum(p[v] for v in X+Y);OX=sum(O[v] for v in X+Y)
        Op=0;Ps=sum(p[v] for v in A)
        for i in range(a+1):
            if i in xx and i in yy:
                vx,j=xx[i];vy,k=yy[i];c=base+Op*PX+OX*Ps+vx+vy
                if best is None or c<best[0]:best=(c,A[:i]+rot(X,j)+rot(Y,k)+A[i:])
            if i<a:Op+=O[A[i]];Ps-=p[A[i]]
    return best,check[0]

def direct(w,wins,E):
    pos={v:k+1 for k,v in enumerate(w)}
    if any(not(wins[v][0]<=pos[v]<=wins[v][1]) for v in w):return None
    if any(pos[u]>=pos[v] for u,v in E):return None
    length=3;value=0
    for v in w:value+=p[v]*length+q[v]*O[v];length+=O[v]
    return value

def main():
    full=([1,2,3],[4,5,6],[7,8])
    tests=[
        ('wide',full,{},[],48,664),('tight',full,{1:(1,1),5:(2,2),4:(4,4),8:(5,5),2:(7,7)},[(5,6),(6,4),(1,7),(4,8),(7,2),(2,3)],1,802),
        ('wrap',full,{1:(2,8),5:(1,4),6:(2,7),3:(7,8)},[(6,4),(7,8),(8,1)],2,678),('must interleave',full,{},[(4,7),(7,5)],0,None),
        ('inconsistent main',full,{},[(3,1)],0,None),('only sentinel',([],[1,2],[3]),{3:(1,1)},[(2,1)],1,109),
        ('boundary',([1,2],[3],[4,5]),{1:(1,2),2:(5,5)},[(3,4),(4,5)],1,442)]
    many=checks=0
    for name,(A,B,C),over,E,want_n,want_c in tests:
        n=len(A+B+C);win={v:over.get(v,(1,n)) for v in A+B+C};best,ck=factor(A,B,C,win,E);checks+=ck
        vals=[]
        for X,Y in ((B,C),(C,B)):
            for i,j,k in product(range(len(A)+1),range(len(X)),range(len(Y))):
                val=direct(A[:i]+rot(X,j)+rot(Y,k)+A[i:],win,E);many+=1
                if val is not None:vals.append(val)
        val=min(vals,default=None)
        assert (len(vals),val)==(want_n,want_c)
        assert (best[0] if best else None)==val
        if best:assert direct(best[1],win,E)==val
        print(name,len(vals),val,best[1] if best else None)
    print('whole-word evaluations / rotation checks',many,checks)
    assert (many,checks)==(256,62)
if __name__=='__main__':main()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T531.py

<!-- EXACT_SOURCE {"name":"verify_T531.py","bytes":1883,"sha256":"4acf8070ef8c3b0003c905d6b129cce6bf676a34deeeafd08b422b7137e98ff6"} -->
~~~~python
"""Verify archived counts, SHA256s, and A346 request multiplicity. No solver is run."""
from pathlib import Path
from hashlib import sha256
from collections import Counter
from math import ceil
import re
base=Path(__file__).resolve().parent.parent/'A-62-resume'
hashes={'A346-Chaincatch.cpp':'4de556edfd851738ce7ae2f46751866e89be2b335827e1bb28dad1db7b758c17','A346-smoke.txt':'64b10c9414c539de839e70ef310e6356529669ef0ef0800f4ac62cae6b53d77f','A347-Tideindex.cpp':'d9b2fed05cddebc05a87b026115b343fce3d52e13a97760fbe8a35aa0525e0ea','A347-smoke.txt':'3329e1d55a29896792533746a50564c87681befdcf480bf297a7c25d1f5ced12'}
for path,expect in hashes.items():
 assert sha256((base/path).read_bytes()).hexdigest()==expect,path
def parse(v):
 lines=(base/('A%d-smoke.txt'%v)).read_text().splitlines()
 return [dict(re.findall(r'(\w+)=([\da-f.\-]+)',line)) for line in lines if 'cycles=' in line]
r346=parse(346);r347=parse(347)
assert len(r346)==len(r347)==3
for row,targ in zip(r347,[(1977,30,24),(2249,35,31),(0,0,0)]):
 D=int(row['internal']); t=int(row['max'])
 actual=(D,ceil(D/66),ceil(max(0,D-11*(501-t))/66))
 assert actual==targ
 print('A347',row['ck'],actual)
def replay(nh,tries):
 state=[0xa1dc2f5b846973e7]
 def choose(m):
  z=state[0];z^=(z<<7)&((1<<64)-1);z^=z>>9;state[0]=z;return ((z&0xffffffff)*m)>>32
 D=Counter()
 for t in range(tries):
  m=choose(11);L=2+choose(1+m);s=choose(nh);D[s,L]+=1
 cols=[sorted((sum(D[s,k] for k in range(d+2,13))for s in range(nh)),reverse=True) for d in range(11)]
 U=[sum(sum(col[:h])for col in cols)for h in range(20)]
 return tries-len(D),U
for row,expect in zip(r346,[(335,389,357,394,9),(313,336,332,367,9),(372,0,373,413,0)]):
 nh=int(row['diff']);D=int(row['internal']);N=int(row['tried']);assert N==1500
 dup,U=replay(nh,N); actual=(dup,D,U[8],U[9],next(h for h,u in enumerate(U)if u>=D))
 assert actual==expect
 print('A346',nh,actual)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T532_free400.py

<!-- EXACT_SOURCE {"name":"verify_T532_free400.py","bytes":4136,"sha256":"b2bf187670e31235a1add32f72a775131ccc7251827375bac743f2e67db2f683"} -->
~~~~python
import math, hashlib, numpy as np
from collections import Counter
from typing import Iterable
def words(root,target):
 old=[-1]+root; ii={u:i for i,u in enumerate(old)};n=len(old)
 cw=[ii[u]for u in [-1]+target];h=[0]*n
 for a,b in zip(cw,cw[1:]+cw[:1]):h[a]=b
 f=[(a-1)%n for a in h];ac=[i for i,a in enumerate(f) if i!=a]
 def make(pairs):
  pi=list(range(n))
  for a,b in pairs:
   x,y=ac[a],ac[b];assert x//4==y//4;pi[x],pi[y]=y,x
  g=[pi[f[pi[i]]] for i in range(n)];h2=[(x+1)%n for x in g];w=[];v=h2[0]
  while v!=0 and len(w)<n:w.append(old[v]);v=h2[v]
  assert len(w)==len(root) and sorted(w)==sorted(root)
  assert Counter((i//4,j//4) for i,j in enumerate(g) if i!=j)==Counter((i//4,j//4) for i,j in enumerate(f)if i!=j)
  assert [i for i,j in enumerate(g) if i!=j]==ac
  return w
 return [root,target,make([(6,7),(59,60),(73,74)]),make([(89,90),(103,104),(125,127)])]
def generated():
 n=400;s=1140611
 rd=np.random.default_rng(s+int(hashlib.sha256(b'free').hexdigest()[:7],16)+n*238)
 L=int(rd.integers(1,200001));o=rd.integers(0,50001,n);p=rd.integers(1,10001,n);q=rd.integers(1,10001,n)
 Q=rd.integers(0,100001,n);S=rd.integers(0,100001,(n,n));R=rd.integers(0,1001,(n,n));ids=rd.permutation(n)
 np.fill_diagonal(S,0);np.fill_diagonal(R,0)
 ref=int(np.dot(L+o.cumsum()-o,p)+np.dot(o,q));cap=math.ceil(ref*(1+.01))
 ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def lines():
  yield f'{n} {L} {cap}'
  for t in ix:yield f'{fp(Q[t])} {o[t]} {p[t]} {q[t]}'
  for M in [S,R]:
   for t in ix:yield ' '.join(map(fp,M[t,ix].tolist()))
  yield '0'
  for t in ix:yield '1 400'
 sha=hashlib.sha256(('\n'.join(lines())+'\n').encode()).hexdigest()
 return ix,L,cap,o,p,q,Q,S,R,sha
def audit(root,target,knownhash):
 ix,L,cap,o,p,q,Q,S,R,sha=generated();assert sha==knownhash,(sha,knownhash)
 print('input',sha,'B',cap,'N',len(root))
 def evaluate(w):
  a=[int(ix[t-1]) for t in w];O=0;c=0;g=0;e=0
  for v in a:
   c+=int(p[v])*(L+O)+int(q[v])*int(o[v]);O+=int(o[v])
  for u,v in zip(a,a[1:]):g+=int(S[u,v]);e+=int(R[u,v])
  tot=int(sum(Q))+g;sc=100*tot/(sum(Q)+100000*(len(a)-1))*math.exp(-c/cap-e*.000002)
  return c,g,e,sc
 ans=words(root,target);data=[evaluate(w)for w in ans]
 for tag,w,(c,g,e,s) in zip(['root','teacher','T525-111','T526-111'],ans,data):
  print(tag,c,g,e,'legal',c<=cap,'margin',cap-c,'score',float(s),'deltaT',float(s-data[1][3]),'deltaedges',len(set(zip(w,w[1:]))-set(zip(target,target[1:]))),'wordSHA',hashlib.sha256((' '.join(map(str,w))+'\n').encode()).hexdigest())
 return data

def capcheck(root,target):
 ix,L,cap,o,p,q,Q,S,R,sha=generated()
 assert sha=='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948'
 arr=words(root,target); ref=arr[1]; E0=set(zip(ref,ref[1:]));n=len(ref)
 def vals(w):
  a=np.array([int(ix[v-1])for v in w]);c=int(np.dot(L+o[a].cumsum()-o[a],p[a])+np.dot(o[a],q[a]));m=set(zip(w,w[1:]));G,E=[int(sum(M[ix[i-1],ix[j-1]] for i,j in m)) for M in [S,R]];return m,c,G,E
 _,c0,g0,e0=vals(ref);Q=int(sum(Q));den=Q+100000*(n-1)
 for t,w in zip(('T525','T526'),arr[2:]):
  m,c,g,e=vals(w);rem=E0-m;new=m-E0;d=len(new);assert d==len(rem)
  sub=lambda m,tab:sum(int(tab[ix[i-1],ix[j-1]])for i,j in m)
  before=(sub(rem,S),sub(rem,R));after=(sub(new,S),sub(new,R));gt=g0-before[0]+100000*d;et=e0-before[1]
  perfect=100*(Q+gt)/den*math.exp(-c/cap-.000002*et);tol=math.log((Q+gt)/(Q+g0))+.000002*(e0-et);billroom=(c-c0)/cap
  print(t,'Q',Q,'before',before,'after',after,'perfect',perfect,'bridgelogroom',tol,'costlog',billroom,'unavoidable-drop',53.806371176051-perfect,'tol-fee',cap*tol,'actual-fee-delta',c-c0)

if __name__=='__main__':
 import json,sys
 if len(sys.argv)!=2:raise SystemExit('Usage: python verify_T532_free400.py ARCHIVED/t59-proof.jsonl')
 with open(sys.argv[1],encoding='utf-8-sig') as fp:rows=[json.loads(x) for x in fp if x.strip()]
 z=next(x for x in rows if x['case']=='dev3-free400' and x['tag']=='T43_2')
 out=audit(z['root'],z['target'],z['input']); capcheck(z['root'],z['target'])
 assert all(abs(a[3]-b)<1e-11 for a,b in zip(out,[53.79344671684111,53.806371176051,47.6753292167604,50.423783850094765]))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T533_certificate.py

<!-- EXACT_SOURCE {"name":"verify_T533_certificate.py","bytes":7075,"sha256":"2e0c388ec4f34eda7c34f0d89af86b14dfc4acdd6764201d3c9e5ce74b2adff1"} -->
~~~~python
"""Check, not find, the R/dev3-free400 proof for exactly its two archived 13-block neighborhoods.
Needs NumPy for byte-identical regeneration of one historical input; all proof comparisons are exact
integers/Fractions. No solver, benchmarks, network, or user files outside this local proof directory.
Usage: python -B verify_T533_certificate.py [T533_private_certificate.json]
"""
import sys,json,hashlib,math
from fractions import Fraction
from functools import cmp_to_key
from pathlib import Path
from verify_T532_free400 import generated,words
HERE=Path(__file__).resolve().parent
CASEHASH='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948'
ROOTSHA='34f23d60af30663b44aeb5e6a2c436f15428af01a5d2e844961f3235e2fb9547'
TEACHERSHA='30780a8ac984af92a251d10d7fa92de8d0d251972da7b9ab9ea82ccf2bde9d3a'
FAMILIES=((9,3,20,1,23,88,2,8,31,8,1,32,174),(135,1,1,92,3,2,16,15,13,26,7,20,69))
def sig(s):return hashlib.sha256((' '.join(map(str,s))+'\n').encode()).hexdigest()
def cmp(x,y):return (x>y)-(x<y)
def fixture(raw,idx,z,allwords):
 root,T=raw['root'],raw['teacher']
 assert len(root)==len(T)==400 and sig(root)==ROOTSHA and sig(T)==TEACHERSHA
 assert raw['case']=='dev3-free400/T43_2' and raw['input_sha256']==CASEHASH
 ix,L,B,o,p,q,Q,S,R,sha=z;assert sha==CASEHASH and B==10477810072210
 altered=allwords[idx+2];keep=set(zip(altered,altered[1:]));bars=[[]]
 for i,x in enumerate(T):
  if i and (T[i-1],x)not in keep:bars.append([])
  bars[-1].append(x)
 assert tuple(map(len,bars))==FAMILIES[idx]
 bars=[[int(ix[t-1]) for t in b] for b in bars]
 b=len(bars);N=b+1;assert (b,N)==(13,14)
 O=[sum(int(o[t])for t in a)for a in bars];P=[sum(int(p[t])for t in a)for a in bars]
 K=L*sum(P)+sum(int(o[t])*int(q[t])for a in bars for t in a)
 for a in bars:
  cur=0
  for t in a:K+=cur*int(p[t]);cur+=int(o[t])
 def fee(order):
  out=0;c=K
  for j in order:c+=out*P[j];out+=O[j]
  return c
 tcost=fee(tuple(range(b)))
 assert tcost==5493323834250
 physical=[t for a in bars for t in a];pairs=list(zip(physical,physical[1:]))
 TG=int(sum(Q))+sum(int(S[a,c])for a,c in pairs);TE=sum(int(R[a,c])for a,c in pairs);assert (TG,TE)==(56856667,23123)
 unit=500000*TG;ut=[[0]*N for _ in range(N)]
 for i in range(b):
  for j in range(b):
   if i!=j:
    x,y=bars[i][-1],bars[j][0];ut[i][j]=500000*int(S[x,y])-TG*int(R[x,y])
 par=list(range(1,N))+[0]
 up=sum(ut[i][par[i]] for i in range(N))
 def sortitems(ss):return sorted(ss,key=cmp_to_key(lambda x,y:cmp(x[0]*y[1],x[1]*y[0])))
 base=[(O[i],P[i],(i,))for i in range(b)];sm=sortitems(base);cmin=fee([e[2][0] for e in sm])
 # For each cheap order i->j compute the minimum real fee with the *opposite* j->i, via one forced chain of two. Justification in 581.
 floor={}
 for i in range(b):
  for j in range(b):
   if i==j:continue
   dx=O[j]*P[i]-O[i]*P[j]
   assert dx!=0
   if dx<0:continue
   atoms=[e for e in base if e[2][0] not in (i,j)]+[(O[i]+O[j],P[i]+P[j],(j,i))]
   seq=[k for e in sortitems(atoms) for k in e[2]]
   assert seq.index(j)<seq.index(i)
   floor[i,j]=fee(seq)
 assert len(floor)==78
 return {'N':N,'b':b,'U':ut,'par':par,'up':up,'unit':unit,'cmin':cmin,'tcost':tcost,'B':B,'floor':floor,'O':O,'P':P,'K':K}
def allowed(z,rel):
 b,N=z['b'],z['N'];ok=[[i!=j for j in range(N)]for i in range(N)]
 for i in range(N):
  for j in range(N):
   if i==j:continue
   if i==b and any((k,j)in rel for k in range(b)):ok[i][j]=False
   if j==b and any((i,k)in rel for k in range(b)):ok[i][j]=False
   if i<b and j<b and ((j,i)in rel or any((i,k)in rel and (k,j)in rel for k in range(b))):ok[i][j]=False
 return ok
def forced(z,u):
 return {ij for ij,v in z['floor'].items() if (v-z['tcost'])*z['unit']>(u-z['up'])*z['B']}
def extensions(rel):
 b=13;mask=[0]*b
 for i,j in rel:mask[j]|=1<<i
 cnt=[0]*(1<<b);cnt[0]=1
 for m in range(1<<b):
  for j in range(b):
   if not m&(1<<j) and not mask[j]&~m:cnt[m|(1<<j)]+=cnt[m]
 return cnt[-1]
def matching_dual(z,ok,d):
 N=z['N'];ut=z['U'];r=d['left'];c=d['right'];p=d['matching']
 assert all(type(v) is int for row in (r,c,p)for v in row)
 assert len(r)==len(c)==len(p)==N and sorted(p)==list(range(N))
 for i in range(N):
  for j in range(N):
   if ok[i][j]:assert r[i]+c[j]>=ut[i][j]
  assert ok[i][p[i]] and r[i]+c[p[i]]==ut[i][p[i]]
 return sum(r)+sum(c)
def other_loss(z,ok,d):
 N=z['N'];ut=z['U'];P=z['par'];s=d['left'];t=d['right'];INF=10**25
 a=[[INF]*N for _ in range(N)]
 for i in range(N):
  assert ok[i][P[i]] and ut[i][P[i]]==s[i]+t[P[i]]
  for j in range(N):
   if i!=j and ok[i][P[j]]:
    a[i][j]=s[i]+t[P[j]]-ut[i][P[j]];assert a[i][j]>=0
 dist=[row[:]for row in a]
 for i in range(N):dist[i][i]=0
 for k in range(N):
  for i in range(N):
   for j in range(N):dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j])
 cs=[a[i][j]+dist[j][i]for i in range(N)for j in range(N)if i!=j and a[i][j]<INF and dist[j][i]<INF]
 assert cs
 return min(cs)
def crosscheck_one(z,ij):
 # Separate verification of a borderline comparison on each real set: minimum linear fee for the single prescribed precedence, via all 8192 subsets of these thirteen fixed atoms.
 N=z['b'];O=z['O'];P=z['P'];K=z['K'];assert N==13
 earlier,later=ij[1],ij[0];M=1<<N;ds=[10**21]*M;ds[0]=K;os=[0]*M
 for m in range(1,M):os[m]=os[m&(m-1)]+O[(m&-m).bit_length()-1]
 for m in range(M):
  for j in range(N):
   if m&(1<<j) or (j==later and not m&(1<<earlier)):continue
   a=m|1<<j;ds[a]=min(ds[a],ds[m]+os[m]*P[j])
 assert ds[-1]==z['floor'][ij]
def verify(raw):
 assert raw['version']=='T533/fixed-two-partitions/1'
 base=generated();ws=words(raw['root'],raw['teacher'])
 for d,F in enumerate(raw['partitions']):
  z=fixture(raw,d,base,ws);rel=set();loglim=[];rows=[]
  assert tuple(F['lengths'])==FAMILIES[d]
  for k,du in enumerate(F['rounds']):
   ok=allowed(z,rel);u=matching_dual(z,ok,du);assert u>=z['up']
   new=forced(z,u);assert rel<=new and all(i<j for i,j in new)
   if new!=rel:
    closest=min(z['floor'][ij]for ij in new-rel)
    margin=Fraction(u-z['up'],z['unit'])+Fraction(z['tcost']-closest,z['B']);assert margin<0
    loglim.append(margin)
   else:assert k==len(F['rounds'])-1
   rows.append((len(rel),sum(map(sum,ok)),u-z['up'],len(new),extensions(new)))
   rel=new
  assert forced(z,u)==rel
  assert u==z['up'] and sorted(z['par'])==list(range(z['N']))
  gap=other_loss(z,ok,du)
  tail=Fraction(-gap,z['unit'])+Fraction(z['tcost']-z['cmin'],z['B'])
  assert tail<0;loglim.append(tail)
  assert gap==[18983863379,64470263549][d]
  assert [(t[3],t[4])for t in rows]==[[(65,440),(65,440)],[(69,120),(73,16),(73,16)]][d]
  # Verify all threshold cuts are well separated; all comparisons in the proof above use exact integers.
  crosscheck_one(z,[(2,10),(7,11)][d])
  mx=max(loglim);assert mx<0
  print('family',d,'rounds',rows,'Cmin',z['cmin'],'best-other price deficit',gap)
  print('conditional other log upper',float(tail),'whole-domain other log upper',float(mx),'strict-score-upper',53.806371176051*math.exp(float(mx)),'fraction',str(mx))
if __name__=='__main__':
 path=Path(sys.argv[1])if len(sys.argv)>1 else HERE/'T533_private_certificate.json'
 verify(json.loads(path.read_text()))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T535_joint.py

<!-- EXACT_SOURCE {"name":"verify_T535_joint.py","bytes":4565,"sha256":"81ee08c768c48d8239076014de2cd55d802c82eae07742839a1091a2435b052c"} -->
~~~~python
"""Static verifier for *one* frozen R/dev3-free400 record and exactly the stated 24 cut positions.
Checks #T535 integer row/column duals, conditional true-cost floors, and a nonidentical-matching gap.
There is no competition optimizer, benchmark, or formal submission here."""
from pathlib import Path
from fractions import Fraction
from functools import lru_cache,cmp_to_key
import math,json
from verify_T533_certificate import FAMILIES,CASEHASH,TEACHERSHA,ROOTSHA,sig,allowed,matching_dual,forced,other_loss
from verify_T532_free400 import generated
HERE=Path(__file__).resolve().parent
def main():
 cert=json.loads((HERE/'T535_joint25_certificate.json').read_text());orig=json.loads((HERE/'T533_private_certificate.json').read_text())
 assert cert['version']=='T535/fixed-joint25/1' and cert['input_sha256']==CASEHASH and cert['teacher_sha256']==TEACHERSHA
 target=orig['teacher'];assert sig(target)==TEACHERSHA and sig(orig['root'])==ROOTSHA
 cuts0,cuts1=({sum(f[:i])for i in range(1,13)} for f in FAMILIES);cuts=sorted(cuts0|cuts1)
 assert not cuts0&cuts1 and cert['cuts']==cuts and len(cuts)==24
 ix,L,B,o,p,q,Q,S,R,sha=generated();assert sha==CASEHASH and B==10477810072210
 w=[int(ix[t-1])for t in target];n=len(w);b=25;N=26;assert n==400
 parts=[w[i:j]for i,j in zip([0]+cuts,cuts+[n])]
 def elemfee(w):
  cum=0;val=0
  for t in w:val+=(L+cum)*int(p[t])+int(o[t])*int(q[t]);cum+=int(o[t])
  return val
 OS=[sum(int(o[t])for t in a)for a in parts];PS=[sum(int(p[t])for t in a)for a in parts]
 K=sum(elemfee(a)for a in parts)
 def c(order):
  x=0;v=K
  for k in order:v+=x*PS[k];x+=OS[k]
  return v
 def cross(i,j):return OS[i]*PS[j]-OS[j]*PS[i]
 sm=list(sorted(range(b),key=cmp_to_key(lambda i,j:(cross(i,j)>0)-(cross(i,j)<0))))
 cmin=c(sm);cp=elemfee(w);assert c(range(b))==cp==5493323834250
 fl={}
 for ii,i in enumerate(sm):
  for j in sm[ii+1:]:
   assert cross(i,j)<0
   # Exchange lemma allows j,i adjacent in some optimum for only j precedes i.
   # Unlike the source of the certificates, compute every insertion of that pair into the other sorted singleton blocks.
   others=[t for t in sm if t not in (i,j)]
   fl[i,j]=min(c(others[:at]+[j,i]+others[at:])for at in range(len(others)+1))
 TG=int(sum(Q))+sum(int(S[x,y])for x,y in zip(w,w[1:]));assert TG==56856667
 den=500000*TG
 ut=[[0]*N for _ in range(N)]
 for i in range(b):
  for j in range(b):
   if i!=j:
    x,y=parts[i][-1],parts[j][0];ut[i][j]=500000*int(S[x,y])-TG*int(R[x,y])
 par=list(range(1,N))+[0];up=sum(ut[i][par[i]]for i in range(N))
 z={'N':N,'b':b,'U':ut,'par':par,'up':up,'unit':den,'cmin':cmin,'tcost':cp,'B':B,'floor':fl}
 rel=set();bounds=[];rows=[]
 assert len(cert['rounds'])==3
 for rid,du in enumerate(cert['rounds']):
  ok=allowed(z,rel);top=matching_dual(z,ok,du);assert top>=up
  nxt=forced(z,top)
  assert rel<=nxt and all(a<b for a,b in nxt)
  if nxt-rel:
   pr=min(fl[ij]for ij in nxt-rel)
   lim=Fraction(top-up,den)+Fraction(cp-pr,B);assert lim<0
   bounds.append(lim)
  else:assert rid==len(cert['rounds'])-1
  rows.append((sum(map(sum,ok)),top-up,len(nxt)));rel=nxt
 assert rows==[(650,6352193298,204),(247,0,227),(192,0,227)]
 gap=other_loss(z,ok,du);tail=Fraction(-gap,den)+Fraction(cp-cmin,B);bounds.append(tail)
 assert cmin==5488987739600 and gap==14392106742 and all(h<0 for h in bounds)
 global_log=max(bounds);assert global_log==Fraction(-10524047025846672571,14893333954122248101750000)
 req=[0]*b
 for a,k in rel:req[k]|=1<<a
 @lru_cache(None)
 def count(m):
  if m==(1<<b)-1:return 1
  return sum(count(m|1<<j)for j in range(b) if not (m>>j)&1 and not req[j]&~m)
 assert count(0)==1450553472 and count.cache_info().currsize==331
 # Illustrate a mixed-cut, legal complete solution in neither original #T533 domain.
 alt=w[:9]+w[12:135]+w[9:12]+w[135:];a0=set(zip(w,w[1:]));a1=set(zip(alt,alt[1:]));lost=a0-a1
 assert len(lost)==3 and all((w[j-1],w[j])in lost for j in (9,12,135))
 assert not {9,12,135}<=cuts0 and not {9,12,135}<=cuts1
 ca=elemfee(alt);ga=int(sum(Q))+sum(int(S[x,y]) for x,y in zip(alt,alt[1:]));ea=sum(int(R[x,y])for x,y in zip(alt,alt[1:]))
 assert (ca,ga,ea)==(5507495650286,56689852,24275) and ca<=B
 print('cuts',cuts,'25!',math.factorial(25),'post-order domains',rows)
 print('surviving linear extensions by partial-order only',count(0),'ideal-count',count.cache_info().currsize)
 print('cost minimum',cmin,'teacher fee',cp,'other assignment deficit',gap,'other-log final branch',float(tail))
 print('all-domain other-log upper',global_log,'score <=',53.806371176051*math.exp(float(global_log)))
if __name__=='__main__':main()

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T537_sibling_components.py

<!-- EXACT_SOURCE {"name":"verify_T537_sibling_components.py","bytes":6695,"sha256":"cbc6af20754ab53b1cb2e4a72b1b2d82cc723752bf6b2b673d467ba02454baca"} -->
~~~~python
"""One fixed archived two-parent support on each of two named synthetic R records.
Checks every 4/16 possible matchings and the single fixed seven-slot defect described in T537.
No general competition solver, no search beyond these named evidence domains, no network or writes.
Usage: python -B verify_T537_sibling_components.py path/to/t59-proof.jsonl
"""
import numpy as np,math,hashlib
def mix_fixture():
 n=500;rd=np.random.default_rng(1140611+int(hashlib.sha256(b'mix').hexdigest()[:7],16)+n*238);i=np.arange(n);L=int(rd.integers(1,200001));o=rd.integers(0,50001,n);p=rd.integers(1,10001,n);q=rd.integers(1,10001,n);Q=rd.integers(0,100001,n);S=rd.integers(0,100001,(n,n));R=rd.integers(0,1001,(n,n));ids=rd.permutation(n);edges=set()
 for _ in range(3*n):
  a=int(rd.integers(n-1));b=int(rd.integers(a+1,n));edges.add((a,b))
 win=np.column_stack([i*0,i*0+n-1])
 for rad,prob in ((max(10,n//3),.65),(4,.06)):
  sel=rd.random(n)<prob;win[sel,0]=np.maximum(0,i-rd.integers(0,rad+1,n))[sel];win[sel,1]=np.minimum(n-1,i+rd.integers(0,rad+1,n))[sel]
 np.fill_diagonal(S,0);np.fill_diagonal(R,0)
 cap=math.ceil(int(np.dot(L+np.cumsum(o)-o,p)+np.dot(o,q))*(1+.015));ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def records():
  yield f'{n} {L} {cap}'
  for t in ix:yield f'{fp(Q[t])} {o[t]} {p[t]} {q[t]}'
  for M in S,R:
   for t in ix:yield ' '.join(map(fp,M[t,ix].tolist()))
  yield str(len(edges))
  for a,b in sorted(edges):yield f'{ids[a]+1} {ids[b]+1}'
  for t in ix:yield f'{win[t,0]+1} {win[t,1]+1}'
 sha=hashlib.sha256(('\n'.join(records())+'\n').encode()).hexdigest();assert sha=='436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1',sha
 return ix,L,cap,o,p,q,Q,S,R,win,edges,sha
def evaluate(z,w):
 ix,L,cap,o,p,q,Q,S,R,W,edges,sha=z;a=np.array([ix[t-1]for t in w]);n=len(a);pos=np.empty(n,dtype=int);pos[a]=np.arange(n)
 C=int(np.dot(L+o[a].cumsum()-o[a],p[a])+np.dot(o[a],q[a]));T=int(Q.sum()+S[a[:-1],a[1:]].sum());E=int(R[a[:-1],a[1:]].sum());d=sum(pos[j]>=pos[k]for j,k in edges);nv=int(((pos<W[:,0])|(pos>W[:,1])).sum())
 raw=100*T/(int(Q.sum())+100000*(n-1))*math.exp(-C/cap-.000002*E)
 return C,T,E,int(d),nv,int(C>cap),raw,raw if d==0 and nv==0 and C<=cap else 0

from itertools import permutations
def seven(z,w,teacher):
 ix,L,B,o,p,q,Q,S,R,W,E,sha=z
 c0,t0,e0,dd,ww,h,*_=evaluate(z,w);tc,tg,te,*_=evaluate(z,teacher)
 left,right=475,482; assert w[left:right]==[499,150,129,170,318,218,490]
 mid=list(map(lambda x:int(ix[x-1]),w[left:right]));q0=int(ix[w[left-1]-1]);q1=int(ix[w[right]-1])
 edge=[(int(a),int(b))for a,b in E if a in mid and b in mid];bills={}
 def partial(pat):
  out=cost=s=e=0;u=q0
  for v in pat:
   cost+=out*int(p[v]);out+=int(o[v]);s+=int(S[u,v]);e+=int(R[u,v]);u=v
  return cost,s+int(S[u,q1]),e+int(R[u,q1])
 old=partial(mid);zmin=None;maxH=None;best=None;ct=[0,0,0];n=500
 rs=[]
 for candidate in permutations(mid):
  pos={u:i+left for i,u in enumerate(candidate)};a,b,c=partial(candidate)
  # crossing edges retain sides of the entire seven-slot interval; all violations originally inside it
  if any(not W[v,0]<=pos[v]<=W[v,1] for v in mid):ct[0]+=1;continue
  if any(pos[i]>=pos[j]for i,j in edge):ct[1]+=1;continue
  C,T,E=c0+a-old[0],t0+b-old[1],e0+c-old[2]
  if C>B:ct[2]+=1;continue
  H=B*(500000*(T-tg)-tg*(E-te))-500000*tg*(C-tc)
  sc=100*T/(int(Q.sum())+100000*499)*math.exp(-C/B-E*.000002)
  names=tuple(w[left+mid.index(v)]for v in candidate)
  rs.append((C,T,E,names))
  if maxH is None or H>maxH[0]:maxH=(H,names,sc)
  if best is None or sc>best[0]:best=(sc,names,C,T,E,H)
 print('skipped-window,DAG,budget',ct,'struct+legal',5040-sum(ct),'#insideedges',len(edge),'inside',sorted((w[left+mid.index(i)],w[left+mid.index(j)])for i,j in edge))
 print('max tangent',maxH,'delta upper log',maxH[0]/(B*500000*tg),'best',best)
 # cross-check the actual winning sequence with full graph independent evaluator
 out=w[:left]+list(best[1])+w[right:];print('fullbest',evaluate(z,out),hashlib.sha256((' '.join(map(str,out))+'\n').encode()).hexdigest())
 hlist=[]
 for C,T,E,names in rs:
  if names==best[1]:continue
  h2=B*(500000*(T-best[3])-best[3]*(E-best[4]))-500000*best[3]*(C-best[2]);hlist.append((h2,names))
 print('against best H2 runner',max(hlist),'upperlog',max(hlist)[0]/(500000*best[3]*B))
 assert max(hlist)[0]<0
 return best

def successor(lst):
 a=[0]+lst;out=[0]*len(a)
 for u,v in zip(a,a[1:]+a[:1]):out[u]=v
 return out
def components(nexts):
 seen=set();res=[]
 for x in range(len(nexts)):
  if x in seen:continue
  s=x;cur=[]
  while s not in seen:cur.append(s);seen.add(s);s=nexts[s]
  assert s==x;res.append(cur)
 return res
def check(data,kind):
 from verify_T532_free400 import generated
 if kind=='free400':
  ix,L,B,O,p,q,Q,S,R,sha=generated();n=400;z=(ix,L,B,O,p,q,Q,S,R,np.array([[0,n-1]]*n),set(),sha)
  lo,hi='T43_8','T43_2';expected=(4,3,3,53.79733228455322,53.806371176051)
 else:
  assert kind=='mix500';z=mix_fixture();n=500;lo,hi='T43_2','T43_8';expected=(16,6,3,34.65470508566693,34.655229250152836)
 A=next(t for t in data if t['case']=='dev3-'+kind and t['tag']==lo);B1=next(t for t in data if t['case']=='dev3-'+kind and t['tag']==hi)
 assert A['root']==B1['root'] and A['input']==B1['input']==z[-1]
 P,A1,B2=A['root'],A['target'],B1['target'];assert P[0]==A1[0] and P[-1]==A1[-1]
 pp=successor(P);aa=successor(A1);inv=[0]*len(pp)
 for i,x in enumerate(pp):inv[x]=i
 cyc=[c for c in components([inv[t]for t in aa])if len(c)>1]
 assert sorted(map(len,cyc))==([3,117]if kind=='free400'else[3,6,20,21])
 best=-1;routes=legal=0;badword=None
 for mask in range(1<<len(cyc)):
  h=pp[:]
  for i,c in enumerate(cyc):
   if mask>>i&1:
    for t in c:h[t]=aa[t]
  parts=components(h)
  if len(parts)!=1:continue
  w=parts[0][1:]; assert sorted(w)==list(range(1,n+1));routes+=1
  assert all((u,v)in set(zip(P,P[1:]))|set(zip(A1,A1[1:]))for u,v in zip(w,w[1:]))
  cost,good,risk,dag,win,over,raw,sc=evaluate(z,w)
  if not dag and not win and not over:legal+=1;best=max(best,sc)
  print(kind,mask,cost,good,risk,'bad:',dag,win,over,'original',sc)
  if kind=='mix500'and mask==2:
   assert (dag,win,over)==(1,0,0);badword=w
 hi_score=evaluate(z,B2)[-1]
 assert (1<<len(cyc),routes,legal)==expected[:3]
 assert abs(best-expected[3])<1e-11 and abs(hi_score-expected[4])<1e-11 and best<hi_score
 print('domain',kind,'best',best,'higher teacher',hi_score)
 if badword is not None:seven(z,badword,B2)
if __name__=='__main__':
 import sys,json
 if len(sys.argv)!=2:raise SystemExit('Supply R offline10h/evidence/t59-proof.jsonl')
 with open(sys.argv[1],encoding='utf-8-sig')as f:data=[json.loads(s)for s in f if s.strip()]
 check(data,'free400');check(data,'mix500')

~~~~
<!-- END_EXACT_SOURCE -->
