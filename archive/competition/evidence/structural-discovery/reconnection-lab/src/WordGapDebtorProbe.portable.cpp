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
namespace interval_warm {
using I=long long;constexpr I inf=std::numeric_limits<I>::max()/8;
struct Flow{
 struct Edge{int to,rev,cap;I cost;};
 std::vector<std::vector<Edge>> e;
 long long work=0;
 explicit Flow(int n=0):e(n){}
 int node(){e.emplace_back();return int(e.size())-1;}
 int edge(int x,int y,int cap,I cost){
  int i=e[x].size();e[x].push_back({y,int(e[y].size()),cap,cost});
  e[y].push_back({x,i,0,-cost});return i;
 }
 int sent(int a,int j)const{auto v=e[a][j];return e[v.to][v.rev].cap;}
 void send(int a,int j){
  auto& v=e[a][j];assert(v.cap);--v.cap;++e[v.to][v.rev].cap;
 }
 template<class Stop>
 std::pair<int,I> augment(int s,int t,std::vector<I>& price,Stop stop){
  std::vector<I>d(e.size(),inf);std::vector<int>from(e.size(),-1),path(e.size(),-1);
  using K=std::pair<I,int>;
  std::priority_queue<K,std::vector<K>,std::greater<K>> Q;
  d[s]=0;Q.push({0,s});
  while(!Q.empty()){
   auto [w,x]=Q.top();Q.pop();if(w!=d[x])continue;
   for(int i=0;i<int(e[x].size());++i){
    if((++work&1023)==0&&stop())return {-1,0};
    auto a=e[x][i];if(!a.cap)continue;
    I c=a.cost+price[x]-price[a.to];assert(c>=0);
    if(w+c<d[a.to])d[a.to]=w+c,from[a.to]=x,path[a.to]=i,Q.push({d[a.to],a.to});
   }
  }
  if(d[t]==inf)return {0,0};
  I cost=0;
  for(int x=t;x!=s;x=from[x]){
   assert(from[x]>=0);cost+=e[from[x]][path[x]].cost;send(from[x],path[x]);
  }
  I furthest=0;for(I x:d)if(x!=inf)furthest=std::max(furthest,x);
  for(int x=0;x<int(d.size());++x)price[x]+=d[x]<inf?d[x]:furthest;
  return {1,cost};
 }
};
}
namespace word_gap_flow {
using I=long long;
constexpr I inf=std::numeric_limits<I>::max()/8;
using Quote=std::vector<std::vector<I>>;
struct Domain {
 std::vector<int> L,R,gL,gR;
 std::vector<std::bitset<501>> off;
 std::vector<std::pair<int,int>> guard,order; // only order also fixes physical precedence inside a gap.
};
struct Tape {
 interval_warm::Flow f;
 std::vector<interval_warm::I> phi;
 std::vector<int> lower,path,external;
 std::vector<std::vector<std::pair<int,int>>> links;
 int firstOut=0,chain=0,n=0;
 I fee=inf,key=inf;
};
struct Relax {
 bool ok=false,complete=true;
 I fee=inf,rank=inf;
 int edges=0,aug=0;
 long long work=0;
 std::vector<int> where,volume,start,amount;
};
struct Geometry {
 int bad=0,gap=-1,x=0,y=0,bound=-1;
 std::vector<int> roster,word;
};
struct Opt {
 bool ok=false,complete=true;
 I fee=inf,rank=inf;
 int nodes=0,closed=0,branchD=0,branchDate=0,branchHall=0,flows=0;
 long long augment=0;
 Relax root,points;
 Geometry plan;
 ownedprobe::Value real;
};
struct Model {
 const rootless_word::Model&M;
 const ownedprobe::Input&g;
 int n=0,k=0,m=0;
 I constant=0;
 bool ok=false,exactFee=false;
 std::vector<std::vector<int>> W;
 std::vector<int> own,offset,position,prefix,head,ext;
 std::vector<std::vector<I>> price;
 Domain bounds;
 explicit Model(const rootless_word::Model& M,std::vector<std::vector<int>> w):
  M(M),g(M.g),n(g.n),k(w.size()),W(std::move(w)),own(n+1,-1),offset(n+1),position(n+1),prefix(k+1),head(k+1){
  if(!M.ok||k<1||k>n)return;
  bounds.L.resize(k);bounds.R.resize(k);bounds.gL.resize(n+1);bounds.gR.resize(n+1);
  bounds.off.resize(n+1);
  for(int j=0;j<k;++j){
   if(W[j].empty())return;
   prefix[j+1]=prefix[j]+W[j].size();
   for(int i=0;i<int(W[j].size());++i){
    int x=W[j][i];if(x<1||x>n||own[x]>=0)return;own[x]=j;offset[x]=i;position[x]=prefix[j]+i;
   }
  }
  for(int x=1;x<=n;++x)if(own[x]<0)ext.push_back(x);
  m=ext.size();
  for(int j=0;j<k;++j){
   int l=0,r=m;
   for(int x:W[j])l=std::max(l,M.L[x]-1-position[x]),r=std::min(r,M.R[x]-1-position[x]);
   if(l>r)return;bounds.L[j]=l;bounds.R[j]=r;
  }
  for(int x:ext){
   bounds.gR[x]=k;
   for(int y=1;y<=n;++y)if(own[y]>=0){
    if(M.before[x].test(y))bounds.gL[x]=std::max(bounds.gL[x],own[y]+1);
    if(M.before[y].test(x))bounds.gR[x]=std::min(bounds.gR[x],own[y]);
   }
   if(bounds.gL[x]>bounds.gR[x])return;
  }
  for(int i=1;i<=n;++i)if(own[i]>=0)for(int j=1;j<=n;++j)
   if(own[j]>=0&&M.before[j].test(i)&&position[i]>=position[j])return;
  constant=g.Cbase;I mass=0;
  std::vector<I> O(k+1),P(k+1);
  for(int j=0;j<k;++j){
   for(int x:W[j]){constant+=mass*g.P[x];mass+=g.O[x];P[j+1]+=g.P[x];}
   O[j+1]=mass;P[j+1]+=P[j];
  }
  exactFee=true;
  for(int j=0;j<m;++j)for(int i=0;i<j;++i){
   int x=ext[i],y=ext[j];
   I a=M.cost(x,y),b=M.cost(y,x);
   bool left=M.before[y].test(x),right=M.before[x].test(y);assert(!left||!right);
   constant+=left?a:right?b:std::min(a,b);
   if(!left&&!right&&a!=b)exactFee=false;
  }
  price.assign(n+1,std::vector<I>(k+1));
  for(int x:ext)for(int j=0;j<=k;++j)price[x][j]=O[j]*g.P[x]+g.O[x]*(P[k]-P[j]);
  ok=true;
 }
 bool normalize(Domain&d)const{
  for(int j=1;j<k;++j)d.L[j]=std::max(d.L[j],d.L[j-1]);
  for(int j=k-1;j-->0;)d.R[j]=std::min(d.R[j],d.R[j+1]);
  for(int j=0;j<k;++j)if(d.L[j]>d.R[j])return false;
  for(int x:ext){
   while(d.gL[x]<=d.gR[x]&&d.off[x].test(d.gL[x]))++d.gL[x];
   while(d.gL[x]<=d.gR[x]&&d.off[x].test(d.gR[x]))--d.gR[x];
   if(d.gL[x]>d.gR[x])return false;
  }
  for(const auto* E:{&d.guard,&d.order})for(auto[x,y]:*E){
   assert(own[x]<0&&own[y]<0);
   d.gL[y]=std::max(d.gL[y],d.gL[x]);d.gR[x]=std::min(d.gR[x],d.gR[y]);}
  // A partial original precedence propagation is always necessary:
  // predecessor gap <= successor gap (doesn't force actual positions).
  for(int x:M.top)if(own[x]<0)for(int y:M.next[x])if(own[y]<0)d.gL[y]=std::max(d.gL[y],d.gL[x]);
  for(auto it=M.top.rbegin();it!=M.top.rend();++it)if(own[*it]<0)for(int y:M.next[*it])if(own[y]<0)d.gR[*it]=std::min(d.gR[*it],d.gR[y]);
  for(int x:ext)if(d.gL[x]>d.gR[x])return false;
  return true;
 }
 template<class Stop>
 Relax solveFlow(Domain d,Stop stop,const Quote* quote=nullptr,Tape* save=nullptr)const{
  Relax z;if(!ok||!normalize(d))return z;
  assert(!quote||quote->size()==size_t(n+1));
  auto rent=[&](int x,int j)->I{return quote?(*quote)[x][j]:0;};
  using interval_warm::Flow;
  int s=1,i0=2,p=i0+m,t=p+k+1,TT=t+1;
  Flow F(TT+1);
  std::vector<int>B(TT+1),edge(k);
  B[s]=m;B[t]=-m;
  std::vector<std::vector<std::pair<int,int>>> data(m);
  for(int j=0;j<m;++j){
   if(stop()){z.complete=false;return z;}
   int x=ext[j];F.edge(s,i0+j,1,0);
   for(int i=d.gL[x];i<=d.gR[x];++i)if(!d.off[x].test(i)){
    I q=rent(x,i);assert(q>=0);
    int e=F.edge(i0+j,p+i,1,price[x][i]+q);++z.edges;data[j].emplace_back(e,i);
   }
   if(data[j].empty())return z;
  }
  for(int j=0;j<k;++j){
   edge[j]=F.edge(p+j,p+j+1,d.R[j]-d.L[j],0);
   B[p+j]-=d.L[j];B[p+j+1]+=d.L[j];
  }
  F.edge(p+k,t,m,0);int need=0;
  for(int j=1;j<TT;++j){
   if(B[j]>0)need+=B[j],F.edge(0,j,B[j],0);
   if(B[j]<0)F.edge(j,TT,-B[j],0);
  }
  std::vector<interval_warm::I> phi(TT+1);
  I value=constant;
  for(int j=0;j<need;++j){
   if(stop()){z.complete=false;return z;}
   auto[a,b]=F.augment(0,TT,phi,stop);++z.aug;z.work=F.work;
   if(a<0){z.complete=false;return z;}if(!a)return z;value+=b;
  }
  z.where.assign(n+1,-1);z.volume.assign(k+1,0);z.start.resize(k);z.amount.resize(k);
  I checked=constant,soft=0;
  for(int j=0;j<m;++j)for(auto[e,i]:data[j])if(F.sent(i0+j,e)){
   int x=ext[j];assert(z.where[x]<0);z.where[x]=i;++z.volume[i];checked+=price[x][i];soft+=rent(x,i);
  }
  for(int x:ext)assert(z.where[x]>=0);
  int l=0;
  for(int j=0;j<k;++j){
   z.amount[j]=F.sent(p+j,edge[j])+d.L[j];
   l+=z.volume[j];assert(z.amount[j]==l);z.start[j]=prefix[j]+l+1;
  }
  assert(l+z.volume[k]==m&&checked+soft==value);
  z.fee=checked;z.rank=value;z.ok=true;
  if(save){
   save->f=std::move(F);save->phi=std::move(phi);save->lower=std::move(d.L);
   save->links=std::move(data);save->path=std::move(edge);save->external=ext;
   save->chain=p;save->firstOut=i0;save->n=n;save->fee=checked;save->key=value;
  }
  return z;
 }
 Geometry geometry(const Relax&z,const Domain* D=nullptr)const{
  Geometry q;assert(z.ok);q.word.assign(n,0);
  std::vector<std::vector<int>> R(k+1);
  std::vector<int> L(n+1),H(n+1);
  for(int j=0;j<k;++j)for(int i=0;i<int(W[j].size());++i)q.word[z.start[j]+i-1]=W[j][i];
  for(int x:ext){int j=z.where[x];R[j].push_back(x);}
  for(auto[x,y]:g.arcs)if(own[x]<0&&own[y]<0&&z.where[x]>z.where[y]){
   q.bad=1;q.x=x;q.y=y;return q;
  }
  if(D)for(const auto* E:{&D->guard,&D->order})for(auto[x,y]:*E)if(z.where[x]>z.where[y]){
   q.bad=1;q.x=x;q.y=y;return q;
  }
  for(int j=0;j<=k;++j){
   int a=j?z.start[j-1]+int(W[j-1].size()):1,b=j<k?z.start[j]-1:n;
   assert(b-a+1==int(R[j].size()));
   for(int x:R[j]){
    L[x]=std::max(a,M.L[x]);H[x]=std::min(b,M.R[x]);
    if(L[x]>H[x]){q.bad=2;q.x=x;q.gap=j;q.bound=L[x]>b?0:1;return q;}
   }
  }
  const auto* E=&M.next;const auto* ord=&M.top;
  std::vector<std::vector<int>> augmented;
  std::vector<int> augTop,degree;
  if(D&&!D->order.empty()){
   degree.resize(n+1);augmented.resize(n+1);
   auto push=[&](int x,int y){if(own[x]<0&&own[y]<0&&z.where[x]==z.where[y]){
    augmented[x].push_back(y);++degree[y];
   }};
   for(auto[x,y]:g.arcs)push(x,y);
   for(auto[x,y]:D->order)push(x,y);
   for(int x:ext)if(!degree[x])augTop.push_back(x);
   for(int j=0;j<int(augTop.size());++j)for(int y:augmented[augTop[j]])if(--degree[y]==0)augTop.push_back(y);
   if(int(augTop.size())<m){q.bad=4;return q;}
   E=&augmented;ord=&augTop;
  }
  for(int x:*ord)if(own[x]<0)for(int y:(*E)[x])if(own[y]<0&&z.where[x]==z.where[y])L[y]=std::max(L[y],L[x]+1);
  for(auto it=ord->rbegin();it!=ord->rend();++it)if(own[*it]<0)
   for(int y:(*E)[*it])if(own[y]<0&&z.where[*it]==z.where[y])H[*it]=std::min(H[*it],H[y]-1);
  for(int j=0;j<=k;++j){
   int a=j?z.start[j-1]+int(W[j-1].size()):1,b=j<k?z.start[j]-1:n;
   for(int x:R[j])if(L[x]>H[x]){q.bad=3;q.gap=j;q.roster=std::move(R[j]);return q;}
   sort(R[j].begin(),R[j].end(),[&](int x,int y){return std::pair{L[x],H[x]}<std::pair{L[y],H[y]};});
   std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>,std::greater<std::pair<int,int>>> ready;
   int i=0;
   for(int t=a;t<=b;++t){
    while(i<int(R[j].size())&&L[R[j][i]]<=t){int x=R[j][i++];ready.emplace(H[x],x);}
    if(ready.empty()||ready.top().first<t){q.bad=3;q.gap=j;q.roster=std::move(R[j]);return q;}
    auto[d,x]=ready.top();ready.pop();q.word[t-1]=x;
   }
   assert(ready.empty()&&i==int(R[j].size()));
  }
  return q;
 }
 template<class Stop>
 Opt solve(Domain initial,int cap,Stop stop,const Quote* quote=nullptr)const{
  Opt R;if(!ok)return R;
  auto dfs=[&](auto&self,Domain d)->void{
   if(stop()||R.nodes>=cap){R.complete=false;return;}++R.nodes;
   auto z=solveFlow(d,stop,quote);++R.flows;R.augment+=z.aug;
   if(R.nodes==1)R.root=z;
   if(!z.complete){R.complete=false;return;}
   if(!z.ok||z.rank>=R.rank||(!quote&&z.fee>g.B)){++R.closed;return;}
   auto q=geometry(z,&d);
   if(!q.bad){
    auto v=ownedprobe::full(g,q.word);assert((v.reason==0||v.reason==4)&&v.c>=z.fee);
    if(exactFee)assert(v.c==z.fee&&(quote||!v.reason));
    R.ok=true;R.fee=z.fee;R.rank=z.rank;R.real=v;R.points=std::move(z);R.plan=std::move(q);return;
   }
   if(q.bad==1){
    ++R.branchD;int x=q.x,y=q.y,h=(z.where[x]+z.where[y])/2;
    auto a=d;a.gR[x]=std::min(a.gR[x],h);self(self,std::move(a));
    if(R.complete){d.gL[y]=std::max(d.gL[y],h+1);self(self,std::move(d));}
   }else if(q.bad==2){
    ++R.branchDate;int j=q.gap,x=q.x;
    auto a=d;a.off[x].set(j);self(self,std::move(a));
    if(!R.complete)return;
    d.gL[x]=d.gR[x]=j;
    if(q.bound==0){ // actual gap ends too early; only enlarge its leading cumulative volume
     if(j<k){d.L[j]=std::max(d.L[j],M.L[x]-prefix[j]);self(self,std::move(d));}
    }else if(j>0){
     d.R[j-1]=std::min(d.R[j-1],M.R[x]-prefix[j]-1);self(self,std::move(d));
    }
   }else if(q.bad==4){
    // Every added edge is a real precedence throughout this scope.
    // A witnessed directed cycle cannot be repaired by any allocation.
    ++R.closed;
   }else{
    int j=q.gap;++R.branchHall;
    for(int i:{j-1,j})if(i>=0&&i<k){
     int x=z.amount[i];
     if(d.L[i]<x){auto a=d;a.R[i]=x-1;self(self,std::move(a));if(!R.complete)return;}
     if(d.R[i]>x){auto a=d;a.L[i]=x+1;self(self,std::move(a));if(!R.complete)return;}
     d.L[i]=d.R[i]=x;
    }
    for(int x:q.roster){
     auto a=d;a.off[x].set(j);self(self,std::move(a));if(!R.complete)return;
     d.gL[x]=d.gR[x]=j;
    }
   }
  };
  dfs(dfs,std::move(initial));return R;
 }
 template<class Stop>
 Opt solve(int cap,Stop stop)const{return solve(bounds,cap,stop);}
 Relax decode(const Domain&d,std::span<const int> ids)const{
  Relax r;assert(ids.size()==static_cast<size_t>(n+1));
  r.where.assign(ids.begin(),ids.end());r.volume.assign(k+1,0);r.start.resize(k);r.amount.resize(k);
  r.fee=constant;
  for(int x:ext){int j=r.where[x];if(j<d.gL[x]||j>d.gR[x]||d.off[x].test(j))return r;
   ++r.volume[j];r.fee+=price[x][j];
  }
  int n0=0;
  for(int j=0;j<k;++j){
   n0+=r.volume[j];r.amount[j]=n0;r.start[j]=prefix[j]+n0+1;
   if(n0<d.L[j]||n0>d.R[j])return r;
  }
  r.rank=r.fee;r.ok=true;return r;
 }
};
}
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>
namespace boundary_cut {
using I=std::int64_t;
static constexpr I inf=I(1)<<58;
struct Arc{int u,v;I c;}; // cost c iff z[u]=1 and z[v]=0
struct Net{
 struct E{int to,pre;I c;};
 std::vector<E> e;
 std::vector<int> hd,lv,it,q;
 long long ops=0;bool interrupted=false;
 explicit Net(int n,int reserve):hd(n,-1),lv(n),it(n),q(n){e.reserve(reserve);}
 void add(int u,int v,I c){if(!c||u==v)return;assert(c>0&&c<=inf);e.push_back({v,hd[u],c});hd[u]=e.size()-1;
  e.push_back({u,hd[v],0});hd[v]=e.size()-1;}
 template<class Stop>bool check(Stop& stop){if(!(++ops&2047)&&stop())interrupted=true;return interrupted;}
 template<class Stop>bool bfs(int s,int t,Stop& stop){
  std::fill(lv.begin(),lv.end(),-1);lv[s]=0;int h=0,j=0;q[j++]=s;
  while(h<j){int u=q[h++];for(int i=hd[u];i>=0;i=e[i].pre){
    if(check(stop))return false;
    if(e[i].c>0&&lv[e[i].to]<0){lv[e[i].to]=lv[u]+1;q[j++]=e[i].to;}
  }}
  return lv[t]>=0;
 }
 template<class Stop>I dfs(int u,int t,I f,Stop& stop){
  if(u==t)return f;
  for(int&i=it[u];i>=0;i=e[i].pre){if(check(stop))return 0;
   auto& h=e[i];if(!h.c||lv[h.to]!=lv[u]+1)continue;
   I d=dfs(h.to,t,std::min(f,h.c),stop);if(interrupted)return 0;if(!d)continue;
   h.c-=d;e[i^1].c+=d;return d;
  }
  return 0;
 }
 template<class Stop>I run(int s,int t,Stop stop){
  I f=0;
  while(bfs(s,t,stop)){std::copy(hd.begin(),hd.end(),it.begin());
   for(I v;(v=dfs(s,t,inf,stop))>0;){f+=v;if(f>=inf)return f;}
   if(interrupted)break;
  }
  return f;
 }
};
enum class Envelope{exact,upper,lower};
struct Answer{
 bool complete=false,possible=false;
 I surrogate=inf,value=inf;
 int count=0;long long work=0;
 std::vector<int> label;
};
struct Model{
 int n;
 std::vector<I> left,right;
 std::vector<Arc> edges;
 std::vector<std::pair<int,int>> implication; // L(u) -> L(v)
 std::vector<int> pin; // -1 free, 0 R, 1 L
 explicit Model(int n):n(n),left(n),right(n),pin(n,-1){}
 bool isLegal(const std::vector<int>& a)const{
  if((int)a.size()!=n)return false;
  for(int i=0;i<n;++i)if(pin[i]>=0&&a[i]!=pin[i])return false;
  for(auto [u,v]:implication)if(a[u]&&!a[v])return false;return true;
 }
 I value(const std::vector<int>& a,I tax=0)const{
  I z=0;for(int i=0;i<n;++i)z+=a[i]?left[i]+tax:right[i];
  for(auto [u,v,c]:edges)if(a[u]&&!a[v])z+=c;return z;
 }
 I envelopeValue(const std::vector<int>& a,const std::vector<int>& old,Envelope mode,I tax=0)const{
  I z=0;for(int i=0;i<n;++i)z+=a[i]?left[i]+tax:right[i];
  for(auto [u,v,c]:edges)if(c>=0||mode==Envelope::exact)z+=c*(a[u]&&!a[v]);
  else if(mode==Envelope::lower){I x=c/2;z+=x*a[u]+(c-x)*(1-a[v]);}
  else if(old[u]&&!old[v])z+=c*(a[u]-a[v]);
  return z;
 }
 template<class Stop>Answer solve(const std::vector<int>& old,Envelope mode,I tax,Stop stop)const{
  Answer ans;Net F(n+2,2*(n+implication.size()+edges.size()));int s=n,t=n+1;I c0=0;
  std::vector<I>L=left,R=right;int k=0;
  for(auto [u,v,c]:edges){
   if((++k&2047)==0&&stop())return ans;
   if(c>=0){F.add(u,v,c);continue;}
   assert(mode!=Envelope::exact);
   if(mode==Envelope::lower){I x=c/2;L[u]+=x;R[v]+=c-x;}
   else if(old[u]&&!old[v]){L[u]+=c;R[v]+=c;c0-=c;}
  }
  for(int i=0;i<n;++i){I l=L[i]+tax,r=R[i];c0+=std::min(l,r);if(l>r)F.add(i,t,l-r);else if(l<r)F.add(s,i,r-l);
   if(pin[i]==1)F.add(s,i,inf);else if(pin[i]==0)F.add(i,t,inf);}
  for(auto [u,v]:implication)F.add(u,v,inf);
  I v=F.run(s,t,stop);ans.work=F.ops;
  if(F.interrupted)return ans;ans.complete=true;
  if(v>=inf)return ans;ans.possible=true;ans.surrogate=v+c0;
  for(int i=0;i<n;++i){int z=F.lv[i]>=0;ans.label.push_back(z);ans.count+=z;}
  assert(isLegal(ans.label));ans.value=value(ans.label,tax);return ans;
 }
 // Reach exact size by changing one eligible end of the closed ideal at a
 // time. Completeness refers to cardinality among feasible label sets only,
 // not optimality within that cardinality or real positions/score.
 template<class Stop>bool cardinality(std::vector<int>& a,int size,Stop stop)const{
  if(!isLegal(a)||size<0||size>n)return false;
  int k=std::accumulate(a.begin(),a.end(),0);if(k==size)return true;
  struct Inc{int p;I c;};
  std::vector<std::vector<int>> out(n),in(n);std::vector<std::vector<Inc>> near(n);
  std::vector<int> missing(n),used(n);std::vector<I> delta(n);int h=0;
  for(int u=0;u<n;++u)delta[u]=left[u]-right[u];
  for(auto [u,v]:implication){out[u].push_back(v);in[v].push_back(u);missing[u]+=!a[v];used[v]+=a[u];}
  for(auto [u,v,c]:edges){
   if(u==v)continue;
   if((++h&2047)==0&&stop())return false;
   delta[u]+=c*(1-a[v]);delta[v]-=c*a[u];near[u].push_back({v,c});near[v].push_back({u,c});
  }
  while(k!=size){
   if(stop())return false;
   int p=-1;I best=inf;int sign=k<size?1:-1;
   for(int i=0;i<n;++i)if(pin[i]<0&&((sign>0&&!a[i]&&!missing[i])||(sign<0&&a[i]&&!used[i]))){
    I v=delta[i]*sign;if(v<best)p=i,best=v;}
   if(p<0)return false;
   a[p]^=1;k+=sign;
   for(auto x:near[p])delta[x.p]-=sign*x.c;
   for(int v:in[p])missing[v]-=sign;
   for(int v:out[p])used[v]+=sign;
  }
  assert(isLegal(a));return true;
 }
};
}
namespace word_gap_cut {
using I=boundary_cut::I;
using boundary_cut::inf;
struct Pair{int x,y;I w;}; // Smith wants x before y.
struct Tax{std::vector<I>lo,hi;};
struct Bias {
 word_gap_flow::Quote rent;
 std::vector<Pair> bond;
 I value(std::span<const int>q,std::span<const int>ext)const{
  I z=0;for(int x:ext)z+=rent[x][q[x]];
  for(auto[x,y,w]:bond)z+=std::abs(q[x]-q[y])*w;
  return z;
 }
};
struct Shape{
 bool complete=true,ok=false,quota=false;
 I bound=inf,raw=inf,hard=inf,quoted=inf;
 std::vector<int>gap,amount,choice;
 std::vector<std::pair<int,int>> sparseFailure;
 long long work=0;
};
struct Recruit{
 bool proof=false,complete=true,coherent=false;
 int funds=0,rounds=0,good=0;
 long long work=0;
 I lower=-inf;
 Shape best;
};
struct Core{
 bool failed=false;
 I threshold=0,at=0;
 std::vector<Pair> atoms;
};
struct Frame{
 const word_gap_flow::Model& F;
 std::vector<int> id;
 std::vector<Pair>A;
 int n=0,m=0,k=0;
 explicit Frame(const word_gap_flow::Model&F):F(F),id(F.n+1,-1),n(F.n),m(F.m),k(F.k){
  for(int i=0;i<m;++i)id[F.ext[i]]=i;
  for(int i=0;i<m;++i)for(int j=0;j<i;++j){
   int x=F.ext[i],y=F.ext[j];
   if(F.M.before[x].test(y)||F.M.before[y].test(x))continue;
   I a=F.M.cost(x,y),b=F.M.cost(y,x);
   if(a<b)A.push_back({x,y,b-a});else if(a>b)A.push_back({y,x,a-b});
  }
 }
 int ix(int x,int h)const{assert(id[x]>=0&&h>=0&&h<k);return id[x]*k+h;}
 std::vector<int> touch(std::span<const int> q)const{
  std::vector<int> H;H.reserve(A.size());
  for(auto[x,y,w]:A){assert(q[x]>=0&&q[y]>=0);H.push_back(q[x]>q[y]?(q[x]+q[y])/2:-1);}
  return H;
 }
 std::vector<int> mix(const std::vector<std::vector<int>>&history,std::span<const int> weights,std::span<const int> exact={})const{
  assert(history.size()==weights.size());
  std::vector<int>H(A.size(),-1);
  for(int i=0;i<int(A.size());++i){
   auto[x,y,w]=A[i];int l=0,r=k-1,best=0;
   if(!exact.empty()&&exact[x]>exact[y])l=exact[y],r=exact[x]-1,best=-1;
   for(int h=l;h<=r;++h){
    int q=0;for(int t=0;t<int(history.size());++t)if(history[t][x]>h&&history[t][y]<=h)q+=weights[t];
    if(q>best)best=q,H[i]=h;
   }
   assert(exact.empty()||exact[x]<=exact[y]||H[i]>=0);
  }
  return H;
 }
 I price(std::span<const int> q,std::span<const int>h)const{
  assert(q.size()==size_t(n+1)&&h.size()==A.size());I z=F.constant;
  for(int x:F.ext){assert(q[x]>=0&&q[x]<=k);z+=F.price[x][q[x]];}
  for(int i=0;i<int(A.size());++i){
   auto[x,y,w]=A[i];int t=h[i];
   if(t>=0&&q[x]>t&&q[y]<=t)z+=w;
  }
  return z;
 }
 I cross(std::span<const int>q)const{
  I z=F.constant;
  for(int x:F.ext)z+=F.price[x][q[x]];
  for(auto[x,y,w]:A)if(q[x]>q[y])z+=w;
  return z;
 }
 I incident(std::span<const int> q)const{
  I z=F.constant;for(int x:F.ext)z+=F.price[x][q[x]];return z;
 }
 Core physical(std::span<const int> word,I ownIncident,I lowerIncident,I B)const{
  assert(int(word.size())==n);
  std::vector<int> at(n+1);for(int j=0;j<n;++j)at[word[j]]=j;
  Core r;r.threshold=lowerIncident;r.at=ownIncident;
  for(auto[x,y,w]:A)if(at[x]>at[y])r.at+=w,r.atoms.push_back({x,y,w});
  // Prefix by decreasing positive debt is a minimum-cardinality witness
  // given this center (prioritize avoiding a huge branch fanout).
  std::sort(r.atoms.begin(),r.atoms.end(),[](auto a,auto b){return a.w>b.w;});
  int c=0;
  while(c<int(r.atoms.size())&&r.threshold<=B)r.threshold+=r.atoms[c++].w;
  if(r.threshold<=B){r.atoms.clear();return r;}
  r.atoms.resize(c);r.failed=true;return r;
 }
 // Any true geometry in this scope pays at least the exact base incident
 // minimum plus every relative gap inversion in the chosen debt cover.
 Core enough(std::span<const int>q,I incidentFloor,I B)const{
  Core r;r.threshold=incidentFloor;r.at=cross(q);
  for(auto[x,y,w]:A)if(q[x]>q[y])r.atoms.push_back({x,y,w});
  std::sort(r.atoms.begin(),r.atoms.end(),[](auto a,auto b){return a.w>b.w;});
  int c=0;
  while(c<int(r.atoms.size())&&r.threshold<=B)r.threshold+=r.atoms[c++].w;
  if(r.threshold<=B){r.atoms.clear();return r;}
  r.atoms.resize(c);r.failed=true;return r;
 }
 template<class Stop>
 Shape cut(word_gap_flow::Domain D,std::span<const int>h,const Tax& tax,Stop stop,const Bias* Q=nullptr)const{
  Shape r;
  if(!F.ok||!F.normalize(D))return r;
  assert(tax.lo.size()==size_t(k)&&tax.hi.size()==size_t(k)&&h.size()==A.size());
  assert(!Q||Q->rent.size()==size_t(n+1));
  auto rent=[&](int x,int j)->I{return Q?Q->rent[x][j]:0;};
  boundary_cut::Model C(m*k);
  I base=F.constant;
  for(int j=0;j<k;++j){
   assert(tax.lo[j]>=0&&tax.hi[j]>=0);
   base+=tax.hi[j]*(m-D.R[j])+tax.lo[j]*(D.L[j]-m);
  }
  auto pin=[&](int v,int b){
   if(C.pin[v]>=0&&C.pin[v]!=b)return false;C.pin[v]=b;return true;
  };
  for(int x:F.ext){
   if(stop()){r.complete=false;return r;}
   base+=F.price[x][0]+rent(x,0);
   for(int j=0;j<k;++j){
    int p=ix(x,j);
    C.left[p]=F.price[x][j+1]-F.price[x][j]+rent(x,j+1)-rent(x,j)+tax.lo[j]-tax.hi[j];
    if(j)C.implication.emplace_back(p,p-1);
    if(j<D.gL[x]&&!pin(p,1))return r;
    if(j>=D.gR[x]&&!pin(p,0))return r;
   }
   for(int j=D.gL[x];j<=D.gR[x];++j)if(D.off[x].test(j)){
    if(j==0){if(!pin(ix(x,0),1))return r;}
    else if(j==k){if(!pin(ix(x,k-1),0))return r;}
    else C.implication.emplace_back(ix(x,j-1),ix(x,j));
   }
  }
  for(auto[x,y]:F.g.arcs)if(id[x]>=0&&id[y]>=0)
   for(int j=0;j<k;++j)C.implication.emplace_back(ix(x,j),ix(y,j));
  for(const auto* Q:{&D.guard,&D.order})for(auto[x,y]:*Q)
   for(int j=0;j<k;++j)C.implication.emplace_back(ix(x,j),ix(y,j));
  for(int j=0;j<int(A.size());++j){
   if((j&2047)==0&&stop()){r.complete=false;return r;}
   auto[x,y,w]=A[j];int z=h[j];
   if(z>=0){assert(z<k);C.edges.push_back({ix(x,z),ix(y,z),w});}
  }
  if(Q)for(auto[x,y,w]:Q->bond)for(int j=0;j<k;++j){
   assert(w>=0&&id[x]>=0&&id[y]>=0);int a=ix(x,j),b=ix(y,j);
   C.edges.push_back({a,b,w});C.edges.push_back({b,a,w});
  }
  auto z=C.solve({},boundary_cut::Envelope::exact,0,stop);
  r.work=z.work;r.complete=z.complete;if(!z.possible)return r;
  r.ok=true;r.quota=true;r.bound=z.value+base;r.gap.assign(n+1,-1);r.amount.assign(k,0);
  std::vector<int> vol(k+1);
  for(int x:F.ext){
   int g=0;for(int h=0;h<k;++h)g+=z.label[ix(x,h)];assert(g>=D.gL[x]&&g<=D.gR[x]&&!D.off[x].test(g));
   r.gap[x]=g;++vol[g];
  }
  I checked=price(r.gap,h);r.raw=checked;r.hard=cross(r.gap);
  if(Q)checked+=Q->value(r.gap,F.ext);
  r.quoted=checked;
  for(int j=0,l=0;j<k;++j){
   l+=vol[j];r.amount[j]=l;
   checked+=tax.hi[j]*(l-D.R[j])+tax.lo[j]*(D.L[j]-l);
   if(l<D.L[j])r.sparseFailure.emplace_back(j,l-D.L[j]),r.quota=false;
   if(l>D.R[j])r.sparseFailure.emplace_back(j,l-D.R[j]),r.quota=false;
  }
  assert(r.bound==checked&&r.hard>=r.raw);
  return r;
 }
 template<class Stop>
 Recruit iterate(word_gap_flow::Domain D,std::span<const int>h,int iter,I eta,Stop stop)const{
  Recruit r;if(!F.ok||!F.normalize(D)){r.proof=true;return r;}Tax T;T.lo.assign(k,0);T.hi.assign(k,0);
  for(int j=0;j<iter;++j){
   if(stop()){r.complete=false;break;}
   auto q=cut(D,h,T,stop);++r.rounds;r.work+=q.work;
   if(!q.complete){r.complete=false;break;}
   if(!q.ok){r.proof=true;break;}
   if(q.bound>r.lower)r.lower=q.bound,++r.good;
   if(q.bound>F.g.B){r.proof=true;break;}
   if(q.quota){
    if(!r.coherent||q.hard<r.best.hard)r.coherent=true,r.best=q;
    if(q.raw==q.bound)break;
   }
   for(int i=0;i<k;++i){
    I a=std::max<I>(1,eta>>(j/4));
    T.lo[i]=std::clamp(T.lo[i]+a*(D.L[i]-q.amount[i]),I(0),I(1)<<41);
    T.hi[i]=std::clamp(T.hi[i]+a*(q.amount[i]-D.R[i]),I(0),I(1)<<41);
   }
  }
  return r;
 }
};
}
namespace word_gap_debtor {
using word_gap_flow::I;using word_gap_flow::Model;using word_gap_flow::Relax;using word_gap_flow::Domain;
struct Result{
 bool ok=false,complete=true,provedNo=false;
 int visited=0,flows=0,quoted=0,tooDear=0,feeArms=0,orderArms=0,centerSubstitutions=0,capPrune=0,cache=0;
 I firstIncident=0,firstCap=0,firstFloor=0;
 ownedprobe::Value first,v;
 std::vector<int> firstWord,w;
 std::vector<word_gap_cut::Pair> firstCore;
};
inline bool realGeometry(const Model&F,const Domain&D,const Relax&q,std::span<const int> w){
 if(int(w.size())!=F.n||!q.ok)return false;
 std::vector<int> pos(F.n+1);
 for(int t=0;t<F.n;++t){
  int x=w[t];if(x<1||x>F.n||pos[x]||F.g.lo[x]>t+1||F.g.hi[x]<t+1)return false;
  pos[x]=t+1;
 }
 for(auto[x,y]:F.g.arcs)if(pos[x]>=pos[y])return false;
 for(auto[x,y]:D.order)if(pos[x]>=pos[y])return false;
 for(auto[x,y]:D.guard)if(q.where[x]>q.where[y])return false;
 for(int j=0;j<F.k;++j)
  if(!std::equal(F.W[j].begin(),F.W[j].end(),w.begin()+q.start[j]-1))return false;
 for(int x:F.ext){
  int j=q.where[x],l=j?q.start[j-1]+F.W[j-1].size():1,r=j<F.k?q.start[j]-1:F.n;
  if(pos[x]<l||pos[x]>r)return false;
 }
 return true;
}
inline std::vector<int> stable(const Model&F,std::span<const int> old,const Relax&r){
 std::vector<std::vector<int>> E(F.k+1);
 for(int x:old)if(F.own[x]<0)E[r.where[x]].push_back(x);
 std::vector<int>w;
 for(int i=0;i<=F.k;++i){
  w.insert(w.end(),E[i].begin(),E[i].end());
  if(i<F.k)w.insert(w.end(),F.W[i].begin(),F.W[i].end());
 }
 return w;
}
inline double soft(const ownedprobe::Input&g,const ownedprobe::Value&a){
 auto x=a;x.reason=0;return x.val(g);
}
template<class Stop>
Result run(const Model&F,const word_gap_flow::Quote&pref,std::span<const int>old,
           int cap,int inner,Stop stop,bool early=true,bool cash=true){
 Result r;if(!F.ok){r.provedNo=true;return r;}
 assert(pref.size()==size_t(F.n+1));
 word_gap_cut::Frame U(F);
 using Key=std::pair<I,std::vector<int>>;
 std::map<Key,bool> memo;
 auto visit=[&](auto& self,Domain d,I limit,I parentFloor)->bool{
  if(r.ok&&early)return true;
  if(r.visited>=cap||stop())return false;
  ++r.visited;
  if(limit<parentFloor||!F.normalize(d)){++r.capPrune;return true;}
  std::vector<int>sig;for(auto[x,y]:d.order)sig.push_back(x*(F.n+1)+y);
  std::sort(sig.begin(),sig.end());sig.erase(std::unique(sig.begin(),sig.end()),sig.end());
  Key key={limit,std::move(sig)};
  if(memo.contains(key)){++r.cache;return memo[key];}
  auto clk=[&]{return clock()+clock_t(CLOCKS_PER_SEC*std::clamp(.035+.000016*F.m*F.k,.055,.4));};
  auto qend=clk();
  auto q=F.solve(d,inner,[&]{return stop()||clock()>=qend;},&pref);r.flows+=q.flows;
  I floor=parentFloor;
  if(!q.ok||q.fee>limit){
   // No interpretation of a biased optimum as a proof of budget infeasibility.
   ++r.tooDear;qend=clk();
   auto p=F.solve(d,inner,[&]{return stop()||clock()>=qend;});r.flows+=p.flows;
   if(p.complete){
    if(!p.ok||p.fee>limit){memo[key]=true;++r.capPrune;return true;}
    floor=std::max(floor,p.fee);
   }
   if(!p.ok||p.fee>limit){memo[key]=false;return false;}
   q=std::move(p);
  }else ++r.quoted;
  assert(q.ok&&q.points.fee==q.fee&&q.fee<=limit&&q.fee>=floor);
  auto w=q.plan.word;auto v=q.real;assert(realGeometry(F,d,q.points,w));
  if(!old.empty()){
   auto z=stable(F,old,q.points);
   if(realGeometry(F,d,q.points,z)){
    auto out=ownedprobe::full(F.g,z);assert(out.reason==0||out.reason==4);
    if(soft(F.g,out)>soft(F.g,v)+1e-13)w=std::move(z),v=out,++r.centerSubstitutions;
   }
  }
  if(r.visited==1){r.first=v;r.firstIncident=q.fee;r.firstFloor=floor;r.firstWord=w;}
  if(!v.reason){
   if(!r.ok||v.val(F.g)>r.v.val(F.g)+1.e-13)r.ok=true,r.v=v,r.w=std::move(w);
   memo[key]=true;return true;
  }
  assert(v.reason==4);
  auto K=U.physical(w,q.fee,q.fee,F.g.B);
  assert(K.at==v.c&&K.failed);
  const I debt=K.threshold-q.fee;
  const I nextCap=F.g.B-debt;
  assert(nextCap<q.fee&&q.fee<=limit);
  if(r.visited==1)r.firstCore=K.atoms,r.firstCap=nextCap;
  bool complete=true;
  // Enumerate the incident-repayment branch once, then physical guard branches
  // in the retained geometry scope. It is a true-fee disjunction, NOT an assertion
  // that all future paid solutions have to reverse an old debt.
  if(cash){++r.feeArms;complete &= self(self,d,nextCap,floor);}
  else complete=false; // diagnostic loss of coverage, not a proof of infeasibility
  if(!(r.ok&&early))for(auto[x,y,w]:K.atoms){
   auto g=d;g.order.emplace_back(x,y);++r.orderArms;
   complete &= self(self,std::move(g),limit,floor);
   if(r.ok&&early)break;
   if(stop()||r.visited>=cap){complete=false;break;}
  }
  memo[key]=complete;
  return complete;
 };
 r.complete=visit(visit,F.bounds,F.g.B,F.constant);
 r.provedNo=r.complete&&!r.ok;return r;
}
}
using namespace std;
int main(int argc,char**argv){
 ownedprobe::Input g;g.load(cin);int n=g.n;
 rootless_word::Model M(g);if(!M.ok)return 2;
 int high=*max_element(g.S.begin(),g.S.end());if(!high)return 3;
 vector<int>pre(n+1),next(n+1);int edges=0;
 for(int x=1;x<=n;++x)for(int y=1;y<=n;++y)if(g.at(g.S,x,y)==high){
  if(x==y||next[x]||pre[y])return 3;next[x]=y;pre[y]=x;++edges;
 }
 vector<vector<int>>W;int seen=0;
 for(int x=1;x<=n;++x)if(!pre[x]&&next[x]){
  vector<int>v;for(int j=x;j;j=next[j]){v.push_back(j);seen+=next[j]!=0;}
  W.push_back(std::move(v));
 }
 if(seen!=edges||W.empty())return 4;
 vector<int>rank(n+1);for(int j=0;j<n;++j)rank[M.top[j]]=j;
 sort(W.begin(),W.end(),[&](auto&a,auto&b){return rank[a[0]]<rank[b[0]];});
 word_gap_flow::Model F(M,W);if(!F.ok)return 4;
 word_gap_flow::Quote P(n+1,vector<word_gap_flow::I>(F.k+1));
 for(int x:F.ext){
  int mx=0;vector<int> value(F.k+1);
  for(int j=0;j<=F.k;++j){
   value[j]= (j?g.at(g.S,F.W[j-1].back(),x):0) + (j<F.k?g.at(g.S,x,F.W[j].front()):0);
   mx=max(mx,value[j]);
  }
  for(int j=0;j<=F.k;++j)P[x][j]=(mx-value[j])/25;
 }
 auto end=clock()+clock_t(2.6*CLOCKS_PER_SEC);
 bool cash=argc==1||string(argv[1])!="order-only";
 auto z=word_gap_debtor::run(F,P,{},450,240,[&]{return clock()>=end;},true,cash);
 cerr<<setprecision(16)<<"WDEBT "<<F.k<<" ext "<<F.m<<" okay "<<z.ok<<" provedNo "<<z.provedNo<<" complete "<<z.complete
     <<" firstC "<<z.first.c<<" firstI "<<z.firstIncident<<" cap "<<z.firstCap<<" floor "<<z.firstFloor
     <<" C "<<z.v.c<<" B "<<g.B<<" score "<<z.v.val(g)<<" cover "<<z.firstCore.size()
     <<" visited "<<z.visited<<" cash "<<z.feeArms<<" order "<<z.orderArms<<" flows "<<z.flows
     <<" quoted "<<z.quoted<<" sparse "<<z.capPrune;
 if(z.ok){
  auto V=ownedprobe::full(g,z.w);assert(!V.reason&&V.c==z.v.c);
  vector<int> row(n+1);for(int j=0;j<n;++j)row[z.w[j]]=j+1;
  int flip=0;
  for(auto[x,y,w]:z.firstCore)flip+=row[x]<row[y];
  vector<int> gp(n+1,-1);
  for(int x:F.ext){gp[x]=0;for(auto&Q:F.W)gp[x]+=row[Q.front()]<row[x];}
  auto q=F.decode(F.bounds,gp);assert(q.ok);
  cerr<<" flip "<<flip<<" I "<<q.fee<<" originalEdges "<<V.g<<"\n";
  for(int j=0;j<n;++j)cout<<z.w[j]<<(j+1==n?'\n':' ');
  return 0;
 }
 cerr<<"\n";return 5;
}
