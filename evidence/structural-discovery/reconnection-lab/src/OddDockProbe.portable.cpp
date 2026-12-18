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
namespace odd_dock {
using namespace coupled_dock;
using Edge=std::pair<int,int>;
struct Quotes{
 Matrix directed,symmetric;
 explicit Quotes(Matrix d):directed(std::move(d)),symmetric(directed.size(),std::vector<I>(directed.size(),neg)){
  for(int i=0;i<int(directed.size());++i)for(int j=0;j<int(directed.size());++j)if(i!=j)symmetric[i][j]=std::max(directed[i][j],directed[j][i]);
 }
 Edge direction(int x,int y)const{assert(symmetric[x][y]!=neg);return directed[x][y]>=directed[y][x]?Edge{x,y}:Edge{y,x};}
};
struct Price{
 bool ok=false,stop=false;
 I assign=neg,forced=0;
 int n=0;
 std::vector<Edge> fixed;
 std::vector<unsigned char> circular;
 std::vector<std::vector<int>> circles;
 std::vector<int> which;
 Matrix loss,bridge;
 explicit Price(const Quotes&Q,auto stop):n(Q.symmetric.size()),which(n,-1),loss(n,std::vector<I>(n,inf)){
  auto m=match(Q.symmetric,stop);if(!m.ok){this->stop=m.stop;return;}
  assign=m.value;
  for(int x=0;x<n;++x)if(which[x]<0){
   int k=circles.size(),y=x;circles.emplace_back();
   do{assert(which[y]<0);which[y]=k;circles.back().push_back(y);y=m.to[y];}while(y!=x);
   assert(circles.back().size()>=2);circular.push_back(1);
  }
  int p=circles.size();bridge.assign(p,std::vector<I>(p,inf));
  for(int x=0;x<n;++x)for(int y=0;y<n;++y)if(Q.symmetric[x][y]!=neg){
   I a=-Q.symmetric[x][y]-m.row[x]-m.col[y],b=-Q.symmetric[x][y]-m.row[y]-m.col[x];
   assert(a>=0&&b>=0);loss[x][y]=a+b;
   int u=which[x],v=which[y];if(u!=v)bridge[u][v]=std::min(bridge[u][v],loss[x][y]);
  }
  for(int x=0;x<n;++x)assert(!loss[x][m.to[x]]);
  ok=true;
 }
 // Preserve the exact original upper ledger; remove used vertices and split
 // raw tight cycles at original forced endpoints, not just by total parity.
 bool pin(const Quotes&Q,std::span<const Edge>S){
  if(!ok||!fixed.empty())return false;
  std::vector<unsigned char> gone(n);
  for(auto[x,y]:S){
   if(x<0||y<0||x>=n||y>=n||x==y||gone[x]||gone[y]||Q.directed[x][y]==neg)return false;
   gone[x]=gone[y]=1;
  }
  for(auto[x,y]:S){fixed.emplace_back(x,y);forced+=loss[x][y]+2*(Q.symmetric[x][y]-Q.directed[x][y]);}
  assert(S.empty()||int(circular.size())==int(circles.size()));
  auto old=std::move(circles);circles.clear();circular.clear();
  auto put=[&](std::vector<int>A,bool b){if(A.empty())return;for(int x:A)which[x]=circles.size();circles.push_back(std::move(A));circular.push_back(b);};
  for(int x=0;x<n;++x)which[x]=-1;
  for(int k=0;k<int(old.size());++k){
   auto &c=old[k];int a=-1,m=c.size();for(int j=0;j<m;++j)if(gone[c[j]]){a=j;break;}
   if(a<0){put(std::move(c),true);continue;}
   std::vector<int>run;
   for(int j=1;j<=m;++j){int x=c[(a+j)%m];if(gone[x]){put(std::move(run),false);run.clear();}else run.push_back(x);}
  }
  int p=circles.size();bridge.assign(p,std::vector<I>(p,inf));
  for(int x=0;x<n;++x)if(which[x]>=0)for(int y=0;y<n;++y)if(which[y]>=0&&which[x]!=which[y])
   bridge[which[x]][which[y]]=std::min(bridge[which[x]][which[y]],loss[x][y]);
  return true;
 }
};
struct Routes{
 bool ok=false,exact=false,missing=false,stop=false,restricted=false;
 I lower=0,forestFloor=0;
 int odd=0,usedEven=0,multi=0;
 std::vector<Edge> forest;
};
template<class Stop>
Routes connect(const Price&P,Stop stop,bool direct=false,int exactMax=18){
 Routes R;R.restricted=direct;int n=P.circles.size();if(!P.ok)return R;
 Matrix D=P.bridge;std::vector<std::vector<int>>N(n,std::vector<int>(n,-1));
 for(int x=0;x<n;++x){D[x][x]=0;N[x][x]=x;for(int y=0;y<n;++y)if(x!=y&&D[x][y]<inf)N[x][y]=y;}
 if(!direct)for(int z=0;z<n;++z){
  if(stop()){R.stop=true;return R;}
  for(int x=0;x<n;++x)if(D[x][z]<inf)for(int y=0;y<n;++y)if(D[z][y]<inf&&D[x][z]+D[z][y]<D[x][y])D[x][y]=D[x][z]+D[z][y],N[x][y]=N[x][z];
 }
 std::vector<int> seen(n);std::vector<Edge> match;
 R.exact=true;
 for(int z=0;z<n;++z)if(!seen[z]&&P.circles[z].size()%2){
  if(stop()){R.stop=true;return R;}
  std::vector<int>S;
  if(!direct){for(int x=0;x<n;++x)if(P.circles[x].size()%2&&D[z][x]<inf)seen[x]=1,S.push_back(x);}
  else{for(int x=0;x<n;++x)if(P.circles[x].size()%2)seen[x]=1,S.push_back(x);}
  int q=S.size();R.odd+=q;
  if(q%2){R.missing=true;return R;}
  if(q<=exactMax){
   int all=(1<<q)-1;std::vector<I> mem(all+1,inf);std::vector<int> path(all+1,-1);mem[0]=0;
   for(int u=1;u<=all;++u)if(!(std::popcount(unsigned(u))%2)){
    if((u&1023)==0&&stop()){R.stop=true;return R;}
    int x=std::countr_zero(unsigned(u)),v=u^(1<<x);
    for(int s=v;s;s&=s-1){int y=std::countr_zero(unsigned(s));I d=D[S[x]][S[y]],b=mem[v^(1<<y)];
     if(d<inf&&b<inf&&d+b<mem[u])mem[u]=d+b,path[u]=y;
    }
   }
   if(mem[all]>=inf){R.missing=true;return R;}R.lower+=mem[all];
   for(int u=all;u;){int x=std::countr_zero(unsigned(u)),y=path[u];assert(y>=0);match.emplace_back(S[x],S[y]);u^=(1<<x)|(1<<y);}
  }else{
   R.exact=false;I r=0;
   for(int x:S){I c=inf;for(int y:S)if(x!=y)c=std::min(c,D[x][y]);if(c==inf){R.missing=true;return R;}r+=c;}
   R.lower+=(r+1)/2;
   std::vector<int>avail(q,1);
   for(int x=0;x<q;++x)if(avail[x]){int y=-1;I c=inf;for(int j=x+1;j<q;++j)if(avail[j]&&D[S[x]][S[j]]<c)c=D[S[x]][S[j]],y=j;
    if(y<0)return R;avail[x]=avail[y]=0;match.emplace_back(S[x],S[y]);}
  }
 }
 std::vector<std::vector<unsigned char>> selected(n,std::vector<unsigned char>(n));
 for(auto[x,y]:match){
  int steps=0;
  while(x!=y){int z=N[x][y];++steps;assert(z>=0&&z!=x&&steps<=n);selected[x][z]^=1;selected[z][x]^=1;x=z;}
 }
 // Replace each selected graph by a T-subtree of a spanning tree. Dropped
 // zero-cost cycles cannot affect parity; no additional physical edge is added.
 std::fill(seen.begin(),seen.end(),0);std::vector<int> degree(n);
 auto tree=[&](auto&self,int x)->int{
  seen[x]=1;int need=P.circles[x].size()%2;
  for(int y=0;y<n;++y)if(selected[x][y]&&!seen[y]){
   int q=self(self,y);need^=q;
   if(q){R.forest.emplace_back(x,y);R.forestFloor+=P.bridge[x][y];++degree[x];++degree[y];}
  }
  return need;
 };
 for(int x=0;x<n;++x)if(!seen[x]){int q=tree(tree,x);assert(!q);if(q){R.missing=true;return R;}}
 assert(!R.exact||R.forestFloor==R.lower);
 for(int x=0;x<n;++x){assert(degree[x]%2==P.circles[x].size()%2);R.usedEven+=(degree[x]>0&&P.circles[x].size()%2==0);R.multi+=degree[x]>1;}
 R.ok=true;return R;
}
struct Fit{
 bool ok=false,complete=true,certified=false;
 I trueLoss=inf,twiceUpper=neg,value=neg;
 int maxDegree=0,ports=0;
 std::vector<Edge> stock,bridges;
};
struct ForestPorts{
 const Quotes&Q;const Price&P;
 int k=0,cap=9;
 std::vector<std::vector<int>>A,child;
 std::vector<int>seen,roots;
 std::vector<std::vector<I>>F;
 struct Table{std::vector<std::vector<I>>price;std::vector<std::vector<int>>arg;};
 std::vector<Table> U;
 explicit ForestPorts(const Quotes&Q,const Price&P,std::span<const Edge>E,int cap=9):Q(Q),P(P),k(P.circles.size()),cap(cap),A(k),child(k),seen(k),F(k),U(k){
  for(auto[x,y]:E)A[x].push_back(y),A[y].push_back(x);
  auto orient=[&](auto&self,int x,int par)->void{
   assert(!seen[x]);seen[x]=1;for(int y:A[x])if(y!=par)child[x].push_back(y),self(self,y,x);
  };
  for(int x=0;x<k;++x)if(!seen[x])roots.push_back(x),orient(orient,x,-1);
 }
 struct Scan{I value=inf;std::vector<int> ports;};
 Scan scan(int x,int origin,int first,bool trace)const{
  const bool loop=P.circular[x];
  const int L=P.circles[x].size(),d=child[x].size(),h=loop&&first>=0?1:0,t=d-h,states=(1<<t)*2,all=(1<<t)-1;
  assert(first<=0&&origin<L&&(!loop||origin>=0));
  // A circle starts from a chosen open endpoint. A broken path has true ends;
  // its parent port, if present, is a compulsory hole in the physical scan.
  I opening=h?U[x].price[0][origin]:0;if(opening>=inf)return {};
  std::vector<I>f(states,inf),g(states);f[0]=opening;
  std::vector<signed char> how;if(trace)how.assign(L*states,-1);
  const auto&T=U[x].price;
  const int begin=loop?1:0;
  for(int i=begin;i<L;++i){
   int pos=loop?(origin+i)%L:i;std::fill(g.begin(),g.end(),inf);
   auto keep=[&](int k,I cost,int p){if(cost<g[k]){g[k]=cost;if(trace)how[i*states+k]=p;}};
   for(int m=0;m<=all;++m)for(int parity=0;parity<2;++parity){I w=f[2*m+parity];if(w==inf)continue;
    if(!loop&&pos==origin){if(!parity)keep(2*m,w,64);continue;}
    keep(2*m+(parity^1),w,0);
    if(!parity)for(int z=all^m;z;z&=z-1){int j=std::countr_zero(unsigned(z));I q=T[j+h][pos];
     if(q<inf)keep(2*(m|(1<<j)),w+q,1+j);
    }
   }
   f.swap(g);
  }
  Scan R;R.value=f[2*all];if(!trace||R.value==inf)return R;
  R.ports.assign(d,-1);if(h)R.ports[0]=origin;
  for(int i=L-1,s=2*all;i>=begin;--i){int v=how[i*states+s];assert(v>=0);if(v==64)continue;
   if(v){int j=v-1;assert(!(s%2));R.ports[j+h]=loop?(origin+i)%L:i;s^=1<<(j+1);}else s^=1;
  }
  for(int r:R.ports)assert(r>=0);return R;
 }
 template<class Stop>
 Fit run(const Routes&R,Stop stop){
  Fit M;if(!R.ok||!P.ok)return M;M.twiceUpper=P.assign-P.forced-(R.restricted?0:R.lower);
  for(auto&a:A){M.maxDegree=std::max(M.maxDegree,int(a.size()));M.ports+=a.size();}
  if(M.maxDegree>cap){M.complete=false;return M;}
  std::vector<int>rootAt(k,-1);std::vector<I>rootCost(k,inf);
  auto tree=[&](auto&self,int x,bool root)->void{
   if(stop()){M.complete=false;return;}
   int d=child[x].size(),n=P.circles[x].size();auto&S=U[x];
   S.price.assign(d,std::vector<I>(n,inf));S.arg.assign(d,std::vector<int>(n,-1));
   for(int c=0;c<d;++c){
    int y=child[x][c],m=P.circles[y].size();self(self,y,false);if(!M.complete)return;
    for(int a=0;a<n;++a)for(int b=0;b<m;++b){I w=P.loss[P.circles[x][a]][P.circles[y][b]];
     if(w<inf&&F[y][b]<inf&&w+F[y][b]<S.price[c][a])S.price[c][a]=w+F[y][b],S.arg[c][a]=b;
    }
   }
   if(root&&!d){assert(n%2==0);rootCost[x]=0;return;}
   if(root&&!P.circular[x]){rootCost[x]=scan(x,-1,-1,false).value;return;}
   F[x].assign(n,inf);
   for(int a=0;a<n;++a){
    if(stop()){M.complete=false;return;}
    I z=scan(x,a,root?0:-1,false).value;F[x][a]=z;
    if(root&&z<rootCost[x])rootCost[x]=z,rootAt[x]=a;
   }
  };
  M.trueLoss=P.forced;M.stock=P.fixed;
  for(int x:roots){tree(tree,x,true);if(!M.complete||rootCost[x]>=inf){M.trueLoss=inf;return M;}M.trueLoss+=rootCost[x];}
  auto emit=[&](auto&self,int x,int origin,bool root)->void{
   auto &J=P.circles[x];int n=J.size();std::vector<int> gone(n);
   if(origin>=0||(!P.circular[x]&&!child[x].empty())){
    auto p=scan(x,origin,root?0:-1,true);assert(p.value<inf);if(!root)gone[origin]=1;
    for(int j=0;j<int(child[x].size());++j){int a=p.ports[j],y=child[x][j],b=U[x].arg[j][a];assert(a>=0&&b>=0&&!gone[a]);gone[a]=1;
     auto e=Q.direction(J[a],P.circles[y][b]);M.bridges.push_back(e);M.stock.push_back(e);self(self,y,b,false);
    }
   }
   int pending=-1;
   for(int j=0;j<n;++j){int a=P.circular[x]?(std::max(0,origin)+j)%n:j;
    if(gone[a]){assert(pending<0);continue;}
    if(pending<0)pending=a;else{M.stock.push_back(Q.direction(J[pending],J[a]));pending=-1;}
   }
   assert(pending<0);
  };
  for(int x:roots)emit(emit,x,rootAt[x],true);
  assert(int(M.stock.size())*2==P.n&&M.bridges.size()==R.forest.size());
  I cost=0,w=0;std::vector<int>used(P.n);
  for(auto[x,y]:M.stock){assert(!used[x]&&!used[y]);used[x]=used[y]=1;cost+=P.loss[x][y]+2*(Q.symmetric[x][y]-Q.directed[x][y]);w+=Q.directed[x][y];}
  assert(cost==M.trueLoss&&2*w==P.assign-cost&&cost>=P.forced+R.lower);
  M.ok=true;M.value=w;M.certified=!R.restricted&&cost==P.forced+R.lower;return M;
 }
};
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
using namespace std;using namespace odd_dock;
int main(int argc,char**argv){
 ownedprobe::Input g;g.load(cin);rootless_word::Model M(g);if(!M.ok)return 2;
 int n=g.n,mode=argc>1?stoi(argv[1]):1;
 vector<int> active,f(n+2),t,which(n+1,-1);
 for(int x=1;x<=n;++x){
  if(g.lo[x]==g.hi[x]){if(f[g.lo[x]])return 2;f[g.lo[x]]=x;}
  else which[x]=active.size(),active.push_back(x);
 }
 for(int j=1;j<=n;++j)if(!f[j]){
  if(j==1||j+2>n||f[j+1]||!f[j-1]||!f[j+2])return 3;t.push_back(j++);
 }
 int k=t.size(),p=active.size();if(2*k!=p||!k)return 4;
 auto dA=[&](int x,int s,int q){return s<=q&&q<=n&&M.L[x]<=q&&q<=M.R[x];};
 Matrix Q(p,vector<I>(p,neg));vector<Range>L(p),R(p);
 for(int x=0;x<p;++x){int a=active[x];
  L[x]={lower_bound(t.begin(),t.end(),M.L[a])-t.begin(),upper_bound(t.begin(),t.end(),M.R[a])-t.begin()-1};
  R[x]={lower_bound(t.begin(),t.end(),M.L[a]-1)-t.begin(),upper_bound(t.begin(),t.end(),M.R[a]-1)-t.begin()-1};
 }
 for(int x=0;x<p;++x)for(int y=0;y<p;++y)if(x!=y){int a=active[x],b=active[y];
  if(M.before[a].test(b))continue;
  auto [l,r]=Range{max(L[x].first,R[y].first),min(L[x].second,R[y].second)};
  for(int j=l;j<=r;++j){int z=t[j];assert(dA(a,z,z)&&dA(b,z,z+1));Q[x][y]=max(Q[x][y],1LL*g.at(g.S,a,b)+g.at(g.S,f[z-1],a)+g.at(g.S,b,f[z+2]));}
 }
 auto end=clock()+clock_t(2.7*CLOCKS_PER_SEC);auto stop=[&]{return clock()>=end;};
 Quotes q(std::move(Q));Price P(q,stop);if(!P.ok)return 5;
 int pins=0,paths=0;
 if(mode>=2){
  vector<Edge> F;for(int x=0;x<p;++x)for(int y=0;y<p;++y)if(g.at(g.S,active[x],active[y])==99000)F.push_back({x,y});
  pins=F.size();if(F.empty()||!P.pin(q,F))return 6;
  paths=count(P.circular.begin(),P.circular.end(),0);
  if(mode==3){
   int odd=0;for(int x=0;x<int(P.circles.size());++x)odd+=!P.circular[x]&&P.circles[x].size()%2;
   if(odd){cerr<<"ODD unreopened paths: pins "<<pins<<" paths "<<paths<<" odd "<<odd<<"\n";return 5;}
  }
 }
 auto b=connect(P,stop,!mode);auto o=ForestPorts(q,P,b.forest).run(b,stop);
 cerr<<setprecision(16)<<"ODD mode "<<mode<<" docks "<<k<<" circles "<<P.circles.size()<<" odd "<<b.odd<<" routes "<<b.forest.size()
     <<" evenTransit "<<b.usedEven<<" multi "<<b.multi<<" missing "<<b.missing<<" actualPorts "<<o.ports<<" maxD "<<o.maxDegree
     <<" pins "<<pins<<" paths "<<paths<<" exactForcedLoss "<<P.forced<<" dualTwice "<<P.assign<<" floor "<<b.lower<<" paid "<<o.trueLoss<<" quote "<<o.value<<" certified "<<o.certified;
 if(!o.ok){cerr<<"\n";return 5;}
 Data D(k);vector<dock_order::Link>E;vector<int>u(n+1,-1),s0(k);iota(s0.begin(),s0.end(),0);
 for(int j=0;j<k;++j){auto[x,y]=o.stock[j];int a=active[x],b=active[y];u[a]=j;u[b]=j+k;
  D.L[j]=L[x];D.R[j]=R[y];D.inner[j][j]=g.at(g.S,a,b);
  for(int j0=0;j0<k;++j0){int z=t[j0];D.left[j][j0]=g.at(g.S,f[z-1],a);D.right[j][j0]=g.at(g.S,b,f[z+2]);}
 }
 for(auto[x,y]:g.arcs){if(u[x]<0||u[y]<0)return 6;E.push_back({u[x],u[y]});}
 dock_order::Geometry G(D,E);auto S=G.inspect(s0);
 if(!S.ok){cerr<<" shapeFail "<<S.code<<"\n";return 7;}
 auto O=G.optimize(S,s0,24,stop);assert(O.ok);
 for(int j=0;j<k;++j){auto[x,y]=o.stock[O.at[j]];f[t[j]]=active[x];f[t[j]+1]=active[y];}
 vector<int>word(f.begin()+1,f.end()-1);auto v=ownedprobe::full(g,word);
 cerr<<" actualQ "<<O.q<<" C "<<v.c<<" B "<<g.B<<" score "<<v.val(g)<<" originalBad "<<v.reason<<"\n";
 if(v.reason)return 8;assert(v.g-g.Q==O.q);
 for(int j=0;j<n;++j)cout<<word[j]<<(j+1==n?'\n':' ');
}
