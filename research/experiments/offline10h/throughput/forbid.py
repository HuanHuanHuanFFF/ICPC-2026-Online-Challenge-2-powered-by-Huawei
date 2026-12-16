"""Exclude earlier common intermediates. Check whether a strict monotone path exists in two steps."""
from labfast import *
from verify_mosaic import cmp,split,info
extra=r'''
                long long best2=neg;
                for(auto& u:cand)if(u!=z.order&&single(n,q,u.data()))best2=max(best2,score(u.data()));
                auto h=twolayer::center<true>(n,p,q,v,rate,edge,{z.order});
                assert(h.ok==(best2!=neg));
                if(h.ok)assert(h.value==best2&&h.order!=z.order&&score(h.order.data())==best2);
'''
main=r'''
int main(){
    tiny();
    string c,g;int N,k;
    cout<<setprecision(13);
    while(cin>>c>>N>>k){
        read(c);assert(N==n&&k==1);
        int id,one;cin>>g>>id>>one;
        int p[505]={},q[505]={};
        for(int i=1;i<=n;i++)cin>>p[i];
        for(int i=1;i<=n;i++)cin>>q[i];
        assert(!one&&!single(n,p,q));
        auto old=inspect(p),goal=inspect(q);
        auto edge=[&](int x,int y){
            auto u=h[x][y];return Wide(B)*(500000LL*u.g-1LL*old.g*u.e);
        };
        auto f=[&](Value x){return Wide(B)*(500000LL*(x.g-Q)-1LL*old.g*x.e)-Wide(500000)*old.g*(x.c-C0);};
        vector<vector<int>> deny;
        for(int it=0;it<8;++it){
            auto z=twolayer::center<true>(n,p,q,v,500000LL*old.g,edge,deny);
            cout<<c<<' '<<g<<' '<<id<<' '<<it<<' '<<z.ok<<' ';
            if(!z.ok){cout<<"0 0\n";break;}
            write128(z.value-f(old));cout<<' '<<z.states;
            if(z.order.empty()){cout<<'\n';break;}
            auto x=z.order.data();auto u=inspect(x);
            assert(z.value==f(u)&&single(n,p,x)&&single(n,x,q));
            for(auto& prev:deny)assert(z.order!=prev);
            for(int i=1;i<=n;i++)cout<<' '<<x[i];
            cout<<'\n';
            if(z.value<f(old)||(u.c<=B&&u.score()>old.score()&&u.score()<goal.score()))break;
            deny.push_back(std::move(z.order));
        }
    }
}
'''
def main0():
    t0=time.process_time()
    rows={(r['case'],int(r['index'])):r for group in ('wait','burst') for r in read(HERE/('center-'+group+'.csv')) if r.get('vs_goal')=='1'}
    assert len(rows)==37
    pairs={};dest=WORK/'forbid.in'
    with dest.open('w') as f:
        for group in ('wait','burst'):
            for line in (WORK/('center-'+group+'.in')).read_text().splitlines():
                c,n,z,g,y,b,*x=line.split();key=(c,int(y))
                if key in rows:
                    print(line,file=f);pairs[key]=(list(map(int,x[:int(n)])),list(map(int,x[int(n):])))
    assert set(pairs)==set(rows)
    pre=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    pre+=(HERE/'twolayer.cpp').read_text().split('void tiny(){')[0]
    pre+=(HERE/'center.cpp').read_text().split('int main(){')[0]
    pre=one(pre,'valid++;',extra+'valid++;')
    p=WORK/'forbid.cpp';exe=p.with_suffix('.exe')
    p.write_text(pre+main)
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',11)
    with dest.open('rb') as f:stats,out,err=run([exe],f,{},'p34',17)
    print(stats,err.decode(),cost())
    (WORK/'forbid.txt').write_bytes(out)
    answers={};prior=None;witnesses=[];lines=[]
    for line in out.decode().splitlines():
        c,g,i,k,ok,h,states,*z=line.split()
        key=c,int(i);r=rows[key];p,q=pairs[key]
        if c!=prior:
            limit,score=info(OLD/'cases'/(c+'.in'));prior=c
        b=score(p);a=score(q);u=list(map(int,z));y='open'
        if int(k)==0:assert r['gap']==h
        else:assert answers[key]=='open' and int(h)<=prev or not int(ok)
        prev=int(h)
        zrow=dict(case=c,group=g,index=i,rank=k,ok=ok,gap=h,states=states)
        if not int(ok) or int(h)<0:y='closed'
        if u:
            d=score(u);left=split(p,u)[0];right=split(u,q)[0]
            enc=lambda x:' '.join(','.join(map(str,m)) for m in x)
            zrow.update(left=enc(left),right=enc(right))
            assert int(h)==limit*(500000*(d[0]-b[0])-b[0]*(d[1]-b[1]))-500000*b[0]*(d[2]-b[2])
            zrow['direction']=cmp(d,b,limit)[0];zrow['vs_goal']=cmp(d,a,limit)[0]
            if zrow['direction']==1 and zrow['vs_goal']==-1:y='monotone'
            if g=='wait':witnesses.append(' '.join([c,i,k,*z]))
        zrow['outcome']=y;lines.append(zrow);answers[key]=y
        if g=='wait':print(c,i,k,ok,h,y)
    assert set(answers)==set(rows)
    report(lines,HERE/'forbid.csv')
    (HERE/'forbid-wait.txt').write_text('\n'.join(witnesses)+'\n',encoding='ascii',newline='\n')
    print('cases',len(answers),'outputs',len(lines))
    for kind in ('closed','open','monotone'):print(kind,list(answers.values()).count(kind))
    print('controller',time.process_time()-t0)
if __name__=='__main__':main0()
