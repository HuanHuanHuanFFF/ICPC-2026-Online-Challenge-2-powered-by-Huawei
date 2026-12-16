// M T2: batch DAG-only breakpoint distance brackets. Zero-based anchor.
// Guaranteed exact after capping at 5; n stands for +infinity in the raw bracket.
// Does not solve windows, budget or score. No source from other solvers.
#ifndef M_BATCH_DISTANCE_HPP
#define M_BATCH_DISTANCE_HPP
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
namespace mcut {
class Batch {
    using Word=std::uint64_t;
    using S=std::uint16_t;
    static constexpr int W=8;
    struct Bits {
        std::array<Word,W> w{};
        void set(int i){w[i>>6]|=Word(1)<<(i&63);}
        bool get(int i) const {return (w[i>>6]>>(i&63))&1;}
        bool any() const {Word x=0;for(auto v:w)x|=v;return x!=0;}
        Bits operator&(const Bits &b) const {Bits c;for(int i=0;i<W;++i)c.w[i]=w[i]&b.w[i];return c;}
        Bits operator^(const Bits &b) const {Bits c;for(int i=0;i<W;++i)c.w[i]=w[i]^b.w[i];return c;}
        void join(const Bits &b) {for(int i=0;i<W;++i)w[i]|=b.w[i];}
        int first() const {
            for(int i=0;i<W;++i)if(w[i])return i*64+std::countr_zero(w[i]);
            return W*64;
        }
        int last() const {
            for(int i=W-1;i>=0;--i)if(w[i])return i*64+63-std::countl_zero(w[i]);
            return -1;
        }
    };
    int n;
    std::vector<Bits> pref,an,de,from,to,holes;
    std::vector<S> first_ray;
    std::vector<int> arc;
    int id(int l,int r) const {return l*n-l*(l-1)/2+(r-l);}
    int cell(int i,int j) const {return i*(n+1)+j;}
    // Is there a real DAG arc [l,x] -> (y,r] ?
    bool crosses(int l,int x,int y,int r) const {
        const int *last=arc.data()+cell(x+1,0), *prev=arc.data()+cell(l,0);
        return last[r+1]-last[y+1] != prev[r+1]-prev[y+1];
    }
    // Half-open mask [l,r).
    Bits range(int l,int r) const {return pref[l]^pref[r];}
    // Is some boundary in [p,q] not crossed by ANY DAG arc internal to [l,r]?
    bool gap(int l,int r,int p,int q) const {
        return p<=q && (holes[id(l,r)] & range(p,q+1)).any();
    }
    static int alternations(const Bits& A,const Bits& B) {
        // Carry of A+~B propagates the previous forced color over uncolored jobs.
        Word c=Word(A.first()<B.first()); int z=0;
        for(int i=0;i<W;++i) {
            Word a=A.w[i],b=B.w[i];
            Word in=(a+(~b)+c)^a^(~b);
            z+=std::popcount((a&~in)|(b&in));
            c=(a|(~b&in))>>63;
        }
        return z;
    }
    int changes(const Bits& A,int l,int r) const {
        int z=0; const Bits use=range(l,r);
        for(int i=0;i<W;++i) {
            Word a=A.w[i], b=(i==W-1 ? 0:A.w[i+1]);
            z+=std::popcount(use.w[i] & (a^((a>>1)|(b<<63))));
        }
        return z;
    }
    bool back_three(int l,int r) const {
        // Try first B-run [l,x]; s is its earliest later forced B.
        // The largest legal end of the contiguous B-run beginning at s is y.
        for(int x=l;x<r;++x) {
            int s=first_ray[id(l,x)];
            if(s>r) return true;
            if(s==r) break; // a direct obligation to r survives all longer prefixes
            int y=holes[id(s,r)].last();
            if(y>=s && !crosses(l,x,y,r)) return true;
        }
        return false;
    }
    // With disjoint required A (ideal) and B (filter), minimum alternations
    // through 2, otherwise return a safe lower bound at least 3.
    int middle(const Bits& A,const Bits& B,int l,int r) const {
        if(!A.any() || !B.any()) return 0;
        int a=A.first(),b=B.first(),c=A.last(),d=B.last();
        if(c<b || (d<a && gap(l,r,d,a-1)))return 1;
        // A-B-A: all B in a single interval starting at b.
        int right=(A&range(b,r+1)).first();
        if(right>r || gap(b,r,d,right-1))return 2;
        // B-A-B: all A in a single interval ending at c.
        int left=(B&pref[c+1]).last();
        if(left<l || gap(l,c,left,a-1))return 2;
        return std::max(3,alternations(A,B));
    }
public:
    struct Bounds {int lo,hi;};
    explicit Batch(int n_,const std::vector<std::pair<int,int>>& dag)
      :n(n_),pref(n+1),an(n),de(n),from(n),to(n),holes(n*(n+1)/2),
       first_ray(n*(n+1)/2),arc((n+1)*(n+1)) {
        assert(n>0 && n<=500);
        for(int i=0;i<n;++i) {pref[i+1]=pref[i]; pref[i+1].set(i);}
        std::vector<std::vector<int>> succ(n);
        for(auto [i,j]:dag) {
            assert(0<=i && i<j && j<n);
            succ[i].push_back(j);
            ++arc[cell(i+1,j+1)];
        }
        for(int i=0;i<n;++i) for(int j:succ[i]) {an[j].join(an[i]);an[j].set(i);}
        for(int i=n-1;i>=0;--i) for(int j:succ[i]) {de[i].join(de[j]);de[i].set(j);}
        for(int i=0;i<n;++i) {from[i]=de[i];if(i)from[i].join(from[i-1]);}
        for(int j=n-1;j>=0;--j) {to[j]=an[j];if(j+1<n)to[j].join(to[j+1]);}
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
            arc[cell(i,j)]+=arc[cell(i-1,j)]+arc[cell(i,j-1)]-arc[cell(i-1,j-1)];
        for(int l=0;l<n;++l) {
            Bits h, rays;
            for(int r=l;r<n;++r) {
                if(r>l)h.set(r-1);
                int s=(an[r]&range(l,r)).first();
                if(s<r)h=h&pref[s];
                holes[id(l,r)]=h;
                rays.join(de[r]);
                first_ray[id(l,r)]=S((rays&range(r+1,n)).first());
            }
        }
    }
    // Returns a lower and upper bound for the pure DAG distance, both n iff
    // impossible; the upper bound is NOT a witness under windows or budget.
    // Default cost O(8) words per pair except O(n) boundary pairs with O(n)
    // work; setting refine=true attempts all reverse three-switch tests.
    Bounds bounds(int i,int j,bool refine=false) const {
        assert(0<=i && i<n && 0<=j && j<n);
        if(i==j) return {n,n};
        if(j==i+1) return {0,0};
        if(j<i) {
            if(an[i].get(j))return {n,n};
            int base=(i+1<n)+(j>0);
            if(holes[id(j,i)].any())return {base+1,base+1};
            Bits A=an[i]&range(j,i+1),B=de[j]&range(j,i+1);
            A.set(i); B.set(j);
            int lo=std::max(3,alternations(A,B));
            int hi=std::min(changes(A,j,i),changes(B,j,i));
            if(lo==3 && hi>3 && (base<2 || refine)) {
                if(back_three(j,i))hi=3;
                else lo=5;
            }
            return {base+lo,base+hi};
        }
        const int l=i+1,r=j-1;
        const Bits m=range(l,r+1);
        int lo=n,hi=n;
        for(int costL=0;costL<=int(i>0);++costL)
        for(int costR=0;costR<=int(j+1<n);++costR) {
            int base=2+costL+costR;
            if(base>=hi) continue;
            Bits A=m&(costR?an[j]:to[j]);
            Bits B=m&(costL?de[i]:from[i]);
            if((A&B).any())continue;
            int z=middle(A,B,l,r);
            int upper=z<3?z:std::min(changes(A,l,r),changes(B,l,r));
            lo=std::min(lo,base+z);
            hi=std::min(hi,base+upper);
        }
        return {lo,hi};
    }
    int cap4(int i,int j) const {
        int z=bounds(i,j).lo;
        return z==n?5:std::min(z,5);
    }
};
} // namespace mcut
#endif
