"""T102. Release only the count table of changed links between bins.
The solver sees neither the order of the cuts nor their actual positions.
"""
from laminar import *
from coarse import given
import angles
HOME=WORK/'traffic';HOME.mkdir(exist_ok=True)
def make():
    tail=r'''
    int dummy,width,passes,rounds;
    rd(&dummy,1);rd(&width,1);rd(&passes,1);rd(&rounds,1);
    for(int z=0;z<h;z++){
        warm(order[z].data());
        int m;rd(&m,1);
        Traffic::width=width;Traffic::labels=n/width+1;
        for(int i=0;i<Traffic::labels;i++)fill(Traffic::goal[i],Traffic::goal[i]+Traffic::labels,0);
        for(int i=0;i<m;i++){
            int a,b,v;rd(&a,1);rd(&b,1);rd(&v,1);
            assert(a<Traffic::labels&&b<Traffic::labels&&v>0);
            Traffic::goal[a][b]=v;
        }
        for(int mode=0;mode<2;mode++){
            auto start=tick();
            Traffic::solve(mode,passes,rounds);
            auto &q=Traffic::M;
            printf("%d %d %lld",z,mode,tick()-start);
            for(int u:{q.arcs,q.free,q.forced,q.complete,q.start,q.closed,q.strict,q.legal,q.rounds,q.decide,q.sign})printf(" %d",u);
            printf(" %lld %lld",q.score,q.unpaid);
            if(q.complete)for(int j=0;j<=n;j++)printf(" %d",Traffic::ship[j]);
            puts("");fflush(stdout);
        }
    }
}
'''
    s=glue('#include <functional>\n'+(HERE/'traffic.hpp').read_text(),tail)
    return compile_cpp('traffic',s,('T102',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def f0(x,y):
    old=np.array(x)-1;idx=np.argsort(old);b=np.r_[0,idx[np.array(y)-1]+1]
    return ((np.roll(b,-1)[np.argsort(b)]-1)%len(b)).tolist()
def quota(f,w):
    pairs=collections.Counter((i//w,j//w) for i,j in enumerate(f) if i!=j)
    return [(int(x),int(y),z) for (x,y),z in sorted(pairs.items())]
def inverse(x,f):
    assert sorted(f)==list(range(len(x)+1))
    q=[];v=0
    while f[v]!=len(x):
        v=f[v]+1;q.append(x[v-1]);assert len(q)<=len(x)
    return q if len(q)==len(x) else None
def trial(z,given0,w,label,steps=24,batches=20):
    path=HOME/(label+'.bin');binfile(z,[x for x,Q in given0],[],path)
    with path.open('ab') as f:
        np.array([w,steps,batches],'<i4').tofile(f)
        for x,Q in given0:np.array([len(Q)]+list(itertools.chain.from_iterable(Q)),'<i4').tofile(f)
    t,out,e=invoke([BIN/'traffic.exe'],path,timeout=90)
    assert not t['exit'],(t,e)
    fields='index mode ns size free forced complete start closed struct legal rounds fix proof utility gap'.split()
    rows=[]
    for (i,mode),line in zip(itertools.product(range(len(given0)),(0,1)),out.splitlines(),strict=True):
        x,Q=given0[i];bits=list(map(int,line.split()))
        v=dict(zip(fields,bits[:len(fields)],strict=True));assert (v['index'],v['mode'])==(i,mode)
        f=bits[len(fields):]
        y=None
        if v['complete']:
            assert quota(f,w)==Q
            y=inverse(x,f)
            assert bool(v['closed'])==bool(y)
            if y:
                r=sol(z,y)
                assert bool(v['struct'])==bool(r)
                assert bool(v['legal'])==bool(r and r[2]<=z.B)
        else:assert not f
        rows.append(dict(**v,f=f))
    return rows,dict(input=sha(path),**t)
def inspect():
    g=np.random.default_rng(5504639);stats=[]
    # Enumerate EVERY permutation of heads, not just valid tours.
    for n in range(3,8):
        pool=list(itertools.permutations(range(n+1)))
        for j in range(10):
            z,p=cases_micro(n,g);x=(p+1).tolist();y=(g.permutation(p)+1).tolist()
            A=[-1]+[t-1 for t in x]+[-1];base=sol(z,x)
            for w in [1,2,4]:
                f=f0(x,y);Q=quota(f,w);rows,t=trial(z,[(x,Q)],w,'micro')
                top=[None,None];allowed=0
                for u in pool:
                    if any(a==b+1 or (a==0 and b==n) for a,b in enumerate(u)):continue
                    if quota(u,w)!=Q:continue
                    allowed+=1
                    for k in (0,1):
                        h=sum(500000*int(z.s[A[a],A[b+1]])-base[0]*int(z.r[A[a],A[b+1]]) for a,b in enumerate(u) if a and b<n and (k or a!=b))
                        top[k]=h if top[k] is None else max(top[k],h)
                assert allowed>0
                for r in rows:
                    if r['complete']:
                        v=top[r['mode']]
                        assert r['utility']<=v<=r['utility']+r['gap'],(n,j,w,v,r)
                    if w==1:assert r['f']==f and r['legal']
                    stats.append(dict(n=n,j=j,w=w,domain=allowed,top=top[r['mode']],**{k:v for k,v in r.items() if k!='f'}))
    write(HERE/'evidence/t102-small.csv',stats)
    print('tested',len(stats),sum(x['domain'] for x in stats),sum(x['proof']for x in stats))
def real(label,group,widths):
    raw=[];stats=[];times=[];witness=[]
    for c in group:
        if memory()<1930:print('drain');break
        z,h=run.readcase(c);jobs,meta=given(c,z)
        if not jobs:continue
        targets=[angles.spell(x,o,cut) for x,o,cut in jobs]
        f=[f0(x,y) for (x,o,q),y in zip(jobs,targets)]
        for w in widths:
            items=[(x,quota(q,w)) for (x,o,s),q in zip(jobs,f)]
            rows,t=trial(z,items,w,label)
            times.append(dict(case=c,width=w,**t))
            for row in rows:
                idx=row['index'];typ,key=meta[idx];x,q=items[idx]
                y=inverse(x,row['f']) if row['closed'] else None
                score=sol(z,y)[-1] if row['legal'] else 0.
                target=sol(z,targets[idx])[-1];old=sol(z,x)[-1]
                if w==1:assert y==targets[idx]
                marked=sum(v for a,b,v in q)
                survive=sum(r==s and r!=i for i,(r,s) in enumerate(zip(row['f'],f[idx])))
                if row['legal'] and score>=target-1.e-9 and w>=2 and not row['mode'] and typ=='strong':
                    witness.append(dict(case=c,key=key,sha=h,width=w,root=x,quota=q))
                raw.append(dict(case=c,tag=typ,key=key,width=w,pairs=len(q),marked=marked,survive=survive,
                             old=old,target=target,score=score,hits=int(score>=target-1.e-9),same=int(y==targets[idx]),**{k:v for k,v in row.items() if k!='f'}))
        print(c,len(raw),flush=True)
    for g in ['late','strong']:
        for w,m in itertools.product(widths,[0,1]):
            a=[z for z in raw if z['tag']==g and z['width']==w and z['mode']==m]
            if not a:continue
            r=dict(group=g,width=w,mode=m,n=len(a),**{k:sum(x[k] for x in a) for k in ['complete','closed','struct','legal','hits','same','marked','survive','proof']},
                    ms=statistics.median(x['ns']/1.e6 for x in a))
            stats.append(r);print(r)
    for tag,b in [('events',raw),('summary',stats),('time',times)]:
        if b:write(HERE/'evidence'/(label+'-'+tag+'.csv'),b)
    if witness:(HERE/'evidence'/(label+'-sample.jsonl')).write_text(''.join(json.dumps(x,separators=(',',':'))+'\n'for x in witness),encoding='utf8',newline='\n')
if __name__=='__main__':
    p=argparse.ArgumentParser()
    for k in ['make','test','run']:p.add_argument('--'+k,action='store_true')
    p.add_argument('--widths',default='1,2,4,8');p.add_argument('--label',default='t102');p.add_argument('--dev',default='0,1,2,3')
    q=p.parse_args()
    if q.make:make()
    if q.test:inspect()
    if q.run:real(q.label,dev(*map(int,q.dev.split(','))),list(map(int,q.widths.split(','))))
