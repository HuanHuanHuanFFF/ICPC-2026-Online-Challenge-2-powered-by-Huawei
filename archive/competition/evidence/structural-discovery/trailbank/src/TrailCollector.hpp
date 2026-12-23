#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>
namespace trailhist {
// Low-memory chronological synopsis. Do not pass a target or any later history.
// Arrays a[0..n], q[0..n] are incumbent / sampled low at the same time; [0]=0.
// K banks per tail, evicted by (episode count, recency, count), using dense only when K=n.
struct Note { uint16_t y=0,tot=0,ep=0,last=0,loc=0,left=0,right=0,preleft=0,postright=0;uint32_t lsig=0,rsig=0;};
inline uint32_t seqHash(const int* a,int k){uint32_t h=2166136261u;for(int i=0;i<k;i++)h=(h^uint32_t(a[i]))*16777619u;return h;}
inline void sat(uint16_t &v){if(v<65535)++v;}
template<int K>struct Collector{
 using R=std::array<Note,K>;int n=0;uint16_t step=0;
 std::vector<R> bank;std::vector<int>prev,prevInc,lastword,ix,oldnext,left,right;
 void init(int nn){if(nn>500||nn<1)throw std::invalid_argument("bad n");n=nn;step=0;bank.assign(n+1,{});
  prev.assign(n+1,-1);prevInc.assign(n+1,-1);lastword.assign(n+1,0);ix.resize(n+1);oldnext.resize(n+1);left.resize(n+1);right.resize(n+2);}
 const Note* get(int u,int v)const{if(u<=0||u>n||v<=0||v>n)return nullptr;for(const auto&e:bank[u]){if(e.y==v)return &e;if(!e.y)break;}return nullptr;}
 // Exact per-edge counts when K >= number of distinct low deviations from each tail in the sample;
 // otherwise a bounded sketch, not a count-min guarantee.
 void observe(const int *a,const int*q){if(!step&&!n)throw std::logic_error("init first");if(step==65535)return;++step;
  for(int i=0;i<n;i++)oldnext[a[i]]=a[i+1];oldnext[a[n]]=0;
  for(int i=1;i<=n;i++){ix[a[i]]=i;lastword[q[i-1]]=q[i];}lastword[q[n]]=0;
  left[1]=1;for(int i=2;i<=n;i++)left[i]=ix[q[i-1]]+1==ix[q[i]]?left[i-1]+1:1;
  right[n]=1;for(int i=n-1;i>=1;i--)right[i]=ix[q[i]]+1==ix[q[i+1]]?right[i+1]+1:1;
  for(int i=1;i<=n;i++){int u=q[i],v=(i<n?q[i+1]:0);if(v&&oldnext[u]!=v){
    auto& row=bank[u];int k=0;for(;k<K && row[k].y && row[k].y!=v;k++){}
    if(k==K){k=0;for(int h=1;h<K;h++)if(std::array<int,3>{row[h].ep,row[h].last,row[h].tot}<std::array<int,3>{row[k].ep,row[k].last,row[k].tot})k=h;row[k]={};}
    auto& e=row[k];if(!e.y)e.y=v;sat(e.tot);if(prev[u]!=v||prevInc[u]==v)sat(e.ep);
    e.last=step;e.loc=i;e.left=std::min(12,left[i]);e.right=std::min(12,right[i+1]);
    e.preleft=i>1?q[i-1]:0;e.postright=i+1<n?q[i+2]:0;e.lsig=seqHash(q+i-e.left+1,e.left);e.rsig=seqHash(q+i+1,e.right);
   }
   prev[u]=v;prevInc[u]=oldnext[u];
  }}
};
}
