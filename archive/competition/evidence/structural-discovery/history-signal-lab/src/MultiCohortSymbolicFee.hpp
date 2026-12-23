#pragma once
#include "MultiCohortLoom.hpp"
namespace symbolicco {
using multico::Layout;using multico::Bits;using multico::W;using multico::Big;using tb::i64;using tb::vector;
struct DualTerm{int x=0,y=0;i64 energy=0;};
struct Option {
 bool complete=false,found=false;
 i64 fee=0;
 Bits move,right;
 int droppedOriginal=0,imposedOriginal=0;
};
struct Clause{int x=0,y=0;uint8_t allows=15;};
struct Ledger {
 const Layout&L;
 vector<int>home,goal,left,right;
 vector<i64>linear;
 vector<DualTerm>mixed;
 i64 fee0=0;
 explicit Ledger(const Layout&v):L(v),home(L.d.n+1),goal(L.d.n+1),left(L.d.n+1),right(L.d.n+1),linear(L.d.n+1),fee0(L.d.C0){
  const auto&d=L.d;const int n=d.n;
  struct Symbol{int h=0,b=0,x=0;bool old=false;};
  vector<Symbol>S;
  for(int x=1;x<=n;x++){
   S.push_back({2*L.old.pos[x],0,x,true});
   int b=L.target[x];if(b>=0)S.push_back({2*L.dock[b].h+1,b,x,false});
  }
  std::sort(S.begin(),S.end(),[&](const auto&a,const auto&b){
   if(std::pair(a.h,a.b)!=std::pair(b.h,b.b))return std::pair(a.h,a.b)<std::pair(b.h,b.b);
   const auto&x=d.j[a.x];const auto&y=d.j[b.x];
   i64 v=i64(x.o)*y.p-i64(y.o)*x.p;return v?v<0:a.x<b.x;
  });
  for(int s=0;s<int(S.size());s++)(S[s].old?home:goal)[S[s].x]=s+1;
  for(int x=1;x<=n;x++){
   if(!goal[x])goal[x]=home[x];
   left[x]=std::min(home[x],goal[x]);right[x]=std::max(home[x],goal[x]);
  }
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++){
   const auto&A=d.j[x];const auto&B=d.j[y];
   const i64 ab=i64(A.o)*B.p,ba=i64(B.o)*A.p;
   auto z=[&](int i,int j){return i<j?ab:ba;};
   const i64 a=z(left[x],left[y]),b=z(right[x],left[y]),c=z(left[x],right[y]),e=z(right[x],right[y]);
   fee0+=a;linear[x]+=b-a;linear[y]+=c-a;
   const i64 m=e+a-b-c;
   int u=x,v=y;if(left[u]>left[v])std::swap(u,v);
   const i64 should=left[u]<left[v]&&left[v]<right[u]&&right[u]<right[v]?i64(d.j[u].o)*d.j[v].p-i64(d.j[v].o)*d.j[u].p:0ll;
   if(m!=should)throw std::logic_error("exact proper-overlap symbolic true cohort mixed term");
   if(m)mixed.push_back({x,y,m});
  }
 }
 bool moves(int x,bool r)const{return (r?right[x]:left[x])!=home[x];}
 Bits recruitment(const Bits&p)const{Bits w;for(int i=1;i<=L.d.n;i++)w[i]=moves(i,p[i]);return w;}
 Bits positions(const Bits&w)const{Bits p;for(int x=1;x<=L.d.n;x++)p[x]=(w[x]?goal[x]:home[x])==right[x];return p;}
 i64 objective(const Bits&z)const{
  i64 C=fee0;for(int x=1;x<=L.d.n;x++)if(z[x])C+=linear[x];
  for(auto w:mixed)if(z[w.x]&&z[w.y])C+=w.energy;
  return C;
 }
 W order(const Bits&z)const{
  W p(L.d.n);std::iota(p.begin(),p.end(),1);
  std::sort(p.begin(),p.end(),[&](int x,int y){return(z[x]?right[x]:left[x])<(z[y]?right[y]:left[y]);});
  p.insert(p.begin(),0);return p;
 }
 i64 actualFee(const W&p)const{
  i64 C=L.d.C0,O=0;
  for(int i=1;i<int(p.size());i++){auto&j=L.d.j[p[i]];C+=O*j.p;O+=j.o;}
  return C;
 }
 Bits commonCross(int p)const{
  Bits S;for(int x=1;x<=L.d.n;x++)if(left[x]<=p&&p<right[x]&&!L.yes[x]&&!L.no[x])S[x]=true;
  return S;
 }
 bool bad(int x,int y)const{
  // Used only on a known common-straddle subdomain.
  return left[x]<left[y]&&right[x]<right[y]&&i64(L.d.j[x].o)*L.d.j[y].p>i64(L.d.j[y].o)*L.d.j[x].p;
 }
 std::pair<Bits,Big> antichain(int p,const vector<i64>&weight)const{
  int n=L.d.n;if(weight.size()!=size_t(n+1))throw std::invalid_argument("original positive optional mover weights");
  const auto S=commonCross(p);braidcut::Flow f(2*n+2);const int s=0,t=2*n+1;
  Big base=0;
  for(int x=1;x<=n;x++)if(S[x]){
   if(weight[x]<0)throw std::invalid_argument("nonnegative weighted antichain");
   f.add(s,x,weight[x]);f.add(n+x,t,weight[x]);base+=weight[x];
   for(int y=1;y<=n;y++)if(S[y]&&bad(x,y))f.add(x,n+y,braidcut::INF);
  }
  Big v=base-f.cut(s,t);Bits out;Big verify=0;
  for(int x=1;x<=n;x++)if(S[x]&&f.dep[x]>=0&&f.dep[n+x]<0)out[x]=true,verify+=weight[x];
  if(verify!=v)throw std::logic_error("weighted bad mixed fee antichain differs from exact matching dual");
  for(auto w:mixed)if(w.energy>0&&out[w.x]&&out[w.y])throw std::logic_error("no positive joint true-fee quadratic edge in antichain");
  return {out,v};
 }
 std::pair<vector<Clause>,int> clauses(const Bits&free,const Bits&fixed,bool fixedBodySmith=false)const{
  vector<Clause>lista;int skip=0;
  const auto&d=L.d;
  for(int x=1;x<=d.n;x++)for(int y:d.j[x].suc){
   int mask=0;
   for(int a=0;a<2;a++)if(free[x]||a==fixed[x])for(int b=0;b<2;b++)if(free[y]||b==fixed[y]){
    const int r=moves(x,a)?2*L.target[x]+1:2*L.phase[L.old.pos[x]],s=moves(y,b)?2*L.target[y]+1:2*L.phase[L.old.pos[y]];
    if(fixedBodySmith?((a?right[x]:left[x])<(b?right[y]:left[y])):r<=s)mask|=1<<(2*a+b);
   }
   if(!free[x]||!free[y]){lista.push_back({x,y,uint8_t(mask)});continue;}
   if((mask&6)==6&&(mask&9)!=9)throw std::logic_error("left/right original phase/precedence is a Boolean sublattice");
   lista.push_back({x,y,uint8_t(mask)});
  }
  return {std::move(lista),skip};
 }
 Option cut(const Bits&free,const vector<i64>&price={},bool includeOriginal=true,bool fixedBodySmith=false)const{
  const int n=L.d.n;
  if(!price.empty()&&price.size()!=size_t(n+1))throw std::invalid_argument("unary price per original task");
  Bits fixed=positions(L.yes),realMove;
  for(int x=1;x<=n;x++)if(free[x]&&(L.no[x]||L.yes[x]||left[x]==right[x]))throw std::invalid_argument("free actual binary symbol had no real alternative");
  Option z;
  auto a=linear;i64 C=fee0;
  for(int x=1;x<=n;x++)if(!price.empty()){
   if(moves(x,0))C+=price[x],a[x]-=price[x];else if(moves(x,1))a[x]+=price[x];
  }
  const int s=0,t=n+1;braidcut::Flow R(n+2);
  for(auto m:mixed){
   int x=m.x,y=m.y;
   if(!free[x]||!free[y]){
    if(!free[x]&&!free[y]){if(fixed[x]&&fixed[y])C+=m.energy;}
    else if(!free[x]){if(fixed[x])a[y]+=m.energy;}
    else if(fixed[y])a[x]+=m.energy;
   }else{
    if(m.energy>0)return z;
    a[x]+=m.energy;R.add(x,y,-Big(m.energy));
   }
  }
  for(int x=1;x<=n;x++)if(!free[x]){if(fixed[x])C+=a[x];}
   else if(a[x]>=0)R.add(x,t,a[x]);else C+=a[x],R.add(s,x,-Big(a[x]));
  vector<Clause>list;
  if(includeOriginal){
   auto [q,lost]=clauses(free,fixed,fixedBodySmith);list=std::move(q);z.droppedOriginal=lost;
   for(auto c:list){
    if(!c.allows){z.complete=true;return z;}
    const int a=c.x,b=c.y,m=c.allows;
    if(free[a]){
     if(!(m&3))R.add(s,a,braidcut::INF),++z.imposedOriginal;
     if(!(m&12))R.add(a,t,braidcut::INF),++z.imposedOriginal;
    }
    if(free[b]){
     if(!(m&5))R.add(s,b,braidcut::INF),++z.imposedOriginal;
     if(!(m&10))R.add(b,t,braidcut::INF),++z.imposedOriginal;
    }
    if(free[a]&&free[b]){
     if(!(m&4))R.add(a,b,braidcut::INF),++z.imposedOriginal;
     if(!(m&2))R.add(b,a,braidcut::INF),++z.imposedOriginal;
    }
   }
  }
  const auto flow=R.cut(s,t);z.complete=true;if(flow>=braidcut::INF)return z;
  z.right=fixed;
  for(int x=1;x<=n;x++)if(free[x])z.right[x]=R.dep[x]>=0;
  z.move=recruitment(z.right);z.fee=objective(z.right);
  const i64 original=z.fee;
  if(!price.empty())for(int x=1;x<=n;x++)if(z.move[x])z.fee+=price[x];
  if(Big(z.fee)!=Big(C)+flow||actualFee(order(z.right))!=original)throw std::logic_error("exact selected endpoint true fee cut equivalence");
  for(auto c:list)if(!(c.allows>>(2*z.right[c.x]+z.right[c.y])&1))throw std::logic_error("represented original monotone roles must satisfy retained clauses");
  z.found=true;return z;
 }
};
}
