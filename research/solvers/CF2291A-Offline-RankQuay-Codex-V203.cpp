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
#define G int
#define J for
#define X return
#define Y double
#define Z min
#define Q0 false
#define Q1 continue
#define Q2 edgeScale
#define Q3 namespace
#define Q4 inline
#define Q5 count
#define Q6 while
#define Q7 bool
#define Q8 cheap
#define Q9 const
#define Qa void
#define Qb vector
#define Qc Ledger
#define Qd true
#define Qe cur
#define Qf push_back
#define Qg value
#define Qh next
#define Qi break
#define Qj else
#define Qk pivot
#define Ql auto
#define Qm delta
#define Qn reroute
#define Qo slot
#define Qp struct
#define Qq end
#define Qr feasible
#define Qs choices
#define Qt before
#define Qu bestVal
#define Qv constexpr
#define Qw mandatory
#define Qx size
#define Qy max
#define Qz lower
#define J0 left
#define J1 start
#define J2 price
#define J3 highest
#define J4 rest
#define J5 begin
#define J6 changed
#define J7 limit
#define J8 progress
#define J9 best
#define Ja cost
#define Jb active
#define Jc sizeof
#define Jd states
#define Je release
#define Jf Recourse
#define Jg bits
#define Jh right
#define Ji cap
#define Jj pos
#define Jk prev
#define Jl weak
#define Jm hash
#define Jn scanned
#define Jo seen
#define Jp timeout
#define Jq backwards
#define Jr pre
#define Js rescue
#define Jt second
#define Ju last
#define Jv live
#define Jw reset
#define Jx stamp
#define Jy trial
#define Jz using
#define X0 memcpy
#define X1 rank
#define X2 cpu
#define X3 val
#define X4 alternate
#define X5 clamp
#define X6 unsigned
#define X7 arcHistory
#define X8 retain
#define X9 State
#define Xa after
#define Xb depth
#define Xc ready
#define Xd pick
#define Xe Group
#define Xf assess
#define Xg base
#define Xh memset
#define Xi move
#define Xj owner
#define Xk paid
#define Xl parent
#define Xm root
#define Xn trace
#define Xo desc
#define Xp read
#define Xq first
#define Xr slope
#define Xs tryIt
#define Xt cursor
#define Xu intersects
#define Xv random
#define Xw LIMIT
#define Xx augment
#define Xy ceiling
#define Xz head
#define Z0 items
#define Z1 key
#define Z2 mobility
#define Z3 need
#define Z4 original
#define Z5 pending
#define Z6 priority
#define Z7 rightEnd
#define Z8 row
#define Z9 shift
#define Za total
#define Zb INF
#define Zc backup
#define Zd candidate
#define Ze future
#define Zf high
Jz Q3 std;Jz ll=long long;Qv G N=508;Y Xw=4.52;
Q4 Y X2(){X clock()*(1./CLOCKS_PER_SEC);}Q3 Input {char buf[1<<16];G x=0,y=0;
Q4 G Qh(){if(x>=y){x=0;y=(G)fread(buf,1,Jc buf,stdin);if(!y)X 0;}X buf[x++];}
ll Xp(Q7 f=Q0){G c=Qh();Q6(c<=32&&c)c=Qh();ll a=0;Q6(c>='0'&&c<='9'){a=a*10+c-'0'; c=Qh();}
if(f){G k=1000;a*=k;if(c=='.'){c=Qh();Q6(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qh();}}}X a;}}
uint64_t seed=14536031621304249141ULL;Q4 uint32_t rng(){seed^=seed<<7;seed^=seed>>9;X (uint32_t)seed;}
Q4 G Xd(G n){X G((uint64_t(rng())*n)>>32);}Q4 Y uni(){X (rng()+.5)*0x1p-32;}
Qp Edge{G g,e;};Q4 Edge operator+(Edge a, Edge b){X {a.g+b.g,a.e+b.e};}
Q4 Edge operator-(Edge a, Edge b){X {a.g-b.g,a.e-b.e};}Qp Node{G l,r,o,p;Qb<G> Jr,suc;};
G n,m;ll B,Cbase;Y invB;Node V[N];G Q; Edge E[N][N];G top[N],nt;bitset<N> anc[N],Xo[N];G dl[N];
Qp Plan {G a[N]={};ll c=0; G g=0,e=0;Qa Xf(){c=Cbase;g=Q;e=0;ll o=0;J(G i=1;i<=n;++i){
G x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
Y Qg()Q9{X (g==0&&n>1?-60.:log((Y)Qy(g,1)))-c*invB-.000002*e;}} Qe,J9,Q8;
Y Qu=-1e60;Q7 Qr=Q0;Qa Xp(){Jz Input::Xp;n=Xp();ll L=Xp(); B=Xp();invB=1./B;
J(G i=1;i<=n;++i){Q+=Xp(1);Node& h=V[i];h.o=Xp();h.p=Xp(); Cbase+=L*h.p+Xp()*h.o;}
J(G i=1;i<=n;++i)J(G j=1;j<=n;++j)E[i][j].g=Xp(1);
J(G i=1;i<=n;++i)J(G j=1;j<=n;++j)E[i][j].e=Xp(1);m=Xp();
J(G i=1;i<=m;++i){G u=Xp(),v=Xp();V[u].suc.Qf(v);V[v].Jr.Qf(u);}G cnt[N];
J(G i=1;i<=n;++i){V[i].l=Xp();V[i].r=Xp();if(!(cnt[i]=(G)V[i].Jr.Qx()))top[nt++]=i;}J(G i=0;i<n;++i){
G x=top[i];V[x].l=Qy(V[x].l,1+(G)anc[x].Q5());
J(G y:V[x].suc){V[y].l=Qy(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=Qd;if(!--cnt[y])top[nt++]=y;}}
J(G i=n-1;i>=0;--i){G x=top[i];V[x].r=Z(V[x].r,n-(G)Xo[x].Q5());
J(G y:V[x].Jr){V[y].r=Z(V[y].r,V[x].r-1);Xo[y]|=Xo[x];Xo[y][x]=Qd;}++dl[V[x].r];}}Qa X8(){
if(Qe.c<Q8.c) Q8=Qe;if(Qe.c<=B){Y v=Qe.Qg();if(v>Qu){Qr=Qd;J9=Qe;Qu=v;}}}
Q3 Density {Qp Arc{G u,rev;ll flow;};Qp Cut{Qb<Arc> adj[N+2];G lev[N+2],Jj[N+2],q[N+2];
static Qv G S=0,T=N;Qa add(G x,G y,ll Ji){
adj[x].Qf({y,G(adj[y].Qx()),Ji});adj[y].Qf({x,G(adj[x].Qx())-1,0});}Q7 bfs(){
Xh(lev,0,Jc lev);lev[0]=1;q[0]=0;G h=0,t=1;Q6(h<t){G x=q[h++];
J(Ql &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}X lev[T];}ll push(G x,ll Ji){
if(x==T)X Ji;J(G& k=Jj[x];k<(G)adj[x].Qx();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,Z(Ji,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;X z;}}}lev[x]=0;X 0;}Qa run(){
Q6(bfs()){Xh(Jj,0,Jc Jj);Q6(push(S,1LL<<60)>0){}}}};Cut net;G mark[N],version;Y pr[N];
Qa split(Q9 Qb<G>& s){ll O=0,P=0;++version;
J(G x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.Qx()>1){
net.adj[0].clear();net.adj[N].clear();J(G x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);Qj if(z<0)net.add(x,N,-z);J(G y:V[x].Jr)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();Qb<G> a,b;J(G x:s)(net.lev[x]?a:b).Qf(x);
if(!a.empty()&&!b.empty()){split(a);split(b);X;}}Y f=5.*P/(O+5.*P);J(G x:s)pr[x]=f;}
Qa compute(){Qb<G> all(n);iota(all.J5(),all.Qq(),1);split(all);}}Q7 tile(G l,G r,Y Qq){
G k=r-l+1;if(k<2||k>20)X Q0;G id[N]={},pr[21]={},ok[21]={};G a[21];
J(G i=0;i<k;++i){G x=Qe.a[l+i];a[i]=x;id[x]=1<<i;}J(G i=0;i<k;++i){
G x=a[i];J(G y:V[x].Jr)pr[i]|=id[y];J(G j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
Q9 G L=1<<k;Qv ll inf=1LL<<61;static ll f[1<<20];static G poff[1<<20];static X6 char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;J(G s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&X2()>Qq)X Q0;
G v=ok[__builtin_popcount(s)]&~s;Q6(v){G j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)Q1;
G t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)X Q0;G z=L-1;J(G i=r;i>=l;--i){G j=from[z];z^=1<<j;Qe.a[i]=a[j];}X Qd;}
Qa tiled(Y Qq){G rmax=0,l=1;J(G i=1;i<=n&&X2()<Qq;++i){rmax=Qy(rmax,V[Qe.a[i]].r);
if(rmax==i){tile(l,i,Qq);l=i+1;}}Qe.Xf();X8();}Q3 Block {Jz Bits=bitset<N>;Jz U=uint64_t;
Qp Lot{U free[8]{},Jv=0;G Qh[N],Jk[N],Zf=0,Xt=0,X1=0;Qa open(){Qh[0]=1;J(G t=1;t<=n;++t){
Qh[t]=t+1;Jk[t]=t-1;G q=t>>6;free[q]|=U(1)<<(t&63);Jv|=U(1)<<q;}Jk[n+1]=n;}Qa put(G x){
G q=x>>6;U Jg=free[q]&(~U(0)<<(x&63));if(!Jg){U mask=Jv&(~U(0)<<(q+1));if(!mask){Zf=n+1;X;}
q=__builtin_ctzll(mask);Jg=free[q];}G j=q*64+__builtin_ctzll(Jg);free[q]^=Jg&-Jg;if(!free[q])Jv^=U(1)<<q;
Zf=Qy(Zf,j);if(j<=Xt){--X1;if(j==Xt)Xt=Jk[j];}Qh[Jk[j]]=Qh[j];Jk[Qh[j]]=Jk[j];}
G J1(G d){if(d<=0)X 1;Q6(X1<d)++X1,Xt=Qh[Xt];Q6(X1>d)--X1,Xt=Jk[Xt];
X Xt+1;}};Bits support(Q9 G* jobs,G k){if(k<1||k>n)X {};G l=1,r=n+1-k;Bits pin,Jr,post;
J(G i=0;i<k;++i){G x=jobs[i];if(pin[x]||Jr[x])X {};l=Qy(l,V[x].l-i);r=Z(r,V[x].r-i);if(l>r)X {};
pin.set(x);Jr|=anc[x];post|=Xo[x];}Jr&=~pin;post&=~pin;if((Jr&post).any())X {};G Xz[N]{},link[N]{};
J(G i=1;i<=n;++i)if(!pin[i]){if(Jr[i])l=Qy(l,V[i].l+1);if(post[i])r=Z(r,V[i].r-k);G d=Jr[i]?1:V[i].r;
link[i]=Xz[d];Xz[d]=i;}if(l>r)X {};Lot p;p.open();G m=0,Qm[N]{};J(G b=1;b<=n;++b){
J(G j=Xz[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}G h=b-k+1;if(!m||p.Zf<h)Q1;
G lo=p.J1(h-m),hi=Z(b+1,p.Zf);assert(lo>=1&&lo<=hi);++Qm[lo];--Qm[hi+1];}Bits ans;
J(G t=1,v=0;t<=r;++t){v+=Qm[t];if(!v&&t>=l)ans.set(t);}X ans;}}Q3 Frame {Qv G K=20;
Jz U=X6;G J0[N],Jh[N],regret[N][N],order[N][K],pred[N][K],Qo[N],drop[N];
ll Jd,arcs,cuts;G width;Q7 tighten(Y Qq){J(G i=1;i<=n;++i){if(!(i&31)&&X2()>Qq)X Q0;
Ql support=Block::support(&i,1);if(support.none())X Q0;G a=1,b=n;Q6(!support[a])++a;
Q6(!support[b])--b;J0[i]=a;Jh[i]=b;}fill(dl,dl+n+1,0);J(G i=1;i<=n;++i){
V[i].l=J0[i];V[i].r=Jh[i];++dl[Jh[i]];}X Qd;}ll tab[K][2][1024];
Q4 ll at(G s,G c,G j){X regret[order[s][c]][order[s][j]];}Q7 solve(Y Qq){width=0;
G id[N]={},Xg[N]={},used=0;fill(Qo,Qo+n+1,0);fill(drop,drop+n+1,0);J(G t=1;t<=n;++t){
J(G x=1;x<=n;++x)if(V[x].l==t){G h=__builtin_ctz(~U(used));if(h==K){width=K+1;X Q0;}
width=Qy(width,h+1);id[x]=h;used|=1<<h;J(G j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
Qo[t]=used;used^=drop[t];}if(X2()>Qq||!width)X Q0;ll Qz=Cbase;J(G i=1;i<=n;++i)J(G j=1;j<i;++j){
G u=V[i].o*V[j].p,v=V[j].o*V[i].p;G J9=(Xo[i][j]||V[i].r<=V[j].l)?u:(Xo[j][i]||V[j].r<=V[i].l)?v:Z(u,v);
Qz+=J9;regret[i][j]=Qy(0,u-J9);regret[j][i]=Qy(0,v-J9);}if(Qz>B)X Q0;
Q9 G Qx=1<<width,Jg=width/2,lo=1<<Jg,hi=Qx>>Jg;G frequency[K+1]={},Za=0,done=0;
Qb<G> Z1(Qx);J(G j=0;j<Qx;++j)Z1[j]=frequency[__builtin_popcount(j)]++;J(G t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);Xg[t]=Za;Za+=frequency[t-done];}if(X2()>Qq)X Q0;
Qv ll inf=1LL<<61;Qb<X6 char> history(Za);
Qb<ll> Ja[]={Qb<ll>(Qx,inf),Qb<ll>(Qx,inf)};Qb<G> Jv[2];
Ja[0][0]=Qz;Jv[0].Qf(0);J(G t=1;t<=n;++t){if(X2()>Qq)X Q0;
G a=(t-1)&1,b=1-a;Jv[b].clear();ll constant[K];J(G h=0;h<width;++h)if(Qo[t]>>h&1){G x=order[t][h],q=0;
J(G y:V[x].Jr)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;J(G j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;J(G j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
J(G j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,Jg+__builtin_ctz(j));}J(G s:Jv[a]){
if(!(++Jd&8191)&&X2()>Qq)X Q0;ll Qg=Ja[a][s];Ja[a][s]=inf;
G Qs=Qo[t]&~s,must=Qs&drop[t];if(must){if(must&(must-1))Q1;Qs=must;}Q6(Qs){
G h=__builtin_ctz(Qs);Qs&=Qs-1;if(pred[t][h]&~s)Q1;G Qh=(s|(1<<h))&~drop[t];++arcs;
ll v=Qg+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>Jg];if(v>B){++cuts;Q1;}if(v>=Ja[b][Qh])Q1;
if(Ja[b][Qh]==inf)Jv[b].Qf(Qh);Ja[b][Qh]=v;history[Xg[t]+Z1[Qh]]=h;}}
if(Jv[b].empty())X Q0;}Plan q=Qe;G s=0;J(G i=n;i;--i){G h=history[Xg[i]+Z1[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.Xf();if(s||q.c!=Ja[n&1][0]||q.c>B)X Q0;G X1[N]={};
J(G i=1;i<=n;++i){G x=q.a[i];if(!x||x>n||X1[x]||V[x].l>i||V[x].r<i)X Q0;
J(G y:V[x].Jr)if(!X1[y])X Q0;X1[x]=i;}Qe=q;X8();X Qd;}Qa Js(Y Qq){
if(!tighten(Qq))X;Qe=Q8;tiled(Qq);if(!Qr)solve(Qq);}}Y Z6[N];
Qa construct(Y noise,Q7 iso=Q0){G cnt[N],rem[N]={};Y pri[N];ll O[N],P[N];J(G i=n-1;i>=0;--i){
G x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].Jr.Qx();Ql& s=V[x].suc;
if(s.Qx()>1)sort(s.J5(),s.Qq(),[&](G i,G j){X O[i]*P[j]<O[j]*P[i];});
J(G y:s)if(V[y].Jr.Qx()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
Z6[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
J(G t=1;t<=n;++t){G J7=t,q=0;Q6(J7<n&&(q+=rem[J7])<J7-t+1)++J7;Y Z1=-1.e80;G x=0;
J(G j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=J7&&pri[j]>Z1){x=j;Z1=pri[j];}
assert(x);Qe.a[t]=x;cnt[x]=-1;--rem[V[x].r];J(G y:V[x].suc)--cnt[y];}Qe.Xf(); X8();}
G ix[N],po[N],pp[N],leftEnd[N],Z7[N];G sl[N],sr[N];Edge lost[N];G tmp[N];Q4 G le(G x){
G v=leftEnd[x];if(v)X v;v=V[x].l;J(G y:V[x].Jr)v=Qy(v,ix[y]+1);X leftEnd[x]=v;}Q4 G ri(G x){
G v=Z7[x];if(v)X v;v=V[x].r;J(G y:V[x].suc)v=Z(v,ix[y]-1);X Z7[x]=v;}
Q4 Qa rebuild(G l,G r,Q7 Jw=Q0){G* a=Qe.a;J(G i=l;i<=r;++i){
G x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!Jw){J(G u:h.Jr)Z7[u]=0;J(G u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}Qa Jw(){
Xh(leftEnd,0,Jc leftEnd);Xh(Z7,0,Jc Z7);rebuild(1,n,Qd);}
Q4 Q7 Z9(G b,G c,G d){if(!d)X Qd;G* z=d>0?sr:sl;G h=abs(d);
J(G j=b+1;j<=c;++j)if(z[j]<h)X Q0;X Qd;}Q4 Q7 fwd(G a,G b,G d){
if(b==a+1)X ri(Qe.a[b])>=d;J(G i=b;i>a;--i){if(sr[i]<d-b)X Q0;
J(G j:V[Qe.a[i]].suc)if(ix[j]>b&&ix[j]<=d)X Q0;}X Qd;}Q4 Q7 rev(G a,G c,G d){
if(c+1==d)X le(Qe.a[d])<=a+1;J(G i=c+1;i<=d;++i){if(sl[i]<c-a)X Q0;
J(G j:V[Qe.a[i]].Jr)if(ix[j]>a&&ix[j]<=c)X Q0;}X Qd;}Qp Move {G a,b,c,d;ll dc;Edge dx;
Q4 Q7 ok() Q9 {if(b==c){if(b-a<=d-c)X fwd(a,b,d)&&Z9(c,d,a-b);X rev(a,c,d)&&Z9(a,b,d-c);}
X fwd(a,b,d)&&rev(a,c,d)&&Z9(b,c,d-c-(b-a));}Q4 Qa eval(){G* p=Qe.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}Qj{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Q4 Qa apply(){G* p=Qe.a;G x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){X0(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);X0(p+a+z+1,tmp,x*4);}
Qj{X0(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);X0(p+a+1,tmp,z*4);}}Qj if(x==z){
J(G i=1;i<=x;++i)swap(p[a+i],p[c+i]);}Qj{
X0(tmp,p+a+1,x*4);X0(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
X0(p+a+1,tmp+x,z*4);X0(p+c+z-x+1,tmp,x*4);}Qe.g+=dx.g;Qe.e+=dx.e;Qe.c+=dc;if(y&&x==z){
G u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;J(G k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}Qj rebuild(a+1,d);}};Y Q2=1;G topK[N],nbr[N][N];Qa lists(Y J2){Y s=0,s2=0;G Q5=0;
J(G i=1;i<=n;++i){Ql h=[&](G j){X E[i][j].g-J2*.000002*E[i][j].e;};G t=0;
J(G j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(Xo[i][j]&&(Xo[i]&anc[j]).any()) Q1;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++Q5;}
sort(nbr[i],nbr[i]+t,[&](G x,G y){X h(x)>h(y);});topK[i]=t;}
if(Q5)Q2=Qy(50.,sqrt(Qy(0.,s2/Q5-(s/Q5)*(s/Q5))));}Q4 G span(G h){G t=rng()&7;
if(t<2)X h;if(t<5)X Z(h,12);if(t==5)X Z(h,4);X 1+Xd(h);}
Q4 G length(){X 1+__builtin_ctz((rng()&0x3fff)|0x4000);}Q4 Q7 suggest(Move& u,G kind){
G i=1+Xd(n),x=Qe.a[i];if(kind<4){Q7 dir=rng()&1;G h=dir?ri(x)-i:i-le(x);if(h<1)X Q0;
G j=1+Xd(span(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}Qj{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;Qj u.b=u.a+1;}}Qj if(kind<8){if(i==n)X Q0;G j=i+1+Xd(span(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=Z(i+length()-1,j-1);Qj u.b=u.c=Qy(i,j-length());}Qj{
G l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)X Q0;u.b=u.a+l;u.c=u.d-r;}}Qj{
G k=topK[x];if(!k)X Q0;G v=nbr[x][Xd(Z(k,8+Xd(48)))];G j=ix[v];if(i+1==j)X Q0;
G t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=Z(n,j+t-1);}Qj{u.a=Qy(0,i-t);u.b=u.c=i;u.d=j-1;}}Qj{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?Z(i-1,j+t-1):Qy(j,i-t);}}X Qd;}ll tries=0,legal=0,applied=0;
Y logt[65536];Qa anneal(Y J1,Y stop,Q7 Ja){if(!(stop>J1))X;
Y initial=Ja?2.5e8:Q2*.65;Y terminal=Ja?4e4:Q2*.038;J(G batch=0;;++batch){
Y f=(X2()-J1)/(stop-J1);if(!(f<1.))Qi;Y T=initial*pow(terminal/initial,f);J(G k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,Xd(Ja?8:12))||!v.ok())Q1;++legal;v.eval();if(!Ja&&Qe.c+v.dc>B)Q1;
Y diff=Ja?-Y(v.dc):v.dx.g-Qy(Qe.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])Q1;v.apply();++applied;X8();if(Ja&&Qr)X;}}}
alignas(64) G W[N][N],oldW[N];Y J2;Q3 Mast {G lo[N],hi[N],k0[N],Qm[N][N];ll y0[N][N];Qa load(){
J(G x=1;x<=n;x++){G a=0,b=0;ll z=0;J(G i=1;i<=n;i++)if(i!=x){G c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}Qj if(!Xo[x][i]&&V[x].r>V[i].l){Qm[x][b++]=c-d;z+=Qy(0,d-c);}}
k0[x]=a;lo[x]=Qy(a,V[x].l-1);hi[x]=Z(a+b,V[x].r-1);sort(Qm[x],Qm[x]+b);y0[x][a]=z;
J(G t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qm[x][t];}}ll cone(G x,G y){
G a=Qy(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1);if(a>b)X 1LL<<55;Q6(a<b){G t=(a+b)/2;
if(Qm[x][t-k0[x]]+Qm[y][t+1-k0[y]]<0)a=t+1;Qj b=t;}
G d=Xo[x][y]||V[x].r<=V[y].l?0:Qy(0,V[x].o*V[y].p-V[y].o*V[x].p);X Qy<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
G wk[N][N];Qa initW(){J2=Qy(Qe.g,1);G u[N]={},v[N]={};static Q7 good[N][N];
J(G x=1;x<=n;++x)J(G t=0;t<topK[x];++t)good[x][nbr[x][t]]=Qd;
J(G x=0;x<=n;++x)J(G y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*J2*E[x][y].e);Mast::load();
J(G x=1;x<=n;x++)J(G j=0;j<topK[x];j++){G y=nbr[x][j];
wk[x][y]=lround(Z(Q2*.47,Mast::cone(x,y)*(J2*invB*.22)));W[x][y]-=wk[x][y];}J(G it=0;it<3;++it){
J(G x=1;x<=n;++x){G a[N],t=0;J(G y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){G h=Z(3,(t-1)/5);nth_element(a,a+h,a+t,greater<G>());u[x]=a[h];}}J(G y=1;y<=n;++y){G a[N],t=0;
J(G x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){G h=Z(3,(t-1)/5);nth_element(a,a+h,a+t,greater<G>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;J(G x=0;x<=n;++x)J(G y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];Q4 Y jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
X noise[j];}long long chains,steps,imps,Jn;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
Qa initSpan(){J(G h=0;h<=10;++h)J(G x=1;x<=n;++x) spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}
G arcMode=1,arcGate=645,X7=0,arcExact=5;Y arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
Qp Arm {G floor[N],Qh[N],mid[N],ok[N];} armF,armR;Q3 Pend {G mode=7,span=99,capacity=3;
Y weight=.85,minimum=.10,margin=0.,Xy=.95;ll enqueued,promoted,held,cut,records;Qp Hold{
G Q5=0,x[3],y[3];G Jj(G j=0)Q9{X j>=Q5?-1:ix[x[j]];}
G debt(G j=0)Q9{X j>=Q5?0:Qy(0,-W[x[j]][y[j]]);}Y rebate()Q9{
Ql v=[&](G i){X X5(debt(i)-minimum*Q2,0.,Xy*Q2);};X weight*v(0);}
Q7 apply(Q9 Move& q,G& p){G* a=Qe.a;G r[7],m=0,Jk=-1;Ql Z1=[&](G j){X oldW[a[j]];};
J(G i=0;i<Q5;++i){G z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(Jk<0)Jk=z;}Qj ++cut;}
Q7 J6=Jk>=0&&Z1(Jk)+margin*Q2<Z(0,Z1(p));if(J6){++promoted;p=Jk;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;Q5=0;J(G i=0;i<m;++i){
G z=r[i],v=Z1(z);if(z==p||v>= -minimum*Q2)Q1;G j=Q5;if(j==capacity&&oldW[x[j-1]]<=v)Q1;
if(j==capacity)--j;Qj ++Q5;Q6(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}X J6;}};}Q3 Qc {Qv G S=1<<23;G now,quota[2]={51,51},balance[2];
Y toll[2]={.30,.08};Q4 G code(G x){X (S/2-x)>>23;}Q4 G age(G i){X i!=now;}
Q4 G lift(G& a,G& b,G& c,G& d,G m){G r=code(m),Qo=age(r);if(!balance[Qo])X -1;
if(m==a)a+=r*S;Qj if(m==b)b+=r*S;Qj if(m==c)c+=r*S;Qj d+=r*S;X Qo;}Qp Entry{G *where,Qt;};
Qp Book{Entry a[512];G used=0;Qa mark(G& x,G d){a[used++]={&x,x};x+=d;}Qa undo(G b=0){
Q6(used>b){Ql [p,v]=a[--used];*p=v;}}Qa post(G& x){if(x< -S/2){G r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}Qp Repair {G f[3],g[3],owed;Y extra=0.,discount=0.,low,Ji;Q7 Jb;
Qa prepare(Q9 Pend::Hold& wait,Q7 two,G k=0){
owed=wait.Q5;J(G i=0;i<3;++i){f[i]=wait.Jj(i);g[i]=Z(250000,wait.debt(i));}
Jb=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*Q2;Ji=Pend::Xy*Q2;
extra=beta*Qy(g[0]+discount*X5(g[1]-low,0.,Ji),discount*Ji)+.01;}
Q4 Y add(G a,G b,G c,G d,G x,G y,G z,G t=0){G Jk[2]={},s=0;J(G i=0;i<owed&&s<2;++i){
G h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)Jk[s++]=g[i];}G j=Z(x,y),k=Z(z,t),l=Qy(j,k),m=Z(Qy(x,y),Qy(z,t));
G one=X5(-Z(j,k),0,250000),two=X5(-Z(l,m),0,250000);G p=Qy({two,Z(Jk[0],one),Jk[1]});
X beta*(Qy(0,Jk[0]-one)+discount*X5(p-low,0.,Ji));}G Qk; Y beta,temp,coeff;
Y J3,Jt;Move Xi,Zc;G Qh,X4;Q4 Qa offer(Y h,G a,G b,G c,G d,G nx){
if(h>J3){Jt=J3;Zc=Xi;X4=Qh;J3=h;Xi.a=a;Xi.b=b;Xi.c=c;Xi.d=d;Qh=nx;}Qj{
Jt=h;Zc.a=a;Zc.b=b;Zc.c=c;Zc.d=d;X4=nx;}}
template<Q7 reverse>Q4 Qa Xs(G a,G b,G d){++Jn;G* p=Qe.a;
G x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];G Jl=Z(x,Z(y,z)),Xk=-1;if(Jl< -Qc::S/2){
G zero=0;Xk=Qc::lift(x,y,z,zero,Jl);Jl=Z(x,Z(y,z));if(Xk<0||Jl< -Qc::S/2)X;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(Qe.c+dc>B)X;
Y h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*Qy(-250000,Z(0,Jl))-coeff*dc+temp*jitter();
if(Xk>=0)h-=Qc::toll[Xk]*Q2;if(Jb&&h>Jt-extra)h+=add(a,b,b,d,x,y,z);
if(h>Jt)offer(h,a,b,b,d,Jl==x?a:Jl==y?d:a+d-b);}template<Q7 reverse>Q4 Qa doSwap(G i,G j){
++Jn;G* p=Qe.a;G x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];G z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
G Jl=Z(Z(x,y),Z(z,t)),Xk=-1;if(Jl< -Qc::S/2){Xk=Qc::lift(x,y,z,t,Jl);
Jl=Z(Z(x,y),Z(z,t));if(Xk<0||Jl< -Qc::S/2)X;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(Qe.c+dc>B)X;
Y h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*Qy(-250000,Z(0,Jl))-coeff*dc+temp*jitter();
if(Xk>=0)h-=Qc::toll[Xk]*Q2;if(Jb&&h>Jt-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>Jt)offer(h,i-1,i,j-1,j,Jl==x?i-1:Jl==y?i:Jl==z?j-1:j);}
template<G side>Q4 G flank(Arm& f,Q9 G *J7,G tau){
Q9 G x=side>0?Qk:n-Qk,Ju=n-x;G *p=Qe.a;G room[N],block[N],stack[N],in[N];G troom=n,flat=n,mid=n;
J(G t=1;t<=Ju;++t){G i=x+t,j=side>0?i:n+1-i;G a=side>0?i:n-i,b=Qk;
G tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];G Xz=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=Xz-(oldW[p[a]]/2)>=tau;G J0=side>0?sl[j]:sr[j],Jh=side>0?sr[j]:sl[j];
room[t]=troom=Z(troom,Jh);f.floor[t]=flat=Z(flat,J0);G z=J0;J(G y:(side>0?V[p[j]].Jr:V[p[j]].suc)){
G s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=Z(z,s-1);Qj if(side<0)mid=Z(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=Z(mid,flat);}G top=0,take=Ju+1,Qh=Ju+1,Q5=0;G follow[N];J(G t=Ju;t>=1;--t){
f.Qh[t]=Qh;if(f.ok[t])Qh=t;follow[t]=take;if(in[t])take=t;}f.Qh[0]=Qh;J(G t=Ju-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;Q6(top&&block[stack[top-1]]>=t)--top;
G Qq=Z(t+Z(room[t],J7[t]),top?stack[top-1]-1:Ju);Q5+=Qq-t;if(f.ok[t]){
if(side>0)J(G u=t+1;u<=Qq;++u)Xs<Q0>(Qk,Qk+t,Qk+u);
Qj J(G u=t+1;u<=Qq;++u)Xs<Qd>(Qk-u,Qk-t,Qk);}Qj{
if(side>0)J(G u=follow[t];u<=Qq;u=follow[u])Xs<Q0>(Qk,Qk+t,Qk+u);
Qj J(G u=follow[t];u<=Qq;u=follow[u])Xs<Qd>(Qk-u,Qk-t,Qk);}}X Q5;}
Q4 Qa filtered(Q9 G* J7){G tau=G(-Q2*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll Qt=Jn;G Q5=flank<1>(armF,J7,tau); Q5+=flank<-1>(armR,J7,tau);G Ji=n-Qk;
J(G t=1;t<=Qk;++t){Ji=Z(Ji,armR.mid[t]);Q6(Ji&&armF.floor[Ji]<t)--Ji;if(!Ji)Qi;
G Qq=Z(J7[t],Ji);Q5+=Qq;if(armR.ok[t]){J(G u=1;u<=Qq;++u)Xs<Q0>(Qk-t,Qk,Qk+u);}
Qj J(G u=armF.Qh[0];u<=Qq;u=armF.Qh[u])Xs<Q0>(Qk-t,Qk,Qk+u);}
X7=(X7*15+Q5)/16;arcPairs+=Jn-Qt;arcWould+=Q5;}Qa scan(){Jt=J3=-1e100;
Q9 G* J7=spanCap[Xd(1000)<full?10:Xd(10)];Q9 G x=Qk;G* p=Qe.a;if(Xd(100)<swapprob){
J(G i=Qy(1,x);i<=Z(x+1,n);++i){G l=le(p[i]),r=ri(p[i]);J(G j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)Q1;doSwap<Qd>(j,i);}if(j>i+1){if(le(p[j])>i)Q1;doSwap<Q0>(i,j);}}}}
if(arcMode==2||(arcMode&&X7>=arcGate&&Xd(100)>=arcExact)){filtered(J7);X;}ll from=Jn;G Ji=n;
J(G b=x+1;b<n;++b){Ji=Z(Ji,sr[b]);if(!Ji)Qi;G Qq=Z(b+Z(Ji,J7[b-x]),n);
if(le(p[b+1])>x+1)Q1;Xs<Q0>(x,b,b+1);J(G d=b+2;d<=Qq;++d){if(sl[d]<b-x)Qi;Q7 bad=Q0;
J(G j:V[p[d]].Jr)if(ix[j]>x&&ix[j]<=b){bad=Qd;Qi;}if(bad)Qi;Xs<Q0>(x,b,d);}}Ji=n;
J(G b=x-1;b>0;--b){Ji=Z(Ji,sl[b+1]);if(!Ji)Qi;G beg=Qy(b-Z(Ji,J7[x-b]),0);if(ri(p[b])<x)Q1;
Xs<Qd>(b-1,b,x);J(G a=b-2;a>=beg;--a){if(sr[a+1]<x-b)Qi;Q7 bad=Q0;
J(G j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=Qd;Qi;}if(bad)Qi;Xs<Qd>(a,b,x);}}Ji=n;
J(G a=x-1;a>=0;--a){Ji=Z(Ji,sr[a+1]);J(G j:V[p[a+1]].suc)if(ix[j]>x)Ji=Z(Ji,ix[j]-x-1);if(!Ji)Qi;
G Qq=Z(n,x+Z(Ji,J7[x-a]));J(G d=x+1;d<=Qq;++d){if(sl[d]<x-a)Qi;Xs<Q0>(a,x,d);}}
X7=(15*X7+G(Jn-from))/16;}};G widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;G rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<G D>Q7 cross(Repair& f,Q9 Move* Js=nullptr){Q9 G x=D>0?f.Qk:n-f.Qk;G *p=Qe.a;
Ql Qo=[](G i){X D>0?i:n+1-i;};Ql node=[&](G i){X p[Qo(i)];};
Ql J2=[&](G i,G j){X D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
Ql rm=[](G i){X D>0?sr[i]:sl[n+1-i];};Ql lm=[](G i){X D>0?sl[i]:sr[n+1-i];};
Qp Chord {G a,c,v,w;Y Z1;};Chord list[10];G Q5=0;Ql top=[&](G a,G c){if(!rm(a+1))X;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)X;G v=J2(a,c),w=J2(c,a);if(Js){G Jl=Z(v,w);
if(Jl>= -Qc::S/2||Qc::code(Jl)!=Qc::now||!Qc::balance[0])X;
Jl==v?v+=Qc::now*Qc::S:w+=Qc::now*Qc::S;if(Z(v,w)< -Qc::S/2)X;
list[Q5++]={a,c,v,w,0.};X;}if(Z(v,w)< -Qc::S/2)X;
Y Z1=v+w-J2(a,a)-J2(c,c)-f.beta*Z(0,Z(v,w))*.83+f.temp*jitter();
if(Q5==topChord&&Z1<=list[Q5-1].Z1)X;G idx=Q5<topChord?Q5++:Q5-1;
Q6(idx&&list[idx-1].Z1<Z1){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,Z1};};if(Js){++ropen;
G h[]={Js->a,Js->a+Js->d-Js->b,Js->d};J(G j=0;j<3;++j)J(G k=j+1;k<3;++k){
G a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}Qj if(x<n){
J(G c=x+2;c<n;++c)top(x,c);J(G a=0;a<x-1;++a)top(a,x);}G ml[N],mr[N];Q7 won=Q0;J(G u=0;u<Q5;++u){
++chordReps;Ql [a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;J(G d=c+1;d<=Z(n,c+widthChord);++d){
if(lm(d)<len)Qi;Q7 bad=Q0;if(d>c+1)J(G y:(D>0?V[node(d)].Jr:V[node(d)].suc)){
G t=Qo(ix[y]);if(t>a&&t<=c){bad=Qd;Qi;}}if(bad)Qi;hi=d;}if(hi==c)Q1;ml[c]=mr[c]=n;
J(G i=c-1;i>a;--i){ml[i]=Z(ml[i+1],lm(i+1));mr[i]=Z(mr[i+1],rm(i+1));}G lim=n;
G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
J(G b=a+1;b<=Z(c-1,a+widthChord);++b){lim=Z(lim,rm(b));if(!lim)Qi;
J(G y:(D>0?V[node(b)].suc:V[node(b)].Jr)){G t=Qo(ix[y]);if(t<=c)umax=Qy(umax,t);}if(umax>b)Q1;
G Qq=Z({hi,b+lim,b+len+mr[b]});J(G d=Qy(c+1,b+len-ml[b]);d<=Qq;++d){if(b==a+1&&d==c+1)Q1;
++chordPairs;rpairs+=Js!=nullptr;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(Qe.c+dc>B)Q1;G m=J2(b,d),t=J2(d,b);
G Jl=Z(Z(v,w),Z(m,t));if(Jl< -Qc::S/2)Q1;
Y z=v+w+m+t-J2(a,a)-J2(b,b)-J2(c,c)-J2(d,d)-f.coeff*dc-f.beta*Qy(-250000,Z(Jl,0))+f.temp*jitter();
if(Js){++rok;z-=Qc::toll[0]*Q2;}
if(f.Jb&&z>f.J3-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.J3){
f.Zc=f.Xi;f.X4=f.Qh;f.Jt=f.J3;f.J3=z;won=Qd;
if(D>0){f.Xi.a=a;f.Xi.b=b;f.Xi.c=c;f.Xi.d=d;}Qj{f.Xi.a=n-d;f.Xi.b=n-c;f.Xi.c=n-b;f.Xi.d=n-a;}
G where=Jl==v?a:Jl==w?a+d-b:Jl==m?d:a+d-c;f.Qh=D>0?where:n-where;}}}}if(Js&&won)++rhits;X won;}
Q3 Learn {Y out[N],in[N],err=0;ll samples=0,refreshed=0;Qp Note{G x,y,w;Y Qg;};
Note notes[128];G Q5=0,every=2100,Ju=0;G prior[N][N],blend=1;Y rho=.039,Jo=.1,debt=.25,ridge=.03;
Qa init(){J(G i=0;i<=n;++i)X0(prior[i],W[i],Jc W[i]);}Qa sample(G k,Y Qg){
G x=Qe.a[k],y=Qe.a[k+1];notes[Q5++]={x,y,prior[x][y],Qg};}Qa finish(Q7 truncated){
Y Ze=notes[Q5-1].Qg;J(G i=Q5-1;i>=0;--i){Ql [x,y,w,Qg]=notes[i];if(i+1<Q5||!truncated){
Y gap=(Ze-Qg)*J2;Y estimate=(-w+out[x]+in[y]);if(estimate>Jo*Q2){
Y e=X5(gap-estimate,-Q2,Q2);++samples;err+=abs(e);
out[x]=X5((1.-rho*ridge)*out[x]+rho*e,-debt*Q2,debt*Q2);
in[y]=X5((1.-rho*ridge)*in[y]+rho*e,-debt*Q2,debt*Q2);}}Ze=Qy(Ze,Qg);}Q5=0;}
Qa sync(){if(steps-Ju<every)X;++refreshed;Ju=steps;
G x[N],y[N];J(G i=0;i<=n;++i)x[i]=G(out[i]),y[i]=G(in[i]);
J(G i=0;i<=n;++i)J(G j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
G* p=Qe.a;J(G i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}Q3 Flux {
Qv G CAP=4096,ITEM=CAP*4,HASH=8192;Jz U=uint64_t;Qp Mask{U a[8]{};
Qa set(G i){a[i>>6]|=U(1)<<(i&63);}Qa del(G i){a[i>>6]&=~(U(1)<<(i&63));}
Q7 has(G i)Q9{X (a[i>>6]>>(i&63))&1;}Q7 Xu(Q9 Mask& b)Q9{
U v=0;J(G j=0;j<8;++j)v|=a[j]&b.a[j];X v!=0;}};Qp Xe{Mask J4,Xc;U Jr[16],Jm;G d,Xz,alt;
Q7 anchor;};Qp Label{ll dc;Y X3;float X1;G Jk,group,k,Qh;};Xe GA[CAP],GB[CAP];
Label pool[ITEM],Jv[CAP];G links[N][CAP],Qo[HASH],Z0,groups;Mask Z3[N],Je[N],due[N],cand[N];
G succ[N][N],cnt[N];U token[N],op[N],table[64][256];
Y w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q7 rev;
G rounds=7,sequence=0;Y Z2=0,freedom=89;Y used=0.,late=.862;
G beam=640,radius=120,J7=12,preserve=1;Q4 G rk(G x){X rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;Y tangent,gain;Plan Xl;
G atB[N],rankB[N],preB[N],sucB[N];Q7 weighted=Q0;Y share=.285,Z9=0.,bval[N];Qa X4(){Z9=0.;
J(G t=1;t<=n;++t){G x=Xl.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;J(G i=0;i<=n;++i){Y v=Qy(mean,w[i][sucB[i]]);bval[i]=v;Z9+=share*(v-arc[i]);}}
Q4 Y credit(G k,Q9 Mask& r){G x=sucB[k];Y a=k==n||r.has(k+1)?arc[k]:mean;
Y b=!x||r.has(x)?bval[k]:mean;X a+share*(b-a);}Q4 G diffB(Q9 Xe& z,G t,G k){
X z.alt+z.J4.has(atB[t])-(rankB[k]<=t);}Qa prepare(){G* p=Qe.a;
Xe& Xm=GA[0];Xm={};Xm.anchor=Qd;Xm.Xz=0;Jv[0]={0,0.,0.f,0,0,0,-1};groups=1;
Y q=.000002*Qy(Qe.g,1);coef=Qy(Qe.g,1)*invB;mean=0.;U x=1399123439;J(G i=0;i<=n;++i){
Je[i]={};due[i]={};Z3[i]={};cand[i]={};cnt[i]=0;G u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;J(G j=0;j<=n;++j){
G v=p[rk(j)];G r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*J2*r)-q*r;
if(w[i][j]>=Q2*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*Q2;X4();J(G i=1;i<=n;++i){G u=p[rk(i)];Q9 Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);Je[Qy(rev?n+1-h.r:h.l,i-radius)].set(i);Q9 Ql& pred=rev?h.suc:h.Jr;
if(pred.empty())Xm.Xc.set(i);J(G v:pred){
G j=rk(ix[v]);if(!Z3[i].has(j)){Z3[i].set(j);succ[j][cnt[j]++]=i;}}Xm.J4.set(i);Xm.Jm^=token[i];}
Jv[0].X3=Z9-credit(0,Xm.J4);J(G t=2;t<=n;++t)J(G q=0;q<8;++q)Je[t].a[q]|=Je[t-1].a[q];
U Za=0;J(G j=1;j<=n;++j){if(!(j&31))Xm.Jr[j/32]=Za;Za+=op[j];}
J(G j=0;j<=n/8;++j)J(G k=1;k<256;++k){G i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}Q4 U Qt(Q9 Xe& g,G k){G i=k>>5,b=i*4;X6 r=X6(g.J4.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
X g.Jr[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Q3 Fare {
Y share=.41,Ji=1.25;float Ze[N][N];Qa init(){J(G i=1;i<=n;++i){
G x=Qe.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll J9=0;J(G t=n;t>=i;--t){if(t<r&&!Z3[t+1].has(i)){
J9+=ll(G(op[i]))*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);J9=Qy(J9,0LL);}Qj J9=0;
Ze[t][i]=float(share*Z(Ji*Q2,coef*J9));}}}Q4 Y subtotal(Q9 Xe& g,G t,G Xq){
if(Xq>t)X 0.;Y q=0.;J(G i=Xq>>6;i<=(t>>6);++i){
U Jg=g.J4.a[i];if(i==t>>6)Jg&=~U(0)>>(63-(t&63));
Q6(Jg){q+=Ze[t][64*i+__builtin_ctzll(Jg)];Jg&=Jg-1;}}X q;}}Q4 float trim(){
if(Z0<=beam)X -1e30f;
nth_element(pool,pool+beam,pool+Z0,[](Q9 Label& a,Q9 Label& b){X a.X1>b.X1;});Z0=beam;
X pool[beam].X1;}Q7 optimize(Y Qq){Y old=Qu;prepare();Fare::init();Xe* Jb=GA,*Qh=GB;
J(G t=1;t<=n;++t){if(X2()>=Qq)X Q0;Z0=0;float worst=-1e30f;J(G g=0;g<groups;++g){
if(!(g&255)&&X2()>=Qq)X Q0;Xe& z=Jb[g];++scans;G f=0,Qw=0;J(G i=0;i<8;++i){
U Jg=z.J4.a[i];if(!f&&Jg)f=i*64+__builtin_ctzll(Jg);U d=Jg&due[t].a[i];if(d){
if(Qw||(d&(d-1))){Qw=-1;Qi;}Qw=i*64+__builtin_ctzll(d);}}if(Qw<0)Q1;
if(t-f>radius){if(Qw&&Qw!=f)Q1;Qw=f;}Y fare=Fare::subtotal(z,t,f);
G d=z.d+z.J4.has(t);Ql add=[&](G k){++trials;G nd=d-(k<=t),bd=diffB(z,t,k);if(Z(nd,bd)>J7)X;
U a=Qt(z,k);ll diff=ll(G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32);Y X3=-1e100;G sel=-1;
J(G h=z.Xz;h>=0;h=Jv[h].Qh){++joined;Y r=Jv[h].X3+w[Jv[h].k][k];if(r>X3)X3=r,sel=h;}
X3-=coef*diff;if(z.J4.has(k-1))X3+=(1.-share)*(mean-arc[k-1]);
G b=preB[k];if(z.J4.has(b))X3+=share*(mean-bval[b]);if(t==n)X3+=w[k][0]-credit(k,z.J4);
Y env=weighted?nd+share*(bd-nd):Y(Z(nd,bd));
float Z6=X3+fare-(k<=t?Fare::Ze[t][k]:0.f)+Q2*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))Z6=1e30f;if(Z6<worst)X;
pool[Z0++]={Jv[sel].dc+diff,X3,Z6,sel,g,k,nd};if(Z0==ITEM)worst=trim();};if(Qw){
if(z.Xc.has(Qw)&&Je[t].has(Qw))add(Qw);}Qj{J(G i=0;i<8;++i){
U Jg=z.Xc.a[i]&Je[t].a[i];if(!Jg)Q1;if(gate>-9.){U can=0;
J(G h=z.Xz;h>=0;h=Jv[h].Qh)can|=cand[Jv[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);Jg&=can;}
Q6(Jg){G k=i*64+__builtin_ctzll(Jg);Jg&=Jg-1;add(k);}}}}if(!Z0)X Q0;trim();survive+=Z0;
if(t==n)Qi;Xh(Qo,0,Jc Qo);groups=0;J(G h=0;h<Z0;++h){Ql u=pool[h];G k=u.k;
links[t][h]=(u.Jk<<9)+k;Q9 Xe& z=Jb[u.group];Mask r=z.J4;r.del(k);
U Jm=z.Jm^token[k];G idx=Jm&(HASH-1);Q6(Qo[idx]){Ql& old=Qh[Qo[idx]-1];
if(old.Jm==Jm&&!memcmp(&old.J4,&r,Jc r))Qi;idx=(idx+1)&(HASH-1);}if(!Qo[idx]){
Xe& y=Qh[groups];Qo[idx]=++groups;y=z;y.Jm=Jm;y.J4=r;y.alt=diffB(z,t,k);
y.d=u.Qh;y.Xz=-1;y.anchor=!y.d;y.Xc.del(k);J(G i=0;i<cnt[k];++i){
G v=succ[k][i];if(!r.Xu(Z3[v]))y.Xc.set(v);}J(G i=(k>>5)+1;i<=n/32;++i)y.Jr[i]-=op[k];}
Xe& y=Qh[Qo[idx]-1];u.Qh=y.Xz;y.Xz=h;u.X3-=credit(k,r);Jv[h]=u;}swap(Jb,Qh);}
++completed;tangent=-1e90;G at=-1;
J(G i=0;i<Z0;++i)if(pool[i].X3>tangent&&Qe.c+pool[i].dc<=B)tangent=pool[i].X3,at=i;if(at<0)X Q0;
Plan Jy=Qe;Jy.a[rk(n)]=Qe.a[rk(pool[at].k)];
J(G i=n-1,h=pool[at].Jk;i;--i){G z=links[i][h];Jy.a[rk(i)]=Qe.a[rk(z&511)];h=z>>9;}Jy.Xf();
if(Jy.Qg()>Qu+1e-14){++wins;J9=Jy;Qu=Jy.Qg();
gain+=100.*(exp(Qu)-exp(old))/(Q+100000*(n-1));}X Qd;}Q7 recorded=Q0;Qa capture(Y J8){
if(!recorded&&J8>=.25){Xl=J9;recorded=Qd;}}Qa final(Y Qq){Y J5=X2();
if(J5+.004>=Qq)X;Qe=J9;Jw();Z2=0.;if(!recorded)Xl=Qe;J(G i=1;i<=n;++i){G x=Qe.a[i];
Z2+=Z(i-le(x),120)+Z(ri(x)-i,120);}Z2*=.5/n;if(Z2>freedom)X;
Y stop=J5+(Qq-J5)*(Z2>53?.55:.92);Y factor=sqrt(480./n)*X5(sqrt((stop-J5)/.49),.25,1.1);
G Xg=X5(G(beam*factor),64,1800),miss=0;Y pace=0.;J(G i=0;i<rounds;++i){Y a=X2(),J0=stop-a;
if(J0<.004||miss>=3)Qi;rev=(i+sequence)&1;Qe=J9;Jw();weighted=i>=3;beam=Xg;if(i>=2){
beam=X5(G(Xg*(.72+uni()*.93)),64,2048);radius=43+Xd(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(J0<pace*74)Qi;
beam=Z(beam,G(Z(3000.,J0*.82/pace)));}Y mark=Qu;if(!optimize(stop))Qi;Y speed=(X2()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(Qu>mark+1e-14)miss=0;Qj ++miss;}used+=X2()-J5;}}Q3 Site{
Y Qg[N],avg;Y bonus(G t){X X5(.83*Qg[t],-.65*Q2,.65*Q2);}
Qa note(G t,Y Qh){Y y=Qy(0.,Qh)-Qy(0,-W[Qe.a[t]][Qe.a[t+1]]);
Y a=X5(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qg[t]+=.116*(a-avg-Qg[t]);}}Q3 Jf{
G mode=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
Qp Pending{Move Z4,other;G otherPivot,Xg,Q5;Y Xk,alt;Q7 valid;
Qa reverse(Qc::Book& book){book.undo(Xg);G a=Z4.a,b=Z4.b,c=Z4.c,d=Z4.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();J(G i:{a,b,c,d})oldW[Qe.a[i]]=W[Qe.a[i]][Qe.a[i+1]];
--Learn::Q5;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y goal=.47,tmax=.59,targetEnd=.024,cut=.32;
Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup {
Qv G K=4;G Xj[N],Jo[N],Jx,nxt[N],target[N][N],degree[N];G q,task[K][N],Qx[K];
Q7 Xx(G i){J(G k=0;k<degree[i];++k){G j=target[i][k];if(Jo[j]==Jx)Q1;
if(!Xj[j]){Xj[j]=i;X Qd;}}J(G k=0;k<degree[i];++k){G j=target[i][k];if(Jo[j]==Jx)Q1;
Jo[j]=Jx;if(Xx(Xj[j])){Xj[j]=i;X Qd;}}X Q0;}Q7 cover(Q7){J(G i=1;i<=n;++i){
Xj[i]=nxt[i]=degree[i]=0;J(G j=i+1;j<=n;++j){
G x=Qe.a[i],y=Qe.a[j];if(Xo[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
J(G i=n;i;--i){++Jx;Xx(i);}q=0;J(G i=1;i<=n;++i)if(Xj[i])nxt[Xj[i]]=i;Qj ++q;
if(q>K||q<2)X Q0;q=0;J(G i=1;i<=n;++i)if(!Xj[i]){Qx[q]=0;
J(G j=i;j;j=nxt[j])task[q][++Qx[q]]=Qe.a[j];++q;}X Qd;}}
Q3 Loom {Jz Byte=X6 char;Qv Y neg=-1e90;Qv G Ji=80000000;
G d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
G dep[4][4][N],J1[4][N],finish[4][N],beg[N],L[N],H[N];
G bot[N][N],top[N][N],Jx[N][N],rank0[N],J0[4][4][N],Jh[4][4][N];Qp Arena{G r=0,m=0,c=0;
unique_ptr<Y[]> buf;unique_ptr<G[]> addr;unique_ptr<Byte[]> Xn;Qa reserve(G a,G b,G t){
if(r<a)buf.Jw(),buf.Jw(new Y[r=a]);if(m<b)addr.Jw(),addr.Jw(new G[m=b]);
if(c<t)Xn.Jw(),Xn.Jw(new Byte[c=t]);}} arena;Y a[N][N],b[N][N],z[N][N],w[N][N],co;
G why,Jd,rows,used;Q4 Y fee(G i,G k,G y){
X co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}Qa setup(G rad){G id[]={0,1,2,3};
J(G i=0;i<Cup::q;++i)J(G j=0;j<i;++j)if(Cup::Qx[id[i]]>Cup::Qx[id[j]])swap(id[i],id[j]);
J(G i=0;i<4;++i){d[i]=i<Cup::q?Cup::Qx[id[i]]:0;J(G u=1;u<=d[i];++u){
G y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
J(G i=0;i<4;++i){J(G u=1;u<=d[i];++u){G y=x[i][u];lo[i][u]=Qy(V[y].l,lo[i][u-1]+1);
J(G j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];J(G p:V[y].Jr)dep[i][ch[p]][u]=Qy(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;J(G u=d[i];u;--u)hi[i][u-1]=Z(V[x[i][u]].r,hi[i][u])-1;}G m=0;J(G i=1;i<=n;++i){
G y=Qe.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;J(G j=1;j<4;++j){G k=0;J(G u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=Qy(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=Z(hi[j][u],rank0[x[j][u+rad+1]]-1);
Q6(k<d[0]&&dep[0][j][k+1]<=u)++k;J1[j][u]=dep[j][0][u];finish[j][u]=k;}}
J(G i=1;i<4;++i)J(G j=1;j<4;++j)if(i!=j){G a=0,b=0;J(G u=0;u<=d[i];++u){
Q6(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;Q6(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
J0[i][j][u]=a;Jh[i][j][u]=b;}}G l=0,h=0;J(G i=0;i<=m;++i){Q6(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
Q6(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qy(l,beg[Qy(0,i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}
Y g=Qy(1,Qe.g);co=g*invB;Ql Ja=[&](G u,G v){X E[u][v].g-.000002*g*E[u][v].e;};
J(G v=1;v<=n;++v){Y Xg=Ja(x[ch[v]][r[v]-1],v);J(G u=0;u<=n;++u)w[u][v]=Ja(u,v)-Xg;}
J(G u=0;u<=n;++u)J(G k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
Jz D2 [[gnu::vector_size(16)]]=Y;Jz I2 [[gnu::vector_size(16)]]=long long;
Q4 D2 load(Q9 Y *p){D2 v;X0(&v,p,16);X v;}
Q4 I2 readTag(Q9 ll *p){I2 v;X0(&v,p,16);X v;}
Q4 Qa store(Qa *p,Q9 Ql &v){X0(p,&v,16);}Q4 D2 mx(D2 x,D2 y){X x>y?x:y;}
Y solve(G rad,Plan& out,Y Qq){Jd=rows=used=why=0;if(!Cup::cover(Q0)||Cup::q>4){why=2;X neg;}
setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,Z(Ji,A*sz));
Y *buf=arena.buf.get();G *addr=arena.addr.get();Byte *Xn=arena.Xn.get();Xh(Jx,-1,Jc Jx);
G v[4]={},step[]={0,0,C,1};J(G &u=v[1];u<A;++u)
J(G v2=J0[1][2][u];v2<=Jh[1][2][u];++v2){v[2]=v2;
J(G v3=Qy(J0[1][3][u],J0[2][3][v2]),e=Z(Jh[1][3][u],Jh[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&X2()>=Qq){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;
J(G i=1;i<4;++i){G j=v[i];l=Qy(l,Qy(J1[i][j],lo[i][j]-h));p=Z(p,Z(finish[i][j],hi[i][j]-h));}
if(l>p)Q1;if(Jd+p-l+1>Ji){why=3;X neg;}addr[u*B*C+id]=Jd-l;Byte *path=Xn+Jd;
Jd+=p-l+1;ll tag[N];Xh(tag+l,0,(p-l+1)*Jc(ll));Y *dst=buf+id*K;
G Ju[]={0,x[1][u],x[2][v2],x[3][v3]};J(G i=1;i<4;++i){Y *Z8=dst+i*sz;if(!v[i]){
fill(Z8+l,Z8+p+1,neg);if(!h)Z8[0]=0;Q1;}G j=v2-(i==2),k=v3-(i==3);
if(Jx[j][k]!=u-(i==1)){fill(Z8+l,Z8+p+1,neg);Q1;}G ll=Qy(l,bot[j][k]),rr=Z(p,top[j][k]);
if(ll>rr){fill(Z8+l,Z8+p+1,neg);Q1;}fill(Z8+l,Z8+ll,neg);fill(Z8+rr+1,Z8+p+1,neg);G y=Ju[i];Y f=0;
J(G c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[Ju[1]][y],d2=i==2?0:w[Ju[2]][y],d3=i==3?0:w[Ju[3]][y];
Y *src=dst-step[i]*K;G k0=ll;J(;k0<rr;k0+=2){G k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Z8+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}J(G k=k0;k<=rr;++k){
Y e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Y p0=Qy(e0,e1),p1=Qy(e2,e3);
G t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));Z8[k]=Qy(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];J(G k=l+1;k<=p;++k){
Y e0=dst[k-1],e1=dst[sz+k-1]+b[Ju[1]][k],e2=dst[2*sz+k-1]+b[Ju[2]][k],e3=dst[3*sz+k-1]+b[Ju[3]][k];
Y p0=Qy(e0,e1),p1=Qy(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=Qy(p0,p1);}++used;Jx[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}Y J9=neg;G h=-1;
J(G i=0;i<4;++i)if(buf[(i+1)*sz-1]>J9)J9=buf[(i+1)*sz-1],h=i;if(h<0){why=4;X neg;}
J(G i=0;i<4;++i)v[i]=d[i];out=Qe;J(G t=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
G Jk=(Xn[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=Jk;}out.Xf();
Y g=Qy(1,Qe.g),real=out.g-Qe.g-co*(out.c-Qe.c)-g*.000002*(out.e-Qe.e);X real;}}Q3 Loom {
G radius=8,passes,wins,all;Y spent,saved;Q7 small(){G stack[4],c=0;J(G i=1;i<=n;++i){
G x=J9.a[i],j=0;J(;j<c;++j){G z=stack[j];if(Xo[z][x]||V[z].r<=V[x].l)Qi;}if(j==c){if(c==4)X Q0;
stack[c++]=x;}}X Qd;}Qa run(Y Qq){Y J1=X2();if(J1+.01>=Qq||!small())X;Qe=J9;
if(!Cup::cover(Q0))X;G Jd=1;J(G i=0;i<Cup::q;++i)Jd*=Cup::Qx[i]+1;
G rad=Jd<(Qq-J1)*25.e6?n:Z(n,radius);G miss=0;J(G i=0;i<20&&miss<2&&X2()+.005<Qq;++i){Plan out;
Y gain=solve(rad,out,Qq-.003);if(why)Qi;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.Qg()>Qu+1.e-13){Y old=Qu;Qe=out;X8();++wins;miss=0;
saved+=100.*(exp(Qu)-exp(old))/(Q+100000.*(n-1));}Qj{if(rad==n)Qi;rad=Z(n,rad*2);++miss;}}
spent=X2()-J1;}}Qa chained(Y Qq){if(X2()>=Qq)X;Qe=J9;Jw();initW();Learn::init();
J(G i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
Y J1=X2(),blockT=heat*Q2;J(G i=0;i<=n;++i)oldW[Qe.a[i]]=W[Qe.a[i]][Qe.a[i+1]];
G accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,Jx=0;Y now=J1;Q6(Qd){
if((chains&15)==0||Jn-Jx>=250000){now=X2();Jx=Jn;}if(now>=Qq)X;
Y J8=(now-J1)/(Qq-J1);Flux::capture(J8);if(Flux::rounds&&J8>=Flux::late){
Plan current=Qe;Y old=Qu;Loom::run(Qq);Flux::final(Qq);Qe=Qu>old+1e-12?J9:current;Jw();
J(G i=0;i<=n;++i)oldW[Qe.a[i]]=W[Qe.a[i]][Qe.a[i+1]];Flux::rounds=0;now=X2();if(now>=Qq)X;
J8=(now-J1)/(Qq-J1);}Repair r{};r.Qk=Xd(n+1);G tour=(ctrl&2)?Xd(tourMax):3;
J(G j=0;j<tour;++j){G d=Xd(n+1);Ql w=[](G k){X W[Qe.a[k]][Qe.a[k+1]];};if(w(d)<w(r.Qk))r.Qk=d;
}++chains;G lo=n,hi=0;G Xb=(ctrl&2)?dmin+Xd(dband):4+Xd(14);Move trail[64];
Qc::Book book;copy_n(Qc::quota,2,Qc::balance);Ql forbid=[&](G e){
G x=Qe.a[e],y=Qe.a[e+1];G* p=&W[x][y];book.mark(*p,-Qc::S*(1+Qc::now));};
Y T=(ctrl&1)?blockT:Q2*(heat*(1.-J8)+.006*J8);Plan keep,origin=Qe;
Y orig=Qe.Qg(),record=Qu;Y kbest=-1e100;G J6=0;Jf::Pending Qn{};
Pend::Hold wait{},saved{};Q7 switched=Q0,armed=Q0,had=Q0,waiting=Q0,contains=Q0;
Q7 visited=Q0,pickedBackup=Q0;J(G k=0;k<Xb;++k){r.beta=(k+1==Xb)?0.:wide+uni()*(wPeak-wide);
r.temp=Q2*gumb*(1.-roll*J8)*uni();r.coeff=Qe.g*invB;Qc::now=k;r.prepare(wait,k+2<Xb,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&Qc::balance[0]&&Xd(100)<rescueProb){Ql p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}Qj if(rng()&1)cross<1>(r,p);Qj cross<-1>(r,p);}
if(Xd(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.Qk,r.J3);
if(Qn.valid){Jz Q3 Jf;++offered;Y continuation=Qn.Xk+Qy(0.,r.J3);
Q7 back=continuation+margin*Q2<Qn.alt+Site::bonus(Qn.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&J8>.42;if(back){
++rewound;Qn.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=Qd;
r.Xi=Qn.other;r.Qh=Qn.otherPivot;r.J3=Qn.alt;r.Jt=-1.e100;++Qn.Q5;}
Qn.valid=Q0;}if(r.J3< -1e10)Qi;Y Qt=Qe.Qg();G oldSize=book.used;Qc::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.Xi;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=Z(lo,q.a);hi=Qy(hi,q.d);q.apply();++steps;
Ql update=[&](G i){G& w=W[Qe.a[i]][Qe.a[i+1]];book.post(w);oldW[Qe.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);X8();r.Qk=r.Qh;
if((Pend::mode&1)&&k+1<Xb)armed=wait.apply(q,r.Qk);Y X3=Qe.Qg();Learn::sample(r.Qk,X3);
if(X3>kbest){keep=Qe;kbest=X3;J6=k+1;pickedBackup=visited;contains=switched;if(visited)++Jf::won;}
if(Jf::mode&&Qn.Q5<Jf::maxBack&&r.J3-r.Jt<Jf::spread*Q2&&k+1<Xb){
Y Xk=(X3-Qt)*J2;if(Xk<r.Jt-Jf::trigger*Q2){
Qn.Z4=q;Qn.other=r.Zc;Qn.Xg=oldSize;Qn.Xk=Xk;Qn.otherPivot=r.X4;
Qn.alt=r.Jt-Jf::faith*r.temp*3.;Qn.valid=Qd;}}
if((steps&63)==0||Jn-Jx>=250000){now=X2();Jx=Jn;if(now>=Qq)Qi;}if(ctrl&4){
Y residual=(X3-orig)*J2-Z(0,W[Qe.a[r.Qk]][Qe.a[r.Qk+1]]);
if((Pend::mode&4)&&k+1<Xb)residual+=wait.rebate();if(residual<-(cut*Q2+branchTax*T)&&!Qn.valid)Qi;}}
book.undo();if(Learn::Q5)Learn::finish(Learn::Q5>=Xb);++attempt;
if(J6&&kbest>orig+T/J2*logt[rng()&65535]){Qe=keep;if(kbest!=orig){++accepted;turn+=J6;}Qj ++same;
if(Qu>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Jf::descended;}}Qj{++stuck;
Qe=origin;}if((ctrl&1)&&attempt>=cperiod){Y target=goal*pow(1.-J8,coolPow)+targetEnd;
blockT=X5(blockT*exp(speed*(target-Y(accepted)/attempt)),.004*Q2,tmax*Q2);accepted=attempt=0;}
if((ctrl&8)&&Qe.Qg()<Qu-24.*T/J2){Qe=J9;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)Jw();
Qj rebuild(lo+1,hi);J(G i=lo;i<=hi;++i)oldW[Qe.a[i]]=W[Qe.a[i]][Qe.a[i+1]];}Learn::sync();}}Q3 Fray {
Jz Q3 Flux;G task[N],bound[N],slack[N],Xq[N][N],ht[CAP*8];ll must[N],passes,Jd,arcs,trims;
Mask by[N];Qp Pick{ll Qg;U Jm;G Xl,k;} Qs[CAP*2];G cutoff(G t,Q9 Mask& J4){G d=t-1;
J(;;){G b=Xq[t][d],unselected=0;J(G i=0;i<8;++i)unselected+=__builtin_popcountll(J4.a[i]&by[b].a[i]);
G Q5=t-1-(b-slack[b])+unselected;if(Q5==slack[b])X b;if(Q5<0||Q5>=d)X 0;d=Q5;}}
Q7 solve(Y Qq,G Ji,Q7 Jq,ll Xy){++passes;Xe* Jb=GA,*Qh=GB;
Xe& Xm=Jb[0];Xm={};G X1[N],l[N],o[N],p[N],freq[N]={};J(G i=1;i<=n;++i){task[i]=i;
o[i]=Jq?V[i].p:V[i].o;p[i]=Jq?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](G x,G y){
G z=o[x]*p[y]-o[y]*p[x];X z?z<0:x<y;});J(G i=0;i<=n;++i){cnt[i]=0;Z3[i]={};Je[i]={};by[i]={};}
U Za=0,seed0=479811351;ll low=Cbase;op[0]=0;J(G i=1;i<=n;++i){G x=task[i];X1[x]=i;
bound[i]=Jq?n+1-V[x].l:V[x].r;l[i]=Jq?n+1-V[x].r:V[x].l;
++freq[bound[i]];Je[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))Xm.Jr[i/32]=Za;
op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Za))*p[x];Za+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;Xm.J4.set(i);Xm.Jm^=token[i];}J(G i=1;i<=n;++i){G x=task[i];must[i]=0;
J(G j=1;j<i;++j){G y=task[j];if(bound[i]<=l[j]||(Jq?anc[x][y]:Xo[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Q9 Ql& Jk=Jq?V[x].suc:V[x].Jr;
if(Jk.empty())Xm.Xc.set(i);J(G y:Jk){
G j=X1[y];if(!Z3[i].has(j)){Z3[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
J(G j=0;j<8;++j){Je[i].a[j]|=Je[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>Xy)X Q0;
J(G t=n;t;--t)J(G d=0;d<=n;++d)Xq[t][d]=slack[t]<=d?t:Xq[t+1][d];
J(G j=0;j<=n/8;++j)J(G k=1;k<256;++k){G i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
G Q5=1,sz=8;Q6(sz<8*Ji)sz*=2;Jv[0].dc=low;J(G t=1;t<=n;++t){if(X2()>=Qq)X Q0;
G num=0;ll worst=Xy;Xh(ht,0,sz*Jc(G));Ql prune=[&](){++trims;
nth_element(Qs,Qs+Ji,Qs+num,[](Q9 Pick& a,Q9 Pick& b){
X a.Qg==b.Qg?a.Jm<b.Jm:a.Qg<b.Qg;});worst=Qs[Ji].Qg;num=Ji;Xh(ht,0,sz*Jc(G));
J(G j=0;j<num;++j){G u=Qs[j].Jm&(sz-1);Q6(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};J(G g=0;g<Q5;++g){
if(!(g&63)&&X2()>=Qq)X Q0;Ql& z=Jb[g];G b=cutoff(t,z.J4);++Jd;J(G i=0;i<8;++i){
U mask=z.Xc.a[i]&Je[t].a[i]&by[b].a[i];Q6(mask){G k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;
U a=Qt(z,k);ll extra=ll(G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32)-must[k];
ll v=Jv[g].dc+extra;if(v>worst)Q1;U Jm=z.Jm^token[k];G u=Jm&(sz-1);Q6(ht[u]){
Ql& old=Qs[ht[u]-1];if(old.Jm==Jm){Mask x=z.J4,y=Jb[old.Xl].J4;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,Jc x))Qi;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;Qs[num-1]={v,Jm,g,k};}
Qj if(v<Qs[ht[u]-1].Qg)Qs[ht[u]-1]={v,Jm,g,k};if(num==Ji*2)prune();}}}if(!num)X Q0;
if(num>Ji)prune();Q5=num;J(G j=0;j<num;++j){Ql u=Qs[j];G k=u.k;
links[t][j]=(u.Xl<<9)|k;Jv[j].dc=u.Qg;
Ql& y=Qh[j];y=Jb[u.Xl];y.Jm=u.Jm;y.J4.del(k);y.Xc.del(k);J(G d=0;d<cnt[k];++d){
G v=succ[k][d];if(!y.J4.Xu(Z3[v]))y.Xc.set(v);}J(G d=(k>>5)+1;d<=n/32;++d)y.Jr[d]-=op[k];}
swap(Jb,Qh);}Plan q=Qe;J(G i=n,h=0;i;--i){G z=links[i][h];q.a[Jq?n+1-i:i]=task[z&511];h=z>>9;}
q.Xf();if(q.c!=Jv[0].dc||q.c>Xy)X Q0;Q7 Jo[N]={};J(G i=1;i<=n;++i){
G x=q.a[i];if(!x||x>n||Jo[x]||V[x].l>i||V[x].r<i)X Q0;J(G y:V[x].Jr)if(!Jo[y])X Q0;
Jo[x]=Qd;}Qe=q;X8();X Qd;}Qa find(Y Qq){J(G Ji:{128,1024,4096})J(G r=0;r<2;++r){
if(Qr||X2()>=Qq)X;solve(Qq,Ji,r,Ji==128?Q8.c:B);}}}Q3 Peel {Jz Q3 Flux;
Q7 pilot(Q9 Qb<G>& p,G*Qt,G*Xa,Y Qq,Plan&res){Qv G Q=11;
G n0=p.Qx(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},Qo[N]={},need0[N][Q]={};U weight[Q],prod=1;{
Jz Q3 Cup;J(G i=1;i<=n0;i++){Xj[i]=nxt[i]=degree[i]=0;
J(G j=i+1;j<=n0;j++)if(Xo[Q8.a[p[i-1]]][Q8.a[p[j-1]]])target[i][degree[i]++]=j;}
J(G i=n0;i;--i)++Jx,Xx(i);J(G i=1;i<=n0;i++)if(Xj[i])nxt[Xj[i]]=i;
J(G i=1;i<=n0;i++)if(!Xj[i]){if(q==Q)X Q0;J(G j=i;j;j=nxt[j]){G y=Q8.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}G Xq[N]={},low[N],Zf[N];J(G k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])Xq[band[k]]=k;Qo[band[k]]=k;
G x=Q8.a[p[k]];low[x]=0;Zf[x]=n0-1;Q6(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
Q6(Zf[x]>=0&&!cand[Zf[x]].has(x))Zf[x]--;}if(q<2)X Q0;G m=band[n0-1],D=0,off[Q][Q];
J(G i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))X Q0;prod*=l[i]+1;
J(G j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
J(G k:p)J(G y=0;y<l[i];y++)if(anc[Q8.a[k]][a[i][y]])need0[Q8.a[k]][i]=y+1;}Q9 ll Zb=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)X Q0;G Xg[Q],span=0;
J(G i=0;i<q;i++)Xg[i]=span,span+=l[i]+1;Qb<ll>d((m+1)*D),f((m+1)*D),Ja(m*span*q),mu(Ja.Qx());
ll tilt[N]={};Ql Jj=[&](G b,G i,G s,G j){X ((b*span+Xg[i]+s)*q+j);};
Ql step=[&](G k,G i,G s,G j,G t){G y=a[i][s];Ql&x=V[y];
Q7 fail=need0[y][j]>t||Qy({s+t,low[y],Xq[band[k]]})>Z({s+t+n0-l[i]-l[j],Zf[y],k});
X 4000000000LL*fail+ll(o[i][s]+Qt[k]+(q-1)*o[j][t])*x.p+ll(Xa[k])*x.o;};J(G b=0;b<m;b++){
G v=Qo[b];G gp=Xa[v]-Xa[v+1],go=Qt[v+1]-Qt[v];J(G i=0;i<q;i++){ll x=0;J(G z=1;z<=l[i];z++){
Ql& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;J(G j=0;j<q;j++)if(i!=j)Ja[Jj(b,i,z,j)]=-x;}}}G rounds=m?20:0;
J(G it=0;it<=rounds;it++){fill(d.J5(),d.Qq(),Zb);fill(f.J5(),f.Qq(),Zb);fill(mu.J5(),mu.Qq(),Zb);
J(G i=1;i<q;i++)J(G j=0;j<i;j++){G w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
J(G b=m;b>=0;b--)J(G s=l[i];s>=0;s--)J(G t=l[j];t>=0;t--){G r=h+D*b+s*w+t,k=Qo[b];ll&v=d[r];
if(b<m)v=d[r+D]+Ja[Jj(b,i,s,j)]+Ja[Jj(b,j,t,i)];if(s<l[i])v=Z(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=Z(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)J(G b=0;b<m;b++)J(G s=0;s<=l[i];s++)J(G t=0;t<=l[j];t++){
G r=h+D*b+s*w+t,k=Qo[b],u=Jj(b,i,s,j),v=Jj(b,j,t,i);if(s<l[i])f[r+w]=Z(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=Z(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+Ja[u]+Ja[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);}if(X2()>=Qq)X Q0;}J(G b=m-1;b>=0;b--){G lim=Qo[b]+1;
Qb<ll> u(span),pref((q+1)*(lim+1),Zb),suf(pref);J(G i=0;i<q;i++)J(G s=0;s<=l[i];s++){
J(G j=0;j<q;j++)if(j!=i)u[Xg[i]+s]-=Ja[Jj(b,i,s,j)];}G W=lim+1;pref[0]=suf[q*W]=0;
J(G k=0;k<q;k++)J(G y=0;y<=lim;y++){G a=k*W+y,z=(q-k)*W+y;if(pref[a]!=Zb)J(G s=0;s<=Z(l[k],lim-y);s++)
pref[a+W+s]=Z(pref[a+W+s],pref[a]+u[Xg[k]+s]);if(suf[z]!=Zb)J(G s=0;s<=Z(l[q-1-k],lim-y);s++)
suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Xg[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)Q1;
J(G i=0;i<q;i++)J(G s=0;s<=l[i];s++){ll h=Zb;
J(G v=0;v+s<=lim;v++)if(pref[i*W+v]!=Zb&&suf[(i+1)*W+lim-s-v]!=Zb)
h=Z(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==Zb)Q1;ll avg=h+u[Xg[i]+s]-pref[q*W+lim];
J(G j=0;j<q;j++)if(i!=j)avg+=mu[Jj(b,i,s,j)];J(G j=0;j<q;j++)if(i!=j){
G k=Jj(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);Ja[k]+=z;if(abs(Ja[k])>(1LL<<45))X Q0;}}}}
Qb<ll>().swap(f);Qb<ll>().swap(d);Qb<ll>cal((n0+1)*D);J(G i=1;i<q;i++)J(G j=0;j<i;j++){
G w=l[j]+1,h=off[i][j];J(G k=n0-1;k>=0;k--){G b=band[k],hole=Qo[b]==k&&b<m;
J(G s=l[i];s>=0;s--)J(G t=l[j];t>=0;t--){G r=h+D*k+s*w+t;Ql get=[&](G x,G y){
X cal[D*(k+1)+h+x*w+y]+(hole?Ja[Jj(b,i,x,j)]+Ja[Jj(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=Z(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=Z(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(X2()>=Qq)X Q0;}Qp Item{ll Xk;U Z1;G Ju,Xl;};Qb<Item> Z8={{0,0,0,-1}};
G ht=Z(n0+2,19);Qb<G>index(1<<ht);Qb<pair<ll,G>> heap={{0,0}};G num=0;Q6(!heap.empty()){
pop_heap(heap.J5(),heap.Qq());Ql [f,g]=heap.back();heap.pop_back();if(Z8[g].Ju<0)Q1;
Z8[g].Ju=~Z8[g].Ju;if(!(++num&255)&&X2()>=Qq)X Q0;Item Qe=Z8[g];G x[Q],k=0,mass=0;
J(G i=0;i<q;i++)x[i]=Qe.Z1/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=Q8;
Q6(k)res.a[p[--k]]=~Z8[g].Ju,g=Z8[g].Xl;X Qd;}J(G i=0;i<q;i++)if(x[i]<l[i]){
G y=a[i][x[i]];if(!cand[k].has(y))Q1;Q7 ok=Qd;J(G j=0;j<q;j++)if(x[j]<need0[y][j])ok=Q0;
if(!ok)Q1;U Z1=Qe.Z1+weight[i];G h=(Z1*0xd15503cb18acdeb7ULL)>>(64-ht);
Q6(index[h]&&Z8[index[h]].Z1!=Z1)h=(h+1)&((1<<ht)-1);
ll fee=Qe.Xk+ll(mass+Qt[k])*V[y].p+ll(Xa[k])*V[y].o;if(!index[h]){if(Z8.Qx()>=200000){X Q0;}
index[h]=Z8.Qx();Z8.Qf({1LL<<60,Z1,0,0});}G id=index[h];Ql&u=Z8[id];if(u.Ju<0||u.Xk<=fee)Q1;
u={fee,Z1,y,g};G z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
J(G z=1;z<q;z++)J(G j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.Qx()>=450000)X Q0;heap.emplace_back(-key0,id);push_heap(heap.J5(),heap.Qq());}}X Q0;}
ll Jd,arcs;G parts,done;Q7 leaf(Q9 Qb<G>& p,Y Qq){G m=p.Qx();if(m<=1)X Qd;
G X1[N],Qt[N],Xa[N],lo[N],hi[N];Mask all;J(G i=1;i<=n;++i)X1[Q8.a[i]]=i;
J(G i:p)all.set(Q8.a[i]);U Jm=0,Xv=37499816439ULL;J(G j=0;j<m;++j){
G x=Q8.a[p[j]],l=V[x].l,r=V[x].r;Z3[x]={};
J(G y:V[x].Jr)if(all.has(y))Z3[x].set(y);Qj l=Qy(l,X1[y]+1);
J(G y:V[x].suc)if(!all.has(y))r=Z(r,X1[y]-1);
lo[x]=l;hi[x]=r;J(G t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
Xv^=Xv<<13;Xv^=Xv>>7;Xv^=Xv<<17;token[x]=Xv;Jm^=Xv;}G o=0,w=0;
J(G i=1;i<=n;++i)if(!all.has(Q8.a[i]))w+=V[Q8.a[i]].p;J(G i=1,t=0;i<=n;++i){G x=Q8.a[i];
if(all.has(x)){Qt[t]=o;Xa[t++]=w;}Qj o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,Qt,Xa,Qq,q))goto publish;{
Mask dom[N]={};J(G z:p){G y=Q8.a[z];J(G h:p){G x=Q8.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])Q1;Q7 ok=Qd;
J(G a:V[y].suc)if(all.has(a)&&!Xo[x][a]&&lo[a]<=hi[x]){ok=Q0;Qi;}if(!ok)Q1;
G a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)Q1;
J(G t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=all.has(t)?lo[t]:X1[t],top=all.has(t)?hi[t]:X1[t];
if(top>Qy(lo[x],lo[y])&&bottom<hi[x])
d+=Z(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(X2()>=Qq)X Q0;}
Qp X9{Mask J4;U h;G Xz;ll X3;};Qb<X9> a,b;Qb<X6> Xn;
static G tab[1<<17];G J1[N];a.assign(1,X9{all,Jm,0,0});Xn.clear();J(G t=0;t<m;++t){
J1[t]=Xn.Qx();if(J1[t]>12000000)X Q0;Xh(tab,0,Jc tab);b.clear();
J(G j=0;j<(G)a.Qx();++j){if(!(++Jd&63)&&X2()>=Qq)X Q0;Ql& u=a[j];Mask Xc;
J(G z=0;z<8;++z){U f=u.J4.a[z]&cand[t].a[z];Q6(f){G y=z*64+__builtin_ctzll(f);f&=f-1;
if(!u.J4.Xu(Z3[y]))Xc.set(y);}}J(G z=0;z<8;++z){U f=Xc.a[z];Q6(f){
G y=z*64+__builtin_ctzll(f);f&=f-1;if(Xc.Xu(dom[y]))Q1;++arcs;
ll Qg=u.X3+ll(u.Xz+Qt[t])*V[y].p+ll(Xa[t])*V[y].o;Mask J4=u.J4;J4.del(y);U h=u.h^token[y];
G id=h&131071;Q6(tab[id]){Ql& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.J4,&J4,Jc J4))Qi;
id=(id+1)&131071;}if(!tab[id]){if(b.Qx()==65536)X Q0;b.Qf({J4,h,u.Xz+V[y].o,1LL<<61});
tab[id]=b.Qx();Xn.Qf(0);}G k=tab[id]-1;if(Qg<b[k].X3)b[k].X3=Qg,Xn[J1[t]+k]=(j<<9)|y;}}}
if(b.empty())X Q0;a.swap(b);}q=Q8;
J(G i=m-1,k=0;i>=0;--i){X6 h=Xn[J1[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.Xf();G Jo[N]={};J(G i=1;i<=n;++i){G x=q.a[i];if(x<1||x>n||Jo[x]||V[x].l>i||V[x].r<i)X Q0;
J(G y:V[x].Jr)if(!Jo[y])X Q0;Jo[x]=1;}if(q.c<Q8.c){Qe=q;X8();}X Qd;}
Qa run(Y Qq){Qb<Qb<G>> Z5(1);J(G i=1;i<=n;++i)Z5[0].Qf(i);
Q6(!Z5.empty()&&X2()<Qq){Ql p=Xi(Z5.back());Z5.pop_back();G m=p.Qx(),a=0,b=0,J9=0;
J(G i=0;i<m;++i){G lo=n,hi=0;J(G j=i;j<m;++j){Ql& v=V[Q8.a[p[j]]];lo=Z(lo,v.l);hi=Qy(hi,v.r);
if(i&&lo<=p[i-1])Qi;if(j+1<m&&hi>=p[j+1])Q1;G d=Z(j+1-i,m-j-1+i);if(d>J9)J9=d,a=i,b=j+1;}}if(J9){
Z5.emplace_back(p.J5()+a,p.J5()+b);p.erase(p.J5()+a,p.J5()+b);Z5.Qf(Xi(p));}Qj{
++parts;J(G j=0;j<m;++j)cand[j]={};done+=leaf(p,Qq);}}}}Q3 Trim {G dropped=0;Q7 extra(G x,G y){
X V[x].r<V[y].l||(Xo[x]&anc[y]).any();}Qa run(){J(G x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](G y){X extra(x,y);});erase_if(V[x].Jr,[&](G y){X extra(y,x);});}}}
Q3 Sweep {
Jz I=long long;
Q9 I BAD=1LL<<58,Zb=1LL<<61;
G id[N],all[N],num,m,Qo[N],at[N],way[N],pa[N];
I h[N],u[N],v[N],L[N],R[N],a[N][N];
bitset<N> Jr[N];
Q7 edge(G x,G y){X !Jr[x][y]&&!Jr[y][x];}
I det(G x,G y){X I(V[x].o)*V[y].p-I(V[y].o)*V[x].p;}
Qb<G> cycle(G x,G y){
Qb<G> J0,Jh;
J(;x;x=pa[x])J0.Qf(x);
J(;y;y=pa[y])Jh.Qf(y);
G t=0;
Q6(J0.Qx()&&Jh.Qx()&&J0.back()==Jh.back()){
t=J0.back();J0.pop_back();Jh.pop_back();
}
J0.Qf(t);
Q6(Jh.Qx()){J0.Qf(Jh.back());Jh.pop_back();}
Q6(J0.Qx()>4){
Q7 done=Q0;
J(G i=0;i<G(J0.Qx())&&!done;i++)J(G j=i+2;j<G(J0.Qx());j++){
if(!i&&j+1==G(J0.Qx()))Q1;
G r=J0[i],s=J0[j];if(!edge(r,s))Q1;
if(h[r]-h[s]==det(r,s))J0.erase(J0.J5()+i+1,J0.J5()+j);
Qj J0=Qb<G>(J0.J5()+i,J0.J5()+j+1);
done=Qd;Qi;
}
if(!done)Qi;
}
X J0;
}
Q7 field(G omit,Qb<G>& witness){
m=0;
J(G i=1;i<=num;i++)if(all[i]!=omit)h[id[++m]=all[i]]=Zb;
G q[N];
J(G i=1;i<=m;i++)if(h[id[i]]==Zb){
G b=0,t=0,Xm=id[i];q[t++]=Xm;h[Xm]=pa[Xm]=0;
Q6(b<t){
G x=q[b++];
J(G j=1;j<=m;j++){
G y=id[j];if(!edge(x,y))Q1;
I hj=h[x]-det(x,y);
if(h[y]==Zb)h[y]=hj,pa[y]=x,q[t++]=y;
Qj if(h[y]!=hj){
if(!omit)witness=cycle(x,y);
X Q0;
}
}
}
}
X Qd;
}
Qa prepare(){
num=0;I o=0,p=0;
J(G i=1;i<=n;i++){
G x=Q8.a[i];
if(V[x].l==V[x].r)p+=V[x].p;
}
J(G i=1;i<=n;i++){
G x=Q8.a[i];Jr[x]=anc[x];
J(G j=i-1;j>=1;j--){
G y=Q8.a[j];
if(Jr[x][y]||V[y].r<=V[x].l){Jr[x][y]=1;Jr[x]|=Jr[y];}
}
if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;Q1;}
all[++num]=x;Qo[num]=i;L[num]=o;R[num]=p;
}
}
Qa column(G j,G t,G z){
Q7 Xa=j>=t;
G k=j+G(Xa);
I l=L[k]+(Xa?V[z].o:0),r=R[k]+(Xa?0:V[z].p);
J(G i=1;i<=m;i++){
G x=id[i];
a[i][j]=(Qo[k]<V[x].l||V[x].r<Qo[k]||(Xa?Jr[z][x]:Jr[x][z]))?
BAD:(m-j)*h[x]+l*V[x].p+r*V[x].o;
}
}
Qa Xx(G i){
I d[N];fill_n(d,m+1,Zb);Q7 Jo[N]={};
at[0]=i;G j=0;
do{
G x=at[j],Qh=0;I Qm=Zb;Jo[j]=Qd;
J(G y=1;y<=m;y++)if(!Jo[y]){
I X3=a[x][y]-u[x]-v[y];
if(X3<d[y])d[y]=X3,way[y]=j;
if(d[y]<Qm||(d[y]==Qm&&!at[y]))Qm=d[y],Qh=y;
}
u[i]+=Qm;
J(G y=1;y<=m;y++){
if(Jo[y])u[at[y]]+=Qm,v[y]-=Qm;
Qj d[y]-=Qm;
}
j=Qh;
}Q6(at[j]);
do{G x=way[j];at[j]=at[x];j=x;}Q6(j);
}
Q7 emit(G z,G t,Y Qq){
Plan Jy=Q8;
G Jj[N]={},ix0[N]={},index[N]={};
if(z)Jy.a[Qo[t]]=z;
J(G j=1;j<=m;j++){
if(a[at[j]][j]==BAD)X Q0;
G x=id[at[j]];
Jy.a[Qo[j+(j>=t)]]=x;ix0[x]=j;index[x]=at[j];
}
J(G i=1;i<=n;i++)Jj[Jy.a[i]]=i;
G cnt=0;
J(;;){
Q7 J6=Q0;
J(G i=1;i<=m;i++){
G x=id[i];
J(G y:V[x].suc)if(Jj[x]>Jj[y]){
G k=index[y],b=ix0[y],c=ix0[x];
if(!k||a[i][b]+a[k][c]!=a[i][c]+a[k][b])X Q0;
swap(Jy.a[Jj[x]],Jy.a[Jj[y]]);swap(Jj[x],Jj[y]);swap(at[b],at[c]);swap(ix0[x],ix0[y]);J6=Qd;
}
}
if(!J6)Qi;
if(!(++cnt&7)&&X2()>=Qq)X Q0;
}
J(G i=1;i<=n;i++){
G x=Jy.a[i];
if(Jj[x]!=i||i<V[x].l||i>V[x].r)X Q0;
J(G y:V[x].Jr)if(Jj[y]>=i)X Q0;
}
Jy.Xf();Qe=Jy;X8();X Qd;
}
Q3 RankCut {
G Z8[N],nodes,dive,ways,leaves;
I zero,goal,Xq;
Q7 Jp;
Y Qq;
Q7 check(Q9 Plan& p){
Q7 Jo[N]={};
J(G j=1;j<=n;j++){
G x=p.a[j];if(x<1||x>n||Jo[x]||j<V[x].l||j>V[x].r)X Q0;
J(G y:V[x].Jr)if(!Jo[y])X Q0;
Jo[x]=Qd;
}
X Qd;
}
Qp X9 {
G l[N],r[N],col[N],Jj[N];
I U[N],V0[N];
Q7 advance(G i){
I d[N];fill_n(d,m+1,Zb);Q7 Jo[N]={};
G j=0;col[0]=i;
do{
G x=col[j],Qh=0;I Qm=Zb;Jo[j]=Qd;
J(G y=1;y<=m;y++)if(!Jo[y]){
if(l[x]<=y&&y<=r[x]){
I X3=a[x][y]-U[x]-V0[y];
if(X3<d[y])d[y]=X3,way[y]=j;
}
if(d[y]<Qm||(d[y]==Qm&&!col[y]))Qm=d[y],Qh=y;
}
if(Qm==Zb)X Q0;
U[i]+=Qm;
J(G y=1;y<=m;y++){
if(Jo[y])U[col[y]]+=Qm,V0[y]-=Qm;
Qj if(d[y]<Zb)d[y]-=Qm;
}
j=Qh;
}Q6(col[j]);
do{G k=way[j];col[j]=col[k];Jj[col[j]]=j;j=k;}Q6(j);
X Qd;
}
Q7 refresh(G x,G y){
G rem[2],s=0;
J(G i:{x,y})if(l[i]>r[i])X Q0;
Qj if(Jj[i]<l[i]||Jj[i]>r[i]){rem[s++]=i;col[Jj[i]]=0;}
J(G k=0;k<s;k++)if(!advance(rem[k]))X Q0;
X Qd;
}
Qa penalties(G x,I *d)Q9{
fill_n(d,m+1,Zb);d[Jj[x]]=0;
Q7 done[N]={};
J(;;){
G j=0;
J(G k=1;k<=m;k++)if(!done[k]&&d[k]<d[j])j=k;
if(!j)Qi;
done[j]=Qd;
J(G k=1;k<=m;k++)if(!done[k]){
G i=col[k];
if(l[i]<=j&&j<=r[i])d[k]=Z(d[k],d[j]+a[i][j]-U[i]-V0[j]);
}
}
J(G k=1;k<=m;k++)if(k<l[x]||r[x]<k)d[k]=Zb;
Qj if(d[k]<Zb)d[k]+=a[x][k]-U[x]-V0[k];
}
Qa search(G Xb);
};
Q3 Price {
Qv G style=2;G calls;I Qt;Qp Arc{G x,y;I X3=0;Qb<I> F;};
Qb<Arc> edges;
I Qz,initial,offset,peak,firstCheck;
G sweeps,updates,valid;
Qa Zd(Q9 X9& st){
G p[N];copy_n(st.Jj,m+1,p);
J(G r=0;r<=8;r++){
Q7 J6=Q0;
J(Ql& e:edges)if(p[e.x]>p[e.y])swap(p[e.x],p[e.y]),J6=Qd;
if(!J6){
Plan z=Q8;
J(G i=1;i<=m;i++)z.a[Qo[p[i]]]=id[i];
if(check(z)){z.Xf();Qe=z;X8();++valid;}
X;
}
}
}
I Qg(Q9 X9& z){
I c=zero+offset;
J(G i=1;i<=m;i++)c+=a[z.col[i]][i];
X c;
}
Qa moveTo(X9& z,Arc& e,I lambda){
if(Jp||e.X3==lambda)X;
++updates;I Qm=lambda-e.X3;
offset+=Qm;e.X3=lambda;
J(G i:{e.x,e.y}){
z.col[z.Jj[i]]=0;z.U[i]=Zb;
J(G j=z.l[i];j<=z.r[i];j++){
a[i][j]+=Qm*j;
z.U[i]=Z(z.U[i],a[i][j]-z.V0[j]);
}
Qm=-Qm;
}
if(!z.advance(e.x)||!z.advance(e.y)){Jp=Qd;X;}
Qz=Qg(z);
Zd(z);
}
Qa adjust(X9& z,Arc& e){
G x=e.x,y=e.y;
Ql Xr=[&](){X z.Jj[x]+1-z.Jj[y];};
if((!e.X3&&Xr()<=0)||Xr()==0)X;
Q9 I Ji=4000000000LL;
I top=e.X3,Zf=Qz;
Ql test=[&](I l){
moveTo(z,e,l);
if(Qz>Zf)Zf=Qz,top=l;
};
if(Xr()<0)test(0);
if(Xr()<=0)X;
I l=e.X3,b=Qz;G p=Xr();
J(G k=0;k<6&&Xr()>0&&e.X3<Ji;k++){
G s=z.Jj[x],t=z.Jj[y];
I cross=a[x][t]+a[y][s]-a[x][s]-a[y][t];
l=e.X3;b=Qz;p=Xr();
test(Z(Ji,l+Qy(1LL,(cross+s-t)/(2*(s-t)))));
}
J(G k=0;k<8&&Xr()<0&&e.X3>l+1;k++){
I r=e.X3,b1=Qz;G q=Xr();
I t=X5((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);
test(t);
if(Xr()>0){l=t;b=Qz;p=Xr();test(r);}
}
test(top);
}
Qa pass(X9& z,Arc& e,Q7 forward){
G x=e.x,y=e.y,k=forward?y:x;
if(z.Jj[x]+1==z.Jj[y])X;
if(z.Jj[x]<z.Jj[y]&&e.F[z.Jj[y]-1]==e.F[z.Jj[x]])X;
I d[N],del[N];
if(style==2)z.penalties(k,d);
Qj J(G s=1;s<=m;s++)d[s]=(s<z.l[k]||s>z.r[k])?Zb:a[k][s]-z.U[k]-z.V0[s];
I w=Zb;Q7 change=Q0;
J(G i=0;i<=m;i++){
G j=forward?m-i:i;
I f=forward?e.F[j]:-e.F[j];
if(i)w=Z(w,f+d[j+G(forward)]);
del[j]=(forward?1:-1)*Z(4000000000LL,w-f);
change|=del[j]!=0;
}
if(!change)X;
J(G j=0;j<=m;j++)e.F[j]+=del[j];
J(G i:{x,y}){
z.col[z.Jj[i]]=0;z.U[i]=Zb;
J(G j=z.l[i];j<=z.r[i];j++){
a[i][j]+=i==x?del[j]:-del[j-1];
z.U[i]=Z(z.U[i],a[i][j]-z.V0[j]);
}
}
if(!z.advance(x)||!z.advance(y)){Jp=Qd;X;}
I previous=Qz;
Qz=Qg(z);
if(Qz<previous){Jp=Qd;X;}
Zd(z);++calls;
}
Qa steps(X9& z){
Qt=Qz;
J(Ql& e:edges){
e.F.resize(m+1);
J(G j=0;j<=m;j++)e.F[j]=e.X3*j;
}
if(!style)X;
J(G p=0;p<10;p++){
I b=Qz;
J(Ql& e:edges){
if(Jp||calls>=240||X2()>=Qq||Q8.c<=goal||Q8.c<=Qz)X;
pass(z,e,!(p&1));
}
if(p%2&&Qz==b&&p>=5)X;
}
}
Qa run(X9& z,G J7){
J(G i=1;i<=m;i++)J(G j:V[id[i]].suc)if(Z8[j])edges.Qf({i,Z8[j]});
initial=peak=Qz=Qg(z);
Zd(z);firstCheck=Q8.c;
J(G k=0;k<J7;k++){
I Qt=Qz;
++sweeps;
J(Ql &e:edges){
if(Jp||updates>2048||X2()>=Qq||Q8.c==Qz||Q8.c<=goal)X;
adjust(z,e);
}
if(Qz<=Qt)X;
}
}
}
Qa X9::search(G Xb){
Jz Q3 Price;
if(Jp||Q8.c<=goal)X;
if(Xb>288||X2()>=Qq){Jp=Qd;X;}
dive=Qy(dive,Xb);++nodes;
I lb=Qg(*this),bestCut=-1;
if(lb>=Q8.c||lb>goal)X;
G x=0,y=0;Q7 bad=Q0;
J(Ql& e:edges){
G i=e.x,j=e.y;
if(l[i]>=r[j])X;
I Z3=Qy(0LL,e.F[l[j]-1]-e.F[r[i]]);G diff=Jj[i]+1-Jj[j];
lb+=Z3;
I Z1=diff>0?(I(1)<<55)+(e.X3+1)*diff:e.F[Jj[j]-1]-e.F[Jj[i]]-Z3;
if(Z1>bestCut&&Z1>0)bestCut=Z1,x=i,y=j,bad=diff>0;
}
if(lb>=Q8.c||lb>goal)X;
if(!bad||Xb<6)Zd(*this);
if(Q8.c<=goal||lb>=Q8.c||!x)X;
G a=Jj[x],b=Jj[y],z=x,t=0;
Q7 lowFirst=Qd;
if(bad){
t=(a+b)/2;
if(t<l[x])t=l[x];
lowFirst=(t-b>=a-t);
}Qj{
G f=Z(r[x],b-1)-a,g=b-Qy(l[y],a+1);
if(f>=g){z=x;t=a+(f+1)/2;lowFirst=Q0;}
Qj{z=y;t=b-g/2;lowFirst=Qd;}
}
J(G pass=0;pass<2;pass++){
Ql w=make_unique<X9>(*this);
if(lowFirst^pass)w->r[z]=Z(r[z],t-1);
Qj w->l[z]=Qy(l[z],t);
w->l[y]=Qy(w->l[y],w->l[x]+1);
w->r[x]=Z(w->r[x],w->r[y]-1);
++ways;
if(w->refresh(x,y))w->search(Xb+1);
if(Jp||Q8.c<=goal)X;
}
}
Qa run(Y stop,I cutoff){
Qq=stop;goal=cutoff;
Ql z=make_unique<X9>();
J(G j=1;j<=m;j++){z->col[j]=at[j];z->Jj[at[j]]=j;Z8[id[j]]=j;}
zero=Q8.c;
J(G i=1;i<=m;i++){
z->U[i]=u[i];z->V0[i]=v[i];
G x=id[i];
z->l[i]=G(lower_bound(Qo+1,Qo+m+1,V[x].l)-Qo);
z->r[i]=G(upper_bound(Qo+1,Qo+m+1,V[x].r)-Qo)-1;
zero-=a[Z8[Q8.a[Qo[i]]]][i];
}
Price::run(*z,6);if(!Jp&&Q8.c>goal&&X2()<Qq)Price::steps(*z);Qj X;Xq=Price::Qz;z->search(0);
}
}
Qa run(Y Qq){
prepare();if(!num)X;
Qb<G> witness;G z=0;
if(!field(0,witness)){
J(G x:witness)if(field(x,witness)){z=x;Qi;}
if(!z)X;
}
G l=num+1,r=l;
if(z){
l=G(lower_bound(Qo+1,Qo+num+1,V[z].l)-Qo);
r=G(upper_bound(Qo+1,Qo+num+1,V[z].r)-Qo)-1;
}
fill_n(u,m+1,0);fill_n(v,m+1,0);fill_n(at,m+1,0);
J(G j=1;j<=m;j++)column(j,l,z);
J(G i=1;i<=m;i++){Xx(i);if(X2()>Qq)X;}
J(G t=l;t<=r;t++){
if(X2()>Qq)X;
if(t!=l){
I Z9=v[1];
J(G i=1;i<=m;i++){u[i]+=Z9;v[i]-=Z9;}
G j=t-1,free=at[j];
at[j]=0;column(j,t,z);v[j]=Zb;
J(G i=1;i<=m;i++)v[j]=Z(v[j],a[i][j]-u[i]);
Xx(free);
}
Q7 ok=emit(z,t,Qq);
if(ok&&Qr)X;if(!z&&!ok&&X2()<Qq)RankCut::run(Xw*.32,B);
}
}
}
G main(){Xp();Q8.c=1LL<<62;construct(0.);if(n>1){J(G i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
J(G i=0;i<8&&(!Qr||i<2);++i)construct(uni()*.25);if(!Qr){Density::compute();construct(0.,Qd);
if(!Qr)Sweep::run(Xw*.32);if(!Qr){Qe=Q8;tiled(Xw*.8);}if(!Qr)Frame::Js(Xw*.81);if(!Qr)Peel::run(Xw*.26);
if(!Qr)Fray::find(Xw*.68);}Qe=Q8;Jw();if(!Qr)anneal(X2(),Xw,Qd);
if(Qr&&X2()+.002<Xw){Trim::run();Qe=J9;Jw();lists(Q+n*85000.);Y fr=.09;
initSpan();Y now=X2();anneal(now,now+(Xw-now)*fr,Q0);chained(Xw);}}Ql& res=Qr?J9:Q8;
J(G i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
