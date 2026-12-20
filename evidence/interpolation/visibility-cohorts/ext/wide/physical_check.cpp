// Recompute the native 40-task score for every labelled mask using the
// forward token rule. No count-to-score formula or instance arguments.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
using namespace std;
using I = long long;
using Layer = array<int,4>;

int main(){
    constexpr int n=40, k=20;
    ifstream in("evidence/interpolation/visibility-cohorts/ext/wide/twenty.in");
    assert(in.is_open());
    int size,M;
    I start,budget;
    in>>size>>start>>budget;
    assert(size==n && start==1);
    long double q[n],S[n][n],R[n][n],base=0;
    I o[n],p[n],v[n];
    for(int i=0;i<n;i++){
        in>>q[i]>>o[i]>>p[i]>>v[i];
        base+=q[i];
    }
    for(auto &row:S)for(auto &x:row)in>>x;
    for(auto &row:R)for(auto &x:row)in>>x;
    in>>M;
    assert(M==0);
    for(int i=0;i<n;i++){
        int l,r;
        in>>l>>r;
        assert(l==i/2*2+1 && r==l+1);
    }
    assert(in.good());
    I maximum=0;
    auto value = [&](int mask){
        I tokens=start,cost=0;
        int prev=-1;
        long double quality=base,risk=0;
        for(int i=0;i<n;i++){
            int x=i^((mask>>(i/2))&1);
            if(prev>=0){
                quality+=S[prev][x];
                risk+=R[prev][x];
            }
            cost+=tokens*p[x]+o[x]*v[x];
            tokens+=o[x];
            prev=x;
        }
        assert(cost<=budget);
        maximum=max(maximum,cost);
        return 100*quality/(base+100*(n-1))*exp(-((long double)cost)/budget-.002L*risk);
    };
    long double gate=min(value(0),value((1<<k)-1)), nearest=100;
    map<Layer,bool> projected;
    int admitted=0, red_near=20;
    for(int mask=0;mask<(1<<k);mask++){
        long double score=value(mask);
        bool ok=score>=gate;
        assert(ok==(round(score*1e10L)>=round(gate*1e10L)));
        if(mask)nearest=min(nearest,abs(gate-score));
        Layer label{mask&1,3-__builtin_popcount((mask>>1)&7),
                    3-__builtin_popcount((mask>>4)&7),__builtin_popcount(mask>>7)};
        auto [entry,fresh]=projected.emplace(label,ok);
        assert(fresh || entry->second==ok);
        if(ok && mask)red_near=min(red_near,__builtin_popcount(mask));
        admitted+=ok;
    }
    cout<<"labels="<<(1<<k)<<" projected="<<projected.size()<<" accepted="<<admitted
        <<" nearest_to_V="<<red_near<<" max_cost="<<maximum<<'\n';
    int count=0;
    for(auto [layer,ok]:projected)if(ok)count++;
    cout<<"accepted_layers="<<count<<" nearest_gap="<<scientific<<setprecision(6)<<nearest<<'\n';
    assert(admitted==64342 && count==33 && projected.size()==448 && maximum==5562127379);
    assert(red_near==5 && nearest>1.7e-8L);
}
