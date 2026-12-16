// Independent CF2291A solver, C++23. Single-threaded, no external files.
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using i64=long long;
using u32=unsigned; using u64=unsigned long long;
constexpr int M=505;
static clock_t t0;
inline double elapsed(){return double(clock()-t0)/CLOCKS_PER_SEC;}
double LIMIT=4.43;
struct Fast{
 static constexpr int L=65536;
 char b[L];int z=0,i=0;
 inline int c(){if(i>=z){z=fread(b,1,L,stdin);i=0;if(!z)return 0;}return b[i++];}
 i64 get(int fp=0){int t=c();while(t&&t<=32)t=c();i64 x=0;while(t>='0'&&t<='9'){x=x*10+t-'0';t=c();}
 if(fp){int f=0;if(t=='.'){t=c();while(t>='0'&&t<='9'){x=x*10+t-'0';t=c();f++;}}while(f++<3)x*=10;} return x;}
} in;
static u64 randstate=1123581321345589ULL;
inline u32 rnd(){u64 x=randstate;x^=x<<7;x^=x>>9;randstate=x;return u32(x);}
inline int rn(int n){return u64(rnd())*n>>32;}
inline double ru(){return (rnd()+0.5)*2.3283064365386963e-10;}
int n,m,L0,lo[M],hi[M],o[M],p[M],S[M][M],R[M][M],Q;
i64 B,C0;
vector<int> to[M],fr[M],topo;
bitset<M> reach[M];
float A[M][M],gate[65536];
int tieOut[M][M],tieIn[M][M],outN[M],inN[M];double scaleG,cc;
void readInput(){
 n=in.get();L0=in.get();B=in.get();
 for(int i=1;i<=n;i++){Q+=in.get(1);o[i]=in.get();p[i]=in.get();int q=in.get();C0+=i64(L0)*p[i]+i64(q)*o[i];}
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)S[i][j]=in.get(1);
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)R[i][j]=in.get(1);
 m=in.get();int degree[M]={};
 for(int e=0;e<m;e++){int a=in.get(),b=in.get();to[a].push_back(b);fr[b].push_back(a);degree[b]++;}
 for(int i=1;i<=n;i++){lo[i]=in.get();hi[i]=in.get();if(!degree[i])topo.push_back(i);}
 for(int k=0;k<n;k++){int x=topo[k];for(int y:to[x]){lo[y]=max(lo[y],lo[x]+1);if(!--degree[y])topo.push_back(y);}}
 for(int k=n-1;k>=0;k--){int x=topo[k];for(int y:to[x]){hi[x]=min(hi[x],hi[y]-1);reach[x]|=reach[y];reach[x].set(y);}}
}
void buildA(double b,bool init){
 scaleG=b;cc=scaleG/B;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)A[i][j]=S[i][j]*.001-scaleG*R[i][j]*.000002;
 if(!init)return;
 for(int i=0;i<65536;i++)gate[i]=-log((i+.5)/65536.0);
 for(int i=1;i<=n;i++){
  for(int j=1;j<=n;j++)if(j!=i&&lo[i]<hi[j]&&hi[i]+1>=lo[j]&&!reach[j][i]){
   if(reach[i][j]){bool bad=false;for(int u:to[i])if(reach[u][j]){bad=true;break;} if(bad)continue;}
   tieOut[i][outN[i]++]=j;tieIn[j][inN[j]++]=i;
  }
 }
 for(int i=1;i<=n;i++){
  sort(tieOut[i],tieOut[i]+outN[i],[i](int u,int v){return A[i][u]>A[i][v];});
  sort(tieIn[i],tieIn[i]+inN[i],[i](int u,int v){return A[u][i]>A[v][i];});
 }
}
struct State{
 int a[M],pos[M],so[M],sp[M],T,E;i64 C;
 void recalc(){
  a[0]=a[n+1]=so[0]=sp[0]=E=0;C=C0;T=Q;
  for(int i=1;i<=n;i++){int x=a[i],u=a[i-1];pos[x]=i;C+=i64(so[i-1])*p[x];so[i]=so[i-1]+o[x];sp[i]=sp[i-1]+p[x];T+=S[u][x];E+=R[u][x];}
 }
 inline double score()const{return (T>0?log(double(T)):-10.)-C/double(B)-.000002*E;}
 bool valid()const{
  bool seen[M]={};for(int i=1;i<=n;i++){int x=a[i];if(x<1||x>n||seen[x]||pos[x]!=i||i<lo[x]||i>hi[x])return false;seen[x]=true;for(int y:to[x])if(pos[y]<=i)return false;}return true;
 }
 inline i64 rotDC(int a1,int b,int c)const{return i64(so[c-1]-so[b-1])*(sp[b-1]-sp[a1-1])-i64(sp[c-1]-sp[b-1])*(so[b-1]-so[a1-1]);}
 inline bool rotOK(int l,int b,int h)const{
  for(int i=l;i<b;i++)if(i+h-b>hi[a[i]])return false;
  for(int i=b;i<h;i++)if(i-b+l<lo[a[i]])return false;
  if(b-l<h-b){for(int i=l;i<b;i++)for(int y:to[a[i]])if(pos[y]>=b&&pos[y]<h)return false;}
  else{for(int i=b;i<h;i++)for(int x:fr[a[i]])if(pos[x]>=l&&pos[x]<b)return false;}
  return true;
 }
 inline bool swapOK(int l,int b,int c,int d)const{
  for(int i=l;i<b;i++)if(i+d-b>hi[a[i]])return false;
  for(int i=c;i<d;i++)if(i-c+l<lo[a[i]])return false;
  int shift=d-c-(b-l);
  if(shift>0){for(int i=b;i<c;i++)if(i+shift>hi[a[i]])return false;}else if(shift<0){for(int i=b;i<c;i++)if(i+shift<lo[a[i]])return false;}
  for(int i=l;i<b;i++)for(int y:to[a[i]])if(pos[y]>=b&&pos[y]<d)return false;
  for(int i=c;i<d;i++)for(int x:fr[a[i]])if(pos[x]>=l&&pos[x]<c)return false;
  return true;
 }
 inline void fix(int l,int d){for(int i=l;i<d;i++){int x=a[i];pos[x]=i;so[i]=so[i-1]+o[x];sp[i]=sp[i-1]+p[x];}}
 inline void applyRot(int l,int b,int h,i64 dc,int dt,int de){
  rotate(a+l,a+b,a+h);fix(l,h);C+=dc;T+=dt;E+=de;
 }
 inline void applySwap(int l,int b,int c,int d,i64 dc,int dt,int de){
  int tmp[M];int j=l;for(int i=c;i<d;i++)tmp[j++]=a[i];for(int i=b;i<c;i++)tmp[j++]=a[i];for(int i=l;i<b;i++)tmp[j++]=a[i];
  memcpy(a+l,tmp+l,(d-l)*sizeof(int));fix(l,d);C+=dc;T+=dt;E+=de;
 }
} st,ans,low;
double best=-1e100;
i64 minC=LLONG_MAX;long long attempts,accepts,imps;
inline void save(){
 if(st.C<minC){minC=st.C;low=st;}
 if(st.C<=B){double sc=st.score();if(sc>best){best=sc;ans=st;imps++;}}
#ifdef VERIFY
 State x=st;x.recalc();assert(x.C==st.C&&x.T==st.T&&x.E==st.E&&st.valid());
#endif
}
void construct(int pass){
 int rem[M]={},num[M]={};bool used[M]={};double v[M];
 for(int i=1;i<=n;i++){rem[i]=fr[i].size();num[hi[i]]++;v[i]=5.*p[i]/(o[i]+5.*p[i]);}
 if(pass)for(int i=n-1;i>=0;i--){int x=topo[i];double u=v[x];for(int y:to[x])u=max(u,v[y]);v[x]+=(u-v[x])*(pass==1?.42:.59);}
 double f=pass<2?0:pass==2?.0008:pass==3?.0025:.006;
 for(int k=1;k<=n;k++){
  int cap=k,cnt=0;for(;cap<=n;cap++)if((cnt+=num[cap])==cap-k+1)break;
  int x=0;double high=-1e50;
  for(int y=1;y<=n;y++)if(!used[y]&&!rem[y]&&lo[y]<=k&&hi[y]<=cap){
   double h=v[y]+f*A[st.a[k-1]][y];if(h>high){x=y;high=h;}
  }
  assert(x);used[x]=true;st.a[k]=x;num[hi[x]]--;for(int y:to[x])rem[y]--;
 }
 st.recalc();save();
}
inline int dRot(const int a[],const int W[][M],int l,int b,int h){
 int u=a[l-1],x=a[l],z=a[b-1],y=a[b],w=a[h-1],v=a[h];
 return W[u][y]+W[w][x]+W[z][v]-W[u][x]-W[z][y]-W[w][v];
}
inline int dSwap(const int a[],const int W[][M],int l,int b,int c,int d){
 int u=a[l-1],x=a[l],z=a[b-1],y=a[c],w=a[d-1],v=a[d],s=a[b],t=a[c-1];
 return W[u][y]+W[w][s]+W[t][x]+W[z][v]-W[u][x]-W[z][s]-W[t][y]-W[w][v];
}
inline double dEval(i64 dc,int dt,int de,double penalty){
 return scaleG*(log1p(dt/double(max(1,st.T)))-.000002*de)-dc*cc*penalty;
}
void costPolish(){
 for(int pass=0;pass<4;pass++){
  bool change=false;
  for(int x=1;x<=n;x++){
   int i=st.pos[x],bl=0,bb=0,bh=0; i64 bestDC=0;
   int ma=hi[x],mi=lo[x];for(int y:to[x])ma=min(ma,st.pos[y]-1);for(int y:fr[x])mi=max(mi,st.pos[y]+1);
   for(int h=i+1;h<=ma;h++){if(lo[st.a[h]]==h)break;i64 dc=st.rotDC(i,i+1,h+1);if(dc<bestDC){bestDC=dc;bl=i;bb=i+1;bh=h+1;}}
   for(int l=i-1;l>=mi;l--){if(hi[st.a[l]]==l)break;i64 dc=st.rotDC(l,i,i+1);if(dc<bestDC){bestDC=dc;bl=l;bb=i;bh=i+1;}}
   if(bestDC<0){change=true;st.applyRot(bl,bb,bh,bestDC,dRot(st.a,S,bl,bb,bh),dRot(st.a,R,bl,bb,bh));save();}
  }
  if(!change)break;
 }
}
int radius,ranks;
double temp,penalty;
bool rescue;
inline bool admissible(i64 dc,int dt,int de,double slack){
 if(!rescue&&st.C+dc>B)return false;
 if(rescue)return dc*cc<=slack;
 if(st.T==0)return dt>0||(dt==0&&dc*cc*penalty+.000002*scaleG*de<=slack);
 if(dt<=-st.T)return false;
 double rest=dc*cc*penalty+.000002*scaleG*de-slack;
 if(dt*(scaleG/st.T)<rest-1e-8)return false;
 return scaleG*log1p(dt/double(st.T))>=rest;
}
inline void tryRot(int l,int b,int h){
 int *a=st.a;
 i64 dc=st.rotDC(l,b,h);
 int dt=dRot(a,S,l,b,h),de=dRot(a,R,l,b,h);
 if(!admissible(dc,dt,de,temp*gate[rnd()&65535]))return;
 if(!st.rotOK(l,b,h))return;
 st.applyRot(l,b,h,dc,dt,de);accepts++;save();
}
inline void trySwap(int l,int b,int c,int d){
 int *a=st.a;
 i64 dc=st.rotDC(l,b,d)+st.rotDC(b,c,d);
 int dt=dSwap(a,S,l,b,c,d),de=dSwap(a,R,l,b,c,d);
 if(!admissible(dc,dt,de,temp*gate[rnd()&65535]))return;
 if(!st.swapOK(l,b,c,d))return;
 st.applySwap(l,b,c,d,dc,dt,de);accepts++;save();
}
inline int length(u32 z){return (z&7)<4?1:(z&7)<6?2:3+rn((z&7)==6?4:18);}
inline void step(){
 unsigned z=rnd();
 int i=1+rn(n),j;
 if((z&15)<7){
  if(z&16){int x=st.a[i-1];int d=min(outN[x],ranks);if(!d)return;j=st.pos[tieOut[x][rn(d)]];}
  else{int y=st.a[i];int d=min(inN[y],ranks);if(!d)return;j=st.pos[tieIn[y][rn(d)]]+1;}
  if(j==i)return;
  if(j<i){swap(i,j);if(j==i)return;}
 }else{
  int lim=(z&16)?radius:((z&32)?9:3);
  j=i+1+rn(min(n+1-i,lim));
 }
 if(j>n+1||j<=i)return;
 // cut i and j are two existing arcs. Use a third cut outside their interval, or exchange two blocks.
 int type=(z>>6)&7;
 if(type<3&&j<=n&&j-i>=2){
  int b=i+min(j-i-1,length(z>>10)),d=j+min(n+1-j,(type<2?b-i:length(z>>13)));
  trySwap(i,b,j,d);
 }else if((type==3||type==4)&&j-i>=2){
  int len=min(j-i-1,length(z>>10));
  tryRot(i,(z&512)?j-len:i+len,j);
 }else{
  bool right=j<=n&&(i==1||(z&512));
  if(right){int h=j+min(n+1-j,length(z>>10));tryRot(i,j,h);}
  else if(i>1){int l=i-min(i-1,length(z>>10));tryRot(l,i,j);}
 }
}
void anneal(double until,bool repair){
 rescue=repair;double start=elapsed();int batch=4096;penalty=1;
 for(;;){
  double now=elapsed();if(now>=until||now>=LIMIT)break;
  double f=(now-start)/(until-start);
  radius=min(n,8+(int)(n*(1.0-f)));
  ranks=5+int(28*(1.-f));temp=(repair?8.:16.)*exp(-4.5*f);
  for(int i=0;i<batch;i++){
   step();if(repair&&best>-1e99)return;
  }
  attempts+=batch;
 }
}

