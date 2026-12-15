#define main v14_entry
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "../core13/surface.hpp"
#include "cut.hpp"
#include "interval.hpp"
using namespace hx;
using Perm = vector<int>;
using Paths = set<Perm>;
long long masks=0,ok=0,words=0;
Paths brute(const Route &r,const Word &raw){
    surface::init(r);
    int last[N]{},pr[24]{},m=int(raw.size());
    for(int t=0;t<m;++t){
        auto [i,d,w]=raw[t];assert(!d);
        pr[t]=last[i]|last[i+1];last[i]=last[i+1]=1<<t;
        surface::swapAt(i);
    }
    double top=-INF;
    Paths out;
    for(int bits=0;bits<(1<<m);++bits){
        ++masks;
        bool valid=true;
        for(int t=0;t<m;++t)if((bits>>t&1)&&(pr[t]&~bits)){valid=false;break;}
        if(!valid)continue;
        Route s=r;
        for(int t=0;t<m;++t)if(bits>>t&1){
            int i=raw[t].i;swap(s.a[i],s.a[i+1]);
        }
        if(!rescue13::valid(s))continue;
        ++ok;
        s.measure();top=max(top,phi(s,r.quality));
        out.emplace(s.a.begin()+1,s.a.begin()+n+1);
    }
    ++words;
    Route s=surface::project(r.quality);
    assert(abs(phi(s,r.quality)-top)<1.e-11);
    return out;
}
Paths verify(const Route &r,const Word &w,int mode){
    graph.build(r,w,mode);
    Route cand=graph.solve(r.quality);
    Paths all;
    double top=-INF;
    Route q;
    auto walk=[&](auto &self,int u,int i)->void{
        if(u==graph.sink){
            assert(i==n+1&&rescue13::valid(q));
            q.measure();top=max(top,phi(q,r.quality));
            all.emplace(q.a.begin()+1,q.a.begin()+n+1);
            return;
        }
        for(int j=graph.v[u].out;j>=0;j=graph.e[j].next){
            q.a[i]=graph.e[j].x;
            self(self,graph.e[j].v,i+1);
        }
    };
    walk(walk,0,1);
    assert(abs(phi(cand,r.quality)-top)<1.e-11);
    vector<Request> ask;
    for(int i=0;i<16;++i)ask.push_back({1+rnd(n),1+rnd(n),1+rnd(n)});
    auto got=graph.compatible(ask);
    for(int i=0;i<(int)ask.size();++i){
        auto [a,b,c]=ask[i];int val=0;
        for(auto &path:all){
            int j=(int)(find(path.begin(),path.end(),b)-path.begin());
            bool left=j>0&&path[j-1]==a,right=j<n-1&&path[j+1]==c;
            val|=left+2*right+4*(left&&right);
        }
        assert(got[i]==val);
    }
    return all;
}
Word oriented(const Word &w,int bits){
    Word out;
    for(auto m:w)if(!m.dir)out.push_back(m);else{
        braid(m.i,1+(bits&1),[&](int i){out.push_back({i});});
        bits>>=1;
    }
    return out;
}
void checkInterval(){
    long long perms=0;
    for(int t=0;t<200;++t){
        n=4+rnd(5);qsum=30000*n;fixedCost=1000;budget=30000000000LL;
        Route a,b;
        for(int i=1;i<=n;++i){
            a.a[i]=b.a[i]=i;price[i]=1+rnd(10000);len[i]=1+rnd(50000);
            for(int j=1;j<=n;++j)edge[i][j]={rnd(100001),rnd(1001)};
        }
        int dest[N];
        for(int i=1;i<=n;++i)swap(b.a[i],b.a[1+rnd(i)]);
        for(int i=1;i<=n;++i){
            int x=b.a[i];dest[x]=i;
            lo[x]=rnd(2)?1:min(x,i);hi[x]=rnd(2)?n:max(x,i);
        }
        a.measure();b.measure();double scores[2]={-INF,-INF};
        Route r=a;
        do{
            ++perms;
            if(!rescue13::valid(r))continue;
            int p[N];for(int i=1;i<=n;++i)p[r.a[i]]=i;
            bool inside=true,atom=true;
            for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j){
                if(dest[i]<dest[j]&&p[i]>p[j])inside=false;
                if(j==i+1&&dest[j]==dest[i]+1&&p[j]!=p[i]+1)atom=false;
            }
            if(!inside)continue;
            r.measure();
            scores[1]=max(scores[1],phi(r,a.quality));
            if(atom)scores[0]=max(scores[0],phi(r,a.quality));
        }while(next_permutation(r.a.begin()+1,r.a.begin()+n+1));
        for(int j=0;j<2;++j){
            assert(interval.setup(a,b,1000,j));
            Route ans=interval.solve(a,a.quality);
            assert(abs(phi(ans,a.quality)-scores[j])<1.e-11);
            assert(whole.setup(a,b,1000,j));
            Route big=whole.solve(a,a.quality);
            assert(abs(phi(big,a.quality)-scores[j])<1.e-11);
        }
    }
    cout<<"interval trials=200 permutations="<<perms<<"\n";
}
int main(){
    // Six tasks show that a braid gain need not occur at any explicit
    // step. The early 45 swap is detrimental, the late 56 after it benign;
    // the 212 detour plus *skipping* 45 is the only best plan.
    n=6;qsum=6000;budget=1000000;fixedCost=12;
    Route r;
    for(int i=1;i<=n;++i){
        r.a[i]=i;lo[i]=1;hi[i]=n;len[i]=price[i]=1;
    }
    edge[1][2].gain=edge[2][3].gain=60000;
    edge[1][3].gain=edge[3][2].gain=100000;
    edge[4][5].gain=edge[5][6].gain=100000;
    r.measure();
    Word toy{{4},{5},{1,1,2}};
    auto top=[&](int mode){graph.build(r,toy,mode);return graph.solve(r.quality).quality-qsum;};
    Replay play;
    assert(top(0)==320000&&top(4)==400000);
    assert(play.run(r,toy).quality-qsum==320000);
    cout<<"toy root=320 explicit=320 121=320 both=400\n";
    int packed=0,strict=0;
    for(int trial=0;trial<1000;++trial){
        n=4+rnd(6);budget=50000000000LL;fixedCost=rnd(10000);qsum=53000*n;
        r=Route();
        for(int i=1;i<=n;++i){
            r.a[i]=i;len[i]=rnd(50001);price[i]=1+rnd(10000);
            lo[i]=trial%2?1:i-rnd(i);hi[i]=trial%2?n:i+rnd(n+1-i);
            for(int j=1;j<=n;++j)edge[i][j]={rnd(100001),rnd(1001)};
        }
        r.measure();
        Word raw;
        int m=6+rnd(9);
        while(int(raw.size())<m){
            if(!rnd(4)&&int(raw.size())+3<=m)
                braid(1+rnd(n-2),1+rnd(2),[&](int i){raw.push_back({i});});
            else raw.push_back({1+rnd(n-1)});
        }
        History h;
        pack(raw,h);packed+=h.marks;
        assert(h.total==m);
        auto old=brute(r,raw);
        assert(verify(r,h.word,0)==old);
        auto all=verify(r,h.word,4);
        Paths exact;
        for(int bits=0;bits<(1<<h.marks);++bits){
            auto w=oriented(h.word,bits);
            auto share=brute(r,w);
            exact.insert(share.begin(),share.end());
        }
        assert(exact==all);
        strict+=exact.size()>old.size();
        Replay p;p.run(r,h.word);
        for(int i=1;i<=n;++i)assert(graph.a[i]==p.r.a[i]);
    }
    cout<<"trials=1000 marks="<<packed<<" words="<<words<<" masks="<<masks
        <<" ok="<<ok<<" enlarged="<<strict<<"\n";
    checkInterval();
}
