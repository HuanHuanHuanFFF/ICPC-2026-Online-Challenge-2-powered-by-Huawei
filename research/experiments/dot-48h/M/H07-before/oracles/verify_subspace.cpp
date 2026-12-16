// T4 zero-error verification. T1 direct residual mincut as exact reference,
// T2 independent cap-4 propagation, no narrowing between the three beforehand.
#include "subspace_distance.hpp"
#include "cut_distance.hpp"
#include "batch_distance.hpp"
#include <cstdio>
#include <cstdlib>
#include <string_view>
using Edge=std::pair<int,int>;
using Dag=std::vector<Edge>;
using Count=unsigned long long;
static unsigned state=0x4b0b8a1u;
static unsigned next_u(){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
struct Stats{
    Count graphs=0,pairs=0,finite=0,equal=0,lo=0,hi=0,sat=0,ambig=0,solved=0,narrowed=0,better_lo=0,better_hi=0;
    Count trace=1469598103934665603ULL;
    void report(const char* mode)const{
        std::printf("%s graphs=%llu pairs=%llu finite=%llu equal=%llu lo_exact=%llu hi_exact=%llu saturated=%llu\n",
          mode,graphs,pairs,finite,equal,lo,hi,sat);
        std::printf("within_T2_ambiguous=%llu closed_by_intersection=%llu narrowed=%llu better_lo=%llu better_hi=%llu trace=%016llx\n",
          ambig,solved,narrowed,better_lo,better_hi,trace);
    }
};
template<int K,int P=251>
static void check(int n,const Dag& dag,Stats& st,bool zeros=false,bool upper=true){
    ++st.graphs;
    mcut::Distance d(n,dag);mcut::Batch base(n,dag);
    mspace::Table<K,P> tab(n,dag,next_u(),zeros,upper,true);
    std::vector<int> seen(n*n,0);
    tab.enumerate([&](int i,int j,mspace::Bounds r){
        ++seen[i*n+j];
        int x=d.solve(i,j);
        const auto b=base.bounds(i,j);
        int low=std::max(b.lo,r.lo),high=std::min(b.hi,r.hi);
        if(!(r.lo>=0 && r.hi<=n && (r.lo==n)==(x==n) && (r.hi==n)==(x==n) && low<=x && x<=high)){
            std::printf("FAIL n=%d i=%d j=%d x=%d T4=[%d,%d] T2=[%d,%d]\n",n,i,j,x,r.lo,r.hi,b.lo,b.hi);
            for(auto [a,c]:dag)std::printf(" %d:%d",a,c);
            std::puts("");std::exit(1);
        }
        if(i==j)return;
        ++st.pairs;
        if(x<n){
            ++st.finite;st.lo+=r.lo==x;st.hi+=r.hi==x;st.equal+=r.lo==r.hi;
            st.sat+=r.saturated;
            if(b.lo!=b.hi) {
                ++st.ambig;st.solved+=low==high;st.narrowed+=low>b.lo || high<b.hi;
                st.better_lo+=low>b.lo;st.better_hi+=high<b.hi;
            }
        }
        st.trace=(st.trace^Count((x*501+r.lo)*501+r.hi))*1099511628211ULL;
    });
    for(int a:seen)assert(a==1);
}
static void sample(int n,int k,Dag& dag){
    if(k%10==0){
        for(int j=1;j<n-1;++j)if(j%2)dag.emplace_back(j,n-1);else dag.emplace_back(0,j);
    }else if(k%10==1){
        int len=2+int(next_u()%unsigned(n-2));
        for(int j=0;j+len<n;++j)dag.emplace_back(j,j+len);
    }else if(k%10==2){
        for(int j=2;j<n;j+=3) {
            dag.emplace_back(j-2,j);
            if(j+2<n)dag.emplace_back(j-1,j+2);
        }
    }else{
        int pct=20+int(next_u()%(k%2?260:100));
        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)
            if(int(next_u()%1000)<pct)dag.emplace_back(u,v);
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string_view mode=argv[1];Stats st;
    if(mode=="tiny"){
        for(int n=1;n<=5;++n)for(int g=0;g<(1<<(n*(n-1)/2));++g){
            int a=0;Dag dag;
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
                if(g&(1<<a++))dag.emplace_back(i,j);
            check<8>(n,dag,st);
        }
    }else if(mode=="six"){
        for(int g=0;g<32768;++g){
            int a=0;Dag dag;
            for(int i=0;i<6;++i)for(int j=i+1;j<6;++j)
                if(g&(1<<a++))dag.emplace_back(i,j);
            check<8>(6,dag,st);
        }
    }else if(mode=="medium" || mode=="binary" || mode=="zero" ||
             mode=="capped" || mode=="largeprime" || mode=="lower"){
        for(int k=0;k<75;++k){
            int n=7+k%28;Dag dag;sample(n,k,dag);
            if(mode=="binary")check<8,2>(n,dag,st);
            else if(mode=="zero")check<8>(n,dag,st,true);
            else if(mode=="capped")check<1>(n,dag,st);
            else if(mode=="largeprime")check<8,65521>(n,dag,st);
            else if(mode=="lower")check<8>(n,dag,st,false,false);
            else check<8>(n,dag,st);
        }
    }else if(mode=="deep"){
        for(int k=0;k<15;++k){int n=38+k*2;Dag dag;sample(n,k,dag);check<8>(n,dag,st);}
    }else return 2;
    st.report(argv[1]);std::puts("PASS");
}

