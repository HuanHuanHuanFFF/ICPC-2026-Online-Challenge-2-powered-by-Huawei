"""Run checks on filtered-out rotations without incorporating them into the original search."""
from salvage import *
def make():
    s=replay()
    s=one(s,'namespace Salvage {',(HERE/'omitted.hpp').read_text()+'\nnamespace Salvage {')
    s=one(s,'void start(double origin){','void start(double origin){Omitted::target=origin;')
    s=one(s,'if(!any||goal<=peak)return;','Omitted::end(peak,goal);if(!any||goal<=peak)return;')
    s=one(s,'count+=end-t;if(f.ok[t])',r'''count+=end-t;
if(!f.ok[t])for(int u=t+1;u<=end;u++)if(!in[u]){
 if(side>0)Omitted::proposal(pivot,pivot+t,pivot+u,0,tau,Salvage::gate);
 else Omitted::proposal(pivot-u,pivot-t,pivot,1,tau,Salvage::gate);
}
if(f.ok[t])''')
    s=one(s,'count+=end;if(armR.ok[t])',r'''count+=end;
if(!armR.ok[t])for(int u=1;u<=end;u++)if(!armF.ok[u])Omitted::proposal(pivot-t,pivot,pivot+u,2,tau,Salvage::gate);
if(armR.ok[t])''')
    s=one(s,'for(auto q:{&best,&Salvage::reserve})',r'''printf("%lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",
 Omitted::hidden[0],Omitted::hidden[1],Omitted::hidden[2],Omitted::paid,Omitted::passed,
 Omitted::strong,Omitted::strict,Omitted::extra,Omitted::all,Omitted::paidTag,Omitted::canPay,Omitted::canPass);
 for(auto q:{&best,&Salvage::reserve,Omitted::all?&Omitted::answer:&best})''')
    return s
def collect():
    exe,meta=compile_program('omitted',make())
    rows=[]
    for ix,r in enumerate(readcsv(HERE/'salvage.csv')):
        if memory()<2100 or (WORK/'stop.flag').exists():raise SystemExit('resource stop')
        c=r['case'];stage=int(r['stage'])
        raw,a=states(c)
        blob=raw+b'\n'+(' '.join(map(str,a[stage]))+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=15.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,stage,p.returncode,err)
        cpu,rss=telemetry(p)
        head,hidden,base,pick,alternative=x.splitlines()
        for k,b in [('base_sha',base),('aux_sha',pick)]:assert hashlib.sha256(b).hexdigest()==r[k]
        keys='chains steps scanned passed opened raised local global records filtered swap last filterCalls tried full early missingDepth'.split()
        assert [int(r[k]) for k in keys]==list(map(int,head.split()))
        z=load(c)[1]
        w=bench.inspect(z,alternative);assert w['status']=='ok'
        v=list(map(int,hidden.split()));assert len(v)==12
        assert sum(v[:3])==int(r['full'])-int(r['tried'])
        d=dict(zip('left right middle ledger passed updated local global records restored bound direct'.split(),v))
        assert d['direct']<=d['bound']<=d['passed']-d['restored']
        base=max(float(r['regular']),float(r['other']))
        rows.append(dict(case=c,stage=stage,**d,visible=base,omitted=w['score'],delta=max(0.,w['score']-base),
                    cpu=cpu,peak=rss,source=meta['source'],order=hashlib.sha256(alternative).hexdigest()))
        if ix%16==15:
            writecsv(HERE/'omitted.csv',rows)
            print(ix+1,'CPU',sum(r['cpu'] for r in rows),flush=True)
    print('harness',time.process_time())
def show():
    rows=readcsv(HERE/'omitted.csv')
    for stage in ['0','1']:
        z=[r for r in rows if r['stage']==stage]
        t={k:sum(int(q[k]) for q in z) for k in 'left right middle ledger passed updated local global records restored bound direct'.split()}
        print(stage,len(z),t,'wins',sum(float(r['delta'])>1.e-9 for r in z),'mean',statistics.mean(float(r['delta']) for r in z))
if __name__=='__main__':
    if len(sys.argv)==1:collect()
    show()
