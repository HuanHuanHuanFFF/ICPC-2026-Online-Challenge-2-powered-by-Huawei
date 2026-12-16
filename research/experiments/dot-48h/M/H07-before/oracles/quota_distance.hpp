// M T3: safe window/cardinality lower bound for forcing one adjacency.
// Jobs and closed window endpoints are ZERO-BASED positions of feasible P.
// A finite value is generally NOT attainable. Use max with the DAG lower bound.
#ifndef M_QUOTA_DISTANCE_HPP
#define M_QUOTA_DISTANCE_HPP
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <functional>
#include <utility>
#include <vector>
namespace mcut {
struct Gaps {
    static constexpr int INF=1000000;
    std::vector<int> one[2],two[2];  // index of the baseline color (0=B,1=A)
    int mn=0,mx=0,paid=0;
    int empty[3]={},num=0;
    void same(int c,int len,bool terminal) {
        if(len<=0) return;
        if(c)mn+=len,mx+=len;
        (terminal?one[c]:two[c]).push_back(len);
    }
    void segment(const int* color,int l,int r) {
        int last=l-1;
        for(int v=l;v<=r;++v) if(color[v]>=0) {
            mn+=color[v];mx+=color[v];
            if(last<l) same(color[v],v-l,true);
            else if(color[last]==color[v])same(color[v],v-last-1,false);
            else {++paid;mx+=v-last-1;}
            last=v;
        }
        if(last<l)empty[num++]=r-l+1;
        else same(color[last],r-last,true);
    }
    void prepare() {
        for(int c=0;c<2;++c) {
            std::sort(one[c].begin(),one[c].end(),std::greater<int>());
            std::sort(two[c].begin(),two[c].end(),std::greater<int>());
            int sum=0;
            for(auto &x:two[c]) {sum+=x;x=sum;}
        }
    }
    int flip(int c,int need) const {
        int ans=INF;
        for(int z=0;;++z) {
            if(need<=0) {ans=std::min(ans,z);break;}
            auto it=std::lower_bound(two[c].begin(),two[c].end(),need);
            if(it!=two[c].end())ans=std::min(ans,z+2*(1+int(it-two[c].begin())));
            if(z==int(one[c].size()))break;
            need-=one[c][z];
        }
        return ans;
    }
    int finish(int lo,int hi,int t=0,int l=0,int h=0) const {
        if(t<num) {
            int g=empty[t];
            return std::min({finish(lo,hi,t+1,l,h),finish(lo,hi,t+1,l+g,h+g),
                    1+finish(lo,hi,t+1,l,h+g)});
        }
        int extra=0;
        if(mn+l>hi)extra=flip(1,mn+l-hi);
        else if(mx+h<lo)extra=flip(0,lo-mx-h);
        return paid+extra;
    }
    // i->j is a NEW edge. Coded labels 1=A, 0=B, -1=free; lo..hi is A count.
    static int solve(const int* color,int n,int i,int j,int lo,int hi) {
        assert(i!=j && j!=i+1);
        Gaps g;
        int start=0;
        for(int v=0;v<n;++v)if(v+1==n || v==i || v+1==j) {
            if(v+1<n)++g.paid;
            g.segment(color,start,v);start=v+1;
        }
        g.prepare();
        return std::min(n,g.finish(lo,hi));
    }
};

class Quota {
    using Bits=std::bitset<500>;
    int n;
    std::vector<int> l,r;
    std::vector<Bits> an,de;
    int check(int i,int j,int lo,int hi,const Bits& A,const Bits& B) const {
        int z[500];
        for(int v=0;v<n;++v) {
            bool a=A[v] || (v!=j && r[v]<=lo);
            bool b=B[v] || (v!=i && l[v]>=hi-1);
            if(a && b)return n;
            z[v]=a?1:b?0:-1;
        }
        return Gaps::solve(z,n,i,j,lo,hi);
    }
public:
    Quota(std::vector<int> left,std::vector<int> right,
          const std::vector<std::pair<int,int>>& dag)
         :n(int(left.size())),l(std::move(left)),r(std::move(right)),an(n),de(n) {
        assert(n>0 && n<=500 && int(r.size())==n);
        std::vector<std::vector<int>> out(n);
        for(auto [u,v]:dag){assert(0<=u && u<v && v<n);out[u].push_back(v);}
        for(int u=0;u<n;++u)for(int v:out[u]) {
            an[v]|=an[u];an[v][u]=true;l[v]=std::max(l[v],l[u]+1);
        }
        for(int u=n-1;u>=0;--u)for(int v:out[u]) {
            de[u]|=de[v];de[u][v]=true;r[u]=std::min(r[u],r[v]-1);
        }
        for(int u=0;u<n;++u)assert(0<=l[u] && l[u]<=u && u<=r[u] && r[u]<n);
    }
    // sweep=false: one relaxed cardinality interval. sweep=true: all possible t.
    // For a new edge, n means the relaxation is already infeasible.
    int bound(int i,int j,bool sweep=false) const {
        assert(0<=i && i<n && 0<=j && j<n);
        if(i==j)return n;
        if(j==i+1)return 0;
        Bits A=an[i]|an[j],B=de[i]|de[j]; A[i]=B[j]=true;
        if((A&B).any())return n;
        const int lo=std::max({l[i]+1,l[j],int(A.count())});
        const int hi=std::min({r[i]+1,r[j],n-int(B.count())});
        if(lo>hi)return n;
        if(!sweep)return check(i,j,lo,hi,A,B);
        int best=n;
        for(int t=lo;t<=hi;++t)best=std::min(best,check(i,j,t,t,A,B));
        return best;
    }
};
}
#endif
