"""T100. Bin counts and correct ordinal reconnection, without within-bin cut labels."""
from laminar import *
import angles
SD=WORK/'bins';SD.mkdir(exist_ok=True)
COLUMNS='index kind ns steps nodes ordering precedence window budget found polish stop g risk fee root_price price center'.split()
def compile0():
    tail=r'''
    int dummy,arms,passes,width;rd(&dummy,1);rd(&arms,1);rd(&passes,1);rd(&width,1);
    auto print=[&](auto &&self,H w)->void{if(w<0)putchar('-'),w=-w;if(w>=10)self(self,w/10);putchar('0'+w%10);};
    for(int z=0;z<h;z++){
        rd(&Coarse::k,1);
        rd(Coarse::order,Coarse::k+1);
        rd(Coarse::label,Coarse::k);
        for(int mode=0;mode<5;mode++)if(arms>>mode&1){
            auto st=tick();
            warm(order[z].data());
            Coarse::w=width;Coarse::index();Coarse::centers();Coarse::solve(mode,passes);
            auto &q=Coarse::obs;
            printf("%d %d %lld %d %d %d %d %d %d %d %d %d %d %d %lld",z,mode,tick()-st,q.steps,q.nodes,q.orderFail,q.dagFail,q.winFail,q.costFail,q.live,q.project,q.stop,q.g,q.e,q.c);
            for(auto v:{q.start,q.proxy,q.constant}){putchar(' ');print(print,v);}
            if(q.live)for(int j=0;j<Coarse::k;j++)printf(" %d",Coarse::last.x[j]);
            puts("");fflush(stdout);
        }
    }
}
'''
    s='#include <queue>\n'+glue((HERE/'coarse.hpp').read_text(),tail)
    return compile_cpp('coarse',s,('T100',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def packets(z,jobs,width):
    # This list, rather than the teachers, is the entire input of the decoder.
    return [(x,order,[t//width for t in cuts]) for x,order,cuts in jobs]
def run0(z,items,width,limit,mask,name):
    inp=SD/(name+'.bin')
    binfile(z,[x for x,o,c in items],[],inp)
    with inp.open('ab') as f:
        np.array([mask,limit,width],'<i4').tofile(f)
        for x,o,buckets in items:
            np.array([len(buckets),*o,*buckets],'<i4').tofile(f)
    status,out,e=invoke([BIN/'coarse.exe'],inp,timeout=300)
    assert not status['exit'],(status,e)
    configs=[k for k in range(5) if mask>>k&1]
    table=[]
    for (i,m),line in zip(itertools.product(range(len(items)),configs),out.decode().splitlines(),strict=True):
        bits=list(map(int,line.split()));a=dict(zip(COLUMNS,bits[:len(COLUMNS)],strict=True));cuts=bits[len(COLUMNS):]
        assert (i,m)==(a['index'],a['kind'])
        x,o,b=items[i]
        if a['found']:
            assert all(t<u for t,u in zip(cuts,cuts[1:])) and [t//width for t in cuts]==b
            q=angles.spell(x,o,cuts);v=sol(z,q)
            assert v and v[:3]==(a['g'],a['risk'],a['fee']) and v[2]<=z.B
        else:assert not cuts
        table.append(dict(**a,cuts=cuts))
    return table,dict(input_sha=sha(inp),**status)
def ranges(b,n,w):
    l=[k*w for k in b];r=[min(n,v+w-1) for v in l]
    for i in range(1,len(b)):l[i]=max(l[i],l[i-1]+1)
    for i in range(len(b)-2,-1,-1):r[i]=min(r[i],r[i+1]-1)
    return l,r,[(a+c)//2 for a,c in zip(l,r)]
def brute(z,x,order,b,w):
    # Rebuild true costs using whole inversions of segments. No prefix-matrix
    # derivative and no successor cycle optimization in this reference.
    n=z.n;k=len(b);B=int(z.B);O=[0];P=[0]
    for a in x:
        O.append(O[-1]+int(z.o[a-1]));P.append(P[-1]+int(z.p[a-1]))
    def vector(c):
        d=[0]+list(c)+[n]
        return [(P[j]-P[i],O[j]-O[i]) for i,j in zip(d,d[1:])]
    def det(u,v):return u[0]*v[1]-v[0]*u[1]
    l,r,m=ranges(b,n,w)
    ref=vector(m);order_inv={v:t for t,v in enumerate(order)}
    inv=[(i,j) for i in range(k+1)for j in range(i+1,k+1)if order_inv[i]>order_inv[j]]
    center=sum(det(ref[i],ref[j]) for i,j in inv)
    g,h,c,_=sol(z,x);ans=[None]*4;total=legal=0
    for cuts in itertools.product(*(range(i,j+1)for i,j in zip(l,r))):
        if any(i>=j for i,j in zip(cuts,cuts[1:])):continue
        total+=1;seq=angles.spell(x,order,list(cuts));v=sol(z,seq)
        if not v or v[2]>z.B:continue
        legal+=1
        edge=B*(500000*(v[0]-g)-g*(v[1]-h));old=0
        for i in cuts:
            if i and i<n:old+=B*(500000*int(z.s[x[i-1]-1,x[i]-1])-g*int(z.r[x[i-1]-1,x[i]-1]))
        vec=vector(cuts);diff=[(p-a,o-d) for (p,o),(a,d) in zip(vec,ref)]
        assert sum(det(vec[i],vec[j]) for i,j in inv)==v[2]-c
        linear=sum(det(diff[i],ref[j])+det(ref[i],diff[j]) for i,j in inv)
        direct=0
        for a,u in zip(order,order[1:]):
            p,q=cuts[a],cuts[u-1]
            direct+=P[p]*O[q]-P[q]*O[p]
        for j,q in enumerate([edge+old,edge,edge-500000*g*direct,edge-500000*g*linear]):
            ans[j]=q if ans[j] is None else max(ans[j],q)
    return total,legal,ans,-500000*g*center
def audit():
    g=np.random.default_rng(1151341);rows=[]
    for n in [3,6,9,12,15]:
        for t in range(16):
            z,a=cases_micro(n,g)
            x=(a+1).tolist();y=(g.permutation(a)+1).tolist()
            if x==y:y=y[::-1]
            A=np.argsort(x);B=np.argsort(y)
            if t%2:z.windows=np.array([[g.integers(min(i,j)+1),g.integers(max(i,j),n)] for i,j in zip(A,B)])
            z.edges=np.argwhere((A[:,None]<A)&(B[:,None]<B)&(g.random((n,n))<.15))
            if t&2:z.B=max(sol(z,x)[2],sol(z,y)[2])
            if t==4:z.o[:]=0
            if t==8:z.s[:]=24000;z.r[:]=31
            o,c=angles.encode(x,y)
            for w in [1,2,4]:
                pack=packets(z,[(x,o,c)],w)
                soln,status=run0(z,pack,w,100000,15,'small')
                total,legal,u,v=brute(z,x,o,pack[0][2],w)
                for a0 in soln:
                    assert a0['found'] and a0['price']==u[a0['kind']] and a0['center']==v,(n,t,w,o,c,u,v,a0)
                    rows.append(dict(n=n,trial=t,width=w,total=total,valid=legal,**{k:r for k,r in a0.items() if k!='cuts'}))
    write(HERE/'evidence/t100-small.csv',rows)
    print('micro',len(rows),sum(x['total'] for x in rows)//4,sum(x['valid']for x in rows)//4,max(x['steps']for x in rows),flush=True)
def given(c,z):
    a=[];meta=[]
    for x in read(HERE/'evidence/novelty.csv'):
        if x['case']!=c or float(x['interval'])<10:continue
        if not a:profile=loadraw(c,100,7,z.n)['a']
        idx=int(x['index']);old=profile[idx-1].astype(int).tolist();goal=profile[idx].astype(int).tolist()
        o,q=angles.encode(old,goal)
        a.append((old,o,q));meta.append(('late',idx))
    for x in map(json.loads,(HERE/'evidence/t59-proof.jsonl').read_text().splitlines()):
        if x['case']!=c:continue
        old=x['root'];goal=x['target'];o,q=angles.encode(old,goal)
        a.append((old,o,q));meta.append(('strong',x['tag']))
    return a,meta
def batch(label,group,widths,passes,mask):
    rows=[];times=[];best=[]
    for c in group:
        if memory()<1970:print('memory break');break
        z,h=run.readcase(c);jobs,meta=given(c,z)
        if not jobs:continue
        for w in widths:
            items=packets(z,jobs,w)
            spec=dict(code=exe_info('coarse')['source_sha'],h=h,width=w,mask=mask,budget=passes,pack=build.sha(json.dumps(items).encode()))
            p=SD/(label+'_'+c+'_'+str(w)+'.json')
            if not p.exists():
                soln,t=run0(z,items,w,passes,mask,label);dump(p,dict(spec=spec,rows=soln,t=t))
            v=json.loads(p.read_text());assert v['spec']==spec
            times.append(dict(case=c,w=w,**v['t']))
            for a in v['rows']:
                i=a['index'];tag,key=meta[i]
                x,o,q=jobs[i];truth=angles.spell(x,o,q);tar=sol(z,truth)[-1];prev=sol(z,x)[-1]
                cuts=a['cuts'];rec=angles.spell(x,o,cuts) if cuts else None
                score=sol(z,rec)[-1] if rec else 0.
                b=items[i][2];l,r,m=ranges(b,z.n,w)
                ways=math.prod(math.comb(min(w,z.n+1-u*w),cnt)for u,cnt in collections.Counter(b).items())
                row=dict(case=c,group=tag,key=key,width=w,k=len(q),unknown=sum(x!=y for x,y in zip(l,r)),
                         bits=math.log2(ways),anchor=prev,target=tar,score=score,same=int(rec==truth),hit=int(score>=tar-1.e-9),
                         oldhit=int(score>=prev-1.e-9),matched=sum(a0==b0 for a0,b0 in zip(q,cuts)),
                         extra=max(0.,score-tar),**{k:v for k,v in a.items() if k!='cuts'})
                rows.append(row)
                if score>tar+1.e-9:best.append(dict(case=c,key=key,width=w,kind=a['kind'],score=score,input_sha=h,order=' '.join(map(str,rec))))
        print(c,len(rows),len(best),flush=True)
    out=[]
    for g in ['late','strong']:
        for w in widths:
            for k in range(5):
                a=[v for v in rows if v['group']==g and v['width']==w and v['kind']==k]
                if not a:continue
                val=dict(group=g,width=w,mode=k,n=len(a),**{m:sum(t[m] for t in a) for m in ['k','unknown','found','same','hit','oldhit','matched','extra']},
                         clock=np.median([t['ns'] for t in a])/1.e6,bits=np.median([t['bits']for t in a]),steps=statistics.mean(t['steps'] for t in a))
                out.append(val);print(g,w,k,val['found'],val['same'],val['hit'],round(val['clock'],5))
    for name,a in [('summary',out),('time',times),('events',rows),('wins',best)]:
        if a:write(HERE/'evidence'/(label+'-'+name+'.csv'),a)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    for k in ['make','test','run']:p.add_argument('--'+k,action='store_true')
    p.add_argument('--dev',default='0,1,2,3');p.add_argument('--widths',default='1,2,4,8,16')
    p.add_argument('--steps',type=int,default=24);p.add_argument('--mask',type=int,default=31);p.add_argument('--label',default='t100')
    q=p.parse_args()
    if q.make:compile0()
    if q.test:audit()
    if q.run:batch(q.label,dev(*map(int,q.dev.split(','))),list(map(int,q.widths.split(','))),q.steps,q.mask)
