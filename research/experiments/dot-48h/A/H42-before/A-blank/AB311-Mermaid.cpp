// AB311 Mermaid: consistency-priced scheduling and moving-block vacancy paths.
#pragma GCC optimize("O3")
#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <limits>
#include <numeric>
#include <vector>
#include <utility>
using namespace std;
using ll=long long;
using U=uint64_t;
constexpr int N=504,W=1024,NB=8;
constexpr ll INF=ll(1)<<59;
constexpr double LIMIT=4.365;
static inline double sec(){return double(clock())/CLOCKS_PER_SEC;}
U seed=1234567891024321ULL;
inline U rng(){seed^=seed<<7;seed^=seed>>9;return seed^=seed<<8;}
inline int rnd(int n){return (uint64_t(uint32_t(rng()))*uint32_t(n))>>32;}
inline double rf(){return uint32_t(rng())*0x1p-32;}
char buf[1<<16]; int bp,bn;
inline int ch(){
 if(bp>=bn){bn=fread(buf,1,sizeof(buf),stdin); bp=0; if(!bn)return -1;}
 return buf[bp++];
}
inline ll readnum(int f=0){
 int c=ch(); while(c<=32&&c!=-1)c=ch();
 ll x=0; while(c>='0'&&c<='9'){x=10*x+c-'0';c=ch();}
 if(c=='.'){c=ch();while(c>='0'&&c<='9'){if(f>0){x=10*x+c-'0';--f;}c=ch();}}
 while(f-->0)x*=10;
 return x;
}
int n,L0,l[N],r[N],p[N],o[N],S[N][N],R[N][N],Q;
ll B,C0;
vector<int> child[N],parent[N];
bitset<N> post[N],pre[N];
int topo[N],cheapest[N],best[N];
ll cheap=INF, bestcost=INF;
double high=-1e100,scale;
inline double value(ll c,int g,int e){return (g?log(double(g)):-1e90)-double(c)/B-.000002*e;}
ll fullcost(const int *a,int &g,int &e){
 ll c=C0,w=0;g=Q;e=0;
 for(int t=0;t<n;++t){int v=a[t];c+=w*p[v];w+=o[v];if(t){g+=S[a[t-1]][v];e+=R[a[t-1]][v];}}
 return c;
}
bool legal(const int *a){
 int at[N];fill_n(at,n,-1);
 for(int t=0;t<n;t++){int v=a[t];if(v<0||v>=n||at[v]!=-1||t<l[v]||t>r[v])return false;at[v]=t;}
 for(int i=0;i<n;i++)for(int j:child[i])if(at[i]>=at[j])return false;
 return true;
}
void storeword(const int *a,ll c,int g,int e){
 double s=(c<=B? value(c,g,e) : -1e101);
 if(c>=cheap && s<=high)return;
 if(!legal(a))return;
 int gg,ee; ll cc=fullcost(a,gg,ee);
 if(cc<cheap){cheap=cc;copy_n(a,n,cheapest);}
 if(cc<=B){
  s=value(cc,gg,ee);
  if(s>high){bestcost=cc;high=s;copy_n(a,n,best);}
 }
}
void keep(const int *a){int g,e;ll c=fullcost(a,g,e);storeword(a,c,g,e);}
void read(){
 n=readnum();L0=readnum();B=readnum();
 for(int i=0;i<n;i++){Q+=readnum(3);o[i]=readnum();p[i]=readnum();ll q=readnum();C0+=ll(p[i])*L0+q*o[i];}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)S[i][j]=readnum(3);
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)R[i][j]=readnum(3);
 int m=readnum();
 for(int a=0;a<m;a++){int i=readnum()-1,j=readnum()-1;child[i].push_back(j);parent[j].push_back(i);post[i].set(j);}
 for(int i=0;i<n;i++){l[i]=readnum()-1;r[i]=readnum()-1;}
 scale=max(1.0,.001*Q+93.0*(n-1));
 seed^=B*97129ULL+Q*65537ULL;seed|=1;
}
void transitive(){
 for(int k=0;k<n;k++)for(int i=0;i<n;i++)if(post[i][k])post[i]|=post[k];
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(post[i][j])pre[j].set(i);
}
void prepare(){
 transitive();
 for(int z=0;z<3;z++){
  iota(topo,topo+n,0);
  sort(topo,topo+n,[](int a,int b){return pre[a].count()<pre[b].count();});
  for(int t=0;t<n;t++){
   int i=topo[t];l[i]=max(l[i],int(pre[i].count()));
   for(int j=0;j<n;j++)if(post[i][j])l[j]=max(l[j],l[i]+1);
  }
  for(int t=n;t--;){
   int i=topo[t];r[i]=min(r[i],n-1-int(post[i].count()));
   for(int j=0;j<n;j++)if(pre[i][j])r[j]=min(r[j],r[i]-1);
  }
  if(z<2){
   for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(r[i]<l[j])post[i].set(j);
   transitive();
  }
 }
 // EDF after precedence propagation; an earliest ready deadline preserves interval matchability.
 int rem[N];bool used[N]={};
 for(int i=0;i<n;i++)rem[i]=parent[i].size();
 for(int t=0;t<n;t++){
  int x=-1;
  for(int i=0;i<n;i++)if(!used[i]&&!rem[i]&&l[i]<=t){
   if(x<0||r[i]<r[x]||(r[i]==r[x]&&ll(o[i])*p[x]<ll(o[x])*p[i]))x=i;
  }
  if(x<0)return;
  topo[t]=x;used[x]=true;
  for(int y:child[x])--rem[y];
 }
 keep(topo);
}
void tiny(){
 if(n>18)return;
 int M=1<<n,req[N]={};
 for(int i=0;i<n;i++)for(int j:parent[i])req[i]|=1<<j;
 vector<ll>dp(M,INF); vector<int>sum(M),at(M);
 dp[0]=C0;
 for(int m=0;m<M;m++){
  if(m)sum[m]=sum[m&(m-1)]+o[__builtin_ctz(unsigned(m))];
  if(dp[m]>=INF)continue;
  int t=__builtin_popcount(unsigned(m));
  for(int z=(M-1)^m;z;z&=z-1){
   int i=__builtin_ctz(unsigned(z));if((req[i]&~m)||t<l[i]||t>r[i])continue;
   ll c=dp[m]+ll(p[i])*sum[m];int u=m+(1<<i);if(c<dp[u])dp[u]=c,at[u]=i;
  }
 }
 if(dp[M-1]<INF){int a[N],s=M-1;for(int t=n;t--;){a[t]=at[s];s^=1<<a[t];}keep(a);}
}
int matchR[N],nxt[N],tag[N],nc,cc[N],ix[N];
vector<int>cs[N],links[N];
bool aug(int x,int t){
 for(int y:links[x])if(tag[y]!=t){
  tag[y]=t;
  if(matchR[y]<0||aug(matchR[y],t)){matchR[y]=x;return true;}
 }
 return false;
}
ll ff[N],flo[N],fin[N],through[N],dff[N],out0[N],base;
alignas(64) ll D[N][N],DT[N][N];
void chains(){
 fill_n(matchR,n,-1);fill_n(nxt,n,-1);
 for(int i=0;i<n;i++)for(int k=0;k<n;k++)if(post[i][topo[k]])links[i].push_back(topo[k]);
 for(int i=n;i--;)aug(topo[i],i+1);
 for(int i=0;i<n;i++)if(matchR[i]>=0)nxt[matchR[i]]=i;
 for(int i=0;i<n;i++)if(matchR[i]<0){
  for(int x=i;x>=0;x=nxt[x]){cc[x]=nc;ix[x]=cs[nc].size();cs[nc].push_back(x);}
  ++nc;
 }
 struct Pool{int left,right; ll P,O;} pool[N];
 for(int c=0;c<nc;c++){
  int k=0;
  for(int j=0;j<(int)cs[c].size();j++){
   int i=cs[c][j];pool[k++]={j,j,p[i],o[i]};
   while(k>=2){
    Pool &a=pool[k-2],&b=pool[k-1]; if(a.O*b.P<=b.O*a.P)break;
    a.O+=b.O;a.P+=b.P;a.right=b.right;--k;
   }
  }
  for(int a=0;a<k;a++){
   ll P=0,O=0;
   for(int j=pool[a].left;j<pool[a].right;j++){
    int x=cs[c][j];P+=p[x];O+=o[x];ff[x]=max(0LL,(O*pool[a].P-P*pool[a].O)/pool[a].P);
   }
  }
 }
}
// Transfer integer output along mandatory chains. Only nonmandatory inversions
// and interruptions of the transfer intervals remain to be paid.
ll pressure(int a){
 fill_n(fin,n,0LL);fill_n(through,n,0LL);
 for(int i=0;i<n;i++){
  flo[i]=ff[i]*a/4;
  if(flo[i]){
   int j=nxt[i];fin[j]=flo[i];
   for(int z=0;z<n;z++)if(post[i][z]&&post[z][j])through[z]+=flo[i];
  }
 }
 for(int i=0;i<n;i++)dff[i]=flo[i]-fin[i];
 for(int i=0;i<n;i++){
  out0[i]=0;
  for(int j=0;j<n;j++){
   ll k=post[i][j]||post[j][i]?0:max(0LL,(o[i]-dff[i])*p[j]-(o[j]-dff[j])*p[i]);
   out0[i]+=k;D[i][j]=DT[j][i]=k;
  }
 }
 int dummy,ee; ll lb=fullcost(topo,dummy,ee),A=0;
 for(int t=0;t<n;t++){
  int i=topo[t];lb-=p[i]*(A-fin[i]-through[i]);A+=dff[i];
  for(int z=t+1;z<n;z++)lb-=D[i][topo[z]];
 }
 return lb;
}
void usepressure(){
 ll mx=-INF;int w=0;
 for(int a:{0,2,3,4}){ll v=pressure(a);if(v>=mx)mx=v,w=a;}
 base=pressure(w);
}
int loC[N][N],hiC[N][N],beg[N];
alignas(64) ll fu[N][N*2],fv[N][N*2],ca[N*2];
ll floor2[N][N],cutDual[N][N],assignCost;
bool arc[N][N];
double adjQ[N][N],dualQ[N][N];
int outList[N][N],inList[N][N],ol[N],il[N];
void edges(){
 int b=0;
 for(int c=0;c<nc;c++){
  beg[c]=b;
  int h=cs[c].size();
  ca[b]=0;for(int j=0;j<h;j++)ca[b+j+1]=ca[b+j]+dff[cs[c][j]];
  for(int v=0;v<n;v++){
   loC[v][c]=0;hiC[v][c]=h;fu[v][b+h]=0;fv[v][b]=0;
   for(int j=0;j<h;j++){
    int z=cs[c][j];fv[v][b+j+1]=fv[v][b+j]+D[z][v];
    if(post[z][v])loC[v][c]=j+1;
    if(z==v||post[v][z])hiC[v][c]=min(hiC[v][c],j);
   }
   for(int j=h;j--;)fu[v][b+j]=fu[v][b+j+1]+D[v][cs[c][j]];
  }
  b+=h+1;
 }
 for(int i=0;i<n;i++){
  arc[n][i]=(l[i]==0);arc[i][n]=(r[i]==n-1);
  for(int j=0;j<n;j++){
   if(i==j||post[j][i])continue;
   int L=max(l[i],l[j]-1),H=min(r[i],r[j]-1);
   if(L>H)continue;
   // With i,j consecutive let S be everything before i. z_ij=U_i+V_j+g_i+g_j
   // is affine in 1_S. Minimize it over independent admissible chain cuts.
   ll z=D[i][j]+p[j]*dff[i]-p[i]*(fin[i]+through[i])-p[j]*(fin[j]+through[j]);
   int lc=0,hc=0;bool ok=true;
   for(int c=0;c<nc;c++){
    int lo=max(loC[i][c],loC[j][c]-int(cc[i]==c&&post[i][j])),hi=min(hiC[i][c],hiC[j][c]);
    if(lo>hi){ok=false;break;}
    lc+=lo;hc+=hi;
    int s=beg[c]+lo,e=beg[c]+hi;
    ll m=fu[i][s]+fv[j][s]+(p[i]+p[j])*ca[s];
    for(int k=s+1;k<=e;k++)m=min(m,fu[i][k]+fv[j][k]+(p[i]+p[j])*ca[k]);
    z+=m;
   }
   if(!ok||lc>H||hc<L)continue;
   floor2[i][j]=max(0LL,z);arc[i][j]=true;
   adjQ[i][j]=-.001*S[i][j]+scale*(.000002*R[i][j]);
  }
 }
}
// Integer assignment on doubled fee floors is a hard bound. The separate
// floating objective assignment is only a ranking aid.
template<class T> bool assignDual(T (&mat)[N][N],T (&dual)[N][N],int *mate=nullptr){
 const T inf=std::numeric_limits<T>::max()/T(8);
 int C=n+1;T u[N]={},v[N]={},d[N];int match[N]={},from[N]; bool seen[N];
 for(int row=1;row<=C;row++){
  match[0]=row;int k=0;
  fill_n(d,C+1,inf);fill_n(seen,C+1,false);
  do{
   seen[k]=true;int i=match[k],q=-1;T add=inf;
   for(int j=1;j<=C;j++)if(!seen[j]){
    if(arc[i-1][j-1]){
     T x=mat[i-1][j-1]-u[i]-v[j];if(x<d[j])d[j]=x,from[j]=k;
    }
    if(d[j]<add)add=d[j],q=j;
   }
   if(q<0)return false;
   for(int j=0;j<=C;j++){if(seen[j]){u[match[j]]+=add;v[j]-=add;}else if(d[j]!=inf)d[j]-=add;}
   k=q;
  }while(match[k]);
  do{int h=from[k];match[k]=match[h];k=h;}while(k);
 }
 if(mate)for(int j=1;j<=C;j++)mate[match[j]-1]=j-1;
 for(int i=0;i<C;i++)for(int j=0;j<C;j++)dual[i][j]=u[i+1]+v[j+1];
 return true;
}

