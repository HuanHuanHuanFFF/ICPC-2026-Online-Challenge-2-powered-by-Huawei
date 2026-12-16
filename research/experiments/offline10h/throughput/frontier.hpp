#pragma once
#include <vector>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cassert>

// For a legal 1-based order P, replace P[a+1..b] P[b+1..d] by the two blocks in opposite order.
// This is exactly the structural domain (DAG + position windows), not the token budget.
namespace rotation_frontier {
// Sharp maximum over all n-job instances having a cover by k nonempty forced chains.
inline std::int64_t maximum(int n,int k){
    assert(1<=k&&k<=n);
    std::int64_t m=n-k,p=k;
    return (p+1)*p*(p-1)/6 + m*p*(p-1)/2 + (p-1)*(m/2)*((m+1)/2);
}
struct Row { int b,h,w; std::int64_t end; };
struct Table {
    std::vector<Row> rows;
    std::int64_t total=0;
    int first=0;
    template<class Node>
    void build(int n,const int* order,const Node* nodes) {
        rows.clear();total=0;first=0;
        std::vector<int> pos(n+1),left(n+1),right(n+1),prefix(n+1),head(n+1);
        std::vector<std::vector<int>> out(n+1);
        for(int j=1;j<=n;++j) {
            int x=order[j];const auto& v=nodes[x];pos[x]=j;
            left[j]=j-v.l;right[j]=v.r-j;
            for(int y:v.pre) {assert(pos[y]&&pos[y]<j);out[pos[y]].push_back(j);}
        }
        prefix[0]=n;
        for(int b=1;b<n;++b) {
            int d=std::min(n-b,right[b]);
            if(!out[b].empty())d=std::min(d,out[b][0]-b-1);
            for(int w=1;w<=d;++w) {
                if(left[b+w]==0){d=w-1;break;}
                prefix[w]=std::min(prefix[w-1],left[b+w]);
            }
            first+=d;
            for(int i=b;i>0&&d;--i) {
                int h=b-i+1;int& q=head[i];const auto& s=out[i];
                while(q<int(s.size())&&s[q]<=b)++q;
                d=std::min(d,right[i]);
                if(q<int(s.size()))d=std::min(d,s[q]-b-1);
                while(d&&prefix[d]<h)--d;
                if(d){total+=d;rows.push_back({b,h,d,total});}
            }
        }
    }
    // Zero-based rank among all valid rotations. A uniform rank gives a uniform rotation.
    std::array<int,3> decode(std::int64_t rank)const {
        assert(0<=rank&&rank<total);
        auto i=std::upper_bound(rows.begin(),rows.end(),rank,[](auto x,const Row& r){return x<r.end;});
        return {i->b-i->h,i->b,i->b+1+int(rank-i->end+i->w)};
    }
};
}

namespace rotation_frontier {
// For each structural row return a budget-feasible right length, or 0 if none exists.
// Among chosen lengths we minimize normalized excess, not the total fee or original score.
// Prefix sums po/pp use position indices 0..n. slack=B-C must be nonnegative.
template<class T>
std::vector<int> witness(const Table& table,const T* po,const T* pp,std::int64_t slack) {
    using I=__int128_t;
    assert(slack>=0);
    struct Seg {std::int64_t o,p;int w;};
    std::vector<int> out(table.rows.size());
    std::vector<Seg> hull;
    int b=-1,width=0;
    auto cross=[](Seg x,Seg y){return I(x.o)*y.p-I(y.o)*x.p;};
    for(int t=int(table.rows.size())-1;t>=0;--t) {
        auto row=table.rows[t];
        if(row.b!=b){b=row.b;width=0;hull.clear();}
        assert(width<=row.w);
        while(width<row.w) {
            int w=++width;
            Seg z{po[b+w]-po[b],pp[b+w]-pp[b],w};
            assert(z.p>0);
            while(hull.size()>=2){
                auto x=hull[hull.size()-2],y=hull.back();
                if(cross(x,y)*(z.p-y.p)>cross(y,z)*(y.p-x.p))break;
                hull.pop_back();
            }
            hull.push_back(z);
        }
        Seg X{po[b]-po[b-row.h],pp[b]-pp[b-row.h],0};
        assert(X.p>0);
        while(hull.size()>=2){
            auto x=hull[hull.size()-2],y=hull.back();
            if(cross(x,y)*X.p>I(slack)*(y.p-x.p))break;
            hull.pop_back();
        }
        if(cross(hull.back(),X)<=slack)out[t]=hull.back().w;
    }
    return out;
}
}
