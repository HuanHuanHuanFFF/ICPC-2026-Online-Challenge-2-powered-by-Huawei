// Appended to V5 + rescue13.inc instead of main, see lab.py oracle.
// Test every recorded solution against a separate unscaled cost computation.
static ll L0;
static int lo0[N], hi0[N];
static long long visits;
void verify13(const Route &r) {
    ++visits;
    int where[N]{};
    ll L=L0, C=fixedCost;
    int Q=qsum,E=0;
    for (int i=1; i<=n; i++) {
        int x=r.a[i];
        assert(1<=x && x<=n && !where[x]);
        assert(lo0[x]<=i && i<=hi0[x]);
        assert(lo[x]<=i && i<=hi[x]);
        for (int y:pred[x]) assert(where[y]);
        where[x]=i;
        C+=price[x]*(L-L0);
        L+=len[x];
        Q+=edge[r.a[i-1]][x].gain;
        E+=edge[r.a[i-1]][x].risk;
    }
    assert(C==r.cost && Q==r.quality && E==r.risk);
}

// Backwards subset DP in the ORIGINAL input windows, no chain or SCC information.
// Removing x from the suffix makes it precede every remaining suffix task.
ll oracle() {
    int full=(1<<n)-1;
    vector<ll> f(full+1, LLONG_MAX);
    f[0]=fixedCost;
    for (int s=1; s<=full; s++) {
        int t=n+1-__builtin_popcount(s);
        ll p=0;
        for (int x=1; x<=n; x++) if (s>>(x-1)&1) p+=price[x];
        for (int x=1; x<=n; x++) if (s>>(x-1)&1) {
            if (lo0[x]>t || t>hi0[x]) continue;
            bool ok=true;
            for (int y:pred[x]) if (s>>(y-1)&1) ok=false;
            if (!ok) continue;
            int z=s^(1<<(x-1));
            if (f[z]!=LLONG_MAX) f[s]=min(f[s],f[z]+len[x]*(p-price[x]));
        }
    }
    return f[full];
}

Route generate(int m,int kind) {
    n=m;
    bestValue=-INF;
    best=cheapest=cur=Route();
    fixedCost=0; L0=1+rnd(200000); qsum=0;
    globalSearch::numArcs=0;
    Route a;
    for (int x=1;x<=n;x++) {
        a.a[x]=x;
        swap(a.a[x],a.a[1+rnd(x)]);
        pred[x].clear(); succ[x].clear();
        goodNext[x].clear(); goodPrev[x].clear();
        before[x].reset(); after[x].reset();
        len[x]=kind==4?0:rnd(50001);
        price[x]=1+rnd(10000);
        fixedCost+=L0*price[x]+len[x]*(1+rnd(10000));
        qsum+=kind>=4?0:rnd(100001);
        for (int y=1;y<=n;y++) edge[x][y]={kind>=4?0:rnd(100001),kind==4?0:rnd(1001)};
    }
    int edges=0;
    for (int i=1;i<=n;i++) {
        int x=a.a[i];
        lo[x]=1+rnd(i);
        hi[x]=i+rnd(n-i+1);
        if (kind==0 || kind==4 || (kind==2 && rnd(4))) lo[x]=1,hi[x]=n;
        if (kind==3 && rnd(2)) lo[x]=hi[x]=i;
        lo0[x]=lo[x]; hi0[x]=hi[x];
        for (int j=1; j<i && edges<5000; j++) if (kind!=0 && kind!=4 && rnd(100)<(kind==1?40:6)) {
            int y=a.a[j];
            pred[x].push_back(y);
            succ[y].push_back(x);
            edges++;
        }
    }
    a.measure();
    return a;
}
int main() {
    int changes=0,separate=0;
    for (int it=0;it<3000;it++) {
        auto a=generate(3+rnd(12),it%6);
        budget=oracle();
        assert(budget<=a.cost);
        prepare();
        for (int mode=0;mode<5;mode++) for (bool rev:{false,true}) {
            cheapest=Route();
            construct(rev,mode);
            assert(cheapest.cost!=LLONG_MAX);
        }
        best=cheapest=Route(); bestValue=-INF;
        record(a);
        if (cheapest.cost>budget) {
            changes++;
            if (rescue13::components().size()>=2) separate++;
            rescue13::run(0,elapsed()+1);
        }
        assert(best.cost==budget && cheapest.cost==budget && rescue13::valid(best));
    }
    cout<<"3000 exact O(n*2^n) oracle cases, "<<changes<<" forced rescues, "<<separate
        <<" with multiple movable SCCs, "<<visits<<" checked records, t="<<elapsed()<<endl;
    for (int it=0; it<180; ++it) {
        Route a=generate(it%30==0?500:11+rnd(83),it%6);
        budget=a.cost;
        prepare();
        timeLimit=elapsed()+1.0;
        record(a);
        for (bool rev:{false,true}) for (int mode=0;mode<5;mode++) construct(rev,mode);
        globalSearch::priceArcs();
        for (bool rev:{false,true}) chainPath::solve(rev,12,timeLimit);
        bandDP(a,3+(it%3),it%2);
        cur=best;
        refresh(1,n);
        for (int k=0;k<3000;k++) {
            if (k%3==0) pivot::sample(1+rnd(n-1),64,0.002,1);
            else if (k%3==1) globalSearch::relocate(0.002,k%2?-1:1);
            else propose(0.002,2,k%2);
        }
        circuits::search(elapsed()+0.002);
        relink::search(elapsed()+0.002);
        auto parts=rescue13::components();
        for (auto &p:parts) {
            rescue13::weave(p,2,100000,elapsed()+0.02);
            rescue13::weave(p,3,200000,elapsed()+0.02);
        }
        verify13(best);
    }
    cout<<"180 trajectory checks; total "<<visits<<" records, t="<<elapsed()<<endl;
}
