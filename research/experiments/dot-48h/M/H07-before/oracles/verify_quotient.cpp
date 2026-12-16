// W4 compare all layers, including exact structural counts before hard budget.
#include "quotient_radius.hpp"
#include <cstdio>
#include <string_view>
using namespace mquot;
using Count=unsigned long long;
static unsigned state=0x298cc123u;
static int pick(int n){state^=state<<13;state^=state>>17;state^=state<<5;return int(state%unsigned(n));}
static Instance make(int n,int k){
    Instance g(n);g.B=1000000000000000LL;
    int pct=k%8==0?0:k%8==1?8:k%8==2?24:k%8==3?65:k%8==4?3:k%8==5?20:0;
    for(int i=0;i<n;++i) {
        g.p[i]=1+pick(10000);g.O[i]=(k%5==0)?0:pick(50001);
        g.C0+=I64(3456)*g.p[i]+I64(17)*g.O[i];g.Q+=pick(100001);
        for(int j=0;j<i;++j)if(pick(100)<pct || (k%8==7 && i-j==3))
            g.dag.emplace_back(j,i);
        if(k%8==4 || k%8==5 || k%8==6) {
            g.l[i]=pick(i+1);g.r[i]=i+pick(n-i);
            if(k%8==5 && pick(3)==0)g.l[i]=g.r[i]=i;
        }
        for(int j=0;j<n;++j)if(i!=j){g.S[i*n+j]=pick(100001);g.R[i*n+j]=pick(1001);}
    }
    if(k%3!=0)g.B=g.anchor().cost+pick(3);
    return g;
}
struct Stats{
    U64 graphs=0,perms=0,layers=0,structural=0,legal=0,fixed=0,trace=1469598103934665603ULL;
    U64 nodes[4]={},pref[4]={};
    void print()const{
        std::printf("graphs=%llu permutations=%llu layers=%llu structural=%llu legal=%llu fixed=%llu trace=%016llx\n",
            (Count)graphs,(Count)perms,(Count)layers,(Count)structural,(Count)legal,(Count)fixed,(Count)trace);
        for(int i=0;i<4;++i)std::printf("mode=%d nodes=%llu prefixes=%llu\n",i,(Count)nodes[i],(Count)pref[i]);
    }
};
static void check(const Instance& g,int high,Stats& st,int left=0,int right=-1){
    ++st.graphs;int n=g.n;if(right<0)right=n;
    high=std::min(high,n-1);
    Vec x=g.identity();std::array<Layer,K+1> truth[2]{};
    do{
        ++st.perms;int d=0;
        for(int i=1;i<n;++i)d+=x[i]!=x[i-1]+1;
        if(d>high)continue;
        Score z{};if(!g.structural(x,z))continue;
        auto add=[&](Layer& a){
            ++a.structural;if(z.cost>g.B)return;
            ++a.legal;
            if(a.order.empty()||mscore::compare(z,a.best,g.B)>0)a.order=x,a.best=z;
        };
        add(truth[0][d]);if(x[0]==0 && x[n-1]==n-1)add(truth[1][d]);
    }while(std::next_permutation(x.begin()+left,x.begin()+right));
    for(int mode=0;mode<4;++mode) {
        Solver s(g,mode>=1,mode>=2,mode>=3,true);
        for(int d=0;d<=high;++d)for(int end=0;end<=(mode==3);++end){
            auto v=s.solve(d,0,end!=0);auto& w=truth[end][d];
            bool ok=v.complete && v.structural==w.structural && v.legal==w.legal &&
                    v.order.empty()==w.order.empty() && (!d || v.depth[d]==v.structural);
            if(ok&&!v.order.empty())ok=mscore::compare(v.best,w.best,g.B)==0;
            if(!ok){
                std::printf("FAIL n=%d d=%d mode=%d end=%d structural=%llu/%llu legal=%llu/%llu\n",n,d,mode,end,
                            (Count)v.structural,(Count)w.structural,(Count)v.legal,(Count)w.legal);
                throw "quotient mismatch";
            }
            if(end){st.fixed+=v.structural;continue;}
            st.nodes[mode]+=v.nodes;st.pref[mode]+=v.prefixes;
            if(mode==3) {
                ++st.layers;st.structural+=v.structural;st.legal+=v.legal;
                st.trace=(st.trace^(U64(v.best.cost)+v.best.h+U64(v.best.risk)*4001+v.legal*37))*1099511628211ULL;
            }
        }
    }
}
static void boundary(int n,int a,int b,Stats& st){
    Instance g=make(n,0);
    for(int i=0;i<n;++i) {
        if(i<a || i>=b)g.l[i]=g.r[i]=i;
        if(i>0 && (i<a || i>b))g.dag.emplace_back(i-1,i);
    }
    g.dag.emplace_back(a,b-1);
    if(a)for(int i=a;i<b;++i)g.dag.emplace_back(a-1,i);
    if(b<n)for(int i=a;i<b;++i)g.dag.emplace_back(i,b);
    check(g,4,st,a,b);
}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    try {
        std::string_view mode=argv[1];Stats st;
        if(mode=="tiny"){
            for(int n=1;n<=6;++n)for(int k=0;k<16;++k)check(make(n,k),5,st);
        }else if(mode=="medium"){
            for(int k=0;k<8;++k)check(make(7,k),6,st);
        }else if(mode=="eight"){
            for(int k=0;k<8;++k)check(make(8,k),4,st);
        }else if(mode=="nine"){
            for(int k=0;k<4;++k)check(make(9,k),5,st);
        }else if(mode=="words"){
            boundary(63,57,63,st);boundary(64,58,64,st);
            boundary(65,59,65,st);boundary(69,61,67,st);
            boundary(129,123,129,st);boundary(133,125,131,st);
        }else return 2;
        auto g=make(6,0);Solver s(g);
        auto a=s.solve(3,1);require(!a.complete && a.nodes==1,"node cap misuse");
        st.print();std::puts("PASS");
    }catch(const char* msg){std::printf("FAIL %s\n",msg);return 1;}
}