// Prefix consistency diffusion. Each cost table is for a single chain;
// the frontier just before i is the same for its incoming and outgoing edge.
double jumpH[N][N],shock[N][N];
static inline pair<int,int> interval(int i,int j,int c){
 return {max(loC[i][c],loC[j][c]-int(cc[i]==c&&post[i][j])),min(hiC[i][c],hiC[j][c])};
}
inline ll term(int i,int j,int b){return fu[i][b]+fv[j][b]+(p[i]+p[j])*ca[b];}
void diffuse(double (&mat)[N][N],const int *mate){
 static double H[N][N*2],mm[N][N],dd[N][N];
 int prev[N];for(int i=0;i<=n;i++)prev[mate[i]]=i;
 double imp[N]={},total[N]={},fee=scale*.5/B;
 for(int i=0;i<n;i++){
  int a=prev[i],b=mate[i];
  for(int c=0;c<nc;c++){
   int len=cs[c].size(),s=beg[c];
   double X[N],Y[N];constexpr double oo=1e50;
   fill_n(X,len+1,oo);fill_n(Y,len+1,oo);
   if(a==n)X[0]=0;
   else{
    auto [lo,hi]=interval(a,i,c);ll mn=INF;
    for(int t=lo;t<=hi;t++)mn=min(mn,term(a,i,s+t));
    for(int t=lo;t<=hi;t++)X[t+(cc[a]==c)]=fee*(term(a,i,s+t)-mn);
   }
   if(b==n)Y[len-(cc[i]==c)]=0;
   else{
    auto [lo,hi]=interval(i,b,c);ll mn=INF;
    for(int t=lo;t<=hi;t++)mn=min(mn,term(i,b,s+t));
    for(int t=lo;t<=hi;t++)Y[t]=fee*(term(i,b,s+t)-mn);
   }
   double g=11.0;
   for(int t=0;t<=len;t++)g=min(g,X[t]+Y[t]);
   if(g>1e-10){
    imp[c]+=g;total[i]+=g;
    for(int t=0;t<=len;t++)H[i][s+t]=.25*(min(g,X[t])-min(g,Y[t]));
   }
  }
 }
 int mass=0;vector<int> option(nc),active;
 iota(option.begin(),option.end(),0);
 sort(option.begin(),option.end(),[&](int a,int b){return imp[a]/(cs[a].size()+2)>imp[b]/(cs[b].size()+2);});
 for(int c:option)if(imp[c]>1e-8){
  int h=cs[c].size()+1;
  if(!mass||mass+h<=270){active.push_back(c);mass+=h;}
 }
 if(active.empty()||sec()>1.55||(bestcost>B&&sec()>.67))return;
 for(int i=0;i<n;i++)for(int c:active){
  int s=beg[c],len=cs[c].size();
  double v=H[i][s],f=min(1.,32./(total[i]+1e-8));
  for(int t=0;t<=len;t++)H[i][s+t]=(H[i][s+t]-v)*f;
 }
 for(int i=0;i<=n;i++){
  if(!(i&15)&&sec()>1.85)return;
  for(int j=0;j<=n;j++)if(arc[i][j]){
   double x=mat[i][j];
   if(j==n){
    for(int c:active)x+=H[i][beg[c]+int(cs[c].size())-(cc[i]==c)];
   }else if(i!=n){
    for(int c:active){
     auto [lo,hi]=interval(i,j,c);int s=beg[c]+lo,e=beg[c]+hi,h=(cc[i]==c);
     ll old=term(i,j,s);double newer=fee*old+H[i][s]-H[j][s+h];
     for(int q=s+1;q<=e;q++){
      ll y=term(i,j,q);old=min(old,y);newer=min(newer,fee*y+H[i][q]-H[j][q+h]);
     }
     x+=newer-fee*old;
    }
   }
   mm[i][j]=x;
  }
 }
 if(!assignDual(mm,dd))return;
 double delta=0;for(int i=0;i<=n;i++)delta+=dd[i][i]-dualQ[i][i];
 double f=1./(1.+max(0.,-delta)/(.23*n));
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
  if(arc[i][j])mat[i][j]+=f*(mm[i][j]-mat[i][j]);
  dualQ[i][j]+=f*(dd[i][j]-dualQ[i][j]);
 }
 for(int c:active)for(int t=0;t<int(cs[c].size());t++){
  int x=cs[c][t],b=beg[c]+t;
  for(int i=0;i<n;i++)jumpH[x][i]=f*(H[i][b+1]-H[i][b]);
 }
}
bool prices(){
 static double mat[N][N];
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)if(arc[i][j])mat[i][j]=adjQ[i][j]+scale*.5/B*floor2[i][j];
 int mate[N];
 if(!assignDual(floor2,cutDual)||!assignDual(mat,dualQ,mate))return false;
 diffuse(mat,mate);
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
  shock[i][j]=.001*S[i][j]-scale*.000002*R[i][j]+.84*dualQ[i][j]-(arc[i][j]?0:8);
 }
 assignCost=0;for(int i=0;i<=n;i++)assignCost+=cutDual[i][i];
 for(int i=0;i<n;i++){
  for(int j=0;j<n;j++)if(arc[i][j])outList[i][ol[i]++]=j;
  for(int j=0;j<n;j++)if(arc[j][i])inList[i][il[i]++]=j;
  sort(outList[i],outList[i]+ol[i],[&](int a,int b){return mat[i][a]-.73*dualQ[i][a]<mat[i][b]-.73*dualQ[i][b];});
  sort(inList[i],inList[i]+il[i],[&](int a,int b){return mat[a][i]-.73*dualQ[a][i]<mat[b][i]-.73*dualQ[b][i];});
 }
 return true;
}

