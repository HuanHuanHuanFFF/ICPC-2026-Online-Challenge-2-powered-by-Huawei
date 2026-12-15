// V44 差分检验。独立枚举两个亲本共同偏序的全部线性扩展。
#define main competition_main
#include "../../solvers/CF2291A-Fusion-KDA-Codex-V44.cpp"
#undef main

int main() {
    using namespace Ideal;
    mt19937 rng(172982);
    int runs=0,wins=0;
    long long leaves=0;
    for(int z=0;z<2600;z++) {
        n=4+rng()%6;
        Q=n*50000; B=1000000000000LL; c0=1;
        Route left{},right{};
        iota(left.a+1,left.a+n+1,1); right=left;
        shuffle(right.a+1,right.a+n+1,rng);
        if(equal(left.a+1,left.a+n+1,right.a+1)) continue;
        for(int x=1;x<=n;x++) {
            P[x]=1+rng()%10000;O[x]=rng()%50001;
            out[x].clear();
            for(int y=1;y<=n;y++) S[x][y]=rng()%100001,R[x][y]=rng()%1001;
        }
        left.count(); right.count();
        for(int i=1;i<=n;i++) {
            L[i]=1+rng()%min(i,right.pos[i]);
            H[i]=n-rng()%(n+1-max(i,right.pos[i]));
            for(int j=i+1;j<=n;j++)
                if(right.pos[i]<right.pos[j] && rng()%3==0)out[i].push_back(j);
        }
        best=left;cur=right;record=left.value();
        blend(1e9);
        assert(!expired && legal(best) && Ideal::m>1);
        ++runs;
        int side=0;
        for(int i=1;i<state[0].size;i++)
            if(state[0].opt[i].val>state[0].opt[side].val)side=i;
        Route got{};
        int k=0;
        for(int id=0;id>=0;) {
            auto c=state[id].opt[side];
            auto v=b[c.item];
            for(int j=0;j<v.len;j++) got.a[++k]=v.x+j;
            id=c.next;side=c.side;
        }
        got.count();
        assert(k==n && legal(got));
        auto val=[&](const Route& a){return a.g-rho*a.e-mu*a.c;};
        auto ref=val(left);
        Route r{};
        auto enumerate=[&](auto&& dfs,int i,int used)->void{
            if(i>n) {
                ++leaves;
                r.count();
                ref=max(ref,val(r));
                return;
            }
            for(int x=1;x<=n;x++)if(!(used>>x&1) && L[x]<=i && i<=H[x]) {
                bool ok=true;
                for(int y=1;y<x;y++) if(!(used>>y&1) && right.pos[y]<right.pos[x])ok=false;
                int last=r.a[i-1];
                if(last && last<n && right.pos[last]+1==right.pos[last+1] && x!=last+1)ok=false;
                if(!ok)continue;
                r.a[i]=x;
                dfs(dfs,i+1,used|(1<<x));
            }
        };
        enumerate(enumerate,1,0);
        assert(abs(val(got)-ref)<1e-5);
        wins+=got.value()>max(left.value(),right.value())+1e-6;
    }
    cout<<"instances "<<runs<<" orders "<<leaves<<" both_beaten "<<wins<<'\n';
}
