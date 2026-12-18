from trials import *
from run import loadtrace
def program(driver):
    s=parent()
    return s[:s.index('inline int span(int h)')]+(HERE/'circulation.hpp').read_text()+'\n'+(HERE/driver).read_text()
def states(c,seed=SHORT):
    h,z,raw=load(c)
    r=next(r for r in readcsv(PUBLIC/'runs.csv') if r['case']==c and r['version']=='AL262' and int(r['seed'])==seed)
    tr=OLD/'runs/ref'/f'{c}__AL262__5__{seed}.trz'
    body=tr.read_bytes()
    assert hashlib.sha256(body).hexdigest()==r['trace_sha'] and h==r['input_sha']
    rec=loadtrace(body,z.n)
    return raw,[rec['a'][i] for i in [np.flatnonzero(rec['phase']<=1)[-1],rec['t'].searchsorted(1.25,side='right')-1,-1]]
def probe():
    exe,meta=compile_program('network_check',program('network_check.cpp'))
    print(subprocess.check_output([str(exe)],timeout=10.,creationflags=PRIO).decode().strip())
    exe,meta=compile_program('network_profile',program('network_profile.cpp'))
    data=[];cpu0=0;peak=0
    for ix,c in enumerate(sorted(set(r['case'] for r in readcsv(PUBLIC/'effects.csv')))):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a)+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:out,err=p.communicate(blob,timeout=4.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu;peak=max(peak,rss)
        for line in out.splitlines():
            vals=line.split()
            count=list(map(int,vals[:13]))
            metric=list(map(float,vals[13:]))
            header='stage length rep radius k cycles largest scans iterations positive budget moves holes d tangent area cpu'.split()
            assert len(vals)==len(header)
            data.append(dict(case=c,**dict(zip(header,count+metric))))
        if ix%16==15:print(ix+1,'graphs',cpu0,peak,flush=True)
    writecsv(WORK/'network.csv',data)
    summary=[]
    for c in sorted(set(r['case'] for r in data)):
        for stage in range(3):
            for width in range(1,4):
                for radius in [0,2]:
                    a=[r for r in data if r['case']==c and r['stage']==stage and r['length']==width and r['radius']==radius]
                    if not a:continue
                    best=max(a,key=lambda r:r['d'])
                    summary.append(dict(case=c,stage=stage,length=width,radius=radius,trials=len(a),best=best['d'],avg=statistics.mean(r['d'] for r in a),moves=best['moves'],holes=best['holes'],tangent=best['tangent'],area=best['area'],cycles=sum(r['cycles'] for r in a),scans=sum(r['scans'] for r in a),cpu=sum(r['cpu'] for r in a)))
    writecsv(HERE/'network.csv',summary)
    for stage in range(3):
        for width in range(1,4):
            for rad in [0,2]:
                a=[r for r in summary if r['stage']==stage and r['length']==width and r['radius']==rad]
                print(stage,width,rad,'trials',len(a),'wins',sum(r['best']>1e-10 for r in a),'new gaps',sum(r['holes']>0 for r in a),'mean best',round(statistics.mean(r['best'] for r in a),6),'mean',round(statistics.mean(r['avg'] for r in a),6),'cycles',sum(r['cycles'] for r in a),'kernel',round(sum(r['cpu'] for r in a),5))
    print('child CPU',cpu0,'harness',time.process_time())
if __name__=='__main__':probe()
