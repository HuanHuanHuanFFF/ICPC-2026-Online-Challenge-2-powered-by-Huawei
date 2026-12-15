// CF2291A: two-sided max-plus seam reconstruction and variable tilings.
// https://codeforces.com/contest/2291/problem/A
#define TILE_LIB
#define CROSS
#include "tile.cpp"

namespace safety {
U prereq[N];
void small(int i,U used,ll length,ll cost,ll suffix){
 if(cost+length*suffix>B)return;
 if(i>n){
  cur.eval();
  if(better(cur,best))best=cur;
  return;
 }
 for(int x=1;x<=n;x++)if(!(used>>(x-1)&1)&&!(prereq[x]&~used)&&L[x]<=i&&i<=R[x]){
  cur.a[i]=x;
  small(i+1,used|(1u<<(x-1)),length+o[x],cost+length*p[x],suffix-p[x]);
 }
}
void exactBudget(){
 const int size=1<<n;
 vector<ll> cost(size,B+1);
 vector<int> prefix(size,0);
 vector<unsigned char> via(size);
 cost[0]=fixedCost;
 for(int t=0;t<size;t++){
  if(cost[t]>B)continue;
  int i=1+__builtin_popcount(t);
  for(int m=(size-1)^t;m;m&=m-1){
   int x=1+__builtin_ctz(m);
   if(L[x]>i||i>R[x]||(prereq[x]&~U(t)))continue;
   int r=t|(m&-m);
   ll q=cost[t]+(ll)p[x]*prefix[t];
   if(q<cost[r]){
    cost[r]=q;via[r]=x;prefix[r]=prefix[t]+o[x];
   }
  }
 }
 if(cost.back()<=B){
  int t=size-1;
  for(int i=n;i;i--){
   int x=via[t];t^=1<<(x-1);cur.a[i]=x;
  }
  cur.eval();best=cur;
 }
}
void repair(){
 if(n<=21)exactBudget();
 if(best.c<=B)return;
 // Disjoint rotations are optimized jointly when the inexpensive seed
 // is still over budget. There is no exact guarantee for large n.
 cur=best;seam::reset();
 memset(braid::arc,0,sizeof(braid::arc));
 seam::beta=1./max(1LL,B/n/n);
 for(int r=0;r<6&&best.c>B&&elapsed()<.25;r++){
  tile::solve<false>(0,n,30+r*7);
 }
 cur=best;
}
}
int main(int argc,char**argv){
 limit=4.25;
#ifdef LOCAL
 if(argc>1)limit=atof(argv[1]);
 if(argc>2)seed=atoi(argv[2]);
#endif
 init();start();
 if(n<=21)for(int x=1;x<=n;x++)for(int y:in[x])safety::prereq[x]|=1u<<(y-1);
 int free=0;
 for(int x=1;x<=n;x++)free+=L[x]<R[x];
 if(n<=10){
  safety::small(1,0,0,fixedCost,accumulate(p+1,p+n+1,0LL));
 }else if(free){
  bootstrap();
  if(best.c>B)safety::repair();
  seam::run(limit*.812);
  cur=best;seam::reset();seam::prepare();
  for(int radius:{28,52,72,105})if(elapsed()<limit*.865)tile::solve<false>(0,n,radius);
  polish(limit);
 }
#ifdef LOCAL
 cerr<<"time="<<elapsed()<<" f="<<best.F<<" cost="<<best.c<<"/"<<B<<" polish="<<solver.trials<<" crossings="<<braid::repaired<<'\n';
#endif
 for(int i=1;i<=n;i++)cout<<best.a[i]<<" \n"[i==n];
}
