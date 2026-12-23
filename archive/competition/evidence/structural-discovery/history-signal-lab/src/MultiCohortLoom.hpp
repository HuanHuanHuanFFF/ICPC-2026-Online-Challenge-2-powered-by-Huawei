#pragma once
#include "CohortAdjacency.hpp"
#include "ClosedBandMenu.hpp"
namespace multico {
using cohortadj::Big;using cohortadj::INF;using cohortadj::ArcPrice;using tb::Graph;using tb::Root;using tb::i64;
using tb::vector;using stablecohort::Bits;using stablecohort::W;
struct Dock{int h=0,t=0,k=0;};
struct Request {Bits yes,no;};
struct Chart {
 bool complete=false,found=false;
 Big price=0;
 Bits selected;
 int labels=0,visits=0,jumps=0;
};
struct Whole {
 bool complete=false,found=false;
 W w;
 int parts=0,internal=0,portfolio=0;
};
struct Pick {
 bool complete=false,found=false;
 Big exactNominationAndExterior=0;
 Bits U,first;
 W w;
 int nodes=0,actualDConflicts=0,noTrueBody=0,charted=0,capped=0;
};
struct Drop {
 int x=0,y=0;
 uint8_t sx=0,sy=0;
};
struct Layout {
 const Graph&d;
 const Root&old;
 vector<Dock> dock;
 W target;
 vector<int> need,radix,phase,extra;
 Bits yes,no;
 int K=0,span=1;
 bool geometry=true;
 Layout(const Graph&g,const Root&P,vector<Dock>T,W R,Bits a={},Bits b={}):d(g),old(P),dock(std::move(T)),target(std::move(R)),need(d.n+1,-1),
  radix(dock.size()),phase(d.n+1),extra(d.n+1),yes(a),no(b){
  if(P.w.size()!=size_t(d.n+1)||target.size()!=size_t(d.n+1)||dock.empty()||dock.size()>8||yes[0]||no[0])throw std::invalid_argument("actual cohorts and a normalized reference rank required");
  int h0=-1,F=-1,right=0;
  for(int i=0;i<int(dock.size());i++){
   const auto p=dock[i];
   radix[i]=span;
   if(p.k<1||p.k>9||p.t<1||p.t<=right||p.t+p.k-1>d.n||p.h<0||p.h>d.n||span>400000/(p.k+1))
    throw std::invalid_argument("bounded nonoverlapping physical body widths and mixed radix");
   span*=p.k+1;
   int f=p.t-1-K;K+=p.k;right=p.t+p.k-1;
   if(f<0||f>p.h||(f==0)!=(p.h==0)||p.h<h0||f<F||(f==F&&p.h!=h0)||(p.h==h0&&f!=F))geometry=false;
   if(p.h>=0&&p.h<=d.n){
    if(need[p.h]!=-1&&need[p.h]!=p.h-f)geometry=false;
    need[p.h]=p.h-f;
    if(p.h)no[old.w[p.h]]=true;
   }
   h0=p.h;F=f;
  }
  if(K>d.n||F>d.n-K)geometry=false;
  for(int i=1;i<=d.n;i++){
   for(auto p:dock)if(p.h<i)++phase[i],extra[i]+=p.k;
   const int x=old.w[i],g=target[x];
   if(g<0){no[x]=true;continue;}
   if(g>=int(dock.size()))throw std::invalid_argument("one nominated physical cohort per native identity");
   const auto p=dock[g];if(d.j[x].r<p.t||d.j[x].l>p.t+p.k-1)no[x]=true;
  }
  if((yes&no).any())geometry=false;
 }
 int role(int x,const Bits&s)const{return s[x]?2*target[x]+1:2*phase[old.pos[x]];}
 Drop clash(const Bits&s)const{
  for(int x=1;x<=d.n;x++)for(int y:d.j[x].suc)if(role(x,s)>role(y,s))return {x,y,uint8_t(s[x]),uint8_t(s[y])};
  return {};
 }
 Chart solve(Request Q,const vector<Big>&fee,const ArcPrice&prices,int cap=380000,double until=1e90)const{
  if(fee.size()!=size_t(d.n+1)||cap<1)throw std::invalid_argument("exact exterior jump price and finite profile cap");
  Chart out;out.complete=true;
  Q.yes|=yes;Q.no|=no;
  if(!geometry||(Q.yes&Q.no).any())return out;
  const int n=d.n,m=dock.size();
  vector<int> used(span);
  for(int code=1;code<span;code++)for(int z=0;z<m;z++)used[code]+=(code/radix[z])%(dock[z].k+1);
  struct State{Big v;uint32_t code;int16_t p;int prev;};
  vector<State>A{{0,0,0,-1}};vector<std::unordered_map<int,int>>D(n+2);D[0][0]=0;
  for(int i=0;i<=n&&out.complete;i++)for(auto [key,idx]:D[i]){
   ++out.visits;
   if(!(out.visits&63)&&double(std::clock())/CLOCKS_PER_SEC>=until){out.complete=false;break;}
   const auto u=A[idx];int code=u.code,total=used[code];Big cost=u.v;
   for(int j=i+1;j<=n+1;j++){
    if(j>i+1){
     const int x=old.w[j-1],g=target[x];
     if(g<0||Q.no[x]||((code/radix[g])%(dock[g].k+1))==dock[g].k)break;
     ++total;code+=radix[g];cost+=fee[x];
    }
    Big v=cost;
    if(j<=n){
     const int x=old.w[j],p=j-total+extra[j];
     if(Q.yes[x]||(need[j]>=0&&need[j]!=total)||d.j[x].l>p||d.j[x].r<p)continue;
     if(i&&phase[j]==phase[i])v+=prices(old.w[i],x);
    }else if(code!=span-1)continue;
    ++out.jumps;
    auto z=D[j].find(code);
    if(z==D[j].end()){
     D[j][code]=A.size();A.push_back({v,uint32_t(code),int16_t(j),idx});
     if(int(A.size())>=cap){out.complete=false;break;}
    }else if(v<A[z->second].v)A[z->second].v=v,A[z->second].prev=idx;
   }
  }
  out.labels=A.size();
  auto it=D[n+1].find(span-1);if(it==D[n+1].end())return out;
  const auto id=it->second;out.price=A[id].v;out.found=true;
  for(int r=id;r>0;){
   int i=A[r].p,j=A[A[r].prev].p;
   for(int k=j+1;k<i;k++)out.selected[old.w[k]]=true;
   r=A[r].prev;
  }
  if(int(out.selected.count())!=K||(out.selected&Q.yes)!=Q.yes||(out.selected&Q.no).any())throw std::logic_error("true multiple cohort exterior chart reconstruction");
  return out;
 }
 Whole fill(const Bits&s,const vector<vector<std::pair<int,int>>>&seam={},double until=1.e90,int cap=85000)const{
  Whole Z;
  if(!geometry||(s&yes)!=yes||(s&no).any()||clash(s).x){Z.complete=true;return Z;}
  const int m=dock.size();
  if(!seam.empty()&&seam.size()!=size_t(m))throw std::invalid_argument("named requested original seam groups");
  vector<W>member(m),out(m+1);
  for(int i=1;i<=d.n;i++){
   const int x=old.w[i],g=target[x];
   if(s[x])member[g].push_back(x);else out[phase[i]].push_back(x);
  }
  vector<vector<W>>parts;
  W p{0},cuts{0};
  const auto add=[&](vector<W>V){
   if(V.empty())return;
   p.insert(p.end(),V[0].begin(),V[0].end());cuts.push_back(p.size()-1);parts.push_back(std::move(V));
  };
  for(int j=0;j<m;j++){
   if(!out[j].empty())add({out[j]});
   if(int(p.size())!=dock[j].t||int(member[j].size())!=dock[j].k){Z.complete=true;return Z;}
   flextrain::Group G(d,member[j]);
   if(G.start[dock[j].t]<0){Z.complete=true;return Z;}
   if(!seam.empty())for(auto[x,y]:seam[j])if(!G.lock(x,y)){Z.complete=true;return Z;}
   // Only known actual physical start matters at this scoped fill.
   auto E=G.epoch[G.start[dock[j].t]];G.epoch={std::move(E)};G.start[dock[j].t]=0;
   flextrain::Work J;J.until=until;J.bCap=cap;
   if(!G.build(d,nullptr,J))return Z;
   const auto&link=G.at(dock[j].t);if(link.empty()){Z.complete=true;return Z;}
   vector<W>V;for(auto a:link)V.push_back(G.decode(a.body));Z.internal+=V.size();
   add(std::move(V));
  }
  if(!out.back().empty())add({out.back()});
  Root r(d,p);const int n=d.n;
  for(int x=1;x<=n;x++){
   if(r.pos[x]<d.j[x].l||r.pos[x]>d.j[x].r){Z.complete=true;return Z;}
   for(int y:d.j[x].pre)if(r.pos[y]>=r.pos[x])throw std::logic_error("multiple cohort split missed original hard edge");
  }
  closedband::Menu R(d,r,r,cuts);
  for(int i=0;i<int(parts.size());i++)for(auto&w:parts[i])if(!R.add(i,w))throw std::logic_error("live named cohort options have same legal actual physical scope");
  auto F=R.exact(cap,until);Z.complete=F.complete;Z.found=F.found;Z.w=std::move(F.w);Z.parts=parts.size();Z.portfolio=F.labels;
  return Z;
 }
 Pick choose(Request ask,const vector<Big>&prices,const ArcPrice&seams,const vector<vector<std::pair<int,int>>>&literal={},int branches=120,int cap=380000,double until=1e90)const{
  Pick R;
  struct Rank {Request w;Chart x;uint32_t j;};
  auto cmp=[](const Rank&a,const Rank&b){return std::pair(a.x.price,a.j)>std::pair(b.x.price,b.j);};
  std::priority_queue<Rank,vector<Rank>,decltype(cmp)> queue(cmp);
  int count=0;bool interrupted=false;
  auto add=[&](Request w){
   if(interrupted)return;
   auto g=solve(w,prices,seams,cap,until);++R.charted;
   if(!g.complete){++R.capped;interrupted=true;return;}
   if(g.found)queue.push({w,std::move(g),uint32_t(count++)});
  };
  add(ask);
  while(!queue.empty()&&!interrupted){
   if(++R.nodes>branches||double(std::clock())/CLOCKS_PER_SEC>=until)return R;
   auto e=queue.top();queue.pop();const auto&u=e.x.selected;
   if(R.nodes==1)R.first=u;
   const auto cause=clash(u);
   if(cause.x){
    ++R.actualDConflicts;
    auto a=e.w,b=e.w;const auto [x,y,xx,yy]=cause;
    (xx?a.no:a.yes)[x]=true;(xx?b.yes:b.no)[x]=true;(yy?b.no:b.yes)[y]=true;
    add(a);add(b);continue;
   }
   auto w=fill(u,literal,until,cap);
   if(!w.complete)return R;
   if(w.found){
    R.complete=R.found=true;R.U=u;R.w=std::move(w.w);R.exactNominationAndExterior=e.x.price;return R;
   }
   ++R.noTrueBody;
   // Entire real membership has no full body with actual B; same K_j,
   // unique target per name, so any other true scope loses ≥one member.
   auto a=e.w;
   for(int x=1;x<=d.n;x++)if(u[x]&&!a.yes[x]&&!yes[x]){
    auto b=a;b.no[x]=true;add(b);a.yes[x]=true;
   }
  }
  R.complete=!interrupted;return R;
 }
};
}
