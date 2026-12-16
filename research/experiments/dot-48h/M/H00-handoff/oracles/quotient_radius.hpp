// W4: quotient-DAG filtering under arbitrary partial cut orders.
// Every surviving leaf is structurally valid. Hard budget checked only on leaves.
#ifndef M_QUOTIENT_RADIUS_HPP
#define M_QUOTIENT_RADIUS_HPP
#include "pivot_domain.hpp"
#include <bit>
namespace mquot {
using namespace mpivot;
struct Mask {
    std::array<U64,8> w{};
    void set(int k){w[k>>6]|=U64(1)<<(k&63);}
    bool has(int k)const{return (w[k>>6]>>(k&63))&1;}
    bool any()const{for(U64 t:w)if(t)return true;return false;}
    void add(const Mask& b){for(int k=0;k<8;++k)w[k]|=b.w[k];}
    void meet(const Mask& b){for(int k=0;k<8;++k)w[k]&=b.w[k];}
    int firstFrom(int x)const {
        int k=x>>6;U64 z=w[k]&(~U64(0)<<(x&63));
        while(!z && ++k<8)z=w[k];
        return k==8?512:k*64+std::countr_zero(z);
    }
    int lastBefore(int x)const {
        if(!x)return -1;
        int k=(x-1)>>6;U64 z=w[k]&(~U64(0)>>(63-((x-1)&63)));
        while(!z && --k>=0)z=w[k];
        return k<0?-1:k*64+63-std::countl_zero(z);
    }
};
struct Pair {int a,b;};
struct Split {
    int i=0,l=0,r=0,nl=0,nr=0;
    bool hole=false,head=false,tail=false;
    std::array<Pair,K> left{},right{};
};
struct Plan {
    int d=0;
    std::array<Split,K> step{};
    std::array<Row,K+2> lo{},hi{};
    // Does each block in [a,b) appear strictly later than each in [c,e),
    // where [a,b) is the earlier physical interval?
    bool reversed(int a,int b,int c,int e)const{return lo[a][b]>hi[c][e];}
    bool inverted(int a,int b,int c,int e)const {
        return a<c?reversed(a,b,c,e):reversed(c,e,a,b);
    }
    static int intervals(int mask,int q,Row& z) {
        int at=0;z[at++]=0;
        for(int i=1;i<q;++i)if(mask&(1<<(i-1)))z[at++]=i;
        z[at++]=q;return at;
    }
    int coverage(int mask,int q)const {
        Row z{};int h=intervals(mask,q,z),sum=0;
        for(int i=0;i+1<h;++i)for(int j=i+1;j+1<h;++j)
            if(reversed(z[i],z[i+1],z[j],z[j+1]))sum+=(z[i+1]-z[i])*(z[j+1]-z[j]);
        return sum;
    }
    void build(const Pattern& p,bool windows,bool optimize) {
        d=p.d;int q=p.q;
        for(int a=0;a<q;++a) {
            int l=q,h=-1;
            for(int b=a+1;b<=q;++b) {
                l=std::min(l,p.pos[b-1]);h=std::max(h,p.pos[b-1]);lo[a][b]=l;hi[a][b]=h;
            }
        }
        int full=(1<<d)-1;
        // Exact lexicographic choice of a structural proxy, not of actual runtime:
        // maximize uniformly certified inversion pairs at depth d-1, d-2, ...
        std::array<U64,1<<K> val{};std::array<int,1<<K> chosen{};
        std::array<U64,K+1> power{};power[0]=1;
        for(int i=1;i<=d;++i)power[i]=power[i-1]*(1+q*(q-1)/2);
        for(int s=1;s<=full;++s) {
            int nbits=std::popcount(unsigned(s));
            for(int i=1;i<q;++i)if(s&(1<<(i-1))){
                if(windows && s==full && !p.eligible(i))continue;
                U64 prior=val[s^(1<<(i-1))];
                if(!chosen[s] || prior>val[s])chosen[s]=i,val[s]=prior;
            }
            require(chosen[s]!=0,"no pivot choice");
            if(optimize && s!=full)val[s]+=power[nbits-1]*coverage(s,q);
        }
        for(int s=full;s;) {
            int i=chosen[s];s^=1<<(i-1);
            Split& a=step[std::popcount(unsigned(s))];a={};a.i=i;
            Row z{};int h=intervals(s,q,z);
            for(int k=0;k+1<h;++k)if(z[k]<i && i<z[k+1])a.l=z[k],a.r=z[k+1];
            const int l=a.l,r=a.r;
            a.hole=reversed(l,i,i,r);
            a.head=p.y[0]==i;a.tail=p.y[i]==q;
            for(int k=0;k+1<h;++k) {
                int u=z[k],v=z[k+1];
                if(u==l || inverted(l,r,u,v))continue;
                if(inverted(l,i,u,v))a.left[a.nl++]={u,v};
                if(inverted(i,r,u,v))a.right[a.nr++]={u,v};
            }
        }
    }
    static U64 choose(int n,int h) {
        if(h<0 || h>n)return 0;
        U64 z=1;
        for(int i=1;i<=h;++i)z=z*(n-i+1)/i;
        return z;
    }
    // Number of raw cut tuples before this partial assignment, if d<=4.
    // Used only at the node cap, not in the hot loop. All skipped tuples under
    // previous choices at each depth have already been covered by structural gates.
    U64 before(const Row& labels,int level)const {
        require(d<=4 && 0<=level && level<d,"bad rank depth");
        int mask=0;U64 total=0;
        for(int h=0;h<=level;++h) {
            const Split& act=step[h];
            Row groups{};int g=intervals(mask,d+1,groups);
            U64 other=1;
            for(int k=0;k+1<g;++k) {
                int x=groups[k],y=groups[k+1];
                if(x!=act.l)other*=choose(labels[y]-labels[x]-1,y-x-1);
            }
            int l=labels[act.l],r=labels[act.r];
            for(int s=l+1;s<labels[act.i];++s)
                total+=other*choose(s-l-1,act.i-act.l-1)*choose(r-s-1,act.r-act.i-1);
            mask|=1<<(act.i-1);
        }
        return total;
    }
};
struct Layer {
    int d=0;bool complete=false;
    U64 patterns=0,nodes=0,prefixes=0,empty=0,structural=0,legal=0,updates=0;
    U64 covered=0;bool counted=false;
    std::array<U64,K+1> depth{};
    Score best{};Vec order;
};
struct Limit{int level;};
class Solver {
    const Instance& g;
    const int n;
    Oracle a;
    bool windows=false,optimize,audit;
    std::vector<Mask> touch,holes,pref;
    Mask first,last;
    Row z{},champion{},layout{};
    U64 cap=0;
    int id(int l,int r)const{return l*n-l*(l-1)/2+(r-l-1);}
    void prepare(bool close,bool augment) {
        std::vector<Mask> pred(n),desc(n),any(n);
        for(int v=0;v<n;++v)if(g.l[v]!=0 || g.r[v]!=n-1)windows=true;
        for(auto [i,j]:g.dag)pred[j].set(i);
        if(augment && windows)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
            if(g.r[i]<=g.l[j])pred[j].set(i);
        for(int j=0;j<n;++j) {
            if(close)for(int i=0;i<j;++i)if(pred[j].has(i))pred[j].add(pred[i]);
            for(int i=0;i<j;++i)if(pred[j].has(i))desc[i].set(j);
        }
        for(int i=0;i<n;++i) {
            any[i]=pred[i];any[i].add(desc[i]);
            if(i && !pred[i].any() && !g.l[i])first.set(i);
            if(i+1<n && !desc[i].any() && g.r[i]==n-1)last.set(i+1);
            pref[i+1]=pref[i];pref[i+1].set(i);
        }
        for(int l=0;l<n;++l) {
            Mask united{},h{};
            for(int r=l+1;r<=n;++r) {
                united.add(any[r-1]);touch[id(l,r)]=united;
                if(r>l+1)h.set(r-1);
                int u=pred[r-1].firstFrom(l);
                if(u<n)h.meet(pref[u+1]);
                holes[id(l,r)]=h;
            }
        }
    }
    Mask gate(const Split& act)const {
        const int l=z[act.l],r=z[act.r];
        int from=l+act.i-act.l,to=r+act.i-act.r;
        for(int k=0;k<act.nl;++k){
            auto [a1,b1]=act.left[k];
            to=std::min(to,touch[id(z[a1],z[b1])].firstFrom(l));
        }
        for(int k=0;k<act.nr;++k){
            auto [a1,b1]=act.right[k];
            from=std::max(from,1+touch[id(z[a1],z[b1])].lastBefore(r));
        }
        Mask open{};
        if(from>to)return open;
        for(int k=0;k<8;++k)open.w[k]=pref[to+1].w[k]^pref[from].w[k];
        if(act.hole)open.meet(holes[id(l,r)]);
        if(act.head)open.meet(first);
        if(act.tail)open.meet(last);
        return open;
    }
    Vec reconstruct(const Pattern& p,const Row& labels,Score expected)const {
        Vec v=p.witness(labels);Score x{};
        int d=0;for(int i=1;i<n;++i)d+=v[i]!=v[i-1]+1;
        require(d==p.d && g.structural(v,x) && x.cost==expected.cost &&
            x.h==expected.h && x.risk==expected.risk,"quotient reconstruction");
        return v;
    }
    void leaf(const Pattern& p,int t,int s,const Remote& f,Layer& r) {
        Score x=a.combine(a.local(p,t,z,s),f,s);
        if(audit)reconstruct(p,z,x);
        ++r.structural;
        if(x.cost<=g.B) {
            ++r.legal;
            if(!r.updates || mscore::compare(x,r.best,g.B)>0) {
                ++r.updates;r.best=x;champion=z;layout=p.perm;
            }
        }
    }
    void visit(const Pattern& p,const Plan& plan,int level,Layer& r) {
        ++r.prefixes;
        const Split& act=plan.step[level];int t=act.i;
        Mask choices=gate(act);
        if(!choices.any()){++r.empty;return;}
        bool terminal=level+1==p.d;
        Remote f{};Domain interval{};
        if(terminal) {
            if(windows) {
                interval=a.domain(p,t,z);
                if(interval.lo>interval.hi){++r.empty;return;}
                for(int k=0;k<8;++k)choices.w[k]&=pref[interval.hi+1].w[k]^pref[interval.lo].w[k];
            }
            f=a.remote(p,t,z);
        }
        for(int k=0;k<8;++k) {
            U64 bits=choices.w[k];
            while(bits) {
                int s=64*k+std::countr_zero(bits);bits&=bits-1;
                if(terminal && windows && interval.filter && !interval.includes(s))continue;
                z[t]=s;
                if(cap && r.nodes>=cap)throw Limit{level};
                ++r.nodes;++r.depth[level+1];
                if(terminal)leaf(p,t,s,f,r);
                else visit(p,plan,level+1,r);
            }
        }
    }
public:
    explicit Solver(const Instance& g_,bool close=true,bool augment=true,bool optimize_=true,bool audit_=false)
        :g(g_),n(g.n),a(g),optimize(optimize_),audit(audit_),touch(n*(n+1)/2),holes(n*(n+1)/2),pref(n+1) {
        prepare(close,augment);
    }
    Solver(Instance&&,bool=true,bool=true,bool=true,bool=false)=delete;
    Layer solve(int d,U64 node_cap=0,bool fixed=false) {
        require(d>=0 && d<n && d<=K,"quotient radius outside range");
        Layer r{};r.d=d;cap=node_cap;
        r.counted=d<=4;
        if(!d){r.complete=true;r.best=g.anchor();r.order=g.identity();r.covered=r.structural=r.legal=1;return r;}
        Pattern p(d);Plan plan;z[0]=0;z[p.q]=n;
        const U64 per=r.counted?Plan::choose(n-1,d):0;
        try {
            do {
                if(!p.prepare())continue;
                if(p.perm[0]!=0 && (fixed || !first.any())){r.covered+=per;continue;}
                if(p.perm[d]!=d && (fixed || !last.any())){r.covered+=per;continue;}
                ++r.patterns;plan.build(p,windows,optimize);
                visit(p,plan,0,r);
                r.covered+=per;
            }while(p.next());
            r.complete=true;
        } catch(Limit stop){if(r.counted)r.covered+=plan.before(z,stop.level);}
          catch(mscore::Unresolved&){r.counted=false;}
        if(r.counted)require(r.covered>=r.structural,"coverage rank underflow");
        if(r.updates){p.perm=layout;r.order=reconstruct(p,champion,r.best);}
        return r;
    }
};
}
#endif
