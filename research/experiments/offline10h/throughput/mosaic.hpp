#pragma once
#include "frontier.hpp"
// Table for a fixed root, maximize an integer additive edge utility minus a price per extra token-cost unit.
// Edge callback uses ORIGINAL POSITIONS, with a zero-valued dummy vertex 0. No global budget inside the DP.
namespace rotation_frontier {
using Wide=__int128_t;
struct Tiling { Wide value;std::vector<int> ranks;int moved=0,touching=0; };
template<class EdgeValue>
Tiling tile(int n,const Table& t,const int* po,const int* pp,long long price,EdgeValue edge) {
    struct State {Wide val;int prev,end,tail;};
    std::vector<std::vector<int>> ends(n+1);
    std::vector<std::vector<const Row*>> start(n+1);
    std::vector<int> count(n+1),offset(n+1);
    for(const auto& r:t.rows){
        if(r.h==1)count[r.b]=r.w;
        start[r.b-r.h].push_back(&r);
    }
    constexpr Wide neg=-(Wide(1)<<126);
    std::vector<State> v;v.reserve(n+1+t.first);
    for(int b=0;b<=n;b++){
        offset[b]=int(v.size());
        for(int w=0;w<=count[b];w++){
            ends[b+w].push_back(int(v.size()));
            v.push_back({neg,-1,b+w,b});
        }
    }
    v[0].val=0;
    for(int a=0;a<n;a++){
        const Wide last=edge(a,a+1);
        auto entry=[&](int token){
            int best=-1;Wide x=neg;
            for(int q:ends[a]){
                Wide h=v[q].val+edge(v[q].tail,token)-last;
                if(h>x)x=h,best=q;
            }
            return std::pair<Wide,int>(x,best);
        };
        auto [x,p]=entry(a+1);auto& stay=v[offset[a+1]];stay.val=x;stay.prev=p;
        for(const Row* r:start[a]){
            int b=r->b;
            auto [val,source]=entry(b+1);
            val-=edge(b,b+1);
            long long input=pp[b]-pp[a],output=po[b]-po[a];
            auto *begin=v.data()+offset[b];
            for(int w=1;w<=r->w;w++){
                int d=b+w;
                long long dc=input*(po[d]-po[b])-output*(pp[d]-pp[b]);
                Wide y=val+edge(d,a+1)-Wide(price)*dc;
                if(y>begin[w].val)begin[w].val=y,begin[w].prev=source;
            }
        }
    }
    int at=*std::max_element(ends[n].begin(),ends[n].end(),[&](int i,int j){return v[i].val<v[j].val;});
    Tiling answer{v[at].val,std::vector<int>(n+1)};
    bool right=false;
    while(at){
        auto& q=v[at];assert(q.prev>=0);int a=v[q.prev].end,b=q.tail,d=q.end;
        if(b==d){answer.ranks[d]=d;right=false;}
        else{
            answer.touching+=right;right=true;answer.moved++;int u=a;
            for(int i=b+1;i<=d;i++)answer.ranks[++u]=i;
            for(int i=a+1;i<=b;i++)answer.ranks[++u]=i;
            assert(u==d);
        }
        at=q.prev;
    }
    return answer;
}
}
