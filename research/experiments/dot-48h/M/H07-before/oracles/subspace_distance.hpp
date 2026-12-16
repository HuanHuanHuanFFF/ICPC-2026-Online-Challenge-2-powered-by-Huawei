// T4. Simultaneous certified DAG-only single-seam bounds, anchor indices 0..n-1.
// Random-looking coefficients are just proposals. Any field-valid code is safe.
// A saturated rank is a lower bound, never evidence of an impossible shortcut.
#ifndef M_SUBSPACE_DISTANCE_HPP
#define M_SUBSPACE_DISTANCE_HPP
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
namespace mspace {
template<int K,int P=251>
struct Space {
    static_assert(1<=K && K<=32);
    static_assert(P==251 || P==2 || P==65521); // primes below 2^16
    using U=std::uint32_t;
    using Row=std::array<U,K>;
    static constexpr int forever=1000000;
    std::array<Row,K> b{};
    std::array<int,K> stamp{};
    int rank=0;
    static Row unit(int h) {Row a{};a[h]=1;return a;}
    static U inverse(U x){
        U z=1;
        for(int e=P-2;e;e>>=1,x=(x*x)%P)if(e&1)z=(z*x)%P;
        return z;
    }
    static void subtract(Row& a,const Row& z,int h){
        const U c=P-a[h];
        for(int j=h;j<K;++j)a[j]=(a[j]+c*z[j])%P;
    }
    static Space full(){
        Space z;z.rank=K;z.stamp.fill(forever);
        for(int h=0;h<K;++h)z.b[h][h]=1;
        return z;
    }
    void add(Row a,int until=forever) {
        assert(until>0);
        for(int h=0;h<K;++h)if(a[h]){
            if(stamp[h]<until) {
                if(a[h]!=1) {
                    U f=inverse(a[h]);
                    for(int j=h;j<K;++j)a[j]=(f*a[j])%P;
                }
                std::swap(a,b[h]);std::swap(until,stamp[h]);
                if(!until){++rank;return;}
            }
            subtract(a,b[h],h);
        }
    }
    void absorb(const Space& z) {
        if(rank==K || !z.rank)return;
        if(z.rank==K){*this=full();return;}
        for(int h=0;h<K && rank<K;++h)if(z.stamp[h])add(z.b[h]);
    }
    // Used only for the sliding right helper.
    void enter(const Space& z,int until) {
        if(until>0)for(int h=0;h<K;++h)if(z.stamp[h])add(z.b[h],until);
    }
    bool contains(Row v)const{
        for(int h=0;h<K;++h)if(v[h]){
            if(!stamp[h])return false;
            subtract(v,b[h],h);
        }
        return true;
    }
    bool contains(const Space& z)const{
        if(rank<z.rank)return false;
        if(rank==K || !z.rank)return true;
        for(int h=0;h<K;++h)if(z.stamp[h] && !contains(z.b[h]))return false;
        return true;
    }
    Row message(U& state,bool zeros,int threshold=0)const{
        Row a{};if(zeros)return a;
        int first=-1;bool emitted=false;
        for(int h=0;h<K;++h)if(stamp[h]>threshold){
            if(first<0)first=h;
            state^=state<<13;state^=state>>17;state^=state<<5;
            U c=state%P;
            if(!c)continue;
            emitted=true;
            for(int j=h;j<K;++j)a[j]=(a[j]+c*b[h][j])%P;
        }
        if(!emitted && first>=0)return b[first];
        return a;
    }
};
struct Bounds {
    int lo,hi;
    bool saturated; // finiteness checked independently
};
template<int K,int P=251>
class Table {
    using S=Space<K,P>;
    using Row=typename S::Row;
    using U=typename S::U;
    int n;
    U state;
    bool zeros,upper,audit;
    std::vector<std::vector<int>> pred;
    std::vector<int> first,last;
    std::vector<S> v;
    std::vector<char> reached;
    int back_cost(int l,int r,const S& sink)const{
        int total=0;bool old=false;
        for(int x=l+1;x<=r;++x){
            bool a=sink.contains(v[x]);
            total+=!old&&a;old=a;
        }
        assert(old && total>0);
        return total;
    }
    int ahead_cost(int i,int j,const S& sink)const{
        bool L=false,R=false,old=false;int total=0;
        for(int x=i+1;x<j;++x){
            bool a=sink.contains(v[x]);
            L|=a && first[x]<i;R|=!a && last[x]>j;
            if(!old && a)total+=x==i+1 ? 1:2;
            old=a;
        }
        return total+!old+L+R;
    }
    template<class Output>
    void reverse(int j,Output& out){
        v[j]=S::full();reached[j]=1;
        for(int i=j+1;i<n;++i){
            S z{};bool hit=false;
            for(int x:pred[i])if(x>=j){
                hit|=reached[x];z.absorb(v[x]);
            }
            z.add(v[i-1].message(state,zeros));
            v[i]=z;reached[i]=hit;
            if(hit){out(i,j,Bounds{n,n,false});continue;}
            int base=(j>0)+(i+1<n)-1;
            int lo=base+2*std::max(1,z.rank);
            int hi=(upper && z.rank<K)?base+2*back_cost(j,i,z):n-1;
            assert(lo>=1 && lo<=hi && hi<n);
            out(i,j,Bounds{lo,hi,z.rank==K});
        }
    }
    template<class Output>
    void forward(int i,Output& out){
        S active{};
        Row L=zeros?Row{}:S::unit(0),one=zeros?Row{}:S::unit(K==1?0:1),two{};
        for(int j=i+1;j<n;++j){
            if(j==i+1)out(i,j,Bounds{0,0,false});
            S h{};bool hit=false,direct=false;
            for(int x:pred[j]){
                if(x==i)direct=true;
                else if(x>i){hit|=reached[x];h.absorb(v[x]);}
            }
            if(j>i+1){
                if(hit)out(i,j,Bounds{n,n,false});
                else {
                    S z=h;z.add(one);z.add(active.message(state,zeros,j));
                    if(audit){
                        S raw{},test{};
                        for(int x=i+1;x<j;++x)if(last[x]>j)raw.absorb(v[x]);
                        for(int k=0;k<K;++k)if(active.stamp[k]>j)test.add(active.b[k]);
                        assert(test.contains(raw)&&raw.contains(test));
                    }
                    int lo=1+std::max(1,z.rank);
                    int hi=(upper && z.rank<K)?1+ahead_cost(i,j,z):n-1;
                    assert(lo>=2 && lo<=hi && hi<n);
                    out(i,j,Bounds{lo,hi,z.rank==K});
                }
            }
            if(j+1==n)break;
            // Only now make j internal: restore i->j, L->j and the second
            // unit of j-1->j, suppressing the last if j==i+1.
            S here=direct?S::full():h;
            if(first[j]<i)here.add(L);
            here.add(one);if(j>i+1)here.add(two);
            v[j]=here;reached[j]=direct || hit;
            if(last[j]>j+1)active.enter(here,last[j]);
            one=here.message(state,zeros);
            two=here.message(state,zeros);
        }
    }
public:
    Table(int n_,const std::vector<std::pair<int,int>>& dag,
          U seed=0x21746549u,bool zeros_=false,bool upper_=true,bool audit_=false)
        :n(n_),state(seed),zeros(zeros_),upper(upper_),audit(audit_),pred(n),
        first(n,n),last(n,-1),v(n),reached(n) {
        assert(n>0 && n<=500);
        for(auto [a,b]:dag){
            assert(0<=a && a<b && b<n);
            pred[b].push_back(a);
            first[b]=std::min(first[b],a);last[a]=std::max(last[a],b);
        }
    }
    // Every ordered pair is visited once. lo==hi==n iff impossible.
    template<class Output>
    void enumerate(Output out){
        for(int t=0;t<n;++t){
            out(t,t,Bounds{n,n,false});
            reverse(t,out);forward(t,out);
        }
    }
};
}
#endif

