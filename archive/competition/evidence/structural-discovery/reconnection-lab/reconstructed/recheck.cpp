#include "word-phase.hpp"
#include "companion-hall.hpp"
#include "pair-fee-surface.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>

int main() {
  std::mt19937 r(229101);
  int clock=0, legal=0, doublepins=0, fees=0;
  for(int q=0;q<330;q++){
    const int n=5+r()%4, k=2+(n>=6 && q%3==0);
    std::vector<int> l(n),h(n),w(n);
    std::iota(w.begin(),w.end(),0);
    for(int i=0;i<n;i++){l[i]=r()%(i+1);h[i]=i+r()%(n-i);}
    std::vector<std::pair<int,int>> D;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(r()%6==0)D.emplace_back(i,j);
    auto seed=w;
    std::shuffle(seed.begin(),seed.end(),r);
    std::vector<std::vector<int>> names(k);
    for(int a=0;a<k;a++)names[a]={seed[2*a],seed[2*a+1]};
    if(q%4==0)for(int a=0;a<k;a++)names[a]={2*a,2*a+1};
    cfrec::WordPhase g(l,h,D,names);
    auto actual=[&](const std::vector<int>& x){
      if(x.size()!=w.size()||std::set<int>(x.begin(),x.end()).size()!=w.size())return std::vector<int>{};
      std::vector<int> p(n);
      for(int j=0;j<n;j++){if(x[j]<0||x[j]>=n||l[x[j]]>j||h[x[j]]<j)return std::vector<int>{};p[x[j]]=j;}
      for(auto [a,b]:D)if(p[a]>=p[b])return std::vector<int>{};
      std::vector<int> z;
      for(int a=0;a<k;a++){
        int s=p[names[a][0]];
        if(p[names[a][1]]!=s+1||(!z.empty()&&s<=z.back()+1))return std::vector<int>{};
        z.push_back(s);
      }
      return z;
    };
    std::set<std::vector<int>> allowed;
    do {auto v=actual(w);if(!v.empty()){allowed.insert(v);++legal;}}while(std::next_permutation(w.begin(),w.end()));
    auto visit=[&](auto self,std::vector<int> s)->void{
      if(int(s.size())==k){
        bool y=allowed.contains(s);
        assert(g.accepts(s)==y);++clock;
        if(y)assert(actual(g.materialize(s))==s);
        return;
      }
      for(int u=(s.empty()?0:s.back()+2);u+1<n;u++){
        auto v=s;v.push_back(u);self(self,v);
      }
    };
    visit(visit,{});
    std::vector<int> a;
    assert(g.earliest(a)==!allowed.empty());
    if(!allowed.empty())assert(actual(g.materialize(a))==a);
  }
  for(int q=0;q<240;q++) {
    int n=3+r()%5;
    std::vector<int> l(n),h(n),p(n);
    std::iota(p.begin(),p.end(),0);
    for(int i=0;i<n;i++){l[i]=r()%(i+1);h[i]=i+r()%(n-i);}
    cfrec::HallClock g(l,h);assert(g.ok);
    std::set<std::tuple<int,int,int>> truepairs;
    do {
      bool b=true;for(int i=0;i<n;i++)if(i<l[p[i]]||i>h[p[i]])b=false;
      if(b)for(int i=0;i+1<n;i++)truepairs.emplace(i,p[i],p[i+1]);
    } while(std::next_permutation(p.begin(),p.end()));
    for(int i=0;i+1<n;i++)for(int x=0;x<n;x++)for(int y=0;y<n;y++) {
      assert(g.adjacent(i,x,y)==truepairs.contains({i,x,y}));++doublepins;
    }
  }
  for(int q=0;q<400;q++){
    const int n=1+r()%6;
    std::vector<cfrec::Costs3> f(n);
    std::vector<unsigned> m(n);
    for(int i=0;i<n;i++){m[i]=1+r()%7;for(int j=0;j<3;j++)f[i][j]=int(r()%501)-250;}
    auto fast=cfrec::pair_fee_surface(f,m);
    std::vector slow(n+1,std::vector<cfrec::Money>(n+1,cfrec::NoBid));
    auto enumerate=[&](auto self,int i,int p,int q,cfrec::Money c)->void {
      if(i==n){slow[p][q]=std::min(slow[p][q],c);return;}
      for(int j=0;j<3;j++)if(m[i]>>j&1u)self(self,i+1,p+(j==0),q+(j<2),c+f[i][j]);
    };
    enumerate(enumerate,0,0,0,0);assert(fast==slow);fees+=(n+1)*(n+1);
  }
  std::cout<<"{\042geometry_charts\042:330,\042original_valid_words_with_all_blocks\042:"<<legal<<",\042phase_tuples\042:"<<clock<<",\042double_pin_queries\042:"<<doublepins<<",\042fee_table_cells\042:"<<fees<<"}\n";
}
