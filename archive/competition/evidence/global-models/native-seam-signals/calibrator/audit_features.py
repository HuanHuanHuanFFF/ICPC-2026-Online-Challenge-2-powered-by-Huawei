#!/usr/bin/env python3
"""Small bounded independent oracle: literal complete schedules, no auxiliary data."""
from features import *
import argparse,hashlib,io,itertools,json,random,subprocess
sys.path.insert(0,str(H.parent));from fixtures import write_in,fee,order_bytes
p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();exe=a.tmp/'calibrator';rows=[]
# DAG, windows, integer weights each draw independent, randomized task labels to avoid order anchors.
for sd in range(42):
    rng=random.Random(383822100+sd);n=[1,2,3,4,5,6,7,8,5,6,7][sd%11];L=rng.choice([1,200000,rng.randrange(1,200001)]);w=list(range(n));rng.shuffle(w)
    J=[(0 if sd%5==0 else rng.randrange(100001),rng.choice([0,50000,rng.randrange(50001)]),rng.choice([1,10000,rng.randrange(1,10001)]),rng.choice([1,10000,rng.randrange(1,10001)]))for i in w]
    W=[None]*n;D=[]
    for k,u in enumerate(w):
        W[u]=rng.choice([(0,n-1),(rng.randrange(k+1),rng.randrange(k,n)),(k,k)]if sd%4 else[(0,n-1)])
        for v in w[k+1:]:
            if rng.random() < (.02,.15,.40)[sd%3]:D.append((u,v))
    S=[[0 if sd%7==0 else rng.randrange(100001) for _ in w]for _ in w];R=[[rng.randrange(1001)if sd%8 else 0 for _ in w]for _ in w];B=fee(J,w,L)+rng.choice([0,1,10**12]);buf=io.StringIO();write_in(J,buf,W,D,S,R,L,B);raw=buf.getvalue().encode();I=Instance.read(io.BytesIO(raw));X,valid,h,sink,cs=compute(I)
    c0=min(fee(J,z,L)for z in itertools.permutations(w));uncon_pair={(u,v):10**18 for u in w for v in w if u!=v};count=tot=0;physical=set()
    anc={u:set()for u in w};desc={u:set()for u in w}
    for u in w:
        for a1,b1 in D:
            if b1==u:anc[u].add(a1);anc[u]|=anc[a1]
    for u in reversed(w):
        for a1,b1 in D:
            if a1==u:desc[u].add(b1);desc[u]|=desc[b1]
    for z in itertools.permutations(w):
        val=fee(J,z,L);es=list(zip(z,z[1:]));tot+=1
        for u,v in es:uncon_pair[u,v]=min(uncon_pair[u,v],val)
        pos={x:i for i,x in enumerate(z)}
        if val<=B and all(W[u][0]<=pos[u]<=W[u][1]for u in w)and all(pos[u]<pos[v]for u,v in D):
            count+=1;physical.update(es);assert all(valid[u,v]for u,v in es),(sd,z,'safe filter rejected real edge')
    # Rebuild join model independently by the literal pair contribution over the contracted list; check all pairs.
    checked=0
    def pairH(o,p):return sum(min(j[1]*p,o*j[2]) for j in J)
    for u,v in uncon_pair:
        au,bu=J[u][1:3];av,bv=J[v][1:3];dj=pairH(au+av,bu+bv)-pairH(au,bu)-pairH(av,bv)+max(0,au*bv-av*bu);assert c0+dj==uncon_pair[u,v],(sd,u,v,'money lower bound')
        if not valid[u,v]:continue
        extraA=anc[v]-anc[u]-{u,v};extraZ=desc[u]-desc[v]-{u,v}
        r1=sum(max(0,J[t][1]*bu-au*J[t][2])for t in extraA);r2=sum(max(0,av*J[t][2]-J[t][1]*bv)for t in extraZ)
        expected=[np.log1p(dj*n/B),np.log1p(r1*n/B),np.log1p(r2*n/B),len(extraA)/n,len(extraZ)/n]
        assert np.allclose(X[u,v,[8,9,10,14,15]],expected,rtol=1e-6,atol=1e-12),(sd,u,v,expected)
        checked+=1
    for arm in range(5):
        d=subprocess.run([exe,'--ranks','--k','500','--arm',str(arm)],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);ls=d.stdout.decode().splitlines();assert len(ls)==n and all(set(int(t)-1 for t in s.split())==set(np.flatnonzero(valid[u]))for u,s in enumerate(ls))
        c=subprocess.run([exe,'--arm',str(arm)],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);jr=I.judge(c.stdout,True);slog=json.loads(c.stderr);assert jr.get('reason')in('ok','budget') and jr['C']==slog['final_C'] and abs(float(jr['score'])-slog['final'])<1e-9
    rows.append(dict(seed=383822100+sd,n=n,original_orders=tot,legal_orders=count,actual_arcs=len(physical),admissible=checked,directed_pair_brute_bounds=len(uncon_pair),input_sha256=hashlib.sha256(raw).hexdigest()))
(H/'micro-check.json').write_text(json.dumps({'raw':rows,'totals':{k:sum(x[k]for x in rows)for k in ['original_orders','legal_orders','actual_arcs','admissible','directed_pair_brute_bounds']},'entry_runs':10*len(rows)},indent=1,sort_keys=True)+'\n')
