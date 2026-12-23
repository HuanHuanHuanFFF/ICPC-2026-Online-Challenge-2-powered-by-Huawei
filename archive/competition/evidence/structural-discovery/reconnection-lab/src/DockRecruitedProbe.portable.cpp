#include <bits/stdc++.h>
namespace ownedprobe{
using std::vector;using ll=long long;
struct Input{
 int n=0;ll L=0,B=0,Cbase=0;int Q=0;vector<int> O,P,lo,hi,S,R;vector<std::pair<int,int>> arcs;
 static int milli(const std::string& s){size_t dot=s.find('.');std::string a=s.substr(0,dot),b=dot==s.npos?"":s.substr(dot+1);if(b.size()>3)throw std::runtime_error("precision");while(b.size()<3)b+='0';return std::stoi(a)*1000+std::stoi(b);}
 void load(std::istream& f){if(!(f>>n>>L>>B)||n<1||n>500||B<1)throw std::runtime_error("header");int m;O.assign(n+1,0);P=lo=hi=O;S.assign((n+1)*(n+1),0);R=S;
 for(int i=1;i<=n;++i){std::string q;int v;f>>q>>O[i]>>P[i]>>v;Q+=milli(q);Cbase+=L*P[i]+1LL*v*O[i];}
 for(auto p:{&S,&R})for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){std::string w;f>>w;(*p)[i*(n+1)+j]=milli(w);}
 f>>m;while(m--){int x,y;f>>x>>y;arcs.push_back({x,y});}for(int i=1;i<=n;++i)f>>lo[i]>>hi[i];if(!f)throw std::runtime_error("input");}
 int at(const vector<int>& table,int x,int y)const{return table[x*(n+1)+y];}
};
struct Value{int reason=0,g=0,e=0;ll c=0;double val(const Input&d)const{if(reason)return 0.;double den=d.Q+100000.*(d.n-1);return (den?100.*g/den:100.)*std::exp(-double(c)/d.B-.000002*e);}};
inline Value full(const Input&d,const vector<int>&a){Value v{};v.g=d.Q;v.c=d.Cbase;ll o=0;int prev=0;vector<int>pos(d.n+1);
 for(int j=0;j<d.n;++j){int x=a[j];if(x<1||x>d.n||pos[x]){v.reason=1;return v;}pos[x]=j+1;
 v.c+=o*d.P[x];o+=d.O[x];v.g+=d.at(d.S,prev,x);v.e+=d.at(d.R,prev,x);if(pos[x]<d.lo[x]||pos[x]>d.hi[x])v.reason=2;prev=x;}
 for(auto [x,y]:d.arcs)if(pos[x]>=pos[y])v.reason=3;if(v.c>d.B)v.reason=4;return v;}
}
#include <bitset>
namespace coupled_dock {
using I=long long;constexpr I neg=-(1LL<<56), inf=(1LL<<59);
using Matrix=std::vector<std::vector<I>>;
using Bit=std::bitset<501>;
using Range=std::pair<int,int>;
struct Matching{bool ok=false,stop=false;I value=neg;std::vector<int> to;std::vector<I> row,col;};
// Exact maximum of a genuinely two-dimensional assignment. Blocked entries have neg value.
template<class Stop>
Matching match(const Matrix& M,Stop stop){
 const int n=M.size();Matching r;r.to.resize(n,-1);if(!n){r.ok=true;r.value=0;return r;}
 std::vector<I>u(n+1),v(n+1);std::vector<int> p(n+1),way(n+1);
 for(int a=1;a<=n;++a){
  if(stop()){r.stop=true;return r;}
  p[0]=a;int j0=0;
  std::vector<I>minv(n+1,inf);std::vector<unsigned char>used(n+1);
  do{
   used[j0]=1;int i0=p[j0],j1=-1;I d=inf;
   for(int j=1;j<=n;++j)if(!used[j]){
    I aij=M[i0-1][j-1];
    if(aij!=neg){I c=-aij-u[i0]-v[j];if(c<minv[j])minv[j]=c,way[j]=j0;}
    if(minv[j]<d)d=minv[j],j1=j;
   }
   if(j1<0)return r;
   for(int j=0;j<=n;++j)if(used[j])u[p[j]]+=d,v[j]-=d;else if(minv[j]!=inf)minv[j]-=d;
   j0=j1;
  }while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);
 }
 r.ok=true;r.value=0;
 for(int j=1;j<=n;++j){int a=p[j]-1;assert(a>=0&&r.to[a]<0&&M[a][j-1]!=neg);r.to[a]=j-1;r.value+=M[a][j-1];}
 assert(r.value==v[0]);r.row.assign(u.begin()+1,u.end());r.col.assign(v.begin()+1,v.end());return r;
}
struct Support{bool ok=false;std::vector<int> owner,comp;std::vector<Bit> date;};
inline std::vector<int> chronological(std::span<const Range> D){
 const int n=D.size();std::vector<int> s(n),at(n,-1);
 std::iota(s.begin(),s.end(),0);
 std::sort(s.begin(),s.end(),[&](int x,int y){return std::pair{D[x].first,x}<std::pair{D[y].first,y};});
 using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> Q;
 for(int t=0,z=0;t<n;++t){
  while(z<n&&D[s[z]].first<=t){int x=s[z++];Q.emplace(D[x].second,x);}
  if(Q.empty()||Q.top().first<t)return {};
  at[t]=Q.top().second;Q.pop();
 }
 return at;
}
inline Support possible(std::span<const Range> D){
 Support r;int n=D.size();r.owner=chronological(D);
 if(int(r.owner.size())!=n)return r;
 std::vector<std::vector<int>> out(n),in(n);
 for(int x=0;x<n;++x)for(int t=D[x].first;t<=D[x].second;++t){int y=r.owner[t];out[x].push_back(y);in[y].push_back(x);}
 std::vector<int> seen(n),ord;r.comp.assign(n,-1);
 auto dfs=[&](auto& self,int x)->void{if(seen[x])return;seen[x]=1;for(int y:out[x])self(self,y);ord.push_back(x);};
 for(int x=0;x<n;++x)dfs(dfs,x);
 auto rev=[&](auto& self,int x,int c)->void{if(r.comp[x]>=0)return;r.comp[x]=c;for(int y:in[x])self(self,y,c);};
 for(int j=n-1,z=0;j>=0;--j)if(r.comp[ord[j]]<0)rev(rev,ord[j],z++);
 r.date.resize(n);for(int x=0;x<n;++x)for(int t=D[x].first;t<=D[x].second;++t)if(r.comp[x]==r.comp[r.owner[t]])r.date[x].set(t);
 r.ok=true;return r;
}
struct Witness{int a=0,b=0,debt=0;std::vector<int> rows;};
inline bool contained(Range r,int a,int b){return r.first>=a&&r.second<=b;}
inline std::vector<Witness> hall(std::span<const Range> R,int cap=500){
 int n=R.size();std::vector<int> C((n+1)*(n+1));auto c=[&](int i,int j)->int&{return C[i*(n+1)+(j+1)];};
 for(auto[l,r]:R){assert(0<=l&&l<=r&&r<n);++c(l,r);}
 std::vector<Witness>A;
 for(int a=n-1;a>=0;--a)for(int b=0;b<n;++b){
  c(a,b)+=c(a+1,b)+c(a,b-1)-c(a+1,b-1);
  if(b>=a&&c(a,b)>b-a+1)A.push_back({a,b,c(a,b)-(b-a+1),{}});
 }
 std::sort(A.begin(),A.end(),[](const auto&a,const auto&b){return std::tuple{a.debt,a.a-a.b,-a.a}>std::tuple{b.debt,b.a-b.b,-b.a};});
 Bit used;std::vector<Witness> B;
 for(auto&w:A){
  if(int(B.size())>=cap)break;
  Bit s;for(int i=w.a;i<=w.b;++i)s.set(i);if((used&s).any())continue;used|=s;
  for(int i=0;i<n;++i)if(contained(R[i],w.a,w.b))w.rows.push_back(i);
  assert(int(w.rows.size())==w.b-w.a+1+w.debt);B.push_back(std::move(w));
 }
 return B;
}
struct Data{
 int n=0;
 std::vector<Range>L,R;
 Matrix inner,left,right;
 explicit Data(int k):n(k),L(k,{0,k-1}),R(L),inner(k,std::vector<I>(k)),left(inner),right(inner){}
 Range interval(int x,int y)const{return {std::max(L[x].first,R[y].first),std::min(L[x].second,R[y].second)};}
 I fee(int x,int y,int t)const{return inner[x][y]+left[x][t]+right[y][t];}
};
struct Result{
 bool ok=false,exact=false,stopped=false,impossibleCut=false;
 int support=0,impossible=0,rounds=0,rawMatched=0,cuts=0,disjointFirst=0,firstOverflow=0,newExternal=0,changedPairs=0, bestRound=0;
 int minFirstCount=-1,largestComponent=0;
 I value=neg,rawUpper=neg;
 std::vector<int> lDate,rDate,raw;
 std::vector<Witness> first;
};
struct Lab{
 const Data&d;int n=0,largest=0,edges=0,excluded=0;
 Support L,R;
 std::vector<Bit> okay;
 Matrix q;
 explicit Lab(const Data&d):d(d),n(d.n),L(possible(d.L)),R(possible(d.R)),okay(n),q(n,std::vector<I>(n,neg)){
  if(!L.ok||!R.ok)return;
  std::vector<int> root(n),sz(n,1);std::iota(root.begin(),root.end(),0);
  auto find=[&](auto&self,int a)->int{return root[a]==a?a:root[a]=self(self,root[a]);};
  auto join=[&](int a,int b){a=find(find,a);b=find(find,b);if(a!=b)root[b]=a,sz[a]+=sz[b];};
  for(int r=0;r<n;++r)for(auto &X:{&L,&R}){
   int y=X->date[r]._Find_first();assert(y<n);
   for(int t=X->date[r]._Find_next(y);t<n;t=X->date[r]._Find_next(t))join(y,t);
  }
  for(int x=0;x<n;++x)largest=std::max(largest,sz[find(find,x)]);
  for(int x=0;x<n;++x)for(int y=0;y<n;++y){
   if(d.inner[x][y]==neg)continue;
   auto s=L.date[x]&R.date[y];auto[l,r]=d.interval(x,y);
   if(!s.any()){excluded+=l<=r;continue;}
   for(int j=s._Find_first();j<n;j=s._Find_next(j))q[x][y]=std::max(q[x][y],d.fee(x,y,j));
   okay[x].set(y);++edges;
  }
 }
 template<class Stop>
 Matching calendar(std::span<const int>S,Stop stop)const{
  Matrix Q(n,std::vector<I>(n,neg));
  for(int x=0;x<n;++x){
   int y=S[x];auto s=L.date[x]&R.date[y];
   for(int j=s._Find_first();j<n;j=s._Find_next(j))Q[x][j]=d.fee(x,y,j);
  }
  return match(Q,stop);
 }
 Result exact()const{
  Result A;if(n>8)return A;A.exact=true;if(!L.ok||!R.ok)return A;
  int z=1<<n;std::vector<I> F(z*z,neg);std::vector<std::pair<signed char,signed char>>P(z*z,{-1,-1});F[0]=0;
  for(int a=0;a<z;++a){int t=std::popcount(unsigned(a));if(t>=n)continue;
   for(int b=0;b<z;++b){I v=F[a*z+b];if(v==neg)continue;
    for(int x=0;x<n;++x)if(!(a>>x&1)&&L.date[x].test(t))
     for(int y=0;y<n;++y)if(!(b>>y&1)&&R.date[y].test(t)&&okay[x].test(y)){
      int p=(a|(1<<x))*z+(b|(1<<y));I w=v+d.fee(x,y,t);
      if(w>F[p])F[p]=w,P[p]={x,y};
     }
   }
  }
  A.value=F.back();A.ok=A.value!=neg;
  if(A.ok){A.lDate.resize(n);A.rDate.resize(n);int a=z-1,b=z-1;
   for(int t=n-1;t>=0;--t){auto[x,y]=P[a*z+b];assert(x>=0&&y>=0);A.lDate[t]=x;A.rDate[t]=y;a^=1<<x;b^=1<<y;}
  }
  return A;
 }
 template<class Stop>
 Result solve(int rounds,I step,Stop stop,int mode=1)const{
  Result A;A.support=edges;A.impossible=excluded;A.largestComponent=largest;
  if(!L.ok||!R.ok)return A;
  struct Charge{int a,b;I v;};std::vector<Charge>C;
  std::vector<I>clockRent(n);
  for(int itr=0;itr<rounds&&!stop();++itr){
   Matrix Q=q;
   for(int x=0;x<n;++x)for(int y=0;y<n;++y)if(okay[x].test(y)){
    if(mode==2&&itr){auto s=L.date[x]&R.date[y];Q[x][y]=neg;
     for(int t=s._Find_first();t<n;t=s._Find_next(t))Q[x][y]=std::max(Q[x][y],d.fee(x,y,t)-clockRent[t]);}
    auto v=d.interval(x,y);for(auto z:C)if(contained(v,z.a,z.b))Q[x][y]-=z.v;
   }
   auto w=match(Q,stop);A.rounds=itr+1;
   if(!w.ok){A.stopped=w.stop;return A;}
   if(!itr){A.raw=w.to;A.rawUpper=w.value;A.rawMatched=n;}
   std::vector<Range> H;for(int x=0;x<n;++x)H.push_back(d.interval(x,w.to[x]));
   auto T=hall(H,120);
   if(T.empty()){
    auto best=calendar(w.to,stop);
    if(!best.ok){assert(best.stop);A.stopped=true;return A;}
    if(!A.ok||best.value>A.value){
     A.ok=true;A.value=best.value;A.changedPairs=0;A.bestRound=itr;
     A.lDate.resize(n);A.rDate.resize(n);
     for(int x=0;x<n;++x){int t=best.to[x];A.lDate[t]=x;A.rDate[t]=w.to[x];A.changedPairs+=w.to[x]!=A.raw[x];}
    }
    if(mode<2)break;
   }else{
    if(!itr){
     A.first=T;A.disjointFirst=T.size();A.firstOverflow=T.front().debt;
     Matrix m(n,std::vector<I>(n,neg));auto h=T.front();
     for(int x=0;x<n;++x)for(int y=0;y<n;++y)if(okay[x].test(y))m[x][y]=-int(contained(d.interval(x,y),h.a,h.b));
     auto y=match(m,stop);if(!y.ok){assert(y.stop);A.stopped=true;return A;}
     A.minFirstCount=-y.value;
     if(A.minFirstCount>h.b-h.a+1){A.impossibleCut=true;return A;}
    }
    if(!mode)break;
    for(auto &h:T){
     auto it=std::find_if(C.begin(),C.end(),[&](auto q){return q.a==h.a&&q.b==h.b;});
     I charge=step*std::max(1,h.debt);
     if(it==C.end())C.push_back({h.a,h.b,charge});else it->v+=charge;
     ++A.cuts;
    }
   }
   if(mode==2){
    std::vector<int> demand(n);
    for(int x=0;x<n;++x){int y=w.to[x];auto s=L.date[x]&R.date[y];int t=s._Find_first();
     for(int j=s._Find_next(t);j<n;j=s._Find_next(j))if(d.fee(x,y,j)-clockRent[j]>d.fee(x,y,t)-clockRent[t])t=j;
     ++demand[t];
    }
    for(int j=0;j<n;++j)clockRent[j]+=step*(demand[j]-1)/(itr+2);
   }
  }
  A.stopped=stop();return A;
 }
};
}
namespace dock_order {
using namespace coupled_dock;
struct Link{int before,after;}; // active IDs 0..k-1 L, k..2k-1 R
struct Proof{
 bool ok=false;
 int code=0,a=0,b=0,debt=0;  // 1 cycle, 2 empty propagated range, 3 Hall, 4 initial pair order
 std::vector<int> height,at,uses;
 std::vector<std::vector<int>> witness;
 std::vector<Range> bounds;
 std::vector<std::pair<int,int>> quotient;
};
struct Geometry{
 const Data&D;
 int n;std::span<const Link>E;
 explicit Geometry(const Data&D,std::span<const Link>E):D(D),n(D.n),E(E){}
 Proof inspect(std::span<const int>to)const{
  Proof T;T.bounds.resize(n);T.uses.assign(n,0);std::vector<int>who(2*n,-1);
  for(int x=0;x<n;++x){int y=to[x];assert(y>=0&&y<n&&who[n+y]<0);who[x]=who[n+y]=x;T.bounds[x]=D.interval(x,y);}
  struct Out{int row,x,y;};std::vector<std::vector<Out>>A(n);
  auto proof=[&](std::vector<int>s){
   std::sort(s.begin(),s.end());s.erase(std::unique(s.begin(),s.end()),s.end());
   for(int x:s)++T.uses[x];T.witness.push_back(std::move(s));
  };
  for(int x=0;x<n;++x)if(T.bounds[x].first>T.bounds[x].second){T.code=2;T.debt=1;proof({x});return T;}
  for(auto[x,y]:E){int i=who[x],j=who[y];assert(i>=0&&j>=0);
   if(i==j){if(x>=n&&y<n){T.code=4;T.debt=1;proof({i});return T;}continue;}
   A[i].push_back({j,x,y});T.quotient.emplace_back(i,j);
  }
  std::vector<int>C(n),prev(n,-1),px(n,-1),py(n,-1),order;
  auto dfs=[&](auto&self,int x)->bool{
   C[x]=1;
   for(auto e:A[x]){
    int y=e.row;
    if(C[y]==1){
     std::vector<std::pair<int,int>> ring{{e.x,e.y}};
     for(int z=x;z!=y;z=prev[z]){assert(prev[z]>=0);ring.emplace_back(px[z],py[z]);}
     std::reverse(ring.begin(),ring.end());std::vector<int>core;
     for(int j=0;j<int(ring.size());++j){int h=ring[j].second,t=ring[(j+1)%ring.size()].first;assert(who[h]==who[t]);if(h!=t)core.push_back(who[h]);}
     assert(!core.empty());T.code=1;T.debt=1;proof(std::move(core));return true;
    }
    if(!C[y]){prev[y]=x;px[y]=e.x;py[y]=e.y;if(self(self,y))return true;}
   }
   C[x]=2;order.push_back(x);return false;
  };
  for(int x=0;x<n;++x)if(!C[x]&&dfs(dfs,x))return T;
  std::reverse(order.begin(),order.end());
  std::vector<int>pl(n,-1),pr(n,-1);
  for(int x:order)for(auto e:A[x])if(T.bounds[e.row].first<T.bounds[x].first+1)T.bounds[e.row].first=T.bounds[x].first+1,pl[e.row]=x;
  for(auto h=order.rbegin();h!=order.rend();++h){int x=*h;for(auto e:A[x])if(T.bounds[x].second>T.bounds[e.row].second-1)T.bounds[x].second=T.bounds[e.row].second-1,pr[x]=e.row;}
  auto source=[&](int x){
   std::vector<int>S{x};for(int j=pl[x];j>=0;j=pl[j])S.push_back(j);for(int j=pr[x];j>=0;j=pr[j])S.push_back(j);return S;
  };
  for(int x=0;x<n;++x)if(T.bounds[x].first>T.bounds[x].second){T.code=2;T.debt=1;proof(source(x));return T;}
  T.at=chronological(T.bounds);
  if(T.at.empty()){
   auto F=hall(T.bounds,1);assert(F.size()==1);auto &w=F[0];T.code=3;T.a=w.a;T.b=w.b;T.debt=w.debt;
   for(int x:w.rows)proof(source(x));
   return T;
  }
  T.height.resize(n);for(int t=0;t<n;++t)T.height[T.at[t]]=t;
  for(auto[x,y]:T.quotient)assert(T.height[x]<T.height[y]);
  T.ok=true;return T;
 }
 struct Dates{bool ok=false,complete=true;int nodes=0;I q=neg;std::vector<int> at;};
 template<class Stop>
 Dates optimize(const Proof&P,std::span<const int>to,int maxNodes,Stop stop)const{
  Dates F;if(!P.ok)return F;
  F.ok=true;F.q=0;F.at=P.at;
  for(int t=0;t<n;++t){int x=F.at[t];F.q+=D.fee(x,to[x],t);}
  auto rec=[&](auto&self,std::vector<Range> R)->void{
   if(stop()||F.nodes>=maxNodes){F.complete=false;return;}++F.nodes;
   Matrix M(n,std::vector<I>(n,neg));
   for(int x=0;x<n;++x)for(int t=R[x].first;t<=R[x].second;++t)M[x][t]=D.fee(x,to[x],t);
   auto a=match(M,stop);if(a.stop){F.complete=false;return;}if(!a.ok||a.value<=F.q)return;
   for(auto[x,y]:P.quotient)if(a.to[x]>=a.to[y]){
    int t=(a.to[x]+a.to[y])/2;
    auto U=R;U[x].second=std::min(U[x].second,t);
    self(self,std::move(U));R[y].first=std::max(R[y].first,t+1);self(self,std::move(R));return;
   }
   F.q=a.value;for(int x=0;x<n;++x)F.at[a.to[x]]=x;
  };
  rec(rec,P.bounds);return F;
 }
};
}
namespace dock_recruit {
using namespace dock_order;
struct Candidate{std::vector<int> L,R;I quote=neg;};
struct Run{
 bool held=false,stop=false;
 int iters=0,failed=0,manufactured=0,firstCode=0,largest=0,weighted=0,incidences=0;
 std::vector<int> raw;
 std::vector<Candidate> designs;
};
template<class Stop>
Run recruit(const Data&D,std::span<const Link>E,int rounds,I rent,Stop stop,bool batch=true,int alternatives=3){
 Run R;Lab A(D);Geometry G(D,E);int n=D.n;R.largest=A.largest;
 if(!A.L.ok||!A.R.ok)return R;
 Matrix Q=A.q;
 for(int v=0;v<rounds&&!stop();++v){
  auto M=match(Q,stop);++R.iters;if(!M.ok){R.stop=M.stop;return R;}
  if(!v)R.raw=M.to;
  auto P=G.inspect(M.to);
  if(P.ok){
   R.held=true;R.manufactured=0;
   for(int j=0;j<n;++j)R.manufactured+=M.to[j]!=R.raw[j];
   auto push=[&](std::vector<int>w,I z){
    if(int(R.designs.size())>=alternatives)return;
    Candidate c{w,{},z};c.R.reserve(n);for(int x:w)c.R.push_back(M.to[x]);
    for(auto &a:R.designs)if(a.L==c.L&&a.R==c.R)return;
    R.designs.push_back(std::move(c));
   };
   I z=0;for(int t=0;t<n;++t){int x=P.at[t];z+=D.fee(x,M.to[x],t);}push(P.at,z);
   auto K=G.optimize(P,M.to,22,stop);R.weighted=K.nodes;if(K.ok)push(std::move(K.at),K.q);
   return R;
  }
  ++R.failed;if(!R.firstCode)R.firstCode=P.code;
  if(v+1>=rounds)break;
  auto pay=[&](const Proof&P){for(int x=0;x<n;++x)if(P.uses[x])Q[x][M.to[x]]-=rent*P.uses[x],R.incidences+=P.uses[x];};
  pay(P);
  if(batch&&P.code==1){
   std::vector<Link>A0(E.begin(),E.end());std::vector<int> who(2*n),dead(n);
   for(int x=0;x<n;++x)who[x]=who[n+M.to[x]]=x;
   for(int h=0;h<n&&!stop()&&P.code==1;++h){
    bool fresh=false;for(int x=0;x<n;++x)if(P.uses[x]&&!dead[x])dead[x]=1,fresh=true;
    if(!fresh)break;
    A0.erase(std::remove_if(A0.begin(),A0.end(),[&](Link e){return dead[who[e.before]]||dead[who[e.after]];}),A0.end());
    if(A0.empty())break;
    P=Geometry(D,A0).inspect(M.to);
    if(P.code==1)pay(P);
   }
  }
 }
 R.stop=stop();return R;
}
}
#include <bitset>
namespace rootless_word {
using I=long long;
constexpr I inf=(1LL<<60);
struct Fenwick{
 std::vector<int>C;std::vector<I>S;std::vector<I>cost;
 explicit Fenwick(std::span<const I>w):C(w.size()+1),S(w.size()+1),cost(w.begin(),w.end()){}
 void add(int i,int d){for(int j=i+1;j<int(C.size());j+=j&-j)C[j]+=d,S[j]+=d*cost[i];}
 I first(int k)const{
  if(!k)return 0;
  int p=0;I s=0;
  for(int d=std::bit_floor(unsigned(C.size()-1));d;d>>=1)if(p+d<int(C.size())&&C[p+d]<k){
   p+=d;k-=C[p];s+=S[p];
  }
  assert(p<int(cost.size()));return s+I(k)*cost[p];
 }
};
struct Task{
 int x=0,left=0,right=0,rawL=0,rawR=0,hiShift=0,loShift=0;
 I a=0,b=0;
};
struct Shape{
 bool ok=false,consistentDAG=true;int n=0,start=0,end=0,k=0;
 I base=0;
 std::vector<int> W;
 std::vector<Task> rows;
 std::vector<I> lower;
 std::vector<int> affordable;
 std::pair<std::vector<int>,std::vector<int>> memberships(int t)const{
  assert(t>=start&&t<=end&&lower[t]!=inf);
  std::vector<int>L,R;std::vector<std::pair<I,int>> Q;
  for(auto a:rows){
   if(t>=a.left&&t<=a.right)Q.emplace_back(a.a-a.b,a.x);
   else if(t>=a.left)L.push_back(a.x);
   else {assert(t<=a.right);R.push_back(a.x);}
  }
  sort(Q.begin(),Q.end());int m=t-1-int(L.size());
  assert(m>=0&&m<=int(Q.size()));
  for(int i=0;i<int(Q.size());++i)(i<m?L:R).push_back(Q[i].second);
  return {std::move(L),std::move(R)};
 }
};
struct Model{
 const ownedprobe::Input&g;
 std::vector<int>L,R,top;
 std::vector<std::vector<int>> next;
 std::vector<std::bitset<501>> before;
 std::vector<I> debt;
 I smith=0,fixed=0;int n=0;bool ok=false;
 explicit Model(const ownedprobe::Input&g):g(g),L(g.lo),R(g.hi),next(g.n+1),before(g.n+1),debt(g.n+1),
  smith(g.Cbase),n(g.n){
  std::vector<int> indegree(n+1),Q;
  for(auto[x,y]:g.arcs)next[x].push_back(y),++indegree[y];
  for(int x=1;x<=n;++x)if(!indegree[x])Q.push_back(x);
  for(int j=0;j<int(Q.size());++j){
   int x=Q[j];top.push_back(x);
   for(int y:next[x]){
    if(!--indegree[y])Q.push_back(y);
    before[y]|=before[x];before[y].set(x);L[y]=std::max(L[y],L[x]+1);
   }
  }
  if(int(top.size())!=n)return;
  for(auto i=top.rbegin();i!=top.rend();++i)for(int y:next[*i])R[*i]=std::min(R[*i],R[y]-1);
  for(int x=1;x<=n;++x)if(L[x]>R[x])return;
  for(int x=1;x<=n;++x)for(int y=1;y<=n;++y)if(x!=y&&R[x]<=L[y])before[y].set(x);
  for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
   I a=I(g.O[i])*g.P[j],b=I(g.O[j])*g.P[i],s=std::min(a,b);smith+=s;
   if(before[j][i]&&before[i][j])return; // inconsistent original windows, no legal permutation
   I d=before[j][i]?a-s:before[i][j]?b-s:0;debt[i]+=d;debt[j]+=d;fixed+=d;
  }
  ok=true;
 }
 I cost(int i,int j)const{return I(g.O[i])*g.P[j];}
 I ext(int i,int j)const{return std::max(0LL,cost(i,j)-cost(j,i));}
 Shape examine(std::span<const int>w,I B)const{
  Shape r;r.n=n;r.k=w.size();r.W.assign(w.begin(),w.end());
  r.lower.assign(n+1,inf);if(!ok||r.k<=0||r.k>n)return r;
  std::vector<int> hi(n+1,2*n+2),lo(n+1,-2*n-2);
  std::vector<char>seen(n+1);
  r.base=smith+fixed;
  r.start=1;r.end=n-r.k+1;
  for(int j=0;j<r.k;++j){
   int x=w[j];if(x<1||x>n||seen[x])return r;
   seen[x]=true;lo[x]=hi[x]=j;r.start=std::max(r.start,L[x]-j);r.end=std::min(r.end,R[x]-j);
   r.base-=debt[x];
   for(int i=0;i<j;++i){
    int y=w[i];if(before[y].test(x)){r.consistentDAG=false;return r;}
    I t=ext(y,x); // fixed forward debt was removed twice: restore it once,
    if(before[x].test(y))r.base+=t;
    r.base+=t;   // then include the actual word-internal residual.
   }
  }
  if(r.start>r.end)return r;
  for(auto i=top.rbegin();i!=top.rend();++i)for(int y:next[*i])
   if(hi[y]<2*n+2)hi[*i]=std::min(hi[*i],hi[y]-1);
  for(int x:top)for(int y:next[x])if(lo[x]>-2*n-2)lo[y]=std::max(lo[y],lo[x]+1);
  for(int j=0;j<r.k;++j)if(hi[w[j]]<j||lo[w[j]]>j){r.consistentDAG=false;return r;}
  const int M=n-r.k;
  std::vector<std::pair<I,int>> order;order.reserve(M);r.rows.reserve(M);
  for(int x=1;x<=n;++x)if(!seen[x]){
   bool left=hi[x]<2*n+2,right=lo[x]>-2*n-2;I a=0,b=0;
   for(int y:w){
    left|=before[y][x];right|=before[x][y];
    a+=ext(x,y);b+=ext(y,x);
   }
   if(left&&right){r.consistentDAG=false;return r;}
   int l=right?n+2:L[x]-std::min(-1,hi[x]),u=left?0:R[x]-std::max(r.k,lo[x]);
   order.emplace_back(a-b,r.rows.size());r.rows.push_back({x,l,u,L[x],R[x],std::min(-1,hi[x]),std::max(r.k,lo[x]),a,b});
  }
  sort(order.begin(),order.end());std::vector<int>idx(M);
  std::vector<I> D(M);for(int j=0;j<M;++j)D[j]=order[j].first,idx[order[j].second]=j;
  Fenwick F(D);std::vector<unsigned char>state(M);
  std::vector<std::vector<int>> day(n+2);int left=0,missing=M,free=0;I tot=r.base;
  auto enter=[&](int q,int t){
   auto z=r.rows[q];int before=t>=z.left,after=t<=z.right,s=before+2*after;
   int d=state[q];if(d==s)return;state[q]=s;
   if(!d)--missing;else if(d==1)--left,tot-=z.a;else {tot-=z.b;if(d==3)--free,F.add(idx[q],-1);}
   if(!s)++missing;else if(s==1)++left,tot+=z.a;else {tot+=z.b;if(s==3)++free,F.add(idx[q],1);}
  };
  for(int j=0;j<M;++j){
   auto z=r.rows[j];enter(j,r.start);
   if(z.left>r.start&&z.left<=r.end)day[z.left].push_back(j);
   if(z.right+1>r.start&&z.right+1<=r.end)day[z.right+1].push_back(j);
  }
  for(int t=r.start;t<=r.end;++t){
   for(int j:day[t])enter(j,t);
   int q=t-1-left;if(missing||q<0||q>free)continue;
   I z=tot+F.first(q);r.lower[t]=z;
   if(z<=B)r.affordable.push_back(t);
  }
  r.ok=true;return r;
 }
};
}
using namespace std;using namespace dock_recruit;
int main(int argc,char**argv){
 ownedprobe::Input g;g.load(cin);rootless_word::Model M(g);if(!M.ok)return 2;
 int n=g.n,mode=argc>1?stoi(argv[1]):1;
 vector<int> L,R,f(n+2),sites,uid(n+1,-1);
 for(int x=1;x<=n;++x){
  if(g.lo[x]==g.hi[x]){if(f[g.lo[x]])return 2;f[g.lo[x]]=x;}
  else if(g.O[x]==g.P[x]&&g.O[x]==1)L.push_back(x);
  else if(g.O[x]==g.P[x]&&g.O[x]==2)R.push_back(x);
  else return 2;
 }
 for(int t=1;t<=n;++t)if(!f[t]){
  if(t==1||t+2>n||f[t+1]||!f[t-1]||!f[t+2])return 3;sites.push_back(t++);
 }
 int k=sites.size();if(int(L.size())!=k||int(R.size())!=k||k<1)return 4;
 Data D(k);vector<Link>E;
 for(int x=0;x<k;++x){
  int a=L[x],b=R[x];uid[a]=x;uid[b]=k+x;
  D.L[x]={lower_bound(sites.begin(),sites.end(),g.lo[a])-sites.begin(),upper_bound(sites.begin(),sites.end(),g.hi[a])-sites.begin()-1};
  D.R[x]={lower_bound(sites.begin(),sites.end(),g.lo[b]-1)-sites.begin(),upper_bound(sites.begin(),sites.end(),g.hi[b]-1)-sites.begin()-1};
  for(int t=0;t<k;++t){int s=sites[t];D.left[x][t]=g.at(g.S,f[s-1],a);D.right[x][t]=g.at(g.S,b,f[s+2]);}
  for(int y=0;y<k;++y){int z=R[y];D.inner[x][y]=M.before[a].test(z)?neg:g.at(g.S,a,z);}
 }
 for(auto[x,y]:g.arcs){if(uid[x]<0||uid[y]<0)return 2;E.push_back({uid[x],uid[y]});}
 auto end=clock()+clock_t(2.7*CLOCKS_PER_SEC);auto stop=[&]{return clock()>=end;};
 auto q=recruit(D,E,mode?12:1,8500,stop,true);
 cerr<<setprecision(16)<<"RECRUIT mode "<<mode<<" docks "<<k<<" component "<<q.largest<<" originalD "<<E.size()<<" rounds "<<q.iters
    <<" failed "<<q.failed<<" first "<<q.firstCode<<" paidIncidences "<<q.incidences<<" newPairs "<<q.manufactured
    <<" dates "<<q.designs.size()<<" stopped "<<q.stop;
 vector<int>P;double best=-1;
 for(auto&o:q.designs){
  for(int t=0;t<k;++t){int s=sites[t];f[s]=L[o.L[t]];f[s+1]=R[o.R[t]];}
  vector<int>w(f.begin()+1,f.end()-1);auto v=ownedprobe::full(g,w);assert(!v.reason);
  if(v.val(g)>best)best=v.val(g),P=std::move(w);
 }
 if(P.empty()){cerr<<"\n";return 5;}
 auto v=ownedprobe::full(g,P);cerr<<" C "<<v.c<<" B "<<g.B<<" score "<<best<<"\n";
 for(int t=0;t<n;++t)cout<<P[t]<<(t+1==n?'\n':' ');
}
