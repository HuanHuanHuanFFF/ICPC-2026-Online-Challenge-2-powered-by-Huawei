#include <cmath>
#include <array>
#include <cstdlib>
#include <iostream>
#include <random>
#include "../src/PortTree.hpp"
using namespace porttree;
int main(){std::mt19937_64 r(303114841);long long subs=0,raw=0;for(int rep=0;rep<600;rep++){
 int n=3+r()%13,np=n+1,k=np/2;std::vector<int> a(np),b(np);std::iota(a.begin(),a.end(),0);b=a;std::shuffle(a.begin(),a.end(),r);std::shuffle(b.begin(),b.end(),r);std::vector<std::pair<int,int>> red,blue;std::vector<int> p(np);
 for(int j=0;j<k;j++){red.push_back({a[2*j],a[2*j+1]});blue.push_back({b[2*j],b[2*j+1]});}for(int i=0;i<np;++i)p[i]=(i+1)%np;
 int E[21][21];for(int i=0;i<np;++i)for(int j=0;j<np;++j)E[i][j]=r()%501;
 for(int t=0;t<8;++t){bool lockBlue=t%2;U fixed=r()%((U)1<<k);auto h=b;std::iota(h.begin(),h.end(),0);auto& f=lockBlue?blue:red;auto& v=lockBlue?red:blue;
  for(int j=0;j<k;++j)if((fixed>>j)&1)std::swap(h[f[j].first],h[f[j].second]);
  std::vector<int> c(np);int base=0;for(int i=0;i<np;++i){c[i]=p[h[i]];base+=E[i][c[i]];}std::vector<Offer> ops;
  for(auto [x,y]:v){if(lockBlue)x=h[x],y=h[y];int gain=E[x][c[y]]+E[y][c[x]]-E[x][c[x]]-E[y][c[y]];ops.push_back({x,y,double(gain)});}
  Basis oracle;if(!oracle.init(n,c.data(),ops))abort();auto best=oracle.solve();
  int mx=-1;for(U word=0;word<(U(1)<<k);++word){auto j=b;std::iota(j.begin(),j.end(),0);for(int i=0;i<k;++i)if(word>>i&1)std::swap(j[v[i].first],j[v[i].second]);std::vector<int> cc(np);int sum=0;
   for(int i=0;i<np;++i){cc[i]=lockBlue?p[j[h[i]]]:p[h[j[i]]];sum+=E[i][cc[i]];}
   int x=cc[0],cnt=1;while(x){++cnt;x=cc[x];}if(cnt==np)mx=std::max(mx,sum);++raw;}
  if((best.ok!=(mx>=0))||best.ok&&int(best.sum+base)!=mx)abort();++subs;
 }}
 std::cout<<subs<<" fixed-red/fixed-blue coordinate optimizations vs "<<raw<<" independent p*R*B masks: match.\n";
}
