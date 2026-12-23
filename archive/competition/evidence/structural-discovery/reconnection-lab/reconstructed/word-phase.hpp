#pragma once
#include <algorithm>
#include <array>
#include <functional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

namespace cfrec {
struct WordPhase {
    int n=0,k=0;
    bool ok=false;
    std::vector<std::vector<int>> words, dag, gap_flat;
    std::vector<int> len,U,L,R,A,B,topo,node,offset;
    std::vector<std::vector<unsigned char>> good;

    // Each word lists fixed internal order. Its absolute start is not given.
    WordPhase(const std::vector<int>& l,const std::vector<int>& r,
              const std::vector<std::pair<int,int>>& D,
              const std::vector<std::vector<int>>& W)
        : n(static_cast<int>(l.size())),k(static_cast<int>(W.size())),words(W),
          gap_flat(k*k),L(l),R(r),node(n,-1),offset(n,-1),
          good(k,std::vector<unsigned char>(n)) {
        if (!n || r.size()!=l.size()) return;
        std::vector<int> first(k,0),last(k,n-1);
        for (int a=0;a<k;++a) {
            len.push_back(static_cast<int>(W[a].size())); if (!len.back()) return;
            last[a]=n-len[a];
            for (int j=0;j<len[a];++j) {
                int x=W[a][j];
                if (x<0 || x>=n || node[x]>=0) return;
                node[x]=a;offset[x]=j;
                first[a]=std::max(first[a],l[x]-j);
                last[a]=std::min(last[a],r[x]-j);
            }
        }
        for (int x=0;x<n;++x) if (node[x]<0) {
            node[x]=k+static_cast<int>(U.size());U.push_back(x);
        }
        const int m=k+static_cast<int>(U.size());
        dag.resize(m);A.assign(m,-1);B.assign(m,k);
        std::vector<int> indeg(m);
        auto add=[&](int a,int b){dag[a].push_back(b);++indeg[b];};
        for (auto [x,y]:D) {
            if (node[x]==node[y]) {if (offset[x]>=offset[y]) return;}
            else add(node[x],node[y]);
        }
        for (int a=0;a<k;++a) {A[a]=B[a]=a;if (a+1<k) add(a,a+1);}
        for (int x=0;x<m;++x) if(!indeg[x])topo.push_back(x);
        for (int qi=0;qi<static_cast<int>(topo.size());++qi)
            for(int y:dag[topo[qi]])if(!--indeg[y])topo.push_back(y);
        if (static_cast<int>(topo.size())!=m)return;
        for(int x:topo)for(int y:dag[x]) {
            A[y]=std::max(A[y],A[x]);
            if(x>=k&&y>=k)L[U[y-k]]=std::max(L[U[y-k]],L[U[x-k]]);
        }
        for(int ii=m-1;ii>=0;--ii)for(int y:dag[topo[ii]]) {
            int x=topo[ii];B[x]=std::min(B[x],B[y]);
            if(x>=k&&y>=k)R[U[x-k]]=std::min(R[U[x-k]],R[U[y-k]]);
        }
        for(int x:U)if(L[x]<0||L[x]>R[x]||R[x]>=n)return;
        auto hall=[&](int a,int b) {
            std::vector h(n+2,std::vector<int>(n+2));
            for(int x:U)++h[(A[node[x]]>=a?n:L[x])+1][(B[node[x]]<=b?-1:R[x])+1];
            for(int u=n+1;u>=0;--u)for(int v=0;v<=n+1;++v){
                if(u<n+1)h[u][v]+=h[u+1][v];
                if(v)h[u][v]+=h[u][v-1]-(u<n+1?h[u+1][v-1]:0);
            }
            return h;
        };
        {
            auto h=hall(k,-1);
            for(int u=0;u<n;++u)for(int v=u;v<n;++v)
                if(h[u+1][v+1]>v-u+1)return;
        }
        for(int a=0;a<k;++a){
            int d=len[a];auto h=hall(a,a);std::vector<int> diff(n+1);
            auto forbid=[&](int u,int v){
                u=std::max(u,0);v=std::min(v,n-1);if(u<=v){++diff[u];--diff[v+1];}
            };
            for(int x:U){
                if(A[node[x]]>=a)last[a]=std::min(last[a],R[x]-d);
                if(B[node[x]]<=a)first[a]=std::max(first[a],L[x]+1);
            }
            for(int u=0;u<n;++u)for(int v=u;v<n;++v){
                int h0=v-u+1-h[u+1][v+1];
                if(h0<0)forbid(u-d,v+1);
                else if(h0<std::min(d,v-u+1))forbid(u+h0-d+1,v-h0);
            }
            int active=0,found=0;
            for(int s=0;s<n;++s){
                active+=diff[s];
                good[a][s]=!active&&first[a]<=s&&s<=last[a];
                found+=good[a][s];
            }
            if(!found)return;
        }
        std::vector<int> pref(k+1);
        for(int a=0;a<k;++a)pref[a+1]=pref[a]+len[a];
        for(int a=0;a<k;++a)for(int b=a+1;b<k;++b) {
            int d=len[a],e=len[b],mid=pref[b]-pref[a+1];auto h=hall(a,b);
            int bridge=0;
            if(a+1==b)for(int x:U) if(A[node[x]]==a&&B[node[x]]==b)bridge=1;
            auto& g=gap_flat[a*k+b];g.resize(n-d+1);
            for(int s=0;s<=n-d;++s)g[s]=s+d+mid+bridge;
            for(int u=0;u<n;++u){
                MaxTree left(n),right(n);int v=n-1;
                for(int s=n-d;s>=0;--s){
                    int end=s+d-1;
                    for(;v>=end;--v)if(v>=u){
                        int z=v-u+1-h[u+1][v+1]-mid;
                        left.put(z,v);right.put(z,v-z);
                    }
                    if(u>end+1)continue;
                    int x=std::clamp(end-u+1,0,d);
                    g[s]=std::max({g[s],left.query(-n,x-1)+2,right.query(x,x+e-1)+x+1});
                }
            }
        }
        ok=true;
    }

