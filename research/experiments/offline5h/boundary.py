"""Limits of the time-bounded, six-exception gate. Only the OFFLINE solver is extended."""
from lattice_verify import *
def build_wide():
    src=one((build.SRC/'lat.cpp').read_text(),'CAP=128,K=6;','CAP=128,K=8;')
    p=build.SRC/'lat8.cpp';p.write_bytes(src.encode())
    build.compile_solver('lat8',p,build.PARENTS['AL262'])
def freeze_wide():
    data=[];dest=BOOK/'limits.jsonl'
    for k,n in [(7,278),(8,194)]:
        for i,f in enumerate(['uniform','rail','pins']):
            seed=61641589+4817*k+271*i;name=f'edge{k}-{f}'
            blob=many_data(n,f,k,seed)
            a=operate(blob,k,6,'lat8')
            if not a:raise ValueError(name)
            data.append(dict(case=name,n=n,kind=f,nominal=k,seed=seed,cutoff=6,source=sha(build.SRC/'lat8.cpp'),
                exe=sha(BIN/'lat8.exe'),input_sha=build.sha(blob),**a))
            print(name,a['r'],a['qty'],a['complete'],a['seconds'],flush=True)
    out=''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n' for x in data).encode()
    if not dest.exists():dest.write_bytes(out)
    else:assert out==dest.read_bytes()
def check(save):
    arr=[]
    for line in (BOOK/'limits.jsonl').read_text().splitlines():
        row=validate(json.loads(line))
        print('checked',row['case'],row['complete'],row['paths'],row['cuts'],flush=True)
        arr.append(row)
    if save:table(BOOK/'limits.csv',arr)
    return [q['case']for q in arr]
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run')
    a.add_argument('--until');o=a.parse_args()
    if o.make:build_wide();freeze_wide()
    names=check(o.make)
    if o.run:
        import release
        execute(o.run,[('V206-raw',name,4.52,0)for name in names],1,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False,timeout=5.)
        release.report(o.run)
