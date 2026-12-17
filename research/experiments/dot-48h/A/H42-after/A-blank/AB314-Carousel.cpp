// AB314 Carousel: a marked seam, two conditional cuts and a moving strand.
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

// The open state is one real seam of an otherwise legal order.
// Moving it never assumes the other seam prices stayed fixed.
inline double price(int i,int j,int P0,ll W0){
 return red0[i][j]+rate*((p[i]+p[j])*W0-(Y[i]+Y[j])*P0);
}
inline double cutPrice(int k){return price(side(k-1),side(k),P[k],WX[k]);}

// CAROUSEL. A state has one marked physical seam g. Select a strand A
// starting at g in either orientation. The complement is an oriented
// circle. Choose its reinsertion site among permanent tips and one
// auxiliary circular window. Keep the mark moving with A.
namespace carousel {
constexpr int TIP=6;
float pick[2][N][N],gumbel[65536];
unsigned char tip[2][N][N];
double shortMass[N];
int shortLen[16];
bool allFree;
inline int bucket(int r,int count){
 return min(count,r<2?1:r<5?3:r<8?7:r<10?14:r<12?28:r<13?56:r<14?111:count);
}
void build(){
 allFree=true;
 for(int i=0;i<n;i++)if(l[i]||r[i]!=n-1||!parent[i].empty())allFree=false;
 for(int i=0;i<65536;i++)gumbel[i]=-log(neglog[i]);
 for(int s=0;s<16;s++){
  int len=min(n,s<6?1:s<9?2:s<11?4:s<12?8:s<13?14:s<14?29:s<15?73:n);
  shortLen[s]=len;
  for(int k=1;k<=len;k++)shortMass[k]+=.5/(16*len);
 }
 for(int d=0;d<2;d++)for(int v=0;v<=n;v++){
  int *a=d?inList[v]:outList[v],count=d?il[v]:ol[v];
  fill_n(pick[d][v],n+1,(count?.5/16:.5)/(n+1));
  for(int k=0;k<min(TIP,count);k++)tip[d][v][a[k]]=1;
  for(int k=0;k<15&&count;k++){
   int h=bucket(k,count);
   for(int j=0;j<h;j++)pick[d][v][a[j]]+=.5/(16*h);
  }
 }
}
inline double credit(double q){return min(28.+3.65*temp,.86*max(q,0.));}
inline bool safe(int x,int y,int z){
 if(allFree)return true;
 for(int k=x;k<y;k++)if(k+z-y>r[a[k]])return false;
 for(int k=y;k<z;k++)if(k-y+x<l[a[k]])return false;
 if(y-x<=z-y){
  for(int k=x;k<y;k++)for(int v:child[a[k]])if(pos[v]>=y&&pos[v]<z)return false;
 }else{
  for(int k=y;k<z;k++)for(int v:parent[a[k]])if(pos[v]>=x&&pos[v]<y)return false;
 }
 return true;
}
template<bool rev> inline int tail(int h){return side(rev?h:h-1);}
template<bool rev> inline int head(int h){return side(rev?h-1:h);}
template<bool rev> inline int cut(int y){return y==n?(rev?0:n):pos[y]+int(rev);}
template<bool rev> inline int dist(int g,int h){int x=rev?g-h:h-g;return x<0?x+n+1:x;}
template<bool rev> inline int add(int g,int d){
 int h=rev?g-d:g+d;
 return h<0?h+n+1:h>n?h-n-1:h;
}
struct Move{int x,y,z,gap,dg,de;ll dc;};
template<bool rev> void spin(int &g){
 int f=tail<rev>(g),h;
 if(rnd(2)){
  int count=rev?il[f]:ol[f],k=rnd(16);
  int v=(!count||k==15)?rnd(n+1):(rev?inList[f]:outList[f])[rnd(bucket(k,count))];
  h=cut<rev>(v);
 }else h=add<rev>(g,1+rnd(shortLen[rnd(16)]));
 if(h==g)return;
 int d=dist<rev>(g,h),length=n+1-d;
 if(length<=1)return;
 int old=head<rev>(h),last=tail<rev>(h);
 if(!arc[rev?old:f][rev?f:old])return;
 // The auxiliary window is uniform among all starts for a tip, but must
 // cover the current site for a non-tip. A tip gets weight width/length.
 int *list=rev?inList[last]:outList[last],count=min(TIP,rev?il[last]:ol[last]);
 int draw=rnd(8);
 int width=min(length,draw<4?5:draw<6?9:draw<7?17:31);
 bool central=tip[rev][last][old];
 int start=central?rnd(length):length-rnd(width);
 double correction=log(double(width)/length);
 double prior=shortMass[d];
 double peak=credit(cutPrice(g))+temp*(log(prior+pick[rev][f][old])+(central?correction:0)+gumbel[uint16_t(rng())]);
 Move best={};
 int at=start;
 for(int s=-count;s<width;s++){
  int k,w;bool top=s<0;
  if(top){
   w=list[s+count];k=cut<rev>(w);
   if(dist<rev>(h,k)>=length)continue;
  }else{
   if(at==length)at=0;
   k=add<rev>(h,at++);w=head<rev>(k);
   if(tip[rev][last][w])continue;
  }
  if(k==h)continue;
  int b=tail<rev>(k);
  int x=min(g,min(h,k)),z=max(g,max(h,k)),y=g+h+k-x-z;
  int u=a[x],v=a[y-1],p1=a[y],p2=a[z-1],pr=side(x-1),ne=side(z);
  if(!arc[pr][p1]||!arc[p2][u]||!arc[v][ne])continue;
  if(x<l[p1]||z-1>r[v]||x+z-y>r[u]||x+z-y-1<l[p2])continue;
  ll dc=ll(O[z]-O[y])*(P[y]-P[x])-ll(O[y]-O[x])*(P[z]-P[y]);
  if(ec+dc>B)continue;
  int dg=change3(S,pr,u,v,p1,p2,ne),de=change3(R,pr,u,v,p1,p2,ne);
  int dest;double q;
  if(g==(rev?x:y)){dest=x;q=price(pr,p1,P[x],WX[x]);}
  else if(g==(rev?y:z)){dest=z;q=price(v,ne,P[z],WX[z]);}
  else{dest=x+z-y;q=price(p2,u,P[x]+P[z]-P[y],WX[x]+WX[z]-WX[y]);}
  double gain=scale*(log((eg+dg+.001)/(eg+.001))-dc*invB-.000002*de);
  double key=gain+credit(q)+temp*(log(prior+pick[rev][b][w])+(top?correction:0)+gumbel[uint16_t(rng())]);
  if(key<=peak||!safe(x,y,z))continue;
  peak=key;best={x,y,z,dest,dg,de,dc};
 }
 if(best.z){
  rotate(a+best.x,a+best.y,a+best.z);rebuild(best.x,best.z);
  save(best.dc,best.dg,best.de);g=best.gap;
 }
}
inline void burst(){
 int g=-1;
 const double toll=7+.77*temp;
 for(int k=0;k<66;k++){
  int turn=rnd(16);
  if(turn<3){
   if(g<0){
    int t=rnd(n+1);
    if(credit(cutPrice(t))+temp*neglog[uint16_t(rng())]>=toll)g=t;
   }else if(toll+temp*neglog[uint16_t(rng())]>=credit(cutPrice(g)))g=-1;
  }else if(g>=0){
   if(turn==3){
    int t=rnd(n+1);
    if(credit(cutPrice(t))+temp*neglog[uint16_t(rng())]>=credit(cutPrice(g)))g=t;
   }else if(turn<10)spin<false>(g);else spin<true>(g);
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
 int pulse=0,pulses=clamp(int((until-t0)*7),0,16);
 while(x<1){
  temp=startT*exp(logratio*x);
  if(rescue){for(int k=0;k<1536;k++)step();}
  else if(pulse<pulses&&x>(pulse+.6)/(pulses+.5)){
   ++pulse;
   double jitter=pulse%3?min(6.6,.86*temp+.45):0;
   double penalty=jitter?.76+rf()*.48:1;
   weave::score(210000+rnd(770000),jitter,penalty,min(until,sec()+.032));
  }else for(int k=0;k<10;k++){
   for(int j=0;j<(nc<22?24:11);j++)step();
   carousel::burst();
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
 if(bestcost>B){
  refine::greedyFee(.15);
  refine::start();
  for(int j=0;j<4&&bestcost>B;j++)
   if(!refine::weave::pack<true,false>(refine::weave::CELLS,0,1,.32))break;
 }
 edges();bool priced=prices();refine::carousel::build();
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
 double prep=min(t+.278,t+.132*(limit-t));
 refine::start();
 for(int k=0;k<3;k++)
  if(!refine::weave::score(refine::weave::CELLS,0,1,prep))break;
 double end1=t+(limit-t)*.51;
 refine::anneal(end1,nc<20?5.6:6.6,.36);
 if(limit-sec()>.52)beam(144,3,true,min(limit-.4,sec()+.25),nc<20?20:8,.03);
 t=sec();
 refine::anneal(t+(limit-t)*.62,3.6,.18);
 if(limit-sec()>.26)beam(102,1,true,min(limit-.14,sec()+.155),4);
 refine::anneal(limit-.157,1.65,.038);
 refine::start();
 for(int k=0;k<4;k++)
  if(!refine::weave::score(refine::weave::CELLS,0,1,limit))break;
 if(sec()+.013<limit)refine::anneal(limit,.84,.035);
}
int main(){
 read();prepare();search();
 auto ans=(bestcost<=B?best:cheapest);
 for(int i=0;i<n;i++)printf("%d%c",ans[i]+1,i+1==n?'\n':' ');
}
