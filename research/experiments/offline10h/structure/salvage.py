"""Collect strict improvements from proposals already scanned by AL262."""
from network import *
def integrate(s,verify=False):
    h=(HERE/'salvage.hpp').read_text().replace('AUDIT_SALVAGE','true' if verify else 'false')
    s=one(s,'struct Repair {',h+'\nstruct Repair {')
    for ix,zz in [('a,b,b,d','x+y+z-Ck(a)-Ck(b)-Ck(d)'),('i-1,i,j-1,j','x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)')]:
        s=one(s,'double h='+zz,'Salvage::offer('+ix+',dc,'+zz+',coeff);double h='+zz)
    s=one(s,'void scan(){second=highest','void scan(){Salvage::prepare();second=highest')
    if verify:
        s=one(s,'{filtered(limit);return;}','{Salvage::nearFilter=true;filtered(limit);return;}')
        s=one(s,'void chained(double end){','ll earlyChain,missingLayers;\nvoid chained(double end){')
        s=one(s,'book.undo();if(Learn::count)','book.undo();if(Learn::count<depth){++earlyChain;missingLayers+=depth-Learn::count;}if(Learn::count)')
    s=one(s,'Learn::init();','Learn::init();Salvage::init();')
    s=one(s,'double kbest=-1e100;','Salvage::start(orig);double kbest=-1e100;')
    return one(s,'if(changed&&kbest>orig+T/price*logt','Salvage::finish(keep,kbest,changed,lo,hi);if(changed&&kbest>orig+T/price*logt')
def build():
    s=integrate(parent())
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&Salvage::mode);read();')
    return one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.6f %lld %lld %lld %lld %lld %lld %lld\n",cpu(),Salvage::opened,Salvage::raised,Salvage::localHits,Salvage::globalHits,chains,steps,scanned);auto& res=feasible?best:cheap;')
def replay():
    s=integrate(parent(),True)
    s=one(s,'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}',
        'extern long long chains,steps;inline double cpu(){return max(steps/6016.,chains/200000.);}')
    return s[:s.index('int main(){')]+r'''int main(){
 read();
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();cheap=cur;retain();assert(feasible);
 for(int i=0;i<65536;i++)logt[i]=log((i+.5)/65536.);
 Trim::run();reset();lists(Q+n*85000.);initSpan();Flux::rounds=0;
 Salvage::mode=4;chained(1.);
 using namespace Salvage;
 printf("%lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",
    chains,steps,scanned,feasibleTests,opened,raised,localHits,globalHits,records,fromFilter,fromSwap,stepsToHit,
    arcCalls,arcPairs,arcWould,earlyChain,missingLayers);
 for(auto q:{&best,&Salvage::reserve})
  for(int i=1;i<=n;i++)printf("%d%c",q->a[i]," \n"[i==n]);
}'''
def probe():
    exe,meta=compile_program('salvage_audit',replay())
    rows=[]
    for ix,c in enumerate(sorted(r['case'] for r in readcsv(HERE/'palette.csv'))):
        if memory()<2100 or (WORK/'stop.flag').exists():raise SystemExit('resource stop')
        raw,a=states(c)
        for stage in [0,1]:
            blob=raw+b'\n'+(' '.join(map(str,a[stage]))+'\n').encode()
            p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
            try:x,err=p.communicate(blob,timeout=15.)
            except subprocess.TimeoutExpired:
                p.kill();p.communicate();raise
            assert not p.returncode and not err,(c,stage,p.returncode,err)
            cpu,rss=telemetry(p)
            head,base,pick=x.splitlines()
            z=load(c)[1]
            b,q=[bench.inspect(z,arr) for arr in [base,pick]]
            assert b['status']==q['status']=='ok'
            k=list(map(int,head.split()));assert len(k)==17 and 6016<=k[1]<=6080
            v=dict(zip('chains steps scanned passed opened raised local global records filtered swap last filterCalls tried full early missingDepth'.split(),k))
            assert v['full']>=v['tried'] and v['scanned']>=v['passed']>=v['opened']>=v['raised']
            rows.append(dict(case=c,stage=stage,**v,regular=b['score'],other=q['score'],delta=max(0.,q['score']-b['score']),
                         cpu=cpu,peak=rss,source=meta['source'],base_sha=hashlib.sha256(base).hexdigest(),aux_sha=hashlib.sha256(pick).hexdigest()))
        if ix%8==7:print(ix+1,'CPU',sum(r['cpu'] for r in rows),flush=True)
    writecsv(HERE/'salvage.csv',rows)
    print('harness',time.process_time())
def summary():
    rows=readcsv(HERE/'salvage.csv')
    for stage in ['0','1']:
        z=[r for r in rows if r['stage']==stage]
        t={k:sum(int(q[k]) for q in z) for k in 'chains steps scanned passed opened raised local global records filtered swap filterCalls tried full early missingDepth'.split()}
        print(stage,len(z),t,'rate',t['opened']/t['passed'],'wins',sum(float(r['delta'])>0 for r in z),'mean',statistics.mean(float(r['delta']) for r in z))
if __name__=='__main__':
    if len(sys.argv)==1:probe()
    summary()
