// One outward-integer certificate for the full-quality contact derivative.
// All arguments are dimensionless. No input graph, prices, or search problem.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

#ifdef NDEBUG
#error The certificate requires assertions
#endif

using Z = std::int64_t;
using W = __int128_t;
#ifdef CROSS_CHECK
constexpr Z S = Z(1) << 38;
#else
constexpr Z S = Z(1) << 40;
#endif
constexpr Z LIMIT = 1000000 * S;

static Z down(W a, W b) {
    assert(b > 0);
    const W q = a / b - (a % b < 0);
    assert(-LIMIT <= q && q <= LIMIT);
    return static_cast<Z>(q);
}

struct I {
    Z l, h;
    I(int x = 0) : l(Z(x) * S), h(l) {
        assert(-LIMIT <= l && h <= LIMIT);
    }
    I(Z l, Z h) : l(l), h(h) {
        assert(-LIMIT <= l && l <= h && h <= LIMIT);
    }
    friend I operator+(I a, I b) { return {a.l+b.l, a.h+b.h}; }
    friend I operator-(I a, I b) { return {a.l-b.h, a.h-b.l}; }
    friend I operator-(I a) { return {-a.h, -a.l}; }
    friend I operator*(I a, I b) {
        const auto [lo, hi] = std::minmax({W(a.l)*b.l, W(a.l)*b.h, W(a.h)*b.l, W(a.h)*b.h});
        return {down(lo, S), -down(-hi, S)};
    }
    friend I operator/(I a, I b) {
        assert(b.l > 0);
        return {down(W(a.l)*S, a.l < 0 ? b.l : b.h),
                -down(-W(a.h)*S, a.h < 0 ? b.h : b.l)};
    }
};

static I meet(I a, I b) { return {std::max(a.l,b.l), std::min(a.h,b.h)}; }

// B_j(x)=sum_{m>=0} x^m/(m+j)! and the ordinary derivative of B_2.
// For 0<=x<=2 the tail after index 21, even differentiated once, is <2^-40.
static I series(I x, int j, bool derivative = false) {
    assert(0 <= x.l && x.h <= 2*S && (j == 2 || j == 3));
    static const auto fac = [] {
        std::array<W, 26> f{1};
        for (int i=1; i<=25; ++i) f[i]=f[i-1]*i;
        assert(W(S)*2*22*(W(1)<<22) < f[24]);
        return f;
    }();
    I r;
    for (int m=21; m>=int(derivative); --m) {
        const W p = W(S)*(derivative ? m : 1);
        const I coefficient(down(p, fac[m+j]), -down(-p, fac[m+j]));
        r = coefficient + r*x;
    }
    return {r.l, r.h+1};
}

// Indices 0,1 mean value at zero, value on the cell, respectively.
// Index 2 is the divided difference from zero in that variable.
struct J {
    I f[3][3]{};
    J(int c = 0) {
        for (int i=0; i<2; ++i) for (int j=0; j<2; ++j) f[i][j] = I(c);
    }
    J(I base, I value, I slope, bool first = true) {
        for (int j=0; j<2; ++j) {
            if (first) {
                f[0][j] = base; f[1][j] = value; f[2][j] = slope;
            } else {
                f[j][0] = base; f[j][1] = value; f[j][2] = slope;
            }
        }
    }
    friend J operator+(J a, J b) {
        for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) a.f[i][j] = a.f[i][j]+b.f[i][j];
        return a;
    }
    friend J operator-(J a, J b) {
        for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) a.f[i][j] = a.f[i][j]-b.f[i][j];
        return a;
    }
    friend J operator*(const J& a, const J& b) {
        J c;
        const auto& x = a.f;
        const auto& y = b.f;
        for (int j=0; j<2; ++j) {
            for (int i=0; i<2; ++i) c.f[i][j] = x[i][j]*y[i][j];
            c.f[2][j] = meet(x[1][j]*y[2][j]+x[2][j]*y[0][j],
                             y[1][j]*x[2][j]+y[2][j]*x[0][j]);
            c.f[j][2] = meet(x[j][1]*y[j][2]+x[j][2]*y[j][0],
                             y[j][1]*x[j][2]+y[j][2]*x[j][0]);
        }
#ifdef CROSS_CHECK
        c.f[2][2] = meet(x[1][0]*y[2][2]+x[1][2]*y[2][1]+x[2][0]*y[0][2]+x[2][2]*y[0][1],
                         y[1][0]*x[2][2]+y[1][2]*x[2][1]+y[2][0]*x[0][2]+y[2][2]*x[0][1]);
#else
        c.f[2][2] = meet(x[1][1]*y[2][2]+x[2][1]*y[0][2]+x[1][2]*y[2][0]+x[2][2]*y[0][0],
                         y[1][1]*x[2][2]+y[2][1]*x[0][2]+y[1][2]*x[2][0]+y[2][2]*x[0][0]);
#endif
        return c;
    }
    friend J inverse(const J& a) {
        J b;
        const auto& x = a.f;
        auto& y = b.f;
        for (int j=0; j<2; ++j) {
            for (int i=0; i<2; ++i) y[i][j] = 1/x[i][j];
            y[2][j] = -x[2][j]/x[1][j]/x[0][j];
            y[j][2] = -x[j][2]/x[j][1]/x[j][0];
        }
#ifdef CROSS_CHECK
        y[2][2] = -(x[1][2]*y[2][1]+x[2][0]*y[0][2]+x[2][2]*y[0][1])/x[1][0];
#else
        y[2][2] = -(x[2][1]*y[0][2]+x[1][2]*y[2][0]+x[2][2]*y[0][0])/x[1][1];
#endif
        return b;
    }
};

