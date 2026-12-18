#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
#include <utility>
namespace starfee{
using ll=long long;constexpr ll inf=1LL<<59;
struct Block {int len=0,lo=1,hi=0,o=0,p=0;};
struct Floor{
 std::vector<Block> b;std::vector<ll> regret;int k=0;ll base=0;
 // before(i,j) is a *proved* precedence between blocks. The reference order
 // realizes all of them; no heuristic order can be supplied here.
 template<class D>bool init(const std::vector<Block>&s,ll constant,D before){
  b=s;k=b.size();if(k<1)return false;regret.assign(k*k,0);base=constant;
  for(int i=0;i<k;++i)for(int j=0;j<i;++j){
   ll f=1LL*b[i].o*b[j].p,g=1LL*b[j].o*b[i].p;
   bool forward=!before(j,i)&&b[i].lo+b[i].len<=b[j].hi;
   bool back=!before(i,j)&&b[j].lo+b[j].len<=b[i].hi;
   if(!forward&&!back)return false;ll c=forward&&back?std::min(f,g):forward?f:g;base+=c;
   regret[i*k+j]=forward?f-c:inf;regret[j*k+i]=back?g-c:inf;
  }return true;
 }
 std::pair<ll,ll> cost4(int i,int j)const{
  if(i<0||j<0)return {0,0};if(i==j||regret[i*k+j]>=inf)return {inf,inf};
  int lo=std::max(b[i].lo,b[j].lo-b[i].len),hi=std::min(b[i].hi,b[j].hi-b[i].len),h=b[i].len+b[j].len;
  if(lo>hi)return {inf,inf};ll d=regret[i*k+j],acc=2*d;
  for(int z=0;z<k;++z)if(z!=i&&z!=j){
   ll l=regret[z*k+i]+regret[z*k+j],r=regret[i*k+z]+regret[j*k+z];
   if(b[z].lo+b[z].len>hi)l=inf;if(lo+h>b[z].hi)r=inf;
   ll q=std::min(l,r);if(q>=inf)return {inf,inf};acc+=q;
  }return {4*d,acc};
 }
};
}
