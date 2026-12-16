"""Separate draws of both O and p, using ordinary tasks other than the widest-window choices."""
from grid_verify import *
def altered(f,n,seed):
    rows=make_text(f,n,seed).decode().splitlines()
    ranges=[tuple(map(int,s.split())) for s in rows[-n:]]
    choices=[i for i,(l,h) in enumerate(ranges) if h-l>=40]
    rr=random.Random(seed+413600129)
    for i in rr.sample(choices,2):
        t=rows[i+1].split()
        t[1:3]=[str(rr.randint(0,50000)),str(rr.randint(1,10000))]
        rows[i+1]=' '.join(t)
    return ('\n'.join(rows)+'\n').encode()
def freeze_new():
    lib=WORK/'grid_extra';lib.mkdir(exist_ok=True)
    data=[]
    for i in range(12):
        f=FAMILIES[i%6];n=[499,472,403,465,451,486][(i+i//6)%6];seed=223166077+i*3571
        name=f'vary{i}-{f}{n}'
        base=lib/(name+'.json')
        if not base.exists():
            raw=altered(f,n,seed);q=trialcase(raw,4.)
            if q is None:raise ValueError('no core '+name)
            r,out=q;lines=out.decode().splitlines()
            r.update(case=name,kind=f,n=n,seed=seed,fresh=True,source=sha(build.SRC/'twins.cpp'),
                 preliminary=build.sha(raw),exe=sha(BIN/'twins.exe'),cutoff=4.)
            r['core']=[list(map(int,t.split())) for t in lines[1:1+r['m']]]
            r['vectors']=[list(map(int,t.split())) for t in lines[1+r['m']:-2]]
            r['input_sha']=build.sha(fixed_data(r))
            dump(base,r)
        a=json.loads(base.read_text());data.append(a)
        print(name,a['grid'],a['cuts'],a['missing'],a['seconds'],flush=True)
    dst=TARGET/'additional.jsonl';blob=''.join(json.dumps(a,separators=(',',':'),sort_keys=True)+'\n' for a in data).encode()
    if dst.exists():assert dst.read_bytes()==blob
    else:dst.write_bytes(blob)
def cases(check=False,save=False):
    rows=list(map(json.loads,(TARGET/'additional.jsonl').read_text().splitlines()))
    if check:
        summary=[verify(r) for r in rows]
        print('recomputed',len(rows),'grids',sum(r['grid']for r in rows),'cuts',sum(r['cuts']for r in rows),flush=True)
        if save:table(TARGET/'additional.csv',summary)
    else:
        for r in rows:restore_one(r)
    return [r['case']for r in rows]
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--freeze',action='store_true');p.add_argument('--check',action='store_true')
    p.add_argument('--run');p.add_argument('--slots',type=int,default=1);p.add_argument('--until')
    opt=p.parse_args()
    if opt.freeze:freeze_new()
    names=cases(opt.check,opt.freeze)
    if opt.run:
        from release import report
        jobs=[('V205-raw',name,4.52,0)for name in all_cases()+names]
        rr=random.Random(314978)
        for name in names+list(x[0]for x in list(spec('dev'))[48:64]):
            group=[('V203-raw',name,4.52,0)]
            if name.startswith('dev'):group.append(('V205-raw',name,4.52,0))
            rr.shuffle(group);jobs+=group
        execute(opt.run,jobs,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,False,timeout=5.)
        report(opt.run)
