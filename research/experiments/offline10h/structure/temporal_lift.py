"""Lift controller-provided integer prices without rerunning GPU generation."""
from lift import *
from types import SimpleNamespace
def certfile(d,r):
    return DATA/(d.name+'_'+'_'.join(str(r[k]) for k in ('cap','rounds','passes','flags'))+'.npz')
def run():
    exe=build()
    names=sorted(r['case'] for r in readcsv(HERE/'palette.csv'))
    rows=[];logs=[]
    for tag in ('priced-pilot','priced64'):
        f=HERE/(tag+'.csv')
        if f.is_file():
            previous=readcsv(f)
            rows.extend(previous);logs.extend(readcsv(HERE/(tag+'-track.csv')))
    bycase={r['case']:r for r in rows}
    history={(r['case'],int(r['pass_id']),int(r['sweep'])):r for r in logs}
    child=0.
    for ix,c in enumerate(names):
        if c in bycase:
            record=bycase[c]
            p=certfile(SimpleNamespace(name=c),record)
            if p.is_file() and sha(p)==record['sha']:continue
        if memory()<2100 or (WORK/'stop.flag').exists() or child+time.process_time()>480:
            raise SystemExit('resource stop')
        d=parent_data(c,'priced64')
        seq,r=solve(exe,d,45000000,8,1,6)
        child+=r['cpu']
        bycase[c]=r
        for v in seq:history[v['case'],v['pass_id'],v['sweep']]=v
        writecsv(HERE/'priced64.csv',[bycase[k] for k in sorted(bycase)])
        writecsv(HERE/'priced64-track.csv',[history[k] for k in sorted(history)])
        if ix%4==3:print(ix+1,r['case'],r['gap'],child,time.process_time(),flush=True)
    print('child CPU',child,'harness',time.process_time(),flush=True)
def summary():
    data=readcsv(HERE/'priced64.csv')
    for a in ('old','timed','gap','cpu','audit','times'):
        x=np.array([float(r[a]) for r in data])
        print(a,len(x),x.mean(),np.quantile(x,[0,.5,1]))
    for a in ('old','timed'):
        x=np.array([float(r[a])-float(r['gap']) for r in data])
        print(a,'minus gap',x.mean(),np.quantile(x,[0,.5,1]),(x>1e-10).sum())
if __name__=='__main__':
    if len(sys.argv)==1:run()
    summary()
