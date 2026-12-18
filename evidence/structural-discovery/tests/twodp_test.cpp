#include "../src/TwoLayerDP.hpp"
#include <random>
#include <iostream>
#include <numeric>
#include <cstdlib>
using namespace portdp;
int main(){std::mt19937 r(84722106);long long words=0,locked=0;int eq=0;for(int rep=0;rep<1050;++rep){
 int n=2+r()%12,nr=r()%((n+1)/2+1),nb=r()%((n+1)/2+1);std::vector<int> order(n+1),p(n+1);std::iota(order.begin(),order.end(),0);p=order;
 std::shuffle(p.begin(),p.end(),r);std::vector<P> R,B;for(auto j:{0,1}){std::shuffle(order.begin(),order.end(),r);for(int k=0;k<(j?nb:nr);++k)(j?B:R).emplace_back(order[2*k],order[2*k+1]);}
 int E[21][21],c[21];for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)E[x][y]=int(r()%17)-8;
 Coupled g;if(!g.init(n,p.data(),R,B))abort();for(int t=0;t<5;t++){U pon=0,poff=0,qon=0,qoff=0;if(t){for(int i=0;i<nr;++i){int k=r()%6;if(!k)pon|=U(1)<<i;if(k==1)poff|=U(1)<<i;}for(int i=0;i<nb;++i){int k=r()%6;if(!k)qon|=U(1)<<i;if(k==1)qoff|=U(1)<<i;}}
 auto b=g.solve([&](int x,int y){return double(E[x][y]);},pon,poff,qon,qoff);int best=-999999,num=0;
 for(U i=0;i<(U(1)<<nr);++i)if((i&pon)==pon&&!(i&poff))for(U j=0;j<(U(1)<<nb);++j)if((j&qon)==qon&&!(j&qoff)){
  std::vector<int> v=p;for(int k=0;k<nr;k++)if(i>>k&1)std::swap(v[R[k].first],v[R[k].second]);for(int k=0;k<nb;k++)if(j>>k&1)std::swap(v[B[k].first],v[B[k].second]);int u=0;for(int x=0;x<=n;++x)u+=E[x][v[x]];if(u>best)best=u,num=0;num+=u==best;++words;}
 g.build(b.red,b.blue,c);int z=0;for(int x=0;x<=n;++x)z+=E[x][c[x]];
 if(!b.ok||b.value!=best||z!=best||(b.red&pon)!=pon||(b.blue&qon)!=qon||b.red&poff||b.blue&qoff)abort();++locked;eq+=num>1;}}
 std::cout<<locked<<" 2-layer weighted cover DPs vs "<<words<<" independently walked assignments; "<<eq<<" tied optima, no disagreement.\n";
}
