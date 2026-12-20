// Independent proof on [0,2] x [0,1] using ordinary derivatives of F.
// No divided differences, no evaluation at a presumed price vector.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>

#ifdef NDEBUG
#error Assertions are required.
#endif

using Z = std::int64_t;
using Wide = __int128_t;
constexpr Z S = Z(1) << 42;
constexpr Z LIMIT = Z(1) << 60;
constexpr int N = 6;
constexpr int COUNT = (N+1)*(N+2)/2;
constexpr int id(int i, int j) { return (i+j)*(i+j+1)/2+i; }

static Z below(Wide x, Wide y) {
    assert(y>0);
    const Wide z=x>=0 ? x/y : -((-x+y-1)/y);
    assert(-LIMIT<=z && z<=LIMIT);
    return Z(z);
}

struct Interval {
    Z a,b;
    Interval(int x=0):a(Z(x)*S),b(a) { assert(-LIMIT<=a && b<=LIMIT); }
    Interval(Z x,Z y):a(x),b(y) { assert(-LIMIT<=a && a<=b && b<=LIMIT); }
    bool zero() const { return a==0 && b==0; }
    friend Interval operator+(Interval x, Interval y) { return {x.a+y.a,x.b+y.b}; }
    friend Interval operator-(Interval x, Interval y) { return {x.a-y.b,x.b-y.a}; }
    friend Interval operator-(Interval x) { return {-x.b,-x.a}; }
    friend Interval operator*(Interval x, Interval y) {
        const Wide p=Wide(x.a)*y.a, q=Wide(x.b)*y.a;
        const Wide r=Wide(x.a)*y.b, s=Wide(x.b)*y.b;
        return {below(std::min({p,q,r,s}),S),-below(-std::max({p,q,r,s}),S)};
    }
    friend Interval operator/(Interval x, int k) {
        return {below(x.a,k),-below(-Wide(x.b),k)};
    }
    friend Interval operator/(Interval x, Interval y) {
        assert(y.a>0);
        const Wide l=Wide(x.a)*S,h=Wide(x.b)*S;
        const Z a=std::min(below(l,y.a),below(l,y.b));
        const Z b=-std::min(below(-h,y.a),below(-h,y.b));
        return {a,b};
    }
};
using I=Interval;
static I point(Z x){ return I(x,x); }
static I centre(I x){ return point((x.a+x.b)/2); }
static I error(I x){ const Z z=(x.b-x.a+1)/2; return {-z,z}; }

// B2^(k)(x)/k! = sum x^n / [n! k! (n+k+1)(n+k+2)].
static I coeff(I x,int k) {
    assert(0<=x.a && x.b<=2*S && 0<=k && k<=N);
    I sum;
    int factorial=1;
    for (int i=1;i<=k;++i) factorial*=i;
    for (int j=21;j>=0;--j)
        sum=I(1)/((j+k+1)*(j+k+2))+(sum*x)/(j+1);
    return sum/factorial+I(0,1);
}

// Enclose a scalar root. If a sign is obscured, use the derivative > 1/2.
static I root(I t,I d) {
    const I B=coeff(t,0), v=I(1)/(1+t*B), a=v*B;
    Z lo=0,hi=a.b;
    assert((1+d-2*t*d*point(hi)).a>S/2);
    while (hi-lo>1) {
        const Z mid=(lo+hi)/2;
        const I z=point(mid), h=a+d*(1-z);
        const I val=(1+d)*z-a-t*d*z*z*(1-v*coeff(t*z,0)/h);
        if (val.a>0) hi=mid;
        else if (val.b<0) lo=mid;
        else {
            const Z rad=2*std::max(val.b,-val.a);
            return {std::max(lo,mid-rad),std::min(hi,mid+rad)};
        }
    }
    return {lo,hi};
}

