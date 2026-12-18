"""T91. Evaluate all positive points with two-dimensional window rescue."""
from laminar import *
F=WORK/'opposed';F.mkdir(exist_ok=True)
fields='index ns setup blocks pairs rects eligible tests maxima positive allowed improved both brute verified top a b c d r s'.split()
def make0():
    h=(HERE/'double_move.hpp').read_text()+'\n'+(HERE/'opposed.hpp').read_text()
    s=glue(h,r'''
    int dummy,lim,brute;rd(&dummy,1);rd(&lim,1);rd(&brute,1);
    auto show=[&](auto &&self,H w)->void{if(w<0)putchar('-'),w=-w;if(w>=10)self(self,w/10);putchar('0'+w%10);};
    for(int z=0;z<h;z++){
        warm(order[z].data());auto start=tick();
        Oppose::scan(lim,brute);auto &q=Oppose::log0;
        printf("%d %lld",z,tick()-start);
        for(auto w:{q.ns0,q.blocks,q.pairs,q.rects,q.eligible,q.tests,q.maxima,q.positive,q.allowed,q.improved,q.both,q.brute,q.verified})
            printf(" %lld",w);
        putchar(' ');show(show,q.top);
        for(auto t:q.c)printf(" %d",t);
        printf(" %.14f\n",q.highest);fflush(stdout);
    }
}
''')
    return compile_cpp('opposed',s,('T91',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def ask(z,a,label,limit,brute=False):
    p=F/(label+'.bin');binfile(z,a,[],p)
    with p.open('ab') as f:np.array([limit,brute],'<i4').tofile(f)
    t,out,e=invoke([BIN/'opposed.exe'],p,timeout=200)
    assert t['exit']==0,(t,e)
    obs=[]
    for i,(x,line) in enumerate(zip(a,out.decode().splitlines(),strict=True)):
        b=line.split();v=dict(zip(fields,map(int,b[:-1]),strict=True));assert v['index']==i
        score=float(b[-1]);g=sol(z,x)
        assert score>=g[-1]-1.e-10
        A,B,C,D,r,s=[v[k] for k in 'abcdrs']
        gain=score-g[-1] if v['improved'] else 0.
        if B:
            assert A<B<C<D and r>s and r>B and s<C
            def order(first,second):
                y=[]
                for j in range(z.n+1):
                    if j and not (first and A<j<=B) and not(second and C<j<=D):y.append(x[j-1])
                    if j==r and first:y+=x[A:B]
                    if j==s and second:y+=x[C:D]
                return y
            def window(y):
                j=np.argsort(y);return int(np.sum((j<z.windows[:,0])|(j>z.windows[:,1])))
            y=order(1,1);u=sol(z,y);assert u and u[2]<=z.B and abs(u[3]-score)<1.e-9
            w1,w2=window(order(1,0)),window(order(0,1));assert w1+w2
            assert tangent(z,g,u)>0
        else:y=[];w1=w2=0
        v.update(limit=limit,score=score,gain=gain,root=g[-1],bad1=w1,bad2=w2,order=y);obs.append(v)
    return obs,t
def test0():
    g=np.random.default_rng(2045103);rows=[]
    for n in range(5,18):
        for trial in range(14):
            z,a=cases_micro(n,g)
            z.edges=a[np.argwhere(np.triu(g.random((n,n))<(trial%3)*.05,1))]
            for j,i in enumerate(a):
                if trial<6:
                    if g.random()<.32:z.windows[i]=[j,j]
                elif trial<10:
                    z.windows[i]=[g.integers(j+1),g.integers(j,n)]
                else:
                    z.windows[i]=[j if g.random()<.12 else 0,j if g.random()<.14 else n-1]
            x=(a+1).tolist()
            if trial==7:z.s[:]=50000;z.r[:]=200
            if trial==8:z.Q=1;z.s[a[:-1],a[1:]]=0
            if trial%2:z.B=sol(z,x)[2]
            out,t=ask(z,[x],'micro',n if trial%3 else 3,True)
            rows.append(dict(n=n,trial=trial,**{k:v for k,v in out[0].items() if k!='order'}))
    write(HERE/'evidence/t91-small.csv',rows)
    print('small',len(rows),*[sum(x[k] for x in rows) for k in ('brute','verified','positive','allowed','improved','both')])
def run0(suite,label,limit,count,group):
    records=[];times=[];wins=[]
    for c in group:
        if memory()<1980:print('drain');break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(input=h,exe=exe_info('opposed')['source_sha'],roots=build.sha(np.array(a,'i4').tobytes()),limit=limit)
        p=F/(label+'_'+c+'.json')
        if not p.exists():
            obs,t=ask(z,a,label,limit);dump(p,dict(spec=spec,obs=obs,time=t))
        j=json.loads(p.read_text());assert spec==j['spec']
        times.append(dict(case=c,**j['time']))
        for v in j['obs']:
            k,lag,target=tags[v['index']]
            records.append(dict(case=c,key=k,lag=lag,target=target,**{i:y for i,y in v.items() if i!='order'}))
            if v['order']:wins.append(dict(case=c,key=k,input_sha=h,score=v['score'],gain=v['gain'],order=' '.join(map(str,v['order']))))
        print(c,len(a),j['time']['cpu'],round(max(x['gain'] for x in j['obs']),6),flush=True)
    if records:
        for items,key in [(records,'records'),(times,'time'),(wins,'winners')]:
            if items:write(HERE/'evidence'/(label+'-'+key+'.csv'),items)
        print(label,len(records),len(wins),*[sum(x[k] for x in records) for k in ('eligible','rects','positive','allowed','improved','both','gain','ns')])
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--suite')
    a.add_argument('--label',default='t91');a.add_argument('--limit',type=int,default=2);a.add_argument('--count',type=int,default=1000)
    a.add_argument('--dev',default='0,1,2,3');p=a.parse_args()
    if p.make:make0()
    if p.test:test0()
    if p.suite:run0(p.suite,p.label,p.limit,p.count,dev(*map(int,p.dev.split(','))))
