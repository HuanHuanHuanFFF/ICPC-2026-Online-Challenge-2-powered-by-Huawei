#pragma once
#include "RectangleGroup.hpp"
namespace groupescape {
using meetjoin::vector;
using rectanglecover::Bits;
using rectanglecover::Chart;
using Words=vector<vector<int>>;
struct Witness{
 int kind=0;
 vector<int>names;
 vector<int>proof;
 vector<int>word;
};
struct Result{
 bool found=false,complete=true;
 vector<int>donors,physicalDraft;
 int query=0,branch=0;
 std::array<int,4>reason{};
};
struct Lift{
 const Chart&C;
 const Words&W;
 int certify=0;
 explicit Lift(const Chart&c,const Words&w):C(c),W(w){
  Bits B;for(auto&v:W){
   if(v.empty())throw std::invalid_argument("cannot propose empty real word");
   for(int x:v){
    if(x<1||x>C.n||B[x])throw std::invalid_argument("original group identities");
    B[x]=true;
   }
  }
 }
 Witness inspect(const Bits&H,bool materialize=false)const{
  vector<int>index(C.n+1),orig{0},p{0},q{0},ids;
  Words V,Wmap;
  for(int x=1;x<=C.n;x++)if(!H[x])index[x]=orig.size(),orig.push_back(x);
  for(int i=1;i<=C.n;i++){
   if(index[C.A[i]])p.push_back(index[C.A[i]]);
   if(index[C.B[i]])q.push_back(index[C.B[i]]);
  }
  for(int i=0;i<(int)W.size();i++){
   vector<int>w;for(int v:W[i])if(index[v])w.push_back(index[v]);
   if(!w.empty())V.push_back(std::move(w)),ids.push_back(i);
  }
  // If every requested identity is a donor, its remaining consensus is
  // unconstrained (their eventual true physical positions are not).
  if(V.empty()){
   Witness X;
   if(materialize){
    X.word={0};
    for(auto&w:W)X.word.insert(X.word.end(),w.begin(),w.end());
    Bits seen;for(int x:X.word)seen[x]=1;
    for(int i=1;i<=C.n;i++)if(!seen[C.A[i]])X.word.push_back(C.A[i]);
   }
   return X;
  }
  Chart D(p,q);const auto T=rectanglegroup::need(D,V,materialize);
  Witness X;
  if(T.reversed){X.kind=1;for(int z:T.cycleWitness)X.names.push_back(orig[z]);}
  else if(T.cycle){
   X.kind=2;
   for(size_t i=0;i<T.cycleWitness.size();i+=4){
    int a=T.cycleWitness[i],x=orig[T.cycleWitness[i+1]],b=T.cycleWitness[i+2],y=orig[T.cycleWitness[i+3]];
    X.names.push_back(x);X.names.push_back(y);
    X.proof.insert(X.proof.end(),{ids[a-1],x,ids[b-1],y});
   }
  }else if(!T.donors.empty()){
   X.kind=3;
   for(int z:T.cites.front())X.names.push_back(orig[z]);
  }else if(materialize){
   vector<int>which(C.n+1,-1),retained(W.size());
   for(size_t i=0;i<W.size();i++)for(int v:W[i])which[v]=i,retained[i]+=!H[v];
   X.word={0};
   for(size_t i=1;i<T.w.size();){
    int x=orig[T.w[i]],a=which[x];
    if(a<0)X.word.push_back(x),++i;
    else{
     X.word.insert(X.word.end(),W[a].begin(),W[a].end());
     i+=retained[a];
    }
   }
   for(size_t i=0;i<W.size();i++)if(!retained[i])X.word.insert(X.word.end(),W[i].begin(),W[i].end());
   for(int i=1;i<=C.n;i++)if(H[i]&&which[i]<0)X.word.push_back(i);
   if(X.word.size()!=size_t(C.n+1))throw std::logic_error("raw full group draft must use all named original IDs");
  }
  std::sort(X.names.begin(),X.names.end());X.names.erase(std::unique(X.names.begin(),X.names.end()),X.names.end());
  return X;
 }
 Result minimum(int cap,const Bits&fixed={},double until=1e90,int nodeCap=12000)const{
  if(cap<0||cap>3||nodeCap<1)throw std::invalid_argument("exact small number of original helpers");
  Result Z;Bits H;
  vector<int>named;
  std::unordered_set<unsigned>seen;
  auto raw=[&](){
   auto w=named;std::sort(w.begin(),w.end());
   unsigned code=0;for(unsigned x:w)code=(code<<9)|x;return code;
  };
  auto search=[&](auto&&search,int left)->bool{
   if(Z.query>=nodeCap||double(std::clock())/CLOCKS_PER_SEC>=until){Z.complete=false;return false;}
   if(!seen.insert(raw()).second)return false;
   ++Z.query;
   auto r=inspect(H);
   if(!r.kind){
    Z.found=true;Z.donors=named;Z.physicalDraft=inspect(H,true).word;return true;
   }
   ++Z.reason[r.kind];
   if(!left)return false;
   for(int x:r.names)if(!fixed[x]){
    ++Z.branch;H[x]=true;named.push_back(x);
    if(search(search,left-1))return true;
    H[x]=false;named.pop_back();if(!Z.complete)return false;
   }
   return false;
  };
  for(int b=0;b<=cap;b++){
   seen.clear();
   if(search(search,b)||!Z.complete)break;
  }
  return Z;
 }
};
}
