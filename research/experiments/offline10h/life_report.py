"""When a record breaks, look inside the entire sequence of actual working states."""
from lab import *
import living
STEPS=[.00,.1,.25,.5,.75,.9,.95,.99,-1,-5,-16,-64,-256]
def arrays(path):
    j,a,b,times=living.load(path)
    c=j['case'];z,h=run.readcase(c);assert h==j['input_sha']
    cur=b[b['best']==0];rec=b[b['best']==1]
    return j,a,times,cur,rec,100/(z.Q+100000*(z.n-1))
def succ(q):
    a=np.empty((len(q),q.shape[1]+1),np.int32)
    a[:,0]=q[:,0];i=np.arange(len(q))[:,None]
    a[i,q[:,:-1]]=q[:,1:];a[i,q[:,-1]]=0
    return a
def positions(q):
    a=np.empty(q.shape,np.int32)
    a[np.arange(len(q))[:,None],q-1]=np.arange(q.shape[1])
    return a
def measures(path):
    j,a,times,cur,rec,s=arrays(path)
    start=rec['k'][:-1].astype(int);end=rec['k'][1:].astype(int)
    for i,(t0,t1) in enumerate(zip(start,end)):
        w0=times[t0];w1=times[t1-1]
        if a['progress'][t0]<.045 or a['progress'][t1]>.845 or a['best'][t1]<=a['best'][t0]:continue
        if w1-w0<.05:continue
        begin=cur['k'].searchsorted(t0,side='right')-1
        stop=cur['k'].searchsorted(t1,side='left')
        count=stop-begin
        if count<2:continue
        old,new=rec['a'][i:i+2].astype(int)
        full=cur['a'][begin:stop].astype(int)
        h0,h1=succ(np.stack((old,new)))
        E=succ(full);cons=(h0!=h1);total=int(cons.sum())
        assert total>0
        m=E[:,cons]==h1[None,cons]
        seen=np.maximum.accumulate(m,axis=0).sum(axis=1)
        lost=np.minimum.accumulate(m[::-1],axis=0).sum(axis=1)[::-1]
        x0,x1=positions(np.stack((old,new)));pos=positions(full)
        diff=x1-x0;base=diff@diff
        tm=times[cur['k'][begin:stop]]
        delta=s*(math.exp(a['best'][t1])-math.exp(a['best'][t0]))
        group='long' if w1-w0>=1 else 'medium' if w1-w0>=.1 else 'short'
        trough=s*(math.exp(a['best'][t0])-math.exp(np.min(a['current'][t0:t1])))
        for u in STEPS:
            k=(tm.searchsorted(w0+u*(w1-w0),side='right')-1 if u>=0 else count+u)
            if k<0:continue
            y=pos[k];last=pos[max(0,k-15):k+1].mean(0)
            prev=pos[max(0,k-127):k+1].mean(0)
            motion=x1-y
            rows=dict(case=j['case'],seconds=j['seconds'],group=group,index=i,k=k,interval=w1-w0,lag=u,first=t0,last=t1,count=count,changed=total,gain=delta,trough=trough,
                 held=int(m[k].sum()),locked=int(lost[k]),seen=int(seen[k]),overlap=float(np.mean(E[k]==h1)),
                 rms=float(np.sqrt(np.mean((x1-y)**2))),avg16=float(np.sqrt(np.mean((x1-last)**2))),avg128=float(np.sqrt(np.mean((x1-prev)**2))),
                 startRMS=float(np.sqrt(np.mean((x1-x0)**2))),progress=float((y-x0)@diff)/base,progress16=float((last-x0)@diff)/base,
                 back=float((x0-y)@motion),mean16=float((last-y)@motion),mean128=float((prev-y)@motion),denom=float(motion@motion),
                 energy=s*(math.exp(a['best'][t0])-math.exp(a['current'][max(t0,int(cur['k'][begin+k]))])))
            yield rows
def report():
    t=[];usage=[]
    for f in sorted(living.DIR.glob('*.json')):
        j=json.loads(f.read_text());usage.append(j);t+=list(measures(f))
    write(HERE/'evidence'/'life-usage.csv',usage)
    write(WORK/'life.csv',t)
    result=[]
    for secs in [4.52,25.]:
        for kind in ['short','medium','long','all']:
            for lag in STEPS:
                w=[x for x in t if x['seconds']==secs and (kind=='all' or x['group']==kind) and x['lag']==lag]
                if not w:continue
                s=lambda k:sum(x[k] for x in w)
                out=dict(seconds=secs,group=kind,lag=lag,records=len(w),changed=s('changed'),gain=s('gain'),mean_steps=s('count')/len(w))
                for k in ['held','locked','seen']:out[k]=s(k)/s('changed')
                for k in ['overlap','rms','avg16','avg128','startRMS','progress','progress16','energy','trough']:out[k]=s(k)/len(w)
                for k in ['back','mean16','mean128']:out[k]=s(k)/max(1,s('denom'))
                result.append(out)
                if secs==25 and kind in ['long','all'] and lag in [0,.25,.5,.75,.9,.99,-1,-16]:
                    print(kind,lag,len(w),*(round(out[k],4) for k in ['held','locked','seen','overlap','rms','avg128','progress','energy','trough']))
    write(HERE/'evidence'/'life.csv',result)
if __name__=='__main__':report()
