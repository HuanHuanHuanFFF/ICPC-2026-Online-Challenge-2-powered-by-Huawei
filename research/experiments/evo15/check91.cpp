#define main originalMain
#include "../../solvers/CF2291A-Fusion-EvoX-Codex-V91.cpp"
#undef main
#include <cassert>
#include <iostream>
#include <random>

int main(){
    std::mt19937 mt(65191);
    int count=0,better=0;
    for(n=1;n<=500;n+=11){
        Route t{};
        for(int i=1;i<=n;i++){
            t.a[i]=i;O[i]=mt()%50001; P[i]=1+mt()%10000;
        }
        t.count();Meeting::prepare(t);
        for(int rep=0;rep<10000;rep++){
            int l=1+mt()%n,r=1+mt()%n;
            if(l>r)swap(l,r);
            int p=2+mt()%19999,o=mt()%100001;
            auto value=[&](int h){return 1LL*t.u[h]*p-1LL*t.v[h]*o;};
            ll got=value(Meeting::minimum(t,l,r,p,o));
            ll best3=min({value(l),value(r),value((l+r)/2)});
            for(int h=l;h<=r;h++)assert(value(h)>=got);
            ++count;better+=best3>got;
        }
    }
    cout<<count<<" checked, "<<better<<" strictly below the 3-point estimate\n";
}
