// CF2291A: residual fragment reassembly. Independent prototype.
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <numeric>
#include <vector>
#include <bitset>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <chrono>
#include <cassert>
using namespace std;
using ll=long long;
using U=unsigned;
using Clock=chrono::steady_clock;
const auto t0=Clock::now();
double elapsed(){return chrono::duration<double>(Clock::now()-t0).count();}
constexpr int N=505,D=32;
constexpr float INF=1e20f;
double limit=4.57;
U seed=521288629;
U rnd(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
int rn(int n){return (uint64_t(rnd())*n)>>32;}
double rd(){return rnd()*(1./4294967296.);}

int n,m,l0,L[N],R[N],o[N],p[N],lout[N],ind[N],top[N];
ll B,fixedCost;
double q,g[N][N],risk[N][N];
bitset<N> after[N];
vector<int> out[N],in[N];
struct Route{
 int a[N]{};
 ll c;
 double G,Z,F;
 void eval(){
  ll h=0;c=fixedCost;G=q;Z=0;
  for(int i=1;i<=n;i++){
   int u=a[i-1],v=a[i];G+=g[u][v];Z+=risk[u][v];c+=h*p[v];h+=o[v];
  }
  F=100*G/max(1e-15,q+100*(n-1))*exp(-double(c)/B-0.002*Z);
 }
} cur,best;
bool better(const Route& a,const Route& b){
 if(a.c>B||b.c>B)return a.c<b.c;
 return a.F>b.F;
}
struct Reader{
 unsigned char buf[1<<16];
 int at=0,end=0;
 int next(){
  if(at==end){at=0;end=fread(buf,1,sizeof(buf),stdin);if(!end)return -1;}
  return buf[at++];
 }
 template<class T> Reader& operator>>(T &v){
  int c=next();while(c>=0&&c<=32)c=next();v=0;
  for(;c>=48&&c<=57;c=next())v=v*10+(c-48);
  if constexpr(is_floating_point_v<T>){
   if(c=='.'){
    double k=.1;for(c=next();c>=48&&c<=57;c=next(),k*=.1)v+=k*(c-48);
   }
  }
  return *this;
 }
} fast;
void init(){
 auto &cin=fast;
 cin>>n>>l0>>B;
 for(int i=1;i<=n;i++){
  double x;cin>>x>>o[i]>>p[i]>>lout[i];q+=x;
  fixedCost+=(ll)l0*p[i]+(ll)o[i]*lout[i];
 }
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)cin>>g[i][j];
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)cin>>risk[i][j];
 cin>>m;
 for(int i=0;i<m;i++){int a,b;cin>>a>>b;out[a].push_back(b);in[b].push_back(a);ind[b]++;}
 for(int i=1;i<=n;i++)cin>>L[i]>>R[i];
 int z=0;
 for(int i=1;i<=n;i++)if(!ind[i])top[z++]=i;
 for(int i=0;i<z;i++){
  int u=top[i];
  for(int v:out[u]){L[v]=max(L[v],L[u]+1);if(!--ind[v])top[z++]=v;}
 }
 for(int i=n-1;i>=0;i--){
  int u=top[i];
  for(int v:out[u]){R[u]=min(R[u],R[v]-1);after[u].set(v);after[u]|=after[v];}
 }
}
// Earliest deadline Hall barrier with topologically tightened intervals.
void start(){
 int cnt[N]={};double h[N];
 for(int u=1;u<=n;u++)cnt[R[u]]++,h[u]=1.*o[u]/p[u];
 for(int i=0;i<10;i++)for(int j=n-1;j>=0;j--){
  int u=top[j];
  for(int v:out[u])if(h[v]<h[u])h[v]=h[u]=(h[v]*p[v]+h[u]*p[u])/(p[u]+p[v]);
 }
 for(int u=1;u<=n;u++){ind[u]=in[u].size();h[u]=.87*h[u]+.13*o[u]/p[u];}
 for(int k=1;k<=n;k++){
  int d=k,s=0,at=0;
  while((s+=cnt[d])<d-k+1)d++;
  for(int u=1;u<=n;u++)if(!ind[u]&&L[u]<=k&&R[u]<=d&&(!at||h[u]<h[at]))at=u;
  assert(at);
  cur.a[k]=at;ind[at]=-1;cnt[R[at]]--;
  for(int v:out[at])ind[v]--;
 }
 cur.eval();best=cur;
}
// Cost-oriented block coordinate descent to refine the starting schedule.
void sweep(int len,double w){
 auto *a=cur.a;
 for(int it=1;it+len-1<=n;it++){
  int i=it,j=i+len-1,l=1,r=n;
  ll O=0,P=0;
  for(int k=i;k<=j;k++){
   int u=a[k];O+=o[u];P+=p[u];l=max(l,L[u]-(k-i));r=min(r,R[u]+(j-k));
  }
  int target=i;double opt=0;
  auto arc=[&](int u,int v){return w*(g[u][v]-.002*cur.G*risk[u][v]);};
  double add=arc(a[i-1],a[j+1])-arc(a[i-1],a[i])-arc(a[j],a[j+1]);
  ll dx=0;
  for(int x=i-1;x>=l;x--){
   int u=a[x];
   if(x+len>R[u])break;
   bool ok=1;for(int k=i;k<=j;k++)if(after[u][a[k]]){ok=0;break;}
   if(!ok)break;
   dx+=o[u]*P-p[u]*O;
   double f=dx+add-arc(a[x-1],u)+arc(a[x-1],a[i])+arc(a[j],u);
   if(f>opt)opt=f,target=x;
  }
  dx=0;
  for(int x=j+1;x<=r;x++){
   int u=a[x];
   if(x-len<L[u])break;
   bool ok=1;for(int k=i;k<=j;k++)if(after[a[k]][u]){ok=0;break;}
   if(!ok)break;
   dx+=p[u]*O-o[u]*P;
   double f=dx+add-arc(u,a[x+1])+arc(u,a[i])+arc(a[j],a[x+1]);
   if(f>opt)opt=f,target=x-len+1;
  }
  if(target<i)rotate(a+target,a+i,a+j+1);
  if(target>i)rotate(a+i,a+j+1,a+target+len);
 }
 cur.eval();if(better(cur,best))best=cur;
}

