// T5: all starts of a prescribed consecutive block ignoring fee/score.
// Vertices and slots are zero based. Vertex numbers must be topological but
// need not themselves satisfy pinned windows. No code from external solvers.
#ifndef M_BLOCK_SLOTS_HPP
#define M_BLOCK_SLOTS_HPP
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>
namespace mpark {
using U=std::uint64_t;
using Vec=std::vector<int>;
using Arcs=std::vector<std::pair<int,int>>;
struct Mask {
    static constexpr int W=16,N=W*64;
    std::array<U,W> w{};
    U active=0;
    void set(int i){
        assert(0<=i && i<N);w[i>>6]|=U(1)<<(i&63);active|=U(1)<<(i>>6);
    }
    void drop(int i){
        assert(0<=i && i<N);
        if(!(w[i>>6]&=~(U(1)<<(i&63))))active&=~(U(1)<<(i>>6));
    }
    bool has(int i)const{return 0<=i && i<N && (w[i>>6]>>(i&63)&1);}
    bool any()const{return active!=0;}
    bool same(const Mask& z)const{return w==z.w && active==z.active;}
    void join(const Mask& z){
        for(U m=z.active;m;m&=m-1){int k=std::countr_zero(m);w[k]|=z.w[k];}
        active|=z.active;
    }
    void without(const Mask& z){
        for(U m=active&z.active;m;m&=m-1){
            int k=std::countr_zero(m);if(!(w[k]&=~z.w[k]))active&=~(U(1)<<k);
        }
    }
    void keep(const Mask& z){
        for(U m=active;m;m&=m-1){
            int k=std::countr_zero(m);if(!(w[k]&=z.w[k]))active&=~(U(1)<<k);
        }
    }
    bool intersects(const Mask& z)const{
        for(U m=active&z.active;m;m&=m-1){
            int k=std::countr_zero(m);if(w[k]&z.w[k])return true;
        }
        return false;
    }
    int first()const{
        if(!active)return N;
        int k=std::countr_zero(active);
        return k*64+std::countr_zero(w[k]);
    }
    int next(int start)const{ // first set bit >= start, or N
        assert(start>=0);
        if(start>=N)return N;
        int k=start>>6;
        U a=w[k]&(~U(0)<<(start&63));
        if(a)return k*64+std::countr_zero(a);
        U later=active&(~U(0)<<(k+1));
        if(!later)return N;
        k=std::countr_zero(later);
        return k*64+std::countr_zero(w[k]);
    }
    static Mask low(int count){
        assert(0<=count && count<=N);
        Mask z;int h=count>>6;
        for(int k=0;k<h;++k)z.w[k]=~U(0);
        if(count&63)z.w[h]=(U(1)<<(count&63))-1;
        z.active=(U(1)<<((count+63)>>6))-1;
        return z;
    }
    void range(int lo,int hi){ // inclusive
        if(lo>hi || hi<0 || lo>=N){*this={};return;}
        keep(low(std::min(N-1,hi)+1));without(low(std::max(0,lo)));
    }
};
struct DAG {
    int n;
    std::vector<Vec> after;
    std::vector<Mask> anc,desc;
    DAG(int n_,const Arcs& edges):n(n_),after(n),anc(n),desc(n){
        assert(1<=n && n<=500);
        for(auto [a,b]:edges){
            assert(0<=a && a<b && b<n);after[a].push_back(b);
        }
        for(int a=0;a<n;++a)for(int b:after[a]){anc[b].join(anc[a]);anc[b].set(a);}
        for(int a=n-1;a>=0;--a)for(int b:after[a]){desc[a].join(desc[b]);desc[a].set(b);}
    }
};
class Slots {
    const DAG& g;
    int n;
    Vec low,high;
    bool valid;
    bool propagate(Vec& l,Vec& r)const{
        for(int a=0;a<n;++a)for(int b:g.after[a])l[b]=std::max(l[b],l[a]+1);
        for(int a=n-1;a>=0;--a)for(int b:g.after[a])r[a]=std::min(r[a],r[b]-1);
        for(int a=0;a<n;++a)if(l[a]>r[a] || l[a]<0 || r[a]>=n)return false;
        return true;
    }
    Vec schedule(const Vec& l,const Vec& r)const{
        Mask used;Vec ans;ans.reserve(n);
        for(int t=0;t<n;++t) {
            int best=-1;
            for(int a=0;a<n;++a)if(!used.has(a) && l[a]<=t && (best<0 || r[a]<r[best]))best=a;
            if(best<0 || r[best]<t)return {};
            used.set(best);ans.push_back(best);
        }
        return ans;
    }
    // All orders of H share these starts before applying H's own slot/order tests.
    Mask external(const Mask& H,Mask f,Mask d,int q)const {
        f.without(H);d.without(H);
        if(f.intersects(d))return {};
        int m=n-q;
        std::array<int,501> release,head;
        std::array<int,500> chain,left;
        std::fill_n(release.begin(),n,-1);std::fill_n(head.begin(),n+1,-1);
        for(int a=0;a<n;++a)if(!H.has(a) && !d.has(a)){
            chain[a]=release[low[a]];release[low[a]]=a;
        }
        Mask open,used=H;int h=0;
        for(int t=0;t<m;++t){
            int z=release[t];
            while(z>=0) {
                int after=chain[z],key=f.has(z)?0:high[z]+1;
                chain[z]=head[key];head[key]=z;open.set(key);z=after;
            }
            if(!open.any())break;
            int k=open.first(),a=head[k];
            head[k]=chain[a];if(head[k]<0)open.drop(k);
            left[h++]=a;used.set(a);
        }
        Mask free=Mask::low(n+m),offer;
        int far=-1;
        auto insert=[&](int a){
            int job=f.has(a)?n:n-1-high[a];
            int pos=free.next(job);
            assert(pos<n+m);free.drop(pos);far=std::max(far,pos);
        };
        for(int a=0;a<n;++a)if(!used.has(a))insert(a);
        for(int u=h;u>=0;--u){
            if(far<m-u)offer.set(u);
            if(u)insert(left[u-1]);
        }
        return offer;
    }
public:
    Slots(const DAG& graph,Vec l,Vec r):g(graph),n(graph.n),low(std::move(l)),high(std::move(r)){
        assert(int(low.size())==n && int(high.size())==n);
        valid=propagate(low,high) && !schedule(low,high).empty();
    }
    Slots(DAG&&,Vec,Vec)=delete;
    bool possible()const{return valid;}
    const Vec& releases()const{return low;}
    const Vec& deadlines()const{return high;}
    int size()const{return n;}
    const DAG& graph()const{return g;}
    Mask starts(std::span<const int> tasks)const{
        int q=int(tasks.size());
        if(!valid || !q || q>n)return {};
        Mask H,f,d;int lo=0,hi=n-q;
        for(int j=0;j<q;++j) {
            int a=tasks[j];
            if(a<0 || a>=n || H.has(a) || H.intersects(g.desc[a]))return {};
            lo=std::max(lo,low[a]-j);hi=std::min(hi,high[a]-j);
            if(lo>hi)return {};
            H.set(a);f.join(g.anc[a]);d.join(g.desc[a]);
        }
        Mask z=external(H,f,d,q);z.range(lo,hi);return z;
    }
    std::pair<Mask,Mask> pair(int a,int b)const{
        if(!valid || a<0 || b<0 || a>=n || b>=n || a==b)return {};
        Mask H,f=g.anc[a],d=g.desc[a];
        H.set(a);H.set(b);f.join(g.anc[b]);d.join(g.desc[b]);
        Mask z=external(H,f,d,2);
        auto orient=[&](int x,int y){
            if(g.desc[y].has(x))return Mask{};
            Mask t=z;
            t.range(std::max(low[x],low[y]-1),std::min(high[x],high[y]-1));return t;
        };
        return {orient(a,b),orient(b,a)};
    }
    Vec witness(std::span<const int> tasks,int x)const{
        int q=int(tasks.size());
        if(!valid || !q || q>n || x<0 || x>n-q)return {};
        Mask H;Vec l=low,r=high;
        for(int j=0;j<q;++j){
            int a=tasks[j];
            if(a<0 || a>=n || H.has(a) || l[a]>x+j || r[a]<x+j)return {};
            H.set(a);l[a]=r[a]=x+j;
        }
        if(!propagate(l,r))return {};
        return schedule(l,r);
    }
    Slots pinned(int a,int b,int x)const{
        assert(valid && 0<=a && a<n && 0<=b && b<n && a!=b);
        assert(low[a]<=x && x<=high[a] && low[b]<=x+1 && x+1<=high[b]);
        Vec l=low,r=high;l[a]=r[a]=x;l[b]=r[b]=x+1;
        return Slots(g,std::move(l),std::move(r));
    }
};
}
#endif

