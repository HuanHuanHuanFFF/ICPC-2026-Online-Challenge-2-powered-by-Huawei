"""Change only unobserved outgoing arcs of the frozen parents, within each row."""
import os
for key in ('OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS'):
    os.environ[key]='1'
import sys
import csv
from decimal import Decimal as D, localcontext
from collections import defaultdict
from hashlib import sha256
import random
import json
import numpy as np

from records import HERE, decompose, seams
from calibration import edges_for_control, SEED, REPEATS
from slots import route_sha, panels, polynomial

sys.path.insert(0, str(HERE.parents[1]/'receipt-audit'/'circle-review'))
from pairs import additions


def ledger(g,a,b,blocks,who):
    f,C,G,R,cut=polynomial(a,b,blocks,who,g)
    k=len(blocks)
    ids=np.arange(1<<k,dtype=np.int64)
    cost=np.full(len(ids),f.C,dtype=np.int64)
    gain=np.full(len(ids),g.Q+f.G,dtype=np.int64)
    risk=np.full(len(ids),f.R,dtype=np.int64)
    for u in range(k):
        m=ids>>u&1
        cost+=m*C[u]
        gain+=m*G[u]
        risk+=m*R[u]
    for (i,j), (x,y) in cut.items():
        m=(ids>>i)&(ids>>j)&1
        gain+=m*x
        risk+=m*y
    for t in set(range(min(10,len(ids)))) | {len(ids)-1, len(ids)//3, 2*len(ids)//3}:
        h=g.judge(tuple(y if q>=0 and (t>>q)&1 else x for x,y,q in zip(a,b,who)))
        assert (h.C,g.Q+h.G,h.R)==(cost[t],gain[t],risk[t])
    return cost,gain,risk,ids


def masks(active,cuts,k):
    masks=[int.from_bytes(r.tobytes(),'little') for r in np.packbits(active,axis=1,bitorder='little')]
    full=(1<<active.shape[1])-1
    assert masks[0]==masks[-1]==full
    # A pair whose orientations are never different certifies disconnection.
    cert=0
    for u,v in cuts:
        yes=0
        for t,m in enumerate(masks):
            if (t>>u ^ t>>v)&1: yes |= m
            if (yes|cert)==full: break
        cert|=full^yes
        if cert==full: break
    reached=[full^cert]+[0]*(len(masks)-1)
    todo=[0]
    while todo:
        t=todo.pop()
        for j in range(k):
            w=t^(1<<j)
            new=reached[t]&masks[w]&~reached[w]
            if new:
                reached[w]|=new
                todo.append(w)
        if (reached[-1]|cert)==full: break
    return full^reached[-1],cert


def evaluate(g,a,b,tag,index,ref):
    _,blocks,who=decompose(a,b)
    k=len(blocks)
    arcs=seams(who)
    source,target=route_sha(a),route_sha(b)
    key=sha256(f'{SEED}|{tag}|{source}|{target}'.encode()).hexdigest()
    rng=random.Random(int(key,16))
    m=1<<k
    assert k<=17 and k==int(ref['k'])
    gap=D(ref['gap'])
    actual=gap>0
    pa,pb=g.judge(a).score,g.judge(b).score
    low=min(pa,pb)
    if not arcs:
        assert not actual
        pattern=certpattern=0
    else:
        C,G,R,ix=ledger(g,a,b,blocks,who)
        choices,fixed=edges_for_control(g,a,b,who)
        repl=[]
        for src,options in sorted(choices.items()):
            targets=[v for v in range(1,g.n+1) if src!=v and (src,v) not in fixed]
            assert len(set(t[0] for t in options))==len(options)
            draws=[rng.sample(targets,len(options)) for _ in range(REPEATS)]
            for i,(dst,mask,bit) in enumerate(options):
                dx,dy=([0]+[mat[src][t[i]]-mat[src][dst] for t in draws] for mat in (g.G,g.R))
                repl.append((mask,bit,np.array(dx),np.array(dy)))
        denom=g.Q+100000*(g.n-1)
        width=max(1,min(REPEATS+1,1_000_000//m))
        pattern=certpattern=0
        for offset in range(0,REPEATS+1,width):
            sl=slice(offset,offset+width)
            cols=min(width,REPEATS+1-offset)
            gain=np.broadcast_to(G[:,None],(m,cols)).copy()
            risk=np.broadcast_to(R[:,None],(m,cols)).copy()
            for mask,bit,dx,dy in repl:
                take=(ix&mask)==bit
                gain[take,:]+=dx[sl]
                risk[take,:]+=dy[sl]
            points=100*gain/denom*np.exp(-C[:,None]/g.B-risk/500000.)
            valid=(points>=float(low)) & (C[:,None]<=g.B)
            near=(abs(points-float(low))<=1e-10)&(C[:,None]<=g.B)
            cache={}
            for i,j in zip(*np.where(near)):
                z=int(gain[i,j]),int(C[i]),int(risk[i,j])
                if z not in cache:
                    cache[z]=D(100)*(D(z[0])/denom)*(-D(z[1])/g.B-D(z[2])/500000).exp()>=low
                valid[i,j]=cache[z]
            q,t=masks(valid,arcs,k)
            pattern|=q<<offset
            certpattern|=t<<offset
        assert pattern&1==actual and ((certpattern&1)==bool(int(ref['dip_seams'])))
        pattern>>=1
        certpattern>>=1
    return dict(group=tag,name=index,k=k,seams=len(arcs),gap=ref['gap'],
                difference=str(abs(pa-pb)),observed=int(actual),cert=int(int(ref['dip_seams'])>0),
                seed=key,count=pattern.bit_count(),cert_count=certpattern.bit_count(),
                mask=f'{pattern:064x}',cert_mask=f'{certpattern:064x}')


def main():
    def inputs(name):
        with (HERE.parent/name).open(encoding='utf8') as f:
            return list(csv.DictReader(f,delimiter='\t'))
    hp={(r['case'],r['member'],r['panel'],r['arm'],int(r['stage'])):r
        for r in inputs('crosscheck/holdout.tsv')}
    extra=defaultdict(list)
    for tags,a,b in additions({}):
        name,member,panel,arm,stage=[tags[k] for k in ('case','member','panel','arm','stage')]
        extra[name].append((a,b,hp[name,member,panel,arm,stage]))
    old={(r['case'],r['arm'],int(r['index'])):r for r in inputs('certificates.tsv')}
    rows=[]
    for tag in ('probes','dev'):
        for case in panels(tag,native=True):
            for arm in (['record'] if tag=='probes' else ['4','6']):
                for i,a,b in case.pairs(6 if arm=='6' else 4):
                    rows.append(evaluate(case.graph,a,b,arm,f'{case.name}-{i}',old[case.name,arm,i]))
            for a,b,ref in extra[case.name]:
                assert (route_sha(a),route_sha(b))==(ref['source'],ref['target'])
                ref['gap']=ref['real_r']
                label='-'.join(ref[t] for t in ('case','panel','arm','stage'))
                rows.append(evaluate(case.graph,a,b,ref['member'],label,ref))
    assert len(rows)==727
    summary={}
    for tag in ['record','4','6','H','P','all']:
        r=[x for x in rows if x['seams'] and (x['group']==tag or tag=='all')]
        counts=sorted(sum(int(x['mask'],16)>>i&1 for x in r) for i in range(REPEATS))
        summary[tag]=dict(with_seams=len(r),observed=sum(x['observed'] for x in r),
                          observed_cert=sum(x['cert'] for x in r),
                          null=sum(counts)/REPEATS,
                          null_cert=sum(x['cert_count'] for x in r)/REPEATS,
                          q025_q975=[counts[6],counts[249]],
                          changed=sum(REPEATS-x['count'] if x['observed'] else x['count'] for x in r)/REPEATS)
        print(tag,summary[tag])
    (HERE/'conditional.json').write_bytes((json.dumps(summary,indent=2)+'\n').encode())
    with (HERE/'conditional.tsv').open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=60
        main()
