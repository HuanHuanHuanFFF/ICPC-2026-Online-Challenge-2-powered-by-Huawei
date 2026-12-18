#pragma once
#include <vector>
#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <unordered_set>
// Decide simultaneous membership in two sets of disjoint adjacent swaps.
// 1-based. Exact for windows+DAG, without budget. The endpoints must be legal.
// If a common legal order exists, return one. Inspect its budget independently.
namespace twolayer {
struct Front {
    int i,b=0,d=0,grow=0;
    bool ready() const {return d==0;}
    bool can(int j,int right)const{
        return ready()?i<=j&&j<=right:j==i||(grow&&j==d+1&&j<=right);
    }
    bool used(int j)const{return j<i||(b<j&&j<=d);}
    Front step(int j)const{
        if(ready())return i==j?Front{i+1}:Front{i,j-1,j,1};
        if(i==j)return i==b?Front{d+1}:Front{i+1,b,d,0};
        assert(grow&&j==d+1);return {i,b,d+1,1};
    }
};
struct Result {
    bool ok=false;
    int longest=0,largest=0,parts=0;
    long long visited=0,branches=0;
    std::vector<int> middle;
};
template<class Node>
Result bridge(int n,const int* p,const int* q,const Node* v){
    assert(n>0&&n<=500);
    Result ans;std::vector<int> pp(n+1),qq(n+1),desc;
    for(int i=1;i<=n;i++)pp[p[i]]=qq[q[i]]=i;
    std::vector<int> border{0};
    for(int i=1,z=0;i<=n;i++){
        int x=pp[q[i]];z=std::max(z,x);if(z==i)border.push_back(i);
        auto it=std::lower_bound(desc.begin(),desc.end(),-x);
        if(it==desc.end())desc.push_back(-x);else *it=-x;
    }
    ans.longest=int(desc.size());ans.parts=int(border.size())-1;
    for(int j=1;j<=ans.parts;j++)ans.largest=std::max(ans.largest,border[j]-border[j-1]);
    if(ans.longest>4)return ans;
    std::vector<int> u(n+1);
    // Only failed subproblems are stored. Given the used set, the second
    // front is determined up to its phase (growth vs forced return).
    std::unordered_set<unsigned> no;
    for(int j=1;j<=ans.parts;j++){
        int l=border[j-1]+1,r=border[j];
        if(l==r){u[l]=p[l];continue;}
        auto dfs=[&](auto&& dfs,int at,Front x,Front y)->bool{
            if(at>r){assert(x.ready()&&y.ready()&&x.i==r+1&&y.i==r+1);return true;}
            unsigned key=(x.d<<20)|(x.b<<11)|(x.i<<2)|(x.grow<<1)|y.grow;
            if(no.count(key))return false;
            ans.visited++;
            auto extend=[&](int token){
                ans.branches++;
                int s=pp[token],t=qq[token];
                if(!x.can(s,r)||!y.can(t,r)||at<v[token].l||at>v[token].r)return false;
                for(int a:v[token].pre)if(!x.used(pp[a]))return false;
                u[at]=token;
                return dfs(dfs,at+1,x.step(s),y.step(t));
            };
            if(!x.ready()){
                if(extend(p[x.i])||(x.grow&&x.d<r&&extend(p[x.d+1])))return true;
            }else if(!y.ready()){
                if(extend(q[y.i])||(y.grow&&y.d<r&&extend(q[y.d+1])))return true;
            }else{
                for(int k=at;k<=r;k++)if(extend(p[k]))return true;
            }
            if(no.size()>2000000)throw std::length_error("frontier memory guard");
            no.insert(key);
            return false;
        };
        if(!dfs(dfs,l,Front{l},Front{l}))return ans;
    }
    ans.ok=true;ans.middle=std::move(u);
    return ans;
}
}