struct Mask{
 U a[NB];
 inline void put(int x){a[x>>6]|=U(1)<<(x&63);}
 inline void del(int x){a[x>>6]&=~(U(1)<<(x&63));}
};
struct Info{
 ll active,locked,front,tail,dualc;
 double loss;
 U hash;
 int last,gain,risk;
};
struct State{
 Info v;
 Mask ready;
 unsigned short rem[N],hist[N];
 alignas(64) ll u[N],vprice[N];
 alignas(64) double potential[N];
};
struct Option{
 double key;
 int from,x;
 Info v;
 bool operator<(const Option &b)const{return key<b.key;}
};
State plane[2][W];
Mask releaseAt[N],doneBy[N];
int due[N],eventR[N],en,anchorAt[N],anchorNext[N];
pair<short,short> backLink[N][W];
U label[N],idLast[N],visited[16384],setHash[16384];
int stamp[16384],stampSet[16384],limitSet[16384],epoch;
vector<Option> job;
void makeCalendar(int band){
 en=0; bool event[N]={};
 for(int i=0;i<n;i++){
  releaseAt[i]={};doneBy[i]={};
  if(bestcost<=B){anchorAt[best[i]]=i;anchorNext[best[i]]=i+1<n?best[i+1]:n;}
 }
 for(int i=0;i<n;i++){
  int a=l[i],b=r[i];
  if(band>0&&bestcost<=B)a=max(a,anchorAt[i]-band), b=min(b,anchorAt[i]+band);
  due[i]=b;event[b]=true;
  for(int t=a;t<n;t++)releaseAt[t].put(i);
  for(int t=b;t<n;t++)doneBy[t].put(i);
 }
 for(int t=0;t<n;t++)if(event[t])eventR[en++]=t;
}
inline int sat(State &x,int t){
 int z=0;
 for(int k=0;k<en;k++){int h=eventR[k];if(h<t)continue;z+=x.hist[h];if(z>=h-t+1)return h;}
 return n-1;
}
inline void extend(State &b,const State &a,const Option &opt){
 int x=opt.x;
 b.v=opt.v;b.ready=a.ready;b.ready.del(x);
 memcpy(b.rem,a.rem,sizeof(unsigned short)*n);memcpy(b.hist,a.hist,sizeof(unsigned short)*n);
 --b.hist[due[x]];for(int y:child[x])if(!--b.rem[y])b.ready.put(y);
 for(int y=0;y<n;y++){
  b.u[y]=a.u[y]-DT[x][y];b.vprice[y]=a.vprice[y]+D[x][y];b.potential[y]=a.potential[y]+jumpH[x][y];
 }
}
inline bool unseen(U h,U t,int cap){
 int q=int((t^(t>>32))&16383);
 while(stamp[q]==epoch){if(visited[q]==t)return false;q=(q+1)&16383;}
 if(cap>1){
  int a=int((h^(h>>32))&16383);
  while(stampSet[a]==epoch&&setHash[a]!=h)a=(a+1)&16383;
  if(stampSet[a]!=epoch)stampSet[a]=epoch,setHash[a]=h,limitSet[a]=0;
  if(limitSet[a]>=cap)return false;
  ++limitSet[a];
 }
 stamp[q]=epoch;visited[q]=t;return true;
}
// style 0: pure fee, style 1: primal/dual score, style 2: tighter cost, style 3: re-open an incumbent.
int beam(int width,int style,bool guard,double deadline,int band=0,double noise=0){
 if(sec()>deadline)return -1;
 makeCalendar(band);State *a=plane[0],*b=plane[1];
 a[0].v={};a[0].v.last=n;a[0].v.gain=Q;
 a[0].ready={};fill_n(a[0].hist,n,0);
 for(int i=0;i<n;i++){
  a[0].rem[i]=parent[i].size();if(!a[0].rem[i])a[0].ready.put(i);
  a[0].hist[due[i]]++;a[0].u[i]=out0[i];a[0].vprice[i]=0;a[0].potential[i]=0;
 }
 const double fee=scale*.5/B;
 const ll room=B-base;
 int z=1,peak=1;
 for(int t=0;t<n;t++){
  job.clear();int per=max(style?9:18,2*width/z);
  for(int k=0;k<z;k++){
   if(!(k&63)&&sec()>deadline)return -1;
   auto &s=a[k];const Info &cur=s.v;int i=cur.last;
   int d=sat(s,t),first=job.size();
   for(int h=0;h<(n+63)/64;h++){
    U choices=s.ready.a[h]&releaseAt[t].a[h]&doneBy[d].a[h];
    for(;choices;choices&=choices-1){
     int x=h*64+__builtin_ctzll(choices);
     if(!arc[i][x])continue;
     ll g=p[x]*(cur.active-fin[x]-through[x]);
     ll end=s.u[x]+g,front=cur.front+s.u[x]-s.vprice[x];
     ll locked=cur.locked+end;
     ll seam=cur.tail+s.vprice[x]+g;
     ll dc=cur.dualc+seam-cutDual[i][x];
     if(guard&&(locked>room||dc+assignCost>2*room))continue;
     double loss=cur.loss+(adjQ[i][x]-dualQ[i][x])+fee*seam;
     ll act=cur.active+dff[x];
     double key;
     if(!style){
      key=double(locked)+.05*front+noise*rf()*(double(locked)/(t+1)+1);
     }else{
      key=loss-s.potential[x]+fee*(.84*end+.16*front)+noise*rf();
      if(style==2)key+=fee*(.65*dc+.4*front+.15*end);
      if(style==3&&i!=n&&x==anchorNext[i])key-=.8;
     }
     Info v={act,locked,front,end,dc,loss,cur.hash^label[x],x,cur.gain+S[i][x],cur.risk+R[i][x]};
     job.push_back({key,k,x,v});
    }
   }
   if(int(job.size())-first>per){
    auto left=job.begin()+first;nth_element(left,left+per,job.end());job.resize(first+per);
   }
  }
  if(job.empty())return 0;
  int target=min(int(job.size()),width*(style?6:9));
  if(target<(int)job.size())nth_element(job.begin(),job.begin()+target,job.end());
  sort(job.begin(),job.begin()+target);
  int got=0; ++epoch;
  for(int j=0;j<target&&got<width;j++){
   auto &op=job[j];U h=op.v.hash;
   if(!unseen(h,style?h^idLast[op.x]:h,style?(band?8:5):1))continue;
   backLink[t][got]={short(op.from),short(op.x)};
   extend(b[got],a[op.from],op);
   ++got;
  }
  if(!got)return 0;
  peak=max(peak,got);z=got;swap(a,b);
 }
 int word[N];
 for(int k=0;k<z;k++){
  Info &v=a[k].v;ll c=base+v.locked;
  if(c>=cheap&&(c>B||value(c,v.gain,v.risk)<=high))continue;
  int j=k;
  for(int t=n;t--;){auto prev=backLink[t][j];word[t]=prev.second;j=prev.first;}
  keep(word);
 }
 return peak;
}