// Coefficients of u^i v^j store partial_i,j / (i! j!) at each base point.
static int degree=N;
struct Jet {
    std::array<I,COUNT> q{};
    Jet(int k=0) { q[0]=I(k); }
    Jet(I x) { q[0]=x; }
    I& at(int i,int j){ return q[id(i,j)]; }
    I at(int i,int j) const { return q[id(i,j)]; }
    friend Jet operator+(Jet x,const Jet& y) {
        for(int k=0;k<=id(degree,0);++k) x.q[k]=x.q[k]+y.q[k];
        return x;
    }
    friend Jet operator-(Jet x,const Jet& y) {
        for(int k=0;k<=id(degree,0);++k) x.q[k]=x.q[k]-y.q[k];
        return x;
    }
    friend Jet operator*(const Jet& x,const Jet& y) {
        Jet z;
        for(int m=0;m<=degree;++m) for(int i=0;i<=m;++i) {
            const I p=x.at(i,m-i);
            if(p.zero()) continue;
            for(int n=0;n<=degree-m;++n) for(int j=0;j<=n;++j) {
                const I r=y.at(j,n-j);
                if(!r.zero()) {
                    I& w=z.at(i+j,m+n-i-j);
                    w=w+p*r;
                }
            }
        }
        return z;
    }
    friend Jet inv(const Jet& x) {
        Jet z(I(1)/x.q[0]);
        for(int m=1;m<=degree;++m) for(int i=0;i<=m;++i) {
            const int j=m-i;
            I s;
            for(int h=0;h<=i;++h) for(int k=0;k<=j;++k) {
                if(h+k>0 && !x.at(h,k).zero()) s=s+x.at(h,k)*z.at(i-h,j-k);
            }
            z.at(i,j)=-s/x.q[0];
        }
        return z;
    }
};
using J=Jet;
using Row=std::array<I,N+1>;
static Row series(I x) {
    Row b;
    for(int k=0;k<=N;++k) b[k]=coeff(x,k);
    return b;
}
static J apply_series(J x,const Row& b) {
    x.q[0]=I();
    J z(b[degree]);
    for(int k=degree-1;k>=0;--k) z=z*x+J(b[k]);
    return z;
}

struct Pair { J f,g; };
static Pair evaluate(I T,I D) {
    const I lo=root(point(T.b),point(D.b)),hi=root(point(T.a),point(D.a));
    J t(T),d(D),z(I(lo.a,hi.b)),b2;
    t.at(1,0)=I(1); d.at(0,1)=I(1);
    for(int i=0;i<=N;++i) b2.at(i,0)=coeff(T,i);
    const J v=inv(1+t*b2), a=v*b2;
    const I z0=z.q[0], v0=v.q[0], h0=a.q[0]+D*(1-z0);
    const Row bx=series(T*z0);
    const I l=v0*bx[0];
    const I fz=h0*(1+D)-2*T*D*z0*(h0-l)+T*D*z0*z0*(v0*T*bx[1]+D*l/h0);
    assert(fz.a>0);
    // z solves h*((1+d)z-a) = td z^2 (h-v*B2(tz)).
    for(degree=1;degree<=N;++degree) {
        const J h=a+d*(1-z), lz=v*apply_series(t*z,bx);
        const J f=h*((1+d)*z-a)-t*d*z*z*(h-lz);
        for(int i=0;i<=degree;++i) z.at(i,degree-i)=-f.at(i,degree-i)/fz;
    }
    degree=N;
    const J k0=a*(1-v*apply_series(t*a,series(T*a.q[0])));
    const J C=(1-a)*(inv(k0)-t);
    const J c=a-d*z,h=c+d;
    const J k=z-z*z*v*apply_series(t*z,bx)*inv(h),theta=1-t*k;
    const J P=1-t*d*z,Q=P+t*d;
    // Unexpanded derivatives of the two contact equations, before (3).
    const J g=c*Q+d*(v+t*c*theta);
    const J det=d*(v*c+P*d*theta)+c*g;
    const J i=(1-z)*g+d*theta*h;
    const J j=c*(d+P*z)+d*(z*v-(1-t*z)*c*theta);
    const J u=P*theta*(1-z);
    const J den=t*a*(1-h);
    const J B=C*(1-a)-den;
    const J F=B*((t*h*k+u)*det-C*P*i*h*k)
        +den*Q*z*k*(t*det-C*P*i)-a*(1-h)*C*Q*j*u;
    const J denominator=(B*(t*h*k+u)+den*t*Q*z*k)*det;
    return {F,8*F-t*d*denominator};
}

