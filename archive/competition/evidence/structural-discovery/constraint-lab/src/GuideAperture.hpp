// Tailor physical rooms to real common prefix cuts of EACH
// chronological guide. Each aperture may use different guides.
// Unobserved local words obey the appropriate common partial
// order; their C contributions combine without losing real G/R.
#pragma once
#include "CalendarFrontier.hpp"
#include "RelayBundle.hpp"
#include <map>
#include <set>
namespace cutprice {
class GuideAperture{
 public:
 const Graph&d;int n;
 explicit GuideAperture(const Graph&D):d(D),n(D.n){}
 struct Options{
  int mode=0,rooms=45,dense=12,calendar=57,width=11,profiles=5,trans=900000,labels=18500,maxGuides=7;
  bool mix=false;L feeCap=0;std::function<bool()>stop,localStop;
 };
 struct Room{int l=0,r=0;unsigned mask=0;L key=0;};
 struct Result{
  bool seen=false,stopped=false,localExpired=false,workCap=false;
  int guides=0,allCuts=0,biggest=0,rooms=0,wide=0,dense=0,calendar=0,trans=0,local=0,newLocal=0,budgetSupport=0,selected=0,paid=0,newSeams=0,labels=0;
  int failedL=0,failedR=0;
  L deficit=0;
  std::vector<int>failed;
  Candidate best;std::vector<Candidate>seeds;
 };
 static std::vector<unsigned> cuts(const std::vector<int>&p,const std::vector<std::vector<int>>&rank){
  int n=p.size();unsigned all=(1u<<rank.size())-1;std::vector<unsigned>c(n+1);c.front()=c.back()=all;
  for(int g=0;g<int(rank.size());g++){
   int q=-1;
   for(int i=0;i<n;i++){q=std::max(q,rank[g][p[i]]);if(q==i)c[i+1]|=1u<<g;}
  }
  return c;
 }
 Result run(const std::vector<int>&base,const std::vector<std::vector<int>>&past,const Options&o)const{
  if(int(base.size())!=n||o.mode<0||o.mode>4||o.dense<2||o.dense>15||o.rooms<1||o.trans<1||o.profiles<1||
    o.calendar<o.dense||o.calendar>96||o.width<1||o.width>14||o.maxGuides<1||o.maxGuides>8)
   throw std::invalid_argument("bad chronological aperture option");
  auto e=assess(d,base);if(!e.valid)throw std::invalid_argument("aperture needs actual earlier legal root");
  Result R;R.best={base,e};auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  auto localStop=[&](){if(o.localStop&&o.localStop()){R.localExpired=true;return true;}return stop();};
  std::set<std::vector<int>>seen{base};
  std::vector<std::vector<int>>q;
  std::vector<std::bitset<N>>stock(n+1);
  auto take=[&](const std::vector<int>&w){
   if(int(w.size())!=n)throw std::invalid_argument("earlier domain aperture word width");
   std::bitset<N>s;for(int x:w){if(x<1||x>n||s[x])throw std::invalid_argument("bad real aperture word");s.set(x);}
   if(!seen.insert(w).second)return;
   auto a=assess(d,w);if(a.badw||a.bade)throw std::invalid_argument("bad original geometry in time-correct aperture guide");
   for(int i=1;i<n;i++)stock[w[i-1]].set(w[i]);
   if(int(q.size())<o.maxGuides)q.push_back(w);
  };
  for(int i=1;i<n;i++)stock[base[i-1]].set(base[i]);for(auto&w:past)take(w);
  int m=q.size();R.guides=m;if(!m||stop())return R;
  std::vector<int>old(n+1);for(int i=0;i<n;i++)old[base[i]]=i;
  std::vector<std::vector<int>>rank(m,std::vector<int>(n+1)),mis(m,std::vector<int>(n+1));
  for(int g=0;g<m;g++)for(int i=0;i<n;i++){
   rank[g][q[g][i]]=i;mis[g][i+1]=mis[g][i]+(q[g][i]!=base[i]);
  }
  auto cut=cuts(base,rank);unsigned all=(1u<<m)-1;
  std::vector<int>together;
  for(int i=0;i<=n;i++)if(cut[i]==all){
   if(!together.empty())R.biggest=std::max(R.biggest,i-together.back());
   together.push_back(i);
  }
  R.allCuts=together.size()-1;
  auto localC=[&](std::span<const int>w){L C=0,O=0;for(int x:w){C+=O*d.P[x];O+=d.O[x];}return C;};
  auto value=[&](std::span<const int>w,int l,int r){
   L G=0,R0=0;int prev=l?base[l-1]:0,last=r<n?base[r]:0;
   for(int x:w){G+=d.s(prev,x);R0+=d.r(prev,x);prev=x;}
   G+=d.s(prev,last);R0+=d.r(prev,last);
   return G-25*R0;
  };
  std::map<std::pair<int,int>,Room>index;
  auto propose=[&](int l,int r){
   int n0=r-l;if(n0<2||n0>o.calendar)return;
   unsigned z=cut[l]&cut[r];L key=std::numeric_limits<L>::min()/8;
   if(index.contains({l,r}))return;
   L base0=localC(std::span(base.data()+l,n0)),G0=value(std::span(base.data()+l,n0),l,r);
   for(int g=0;g<m;g++)if(z>>g&1){
    if(mis[g][r]==mis[g][l])continue;
    auto w=std::span(q[g].data()+l,n0);L price=localC(w)-base0;
    key=std::max(key,value(w,l,r)-G0-L(double(price)*std::max<L>(1,e.G)/d.B));
   }
   if(key!=std::numeric_limits<L>::min()/8)
    index.emplace(std::pair{l,r},Room{l,r,z,key+410*std::min(24,n0)+1100*std::popcount(z)});
  };
  if(o.mode==2)for(int i=1;i<int(together.size());i++)propose(together[i-1],together[i]);
  else for(int g=0;g<m;g++){
   std::vector<int>s;for(int i=0;i<=n;i++)if(cut[i]>>g&1)s.push_back(i);
   for(int i=0;i<int(s.size());i++)for(int j=i+1;j<int(s.size())&&s[j]-s[i]<=o.calendar;j++)
    if(s[j]-s[i]<=o.dense||j==i+1)propose(s[i],s[j]);
  }
  std::vector<Room>room;for(auto&[k,q0]:index)room.push_back(q0);
  std::sort(room.begin(),room.end(),[](const Room&a,const Room&b){
   return std::tie(a.key,a.l,a.r)>std::tie(b.key,b.l,b.r);
  });
  std::vector<Room>picked;std::set<std::pair<int,int>>have;
  for(int j=0;j<12;j++)for(auto&x:room)if(x.l*12/n==j&&int(picked.size())<o.rooms){
   picked.push_back(x);have.emplace(x.l,x.r);break;
  }
  for(auto&x:room)if(int(picked.size())<o.rooms&&have.emplace(x.l,x.r).second)picked.push_back(x);
  std::vector<RelayBundle::Patch>pool;
  std::set<std::tuple<int,int,std::vector<int>>>emitted;
  for(auto Z:picked){
   if(stop())break;
   ++R.rooms;int l=Z.l,r=Z.r,n0=r-l;
   L base0=localC(std::span(base.data()+l,n0));
   std::set<std::vector<int>>words;
   words.emplace(base.begin()+l,base.begin()+r);
   auto save=[&](std::vector<int>v,bool generated){
    if(!words.insert(v).second)return;
    int a=0,b=n0;
    while(a<b&&v[a]==base[l+a])++a;
    while(b>a&&v[b-1]==base[l+b-1])--b;
    if(a==b)return;
    std::vector<int>z{v.begin()+a,v.begin()+b};
    if(!emitted.emplace(l+a,l+b,z).second)return;
    unsigned mask=all;
    for(int i=0;i<n0;i++)for(int j=i+1;j<n0;j++)if(old[v[i]]>old[v[j]])
     for(int g=0;g<m;g++)if(rank[g][v[i]]>rank[g][v[j]])mask&=~(1u<<g);
    ++R.local;R.newLocal+=generated;
    L c=localC(z)-localC(std::span(base.data()+l+a,b-a));
    if(c!=localC(v)-base0)throw std::logic_error("trimming equal room exterior changed true pair fee");
    if(o.mode==4&&generated)return; // same room optimizer paid, generated words discarded
    pool.push_back({l+a,l+b-1,c,0,Z.mask,mask,std::move(z)});
   };
   for(int g=0;g<m;g++)if(Z.mask>>g&1)
    save({q[g].begin()+l,q[g].begin()+r},false);
   if(o.mode==1||R.workCap||localStop())continue;
   Graph h(n0);h.B=d.B;int left=l?base[l-1]:0,right=r<n?base[r]:0;
   for(int i=1;i<=n0;i++){
    int x=base[l+i-1];h.O[i]=d.O[x];h.P[i]=d.P[x];h.lo[i]=std::max(0,d.lo[x]-l);h.hi[i]=std::min(n0-1,d.hi[x]-l);
    for(int j=1;j<=n0;j++){
     int y=base[l+j-1];h.S[i*(n0+1)+j]=d.s(x,y);h.R[i*(n0+1)+j]=d.r(x,y);
    }
   }
   std::vector<std::bitset<N>>must(n0+1);
   for(auto[x,y]:d.arcs)if(old[x]>=l&&old[x]<r&&old[y]>=l&&old[y]<r){int i=old[x]-l+1,j=old[y]-l+1;must[j].set(i);}
   if(o.mode!=3)for(int i=1;i<=n0;i++)for(int j=i+1;j<=n0;j++){
    bool yes=true;for(int g=0;g<m;g++)if(Z.mask>>g&1)
     if(rank[g][base[l+i-1]]>rank[g][base[l+j-1]]){yes=false;break;}
    if(yes)must[j].set(i);
   }
   for(int i=1;i<=n0;i++)for(int j=1;j<=n0;j++)if(must[j][i])h.arcs.emplace_back(i,j);
   // Truly local forced dates. Known p remains legal when any
   // accumulated chamber premises are used.
   CalendarGeometry C(h);std::vector<int>differ;
   auto emit=[&](std::vector<int>w){for(int&x:w)x=base[l+x-1];save(std::move(w),true);};
   if(n0>o.dense){
    CalendarFrontier J(C,C.e,C.f);CalendarPriceOpts b;
    b.width=o.width;b.stateCap=13000;b.G=std::max<L>(1,e.G);b.stop=localStop;
    auto q0=J.solve(b);if(!q0.complete){++R.wide;continue;}
    ++R.calendar;
    if(q0.exists)emit(q0.a.p);
    b.costOnly=true;auto q1=J.solve(b);if(q1.complete&&q1.exists)emit(q1.a.p);
    continue;
   }
   // Exact additive scalar for this small actual ideal graph;
   // three support directions, retain real endpoint alternatives.
   ++R.dense;int N0=1<<n0;
   std::vector<unsigned>ready(n0),allowed(n0);std::vector<L>O(N0);
   for(int i=0;i<n0;i++){
    for(int j=0;j<n0;j++)if(must[i+1][j+1])ready[i]|=1u<<j;
    for(int j=C.e[i+1];j<=C.f[i+1];j++)allowed[j]|=1u<<i;
   }
   for(int j=1;j<N0;j++){int i=std::countr_zero(unsigned(j));O[j]=O[j&(j-1)]+h.O[i+1];}
   std::vector<double>V(N0*n0);std::vector<int8_t>back(N0*n0);
   auto st=[&](int b,int k){return b*n0+k;};
   for(int mode=0;mode<3&&!R.workCap&&!localStop();mode++){
    std::fill(V.begin(),V.end(),-1e100);std::fill(back.begin(),back.end(),-1);
    double fee=mode==1?2.0/d.B:1./d.B,ww=1./std::max<L>(1,e.G),wr=2.e-6;
    if(mode==2)fee=1.,ww=wr=0.;
    auto E=[&](int x,int y){return ww*d.s(x,y)-wr*d.r(x,y);};
    for(int i=0;i<n0;i++)if(!ready[i]&&(allowed[0]>>i&1))V[st(1<<i,i)]=E(left,base[l+i]);
    for(int b=1;b+1<N0;b++){
     if(!(b&127)&&localStop())break;
     auto a=allowed[std::popcount(unsigned(b))]&~unsigned(b);
     while(a){
      int to=std::countr_zero(a);a&=a-1;if(ready[to]&~unsigned(b))continue;
      double best=-1e100;int item=-1;
      for(unsigned s=b;s;s&=s-1){
       int from=std::countr_zero(s);double x=V[st(b,from)];if(x<=-1e100)continue;
       double vv=x+E(base[l+from],base[l+to]);if(vv>best){best=vv;item=from;}
       if(++R.trans>=o.trans){R.workCap=true;break;}
      }
      if(item>=0){int at=st(b|(1<<to),to);V[at]=best-fee*O[b]*h.P[to+1];back[at]=item;}
      if(R.workCap)break;
     }
     if(R.workCap)break;
    }
    if(R.workCap||R.stopped||R.localExpired)break;
    std::vector<std::pair<double,int>>profile;
    for(int i=0;i<n0;i++)if(V[st(N0-1,i)]>-1e100)profile.emplace_back(V[st(N0-1,i)]+E(base[l+i],right),i);
    std::sort(profile.begin(),profile.end(),std::greater<>());
    for(int i=0;i<std::min<int>(o.profiles,profile.size());i++){
     int x=profile[i].second,mask=N0-1;std::vector<int>w(n0);
     for(int j=n0-1;j>=0;j--){
      if(x<0)throw std::logic_error("chamber scalar lost local ideal predecessor");
      w[j]=x+1;int p=back[st(mask,x)];mask^=1<<x;x=p;
     }
     auto check=assess(h,w);if(check.badw||check.bade)throw std::logic_error("chamber scalar broke its declared geometry");
     emit(std::move(w));
    }
   }
  }
  if(pool.empty()||R.stopped)return R;
  RelayBundle J(d);RelayBundle::Option g;g.minPatch=1;g.labels=std::max(o.labels,n+1);g.per=16;g.mix=o.mix;g.proof=g.cone=all;g.stop=stop;g.feeCap=o.feeCap;
  auto b=J.solve(base,stock,pool,g);R.budgetSupport=b.rescued;R.selected=b.selected;R.paid=b.selectedOver;R.labels=b.labels;
  if(b.unfunded>=0){
   auto&f=pool[b.unfunded];R.failedL=f.lo;R.failedR=f.hi+1;R.deficit=b.gap;R.failed=base;
   std::copy(f.word.begin(),f.word.end(),R.failed.begin()+f.lo);
  }
  if(b.seen){R.seen=true;R.best=b.best;R.newSeams=b.novel;R.seeds.push_back(R.best);}
  return R;
 }
};
} // namespace cutprice