namespace refine {
int a[N],pos[N],P[N],O[N],eg,er,mark[N]; ll ec;
double temp,neglog[65536],costUnit;
inline void rebuild(int x,int y){
 for(int k=x;k<y;k++){int v=a[k];pos[v]=k;P[k+1]=P[k]+p[v];O[k+1]=O[k]+o[v];}
}
void start(){
 copy_n(bestcost<=B?best:cheapest,n,a);
 rebuild(0,n);ec=fullcost(a,eg,er);
}
inline bool accept(ll dc,int dg,int de){
 if(ec>B)return dc<=0||dc<=neglog[uint16_t(rng())]*temp*costUnit;
 if(ec+dc>B)return false;
 double f=dc/double(B)+.000002*de;
 double bound=dg-eg*f;
 if(bound<0&&bound<-temp*neglog[uint16_t(rng())]*1000.0)return false;
 if(dg<0&&eg+dg<=0)return false;
 return true;
}
inline void save(ll dc,int dg,int de){
 ec+=dc;eg+=dg;er+=de;
 if(ec<cheap||(ec<=B&&value(ec,eg,er)>high))storeword(a,ec,eg,er);
}
inline int side(int x){return unsigned(x)<unsigned(n)?a[x]:n;}
inline int change3(int q[][N],int f,int u,int v,int w,int x,int t){
 return q[f][w]+q[x][u]+q[v][t]-q[f][u]-q[v][w]-q[x][t];
}
bool rotateAt(int x,int y,int z){
 if(x>=y||y>=z)return false;
 int u=a[x],v=a[y-1],w=a[y],b=a[z-1],A=y-x,H=z-y;
 if(x<l[w]||z-1>r[v]||x+H>r[u]||x+H-1<l[b])return false;
 ll dc=ll(O[z]-O[y])*(P[y]-P[x])-ll(O[y]-O[x])*(P[z]-P[y]);
 int left=side(x-1),right=side(z);
 int dg=change3(S,left,u,v,w,b,right),de=change3(R,left,u,v,w,b,right);
 if(!accept(dc,dg,de))return false;
 for(int k=x;k<y;k++)if(k+H>r[a[k]])return false;
 for(int k=y;k<z;k++)if(k-A<l[a[k]])return false;
 if(A<=H){
  for(int k=x;k<y;k++)for(int j:child[a[k]])if(y<=pos[j]&&pos[j]<z)return false;
 }else{
  for(int k=y;k<z;k++)for(int j:parent[a[k]])if(x<=pos[j]&&pos[j]<y)return false;
 }
 rotate(a+x,a+y,a+z);
 rebuild(x,z);save(dc,dg,de);return true;
}
inline int change4(int q[][N],int x,int y){
 int u=a[x],v=a[y],L=side(x-1),M=a[x+1],H=a[y-1],T=side(y+1);
 return q[L][v]+q[v][M]+q[H][u]+q[u][T]-q[L][u]-q[u][M]-q[H][v]-q[v][T];
}
bool exchange(int x,int y){
 if(x>y)swap(x,y);
 if(x==y)return false;
 if(x+1==y)return rotateAt(x,y,y+1);
 int u=a[x],v=a[y];if(x<l[v]||y>r[u])return false;
 ll dc=ll(o[v]-o[u])*(P[y]-P[x+1])+ll(p[u]-p[v])*(O[y]-O[x+1])+ll(o[v])*p[u]-ll(o[u])*p[v];
 int dg=change4(S,x,y),de=change4(R,x,y);
 if(!accept(dc,dg,de))return false;
 for(int j:child[u])if(pos[j]<=y)return false;
 for(int j:parent[v])if(pos[j]>=x)return false;
 swap(a[x],a[y]);pos[v]=x;pos[u]=y;
 int dp=p[v]-p[u],dd=o[v]-o[u];
 for(int t=x+1;t<=y;t++){P[t]+=dp;O[t]+=dd;}
 save(dc,dg,de);return true;
}
inline int sample(int i,bool out){
 int count=out?ol[i]:il[i];
 if(!count)return -1;
 int roll=rnd(16),m=min(count,roll<6?5:roll<11?18:roll<14?56:count);
 return out?outList[i][rnd(m)]:inList[i][rnd(m)];
}
inline bool fits(int v,int hole){
 if(hole<l[v]||hole>r[v])return false;
 for(int y:parent[v])if(pos[y]>=hole)return false;
 for(int y:child[v])if(pos[y]>=0&&pos[y]<=hole)return false;
 return true;
}
inline int near(int i){
 int k=rnd(16),d=k<5?3:k<10?11:k<14?39:n;
 int low=max(0,i-d),high=min(n-1,i+d);
 return low+rnd(high-low+1);
}
// Move a single vacancy along a cycle. The temporarily absent job is the
// only vertex ignored when testing precedences; closing rechecks its edges.
bool cycleMove(int hole){
 int s[20],old[20],cnt=1,depth=3+rnd(8);
 int root=a[hole];s[0]=hole;old[0]=root;mark[hole]=1;pos[root]=-1;
 while(cnt<depth){
  if(cnt>=3&&rnd(4)&&fits(root,hole))break;
  int z=-1;
  for(int tries=0;tries<7;tries++){
   int v;
   if(tries<4){
    bool out=hole>0&&(hole+1>=n||rnd(2));
    v=sample(out?a[hole-1]:a[hole+1],out);
    if(v<0)continue;
   }else v=a[near(hole)];
   if(pos[v]<0||mark[pos[v]]||!fits(v,hole))continue;
   z=v;break;
  }
  if(z<0)break;
  int k=pos[z];a[hole]=z;pos[z]=hole;hole=k;
  s[cnt]=k;old[cnt]=z;++cnt;mark[k]=cnt;
 }
 bool ok=cnt>=3&&fits(root,hole);
 int lo=n,hi=-1; ll dc=0;int dg=0,de=0;
 if(ok){
  a[hole]=root;pos[root]=hole;
  for(int k=0;k<cnt;k++){
   int t=s[k],u=old[k],v=a[t];lo=min(lo,t);hi=max(hi,t);
   dc+=ll(o[v]-o[u])*(P[n]-P[t+1])+ll(p[v]-p[u])*O[t];
   for(int h=0;h<cnt;h++)if(s[h]<t)dc+=ll(o[a[s[h]]]-o[old[h]])*(p[v]-p[u]);
   int pr=side(t-1),pr0=(t>0&&mark[t-1])?old[mark[t-1]-1]:pr;
   dg+=S[pr][v]-S[pr0][u];de+=R[pr][v]-R[pr0][u];
   if(t+1<n&&!mark[t+1]){int w=a[t+1];dg+=S[v][w]-S[u][w];de+=R[v][w]-R[u][w];}
  }
  ok=accept(dc,dg,de);
 }
 for(int k=0;k<cnt;k++){
  mark[s[k]]=0;
  if(!ok){a[s[k]]=old[k];pos[old[k]]=s[k];}
 }
 if(ok){rebuild(lo,hi+1);save(dc,dg,de);}
 return ok;
}
inline int hot(){
 int i=rnd(n-1);
 if(rnd(3)==0)return i;
 double q=adjQ[a[i]][a[i+1]]-dualQ[a[i]][a[i+1]];
 for(int k=0;k<2;k++){
  int j=rnd(n-1);double v=adjQ[a[j]][a[j+1]]-dualQ[a[j]][a[j+1]];
  if(v>q)i=j,q=v;
 }
 return i;
}
inline int stretch(){
 int u=rnd(16);return u<8?1:u<12?2:u<14?3:1+rnd(11);
}
bool step(){
 int type=rnd(100);
 if(type<50){
  bool forward=rnd(2);int t=hot()+(!forward);
  int y=sample(a[t],forward);if(y<0)return false;
  int i=forward?t:pos[y],j=forward?pos[y]:t;
  if(i+1==j)return false;
  bool first=rnd(2);
  if(type<17){
   if(first&&i+1<n)return exchange(i+1,j);
   if(j>0)return exchange(i,j-1);
  }
  int d=stretch();
  if(i<j){
   if(first)return rotateAt(i+1,j,min(n,j+d));
   return rotateAt(max(0,i-d+1),i+1,j);
  }else{
   if(first)return rotateAt(j,min(i,j+d),i+1);
   return rotateAt(j,max(j+1,i-d+1),i+1);
  }
 }
 if(type<58)return cycleMove(hot()+rnd(2));
 int i=rnd(n),j=near(i);
 if(type<74)return exchange(i,j);
 if(i>j)swap(i,j);
 if(i==j)return false;
 int len=j-i,mid=rnd(4)?min(len,stretch()):1+rnd(len);
 return rotateAt(i,rnd(2)?i+mid:j+1-mid,j+1);
}

// An open path has one unresolved position h, not an illegal full permutation.
// The displaced root can return at a different cut. A stroke swaps the vacancy
// with a whole block and shifts the interior by length(block)-1.
struct Stroke{
 int s,len,dg,de;
 ll dc;
 double open;
};
inline int turn(int *v,int h,int b,int k){
 int x=v[h],z[32];memcpy(z,v+b,sizeof(int)*k);
 if(b>h){
  if(k!=1)memmove(v+h+k,v+h+1,sizeof(int)*(b-h-1));
  memcpy(v+h,z,sizeof(int)*k);v[b+k-1]=x;return b+k-1;
 }
 if(k!=1)memmove(v+b+1,v+b+k,sizeof(int)*(h-b-k));
 memcpy(v+h+1-k,z,sizeof(int)*k);v[b]=x;return b;
}
struct GapPath{
 int orig[N],saved[N],h,root,lg,rg,cutL,cutR,depth;
 unsigned char seen[N],held[N];
 int addG,addE,winG,winE;
 ll addC,winC;
 double coef,win,pk,debt;
 Stroke next,pick;
 bool improved;
 template<typename T>
 inline T bill(const T q[][N],int left,int right,int u,int v,bool adj,bool fwd)const{
  T s=0;
  if(!adj||fwd)s+=q[lg][u]-q[v][right];
  if(!adj||!fwd)s+=q[v][rg]-q[left][u];
  return s;
 }
 inline int full(int q[][N],int left,int right,int u,int v,bool adj,bool fwd,int hl,int hr)const{
  return bill(q,left,right,u,v,adj,fwd)+q[hl][root]+q[root][hr]-q[lg][root]-q[root][rg];
 }
 // A right-side block is grown forward; a left-side one backward.
 int scan(int t,int cap){
  if(t<0||t>=n||t==h||seen[t]==depth)return 0;
  seen[t]=depth;
  bool fw=t>h;int d=fw?1:-1;
  int ml=fw?h+1:t+1,mr=fw?t:h;
  int pm=P[mr]-P[ml],om=O[mr]-O[ml];
  bool adj=mr==ml;
  cap=min(cap,fw?n-t:t+1);
  int cnt=0;
  for(int k=1;k<=cap;k++){
   int vpos=t+d*(k-1),b=a[vpos];
   if(held[b])break;
   if(fw){
    if(h+k-1<l[b])break;
    for(int u:parent[b])if(pos[u]>h&&pos[u]<t)return cnt;
   }else{
    if(h-k+1>r[b])break;
    for(int u:child[b])if(pos[u]<h&&pos[u]>t)return cnt;
   }
   if(k==2&&!adj){
    if(fw){for(int w=ml;w<mr&&cap>=2;w++)cap=min(cap,1+r[a[w]]-w);}
    else {for(int w=ml;w<mr&&cap>=2;w++)cap=min(cap,1+w-l[a[w]]);}
    if(cap<2)break;
   }
   ++cnt;
   int s=fw?t:t-k+1,e=s+k,u=a[s],v=a[e-1];
   int left=side(s-1),right=side(e);
   int hl=adj&&fw?v:left,hr=adj&&!fw?u:right;
   int ob=O[e]-O[s],pb=P[e]-P[s];
   ll dc0=(ll(ob)*pm-ll(om)*pb)*d;
   ll dc1=(ll(ob+om)*p[root]-ll(pb+pm)*o[root])*d;
   ll dc=dc0+dc1;
   double open=bill(shock,left,right,u,v,adj,fw)-coef*dc0;
   double close=shock[hl][root]+shock[root][hr]-shock[lg][root]-shock[root][rg]-coef*dc1;
   double z=open+.115*close+(1.7+1.3*temp)*rf()-(adj?3.5:0);
   int cut=fw?e:s,where=fw?e-1:s;
   bool can=cutL<=cut&&cut<=cutR&&l[root]<=where&&where<=r[root]&&ec+addC+dc<=B;
   if(!can&&z<=pk)continue;
   int dg=full(S,left,right,u,v,adj,fw,hl,hr);
   int de=full(R,left,right,u,v,adj,fw,hl,hr);
   if(z>pk){pk=z;next={s,k,dg,de,dc,open};}
   if(can){
    double f=.001*(addG+dg)-.001*eg*((addC+dc)/double(B)+.000002*(addE+de));
    if(f>win){
     win=f;improved=true;pick={s,k,dg,de,dc,open};
     winG=addG+dg;winE=addE+de;winC=addC+dc;
    }
   }
  }
  return cnt;
 }
 void visit(bool right){
  int span=right?n-1-h:h;
  if(!span)return;
  int d=right?1:-1,anchor=right?lg:rg;
  int budget=1+rnd(3),cap=2+rnd(9);
  if(anchor!=n){
   int count=right?ol[anchor]:il[anchor];
   for(int k=0;k<9&&budget&&count;k++){
    int m=k<4?min(count,7):k<7?min(count,25):count;
    int v=right?outList[anchor][rnd(m)]:inList[anchor][rnd(m)];
    int at=pos[v];if((at-h)*d<=1)continue;
    if(scan(at,cap))--budget;
   }
  }
  if(span>1&&(budget||!rnd(3))){
   int range=min(span,nc<22?14:46);
   int t=2+rnd(range-1);
   for(int w=0;w<5;w++){
    if(scan(h+d*t,cap))break;
    if(++t>range)t=2;
   }
  }
  if((budget>0&&pk<-7)||!rnd(5))scan(h+d,2+rnd(10));
 }
 bool run(){
  h=hot()+rnd(2);root=a[h];
  coef=scale/B;addC=0;addG=addE=0;
  debt=0;win=-1e40;
  memset(held,0,n);memset(seen,0,n);
  copy_n(a,n,orig);
  int maxD=3+rnd(13);
  bool moved=false;
  for(depth=1;depth<=maxD;depth++){
   cutL=0;cutR=n;
   for(int v:parent[root])cutL=max(cutL,pos[v]+1);
   for(int v:child[root])cutR=min(cutR,pos[v]);
   lg=side(h-1);rg=side(h+1);
   pk=-1e40;improved=false;
   bool f=rnd(2);visit(f);visit(!f);
   if(improved){copy_n(a,n,saved);turn(saved,h,pick.s,pick.len);}
   if(depth==maxD||pk<-1e35||win>12||(win>.5&&depth>=3&&!rnd(3)))break;
   debt+=next.open;if(debt<-34.-8.*temp)break;
   for(int k=next.s;k<next.s+next.len;k++)held[a[k]]=1;
   int q=turn(a,h,next.s,next.len);
   rebuild(min(q,h),max(q,h)+1);
   h=q;moved=true;addC+=next.dc;addG+=next.dg;addE+=next.de;
  }
  if(win>-1e35&&accept(winC,winG,winE)&&legal(saved)){
   int gg,ee;ll c=fullcost(saved,gg,ee);
   if(c<=B){
    copy_n(saved,n,a);rebuild(0,n);
    ec=c;eg=gg;er=ee;
    if(ec<cheap||value(ec,eg,er)>high)storeword(a,ec,eg,er);
    return true;
   }
  }
  if(moved){copy_n(orig,n,a);rebuild(0,n);}
  return false;
 }
};
GapPath gap;

void greedyFee(double until){
 start();temp=0;
 for(int iter=0;iter<32&&sec()<until&&ec>B;iter++){
  bool did=false;
  for(int t=0;t<n;t++){
   ll best=0;int b=t,v=a[t];
   for(int h=t-1;h>=l[v];h--){
    if(post[a[h]][v]||r[a[h]]==h)break;
    ll x=ll(o[v])*(P[t]-P[h])-ll(p[v])*(O[t]-O[h]);
    if(x<best)b=h,best=x;
   }
   for(int h=t+1;h<=r[v];h++){
    if(post[v][a[h]]||l[a[h]]==h)break;
    ll x=ll(p[v])*(O[h+1]-O[t+1])-ll(o[v])*(P[h+1]-P[t+1]);
    if(x<best)b=h,best=x;
   }
   if(b!=t){
    if(b<t)did|=rotateAt(b,t,t+1);else did|=rotateAt(t,t+1,b+1);
   }
  }
  if(!did)break;
 }
}
void init(){
 for(int i=0;i<65536;i++)neglog[i]=-log((i+.5)/65536.);
 double s=0;for(int i=0;i<n;i++)s+=out0[i];
 costUnit=max(1.0,s/(n*n)*.45);
}
void anneal(double until,double startT,double endT){
 double t0=sec();if(t0>=until)return;
 start(); double x=0,logratio=log(endT/startT);
 bool rescue=ec>B;
 while(x<1){
  temp=startT*exp(logratio*x);
  if(rescue){for(int k=0;k<1536;k++)step();}
  else for(int k=0;k<10;k++){
   for(int j=0;j<(nc<22?47:22);j++)step();
   gap.run();
  }
  if(rescue&&bestcost<=B)return;
  x=(sec()-t0)/(until-t0);
 }
}
}