struct Rebuild{
 struct Frag {int h,t,start,size,L,R,O,P; U need;};
 Frag f[D];
 int K,W,left,dir,owner[N],aa[N],ends[D],perm[D],res[D];
 U atpos[N],expired[N],adj[D],against[D],full;
 float d[D][D],pen[D][D],bound;
 int count,stamp;
 int ord[D][D],deg[D];
 struct Cache{U s,x;int ver;float b;} cache[8192];
 long long nodes=0,trials=0,changed=0,done=0;
 float extra(int j,U s)const{
  float a=0;for(U t=against[j]&s;t;t&=t-1)a+=pen[j][__builtin_ctz(t)];
  return a;
 }
 // Static dual: push mass toward the columns contested by multiple rows.
 void pricing(){
  for(int i=0;i<=K;i++){
   float u=INF;
   for(int j=0;j<=K;j++)u=min(u,d[i][j]);
   for(int j=0;j<=K;j++)d[i][j]-=u;
  }
  for(int j=0;j<=K;j++){
   float u=INF;
   for(int i=0;i<=K;i++)u=min(u,d[i][j]);
   for(int i=0;i<=K;i++)d[i][j]-=u;
  }
  for(int pass=0;pass<2;pass++){
   float ask[D]={};
   for(int i=0;i<=K;i++){
    float a=INF,b=INF;int x=-1;
    for(int j=0;j<=K;j++){
     float v=d[i][j];if(v<a)b=a,a=v,x=j;else if(v<b)b=v;
    }
    if(x>=0)ask[x]=max(ask[x],min(50.f,(b-a)*.6f));
   }
   for(int i=0;i<=K;i++){
    float a=INF;
    for(int j=0;j<=K;j++)a=min(a,d[i][j]+=ask[j]);
    for(int j=0;j<=K;j++)d[i][j]-=a;
   }
   for(int j=0;j<=K;j++){
    float u=INF;
    for(int i=0;i<=K;i++)u=min(u,d[i][j]);
    for(int i=0;i<=K;i++)d[i][j]-=u;
   }
  }
 }
 void dfs(int u,U rem,int t,int depth,float val){
  if(!--count)return;
  if(!rem){
   val+=d[u][K];
   if(val<bound){bound=val;memcpy(res,perm,K*sizeof(int));}
   return;
  }
  if(depth>2){
   auto &c=cache[((rem*362438021U)^(u*2032243U))>>19];
   if(c.ver==stamp&&c.s==rem&&c.x==U(u)&&c.b<=val)return;
   c={rem,(U)u,stamp,val};
  }
  U choices=adj[u]&rem&atpos[t];
  if(!choices)return;
  for(int h=0;h<deg[u];h++){
   int j=ord[u][h];
   if(!(choices>>j&1))continue;
   float nv=val+d[u][j];
   if(nv>=bound)return;
   U nxt=rem^(1u<<j);
   int t2=t+f[j].size;
   if(!(nxt&(expired[t2]|f[j].need))){
    nv+=extra(j,nxt);
    if(nv<bound){
     perm[depth]=j;
     dfs(j,nxt,t2,depth+1,nv);
     if(count==0)return;
    }
   }
   choices^=1u<<j;
   if(!choices)return;
  }
 }
 // The ends of the path are fixed, but the interior fragments vary in size.
 void setup(int a,int w,int k,bool rev,float noise){
  K=k;W=w;left=rev?a+w-1:a;dir=rev?-1:1;
  full=(1u<<K)-1;
  for(int i=0;i<w;i++)aa[i]=cur.a[left+dir*i];
  int cuts[N];
  for(int i=0;i<w-1;i++)cuts[i]=i+1;
  for(int j=0;j<K-1;j++)swap(cuts[j],cuts[j+rn(w-1-j)]);
  sort(cuts,cuts+K-1);cuts[K-1]=w;
  memset(owner,-1,sizeof(owner));
  for(int j=0,s=0;j<K;j++){
   Frag &b=f[j];
   b={aa[s],aa[cuts[j]-1],s,cuts[j]-s,0,w-(cuts[j]-s),0,0,0};
   for(int x=s;x<cuts[j];x++){
    int u=aa[x];owner[u]=j;
    b.L=max(b.L,(rev?left-R[u]:L[u]-left)-(x-s));
    b.R=min(b.R,(rev?left-L[u]:R[u]-left)-(x-s));
    b.O+=rev?p[u]:o[u];b.P+=rev?o[u]:p[u];
    for(int v:(rev?out[u]:in[u]))if(owner[v]>=0&&owner[v]<j)b.need|=(1u<<owner[v])|f[owner[v]].need;
   }
   s=cuts[j];
  }
  f[K].t=cur.a[left-dir];f[K].h=cur.a[left+dir*w];
  memset(atpos,0,(w+1)*sizeof(U));memset(expired,0,(w+1)*sizeof(U));
  for(int i=0;i<K;i++){
   atpos[f[i].L]|=1u<<i;expired[f[i].R+1]|=1u<<i;
  }
  for(int t=1;t<=w;t++){
   expired[t]|=expired[t-1];
   atpos[t]=(atpos[t]|atpos[t-1])&~expired[t];
  }
  double beta=max(cur.G,1.)/B;
  if(cur.c>B)beta*=80;
  for(int i=0;i<=K;i++){
   against[i]=0;
   for(int j=0;j<=K;j++){
    d[i][j]=INF;
    if(i==j)continue;
    if(i<K&&j<K){
     ll loss=(ll)f[i].O*f[j].P-(ll)f[j].O*f[i].P;
     if(loss>0 && !(f[j].need>>i&1)&& f[j].L+f[j].size<=f[i].R){
      pen[i][j]=loss*beta;against[i]|=1u<<j;
     }
     if(f[i].need>>j&1 || f[i].L+f[i].size>f[j].R || f[i].R+f[i].size<f[j].L)continue;
    }else if(i==K){
     if(f[j].need || f[j].L>0)continue;
    }else if(f[i].R+f[i].size<w)continue;
    int u=f[i].t,v=f[j].h;if(rev)swap(u,v);
    d[i][j]=-.0-g[u][v]+.002*cur.G*risk[u][v];
    if(j==(i+1)%(K+1)&&noise>0)d[i][j]+=noise*rd()*rd();
   }
  }
  pricing();
  bound=-1.e-4;
  for(int i=0;i<=K;i++){
   adj[i]=0;
   bound+=d[i][(i+1)%(K+1)];
   if(i<K)bound+=extra(i,full<<(i+1));
  }
  for(int i=0;i<=K;i++){
   int z=0;
   for(int j=0;j<K;j++)if(d[i][j]<bound){
    int x=z++;
    while(x&&d[i][ord[i][x-1]]>d[i][j])ord[i][x]=ord[i][x-1],x--;
    ord[i][x]=j;adj[i]|=1u<<j;
   }
   deg[i]=z;
  }
 }
 void run(int a,int w,int k,bool rev,float noise,int cap){
  setup(a,w,k,rev,noise);
  trials++;stamp++;count=cap;res[0]=-1;
  dfs(K,full,0,0,0);
  done+=count>0;
  nodes+=cap-count;
  if(res[0]<0)return;
  Route tmp=cur;
  for(int h=0,idx=left;h<K;h++){
   auto &b=f[res[h]];
   for(int j=0;j<b.size;j++,idx+=dir)tmp.a[idx]=aa[b.start+j];
  }
  tmp.eval();
  if(tmp.c>max(B,cur.c))return;
  cur=tmp;
  changed++;
  if(better(cur,best))best=cur;
 }
} solver;

