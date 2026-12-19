"""Independent integer assignment lower certificate on the same four preregistered clocks.
Includes complete dual rows/slots and a labelled attaining permutation when its native DAG holds.
"""
from heapq import heappop,heappush
from pathlib import Path
from hashlib import sha256
import json
from owned_field import parse,D
from ordered_blocks import OrderedBlocks
from projected_fee import raw_full,possible_ranks
from pin_oracle import Pins

def ssp(costs):
    n=len(costs);N=2*n+2;s=2*n;t=s+1;G=[[] for _ in range(N)];available=[]
    def add(u,v,c):
        A=[v,c,1,len(G[v])];B=[u,-c,0,len(G[u])];G[u].append(A);G[v].append(B);return A
    for i,row in enumerate(costs):
        add(s,i,0);es={}
        for j,c in row.items():es[j]=add(i,n+j,c)
        available.append(es)
    for j in range(n):add(n+j,t,0)
    pot=[0]*N
    for _ in range(n):
        ds=[None]*N;ds[s]=0;prev=[None]*N;Q=[(0,s)]
        while Q:
            d,u=heappop(Q)
            if ds[u]!=d:continue
            for k,(v,w,cap,rev) in enumerate(G[u]):
                if not cap:continue
                rw=w+pot[u]-pot[v];assert rw>=0
                nd=d+rw
                if ds[v] is None or nd<ds[v]:ds[v]=nd;prev[v]=(u,k);heappush(Q,(nd,v))
        if ds[t] is None:return None
        for u,x in enumerate(ds):
            if x is not None:pot[u]+=x
        v=t
        while v!=s:
            u,k=prev[v];edge=G[u][k];edge[2]-=1;G[v][edge[3]][2]+=1;v=u
    return [next(j for j,e in row.items() if not e[2]) for row in available]

def dual_from_permutation(costs,assigned):
    n=len(costs);arc=[(assigned[i],j,c-costs[i][assigned[i]]) for i,row in enumerate(costs) for j,c in row.items()]
    V=[0]*n
    for _ in range(n):
        changed=False
        for a,b,delta in arc:
            if V[b]>V[a]+delta:V[b]=V[a]+delta;changed=True
        if not changed:break
    else:raise AssertionError("negative cycle, proposed permutation not optimal")
    U=[row[assigned[i]]-V[assigned[i]] for i,row in enumerate(costs)]
    dual=sum(U)+sum(V)
    assert all(U[i]+V[j]<=c for i,row in enumerate(costs) for j,c in row.items())
    assert len(set(assigned))==n and all(U[i]+V[j]==costs[i][j] for i,j in enumerate(assigned))
    assert dual==sum(costs[i][j] for i,j in enumerate(assigned))
    return U,V,dual

def solve():
    path=D/'field-owned/raw/narrow-zip-0.in';n,L,B,O,p,q,Qm,G,R,edges,wins,h=parse(path)
    assert h=='8c726dfff5ae6cfa1cba13f468503cf2530ddc9304fcc3886d6f16edd512b6b5' and set(p)=={4}
    blocks=[(87,200),(194,107)];S=OrderedBlocks(wins,edges,blocks);D1,D2=possible_ranks(S);pins=Pins(S);z=[]
    C0=L*sum(p)+sum(a*b for a,b in zip(O,q))
    for x in D1:
        for y in D2:
            if not pins.accepts([(1,x),(2,y)]):continue
            starts=(x,y+2);markslot={u:s+i for s,b in zip(starts,blocks) for i,u in enumerate(b)};used=set(markslot.values())
            m=[-1]+[markslot[i] for i in S.marked]
            cs=[]
            for i in range(n):
                if i in markslot:slots=[markslot[i]]
                else:
                    l,r=wins[i]   # Deliberately ignore every DAG edge and all role/date propagation for the lower bound.
                    slots=[s for s in range(l,r+1) if s not in used]
                cs.append({t:4*O[i]*(n-1-t) for t in slots})
            sol=ssp(cs);assert sol is not None
            U,V,dual=dual_from_permutation(cs,sol)
            assert all(wins[i][0]<=sol[i]<=wins[i][1] for i in range(n))
            order=sorted(range(n),key=lambda i:sol[i]);viol=[[u+1,v+1] for u,v in edges if sol[u]>=sol[v]]
            raw=raw_full(order,O,p,q,L);assert raw==C0+dual>B
            z.append(dict(starts_0based=starts,external_ranks=[x,y],allowed_assignment_edges=sum(map(len,cs)),fixed_cost=C0,exact_assignment_min=C0+dual,
                          excess_over_original_B=C0+dual-B,violated_native_DAG_arcs=viol,
                          native_exact_fee_certified=not viol,row_potentials=U,seat_potentials=V,permutation_1based=[i+1 for i in order]))
    assert len(z)==4
    possible={tuple(case['starts_0based']) for case in z};reject=[]
    for a0 in range(max(wins[v][0]-j for j,v in enumerate(blocks[0])),min(wins[v][1]-j for j,v in enumerate(blocks[0]))+1):
        for b0 in range(max(wins[v][0]-j for j,v in enumerate(blocks[1])),min(wins[v][1]-j for j,v in enumerate(blocks[1]))+1):
            if (a0,b0) in possible or a0+len(blocks[0])>b0:continue
            frozen=wins[:]
            for ss,word in zip((a0,b0),blocks):
                for j,v in enumerate(word):frozen[v]=(ss+j,ss+j)
            shortest=None
            for al in range(n):
                count=[0]*n
                for lo,hi in frozen:
                    if lo>=al:count[hi]+=1
                running=0
                for be in range(al,n):
                    running+=count[be]
                    if running>be-al+1:
                        rec=(be-al,al,be,running)
                        if shortest is None or rec<shortest:shortest=rec
            assert shortest is not None
            _,al,be,d=shortest
            ids=[v+1 for v,(lo,hi) in enumerate(frozen) if al<=lo and hi<=be]
            assert len(ids)==d
            reject.append(dict(starts_0based=[a0,b0],interval_0based=[al,be],row_IDs_1based=ids))
    assert len(reject)==12
    return dict(raw_interval_only=True,other_native_candidate_pairs_with_Hall_witness=reject,scope="post-registration independent confirmation, same two blocks and all four clocks, no change in selection",
                file=path.name,source_sha256=h,B=B,marked_words_1based=[[v+1 for v in b] for b in blocks],all_projected_pairs=z)
if __name__=="__main__":
    data=solve();p=D/'new-owned-narrow-dual.json';p.write_text(json.dumps(data,separators=(',',':'))+'\n')
    for x in data['all_projected_pairs']:print(x['starts_0based'],x['allowed_assignment_edges'],x['exact_assignment_min'],x['excess_over_original_B'],x['native_exact_fee_certified'])
    print("certificate_sha256",sha256(p.read_bytes()).hexdigest())
