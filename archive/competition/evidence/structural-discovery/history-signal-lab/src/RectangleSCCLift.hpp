#pragma once
#include "RectangleGroupLift.hpp"
namespace rectscc{
using groupescape::Chart;using groupescape::Words;using groupescape::Lift;
using groupescape::Bits;using meetjoin::vector;using tb::Graph;
struct Local{
 int representative=0;
 vector<int>names,orig,index;
 vector<int>p{0},q{0};
 Words requests;
};
struct Parts{
 const Chart&C;
 Words W,V;
 vector<int>owner,component,order;
 vector<Local>blocks;
 vector<Bits>edge;
 int size=0,self=0;
 explicit Parts(const Chart&c,Words g):C(c),W(std::move(g)),owner(c.n+1,-1),component(c.n+1,-1){
  V=W;
  for(int i=0;i<(int)W.size();i++){
   if(W[i].empty())throw std::invalid_argument("request words in earlier physical orders");
   for(int x:W[i]){
    if(x<1||x>C.n||owner[x]!=-1)throw std::invalid_argument("original word member must be unique");
    owner[x]=i;
   }
  }
  for(int x=1;x<=C.n;x++)if(owner[x]<0){
   owner[x]=V.size();V.push_back({x});
  }
  const int k=V.size();edge.resize(k);vector<int>at(C.n+1);
  for(int i=0;i<k;i++)for(int j=0;j<(int)V[i].size();j++)at[V[i][j]]=j;
  for(int x=1;x<=C.n;x++)for(int y=1;y<=C.n;y++)if(C.a[x]<C.a[y]&&C.b[x]<C.b[y]){
   int a=owner[x],b=owner[y];
   if(a!=b||at[x]>at[y])edge[a][b]=true;
  }
  vector<int>idx(k),low(k),S;Bits active;int tick=0;
  auto dfs=[&](auto&&self,int x)->void{
   idx[x]=low[x]=++tick;S.push_back(x);active[x]=true;
   for(size_t y=edge[x]._Find_first();y<size_t(k);y=edge[x]._Find_next(y)){
    if(!idx[y]){self(self,y);low[x]=std::min(low[x],low[y]);}
    else if(active[y])low[x]=std::min(low[x],idx[y]);
   }
   if(low[x]==idx[x]){
    for(;;){
     int y=S.back();S.pop_back();component[y]=size;active[y]=false;
     if(x==y)break;
    }
    ++size;
   }
  };
  for(int i=0;i<k;i++)if(!idx[i])dfs(dfs,i);
  blocks.resize(size);vector<Bits>q(size);vector<int>cnt(size);
  for(auto&b:blocks){
   b.index.resize(C.n+1);
   b.orig.push_back(0);
  }
  for(int i=0;i<k;i++){
   self+=edge[i][i];
   for(int x:V[i]){
    auto&b=blocks[component[i]];
    b.index[x]=b.orig.size();b.orig.push_back(x);
   }
   for(size_t y=edge[i]._Find_first();y<size_t(k);y=edge[i]._Find_next(y))
    if(int a=component[i],b=component[y];a!=b&&!q[a][b])q[a][b]=true,++cnt[b];
  }
  for(int i=0;i<(int)W.size();i++){
   auto&b=blocks[component[i]];
   vector<int>w;for(int x:W[i])w.push_back(b.index[x]);
   b.requests.push_back(std::move(w));
  }
  for(int i=1;i<=C.n;i++){
   int x=C.A[i],y=C.B[i];auto&u=blocks[component[owner[x]]],&v=blocks[component[owner[y]]];
   u.p.push_back(u.index[x]);v.q.push_back(v.index[y]);
  }
  for(int i=0;i<size;i++)if(!cnt[i])order.push_back(i);
  for(size_t i=0;i<order.size();i++)for(size_t v=q[order[i]]._Find_first();v<size_t(size);v=q[order[i]]._Find_next(v))if(!--cnt[v])order.push_back(v);
  if(order.size()!=blocks.size())throw std::logic_error("old quotient condensation must be acyclic");
 }
 struct Result{
  bool found=false,complete=true;
  int largest=0,queried=0,components=0;
  vector<int>donors,w;
 };
 Result exact(int perComponent,const Bits&fixed={},double until=1e90)const{
  Result Z;Z.w={0};Z.components=size;
  for(int c:order){
   const auto&b=blocks[c];int n=b.orig.size()-1;
   Z.largest=std::max(Z.largest,n);
   if(double(std::clock())/CLOCKS_PER_SEC>=until){Z.complete=false;return Z;}
   if(b.requests.empty()){
    for(size_t i=1;i<b.p.size();i++)Z.w.push_back(b.orig[b.p[i]]);
    continue;
   }
   Chart K(b.p,b.q);Lift T(K,b.requests);Bits forbidden;
   for(int i=1;i<=n;i++)forbidden[i]=fixed[b.orig[i]];
   auto a=T.minimum(perComponent,forbidden,until);Z.queried+=a.query;
   if(!a.complete){Z.complete=false;return Z;}
   if(!a.found)return Z;
   for(int x:a.donors)Z.donors.push_back(b.orig[x]);
   for(int i=1;i<(int)a.physicalDraft.size();i++)Z.w.push_back(b.orig[a.physicalDraft[i]]);
  }
  Z.found=(Z.w.size()==size_t(C.n+1));
  if(!Z.found)throw std::logic_error("constructed SCC old-order draft preserves all actual names");
  return Z;
 }
};
inline bool oldValid(const Chart&C,const Words&W,const vector<int>&full,const Bits&H){
 if(full.size()!=size_t(C.n+1)||full[0])return false;
 vector<int>pos(C.n+1);
 for(int i=1;i<=C.n;i++){
  int x=full[i];if(x<1||x>C.n||pos[x])return false;pos[x]=i;
 }
 for(auto&w:W)for(size_t i=1;i<w.size();i++)if(pos[w[i]]!=pos[w[i-1]]+1)return false;
 for(int x=1;x<=C.n;x++)if(!H[x])for(int y=1;y<=C.n;y++)if(!H[y]&&C.a[x]<C.a[y]&&C.b[x]<C.b[y]&&pos[x]>=pos[y])return false;
 return true;
}
struct Isolate{
 const Graph&d;
 const Parts&P;
 const int n;
 struct Band{int lo=0,hi=0,c=-1;};
 vector<Band>bands;
 bool good=false;
 Isolate(const Graph&D,const Parts&X):d(D),P(X),n(D.n){
  for(int c=0;c<P.size;c++){
   const auto&q=P.blocks[c];int a=n+1,b=0;
   for(size_t i=1;i<q.orig.size();i++){int x=q.orig[i];a=std::min(a,d.j[x].l);b=std::max(b,d.j[x].r);}
   if(b-a+1!=int(q.orig.size())-1)return;
   bands.push_back({a,b,c});
  }
  std::sort(bands.begin(),bands.end(),[](auto a,auto b){return a.lo<b.lo;});
  int t=1;
  for(auto a:bands){
   if(a.lo!=t)return;
   t=a.hi+1;
  }
  if(t!=n+1)return;
  good=true;
 }
 struct Output {
  bool found=false,complete=true;
  int calls=0,wrongCalendar=0,soloChoices=0;
  vector<int>donors,w;
 };
 Output tryOne(int cap=1,double until=1e90)const{
  Output O;if(!good)return O;
  if(cap<0||cap>1)throw std::invalid_argument("one named repair per known date-isolated band in this probe");
  O.w={0};
  for(auto v:bands){
   const auto&part=P.blocks[v.c];Chart K(part.p,part.q);Lift F(K,part.requests);
   int count=part.orig.size()-1;bool have=false;
   vector<int>pick;int saved=0;long long win=LLONG_MIN;
   auto check=[&](int donor){
    Bits H;if(donor)H[donor]=true;++O.calls;
    auto trial=F.inspect(H,true);if(trial.kind)return;
    vector<int>full;
    for(size_t i=1;i<trial.word.size();i++)full.push_back(part.orig[trial.word[i]]);
    if(int(full.size())!=v.hi-v.lo+1)throw std::logic_error("one word-and-physical band clock");
    vector<int>where(n+1);
    for(int i=0;i<int(full.size());i++){int x=full[i];where[x]=v.lo+i;}
    for(int x:full){
     int t=where[x];
     if(t<d.j[x].l||t>d.j[x].r){++O.wrongCalendar;return;}
     for(int p:d.j[x].pre)if(where[p]&&where[p]>=t){++O.wrongCalendar;return;}
    }
    long long merit=0;for(size_t i=1;i<full.size();i++)merit+=d.arc(full[i-1],full[i]).s;
    ++O.soloChoices;
    if(!have||merit>win){have=true;win=merit;pick=std::move(full);saved=donor;}
   };
   check(0);
   if(!have&&cap)for(int i=1;i<=count;i++){
    if(double(std::clock())/CLOCKS_PER_SEC>=until){O.complete=false;return O;}
    check(i);
   }
   if(!have)return O;
   if(saved)O.donors.push_back(part.orig[saved]);
   O.w.insert(O.w.end(),pick.begin(),pick.end());
  }
  O.found=O.w.size()==size_t(n+1);
  return O;
 }
};
}
