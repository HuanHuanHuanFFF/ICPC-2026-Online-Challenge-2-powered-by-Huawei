#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/InversionFeeClosure.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace cutprice;
static std::vector<int> rank(const std::vector<int>&p){
 std::vector<int>r(p.size()+1);for(int i=0;i<int(p.size());i++)r[p[i]]=i;return r;
}
int main(){
 {
  Graph d(4);d.B=1000;d.C0=12;d.Q=160000;d.O={0,5,1,2,1};d.P={0,1,1,1,1};
  for(int i=1;i<=4;i++)for(int j=1;j<=4;j++)d.S[i*5+j]=70000;
  d.S[2*5+4]=100000;
  std::vector<int>p{1,2,3,4},q{2,1,4,3},want{1,2,4,3};d.B=assess(d,p).C;
  InversionFeeClosure X(d);InversionFeeClosure::Option o;o.mode=4;o.audit=true;
  auto raw=X.solve(p,p,{q},{},o);
  o.seams={{1,2},{2,4}};auto hit=X.solve(p,p,{q},{},o);auto add=X.materialize(p,p,hit,o.seams);
  assert(hit.complete&&!hit.impossible&&hit.lower==30&&raw.lower==26&&hit.equality==hit.lower);
  assert(add.p==want&&add.e.valid&&add.e.score>assess(d,p).score);
  o.vars=1;auto capped=X.solve(p,p,{q},{},o);assert(capped.capped&&!capped.complete&&capped.lower==30);
  o.seams={{2,4},{4,1}};auto dead=X.solve(p,p,{q},{},o);assert(dead.complete&&dead.impossible);
  o.seams={{2,4},{2,1}};dead=X.solve(p,p,{q},{},o);assert(dead.complete&&dead.impossible);
  o.seams={{2,4},{4,2}};dead=X.solve(p,p,{q},{},o);assert(dead.complete&&dead.impossible);
  std::cout<<"two named seams, unseen 2->4, no fixed absolute slot: base floor "<<raw.lower
   <<" conditional "<<hit.lower<<" candidate "<<assess(d,p).score<<" -> "<<add.e.score
   <<" exact original C "<<add.e.C<<", branch and directed cycle excluded\n";
 }
 {
  Graph d(3);d.B=1000;d.C0=10;d.O={0,4,1,3};d.P={0,1,1,1};
  std::vector<int>p{1,2,3},q{2,1,3};d.B=assess(d,p).C;
  InversionFeeClosure X(d);InversionFeeClosure::Option o;o.seams={{1,3}};
  auto a=X.solve(p,p,{q},{},o);assert(a.complete&&!a.impossible&&a.lower<d.B);
  auto b=X.solve(p,p,{p},{},o);assert(b.complete&&b.impossible&&b.blockedX==2&&b.blockedU==1&&b.blockedV==3);
  std::cout<<"1->3 locked out by actual between task "<<b.blockedX
           <<"; exposing 2 before 1 unlocks and pays "<<a.lower<<" vs B "<<d.B<<'\n';
 }
 std::mt19937_64 gen(7128910393718468793ull);auto r=[&](int v){return int(gen()%v);};
 long long domains=0,words=0,empty=0,blocked=0,strict=0,exact=0,raised=0,integral=0,real=0,weak=0,novel=0,bad=0,grouped=0,below=0,produce=0;
 for(int k=0;k<960;k++){
  int n=4+r(5);Graph d(n);d.C0=r(250);d.B=1e14;d.Q=100000;
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),gen);
  std::vector<std::vector<int>>G(1+r(4),p);
  for(auto&w:G)if(k%3){std::shuffle(w.begin(),w.end(),gen);}else{
   int a=1+r(n);for(int j=0;j<a;j++){int i=r(n-1);std::swap(w[i],w[i+1]);}
  }
  auto u=rank(p);auto cur=r(2)?p:G[r(G.size())];auto c=rank(cur);
  std::vector<std::vector<int>>P;for(auto&w:G)P.push_back(rank(w));
  for(int i=0;i<n;i++){
   int x=p[i];d.O[x]=r(2000);d.P[x]=1+r(1000);d.lo[x]=d.hi[x]=i;
   for(auto&v:P){d.lo[x]=std::min(d.lo[x],v[x]);d.hi[x]=std::max(d.hi[x],v[x]);}
   if(r(2)){d.lo[x]=0;d.hi[x]=n-1;}
   for(int j=i+1;j<n;j++)if(r(4)==0){
    int y=p[j];bool yes=true;for(auto&w:P)if(w[x]>w[y])yes=false;if(yes)d.arcs.emplace_back(x,y);
   }
  }
  d.B=assess(d,p).C+r(200000);
  std::vector<std::vector<int>>all;
  std::vector<int>w(n);std::iota(w.begin(),w.end(),1);
  do{
   auto e=assess(d,w);if(e.badw||e.bade)continue;
   auto q=rank(w);bool allowed=true;
   for(int i=0;i<n&&allowed;i++)for(int j=i+1;j<n;j++){
    int x=p[i],y=p[j];bool known=false;for(auto&z:P)known|=z[x]>z[y];
    if((q[x]>q[y]&&!known)||(q[x]<q[y]&&c[x]>c[y])){allowed=false;break;}
   }
   if(allowed)all.push_back(w);
  }while(std::next_permutation(w.begin(),w.end()));
  words+=all.size();assert(!all.empty());InversionFeeClosure X(d);InversionFeeClosure::Option o;o.audit=true;o.mode=4;
  auto old=X.solve(p,cur,G,{},o);assert(old.complete&&!old.impossible);
  std::vector<std::bitset<N>>known(n+1);
  for(int j=1;j<n;j++)known[p[j-1]].set(p[j]);
  for(auto&q:G)for(int j=1;j<n;j++)known[q[j-1]].set(q[j]);
  for(int i=0;i<16;i++){
   o.seams.clear();
   auto a=all[r(all.size())];int h=1+r(3);
   bool raw=i%4==0;
   for(int j=0;j<h;j++){
    int pos=r(n-1);std::pair<int,int> g=raw?std::pair{a[pos],a[pos+1]}:std::pair{1+r(n),1+r(n)};
    if(g.first!=g.second)o.seams.push_back(g);
   }
   if(o.seams.empty())continue;
   auto ask=X.solve(p,cur,G,{},o);
   assert(ask.complete&&!ask.capped);++domains;
   L best=1e15;
   for(auto&z:all){
    auto t=rank(z);bool yes=true;for(auto[x,y]:o.seams)yes&=(t[x]+1==t[y]);
    if(yes)best=std::min(best,assess(d,z).C);
   }
   if(raw)assert(best<1e15);
   if(best==1e15)++empty;
   if(ask.impossible){++blocked;assert(best==1e15);continue;}
   assert(ask.lower>=old.lower&&ask.lower>=ask.equality&&ask.equality>=ask.reach&&ask.lower<=best);
   strict+=ask.lower>old.lower;exact+=ask.lower==best;raised+=ask.lower>ask.equality;
   below+=ask.lower>d.B&&old.lower<=d.B;
   grouped+=ask.seamEquations>0;
   if(ask.ambiguous)continue;
   ++integral;
   auto z=X.materialize(p,cur,ask,o.seams);if(z.p.empty()){++bad;continue;}
   ++real;assert(z.e.C==ask.lower&&z.e.C==best);
   int add=0;for(int j=1;j<n;j++)add+=!known[z.p[j-1]][z.p[j]];
   novel+=add>0;produce+=add>0&&z.e.valid;
   weak+=z.e.C>d.B;
  }
 }
 std::cout<<"physical seam scopes "<<domains<<" actual cone words "<<words<<" actual empty "<<empty
  <<" proved empty binary "<<blocked<<" tighter than no seam "<<strict<<" exact min "<<exact
  <<" beyond parity only "<<raised<<" budget-straddling "<<below<<" parity-linked cases "<<grouped
  <<" integral relaxation "<<integral<<" actual materialized "<<real<<" bad integral relaxation "<<bad
  <<" novel words "<<novel<<" novel feasible "<<produce<<" true over B "<<weak<<'\n';
}
