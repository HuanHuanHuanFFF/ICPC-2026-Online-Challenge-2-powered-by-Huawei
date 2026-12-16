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
#define Q2 namespace
#define Q3 inline
#define Q4 count
#define Q5 while
#define Q6 bool
#define Q7 void
#define Q8 const
#define Q9 cheap
#define Qa true
#define Qb break
#define Qc value
#define Qd else
#define Qe next
#define Qf cur
#define Qg constexpr
#define Qh pivot
#define Qi push_back
#define Qj vector
#define Qk auto
#define Ql reroute
#define Qm price
#define Qn feasible
#define Qo struct
#define Qp choices
#define Qq end
#define Qr bestVal
#define Qs slot
#define Qt max
#define Qu mandatory
#define Qv best
#define Qw delta
#define Qx lower
#define Qy size
#define Qz left
#define J0 rest
#define J1 limit
#define J2 highest
#define J3 stamp
#define J4 pos
#define J5 before
#define J6 changed
#define J7 progress
#define J8 states
#define J9 active
#define Ja hash
#define Jb release
#define Jc bits
#define Jd clamp
#define Je cost
#define Jf right
#define Jg start
#define Jh cap
#define Ji prev
#define Jj sizeof
#define Jk weak
#define Jl total
#define Jm scanned
#define Jn seen
#define Jo timeout
#define Jp backwards
#define Jq pre
#define Jr rescue
#define Js second
#define Jt live
#define Ju begin
#define Jv reset
#define Jw trial
#define Jx using
#define Jy cpu
#define Jz memcpy
#define X0 alternate
#define X1 arcHistory
#define X2 last
#define X3 rank
#define X4 retain
#define X5 target
#define X6 depth
#define X7 owner
#define X8 val
#define X9 paid
#define Xa pick
#define Xb Group
#define Xc assess
#define Xd base
#define Xe cross
#define Xf move
#define Xg root
#define Xh unsigned
#define Xi history
#define Xj read
#define Xk slope
#define Xl tryIt
#define Xm cursor
#define Xn fill
#define Xo intersects
#define Xp memset
#define Xq need
#define Xr random
#define Xs side
#define Xt LIMIT
#define Xu State
#define Xv augment
#define Xw ceiling
#define Xx head
#define Xy items
#define Xz mobility
#define Z0 original
#define Z1 pending
#define Z2 priority
#define Z3 prob
#define Z4 rightEnd
#define Z5 shift
#define Z6 Ldg
#define Z7 Plan
#define Z8 backup
#define Z9 candidate
#define Za desc
#define Zb future
#define Zc parent
#define Zd stop
#define Ze used
#define Zf extra
#define Zg nth_element
#define Zh ready
#define Zi worst
#define Zj advance
#define Zk balance
#define Zl forward
#define Zm leftEnd
#define Zn prepare
#define Zo rebuild
#define Zp support
#define Zq witness
#define Zr Mask
#define Zs Pend
#define Zt after
#define Zu degree
#define Zv discount
#define Zw done
#define Zx first
#define Zy lowFirst
#define Zz mask
#define K0 otherPivot
#define K1 rescueMode
#define K2 swap
#define K3 switched
#define K4 table
#define K5 token
#define K6 weight
#define K7 width
#define K8 goal
#define K9 idx
#define Ka oldW
#define Kb pool
#define Kc top
#define Kd Learn
#define Ke coeff
#define Kf construct
Jx Q2 std;Jx ll=long long;Qg G N=508;Y Xt=4.52;
Q3 Y Jy(){X clock()*(1./CLOCKS_PER_SEC);}Q2 Input {char buf[1<<16];G x=0,y=0;
Q3 G Qe(){if(x>=y){x=0;y=(G)fread(buf,1,Jj buf,stdin);if(!y)X 0;}X buf[x++];}ll Xj(Q6 f=Q0){
G c=Qe();Q5(c<=32&&c)c=Qe();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0'; c=Qe();}
if(f){G k=1000;a*=k;if(c=='.'){c=Qe();Q5(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qe();}}}X a;}}
uint64_t seed=14536031621304249141ULL;Q3 uint32_t rng(){seed^=seed<<7;seed^=seed>>9;X (uint32_t)seed;}
Q3 G Xa(G n){X G((uint64_t(rng())*n)>>32);}Q3 Y uni(){X (rng()+.5)*0x1p-32;}
Qo Edge{G g,e;};Q3 Edge operator+(Edge a, Edge b){X {a.g+b.g,a.e+b.e};}
Q3 Edge operator-(Edge a, Edge b){X {a.g-b.g,a.e-b.e};}Qo Node{G l,r,o,p;Qj<G> Jq,suc;};
G n,m;ll B,Cbase;Y invB;Node V[N];G Q; Edge E[N][N];G Kc[N],nt;bitset<N> anc[N],Za[N];G dl[N];Qo Z7 {
G a[N]={};ll c=0; G g=0,e=0;Q7 Xc(){c=Cbase;g=Q;e=0;ll o=0;J(G i=1;i<=n;++i){G x=a[i];c+=o*V[x].p;o+=V[x].o;
Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}Y Qc()Q8{X (g==0&&n>1?-60.:log((Y)Qt(g,1)))-c*invB-.000002*e;}
} Qf,Qv,Q9;Y Qr=-1e60;Q6 Qn=Q0;Q7 Xj(){Jx Input::Xj;
n=Xj();ll L=Xj(); B=Xj();invB=1./B;
J(G i=1;i<=n;++i){Q+=Xj(1);Node& h=V[i];h.o=Xj();h.p=Xj(); Cbase+=L*h.p+Xj()*h.o;}
J(G i=1;i<=n;++i)J(G j=1;j<=n;++j)E[i][j].g=Xj(1);J(G i=1;i<=n;++i)J(G j=1;j<=n;++j)E[i][j].e=Xj(1);
m=Xj();J(G i=1;i<=m;++i){G u=Xj(),v=Xj();V[u].suc.Qi(v);V[v].Jq.Qi(u);}G cnt[N];
J(G i=1;i<=n;++i){V[i].l=Xj();V[i].r=Xj();if(!(cnt[i]=(G)V[i].Jq.Qy()))Kc[nt++]=i;}J(G i=0;i<n;++i){
G x=Kc[i];V[x].l=Qt(V[x].l,1+(G)anc[x].Q4());
J(G y:V[x].suc){V[y].l=Qt(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=Qa;if(!--cnt[y])Kc[nt++]=y;}}
J(G i=n-1;i>=0;--i){G x=Kc[i];V[x].r=Z(V[x].r,n-(G)Za[x].Q4());
J(G y:V[x].Jq){V[y].r=Z(V[y].r,V[x].r-1);Za[y]|=Za[x];Za[y][x]=Qa;}++dl[V[x].r];}}Q7 X4(){
if(Qf.c<Q9.c) Q9=Qf;if(Qf.c<=B){Y v=Qf.Qc();if(v>Qr){Qn=Qa;Qv=Qf;Qr=v;}}}
Q2 Density {Qo Arc{G u,rev;ll flow;};Qo Cut{Qj<Arc> adj[N+2];G lev[N+2],J4[N+2],q[N+2];
static Qg G S=0,T=N;Q7 add(G x,G y,ll Jh){
adj[x].Qi({y,G(adj[y].Qy()),Jh});adj[y].Qi({x,G(adj[x].Qy())-1,0});}Q6 bfs(){
Xp(lev,0,Jj lev);lev[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){G x=q[h++];
J(Qk &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}X lev[T];}ll push(G x,ll Jh){
if(x==T)X Jh;J(G& k=J4[x];k<(G)adj[x].Qy();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,Z(Jh,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;X z;}}}lev[x]=0;X 0;}Q7 run(){
Q5(bfs()){Xp(J4,0,Jj J4);Q5(push(S,1LL<<60)>0){}}}};Cut net;G mark[N],version;Y pr[N];
Q7 split(Q8 Qj<G>& s){ll O=0,P=0;++version;J(G x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();
if(s.Qy()>1){net.adj[0].clear();net.adj[N].clear();J(G x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);Qd if(z<0)net.add(x,N,-z);J(G y:V[x].Jq)if(mark[y]==version)net.add(x,y,1LL<<58);}net.run();
Qj<G> a,b;J(G x:s)(net.lev[x]?a:b).Qi(x);if(!a.empty()&&!b.empty()){split(a);split(b);X;}}
Y f=5.*P/(O+5.*P);J(G x:s)pr[x]=f;}Q7 compute(){Qj<G> all(n);iota(all.Ju(),all.Qq(),1);split(all);}}
Q6 tile(G l,G r,Y Qq){G k=r-l+1;if(k<2||k>20)X Q0;G id[N]={},pr[21]={},ok[21]={};G a[21];
J(G i=0;i<k;++i){G x=Qf.a[l+i];a[i]=x;id[x]=1<<i;}J(G i=0;i<k;++i){G x=a[i];J(G y:V[x].Jq)pr[i]|=id[y];
J(G j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}Q8 G L=1<<k;Qg ll inf=1LL<<61;
static ll f[1<<20];static G poff[1<<20];static Xh char from[1<<20];Xn(f+1,f+L,inf);f[0]=0;poff[0]=0;
J(G s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&Jy()>Qq)X Q0;G v=ok[__builtin_popcount(s)]&~s;Q5(v){
G j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)Q1;G t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;
if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}if(f[L-1]==inf)X Q0;G z=L-1;
J(G i=r;i>=l;--i){G j=from[z];z^=1<<j;Qf.a[i]=a[j];}X Qa;}Q7 tiled(Y Qq){G rmax=0,l=1;
J(G i=1;i<=n&&Jy()<Qq;++i){rmax=Qt(rmax,V[Qf.a[i]].r);if(rmax==i){tile(l,i,Qq);l=i+1;}}Qf.Xc();X4();}
Q2 Block {Jx Bits=bitset<N>;Jx U=uint64_t;Qo Lot{U free[8]{},Jt=0;
G Qe[N],Ji[N],high=0,Xm=0,X3=0;Q7 open(){Qe[0]=1;J(G t=1;t<=n;++t){Qe[t]=t+1;Ji[t]=t-1;
G q=t>>6;free[q]|=U(1)<<(t&63);Jt|=U(1)<<q;}Ji[n+1]=n;}Q7 put(G x){G q=x>>6;U Jc=free[q]&(~U(0)<<(x&63));
if(!Jc){U Zz=Jt&(~U(0)<<(q+1));if(!Zz){high=n+1;X;}q=__builtin_ctzll(Zz);Jc=free[q];}
G j=q*64+__builtin_ctzll(Jc);free[q]^=Jc&-Jc;if(!free[q])Jt^=U(1)<<q;high=Qt(high,j);
if(j<=Xm){--X3;if(j==Xm)Xm=Ji[j];}Qe[Ji[j]]=Qe[j];Ji[Qe[j]]=Ji[j];}G Jg(G d){
if(d<=0)X 1;Q5(X3<d)++X3,Xm=Qe[Xm];Q5(X3>d)--X3,Xm=Ji[Xm];X Xm+1;}};
Bits Zp(Q8 G* jobs,G k){if(k<1||k>n)X {};G l=1,r=n+1-k;Bits pin,Jq,post;J(G i=0;i<k;++i){
G x=jobs[i];if(pin[x]||Jq[x])X {};l=Qt(l,V[x].l-i);r=Z(r,V[x].r-i);if(l>r)X {};
pin.set(x);Jq|=anc[x];post|=Za[x];}Jq&=~pin;post&=~pin;if((Jq&post).any())X {};G Xx[N]{},link[N]{};
J(G i=1;i<=n;++i)if(!pin[i]){if(Jq[i])l=Qt(l,V[i].l+1);if(post[i])r=Z(r,V[i].r-k);G d=Jq[i]?1:V[i].r;
link[i]=Xx[d];Xx[d]=i;}if(l>r)X {};Lot p;p.open();G m=0,Qw[N]{};J(G b=1;b<=n;++b){
J(G j=Xx[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}G h=b-k+1;if(!m||p.high<h)Q1;
G lo=p.Jg(h-m),hi=Z(b+1,p.high);assert(lo>=1&&lo<=hi);++Qw[lo];--Qw[hi+1];}Bits ans;
J(G t=1,v=0;t<=r;++t){v+=Qw[t];if(!v&&t>=l)ans.set(t);}X ans;}}Q2 Frame {Qg G K=20;
Jx U=Xh;G Qz[N],Jf[N],regret[N][N],order[N][K],pred[N][K],Qs[N],drop[N];ll J8,arcs,cuts;G K7;
Q6 tighten(Y Qq){J(G i=1;i<=n;++i){if(!(i&31)&&Jy()>Qq)X Q0;
Qk Zp=Block::Zp(&i,1);if(Zp.none())X Q0;G a=1,b=n;Q5(!Zp[a])++a;Q5(!Zp[b])--b;
Qz[i]=a;Jf[i]=b;}Xn(dl,dl+n+1,0);J(G i=1;i<=n;++i){V[i].l=Qz[i];V[i].r=Jf[i];++dl[Jf[i]];}X Qa;}
ll tab[K][2][1024];Q3 ll at(G s,G c,G j){X regret[order[s][c]][order[s][j]];}Q6 solve(Y Qq){K7=0;
G id[N]={},Xd[N]={},Ze=0;Xn(Qs,Qs+n+1,0);Xn(drop,drop+n+1,0);J(G t=1;t<=n;++t){
J(G x=1;x<=n;++x)if(V[x].l==t){G h=__builtin_ctz(~U(Ze));if(h==K){K7=K+1;X Q0;}
K7=Qt(K7,h+1);id[x]=h;Ze|=1<<h;J(G j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
Qs[t]=Ze;Ze^=drop[t];}if(Jy()>Qq||!K7)X Q0;ll Qx=Cbase;J(G i=1;i<=n;++i)J(G j=1;j<i;++j){
G u=V[i].o*V[j].p,v=V[j].o*V[i].p;G Qv=(Za[i][j]||V[i].r<=V[j].l)?u:(Za[j][i]||V[j].r<=V[i].l)?v:Z(u,v);
Qx+=Qv;regret[i][j]=Qt(0,u-Qv);regret[j][i]=Qt(0,v-Qv);}if(Qx>B)X Q0;
Q8 G Qy=1<<K7,Jc=K7/2,lo=1<<Jc,hi=Qy>>Jc;G frequency[K+1]={},Jl=0,Zw=0;Qj<G> key(Qy);
J(G j=0;j<Qy;++j)key[j]=frequency[__builtin_popcount(j)]++;J(G t=1;t<=n;++t){
Zw+=__builtin_popcount(drop[t]);Xd[t]=Jl;Jl+=frequency[t-Zw];}if(Jy()>Qq)X Q0;
Qg ll inf=1LL<<61;Qj<Xh char> Xi(Jl);Qj<ll> Je[]={Qj<ll>(Qy,inf),Qj<ll>(Qy,inf)};
Qj<G> Jt[2];Je[0][0]=Qx;Jt[0].Qi(0);J(G t=1;t<=n;++t){if(Jy()>Qq)X Q0;
G a=(t-1)&1,b=1-a;Jt[b].clear();ll constant[K];J(G h=0;h<K7;++h)if(Qs[t]>>h&1){G x=order[t][h],q=0;
J(G y:V[x].Jq)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;J(G j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;J(G j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
J(G j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,Jc+__builtin_ctz(j));}J(G s:Jt[a]){
if(!(++J8&8191)&&Jy()>Qq)X Q0;ll Qc=Je[a][s];Je[a][s]=inf;G Qp=Qs[t]&~s,must=Qp&drop[t];
if(must){if(must&(must-1))Q1;Qp=must;}Q5(Qp){G h=__builtin_ctz(Qp);Qp&=Qp-1;
if(pred[t][h]&~s)Q1;G Qe=(s|(1<<h))&~drop[t];++arcs;ll v=Qc+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>Jc];
if(v>B){++cuts;Q1;}if(v>=Je[b][Qe])Q1;if(Je[b][Qe]==inf)Jt[b].Qi(Qe);
Je[b][Qe]=v;Xi[Xd[t]+key[Qe]]=h;}}if(Jt[b].empty())X Q0;}Z7 q=Qf;G s=0;J(G i=n;i;--i){
G h=Xi[Xd[i]+key[s]];q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.Xc();
if(s||q.c!=Je[n&1][0]||q.c>B)X Q0;G X3[N]={};J(G i=1;i<=n;++i){
G x=q.a[i];if(!x||x>n||X3[x]||V[x].l>i||V[x].r<i)X Q0;J(G y:V[x].Jq)if(!X3[y])X Q0;X3[x]=i;}
Qf=q;X4();X Qa;}Q7 Jr(Y Qq){if(!tighten(Qq))X;Qf=Q9;tiled(Qq);if(!Qn)solve(Qq);}}
Y Z2[N];Q7 Kf(Y noise,Q6 iso=Q0){G cnt[N],rem[N]={};Y pri[N];ll O[N],P[N];
J(G i=n-1;i>=0;--i){G x=Kc[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].Jq.Qy();Qk& s=V[x].suc;
if(s.Qy()>1)sort(s.Ju(),s.Qq(),[&](G i,G j){X O[i]*P[j]<O[j]*P[i];});
J(G y:s)if(V[y].Jq.Qy()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
Z2[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
J(G t=1;t<=n;++t){G J1=t,q=0;Q5(J1<n&&(q+=rem[J1])<J1-t+1)++J1;Y key=-1.e80;G x=0;
J(G j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=J1&&pri[j]>key){x=j;key=pri[j];}
assert(x);Qf.a[t]=x;cnt[x]=-1;--rem[V[x].r];J(G y:V[x].suc)--cnt[y];}Qf.Xc(); X4();}
G ix[N],po[N],pp[N],Zm[N],Z4[N];G sl[N],sr[N];Edge lost[N];G tmp[N];Q3 G le(G x){
G v=Zm[x];if(v)X v;v=V[x].l;J(G y:V[x].Jq)v=Qt(v,ix[y]+1);X Zm[x]=v;}Q3 G ri(G x){
G v=Z4[x];if(v)X v;v=V[x].r;J(G y:V[x].suc)v=Z(v,ix[y]-1);X Z4[x]=v;}
Q3 Q7 Zo(G l,G r,Q6 Jv=Q0){G* a=Qf.a;J(G i=l;i<=r;++i){
G x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!Jv){J(G u:h.Jq)Z4[u]=0;J(G u:h.suc)Zm[u]=0;}}lost[r]=E[a[r]][a[r+1]];}Q7 Jv(){
Xp(Zm,0,Jj Zm);Xp(Z4,0,Jj Z4);Zo(1,n,Qa);}Q3 Q6 Z5(G b,G c,G d){
if(!d)X Qa;G* z=d>0?sr:sl;G h=abs(d);J(G j=b+1;j<=c;++j)if(z[j]<h)X Q0;X Qa;}
Q3 Q6 fwd(G a,G b,G d){if(b==a+1)X ri(Qf.a[b])>=d;J(G i=b;i>a;--i){if(sr[i]<d-b)X Q0;
J(G j:V[Qf.a[i]].suc)if(ix[j]>b&&ix[j]<=d)X Q0;}X Qa;}Q3 Q6 rev(G a,G c,G d){
if(c+1==d)X le(Qf.a[d])<=a+1;J(G i=c+1;i<=d;++i){if(sl[i]<c-a)X Q0;
J(G j:V[Qf.a[i]].Jq)if(ix[j]>a&&ix[j]<=c)X Q0;}X Qa;}Qo Move {
G a,b,c,d; // exchange (a,b] with (c,d]; if b==c then rotate
ll dc;Edge dx;Q3 Q6 ok() Q8 {if(b==c){if(b-a<=d-c)X fwd(a,b,d)&&Z5(c,d,a-b);
X rev(a,c,d)&&Z5(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Z5(b,c,d-c-(b-a));}Q3 Q7 eval(){G* p=Qf.a;
if(b==c){dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}Qd{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Q3 Q7 apply(){G* p=Qf.a;G x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){Jz(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);Jz(p+a+z+1,tmp,x*4);}
Qd{Jz(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);Jz(p+a+1,tmp,z*4);}}Qd if(x==z){
J(G i=1;i<=x;++i)K2(p[a+i],p[c+i]);}Qd{Jz(tmp,p+a+1,x*4);Jz(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
Jz(p+a+1,tmp+x,z*4);Jz(p+c+z-x+1,tmp,x*4);}Qf.g+=dx.g;Qf.e+=dx.e;Qf.c+=dc;if(y&&x==z){
G u=po[b],v=pp[b];Zo(a+1,b);u=po[b]-u;v=pp[b]-v;J(G k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}Zo(c+1,d);
}Qd Zo(a+1,d);}};Y ES=1;G topK[N],nbr[N][N];Q7 lists(Y Qm){Y s=0,s2=0;G Q4=0;
J(G i=1;i<=n;++i){Qk h=[&](G j){X E[i][j].g-Qm*.000002*E[i][j].e;};G t=0;
J(G j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(Za[i][j]&&(Za[i]&anc[j]).any()) Q1;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++Q4;}
sort(nbr[i],nbr[i]+t,[&](G x,G y){X h(x)>h(y);});topK[i]=t;}
if(Q4)ES=Qt(50.,sqrt(Qt(0.,s2/Q4-(s/Q4)*(s/Q4))));}Q3 G span(G h){G t=rng()&7;if(t<2)X h;
if(t<5)X Z(h,12);if(t==5)X Z(h,4);X 1+Xa(h);}
Q3 G length(){X 1+__builtin_ctz((rng()&0x3fff)|0x4000);}Q3 Q6 suggest(Move& u,G kind){
G i=1+Xa(n),x=Qf.a[i];if(kind<4){Q6 dir=rng()&1;G h=dir?ri(x)-i:i-le(x);if(h<1)X Q0;G j=1+Xa(span(h));
if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}Qd{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){if(dir)u.c=u.d-1;Qd u.b=u.a+1;}
}Qd if(kind<8){if(i==n)X Q0;G j=i+1+Xa(span(n-i));u.a=i-1;u.d=j;if(kind<6){
if(rng()&1)u.c=u.b=Z(i+length()-1,j-1);Qd u.b=u.c=Qt(i,j-length());}Qd{
G l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)X Q0;u.b=u.a+l;u.c=u.d-r;}}Qd{G k=topK[x];if(!k)X Q0;
G v=nbr[x][Xa(Z(k,8+Xa(48)))];G j=ix[v];if(i+1==j)X Q0;G t=length();if(i+1<j){
if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=Z(n,j+t-1);}Qd{u.a=Qt(0,i-t);u.b=u.c=i;u.d=j-1;}}Qd{u.a=j-1;u.d=i;
u.b=u.c=(rng()&1)?Z(i-1,j+t-1):Qt(j,i-t);}}X Qa;}ll tries=0,legal=0,applied=0;Y logt[65536];
Q7 anneal(Y Jg,Y Zd,Q6 Je){if(!(Zd>Jg))X;Y initial=Je?2.5e8:ES*.65;
Y terminal=Je?4e4:ES*.038;J(G batch=0;;++batch){Y f=(Jy()-Jg)/(Zd-Jg);if(!(f<1.))Qb;
Y T=initial*pow(terminal/initial,f);J(G k=0;k<4096;++k){Move v;++tries;
if(!suggest(v,Xa(Je?8:12))||!v.ok())Q1;++legal;v.eval();if(!Je&&Qf.c+v.dc>B)Q1;
Y diff=Je?-Y(v.dc):v.dx.g-Qt(Qf.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])Q1;v.apply();++applied;X4();if(Je&&Qn)X;}}}
alignas(64) G W[N][N],Ka[N];Y Qm;Q7 initW(){Qm=Qt(Qf.g,1);G u[N]={},v[N]={};static Q6 good[N][N];
J(G x=1;x<=n;++x)J(G t=0;t<topK[x];++t)good[x][nbr[x][t]]=Qa;
J(G x=0;x<=n;++x)J(G y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*Qm*E[x][y].e);J(G it=0;it<3;++it){
J(G x=1;x<=n;++x){G a[N],t=0;J(G y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){G h=Z(3,(t-1)/5);Zg(a,a+h,a+t,greater<G>());u[x]=a[h];}}J(G y=1;y<=n;++y){G a[N],t=0;
J(G x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){G h=Z(3,(t-1)/5);Zg(a,a+h,a+t,greater<G>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;J(G x=0;x<=n;++x)J(G y=0;y<=n;++y)W[x][y]-=u[x]+v[y];}alignas(64) float noise[8192];
Q3 Y jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X noise[j];}
long long chains,steps,imps,Jm;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
Q7 initSpan(){J(G h=0;h<=10;++h)J(G x=1;x<=n;++x) spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}
G arcMode=1,arcGate=645,X1=0,arcExact=5;Y arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
Qo Arm {G floor[N],Qe[N],mid[N],ok[N];} armF,armR;Q2 Zs {G mode=7,span=99,capacity=3;
Y K6=.85,minimum=.10,margin=0.,Xw=.95;ll enqueued,promoted,held,cut,records;Qo Hold{G Q4=0,x[3],y[3];
G J4(G j=0)Q8{X j>=Q4?-1:ix[x[j]];}G debt(G j=0)Q8{X j>=Q4?0:Qt(0,-W[x[j]][y[j]]);}
Y rebate()Q8{Qk v=[&](G i){X Jd(debt(i)-minimum*ES,0.,Xw*ES);};X K6*v(0);}
Q6 apply(Q8 Move& q,G& p){G* a=Qf.a;G r[7],m=0,Ji=-1;Qk key=[&](G j){X Ka[a[j]];};
J(G i=0;i<Q4;++i){G z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(Ji<0)Ji=z;}Qd ++cut;}
Q6 J6=Ji>=0&&key(Ji)+margin*ES<Z(0,key(p));if(J6){++promoted;p=Ji;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;Q4=0;J(G i=0;i<m;++i){
G z=r[i],v=key(z);if(z==p||v>= -minimum*ES)Q1;G j=Q4;if(j==capacity&&Ka[x[j-1]]<=v)Q1;
if(j==capacity)--j;Qd ++Q4;Q5(j&&Ka[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;}
X J6;}};}Q2 Z6 {Qg G S=1<<23;G now,quota[2]={51,51},Zk[2];Y toll[2]={.30,.08};
Q3 G code(G x){X (S/2-x)>>23;}Q3 G age(G i){X i!=now;}
Q3 G lift(G& a,G& b,G& c,G& d,G m){G r=code(m),Qs=age(r);if(!Zk[Qs])X -1;if(m==a)a+=r*S;
Qd if(m==b)b+=r*S;Qd if(m==c)c+=r*S;Qd d+=r*S;X Qs;}Qo Entry{G *where,J5;};Qo Book{
Entry a[512];G Ze=0;Q7 mark(G& x,G d){a[Ze++]={&x,x};x+=d;}Q7 undo(G b=0){
Q5(Ze>b){Qk [p,v]=a[--Ze];*p=v;}}Q7 post(G& x){if(x< -S/2){G r=code(x),k=age(r);
mark(x,r*S);mark(Zk[k],-1);}}};}Qo Repair {G f[3],g[3],owed;Y Zf=0.,Zv=0.,low,Jh;Q6 J9;
Q7 Zn(Q8 Zs::Hold& wait,Q6 two,G k=0){
owed=wait.Q4;J(G i=0;i<3;++i){f[i]=wait.J4(i);g[i]=Z(250000,wait.debt(i));}
J9=(Zs::mode&2)&&(Zs::span<0?owed||k<-1-Zs::span:k<Zs::span);Zv=two?Zs::K6:0.;
low=Zs::minimum*ES;Jh=Zs::Xw*ES;Zf=beta*Qt(g[0]+Zv*Jd(g[1]-low,0.,Jh),Zv*Jh)+.01;}
Q3 Y add(G a,G b,G c,G d,G x,G y,G z,G t=0){G Ji[2]={},s=0;J(G i=0;i<owed&&s<2;++i){
G h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)Ji[s++]=g[i];}G j=Z(x,y),k=Z(z,t),l=Qt(j,k),m=Z(Qt(x,y),Qt(z,t));
G one=Jd(-Z(j,k),0,250000),two=Jd(-Z(l,m),0,250000);G p=Qt({two,Z(Ji[0],one),Ji[1]});
X beta*(Qt(0,Ji[0]-one)+Zv*Jd(p-low,0.,Jh));}G Qh; Y beta,temp,Ke;
Y J2,Js;Move Xf,Z8;G Qe,X0;Q3 Q7 offer(Y h,G a,G b,G c,G d,G nx){
if(h>J2){Js=J2;Z8=Xf;X0=Qe;J2=h;Xf.a=a;Xf.b=b;Xf.c=c;Xf.d=d;Qe=nx;}Qd{
Js=h;Z8.a=a;Z8.b=b;Z8.c=c;Z8.d=d;X0=nx;}}
template<Q6 reverse>Q3 Q7 Xl(G a,G b,G d){++Jm;G* p=Qf.a;
G x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];G Jk=Z(x,Z(y,z)),X9=-1;if(Jk< -Z6::S/2){
G zero=0;X9=Z6::lift(x,y,z,zero,Jk);Jk=Z(x,Z(y,z));if(X9<0||Jk< -Z6::S/2)X;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(Qf.c+dc>B)X;
Y h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*Qt(-250000,Z(0,Jk))-Ke*dc+temp*jitter();if(X9>=0)h-=Z6::toll[X9]*ES;
if(J9&&h>Js-Zf)h+=add(a,b,b,d,x,y,z);if(h>Js)offer(h,a,b,b,d,Jk==x?a:Jk==y?d:a+d-b);}
template<Q6 reverse>Q3 Q7 doSwap(G i,G j){++Jm;G* p=Qf.a;G x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];
G z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];G Jk=Z(Z(x,y),Z(z,t)),X9=-1;if(Jk< -Z6::S/2){
X9=Z6::lift(x,y,z,t,Jk);Jk=Z(Z(x,y),Z(z,t));if(X9<0||Jk< -Z6::S/2)X;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(Qf.c+dc>B)X;
Y h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*Qt(-250000,Z(0,Jk))-Ke*dc+temp*jitter();
if(X9>=0)h-=Z6::toll[X9]*ES;if(J9&&h>Js-Zf)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>Js)offer(h,i-1,i,j-1,j,Jk==x?i-1:Jk==y?i:Jk==z?j-1:j);}
template<G Xs>Q3 G flank(Arm& f,Q8 G *J1,G tau){Q8 G x=Xs>0?Qh:n-Qh,X2=n-x;G *p=Qf.a;
G room[N],block[N],stack[N],in[N];G troom=n,flat=n,mid=n;J(G t=1;t<=X2;++t){G i=x+t,j=Xs>0?i:n+1-i;
G a=Xs>0?i:n-i,b=Qh;G tail=Xs>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];G Xx=Xs>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(Ka[p[a]]/2)>=tau;in[t]=Xx-(Ka[p[a]]/2)>=tau;G Qz=Xs>0?sl[j]:sr[j],Jf=Xs>0?sr[j]:sl[j];
room[t]=troom=Z(troom,Jf);f.floor[t]=flat=Z(flat,Qz);G z=Qz;J(G y:(Xs>0?V[p[j]].Jq:V[p[j]].suc)){
G s=(Xs>0?ix[y]:n+1-ix[y])-x;if(s>0)z=Z(z,s-1);Qd if(Xs<0)mid=Z(mid,-s);}block[t]=z;
if(Xs<0)f.mid[t]=Z(mid,flat);}G Kc=0,take=X2+1,Qe=X2+1,Q4=0;G follow[N];J(G t=X2;t>=1;--t){
f.Qe[t]=Qe;if(f.ok[t])Qe=t;follow[t]=take;if(in[t])take=t;}f.Qe[0]=Qe;J(G t=X2-1;t>=1;--t){
if(block[t+1]<t)stack[Kc++]=t+1;Q5(Kc&&block[stack[Kc-1]]>=t)--Kc;
G Qq=Z(t+Z(room[t],J1[t]),Kc?stack[Kc-1]-1:X2);Q4+=Qq-t;if(f.ok[t]){
if(Xs>0)J(G u=t+1;u<=Qq;++u)Xl<Q0>(Qh,Qh+t,Qh+u);
Qd J(G u=t+1;u<=Qq;++u)Xl<Qa>(Qh-u,Qh-t,Qh);}Qd{
if(Xs>0)J(G u=follow[t];u<=Qq;u=follow[u])Xl<Q0>(Qh,Qh+t,Qh+u);
Qd J(G u=follow[t];u<=Qq;u=follow[u])Xl<Qa>(Qh-u,Qh-t,Qh);}}X Q4;}
Q3 Q7 filtered(Q8 G* J1){G tau=G(-ES*(arcMin+uni()*(arcMax-arcMin)));++arcCalls;ll J5=Jm;
G Q4=flank<1>(armF,J1,tau); Q4+=flank<-1>(armR,J1,tau);G Jh=n-Qh;J(G t=1;t<=Qh;++t){
Jh=Z(Jh,armR.mid[t]);Q5(Jh&&armF.floor[Jh]<t)--Jh;if(!Jh)Qb;G Qq=Z(J1[t],Jh);Q4+=Qq;
if(armR.ok[t]){J(G u=1;u<=Qq;++u)Xl<Q0>(Qh-t,Qh,Qh+u);}
Qd J(G u=armF.Qe[0];u<=Qq;u=armF.Qe[u])Xl<Q0>(Qh-t,Qh,Qh+u);}
X1=(X1*15+Q4)/16;arcPairs+=Jm-J5;arcWould+=Q4;}Q7 scan(){Js=J2=-1e100;
Q8 G* J1=spanCap[Xa(1000)<full?10:Xa(10)];Q8 G x=Qh;G* p=Qf.a;if(Xa(100)<swapprob){
J(G i=Qt(1,x);i<=Z(x+1,n);++i){G l=le(p[i]),r=ri(p[i]);J(G j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)Q1;doSwap<Qa>(j,i);}if(j>i+1){if(le(p[j])>i)Q1;doSwap<Q0>(i,j);}}}}
if(arcMode==2||(arcMode&&X1>=arcGate&&Xa(100)>=arcExact)){filtered(J1);X;}ll from=Jm;G Jh=n;
J(G b=x+1;b<n;++b){Jh=Z(Jh,sr[b]);if(!Jh)Qb;G Qq=Z(b+Z(Jh,J1[b-x]),n);if(le(p[b+1])>x+1)Q1;
Xl<Q0>(x,b,b+1);J(G d=b+2;d<=Qq;++d){if(sl[d]<b-x)Qb;Q6 bad=Q0;
J(G j:V[p[d]].Jq)if(ix[j]>x&&ix[j]<=b){bad=Qa;Qb;}if(bad)Qb;Xl<Q0>(x,b,d);}}Jh=n;J(G b=x-1;b>0;--b){
Jh=Z(Jh,sl[b+1]);if(!Jh)Qb;G beg=Qt(b-Z(Jh,J1[x-b]),0);if(ri(p[b])<x)Q1;Xl<Qa>(b-1,b,x);
J(G a=b-2;a>=beg;--a){if(sr[a+1]<x-b)Qb;Q6 bad=Q0;J(G j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=Qa;Qb;}
if(bad)Qb;Xl<Qa>(a,b,x);}}Jh=n;J(G a=x-1;a>=0;--a){Jh=Z(Jh,sr[a+1]);
J(G j:V[p[a+1]].suc)if(ix[j]>x)Jh=Z(Jh,ix[j]-x-1);if(!Jh)Qb;G Qq=Z(n,x+Z(Jh,J1[x-a]));
J(G d=x+1;d<=Qq;++d){if(sl[d]<x-a)Qb;Xl<Q0>(a,x,d);}}X1=(15*X1+G(Jm-from))/16;}};
G widthChord=36,probChord=9,topChord=6;ll chordWins=0,chordReps=0,chordPairs=0;G K1=3,rescueProb=100;
ll ropen,rhits,rpairs,rok;template<G D>Q6 Xe(Repair& f,Q8 Move* Jr=nullptr){Q8 G x=D>0?f.Qh:n-f.Qh;
G *p=Qf.a;Qk Qs=[](G i){X D>0?i:n+1-i;};Qk node=[&](G i){X p[Qs(i)];};
Qk Qm=[&](G i,G j){X D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};Qk rm=[](G i){X D>0?sr[i]:sl[n+1-i];};
Qk lm=[](G i){X D>0?sl[i]:sr[n+1-i];};Qo Chord {G a,c,v,w;Y key;};Chord list[10];G Q4=0;
Qk Kc=[&](G a,G c){if(!rm(a+1))X;if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)X;G v=Qm(a,c),w=Qm(c,a);
if(Jr){G Jk=Z(v,w);if(Jk>= -Z6::S/2||Z6::code(Jk)!=Z6::now||!Z6::Zk[0])X;
Jk==v?v+=Z6::now*Z6::S:w+=Z6::now*Z6::S;if(Z(v,w)< -Z6::S/2)X;list[Q4++]={a,c,v,w,0.};X;}
if(Z(v,w)< -Z6::S/2)X;Y key=v+w-Qm(a,a)-Qm(c,c)-f.beta*Z(0,Z(v,w))*.83+f.temp*jitter();
if(Q4==topChord&&key<=list[Q4-1].key)X;G K9=Q4<topChord?Q4++:Q4-1;
Q5(K9&&list[K9-1].key<key){list[K9]=list[K9-1];--K9;}list[K9]={a,c,v,w,key};};if(Jr){++ropen;
G h[]={Jr->a,Jr->a+Jr->d-Jr->b,Jr->d};J(G j=0;j<3;++j)J(G k=j+1;k<3;++k){
G a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((K1==3||x==a||x==c)&&c>=a+2&&c<n)Kc(a,c);}}Qd if(x<n){
J(G c=x+2;c<n;++c)Kc(x,c);J(G a=0;a<x-1;++a)Kc(a,x);}G ml[N],mr[N];Q6 won=Q0;J(G u=0;u<Q4;++u){
++chordReps;Qk [a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;J(G d=c+1;d<=Z(n,c+widthChord);++d){
if(lm(d)<len)Qb;Q6 bad=Q0;if(d>c+1)J(G y:(D>0?V[node(d)].Jq:V[node(d)].suc)){
G t=Qs(ix[y]);if(t>a&&t<=c){bad=Qa;Qb;}}if(bad)Qb;hi=d;}if(hi==c)Q1;ml[c]=mr[c]=n;
J(G i=c-1;i>a;--i){ml[i]=Z(ml[i+1],lm(i+1));mr[i]=Z(mr[i+1],rm(i+1));}G lim=n;
G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];J(G b=a+1;b<=Z(c-1,a+widthChord);++b){
lim=Z(lim,rm(b));if(!lim)Qb;J(G y:(D>0?V[node(b)].suc:V[node(b)].Jq)){G t=Qs(ix[y]);if(t<=c)umax=Qt(umax,t);}
if(umax>b)Q1;G Qq=Z({hi,b+lim,b+len+mr[b]});J(G d=Qt(c+1,b+len-ml[b]);d<=Qq;++d){
if(b==a+1&&d==c+1)Q1;++chordPairs;rpairs+=Jr!=nullptr;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];
G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py);if(Qf.c+dc>B)Q1;G m=Qm(b,d),t=Qm(d,b);
G Jk=Z(Z(v,w),Z(m,t));if(Jk< -Z6::S/2)Q1;
Y z=v+w+m+t-Qm(a,a)-Qm(b,b)-Qm(c,c)-Qm(d,d)-f.Ke*dc-f.beta*Qt(-250000,Z(Jk,0))+f.temp*jitter();
if(Jr){++rok;z-=Z6::toll[0]*ES;}
if(f.J9&&z>f.J2-f.Zf)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.J2){
f.Z8=f.Xf;f.X0=f.Qe;f.Js=f.J2;f.J2=z;won=Qa;
if(D>0){f.Xf.a=a;f.Xf.b=b;f.Xf.c=c;f.Xf.d=d;}Qd{f.Xf.a=n-d;f.Xf.b=n-c;f.Xf.c=n-b;f.Xf.d=n-a;}
G where=Jk==v?a:Jk==w?a+d-b:Jk==m?d:a+d-c;f.Qe=D>0?where:n-where;}}}}if(Jr&&won)++rhits;X won;}
Q2 Kd {Y out[N],in[N],err=0;ll samples=0,refreshed=0;Qo Note{G x,y,w;Y Qc;};Note notes[128];
G Q4=0,every=2100,X2=0;G prior[N][N],blend=1;Y rho=.039,Jn=.1,debt=.25,ridge=.03;Q7 init(){
J(G i=0;i<=n;++i)Jz(prior[i],W[i],Jj W[i]);}Q7 sample(G k,Y Qc){G x=Qf.a[k],y=Qf.a[k+1];
notes[Q4++]={x,y,prior[x][y],Qc};}Q7 finish(Q6 truncated){Y Zb=notes[Q4-1].Qc;
J(G i=Q4-1;i>=0;--i){Qk [x,y,w,Qc]=notes[i];if(i+1<Q4||!truncated){Y gap=(Zb-Qc)*Qm;
Y estimate=(-w+out[x]+in[y]);if(estimate>Jn*ES){Y e=Jd(gap-estimate,-ES,ES);++samples;err+=abs(e);
out[x]=Jd((1.-rho*ridge)*out[x]+rho*e,-debt*ES,debt*ES);in[y]=Jd((1.-rho*ridge)*in[y]+rho*e,-debt*ES,debt*ES);}}
Zb=Qt(Zb,Qc);}Q4=0;}Q7 sync(){if(steps-X2<every)X;++refreshed;X2=steps;
G x[N],y[N];J(G i=0;i<=n;++i)x[i]=G(out[i]),y[i]=G(in[i]);
J(G i=0;i<=n;++i)J(G j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
G* p=Qf.a;J(G i=0;i<=n;++i)Ka[p[i]]=W[p[i]][p[i+1]];}}Q2 Flux {Qg G CAP=4096,ITEM=CAP*4,HASH=8192;
Jx U=uint64_t;Qo Zr{U a[8]{};Q7 set(G i){a[i>>6]|=U(1)<<(i&63);}Q7 del(G i){a[i>>6]&=~(U(1)<<(i&63));}
Q6 has(G i)Q8{X (a[i>>6]>>(i&63))&1;}Q6 Xo(Q8 Zr& b)Q8{
U v=0;J(G j=0;j<8;++j)v|=a[j]&b.a[j];X v!=0;}};Qo Xb{Zr J0,Zh;U Jq[16],Ja;G d,Xx,alt;
Q6 anchor;};Qo Label{ll dc;Y X8;float X3;G Ji,group,k,Qe;};Xb GA[CAP],GB[CAP];
Label Kb[ITEM],Jt[CAP];G links[N][CAP],Qs[HASH],Xy,groups;Zr Xq[N],Jb[N],due[N],cand[N];
G succ[N][N],cnt[N];U K5[N],op[N],K4[64][256];
Y w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q6 rev;
G rounds=7,sequence=0;Y Xz=0,freedom=89;Y Ze=0.,late=.862;G beam=640,radius=120,J1=12,preserve=1;
Q3 G rk(G x){X rev&&x?n+1-x:x;}ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;Y tangent,gain;
Z7 Zc;G atB[N],rankB[N],preB[N],sucB[N];Q6 weighted=Q0;Y share=.285,Z5=0.,bval[N];Q7 X0(){
Z5=0.;J(G t=1;t<=n;++t){G x=Zc.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;J(G i=0;i<=n;++i){Y v=Qt(mean,w[i][sucB[i]]);bval[i]=v;Z5+=share*(v-arc[i]);}}
Q3 Y credit(G k,Q8 Zr& r){G x=sucB[k];Y a=k==n||r.has(k+1)?arc[k]:mean;
Y b=!x||r.has(x)?bval[k]:mean;X a+share*(b-a);}Q3 G diffB(Q8 Xb& z,G t,G k){
X z.alt+z.J0.has(atB[t])-(rankB[k]<=t);}Q7 Zn(){G* p=Qf.a;
Xb& Xg=GA[0];Xg={};Xg.anchor=Qa;Xg.Xx=0;Jt[0]={0,0.,0.f,0,0,0,-1};groups=1;
Y q=.000002*Qt(Qf.g,1);coef=Qt(Qf.g,1)*invB;mean=0.;U x=1399123439;J(G i=0;i<=n;++i){
Jb[i]={};due[i]={};Xq[i]={};cand[i]={};cnt[i]=0;G u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;K5[i]=x;J(G j=0;j<=n;++j){
G v=p[rk(j)];G r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*Qm*r)-q*r;
if(w[i][j]>=ES*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}mean=mean/(n+1)+impair*ES;X0();
J(G i=1;i<=n;++i){G u=p[rk(i)];Q8 Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);Jb[Qt(rev?n+1-h.r:h.l,i-radius)].set(i);Q8 Qk& pred=rev?h.suc:h.Jq;
if(pred.empty())Xg.Zh.set(i);J(G v:pred){G j=rk(ix[v]);if(!Xq[i].has(j)){Xq[i].set(j);succ[j][cnt[j]++]=i;}}
Xg.J0.set(i);Xg.Ja^=K5[i];}Jt[0].X8=Z5-credit(0,Xg.J0);
J(G t=2;t<=n;++t)J(G q=0;q<8;++q)Jb[t].a[q]|=Jb[t-1].a[q];
U Jl=0;J(G j=1;j<=n;++j){if(!(j&31))Xg.Jq[j/32]=Jl;Jl+=op[j];}J(G j=0;j<=n/8;++j)J(G k=1;k<256;++k){
G i=j*8+__builtin_ctz(k);K4[j][k]=K4[j][k&(k-1)]+(i<=n?op[i]:0);}}Q3 U J5(Q8 Xb& g,G k){
G i=k>>5,b=i*4;Xh r=Xh(g.J0.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
X g.Jq[i]+K4[b][r&255]+K4[b+1][(r>>8)&255]+K4[b+2][(r>>16)&255]+K4[b+3][r>>24];}Q2 Fare {
Y share=.41,Jh=1.25;float Zb[N][N];Q7 init(){J(G i=1;i<=n;++i){G x=Qf.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;
ll Qv=0;J(G t=n;t>=i;--t){if(t<r&&!Xq[t+1].has(i)){
Qv+=ll(G(op[i]))*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qv=Qt(Qv,0LL);}Qd Qv=0;
Zb[t][i]=float(share*Z(Jh*ES,coef*Qv));}}}Q3 Y subtotal(Q8 Xb& g,G t,G Zx){
if(Zx>t)X 0.;Y q=0.;J(G i=Zx>>6;i<=(t>>6);++i){U Jc=g.J0.a[i];if(i==t>>6)Jc&=~U(0)>>(63-(t&63));
Q5(Jc){q+=Zb[t][64*i+__builtin_ctzll(Jc)];Jc&=Jc-1;}}X q;}}Q3 float trim(){
if(Xy<=beam)X -1e30f;
Zg(Kb,Kb+beam,Kb+Xy,[](Q8 Label& a,Q8 Label& b){X a.X3>b.X3;});Xy=beam;
X Kb[beam].X3;}Q6 optimize(Y Qq){Y old=Qr;Zn();Fare::init();Xb* J9=GA,*Qe=GB;
J(G t=1;t<=n;++t){if(Jy()>=Qq)X Q0;Xy=0;float Zi=-1e30f;J(G g=0;g<groups;++g){
if(!(g&255)&&Jy()>=Qq)X Q0;Xb& z=J9[g];++scans;G f=0,Qu=0;J(G i=0;i<8;++i){
U Jc=z.J0.a[i];if(!f&&Jc)f=i*64+__builtin_ctzll(Jc);U d=Jc&due[t].a[i];if(d){
if(Qu||(d&(d-1))){Qu=-1;Qb;}Qu=i*64+__builtin_ctzll(d);}}if(Qu<0)Q1;
if(t-f>radius){if(Qu&&Qu!=f)Q1;Qu=f;}Y fare=Fare::subtotal(z,t,f);G d=z.d+z.J0.has(t);
Qk add=[&](G k){++trials;G nd=d-(k<=t),bd=diffB(z,t,k);if(Z(nd,bd)>J1)X;U a=J5(z,k);
ll diff=ll(G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32);Y X8=-1e100;G sel=-1;
J(G h=z.Xx;h>=0;h=Jt[h].Qe){++joined;Y r=Jt[h].X8+w[Jt[h].k][k];if(r>X8)X8=r,sel=h;}X8-=coef*diff;
if(z.J0.has(k-1))X8+=(1.-share)*(mean-arc[k-1]);G b=preB[k];if(z.J0.has(b))X8+=share*(mean-bval[b]);
if(t==n)X8+=w[k][0]-credit(k,z.J0);Y env=weighted?nd+share*(bd-nd):Y(Z(nd,bd));
float Z2=X8+fare-(k<=t?Fare::Zb[t][k]:0.f)+ES*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))Z2=1e30f;if(Z2<Zi)X;
Kb[Xy++]={Jt[sel].dc+diff,X8,Z2,sel,g,k,nd};if(Xy==ITEM)Zi=trim();};if(Qu){
if(z.Zh.has(Qu)&&Jb[t].has(Qu))add(Qu);}Qd{J(G i=0;i<8;++i){
U Jc=z.Zh.a[i]&Jb[t].a[i];if(!Jc)Q1;if(gate>-9.){U can=0;
J(G h=z.Xx;h>=0;h=Jt[h].Qe)can|=cand[Jt[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);Jc&=can;}
Q5(Jc){G k=i*64+__builtin_ctzll(Jc);Jc&=Jc-1;add(k);}}}}if(!Xy)X Q0;trim();survive+=Xy;
if(t==n)Qb;Xp(Qs,0,Jj Qs);groups=0;J(G h=0;h<Xy;++h){Qk u=Kb[h];G k=u.k;
links[t][h]=(u.Ji<<9)+k;Q8 Xb& z=J9[u.group];Zr r=z.J0;r.del(k);
U Ja=z.Ja^K5[k];G K9=Ja&(HASH-1);Q5(Qs[K9]){Qk& old=Qe[Qs[K9]-1];
if(old.Ja==Ja&&!memcmp(&old.J0,&r,Jj r))Qb;K9=(K9+1)&(HASH-1);}if(!Qs[K9]){
Xb& y=Qe[groups];Qs[K9]=++groups;y=z;y.Ja=Ja;y.J0=r;y.alt=diffB(z,t,k);
y.d=u.Qe;y.Xx=-1;y.anchor=!y.d;y.Zh.del(k);J(G i=0;i<cnt[k];++i){
G v=succ[k][i];if(!r.Xo(Xq[v]))y.Zh.set(v);}J(G i=(k>>5)+1;i<=n/32;++i)y.Jq[i]-=op[k];}
Xb& y=Qe[Qs[K9]-1];u.Qe=y.Xx;y.Xx=h;u.X8-=credit(k,r);Jt[h]=u;}K2(J9,Qe);}
++completed;tangent=-1e90;G at=-1;
J(G i=0;i<Xy;++i)if(Kb[i].X8>tangent&&Qf.c+Kb[i].dc<=B)tangent=Kb[i].X8,at=i;if(at<0)X Q0;
Z7 Jw=Qf;Jw.a[rk(n)]=Qf.a[rk(Kb[at].k)];
J(G i=n-1,h=Kb[at].Ji;i;--i){G z=links[i][h];Jw.a[rk(i)]=Qf.a[rk(z&511)];h=z>>9;}Jw.Xc();
if(Jw.Qc()>Qr+1e-14){++wins;Qv=Jw;Qr=Jw.Qc();gain+=100.*(exp(Qr)-exp(old))/(Q+100000*(n-1));
}X Qa;}Q6 recorded=Q0;Q7 capture(Y J7){if(!recorded&&J7>=.25){Zc=Qv;recorded=Qa;}}
Q7 final(Y Qq){Y Ju=Jy();if(Ju+.004>=Qq)X;Qf=Qv;Jv();Xz=0.;if(!recorded)Zc=Qf;
J(G i=1;i<=n;++i){G x=Qf.a[i];Xz+=Z(i-le(x),120)+Z(ri(x)-i,120);}Xz*=.5/n;if(Xz>freedom)X;
Y Zd=Ju+(Qq-Ju)*(Xz>53?.55:.92);Y factor=sqrt(480./n)*Jd(sqrt((Zd-Ju)/.49),.25,1.1);
G Xd=Jd(G(beam*factor),64,1800),miss=0;Y pace=0.;J(G i=0;i<rounds;++i){Y a=Jy(),Qz=Zd-a;
if(Qz<.004||miss>=3)Qb;rev=(i+sequence)&1;Qf=Qv;Jv();weighted=i>=3;beam=Xd;if(i>=2){
beam=Jd(G(Xd*(.72+uni()*.93)),64,2048);radius=43+Xa(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(Qz<pace*74)Qb;
beam=Z(beam,G(Z(3000.,Qz*.82/pace)));}Y mark=Qr;if(!optimize(Zd))Qb;Y speed=(Jy()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(Qr>mark+1e-14)miss=0;Qd ++miss;}Ze+=Jy()-Ju;}}Q2 Site{
Y Qc[N],avg;Y bonus(G t){X Jd(.83*Qc[t],-.65*ES,.65*ES);}Q7 note(G t,Y Qe){
Y y=Qt(0.,Qe)-Qt(0,-W[Qf.a[t]][Qf.a[t+1]]);Y a=Jd(y,-2.*ES,2.*ES);avg+=.0017*(a-avg);
Qc[t]+=.116*(a-avg-Qc[t]);}}Q2 Rcs{G mode=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;
ll offered,rewound,won,descended;Qo Pending{Move Z0,other;G K0,Xd,Q4;Y X9,alt;Q6 valid;
Q7 reverse(Z6::Book& book){book.undo(Xd);G a=Z0.a,b=Z0.b,c=Z0.c,d=Z0.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();J(G i:{a,b,c,d})Ka[Qf.a[i]]=W[Qf.a[i]][Qf.a[i+1]];--Kd::Q4;}
};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y K8=.47,tmax=.59,targetEnd=.024,cut=.32;
Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q2 Cup {
Qg G K=4;G X7[N],Jn[N],J3,nxt[N],X5[N][N],Zu[N];G q,task[K][N],Qy[K];Q6 Xv(G i){
J(G k=0;k<Zu[i];++k){G j=X5[i][k];if(Jn[j]==J3)Q1;if(!X7[j]){X7[j]=i;X Qa;}}
J(G k=0;k<Zu[i];++k){G j=X5[i][k];if(Jn[j]==J3)Q1;
Jn[j]=J3;if(Xv(X7[j])){X7[j]=i;X Qa;}}X Q0;}Q6 cover(Q6){J(G i=1;i<=n;++i){
X7[i]=nxt[i]=Zu[i]=0;J(G j=i+1;j<=n;++j){
G x=Qf.a[i],y=Qf.a[j];if(Za[x][y]||V[x].r<=V[y].l)X5[i][Zu[i]++]=j;}}J(G i=n;i;--i){++J3;Xv(i);}
q=0;J(G i=1;i<=n;++i)if(X7[i])nxt[X7[i]]=i;Qd ++q;if(q>K||q<2)X Q0;q=0;
J(G i=1;i<=n;++i)if(!X7[i]){Qy[q]=0;J(G j=i;j;j=nxt[j])task[q][++Qy[q]]=Qf.a[j];++q;}X Qa;}}
Q2 Loom {Jx Byte=Xh char;Qg Y neg=-1e90;Qg G Jh=80000000;
G d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];G dep[4][4][N],Jg[4][N],finish[4][N],beg[N],L[N],H[N];
G bot[N][N],Kc[N][N],J3[N][N],rank0[N],Qz[4][4][N],Jf[4][4][N];Qo Arena{G r=0,m=0,c=0;
unique_ptr<Y[]> buf;unique_ptr<G[]> addr;unique_ptr<Byte[]> trace;Q7 reserve(G a,G b,G t){
if(r<a)buf.Jv(),buf.Jv(new Y[r=a]);if(m<b)addr.Jv(),addr.Jv(new G[m=b]);
if(c<t)trace.Jv(),trace.Jv(new Byte[c=t]);}} arena;Y a[N][N],b[N][N],z[N][N],w[N][N],co;G why,J8,rows,Ze;
Q3 Y fee(G i,G k,G y){X co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}
Q7 setup(G rad){G id[]={0,1,2,3};
J(G i=0;i<Cup::q;++i)J(G j=0;j<i;++j)if(Cup::Qy[id[i]]>Cup::Qy[id[j]])K2(id[i],id[j]);J(G i=0;i<4;++i){
d[i]=i<Cup::q?Cup::Qy[id[i]]:0;J(G u=1;u<=d[i];++u){G y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;
O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}J(G i=0;i<4;++i){J(G u=1;u<=d[i];++u){G y=x[i][u];
lo[i][u]=Qt(V[y].l,lo[i][u-1]+1);J(G j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];
J(G p:V[y].Jq)dep[i][ch[p]][u]=Qt(dep[i][ch[p]][u],r[p]);}hi[i][d[i]]=n;
J(G u=d[i];u;--u)hi[i][u-1]=Z(V[x[i][u]].r,hi[i][u])-1;}G m=0;J(G i=1;i<=n;++i){G y=Qf.a[i];rank0[y]=i;
if(ch[y])beg[++m]=i;}beg[m+1]=n+1;J(G j=1;j<4;++j){G k=0;J(G u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=Qt(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=Z(hi[j][u],rank0[x[j][u+rad+1]]-1);
Q5(k<d[0]&&dep[0][j][k+1]<=u)++k;Jg[j][u]=dep[j][0][u];finish[j][u]=k;}}
J(G i=1;i<4;++i)J(G j=1;j<4;++j)if(i!=j){G a=0,b=0;J(G u=0;u<=d[i];++u){
Q5(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
Qz[i][j][u]=a;Jf[i][j][u]=b;}}G l=0,h=0;J(G i=0;i<=m;++i){Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qt(l,beg[Qt(0,i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}
Y g=Qt(1,Qf.g);co=g*invB;Qk Je=[&](G u,G v){X E[u][v].g-.000002*g*E[u][v].e;};J(G v=1;v<=n;++v){
Y Xd=Je(x[ch[v]][r[v]-1],v);J(G u=0;u<=n;++u)w[u][v]=Je(u,v)-Xd;}
J(G u=0;u<=n;++u)J(G k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
Jx D2 [[gnu::vector_size(16)]]=Y;Jx I2 [[gnu::vector_size(16)]]=long long;
Q3 D2 load(Q8 Y *p){D2 v;Jz(&v,p,16);X v;}
Q3 I2 readTag(Q8 ll *p){I2 v;Jz(&v,p,16);X v;}Q3 Q7 store(Q7 *p,Q8 Qk &v){Jz(p,&v,16);}
Q3 D2 mx(D2 x,D2 y){X x>y?x:y;}Y solve(G rad,Z7& out,Y Qq){J8=rows=Ze=why=0;
if(!Cup::cover(Q0)||Cup::q>4){why=2;X neg;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;
arena.reserve(4*sz,A*B*C,Z(Jh,A*sz));
Y *buf=arena.buf.get();G *addr=arena.addr.get();Byte *trace=arena.trace.get();Xp(J3,-1,Jj J3);
G v[4]={},step[]={0,0,C,1};J(G &u=v[1];u<A;++u)
J(G v2=Qz[1][2][u];v2<=Jf[1][2][u];++v2){v[2]=v2;
J(G v3=Qt(Qz[1][3][u],Qz[2][3][v2]),e=Z(Jf[1][3][u],Jf[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&Jy()>=Qq){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;J(G i=1;i<4;++i){
G j=v[i];l=Qt(l,Qt(Jg[i][j],lo[i][j]-h));p=Z(p,Z(finish[i][j],hi[i][j]-h));}if(l>p)Q1;
if(J8+p-l+1>Jh){why=3;X neg;}addr[u*B*C+id]=J8-l;Byte *path=trace+J8;
J8+=p-l+1;ll tag[N];Xp(tag+l,0,(p-l+1)*Jj(ll));Y *dst=buf+id*K;G X2[]={0,x[1][u],x[2][v2],x[3][v3]};
J(G i=1;i<4;++i){Y *row=dst+i*sz;if(!v[i]){Xn(row+l,row+p+1,neg);if(!h)row[0]=0;Q1;}
G j=v2-(i==2),k=v3-(i==3);if(J3[j][k]!=u-(i==1)){Xn(row+l,row+p+1,neg);Q1;}
G ll=Qt(l,bot[j][k]),rr=Z(p,Kc[j][k]);if(ll>rr){Xn(row+l,row+p+1,neg);Q1;}
Xn(row+l,row+ll,neg);Xn(row+rr+1,row+p+1,neg);G y=X2[i];Y f=0;J(G c=1;c<i;++c)f+=fee(c,v[c],y);
Y d1=i==1?0:w[X2[1]][y],d2=i==2?0:w[X2[2]][y],d3=i==3?0:w[X2[3]][y];Y *src=dst-step[i]*K;G k0=ll;
J(;k0<rr;k0+=2){G k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}J(G k=k0;k<=rr;++k){
Y e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Y p0=Qt(e0,e1),p1=Qt(e2,e3);
G t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=Qt(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];J(G k=l+1;k<=p;++k){
Y e0=dst[k-1],e1=dst[sz+k-1]+b[X2[1]][k],e2=dst[2*sz+k-1]+b[X2[2]][k],e3=dst[3*sz+k-1]+b[X2[3]][k];
Y p0=Qt(e0,e1),p1=Qt(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));dst[k]=Qt(p0,p1);}
++Ze;J3[v2][v3]=u;bot[v2][v3]=l;Kc[v2][v3]=p;}}Y Qv=neg;G h=-1;
J(G i=0;i<4;++i)if(buf[(i+1)*sz-1]>Qv)Qv=buf[(i+1)*sz-1],h=i;if(h<0){why=4;X neg;}
J(G i=0;i<4;++i)v[i]=d[i];out=Qf;J(G t=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
G Ji=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=Ji;}out.Xc();
Y g=Qt(1,Qf.g),real=out.g-Qf.g-co*(out.c-Qf.c)-g*.000002*(out.e-Qf.e);X real;}}Q2 Loom {
G radius=8,passes,wins,all;Y spent,saved;Q6 small(){G stack[4],c=0;J(G i=1;i<=n;++i){G x=Qv.a[i],j=0;
J(;j<c;++j){G z=stack[j];if(Za[z][x]||V[z].r<=V[x].l)Qb;}if(j==c){if(c==4)X Q0;stack[c++]=x;}}X Qa;}
Q7 run(Y Qq){Y Jg=Jy();if(Jg+.01>=Qq||!small())X;Qf=Qv;if(!Cup::cover(Q0))X;
G J8=1;J(G i=0;i<Cup::q;++i)J8*=Cup::Qy[i]+1;G rad=J8<(Qq-Jg)*25.e6?n:Z(n,radius);G miss=0;
J(G i=0;i<20&&miss<2&&Jy()+.005<Qq;++i){Z7 out;Y gain=solve(rad,out,Qq-.003);if(why)Qb;
++passes;all+=rad==n;if(gain>1.e-8&&out.c<=B&&out.Qc()>Qr+1.e-13){Y old=Qr;Qf=out;X4();++wins;miss=0;
saved+=100.*(exp(Qr)-exp(old))/(Q+100000.*(n-1));}Qd{if(rad==n)Qb;rad=Z(n,rad*2);++miss;}}spent=Jy()-Jg;}}
Q2 Cal{G L[N],R[N],cl[N],seq[N][N],len[N],q,nx[N];Y K6[N][N],Z3[N][N],same[N],logw[N][N],match[N][N];
Q7 setup(){q=0;Cup::cover(Q0);J(G i=1;i<=n;++i)if(!Cup::X7[i]){G k=0;J(G j=i;j;j=Cup::nxt[j]){
G x=Qf.a[j];seq[q][k++]=x;cl[x]=q;}len[q]=k;G l=0,r=n+1;
J(G j=0;j<k;++j){G x=seq[q][j];L[x]=l=Qt(l+1,V[x].l);nx[x]=j+1==k?0:seq[q][j+1];}
J(G j=k-1;j>=0;--j){G x=seq[q][j];R[x]=r=Z(r-1,V[x].r);}++q;}}Q7 project(){J(G c=0;c<q;++c){
J(G i=0;i<len[c];++i){G x=seq[c][i],y=i?seq[c][i-1]:0;Y z=i?0:1,Jl=0;G j=L[y];J(G t=L[x];t<=R[x];++t){
if(y)Q5(j<t&&j<=R[y])z+=Z3[y][j++];Jl+=(Z3[x][t]=K6[x][t]*Qt(1.e-145,z));}Y inv=1./Jl;
J(G t=L[x];t<=R[x];++t)Z3[x][t]*=inv;}Y a[N],b[N],*source=a,*X5=b;G y=0;J(G i=len[c]-1;i>=0;--i){
G x=seq[c][i],j=R[y];Y z=y?0:1,v=0,Jl=0,w=0;J(G t=R[x];t>=L[x];--t){if(y)Q5(j>t&&j>=L[y])z+=source[j--];
if(y&&t+1>=L[y]&&t+1<=R[y])v+=Z3[x][t]*source[t+1];Jl+=(Z3[x][t]*=Qt(1.e-145,z));
w+=(X5[t]=K6[x][t]*Qt(1.e-145,z));}same[x]=v/Jl;v=1./Jl;Y inv=1./w;
J(G t=L[x];t<=R[x];++t)Z3[x][t]*=v,X5[t]*=inv;y=x;K2(source,X5);}}}Q7 combine(){
J(G i=1;i<=n;++i)J(G k=0;k<topK[i];++k){G j=nbr[i][k],a=Qt(L[i],L[j]-1),b=Z(R[i],R[j]-1);Y s=0.;
if(cl[i]==cl[j])s=nx[i]==j?same[i]:0;Qd J(G t=a;t<=b;++t)s+=Z3[i][t]*Z3[j][t+1];match[i][j]=s;}}Q7 fit(){
Qg Y mass=2.,rate=.8,Xe=.5;Qg G rounds=8;Y pay[N]={},O[N],P[N],s[N],o=0,p=0;
J(G x=1;x<=n;++x)o+=V[x].o,p+=V[x].p;J(G t=1;t<=n;++t){O[t]=o/n;P[t]=p/n;}Y Ke=mass*Qm*invB/ES;
J(G step=0;step<rounds;++step){Y u=0,v=0,so[N],sp[N];J(G t=1;t<=n;++t){
so[t]=Ke*(u+.5*O[t]);sp[t]=Ke*(v+.5*P[t]);u+=O[t];v+=P[t];}
J(G x=1;x<=n;++x)J(G t=L[x];t<=R[x];++t)logw[x][t]=sp[t]*V[x].o-so[t]*V[x].p-pay[t];
if(step&&Xe>0)J(G x=1;x<=n;++x)J(G y:V[x].suc)if(cl[x]!=cl[y]){Y a=0,b=0;G j=L[x];
J(G t=L[y];t<=R[y]&&t<=R[x];++t){Q5(j<t&&j<=R[x])a+=Z3[x][j++];logw[y][t]+=Xe*log(Qt(.0001,a));}j=R[y];
J(G t=R[x];t>=L[x]&&t>=L[y];--t){Q5(j>t&&j>=L[y])b+=Z3[y][j--];logw[x][t]+=Xe*log(Qt(.0001,b));}}
J(G x=1;x<=n;++x){Y hi=*max_element(logw[x]+L[x],logw[x]+R[x]+1);
J(G t=L[x];t<=R[x];++t)K6[x][t]=exp(Qt(-24.,logw[x][t]-hi));}project();Xn(s+1,s+n+1,0.);
Xn(O+1,O+n+1,0.),Xn(P+1,P+n+1,0.);J(G x=1;x<=n;++x)J(G t=L[x];t<=R[x];++t){s[t]+=Z3[x][t];
O[t]+=V[x].o*Z3[x][t],P[t]+=V[x].p*Z3[x][t];}J(G t=1;t<=n;++t){pay[t]+=rate*log(Qt(1.e-8,s[t]));}}combine();}}
Q2 Signal{Qg Y gauge=.8,temp=.215;Y P[N][N],U[N],V0[N],u[N],v[N];Q7 calibrate(){
Cal::setup();Cal::fit();Y T=ES*temp;J(G i=0;i<=n;++i)J(G j=0;j<=n;++j){Y p=0;if(i&&j)p=Cal::match[i][j];
if(!i&&j&&Cal::L[j]==1)p=Cal::Z3[j][1];if(i&&!j&&Cal::R[i]==n)p=Cal::Z3[i][n];
Y lift=Jd(log(Qt(Y(n)*p,1e-14)),-3.,3.);if(p>0&&i!=j)P[i][j]=exp(Jd((W[i][j]/ES+.26*lift)/temp,-50.,25.));}
J(G i=0;i<=n;++i)U[i]=V0[i]=1.;J(G pass=0;pass<7&&gauge;++pass){Xn(u,u+n+1,0.);Xn(v,v+n+1,0.);
J(G i=0;i<=n;++i)J(G j=0;j<=n;++j){Y z=P[i][j]*U[i]*V0[j];u[i]+=z;v[j]+=z;}J(G i=0;i<=n;++i){
U[i]/=sqrt(Qt(1.e-16,u[i]));V0[i]/=sqrt(Qt(1.e-16,v[i]));}}Y a=0,b=0;
J(G i=0;i<=n;++i)a+=(u[i]=log(U[i])*T),b+=(v[i]=log(V0[i])*T);a/=n+1;b/=n+1;J(G i=0;i<=n;++i)J(G j=0;j<=n;++j){
G Qm=lround(gauge*Jd(u[i]-a,-.75*ES,.75*ES))+lround(gauge*Jd(v[j]-b,-.75*ES,.75*ES));W[i][j]+=Qm;}}}
Q7 chained(Y Qq){if(Jy()>=Qq)X;Qf=Qv;Jv();initW();if(Jy()+1<Qq)Signal::calibrate();Kd::init();
J(G i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
Y Jg=Jy(),blockT=heat*ES;J(G i=0;i<=n;++i)Ka[Qf.a[i]]=W[Qf.a[i]][Qf.a[i+1]];G accepted=0,attempt=0;
ll improves=0,turn=0,stuck=0,same=0,J3=0;Y now=Jg;Q5(Qa){
if((chains&15)==0||Jm-J3>=250000){now=Jy();J3=Jm;}if(now>=Qq)X;
Y J7=(now-Jg)/(Qq-Jg);Flux::capture(J7);if(Flux::rounds&&J7>=Flux::late){
Z7 current=Qf;Y old=Qr;Loom::run(Qq);Flux::final(Qq);Qf=Qr>old+1e-12?Qv:current;Jv();
J(G i=0;i<=n;++i)Ka[Qf.a[i]]=W[Qf.a[i]][Qf.a[i+1]];Flux::rounds=0;now=Jy();if(now>=Qq)X;
J7=(now-Jg)/(Qq-Jg);}Repair r{};r.Qh=Xa(n+1);G tour=(ctrl&2)?Xa(tourMax):3;J(G j=0;j<tour;++j){
G d=Xa(n+1);Qk w=[](G k){X W[Qf.a[k]][Qf.a[k+1]];};if(w(d)<w(r.Qh))r.Qh=d;}++chains;G lo=n,hi=0;
G X6=(ctrl&2)?dmin+Xa(dband):4+Xa(14);Move trail[64];Z6::Book book;copy_n(Z6::quota,2,Z6::Zk);
Qk forbid=[&](G e){G x=Qf.a[e],y=Qf.a[e+1];G* p=&W[x][y];book.mark(*p,-Z6::S*(1+Z6::now));};
Y T=(ctrl&1)?blockT:ES*(heat*(1.-J7)+.006*J7);Z7 keep,origin=Qf;Y orig=Qf.Qc(),record=Qr;
Y kbest=-1e100;G J6=0;Rcs::Pending Ql{};Zs::Hold wait{},saved{};
Q6 K3=Q0,armed=Q0,had=Q0,waiting=Q0,contains=Q0;Q6 visited=Q0,pickedBackup=Q0;
J(G k=0;k<X6;++k){r.beta=(k+1==X6)?0.:wide+uni()*(wPeak-wide);
r.temp=ES*gumb*(1.-roll*J7)*uni();r.Ke=Qf.g*invB;Z6::now=k;r.Zn(wait,k+2<X6,k);r.scan();
if(k&&K1&&trail[k-1].b==trail[k-1].c&&Z6::Zk[0]&&Xa(100)<rescueProb){Qk p=&trail[k-1];
if(K1>1){Xe<1>(r,p);Xe<-1>(r,p);}Qd if(rng()&1)Xe<1>(r,p);Qd Xe<-1>(r,p);}
if(Xa(100)<probChord&&((rng()&1)?Xe<1>(r):Xe<-1>(r)))++chordWins;if(k)Site::note(r.Qh,r.J2);
if(Ql.valid){Jx Q2 Rcs;++offered;Y continuation=Ql.X9+Qt(0.,r.J2);
Q6 back=continuation+margin*ES<Ql.alt+Site::bonus(Ql.K0);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&J7>.42;if(back){
++rewound;Ql.reverse(book);wait=saved;K3=had;armed=waiting;--k;visited=Qa;
r.Xf=Ql.other;r.Qe=Ql.K0;r.J2=Ql.alt;r.Js=-1.e100;++Ql.Q4;}Ql.valid=Q0;}
if(r.J2< -1e10)Qb;Y J5=Qf.Qc();G oldSize=book.Ze;Z6::now=k;
saved=wait;had=K3;waiting=armed;K3|=armed;Move q=r.Xf;trail[k]=q;q.eval();forbid(q.a);forbid(q.b);forbid(q.d);
if(q.b!=q.c)forbid(q.c);lo=Z(lo,q.a);hi=Qt(hi,q.d);q.apply();++steps;
Qk update=[&](G i){G& w=W[Qf.a[i]][Qf.a[i+1]];book.post(w);Ka[Qf.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);X4();r.Qh=r.Qe;
if((Zs::mode&1)&&k+1<X6)armed=wait.apply(q,r.Qh);Y X8=Qf.Qc();Kd::sample(r.Qh,X8);
if(X8>kbest){keep=Qf;kbest=X8;J6=k+1;pickedBackup=visited;contains=K3;if(visited)++Rcs::won;}
if(Rcs::mode&&Ql.Q4<Rcs::maxBack&&r.J2-r.Js<Rcs::spread*ES&&k+1<X6){Y X9=(X8-J5)*Qm;
if(X9<r.Js-Rcs::trigger*ES){Ql.Z0=q;Ql.other=r.Z8;Ql.Xd=oldSize;Ql.X9=X9;
Ql.K0=r.X0;Ql.alt=r.Js-Rcs::faith*r.temp*3.;Ql.valid=Qa;}}
if((steps&63)==0||Jm-J3>=250000){now=Jy();J3=Jm;if(now>=Qq)Qb;}if(ctrl&4){
Y residual=(X8-orig)*Qm-Z(0,W[Qf.a[r.Qh]][Qf.a[r.Qh+1]]);
if((Zs::mode&4)&&k+1<X6)residual+=wait.rebate();if(residual<-(cut*ES+branchTax*T)&&!Ql.valid)Qb;}}book.undo();
if(Kd::Q4)Kd::finish(Kd::Q4>=X6);++attempt;if(J6&&kbest>orig+T/Qm*logt[rng()&65535]){Qf=keep;
if(kbest!=orig){++accepted;turn+=J6;}Qd ++same;
if(Qr>record){++improves;if(contains)++Zs::records;if(pickedBackup)++Rcs::descended;}}Qd{++stuck;Qf=origin;}
if((ctrl&1)&&attempt>=cperiod){Y X5=K8*pow(1.-J7,coolPow)+targetEnd;
blockT=Jd(blockT*exp(speed*(X5-Y(accepted)/attempt)),.004*ES,tmax*ES);accepted=attempt=0;}
if((ctrl&8)&&Qf.Qc()<Qr-24.*T/Qm){Qf=Qv;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)Jv();Qd Zo(lo+1,hi);
J(G i=lo;i<=hi;++i)Ka[Qf.a[i]]=W[Qf.a[i]][Qf.a[i+1]];}Kd::sync();}}Q2 Fray {Jx Q2 Flux;
G task[N],bound[N],slack[N],Zx[N][N],ht[CAP*8];ll must[N],passes,J8,arcs,trims;Zr by[N];
Qo Pick{ll Qc;U Ja;G Zc,k;} Qp[CAP*2];G cutoff(G t,Q8 Zr& J0){G d=t-1;J(;;){
G b=Zx[t][d],unselected=0;J(G i=0;i<8;++i)unselected+=__builtin_popcountll(J0.a[i]&by[b].a[i]);
G Q4=t-1-(b-slack[b])+unselected;if(Q4==slack[b])X b;if(Q4<0||Q4>=d)X 0;d=Q4;}}
Q6 solve(Y Qq,G Jh,Q6 Jp,ll Xw){++passes;Xb* J9=GA,*Qe=GB;Xb& Xg=J9[0];Xg={};
G X3[N],l[N],o[N],p[N],freq[N]={};J(G i=1;i<=n;++i){task[i]=i;
o[i]=Jp?V[i].p:V[i].o;p[i]=Jp?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](G x,G y){
G z=o[x]*p[y]-o[y]*p[x];X z?z<0:x<y;});J(G i=0;i<=n;++i){cnt[i]=0;Xq[i]={};Jb[i]={};by[i]={};}
U Jl=0,seed0=479811351;ll low=Cbase;op[0]=0;J(G i=1;i<=n;++i){G x=task[i];X3[x]=i;
bound[i]=Jp?n+1-V[x].l:V[x].r;l[i]=Jp?n+1-V[x].r:V[x].l;
++freq[bound[i]];Jb[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))Xg.Jq[i/32]=Jl;
op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Jl))*p[x];Jl+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
K5[i]=seed0;Xg.J0.set(i);Xg.Ja^=K5[i];}J(G i=1;i<=n;++i){G x=task[i];must[i]=0;J(G j=1;j<i;++j){
G y=task[j];if(bound[i]<=l[j]||(Jp?anc[x][y]:Za[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];Q8 Qk& Ji=Jp?V[x].suc:V[x].Jq;if(Ji.empty())Xg.Zh.set(i);
J(G y:Ji){G j=X3[y];if(!Xq[i].has(j)){Xq[i].set(j);succ[j][cnt[j]++]=i;}}
freq[i]+=freq[i-1];slack[i]=i-freq[i];J(G j=0;j<8;++j){Jb[i].a[j]|=Jb[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}
if(low>Xw)X Q0;J(G t=n;t;--t)J(G d=0;d<=n;++d)Zx[t][d]=slack[t]<=d?t:Zx[t+1][d];
J(G j=0;j<=n/8;++j)J(G k=1;k<256;++k){G i=j*8+__builtin_ctz(k);K4[j][k]=K4[j][k&(k-1)]+(i<=n?op[i]:0);}
G Q4=1,sz=8;Q5(sz<8*Jh)sz*=2;Jt[0].dc=low;J(G t=1;t<=n;++t){if(Jy()>=Qq)X Q0;
G num=0;ll Zi=Xw;Xp(ht,0,sz*Jj(G));Qk prune=[&](){++trims;
Zg(Qp,Qp+Jh,Qp+num,[](Q8 Pick& a,Q8 Pick& b){
X a.Qc==b.Qc?a.Ja<b.Ja:a.Qc<b.Qc;});Zi=Qp[Jh].Qc;num=Jh;Xp(ht,0,sz*Jj(G));
J(G j=0;j<num;++j){G u=Qp[j].Ja&(sz-1);Q5(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};J(G g=0;g<Q4;++g){
if(!(g&63)&&Jy()>=Qq)X Q0;Qk& z=J9[g];G b=cutoff(t,z.J0);++J8;J(G i=0;i<8;++i){
U Zz=z.Zh.a[i]&Jb[t].a[i]&by[b].a[i];Q5(Zz){G k=i*64+__builtin_ctzll(Zz);Zz&=Zz-1;++arcs;
U a=J5(z,k);ll Zf=ll(G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32)-must[k];
ll v=Jt[g].dc+Zf;if(v>Zi)Q1;U Ja=z.Ja^K5[k];G u=Ja&(sz-1);Q5(ht[u]){Qk& old=Qp[ht[u]-1];
if(old.Ja==Ja){Zr x=z.J0,y=J9[old.Zc].J0;x.del(k);y.del(old.k);if(!memcmp(&x,&y,Jj x))Qb;}
u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;Qp[num-1]={v,Ja,g,k};}
Qd if(v<Qp[ht[u]-1].Qc)Qp[ht[u]-1]={v,Ja,g,k};if(num==Jh*2)prune();}}}if(!num)X Q0;
if(num>Jh)prune();Q4=num;J(G j=0;j<num;++j){Qk u=Qp[j];G k=u.k;
links[t][j]=(u.Zc<<9)|k;Jt[j].dc=u.Qc;
Qk& y=Qe[j];y=J9[u.Zc];y.Ja=u.Ja;y.J0.del(k);y.Zh.del(k);J(G d=0;d<cnt[k];++d){
G v=succ[k][d];if(!y.J0.Xo(Xq[v]))y.Zh.set(v);}J(G d=(k>>5)+1;d<=n/32;++d)y.Jq[d]-=op[k];}
K2(J9,Qe);}Z7 q=Qf;J(G i=n,h=0;i;--i){G z=links[i][h];q.a[Jp?n+1-i:i]=task[z&511];h=z>>9;}
q.Xc();if(q.c!=Jt[0].dc||q.c>Xw)X Q0;Q6 Jn[N]={};J(G i=1;i<=n;++i){
G x=q.a[i];if(!x||x>n||Jn[x]||V[x].l>i||V[x].r<i)X Q0;J(G y:V[x].Jq)if(!Jn[y])X Q0;Jn[x]=Qa;}
Qf=q;X4();X Qa;}Q7 find(Y Qq){J(G Jh:{128,1024,4096})J(G r=0;r<2;++r){
if(Qn||Jy()>=Qq)X;solve(Qq,Jh,r,Jh==128?Q9.c:B);}}}Q2 Shore{Qg G W=36;
Qg ll inf=1LL<<60;G cnt,len[W],J4[W],id[W],x[W],save[W],o[2*N],p[2*N],take[W][N];
ll Je[2*N],f[2*N][2*N],dp[W][N],Qv,Xd;Y Qq;Q6 Zd;ll calls;Q7 go(G q,G b,ll X9){
if(Zd||X9>=Qv)X;if(!(++calls&31)&&Jy()>=Qq){Zd=Qa;X;}Xn(dp[0],dp[0]+b+1,inf);dp[0][0]=0;G h=0;
J(G j=0;j<q;++j){G i=id[j],a=J4[i];Xn(dp[j+1],dp[j+1]+b+1,inf);
J(G t=0;t<=Z(b,h);++t)J(G k=0;k<=Z(len[i],b-t);++k){ll z=dp[j][t]+Je[a+k];
if(z<dp[j+1][t+k])dp[j+1][t+k]=z,take[j][t+k]=k;}h+=len[i];}ll u=X9+dp[q][b];if(u>=Qv){X;}
J(G j=q-1,t=b;j>=0;--j){G i=id[j];x[i]=take[j][t];t-=x[i];}ll score=u,Zi=0;G r=0;J(G j=0;j<q;++j){
G i=id[j];ll penalty=0;J(G k=0;k<q;++k)if(j!=k){G y=id[k];ll a=f[J4[i]+x[i]][J4[y]+x[y]];
penalty+=a;if(j<k)score+=a;}if(penalty>Zi)Zi=penalty,r=j;}if(score<Qv){Qv=score;copy_n(x,cnt,save);}
if(!Zi)X;K2(id[r],id[q-1]);G v=id[q-1],k0=x[v],l=Qt(0,b-h+len[v]),z=Z(len[v],b);J(G k=k0;k<=z;++k){
x[v]=k;G y=J4[v]+k;ll c=Je[y]+X9;if(c<Qv){
J(G j=0;j<q-1;++j)J(G t=J4[id[j]];t<=J4[id[j]]+len[id[j]];++t)Je[t]+=f[y][t];go(q-1,b-k,c);
J(G j=0;j<q-1;++j)J(G t=J4[id[j]];t<=J4[id[j]]+len[id[j]];++t)Je[t]-=f[y][t];}if(Zd||Qv==u)Qb;
if(k==z&&l<k0){z=k0-1;k=l-1;l=k0;}}K2(id[r],id[q-1]);}
Q6 run(G q,G a[][N],G k[],Q8 Qj<G>& at,Z7& out,Y J1){G h=at.Qy(),g=h,O=0,P=0;
J(G j=1;j<h;++j)if(at[j]>at[j-1]+1){if(g<h)X Q0;g=j;
J(G t=at[j-1]+1;t<at[j];++t){Qk& z=V[out.a[t]];O+=z.o;P+=z.p;}}if(Jy()>=J1||q>=W)X Q0;G d=0;Xd=0;
J(G i=0;i<q;++i){J4[i]=d;len[i]=k[i];id[i]=i;o[d]=p[d]=0;J(G j=0;j<k[i];++j){Qk& z=V[a[i][j]];Xd+=ll(o[d])*z.p;
o[d+1]=o[d]+z.o;p[d+1]=p[d]+z.p;++d;}J(G j=J4[i];j<=d;++j)Je[j]=ll(o[j])*P+ll(p[d]-p[j])*O;++d;}
J(G i=0;i<q;++i)J(G j=0;j<i;++j){G l=J4[i],r=J4[j],L=l+k[i],R=r+k[j];
J(G u=l;u<=L;++u)J(G v=r;v<=R;++v)f[u][v]=u==l||v==r?0:Z(f[u-1][v]+ll(o[v])*(p[u]-p[u-1]),f[u][v-1]+ll(o[u])*(p[v]-p[v-1]));
J(G u=L;u>=l;--u)J(G v=R;v>=r;--v)f[v][u]=u==L||v==R?0:Z(f[v][u+1]+ll(o[u+1]-o[u])*(p[R]-p[v]),f[v+1][u]+ll(o[v+1]-o[v])*(p[L]-p[u]));
ll low=f[L][R];Xd+=low;J(G u=l;u<=L;++u)J(G v=r;v<=R;++v){
ll z=f[u][v]+f[v][u]+ll(o[u])*(p[R]-p[v])+ll(o[v])*(p[L]-p[u])-low;f[u][v]=f[v][u]=z;}}
Qq=J1;cnt=q;Qv=inf;Zd=Q0;go(q,g,0);if(Zd||Qv>=inf)X Q0;Xn(x,x+q,0);G t=0;
J(G Xs:{0,1})Q5(t<(Xs?h:g)){ll A=-1,B=1;G r=-1,X2=0;J(G i=0;i<q;++i){G u=J4[i]+x[i];
J(G j=x[i]+1;j<=(Xs?k[i]:save[i]);++j){G v=J4[i]+j;ll C=o[v]-o[u],D=p[v]-p[u];if(A<0||C*B<A*D)A=C,B=D,r=i,X2=j;}}
if(r<0)X Q0;Q5(x[r]<X2)out.a[at[t++]]=a[r][x[r]++];}X Qa;}}Q2 Peel {Jx Q2 Flux;
ll J8,arcs;G parts,Zw;Q6 inside(Q8 Z7& q){G Jn[N]={};J(G i=1;i<=n;++i){
G x=q.a[i];if(x<1||x>n||Jn[x]||V[x].l>i||V[x].r<i)X Q0;J(G y:V[x].Jq)if(!Jn[y])X Q0;Jn[x]=1;}
X Qa;}Q6 leaf(Q8 Qj<G>& p,Y Qq){G m=p.Qy();if(m<=1)X Qa;G X3[N],J5[N],Zt[N];
Zr all;J(G i=1;i<=n;++i)X3[Q9.a[i]]=i;J(G i:p)all.set(Q9.a[i]);U Ja=0,Xr=37499816439ULL;
J(G j=0;j<m;++j){G x=Q9.a[p[j]],l=V[x].l,r=V[x].r;Xq[x]={};
J(G y:V[x].Jq)if(all.has(y))Xq[x].set(y);Qd l=Qt(l,X3[y]+1);
J(G y:V[x].suc)if(!all.has(y))r=Z(r,X3[y]-1);J(G t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
Xr^=Xr<<13;Xr^=Xr>>7;Xr^=Xr<<17;K5[x]=Xr;Ja^=Xr;}G o=0,w=0;
J(G i=1;i<=n;++i)if(!all.has(Q9.a[i]))w+=V[Q9.a[i]].p;J(G i=1,t=0;i<=n;++i){G x=Q9.a[i];
if(all.has(x)){J5[t]=o;Zt[t++]=w;}Qd o+=V[x].o,w-=V[x].p;}G lanes[36][N],d[36],len[36],x[36]={},cols=0,T=1;{
Jx Q2 Cup;J(G i=1;i<=m;++i){X7[i]=nxt[i]=Zu[i]=0;G u=Q9.a[p[i-1]];J(G j=i+1;j<=m;++j){
G v=Q9.a[p[j-1]];if(Za[u][v]||V[u].r<=V[v].l)X5[i][Zu[i]++]=j;}}J(G i=m;i;--i){++J3;Xv(i);}
J(G i=1;i<=m;++i)if(X7[i])nxt[X7[i]]=i;J(G i=1;i<=m;++i)if(!X7[i]){if(cols==35){T=0;cols=36;Qb;}G k=0;
J(G j=i;j;j=nxt[j])lanes[cols][k++]=Q9.a[p[j-1]];if(T>6500000/(k+1))T=0;d[cols]=T;len[cols++]=k;T*=k+1;}}
Z7 q=Q9;if(cols<36&&Shore::run(cols,lanes,len,p,q,Z(Qq,Jy()+.016))&&inside(q)){}Qd if(T){Q8 ll inf=1LL<<61;
Qj<ll> Qm(T,inf);Qj<Xh char> hist(T);G t=0,h=0;Zr J0=all;Qm[0]=0;J(G z=0;z<T;++z){
if(!(z&2047)&&Jy()>=Qq)X Q0;if(z)J(G j=0;;++j){if(x[j]<len[j]){
G y=lanes[j][x[j]++];h+=V[y].o;J0.del(y);++t;Qb;}Q5(x[j]){G y=lanes[j][--x[j]];h-=V[y].o;J0.set(y);--t;}}
if(Qm[z]==inf||t==m)Q1;++J8;J(G j=0;j<cols;++j)if(x[j]<len[j]){G y=lanes[j][x[j]];
if(!cand[t].has(y)||J0.Xo(Xq[y]))Q1;++arcs;ll v=Qm[z]+ll(h+J5[t])*V[y].p+ll(Zt[t])*V[y].o;
if(v<Qm[z+d[j]])Qm[z+d[j]]=v,hist[z+d[j]]=j;}}if(Qm[T-1]==inf)X Q0;
J(G i=m,z=T-1;i;){G j=hist[z];q.a[p[--i]]=lanes[j][--x[j]];z-=d[j];}}Qd{
Qo Leaf{Zr J0;U Ja;ll Je;G Xx,from;};G H=1<<Z(m+1,19),Xd[N];Qj<G> J4(H),Xi;
Qj<Leaf> a(1),b;a[0]={all,Ja,0,0,0};J(G t=0;t<m;++t){G J3=(t+1)*H;b.clear();J(G j=0;j<G(a.Qy());++j){
if(!(++J8&127)&&Jy()>=Qq)X Q0;Qk& u=a[j];J(G z=0;z<8;++z){U Zz=u.J0.a[z]&cand[t].a[z];Q5(Zz){
G y=z*64+__builtin_ctzll(Zz);Zz&=Zz-1;if(u.J0.Xo(Xq[y]))Q1;++arcs;
ll Qc=u.Je+ll(u.Xx+J5[t])*V[y].p+ll(Zt[t])*V[y].o;Zr J0=u.J0;J0.del(y);U h=u.Ja^K5[y];
G K9=h&(H-1),Q4=0;Q5(J4[K9]>=J3){Qk& v=b[J4[K9]-J3];
if(v.Ja==h&&!memcmp(&v.J0,&J0,Jj J0))Qb;if(++Q4>168)X Q0;K9=(K9+1)&(H-1);}if(J4[K9]<J3){
if(G(b.Qy())==H/2)X Q0;J4[K9]=J3+b.Qy();b.Qi({J0,h,Qc,u.Xx+V[y].o,(j<<9)|y});}Qd{
Qk& v=b[J4[K9]-J3];if(Qc<v.Je)v.Je=Qc,v.from=(j<<9)|y;}}}}
if(b.empty()||b.Qy()+Xi.Qy()>(1<<23))X Q0;Xd[t]=Xi.Qy();J(Qk& v:b)Xi.Qi(v.from);
a.K2(b);}J(G i=m-1,k=0;i>=0;--i){G h=Xi[Xd[i]+k];q.a[p[i]]=h&511;k=h>>9;}}
q.Xc();if(!inside(q))X Q0;if(q.c<Q9.c){Qf=q;X4();}X Qa;}Q7 run(Y Qq){
Qj<Qj<G>> Z1(1);J(G i=1;i<=n;++i)Z1[0].Qi(i);Q5(!Z1.empty()&&Jy()<Qq){
Qk p=Xf(Z1.back());Z1.pop_back();G m=p.Qy(),a=0,b=0,Qv=0;J(G i=0;i<m;++i){G lo=n,hi=0;
J(G j=i;j<m;++j){Qk& v=V[Q9.a[p[j]]];lo=Z(lo,v.l);hi=Qt(hi,v.r);if(i&&lo<=p[i-1])Qb;
if(j+1<m&&hi>=p[j+1])Q1;G d=Z(j+1-i,m-j-1+i);if(d>Qv)Qv=d,a=i,b=j+1;}}if(Qv){
Z1.emplace_back(p.Ju()+a,p.Ju()+b);p.erase(p.Ju()+a,p.Ju()+b);Z1.Qi(Xf(p));}Qd{++parts;
J(G j=0;j<m;++j)cand[j]={};Zw+=leaf(p,Qq);}}}}Q2 Trim {G dropped=0;Q6 Zf(G x,G y){
X V[x].r<V[y].l||(Za[x]&anc[y]).any();}Q7 run(){J(G x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](G y){X Zf(x,y);});erase_if(V[x].Jq,[&](G y){X Zf(y,x);});}}}
Q2 Sweep {
Jx I=long long;
Q8 I BAD=1LL<<58,INF=1LL<<61;
G id[N],all[N],num,m,Qs[N],at[N],way[N],pa[N];
I h[N],u[N],v[N],L[N],R[N],a[N][N];
bitset<N> Jq[N];
Q6 edge(G x,G y){X !Jq[x][y]&&!Jq[y][x];}
I det(G x,G y){X I(V[x].o)*V[y].p-I(V[y].o)*V[x].p;}
Qj<G> cycle(G x,G y){
Qj<G> Qz,Jf;
J(;x;x=pa[x])Qz.Qi(x);
J(;y;y=pa[y])Jf.Qi(y);
G t=0;
Q5(Qz.Qy()&&Jf.Qy()&&Qz.back()==Jf.back()){
t=Qz.back();Qz.pop_back();Jf.pop_back();
}
Qz.Qi(t);
Q5(Jf.Qy()){Qz.Qi(Jf.back());Jf.pop_back();}
Q5(Qz.Qy()>4){
Q6 Zw=Q0;
J(G i=0;i<G(Qz.Qy())&&!Zw;i++)J(G j=i+2;j<G(Qz.Qy());j++){
if(!i&&j+1==G(Qz.Qy()))Q1;
G r=Qz[i],s=Qz[j];if(!edge(r,s))Q1;
if(h[r]-h[s]==det(r,s))Qz.erase(Qz.Ju()+i+1,Qz.Ju()+j);
Qd Qz=Qj<G>(Qz.Ju()+i,Qz.Ju()+j+1);
Zw=Qa;Qb;
}
if(!Zw)Qb;
}
X Qz;
}
Q6 field(G omit,Qj<G>& Zq){
m=0;
J(G i=1;i<=num;i++)if(all[i]!=omit)h[id[++m]=all[i]]=INF;
G q[N];
J(G i=1;i<=m;i++)if(h[id[i]]==INF){
G b=0,t=0,Xg=id[i];q[t++]=Xg;h[Xg]=pa[Xg]=0;
Q5(b<t){
G x=q[b++];
J(G j=1;j<=m;j++){
G y=id[j];if(!edge(x,y))Q1;
I hj=h[x]-det(x,y);
if(h[y]==INF)h[y]=hj,pa[y]=x,q[t++]=y;
Qd if(h[y]!=hj){
if(!omit)Zq=cycle(x,y);
X Q0;
}
}
}
}
X Qa;
}
Q7 Zn(){
num=0;I o=0,p=0;
J(G i=1;i<=n;i++){
G x=Q9.a[i];
if(V[x].l==V[x].r)p+=V[x].p;
}
J(G i=1;i<=n;i++){
G x=Q9.a[i];Jq[x]=anc[x];
J(G j=i-1;j>=1;j--){
G y=Q9.a[j];
if(Jq[x][y]||V[y].r<=V[x].l){Jq[x][y]=1;Jq[x]|=Jq[y];}
}
if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;Q1;}
all[++num]=x;Qs[num]=i;L[num]=o;R[num]=p;
}
}
Q7 column(G j,G t,G z){
Q6 Zt=j>=t;
G k=j+G(Zt);
I l=L[k]+(Zt?V[z].o:0),r=R[k]+(Zt?0:V[z].p);
J(G i=1;i<=m;i++){
G x=id[i];
a[i][j]=(Qs[k]<V[x].l||V[x].r<Qs[k]||(Zt?Jq[z][x]:Jq[x][z]))?
BAD:(m-j)*h[x]+l*V[x].p+r*V[x].o;
}
}
Q7 Xv(G i){
I d[N];fill_n(d,m+1,INF);Q6 Jn[N]={};
at[0]=i;G j=0;
do{
G x=at[j],Qe=0;I Qw=INF;Jn[j]=Qa;
J(G y=1;y<=m;y++)if(!Jn[y]){
I X8=a[x][y]-u[x]-v[y];
if(X8<d[y])d[y]=X8,way[y]=j;
if(d[y]<Qw||(d[y]==Qw&&!at[y]))Qw=d[y],Qe=y;
}
u[i]+=Qw;
J(G y=1;y<=m;y++){
if(Jn[y])u[at[y]]+=Qw,v[y]-=Qw;
Qd d[y]-=Qw;
}
j=Qe;
}Q5(at[j]);
do{G x=way[j];at[j]=at[x];j=x;}Q5(j);
}
Q6 emit(G z,G t,Y Qq){
Z7 Jw=Q9;
G J4[N]={},ix0[N]={},index[N]={};
if(z)Jw.a[Qs[t]]=z;
J(G j=1;j<=m;j++){
if(a[at[j]][j]==BAD)X Q0;
G x=id[at[j]];
Jw.a[Qs[j+(j>=t)]]=x;ix0[x]=j;index[x]=at[j];
}
J(G i=1;i<=n;i++)J4[Jw.a[i]]=i;
G cnt=0;
J(;;){
Q6 J6=Q0;
J(G i=1;i<=m;i++){
G x=id[i];
J(G y:V[x].suc)if(J4[x]>J4[y]){
G k=index[y],b=ix0[y],c=ix0[x];
if(!k||a[i][b]+a[k][c]!=a[i][c]+a[k][b])X Q0;
K2(Jw.a[J4[x]],Jw.a[J4[y]]);K2(J4[x],J4[y]);K2(at[b],at[c]);K2(ix0[x],ix0[y]);J6=Qa;
}
}
if(!J6)Qb;
if(!(++cnt&7)&&Jy()>=Qq)X Q0;
}
J(G i=1;i<=n;i++){
G x=Jw.a[i];
if(J4[x]!=i||i<V[x].l||i>V[x].r)X Q0;
J(G y:V[x].Jq)if(J4[y]>=i)X Q0;
}
Jw.Xc();Qf=Jw;X4();X Qa;
}
Q2 RankCut {
G row[N],nodes,dive,ways,leaves;
I zero,K8,Zx;
Q6 Jo;
Y Qq;
Q6 check(Q8 Z7& p){
Q6 Jn[N]={};
J(G j=1;j<=n;j++){
G x=p.a[j];if(x<1||x>n||Jn[x]||j<V[x].l||j>V[x].r)X Q0;
J(G y:V[x].Jq)if(!Jn[y])X Q0;
Jn[x]=Qa;
}
X Qa;
}
Qo Xu {
G l[N],r[N],col[N],J4[N];
I U[N],V0[N];
Q6 Zj(G i){
I d[N];fill_n(d,m+1,INF);Q6 Jn[N]={};
G j=0;col[0]=i;
do{
G x=col[j],Qe=0;I Qw=INF;Jn[j]=Qa;
J(G y=1;y<=m;y++)if(!Jn[y]){
if(l[x]<=y&&y<=r[x]){
I X8=a[x][y]-U[x]-V0[y];
if(X8<d[y])d[y]=X8,way[y]=j;
}
if(d[y]<Qw||(d[y]==Qw&&!col[y]))Qw=d[y],Qe=y;
}
if(Qw==INF)X Q0;
U[i]+=Qw;
J(G y=1;y<=m;y++){
if(Jn[y])U[col[y]]+=Qw,V0[y]-=Qw;
Qd if(d[y]<INF)d[y]-=Qw;
}
j=Qe;
}Q5(col[j]);
do{G k=way[j];col[j]=col[k];J4[col[j]]=j;j=k;}Q5(j);
X Qa;
}
Q6 refresh(G x,G y){
G rem[2],s=0;
J(G i:{x,y})if(l[i]>r[i])X Q0;
Qd if(J4[i]<l[i]||J4[i]>r[i]){rem[s++]=i;col[J4[i]]=0;}
J(G k=0;k<s;k++)if(!Zj(rem[k]))X Q0;
X Qa;
}
Q7 penalties(G x,I *d)Q8{
fill_n(d,m+1,INF);d[J4[x]]=0;
Q6 Zw[N]={};
J(;;){
G j=0;
J(G k=1;k<=m;k++)if(!Zw[k]&&d[k]<d[j])j=k;
if(!j)Qb;
Zw[j]=Qa;
J(G k=1;k<=m;k++)if(!Zw[k]){
G i=col[k];
if(l[i]<=j&&j<=r[i])d[k]=Z(d[k],d[j]+a[i][j]-U[i]-V0[j]);
}
}
J(G k=1;k<=m;k++)if(k<l[x]||r[x]<k)d[k]=INF;
Qd if(d[k]<INF)d[k]+=a[x][k]-U[x]-V0[k];
}
Q7 search(G X6);
};
Q2 Price {
Qg G style=2;G calls;I J5;Qo Arc{G x,y;I X8=0;Qj<I> F;};
Qj<Arc> edges;
I Qx,initial,offset,peak,firstCheck;
G sweeps,updates,valid;
Q7 Z9(Q8 Xu& st){
G p[N];copy_n(st.J4,m+1,p);
J(G r=0;r<=8;r++){
Q6 J6=Q0;
J(Qk& e:edges)if(p[e.x]>p[e.y])K2(p[e.x],p[e.y]),J6=Qa;
if(!J6){
Z7 z=Q9;
J(G i=1;i<=m;i++)z.a[Qs[p[i]]]=id[i];
if(check(z)){z.Xc();Qf=z;X4();++valid;}
X;
}
}
}
I Qc(Q8 Xu& z){
I c=zero+offset;
J(G i=1;i<=m;i++)c+=a[z.col[i]][i];
X c;
}
Q7 moveTo(Xu& z,Arc& e,I lambda){
if(Jo||e.X8==lambda)X;
++updates;I Qw=lambda-e.X8;
offset+=Qw;e.X8=lambda;
J(G i:{e.x,e.y}){
z.col[z.J4[i]]=0;z.U[i]=INF;
J(G j=z.l[i];j<=z.r[i];j++){
a[i][j]+=Qw*j;
z.U[i]=Z(z.U[i],a[i][j]-z.V0[j]);
}
Qw=-Qw;
}
if(!z.Zj(e.x)||!z.Zj(e.y)){Jo=Qa;X;}
Qx=Qc(z);
Z9(z);
}
Q7 adjust(Xu& z,Arc& e){
G x=e.x,y=e.y;
Qk Xk=[&](){X z.J4[x]+1-z.J4[y];};
if((!e.X8&&Xk()<=0)||Xk()==0)X;
Q8 I Jh=4000000000LL;
I Kc=e.X8,high=Qx;
Qk test=[&](I l){
moveTo(z,e,l);
if(Qx>high)high=Qx,Kc=l;
};
if(Xk()<0)test(0);
if(Xk()<=0)X;
I l=e.X8,b=Qx;G p=Xk();
J(G k=0;k<6&&Xk()>0&&e.X8<Jh;k++){
G s=z.J4[x],t=z.J4[y];
I Xe=a[x][t]+a[y][s]-a[x][s]-a[y][t];
l=e.X8;b=Qx;p=Xk();
test(Z(Jh,l+Qt(1LL,(Xe+s-t)/(2*(s-t)))));
}
J(G k=0;k<8&&Xk()<0&&e.X8>l+1;k++){
I r=e.X8,b1=Qx;G q=Xk();
I t=Jd((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);
test(t);
if(Xk()>0){l=t;b=Qx;p=Xk();test(r);}
}
test(Kc);
}
Q7 pass(Xu& z,Arc& e,Q6 Zl){
G x=e.x,y=e.y,k=Zl?y:x;
if(z.J4[x]+1==z.J4[y])X;
if(z.J4[x]<z.J4[y]&&e.F[z.J4[y]-1]==e.F[z.J4[x]])X;
I d[N],del[N];
if(style==2)z.penalties(k,d);
Qd J(G s=1;s<=m;s++)d[s]=(s<z.l[k]||s>z.r[k])?INF:a[k][s]-z.U[k]-z.V0[s];
I w=INF;Q6 change=Q0;
J(G i=0;i<=m;i++){
G j=Zl?m-i:i;
I f=Zl?e.F[j]:-e.F[j];
if(i)w=Z(w,f+d[j+G(Zl)]);
del[j]=(Zl?1:-1)*Z(4000000000LL,w-f);
change|=del[j]!=0;
}
if(!change)X;
J(G j=0;j<=m;j++)e.F[j]+=del[j];
J(G i:{x,y}){
z.col[z.J4[i]]=0;z.U[i]=INF;
J(G j=z.l[i];j<=z.r[i];j++){
a[i][j]+=i==x?del[j]:-del[j-1];
z.U[i]=Z(z.U[i],a[i][j]-z.V0[j]);
}
}
if(!z.Zj(x)||!z.Zj(y)){Jo=Qa;X;}
I previous=Qx;
Qx=Qc(z);
if(Qx<previous){Jo=Qa;X;}
Z9(z);++calls;
}
Q7 steps(Xu& z){
J5=Qx;
J(Qk& e:edges){
e.F.resize(m+1);
J(G j=0;j<=m;j++)e.F[j]=e.X8*j;
}
if(!style)X;
J(G p=0;p<10;p++){
I b=Qx;
J(Qk& e:edges){
if(Jo||calls>=240||Jy()>=Qq||Q9.c<=K8||Q9.c<=Qx)X;
pass(z,e,!(p&1));
}
if(p%2&&Qx==b&&p>=5)X;
}
}
Q7 run(Xu& z,G J1){
J(G i=1;i<=m;i++)J(G j:V[id[i]].suc)if(row[j])edges.Qi({i,row[j]});
initial=peak=Qx=Qc(z);
Z9(z);firstCheck=Q9.c;
J(G k=0;k<J1;k++){
I J5=Qx;
++sweeps;
J(Qk &e:edges){
if(Jo||updates>2048||Jy()>=Qq||Q9.c==Qx||Q9.c<=K8)X;
adjust(z,e);
}
if(Qx<=J5)X;
}
}
}
Q7 Xu::search(G X6){
Jx Q2 Price;
if(Jo||Q9.c<=K8)X;
if(X6>288||Jy()>=Qq){Jo=Qa;X;}
dive=Qt(dive,X6);++nodes;
I lb=Qc(*this),bestCut=-1;
if(lb>=Q9.c||lb>K8)X;
G x=0,y=0;Q6 bad=Q0;
J(Qk& e:edges){
G i=e.x,j=e.y;
if(l[i]>=r[j])X;
I Xq=Qt(0LL,e.F[l[j]-1]-e.F[r[i]]);G diff=J4[i]+1-J4[j];
lb+=Xq;
I key=diff>0?(I(1)<<55)+(e.X8+1)*diff:e.F[J4[j]-1]-e.F[J4[i]]-Xq;
if(key>bestCut&&key>0)bestCut=key,x=i,y=j,bad=diff>0;
}
if(lb>=Q9.c||lb>K8)X;
if(!bad||X6<6)Z9(*this);
if(Q9.c<=K8||lb>=Q9.c||!x)X;
G a=J4[x],b=J4[y],z=x,t=0;
Q6 Zy=Qa;
if(bad){
t=(a+b)/2;
if(t<l[x])t=l[x];
Zy=(t-b>=a-t);
}Qd{
G f=Z(r[x],b-1)-a,g=b-Qt(l[y],a+1);
if(f>=g){z=x;t=a+(f+1)/2;Zy=Q0;}
Qd{z=y;t=b-g/2;Zy=Qa;}
}
J(G pass=0;pass<2;pass++){
Qk w=make_unique<Xu>(*this);
if(Zy^pass)w->r[z]=Z(r[z],t-1);
Qd w->l[z]=Qt(l[z],t);
w->l[y]=Qt(w->l[y],w->l[x]+1);
w->r[x]=Z(w->r[x],w->r[y]-1);
++ways;
if(w->refresh(x,y))w->search(X6+1);
if(Jo||Q9.c<=K8)X;
}
}
Q7 run(Y Zd,I cutoff){
Qq=Zd;K8=cutoff;
Qk z=make_unique<Xu>();
J(G j=1;j<=m;j++){z->col[j]=at[j];z->J4[at[j]]=j;row[id[j]]=j;}
zero=Q9.c;
J(G i=1;i<=m;i++){
z->U[i]=u[i];z->V0[i]=v[i];
G x=id[i];
z->l[i]=G(lower_bound(Qs+1,Qs+m+1,V[x].l)-Qs);
z->r[i]=G(upper_bound(Qs+1,Qs+m+1,V[x].r)-Qs)-1;
zero-=a[row[Q9.a[Qs[i]]]][i];
}
Price::run(*z,6);if(!Jo&&Q9.c>K8&&Jy()<Qq)Price::steps(*z);Qd X;Zx=Price::Qx;z->search(0);
}
}
Q7 run(Y Qq){
Zn();if(!num)X;
Qj<G> Zq;G z=0;
if(!field(0,Zq)){
J(G x:Zq)if(field(x,Zq)){z=x;Qb;}
if(!z)X;
}
G l=num+1,r=l;
if(z){
l=G(lower_bound(Qs+1,Qs+num+1,V[z].l)-Qs);
r=G(upper_bound(Qs+1,Qs+num+1,V[z].r)-Qs)-1;
}
fill_n(u,m+1,0);fill_n(v,m+1,0);fill_n(at,m+1,0);
J(G j=1;j<=m;j++)column(j,l,z);
J(G i=1;i<=m;i++){Xv(i);if(Jy()>Qq)X;}
J(G t=l;t<=r;t++){
if(Jy()>Qq)X;
if(t!=l){
I Z5=v[1];
J(G i=1;i<=m;i++){u[i]+=Z5;v[i]-=Z5;}
G j=t-1,free=at[j];
at[j]=0;column(j,t,z);v[j]=INF;
J(G i=1;i<=m;i++)v[j]=Z(v[j],a[i][j]-u[i]);
Xv(free);
}
Q6 ok=emit(z,t,Qq);
if(ok&&Qn)X;if(!z&&!ok&&Jy()<Qq)RankCut::run(Xt*.32,B);
}
}
}
G main(){
Xj();Q9.c=1LL<<62;Kf(0.);if(n>1){J(G i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
J(G i=0;i<8&&(!Qn||i<2);++i)Kf(uni()*.25);if(!Qn){Density::compute();Kf(0.,Qa);
if(!Qn)Sweep::run(Xt*.32);if(!Qn){Qf=Q9;tiled(Xt*.8);}if(!Qn)Frame::Jr(Xt*.81);if(!Qn)Peel::run(Xt*.26);
if(!Qn)Fray::find(Xt*.68);}Qf=Q9;Jv();if(!Qn)anneal(Jy(),Xt,Qa);if(Qn&&Jy()+.002<Xt){
Trim::run();Qf=Qv;Jv();lists(Q+n*85000.);Y fr=.09;
initSpan();Y now=Jy();anneal(now,now+(Xt-now)*fr,Q0);chained(Xt);}}Qk& res=Qn?Qv:Q9;
J(G i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
