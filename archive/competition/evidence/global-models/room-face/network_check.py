#!/usr/bin/env python3
"""Independent small exact flow-support checks; rational arithmetic, no timing."""
import argparse,json,random
from dataclasses import dataclass
from fractions import Fraction as F
from pathlib import Path
from room_face import Option,Rooms

@dataclass(frozen=True)
class Edge:
    a:int;b:int;H:int;C:int;R:int

def null(A,n):
    B=[list(map(F,a)) for a in A];piv=[];row=0
    for col in range(n):
        k=next((i for i in range(row,len(B)) if B[i][col]),None)
        if k is None:continue
        B[row],B[k]=B[k],B[row]
        v=B[row][col];B[row]=[x/v for x in B[row]]
        for t,b in enumerate(B):
            if t==row or not b[col]:continue
            v=b[col];B[t]=[x-v*y for x,y in zip(b,B[row])]
        piv.append(col);row+=1
        if row==len(B):break
    f=next((j for j in range(n)if j not in piv),None)
    if f is None:return None
    d=[F(0)]*n;d[f]=F(1)
    for i,j in enumerate(piv):d[j]=-B[i][f]
    assert all(sum(x*y for x,y in zip(a,d))==0 for a in A)
    return d

def endpoints(n,E,S=None):
    o=[[]for _ in range(n)]
    for i,e in enumerate(E):
        if S is None or i in S:o[e.a].append(i)
    def rec(v):
        if v==n-1:
            yield ();return
        for e in o[v]:
            for p in rec(E[e].b):yield (e,)+p
    return list(rec(0))

def flatten(E,p):return Option(sum(E[i].H for i in p),sum(E[i].C for i in p),sum(E[i].R for i in p),p)

def verify(n,E,B,base,fat=None):
    P=endpoints(n,E);assert len(P)>0
    t=Rooms([[flatten(E,p) for p in P]],B,base);best=t.optimize()
    H,C,R=best['opt'];mp=best['ν']
    keep=bool(mp)
    w=best['support'][0]
    arc={}
    for p,z in w.items():
        for j in P[p]:arc[j]=arc.get(j,F(0))+z
    if fat is not None:
        arc=fat.copy()
        work=(base[0]+sum(E[j].H*x for j,x in arc.items()),
              base[1]+sum(E[j].C*x for j,x in arc.items()),
              base[2]+sum(E[j].R*x for j,x in arc.items()))
        assert work[0]==H and work[1]<=B and (not mp or work[1]==C) and t.t(work)==t.t((H,C,R))
        H,C,R=work
    def vert(a):
        vv={E[j].a for j in a}|{E[j].b for j in a}
        return len(a)-len(vv)+1
    before=vert(arc);steps=0
    while vert(arc)>1+keep:
        support=sorted(arc)
        A=[[int(E[j].a==v)-int(E[j].b==v)for j in support]for v in range(n)]
        A.append([E[j].H for j in support])
        zc=[E[j].C for j in support]
        if keep:A.append(zc)
        d=null(A,len(support));assert d is not None and any(d)
        if not keep and sum(x*y for x,y in zip(zc,d))>0:d=[-x for x in d]
        r=min(arc[j]/(-x)for j,x in zip(support,d) if x<0)
        arc={j:arc[j]+r*x for j,x in zip(support,d)if arc[j]+r*x}
        assert min(arc.values())>0 and all(x<=1 for x in arc.values())
        steps+=1
    VV=(base[0]+sum(E[j].H*x for j,x in arc.items()),
        base[1]+sum(E[j].C*x for j,x in arc.items()),
        base[2]+sum(E[j].R*x for j,x in arc.items()))
    assert VV[0]==H and VV[1]<=C and (not mp or VV[1]==C) and t.t(VV)==t.t((H,C,R))
    for v in range(n):
        assert sum((int(E[j].a==v)-int(E[j].b==v))*x for j,x in arc.items())==int(v==0)-int(v==n-1)
    PF=endpoints(n,E,arc)
    assert 1<=len(PF)<=2**vert(arc)
    masks={sum(1<<i for i in a)^sum(1<<i for i in PF[0])for a in PF}
    assert len(masks)==len(PF)
    dev=[flatten(E,p)for p in PF]
    assert min(q.c+base[1]for q in dev)<=B
    def linear(o):return F(o.h,H)-(F(1,B)+mp)*o.c-F(o.r,500000)
    assert all(linear(a)==max(map(linear,t.opts[0])) for a in dev)
    return dict(original_paths=len(P),before_cycle_rank=before,after_cycle_rank=vert(arc),
                surviving_paths=len(PF),steps=steps,positive_budget_price=bool(mp))

def synthetic(k):
    d=random.Random(k);layers=[(0,)];p=1
    for i in range(d.randrange(4,8)):
        w=2 if i%3 else d.randrange(2,4)
        layers.append(tuple(range(p,p+w)));p+=w
    layers.append((p,))
    E=[]
    for A,B in zip(layers,layers[1:]):
        for a in A:
            for b in B:
                if (a,b)!=(A[0],B[0]) and d.randrange(8)<2:continue
                E.append(Edge(a,b,d.randrange(1,40000),d.randrange(1,77),d.randrange(1001)))
    start=(80000,2500,0);ss=[flatten(E,u).c for u in endpoints(p+1,E)]
    B=start[1]+min(ss)+(max(ss)-min(ss))*d.choice([0,19,33,47,71,91,100])//100
    return p+1,E,B,start

def graph_two_exact():
    a=[Edge(0,1,0,0,0),Edge(0,1,4000,1,500),Edge(1,2,0,0,0),Edge(1,2,3000,1,0)]
    return verify(3,a,1000001,(996500,1000000,0))

def fat_flow(active):
    K=11;n=K+1;base=(996000,1000000 if active else 900000,0)
    a=[]
    for i in range(K):
        if active:
            a += [Edge(i,i+1,0,0,0),Edge(i,i+1,3000,3,0)]
        else:
            a += [Edge(i,i+1,0,0,1),Edge(i,i+1,0,2,0)]
    if active:
        B=base[1]+17;v=F(17,3*K)
    else:
        B=1000000;v=F(1,2)
    x={2*i+j:(1-v if j==0 else v)for i in range(K)for j in range(2)}
    return verify(n,a,B,base,x)

def main():
    p=argparse.ArgumentParser();p.add_argument('--emit',type=Path);a=p.parse_args()
    L=[verify(*synthetic(i+76712))for i in range(56)];q=graph_two_exact()
    assert q['after_cycle_rank']==2 and q['surviving_paths']==4
    busy=fat_flow(True);free=fat_flow(False)
    assert busy['steps']==9 and busy['after_cycle_rank']==2 and busy['positive_budget_price']
    assert free['steps']==10 and free['after_cycle_rank']==1 and not free['positive_budget_price']
    r=dict(fat_budget_bound_face=busy,fat_zero_budget_shadow=free,random_dags=len(L),literal_paths=sum(a['original_paths']for a in L),
           applied_null_steps=sum(a['steps']for a in L),
           max_before=max(a['before_cycle_rank']for a in L),max_after_random=max(a['after_cycle_rank']for a in L),
           support_paths_after_max=max(a['surviving_paths']for a in L),two_cycle_four_path=q,row=L)
    print({k:v for k,v in r.items()if k!='row'})
    if a.emit:a.emit.write_text(json.dumps(r,indent=2)+'\n')
if __name__=='__main__':main()
