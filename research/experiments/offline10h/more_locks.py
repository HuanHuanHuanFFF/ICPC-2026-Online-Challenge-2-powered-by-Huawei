"""T42c. Independently certify any instance missed by the first 40-direction attempt."""
from factored_test import *
def larger(cap):
    t=inspect.getsource(build_offline)
    ns=dict(globals())
    exec(t.replace("'CAP=40'",f"'CAP={cap}'").replace('fact_search','fact_'+str(cap)),ns)
    exe=ns['build_offline']()
    lattice.BIN=BIN
    v=validator()
    rows=read(HERE/'evidence/factored-fail.csv')
    args={c:(n,k,d,s) for c,n,k,d,s in specs()}
    out=[];proofs=[];trials=[]
    for r in rows:
        name=r['case'];n,k,d,s=args[name]
        raw=lattice.many_data(n,k,d,s);f=NEWDIR/(f'{name}-{cap}.json')
        if not f.exists():
            assert memory()>1850
            u=lattice.operate(raw,d,22.,program='fact_'+str(cap))
            assert u
            q=dict(case=name,n=n,kind=k,nominal=d,seed=s,source=sha(SRC/(f'fact_{cap}.cpp')),exe=sha(exe),cutoff=22.,input_sha=build.sha(raw),**u)
            dump(f,q)
        q=json.loads(f.read_text());assert q['source']==sha(SRC/(f'fact_{cap}.cpp'))
        note={k:q[k] for k in ['case','n','m','r','upper','peak','qty','nodes','complete','seconds','wall','cpu','peak_ws','input_sha']}
        trials.append(note);print(note,flush=True)
        if q['complete']:
            out.append(v(q));proofs.append(q)
    write(HERE/'evidence'/(f'fact-{cap}.csv'),trials)
    if out:
        write(HERE/'evidence'/(f'fact-{cap}-locks.csv'),out)
        (HERE/'evidence'/(f'fact-{cap}.jsonl')).write_text(''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n' for r in proofs),newline='\n')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--cap',type=int,default=160);a.add_argument('--replay',action='store_true');q=a.parse_args()
    if q.replay:
        v=validator()
        for s in (HERE/'evidence'/(f'fact-{q.cap}.jsonl')).read_text().splitlines():print(v(json.loads(s)))
    else:larger(q.cap)
