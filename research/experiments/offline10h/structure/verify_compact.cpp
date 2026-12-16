#include <algorithm>
#include <cassert>
#include <bitset>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <numeric>
#include <cmath>
using namespace std;
constexpr int N=508;
int n,topK[N],nbr[N][N],W[N][N];
double edgeScale=100.;
#include "s3.hpp"
#include "hall.hpp"
int main(){
 using namespace chrono;
 auto& g=Port::Threshold::g;int cases=0;
 unsigned rng=327612u;
 auto gen=[&](){rng^=rng<<5;rng^=rng>>4;rng^=rng<<13;return rng;};
 for(n=1;n<=4;n++)for(int m=0;m<(1<<(n*n));m++){
  g.init(n);++cases;
  for(int i=1;i<=n;i++) {
   topK[i]=0;
   for(int j=1;j<=n;j++)if(m>>((i-1)*n+j-1)&1){
    g.arc(i,j);nbr[i][topK[i]++]=j;
   }
  }
  int d=g.extend();g.pay();fluxCredit();
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
   assert(W[i][j]==78*(g.pa[i]+g.pb[j]));
   W[i][j]=0;
  }
 }
 printf("%d small graphs\n",cases);
 n=500;
 for(int density:{0,1,5,15,50,80,100}){
  long long total=0,peak=0;int hits=0;
  for(int rep=0;rep<16;rep++){
   g.init(n);
   for(int i=1;i<=n;i++){
    topK[i]=0;
    for(int j=1;j<=n;j++)if((rep%4==0||j<=420)&&int(gen()%100)<density){
     g.arc(i,j);nbr[i][topK[i]++]=j;
    }
   }
   int d=g.extend();g.pay();
   auto begin=steady_clock::now();fluxCredit();
   long long us=duration_cast<microseconds>(steady_clock::now()-begin).count();
   total+=us;peak=max(peak,us);hits+=d>=15;
   for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
    assert(W[i][j]==(d>=15?78*(g.pa[i]+g.pb[j]):0));
    W[i][j]=0;
   }
  }
  printf("density %d/100, gated %d/16, mean %.1f max %lld us\n",density,hits,total/16.,peak);
 }
}