// Conditional resampling of a contiguous chain at all feasible insertion / exchange locations.
float gumbel[65536+M*2],edge[M],AT[M][M],prefO[M],prefP[M];
int rightRoom[M],leftRoom[M],nearSucc[M],nearPred[M],leftShift[M],rightShift[M];
double adjustC;
long long evaluated, proposals, success[4], picked[4];
void fresh(){
 int *a=st.a;
 for(int i=1;i<=n+1;i++){
  edge[i]=A[a[i-1]][a[i]];
  prefO[i]=st.so[i-1];
  prefP[i]=st.sp[i-1];
  if(i<=n){
   int x=a[i];
   leftShift[i]=i-lo[x];rightShift[i]=hi[x]-i;
   int mn=n+1,mx=0;
   for(int y:to[x])mn=min(mn,st.pos[y]);
   for(int y:fr[x])mx=max(mx,st.pos[y]);
   nearSucc[i]=mn;nearPred[i]=mx;
  }
 }
}
void tune(){
 buildA(max(1.,st.T*.001),false);
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)AT[i][j]=A[j][i];
}
struct Choice{
 int l,b,h,d;
 double rank;
 void doIt(){
  if(d){
   int dt=dSwap(st.a,S,l,b,h,d),de=dSwap(st.a,R,l,b,h,d);
   st.applySwap(l,b,h,d,st.rotDC(l,b,d)+st.rotDC(b,h,d),dt,de);
  }else{
   int dt=dRot(st.a,S,l,b,h),de=dRot(st.a,R,l,b,h);
   st.applyRot(l,b,h,st.rotDC(l,b,h),dt,de);
  }
 }
};
inline int blockLen(){
 unsigned mode=rnd()&31;
 if(mode<10)return 1;
 if(mode<18)return 2;
 if(mode<23)return 3+rn(2);
 if(mode<28)return 5+rn(6);
 if(mode<31)return 11+rn(20);
 return 1+rn(n/2);
}
inline void drawBlock(){
 int k=blockLen(); if(k>=n)return;
 int i=1+rn(n-k+1),j=i+k;int *a=st.a;
 int maxR=n+1-j,maxL=i-1;
 for(int t=i;t<j;t++){
  maxL=min(maxL,leftShift[t]);maxR=min(maxR,rightShift[t]);
  if(!maxR&&!maxL)return;
 }
 int x=a[i],y=a[j-1],u=a[i-1],v=a[j];
 bool exch=(rnd()&3)==0;
 int kind=exch?1:0;picked[kind]++;
 float *g=gumbel+(rnd()&65535);
 Choice win={0,0,0,0,g[0]*temp};
 float pX=(prefP[j]-prefP[i])*adjustC, oX=(prefO[j]-prefO[i])*adjustC;
 if(!exch){
  // DAG extrema inside the block require excluding internal edges.
  if(k==1){maxR=min(maxR,nearSucc[i]-j);maxL=min(maxL,i-nearPred[i]-1);}
  else for(int t=i;t<j;t++){
   if(nearSucc[t]>=j)maxR=min(maxR,nearSucc[t]-j);
   else for(int w:to[a[t]])if(st.pos[w]>=j)maxR=min(maxR,st.pos[w]-j);
   if(nearPred[t]<i)maxL=min(maxL,i-nearPred[t]-1);
   else for(int w:fr[a[t]])if(st.pos[w]<i)maxL=min(maxL,i-st.pos[w]-1);
  }
  float fixed=A[u][v]-edge[i]-edge[j];
  float *ax=AT[x],*ay=A[y];
  int endR=j+maxR,endL=i-maxL;
  for(int h=j+1;h<=endR;h++){
   if(leftShift[h-1]<k)break;
   double v1=fixed+ax[a[h-1]]+ay[a[h]]-edge[h]+oX*(prefP[h]-prefP[j])-pX*(prefO[h]-prefO[j])+g[h]*temp;
   evaluated++;
   if(v1>win.rank&&st.C+st.rotDC(i,j,h)<=B)win={i,j,h,0,v1};
  }
  for(int l=i-1;l>=endL;l--){
   if(rightShift[l]<k)break;
   double v1=fixed+ax[a[l-1]]+ay[a[l]]-edge[l]-oX*(prefP[i]-prefP[l])+pX*(prefO[i]-prefO[l])+g[l]*temp;
   evaluated++;
   if(v1>win.rank&&st.C+st.rotDC(l,i,j)<=B)win={l,i,j,0,v1};
  }
 }else{
  float fixed=-edge[i]-edge[j];
  for(int t=i-maxL;t<=i+maxR;t++){
   int shift=t-i;
   if(abs(shift)<=k)continue;
   if(shift>0?leftShift[t]<shift:rightShift[t]<-shift)continue;
   int z=t+k;
   int l=min(i,t),b=l+k,h=max(i,t),d=h+k;
   i64 dc=st.rotDC(l,b,d)+st.rotDC(b,h,d);
   double v1=fixed+A[u][a[t]]+AT[v][a[z-1]]+AT[x][a[t-1]]+A[y][a[z]]-edge[t]-edge[z]-dc*adjustC+g[t]*temp;
   evaluated++;
   if(v1>win.rank&&st.C+dc<=B&&st.swapOK(l,b,h,d))win={l,b,h,d,v1};
  }
 }
 if(win.l){win.doIt();success[kind]++;save();fresh();}
}
void heatBath(double until){
 double t=elapsed();
 for(int i=0;i<65536+2*M;i++)gumbel[i]=-log(-log(ru()));
 tune();fresh();
 double first=14.,last=1.2;
#ifdef LOCAL
 if(auto a=getenv("FIRST"))first=atof(a);
 if(auto a=getenv("LAST"))last=atof(a);
#endif
 int rounds=0;
 while(true){
  double now=elapsed();if(now>=until)break;
  double f=(now-t)/(until-t);
  temp=first*pow(last/first,f);
  if(abs(st.T*.001-scaleG)>.03*max(scaleG,300.)&&rounds%8==0){tune();fresh();}
  adjustC=cc;
  for(int h=0;h<256;h++)drawBlock();
  rounds++;proposals+=256;
 }
}

