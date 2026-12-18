"""T22 ordered AB transitions, exact two-parent and one extra edge."""
from bench10 import *
import check
DIR=WORK/'seam';DIR.mkdir(exist_ok=True)
ARCH=OLD/'findings'/'reference'
FIELDS='a b add cycles longest zero even0 legal0 count even eval legal pair best t0 total tail head'.split()
def compile_all():
    f=HERE/'seam.cpp'
    compile_cpp('seam',f.read_text(),('seam',sha(f)),['-O3','-std=gnu++23','-march=native'])
def archive():
    d=collections.defaultdict(list)
    for r in (ARCH/'orders.txt').read_text().splitlines():
        s,*v=r.split();d[s.split('__')[0]].append((s,list(map(int,v))))
    for j in map(json.loads,(ARCH/'long-orders.jsonl').read_text().splitlines()):d[j['case']].append(('repeat_'+j['version'],j['order']))
    for name in ['far900','retry']:
        for r in (ARCH/(name+'.txt')).read_text().splitlines():
            c,v,*a=r.split();d[c].append((name+'_'+v,list(map(int,a))))
    assert sum(map(len,d.values()))==1672 and len(d)==64
    return d
def score(z,v):
    y=bench.score(z,np.asarray(v)-1)
    assert y['status']=='ok',y
    return y['score']
def make_file(z,orders,jobs,path):
    with path.open('wb') as f:
        np.array([z.n,len(z.edges),len(orders),z.Q],'<i4').tofile(f)
        np.array([z.L*z.p.sum()+z.o@z.q,z.B],'<i8').tofile(f)
        for a in [z.p,z.o,z.windows[:,0]+1,z.windows[:,1]+1,z.s,z.r,z.edges+1,orders,[len(jobs)],jobs]:
            np.asarray(a,dtype='<i4').tofile(f)
def perform(z,orders,jobs,path,timeout=60):
    make_file(z,orders,jobs,path)
    st,out,err=invoke([BIN/'seam.exe'],path,timeout=timeout)
    if st['exit']:raise ValueError((st,err[:500]))
    data=[]
    for job,line in zip(jobs,out.decode().splitlines(),strict=True):
        a=line.split();s=[int(x) if not 12<=i<16 else float(x) for i,x in enumerate(a[:18])]
        r=dict(zip(FIELDS,s));assert tuple(s[:3])==tuple(job)
        order=list(map(int,a[18:]));assert r['zero']==1<<r['cycles']
        assert r['count']>=r['even']>=r['eval']>=r['legal']>=r['legal0']>=1
        assert r['pair']<=r['best']+1.e-10
        r['order']=order;data.append(r)
    return data,st
def validate(r,z,arr):
    arcs=lambda x:set(zip([0]+x,x+[0]))
    a,b=arr[r['a']],arr[r['b']]
    v=r['order']
    extra=arcs(v)-arcs(a)-arcs(b)
    assert extra==({(r['tail'],r['head'])} if r['tail']>=0 else set())
    assert len(extra)<=r['add'] and abs(score(z,v)-r['best'])<1.e-8
def case(c,db,mode='all',limit=0):
    z,h=run.readcase(c)
    rows=[(score(z,x),j,t,x) for j,(t,x) in enumerate(db[c])];rows.sort(key=lambda r:(-r[0],r[1]))
    orders=[x[-1] for x in rows];ref=rows[0][0]
    if mode=='all':jobs=[(i,j,0) for i in range(len(rows)) for j in range(i+1,len(rows))]
    elif mode=='front':jobs=[(0,j,1) for j in range(1,len(rows))]
    elif mode=='best':jobs=[(0,1,1)]
    if limit:jobs=jobs[:limit]
    out,tm=perform(z,orders,jobs,DIR/(mode+c+'.bin'),timeout=120)
    for r in out:
        if r['best']>ref+1.e-10 or r['a']==0:validate(r,z,orders)
        r.update(case=c,input_sha=h,base=ref,gain=r['best']-ref,diff=r['best']-rows[r['a']][0])
        assert r['diff']>=-1.e-8
    return out,tm
def save(label,rows,times):
    keys=['case',*FIELDS,'base','gain','diff']
    write(HERE/'evidence'/(label+'-time.csv'),times)
    write(DIR/(label+'.csv'),[{k:r[k] for k in keys} for r in rows])
    winners=[];summaries=[]
    for c in sorted({r['case'] for r in rows}):
        block=[r for r in rows if r['case']==c]
        r=max(block,key=lambda q:q['best'])
        if r['gain']>1.e-9:winners.append({**r,'order':' '.join(map(str,r['order']))})
        summaries.append(dict(case=c,n=len(block),all=sum(x['count'] for x in block),legal=sum(x['legal'] for x in block),exceeded=sum(x['diff']>1e-9 for x in block),globalwins=sum(x['gain']>1e-9 for x in block),best=r['best'],gain=r['gain'],a=r['a'],b=r['b'],cycles=max(x['cycles'] for x in block),pair01=block[0]['pair'],pair0=max(x['pair'] for x in block if x['a']==0)))
    write(HERE/'evidence'/(label+'-summary.csv'),summaries)
    if winners:write(HERE/'evidence'/(label+'-winners.csv'),winners)
    print('winners',len(winners),sum(r['gain'] for r in winners),flush=True)
def main():
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--mode',default='all');a.add_argument('--limit',type=int,default=64);a.add_argument('--skip',type=int,default=0);a.add_argument('--label',default='t22')
    v=a.parse_args()
    if v.make:compile_all()
    db=archive();data=[];times=[]
    for c in dev()[v.skip:][:v.limit]:
        if memory()<2450:break
        f=DIR/(v.label+'_'+c+'.json')
        if f.exists():
            j=json.loads(f.read_text());assert j['exe']==sha(BIN/'seam.exe') and j['mode']==v.mode
            rows,t=j['rows'],j['stats']
        else:
            rows,t=case(c,db,v.mode)
            dump(f,dict(exe=sha(BIN/'seam.exe'),mode=v.mode,rows=rows,stats=t))
        times.append(dict(case=c,**t))
        print(c,len(rows),round(t['wall'],4),sum(r['count'] for r in rows),max(r['gain'] for r in rows),flush=True)
        data+=rows
    if data:save(v.label,data,times)
if __name__=='__main__':main()
