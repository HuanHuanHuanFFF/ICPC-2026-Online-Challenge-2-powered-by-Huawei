"""Characterize first-return contamination on strong, fully known prefix pools."""
from junction import *
RAW=WORK/'excursion'
def build0():
    s=(HERE/'excursion.cpp').read_text()
    return compile_cpp('excursion',s,('T39b',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def execute(c,z,queries,label):
    a=[];jobs=[];ctx=[]
    for idx,p in queries:
        t=len(a);a+=list(p[-33:]);assert len(a)>t+1
        for mode in range(8):jobs.append((t,len(a)-1,mode));ctx.append(idx)
    f=RAW/(label+'.bin')
    with f.open('wb') as fd:
        np.asarray([z.n,len(a)],'<i4').tofile(fd);np.asarray(a,'<i4').tofile(fd)
        np.asarray([len(jobs)],'<i4').tofile(fd);np.asarray(jobs,'<i4').tofile(fd)
    t,out,e=invoke([BIN/'excursion.exe'],f,timeout=180);assert t['exit']==0,(e,t)
    rows=[]
    for (i,j,mode),idx,line in zip(jobs,ctx,out.decode().splitlines(),strict=True):
        w=line.split()
        assert tuple(map(int,w[:3]))==(i,j,mode)
        r=dict(zip('k varied edges lambda_ distance h mass minmass det known_p root_p limit cycle known majority ns'.split(),
                   [int(v) if k<6 or k>=15 else float(v) for k,v in enumerate(w[:19])][3:],strict=True))
        q=r['h'];rho=(1-1/z.n)**z.n
        valid=0;gain=0.
        if r['cycle']:
            v=sol(z,list(map(int,w[19:])))
            if v and v[2]<=z.B:valid=1;gain=max(0.,v[-1]-sol(z,a[j])[-1])
        rows.append(dict(case=c,index=idx,mode=mode,**r,valid=valid,gain=gain,proof=int(q>.500000001),clock=int(q>rho+1.e-8),unseen=int(q>r['limit']+1.e-7)))
    return rows,t
def experiment(label,late):
    RAW.mkdir(exist_ok=True)
    time_rows=[];rows=[]
    for c in dev():
        z,h=run.readcase(c);queries=[]
        if late:
            data=loadraw(c,100,7,z.n)['a']
            for q in read(HERE/'evidence/novelty.csv'):
                if q['case']==c and float(q['interval'])>=10:
                    j=int(q['index']);queries.append((j,data[:j]))
        else:
            for k in [3,1,4,0,5]:
                a=loadraw(c,5,k,z.n)['a'];queries.append((run.SEED[k],a))
        if not queries:continue
        v,t=execute(c,z,queries,label);rows+=v;time_rows.append(dict(case=c,**t))
        print(c,len(v),round(t['wall'],3),flush=True)
    write(WORK/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-time.csv'),time_rows)
    a=[]
    for k in range(8):
        q=[x for x in rows if x['mode']==k]
        r=dict(mode=k,n=len(q),**{u:sum(v[u] for v in q) for u in ['cycle','majority','proof','clock','unseen','known','valid']},novel_valid=sum(x['valid'] and not x['known'] for x in q),wins=sum(x['gain']>1.e-9 for x in q),**{u:np.median([v[u] for v in q]) for u in ['edges','distance','h','det','known_p','ns']})
        a.append(r);print(k,r['proof'],r['clock'],r['unseen'],r['novel_valid'],r['wins'],round(r['h'],4))
    write(HERE/'evidence'/(label+'-summary.csv'),a)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--late',action='store_true');p.add_argument('--terminal',action='store_true')
    v=p.parse_args()
    if v.make:build0()
    if v.late:experiment('t39late',True)
    if v.terminal:experiment('t39end',False)
