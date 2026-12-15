// Differential check: independently enumerate legal cycle subsets and small
// assignments, recompute all costs using the actual order, verify chosen move.
#define main ignored_entry
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#include "slot13.hpp"
#include "tail.hpp"

static void verify(const Route &s) {
    int p[N]{};
    for(int i=1;i<=n;++i) {
        int x=s.a[i];
        assert(x>=1 && x<=n && !p[x]);
        assert(lo[x]<=i && i<=hi[x]);
        p[x]=i;
        for(int y:pred[x]) assert(p[y] && p[y]<i);
    }
}
static void crossing() {
    n=12;
    qsum=1200000;
    fixedCost=0;
    best=Route{};
    for(int x=1;x<=n;++x) {
        best.a[x]=x;
        lo[x]=hi[x]=x;
        len[x]=x==5 ? 10000 : 0;
        price[x]=x==7 ? 10000 : 1;
        fixedCost+=price[x]*200000+len[x];
    }
    lo[5]=1; hi[1]=5; lo[7]=3; hi[3]=7;
    for(auto [x,y]:{pair{5,2},{4,1},{1,6},{2,7},{7,4},{6,3},{3,8}})
        edge[x][y]={100000,0};
    best.measure();
    budget=best.cost; bestValue=best.value();
    slot13::Solver s;
    assert(s.select(0));
    s.match();
    assert((s.from==vector<int>{2,3,0,1}));
    s.evaluate();
    assert(s.st.wholeOver==1 && s.st.subset==1);
    assert(s.st.maxCross==99990000 && best.cost==budget-99990000);
    assert(best.a[3]==7 && best.a[7]==3 && best.a[1]==1 && best.a[5]==5);
    cout<<"crossing: budget="<<budget<<" linear="<<budget-99950000
        <<" true="<<budget+40000<<" accepted="<<best.cost<<'\n';
}
int main() {
    crossing();
    mt19937 g(130613);
    auto num=[&](int k) {return (int)(g()%k);};
    int matchChecks=0,sets=0,multi=0,over=0,wrongOver=0,wrongUnder=0;
    int wins=0,pickedSubset=0,nonzeroCross=0;
    for(int tt=0;tt<6500;++tt) {
        n=10+num(55);
        qsum=0;
        fixedCost=0;
        best=Route{};
        for(int x=1;x<=n;++x) {
            best.a[x]=x;
            pred[x].clear(); succ[x].clear();
            len[x]=num(50001); price[x]=1+num(10000);
            fixedCost+=price[x]*10000LL+len[x]*(1+num(10000));
            qsum+=num(100001);
            if(tt%3==0) lo[x]=1,hi[x]=n;
            else if(num(4)==0) lo[x]=hi[x]=x;
            else lo[x]=1+num(x),hi[x]=x+num(n+1-x);
            for(int y=1;y<=n;++y) edge[x][y]={num(100001),num(1001)};
        }
        if(tt%2) for(int i=0;i<n/2;++i) {
            int x=1+num(n-1),y=x+1+num(n-x);
            pred[y].push_back(x); succ[x].push_back(y);
        }
        best.measure();
        budget=best.cost+num(3)*(best.cost/100);
        bestValue=best.value();
        slot13::Solver s;
        s.opt.rng=g()|1;
        if(!s.select(num(6))) continue;
        s.match();
        int k=int(s.slots.size());
        if(k<=8) {
            auto val=[&](const vector<int> &a) {
                double v=0;
                for(int j=0;j<k;++j) {
                    auto &src=s.slots[a[j]],&dst=s.slots[j];
                    if(!src.accepts(dst.at)) return -1e50;
                    Edge e=s.ports(src,dst);
                    v+=e.gain/double(s.src.quality)-2e-6*e.risk-.5*s.linear2(src,dst)/budget;
                }
                return v;
            };
            vector<int> p(k);
            iota(p.begin(),p.end(),0);
            double ans=val(s.from);
            assert(ans>-1e40);
            do {assert(val(p)<=ans+1e-11);} while(next_permutation(p.begin(),p.end()));
            ++matchChecks;
        }
        int id[N]{},c=0;
        ll linear=0;
        for(int i=0;i<k;++i) if(s.from[i]!=i && !id[i]) {
            ++c;
            for(int j=i;!id[j];j=s.from[j]) {
                id[j]=c;
                linear+=s.linear2(s.slots[s.from[j]],s.slots[j]);
            }
        }
        if(!c || c>10) continue;
        multi+=c>=2;
        double ans=bestValue;
        for(int mask=1;mask<(1<<c);++mask) {
            Route r=s.src;
            for(int j=0;j<k;++j) if(id[j] && (mask>>(id[j]-1)&1)) {
                int a=s.slots[j].at, b=s.slots[s.from[j]].at;
                copy_n(s.src.a.begin()+b,s.d,r.a.begin()+a);
            }
            verify(r);
            r.measure();
            if(mask+1==(1<<c)) {
                bool predicted=linear>2*(budget-s.src.cost);
                over+=r.cost>budget;
                wrongOver+=predicted && r.cost<=budget;
                wrongUnder+=!predicted && r.cost>budget;
            }
            if(r.cost<=budget) ans=max(ans,r.value());
            ++sets;
        }
        s.evaluate();
        verify(best);
        assert(best.cost<=budget && abs(ans-bestValue)<1e-11);
        wins+=s.st.wins; pickedSubset+=s.st.subset;
        nonzeroCross+=s.st.maxCross!=0;
    }
    cout<<"assignments="<<matchChecks<<" subsets="<<sets<<" multi="<<multi
        <<" fullOver="<<over<<" linearFalseReject="<<wrongOver
        <<" linearFalseAccept="<<wrongUnder<<" wins="<<wins
        <<" properSubsetWins="<<pickedSubset<<" nonzeroCross="<<nonzeroCross<<"\n";
}
