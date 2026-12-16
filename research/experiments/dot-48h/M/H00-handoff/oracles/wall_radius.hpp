// W1: exact original score up to four broken directed adjacencies.
// Parameter: longest run wholly incomparable to some anchor job, plus 1.
// No candidate truncation is silently treated as a certificate.
#ifndef M_WALL_RADIUS_HPP
#define M_WALL_RADIUS_HPP
#include "instance.hpp"
#include <array>
#include <bitset>
namespace mwall {
using namespace mcase;
using U64=std::uint64_t;
using Short=std::int16_t;
using Cuts=std::array<int,6>;
using Perm=std::array<int,5>;
struct Layer {
    int d=0;
    bool complete=false;
    U64 candidates=0,structural=0,legal=0,updates=0;
    U64 paired=0,paired_legal=0,rescued=0;
    Score best{};
    Vec order;
};
struct Result {
    std::array<Layer,5> layer{};
    int width=0;
    U64 terminal_left=0,terminal_right=0;
};
struct Limit{};
struct Arm {int a,s,b;Score score;};
// Store only O(1) data per incumbent update. Reconstruct once per layer unless
// audit=true. A zero q denotes the two terminal rotations.
struct Recipe {int q;Cuts z;Perm p;};

class Solver {
    const Instance& g;
    const int n,m;
    const Score root;
    bool audit,can_left=false,can_right=false;
    int w=1;
    Vec pp,oo,arc,reach,from;
    std::vector<Short> left,right,first;
    std::array<std::vector<Perm>,6> pats;
    std::vector<Arm> pre,suf;
    Recipe last{};
    U64 cap=0;
    int idx(int a,int b)const{return a*m+b;}
    void patterns() {
        for(int q=2;q<=5;++q) {
            Perm p{0,1,2,3,4};
            do {
                unsigned mask=0;bool ok=true;
                for(int r=0;r<q;++r) {
                    if(r && p[r]==p[r-1]+1)ok=false;
                    for(int s=0;s<r;++s)if(p[s]>p[r])mask|=(1u<<p[s])|(1u<<p[r]);
                }
                if(ok && mask+1==(1u<<q))pats[q].push_back(p);
            }while(std::next_permutation(p.begin(),p.begin()+q));
        }
        require(pats[2].size()==1 && pats[3].size()==1 && pats[4].size()==8 && pats[5].size()==35,
                "unexpected active patterns");
    }
    void prepare(bool window_arcs) {
        for(auto [u,v]:g.dag)arc[idx(u+1,v+1)]=1;
        if(window_arcs)for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)
            if(g.r[u]<=g.l[v])arc[idx(u+1,v+1)]=1;
        Vec in(n),out(n);
        std::vector<std::bitset<500>> anc(n);
        for(int v=0;v<n;++v) {
            int at=v;
            for(int u=v;u>=0;--u) {
                if(arc[idx(u+1,v+1)]) {
                    at=u;anc[v]|=anc[u];anc[v].set(u);++in[v];++out[u];
                }
                first[idx(u,v)]=Short(at);
            }
            pp[v+1]=pp[v]+g.p[v];oo[v+1]=oo[v]+g.O[v];
            int a=-n,b=n;
            for(int r=v;r<n;++r) {
                a=std::max(a,g.l[r]-r);b=std::min(b,g.r[r]-r);
                left[idx(v,r+1)]=Short(a);right[idx(v,r+1)]=Short(b);
            }
        }
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
            arc[idx(i,j)]+=arc[idx(i-1,j)]+arc[idx(i,j-1)]-arc[idx(i-1,j-1)];
        for(int v=0;v<n;++v) {
            if(v>0 && !in[v] && g.l[v]==0 && g.r[0]>0)can_left=true;
            if(v<n-1 && !out[v] && g.r[v]==n-1 && g.l[n-1]<n-1)can_right=true;
            int start=-1;
            for(int u=0;u<=n;++u) {
                bool free=u<n && u!=v && !anc[std::max(u,v)][std::min(u,v)];
                if(free && start<0)start=u;
                if(!free && start>=0) {
                    reach[start]=std::max(reach[start],u);
                    w=std::max(w,u-start+1);start=-1;
                }
            }
        }
        for(int a=0;a<=n;++a) {
            reach[a]=std::max(reach[a],a);
            if(a)reach[a]=std::max(reach[a],reach[a-1]);
        }
        int a=0;
        for(int b=1;b<=n;++b) {while(reach[a]<b)++a;from[b]=a;}
        patterns();
    }
    bool bad(int a,int b,int c,int d)const {
        return arc[idx(b,d)]-arc[idx(a,d)]!=arc[idx(b,c)]-arc[idx(a,c)];
    }
    I64 det(int a,int b,int c,int d) const {
        return I64(oo[b]-oo[a])*(pp[d]-pp[c])-I64(oo[d]-oo[c])*(pp[b]-pp[a]);
    }
    void tick(Layer& h)const {
        if(cap && h.candidates>=cap)throw Limit{};
        ++h.candidates;
    }
    void change(Score& x,int i,int j,int sign)const {
        if(i<0 || j==n)return;
        x.h+=sign*g.S[i*n+j]; x.risk+=sign*g.R[i*n+j];
    }
    Vec reconstruct(int d,Score x,const Recipe& e)const {
        Vec v=g.identity();
        const Cuts& z=e.z;
        if(e.q==0) {
            std::rotate(v.begin(),v.begin()+z[0],v.begin()+z[1]);
            std::rotate(v.begin()+z[2],v.begin()+z[3],v.end());
        } else {
            int at=z[0];
            for(int r=0;r<e.q;++r)for(int u=z[e.p[r]];u<z[e.p[r]+1];++u)v[at++]=u;
        }
        Score y{};bool ok=g.structural(v,y);
        int distance=0;for(int i=1;i<n;++i)distance+=v[i]!=v[i-1]+1;
        require(ok && distance==d && y.cost==x.cost && y.h==x.h && y.risk==x.risk,
                "episode reconstruction mismatch");
        return v;
    }
    void offer(Layer& h,Score x,const Recipe& e) {
        ++h.structural;
        bool legal=x.cost<=g.B;
        require(x.cost>0 && x.h>=0 && x.h<=g.upperH() && x.risk>=0 && x.risk<=1000*(n-1),"bad episode delta");
        if(legal) {
            ++h.legal;
            if(!h.updates || mscore::compare(x,h.best,g.B)>0){h.best=x;last=e;++h.updates;}
        }
        if(audit)reconstruct(h.d,x,e);
    }
    void single(Layer& h,int q,const Cuts& z,const Perm& p) {
        tick(h);
        int next=z[0];
        for(int t=0;t<q;++t) {
            int v=p[t],a=z[v],b=z[v+1],k=idx(a,b),delta=next-a;
            if(delta<left[k] || delta>right[k])return;
            next+=b-a;
        }
        Score x=root;
        if(q==2)x.cost-=det(z[0],z[1],z[1],z[2]);
        else if(q==3)x.cost-=det(z[0],z[2],z[1],z[3]);
        else for(int r=0;r<q;++r)for(int s=0;s<r;++s)if(p[s]>p[r]) {
            int u=p[r],v=p[s];
            if(bad(z[u],z[u+1],z[v],z[v+1]))return;
            x.cost-=det(z[u],z[u+1],z[v],z[v+1]);
        }
        for(int t=0;t<=q;++t)change(x,z[t]-1,z[t],-1);
        int prev=z[0]-1;
        for(int r=0;r<q;++r) {
            int v=p[r];change(x,prev,z[v],1);prev=z[v+1]-1;
        }
        change(x,prev,z[q],1);
        // Keep every terminal rotation for the d=4 join, even if over budget alone.
        if(q==2 && h.d==2) {
            Arm a{z[0],z[1],z[2],x};
            if(!z[0])pre.push_back(a);else suf.push_back(a);
        }
        offer(h,x,{q,z,p});
    }
    void shallow(Layer& h) {
        // q=2 or 3. All arms reverse; the internal cut positions must be holes.
        Vec holes;holes.reserve(n);
        Cuts z{};
        for(int a=0;a<n;++a) {
            if(a==0 && !can_left)continue;
            holes.clear();z[0]=a;
            for(int b=a+1;b<=n;++b) {
                if(b>a+1)holes.push_back(b-1);
                int u=first[idx(a,b-1)];
                while(!holes.empty() && holes.back()>u)holes.pop_back();
                if(b==n && !can_right)continue;
                int q=h.d-1+(a==0)+(b==n);
                if(q<2 || q>3 || int(holes.size())+1<q)continue;
                z[q]=b;
                for(int i=0;i<int(holes.size());++i) {
                    z[1]=holes[i];
                    if(q==2)single(h,q,z,pats[q][0]);
                    else for(int j=i+1;j<int(holes.size());++j) {
                        z[2]=holes[j];single(h,q,z,pats[q][0]);
                    }
                }
            }
        }
    }
    void forward(Layer& h,int q,Cuts& z,int t,bool both) {
        if(t>q){for(auto& p:pats[q])single(h,q,z,p);return;}
        int a=z[t-1]+1,b=std::min(reach[z[t-1]],n-(q-t)-int(!both));
        if(both && t==q)a=n;
        for(int x=a;x<=b;++x) {
            if(both) {
                int e=x;for(int s=t;s<q;++s)e=reach[e];
                if(e<n)continue;
            }
            z[t]=x;forward(h,q,z,t+1,both);
        }
    }
    void backward(Layer& h,int q,Cuts& z,int t) {
        if(t<0){for(auto& p:pats[q])single(h,q,z,p);return;}
        for(int x=std::max(from[z[t+1]],t+1);x<z[t+1];++x) {
            z[t]=x;backward(h,q,z,t-1);
        }
    }
    void deep(Layer& h) {
        if(h.d<3)return;
        int q=h.d+1;
        Cuts z{};
        if(can_left && can_right && n<=q*(w-1))forward(h,q,z,1,true);
        if(h.d==4) {
            z[0]=0;if(can_left)forward(h,4,z,1,false);
            z[4]=n;if(can_right)backward(h,4,z,3);
        }
    }
    void combine(Layer& h) {
        // suf was generated with monotonically increasing left boundary.
        for(auto& a:pre) {
            auto it=std::upper_bound(suf.begin(),suf.end(),a.b,[](int b,const Arm& x){return b<x.a;});
            for(;it!=suf.end();++it) {
                tick(h);++h.paired;
                const Arm& b=*it;
                Score x{a.score.cost+b.score.cost-root.cost,a.score.h+b.score.h-root.h,
                        a.score.risk+b.score.risk-root.risk};
                if(x.cost<=g.B) {
                    ++h.paired_legal;
                    h.rescued+=(a.score.cost>g.B || b.score.cost>g.B);
                }
                offer(h,x,{0,{a.s,a.b,b.a,b.s},{}});
            }
        }
    }
public:
    Solver(const Instance& x,bool window_arcs=false,bool audit_=false)
        :g(x),n(g.n),m(n+1),root(g.anchor()),audit(audit_),pp(m),oo(m),arc(m*m),
         reach(m),from(m),left(m*m),right(m*m),first(m*m) {
        prepare(window_arcs);
    }
    Solver(Instance&&,bool=false,bool=false)=delete;
    int width()const{return w;}
    int farthest(int a)const{return reach[a];}
    Result solve(int k=4,U64 cap_per_layer=0) {
        require(k>=0 && k<=4 && k<n,"wall radius outside range");
        pre.clear();suf.clear();cap=cap_per_layer;Result ans;ans.width=w;
        auto& z=ans.layer[0];z.complete=true;z.structural=z.legal=1;z.best=root;z.order=g.identity();
        for(int d=1;d<=k;++d) {
            auto& h=ans.layer[d];h.d=d;
            try {
                shallow(h);deep(h);if(d==4)combine(h);h.complete=true;
            }catch(Limit&){}catch(mscore::Unresolved&){}
            if(h.updates)h.order=reconstruct(d,h.best,last);
            if(!h.complete)break;
        }
        ans.terminal_left=pre.size();ans.terminal_right=suf.size();
        return ans;
    }
};
}
#endif
