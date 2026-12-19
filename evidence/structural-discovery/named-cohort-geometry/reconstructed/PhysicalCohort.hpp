#pragma once
#include "CanonicalExterior.hpp"
namespace cf_named {

// Native input is a complete n-task instance, not a partial exterior matching.
class PhysicalCohort {
    Native g; bool base_ok=false;
    struct Roles {bool ok=true;int lo=0,hi=-1;std::vector<int> index,kind;}; // -1 P, 0 N, +1 D
    Roles classify(const std::vector<int>& w) const {
        int n=g.n,k=(int)w.size();Roles r;r.hi=n-k;
        r.index.assign(n,-1);r.kind.assign(n,0);
        if(!base_ok||k==0||k>n){r.ok=false;return r;}
        for(int i=0;i<k;++i) {
            int j=w[i];if(j<0||j>=n||r.index[j]>=0){r.ok=false;return r;}
            r.index[j]=i;r.lo=std::max(r.lo,g.win[j].first-i);
            r.hi=std::min(r.hi,g.win[j].second-i);
        }
        if(r.lo>r.hi){r.ok=false;return r;}
        std::vector<int> pred(n,-1);std::vector<char> succ(n,0);
        for(int u:g.topo) {
            if(r.index[u]>=0&&pred[u]>=r.index[u]){r.ok=false;return r;}
            int last=std::max(pred[u],r.index[u]);
            for(int v:g.out[u])pred[v]=std::max(pred[v],last);
        }
        for(auto it=g.topo.rbegin();it!=g.topo.rend();++it) {
            int u=*it;for(int v:g.out[u])if(r.index[v]>=0||succ[v])succ[u]=1;
        }
        for(int j=0;j<n;++j)if(r.index[j]<0) {
            if(pred[j]>=0&&succ[j]){r.ok=false;return r;}
            r.kind[j]=succ[j]?-1:pred[j]>=0?1:0;
        }
        return r;
    }
    class Tree {
        int n;std::vector<int> mn,lazy;
        void build(int x,int l,int r,const std::vector<int>& A) {
            if(l+1==r){mn[x]=A[l];return;}int m=(l+r)/2;
            build(x*2,l,m,A);build(x*2+1,m,r,A);mn[x]=std::min(mn[x*2],mn[x*2+1]);
        }
        void add(int x,int l,int r,int a,int b,int v) {
            if(r<=a||b<=l)return;
            if(a<=l&&r<=b){mn[x]+=v;lazy[x]+=v;return;}
            int m=(l+r)/2;add(x*2,l,m,a,b,v);add(x*2+1,m,r,a,b,v);
            mn[x]=lazy[x]+std::min(mn[x*2],mn[x*2+1]);
        }
        int find(int x,int l,int r,int lim)const {
            if(mn[x]>=lim)return -1;
            if(l+1==r)return l;
            int m=(l+r)/2;
            int s=find(x*2+1,m,r,lim-lazy[x]);
            return s>=0?s:find(x*2,l,m,lim-lazy[x]);
        }
    public:
        explicit Tree(const std::vector<int>& A):n((int)A.size()),mn(n*4),lazy(n*4){build(1,0,n,A);}
        void suffix_add(int a,int v){add(1,0,n,a,n,v);}
        int last_below(int lim)const{return find(1,0,n,lim);}
    };
public:
    PhysicalCohort(int slots,const std::vector<Window>& win,const std::vector<Arc>& edges={}):
        g(slots,win,edges) {
        if(g.c!=g.n)throw std::invalid_argument("PhysicalCohort requires n tasks for n seats");
        base_ok=g.ok&&all_seated(interval_edf(g.n,g.win,{},g.rank));
    }
    // One byte per possible start. Empty word unsupported; no false hard-B promise.
    // Constructor O(n log n+m); O(m+n log n) per word, O(n+m) memory.
    std::vector<char> starts(const std::vector<int>& w) const {
        int n=g.n,k=(int)w.size();if(k<=0||k>n)return {};
        std::vector<char> ans(n-k+1);Roles r=classify(w);if(!r.ok)return ans;
        std::vector<std::vector<int>> NL(n);std::vector<int> byR(n),PL(n),f(n),diff(n+1);
        int p=0;
        for(int j=0;j<n;++j)if(r.index[j]<0) {
            auto [l,b]=g.win[j];
            if(r.kind[j]==-1){++p;++PL[l];}
            else {++byR[b];if(r.kind[j]==0)NL[l].push_back(b);}
        }
        int cumulative=0;
        for(int b=0;b<n;++b){cumulative+=byR[b];f[b]=b+1-p-cumulative;}
        Tree tr(f);int offset=0;
        for(int a=0;a+k<=n;++a) {
            int b=tr.last_below(k-offset); // all bad b intervals nest on start axis
            if(b>=a+k-1){++diff[a];--diff[b-k+2];}
            offset+=PL[a]-1;
            for(int b0:NL[a])tr.suffix_add(b0,1);
        }
        int active=0;
        for(int u=0;u+k<=n;++u){active+=diff[u];ans[u]=!active&&u>=r.lo&&u<=r.hi;}
        return ans;
    }
    // Exact native labelled witness for one physical start; empty = impossible.
    std::vector<int> witness(const std::vector<int>& w,int u) const {
        int n=g.n,k=(int)w.size();auto r=classify(w);
        if(!r.ok||u<r.lo||u>r.hi)return {};
        std::vector<int> id,tie,word(n,-1);std::vector<Window> ext;std::vector<char> avail(n,1);
        for(int i=0;i<k;++i){avail[u+i]=0;word[u+i]=w[i];}
        for(int j=0;j<n;++j)if(r.index[j]<0) {
            auto [l,b]=g.win[j];if(r.kind[j]==-1)b=std::min(b,u-1);
            if(r.kind[j]==1)l=std::max(l,u+k);
            if(l>b)return {};
            id.push_back(j);tie.push_back(g.rank[j]);ext.push_back({l,b});
        }
        auto seat=interval_edf(n,ext,avail,tie);if(!all_seated(seat))return {};
        for(int i=0;i<(int)id.size();++i)word[seat[i]]=id[i];
        return word;
    }
};
} // namespace cf_named
