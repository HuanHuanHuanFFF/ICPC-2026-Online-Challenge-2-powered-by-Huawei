// Original raw gates selected as co-users of a scarce outside-rank relay.
// The exact multi-lock assignment residual is deliberately NOT a successor
// cycle and does not certify actual DAG/budget until the full word is read.
#pragma once
#include "SlotJointSensitivity.hpp"
#include "FacePortfolio.hpp"
namespace cutprice {
class JointHallGrow{
 public:
 using Fix=SlotJointSensitivity::Fix;
 using Bound=CalendarGeometry::Bound;
 const CalendarGeometry&g;const Graph&d;const std::vector<int>&p;int n;
 const std::vector<std::vector<int>>&prior;
 JointHallGrow(const CalendarGeometry&c,const std::vector<int>&p0,const std::vector<std::vector<int>>&a):g(c),d(g.d),p(p0),n(d.n),prior(a){}
 struct Gate{int u,v,t;double val;L credit=0;};
 struct Opts{int mode=1,gates=16,pairs=40,faces=6,full=5;double minSpan=0;bool mixedPairs=false;const std::vector<Gate>* explicitGates=nullptr;std::function<bool()>stop;};
 struct Work{int raw=0,gates=0,initial=0,asked=0,pairs=0,shared=0,borrowed=0,face=0,conditional=0,
  stronger=0,rediscovered=0,DAG=0,over=0,minted=0,scored=0,stored=0,mass=0,stopped=0;L cost=0;};
 struct Result{Candidate a,cold;Work w;bool any=false;std::vector<Candidate>seeds;};
 static std::vector<Bound> dates(const std::vector<Fix>&q){
  std::vector<Bound>r;for(auto [x,t]:q)r.push_back({x,t,t});return r;
 }
 static std::vector<Fix> ticket(Gate a){return {{a.u,a.t},{a.v,a.t+1}};}
 Result solve(const Opts&o){
  Result out;auto base=assess(d,p);out.a={p,base};if(!base.valid)throw std::invalid_argument("joint gate grow needs legal root");
  auto&w=out.w;auto stop=[&](){if(o.stop&&o.stop()){w.stopped=1;return true;}return false;};
  if(stop())return out;
  SparseSlotRepair stock(g,p,prior);auto range=stock.window({},false);
  SlotSensitivity S(p,[&](int j,int t){
   int x=p[j];if(t<range.lo[x]||t>range.hi[x]||(range.owner[t]&&range.owner[t]!=x))return SlotSensitivity::INF;
   return L(!stock.stock[x][t]);
  });SlotJointSensitivity J(S);
  std::vector<int>at(n+1);for(int i=0;i<n;i++)at[p[i]]=i;
  auto id=[&](int a){return a<0||a>=n?0:p[a];};
  auto e=[&](int x,int y){return double(d.s(x,y))/std::max<L>(1,base.G)-2.e-6*d.r(x,y);};
  std::vector<Gate>raw;if(o.explicitGates)raw=*o.explicitGates;
  if(!o.explicitGates)for(int u=1;u<=n&&!stop();u++)for(int v=1;v<=n;v++){
   if(u==v||at[u]+1==at[v]||g.dist[v*(n+1)+u]>=0||g.dist[u*(n+1)+v]>1||std::abs(at[u]-at[v])<o.minSpan)continue;
   int a=std::max(g.e[u],g.e[v]-1),b=std::min(g.f[u],g.f[v]-1);if(a>b)continue;
   double q=e(u,v);if(q<.22*(e(u,id(at[u]+1))+e(id(at[v]-1),v)))continue;
   int A=at[u],B=at[v]-1,mid=(A+B)/2;
   std::array<int,3>seam{{std::clamp(A,a,b),std::clamp(B,a,b),std::clamp(mid,a,b)}};
   std::sort(seam.begin(),seam.end());int last=-1;
   for(int s:seam){
    if(s==last)continue;last=s;
    if(S.cost[A*n+s]==SlotSensitivity::INF||S.cost[at[v]*n+s+1]==SlotSensitivity::INF)continue;
    double val=q-.60*e(id(s),id(s+1))+.25*(e(id(s-1),u)+e(v,id(s+2)))-.00018*(std::abs(s-A)+std::abs(s-B))/n;
    raw.push_back({u,v,s,val});
   }
  }
  w.raw=raw.size();if(stop()||raw.empty())return out;
  int keep=std::min<int>(raw.size(),10*o.gates);
  auto byGate=[](const auto&a,const auto&b){return a.val!=b.val?a.val>b.val:std::tie(a.u,a.v,a.t)<std::tie(b.u,b.v,b.t);};
  if(o.mixedPairs){
   std::vector<Gate>A,B;for(auto q:raw)(q.credit>0?A:B).push_back(q);
   for(auto*t:{&A,&B}){
    int k=std::min<int>(t->size(),keep);std::partial_sort(t->begin(),t->begin()+k,t->end(),byGate);t->resize(k);
   }
   raw.clear();
   for(int i=0;i<int(std::max(A.size(),B.size()));i++){
    if(i<int(A.size()))raw.push_back(A[i]);if(i<int(B.size()))raw.push_back(B[i]);
   }
  }else{std::partial_sort(raw.begin(),raw.begin()+keep,raw.end(),byGate);raw.resize(keep);}
  std::set<std::vector<int>>seen;
  auto emit=[&](const Candidate&q,int type){
   if(q.p==p)return;
   if(q.e.badw||q.e.bade){++w.DAG;return;}
   if(!q.e.valid){++w.over;return;}
   if(!seen.insert(q.p).second){if(type>0)++w.rediscovered;return;}++w.scored;
   if(type>0)++w.minted;
   bool off=false;for(int j=0;j<n;j++)off|=!stock.stock[q.p[j]][j];
   if(!off)return;
   out.seeds.push_back(q);++w.stored;
   if(!out.any||q.e.score>out.cold.e.score){out.any=true;out.cold=q;}
   if(q.e.score>out.a.e.score){out.a=q;++w.stronger;}
  };
  auto resolve=[&](const std::vector<Fix>&gate,const std::vector<int>&q,int type,bool singleFace=false){
   const auto b=dates(gate);Candidate first{q,assess(d,q)};emit(first,type);
   std::vector<int>word=q;bool calendarAll=true;auto tight=stock.window(b,false);
   if(!tight.ok)return;
   for(int j=0;j<n;j++)calendarAll&=j>=tight.lo[q[j]]&&j<=tight.hi[q[j]];
   if((!calendarAll||first.e.bade)&&(type>0||singleFace)&&!stop()&&w.conditional<o.full){
    ++w.conditional;SparseSlotRepair::Opts k;k.maxNovel=18;k.stop=o.stop;
    auto a=stock.solve(b,k);if(a.possible){word=a.words;emit({word,assess(d,word)},type);}
    else return;
   }else if(!calendarAll)return;
   if((type==0&&!singleFace)||stop()||w.face>=o.faces)return;
   NoveltyFace A(stock,word);NoveltyFace::Opts k;k.maxGroup=9;k.maxEnum=10000;k.labels=18;k.stop=o.stop;
   auto z=A.solve(b,k);
   if(z.ok&&z.nontrivial&&!stop()){
    ++w.face;FacePortfolio G(d,word,z);FacePortfolio::Opts v;v.maxTables=32000;v.perGroup=18;v.states=5000;v.packs=6;v.stop=o.stop;auto end=G.solve(v);
    if(end.seen)emit(end.best,type);for(const auto&f:end.pack)emit(f.p,type);
   }
  };
  struct Ex{Gate g;SlotJointSensitivity::Result q;};
  std::vector<Ex>Q;
  std::vector<int>touched(d.n+1);
  for(auto a:raw){
   if(stop()||w.gates>=o.gates)break;
   if(touched[a.u]>=3||touched[a.v]>=3)continue;
   auto b=ticket(a);if(!g.contains(dates(b)))continue;
   ++w.gates;++touched[a.u];++touched[a.v];auto s=J.solve(b,o.stop);w.cost+=s.visits;
   if(!s.possible)continue;
   ++w.initial;resolve(b,s.word,0,o.mode==3);Q.push_back({a,std::move(s)});
  }
  if(o.mode==0||o.mode==3||stop())return out;
  struct Combo{int a,b;int hit;double val;};
  std::vector<Combo>pairs;
  for(int i=0;i<int(Q.size());i++)for(int j=i+1;j<int(Q.size());j++){
   auto a=Q[i].g,b=Q[j].g;if(std::abs(a.t-b.t)<2||a.u==b.u||a.u==b.v||a.v==b.u||a.v==b.v)continue;
   if(o.mixedPairs&&bool(a.credit)==bool(b.credit))continue;
   if(!Q[i].q.added||!Q[j].q.added){if(o.mode==1)continue;}
   auto present=[&](const auto&x,const Gate&y){return int(x[y.t]==y.u)+int(x[y.t+1]==y.v);};
   int q=std::max(present(Q[i].q.word,b),present(Q[j].q.word,a));
   auto range=[&](const auto&x,const Gate&y){return int(x[y.t]!=p[y.t])+int(x[y.t+1]!=p[y.t+1]);};
   if(!q)q=-1+std::max(range(Q[i].q.word,b),range(Q[j].q.word,a));
   double v=a.val+b.val+.0007*q-.00018*(Q[i].q.added+Q[j].q.added);
   pairs.push_back({i,j,q,v});
  }
  std::sort(pairs.begin(),pairs.end(),[](const auto&a,const auto&b){return a.val>b.val;});
  for(auto z:pairs){
   if(stop()||w.asked>=o.pairs)break;const auto&A=Q[z.a],&B=Q[z.b];
   auto a=ticket(A.g),b=ticket(B.g);a.insert(a.end(),b.begin(),b.end());
   if(!g.contains(dates(a)))continue;++w.asked;
   auto c=J.solve(a,o.stop);w.cost+=c.visits;if(!c.possible)continue;
   ++w.pairs;L sum=A.q.added+B.q.added;
   if(c.added<sum){++w.shared;w.borrowed+=sum-c.added;}
   if(o.mode==1&&c.added>=sum)continue;
   w.mass+=c.added;resolve(a,c.word,1);
  }
  return out;
 }
};
} //namespace cutprice