void search(){
 if(n<=9){
  int x[N];iota(x,x+n,0);do{if(legal(x))keep(x);}while(next_permutation(x,x+n));
  return;
 }
 if(bestcost>B)tiny();
 for(int i=0;i<n;i++){label[i]=rng();idLast[i]=rng();}
 job.reserve(W*24);
 chains();usepressure();
 refine::init();
 if(bestcost>B)refine::greedyFee(.20);
 edges();bool priced=prices();
 if(!priced){
  refine::anneal(LIMIT,4,.06);return;
 }
 int mobile=0;
 for(int i=0;i<n;i++)mobile+=r[i]-l[i];
 if(mobile==0)return;
 double limit=n<35?1.65:n<80?3.35:LIMIT;
 if(bestcost>B){
  beam(60,0,false,min(1.65,sec()+.48));
  if(bestcost>B)refine::greedyFee(sec()+.035);
  if(bestcost>B)beam(260,0,true,min(2.28,sec()+.95));
  if(bestcost>B)beam(W,0,true,min(3.49,sec()+1.8));
  if(bestcost>B)refine::anneal(LIMIT,1.5,.015);
  if(bestcost>B)return;
  limit=LIMIT;
 }
 double t=sec();
 if(limit-t>.5){
  int width=n<160?320:nc<24?248:nc<100?156:90;
  int style=(B-base<.16*B)?2:1;
  int z=beam(width,style,true,t+.245*(limit-t));
  if(z<0&&sec()<limit-.7)beam(28,1,true,min(limit-.45,sec()+.24));
 }
 t=sec();
 if(limit<=t)return;
 double end1=t+(limit-t)*.45;
 refine::anneal(end1,nc<20?5.9:7.1,.27);
 if(limit-sec()>.52)beam(144,3,true,min(limit-.4,sec()+.25),nc<20?20:8,.03);
 t=sec();
 refine::anneal(t+(limit-t)*.62,3.6,.18);
 if(limit-sec()>.26)beam(102,1,true,min(limit-.14,sec()+.155),4);
 refine::anneal(limit,1.65,.038);
}
int main(){
 read();prepare();search();
 auto ans=(bestcost<=B?best:cheapest);
 for(int i=0;i<n;i++)printf("%d%c",ans[i]+1,i+1==n?'\n':' ');
}
