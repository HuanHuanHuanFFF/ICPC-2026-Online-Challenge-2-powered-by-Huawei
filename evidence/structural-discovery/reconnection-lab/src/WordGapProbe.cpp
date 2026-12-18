#include "WordGapFlow.hpp"
using namespace std;
using word_gap_flow::I;
int main(){
 ownedprobe::Input g;g.load(cin);const int n=g.n;
 rootless_word::Model M(g);if(!M.ok)return 2;
 int best=*max_element(g.S.begin(),g.S.end());if(!best)return 3;
 vector<int>pre(n+1),next(n+1);int arcs=0;
 bool zeros=true,riskZero=true;
 for(int x=1;x<=n;++x)for(int y=1;y<=n;++y){
  int s=g.at(g.S,x,y);riskZero&=g.at(g.R,x,y)==0;
  if(s==best){if(x==y||pre[y]||next[x])return 3;next[x]=y;pre[y]=x;++arcs;}
  else if(s)zeros=false;
 }
 vector<vector<int>>W;int seen=0;
 for(int x=1;x<=n;++x)if(!pre[x]&&next[x]){
  vector<int>q;
  for(int y=x;y;y=next[y]){q.push_back(y);if(next[y])++seen;}
  W.push_back(std::move(q));
 }
 if(seen!=arcs||W.empty())return 3;
 vector<int>rank(n+1);
 for(int i=0;i<n;++i)rank[M.top[i]]=i;
 sort(W.begin(),W.end(),[&](const auto&a,const auto&b){return rank[a.front()]<rank[b.front()];});
 bool ordered=true;
 for(int i=1;i<int(W.size());++i)ordered&=M.before[W[i].front()].test(W[i-1].back());
 word_gap_flow::Model F(M,W);if(!F.ok)return 4;
 auto end=clock()+clock_t(1.45*CLOCKS_PER_SEC);
 auto z=F.solve(3000,[&]{return clock()>=end;});
 if(!z.ok||z.real.reason)return 5;
 auto v=ownedprobe::full(g,z.plan.word);
 assert(!v.reason&&v.c==z.real.c);
 I free=0,dual=0;
 for(int x:F.ext)free+=*min_element(F.price[x].begin(),F.price[x].end());
 auto midpoint=F.bounds;
 for(int j=0;j<F.k;++j)midpoint.L[j]=midpoint.R[j]=(midpoint.L[j]+midpoint.R[j])/2;
 auto mid=F.solveFlow(midpoint,[]{return false;});
 I globalRange=0;
 // Every differing pair changes C by at most its true order-cost width.
 for(int x=1;x<=n;++x)for(int y=1;y<x;++y)globalRange+=abs(M.cost(x,y)-M.cost(y,x));
 const I H=g.Q+I(arcs)*best;
 bool total=ordered&&zeros&&riskZero&&F.exactFee&&z.complete&&v.g==H
    &&(static_cast<__int128>(globalRange)*H<static_cast<__int128>(best)*g.B);
 cerr<<setprecision(16)<<"GAP "<<F.k<<" exterior "<<F.m<<" true min "<<v.c<<" B "<<g.B
    <<" gain "<<v.g<<" score "<<v.val(g)<<" range "<<globalRange<<" total "<<total<<" complete "<<z.complete
    <<" actual augment "<<z.augment<<" scopes "<<z.nodes<<" intrinsic "<<F.constant
    <<" unconstrained "<<F.constant+free<<" mid "<<(mid.ok?mid.fee:-1)<<" arch "<<z.points.amount.back()<<"\n";
 for(int i=1;i<=n;++i)cout<<z.plan.word[i-1]<<(i==n?'\n':' ');
 return 0;
}
