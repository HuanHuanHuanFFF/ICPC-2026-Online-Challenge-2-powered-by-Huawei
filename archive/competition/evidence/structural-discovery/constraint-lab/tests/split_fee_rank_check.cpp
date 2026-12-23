#include "../src/SplitFeeRank.hpp"
#include "../src/FeeCalendar.hpp"
#include <iostream>
#include <random>
#include <iomanip>
using namespace cutprice;
int main(){
 std::mt19937_64 rng(392861093191834ULL);auto u=[&](int n)->int{return rng()%n;};
 L cases=0,total=0,cert=0,better=0,exact=0,charged=0,removed=0,checked=0,baselineFails=0,strongWitness=0,rounds=0,assignmentWords=0,DAGagree=0;
 for(int t=0;t<460;t++){
  int n=3+u(6);Graph d(n);d.C0=1+u(10000);d.Q=0;
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),rng);
  for(int i=0;i<n;i++){
   int x=p[i];d.O[x]=u(50001);d.P[x]=1+u(10000);d.lo[x]=t%3?u(i+1):0;d.hi[x]=t%3?i+u(n-i):n-1;
   for(int j=0;j<n;j++){int y=p[j];if(i<j&&u(7)==0)d.arcs.emplace_back(x,y);}
  }
  d.B=assess(d,p).C+(t%2?u(750000000):0);CalendarGeometry g(d);SplitFeeRank F(g);FeeCalendar simple(g);
  std::vector<std::vector<int>>known;auto w=p;std::sort(w.begin(),w.end());do{
   ++total;auto e=assess(d,w);if(!e.badw&&!e.bade)known.push_back(w);
  }while(std::next_permutation(w.begin(),w.end()));
  for(int j=0;j<9;j++){
   std::vector<SplitFeeRank::Bound>fix;int x=1+u(n),y=1+u(n),slot=0;
   if(j>0){if(x==y)y=y%n+1;slot=u(n-1);fix={{x,slot,slot},{y,slot+1,slot+1}};}
   SplitFeeRank::Opts o;o.rounds=8;o.dagTolls=j%2==1;
   auto z=F.solve(fix,o);
   L trueMin=SplitFeeRank::INF;std::vector<std::vector<L>>by(n+1,std::vector<L>(n,SplitFeeRank::INF));int count=0;
   for(const auto&q:known){
    if(!fix.empty()&&(q[slot]!=x||q[slot+1]!=y))continue;auto e=assess(d,q);++count;trueMin=std::min(trueMin,e.C);
    for(int i=0;i<n;i++)by[q[i]][i]=std::min(by[q[i]][i],e.C);
   }
   if(z.date!=bool(count)||z.has!=bool(count)||!z.complete)
    throw std::logic_error("split fee false calendar proof or unfinished tiny assignment");
   if(!z.has)continue;
   ++cases;rounds+=z.w.rounds;
   if(z.lower>trueMin*o.scale||z.certified!=(z.lower>d.B*o.scale)||z.exact&&z.lower!=trueMin*o.scale)
    throw std::logic_error("true fee lower exceeded primal or wrong exact claim");
   better+=z.lower>z.first;exact+=z.exact;DAGagree+=!z.claim.inconsistent;
   if(z.certified){
    ++cert;L baseline=fix.empty()?simple.lower:simple.portal(x,y,slot);
    if(baseline<=d.B){++baselineFails;
     if(!strongWitness){
      strongWitness=1;
      std::cout<<"pair_floor_counterexample n "<<n<<" gate "<<x<<"->"<<y<<" slot "<<slot+1<<" B "<<d.B<<" pair-old "<<baseline
       <<" first/scale "<<z.first<<'/'<<o.scale<<" split/scale "<<z.lower<<'/'<<o.scale<<" trueMin "<<trueMin<<" iterations "<<z.w.rounds<<" root";
      for(int i=0;i<n;i++)std::cout<<' '<<p[i];
      std::cout<<" params";
      for(int i=1;i<=n;i++)std::cout<<' '<<d.O[i]<<':'<<d.P[i]<<':'<<d.lo[i]+1<<':'<<d.hi[i]+1;
      std::cout<<" C0 "<<d.C0<<" arcs";for(auto[x,y]:d.arcs)std::cout<<' '<<x<<':'<<y;std::cout<<'\n';
     }
    }
   }
   if(j<=2)for(int x=1;x<=n;x++)for(int t=0;t<n;t++){
    auto l=F.rankLower(z,x,t);++checked;
    if(by[x][t]<SplitFeeRank::INF&&l>by[x][t]*o.scale)throw std::logic_error("conditioned fee lower exceeded true optimum");
    removed+=l>d.B*o.scale&&by[x][t]<SplitFeeRank::INF;
    charged+=l>d.B*o.scale&&by[x][t]==SplitFeeRank::INF;
   }
   if(n<=7&&j%3==0){
    auto a=p;std::sort(a.begin(),a.end());L m=SplitFeeRank::INF;
    do{++assignmentWords;L c=0;bool ok=true;for(int i=0;i<n;i++){auto p0=z.table[a[i]][i];if(p0==SplitFeeRank::INF){ok=false;break;}c+=p0;}
     if(ok)m=std::min(m,c);
    }while(std::next_permutation(a.begin(),a.end()));
    if(m!=z.a.val)throw std::logic_error("wrong assignment optimum");
   }
  }
 }
 if(!strongWitness)throw std::logic_error("no new exact budget exclusion beyond single-gate pair floor");
 std::cout<<"graphs 460 physical_words "<<total<<" eligible_calls "<<cases<<" assignment_words "<<assignmentWords<<" rounds "<<rounds
          <<" improved_after_dual_update "<<better<<" true_fee_exact "<<exact<<" full_row_witness_coherence "<<DAGagree
          <<" certified_over_B "<<cert<<" old_pair_bound_could_not_exclude "<<baselineFails<<" rank_checked "<<checked
          <<" actual_calendar_rank_ruled_by_fee "<<removed<<" other_off_dates_detected "<<charged<<'\n';
}
