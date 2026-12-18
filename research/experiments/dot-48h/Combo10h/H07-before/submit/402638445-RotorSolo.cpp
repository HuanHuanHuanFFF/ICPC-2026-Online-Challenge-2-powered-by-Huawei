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
#define I return
#define J double
#define M false
#define X continue
#define Y edgeScale
#define Z const
#define qa vector
#define qb namespace
#define qc inline
#define qd count
#define qe push_back
#define qf auto
#define qg while
#define qh bool
#define qi Ledger
#define qj __builtin_ctzll
#define qk cur
#define ql pivot
#define qm void
#define qn value
#define qo size
#define qp struct
#define qq end
#define qr next
#define qs reroute
#define qt break
#define qu true
#define qv else
#define qw bestVal
#define qx choices
#define qy feasible
#define qz start
#define qA mandatory
#define qB progress
#define qC cheap
#define qD before
#define qE begin
#define qF constexpr
#define qG rest
#define qH cost
#define qI best
#define qJ highest
#define qK include
#define qL price
#define qM active
#define qN delta
#define qO release
#define qP sizeof
#define qQ states
#define qR limit
#define qS backwards
#define qT bits
#define qU slot
#define qV scanned
#define qW prev
#define qX reset
#define qY weak
#define qZ hash
#define za rescue
#define zb second
#define zc alternate
#define zd arcHistory
#define ze last
#define zf live
#define zg memcpy
#define zh stamp
#define zi unsigned
#define zj rank
#define zk quality
#define zl base
#define zm desc
#define zn retain
#define zo clamp
#define zp move
#define zq ready
#define zr using
#define zs Plan
#define zt assess
#define zu memset
#define zv parent
#define zw pick
#line 15 "RS.cpp"
zr qb std;zr ll=long long;qF F N=508;J LIMIT=4.52;
qc J cpu(){I clock()*(1./CLOCKS_PER_SEC);}qb Input{char buf[1<<16];F x=0,y=0;
qc F qr(){if(x>=y){x=0;y=(F)fread(buf,1,qP buf,stdin);if(!y)I 0;}I buf[x++];}
ll read(qh f=M){F c=qr();qg(c<=32&&c)c=qr();ll a=0;qg(c>='0'&&c<='9'){a=a*10+c-'0';c=qr();}
if(f){F k=1000;a*=k;if(c=='.'){c=qr();qg(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr();}}}I a;}}
uint64_t seed=14536031621304249141ULL;qc uint32_t rng(){seed^=seed<<7;seed^=seed>>9;I(uint32_t)seed;}
qc F zw(F n){I F((uint64_t(rng())*n)>>32);}qc J uni(){I(rng()+.5)*0x1p-32;}
qp Edge{F g,e;};qc Edge operator+(Edge a,Edge b){I{a.g+b.g,a.e+b.e};}
qc Edge operator-(Edge a,Edge b){I{a.g-b.g,a.e-b.e};}qp Node{F l,r,o,p;qa<F>pre,suc;};
F n,m;ll B,Cbase;J invB;Node V[N];F Q;Edge E[N][N];F top[N],nt;bitset<N>anc[N],zm[N];F dl[N];
qp zs{F a[N]={};ll c=0;F g=0,e=0;qm zt(){c=Cbase;g=Q;e=0;ll o=0;for(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
J qn()Z{I(g==0&&n>1?-60.:log((J)max(g,1)))-c*invB-.000002*e;}}qk,qI,qC;
J qw=-1e60;qh qy=M;qm read(){zr Input::read;n=read();ll L=read();B=read();invB=1./B;
for(F i=1;i<=n;++i){Q+=read(1);Node&h=V[i];h.o=read();h.p=read();Cbase+=L*h.p+read()*h.o;}
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].g=read(1);
for(F i=1;i<=n;++i)for(F j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(F i=1;i<=m;++i){F u=read(),v=read();V[u].suc.qe(v);V[v].pre.qe(u);}F cnt[N];
for(F i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(F)V[i].pre.qo()))top[nt++]=i;}for(F i=0;i<n;++i){
F x=top[i];V[x].l=max(V[x].l,1+(F)anc[x].qd());
for(F y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=qu;if(!--cnt[y])top[nt++]=y;}}
for(F i=n-1;i>=0;--i){F x=top[i];V[x].r=min(V[x].r,n-(F)zm[x].qd());
for(F y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);zm[y]|=zm[x];zm[y][x]=qu;}++dl[V[x].r];}}qm zn(){
if(qk.c<qC.c)qC=qk;if(qk.c<=B){J v=qk.qn();if(v>qw){qy=qu;qI=qk;qw=v;}}}
qb Density{qp Arc{F u,rev;ll flow;};qp Cut{qa<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static qF F S=0,T=N;qm add(F x,F y,ll cap){
adj[x].qe({y,F(adj[y].qo()),cap});adj[y].qe({x,F(adj[x].qo())-1,0});}qh bfs(){
zu(lev,0,qP lev);lev[0]=1;q[0]=0;F h=0,t=1;qg(h<t){F x=q[h++];
for(qf&a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}I lev[T];}ll push(F x,ll cap){
if(x==T)I cap;for(F&k=pos[x];k<(F)adj[x].qo();++k){Arc&a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;I z;}}}lev[x]=0;I 0;}qm run(){
qg(bfs()){zu(pos,0,qP pos);qg(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;J pr[N];
qm split(Z qa<F>&s){ll O=0,P=0;++version;
for(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.qo()>1){
net.adj[0].clear();net.adj[N].clear();for(F x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);qv if(z<0)net.add(x,N,-z);for(F y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();qa<F>a,b;for(F x:s)(net.lev[x]?a:b).qe(x);
if(!a.empty()&&!b.empty()){split(a);split(b);I;}}J f=5.*P/(O+5.*P);for(F x:s)pr[x]=f;}
qm compute(){qa<F>all(n);iota(all.qE(),all.qq(),1);split(all);}}qh tile(F l,F r,J qq){
F k=r-l+1;if(k<2||k>20)I M;F id[N]={},pr[21]={},ok[21]={};F a[21];
for(F i=0;i<k;++i){F x=qk.a[l+i];a[i]=x;id[x]=1<<i;}for(F i=0;i<k;++i){
F x=a[i];for(F y:V[x].pre)pr[i]|=id[y];for(F j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
Z F L=1<<k;qF ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static zi char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(F s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>qq)I M;
F v=ok[__builtin_popcount(s)]&~s;qg(v){F j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)X;
F t=s|(1<<j);Node&h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)I M;F z=L-1;for(F i=r;i>=l;--i){F j=from[z];z^=1<<j;qk.a[i]=a[j];}I qu;}
qm tiled(J qq){F rmax=0,l=1;for(F i=1;i<=n&&cpu()<qq;++i){rmax=max(rmax,V[qk.a[i]].r);
if(rmax==i){tile(l,i,qq);l=i+1;}}qk.zt();zn();}qb Block{zr Bits=bitset<N>;zr U=uint64_t;
qp Lot{U free[8]{},zf=0;F qr[N],qW[N],high=0,cursor=0,zj=0;qm open(){qr[0]=1;for(F t=1;t<=n;++t){
qr[t]=t+1;qW[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zf|=U(1)<<q;}qW[n+1]=n;}qm put(F x){
F q=x>>6;U qT=free[q]&(~U(0)<<(x&63));if(!qT){U mask=zf&(~U(0)<<(q+1));if(!mask){high=n+1;I;}
q=qj(mask);qT=free[q];}F j=q*64+qj(qT);free[q]^=qT&-qT;if(!free[q])zf^=U(1)<<q;
high=max(high,j);if(j<=cursor){--zj;if(j==cursor)cursor=qW[j];}qr[qW[j]]=qr[j];qW[qr[j]]=qW[j];}
F qz(F d){if(d<=0)I 1;qg(zj<d)++zj,cursor=qr[cursor];qg(zj>d)--zj,cursor=qW[cursor];
I cursor+1;}};Bits support(Z F*jobs,F k){if(k<1||k>n)I{};F l=1,r=n+1-k;Bits pin,pre,post;
for(F i=0;i<k;++i){F x=jobs[i];if(pin[x]||pre[x])I{};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)I{};
pin.set(x);pre|=anc[x];post|=zm[x];}pre&=~pin;post&=~pin;if((pre&post).any())I{};F head[N]{},link[N]{};
for(F i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);F d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)I{};Lot p;p.open();F m=0,qN[N]{};for(F b=1;b<=n;++b){
for(F j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;if(!m||p.high<h)X;
#line 76 "RS.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(F t=1,v=0;t<=r;++t){v+=qN[t];if(!v&&t>=l)ans.set(t);}I ans;}}qb Frame{qF F K=20;
zr U=zi;F left[N],right[N],regret[N][N],order[N][K],pred[N][K],qU[N],drop[N];
ll qQ,arcs,cuts;F width;qh tighten(J qq){for(F i=1;i<=n;++i){if(!(i&31)&&cpu()>qq)I M;
qf support=Block::support(&i,1);if(support.none())I M;F a=1,b=n;qg(!support[a])++a;
qg(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}I qu;}ll tab[K][2][1024];
qc ll at(F s,F c,F j){I regret[order[s][c]][order[s][j]];}qh solve(J qq){width=0;
F id[N]={},zl[N]={},used=0;fill(qU,qU+n+1,0);fill(drop,drop+n+1,0);for(F t=1;t<=n;++t){
for(F x=1;x<=n;++x)if(V[x].l==t){F h=__builtin_ctz(~U(used));if(h==K){width=K+1;I M;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
qU[t]=used;used^=drop[t];}if(cpu()>qq||!width)I M;ll lower=Cbase;for(F i=1;i<=n;++i)for(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F qI=(zm[i][j]||V[i].r<=V[j].l)?u:(zm[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=qI;regret[i][j]=max(0,u-qI);regret[j][i]=max(0,v-qI);}if(lower>B)I M;
Z F qo=1<<width,qT=width/2,lo=1<<qT,hi=qo>>qT;F frequency[K+1]={},total=0,done=0;
qa<F>key(qo);for(F j=0;j<qo;++j)key[j]=frequency[__builtin_popcount(j)]++;for(F t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);zl[t]=total;total+=frequency[t-done];}if(cpu()>qq)I M;
qF ll inf=1LL<<61;qa<zi char>history(total);
qa<ll>qH[]={qa<ll>(qo,inf),qa<ll>(qo,inf)};qa<F>zf[2];
qH[0][0]=lower;zf[0].qe(0);for(F t=1;t<=n;++t){if(cpu()>qq)I M;
F a=(t-1)&1,b=1-a;zf[b].clear();ll constant[K];for(F h=0;h<width;++h)if(qU[t]>>h&1){F x=order[t][h],q=0;
for(F y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(F j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,qT+__builtin_ctz(j));}for(F s:zf[a]){
if(!(++qQ&8191)&&cpu()>qq)I M;ll qn=qH[a][s];qH[a][s]=inf;
F qx=qU[t]&~s,must=qx&drop[t];if(must){if(must&(must-1))X;qx=must;}qg(qx){
F h=__builtin_ctz(qx);qx&=qx-1;if(pred[t][h]&~s)X;F qr=(s|(1<<h))&~drop[t];++arcs;
ll v=qn+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>qT];if(v>B){++cuts;X;}if(v>=qH[b][qr])X;
if(qH[b][qr]==inf)zf[b].qe(qr);qH[b][qr]=v;history[zl[t]+key[qr]]=h;}}
if(zf[b].empty())I M;}zs q=qk;F s=0;for(F i=n;i;--i){F h=history[zl[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.zt();if(s||q.c!=qH[n&1][0]||q.c>B)I M;F zj[N]={};
for(F i=1;i<=n;++i){F x=q.a[i];if(!x||x>n||zj[x]||V[x].l>i||V[x].r<i)I M;
for(F y:V[x].pre)if(!zj[y])I M;zj[x]=i;}qk=q;zn();I qu;}qm za(J qq){
if(!tighten(qq))I;qk=qC;tiled(qq);if(!qy)solve(qq);}}J priority[N];
qm construct(J noise,qh iso=M){F cnt[N],rem[N]={};J pri[N];ll O[N],P[N];for(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.qo();qf&s=V[x].suc;
if(s.qo()>1)sort(s.qE(),s.qq(),[&](F i,F j){I O[i]*P[j]<O[j]*P[i];});
for(F y:s)if(V[y].pre.qo()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(F t=1;t<=n;++t){F qR=t,q=0;qg(qR<n&&(q+=rem[qR])<qR-t+1)++qR;J key=-1.e80;F x=0;
for(F j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=qR&&pri[j]>key){x=j;key=pri[j];}
#line 117 "RS.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];F sl[N],sr[N];Edge lost[N];F tmp[N];qc F le(F x){
F v=leftEnd[x];if(v)I v;v=V[x].l;for(F y:V[x].pre)v=max(v,ix[y]+1);I leftEnd[x]=v;}qc F ri(F x){
F v=rightEnd[x];if(v)I v;v=V[x].r;for(F y:V[x].suc)v=min(v,ix[y]-1);I rightEnd[x]=v;}
qc qm rebuild(F l,F r,qh qX=M){F*a=qk.a;for(F i=l;i<=r;++i){
F x=a[i];Node&h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!qX){for(F u:h.pre)rightEnd[u]=0;for(F u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}qm qX(){
zu(leftEnd,0,qP leftEnd);zu(rightEnd,0,qP rightEnd);rebuild(1,n,qu);}
qc qh shift(F b,F c,F d){if(!d)I qu;F*z=d>0?sr:sl;F h=abs(d);
for(F j=b+1;j<=c;++j)if(z[j]<h)I M;I qu;}qc qh fwd(F a,F b,F d){
if(b==a+1)I ri(qk.a[b])>=d;for(F i=b;i>a;--i){if(sr[i]<d-b)I M;
for(F j:V[qk.a[i]].suc)if(ix[j]>b&&ix[j]<=d)I M;}I qu;}qc qh rev(F a,F c,F d){
if(c+1==d)I le(qk.a[d])<=a+1;for(F i=c+1;i<=d;++i){if(sl[i]<c-a)I M;
for(F j:V[qk.a[i]].pre)if(ix[j]>a&&ix[j]<=c)I M;}I qu;}qp Move{F a,b,c,d;ll dc;Edge dx;
qc qh ok()Z{if(b==c){if(b-a<=d-c)I fwd(a,b,d)&&shift(c,d,a-b);I rev(a,c,d)&&shift(a,b,d-c);}
I fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}qc qm eval(){F*p=qk.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qv{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qc qm apply(){F*p=qk.a;F x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){zg(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);zg(p+a+z+1,tmp,x*4);}
qv{zg(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);zg(p+a+1,tmp,z*4);}}qv if(x==z){
for(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}qv{
zg(tmp,p+a+1,x*4);zg(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
zg(p+a+1,tmp+x,z*4);zg(p+c+z-x+1,tmp,x*4);}qk.g+=dx.g;qk.e+=dx.e;qk.c+=dc;if(y&&x==z){
F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;for(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}qv rebuild(a+1,d);}};J Y=1;F topK[N],nbr[N][N];qm lists(J qL){J s=0,s2=0;F qd=0;
for(F i=1;i<=n;++i){qf h=[&](F j){I E[i][j].g-qL*.000002*E[i][j].e;};F t=0;
for(F j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(zm[i][j]&&(zm[i]&anc[j]).any())X;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++qd;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){I h(x)>h(y);});topK[i]=t;}
if(qd)Y=max(50.,sqrt(max(0.,s2/qd-(s/qd)*(s/qd))));}qc F span(F h){F t=rng()&7;
if(t<2)I h;if(t<5)I min(h,12);if(t==5)I min(h,4);I 1+zw(h);}
qc F length(){I 1+__builtin_ctz((rng()&0x3fff)|0x4000);}qc qh suggest(Move&u,F kind){
F i=1+zw(n),x=qk.a[i];if(kind<4){qh dir=rng()&1;F h=dir?ri(x)-i:i-le(x);if(h<1)I M;
F j=1+zw(span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qv{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;qv u.b=u.a+1;}}qv if(kind<8){if(i==n)I M;F j=i+1+zw(span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);qv u.b=u.c=max(i,j-length());}qv{
F l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)I M;u.b=u.a+l;u.c=u.d-r;}}qv{
F k=topK[x];if(!k)I M;F v=nbr[x][zw(min(k,8+zw(48)))];F j=ix[v];if(i+1==j)I M;
F t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}qv{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}qv{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}I qu;}ll tries=0,legal=0,applied=0;
J logt[65536];qm anneal(J qz,J stop,qh qH){if(!(stop>qz))I;
J initial=qH?2.5e8:Y*.65;J terminal=qH?4e4:Y*.038;for(F batch=0;;++batch){
J f=(cpu()-qz)/(stop-qz);if(!(f<1.))qt;J T=initial*pow(terminal/initial,f);for(F k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,zw(qH?8:12))||!v.ok())X;++legal;v.eval();if(!qH&&qk.c+v.dc>B)X;
J diff=qH?-J(v.dc):v.dx.g-max(qk.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])X;v.apply();++applied;zn();if(qH&&qy)I;}}}
alignas(64)F W[N][N],oldW[N];J qL;qb Mast{F lo[N],hi[N],k0[N],qN[N][N];ll y0[N][N];qm load(){
for(F x=1;x<=n;x++){F a=0,b=0;ll z=0;for(F i=1;i<=n;i++)if(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}qv if(!zm[x][i]&&V[x].r>V[i].l){qN[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(qN[x],qN[x]+b);y0[x][a]=z;
for(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+qN[x][t];}}ll cone(F x,F y){
F a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)I 1LL<<55;qg(a<b){F t=(a+b)/2;
if(qN[x][t-k0[x]]+qN[y][t+1-k0[y]]<0)a=t+1;qv b=t;}
F d=zm[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);I max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];qm initW(){qL=max(qk.g,1);F u[N]={},v[N]={};static qh good[N][N];
for(F x=1;x<=n;++x)for(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=qu;
for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*qL*E[x][y].e);Mast::load();
for(F x=1;x<=n;x++)for(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(min(Y*.47,Mast::cone(x,y)*(qL*invB*.22)));W[x][y]-=wk[x][y];}for(F it=0;it<3;++it){
for(F x=1;x<=n;++x){F a[N],t=0;for(F y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}for(F y=1;y<=n;++y){F a[N],t=0;
for(F x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){F h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;for(F x=0;x<=n;++x)for(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64)float noise[8192];qc J jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
I noise[j];}long long chains,steps,imps,qV;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
qm initSpan(){for(F h=0;h<=10;++h)for(F x=1;x<=n;++x)spanCap[h][x]=h==10?n:min(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,zd=0,arcExact=5;J arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
qp Arm{F floor[N],qr[N],mid[N],ok[N];}armF,armR;qb Pend{F mode=7,span=99,capacity=3;
J weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qp Hold{
F qd=0,x[3],y[3];F pos(F j=0)Z{I j>=qd?-1:ix[x[j]];}
F debt(F j=0)Z{I j>=qd?0:max(0,-W[x[j]][y[j]]);}J rebate()Z{
qf v=[&](F i){I zo(debt(i)-minimum*Y,0.,ceiling*Y);};I weight*v(0);}
qh apply(Z Move&q,F&p){F*a=qk.a;F r[7],m=0,qW=-1;qf key=[&](F j){I oldW[a[j]];};
for(F i=0;i<qd;++i){F z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(qW<0)qW=z;}qv++cut;}
qh changed=qW>=0&&key(qW)+margin*Y<min(0,key(p));if(changed){++promoted;p=qW;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;qd=0;for(F i=0;i<m;++i){
F z=r[i],v=key(z);if(z==p||v>=-minimum*Y)X;F j=qd;if(j==capacity&&oldW[x[j-1]]<=v)X;
if(j==capacity)--j;qv++qd;qg(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}I changed;}};}qb qi{qF F S=1<<23;F now,quota[2]={51,51},balance[2];
J toll[2]={.30,.08};qc F code(F x){I(S/2-x)>>23;}qc F age(F i){I i!=now;}
qc F lift(F&a,F&b,F&c,F&d,F m){F r=code(m),qU=age(r);if(!balance[qU])I-1;
if(m==a)a+=r*S;qv if(m==b)b+=r*S;qv if(m==c)c+=r*S;qv d+=r*S;I qU;}qp Entry{F*where,qD;};
qp Book{Entry a[512];F used=0;qm mark(F&x,F d){a[used++]={&x,x};x+=d;}qm undo(F b=0){
qg(used>b){qf[p,v]=a[--used];*p=v;}}qm post(F&x){if(x<-S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}qp Repair{F f[3],g[3],owed;J extra=0.,discount=0.,low,cap;qh qM;
qm prepare(Z Pend::Hold&wait,qh two,F k=0){
owed=wait.qd;for(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
qM=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*Y;cap=Pend::ceiling*Y;
extra=beta*max(g[0]+discount*zo(g[1]-low,0.,cap),discount*cap)+.01;}
qc J add(F a,F b,F c,F d,F x,F y,F z,F t=0){F qW[2]={},s=0;for(F i=0;i<owed&&s<2;++i){
F h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)qW[s++]=g[i];}F j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
F one=zo(-min(j,k),0,250000),two=zo(-min(l,m),0,250000);F p=max({two,min(qW[0],one),qW[1]});
I beta*(max(0,qW[0]-one)+discount*zo(p-low,0.,cap));}F ql;J beta,temp,coeff;
J qJ,zb;Move zp,backup;F qr,zc;qc qm offer(J h,F a,F b,F c,F d,F nx){
if(h>qJ){zb=qJ;backup=zp;zc=qr;qJ=h;zp.a=a;zp.b=b;zp.c=c;zp.d=d;qr=nx;}qv{
zb=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;zc=nx;}}
template<qh reverse>qc qm tryIt(F a,F b,F d){++qV;F*p=qk.a;
F x=W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];F qY=min(x,min(y,z)),paid=-1;if(qY<-qi::S/2){
F zero=0;paid=qi::lift(x,y,z,zero,qY);qY=min(x,min(y,z));if(paid<0||qY<-qi::S/2)I;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(qk.c+dc>B)I;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qY))-coeff*dc+temp*jitter();
if(paid>=0)h-=qi::toll[paid]*Y;if(qM&&h>zb-extra)h+=add(a,b,b,d,x,y,z);
if(h>zb)offer(h,a,b,b,d,qY==x?a:qY==y?d:a+d-b);}template<qh reverse>qc qm doSwap(F i,F j){
++qV;F*p=qk.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F qY=min(min(x,y),min(z,t)),paid=-1;if(qY<-qi::S/2){paid=qi::lift(x,y,z,t,qY);
qY=min(min(x,y),min(z,t));if(paid<0||qY<-qi::S/2)I;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(qk.c+dc>B)I;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qY))-coeff*dc+temp*jitter();
if(paid>=0)h-=qi::toll[paid]*Y;if(qM&&h>zb-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>zb)offer(h,i-1,i,j-1,j,qY==x?i-1:qY==y?i:qY==z?j-1:j);}
template<F side>qc F flank(Arm&f,Z F*qR,F tau){
Z F x=side>0?ql:n-ql,ze=n-x;F*p=qk.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
for(F t=1;t<=ze;++t){F i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=ql;
F tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);F z=left;for(F y:(side>0?V[p[j]].pre:V[p[j]].suc)){
F s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);qv if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}F top=0,take=ze+1,qr=ze+1,qd=0;F follow[N];for(F t=ze;t>=1;--t){
f.qr[t]=qr;if(f.ok[t])qr=t;follow[t]=take;if(in[t])take=t;}f.qr[0]=qr;for(F t=ze-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;qg(top&&block[stack[top-1]]>=t)--top;
F qq=min(t+min(room[t],qR[t]),top?stack[top-1]-1:ze);qd+=qq-t;if(f.ok[t]){
if(side>0)for(F u=t+1;u<=qq;++u)tryIt<M>(ql,ql+t,ql+u);
qv for(F u=t+1;u<=qq;++u)tryIt<qu>(ql-u,ql-t,ql);}qv{
if(side>0)for(F u=follow[t];u<=qq;u=follow[u])tryIt<M>(ql,ql+t,ql+u);
qv for(F u=follow[t];u<=qq;u=follow[u])tryIt<qu>(ql-u,ql-t,ql);}}I qd;}
qc qm filtered(Z F*qR){F tau=F(-Y*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll qD=qV;F qd=flank<1>(armF,qR,tau);qd+=flank<-1>(armR,qR,tau);F cap=n-ql;
for(F t=1;t<=ql;++t){cap=min(cap,armR.mid[t]);qg(cap&&armF.floor[cap]<t)--cap;if(!cap)qt;
F qq=min(qR[t],cap);qd+=qq;if(armR.ok[t]){for(F u=1;u<=qq;++u)tryIt<M>(ql-t,ql,ql+u);}
qv for(F u=armF.qr[0];u<=qq;u=armF.qr[u])tryIt<M>(ql-t,ql,ql+u);}
zd=(zd*15+qd)/16;arcPairs+=qV-qD;arcWould+=qd;}qm scan(){zb=qJ=-1e100;
Z F*qR=spanCap[zw(1000)<full?10:zw(10)];Z F x=ql;F*p=qk.a;if(zw(100)<swapprob){
for(F i=max(1,x);i<=min(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);for(F j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)X;doSwap<qu>(j,i);}if(j>i+1){if(le(p[j])>i)X;doSwap<M>(i,j);}}}}
if(arcMode==2||(arcMode&&zd>=arcGate&&zw(100)>=arcExact)){filtered(qR);I;}ll from=qV;F cap=n;
for(F b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)qt;F qq=min(b+min(cap,qR[b-x]),n);
if(le(p[b+1])>x+1)X;tryIt<M>(x,b,b+1);for(F d=b+2;d<=qq;++d){if(sl[d]<b-x)qt;qh bad=M;
for(F j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=qu;qt;}if(bad)qt;tryIt<M>(x,b,d);}}cap=n;
for(F b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)qt;F beg=max(b-min(cap,qR[x-b]),0);if(ri(p[b])<x)X;
tryIt<qu>(b-1,b,x);for(F a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qt;qh bad=M;
for(F j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=qu;qt;}if(bad)qt;tryIt<qu>(a,b,x);}}cap=n;
for(F a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);for(F j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)qt;
F qq=min(n,x+min(cap,qR[x-a]));for(F d=x+1;d<=qq;++d){if(sl[d]<x-a)qt;tryIt<M>(a,x,d);}}
zd=(15*zd+F(qV-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>qh cross(Repair&f,Z Move*za=nullptr){Z F x=D>0?f.ql:n-f.ql;F*p=qk.a;
qf qU=[](F i){I D>0?i:n+1-i;};qf node=[&](F i){I p[qU(i)];};
qf qL=[&](F i,F j){I D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qf rm=[](F i){I D>0?sr[i]:sl[n+1-i];};qf lm=[](F i){I D>0?sl[i]:sr[n+1-i];};
qp Chord{F a,c,v,w;J key;};Chord list[10];F qd=0;qf top=[&](F a,F c){if(!rm(a+1))I;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)I;F v=qL(a,c),w=qL(c,a);if(za){F qY=min(v,w);
if(qY>=-qi::S/2||qi::code(qY)!=qi::now||!qi::balance[0])I;
qY==v?v+=qi::now*qi::S:w+=qi::now*qi::S;if(min(v,w)<-qi::S/2)I;
list[qd++]={a,c,v,w,0.};I;}if(min(v,w)<-qi::S/2)I;
J key=v+w-qL(a,a)-qL(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(qd==topChord&&key<=list[qd-1].key)I;F idx=qd<topChord?qd++:qd-1;
qg(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(za){++ropen;
F h[]={za->a,za->a+za->d-za->b,za->d};for(F j=0;j<3;++j)for(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}qv if(x<n){
for(F c=x+2;c<n;++c)top(x,c);for(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];qh won=M;for(F u=0;u<qd;++u){
++chordReps;qf[a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;for(F d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)qt;qh bad=M;if(d>c+1)for(F y:(D>0?V[node(d)].pre:V[node(d)].suc)){
F t=qU(ix[y]);if(t>a&&t<=c){bad=qu;qt;}}if(bad)qt;hi=d;}if(hi==c)X;ml[c]=mr[c]=n;
for(F i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(F b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)qt;
for(F y:(D>0?V[node(b)].suc:V[node(b)].pre)){F t=qU(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)X;
F qq=min({hi,b+lim,b+len+mr[b]});for(F d=max(c+1,b+len-ml[b]);d<=qq;++d){if(b==a+1&&d==c+1)X;
++chordPairs;rpairs+=za!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(qk.c+dc>B)X;F m=qL(b,d),t=qL(d,b);
F qY=min(min(v,w),min(m,t));if(qY<-qi::S/2)X;
J z=v+w+m+t-qL(a,a)-qL(b,b)-qL(c,c)-qL(d,d)-f.coeff*dc-f.beta*max(-250000,min(qY,0))+f.temp*jitter();
if(za){++rok;z-=qi::toll[0]*Y;}
if(f.qM&&z>f.qJ-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.qJ){
f.backup=f.zp;f.zc=f.qr;f.zb=f.qJ;f.qJ=z;won=qu;
if(D>0){f.zp.a=a;f.zp.b=b;f.zp.c=c;f.zp.d=d;}qv{f.zp.a=n-d;f.zp.b=n-c;f.zp.c=n-b;f.zp.d=n-a;}
F where=qY==v?a:qY==w?a+d-b:qY==m?d:a+d-c;f.qr=D>0?where:n-where;}}}}if(za&&won)++rhits;I won;}
qb Learn{J out[N],in[N],err=0;ll samples=0,refreshed=0;qp Note{F x,y,w;J qn;};
Note notes[128];F qd=0,every=2100,ze=0;F prior[N][N],blend=1;J rho=.039,seen=.1,debt=.25,ridge=.03;
qm init(){for(F i=0;i<=n;++i)zg(prior[i],W[i],qP W[i]);}qm sample(F k,J qn){
F x=qk.a[k],y=qk.a[k+1];notes[qd++]={x,y,prior[x][y],qn};}qm finish(qh truncated){
J future=notes[qd-1].qn;for(F i=qd-1;i>=0;--i){qf[x,y,w,qn]=notes[i];if(i+1<qd||!truncated){
J gap=(future-qn)*qL;J estimate=(-w+out[x]+in[y]);if(estimate>seen*Y){
J e=zo(gap-estimate,-Y,Y);++samples;err+=abs(e);
out[x]=zo((1.-rho*ridge)*out[x]+rho*e,-debt*Y,debt*Y);
in[y]=zo((1.-rho*ridge)*in[y]+rho*e,-debt*Y,debt*Y);}}future=max(future,qn);}qd=0;}
qm sync(){if(steps-ze<every)I;++refreshed;ze=steps;
F x[N],y[N];for(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
for(F i=0;i<=n;++i)for(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F*p=qk.a;for(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}qb Flux{
qF F CAP=4096,ITEM=CAP*4,HASH=8192;zr U=uint64_t;qp Mask{U a[8]{};
qm set(F i){a[i>>6]|=U(1)<<(i&63);}qm del(F i){a[i>>6]&=~(U(1)<<(i&63));}
qh has(F i)Z{I(a[i>>6]>>(i&63))&1;}qh intersects(Z Mask&b)Z{
U v=0;for(F j=0;j<8;++j)v|=a[j]&b.a[j];I v!=0;}};qp Group{Mask qG,zq;U pre[16],qZ;F d,head,alt;
qh anchor;};qp Label{ll dc;J val;float zj;F qW,group,k,qr;};Group GA[CAP],GB[CAP];
Label pool[ITEM],zf[CAP];F links[N][CAP],qU[HASH],items,groups;Mask need[N],qO[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
J w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qh rev;
F rounds=7,sequence=0;J mobility=0,freedom=89;J used=0.,late=.862;
F beam=640,radius=120,qR=12,preserve=1;qc F rk(F x){I rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;J tangent,gain;zs zv;
F atB[N],rankB[N],preB[N],sucB[N];qh weighted=M;J share=.285,shift=0.,bval[N];qm zc(){shift=0.;
for(F t=1;t<=n;++t){F x=zv.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;for(F i=0;i<=n;++i){J v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
qc J credit(F k,Z Mask&r){F x=sucB[k];J a=k==n||r.has(k+1)?arc[k]:mean;
J b=!x||r.has(x)?bval[k]:mean;I a+share*(b-a);}qc F diffB(Z Group&z,F t,F k){
I z.alt+z.qG.has(atB[t])-(rankB[k]<=t);}qm prepare(){F*p=qk.a;
Group&root=GA[0];root={};root.anchor=qu;root.head=0;zf[0]={0,0.,0.f,0,0,0,-1};groups=1;
J q=.000002*max(qk.g,1);coef=max(qk.g,1)*invB;mean=0.;U x=1399123439;for(F i=0;i<=n;++i){
qO[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*qL*r)-q*r;
if(w[i][j]>=Y*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*Y;zc();for(F i=1;i<=n;++i){F u=p[rk(i)];Z Node&h=V[u];
due[rev?n+1-h.l:h.r].set(i);qO[max(rev?n+1-h.r:h.l,i-radius)].set(i);Z qf&pred=rev?h.suc:h.pre;
if(pred.empty())root.zq.set(i);for(F v:pred){
F j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.qG.set(i);root.qZ^=token[i];}
zf[0].val=shift-credit(0,root.qG);for(F t=2;t<=n;++t)for(F q=0;q<8;++q)qO[t].a[q]|=qO[t-1].a[q];
U total=0;for(F j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}qc U qD(Z Group&g,F k){F i=k>>5,b=i*4;zi r=zi(g.qG.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
I g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb Fare{
J share=.41,cap=1.25;float future[N][N];qm init(){for(F i=1;i<=n;++i){
F x=qk.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll qI=0;for(F t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
qI+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);qI=max(qI,0LL);}qv qI=0;
future[t][i]=float(share*min(cap*Y,coef*qI));}}}qc J subtotal(Z Group&g,F t,F first){
if(first>t)I 0.;J q=0.;for(F i=first>>6;i<=(t>>6);++i){
U qT=g.qG.a[i];if(i==t>>6)qT&=~U(0)>>(63-(t&63));
qg(qT){q+=future[t][64*i+qj(qT)];qT&=qT-1;}}I q;}}qc float trim(){
if(items<=beam)I-1e30f;
nth_element(pool,pool+beam,pool+items,[](Z Label&a,Z Label&b){I a.zj>b.zj;});items=beam;
I pool[beam].zj;}qh optimize(J qq){J old=qw;prepare();Fare::init();Group*qM=GA,*qr=GB;
for(F t=1;t<=n;++t){if(cpu()>=qq)I M;items=0;float worst=-1e30f;for(F g=0;g<groups;++g){
if(!(g&255)&&cpu()>=qq)I M;Group&z=qM[g];++scans;F f=0,qA=0;for(F i=0;i<8;++i){
U qT=z.qG.a[i];if(!f&&qT)f=i*64+qj(qT);U d=qT&due[t].a[i];if(d){
if(qA||(d&(d-1))){qA=-1;qt;}qA=i*64+qj(d);}}if(qA<0)X;
if(t-f>radius){if(qA&&qA!=f)X;qA=f;}J fare=Fare::subtotal(z,t,f);
F d=z.d+z.qG.has(t);qf add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>qR)I;
U a=qD(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);J val=-1e100;F sel=-1;
for(F h=z.head;h>=0;h=zf[h].qr){++joined;J r=zf[h].val+w[zf[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.qG.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];if(z.qG.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.qG);
J env=weighted?nd+share*(bd-nd):J(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+Y*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)I;
pool[items++]={zf[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(qA){
if(z.zq.has(qA)&&qO[t].has(qA))add(qA);}qv{for(F i=0;i<8;++i){
U qT=z.zq.a[i]&qO[t].a[i];if(!qT)X;if(gate>-9.){U can=0;
for(F h=z.head;h>=0;h=zf[h].qr)can|=cand[zf[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);qT&=can;}
qg(qT){F k=i*64+qj(qT);qT&=qT-1;add(k);}}}}if(!items)I M;trim();survive+=items;
if(t==n)qt;zu(qU,0,qP qU);groups=0;for(F h=0;h<items;++h){qf u=pool[h];F k=u.k;
links[t][h]=(u.qW<<9)+k;Z Group&z=qM[u.group];Mask r=z.qG;r.del(k);
U qZ=z.qZ^token[k];F idx=qZ&(HASH-1);qg(qU[idx]){qf&old=qr[qU[idx]-1];
if(old.qZ==qZ&&!memcmp(&old.qG,&r,qP r))qt;idx=(idx+1)&(HASH-1);}if(!qU[idx]){
Group&y=qr[groups];qU[idx]=++groups;y=z;y.qZ=qZ;y.qG=r;y.alt=diffB(z,t,k);
y.d=u.qr;y.head=-1;y.anchor=!y.d;y.zq.del(k);for(F i=0;i<cnt[k];++i){
F v=succ[k][i];if(!r.intersects(need[v]))y.zq.set(v);}for(F i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group&y=qr[qU[idx]-1];u.qr=y.head;y.head=h;u.val-=credit(k,r);zf[h]=u;}swap(qM,qr);}
++completed;tangent=-1e90;F at=-1;
for(F i=0;i<items;++i)if(pool[i].val>tangent&&qk.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)I M;
zs trial=qk;trial.a[rk(n)]=qk.a[rk(pool[at].k)];
for(F i=n-1,h=pool[at].qW;i;--i){F z=links[i][h];trial.a[rk(i)]=qk.a[rk(z&511)];h=z>>9;}trial.zt();
if(trial.qn()>qw+1e-14){++wins;qI=trial;qw=trial.qn();
gain+=100.*(exp(qw)-exp(old))/(Q+100000*(n-1));}I qu;}qh recorded=M;qm capture(J qB){
if(!recorded&&qB>=.25){zv=qI;recorded=qu;}}qm final(J qq){J qE=cpu();
if(qE+.004>=qq)I;qk=qI;qX();mobility=0.;if(!recorded)zv=qk;for(F i=1;i<=n;++i){F x=qk.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)I;
J stop=qE+(qq-qE)*(mobility>53?.55:.92);J factor=sqrt(480./n)*zo(sqrt((stop-qE)/.49),.25,1.1);
F zl=zo(F(beam*factor),64,1800),miss=0;J pace=0.;for(F i=0;i<rounds;++i){J a=cpu(),left=stop-a;
if(left<.004||miss>=3)qt;rev=(i+sequence)&1;qk=qI;qX();weighted=i>=3;beam=zl;if(i>=2){
beam=zo(F(zl*(.72+uni()*.93)),64,2048);radius=43+zw(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)qt;
beam=min(beam,F(min(3000.,left*.82/pace)));}J mark=qw;if(!optimize(stop))qt;J speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(qw>mark+1e-14)miss=0;qv++miss;}used+=cpu()-qE;}}qb Site{
J qn[N],avg;J bonus(F t){I zo(.83*qn[t],-.65*Y,.65*Y);}
qm note(F t,J qr){J y=max(0.,qr)-max(0,-W[qk.a[t]][qk.a[t+1]]);
J a=zo(y,-2.*Y,2.*Y);avg+=.0017*(a-avg);qn[t]+=.116*(a-avg-qn[t]);}}qb Recourse{
F mode=1,maxBack=5;J margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
qp Pending{Move original,other;F otherPivot,zl,qd;J paid,alt;qh valid;
qm reverse(qi::Book&book){book.undo(zl);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(F i:{a,b,c,d})oldW[qk.a[i]]=W[qk.a[i]][qk.a[i+1]];
--Learn::qd;}};}F ctrl=7;J heat=.275,gumb=.067,wide=.94;J goal=.47,tmax=.59,targetEnd=.024,cut=.32;
J coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;qb Cup{
qF F K=4;F owner[N],seen[N],zh,nxt[N],target[N][N],degree[N];F q,task[K][N],qo[K];
qh augment(F i){for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==zh)X;
if(!owner[j]){owner[j]=i;I qu;}}for(F k=0;k<degree[i];++k){F j=target[i][k];if(seen[j]==zh)X;
seen[j]=zh;if(augment(owner[j])){owner[j]=i;I qu;}}I M;}qh cover(qh){for(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;for(F j=i+1;j<=n;++j){
F x=qk.a[i],y=qk.a[j];if(zm[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
for(F i=n;i;--i){++zh;augment(i);}q=0;for(F i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;qv++q;
if(q>K||q<2)I M;q=0;for(F i=1;i<=n;++i)if(!owner[i]){qo[q]=0;
for(F j=i;j;j=nxt[j])task[q][++qo[q]]=qk.a[j];++q;}I qu;}}
#undef F
#undef I
#undef J
#undef M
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
#undef qt
#undef qu
#undef qv
#undef qw
#undef qx
#undef qy
#undef qz
#undef qA
#undef qB
#undef qC
#undef qD
#undef qE
#undef qF
#undef qG
#undef qH
#undef qI
#undef qJ
#undef qK
#undef qL
#undef qM
#undef qN
#undef qO
#undef qP
#undef qQ
#undef qR
#undef qS
#undef qT
#undef qU
#undef qV
#undef qW
#undef qX
#undef qY
#undef qZ
#undef za
#undef zb
#undef zc
#undef zd
#undef ze
#undef zf
#undef zg
#undef zh
#undef zi
#undef zj
#undef zk
#undef zl
#undef zm
#undef zn
#undef zo
#undef zp
#undef zq
#undef zr
#undef zs
#undef zt
#undef zu
#undef zv
#undef zw
#include <memory>
#define F int
#define I return
#define J double
#define M false
#define X continue
#define Y edgeScale
#define Z const
#define qa vector
#define qb namespace
#define qc inline
#define qd count
#define qe push_back
#define qf auto
#define qg while
#define qh bool
#define qi Ledger
#define qj __builtin_ctzll
#define qk cur
#define ql pivot
#define qm void
#define qn value
#define qo size
#define qp struct
#define qq end
#define qr next
#define qs reroute
#define qt break
#define qu true
#define qv else
#define qw bestVal
#define qx choices
#define qy feasible
#define qz start
#define qA mandatory
#define qB progress
#define qC cheap
#define qD before
#define qE begin
#define qF constexpr
#define qG rest
#define qH cost
#define qI best
#define qJ highest
#define qK include
#define qL price
#define qM active
#define qN delta
#define qO release
#define qP sizeof
#define qQ states
#define qR limit
#define qS backwards
#define qT bits
#define qU slot
#define qV scanned
#define qW prev
#define qX reset
#define qY weak
#define qZ hash
#define za rescue
#define zb second
#define zc alternate
#define zd arcHistory
#define ze last
#define zf live
#define zg memcpy
#define zh stamp
#define zi unsigned
#define zj rank
#define zk quality
#define zl base
#define zm desc
#define zn retain
#define zo clamp
#define zp move
#define zq ready
#define zr using
#define zs Plan
#define zt assess
#define zu memset
#define zv parent
#define zw pick
#line 417 "RS.cpp"
qb Loom{zr Byte=zi char;qF J neg=-1e90;qF F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],qz[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],zh[N][N],rank0[N],left[4][4][N],right[4][4][N];qp Arena{F r=0,m=0,c=0;
unique_ptr<J[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qm reserve(F a,F b,F t){
if(r<a)buf.qX(),buf.qX(new J[r=a]);if(m<b)addr.qX(),addr.qX(new F[m=b]);
if(c<t)trace.qX(),trace.qX(new Byte[c=t]);}}arena;J a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,qQ,rows,used;qc J fee(F i,F k,F y){
I co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}qm setup(F rad){F id[]={0,1,2,3};
for(F i=0;i<Cup::q;++i)for(F j=0;j<i;++j)if(Cup::qo[id[i]]>Cup::qo[id[j]])swap(id[i],id[j]);
for(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::qo[id[i]]:0;for(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
for(F i=0;i<4;++i){for(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
for(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];for(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;for(F u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}F m=0;for(F i=1;i<=n;++i){
F y=qk.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(F j=1;j<4;++j){F k=0;for(F u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
qg(k<d[0]&&dep[0][j][k+1]<=u)++k;qz[j][u]=dep[j][0][u];finish[j][u]=k;}}
for(F i=1;i<4;++i)for(F j=1;j<4;++j)if(i!=j){F a=0,b=0;for(F u=0;u<=d[i];++u){
qg(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;qg(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}F l=0,h=0;for(F i=0;i<=m;++i){qg(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qg(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
J g=max(1,qk.g);co=g*invB;qf qH=[&](F u,F v){I E[u][v].g-.000002*g*E[u][v].e;};
for(F v=1;v<=n;++v){J zl=qH(x[ch[v]][r[v]-1],v);for(F u=0;u<=n;++u)w[u][v]=qH(u,v)-zl;}
for(F u=0;u<=n;++u)for(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
zr D2[[gnu::vector_size(16)]]=J;zr I2[[gnu::vector_size(16)]]=long long;
qc D2 load(Z J*p){D2 v;zg(&v,p,16);I v;}
qc I2 readTag(Z ll*p){I2 v;zg(&v,p,16);I v;}
qc qm store(qm*p,Z qf&v){zg(p,&v,16);}qc D2 mx(D2 x,D2 y){I x>y?x:y;}
J solve(F rad,zs&out,J qq){qQ=rows=used=why=0;if(!Cup::cover(M)||Cup::q>4){why=2;I neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
J*buf=arena.buf.get();F*addr=arena.addr.get();Byte*trace=arena.trace.get();zu(zh,-1,qP zh);
F v[4]={},step[]={0,0,C,1};for(F&u=v[1];u<A;++u)
for(F v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
for(F v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=qq){why=1;I neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
for(F i=1;i<4;++i){F j=v[i];l=max(l,max(qz[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)X;if(qQ+p-l+1>cap){why=3;I neg;}addr[u*B*C+id]=qQ-l;Byte*path=trace+qQ;
qQ+=p-l+1;ll tag[N];zu(tag+l,0,(p-l+1)*qP(ll));J*dst=buf+id*K;
F ze[]={0,x[1][u],x[2][v2],x[3][v3]};for(F i=1;i<4;++i){J*row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;X;}F j=v2-(i==2),k=v3-(i==3);
if(zh[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);X;}F ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);X;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=ze[i];J f=0;
for(F c=1;c<i;++c)f+=fee(c,v[c],y);J d1=i==1?0:w[ze[1]][y],d2=i==2?0:w[ze[2]][y],d3=i==3?0:w[ze[3]][y];
J*src=dst-step[i]*K;F k0=ll;for(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(F k=k0;k<=rr;++k){
J e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];for(F k=l+1;k<=p;++k){
J e0=dst[k-1],e1=dst[sz+k-1]+b[ze[1]][k],e2=dst[2*sz+k-1]+b[ze[2]][k],e3=dst[3*sz+k-1]+b[ze[3]][k];
J p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;zh[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}J qI=neg;F h=-1;
for(F i=0;i<4;++i)if(buf[(i+1)*sz-1]>qI)qI=buf[(i+1)*sz-1],h=i;if(h<0){why=4;I neg;}
for(F i=0;i<4;++i)v[i]=d[i];out=qk;for(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "RS.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g=max(1,qk.g),real=out.g-qk.g-co*(out.c-qk.c)-g*.000002*(out.e-qk.e);I real;}}qb Loom{
F radius=8,passes,wins,all;J spent,saved;qh small(){F stack[4],c=0;for(F i=1;i<=n;++i){
F x=qI.a[i],j=0;for(;j<c;++j){F z=stack[j];if(zm[z][x]||V[z].r<=V[x].l)qt;}if(j==c){if(c==4)I M;
stack[c++]=x;}}I qu;}qm run(J qq){J qz=cpu();if(qz+.01>=qq||!small())I;qk=qI;
if(!Cup::cover(M))I;F qQ=1;for(F i=0;i<Cup::q;++i)qQ*=Cup::qo[i]+1;
F rad=qQ<(qq-qz)*25.e6?n:min(n,radius);F miss=0;for(F i=0;i<20&&miss<2&&cpu()+.005<qq;++i){zs out;
J gain=solve(rad,out,qq-.003);if(why)qt;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.qn()>qw+1.e-13){J old=qw;qk=out;zn();++wins;miss=0;
saved+=100.*(exp(qw)-exp(old))/(Q+100000.*(n-1));}qv{if(rad==n)qt;rad=min(n,rad*2);++miss;}}
spent=cpu()-qz;}}qb Rotor{
qp Twine{F x,y,a,link;ll qH[2];Edge e[2];};
qp Label{ll c;F g,r,path;};
qp Rope{F path,orient;};
F domains,patterns,arcs,dom,caps,loops,wins;J spent,gain;
qh may(Z zs&a,F t){
F x=a.a[t],y=a.a[t+1];
I t+1<=V[x].r&&t>=V[y].l&&!zm[x][y];
}
qh tie(Z Label&a,Z Label&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
J target(Z Label&a){I(a.g==0&&n>1?-60.:log(J(max(1,a.g))))-invB*a.c-.000002*a.r;}
qh polish(zs&out,Z zs&a,Z qa<F>&p,F cap,J qq){
Z J qz=cpu();if(p.empty()||qq-qz<.0019)I M;
Z F m=p.qo();Twine h[N]{};if(m>=N-2)I M;
for(F i=0;i<m;++i){
Z F t=p[i];if(t<1||t+1>n||(i&&p[i-1]+2>t)||!may(a,t))I M;
qf&h0=h[i];h0.x=a.a[t];h0.y=a.a[t+1];h0.a=t;h0.link=i&&p[i-1]+2==t;
h0.qH[1]=ll(V[h0.y].o)*V[h0.x].p-ll(V[h0.x].o)*V[h0.y].p;
}
ll mincost[N]={};for(F i=m;i--;){mincost[i]=mincost[i+1]+min(0LL,h[i].qH[1]);}
F G=a.g,R=a.e;
for(F i=0;i<m;++i){
qf&h0=h[i];Z F t=h0.a,x=h0.x,y=h0.y;h0.e[0]=E[x][y];h0.e[1]=E[y][x];
if(!h0.link){h0.e[0]=h0.e[0]+E[a.a[t-1]][x];h0.e[1]=h0.e[1]+E[a.a[t-1]][y];}
if(i+1==m||!h[i+1].link){h0.e[0]=h0.e[0]+E[y][a.a[t+2]];h0.e[1]=h0.e[1]+E[x][a.a[t+2]];}
G-=h0.e[0].g;R-=h0.e[0].e;
if(h0.link){qf z=E[h[i-1].y][x];G-=z.g;R-=z.e;}
}
qa<Rope>path{{0,-1}};path.reserve(2048);
qa<Label>a0[2],b[2];a0[0].qe({a.c,G,R,0});F records=0;++domains;patterns+=m;
F ans=0;J zl=a.qn(),qI=zl;Label saved{};
for(F i=0;i<m;++i){
if(cpu()>=qq||path.qo()>145000)I M;
b[0].clear();b[1].clear();qf u=h[i];
Z J scale=max(1,a.g);
for(F f=0;f<2;++f){
for(F t=0;t<2;++t){
qf e=u.e[f];if(u.link)e=e+E[t?h[i-1].x:h[i-1].y][f?u.y:u.x];
for(qf l:a0[t]){
l.c+=u.qH[f];if(l.c+mincost[i+1]>B)X;
l.g+=e.g;l.r+=e.e;++arcs;
if(i+1==m){
J v=target(l);if(v<qI+1.e-13)X;
qI=v;saved=l;ans=path.qo();path.qe({l.path,f});++records;X;
}
qh skip=M;
for(qf z:b[f])if(tie(z,l)){skip=qu;++dom;qt;}
if(skip)X;
size_t k=0;for(Z qf&z:b[f])if(!tie(l,z))b[f][k++]=z;b[f].resize(k);b[f].qe(l);
}
}
if(cap&&F(b[f].qo())>cap){
qf ids=qa<F>(b[f].qo());iota(ids.qE(),ids.qq(),0);qa<char>seen(ids.qo());qa<Label>pack;
for(F z=0;z<5;++z){
J fee=(z==0?.23:z==1?.77:z==2?1.4:z==3?4.:241.)*scale*invB,rr=scale*.000002*(z==3?.4:1.);
qf merit=[&](F k){qf t=b[f][k];I t.g-fee*t.c-rr*t.r;};
Z F maxset=(cap+4)/5;
Z F h0=min(F(ids.qo()),maxset+F(pack.qo()));
if(h0<F(ids.qo()))nth_element(ids.qE(),ids.qE()+h0,ids.qq(),[&](F a,F b0){I merit(a)>merit(b0);});
sort(ids.qE(),ids.qE()+h0,[&](F a,F b0){I merit(a)>merit(b0);});
for(F k=0,g=0;k<h0&&g<maxset&&F(pack.qo())<cap;++k)if(!seen[ids[k]]){
pack.qe(b[f][ids[k]]);seen[ids[k]]=1;++g;
}
}
caps+=F(b[f].qo())-pack.qo();b[f].swap(pack);
}
for(qf&v:b[f]){path.qe({v.path,f});v.path=path.qo()-1;}
}
a0[0].swap(b[0]);a0[1].swap(b[1]);++loops;
}
spent+=cpu()-qz;
if(!ans)I M;
out=a;for(F i=m;i--;){if(!ans)I M;qf x=path[ans];if(x.orient)swap(out.a[p[i]],out.a[p[i]+1]);ans=x.path;}
out.zt();
if(ans||out.c>B||out.c!=saved.c||out.g!=saved.g||out.e!=saved.r)I M;
wins+=records;gain=max(gain,qI-zl);I qu;
}
qa<F>choose(Z zs&a,F flavor){
Z J G=max(1,a.g),risk=G*.000002,fee=G*invB;J v[N]={};qh yes[N]={};
qf zk=[&](F x,F y){qf e=E[x][y];I e.g-e.e*risk;};
for(F i=n-1;i>=1;--i){
v[i]=v[i+1];if(!may(a,i))X;
Z F x=a.a[i],y=a.a[i+1],z=a.a[i-1],t=a.a[i+2];
ll qH=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
J qN=zk(z,y)+zk(y,x)+zk(x,t)-zk(z,x)-zk(x,y)-zk(y,t)-fee*qH;
if(flavor==1)qN=-1.;
qv if(flavor==0)qN=max(-17000.,qN);
qv if(flavor==2)qN=max(-17000.,min(17000.,qN))-.34*abs(zk(y,x)-zk(x,y));
qN+=18500.;
if(qN+v[i+2]>v[i]+1.e-9)yes[i]=qu,v[i]=qN+v[i+2];
}
qa<F>p;for(F i=1;i<n;++i)if(yes[i])p.qe(i),++i;
I p;
}
qh run(zs&out,Z zs&a,F flavor,J qq){
if(n<17||cpu()+.009>=qq)I M;
qa<F>p=choose(a,flavor);I p.qo()>2&&polish(out,a,p,30,qq);
}
}
qm chained(J qq){if(cpu()>=qq)I;qk=qI;qX();initW();Learn::init();
for(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qz=cpu(),blockT=heat*Y;for(F i=0;i<=n;++i)oldW[qk.a[i]]=W[qk.a[i]][qk.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,zh=0;J now=qz;qg(qu){
if((chains&15)==0||qV-zh>=250000){now=cpu();zh=qV;}if(now>=qq)I;
J qB=(now-qz)/(qq-qz);static F rotorPhase=0;
if((rotorPhase==0?qB>.20:rotorPhase==1&&qB>.66)&&n>=27&&qq-now>.29){
zs p0;J st=cpu();Z F style=rotorPhase?1:0;++rotorPhase;
if(Rotor::run(p0,qI,style,min(qq-.13,st+.061))&&p0.qn()>qw+1.e-13){
qk=p0;zn();qX();for(F i=0;i<=n;++i)oldW[qk.a[i]]=W[qk.a[i]][qk.a[i+1]];
}
now=cpu();if(now>=qq)I;qB=(now-qz)/(qq-qz);
}
Flux::capture(qB);if(Flux::rounds&&qB>=Flux::late){
zs current=qk;J old=qw;Loom::run(qq);Flux::final(qq);qk=qw>old+1e-12?qI:current;qX();
for(F i=0;i<=n;++i)oldW[qk.a[i]]=W[qk.a[i]][qk.a[i+1]];Flux::rounds=0;now=cpu();if(now>=qq)I;
qB=(now-qz)/(qq-qz);}Repair r{};r.ql=zw(n+1);F tour=(ctrl&2)?zw(tourMax):3;
for(F j=0;j<tour;++j){F d=zw(n+1);qf w=[](F k){I W[qk.a[k]][qk.a[k+1]];};if(w(d)<w(r.ql))r.ql=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+zw(dband):4+zw(14);Move trail[64];
qi::Book book;copy_n(qi::quota,2,qi::balance);qf forbid=[&](F e){
F x=qk.a[e],y=qk.a[e+1];F*p=&W[x][y];book.mark(*p,-qi::S*(1+qi::now));};
J T=(ctrl&1)?blockT:Y*(heat*(1.-qB)+.006*qB);zs keep,origin=qk;
J orig=qk.qn(),record=qw;J kbest=-1e100;F changed=0;Recourse::Pending qs{};
Pend::Hold wait{},saved{};qh switched=M,armed=M,had=M,waiting=M,contains=M;
qh visited=M,pickedBackup=M;for(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=Y*gumb*(1.-roll*qB)*uni();r.coeff=qk.g*invB;qi::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&qi::balance[0]&&zw(100)<rescueProb){qf p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}qv if(rng()&1)cross<1>(r,p);qv cross<-1>(r,p);}
if(zw(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.ql,r.qJ);
if(qs.valid){zr qb Recourse;++offered;J continuation=qs.paid+max(0.,r.qJ);
qh back=continuation+margin*Y<qs.alt+Site::bonus(qs.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&qB>.42;if(back){
++rewound;qs.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qu;
r.zp=qs.other;r.qr=qs.otherPivot;r.qJ=qs.alt;r.zb=-1.e100;++qs.qd;}
qs.valid=M;}if(r.qJ<-1e10)qt;J qD=qk.qn();F oldSize=book.used;qi::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.zp;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
qf update=[&](F i){F&w=W[qk.a[i]][qk.a[i+1]];book.post(w);oldW[qk.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);zn();r.ql=r.qr;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.ql);J val=qk.qn();Learn::sample(r.ql,val);
if(val>kbest){keep=qk;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&qs.qd<Recourse::maxBack&&r.qJ-r.zb<Recourse::spread*Y&&k+1<depth){
J paid=(val-qD)*qL;if(paid<r.zb-Recourse::trigger*Y){
qs.original=q;qs.other=r.backup;qs.zl=oldSize;qs.paid=paid;qs.otherPivot=r.zc;
qs.alt=r.zb-Recourse::faith*r.temp*3.;qs.valid=qu;}}
if((steps&63)==0||qV-zh>=250000){now=cpu();zh=qV;if(now>=qq)qt;}if(ctrl&4){
J residual=(val-orig)*qL-min(0,W[qk.a[r.ql]][qk.a[r.ql+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*Y+branchTax*T)&&!qs.valid)qt;}}
book.undo();if(Learn::qd)Learn::finish(Learn::qd>=depth);++attempt;
if(changed&&kbest>orig+T/qL*logt[rng()&65535]){qk=keep;if(kbest!=orig){++accepted;turn+=changed;}qv++same;
if(qw>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}qv{++stuck;
qk=origin;}if((ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-qB,coolPow)+targetEnd;
blockT=zo(blockT*exp(speed*(target-J(accepted)/attempt)),.004*Y,tmax*Y);accepted=attempt=0;}
if((ctrl&8)&&qk.qn()<qw-24.*T/qL){qk=qI;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)qX();
qv rebuild(lo+1,hi);for(F i=lo;i<=hi;++i)oldW[qk.a[i]]=W[qk.a[i]][qk.a[i+1]];}Learn::sync();}}qb Fray{
zr qb Flux;F task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,qQ,arcs,trims;
Mask by[N];qp Pick{ll qn;U qZ;F zv,k;}qx[CAP*2];F cutoff(F t,Z Mask&qG){F d=t-1;
for(;;){F b=first[t][d],unselected=0;for(F i=0;i<8;++i)unselected+=__builtin_popcountll(qG.a[i]&by[b].a[i]);
F qd=t-1-(b-slack[b])+unselected;if(qd==slack[b])I b;if(qd<0||qd>=d)I 0;d=qd;}}
qh solve(J qq,F cap,qh qS,ll ceiling){++passes;Group*qM=GA,*qr=GB;
Group&root=qM[0];root={};F zj[N],l[N],o[N],p[N],freq[N]={};for(F i=1;i<=n;++i){task[i]=i;
o[i]=qS?V[i].p:V[i].o;p[i]=qS?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];I z?z<0:x<y;});for(F i=0;i<=n;++i){cnt[i]=0;need[i]={};qO[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(F i=1;i<=n;++i){F x=task[i];zj[x]=i;
bound[i]=qS?n+1-V[x].l:V[x].r;l[i]=qS?n+1-V[x].r:V[x].l;
++freq[bound[i]];qO[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.qG.set(i);root.qZ^=token[i];}for(F i=1;i<=n;++i){F x=task[i];must[i]=0;
for(F j=1;j<i;++j){F y=task[j];if(bound[i]<=l[j]||(qS?anc[x][y]:zm[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Z qf&qW=qS?V[x].suc:V[x].pre;
if(qW.empty())root.zq.set(i);for(F y:qW){
F j=zj[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
for(F j=0;j<8;++j){qO[i].a[j]|=qO[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)I M;
for(F t=n;t;--t)for(F d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(F j=0;j<=n/8;++j)for(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F qd=1,sz=8;qg(sz<8*cap)sz*=2;zf[0].dc=low;for(F t=1;t<=n;++t){if(cpu()>=qq)I M;
F num=0;ll worst=ceiling;zu(ht,0,sz*qP(F));qf prune=[&](){++trims;
nth_element(qx,qx+cap,qx+num,[](Z Pick&a,Z Pick&b){
I a.qn==b.qn?a.qZ<b.qZ:a.qn<b.qn;});worst=qx[cap].qn;num=cap;zu(ht,0,sz*qP(F));
for(F j=0;j<num;++j){F u=qx[j].qZ&(sz-1);qg(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(F g=0;g<qd;++g){
if(!(g&63)&&cpu()>=qq)I M;qf&z=qM[g];F b=cutoff(t,z.qG);++qQ;for(F i=0;i<8;++i){
U mask=z.zq.a[i]&qO[t].a[i]&by[b].a[i];qg(mask){F k=i*64+qj(mask);mask&=mask-1;++arcs;
U a=qD(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=zf[g].dc+extra;if(v>worst)X;U qZ=z.qZ^token[k];F u=qZ&(sz-1);qg(ht[u]){
qf&old=qx[ht[u]-1];if(old.qZ==qZ){Mask x=z.qG,y=qM[old.zv].qG;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,qP x))qt;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;qx[num-1]={v,qZ,g,k};}
qv if(v<qx[ht[u]-1].qn)qx[ht[u]-1]={v,qZ,g,k};if(num==cap*2)prune();}}}if(!num)I M;
if(num>cap)prune();qd=num;for(F j=0;j<num;++j){qf u=qx[j];F k=u.k;
links[t][j]=(u.zv<<9)|k;zf[j].dc=u.qn;
qf&y=qr[j];y=qM[u.zv];y.qZ=u.qZ;y.qG.del(k);y.zq.del(k);for(F d=0;d<cnt[k];++d){
F v=succ[k][d];if(!y.qG.intersects(need[v]))y.zq.set(v);}for(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(qM,qr);}zs q=qk;for(F i=n,h=0;i;--i){F z=links[i][h];q.a[qS?n+1-i:i]=task[z&511];h=z>>9;}
q.zt();if(q.c!=zf[0].dc||q.c>ceiling)I M;qh seen[N]={};for(F i=1;i<=n;++i){
F x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)I M;for(F y:V[x].pre)if(!seen[y])I M;
seen[x]=qu;}qk=q;zn();I qu;}qm find(J qq){for(F cap:{128,1024,4096})for(F r=0;r<2;++r){
if(qy||cpu()>=qq)I;solve(qq,cap,r,cap==128?qC.c:B);}}}qb Peel{zr qb Flux;
qh pilot(Z qa<F>&p,F*qD,F*after,J qq,zs&res){qF F Q=11;
F n0=p.qo(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},qU[N]={},need0[N][Q]={};U weight[Q],prod=1;{
zr qb Cup;for(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
for(F j=i+1;j<=n0;j++)if(zm[qC.a[p[i-1]]][qC.a[p[j-1]]])target[i][degree[i]++]=j;}
for(F i=n0;i;--i)++zh,augment(i);for(F i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
for(F i=1;i<=n0;i++)if(!owner[i]){if(q==Q)I M;for(F j=i;j;j=nxt[j]){F y=qC.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F first[N]={},low[N],high[N];for(F k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;qU[band[k]]=k;
F x=qC.a[p[k]];low[x]=0;high[x]=n0-1;qg(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
qg(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)I M;F m=band[n0-1],D=0,off[Q][Q];
for(F i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))I M;prod*=l[i]+1;
for(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(F k:p)for(F y=0;y<l[i];y++)if(anc[qC.a[k]][a[i][y]])need0[qC.a[k]][i]=y+1;}Z ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)I M;F zl[Q],span=0;
for(F i=0;i<q;i++)zl[i]=span,span+=l[i]+1;qa<ll>d((m+1)*D),f((m+1)*D),qH(m*span*q),mu(qH.qo());
ll tilt[N]={};qf pos=[&](F b,F i,F s,F j){I((b*span+zl[i]+s)*q+j);};
qf step=[&](F k,F i,F s,F j,F t){F y=a[i][s];qf&x=V[y];
qh fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
I 4000000000LL*fail+ll(o[i][s]+qD[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(F b=0;b<m;b++){
F v=qU[b];F gp=after[v]-after[v+1],go=qD[v+1]-qD[v];for(F i=0;i<q;i++){ll x=0;for(F z=1;z<=l[i];z++){
qf&u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;for(F j=0;j<q;j++)if(i!=j)qH[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
for(F it=0;it<=rounds;it++){fill(d.qE(),d.qq(),INF);fill(f.qE(),f.qq(),INF);fill(mu.qE(),mu.qq(),INF);
for(F i=1;i<q;i++)for(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(F b=m;b>=0;b--)for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=qU[b];ll&v=d[r];
if(b<m)v=d[r+D]+qH[pos(b,i,s,j)]+qH[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)for(F b=0;b<m;b++)for(F s=0;s<=l[i];s++)for(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=qU[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+qH[u]+qH[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=qq)I M;}for(F b=m-1;b>=0;b--){F lim=qU[b]+1;
qa<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){
for(F j=0;j<q;j++)if(j!=i)u[zl[i]+s]-=qH[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
for(F k=0;k<q;k++)for(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)for(F s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[zl[k]+s]);if(suf[z]!=INF)for(F s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[zl[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)X;
for(F i=0;i<q;i++)for(F s=0;s<=l[i];s++){ll h=INF;
for(F v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)X;ll avg=h+u[zl[i]+s]-pref[q*W+lim];
for(F j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];for(F j=0;j<q;j++)if(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);qH[k]+=z;if(abs(qH[k])>(1LL<<45))I M;}}}}
qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>cal((n0+1)*D);for(F i=1;i<q;i++)for(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];for(F k=n0-1;k>=0;k--){F b=band[k],hole=qU[b]==k&&b<m;
for(F s=l[i];s>=0;s--)for(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;qf get=[&](F x,F y){
I cal[D*(k+1)+h+x*w+y]+(hole?qH[pos(b,i,x,j)]+qH[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=qq)I M;}qp Item{ll paid;U key;F ze,zv;};qa<Item>row={{0,0,0,-1}};
F ht=min(n0+2,19);qa<F>index(1<<ht);qa<pair<ll,F>>heap={{0,0}};F num=0;qg(!heap.empty()){
pop_heap(heap.qE(),heap.qq());qf[f,g]=heap.back();heap.pop_back();if(row[g].ze<0)X;
row[g].ze=~row[g].ze;if(!(++num&255)&&cpu()>=qq)I M;Item qk=row[g];F x[Q],k=0,mass=0;
for(F i=0;i<q;i++)x[i]=qk.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=qC;
qg(k)res.a[p[--k]]=~row[g].ze,g=row[g].zv;I qu;}for(F i=0;i<q;i++)if(x[i]<l[i]){
F y=a[i][x[i]];if(!cand[k].has(y))X;qh ok=qu;for(F j=0;j<q;j++)if(x[j]<need0[y][j])ok=M;
if(!ok)X;U key=qk.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qg(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=qk.paid+ll(mass+qD[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.qo()>=200000){I M;}
index[h]=row.qo();row.qe({1LL<<60,key,0,0});}F id=index[h];qf&u=row[id];if(u.ze<0||u.paid<=fee)X;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(F z=1;z<q;z++)for(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.qo()>=450000)I M;heap.emplace_back(-key0,id);push_heap(heap.qE(),heap.qq());}}I M;}
ll qQ,arcs;F parts,done;qh leaf(Z qa<F>&p,J qq){F m=p.qo();if(m<=1)I qu;
F zj[N],qD[N],after[N],lo[N],hi[N];Mask all;for(F i=1;i<=n;++i)zj[qC.a[i]]=i;
for(F i:p)all.set(qC.a[i]);U qZ=0,random=37499816439ULL;for(F j=0;j<m;++j){
F x=qC.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(F y:V[x].pre)if(all.has(y))need[x].set(y);qv l=max(l,zj[y]+1);
for(F y:V[x].suc)if(!all.has(y))r=min(r,zj[y]-1);
lo[x]=l;hi[x]=r;for(F t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;qZ^=random;}F o=0,w=0;
for(F i=1;i<=n;++i)if(!all.has(qC.a[i]))w+=V[qC.a[i]].p;for(F i=1,t=0;i<=n;++i){F x=qC.a[i];
if(all.has(x)){qD[t]=o;after[t++]=w;}qv o+=V[x].o,w-=V[x].p;}zs q;if(pilot(p,qD,after,qq,q))goto publish;{
Mask dom[N]={};for(F z:p){F y=qC.a[z];for(F h:p){F x=qC.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])X;qh ok=qu;
for(F a:V[y].suc)if(all.has(a)&&!zm[x][a]&&lo[a]<=hi[x]){ok=M;qt;}if(!ok)X;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)X;
for(F t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:zj[t],top=all.has(t)?hi[t]:zj[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=qq)I M;}
qp State{Mask qG;U h;F head;ll val;};qa<State>a,b;qa<zi>trace;
static F tab[1<<17];F qz[N];a.assign(1,State{all,qZ,0,0});trace.clear();for(F t=0;t<m;++t){
qz[t]=trace.qo();if(qz[t]>12000000)I M;zu(tab,0,qP tab);b.clear();
for(F j=0;j<(F)a.qo();++j){if(!(++qQ&63)&&cpu()>=qq)I M;qf&u=a[j];Mask zq;
for(F z=0;z<8;++z){U f=u.qG.a[z]&cand[t].a[z];qg(f){F y=z*64+qj(f);f&=f-1;
if(!u.qG.intersects(need[y]))zq.set(y);}}for(F z=0;z<8;++z){U f=zq.a[z];qg(f){
F y=z*64+qj(f);f&=f-1;if(zq.intersects(dom[y]))X;++arcs;
ll qn=u.val+ll(u.head+qD[t])*V[y].p+ll(after[t])*V[y].o;Mask qG=u.qG;qG.del(y);U h=u.h^token[y];
F id=h&131071;qg(tab[id]){qf&v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.qG,&qG,qP qG))qt;
id=(id+1)&131071;}if(!tab[id]){if(b.qo()==65536)I M;b.qe({qG,h,u.head+V[y].o,1LL<<61});
tab[id]=b.qo();trace.qe(0);}F k=tab[id]-1;if(qn<b[k].val)b[k].val=qn,trace[qz[t]+k]=(j<<9)|y;}}}
if(b.empty())I M;a.swap(b);}q=qC;
for(F i=m-1,k=0;i>=0;--i){zi h=trace[qz[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.zt();F seen[N]={};for(F i=1;i<=n;++i){F x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)I M;
for(F y:V[x].pre)if(!seen[y])I M;seen[x]=1;}if(q.c<qC.c){qk=q;zn();}I qu;}
qm run(J qq){qa<qa<F>>pending(1);for(F i=1;i<=n;++i)pending[0].qe(i);
qg(!pending.empty()&&cpu()<qq){qf p=zp(pending.back());pending.pop_back();F m=p.qo(),a=0,b=0,qI=0;
for(F i=0;i<m;++i){F lo=n,hi=0;for(F j=i;j<m;++j){qf&v=V[qC.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])qt;if(j+1<m&&hi>=p[j+1])X;F d=min(j+1-i,m-j-1+i);if(d>qI)qI=d,a=i,b=j+1;}}if(qI){
pending.emplace_back(p.qE()+a,p.qE()+b);p.erase(p.qE()+a,p.qE()+b);pending.qe(zp(p));}qv{
++parts;for(F j=0;j<m;++j)cand[j]={};done+=leaf(p,qq);}}}}qb Trim{F dropped=0;qh extra(F x,F y){
I V[x].r<V[y].l||(zm[x]&anc[y]).any();}qm run(){for(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){I extra(x,y);});erase_if(V[x].pre,[&](F y){I extra(y,x);});}}}
qb SP{
qp Block{F O,P;qa<F>v;};
F para,seri,recursed;
qh qD(Z Block&a,Z Block&b){I ll(a.P)*b.O>ll(b.P)*a.O;}
qa<qa<F>>components(bitset<N>qG,qh compar){
qa<qa<F>>z;
qg(qG.any()){
size_t x=qG._Find_first();qG.qX(x);z.emplace_back(1,x);qf&v=z.back();
for(size_t i=0;i<v.qo();++i){
F u=v[i];qf mask=anc[u]|zm[u];mask=(compar?mask:~mask)&qG;qG^=mask;
for(size_t y=mask._Find_first();y<N;y=mask._Find_next(y))v.qe(y);
}
}
I z;
}
qh solve(Z qa<F>&jobs,qa<Block>&out,J qq){
if(cpu()>=qq)I M;
++recursed;if(jobs.qo()==1){F x=jobs[0];out.qe({V[x].o,V[x].p,{x}});I qu;}
bitset<N>mask;for(F x:jobs)mask.set(x);
qf z=components(mask,qu);qh parallel=z.qo()>1;
if(!parallel){
z=components(mask,M);if(z.qo()==1)I M;
sort(z.qE(),z.qq(),[](Z qa<F>&a,Z qa<F>&b){I zm[a.front()][b.front()];});++seri;
}qv++para;
for(Z qf&v:z){
qa<Block>p;if(!solve(v,p,qq))I M;
for(qf&j:p){
out.qe(zp(j));
qg(!parallel&&out.qo()>=2&&qD(out.back(),out[out.qo()-2])){
Block b=zp(out.back());out.pop_back();qf&a=out.back();
a.O+=b.O;a.P+=b.P;a.v.insert(a.v.qq(),b.v.qE(),b.v.qq());
}
}
}
if(parallel)stable_sort(out.qE(),out.qq(),qD);
I qu;
}
qh make(zs&q,J qq){
for(F x=1;x<=n;++x)if(V[x].l>1+(F)anc[x].qd()||V[x].r<n-(F)zm[x].qd())I M;
qa<F>z(n);iota(z.qE(),z.qq(),1);qa<Block>blocks;
if(!solve(z,blocks,qq))I M;
F p=0,at[N]={};for(Z qf&b:blocks)for(F x:b.v){at[x]=++p;q.a[p]=x;}
if(p!=n)I M;
for(F x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)I M;for(F y:V[x].suc)if(at[x]>=at[y])I M;}
q.zt();I qu;
}
qm seed(){if(n<20)I;zs z;if(make(z,cpu()+.014)&&z.c<=B){qk=z;zn();}}
}

F main(){read();qC.c=1LL<<62;construct(0.);if(n>1){for(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(F i=0;i<8&&(!qy||i<2);++i)construct(uni()*.25);if(!qy)SP::seed();if(!qy){Density::compute();construct(0.,qu);
if(!qy){qk=qC;tiled(LIMIT*.8);}if(!qy)Frame::za(LIMIT*.81);if(!qy)Peel::run(LIMIT*.26);
if(!qy)Fray::find(LIMIT*.68);}qk=qC;qX();if(!qy)anneal(cpu(),LIMIT,qu);
if(qy&&cpu()+.002<LIMIT){Trim::run();qk=qI;qX();lists(Q+n*85000.);J fr=.09;
initSpan();J now=cpu();anneal(now,now+(LIMIT-now)*fr,M);chained(LIMIT);}}qf&res=qy?qI:qC;
#ifdef TRACE_ROTOR
fprintf(stderr,"ROTOR scopes %d words %d edges %d dom %d cap %d loops %d records %d gain %.8f cpu %.8f\n",
Rotor::domains,Rotor::patterns,Rotor::arcs,Rotor::dom,Rotor::caps,Rotor::loops,Rotor::wins,Rotor::gain,Rotor::spent);
#endif

for(F i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
