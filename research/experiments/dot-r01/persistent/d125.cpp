// Independent CF2291A solver, C++23. Single-threaded, no external files.
#pragma GCC optimize("O3")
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
float rowFee[M],colFee[M],price[M][M],outBound[M],inBound[M];
bool priced=false;
struct State{
 float leftOld[M],rightOld[M];
 inline void linkPrice(int k){
  int u=a[k-1],v=a[k];
  leftOld[v]=A[u][v]-rowFee[u];
  rightOld[u]=A[u][v]-colFee[v];
 }
 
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
float gumbel[65536+1024],edge[M],AT[M][M],prefO[M],prefP[M];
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
// A lower bound on the cost of forcing directed adjacency i->j.
// W_i = O_i+5p_i, T_i = mass before i. Up to a constant the fee
// is sum p_i T_i. Pushing nonnegative lambda_{ij} from j back to i
// leaves correction lambda_{ij}(T_j-T_i) >= lambda_{ij} W_i.
// With no further constraints, contraction is solved in density order.
// The extra loss consists of i,j's possible inversion and the cheaper
// side of every third job whose density separates the two endpoints.

struct AdjacencyRent97{
 double w[M],d[M],mul[M][M],sr[M],sc[M],wd[M],wp[M],z[M];
 double lower;int id[M],rank[M];double spent;
 double early[M],late[M],shadow[M],total;
 // Unit slots before x are relaxed to a release-only assignment with
 // mandatory tasks charged once outside it. The earliest k slots exist
 // in any feasible order; taking the cheapest released item is optimal
 // in the relaxed problem. Reversal yields an upper bound on T_x.
 double side(int x,bool rev){
  int k=rev?n-hi[x]:lo[x]-1;
  int first[M]={},next[M],weight[M],cost=0;
  for(int y=1;y<=n;y++)if(y!=x){
   if(rev?reach[y][x]:reach[x][y])continue;
   int start=rev?n+1-hi[y]:lo[y],end=rev?n+1-lo[y]:hi[y];
   bool forced=end<=k||(rev?reach[x][y]:reach[y][x]);
   if(forced)cost+=int(w[y]);
   if(start<=k){weight[y]=forced?0:int(w[y]);next[y]=first[start];first[start]=y;}
  }
  int heap[M],sz=0;
  for(int t=1;t<=k;t++){
   for(int y=first[t];y;y=next[y]){
    heap[sz++]=weight[y];push_heap(heap,heap+sz,greater<int>());
   }
   if(!sz)return 0.;
   pop_heap(heap,heap+sz,greater<int>());cost+=heap[--sz];
  }
  return cost;
 }
 void adjust(){
  total=0.;
  for(int i=1;i<=n;i++){total+=w[i];shadow[i]=0.;}
  bool active=false;
  for(int i=1;i<=n;i++){
   early[i]=side(i,false);late[i]=total-w[i]-side(i,true);
   if(early[i]>late[i])early[i]=0.,late[i]=total-w[i];
   active|=early[i]>0||late[i]<total-w[i];
  }
  if(!active)return;
  // Integrate interval multipliers with the DAG potentials. Holding
  // all other densities fixed, the dual maximum for job i is when
  // its insertion prefix mass first intersects [early_i,late_i].
  int seq[M];
  for(int rep=0;rep<12;rep++){
   iota(seq,seq+n,1);
   sort(seq,seq+n,[&](int x,int y){return d[x]>d[y];});
   for(int t=0;t<n;t++){
    int i=rep%2?topo[n-1-t]:topo[t];
    double hi=1e40,lo=-1e40,pre=0.;
    if(early[i]==0&&late[i]==total-w[i])continue;
    for(int z=0;z<n;z++)if(seq[z]!=i){
     int j=seq[z];double post=pre+w[j];
     if(pre<early[i]&&post>=early[i])hi=d[j];
     if(pre<=late[i]&&post>late[i]){lo=d[j];break;}
     pre=post;
    }
    double raw=d[i]+shadow[i]/w[i];double q=clamp(raw,lo,hi);
    shadow[i]=(raw-q)*w[i];
    if(q==d[i])continue;
    d[i]=q;int at=0;while(seq[at]!=i)at++;
    while(at>0&&d[seq[at-1]]<q){seq[at]=seq[at-1];at--;}
    while(at+1<n&&d[seq[at+1]]>q){seq[at]=seq[at+1];at++;}
    seq[at]=i;
   }
   for(int t=0;t<2;t++)for(int i:topo)for(int j:to[i]){
    double change=max(-mul[i][j],(d[j]-d[i])*w[i]*w[j]/(w[i]+w[j]));
    mul[i][j]+=change;d[i]+=change/w[i];d[j]-=change/w[j];
    sr[i]+=change;sc[j]+=change;
   }
  }
 }
 double base(int i)const{return shadow[i]*(shadow[i]>=0.?early[i]:late[i]);}
 void solve(){
  double tm=elapsed();
  lower=0.;
  for(int i=1;i<=n;i++){
   w[i]=o[i]+5.*p[i];d[i]=p[i]/w[i];id[i-1]=i;
   fill_n(mul[i],n+1,0.);sr[i]=sc[i]=0;
  }
  for(int rep=0;rep<70;rep++)for(int i:topo)for(int j:to[i]){
   double change=max(-mul[i][j],(d[j]-d[i])*w[i]*w[j]/(w[i]+w[j]));
   mul[i][j]+=change;d[i]+=change/w[i];d[j]-=change/w[j];
   sr[i]+=change;sc[j]+=change;
  }
  adjust();
  sort(id,id+n,[&](int i,int j){return d[i]<d[j];});
  wd[0]=wp[0]=0.;
  for(int t=0;t<n;t++){
   int i=id[t];rank[i]=t;z[t]=d[i];
   lower+=w[i]*(wp[t]+sr[i])+base(i);
   wd[t+1]=wd[t]+w[i];wp[t+1]=wp[t]+d[i]*w[i];
  }
  spent+=elapsed()-tm;
 }
} rent97;

void tune(){
 buildA(max(1.,st.T*.001),false);
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)AT[i][j]=A[j][i];
}
struct Choice{
 int l,b,h,d;
 double rank;
 double afterScore()const{
  int dt,de;i64 dc;
  if(d){dt=dSwap(st.a,S,l,b,h,d);de=dSwap(st.a,R,l,b,h,d);dc=st.rotDC(l,b,d)+st.rotDC(b,h,d);}
  else{dt=dRot(st.a,S,l,b,h);de=dRot(st.a,R,l,b,h);dc=st.rotDC(l,b,h);}
  return (st.T+dt>0?log(double(st.T+dt)):-10.)-(st.C+dc)/double(B)-.000002*(st.E+de);
 }
 void doIt(){
  if(d){
   int dt=dSwap(st.a,S,l,b,h,d),de=dSwap(st.a,R,l,b,h,d);
   st.applySwap(l,b,h,d,st.rotDC(l,b,d)+st.rotDC(b,h,d),dt,de);
   if(priced){int sh=d-h-b+l;st.linkPrice(l);st.linkPrice(b+sh);st.linkPrice(h+sh);st.linkPrice(d);}
  }else{
   int dt=dRot(st.a,S,l,b,h),de=dRot(st.a,R,l,b,h);
   st.applyRot(l,b,h,st.rotDC(l,b,h),dt,de);
   if(priced){st.linkPrice(l);st.linkPrice(l+h-b);st.linkPrice(h);}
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
 bool exch=rn(11)<2;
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
double boost=1.04,feedback=0.,outerFeedback=0.;
void heatBath(double until){
 double t=elapsed();
 for(int i=0;i<65536+2*M;i++)gumbel[i]=-log(-log(ru()));
 // Preserve draw order; the largest offset in a repair walk is 1023.
 for(int i=65536+2*M;i<65536+1024;i++)gumbel[i]=gumbel[i-65536];
 tune();fresh();
 double first=16.6,last=3.25;
#ifdef LOCAL
 if(auto a=getenv("FIRST"))first=atof(a);
 if(auto a=getenv("LAST"))last=atof(a);
#endif
 double corr=1.;
#ifdef LOCAL
 if(auto a=getenv("BOOST"))boost=atof(a);
 if(auto a=getenv("FEED"))feedback=atof(a);
 if(auto a=getenv("OFEED"))outerFeedback=atof(a);
#endif
 int rounds=0;long long prev=0;
 while(true){
  double now=elapsed();if(now>=until)break;
  double f=(now-t)/(until-t);
  if(rounds&&!(rounds%8)){
   long long hits=success[0]+success[1];
   double target=.0004+.022*pow(1.-f,3.);
   corr=clamp(corr*exp(feedback*log((2.+target*2048.)/(2.+hits-prev))),.45,1.7);
   prev=hits;
  }
  temp=corr*first*pow(last/first,f);
  if(abs(st.T*.001-scaleG)>.03*max(scaleG,300.)&&rounds%8==0){tune();fresh();}
  adjustC=cc*(1+boost*(1-f)*(1-f));
  for(int h=0;h<256;h++)drawBlock();
  rounds++;proposals+=256;
 }
}


void dualFees(){
 double sr=0,sc=0;
 for(int i=1;i<=n;i++){
  double u=0,v=0;int r=min(4,outN[i]),c=min(4,inN[i]);
  if(r)for(int j=0;j<r;j++)u+=A[i][tieOut[i][j]]/r;
  if(c)for(int j=0;j<c;j++)v+=A[tieIn[i][j]][i]/c;
  rowFee[i]=u*.5;colFee[i]=v*.5;sr+=rowFee[i];sc+=colFee[i];
 }
 rowFee[0]=-sc/n;colFee[0]=-sr/n;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
  float z=A[i][j]-rowFee[i]-colFee[j];price[i][j]=z;
  if(i!=j){outBound[i]=max(outBound[i],z+.01f);inBound[j]=max(inBound[j],z+.01f);}
 }
 for(int k=1;k<=n+1;k++)st.linkPrice(k);
 priced=true;
}
long long walks,acceptedWalks,hops,trials,closes,goodWalks;
int depth0=22;double roam=.46,defectWt=.97,startNoise=12.,endNoise=4.;

unsigned edgeKey[M][M],pathKey[96];
long long swapsTried,swapsDone,swapsClosed,returns,abortCnt;
double exrate=.14,cycCap=1.,slackCut=4.;
double sparseRatio=-1;
int outCut[M],inCut[M],seenOut[M],seenIn[M],stamp;
int farK=17;
int cycles63=4,width63=12,pad63=2;
double cost63=.47, rand63=.53, price63=.87,chance63=.84;
// Two-debt excursion. The active seam is repaired by the usual walk;
 // a second weak paid edge is parked and may be switched into the active
 // role while both still exist. A closed move can settle just one leg.
double chance90=.31,credit90=.36,tax90=29.,toggle90=.20;
int ttl90=3;
long long parked90,swap90,settled90,hit90,record90;
inline unsigned signature90(const Choice& c){
 int *a=st.a;
 auto d=[&](int i,int j){return edgeKey[a[i-1]][a[i]]^edgeKey[a[i-1]][a[j]];};
 return c.d?d(c.l,c.h)^d(c.h,c.l)^d(c.b,c.d)^d(c.d,c.b):d(c.l,c.b)^d(c.b,c.h)^d(c.h,c.l);
}
struct Hop {
 bool double90;int tx,ty;
 int h,u,v,*a,oldU,oldV,rad;
 Choice act,close;
 int next;
 float *noise; int count;
 double weight,innerT;
 unsigned nextKey;
 int level;
 inline bool seen(unsigned key){
  for(int i=0;i<=level;i++)if(pathKey[i]==key){returns++;return true;}
  return false;
 }
 template<bool check=false>
 inline void cand(int l,int b,int r,int defect,int m1,int m2){
  int src=a[m1-1],dst=a[m2];
  if(src==oldU&&dst==oldV)return;
  trials++;
  auto dc=st.rotDC(l,b,r);
  int x=a[m1],y=a[m2-1];
  // With one fully ignored seam the sparse open move splits into two row accesses.
  double open=A[u][x]-st.leftOld[x]+AT[v][y]-st.rightOld[y]-A[u][v]-dc*cc;
  double q=open+noise[(++count)&1023]*innerT;
  int t0=-1,t1=-1;
  if(double90){
   double one=A[u][x]-rowFee[u]-colFee[x];
   double two=AT[v][y]-rowFee[y]-colFee[v];
   double b=-min(one,two)-tax90;
   if(b>0.){
    q+=credit90*min(60.,b);
    t0=one<two?u:y;t1=one<two?x:v;
   }
  }
#ifdef VERIFY
  double raw0=A[u][x]+AT[v][y]+A[src][dst]-A[u][v]-A[src][x]-A[y][dst]-dc*cc;
  assert(abs(open+price[src][dst]-raw0)<.005);
#endif
  if(q<=act.rank&&(st.C+dc>B||open+min(outBound[src],inBound[dst])<=close.rank))return;
  double raw=open+price[src][dst];
  if constexpr(check){
   if(q<=act.rank&&raw<=close.rank)return;
   int L=b-l,R=r-b;
   if(l<lo[a[b]]||r-1>hi[a[b-1]]||r-1-L<lo[a[r-1]]||l+R>hi[a[l]])return;
   if(!st.rotOK(l,b,r))return;
  }
  if(st.C+dc<=B){
   if(raw>close.rank)close={l,b,r,0,raw};
  }
  if(q>act.rank){
   unsigned key=pathKey[level]^edgeKey[u][x]^edgeKey[y][v]^edgeKey[src][dst]^edgeKey[u][v]^edgeKey[src][x]^edgeKey[y][dst];
   if(seen(key))return;
   next=defect;act={l,b,r,0,q};nextKey=key;tx=t0;ty=t1;
  }
 }
 inline void exchange(int l,int b,int c,int d,int miss1,int miss2){
  int x=a[l-1],X=a[l],y=a[b-1],Y=a[b],z=a[c-1],Z=a[c],w=a[d-1],W=a[d];
  i64 dc=st.rotDC(l,b,d)+st.rotDC(b,c,d);
  double raw=A[x][Z]+A[w][Y]+A[z][X]+A[y][W]-A[x][X]-A[y][Y]-A[z][Z]-A[w][W]-dc*cc;
  swapsTried++;
  int nx=miss1==l?z:w,nX=miss1==l?X:Y;
  int ny=miss2==c?x:y,nY=miss2==c?Z:W;
  double g1=-weight*price[nx][nX]+noise[(++count)&1023]*innerT;
  double g2=-weight*price[ny][nY]+noise[(++count)&1023]*innerT;
  double q=raw+max(g1,g2);
  if(q<=act.rank&&(st.C+dc>B||raw<=close.rank))return;
  if(!st.swapOK(l,b,c,d))return;
  if(st.C+dc<=B&&raw>close.rank)close={l,b,c,d,raw};
  if(q>act.rank){
   unsigned key=pathKey[level]^edgeKey[x][Z]^edgeKey[w][Y]^edgeKey[z][X]^edgeKey[y][W]^edgeKey[x][X]^edgeKey[y][Y]^edgeKey[z][Z]^edgeKey[w][W];
   if(seen(key))return;
   next=((g1>g2)==(miss1==l))?miss2:miss1;act={l,b,c,d,q};nextKey=key;tx=ty=-1;
  }
 }
 void tryExchanges(int k,int cap){
  int low=max(1,h-cap),up=min(n+1,h+cap);
  for(int dir=0;dir<2;dir++){
   int i=h-dir*k,j=i+k;
   if(i<1||j>n+1)continue;
   int lmin=max(1,low-dir*k),lmax=min(n+1-k,up-dir*k);
   for(int t=i;t<j;t++){
    lmin=max(lmin,lo[a[t]]-(t-i));lmax=min(lmax,hi[a[t]]-(t-i));
    for(int w:to[a[t]])if(st.pos[w]>=j)lmax=min(lmax,st.pos[w]-k);
    for(int w:fr[a[t]])if(st.pos[w]<i)lmin=max(lmin,st.pos[w]+1);
   }
   for(int t=lmin;t<=lmax;t++){
    if(abs(i-t)<=k||lo[a[t]]>i||hi[a[t]]<i)continue;
    int l=min(i,t),c=max(i,t);
    exchange(l,l+k,c,c+k,l+(1-dir)*k,c+(1-dir)*k);
   }
  }
 }

 inline void shortlist(){
  int nc=0,nd=0;
  stamp++; seenOut[h]=seenIn[h]=stamp;
  auto putO=[&](int k){if(seenOut[k]!=stamp){outCut[nc++]=k;seenOut[k]=stamp;}};
  auto putI=[&](int k){if(seenIn[k]!=stamp){inCut[nd++]=k;seenIn[k]=stamp;}};
  int radius=3+rn(5);
  int kmax=farK;
  for(int t=max(1,h-radius);t<=min(n+1,h+radius);t++){putO(t);putI(t);}
  if(ru()<chance63){
   auto bid=[&](int i,int x,int r){
    i64 O=st.so[i-1]-st.so[h-1],P=st.sp[i-1]-st.sp[h-1];
    // Bid using two single-translation projections of the required new link.
    // Exact cost of a completed three-cut rotation is recomputed in cand().
    i64 d1=i64(o[x])*P-i64(p[x])*O;
    i64 d2=i64(p[r])*O-i64(o[r])*P;
    return cost63*clamp(cc*min(d1,d2),-32.,80.);
   };
   int w=clamp(width63,2,40);
   for(int t=0;t<w;t++){
    double m=-1e90;int f=0;
    for(int j=t;j<min(outN[u],cycles63*w);j+=w){
     int x=tieOut[u][j],i=st.pos[x];
     if(i==h||i+1==h)continue;
     if(i>h&&lo[x]>h&&hi[u]<i-1)continue;
     double q=A[u][x]-price63*st.leftOld[x]-bid(i,x,u)+rand63*innerT*noise[(j+201)&1023];
     if(q>m){m=q;f=i;}
    }
    if(f)putO(f);
    m=-1e90;int g=0;
    for(int j=t;j<min(inN[v],cycles63*w);j+=w){
     int y=tieIn[v][j],i=st.pos[y]+1;
     if(i==h||i-1==h)continue;
     if(i<h&&hi[y]<h-1&&lo[v]>i)continue;
     double q=AT[v][y]-price63*st.rightOld[y]-bid(i,y,v)+rand63*innerT*noise[(j+501)&1023];
     if(q>m){m=q;g=i;}
    }
    if(g)putI(g);
   }
  }else{
   for(int z=0;z<min(kmax,outN[u]);z++)putO(st.pos[tieOut[u][z]]);
   for(int z=0;z<min(kmax,inN[v]);z++)putI(st.pos[tieIn[v][z]]+1);
  }
  for(int z=0;z<pad63;z++){
   if(outN[u])putO(st.pos[tieOut[u][rn(min(outN[u],4*kmax))]]);
   else putO(1+rn(n+1));
   if(inN[v])putI(st.pos[tieIn[v][rn(min(inN[v],4*kmax))]]+1);
   else putI(1+rn(n+1));
  }
  for(int z=0;z<nc;z++){
   int f=outCut[z];
   for(int y=0;y<nd;y++){
    int g=inCut[y];
    if(h<f){
     if(f<g)cand<true>(h,f,g,g,f,g);
     else if(g<h)cand<true>(g,h,f,g+f-h,f,g);
    }else if(f<g&&g<h)cand<true>(f,g,h,f,f,g);
   }
  }
 }
 void sweep(int hole,int lastU,int lastV,int cap,double heat,double w,double bound){
  h=hole;oldU=lastU;oldV=lastV;rad=cap;innerT=heat;weight=w;
  a=st.a;u=a[h-1];v=a[h];noise=gumbel+(rnd()&65535);count=0;
  tx=ty=-1;act=close={0,0,0,0,-1e9};close.rank=bound;next=0;nextKey=0;
  if(ru()<sparseRatio)shortlist();
  else{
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
  if(ru()<exrate){int k=(rn(7)<5?1:2+rn(4));tryExchanges(k,rn(5)<3?n:cap);}
 }
};
// Two-stream repair. Interleave [low,h) and [h,high); defer exactly the first
// R->L link and keep every later link in the accumulated tangent objective.
// A cell (i,j) can occur iff moving [h,h+j) in front of [i,h) is feasible.
// G leaves the last left item at the tail and H leaves the last right item.
// Each extra right item pays for exactly the unconsumed suffix of the left.
double rate66=.36,bonus66=4.,noise66=1.;
int span66=16,level66=0;
long long calls66,states66,selected66,records66,hits66,edits66;
struct Merge66{
 static constexpr int K=54;
 unsigned char back[M][K+1];
 double G[K+1];int room[M],req[K+1],seq[M];
 int left,right,debt;
 double raw,rank;
 bool best(int h,int cap,double temperature){
  calls66++;
  int *a=st.a;int l=max(1,h-cap),J=min(cap,n+1-h);
  if(h-l<2||J<2)return false;
  int u=a[h-1],v=a[h];
  room[h]=J;
  for(int i=h-1;i>=l;i--)room[i]=min(room[i+1],hi[a[i]]-i);
  if(room[h-1]<2)return false;
  req[0]=l;
  for(int j=1;j<=J;j++){
   int x=a[h+j-1],w=max(req[j-1],lo[x]-j+1);
   for(int p:fr[x])if(st.pos[p]<h)w=max(w,st.pos[p]+1);
   req[j]=w;G[j]=-1e90;
  }
  rank=-1e90;
  int i0=0,j0=0;
  float *g=gumbel+(rnd()&65535);int t=0;
  for(int i=l;i<h;i++){
   int x=a[i],y=a[i-1],mx=room[i];
   if(!mx||req[1]>i)continue;
   double H=-1e90,prev=-1e90;
   int oa=st.so[h-1]-st.so[i-1],pa=st.sp[h-1]-st.sp[i-1];
   double seed=A[y][v]-A[u][v]-A[y][x]+colFee[x];
   for(int j=1;j<=mx&&req[j]<=i;j++){
    int z=a[h+j-1],w=a[h+j];states66++;
    int flag=0;
    if(j>1){
     double add=prev+A[y][z]-A[a[h+j-2]][z];
     if(add>H){H=add;flag=4;}
     H-=cc*(i64(o[z])*pa-i64(p[z])*oa);
    }
    prev=G[j];
    double initial=seed+rowFee[z]-cc*st.rotDC(i,h,h+j);
    if(initial>G[j]){G[j]=initial;flag|=2;}
    if(H> -1e80){
     double more=H+A[z][x]-A[y][x];
     if(more>G[j]){G[j]=more;flag=(flag&4)|1;}
     double value=more+A[u][w]-A[z][w];
     double q=value+temperature*noise66*g[(++t)&1023];
     if(q>rank){i0=i;j0=j;rank=q;raw=value;}
    }
    back[i][j]=flag;
   }
  }
  if(!i0)return false;
  right=h+j0;
  for(int i=i0;i<h;i++)seq[i+j0]=a[i];
  bool takeRight=true;int i=i0,j=j0;
  for(;;){
   if(takeRight){
    seq[i+j-1]=a[h+j-1];
    takeRight=!(back[i][j]&4);j--;
   }else{
    --i;seq[i+j]=a[i];
    int how=back[i][j]&3;
    if(how==2){
     left=i;debt=i+j;
     for(int k=0;k<j;k++)seq[i+k]=a[h+k];
     break;
    }
    takeRight=how==1;
   }
  }
  return true;
 }
 bool apply(Hop &z){
  unsigned key=pathKey[z.level];int *a=st.a;
  i64 dc=0;int dt=0,de=0,so=st.so[left-1];
  seq[left-1]=a[left-1];seq[right]=a[right];
  for(int i=left;i<=right;i++){
   int x=a[i-1],y=a[i],u=seq[i-1],v=seq[i];
   key^=edgeKey[x][y]^edgeKey[u][v];
   dt+=S[u][v]-S[x][y];de+=R[u][v]-R[x][y];
   if(i<right){
    dc+=i64(so)*p[v]-i64(st.so[i-1])*p[y];
    so+=o[v];
   }
  }
  if(z.seen(key))return false;
  for(int i=left;i<right;i++)a[i]=seq[i];
  st.fix(left,right);st.C+=dc;st.T+=dt;st.E+=de;
  for(int i=left;i<=right;i++)st.linkPrice(i);
  z.nextKey=key;z.next=debt;selected66++;edits66+=right-left;
#ifdef VERIFY
  assert(st.valid());
  assert(abs(raw-(dt*.001-de*(.000002*scaleG)-dc*cc-price[a[debt-1]][a[debt]]))<.02);
#endif
  return true;
 }
} merge66;

// User's own CF2291A #402246421: common-order ideal description.
// New implementation: rank decreasing frontier subsequences by their
// lexicographic subtree sizes. This yields a collision-free dense index
// without storing masks. Only the rectangle of the head that was removed
// can reveal new minimal elements.
int align73=1,stateLimit73=3000,width73=11,snap73=27;
double cadence73=.0032;
long long tried73,solved73,equal73,overflow73,updated73,best73,states73,arcs73;
double costTime73,improve73;
struct Union73{
 static constexpr int W=15,H=12001;
 struct Atom{int begin,len,head,tail,lower,upper,O,P;i64 fee;double links;} b[M];
 struct Label{int mark,n;int id[W],child[W],next[W];double val[W];} g[H];
 int nblk,bpos[M],first[M],sub[M],jump[M][M],generation,subsets;
 double cutoff;bool failed;
 static constexpr double NEG=-1e90;
 int index(const int *p,int w)const{
  if(!w)return 0;
  int code=first[p[0]];
  for(int i=1;i<w;i++)code+=jump[p[i-1]][p[i]];
  return code;
 }
 bool prepare(const State &a,const State &z){
  nblk=0;
  for(int l=1;l<=n;){
   int r=l+1;
   while(r<=n&&z.pos[a.a[r]]==z.pos[a.a[r-1]]+1)r++;
   auto &q=b[++nblk];q={l,r-l,a.a[l],a.a[r-1],1,n,0,0,0,0};
   bpos[nblk]=z.pos[q.head];
   for(int i=l;i<r;i++){
    int x=a.a[i];
    q.lower=max(q.lower,lo[x]-i+l);q.upper=min(q.upper,hi[x]-i+l);
    q.fee+=i64(q.O)*p[x];q.O+=o[x];q.P+=p[x];
    if(i>l)q.links+=A[a.a[i-1]][x];
   }
   l=r;
  }
  subsets=1;int height[M];
  for(int i=nblk;i>=1;i--){
   int total=1,h=1;
   for(int j=i+1;j<=nblk;j++)if(bpos[j]<bpos[i]){
    jump[i][j]=total;total+=sub[j];h=max(h,height[j]+1);
    if(total>=stateLimit73||h>width73)return false;
   }
   subsets+=total;
   if(subsets>stateLimit73)return false;
   height[i]=h;sub[i]=total;
  }
  int t=1;
  for(int i=1;i<=nblk;i++){first[i]=t;t+=sub[i];}
  generation++;return true;
 }
 int emit(const int *p,int w,int k,int *child)const{
  int t=p[k],stop=k+1<w?p[k+1]:nblk+1,lim=k?bpos[p[k-1]]:n+1;
  int at=0;for(int j=0;j<k;j++)child[at++]=p[j];
  for(int j=t+1;j<stop;j++)if(bpos[j]>bpos[t]&&bpos[j]<lim){
   child[at++]=j;lim=bpos[j];
  }
  for(int j=k+1;j<w;j++)child[at++]=p[j];
  return at;
 }
 void visit(int code,const int *p,int w,int len,int mass){
  if(!code||failed)return;
  auto &z=g[code];
  if(z.mark==generation){
#ifdef VERIFY
   assert(z.n==w&&equal(p,p+w,z.id));
#endif
   return;
  }
  if((++states73&127)==0&&elapsed()>cutoff){failed=true;return;}
  z.mark=generation;z.n=w;copy(p,p+w,z.id);
  int child[W];
  for(int j=0;j<w;j++){
   auto &x=b[p[j]];z.val[j]=NEG;z.child[j]=0;z.next[j]=-1;
   if(len+1<x.lower||len+1>x.upper)continue;
   int m=emit(p,w,j,child),tag=index(child,m);
#ifdef VERIFY
   assert(m<=width73&&tag>=0&&tag<subsets);
#endif
   double high=0;int which=-1;
   if(tag){
    visit(tag,child,m,len+x.len,mass+x.O);if(failed)return;
    const auto &q=g[tag];high=NEG;
    for(int k=0;k<q.n;k++){
     double value=q.val[k]+A[x.tail][b[q.id[k]].head];arcs73++;
     if(value>high){which=k;high=value;}
    }
    if(which<0)continue;
   }
   z.val[j]=high+x.links-cc*(x.fee+i64(mass)*x.P);
   z.child[j]=tag;z.next[j]=which;
  }
 }
 bool run(const State &a,const State &z,State &output,double until){
  tried73++;
  if(!prepare(a,z)){overflow73++;return false;}
  if(nblk==1){equal73++;return false;}
  int root[W],lim=n+1,w=0;
  for(int i=1;i<=nblk;i++)if(bpos[i]<lim){root[w++]=i;lim=bpos[i];}
  cutoff=until;failed=false;
  int code=index(root,w);visit(code,root,w,0,0);
  if(failed)return false;
  double high=NEG;int j=-1;
  for(int k=0;k<w;k++)if(g[code].val[k]>high){j=k;high=g[code].val[k];}
  if(j<0)return false;
  int t=1;
  while(code){
   const auto &q=g[code];const auto &x=b[q.id[j]];
   copy_n(a.a+x.begin,x.len,output.a+t);t+=x.len;
   code=q.child[j];j=q.next[j];
  }
  output.recalc();
#ifdef VERIFY
  assert(t==n+1&&output.valid());
  double val=(output.T-Q)*.001-.000002*scaleG*output.E-cc*(output.C-C0);
  assert(abs(val-high)<.02);
#endif
  solved73++;return true;
 }
} ideal73;
double start74=.42,inject74=.19,late74=.84;
int side74=1;
long long extra74,failed74;
struct Archive73{
 State cell[32],choice,epoch;int count=0;double high=-1e90;
 long long mark=0;double next=0.;
 void tick(double now,double until,double f){
  if(st.score()>high){high=st.score();epoch=st;}
  if(acceptedWalks>=mark){cell[(count++)&31]=st;mark=acceptedWalks+snap73;}
  if(now<next||count<2||now+.001>=until||f<start74)return;
  int prev=min(count-1,31),style=rn(8);
  int age=style>=6?1+rn(prev):1+rn(min(5,prev));
  const auto &other=(style<3&&align73==1)?ans:cell[(count-1-age)&31];
  const auto &main=(side74&&(style&1))?epoch:st;
  double when=elapsed();
  if(ideal73.run(main,other,choice,until)&&choice.C<=B&&choice.score()>max(main.score(),other.score())+1e-11&&choice.valid()){
   double ref=max(main.score(),other.score());
   updated73++;best73+=choice.score()>best;improve73+=choice.score()-ref;
   bool install=(f>late74||ru()<inject74)&&choice.score()>st.score();
   if(choice.score()>best||install){
    State old=st;st=choice;for(int i=1;i<=n+1;i++)st.linkPrice(i);save();
    if(!install)st=old;else extra74++;
   }
  }
  high=-1e90;
  costTime73+=elapsed()-when;next=now+cadence73;
 }
} archive73;

// Estimate opportunity values in the present order. The relaxed matching
// includes its current perfect matching; alternate links are charged their
// cheaper single-translation cost when attainable. Alternating normalization
// gives two endpoint potentials, never an extra charge in the true objective.
double influence79=.55,temperature79=6.3,move79=.4,blocked79=26.,begin79=.08,period79=.24;
int repeats79=9;
float initial79[M],terminal79[M];
struct Auction79{
 struct Bid{float weight;int id;};
 Bid bids[M][M];int count[M],L[M],H[M];
 double U[M],V[M],mass[M],totalTime=0;int rounds=0;
 void update(){
  double b=elapsed();rounds++;int *a=st.a;
  int floor=0;
  for(int i=1;i<=n;i++){
   int x=a[i],z=max(lo[x],floor+1);for(int y:fr[x])z=max(z,st.pos[y]+1);
   L[x]=z;if(hi[x]==i)floor=i;
  }
  int roof=n+1;
  for(int i=n;i>=1;i--){
   int x=a[i],z=min(hi[x],roof-1);for(int y:to[x])z=min(z,st.pos[y]-1);
   H[x]=z;if(lo[x]==i)roof=i;
  }
  for(int x=0;x<=n;x++){
   int i=x?st.pos[x]:0;
   count[x]=0;U[x]=V[x]=1.;
   auto put=[&](int y,double discount){
    double delta=(A[x][y]-initial79[x]-terminal79[y]-discount)/temperature79;
    if(delta> -10.5||y==a[i+1])bids[x][count[x]++]={float(exp(clamp(delta,-32.,24.))),y};
   };
   if(!x){for(int y=1;y<=n;y++)if(lo[y]==1)put(y,0);continue;}
   if(hi[x]==n)put(0,0);
   for(int z=0;z<outN[x];z++){
    int y=tieOut[x][z],j=st.pos[y];
    if(j==i+1){put(y,0);continue;}
    i64 v=LLONG_MAX;
    if(i<j){
     if(H[x]>=j-1)v=st.rotDC(i,i+1,j);
     if(L[y]<=i+1)v=min(v,st.rotDC(i+1,j,j+1));
    }else{
     if(L[x]<=j)v=st.rotDC(j,i,i+1);
     if(H[y]>=i)v=min(v,st.rotDC(j,j+1,i+1));
    }
    put(y,v==LLONG_MAX?blocked79:clamp(move79*cc*v,-22.,80.));
   }
  }
  for(int t=0;t<repeats79;t++){
   fill_n(mass,n+1,0.);
   for(int i=0;i<=n;i++){
    double a=0;
    for(int j=0;j<count[i];j++){auto b=bids[i][j];a+=b.weight*V[b.id];}
    U[i]=clamp(1./max(a,1e-25),1e-9,1e9);
    for(int j=0;j<count[i];j++){auto b=bids[i][j];mass[b.id]+=b.weight*U[i];}
   }
   for(int i=0;i<=n;i++)V[i]=clamp(1./max(mass[i],1e-25),1e-9,1e9);
  }
  double offset=0;
  for(int i=0;i<=n;i++)offset+=log(U[i])-log(V[i]);
  offset/=(2*n+2);
  for(int i=0;i<=n;i++){
   rowFee[i]=initial79[i]-influence79*clamp(temperature79*(log(U[i])-offset),-22.,29.);
   colFee[i]=terminal79[i]-influence79*clamp(temperature79*(log(V[i])+offset),-22.,29.);
  }
  fill_n(outBound,n+1,0.f);fill_n(inBound,n+1,0.f);
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
   float t=price[i][j]=A[i][j]-rowFee[i]-colFee[j];
   if(i!=j){outBound[i]=max(outBound[i],t+.01f);inBound[j]=max(inBound[j],t+.01f);}
  }
  for(int i=1;i<=n+1;i++)st.linkPrice(i);
  totalTime+=elapsed()-b;
 }
} auction79;

// The exact fee gap of any topological order splits into nonnegative
// transformed-density inversions, excess DAG span, and window slack.
// Assign each unit once to the seams bounding its preferred motion.
double weight108=0.,shift108=.44,pace108=.036,cap108=49.;
struct Exposure108{
 double in[M],out[M],t[M],bit[M],val[M],total,time=0;
 float row[M],col[M];
 int passes=0;
 void reset(){
  copy_n(rowFee,n+1,row);copy_n(colFee,n+1,col);
 }
 void audit(){
  auto &g=rent97;
  double now=elapsed();
  fill_n(in,n+1,0.);fill_n(out,n+1,0.);
  for(int mode=0;mode<2;mode++){
   fill_n(bit,n+1,0.);fill_n(val,n+1,0.);
   for(int k=1;k<=n;k++){
    int x=st.a[mode?n+1-k:k],id=mode?n-g.rank[x]:1+g.rank[x];
    double w=g.w[x],d=g.d[x],sw=0.,sp=0.;
    for(int u=id-1;u;u-=u&-u){sw+=bit[u];sp+=val[u];}
    for(int u=id;u<=n;u+=u&-u){bit[u]+=w;val[u]+=w*d;}
    double inv=.5*w*abs(d*sw-sp);
    if(mode)out[x]+=inv;else in[x]+=inv;
   }
  }
  for(int i=1;i<=n;i++)t[i]=st.so[st.pos[i]-1]+5.*st.sp[st.pos[i]-1];
  for(int i=1;i<=n;i++){
   for(int j:to[i]){
    double gap=(t[j]-t[i]-g.w[i])*g.mul[i][j]*.5;
    out[i]+=gap;in[j]+=gap;
   }
   double a=g.shadow[i]*t[i]-g.base(i);
   if(g.shadow[i]>0.)in[i]+=a;else out[i]+=a;
  }
  total=0.;
  for(int i=1;i<=n;i++){
   total+=in[i]+out[i];
   in[i]=min(cap108,cc*in[i]);out[i]=min(cap108,cc*out[i]);
  }
#ifdef VERIFY
  double mass=0,actual=0;
  for(int k=1;k<=n;k++){int x=st.a[k];actual+=mass*p[x];mass+=g.w[x];}
  assert(abs(total-(actual-g.lower))<.1+actual*1e-11);
#endif
  time+=elapsed()-now;
 }
 void update(){
  audit();passes++;
  if(shift108==0.)return;
  double s=0,c=0;for(int i=0;i<=n;i++){s+=out[i];c+=in[i];}
  for(int i=0;i<=n;i++){
   rowFee[i]=row[i]+shift108*(out[i]-s/(n+1));
   colFee[i]=col[i]+shift108*(in[i]-c/(n+1));
  }
  fill_n(outBound,n+1,0.f);fill_n(inBound,n+1,0.f);
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
   float q=price[i][j]=A[i][j]-rowFee[i]-colFee[j];
   if(i!=j){outBound[i]=max(outBound[i],q+.01f);inBound[j]=max(inBound[j],q+.01f);}
  }
  for(int i=1;i<=n+1;i++)st.linkPrice(i);
 }
 inline double root(int h)const{
  int x=st.a[h-1],y=st.a[h];return price[x][y]-weight108*(out[x]+in[y]);
 }
} exposure108;

// Build a schedule from either end. The exact mass-dual regret can
// be charged irreversibly as each job is placed: all its inversions
// against remaining jobs, the precedence cuts staying open across it,
// and the excess of its window shadow over its own minimum.
int width125=44,pass125=2,branches125=5;
double temp125=2.5,ratio125=1.08,fraction125=.054,keep125=.82;
struct Front125{
 static constexpr int W=176,H=8192,C=12;
 struct Node{
  u64 available[8],set;
  int last;
  unsigned short degree[M],due[M];
  double mass,active,loss,rank;
  double inv[M];
  void add(int x){available[x/64]|=1ULL<<(x%64);}
 };
 struct Child{int parent,x;u64 set;double fee,rank,priority;};
 Node queue[2][W];Child list[W*C];
 double invert[M][M],baseFee,bid[M][M],bestLinear=0;
 int release[M],deadline[M],job[M][W],pred[M][W],mark[H],cell[H],version;
 u64 random[M];
 int attempts=0,finished=0,accepted=0,cut=0,layer=0;
 long long arcs=0,nodes=0;double total=0,delta=0;
 void init(bool rev){
  auto &b=rent97;auto &s=queue[0][0];s=Node{};
  double pSum=0.;baseFee=C0+b.lower;
  for(int x=1;x<=n;x++){
   random[x]=(u64(rnd())<<32)|rnd();
   release[x]=rev?n+1-hi[x]:lo[x];deadline[x]=rev?n+1-lo[x]:hi[x];
   s.due[deadline[x]]++;s.degree[x]=(rev?to[x]:fr[x]).size();
   if(!s.degree[x])s.add(x);
   baseFee-=5.*p[x]*pSum;pSum+=p[x];
   for(int y=1;y<=n;y++){
    double a=rev?b.d[x]-b.d[y]:b.d[y]-b.d[x];
    invert[y][x]=b.w[x]*b.w[y]*max(0.,a);s.inv[x]+=invert[y][x];
   }
  }
  for(int u=0;u<=n;u++)for(int v=0;v<=n;v++)bid[u][v]=rev?price[v][u]:price[u][v];
 }
 inline double pay(const Node &q,int x,bool rev)const{
  auto &b=rent97;
  double before=rev?b.total-q.mass-b.w[x]:q.mass;
  return q.inv[x]+b.w[x]*(q.active-(rev?b.sr[x]:b.sc[x]))+b.shadow[x]*before-b.base(x);
 }
 void extend(Node &a,const Node &z,const Child &c,bool rev){
  auto &b=rent97;int x=c.x;
  a=z;a.set=c.set;a.last=x;a.mass+=b.w[x];a.loss+=c.fee;a.rank=c.rank;
  a.active+=rev?b.sc[x]-b.sr[x]:b.sr[x]-b.sc[x];
  a.due[deadline[x]]--;a.available[x/64]&=~(1ULL<<(x%64));
  for(int y:(rev?fr[x]:to[x]))if(!--a.degree[y])a.add(y);
  for(int y=1;y<=n;y++)a.inv[y]-=invert[x][y];
 }
 bool solve(bool rev,int width,double pressure,double scatter,double until){
  attempts++;init(rev);int size=1;
  for(int k=1;k<=n;k++){
   layer=k;if(!(k&3)&&elapsed()>=until){cut++;return false;}
   auto *a=queue[1-(k&1)],*b=queue[k&1];nodes+=size;
   int cnt=0;version++;
   for(int j=0;j<size;j++){
    const auto &s=a[j];int due=k;
    for(int total=0;due<=n;due++)if((total+=s.due[due])>=due+1-k)break;
    Child best[C];int live=0,minAt=0;
    for(int h=0;h<=n/64;h++){
     u64 free=s.available[h];
     while(free){
      int x=64*h+__builtin_ctzll(free);free&=free-1;
      if(release[x]>k||deadline[x]>due)continue;
      double fee=pay(s,x,rev);arcs++;
      if(baseFee+s.loss+fee>B+10.)continue;
      double score=s.rank+bid[s.last][x]+(k==n?bid[x][0]:0.)-pressure*cc*fee;
      double p=score+scatter*(gate[rnd()&65535]-1.);
      if(live==branches125&&p<=best[minAt].priority)continue;
      int h=live==branches125?minAt:live++;
      best[h]={j,x,s.set^random[x],fee,score,p};
      if(live==branches125){
       minAt=0;for(int t=1;t<live;t++)if(best[t].priority<best[minAt].priority)minAt=t;
      }
     }
    }
    for(int t=0;t<live;t++){
     auto &c=best[t];int h=(c.set^(u64(c.x)*0x9e3779b9u))&(H-1);
     while(mark[h]==version&&(list[cell[h]].x!=c.x||list[cell[h]].set!=c.set))h=(h+1)&(H-1);
     if(mark[h]!=version){mark[h]=version;cell[h]=cnt++;list[cell[h]]=c;}
     else if(list[cell[h]].rank<c.rank)list[cell[h]]=c;
    }
   }
   if(!cnt)return false;
   size=min(cnt,width);
   if(cnt>width)nth_element(list,list+width,list+cnt,[](const Child &x,const Child &y){return x.priority>y.priority;});
   for(int j=0;j<size;j++){
    auto &c=list[j];job[k][j]=c.x;pred[k][j]=c.parent;
    extend(b[j],a[c.parent],c,rev);
   }
  }
  finished++;
  double old=best;bestLinear=-1e100;
  for(int t=0;t<size;t++){
   for(int k=n,j=t;k>=1;k--){st.a[rev?n+1-k:k]=job[k][j];j=pred[k][j];}
   st.recalc();
   if(!st.valid())continue;
   auto &z=queue[n&1][t];bestLinear=max(bestLinear,z.rank);
#ifdef VERIFY
   assert(abs(st.C-(baseFee+z.loss))<.5+st.C*3e-12);
   double priceSum=0;for(int i=1;i<=n+1;i++)priceSum+=price[st.a[i-1]][st.a[i]];
   assert(abs(z.rank-(priceSum-pressure*cc*(st.C-baseFee)))<.005);
#endif
   save();
  }
  accepted+=best>old;delta+=best-old;st=ans;return true;
 }
 void build(double until){
  double tm=elapsed();
  buildA(max(1.,Q*.001+(n-1)*84.),false);dualFees();rent97.solve();
  for(int t=0;t<pass125&&elapsed()+.001<until;t++){
   bool reverse=t%2;
   double rate=ratio125*(t==0?1.:t==1?1.09:.82+.6*ru());
   solve(reverse,width125,rate,temp125,until);
  }
  st=ans;priced=false;total=elapsed()-tm;
 }
} front125;

double warm=.102;
double goal=.61,shape=1.45,controller=.27,floorControl=.35,controlMax=2.10,resetAt=.86;
double coupling=.20;
void repairWalk(double until){
 tune();dualFees();if(front125.total==0.)rent97.solve();double start=elapsed();
 double meanFlex=evaluated/double(max(1LL,proposals));
 sparseRatio=meanFlex>95?.95:meanFlex>40?.45:meanFlex>20?.15:.025;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)edgeKey[i][j]=rnd();
 int oldCount=imps;
 State root,part;
 double rrA=26.5,rrB=3.4;long long prev=0;
 // Use measured mobility rather than nominal windows to split exploration.
 // In narrow schedules prioritize finding feasible swaps; in broad ones spend
 // the same CPU on long repairs with lower overhead per transition.
 double freedom=clamp((meanFlex-18.)/68.,0.,1.);
#ifdef LOCAL
 if(auto a=getenv("FREEDOM"))freedom=atof(a);
 if(auto a=getenv("COUPLE"))coupling=atof(a);
#endif
 // In geometrically constrained schedules, spread initial repairs
 // across the order; when placements are free, target weak links.
 double pathMass=0;
 for(int i=1;i<=n;i++)pathMass+=to[i].size()==1&&fr[i].size()==1;
 double alignment=clamp((pathMass/n-.19)/.63,0.,1.);
 int tournament=5+int(1.7*freedom)-int(3.9*alignment);
 double radiusMult=1.84-.91*clamp((meanFlex-70.)/100.,0.,1.);
 rate66=.29*(1.-freedom);
 span66=14;
 sparseRatio=meanFlex>140?.80:meanFlex>80?.44:meanFlex>43?.054:.006;
 chance63=.95;
 startNoise=8.03+.82*freedom;
 endNoise=2.42+.36*freedom;
 exrate=.258-.192*freedom;
 farK=14+int(4*freedom);
 depth0=22+int(16*freedom);
 slackCut=1.25-3.5*freedom;
 goal=.721-.138*freedom;
 controlMax=2.58-.14*freedom;
 resetAt=.806;
 coupling=.35;

#ifdef LOCAL
 if(auto a=getenv("CYC"))cycles63=atoi(a);
 if(auto a=getenv("WIDTH"))width63=atoi(a);
 if(auto a=getenv("PAD"))pad63=atoi(a);
 if(auto a=getenv("COST"))cost63=atof(a);
 if(auto a=getenv("RANDB"))rand63=atof(a);
 if(auto a=getenv("PRICE"))price63=atof(a);
 if(auto a=getenv("SALE"))chance63=atof(a);
 if(auto a=getenv("TOURN"))tournament=atoi(a);
 if(auto a=getenv("SIZE"))radiusMult=atof(a);
 if(auto a=getenv("R66"))rate66=atof(a);
 if(auto a=getenv("B66"))bonus66=atof(a);
 if(auto a=getenv("L66"))span66=clamp(atoi(a),3,Merge66::K);
 if(auto a=getenv("BLEND"))align73=atoi(a);
 if(auto a=getenv("STATES"))stateLimit73=clamp(atoi(a),4,12000);
 if(auto a=getenv("WIDTH73"))width73=clamp(atoi(a),2,14);
 if(auto a=getenv("CADENCE"))cadence73=atof(a);
 if(auto a=getenv("SNAP"))snap73=max(1,atoi(a));
 if(auto a=getenv("START74"))start74=atof(a);
 if(auto a=getenv("INJECT"))inject74=atof(a);
 if(auto a=getenv("LATE74"))late74=atof(a);
 if(auto a=getenv("SIDE"))side74=atoi(a);
 if(auto a=getenv("I79"))influence79=atof(a);
 if(auto a=getenv("T79"))temperature79=atof(a);
 if(auto a=getenv("M79"))move79=atof(a);
 if(auto a=getenv("B79"))blocked79=atof(a);
 if(auto a=getenv("F79"))begin79=atof(a);
 if(auto a=getenv("P79"))period79=atof(a);
 if(auto a=getenv("CH90"))chance90=atof(a);
 if(auto a=getenv("CR90"))credit90=atof(a);
 if(auto a=getenv("TA90"))tax90=atof(a);
 if(auto a=getenv("TG90"))toggle90=atof(a);
 if(auto a=getenv("TTL90"))ttl90=atoi(a);
 if(auto a=getenv("P108"))weight108=atof(a);
 if(auto a=getenv("B108"))shift108=atof(a);
 if(auto a=getenv("F108"))pace108=atof(a);
 if(auto a=getenv("C108"))cap108=atof(a);
 if(auto a=getenv("GOAL"))goal=atof(a);
 if(auto a=getenv("SHAPE"))shape=atof(a);
 if(auto a=getenv("CTRL"))controller=atof(a);
 if(auto a=getenv("MAXT"))controlMax=atof(a);
 if(auto a=getenv("RESET"))resetAt=atof(a);
 if(auto a=getenv("CUT"))slackCut=atof(a);
 if(auto a=getenv("SPARSE"))sparseRatio=atof(a);
 if(auto a=getenv("FARK"))farK=atoi(a);
 if(auto a=getenv("EXRATE"))exrate=atof(a);
 if(auto a=getenv("ROAM"))roam=atof(a);
 if(auto a=getenv("WEIGHT"))defectWt=atof(a);
 if(auto a=getenv("NOISE"))startNoise=atof(a);
 if(auto a=getenv("ENDNOISE"))endNoise=atof(a);
 if(auto a=getenv("DEPTH"))depth0=atoi(a);
 if(auto a=getenv("RA"))rrA=atof(a);
 if(auto a=getenv("RB"))rrB=atof(a);
#endif
 copy_n(rowFee,n+1,initial79);copy_n(colFee,n+1,terminal79);
 double next79=begin79,next108=0.;exposure108.reset();
 long long actions=0;double thermostat=1.,restart=resetAt;int resets=0,diag=0;
 while(true){
  double now=elapsed();if(now>=until)break;
  double f=(now-start)/(until-start);
  if(f>next79&&now+.057<until){auction79.update();exposure108.reset();next108=0.;next79+=period79;}
  if(f>=next108){exposure108.update();next108=f+pace108;}
  if(align73)archive73.tick(now,until,f);
  if(f>restart){
   restart+=.065;
   if(st.score()<best-.00005){
    st=ans;for(int j=1;j<=n+1;j++)st.linkPrice(j);resets++;
   }
  }
  if(walks-prev>=256){
   double seen=double(acceptedWalks-actions)/(walks-prev);
   double target=.045+goal*pow(1.-f,.92+.14*freedom);
   thermostat=clamp(thermostat*exp(controller*(target-seen)/(.2+target)),floorControl,controlMax);
   actions=acceptedWalks;prev=walks;
  }
  double g=pow(f,shape);
  double heat=pow(thermostat,coupling)*startNoise*pow(endNoise/startNoise,g);
  double outer=thermostat*rrA*pow(rrB/rrA,g);
#ifdef LOCAL
  if(f*10>diag){
   if(getenv("TRACE"))fprintf(stderr,"T %d %.4f %.5f %.8f %.8f %lld %lld\n",diag,thermostat,outer,best,st.score(),walks,acceptedWalks);
   diag++;
  }
#endif
  for(int rep=0;rep<8;rep++){
   ++walks;
   if((walks&3)==0&&elapsed()>=until)break;
   root=st;
   int h=1+rn(n+1);
   for(int k=1;k<tournament;k++){int x=1+rn(n+1);if(exposure108.root(x)<exposure108.root(h))h=x;}
   int oldU=-1,oldV=-1;double base=st.score(),local=-1e100;
   double w=1.;
   int depth=min(90,depth0);
   double need=base-outer*gate[rnd()&65535]/scaleG;
   int cap=rn(100);cap=cap<10?14:cap<58?29:cap<89?47:cap<98?86:155;
   cap=max(5,int(radiusMult*cap));
   int sx=-1,sy=-1;bool held=false;double oldbest=best;
   for(int t=0;t<depth;t++){
    if(cap>100&&elapsed()>=until)break;
    Hop z;z.level=t;z.double90=!t&&ru()<chance90;
    double slack=sx<0?0.:credit90*min(65.,max(0.,-price[sx][sy]-.4*tax90));
    double bound=(max(need,local)-st.score())*scaleG;
    if(t>0&&bound+price[st.a[h-1]][st.a[h]]>slackCut+heat*2.67+slack){abortCnt++;break;}
    z.sweep(h,oldU,oldV,cap,heat,w,bound-10.-slack);hops++;
    if(!z.act.l&&!z.close.l)break;
    if(z.close.l&&z.close.rank+(st.score()-base)*scaleG>-10&&z.close.afterScore()>base+1e-12){
     if(z.close.d)swapsClosed++;
     z.close.doIt();save();closes++;if(st.score()>local){part=st;local=st.score();}break;
    }
    if(z.close.l&&z.close.rank+(st.score()-need)*scaleG>-10&&z.close.afterScore()>max(need,local)+1e-12&&z.close.afterScore()<base-1e-12){
     State tmp=st;z.close.doIt();part=st;local=st.score();st=tmp;
    }
    bool repay=false;
    if(sx>=0&&z.close.l&&z.close.rank>bound-slack-heat&&(t>=ttl90||ru()<.36)){
     int pos=(sx?st.pos[sx]:0)+1;
     if(pos!=z.close.l&&pos!=z.close.b&&pos!=z.close.h&&pos!=z.close.d){
      unsigned sig=pathKey[t]^signature90(z.close);
      if(!z.seen(sig)){
       z.nextKey=sig;z.act=z.close;repay=true;
      }
     }
    }
    bool merge=false;
    if(!t&&ru()<rate66&&merge66.best(h,span66,heat)&&merge66.rank+bonus66>z.act.rank)merge=merge66.apply(z);
    if(!merge){
     if(!z.act.l)break;
     if(z.act.d)swapsDone++;
     z.act.doIt();
    }
    pathKey[t+1]=z.nextKey;oldU=z.u;oldV=z.v;h=z.next;
    if(!merge&&!t&&z.tx>=0){
     sx=z.tx;sy=z.ty;held=true;parked90++;
    }else if(sx>=0){
     int pos=(sx?st.pos[sx]:0)+1;
     if(repay){h=pos;sx=sy=-1;settled90++;}
     else if(st.a[pos]!=sy||pos==h){sx=sy=-1;}
     else if(ru()<toggle90){
      sx=st.a[h-1];sy=st.a[h];h=pos;swap90++;
     }
     if(t>=ttl90)sx=sy=-1;
    }
#ifdef VERIFY
    assert(h>=1&&h<=n+1);
    if(sx>=0)assert(st.a[(sx?st.pos[sx]:0)+1]==sy);
#endif
    save();if(st.C<=B&&st.score()>local){part=st;local=st.score();}
   }
   if(local>need){st=part;acceptedWalks++;if(local>base)goodWalks++;}
   else st=root;
   if(held){hit90+=local>base;record90+=best>oldbest;}
  }
 }
#ifdef LOCAL
 fprintf(stderr,"blend %lld solve %lld same %lld overflow %lld updated %lld best %lld states %lld edges %lld seconds %.4f extra %.7f\n",tried73,solved73,equal73,overflow73,updated73,best73,states73,arcs73,costTime73,improve73);
 fprintf(stderr,"auction %d %.5f\n",auction79.rounds,auction79.totalTime);
 fprintf(stderr,"hold %lld switches %lld paid %lld wins %lld records %lld\n",parked90,swap90,settled90,hit90,record90);
 fprintf(stderr,"exposure %d elapsed %.4f %.4f gap %.5f\n",exposure108.passes,exposure108.time,rent97.spent,exposure108.total/B);
 fprintf(stderr,"cutoffs %lld\n",abortCnt);
 fprintf(stderr,"avg-flex %.2f sparse %.2f\n",meanFlex,sparseRatio);
 fprintf(stderr,"rejected cycles %lld exchange candidates %lld followed %lld closed %lld\n",returns,swapsTried,swapsDone,swapsClosed);
 fprintf(stderr,"walks %lld accepted %lld helpful %lld hops %lld trials %lld closings %lld records %lld\n",walks,acceptedWalks,goodWalks,hops,trials,closes,imps-oldCount);
#endif
}
// A cost-only rescue engine. Nothing here assumes constraints from an unseen generator.
void densityStart(){
 int link[M]={},first[M]={},dist[M]={};
 for(int x:topo){
  int which=0;for(int y:fr[x])if(!link[y]&&(!which||dist[y]>dist[which]))which=y;
  if(which){link[which]=x;dist[x]=dist[which]+1;}else first[x]=1;
 }
 struct Chunk{int O,P,f,z;};
 Chunk chunks[M],s[M];int num=0;
 for(int x=1;x<=n;x++)if(first[x]){
  int sz=0;
  for(int y=x;y;y=link[y]){
   Chunk w{o[y],p[y],y,y};
   while(sz&&i64(s[sz-1].O)*w.P>i64(s[sz-1].P)*w.O){
    auto &last=s[--sz];w.O+=last.O;w.P+=last.P;w.f=last.f;
   }
   s[sz++]=w;
  }
  for(int k=0;k<sz;k++)chunks[num++]=s[k];
 }
 stable_sort(chunks,chunks+num,[](const Chunk&u,const Chunk&v){return i64(u.O)*v.P<i64(v.O)*u.P;});
 int rank[M],cnt=0;
 for(int i=0;i<num;i++)for(int x=chunks[i].f;;x=link[x]){st.a[++cnt]=x;rank[x]=cnt;if(x==chunks[i].z)break;}
 st.recalc();
 if(st.valid()){save();return;}
 int d[M]={},due[M]={};bool used[M]={};
 for(int i=1;i<=n;i++){d[i]=fr[i].size();due[hi[i]]++;}
 for(int k=1;k<=n;k++){
  int cap=k,usedDue=0;
  for(;cap<=n;cap++)if((usedDue+=due[cap])==cap-k+1)break;
  int y=0;
  for(int i=1;i<=n;i++)if(!used[i]&&!d[i]&&lo[i]<=k&&hi[i]<=cap&&(!y||rank[i]<rank[y]))y=i;
  st.a[k]=y;used[y]=true;due[hi[y]]--;for(int v:to[y])d[v]--;
 }
 st.recalc();save();
}
// DP state = active jobs not yet taken. Job slots are reusable only after expiry.
bool frontier(double until){
 constexpr int K=18;int slots[M]={},at[M][K]={},untilSlot[K]={},appears[M]={},ends[M]={},width=0;
 for(int k=1;k<=n;k++)for(int x=1;x<=n;x++)if(lo[x]==k){
  int c=0;while(c<width&&untilSlot[c]>=k)c++;
  if(c>=K)return false;
  width=max(width,c+1);slots[x]=c;untilSlot[c]=hi[x];
  for(int t=k;t<=hi[x];t++)at[t][c]=x;
  appears[k]|=1<<c;ends[hi[x]]|=1<<c;
 }

 // Overlapping predecessor slots may be reused after that predecessor has expired:
 // compute the active predecessor mask for each layer explicitly.
 int need[M][K]={};
 for(int x=1;x<=n;x++)for(int t=lo[x];t<=hi[x];t++)for(int y:fr[x])if(hi[y]>=t)need[t][slots[x]]|=1<<slots[y];
 int masks=1<<width;constexpr i64 inf=1LL<<61;
 vector<i64> cur(masks,inf),nxt(masks,inf);
 vector<int> a(masks),b(masks),sum(masks),sum2(masks);
 unique_ptr<unsigned char[]> parent(new unsigned char[size_t(masks)*(n+1)]);
 a[0]=appears[1];cur[a[0]]=0;int cnt=1;
 for(int k=1;k<=n;k++){
  int cnt2=0;
  for(int t=0;t<cnt;t++){
   if((t&4095)==0&&elapsed()>until)return false;
   int m=a[t],force=m&ends[k];i64 v=cur[m];cur[m]=inf;
   if(force&(force-1))continue;
   for(int bits=force?force:m;bits;bits&=bits-1){
    int id=__builtin_ctz(bits);if(need[k][id]&m)continue;
    int x=at[k][id],z=(m^(1<<id))|appears[k+1];
    i64 cost=v+i64(sum[m])*p[x];if(cost>=nxt[z])continue;
    if(nxt[z]==inf){b[cnt2++]=z;sum2[z]=sum[m]+o[x];}
    nxt[z]=cost;parent[size_t(k)*masks+z]=id;
   }
  }
  if(!cnt2)return false;
  cnt=cnt2;swap(a,b);swap(sum,sum2);swap(cur,nxt);
 }
 if(cur[0]==inf)return false;
 int z=0;
 for(int k=n;k>=1;k--){int c=parent[size_t(k)*masks+z];st.a[k]=at[k][c];z=(z&~appears[k+1])|(1<<c);}
 st.recalc();if(!st.valid()||st.C!=cur[0]+C0)return false;save();return st.C<=B;
}
// Minimum cross cost of shuffling two fixed subsequences. Bounds on the number
// of B jobs before A_i capture all windows and inter-sequence constraints.
void splitMin(const int color[]){
 int x[M],y[M],nx=0,ny=0,bID[M]={},sp[M]={},so[M]={};
 for(int i=1;i<=n;i++){
  int v=st.a[i];if(color[v]){y[++ny]=v;bID[v]=ny;sp[ny]=sp[ny-1]+p[v];so[ny]=so[ny-1]+o[v];}
  else{x[++nx]=v;}
 }
 if(!nx||!ny)return;
 int mn[M]={},mx[M];fill(mx,mx+nx+2,ny);
 for(int i=1;i<=nx;i++){
  int v=x[i];mn[i]=max(0,lo[v]-i);mx[i]=min(ny,hi[v]-i);
  for(int u:fr[v])if(bID[u])mn[i]=max(mn[i],bID[u]);
  for(int u:to[v])if(bID[u])mx[i]=min(mx[i],bID[u]-1);
 }
 for(int j=1;j<=ny;j++){
  int v=y[j],L=lo[v]-j,H=hi[v]-j;
  if(L>0&&L<=nx)mx[L]=min(mx[L],j-1);
  if(H>=0&&H<nx)mn[H+1]=max(mn[H+1],j);
 }
 for(int i=2;i<=nx;i++)mn[i]=max(mn[i],mn[i-1]);
 for(int i=nx-1;i>=1;i--)mx[i]=min(mx[i],mx[i+1]);
 i64 D[2][M];D[0][0]=0;mn[0]=mx[0]=0;
 static unsigned short back[M][M];
 for(int i=1;i<=nx;i++){
  if(mn[i]>mx[i])return;
  int k=mn[i-1],arg=k,v=x[i];i64 bestV=LLONG_MAX;
  for(int j=mn[i];j<=mx[i];j++){
   for(;k<=j&&k<=mx[i-1];k++)if(D[(i-1)&1][k]<bestV){bestV=D[(i-1)&1][k];arg=k;}
   D[i&1][j]=bestV+i64(p[v])*so[j]-i64(o[v])*sp[j];back[i][j]=arg;
  }
 }
 int j=mn[nx];
 for(int k=j+1;k<=mx[nx];k++)if(D[nx&1][k]<D[nx&1][j])j=k;
 int fill=n,jy=ny;
 for(int i=nx;i>=1;i--){while(jy>j)st.a[fill--]=y[jy--];st.a[fill--]=x[i];j=back[i][j];}
 while(jy>0)st.a[fill--]=y[jy--];
 st.recalc();save();
}
// Extra rescue only. Forced prefix/suffix blocks can be cost-optimized
// independently because their task sets, not just their lengths, are fixed.
void tighten45(){
 int ancestors[M]={};
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)ancestors[j]+=reach[i][j];
 for(int i=1;i<=n;i++){
  lo[i]=max(lo[i],1+ancestors[i]);
  hi[i]=min(hi[i],n-(int)reach[i].count());
 }
 for(int rep=0;rep<8;rep++){
  int due[M]={},from[M]={},left[M]={},right[M]={};
  for(int x:topo)for(int y:to[x])lo[y]=max(lo[y],lo[x]+1);
  for(int t=n-1;t>=0;t--){int x=topo[t];for(int y:to[x])hi[x]=min(hi[x],hi[y]-1);}
  for(int i=1;i<=n;i++){due[hi[i]]++;from[lo[i]]++;}
  int block=1,num=0;
  for(int k=1;k<=n;k++){
   left[k]=block;
   num+=due[k];if(num==k)block=k+1;
  }
  block=n;num=0;
  for(int k=n;k>=1;k--){
   right[k]=block;
   num+=from[k];if(num==n+1-k)block=k-1;
  }
  bool change=false;
  for(int x=1;x<=n;x++){
   int l=lo[x],h=hi[x];
   lo[x]=max(l,left[h]);hi[x]=min(h,right[l]);change|=lo[x]!=l||hi[x]!=h;
  }
  if(!change)break;
 }
}
bool tile45(int left,int right,double until){
 constexpr int W=23;
 int K=right-left+1;
 if(K<2||K>W)return true;
 int node[W],mask[W]={},allowed[W]={},ends[W]={};
 bool room=false;
 for(int i=0;i<K;i++){
  int x=node[i]=st.a[left+i];
  for(int j=0;j<i;j++){
   int y=node[j];
   if(reach[y][x])mask[i]|=1<<j;
   else if(i64(p[x])*o[y]>i64(p[y])*o[x])room=true;
  }
  for(int t=0;t<K;t++)if(lo[x]<=t+left&&hi[x]>=t+left)allowed[t]|=1<<i;
  ends[hi[x]-left]|=1<<i;
 }
 if(!room)return true;
 int a=min(K,12),m=(1<<a)-1,N=1<<K;
 int sum1[4096]={},sum2[2048]={};
 for(int s=1;s<=m;s++)sum1[s]=sum1[s&(s-1)]+o[node[__builtin_ctz(s)]];
 for(int s=1;s<(1<<(K-a));s++)sum2[s]=sum2[s&(s-1)]+o[node[a+__builtin_ctz(s)]];
 const i64 INF=1LL<<61;
 vector<i64> bestCost(N,INF);
 unique_ptr<unsigned char[]> last(new unsigned char[N]);
 bestCost[0]=0;
 for(int s=0;s<N-1;s++){
  if(!(s&32767)&&elapsed()>=until)return false;
  if(bestCost[s]==INF)continue;
  int taken=__builtin_popcount(s),avail=allowed[taken]&~s,forced=ends[taken]&~s;
  if(forced){if(forced&(forced-1))continue;avail&=forced;}
  int prefix=sum1[s&m]+sum2[s>>a];
  for(int b=avail;b;b&=b-1){
   int i=__builtin_ctz(b);if(mask[i]&~s)continue;
   int child=s|(1<<i);
   i64 z=bestCost[s]+i64(prefix)*p[node[i]];
   if(z<bestCost[child]){bestCost[child]=z;last[child]=i;}
  }
 }
 if(bestCost[N-1]==INF)return false;
 int s=N-1;
 for(int j=right;j>=left;j--){int idx=last[s];st.a[j]=node[idx];s^=1<<idx;}
 st.recalc();save();return true;
}
void rescue45(double until){
 st=low;
 for(int l=1;l<=n&&minC>B;){
  int r=l;
  for(int k=l;k<=r;k++)r=max(r,hi[st.a[k]]);
  if(elapsed()>=until||!tile45(l,r,until))break;
  l=r+1;
 }
}

