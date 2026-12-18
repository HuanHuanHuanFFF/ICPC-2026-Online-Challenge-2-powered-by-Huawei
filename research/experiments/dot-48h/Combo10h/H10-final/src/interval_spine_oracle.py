"""Independent complete assembly enumeration against variable-cut true-fee labels."""
from pathlib import Path
import itertools,random,json,sys,subprocess,hashlib,math
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/interval-spine-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(19239044939017)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
    m=1;v=0
    for x in a:
       _,o,p,r=V[x-1];v+=m*p+o*r;m+=o
    return v
def data(f,n,B,V,G,risk,W,arcs):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*risk,(len(arcs),),*arcs,*W]))+'\n')
    return Instance(f)
def run(I,f,origin,kind,options=()):
    appendix=word(origin)+'\n'+str(len(options))+'\n'+''.join(f'{t} {len(a)} {word(a)}\n'for t,a in options)
    r=subprocess.run(['bin/intervalspine-'+kind],input=f.read_bytes()+appendix.encode(),capture_output=True,check=True,timeout=3)
    q=I.judge(r.stdout);assert q['valid'],(f,q,r.stderr)
    return q,list(map(int,r.stdout.split())),r.stderr.decode().split()
unclipped=exact=arcs_cnt=cases=paths=valid_n=0;maxloss=0.;clipped=0
for seed in range(160):
    n=R.randrange(7,13);ids=list(range(1,n+1))
    V=[(R.randrange(11),R.randrange(30),R.randrange(2,15),1)for _ in ids]
    W=[(R.randrange(1,i+1),R.randrange(i,n+1))if seed%2 else (1,n)for i in ids]
    arcs=[(x,y)for x in ids for y in ids[x:]if R.random()<.19]
    G=[[R.randrange(101)for _ in ids]for _ in ids];risk=[[f'{R.randrange(1001)/1000:.3f}'for _ in ids]for _ in ids]
    o={}
    for t in ids:
       o[t]=[(t,)]
       for k in (2,3,4):
          if t+k-1>n:continue
          a=list(range(t,t+k))
          for w in itertools.permutations(a):
             if list(w)==a or R.random()<.36:continue
             order={x:s for s,x in enumerate(w,t)}
             if not all(W[x-1][0]<=order[x]<=W[x-1][1] for x in w):continue
             if any(order[l]>=order[r]for l,r in arcs if l in order and r in order):continue
             o[t].append(w)
    def full(t):
       if t>n:yield ()
       else:
          for w in o[t]:
             for v in full(t+len(w)):yield w+v
    B=fee(ids,V)+R.randrange(0,64)
    f=D/'last.in';I=data(f,n,B,V,G,risk,W,arcs)
    best=0
    for w in full(1):
       paths+=1
       q=I.judge(word(w).encode())
       if q['valid']:valid_n+=1;best=max(best,q['score'])
    opts=[(i,u) for i,a in o.items()for u in a[1:]]
    got,w,t=run(I,f,ids,'audit',opts);q=float(got['score'])
    un=int(t[2])==0
    assert q<=best+2e-10
    if un:assert abs(q-best)<2e-10
    unclipped+=un;clipped+=not un;exact+=abs(q-best)<2e-10;maxloss=max(maxloss,best-q)
    cases+=1;arcs_cnt+=len(opts)
rows=[]
for mode,x0,y0,n in [('cross-budget',9,61,80),('touching-seam',21,23,51)]:
    ids=list(range(1,n+1));W=[(x,x)for x in ids]
    for i in (x0,y0):W[i-1]=W[i]=(i,i+1)
    V=[(2,4,1,1)for _ in ids]
    if mode=='cross-budget':
       for i,o0 in ((x0,0),(x0+1,6),(y0,6),(y0+1,0)):V[i-1]=(2,o0,1,1)
    G=[[0]*n for _ in ids];risk=[[0]*n for _ in ids]
    for x,y in zip(ids,ids[1:]):G[x-1][y-1]=20
    a,b,c,d=x0,x0+1,y0,y0+1
    def set_g(x,y,g):G[x-1][y-1]=g
    if mode=='cross-budget':
       for x,y,g in ((a-1,b,60),(b,a,55),(a,b+1,65),(c-1,d,15),(d,c,15),(c,d+1,15)):set_g(x,y,g)
    else:
       for x,y,g in ((a-1,b,20),(b,a,20),(d,c,20),(c,d+1,20),(a,d,100)):set_g(x,y,g)
    B=fee(ids,V);f=D/(mode+'.in');I=data(f,n,B,V,G,risk,W,[])
    known=[]
    for aa,bb in itertools.product(range(2),repeat=2):
       o=ids.copy()
       if aa:o[a-1],o[b-1]=o[b-1],o[a-1]
       if bb:o[c-1],o[d-1]=o[d-1],o[c-1]
       known.append(I.judge(word(o).encode()))
    assert known[0]['valid'] and known[1]['valid'] and known[1]['score']<known[0]['score']<known[3]['score']
    if mode=='cross-budget':assert not known[2]['valid']
    else:assert known[2]['valid'] and known[2]['score']<known[0]['score']
    got,sol,pilot=run(I,f,ids,'replay')
    audit,_,trace=run(I,f,ids,'audit',[(a,(b,a)),(c,(d,c))])
    for q in [got,audit]:assert abs(q['score']-known[3]['score'])<2e-10
    rows.append(dict(kind=mode,input_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),
        scores=[z['score'] if z['valid']else None for z in known],exact=got['cost']==B,
        actual=got['score'],stage=pilot,restricted_stage=trace))
report=dict(cases=cases,all_segment_paths=paths,legal_paths=valid_n,patch_options=arcs_cnt,
    unclipped=unclipped,clipped=clipped,exact=exact,max_loss=maxloss,positive=rows)
(D/'summary.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report),flush=True)
