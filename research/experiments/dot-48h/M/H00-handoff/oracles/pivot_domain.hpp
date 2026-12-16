// W2: pivot domain and exact objective split. No calls to W1 or E1.
#ifndef M_PIVOT_DOMAIN_HPP
#define M_PIVOT_DOMAIN_HPP
#include "instance.hpp"
#include <array>
namespace mpivot {
using namespace mcase;
using U64=std::uint64_t;
constexpr int K=8;
using Row=std::array<int,K+2>;
struct Pattern {
    int d=0,q=0;Row perm{},pos{},y{},inv{};
    std::array<Row,K+2> c{}; // antisymmetric signed prefix determinant coefficients
    explicit Pattern(int distance):d(distance),q(d+1) {
        require(1<=d && d<=K,"pivot pattern radius");
        for(int i=0;i<q;++i)perm[i]=i;
    }
    bool next(){return std::next_permutation(perm.begin(),perm.begin()+q);}
    bool prepare(){
        for(int i=0;i<q;++i) {
            if(i && perm[i]==perm[i-1]+1)return false;
            pos[perm[i]]=i;
            y[i?perm[i-1]+1:0]=perm[i];
        }
        y[perm[q-1]+1]=q;
        for(int i=0;i<=q;++i)inv[y[i]]=i;
        auto e=[&](int i,int j){return i<j && j<q && pos[i]>pos[j];};
        for(int a=1;a<q;++a)for(int b=a+1;b<=q;++b) {
            c[a][b]=e(a-1,b-1)-e(a-1,b)-e(a,b-1)+e(a,b);
            c[b][a]=-c[a][b];
        }
        return true;
    }
    bool descending() const {
        for(int i=1;i<q;++i)if(pos[i-1]<pos[i])return false;
        return true;
    }
    bool eligible(int t)const{return pos[t-1]<pos[t] || (t==1 && descending());}
    bool key(int t,int u)const {
        return inv[t]==u || y[t]==u || (u==2 && descending());
    }
    int separable(int t)const {
        for(int u=1;u<q;++u)if(u!=t && !key(t,u) && !c[t][u])return u;
        return 0;
    }
    int pivot()const {
        int last=0;
        for(int t=1;t<q;++t)if(eligible(t)){
            last=t;if(separable(t))return t;
        }
        require(last!=0,"no pivot");return last;
    }
    bool outer(int t,int u)const {
        if(t==u || c[t][u] || y[t]==u || y[u]==t)return false;
        if(pos[t-1]<pos[t])return true;
        if(u==t-1 || u==t+1)return false;
        int l=std::min(pos[u-1],pos[u]),h=std::max(pos[u-1],pos[u]);
        auto outside=[&](int v){return pos[v]<l || pos[v]>h;};
        return outside(t-1) && outside(t);
    }
    std::pair<int,int> chord_pair()const {
        int t=pivot(),u=separable(t);
        if(u)return {t,u};
        for(int i=1;i<q;++i)for(int j=i+1;j<q;++j)
            if(!c[i][j] && y[i]!=j && y[j]!=i) {
                if(outer(i,j))return {i,j};
                require(outer(j,i),"missing outer chord");return {j,i};
            }
        return {t,0};
    }
    Vec witness(const Row& z)const {
        Vec a;a.reserve(z[q]);
        for(int i=0;i<q;++i)for(int v=z[perm[i]];v<z[perm[i]+1];++v)a.push_back(v);
        return a;
    }
};
// Ordinary pivots have [lo,hi] as their physical domain. Descending pivots
// restrict this interval to the precomputed sorted table for z[2].
struct Domain {
    int lo=1,hi=0;
    const Vec* filter=nullptr;
    bool includes(int s)const {
        return lo<=s && s<=hi && (!filter || std::binary_search(filter->begin(),filter->end(),s));
    }
    int size()const {
        if(hi<lo)return 0;
        if(!filter)return hi-lo+1;
        return int(std::upper_bound(filter->begin(),filter->end(),hi)
                   -std::lower_bound(filter->begin(),filter->end(),lo));
    }
};
struct Local {int h=0,risk=0;};
struct Remote {Score x;I64 alpha=0,beta=0;};
class Oracle {
    const Instance& g;
    int n,m;
    Score root;
    Vec P,O,arc,low,high;
    std::vector<Vec> reversed;
    Vec gaps;
    int id(int i,int j)const{return i*m+j;}
    bool fits(int a,int b,int d)const {
        return low[id(a,b)]<=d && d<=high[id(a,b)];
    }
    bool clear(int a,int b,int c,int d)const {
        return arc[id(b,d)]-arc[id(a,d)]==arc[id(b,c)]-arc[id(a,c)];
    }
    template<class Test>
    static bool intersect(Domain& r,bool prefix,Test ok) {
        // A prefix condition holds up to a last success, a suffix from the first.
        int l=r.lo,h=r.hi;
        if(l>h || !ok(prefix?l:h))return false;
        if(ok(prefix?h:l))return true;
        while(h-l>1){
            int x=(l+h)/2;
            if(ok(x)==prefix)l=x;else h=x;
        }
        if(prefix)r.hi=l;else r.lo=h;
        return true;
    }
    template<class Amount>
    void edge(Amount& x,int a,int b,int sign=1)const{
        if(!a || b==n)return;
        int w=(a-1)*n+b;
        x.h+=sign*g.S[w];x.risk+=sign*g.R[w];
    }
public:
    explicit Oracle(const Instance& g_):g(g_),n(g.n),m(n+1),root(g.anchor()),P(m),O(m),
            arc(m*m),low(m*m),high(m*m),reversed(m),gaps(m) {
        for(auto [i,j]:g.dag)arc[id(i+1,j+1)]=1;
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
            arc[id(i,j)]+=arc[id(i-1,j)]+arc[id(i,j-1)]-arc[id(i-1,j-1)];
        for(int i=0;i<n;++i) {
            P[i+1]=P[i]+g.p[i];O[i+1]=O[i]+g.O[i];
            int a=-n,b=n;
            for(int j=i;j<n;++j){
                a=std::max(a,g.l[j]-j);b=std::min(b,g.r[j]-j);
                low[id(i,j+1)]=a;high[id(i,j+1)]=b;
            }
        }
        for(int i=1;i<n;++i)gaps[i]=clear(0,i,i,n);
        for(int b=2;b<=n;++b)for(int s=1;s<b;++s)
            if(gaps[s] && fits(0,s,n-s) && fits(s,b,n-b-s))reversed[b].push_back(s);
    }
    Oracle(Instance&&)=delete;
    const Vec& table(int second)const{return reversed[second];}
    // W3: when a reversed pivot is exterior to a noninterlaced free chord,
    // its own two blocks' offsets do not vary with the other free coordinate.
    Vec prefilter(const Pattern& p,int t,int u,Row z)const {
        require(p.outer(t,u) && p.pos[t-1]>p.pos[t],"invalid reversed filter");
        int a=z[t-1],b=z[t+1];z[t]=z[u]=0;
        int start=0,dl=0,dr=0;
        for(int i=0;i<p.q;++i){
            int j=p.perm[i];
            if(j==t-1)dl=start-a;
            if(j==t)dr=start;
            start+=z[j+1]-z[j];
        }
        Vec keep;
        for(int s=a+1;s<b;++s)if(fits(a,s,dl-s) && fits(s,b,dr-s) && clear(a,s,s,b))
            keep.push_back(s);
        return keep;
    }
    Domain domain(const Pattern& p,int t,const Row& z,const Vec* filter=nullptr)const {
        require(p.eligible(t) || filter,"ineligible pivot");
        if(p.descending() && !filter) {
            for(int i=2;i<p.q;++i)
                if(!gaps[z[i]] || !fits(z[i],z[i+1],n-z[i]-z[i+1]))return {};
            return {1,z[2]-1,&reversed[z[2]]};
        }
        int L=t-1,R=t,a=z[t-1],b=z[t+1];
        Domain r{a+1,b-1,filter};if(r.lo>r.hi)return {};
        // Evaluate starts at s=a (empty left block), and the derivative in s.
        int start=0,deriv=0;
        for(int k=0;k<p.q;++k) {
            int v=p.perm[k];
            if(v==L) {
                int delta=start-a;
                if(!filter && !intersect(r,true,[&](int x){return fits(a,x,delta);}))return {};
                ++deriv;
            } else if(v==R) {
                int delta=start-a;
                if(!filter && !intersect(r,false,[&](int x){return fits(x,b,delta);}))return {};
                start+=b-a;--deriv;
            } else {
                int delta=start-z[v],idx=id(z[v],z[v+1]);
                if(deriv>0) {
                    r.lo=std::max(r.lo,a+low[idx]-delta);
                    r.hi=std::min(r.hi,a+high[idx]-delta);
                    if(r.lo>r.hi)return {};
                } else if(deriv<0) {
                    r.lo=std::max(r.lo,a+delta-high[idx]);
                    r.hi=std::min(r.hi,a+delta-low[idx]);
                    if(r.lo>r.hi)return {};
                } else if(!fits(z[v],z[v+1],delta))return {};
                start+=z[v+1]-z[v];
            }
        }
        for(int i=0;i<p.q;++i)for(int j=i+1;j<p.q;++j)if(p.pos[i]>p.pos[j]) {
            if(i==L && j==R){require(filter!=nullptr,"unfiltered inverted pair");continue;}
            if(i==L || i==R) {
                if(!intersect(r,i==L,[&](int x){
                    return clear(i==L?a:x,i==L?x:b,z[j],z[j+1]);}))return {};
            } else if(j==L || j==R) {
                if(!intersect(r,j==L,[&](int x){
                    return clear(z[i],z[i+1],j==L?a:x,j==L?x:b);}))return {};
            } else if(!clear(z[i],z[i+1],z[j],z[j+1]))return {};
        }
        return r;
    }
    Local local(const Pattern& p,int t,const Row& z,int s)const {
        Local x;
        edge(x,s,s,-1);edge(x,z[p.inv[t]],s);edge(x,s,z[p.y[t]]);
        return x;
    }
    Remote remote(const Pattern& p,int t,const Row& z)const {
        Remote f{root};
        for(int i=1;i<p.q;++i)if(i!=t)edge(f.x,z[i],z[i],-1);
        for(int i=0;i<=p.q;++i)if(i!=t && p.y[i]!=t)edge(f.x,z[i],z[p.y[i]]);
        for(int i=1;i<=p.q;++i)if(i!=t) {
            f.alpha+=I64(p.c[t][i])*P[z[i]];f.beta-=I64(p.c[t][i])*O[z[i]];
            for(int j=i+1;j<=p.q;++j)if(j!=t && p.c[i][j])
                f.x.cost-=p.c[i][j]*(I64(O[z[i]])*P[z[j]]-I64(P[z[i]])*O[z[j]]);
        }
        return f;
    }
    Score combine(const Local& y,const Remote& f,int s)const {
        return {f.x.cost-f.alpha*O[s]-f.beta*P[s],f.x.h+y.h,f.x.risk+y.risk};
    }
    I64 reduction(const Remote& f,int s)const {
        return f.alpha*O[s]+f.beta*P[s];
    }
};
}
#endif
