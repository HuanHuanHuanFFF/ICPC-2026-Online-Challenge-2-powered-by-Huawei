#include <algorithm>
#include <cassert>
#include <bitset>
#include <cstdio>
#include <cstring>
#include <numeric>
#include <cmath>
using namespace std;
constexpr int N=14;
int n,topK[N],nbr[N][N],W[N][N];
double edgeScale=100.;
#include "s3.hpp"
#include "scope.hpp"
int main(){
 unsigned rng=814501u;
 auto random=[&](int k){rng^=rng<<5;rng^=rng>>4;rng^=rng<<13;return int(rng%k);};
 int cases=0,count=0,legal=0,tight=0,better=0,raw=0;
 for(int m=1;m<=8;m++)for(int u=0;u<200;u++){
  RankDefect r;r.begin(m);++cases;
  int d=random(101),p[N];
  for(int i=1;i<=m;i++){
   p[i]=i;
   int a=1+random(i),b=i+random(m+1-i);
   if(random(5)==0)a=b=i;
   for(int j=a;j<=b;j++)r.dom[i][j]=1;
   for(int j=1;j<=m;j++)r.hi[i][j]=i!=j&&random(100)<d;
  }
  auto original=r;r.project();
  int best=m;
  do{
   ++count;
   int v=0,good=true;
   for(int i=1;i<=m;i++){
    good&=original.dom[p[i]][i];
    if(i>1)v+=!r.hi[p[i-1]][p[i]];
   }
   if(good){++legal;assert(r.bound()<=v);best=min(best,v);}
  }while(next_permutation(p+1,p+m+1));
  assert(best<m);
  better+=r.bound()>max(0,r.scalar-1);
  raw+=max(0,r.scalar-1)==best;
  tight+=r.bound()==best;
 }
 printf("cases %d, permutations %d, feasible %d, edge exact %d, joint stronger %d, joint exact %d\n",cases,count,legal,raw,better,tight);
}
