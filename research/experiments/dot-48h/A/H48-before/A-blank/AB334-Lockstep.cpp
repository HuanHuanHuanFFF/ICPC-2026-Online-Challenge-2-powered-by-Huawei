// AB334 Lockstep: joint DAG admissions via isotone interval marginals.
#pragma GCC optimize("O3")
#include <algorithm>
#include <queue>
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
constexpr double LIMIT=4.405;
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

// POLARIS identity for doubled vertex accounts.
// For an actually schedulable i, T_i(S)=U_i+V_i+2g_i
//   =c_i+p_i sum(X before i)-Y_i sum(p before i), in O(1).
ll X[N],Y[N],constantT[N],massX,massP;
double red0[N][N],rate,invB;
int loC[N][N],hiC[N][N],beg[N];
ll cx[N*2],cp[N*2];
ll floor4[N][N],cutDual[N][N],assignCost;
bool arc[N][N];
double adjQ[N][N],dualQ[N][N];
int outList[N][N],inList[N][N],ol[N],il[N];
void edges(){
 rate=scale*.25/B;invB=1./B;
 for(int i=0;i<n;i++)X[i]=o[i]+dff[i],Y[i]=o[i]-dff[i],massX+=X[i],massP+=p[i];
 for(int i=0;i<n;i++){
  ll v=out0[i]-2*p[i]*(fin[i]+through[i]);
  for(int z=0;z<n;z++)if(post[z][i])v-=p[i]*Y[z]-Y[i]*p[z];
  constantT[i]=v;
 }
 int b=0;
 for(int c=0;c<nc;c++){
  beg[c]=b;int h=cs[c].size();
  for(int j=0;j<h;j++){
   int x=cs[c][j];cx[b+j+1]=cx[b+j]+X[x];cp[b+j+1]=cp[b+j]+p[x];
  }
  for(int v=0;v<n;v++){
   loC[v][c]=0;hiC[v][c]=h;
   for(int j=0;j<h;j++){
    int z=cs[c][j];
    if(post[z][v])loC[v][c]=j+1;
    if(z==v||post[v][z])hiC[v][c]=min(hiC[v][c],j);
   }
  }
  b+=h+1;
 }
 for(int i=0;i<n;i++){
  arc[n][i]=(l[i]==0);arc[i][n]=(r[i]==n-1);
  if(arc[n][i])floor4[n][i]=constantT[i];
  if(arc[i][n])floor4[i][n]=constantT[i]+p[i]*(massX-X[i])-Y[i]*(massP-p[i]);
  for(int j=0;j<n;j++){
   if(i==j||post[j][i])continue;
   int L=max(l[i],l[j]-1),H=min(r[i],r[j]-1);
   if(L>H)continue;
   ll z=constantT[i]+constantT[j]+p[j]*X[i]-p[i]*Y[j],mx=Y[i]+Y[j],mp=p[i]+p[j];
   int lc=0,hc=0;bool ok=true;
   for(int c=0;c<nc;c++){
    int lo=max(loC[i][c],loC[j][c]-int(cc[i]==c&&post[i][j])),hi=min(hiC[i][c],hiC[j][c]);
    if(lo>hi){ok=false;break;}
    lc+=lo;hc+=hi;
    int s=beg[c]+lo,e=beg[c]+hi;
    ll v=mp*cx[s]-mx*cp[s];
    for(int k=s+1;k<=e;k++)v=min(v,mp*cx[k]-mx*cp[k]);
    z+=v;
   }
   if(!ok||lc>H||hc<L)continue;
   floor4[i][j]=max(0LL,z);arc[i][j]=true;
   adjQ[i][j]=-.001*S[i][j]+scale*(.000002*R[i][j]);
  }
 }
}
// Integer assignment on fourfold fee floors is a hard bound. The separate
// floating objective assignment is only a ranking aid.
template<class T> bool assignDual(T (&mat)[N][N],T (&dual)[N][N]){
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
 for(int i=0;i<C;i++)for(int j=0;j<C;j++)dual[i][j]=u[i+1]+v[j+1];
 return true;
}

