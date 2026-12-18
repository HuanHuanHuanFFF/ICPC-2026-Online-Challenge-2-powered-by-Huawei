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
#define F int
#define G return
#define I double
#define J continue
#define M edgeScale
#define R false
#define X const
#define Y namespace
#define Z inline
#define qa count
#define qb while
#define qc Ledger
#define qd __builtin_ctzll
#define qe bool
#define qf cur
#define qg void
#define qh vector
#define qi bestVal
#define qj pivot
#define qk break
#define ql value
#define qm auto
#define qn constexpr
#define qo end
#define qp before
#define qq scanned
#define qr changed
#define qs unsigned
#line 15 "W1.cpp"
using Y std;using ll=long long;qn F N=508;I LIMIT=4.52;
Z I cpu(){G clock()*(1./CLOCKS_PER_SEC);}Y Input{char buf[1<<16];F x=0,y=0;
Z F next(){if(x>=y){x=0;y=(F)fread(buf,1,sizeof buf,stdin);if(!y)G 0;}G buf[x++];}
ll read(qe f=R){F c=next();qb(c<=32&&c)c=next();ll a=0;qb(c>='0'&&c<='9'){a=a*10+c-'0';c=next();}
if(f){F k=1000;a*=k;if(c=='.'){c=next();qb(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}G a;}}
uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;}
Z F pick(F n){G F((uint64_t(rng())*n)>>32);}Z I uni(){G(rng()+.5)*0x1p-32;}
struct Edge{F g,e;};Z Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};}
Z Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}struct Node{F l,r,o,p;qh<F>pre,suc;};
F n,m;ll B,Cbase;I invB;Node V[N];F Q;Edge E[N][N];F top[N],nt;bitset<N>anc[N],desc[N];F dl[N];
struct Plan{F a[N]={};ll c=0;F g=0,e=0;qg assess(){c=Cbase;g=Q;e=0;ll o=0;for(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
I ql()X{G(g==0&&n>1?-60.:log((I)max(g,1)))-c*invB-.000002*e;}}qf,best,cheap;
I qi=-1e60;qe feasible=R;qg read(){using Input::read;n=read();ll L=read();B=read();invB=1./B;
for(F i=1;i<=n;++i){Q+=read(1);Node&h=V[i];h.o=read();h.p=read();Cbase+=L*h.p+read()*h.o;}
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].g=read(1);
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(F i=1;i<=m;++i){F u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}F cnt[N];
for(F i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(F)V[i].pre.size()))top[nt++]=i;}for(F i=0;i<n;++i){
F x=top[i];V[x].l=max(V[x].l,1+(F)anc[x].qa());
for(F y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
for(F i=n-1;i>=0;--i){F x=top[i];V[x].r=min(V[x].r,n-(F)desc[x].qa());
for(F y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}qg retain(){
if(qf.c<cheap.c)cheap=qf;if(qf.c<=B){I v=qf.ql();if(v>qi){feasible=true;best=qf;qi=v;}}}
Y Density{struct Arc{F u,rev;ll flow;};struct Cut{qh<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static qn F S=0,T=N;qg add(F x,F y,ll cap){
adj[x].push_back({y,F(adj[y].size()),cap});adj[y].push_back({x,F(adj[x].size())-1,0});}qe bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;F h=0,t=1;qb(h<t){F x=q[h++];
for(qm&a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll cap){
if(x==T)G cap;for(F&k=pos[x];k<(F)adj[x].size();++k){Arc&a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z;}}}lev[x]=0;G 0;}qg run(){
qb(bfs()){memset(pos,0,sizeof pos);qb(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;I pr[N];
qg split(X qh<F>&s){ll O=0,P=0;++version;
for(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();for(F x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);for(F y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();qh<F>a,b;for(F x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);G;}}I f=5.*P/(O+5.*P);for(F x:s)pr[x]=f;}
qg compute(){qh<F>all(n);iota(all.begin(),all.qo(),1);split(all);}}qe tile(F l,F r,I qo){
F k=r-l+1;if(k<2||k>20)G R;F id[N]={},pr[21]={},ok[21]={};F a[21];
for(F i=0;i<k;++i){F x=qf.a[l+i];a[i]=x;id[x]=1<<i;}for(F i=0;i<k;++i){
F x=a[i];for(F y:V[x].pre)pr[i]|=id[y];for(F j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
X F L=1<<k;qn ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static qs char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(F s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>qo)G R;
F v=ok[__builtin_popcount(s)]&~s;qb(v){F j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)J;
F t=s|(1<<j);Node&h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)G R;F z=L-1;for(F i=r;i>=l;--i){F j=from[z];z^=1<<j;qf.a[i]=a[j];}G true;}
qg tiled(I qo){F rmax=0,l=1;for(F i=1;i<=n&&cpu()<qo;++i){rmax=max(rmax,V[qf.a[i]].r);
if(rmax==i){tile(l,i,qo);l=i+1;}}qf.assess();retain();}Y Block{using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;F next[N],prev[N],high=0,cursor=0,rank=0;qg open(){next[0]=1;for(F t=1;t<=n;++t){
next[t]=t+1;prev[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}qg put(F x){
F q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;G;}
q=qd(mask);bits=free[q];}F j=q*64+qd(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}
F start(F d){if(d<=0)G 1;qb(rank<d)++rank,cursor=next[cursor];qb(rank>d)--rank,cursor=prev[cursor];
G cursor+1;}};Bits support(X F*jobs,F k){if(k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post;
for(F i=0;i<k;++i){F x=jobs[i];if(pin[x]||pre[x])G{};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)G{};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())G{};F head[N]{},link[N]{};
for(F i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);F d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)G{};Lot p;p.open();F m=0,delta[N]{};for(F b=1;b<=n;++b){
for(F j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;if(!m||p.high<h)J;
F lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(F t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}G ans;}}Y Frame{qn F K=20;
using U=qs;F left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;F width;qe tighten(I qo){for(F i=1;i<=n;++i){if(!(i&31)&&cpu()>qo)G R;
qm support=Block::support(&i,1);if(support.none())G R;F a=1,b=n;qb(!support[a])++a;
qb(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}G true;}ll tab[K][2][1024];
Z ll at(F s,F c,F j){G regret[order[s][c]][order[s][j]];}qe solve(I qo){width=0;
F id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);for(F t=1;t<=n;++t){
for(F x=1;x<=n;++x)if(V[x].l==t){F h=__builtin_ctz(~U(used));if(h==K){width=K+1;G R;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>qo||!width)G R;ll lower=Cbase;for(F i=1;i<=n;++i)for(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)G R;
X F size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;F frequency[K+1]={},total=0,done=0;
qh<F>key(size);for(F j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;for(F t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>qo)G R;
qn ll inf=1LL<<61;qh<qs char>history(total);
qh<ll>cost[]={qh<ll>(size,inf),qh<ll>(size,inf)};qh<F>live[2];
cost[0][0]=lower;live[0].push_back(0);for(F t=1;t<=n;++t){if(cpu()>qo)G R;
F a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];for(F h=0;h<width;++h)if(slot[t]>>h&1){F x=order[t][h],q=0;
for(F y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(F j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}for(F s:live[a]){
if(!(++states&8191)&&cpu()>qo)G R;ll ql=cost[a][s];cost[a][s]=inf;
F choices=slot[t]&~s,must=choices&drop[t];if(must){if(must&(must-1))J;choices=must;}qb(choices){
F h=__builtin_ctz(choices);choices&=choices-1;if(pred[t][h]&~s)J;F next=(s|(1<<h))&~drop[t];++arcs;
ll v=ql+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;J;}if(v>=cost[b][next])J;
if(cost[b][next]==inf)live[b].push_back(next);cost[b][next]=v;history[base[t]+key[next]]=h;}}
if(live[b].empty())G R;}Plan q=qf;F s=0;for(F i=n;i;--i){F h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)G R;F rank[N]={};
for(F i=1;i<=n;++i){F x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)G R;
for(F y:V[x].pre)if(!rank[y])G R;rank[x]=i;}qf=q;retain();G true;}qg rescue(I qo){
if(!tighten(qo))G;qf=cheap;tiled(qo);if(!feasible)solve(qo);}}I priority[N];
qg construct(I noise,qe iso=R){F cnt[N],rem[N]={};I pri[N];ll O[N],P[N];for(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();qm&s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.qo(),[&](F i,F j){G O[i]*P[j]<O[j]*P[i];});
for(F y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(F t=1;t<=n;++t){F limit=t,q=0;qb(limit<n&&(q+=rem[limit])<limit-t+1)++limit;I key=-1.e80;F x=0;
for(F j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);qf.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(F y:V[x].suc)--cnt[y];}qf.assess();retain();}
F ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];F sl[N],sr[N];Edge lost[N];F tmp[N];Z F le(F x){
F v=leftEnd[x];if(v)G v;v=V[x].l;for(F y:V[x].pre)v=max(v,ix[y]+1);G leftEnd[x]=v;}Z F ri(F x){
F v=rightEnd[x];if(v)G v;v=V[x].r;for(F y:V[x].suc)v=min(v,ix[y]-1);G rightEnd[x]=v;}
Z qg rebuild(F l,F r,qe reset=R){F*a=qf.a;for(F i=l;i<=r;++i){
F x=a[i];Node&h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){for(F u:h.pre)rightEnd[u]=0;for(F u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}qg reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}
Z qe shift(F b,F c,F d){if(!d)G true;F*z=d>0?sr:sl;F h=abs(d);
for(F j=b+1;j<=c;++j)if(z[j]<h)G R;G true;}Z qe fwd(F a,F b,F d){
if(b==a+1)G ri(qf.a[b])>=d;for(F i=b;i>a;--i){if(sr[i]<d-b)G R;
for(F j:V[qf.a[i]].suc)if(ix[j]>b&&ix[j]<=d)G R;}G true;}Z qe rev(F a,F c,F d){
if(c+1==d)G le(qf.a[d])<=a+1;for(F i=c+1;i<=d;++i){if(sl[i]<c-a)G R;
for(F j:V[qf.a[i]].pre)if(ix[j]>a&&ix[j]<=c)G R;}G true;}struct Move{F a,b,c,d;ll dc;Edge dx;
Z qe ok()X{if(b==c){if(b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c);}
G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}Z qg eval(){F*p=qf.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Z qg apply(){F*p=qf.a;F x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
for(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}qf.g+=dx.g;qf.e+=dx.e;qf.c+=dc;if(y&&x==z){
F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;for(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};I M=1;F topK[N],nbr[N][N];qg lists(I price){I s=0,s2=0;F qa=0;
for(F i=1;i<=n;++i){qm h=[&](F j){G E[i][j].g-price*.000002*E[i][j].e;};F t=0;
for(F j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any())J;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++qa;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){G h(x)>h(y);});topK[i]=t;}
if(qa)M=max(50.,sqrt(max(0.,s2/qa-(s/qa)*(s/qa))));}Z F span(F h){F t=rng()&7;
if(t<2)G h;if(t<5)G min(h,12);if(t==5)G min(h,4);G 1+pick(h);}
Z F length(){G 1+__builtin_ctz((rng()&0x3fff)|0x4000);}Z qe suggest(Move&u,F kind){
F i=1+pick(n),x=qf.a[i];if(kind<4){qe dir=rng()&1;F h=dir?ri(x)-i:i-le(x);if(h<1)G R;
F j=1+pick(span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)G R;F j=i+1+pick(span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
F l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)G R;u.b=u.a+l;u.c=u.d-r;}}else{
F k=topK[x];if(!k)G R;F v=nbr[x][pick(min(k,8+pick(48)))];F j=ix[v];if(i+1==j)G R;
F t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}G true;}ll tries=0,legal=0,applied=0;
I logt[65536];qg anneal(I start,I stop,qe cost){if(!(stop>start))G;
I initial=cost?2.5e8:M*.65;I terminal=cost?4e4:M*.038;for(F batch=0;;++batch){
I f=(cpu()-start)/(stop-start);if(!(f<1.))qk;I T=initial*pow(terminal/initial,f);for(F k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())J;++legal;v.eval();if(!cost&&qf.c+v.dc>B)J;
I diff=cost?-I(v.dc):v.dx.g-max(qf.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])J;v.apply();++applied;retain();if(cost&&feasible)G;}}}
alignas(64)F W[N][N],oldW[N];I price;Y Mast{F lo[N],hi[N],k0[N],delta[N][N];ll y0[N][N];qg load(){
for(F x=1;x<=n;x++){F a=0,b=0;ll z=0;for(F i=1;i<=n;i++)if(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}else if(!desc[x][i]&&V[x].r>V[i].l){delta[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(delta[x],delta[x]+b);y0[x][a]=z;
for(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+delta[x][t];}}ll cone(F x,F y){
F a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)G 1LL<<55;qb(a<b){F t=(a+b)/2;
if(delta[x][t-k0[x]]+delta[y][t+1-k0[y]]<0)a=t+1;else b=t;}
F d=desc[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);G max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];qg initW(){price=max(qf.g,1);F u[N]={},v[N]={};static qe good[N][N];
for(F x=1;x<=n;++x)for(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Mast::load();
for(F x=1;x<=n;x++)for(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(min(M*.47,Mast::cone(x,y)*(price*invB*.22)));W[x][y]-=wk[x][y];}for(F it=0;it<3;++it){
for(F x=1;x<=n;++x){F a[N],t=0;for(F y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}for(F y=1;y<=n;++y){F a[N],t=0;
for(F x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64)float noise[8192];Z I jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
G noise[j];}long long chains,steps,imps,qq;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
qg initSpan(){for(F h=0;h<=10;++h)for(F x=1;x<=n;++x)spanCap[h][x]=h==10?n:min(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,arcHistory=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm{F floor[N],next[N],mid[N],ok[N];}armF,armR;Y Pend{F mode=7,span=99,capacity=3;
I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{
F qa=0,x[3],y[3];F pos(F j=0)X{G j>=qa?-1:ix[x[j]];}
F debt(F j=0)X{G j>=qa?0:max(0,-W[x[j]][y[j]]);}I rebate()X{
qm v=[&](F i){G clamp(debt(i)-minimum*M,0.,ceiling*M);};G weight*v(0);}
qe apply(X Move&q,F&p){F*a=qf.a;F r[7],m=0,prev=-1;qm key=[&](F j){G oldW[a[j]];};
for(F i=0;i<qa;++i){F z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else++cut;}
qe qr=prev>=0&&key(prev)+margin*M<min(0,key(p));if(qr){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;qa=0;for(F i=0;i<m;++i){
F z=r[i],v=key(z);if(z==p||v>=-minimum*M)J;F j=qa;if(j==capacity&&oldW[x[j-1]]<=v)J;
if(j==capacity)--j;else++qa;qb(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}G qr;}};}Y qc{qn F S=1<<23;F now,quota[2]={51,51},balance[2];
I toll[2]={.30,.08};Z F code(F x){G(S/2-x)>>23;}Z F age(F i){G i!=now;}
Z F lift(F&a,F&b,F&c,F&d,F m){F r=code(m),slot=age(r);if(!balance[slot])G-1;
if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;G slot;}struct Entry{F*where,qp;};
struct Book{Entry a[512];F used=0;qg mark(F&x,F d){a[used++]={&x,x};x+=d;}qg undo(F b=0){
qb(used>b){qm[p,v]=a[--used];*p=v;}}qg post(F&x){if(x<-S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qe active;
qg prepare(X Pend::Hold&wait,qe two,F k=0){
owed=wait.qa;for(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*M;cap=Pend::ceiling*M;
extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
Z I add(F a,F b,F c,F d,F x,F y,F z,F t=0){F prev[2]={},s=0;for(F i=0;i<owed&&s<2;++i){
F h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}F j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
F one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);F p=max({two,min(prev[0],one),prev[1]});
G beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}F qj;I beta,temp,coeff;
I highest,second;Move move,backup;F next,alternate;Z qg offer(I h,F a,F b,F c,F d,F nx){
if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<qe reverse>Z qg tryIt(F a,F b,F d){++qq;F*p=qf.a;
F x=W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];F weak=min(x,min(y,z)),paid=-1;if(weak<-qc::S/2){
F zero=0;paid=qc::lift(x,y,z,zero,weak);weak=min(x,min(y,z));if(paid<0||weak<-qc::S/2)G;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(qf.c+dc>B)G;
I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=qc::toll[paid]*M;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<qe reverse>Z qg doSwap(F i,F j){
++qq;F*p=qf.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F weak=min(min(x,y),min(z,t)),paid=-1;if(weak<-qc::S/2){paid=qc::lift(x,y,z,t,weak);
weak=min(min(x,y),min(z,t));if(paid<0||weak<-qc::S/2)G;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(qf.c+dc>B)G;
I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=qc::toll[paid]*M;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<F side>Z F flank(Arm&f,X F*limit,F tau){
X F x=side>0?qj:n-qj,last=n-x;F*p=qf.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
for(F t=1;t<=last;++t){F i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qj;
F tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);F z=left;for(F y:(side>0?V[p[j]].pre:V[p[j]].suc)){
F s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}F top=0,take=last+1,next=last+1,qa=0;F follow[N];for(F t=last;t>=1;--t){
f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;for(F t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;qb(top&&block[stack[top-1]]>=t)--top;
F qo=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);qa+=qo-t;if(f.ok[t]){
if(side>0)for(F u=t+1;u<=qo;++u)tryIt<R>(qj,qj+t,qj+u);
else for(F u=t+1;u<=qo;++u)tryIt<true>(qj-u,qj-t,qj);}else{
if(side>0)for(F u=follow[t];u<=qo;u=follow[u])tryIt<R>(qj,qj+t,qj+u);
else for(F u=follow[t];u<=qo;u=follow[u])tryIt<true>(qj-u,qj-t,qj);}}G qa;}
Z qg filtered(X F*limit){F tau=F(-M*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll qp=qq;F qa=flank<1>(armF,limit,tau);qa+=flank<-1>(armR,limit,tau);F cap=n-qj;
for(F t=1;t<=qj;++t){cap=min(cap,armR.mid[t]);qb(cap&&armF.floor[cap]<t)--cap;if(!cap)qk;
F qo=min(limit[t],cap);qa+=qo;if(armR.ok[t]){for(F u=1;u<=qo;++u)tryIt<R>(qj-t,qj,qj+u);}
else for(F u=armF.next[0];u<=qo;u=armF.next[u])tryIt<R>(qj-t,qj,qj+u);}
arcHistory=(arcHistory*15+qa)/16;arcPairs+=qq-qp;arcWould+=qa;}qg scan(){second=highest=-1e100;
X F*limit=spanCap[pick(1000)<full?10:pick(10)];X F x=qj;F*p=qf.a;if(pick(100)<swapprob){
for(F i=max(1,x);i<=min(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);for(F j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)J;doSwap<true>(j,i);}if(j>i+1){if(le(p[j])>i)J;doSwap<R>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);G;}ll from=qq;F cap=n;
for(F b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)qk;F qo=min(b+min(cap,limit[b-x]),n);
if(le(p[b+1])>x+1)J;tryIt<R>(x,b,b+1);for(F d=b+2;d<=qo;++d){if(sl[d]<b-x)qk;qe bad=R;
for(F j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;qk;}if(bad)qk;tryIt<R>(x,b,d);}}cap=n;
for(F b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)qk;F beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)J;
tryIt<true>(b-1,b,x);for(F a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qk;qe bad=R;
for(F j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;qk;}if(bad)qk;tryIt<true>(a,b,x);}}cap=n;
for(F a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);for(F j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)qk;
F qo=min(n,x+min(cap,limit[x-a]));for(F d=x+1;d<=qo;++d){if(sl[d]<x-a)qk;tryIt<R>(a,x,d);}}
arcHistory=(15*arcHistory+F(qq-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>qe cross(Repair&f,X Move*rescue=nullptr){X F x=D>0?f.qj:n-f.qj;F*p=qf.a;
qm slot=[](F i){G D>0?i:n+1-i;};qm node=[&](F i){G p[slot(i)];};
qm price=[&](F i,F j){G D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qm rm=[](F i){G D>0?sr[i]:sl[n+1-i];};qm lm=[](F i){G D>0?sl[i]:sr[n+1-i];};
struct Chord{F a,c,v,w;I key;};Chord list[10];F qa=0;qm top=[&](F a,F c){if(!rm(a+1))G;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)G;F v=price(a,c),w=price(c,a);if(rescue){F weak=min(v,w);
if(weak>=-qc::S/2||qc::code(weak)!=qc::now||!qc::balance[0])G;
weak==v?v+=qc::now*qc::S:w+=qc::now*qc::S;if(min(v,w)<-qc::S/2)G;
list[qa++]={a,c,v,w,0.};G;}if(min(v,w)<-qc::S/2)G;
I key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(qa==topChord&&key<=list[qa-1].key)G;F idx=qa<topChord?qa++:qa-1;
qb(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
F h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};for(F j=0;j<3;++j)for(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
for(F c=x+2;c<n;++c)top(x,c);for(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];qe won=R;for(F u=0;u<qa;++u){
++chordReps;qm[a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;for(F d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)qk;qe bad=R;if(d>c+1)for(F y:(D>0?V[node(d)].pre:V[node(d)].suc)){
F t=slot(ix[y]);if(t>a&&t<=c){bad=true;qk;}}if(bad)qk;hi=d;}if(hi==c)J;ml[c]=mr[c]=n;
for(F i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(F b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)qk;
for(F y:(D>0?V[node(b)].suc:V[node(b)].pre)){F t=slot(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)J;
F qo=min({hi,b+lim,b+len+mr[b]});for(F d=max(c+1,b+len-ml[b]);d<=qo;++d){if(b==a+1&&d==c+1)J;
++chordPairs;rpairs+=rescue!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(qf.c+dc>B)J;F m=price(b,d),t=price(d,b);
F weak=min(min(v,w),min(m,t));if(weak<-qc::S/2)J;
I z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=qc::toll[0]*M;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
F where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;G won;}
Y Learn{I out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{F x,y,w;I ql;};
Note notes[128];F qa=0,every=2100,last=0;F prior[N][N],blend=1;I rho=.039,seen=.1,debt=.25,ridge=.03;
qg init(){for(F i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}qg sample(F k,I ql){
F x=qf.a[k],y=qf.a[k+1];notes[qa++]={x,y,prior[x][y],ql};}qg finish(qe truncated){
I future=notes[qa-1].ql;for(F i=qa-1;i>=0;--i){qm[x,y,w,ql]=notes[i];if(i+1<qa||!truncated){
I gap=(future-ql)*price;I estimate=(-w+out[x]+in[y]);if(estimate>seen*M){
I e=clamp(gap-estimate,-M,M);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*M,debt*M);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*M,debt*M);}}future=max(future,ql);}qa=0;}
qg sync(){if(steps-last<every)G;++refreshed;last=steps;
F x[N],y[N];for(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
for(F i=0;i<=n;++i)for(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F*p=qf.a;for(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}Y Flux{
qn F CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
qg set(F i){a[i>>6]|=U(1)<<(i&63);}qg del(F i){a[i>>6]&=~(U(1)<<(i&63));}
qe has(F i)X{G(a[i>>6]>>(i&63))&1;}qe intersects(X Mask&b)X{
U v=0;for(F j=0;j<8;++j)v|=a[j]&b.a[j];G v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;F d,head,alt;
qe anchor;};struct Label{ll dc;I val;float rank;F prev,group,k,next;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];F links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
I w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qe rev;
F rounds=7,sequence=0;I mobility=0,freedom=89;I used=0.,late=.862;
F beam=640,radius=120,limit=12,preserve=1;Z F rk(F x){G rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;I tangent,gain;Plan parent;
F atB[N],rankB[N],preB[N],sucB[N];qe weighted=R;I share=.285,shift=0.,bval[N];qg alternate(){shift=0.;
for(F t=1;t<=n;++t){F x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;for(F i=0;i<=n;++i){I v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
Z I credit(F k,X Mask&r){F x=sucB[k];I a=k==n||r.has(k+1)?arc[k]:mean;
I b=!x||r.has(x)?bval[k]:mean;G a+share*(b-a);}Z F diffB(X Group&z,F t,F k){
G z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}qg prepare(){F*p=qf.a;
Group&root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
I q=.000002*max(qf.g,1);coef=max(qf.g,1)*invB;mean=0.;U x=1399123439;for(F i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=M*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*M;alternate();for(F i=1;i<=n;++i){F u=p[rk(i)];X Node&h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);X qm&pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);for(F v:pred){
F j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);for(F t=2;t<=n;++t)for(F q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;for(F j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}Z U qp(X Group&g,F k){F i=k>>5,b=i*4;qs r=qs(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
G g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Y Fare{
I share=.41,cap=1.25;float future[N][N];qg init(){for(F i=1;i<=n;++i){
F x=qf.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;for(F t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);best=max(best,0LL);}else best=0;
future[t][i]=float(share*min(cap*M,coef*best));}}}Z I subtotal(X Group&g,F t,F first){
if(first>t)G 0.;I q=0.;for(F i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
qb(bits){q+=future[t][64*i+qd(bits)];bits&=bits-1;}}G q;}}Z float trim(){
if(items<=beam)G-1e30f;
nth_element(pool,pool+beam,pool+items,[](X Label&a,X Label&b){G a.rank>b.rank;});items=beam;
G pool[beam].rank;}qe optimize(I qo){I old=qi;prepare();Fare::init();Group*active=GA,*next=GB;
for(F t=1;t<=n;++t){if(cpu()>=qo)G R;items=0;float worst=-1e30f;for(F g=0;g<groups;++g){
if(!(g&255)&&cpu()>=qo)G R;Group&z=active[g];++scans;F f=0,mandatory=0;for(F i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+qd(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;qk;}mandatory=i*64+qd(d);}}if(mandatory<0)J;
if(t-f>radius){if(mandatory&&mandatory!=f)J;mandatory=f;}I fare=Fare::subtotal(z,t,f);
F d=z.d+z.rest.has(t);qm add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)G;
U a=qp(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);I val=-1e100;F sel=-1;
for(F h=z.head;h>=0;h=live[h].next){++joined;I r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
I env=weighted?nd+share*(bd-nd):I(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+M*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)G;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{for(F i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)J;if(gate>-9.){U can=0;
for(F h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
qb(bits){F k=i*64+qd(bits);bits&=bits-1;add(k);}}}}if(!items)G R;trim();survive+=items;
if(t==n)qk;memset(slot,0,sizeof slot);groups=0;for(F h=0;h<items;++h){qm u=pool[h];F k=u.k;
links[t][h]=(u.prev<<9)+k;X Group&z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];F idx=hash&(HASH-1);qb(slot[idx]){qm&old=next[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))qk;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group&y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);for(F i=0;i<cnt[k];++i){
F v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}for(F i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group&y=next[slot[idx]-1];u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}
++completed;tangent=-1e90;F at=-1;
for(F i=0;i<items;++i)if(pool[i].val>tangent&&qf.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)G R;
Plan trial=qf;trial.a[rk(n)]=qf.a[rk(pool[at].k)];
for(F i=n-1,h=pool[at].prev;i;--i){F z=links[i][h];trial.a[rk(i)]=qf.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.ql()>qi+1e-14){++wins;best=trial;qi=trial.ql();
gain+=100.*(exp(qi)-exp(old))/(Q+100000*(n-1));}G true;}qe recorded=R;qg capture(I progress){
if(!recorded&&progress>=.25){parent=best;recorded=true;}}qg final(I qo){I begin=cpu();
if(begin+.004>=qo)G;qf=best;reset();mobility=0.;if(!recorded)parent=qf;for(F i=1;i<=n;++i){F x=qf.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)G;
I stop=begin+(qo-begin)*(mobility>53?.55:.92);I factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
F base=clamp(F(beam*factor),64,1800),miss=0;I pace=0.;for(F i=0;i<rounds;++i){I a=cpu(),left=stop-a;
if(left<.004||miss>=3)qk;rev=(i+sequence)&1;qf=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(F(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)qk;
beam=min(beam,F(min(3000.,left*.82/pace)));}I mark=qi;if(!optimize(stop))qk;I speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(qi>mark+1e-14)miss=0;else++miss;}used+=cpu()-begin;}}Y Site{
I ql[N],avg;I bonus(F t){G clamp(.83*ql[t],-.65*M,.65*M);}
qg note(F t,I next){I y=max(0.,next)-max(0,-W[qf.a[t]][qf.a[t+1]]);
I a=clamp(y,-2.*M,2.*M);avg+=.0017*(a-avg);ql[t]+=.116*(a-avg-ql[t]);}}Y Recourse{
F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;F otherPivot,base,qa;I paid,alt;qe valid;
qg reverse(qc::Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(F i:{a,b,c,d})oldW[qf.a[i]]=W[qf.a[i]][qf.a[i+1]];
--Learn::qa;}};}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32;
I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Y Cup{
qn F K=4;F owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];F q,task[K][N],size[K];
qe augment(F i){for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==stamp)J;
if(!owner[j]){owner[j]=i;G true;}}for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==stamp)J;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;G true;}}G R;}qe cover(qe){for(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;for(F j=i+1;j<=n;++j){
F x=qf.a[i],y=qf.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
for(F i=n;i;--i){++stamp;augment(i);}q=0;for(F i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else++q;
if(q>K||q<2)G R;q=0;for(F i=1;i<=n;++i)if(!owner[i]){size[q]=0;
for(F j=i;j;j=nxt[j])task[q][++size[q]]=qf.a[j];++q;}G true;}}
#undef F
#undef G
#undef I
#undef J
#undef M
#undef R
#undef X
#undef Y
#undef Z
#undef qa
#undef qb
#undef qc
#undef qd
#undef qe
#undef qf
#undef qg
#undef qh
#undef qi
#undef qj
#undef qk
#undef ql
#undef qm
#undef qn
#undef qo
#undef qp
#undef qq
#undef qr
#undef qs
#include <memory>
#define F int
#define G return
#define I double
#define J continue
#define M edgeScale
#define R false
#define X const
#define Y namespace
#define Z inline
#define qa count
#define qb while
#define qc Ledger
#define qd __builtin_ctzll
#define qe bool
#define qf cur
#define qg void
#define qh vector
#define qi bestVal
#define qj pivot
#define qk break
#define ql value
#define qm auto
#define qn constexpr
#define qo end
#define qp before
#define qq scanned
#define qr changed
#define qs unsigned
#line 417 "W1.cpp"
Y Loom{using Byte=qs char;qn I neg=-1e90;qn F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{F r=0,m=0,c=0;
unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qg reserve(F a,F b,F t){
if(r<a)buf.reset(),buf.reset(new I[r=a]);if(m<b)addr.reset(),addr.reset(new F[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}}arena;I a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,states,rows,used;Z I fee(F i,F k,F y){
G co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}qg setup(F rad){F id[]={0,1,2,3};
for(F i=0;i<Cup::q;++i)for(F j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);
for(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;for(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
for(F i=0;i<4;++i){for(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
for(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];for(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;for(F u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}F m=0;for(F i=1;i<=n;++i){
F y=qf.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(F j=1;j<4;++j){F k=0;for(F u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
qb(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
for(F i=1;i<4;++i)for(F j=1;j<4;++j)if(i!=j){F a=0,b=0;for(F u=0;u<=d[i];++u){
qb(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;qb(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}F l=0,h=0;for(F i=0;i<=m;++i){qb(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qb(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
I g=max(1,qf.g);co=g*invB;qm cost=[&](F u,F v){G E[u][v].g-.000002*g*E[u][v].e;};
for(F v=1;v<=n;++v){I base=cost(x[ch[v]][r[v]-1],v);for(F u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
for(F u=0;u<=n;++u)for(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2[[gnu::vector_size(16)]]=I;using I2[[gnu::vector_size(16)]]=long long;
Z D2 load(X I*p){D2 v;memcpy(&v,p,16);G v;}
Z I2 readTag(X ll*p){I2 v;memcpy(&v,p,16);G v;}
Z qg store(qg*p,X qm&v){memcpy(p,&v,16);}Z D2 mx(D2 x,D2 y){G x>y?x:y;}
I solve(F rad,Plan&out,I qo){states=rows=used=why=0;if(!Cup::cover(R)||Cup::q>4){why=2;G neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
I*buf=arena.buf.get();F*addr=arena.addr.get();Byte*trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
F v[4]={},step[]={0,0,C,1};for(F&u=v[1];u<A;++u)
for(F v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
for(F v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=qo){why=1;G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
for(F i=1;i<4;++i){F j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)J;if(states+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=states-l;Byte*path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));I*dst=buf+id*K;
F last[]={0,x[1][u],x[2][v2],x[3][v3]};for(F i=1;i<4;++i){I*row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;J;}F j=v2-(i==2),k=v3-(i==3);
if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);J;}F ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);J;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=last[i];I f=0;
for(F c=1;c<i;++c)f+=fee(c,v[c],y);I d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];
I*src=dst-step[i]*K;F k0=ll;for(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(F k=k0;k<=rr;++k){
I e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];for(F k=l+1;k<=p;++k){
I e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
I p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}I best=neg;F h=-1;
for(F i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;G neg;}
for(F i=0;i<4;++i)v[i]=d[i];out=qf;for(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
F prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
I g=max(1,qf.g),real=out.g-qf.g-co*(out.c-qf.c)-g*.000002*(out.e-qf.e);G real;}}Y Loom{
F radius=8,passes,wins,all;I spent,saved;qe small(){F stack[4],c=0;for(F i=1;i<=n;++i){
F x=best.a[i],j=0;for(;j<c;++j){F z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)qk;}if(j==c){if(c==4)G R;
stack[c++]=x;}}G true;}qg run(I qo){I start=cpu();if(start+.01>=qo||!small())G;qf=best;
if(!Cup::cover(R))G;F states=1;for(F i=0;i<Cup::q;++i)states*=Cup::size[i]+1;
F rad=states<(qo-start)*25.e6?n:min(n,radius);F miss=0;for(F i=0;i<20&&miss<2&&cpu()+.005<qo;++i){Plan out;
I gain=solve(rad,out,qo-.003);if(why)qk;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.ql()>qi+1.e-13){I old=qi;qf=out;retain();++wins;miss=0;
saved+=100.*(exp(qi)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)qk;rad=min(n,rad*2);++miss;}}
spent=cpu()-start;}}Y Alt{
F cc[N],co[N],si[N],u[N],v[N],pos[N],diff[N],which[N];
F rounds=0,saved=0;
Plan archive[8];
I spent=0.;ll words=0,one=0,two=0,other=0,checks=0,legal2=0,strict=0;
I cutoffs[]={.06,.16,.28,.43,.58,.73,.84,.96};
qe ok(X Plan&a){
F at[N]={};
for(F i=1;i<=n;++i){
F x=a.a[i];
if(x<1||x>n||at[x]||i<V[x].l||i>V[x].r)G R;
for(F y:V[x].pre)if(!at[y])G R;
at[x]=i;
}
G true;
}
I score(F g,F e,ll c){G(g==0&&n>1?-60.:log((I)max(1,g)))-invB*c-.000002*e;}
qg take(Plan&p){
p.assess();++checks;
if(p.c<=B&&p.ql()>qi+1e-13&&ok(p)){best=p;qi=p.ql();++strict;}
}
qg record(I phase){
if(saved>=8||phase<cutoffs[saved])G;
archive[saved++]=best;
}
qn F maxWord=57;
struct Word{I price;F x,len,phase;};
qe higher(X Word&a,X Word&b){
if(a.price!=b.price)G a.price>b.price;
if(a.x!=b.x)G a.x<b.x;
G a.len<b.len;
}
qe adjacent(F x,F y){
G x!=y&&(!x||!y||(!anc[x][y]&&max(V[x].l,V[y].l-1)<=min(V[x].r,V[y].r-1)));
}
qg evaluate(X F*s,I stop){
F nc=0;fill(which,which+n+1,-1);
F len[3]={};
for(F i=0;i<=n;++i)if(which[i]<0){
if(nc>=2){++other;G;}
F at=i;
do{which[at]=nc;pos[at]=len[nc];co[len[nc]++]=at;at=s[at];}qb(at!=i);
copy_n(co,len[nc],nc==0?u:v);++nc;
}
if(nc==1){
++one;
Plan p;copy_n(u,n+1,p.a);take(p);G;
}
++two;
F k=len[0]-1,l=len[1];
fill(diff,diff+l+1,0);
F lo=0,hi=k;
qm forbid=[&](F a,F b){
if(a<=b){++diff[a];--diff[b+1];}
};
for(F x=1;x<=n;++x){
X F xp=pos[x];
if(which[x]==0)for(F y:V[x].pre){
if(which[y]==0){if(pos[y]>=xp)G;}
else hi=min(hi,xp-1);
}
else for(F y:V[x].pre){
if(which[y]==0)lo=max(lo,pos[y]);
else{X F yp=pos[y];
if(yp<xp)forbid(yp+1,xp);
else{forbid(0,xp);forbid(yp+1,l-1);}
}
}
}
if(lo>hi)G;
F lb=k,hb=0;
for(F i=1;i<=k;++i){
F x=u[i];if(i<V[x].l||i>V[x].r)lb=min(lb,i-1);
if(i+l<V[x].l||i+l>V[x].r)hb=max(hb,i);
}
lo=max(lo,hb);hi=min(hi,lb);if(lo>hi)G;
ll O[N]={},P[N]={};
ll cost1=Cbase,cost2=0,o2=0,p2=0;
Edge base{Q,0},ring{0,0};
for(F i=1;i<=k;++i){
X F x=u[i];cost1+=O[i-1]*V[x].p;
O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;
base=base+E[u[i-1]][x];
}
u[k+1]=0;
for(F i=0;i<l;++i){
X F x=v[i];cost2+=o2*V[x].p;o2+=V[x].o;p2+=V[x].p;ring=ring+E[x][s[x]];
}

F vmax[2*N],vmin[2*N],h1=0,t1=0,h2=0,t2=0;
qm lower=[&](F t){G V[v[t%l]].l-t;};
qm upper=[&](F t){G V[v[t%l]].r-t;};
qm put=[&](F q){
qb(t1>h1&&lower(vmax[t1-1])<=lower(q))--t1;
qb(t2>h2&&upper(vmin[t2-1])>=upper(q))--t2;
vmax[t1++]=q;vmin[t2++]=q;
};
for(F i=0;i<l;++i)put(i);
F dt=0,bi=-1,bj=-1;I good=qi+1e-13;
for(F t=0;t<l;++t){
if(!(t&7)&&cpu()>=stop)qk;
X F x=v[t],y=v[t?t-1:l-1];dt+=diff[t];
if(dt==0){
X F a=max(lo,lower(vmax[h1])+t-1),b=min(hi,upper(vmin[h2])+t-1);
X Edge add=base+ring-E[y][x];
for(F j=a;j<=b;++j){
X ll fee=cost1+cost2+O[j]*p2+o2*(P[k]-P[j]);
if(fee>B)J;
++legal2;
X Edge g=add-E[u[j]][u[j+1]]+E[u[j]][x]+E[y][u[j+1]];
X I rank=score(g.g,g.e,fee);
if(rank>good){good=rank;bi=t;bj=j;}
}
}
cost2+=(o2-V[x].o)*V[x].p-ll(V[x].o)*(p2-V[x].p);
if(vmax[h1]==t)++h1;if(vmin[h2]==t)++h2;
put(t+l);
}
if(bi>=0){
Plan p;copy_n(u+1,bj,p.a+1);
for(F t=0;t<l;++t)p.a[bj+1+t]=v[(bi+t)%l];
copy_n(u+bj+1,k-bj,p.a+bj+l+1);
take(p);
}
}
qg combine(X Plan&a,X Plan&b,I stop){
F an[N],bn[N],ap[N],f[N],sz[N]={},q[N],sc[N]={};
qe seen[N]={};qh<F>proper;
for(F i=0;i<=n;++i){
an[a.a[i]]=i<n?a.a[i+1]:0;bn[b.a[i]]=i<n?b.a[i+1]:0;ap[an[a.a[i]]]=a.a[i];
}
F qr=0;
X I rho=.000002*max(1,best.g);X qm val=[&](F x,F y){qm g=E[x][y];G g.g-rho*g.e;};
for(F x=0;x<=n;++x)f[x]=ap[bn[x]],qr+=f[x]!=x;
if(qr<4)G;
qh<Word>hints;F s[N];

for(F x=0;x<=n;++x)if(f[x]!=x&&!seen[x]){
F y=x,h=0;
do{seen[y]=true;q[h++]=y;y=f[y];}qb(y!=x);
if(h>1)proper.push_back(x),sz[x]=h;
if(h<4)J;
for(F j=0;j<h;++j){
if(!(j&7)&&cpu()>=stop)qk;
X F w=q[j];F p=w;
I gain=0.,local=-1e99;Word bestWord{};
for(F d=2;d<=min(maxWord,h-1);++d){
gain+=val(p,bn[p])-val(p,an[p]);p=f[p];
if(d<=2||!adjacent(p,an[w]))J;
I price=gain+val(p,an[w])-val(p,an[p]);
if(price>local){local=price;bestWord={price,w,d,j};}
}
if(bestWord.len)hints.push_back(bestWord);
}
}
if(proper.size()>1){
sort(proper.begin(),proper.qo(),[&](F x,F y){G sz[x]<sz[y];});
for(F x:proper)if(cpu()<stop){
copy_n(an,n+1,s);F p=x;
do{s[p]=bn[p];p=f[p];}qb(p!=x);
evaluate(s,stop);
}
}
sort(hints.begin(),hints.qo(),higher);
F cap=0;
for(X qm&w:hints){
if(cap>=52||cpu()>=stop)qk;
if(sc[w.x])J;sc[w.x]=1;if(w.phase%5==0)sc[f[w.x]]=1;
copy_n(an,n+1,s);F x=w.x;
for(F j=1;j<w.len;++j){s[x]=bn[x];x=f[x];}
s[x]=an[w.x];++words;++cap;evaluate(s,stop);
}
}
qe run(I stop){
X I mark=qi,t0=cpu();++rounds;
if(n<8||!saved)G R;
Plan base=best;
for(F k=saved-1;k>=0&&cpu()<stop;--k){
X I left=stop-cpu();
X I sub=cpu()+left/min(k+1,3);
combine(base,archive[k],sub);
if(k==2&&cpu()+.003<stop)combine(archive[k],base,min(stop,cpu()+.009));
}
spent+=cpu()-t0;
G qi>mark+1e-13;
}
qg report(){
fprintf(stderr,"ALT used %.7f round %d archives %d words %lld 1c %lld 2c %lld multi %lld fullcheck %lld legal2 %lld gains %lld\n",spent,rounds,saved,words,one,two,other,checks,legal2,strict);
}
}

qg chained(I qo){if(cpu()>=qo)G;qf=best;reset();initW();Learn::init();
for(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
I start=cpu(),blockT=heat*M;for(F i=0;i<=n;++i)oldW[qf.a[i]]=W[qf.a[i]][qf.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;I now=start;qb(true){
if((chains&15)==0||qq-stamp>=250000){now=cpu();stamp=qq;}if(now>=qo)G;
I progress=(now-start)/(qo-start);Flux::capture(progress);Alt::record(progress);I ticks[]={.62,.90,.033,.043};F stage=Alt::rounds;
if(stage<2&&progress>=ticks[stage]){
qe won=Alt::run(min(qo-.005,now+ticks[stage+2]));
if(won){qf=best;reset();for(F i=0;i<=n;++i)oldW[qf.a[i]]=W[qf.a[i]][qf.a[i+1]];}
now=cpu();if(now>=qo)G;progress=(now-start)/(qo-start);
}
if(Flux::rounds&&progress>=Flux::late){
Plan current=qf;I old=qi;Loom::run(qo);Flux::final(qo);qf=qi>old+1e-12?best:current;reset();
for(F i=0;i<=n;++i)oldW[qf.a[i]]=W[qf.a[i]][qf.a[i+1]];Flux::rounds=0;now=cpu();if(now>=qo)G;
progress=(now-start)/(qo-start);}Repair r{};r.qj=pick(n+1);F tour=(ctrl&2)?pick(tourMax):3;
for(F j=0;j<tour;++j){F d=pick(n+1);qm w=[](F k){G W[qf.a[k]][qf.a[k+1]];};if(w(d)<w(r.qj))r.qj=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
qc::Book book;copy_n(qc::quota,2,qc::balance);qm forbid=[&](F e){
F x=qf.a[e],y=qf.a[e+1];F*p=&W[x][y];book.mark(*p,-qc::S*(1+qc::now));};
I T=(ctrl&1)?blockT:M*(heat*(1.-progress)+.006*progress);Plan keep,origin=qf;
I orig=qf.ql(),record=qi;I kbest=-1e100;F qr=0;Recourse::Pending reroute{};
Pend::Hold wait{},saved{};qe switched=R,armed=R,had=R,waiting=R,contains=R;
qe visited=R,pickedBackup=R;for(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=M*gumb*(1.-roll*progress)*uni();r.coeff=qf.g*invB;qc::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&qc::balance[0]&&pick(100)<rescueProb){qm p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.qj,r.highest);
if(reroute.valid){using Y Recourse;++offered;I continuation=reroute.paid+max(0.,r.highest);
qe back=continuation+margin*M<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;r.second=-1.e100;++reroute.qa;}
reroute.valid=R;}if(r.highest<-1e10)qk;I qp=qf.ql();F oldSize=book.used;qc::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
qm update=[&](F i){F&w=W[qf.a[i]][qf.a[i+1]];book.post(w);oldW[qf.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.qj=r.next;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qj);I val=qf.ql();Learn::sample(r.qj,val);
if(val>kbest){keep=qf;kbest=val;qr=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&reroute.qa<Recourse::maxBack&&r.highest-r.second<Recourse::spread*M&&k+1<depth){
I paid=(val-qp)*price;if(paid<r.second-Recourse::trigger*M){
reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;reroute.otherPivot=r.alternate;
reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}
if((steps&63)==0||qq-stamp>=250000){now=cpu();stamp=qq;if(now>=qo)qk;}if(ctrl&4){
I residual=(val-orig)*price-min(0,W[qf.a[r.qj]][qf.a[r.qj+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*M+branchTax*T)&&!reroute.valid)qk;}}
book.undo();if(Learn::qa)Learn::finish(Learn::qa>=depth);++attempt;
if(qr&&kbest>orig+T/price*logt[rng()&65535]){qf=keep;if(kbest!=orig){++accepted;turn+=qr;}else++same;
if(qi>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;
qf=origin;}if((ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-I(accepted)/attempt)),.004*M,tmax*M);accepted=attempt=0;}
if((ctrl&8)&&qf.ql()<qi-24.*T/price){qf=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
else rebuild(lo+1,hi);for(F i=lo;i<=hi;++i)oldW[qf.a[i]]=W[qf.a[i]][qf.a[i+1]];}Learn::sync();}}Y Fray{
using Y Flux;F task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;
Mask by[N];struct Pick{ll ql;U hash;F parent,k;}choices[CAP*2];F cutoff(F t,X Mask&rest){F d=t-1;
for(;;){F b=first[t][d],unselected=0;for(F i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
F qa=t-1-(b-slack[b])+unselected;if(qa==slack[b])G b;if(qa<0||qa>=d)G 0;d=qa;}}
qe solve(I qo,F cap,qe backwards,ll ceiling){++passes;Group*active=GA,*next=GB;
Group&root=active[0];root={};F rank[N],l[N],o[N],p[N],freq[N]={};for(F i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];G z?z<0:x<y;});for(F i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(F i=1;i<=n;++i){F x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}for(F i=1;i<=n;++i){F x=task[i];must[i]=0;
for(F j=1;j<i;++j){F y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];X qm&prev=backwards?V[x].suc:V[x].pre;
if(prev.empty())root.ready.set(i);for(F y:prev){
F j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
for(F j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)G R;
for(F t=n;t;--t)for(F d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F qa=1,sz=8;qb(sz<8*cap)sz*=2;live[0].dc=low;for(F t=1;t<=n;++t){if(cpu()>=qo)G R;
F num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(F));qm prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](X Pick&a,X Pick&b){
G a.ql==b.ql?a.hash<b.hash:a.ql<b.ql;});worst=choices[cap].ql;num=cap;memset(ht,0,sz*sizeof(F));
for(F j=0;j<num;++j){F u=choices[j].hash&(sz-1);qb(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(F g=0;g<qa;++g){
if(!(g&63)&&cpu()>=qo)G R;qm&z=active[g];F b=cutoff(t,z.rest);++states;for(F i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];qb(mask){F k=i*64+qd(mask);mask&=mask-1;++arcs;
U a=qp(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)J;U hash=z.hash^token[k];F u=hash&(sz-1);qb(ht[u]){
qm&old=choices[ht[u]-1];if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,sizeof x))qk;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;choices[num-1]={v,hash,g,k};}
else if(v<choices[ht[u]-1].ql)choices[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)G R;
if(num>cap)prune();qa=num;for(F j=0;j<num;++j){qm u=choices[j];F k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.ql;
qm&y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);for(F d=0;d<cnt[k];++d){
F v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}for(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=qf;for(F i=n,h=0;i;--i){F z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)G R;qe seen[N]={};for(F i=1;i<=n;++i){
F x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)G R;for(F y:V[x].pre)if(!seen[y])G R;
seen[x]=true;}qf=q;retain();G true;}qg find(I qo){for(F cap:{128,1024,4096})for(F r=0;r<2;++r){
if(feasible||cpu()>=qo)G;solve(qo,cap,r,cap==128?cheap.c:B);}}}Y Peel{using Y Flux;
qe pilot(X qh<F>&p,F*qp,F*after,I qo,Plan&res){qn F Q=11;
F n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using Y Cup;for(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
for(F j=i+1;j<=n0;j++)if(desc[cheap.a[p[i-1]]][cheap.a[p[j-1]]])target[i][degree[i]++]=j;}
for(F i=n0;i;--i)++stamp,augment(i);for(F i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
for(F i=1;i<=n0;i++)if(!owner[i]){if(q==Q)G R;for(F j=i;j;j=nxt[j]){F y=cheap.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F first[N]={},low[N],high[N];for(F k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
F x=cheap.a[p[k]];low[x]=0;high[x]=n0-1;qb(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
qb(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)G R;F m=band[n0-1],D=0,off[Q][Q];
for(F i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))G R;prod*=l[i]+1;
for(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(F k:p)for(F y=0;y<l[i];y++)if(anc[cheap.a[k]][a[i][y]])need0[cheap.a[k]][i]=y+1;}X ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)G R;F base[Q],span=0;
for(F i=0;i<q;i++)base[i]=span,span+=l[i]+1;qh<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());
ll tilt[N]={};qm pos=[&](F b,F i,F s,F j){G((b*span+base[i]+s)*q+j);};
qm step=[&](F k,F i,F s,F j,F t){F y=a[i][s];qm&x=V[y];
qe fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
G 4000000000LL*fail+ll(o[i][s]+qp[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(F b=0;b<m;b++){
F v=slot[b];F gp=after[v]-after[v+1],go=qp[v+1]-qp[v];for(F i=0;i<q;i++){ll x=0;for(F z=1;z<=l[i];z++){
qm&u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;for(F j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
for(F it=0;it<=rounds;it++){fill(d.begin(),d.qo(),INF);fill(f.begin(),f.qo(),INF);fill(mu.begin(),mu.qo(),INF);
for(F i=1;i<q;i++)for(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(F b=m;b>=0;b--)for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)for(F b=0;b<m;b++)for(F s=0;s<=l[i];s++)for(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=qo)G R;}for(F b=m-1;b>=0;b--){F lim=slot[b]+1;
qh<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){
for(F j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
for(F k=0;k<q;k++)for(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)for(F s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)for(F s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)J;
for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){ll h=INF;
for(F v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)J;ll avg=h+u[base[i]+s]-pref[q*W+lim];
for(F j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];for(F j=0;j<q;j++)if(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))G R;}}}}
qh<ll>().swap(f);qh<ll>().swap(d);qh<ll>cal((n0+1)*D);for(F i=1;i<q;i++)for(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];for(F k=n0-1;k>=0;k--){F b=band[k],hole=slot[b]==k&&b<m;
for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;qm get=[&](F x,F y){
G cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=qo)G R;}struct Item{ll paid;U key;F last,parent;};qh<Item>row={{0,0,0,-1}};
F ht=min(n0+2,19);qh<F>index(1<<ht);qh<pair<ll,F>>heap={{0,0}};F num=0;qb(!heap.empty()){
pop_heap(heap.begin(),heap.qo());qm[f,g]=heap.back();heap.pop_back();if(row[g].last<0)J;
row[g].last=~row[g].last;if(!(++num&255)&&cpu()>=qo)G R;Item qf=row[g];F x[Q],k=0,mass=0;
for(F i=0;i<q;i++)x[i]=qf.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=cheap;
qb(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;G true;}for(F i=0;i<q;i++)if(x[i]<l[i]){
F y=a[i][x[i]];if(!cand[k].has(y))J;qe ok=true;for(F j=0;j<q;j++)if(x[j]<need0[y][j])ok=R;
if(!ok)J;U key=qf.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qb(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=qf.paid+ll(mass+qp[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.size()>=200000){G R;}
index[h]=row.size();row.push_back({1LL<<60,key,0,0});}F id=index[h];qm&u=row[id];if(u.last<0||u.paid<=fee)J;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(F z=1;z<q;z++)for(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.size()>=450000)G R;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.qo());}}G R;}
ll states,arcs;F parts,done;qe leaf(X qh<F>&p,I qo){F m=p.size();if(m<=1)G true;
F rank[N],qp[N],after[N],lo[N],hi[N];Mask all;for(F i=1;i<=n;++i)rank[cheap.a[i]]=i;
for(F i:p)all.set(cheap.a[i]);U hash=0,random=37499816439ULL;for(F j=0;j<m;++j){
F x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(F y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
for(F y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);
lo[x]=l;hi[x]=r;for(F t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}F o=0,w=0;
for(F i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;for(F i=1,t=0;i<=n;++i){F x=cheap.a[i];
if(all.has(x)){qp[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,qp,after,qo,q))goto publish;{
Mask dom[N]={};for(F z:p){F y=cheap.a[z];for(F h:p){F x=cheap.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])J;qe ok=true;
for(F a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=R;qk;}if(!ok)J;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)J;
for(F t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=qo)G R;}
struct State{Mask rest;U h;F head;ll val;};qh<State>a,b;qh<qs>trace;
static F tab[1<<17];F start[N];a.assign(1,State{all,hash,0,0});trace.clear();for(F t=0;t<m;++t){
start[t]=trace.size();if(start[t]>12000000)G R;memset(tab,0,sizeof tab);b.clear();
for(F j=0;j<(F)a.size();++j){if(!(++states&63)&&cpu()>=qo)G R;qm&u=a[j];Mask ready;
for(F z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];qb(f){F y=z*64+qd(f);f&=f-1;
if(!u.rest.intersects(need[y]))ready.set(y);}}for(F z=0;z<8;++z){U f=ready.a[z];qb(f){
F y=z*64+qd(f);f&=f-1;if(ready.intersects(dom[y]))J;++arcs;
ll ql=u.val+ll(u.head+qp[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.h^token[y];
F id=h&131071;qb(tab[id]){qm&v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))qk;
id=(id+1)&131071;}if(!tab[id]){if(b.size()==65536)G R;b.push_back({rest,h,u.head+V[y].o,1LL<<61});
tab[id]=b.size();trace.push_back(0);}F k=tab[id]-1;if(ql<b[k].val)b[k].val=ql,trace[start[t]+k]=(j<<9)|y;}}}
if(b.empty())G R;a.swap(b);}q=cheap;
for(F i=m-1,k=0;i>=0;--i){qs h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();F seen[N]={};for(F i=1;i<=n;++i){F x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)G R;
for(F y:V[x].pre)if(!seen[y])G R;seen[x]=1;}if(q.c<cheap.c){qf=q;retain();}G true;}
qg run(I qo){qh<qh<F>>pending(1);for(F i=1;i<=n;++i)pending[0].push_back(i);
qb(!pending.empty()&&cpu()<qo){qm p=move(pending.back());pending.pop_back();F m=p.size(),a=0,b=0,best=0;
for(F i=0;i<m;++i){F lo=n,hi=0;for(F j=i;j<m;++j){qm&v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])qk;if(j+1<m&&hi>=p[j+1])J;F d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{
++parts;for(F j=0;j<m;++j)cand[j]={};done+=leaf(p,qo);}}}}Y Trim{F dropped=0;qe extra(F x,F y){
G V[x].r<V[y].l||(desc[x]&anc[y]).any();}qg run(){for(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){G extra(x,y);});erase_if(V[x].pre,[&](F y){G extra(y,x);});}}}
F main(){read();cheap.c=1LL<<62;construct(0.);if(n>1){for(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(F i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible){Density::compute();construct(0.,true);
if(!feasible){qf=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);
if(!feasible)Fray::find(LIMIT*.68);}qf=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
if(feasible&&cpu()+.002<LIMIT){Trim::run();qf=best;reset();lists(Q+n*85000.);I fr=.09;
initSpan();I now=cpu();anneal(now,now+(LIMIT-now)*fr,R);chained(LIMIT);}}qm&res=feasible?best:cheap;
#ifdef TRACE_ALT
Alt::report();
#endif

for(F i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
