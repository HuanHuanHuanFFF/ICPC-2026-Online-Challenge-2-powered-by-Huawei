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
namespace anonymous_word {
using I=long long;
constexpr int inf=1<<23;
using Dates=std::vector<std::pair<int,int>>;
struct Limit{int l=0,r=0,cap=0;};
struct Profile {
 bool complete=false,possible=false;
 int T=0,d=0,sep=0,k=0;
 long long relax=0;
 std::vector<std::vector<int>> D;
 std::vector<int> startSupport,mandatory;
 inline std::vector<int> range(bool earliest)const{
  if(!complete||!possible)return{};
  std::vector<int> s;
  for(int t=1;t<=T;++t){
   int a=earliest?D[0][t-1]:-D[t-1][0],b=earliest?D[0][t]:-D[t][0];
   assert(b-a==0||b-a==1);if(b>a)s.push_back(t);
  }
  assert(int(s.size())==k);return s;
 }
 inline void labelSupport(){
  startSupport.clear();mandatory.clear();if(!complete||!possible)return;
  for(int t=1;t<=T;++t){
   if(D[t-1][t]>=1)startSupport.push_back(t);
   if(D[t][t-1]<0)mandatory.push_back(t);
  }
 }
 // A new difference bound N[v]-N[u] <= z can be inserted in exact
 // O(T^2) while retaining all previous proofs and feasible potentials.
 inline bool bound(int u,int v,int z){
  assert(complete&&u>=0&&u<=T&&v>=0&&v<=T);
  if(!possible)return false;
  if(D[v][u]+z<0){possible=false;labelSupport();return false;}
  if(D[u][v]<=z)return true;
  std::vector<int>L(T+1),R=D[v];for(int i=0;i<=T;++i)L[i]=D[i][u]+z;
  for(int i=0;i<=T;++i)for(int j=0;j<=T;++j)D[i][j]=std::min(D[i][j],L[i]+R[j]);
  labelSupport();return true;
 }
 inline bool pin(int t,bool start){
  assert(t>=1&&t<=T);return start?bound(t,t-1,-1):bound(t-1,t,0);
 }
};
template<class Stop>
Profile make(int n,int d,int sep,const Dates&words,std::span<const unsigned char>free,Stop stop,std::span<const Limit>limits={}){
 Profile q;
 q.T=n-d+1;q.d=d;q.sep=sep;q.k=words.size();
 if(d<1||q.T<1||sep<d||q.k<1||q.k*d>n){q.complete=true;return q;}
 const int T=q.T,k=q.k;
 assert(free.empty()||int(free.size())==T+1);
 std::vector<std::vector<int>> hall(T+2,std::vector<int>(T+2));
 for(auto[l0,r0]:words){
  int l=std::max(1,l0),r=std::min(T,r0);
  if(l>r){q.complete=true;return q;}
  ++hall[l][r];
 }
 for(int a=T;a>=1;--a)for(int b=1;b<=T;++b)
  hall[a][b]+=hall[a+1][b]+hall[a][b-1]-hall[a+1][b-1];
 q.D.assign(T+1,std::vector<int>(T+1,inf));
 auto set=[&](int x,int y,int z){q.D[x][y]=std::min(q.D[x][y],z);};
 for(int t=0;t<=T;++t)set(t,t,0);
 for(int t=1;t<=T;++t){
  set(t-1,t,free.empty()||free[t]);set(t,t-1,0);
  set(std::max(0,t-sep),t,1);
 }
 set(0,T,k);set(T,0,-k);
 for(auto[a,b,c]:limits){assert(a>=1&&a<=b&&b<=T&&c>=0);set(a-1,b,c);}
 for(int a=1;a<=T;++a)for(int b=a;b<=T;++b)if(hall[a][b])set(b,a-1,-hall[a][b]);
 for(int h=0;h<=T;++h){
  if(stop())return q;
  auto &H=q.D[h];
  for(int a=0;a<=T;++a){
   auto &A=q.D[a];int x=A[h];if(x==inf)continue;
   for(int b=0;b<=T;++b)if(H[b]<inf){++q.relax;A[b]=std::min(A[b],x+H[b]);}
  }
  for(int a=0;a<=T;++a)if(q.D[a][a]<0){q.complete=true;return q;}
 }
 q.complete=q.possible=true;q.labelSupport();return q;
}
// Tighten label start windows for real earlier-word precedences.
// In a sorted list of starts separated by >=sep, EDF preserves these arcs.
inline bool close(Dates& r,std::span<const std::pair<int,int>> arcs,int sep){
 int n=r.size();std::vector<int>idx(n),top;std::vector<std::vector<int>> E(n);
 for(auto[a,b]:arcs){assert(a>=0&&a<n&&b>=0&&b<n);E[a].push_back(b);++idx[b];}
 for(int j=0;j<n;++j)if(!idx[j])top.push_back(j);
 for(int j=0;j<int(top.size());++j)for(int y:E[top[j]])if(--idx[y]==0)top.push_back(y);
 if(int(top.size())!=n)return false;
 for(int x:top)for(int y:E[x])r[y].first=std::max(r[y].first,r[x].first+sep);
 for(auto i=top.rbegin();i!=top.rend();++i)for(int y:E[*i])r[*i].second=std::min(r[*i].second,r[y].second-sep);
 for(auto[l,h]:r)if(l>h)return false;
 return true;
}
inline std::vector<int> match(const Dates&D,std::span<const int>s){
 if(D.size()!=s.size())return{};
 int n=D.size();std::vector<int>id(n),w;
 std::iota(id.begin(),id.end(),0);
 std::sort(id.begin(),id.end(),[&](int x,int y){return D[x]<D[y];});
 using K=std::pair<int,int>;std::priority_queue<K,std::vector<K>,std::greater<K>>q;
 int c=0;
 for(int t:s){
  while(c<n&&D[id[c]].first<=t){int x=id[c++];q.push({D[x].second,x});}
  if(q.empty()||q.top().first<t)return{};
  w.push_back(q.top().second);q.pop();
 }
 assert(c==n&&q.empty());return w;
}
inline I pairTerm(I a,I b){return a*(a-1)/2*b;}
struct Fee{bool known=false;I constant=0,slope=0;};
inline Fee uniformFee(const ownedprobe::Input&g,std::span<const std::vector<int>> W){
 if(W.empty())return{};
 int d=W.front().size(),k=W.size(),n=g.n;assert(d>0);
 std::vector<unsigned char>used(n+1);
 I O=0,P=0,c=g.Cbase;int oldO=-1,oldP=-1;
 for(int i=0;i<k;++i){
  if(int(W[i].size())!=d)return{};
  I a=0,b=0;
  for(int x:W[i]){
   if(x<1||x>n||used[x])return{};
   used[x]=1;c+=a*g.P[x];a+=g.O[x];b+=g.P[x];
  }
  if(!i)O=a,P=b;
  else if(a!=O||b!=P)return{};
 }
 for(int x=1;x<=n;++x)if(!used[x]){
  if(oldP<0)oldO=g.O[x],oldP=g.P[x];
  else if(oldO!=g.O[x]||oldP!=g.P[x])return{};
 }
 if(oldP<0)oldO=oldP=0;
 I m=n-k*d,theta=oldO*P-O*oldP;
 c+=pairTerm(m,I(oldO)*oldP)+pairTerm(k,O*P)+m*k*O*oldP;
 c-=theta*(k+d*I(k)*(k-1)/2);
 return{true,c,theta};
}
}
namespace anonymous_word {
struct Outside {
 int n=0,d=0,T=0,k=0,shrinks=0;
 bool ok=true;
 std::vector<std::vector<int>> H;
 std::vector<Limit> necessary;
 explicit Outside(int n,int d,int sep,int k,const Dates& outside):n(n),d(d),T(n-d+1),k(k),H(n+2,std::vector<int>(n+2)){
  for(auto[a,b]:outside){
   if(a<1||b>n||a>b){ok=false;return;}
   ++H[a][b];
  }
  for(int a=n;a>=1;--a)for(int b=1;b<=n;++b)H[a][b]+=H[a+1][b]+H[a][b-1]-H[a+1][b-1];
  std::vector<std::vector<int>> cap(T+1,std::vector<int>(T+1,k));
  for(int a=1;a<=n;++a)for(int b=a;b<=n;++b)if(H[a][b]){
   int space=b-a+1-H[a][b];
   if(space<0){ok=false;return;}
   for(int v=1;v<=std::min(d,b-a+1);++v){
    int l=std::max(1,a+v-d),r=std::min(T,b-v+1);
    if(l<=r&&space/v<std::min(k,1+(r-l)/sep)&&space/v<cap[l][r]){
     cap[l][r]=space/v;++shrinks;
    }
   }
  }
  for(int a=1;a<=T;++a)for(int b=a;b<=T;++b)if(cap[a][b]<k)necessary.push_back({a,b,cap[a][b]});
 }
 struct Hit{
  bool bad=false,dead=false;
  int a=0,b=0,debt=0,multi=0;
  std::vector<Limit> single,take;
 };
 Hit observe(const Profile& P,std::span<const int> starts,bool wide=true)const{
  std::vector<int> x(n+1),old(T+1);
  for(int s:starts){++old[s];for(int i=0;i<d;++i)++x[s+i];}
  for(int t=1;t<=n;++t)x[t]+=x[t-1];
  for(int t=1;t<=T;++t)old[t]+=old[t-1];
  Hit q;
  for(int a=1;a<=n;++a)for(int b=a;b<=n;++b)if(H[a][b]){
   int occ=x[b]-x[a-1],capacity=b-a+1-H[a][b];
   if(occ<=capacity)continue;
   q.bad=true;++q.multi;
   std::vector<Limit>E;int accounted=0;
   for(int v=1;v<=std::min(d,b-a+1);++v){
    int l=std::max(1,a+v-d),r=std::min(T,b-v+1);
    if(l>r)continue;
    int c=old[r]-old[l-1];accounted+=c;
    if(c>0&&-P.D[r][l-1]<=c-1)E.push_back({l,r,c-1});
   }
   assert(accounted==occ);
   if(E.empty()){q.dead=true;return q;}
   if(E.size()==1)q.single.push_back(E.front());
   else if(q.take.empty()||E.size()<q.take.size()||(E.size()==q.take.size()&&occ-capacity>q.debt)){
    q.a=a;q.b=b;q.debt=occ-capacity;q.take=std::move(E);
   }
   if(!wide)break;
  }
  return q;
 }
};
struct Model {
 const rootless_word::Model&M;
 const ownedprobe::Input&g;
 std::vector<std::vector<int>> W;
 int n=0,k=0,d=0;
 bool inScope=false,okay=false;
 Fee fee;
 std::vector<int>f,offset,ext;
 Dates word,outs;
 std::vector<std::pair<int,int>> wordArc;
 Model(const rootless_word::Model&M,std::vector<std::vector<int>>w):M(M),g(M.g),W(std::move(w)),n(g.n),k(W.size()),
  f(n+1,-1),offset(n+1),word(k){
  if(!M.ok||W.empty()||W.front().empty())return;d=W.front().size();
  fee=uniformFee(g,W);if(!fee.known)return;
  for(int j=0;j<k;++j){
   int l=1,h=n-d+1;
   for(int i=0;i<d;++i){
    int x=W[j][i];f[x]=j;offset[x]=i;
    l=std::max(l,M.L[x]-i);h=std::min(h,M.R[x]-i);
   }
   word[j]={l,h};
  }
  for(int x=1;x<=n;++x)if(f[x]<0)ext.push_back(x),outs.emplace_back(M.L[x],M.R[x]);
  bool internal=true;
  for(auto[x,y]:g.arcs){
   if((f[x]<0)!=(f[y]<0))return;
   if(f[x]>=0){
    if(f[x]==f[y])internal&=offset[x]<offset[y];
    else wordArc.emplace_back(f[x],f[y]);
   }
  }
  inScope=true;okay=internal&&close(word,wordArc,d);
 }
 std::vector<int> decode(std::span<const int> starts)const{
  if(!okay)return{};
  auto L=match(word,starts);if(L.empty())return{};
  std::vector<int>w(n),holes;
  for(int i=0;i<k;++i)for(int j=0;j<d;++j){int t=starts[i]+j;assert(!w[t-1]);w[t-1]=W[L[i]][j];}
  for(int t=1;t<=n;++t)if(!w[t-1])holes.push_back(t);
  auto R=match(outs,holes);if(holes.size()!=R.size())return{};
  for(int j=0;j<int(R.size());++j)w[holes[j]-1]=ext[R[j]];
  return w;
 }
};
struct Result {
 bool known=false,ok=false,complete=true;
 int nodes=0,edges=0,baseNecessary=0,firstDebt=0,solo=0,multibranch=0,unaffordable=0,calendarDead=0,depth=0;
 long long work=0;
 I min=LLONG_MAX,first=0;
 std::vector<int> starts,word,root,firstUnclipped;
 ownedprobe::Value v;
};
template<class Stop>
Result solve(const Model& M,int cap,Stop stop,bool preflight=true,
             std::span<const unsigned char>allowed={}){
 Result R;R.known=M.inScope;
 if(!R.known||!M.okay)return R;
 Outside X(M.n,M.d,M.d,M.k,M.outs);
 if(!X.ok){++R.calendarDead;return R;}
 auto q=make(M.n,M.d,M.d,M.word,allowed,stop,preflight?std::span<const Limit>(X.necessary):std::span<const Limit>());
 R.baseNecessary=preflight?X.necessary.size():0;R.work=q.relax;
 if(!q.complete){R.complete=false;return R;}
 if(!q.possible){++R.calendarDead;return R;}
 auto act=[&](auto& self,Profile F,int depth)->void{
  if(R.nodes>=cap||stop()||depth>(M.n>300?40:500)){R.complete=false;return;}
  ++R.nodes;R.depth=std::max(R.depth,depth);
  bool first=R.nodes==1;
  while(!stop()){
   if(!F.possible){++R.calendarDead;return;}
   auto s=F.range(M.fee.slope>=0);
   I fee=M.fee.constant+M.fee.slope*std::accumulate(s.begin(),s.end(),I(0));
   if(first){R.root=s;R.first=fee;first=false;}
   if(fee>=R.min||fee>M.g.B){++R.unaffordable;return;}
   auto H=X.observe(F,s);
   if(!H.bad){
    auto w=M.decode(s);assert(!w.empty());auto v=ownedprobe::full(M.g,w);assert(!v.reason&&v.c==fee);
    R.ok=true;R.min=fee;R.v=v;R.starts=std::move(s);R.word=std::move(w);return;
   }
   if(R.nodes==1&&R.firstDebt==0)R.firstDebt=H.multi;
   if(H.dead){++R.calendarDead;return;}
   if(!H.single.empty()){
    int updates=0;
    for(auto[a,b,c]:H.single)if(F.D[a-1][b]>c){
     if(stop()){R.complete=false;return;}
     ++R.solo;++updates;F.bound(a-1,b,c);
     if(!F.possible){++R.calendarDead;return;}
    }
    assert(updates);continue;
   }
   assert(!H.take.empty());
   // Across all overlap layers, retaining every currently witnessed count
   // retains this Hall overload. Some whole layer must lose one or more
   // starts, so branch on cumulative capacities, not on arbitrary slots.
   for(auto[a,b,c]:H.take){
    if(stop()||R.nodes>=cap){R.complete=false;return;}
    auto J=F;J.bound(a-1,b,c);++R.multibranch;
    self(self,std::move(J),depth+1);
   }
   return;
  }
  R.complete=false;
 };
 act(act,std::move(q),0);
 return R;
}
}
namespace anonymous_word {
struct Assign{
 bool complete=true,ok=false;
 I cost=LLONG_MAX;
 long long work=0;
 std::vector<int>where;
};
template<class Stop>
Assign biject(const std::vector<std::vector<I>>& C,const Dates&range,Stop stop){
 Assign R;const I big=I(1)<<60;int n=C.size();
 std::vector<I> u(n+1),v(n+1),s(n+1);
 std::vector<int>p(n+1),prev(n+1);
 std::vector<unsigned char> used(n+1);
 for(int l=1;l<=n;++l){
  if(stop()){R.complete=false;return R;}
  p[0]=l;std::fill(s.begin(),s.end(),big);std::fill(used.begin(),used.end(),0);
  int x=0;
  do{
   used[x]=1;int a=p[x];I least=big;int y=0;
   for(int j=1;j<=n;++j)if(!used[j]){
    if((++R.work&4095)==0&&stop()){R.complete=false;return R;}
    if(range[a-1].first<=j-1&&j-1<=range[a-1].second){
     I w=C[a-1][j-1]-u[a]-v[j];
     if(w<s[j])s[j]=w,prev[j]=x;
    }
    if(s[j]<least)least=s[j],y=j;
   }
   if(y==0)return R;
   for(int j=0;j<=n;++j)if(used[j])u[p[j]]+=least,v[j]-=least;else if(s[j]<big)s[j]-=least;
   x=y;
  }while(p[x]);
  for(;x;){int y=prev[x];p[x]=p[y];x=y;}
 }
 R.where.resize(n);R.cost=0;
 for(int j=1;j<=n;++j){
  int x=p[j]-1;assert(x>=0&&range[x].first<=j-1&&j-1<=range[x].second);
  R.where[x]=j-1;R.cost+=C[x][j-1];
 }
 assert(R.cost==-v[0]);R.ok=true;return R;
}
struct Labeled {
 bool inScope=false,ok=false,complete=true,exactScore=false;
 int calls=0,intersections=0,changed=0;
 I key=LLONG_MAX,oldG=0;
 long long relax=0;
 ownedprobe::Value v;
 std::vector<int>w,labels;
};
template<class Stop>
Labeled label(const Model&M,std::span<const int> start,const std::vector<int>&base,int cap,Stop stop){
 Labeled R;
 if(!M.okay||int(start.size())!=M.k||int(base.size())!=M.n)return R;
 for(int j=1;j<M.k;++j)if(start[j]-start[j-1]<=M.d)return R;
 auto before=ownedprobe::full(M.g,base);if(before.reason)return R;
 R.inScope=true;R.oldG=before.g;
 Dates domain(M.k);
 bool riskNeutral=true;
 std::vector<std::vector<I>> C(M.k,std::vector<I>(M.k));
 I H=std::max<I>(1,before.g);
 for(int x=0;x<M.k;++x){
  auto[l,r]=M.word[x];int a=std::lower_bound(start.begin(),start.end(),l)-start.begin();
  int b=std::upper_bound(start.begin(),start.end(),r)-start.begin()-1;domain[x]={a,b};
  for(int j=0;j<M.k;++j){
   int a=start[j]>1?base[start[j]-2]:0,b=start[j]+M.d<=M.n?base[start[j]+M.d-1]:0;
   int ing=M.W[x].front(),out=M.W[x].back();
   I g=M.g.at(M.g.S,a,ing)+M.g.at(M.g.S,out,b);
   I risk=M.g.at(M.g.R,a,ing)+M.g.at(M.g.R,out,b);
   if(j==0){}else riskNeutral&=risk==M.g.at(M.g.R,start[0]>1?base[start[0]-2]:0,ing)
       +M.g.at(M.g.R,out,start[0]+M.d<=M.n?base[start[0]+M.d-1]:0);
   C[x][j]=-1000000LL*g+2*H*risk;
  }
 }
 auto act=[&](auto& self,Dates D)->void{
  if(R.calls>=cap||stop()){R.complete=false;return;}
  for(auto[l,r]:D)if(l>r)return;
  ++R.calls;auto q=biject(C,D,stop);R.relax+=q.work;
  if(!q.complete){R.complete=false;return;}
  if(!q.ok||q.cost>=R.key)return;
  for(auto[a,b]:M.wordArc)if(q.where[a]>=q.where[b]){
   ++R.intersections;int h=(q.where[a]+q.where[b])/2;
   auto T=D;T[a].second=std::min(T[a].second,h);self(self,std::move(T));
   if(!R.complete)return;
   D[b].first=std::max(D[b].first,h+1);self(self,std::move(D));return;
  }
  auto w=base;
  for(int x=0;x<M.k;++x)
   std::copy(M.W[x].begin(),M.W[x].end(),w.begin()+start[q.where[x]]-1);
  auto v=ownedprobe::full(M.g,w);
  assert(!v.reason&&v.c==before.c);
  R.ok=true;R.key=q.cost;R.v=v;R.w=std::move(w);R.labels=std::move(q.where);
 };
 act(act,std::move(domain));
 if(R.ok){
  R.exactScore=riskNeutral&&R.complete;
  for(int j=0;j<M.k;++j)R.changed+=base[start[j]-1]!=R.w[start[j]-1];
 }
 return R;
}
}
using namespace std;
int main(int argc,char**argv){
 ownedprobe::Input g;g.load(cin);const int n=g.n;
 rootless_word::Model T(g);if(!T.ok)return 2;
 int high=*max_element(g.S.begin(),g.S.end());if(!high)return 3;
 vector<int>p(n+1),s(n+1);int edges=0;
 bool only=true,risk=true;
 for(int x=1;x<=n;++x)for(int y=1;y<=n;++y){
  int z=g.at(g.S,x,y);risk&=g.at(g.R,x,y)==0;
  if(z==high){if(x==y||p[y]||s[x])return 3;p[y]=x;s[x]=y;++edges;}
  else if(z)only=false;
 }
 vector<vector<int>>W;int seen=0;
 for(int i=1;i<=n;++i)if(!p[i]&&s[i]){
  vector<int>w;for(int x=i;x;x=s[x]){w.push_back(x);seen+=s[x]!=0;}
  W.push_back(std::move(w));
 }
 if(seen!=edges||W.empty())return 4;
 anonymous_word::Model M(T,W);if(!M.inScope)return 4;
 auto end=clock()+clock_t(2.25*CLOCKS_PER_SEC);
 bool pre=argc<2||std::string(argv[1])!="without-layers";
 bool labels=argc<2||std::string(argv[1])!="without-labels";
 auto z=anonymous_word::solve(M,190,[&]{return clock()>=end;},pre);
 cerr<<setprecision(16)<<"AW "<<M.k<<" d "<<M.d<<" ext "<<M.ext.size()<<" known "<<z.known<<" yes "<<z.ok
     <<" done "<<z.complete<<" C0 "<<z.first<<" C "<<(z.ok?z.min:-1)<<" B "<<g.B<<" score "<<z.v.val(g)
     <<" necessary "<<z.baseNecessary<<" scopes "<<z.nodes<<" singles "<<z.solo<<" multi "<<z.multibranch
     <<" hall "<<z.firstDebt<<" lower "<<z.unaffordable<<" calendarDead "<<z.calendarDead<<" FloydOps "<<z.work;
 if(!z.ok){cerr<<"\n";return 5;}
 auto original=z.v;
 if(labels){
  auto z0=anonymous_word::label(M,z.starts,z.word,140,[&]{return clock()>=end;});
  cerr<<" labelScope "<<z0.inScope<<" labelChanges "<<z0.changed<<" labelCalls "<<z0.calls
      <<" exactLabels "<<z0.exactScore<<" beforeLabel "<<original.val(g);
  if(z0.ok&&z0.v.val(g)>z.v.val(g)+1.e-13)z.word=std::move(z0.w),z.v=z0.v;
 }
 const auto v=ownedprobe::full(g,z.word);assert(!v.reason&&v.c==z.v.c);
 cerr<<" final "<<v.val(g);
 long long global=g.Cbase;
 for(int x=1;x<=n;++x)for(int y=1;y<x;++y)global+=min(T.cost(x,y),T.cost(y,x));
 long long G=g.Q;
 int loss=high;
 for(int x=1;x<=n;++x)for(int y=1;y<=n;++y)if(int s=g.at(g.S,x,y);s>0){G+=s;loss=min(loss,s);}
 bool absolute=z.complete&&risk&&v.g==G&&
  static_cast<__int128>(v.c-global)*G<static_cast<__int128>(loss)*g.B;
 cerr<<" globalFeeLower "<<global<<" globallyOptimal "<<absolute<<" starts";
 for(int t:z.starts)cerr<<" "<<t;cerr<<"\n";
 for(int j=0;j<n;++j)cout<<z.word[j]<<(j+1==n?'\n':' ');
 return 0;
}
