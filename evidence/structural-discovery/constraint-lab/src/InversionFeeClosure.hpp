// Signed original pair costs on the common-order cone of
// time-correct guides. Lock flips already used in a monotone
// p-oriented path. Two-open-edge triples yield binary clauses;
// a consistent variable-complement gauge reduces them to flow.
#pragma once
#include "CutPrice.hpp"
#include <queue>
#include <span>
namespace cutprice {
class InversionFeeClosure{
 public:
 const Graph&d;int n;
 explicit InversionFeeClosure(const Graph&D):d(D),n(D.n){}
 struct Literal{int x=0,y=0;bool reverse=true;};
 struct Clause{int x=0,y=0;uint8_t a=0,b=0;L key=0;};
 struct Pair{int x=0,y=0;L dc=0;};
 struct Option{
  int vars=24500,clauses=150000,mode=0;
  bool audit=false;std::function<bool()>stop;
  int activeL=0,activeR=-1; // optional closed interval in the base word
  // Nonnegative multipliers on original release/deadline constraints.
  // This changes the minimized true-C LOWER bound, not the scorer.
  std::span<const L>releasePrice,deadlinePrice;
  // Each entry demands the real directed immediate successor, at an
  // unspecified absolute slot. Repeated identical entries are harmless.
  std::vector<std::pair<int,int>>seams;
 };
 struct Outcome{
  bool computed=false,complete=false,impossible=false,stopped=false,capped=false;
  int framed=0,closed=0,variables=0,binary=0,retained=0,dropped=0,ambiguous=0,flowScale=1;
  int seamWords=0,seamEquations=0,seamAnchor=0,blockedX=0,blockedU=0,blockedV=0;
  L cheap=0,reach=0,equality=0,lower=0,flow=0,add=0,virtualShift=0;
  std::vector<Pair>pair;
  std::vector<Clause>kept;
  std::vector<Literal>required;
  std::vector<uint8_t>cut,half;
 };
 struct Gauge{
  std::vector<int>p;
  std::vector<uint8_t>to;
  explicit Gauge(int n):p(n,-1),to(n){}
  std::pair<int,int> root(int x){
   if(p[x]<0)return {x,0};
   auto [q,g]=root(p[x]);g^=to[x];p[x]=q;to[x]=g;return {q,g};
  }
  bool add(int x,int y,int c){
   auto[a,s]=root(x);auto[b,t]=root(y);
   if(a==b)return (s^t)==c;
   if(p[a]>p[b])std::swap(a,b),std::swap(s,t);
   p[a]+=p[b];p[b]=a;to[b]=s^t^c;return true;
  }
 };
 Outcome solve(const std::vector<int>&base,const std::vector<int>&current,
    const std::vector<std::vector<int>>&witness,std::span<const Literal>require,const Option&o)const{
  int activeR=o.activeR<0?n-1:o.activeR;
  if(n<1||n>500||int(base.size())!=n||int(current.size())!=n||witness.empty()||witness.size()>12||
     o.activeL<0||o.activeL>activeR||activeR>=n||
     (!o.releasePrice.empty()&&int(o.releasePrice.size())!=n+1)||
     (!o.deadlinePrice.empty()&&int(o.deadlinePrice.size())!=n+1)||
     o.vars<1||o.vars>125000||o.clauses<1||o.clauses>300000||o.mode<0||o.mode>4||o.seams.size()>24)
   throw std::invalid_argument("inversion fee cone dimensions");
  Outcome R;if(o.audit)R.required.assign(require.begin(),require.end());
  auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  auto positions=[&](const std::vector<int>&p){
   if(int(p.size())!=n)throw std::invalid_argument("bad available original fee word");
   std::vector<int>a(n+1,-1);
   for(int i=0;i<n;i++){
    int x=p[i];if(x<1||x>n||a[x]>=0)throw std::invalid_argument("fee cone needs true physical permutations");a[x]=i;
   }
   auto q=assess(d,p);if(q.badw||q.bade)throw std::invalid_argument("fee cone seed breaks original geometry");
   return a;
  };
  auto pos=positions(current),p0=positions(base);std::vector<std::bitset<N>>can(n+1);
  for(auto&w:witness){
   positions(w);std::bitset<N>past;for(int x:w){can[x]|=past;past.set(x);}
  }
  auto e=assess(d,current);std::vector<L>slope(n+1);
  if(!o.releasePrice.empty()||!o.deadlinePrice.empty())for(int x=1;x<=n;x++){
   L a=o.releasePrice.empty()?0:o.releasePrice[x],b=o.deadlinePrice.empty()?0:o.deadlinePrice[x];
   if(a<0||a>10000000000LL||b<0||b>10000000000LL)throw std::invalid_argument("date dual needs bounded nonnegative multipliers");
   R.virtualShift+=a*(d.lo[x]-pos[x])+b*(pos[x]-d.hi[x]);slope[x]=b-a;
  }
  L ref=e.C+R.virtualShift;R.cheap=R.reach=R.lower=ref;
  auto fee=[&](int i,int j){
   int x=base[i],y=base[j];return L(d.O[y])*d.P[x]-L(d.O[x])*d.P[y]+slope[x]-slope[y];
  };
  auto index=[&](int a,int b){return a*n+b;};
  // state 0=preserve p, 1=already flipped, -1=possible future.
  std::vector<int8_t>state(n*n,0);std::vector<std::bitset<N>>out(n),before(n);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
   int a=base[i],b=base[j];
   if(pos[a]>pos[b]){
    if(!can[a][b])throw std::invalid_argument("current word left the disclosed relative cone");
    state[index(i,j)]=1;out[pos[b]].set(pos[a]);
   }else if(!can[a][b]||i<o.activeL||j>activeR)out[pos[a]].set(pos[b]);
   else{state[index(i,j)]=-1;R.cheap+=std::min<L>(0,fee(i,j));++R.framed;}
  }
  R.lower=R.cheap;R.computed=true;
  for(int i=n-1;i>=0;i--){
   if(!(i&31)&&stop())return R;
   auto z=out[i];
   for(int j=z._Find_first();j<n;j=z._Find_next(j))if(!before[i][j]){
    before[i]|=before[j];before[i].set(j);
   }
  }
  std::vector<Pair>v;std::vector<int>id(n*n,-1);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(state[index(i,j)]<0){
   if(before[pos[base[i]]][pos[base[j]]]){state[index(i,j)]=0;++R.closed;}
   else{id[index(i,j)]=v.size();L C=fee(i,j);v.push_back({base[i],base[j],C});R.reach+=std::min<L>(0,C);}
  }
  R.lower=R.equality=R.reach;int m=v.size();R.variables=m;
  std::vector<int8_t>forced(m,-1);
  for(auto z:require){
   if(z.x<1||z.x>n||z.y<1||z.y>n||p0[z.x]>=p0[z.y])
    throw std::invalid_argument("required fee bit must use increasing p indices");
   int i=p0[z.x],j=p0[z.y],k=id[index(i,j)],sig=state[index(i,j)];
   if(k<0){if(sig!=int(z.reverse)){R.impossible=true;R.complete=true;return R;}}
   else if(forced[k]>=0&&forced[k]!=int(z.reverse)){R.impossible=true;R.complete=true;return R;}
   else forced[k]=z.reverse;
  }
  std::vector<Clause>seamClauses;
  if(!o.seams.empty()){
   std::vector<int>succ(n+1),pred(n+1);
   auto conflict=[&](int u,int v,int x=0){
    R.blockedU=u;R.blockedV=v;R.blockedX=x;R.impossible=R.complete=true;
   };
   for(auto[u,v]:o.seams){
    if(u<1||u>n||v<1||v>n||u==v)throw std::invalid_argument("bad original physical seam");
    if((succ[u]&&succ[u]!=v)||(pred[v]&&pred[v]!=u)){conflict(u,v);return R;}
    succ[u]=v;pred[v]=u;
   }
   int used=0,want=std::count_if(succ.begin(),succ.end(),[](int x){return x!=0;});
   for(int x=1;x<=n;x++)if(!pred[x]&&succ[x]){
    ++R.seamWords;int lo=0,hi=n-1,k=0;
    for(int y=x;y;y=succ[y],++k){
     lo=std::max(lo,d.lo[y]-k);hi=std::min(hi,d.hi[y]-k);
     if(lo>hi){conflict(x,succ[x],y);return R;}used+=succ[y]!=0;
    }
   }
   if(used!=want){conflict(0,0);return R;}
   // A term denotes the TRUE event "x is before y". Its value is
   // X_variable XOR bit, or the constant bit when id is negative.
   struct Term{int id=-1,bit=0;};
   auto term=[&](int x,int y){
    int i=p0[x],j=p0[y],f=i<j;
    int k=index(std::min(i,j),std::max(i,j));
    return Term{id[k],id[k]>=0?f:int(state[k])^f};
   };
   Gauge eq(m+1);constexpr L NoKey=std::numeric_limits<L>::max();
   auto force=[&](Term t,int v){return t.id<0?t.bit==v:eq.add(t.id,m,t.bit^v);};
   for(int i=0;i<m;i++)if(forced[i]>=0)eq.add(i,m,forced[i]);
   for(int u=1;u<=n;u++)if(int v=succ[u]){
    if(!force(term(u,v),1)){conflict(u,v);return R;}
    for(int x=1;x<=n;x++)if(x!=u&&x!=v){
     Term a=term(x,u),b=term(x,v);
     if(a.id<0||b.id<0){
      if(b.id<0)std::swap(a,b);
      if(!force(b,a.bit)){conflict(u,v,x);return R;}
     }else{
      int f=a.bit^b.bit;
      if(!eq.add(a.id,b.id,f)){conflict(u,v,x);return R;}
      seamClauses.push_back({a.id,b.id,0,uint8_t(f^1),NoKey});
      seamClauses.push_back({a.id,b.id,1,uint8_t(f),NoKey});
      ++R.seamEquations;
     }
    }
   }
   // Exact conditional price of JUST these equalities plus fixed
   // orientation. Every free parity component has only two states.
   auto[rt,b]=eq.root(m);std::vector<L>price(m+1);L c=ref;
   for(int i=0;i<m;i++){
    auto [r,s]=eq.root(i);L fee=v[i].dc;
    if(r==rt){forced[i]=s^b;c+=forced[i]*fee;++R.seamAnchor;}
    else{c+=s*fee;price[r]+=s?-fee:fee;}
   }
   for(L p:price)c+=std::min<L>(0,p);
   R.lower=R.equality=c;
  }
  if(!m){R.complete=true;return R;}
  if(m>o.vars){R.capped=true;return R;}
  std::vector<std::vector<int>>nb(n);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(id[index(i,j)]>=0)nb[i].push_back(j),nb[j].push_back(i);
  std::vector<Clause>C;
  int work=0,scanCap=std::max(o.clauses*12,150000);
  for(int x=0;x<n&&!R.capped;x++){
   auto&a=nb[x];
   for(int j=0;j<int(a.size())&&!R.capped;j++)for(int k=j+1;k<int(a.size());k++){
    if(++work>=scanCap){R.capped=true;break;}
    if((work&1023)==0&&stop())return R;
    int y=a[j],z=a[k];if(id[index(std::min(y,z),std::max(y,z))]>=0)continue;
    std::array<int,3>I{x,y,z};std::sort(I.begin(),I.end());auto[i,j0,k0]=I;
    int A=id[index(i,j0)],B=id[index(j0,k0)],D0=id[index(i,k0)];Clause t;
    if(A<0){
     int f=state[index(i,j0)];t={B,D0,uint8_t(f),uint8_t(f^1)};
    }else if(B<0){
     int f=state[index(j0,k0)];t={A,D0,uint8_t(f),uint8_t(f^1)};
    }else{
     int f=state[index(i,k0)]^1;t={A,B,uint8_t(f),uint8_t(f)};
    }
    // Rank by pressure of the forbidden alternatives on the
    // relaxed sign-optimum, keeping zero-cost constraints useful.
    L a0=t.a? -std::min<L>(0,v[t.x].dc):std::max<L>(0,v[t.x].dc);
    L b0=t.b? -std::min<L>(0,v[t.y].dc):std::max<L>(0,v[t.y].dc);
    if(o.mode==2)t.key=a0+b0;
    else if(o.mode==3)t.key=std::max(a0,b0);
    else t.key=std::min(a0,b0);
    if(int(C.size())>=o.clauses){R.capped=true;break;}
    C.push_back(t);
   }
  }
  // Hard gate equations are kept even if the optional order-triangle
  // work cap has been reached, and need not share a complement gauge.
  C.insert(C.end(),seamClauses.begin(),seamClauses.end());
  R.binary=C.size();
  std::sort(C.begin(),C.end(),[](auto&a,auto&b){return std::tie(a.key,a.x,a.y,a.a,a.b)>std::tie(b.key,b.x,b.y,b.a,b.b);});
  bool split=o.mode==4||!o.seams.empty();
  Gauge S(m);std::vector<Clause>adj;adj.reserve(C.size());
  if(split)adj=std::move(C);
  else for(auto c:C){
    int sign=1^c.a^c.b;
    if(o.mode==1&&sign)continue;
    if(S.add(c.x,c.y,sign))adj.push_back(c);
    else ++R.dropped;
   }
  R.retained=adj.size();
  if(o.audit){R.pair=v;R.kept=adj;}
  std::vector<uint8_t>flip(m);for(int i=0;i<m;i++)flip[i]=S.root(i).second;
  static constexpr L Inf=1LL<<59;
  R.flowScale=split?2:1;
  const int source=R.flowScale*m,target=source+1;
  struct Arc{L f=0;int v=0,r=0;};
  std::vector<std::vector<Arc>>G(target+1);
  auto add=[&](int a,int b,L z){int i=G[a].size(),j=G[b].size();G[a].push_back({z,b,j});G[b].push_back({0,a,i});};
  L baseCost=R.flowScale*ref;
  auto unary=[&](int i,L a){if(a<0){baseCost+=a;add(source,i,-a);}else if(a>0)add(i,target,a);};
  if(split){
   auto id=[&](int x,int v){return 2*x+v;};
   for(int i=0;i<m;i++){
    L a=v[i].dc;baseCost+=a;unary(id(i,1),a);unary(id(i,0),-a);
    if(forced[i]>=0){add(source,id(i,forced[i]),Inf);add(id(i,1-forced[i]),target,Inf);}
   }
   for(auto e:adj){
    add(id(e.x,e.a),id(e.y,1-e.b),Inf);
    add(id(e.y,e.b),id(e.x,1-e.a),Inf);
   }
  }else{
   for(int i=0;i<m;i++){
    L a=v[i].dc;if(flip[i]){baseCost+=a;a=-a;}
    unary(i,a);if(forced[i]>=0){if(forced[i]^flip[i])add(source,i,Inf);else add(i,target,Inf);}
   }
   for(auto e:adj){
    bool a=e.a^flip[e.x],b=e.b^flip[e.y];
    if(a==b)throw std::logic_error("signed fee closure contains non-implication");
    if(a)add(e.x,e.y,Inf);else add(e.y,e.x,Inf);
   }
  }
  std::vector<int>level(target+1),it(target+1),q(target+1);
  auto bfs=[&](){
   std::fill(level.begin(),level.end(),-1);int l=0,h=0;q[h++]=source;level[source]=0;
   while(l<h){int x=q[l++];for(auto&e:G[x])if(e.f&&level[e.v]<0){level[e.v]=level[x]+1;q[h++]=e.v;}}
   return level[target]>=0;
  };
  auto push=[&](auto&self,int x,L amt)->L{
   if(x==target)return amt;
   for(int&k=it[x];k<int(G[x].size());k++){auto&e=G[x][k];if(!e.f||level[e.v]!=level[x]+1)continue;
    if(L z=self(self,e.v,std::min(e.f,amt));z){e.f-=z;G[e.v][e.r].f+=z;return z;}
   }
   return 0;
  };
  int phase=0;bool closed=false;
  while(!stop()){
   if(!bfs()){closed=true;break;}
   std::fill(it.begin(),it.end(),0);
   while(L x=push(push,source,Inf)){
    R.flow+=x;
    if(R.flow>=Inf){R.impossible=true;R.complete=true;return R;}
    if(!(++phase&63)&&stop())break;
   }
  }
  // An interrupted flow is a feasible dual still giving a
  // valid lower bound. Missing clauses only relax the problem.
  L v0=baseCost+R.flow;if(split)v0=v0/2+(v0>0&&v0%2);
  R.lower=std::max(R.lower,v0);R.add=R.lower-R.cheap;
  R.complete=closed;
  if(o.audit&&closed){
   if(split){
    R.half.resize(m);for(int i=0;i<m;i++){
     int x=1+int(level[2*i+1]>=0)-int(level[2*i]>=0);R.half[i]=x;R.ambiguous+=x==1;
    }
    if(!R.ambiguous){R.cut.resize(m);for(int i=0;i<m;i++)R.cut[i]=R.half[i]/2;}
   }else{
    R.cut.resize(m);
    for(int i=0;i<m;i++)R.cut[i]=(level[i]>=0)^flip[i];
   }
  }
  return R;
 }
 // A flow assignment is not a schedule. A transitive, fully integral
 // tournament can be materialized; truth of the original windows,
 // precedence, requested seams and B is still checked.
 Candidate materialize(const std::vector<int>&base,const std::vector<int>&current,
       const Outcome&a,std::span<const std::pair<int,int>>seams={})const{
  if(!a.computed||!a.complete||a.impossible||a.ambiguous||
     a.cut.size()!=a.pair.size()||int(a.pair.size())!=a.variables)return {};
  std::vector<int>at(n+1),before(n+1);for(int i=0;i<n;i++)at[current[i]]=i;
  std::vector<std::bitset<N>>flip(n+1);
  for(int i=0;i<int(a.pair.size());i++)if(a.cut[i])flip[a.pair[i].x].set(a.pair[i].y);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
   int x=base[i],y=base[j];if(at[x]>at[y]||flip[x][y])++before[x];else ++before[y];
  }
  std::vector<int>w(n);
  for(int x=1;x<=n;x++){int j=before[x];if(w[j])return {};w[j]=x;at[x]=j;}
  for(auto[x,y]:seams)if(at[x]+1!=at[y])return {};
  auto e=assess(d,w);if(e.badw||e.bade)return {};
  return {std::move(w),e};
 }
};
} // namespace cutprice
