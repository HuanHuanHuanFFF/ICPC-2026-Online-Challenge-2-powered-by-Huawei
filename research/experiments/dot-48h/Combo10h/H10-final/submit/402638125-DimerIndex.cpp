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
#define F int
#define I return
#define J double
#define M false
#define X continue
#define Y edgeScale
#define Z const
#define qa namespace
#define qb inline
#define qc count
#define qd vector
#define qe bool
#define qf while
#define qg Ledger
#define qh cur
#define qi __builtin_ctzll
#define qj value
#define qk void
#define ql auto
#define qm pivot
#define qn struct
#define qo true
#define qp choices
#define qq push_back
#define qr next
#define qs reroute
#define qt end
#define qu break
#define qv bestVal
#define qw else
#define qx feasible
#define qy size
#define qz constexpr
#define qA mandatory
#define qB width
#define qC cheap
#define qD before
#define qE progress
#define qF start
#define qG rest
#define qH best
#define qI cost
#define qJ highest
#define qK include
#define qL price
#define qM reset
#define qN begin
#define qO active
#define qP release
#define qQ sizeof
#define qR states
#define qS root
#define qT limit
#define qU backwards
#define qV bits
#define qW second
#define qX slot
#define qY scanned
#define qZ prev
#define za weak
#define zb hash
#define zc parent
#define zd pick
#define ze rescue
#define zf delta
#define zg alternate
#define zh arcHistory
#define zi last
#define zj live
#define zk memcpy
#define zl retain
#define zm stamp
#define zn unsigned
#define zo rank
#define zp clamp
#define zq rebuild
#define zr right
#define zs using
#define zt desc
#define zu move
#define zv ready
#define zw shift
#define zx assess
#define zy memset
#line 16 "DI.cpp"
zs qa std;zs ll=long long;qz F N=508;J LIMIT=4.52;
qb J cpu(){I clock()*(1./CLOCKS_PER_SEC);}qa Input{char buf[1<<16];F x=0,y=0;
qb F qr(){if(x>=y){x=0;y=(F)fread(buf,1,qQ buf,stdin);if(!y)I 0;}I buf[x++];}
ll read(qe f=M){F c=qr();qf(c<=32&&c)c=qr();ll a=0;qf(c>='0'&&c<='9'){a=a*10+c-'0';c=qr();}
if(f){F k=1000;a*=k;if(c=='.'){c=qr();qf(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr();}}}I a;}}
uint64_t seed=14536031621304249141ULL;qb uint32_t rng(){seed^=seed<<7;seed^=seed>>9;I(uint32_t)seed;}
qb F zd(F n){I F((uint64_t(rng())*n)>>32);}qb J uni(){I(rng()+.5)*0x1p-32;}
qn Edge{F g,e;};qb Edge operator+(Edge a,Edge b){I{a.g+b.g,a.e+b.e};}
qb Edge operator-(Edge a,Edge b){I{a.g-b.g,a.e-b.e};}qn Node{F l,r,o,p;qd<F>pre,suc;};
F n,m;ll B,Cbase;J invB;Node V[N];F Q;Edge E[N][N];F top[N],nt;bitset<N>anc[N],zt[N];F dl[N];
qn Plan{F a[N]={};ll c=0;F g=0,e=0;qk zx(){c=Cbase;g=Q;e=0;ll o=0;for(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
J qj()Z{I(g==0&&n>1?-60.:log((J)max(g,1)))-c*invB-.000002*e;}}qh,qH,qC;
J qv=-1e60;qe qx=M;qk read(){zs Input::read;n=read();ll L=read();B=read();invB=1./B;
for(F i=1;i<=n;++i){Q+=read(1);Node&h=V[i];h.o=read();h.p=read();Cbase+=L*h.p+read()*h.o;}
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].g=read(1);
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(F i=1;i<=m;++i){F u=read(),v=read();V[u].suc.qq(v);V[v].pre.qq(u);}F cnt[N];
for(F i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(F)V[i].pre.qy()))top[nt++]=i;}for(F i=0;i<n;++i){
F x=top[i];V[x].l=max(V[x].l,1+(F)anc[x].qc());
for(F y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=qo;if(!--cnt[y])top[nt++]=y;}}
for(F i=n-1;i>=0;--i){F x=top[i];V[x].r=min(V[x].r,n-(F)zt[x].qc());
for(F y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);zt[y]|=zt[x];zt[y][x]=qo;}++dl[V[x].r];}}qk zl(){
if(qh.c<qC.c)qC=qh;if(qh.c<=B){J v=qh.qj();if(v>qv){qx=qo;qH=qh;qv=v;}}}
qa Density{qn Arc{F u,rev;ll flow;};qn Cut{qd<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static qz F S=0,T=N;qk add(F x,F y,ll cap){
adj[x].qq({y,F(adj[y].qy()),cap});adj[y].qq({x,F(adj[x].qy())-1,0});}qe bfs(){
zy(lev,0,qQ lev);lev[0]=1;q[0]=0;F h=0,t=1;qf(h<t){F x=q[h++];
for(ql&a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}I lev[T];}ll push(F x,ll cap){
if(x==T)I cap;for(F&k=pos[x];k<(F)adj[x].qy();++k){Arc&a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;I z;}}}lev[x]=0;I 0;}qk run(){
qf(bfs()){zy(pos,0,qQ pos);qf(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;J pr[N];
qk split(Z qd<F>&s){ll O=0,P=0;++version;
for(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.qy()>1){
net.adj[0].clear();net.adj[N].clear();for(F x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);qw if(z<0)net.add(x,N,-z);for(F y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();qd<F>a,b;for(F x:s)(net.lev[x]?a:b).qq(x);
if(!a.empty()&&!b.empty()){split(a);split(b);I;}}J f=5.*P/(O+5.*P);for(F x:s)pr[x]=f;}
qk compute(){qd<F>all(n);iota(all.qN(),all.qt(),1);split(all);}}qe tile(F l,F r,J qt){
F k=r-l+1;if(k<2||k>20)I M;F id[N]={},pr[21]={},ok[21]={};F a[21];
for(F i=0;i<k;++i){F x=qh.a[l+i];a[i]=x;id[x]=1<<i;}for(F i=0;i<k;++i){
F x=a[i];for(F y:V[x].pre)pr[i]|=id[y];for(F j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
Z F L=1<<k;qz ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static zn char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(F s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>qt)I M;
F v=ok[__builtin_popcount(s)]&~s;qf(v){F j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)X;
F t=s|(1<<j);Node&h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)I M;F z=L-1;for(F i=r;i>=l;--i){F j=from[z];z^=1<<j;qh.a[i]=a[j];}I qo;}
qk tiled(J qt){F rmax=0,l=1;for(F i=1;i<=n&&cpu()<qt;++i){rmax=max(rmax,V[qh.a[i]].r);
if(rmax==i){tile(l,i,qt);l=i+1;}}qh.zx();zl();}qa Block{zs Bits=bitset<N>;zs U=uint64_t;
qn Lot{U free[8]{},zj=0;F qr[N],qZ[N],high=0,cursor=0,zo=0;qk open(){qr[0]=1;for(F t=1;t<=n;++t){
qr[t]=t+1;qZ[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zj|=U(1)<<q;}qZ[n+1]=n;}qk put(F x){
F q=x>>6;U qV=free[q]&(~U(0)<<(x&63));if(!qV){U mask=zj&(~U(0)<<(q+1));if(!mask){high=n+1;I;}
q=qi(mask);qV=free[q];}F j=q*64+qi(qV);free[q]^=qV&-qV;if(!free[q])zj^=U(1)<<q;
high=max(high,j);if(j<=cursor){--zo;if(j==cursor)cursor=qZ[j];}qr[qZ[j]]=qr[j];qZ[qr[j]]=qZ[j];}
F qF(F d){if(d<=0)I 1;qf(zo<d)++zo,cursor=qr[cursor];qf(zo>d)--zo,cursor=qZ[cursor];
I cursor+1;}};Bits support(Z F*jobs,F k){if(k<1||k>n)I{};F l=1,r=n+1-k;Bits pin,pre,post;
for(F i=0;i<k;++i){F x=jobs[i];if(pin[x]||pre[x])I{};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)I{};
pin.set(x);pre|=anc[x];post|=zt[x];}pre&=~pin;post&=~pin;if((pre&post).any())I{};F head[N]{},link[N]{};
for(F i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);F d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)I{};Lot p;p.open();F m=0,zf[N]{};for(F b=1;b<=n;++b){
for(F j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;if(!m||p.high<h)X;
#line 77 "DI.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(F t=1,v=0;t<=r;++t){v+=zf[t];if(!v&&t>=l)ans.set(t);}I ans;}}qa Frame{qz F K=20;
zs U=zn;F left[N],zr[N],regret[N][N],order[N][K],pred[N][K],qX[N],drop[N];
ll qR,arcs,cuts;F qB;qe tighten(J qt){for(F i=1;i<=n;++i){if(!(i&31)&&cpu()>qt)I M;
ql support=Block::support(&i,1);if(support.none())I M;F a=1,b=n;qf(!support[a])++a;
qf(!support[b])--b;left[i]=a;zr[i]=b;}fill(dl,dl+n+1,0);for(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=zr[i];++dl[zr[i]];}I qo;}ll tab[K][2][1024];
qb ll at(F s,F c,F j){I regret[order[s][c]][order[s][j]];}qe solve(J qt){qB=0;
F id[N]={},base[N]={},used=0;fill(qX,qX+n+1,0);fill(drop,drop+n+1,0);for(F t=1;t<=n;++t){
for(F x=1;x<=n;++x)if(V[x].l==t){F h=__builtin_ctz(~U(used));if(h==K){qB=K+1;I M;}
qB=max(qB,h+1);id[x]=h;used|=1<<h;for(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
qX[t]=used;used^=drop[t];}if(cpu()>qt||!qB)I M;ll lower=Cbase;for(F i=1;i<=n;++i)for(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F qH=(zt[i][j]||V[i].r<=V[j].l)?u:(zt[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=qH;regret[i][j]=max(0,u-qH);regret[j][i]=max(0,v-qH);}if(lower>B)I M;
Z F qy=1<<qB,qV=qB/2,lo=1<<qV,hi=qy>>qV;F frequency[K+1]={},total=0,done=0;
qd<F>key(qy);for(F j=0;j<qy;++j)key[j]=frequency[__builtin_popcount(j)]++;for(F t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>qt)I M;
qz ll inf=1LL<<61;qd<zn char>history(total);
qd<ll>qI[]={qd<ll>(qy,inf),qd<ll>(qy,inf)};qd<F>zj[2];
qI[0][0]=lower;zj[0].qq(0);for(F t=1;t<=n;++t){if(cpu()>qt)I M;
F a=(t-1)&1,b=1-a;zj[b].clear();ll constant[K];for(F h=0;h<qB;++h)if(qX[t]>>h&1){F x=order[t][h],q=0;
for(F y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(F j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,qV+__builtin_ctz(j));}for(F s:zj[a]){
if(!(++qR&8191)&&cpu()>qt)I M;ll qj=qI[a][s];qI[a][s]=inf;
F qp=qX[t]&~s,must=qp&drop[t];if(must){if(must&(must-1))X;qp=must;}qf(qp){
F h=__builtin_ctz(qp);qp&=qp-1;if(pred[t][h]&~s)X;F qr=(s|(1<<h))&~drop[t];++arcs;
ll v=qj+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>qV];if(v>B){++cuts;X;}if(v>=qI[b][qr])X;
if(qI[b][qr]==inf)zj[b].qq(qr);qI[b][qr]=v;history[base[t]+key[qr]]=h;}}
if(zj[b].empty())I M;}Plan q=qh;F s=0;for(F i=n;i;--i){F h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.zx();if(s||q.c!=qI[n&1][0]||q.c>B)I M;F zo[N]={};
for(F i=1;i<=n;++i){F x=q.a[i];if(!x||x>n||zo[x]||V[x].l>i||V[x].r<i)I M;
for(F y:V[x].pre)if(!zo[y])I M;zo[x]=i;}qh=q;zl();I qo;}qk ze(J qt){
if(!tighten(qt))I;qh=qC;tiled(qt);if(!qx)solve(qt);}}J priority[N];
qk construct(J noise,qe iso=M){F cnt[N],rem[N]={};J pri[N];ll O[N],P[N];for(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.qy();ql&s=V[x].suc;
if(s.qy()>1)sort(s.qN(),s.qt(),[&](F i,F j){I O[i]*P[j]<O[j]*P[i];});
for(F y:s)if(V[y].pre.qy()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(F t=1;t<=n;++t){F qT=t,q=0;qf(qT<n&&(q+=rem[qT])<qT-t+1)++qT;J key=-1.e80;F x=0;
for(F j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=qT&&pri[j]>key){x=j;key=pri[j];}
#line 118 "DI.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];F sl[N],sr[N];Edge lost[N];F tmp[N];qb F le(F x){
F v=leftEnd[x];if(v)I v;v=V[x].l;for(F y:V[x].pre)v=max(v,ix[y]+1);I leftEnd[x]=v;}qb F ri(F x){
F v=rightEnd[x];if(v)I v;v=V[x].r;for(F y:V[x].suc)v=min(v,ix[y]-1);I rightEnd[x]=v;}
qb qk zq(F l,F r,qe qM=M){F*a=qh.a;for(F i=l;i<=r;++i){
F x=a[i];Node&h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!qM){for(F u:h.pre)rightEnd[u]=0;for(F u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}qk qM(){
zy(leftEnd,0,qQ leftEnd);zy(rightEnd,0,qQ rightEnd);zq(1,n,qo);}
qb qe zw(F b,F c,F d){if(!d)I qo;F*z=d>0?sr:sl;F h=abs(d);
for(F j=b+1;j<=c;++j)if(z[j]<h)I M;I qo;}qb qe fwd(F a,F b,F d){
if(b==a+1)I ri(qh.a[b])>=d;for(F i=b;i>a;--i){if(sr[i]<d-b)I M;
for(F j:V[qh.a[i]].suc)if(ix[j]>b&&ix[j]<=d)I M;}I qo;}qb qe rev(F a,F c,F d){
if(c+1==d)I le(qh.a[d])<=a+1;for(F i=c+1;i<=d;++i){if(sl[i]<c-a)I M;
for(F j:V[qh.a[i]].pre)if(ix[j]>a&&ix[j]<=c)I M;}I qo;}qn Move{F a,b,c,d;ll dc;Edge dx;
qb qe ok()Z{if(b==c){if(b-a<=d-c)I fwd(a,b,d)&&zw(c,d,a-b);I rev(a,c,d)&&zw(a,b,d-c);}
I fwd(a,b,d)&&rev(a,c,d)&&zw(b,c,d-c-(b-a));}qb qk eval(){F*p=qh.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qw{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qb qk apply(){F*p=qh.a;F x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){zk(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);zk(p+a+z+1,tmp,x*4);}
qw{zk(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);zk(p+a+1,tmp,z*4);}}qw if(x==z){
for(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}qw{
zk(tmp,p+a+1,x*4);zk(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
zk(p+a+1,tmp+x,z*4);zk(p+c+z-x+1,tmp,x*4);}qh.g+=dx.g;qh.e+=dx.e;qh.c+=dc;if(y&&x==z){
F u=po[b],v=pp[b];zq(a+1,b);u=po[b]-u;v=pp[b]-v;for(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}zq(c+1,d);
}qw zq(a+1,d);}};J Y=1;F topK[N],nbr[N][N];qk lists(J qL){J s=0,s2=0;F qc=0;
for(F i=1;i<=n;++i){ql h=[&](F j){I E[i][j].g-qL*.000002*E[i][j].e;};F t=0;
for(F j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(zt[i][j]&&(zt[i]&anc[j]).any())X;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++qc;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){I h(x)>h(y);});topK[i]=t;}
if(qc)Y=max(50.,sqrt(max(0.,s2/qc-(s/qc)*(s/qc))));}qb F drawSpan(F h){F t=rng()&7;
if(t<2)I h;if(t<5)I min(h,12);if(t==5)I min(h,4);I 1+zd(h);}
qb F length(){I 1+__builtin_ctz((rng()&0x3fff)|0x4000);}qb qe suggest(Move&u,F kind){
F i=1+zd(n),x=qh.a[i];if(kind<4){qe dir=rng()&1;F h=dir?ri(x)-i:i-le(x);if(h<1)I M;
F j=1+zd(drawSpan(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qw{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;qw u.b=u.a+1;}}qw if(kind<8){if(i==n)I M;F j=i+1+zd(drawSpan(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);qw u.b=u.c=max(i,j-length());}qw{
F l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)I M;u.b=u.a+l;u.c=u.d-r;}}qw{
F k=topK[x];if(!k)I M;F v=nbr[x][zd(min(k,8+zd(48)))];F j=ix[v];if(i+1==j)I M;
F t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}qw{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}qw{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}I qo;}ll tries=0,legal=0,applied=0;
J logt[65536];qk anneal(J qF,J stop,qe qI){if(!(stop>qF))I;
J initial=qI?2.5e8:Y*.65;J terminal=qI?4e4:Y*.038;for(F batch=0;;++batch){
J f=(cpu()-qF)/(stop-qF);if(!(f<1.))qu;J T=initial*pow(terminal/initial,f);for(F k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,zd(qI?8:12))||!v.ok())X;++legal;v.eval();if(!qI&&qh.c+v.dc>B)X;
J diff=qI?-J(v.dc):v.dx.g-max(qh.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])X;v.apply();++applied;zl();if(qI&&qx)I;}}}
alignas(64)F W[N][N],oldW[N];J qL;qa Mast{F lo[N],hi[N],k0[N],zf[N][N];ll y0[N][N];qk load(){
for(F x=1;x<=n;x++){F a=0,b=0;ll z=0;for(F i=1;i<=n;i++)if(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}qw if(!zt[x][i]&&V[x].r>V[i].l){zf[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(zf[x],zf[x]+b);y0[x][a]=z;
for(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+zf[x][t];}}ll cone(F x,F y){
F a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)I 1LL<<55;qf(a<b){F t=(a+b)/2;
if(zf[x][t-k0[x]]+zf[y][t+1-k0[y]]<0)a=t+1;qw b=t;}
F d=zt[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);I max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];qk initW(){qL=max(qh.g,1);F u[N]={},v[N]={};static qe good[N][N];
for(F x=1;x<=n;++x)for(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=qo;
for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*qL*E[x][y].e);Mast::load();
for(F x=1;x<=n;x++)for(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(min(Y*.47,Mast::cone(x,y)*(qL*invB*.22)));W[x][y]-=wk[x][y];}for(F it=0;it<3;++it){
for(F x=1;x<=n;++x){F a[N],t=0;for(F y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}for(F y=1;y<=n;++y){F a[N],t=0;
for(F x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64)float noise[8192];qb J jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
I noise[j];}long long chains,steps,imps,qY;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
qk initSpan(){for(F h=0;h<=10;++h)for(F x=1;x<=n;++x)spanCap[h][x]=h==10?n:min(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,zh=0,arcExact=5;J arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
qn Arm{F floor[N],qr[N],mid[N],ok[N];}armF,armR;qa Pend{F mode=7,span=99,capacity=3;
J weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qn Hold{
F qc=0,x[3],y[3];F pos(F j=0)Z{I j>=qc?-1:ix[x[j]];}
F debt(F j=0)Z{I j>=qc?0:max(0,-W[x[j]][y[j]]);}J rebate()Z{
ql v=[&](F i){I zp(debt(i)-minimum*Y,0.,ceiling*Y);};I weight*v(0);}
qe apply(Z Move&q,F&p){F*a=qh.a;F r[7],m=0,qZ=-1;ql key=[&](F j){I oldW[a[j]];};
for(F i=0;i<qc;++i){F z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(qZ<0)qZ=z;}qw++cut;}
qe changed=qZ>=0&&key(qZ)+margin*Y<min(0,key(p));if(changed){++promoted;p=qZ;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;qc=0;for(F i=0;i<m;++i){
F z=r[i],v=key(z);if(z==p||v>=-minimum*Y)X;F j=qc;if(j==capacity&&oldW[x[j-1]]<=v)X;
if(j==capacity)--j;qw++qc;qf(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}I changed;}};}qa qg{qz F S=1<<23;F now,quota[2]={51,51},balance[2];
J toll[2]={.30,.08};qb F code(F x){I(S/2-x)>>23;}qb F age(F i){I i!=now;}
qb F lift(F&a,F&b,F&c,F&d,F m){F r=code(m),qX=age(r);if(!balance[qX])I-1;
if(m==a)a+=r*S;qw if(m==b)b+=r*S;qw if(m==c)c+=r*S;qw d+=r*S;I qX;}qn Entry{F*where,qD;};
qn Book{Entry a[512];F used=0;qk mark(F&x,F d){a[used++]={&x,x};x+=d;}qk undo(F b=0){
qf(used>b){ql[p,v]=a[--used];*p=v;}}qk post(F&x){if(x<-S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}qn Repair{F f[3],g[3],owed;J extra=0.,discount=0.,low,cap;qe qO;
qk prepare(Z Pend::Hold&wait,qe two,F k=0){
owed=wait.qc;for(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
qO=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*Y;cap=Pend::ceiling*Y;
extra=beta*max(g[0]+discount*zp(g[1]-low,0.,cap),discount*cap)+.01;}
qb J add(F a,F b,F c,F d,F x,F y,F z,F t=0){F qZ[2]={},s=0;for(F i=0;i<owed&&s<2;++i){
F h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)qZ[s++]=g[i];}F j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
F one=zp(-min(j,k),0,250000),two=zp(-min(l,m),0,250000);F p=max({two,min(qZ[0],one),qZ[1]});
I beta*(max(0,qZ[0]-one)+discount*zp(p-low,0.,cap));}F qm;J beta,temp,coeff;
J qJ,qW;Move zu,backup;F qr,zg;qb qk offer(J h,F a,F b,F c,F d,F nx){
if(h>qJ){qW=qJ;backup=zu;zg=qr;qJ=h;zu.a=a;zu.b=b;zu.c=c;zu.d=d;qr=nx;}qw{
qW=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;zg=nx;}}
template<qe reverse>qb qk tryIt(F a,F b,F d){++qY;F*p=qh.a;
F x=W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];F za=min(x,min(y,z)),paid=-1;if(za<-qg::S/2){
F zero=0;paid=qg::lift(x,y,z,zero,za);za=min(x,min(y,z));if(paid<0||za<-qg::S/2)I;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(qh.c+dc>B)I;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,za))-coeff*dc+temp*jitter();
if(paid>=0)h-=qg::toll[paid]*Y;if(qO&&h>qW-extra)h+=add(a,b,b,d,x,y,z);
if(h>qW)offer(h,a,b,b,d,za==x?a:za==y?d:a+d-b);}template<qe reverse>qb qk doSwap(F i,F j){
++qY;F*p=qh.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F za=min(min(x,y),min(z,t)),paid=-1;if(za<-qg::S/2){paid=qg::lift(x,y,z,t,za);
za=min(min(x,y),min(z,t));if(paid<0||za<-qg::S/2)I;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(qh.c+dc>B)I;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,za))-coeff*dc+temp*jitter();
if(paid>=0)h-=qg::toll[paid]*Y;if(qO&&h>qW-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>qW)offer(h,i-1,i,j-1,j,za==x?i-1:za==y?i:za==z?j-1:j);}
template<F side>qb F flank(Arm&f,Z F*qT,F tau){
Z F x=side>0?qm:n-qm,zi=n-x;F*p=qh.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
for(F t=1;t<=zi;++t){F i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qm;
F tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl[j]:sr[j],zr=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,zr);f.floor[t]=flat=min(flat,left);F z=left;for(F y:(side>0?V[p[j]].pre:V[p[j]].suc)){
F s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);qw if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}F top=0,take=zi+1,qr=zi+1,qc=0;F follow[N];for(F t=zi;t>=1;--t){
f.qr[t]=qr;if(f.ok[t])qr=t;follow[t]=take;if(in[t])take=t;}f.qr[0]=qr;for(F t=zi-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;qf(top&&block[stack[top-1]]>=t)--top;
F qt=min(t+min(room[t],qT[t]),top?stack[top-1]-1:zi);qc+=qt-t;if(f.ok[t]){
if(side>0)for(F u=t+1;u<=qt;++u)tryIt<M>(qm,qm+t,qm+u);
qw for(F u=t+1;u<=qt;++u)tryIt<qo>(qm-u,qm-t,qm);}qw{
if(side>0)for(F u=follow[t];u<=qt;u=follow[u])tryIt<M>(qm,qm+t,qm+u);
qw for(F u=follow[t];u<=qt;u=follow[u])tryIt<qo>(qm-u,qm-t,qm);}}I qc;}
qb qk filtered(Z F*qT){F tau=F(-Y*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll qD=qY;F qc=flank<1>(armF,qT,tau);qc+=flank<-1>(armR,qT,tau);F cap=n-qm;
for(F t=1;t<=qm;++t){cap=min(cap,armR.mid[t]);qf(cap&&armF.floor[cap]<t)--cap;if(!cap)qu;
F qt=min(qT[t],cap);qc+=qt;if(armR.ok[t]){for(F u=1;u<=qt;++u)tryIt<M>(qm-t,qm,qm+u);}
qw for(F u=armF.qr[0];u<=qt;u=armF.qr[u])tryIt<M>(qm-t,qm,qm+u);}
zh=(zh*15+qc)/16;arcPairs+=qY-qD;arcWould+=qc;}qk scan(){qW=qJ=-1e100;
Z F*qT=spanCap[zd(1000)<full?10:zd(10)];Z F x=qm;F*p=qh.a;if(zd(100)<swapprob){
for(F i=max(1,x);i<=min(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);for(F j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)X;doSwap<qo>(j,i);}if(j>i+1){if(le(p[j])>i)X;doSwap<M>(i,j);}}}}
if(arcMode==2||(arcMode&&zh>=arcGate&&zd(100)>=arcExact)){filtered(qT);I;}ll from=qY;F cap=n;
for(F b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)qu;F qt=min(b+min(cap,qT[b-x]),n);
if(le(p[b+1])>x+1)X;tryIt<M>(x,b,b+1);for(F d=b+2;d<=qt;++d){if(sl[d]<b-x)qu;qe bad=M;
for(F j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=qo;qu;}if(bad)qu;tryIt<M>(x,b,d);}}cap=n;
for(F b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)qu;F beg=max(b-min(cap,qT[x-b]),0);if(ri(p[b])<x)X;
tryIt<qo>(b-1,b,x);for(F a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qu;qe bad=M;
for(F j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=qo;qu;}if(bad)qu;tryIt<qo>(a,b,x);}}cap=n;
for(F a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);for(F j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)qu;
F qt=min(n,x+min(cap,qT[x-a]));for(F d=x+1;d<=qt;++d){if(sl[d]<x-a)qu;tryIt<M>(a,x,d);}}
zh=(15*zh+F(qY-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>qe cross(Repair&f,Z Move*ze=nullptr){Z F x=D>0?f.qm:n-f.qm;F*p=qh.a;
ql qX=[](F i){I D>0?i:n+1-i;};ql node=[&](F i){I p[qX(i)];};
ql qL=[&](F i,F j){I D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
ql rm=[](F i){I D>0?sr[i]:sl[n+1-i];};ql lm=[](F i){I D>0?sl[i]:sr[n+1-i];};
qn Chord{F a,c,v,w;J key;};Chord list[10];F qc=0;ql top=[&](F a,F c){if(!rm(a+1))I;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)I;F v=qL(a,c),w=qL(c,a);if(ze){F za=min(v,w);
if(za>=-qg::S/2||qg::code(za)!=qg::now||!qg::balance[0])I;
za==v?v+=qg::now*qg::S:w+=qg::now*qg::S;if(min(v,w)<-qg::S/2)I;
list[qc++]={a,c,v,w,0.};I;}if(min(v,w)<-qg::S/2)I;
J key=v+w-qL(a,a)-qL(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(qc==topChord&&key<=list[qc-1].key)I;F idx=qc<topChord?qc++:qc-1;
qf(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(ze){++ropen;
F h[]={ze->a,ze->a+ze->d-ze->b,ze->d};for(F j=0;j<3;++j)for(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}qw if(x<n){
for(F c=x+2;c<n;++c)top(x,c);for(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];qe won=M;for(F u=0;u<qc;++u){
++chordReps;ql[a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;for(F d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)qu;qe bad=M;if(d>c+1)for(F y:(D>0?V[node(d)].pre:V[node(d)].suc)){
F t=qX(ix[y]);if(t>a&&t<=c){bad=qo;qu;}}if(bad)qu;hi=d;}if(hi==c)X;ml[c]=mr[c]=n;
for(F i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(F b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)qu;
for(F y:(D>0?V[node(b)].suc:V[node(b)].pre)){F t=qX(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)X;
F qt=min({hi,b+lim,b+len+mr[b]});for(F d=max(c+1,b+len-ml[b]);d<=qt;++d){if(b==a+1&&d==c+1)X;
++chordPairs;rpairs+=ze!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(qh.c+dc>B)X;F m=qL(b,d),t=qL(d,b);
F za=min(min(v,w),min(m,t));if(za<-qg::S/2)X;
J z=v+w+m+t-qL(a,a)-qL(b,b)-qL(c,c)-qL(d,d)-f.coeff*dc-f.beta*max(-250000,min(za,0))+f.temp*jitter();
if(ze){++rok;z-=qg::toll[0]*Y;}
if(f.qO&&z>f.qJ-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.qJ){
f.backup=f.zu;f.zg=f.qr;f.qW=f.qJ;f.qJ=z;won=qo;
if(D>0){f.zu.a=a;f.zu.b=b;f.zu.c=c;f.zu.d=d;}qw{f.zu.a=n-d;f.zu.b=n-c;f.zu.c=n-b;f.zu.d=n-a;}
F where=za==v?a:za==w?a+d-b:za==m?d:a+d-c;f.qr=D>0?where:n-where;}}}}if(ze&&won)++rhits;I won;}
qa Learn{J out[N],in[N],err=0;ll samples=0,refreshed=0;qn Note{F x,y,w;J qj;};
Note notes[128];F qc=0,every=2100,zi=0;F prior[N][N],blend=1;J rho=.039,seen=.1,debt=.25,ridge=.03;
qk init(){for(F i=0;i<=n;++i)zk(prior[i],W[i],qQ W[i]);}qk sample(F k,J qj){
F x=qh.a[k],y=qh.a[k+1];notes[qc++]={x,y,prior[x][y],qj};}qk finish(qe truncated){
J future=notes[qc-1].qj;for(F i=qc-1;i>=0;--i){ql[x,y,w,qj]=notes[i];if(i+1<qc||!truncated){
J gap=(future-qj)*qL;J estimate=(-w+out[x]+in[y]);if(estimate>seen*Y){
J e=zp(gap-estimate,-Y,Y);++samples;err+=abs(e);
out[x]=zp((1.-rho*ridge)*out[x]+rho*e,-debt*Y,debt*Y);
in[y]=zp((1.-rho*ridge)*in[y]+rho*e,-debt*Y,debt*Y);}}future=max(future,qj);}qc=0;}
qk sync(){if(steps-zi<every)I;++refreshed;zi=steps;
F x[N],y[N];for(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
for(F i=0;i<=n;++i)for(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F*p=qh.a;for(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}qa Flux{
qz F CAP=4096,ITEM=CAP*4,HASH=8192;zs U=uint64_t;qn Mask{U a[8]{};
qk set(F i){a[i>>6]|=U(1)<<(i&63);}qk del(F i){a[i>>6]&=~(U(1)<<(i&63));}
qe has(F i)Z{I(a[i>>6]>>(i&63))&1;}qe intersects(Z Mask&b)Z{
U v=0;for(F j=0;j<8;++j)v|=a[j]&b.a[j];I v!=0;}};qn Group{Mask qG,zv;U pre[16],zb;F d,head,alt;
qe anchor;};qn Label{ll dc;J val;float zo;F qZ,group,k,qr;};Group GA[CAP],GB[CAP];
Label pool[ITEM],zj[CAP];F links[N][CAP],qX[HASH],items,groups;Mask need[N],qP[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
J w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qe rev;
F rounds=7,sequence=0;J mobility=0,freedom=89;J used=0.,late=.862;
F beam=640,radius=120,qT=12,preserve=1;qb F rk(F x){I rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;J tangent,gain;Plan zc;
F atB[N],rankB[N],preB[N],sucB[N];qe weighted=M;J share=.285,zw=0.,bval[N];qk zg(){zw=0.;
for(F t=1;t<=n;++t){F x=zc.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;for(F i=0;i<=n;++i){J v=max(mean,w[i][sucB[i]]);bval[i]=v;zw+=share*(v-arc[i]);}}
qb J credit(F k,Z Mask&r){F x=sucB[k];J a=k==n||r.has(k+1)?arc[k]:mean;
J b=!x||r.has(x)?bval[k]:mean;I a+share*(b-a);}qb F diffB(Z Group&z,F t,F k){
I z.alt+z.qG.has(atB[t])-(rankB[k]<=t);}qk prepare(){F*p=qh.a;
Group&qS=GA[0];qS={};qS.anchor=qo;qS.head=0;zj[0]={0,0.,0.f,0,0,0,-1};groups=1;
J q=.000002*max(qh.g,1);coef=max(qh.g,1)*invB;mean=0.;U x=1399123439;for(F i=0;i<=n;++i){
qP[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*qL*r)-q*r;
if(w[i][j]>=Y*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*Y;zg();for(F i=1;i<=n;++i){F u=p[rk(i)];Z Node&h=V[u];
due[rev?n+1-h.l:h.r].set(i);qP[max(rev?n+1-h.r:h.l,i-radius)].set(i);Z ql&pred=rev?h.suc:h.pre;
if(pred.empty())qS.zv.set(i);for(F v:pred){
F j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}qS.qG.set(i);qS.zb^=token[i];}
zj[0].val=zw-credit(0,qS.qG);for(F t=2;t<=n;++t)for(F q=0;q<8;++q)qP[t].a[q]|=qP[t-1].a[q];
U total=0;for(F j=1;j<=n;++j){if(!(j&31))qS.pre[j/32]=total;total+=op[j];}
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}qb U qD(Z Group&g,F k){F i=k>>5,b=i*4;zn r=zn(g.qG.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
I g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qa Fare{
J share=.41,cap=1.25;float future[N][N];qk init(){for(F i=1;i<=n;++i){
F x=qh.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll qH=0;for(F t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
qH+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);qH=max(qH,0LL);}qw qH=0;
future[t][i]=float(share*min(cap*Y,coef*qH));}}}qb J subtotal(Z Group&g,F t,F first){
if(first>t)I 0.;J q=0.;for(F i=first>>6;i<=(t>>6);++i){
U qV=g.qG.a[i];if(i==t>>6)qV&=~U(0)>>(63-(t&63));
qf(qV){q+=future[t][64*i+qi(qV)];qV&=qV-1;}}I q;}}qb float trim(){
if(items<=beam)I-1e30f;
nth_element(pool,pool+beam,pool+items,[](Z Label&a,Z Label&b){I a.zo>b.zo;});items=beam;
I pool[beam].zo;}qe optimize(J qt){J old=qv;prepare();Fare::init();Group*qO=GA,*qr=GB;
for(F t=1;t<=n;++t){if(cpu()>=qt)I M;items=0;float worst=-1e30f;for(F g=0;g<groups;++g){
if(!(g&255)&&cpu()>=qt)I M;Group&z=qO[g];++scans;F f=0,qA=0;for(F i=0;i<8;++i){
U qV=z.qG.a[i];if(!f&&qV)f=i*64+qi(qV);U d=qV&due[t].a[i];if(d){
if(qA||(d&(d-1))){qA=-1;qu;}qA=i*64+qi(d);}}if(qA<0)X;
if(t-f>radius){if(qA&&qA!=f)X;qA=f;}J fare=Fare::subtotal(z,t,f);
F d=z.d+z.qG.has(t);ql add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>qT)I;
U a=qD(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);J val=-1e100;F sel=-1;
for(F h=z.head;h>=0;h=zj[h].qr){++joined;J r=zj[h].val+w[zj[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.qG.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];if(z.qG.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.qG);
J env=weighted?nd+share*(bd-nd):J(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+Y*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)I;
pool[items++]={zj[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(qA){
if(z.zv.has(qA)&&qP[t].has(qA))add(qA);}qw{for(F i=0;i<8;++i){
U qV=z.zv.a[i]&qP[t].a[i];if(!qV)X;if(gate>-9.){U can=0;
for(F h=z.head;h>=0;h=zj[h].qr)can|=cand[zj[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);qV&=can;}
qf(qV){F k=i*64+qi(qV);qV&=qV-1;add(k);}}}}if(!items)I M;trim();survive+=items;
if(t==n)qu;zy(qX,0,qQ qX);groups=0;for(F h=0;h<items;++h){ql u=pool[h];F k=u.k;
links[t][h]=(u.qZ<<9)+k;Z Group&z=qO[u.group];Mask r=z.qG;r.del(k);
U zb=z.zb^token[k];F idx=zb&(HASH-1);qf(qX[idx]){ql&old=qr[qX[idx]-1];
if(old.zb==zb&&!memcmp(&old.qG,&r,qQ r))qu;idx=(idx+1)&(HASH-1);}if(!qX[idx]){
Group&y=qr[groups];qX[idx]=++groups;y=z;y.zb=zb;y.qG=r;y.alt=diffB(z,t,k);
y.d=u.qr;y.head=-1;y.anchor=!y.d;y.zv.del(k);for(F i=0;i<cnt[k];++i){
F v=succ[k][i];if(!r.intersects(need[v]))y.zv.set(v);}for(F i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group&y=qr[qX[idx]-1];u.qr=y.head;y.head=h;u.val-=credit(k,r);zj[h]=u;}swap(qO,qr);}
++completed;tangent=-1e90;F at=-1;
for(F i=0;i<items;++i)if(pool[i].val>tangent&&qh.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)I M;
Plan trial=qh;trial.a[rk(n)]=qh.a[rk(pool[at].k)];
for(F i=n-1,h=pool[at].qZ;i;--i){F z=links[i][h];trial.a[rk(i)]=qh.a[rk(z&511)];h=z>>9;}trial.zx();
if(trial.qj()>qv+1e-14){++wins;qH=trial;qv=trial.qj();
gain+=100.*(exp(qv)-exp(old))/(Q+100000*(n-1));}I qo;}qe recorded=M;qk capture(J qE){
if(!recorded&&qE>=.25){zc=qH;recorded=qo;}}qk final(J qt){J qN=cpu();
if(qN+.004>=qt)I;qh=qH;qM();mobility=0.;if(!recorded)zc=qh;for(F i=1;i<=n;++i){F x=qh.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)I;
J stop=qN+(qt-qN)*(mobility>53?.55:.92);J factor=sqrt(480./n)*zp(sqrt((stop-qN)/.49),.25,1.1);
F base=zp(F(beam*factor),64,1800),miss=0;J pace=0.;for(F i=0;i<rounds;++i){J a=cpu(),left=stop-a;
if(left<.004||miss>=3)qu;rev=(i+sequence)&1;qh=qH;qM();weighted=i>=3;beam=base;if(i>=2){
beam=zp(F(base*(.72+uni()*.93)),64,2048);radius=43+zd(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)qu;
beam=min(beam,F(min(3000.,left*.82/pace)));}J mark=qv;if(!optimize(stop))qu;J speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(qv>mark+1e-14)miss=0;qw++miss;}used+=cpu()-qN;}}qa Site{
J qj[N],avg;J bonus(F t){I zp(.83*qj[t],-.65*Y,.65*Y);}
qk note(F t,J qr){J y=max(0.,qr)-max(0,-W[qh.a[t]][qh.a[t+1]]);
J a=zp(y,-2.*Y,2.*Y);avg+=.0017*(a-avg);qj[t]+=.116*(a-avg-qj[t]);}}qa Recourse{
F mode=1,maxBack=5;J margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
qn Pending{Move original,other;F otherPivot,base,qc;J paid,alt;qe valid;
qk reverse(qg::Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(F i:{a,b,c,d})oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];
--Learn::qc;}};}F ctrl=7;J heat=.275,gumb=.067,wide=.94;J goal=.47,tmax=.59,targetEnd=.024,cut=.32;
J coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;qa Cup{
qz F K=4;F owner[N],seen[N],zm,nxt[N],target[N][N],degree[N];F q,task[K][N],qy[K];
qe augment(F i){for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==zm)X;
if(!owner[j]){owner[j]=i;I qo;}}for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==zm)X;
seen[j]=zm;if(augment(owner[j])){owner[j]=i;I qo;}}I M;}qe cover(qe){for(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;for(F j=i+1;j<=n;++j){
F x=qh.a[i],y=qh.a[j];if(zt[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
for(F i=n;i;--i){++zm;augment(i);}q=0;for(F i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;qw++q;
if(q>K||q<2)I M;q=0;for(F i=1;i<=n;++i)if(!owner[i]){qy[q]=0;
for(F j=i;j;j=nxt[j])task[q][++qy[q]]=qh.a[j];++q;}I qo;}}
qa Loom{zs Byte=zn char;qz J neg=-1e90;qz F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],qF[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],zm[N][N],rank0[N],left[4][4][N],zr[4][4][N];qn Arena{F r=0,m=0,c=0;
unique_ptr<J[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qk reserve(F a,F b,F t){
if(r<a)buf.qM(),buf.qM(new J[r=a]);if(m<b)addr.qM(),addr.qM(new F[m=b]);
if(c<t)trace.qM(),trace.qM(new Byte[c=t]);}}arena;J a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,qR,rows,used;qb J fee(F i,F k,F y){
I co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}qk setup(F rad){F id[]={0,1,2,3};
for(F i=0;i<Cup::q;++i)for(F j=0;j<i;++j)if(Cup::qy[id[i]]>Cup::qy[id[j]])swap(id[i],id[j]);
for(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::qy[id[i]]:0;for(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
for(F i=0;i<4;++i){for(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
for(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];for(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;for(F u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}F m=0;for(F i=1;i<=n;++i){
F y=qh.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(F j=1;j<4;++j){F k=0;for(F u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
qf(k<d[0]&&dep[0][j][k+1]<=u)++k;qF[j][u]=dep[j][0][u];finish[j][u]=k;}}
for(F i=1;i<4;++i)for(F j=1;j<4;++j)if(i!=j){F a=0,b=0;for(F u=0;u<=d[i];++u){
qf(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;qf(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;zr[i][j][u]=b;}}F l=0,h=0;for(F i=0;i<=m;++i){qf(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qf(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
J g=max(1,qh.g);co=g*invB;ql qI=[&](F u,F v){I E[u][v].g-.000002*g*E[u][v].e;};
for(F v=1;v<=n;++v){J base=qI(x[ch[v]][r[v]-1],v);for(F u=0;u<=n;++u)w[u][v]=qI(u,v)-base;}
for(F u=0;u<=n;++u)for(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
zs D2[[gnu::vector_size(16)]]=J;zs I2[[gnu::vector_size(16)]]=long long;
qb D2 load(Z J*p){D2 v;zk(&v,p,16);I v;}
qb I2 readTag(Z ll*p){I2 v;zk(&v,p,16);I v;}
qb qk store(qk*p,Z ql&v){zk(p,&v,16);}qb D2 mx(D2 x,D2 y){I x>y?x:y;}
J solve(F rad,Plan&out,J qt){qR=rows=used=why=0;if(!Cup::cover(M)||Cup::q>4){why=2;I neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
J*buf=arena.buf.get();F*addr=arena.addr.get();Byte*trace=arena.trace.get();zy(zm,-1,qQ zm);
F v[4]={},step[]={0,0,C,1};for(F&u=v[1];u<A;++u)
for(F v2=left[1][2][u];v2<=zr[1][2][u];++v2){v[2]=v2;
for(F v3=max(left[1][3][u],left[2][3][v2]),e=min(zr[1][3][u],zr[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=qt){why=1;I neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
for(F i=1;i<4;++i){F j=v[i];l=max(l,max(qF[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)X;if(qR+p-l+1>cap){why=3;I neg;}addr[u*B*C+id]=qR-l;Byte*path=trace+qR;
qR+=p-l+1;ll tag[N];zy(tag+l,0,(p-l+1)*qQ(ll));J*dst=buf+id*K;
F zi[]={0,x[1][u],x[2][v2],x[3][v3]};for(F i=1;i<4;++i){J*row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;X;}F j=v2-(i==2),k=v3-(i==3);
if(zm[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);X;}F ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);X;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=zi[i];J f=0;
for(F c=1;c<i;++c)f+=fee(c,v[c],y);J d1=i==1?0:w[zi[1]][y],d2=i==2?0:w[zi[2]][y],d3=i==3?0:w[zi[3]][y];
J*src=dst-step[i]*K;F k0=ll;for(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(F k=k0;k<=rr;++k){
J e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];for(F k=l+1;k<=p;++k){
J e0=dst[k-1],e1=dst[sz+k-1]+b[zi[1]][k],e2=dst[2*sz+k-1]+b[zi[2]][k],e3=dst[3*sz+k-1]+b[zi[3]][k];
J p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;zm[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}J qH=neg;F h=-1;
for(F i=0;i<4;++i)if(buf[(i+1)*sz-1]>qH)qH=buf[(i+1)*sz-1],h=i;if(h<0){why=4;I neg;}
for(F i=0;i<4;++i)v[i]=d[i];out=qh;for(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "DI.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g=max(1,qh.g),real=out.g-qh.g-co*(out.c-qh.c)-g*.000002*(out.e-qh.e);I real;}}qa Loom{
F radius=8,passes,wins,all;J spent,saved;qe small(){F stack[4],c=0;for(F i=1;i<=n;++i){
F x=qH.a[i],j=0;for(;j<c;++j){F z=stack[j];if(zt[z][x]||V[z].r<=V[x].l)qu;}if(j==c){if(c==4)I M;
stack[c++]=x;}}I qo;}qk run(J qt){J qF=cpu();if(qF+.01>=qt||!small())I;qh=qH;
if(!Cup::cover(M))I;F qR=1;for(F i=0;i<Cup::q;++i)qR*=Cup::qy[i]+1;
F rad=qR<(qt-qF)*25.e6?n:min(n,radius);F miss=0;for(F i=0;i<20&&miss<2&&cpu()+.005<qt;++i){Plan out;
J gain=solve(rad,out,qt-.003);if(why)qu;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.qj()>qv+1.e-13){J old=qv;qh=out;zl();++wins;miss=0;
saved+=100.*(exp(qv)-exp(old))/(Q+100000.*(n-1));}qw{if(rad==n)qu;rad=min(n,rad*2);++miss;}}
spent=cpu()-qF;}}qa DimerEngine{
zs Bits=bitset<N>;
qn Group{F x,y,O,P,L,R;Bits child,zc;};
qn Bowl{F t,pre,post,off;Group v[N];F a[N],at[N],O[N],P[N],lw[N],rw[N];Edge seam[N];ll C;F G,R;};
F waves,checked,legal,adopted,full,increases,independent;J elapsed,peak;
Edge edge(Z Bowl&f,F a,F b){
F u=a?f.v[a].y:f.pre,v=b<=f.t?f.v[b].x:f.post;
I E[u][v];
}
qe setup(Bowl&f,Z Plan&qS,F off,F qB){
f.off=off;f.t=(n-off)/qB;
f.pre=off?qS.a[off]:0;f.post=off+qB*f.t<n?qS.a[off+qB*f.t+1]:0;
if(f.t<2||f.t+1>=N)I M;
F group[N]={};f.a[0]=0;f.a[f.t+1]=f.t+1;
for(F i=1;i<=f.t;++i){
F t=off+qB*(i-1)+1,x=qS.a[t],y=qS.a[t+qB-1];Group&g=f.v[i];
g.x=x;g.y=y;g.O=g.P=0;g.L=1;g.R=f.t;f.a[i]=i;
for(F j=0;j<qB;++j){F z=qS.a[t+j];group[z]=i;g.O+=V[z].o;g.P+=V[z].p;
F e=V[z].l-off-j-1,l=V[z].r-off-j-1;
g.L=max(g.L,e>0?1+(e+qB-1)/qB:1);g.R=min(g.R,1+l/qB);
}
if(g.L>i||g.R<i)I M;
}
for(F x=1;x<=n;++x)if(group[x])for(F z:V[x].suc){
F a=group[x],b=group[z];if(b&&a!=b){if(a>b)I M;f.v[a].child.set(b);f.v[b].zc.set(a);}
}
f.C=qS.c;f.G=qS.g;f.R=qS.e;I qo;
}
qk zq(Bowl&f,F a,F b){
for(F t=a;t<=b;++t){F x=f.a[t];f.at[x]=t;f.O[t]=f.O[t-1]+f.v[x].O;f.P[t]=f.P[t-1]+f.v[x].P;
f.lw[t]=t-f.v[x].L;f.rw[t]=f.v[x].R-t;f.seam[t-1]=edge(f,f.a[t-1],x);}
f.seam[b]=edge(f,f.a[b],f.a[b+1]);
}
qn Patch{F l,i,j,r;ll qI;Edge zf;};
qe zw(Z Bowl&f,F a,F b,F d){
if(!d)I qo;Z F*z=d>0?f.rw:f.lw;d=abs(d);
for(F i=a+1;i<=b;++i)if(z[i]<d)I M;
I qo;
}
qe permits(Z Bowl&f,Z Patch&q){
Z F a=q.l,b=q.i,c=q.j,d=q.r;
if(!zw(f,a,b,d-b)||!zw(f,b,c,(d-c)-(b-a))||!zw(f,c,d,a-c)){
if(b!=c)I M;
if(!zw(f,a,b,d-b)||!zw(f,b,d,a-b))I M;
}
Bits mid,zr,first;
for(F i=b+1;i<=c;++i)mid.set(f.a[i]);for(F i=c+1;i<=d;++i)zr.set(f.a[i]);
ql latter=mid|zr;
for(F i=a+1;i<=b;++i)if((f.v[f.a[i]].child&latter).any())I M;
if(b!=c)for(F i=b+1;i<=c;++i)if((f.v[f.a[i]].child&zr).any())I M;
I qo;
}
qn IntervalIndex{
static qz F K=10;
uint8_t logs[N];
int16_t L[K][N],R[K][N];
Bits pref[N],bad[K][N];
qe has;
qk qM(Z Bowl&f){
Z F n=f.t;has=M;pref[0].qM();logs[0]=logs[1]=0;
for(F i=1;i<=n;++i){
if(i>1)logs[i]=logs[i>>1]+1;
L[0][i]=f.lw[i];R[0][i]=f.rw[i];bad[0][i]=f.v[f.a[i]].child;has|=bad[0][i].any();
pref[i]=pref[i-1];pref[i].set(f.a[i]);
}
for(F k=1;1<<k<=n;++k){Z F h=1<<(k-1);
for(F j=1;j+2*h-1<=n;++j){
L[k][j]=min(L[k-1][j],L[k-1][j+h]);R[k][j]=min(R[k-1][j],R[k-1][j+h]);
if(has)bad[k][j]=bad[k-1][j]|bad[k-1][j+h];
}
}
}
qe movable(Z Bowl&f,F a,F b,F dist)Z{
if(a==b||!dist)I qo;Z F*z=dist>0?f.rw:f.lw;dist=abs(dist);
if(z[a+1]<dist||z[b]<dist)I M;
if(b-a<=2)I qo;
F k=logs[b-a],high=b-(1<<k)+1;ql&w=z==f.rw?R:L;
I w[k][a+1]>=dist&&w[k][high]>=dist;
}
qe hits(F a,F b,F l,F r)Z{
if(!has||a==b||l==r)I M;
Z F k=logs[b-a],high=b-(1<<k)+1;
I((bad[k][a+1]|bad[k][high])&(pref[r]^pref[l])).any();
}
qe permitted(Z Bowl&f,Z Patch&q)Z{
Z F a=q.l,b=q.i,c=q.j,d=q.r;
I movable(f,a,b,d-b)&&movable(f,c,d,a-c)&&movable(f,b,c,(d-c)-(b-a))&&!hits(a,b,b,d)&&!hits(b,c,c,d);
}
};
qk evaluate(Z Bowl&f,Patch&q){
Z F a=q.l,b=q.i,c=q.j,d=q.r;Z F*p=f.a;
ql e=[&](F i,F j){I edge(f,p[i],p[j]);};
q.qI=ll(f.O[d]-f.O[b])*(f.P[b]-f.P[a])-ll(f.O[b]-f.O[a])*(f.P[d]-f.P[b]);
if(b==c)q.zf=e(a,b+1)+e(b,d+1)+e(d,a+1)-f.seam[a]-f.seam[b]-f.seam[d];
qw{
q.zf=e(a,c+1)+e(d,b+1)+e(c,a+1)+e(b,d+1)-f.seam[a]-f.seam[b]-f.seam[c]-f.seam[d];
q.qI+=ll(f.O[d]-f.O[c])*(f.P[c]-f.P[b])-ll(f.O[c]-f.O[b])*(f.P[d]-f.P[c]);
}
}
qk apply(Bowl&f,Z Patch&q){
F a=q.l,b=q.i,c=q.j,d=q.r;
if(b==c)rotate(f.a+a+1,f.a+b+1,f.a+d+1);
qw{F u[N],z=0;for(F i=c+1;i<=d;++i)u[z++]=f.a[i];for(F i=b+1;i<=c;++i)u[z++]=f.a[i];for(F i=a+1;i<=b;++i)u[z++]=f.a[i];
copy(u,u+z,f.a+a+1);
}
f.C+=q.qI;f.G+=q.zf.g;f.R+=q.zf.e;zq(f,a+1,d);
}
J qj(ll c,F g,F r){I(g==0&&n>1?-60.:log((J)max(1,g)))-c*invB-.000002*r;}
qe verified(Plan&p){
Bits used;
for(F i=1;i<=n;++i){F x=p.a[i];if(x<1||x>n||used[x]||V[x].l>i||V[x].r<i||(anc[x]&~used).any())I M;used.set(x);}
I p.c<=B;
}
qe solve(Plan&out,Z Plan&qS,F off,F qB,F mode,J qt,F frames=0){
Z J t0=cpu();if(n<12||qt-t0<.006)I M;
Bowl f{};if(!setup(f,qS,off,qB)||f.C>B)I M;zq(f,1,f.t);
Z F m=f.t;F keep[N]={};ll lc=f.C;F lg=f.G,lr=f.R;
Z J baseline=qj(lc,lg,lr);J qH=baseline;qe found=M;
F qp[N][36]={},num[N]={};
if(mode&2){
for(F i=1;i<=m;++i){F qy=0;pair<float,F>q[N];
for(F j=1;j<=m;++j)if(i!=j&&!f.v[i].zc[j]&&f.v[i].L+1<=f.v[j].R&&f.v[i].R+1>=f.v[j].L){
ql e=edge(f,i,j);q[qy++]={float(-e.g+qS.g*.000002*e.e),j};
}
Z F t=min(qy,32);if(qy>t)nth_element(q,q+t,q+qy);sort(q,q+t);num[i]=t;
for(F j=0;j<t;++j)qp[i][j]=q[j].qW;
if(!(i&15)&&cpu()>=qt)I M;
}
}
#line 612 "DI.cpp"
 #ifndef DIMER_INDEX_CONTROL
IntervalIndex fast;fast.qM(f);
#endif
for(F tick=0;frames?tick<frames:cpu()<qt;++tick){
J phase=frames?tick/J(frames):zp((cpu()-t0)/(qt-t0),0.,1.);
J temp=(.18*(1.-phase)+.025)*Y;
++waves;
for(F h=0;h<512;++h){
F x=1+zd(m),y=0,type=zd(6);
if(type>=4&&num[f.a[x]])y=f.at[qp[f.a[x]][zd(min(14,num[f.a[x]]))]];
if(!y){Z F radius=(rng()&3)?min(14,m-1):m-1;F l=max(1,x-radius),r=min(m,x+radius);y=l+zd(r-l+1);}
if(x==y)X;
if(x>y)swap(x,y);
Patch q{x-1,x,x,y};
if(type==0)q.i=q.j=y-1;
if(type==2)q.i=q.j=x+zd(y-x);
if(type==3&&(mode&1)&&y-x>=2){q.j=y-1;q.i=x+zd(q.j-x+1);if(q.i==q.j)q.j=q.i;}
++checked;
#ifdef DIMER_INDEX_CONTROL
if(!permits(f,q))X;
#else
if(!fast.permitted(f,q))X;
#endif
++legal;evaluate(f,q);
Z ql e=q.zf;if(f.C+q.qI>B)X;
Z J d=e.g-max(1,f.G)*(.000002*e.e+invB*q.qI);
if(d<0&&d<temp*logt[rng()&65535])X;
apply(f,q);++adopted;
#ifndef DIMER_INDEX_CONTROL
fast.qM(f);
#endif
J z=qj(f.C,f.G,f.R);
if(z>qH+1.e-13){qH=z;copy(f.a+1,f.a+m+1,keep+1);lc=f.C;lg=f.G;lr=f.R;found=qo;++increases;}
}
}
elapsed+=cpu()-t0;if(!found)I M;
out=qS;for(F i=1;i<=m;++i){F u=keep[i],j=off+qB*(i-1)+1;
for(F h=0;h<qB;++h)out.a[j+h]=qS.a[off+qB*(u-1)+1+h];}
out.zx();if(out.c!=lc||out.g!=lg||out.e!=lr||!verified(out))I M;
++full;peak=max(peak,qH-baseline);I qo;
}
}
qk chained(J qt){if(cpu()>=qt)I;qh=qH;qM();initW();Learn::init();
for(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qF=cpu(),blockT=heat*Y;for(F i=0;i<=n;++i)oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,zm=0;J now=qF;qf(qo){
if((chains&15)==0||qY-zm>=250000){now=cpu();zm=qY;}if(now>=qt)I;
J qE=(now-qF)/(qt-qF);
static qe gapMove=M;
if(!gapMove&&n>=43&&qE>.42&&qt-now>.37){
gapMove=qo;Plan q;
F qB=2;
#ifdef DIMER_UNIT
qB=1;
#endif
Z J t0=cpu();
if(DimerEngine::solve(q,qH,0,qB,3,min(qt-.081,t0+.093))&&q.qj()>qv+1.e-13){qh=q;zl();qM();for(F i=0;i<=n;++i)oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];}
if(cpu()+.025<t0+.177&&DimerEngine::solve(q,qH,1,qB,3,min(qt-.081,t0+.177))&&q.qj()>qv+1.e-13){qh=q;zl();qM();for(F i=0;i<=n;++i)oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];}
now=cpu();if(now>=qt)I;qE=(now-qF)/(qt-qF);
}
Flux::capture(qE);if(Flux::rounds&&qE>=Flux::late){
Plan current=qh;J old=qv;Loom::run(qt);Flux::final(qt);qh=qv>old+1e-12?qH:current;qM();
for(F i=0;i<=n;++i)oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];Flux::rounds=0;now=cpu();if(now>=qt)I;
qE=(now-qF)/(qt-qF);}Repair r{};r.qm=zd(n+1);F tour=(ctrl&2)?zd(tourMax):3;
for(F j=0;j<tour;++j){F d=zd(n+1);ql w=[](F k){I W[qh.a[k]][qh.a[k+1]];};if(w(d)<w(r.qm))r.qm=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+zd(dband):4+zd(14);Move trail[64];
qg::Book book;copy_n(qg::quota,2,qg::balance);ql forbid=[&](F e){
F x=qh.a[e],y=qh.a[e+1];F*p=&W[x][y];book.mark(*p,-qg::S*(1+qg::now));};
J T=(ctrl&1)?blockT:Y*(heat*(1.-qE)+.006*qE);Plan keep,origin=qh;
J orig=qh.qj(),record=qv;J kbest=-1e100;F changed=0;Recourse::Pending qs{};
Pend::Hold wait{},saved{};qe switched=M,armed=M,had=M,waiting=M,contains=M;
qe visited=M,pickedBackup=M;for(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=Y*gumb*(1.-roll*qE)*uni();r.coeff=qh.g*invB;qg::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&qg::balance[0]&&zd(100)<rescueProb){ql p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}qw if(rng()&1)cross<1>(r,p);qw cross<-1>(r,p);}
if(zd(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.qm,r.qJ);
if(qs.valid){zs qa Recourse;++offered;J continuation=qs.paid+max(0.,r.qJ);
qe back=continuation+margin*Y<qs.alt+Site::bonus(qs.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&qE>.42;if(back){
++rewound;qs.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qo;
r.zu=qs.other;r.qr=qs.otherPivot;r.qJ=qs.alt;r.qW=-1.e100;++qs.qc;}
qs.valid=M;}if(r.qJ<-1e10)qu;J qD=qh.qj();F oldSize=book.used;qg::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.zu;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
ql update=[&](F i){F&w=W[qh.a[i]][qh.a[i+1]];book.post(w);oldW[qh.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);zl();r.qm=r.qr;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qm);J val=qh.qj();Learn::sample(r.qm,val);
if(val>kbest){keep=qh;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&qs.qc<Recourse::maxBack&&r.qJ-r.qW<Recourse::spread*Y&&k+1<depth){
J paid=(val-qD)*qL;if(paid<r.qW-Recourse::trigger*Y){
qs.original=q;qs.other=r.backup;qs.base=oldSize;qs.paid=paid;qs.otherPivot=r.zg;
qs.alt=r.qW-Recourse::faith*r.temp*3.;qs.valid=qo;}}
if((steps&63)==0||qY-zm>=250000){now=cpu();zm=qY;if(now>=qt)qu;}if(ctrl&4){
J residual=(val-orig)*qL-min(0,W[qh.a[r.qm]][qh.a[r.qm+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*Y+branchTax*T)&&!qs.valid)qu;}}
book.undo();if(Learn::qc)Learn::finish(Learn::qc>=depth);++attempt;
if(changed&&kbest>orig+T/qL*logt[rng()&65535]){qh=keep;if(kbest!=orig){++accepted;turn+=changed;}qw++same;
if(qv>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}qw{++stuck;
qh=origin;}if((ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-qE,coolPow)+targetEnd;
blockT=zp(blockT*exp(speed*(target-J(accepted)/attempt)),.004*Y,tmax*Y);accepted=attempt=0;}
if((ctrl&8)&&qh.qj()<qv-24.*T/qL){qh=qH;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)qM();
qw zq(lo+1,hi);for(F i=lo;i<=hi;++i)oldW[qh.a[i]]=W[qh.a[i]][qh.a[i+1]];}Learn::sync();}}qa Fray{
zs qa Flux;F task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,qR,arcs,trims;
Mask by[N];qn Pick{ll qj;U zb;F zc,k;}qp[CAP*2];F cutoff(F t,Z Mask&qG){F d=t-1;
for(;;){F b=first[t][d],unselected=0;for(F i=0;i<8;++i)unselected+=__builtin_popcountll(qG.a[i]&by[b].a[i]);
F qc=t-1-(b-slack[b])+unselected;if(qc==slack[b])I b;if(qc<0||qc>=d)I 0;d=qc;}}
qe solve(J qt,F cap,qe qU,ll ceiling){++passes;Group*qO=GA,*qr=GB;
Group&qS=qO[0];qS={};F zo[N],l[N],o[N],p[N],freq[N]={};for(F i=1;i<=n;++i){task[i]=i;
o[i]=qU?V[i].p:V[i].o;p[i]=qU?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];I z?z<0:x<y;});for(F i=0;i<=n;++i){cnt[i]=0;need[i]={};qP[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(F i=1;i<=n;++i){F x=task[i];zo[x]=i;
bound[i]=qU?n+1-V[x].l:V[x].r;l[i]=qU?n+1-V[x].r:V[x].l;
++freq[bound[i]];qP[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))qS.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;qS.qG.set(i);qS.zb^=token[i];}for(F i=1;i<=n;++i){F x=task[i];must[i]=0;
for(F j=1;j<i;++j){F y=task[j];if(bound[i]<=l[j]||(qU?anc[x][y]:zt[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Z ql&qZ=qU?V[x].suc:V[x].pre;
if(qZ.empty())qS.zv.set(i);for(F y:qZ){
F j=zo[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
for(F j=0;j<8;++j){qP[i].a[j]|=qP[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)I M;
for(F t=n;t;--t)for(F d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F qc=1,sz=8;qf(sz<8*cap)sz*=2;zj[0].dc=low;for(F t=1;t<=n;++t){if(cpu()>=qt)I M;
F num=0;ll worst=ceiling;zy(ht,0,sz*qQ(F));ql prune=[&](){++trims;
nth_element(qp,qp+cap,qp+num,[](Z Pick&a,Z Pick&b){
I a.qj==b.qj?a.zb<b.zb:a.qj<b.qj;});worst=qp[cap].qj;num=cap;zy(ht,0,sz*qQ(F));
for(F j=0;j<num;++j){F u=qp[j].zb&(sz-1);qf(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(F g=0;g<qc;++g){
if(!(g&63)&&cpu()>=qt)I M;ql&z=qO[g];F b=cutoff(t,z.qG);++qR;for(F i=0;i<8;++i){
U mask=z.zv.a[i]&qP[t].a[i]&by[b].a[i];qf(mask){F k=i*64+qi(mask);mask&=mask-1;++arcs;
U a=qD(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=zj[g].dc+extra;if(v>worst)X;U zb=z.zb^token[k];F u=zb&(sz-1);qf(ht[u]){
ql&old=qp[ht[u]-1];if(old.zb==zb){Mask x=z.qG,y=qO[old.zc].qG;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,qQ x))qu;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;qp[num-1]={v,zb,g,k};}
qw if(v<qp[ht[u]-1].qj)qp[ht[u]-1]={v,zb,g,k};if(num==cap*2)prune();}}}if(!num)I M;
if(num>cap)prune();qc=num;for(F j=0;j<num;++j){ql u=qp[j];F k=u.k;
links[t][j]=(u.zc<<9)|k;zj[j].dc=u.qj;
ql&y=qr[j];y=qO[u.zc];y.zb=u.zb;y.qG.del(k);y.zv.del(k);for(F d=0;d<cnt[k];++d){
F v=succ[k][d];if(!y.qG.intersects(need[v]))y.zv.set(v);}for(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(qO,qr);}Plan q=qh;for(F i=n,h=0;i;--i){F z=links[i][h];q.a[qU?n+1-i:i]=task[z&511];h=z>>9;}
q.zx();if(q.c!=zj[0].dc||q.c>ceiling)I M;qe seen[N]={};for(F i=1;i<=n;++i){
F x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)I M;for(F y:V[x].pre)if(!seen[y])I M;
seen[x]=qo;}qh=q;zl();I qo;}qk find(J qt){for(F cap:{128,1024,4096})for(F r=0;r<2;++r){
if(qx||cpu()>=qt)I;solve(qt,cap,r,cap==128?qC.c:B);}}}qa Peel{zs qa Flux;
qe pilot(Z qd<F>&p,F*qD,F*after,J qt,Plan&res){qz F Q=11;
F n0=p.qy(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},qX[N]={},need0[N][Q]={};U weight[Q],prod=1;{
zs qa Cup;for(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
for(F j=i+1;j<=n0;j++)if(zt[qC.a[p[i-1]]][qC.a[p[j-1]]])target[i][degree[i]++]=j;}
for(F i=n0;i;--i)++zm,augment(i);for(F i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
for(F i=1;i<=n0;i++)if(!owner[i]){if(q==Q)I M;for(F j=i;j;j=nxt[j]){F y=qC.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F first[N]={},low[N],high[N];for(F k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;qX[band[k]]=k;
F x=qC.a[p[k]];low[x]=0;high[x]=n0-1;qf(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
qf(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)I M;F m=band[n0-1],D=0,off[Q][Q];
for(F i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))I M;prod*=l[i]+1;
for(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(F k:p)for(F y=0;y<l[i];y++)if(anc[qC.a[k]][a[i][y]])need0[qC.a[k]][i]=y+1;}Z ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)I M;F base[Q],span=0;
for(F i=0;i<q;i++)base[i]=span,span+=l[i]+1;qd<ll>d((m+1)*D),f((m+1)*D),qI(m*span*q),mu(qI.qy());
ll tilt[N]={};ql pos=[&](F b,F i,F s,F j){I((b*span+base[i]+s)*q+j);};
ql step=[&](F k,F i,F s,F j,F t){F y=a[i][s];ql&x=V[y];
qe fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
I 4000000000LL*fail+ll(o[i][s]+qD[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(F b=0;b<m;b++){
F v=qX[b];F gp=after[v]-after[v+1],go=qD[v+1]-qD[v];for(F i=0;i<q;i++){ll x=0;for(F z=1;z<=l[i];z++){
ql&u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;for(F j=0;j<q;j++)if(i!=j)qI[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
for(F it=0;it<=rounds;it++){fill(d.qN(),d.qt(),INF);fill(f.qN(),f.qt(),INF);fill(mu.qN(),mu.qt(),INF);
for(F i=1;i<q;i++)for(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(F b=m;b>=0;b--)for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=qX[b];ll&v=d[r];
if(b<m)v=d[r+D]+qI[pos(b,i,s,j)]+qI[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)for(F b=0;b<m;b++)for(F s=0;s<=l[i];s++)for(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=qX[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+qI[u]+qI[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=qt)I M;}for(F b=m-1;b>=0;b--){F lim=qX[b]+1;
qd<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){
for(F j=0;j<q;j++)if(j!=i)u[base[i]+s]-=qI[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
for(F k=0;k<q;k++)for(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)for(F s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)for(F s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)X;
for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){ll h=INF;
for(F v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)X;ll avg=h+u[base[i]+s]-pref[q*W+lim];
for(F j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];for(F j=0;j<q;j++)if(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);qI[k]+=z;if(abs(qI[k])>(1LL<<45))I M;}}}}
qd<ll>().swap(f);qd<ll>().swap(d);qd<ll>cal((n0+1)*D);for(F i=1;i<q;i++)for(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];for(F k=n0-1;k>=0;k--){F b=band[k],hole=qX[b]==k&&b<m;
for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;ql get=[&](F x,F y){
I cal[D*(k+1)+h+x*w+y]+(hole?qI[pos(b,i,x,j)]+qI[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=qt)I M;}qn Item{ll paid;U key;F zi,zc;};qd<Item>row={{0,0,0,-1}};
F ht=min(n0+2,19);qd<F>index(1<<ht);qd<pair<ll,F>>heap={{0,0}};F num=0;qf(!heap.empty()){
pop_heap(heap.qN(),heap.qt());ql[f,g]=heap.back();heap.pop_back();if(row[g].zi<0)X;
row[g].zi=~row[g].zi;if(!(++num&255)&&cpu()>=qt)I M;Item qh=row[g];F x[Q],k=0,mass=0;
for(F i=0;i<q;i++)x[i]=qh.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=qC;
qf(k)res.a[p[--k]]=~row[g].zi,g=row[g].zc;I qo;}for(F i=0;i<q;i++)if(x[i]<l[i]){
F y=a[i][x[i]];if(!cand[k].has(y))X;qe ok=qo;for(F j=0;j<q;j++)if(x[j]<need0[y][j])ok=M;
if(!ok)X;U key=qh.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qf(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=qh.paid+ll(mass+qD[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.qy()>=200000){I M;}
index[h]=row.qy();row.qq({1LL<<60,key,0,0});}F id=index[h];ql&u=row[id];if(u.zi<0||u.paid<=fee)X;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(F z=1;z<q;z++)for(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.qy()>=450000)I M;heap.emplace_back(-key0,id);push_heap(heap.qN(),heap.qt());}}I M;}
ll qR,arcs;F parts,done;qe leaf(Z qd<F>&p,J qt){F m=p.qy();if(m<=1)I qo;
F zo[N],qD[N],after[N],lo[N],hi[N];Mask all;for(F i=1;i<=n;++i)zo[qC.a[i]]=i;
for(F i:p)all.set(qC.a[i]);U zb=0,random=37499816439ULL;for(F j=0;j<m;++j){
F x=qC.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(F y:V[x].pre)if(all.has(y))need[x].set(y);qw l=max(l,zo[y]+1);
for(F y:V[x].suc)if(!all.has(y))r=min(r,zo[y]-1);
lo[x]=l;hi[x]=r;for(F t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;zb^=random;}F o=0,w=0;
for(F i=1;i<=n;++i)if(!all.has(qC.a[i]))w+=V[qC.a[i]].p;for(F i=1,t=0;i<=n;++i){F x=qC.a[i];
if(all.has(x)){qD[t]=o;after[t++]=w;}qw o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,qD,after,qt,q))goto publish;{
Mask dom[N]={};for(F z:p){F y=qC.a[z];for(F h:p){F x=qC.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])X;qe ok=qo;
for(F a:V[y].suc)if(all.has(a)&&!zt[x][a]&&lo[a]<=hi[x]){ok=M;qu;}if(!ok)X;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)X;
for(F t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:zo[t],top=all.has(t)?hi[t]:zo[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=qt)I M;}
qn State{Mask qG;U h;F head;ll val;};qd<State>a,b;qd<zn>trace;
static F tab[1<<17];F qF[N];a.assign(1,State{all,zb,0,0});trace.clear();for(F t=0;t<m;++t){
qF[t]=trace.qy();if(qF[t]>12000000)I M;zy(tab,0,qQ tab);b.clear();
for(F j=0;j<(F)a.qy();++j){if(!(++qR&63)&&cpu()>=qt)I M;ql&u=a[j];Mask zv;
for(F z=0;z<8;++z){U f=u.qG.a[z]&cand[t].a[z];qf(f){F y=z*64+qi(f);f&=f-1;
if(!u.qG.intersects(need[y]))zv.set(y);}}for(F z=0;z<8;++z){U f=zv.a[z];qf(f){
F y=z*64+qi(f);f&=f-1;if(zv.intersects(dom[y]))X;++arcs;
ll qj=u.val+ll(u.head+qD[t])*V[y].p+ll(after[t])*V[y].o;Mask qG=u.qG;qG.del(y);U h=u.h^token[y];
F id=h&131071;qf(tab[id]){ql&v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.qG,&qG,qQ qG))qu;
id=(id+1)&131071;}if(!tab[id]){if(b.qy()==65536)I M;b.qq({qG,h,u.head+V[y].o,1LL<<61});
tab[id]=b.qy();trace.qq(0);}F k=tab[id]-1;if(qj<b[k].val)b[k].val=qj,trace[qF[t]+k]=(j<<9)|y;}}}
if(b.empty())I M;a.swap(b);}q=qC;
for(F i=m-1,k=0;i>=0;--i){zn h=trace[qF[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.zx();F seen[N]={};for(F i=1;i<=n;++i){F x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)I M;
for(F y:V[x].pre)if(!seen[y])I M;seen[x]=1;}if(q.c<qC.c){qh=q;zl();}I qo;}
qk run(J qt){qd<qd<F>>pending(1);for(F i=1;i<=n;++i)pending[0].qq(i);
qf(!pending.empty()&&cpu()<qt){ql p=zu(pending.back());pending.pop_back();F m=p.qy(),a=0,b=0,qH=0;
for(F i=0;i<m;++i){F lo=n,hi=0;for(F j=i;j<m;++j){ql&v=V[qC.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])qu;if(j+1<m&&hi>=p[j+1])X;F d=min(j+1-i,m-j-1+i);if(d>qH)qH=d,a=i,b=j+1;}}if(qH){
pending.emplace_back(p.qN()+a,p.qN()+b);p.erase(p.qN()+a,p.qN()+b);pending.qq(zu(p));}qw{
++parts;for(F j=0;j<m;++j)cand[j]={};done+=leaf(p,qt);}}}}qa Trim{F dropped=0;qe extra(F x,F y){
I V[x].r<V[y].l||(zt[x]&anc[y]).any();}qk run(){for(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){I extra(x,y);});erase_if(V[x].pre,[&](F y){I extra(y,x);});}}}
qa SP{
qn Block{F O,P;qd<F>v;};
F para,seri,recursed;
qe qD(Z Block&a,Z Block&b){I ll(a.P)*b.O>ll(b.P)*a.O;}
qd<qd<F>>components(bitset<N>qG,qe compar){
qd<qd<F>>z;
qf(qG.any()){
size_t x=qG._Find_first();qG.qM(x);z.emplace_back(1,x);ql&v=z.back();
for(size_t i=0;i<v.qy();++i){
F u=v[i];ql mask=anc[u]|zt[u];mask=(compar?mask:~mask)&qG;qG^=mask;
for(size_t y=mask._Find_first();y<N;y=mask._Find_next(y))v.qq(y);
}
}
I z;
}
qe solve(Z qd<F>&jobs,qd<Block>&out,J qt){
if(cpu()>=qt)I M;
++recursed;if(jobs.qy()==1){F x=jobs[0];out.qq({V[x].o,V[x].p,{x}});I qo;}
bitset<N>mask;for(F x:jobs)mask.set(x);
ql z=components(mask,qo);qe parallel=z.qy()>1;
if(!parallel){
z=components(mask,M);if(z.qy()==1)I M;
sort(z.qN(),z.qt(),[](Z qd<F>&a,Z qd<F>&b){I zt[a.front()][b.front()];});++seri;
}qw++para;
for(Z ql&v:z){
qd<Block>p;if(!solve(v,p,qt))I M;
for(ql&j:p){
out.qq(zu(j));
qf(!parallel&&out.qy()>=2&&qD(out.back(),out[out.qy()-2])){
Block b=zu(out.back());out.pop_back();ql&a=out.back();
a.O+=b.O;a.P+=b.P;a.v.insert(a.v.qt(),b.v.qN(),b.v.qt());
}
}
}
if(parallel)stable_sort(out.qN(),out.qt(),qD);
I qo;
}
qe make(Plan&q,J qt){
for(F x=1;x<=n;++x)if(V[x].l>1+(F)anc[x].qc()||V[x].r<n-(F)zt[x].qc())I M;
qd<F>z(n);iota(z.qN(),z.qt(),1);qd<Block>blocks;
if(!solve(z,blocks,qt))I M;
F p=0,at[N]={};for(Z ql&b:blocks)for(F x:b.v){at[x]=++p;q.a[p]=x;}
if(p!=n)I M;
for(F x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)I M;for(F y:V[x].suc)if(at[x]>=at[y])I M;}
q.zx();I qo;
}
qk seed(){if(n<20)I;Plan z;if(make(z,cpu()+.014)&&z.c<=B){qh=z;zl();}}
}

F main(){read();qC.c=1LL<<62;construct(0.);if(n>1){for(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(F i=0;i<8&&(!qx||i<2);++i)construct(uni()*.25);if(!qx)SP::seed();if(!qx){Density::compute();construct(0.,qo);
if(!qx){qh=qC;tiled(LIMIT*.8);}if(!qx)Frame::ze(LIMIT*.81);if(!qx)Peel::run(LIMIT*.26);
if(!qx)Fray::find(LIMIT*.68);}qh=qC;qM();if(!qx)anneal(cpu(),LIMIT,qo);
if(qx&&cpu()+.002<LIMIT){Trim::run();qh=qH;qM();lists(Q+n*85000.);J fr=.09;
initSpan();J now=cpu();anneal(now,now+(LIMIT-now)*fr,M);chained(LIMIT);}}ql&res=qx?qH:qC;
#ifdef TRACE_DIMER
fprintf(stderr,"DIMER tries %d legal %d accepted %d records %d full %d best %.9f time %.8f\n",DimerEngine::checked,DimerEngine::legal,
DimerEngine::adopted,DimerEngine::increases,DimerEngine::full,DimerEngine::peak,DimerEngine::elapsed);
#endif

for(F i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
