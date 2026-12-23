#define REED_BANK 1
#define REED_CONTACT 1
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <vector>
#include <array>
#include <bitset>
#include <numeric>
#include <cassert>
#pragma GCC optimize("O1,no-unroll-loops")
using namespace std;using ll=long long;constexpr int N=508;double LIMIT=4.52;
inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}namespace Input {char buf[1<<16];int x=0,y=0;
inline int next(){if(x>=y){x=0;y=(int)fread(buf,1,sizeof buf,stdin);if(!y)return 0;}return buf[x++];}
ll read(bool f=false){int c=next();while(c<=32&&c)c=next();ll a=0;while(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){int k=1000;a*=k;if(c=='.'){c=next();while(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}return a;}}
uint64_t seed=14536031621304249141ULL;inline uint32_t rng(){seed^=seed<<7;seed^=seed>>9;return (uint32_t)seed;}
inline int pick(int n){return int((uint64_t(rng())*n)>>32);}inline double uni(){return (rng()+.5)*0x1p-32;}
struct Edge{int g,e;};inline Edge operator+(Edge a, Edge b){return {a.g+b.g,a.e+b.e};}
inline Edge operator-(Edge a, Edge b){return {a.g-b.g,a.e-b.e};}struct Node{int l,r,o,p;vector<int> pre,suc;};
int n,m;ll B,Cbase;double invB;Node V[N];int Q; Edge E[N][N];int top[N],nt;bitset<N> anc[N],desc[N];int dl[N];
struct Plan {int a[N]={};ll c=0; int g=0,e=0;void assess(){c=Cbase;g=Q;e=0;ll o=0;for(int i=1;i<=n;++i){
int x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
double value()const{return (g==0&&n>1?-60.:log((double)max(g,1)))-c*invB-.000002*e;}} cur,best,cheap;
double bestVal=-1e60;bool feasible=false;void read(){using Input::read;n=read();ll L=read(); B=read();invB=1./B;
for(int i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].g=read(1);
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(int i=1;i<=m;++i){int u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}int cnt[N];
for(int i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(int)V[i].pre.size()))top[nt++]=i;}for(int i=0;i<n;++i){
int x=top[i];V[x].l=max(V[x].l,1+(int)anc[x].count());
for(int y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
for(int i=n-1;i>=0;--i){int x=top[i];V[x].r=min(V[x].r,n-(int)desc[x].count());
for(int y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}void retain(){
if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){double v=cur.value();if(v>bestVal){feasible=true;best=cur;bestVal=v;}}}
namespace Density {struct Arc{int u,rev;ll flow;};struct Cut{vector<Arc> adj[N+2];int lev[N+2],pos[N+2],q[N+2];
static constexpr int S=0,T=N;void add(int x,int y,ll cap){
adj[x].push_back({y,int(adj[y].size()),cap});adj[y].push_back({x,int(adj[x].size())-1,0});}bool bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;int h=0,t=1;while(h<t){int x=q[h++];
for(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}return lev[T];}ll push(int x,ll cap){
if(x==T)return cap;for(int& k=pos[x];k<(int)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;return z;}}}lev[x]=0;return 0;}void run(){
while(bfs()){memset(pos,0,sizeof pos);while(push(S,1LL<<60)>0){}}}};Cut net;int mark[N],version;double pr[N];
void split(const vector<int>& s){ll O=0,P=0;++version;
for(int x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();for(int x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);for(int y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();vector<int> a,b;for(int x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);return;}}double f=5.*P/(O+5.*P);for(int x:s)pr[x]=f;}
void compute(){vector<int> all(n);iota(all.begin(),all.end(),1);split(all);}}bool tile(int l,int r,double end){
int k=r-l+1;if(k<2||k>20)return false;int id[N]={},pr[21]={},ok[21]={};int a[21];
for(int i=0;i<k;++i){int x=cur.a[l+i];a[i]=x;id[x]=1<<i;}for(int i=0;i<k;++i){
int x=a[i];for(int y:V[x].pre)pr[i]|=id[y];for(int j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
const int L=1<<k;constexpr ll inf=1LL<<61;static ll f[1<<20];static int poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(int s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)return false;
int v=ok[__builtin_popcount(s)]&~s;while(v){int j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)continue;
int t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)return false;int z=L-1;for(int i=r;i>=l;--i){int j=from[z];z^=1<<j;cur.a[i]=a[j];}return true;}
void tiled(double end){int rmax=0,l=1;for(int i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[cur.a[i]].r);
if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}namespace Block {using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;int next[N],prev[N],high=0,cursor=0,rank=0;void open(){next[0]=1;for(int t=1;t<=n;++t){
next[t]=t+1;prev[t]=t-1;int q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}void put(int x){
int q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;return;}
q=__builtin_ctzll(mask);bits=free[q];}int j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}
int start(int d){if(d<=0)return 1;while(rank<d)++rank,cursor=next[cursor];while(rank>d)--rank,cursor=prev[cursor];
return cursor+1;}};Bits support(const int* jobs,int k){if(k<1||k>n)return {};int l=1,r=n+1-k;Bits pin,pre,post;
for(int i=0;i<k;++i){int x=jobs[i];if(pin[x]||pre[x])return {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)return {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())return {};int head[N]{},link[N]{};
for(int i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);int d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)return {};Lot p;p.open();int m=0,delta[N]{};for(int b=1;b<=n;++b){
for(int j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}int h=b-k+1;if(!m||p.high<h)continue;
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(int t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}return ans;}}namespace Frame {constexpr int K=20;
using U=unsigned;int left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;int width;bool tighten(double end){for(int i=1;i<=n;++i){if(!(i&31)&&cpu()>end)return false;
auto support=Block::support(&i,1);if(support.none())return false;int a=1,b=n;while(!support[a])++a;
while(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(int i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}return true;}ll tab[K][2][1024];
inline ll at(int s,int c,int j){return regret[order[s][c]][order[s][j]];}bool solve(double end){width=0;
int id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);for(int t=1;t<=n;++t){
for(int x=1;x<=n;++x)if(V[x].l==t){int h=__builtin_ctz(~U(used));if(h==K){width=K+1;return false;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(int j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)return false;ll lower=Cbase;for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
int u=V[i].o*V[j].p,v=V[j].o*V[i].p;int best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)return false;
const int size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;int frequency[K+1]={},total=0,done=0;
vector<int> key(size);for(int j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;for(int t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)return false;
constexpr ll inf=1LL<<61;vector<unsigned char> history(total);
vector<ll> cost[]={vector<ll>(size,inf),vector<ll>(size,inf)};vector<int> live[2];
cost[0][0]=lower;live[0].push_back(0);for(int t=1;t<=n;++t){if(cpu()>end)return false;
int a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];for(int h=0;h<width;++h)if(slot[t]>>h&1){int x=order[t][h],q=0;
for(int y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(int j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(int j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(int j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}for(int s:live[a]){
if(!(++states&8191)&&cpu()>end)return false;ll value=cost[a][s];cost[a][s]=inf;
int choices=slot[t]&~s,must=choices&drop[t];if(must){if(must&(must-1))continue;choices=must;}while(choices){
int h=__builtin_ctz(choices);choices&=choices-1;if(pred[t][h]&~s)continue;int next=(s|(1<<h))&~drop[t];++arcs;
ll v=value+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;continue;}if(v>=cost[b][next])continue;
if(cost[b][next]==inf)live[b].push_back(next);cost[b][next]=v;history[base[t]+key[next]]=h;}}
if(live[b].empty())return false;}Plan q=cur;int s=0;for(int i=n;i;--i){int h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)return false;int rank[N]={};
for(int i=1;i<=n;++i){int x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)return false;
for(int y:V[x].pre)if(!rank[y])return false;rank[x]=i;}cur=q;retain();return true;}void rescue(double end){
if(!tighten(end))return;cur=cheap;tiled(end);if(!feasible)solve(end);}}double priority[N];
void construct(double noise,bool iso=false){int cnt[N],rem[N]={};double pri[N];ll O[N],P[N];for(int i=n-1;i>=0;--i){
int x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](int i,int j){return O[i]*P[j]<O[j]*P[i];});
for(int y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(int t=1;t<=n;++t){int limit=t,q=0;while(limit<n&&(q+=rem[limit])<limit-t+1)++limit;double key=-1.e80;int x=0;
for(int j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
int ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];int sl[N],sr[N];Edge lost[N];int tmp[N];inline int le(int x){
int v=leftEnd[x];if(v)return v;v=V[x].l;for(int y:V[x].pre)v=max(v,ix[y]+1);return leftEnd[x]=v;}inline int ri(int x){
int v=rightEnd[x];if(v)return v;v=V[x].r;for(int y:V[x].suc)v=min(v,ix[y]-1);return rightEnd[x]=v;}
inline void rebuild(int l,int r,bool reset=false){int* a=cur.a;for(int i=l;i<=r;++i){
int x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){for(int u:h.pre)rightEnd[u]=0;for(int u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}void reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}
inline bool shift(int b,int c,int d){if(!d)return true;int* z=d>0?sr:sl;int h=abs(d);
for(int j=b+1;j<=c;++j)if(z[j]<h)return false;return true;}inline bool fwd(int a,int b,int d){
if(b==a+1)return ri(cur.a[b])>=d;for(int i=b;i>a;--i){if(sr[i]<d-b)return false;
for(int j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)return false;}return true;}inline bool rev(int a,int c,int d){
if(c+1==d)return le(cur.a[d])<=a+1;for(int i=c+1;i<=d;++i){if(sl[i]<c-a)return false;
for(int j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)return false;}return true;}
#pragma GCC push_options
#pragma GCC optimize("O2,no-unroll-loops")
struct Move {int a,b,c,d;ll dc;Edge dx;
inline bool ok() const {if(b==c){if(b-a<=d-c)return fwd(a,b,d)&&shift(c,d,a-b);return rev(a,c,d)&&shift(a,b,d-c);}
return fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}inline void eval(){int* p=cur.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}inline void apply(){int* p=cur.a;int x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
for(int i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){
int u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;for(int k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};double edgeScale=1;int topK[N],nbr[N][N];void lists(double price){double s=0,s2=0;int count=0;
for(int i=1;i<=n;++i){auto h=[&](int j){return E[i][j].g-price*.000002*E[i][j].e;};int t=0;
for(int j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) continue;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++count;}
sort(nbr[i],nbr[i]+t,[&](int x,int y){return h(x)>h(y);});topK[i]=t;}
if(count)edgeScale=max(50.,sqrt(max(0.,s2/count-(s/count)*(s/count))));}inline int drawSpan(int h){int t=rng()&7;
if(t<2)return h;if(t<5)return min(h,12);if(t==5)return min(h,4);return 1+pick(h);}
inline int length(){return 1+__builtin_ctz((rng()&0x3fff)|0x4000);}inline bool suggest(Move& u,int kind){
int i=1+pick(n),x=cur.a[i];if(kind<4){bool dir=rng()&1;int h=dir?ri(x)-i:i-le(x);if(h<1)return false;
int j=1+pick(drawSpan(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)return false;int j=i+1+pick(drawSpan(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
int l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)return false;u.b=u.a+l;u.c=u.d-r;}}else{
int k=topK[x];if(!k)return false;int v=nbr[x][pick(min(k,8+pick(48)))];int j=ix[v];if(i+1==j)return false;
int t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}return true;}ll tries=0,legal=0,applied=0;
double logt[65536];void anneal(double start,double stop,bool cost){if(!(stop>start))return;
double initial=cost?2.5e8:edgeScale*.65;double terminal=cost?4e4:edgeScale*.038;for(int batch=0;;++batch){
double f=(cpu()-start)/(stop-start);if(!(f<1.))break;double T=initial*pow(terminal/initial,f);for(int k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())continue;++legal;v.eval();if(!cost&&cur.c+v.dc>B)continue;
double diff=cost?-double(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])continue;v.apply();++applied;retain();if(cost&&feasible)return;}}}

#pragma GCC pop_options
namespace QuickSep {
using I=__int128_t;struct Z{int l,r,g,e;ll c;};
struct Stats{long long probes,atomic,tangent,states,valid,capped;};static Stats cnt;
static struct Cache{bool on;Plan a;int pos[N],o[N],p[N],g[N],e[N];ll c[N];}st;
bool eq(const Plan&a,const Plan&b){return memcmp(a.a+1,b.a+1,n*sizeof(int))==0;}
bool geometry(const Plan&a){int seen[N]{};for(int i=1;i<=n;++i){int x=a.a[i];if(x<1||x>n||seen[x]||i<V[x].l||i>V[x].r)return false;for(int v:V[x].pre)if(!seen[v])return false;seen[x]=1;}return true;}
bool load(const Plan&r){if(st.on&&r.c==st.a.c&&r.g==st.a.g&&r.e==st.a.e&&eq(r,st.a))return true;if(r.c>B||!geometry(r))return false;st.on=true;st.a=r;
 for(int j=1;j<=n;++j){int x=r.a[j];st.pos[x]=j;st.c[j]=st.c[j-1]+ll(st.o[j-1])*V[x].p;st.o[j]=st.o[j-1]+V[x].o;st.p[j]=st.p[j-1]+V[x].p;auto z=E[r.a[j-1]][x];st.g[j]=st.g[j-1]+z.g;st.e[j]=st.e[j-1]+z.e;}return true;}
I t(const Z&q,int mass){return I(500000)*B*q.g-I(mass)*(I(500000)*q.c+I(B)*q.e);}
bool offer(const Plan&r,const Plan&b,Plan&out,double threshold,double stop){++cnt.probes;if(!load(r)||cpu()>=stop)return false;int hi=0,last=0,k=0;Z v[N];unsigned char seen[N]{};
 for(int i=1;i<=n+1;++i){if(i<=n){int y=b.a[i];if(y<1||y>n||seen[y])return false;seen[y]=1;hi=max(hi,st.pos[y]);if(hi!=i||r.a[i]!=y)continue;}if(i-last>1)v[k++]={last+1,i-1,0,0,0};last=i;}
 if(k<2){++cnt.atomic;return false;}bool pos=false;for(int j=0;j<k;++j){auto&q=v[j];int l=q.l,R=q.r,oo=0;
  q.c=-(st.c[R]-st.c[l-1]-ll(st.o[l-1])*(st.p[R]-st.p[l-1]));q.g=st.g[l-1]-st.g[R];q.e=st.e[l-1]-st.e[R];
  for(int i=l;i<=R;++i){int x=b.a[i];q.c+=ll(oo)*V[x].p;oo+=V[x].o;auto e=E[b.a[i-1]][x];q.g+=e.g;q.e+=e.e;}auto e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;pos|=t(q,r.g)>0;}
 if(!pos){++cnt.tangent;return false;}int cap=min(12,k);cnt.capped+=cap<k;double mx=max(threshold,r.value());if(b.c<=B)mx=max(mx,b.value());bool got=false;for(int home=0;home<(k>cap?2:1);++home){int ix[N];iota(ix,ix+k,0);if(cap<k){auto rate=[&](int a){auto w=t(v[a],home?b.g:r.g);return home?-w:w;};sort(ix,ix+k,[&](int a,int b){I x=rate(a),y=rate(b);return x!=y?x>y:a<b;});}
  const Plan&a=home?b:r;const Plan&c=home?r:b;ll fee=a.c;int g=a.g,e=a.e;unsigned mask=0,bestmask=0;int eg=0,ee=0;ll ec=0;
  for(unsigned j=1;j<(1u<<cap);++j){if(!(j&511)&&cpu()>=stop)break;int d=__builtin_ctz(j);mask^=1u<<d;int sign=((mask>>d&1)^home)?1:-1;const auto&w=v[ix[d]];fee+=sign*w.c;g+=sign*w.g;e+=sign*w.e;++cnt.states;
   if(fee>B||g<=0)continue;++cnt.valid;double val=log(double(g))-fee*invB-.000002*e;if(val>mx+1.e-13){mx=val;bestmask=mask;ec=fee;eg=g;ee=e;}}
  if(bestmask){Plan q=a;for(int j=0;j<cap;++j)if(bestmask>>j&1){auto&w=v[ix[j]];copy(c.a+w.l,c.a+w.r+1,q.a+w.l);}q.assess();if(q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&geometry(q)){out=q;got=true;}}if(cpu()>=stop)break;}
 return got;}
}

namespace SP {
struct Block{int O,P;vector<int> v;};
int para,seri,recursed,primes;
bool before(const Block&a,const Block&b){return ll(a.P)*b.O>ll(b.P)*a.O;}
vector<vector<int>> components(bitset<N> rest,bool compar){
 vector<vector<int>> z;
 while(rest.any()){
  size_t x=rest._Find_first();rest.reset(x);z.emplace_back(1,x);auto& v=z.back();
  for(size_t i=0;i<v.size();++i){
   int u=v[i];auto mask=anc[u]|desc[u];mask=(compar?mask:~mask)&rest;rest^=mask;
   for(size_t y=mask._Find_first();y<N;y=mask._Find_next(y))v.push_back(y);
  }
 }
 return z;
}

bool prime(const vector<int>& v,vector<Block>& out,double end){
 int n=v.size();if(n>14)return false;int endMask=1<<n;vector<int> O(endMask),P(endMask),req(endMask),who(endMask);vector<ll> val(endMask);int mask[N]={};
 for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(anc[v[i]][v[j]])mask[i]|=1<<j;
 for(int m=1;m<endMask;++m){int j=__builtin_ctz(m),r=m^(1<<j);O[m]=O[r]+V[v[j]].o;P[m]=P[r]+V[v[j]].p;req[m]=req[r]|mask[j];}
 for(int todo=endMask-1;todo;){
  if(cpu()>=end)return false;int ideal=0;
  for(int m=todo;m;m=(m-1)&todo)if(!(req[m]&todo&~m)){
   if(!ideal||ll(P[m])*O[ideal]>ll(P[ideal])*O[m]||(ll(P[m])*O[ideal]==ll(P[ideal])*O[m]&&__builtin_popcount((unsigned)m)<__builtin_popcount((unsigned)ideal)))ideal=m;
  }
  if(!ideal)return false;
  for(int m=1;m<=ideal;++m)if((m&~ideal)==0){
   ll w=1LL<<62;int take=-1;
   for(int x=m;x;x&=x-1){int j=__builtin_ctz(x);if(mask[j]&m)continue;int q=m^(1<<j);ll z=val[q]+ll(V[v[j]].o)*P[q];if(z<w){w=z;take=j;}}
   val[m]=w;who[m]=take;
  }
  Block a{O[ideal],P[ideal],{}};
  for(int m=ideal;m;){int j=who[m];if(j<0)return false;a.v.push_back(v[j]);m^=1<<j;}
  out.push_back(move(a));todo^=ideal;
 }
 ++primes;return true;
}
bool solve(const vector<int>& jobs,vector<Block>& out,double end){
 if(cpu()>=end)return false;
 ++recursed;if(jobs.size()==1){int x=jobs[0];out.push_back({V[x].o,V[x].p,{x}});return true;}
 bitset<N> mask;for(int x:jobs)mask.set(x);
 auto z=components(mask,true);bool parallel=z.size()>1;
 if(!parallel){
  z=components(mask,false);if(z.size()==1)return prime(jobs,out,end);
  sort(z.begin(),z.end(),[](const vector<int>&a,const vector<int>&b){return desc[a.front()][b.front()];});++seri;
 }else ++para;
 for(const auto& v:z){
  vector<Block> p;if(!solve(v,p,end))return false;
  for(auto& j:p){
    out.push_back(move(j));
    while(!parallel&&out.size()>=2&&before(out.back(),out[out.size()-2])){
      Block b=move(out.back());out.pop_back();auto& a=out.back();
      a.O+=b.O;a.P+=b.P;a.v.insert(a.v.end(),b.v.begin(),b.v.end());
    }
  }
 }
 if(parallel)stable_sort(out.begin(),out.end(),before);
 return true;
}

int rankCalls=0,rankWords=0,rankBudget=0,rankIdent=0;double rankWork=0;
bool replayRank(Plan& q,double end){
 ++rankCalls;double t0=cpu();int rank[N],cnt[N],rem[N]={};Plan t{};
 for(int i=1;i<=n;i++){int y=q.a[i];if(y<1||y>n)return false;rank[y]=i;}
 for(int x=1;x<=n;x++){cnt[x]=int(V[x].pre.size());++rem[V[x].r];}
 for(int t0=1;t0<=n;t0++){
  if((t0&31)==1&&cpu()>=end)return false;
  int L=t0,b=0;while(L<n&&(b+=rem[L])<L-t0+1)++L;
  int take=0;for(int j=1;j<=n;j++)if(cnt[j]==0&&V[j].l<=t0&&t0<=V[j].r&&V[j].r<=L&&(!take||rank[j]<rank[take]))take=j;
  if(!take)return false;t.a[t0]=take;cnt[take]=-1;--rem[V[take].r];for(int y:V[take].suc)--cnt[y];
 }
 int at[N]={};for(int i=1;i<=n;++i){int y=t.a[i];if(at[y]||i<V[y].l||i>V[y].r)return false;
  for(int v:V[y].pre)if(!at[v])return false;at[y]=i;}
 t.assess();++rankWords;rankWork+=cpu()-t0;rankIdent+=equal(t.a+1,t.a+n+1,q.a+1);if(t.c>B)return false;
 ++rankBudget;q=t;return true;
}

bool make(Plan& q,double end){
 // No a priori pure-poset requirement for a trial seed; the physical window/precedence check remains below.
 vector<int> z(n);iota(z.begin(),z.end(),1);vector<Block> blocks;
 if(!solve(z,blocks,end))return false;
 int p=0,at[N]={};for(const auto& b:blocks)for(int x:b.v){at[x]=++p;q.a[p]=x;}
 if(p!=n)return false;
 for(int x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)return replayRank(q,end);for(int y:V[x].suc)if(at[x]>=at[y])return false;}
 q.assess();return true;
}
void seed(){if(n<20)return;Plan z;if(make(z,cpu()+.028)&&z.c<=B){cur=z;retain();}}
}

namespace CounterKeel {
// A bounded contest heuristic on the published task graph. No P/C estimate is ever allowed to certify an emitted plan.
#ifndef COUNTER_KIND
#define COUNTER_KIND 2
#endif
static constexpr int bins=16,grades=7,watch=2,lim=bins*grades*watch;
struct Leg{short l=0,m=0,r=0;ll fee=0;int gain=0,risk=0;double key=-1.e90;};
int F[N][N],mnL[10][N],mnR[10][N],logs[N],ix[N],po[N],pp[N];Leg keep[bins][grades][watch],list[lim];
int calls=0,wins=0,singles=0,doubles=0,debt=0,bothLost=0,late=0,errors=0;ll scanned=0,legalShape=0,held=0,pairs=0;double paid=0.,immediate=0.;
double Vg(const Plan&b,ll c,int g,int e){int q=b.g+g;if(q<=0)return -1.e90;return log(double(q))-(b.c+c)*invB-.000002*(b.e+e);}
bool check(const Plan& p){int at[N]={};for(int k=1;k<=n;++k){int y=p.a[k];if(y<=0||y>n||at[y]||k<V[y].l||k>V[y].r)return false;for(int z:V[y].pre)if(!at[z])return false;at[y]=k;}return true;}
void init(const Plan&b){
 for(int i=0;i<=n;++i)memset(F[i],0,(n+1)*sizeof(int));
 for(int i=1;i<=n;++i){int x=b.a[i];ix[x]=i;po[i]=po[i-1]+V[x].o;pp[i]=pp[i-1]+V[x].p;mnL[0][i]=i-V[x].l;mnR[0][i]=V[x].r-i;logs[i]=i<=1?0:logs[i/2]+1;}
 for(int i=1;i<=n;++i)for(int j:V[b.a[i]].suc)++F[i][ix[j]];
 for(int i=1;i<=n;++i){int s=0;for(int j=1;j<=n;++j){s+=F[i][j];F[i][j]=s+F[i-1][j];}}
 for(int k=1;(1<<k)<=n;++k)for(int j=1;j+(1<<k)-1<=n;++j){mnL[k][j]=min(mnL[k-1][j],mnL[k-1][j+(1<<(k-1))]);mnR[k][j]=min(mnR[k-1][j],mnR[k-1][j+(1<<(k-1))]);}
 for(auto&u:keep)for(auto&v:u)for(auto&t:v)t=Leg();
}
int rangeMin(const int a[10][N],int l,int r){int k=logs[r-l+1];return min(a[k][l],a[k][r-(1<<k)+1]);}
void rot(Plan&q,const Leg&v){rotate(q.a+v.l+1,q.a+v.m+1,q.a+v.r+1);}
bool run(Plan&out,const Plan&b,double until,int mode=COUNTER_KIND){
 if(b.c>B||b.g<=0||n<6||cpu()+.0006>=until)return false;
 double st=cpu();int rep=++calls;init(b);double scale=1./b.g;double threshold=b.value(),singleBest=threshold;Leg left,right;
 const double prices[grades]={0.,.25,.65,1.,1.8,4.,18.};const int lens[]={1,2,3,5,8,13,21,34,55,89};
 for(int l=0;l+1<n;l++){
  if(!(l&15)&&cpu()+.00022>=until){++late;break;}
  int bl=l*bins/n;
  for(int ai=0;ai<10;ai++)for(int bi=0;bi<10;bi++){if(ai>4&&bi>4)continue;
   int m=l+lens[ai],r=m+lens[bi];if(r>n)continue;++scanned;
   if(rangeMin(mnR,l+1,m)<r-m||rangeMin(mnL,m+1,r)<m-l||F[m][r]-F[l][r]-F[m][m]+F[l][m])continue;++legalShape;
   ll dc=ll(po[r]-po[m])*(pp[m]-pp[l])-ll(po[m]-po[l])*(pp[r]-pp[m]);int *p=(int*)b.a;
   Edge v=E[p[l]][p[m+1]]+E[p[r]][p[l+1]]+E[p[m]][p[r+1]]-E[p[l]][p[l+1]]-E[p[m]][p[m+1]]-E[p[r]][p[r+1]];
   Leg h{(short)l,(short)m,(short)r,dc,v.g,v.e,0.};
   double u=v.g*scale-.000002*v.e;
   if(b.c+dc<=B){double x=Vg(b,dc,v.g,v.e);if(x>singleBest+1.e-13){singleBest=x;left=h;}}
   for(int k=0;k<grades;++k){auto&bank=keep[bl][k];double key=k+1==grades?-double(dc)*invB+.002*u:u-prices[k]*dc*invB;
    if(key<=bank[watch-1].key)continue;h.key=key;int idx=watch-1;while(idx&&key>bank[idx-1].key){bank[idx]=bank[idx-1];--idx;}bank[idx]=h;}
  }
 }
 if(mode!=3)threshold=singleBest;else left=Leg();
 int nleg=0;for(auto&g:keep)for(auto&v:g)for(const auto&x:v)if(x.r){
  bool dup=false;for(int j=max(nleg-grades*watch,0);j<nleg;++j)if(list[j].l==x.l&&list[j].m==x.m&&list[j].r==x.r){dup=true;break;}
  if(!dup)list[nleg++]=x;
 }held+=nleg;
 if(mode!=1)for(int i=0;i<nleg;i++){
  if(!(i&15)&&cpu()+.00015>=until){++late;break;}
  const Leg&a=list[i];for(int j=i+1;j<nleg;j++){const Leg&h=list[j];
   if(!(a.r<h.l||h.r<a.l))continue;ll f=a.fee+h.fee;if(b.c+f>B)continue;++pairs;
   if(mode==3 && b.c+a.fee<=B && b.c+h.fee<=B)continue;
   double val=Vg(b,f,a.gain+h.gain,a.risk+h.risk);
   if(val>threshold+1.e-13){threshold=val;left=a;right=h;}
  }
 }
 bool accepted=threshold>b.value()+1.e-13&&left.r;
 if(accepted){out=b;rot(out,left);if(right.r)rot(out,right);out.assess();
  ll cf=b.c+left.fee+right.fee;int cg=b.g+left.gain+right.gain,ce=b.e+left.risk+right.risk;
  if(out.c!=cf||out.g!=cg||out.e!=ce||out.c>B||!check(out)){++errors;accepted=false;}
  if(accepted){++wins;immediate+=out.value()-b.value();if(right.r){++doubles;debt+=b.c+left.fee>B||b.c+right.fee>B;bothLost+=Vg(b,left.fee,left.gain,left.risk)<=b.value()&&Vg(b,right.fee,right.gain,right.risk)<=b.value();}else++singles;}
 }
 paid+=cpu()-st;return accepted;
}
}

struct Reed {
 static constexpr int cap=6; Plan bank[cap];int size=0,restarts=0,quotes=0,pulls=0,wrote=0;double gain=0;
 void keep(const Plan&v){if(v.c>B||!QuickSep::geometry(v))return;for(int j=0;j<size;j++)if(QuickSep::eq(v,bank[j]))return;
 if(size<cap)bank[size++]=v;else{int j=1+pick(cap-1);bank[j]=v;}if(bank[0].value()<v.value())bank[0]=v;}
 void meet(const Plan&x,const Plan&y,double end){if(QuickSep::eq(x,y))return;double h=bestVal;Plan z;++quotes;
 if(QuickSep::offer(x,y,z,h,min(end,cpu()+.003))&&QuickSep::geometry(z)){cur=z;retain();if(bestVal>h+1.e-13){++pulls;gain+=bestVal-h;keep(best);}}}
 void run(double end){cur=best;keep(cur);double t0=cpu();int cycle=0;
 while(cpu()+.012<end){double b=cpu(),phase=(b-t0)/max(.001,end-t0);Plan head=best;cur=best;
  if(size>1&&cycle%4==2)cur=bank[1+pick(size-1)];reset();const Plan root=cur;
  // On the occasional side path use only complete, physically legal bounded rotations. No hidden data, point ID or source-specific inputs.
  if(cycle%4==3){for(int j=0;j<max(4,n/32);j++){Move v;if(!suggest(v,pick(12))||!v.ok())continue;v.eval();if(cur.c+v.dc<=B)v.apply();}++restarts;}
  double stop=min(end-.004,cpu()+(.12+.09*(cycle%4))*(.94+.12*phase));anneal(cpu(),stop,false);const Plan terminal=cur,local=best;
  if(REED_BANK){keep(head);keep(terminal);if(cpu()+.0005<end){meet(local,terminal,end-.001);if(size>1&&cpu()+.0005<end)meet(best,bank[pick(size)],end-.001);}}
  if(REED_CONTACT&&cycle%3==1&&cpu()+.010<end){Plan z;if(CounterKeel::run(z,best,min(end-.001,cpu()+.011),2)){cur=z;retain();++wrote;}}
  ++cycle;
 }
#ifdef REED_TRACE
 fprintf(stderr,"REED cycles %d restarts %d quotes %d pulls %d extra %d gain %.9g attempts %lld legal %lld took %lld\n",cycle,restarts,quotes,pulls,wrote,gain,(ll)tries,(ll)legal,(ll)applied);
#endif
 }
};
int main(){read();cheap.c=1LL<<62;construct(0.);if(n>1){
 for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 for(int i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible)SP::seed();
 if(!feasible){Density::compute();construct(0.,true);if(!feasible){cur=cheap;tiled(LIMIT*.56);}if(!feasible)Frame::rescue(LIMIT*.64);}
 cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
 if(feasible&&cpu()+.015<LIMIT){cur=best;reset();lists(Q+n*85000.);Reed run;run.run(LIMIT);}
 }const Plan&res=feasible?best:cheap;for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
