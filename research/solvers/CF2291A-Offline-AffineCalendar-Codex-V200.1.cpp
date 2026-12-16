#include <functional>
// A299: priced cyclic ejections and bidirectional two-order survival beams. GNU C++23.
#pragma GCC optimize("O3,unroll-loops")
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
#include <memory>
#define Q0 int
#define Q1 return
#define Q2 double
#define Q3 for
#define Q4 false
#define Q5 continue
#define Q6 namespace
#define Q7 count
#define Q8 inline
#define Q9 while
#define Qa const
#define Qb void
using Q6 std;using ll=long long;constexpr Q0 N=508;Q2 LIMIT=4.52;
Q8 Q2 cpu(){Q1 clock()*(1./CLOCKS_PER_SEC);}Q6 Input {char buf[1<<16];Q0 x=0,y=0;
Q8 Q0 next(){if(x>=y){x=0;y=(Q0)fread(buf,1,sizeof buf,stdin);if(!y)Q1 0;}Q1 buf[x++];}ll read(bool f=Q4){
Q0 c=next();Q9(c<=32&&c)c=next();ll a=0;Q9(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){Q0 k=1000;a*=k;if(c=='.'){c=next();Q9(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}Q1 a;}}
uint64_t seed=14536031621304249141ULL;Q8 uint32_t rng(){seed^=seed<<7;seed^=seed>>9;Q1 (uint32_t)seed;}
Q8 Q0 pick(Q0 n){Q1 Q0((uint64_t(rng())*n)>>32);}Q8 Q2 uni(){Q1 (rng()+.5)*0x1p-32;}
struct Edge{Q0 g,e;};Q8 Edge operator+(Edge a, Edge b){Q1 {a.g+b.g,a.e+b.e};}
Q8 Edge operator-(Edge a, Edge b){Q1 {a.g-b.g,a.e-b.e};}struct Node{Q0 l,r,o,p;vector<Q0> pre,suc;};
Q0 n,m;ll B,Cbase;Q2 invB;Node V[N];Q0 Q; Edge E[N][N];Q0 top[N],nt;bitset<N> anc[N],desc[N];Q0 dl[N];struct Plan {
Q0 a[N]={};ll c=0; Q0 g=0,e=0;Qb assess(){c=Cbase;g=Q;e=0;ll o=0;Q3(Q0 i=1;i<=n;++i){Q0 x=a[i];c+=o*V[x].p;o+=V[x].o;
Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}Q2 value()Qa{Q1 (g==0&&n>1?-60.:log((Q2)max(g,1)))-c*invB-.000002*e;}
} cur,best,cheap;Q2 bestVal=-1e60;bool feasible=Q4;Qb read(){using Input::read;
n=read();ll L=read(); B=read();invB=1./B;
Q3(Q0 i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<=n;++j)E[i][j].g=read(1);Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<=n;++j)E[i][j].e=read(1);
m=read();Q3(Q0 i=1;i<=m;++i){Q0 u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}Q0 cnt[N];
Q3(Q0 i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(Q0)V[i].pre.size()))top[nt++]=i;}Q3(Q0 i=0;i<n;++i){
Q0 x=top[i];V[x].l=max(V[x].l,1+(Q0)anc[x].Q7());
Q3(Q0 y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
Q3(Q0 i=n-1;i>=0;--i){Q0 x=top[i];V[x].r=min(V[x].r,n-(Q0)desc[x].Q7());
Q3(Q0 y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}Qb retain(){
if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){Q2 v=cur.value();if(v>bestVal){feasible=true;best=cur;bestVal=v;}}}
Q6 Density {struct Arc{Q0 u,rev;ll flow;};struct Cut{vector<Arc> adj[N+2];Q0 lev[N+2],pos[N+2],q[N+2];
static constexpr Q0 S=0,T=N;Qb add(Q0 x,Q0 y,ll cap){
adj[x].push_back({y,Q0(adj[y].size()),cap});adj[y].push_back({x,Q0(adj[x].size())-1,0});}bool bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;Q0 h=0,t=1;Q9(h<t){Q0 x=q[h++];
Q3(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}Q1 lev[T];}ll push(Q0 x,ll cap){
if(x==T)Q1 cap;Q3(Q0& k=pos[x];k<(Q0)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;Q1 z;}}}lev[x]=0;Q1 0;}Qb run(){
Q9(bfs()){memset(pos,0,sizeof pos);Q9(push(S,1LL<<60)>0){}}}};Cut net;Q0 mark[N],version;Q2 pr[N];
Qb split(Qa vector<Q0>& s){ll O=0,P=0;++version;Q3(Q0 x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();
if(s.size()>1){net.adj[0].clear();net.adj[N].clear();Q3(Q0 x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);Q3(Q0 y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}net.run();
vector<Q0> a,b;Q3(Q0 x:s)(net.lev[x]?a:b).push_back(x);if(!a.empty()&&!b.empty()){split(a);split(b);Q1;}}
Q2 f=5.*P/(O+5.*P);Q3(Q0 x:s)pr[x]=f;}Qb compute(){vector<Q0> all(n);iota(all.begin(),all.end(),1);split(all);}}
bool tile(Q0 l,Q0 r,Q2 end){Q0 k=r-l+1;if(k<2||k>20)Q1 Q4;Q0 id[N]={},pr[21]={},ok[21]={};Q0 a[21];
Q3(Q0 i=0;i<k;++i){Q0 x=cur.a[l+i];a[i]=x;id[x]=1<<i;}Q3(Q0 i=0;i<k;++i){Q0 x=a[i];Q3(Q0 y:V[x].pre)pr[i]|=id[y];
Q3(Q0 j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}Qa Q0 L=1<<k;constexpr ll inf=1LL<<61;
static ll f[1<<20];static Q0 poff[1<<20];static unsigned char from[1<<20];fill(f+1,f+L,inf);f[0]=0;poff[0]=0;
Q3(Q0 s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)Q1 Q4;Q0 v=ok[__builtin_popcount(s)]&~s;Q9(v){
Q0 j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)Q5;Q0 t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;
if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}if(f[L-1]==inf)Q1 Q4;Q0 z=L-1;
Q3(Q0 i=r;i>=l;--i){Q0 j=from[z];z^=1<<j;cur.a[i]=a[j];}Q1 true;}Qb tiled(Q2 end){Q0 rmax=0,l=1;
Q3(Q0 i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[cur.a[i]].r);if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}
Q6 Block {using Bits=bitset<N>;using U=uint64_t;struct Lot{U free[8]{},live=0;
Q0 next[N],prev[N],high=0,cursor=0,rank=0;Qb open(){next[0]=1;Q3(Q0 t=1;t<=n;++t){next[t]=t+1;prev[t]=t-1;
Q0 q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}Qb put(Q0 x){Q0 q=x>>6;U bits=free[q]&(~U(0)<<(x&63));
if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;Q1;}q=__builtin_ctzll(mask);bits=free[q];}
Q0 j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;high=max(high,j);
if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}Q0 start(Q0 d){
if(d<=0)Q1 1;Q9(rank<d)++rank,cursor=next[cursor];Q9(rank>d)--rank,cursor=prev[cursor];Q1 cursor+1;}};
Bits support(Qa Q0* jobs,Q0 k){if(k<1||k>n)Q1 {};Q0 l=1,r=n+1-k;Bits pin,pre,post;Q3(Q0 i=0;i<k;++i){
Q0 x=jobs[i];if(pin[x]||pre[x])Q1 {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)Q1 {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())Q1 {};Q0 head[N]{},link[N]{};
Q3(Q0 i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);Q0 d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)Q1 {};Lot p;p.open();Q0 m=0,delta[N]{};Q3(Q0 b=1;b<=n;++b){
Q3(Q0 j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}Q0 h=b-k+1;if(!m||p.high<h)Q5;
Q0 lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
Q3(Q0 t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}Q1 ans;}}Q6 Frame {constexpr Q0 K=20;
using U=unsigned;Q0 left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];ll states,arcs,cuts;Q0 width;
bool tighten(Q2 end){Q3(Q0 i=1;i<=n;++i){if(!(i&31)&&cpu()>end)Q1 Q4;
auto support=Block::support(&i,1);if(support.none())Q1 Q4;Q0 a=1,b=n;Q9(!support[a])++a;Q9(!support[b])--b;
left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);Q3(Q0 i=1;i<=n;++i){V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}Q1 true;}
ll tab[K][2][1024];Q8 ll at(Q0 s,Q0 c,Q0 j){Q1 regret[order[s][c]][order[s][j]];}bool solve(Q2 end){width=0;
Q0 id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);Q3(Q0 t=1;t<=n;++t){
Q3(Q0 x=1;x<=n;++x)if(V[x].l==t){Q0 h=__builtin_ctz(~U(used));if(h==K){width=K+1;Q1 Q4;}
width=max(width,h+1);id[x]=h;used|=1<<h;Q3(Q0 j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)Q1 Q4;ll lower=Cbase;Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<i;++j){
Q0 u=V[i].o*V[j].p,v=V[j].o*V[i].p;Q0 best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)Q1 Q4;
Qa Q0 size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;Q0 frequency[K+1]={},total=0,done=0;vector<Q0> key(size);
Q3(Q0 j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;Q3(Q0 t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)Q1 Q4;
constexpr ll inf=1LL<<61;vector<unsigned char> history(total);vector<ll> cost[]={vector<ll>(size,inf),vector<ll>(size,inf)};
vector<Q0> live[2];cost[0][0]=lower;live[0].push_back(0);Q3(Q0 t=1;t<=n;++t){if(cpu()>end)Q1 Q4;
Q0 a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];Q3(Q0 h=0;h<width;++h)if(slot[t]>>h&1){Q0 x=order[t][h],q=0;
Q3(Q0 y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;Q3(Q0 j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;Q3(Q0 j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
Q3(Q0 j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}Q3(Q0 s:live[a]){
if(!(++states&8191)&&cpu()>end)Q1 Q4;ll value=cost[a][s];cost[a][s]=inf;Q0 choices=slot[t]&~s,must=choices&drop[t];
if(must){if(must&(must-1))Q5;choices=must;}Q9(choices){Q0 h=__builtin_ctz(choices);choices&=choices-1;
if(pred[t][h]&~s)Q5;Q0 next=(s|(1<<h))&~drop[t];++arcs;ll v=value+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];
if(v>B){++cuts;Q5;}if(v>=cost[b][next])Q5;if(cost[b][next]==inf)live[b].push_back(next);
cost[b][next]=v;history[base[t]+key[next]]=h;}}if(live[b].empty())Q1 Q4;}Plan q=cur;Q0 s=0;Q3(Q0 i=n;i;--i){
Q0 h=history[base[i]+key[s]];q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();
if(s||q.c!=cost[n&1][0]||q.c>B)Q1 Q4;Q0 rank[N]={};Q3(Q0 i=1;i<=n;++i){
Q0 x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)Q1 Q4;Q3(Q0 y:V[x].pre)if(!rank[y])Q1 Q4;rank[x]=i;}
cur=q;retain();Q1 true;}Qb rescue(Q2 end){if(!tighten(end))Q1;cur=cheap;tiled(end);if(!feasible)solve(end);}}
Q2 priority[N];Qb construct(Q2 noise,bool iso=Q4){Q0 cnt[N],rem[N]={};Q2 pri[N];ll O[N],P[N];
Q3(Q0 i=n-1;i>=0;--i){Q0 x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](Q0 i,Q0 j){Q1 O[i]*P[j]<O[j]*P[i];});
Q3(Q0 y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
Q3(Q0 t=1;t<=n;++t){Q0 limit=t,q=0;Q9(limit<n&&(q+=rem[limit])<limit-t+1)++limit;Q2 key=-1.e80;Q0 x=0;
Q3(Q0 j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];Q3(Q0 y:V[x].suc)--cnt[y];}cur.assess(); retain();}
Q0 ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];Q0 sl[N],sr[N];Edge lost[N];Q0 tmp[N];Q8 Q0 le(Q0 x){
Q0 v=leftEnd[x];if(v)Q1 v;v=V[x].l;Q3(Q0 y:V[x].pre)v=max(v,ix[y]+1);Q1 leftEnd[x]=v;}Q8 Q0 ri(Q0 x){
Q0 v=rightEnd[x];if(v)Q1 v;v=V[x].r;Q3(Q0 y:V[x].suc)v=min(v,ix[y]-1);Q1 rightEnd[x]=v;}
Q8 Qb rebuild(Q0 l,Q0 r,bool reset=Q4){Q0* a=cur.a;Q3(Q0 i=l;i<=r;++i){
Q0 x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){Q3(Q0 u:h.pre)rightEnd[u]=0;Q3(Q0 u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}Qb reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}Q8 bool shift(Q0 b,Q0 c,Q0 d){
if(!d)Q1 true;Q0* z=d>0?sr:sl;Q0 h=abs(d);Q3(Q0 j=b+1;j<=c;++j)if(z[j]<h)Q1 Q4;Q1 true;}
Q8 bool fwd(Q0 a,Q0 b,Q0 d){if(b==a+1)Q1 ri(cur.a[b])>=d;Q3(Q0 i=b;i>a;--i){if(sr[i]<d-b)Q1 Q4;
Q3(Q0 j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)Q1 Q4;}Q1 true;}Q8 bool rev(Q0 a,Q0 c,Q0 d){
if(c+1==d)Q1 le(cur.a[d])<=a+1;Q3(Q0 i=c+1;i<=d;++i){if(sl[i]<c-a)Q1 Q4;
Q3(Q0 j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)Q1 Q4;}Q1 true;}struct Move {
Q0 a,b,c,d; // exchange (a,b] with (c,d]; if b==c then rotate
ll dc;Edge dx;Q8 bool ok() Qa {if(b==c){if(b-a<=d-c)Q1 fwd(a,b,d)&&shift(c,d,a-b);
Q1 rev(a,c,d)&&shift(a,b,d-c);}Q1 fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}Q8 Qb eval(){Q0* p=cur.a;
if(b==c){dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Q8 Qb apply(){Q0* p=cur.a;Q0 x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
Q3(Q0 i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){
Q0 u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;Q3(Q0 k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};Q2 ES=1;Q0 topK[N],nbr[N][N];Qb lists(Q2 price){Q2 s=0,s2=0;Q0 Q7=0;
Q3(Q0 i=1;i<=n;++i){auto h=[&](Q0 j){Q1 E[i][j].g-price*.000002*E[i][j].e;};Q0 t=0;
Q3(Q0 j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) Q5;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++Q7;}
sort(nbr[i],nbr[i]+t,[&](Q0 x,Q0 y){Q1 h(x)>h(y);});topK[i]=t;}
if(Q7)ES=max(50.,sqrt(max(0.,s2/Q7-(s/Q7)*(s/Q7))));}Q8 Q0 span(Q0 h){Q0 t=rng()&7;if(t<2)Q1 h;
if(t<5)Q1 min(h,12);if(t==5)Q1 min(h,4);Q1 1+pick(h);}
Q8 Q0 length(){Q1 1+__builtin_ctz((rng()&0x3fff)|0x4000);}Q8 bool suggest(Move& u,Q0 kind){
Q0 i=1+pick(n),x=cur.a[i];if(kind<4){bool dir=rng()&1;Q0 h=dir?ri(x)-i:i-le(x);if(h<1)Q1 Q4;Q0 j=1+pick(span(h));
if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){if(dir)u.c=u.d-1;else u.b=u.a+1;}
}else if(kind<8){if(i==n)Q1 Q4;Q0 j=i+1+pick(span(n-i));u.a=i-1;u.d=j;if(kind<6){
if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
Q0 l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)Q1 Q4;u.b=u.a+l;u.c=u.d-r;}}else{Q0 k=topK[x];if(!k)Q1 Q4;
Q0 v=nbr[x][pick(min(k,8+pick(48)))];Q0 j=ix[v];if(i+1==j)Q1 Q4;Q0 t=length();if(i+1<j){
if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{u.a=j-1;u.d=i;
u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}Q1 true;}ll tries=0,legal=0,applied=0;Q2 logt[65536];
Qb anneal(Q2 start,Q2 stop,bool cost){if(!(stop>start))Q1;Q2 initial=cost?2.5e8:ES*.65;
Q2 terminal=cost?4e4:ES*.038;Q3(Q0 batch=0;;++batch){Q2 f=(cpu()-start)/(stop-start);if(!(f<1.))break;
Q2 T=initial*pow(terminal/initial,f);Q3(Q0 k=0;k<4096;++k){Move v;++tries;
if(!suggest(v,pick(cost?8:12))||!v.ok())Q5;++legal;v.eval();if(!cost&&cur.c+v.dc>B)Q5;
Q2 diff=cost?-Q2(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])Q5;v.apply();++applied;retain();if(cost&&feasible)Q1;}}}
alignas(64) Q0 W[N][N],oldW[N];Q2 price;Qb initW(){price=max(cur.g,1);Q0 u[N]={},v[N]={};static bool good[N][N];
Q3(Q0 x=1;x<=n;++x)Q3(Q0 t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Q3(Q0 it=0;it<3;++it){
Q3(Q0 x=1;x<=n;++x){Q0 a[N],t=0;Q3(Q0 y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){Q0 h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<Q0>());u[x]=a[h];}}Q3(Q0 y=1;y<=n;++y){Q0 a[N],t=0;
Q3(Q0 x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){Q0 h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<Q0>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y)W[x][y]-=u[x]+v[y];}alignas(64) float noise[8192];
Q8 Q2 jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);Q1 noise[j];}
long long chains,steps,imps,scanned;Q0 spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
Qb initSpan(){Q3(Q0 h=0;h<=10;++h)Q3(Q0 x=1;x<=n;++x) spanCap[h][x]=h==10?n:min(n,2+Q0(maxspan*(.22+h*.17)/x));}
Q0 arcMode=1,arcGate=645,arcHistory=0,arcExact=5;Q2 arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm {Q0 floor[N],next[N],mid[N],ok[N];} armF,armR;Q6 Pend {Q0 mode=7,span=99,capacity=3;
Q2 weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{Q0 Q7=0,x[3],y[3];
Q0 pos(Q0 j=0)Qa{Q1 j>=Q7?-1:ix[x[j]];}Q0 debt(Q0 j=0)Qa{Q1 j>=Q7?0:max(0,-W[x[j]][y[j]]);}
Q2 rebate()Qa{auto v=[&](Q0 i){Q1 clamp(debt(i)-minimum*ES,0.,ceiling*ES);};Q1 weight*v(0);}
bool apply(Qa Move& q,Q0& p){Q0* a=cur.a;Q0 r[7],m=0,prev=-1;auto key=[&](Q0 j){Q1 oldW[a[j]];};
Q3(Q0 i=0;i<Q7;++i){Q0 z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else ++cut;}
bool changed=prev>=0&&key(prev)+margin*ES<min(0,key(p));if(changed){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;Q7=0;Q3(Q0 i=0;i<m;++i){
Q0 z=r[i],v=key(z);if(z==p||v>= -minimum*ES)Q5;Q0 j=Q7;if(j==capacity&&oldW[x[j-1]]<=v)Q5;
if(j==capacity)--j;else ++Q7;Q9(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;}
Q1 changed;}};}Q6 Ldg {constexpr Q0 S=1<<23;Q0 now,quota[2]={51,51},balance[2];Q2 toll[2]={.30,.08};
Q8 Q0 code(Q0 x){Q1 (S/2-x)>>23;}Q8 Q0 age(Q0 i){Q1 i!=now;}
Q8 Q0 lift(Q0& a,Q0& b,Q0& c,Q0& d,Q0 m){Q0 r=code(m),slot=age(r);if(!balance[slot])Q1 -1;if(m==a)a+=r*S;
else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;Q1 slot;}struct Entry{Q0 *where,before;};struct Book{
Entry a[512];Q0 used=0;Qb mark(Q0& x,Q0 d){a[used++]={&x,x};x+=d;}Qb undo(Q0 b=0){
Q9(used>b){auto [p,v]=a[--used];*p=v;}}Qb post(Q0& x){if(x< -S/2){Q0 r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {Q0 f[3],g[3],owed;Q2 extra=0.,discount=0.,low,cap;bool active;
Qb prepare(Qa Pend::Hold& wait,bool two,Q0 k=0){
owed=wait.Q7;Q3(Q0 i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*ES;cap=Pend::ceiling*ES;extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
Q8 Q2 add(Q0 a,Q0 b,Q0 c,Q0 d,Q0 x,Q0 y,Q0 z,Q0 t=0){Q0 prev[2]={},s=0;Q3(Q0 i=0;i<owed&&s<2;++i){
Q0 h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}Q0 j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
Q0 one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);Q0 p=max({two,min(prev[0],one),prev[1]});
Q1 beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}Q0 pivot; Q2 beta,temp,coeff;
Q2 highest,second;Move move,backup;Q0 next,alternate;Q8 Qb offer(Q2 h,Q0 a,Q0 b,Q0 c,Q0 d,Q0 nx){
if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<bool reverse>Q8 Qb tryIt(Q0 a,Q0 b,Q0 d){++scanned;Q0* p=cur.a;
Q0 x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];Q0 weak=min(x,min(y,z)),paid=-1;if(weak< -Ldg::S/2){
Q0 zero=0;paid=Ldg::lift(x,y,z,zero,weak);weak=min(x,min(y,z));if(paid<0||weak< -Ldg::S/2)Q1;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(cur.c+dc>B)Q1;
Q2 h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();if(paid>=0)h-=Ldg::toll[paid]*ES;
if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}
template<bool reverse>Q8 Qb doSwap(Q0 i,Q0 j){++scanned;Q0* p=cur.a;Q0 x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];
Q0 z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];Q0 weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -Ldg::S/2){
paid=Ldg::lift(x,y,z,t,weak);weak=min(min(x,y),min(z,t));if(paid<0||weak< -Ldg::S/2)Q1;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)Q1;
Q2 h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ldg::toll[paid]*ES;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<Q0 side>Q8 Q0 flank(Arm& f,Qa Q0 *limit,Q0 tau){Qa Q0 x=side>0?pivot:n-pivot,last=n-x;Q0 *p=cur.a;
Q0 room[N],block[N],stack[N],in[N];Q0 troom=n,flat=n,mid=n;Q3(Q0 t=1;t<=last;++t){Q0 i=x+t,j=side>0?i:n+1-i;
Q0 a=side>0?i:n-i,b=pivot;Q0 tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];Q0 head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;Q0 left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);Q0 z=left;Q3(Q0 y:(side>0?V[p[j]].pre:V[p[j]].suc)){
Q0 s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}Q0 top=0,take=last+1,next=last+1,Q7=0;Q0 follow[N];Q3(Q0 t=last;t>=1;--t){
f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;Q3(Q0 t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;Q9(top&&block[stack[top-1]]>=t)--top;
Q0 end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);Q7+=end-t;if(f.ok[t]){
if(side>0)Q3(Q0 u=t+1;u<=end;++u)tryIt<Q4>(pivot,pivot+t,pivot+u);
else Q3(Q0 u=t+1;u<=end;++u)tryIt<true>(pivot-u,pivot-t,pivot);}else{
if(side>0)Q3(Q0 u=follow[t];u<=end;u=follow[u])tryIt<Q4>(pivot,pivot+t,pivot+u);
else Q3(Q0 u=follow[t];u<=end;u=follow[u])tryIt<true>(pivot-u,pivot-t,pivot);}}Q1 Q7;}
Q8 Qb filtered(Qa Q0* limit){Q0 tau=Q0(-ES*(arcMin+uni()*(arcMax-arcMin)));++arcCalls;ll before=scanned;
Q0 Q7=flank<1>(armF,limit,tau); Q7+=flank<-1>(armR,limit,tau);Q0 cap=n-pivot;Q3(Q0 t=1;t<=pivot;++t){
cap=min(cap,armR.mid[t]);Q9(cap&&armF.floor[cap]<t)--cap;if(!cap)break;Q0 end=min(limit[t],cap);Q7+=end;
if(armR.ok[t]){Q3(Q0 u=1;u<=end;++u)tryIt<Q4>(pivot-t,pivot,pivot+u);}
else Q3(Q0 u=armF.next[0];u<=end;u=armF.next[u])tryIt<Q4>(pivot-t,pivot,pivot+u);}
arcHistory=(arcHistory*15+Q7)/16;arcPairs+=scanned-before;arcWould+=Q7;}Qb scan(){second=highest=-1e100;
Qa Q0* limit=spanCap[pick(1000)<full?10:pick(10)];Qa Q0 x=pivot;Q0* p=cur.a;if(pick(100)<swapprob){
Q3(Q0 i=max(1,x);i<=min(x+1,n);++i){Q0 l=le(p[i]),r=ri(p[i]);Q3(Q0 j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)Q5;doSwap<true>(j,i);}if(j>i+1){if(le(p[j])>i)Q5;doSwap<Q4>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);Q1;}ll from=scanned;Q0 cap=n;
Q3(Q0 b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)break;Q0 end=min(b+min(cap,limit[b-x]),n);if(le(p[b+1])>x+1)Q5;
tryIt<Q4>(x,b,b+1);Q3(Q0 d=b+2;d<=end;++d){if(sl[d]<b-x)break;bool bad=Q4;
Q3(Q0 j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;break;}if(bad)break;tryIt<Q4>(x,b,d);}}cap=n;Q3(Q0 b=x-1;b>0;--b){
cap=min(cap,sl[b+1]);if(!cap)break;Q0 beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)Q5;tryIt<true>(b-1,b,x);
Q3(Q0 a=b-2;a>=beg;--a){if(sr[a+1]<x-b)break;bool bad=Q4;Q3(Q0 j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;break;}
if(bad)break;tryIt<true>(a,b,x);}}cap=n;Q3(Q0 a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);
Q3(Q0 j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)break;Q0 end=min(n,x+min(cap,limit[x-a]));
Q3(Q0 d=x+1;d<=end;++d){if(sl[d]<x-a)break;tryIt<Q4>(a,x,d);}}arcHistory=(15*arcHistory+Q0(scanned-from))/16;}};
Q0 widthChord=36,probChord=9,topChord=6;ll chordWins=0,chordReps=0,chordPairs=0;Q0 rescueMode=3,rescueProb=100;
ll ropen,rhits,rpairs,rok;template<Q0 D>bool cross(Repair& f,Qa Move* rescue=nullptr){Qa Q0 x=D>0?f.pivot:n-f.pivot;
Q0 *p=cur.a;auto slot=[](Q0 i){Q1 D>0?i:n+1-i;};auto node=[&](Q0 i){Q1 p[slot(i)];};
auto price=[&](Q0 i,Q0 j){Q1 D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};auto rm=[](Q0 i){Q1 D>0?sr[i]:sl[n+1-i];};
auto lm=[](Q0 i){Q1 D>0?sl[i]:sr[n+1-i];};struct Chord {Q0 a,c,v,w;Q2 key;};Chord list[10];Q0 Q7=0;
auto top=[&](Q0 a,Q0 c){if(!rm(a+1))Q1;if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)Q1;Q0 v=price(a,c),w=price(c,a);
if(rescue){Q0 weak=min(v,w);if(weak>= -Ldg::S/2||Ldg::code(weak)!=Ldg::now||!Ldg::balance[0])Q1;
weak==v?v+=Ldg::now*Ldg::S:w+=Ldg::now*Ldg::S;if(min(v,w)< -Ldg::S/2)Q1;list[Q7++]={a,c,v,w,0.};Q1;}
if(min(v,w)< -Ldg::S/2)Q1;Q2 key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(Q7==topChord&&key<=list[Q7-1].key)Q1;Q0 idx=Q7<topChord?Q7++:Q7-1;
Q9(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
Q0 h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};Q3(Q0 j=0;j<3;++j)Q3(Q0 k=j+1;k<3;++k){
Q0 a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
Q3(Q0 c=x+2;c<n;++c)top(x,c);Q3(Q0 a=0;a<x-1;++a)top(a,x);}Q0 ml[N],mr[N];bool won=Q4;Q3(Q0 u=0;u<Q7;++u){
++chordReps;auto [a,c,v,w,ignore]=list[u];Q0 len=c-a,umax=a,hi=c;Q3(Q0 d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)break;bool bad=Q4;if(d>c+1)Q3(Q0 y:(D>0?V[node(d)].pre:V[node(d)].suc)){
Q0 t=slot(ix[y]);if(t>a&&t<=c){bad=true;break;}}if(bad)break;hi=d;}if(hi==c)Q5;ml[c]=mr[c]=n;
Q3(Q0 i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}Q0 lim=n;
Q0 ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];Q0 px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];Q3(Q0 b=a+1;b<=min(c-1,a+widthChord);++b){
lim=min(lim,rm(b));if(!lim)break;Q3(Q0 y:(D>0?V[node(b)].suc:V[node(b)].pre)){Q0 t=slot(ix[y]);if(t<=c)umax=max(umax,t);}
if(umax>b)Q5;Q0 end=min({hi,b+lim,b+len+mr[b]});Q3(Q0 d=max(c+1,b+len-ml[b]);d<=end;++d){
if(b==a+1&&d==c+1)Q5;++chordPairs;rpairs+=rescue!=nullptr;Q0 oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];
Q0 py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py);if(cur.c+dc>B)Q5;Q0 m=price(b,d),t=price(d,b);
Q0 weak=min(min(v,w),min(m,t));if(weak< -Ldg::S/2)Q5;
Q2 z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=Ldg::toll[0]*ES;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
Q0 where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;Q1 won;}
Q6 Learn {Q2 out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{Q0 x,y,w;Q2 value;};Note notes[128];
Q0 Q7=0,every=2100,last=0;Q0 prior[N][N],blend=1;Q2 rho=.039,seen=.1,debt=.25,ridge=.03;Qb init(){
Q3(Q0 i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}Qb sample(Q0 k,Q2 value){Q0 x=cur.a[k],y=cur.a[k+1];
notes[Q7++]={x,y,prior[x][y],value};}Qb finish(bool truncated){Q2 future=notes[Q7-1].value;
Q3(Q0 i=Q7-1;i>=0;--i){auto [x,y,w,value]=notes[i];if(i+1<Q7||!truncated){Q2 gap=(future-value)*price;
Q2 estimate=(-w+out[x]+in[y]);if(estimate>seen*ES){Q2 e=clamp(gap-estimate,-ES,ES);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*ES,debt*ES);in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*ES,debt*ES);}}
future=max(future,value);}Q7=0;}Qb sync(){if(steps-last<every)Q1;++refreshed;last=steps;
Q0 x[N],y[N];Q3(Q0 i=0;i<=n;++i)x[i]=Q0(out[i]),y[i]=Q0(in[i]);
Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
Q0* p=cur.a;Q3(Q0 i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}Q6 Flux {constexpr Q0 CAP=4096,ITEM=CAP*4,HASH=8192;
using U=uint64_t;struct Mask{U a[8]{};Qb set(Q0 i){a[i>>6]|=U(1)<<(i&63);}Qb del(Q0 i){a[i>>6]&=~(U(1)<<(i&63));}
bool has(Q0 i)Qa{Q1 (a[i>>6]>>(i&63))&1;}bool intersects(Qa Mask& b)Qa{
U v=0;Q3(Q0 j=0;j<8;++j)v|=a[j]&b.a[j];Q1 v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;Q0 d,head,alt;
bool anchor;};struct Label{ll dc;Q2 val;float rank;Q0 prev,group,k,next;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];Q0 links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
Q0 succ[N][N],cnt[N];U token[N],op[N],table[64][256];
Q2 w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;bool rev;
Q0 rounds=7,sequence=0;Q2 mobility=0,freedom=89;Q2 used=0.,late=.862;Q0 beam=640,radius=120,limit=12,preserve=1;
Q8 Q0 rk(Q0 x){Q1 rev&&x?n+1-x:x;}ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;Q2 tangent,gain;
Plan parent;Q0 atB[N],rankB[N],preB[N],sucB[N];bool weighted=Q4;Q2 share=.285,shift=0.,bval[N];Qb alternate(){
shift=0.;Q3(Q0 t=1;t<=n;++t){Q0 x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;Q3(Q0 i=0;i<=n;++i){Q2 v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
Q8 Q2 credit(Q0 k,Qa Mask& r){Q0 x=sucB[k];Q2 a=k==n||r.has(k+1)?arc[k]:mean;
Q2 b=!x||r.has(x)?bval[k]:mean;Q1 a+share*(b-a);}Q8 Q0 diffB(Qa Group& z,Q0 t,Q0 k){
Q1 z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}Qb prepare(){Q0* p=cur.a;
Group& root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
Q2 q=.000002*max(cur.g,1);coef=max(cur.g,1)*invB;mean=0.;U x=1399123439;Q3(Q0 i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;Q0 u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;Q3(Q0 j=0;j<=n;++j){
Q0 v=p[rk(j)];Q0 r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=ES*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}mean=mean/(n+1)+impair*ES;alternate();
Q3(Q0 i=1;i<=n;++i){Q0 u=p[rk(i)];Qa Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);Qa auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);Q3(Q0 v:pred){Q0 j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}
root.rest.set(i);root.hash^=token[i];}live[0].val=shift-credit(0,root.rest);
Q3(Q0 t=2;t<=n;++t)Q3(Q0 q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;Q3(Q0 j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}Q3(Q0 j=0;j<=n/8;++j)Q3(Q0 k=1;k<256;++k){
Q0 i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}}Q8 U before(Qa Group& g,Q0 k){
Q0 i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
Q1 g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Q6 Fare {
Q2 share=.41,cap=1.25;float future[N][N];Qb init(){Q3(Q0 i=1;i<=n;++i){Q0 x=cur.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;
ll best=0;Q3(Q0 t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(Q0(op[i]))*Q0(op[t+1]>>32)-ll(Q0(op[i]>>32))*Q0(op[t+1]);best=max(best,0LL);}else best=0;
future[t][i]=float(share*min(cap*ES,coef*best));}}}Q8 Q2 subtotal(Qa Group& g,Q0 t,Q0 first){
if(first>t)Q1 0.;Q2 q=0.;Q3(Q0 i=first>>6;i<=(t>>6);++i){U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
Q9(bits){q+=future[t][64*i+__builtin_ctzll(bits)];bits&=bits-1;}}Q1 q;}}Q8 float trim(){
if(items<=beam)Q1 -1e30f;
nth_element(pool,pool+beam,pool+items,[](Qa Label& a,Qa Label& b){Q1 a.rank>b.rank;});items=beam;
Q1 pool[beam].rank;}bool optimize(Q2 end){Q2 old=bestVal;prepare();Fare::init();Group* active=GA,*next=GB;
Q3(Q0 t=1;t<=n;++t){if(cpu()>=end)Q1 Q4;items=0;float worst=-1e30f;Q3(Q0 g=0;g<groups;++g){
if(!(g&255)&&cpu()>=end)Q1 Q4;Group& z=active[g];++scans;Q0 f=0,mandatory=0;Q3(Q0 i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+__builtin_ctzll(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;break;}mandatory=i*64+__builtin_ctzll(d);}}if(mandatory<0)Q5;
if(t-f>radius){if(mandatory&&mandatory!=f)Q5;mandatory=f;}Q2 fare=Fare::subtotal(z,t,f);Q0 d=z.d+z.rest.has(t);
auto add=[&](Q0 k){++trials;Q0 nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)Q1;U a=before(z,k);
ll diff=ll(Q0(op[k]))*Q0(a>>32)-ll(Q0(a))*Q0(op[k]>>32);Q2 val=-1e100;Q0 sel=-1;
Q3(Q0 h=z.head;h>=0;h=live[h].next){++joined;Q2 r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}val-=coef*diff;
if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);Q0 b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);
if(t==n)val+=w[k][0]-credit(k,z.rest);Q2 env=weighted?nd+share*(bd-nd):Q2(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+ES*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)Q1;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{Q3(Q0 i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)Q5;if(gate>-9.){U can=0;
Q3(Q0 h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
Q9(bits){Q0 k=i*64+__builtin_ctzll(bits);bits&=bits-1;add(k);}}}}if(!items)Q1 Q4;trim();survive+=items;
if(t==n)break;memset(slot,0,sizeof slot);groups=0;Q3(Q0 h=0;h<items;++h){auto u=pool[h];Q0 k=u.k;
links[t][h]=(u.prev<<9)+k;Qa Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];Q0 idx=hash&(HASH-1);Q9(slot[idx]){auto& old=next[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))break;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group& y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);Q3(Q0 i=0;i<cnt[k];++i){
Q0 v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}Q3(Q0 i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group& y=next[slot[idx]-1];u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}
++completed;tangent=-1e90;Q0 at=-1;
Q3(Q0 i=0;i<items;++i)if(pool[i].val>tangent&&cur.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)Q1 Q4;
Plan trial=cur;trial.a[rk(n)]=cur.a[rk(pool[at].k)];
Q3(Q0 i=n-1,h=pool[at].prev;i;--i){Q0 z=links[i][h];trial.a[rk(i)]=cur.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.value()>bestVal+1e-14){++wins;best=trial;bestVal=trial.value();gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));
}Q1 true;}bool recorded=Q4;Qb capture(Q2 progress){if(!recorded&&progress>=.25){parent=best;recorded=true;}}
Qb final(Q2 end){Q2 begin=cpu();if(begin+.004>=end)Q1;cur=best;reset();mobility=0.;if(!recorded)parent=cur;
Q3(Q0 i=1;i<=n;++i){Q0 x=cur.a[i];mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)Q1;
Q2 stop=begin+(end-begin)*(mobility>53?.55:.92);Q2 factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
Q0 base=clamp(Q0(beam*factor),64,1800),miss=0;Q2 pace=0.;Q3(Q0 i=0;i<rounds;++i){Q2 a=cpu(),left=stop-a;
if(left<.004||miss>=3)break;rev=(i+sequence)&1;cur=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(Q0(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)break;
beam=min(beam,Q0(min(3000.,left*.82/pace)));}Q2 mark=bestVal;if(!optimize(stop))break;Q2 speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(bestVal>mark+1e-14)miss=0;else ++miss;}used+=cpu()-begin;}}Q6 Site{
Q2 value[N],avg;Q2 bonus(Q0 t){Q1 clamp(.83*value[t],-.65*ES,.65*ES);}Qb note(Q0 t,Q2 next){
Q2 y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);Q2 a=clamp(y,-2.*ES,2.*ES);avg+=.0017*(a-avg);
value[t]+=.116*(a-avg-value[t]);}}Q6 Rcs{Q0 mode=1,maxBack=5;Q2 margin=.09,faith=.35,trigger=.14,spread=.69;
ll offered,rewound,won,descended;struct Pending{Move original,other;Q0 otherPivot,base,Q7;Q2 paid,alt;bool valid;
Qb reverse(Ldg::Book& book){book.undo(base);Q0 a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();Q3(Q0 i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];--Learn::Q7;}
};}Q0 ctrl=7;Q2 heat=.275,gumb=.067,wide=.94;Q2 goal=.47,tmax=.59,targetEnd=.024,cut=.32;
Q2 coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;Q0 dmin=9,dband=43,cperiod=40,tourMax=3;Q6 Cup {
constexpr Q0 K=4;Q0 owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];Q0 q,task[K][N],size[K];bool augment(Q0 i){
Q3(Q0 k=0;k<degree[i];++k){Q0 j=target[i][k];if(seen[j]==stamp)Q5;if(!owner[j]){owner[j]=i;Q1 true;}}
Q3(Q0 k=0;k<degree[i];++k){Q0 j=target[i][k];if(seen[j]==stamp)Q5;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;Q1 true;}}Q1 Q4;}bool cover(bool){Q3(Q0 i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;Q3(Q0 j=i+1;j<=n;++j){
Q0 x=cur.a[i],y=cur.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}Q3(Q0 i=n;i;--i){++stamp;augment(i);}
q=0;Q3(Q0 i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else ++q;if(q>K||q<2)Q1 Q4;q=0;
Q3(Q0 i=1;i<=n;++i)if(!owner[i]){size[q]=0;Q3(Q0 j=i;j;j=nxt[j])task[q][++size[q]]=cur.a[j];++q;}Q1 true;}}

Q6 Loom {using Byte=unsigned char;constexpr Q2 neg=-1e90;constexpr Q0 cap=80000000;
Q0 d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];Q0 dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
Q0 bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{Q0 r=0,m=0,c=0;
unique_ptr<Q2[]> buf;unique_ptr<Q0[]> addr;unique_ptr<Byte[]> trace;Qb reserve(Q0 a,Q0 b,Q0 t){
if(r<a)buf.reset(),buf.reset(new Q2[r=a]);if(m<b)addr.reset(),addr.reset(new Q0[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;Q2 a[N][N],b[N][N],z[N][N],w[N][N],co;Q0 why,states,rows,used;
Q8 Q2 fee(Q0 i,Q0 k,Q0 y){Q1 co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}
Qb setup(Q0 rad){Q0 id[]={0,1,2,3};
Q3(Q0 i=0;i<Cup::q;++i)Q3(Q0 j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);Q3(Q0 i=0;i<4;++i){
d[i]=i<Cup::q?Cup::size[id[i]]:0;Q3(Q0 u=1;u<=d[i];++u){Q0 y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;
O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}Q3(Q0 i=0;i<4;++i){Q3(Q0 u=1;u<=d[i];++u){Q0 y=x[i][u];
lo[i][u]=max(V[y].l,lo[i][u-1]+1);Q3(Q0 j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];
Q3(Q0 p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}hi[i][d[i]]=n;
Q3(Q0 u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}Q0 m=0;Q3(Q0 i=1;i<=n;++i){Q0 y=cur.a[i];rank0[y]=i;
if(ch[y])beg[++m]=i;}beg[m+1]=n+1;Q3(Q0 j=1;j<4;++j){Q0 k=0;Q3(Q0 u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
Q9(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
Q3(Q0 i=1;i<4;++i)Q3(Q0 j=1;j<4;++j)if(i!=j){Q0 a=0,b=0;Q3(Q0 u=0;u<=d[i];++u){
Q9(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;Q9(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}Q0 l=0,h=0;Q3(Q0 i=0;i<=m;++i){Q9(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
Q9(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
Q2 g=max(1,cur.g);co=g*invB;auto cost=[&](Q0 u,Q0 v){Q1 E[u][v].g-.000002*g*E[u][v].e;};Q3(Q0 v=1;v<=n;++v){
Q2 base=cost(x[ch[v]][r[v]-1],v);Q3(Q0 u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
Q3(Q0 u=0;u<=n;++u)Q3(Q0 k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=Q2;using I2 [[gnu::vector_size(16)]]=long long;
Q8 D2 load(Qa Q2 *p){D2 v;memcpy(&v,p,16);Q1 v;}
Q8 I2 readTag(Qa ll *p){I2 v;memcpy(&v,p,16);Q1 v;}Q8 Qb store(Qb *p,Qa auto &v){memcpy(p,&v,16);}
Q8 D2 mx(D2 x,D2 y){Q1 x>y?x:y;}Q2 solve(Q0 rad,Plan& out,Q2 end){states=rows=used=why=0;
if(!Cup::cover(Q4)||Cup::q>4){why=2;Q1 neg;}setup(rad);Q0 K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;
arena.reserve(4*sz,A*B*C,min(cap,A*sz));
Q2 *buf=arena.buf.get();Q0 *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
Q0 v[4]={},step[]={0,0,C,1};Q3(Q0 &u=v[1];u<A;++u)
Q3(Q0 v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
Q3(Q0 v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;Q1 neg;}v[3]=v3;Q0 h=u+v2+v3;Q0 l=L[h],p=H[h],id=v2*C+v3;Q3(Q0 i=1;i<4;++i){
Q0 j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}if(l>p)Q5;
if(states+p-l+1>cap){why=3;Q1 neg;}addr[u*B*C+id]=states-l;Byte *path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));Q2 *dst=buf+id*K;Q0 last[]={0,x[1][u],x[2][v2],x[3][v3]};
Q3(Q0 i=1;i<4;++i){Q2 *row=dst+i*sz;if(!v[i]){fill(row+l,row+p+1,neg);if(!h)row[0]=0;Q5;}
Q0 j=v2-(i==2),k=v3-(i==3);if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);Q5;}
Q0 ll=max(l,bot[j][k]),rr=min(p,top[j][k]);if(ll>rr){fill(row+l,row+p+1,neg);Q5;}
fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);Q0 y=last[i];Q2 f=0;Q3(Q0 c=1;c<i;++c)f+=fee(c,v[c],y);
Q2 d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];Q2 *src=dst-step[i]*K;Q0 k0=ll;
Q3(;k0<rr;k0+=2){Q0 k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}Q3(Q0 k=k0;k<=rr;++k){
Q2 e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Q2 p0=max(e0,e1),p1=max(e2,e3);
Q0 t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];Q3(Q0 k=l+1;k<=p;++k){
Q2 e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
Q2 p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));dst[k]=max(p0,p1);}
++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}Q2 best=neg;Q0 h=-1;
Q3(Q0 i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;Q1 neg;}
Q3(Q0 i=0;i<4;++i)v[i]=d[i];out=cur;Q3(Q0 t=n;t;--t){Q0 where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
Q0 prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
Q2 g=max(1,cur.g),real=out.g-cur.g-co*(out.c-cur.c)-g*.000002*(out.e-cur.e);Q1 real;}}Q6 Loom {
Q0 radius=8,passes,wins,all;Q2 spent,saved;bool small(){Q0 stack[4],c=0;Q3(Q0 i=1;i<=n;++i){Q0 x=best.a[i],j=0;
Q3(;j<c;++j){Q0 z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)break;}if(j==c){if(c==4)Q1 Q4;stack[c++]=x;}}Q1 true;}
Qb run(Q2 end){Q2 start=cpu();if(start+.01>=end||!small())Q1;cur=best;if(!Cup::cover(Q4))Q1;
Q0 states=1;Q3(Q0 i=0;i<Cup::q;++i)states*=Cup::size[i]+1;Q0 rad=states<(end-start)*25.e6?n:min(n,radius);Q0 miss=0;
Q3(Q0 i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;Q2 gain=solve(rad,out,end-.003);if(why)break;
++passes;all+=rad==n;if(gain>1.e-8&&out.c<=B&&out.value()>bestVal+1.e-13){Q2 old=bestVal;cur=out;retain();++wins;miss=0;
saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)break;rad=min(n,rad*2);++miss;}}spent=cpu()-start;}}
Q6 Cal{Q0 L[N],R[N],cl[N],seq[N][N],len[N],q,nx[N];Q2 weight[N][N],prob[N][N],same[N],logw[N][N],match[N][N];
Qb setup(){q=0;Cup::cover(Q4);Q3(Q0 i=1;i<=n;++i)if(!Cup::owner[i]){Q0 k=0;Q3(Q0 j=i;j;j=Cup::nxt[j]){
Q0 x=cur.a[j];seq[q][k++]=x;cl[x]=q;}len[q]=k;Q0 l=0,r=n+1;
Q3(Q0 j=0;j<k;++j){Q0 x=seq[q][j];L[x]=l=max(l+1,V[x].l);nx[x]=j+1==k?0:seq[q][j+1];}
Q3(Q0 j=k-1;j>=0;--j){Q0 x=seq[q][j];R[x]=r=min(r-1,V[x].r);}++q;}}Qb project(){Q3(Q0 c=0;c<q;++c){
Q3(Q0 i=0;i<len[c];++i){Q0 x=seq[c][i],y=i?seq[c][i-1]:0;Q2 z=i?0:1,total=0;Q0 j=L[y];Q3(Q0 t=L[x];t<=R[x];++t){
if(y)Q9(j<t&&j<=R[y])z+=prob[y][j++];total+=(prob[x][t]=weight[x][t]*max(1.e-145,z));}Q2 inv=1./total;
Q3(Q0 t=L[x];t<=R[x];++t)prob[x][t]*=inv;}Q2 a[N],b[N],*source=a,*target=b;Q0 y=0;Q3(Q0 i=len[c]-1;i>=0;--i){
Q0 x=seq[c][i],j=R[y];Q2 z=y?0:1,v=0,total=0,w=0;Q3(Q0 t=R[x];t>=L[x];--t){if(y)Q9(j>t&&j>=L[y])z+=source[j--];
if(y&&t+1>=L[y]&&t+1<=R[y])v+=prob[x][t]*source[t+1];total+=(prob[x][t]*=max(1.e-145,z));
w+=(target[t]=weight[x][t]*max(1.e-145,z));}same[x]=v/total;v=1./total;Q2 inv=1./w;
Q3(Q0 t=L[x];t<=R[x];++t)prob[x][t]*=v,target[t]*=inv;y=x;swap(source,target);}}}Qb combine(){
Q3(Q0 i=1;i<=n;++i)Q3(Q0 k=0;k<topK[i];++k){Q0 j=nbr[i][k],a=max(L[i],L[j]-1),b=min(R[i],R[j]-1);Q2 s=0.;
if(cl[i]==cl[j])s=nx[i]==j?same[i]:0;else Q3(Q0 t=a;t<=b;++t)s+=prob[i][t]*prob[j][t+1];match[i][j]=s;}}Qb fit(){
constexpr Q2 mass=2.,rate=.8,cross=.5;constexpr Q0 rounds=8;Q2 pay[N]={},O[N],P[N],s[N],o=0,p=0;
Q3(Q0 x=1;x<=n;++x)o+=V[x].o,p+=V[x].p;Q3(Q0 t=1;t<=n;++t){O[t]=o/n;P[t]=p/n;}Q2 coeff=mass*price*invB/ES;
Q3(Q0 step=0;step<rounds;++step){Q2 u=0,v=0,so[N],sp[N];Q3(Q0 t=1;t<=n;++t){
so[t]=coeff*(u+.5*O[t]);sp[t]=coeff*(v+.5*P[t]);u+=O[t];v+=P[t];}
Q3(Q0 x=1;x<=n;++x)Q3(Q0 t=L[x];t<=R[x];++t)logw[x][t]=sp[t]*V[x].o-so[t]*V[x].p-pay[t];
if(step&&cross>0)Q3(Q0 x=1;x<=n;++x)Q3(Q0 y:V[x].suc)if(cl[x]!=cl[y]){Q2 a=0,b=0;Q0 j=L[x];
Q3(Q0 t=L[y];t<=R[y]&&t<=R[x];++t){Q9(j<t&&j<=R[x])a+=prob[x][j++];logw[y][t]+=cross*log(max(.0001,a));}j=R[y];
Q3(Q0 t=R[x];t>=L[x]&&t>=L[y];--t){Q9(j>t&&j>=L[y])b+=prob[y][j--];logw[x][t]+=cross*log(max(.0001,b));}}
Q3(Q0 x=1;x<=n;++x){Q2 hi=*max_element(logw[x]+L[x],logw[x]+R[x]+1);
Q3(Q0 t=L[x];t<=R[x];++t)weight[x][t]=exp(max(-24.,logw[x][t]-hi));}project();fill(s+1,s+n+1,0.);
fill(O+1,O+n+1,0.),fill(P+1,P+n+1,0.);Q3(Q0 x=1;x<=n;++x)Q3(Q0 t=L[x];t<=R[x];++t){s[t]+=prob[x][t];
O[t]+=V[x].o*prob[x][t],P[t]+=V[x].p*prob[x][t];}Q3(Q0 t=1;t<=n;++t){pay[t]+=rate*log(max(1.e-8,s[t]));}}combine();}}
Q6 Signal{constexpr Q2 gauge=.8,temp=.215;Q2 P[N][N],U[N],V0[N],u[N],v[N];Qb calibrate(){
Cal::setup();Cal::fit();Q2 T=ES*temp;Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=0;j<=n;++j){Q2 p=0;if(i&&j)p=Cal::match[i][j];
if(!i&&j&&Cal::L[j]==1)p=Cal::prob[j][1];if(i&&!j&&Cal::R[i]==n)p=Cal::prob[i][n];
Q2 lift=clamp(log(max(Q2(n)*p,1e-14)),-3.,3.);if(p>0&&i!=j)P[i][j]=exp(clamp((W[i][j]/ES+.26*lift)/temp,-50.,25.));}
Q3(Q0 i=0;i<=n;++i)U[i]=V0[i]=1.;Q3(Q0 pass=0;pass<7&&gauge;++pass){fill(u,u+n+1,0.);fill(v,v+n+1,0.);
Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=0;j<=n;++j){Q2 z=P[i][j]*U[i]*V0[j];u[i]+=z;v[j]+=z;}Q3(Q0 i=0;i<=n;++i){
U[i]/=sqrt(max(1.e-16,u[i]));V0[i]/=sqrt(max(1.e-16,v[i]));}}Q2 a=0,b=0;
Q3(Q0 i=0;i<=n;++i)a+=(u[i]=log(U[i])*T),b+=(v[i]=log(V0[i])*T);a/=n+1;b/=n+1;Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=0;j<=n;++j){
Q0 price=lround(gauge*clamp(u[i]-a,-.75*ES,.75*ES))+lround(gauge*clamp(v[j]-b,-.75*ES,.75*ES));W[i][j]+=price;}}}
Qb chained(Q2 end){if(cpu()>=end)Q1;cur=best;reset();initW();if(cpu()+1<end)Signal::calibrate();Learn::init();
Q3(Q0 i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
Q2 start=cpu(),blockT=heat*ES;Q3(Q0 i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Q0 accepted=0,attempt=0;
ll improves=0,turn=0,stuck=0,same=0,stamp=0;Q2 now=start;Q9(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)Q1;
Q2 progress=(now-start)/(end-start);Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
Plan current=cur;Q2 old=bestVal;Loom::run(end);Flux::final(end);cur=bestVal>old+1e-12?best:current;reset();
Q3(Q0 i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)Q1;
progress=(now-start)/(end-start);}Repair r{};r.pivot=pick(n+1);Q0 tour=(ctrl&2)?pick(tourMax):3;Q3(Q0 j=0;j<tour;++j){
Q0 d=pick(n+1);auto w=[](Q0 k){Q1 W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.pivot))r.pivot=d;}++chains;Q0 lo=n,hi=0;
Q0 depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];Ldg::Book book;copy_n(Ldg::quota,2,Ldg::balance);
auto forbid=[&](Q0 e){Q0 x=cur.a[e],y=cur.a[e+1];Q0* p=&W[x][y];book.mark(*p,-Ldg::S*(1+Ldg::now));};
Q2 T=(ctrl&1)?blockT:ES*(heat*(1.-progress)+.006*progress);Plan keep,origin=cur;Q2 orig=cur.value(),record=bestVal;
Q2 kbest=-1e100;Q0 changed=0;Rcs::Pending reroute{};Pend::Hold wait{},saved{};
bool switched=Q4,armed=Q4,had=Q4,waiting=Q4,contains=Q4;bool visited=Q4,pickedBackup=Q4;
Q3(Q0 k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=ES*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;Ldg::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&Ldg::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.pivot,r.highest);
if(reroute.valid){using Q6 Rcs;++offered;Q2 continuation=reroute.paid+max(0.,r.highest);
bool back=continuation+margin*ES<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;r.second=-1.e100;++reroute.Q7;}reroute.valid=Q4;}
if(r.highest< -1e10)break;Q2 before=cur.value();Q0 oldSize=book.used;Ldg::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();forbid(q.a);forbid(q.b);forbid(q.d);
if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
auto update=[&](Q0 i){Q0& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);Q2 val=cur.value();Learn::sample(r.pivot,val);
if(val>kbest){keep=cur;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Rcs::won;}
if(Rcs::mode&&reroute.Q7<Rcs::maxBack&&r.highest-r.second<Rcs::spread*ES&&k+1<depth){Q2 paid=(val-before)*price;
if(paid<r.second-Rcs::trigger*ES){reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;
reroute.otherPivot=r.alternate;reroute.alt=r.second-Rcs::faith*r.temp*3.;reroute.valid=true;}}
if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}if(ctrl&4){
Q2 residual=(val-orig)*price-min(0,W[cur.a[r.pivot]][cur.a[r.pivot+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*ES+branchTax*T)&&!reroute.valid)break;}}book.undo();
if(Learn::Q7)Learn::finish(Learn::Q7>=depth);++attempt;if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;
if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Rcs::descended;}}else{++stuck;cur=origin;}
if((ctrl&1)&&attempt>=cperiod){Q2 target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-Q2(accepted)/attempt)),.004*ES,tmax*ES);accepted=attempt=0;}
if((ctrl&8)&&cur.value()<bestVal-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();else rebuild(lo+1,hi);
Q3(Q0 i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}Learn::sync();}}Q6 Fray {using Q6 Flux;
Q0 task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;Mask by[N];
struct Pick{ll value;U hash;Q0 parent,k;} choices[CAP*2];Q0 cutoff(Q0 t,Qa Mask& rest){Q0 d=t-1;Q3(;;){
Q0 b=first[t][d],unselected=0;Q3(Q0 i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
Q0 Q7=t-1-(b-slack[b])+unselected;if(Q7==slack[b])Q1 b;if(Q7<0||Q7>=d)Q1 0;d=Q7;}}
bool solve(Q2 end,Q0 cap,bool backwards,ll ceiling){++passes;Group* active=GA,*next=GB;Group& root=active[0];root={};
Q0 rank[N],l[N],o[N],p[N],freq[N]={};Q3(Q0 i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](Q0 x,Q0 y){
Q0 z=o[x]*p[y]-o[y]*p[x];Q1 z?z<0:x<y;});Q3(Q0 i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;Q3(Q0 i=1;i<=n;++i){Q0 x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(Q0(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}Q3(Q0 i=1;i<=n;++i){Q0 x=task[i];must[i]=0;Q3(Q0 j=1;j<i;++j){
Q0 y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Qa auto& prev=backwards?V[x].suc:V[x].pre;if(prev.empty())root.ready.set(i);
Q3(Q0 y:prev){Q0 j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}
freq[i]+=freq[i-1];slack[i]=i-freq[i];Q3(Q0 j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}
if(low>ceiling)Q1 Q4;Q3(Q0 t=n;t;--t)Q3(Q0 d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
Q3(Q0 j=0;j<=n/8;++j)Q3(Q0 k=1;k<256;++k){Q0 i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
Q0 Q7=1,sz=8;Q9(sz<8*cap)sz*=2;live[0].dc=low;Q3(Q0 t=1;t<=n;++t){if(cpu()>=end)Q1 Q4;
Q0 num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(Q0));auto prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](Qa Pick& a,Qa Pick& b){
Q1 a.value==b.value?a.hash<b.hash:a.value<b.value;});worst=choices[cap].value;num=cap;memset(ht,0,sz*sizeof(Q0));
Q3(Q0 j=0;j<num;++j){Q0 u=choices[j].hash&(sz-1);Q9(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};Q3(Q0 g=0;g<Q7;++g){
if(!(g&63)&&cpu()>=end)Q1 Q4;auto& z=active[g];Q0 b=cutoff(t,z.rest);++states;Q3(Q0 i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];Q9(mask){Q0 k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;
U a=before(z,k);ll extra=ll(Q0(op[k]))*Q0(a>>32)-ll(Q0(a))*Q0(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)Q5;U hash=z.hash^token[k];Q0 u=hash&(sz-1);Q9(ht[u]){auto& old=choices[ht[u]-1];
if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);if(!memcmp(&x,&y,sizeof x))break;}
u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;choices[num-1]={v,hash,g,k};}
else if(v<choices[ht[u]-1].value)choices[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)Q1 Q4;
if(num>cap)prune();Q7=num;Q3(Q0 j=0;j<num;++j){auto u=choices[j];Q0 k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.value;
auto& y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);Q3(Q0 d=0;d<cnt[k];++d){
Q0 v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}Q3(Q0 d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=cur;Q3(Q0 i=n,h=0;i;--i){Q0 z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)Q1 Q4;bool seen[N]={};Q3(Q0 i=1;i<=n;++i){
Q0 x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)Q1 Q4;Q3(Q0 y:V[x].pre)if(!seen[y])Q1 Q4;seen[x]=true;}
cur=q;retain();Q1 true;}Qb find(Q2 end){Q3(Q0 cap:{128,1024,4096})Q3(Q0 r=0;r<2;++r){
if(feasible||cpu()>=end)Q1;solve(end,cap,r,cap==128?cheap.c:B);}}}Q6 Shore{constexpr Q0 W=36;
constexpr ll inf=1LL<<60;Q0 cnt,len[W],pos[W],id[W],x[W],save[W],o[2*N],p[2*N],take[W][N];
ll cost[2*N],f[2*N][2*N],dp[W][N],best,base;Q2 end;bool stop;ll calls;Qb go(Q0 q,Q0 b,ll paid){
if(stop||paid>=best)Q1;if(!(++calls&31)&&cpu()>=end){stop=true;Q1;}fill(dp[0],dp[0]+b+1,inf);dp[0][0]=0;Q0 h=0;
Q3(Q0 j=0;j<q;++j){Q0 i=id[j],a=pos[i];fill(dp[j+1],dp[j+1]+b+1,inf);
Q3(Q0 t=0;t<=min(b,h);++t)Q3(Q0 k=0;k<=min(len[i],b-t);++k){ll z=dp[j][t]+cost[a+k];
if(z<dp[j+1][t+k])dp[j+1][t+k]=z,take[j][t+k]=k;}h+=len[i];}ll u=paid+dp[q][b];if(u>=best){Q1;}
Q3(Q0 j=q-1,t=b;j>=0;--j){Q0 i=id[j];x[i]=take[j][t];t-=x[i];}ll score=u,worst=0;Q0 r=0;Q3(Q0 j=0;j<q;++j){
Q0 i=id[j];ll penalty=0;Q3(Q0 k=0;k<q;++k)if(j!=k){Q0 y=id[k];ll a=f[pos[i]+x[i]][pos[y]+x[y]];
penalty+=a;if(j<k)score+=a;}if(penalty>worst)worst=penalty,r=j;}if(score<best){best=score;copy_n(x,cnt,save);}
if(!worst)Q1;swap(id[r],id[q-1]);Q0 v=id[q-1],k0=x[v],l=max(0,b-h+len[v]),z=min(len[v],b);Q3(Q0 k=k0;k<=z;++k){
x[v]=k;Q0 y=pos[v]+k;ll c=cost[y]+paid;if(c<best){
Q3(Q0 j=0;j<q-1;++j)Q3(Q0 t=pos[id[j]];t<=pos[id[j]]+len[id[j]];++t)cost[t]+=f[y][t];go(q-1,b-k,c);
Q3(Q0 j=0;j<q-1;++j)Q3(Q0 t=pos[id[j]];t<=pos[id[j]]+len[id[j]];++t)cost[t]-=f[y][t];}if(stop||best==u)break;
if(k==z&&l<k0){z=k0-1;k=l-1;l=k0;}}swap(id[r],id[q-1]);}
bool run(Q0 q,Q0 a[][N],Q0 k[],Qa vector<Q0>& at,Plan& out,Q2 limit){Q0 h=at.size(),g=h,O=0,P=0;
Q3(Q0 j=1;j<h;++j)if(at[j]>at[j-1]+1){if(g<h)Q1 Q4;g=j;
Q3(Q0 t=at[j-1]+1;t<at[j];++t){auto& z=V[out.a[t]];O+=z.o;P+=z.p;}}if(cpu()>=limit||q>=W)Q1 Q4;Q0 d=0;base=0;
Q3(Q0 i=0;i<q;++i){pos[i]=d;len[i]=k[i];id[i]=i;o[d]=p[d]=0;Q3(Q0 j=0;j<k[i];++j){auto& z=V[a[i][j]];base+=ll(o[d])*z.p;
o[d+1]=o[d]+z.o;p[d+1]=p[d]+z.p;++d;}Q3(Q0 j=pos[i];j<=d;++j)cost[j]=ll(o[j])*P+ll(p[d]-p[j])*O;++d;}
Q3(Q0 i=0;i<q;++i)Q3(Q0 j=0;j<i;++j){Q0 l=pos[i],r=pos[j],L=l+k[i],R=r+k[j];
Q3(Q0 u=l;u<=L;++u)Q3(Q0 v=r;v<=R;++v)f[u][v]=u==l||v==r?0:min(f[u-1][v]+ll(o[v])*(p[u]-p[u-1]),f[u][v-1]+ll(o[u])*(p[v]-p[v-1]));
Q3(Q0 u=L;u>=l;--u)Q3(Q0 v=R;v>=r;--v)f[v][u]=u==L||v==R?0:min(f[v][u+1]+ll(o[u+1]-o[u])*(p[R]-p[v]),f[v+1][u]+ll(o[v+1]-o[v])*(p[L]-p[u]));
ll low=f[L][R];base+=low;Q3(Q0 u=l;u<=L;++u)Q3(Q0 v=r;v<=R;++v){
ll z=f[u][v]+f[v][u]+ll(o[u])*(p[R]-p[v])+ll(o[v])*(p[L]-p[u])-low;f[u][v]=f[v][u]=z;}}
end=limit;cnt=q;best=inf;stop=Q4;go(q,g,0);if(stop||best>=inf)Q1 Q4;fill(x,x+q,0);Q0 t=0;
Q3(Q0 side:{0,1})Q9(t<(side?h:g)){ll A=-1,B=1;Q0 r=-1,last=0;Q3(Q0 i=0;i<q;++i){Q0 u=pos[i]+x[i];
Q3(Q0 j=x[i]+1;j<=(side?k[i]:save[i]);++j){Q0 v=pos[i]+j;ll C=o[v]-o[u],D=p[v]-p[u];if(A<0||C*B<A*D)A=C,B=D,r=i,last=j;}}
if(r<0)Q1 Q4;Q9(x[r]<last)out.a[at[t++]]=a[r][x[r]++];}Q1 true;}}Q6 Peel {using Q6 Flux;
ll states,arcs;Q0 parts,done;bool inside(Qa Plan& q){Q0 seen[N]={};Q3(Q0 i=1;i<=n;++i){
Q0 x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)Q1 Q4;Q3(Q0 y:V[x].pre)if(!seen[y])Q1 Q4;seen[x]=1;}
Q1 true;}bool leaf(Qa vector<Q0>& p,Q2 end){Q0 m=p.size();if(m<=1)Q1 true;Q0 rank[N],before[N],after[N];
Mask all;Q3(Q0 i=1;i<=n;++i)rank[cheap.a[i]]=i;Q3(Q0 i:p)all.set(cheap.a[i]);U hash=0,random=37499816439ULL;
Q3(Q0 j=0;j<m;++j){Q0 x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
Q3(Q0 y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
Q3(Q0 y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);Q3(Q0 t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}Q0 o=0,w=0;
Q3(Q0 i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;Q3(Q0 i=1,t=0;i<=n;++i){Q0 x=cheap.a[i];
if(all.has(x)){before[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Q0 lanes[36][N],d[36],len[36],x[36]={},cols=0,T=1;{
using Q6 Cup;Q3(Q0 i=1;i<=m;++i){owner[i]=nxt[i]=degree[i]=0;Q0 u=cheap.a[p[i-1]];Q3(Q0 j=i+1;j<=m;++j){
Q0 v=cheap.a[p[j-1]];if(desc[u][v]||V[u].r<=V[v].l)target[i][degree[i]++]=j;}}Q3(Q0 i=m;i;--i){++stamp;augment(i);}
Q3(Q0 i=1;i<=m;++i)if(owner[i])nxt[owner[i]]=i;Q3(Q0 i=1;i<=m;++i)if(!owner[i]){if(cols==35){T=0;cols=36;break;}Q0 k=0;
Q3(Q0 j=i;j;j=nxt[j])lanes[cols][k++]=cheap.a[p[j-1]];if(T>6500000/(k+1))T=0;d[cols]=T;len[cols++]=k;T*=k+1;}}
Plan q=cheap;if(cols<36&&Shore::run(cols,lanes,len,p,q,min(end,cpu()+.016))&&inside(q)){}else if(T){Qa ll inf=1LL<<61;
vector<ll> price(T,inf);vector<unsigned char> hist(T);Q0 t=0,h=0;Mask rest=all;price[0]=0;Q3(Q0 z=0;z<T;++z){
if(!(z&2047)&&cpu()>=end)Q1 Q4;if(z)Q3(Q0 j=0;;++j){if(x[j]<len[j]){
Q0 y=lanes[j][x[j]++];h+=V[y].o;rest.del(y);++t;break;}Q9(x[j]){Q0 y=lanes[j][--x[j]];h-=V[y].o;rest.set(y);--t;}}
if(price[z]==inf||t==m)Q5;++states;Q3(Q0 j=0;j<cols;++j)if(x[j]<len[j]){Q0 y=lanes[j][x[j]];
if(!cand[t].has(y)||rest.intersects(need[y]))Q5;++arcs;ll v=price[z]+ll(h+before[t])*V[y].p+ll(after[t])*V[y].o;
if(v<price[z+d[j]])price[z+d[j]]=v,hist[z+d[j]]=j;}}if(price[T-1]==inf)Q1 Q4;
Q3(Q0 i=m,z=T-1;i;){Q0 j=hist[z];q.a[p[--i]]=lanes[j][--x[j]];z-=d[j];}}else{
struct Leaf{Mask rest;U hash;ll cost;Q0 head,from;};Q0 H=1<<min(m+1,19),base[N];vector<Q0> pos(H),history;
vector<Leaf> a(1),b;a[0]={all,hash,0,0,0};Q3(Q0 t=0;t<m;++t){Q0 stamp=(t+1)*H;b.clear();Q3(Q0 j=0;j<Q0(a.size());++j){
if(!(++states&127)&&cpu()>=end)Q1 Q4;auto& u=a[j];Q3(Q0 z=0;z<8;++z){U mask=u.rest.a[z]&cand[t].a[z];Q9(mask){
Q0 y=z*64+__builtin_ctzll(mask);mask&=mask-1;if(u.rest.intersects(need[y]))Q5;++arcs;
ll value=u.cost+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.hash^token[y];
Q0 idx=h&(H-1),Q7=0;Q9(pos[idx]>=stamp){auto& v=b[pos[idx]-stamp];
if(v.hash==h&&!memcmp(&v.rest,&rest,sizeof rest))break;if(++Q7>168)Q1 Q4;idx=(idx+1)&(H-1);}if(pos[idx]<stamp){
if(Q0(b.size())==H/2)Q1 Q4;pos[idx]=stamp+b.size();b.push_back({rest,h,value,u.head+V[y].o,(j<<9)|y});}else{
auto& v=b[pos[idx]-stamp];if(value<v.cost)v.cost=value,v.from=(j<<9)|y;}}}}
if(b.empty()||b.size()+history.size()>(1<<23))Q1 Q4;base[t]=history.size();Q3(auto& v:b)history.push_back(v.from);
a.swap(b);}Q3(Q0 i=m-1,k=0;i>=0;--i){Q0 h=history[base[i]+k];q.a[p[i]]=h&511;k=h>>9;}}
q.assess();if(!inside(q))Q1 Q4;if(q.c<cheap.c){cur=q;retain();}Q1 true;}Qb run(Q2 end){
vector<vector<Q0>> pending(1);Q3(Q0 i=1;i<=n;++i)pending[0].push_back(i);Q9(!pending.empty()&&cpu()<end){
auto p=move(pending.back());pending.pop_back();Q0 m=p.size(),a=0,b=0,best=0;Q3(Q0 i=0;i<m;++i){Q0 lo=n,hi=0;
Q3(Q0 j=i;j<m;++j){auto& v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);if(i&&lo<=p[i-1])break;
if(j+1<m&&hi>=p[j+1])Q5;Q0 d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{++parts;
Q3(Q0 j=0;j<m;++j)cand[j]={};done+=leaf(p,end);}}}}Q6 Trim {Q0 dropped=0;bool extra(Q0 x,Q0 y){
Q1 V[x].r<V[y].l||(desc[x]&anc[y]).any();}Qb run(){Q3(Q0 x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](Q0 y){Q1 extra(x,y);});erase_if(V[x].pre,[&](Q0 y){Q1 extra(y,x);});}}}
// AL262 Q6. Exact rank costs on the mobile pairs whose order is not certified.
Q6 Affine {
using I=long long;
constexpr I INF=1LL<<60;
Q0 id[N],slot[N],at[N],way[N],len,assign[N];
I h[N],U[N],D[N],L[N],R[N],cost[N][N];
bool valid(Q0 i,Q0 j){
    Q0 x=id[i];
    Q1 V[x].l<=slot[j] && slot[j]<=V[x].r;
}
bool field(){
    len=0;
    I o=0,p=0;
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=cheap.a[i];
        if(V[x].l==V[x].r)p+=V[x].p;
    }
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=cheap.a[i];
        if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;Q5;}
        id[++len]=x;slot[len]=i;L[len]=o;R[len]=p;h[len]=INF;
    }
    if(!len)Q1 Q4;
    Q0 q[N];
    Q3(Q0 root=1;root<=len;root++)if(h[root]==INF){
        Q0 b=0,t=0;
        q[t++]=root;h[root]=0;
        Q9(b<t){
            Q0 i=q[b++],x=id[i];
            Q3(Q0 j=1;j<=len;j++){
                Q0 y=id[j];
                if(i==j||anc[x][y]||anc[y][x]||V[x].r<=V[y].l||V[y].r<=V[x].l)Q5;
                I hj=h[i]-I(V[x].o)*V[y].p+I(V[y].o)*V[x].p;
                if(h[j]==INF)h[j]=hj,q[t++]=j;
                else if(h[j]!=hj)Q1 Q4;
            }
        }
    }
    Q3(Q0 i=1;i<=len;i++){
        Q0 x=id[i];
        Q3(Q0 j=1;j<=len;j++)cost[i][j]=(len-j)*h[i]+L[j]*V[x].p+R[j]*V[x].o;
    }
    Q1 true;
}
bool solve(Q2 end){
    if(!field())Q1 Q4;
    fill_n(U,len+1,0);fill_n(D,len+1,0);fill_n(at,len+1,0);
    Q3(Q0 i=1;i<=len;i++){
        I dist[N];fill_n(dist,len+1,INF);
        bool seen[N]={};
        at[0]=i;Q0 j=0;
        do{
            Q0 x=at[j],nxt=0;I delta=INF;
            seen[j]=true;
            Q3(Q0 y=1;y<=len;y++)if(!seen[y]){
                if(valid(x,y)){
                    I c=cost[x][y]-U[x]-D[y];
                    if(c<dist[y])dist[y]=c,way[y]=j;
                }
                if(dist[y]<delta)delta=dist[y],nxt=y;
            }
            if(!nxt)Q1 Q4;
            Q3(Q0 y=0;y<=len;y++){
                if(seen[y])U[at[y]]+=delta,D[y]-=delta;
                else if(dist[y]<INF)dist[y]-=delta;
            }
            j=nxt;
        }Q9(at[j]);
        do{Q0 x=way[j];at[j]=at[x];j=x;}Q9(j);
        if(cpu()>=end)Q1 Q4;
    }
    Plan ans=cheap;
    Q0 pos[N]={};
    Q3(Q0 j=1;j<=len;j++)ans.a[slot[j]]=id[at[j]];
    Q3(Q0 i=1;i<=n;i++)pos[ans.a[i]]=i;
    // A violating pair may be uncrossed Q3 free on an optimal assignment face.
    Q0 rank[N]={};Q3(Q0 j=1;j<=len;j++)rank[id[j]]=j;
    Q0 Q7=0;bool change;
    do {
        change=Q4;
        Q3(Q0 i=1;i<=len;i++){
            Q0 x=id[i];
            Q3(Q0 y:V[x].suc)if(pos[x]>pos[y]){
                Q0 j=rank[y];if(!j)Q1 Q4;
                Q0 a=Q0(lower_bound(slot+1,slot+len+1,pos[y])-slot);
                Q0 b=Q0(lower_bound(slot+1,slot+len+1,pos[x])-slot);
                if(!valid(i,a)||!valid(j,b)||cost[i][a]+cost[j][b]!=cost[i][b]+cost[j][a])Q1 Q4;
                swap(ans.a[pos[x]],ans.a[pos[y]]);swap(pos[x],pos[y]);swap(at[a],at[b]);
                change=true;
            }
        }
        if((++Q7&7)==0&&cpu()>=end)Q1 Q4;
    }Q9(change);
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=ans.a[i];
        if(pos[x]!=i||V[x].l>i||V[x].r<i)Q1 Q4;
        Q3(Q0 y:V[x].pre)if(pos[y]>=i)Q1 Q4;
    }
    ans.assess();cur=ans;retain();Q1 true;
}
}

Q0 main(){
read();cheap.c=1LL<<62;construct(0.);if(n>1){Q3(Q0 i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
Q3(Q0 i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible){Density::compute();construct(0.,true);
if(!feasible)Affine::solve(LIMIT*.32);if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);
if(!feasible)Fray::find(LIMIT*.68);}cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);if(feasible&&cpu()+.002<LIMIT){
Trim::run();cur=best;reset();lists(Q+n*85000.);Q2 fr=.09;
initSpan();Q2 now=cpu();anneal(now,now+(LIMIT-now)*fr,Q4);chained(LIMIT);}}auto& res=feasible?best:cheap;
Q3(Q0 i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