void bootstrap(){
 for(int r=0;r<3;r++)for(int k:{1,2,4,8})if(k<n)sweep(k,0);
 if(cur.c<=B)for(int r=0;r<4;r++)for(int k:{1,2,3})if(k<n)sweep(k,1.*B/max(cur.G,1.));
 cur=best;
}
void search(){
 bootstrap();
 if(n<3)return;
 double until=elapsed(),nextLog=0;
 int it=0;
 while(true){
  double now=elapsed(),t=now/limit;
  if(t>=1)break;
  if(now>=until){cur=best;until=now+limit*.09;}
#ifdef LOCAL
  if(now>=nextLog){
   cerr<<fixed<<setprecision(5)<<now<<"s f="<<best.F<<" ("<<cur.F<<") C="<<(double)best.c/B<<" G="<<best.G-q<<" R="<<best.Z<<" trials="<<solver.trials<<" complete="<<solver.done<<" accepted="<<solver.changed<<" nodes="<<solver.nodes<<'\n';
   nextLog+=limit*.1;
  }
#endif
  for(int rep=0;rep<12;rep++){
   it++;
   int k=min(n,10+rn(11));
   int w=min(n,k+int(pow(rd(),2.2)*min(n,110)));
   int a=1+rn(n-w+1);
   float noise=(rd()<.48 && t<.95 && cur.c<=B)?(20+45*rd())*(1.-.65*t):0;
   solver.run(a,w,k,rn(2),noise,1600);
  }
 }
}
#ifndef FRAG_LIB
int main(int argc,char**argv){
#ifdef LOCAL
 if(argc>1)limit=atof(argv[1]);
 if(argc>2)seed=atoi(argv[2]);
#endif
 init();start();search();
#ifdef LOCAL
 cerr<<"time="<<elapsed()<<" score="<<best.F<<" cost="<<best.c<<"/"<<B<<'\n';
#endif
 for(int i=1;i<=n;i++)cout<<best.a[i]<<" \n"[i==n];
}
#endif
