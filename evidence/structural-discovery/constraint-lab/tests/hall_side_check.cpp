#include "../src/HallSide.hpp"
#include <iostream>
#include <random>
#include <set>
#include <map>
using namespace cutprice;
int main(int argc,char**argv){
 int limit=argc>1?std::stoi(argv[1]):360;std::mt19937_64 rng(190519012167ULL);
 auto pick=[&](int k){return int(rng()%k);};
 L phys=0,gateP=0,match=0,sideP=0,sideT=0,combined=0,realization=0;L typ[8]{};
 for(int sample=0;sample<limit;++sample){
  int n=4+pick(5);Graph g(n);g.C0=1;g.B=100000000;g.Q=1000;
  std::vector<int> root(n),q,p;std::iota(root.begin(),root.end(),1);std::shuffle(root.begin(),root.end(),rng);q=root;std::shuffle(q.begin(),q.end(),rng);
  std::vector<int> pq(n+1);for(int j=0;j<n;j++)pq[q[j]]=j;
  for(int j=0;j<n;j++){
   int x=root[j];g.O[x]=pick(200);g.P[x]=1+pick(10);
   int a=std::min(j,pq[x]),b=std::max(j,pq[x]);g.lo[x]=sample%4?pick(j+1):pick(a+1);g.hi[x]=sample%4?j+pick(n-j):b+pick(n-b);
   for(int i=j+1;i<n;i++)if(pick(5)==0&&(sample%4||pq[x]<pq[root[i]]))g.arcs.emplace_back(x,root[i]);
  }
  std::vector<int> mix=root;std::shuffle(mix.begin(),mix.end(),rng);
  std::vector<Gate> gs;const std::vector<int>&ret=sample%5?mix:root;
  if(sample%3){int a=pick(n-1);gs.push_back({a,{ret[a],ret[a+1]}});if(sample%2&&n>4){std::vector<int>x;for(int i=0;i<n;i++)if(i!=a&&i!=a+1)x.push_back(i);int b=x[pick(x.size())];gs.push_back({b,{ret[b]}});}}
  std::vector<int> slot(n),blocked(n+1);
  for(auto&x:gs)for(int i=0;i<int(x.w.size());i++){slot[x.slot+i]=x.w[i];blocked[x.w[i]]=1;}
  std::vector<int>free;for(int x:root)if(!blocked[x])free.push_back(x);int m=free.size();
  std::vector<int> bounds{0,m};
  if(m>=2){if(sample%3==0)bounds.push_back(1+pick(m-1));else if(sample%3==1&&m>2){bounds.push_back(1+pick(m-1));bounds.push_back(1+pick(m-1));}}
  std::sort(bounds.begin(),bounds.end());bounds.erase(std::unique(bounds.begin(),bounds.end()),bounds.end());
  std::vector<int>rank(n+1),roles;for(int i=1;i<int(bounds.size());i++)for(int k=bounds[i-1];k<bounds[i];k++)roles.push_back(i-1);
  std::set<std::vector<int>> realizable;p=root;std::sort(p.begin(),p.end());
  do{
   ++phys;if(!std::equal(slot.begin(),slot.end(),p.begin(),[](int a,int b){return !a||a==b;}))continue;++gateP;
   bool feasible=true;for(int i=0;i<n&&feasible;i++)feasible=g.lo[p[i]]<=i&&i<=g.hi[p[i]],rank[p[i]]=i;
   if(!feasible)continue;for(auto[x,y]:g.arcs)if(rank[x]>=rank[y]){feasible=false;break;}
   if(!feasible)continue;
   std::vector<int> b(n+1,-1);int t=0;for(int i=0;i<n;i++)if(!slot[i])b[p[i]]=roles[t++];realizable.insert(std::move(b));++match;
  }while(std::next_permutation(p.begin(),p.end()));
  Router r(g,root);GateCalendar cal(g,r,gs);if((cal.gate.kind==SideCert::none)!=!realizable.empty())throw std::logic_error("global gate feasibility miscomputed");
  if(cal.gate.kind!=SideCert::none){++typ[cal.gate.kind];continue;}
  auto cb=[&](int x,int pos,int before){return std::sin(x*3.1+pos*2.07+before+sample*.003);};
  auto unpinned=cal.decode({}, {},cb);if(unpinned.empty())throw std::logic_error("gate remained unresolved");++combined;
  do{
   std::vector<int> b(n+1,-1);for(int i=0;i<m;i++)b[free[i]]=roles[i];++sideP;auto w=cal.membership(b,bounds);++typ[w.kind];
   bool good=realizable.contains(b);if((w.kind==SideCert::none)!=good)throw std::logic_error("one-sided Hall differs from exhaustive matching");
   if(!good){for(auto &a:realizable){
     if(w.kind==SideCert::side_hall){int keep=0;for(int x:w.jobs)keep+=a[x]==w.bin;if(keep>w.h)throw std::logic_error("side Hall witness fails");}
     if(w.kind==SideCert::side_edge||w.kind==SideCert::side_date){bool kept=true;for(int x:w.jobs)kept&=a[x]==b[x];if(kept)throw std::logic_error("membership witness fails");}
    }continue;}
   ++sideT;auto perm=cal.decode(b,bounds,cb);if(perm.empty())throw std::logic_error("fixed sides not decoded");
   int t=0;for(int i=0;i<n;i++){if(slot[i]){if(perm[i]!=slot[i])throw std::logic_error("gate escaped");}else if(b[perm[i]]!=int(std::upper_bound(bounds.begin(),bounds.end(),t++)-bounds.begin())-1)throw std::logic_error("side escaped");}
   ++realization;
  }while(std::next_permutation(roles.begin(),roles.end()));
 }
 std::cout<<"cases "<<limit<<" physical "<<phys<<" gate_match_words "<<gateP<<" valid "<<match<<" global_decodes "<<combined<<" fixed_side_sets "<<sideP<<" feasible "<<sideT<<" fully_decoded "<<realization<<" classes";
 for(int i=0;i<8;i++)std::cout<<' '<<i<<':'<<typ[i];std::cout<<'\n';
}
