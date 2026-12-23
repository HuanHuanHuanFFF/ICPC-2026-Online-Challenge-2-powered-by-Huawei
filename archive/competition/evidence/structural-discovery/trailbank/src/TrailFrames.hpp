#pragma once
#include "TrailCollector.hpp"
#include <limits>
namespace trailhist{
// O(Ln) low-state deviation masks, deterministic priority reservoir of DISTINCT exact words, not dwell-time occupancy.
template<int L>struct Frames{
 struct Frame{std::vector<uint16_t>to;uint64_t hash=0;int first=0,last=0;};std::vector<Frame>stored;std::vector<int>ns;int n=0,t=0;
 void init(int k){n=k;t=0;ns.assign(k+1,0);stored.clear();}
 void observe(const int*a,const int*q){++t;for(int i=0;i<n;i++)ns[a[i]]=a[i+1];ns[a[n]]=0;std::vector<uint16_t>to(n+1,0);int nf=0;
  for(int i=1;i<n;i++)if(ns[q[i]]!=q[i+1]){to[q[i]]=q[i+1];++nf;}if(!nf)return;
  uint64_t h=1469598103934665603ull;
  for(int x=1;x<=n;x++)if(to[x])h=(h^uint64_t(x*503+to[x]))*1099511628211ull;
  h^=h>>30;h*=0xbf58476d1ce4e5b9ull;h^=h>>27;h*=0x94d049bb133111ebull;h^=h>>31;
  for(auto &v:stored)if(v.hash==h&&v.to==to){v.last=t;return;}
  if((int)stored.size()<L){stored.push_back({std::move(to),h,t,t});return;}
  int k=0;for(int i=1;i<L;i++)if(stored[i].hash>stored[k].hash)k=i;if(h<stored[k].hash)stored[k]={std::move(to),h,t,t};
 }
 std::vector<const Frame*> chronological()const{std::vector<const Frame*>v;for(auto&q:stored)v.push_back(&q);
  std::sort(v.begin(),v.end(),[](auto*a,auto*b){return a->last!=b->last?a->last<b->last:a->first<b->first;});return v;}
};
}
