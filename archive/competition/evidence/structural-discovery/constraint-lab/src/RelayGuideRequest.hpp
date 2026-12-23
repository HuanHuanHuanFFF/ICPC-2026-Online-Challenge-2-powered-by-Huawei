// Ask the original geometry for one NEW signed relative motion
// after an actual proof that the present inventory cannot repay.
#pragma once
#include "RelayTransport.hpp"
#include "MultiGuideCalendar.hpp"
#include <queue>
namespace cutprice {
class RelayGuideRequest{
 public:
 const CalendarGeometry&G;const Graph&d;int n;
 explicit RelayGuideRequest(const CalendarGeometry&C):G(C),d(C.d),n(C.n){}
 struct Probe{
  int code=0; // 1 cycle, 2 propagated empty, 3 closed-window Hall
  std::vector<int>p;
 };
 Probe one(int u,int v,std::span<const int>earlier,bool favorFee=false)const{
  if(u<1||u>n||v<1||v>n||u==v||(!earlier.empty()&&int(earlier.size())!=n))
   throw std::invalid_argument("bad original relative guide request");
  Probe R;const int D=n+1;
  if(G.dist[v*D+u]>=0){R.code=1;return R;}
  std::vector<int>l=G.e,h=G.f,at(n+1),next(n+1),head(n+1);
  for(int i=0;i<n;i++)if(!earlier.empty()){
   int x=earlier[i];if(x<1||x>n)throw std::invalid_argument("bad time-correct drift guide");
   at[x]=i;
  }
  for(int x=1;x<=n;x++){
   if(G.dist[v*D+x]>=0)l[x]=std::max(l[x],G.e[u]+1+G.dist[v*D+x]);
   if(G.dist[x*D+u]>=0)h[x]=std::min(h[x],G.f[v]-1-G.dist[x*D+u]);
   if(l[x]>h[x]){R.code=2;return R;}
   next[x]=head[l[x]];head[l[x]]=x;
  }
  using Item=std::tuple<int,double,int>;
  std::priority_queue<Item,std::vector<Item>,std::greater<Item>>todo;
  for(int j=0;j<n;j++){
   for(int x=head[j];x;x=next[x])todo.emplace(h[x],favorFee?double(d.O[x])/d.P[x]:double(at[x]),x);
   if(todo.empty()||std::get<0>(todo.top())<j){R.code=3;R.p.clear();return R;}
   R.p.push_back(std::get<2>(todo.top()));todo.pop();
  }
  auto e=assess(d,R.p);
  if(e.badw||e.bade||std::find(R.p.begin(),R.p.end(),u)>=std::find(R.p.begin(),R.p.end(),v))
   throw std::logic_error("single original relative portal produced wrong geometric word");
  return R;
 }
};
class ReactiveRelay{
 public:
 const Graph&d;int n;
 explicit ReactiveRelay(const Graph&D):d(D),n(D.n){}
 struct Option{
  int mode=0,tries=11,birth=2,batchWidth=0;
  bool raw=true,feeTier=false,bundle=false,nearFail=false,horizon=false,ignoreCore=false;
  double limit=0.;
  std::function<bool()>stop;
  std::function<double()>elapsed;
 };
 struct Result{
  bool seen=false,stopped=false,direct=false;int requested=0,cycle=0,date=0,hall=0,known=0,guide=0,post=0,postMixed=0,
    negativeFail=0,boundedDebt=0,cores=0,coreCuts=0,coreSkip=0,mostTogether=0;
  L cap=0,deficit=0,failedFee=0,remaining=0,nominal=0;
  Candidate best,bestDirect;std::vector<Candidate>seeds;
  std::vector<std::pair<int,int>>edges;
  std::vector<std::vector<int>>born;
 };
 Result run(const std::vector<int>&p,const std::vector<std::vector<int>>&past,const Option&o)const{
  if(o.mode<0||o.mode>2||o.tries<1||o.tries>48||o.birth<1||o.birth>4||o.batchWidth<0||o.batchWidth>8)
   throw std::invalid_argument("bad relay debt guide policy");
  auto root=assess(d,p);if(!root.valid)throw std::invalid_argument("reactive relay needs true legal earlier root");
  Result R;R.best={p,root};R.cap=o.feeTier?root.C:d.B;
  auto now=[&](){return o.elapsed?o.elapsed():0.;};
  auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  auto rel=[&](double f){return now()+std::max(.004,f*(o.limit-now()));};
  RelayTransport X(d);RelayTransport::Option g;
  double first=rel(.32);
  g.raw=o.raw;g.receipt=true;g.rounds=4;g.beam=6;g.work=16000;g.feeCap=R.cap;g.horizon=o.horizon;
  g.stop=[&](){return stop()||(o.elapsed&&now()>=first);};
  auto a=X.generate(p,past,g);
  auto put=[&](const auto&u){
   for(auto&w:u.seeds){
    R.seeds.push_back(w);
    if(!R.seen||w.e.score>R.best.e.score+1.e-13){R.seen=true;R.best=w;}
   }
  };
  put(a);R.deficit=a.deficit;R.failedFee=a.failedFee;R.remaining=a.unused;R.negativeFail=a.negativeFail;R.boundedDebt=a.boundedDebt;
  if(!a.deficit||a.failure.empty()||stop())return R;
  if(a.failedFee+a.unused-R.cap!=a.deficit)throw std::logic_error("true budget certificate and repair request diverged");
  CalendarGeometry G(d);RelayGuideRequest Req(G);
  std::vector<int>at(n+1);for(int i=0;i<n;i++)at[a.failure[i]]=i;
  std::vector<std::bitset<N>>available(n+1);
  for(auto&w:a.witnesses){
   std::bitset<N>passed;
   for(int x:w){available[x]|=passed;passed.set(x);}
  }
  struct Choice{int u=0,v=0;L credit=0;double rank=0.;};
  std::vector<Choice>pool;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
   int u=p[i],v=p[j];
   if(at[u]>at[v]||G.dist[u*(n+1)+v]>=0||G.e[v]>=G.f[u])continue;
   L debit=L(d.O[v])*d.P[u]-L(d.O[u])*d.P[v];bool fresh=!available[u][v];
   if((o.mode!=1&&(!fresh||debit>=0))||(o.mode==1&&fresh&&debit<0))continue;
   double z=std::log1p(std::abs(double(debit)))-.005*std::abs(at[u]-at[v]);
   // Cheap raw signed credit, or a similarly strong but
   // not-repaying target for a matched geometry-construction sham.
   pool.push_back({v,u,-debit,z});
  }
  std::sort(pool.begin(),pool.end(),[](const Choice&a,const Choice&b){
   if(a.rank!=b.rank)return a.rank>b.rank;
   return std::tie(a.u,a.v)<std::tie(b.u,b.v);
  });
  std::set<std::vector<int>>known{p};
  for(auto&w:past)known.insert(w);for(auto&w:a.witnesses)known.insert(w);
  std::vector<std::bitset<N>>stock(n+1);
  for(auto&w:known)for(int i=1;i<n;i++)stock[w[i-1]].set(w[i]);
  double next=rel(.26);
  auto expire=[&](){return stop()||R.requested>=o.tries||R.guide>=o.birth||(o.elapsed&&now()>=next);};
  auto reject=[&](int c){if(c==1)++R.cycle;else if(c==2)++R.date;else if(c==3)++R.hall;};
  auto birth=[&](std::vector<int>w,const std::vector<int>&wish){
   if(!known.insert(w).second){++R.known;return false;}
   auto out=assess(d,w);bool novel=false;
   for(int i=1;i<n;i++)novel|=!stock[w[i-1]][w[i]];
   if(out.valid&&out.C<=R.cap&&novel&&(!R.direct||out.score>R.bestDirect.e.score)){
    R.direct=true;R.bestDirect={w,out};
    if(o.mode!=2){if(!R.seen||out.score>R.best.e.score){R.seen=true;R.best=R.bestDirect;}
      R.seeds.push_back(R.bestDirect);
    }
   }
   L fee=0;for(int j:wish){auto&z=pool[j];R.edges.emplace_back(z.u,z.v);fee+=z.credit;}
   R.nominal=std::max(R.nominal,fee);R.mostTogether=std::max<int>(R.mostTogether,wish.size());
   R.born.push_back(std::move(w));++R.guide;return true;
  };
  if(!o.batchWidth){
   for(int i=0;i<int(pool.size())&&!expire();i++){
    auto z=pool[i];++R.requested;auto b=Req.one(z.u,z.v,o.nearFail?a.failure:p);
    if(b.code){reject(b.code);continue;}
    birth(std::move(b.p),{i});
   }
  }else{
   MultiGuideCalendar Batch(G);
   std::vector<int>keep,backupIds;std::vector<int>backup;
   std::vector<std::vector<int>>clauses;
   L backupFee=0;
   auto value=[&](const std::vector<int>&v){L q=0;for(int i:v)q+=pool[i].credit;return q;};
   auto run=[&](const std::vector<int>&v){
    for(auto&z:clauses)if(std::includes(v.begin(),v.end(),z.begin(),z.end())){
     ++R.coreSkip;MultiGuideCalendar::Solve b;b.code=5;
     for(int j=0;j<int(v.size());j++)if(std::binary_search(z.begin(),z.end(),v[j]))b.core|=1u<<j;
     return b;
    }
    ++R.requested;std::vector<std::pair<int,int>>request;
    for(int j:v)request.emplace_back(pool[j].u,pool[j].v);
    auto b=Batch.run(request,o.nearFail?a.failure:p,expire);
    if(b.code==4)return b;
    if(b.code){
     reject(b.code);if(b.core){
      ++R.cores;std::vector<int>z;
      for(int i=0;i<int(v.size());i++)if(b.core>>i&1)z.push_back(v[i]);
      clauses.push_back(std::move(z));
     }
    }
    return b;
   };
   for(int i=0;i<int(pool.size())&&!expire();i++){
    auto k=keep;
    if(int(k.size())==o.batchWidth){
     auto z=std::min_element(k.begin(),k.end(),[&](int x,int y){return pool[x].credit<pool[y].credit;});
     if(pool[*z].credit>=pool[i].credit)continue;
     k.erase(z);
    }
    k.push_back(i);auto u=run(k);
    if(u.code&&u.code!=4&&u.core&&!o.ignoreCore){
     std::vector<int>mayDrop;
     for(int j=0;j+1<int(k.size());j++)if(u.core>>j&1)mayDrop.push_back(j);
     std::stable_sort(mayDrop.begin(),mayDrop.end(),[&](int x,int y){return pool[k[x]].credit<pool[k[y]].credit;});
     for(int x:mayDrop){
      if(expire())break;
      auto z=k;z.erase(z.begin()+x);
      if(value(z)<value(keep))continue;
      auto b=run(z);
      if(!b.code){u=std::move(b);k=std::move(z);++R.coreCuts;break;}
     }
    }
    if(u.code)continue;
    keep=k;L nominal=value(k);
    if(backup.empty()||nominal>backupFee){backup=u.p;backupIds=k;backupFee=nominal;}
    if(nominal>=a.deficit&&birth(std::move(u.p),k)){keep.clear();backup.clear();backupIds.clear();backupFee=0;}
   }
   if(!backup.empty()&&R.guide<o.birth&&!stop())birth(std::move(backup),backupIds);
  }
  if(stop())return R;
  std::vector<std::vector<int>>final;if(o.mode!=2)final=R.born;
  final.insert(final.end(),a.witnesses.begin(),a.witnesses.end());
  final.insert(final.end(),past.begin(),past.end());
  g.raw=false;g.rounds=12;g.beam=9;g.work=41000;g.bundle=o.bundle;g.receipt=false;g.stop=stop;
  auto b=X.generate(p,final,g);put(b);R.post=b.admitted;R.postMixed=b.mixedValid;
  return R;
 }
};
} // namespace cutprice
