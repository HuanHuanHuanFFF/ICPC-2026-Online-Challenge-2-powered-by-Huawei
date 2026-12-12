// Simultaneously tile a complete path into arbitrary interdependent rotations.
// Product-state DP with shared endpoint prices and stochastic backpointers.
#define SEAM_LIB
#include "seam.cpp"
namespace tile {
using namespace seam;
float dp[N][N];
int trace[N][N],changes,runs;
template<bool thermal>
void solve(int base,int last,int radius){
 int* a=cur.a;
 for(int i=base;i<=last;i++){
  for(int j=max(base,i-radius);j<=i;j++)dp[i][j]=braid::NEG;
 }
 dp[base][base]=0;
 int fin=-1;
 for(int i=base;i<=last;i++){
  int stop=min(last,i+radius);
  int l=max(base,i-radius+1);
  auto before=[&](int j,int &ptr){
   float opt=braid::NEG;
   ptr=i;
   for(int h=l;h<=i;h++)if(dp[i][h]>braid::NEG/2){
    braid::merge<thermal>(opt,ptr,dp[i][h]+arc[a[h]][a[j+1]],h);
   }
   return opt-arc[a[i]][a[i+1]];
  };
  int from=i;
  float now=before(i,from);
  if(i==last){fin=from;break;}
  dp[i+1][i+1]=now;trace[i+1][i+1]=i*N+from;
  int free=radius;
  for(int j=i+1;j<stop;j++){
   int v=a[j];
   free=min(free,R[v]-j);
   if(free==0)break;
   if(L[a[j+1]]>i+1)continue;
   int pred=i;
   float step=before(j,pred)-arc[a[j]][a[j+1]];
   int oa=O[j]-O[i],pa=P[j]-P[i];
   for(int k=j+1;k<=min(stop,j+free);k++){
    int b=a[k];
    if(k-j+i<L[b])break;
    bool blocked=false;
    for(int t:in[b])if(pos[t]>i&&pos[t]<=j){blocked=true;break;}
    if(blocked)break;
    ll dc=ll(O[k]-O[j])*pa-ll(P[k]-P[j])*oa;
    float val=step+arc[b][a[i+1]]-seam::beta*dc;
    braid::merge<thermal>(dp[k][j],trace[k][j],val,i*N+pred);
   }
  }
 }
 int i=last,j=fin;
 Route tmp=cur;
 int count=0,span=0;
 while(i>base){
  int z=trace[i][j],u=z/N;
  if(i!=j){
   rotate(tmp.a+u+1,tmp.a+j+1,tmp.a+i+1);
   count++;
   span+=i-u;
  }
  i=u;j=z%N;
 }
 runs++;
 if(!count)return;
 tmp.eval();
 if(tmp.c>max(B,cur.c))return;
 if(!thermal&&!better(tmp,cur))return;
 cur=tmp;reset();changes+=count;
 if(better(cur,best))best=cur;
}
void run(double until){
 reset();prepare();braid::setup();
 double last=cur.G,begin=elapsed(),next=0,off=0;
 int lastChanges=0,rounds=0;
 for(double now=begin;now<until;now=elapsed()){
  double t=(now-begin)/(until-begin);
  if(abs(cur.G-last)>.006*cur.G)prepare(),last=cur.G;
  if(rounds>=20){
   double want=n*.105*exp(-2.7*t),obs=(changes-lastChanges+.01)/rounds;
   off=clamp(.97*off+clamp(log(want/obs)*.10,-.10,.10),-1.1,.85);
   lastChanges=changes;rounds=0;
  }
  braid::temp=12.5*exp(-1.55*t+off);braid::inv=256/braid::temp;
  int r=rn(8),d=r<3?9:r<6?16:r==6?25:39;
  solve<true>(0,n,d);
  rounds++;
#ifdef LOCAL
  if(t>=next){
   cerr<<now<<" TILE f="<<best.F<<" cur="<<cur.F<<" count="<<changes<<" runs="<<runs<<" T="<<braid::temp<<'\n';
   next+=.2;
  }
#endif
 }
}
}
#ifndef TILE_LIB
int main(int argc,char**argv){
 limit=4.2;
 double tile=0.63;
#ifdef LOCAL
 if(argc>1)limit=atof(argv[1]);
 if(argc>2)tile=atof(argv[2]);
 if(argc>3)seed=atoi(argv[3]);
#endif
 init();start();bootstrap();
 if(n>=3){
  if(tile>0)tile::run(limit*tile);
  if(tile<.8)seam::run(limit*.80);
  cur=best;seam::reset();seam::prepare();
  for(int r:{25,50,80,105})if(elapsed()<limit*.87)tile::solve<false>(0,n,r);
  polish(limit);
 }
#ifdef LOCAL
 cerr<<"time="<<elapsed()<<" f="<<best.F<<" cost="<<best.c<<"/"<<B<<" polish="<<solver.trials<<'\n';
#endif
 for(int i=1;i<=n;i++)cout<<best.a[i]<<" \n"[i==n];
}
#endif
