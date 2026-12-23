#include <cstdlib>
#include <cmath>
#include <iostream>
#include <random>
#include <memory>
#include "../src/PortTree.hpp"
using namespace porttree;
int main(){std::mt19937_64 r(79328011287ULL);long long masks=0,rel=0,dead=0,non=0,ties=0;
for(int rep=0;rep<2500;++rep){
 int n=2+r()%18,k=r()%((n+1)/2+1);std::vector<int> c(n+1),ord(n+1);
 std::iota(c.begin(),c.end(),0);std::iota(ord.begin(),ord.end(),0);std::shuffle(c.begin(),c.end(),r);std::shuffle(ord.begin(),ord.end(),r);
 if(rep%4<2){for(int j=0;j<=n;++j)c[ord[j]]=ord[(j+1)%(n+1)];std::shuffle(ord.begin(),ord.end(),r);}
 std::vector<Offer> o;for(int j=0;j<k;++j)o.push_back({ord[2*j],ord[2*j+1],double(int(r()%13)-6)});
 Basis t;if(!t.init(n,c.data(),o))abort();for(int trial=0;trial<6;++trial){U on=0,off=0;
  if(trial)for(int j=0;j<k;++j){int x=r()%7;if(x==1)on|=U(1)<<j;if(x==2)off|=U(1)<<j;}
  int a[M];auto z=t.solve(on,off);double best=-1e99;int eq=0;
  for(U s=0;s<(U(1)<<k);++s)if((s&on)==on&&!(s&off)){
   std::vector<int> q=c;double g=0;for(int j=0;j<k;++j)if(s>>j&1){std::swap(q[o[j].x],q[o[j].y]);g+=o[j].w;}
   int v=q[0],h=1;while(v){++h;v=q[v];}++masks;if(h!=n+1)continue;
   if(g>best){best=g;eq=0;}if(g==best)++eq;
  }
  if(z.ok!=(best>-1e90)||z.ok&&(z.sum!=best||!t.route(z.mask,a)||(z.mask&on)!=on||(z.mask&off)))abort();
  ++rel;dead+=!z.ok;non+=z.ok&&z.rings>1;ties+=eq>=2;
 }}
 std::cout<<"2500 arbitrary/cyclic initial covers, "<<rel<<" locked subproblems, "<<masks<<" independently walked words, "<<dead<<" disconnected, "<<non<<" repaired, "<<ties<<" tied maxima; no disagreement.\n";
}
