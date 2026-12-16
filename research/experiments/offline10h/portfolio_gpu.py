"""Bounded GPU calculation on the development pool, one instance at a time."""
import port_layer as pm
from port_layer import *
from bench10 import sensor
import shutil
def runall():
    label='priced64';t0=time.monotonic()
    cpu=Engine();g=Ranked();summary=[];history=[];resources=[]
    for c in dev():
        meta=DATA/(label+'_'+c+'.json')
        params=dict(reps=360,mul=.11,tau=.078,smooth=.032,momentum=.91,step=.96,block=30)
        if not freed() or shutil.disk_usage(WORK).free<5*1024**3:break
        tr=sensor()
        if tr!='-':
            temp,load,used=[float(x) for x in tr.split(',')[:3]]
            if temp>=77 or used>=5800:print('RESOURCE',tr);break
        if time.monotonic()>t0+2300:break
        if not meta.exists():
            t=time.perf_counter();begin=now();cp=time.process_time()
            p=example(c)
            hist,o,cs,(x,u)=solve(p,cpu,g,**params)
            cert=meta.with_suffix('.npz');np.savez_compressed(cert,**cs)
            data=meta.with_suffix('.stat.npz');np.savez_compressed(data,x=x,mu=u)
            out=dict(case=c,orig=hist[0]['gap'],ref=p.score,final=hist[-1]['gap'],best=min(r['gap'] for r in hist),**o,sha=sha(cert),modelsha=sha(data),wall=time.perf_counter()-t)
            hist=[{k:float(v) if isinstance(v,np.generic) else v for k,v in e.items()} for e in hist]
            used=dict(case=c,begin=begin,stop=now(),cpu=time.process_time()-cp,wall=out['wall'],free=memory(),gpu_before=tr,gpu_after=sensor())
            dump(meta,dict(config=params,driver=sha(Path(pm.__file__)),out=out,track=hist,used=used))
        v=json.loads(meta.read_text())
        assert v['config']==params and v['driver']==sha(Path(pm.__file__))
        o=v['out'];summary.append(o);history+=v['track'];resources.append(v['used'])
        print(c,*(round(o[k],4) for k in ['orig','gap','wall']),v['used']['gpu_after'],flush=True)
        for key,rows in [('best',summary),('track',history),('usage',resources)]:write(HERE/'evidence'/(label+'-'+key+'.csv'),rows)
    g.close();print('DONE',len(summary),round(time.monotonic()-t0,3))
if __name__=='__main__':runall()
