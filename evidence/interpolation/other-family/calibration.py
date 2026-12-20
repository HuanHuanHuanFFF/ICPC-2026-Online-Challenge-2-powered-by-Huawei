"""Blinded paired measurements for fixed records, with a within-row conditional control."""
import os
for key in ('OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS'):
    os.environ[key]='1'
import json
from decimal import Decimal as D, localcontext
import csv
import random
import numpy as np

from records import HERE, PAIRS, panels, decompose, seams
from valleys import graph_threshold
from certificates import witness
from joint import response

REPEATS=256
SEED=20261220


def edges_for_control(g, a, b, who):
    fixed=set(zip(a,a[1:]))|set(zip(b,b[1:]))
    choices={}
    for j,(u,v) in enumerate(zip(who,who[1:])):
        if min(u,v)<0 or u==v: continue
        for src,dest,tag in [(a[j],b[j+1],v),(b[j],a[j+1],u)]:
            assert (src,dest) not in fixed
            choices.setdefault(src,[]).append((dest,(1<<u)|(1<<v),1<<tag))
    return choices,fixed


def control(g,a,b,who,records,lo,k,rng):
    choices,fixed=edges_for_control(g,a,b,who)
    m=len(records)
    index=np.arange(m)
    legal=np.array([s.legal for s in records])
    H=np.broadcast_to(np.array([s.G+g.Q for s in records],dtype=np.int64)[:,None],(m,REPEATS)).copy()
    R=np.broadcast_to(np.array([s.R for s in records],dtype=np.int64)[:,None],(m,REPEATS)).copy()
    for src,options in sorted(choices.items()):
        targets=[v for v in range(1,g.n+1) if src!=v and (src,v) not in fixed]
        assert len(set(t[0] for t in options))==len(options)
        draws=[rng.sample(targets,len(options)) for _ in range(REPEATS)]
        for z, (dest,mask,bit) in enumerate(options):
            use=(index&mask)==bit
            for mat,arr in [(g.G,H),(g.R,R)]:
                arr[use,:]+=np.array([mat[src][d[z]]-mat[src][dest] for d in draws],dtype=np.int64)
    C=np.array([r.C for r in records],dtype=np.int64)
    scores=100*H/(g.Q+100000*(g.n-1))*np.exp(-C[:,None]/g.B-R/500000.)
    assert np.all(H[0]==g.Q+records[0].G) and np.all(R[-1]==records[-1].R)
    active=(scores>=float(lo)) & legal[:,None]
    near=(np.abs(scores-float(lo))<1e-10) & legal[:,None]
    for t in np.where(near.any(axis=1))[0]:
        groups={}
        for h in np.where(near[t])[0]:
            x=int(H[t,h]),int(R[t,h])
            if x not in groups:
                groups[x]=D(100)*(D(x[0])/(g.Q+100000*(g.n-1)))*(-D(int(C[t]))/g.B-D(x[1])/500000).exp()>=lo
            active[t,h]=groups[x]
    assert active[0].all() and active[-1].all()
    # The 256 controls are independent conditional relabelings. Bit t of
    # a packed integer records reachability in control number t only.
    allowed=[
        int.from_bytes(row.tobytes(),'little') for row in np.packbits(active,axis=1,bitorder='little')]
    start=(1<<REPEATS)-1
    have=[start]+[0]*(m-1)
    front={0}
    while front:
        t=front.pop()
        for i in range(k):
            w=t^(1<<i)
            new=have[t]&allowed[w]&~have[w]
            if new:
                have[w]|=new
                front.add(w)
    for j in (0,1,127,255):
        probe=[int(ok) for ok in active[:,j]]
        assert graph_threshold(k,probe,False)==(have[-1]>>j)&1
    return format(start^have[-1],'064x')


def one(tag,kind,g,a,b,rng):
    _,blocks,who=decompose(a,b)
    k=len(blocks)
    assert k<=11
    cuts={(1<<x)|(1<<y) for x,y in seams(who)}
    ledger=[]
    for m in range(1<<k):
        d=tuple(y if i>=0 and m>>i&1 else x for i,x,y in zip(who,a,b))
        ledger.append(g.judge(d))
        assert ledger[-1].reason in ('ok','budget')
    pts=[s.score if s.legal else None for s in ledger]
    lo=min(pts[0],pts[-1])
    floor=graph_threshold(k,pts,False)
    drop=lo-floor
    assert drop==0 or drop>D('1e-30')
    visible2=0
    tight2=0
    if drop:
        visible2=witness([j for j,v in enumerate(pts) if v is not None and v>=lo],k,cuts)[2]
        tight2=witness([j for j,v in enumerate(pts) if v is not None and v>floor],k,cuts)[2]
    abs_gap=abs(pts[-1]-pts[0])
    best,worst=response(g,a,b,who,k)
    assert best<=round(drop,24)<=worst
    nullmask=control(g,a,b,who,ledger,lo,k,rng) if cuts else ('f' if drop else '0')*64
    return dict(name=tag,kind=kind,k=k,seams=len(seams(who)),start=str(pts[0]),end=str(pts[-1]),
                gap_bin=sum(abs_gap>=D(v) for v in ('.01','.1','1')),depth=str(drop),
                mixed2=visible2,tight2=tight2,best=str(best),worst=str(worst),
                null_count=int(nullmask,16).bit_count(),nullmask=nullmask)


def totals(rows):
    yes=[r for r in rows if D(r['depth'])>0]
    touch=[r for r in rows if r['seams']]
    votes=[int(r['nullmask'],16) for r in touch]
    return dict(total=len(rows),with_seam=len(touch),dip=len(yes),
                dip_seam=sum(D(r['depth'])>0 for r in touch),dip_cert=sum(r['mixed2']>0 for r in yes),
                tight_cert=sum(r['tight2']>0 for r in yes),
                force_best=sum(D(r['best'])>0 for r in rows),
                force_worst=sum(D(r['worst'])>0 for r in rows),
                null=sum(v.bit_count() for v in votes),
                null_range=sorted(sum((v>>i)&1 for v in votes) for i in range(REPEATS))[::255])


def main():
    rng=random.Random(SEED)
    out=[]
    with localcontext() as ctx:
        ctx.prec=60
        for tag,g,routes in panels():
            for arm,(x,y) in PAIRS.items():
                out.append(one(tag,arm,g,routes[x],routes[y],rng))
    assert len(out)==216
    stats={tag:totals([x for x in out if x['kind'].startswith(tag)]) for tag in ['','S','Z',*PAIRS]}
    stats.update({f'{tag}_k3':totals([x for x in out if x['kind'].startswith(tag) and x['k']>=3]) for tag in ['S','Z']})
    stats.update({f'gap{i}':totals([x for x in out if x['gap_bin']==i]) for i in range(4)})
    print({k:v for k,v in stats.items() if len(k)!=2})
    with (HERE/'calibration.tsv').open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=out[0],delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(out)
    (HERE/'calibration.json').write_bytes((json.dumps(stats,indent=2)+'\n').encode())


if __name__=='__main__':
    main()