    bool accepts(const std::vector<int>& s) const {
        if(!ok||s.size()!=words.size())return false;
        for(int b=0;b<k;++b){
            if(s[b]<0||s[b]>=n||!good[b][s[b]])return false;
            for(int a=0;a<b;++a)if(gap_flat[a*k+b][s[a]]>s[b])return false;
        }
        return true;
    }
    bool earliest(std::vector<int>& s) const {
        if(!ok)return false;
        s.assign(k,-1);
        for(int b=0;b<k;++b){
            int t=0;
            for(int a=0;a<b;++a)t=std::max(t,gap_flat[a*k+b][s[a]]);
            while(t<n&&!good[b][t])++t;
            if(t>=n)return false;
            s[b]=t;
        }
        return true;
    }
    std::vector<int> materialize(const std::vector<int>& s) const {
        if(!accepts(s))return{};
        std::vector<int> p(n,-1),ord(topo.size()),l=L,r=R, names=U;
        for(int a=0;a<k;++a)for(int j=0;j<len[a];++j)p[s[a]+j]=words[a][j];
        for(int i=0;i<static_cast<int>(topo.size());++i)ord[topo[i]]=i;
        for(int x:U){
            int a=A[node[x]],b=B[node[x]];
            if(a>=0)l[x]=std::max(l[x],s[a]+len[a]);
            if(b<k)r[x]=std::min(r[x],s[b]-1);
        }
        std::sort(names.begin(),names.end(),[&](int x,int y){return l[x]<l[y];});
        using E=std::tuple<int,int,int>;
        std::priority_queue<E,std::vector<E>,std::greater<E>> heap;
        std::size_t j=0;
        for(int d=0;d<n;++d)if(p[d]<0){
            while(j<names.size()&&l[names[j]]<=d){
                int x=names[j++];heap.emplace(r[x],ord[node[x]],x);
            }
            if(heap.empty()||std::get<0>(heap.top())<d)return{};
            p[d]=std::get<2>(heap.top());heap.pop();
        }
        if(!heap.empty()||j!=names.size())return{};
        return p;
    }

private:
    struct MaxTree {
        static constexpr int none=-100000000;
        int n,z=1;std::vector<int> t;
        explicit MaxTree(int N):n(N){while(z<2*n+1)z*=2;t.assign(2*z,none);}
        void put(int q,int x){
            int i=z+q+n;if(t[i]>=x)return;t[i]=x;
            for(i>>=1;i;i>>=1){int w=std::max(t[2*i],t[2*i+1]);if(w==t[i])break;t[i]=w;}
        }
        int query(int l,int r)const{
            l=std::max(l,-n);r=std::min(r,n);int ans=none;
            for(l+=z+n,r+=z+n;l<=r;l>>=1,r>>=1){
                if(l&1)ans=std::max(ans,t[l++]);
                if(!(r&1))ans=std::max(ans,t[r--]);
            }
            return ans;
        }
    };
};
}
