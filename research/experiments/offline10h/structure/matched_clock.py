"""Same-input, same-active-work comparison to isolate treatment from wall-clock noise."""
from trials import *
from run import loadtrace
def build():
    s=source('s5')
    s=s[:s.index('int main(){')]+(HERE/'clock.cpp').read_text()
    s=one(s,'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}',
          'int budget;extern long long chains,steps;inline double cpu(){return budget?double(chains)/3200.:max(double(steps)/80000.,double(chains)/100000.);}')
    return compile_program('work',s)
def matched():
    exe,meta=build();out=[]
    for j in range(4):
        c=f'dev{j}-blocky480'
        h,z,raw=load(c)
        r=next(r for r in readcsv(PUBLIC/'runs.csv') if r['case']==c and r['version']=='AL262' and int(r['seed'])==SHORT)
        tr=OLD/'runs/ref'/f'{c}__AL262__5__{SHORT}.trz'
        body=tr.read_bytes()
        assert hashlib.sha256(body).hexdigest()==r['trace_sha'] and h==r['input_sha']
        rec=loadtrace(body,z.n)
        root=rec['a'][np.flatnonzero(rec['phase']<=1)[-1]]
        assert bench.score(z,root.astype(int)-1)['status']=='ok'
        order=' '.join(map(str,root))+'\n'
        for budget in [0,1]:
            for seed in [295113,761433]:
                same=None
                for mode in [0,1,2]:
                    if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource pause')
                    t=time.perf_counter()
                    p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
                    try:res,err=p.communicate(raw+f'\n{seed} {mode} {budget}\n'.encode()+order.encode(),timeout=10.)
                    except subprocess.TimeoutExpired:
                        p.kill();p.communicate();raise
                    wall=time.perf_counter()-t
                    cpu,rss=telemetry(p)
                    assert not p.returncode and not err,(c,err)
                    stats,answer=res.splitlines()
                    final,chains,steps,scans,d=map(int,stats.split())
                    ans=bench.inspect(z,answer)
                    assert ans['status']=='ok' and (chains>=3200 if budget else 80000<=steps<80080),(c,stats)
                    sig=(final,chains,steps,scans,answer)
                    if mode==0:same=sig
                    if mode==2:assert sig==same
                    out.append(dict(case=c,unit=['steps','chains'][budget],seed=seed,mode=mode,score=ans['score'],fee=ans['cost'],quality=ans['quality'],risk=ans['E'],final_seed=final,chains=chains,steps=steps,scans=scans,d=d,cpu=cpu,wall=wall,peak=rss,answer_sha=hashlib.sha256(answer).hexdigest(),source_sha=meta['source']))
                    print(c,budget,seed,mode,ans['score'],cpu,flush=True)
    writecsv(HERE/'clock.csv',out)
    print('cpu',sum(r['cpu'] for r in out),'harness',time.process_time())
    for unit in ['steps','chains']:
        a=[r for r in out if r['unit']==unit]
        d=[a[j+1]['score']-a[j]['score'] for j in range(0,len(a),3)]
        print(unit,statistics.mean(d),sum(x>0 for x in d),d)
if __name__=='__main__':matched()
