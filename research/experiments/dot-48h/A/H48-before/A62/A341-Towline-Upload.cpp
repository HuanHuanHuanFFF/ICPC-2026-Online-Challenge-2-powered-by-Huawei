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
#pragma push_macro("F")
#undef F
#define F int
#pragma push_macro("G")
#undef G
#define G for
#pragma push_macro("I")
#undef I
#define I return
#pragma push_macro("J")
#undef J
#define J double
#pragma push_macro("X")
#undef X
#define X false
#pragma push_macro("Z")
#undef Z
#define Z continue
#pragma push_macro("Y")
#undef Y
#define Y const
#pragma push_macro("R")
#undef R
#define R bool
#pragma push_macro("qX")
#undef qX
#define qX namespace
#pragma push_macro("qY")
#undef qY
#define qY inline
#pragma push_macro("qZ")
#undef qZ
#define qZ while
#pragma push_macro("qJ")
#undef qJ
#define qJ void
#pragma push_macro("wX")
#undef wX
#define wX edgeScale
#pragma push_macro("wY")
#undef wY
#define wY Ledger
#pragma push_macro("wJ")
#undef wJ
#define wJ break
#pragma push_macro("wT")
#undef wT
#define wT bestVal
#pragma push_macro("wH")
#undef wH
#define wH vector
#pragma push_macro("wQ")
#undef wQ
#define wQ __builtin_ctzll
#pragma push_macro("wF")
#undef wF
#define wF Donor489
#pragma push_macro("wK")
#undef wK
#define wK choices
#pragma push_macro("wA")
#undef wA
#define wA value
#pragma push_macro("wB")
#undef wB
#define wB pivot
#line 16
using qX std;using ll=long long;constexpr F N=508;J LIMIT=4.52;
qY J cpu(){I clock()*(1./CLOCKS_PER_SEC);}qX Input {char buf[1<<16];F x=0,y=0;
qY F next(){if(x>=y){x=0;y=(F)fread(buf,1,sizeof buf,stdin);if(!y)I 0;}I buf[x++];}
ll read(R f=X){F c=next();qZ(c<=32&&c)c=next();ll a=0;qZ(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){F k=1000;a*=k;if(c=='.'){c=next();qZ(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}I a;}}
uint64_t seed=14536031621304249141ULL;qY uint32_t rng(){seed^=seed<<7;seed^=seed>>9;I (uint32_t)seed;}
qY F pick(F n){I F((uint64_t(rng())*n)>>32);}qY J uni(){I (rng()+.5)*0x1p-32;}
struct Edge{F g,e;};qY Edge operator+(Edge a, Edge b){I {a.g+b.g,a.e+b.e};}
qY Edge operator-(Edge a, Edge b){I {a.g-b.g,a.e-b.e};}struct Node{F l,r,o,p;wH<F> pre,suc;};
F n,m;ll B,Cbase;J invB;Node V[N];F Q; Edge E[N][N];F top[N],nt;bitset<N> anc[N],desc[N];F dl[N];
struct Plan {F a[N]={};ll c=0; F g=0,e=0;qJ assess(){c=Cbase;g=Q;e=0;ll o=0;G(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
J wA()Y{I (g==0&&n>1?-60.:log((J)max(g,1)))-c*invB-.000002*e;}} cur,best,cheap;
J wT=-1e60;R feasible=X;qJ read(){using Input::read;n=read();ll L=read(); B=read();invB=1./B;
G(F i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
G(F i=1;i<=n;++i)G(F j=1;j<=n;++j)E[i][j].g=read(1);
G(F i=1;i<=n;++i)G(F j=1;j<=n;++j)E[i][j].e=read(1);m=read();
G(F i=1;i<=m;++i){F u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}F cnt[N];
G(F i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(F)V[i].pre.size()))top[nt++]=i;}G(F i=0;i<n;++i){
F x=top[i];V[x].l=max(V[x].l,1+(F)anc[x].count());
G(F y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
G(F i=n-1;i>=0;--i){F x=top[i];V[x].r=min(V[x].r,n-(F)desc[x].count());
G(F y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}qJ retain(){
if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){J v=cur.wA();if(v>wT){feasible=true;best=cur;wT=v;}}}
qX Density {struct Arc{F u,rev;ll flow;};struct Cut{wH<Arc> adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static constexpr F S=0,T=N;qJ add(F x,F y,ll cap){
adj[x].push_back({y,F(adj[y].size()),cap});adj[y].push_back({x,F(adj[x].size())-1,0});}R bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;F h=0,t=1;qZ(h<t){F x=q[h++];
G(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}I lev[T];}ll push(F x,ll cap){
if(x==T)I cap;G(F& k=pos[x];k<(F)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;I z;}}}lev[x]=0;I 0;}qJ run(){
qZ(bfs()){memset(pos,0,sizeof pos);qZ(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;J pr[N];
qJ split(Y wH<F>& s){ll O=0,P=0;++version;
G(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();G(F x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);G(F y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();wH<F> a,b;G(F x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);I;}}J f=5.*P/(O+5.*P);G(F x:s)pr[x]=f;}
qJ compute(){wH<F> all(n);iota(all.begin(),all.end(),1);split(all);}}R tile(F l,F r,J end){
F k=r-l+1;if(k<2||k>20)I X;F id[N]={},pr[21]={},ok[21]={};F a[21];
G(F i=0;i<k;++i){F x=cur.a[l+i];a[i]=x;id[x]=1<<i;}G(F i=0;i<k;++i){
F x=a[i];G(F y:V[x].pre)pr[i]|=id[y];G(F j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
Y F L=1<<k;constexpr ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;G(F s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)I X;
F v=ok[__builtin_popcount(s)]&~s;qZ(v){F j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)Z;
F t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)I X;F z=L-1;G(F i=r;i>=l;--i){F j=from[z];z^=1<<j;cur.a[i]=a[j];}I true;}
qJ tiled(J end){F rmax=0,l=1;G(F i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[cur.a[i]].r);
if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}qX Block {using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;F next[N],prev[N],high=0,cursor=0,rank=0;qJ open(){next[0]=1;G(F t=1;t<=n;++t){
next[t]=t+1;prev[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}qJ put(F x){
F q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;I;}
q=wQ(mask);bits=free[q];}F j=q*64+wQ(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}
F start(F d){if(d<=0)I 1;qZ(rank<d)++rank,cursor=next[cursor];qZ(rank>d)--rank,cursor=prev[cursor];
I cursor+1;}};Bits support(Y F* jobs,F k){if(k<1||k>n)I {};F l=1,r=n+1-k;Bits pin,pre,post;
G(F i=0;i<k;++i){F x=jobs[i];if(pin[x]||pre[x])I {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)I {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())I {};F head[N]{},link[N]{};
G(F i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);F d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)I {};Lot p;p.open();F m=0,delta[N]{};G(F b=1;b<=n;++b){
G(F j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;if(!m||p.high<h)Z;
F lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
G(F t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}I ans;}}qX Frame {constexpr F K=20;
using U=unsigned;F left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;F width;R tighten(J end){G(F i=1;i<=n;++i){if(!(i&31)&&cpu()>end)I X;
auto support=Block::support(&i,1);if(support.none())I X;F a=1,b=n;qZ(!support[a])++a;
qZ(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);G(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}I true;}ll tab[K][2][1024];
qY ll at(F s,F c,F j){I regret[order[s][c]][order[s][j]];}R solve(J end){width=0;
F id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);G(F t=1;t<=n;++t){
G(F x=1;x<=n;++x)if(V[x].l==t){F h=__builtin_ctz(~U(used));if(h==K){width=K+1;I X;}
width=max(width,h+1);id[x]=h;used|=1<<h;G(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)I X;ll lower=Cbase;G(F i=1;i<=n;++i)G(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)I X;
Y F size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;F frequency[K+1]={},total=0,done=0;
wH<F> key(size);G(F j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;G(F t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)I X;
constexpr ll inf=1LL<<61;wH<unsigned char> history(total);
wH<ll> cost[]={wH<ll>(size,inf),wH<ll>(size,inf)};wH<F> live[2];
cost[0][0]=lower;live[0].push_back(0);G(F t=1;t<=n;++t){if(cpu()>end)I X;
F a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];G(F h=0;h<width;++h)if(slot[t]>>h&1){F x=order[t][h],q=0;
G(F y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;G(F j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;G(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
G(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}G(F s:live[a]){
if(!(++states&8191)&&cpu()>end)I X;ll wA=cost[a][s];cost[a][s]=inf;
F wK=slot[t]&~s,must=wK&drop[t];if(must){if(must&(must-1))Z;wK=must;}qZ(wK){
F h=__builtin_ctz(wK);wK&=wK-1;if(pred[t][h]&~s)Z;F next=(s|(1<<h))&~drop[t];++arcs;
ll v=wA+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;Z;}if(v>=cost[b][next])Z;
if(cost[b][next]==inf)live[b].push_back(next);cost[b][next]=v;history[base[t]+key[next]]=h;}}
if(live[b].empty())I X;}Plan q=cur;F s=0;G(F i=n;i;--i){F h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)I X;F rank[N]={};
G(F i=1;i<=n;++i){F x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)I X;
G(F y:V[x].pre)if(!rank[y])I X;rank[x]=i;}cur=q;retain();I true;}qJ rescue(J end){
if(!tighten(end))I;cur=cheap;tiled(end);if(!feasible)solve(end);}}J priority[N];
qJ construct(J noise,R iso=X){F cnt[N],rem[N]={};J pri[N];ll O[N],P[N];G(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](F i,F j){I O[i]*P[j]<O[j]*P[i];});
G(F y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
G(F t=1;t<=n;++t){F limit=t,q=0;qZ(limit<n&&(q+=rem[limit])<limit-t+1)++limit;J key=-1.e80;F x=0;
G(F j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];G(F y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];F sl[N],sr[N];Edge lost[N];F tmp[N];qY F le(F x){
F v=leftEnd[x];if(v)I v;v=V[x].l;G(F y:V[x].pre)v=max(v,ix[y]+1);I leftEnd[x]=v;}qY F ri(F x){
F v=rightEnd[x];if(v)I v;v=V[x].r;G(F y:V[x].suc)v=min(v,ix[y]-1);I rightEnd[x]=v;}
qY qJ rebuild(F l,F r,R reset=X){F* a=cur.a;G(F i=l;i<=r;++i){
F x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){G(F u:h.pre)rightEnd[u]=0;G(F u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}qJ reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}
qY R shift(F b,F c,F d){if(!d)I true;F* z=d>0?sr:sl;F h=abs(d);
G(F j=b+1;j<=c;++j)if(z[j]<h)I X;I true;}qY R fwd(F a,F b,F d){
if(b==a+1)I ri(cur.a[b])>=d;G(F i=b;i>a;--i){if(sr[i]<d-b)I X;
G(F j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)I X;}I true;}qY R rev(F a,F c,F d){
if(c+1==d)I le(cur.a[d])<=a+1;G(F i=c+1;i<=d;++i){if(sl[i]<c-a)I X;
G(F j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)I X;}I true;}struct Move {F a,b,c,d;ll dc;Edge dx;
qY R ok() Y {if(b==c){if(b-a<=d-c)I fwd(a,b,d)&&shift(c,d,a-b);I rev(a,c,d)&&shift(a,b,d-c);}
I fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}qY qJ eval(){F* p=cur.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qY qJ apply(){F* p=cur.a;F x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
G(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){
F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;G(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};J wX=1;F topK[N],nbr[N][N];qJ lists(J price){J s=0,s2=0;F count=0;
G(F i=1;i<=n;++i){auto h=[&](F j){I E[i][j].g-price*.000002*E[i][j].e;};F t=0;
G(F j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) Z;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++count;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){I h(x)>h(y);});topK[i]=t;}
if(count)wX=max(50.,sqrt(max(0.,s2/count-(s/count)*(s/count))));}qY F span(F h){F t=rng()&7;
if(t<2)I h;if(t<5)I min(h,12);if(t==5)I min(h,4);I 1+pick(h);}
qY F length(){I 1+__builtin_ctz((rng()&0x3fff)|0x4000);}qY R suggest(Move& u,F kind){
F i=1+pick(n),x=cur.a[i];if(kind<4){R dir=rng()&1;F h=dir?ri(x)-i:i-le(x);if(h<1)I X;
F j=1+pick(::span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)I X;F j=i+1+pick(::span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
F l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)I X;u.b=u.a+l;u.c=u.d-r;}}else{
F k=topK[x];if(!k)I X;F v=nbr[x][pick(min(k,8+pick(48)))];F j=ix[v];if(i+1==j)I X;
F t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}I true;}ll tries=0,legal=0,applied=0;
J logt[65536];qJ anneal(J start,J stop,R cost){if(!(stop>start))I;
J initial=cost?2.5e8:wX*.65;J terminal=cost?4e4:wX*.038;G(F batch=0;;++batch){
J f=(cpu()-start)/(stop-start);if(!(f<1.))wJ;J T=initial*pow(terminal/initial,f);G(F k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())Z;++legal;v.eval();if(!cost&&cur.c+v.dc>B)Z;
J diff=cost?-J(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])Z;v.apply();++applied;retain();if(cost&&feasible)I;}}}
alignas(64) F W[N][N],oldW[N];J price;qX Mast {F lo[N],hi[N],k0[N],delta[N][N];ll y0[N][N];qJ load(){
G(F x=1;x<=n;x++){F a=0,b=0;ll z=0;G(F i=1;i<=n;i++)if(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}else if(!desc[x][i]&&V[x].r>V[i].l){delta[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(delta[x],delta[x]+b);y0[x][a]=z;
G(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+delta[x][t];}}ll cone(F x,F y){
F a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)I 1LL<<55;qZ(a<b){F t=(a+b)/2;
if(delta[x][t-k0[x]]+delta[y][t+1-k0[y]]<0)a=t+1;else b=t;}
F d=desc[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);I max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];qJ initW(){price=max(cur.g,1);F u[N]={},v[N]={};static R good[N][N];
G(F x=1;x<=n;++x)G(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
G(F x=0;x<=n;++x)G(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Mast::load();
G(F x=1;x<=n;x++)G(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(min(wX*.47,Mast::cone(x,y)*(price*invB*.22)));W[x][y]-=wk[x][y];}G(F it=0;it<3;++it){
G(F x=1;x<=n;++x){F a[N],t=0;G(F y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}G(F y=1;y<=n;++y){F a[N],t=0;
G(F x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;G(F x=0;x<=n;++x)G(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];qY J jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
I noise[j];}long long chains,steps,imps,scanned;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
qJ initSpan(){G(F h=0;h<=10;++h)G(F x=1;x<=n;++x) spanCap[h][x]=h==10?n:min(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,arcHistory=0,arcExact=5;J arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm {F floor[N],next[N],mid[N],ok[N];} armF,armR;qX Pend {F mode=7,span=99,capacity=3;
J weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{
F count=0,x[3],y[3];F pos(F j=0)Y{I j>=count?-1:ix[x[j]];}
F debt(F j=0)Y{I j>=count?0:max(0,-W[x[j]][y[j]]);}J rebate()Y{
auto v=[&](F i){I clamp(debt(i)-minimum*wX,0.,ceiling*wX);};I weight*v(0);}
R apply(Y Move& q,F& p){F* a=cur.a;F r[7],m=0,prev=-1;auto key=[&](F j){I oldW[a[j]];};
G(F i=0;i<count;++i){F z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else ++cut;}
R changed=prev>=0&&key(prev)+margin*wX<min(0,key(p));if(changed){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;count=0;G(F i=0;i<m;++i){
F z=r[i],v=key(z);if(z==p||v>= -minimum*wX)Z;F j=count;if(j==capacity&&oldW[x[j-1]]<=v)Z;
if(j==capacity)--j;else ++count;qZ(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}I changed;}};}qX wY {constexpr F S=1<<23;F now,quota[2]={51,51},balance[2];
J toll[2]={.30,.08};qY F code(F x){I (S/2-x)>>23;}qY F age(F i){I i!=now;}
qY F lift(F& a,F& b,F& c,F& d,F m){F r=code(m),slot=age(r);if(!balance[slot])I -1;
if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;I slot;}struct Entry{F *where,before;};
struct Book{Entry a[512];F used=0;qJ mark(F& x,F d){a[used++]={&x,x};x+=d;}qJ undo(F b=0){
qZ(used>b){auto [p,v]=a[--used];*p=v;}}qJ post(F& x){if(x< -S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {F f[3],g[3],owed;J extra=0.,discount=0.,low,cap;R active;
qJ prepare(Y Pend::Hold& wait,R two,F k=0){
owed=wait.count;G(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*wX;cap=Pend::ceiling*wX;
extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
qY J add(F a,F b,F c,F d,F x,F y,F z,F t=0){F prev[2]={},s=0;G(F i=0;i<owed&&s<2;++i){
F h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}F j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
F one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);F p=max({two,min(prev[0],one),prev[1]});
I beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}F wB; J beta,temp,coeff;
J highest,second;Move move,backup;F next,alternate;qY qJ offer(J h,F a,F b,F c,F d,F nx){
if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<R reverse>qY qJ tryIt(F a,F b,F d){++scanned;F* p=cur.a;
F x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];F weak=min(x,min(y,z)),paid=-1;if(weak< -wY::S/2){
F zero=0;paid=wY::lift(x,y,z,zero,weak);weak=min(x,min(y,z));if(paid<0||weak< -wY::S/2)I;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(cur.c+dc>B)I;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=wY::toll[paid]*wX;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<R reverse>qY qJ doSwap(F i,F j){
++scanned;F* p=cur.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -wY::S/2){paid=wY::lift(x,y,z,t,weak);
weak=min(min(x,y),min(z,t));if(paid<0||weak< -wY::S/2)I;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)I;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=wY::toll[paid]*wX;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<F side>qY F flank(Arm& f,Y F *limit,F tau){
Y F x=side>0?wB:n-wB,last=n-x;F *p=cur.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
G(F t=1;t<=last;++t){F i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=wB;
F tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);F z=left;G(F y:(side>0?V[p[j]].pre:V[p[j]].suc)){
F s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}F top=0,take=last+1,next=last+1,count=0;F follow[N];G(F t=last;t>=1;--t){
f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;G(F t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;qZ(top&&block[stack[top-1]]>=t)--top;
F end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);count+=end-t;if(f.ok[t]){
if(side>0)G(F u=t+1;u<=end;++u)tryIt<X>(wB,wB+t,wB+u);
else G(F u=t+1;u<=end;++u)tryIt<true>(wB-u,wB-t,wB);}else{
if(side>0)G(F u=follow[t];u<=end;u=follow[u])tryIt<X>(wB,wB+t,wB+u);
else G(F u=follow[t];u<=end;u=follow[u])tryIt<true>(wB-u,wB-t,wB);}}I count;}
qY qJ filtered(Y F* limit){F tau=F(-wX*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=scanned;F count=flank<1>(armF,limit,tau); count+=flank<-1>(armR,limit,tau);F cap=n-wB;
G(F t=1;t<=wB;++t){cap=min(cap,armR.mid[t]);qZ(cap&&armF.floor[cap]<t)--cap;if(!cap)wJ;
F end=min(limit[t],cap);count+=end;if(armR.ok[t]){G(F u=1;u<=end;++u)tryIt<X>(wB-t,wB,wB+u);}
else G(F u=armF.next[0];u<=end;u=armF.next[u])tryIt<X>(wB-t,wB,wB+u);}
arcHistory=(arcHistory*15+count)/16;arcPairs+=scanned-before;arcWould+=count;}qJ scan(){second=highest=-1e100;
Y F* limit=spanCap[pick(1000)<full?10:pick(10)];Y F x=wB;F* p=cur.a;if(pick(100)<swapprob){
G(F i=max(1,x);i<=min(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);G(F j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)Z;doSwap<true>(j,i);}if(j>i+1){if(le(p[j])>i)Z;doSwap<X>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);I;}ll from=scanned;F cap=n;
G(F b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)wJ;F end=min(b+min(cap,limit[b-x]),n);
if(le(p[b+1])>x+1)Z;tryIt<X>(x,b,b+1);G(F d=b+2;d<=end;++d){if(sl[d]<b-x)wJ;R bad=X;
G(F j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;wJ;}if(bad)wJ;tryIt<X>(x,b,d);}}cap=n;
G(F b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)wJ;F beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)Z;
tryIt<true>(b-1,b,x);G(F a=b-2;a>=beg;--a){if(sr[a+1]<x-b)wJ;R bad=X;
G(F j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;wJ;}if(bad)wJ;tryIt<true>(a,b,x);}}cap=n;
G(F a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);G(F j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)wJ;
F end=min(n,x+min(cap,limit[x-a]));G(F d=x+1;d<=end;++d){if(sl[d]<x-a)wJ;tryIt<X>(a,x,d);}}
arcHistory=(15*arcHistory+F(scanned-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>R cross(Repair& f,Y Move* rescue=nullptr){Y F x=D>0?f.wB:n-f.wB;F *p=cur.a;
auto slot=[](F i){I D>0?i:n+1-i;};auto node=[&](F i){I p[slot(i)];};
auto price=[&](F i,F j){I D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
auto rm=[](F i){I D>0?sr[i]:sl[n+1-i];};auto lm=[](F i){I D>0?sl[i]:sr[n+1-i];};
struct Chord {F a,c,v,w;J key;};Chord list[10];F count=0;auto top=[&](F a,F c){if(!rm(a+1))I;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)I;F v=price(a,c),w=price(c,a);if(rescue){F weak=min(v,w);
if(weak>= -wY::S/2||wY::code(weak)!=wY::now||!wY::balance[0])I;
weak==v?v+=wY::now*wY::S:w+=wY::now*wY::S;if(min(v,w)< -wY::S/2)I;
list[count++]={a,c,v,w,0.};I;}if(min(v,w)< -wY::S/2)I;
J key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(count==topChord&&key<=list[count-1].key)I;F idx=count<topChord?count++:count-1;
qZ(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
F h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};G(F j=0;j<3;++j)G(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
G(F c=x+2;c<n;++c)top(x,c);G(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];R won=X;G(F u=0;u<count;++u){
++chordReps;auto [a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;G(F d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)wJ;R bad=X;if(d>c+1)G(F y:(D>0?V[node(d)].pre:V[node(d)].suc)){
F t=slot(ix[y]);if(t>a&&t<=c){bad=true;wJ;}}if(bad)wJ;hi=d;}if(hi==c)Z;ml[c]=mr[c]=n;
G(F i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
G(F b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)wJ;
G(F y:(D>0?V[node(b)].suc:V[node(b)].pre)){F t=slot(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)Z;
F end=min({hi,b+lim,b+len+mr[b]});G(F d=max(c+1,b+len-ml[b]);d<=end;++d){if(b==a+1&&d==c+1)Z;
++chordPairs;rpairs+=rescue!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(cur.c+dc>B)Z;F m=price(b,d),t=price(d,b);
F weak=min(min(v,w),min(m,t));if(weak< -wY::S/2)Z;
J z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=wY::toll[0]*wX;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
F where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;I won;}
qX Learn {J out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{F x,y,w;J wA;};
Note notes[128];F count=0,every=2100,last=0;F prior[N][N],blend=1;J rho=.039,seen=.1,debt=.25,ridge=.03;
qJ init(){G(F i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}qJ sample(F k,J wA){
F x=cur.a[k],y=cur.a[k+1];notes[count++]={x,y,prior[x][y],wA};}qJ finish(R truncated){
J future=notes[count-1].wA;G(F i=count-1;i>=0;--i){auto [x,y,w,wA]=notes[i];if(i+1<count||!truncated){
J gap=(future-wA)*price;J estimate=(-w+out[x]+in[y]);if(estimate>seen*wX){
J e=clamp(gap-estimate,-wX,wX);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*wX,debt*wX);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*wX,debt*wX);}}future=max(future,wA);}count=0;}
qJ sync(){if(steps-last<every)I;++refreshed;last=steps;
F x[N],y[N];G(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
G(F i=0;i<=n;++i)G(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F* p=cur.a;G(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}qX Flux {
constexpr F CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
qJ set(F i){a[i>>6]|=U(1)<<(i&63);}qJ del(F i){a[i>>6]&=~(U(1)<<(i&63));}
R has(F i)Y{I (a[i>>6]>>(i&63))&1;}R intersects(Y Mask& b)Y{
U v=0;G(F j=0;j<8;++j)v|=a[j]&b.a[j];I v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;F d,head,alt;
R anchor;};struct Label{ll dc;J val;float rank;F prev,group,k,next;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];F links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
J w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;R rev;
F rounds=7,sequence=0;J mobility=0,freedom=89;J used=0.,late=.862;
F beam=640,radius=120,limit=12,preserve=1;qY F rk(F x){I rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;J tangent,gain;Plan parent;
F atB[N],rankB[N],preB[N],sucB[N];R weighted=X;J share=.285,shift=0.,bval[N];qJ alternate(){shift=0.;
G(F t=1;t<=n;++t){F x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;G(F i=0;i<=n;++i){J v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
qY J credit(F k,Y Mask& r){F x=sucB[k];J a=k==n||r.has(k+1)?arc[k]:mean;
J b=!x||r.has(x)?bval[k]:mean;I a+share*(b-a);}qY F diffB(Y Group& z,F t,F k){
I z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}qJ prepare(){F* p=cur.a;
Group& root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
J q=.000002*max(cur.g,1);coef=max(cur.g,1)*invB;mean=0.;U x=1399123439;G(F i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;G(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=wX*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*wX;alternate();G(F i=1;i<=n;++i){F u=p[rk(i)];Y Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);Y auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);G(F v:pred){
F j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);G(F t=2;t<=n;++t)G(F q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;G(F j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
G(F j=0;j<=n/8;++j)G(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}qY U before(Y Group& g,F k){F i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
I g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qX Fare {
J share=.41,cap=1.25;float future[N][N];qJ init(){G(F i=1;i<=n;++i){
F x=cur.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;G(F t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);best=max(best,0LL);}else best=0;
future[t][i]=float(share*min(cap*wX,coef*best));}}}qY J subtotal(Y Group& g,F t,F first){
if(first>t)I 0.;J q=0.;G(F i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
qZ(bits){q+=future[t][64*i+wQ(bits)];bits&=bits-1;}}I q;}}qY float trim(){
if(items<=beam)I -1e30f;
nth_element(pool,pool+beam,pool+items,[](Y Label& a,Y Label& b){I a.rank>b.rank;});items=beam;
I pool[beam].rank;}R optimize(J end){J old=wT;prepare();Fare::init();Group* active=GA,*next=GB;
G(F t=1;t<=n;++t){if(cpu()>=end)I X;items=0;float worst=-1e30f;G(F g=0;g<groups;++g){
if(!(g&255)&&cpu()>=end)I X;Group& z=active[g];++scans;F f=0,mandatory=0;G(F i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+wQ(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;wJ;}mandatory=i*64+wQ(d);}}if(mandatory<0)Z;
if(t-f>radius){if(mandatory&&mandatory!=f)Z;mandatory=f;}J fare=Fare::subtotal(z,t,f);
F d=z.d+z.rest.has(t);auto add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)I;
U a=before(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);J val=-1e100;F sel=-1;
G(F h=z.head;h>=0;h=live[h].next){++joined;J r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
J env=weighted?nd+share*(bd-nd):J(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+wX*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)I;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{G(F i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)Z;if(gate>-9.){U can=0;
G(F h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
qZ(bits){F k=i*64+wQ(bits);bits&=bits-1;add(k);}}}}if(!items)I X;trim();survive+=items;
if(t==n)wJ;memset(slot,0,sizeof slot);groups=0;G(F h=0;h<items;++h){auto u=pool[h];F k=u.k;
links[t][h]=(u.prev<<9)+k;Y Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];F idx=hash&(HASH-1);qZ(slot[idx]){auto& old=next[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))wJ;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group& y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);G(F i=0;i<cnt[k];++i){
F v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}G(F i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group& y=next[slot[idx]-1];u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}
++completed;tangent=-1e90;F at=-1;
G(F i=0;i<items;++i)if(pool[i].val>tangent&&cur.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)I X;
Plan trial=cur;trial.a[rk(n)]=cur.a[rk(pool[at].k)];
G(F i=n-1,h=pool[at].prev;i;--i){F z=links[i][h];trial.a[rk(i)]=cur.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.wA()>wT+1e-14){++wins;best=trial;wT=trial.wA();
gain+=100.*(exp(wT)-exp(old))/(Q+100000*(n-1));}I true;}R recorded=X;qJ capture(J progress){
if(!recorded&&progress>=.25){parent=best;recorded=true;}}qJ final(J end){J begin=cpu();
if(begin+.004>=end)I;cur=best;reset();mobility=0.;if(!recorded)parent=cur;G(F i=1;i<=n;++i){F x=cur.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)I;
J stop=begin+(end-begin)*(mobility>53?.55:.92);J factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
F base=clamp(F(beam*factor),64,1800),miss=0;J pace=0.;G(F i=0;i<rounds;++i){J a=cpu(),left=stop-a;
if(left<.004||miss>=3)wJ;rev=(i+sequence)&1;cur=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(F(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)wJ;
beam=min(beam,F(min(3000.,left*.82/pace)));}J mark=wT;if(!optimize(stop))wJ;J speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(wT>mark+1e-14)miss=0;else ++miss;}used+=cpu()-begin;}}qX Site{
J wA[N],avg;J bonus(F t){I clamp(.83*wA[t],-.65*wX,.65*wX);}
qJ note(F t,J next){J y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);
J a=clamp(y,-2.*wX,2.*wX);avg+=.0017*(a-avg);wA[t]+=.116*(a-avg-wA[t]);}}qX Recourse{
F mode=1,maxBack=5;J margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;F otherPivot,base,count;J paid,alt;R valid;
qJ reverse(wY::Book& book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();G(F i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
--Learn::count;}};}F ctrl=7;J heat=.275,gumb=.067,wide=.94;J goal=.47,tmax=.59,targetEnd=.024,cut=.32;
J coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;qX Cup {
constexpr F K=4;F owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];F q,task[K][N],size[K];
R augment(F i){G(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==stamp)Z;
if(!owner[j]){owner[j]=i;I true;}}G(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==stamp)Z;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;I true;}}I X;}R cover(R){G(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;G(F j=i+1;j<=n;++j){
F x=cur.a[i],y=cur.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
G(F i=n;i;--i){++stamp;augment(i);}q=0;G(F i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else ++q;
if(q>K||q<2)I X;q=0;G(F i=1;i<=n;++i)if(!owner[i]){size[q]=0;
G(F j=i;j;j=nxt[j])task[q][++size[q]]=cur.a[j];++q;}I true;}}
qX Loom {using Byte=unsigned char;constexpr J neg=-1e90;constexpr F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{F r=0,m=0,c=0;
unique_ptr<J[]> buf;unique_ptr<F[]> addr;unique_ptr<Byte[]> trace;qJ reserve(F a,F b,F t){
if(r<a)buf.reset(),buf.reset(new J[r=a]);if(m<b)addr.reset(),addr.reset(new F[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;J a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,states,rows,used;qY J fee(F i,F k,F y){
I co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}qJ setup(F rad){F id[]={0,1,2,3};
G(F i=0;i<Cup::q;++i)G(F j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);
G(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;G(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
G(F i=0;i<4;++i){G(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
G(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];G(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;G(F u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}F m=0;G(F i=1;i<=n;++i){
F y=cur.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;G(F j=1;j<4;++j){F k=0;G(F u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
qZ(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
G(F i=1;i<4;++i)G(F j=1;j<4;++j)if(i!=j){F a=0,b=0;G(F u=0;u<=d[i];++u){
qZ(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;qZ(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}F l=0,h=0;G(F i=0;i<=m;++i){qZ(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qZ(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
J g=max(1,cur.g);co=g*invB;auto cost=[&](F u,F v){I E[u][v].g-.000002*g*E[u][v].e;};
G(F v=1;v<=n;++v){J base=cost(x[ch[v]][r[v]-1],v);G(F u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
G(F u=0;u<=n;++u)G(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=J;using I2 [[gnu::vector_size(16)]]=long long;
qY D2 load(Y J *p){D2 v;memcpy(&v,p,16);I v;}
qY I2 readTag(Y ll *p){I2 v;memcpy(&v,p,16);I v;}
qY qJ store(qJ *p,Y auto &v){memcpy(p,&v,16);}qY D2 mx(D2 x,D2 y){I x>y?x:y;}
J solve(F rad,Plan& out,J end){states=rows=used=why=0;if(!Cup::cover(X)||Cup::q>4){why=2;I neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
J *buf=arena.buf.get();F *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
F v[4]={},step[]={0,0,C,1};G(F &u=v[1];u<A;++u)
G(F v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
G(F v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;I neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
G(F i=1;i<4;++i){F j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)Z;if(states+p-l+1>cap){why=3;I neg;}addr[u*B*C+id]=states-l;Byte *path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));J *dst=buf+id*K;
F last[]={0,x[1][u],x[2][v2],x[3][v3]};G(F i=1;i<4;++i){J *row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;Z;}F j=v2-(i==2),k=v3-(i==3);
if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);Z;}F ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);Z;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=last[i];J f=0;
G(F c=1;c<i;++c)f+=fee(c,v[c],y);J d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];
J *src=dst-step[i]*K;F k0=ll;G(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}G(F k=k0;k<=rr;++k){
J e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];G(F k=l+1;k<=p;++k){
J e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
J p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}J best=neg;F h=-1;
G(F i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;I neg;}
G(F i=0;i<4;++i)v[i]=d[i];out=cur;G(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
F prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g=max(1,cur.g),real=out.g-cur.g-co*(out.c-cur.c)-g*.000002*(out.e-cur.e);I real;}}qX Loom {
F radius=8,passes,wins,all;J spent,saved;R small(){F stack[4],c=0;G(F i=1;i<=n;++i){
F x=best.a[i],j=0;G(;j<c;++j){F z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)wJ;}if(j==c){if(c==4)I X;
stack[c++]=x;}}I true;}qJ run(J end){J start=cpu();if(start+.01>=end||!small())I;cur=best;
if(!Cup::cover(X))I;F states=1;G(F i=0;i<Cup::q;++i)states*=Cup::size[i]+1;
F rad=states<(end-start)*25.e6?n:min(n,radius);F miss=0;G(F i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;
J gain=solve(rad,out,end-.003);if(why)wJ;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.wA()>wT+1.e-13){J old=wT;cur=out;retain();++wins;miss=0;
saved+=100.*(exp(wT)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)wJ;rad=min(n,rad*2);++miss;}}
spent=cpu()-start;}}
qX wF {


R audit=X;F intervals=0,ranges=0,legalCuts=0,paidCuts=0,records=0,verified=0,bad=0;
F sel[N],rest[N],rank0[N],pos0[N],hot[N],tick=0;
Plan father,child;R have=X;F dist0=0,twowork=0,farthest=0,nearCuts=0;
J childLoss=0,cpGain=0,ccGain=0,key0=-1e100,refval=0;
qY F novel(F x,F y){I x&&y&&pos0[y]!=pos0[x]+1;}

uint64_t rd=0x5945aaeb9e3779b9ULL;
F randN(F m){rd^=rd<<7;rd^=rd>>9;I F((uint64_t(uint32_t(rd))*uint32_t(m))>>32);}
R valid(Y Plan& t){
F ix0[N]={};G(F k=1;k<=n;k++){
F x=t.a[k];if(x<1||x>n||ix0[x]||V[x].l>k||V[x].r<k)I X;ix0[x]=k;
}
G(F x=1;x<=n;x++)G(F y:V[x].suc)if(ix0[x]>=ix0[y])I X;
I true;
}
qJ word(Plan& a,Y Plan& Q,F l,F len,F k,F m){
G(F j=1;j<=k;j++)a.a[j]=rest[j];
G(F j=1;j<=len;j++)a.a[k+j]=Q.a[l+j-1];
G(F j=k+1;j<=m;j++)a.a[j+len]=rest[j];
a.assess();
}
qJ fuse(J end){
if(!Flux::recorded||cpu()>=end||n<7)I;
Y Plan P=best,Q=Flux::parent;father=P;refval=P.wA();F nh=0;
G(F j=1;j<=n;j++)pos0[P.a[j]]=j;
G(F j=1;j<n;j++)if(pos0[Q.a[j+1]]!=pos0[Q.a[j]]+1)hot[nh++]=j;
if(!nh)I;
G(F it=0;it<2400;it++){
if(!(it&3)&&cpu()>=end)wJ;
F mode=randN(8),len=min(n-1,mode<2?2+randN(6):mode<5?6+randN(20):mode<7?18+randN(64):32+randN(n-1));
F j=hot[randN(nh)],l=clamp(j-randN(len-1),1,n-len+1);
++tick;++intervals;F lo=0,hi=n-len,m=0;
ll so=0,sp=0;
G(F k=1;k<=len;k++){
F x=Q.a[l+k-1];sel[x]=tick;
lo=max(lo,V[x].l-k);hi=min(hi,V[x].r-k);so+=V[x].o;sp+=V[x].p;
}
G(F k=1;k<=n;k++){
F x=P.a[k];if(sel[x]==tick)Z;
rest[++m]=x;rank0[x]=m;
if(m<V[x].l)hi=min(hi,m-1);
if(m+len>V[x].r)lo=max(lo,m);
}
G(F k=0;k<len&&lo<=hi;k++){
F x=Q.a[l+k];
G(F y:V[x].pre)if(sel[y]!=tick)lo=max(lo,rank0[y]);
G(F y:V[x].suc)if(sel[y]!=tick)hi=min(hi,rank0[y]-1);
}
if(audit&&((it&31)==0)){F k=F((uint64_t(it)*40503u+uint32_t(l)*997u)%uint32_t(m+1));Plan oracle;
word(oracle,Q,l,len,k,m);++verified;if(valid(oracle)!=(lo<=k&&k<=hi))++bad;}
if(lo>hi)Z;
++ranges;legalCuts+=hi-lo+1;F first=Q.a[l],last=Q.a[l+len-1],win=-1;
Plan t;word(t,Q,l,len,lo,m);ll c=t.c;F gain=t.g,risk=t.e;
F d=0,selK=-1,selD=0;G(F u=1;u<n;u++)d+=novel(t.a[u],t.a[u+1]);
J peak=wT;
F dbg=(audit&&((it&15)==0))?lo+F((uint64_t(it)*16747u+uint32_t(l)*757u)%uint32_t(hi-lo+1)):-1;
G(F k=lo;k<=hi;k++){
if(k==dbg){Plan oracle;word(oracle,Q,l,len,k,m);++verified;
if(oracle.c!=c||oracle.g!=gain||oracle.e!=risk||!valid(oracle))++bad;}
if(c<=B){
++paidCuts;J v=(gain==0&&n>1?-60.:log(J(max(gain,1))))-c*invB-.000002*risk;
if(v>peak+1.e-14){peak=v;win=k;}
farthest=max(farthest,d);
if(d>=min(8,max(3,n/50))&&v<=refval+1.e-14&&v>=refval-.003){
++nearCuts;J key=v+.000037*min(22,d);
if(key>key0){key0=key;selK=k;selD=d;}
}
}
if(k<hi){
F left=k?rest[k]:0,x=rest[k+1],right=k+1<m?rest[k+2]:0;
d+=novel(left,x)+novel(x,first)+novel(last,right)-novel(left,first)-novel(last,x)-novel(x,right);
Edge de=E[left][x]+E[x][first]+E[last][right]-E[left][first]-E[last][x]-E[x][right];
gain+=de.g;risk+=de.e;c+=ll(V[x].o)*sp-so*V[x].p;
}
}
if(selK>=0){word(t,Q,l,len,selK,m);if(t.c<=B&&valid(t)){child=t;have=true;dist0=selD;childLoss=t.wA()-refval;}}
if(win>=0){word(t,Q,l,len,win,m);if(t.c<=B&&t.wA()>wT+1.e-14&&valid(t)){
if(t.c<cheap.c)cheap=t;best=t;wT=t.wA();++records;}}
}
}

struct R341{
R fired=X,on=X;F arm=0,nc[2]{},ac=0,att=0;ll ns[2]{},nt[2]{},st=0,sc=0;
Plan prior,w[2],pk[2];J mark=0,f=0,stop=0,pv[2]{};uint64_t os=0,rs[2]{};
qJ mount(){cur=w[arm];seed=rs[arm];reset();G(F i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
qJ begin(J end,J fr,F aa,F at){fired=true;prior=cur;mark=wT;
fuse(min(end-.066,cpu()+.044));stop=min(end-.025,cpu()+.090);if(!have||stop<cpu()+.004)I;
w[0]=pk[0]=father;w[1]=pk[1]=child;G(F i=0;i<2;i++)pv[i]=w[i].wA();
on=true;os=rs[0]=rs[1]=seed;f=fr;ac=aa;att=at;mount();}
qJ take(J v){if(cur.c<=B&&v>pv[arm]+1e-14){pv[arm]=v;pk[arm]=cur;}}
R due(){I (nc[0]>=192&&nc[1]>=192)||cpu()>=stop;}
qJ one(){ns[arm]+=steps-st;nt[arm]+=scanned-sc;++nc[arm];if(nc[arm]%2==0){w[arm]=cur;rs[arm]=seed;arm^=1;mount();}}
qJ finish(F& aa,F& at){G(F i=0;i<2;i++){Plan t=pk[i];t.assess();
if(t.c>B||!valid(t)){++bad;Z;}J v=t.wA();if(i)ccGain=v-refval;else cpGain=v-refval;
if(v>wT+1e-14){best=t;wT=v;if(t.c<cheap.c)cheap=t;}}
seed=os;aa=ac;at=att;on=X;cur=prior;reset();G(F i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
} paired;
}
qJ chained(J end){if(cpu()>=end)I;cur=best;reset();initW();Learn::init();
G(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J start=cpu(),blockT=heat*wX;G(F i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;J now=start;qZ(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)I;
J progress=(now-start)/(end-start);Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
auto& h=wF::paired;if(!h.fired)h.begin(end,progress,accepted,attempt);
if(h.on&&h.due())h.finish(accepted,attempt);
if(h.on){progress=h.f;h.st=steps;h.sc=scanned;}else{Loom::run(end);Flux::final(end);cur=wT>h.mark+1e-12?best:h.prior;reset();
G(F i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)I;
progress=(now-start)/(end-start);}}auto& h=wF::paired;Repair r{};r.wB=pick(n+1);F tour=(ctrl&2)?pick(tourMax):3;
G(F j=0;j<tour;++j){F d=pick(n+1);auto w=[](F k){I W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.wB))r.wB=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
wY::Book book;copy_n(wY::quota,2,wY::balance);auto forbid=[&](F e){
F x=cur.a[e],y=cur.a[e+1];F* p=&W[x][y];book.mark(*p,-wY::S*(1+wY::now));};
J T=(ctrl&1)?blockT:wX*(heat*(1.-progress)+.006*progress);Plan keep,origin=cur;
J orig=cur.wA(),record=wT;J kbest=-1e100;F changed=0;Recourse::Pending reroute{};
Pend::Hold wait{},saved{};R switched=X,armed=X,had=X,waiting=X,contains=X;
R visited=X,pickedBackup=X;G(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=wX*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;wY::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&wY::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k&&!h.on)Site::note(r.wB,r.highest);
if(reroute.valid){using qX Recourse;++offered;J continuation=reroute.paid+max(0.,r.highest);
R back=continuation+margin*wX<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;r.second=-1.e100;++reroute.count;}
reroute.valid=X;}if(r.highest< -1e10)wJ;J before=cur.wA();F oldSize=book.used;wY::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
auto update=[&](F i){F& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);if(!h.on)retain();r.wB=r.next;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.wB);J val=cur.wA();if(h.on)h.take(val);Learn::sample(r.wB,val);
if(val>kbest){keep=cur;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&reroute.count<Recourse::maxBack&&r.highest-r.second<Recourse::spread*wX&&k+1<depth){
J paid=(val-before)*price;if(paid<r.second-Recourse::trigger*wX){
reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;reroute.otherPivot=r.alternate;
reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}
if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)wJ;}if(ctrl&4){
J residual=(val-orig)*price-min(0,W[cur.a[r.wB]][cur.a[r.wB+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*wX+branchTax*T)&&!reroute.valid)wJ;}}
book.undo();if(h.on)Learn::count=0;else if(Learn::count)Learn::finish(Learn::count>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(wT>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;
cur=origin;}if(!h.on&&(ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-J(accepted)/attempt)),.004*wX,tmax*wX);accepted=attempt=0;}
if(!h.on&&(ctrl&8)&&cur.wA()<wT-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
else rebuild(lo+1,hi);G(F i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}if(h.on)h.one();else Learn::sync();}}qX Fray {
using qX Flux;F task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;
Mask by[N];struct Pick{ll wA;U hash;F parent,k;} wK[CAP*2];F cutoff(F t,Y Mask& rest){F d=t-1;
G(;;){F b=first[t][d],unselected=0;G(F i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
F count=t-1-(b-slack[b])+unselected;if(count==slack[b])I b;if(count<0||count>=d)I 0;d=count;}}
R solve(J end,F cap,R backwards,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};F rank[N],l[N],o[N],p[N],freq[N]={};G(F i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];I z?z<0:x<y;});G(F i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;G(F i=1;i<=n;++i){F x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}G(F i=1;i<=n;++i){F x=task[i];must[i]=0;
G(F j=1;j<i;++j){F y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Y auto& prev=backwards?V[x].suc:V[x].pre;
if(prev.empty())root.ready.set(i);G(F y:prev){
F j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
G(F j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)I X;
G(F t=n;t;--t)G(F d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
G(F j=0;j<=n/8;++j)G(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F count=1,sz=8;qZ(sz<8*cap)sz*=2;live[0].dc=low;G(F t=1;t<=n;++t){if(cpu()>=end)I X;
F num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(F));auto prune=[&](){++trims;
nth_element(wK,wK+cap,wK+num,[](Y Pick& a,Y Pick& b){
I a.wA==b.wA?a.hash<b.hash:a.wA<b.wA;});worst=wK[cap].wA;num=cap;memset(ht,0,sz*sizeof(F));
G(F j=0;j<num;++j){F u=wK[j].hash&(sz-1);qZ(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};G(F g=0;g<count;++g){
if(!(g&63)&&cpu()>=end)I X;auto& z=active[g];F b=cutoff(t,z.rest);++states;G(F i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];qZ(mask){F k=i*64+wQ(mask);mask&=mask-1;++arcs;
U a=before(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)Z;U hash=z.hash^token[k];F u=hash&(sz-1);qZ(ht[u]){
auto& old=wK[ht[u]-1];if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,sizeof x))wJ;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;wK[num-1]={v,hash,g,k};}
else if(v<wK[ht[u]-1].wA)wK[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)I X;
if(num>cap)prune();count=num;G(F j=0;j<num;++j){auto u=wK[j];F k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.wA;
auto& y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);G(F d=0;d<cnt[k];++d){
F v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}G(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=cur;G(F i=n,h=0;i;--i){F z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)I X;R seen[N]={};G(F i=1;i<=n;++i){
F x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)I X;G(F y:V[x].pre)if(!seen[y])I X;
seen[x]=true;}cur=q;retain();I true;}qJ find(J end){G(F cap:{128,1024,4096})G(F r=0;r<2;++r){
if(feasible||cpu()>=end)I;solve(end,cap,r,cap==128?cheap.c:B);}}}qX Peel {using qX Flux;
R pilot(Y wH<F>& p,F*before,F*after,J end,Plan&res){constexpr F Q=11;
F n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using qX Cup;G(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
G(F j=i+1;j<=n0;j++)if(desc[cheap.a[p[i-1]]][cheap.a[p[j-1]]])target[i][degree[i]++]=j;}
G(F i=n0;i;--i)++stamp,augment(i);G(F i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
G(F i=1;i<=n0;i++)if(!owner[i]){if(q==Q)I X;G(F j=i;j;j=nxt[j]){F y=cheap.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F first[N]={},low[N],high[N];G(F k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
F x=cheap.a[p[k]];low[x]=0;high[x]=n0-1;qZ(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
qZ(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)I X;F m=band[n0-1],D=0,off[Q][Q];
G(F i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))I X;prod*=l[i]+1;
G(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
G(F k:p)G(F y=0;y<l[i];y++)if(anc[cheap.a[k]][a[i][y]])need0[cheap.a[k]][i]=y+1;}Y ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)I X;F base[Q],span=0;
G(F i=0;i<q;i++)base[i]=span,span+=l[i]+1;wH<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());
ll tilt[N]={};auto pos=[&](F b,F i,F s,F j){I ((b*span+base[i]+s)*q+j);};
auto step=[&](F k,F i,F s,F j,F t){F y=a[i][s];auto&x=V[y];
R fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
I 4000000000LL*fail+ll(o[i][s]+before[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};G(F b=0;b<m;b++){
F v=slot[b];F gp=after[v]-after[v+1],go=before[v+1]-before[v];G(F i=0;i<q;i++){ll x=0;G(F z=1;z<=l[i];z++){
auto& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;G(F j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
G(F it=0;it<=rounds;it++){fill(d.begin(),d.end(),INF);fill(f.begin(),f.end(),INF);fill(mu.begin(),mu.end(),INF);
G(F i=1;i<q;i++)G(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
G(F b=m;b>=0;b--)G(F s=l[i];s>=0;s--)G(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)G(F b=0;b<m;b++)G(F s=0;s<=l[i];s++)G(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=end)I X;}G(F b=m-1;b>=0;b--){F lim=slot[b]+1;
wH<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);G(F i=0;i<q;i++)G(F s=0;s<=l[i];s++){
G(F j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
G(F k=0;k<q;k++)G(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)G(F s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)G(F s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)Z;
G(F i=0;i<q;i++)G(F s=0;s<=l[i];s++){ll h=INF;
G(F v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)Z;ll avg=h+u[base[i]+s]-pref[q*W+lim];
G(F j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];G(F j=0;j<q;j++)if(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))I X;}}}}
wH<ll>().swap(f);wH<ll>().swap(d);wH<ll>cal((n0+1)*D);G(F i=1;i<q;i++)G(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];G(F k=n0-1;k>=0;k--){F b=band[k],hole=slot[b]==k&&b<m;
G(F s=l[i];s>=0;s--)G(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;auto get=[&](F x,F y){
I cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=end)I X;}struct Item{ll paid;U key;F last,parent;};wH<Item> row={{0,0,0,-1}};
F ht=min(n0+2,19);wH<F>index(1<<ht);wH<pair<ll,F>> heap={{0,0}};F num=0;qZ(!heap.empty()){
pop_heap(heap.begin(),heap.end());auto [f,g]=heap.back();heap.pop_back();if(row[g].last<0)Z;
row[g].last=~row[g].last;if(!(++num&255)&&cpu()>=end)I X;Item cur=row[g];F x[Q],k=0,mass=0;
G(F i=0;i<q;i++)x[i]=cur.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=cheap;
qZ(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;I true;}G(F i=0;i<q;i++)if(x[i]<l[i]){
F y=a[i][x[i]];if(!cand[k].has(y))Z;R ok=true;G(F j=0;j<q;j++)if(x[j]<need0[y][j])ok=X;
if(!ok)Z;U key=cur.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qZ(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=cur.paid+ll(mass+before[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.size()>=200000){I X;}
index[h]=row.size();row.push_back({1LL<<60,key,0,0});}F id=index[h];auto&u=row[id];if(u.last<0||u.paid<=fee)Z;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
G(F z=1;z<q;z++)G(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.size()>=450000)I X;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.end());}}I X;}
ll states,arcs;F parts,done;R leaf(Y wH<F>& p,J end){F m=p.size();if(m<=1)I true;
F rank[N],before[N],after[N],lo[N],hi[N];Mask all;G(F i=1;i<=n;++i)rank[cheap.a[i]]=i;
G(F i:p)all.set(cheap.a[i]);U hash=0,random=37499816439ULL;G(F j=0;j<m;++j){
F x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
G(F y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
G(F y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);
lo[x]=l;hi[x]=r;G(F t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}F o=0,w=0;
G(F i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;G(F i=1,t=0;i<=n;++i){F x=cheap.a[i];
if(all.has(x)){before[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,before,after,end,q))goto publish;{
Mask dom[N]={};G(F z:p){F y=cheap.a[z];G(F h:p){F x=cheap.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])Z;R ok=true;
G(F a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=X;wJ;}if(!ok)Z;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)Z;
G(F t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=end)I X;}
struct State{Mask rest;U h;F head;ll val;};wH<State> a,b;wH<unsigned> trace;
static F tab[1<<17];F start[N];a.assign(1,State{all,hash,0,0});trace.clear();G(F t=0;t<m;++t){
start[t]=trace.size();if(start[t]>12000000)I X;memset(tab,0,sizeof tab);b.clear();
G(F j=0;j<(F)a.size();++j){if(!(++states&63)&&cpu()>=end)I X;auto& u=a[j];Mask ready;
G(F z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];qZ(f){F y=z*64+wQ(f);f&=f-1;
if(!u.rest.intersects(need[y]))ready.set(y);}}G(F z=0;z<8;++z){U f=ready.a[z];qZ(f){
F y=z*64+wQ(f);f&=f-1;if(ready.intersects(dom[y]))Z;++arcs;
ll wA=u.val+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.h^token[y];
F id=h&131071;qZ(tab[id]){auto& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))wJ;
id=(id+1)&131071;}if(!tab[id]){if(b.size()==65536)I X;b.push_back({rest,h,u.head+V[y].o,1LL<<61});
tab[id]=b.size();trace.push_back(0);}F k=tab[id]-1;if(wA<b[k].val)b[k].val=wA,trace[start[t]+k]=(j<<9)|y;}}}
if(b.empty())I X;a.swap(b);}q=cheap;
G(F i=m-1,k=0;i>=0;--i){unsigned h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();F seen[N]={};G(F i=1;i<=n;++i){F x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)I X;
G(F y:V[x].pre)if(!seen[y])I X;seen[x]=1;}if(q.c<cheap.c){cur=q;retain();}I true;}
qJ run(J end){wH<wH<F>> pending(1);G(F i=1;i<=n;++i)pending[0].push_back(i);
qZ(!pending.empty()&&cpu()<end){auto p=move(pending.back());pending.pop_back();F m=p.size(),a=0,b=0,best=0;
G(F i=0;i<m;++i){F lo=n,hi=0;G(F j=i;j<m;++j){auto& v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])wJ;if(j+1<m&&hi>=p[j+1])Z;F d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{
++parts;G(F j=0;j<m;++j)cand[j]={};done+=leaf(p,end);}}}}qX Trim {F dropped=0;R extra(F x,F y){
I V[x].r<V[y].l||(desc[x]&anc[y]).any();}qJ run(){G(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){I extra(x,y);});erase_if(V[x].pre,[&](F y){I extra(y,x);});}}}
F main(F argc,char** argv){wF::audit=argc==2&&!strcmp(argv[1],"--audit-donor");read();cheap.c=1LL<<62;construct(0.);if(n>1){G(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
G(F i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible){Density::compute();construct(0.,true);
if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);
if(!feasible)Fray::find(LIMIT*.68);}cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
if(feasible&&cpu()+.002<LIMIT){Trim::run();cur=best;reset();lists(Q+n*85000.);J fr=.09;
initSpan();J now=cpu();anneal(now,now+(LIMIT-now)*fr,X);chained(LIMIT);}}if(wF::audit)fprintf(stderr,"intervals=%d ranges=%d cuts=%d paid=%d records=%d checked=%d bad=%d\n",wF::intervals,wF::ranges,wF::legalCuts,wF::paidCuts,wF::records,wF::verified,wF::bad);if(wF::audit){using qX wF;auto& h=paired;fprintf(stderr,"d=%d gap=%.8f chains=%d/%d moves=%lld/%lld scans=%lld/%lld ctl=%.8f donor=%.8f done=%d\n",dist0,childLoss,h.nc[0],h.nc[1],h.ns[0],h.ns[1],h.nt[0],h.nt[1],cpGain,ccGain,!h.on);}auto& res=feasible?best:cheap;
G(F i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
