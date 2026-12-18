#pragma once
#include <bits/stdc++.h>
// Portable integer interval proof copied from the exhaustively checked RealBraid comparator.
namespace fixedtruescore {
using W=__int128_t;using i64=long long;
using U=__uint128_t;
struct Pos{U lo=0,hi=0;};
struct Interval{W lo=0,hi=0;};
struct Fixed{
 int bits=0;
 U scale=0;
 explicit Fixed(int n):bits(n),scale(U(1)<<n){if(n<1||n>116)throw std::invalid_argument("fixed integer scale");}
 Pos div(U a,U b)const{
  if(!b)throw std::invalid_argument("zero fixed denominator");
  U j=a/b;a%=b;
  if(j>(U(1)<<(126-bits)))throw std::overflow_error("fixed integer division");
  for(int i=0;i<bits;i++){j*=2;a*=2;if(a>=b){++j;a-=b;}}
  return {j,j+(a!=0)};
 }
 Pos times(U a,U b)const{
  if(a>scale||b>scale)throw std::invalid_argument("fixed integer nonfractional multiplier");
  U p0=U(uint64_t(a))*uint64_t(b),x=a>>64,y=b>>64;
  // Because bits<=116, the two cross products and low carry fit in 118 bits.
  U cross=(p0>>64)+x*uint64_t(b)+y*uint64_t(a);
  U p1=(U(uint64_t(cross))<<64)|uint64_t(p0),high=x*y+(cross>>64);
  U f=(high<<(128-bits))|(p1>>bits);
  return {f,f+((p1&(scale-1))!=0)};
 }
 Pos times(Pos a,Pos b)const{return {times(a.lo,b.lo).lo,times(a.hi,b.hi).hi};}
 static U ceil(U a,U b){return a/b+(a%b!=0);}
 Pos series(i64 a,i64 b,int count)const{
  if(!a)return {};
  Pos z=div(a,b),zz=times(z,z),acc,p=z;
  for(int j=0;j<count;j++){
   auto y=2*j+1;acc.lo+=2*p.lo/y;acc.hi+=ceil(2*p.hi,y);
   p=times(p,zz);
   if(p.hi<=1){acc.hi+=ceil(9*p.hi,4*(2*j+3));return acc;}
  }
  // Exact z <= 1/3; remaining 2 z^(2K+1)/(2K+1) times at most (1-z²)^(-1) <= 9/8.
  acc.hi+=ceil(9*p.hi,4*(2*count+1));
  return acc;
 }
 Interval logRatio(i64 a,i64 b,int k)const{
  bool neg=a<b;if(neg)std::swap(a,b);
  int e=0;for(;2*b<=a;b*=2)++e;
  auto t=series(a-b,a+b,k);
  if(e){auto j=series(1,3,k);t.lo+=j.lo*e;t.hi+=j.hi*e;}
  return neg?Interval{-W(t.hi),-W(t.lo)}:Interval{W(t.lo),W(t.hi)};
 }
 Interval ration(W a,W b)const{
  auto r=div(a<0?U(-a):U(a),U(b));
  return a<0?Interval{-W(r.hi),-W(r.lo)}:Interval{W(r.lo),W(r.hi)};
 }
};
template<class C> inline int compare(C a,C b,i64 B){
 if(a.g!=b.g&&(!a.g||!b.g))return a.g>b.g?1:-1;
 if(!a.g)return 0; // For N >= 2, zero numerator has zero original score.
 W num=W(500000)*(a.c-b.c)+W(B)*(a.r-b.r),den=W(500000)*B;
 if(a.g==b.g)return (num<0)-(num>0);
 const i64 dg=a.g-b.g;
 if(den*dg<=num*b.g)return -1;
 if(den*dg>=num*a.g)return 1;
 for(auto [k,bits]:{std::pair{13,52},std::pair{32,94},std::pair{60,116}}){
  Fixed method(bits);auto z=method.logRatio(a.g,b.g,k),h=method.ration(num,den);
  if(z.lo>h.hi)return 1;
  if(z.hi<h.lo)return -1;
 }
 return 2;  // undecidable within assigned interval precision; do not emit an exactness claim.
}
}
