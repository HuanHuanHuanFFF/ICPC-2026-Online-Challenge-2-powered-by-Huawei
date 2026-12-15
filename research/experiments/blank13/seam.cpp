// CF2291A - heat bath on path seams: simultaneously rotate both sides.
#define BRAID_LIB
#include "braid.cpp"
namespace seam {
using braid::arc;
int pos[N],idx[N],O[N],P[N];
float beta,temperature,die[32768];
int raw[N];
struct Choice{int p,mid,x;float z;};
Choice lefts[N],rights[N];
int improve,up,moves,twins;
long long pairs;
void reset(){
 for(int i=1;i<=n;i++){
  int v=cur.a[i];
  pos[v]=i;O[i]=O[i-1]+o[v];P[i]=P[i-1]+p[v];
 }
}
void prepare(){
 braid::prepare();
 beta=braid::beta*(cur.c>B?80:1);
}
inline float heat(){return temperature*die[rnd()>>17];}
// L U | V R  ->  U L | R V.  X(l,u)+w(a,c+1)+Y(v,r) is the
// complete edge/cost change up to deleting the centre edge w(i,i+1).
template<bool back>
int gather(int i,int radius,int cap,Choice *opts){
 constexpr int step=back?-1:1;
 auto*a=cur.a;
 auto at=[&](int d){return back?i+1-d:i+d;};
 auto w=[&](int s,int t){return back?arc[a[at(t)]][a[at(s)]]:arc[a[at(s)]][a[at(t)]];};
 int count=1;
 int bound=min(radius,back?i:n-i);
 opts[0]={0,0,a[at(1)],heat()};
 int shift=bound,outer=0;
 for(int u=1;u<bound&&u<=cap;u++){
  int x=at(u),v=a[x];
  shift=min(shift,back?x-L[v]:R[v]-x);
  if(!shift)break;
  int to=min(bound,u+shift),take=0;
  int split=back?x-1:x;
  int o0=abs(O[split]-O[i]),p0=abs(P[split]-P[i]);
  float best=-1.e28;
  for(int k=u+1;k<=to;k++){
   int y=at(k),v2=a[y];
   if(back?y+u>R[v2]:y-u<L[v2])break;
   if(k>outer){
    int z=0;
    if constexpr(back){
     for(int j:out[v2])if(pos[j]<=i)z=max(z,k-i-1+pos[j]);
    }else{
     for(int j:in[v2])if(pos[j]>i)z=max(z,k+i-pos[j]);
    }
    raw[k]=k-z;outer=k;
   }
   if(raw[k]<=u)break;
   int end=back?y-1:y;
   ll dc=(ll)o0*abs(P[end]-P[split])-(ll)p0*abs(O[end]-O[split]);
   if constexpr(!back)dc=-dc;
   float z=w(k,1)+w(u,k+1)-w(k,k+1)-beta*dc+heat();
   if(z>best)best=z,take=k;
  }
  if(take)opts[count++]={take,u,a[at(u+1)],best-w(u,u+1)};
 }
 return count;
}
void step(){
 int i=1+rn(n-1);
 if(R[cur.a[i+1]]==i+1&&L[cur.a[i]]==i)return;
 int v=rn(20),radius=v<5?5:v<11?11:v<16?22:v<19?40:85;
 int cap=v>=16&&rn(2)?5:radius;
 int lc=gather<true>(i,radius,cap,lefts),rc=gather<false>(i,radius,cap,rights);
 if(lc+rc==2)return;
 int l=0,r=0;float win=-1e28;
 for(int x=0;x<lc;x++){
  auto &f=lefts[x];float t=f.z;
  for(int y=0;y<rc;y++){
#ifdef ONE_SIDE
   if(x&&y)break;
#endif
   auto &g=rights[y];
   float v=t+g.z+arc[f.x][g.x];
   if(v>win)win=v,l=x,r=y;
  }
 }
 pairs+=lc*rc;
 if(!l&&!r)return;
 auto a=lefts[l],b=rights[r];
 int first=i-a.p+1,last=i+b.p;
 auto*arr=cur.a;
 if(l)rotate(arr+first,arr+i-a.mid+1,arr+i+1);
 if(r)rotate(arr+i+1,arr+i+b.mid+1,arr+last+1);
 ll dc=0;
 double dg=0,dz=0;
 for(int j=first;j<=last+1;j++){
  if(j<=last){
   int v=arr[j];pos[v]=j;
   dc+=(ll)O[j-1]*p[v];O[j]=O[j-1]+o[v];P[j]=P[j-1]+p[v];
  }
  dg+=g[arr[j-1]][arr[j]];dz+=risk[arr[j-1]][arr[j]];
 }
 auto undo=[&](){
  if(l)rotate(arr+first,arr+first+a.mid,arr+i+1);
  if(r)rotate(arr+i+1,arr+last-b.mid+1,arr+last+1);
 };
 auto orig=[&](int j){
  if(j<first||j>last)return arr[j];
  if(j<=i)return arr[j<=i-a.mid?j+a.mid:j+a.mid-a.p];
  return arr[j<=i+b.mid?j+b.p-b.mid:j-b.mid];
 };
 ll pref=O[first-1];int prev=arr[first-1];
 for(int j=first;j<=last+1;j++){
  int v=orig(j);
  if(j<=last)dc-=pref*p[v],pref+=o[v];
  dg-=g[prev][v];dz-=risk[prev][v];prev=v;
 }
 if(cur.c+dc>max(cur.c,B)){undo();reset();return;}
 cur.G+=dg;cur.Z+=dz;cur.c+=dc;
 cur.F=100*cur.G/max(1e-15,q+100*(n-1))*exp(-double(cur.c)/B-.002*cur.Z);
 if(better(cur,best)){best=cur;improve++;}
 moves++;twins+=(l&&r);
}
void run(double until){
 reset();prepare();
 for(int i=0;i<32768;i++)die[i]=-log(-log((i+.5)/32768.));
 double t0=elapsed(),offset=0,next=0;
 int total=0,base=0;
 int sp=0;for(int x=1;x<=n;x++)sp+=R[x]-L[x];
 double last=cur.G,freedom=min(1.,double(sp)/n/n);
#ifdef CROSS
 int pins=0;
 for(int u=1;u<=n;u++)pins+=L[u]==R[u];
 int freq=pins>n/22?8:freedom<.13?56:freedom<.52?150:360;
 braid::setup();
 braid::radius=min(130,max(24,sp/n/2+4));
#endif
 for(double now=t0;now<until;now=elapsed()){
  double t=(now-t0)/(until-t0);
  if(abs(last-cur.G)>.009*max(1.,cur.G)){prepare();last=cur.G;}
  if(total-base>=4096){
   double f=(.28+.20*freedom)*exp(-3.8*t);
   double z=(moves+.1)/(total-base);
   offset=clamp(offset*.975+clamp(log(f/z)*.11,-.11,.11),-1.3,1.);
   up+=moves;moves=0;base=total;
  }
  temperature=12.5*exp(-1.9*t+offset);
  if(cur.c>B)temperature*=1.5;
#ifdef LOCAL
  if(t>=next){
   cerr<<fixed<<setprecision(4)<<now<<" f="<<best.F<<" cur="<<cur.F<<" T="<<temperature<<" off="<<offset<<" tries="<<total<<" moves="<<up+moves<<" both="<<twins<<" pairs="<<pairs<<" improvements="<<improve<<'\n';
   next+=.1;
  }
#endif
  for(int q=0;q<256;q++)step();
#ifdef CROSS
  int cycles=256/freq+(rn(freq)<256%freq);
  if(cycles){
   braid::temp=temperature*.92f;braid::inv=256/braid::temp;
   int old=braid::repaired;
   for(int z=0;z<cycles;z++)braid::shuffle();
   if(braid::repaired!=old)reset();
  }
#endif
  total+=256;
 }
}
}
#ifndef SEAM_LIB
int main(int argc,char**argv){
 limit=4.2;
#ifdef LOCAL
 if(argc>1)limit=atof(argv[1]);
 if(argc>2)seed=atoi(argv[2]);
#endif
 init();start();bootstrap();
 if(n>=3){
  seam::run(limit*.81);
  polish(limit);
 }
#ifdef LOCAL
 cerr<<"time="<<elapsed()<<" f="<<best.F<<" cost="<<best.c<<"/"<<B<<" polish="<<solver.trials<<'\n';
#endif
 for(int i=1;i<=n;i++)cout<<best.a[i]<<" \n"[i==n];
}
#endif
