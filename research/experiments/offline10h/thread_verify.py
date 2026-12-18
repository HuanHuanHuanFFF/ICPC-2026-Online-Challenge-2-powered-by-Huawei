"""Replay teacher-domain certificates with regenerated dev3 inputs and no long-run archive."""
from force_exact import *
def verify():
    seq=[json.loads(x) for x in (E0/'t59-proof.jsonl').read_text().splitlines()]
    blocks=[json.loads(x) for x in (E0/'t62-proof.jsonl').read_text().splitlines()]
    lengths=cases.DEV.split()
    total=0
    for x,hints in zip(seq,blocks,strict=True):
        c=x['case'];t=x['tag'];p=x['root'];q=x['target']
        z,h=run.readcase(c)
        a,b=sol(z,p),sol(z,q)
        assert h==x['input']==hints['input'] and b[-1]>a[-1] and max(a[2],b[2])<=z.B
        cut,f=truth(p,q);assert f==hints['f'] and cut==hints['cuts']
        jobs=[]
        for s in x['proof']:
            e=s['order'];w=s['w'];m=s['matching']
            assert set(e)==set(s['marked']) and len(e)==len(m)
            assert fits(p,q,e,w)
            ranks={v:i for i,v in enumerate(q)}
            assert all(0<=i<j<z.n and j-i>=w and ranks[p[i]]>ranks[p[j]] for i,j in m)
            assert len({i for i,j in m})==len({j for i,j in m})==len(m)
            jobs.append((0,e,w))
        q0,_=batch(z,[p],jobs,'verify')
        assert all(v['ok'] and v['valid'] and v['score']+1.e-9>=b[-1] for v in q0)
        jobs=[]
        for model,r in enumerate(hints['checks']):
            w=table(z,p,cut,model);m=delta0(w,f)
            certify(m,dict(pin=r['pin'],upper=len(r['pin']),pot=r['pot'],tree=[r['cycles'],[]],lower=len(r['cycles'])))
            jobs.append((w,[(i,f[i]) for i in r['pin']]))
        out,_=invoke0(jobs,1,'verify')
        assert all(list(map(int,x.split()[1:]))==f for x in out)
        total+=len(jobs)
    print(len(seq),'transitions',total,'matchings')
if __name__=='__main__':
    make();from thread_hint import make as thread_build
    thread_build();verify();work(True)
