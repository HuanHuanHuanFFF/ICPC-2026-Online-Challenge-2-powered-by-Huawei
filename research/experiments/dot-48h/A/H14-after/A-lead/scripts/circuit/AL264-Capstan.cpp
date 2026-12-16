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
#define ZA int
#define ZB return
#define ZC double
#define ZD false
#define ZE continue
#define ZF edgeScale
#define ZG Ledger
#define ZH inline
using namespace std;using ll=long long;constexpr ZA N=508;ZC LIMIT=4.52;ZH ZC cpu(){ZB clock()*(1./CLOCKS_PER_SEC);}namespace Input {
char buf[1<<16];ZA x=0,y=0;ZH ZA next(){if(x>=y){x=0;y=(ZA)fread(buf,1,sizeof buf,stdin);if(!y)ZB 0;}ZB buf[x++];}ll read(bool f=ZD){
ZA c=next();while(c<=32&&c)c=next();ll a=0;while(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){ZA k=1000;a*=k;if(c=='.'){c=next();while(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}ZB a;}}uint64_t seed=14536031621304249141ULL;
ZH uint32_t rng(){seed^=seed<<7;seed^=seed>>9;ZB (uint32_t)seed;}ZH ZA pick(ZA n){ZB ZA((uint64_t(rng())*n)>>32);}
ZH ZC uni(){ZB (rng()+.5)*0x1p-32;}struct Edge{ZA g,e;};ZH Edge operator+(Edge a, Edge b){ZB {a.g+b.g,a.e+b.e};}
ZH Edge operator-(Edge a, Edge b){ZB {a.g-b.g,a.e-b.e};}struct Node{ZA l,r,o,p;vector<ZA> pre,suc;};ZA n,m;ll B,Cbase;ZC invB;
Node V[N];ZA Q; Edge E[N][N];ZA top[N],nt;bitset<N> anc[N],desc[N];ZA dl[N];struct Plan {ZA a[N]={};ll c=0; ZA g=0,e=0;void assess(){
c=Cbase;g=Q;e=0;ll o=0;for(ZA i=1;i<=n;++i){ZA x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
ZC value()const{ZB (g==0&&n>1?-60.:log((ZC)max(g,1)))-c*invB-.000002*e;}} cur,best,cheap;ZC bestVal=-1e60;bool feasible=ZD;void read(){
using Input::read;n=read();ll L=read(); B=read();invB=1./B;for(ZA i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
for(ZA i=1;i<=n;++i)for(ZA j=1;j<=n;++j)E[i][j].g=read(1);for(ZA i=1;i<=n;++i)for(ZA j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(ZA i=1;i<=m;++i){ZA u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}ZA cnt[N];
for(ZA i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(ZA)V[i].pre.size()))top[nt++]=i;}for(ZA i=0;i<n;++i){
ZA x=top[i];V[x].l=max(V[x].l,1+(ZA)anc[x].count());for(ZA y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
for(ZA i=n-1;i>=0;--i){ZA x=top[i];V[x].r=min(V[x].r,n-(ZA)desc[x].count());for(ZA y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}
++dl[V[x].r];}}void retain(){if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){ZC v=cur.value();if(v>bestVal){feasible=true;best=cur;bestVal=v;}}}namespace Density {
struct Arc{ZA u,rev;ll flow;};struct Cut{vector<Arc> adj[N+2];ZA lev[N+2],pos[N+2],q[N+2];static constexpr ZA S=0,T=N;void add(ZA x,ZA y,ll cap){
adj[x].push_back({y,ZA(adj[y].size()),cap});adj[y].push_back({x,ZA(adj[x].size())-1,0});}bool bfs(){memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;ZA h=0,t=1;while(h<t){
ZA x=q[h++];for(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}ZB lev[T];}ll push(ZA x,ll cap){if(x==T)ZB cap;
for(ZA& k=pos[x];k<(ZA)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){ll z=push(a.u,min(cap,a.flow));
if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;ZB z;}}}lev[x]=0;ZB 0;}void run(){while(bfs()){memset(pos,0,sizeof pos);while(push(S,1LL<<60)>0){}}}};
Cut net;ZA mark[N],version;ZC pr[N];void split(const vector<ZA>& s){ll O=0,P=0;++version;for(ZA x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();
if(s.size()>1){net.adj[0].clear();net.adj[N].clear();for(ZA x:s){ll z=V[x].p*O-V[x].o*P;if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);
for(ZA y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}net.run();vector<ZA> a,b;for(ZA x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);ZB;}}ZC f=5.*P/(O+5.*P);for(ZA x:s)pr[x]=f;}
void compute(){vector<ZA> all(n);iota(all.begin(),all.end(),1);split(all);}}bool tile(ZA l,ZA r,ZC end){ZA k=r-l+1;if(k<2||k>20)ZB ZD;
ZA id[N]={},pr[21]={},ok[21]={};ZA a[21];for(ZA i=0;i<k;++i){ZA x=cur.a[l+i];a[i]=x;id[x]=1<<i;}for(ZA i=0;i<k;++i){ZA x=a[i];for(ZA y:V[x].pre)pr[i]|=id[y];
for(ZA j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}const ZA L=1<<k;constexpr ll inf=1LL<<61;
static ll f[1<<20];static ZA poff[1<<20];static unsigned char from[1<<20];fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(ZA s=0;s<L-1;++s)if(f[s]!=inf){
if((s&8191)==0&&cpu()>end)ZB ZD;ZA v=ok[__builtin_popcount(s)]&~s;while(v){ZA j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)ZE;ZA t=s|(1<<j);Node& h=V[a[j]];
ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}if(f[L-1]==inf)ZB ZD;ZA z=L-1;
for(ZA i=r;i>=l;--i){ZA j=from[z];z^=1<<j;cur.a[i]=a[j];}ZB true;}void tiled(ZC end){ZA rmax=0,l=1;for(ZA i=1;i<=n&&cpu()<end;++i){
rmax=max(rmax,V[cur.a[i]].r);if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}namespace Block {using Bits=bitset<N>;using U=uint64_t;struct Lot{
U free[8]{},live=0;ZA next[N],prev[N],high=0,cursor=0,rank=0;void open(){next[0]=1;for(ZA t=1;t<=n;++t){next[t]=t+1;prev[t]=t-1;
ZA q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}void put(ZA x){ZA q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));
if(!mask){high=n+1;ZB;}q=__builtin_ctzll(mask);bits=free[q];}ZA j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;high=max(high,j);
if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}ZA start(ZA d){if(d<=0)ZB 1;while(rank<d)++rank,cursor=next[cursor];
while(rank>d)--rank,cursor=prev[cursor];ZB cursor+1;}};Bits support(const ZA* jobs,ZA k){if(k<1||k>n)ZB {};ZA l=1,r=n+1-k;Bits pin,pre,post;
for(ZA i=0;i<k;++i){ZA x=jobs[i];if(pin[x]||pre[x])ZB {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)ZB {};pin.set(x);pre|=anc[x];post|=desc[x];}
pre&=~pin;post&=~pin;if((pre&post).any())ZB {};ZA head[N]{},link[N]{};for(ZA i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);
ZA d=pre[i]?1:V[i].r;link[i]=head[d];head[d]=i;}if(l>r)ZB {};Lot p;p.open();ZA m=0,delta[N]{};for(ZA b=1;b<=n;++b){
for(ZA j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}ZA h=b-k+1;if(!m||p.high<h)ZE;ZA lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);
++delta[lo];--delta[hi+1];}Bits ans;for(ZA t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}ZB ans;}}namespace Frame {constexpr ZA K=20;using U=unsigned;
ZA left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];ll states,arcs,cuts;ZA width;bool tighten(ZC end){for(ZA i=1;i<=n;++i){
if(!(i&31)&&cpu()>end)ZB ZD;auto support=Block::support(&i,1);if(support.none())ZB ZD;ZA a=1,b=n;while(!support[a])++a;while(!support[b])--b;
left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(ZA i=1;i<=n;++i){V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}ZB true;}ll tab[K][2][1024];
ZH ll at(ZA s,ZA c,ZA j){ZB regret[order[s][c]][order[s][j]];}bool solve(ZC end){width=0;ZA id[N]={},base[N]={},used=0;
fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);for(ZA t=1;t<=n;++t){for(ZA x=1;x<=n;++x)if(V[x].l==t){ZA h=__builtin_ctz(~U(used));if(h==K){width=K+1;ZB ZD;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(ZA j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}slot[t]=used;used^=drop[t];}if(cpu()>end||!width)ZB ZD;
ll lower=Cbase;for(ZA i=1;i<=n;++i)for(ZA j=1;j<i;++j){ZA u=V[i].o*V[j].p,v=V[j].o*V[i].p;
ZA best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}
if(lower>B)ZB ZD;const ZA size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;ZA frequency[K+1]={},total=0,done=0;vector<ZA> key(size);
for(ZA j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;for(ZA t=1;t<=n;++t){done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}
if(cpu()>end)ZB ZD;constexpr ll inf=1LL<<61;vector<unsigned char> history(total);vector<ll> cost[]={vector<ll>(size,inf),vector<ll>(size,inf)};
vector<ZA> live[2];cost[0][0]=lower;live[0].push_back(0);for(ZA t=1;t<=n;++t){if(cpu()>end)ZB ZD;ZA a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];
for(ZA h=0;h<width;++h)if(slot[t]>>h&1){ZA x=order[t][h],q=0;for(ZA y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;
for(ZA j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];constant[h]=z;for(ZA j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(ZA j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}for(ZA s:live[a]){if(!(++states&8191)&&cpu()>end)ZB ZD;
ll value=cost[a][s];cost[a][s]=inf;ZA choices=slot[t]&~s,must=choices&drop[t];if(must){if(must&(must-1))ZE;choices=must;}while(choices){
ZA h=__builtin_ctz(choices);choices&=choices-1;if(pred[t][h]&~s)ZE;ZA next=(s|(1<<h))&~drop[t];++arcs;
ll v=value+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;ZE;}if(v>=cost[b][next])ZE;if(cost[b][next]==inf)live[b].push_back(next);
cost[b][next]=v;history[base[t]+key[next]]=h;}}if(live[b].empty())ZB ZD;}Plan q=cur;ZA s=0;for(ZA i=n;i;--i){ZA h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)ZB ZD;ZA rank[N]={};for(ZA i=1;i<=n;++i){
ZA x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)ZB ZD;for(ZA y:V[x].pre)if(!rank[y])ZB ZD;rank[x]=i;}cur=q;retain();ZB true;}
void rescue(ZC end){if(!tighten(end))ZB;cur=cheap;tiled(end);if(!feasible)solve(end);}}ZC priority[N];void construct(ZC noise,bool iso=ZD){
ZA cnt[N],rem[N]={};ZC pri[N];ll O[N],P[N];for(ZA i=n-1;i>=0;--i){ZA x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](ZA i,ZA j){ZB O[i]*P[j]<O[j]*P[i];});for(ZA y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}for(ZA t=1;t<=n;++t){ZA limit=t,q=0;
while(limit<n&&(q+=rem[limit])<limit-t+1)++limit;ZC key=-1.e80;ZA x=0;for(ZA j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(ZA y:V[x].suc)--cnt[y];}cur.assess(); retain();}ZA ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];ZA sl[N],sr[N];
Edge lost[N];ZA tmp[N];ZH ZA le(ZA x){ZA v=leftEnd[x];if(v)ZB v;v=V[x].l;for(ZA y:V[x].pre)v=max(v,ix[y]+1);ZB leftEnd[x]=v;}ZH ZA ri(ZA x){
ZA v=rightEnd[x];if(v)ZB v;v=V[x].r;for(ZA y:V[x].suc)v=min(v,ix[y]-1);ZB rightEnd[x]=v;}ZH void rebuild(ZA l,ZA r,bool reset=ZD){ZA* a=cur.a;
for(ZA i=l;i<=r;++i){ZA x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){for(ZA u:h.pre)rightEnd[u]=0;for(ZA u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}void reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}ZH bool shift(ZA b,ZA c,ZA d){if(!d)ZB true;
ZA* z=d>0?sr:sl;ZA h=abs(d);for(ZA j=b+1;j<=c;++j)if(z[j]<h)ZB ZD;ZB true;}ZH bool fwd(ZA a,ZA b,ZA d){if(b==a+1)ZB ri(cur.a[b])>=d;
for(ZA i=b;i>a;--i){if(sr[i]<d-b)ZB ZD;for(ZA j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)ZB ZD;}ZB true;}ZH bool rev(ZA a,ZA c,ZA d){
if(c+1==d)ZB le(cur.a[d])<=a+1;for(ZA i=c+1;i<=d;++i){if(sl[i]<c-a)ZB ZD;for(ZA j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)ZB ZD;}ZB true;}
struct Move {ZA a,b,c,d;ll dc;Edge dx;ZH bool ok() const {if(b==c){if(b-a<=d-c)ZB fwd(a,b,d)&&shift(c,d,a-b);ZB rev(a,c,d)&&shift(a,b,d-c);}
ZB fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}ZH void eval(){ZA* p=cur.a;if(b==c){dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}ZH void apply(){ZA* p=cur.a;ZA x=b-a,y=c-b,z=d-c;if(!y){
if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}
}else if(x==z){for(ZA i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){ZA u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;
for(ZA k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);}else rebuild(a+1,d);}};ZC ZF=1;ZA topK[N],nbr[N][N];void lists(ZC price){
ZC s=0,s2=0;ZA count=0;for(ZA i=1;i<=n;++i){auto h=[&](ZA j){ZB E[i][j].g-price*.000002*E[i][j].e;};ZA t=0;
for(ZA j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){if(desc[i][j]&&(desc[i]&anc[j]).any()) ZE;
nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++count;}sort(nbr[i],nbr[i]+t,[&](ZA x,ZA y){ZB h(x)>h(y);});topK[i]=t;}
if(count)ZF=max(50.,sqrt(max(0.,s2/count-(s/count)*(s/count))));}ZH ZA span(ZA h){ZA t=rng()&7;if(t<2)ZB h;if(t<5)ZB min(h,12);
if(t==5)ZB min(h,4);ZB 1+pick(h);}ZH ZA length(){ZB 1+__builtin_ctz((rng()&0x3fff)|0x4000);}ZH bool suggest(Move& u,ZA kind){
ZA i=1+pick(n),x=cur.a[i];if(kind<4){bool dir=rng()&1;ZA h=dir?ri(x)-i:i-le(x);if(h<1)ZB ZD;ZA j=1+pick(span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}
else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)ZB ZD;ZA j=i+1+pick(span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{ZA l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)ZB ZD;
u.b=u.a+l;u.c=u.d-r;}}else{ZA k=topK[x];if(!k)ZB ZD;ZA v=nbr[x][pick(min(k,8+pick(48)))];ZA j=ix[v];if(i+1==j)ZB ZD;ZA t=length();if(i+1<j){
if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}ZB true;}
ll tries=0,legal=0,applied=0;ZC logt[65536];void anneal(ZC start,ZC stop,bool cost){if(!(stop>start))ZB;ZC initial=cost?2.5e8:ZF*.65;
ZC terminal=cost?4e4:ZF*.038;for(ZA batch=0;;++batch){ZC f=(cpu()-start)/(stop-start);if(!(f<1.))break;ZC T=initial*pow(terminal/initial,f);
for(ZA k=0;k<4096;++k){Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())ZE;++legal;v.eval();if(!cost&&cur.c+v.dc>B)ZE;
ZC diff=cost?-ZC(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);if(diff<0&&diff<T*logt[rng()&65535])ZE;v.apply();++applied;retain();
if(cost&&feasible)ZB;}}}alignas(64) ZA W[N][N],oldW[N];ZC price;namespace Cone {void calc();}void initW(bool first=true){if(first)price=max(cur.g,1);
ZA u[N]={},v[N]={};static bool good[N][N];for(ZA x=1;x<=n;++x)for(ZA t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
for(ZA x=0;x<=n;++x)for(ZA y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);if(first)Cone::calc();for(ZA it=0;it<3;++it){for(ZA x=1;x<=n;++x){
ZA a[N],t=0;for(ZA y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];if(t){ZA h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<ZA>());u[x]=a[h];}}for(ZA y=1;y<=n;++y){
ZA a[N],t=0;for(ZA x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];if(t){ZA h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<ZA>());v[y]=a[h];}}}
u[0]=-accumulate(v+1,v+n+1,0)/n;v[0]=-accumulate(u+1,u+n+1,0)/n;for(ZA x=0;x<=n;++x)for(ZA y=0;y<=n;++y)W[x][y]-=u[x]+v[y];}alignas(64) float noise[8192];
ZH ZC jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);ZB noise[j];}long long chains,steps,imps,scanned;
ZA spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
void initSpan(){for(ZA h=0;h<=10;++h)for(ZA x=1;x<=n;++x) spanCap[h][x]=h==10?n:min(n,2+ZA(maxspan*(.22+h*.17)/x));}ZA arcMode=1,arcGate=645,arcHistory=0,arcExact=5;
ZC arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;struct Arm {ZA floor[N],next[N],mid[N],ok[N];} armF,armR;namespace Pend {
ZA mode=7,span=99,capacity=3;ZC weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{ZA count=0,x[3],y[3];
ZA pos(ZA j=0)const{ZB j>=count?-1:ix[x[j]];}ZA debt(ZA j=0)const{ZB j>=count?0:max(0,-W[x[j]][y[j]]);}ZC rebate()const{
auto v=[&](ZA i){ZB clamp(debt(i)-minimum*ZF,0.,ceiling*ZF);};ZB weight*v(0);}bool apply(const Move& q,ZA& p){ZA* a=cur.a;ZA r[7],m=0,prev=-1;
auto key=[&](ZA j){ZB oldW[a[j]];};for(ZA i=0;i<count;++i){ZA z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else ++cut;}
bool changed=prev>=0&&key(prev)+margin*ZF<min(0,key(p));if(changed){++promoted;p=prev;}r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;
count=0;for(ZA i=0;i<m;++i){ZA z=r[i],v=key(z);if(z==p||v>= -minimum*ZF)ZE;ZA j=count;if(j==capacity&&oldW[x[j-1]]<=v)ZE;
if(j==capacity)--j;else ++count;while(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;}ZB changed;}};}namespace ZG {
constexpr ZA S=1<<23;ZA now,quota[2]={51,51},balance[2];ZC toll[2]={.30,.08};ZH ZA code(ZA x){ZB (S/2-x)>>23;}ZH ZA age(ZA i){ZB i!=now;}
ZH ZA lift(ZA& a,ZA& b,ZA& c,ZA& d,ZA m){ZA r=code(m),slot=age(r);if(!balance[slot])ZB -1;if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;
else d+=r*S;ZB slot;}struct Entry{ZA *where,before;};struct Book{Entry a[512];ZA used=0;void mark(ZA& x,ZA d){a[used++]={&x,x};x+=d;}void undo(ZA b=0){
while(used>b){auto [p,v]=a[--used];*p=v;}}void post(ZA& x){if(x< -S/2){ZA r=code(x),k=age(r);mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {ZA f[3],g[3],owed;
ZC extra=0.,discount=0.,low,cap;bool active;void prepare(const Pend::Hold& wait,bool two,ZA k=0){
owed=wait.count;for(ZA i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);
discount=two?Pend::weight:0.;low=Pend::minimum*ZF;cap=Pend::ceiling*ZF;extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
ZH ZC add(ZA a,ZA b,ZA c,ZA d,ZA x,ZA y,ZA z,ZA t=0){ZA prev[2]={},s=0;for(ZA i=0;i<owed&&s<2;++i){ZA h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];
}ZA j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));ZA one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);ZA p=max({two,min(prev[0],one),prev[1]});
ZB beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}ZA pivot; ZC beta,temp,coeff;ZC highest,second;Move move,backup;ZA next,alternate;
ZH void offer(ZC h,ZA a,ZA b,ZA c,ZA d,ZA nx){if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;
}else{second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}template<bool reverse>ZH void tryIt(ZA a,ZA b,ZA d){++scanned;ZA* p=cur.a;
ZA x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];ZA weak=min(x,min(y,z)),paid=-1;if(weak< -ZG::S/2){ZA zero=0;paid=ZG::lift(x,y,z,zero,weak);
weak=min(x,min(y,z));if(paid<0||weak< -ZG::S/2)ZB;}ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(cur.c+dc>B)ZB;
ZC h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();if(paid>=0)h-=ZG::toll[paid]*ZF;
if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<bool reverse>ZH void doSwap(ZA i,ZA j){
++scanned;ZA* p=cur.a;ZA x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];ZA z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];ZA weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -ZG::S/2){
paid=ZG::lift(x,y,z,t,weak);weak=min(min(x,y),min(z,t));if(paid<0||weak< -ZG::S/2)ZB;}ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)ZB;
ZC h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();if(paid>=0)h-=ZG::toll[paid]*ZF;
if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<ZA side>ZH ZA flank(Arm& f,const ZA *limit,ZA tau){const ZA x=side>0?pivot:n-pivot,last=n-x;ZA *p=cur.a;ZA room[N],block[N],stack[N],in[N];
ZA troom=n,flat=n,mid=n;for(ZA t=1;t<=last;++t){ZA i=x+t,j=side>0?i:n+1-i;ZA a=side>0?i:n-i,b=pivot;ZA tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];
ZA head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;ZA left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);ZA z=left;for(ZA y:(side>0?V[p[j]].pre:V[p[j]].suc)){ZA s=(side>0?ix[y]:n+1-ix[y])-x;
if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;if(side<0)f.mid[t]=min(mid,flat);}ZA top=0,take=last+1,next=last+1,count=0;ZA follow[N];
for(ZA t=last;t>=1;--t){f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;for(ZA t=last-1;t>=1;--t){if(block[t+1]<t)stack[top++]=t+1;
while(top&&block[stack[top-1]]>=t)--top;ZA end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);count+=end-t;if(f.ok[t]){
if(side>0)for(ZA u=t+1;u<=end;++u)tryIt<ZD>(pivot,pivot+t,pivot+u);else for(ZA u=t+1;u<=end;++u)tryIt<true>(pivot-u,pivot-t,pivot);}else{
if(side>0)for(ZA u=follow[t];u<=end;u=follow[u])tryIt<ZD>(pivot,pivot+t,pivot+u);else for(ZA u=follow[t];u<=end;u=follow[u])tryIt<true>(pivot-u,pivot-t,pivot);}}
ZB count;}ZH void filtered(const ZA* limit){ZA tau=ZA(-ZF*(arcMin+uni()*(arcMax-arcMin)));++arcCalls;ll before=scanned;
ZA count=flank<1>(armF,limit,tau); count+=flank<-1>(armR,limit,tau);ZA cap=n-pivot;for(ZA t=1;t<=pivot;++t){cap=min(cap,armR.mid[t]);
while(cap&&armF.floor[cap]<t)--cap;if(!cap)break;ZA end=min(limit[t],cap);count+=end;if(armR.ok[t]){for(ZA u=1;u<=end;++u)tryIt<ZD>(pivot-t,pivot,pivot+u);}
else for(ZA u=armF.next[0];u<=end;u=armF.next[u])tryIt<ZD>(pivot-t,pivot,pivot+u);}arcHistory=(arcHistory*15+count)/16;arcPairs+=scanned-before;arcWould+=count;}
void scan(){second=highest=-1e100;const ZA* limit=spanCap[pick(1000)<full?10:pick(10)];const ZA x=pivot;ZA* p=cur.a;if(pick(100)<swapprob){
for(ZA i=max(1,x);i<=min(x+1,n);++i){ZA l=le(p[i]),r=ri(p[i]);for(ZA j=l;j<=r;++j){if(j<i-1){if(ri(p[j])<i)ZE;doSwap<true>(j,i);}
if(j>i+1){if(le(p[j])>i)ZE;doSwap<ZD>(i,j);}}}}if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);ZB;}ll from=scanned;
ZA cap=n;for(ZA b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)break;ZA end=min(b+min(cap,limit[b-x]),n);if(le(p[b+1])>x+1)ZE;tryIt<ZD>(x,b,b+1);
for(ZA d=b+2;d<=end;++d){if(sl[d]<b-x)break;bool bad=ZD;for(ZA j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;break;}if(bad)break;tryIt<ZD>(x,b,d);}}cap=n;
for(ZA b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)break;ZA beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)ZE;tryIt<true>(b-1,b,x);for(ZA a=b-2;a>=beg;--a){
if(sr[a+1]<x-b)break;bool bad=ZD;for(ZA j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;break;}if(bad)break;tryIt<true>(a,b,x);}}cap=n;for(ZA a=x-1;a>=0;--a){
cap=min(cap,sr[a+1]);for(ZA j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)break;ZA end=min(n,x+min(cap,limit[x-a]));for(ZA d=x+1;d<=end;++d){
if(sl[d]<x-a)break;tryIt<ZD>(a,x,d);}}arcHistory=(15*arcHistory+ZA(scanned-from))/16;}};ZA widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;ZA rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;template<ZA D>bool cross(Repair& f,const Move* rescue=nullptr){
const ZA x=D>0?f.pivot:n-f.pivot;ZA *p=cur.a;auto slot=[](ZA i){ZB D>0?i:n+1-i;};auto node=[&](ZA i){ZB p[slot(i)];};
auto price=[&](ZA i,ZA j){ZB D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};auto rm=[](ZA i){ZB D>0?sr[i]:sl[n+1-i];};
auto lm=[](ZA i){ZB D>0?sl[i]:sr[n+1-i];};struct Chord {ZA a,c,v,w;ZC key;};Chord list[10];ZA count=0;auto top=[&](ZA a,ZA c){if(!rm(a+1))ZB;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)ZB;ZA v=price(a,c),w=price(c,a);if(rescue){ZA weak=min(v,w);
if(weak>= -ZG::S/2||ZG::code(weak)!=ZG::now||!ZG::balance[0])ZB;weak==v?v+=ZG::now*ZG::S:w+=ZG::now*ZG::S;
if(min(v,w)< -ZG::S/2)ZB;list[count++]={a,c,v,w,0.};ZB;}if(min(v,w)< -ZG::S/2)ZB;
ZC key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();if(count==topChord&&key<=list[count-1].key)ZB;ZA idx=count<topChord?count++:count-1;
while(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;ZA h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};
for(ZA j=0;j<3;++j)for(ZA k=j+1;k<3;++k){ZA a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
for(ZA c=x+2;c<n;++c)top(x,c);for(ZA a=0;a<x-1;++a)top(a,x);}ZA ml[N],mr[N];bool won=ZD;for(ZA u=0;u<count;++u){++chordReps;auto [a,c,v,w,ignore]=list[u];
ZA len=c-a,umax=a,hi=c;for(ZA d=c+1;d<=min(n,c+widthChord);++d){if(lm(d)<len)break;bool bad=ZD;if(d>c+1)for(ZA y:(D>0?V[node(d)].pre:V[node(d)].suc)){
ZA t=slot(ix[y]);if(t>a&&t<=c){bad=true;break;}}if(bad)break;hi=d;}if(hi==c)ZE;ml[c]=mr[c]=n;
for(ZA i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}ZA lim=n;ZA ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];ZA px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(ZA b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)break;for(ZA y:(D>0?V[node(b)].suc:V[node(b)].pre)){ZA t=slot(ix[y]);if(t<=c)umax=max(umax,t);}
if(umax>b)ZE;ZA end=min({hi,b+lim,b+len+mr[b]});for(ZA d=max(c+1,b+len-ml[b]);d<=end;++d){if(b==a+1&&d==c+1)ZE;++chordPairs;rpairs+=rescue!=nullptr;
ZA oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];ZA py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py);if(cur.c+dc>B)ZE;ZA m=price(b,d),t=price(d,b);
ZA weak=min(min(v,w),min(m,t));if(weak< -ZG::S/2)ZE;
ZC z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();if(rescue){++rok;z-=ZG::toll[0]*ZF;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}
else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}ZA where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;
ZB won;}namespace Learn {ZC out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{ZA x,y,w;ZC value;};Note notes[128];ZA count=0,every=2100,last=0;
ZA prior[N][N],blend=1;ZC rho=.039,seen=.1,debt=.25,ridge=.03;void init(){for(ZA i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}void sample(ZA k,ZC value){
ZA x=cur.a[k],y=cur.a[k+1];notes[count++]={x,y,prior[x][y],value};}void finish(bool truncated){ZC future=notes[count-1].value;for(ZA i=count-1;i>=0;--i){
auto [x,y,w,value]=notes[i];if(i+1<count||!truncated){ZC gap=(future-value)*price;ZC estimate=(-w+out[x]+in[y]);if(estimate>seen*ZF){
ZC e=clamp(gap-estimate,-ZF,ZF);++samples;err+=abs(e);out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*ZF,debt*ZF);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*ZF,debt*ZF);}}future=max(future,value);}count=0;}void sync(){if(steps-last<every)ZB;
++refreshed;last=steps;ZA x[N],y[N];for(ZA i=0;i<=n;++i)x[i]=ZA(out[i]),y[i]=ZA(in[i]);for(ZA i=0;i<=n;++i)for(ZA j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
ZA* p=cur.a;for(ZA i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}namespace Flux {constexpr ZA CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
void set(ZA i){a[i>>6]|=U(1)<<(i&63);}void del(ZA i){a[i>>6]&=~(U(1)<<(i&63));}bool has(ZA i)const{ZB (a[i>>6]>>(i&63))&1;}bool intersects(const Mask& b)const{
U v=0;for(ZA j=0;j<8;++j)v|=a[j]&b.a[j];ZB v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;ZA d,head,alt;bool anchor;};struct Label{
ll dc;ZC val;float rank;ZA prev,group,k,next;};Group GA[CAP],GB[CAP];Label pool[ITEM],live[CAP];ZA links[N][CAP],slot[HASH],items,groups;
Mask need[N],release[N],due[N],cand[N];ZA succ[N][N],cnt[N];U token[N],op[N],table[64][256];
ZC w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;bool rev;ZA rounds=7,sequence=0;ZC mobility=0,freedom=89;ZC used=0.,late=.862;
ZA beam=640,radius=120,limit=12,preserve=1;ZH ZA rk(ZA x){ZB rev&&x?n+1-x:x;}ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;ZC tangent,gain;
Plan parent;ZA atB[N],rankB[N],preB[N],sucB[N];bool weighted=ZD;ZC share=.285,shift=0.,bval[N];void alternate(){shift=0.;for(ZA t=1;t<=n;++t){
ZA x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}sucB[atB[n]]=0;for(ZA i=0;i<=n;++i){ZC v=max(mean,w[i][sucB[i]]);
bval[i]=v;shift+=share*(v-arc[i]);}}ZH ZC credit(ZA k,const Mask& r){ZA x=sucB[k];ZC a=k==n||r.has(k+1)?arc[k]:mean;ZC b=!x||r.has(x)?bval[k]:mean;
ZB a+share*(b-a);}ZH ZA diffB(const Group& z,ZA t,ZA k){ZB z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}void prepare(){ZA* p=cur.a;
Group& root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;ZC q=.000002*max(cur.g,1);coef=max(cur.g,1)*invB;mean=0.;U x=1399123439;
for(ZA i=0;i<=n;++i){release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;ZA u=p[rk(i)];op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;
x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(ZA j=0;j<=n;++j){ZA v=p[rk(j)];ZA r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=ZF*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}mean=mean/(n+1)+impair*ZF;alternate();for(ZA i=1;i<=n;++i){
ZA u=p[rk(i)];const Node& h=V[u];due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);const auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);for(ZA v:pred){ZA j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);for(ZA t=2;t<=n;++t)for(ZA q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;for(ZA j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}for(ZA j=0;j<=n/8;++j)for(ZA k=1;k<256;++k){ZA i=j*8+__builtin_ctz(k);
table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}}ZH U before(const Group& g,ZA k){ZA i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
ZB g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}namespace Fare {ZC share=.41,cap=1.25;float future[N][N];
void init(){for(ZA i=1;i<=n;++i){ZA x=cur.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;for(ZA t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(ZA(op[i]))*ZA(op[t+1]>>32)-ll(ZA(op[i]>>32))*ZA(op[t+1]);best=max(best,0LL);}else best=0;future[t][i]=float(share*min(cap*ZF,coef*best));}}}
ZH ZC subtotal(const Group& g,ZA t,ZA first){if(first>t)ZB 0.;ZC q=0.;for(ZA i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));while(bits){q+=future[t][64*i+__builtin_ctzll(bits)];bits&=bits-1;}}ZB q;}}ZH float trim(){
if(items<=beam)ZB -1e30f;nth_element(pool,pool+beam,pool+items,[](const Label& a,const Label& b){ZB a.rank>b.rank;});items=beam;ZB pool[beam].rank;}
bool optimize(ZC end){ZC old=bestVal;prepare();Fare::init();Group* active=GA,*next=GB;for(ZA t=1;t<=n;++t){if(cpu()>=end)ZB ZD;
items=0;float worst=-1e30f;for(ZA g=0;g<groups;++g){if(!(g&255)&&cpu()>=end)ZB ZD;Group& z=active[g];++scans;ZA f=0,mandatory=0;for(ZA i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+__builtin_ctzll(bits);U d=bits&due[t].a[i];if(d){if(mandatory||(d&(d-1))){mandatory=-1;break;}mandatory=i*64+__builtin_ctzll(d);}}
if(mandatory<0)ZE;if(t-f>radius){if(mandatory&&mandatory!=f)ZE;mandatory=f;}ZC fare=Fare::subtotal(z,t,f);ZA d=z.d+z.rest.has(t);auto add=[&](ZA k){
++trials;ZA nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)ZB;U a=before(z,k);ll diff=ll(ZA(op[k]))*ZA(a>>32)-ll(ZA(a))*ZA(op[k]>>32);
ZC val=-1e100;ZA sel=-1;for(ZA h=z.head;h>=0;h=live[h].next){++joined;ZC r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}val-=coef*diff;
if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);ZA b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
ZC env=weighted?nd+share*(bd-nd):ZC(min(nd,bd));float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+ZF*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)ZB;pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};
if(items==ITEM)worst=trim();};if(mandatory){if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{for(ZA i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)ZE;if(gate>-9.){U can=0;for(ZA h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);
bits&=can;}while(bits){ZA k=i*64+__builtin_ctzll(bits);bits&=bits-1;add(k);}}}}if(!items)ZB ZD;trim();survive+=items;if(t==n)break;
memset(slot,0,sizeof slot);groups=0;for(ZA h=0;h<items;++h){auto u=pool[h];ZA k=u.k;links[t][h]=(u.prev<<9)+k;const Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];ZA idx=hash&(HASH-1);while(slot[idx]){auto& old=next[slot[idx]-1];if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))break;idx=(idx+1)&(HASH-1);}
if(!slot[idx]){Group& y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);
for(ZA i=0;i<cnt[k];++i){ZA v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}for(ZA i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}Group& y=next[slot[idx]-1];
u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}++completed;tangent=-1e90;ZA at=-1;
for(ZA i=0;i<items;++i)if(pool[i].val>tangent&&cur.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)ZB ZD;Plan trial=cur;trial.a[rk(n)]=cur.a[rk(pool[at].k)];
for(ZA i=n-1,h=pool[at].prev;i;--i){ZA z=links[i][h];trial.a[rk(i)]=cur.a[rk(z&511)];h=z>>9;}trial.assess();if(trial.value()>bestVal+1e-14){
++wins;best=trial;bestVal=trial.value();gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));}ZB true;}bool recorded=ZD;void capture(ZC progress){
if(!recorded&&progress>=.25){parent=best;recorded=true;}}void final(ZC end){ZC begin=cpu();if(begin+.004>=end)ZB;
cur=best;reset();mobility=0.;if(!recorded)parent=cur;for(ZA i=1;i<=n;++i){ZA x=cur.a[i];mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;
if(mobility>freedom)ZB;ZC stop=begin+(end-begin)*(mobility>53?.55:.92);ZC factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
ZA base=clamp(ZA(beam*factor),64,1800),miss=0;ZC pace=0.;for(ZA i=0;i<rounds;++i){ZC a=cpu(),left=stop-a;if(left<.004||miss>=3)break;rev=(i+sequence)&1;
cur=best;reset();weighted=i>=3;beam=base;if(i>=2){beam=clamp(ZA(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)break;beam=min(beam,ZA(min(3000.,left*.82/pace)));}ZC mark=bestVal;
if(!optimize(stop))break;ZC speed=(cpu()-a)/beam;pace=pace?.4*pace+.6*speed:speed;if(bestVal>mark+1e-14)miss=0;else ++miss;}used+=cpu()-begin;}}namespace Site{
ZC value[N],avg;ZC bonus(ZA t){ZB clamp(.83*value[t],-.65*ZF,.65*ZF);}void note(ZA t,ZC next){
ZC y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);ZC a=clamp(y,-2.*ZF,2.*ZF);avg+=.0017*(a-avg);value[t]+=.116*(a-avg-value[t]);}}
namespace Recourse{ZA mode=1,maxBack=5;ZC margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;struct Pending{
Move original,other;ZA otherPivot,base,count;ZC paid,alt;bool valid;void reverse(ZG::Book& book){book.undo(base);
ZA a=original.a,b=original.b,c=original.c,d=original.d;Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(ZA i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
--Learn::count;}};}ZA ctrl=7;ZC heat=.275,gumb=.067,wide=.94;ZC goal=.47,tmax=.59,targetEnd=.024,cut=.32;
ZC coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;ZA dmin=9,dband=43,cperiod=40,tourMax=3;namespace Cup {constexpr ZA K=4;
ZA owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];ZA q,task[K][N],size[K];bool augment(ZA i){for(ZA k=0;k<degree[i];++k){
ZA j=target[i][k];if(seen[j]==stamp)ZE;if(!owner[j]){owner[j]=i;ZB true;}}for(ZA k=0;k<degree[i];++k){ZA j=target[i][k];if(seen[j]==stamp)ZE;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;ZB true;}}ZB ZD;}bool cover(bool){for(ZA i=1;i<=n;++i){owner[i]=nxt[i]=degree[i]=0;for(ZA j=i+1;j<=n;++j){
ZA x=cur.a[i],y=cur.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}for(ZA i=n;i;--i){++stamp;augment(i);}q=0;
for(ZA i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else ++q;if(q>K||q<2)ZB ZD;q=0;for(ZA i=1;i<=n;++i)if(!owner[i]){size[q]=0;
for(ZA j=i;j;j=nxt[j])task[q][++size[q]]=cur.a[j];++q;}ZB true;}}namespace Mast {constexpr ll inf=1LL<<52;
ZA c[N],r[N],q,l[N],a[N][N],o[N][N],base[N],L[N][N],H[N][N];ll u[N][N*2],f[N][N],d[N][N],toll[N][N];void cover(){
using Cup::nxt;using Cup::owner;using Cup::target;using Cup::degree;for(ZA i=1;i<=n;i++){degree[i]=owner[i]=nxt[i]=0;
for(ZA j=i+1;j<=n;j++)if(desc[top[i-1]][top[j-1]])target[i][degree[i]++]=j;}for(ZA i=n;i>=1;i--){++Cup::stamp;Cup::augment(i);}
for(ZA i=1;i<=n;i++)if(owner[i])nxt[owner[i]]=i;q=0;for(ZA h=1;h<=n;h++)if(!owner[h]){l[q]=0;for(ZA i=h;i;i=nxt[i]){ZA y=top[i-1];a[q][l[q]]=y;r[y]=l[q]++;c[y]=q;}
++q;}}ZH bool ok(ZA x,ZA j,ZA t){ZB L[x][j]<=t&&t<=H[x][j];}bool init(){ZA p=0;for(ZA i=0;i<q;i++){base[i]=p;p+=l[i]+1;for(ZA s=0;s<l[i];s++){
ZA x=a[i][s];o[i][s+1]=o[i][s]+V[x].o;}}for(ZA x=1;x<=n;x++){fill(toll[x],toll[x]+n+1,inf);for(ZA j=0;j<q;j++)if(c[x]!=j){ZA A=l[c[x]],B=l[j];
ZA lo=max(0,V[x].l-1-r[x]-(n-A-B)),hi=min(B,V[x].r-1-r[x]);for(ZA t=0;t<B;t++){ZA z=a[j][t];if(anc[x][z]||V[z].r<=V[x].l)lo=max(lo,t+1);
if(desc[x][z]||V[x].r<=V[z].l)hi=min(hi,t);}L[x][j]=lo;H[x][j]=hi;fill(u[x]+base[j],u[x]+base[j]+B+1,inf);}}for(ZA i=0;i<q;i++)for(ZA j=0;j<i;j++){ZA A=l[i],B=l[j];
auto ix=[&](ZA s,ZA t){ZA x=a[i][s];ZB ok(x,j,t)?ll(o[j][t])*V[x].p:inf;};auto jx=[&](ZA s,ZA t){ZA x=a[j][t];ZB ok(x,i,s)?ll(o[i][s])*V[x].p:inf;};
for(ZA s=0;s<=A;s++)for(ZA t=0;t<=B;t++){ll z=(s||t)?inf:0;if(s)z=min(z,f[s-1][t]+ix(s-1,t));if(t)z=min(z,f[s][t-1]+jx(s,t-1));f[s][t]=z;}
ll m=f[A][B];if(m>=inf)ZB ZD;auto mu=[&](ll x){ZB x>=inf?inf:x-m;};for(ZA s=A;s>=0;s--)for(ZA t=B;t>=0;t--){ll z=(s<A||t<B)?inf:0;if(s<A){
ZA x=a[i][s];ll g=ix(s,t);z=min(z,g+d[s+1][t]);u[x][base[j]+t]=mu(f[s][t]+g+d[s+1][t]);if(t<B)toll[x][a[j][t]]=mu(f[s][t]+g+jx(s+1,t)+d[s+1][t+1]);}if(t<B){
ZA x=a[j][t];ll g=jx(s,t);z=min(z,g+d[s][t+1]);u[x][base[i]+s]=mu(f[s][t]+g+d[s][t+1]);if(s<A)toll[x][a[i][s]]=mu(f[s][t]+g+ix(s,t+1)+d[s+1][t+1]);}d[s][t]=z;}}
ZB true;}ZC phi[N][N],slope[N][N];ZA beg[N],end0[N];bool landscape(){for(ZA x=1;x<=n;x++){ZA i=c[x],low=r[x],count=0;ZC p=0;for(ZA k=0;k<q;k++)if(k!=i){
auto *w=u[x]+base[k];ZA a[N];ZA m=0;for(ZA t=0;t<=l[k];t++)if(w[t]<inf){while(m>1){ZA z=a[m-2],v=a[m-1];if((w[v]-w[z])*(t-v)<(w[t]-w[v])*(v-z))break;--m;}a[m++]=t;}
if(!m)ZB ZD;low+=a[0];p+=w[a[0]];for(ZA j=1;j<m;j++){ZA z=a[j-1],v=a[j];ZC d=ZC(w[v]-w[z])/(v-z);for(ZA t=z;t<v;t++)slope[x][count++]=d;}}
auto *v=slope[x];sort(v,v+count);move_backward(v,v+count,v+count+low);ZA high=low+count;phi[x][low]=p;for(ZA t=low;t<high;t++)phi[x][t+1]=phi[x][t]+v[t];
beg[x]=max(low,V[x].l-1);end0[x]=min(high,V[x].r-1);if(beg[x]>end0[x])ZB ZD;}ZB true;}ZC intersect(ZA x,ZA y){
ZA i=c[x],j=c[y],ll0=max(beg[x],beg[y]-1),hh=min(end0[x],end0[y]-1);if(ll0>hh||(i==j&&r[y]!=r[x]+1)||(i!=j&&toll[x][y]>=inf))ZB 1.e16;ZA a=ll0,b=hh;while(a<b){
ZA h=(a+b)/2;if(slope[x][h]+slope[y][h+1]<0)a=h+1;else b=h;}ZC mu=phi[x][a]+phi[y][a+1];if(i==j)ZB mu*.5;ZC v=toll[x][y];ZB max(v,mu-v);}}
void Cone::calc(){Mast::cover();if(!Mast::init()||!Mast::landscape())ZB;for(ZA i=1;i<=n;i++)for(ZA j=0;j<topK[i];j++){ZA y=nbr[i][j];
W[i][y]-=lround(min(ZF*.65,Mast::intersect(i,y)*(price*invB*.55)));}}
#include <memory>
namespace Loom {using Byte=unsigned char;constexpr ZC neg=-1e90;constexpr ZA cap=80000000;ZA d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
ZA dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];ZA bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{ZA r=0,m=0,c=0;
unique_ptr<ZC[]> buf;unique_ptr<ZA[]> addr;unique_ptr<Byte[]> trace;void reserve(ZA a,ZA b,ZA t){if(r<a)buf.reset(),buf.reset(new ZC[r=a]);
if(m<b)addr.reset(),addr.reset(new ZA[m=b]);if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;ZC a[N][N],b[N][N],z[N][N],w[N][N],co;ZA why,states,rows,used;
ZH ZC fee(ZA i,ZA k,ZA y){ZB co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}void setup(ZA rad){ZA id[]={0,1,2,3};
for(ZA i=0;i<Cup::q;++i)for(ZA j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);for(ZA i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;
for(ZA u=1;u<=d[i];++u){ZA y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}for(ZA i=0;i<4;++i){
for(ZA u=1;u<=d[i];++u){ZA y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);for(ZA j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];
for(ZA p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}hi[i][d[i]]=n;for(ZA u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}ZA m=0;
for(ZA i=1;i<=n;++i){ZA y=cur.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(ZA j=1;j<4;++j){ZA k=0;for(ZA u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);while(k<d[0]&&dep[0][j][k+1]<=u)++k;
start[j][u]=dep[j][0][u];finish[j][u]=k;}}for(ZA i=1;i<4;++i)for(ZA j=1;j<4;++j)if(i!=j){ZA a=0,b=0;for(ZA u=0;u<=d[i];++u){
while(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;while(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;left[i][j][u]=a;right[i][j][u]=b;}}ZA l=0,h=0;
for(ZA i=0;i<=m;++i){while(h<d[0]&&lo[0][h+1]-h-1<=i)++h;while(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
ZC g=max(1,cur.g);co=g*invB;auto cost=[&](ZA u,ZA v){ZB E[u][v].g-.000002*g*E[u][v].e;};for(ZA v=1;v<=n;++v){ZC base=cost(x[ch[v]][r[v]-1],v);
for(ZA u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}for(ZA u=0;u<=n;++u)for(ZA k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=ZC;using I2 [[gnu::vector_size(16)]]=long long;ZH D2 load(const ZC *p){D2 v;memcpy(&v,p,16);ZB v;}
ZH I2 readTag(const ll *p){I2 v;memcpy(&v,p,16);ZB v;}ZH void store(void *p,const auto &v){memcpy(p,&v,16);}ZH D2 mx(D2 x,D2 y){ZB x>y?x:y;}
ZC solve(ZA rad,Plan& out,ZC end){states=rows=used=why=0;if(!Cup::cover(ZD)||Cup::q>4){why=2;ZB neg;}setup(rad);
ZA K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
ZC *buf=arena.buf.get();ZA *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);ZA v[4]={},step[]={0,0,C,1};for(ZA &u=v[1];u<A;++u)
for(ZA v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;for(ZA v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;ZB neg;}v[3]=v3;ZA h=u+v2+v3;ZA l=L[h],p=H[h],id=v2*C+v3;for(ZA i=1;i<4;++i){
ZA j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}if(l>p)ZE;if(states+p-l+1>cap){why=3;ZB neg;}addr[u*B*C+id]=states-l;
Byte *path=trace+states;states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));ZC *dst=buf+id*K;ZA last[]={0,x[1][u],x[2][v2],x[3][v3]};for(ZA i=1;i<4;++i){
ZC *row=dst+i*sz;if(!v[i]){fill(row+l,row+p+1,neg);if(!h)row[0]=0;ZE;}ZA j=v2-(i==2),k=v3-(i==3);if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);ZE;}
ZA ll=max(l,bot[j][k]),rr=min(p,top[j][k]);if(ll>rr){fill(row+l,row+p+1,neg);ZE;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);ZA y=last[i];ZC f=0;
for(ZA c=1;c<i;++c)f+=fee(c,v[c],y);ZC d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];ZC *src=dst-step[i]*K;ZA k0=ll;
for(;k0<rr;k0+=2){ZA k=k0;D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);
I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(ZA k=k0;k<=rr;++k){
ZC e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;ZC p0=max(e0,e1),p1=max(e2,e3);ZA t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}dst[l]=h?neg:0.;path[0]=tag[l];for(ZA k=l+1;k<=p;++k){
ZC e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];ZC p0=max(e0,e1),p1=max(e2,e3);
path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}ZC best=neg;ZA h=-1;
for(ZA i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;ZB neg;}for(ZA i=0;i<4;++i)v[i]=d[i];out=cur;for(ZA t=n;t;--t){
ZA where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];ZA prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
ZC g=max(1,cur.g),real=out.g-cur.g-co*(out.c-cur.c)-g*.000002*(out.e-cur.e);ZB real;}}namespace Loom {ZA radius=8,passes,wins,all;ZC spent,saved;
bool small(){ZA stack[4],c=0;for(ZA i=1;i<=n;++i){ZA x=best.a[i],j=0;for(;j<c;++j){ZA z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)break;}if(j==c){if(c==4)ZB ZD;
stack[c++]=x;}}ZB true;}void run(ZC end){ZC start=cpu();if(start+.01>=end||!small())ZB;cur=best;if(!Cup::cover(ZD))ZB;ZA states=1;
for(ZA i=0;i<Cup::q;++i)states*=Cup::size[i]+1;ZA rad=states<(end-start)*25.e6?n:min(n,radius);ZA miss=0;for(ZA i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;
ZC gain=solve(rad,out,end-.003);if(why)break;++passes;all+=rad==n;if(gain>1.e-8&&out.c<=B&&out.value()>bestVal+1.e-13){ZC old=bestVal;
cur=out;retain();++wins;miss=0;saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)break;rad=min(n,rad*2);++miss;}}spent=cpu()-start;}}
void chained(ZC end){if(cpu()>=end)ZB;cur=best;reset();initW();Learn::init();for(ZA i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));
noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}ZC start=cpu(),blockT=heat*ZF;for(ZA i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
ZC nextReset=.45;ZA accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;ZC now=start;while(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)ZB;ZC progress=(now-start)/(end-start);if(progress>=nextReset){
initW(ZD);Learn::init();for(ZA i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];nextReset=2.;}Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
Plan current=cur;ZC old=bestVal;Loom::run(end);Flux::final(end);cur=bestVal>old+1e-12?best:current;reset();
for(ZA i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)ZB;progress=(now-start)/(end-start);}Repair r{};r.pivot=pick(n+1);
ZA tour=(ctrl&2)?pick(tourMax):3;for(ZA j=0;j<tour;++j){ZA d=pick(n+1);auto w=[](ZA k){ZB W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.pivot))r.pivot=d;}++chains;
ZA lo=n,hi=0;ZA depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];ZG::Book book;copy_n(ZG::quota,2,ZG::balance);auto forbid=[&](ZA e){
ZA x=cur.a[e],y=cur.a[e+1];ZA* p=&W[x][y];book.mark(*p,-ZG::S*(1+ZG::now));};ZC T=(ctrl&1)?blockT:ZF*(heat*(1.-progress)+.006*progress);
Plan keep,origin=cur;ZC orig=cur.value(),record=bestVal;ZC kbest=-1e100;ZA changed=0;Recourse::Pending reroute{};Pend::Hold wait{},saved{};
bool switched=ZD,armed=ZD,had=ZD,waiting=ZD,contains=ZD;bool visited=ZD,pickedBackup=ZD;for(ZA k=0;k<depth;++k){
r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);r.temp=ZF*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;ZG::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&ZG::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}
else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.pivot,r.highest);
if(reroute.valid){using namespace Recourse;++offered;ZC continuation=reroute.paid+max(0.,r.highest);
bool back=continuation+margin*ZF<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;
r.second=-1.e100;++reroute.count;}reroute.valid=ZD;}if(r.highest< -1e10)break;ZC before=cur.value();ZA oldSize=book.used;ZG::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);
lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;auto update=[&](ZA i){ZA& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);
ZC val=cur.value();Learn::sample(r.pivot,val);if(val>kbest){keep=cur;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&reroute.count<Recourse::maxBack&&r.highest-r.second<Recourse::spread*ZF&&k+1<depth){ZC paid=(val-before)*price;
if(paid<r.second-Recourse::trigger*ZF){reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;reroute.otherPivot=r.alternate;
reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}if(ctrl&4){
ZC residual=(val-orig)*price-min(0,W[cur.a[r.pivot]][cur.a[r.pivot+1]]);if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();
if(residual<-(cut*ZF+branchTax*T)&&!reroute.valid)break;}}book.undo();if(Learn::count)Learn::finish(Learn::count>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;cur=origin;}if((ctrl&1)&&attempt>=cperiod){
ZC target=goal*pow(1.-progress,coolPow)+targetEnd;blockT=clamp(blockT*exp(speed*(target-ZC(accepted)/attempt)),.004*ZF,tmax*ZF);accepted=attempt=0;
}if((ctrl&8)&&cur.value()<bestVal-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();else rebuild(lo+1,hi);
for(ZA i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}Learn::sync();}}namespace Fray {using namespace Flux;ZA task[N],bound[N],slack[N],first[N][N],ht[CAP*8];
ll must[N],passes,states,arcs,trims;Mask by[N];struct Pick{ll value;U hash;ZA parent,k;} choices[CAP*2];ZA cutoff(ZA t,const Mask& rest){ZA d=t-1;for(;;){
ZA b=first[t][d],unselected=0;for(ZA i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);ZA count=t-1-(b-slack[b])+unselected;
if(count==slack[b])ZB b;if(count<0||count>=d)ZB 0;d=count;}}bool solve(ZC end,ZA cap,bool backwards,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};ZA rank[N],l[N],o[N],p[N],freq[N]={};for(ZA i=1;i<=n;++i){task[i]=i;o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}
sort(task+1,task+n+1,[&](ZA x,ZA y){ZA z=o[x]*p[y]-o[y]*p[x];ZB z?z<0:x<y;});for(ZA i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(ZA i=1;i<=n;++i){ZA x=task[i];rank[x]=i;bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;op[i]=(U(p[x])<<32)+o[x];low+=ll(ZA(total))*p[x];total+=op[i];
seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;token[i]=seed0;root.rest.set(i);root.hash^=token[i];}for(ZA i=1;i<=n;++i){ZA x=task[i];must[i]=0;
for(ZA j=1;j<i;++j){ZA y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];const auto& prev=backwards?V[x].suc:V[x].pre;if(prev.empty())root.ready.set(i);for(ZA y:prev){
ZA j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];for(ZA j=0;j<8;++j){
release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)ZB ZD;for(ZA t=n;t;--t)for(ZA d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(ZA j=0;j<=n/8;++j)for(ZA k=1;k<256;++k){ZA i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}ZA count=1,sz=8;while(sz<8*cap)sz*=2;
live[0].dc=low;for(ZA t=1;t<=n;++t){if(cpu()>=end)ZB ZD;ZA num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(ZA));auto prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](const Pick& a,const Pick& b){ZB a.value==b.value?a.hash<b.hash:a.value<b.value;});worst=choices[cap].value;num=cap;
memset(ht,0,sz*sizeof(ZA));for(ZA j=0;j<num;++j){ZA u=choices[j].hash&(sz-1);while(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(ZA g=0;g<count;++g){
if(!(g&63)&&cpu()>=end)ZB ZD;auto& z=active[g];ZA b=cutoff(t,z.rest);++states;for(ZA i=0;i<8;++i){U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];while(mask){
ZA k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;U a=before(z,k);ll extra=ll(ZA(op[k]))*ZA(a>>32)-ll(ZA(a))*ZA(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)ZE;U hash=z.hash^token[k];ZA u=hash&(sz-1);while(ht[u]){auto& old=choices[ht[u]-1];if(old.hash==hash){
Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);if(!memcmp(&x,&y,sizeof x))break;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;choices[num-1]={v,hash,g,k};}
else if(v<choices[ht[u]-1].value)choices[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)ZB ZD;if(num>cap)prune();count=num;for(ZA j=0;j<num;++j){
auto u=choices[j];ZA k=u.k;links[t][j]=(u.parent<<9)|k;live[j].dc=u.value;auto& y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);
for(ZA d=0;d<cnt[k];++d){ZA v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}for(ZA d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}swap(active,next);}Plan q=cur;
for(ZA i=n,h=0;i;--i){ZA z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}q.assess();if(q.c!=live[0].dc||q.c>ceiling)ZB ZD;bool seen[N]={};
for(ZA i=1;i<=n;++i){ZA x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)ZB ZD;for(ZA y:V[x].pre)if(!seen[y])ZB ZD;seen[x]=true;}
cur=q;retain();ZB true;}void find(ZC end){for(ZA cap:{128,1024,4096})for(ZA r=0;r<2;++r){if(feasible||cpu()>=end)ZB;solve(end,cap,r,cap==128?cheap.c:B);}}}
namespace Peel {using namespace Flux;bool pilot(const vector<ZA>& p,ZA*before,ZA*after,ZC end,Plan&res){constexpr ZA Q=11;
ZA n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{using namespace Cup;for(ZA i=1;i<=n0;i++){
owner[i]=nxt[i]=degree[i]=0;for(ZA j=i+1;j<=n0;j++)if(desc[cheap.a[p[i-1]]][cheap.a[p[j-1]]])target[i][degree[i]++]=j;}for(ZA i=n0;i;--i)++stamp,augment(i);
for(ZA i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;for(ZA i=1;i<=n0;i++)if(!owner[i]){if(q==Q)ZB ZD;for(ZA j=i;j;j=nxt[j]){ZA y=cheap.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}ZA first[N]={},low[N],high[N];for(ZA k=0;k<n0;k++){if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);
if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;ZA x=cheap.a[p[k]];low[x]=0;high[x]=n0-1;while(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
while(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)ZB ZD;ZA m=band[n0-1],D=0,off[Q][Q];for(ZA i=0;i<q;i++){weight[i]=prod;
if(prod>(~U(0))/(l[i]+1))ZB ZD;prod*=l[i]+1;for(ZA j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(ZA k:p)for(ZA y=0;y<l[i];y++)if(anc[cheap.a[k]][a[i][y]])need0[cheap.a[k]][i]=y+1;}const ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)ZB ZD;ZA base[Q],span=0;for(ZA i=0;i<q;i++)base[i]=span,span+=l[i]+1;
vector<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());ll tilt[N]={};auto pos=[&](ZA b,ZA i,ZA s,ZA j){ZB ((b*span+base[i]+s)*q+j);};
auto step=[&](ZA k,ZA i,ZA s,ZA j,ZA t){ZA y=a[i][s];auto&x=V[y];bool fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
ZB 4000000000LL*fail+ll(o[i][s]+before[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(ZA b=0;b<m;b++){
ZA v=slot[b];ZA gp=after[v]-after[v+1],go=before[v+1]-before[v];for(ZA i=0;i<q;i++){ll x=0;for(ZA z=1;z<=l[i];z++){auto& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;
for(ZA j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}ZA rounds=m?20:0;for(ZA it=0;it<=rounds;it++){fill(d.begin(),d.end(),INF);fill(f.begin(),f.end(),INF);
fill(mu.begin(),mu.end(),INF);for(ZA i=1;i<q;i++)for(ZA j=0;j<i;j++){ZA w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(ZA b=m;b>=0;b--)for(ZA s=l[i];s>=0;s--)for(ZA t=l[j];t>=0;t--){ZA r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];
if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}if(it<rounds)for(ZA b=0;b<m;b++)for(ZA s=0;s<=l[i];s++)for(ZA t=0;t<=l[j];t++){
ZA r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));
ll z=f[r]+cost[u]+cost[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=end)ZB ZD;}for(ZA b=m-1;b>=0;b--){
ZA lim=slot[b]+1;vector<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);for(ZA i=0;i<q;i++)for(ZA s=0;s<=l[i];s++){
for(ZA j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}ZA W=lim+1;pref[0]=suf[q*W]=0;for(ZA k=0;k<q;k++)for(ZA y=0;y<=lim;y++){ZA a=k*W+y,z=(q-k)*W+y;
if(pref[a]!=INF)for(ZA s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)for(ZA s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)ZE;for(ZA i=0;i<q;i++)for(ZA s=0;s<=l[i];s++){ll h=INF;
for(ZA v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)ZE;ll avg=h+u[base[i]+s]-pref[q*W+lim];for(ZA j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];
for(ZA j=0;j<q;j++)if(i!=j){ZA k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))ZB ZD;}}}}vector<ll>().swap(f);vector<ll>().swap(d);
vector<ll>cal((n0+1)*D);for(ZA i=1;i<q;i++)for(ZA j=0;j<i;j++){ZA w=l[j]+1,h=off[i][j];for(ZA k=n0-1;k>=0;k--){ZA b=band[k],hole=slot[b]==k&&b<m;
for(ZA s=l[i];s>=0;s--)for(ZA t=l[j];t>=0;t--){ZA r=h+D*k+s*w+t;auto get=[&](ZA x,ZA y){
ZB cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}if(cpu()>=end)ZB ZD;}
struct Item{ll paid;U key;ZA last,parent;};vector<Item> row={{0,0,0,-1}};ZA ht=min(n0+2,19);vector<ZA>index(1<<ht);vector<pair<ll,ZA>> heap={{0,0}};ZA num=0;
while(!heap.empty()){pop_heap(heap.begin(),heap.end());auto [f,g]=heap.back();heap.pop_back();if(row[g].last<0)ZE;row[g].last=~row[g].last;
if(!(++num&255)&&cpu()>=end)ZB ZD;Item cur=row[g];ZA x[Q],k=0,mass=0;for(ZA i=0;i<q;i++)x[i]=cur.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){
res=cheap;while(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;ZB true;}for(ZA i=0;i<q;i++)if(x[i]<l[i]){ZA y=a[i][x[i]];if(!cand[k].has(y))ZE;bool ok=true;
for(ZA j=0;j<q;j++)if(x[j]<need0[y][j])ok=ZD;if(!ok)ZE;U key=cur.key+weight[i];ZA h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
while(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);ll fee=cur.paid+ll(mass+before[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){
if(row.size()>=200000){ZB ZD;}index[h]=row.size();row.push_back({1LL<<60,key,0,0});}ZA id=index[h];auto&u=row[id];if(u.last<0||u.paid<=fee)ZE;
u={fee,key,y,g};ZA z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(ZA z=1;z<q;z++)for(ZA j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];if(heap.size()>=450000)ZB ZD;
heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.end());}}ZB ZD;}ll states,arcs;ZA parts,done;bool leaf(const vector<ZA>& p,ZC end){
ZA m=p.size();if(m<=1)ZB true;ZA rank[N],before[N],after[N],lo[N],hi[N];Mask all;for(ZA i=1;i<=n;++i)rank[cheap.a[i]]=i;for(ZA i:p)all.set(cheap.a[i]);
U hash=0,random=37499816439ULL;for(ZA j=0;j<m;++j){ZA x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(ZA y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);for(ZA y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);
lo[x]=l;hi[x]=r;for(ZA t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}ZA o=0,w=0;
for(ZA i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;for(ZA i=1,t=0;i<=n;++i){ZA x=cheap.a[i];if(all.has(x)){before[t]=o;after[t++]=w;}
else o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,before,after,end,q))goto publish;{Mask dom[N]={};for(ZA z:p){ZA y=cheap.a[z];for(ZA h:p){ZA x=cheap.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])ZE;bool ok=true;for(ZA a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=ZD;break;}if(!ok)ZE;
ZA a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)ZE;for(ZA t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){
ZA bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=end)ZB ZD;}struct State{Mask rest;U h;ZA head;ll val;};vector<State> a,b;
vector<unsigned> trace;static ZA tab[1<<17];ZA start[N];a.assign(1,State{all,hash,0,0});trace.clear();for(ZA t=0;t<m;++t){start[t]=trace.size();
if(start[t]>12000000)ZB ZD;memset(tab,0,sizeof tab);b.clear();for(ZA j=0;j<(ZA)a.size();++j){if(!(++states&63)&&cpu()>=end)ZB ZD;auto& u=a[j];Mask ready;
for(ZA z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];while(f){ZA y=z*64+__builtin_ctzll(f);f&=f-1;if(!u.rest.intersects(need[y]))ready.set(y);}}for(ZA z=0;z<8;++z){
U f=ready.a[z];while(f){ZA y=z*64+__builtin_ctzll(f);f&=f-1;if(ready.intersects(dom[y]))ZE;++arcs;ll value=u.val+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;
Mask rest=u.rest;rest.del(y);U h=u.h^token[y];ZA id=h&131071;while(tab[id]){auto& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))break;id=(id+1)&131071;}
if(!tab[id]){if(b.size()==65536)ZB ZD;b.push_back({rest,h,u.head+V[y].o,1LL<<61});tab[id]=b.size();trace.push_back(0);}ZA k=tab[id]-1;
if(value<b[k].val)b[k].val=value,trace[start[t]+k]=(j<<9)|y;}}}if(b.empty())ZB ZD;a.swap(b);}q=cheap;
for(ZA i=m-1,k=0;i>=0;--i){unsigned h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();ZA seen[N]={};for(ZA i=1;i<=n;++i){ZA x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)ZB ZD;for(ZA y:V[x].pre)if(!seen[y])ZB ZD;seen[x]=1;
}if(q.c<cheap.c){cur=q;retain();}ZB true;}void run(ZC end){vector<vector<ZA>> pending(1);for(ZA i=1;i<=n;++i)pending[0].push_back(i);
while(!pending.empty()&&cpu()<end){auto p=move(pending.back());pending.pop_back();ZA m=p.size(),a=0,b=0,best=0;for(ZA i=0;i<m;++i){ZA lo=n,hi=0;for(ZA j=i;j<m;++j){
auto& v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);if(i&&lo<=p[i-1])break;if(j+1<m&&hi>=p[j+1])ZE;ZA d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}
if(best){pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{++parts;for(ZA j=0;j<m;++j)cand[j]={};
done+=leaf(p,end);}}}}namespace Trim {ZA dropped=0;bool extra(ZA x,ZA y){ZB V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){for(ZA x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](ZA y){ZB extra(x,y);});erase_if(V[x].pre,[&](ZA y){ZB extra(y,x);});}}}ZA main(){read();cheap.c=1LL<<62;construct(0.);if(n>1){
for(ZA i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);for(ZA i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible){Density::compute();construct(0.,true);
if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);if(!feasible)Fray::find(LIMIT*.68);}cur=cheap;reset();
if(!feasible)anneal(cpu(),LIMIT,true);if(feasible&&cpu()+.002<LIMIT){Trim::run();cur=best;reset();lists(Q+n*85000.);ZC fr=.09;
initSpan();ZC now=cpu();anneal(now,now+(LIMIT-now)*fr,ZD);chained(LIMIT);}}auto& res=feasible?best:cheap;for(ZA i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);
}
