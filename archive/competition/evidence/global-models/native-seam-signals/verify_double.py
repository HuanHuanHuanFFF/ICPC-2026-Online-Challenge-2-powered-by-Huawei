#!/usr/bin/env python3
"""Full independent bounded double-cover oracle: no C++ algebra, no min-cut implementation.
Recover all displacement implications/exclusions by complete original-permutation feasibility.
Derive every quadratic coefficient from old, one, two physical orders. Then enumerate both
copies of candidate binary labels directly, compare exact integer doubled upper with C++.
"""
import argparse,io,hashlib,json,random,subprocess,sys
from pathlib import Path
from fixtures import write_in,order_bytes,fee
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def runone(seed,bin,p):
    r=random.Random(seed);n=r.randrange(8,14);d=r.randrange(max(3,(n+1)//2-1),min(n-2,(n+1)//2+2));N=n-d
    root=list(range(n));r.shuffle(root);pos0={x:i for i,x in enumerate(root)};J=[(r.randrange(1,100001),r.randrange(50001),r.randrange(1,10001),r.randrange(1,10001))for _ in root]
    S=[[r.randrange(100001)for _ in root]for _ in root];R=[[r.randrange(1001)for _ in root]for _ in root];W=[(0,n-1)]*n;D=[];L=r.randint(1,200000);B=fee(J,root,L)+r.randrange(501)
    if seed%5 in (3,4):
        for i,x in enumerate(root):
            if r.randrange(3)==0:W[x]=(r.randrange(i+1),r.randrange(i,n))
    if seed%5 in (1,3,4):
        for i in range(n):
            for j in range(i+1,n):
                if r.random()<(0.04 if seed%5==1 else .11):D.append((root[i],root[j]))
    if seed%5==2:J=[(q,0,p,jq)for q,o,p,jq in J];B=fee(J,root,L)
    f=io.StringIO();write_in(J,f,W,D,S,R,L,B);rd=f.getvalue().encode();p.write_bytes(order_bytes(root))
    def ordm(m):
        w=root.copy()
        for i in range(N):
            if m>>i&1:w[i],w[i+d]=w[i+d],w[i]
        return w
    def geo(w):
        ps={x:j for j,x in enumerate(w)}
        return all(W[x][0]<=ps[x]<=W[x][1]for x in w)and all(ps[x]<ps[y]for x,y in D)
    def val(w):
        c=sum(p*L+o*q for _,o,p,q in J)+sum(J[w[i]][1]*J[w[j]][2]for i in range(n)for j in range(i+1,n))
        return c,sum(S[x][y]for x,y in zip(w,w[1:])),sum(R[x][y]for x,y in zip(w,w[1:]))
    c0,g0,r0=val(root);X=sum(x[0]for x in J)+g0
    def tangent(m):
        c,g,rr=val(ordm(m));return 500000*B*(g-g0)-B*X*(rr-r0)-500000*X*(c-c0)
    feasible=[];ct={0:0}
    for m in range(1<<N):
        if m and (m.bit_length()-1)-((m&-m).bit_length()-1)>d-2:continue
        if geo(ordm(m)):feasible.append(m);ct[m]=tangent(m)
    live=[i for i in range(N)if any(m>>i&1 for m in feasible)];M=len(live)
    inc=[set()for _ in live];banned=[0]*M;un=[tangent(1<<t)for t in live];pair=[]
    for i in range(M):
        for j in range(M):
            if all(not(m>>live[i]&1)or m>>live[j]&1 for m in feasible):inc[i].add(j)
            if not any(m>>live[i]&1 and m>>live[j]&1 for m in feasible):banned[i]|=1<<j
    for i in range(M):
        for j in range(i+1,M):
            if banned[i]>>j&1:continue
            x,y=live[i],live[j];v=tangent((1<<x)|(1<<y))-tangent(1<<x)-tangent(1<<y)
            if j in inc[i]:un[i]+=v
            elif i in inc[j]:un[j]+=v
            elif v:pair.append((i,j,v))
    # X,U are the two labelings. Only CROSS exclusions apply; each labeling separately is closed,
    # but need not avoid conflicts with itself. Coherent X=U recovers twice the true objective.
    closed=[]
    for b in range(1<<M):
        if any((b>>i&1) and any(not(b>>j&1)for j in inc[i])for i in range(M)):continue
        mask=sum(banned[i] for i in []) # 0, then set union (not arithmetic sum)
        for i in range(M):
            if b>>i&1:mask|=banned[i]
        linear=sum(un[i]for i in range(M)if b>>i&1)+sum(v for i,j,v in pair if v>0 and b>>i&1 and b>>j&1)
        closed.append((b,mask,linear))
    neg=[(i,j,v)for i,j,v in pair if v<0];upper=0;checked=0
    for A,dead,ax in closed:
        for U,_,uv in closed:
            if dead&U:continue
            zz=ax+uv+sum(v*((A>>i&1)*(U>>j&1)+(U>>i&1)*(A>>j&1))for i,j,v in neg)
            upper=max(upper,zz);checked+=1
    res=subprocess.run([bin,'--root',p,'--d',str(d)],input=rd,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);cc=json.loads(res.stdout)
    assert int(cc['full_numerator_upper_twice'])==upper and cc['individually_reachable_cols']==M and upper>=2*max(ct.values()),(seed,upper,cc)
    return dict(seed=seed,n=n,d=d,live=M,free_terms=len(pair),physical_feasible=len(feasible),doubled_label_pairs=checked,upper_twice=str(upper),original_max=str(max(ct.values())),strict_relaxation_gap=upper>2*max(ct.values()))
p=argparse.ArgumentParser();p.add_argument('--binary',type=Path,required=True);p.add_argument('--tmp',type=Path,required=True);p.add_argument('--count',type=int,default=100);a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True)
rows=[runone(81571300+s,a.binary.resolve(),a.tmp/'independent_root.ord')for s in range(a.count)]
print(json.dumps({'method':'complete full original orders for geometry/coefficient recovery, exhaustive doubled labelings, exact Python integers vs C++ max flow','source_sha':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'cases':len(rows),'totals':{k:sum(x[k]for x in rows)for k in ('free_terms','physical_feasible','doubled_label_pairs','strict_relaxation_gap')},'rows':rows},indent=1,sort_keys=True))
