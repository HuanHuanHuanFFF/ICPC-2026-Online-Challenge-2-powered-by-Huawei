#pragma once
#include "RectangleCover.hpp"
namespace rectanglegroup {
using rectanglecover::Chart;
using rectanglecover::Bits;
using meetjoin::vector;
struct Result{
 bool feasible=false,reversed=false,cycle=false;
 vector<int>donors,cooperative,order,w,cycleWitness;
 vector<std::array<int,3>>cites;
};
inline Result need(const Chart&C,const vector<vector<int>>&words,bool construct=true){
 const int n=C.n,k=words.size();
 Result R;if(!k||k>n)throw std::invalid_argument("nonempty disjoint requested original words");
 vector<int>owner(n+1),rel(n+1);
 vector<vector<int>>parent(k+1,vector<int>(k+1)),child=parent;
 vector<vector<int>>G(k+1);vector<int>in(k+1);
 for(int i=1;i<=k;i++){
  if(words[i-1].empty())throw std::invalid_argument("each physical word nonempty");
  for(int j=0;j<(int)words[i-1].size();j++){
   int x=words[i-1][j];
   if(x<1||x>n||owner[x])throw std::invalid_argument("words must be original identities and disjoint");
   owner[x]=i;rel[x]=j;
  }
 }
 auto lt=[&](int x,int y){return C.a[x]<C.a[y]&&C.b[x]<C.b[y];};
 for(int x=1;x<=n;x++)if(owner[x])for(int y=1;y<=n;y++)if(owner[y]&&lt(x,y)){
  const int a=owner[x],b=owner[y];
  if(a==b){
   if(rel[x]>rel[y]){
    R.reversed=true;R.cycleWitness={x,y};return R;
   }
  }else if(!parent[a][b]){
   parent[a][b]=x;child[a][b]=y;
   G[a].push_back(b);++in[b];
  }
 }
 for(int i=1;i<=k;i++)if(!in[i])R.order.push_back(i);
 for(size_t i=0;i<R.order.size();i++){
  int a=R.order[i];for(int b:G[a])if(!--in[b])R.order.push_back(b);
 }
 if(R.order.size()!=size_t(k)){
  // Give the quotient arc certificate as actual original endpoint pairs,
  // encoded [fromWord, actual predecessor, toWord, actual descendant]...
  vector<int>state(k+1),prefix;
  auto dfs=[&](auto&&self,int a)->bool{
   state[a]=1;prefix.push_back(a);
   for(int b:G[a])if(in[b]){
    if(!state[b]){if(self(self,b))return true;}
    else if(state[b]==1){
     auto p=std::find(prefix.begin(),prefix.end(),b);int x=b;
     for(++p;p!=prefix.end();++p){int y=*p;R.cycleWitness.insert(R.cycleWitness.end(),{x,parent[x][y],y,child[x][y]});x=y;}
     R.cycleWitness.insert(R.cycleWitness.end(),{x,parent[x][b],b,child[x][b]});return true;
    }
   }
   prefix.pop_back();state[a]=2;return false;
  };
  for(int a=1;a<=k;a++)if(in[a]&&!state[a]&&dfs(dfs,a))break;
  R.cycle=true;return R;
 }
 for(int z=1;z<=n;z++)if(!owner[z]){
  int obstructed=0;
  for(int a=1;a<=k;a++){
   int left=0,right=0;bool solo=false;const auto&w=words[a-1];
   for(int i=0;i<(int)w.size();i++){
    int x=w[i];if(lt(x,z))left=x;if(lt(z,x))right=x;
    if(i+1<(int)w.size()&&lt(x,z)&&lt(z,w[i+1]))solo=true;
   }
   if(left&&right){
    if(obstructed)throw std::logic_error("quotient had an undetected shared-donor cycle");
    obstructed=a;R.donors.push_back(z);R.cites.push_back({left,z,right});if(!solo)R.cooperative.push_back(z);
   }
  }
 }
 R.feasible=true;
 if(!construct)return R;
 Bits done;for(int x:R.donors)done[x]=true;
 R.w={0};
 auto out=[&](int x){R.w.push_back(x);done[x]=true;};
 for(int a:R.order){
  const auto&w=words[a-1];
  for(int i=1;i<=n;i++){
   int x=C.A[i];if(done[x]||owner[x])continue;
   if(std::any_of(w.begin(),w.end(),[&](int y){return lt(x,y);}))out(x);
  }
  for(int x:w)out(x);
 }
 for(int i=1;i<=n;i++)if(!done[C.A[i]])out(C.A[i]);
 if(R.w.size()+R.donors.size()!=size_t(n+1))throw std::logic_error("projected group witness count");
 return R;
}
}
