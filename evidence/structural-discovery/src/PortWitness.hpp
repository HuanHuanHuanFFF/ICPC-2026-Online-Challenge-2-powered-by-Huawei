#pragma once
#include "PortTree.hpp"
namespace porttree {
// A position x in the linear route is 1..n. Sentinel 0 marks both ends.
// If bad, every completion must change at least one of the stated route arcs:
// q[L]->q[L+1] .. q[R-1]->q[R]. freebits limits bit-clause to choices still
// mutable in this fixed support; empty then certifies a dead fixed-pool node.
struct Witness{int L=0,R=0,kind=0,job=0,total=0;U choices=0;};
struct FenwickMax{
 int f[2*M+12]{},sz=0;
 void reset(int z){sz=z;std::fill_n(f,sz+1,-1);}
 void add(int i,int v){while(i<=sz){f[i]=std::max(f[i],v);i+=i&-i;}}
 int get(int i)const{int v=-1;while(i>0){v=std::max(v,f[i]);i-=i&-i;}return v;}
};
// getpre(x,emit) enumerates required immediate predecessors of x. Gaps in a
// transitively reduced DAG are fine if omitted arcs are logically implied.
template<class W,class PRE>
Witness witness(const Basis& b,const int*a,U freebits,W window,PRE getpre){
 const int n=b.n;int rank[M],eligible[M+1]{};rank[0]=0;
 for(int t=1;t<=n;++t)rank[a[t]]=t;
 for(int t=0;t<=n;++t){int j=b.bit[a[t]];eligible[t+1]=eligible[t]+(j>=0&&((freebits>>j)&1));}
 Witness res{};int key=0x7fffffff;
 auto interval=[&](int i,int j,int k,int x){if(i<0||i==j)return;if(i>j)std::swap(i,j);
  ++res.total;int v=(eligible[j]-eligible[i])*1024+j-i;if(v<key){key=v;res.L=i;res.R=j;res.kind=k;res.job=x;}};
 // A legal window-at-position needs no pairwise search. If all current windows
 // hold, delta=0 works for every interval. This saves two Fenwicks on a legal word.
 bool bad=false;for(int t=1;t<=n;++t){auto [l,r]=window(a[t]);if(t<l||t>r){bad=true;break;}}
 if(bad){FenwickMax L,R;int off=n+3;L.reset(2*n+7);R.reset(2*n+7);
  for(int t=0;t<=n+1;++t){int u=t&&t<=n?a[t]:0;auto [ll,rr]=u?window(u):std::pair<int,int>(t,t);
   int x=ll-t,y=rr-t;interval(R.get(off+x-1),t,1,u);interval(L.get(off-y-1),t,1,u);
   R.add(off+y,t);L.add(off-x,t);}}
 for(int t=1;t<=n;++t){int x=a[t];getpre(x,[&](int v){if(rank[v]>t)interval(t,rank[v],2,x);});}
 if(res.kind)for(int t=res.L;t<res.R;++t){int j=b.bit[a[t]];if(j>=0)res.choices|=U(1)<<j;}
 res.choices&=freebits;return res;
}
}
