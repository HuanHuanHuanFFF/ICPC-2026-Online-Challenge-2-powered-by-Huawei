"""No new solver run. Analyze what happened between two incumbent records."""
from trace import *
def weighted(y,w,q=.5):
    if len(y)==0 or w.sum()==0:return 0
    i=np.argsort(y);v=w[i].cumsum()
    return float(y[i[min(len(y)-1,np.searchsorted(v,v[-1]*q))]])
def segment(y):
    return np.maximum.accumulate(np.where(y,np.arange(len(y)),0))
def scan(meta):
    m=json.loads(meta.read_text());case=m['case']
    r=clock_path(meta.name)
    assert sha(r)==m['base'] and sha(meta.with_suffix('.logz'))==m['data']
    j=json.loads(r.read_text());n=len(j['order']);z,h=run.readcase(case)
    assert h==j['input_sha']
    a=np.frombuffer(zlib.decompress(meta.with_suffix('.logz').read_bytes()),dtype=dtype)
    ticks=np.frombuffer(zlib.decompress(r.with_suffix('.tape').read_bytes()),dtype='<f8')
    times=ticks[a['time']-1]
    assert len(a)==j['stat'][3] and np.all(a['current']<=a['best']+1e-12)
    ok=(a['chosen']!=a['current'])
    here=(a['current']==a['best'])
    stage=(a['progress']*4).astype(int).clip(0,3)
    gains=np.expm1(np.maximum(0,a['offered']-a['best']))
    val=100.*np.exp(a['best'])/(z.Q+100000*(n-1))
    gains*=val
    rec=np.flatnonzero(gains>0)
    start=segment(here)
    accepted=np.r_[0,ok.astype(int).cumsum()]
    wait=accepted[rec]-accepted[start[rec]]
    prev=np.r_[0,rec[:-1]][:len(rec)]
    gap=times[rec]-times[prev]
    source=times[rec]-times[start[rec]]
    for i in range(4):
        idx=np.flatnonzero(stage==i)
        if not len(idx):continue
        ir=np.flatnonzero(stage[rec]==i);g=gains[rec[ir]]
        off=100*np.exp(a['current'][idx])/(z.Q+100000*(n-1))
        yield dict(case=case,seconds=m['seconds'],quarter=i,chains=len(idx),steps=int(np.diff(np.r_[a['steps'],j['stat'][4]])[idx].sum()),records=len(g),accepted=ok[idx].sum(),same=(a['offered'][idx]==a['current'][idx]).sum(),current_best=here[idx].sum(),gap=np.mean(val[idx]-off),temperature=a['temp'][idx].mean(),gain=g.sum(),immediate=g[wait[ir]==0].sum(),short=g[wait[ir]<=5].sum(),long=g[wait[ir]>=100].sum(),median=weighted(wait[ir],g),wait100ms=g[gap[ir]>=.1].sum(),out100ms=g[source[ir]>=.1].sum(),maxgap=gap[ir].max(initial=0),avg_depth=a['used'][idx].mean(),record_depth=weighted(a['used'][rec[ir]],g),reset=a['reset'][idx].sum(),wall=m['wall'],cpu=m['cpu'])
def report():
    t=[row for p in sorted(OBS.glob('*.json')) for row in scan(p)]
    if not t:return
    write(HERE/'evidence'/'episodes.csv',t)
    for sec in sorted(set(r['seconds'] for r in t)):
        for i in range(4):
            u=[r for r in t if r['quarter']==i and r['seconds']==sec]
            if not u:continue
            s=lambda k:sum(r[k] for r in u)
            print(sec,i,len(u),s('chains'),s('records'),*(round(s(k)/s('chains'),4) for k in ['accepted','same','current_best']),*(round(s(k)/len(u),4) for k in ['gap','temperature','gain']),*(round(s(k)/max(1e-9,s('gain')),4) for k in ['immediate','short','long','wait100ms','out100ms']),round(statsmean([r['median'] for r in u if r['records']]),1) if s('records') else '-')
statsmean=statistics.mean
if __name__=='__main__':report()
