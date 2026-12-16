"""Upper bounds at a fixed, independent H2 trajectory on each synthetic development graph."""
from trial import *
from decimal import Decimal,localcontext
CERTDIR=WORK/'ceilings';REF=HERE/'findings/reference';DEST=HERE/'findings/ceiling'
Z=10**12
def build_bound():
    src=al().split('void retain(){')[0]+'\n'+(HERE/'score_ceiling.hpp').read_text()
    p=build.SRC/'ceiling.cpp';p.write_bytes(src.encode())
    build.compile_solver('ceiling',p,build.PARENTS['AL262'])
def boundval(Q,n,D,B,base,mark):
    with localcontext() as c:
        c.prec=60
        x=Decimal(100)*D/(Q+100000*(n-1))*(-Decimal(D-Q)/D-Decimal(base)/B-Decimal(mark)/Z).exp()
        return float(x)
def ref_rows():return list(map(json.loads,(REF/'best_plus.jsonl').read_text().splitlines()))
def evaluate(teacher,rounds):
    name=teacher['case'];p=casefile(name);assert sha(p)==teacher['input_sha']
    payload=p.read_bytes()+b'\n'+' '.join(map(str,teacher['order'])).encode()+b'\n'
    t=time.perf_counter()
    proc=subprocess.Popen([str(BIN/'ceiling.exe')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,
                          creationflags=PRIO,env=dict(os.environ,BOUND_ROUNDS=str(rounds)))
    try:o,e=proc.communicate(payload,timeout=75)
    except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
    if proc.returncode:raise RuntimeError((name,proc.returncode,e[:500]))
    cpu,rss=telemetry(proc);wall=time.perf_counter()-t
    head,*other=o.decode().strip().splitlines();q=head.split()
    stats=dict(zip('n base Q D C E weak ranked strong step made calls'.split(),map(int,q[:-1])))
    B=int(p.open().readline().split()[2])
    assert stats['weak']<=stats['ranked']<=stats['strong'] and stats['C']==teacher['cost']
    a=dict(case=name,rounds=rounds,B=B,reference=teacher['score'],**stats,wall=wall,cpu=cpu,peak_ws=rss,
           secs=float(q[-1]),input_sha=sha(p),solver=sha(BIN/'ceiling.exe'))
    for k in ['weak','ranked','strong']:
        a[k+'_ceiling']=boundval(a['Q'],a['n'],a['D'],B,a['base'],a[k])
        a[k+'_gap']=a[k+'_ceiling']-a['reference']
        assert a[k+'_gap']>=-1e-8
    a['duals']=[list(map(int,s.split()))for s in other]
    assert len(a['duals'])==a['n']+1
    return a
def compute(start,step,rounds,limit):
    CERTDIR.mkdir(exist_ok=True)
    for teacher in ref_rows()[start:limit:step]:
        name=teacher['case'];file=CERTDIR/(name+'.json')
        if not file.exists():dump(file,evaluate(teacher,rounds))
        a=json.loads(file.read_text())
        assert a['rounds']==rounds and a['solver']==sha(BIN/'ceiling.exe')
        print(name,' '.join(f"{a[k+'_gap']:.5f}" for k in ['weak','ranked','strong']),a['made'],a['step'],a['secs'],flush=True)
def report(save):
    rows=[json.loads(p.read_text()) for p in sorted(CERTDIR.glob('*.json'))]
    print('certificates',len(rows),sum(a['cpu'] for a in rows),max(a['peak_ws']for a in rows))
    for k in ['weak','ranked','strong']:
        x=np.array([a[k+'_gap']for a in rows])
        print(k,np.round([x.min(),x.mean(),np.median(x),x.max()],6))
    print('strict',sum(q['ranked']>q['weak']for q in rows),sum(q['strong']>q['ranked']for q in rows))
    if save:
        assert len(rows)==64
        DEST.mkdir(exist_ok=True)
        table(DEST/'gaps.csv',[{k:v for k,v in a.items()if k!='duals'}for a in rows])
        with (DEST/'prices.txt').open('w',encoding='ascii',newline='\n') as f:
            for a in rows:print(a['case'],*(v for line in a['duals'] for v in line),file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=0);p.add_argument('--stride',type=int,default=1);p.add_argument('--limit',type=int,default=64)
    p.add_argument('--rounds',type=int,default=36);p.add_argument('--save',action='store_true')
    a=p.parse_args()
    if a.make:build_bound()
    if a.run:compute(a.start,a.stride,a.rounds,a.limit)
    if a.save or not a.run:report(a.save)