bool prices(){
 static double mat[N][N];
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)if(arc[i][j])mat[i][j]=adjQ[i][j]+rate*floor4[i][j];
 if(!assignDual(floor4,cutDual)||!assignDual(mat,dualQ))return false;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
  red0[i][j]=adjQ[i][j]-dualQ[i][j]+rate*(constantT[i]-p[i]*(X[i]-Y[i])+constantT[j]);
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
  b.u[y]=a.u[y]-DT[x][y];b.vprice[y]=a.vprice[y]+D[x][y];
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
  a[0].hist[due[i]]++;a[0].u[i]=out0[i];a[0].vprice[i]=0;
 }
 const double fee=rate;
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
     ll tax=end+s.vprice[x]+g;
     ll seam=cur.tail+tax;
     ll dc=cur.dualc+seam-cutDual[i][x];
     if(guard&&(locked>room||dc+assignCost>4*room))continue;
     double loss=cur.loss+(adjQ[i][x]-dualQ[i][x])+fee*seam;
     ll act=cur.active+dff[x];
     double key;
     if(!style){
      key=double(locked)+.05*front+noise*rf()*(double(locked)/(t+1)+1);
     }else{
      key=loss+fee*(.85*tax+.27*front)+noise*rf();
      if(style==2)key+=fee*(.65*dc+.4*front+.15*end);
      if(style==3&&i!=n&&x==anchorNext[i])key-=.8;
     }
     Info v={act,locked,front,tax,dc,loss,cur.hash^label[x],x,cur.gain+S[i][x],cur.risk+R[i][x]};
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
int a[N],pos[N],P[N],O[N],eg,er,mark[N]; ll ec,WX[N];
double temp,neglog[65536],costUnit;
inline void rebuild(int x,int y){
 for(int k=x;k<y;k++){int v=a[k];pos[v]=k;P[k+1]=P[k]+p[v];O[k+1]=O[k]+o[v];WX[k+1]=WX[k]+X[v];}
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
 for(int t=x+1;t<=y;t++){P[t]+=dp;O[t]+=dd;WX[t]+=X[v]-X[u];}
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

// Root-centred real seam debt. The dual field is recalibrated by
// per-task clocks at the start of every trial path. Sweeps cover all
// three possible roles of the marked cut, and equal-width block swaps.
namespace bridge {
double spread,weight,passRate;
int watt[N][N],lost[N],forbid[N][N],ticket;
ll beL[N],beR[N];
int radius[12][N];
float gn[65536];
double deviation(double q){
 double s=0,t=0;int count=0;
 for(int i=0;i<n;i++)for(int k=0;k<ol[i];k++){
  int j=outList[i][k];double x=.001*S[i][j]-.000002*q*R[i][j];
  s+=x;t+=x*x;++count;
 }
 if(!count)return 1;
 return max(.15,sqrt(max(0.,t/count-(s/count)*(s/count))));
}

// Directed price ranks. A dummy head is the cut n, a dummy tail is 0.
short OList[N][N],IList[N][N],olen[N],ilen[N],orank[N][N],irank[N][N];
float local[N][N];
void directions(){
 for(int u=0;u<=n;u++){
  olen[u]=ilen[u]=0;
  for(int v=0;v<=n;v++){
   orank[u][v]=irank[u][v]=N;
   if(arc[u][v]){
    OList[u][olen[u]++]=v;
    local[u][v]=.001*watt[u][v]-.19*passRate*(floor4[u][v]-cutDual[u][v]);
   }
   if(arc[v][u])IList[u][ilen[u]++]=v;
  }
 }
 for(int u=0;u<=n;u++){
  auto *f=OList[u],*b=IList[u];
  sort(f,f+olen[u],[&](int x,int y){return local[u][x]>local[u][y];});
  sort(b,b+ilen[u],[&](int x,int y){return local[x][u]>local[y][u];});
  for(int h=0;h<olen[u];h++)orank[u][f[h]]=h;
  for(int h=0;h<ilen[u];h++)irank[b[h]][u]=h;
 }
}
int east[N],west[N],middle[N],floorZ[N],stk[N];
void calibrate(){
 weight=max(1.,.001*eg);passRate=weight*invB;
 spread=deviation(weight);
 int u[N]={},v[N]={},f[N];
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)
  watt[i][j]=S[i][j]-int(.002*weight*R[i][j]+.5);
 for(int pass=0;pass<3;pass++){
  for(int i=0;i<n;i++)if(ol[i]){
   for(int k=0;k<ol[i];k++){int j=outList[i][k];f[k]=watt[i][j]-v[j];}
   int d=min(3,(ol[i]-1)/5);
   nth_element(f,f+d,f+ol[i],[](int a,int b){return a>b;});
   u[i]=f[d];
  }
  for(int j=0;j<n;j++)if(il[j]){
   for(int k=0;k<il[j];k++){int i=inList[j][k];f[k]=watt[i][j]-u[i];}
   int d=min(3,(il[j]-1)/5);
   nth_element(f,f+d,f+il[j],[](int a,int b){return a>b;});
   v[j]=f[d];
  }
 }
 u[n]=-accumulate(v,v+n,0LL)/n;
 v[n]=-accumulate(u,u+n,0LL)/n;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)watt[i][j]-=u[i]+v[j];
 directions();
 for(int w=0;w<12;w++)for(int j=1;j<=n;j++)
  radius[w][j]=w==11?n:min(n,2+(82+57*w)/j);
 for(int i=0;i<65536;i++)gn[i]=-log(neglog[i]);
}
inline void refresh(int k){lost[side(k)]=watt[side(k-1)][side(k)];}
inline void anchor(int lo,int hi,bool price){
 if(price)for(int t=lo;t<hi;t++){
  int i=a[t];
  beR[i]=Y[i]*P[t]-p[i]*WX[t];
  beL[i]=beR[i]-ll(p[i])*(X[i]-Y[i]);
 }
 for(int t=lo;t<=hi;t++)refresh(t);
}
struct Choice{int x,y,z,len,mark;ll dc;};
struct Sweep{
 int g;
 double peak,alpha,noise,coef,duty;
 Choice best;
 inline double hole(int u,int v,int p0,ll w0)const{
  ll d=(p[u]+p[v])*w0-(Y[u]+Y[v])*p0+beL[u]+beR[v];
  return -.001*watt[u][v]+duty*d;
 }
 inline void take(int x,int y,int z,int len,int mark,ll dc,int gain,double gap){
  double s=.001*gain-coef*dc+alpha*min(270.,max(0.,gap))+noise*gn[uint16_t(rng())];
  if(s>peak)peak=s,best={x,y,z,len,mark,dc};
 }
 inline void triangle(int x,int y,int z){
  int s=side(x-1),u=a[x],v=a[y-1],w=a[y],b=a[z-1],t=side(z);
  if(forbid[s][w]==ticket||forbid[b][u]==ticket||forbid[v][t]==ticket)return;
  ll dc=ll(O[z]-O[y])*(P[y]-P[x])-ll(O[y]-O[x])*(P[z]-P[y]);
  if(ec+dc>B)return;
  int gain=watt[s][w]+watt[b][u]+watt[v][t]-lost[u]-lost[w]-lost[t];
  double a0=hole(s,w,P[x],WX[x]),a1=hole(b,u,P[x]+P[z]-P[y],WX[x]+WX[z]-WX[y]);
  double a2=hole(v,t,P[z],WX[z]);int cut=x;
  if(a1>a0)a0=a1,cut=x+z-y;
  if(a2>a0)a0=a2,cut=z;
  take(x,y,z,0,cut,dc,gain,a0);
 }
 inline void square(int x,int y,int h,int k){
  int s=side(x-1),u=a[x],v=a[x+h-1],w=a[x+h];
  int t=side(y+k),b=a[y+k-1],l=a[y-1],r=a[y];
  if(forbid[s][r]==ticket||forbid[b][w]==ticket||forbid[l][u]==ticket||forbid[v][t]==ticket)return;
  ll dc=ll(P[x+h]-P[x])*(O[y+k]-O[x+h])-ll(O[x+h]-O[x])*(P[y+k]-P[x+h])
        +ll(P[y]-P[x+h])*(O[y+k]-O[y])-ll(O[y]-O[x+h])*(P[y+k]-P[y]);
  if(ec+dc>B)return;
  int gain=watt[s][r]+watt[b][w]+watt[l][u]+watt[v][t]-lost[u]-lost[w]-lost[r]-lost[t];
  int dp=P[y+k]-P[y]-P[x+h]+P[x];
  ll dw=WX[y+k]-WX[y]-WX[x+h]+WX[x];
  double q0=hole(s,r,P[x],WX[x]),q1=hole(b,w,P[x+h]+dp,WX[x+h]+dw);
  double q2=hole(l,u,P[y]+dp,WX[y]+dw),q3=hole(v,t,P[y+k],WX[y+k]);
  int cut=x;
  if(q1>q0)q0=q1,cut=x+k;
  if(q2>q0)q0=q2,cut=y+k-h;
  if(q3>q0)q0=q3,cut=y+k;
  take(x,y,y+k,h,cut,dc,gain,q0);
 }
 inline bool reverseOK(int src,int width,int dst)const{
  if(dst<src){
   for(int k=0;k<width;k++){
    int v=a[src+k];if(dst+k<l[v])return false;
    for(int p:parent[v])if(dst<=pos[p]&&pos[p]<src)return false;
   }
  }else{
   for(int k=0;k<width;k++){
    int v=a[src+k];if(dst+k>r[v])return false;
    for(int p:child[v])if(src+width<=pos[p]&&pos[p]<dst+width)return false;
   }
  }
  return true;
 }
 void blocks(int h){
  for(int src:{g-h,g})if(src>=0&&src+h<=n){
   int lo=0,hi=n-h;
   for(int k=0;k<h;k++){
    int v=a[src+k];lo=max(lo,l[v]-k);hi=min(hi,r[v]-k);
    for(int u:parent[v])if(pos[u]<src)lo=max(lo,pos[u]+1);
    for(int u:child[v])if(pos[u]>=src+h)hi=min(hi,pos[u]-h);
   }
   for(int j=lo;j<=hi;j++)if(abs(src-j)>h&&reverseOK(j,h,src))square(min(src,j),max(src,j),h,h);
  }
 }

// Compress every structurally legal incident triangle. Slot k on
// the right of y can participate only for y <= its blocker; pop the
// suffix of y's seeing their FIRST obstruction. Reverse on the left.
 int sextant()const{
  int top=0,mn=n,start=0,total=0;
  for(int i=g;i<n;i++){
   int v=a[i],block=g+i-l[v];
   start=max(start,g+l[v]-i);
   for(int u:parent[v]){
    int h=pos[u];
    if(h<g)start=max(start,h+1);else block=min(block,h);
   }
   floorZ[i+1]=start;
   if(i>g){
    east[i]=min(n,i+mn);
    stk[top++]=i;
    while(top&&stk[top-1]>block){
     int y=stk[--top];east[y]=min(east[y],i);
    }
   }
   mn=min(mn,r[v]-i);
  }
  int end=n,stop=n;
  top=0;mn=n;
  for(int i=g;i--;){
   int v=a[i];
   while(end>g&&floorZ[end]>i)--end;
   stop=min(stop,g+r[v]-i);
   middle[i]=min(stop,end);total+=middle[i]-g;
   if(i+1<g){
    int y=i+1;
    west[y]=max(0,y-mn);
    stk[top++]=y;
    int block=g-r[v]+i;
    for(int u:child[v])if(pos[u]<g)block=max(block,pos[u]+1);
    while(top&&stk[top-1]<block){
     int k=stk[--top];west[k]=max(west[k],i+1);
    }
   }
   mn=min(mn,i-l[v]);
  }
  for(int i=1;i<g;i++)total+=i-west[i];
  for(int i=g+1;i<n;i++)total+=east[i]-i;
  return total;
 }
 // New directed seams form g -> b -> c -> g on the cycle of cuts.
 inline void test(int b,int c,int span){
  if(g<b){
   if(b<c){if(c<=east[b]&&(b-g>span||c-b>span))triangle(g,b,c);}
   else if(c<g&&b<=middle[c]&&(g-c>span||b-g>span))triangle(c,g,b);
  }else if(b<c&&c<g&&b>=west[c]&&(c-b>span||g-c>span))triangle(b,c,g);
 }
 void rays(){
  int count=sextant();if(!count)return;
  int span=n;
  if(count>1170&&rnd(21)){
   span=3+rnd(10);
   int k=6+rnd(16);
   if(14LL*count<ll(n)*n)k+=6;
   if(!rnd(11))k+=15;
   int u=side(g-1),v=side(g);
   int out=min(k,int(olen[u])),in=min(k,int(ilen[v]));
   int ends[48];
   for(int h=0;h<in;h++){
    int z=IList[v][h];ends[h]=z==n?0:pos[z]+1;
   }
   for(int j=0;j<out;j++){
    int z=OList[u][j],b=z==n?n:pos[z];
    if(b==g)continue;
    for(int h=0;h<in;h++)test(b,ends[h],span);
    int left=side(b-1);
    for(int h=0;h<min(k,int(olen[left]));h++){
     int q=OList[left][h],c=q==n?n:pos[q];
     if(irank[side(c-1)][v]>=k)test(b,c,span);
    }
   }
   for(int h=0;h<in;h++){
    int c=ends[h],right=side(c);if(c==g)continue;
    for(int j=0;j<min(k,int(ilen[right]));j++){
     int z=IList[right][j],b=z==n?0:pos[z]+1;
     if(orank[u][side(b)]>=k)test(b,c,span);
    }
   }
  }
  for(int y=g+1;y<n&&y<=g+span;y++)
   for(int z=y+1;z<=min(east[y],y+span);z++)triangle(g,y,z);
  for(int y=g-1;y>0&&y>=g-span;y--)
   for(int x=max(west[y],y-span);x<y;x++)triangle(x,y,g);
  for(int x=max(0,g-span);x<g;x++)
   for(int z=g+1;z<=min(middle[x],g+span);z++)triangle(x,g,z);
 }
 // FORESHORE. A forward first task not at a frontier is preceded
 // in the displaced block by a member of its own lane. Reverse likewise.
 int progress[38];
 void open(){
  if(nc>=38)return;
  if(2*g<=n){
   fill_n(progress,nc,0);for(int t=0;t<g;t++)++progress[cc[a[t]]];
  }else{
   for(int k=0;k<nc;k++)progress[k]=cs[k].size();
   for(int t=g;t<n;t++)--progress[cc[a[t]]];
  }
 }
 void foreshore(){
  const int *span=radius[rnd(5)?rnd(12):11];
  int q=g,t=g;east[g]=west[g]=n;
  for(int k=0;k<nc;k++){
   int h=progress[k];
   if(h<int(cs[k].size())){
    int u=cs[k][h],y=pos[u];
    if(y>g&&l[u]<=g){
     bool ok=true;for(int v:parent[u])if(pos[v]>=g){ok=false;break;}
     if(ok){
      while(q<y){east[q+1]=min(east[q],r[a[q]]-q);++q;}
      int cap=min(n,y+min(east[y],span[y-g]));
      if(cap>y)triangle(g,y,y+1);
      for(int z=y+2;z<=cap;z++){
       int v=a[z-1];if(l[v]>z-1-y+g)break;
       for(int p:parent[v])if(g<=pos[p]&&pos[p]<y){ok=false;break;}
       if(!ok)break;
       triangle(g,y,z);
      }
     }
    }
   }
   if(h){
    int u=cs[k][h-1],y=pos[u]+1;
    if(y<g&&r[u]>=g-1){
     bool ok=true;for(int v:child[u])if(pos[v]<g){ok=false;break;}
     if(ok){
      while(t>y){west[t-1]=min(west[t],t-1-l[a[t-1]]);--t;}
      int cap=max(0,y-min(west[y],span[g-y]));
      if(cap<y)triangle(y-1,y,g);
      for(int x=y-2;x>=cap;x--){
       int v=a[x];if(r[v]<x+g-y)break;
       for(int p:child[v])if(y<=pos[p]&&pos[p]<g){ok=false;break;}
       if(!ok)break;
       triangle(x,y,g);
      }
     }
    }
   }
  }
  if(g<n){
   int cap=n;
   for(int x=g-1;x>=l[a[g]];x--){
    int v=a[x];cap=min(cap,r[v]-x);
    for(int u:child[v])if(pos[u]>=g)cap=min(cap,pos[u]-g);
    if(!cap)break;
    int e=min(n,g+min(cap,span[g-x]));
    for(int z=g+1;z<=e;z++){
     if(l[a[z-1]]>z-1-g+x)break;
     triangle(x,g,z);
    }
   }
  }
 }
 // All four roles. A row fixes the first three (reflected) cuts;
 // fourth cut z+b with lo <= b <= hi is an exact integer interval.
 struct Row{short x,y,z,lo;int stop;};
 inline static Row lane[20000];
 int rows,total;
 inline void add(int x,int y,int z,int lo,int hi){
  if(lo<=hi){
   total+=hi-lo+1;
   lane[rows++]={short(x),short(y),short(z),short(lo),total};
  }
 }
 template<bool Rev> void collect(){
  int mark=Rev?n-g:g;
  auto id=[](int q){return Rev?a[n-1-q]:a[q];};
  auto where=[](int i){return Rev?n-1-pos[i]:pos[i];};
  auto early=[](int i){return Rev?n-1-r[i]:l[i];};
  auto late=[](int i){return Rev?n-1-l[i]:r[i];};
  int f[38],s=0;
  for(int k=0;k<nc;k++){
   int q=progress[k]-int(Rev);
   if(q>=0&&q<int(cs[k].size())){
    int t=where(cs[k][q]);if(t>mark)f[s++]=t;
   }
  }
  if(!s)return;
  sort(f,f+s);
  int gapL[38],gapR[38],allL[38],allR[38],D[38],H[38],sd[38],sh[38];
  int dl=0,hl=0,h=0,L=n,R=n;
  for(int i=mark;i<n;i++){
   if(h<s&&i==f[h]){
    gapL[h]=L;gapR[h]=R;
    allL[h]=h?min(allL[h-1],L):L;allR[h]=h?min(allR[h-1],R):R;
    L=R=n;D[h]=H[h]=n;sd[dl++]=h;sh[hl++]=h;++h;
   }
   int u=id(i);L=min(L,i-early(u));R=min(R,late(u)-i);
   int block=n;
   if(dl||hl)for(int v:(Rev?child[u]:parent[u])){
    int q=where(v);if(q>=mark)block=min(block,q);
   }
   while(dl&&f[sd[dl-1]]>block)D[sd[--dl]]=i;
   block=min(block,mark+i-early(u));
   while(hl&&f[sh[hl-1]]>block)H[sh[--hl]]=i;
   if(h==s&&!hl)break;
  }
  int left=mark;floorZ[left]=n;
  for(int j=0;j<s;j++){
   int z=f[j],cap=H[j]-z;
   if(!cap)continue;
   L=R=n;
   for(int i=j;i--;){
    L=min(L,gapL[i+1]);R=min(R,gapR[i+1]);
    if(D[i]<z)continue;
    int y=f[i],w=y-mark;
    add(mark,y,z,max(1,w-L),min({cap,y+allR[i]-z,w+R}));
   }
   if(mark==0||early(id(z))>=mark)continue;
   int reach[N];reach[0]=n;
   for(int t=1;t<=cap;t++)reach[t]=min(reach[t-1],z+t-1-early(id(z+t-1)));
   for(int x=mark;x--;){
    if(x<left){
     int u=id(x),v=min(floorZ[x+1],mark+late(u)-x);
     for(int e:(Rev?parent[u]:child[u])){
      int t=where(e);if(t>=mark)v=min(v,t);
     }
     floorZ[left=x]=v;
    }
    cap=min(cap,floorZ[x]-z);
    while(cap>0&&reach[cap]<z-x)--cap;
    int w=mark-x,lo=max(1,w-allL[j]);
    if(cap<lo)break;
    add(x,mark,z,lo,min(cap,w+allR[j]));
   }
  }
 }
 void longarms(){
  rows=total=0;collect<false>();int turn=rows;collect<true>();
  int draws=min(total,680),base=0,i=0;
  for(int d=1;d<=draws;d++){
   int top=int(ll(total)*d/draws),at=top==base+1?base:base+rnd(top-base);base=top;
   while(lane[i].stop<=at)++i;
   auto [x,y,z,l,end]=lane[i];(void)end;
   int b=l+at-(i?lane[i-1].stop:0);
   if(i<turn)square(x,z,y-x,b);else square(n-z-b,n-y,b,y-x);
  }
 }
 void scan(){
  peak=-1e90;
  if(nc<38&&!rnd(5))longarms();
  else{
   blocks(1);
   if(rnd(nc<25?4:7)==0)blocks(2+(rnd(6)==0));
  }
  if(nc<38)foreshore();else rays();
 }
 inline void ban(int k){forbid[side(k-1)][side(k)]=ticket;}
 inline int change(int q[][N],int x,int y,int h,int k){
  int s=side(x-1),u=a[x],v=a[x+h-1],w=a[x+h];
  int t=side(y+k),b=a[y+k-1],l=a[y-1],r=a[y];
  return q[s][r]+q[b][w]+q[l][u]+q[v][t]-q[s][u]-q[v][w]-q[l][r]-q[b][t];
 }
 void perform(){
  int x=best.x,y=best.y,z=best.z,h=best.len;
  bool move=nc<38&&(g!=best.mark||(g!=x&&g!=z));
  if(move)for(int k=x;k<g;k++)--progress[cc[a[k]]];
  g=best.mark;
  int dg,de;
  ban(x);ban(y);ban(z);
  if(h){
   int k=z-y;
   ban(x+h);dg=change(S,x,y,h,k);de=change(R,x,y,h,k);
   if(h==k)swap_ranges(a+x,a+x+h,a+y);
   else{
    int tmp[N];
    copy(a+y,a+z,tmp);copy(a+x+h,a+y,tmp+k);copy(a+x,a+x+h,tmp+z-x-h);
    copy_n(tmp,z-x,a+x);
   }
  }else{
   int s=side(x-1),u=a[x],v=a[y-1],w=a[y],b=a[z-1],t=side(z);
   dg=change3(S,s,u,v,w,b,t);de=change3(R,s,u,v,w,b,t);
   rotate(a+x,a+y,a+z);
  }
  if(move)for(int k=x;k<g;k++)++progress[cc[a[k]]];
  refresh(x);refresh(z);
  if(h){refresh(x+z-y);refresh(z-h);}else refresh(x+z-y);
  rebuild(x,z);save(best.dc,dg,de);
 }
};
void cross(double until){
 if(sec()>=until)return;
 start();calibrate();anchor(0,n,true);
 double t0=sec();if(t0>=until)return;
 double T=.17*spread;
 int wins=0,attempt=0;
 while(true){
  double now=sec();if(now>=until)break;
  double f=(now-t0)/(until-t0);
  ++ticket;
  Sweep s{};
  s.g=rnd(n+1);
  int turns=rnd(5);
  for(int i=0;i<turns;i++){
   int k=rnd(n+1);if(watt[side(k-1)][side(k)]<watt[side(s.g-1)][side(s.g)])s.g=k;
  }
  s.open();s.duty=.25*passRate;
  int low=n,up=0;
  int depth=6+rnd(22),origin[N],trial[N];
  copy_n(a,n,origin);
  double ref=value(ec,eg,er),best=-1e99;
  for(int j=0;j<depth;j++){
   s.alpha=(j+1==depth)?0:.905+rf()*.095;
   s.noise=spread*.078*(1-.75*f)*rf();
   s.coef=passRate;
   s.scan();
   if(s.peak<-1e80)break;
   low=min(low,s.best.x);up=max(up,s.best.z);
   s.perform();
   double gain=value(ec,eg,er);
   if(gain>best){best=gain;copy_n(a,n,trial);}
   if(!(j&3)&&sec()>=until)break;
   double debt=max(0.,s.hole(side(s.g-1),side(s.g),P[s.g],WX[s.g]));
   if((gain-ref)*weight+debt<-(.65*spread+3*T))break;
  }
  bool take=best>ref-T/weight*neglog[uint16_t(rng())];
  if(low<up){
   const int *p=take?trial:origin;
   copy(p+low,p+up,a+low);wins+=take&&best!=ref;
   rebuild(low,up);ec=fullcost(a,eg,er);anchor(low,up,take);
  }
  if(++attempt==64){
   double target=.19*(1.-f)+.009;
   T=clamp(T*exp(.8*(target-wins/64.)),.004*spread,.285*spread);
   wins=attempt=0;
  }
 }
}
}

