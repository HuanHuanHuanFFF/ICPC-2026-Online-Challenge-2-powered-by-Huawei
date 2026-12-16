#pragma once
// H28 static prototype, never compiled or tested. Not a submission.
// Exact mathematics in PALM.md + PALM-SPECTRUM.md; floating operations here.
#include <algorithm>
#include <cmath>
#include <vector>
namespace cf2291a::palm {
using Real = long double;
using Vec = std::vector<Real>;
struct Result {
    bool valid = false;
    Real expectation = 0, explained = 0;
    Vec mean, derivative, price;
};
namespace detail {
// Row r has meaningful entries 1..r-1. Row weights need not be nonnegative.
struct Mix {
    int top;
    Vec v;
    explicit Mix(int k):top(k),v((k+1)*(k+1)) {}
    Real& at(int r,int s) { return v[r*(top+1)+s]; }
    void elevate() {
        for (int r=2;r<top;++r)
            for(int s=1;s<r;++s) {
                Real w=at(r,s)/r;
                at(r+1,s)+=w*(r-s);
                at(r+1,s+1)+=w*s;
            }
    }
};
struct Block {
    int off,m;
    Vec slope, intercept;
    Mix correction;
    Block(int start,int count,int n):off(start),m(count),
        slope(m+2),intercept(m+2),correction(std::min(n,2*m)) {}
    int id(int k) const { return off+k-1; }
    void line(int l,int r,Real a,Real b) {
        if(l>r) return;
        slope[l]+=a; slope[r+1]-=a;
        intercept[l]+=b; intercept[r+1]-=b;
    }
    // Event with total signed weight w. Weight second is the portion
    // for which our item at index i is the second task of that seam.
    void local(int i,int r,int s,int n,Real w,Real second) {
        const Real scale=w*n/r;
        line(1,i-1,scale*s/i,0);
        line(i,i,0,scale*s+second);
        const Real tail=scale*(r-s)/(m-i+1);
        line(i+1,m,tail,scale*s-tail*i+w);
        line(1,m,-w*(n+1)/(m+1),0);
    }
    void outsider(Vec& d,int r,int s,Real w) const {
        if(w==0) return;
        Real p=1;
        for(int h=0;h<m;++h) p*=Real(r-s+h)/(r+h);
        Real cdf=0;
        for(int k=1;k<=m;++k) {
            cdf+=p;
            d[id(k)]+=w*(cdf-Real(k)/(m+1));
            if(k<m) p*=Real(m-k+1)*(s+k-1)/(Real(k)*(r-s+m-k));
        }
    }
    void commit(Vec& d,Mix& global) {
        correction.elevate();
        const int t=correction.top;
        for(int s=1;s<global.top;++s)
            outsider(d,global.top,s,global.at(global.top,s));
        for(int s=1;s<t;++s) outsider(d,t,s,-correction.at(t,s));
        Real a=0,b=0;
        for(int k=1;k<=m;++k) {
            a+=slope[k]; b+=intercept[k];
            d[id(k)]+=a*k+b;
        }
    }
};
inline void pair_terms(int n,const Vec& order,const Vec& seam,
                       Block& A,Block& B,Mix& global,Result& out) {
    const int a=A.m,b=B.m,r=a+b,w=b+1,len=(a+1)*w;
    Vec left(len),right(len),back(len),front(len),reach(len),incident(r);
    for(int i=0;i<a;++i) for(int j=b-1;j>=0;--j) {
        int at=i*w+j, x=A.id(i+1), y=B.id(j+1);
        left[at]=left[at+1]+order[x*n+y];
    }
    for(int j=0;j<b;++j) for(int i=a-1;i>=0;--i) {
        int at=i*w+j, x=A.id(i+1), y=B.id(j+1);
        right[at]=right[at+w]+order[y*n+x];
    }
    for(int i=a;i>=0;--i) for(int j=b;j>=0;--j) {
        int at=i*w+j, rem=r-i-j;
        if(i<a) back[at]+=Real(a-i)/rem*(left[at]+back[at+w]);
        if(j<b) back[at]+=Real(b-j)/rem*(right[at]+back[at+1]);
    }
    out.expectation+=back[0];
    reach[0]=1;
    for(int i=0;i<=a;++i) for(int j=0;j<=b;++j) {
        int at=i*w+j, rem=r-i-j,s=i+j+1;
        if(i>0) front[at]+=Real(i)/(i+j)*(front[at-w]+left[at-w]);
        if(j>0) front[at]+=Real(j)/(i+j)*(front[at-1]+right[at-1]);
        Real slot=Real(s)*(n+1)/(r+1);
        auto take=[&](int t,int to,Real price,int count) {
            Real p=reach[at]*count/rem;
            reach[to]+=p;
            out.derivative[t]+=p*(slot-out.mean[t])*
                (front[at]+price+back[to]-back[0]);
        };
        if(i<a) take(A.id(i+1),at+w,left[at],a-i);
        if(j<b) take(B.id(j+1),at+1,right[at],b-j);
        if(i==a||j==b) continue;
        int x=A.id(i+1),y=B.id(j+1);
        Real pe=reach[at]*(a-i)*(b-j)*r/(Real(rem)*(rem-1)*n);
        Real xy=pe*seam[x*n+y],yx=pe*seam[y*n+x],total=xy+yx;
        out.expectation+=total;
        A.local(i+1,r,s,n,total,yx);
        B.local(j+1,r,s,n,total,xy);
        global.at(r,s)+=total;
        if(a>=b) A.correction.at(r,s)+=total;
        if(b>=a) B.correction.at(r,s)+=total;
        if(a!=b) incident[s]+=total;
    }
    if(a!=b) {
        const Block& shorter=a<b?A:B;
        for(int s=1;s<r;++s)
            shorter.outsider(out.derivative,r,s,-incident[s]);
    }
}
// Endpoint recurrence for orthogonal grid vectors. First half only,
// followed by reflection. Continuous image has positive leading term.
inline void basis(Real* h,int m,int j) {
    h[0]=j%2?-1:1;
    for(int k=0;k<m/2;++k) {
        int f=(k+1)*(m-k),b=k*(m+1-k);
        h[k+1]=((f+b-j*(j+1))*h[k]-(k?b*h[k-1]:0))/f;
    }
    if(m%2==0 && j%2) h[m/2]=0;
    for(int k=0;k<(m+1)/2;++k) h[m-k]=j%2?-h[k]:h[k];
    Real sq=0;
    for(int k=0;k<=m;++k) sq+=h[k]*h[k];
    Real inv=std::sqrt(Real(m+1)/sq);
    for(int k=0;k<=m;++k) h[k]*=inv;
}
inline void fit(int n,const std::vector<Block>& chain,int degree,Result& out) {
    int q=int(chain.size()),longest=0;
    for(const auto& C:chain) longest=std::max(longest,C.m);
    Vec basis_vals(n+q),sq(q,1),sigma(q),D(q),g(q);
    for(int j=1;j<=std::min(longest,degree);++j) {
        Real num=0,den=0;
        for(int c=0;c<q;++c) {
            const auto& C=chain[c];
            int m=C.m;
            if(m<j) { den+=Real(m)/n; continue; }
            Real* h=basis_vals.data()+C.off+c;
            basis(h,m,j);
            sq[c]*=Real(m-j+1)/(m+j+1); sigma[c]=std::sqrt(sq[c]);
            D[c]=Real(n-m)/(m+2)+sq[c];
            g[c]=0;
            for(int i=1;i<=m;++i)
                g[c]+=out.derivative[C.id(i)]*(h[i-1]-h[i]);
            g[c]/=n+1;
            num+=g[c]*sigma[c]/D[c];
            den+=Real(n-m)*(m-(m+2)*sq[c])/(Real(n)*(n-m+(m+2)*sq[c]));
        }
        Real shift=j==1?0:num/den;
        for(int c=0;c<q;++c) {
            const auto& C=chain[c];
            if(C.m<j) continue;
            const Real* h=basis_vals.data()+C.off+c;
            Real coef=(g[c]+sigma[c]*shift)/D[c];
            for(int i=1;i<=C.m;++i)
                out.price[C.id(i)]+=coef*(h[i-1]-h[i]);
        }
    }
    Real avg=0;
    for(Real p:out.price) avg+=p;
    avg/=n;
    for(int z=0;z<n;++z) {
        out.price[z]-=avg;
        out.explained+=out.price[z]*out.derivative[z];
    }
}
} // namespace detail

// Flattened labels 0..n-1 in chain order. Matrices use [x*n+y].
// degree=500 requests every mode. No walls, no partial precedence,
// no budget filter, no nonlinear terminal score. Degree 0 omits the fit.
inline Result compute(const std::vector<int>& sizes,const Vec& order,
                      const Vec& seam,int degree=500) {
    int n=0;
    for(int m:sizes) {
        if(m<1||m>500-n) return {};
        n+=m;
    }
    if(n==0 || order.size()!=std::size_t(n*n) ||
       seam.size()!=order.size() || degree<0) return {};
    for(Real x:order) if(!std::isfinite(x)) return {};
    for(Real x:seam) if(!std::isfinite(x)) return {};
    Result out;
    out.mean.resize(n);out.derivative.resize(n);out.price.resize(n);
    std::vector<detail::Block> chain;
    chain.reserve(sizes.size());
    detail::Mix global(n);
    int off=0;
    for(int m:sizes) {
        chain.emplace_back(off,m,n);
        auto& C=chain.back();
        for(int i=1;i<=m;++i) {
            int x=C.id(i);
            out.mean[x]=Real(n+1)*i/(m+1);
            for(int j=i+1;j<=m;++j)
                out.expectation+=order[x*n+C.id(j)];
            if(i<m) {
                Real w=Real(m)/n*seam[x*n+C.id(i+1)];
                out.expectation+=w;
                global.at(m,i)+=w; C.correction.at(m,i)+=w;
                Real a=w*n/m;
                C.line(1,i,a,0);C.line(i+1,m,a,w-a);
                C.line(1,m,-w*(n+1)/(m+1),0);
            }
        }
        off+=m;
    }
    if(chain.size()>1) {
        for(int a=0;a<int(chain.size());++a)
            for(int b=a+1;b<int(chain.size());++b)
                detail::pair_terms(n,order,seam,chain[a],chain[b],global,out);
        global.elevate();
        for(auto& C:chain) C.commit(out.derivative,global);
        if(degree>0) detail::fit(n,chain,degree,out);
    }
    if(!std::isfinite(out.expectation)||!std::isfinite(out.explained)) return {};
    for(int i=0;i<n;++i)
        if(!std::isfinite(out.derivative[i])||!std::isfinite(out.price[i]))
            return {};
    out.valid=true;
    return out;
}
} // namespace cf2291a::palm
