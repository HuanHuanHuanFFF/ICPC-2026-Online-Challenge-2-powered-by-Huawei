// Compare ORIGINAL raw scores on a single instance, using integer operations.
// Not a floating-point scorer. Assumes feasible inputs in the official bounds.
#ifndef M_SCORE_ORDER_HPP
#define M_SCORE_ORDER_HPP
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace mscore {
using I64=std::int64_t;
using U64=std::uint64_t;
using I128=__int128_t;
using U128=__uint128_t;
struct Score {
    I64 cost;
    int h;       // 1000 * (Q+G)
    int risk;    // 1000 * E
};
struct Stats { U64 calls=0, series=0, big=0; int depth=0; };
struct Unresolved {};
// Tiny unsigned multi-limb helper, used only after tight cheap tests fail.
class Nat {
    std::vector<U64> v;
    void trim(){while(v.size()>1 && !v.back())v.pop_back();}
public:
    explicit Nat(U128 a):v{U64(a),U64(a>>64)}{trim();}
    void mul(U64 b) {
        U128 t=0;
        for(U64& z:v){t+=U128(z)*b;z=U64(t);t>>=64;}
        if(t)v.push_back(U64(t));
        trim();
    }
    int compare(const Nat& w)const {
        if(v.size()!=w.v.size())return v.size()<w.v.size()?-1:1;
        for(std::size_t i=v.size();i-->0;)if(v[i]!=w.v[i])return v[i]<w.v[i]?-1:1;
        return 0;
    }
    void sub(const Nat& w) {
        assert(compare(w)>=0);
        U128 borrow=0;
        for(std::size_t i=0;i<v.size();++i) {
            U128 x=v[i],y=borrow+(i<w.v.size()?w.v[i]:0);
            v[i]=U64(x-y);borrow=x<y;
        }
        assert(!borrow);trim();
    }
};
// r=(N-D*S_1)*b >0, u=2*D*a, z=a/b, 0<z<1.
// Returns sign(log((1+z)/(1-z))-N/D).
inline int exact_tail(U64 a,U64 b,U128 r,U128 u,Stats *s) {
    Nat R(r),T(u); T.mul(a*a);
    for(U64 m=1;m<=2048;++m) {
        if(s && int(m)>s->depth)s->depth=int(m);
        Nat lim=R;
        lim.mul(2*m+1); lim.mul(b*b-a*a);
        if(lim.compare(T)>=0)return -1; // even the strict upper tail is too small
        R.mul(b*b);R.mul(2*m+1);
        if(R.compare(T)<=0)return 1;    // S_{m+1} already reaches target
        R.sub(T);T.mul(2*m+1);T.mul(a*a);
    }
    throw Unresolved{}; // fail closed, never turn a resource cap into equality
}
inline int compare(const Score& x,const Score& y,I64 B,Stats *s=nullptr) {
    assert(0<B && B<=1000000000000000LL && x.cost>0 && x.cost<=B && y.cost>0 && y.cost<=B);
    assert(0<=x.h && x.h<=99900000 && 0<=y.h && y.h<=99900000);
    assert(0<=x.risk && x.risk<=499000 && 0<=y.risk && y.risk<=499000);
    if(x.h<y.h)return -compare(y,x,B,s);
    if(s)++s->calls;
    if(!x.h)return 0; // n=1,U=0 has one order only; otherwise both scores zero
    if(!y.h)return 1;
    const I128 delta=I128(x.cost-y.cost)*500000+I128(x.risk-y.risk)*B;
    if(x.h==y.h)return (delta<0)-(delta>0);
    if(delta<=0 || x.h>=8*y.h)return 1; // ln(8)>2>delta/(500000*B)
    U64 a=U64(x.h-y.h),b=U64(x.h+y.h);
    U128 D=U128(B)*500000,N=U128(delta);
    if(U128(a)*D<=U128(y.h)*N)return -1; // strictly below tangent
    if(s)++s->series;
    U128 u=U128(2)*D*a;
    if(N*b<=u)return 1; // strictly above first odd term
    U128 r=N*b-u;
    U64 den=3*(b*b-a*a);
    if(r>=((u+den-1)/den)*(a*a))return -1;
    if(r<=(u/(3*b*b))*(a*a))return 1;
    if(s)++s->big;
    return exact_tail(a,b,r,u,s);
}
}
#endif