// WEAVE. For every adjacent exchange [i,m) <-> [m,j) that can legally
// be made at this root, create exactly two live cells. They stand for
// all histories last emitted on the right/left of a two-stream shuffle.
// Terminal values feed later pivots; an untouched item separates packs.
namespace weave {
constexpr int CELLS=501*500*499/6;
struct Score {ll change; double merit;};
struct Turn {double forward,backward;};
int first[N][N],off[N][N],stop[N];
unsigned char trace[CELLS+2];
Turn edge[N][N];
Score fromRight[N],fromLeft[N],outer[N];
int via[N],bound[N];

int support(){
 // off[m][y] first holds 1 + latest root parent of a[y] strictly before m.
 // It is then recycled for backtrace offsets.
 int H=0;
 for(int m=1;m<n;m++){
  memcpy(off[m],off[m-1],sizeof(int)*n);
  for(int x:child[a[m-1]])off[m][pos[x]]=m;
  bound[m]=n;
  for(int i=m;i--;)bound[i]=min(bound[i+1],m+r[a[i]]-i);
  int low=0;
  stop[m]=n;
  for(int j=m+1;j<=n;j++){
   low=max(low,max(off[m][j-1],m+l[a[j-1]]-j+1));
   while(low<m&&bound[low]<j)++low;
   if(low>=m){stop[m]=j-1;break;}
   first[m][j]=low;H+=m-low;
  }
 }
 return H;
}
inline bool better(Score x,Score y){return x.merit>y.merit||(x.merit==y.merit&&x.change<y.change);}
inline double raw(int i,int j,double k){return .001*S[i][j]-k*R[i][j];}
inline double scatter(double noise){return noise?noise*(neglog[uint16_t(rng())]-1.28):0;}
void buildTurns(int span,double noise,double tangent){
 double k=.000002*tangent,old[N];
 for(int h=0;h<=n;h++)old[h]=raw(side(h-1),side(h),k);
 for(int h=1;h<=n;h++){
  int tail=side(h-1),head=side(h);
  for(int i=max(0,h-2*span);i<h;i++){
   edge[h][i]={raw(side(i-1),head,k)-old[i]+scatter(noise),
               raw(tail,side(i),k)-old[h]+scatter(noise)};
  }
 }
}
template<bool money,bool hard> bool pack(int quota,double noise,double penalty,double until){
 if(sec()>=until)return false;
 int H=support();
 if(!H)return false;
 int span=n;
 if(H>quota){
  span=max(2,int(sqrt(double(quota)/n)));
  // Use the actual envelope rather than the full rectangle when sparse.
  int lo=span,hi=n;
  while(lo+2<hi){
   int w=(lo+hi)/2,tot=0;
   for(int m=1;m<n&&tot<=quota;m++)
    for(int j=m+1;j<=min(m+w,stop[m]);j++)tot+=min(w,m-first[m][j]);
   if(tot<=quota)lo=w;else hi=w;
  }
  span=lo;
 }
 double tangent=max(1.,eg*.001),factor=tangent*invB*penalty;
 if constexpr(!money)buildTurns(span,noise,tangent);
 const ll room=B-ec;
 fill_n(outer,n+2,Score{0,0});fill_n(via,n+2,0);
 int used=0,clockAt=0,mt=0,jt=0;
 Score goal={0,0};
 for(int m=1;m<n;m++){
  if(better(outer[m-1],outer[m])){outer[m]=outer[m-1];via[m]=0;}
  int previous=m;
  for(int j=m+1;j<=min(stop[m],m+span);j++){
   if(used>=clockAt){if(sec()>=until)goto flush;clockAt=used+16384;}
   int z=m-span,d=max(z,first[m][j]),v=a[j-1];
   int mark=used-d;off[m][j]=mark;used+=m-d;
   Score up={0,0},left={0,0};
   if(d>previous)up=fromLeft[d-1];
   for(int i=d;i<m;i++){
    ll delta=ll(o[v])*(P[m]-P[i])-ll(p[v])*(O[m]-O[i]);
    int bits=0;
    Score right;
    if(j==m+1){
     right=outer[i];
     if constexpr(!money)right.merit+=edge[j-1][i].forward;
    }else{
     right=fromRight[i];
     if(i>previous){
      Score alternate=up;
      if constexpr(!money)alternate.merit+=edge[j-1][i].forward;
      if constexpr(hard){
       if(right.change>room-delta)right.merit=-1e100;
       if(alternate.change>room-delta)alternate.merit=-1e100;
      }
      if(better(alternate,right)){right=alternate;bits=1;}
     }
     up=fromLeft[i];
    }
    right.change+=delta;
    if constexpr(money)right.merit=-double(right.change);
    else right.merit-=factor*delta;
    if constexpr(hard)if(right.change>room)right.merit=-1e100;
    fromRight[i]=right;
    if constexpr(!money)right.merit+=edge[j][i].backward;
    if(i==d||better(right,left)){left=right;bits|=2;}
    trace[mark+i]=bits;
    fromLeft[i]=left;
   }
   previous=d;
   Score close=left;
   if constexpr(!money)close.merit+=edge[j][m].forward;
   if(better(close,outer[j+1])){outer[j+1]=close;via[j+1]=m;}
   if((money||close.change<=room)&&better(close,goal)){goal=close;mt=m;jt=j;}
  }
 }
flush:
 if(!mt)return false;
 int word[N];copy_n(a,n,word);
 for(int m=mt,j=jt;m;){
  int i=m-1;bool onRight=false;
  for(;;){
   int code=trace[off[m][j]+i];
   if(!onRight){
    word[i+j-m]=a[i];
    if(code&2)onRight=true;else --i;
   }else{
    word[i+j-m-1]=a[j-1];
    if(j==m+1)break;
    --j;
    if(code&1){--i;onRight=false;}
   }
  }
  while(i>0&&!via[i])--i;
  m=via[i];j=i-1;
 }
 if(!legal(word))return false;
 int g,e;ll c=fullcost(word,g,e);
 if(c-ec!=goal.change)return false;
 if constexpr(!money)if(c>B)return false;
 storeword(word,c,g,e);
 if constexpr(!money){
  if(value(c,g,e)<=value(ec,eg,er)&&(!noise||!accept(c-ec,g-eg,e-er)))return false;
 }
 copy_n(word,n,a);ec=c;eg=g;er=e;rebuild(0,n);return true;
}
bool score(int quota,double noise,double penalty,double until){
 if(ec>B)return false;
 if((B-ec)*32<B)return pack<false,true>(quota,noise,penalty,until);
 return pack<false,false>(quota,noise,penalty,until);
}
}


