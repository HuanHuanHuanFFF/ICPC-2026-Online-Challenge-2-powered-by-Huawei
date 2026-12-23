// Combine DISJOINT certified relay spans. Their true cost changes
// add, but touching borders share real G/R and must be priced once.
#pragma once
#include "CutPrice.hpp"
#include <span>
namespace cutprice {
class RelayBundle{
 public:
 const Graph&d;int n;
 explicit RelayBundle(const Graph&D):d(D),n(D.n){}
 struct Patch{int lo=0,hi=0;L dc=0,credit0=0;unsigned proof=0,cone=0;std::vector<int>word;};
 struct Option{
  int labels=18000,per=16,minPatch=2,maxPatch=0;bool mix=false,single=false;
  L feeCap=0;
  unsigned proof=0,cone=0;
  std::function<bool()>stop;
 };
 struct Result{
  bool computed=false,exact=false,seen=false,stopped=false,capped=false;
  int rescued=0,scope=0,selected=0,selectedOver=0,novel=0,labels=0,unfunded=-1;
  unsigned proof=0,cone=0;
  L credit0=0,minTotal=0,gap=0;
  Candidate best;std::vector<int>moves;
 };
 Result solve(const std::vector<int>&p,const std::vector<std::bitset<N>>&stock,
              std::span<const Patch>offer,const Option&o)const{
  if(int(p.size())!=n||int(stock.size())!=n+1||o.labels<n+1||o.per<1||o.minPatch<0||o.minPatch>4||
     o.maxPatch<0||(o.maxPatch&&o.maxPatch<o.minPatch))
   throw std::invalid_argument("invalid coupled transfer cover");
  auto old=assess(d,p);if(old.badw||old.bade)throw std::invalid_argument("coupled relay lacks exact current geometry");
  L B=o.feeCap?std::min(o.feeCap,d.B):d.B;
  Result R;R.scope=offer.size();auto stop=[&](){if(o.stop&&o.stop()){R.stopped=true;return true;}return false;};
  struct Tile{L g=0,r=0;int news=0,first=0,last=0;};
  std::vector<Tile>tile;
  std::vector<std::vector<int>>at(n+1);
  std::vector<L>G(n),E(n);std::vector<int>N0(n);
  for(int i=1;i<n;i++){
   G[i]=G[i-1]+d.s(p[i-1],p[i]);E[i]=E[i-1]+d.r(p[i-1],p[i]);N0[i]=N0[i-1]+!stock[p[i-1]][p[i]];
  }
  for(int i=0;i<int(offer.size());i++){
   auto&a=offer[i];if(a.lo<0||a.lo>=a.hi||a.hi>=n||a.credit0>0||!a.proof)
    throw std::invalid_argument("coupled relay needs nontrivial witnessed spans");
   at[a.lo].push_back(i);
   int x=p[a.lo],y=p[a.hi];
   if(!a.word.empty()){
    if(int(a.word.size())!=a.hi-a.lo+1)throw std::invalid_argument("fixed interval word of wrong duration");
    std::bitset<N>members,inside;L C=0,O=0,C0=0,O0=0;int prev=0;
    for(int j=a.lo;j<=a.hi;j++){int x=p[j];members.set(x);C0+=O0*d.P[x];O0+=d.O[x];}
    Tile t;t.first=a.word.front();t.last=a.word.back();
    for(int x:a.word){
     if(x<1||x>n||!members[x]||inside[x])throw std::invalid_argument("fixed interval word changed membership");
     inside.set(x);C+=O*d.P[x];O+=d.O[x];
     if(prev){t.g+=d.s(prev,x);t.r+=d.r(prev,x);t.news+=!stock[prev][x];}
     prev=x;
    }
    if(C-C0!=a.dc)throw std::logic_error("fixed room conditional fee lost its identical external mass");
    tile.push_back(t);continue;
   }
   Tile t{G[a.hi]-G[a.lo],E[a.hi]-E[a.lo],N0[a.hi]-N0[a.lo],y,x};
   auto alter=[&](int u,int v,int U,int V){
    t.g+=d.s(U,V)-d.s(u,v);t.r+=d.r(U,V)-d.r(u,v);t.news+=int(!stock[U][V])-int(!stock[u][v]);
   };
   if(a.hi==a.lo+1)alter(x,y,y,x);
   else{alter(x,p[a.lo+1],y,p[a.lo+1]);alter(p[a.hi-1],y,p[a.hi-1],x);}
   tile.push_back(t);
  }
  std::vector<L>F(n+1),S(n+1);std::fill(F.begin()+1,F.end(),std::numeric_limits<L>::max()/8);
  for(int i=n-1;i>=0;i--){S[i]=S[i+1];for(int k:at[i])S[i]=std::min(S[i],offer[k].dc+S[offer[k].hi+1]);}
  for(int i=0;i<n;i++){
   F[i+1]=std::min(F[i+1],F[i]);for(int k:at[i]){
    auto&a=offer[k];F[a.hi+1]=std::min(F[a.hi+1],F[i]+a.dc);
   }
  }
  R.minTotal=old.C+S[0];R.computed=true;
  double priority=-1e100;
  for(int i=0;i<int(offer.size());i++){
   auto&a=offer[i];auto z=tile[i];L shortfall=old.C+F[a.lo]+a.dc+S[a.hi+1]-B;
   R.rescued+=old.C+a.dc>B&&shortfall<=0;
   if(shortfall>0){
    int x=a.lo?p[a.lo-1]:0,y=a.hi+1<n?p[a.hi+1]:0;
    L gain=z.g+d.s(x,z.first)+d.s(z.last,y)-G[a.hi]+G[a.lo]-d.s(x,p[a.lo])-d.s(p[a.hi],y);
    L risk=z.r+d.r(x,z.first)+d.r(z.last,y)-E[a.hi]+E[a.lo]-d.r(x,p[a.lo])-d.r(p[a.hi],y);
    double key=double(gain)/std::max<L>(1,old.G)-2.e-6*risk-.48*double(shortfall)/d.B;
    if(key>priority){priority=key;R.unfunded=i;R.gap=shortfall;}
   }
  }
  if(R.minTotal>B){R.exact=true;return R;}
  struct Label{
   int last=0,moves=0,news=0,back=-1,tile=-1;
   L c=0,g=0,r=0;unsigned proof=0,cone=0;
  };
  std::vector<Label>pool;pool.reserve(std::min(o.labels,30000));
  std::vector<std::vector<Label>>row(n+1);
  row[0].push_back({0,0,0,-1,-1,old.C,d.Q,0,o.proof,o.cone});
  // Never spend the entire tape before reaching the last slot.
  // Only expanded survivors receive immutable predecessor IDs.
  const int rowCap=std::max(1,o.labels/(n+1));
  auto comparable=[&](const Label&a,const Label&b){
   return a.last==b.last&&(o.maxPatch?a.moves==b.moves:std::min(o.minPatch,a.moves)==std::min(o.minPatch,b.moves))&&a.proof==b.proof&&a.cone==b.cone;
  };
  auto sameKind=[&](const Label&a,const Label&b){
   return std::min(o.minPatch,a.moves)==std::min(o.minPatch,b.moves)&&bool(a.cone)==bool(b.cone)&&(a.c>B)==(b.c>B);
  };
  auto dom=[&](const Label&a,const Label&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r&&a.news>=b.news;};
  auto mark=[&](const Label&a){return double(a.g)/std::max<L>(1,old.G)-double(a.c)/d.B-2.e-6*a.r;};
  auto put=[&](int t,Label a){
   if(a.c+S[t]>B||(o.single&&!a.proof)||(o.maxPatch&&a.moves>o.maxPatch))return;
   auto&v=row[t];int worst=-1,m=0;
   for(auto&x:v)if(comparable(x,a)&&dom(x,a))return;
   for(int j=0;j<int(v.size());){
    if(comparable(v[j],a)&&dom(a,v[j])){v[j]=v.back();v.pop_back();continue;}
    ++j;
   }
   for(int j=0;j<int(v.size());j++)if(comparable(v[j],a)){
    ++m;if(worst<0||mark(v[j])<mark(v[worst]))worst=j;
   }
   if(m>=o.per){R.capped=true;if(worst>=0&&mark(v[worst])<mark(a))v[worst]=a;return;}
   if(int(v.size())<rowCap){v.push_back(a);return;}
   R.capped=true;worst=-1;
   for(int j=0;j<int(v.size());j++)if(sameKind(v[j],a)&&(worst<0||mark(v[j])<mark(v[worst])))worst=j;
   if(worst>=0){if(mark(v[worst])<mark(a))v[worst]=a;return;}
   int least=-1;
   // Bring a new paid/mixed phase into a full row, evicting a
   // represented phase if possible, not the last incumbent.
   for(int j=0;j<int(v.size());j++){
    if(least<0||mark(v[j])<mark(v[least]))least=j;
    bool multiple=false;for(int k=0;k<int(v.size());k++)if(j!=k&&sameKind(v[j],v[k])){multiple=true;break;}
    if(multiple&&(worst<0||mark(v[j])<mark(v[worst])))worst=j;
   }
   if(worst>=0)v[worst]=a;else if(mark(v[least])<mark(a))v[least]=a;
  };
  int work=0;
  for(int t=0;t<n&&!stop();t++)for(auto v:row[t]){
   if(!(++work&255)&&stop())break;
   int i=pool.size();pool.push_back(v);
   auto add=[&](int end,int x,int y,L C,Tile s,int k,unsigned a,unsigned b){
    int h=v.last;
    put(end+1,{y,v.moves+(k>=0),v.news+s.news+(h&&!stock[h][x]),i,k,
      v.c+C,v.g+s.g+d.s(h,x),v.r+s.r+d.r(h,x),v.proof&a,v.cone&b});
   };
   add(t,p[t],p[t],0,{},-1,~0u,~0u);
   for(int k:at[t]){
    auto&x=offer[k];add(x.hi,tile[k].first,tile[k].last,x.dc,tile[k],k,x.proof,x.cone);
   }
  }
  R.exact=!R.capped&&!R.stopped;R.labels=pool.size();
  double best=-1;int k=-1;
  for(int i=0;i<int(row[n].size());i++){
   auto&v=row[n][i];if(v.moves<o.minPatch||!v.news||(o.mix&&v.cone))continue;
   double q=score(d,v.c,v.g,v.r);if(q>best){best=q;k=i;}
  }
  if(k<0)return R;
  auto tail=row[n][k];k=pool.size();pool.push_back(tail);
  R.seen=true;R.selected=pool[k].moves;R.proof=pool[k].proof;R.cone=pool[k].cone;R.novel=pool[k].news;
  std::vector<int>q=p;
  for(int i=k;pool[i].back>=0;i=pool[i].back)if(auto j=pool[i].tile;j>=0){
   auto&a=offer[j];if(a.word.empty())std::swap(q[a.lo],q[a.hi]);else std::copy(a.word.begin(),a.word.end(),q.begin()+a.lo);
   R.moves.push_back(j);
   R.selectedOver+=old.C+a.dc>B;R.credit0+=a.credit0;
  }
  auto e=assess(d,q);
  if(!e.valid||e.C!=pool[k].c||e.G!=pool[k].g||e.R!=pool[k].r||std::abs(best-e.score)>1e-12)
   throw std::logic_error("joint priced relay lost its true original C/G/R");
  R.best={std::move(q),e};return R;
 }
};
} // namespace cutprice