static I enclosure(I s, I r) {
    const I half(S/2,S/2);
    const I b2 = series(s,2);
    const I v = 1/(1+s*b2);
    const I al = b2*v;
    const I dal = v*(series(s,3)-half*b2);
    const I L0 = v*series(s*al,2);
    const I dL0 = v*(al*series(s*al,3)-half*b2);
    const I k0 = al*(1-L0);
    const I dk0 = dal*(1-L0)-half*dL0;
    assert(k0.l>0);
    const I cv = (1-al)*(1/k0-s);
    const I dcv = -dal*(1/k0-s)+half*(-4*dk0/k0-1);

    // z=x/t. The physical root satisfies z<=al and
    // (1+r)z=al+s*r*e,  e=z^2(1-B_2(sz)*v/h).
    I z0 = half/(1+r);
    I zp((al/(1+r)).l, al.h);
    I e, L;
    for (int i=0; i<=7; ++i) {
        I h = al+r*(1-zp);
        L = v*series(s*zp,2);
        e = meet(zp*zp*(1-L/h), I(0,S));
        const I l(r.l,r.l), u(r.h,r.h);
        // For the exact e the right side is decreasing in r with e fixed.
        const I trial(((al+s*u*e)/(1+u)).l, ((al+s*l*e)/(1+l)).h);
        zp = meet(zp,trial);
    }
    const I dz = (-al+s*e)/(1+r);
    const I dzs = (dal+r*e)/(1+r);
    const I dzsr = (e-dal)/(1+r);
    const I dLs = v*(zp*series(s*zp,3)-half*b2);
    const I dLsr = v*dz*series(I((s*zp).l,(s*al).h),2,true);

    J t(0,s,1), d(0,r,1,false), A(half,al,dal), C(2,cv,dcv);
    J z, B;
    z.f[0][0]=half; z.f[1][0]=al; z.f[0][1]=z0; z.f[1][1]=zp;
    z.f[0][2]=-z0; z.f[1][2]=dz;
    z.f[2][0]=dal; z.f[2][1]=dzs; z.f[2][2]=dzsr;
    B.f[0][0]=half; B.f[1][0]=L0; B.f[0][1]=half; B.f[1][1]=L;
    B.f[0][2]=0; B.f[1][2]=s*dLsr;
    B.f[2][0]=dL0; B.f[2][1]=dLs; B.f[2][2]=dLsr;

    // Numerator h*k*Delta*F, with no division by t or d.
    const J c=A-d*z, h=A+d*(1-z);
    const J k=z-z*z*B*inverse(h), theta=1-t*k;
    const J P=1-t*d*z, Q=1+t*d*(1-z);
    const J u=P*theta*(1-z);
#ifdef CROSS_CHECK
    const J g=c*Q+d*(P-t*t*c*k);
    const J delta=d*((1-t*A)*c+P*d*theta)+c*g;
    const J i=(1-z)*g+d*theta*h, j=z*g+d*c*(1-t*z-theta);
    const J coeff=C*(1-A)*h-t*A*(1-h)*d*theta;
    const J F=coeff*((t*h*k+u)*delta-C*P*i*h*k)-A*(1-h)*u*Q*(t*z*delta+h*C*j);
#else
    const J g=P*h+t*d*c*theta;
    const J delta=P*h*h-t*d*k*(P*d+t*c*c);
    const J i=(1-z)*g+d*theta*h, j=z*P*h+d*t*c*k*(1-t*z);
    const J first=(t*h*k+u)*delta-C*P*i*h*k;
    const J second=(u+t*d*theta*k)*delta-d*theta*k*C*P*i;
    const J F=C*(1-A)*first-t*A*(1-h)*second-A*(1-h)*u*C*Q*j;
#endif
    for (int r1=0; r1<2; ++r1) for (int r2=0; r2<2; ++r2) {
        if (r1*r2==0) assert(F.f[r1][r2].l<=0 && 0<=F.f[r1][r2].h);
    }
    return F.f[2][2];
}

static int cells = 0, deepest = 0;
static Z minimum = LIMIT;
static std::array<int,25> counts{};

static void check(I t, I d, int depth=0) {
    if (depth>=4) {
        const I z = enclosure(t,d);
        if (z.l>0) {
            ++cells; ++counts[depth];
            deepest=std::max(deepest,depth);
            minimum=std::min(minimum,z.l);
            return;
        }
    }
    assert(depth<24);
#ifdef CROSS_CHECK
    const int first_axis=1;
#else
    const int first_axis=0;
#endif
    if (depth%2==first_axis) {
        const Z m=(t.l+t.h)/2;
        check(I(t.l,m),d,depth+1); check(I(m,t.h),d,depth+1);
    } else {
        const Z m=(d.l+d.h)/2;
        check(t,I(d.l,m),depth+1); check(t,I(m,d.h),depth+1);
    }
}

int main() {
    check(I(0,2*S),I(0,S));
    std::cout<<"cells "<<cells<<"\ndepth "<<deepest<<"\nminimum "<<minimum<<" / "<<S<<"\n";
    for (int i=0; i<=deepest; ++i) if (counts[i]) std::cout<<i<<" "<<counts[i]<<"\n";
}
