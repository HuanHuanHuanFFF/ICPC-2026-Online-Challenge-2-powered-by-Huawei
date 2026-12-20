// Generate integer parameters for the fixed triangular witness, all 4<=k<=250.
// Floating crossings only suggest constants. Verification is independent.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <utility>
using namespace std;
const double F=500000.;
int main() {
    puts("k,d,g,c,Q,A,B,a,b");
    int missing=0;
    for (int k=4;k<=250;++k) for(int d=3;2*d<=k+2;++d) {
        int m=k-3;
        bool found=false;
        constexpr int c=4,g=400;
        int H=50000000+200*d-500;
        int Q=H-g*m;
        if(Q<0||Q>50000000) continue;
        auto f=[&](double y,int z) {return H*expm1((z-c*y)/F)+g*y;};
        auto strip=[&](int s,int z) {
            int v=m-d+1+s;
            double low=max(f(m,z),f(max(0,v),z));
            double high=v>0?f(v-1,z):400000;
            return make_pair(low,high);
        };
        double tol=.00024, floor0=d>3?-f(1,0):1e6;
        if(min({floor0,d==3?1e6:-f(d-3,0),f(d-2,0)})<tol)continue;
        for(int a=1000;a>=970&&!found;--a) {
            auto [l0,h0]=strip(0,3*a);
            if(l0+tol>h0||l0>=300000)continue;
            double mid=f(m-d+0.5,3*a)/3;
            int A=lround(mid);
            if(A<1 || A>100000 || min(3*A-l0,h0-3*A)<tol)continue;
            // The s=1 and s=2 boundary readings must differ by A.
            int b0=lround(c*(m-d+2.5)+F*log((A+g)/(H*expm1((a+c)/F))));
            for(int j=0;j<17&&!found;++j){
                int b=b0+((j&1)?1:-1)*((j+1)/2);
                if(b<1||b>2000||a==b)continue;
                auto [l1,h1]=strip(1,a+b);
                auto [l2,h2]=strip(2,b);
                double lo=max(l1-A,l2),hi=min(h1-A,h2);
                int B=ceil(lo+tol);
                if(B<1 || B>200000 || hi-B<tol || A==B)continue;
                printf("%d,%d,%d,%d,%d,%d,%d,%d,%d\n",k,d,g,c,Q,A,B,a,b);
                found=true;
            }
        }
        if(!found){fprintf(stderr,"missing %d %d\n",k,d);++missing;}
    }
    fprintf(stderr,"uncovered %d\n",missing);
    return missing?1:0;
}
