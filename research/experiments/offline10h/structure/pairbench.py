"""Interleave fast and ordinary scan on identical changing states."""
from network import *
import lookfast
def make(native,retain):
    s=parent()
    if native:
        sys.path.insert(0,str(HERE.parent))
        from throughput.narrow import integrate
        s=integrate(s)
    s=lookfast.integrate(s,retain,True)
    s=one(s,'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}',
        'extern long long chains,steps;inline double cpu(){return max(steps/24000.,chains/200000.);}')
    s=s[:s.index('int main(){')]+r'''int main(){
 read();
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();cheap=cur;retain();assert(feasible);
 for(int i=0;i<65536;i++)logt[i]=log((i+.5)/65536.);
 Trim::run();reset();lists(Q+n*85000.);initSpan();Flux::rounds=0;
 chained(1.);FirstPair::finish();
 for(int i=1;i<=n;i++)printf("%d%c",best.a[i]," \n"[i==n]);
}'''
    return '#include <chrono>\n'+s.replace('pick(span(','pick(::span(')
def run(builder=make,label='pair',panels=((0,1),(1,1),(0,0),(1,0)),extra=''):
    exes={(native,toll):compile_program(f'{label}_{native}_{toll}',builder(native,toll)) for native,toll in panels}
    rows=[];total=0.
    for ix,c in enumerate(sorted(r['case'] for r in readcsv(HERE/'palette.csv'))):
        if ix>=32:break
        if memory()<2100 or (WORK/'stop.flag').exists():raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+(' '.join(map(str,a[0]))+'\n').encode()
        witness={}
        for (native,toll),(exe,meta) in exes.items():
            if not toll and ix>=16:continue
            p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
            try:x,err=p.communicate(blob,timeout=8.)
            except subprocess.TimeoutExpired:
                p.kill();p.communicate();raise
            assert not p.returncode and not err,(c,native,toll,p.returncode,err)
            cpu,rss=telemetry(p);total+=cpu
            values,order=x.splitlines();k=list(map(int,values.split()))
            assert len(k)==12+len(extra.split()) and 24000<=k[10]<=24100
            z=load(c)[1];assert bench.inspect(z,order)['status']=='ok'
            if toll not in witness:witness[toll]=(k[:7],order)
            else:assert witness[toll]==(k[:7],order),(c,k[:7],witness[toll][0])
            row=dict(zip('attempt count changed shortcut original exact pruned normal_ns exact_ns fast_ns steps chains'.split()+extra.split(),k))
            rows.append(dict(case=c,native=native,toll=toll,**row,cpu=cpu,peak=rss,source=meta['source'],result=hashlib.sha256(order).hexdigest()))
        if ix%8==7:print(ix+1,total,flush=True)
    writecsv(HERE/(label+'bench.csv'),rows)
    print('cpu',total,'harness',time.process_time())
def summary():
    data=readcsv(HERE/'pairbench.csv')
    for native in [0,1]:
        for toll in [0,1]:
            rows=[r for r in data if int(r['native'])==native and int(r['toll'])==toll]
            s={k:sum(int(q[k]) for q in rows) for k in 'attempt count changed shortcut original exact pruned normal_ns exact_ns fast_ns'.split()}
            print(native,toll,s,'ratios',s['normal_ns']/s['exact_ns'],s['normal_ns']/s['fast_ns'])
if __name__=='__main__':
    if len(sys.argv)<2:run()
    summary()
