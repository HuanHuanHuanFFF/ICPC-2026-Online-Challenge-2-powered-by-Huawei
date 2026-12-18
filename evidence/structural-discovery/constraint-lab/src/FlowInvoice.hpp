// A forbidden original orientation is a sink reachable only if every
// witnessed inversion on one budget-refund path were kept. Charge each
// path once. Multiple commodities spend a shared true signed credit.
#pragma once
#include "WeakInvoice.hpp"
#include "CalendarGeometry.hpp"
#include <queue>
namespace cutprice{
class FlowInvoice{
 public:
 using Rows=WeakInvoice::Rows;using Edge=WeakInvoice::Edge;using Bits=WeakInvoice::Bits;
 const WeakInvoice&W;const CalendarGeometry&G;const Graph&d;int n;
 explicit FlowInvoice(const WeakInvoice&X,const CalendarGeometry&C):W(X),G(C),d(X.d),n(X.n){
  if(&d!=&G.d)throw std::invalid_argument("flow invoice needs same original graph");
 }
 static constexpr L Inf=1LL<<59;
 struct Options{
  int mode=0,goods=12,trace=6000;bool windows=true,allReach=false,audit=false;
  std::function<bool()>stop;
  std::vector<Edge>ask; // actual task names and real original order
 };
 struct Path{L price=0;std::vector<int>p;}; // reference ranks, strictly increasing
 struct Outcome{
  bool computed=false,stopped=false,full=false,impossible=false,pathsComplete=true;
  int asked=0,used=0,selected=0,phases=0,longPaths=0,most=0;
  L current=0,raw=0,pairs=0,lower=0,paid=0,traceMoney=0,foregone=0;
  std::vector<Path>paths;
  std::vector<L>left;
  std::vector<std::tuple<int,int,L>>who;
 };
 Outcome solve(const std::vector<int>&cur,const Rows&M,const Options&o)const{
  if(int(M.size())!=n||o.mode<0||o.mode>2||o.goods<1||o.goods>512||o.trace<0||o.trace>100000)
   throw std::invalid_argument("bad conditional path debt domain");
  auto A=W.encode(cur);auto now=assess(d,cur);
  if(!WeakInvoice::subset(A,M)||now.badw||now.bade)
   throw std::invalid_argument("path debt needs current true geometry inside disclosed cap");
  Outcome R;R.current=R.raw=R.pairs=R.lower=now.C;
  auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  int D=n+1;auto real=[&](int i,int j){
   int x=W.p[i],y=W.p[j];return G.dist[x*D+y]>=0||(o.windows&&G.f[x]<=G.e[y]);
  };
  auto index=[&](int a,int b){return a*n+b;};
  std::vector<L>rem(n*n);Rows have(n);
  for(int i=0;i<n;i++){
   if(!(i&31)&&stop())return R; // no lower claim until all raw signed cells counted
   for(int j=M[i]._Find_first();j<n;j=M[i]._Find_next(j)){
    if(j<=i)throw std::invalid_argument("path debt cap is increasing by actual p");
    if(A[i][j]){
     if(real(i,j)){R.impossible=R.computed=R.full=true;return R;}
     rem[index(i,j)]=Inf;have[i].set(j);
    }else if(L c=W.debt(i,j);c<0){
     R.raw+=c;
     if(real(i,j))R.foregone-=c;
     else{R.pairs+=c;rem[index(i,j)]=-c;have[i].set(j);}
    }
   }
  }
  R.lower=R.pairs;R.computed=true;
  struct Good{int i,j;L value;};
  std::vector<Good>F;
  std::vector<Bits>check(n);
  auto note=[&](int i,int j){
   if(i>=j||check[i][j]||!M[i][j])return;
   check[i].set(j);L a=0;
   for(int k=have[i]._Find_first();k<j;k=have[i]._Find_next(k)){
    L z=std::min(rem[index(i,k)],rem[index(k,j)]);a=std::min(Inf,a+z);
   }
   F.push_back({i,j,a});
  };
  if(!o.ask.empty()){
   for(auto[x,y]:o.ask){
    if(x<1||x>n||y<1||y>n||W.at[x]>=W.at[y]||!real(W.at[x],W.at[y]))
     throw std::invalid_argument("path invoice asks for non-forced original precedence");
    note(W.at[x],W.at[y]);
   }
  }else if(o.allReach){
   for(int i=0;i<n;i++)for(int j=M[i]._Find_first();j<n;j=M[i]._Find_next(j))if(real(i,j))note(i,j);
  }else for(auto[x,y]:d.arcs)note(W.at[x],W.at[y]);
  R.asked=F.size();
  if(o.ask.empty())std::sort(F.begin(),F.end(),[&](auto&a,auto&b){
   if(a.value!=b.value)return o.mode==2?a.value<b.value:a.value>b.value;
   return std::tie(a.i,a.j)<std::tie(b.i,b.j);
  });
  if(int(F.size())>o.goods)F.resize(o.goods);R.selected=F.size();
  auto trace=[&](const std::vector<int>&p,L c){
   R.longPaths+=p.size()>3;R.most=std::max<int>(R.most,p.size()-1);
   if(o.audit&&int(R.paths.size())<o.trace){R.paths.push_back({c,p});R.traceMoney+=c;}
   else R.pathsComplete=false;
  };
  auto nudge=[&](int x,int y,L c){
   L&v=rem[index(x,y)];if(v==Inf)return;
   if(c<0||c>v)throw std::logic_error("shared original negative path credit spent twice");
   v-=c;
  };
  for(auto[i,j,ignored]:F){
   if(stop())break;
   L got=0;
   if(o.mode==1){
    for(int k=i+1;k<j;k++){
     L v=std::min(rem[index(i,k)],rem[index(k,j)]);
     if(v==Inf){R.impossible=true;break;}
     if(v>0){nudge(i,k,v);nudge(k,j,v);got+=v;trace({i,k,j},v);}
    }
   }else{
    struct E{int y=0,r=0;L f=0;};
    struct B{int i=0,j=0,k=0;L first=0;};
    std::vector<std::vector<E>>V(n);std::vector<B>use;
    for(int k=i;k<j;k++)for(int z=have[k]._Find_first();z<=j;z=have[k]._Find_next(z))if(L c=rem[index(k,z)]){
     int a=V[k].size(),b=V[z].size();V[k].push_back({z,b,c});V[z].push_back({k,a,0});use.push_back({k,z,a,c});
    }
    std::vector<int>level(n),it(n),q(n);
    auto bfs=[&](){
     std::fill(level.begin(),level.end(),-1);int a=0,b=0;q[b++]=i;level[i]=0;
     while(a<b){
      int x=q[a++];for(auto&z:V[x])if(z.f&&level[z.y]<0){level[z.y]=level[x]+1;q[b++]=z.y;}
     }
     return level[j]>=0;
    };
    auto push=[&](auto&&self,int x,L v)->L{
     if(x==j)return v;
     for(int&k=it[x];k<int(V[x].size());k++){
      auto&z=V[x][k];if(!z.f||level[z.y]!=level[x]+1)continue;
      if(L w=self(self,z.y,std::min(v,z.f));w){
       z.f-=w;V[z.y][z.r].f+=w;return w;
      }
     }
     return 0;
    };
    int takes=0;
    while(!stop()&&bfs()){
     ++R.phases;std::fill(it.begin(),it.end(),0);
     while(L v=push(push,i,Inf)){
      if(v==Inf){R.impossible=true;break;}
      got+=v;if(!(++takes&63)&&stop())break;
     }
     if(R.impossible)break;
    }
    if(!R.impossible&&got){
     std::vector<std::vector<std::pair<int,L>>>list(n);
     for(auto[u,v,k,init]:use)if(L s=init-V[u][k].f;s){
      nudge(u,v,s);list[u].emplace_back(v,s);
     }
     std::vector<int>it(n);L sum=0;
     while(sum<got){
      std::vector<int>p{i};
      L f=Inf;int u=i;
      while(u!=j){
       while(it[u]<int(list[u].size())&&!list[u][it[u]].second)++it[u];
       if(it[u]>=int(list[u].size()))throw std::logic_error("priced original path decomposition loses flow balance");
       auto[v,w]=list[u][it[u]];
       f=std::min(f,w);p.push_back(v);u=v;
      }
      for(int k=1;k<int(p.size());k++)list[p[k-1]][it[p[k-1]]].second-=f;
      trace(p,f);sum+=f;
     }
    }
   }
   if(R.impossible)break;
   R.used+=got>0;R.paid+=got;R.lower=R.pairs+R.paid;
   R.who.emplace_back(W.p[i],W.p[j],got);
  }
  R.full=!R.stopped&&!R.impossible;
  if(o.audit)R.left=std::move(rem);return R;
 }
 // Exactly one lost path edge forces a specific relative rotation
 // of its named participants; it does NOT assert actual adjacency.
 static std::vector<int> orbit(const Path&path,int missing){
  int n=path.p.size();if(missing<0||missing>=n-1)throw std::invalid_argument("bad paid path break");
  std::vector<int>z;z.reserve(n);
  for(int i=missing;i>=0;i--)z.push_back(path.p[i]);
  for(int i=n-1;i>missing;i--)z.push_back(path.p[i]);
  return z;
 }
};
} // namespace cutprice
