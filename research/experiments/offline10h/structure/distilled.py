"""Unshared hot paths: distinct baseline and production-shaped variant, both read the same offline prefix."""
from paid import report as compare
from collect import *
def instrument(raw):
    raw=one(raw,'int main(){read();','int main(){int side;scanf("%lf%llu%d",&LIMIT,&seed,&side);read();')
    return one(raw,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.6f 0 0 0 %lld %lld %lld\n",cpu(),chains,steps,scanned);auto& res=feasible?best:cheap;')
def dispatch(mode):
    p=parent_release()
    src=p.full('V208').decode()
    exes={0:compile_program('d208_control',instrument(src)),
          mode:compile_program('d208_sample_'+str(mode),instrument(integrate(src,mode)))}
    label='d208m'+str(mode)
    root=WORK/label;root.mkdir(exist_ok=True)
    caseset=sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev2-'))
    jobs=[(c,seed) for c in caseset for seed in [8107481,96253477]]
    rng=random.Random(34768);rng.shuffle(jobs)
    for case,seed in jobs:
        seq=list(exes);rng.shuffle(seq)
        for k in seq:
            exe,meta=exes[k]
            path=root/f'{case}_{seed}_{k}.json'
            if path.is_file():
                v=json.loads(path.read_text())
                assert v['source']==meta['source'] and v['seconds']==4.52
            else:
                if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
                v=single(exe,case,4.52,seed,k,5.);v.update(meta)
                path.write_text(json.dumps(v,sort_keys=True)+'\n')
            print(case,seed,k,v['score'],v['cpu'],v['status'],flush=True)
    report(label)
    writecsv(HERE/(label+'-pay.csv'),compare(label,[(mode,0)]))
if __name__=='__main__':dispatch(int(sys.argv[1]))
