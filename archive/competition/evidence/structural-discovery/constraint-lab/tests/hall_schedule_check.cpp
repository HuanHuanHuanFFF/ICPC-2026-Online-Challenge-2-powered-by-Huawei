#include "../src/HallSchedule.hpp"
#include <iostream>
#include <random>
#include <map>
using namespace cutprice;
int main(){
 std::mt19937_64 rng(4315475971079206631ULL);auto u=[&](int n){return rng()%n;};
 L graphs=0,perms=0,prefixes=0,firsts=0,seconds=0,noport=0,loose=0,strict=0,failedBudget=0;
 for(int k=0;k<330;k++){
  int n=3+u(5);Graph d(n);d.B=1000000000000000LL;d.Q=1+u(20000);d.C0=u(800);
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),rng);
  for(int i=0;i<n;i++){int x=p[i];d.O[x]=u(50001);d.P[x]=1+u(10000);d.lo[x]=u(i+1);d.hi[x]=i+u(n-i);
   if(k%3==1)d.lo[x]=0,d.hi[x]=n-1;
   for(int j=0;j<n;j++){int y=p[j];d.S[x*(n+1)+y]=u(100001);d.R[x*(n+1)+y]=u(1001);if(i<j&&u(7)==0){d.arcs.emplace_back(x,y);if(k%5==1)d.arcs.emplace_back(x,y);}}
  }
  CalendarGeometry cd(d);HallSchedule s(cd);std::vector<CalendarGeometry::Bound>fix;
  for(int i=0;i<n;i++)if(k%3==2&&u(5)==0)fix.push_back({p[i],i,i});
  auto rngp=s.dates(fix);if(!rngp.ok)throw std::logic_error("random requests own legal");
  using One=std::vector<unsigned>;std::map<std::vector<int>,One>truth;L C=LLONG_MAX;std::sort(p.begin(),p.end());
  do{
   ++perms;auto e=assess(d,p);if(e.badw||e.bade)continue;
   bool ok=true;for(auto z:fix){int i=std::find(p.begin(),p.end(),z.x)-p.begin();ok&=i>=z.lo&&i<=z.hi;}if(!ok)continue;C=std::min(C,e.C);
   std::vector<int>f;
   for(int i=0;i<n;i++){
    int x=p[i],y=i+1<n?p[i+1]:0;auto&v=truth[f];if(v.empty())v.resize(n+1);
    v[x]|=1u<<y;f.push_back(x);
   }
  }while(std::next_permutation(p.begin(),p.end()));
  if(truth.empty())throw std::logic_error("root windows known possible");
  for(auto &[p,truth0]:truth){
   ++prefixes;int t=p.size();std::vector<int>sl(n),pre=s.pre,used(n+1);
   for(int x:p){used[x]=1;for(int y:cd.next[x])--pre[y];}
   for(int x=1;x<=n;x++)if(!used[x])++sl[rngp.h[x]];
   for(int h=0,c=0;h<n;h++){c+=sl[h];sl[h]=h-t+1-c;}
   auto q=s.prefix(sl,t);if(q.tight>=n)throw std::logic_error("missing overall saturation");
   for(int x=1;x<=n;x++)if(!used[x]){
    bool ready=pre[x]==0&&rngp.l[x]<=t&&rngp.h[x]<=q.tight;
    if(ready!=bool(truth0[x]))throw std::logic_error("false exact first Hall cone");++firsts;
    if(!ready||t+1==n)continue;
    int z=s.following(q,rngp.h[x]);
    for(int y=1;y<=n;y++)if(y!=x&&!used[y]){
     int pred=pre[y]-int(std::binary_search(cd.next[x].begin(),cd.next[x].end(),y));
     bool ok=!pred&&rngp.l[y]<=t+1&&rngp.h[y]<=z;
     if(ok!=bool((truth0[x]>>y)&1))throw std::logic_error("false exact two-position Hall cone");++seconds;
    }
   }
  }
  ++graphs;for(int mode=0;mode<3;mode++){
   CalendarOpts o;o.fix=fix;o.seed=65486u+mode;o.look=mode*.34;o.commit=mode%2+1;o.first=mode?u(n)+1:0;
   CalendarWork p0;auto res=s.construct(o,p0);if(!res||!res->e.valid)throw std::logic_error("large budget Hall constructor failed");++loose;
  }
  d.B=C+(k%2);CalendarOpts o;o.fix=fix;o.fee=5.;CalendarWork p0;auto res=s.construct(o,p0);
  if(res){if(!res->e.valid||res->e.C>d.B)throw std::logic_error("claimed budget success not exact");++strict;}
  else ++failedBudget;
 }
 std::cout<<"graphs "<<graphs<<" brute_permutations "<<perms<<" feasible_prefix_states "<<prefixes
 <<" exact_ready_checks "<<firsts<<" exact_two_step_checks "<<seconds<<" legal_without_binding_fee "<<loose
 <<" exact_budget_greedy_success "<<strict<<" exact_budget_heuristic_failed "<<failedBudget<<'\n';
}