// KEELTRACK. At every physical rank at most one original prefix
// member is waiting and at most one later member has already appeared.
// Each excursion is one bitonic cycle on any subset of its positions.
namespace keel {
constexpr int CAP=1520000;
constexpr double NEG=-1.e85;
int lo[N],hi[N],firstChild[N],lastParent[N];
short late[N][N],early[N][N],distL[N][N],distR[N][N];
int nl[N],ne[N],baseL[N][N],baseR[N][N];
int slots,effort;
ll tail[CAP],remain[N];
short father[CAP][3],closeBy[N][N];
struct Label{ll bill;double merit;int gain,risk;};
struct Turn{double price;int gain,risk;};
constexpr Label EMPTY{0,NEG,0,0};
Turn turns[N][N];
Label run0[2][N][N],run1[2][N][N],run2[2][N][N],ordinary[2][N];
double scale0,fee;
inline int number(int i,int t,int j){
 int row=baseL[t][i],col=baseR[t][j];
 return row>=0&&col>=0?row+col:-1;
}
inline ll cost(int i,int t,int j){
 int z=number(i,t,j);return z<0?INF:tail[z];
}
inline ll jump(int x,int i,int j){
 return ll(o[a[x]])*(P[j]-P[i])-ll(p[a[x]])*(O[j]-O[i]);
}
inline ll flip(int i,int j){return ll(o[a[j]])*p[a[i]]-ll(p[a[j]])*o[a[i]];}
inline ll relay(int i,int t,int k){return flip(i,k)+jump(k,t+1,k);}
void gather(){
 slots=effort=0;
 for(int t=0;t<=n;t++){
  nl[t]=ne[t]=0;
  int bound=t,release=t;
  for(int i=t;i--;){
   if(release>i)bound=i;
   distL[t][i]=bound;
   release=min(release,lo[i]);
   if(hi[i]>=t&&firstChild[i]>=t)late[t][nl[t]++]=i;
  }
  bound=t;
  int due=t-1;
  for(int j=t;j<n;j++){
   if(due<j)bound=j;
   distR[t][j]=bound;
   due=max(due,hi[j]);
   if(lo[j]<t&&lastParent[j]<t)early[t][ne[t]++]=j;
  }
  slots+=nl[t]*ne[t];if(t)effort+=nl[t-1]*ne[t];
 }
}
inline double raw(int x,int y){return .001*S[x][y]-.000002*scale0*R[x][y];}
void corridor(int quota,bool money){
 int w=max(2,int(sqrt(double(quota)/n))),far=max(1,w*2/5),band=w-far;
 pair<double,int> interest[2][N];
 for(int x=0;x<n;x++){
  int b=a[x],s=side(x-1),z=side(x+1);
  double remove=raw(s,z)-raw(s,b)-raw(b,z);
  double score[2]={-1.e80,-1.e80};
  for(int h=max(lo[x],lastParent[x]+1);h<=min(hi[x],firstChild[x]-1);h++){
   if(abs(h-x)<=band)continue;
   int k=h>x,cut=h+k;
   int u=side(cut-1),v=side(cut);
   ll dc=k?-jump(x,x+1,h+1):jump(x,h,x);
   double gain=money?-double(dc):remove+raw(u,b)+raw(b,v)-raw(u,v)-fee*dc;
   score[k]=max(score[k],gain);
  }
  for(int k=0;k<2;k++)interest[k][x]={score[k]+(money?0:10.*neglog[uint16_t(rng())]),x};
  lo[x]=max(lo[x],x-band);hi[x]=min(hi[x],x+band);
 }
 for(int k=0;k<2;k++){
  sort(interest[k],interest[k]+n,[](auto x,auto y){return x.first>y.first;});
  for(int t=0;t<min(far,n);t++){
   int x=interest[k][t].second;
   if(k)hi[x]=r[a[x]];else lo[x]=l[a[x]];
  }
 }
 for(int i=0;i<n;i++)for(int y:child[a[i]])lo[pos[y]]=max(lo[pos[y]],lo[i]+1);
 for(int i=n;i--;)for(int y:child[a[i]])hi[i]=min(hi[i],hi[pos[y]]-1);
 gather();
}
bool prepare(int quota,bool money){
 scale0=max(1.,.001*eg);fee=scale0/B;
 for(int i=0;i<n;i++){
  int v=a[i];lo[i]=l[v];hi[i]=r[v];
  lastParent[i]=-1;firstChild[i]=n;
  for(int x:parent[v])lastParent[i]=max(lastParent[i],pos[x]);
  for(int x:child[v])firstChild[i]=min(firstChild[i],pos[x]);
 }
 gather();
 if(slots>quota||effort>quota)corridor(quota,money);
 if(!slots||slots>CAP)return false;
 int counter=0,live=0;
 for(int t=0;t<=n;t++){
  fill_n(baseL[t],n,-1);fill_n(baseR[t],n,-1);
  for(int h=0;h<ne[t];h++)baseR[t][early[t][h]]=h;
  for(int h=0;h<nl[t];h++){
   int i=late[t][h];baseL[t][i]=counter;
   for(int z=0;z<ne[t];z++){
    int j=early[t][z];
    bool ok=lo[j]<=distL[t][i]&&hi[i]>=distR[t][j]&&!post[a[i]][a[j]];
    tail[counter++]=ok?0:INF;live+=ok;
   }
  }
 }
 return live>0;
}
// Return the least residual change. With arg: also report a witness
// next rank, either the current hole, natural progression, or new lead.
inline ll future(int i,int t,int j,int *arg=nullptr){
 if(j>t){
  ll b=cost(t,t+1,j),d=cost(i,t+1,j);int x=i;
  if(d!=INF&&(d+=flip(i,t))<b)b=d,x=t;
  if(arg)*arg=x;
  return b;
 }
 ll b=remain[t+1];int x=i;
 for(int q=0;q<ne[t+1];q++){
  int k=early[t+1][q];ll d=cost(i,t+1,k);
  if(d!=INF&&(d+=relay(i,t,k))<b)b=d,x=k;
 }
 if(arg)*arg=x;
 return b;
}
inline ll normal(int t,int *arg=nullptr){
 ll b=remain[t+1];int x=t;
 for(int q=0;q<ne[t+1];q++){
  int j=early[t+1][q];ll d=cost(t,t+1,j);
  if(d!=INF&&(d+=jump(j,t,j))<b)b=d,x=j;
 }
 if(arg)*arg=x;
 return b;
}
bool predict(double until){
 remain[n]=0;int used=0;
 for(int t=n;t--;){
  if(used>=16384){if(sec()>=until)return false;used=0;}
  remain[t]=normal(t);
  used+=nl[t]*(ne[t]+ne[t+1]);
  for(int z=0;z<nl[t];z++){
   int i=late[t][z];
   for(int q=0;q<ne[t];q++){
    int j=early[t][q],id=baseL[t][i]+q;if(tail[id]==INF)continue;
    tail[id]=future(i,t,j);
   }
  }
 }
 return true;
}
bool commit(int *w,ll delta,bool money){
 if(!legal(w))return false;
 int g,e;ll c=fullcost(w,g,e);
 if(c!=ec+delta)return false;
 storeword(w,c,g,e);
 if(money?c>=ec:(c>B||value(c,g,e)<=value(ec,eg,er)))return false;
 copy_n(w,n,a);eg=g;er=e;ec=c;rebuild(0,n);return true;
}
bool rescue(){
 if(remain[0]>=0)return false;
 int i=-1,j=0,w[N];
 for(int t=0;t<n;t++){
  int x;
  if(i<0){
   normal(t,&x);
   if(x>t)i=t,j=x;
  }else{
   future(i,t,j,&x);
   if(j==t){if(x==i)i=-1;else j=x;}
   else if(x==i)i=t;
  }
  w[t]=a[x];
 }
 return commit(w,remain[0],true);
}

struct Pick{
 Label best=EMPTY;int src=-1;
 inline void tryIt(const Label &p,ll cap,const Turn &price,int z){
  if(p.merit>NEG*.5&&p.bill<=cap){
   double h=p.merit+price.price;
   if(h>best.merit||(h==best.merit&&p.bill<best.bill)){
    best={p.bill,h,p.gain+price.gain,p.risk+price.risk};src=z;
   }
  }
 }
 inline Label make(ll d,short &from){
  from=src;best.bill+=d;best.merit-=fee*d;return best;
 }
};
inline Label viaMain(int t,int add,ll d,ll cap,short &from){
 if(!t){
  from=n;return d<=cap?Label{d,-fee*d,0,0}:EMPTY;
 }
 Pick p;auto *price=turns[add];auto *row=ordinary[t&1];cap-=d;
 p.tryIt(row[t-1],cap,price[t-1],t-1);
 for(int q=0;q<nl[t-1];q++){
  int x=late[t-1][q];p.tryIt(row[x],cap,price[x],x);
 }
 return p.make(d,from);
}
inline Label viaH(int i,int t,int j,int add,ll d,ll cap,short &from){
 if(cost(i,t,j)==INF){from=-1;return EMPTY;}
 Pick p;int b=t&1;auto *price=turns[add];cap-=d;
 p.tryIt(run0[b][i][j],cap,price[j],j);
 if(i+1<t)p.tryIt(run1[b][i][j],cap,price[t-1],t-1);
 else for(int q=0;q<nl[t-1];q++){
  int x=late[t-1][q];p.tryIt(run2[b][x][j],cap,price[x],x);
 }
 return p.make(d,from);
}
bool optimize(double until){
 for(int x=0;x<=n;x++){
  int u=side(x),old=side(x+1);
  for(int y=0;y<=n;y++){
   int v=side(y);
   int g=S[u][v]-S[u][old],e=R[u][v]-R[u][old];
   turns[y][x]={.001*g-.000002*scale0*e,g,e};
  }
 }
 ll room=B-ec;
 Label goal{0,value(ec,eg,er),0,0};
 int tBest=0,lastBest=-1,used=0;
 for(int t=1;t<=n;t++){
  if(used>=8192){if(sec()>=until)break;used=0;}
  int b=t&1,u=t-1;ll cap=room-remain[t];
  used+=nl[t]*ne[t]+nl[u]*ne[t];
  auto close=[&](int x,Label p){
   ordinary[b][x]=p;
   if(p.merit<NEG*.5||p.bill>room)return;
   auto &f=turns[t][x];
   p.gain+=f.gain;p.risk+=f.risk;
   p.merit=value(ec+p.bill,eg+p.gain,er+p.risk);
   if(p.merit>goal.merit||(p.merit==goal.merit&&p.bill<goal.bill)){
    goal=p;tBest=t;lastBest=x;
   }
  };
  close(u,viaMain(u,u,0,cap,closeBy[t][u]));
  for(int z=0;z<nl[u];z++){
   int x=late[u][z];
   close(x,viaH(x,u,u,x,0,cap,closeBy[t][x]));
  }
  for(int h=0;h<nl[t];h++){
   int i=late[t][h];
   for(int q=0;q<ne[t];q++){
    int j=early[t][q],id=baseL[t][i]+q;
    if(tail[id]==INF)continue;
    ll limit=room-tail[id];
    if(i==u){
     run0[b][i][j]=viaMain(u,j,jump(j,u,j),limit,father[id][0]);
     for(int k=0;k<nl[u];k++){
      int x=late[u][k],old=number(x,u,j);
      if(old<0){run2[b][x][j]=EMPTY;continue;}
      run2[b][x][j]=viaH(x,u,j,x,0,limit,father[old][2]);
     }
    }else{
     run0[b][i][j]=viaH(i,u,u,j,relay(i,u,j),limit,father[id][0]);
     run1[b][i][j]=viaH(i,u,j,u,flip(i,u),limit,father[id][1]);
    }
   }
  }
 }
 if(!tBest)return false;
 int w[N],i=-1,j=0,z=lastBest;copy_n(a,n,w);
 for(int t=tBest;t>0;t--){
  if(z<0||z>=n)return false;
  w[t-1]=a[z];
  if(i<0){
   if(z>=t)return false;
   if(z<t-1)i=z,j=t-1;
   z=closeBy[t][z];
  }else{
   int id=number(i,t,j);if(id<0)return false;
   if(z==j){
    z=father[id][0];
    if(i==t-1)i=-1;else j=t-1;
   }else if(i==t-1){
    i=z;int before=number(i,t-1,j);if(before<0)return false;
    z=father[before][2];
   }else{
    if(z!=t-1)return false;
    z=father[id][1];
   }
  }
 }
 int g,e;fullcost(w,g,e);
 if(g!=eg+goal.gain||e!=er+goal.risk)return false;
 return commit(w,goal.bill,false);
}
bool run(int quota,double until,bool money=false){
 if(sec()>=until||!prepare(quota,money)||sec()>=until)return false;
 if(!predict(until))return false;
 if(money)return rescue();
 return ec<=B&&sec()<until&&optimize(until);
}
}

