#pragma once
#include "tb_graph.hpp"
namespace cohortrecruit {
using tb::Graph;using tb::vector;
using Bits=std::bitset<tb::MAXN>;
struct Grow{
 Bits all,dag,calendar;
 vector<int> history;
 bool inBounds=true;
 int who=0;
};
struct Membership{
 const Graph&d;
 vector<int> due;
 explicit Membership(const Graph&D):d(D),due(d.n){
  std::iota(due.begin(),due.end(),1);
  std::sort(due.begin(),due.end(),[&](int a,int b){return std::pair(d.j[a].r,a)<std::pair(d.j[b].r,b);});
 }
 Grow fixedStart(int left,const Bits&need)const{
  if(left<1||left>d.n||need.none()||need[0])throw std::invalid_argument("real nonempty group at a chosen left date");
  Grow R;Bits A,B;
  auto add=[&](int x){
   R.all[x]=true;A|=d.desc[x];B|=d.anc[x];R.history.push_back(x);
   if(d.j[x].r<left)R.inBounds=false,R.who=x;
  };
  for(int x=1;x<=d.n;x++)if(need[x])add(x);
  for(int i=d.n+1;i<tb::MAXN;i++)if(need[i])throw std::invalid_argument("unphysical name");
  int len=R.history.size(),a=0;
  while(R.inBounds){
   const int right=left+len-1;
   if(right>d.n){R.inBounds=false;break;}
   while(a<d.n&&d.j[due[a]].r<=right){
    int x=due[a++];
    if(d.j[x].l>=left&&!R.all[x])R.calendar[x]=true,add(x);
   }
   Bits M=A&B&~R.all;
   for(int x=1;x<=d.n&&M.any();x++)if(M[x]){
    M[x]=false;R.dag[x]=true;add(x);
   }
   if(!R.inBounds||int(R.history.size())==len)break;
   len=R.history.size();
  }
  // A task after the CURRENT right edge is not a contradiction: later
  // augmentation could reach it. Already-left and physical overflow are.
  return R;
 }
};
}
