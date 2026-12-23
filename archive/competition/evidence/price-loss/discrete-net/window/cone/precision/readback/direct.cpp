// Independent readback on four fixed rows, scanning from L's side of the strip.
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <limits>

using I = __int128;
using J = std::int64_t;
constexpr J B=3408073460267, N=55994284, P=500000, S=J(1)<<40;
struct Row { J g,c,r; };
constexpr Row words[]={{7593196,10118764,0},{55994284,B,499000},
                       {17588396,10118764,432000},{24224741,1171086248851,171466}};
constexpr I bound=I(S)*N*B*P;
static_assert(bound>0 && bound>(I(1)<<126));
static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits==53);
I line(Row w, J x, J y) {
    return I(w.g)*S*B*P-I(x)*w.c*N*P-I(y)*w.r*N*B;
}
double read_value(Row w,double x,double y,int form) {
    volatile double quality=double(w.g)/N;
    if(form==2) {
        volatile double cost=x*w.c, risk=y*w.r;
        volatile double adj=quality-cost/B;
        return adj-risk/P;
    }
    volatile double cost=double(w.c)/B, risk=double(w.r)/P;
    volatile double first=x*cost, second=y*risk;
    if(form==0) {
        volatile double adj=quality-first;
        return adj-second;
    }
    volatile double sum=first+second;
    return quality-sum;
}
int main() {
    int bins[3][3]={}, all=0, split=0;
    constexpr auto L=words[0], H=words[1], V=words[2], M=words[3];
    constexpr I scale=I(M.c-L.c)*N*P;
    constexpr I intercept=I(M.g-L.g)*S*B*P;
    constexpr I slope=I(M.r)*N*B;
    for(J j=S*2066/10000; j<=S*2072/10000+1; j++) {
        J i=J((intercept-j*slope-1)/scale);
        assert(i>1 && i+j<S);
        auto lead=line(M,i,j);
        if(lead<=line(H,i,j)) continue;
        assert(line(M,i-1,j)<=line(H,i-1,j));
        assert(lead>line(L,i,j));
        if(lead<=line(V,i,j)) continue;
        int mask=0;
        for(int f=0;f<3;f++){
            double top=-1;
            for(int l=0;l<3;l++) top=std::fmax(top,read_value(words[l],double(i)/S,double(j)/S,f));
            double gap=read_value(M,double(i)/S,double(j)/S,f)-top;
            int index=1+(gap>0)-(gap<0);
            ++bins[f][index];
            mask|=1<<index;
        }
        ++all;
        split+=(mask==7);
    }
    for(auto &b:bins) std::printf("%d %d %d\n",b[0],b[1],b[2]);
    std::printf("%d %d\n",all,split);
}