// SLIPDOCK. Allocate overlap rights for early admissions by sending H
// units through interval options. Then keep ALL missing-lane compositions
// within the resulting one-sided calendar. Absolute delay is not clipped.
namespace slip {
constexpr int H=8,D=1560,K=32;
int allowance[N],unlock[N][K],bars[N],C[42][H+2],size[H+1];
struct Multi{unsigned char q[H+1];};
Multi digits[H+1][D];
int width;
ll total[N],tail[N][D];
unsigned char from[N][D][K];
double fee,tau;
struct Label{ll dc;double val;int g,e;};
struct Set{Label p[K];unsigned mask;};
Set bank[2][D];
inline double raw(int u,int v){return .001*S[u][v]-.000002*tau*R[u][v];}
struct Link{int v,b,cap;ll cost;};
vector<Link> adj[2*N];
inline void add(int i,int j,int cap,ll c){
 int a=adj[i].size(),b=adj[j].size();
 adj[i].push_back({j,b,cap,c});adj[j].push_back({i,a,0,-c});
}
// LOCKSTEP. The H-th latest ancestor is a mandatory opening floor.
// Strict isotone marginal values force every min-cost calendar to be
// a weak topological order. Tightening keeps exactly the same real words.
int beginAt[N],coin[N][N];
void dispatch(){
 int end=2*n;
 for(int t=0;t<=end;t++)adj[t].clear();
 for(int x=n;x--;){
  add(2*x,2*x+2,width,0);int i=a[x];
  int h=l[i],cnt=0,u=side(x-1),v=side(x+1);
  for(int q=x;q-->h;)if(pre[i][a[q]]&&++cnt==width){h=q;break;}
  beginAt[i]=h;
  if(h>=x)continue;
  add(2*x-1,2*x,1,0);
  double loss=raw(u,i)+raw(i,v)-raw(u,v);
  ll pts=0;
  for(int k=x-1;k>=h;k--){
   int j=a[k],s=side(k-1);
   ll dc=ll(o[i])*(P[x]-P[k])-ll(p[i])*(O[x]-O[k]);
   double z=raw(s,i)+raw(i,j)-raw(s,j)-loss-fee*dc;
   double chance=exp(clamp(z/max(.4,.59*bridge::spread),-7.,4.));
   int unit=1+int(12000.*chance*(.35+neglog[uint16_t(rng())]));
   for(int b:child[i])if(beginAt[b]<=k)unit=max(unit,coin[b][k]+1);
   int b=nxt[i];
   if(b>=0&&beginAt[b]<=k)unit=max(unit,coin[b][k]+1);
   coin[i][k]=unit;
   pts+=unit;
   add(2*k,2*x-1,1,-pts);
  }
 }
 ll dual[2*N]={};
 for(int u=0;u<=end;u++)for(auto &e:adj[u])
  if(e.cap)dual[e.v]=min(dual[e.v],dual[u]+e.cost);
 for(int i=0;i<width;i++){
  ll d[2*N];int go[2*N],way[2*N];fill_n(d,end+1,INF);d[0]=0;
  priority_queue<pair<ll,int>> pq;pq.emplace(0,0);
  while(!pq.empty()){
   auto [r,u]=pq.top();pq.pop();if(-r!=d[u])continue;
   int j=0;
   for(auto &e:adj[u]){
    if(e.cap){
     ll z=d[u]+dual[u]+e.cost-dual[e.v];
     if(z<d[e.v]){d[e.v]=z;go[e.v]=u;way[e.v]=j;pq.emplace(-z,e.v);}
    }
    ++j;
   }
  }
  for(int u=0;u<=end;u++)if(d[u]<INF)dual[u]+=d[u];
  for(int j=end;j;){
   int u=go[j];auto &e=adj[u][way[j]];--e.cap;++adj[j][e.b].cap;j=u;
  }
 }
 for(int x=0;x<n;x++){
  int k=x;
  if(x)for(auto &e:adj[2*x-1])if(e.cap&&e.v<2*x-1)k=e.v/2;
  int i=a[x];
  for(int u:parent[i])k=max(k,allowance[pos[u]]+1);
  if(ix[i])k=max(k,allowance[pos[cs[cc[i]][ix[i]-1]]]+1);
  allowance[x]=k;
 }
}
void calendar(){
 for(int t=0;t<=n;t++){
  total[t]=0;bars[t]=-t;fill_n(unlock[t],nc,0);
  for(int x=0;x<n;x++)if(allowance[x]<t){
   ++bars[t];++unlock[t][cc[a[x]]];total[t]+=o[a[x]];
  }
 }
 for(int h=0;h<=width;h++){
  size[h]=h?C[nc+h-1][h]:1;
  for(int id=0;id<size[h];id++){
   int v=id,y=nc+h-2;
   for(int k=h;k;k--){
    while(C[y][k]>v)--y;
    digits[h][id].q[k-1]=y-k+1;v-=C[y][k];--y;
   }
  }
 }
}
inline int rank0(const Multi &q,int h){
 int v=0;for(int i=0;i<h;i++)v+=C[q.q[i]+i][i+1];return v;
}
template<bool price>bool solve(double until){
 if constexpr(price){bank[0][0].mask=1u<<nc;bank[0][0].p[nc]={0,0,Q,0};}
 else tail[n][0]=0;
 for(int step=0;step<n;step++){
  if(!(step&3)&&sec()>=until)return false;
  int t=price?step:n-1-step,h=bars[t],k=bars[t+1],cnt[K];
  auto *src=bank[t&1],*dst=bank[1-(t&1)];
  if constexpr(price)for(int j=0;j<size[k];j++)dst[j].mask=0;
  copy_n(unlock[t],nc,cnt);
  Multi add{};int used=0;
  for(int c=0;c<nc;c++)if(unlock[t+1][c]>cnt[c])add.q[used++]=c;
  for(int id=0;id<size[h];id++){
   if constexpr(price){if(!src[id].mask)continue;}
   else tail[t][id]=INF;
   const auto &q=digits[h][id];ll mass=total[t];bool ok=true;
   for(int z=0;z<h;z++){
    int c=q.q[z];
    if(--cnt[c]<0)ok=false;
    else mass-=o[cs[c][cnt[c]]];
   }
   if(ok){
    Multi all{};int i=0,j=0;
    for(int z=0;z<=k;z++){
     if(i<h&&(j==used||q.q[i]<add.q[j]))all.q[z]=q.q[i++];
     else all.q[z]=add.q[j++];
    }
    int target=0;
    for(int z=1;z<=k;z++)target+=C[all.q[z]+z-1][z];
    for(int z=0;z<=k;z++){
     int c=all.q[z];
     if(z){
      target+=C[all.q[z-1]+z-1][z]-C[c+z-1][z];
      if(c==all.q[z-1])continue;
     }
     int x=cs[c][cnt[c]];
     if(t<l[x]||t>r[x]||tail[t+1][target]==INF)continue;
     bool can=true;
     for(int u:parent[x])if(cnt[cc[u]]<=ix[u]){can=false;break;}
     if(!can)continue;
     ll dc=(mass-O[pos[x]])*p[x],cost=dc+tail[t+1][target];
     if constexpr(!price)tail[t][id]=min(tail[t][id],cost);
     else{
      ll room=B-ec-cost;
      int who=-1;double best=-1.e85;
      for(unsigned mask=src[id].mask;mask;mask&=mask-1){
       int b=__builtin_ctz(mask);auto &s=src[id].p[b];
       if(s.dc>room)continue;
       int y=b==nc?n:cs[b][cnt[b]-1];
       double val=s.val+raw(y,x);
       if(val>best)best=val,who=b;
      }
      if(who>=0){
       auto &s=src[id].p[who];
       int y=who==nc?n:cs[who][cnt[who]-1];
       dst[target].mask|=1u<<c;
       dst[target].p[c]={s.dc+dc,best-fee*dc,s.g+S[y][x],s.e+R[y][x]};
       from[t+1][target][c]=who;
      }
     }
    }
   }
   for(int z=0;z<h;z++)++cnt[q.q[z]];
  }
 }
 return true;
}
bool execute(double until){
 start();tau=max(1.,.001*eg);fee=tau/B;
 dispatch();calendar();
 if(!solve<false>(until)||tail[0][0]>B-ec||!solve<true>(until))return false;
 auto &last=bank[n&1][0];int b=-1;double score=high;
 for(unsigned m=last.mask;m;m&=m-1){
  int j=__builtin_ctz(m);auto s=last.p[j];double u=value(ec+s.dc,s.g,s.e);
  if(u>score)score=u,b=j;
 }
 if(b<0)return false;
 int cnt[K],word[N],id=0;Multi q{};
 for(int c=0;c<nc;c++)cnt[c]=cs[c].size();
 for(int t=n;t;t--){
  if(b>=nc||!cnt[b])return false;
  word[t-1]=cs[b][--cnt[b]];
  b=from[t][id][b];
  int h=0;
  for(int c=0;c<nc;c++)for(int j=cnt[c];j<unlock[t-1][c];j++)q.q[h++]=c;
  id=rank0(q,h);
 }
 double old=high;keep(word);return high>old;
}
double reserve(){
 if(nc<=1||nc>=K)return 0;
 for(int i=0;i<42;i++){
  C[i][0]=1;
  for(int j=1;j<=min(i,H+1);j++)C[i][j]=C[i-1][j]+C[i-1][j-1];
 }
 width=H;
 while(width&&C[nc+width-1][width]>D)--width;
 return .043+.00000068*n*C[nc+width-1][width];
}
}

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
inline bool single(){
 int i=rnd(n),v=a[i];bool f=rnd(2);int span=f?r[v]:l[v];
 if(f){for(int u:child[v])span=min(span,pos[u]-1);span-=i;}
 else{for(int u:parent[v])span=max(span,pos[u]+1);span=i-span;}
 if(span<1)return false;
 int draw=rnd(8);
 int d=1+rnd(draw<2?span:draw<5?min(span,12):draw<6?min(span,4):1+rnd(span));
 if(d>1&&rnd(2))return exchange(i,f?i+d:i-d);
 if(f)return rotateAt(i,i+1,i+d+1);
 return rotateAt(i-d,i,i+1);
}
void anneal(double until,double startT,double endT){
 double t0=sec();if(t0>=until)return;
 start();double x=0,logratio=log(endT/startT);
 bool rescue=ec>B;
 while(x<1){
  temp=startT*exp(logratio*x);
  for(int j=0;j<1536;j++){
   if(rnd(3))step();else single();
   if(rescue&&bestcost<=B)return;
  }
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
 if(bestcost>B){
  refine::greedyFee(.15);
  refine::start();
  for(int j=0;j<4&&bestcost>B;j++)
   if(!refine::weave::pack<true,false>(refine::weave::CELLS,0,1,.24))break;
  if(bestcost>B)refine::keel::run(refine::keel::CAP,.48,true);
 }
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
 if(limit-t>.65&&nc<=48){
  int width=nc<16?160:76;
  beam(width,(B-base<.16*B)?2:1,true,t+min(.221,(limit-t)*.13));
 }
 t=sec();if(limit<=t)return;
 double sigma=refine::bridge::deviation(.001*Q+85.*(n-1));
 refine::anneal(t+.246*(limit-t),.50*sigma,.038*sigma);
 if(limit-sec()>.32){
  refine::start();refine::weave::score(1800000,0,1,min(limit-.13,sec()+.059));
 }
 if(limit-sec()>.45){
  double gate=sec()+.096;refine::start();
  for(int k=0;k<3;k++)if(!refine::keel::run(435000,gate))break;
 }
 double hold=refine::slip::reserve();
 double stop=limit-.135;
 if(stop-sec()>hold+.22){
  refine::bridge::cross(stop-hold);
  if(hold&&sec()<stop)for(int k=0;k<4&&sec()<stop;k++){
   if(!refine::slip::execute(stop)&&k>0)break;
  }
 }else refine::bridge::cross(stop);
 refine::start();
 for(int k=0;k<4;k++)if(!refine::keel::run(560000,limit-.029))break;
 refine::start();
 for(int k=0;k<3;k++)if(!refine::weave::score(refine::weave::CELLS,0,1,limit))break;
}
int main(){
 read();prepare();search();
 auto ans=(bestcost<=B?best:cheapest);
 for(int i=0;i<n;i++)printf("%d%c",ans[i]+1,i+1==n?'\n':' ');
}