static int choose(int n,int k) {
    int z=1;
    for(int i=1;i<=k;++i) z=z*(n-i+1)/i;
    return z;
}
static I taylor(const J& base,const J& box,I x,I y,int i,int j) {
    I val,px(1);
    const int n=N-i-j;
    for(int h=0;h<=n;++h) {
        I py(1);
        for(int k=0;k<=n-h;++k) {
            const J& row=h+k==n?box:base;
            val=val+row.at(i+h,j+k)*px*py*(choose(i+h,i)*choose(j+k,j));
            py=py*y;
        }
        px=px*x;
    }
    return val;
}

static int accepted=0,deepest=0,visits=0;
static Z ttd=-LIMIT,tdd=LIMIT,dd=LIMIT;
static Z gtdd=LIMIT,gdd=LIMIT,gttd0=LIMIT,gtd0=LIMIT;
static void prove(I t,I d,int depth) {
    if(depth>=10) {
        ++visits;
        const Pair base=evaluate(centre(t),centre(d)),box=evaluate(t,d);
        const I r=taylor(base.f,box.f,error(t),error(d),2,1);
        const I s=taylor(base.f,box.f,error(t),error(d),t.b<=S,2);
        const I w=taylor(base.g,box.g,error(t),error(d),t.b<=S,2);
        const I y=d.a==0 ? taylor(base.g,box.g,error(t),-centre(d),t.b<=S?2:1,1) : I(1);
        if(r.b<0 && s.a>0 && w.a>0 && y.a>0) {
            ++accepted;
            deepest=std::max(deepest,depth);
            ttd=std::max(ttd,r.b);
            if(t.b<=S) {
                tdd=std::min(tdd,s.a);
                gtdd=std::min(gtdd,w.a);
                if(d.a==0) gttd0=std::min(gttd0,y.a);
            } else {
                assert(t.a>=S);
                dd=std::min(dd,s.a);
                gdd=std::min(gdd,w.a);
                if(d.a==0) gtd0=std::min(gtd0,y.a);
            }
            return;
        }
    }
    assert(depth<20);
    if(depth%2==0) {
        const Z m=(t.a+t.b)/2;
        prove(I(t.a,m),d,depth+1); prove(I(m,t.b),d,depth+1);
    } else {
        const Z m=(d.a+d.b)/2;
        prove(t,I(d.a,m),depth+1); prove(t,I(m,d.b),depth+1);
    }
}

int main() {
    Wide f=1;
    for(int k=1;k<=22;++k) f*=k;
    assert(Wide(S)*2*(Wide(1)<<22)<f);
    prove(I(0,2*S),I(0,S),0);
    const I minval=evaluate(I(2),I(0)).f.at(0,1)/2;
    const I maxval=evaluate(I(0),I(1)).f.at(1,0);
    const J corner=evaluate(I(2),I(1)).f;
    assert(Wide(200)*minval.a>S);
    assert(corner.at(1,1).b<0 && corner.at(1,2).b<0);
    std::cout<<"grid "<<S<<"\nleaves "<<accepted<<" visits "<<visits<<" depth "<<deepest
             <<"\nupper F_ttd/2 "<<ttd<<"\nlower F_tdd/2 "<<tdd
             <<"\nlower F_dd/2 "<<dd
             <<"\nlower G_tdd/2 "<<gtdd<<"\nlower G_dd/2 "<<gdd
             <<"\nlower G_ttd(t,0)/2 "<<gttd0<<"\nlower G_td(t,0) "<<gtd0
             <<"\nminimum "<<minval.a<<" "<<minval.b
             <<"\nmaximum "<<maxval.a<<" "<<maxval.b
             <<"\nF_td(2,1) "<<corner.at(1,1).a<<" "<<corner.at(1,1).b
             <<"\nF_tdd(2,1)/2 "<<corner.at(1,2).a<<" "<<corner.at(1,2).b<<"\n";
}
