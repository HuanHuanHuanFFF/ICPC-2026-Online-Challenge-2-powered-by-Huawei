#pragma once
#include "twolayer.hpp"
// Maximum linear reward over all common structural intermediates, unrestricted by common cuts.
// Budget is not part of this maximization. Edge prices have dummy start 0 worth zero.
namespace twolayer {
using Wide=__int128_t;
struct Center {
    bool ok=false;Wide value=0; // absolute sum(edge) - rate * nonconstant fee
    long long states=0,branches=0;
    std::vector<int> order;
};
template<bool exclude=false,class Node,class Arc>
Center center(int n,const int* p,const int* q,const Node* v,long long rate,Arc price,
              const std::vector<std::vector<int>>& blocked={}){
    assert(n>0&&n<=500);
    Center ans;
    struct Item {Front x,y;int end,id;Wide value;int trie=0;};
    struct Link {int end,previous;};
    std::vector<Item> old,cur;
    std::vector<int> pp(n+1),qq(n+1),O(n+1);
    const int N=n+1;
    std::vector<int> pred(N*N);
    for(int i=1;i<=n;i++)pp[p[i]]=qq[q[i]]=i;
    for(int i=1;i<=n;i++){
        O[i]=O[i-1]+v[p[i]].o;
        int a=N*i;
        for(int u:v[i].pre)pred[a+pp[u]]++;
        for(int j=1;j<=n;j++)pred[a+j]+=pred[a+j-1];
    }
    old.push_back({{1},{1},0,-1,0});
    std::vector<Link> links;
    bool trace=true;
    const int base=4*N*N+N;
    // One surviving banned prefix has a unique pair of deterministic fronts.
    // Trie vertex 0 is reserved for output prefixes that have already diverged.
    std::vector<std::vector<int>> trie;
    if constexpr(exclude){
        trie.resize(2,std::vector<int>(N));old[0].trie=1;
        for(const auto& path:blocked){
            assert(int(path.size())==N);int x=1;
            for(int t=1;t<=n;t++){
                int y=path[t];
                if(!trie[x][y]){
                    trie[x][y]=int(trie.size());trie.emplace_back(N);
                }
                x=trie[x][y];
            }
        }
    }
    std::vector<int> index(base+trie.size(),-1),reset;
    for(int t=1;t<=n;t++){
        cur.clear();reset.clear();
        for(const auto& a:old){
            ans.states++;
            Front x=a.x,y=a.y;
            long long output=O[x.i-1]+O[x.d]-O[x.b];
            auto step=[&](int z){
                ++ans.branches;
                int s=pp[z],r=qq[z];
                if(!x.can(s,n)||!y.can(r,n)||t<v[z].l||t>v[z].r)return;
                auto pre=pred.data()+N*z;
                if(pre[x.i-1]+pre[x.d]-pre[x.b]!=pre[n])return;
                Front u=x.step(s),w=y.step(r);
                // When both are ready the seam to the next item needs the last
                // token. Otherwise an active front fixes that token itself.
                int key=(u.ready()&&w.ready())?4*N*N+z:4*(N*u.i+u.b)+2*u.grow+w.grow;
                int child=0;
                if constexpr(exclude){
                    if(a.trie)child=trie[a.trie][z];
                    if(child){
                        if(t==n)return;
                        key=base+child;
                    }
                }
                assert(key>=0&&key<int(index.size()));
                int& at=index[key];
                Wide value=a.value+price(a.end,z)-Wide(rate)*output*v[z].p;
                if(at==-1){
                    reset.push_back(key);
                    at=int(cur.size());
                    cur.push_back({u,w,z,a.id,value,child});
                }else {
                    auto& b=cur[at];
                    assert(b.x.d==u.d&&b.y.i==w.i&&b.y.b==w.b&&b.y.d==w.d&&b.end==z);
                    if(value>b.value)b.value=value,b.id=a.id;
                }
            };
            if(!x.ready()){
                step(p[x.i]);
                if(x.grow&&x.d<n)step(p[x.d+1]);
            }else if(!y.ready()){
                step(q[y.i]);
                if(y.grow&&y.d<n)step(q[y.d+1]);
            }else{
                for(int i=t;i<=n;i++)step(p[i]);
            }
        }
        if(cur.empty())return ans;
        if(trace&&cur.size()+links.size()>8000000){trace=false;links.clear();}
        if(trace)for(auto& x:cur){
            links.push_back({x.end,x.id});x.id=int(links.size())-1;
        }
        for(int k:reset)index[k]=-1;
        old.swap(cur);
    }
    auto best=*std::max_element(old.begin(),old.end(),[](const Item& a,const Item& b){return a.value<b.value;});
    ans.ok=true;ans.value=best.value;
    if(trace){
        int j=best.id;ans.order.resize(N);
        for(int i=n;i>=1;i--){
            assert(j>=0);ans.order[i]=links[j].end;j=links[j].previous;
        }
        assert(j==-1);
    }
    return ans;
}
}
