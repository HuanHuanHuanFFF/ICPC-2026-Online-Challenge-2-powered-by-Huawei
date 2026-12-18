#pragma once
#include "WarmRectangle.hpp"
namespace sparserect{
using meetjoin::Graph;using meetjoin::Root;using meetjoin::C;using meetjoin::Exact;
using meetjoin::Meet;using meetjoin::vector;using meetjoin::i64;
using meetjoin::Price;using meetjoin::Label;using meetjoin::nil;
using Bits=std::bitset<tb::MAXN>;
using PathVert=meetjoin::Vert;using EdgeRecord=meetjoin::Edge;
using Vert=rectangleannexk::Vert;
using Small=warmrect::Small;
struct Raw{
 const int n;
 vector<int>A,B,a,b;
 vector<Bits>p,q;
 Raw(vector<int>u,vector<int>v):n(u.size()-1),A(std::move(u)),B(std::move(v)),a(n+1),b(n+1),p(n+1),q(n+1){
  if(n<1||n>500||A.size()!=B.size()||A[0]||B[0])throw std::invalid_argument("sparse original rank coordinate");
  for(int i=1;i<=n;i++){
   int x=A[i],y=B[i];if(x<1||x>n||y<1||y>n||a[x]||b[y])throw std::invalid_argument("actual original tasks in both dimensions");
   a[x]=b[y]=i;
   p[i]=p[i-1];p[i][x]=1;q[i]=q[i-1];q[i][y]=1;
  }
 }
};
struct Bank{
 const Graph&d;
 Raw A,R;
 Bank(const Graph&g,const Root&P,const Root&Q):d(g),A(P.w,Q.w),R(meetjoin::reverse(P.w),meetjoin::reverse(Q.w)){
  if(A.n!=g.n)throw std::invalid_argument("original node count");
  for(int x=1;x<=g.n;x++){
   auto a=P.pos[x],b=Q.pos[x];
   for(int y:g.j[x].pre)if(P.pos[y]>=a||Q.pos[y]>=b)throw std::invalid_argument("sparse bank requires original DAG-safe old parents");
  }
 }
};
struct Rightmost{
 int cap=1;
 vector<int>m;
 explicit Rightmost(const vector<int>&a){
  const int n=int(a.size())-1;while(cap<n)cap*=2;
  m.resize(cap*2,n+1);
  for(int i=1;i<=n;i++)m[cap+i-1]=a[i];
  for(int i=cap-1;i;i--)m[i]=std::min(m[i*2],m[i*2+1]);
 }
 int rec(int z,int lo,int hi,int x,int y)const{
  if(lo>x||m[z]>y)return 0;
  if(lo==hi)return lo;
  int mid=(lo+hi)/2;
  return x>mid?([&](){int r=rec(2*z+1,mid+1,hi,x,y);return r?r:rec(2*z,lo,mid,x,y);}()):
                  rec(2*z,lo,mid,x,y);
 }
 int at(int x,int y)const{return !x||!y?0:rec(1,1,cap,x,y);}
};
struct Side {
 const Raw&S;
 const Bits&out;
 const Rightmost A,B;
 vector<int>key,next,nextA,nextB,L,R;
 vector<Small>Y;
 static vector<int>ranks(const Raw&s,const Bits&H,bool reverse){
  vector<int>r(s.n+1,s.n+1);
  for(int i=1;i<=s.n;i++){
   int x=(reverse?s.B:s.A)[i];
   if(!H[x])r[i]=(reverse?s.a:s.b)[x];
  }
  return r;
 }
 Side(const Raw&s,const Graph&g,const Bits&H,std::span<const int>):S(s),out(H),A(ranks(s,H,false)),B(ranks(s,H,true)),
  nextA(s.n+1,s.n+1),nextB(nextA),L(nextA),R(nextA){
  key={0};Y.push_back({});
  std::set<int>active;
  int m=S.n+1;
  for(int i=1;i<=S.n;i++){
   int x=S.A[i];if(out[x])continue;
   int j=S.b[x];
   key.push_back(i*m+j);Y.push_back({i,j});
   for(auto a=active.upper_bound(j);a!=active.end();++a){key.push_back(i*m+*a);Y.push_back({i,*a});}
   active.insert(j);
  }
  next.assign(Y.size()*2,-1);
  for(int v=1;v<(int)Y.size();v++){
   auto&p=Y[v];int x=S.A[p.pos0],y=S.B[p.pos1];
   auto put=[&](int k,int before,int t){
    if(before>=v)throw std::logic_error("sparse raw original boundary must strictly advance");
    p.prev[k]=before;p.label[k]=t;next[v*2+k]=Y[before].head;Y[before].head=v*2+k;
   };
   int h=norm(p.pos0-1,p.pos1);
   p.size=Y[h].size+1;p.o=Y[h].o+g.j[x].o;put(0,h,x);
   if(x!=y){
    int h=norm(p.pos0,p.pos1-1);
    if(Y[h].size+1!=p.size||Y[h].o+g.j[y].o!=p.o)throw std::logic_error("sparse same extensive true membership two independent axes");
    put(1,h,y);
   }
  }
  for(int i=S.n-1;i>=0;i--){
   int a=S.A[i+1],b=S.B[i+1];
   nextA[i]=out[a]?nextA[i+1]:i+1;
   nextB[i]=out[b]?nextB[i+1]:i+1;
   L[i]=out[b]?L[i+1]:std::min(L[i+1],S.a[b]);
   R[i]=out[a]?R[i+1]:std::min(R[i+1],S.b[a]);
  }
 }
 int norm(int x,int y)const{
  int a=A.at(x,y),b=B.at(y,x),want=a*(S.n+1)+b;
  auto it=std::lower_bound(key.begin(),key.end(),want);
  if(it==key.end()||*it!=want)throw std::logic_error("sparse normalised canonical actual task set missing");
  return it-key.begin();
 }
 int flip(int u,const Side&B,int M)const{
  const auto&a=Y[u];int x=std::min(nextA[a.pos0],L[a.pos1]),y=std::min(nextB[a.pos1],R[a.pos0]);
  int z=B.norm(S.n+1-x,S.n+1-y);return a.size+B.Y[z].size==M?z:-1;
 }
 Bits bits(int u)const{
  const auto&i=Y[u];return (S.p[i.pos0]&S.q[i.pos1])&~out;
 }
};
// The shared physical product, counters and fee tables from WarmRectangle.hpp.
inline Bits mask(const Graph&d,std::span<const int>h){
 Bits A;
 if(h.size()>3||h.size()>=size_t(d.n))throw std::invalid_argument("bounded genuine original donor count");
 for(int x:h){
  if(x<1||x>d.n||A[x])throw std::invalid_argument("distinct named original helpers");
  A[x]=true;
 }
 return A;
}
// Same implied compressed-date rules as closing the cold induced DAG with
// wide dates. Their unreachable auxiliary vertices were pruned by the cold
// constructor; replaying these dates also preserves state indexing and ties.
struct ReducedDays{
 vector<int>L,R;
 ReducedDays(const Graph&d,const Bits&H,int N):L(d.n+1,1),R(d.n+1,N){
  if(H.none()){
   for(int i=1;i<=d.n;i++)L[i]=d.j[i].l,R[i]=d.j[i].r;
   return;
  }
  vector<Bits>anc(d.n+1),desc(d.n+1);
  for(int x:d.top)if(!H[x]){
   for(int y:d.j[x].pre)if(!H[y]){
    anc[x]|=anc[y];anc[x][y]=1;L[x]=std::max(L[x],L[y]+1);
   }
   L[x]=std::max(L[x],1+int(anc[x].count()));
  }
  for(int i=int(d.top.size())-1;i>=0;i--){
   int x=d.top[i];if(H[x])continue;
   for(int y:d.j[x].suc)if(!H[y]){
    desc[x]|=desc[y];desc[x][y]=1;R[x]=std::min(R[x],R[y]-1);
   }
   R[x]=std::min(R[x],N-int(desc[x].count()));
  }
 }
 bool fits(int x,int z)const{return L[x]<=z&&z<=R[x];}
};
struct Base{
 const Graph&d;const int n,N;const Bits H,regular;
 const Side A,R;
 vector<PathVert>V;
 vector<EdgeRecord>E;
 vector<int>begin;
 int sink=0,matches=0,O=0;
 explicit Base(const Bank&B,std::span<const int>ids):
  d(B.d),n(d.n),N(n-int(ids.size())),H(mask(d,ids)),regular(B.A.p.back()&~H),
  A(B.A,d,H,ids),R(B.R,d,H,ids){
  vector<int>af(A.Y.size()*2,-1),rf(R.Y.size()*2,-1);
  O=A.Y.back().o;ReducedDays days(d,H,N);
  V.push_back({0,0,false});
  for(int v=1;v<(int)A.Y.size();v++)for(int k=0;k<2;k++)if(int x=A.Y[v].label[k]){
   if(days.fits(x,A.Y[v].size))af[v*2+k]=V.size(),V.push_back({v,x,false});
  }
  for(int v=int(R.Y.size())-1;v>=0;v--)for(int e=R.Y[v].head;e>=0;e=R.next[e]){
   int x=R.Y[e/2].label[e%2];
   if(days.fits(x,N+1-R.Y[e/2].size))rf[e]=V.size(),V.push_back({v,x,true});
  }
  sink=V.size();V.push_back({0,0,true});
  begin.resize(V.size()+1);E.reserve(V.size()*3);
  vector<int>C(A.Y.size(),-2);
  for(int u=0;u<sink;u++){
   begin[u]=E.size();
   auto v=V[u];int z=v.loc;
   auto add=[&](int w,int y,int old){
    if(w<0)return;
    if(w<=u)throw std::logic_error("real projected old rectangle must advance");
    auto s=d.arc(v.last,y);E.push_back({i64(old)*(y?d.j[y].p:0),w,s.s,s.r});
   };
   if(!v.reverse){
    const auto&c=A.Y[z];
    if(c.size==N){add(sink,0,0);continue;}
    for(int e=c.head;e>=0;e=A.next[e])add(af[e],A.Y[e/2].label[e%2],c.o);
    if(C[z]==-2)matches+=(C[z]=A.flip(z,R,N))>=0;
    if(C[z]<0)continue;
    const auto&r=R.Y[C[z]];
    for(int k=0;k<2;k++)if(r.label[k])add(rf[C[z]*2+k],r.label[k],c.o);
   }else{
    const auto&r=R.Y[z];if(!r.size){add(sink,0,0);continue;}
    for(int k=0;k<2;k++)if(r.label[k])add(rf[z*2+k],r.label[k],O-r.o);
   }
  }
  begin[sink]=begin[sink+1]=E.size();
 }
};
struct Annex{
 const Graph&d;
 const int n;
 vector<int>names;
 vector<Vert>V;
 vector<EdgeRecord>E;
 vector<int>begin;
 int sink=-1,windowsCuts=0,dagCuts=0,donorMoves=0,regularMoves=0,baseVertices=0,discovered=0;
 bool bounded=false,timeout=false;
 Annex(const Bank&B,vector<int>H,int cap=440000,int edgeCap=1650000,double until=1e90,bool retainBase=false)
 :d(B.d),n(d.n),names(std::move(H)){
  if(cap<3||edgeCap<4)return;
  std::sort(names.begin(),names.end());
  auto tick=[&](){return double(std::clock())/CLOCKS_PER_SEC>=until;};
  auto b=std::make_unique<Base>(B,names);
  const auto&T=*b;
  if(tick()){timeout=true;return;}
  const int k=names.size(),full=(1<<k)-1,N=T.N;
  baseVertices=T.V.size();
  std::array<std::array<int,4>,8>L{};
  vector<std::pair<int,int>>modes;
  for(int a=0;a<=full;a++){
   L[a].fill(-1);L[a][0]=modes.size();modes.emplace_back(a,0);
   for(int i=0;i<k;i++)if(a>>i&1)L[a][i+1]=modes.size(),modes.emplace_back(a,i+1);
  }
  const int K=modes.size(),term=T.sink*K;
  vector<int>id(term+1,-1);id[0]=-2;discovered=1;
  vector<int>am(n+1);
  for(int i=1;i<=n;i++)for(int p=0;p<k;p++)if(d.anc[i][names[p]])am[i]|=1<<p;
  std::array<int,8>total{};
  for(int m=1;m<=full;m++){
   int j=std::countr_zero(unsigned(m));
   total[m]=total[m&(m-1)]+d.j[names[j]].o;
  }
  auto fits=[&](int y,int t){return d.j[y].l<=t&&t<=d.j[y].r;};
  V.reserve(std::min(cap,T.sink*2+1));E.reserve(std::min(edgeCap,T.sink*5+1));begin.reserve(V.capacity()+1);
  for(int u=0;u<T.sink;u++){
   if((u&127)==0&&tick()){timeout=true;return;}
   int l=u*K,r=l+K;
   if(std::all_of(id.begin()+l,id.begin()+r,[](int x){return x==-1;}))continue;
   auto old=T.V[u];const auto&S=old.reverse?T.R:T.A;
   const auto q=S.Y[old.loc];
   int p=old.reverse?N-q.size:q.size,o=old.reverse?T.O-q.o:q.o;
   const Bits I=S.bits(old.loc);
   const Bits missing=old.reverse?I:(T.regular&~I);
   int ready=0;for(int i=0;i<k;i++)if((missing&d.anc[names[i]]).none())ready|=1<<i;
   for(int z=l;z<r;z++)if(id[z]==-2){
    auto [s,f]=modes[z-l];int last=f?names[f-1]:old.last,t=p+1+std::popcount(unsigned(s));
    id[z]=V.size();V.push_back({u,last,uint8_t(s)});begin.push_back(E.size());
    auto append=[&](int v,int x,i64 cost){
     if(v<=z)throw std::logic_error("warm original path progresses in product order");
     if(id[v]==-1){if(discovered>=cap-1&&v!=term)return false;++discovered;id[v]=-2;}
     if(E.size()>=size_t(edgeCap))return false;
     auto a=d.arc(last,x);E.push_back({cost,v,a.s,a.r});return true;
    };
    for(int i=0;i<k;i++)if(!(s>>i&1)){
     int x=names[i];
     if(!(ready>>i&1)||(am[x]&s)!=am[x]){++dagCuts;continue;}
     if(!fits(x,t)){++windowsCuts;continue;}
     if(!append(l+L[s|(1<<i)][i+1],x,i64(o+total[s])*d.j[x].p))return;
     ++donorMoves;
    }
    for(int h=T.begin[u];h<T.begin[u+1];h++){
     const auto e=T.E[h];
     if(e.to==T.sink){if(s==full&&!append(term,0,0))return;continue;}
     int y=T.V[e.to].last;
     if((am[y]&s)!=am[y]){++dagCuts;continue;}
     if(!fits(y,t)){++windowsCuts;continue;}
     if(!append(K*e.to+L[s][0],y,e.c+i64(total[s])*d.j[y].p))return;
     ++regularMoves;
    }
   }
  }
  sink=V.size();V.push_back({T.sink,0,uint8_t(full)});id[term]=sink;begin.push_back(E.size());begin.push_back(E.size());
  for(auto&a:E){a.to=id[a.to];if(a.to<0)throw std::logic_error("warm projected original name missing");}
  if(retainBase)base=std::move(b);
  bounded=true;
 }
 std::unique_ptr<Base>base;
};
// Identical scalar/certificate DP from RectangleAnnexK.hpp; only the graph producer above changes.
struct Tables{
 const Annex&G;
 vector<Label>F,R;
 bool complete=false,minFee=false;
 explicit Tables(const Annex&A):G(A){if(G.bounded)F.resize(G.V.size()),R.resize(G.V.size());}
 template<class V>bool run(V v,double until=1e90){
  complete=minFee=false;if(!G.bounded)return false;
  std::fill(F.begin(),F.end(),Label{});std::fill(R.begin(),R.end(),Label{});
  const C base={G.d.C0,G.d.Q,0};F[0]={v(base),base,-1};R[G.sink]={0,{},-1};
  for(int i=0;i<G.sink;i++){
   if(!(i&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return false;
   if(F[i].v<=nil)continue;
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    auto a=G.E[e];auto z=F[i].v+v(a.q());
    if(z>F[a.to].v)F[a.to]={z,F[i].q+a.q(),i};
   }
  }
  for(int i=G.sink-1;i>=0;i--){
   if(!(i&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return false;
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    const auto a=G.E[e];if(R[a.to].v<=nil)continue;
    auto z=R[a.to].v+v(a.q());
    if(z>R[i].v)R[i]={z,R[a.to].q+a.q(),a.to};
   }
  }
  return complete=true;
 }
 bool fee(double until=1e90){return minFee=run([](C q){return -Price(q.c);},until);}
 vector<int> assemble(int x,int y)const{
  vector<int>w;
  for(int i=x;i>0;i=F[i].other)if(int z=G.V[i].last)w.push_back(z);
  w.push_back(0);std::reverse(w.begin(),w.end());
  for(int i=y;i>=0;i=R[i].other)if(int z=G.V[i].last)w.push_back(z);
  if(w.size()!=size_t(G.n+1))throw std::logic_error("full original physical state counts");
  return w;
 }
 vector<int>best()const{return !complete||F[G.sink].v<=nil?vector<int>{}:assemble(F[G.sink].other,G.sink);}
 template<class V> meetjoin::Tables::Request port(std::pair<int,int>w,V v)const{
  meetjoin::Tables::Request z;if(!complete)return z;
  for(int i=1;i<G.sink;i++)if(G.V[i].last==w.first&&F[i].v>nil)
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    auto a=G.E[e];
    if(G.V[a.to].last!=w.second||R[a.to].v<=nil)continue;
    auto q=F[i].v+v(a.q())+R[a.to].v;
    if(q>z.v)z={q,F[i].q+a.q()+R[a.to].q,i,a.to};
   }
  return z;
 }
};
inline Exact exact(const Annex&G,const Tables&Cost,std::span<const std::pair<int,int>>tag={},int cap=120000,double until=1e90){
 Exact X;
 if(!Cost.complete||!Cost.minFee||&Cost.G!=&G||tag.size()>3||cap<2)return X;
 const int K=1<<tag.size();
 if(G.V.size()*K>1250000)return X;
 struct State{C q;int prev=-1,u=0;};
 vector<State>A{{{G.d.C0,G.d.Q,0},-1,0}};
 vector<vector<int>>F(G.V.size()*K);F[0]={0};int best=-1;
 auto dominance=[](C a,C b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;};
 auto emit=[&](bool done){
  X.labels=A.size();X.complete=done&&X.precision;
  if(best<0)return X;
  X.found=true;X.truth=A[best].q;
  for(int i=best;i>=0;i=A[i].prev)if(int y=G.V[A[i].u].last)X.w.push_back(y);
  X.w.push_back(0);std::reverse(X.w.begin(),X.w.end());
  auto a=G.d.assess(X.w);
  if(!a.legal||C{a.c,a.g,a.r}!=X.truth)throw std::logic_error("multiple donor original true hard budget reconstruction");
  return X;
 };
 for(int u=0;u<G.sink;u++){
  if(!(u&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return emit(false);
  for(int m=0;m<K;m++)for(int i:F[u*K+m])for(int e=G.begin[u];e<G.begin[u+1];e++){
   auto a=G.E[e];if(Cost.R[a.to].v<=nil)continue;
   if(!(++X.seen&2047)&&double(std::clock())/CLOCKS_PER_SEC>=until)return emit(false);
   auto q=A[i].q+a.q();if(Price(q.c)-Cost.R[a.to].v>G.d.B){++X.feeCuts;continue;}
   int k=m;auto w=std::pair(G.V[u].last,G.V[a.to].last);
   for(size_t h=0;h<tag.size();h++)if(tag[h]==w)k|=1<<h;
   if(a.to==G.sink&&k!=K-1)continue;
   auto&L=F[a.to*K+k];
   if(std::any_of(L.begin(),L.end(),[&](int z){return dominance(A[z].q,q);})){++X.cuts;continue;}
   X.cuts+=std::erase_if(L,[&](int z){return dominance(q,A[z].q);});
   if(int(A.size())>=cap)return emit(false);
   int z=A.size();A.push_back({q,i,a.to});L.push_back(z);
   if(a.to==G.sink){
    if(best<0)best=z;
    else{
     int q=fixedtruescore::compare(A[z].q,A[best].q,G.d.B);
     if(q==1)best=z;else if(q==2)X.precision=false;
    }
   }
  }
 }
 return emit(true);
}
}
