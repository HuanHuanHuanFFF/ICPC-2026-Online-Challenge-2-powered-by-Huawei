// Multiple time-correct geometric guides witness different
// real transactions; never flip the same p-order pair twice.
// Original C can temporarily borrow against remaining negative
// signed fees. No fixed parent adjacency inventory is required.
#pragma once
#include "CalendarGeometry.hpp"
#include "RelayBundle.hpp"
#include <bit>
#include <map>
#include <set>
namespace cutprice {
class RelayTransport{
 public:
 const Graph&d;int n;
 explicit RelayTransport(const Graph&D):d(D),n(D.n){}
 struct Option{
  int mode=0,beam=10,rounds=9,pivots=90,branch=16,work=42000,maxGuides=6;
  bool raw=true,mustMix=false,smallAudit=false,bundle=false,bundleOnly=false,receipt=false,horizon=false;
  int bundleCap=190,bundleLimit=0;
  L feeCap=0;
  std::function<bool()>stop;
 };
 struct Result{
  bool seen=false,mix=false,stopped=false,capped=false;
  int guides=0,generatedGuides=0,checked=0,eligible=0,negativeFail=0,branches=0,admitted=0,iterations=0,longest=0;
  int mixed=0,mixedValid=0,borrowed=0,paid=0,mostNew=0,oldNoWalk=0;
  int packOffers=0,packPaid=0,packLabels=0,packSelected=0,packSelectedOver=0;
  L originalCredit=0,deficit=0,failedFee=0,unused=0;
  int failedX=0,failedY=0,maxJump=0,boundedDebt=0;
  std::vector<int>failure;
  std::vector<std::vector<int>>witnesses;
  Candidate best,bestMix;
  std::vector<Candidate>seeds;
 };
 struct Delta{L c=0,g=0,r=0;int newSeams=0;};
 Delta alteration(const std::vector<int>&w,std::span<const L>O,std::span<const L>P,
                 const std::vector<std::bitset<N>>&stock,int i,int j)const{
  int x=w[i],y=w[j];L op=O[j]-O[i+1],pp=P[j]-P[i+1];
  Delta D;
  D.c=L(d.O[y])*d.P[x]-L(d.O[x])*d.P[y]+(L(d.O[y])-d.O[x])*pp+(L(d.P[x])-d.P[y])*op;
  std::array<int,4>k{i-1,i,j-1,j};int last=-9;
  auto old=[&](int t){return t<0||t>=n?0:w[t];};
  auto new0=[&](int t){return t==i?y:t==j?x:old(t);};
  for(int a:k){
   if(last==a||a<0||a+1>=n)continue;last=a;
   int u=old(a),v=old(a+1),X=new0(a),Y=new0(a+1);
   D.g+=d.s(X,Y)-d.s(u,v);D.r+=d.r(X,Y)-d.r(u,v);
   D.newSeams+=int(!stock[X][Y])-int(!stock[u][v]);
  }
  return D;
 }
 std::vector<int>raw(const CalendarGeometry&G,const std::vector<int>&old,int style,const std::function<bool()>&stop)const{
  std::vector<int>p;std::bitset<N>used;int last=0;
  for(int t=0;t<n;t++){
   if(!(t&31)&&stop&&stop())return {};
   int h=n,q=0;double merit=-1e200;
   for(int x=1;x<=n;x++)if(!used[x]&&G.e[x]<=t&&G.f[x]<=h){
    double fee=double(d.O[x])/(1.+d.P[x]),edge=d.s(last,x)-26.*d.r(last,x),carry=std::abs(old[x]-t);
    double z=style==0?-fee-0.11*carry:style==1?edge-18.*fee-90.*carry:edge-235.*fee-80.*carry;
    if(G.f[x]<h||z>merit){q=x;h=G.f[x];merit=z;}
   }
   if(!q||h<t)return {};
   used.set(q);p.push_back(q);last=q;
  }
  auto a=assess(d,p);if(a.badw||a.bade)throw std::logic_error("geometry EDF guide failed true original audit");
  return p;
 }
 Result generate(const std::vector<int>&base,const std::vector<std::vector<int>>&early,const Option&o)const{
  if(n<1||n>500||int(base.size())!=n||o.mode<0||o.mode>3||o.beam<1||o.beam>(o.smallAudit&&n<=8?4096:60)||o.rounds<1||o.rounds>1000||o.pivots<1||o.branch<1||
     o.maxGuides<1||o.maxGuides>8||o.work<1)throw std::invalid_argument("relay scope boundaries");
  auto e=assess(d,base);L B=o.feeCap?std::min(d.B,o.feeCap):d.B;
  if(!e.valid)throw std::invalid_argument("relay transport needs original legal prior");
  Result R;R.best={base,e};auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  std::vector<std::bitset<N>>stock(n+1);std::vector<int>old(n+1,-1);
  for(int i=0;i<n;i++)old[base[i]]=i;
  auto note=[&](const auto&w){for(int i=1;i<n;i++)stock[w[i-1]].set(w[i]);};
  note(base);
  std::set<std::vector<int>>known{base};
  std::vector<std::vector<int>>selected;
  auto add=[&](const std::vector<int>&w,bool born){
   if(int(w.size())!=n)throw std::invalid_argument("malformed original guide size");
   std::bitset<N>seen;
   for(int x:w){if(x<1||x>n||seen[x])throw std::invalid_argument("malformed original guide");seen.set(x);}
   if(!known.insert(w).second)return;
   auto v=assess(d,w);if(v.badw||v.bade)throw std::invalid_argument("cannot witness geometry with a failed date/DAG guide");
   note(w);
   if(int(selected.size())<o.maxGuides){selected.push_back(w);R.generatedGuides+=born;}
  };
  for(auto&w:early)add(w,false);
  if(o.raw&&int(selected.size())<o.maxGuides&&!stop()){
   CalendarGeometry A(d);
   for(int i=0;i<3&&int(selected.size())<o.maxGuides&&!stop();i++)
    if(auto w=raw(A,old,i,stop);!w.empty())add(w,true);
  }
  int m=selected.size();R.guides=m;if(!m||R.stopped)return R;
  if(o.receipt)R.witnesses=selected;
  using Rank=std::array<int,8>;
  std::vector<Rank>rank(n+1);
  for(int j=0;j<m;j++)for(int i=0;i<n;i++)rank[selected[j][i]][j]=i;
  unsigned full=(1u<<m)-1;
  std::vector<std::vector<uint8_t>>support(n+1,std::vector<uint8_t>(n+1));
  std::vector<int>loX=old,hiX=old;std::vector<L>neg0;
  for(int x=1;x<=n;x++)for(int k=0;k<m;k++){
   loX[x]=std::min(loX[x],rank[x][k]);hiX[x]=std::max(hiX[x],rank[x][k]);
  }
  auto fee=[&](int x,int y)->L{return L(d.O[y])*d.P[x]-L(d.O[x])*d.P[y];};
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
   int x=base[i],y=base[j];uint8_t h=0;
   for(int a=0;a<m;a++)if(rank[x][a]>rank[y][a]){
    h|=1u<<a;
    if(o.horizon)R.maxJump=std::max(R.maxJump,std::min(hiX[y],rank[x][a])-std::max(loX[x],rank[y][a]));
   }
   if(h)if(L a=fee(x,y);a<0){R.originalCredit+=a;if(o.horizon)neg0.push_back(a);}
   support[x][y]=h;
  }
  std::sort(neg0.begin(),neg0.end());std::vector<L>negative(neg0.size()+1);
  for(int i=0;i<int(neg0.size());i++)negative[i+1]=negative[i]+neg0[i];
  struct State{
   std::vector<int>p;L c=0,g=0,r=0,loan=0;unsigned proof=0,cone=0;
   int k=0,newS=0,distance=0,steps=0,over=0;double val=0.;
  };
  struct Move{int i=0,j=0;unsigned who=0;Delta d;double val=0.;};
  std::vector<State>row;row.push_back({base,e.C,e.G,e.R,R.originalCredit,full,full});
  std::set<std::vector<int>>seedSet,seen{base};
  std::map<std::vector<int>,unsigned>walkSeen;walkSeen.emplace(base,full);
  auto merit=[&](L C,L G,L R0){
   return (G?std::log(double(G)):-60.)-double(C)/d.B-2.e-6*R0;
  };
  auto keep=[&](const State&v){
   if(v.c>B||!v.newS)return;
   if(!v.cone)++R.mixedValid;
   if(o.mustMix&&v.cone)return;
   double q=score(d,v.c,v.g,v.r);
   bool a=!R.seen||q>R.best.e.score+1e-13,b=!v.cone&&(!R.mix||q>R.bestMix.e.score+1e-13);
   if(!a&&!b)return;
   auto x=assess(d,v.p);
   if(!x.valid||x.C!=v.c||x.G!=v.g||x.R!=v.r||std::abs(q-x.score)>1e-12)
    throw std::logic_error("relay signed original deltas incorrectly priced");
   if(a){R.seen=true;R.best={v.p,x};}
   if(b){R.mix=true;R.bestMix={v.p,x};}
   if(seedSet.insert(v.p).second)R.seeds.push_back({v.p,x});
  };
  auto detailed=[&](const State&v,int i,int j){
   int x=v.p[i],y=v.p[j];unsigned c=support[x][y];L neg=std::min<L>(0,fee(x,y));bool ok=support[x][y];
   for(int k=i+1;k<j;k++){
    int a=v.p[k];c&=support[x][a]&support[a][y];ok&=bool(support[x][a])&&bool(support[a][y]);
    neg+=std::min<L>(0,fee(x,a))+std::min<L>(0,fee(a,y));
   }
   if(!ok)throw std::logic_error("relay geometry transition flipped an unwitnessed pair");
   return std::pair<unsigned,L>{c,neg};
  };
  double fail=-1e200;
  for(int round=0;round<o.rounds&&!row.empty();round++){
   if(stop()||R.capped)break;
   ++R.iterations;
   std::vector<State>next;
   for(const auto&v:row){
    if(stop()||R.capped)break;
    std::vector<L>O(n+1),P(n+1);
    for(int i=0;i<n;i++){O[i+1]=O[i]+d.O[v.p[i]];P[i+1]=P[i]+d.P[v.p[i]];}
    std::vector<std::pair<L,int>>pv;
    for(int i=0;i<n;i++){
     int x=v.p[i],cap=i;
     for(int j=0;j<m;j++)if(o.mode!=1||v.proof>>j&1)cap=std::max(cap,rank[x][j]);
     if(cap==i)continue;
     L q=(i?d.s(v.p[i-1],x):d.s(x,v.p[std::min(n-1,i+1)]));
     if(i+1<n)q=std::min<L>(q,d.s(x,v.p[i+1]));
     pv.emplace_back(q-580*std::min(108,cap-i),i);
    }
    std::sort(pv.begin(),pv.end());std::vector<int>tryPos;std::bitset<N>picks;
    for(int word=0;word<12;word++)for(auto [key,i]:pv)if(i*12/n==word&&!picks[i]){tryPos.push_back(i);picks.set(i);break;}
    for(auto[key,i]:pv)if(int(tryPos.size())<o.pivots&&!picks[i]){tryPos.push_back(i);picks.set(i);}
    std::vector<Move>cand;
    int look=0;
    for(int i:tryPos){
     if(R.capped||stop())break;
     int x=v.p[i],f=old[x],loP=n,hiP=-1;auto&rx=rank[x];
     Rank lo,hi;lo.fill(n);hi.fill(-1);
     unsigned live=o.mode==1?v.proof:full;
     for(int j=i+1;j<n&&live;j++){
      if(++look%4096==0&&stop())break;
      int y=v.p[j],h=old[y];unsigned z=live,who=0;
      auto&ry=rank[y];bool open=f<h&&f<loP&&hiP<h;
      while(z){
       int k=std::countr_zero(z);z&=z-1;unsigned bit=1u<<k;
       if(rx[k]<j||rx[k]<=hi[k]){live&=~bit;continue;}
       if(open&&ry[k]<=i&&ry[k]<lo[k])who|=bit;
       lo[k]=std::min(lo[k],ry[k]);hi[k]=std::max(hi[k],ry[k]);
      }
      loP=std::min(loP,h);hiP=std::max(hiP,h);
      if(who){
       if(++R.checked>o.work){R.capped=true;break;}
       ++R.eligible;auto q=alteration(v.p,O,P,stock,i,j);
       L C=v.c+q.c,G=v.g+q.g,E=v.r+q.r,over=std::max<L>(0,C-B);
       double value=merit(C,G,E);
       if(o.mode==2)value=double(G)/std::max<L>(1,e.G)-2.e-6*E;
       else if(o.mode==3)value-=3.*over/d.B;
       else value-=.22*over/d.B;
       value+=.0026*double(v.newS+q.newSeams)/std::max(1,n-1);
       cand.push_back({i,j,who,q,value});
      }
      if(loP<=f)break;
     }
    }
    std::sort(cand.begin(),cand.end(),[](const Move&a,const Move&b){
     if(a.val!=b.val)return a.val>b.val;
     return std::tie(a.i,a.j,a.who)<std::tie(b.i,b.j,b.who);
    });
    if(o.bundle&&round==0&&!stop()){
     RelayBundle X(d);RelayBundle::Option b;
     b.stop=stop;b.proof=v.proof;b.cone=v.cone;b.minPatch=o.bundleLimit?1:2;b.maxPatch=o.bundleLimit;b.feeCap=B;
     b.mix=o.mustMix;b.single=o.mode==1;
     std::vector<RelayBundle::Patch>offer;std::set<std::pair<int,int>>marked;std::array<int,20>space{};
     auto choose=[&](const Move&a){
      if(int(offer.size())>=o.bundleCap||!marked.emplace(a.i,a.j).second)return;
      auto[k,c]=detailed(v,a.i,a.j);
      offer.push_back({a.i,a.j,a.d.c,c,a.who,k});++space[a.i*20/n];
     };
     for(auto&a:cand)if(!space[a.i*20/n])choose(a);
     auto cash=cand;
     std::sort(cash.begin(),cash.end(),[](auto&a,auto&b){return std::tie(a.d.c,a.i,a.j)<std::tie(b.d.c,b.i,b.j);});
     int k=0;for(auto&a:cash)if(k<o.bundleCap/3&&a.d.c<0){choose(a);++k;}
     for(auto&a:cand)choose(a);
     auto z=X.solve(v.p,stock,offer,b);
     R.packOffers+=z.scope;R.packPaid+=z.rescued;R.packLabels+=z.labels;
     if(z.seen){
      R.packSelected=z.selected;R.packSelectedOver=z.selectedOver;
      const auto&e0=z.best.e;State t=v;t.p=z.best.p;t.c=e0.C;t.g=e0.G;t.r=e0.R;t.loan-=z.credit0;
      t.proof=z.proof;t.cone=z.cone;t.newS=z.novel;t.steps+=z.selected;
      for(int i:z.moves){int l=offer[i].hi-offer[i].lo;t.k+=2*l-1;t.distance=std::max(t.distance,l);}
      R.longest=std::max(R.longest,t.distance);R.mostNew=std::max(R.mostNew,t.newS);++R.admitted;
      if(!t.cone)++R.mixed;
      keep(t);
      if(!o.bundleOnly&&seen.insert(t.p).second){t.val=merit(t.c,t.g,t.r);next.push_back(std::move(t));}
     }
     if(o.bundleOnly)continue;
    }
    int seenHere=0;
    for(auto z:cand){
     if(seenHere>=o.branch||stop())break;
     const auto&d0=z.d;auto [agreement,credit]=detailed(v,z.i,z.j);unsigned c=v.cone&agreement;
     L left=v.loan-credit,whole=left;
     if(o.horizon&&!o.bundle){
      int steps=o.rounds-round-1,k=steps*std::max(0,2*R.maxJump-1);
      left=std::max(left,negative[std::min<int>(k,neg0.size())]);
     }
     if(L cut=v.c+d0.c+left-B;cut>0){
      ++R.negativeFail;
      double value=z.val-.51*double(cut)/d.B;
      if(o.receipt&&value>fail){
       fail=value;R.deficit=cut;R.unused=left;R.failedFee=v.c+d0.c;R.boundedDebt=left>whole;
       R.failedX=v.p[z.i];R.failedY=v.p[z.j];R.failure=v.p;std::swap(R.failure[z.i],R.failure[z.j]);
      }
      continue;
     }
     ++seenHere;++R.branches;State t=v;
     t.c+=d0.c;t.g+=d0.g;t.r+=d0.r;t.loan-=credit;t.proof&=z.who;t.cone=c;
     t.newS+=d0.newSeams;t.k+=2*(z.j-z.i)-1;t.distance=std::max(t.distance,z.j-z.i);++t.steps;
     std::swap(t.p[z.i],t.p[z.j]);
     if(t.loan>0||t.newS<0||t.newS>n-1)throw std::logic_error("relay credits or arc count became negative inventory");
     if(o.mode==1&&!t.proof)throw std::logic_error("single guide control actually crossed guides");
     if(t.c>B)++t.over;
     else if(t.over)++R.paid; // legal arrival may revisit the same physical word
     if(o.mode==1){
      unsigned&had=walkSeen[t.p];
      if(!(t.proof&~had))continue;
      unsigned add=t.proof&~had;had|=t.proof;t.proof=add;
     }else if(!seen.insert(t.p).second)continue;
     if(t.c>B)++R.borrowed;
     if(!t.cone)++R.mixed;
     if(!t.proof&&t.cone)++R.oldNoWalk;
     R.longest=std::max(R.longest,t.distance);R.mostNew=std::max(R.mostNew,t.newS);++R.admitted;
     keep(t);t.val=z.val+.0007*double(!t.cone)+.0005*double(t.over!=0&&t.c<=B);
     next.push_back(std::move(t));
    }
   }
   std::sort(next.begin(),next.end(),[](const State&a,const State&b){
    if(a.val!=b.val)return a.val>b.val;
    return std::tie(a.c,a.k,a.p)<std::tie(b.c,b.k,b.p);
   });
   row.clear();std::array<int,4>groups{};
   auto group=[&](const State&z){return 2*(z.c>B)+(!z.cone);};
   // Preserve one real row from any stocked low/paid phase.
   for(auto&u:next)if(!u.p.empty()&&!groups[group(u)]&&row.size()<size_t(o.beam)){
    ++groups[group(u)];row.push_back(std::move(u));
   }
   for(auto&u:next)if(!u.p.empty()&&row.size()<size_t(o.beam))row.push_back(std::move(u));
  }
  return R;
 }
};
} // namespace cutprice
