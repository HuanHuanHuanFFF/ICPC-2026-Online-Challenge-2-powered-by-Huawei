#pragma once
#include <cstdint>
#include <array>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cassert>
#include <limits>
// Single physical cycle over 0..n; independent row-pair transpositions.
// Precondition: c is any permutation (not necessarily one cycle), all switch
// tails disjoint. bit j=1 means swap those two rows' successors in c.
namespace porttree {
using U=std::uint64_t;
constexpr int M=501,K=60;
struct Offer {int x=0,y=0;double w=0;};
struct DSU{
 std::array<int,M> a{};int p(int u){while(a[u]!=u){int v=a[u];a[u]=a[v];u=a[u];}return u;}
 bool merge(int u,int v){u=p(u);v=p(v);if(u==v)return false;a[v]=u;return true;}
};
struct Result {bool ok=false;U mask=0;double sum=0;int rings=0,joins=0;};
struct Basis{
 int n=0,k=0;U full=0,pos=0;std::array<int,M> c{},bit{},alt{};
 std::array<Offer,K> op{};std::array<int,K> order{};
 bool init(int size,const int* src,const std::vector<Offer>& o){
  if(size<1||size>=M||o.size()>K)return false;
  n=size;k=int(o.size());pos=0;full=(U(1)<<k)-1;std::array<int,M> seen{};
  std::fill_n(bit.begin(),n+1,-1);
  for(int i=0;i<=n;++i){if(src[i]<0||src[i]>n||seen[src[i]]++)return false;c[i]=alt[i]=src[i];}
  for(int j=0;j<k;++j){auto [x,y,w]=o[j];if(x<0||x>n||y<0||y>n||x==y||bit[x]>=0||bit[y]>=0)return false;
   bit[x]=bit[y]=j;op[j]=o[j];alt[x]=c[y];alt[y]=c[x];if(w>0)pos|=U(1)<<j;order[j]=j;}
  std::stable_sort(order.begin(),order.begin()+k,[&](int i,int j){return std::abs(op[i].w)<std::abs(op[j].w);});
  return true;
 }
 int succ(int x,U z)const{const int j=bit[x];return j>=0&&((z>>j)&1)?alt[x]:c[x];}
 Result solve(U on=0,U off=0)const{
  Result out{};if((on&off)||((on|off)&~full))return out;U free=full&~(on|off),z=(pos&free)|on;
  std::array<int,M> component{};std::fill_n(component.begin(),n+1,-1);
  int cc=0;for(int i=0;i<=n;++i)if(component[i]<0){int v=i;do {component[v]=cc;v=succ(v,z);}while(v!=i);++cc;}
  out.rings=cc;DSU d;std::iota(d.a.begin(),d.a.begin()+cc,0);
  for(int h=0;h<k&&cc>1;++h){int j=order[h];if(!((free>>j)&1))continue;
   if(d.merge(component[op[j].x],component[op[j].y])){z^=U(1)<<j;--cc;++out.joins;}}
  if(cc!=1)return out;
  out.ok=true;out.mask=z;while(z){int j=__builtin_ctzll(z);z&=z-1;out.sum+=op[j].w;}return out;
 }
 bool route(U z,int* a)const{int v=0;a[0]=0;for(int t=1;t<=n;++t){v=succ(v,z);if(!v)return false;a[t]=v;}return succ(v,z)==0;}
};
}