void rescueCost(){
 densityStart();if(minC<=B)return;
 tighten45();
 if(frontier(.58*LIMIT))return;
 rescue45(.61*LIMIT);if(minC<=B)return;
 st=low;
 int color[M]={};
 for(int rep=0;rep<4500&&minC>B&&elapsed()<.55*LIMIT;rep++){
  if(!((rep+1)%50))st=low;
  int style=rep%6,block=1+rn(max(1,n/2)),cut=1+rn(n-1);
  double u=ru();int last=rn(2);
  for(int i=1;i<=n;i++){
   int v=st.a[i];
   if(style==0)color[v]=(i<=cut);
   else if(style==1)color[v]=rn(2);
   else if(style==2)color[v]=((i+cut)/block)&1;
   else if(style==3){if(rn(6)==0)last^=1;color[v]=last;}
   else if(style==4)color[v]=(p[v]*5.0/(o[v]+5.0*p[v])>u);
   else color[v]=fr[v].empty()||rn(12)==0?rn(2):color[fr[v][rn(fr[v].size())]];
  }
  splitMin(color);
 }
}

void solve(){
 buildA(max(1.,Q*.001+(n-1)*84.),true);
 for(int t=0;t<5;t++){
  construct(t);if(t<=1||st.C>B)costPolish();
  if(elapsed()>.08*LIMIT)break;
 }
 if(n<=9){
  sort(st.a+1,st.a+n+1);
  do{st.recalc();if(st.C<=B&&st.valid())save();}while(next_permutation(st.a+1,st.a+n+1));
  return;
 }
 if(minC>B)rescueCost();
 if(minC>B){st=low;anneal(LIMIT*.68,true);if(minC>B){st=low;costPolish();anneal(LIMIT,true);}}
 if(best< -1e99)return;
 st=ans;

#ifdef LOCAL
 if(auto a=getenv("WARM"))warm=atof(a);
 if(auto a=getenv("W125"))width125=clamp(atoi(a),1,176);
 if(auto a=getenv("P125"))pass125=clamp(atoi(a),1,8);
 if(auto a=getenv("C125"))branches125=clamp(atoi(a),1,12);
 if(auto a=getenv("N125"))temp125=atof(a);
 if(auto a=getenv("R125"))ratio125=atof(a);
 if(auto a=getenv("F125"))fraction125=atof(a);
 if(auto a=getenv("K125"))keep125=atof(a);
#endif
 if(n>=20&&elapsed()<LIMIT*.18)front125.build(elapsed()+fraction125*LIMIT);
#ifdef LOCAL
 fprintf(stderr,"front %d finished %d better %d truncated %d level %d nodes %lld arcs %lld gain %.7f cost %.6f best %.8f\n",front125.attempts,front125.finished,front125.accepted,front125.cut,front125.layer,front125.nodes,front125.arcs,front125.delta,front125.total,best);
#endif
 heatBath(elapsed()+(LIMIT-elapsed())*warm*keep125);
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
