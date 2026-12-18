// Relative weak order of actual physical permutations. Inversions
// indexed by an actual reference p, not the task labels. The true
// signed C and inversion closure are distinct from a candidate score.
#pragma once
#include "CutPrice.hpp"
#include <span>
namespace cutprice{
class WeakInvoice{
 public:
 using Bits=std::bitset<N>;using Rows=std::vector<Bits>;using Edge=std::pair<int,int>;
 const Graph&d;int n;
 const std::vector<int>&p;
 std::vector<int>at;
 Rows universe;
 L base=0;
 explicit WeakInvoice(const Graph&D,const std::vector<int>&P):d(D),n(D.n),p(P),at(n+1,-1),universe(n){
  if(n<1||n>500||int(p.size())!=n)throw std::invalid_argument("weak-invoice physical reference dimensions");
  for(int i=0;i<n;i++){
   if(p[i]<1||p[i]>n||at[p[i]]>=0)throw std::invalid_argument("weak-invoice requires physical reference permutation");
   at[p[i]]=i;for(int j=i+1;j<n;j++)universe[i].set(j);
  }
  auto e=assess(d,p);if(e.badw||e.bade)throw std::invalid_argument("weak Order reference must satisfy real geometry");
  base=e.C;
 }
 std::vector<int> pos(const std::vector<int>&w)const{
  std::vector<int>p(n+1,-1);if(int(w.size())!=n)throw std::invalid_argument("weak-invoice prior wrong size");
  for(int i=0;i<n;i++)if(int x=w[i];x<1||x>n||p[x]>=0)throw std::invalid_argument("weak-invoice prior not physical");
                       else p[x]=i;
  return p;
 }
 L debt(int i,int j)const{
  return L(d.O[p[j]])*d.P[p[i]]-L(d.O[p[i]])*d.P[p[j]];
 }
 Rows encode(const std::vector<int>&w)const{
  pos(w);Rows I(n);Bits past;
  for(int x:w){int i=at[x];I[i]=past&universe[i];past.set(i);}
  return I;
 }
 Rows close(const Rows&I)const{
  if(int(I.size())!=n)throw std::invalid_argument("weak-invoice row dimensions");
  Rows C=I;
  for(int i=n-1;i>=0;i--){
   if((I[i]&~universe[i]).any())throw std::invalid_argument("weak-invoice rows require increasing p indices");
   for(int j=I[i]._Find_first();j<n;j=I[i]._Find_next(j))C[i]|=C[j];
  }
  return C;
 }
 Rows flip(const Rows&I)const{
  if(int(I.size())!=n)throw std::invalid_argument("weak-order dual dimension");
  Rows C=I;for(int i=0;i<n;i++)C[i]^=universe[i];return C;
 }
 Rows fold(std::span<const Rows>I,bool meet=false)const{
  if(I.empty())throw std::invalid_argument("nonempty actual parent collection");
  Rows C(n);for(auto&z:I){
   if(int(z.size())!=n)throw std::invalid_argument("weak-order parent size");
   for(int i=0;i<n;i++)C[i]|=meet?universe[i]^z[i]:z[i];
  }
  C=close(C);return meet?flip(C):C;
 }
 std::vector<int> word(const Rows&I)const{
  if(int(I.size())!=n)throw std::invalid_argument("weak-invoice row dimensions");
  std::vector<int>place(n),w(n);std::iota(place.begin(),place.end(),0);
  for(int i=0;i<n;i++){
   place[i]+=I[i].count();
   for(int j=I[i]._Find_first();j<n;j=I[i]._Find_next(j))--place[j];
  }
  for(int i=0;i<n;i++){
   int j=place[i];if(j<0||j>=n||w[j])return {};w[j]=p[i];
  }
  // Unique ranks of a tournament imply transitivity (remove indegree0
  // and induct); no raw window or original cost claim follows.
  return w;
 }
 L fee(const Rows&I)const{
  L C=base;for(int i=0;i<n;i++)for(int j=I[i]._Find_first();j<n;j=I[i]._Find_next(j))C+=debt(i,j);return C;
 }
 static bool subset(const Rows&A,const Rows&B){
  if(A.size()!=B.size())return false;
  for(int i=0;i<int(A.size());i++)if((A[i]&~B[i]).any())return false;return true;
 }
 std::vector<Edge> path(const Rows&raw,const Rows&closed,int i,int j)const{
  if(i<0||j>=n||i>=j||!closed[i][j])return {};
  std::vector<Edge>z;
  while(i!=j){
   int k=raw[i]._Find_first();
   while(k<j&&!closed[k][j])k=raw[i]._Find_next(k);
   if(k>j)throw std::logic_error("no raw ancestor chain for closure-generated physical inversion");
   z.emplace_back(i,k);i=k;
  }
  return z;
 }
 struct Atom{
  int x=0,y=0,l=0,r=-1,source=0,age=0,noDate=0;
  L cost=0,gain=0,risk=0;
  std::vector<int>w;
 };
 Atom makeAtom(const std::vector<int>&q,const std::vector<int>&pos,int k,int source=0,int age=0)const{
  if(k<0||k+1>=n||int(q.size())!=n||int(pos.size())!=n+1)throw std::invalid_argument("weak-order descent index");
  int x=q[k],y=q[k+1],l=at[y],r=at[x];if(l>=r)return {};
  Atom a;a.x=x;a.y=y;a.l=l;a.r=r;a.source=source;a.age=age;
  a.w.reserve(r-l+1);
  for(int j=l+1;j<r;j++)if(pos[p[j]]<k)a.w.push_back(p[j]);
  a.w.push_back(x);a.w.push_back(y);
  for(int j=l+1;j<r;j++)if(pos[p[j]]>k+1)a.w.push_back(p[j]);
  if(int(a.w.size())!=r-l+1)throw std::logic_error("physical consecutive descent had a missing audience task");
  L old=0,add=0;
  int last=l?p[l-1]:0,origin=last;
  for(int j=l;j<=r;j++){
   int u=p[j],v=a.w[j-l];a.cost+=add*d.P[v]-old*d.P[u];add+=d.O[v];old+=d.O[u];
   a.gain+=d.s(last,v)-d.s(origin,u);a.risk+=d.r(last,v)-d.r(origin,u);last=v;origin=u;
   a.noDate+=j<d.lo[v]||j>d.hi[v];
  }
  int end=r+1<n?p[r+1]:0;a.gain+=d.s(last,end)-d.s(origin,end);a.risk+=d.r(last,end)-d.r(origin,end);
  return a;
 }
 Rows encode(const Atom&a)const{
  if(a.x<1||a.y<1||a.l<0||a.r>=n||int(a.w.size())!=a.r-a.l+1)throw std::invalid_argument("bad weak-order descent atom");
  Rows I(n);Bits past;
  for(int x:a.w){int i=at[x];I[i]=past&universe[i];past.set(i);}
  return I;
 }
 std::vector<int> word(const Atom&a)const{
  std::vector<int>w=p;std::copy(a.w.begin(),a.w.end(),w.begin()+a.l);return w;
 }
 std::vector<Atom> split(const std::vector<int>&q,int source=0,int age=0)const{
  auto r=pos(q);std::vector<Atom>a;
  for(int k=0;k+1<n;k++)if(at[q[k]]>at[q[k+1]])a.push_back(makeAtom(q,r,k,source,age));
  return a;
 }
 struct Guard{bool common=false,kept=false;int outsider=0,l=0,r=0;};
 Guard guard(std::span<const int>w,const std::vector<std::vector<int>>&parent)const{
  if(w.empty()||w.size()>size_t(n)||parent.empty())throw std::invalid_argument("bad shared named guard word");
  Guard R;R.l=n;R.r=0;Bits member;
  for(int x:w){
   if(x<1||x>n||member[x])throw std::invalid_argument("bad guarded named job");
   member.set(x);R.l=std::min(R.l,at[x]);R.r=std::max(R.r,at[x]);
  }
  Bits pre,post;
  for(auto&q:parent){
   auto a=pos(q);int s=a[w.front()];
   for(int i=0;i<int(w.size());i++)if(a[w[i]]!=s+i)return R;
   for(int i=R.l;i<=R.r;i++)if(!member[p[i]]){
    if(a[p[i]]<s)pre.set(i);else post.set(i);
   }
  }
  R.common=true;auto z=pre&post;R.kept=z.none();
  if(!R.kept)R.outsider=p[z._Find_first()];return R;
 }
};
class WeakInvoiceTxn{
 public:
 const WeakInvoice*W;int n;WeakInvoice::Rows row,col,raw;
 using Bits=WeakInvoice::Bits;using Rows=WeakInvoice::Rows;
 struct Added{L fee=0,rect=0;int count=0,forced=0;std::vector<std::pair<int,int>>items;};
 L value=0;int minted=0;
 explicit WeakInvoiceTxn(const WeakInvoice&D):W(&D),n(D.n),row(n),col(n),raw(n),value(W->base){}
 Added push(int i,int j,bool audit=false){
  if(i<0||j>=n||i>=j)throw std::invalid_argument("weak-order transaction requires increasing p ranks");
  raw[i].set(j);Added Z;
  if(row[i][j])return Z;
  Bits A=col[i],D=row[j];A.set(i);D.set(j);
  Z.rect=A.count()*D.count();
  for(int a=A._Find_first();a<n;a=A._Find_next(a)){
   auto N0=D&~row[a];row[a]|=N0;
   for(int b=N0._Find_first();b<n;b=N0._Find_next(b)){
    ++Z.count;Z.fee+=W->debt(a,b);col[b].set(a);
    if(a!=i||b!=j)++Z.forced;
    if(audit)Z.items.emplace_back(a,b);
   }
  }
  value+=Z.fee;minted+=Z.count;return Z;
 }
 Added push(const Rows&I,bool audit=false){
  if(int(I.size())!=n)throw std::invalid_argument("weak-order transaction size mismatch");
  Added R;
  for(int i=0;i<n;i++)for(int j=I[i]._Find_first();j<n;j=I[i]._Find_next(j)){
   auto q=push(i,j,audit);R.fee+=q.fee;R.count+=q.count;R.rect+=q.rect;R.forced+=q.forced;
   R.items.insert(R.items.end(),q.items.begin(),q.items.end());
  }
  return R;
 }
};
} // namespace cutprice
