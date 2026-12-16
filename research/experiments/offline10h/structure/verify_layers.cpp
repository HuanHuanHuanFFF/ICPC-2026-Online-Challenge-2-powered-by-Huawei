#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <numeric>
#include <cmath>
using namespace std;
constexpr int N=10;
int n,topK[N],nbr[N][N],W[N][N];
double edgeScale=1.;
#include "s3.hpp"
int main(){
 auto& g=Port::Threshold::g;int cases=0,checks=0;
 for(int n=1;n<=4;n++)for(int m=0;m<(1<<(n*n));m++){
  g.init(n);++cases;
  auto arc=[&](int i,int j){return m>>((i-1)*n+j-1)&1;};
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(arc(i,j))g.arc(i,j);
  int d=g.extend();
  g.pay();
  int p[N],sum=0,best=n;
  for(int i=1;i<=n;i++){
   p[i]=i;sum+=g.pa[i]+g.pb[i];
   assert(abs(g.pa[i])<=1&&abs(g.pb[i])<=1);
   for(int j=1;j<=n;j++)assert(g.pa[i]+g.pb[j]<=2*(1-arc(i,j)));
  }
  assert(sum==2*d);
  do{
   int miss=0;
   for(int i=1;i<=n;i++)miss+=1-arc(i,p[i]);
   assert(miss>=d);best=min(best,miss);checks++;
  }while(next_permutation(p+1,p+n+1));
  assert(best==d);
  for(int i=1;i<=n;i++)if(!arc(i,i))g.arc(i,i);
  assert(!g.extend());g.pay();
  for(int i=1;i<=n;i++)assert(g.l[i]&&g.r[g.l[i]]==i);
 }
 printf("%d graphs %d permutations\n",cases,checks);
}
