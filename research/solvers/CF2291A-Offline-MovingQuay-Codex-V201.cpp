#include <functional>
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
#define Q6 edgeScale
#define Q7 namespace
#define Q8 inline
#define Q9 count
#define Qa while
#define Qb const
#define Qc bool
#define Qd Ledger
#define Qe vector
#define Qf min
#define Qg cur
#define Qh void
#define Qi break
#define Qj pivot
#define Qk push_back
#define Ql next
#define Qm value
#define Qn reroute
#define Qo cheap
#define Qp else
#define Qq feasible
#define Qr true
#define Qs choices
using Q7 std;using ll=long long;constexpr Q0 N=508;Q2 LIMIT=4.52;
Q8 Q2 cpu(){Q1 clock()*(1./CLOCKS_PER_SEC);}Q7 Input {char buf[1<<16];Q0 x=0,y=0;
Q8 Q0 Ql(){if(x>=y){x=0;y=(Q0)fread(buf,1,sizeof buf,stdin);if(!y)Q1 0;}Q1 buf[x++];}
ll read(Qc f=Q4){Q0 c=Ql();Qa(c<=32&&c)c=Ql();ll a=0;Qa(c>='0'&&c<='9'){a=a*10+c-'0'; c=Ql();}
if(f){Q0 k=1000;a*=k;if(c=='.'){c=Ql();Qa(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Ql();}}}Q1 a;}}
uint64_t seed=14536031621304249141ULL;Q8 uint32_t rng(){seed^=seed<<7;seed^=seed>>9;Q1 (uint32_t)seed;}
Q8 Q0 pick(Q0 n){Q1 Q0((uint64_t(rng())*n)>>32);}Q8 Q2 uni(){Q1 (rng()+.5)*0x1p-32;}
struct Edge{Q0 g,e;};Q8 Edge operator+(Edge a, Edge b){Q1 {a.g+b.g,a.e+b.e};}
Q8 Edge operator-(Edge a, Edge b){Q1 {a.g-b.g,a.e-b.e};}struct Node{Q0 l,r,o,p;Qe<Q0> pre,suc;};
Q0 n,m;ll B,Cbase;Q2 invB;Node V[N];Q0 Q; Edge E[N][N];Q0 top[N],nt;bitset<N> anc[N],desc[N];Q0 dl[N];
struct Plan {Q0 a[N]={};ll c=0; Q0 g=0,e=0;Qh assess(){c=Cbase;g=Q;e=0;ll o=0;Q3(Q0 i=1;i<=n;++i){
Q0 x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
Q2 Qm()Qb{Q1 (g==0&&n>1?-60.:log((Q2)max(g,1)))-c*invB-.000002*e;}} Qg,best,Qo;
Q2 bestVal=-1e60;Qc Qq=Q4;Qh read(){using Input::read;n=read();ll L=read(); B=read();invB=1./B;
Q3(Q0 i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<=n;++j)E[i][j].g=read(1);
Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<=n;++j)E[i][j].e=read(1);m=read();
Q3(Q0 i=1;i<=m;++i){Q0 u=read(),v=read();V[u].suc.Qk(v);V[v].pre.Qk(u);}Q0 cnt[N];
Q3(Q0 i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(Q0)V[i].pre.size()))top[nt++]=i;}Q3(Q0 i=0;i<n;++i){
Q0 x=top[i];V[x].l=max(V[x].l,1+(Q0)anc[x].Q9());
Q3(Q0 y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=Qr;if(!--cnt[y])top[nt++]=y;}}
Q3(Q0 i=n-1;i>=0;--i){Q0 x=top[i];V[x].r=Qf(V[x].r,n-(Q0)desc[x].Q9());
Q3(Q0 y:V[x].pre){V[y].r=Qf(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=Qr;}++dl[V[x].r];}}Qh retain(){
if(Qg.c<Qo.c) Qo=Qg;if(Qg.c<=B){Q2 v=Qg.Qm();if(v>bestVal){Qq=Qr;best=Qg;bestVal=v;}}}
Q7 Density {struct Arc{Q0 u,rev;ll flow;};struct Cut{Qe<Arc> adj[N+2];Q0 lev[N+2],pos[N+2],q[N+2];
static constexpr Q0 S=0,T=N;Qh add(Q0 x,Q0 y,ll cap){
adj[x].Qk({y,Q0(adj[y].size()),cap});adj[y].Qk({x,Q0(adj[x].size())-1,0});}Qc bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;Q0 h=0,t=1;Qa(h<t){Q0 x=q[h++];
Q3(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}Q1 lev[T];}ll push(Q0 x,ll cap){
if(x==T)Q1 cap;Q3(Q0& k=pos[x];k<(Q0)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,Qf(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;Q1 z;}}}lev[x]=0;Q1 0;}Qh run(){
Qa(bfs()){memset(pos,0,sizeof pos);Qa(push(S,1LL<<60)>0){}}}};Cut net;Q0 mark[N],version;Q2 pr[N];
Qh split(Qb Qe<Q0>& s){ll O=0,P=0;++version;
Q3(Q0 x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();Q3(Q0 x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);Qp if(z<0)net.add(x,N,-z);Q3(Q0 y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();Qe<Q0> a,b;Q3(Q0 x:s)(net.lev[x]?a:b).Qk(x);
if(!a.empty()&&!b.empty()){split(a);split(b);Q1;}}Q2 f=5.*P/(O+5.*P);Q3(Q0 x:s)pr[x]=f;}
Qh compute(){Qe<Q0> all(n);iota(all.begin(),all.end(),1);split(all);}}Qc tile(Q0 l,Q0 r,Q2 end){
Q0 k=r-l+1;if(k<2||k>20)Q1 Q4;Q0 id[N]={},pr[21]={},ok[21]={};Q0 a[21];
Q3(Q0 i=0;i<k;++i){Q0 x=Qg.a[l+i];a[i]=x;id[x]=1<<i;}Q3(Q0 i=0;i<k;++i){
Q0 x=a[i];Q3(Q0 y:V[x].pre)pr[i]|=id[y];Q3(Q0 j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
Qb Q0 L=1<<k;constexpr ll inf=1LL<<61;static ll f[1<<20];static Q0 poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;Q3(Q0 s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)Q1 Q4;
Q0 v=ok[__builtin_popcount(s)]&~s;Qa(v){Q0 j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)Q5;
Q0 t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)Q1 Q4;Q0 z=L-1;Q3(Q0 i=r;i>=l;--i){Q0 j=from[z];z^=1<<j;Qg.a[i]=a[j];}Q1 Qr;}
Qh tiled(Q2 end){Q0 rmax=0,l=1;Q3(Q0 i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[Qg.a[i]].r);
if(rmax==i){tile(l,i,end);l=i+1;}}Qg.assess();retain();}Q7 Block {using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;Q0 Ql[N],prev[N],high=0,cursor=0,rank=0;Qh open(){Ql[0]=1;Q3(Q0 t=1;t<=n;++t){
Ql[t]=t+1;prev[t]=t-1;Q0 q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}Qh put(Q0 x){
Q0 q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;Q1;}
q=__builtin_ctzll(mask);bits=free[q];}Q0 j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}Ql[prev[j]]=Ql[j];prev[Ql[j]]=prev[j];}
Q0 start(Q0 d){if(d<=0)Q1 1;Qa(rank<d)++rank,cursor=Ql[cursor];Qa(rank>d)--rank,cursor=prev[cursor];
Q1 cursor+1;}};Bits support(Qb Q0* jobs,Q0 k){if(k<1||k>n)Q1 {};Q0 l=1,r=n+1-k;Bits pin,pre,post;
Q3(Q0 i=0;i<k;++i){Q0 x=jobs[i];if(pin[x]||pre[x])Q1 {};l=max(l,V[x].l-i);r=Qf(r,V[x].r-i);if(l>r)Q1 {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())Q1 {};Q0 head[N]{},link[N]{};
Q3(Q0 i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=Qf(r,V[i].r-k);Q0 d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)Q1 {};Lot p;p.open();Q0 m=0,delta[N]{};Q3(Q0 b=1;b<=n;++b){
Q3(Q0 j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}Q0 h=b-k+1;if(!m||p.high<h)Q5;
Q0 lo=p.start(h-m),hi=Qf(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
Q3(Q0 t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}Q1 ans;}}Q7 Frame {constexpr Q0 K=20;
using U=unsigned;Q0 left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;Q0 width;Qc tighten(Q2 end){Q3(Q0 i=1;i<=n;++i){if(!(i&31)&&cpu()>end)Q1 Q4;
auto support=Block::support(&i,1);if(support.none())Q1 Q4;Q0 a=1,b=n;Qa(!support[a])++a;
Qa(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);Q3(Q0 i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}Q1 Qr;}ll tab[K][2][1024];
Q8 ll at(Q0 s,Q0 c,Q0 j){Q1 regret[order[s][c]][order[s][j]];}Qc solve(Q2 end){width=0;
Q0 id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);Q3(Q0 t=1;t<=n;++t){
Q3(Q0 x=1;x<=n;++x)if(V[x].l==t){Q0 h=__builtin_ctz(~U(used));if(h==K){width=K+1;Q1 Q4;}
width=max(width,h+1);id[x]=h;used|=1<<h;Q3(Q0 j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)Q1 Q4;ll lower=Cbase;Q3(Q0 i=1;i<=n;++i)Q3(Q0 j=1;j<i;++j){
Q0 u=V[i].o*V[j].p,v=V[j].o*V[i].p;Q0 best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:Qf(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)Q1 Q4;
Qb Q0 size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;Q0 frequency[K+1]={},total=0,done=0;
Qe<Q0> key(size);Q3(Q0 j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;Q3(Q0 t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)Q1 Q4;
constexpr ll inf=1LL<<61;Qe<unsigned char> history(total);
Qe<ll> cost[]={Qe<ll>(size,inf),Qe<ll>(size,inf)};Qe<Q0> live[2];
cost[0][0]=lower;live[0].Qk(0);Q3(Q0 t=1;t<=n;++t){if(cpu()>end)Q1 Q4;
Q0 a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];Q3(Q0 h=0;h<width;++h)if(slot[t]>>h&1){Q0 x=order[t][h],q=0;
Q3(Q0 y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;Q3(Q0 j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;Q3(Q0 j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
Q3(Q0 j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}Q3(Q0 s:live[a]){
if(!(++states&8191)&&cpu()>end)Q1 Q4;ll Qm=cost[a][s];cost[a][s]=inf;
Q0 Qs=slot[t]&~s,must=Qs&drop[t];if(must){if(must&(must-1))Q5;Qs=must;}Qa(Qs){
Q0 h=__builtin_ctz(Qs);Qs&=Qs-1;if(pred[t][h]&~s)Q5;Q0 Ql=(s|(1<<h))&~drop[t];++arcs;
ll v=Qm+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;Q5;}if(v>=cost[b][Ql])Q5;
if(cost[b][Ql]==inf)live[b].Qk(Ql);cost[b][Ql]=v;history[base[t]+key[Ql]]=h;}}
if(live[b].empty())Q1 Q4;}Plan q=Qg;Q0 s=0;Q3(Q0 i=n;i;--i){Q0 h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)Q1 Q4;Q0 rank[N]={};
Q3(Q0 i=1;i<=n;++i){Q0 x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)Q1 Q4;
Q3(Q0 y:V[x].pre)if(!rank[y])Q1 Q4;rank[x]=i;}Qg=q;retain();Q1 Qr;}Qh rescue(Q2 end){
if(!tighten(end))Q1;Qg=Qo;tiled(end);if(!Qq)solve(end);}}Q2 priority[N];
Qh construct(Q2 noise,Qc iso=Q4){Q0 cnt[N],rem[N]={};Q2 pri[N];ll O[N],P[N];Q3(Q0 i=n-1;i>=0;--i){
Q0 x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](Q0 i,Q0 j){Q1 O[i]*P[j]<O[j]*P[i];});
Q3(Q0 y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
Q3(Q0 t=1;t<=n;++t){Q0 limit=t,q=0;Qa(limit<n&&(q+=rem[limit])<limit-t+1)++limit;Q2 key=-1.e80;Q0 x=0;
Q3(Q0 j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);Qg.a[t]=x;cnt[x]=-1;--rem[V[x].r];Q3(Q0 y:V[x].suc)--cnt[y];}Qg.assess(); retain();}
Q0 ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];Q0 sl[N],sr[N];Edge lost[N];Q0 tmp[N];Q8 Q0 le(Q0 x){
Q0 v=leftEnd[x];if(v)Q1 v;v=V[x].l;Q3(Q0 y:V[x].pre)v=max(v,ix[y]+1);Q1 leftEnd[x]=v;}Q8 Q0 ri(Q0 x){
Q0 v=rightEnd[x];if(v)Q1 v;v=V[x].r;Q3(Q0 y:V[x].suc)v=Qf(v,ix[y]-1);Q1 rightEnd[x]=v;}
Q8 Qh rebuild(Q0 l,Q0 r,Qc reset=Q4){Q0* a=Qg.a;Q3(Q0 i=l;i<=r;++i){
Q0 x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){Q3(Q0 u:h.pre)rightEnd[u]=0;Q3(Q0 u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}Qh reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,Qr);}
Q8 Qc shift(Q0 b,Q0 c,Q0 d){if(!d)Q1 Qr;Q0* z=d>0?sr:sl;Q0 h=abs(d);
Q3(Q0 j=b+1;j<=c;++j)if(z[j]<h)Q1 Q4;Q1 Qr;}Q8 Qc fwd(Q0 a,Q0 b,Q0 d){
if(b==a+1)Q1 ri(Qg.a[b])>=d;Q3(Q0 i=b;i>a;--i){if(sr[i]<d-b)Q1 Q4;
Q3(Q0 j:V[Qg.a[i]].suc)if(ix[j]>b&&ix[j]<=d)Q1 Q4;}Q1 Qr;}Q8 Qc rev(Q0 a,Q0 c,Q0 d){
if(c+1==d)Q1 le(Qg.a[d])<=a+1;Q3(Q0 i=c+1;i<=d;++i){if(sl[i]<c-a)Q1 Q4;
Q3(Q0 j:V[Qg.a[i]].pre)if(ix[j]>a&&ix[j]<=c)Q1 Q4;}Q1 Qr;}struct Move {Q0 a,b,c,d;ll dc;Edge dx;
Q8 Qc ok() Qb {if(b==c){if(b-a<=d-c)Q1 fwd(a,b,d)&&shift(c,d,a-b);Q1 rev(a,c,d)&&shift(a,b,d-c);}
Q1 fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}Q8 Qh eval(){Q0* p=Qg.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}Qp{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Q8 Qh apply(){Q0* p=Qg.a;Q0 x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
Qp{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}Qp if(x==z){
Q3(Q0 i=1;i<=x;++i)swap(p[a+i],p[c+i]);}Qp{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}Qg.g+=dx.g;Qg.e+=dx.e;Qg.c+=dc;if(y&&x==z){
Q0 u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;Q3(Q0 k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}Qp rebuild(a+1,d);}};Q2 Q6=1;Q0 topK[N],nbr[N][N];Qh lists(Q2 price){Q2 s=0,s2=0;Q0 Q9=0;
Q3(Q0 i=1;i<=n;++i){auto h=[&](Q0 j){Q1 E[i][j].g-price*.000002*E[i][j].e;};Q0 t=0;
Q3(Q0 j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) Q5;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++Q9;}
sort(nbr[i],nbr[i]+t,[&](Q0 x,Q0 y){Q1 h(x)>h(y);});topK[i]=t;}
if(Q9)Q6=max(50.,sqrt(max(0.,s2/Q9-(s/Q9)*(s/Q9))));}Q8 Q0 span(Q0 h){Q0 t=rng()&7;
if(t<2)Q1 h;if(t<5)Q1 Qf(h,12);if(t==5)Q1 Qf(h,4);Q1 1+pick(h);}
Q8 Q0 length(){Q1 1+__builtin_ctz((rng()&0x3fff)|0x4000);}Q8 Qc suggest(Move& u,Q0 kind){
Q0 i=1+pick(n),x=Qg.a[i];if(kind<4){Qc dir=rng()&1;Q0 h=dir?ri(x)-i:i-le(x);if(h<1)Q1 Q4;
Q0 j=1+pick(span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}Qp{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;Qp u.b=u.a+1;}}Qp if(kind<8){if(i==n)Q1 Q4;Q0 j=i+1+pick(span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=Qf(i+length()-1,j-1);Qp u.b=u.c=max(i,j-length());}Qp{
Q0 l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)Q1 Q4;u.b=u.a+l;u.c=u.d-r;}}Qp{
Q0 k=topK[x];if(!k)Q1 Q4;Q0 v=nbr[x][pick(Qf(k,8+pick(48)))];Q0 j=ix[v];if(i+1==j)Q1 Q4;
Q0 t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=Qf(n,j+t-1);}Qp{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}Qp{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?Qf(i-1,j+t-1):max(j,i-t);}}Q1 Qr;}ll tries=0,legal=0,applied=0;
Q2 logt[65536];Qh anneal(Q2 start,Q2 stop,Qc cost){if(!(stop>start))Q1;
Q2 initial=cost?2.5e8:Q6*.65;Q2 terminal=cost?4e4:Q6*.038;Q3(Q0 batch=0;;++batch){
Q2 f=(cpu()-start)/(stop-start);if(!(f<1.))Qi;Q2 T=initial*pow(terminal/initial,f);Q3(Q0 k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())Q5;++legal;v.eval();if(!cost&&Qg.c+v.dc>B)Q5;
Q2 diff=cost?-Q2(v.dc):v.dx.g-max(Qg.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])Q5;v.apply();++applied;retain();if(cost&&Qq)Q1;}}}
alignas(64) Q0 W[N][N],oldW[N];Q2 price;Q7 Mast {Q0 lo[N],hi[N],k0[N],delta[N][N];ll y0[N][N];Qh load(){
Q3(Q0 x=1;x<=n;x++){Q0 a=0,b=0;ll z=0;Q3(Q0 i=1;i<=n;i++)if(i!=x){Q0 c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}Qp if(!desc[x][i]&&V[x].r>V[i].l){delta[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=Qf(a+b,V[x].r-1);sort(delta[x],delta[x]+b);y0[x][a]=z;
Q3(Q0 t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+delta[x][t];}}ll cone(Q0 x,Q0 y){
Q0 a=max(lo[x],lo[y]-1),b=Qf(hi[x],hi[y]-1);if(a>b)Q1 1LL<<55;Qa(a<b){Q0 t=(a+b)/2;
if(delta[x][t-k0[x]]+delta[y][t+1-k0[y]]<0)a=t+1;Qp b=t;}
Q0 d=desc[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);Q1 max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
Q0 wk[N][N];Qh initW(){price=max(Qg.g,1);Q0 u[N]={},v[N]={};static Qc good[N][N];
Q3(Q0 x=1;x<=n;++x)Q3(Q0 t=0;t<topK[x];++t)good[x][nbr[x][t]]=Qr;
Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Mast::load();
Q3(Q0 x=1;x<=n;x++)Q3(Q0 j=0;j<topK[x];j++){Q0 y=nbr[x][j];
wk[x][y]=lround(Qf(Q6*.47,Mast::cone(x,y)*(price*invB*.22)));W[x][y]-=wk[x][y];}Q3(Q0 it=0;it<3;++it){
Q3(Q0 x=1;x<=n;++x){Q0 a[N],t=0;Q3(Q0 y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){Q0 h=Qf(3,(t-1)/5);nth_element(a,a+h,a+t,greater<Q0>());u[x]=a[h];}}Q3(Q0 y=1;y<=n;++y){Q0 a[N],t=0;
Q3(Q0 x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){Q0 h=Qf(3,(t-1)/5);nth_element(a,a+h,a+t,greater<Q0>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];Q8 Q2 jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
Q1 noise[j];}long long chains,steps,imps,scanned;Q0 spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
Qh initSpan(){Q3(Q0 h=0;h<=10;++h)Q3(Q0 x=1;x<=n;++x) spanCap[h][x]=h==10?n:Qf(n,2+Q0(maxspan*(.22+h*.17)/x));}
Q0 arcMode=1,arcGate=645,arcHistory=0,arcExact=5;Q2 arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm {Q0 floor[N],Ql[N],mid[N],ok[N];} armF,armR;Q7 Pend {Q0 mode=7,span=99,capacity=3;
Q2 weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{
Q0 Q9=0,x[3],y[3];Q0 pos(Q0 j=0)Qb{Q1 j>=Q9?-1:ix[x[j]];}
Q0 debt(Q0 j=0)Qb{Q1 j>=Q9?0:max(0,-W[x[j]][y[j]]);}Q2 rebate()Qb{
auto v=[&](Q0 i){Q1 clamp(debt(i)-minimum*Q6,0.,ceiling*Q6);};Q1 weight*v(0);}
Qc apply(Qb Move& q,Q0& p){Q0* a=Qg.a;Q0 r[7],m=0,prev=-1;auto key=[&](Q0 j){Q1 oldW[a[j]];};
Q3(Q0 i=0;i<Q9;++i){Q0 z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}Qp ++cut;}
Qc changed=prev>=0&&key(prev)+margin*Q6<Qf(0,key(p));if(changed){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;Q9=0;Q3(Q0 i=0;i<m;++i){
Q0 z=r[i],v=key(z);if(z==p||v>= -minimum*Q6)Q5;Q0 j=Q9;if(j==capacity&&oldW[x[j-1]]<=v)Q5;
if(j==capacity)--j;Qp ++Q9;Qa(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}Q1 changed;}};}Q7 Qd {constexpr Q0 S=1<<23;Q0 now,quota[2]={51,51},balance[2];
Q2 toll[2]={.30,.08};Q8 Q0 code(Q0 x){Q1 (S/2-x)>>23;}Q8 Q0 age(Q0 i){Q1 i!=now;}
Q8 Q0 lift(Q0& a,Q0& b,Q0& c,Q0& d,Q0 m){Q0 r=code(m),slot=age(r);if(!balance[slot])Q1 -1;
if(m==a)a+=r*S;Qp if(m==b)b+=r*S;Qp if(m==c)c+=r*S;Qp d+=r*S;Q1 slot;}struct Entry{Q0 *where,before;};
struct Book{Entry a[512];Q0 used=0;Qh mark(Q0& x,Q0 d){a[used++]={&x,x};x+=d;}Qh undo(Q0 b=0){
Qa(used>b){auto [p,v]=a[--used];*p=v;}}Qh post(Q0& x){if(x< -S/2){Q0 r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {Q0 f[3],g[3],owed;Q2 extra=0.,discount=0.,low,cap;Qc active;
Qh prepare(Qb Pend::Hold& wait,Qc two,Q0 k=0){
owed=wait.Q9;Q3(Q0 i=0;i<3;++i){f[i]=wait.pos(i);g[i]=Qf(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*Q6;cap=Pend::ceiling*Q6;
extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
Q8 Q2 add(Q0 a,Q0 b,Q0 c,Q0 d,Q0 x,Q0 y,Q0 z,Q0 t=0){Q0 prev[2]={},s=0;Q3(Q0 i=0;i<owed&&s<2;++i){
Q0 h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}Q0 j=Qf(x,y),k=Qf(z,t),l=max(j,k),m=Qf(max(x,y),max(z,t));
Q0 one=clamp(-Qf(j,k),0,250000),two=clamp(-Qf(l,m),0,250000);Q0 p=max({two,Qf(prev[0],one),prev[1]});
Q1 beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}Q0 Qj; Q2 beta,temp,coeff;
Q2 highest,second;Move move,backup;Q0 Ql,alternate;Q8 Qh offer(Q2 h,Q0 a,Q0 b,Q0 c,Q0 d,Q0 nx){
if(h>highest){second=highest;backup=move;alternate=Ql;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;Ql=nx;}Qp{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<Qc reverse>Q8 Qh tryIt(Q0 a,Q0 b,Q0 d){++scanned;Q0* p=Qg.a;
Q0 x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];Q0 weak=Qf(x,Qf(y,z)),paid=-1;if(weak< -Qd::S/2){
Q0 zero=0;paid=Qd::lift(x,y,z,zero,weak);weak=Qf(x,Qf(y,z));if(paid<0||weak< -Qd::S/2)Q1;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(Qg.c+dc>B)Q1;
Q2 h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,Qf(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Qd::toll[paid]*Q6;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<Qc reverse>Q8 Qh doSwap(Q0 i,Q0 j){
++scanned;Q0* p=Qg.a;Q0 x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];Q0 z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
Q0 weak=Qf(Qf(x,y),Qf(z,t)),paid=-1;if(weak< -Qd::S/2){paid=Qd::lift(x,y,z,t,weak);
weak=Qf(Qf(x,y),Qf(z,t));if(paid<0||weak< -Qd::S/2)Q1;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(Qg.c+dc>B)Q1;
Q2 h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,Qf(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Qd::toll[paid]*Q6;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<Q0 side>Q8 Q0 flank(Arm& f,Qb Q0 *limit,Q0 tau){
Qb Q0 x=side>0?Qj:n-Qj,last=n-x;Q0 *p=Qg.a;Q0 room[N],block[N],stack[N],in[N];Q0 troom=n,flat=n,mid=n;
Q3(Q0 t=1;t<=last;++t){Q0 i=x+t,j=side>0?i:n+1-i;Q0 a=side>0?i:n-i,b=Qj;
Q0 tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];Q0 head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;Q0 left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=Qf(troom,right);f.floor[t]=flat=Qf(flat,left);Q0 z=left;Q3(Q0 y:(side>0?V[p[j]].pre:V[p[j]].suc)){
Q0 s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=Qf(z,s-1);Qp if(side<0)mid=Qf(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=Qf(mid,flat);}Q0 top=0,take=last+1,Ql=last+1,Q9=0;Q0 follow[N];Q3(Q0 t=last;t>=1;--t){
f.Ql[t]=Ql;if(f.ok[t])Ql=t;follow[t]=take;if(in[t])take=t;}f.Ql[0]=Ql;Q3(Q0 t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;Qa(top&&block[stack[top-1]]>=t)--top;
Q0 end=Qf(t+Qf(room[t],limit[t]),top?stack[top-1]-1:last);Q9+=end-t;if(f.ok[t]){
if(side>0)Q3(Q0 u=t+1;u<=end;++u)tryIt<Q4>(Qj,Qj+t,Qj+u);
Qp Q3(Q0 u=t+1;u<=end;++u)tryIt<Qr>(Qj-u,Qj-t,Qj);}Qp{
if(side>0)Q3(Q0 u=follow[t];u<=end;u=follow[u])tryIt<Q4>(Qj,Qj+t,Qj+u);
Qp Q3(Q0 u=follow[t];u<=end;u=follow[u])tryIt<Qr>(Qj-u,Qj-t,Qj);}}Q1 Q9;}
Q8 Qh filtered(Qb Q0* limit){Q0 tau=Q0(-Q6*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=scanned;Q0 Q9=flank<1>(armF,limit,tau); Q9+=flank<-1>(armR,limit,tau);Q0 cap=n-Qj;
Q3(Q0 t=1;t<=Qj;++t){cap=Qf(cap,armR.mid[t]);Qa(cap&&armF.floor[cap]<t)--cap;if(!cap)Qi;
Q0 end=Qf(limit[t],cap);Q9+=end;if(armR.ok[t]){Q3(Q0 u=1;u<=end;++u)tryIt<Q4>(Qj-t,Qj,Qj+u);}
Qp Q3(Q0 u=armF.Ql[0];u<=end;u=armF.Ql[u])tryIt<Q4>(Qj-t,Qj,Qj+u);}
arcHistory=(arcHistory*15+Q9)/16;arcPairs+=scanned-before;arcWould+=Q9;}Qh scan(){second=highest=-1e100;
Qb Q0* limit=spanCap[pick(1000)<full?10:pick(10)];Qb Q0 x=Qj;Q0* p=Qg.a;if(pick(100)<swapprob){
Q3(Q0 i=max(1,x);i<=Qf(x+1,n);++i){Q0 l=le(p[i]),r=ri(p[i]);Q3(Q0 j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)Q5;doSwap<Qr>(j,i);}if(j>i+1){if(le(p[j])>i)Q5;doSwap<Q4>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);Q1;}ll from=scanned;Q0 cap=n;
Q3(Q0 b=x+1;b<n;++b){cap=Qf(cap,sr[b]);if(!cap)Qi;Q0 end=Qf(b+Qf(cap,limit[b-x]),n);
if(le(p[b+1])>x+1)Q5;tryIt<Q4>(x,b,b+1);Q3(Q0 d=b+2;d<=end;++d){if(sl[d]<b-x)Qi;Qc bad=Q4;
Q3(Q0 j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=Qr;Qi;}if(bad)Qi;tryIt<Q4>(x,b,d);}}cap=n;
Q3(Q0 b=x-1;b>0;--b){cap=Qf(cap,sl[b+1]);if(!cap)Qi;Q0 beg=max(b-Qf(cap,limit[x-b]),0);if(ri(p[b])<x)Q5;
tryIt<Qr>(b-1,b,x);Q3(Q0 a=b-2;a>=beg;--a){if(sr[a+1]<x-b)Qi;Qc bad=Q4;
Q3(Q0 j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=Qr;Qi;}if(bad)Qi;tryIt<Qr>(a,b,x);}}cap=n;
Q3(Q0 a=x-1;a>=0;--a){cap=Qf(cap,sr[a+1]);Q3(Q0 j:V[p[a+1]].suc)if(ix[j]>x)cap=Qf(cap,ix[j]-x-1);if(!cap)Qi;
Q0 end=Qf(n,x+Qf(cap,limit[x-a]));Q3(Q0 d=x+1;d<=end;++d){if(sl[d]<x-a)Qi;tryIt<Q4>(a,x,d);}}
arcHistory=(15*arcHistory+Q0(scanned-from))/16;}};Q0 widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;Q0 rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<Q0 D>Qc cross(Repair& f,Qb Move* rescue=nullptr){Qb Q0 x=D>0?f.Qj:n-f.Qj;Q0 *p=Qg.a;
auto slot=[](Q0 i){Q1 D>0?i:n+1-i;};auto node=[&](Q0 i){Q1 p[slot(i)];};
auto price=[&](Q0 i,Q0 j){Q1 D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
auto rm=[](Q0 i){Q1 D>0?sr[i]:sl[n+1-i];};auto lm=[](Q0 i){Q1 D>0?sl[i]:sr[n+1-i];};
struct Chord {Q0 a,c,v,w;Q2 key;};Chord list[10];Q0 Q9=0;auto top=[&](Q0 a,Q0 c){if(!rm(a+1))Q1;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)Q1;Q0 v=price(a,c),w=price(c,a);if(rescue){Q0 weak=Qf(v,w);
if(weak>= -Qd::S/2||Qd::code(weak)!=Qd::now||!Qd::balance[0])Q1;
weak==v?v+=Qd::now*Qd::S:w+=Qd::now*Qd::S;if(Qf(v,w)< -Qd::S/2)Q1;
list[Q9++]={a,c,v,w,0.};Q1;}if(Qf(v,w)< -Qd::S/2)Q1;
Q2 key=v+w-price(a,a)-price(c,c)-f.beta*Qf(0,Qf(v,w))*.83+f.temp*jitter();
if(Q9==topChord&&key<=list[Q9-1].key)Q1;Q0 idx=Q9<topChord?Q9++:Q9-1;
Qa(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
Q0 h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};Q3(Q0 j=0;j<3;++j)Q3(Q0 k=j+1;k<3;++k){
Q0 a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}Qp if(x<n){
Q3(Q0 c=x+2;c<n;++c)top(x,c);Q3(Q0 a=0;a<x-1;++a)top(a,x);}Q0 ml[N],mr[N];Qc won=Q4;Q3(Q0 u=0;u<Q9;++u){
++chordReps;auto [a,c,v,w,ignore]=list[u];Q0 len=c-a,umax=a,hi=c;Q3(Q0 d=c+1;d<=Qf(n,c+widthChord);++d){
if(lm(d)<len)Qi;Qc bad=Q4;if(d>c+1)Q3(Q0 y:(D>0?V[node(d)].pre:V[node(d)].suc)){
Q0 t=slot(ix[y]);if(t>a&&t<=c){bad=Qr;Qi;}}if(bad)Qi;hi=d;}if(hi==c)Q5;ml[c]=mr[c]=n;
Q3(Q0 i=c-1;i>a;--i){ml[i]=Qf(ml[i+1],lm(i+1));mr[i]=Qf(mr[i+1],rm(i+1));}Q0 lim=n;
Q0 ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];Q0 px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
Q3(Q0 b=a+1;b<=Qf(c-1,a+widthChord);++b){lim=Qf(lim,rm(b));if(!lim)Qi;
Q3(Q0 y:(D>0?V[node(b)].suc:V[node(b)].pre)){Q0 t=slot(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)Q5;
Q0 end=Qf({hi,b+lim,b+len+mr[b]});Q3(Q0 d=max(c+1,b+len-ml[b]);d<=end;++d){if(b==a+1&&d==c+1)Q5;
++chordPairs;rpairs+=rescue!=nullptr;Q0 oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];Q0 py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(Qg.c+dc>B)Q5;Q0 m=price(b,d),t=price(d,b);
Q0 weak=Qf(Qf(v,w),Qf(m,t));if(weak< -Qd::S/2)Q5;
Q2 z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,Qf(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=Qd::toll[0]*Q6;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.Ql;f.second=f.highest;f.highest=z;won=Qr;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}Qp{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
Q0 where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.Ql=D>0?where:n-where;}}}}if(rescue&&won)++rhits;Q1 won;}
Q7 Learn {Q2 out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{Q0 x,y,w;Q2 Qm;};
Note notes[128];Q0 Q9=0,every=2100,last=0;Q0 prior[N][N],blend=1;Q2 rho=.039,seen=.1,debt=.25,ridge=.03;
Qh init(){Q3(Q0 i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}Qh sample(Q0 k,Q2 Qm){
Q0 x=Qg.a[k],y=Qg.a[k+1];notes[Q9++]={x,y,prior[x][y],Qm};}Qh finish(Qc truncated){
Q2 future=notes[Q9-1].Qm;Q3(Q0 i=Q9-1;i>=0;--i){auto [x,y,w,Qm]=notes[i];if(i+1<Q9||!truncated){
Q2 gap=(future-Qm)*price;Q2 estimate=(-w+out[x]+in[y]);if(estimate>seen*Q6){
Q2 e=clamp(gap-estimate,-Q6,Q6);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*Q6,debt*Q6);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*Q6,debt*Q6);}}future=max(future,Qm);}Q9=0;}
Qh sync(){if(steps-last<every)Q1;++refreshed;last=steps;
Q0 x[N],y[N];Q3(Q0 i=0;i<=n;++i)x[i]=Q0(out[i]),y[i]=Q0(in[i]);
Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
Q0* p=Qg.a;Q3(Q0 i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}Q7 Flux {
constexpr Q0 CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
Qh set(Q0 i){a[i>>6]|=U(1)<<(i&63);}Qh del(Q0 i){a[i>>6]&=~(U(1)<<(i&63));}
Qc has(Q0 i)Qb{Q1 (a[i>>6]>>(i&63))&1;}Qc intersects(Qb Mask& b)Qb{
U v=0;Q3(Q0 j=0;j<8;++j)v|=a[j]&b.a[j];Q1 v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;Q0 d,head,alt;
Qc anchor;};struct Label{ll dc;Q2 val;float rank;Q0 prev,group,k,Ql;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];Q0 links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
Q0 succ[N][N],cnt[N];U token[N],op[N],table[64][256];
Q2 w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Qc rev;
Q0 rounds=7,sequence=0;Q2 mobility=0,freedom=89;Q2 used=0.,late=.862;
Q0 beam=640,radius=120,limit=12,preserve=1;Q8 Q0 rk(Q0 x){Q1 rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;Q2 tangent,gain;Plan parent;
Q0 atB[N],rankB[N],preB[N],sucB[N];Qc weighted=Q4;Q2 share=.285,shift=0.,bval[N];Qh alternate(){shift=0.;
Q3(Q0 t=1;t<=n;++t){Q0 x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;Q3(Q0 i=0;i<=n;++i){Q2 v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
Q8 Q2 credit(Q0 k,Qb Mask& r){Q0 x=sucB[k];Q2 a=k==n||r.has(k+1)?arc[k]:mean;
Q2 b=!x||r.has(x)?bval[k]:mean;Q1 a+share*(b-a);}Q8 Q0 diffB(Qb Group& z,Q0 t,Q0 k){
Q1 z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}Qh prepare(){Q0* p=Qg.a;
Group& root=GA[0];root={};root.anchor=Qr;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
Q2 q=.000002*max(Qg.g,1);coef=max(Qg.g,1)*invB;mean=0.;U x=1399123439;Q3(Q0 i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;Q0 u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;Q3(Q0 j=0;j<=n;++j){
Q0 v=p[rk(j)];Q0 r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=Q6*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*Q6;alternate();Q3(Q0 i=1;i<=n;++i){Q0 u=p[rk(i)];Qb Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);Qb auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);Q3(Q0 v:pred){
Q0 j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);Q3(Q0 t=2;t<=n;++t)Q3(Q0 q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;Q3(Q0 j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
Q3(Q0 j=0;j<=n/8;++j)Q3(Q0 k=1;k<256;++k){Q0 i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}Q8 U before(Qb Group& g,Q0 k){Q0 i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
Q1 g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Q7 Fare {
Q2 share=.41,cap=1.25;float future[N][N];Qh init(){Q3(Q0 i=1;i<=n;++i){
Q0 x=Qg.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;Q3(Q0 t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(Q0(op[i]))*Q0(op[t+1]>>32)-ll(Q0(op[i]>>32))*Q0(op[t+1]);best=max(best,0LL);}Qp best=0;
future[t][i]=float(share*Qf(cap*Q6,coef*best));}}}Q8 Q2 subtotal(Qb Group& g,Q0 t,Q0 first){
if(first>t)Q1 0.;Q2 q=0.;Q3(Q0 i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
Qa(bits){q+=future[t][64*i+__builtin_ctzll(bits)];bits&=bits-1;}}Q1 q;}}Q8 float trim(){
if(items<=beam)Q1 -1e30f;
nth_element(pool,pool+beam,pool+items,[](Qb Label& a,Qb Label& b){Q1 a.rank>b.rank;});items=beam;
Q1 pool[beam].rank;}Qc optimize(Q2 end){Q2 old=bestVal;prepare();Fare::init();Group* active=GA,*Ql=GB;
Q3(Q0 t=1;t<=n;++t){if(cpu()>=end)Q1 Q4;items=0;float worst=-1e30f;Q3(Q0 g=0;g<groups;++g){
if(!(g&255)&&cpu()>=end)Q1 Q4;Group& z=active[g];++scans;Q0 f=0,mandatory=0;Q3(Q0 i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+__builtin_ctzll(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;Qi;}mandatory=i*64+__builtin_ctzll(d);}}if(mandatory<0)Q5;
if(t-f>radius){if(mandatory&&mandatory!=f)Q5;mandatory=f;}Q2 fare=Fare::subtotal(z,t,f);
Q0 d=z.d+z.rest.has(t);auto add=[&](Q0 k){++trials;Q0 nd=d-(k<=t),bd=diffB(z,t,k);if(Qf(nd,bd)>limit)Q1;
U a=before(z,k);ll diff=ll(Q0(op[k]))*Q0(a>>32)-ll(Q0(a))*Q0(op[k]>>32);Q2 val=-1e100;Q0 sel=-1;
Q3(Q0 h=z.head;h>=0;h=live[h].Ql){++joined;Q2 r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
Q0 b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
Q2 env=weighted?nd+share*(bd-nd):Q2(Qf(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+Q6*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)Q1;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}Qp{Q3(Q0 i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)Q5;if(gate>-9.){U can=0;
Q3(Q0 h=z.head;h>=0;h=live[h].Ql)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
Qa(bits){Q0 k=i*64+__builtin_ctzll(bits);bits&=bits-1;add(k);}}}}if(!items)Q1 Q4;trim();survive+=items;
if(t==n)Qi;memset(slot,0,sizeof slot);groups=0;Q3(Q0 h=0;h<items;++h){auto u=pool[h];Q0 k=u.k;
links[t][h]=(u.prev<<9)+k;Qb Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];Q0 idx=hash&(HASH-1);Qa(slot[idx]){auto& old=Ql[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))Qi;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group& y=Ql[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.Ql;y.head=-1;y.anchor=!y.d;y.ready.del(k);Q3(Q0 i=0;i<cnt[k];++i){
Q0 v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}Q3(Q0 i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group& y=Ql[slot[idx]-1];u.Ql=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,Ql);}
++completed;tangent=-1e90;Q0 at=-1;
Q3(Q0 i=0;i<items;++i)if(pool[i].val>tangent&&Qg.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)Q1 Q4;
Plan trial=Qg;trial.a[rk(n)]=Qg.a[rk(pool[at].k)];
Q3(Q0 i=n-1,h=pool[at].prev;i;--i){Q0 z=links[i][h];trial.a[rk(i)]=Qg.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.Qm()>bestVal+1e-14){++wins;best=trial;bestVal=trial.Qm();
gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));}Q1 Qr;}Qc recorded=Q4;Qh capture(Q2 progress){
if(!recorded&&progress>=.25){parent=best;recorded=Qr;}}Qh final(Q2 end){Q2 begin=cpu();
if(begin+.004>=end)Q1;Qg=best;reset();mobility=0.;if(!recorded)parent=Qg;Q3(Q0 i=1;i<=n;++i){Q0 x=Qg.a[i];
mobility+=Qf(i-le(x),120)+Qf(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)Q1;
Q2 stop=begin+(end-begin)*(mobility>53?.55:.92);Q2 factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
Q0 base=clamp(Q0(beam*factor),64,1800),miss=0;Q2 pace=0.;Q3(Q0 i=0;i<rounds;++i){Q2 a=cpu(),left=stop-a;
if(left<.004||miss>=3)Qi;rev=(i+sequence)&1;Qg=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(Q0(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)Qi;
beam=Qf(beam,Q0(Qf(3000.,left*.82/pace)));}Q2 mark=bestVal;if(!optimize(stop))Qi;Q2 speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(bestVal>mark+1e-14)miss=0;Qp ++miss;}used+=cpu()-begin;}}Q7 Site{
Q2 Qm[N],avg;Q2 bonus(Q0 t){Q1 clamp(.83*Qm[t],-.65*Q6,.65*Q6);}
Qh note(Q0 t,Q2 Ql){Q2 y=max(0.,Ql)-max(0,-W[Qg.a[t]][Qg.a[t+1]]);
Q2 a=clamp(y,-2.*Q6,2.*Q6);avg+=.0017*(a-avg);Qm[t]+=.116*(a-avg-Qm[t]);}}Q7 Recourse{
Q0 mode=1,maxBack=5;Q2 margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;Q0 otherPivot,base,Q9;Q2 paid,alt;Qc valid;
Qh reverse(Qd::Book& book){book.undo(base);Q0 a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();Q3(Q0 i:{a,b,c,d})oldW[Qg.a[i]]=W[Qg.a[i]][Qg.a[i+1]];
--Learn::Q9;}};}Q0 ctrl=7;Q2 heat=.275,gumb=.067,wide=.94;Q2 goal=.47,tmax=.59,targetEnd=.024,cut=.32;
Q2 coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;Q0 dmin=9,dband=43,cperiod=40,tourMax=3;Q7 Cup {
constexpr Q0 K=4;Q0 owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];Q0 q,task[K][N],size[K];
Qc augment(Q0 i){Q3(Q0 k=0;k<degree[i];++k){Q0 j=target[i][k];if(seen[j]==stamp)Q5;
if(!owner[j]){owner[j]=i;Q1 Qr;}}Q3(Q0 k=0;k<degree[i];++k){Q0 j=target[i][k];if(seen[j]==stamp)Q5;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;Q1 Qr;}}Q1 Q4;}Qc cover(Qc){Q3(Q0 i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;Q3(Q0 j=i+1;j<=n;++j){
Q0 x=Qg.a[i],y=Qg.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
Q3(Q0 i=n;i;--i){++stamp;augment(i);}q=0;Q3(Q0 i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;Qp ++q;
if(q>K||q<2)Q1 Q4;q=0;Q3(Q0 i=1;i<=n;++i)if(!owner[i]){size[q]=0;
Q3(Q0 j=i;j;j=nxt[j])task[q][++size[q]]=Qg.a[j];++q;}Q1 Qr;}}

Q7 Loom {using Byte=unsigned char;constexpr Q2 neg=-1e90;constexpr Q0 cap=80000000;
Q0 d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
Q0 dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
Q0 bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{Q0 r=0,m=0,c=0;
unique_ptr<Q2[]> buf;unique_ptr<Q0[]> addr;unique_ptr<Byte[]> trace;Qh reserve(Q0 a,Q0 b,Q0 t){
if(r<a)buf.reset(),buf.reset(new Q2[r=a]);if(m<b)addr.reset(),addr.reset(new Q0[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;Q2 a[N][N],b[N][N],z[N][N],w[N][N],co;
Q0 why,states,rows,used;Q8 Q2 fee(Q0 i,Q0 k,Q0 y){
Q1 co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}Qh setup(Q0 rad){Q0 id[]={0,1,2,3};
Q3(Q0 i=0;i<Cup::q;++i)Q3(Q0 j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);
Q3(Q0 i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;Q3(Q0 u=1;u<=d[i];++u){
Q0 y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
Q3(Q0 i=0;i<4;++i){Q3(Q0 u=1;u<=d[i];++u){Q0 y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
Q3(Q0 j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];Q3(Q0 p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;Q3(Q0 u=d[i];u;--u)hi[i][u-1]=Qf(V[x[i][u]].r,hi[i][u])-1;}Q0 m=0;Q3(Q0 i=1;i<=n;++i){
Q0 y=Qg.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;Q3(Q0 j=1;j<4;++j){Q0 k=0;Q3(Q0 u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=Qf(hi[j][u],rank0[x[j][u+rad+1]]-1);
Qa(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
Q3(Q0 i=1;i<4;++i)Q3(Q0 j=1;j<4;++j)if(i!=j){Q0 a=0,b=0;Q3(Q0 u=0;u<=d[i];++u){
Qa(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;Qa(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}Q0 l=0,h=0;Q3(Q0 i=0;i<=m;++i){Qa(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
Qa(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=Qf(h,beg[Qf(m,i+rad)+1]-1-i);}
Q2 g=max(1,Qg.g);co=g*invB;auto cost=[&](Q0 u,Q0 v){Q1 E[u][v].g-.000002*g*E[u][v].e;};
Q3(Q0 v=1;v<=n;++v){Q2 base=cost(x[ch[v]][r[v]-1],v);Q3(Q0 u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
Q3(Q0 u=0;u<=n;++u)Q3(Q0 k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=Q2;using I2 [[gnu::vector_size(16)]]=long long;
Q8 D2 load(Qb Q2 *p){D2 v;memcpy(&v,p,16);Q1 v;}
Q8 I2 readTag(Qb ll *p){I2 v;memcpy(&v,p,16);Q1 v;}
Q8 Qh store(Qh *p,Qb auto &v){memcpy(p,&v,16);}Q8 D2 mx(D2 x,D2 y){Q1 x>y?x:y;}
Q2 solve(Q0 rad,Plan& out,Q2 end){states=rows=used=why=0;if(!Cup::cover(Q4)||Cup::q>4){why=2;Q1 neg;}
setup(rad);Q0 K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,Qf(cap,A*sz));
Q2 *buf=arena.buf.get();Q0 *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
Q0 v[4]={},step[]={0,0,C,1};Q3(Q0 &u=v[1];u<A;++u)
Q3(Q0 v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
Q3(Q0 v3=max(left[1][3][u],left[2][3][v2]),e=Qf(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;Q1 neg;}v[3]=v3;Q0 h=u+v2+v3;Q0 l=L[h],p=H[h],id=v2*C+v3;
Q3(Q0 i=1;i<4;++i){Q0 j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=Qf(p,Qf(finish[i][j],hi[i][j]-h));}
if(l>p)Q5;if(states+p-l+1>cap){why=3;Q1 neg;}addr[u*B*C+id]=states-l;Byte *path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));Q2 *dst=buf+id*K;
Q0 last[]={0,x[1][u],x[2][v2],x[3][v3]};Q3(Q0 i=1;i<4;++i){Q2 *row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;Q5;}Q0 j=v2-(i==2),k=v3-(i==3);
if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);Q5;}Q0 ll=max(l,bot[j][k]),rr=Qf(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);Q5;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);Q0 y=last[i];Q2 f=0;
Q3(Q0 c=1;c<i;++c)f+=fee(c,v[c],y);Q2 d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];
Q2 *src=dst-step[i]*K;Q0 k0=ll;Q3(;k0<rr;k0+=2){Q0 k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}Q3(Q0 k=k0;k<=rr;++k){
Q2 e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Q2 p0=max(e0,e1),p1=max(e2,e3);
Q0 t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];Q3(Q0 k=l+1;k<=p;++k){
Q2 e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
Q2 p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}Q2 best=neg;Q0 h=-1;
Q3(Q0 i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;Q1 neg;}
Q3(Q0 i=0;i<4;++i)v[i]=d[i];out=Qg;Q3(Q0 t=n;t;--t){Q0 where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
Q0 prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
Q2 g=max(1,Qg.g),real=out.g-Qg.g-co*(out.c-Qg.c)-g*.000002*(out.e-Qg.e);Q1 real;}}Q7 Loom {
Q0 radius=8,passes,wins,all;Q2 spent,saved;Qc small(){Q0 stack[4],c=0;Q3(Q0 i=1;i<=n;++i){
Q0 x=best.a[i],j=0;Q3(;j<c;++j){Q0 z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)Qi;}if(j==c){if(c==4)Q1 Q4;
stack[c++]=x;}}Q1 Qr;}Qh run(Q2 end){Q2 start=cpu();if(start+.01>=end||!small())Q1;Qg=best;
if(!Cup::cover(Q4))Q1;Q0 states=1;Q3(Q0 i=0;i<Cup::q;++i)states*=Cup::size[i]+1;
Q0 rad=states<(end-start)*25.e6?n:Qf(n,radius);Q0 miss=0;Q3(Q0 i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;
Q2 gain=solve(rad,out,end-.003);if(why)Qi;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.Qm()>bestVal+1.e-13){Q2 old=bestVal;Qg=out;retain();++wins;miss=0;
saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));}Qp{if(rad==n)Qi;rad=Qf(n,rad*2);++miss;}}
spent=cpu()-start;}}Qh chained(Q2 end){if(cpu()>=end)Q1;Qg=best;reset();initW();Learn::init();
Q3(Q0 i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
Q2 start=cpu(),blockT=heat*Q6;Q3(Q0 i=0;i<=n;++i)oldW[Qg.a[i]]=W[Qg.a[i]][Qg.a[i+1]];
Q0 accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;Q2 now=start;Qa(Qr){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)Q1;
Q2 progress=(now-start)/(end-start);Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
Plan current=Qg;Q2 old=bestVal;Loom::run(end);Flux::final(end);Qg=bestVal>old+1e-12?best:current;reset();
Q3(Q0 i=0;i<=n;++i)oldW[Qg.a[i]]=W[Qg.a[i]][Qg.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)Q1;
progress=(now-start)/(end-start);}Repair r{};r.Qj=pick(n+1);Q0 tour=(ctrl&2)?pick(tourMax):3;
Q3(Q0 j=0;j<tour;++j){Q0 d=pick(n+1);auto w=[](Q0 k){Q1 W[Qg.a[k]][Qg.a[k+1]];};if(w(d)<w(r.Qj))r.Qj=d;
}++chains;Q0 lo=n,hi=0;Q0 depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
Qd::Book book;copy_n(Qd::quota,2,Qd::balance);auto forbid=[&](Q0 e){
Q0 x=Qg.a[e],y=Qg.a[e+1];Q0* p=&W[x][y];book.mark(*p,-Qd::S*(1+Qd::now));};
Q2 T=(ctrl&1)?blockT:Q6*(heat*(1.-progress)+.006*progress);Plan keep,origin=Qg;
Q2 orig=Qg.Qm(),record=bestVal;Q2 kbest=-1e100;Q0 changed=0;Recourse::Pending Qn{};
Pend::Hold wait{},saved{};Qc switched=Q4,armed=Q4,had=Q4,waiting=Q4,contains=Q4;
Qc visited=Q4,pickedBackup=Q4;Q3(Q0 k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=Q6*gumb*(1.-roll*progress)*uni();r.coeff=Qg.g*invB;Qd::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&Qd::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}Qp if(rng()&1)cross<1>(r,p);Qp cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.Qj,r.highest);
if(Qn.valid){using Q7 Recourse;++offered;Q2 continuation=Qn.paid+max(0.,r.highest);
Qc back=continuation+margin*Q6<Qn.alt+Site::bonus(Qn.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;Qn.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=Qr;
r.move=Qn.other;r.Ql=Qn.otherPivot;r.highest=Qn.alt;r.second=-1.e100;++Qn.Q9;}
Qn.valid=Q4;}if(r.highest< -1e10)Qi;Q2 before=Qg.Qm();Q0 oldSize=book.used;Qd::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=Qf(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
auto update=[&](Q0 i){Q0& w=W[Qg.a[i]][Qg.a[i+1]];book.post(w);oldW[Qg.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.Qj=r.Ql;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.Qj);Q2 val=Qg.Qm();Learn::sample(r.Qj,val);
if(val>kbest){keep=Qg;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&Qn.Q9<Recourse::maxBack&&r.highest-r.second<Recourse::spread*Q6&&k+1<depth){
Q2 paid=(val-before)*price;if(paid<r.second-Recourse::trigger*Q6){
Qn.original=q;Qn.other=r.backup;Qn.base=oldSize;Qn.paid=paid;Qn.otherPivot=r.alternate;
Qn.alt=r.second-Recourse::faith*r.temp*3.;Qn.valid=Qr;}}
if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)Qi;}if(ctrl&4){
Q2 residual=(val-orig)*price-Qf(0,W[Qg.a[r.Qj]][Qg.a[r.Qj+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*Q6+branchTax*T)&&!Qn.valid)Qi;}}
book.undo();if(Learn::Q9)Learn::finish(Learn::Q9>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){Qg=keep;if(kbest!=orig){++accepted;turn+=changed;}Qp ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}Qp{++stuck;
Qg=origin;}if((ctrl&1)&&attempt>=cperiod){Q2 target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-Q2(accepted)/attempt)),.004*Q6,tmax*Q6);accepted=attempt=0;}
if((ctrl&8)&&Qg.Qm()<bestVal-24.*T/price){Qg=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
Qp rebuild(lo+1,hi);Q3(Q0 i=lo;i<=hi;++i)oldW[Qg.a[i]]=W[Qg.a[i]][Qg.a[i+1]];}Learn::sync();}}Q7 Fray {
using Q7 Flux;Q0 task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;
Mask by[N];struct Pick{ll Qm;U hash;Q0 parent,k;} Qs[CAP*2];Q0 cutoff(Q0 t,Qb Mask& rest){Q0 d=t-1;
Q3(;;){Q0 b=first[t][d],unselected=0;Q3(Q0 i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
Q0 Q9=t-1-(b-slack[b])+unselected;if(Q9==slack[b])Q1 b;if(Q9<0||Q9>=d)Q1 0;d=Q9;}}
Qc solve(Q2 end,Q0 cap,Qc backwards,ll ceiling){++passes;Group* active=GA,*Ql=GB;
Group& root=active[0];root={};Q0 rank[N],l[N],o[N],p[N],freq[N]={};Q3(Q0 i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](Q0 x,Q0 y){
Q0 z=o[x]*p[y]-o[y]*p[x];Q1 z?z<0:x<y;});Q3(Q0 i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;Q3(Q0 i=1;i<=n;++i){Q0 x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(Q0(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}Q3(Q0 i=1;i<=n;++i){Q0 x=task[i];must[i]=0;
Q3(Q0 j=1;j<i;++j){Q0 y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Qb auto& prev=backwards?V[x].suc:V[x].pre;
if(prev.empty())root.ready.set(i);Q3(Q0 y:prev){
Q0 j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
Q3(Q0 j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)Q1 Q4;
Q3(Q0 t=n;t;--t)Q3(Q0 d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
Q3(Q0 j=0;j<=n/8;++j)Q3(Q0 k=1;k<256;++k){Q0 i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
Q0 Q9=1,sz=8;Qa(sz<8*cap)sz*=2;live[0].dc=low;Q3(Q0 t=1;t<=n;++t){if(cpu()>=end)Q1 Q4;
Q0 num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(Q0));auto prune=[&](){++trims;
nth_element(Qs,Qs+cap,Qs+num,[](Qb Pick& a,Qb Pick& b){
Q1 a.Qm==b.Qm?a.hash<b.hash:a.Qm<b.Qm;});worst=Qs[cap].Qm;num=cap;memset(ht,0,sz*sizeof(Q0));
Q3(Q0 j=0;j<num;++j){Q0 u=Qs[j].hash&(sz-1);Qa(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};Q3(Q0 g=0;g<Q9;++g){
if(!(g&63)&&cpu()>=end)Q1 Q4;auto& z=active[g];Q0 b=cutoff(t,z.rest);++states;Q3(Q0 i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];Qa(mask){Q0 k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;
U a=before(z,k);ll extra=ll(Q0(op[k]))*Q0(a>>32)-ll(Q0(a))*Q0(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)Q5;U hash=z.hash^token[k];Q0 u=hash&(sz-1);Qa(ht[u]){
auto& old=Qs[ht[u]-1];if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,sizeof x))Qi;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;Qs[num-1]={v,hash,g,k};}
Qp if(v<Qs[ht[u]-1].Qm)Qs[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)Q1 Q4;
if(num>cap)prune();Q9=num;Q3(Q0 j=0;j<num;++j){auto u=Qs[j];Q0 k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.Qm;
auto& y=Ql[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);Q3(Q0 d=0;d<cnt[k];++d){
Q0 v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}Q3(Q0 d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,Ql);}Plan q=Qg;Q3(Q0 i=n,h=0;i;--i){Q0 z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)Q1 Q4;Qc seen[N]={};Q3(Q0 i=1;i<=n;++i){
Q0 x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)Q1 Q4;Q3(Q0 y:V[x].pre)if(!seen[y])Q1 Q4;
seen[x]=Qr;}Qg=q;retain();Q1 Qr;}Qh find(Q2 end){Q3(Q0 cap:{128,1024,4096})Q3(Q0 r=0;r<2;++r){
if(Qq||cpu()>=end)Q1;solve(end,cap,r,cap==128?Qo.c:B);}}}Q7 Peel {using Q7 Flux;
Qc pilot(Qb Qe<Q0>& p,Q0*before,Q0*after,Q2 end,Plan&res){constexpr Q0 Q=11;
Q0 n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using Q7 Cup;Q3(Q0 i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
Q3(Q0 j=i+1;j<=n0;j++)if(desc[Qo.a[p[i-1]]][Qo.a[p[j-1]]])target[i][degree[i]++]=j;}
Q3(Q0 i=n0;i;--i)++stamp,augment(i);Q3(Q0 i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
Q3(Q0 i=1;i<=n0;i++)if(!owner[i]){if(q==Q)Q1 Q4;Q3(Q0 j=i;j;j=nxt[j]){Q0 y=Qo.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}Q0 first[N]={},low[N],high[N];Q3(Q0 k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
Q0 x=Qo.a[p[k]];low[x]=0;high[x]=n0-1;Qa(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
Qa(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)Q1 Q4;Q0 m=band[n0-1],D=0,off[Q][Q];
Q3(Q0 i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))Q1 Q4;prod*=l[i]+1;
Q3(Q0 j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
Q3(Q0 k:p)Q3(Q0 y=0;y<l[i];y++)if(anc[Qo.a[k]][a[i][y]])need0[Qo.a[k]][i]=y+1;}Qb ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)Q1 Q4;Q0 base[Q],span=0;
Q3(Q0 i=0;i<q;i++)base[i]=span,span+=l[i]+1;Qe<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());
ll tilt[N]={};auto pos=[&](Q0 b,Q0 i,Q0 s,Q0 j){Q1 ((b*span+base[i]+s)*q+j);};
auto step=[&](Q0 k,Q0 i,Q0 s,Q0 j,Q0 t){Q0 y=a[i][s];auto&x=V[y];
Qc fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>Qf({s+t+n0-l[i]-l[j],high[y],k});
Q1 4000000000LL*fail+ll(o[i][s]+before[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};Q3(Q0 b=0;b<m;b++){
Q0 v=slot[b];Q0 gp=after[v]-after[v+1],go=before[v+1]-before[v];Q3(Q0 i=0;i<q;i++){ll x=0;Q3(Q0 z=1;z<=l[i];z++){
auto& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;Q3(Q0 j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}Q0 rounds=m?20:0;
Q3(Q0 it=0;it<=rounds;it++){fill(d.begin(),d.end(),INF);fill(f.begin(),f.end(),INF);fill(mu.begin(),mu.end(),INF);
Q3(Q0 i=1;i<q;i++)Q3(Q0 j=0;j<i;j++){Q0 w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
Q3(Q0 b=m;b>=0;b--)Q3(Q0 s=l[i];s>=0;s--)Q3(Q0 t=l[j];t>=0;t--){Q0 r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];if(s<l[i])v=Qf(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=Qf(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)Q3(Q0 b=0;b<m;b++)Q3(Q0 s=0;s<=l[i];s++)Q3(Q0 t=0;t<=l[j];t++){
Q0 r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=Qf(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=Qf(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]=Qf(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=Qf(mu[u],z);mu[v]=Qf(mu[v],z);}if(cpu()>=end)Q1 Q4;}Q3(Q0 b=m-1;b>=0;b--){Q0 lim=slot[b]+1;
Qe<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);Q3(Q0 i=0;i<q;i++)Q3(Q0 s=0;s<=l[i];s++){
Q3(Q0 j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}Q0 W=lim+1;pref[0]=suf[q*W]=0;
Q3(Q0 k=0;k<q;k++)Q3(Q0 y=0;y<=lim;y++){Q0 a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)Q3(Q0 s=0;s<=Qf(l[k],lim-y);s++)
pref[a+W+s]=Qf(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)Q3(Q0 s=0;s<=Qf(l[q-1-k],lim-y);s++)
suf[z-W+s]=Qf(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)Q5;
Q3(Q0 i=0;i<q;i++)Q3(Q0 s=0;s<=l[i];s++){ll h=INF;
Q3(Q0 v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=Qf(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)Q5;ll avg=h+u[base[i]+s]-pref[q*W+lim];
Q3(Q0 j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];Q3(Q0 j=0;j<q;j++)if(i!=j){
Q0 k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))Q1 Q4;}}}}
Qe<ll>().swap(f);Qe<ll>().swap(d);Qe<ll>cal((n0+1)*D);Q3(Q0 i=1;i<q;i++)Q3(Q0 j=0;j<i;j++){
Q0 w=l[j]+1,h=off[i][j];Q3(Q0 k=n0-1;k>=0;k--){Q0 b=band[k],hole=slot[b]==k&&b<m;
Q3(Q0 s=l[i];s>=0;s--)Q3(Q0 t=l[j];t>=0;t--){Q0 r=h+D*k+s*w+t;auto get=[&](Q0 x,Q0 y){
Q1 cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=Qf(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=Qf(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=end)Q1 Q4;}struct Item{ll paid;U key;Q0 last,parent;};Qe<Item> row={{0,0,0,-1}};
Q0 ht=Qf(n0+2,19);Qe<Q0>index(1<<ht);Qe<pair<ll,Q0>> heap={{0,0}};Q0 num=0;Qa(!heap.empty()){
pop_heap(heap.begin(),heap.end());auto [f,g]=heap.back();heap.pop_back();if(row[g].last<0)Q5;
row[g].last=~row[g].last;if(!(++num&255)&&cpu()>=end)Q1 Q4;Item Qg=row[g];Q0 x[Q],k=0,mass=0;
Q3(Q0 i=0;i<q;i++)x[i]=Qg.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=Qo;
Qa(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;Q1 Qr;}Q3(Q0 i=0;i<q;i++)if(x[i]<l[i]){
Q0 y=a[i][x[i]];if(!cand[k].has(y))Q5;Qc ok=Qr;Q3(Q0 j=0;j<q;j++)if(x[j]<need0[y][j])ok=Q4;
if(!ok)Q5;U key=Qg.key+weight[i];Q0 h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
Qa(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=Qg.paid+ll(mass+before[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.size()>=200000){Q1 Q4;}
index[h]=row.size();row.Qk({1LL<<60,key,0,0});}Q0 id=index[h];auto&u=row[id];if(u.last<0||u.paid<=fee)Q5;
u={fee,key,y,g};Q0 z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
Q3(Q0 z=1;z<q;z++)Q3(Q0 j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.size()>=450000)Q1 Q4;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.end());}}Q1 Q4;}
ll states,arcs;Q0 parts,done;Qc leaf(Qb Qe<Q0>& p,Q2 end){Q0 m=p.size();if(m<=1)Q1 Qr;
Q0 rank[N],before[N],after[N],lo[N],hi[N];Mask all;Q3(Q0 i=1;i<=n;++i)rank[Qo.a[i]]=i;
Q3(Q0 i:p)all.set(Qo.a[i]);U hash=0,random=37499816439ULL;Q3(Q0 j=0;j<m;++j){
Q0 x=Qo.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
Q3(Q0 y:V[x].pre)if(all.has(y))need[x].set(y);Qp l=max(l,rank[y]+1);
Q3(Q0 y:V[x].suc)if(!all.has(y))r=Qf(r,rank[y]-1);
lo[x]=l;hi[x]=r;Q3(Q0 t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}Q0 o=0,w=0;
Q3(Q0 i=1;i<=n;++i)if(!all.has(Qo.a[i]))w+=V[Qo.a[i]].p;Q3(Q0 i=1,t=0;i<=n;++i){Q0 x=Qo.a[i];
if(all.has(x)){before[t]=o;after[t++]=w;}Qp o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,before,after,end,q))goto publish;{
Mask dom[N]={};Q3(Q0 z:p){Q0 y=Qo.a[z];Q3(Q0 h:p){Q0 x=Qo.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])Q5;Qc ok=Qr;
Q3(Q0 a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=Q4;Qi;}if(!ok)Q5;
Q0 a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)Q5;
Q3(Q0 t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){Q0 bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=Qf(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=end)Q1 Q4;}
struct State{Mask rest;U h;Q0 head;ll val;};Qe<State> a,b;Qe<unsigned> trace;
static Q0 tab[1<<17];Q0 start[N];a.assign(1,State{all,hash,0,0});trace.clear();Q3(Q0 t=0;t<m;++t){
start[t]=trace.size();if(start[t]>12000000)Q1 Q4;memset(tab,0,sizeof tab);b.clear();
Q3(Q0 j=0;j<(Q0)a.size();++j){if(!(++states&63)&&cpu()>=end)Q1 Q4;auto& u=a[j];Mask ready;
Q3(Q0 z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];Qa(f){Q0 y=z*64+__builtin_ctzll(f);f&=f-1;
if(!u.rest.intersects(need[y]))ready.set(y);}}Q3(Q0 z=0;z<8;++z){U f=ready.a[z];Qa(f){
Q0 y=z*64+__builtin_ctzll(f);f&=f-1;if(ready.intersects(dom[y]))Q5;++arcs;
ll Qm=u.val+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.h^token[y];
Q0 id=h&131071;Qa(tab[id]){auto& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))Qi;
id=(id+1)&131071;}if(!tab[id]){if(b.size()==65536)Q1 Q4;b.Qk({rest,h,u.head+V[y].o,1LL<<61});
tab[id]=b.size();trace.Qk(0);}Q0 k=tab[id]-1;if(Qm<b[k].val)b[k].val=Qm,trace[start[t]+k]=(j<<9)|y;}}}
if(b.empty())Q1 Q4;a.swap(b);}q=Qo;
Q3(Q0 i=m-1,k=0;i>=0;--i){unsigned h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();Q0 seen[N]={};Q3(Q0 i=1;i<=n;++i){Q0 x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)Q1 Q4;
Q3(Q0 y:V[x].pre)if(!seen[y])Q1 Q4;seen[x]=1;}if(q.c<Qo.c){Qg=q;retain();}Q1 Qr;}
Qh run(Q2 end){Qe<Qe<Q0>> pending(1);Q3(Q0 i=1;i<=n;++i)pending[0].Qk(i);
Qa(!pending.empty()&&cpu()<end){auto p=move(pending.back());pending.pop_back();Q0 m=p.size(),a=0,b=0,best=0;
Q3(Q0 i=0;i<m;++i){Q0 lo=n,hi=0;Q3(Q0 j=i;j<m;++j){auto& v=V[Qo.a[p[j]]];lo=Qf(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])Qi;if(j+1<m&&hi>=p[j+1])Q5;Q0 d=Qf(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.Qk(move(p));}Qp{
++parts;Q3(Q0 j=0;j<m;++j)cand[j]={};done+=leaf(p,end);}}}}Q7 Trim {Q0 dropped=0;Qc extra(Q0 x,Q0 y){
Q1 V[x].r<V[y].l||(desc[x]&anc[y]).any();}Qh run(){Q3(Q0 x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](Q0 y){Q1 extra(x,y);});erase_if(V[x].pre,[&](Q0 y){Q1 extra(y,x);});}}}

// Exact gradient core and one exceptional task. Dependencies supplied by AL262/A299.
Q7 Sweep {
using I=long long;
Qb I BAD=1LL<<58,INF=1LL<<61;
Q0 id[N],all[N],num,m,slot[N],at[N],way[N],pa[N];
I h[N],u[N],v[N],L[N],R[N],a[N][N];
bitset<N> pre[N];
Qc edge(Q0 x,Q0 y){Q1 !pre[x][y]&&!pre[y][x];}
I det(Q0 x,Q0 y){Q1 I(V[x].o)*V[y].p-I(V[y].o)*V[x].p;}
Qe<Q0> cycle(Q0 x,Q0 y){
    Qe<Q0> left,right;
    Q3(;x;x=pa[x])left.Qk(x);
    Q3(;y;y=pa[y])right.Qk(y);
    Q0 t=0;
    Qa(left.size()&&right.size()&&left.back()==right.back()){
        t=left.back();left.pop_back();right.pop_back();
    }
    left.Qk(t);
    Qa(right.size()){left.Qk(right.back());right.pop_back();}
    Qa(left.size()>4){
        Qc done=Q4;
        Q3(Q0 i=0;i<Q0(left.size())&&!done;i++)Q3(Q0 j=i+2;j<Q0(left.size());j++){
            if(!i&&j+1==Q0(left.size()))Q5;
            Q0 r=left[i],s=left[j];if(!edge(r,s))Q5;
            if(h[r]-h[s]==det(r,s))left.erase(left.begin()+i+1,left.begin()+j);
            Qp left=Qe<Q0>(left.begin()+i,left.begin()+j+1);
            done=Qr;Qi;
        }
        if(!done)Qi;
    }
    Q1 left;
}
Qc field(Q0 omit,Qe<Q0>& witness){
    m=0;
    Q3(Q0 i=1;i<=num;i++)if(all[i]!=omit)h[id[++m]=all[i]]=INF;
    Q0 q[N];
    Q3(Q0 i=1;i<=m;i++)if(h[id[i]]==INF){
        Q0 b=0,t=0,root=id[i];q[t++]=root;h[root]=pa[root]=0;
        Qa(b<t){
            Q0 x=q[b++];
            Q3(Q0 j=1;j<=m;j++){
                Q0 y=id[j];if(!edge(x,y))Q5;
                I hj=h[x]-det(x,y);
                if(h[y]==INF)h[y]=hj,pa[y]=x,q[t++]=y;
                Qp if(h[y]!=hj){
                    if(!omit)witness=cycle(x,y);
                    Q1 Q4;
                }
            }
        }
    }
    Q1 Qr;
}
Qh prepare(){
    num=0;I o=0,p=0;
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=Qo.a[i];
        if(V[x].l==V[x].r)p+=V[x].p;
    }
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=Qo.a[i];pre[x]=anc[x];
        Q3(Q0 j=i-1;j>=1;j--){
            Q0 y=Qo.a[j];
            if(pre[x][y]||V[y].r<=V[x].l){pre[x][y]=1;pre[x]|=pre[y];}
        }
        if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;Q5;}
        all[++num]=x;slot[num]=i;L[num]=o;R[num]=p;
    }
}
Qh column(Q0 j,Q0 t,Q0 z){
    Qc after=j>=t;
    Q0 k=j+Q0(after);
    I l=L[k]+(after?V[z].o:0),r=R[k]+(after?0:V[z].p);
    Q3(Q0 i=1;i<=m;i++){
        Q0 x=id[i];
        a[i][j]=(slot[k]<V[x].l||V[x].r<slot[k]||(after?pre[z][x]:pre[x][z]))?
            BAD:(m-j)*h[x]+l*V[x].p+r*V[x].o;
    }
}
Qh augment(Q0 i){
    I d[N];fill_n(d,m+1,INF);Qc seen[N]={};
    at[0]=i;Q0 j=0;
    do{
        Q0 x=at[j],Ql=0;I delta=INF;seen[j]=Qr;
        Q3(Q0 y=1;y<=m;y++)if(!seen[y]){
            I val=a[x][y]-u[x]-v[y];
            if(val<d[y])d[y]=val,way[y]=j;
            if(d[y]<delta||(d[y]==delta&&!at[y]))delta=d[y],Ql=y;
        }
        u[i]+=delta;
        Q3(Q0 y=1;y<=m;y++){
            if(seen[y])u[at[y]]+=delta,v[y]-=delta;
            Qp d[y]-=delta;
        }
        j=Ql;
    }Qa(at[j]);
    do{Q0 x=way[j];at[j]=at[x];j=x;}Qa(j);
}
Qc emit(Q0 z,Q0 t,Q2 end){
    Plan trial=Qo;
    Q0 pos[N]={},ix0[N]={},index[N]={};
    if(z)trial.a[slot[t]]=z;
    Q3(Q0 j=1;j<=m;j++){
        if(a[at[j]][j]==BAD)Q1 Q4;
        Q0 x=id[at[j]];
        trial.a[slot[j+(j>=t)]]=x;ix0[x]=j;index[x]=at[j];
    }
    Q3(Q0 i=1;i<=n;i++)pos[trial.a[i]]=i;
    Q0 cnt=0;
    Q3(;;){
        Qc changed=Q4;
        Q3(Q0 i=1;i<=m;i++){
            Q0 x=id[i];
            Q3(Q0 y:V[x].suc)if(pos[x]>pos[y]){
                Q0 k=index[y],b=ix0[y],c=ix0[x];
                if(!k||a[i][b]+a[k][c]!=a[i][c]+a[k][b])Q1 Q4;
                swap(trial.a[pos[x]],trial.a[pos[y]]);swap(pos[x],pos[y]);swap(at[b],at[c]);swap(ix0[x],ix0[y]);changed=Qr;
            }
        }
        if(!changed)Qi;
        if(!(++cnt&7)&&cpu()>=end)Q1 Q4;
    }
    Q3(Q0 i=1;i<=n;i++){
        Q0 x=trial.a[i];
        if(pos[x]!=i||i<V[x].l||i>V[x].r)Q1 Q4;
        Q3(Q0 y:V[x].pre)if(pos[y]>=i)Q1 Q4;
    }
    trial.assess();Qg=trial;retain();Q1 Qr;
}
Qh run(Q2 end){
    prepare();if(!num)Q1;
    Qe<Q0> witness;Q0 z=0;
    if(!field(0,witness)){
        Q3(Q0 x:witness)if(field(x,witness)){z=x;Qi;}
        if(!z)Q1;
    }
    Q0 l=num+1,r=l;
    if(z){
        l=Q0(lower_bound(slot+1,slot+num+1,V[z].l)-slot);
        r=Q0(upper_bound(slot+1,slot+num+1,V[z].r)-slot)-1;
    }
    fill_n(u,m+1,0);fill_n(v,m+1,0);fill_n(at,m+1,0);
    Q3(Q0 j=1;j<=m;j++)column(j,l,z);
    Q3(Q0 i=1;i<=m;i++){augment(i);if(cpu()>end)Q1;}
    Q3(Q0 t=l;t<=r;t++){
        if(cpu()>end)Q1;
        if(t!=l){
            Q0 j=t-1,free=at[j];
            at[j]=0;column(j,t,z);v[j]=INF;
            Q3(Q0 i=1;i<=m;i++)v[j]=Qf(v[j],a[i][j]-u[i]);
            augment(free);
        }
        Qc ok=emit(z,t,end);

        if(ok&&Qq)Q1;

    }
}
}

Q0 main(){read();Qo.c=1LL<<62;construct(0.);if(n>1){Q3(Q0 i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
Q3(Q0 i=0;i<8&&(!Qq||i<2);++i)construct(uni()*.25);if(!Qq){Density::compute();construct(0.,Qr);
if(!Qq)Sweep::run(LIMIT*.32);if(!Qq){Qg=Qo;tiled(LIMIT*.8);}if(!Qq)Frame::rescue(LIMIT*.81);if(!Qq)Peel::run(LIMIT*.26);
if(!Qq)Fray::find(LIMIT*.68);}Qg=Qo;reset();if(!Qq)anneal(cpu(),LIMIT,Qr);
if(Qq&&cpu()+.002<LIMIT){Trim::run();Qg=best;reset();lists(Q+n*85000.);Q2 fr=.09;
initSpan();Q2 now=cpu();anneal(now,now+(LIMIT-now)*fr,Q4);chained(LIMIT);}}auto& res=Qq?best:Qo;
Q3(Q0 i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