float rowFee[M],colFee[M],price[M][M];
void dualFees(){
 double sr=0,sc=0;
 for(int i=1;i<=n;i++){
  double u=0,v=0;int r=min(4,outN[i]),c=min(4,inN[i]);
  if(r)for(int j=0;j<r;j++)u+=A[i][tieOut[i][j]]/r;
  if(c)for(int j=0;j<c;j++)v+=A[tieIn[i][j]][i]/c;
  rowFee[i]=u*.5;colFee[i]=v*.5;sr+=rowFee[i];sc+=colFee[i];
 }
 rowFee[0]=-sc/n;colFee[0]=-sr/n;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)price[i][j]=A[i][j]-rowFee[i]-colFee[j];
}
long long walks,acceptedWalks,hops,trials,closes,goodWalks;
int depth0=12;double roam=.46,defectWt=.84,startNoise=8.,endNoise=2.;
struct Hop {
 int h,u,v,*a,oldU,oldV,rad;
 Choice act,close;
 double toGain;
 int next;
 float *noise; int count;
 double weight,innerT;
 inline void cand(int l,int b,int r,int defect,int m1,int m2){
  // rotation cuts l,b,r; defect is new destination seam at position defect.
  if(a[m1-1]==oldU&&a[m2]==oldV)return;
  trials++;
  auto dc=st.rotDC(l,b,r);
  int x=a[m1],y=a[m2-1];
  int src=a[m1-1],dst=a[m2];
  double raw=A[u][x]+AT[v][y]+A[src][dst]-A[u][v]-A[src][x]-A[y][dst]-dc*cc;
  if(st.C+dc<=B&&raw>close.rank)close={l,b,r,0,raw};
  double q=raw-weight*price[src][dst]+noise[(++count)&1023]*innerT;
  if(q>act.rank){next=defect;act={l,b,r,0,q};}
 }
 void sweep(int hole,int lastU,int lastV,int cap,double heat,double w){
  h=hole;oldU=lastU;oldV=lastV;rad=cap;innerT=heat;weight=w;
  a=st.a;u=a[h-1];v=a[h];noise=gumbel+(rnd()&65535);count=0;
  act=close={0,0,0,0,-1e9};next=0;
  int low=max(1,h-cap),high=min(n+1,h+cap),reach=cap;
  // h is the first cut: [h,b) [b,r). Repair h->b, r->h; leave b->r.
  for(int b=h+1;b<high;b++){
   reach=min(reach,hi[a[b-1]]-(b-1));if(!reach)break;
   int top=min(high,b+reach);
   for(int r=b+1;r<=top;r++){
    int y=a[r-1];if(lo[y]>r-1-(b-h))break;
    bool cross=false;for(int t:fr[y])if(st.pos[t]>=h&&st.pos[t]<b){cross=true;break;}if(cross)break;
    cand(h,b,r,r,b,r);
   }
  }
  // h is the last cut: [l,b) [b,h). Repair h->l, b->h; leave l->b.
  reach=cap;
  for(int b=h-1;b>low;b--){
   reach=min(reach,b-lo[a[b]]);if(!reach)break;
   int bottom=max(low,b-reach);
   for(int l=b-1;l>=bottom;l--){
    int x=a[l];if(hi[x]<l+h-b)break;
    bool cross=false;for(int t:to[x])if(st.pos[t]>=b&&st.pos[t]<h){cross=true;break;}if(cross)break;
    cand(l,b,h,l,l,b);
   }
  }
  // h is the middle cut: [l,h) [h,r). Repair h->r, l->h; leave r->l.
  int top=high;
  for(int l=h-1;l>=low;l--){
   int x=a[l];top=min(top,h+hi[x]-l);
   for(int t:to[x])if(st.pos[t]>=h)top=min(top,st.pos[t]);
   if(top<=h)break;
   for(int r=h+1;r<=top;r++){
    if(lo[a[r-1]]>r-1-h+l){top=r-1;break;}
    cand(l,h,r,l+r-h,r,l);
   }
  }
 }
};
double warm=.35;
void repairWalk(double until){
 tune();dualFees();double start=elapsed();
 int oldCount=imps;
 State root,part;
 double rrA=4.0,rrB=.05;
#ifdef LOCAL
 if(auto a=getenv("ROAM"))roam=atof(a);
 if(auto a=getenv("WEIGHT"))defectWt=atof(a);
 if(auto a=getenv("NOISE"))startNoise=atof(a);
 if(auto a=getenv("ENDNOISE"))endNoise=atof(a);
 if(auto a=getenv("DEPTH"))depth0=atoi(a);
 if(auto a=getenv("RA"))rrA=atof(a);
 if(auto a=getenv("RB"))rrB=atof(a);
#endif
 while(true){
  double now=elapsed();if(now>=until)break;
  double f=(now-start)/(until-start);
  double heat=startNoise*pow(endNoise/startNoise,f);
  double outer=rrA*pow(rrB/rrA,f);
  for(int rep=0;rep<8;rep++){
   ++walks;
   if((walks&7)==0&&elapsed()>=until)break;
   root=st;
   int h=1+rn(n+1);
   for(int k=0;k<3;k++){int x=1+rn(n+1);if(price[st.a[x-1]][st.a[x]]<price[st.a[h-1]][st.a[h]])h=x;}
   int oldU=-1,oldV=-1;double base=st.score(),local=-1e100;
   double w=defectWt+(.5-ru())*.28;
   int depth=depth0;
   int cap=rn(100);cap=cap<10?16:cap<58?36:cap<89?72:cap<98?135:n;
   for(int t=0;t<depth;t++){
    if(cap>100&&elapsed()>=until)break; Hop z;
    z.sweep(h,oldU,oldV,cap,heat,w);hops++;
    if(!z.act.l)break;
    if(z.close.l&&z.close.rank+(st.score()-base)*scaleG>0){
     z.close.doIt();save();closes++;if(st.score()>local){part=st;local=st.score();}break;
    }
    oldU=z.u;oldV=z.v;h=z.next;z.act.doIt();
    save();if(st.C<=B&&st.score()>local){part=st;local=st.score();}
   }
   if((local-base)*scaleG+outer*gate[rnd()&65535]>0){st=part;acceptedWalks++;if(local>base)goodWalks++;}
   else st=root;
  }
 }
#ifdef LOCAL
 fprintf(stderr,"walks %lld accepted %lld helpful %lld hops %lld trials %lld closings %lld records %lld\n",walks,acceptedWalks,goodWalks,hops,trials,closes,imps-oldCount);
#endif
}
void solve(){
 buildA(max(1.,Q*.001+(n-1)*84.),true);
 for(int t=0;t<5;t++){
  construct(t);if(t<=1||st.C>B)costPolish();
  if(elapsed()>.08*LIMIT)break;
 }
 if(n<=2){
  if(n==2){swap(st.a[1],st.a[2]);st.recalc();if(st.valid())save();}
  return;
 }
 if(minC>B){st=low;anneal(LIMIT*.68,true);if(minC>B){st=low;costPolish();anneal(LIMIT,true);}}
 if(best< -1e99)return;
 st=ans;

#ifdef LOCAL
 if(auto a=getenv("WARM"))warm=atof(a);
#endif
 heatBath(elapsed()+(LIMIT-elapsed())*warm);
#ifdef LOCAL
 fprintf(stderr,"mid %.9f\n",best);
#endif
 st=ans;
 repairWalk(LIMIT);
#ifdef LOCAL
 fprintf(stderr,"proposals %lld eval %lld success %lld/%lld %lld/%lld\n",proposals,evaluated,success[0],picked[0],success[1],picked[1]);
#endif
}
int main(){
 t0=clock();
#ifdef LOCAL
 if(auto a=getenv("SECONDS_OVERRIDE"))LIMIT=atof(a);
 if(auto a=getenv("SEED_OVERRIDE"))randstate=1+strtoull(a,nullptr,10);
#endif
 readInput();solve();
 State &a=best>-1e99?ans:low;
 for(int i=1;i<=n;i++)printf("%d%c",a.a[i],i==n?'\n':' ');
#ifdef LOCAL
 fprintf(stderr,"cpu %.5f attempts %lld accepts %lld records %lld T %d E %d cost %lld B %lld\n",elapsed(),attempts,accepts,imps,a.T,a.E,a.C,B);
#endif
}
