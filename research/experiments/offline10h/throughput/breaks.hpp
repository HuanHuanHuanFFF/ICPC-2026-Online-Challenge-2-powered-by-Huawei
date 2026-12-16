#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <vector>
#include <cstdint>
namespace exact_breaks {
using Wide=__int128_t;
struct Result {
    bool ok=false; Wide gain=0;long long delta=0;
    long double ways=0; // For diagnostics only. Never select with this count.
    std::vector<int> order;
};
// Cuts are the MANDATORY, EXACT old broken arc positions, strictly ascending in [1,n-1].
// Edge callback uses task ids. Return the maximum linear utility ignoring the global budget.
// Setting edge=0 and price=1 gives the exact minimum fee and hence a feasibility test.
template<class Node,class Price>
Result solve(int n,const int* root,const Node* node,const std::vector<int>& cuts,long long price,Price edge) {
    struct Entry {bool ok=false;int from;Wide value;long long dc;long double count=0;};
    Result result;
    int k=int(cuts.size())+1;
    std::vector<int> pos(n+1),sumO(k+1),sumP(k+1),l(k+1,n),r(k+1,n);
    std::vector<std::array<Entry,2>> dp(k+1);
    std::vector<int> b{0};b.insert(b.end(),cuts.begin(),cuts.end());b.push_back(n);
    Wide removed=0;
    for(int t=1;t<=k;t++){
        assert(b[t-1]<b[t]);
        for(int i=b[t-1]+1;i<=b[t];i++){
            int x=root[i];pos[x]=i;
            l[t]=std::min(l[t],i-node[x].l);r[t]=std::min(r[t],node[x].r-i);
            sumO[t]+=node[x].o;sumP[t]+=node[x].p;
        }
        if(t<k)removed+=edge(root[b[t]],root[b[t]+1]);
    }
    dp[0][1]={true,-1,0,0,1};
    for(int t=0;t<k;t++){
        if(!dp[t][0].ok&&!dp[t][1].ok)continue;
        bool yes=t+1<k;
        if(yes){
            yes=(r[t+1]>=b[t+2]-b[t+1]&&l[t+2]>=b[t+1]-b[t]);
            for(int i=b[t+1]+1;i<=b[t+2]&&yes;i++)
                for(int x:node[root[i]].pre)if(pos[x]>b[t]&&pos[x]<=b[t+1]){yes=false;break;}
        }
        for(int s=0;s<2;s++)if(dp[t][s].ok){
            auto u=dp[t][s];
            auto move=[&](int tag,Wide extra,long long fee,int first) {
                auto &v=dp[t+1+tag][tag];
                Wide value=u.value+extra+(t?edge(root[b[t-s]],root[first]):0)-Wide(price)*fee;
                long long delta=u.dc+fee;
                v.count+=u.count;
                if(!v.ok||value>v.value||(value==v.value&&delta<v.dc))
                    v={true,s,value,delta,v.count};
            };
            if(s)move(0,0,0,b[t]+1);
            if(yes)move(1,edge(root[b[t+2]],root[b[t]+1]),
                1LL*sumO[t+2]*sumP[t+1]-1LL*sumO[t+1]*sumP[t+2],b[t+1]+1);
        }
    }
    auto x=dp[k][0],y=dp[k][1];
    if(!x.ok&&!y.ok)return result;
    int s=(!x.ok||(y.ok&&(y.value>x.value||(y.value==x.value&&y.dc<x.dc))));
    result.ok=true;result.ways=x.count+y.count;result.gain=dp[k][s].value-removed;
    result.delta=dp[k][s].dc;result.order.resize(n+1);
    for(int t=k;t>0;){
        int last=b[t];int v=t-s-1;int start=b[v];
        auto emit=[&](int j){for(int i=b[j-1]+1;i<=b[j];i++)result.order[++start]=root[i];};
        emit(t);if(s)emit(t-1);
        assert(start==last);s=dp[t][s].from;t=v;
    }
    return result;
}
}
