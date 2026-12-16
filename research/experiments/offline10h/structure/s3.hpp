// Multilayer Hall credit. Only include viable real seams. No reference information.
namespace Port {
int mode,pa[N],pb[N],counts;
double delta,oldScale;
namespace Threshold {
struct Graph {
 int n,na[N],nb[N],l[N],r[N],lev[N],q[N],pa[N],pb[N];
 short a[N][N],b[N][N];
 void init(int m){
  n=m;
  for(int i=0;i<=n;i++)l[i]=r[i]=na[i]=nb[i]=pa[i]=pb[i]=0;
 }
 void arc(int i,int j){a[i][na[i]++]=j;b[j][nb[j]++]=i;}
 int bfs(){
  int len=0;
  fill(lev,lev+n+1,N);
  for(int i=1;i<=n;i++)if(!l[i])q[len++]=i,lev[i]=0;
  for(int f=0;f<len;f++){
   int i=q[f];
   if(lev[i]>=lev[0])continue;
   for(int k=0;k<na[i];k++){
    int x=r[a[i][k]];
    if(lev[x]==N){lev[x]=lev[i]+1;if(x)q[len++]=x;}
   }
  }
  return lev[0];
 }
 bool assign(int i) {
  for(int k=0;k<na[i];k++){
   int j=a[i][k],x=r[j];
   if(lev[x]==lev[i]+1 && (!x||assign(x))){l[i]=j;r[j]=i;return true;}
  }
  lev[i]=N;return false;
 }
 int extend() {
  while(bfs()<N)for(int i=1;i<=n;i++)if(!l[i])assign(i);
  int d=0;
  for(int i=1;i<=n;i++)if(!l[i])d++;
  return d;
 }
 void pay(){
  // At final BFS lev is finite on the minimum row witness A.
  // Its neighborhood consists of matched columns with mates in A.
  bool known[N]={};int len=0;
  for(int j=1;j<=n;j++)if(!r[j])q[len++]=j,known[j]=1;
  for(int f=0;f<len;f++){
   int j=q[f];
   for(int k=0;k<nb[j];k++){
    int x=l[b[j][k]];
    if(!known[x])known[x]=true,q[len++]=x;
   }
  }
  for(int i=1;i<=n;i++){
   pa[i]+=(lev[i]<N)-known[l[i]];
   pb[i]+=known[i]-(lev[r[i]]<N);
  }
 }
} g;
}
int active[25],maxdef;
void overlay(){
 oldScale=edgeScale;
 if(!mode)return;
 auto& m=Threshold::g;
 m.init(n);
 int total=0;
 double step=edgeScale*.1;
 for(int u=0;u<24;u++){
  int high=int(ceil(-(u+.5)*step)),lo=u?int(ceil(-(u-.5)*step)):1<<28;
  for(int i=1;i<=n;i++) for(int k=0;k<topK[i];k++){
   int j=nbr[i][k],v=W[i][j];
   if(v>=high&&v<lo)m.arc(i,j);
  }
  int d=m.extend();
  active[u]=d;maxdef=max(maxdef,d);total+=d;
  if(!d)break;
  m.pay();
 }
 delta=step*total;
 double amount=mode==2?.55:mode==3?-.55:mode==4?0.:1.;
 for(int i=1;i<=n;i++){
  pa[i]=lround(.5*step*amount*m.pa[i]);
  pb[i]=lround(.5*step*amount*m.pb[i]);
  counts+=!!pa[i]+!!pb[i];
 }
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)W[i][j]+=pa[i]+pb[j];
}
}
