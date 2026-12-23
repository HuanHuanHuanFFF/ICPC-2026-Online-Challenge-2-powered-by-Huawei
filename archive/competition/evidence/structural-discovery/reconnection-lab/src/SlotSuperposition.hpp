#pragma once
#include <algorithm>
#include <bitset>
#include <cstdint>
#include <utility>
#include <vector>
namespace slot_superposition {
using I=std::int64_t;
struct D{I c=0;int g=0,r=0;};
inline D operator+(D a,D b){return {a.c+b.c,a.g+b.g,a.r+b.r};}
struct Edit{int p,x,dO,dP;}; // 1-based position, replacement task ID, masses delta.
template<int N>struct Stage{
 D d{};std::bitset<N> mask;std::vector<Edit> edits;
 int l=N,r=0;
 template<class Mass>
 void load(int n,const int* from,const int* now,D d0,Mass mass){
  mask.reset();edits.clear();l=N;r=0;d=d0;
  for(int p=1;p<=n;++p){int x=from[p],y=now[p];if(x==y)continue;
   auto [o1,p1]=mass(x);auto [o2,p2]=mass(y);mask.set(p);edits.push_back({p,y,o2-o1,p2-p1});l=std::min(l,p);r=p;
  }
 }
};
template<int N>struct Prepared{
 I beforeO[N]{},afterP[N]{};
 int newAt[N]{},newPos[N]{};
 Prepared(int n,const Stage<N>& A){
  for(auto q:A.edits){beforeO[q.p]=q.dO;afterP[q.p]=q.dP;newAt[q.p]=q.x;newPos[q.x]=q.p;}
  for(int p=1;p<=n;++p)beforeO[p]+=beforeO[p-1];
  for(int p=n;p>0;--p)afterP[p]+=afterP[p+1];
 }
};
struct Pair{bool compatible=false,dagOK=true;D exact{};int seamCount=0;I crossCost=0;};
template<int N,class Edge,class Pre,class Suc>
Pair combine(int n,const int* root,const int* rank,const Stage<N>& A,const Prepared<N>& prep,const Stage<N>& B,
 Edge edge,Pre pred,Suc succ,bool checkDAG=true){
 if((A.mask&B.mask).any())return {};
 Pair z;z.compatible=true;z.exact=A.d+B.d;
 for(auto q:B.edits){
  int p=q.p;I b=prep.beforeO[p-1]*q.dP+prep.afterP[p+1]*q.dO;z.crossCost+=b;
  auto join=[&](int l,int r,int x,int y){
   auto [g0,r0]=edge(root[l],root[r]);auto [g1,r1]=edge(x,root[r]);auto [g2,r2]=edge(root[l],y);auto [g3,r3]=edge(x,y);
   z.exact.g+=g3+g0-g1-g2;z.exact.r+=r3+r0-r1-r2;++z.seamCount;
  };
  if(p>1&&A.mask[p-1])join(p-1,p,prep.newAt[p-1],q.x);
  if(p<n&&A.mask[p+1])join(p,p+1,q.x,prep.newAt[p+1]);
 }
 z.exact.c+=z.crossCost;
 // Each constituent separately satisfies DAG and dates. Cross pairs are the
 // only possible new precedence failures. Test the cut against A's move map.
 if(checkDAG){
  const int* moved=prep.newPos;
  (void)rank; // unchanged positions were verified in both constituent words.
  for(auto q:B.edits){
   pred(q.x,[&](int u){if(moved[u]>=q.p)z.dagOK=false;});
   succ(q.x,[&](int v){if(moved[v]&&moved[v]<=q.p)z.dagOK=false;});
   if(!z.dagOK)break;
  }
 }
 return z;
}
}
