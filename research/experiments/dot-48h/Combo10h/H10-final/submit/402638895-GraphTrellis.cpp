#define SLOT_ARENA
#define SLOT_CORRIDOR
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
#define X false
#define Y const
#define Z continue
#define qa edgeScale
#define qb vector
#define qc push_back
#define qd count
#define qe namespace
#define qf inline
#define qg auto
#define qh bool
#define qi break
#define qj while
#define qk next
#define ql value
#define qm size
#define qn end
#define qo __builtin_ctz
#define qp cur
#define qq Ledger
#define qr struct
#define qs __builtin_ctzll
#define qt void
#define qu pivot
#define qv true
#define qw begin
#define qx price
#define qy reroute
#define qz SlotTrellis
#define qA else
#define qB bestVal
#define qC choices
#define qD feasible
#define qE constexpr
#define qF mandatory
#define qG cheap
#define qH before
#define qI progress
#define qJ start
#define qK unsigned
#define qL best
#define qM rest
#define qN active
#define qO nth_element
#define qP cost
#define qQ highest
#define qR include
#define qS bits
#define qT slot
#define qU second
#define qV path
#define qW Recourse
#define qX base
#define qY release
#define qZ seen
#define za sizeof
#define zb states
#define zc limit
#define zd backwards
#define ze parent
#define zf scanned
#define zg delta
#define zh prev
#define zi rank
#define zj reset
#define zk weak
#define zl hash
#define zm rescue
#define zn order
#define zo emplace_back
#define zp mask
#define zq alternate
#define zr Label
#define zs arcHistory
#define zt last
#define zu live
#define zv memcpy
#define zw result
#define zx slots
#define zy stamp
#define zz using
#define zA move
#define zB paid
#define zC retain
#define zD Plan
#define zE clamp
#define zF desc
#define zG ready
#define zH SLOT_ARENA
#define zI assess
#define zJ current
#define zK intersects
#define zL memset
#define zM pick
#define zN Group
#define zO owner
#define zP trace
#define zQ cursor
#define zR mobility
#define zS original
#define zT priority
#define zU random
#define zV read
#define zW rightEnd
#define zX side
#define zY tryIt
#define zZ uint64_t
#define ja used
#define jb width
#define jc ceiling
#define jd changed
#define je completed
#define jf pending
#define jg empty
#define jh float
#define ji items
#define jj right
#define jk total
#define jl backup
#define jm future
#define jn head
#define jo otherPivot
#define jp rescueMode
#define jq rounds
#define jr size_t
#define js balance
#define jt clear
#define ju discount
#define jv extra
#define jw first
#define jx left
#define jy leftEnd
#define jz rebuild
#define jA root
#define jB support
#define jC switched
#define z1 for(F
#define z2 for(
#define z3 if(
#define z4 ;i<=n;++i)
#define z5 [i]
#define z6 <=n;++
#define z7 V[x].
#define z8 ;++i)
#define z9 [x]
#define xa ;++
#define xb =0;
#define xc min(
#define xd )I X;
#define xe [j]
#define xf [N]
#define xg =max(
#define xh max(
#define xi cpu()
#define xj .qm()
#define xk );}
#define xl qp.a[
#define xm ();
#define xn =1;
#define xo F x=
#define xp [y]
#define xq qp.a
#define xr [t]
#define xs ;}}
#define xt ){F
#define xu [k]
#define xv .qw()
#define xw z1 i xb i<
#define xx z1 i=1 z4
#define xz z1 i
#define xA z1 j xb j
#define xB ;z3
#define xC z1 j
#define xD z1 t xn t z6 t
#define xE ;z1
#define xF xf={}
#define xG z3!
#define xH xf,
#define xI z1 x xn x z6 x
#define xJ ){z3
#define xK V xp.
#define xL z1 y:z7 pre)
#define xM .a z5
#define xN xi>=qn xd
#define xO +1]
#define xP xa j)
#define xQ z5 xe
#define xR V z5.
#define xS .set(
#define xT =xc
#define xU -1]
#define xV [u]
#define xW .qn()
#define xX .has(
#define xY )qi;
#define xZ I qv;
#define x0 .qc(
#define x1 [xq z5]
#define x2 z5=
#define x3 qb<
#define x4 qq::
#define x5 J qn){
#define x6 z9 xp
#define x7 ++]=
#define x8 [0]
#define x9 =0,
#define q0 +1)
#define q1 [&](F
#define q2 [b]
#define q3 z7 r
#define q4 xn j z6 j)
#define q5 .000002*
#define q6 hi z9
#define q7 f.lo z9
#define q8 Pend::
#define q9 +1,
#define jD qj(
#define jE x3 F>
#define jF oldW x1=W x1[xl i xO]
#define jG )xB
#define jH xz xn i
#define jI [i xU
#line 18 "GT.cpp"
zz qe std;zz ll=long long;qE F N=508;J LIMIT=4.52; qf J xi{I clock()*(1./CLOCKS_PER_SEC xk qe Input{char buf[1<<16];xo 0,y xb qf F qk(xJ x>=y){x xb y=(F)fread(buf,1,za buf,stdin jG!y)I 0;}I buf[x++];} ll zV(qh f=X xt c=qk xm jD c<=32&&c)c=qk xm ll a xb jD c>='0'&&c<='9'){a=a*10+c-'0';c=qk(xk z3 f xt k=1000;a*=k xB c=='.'){c=qk xm jD c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qk(xk}}I a xs zZ seed=14536031621304249141ULL;qf uint32_t rng(){seed^=seed<<7;seed^=seed>>9;I(uint32_t)seed;} qf F zM(F n){I F((zZ(rng())*n)>>32 xk qf J uni(){I(rng()+.5)*0x1p-32;} qr Edge{F g,e;};qf Edge operator+(Edge a,Edge b){I{a.g+b.g,a.e+b.e};} qf Edge operator-(Edge a,Edge b){I{a.g-b.g,a.e-b.e};}qr Node{F l,r,o,p;jE pre,suc;}; F n,m;ll B,Cbase;J invB;Node V xf;F Q;Edge E xf xf;F top xH nt;bitset<N>anc xH zF xf;F dl xf; qr zD{F a xF;ll c xb F g x9 e xb qt zI(){c=Cbase;g=Q;e xb ll o xb xx{ xo a z5;c+=o*z7 p;o+=z7 o;Edge s=E[a jI]z9;g+=s.g;e+=s.e xs J ql()Y{I(g==0&&n>1?-60.:log((J)xh g,1)))-c*invB-q5 e xs qp,qL,qG; J qB=-1e60;qh qD=X;qt zV(){zz Input::zV;n=zV xm ll L=zV xm B=zV xm invB=1./B; xx{Q+=zV(1);Node&h=V z5;h.o=zV xm h.p=zV xm Cbase+=L*h.p+zV()*h.o;} xx xC q4 E xQ.g=zV(1); xx xC q4 E xQ.e=zV(1);m=zV xm jH<=m z8{F u=zV(),v=zV xm V xV.suc x0 v);V[v].pre x0 u xk F cnt xf; xx{xR l=zV xm xR r=zV xm xG(cnt x2(F)xR pre xj))top[nt x7 i;}xw n z8{ xo top z5;z7 l xg z7 l,1+(F)anc z9.qd()); z1 y:z7 suc){xK l xg xK l,z7 l q0;anc xp|=anc z9;anc xp z9=qv xB!--cnt xp)top[nt x7 y xs
xz=n-1;i>=0;--i){xo top z5;q3 xT q3,n-(F)zF z9.qd()); xL{xK r xT xK r,q3-1);zF xp|=zF z9;zF xp z9=qv;}++dl[q3]xs qt zC(){ z3 qp.c<qG.c)qG=qp xB qp.c<=B){J v=qp.ql xm z3 v>qB){qD=qv;qL=qp;qB=v xs} qe Density{qr Arc{F u,rev;ll flow;};qr Cut{x3 Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qE F S x9 T=N;qt add(F x,F y,ll cap){ adj z9 x0{y,F(adj xp xj),cap});adj xp x0{x,F(adj z9 xj)-1,0}xk qh bfs(){ zL(lev,0,za lev);lev x8 xn q x8 xb F h x9 t xn jD h<t){xo q[h++]; z2 qg&a:adj z9)z3 a.flow>0&&!lev[a.u])lev[a.u]=lev z9 q9 q[t x7 a.u;}I lev[T];}ll push(F x,ll cap){ z3 x==T)I cap xE&k=pos z9;k<(F)adj z9 xj xa k){Arc&a=adj z9 xu xB a.flow>0&&lev[a.u]==lev z9 q0{ ll z=push(a.u,xc cap,a.flow)jG z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;I z xs}lev z9 xb I 0;}qt run(){ jD bfs()){zL(pos,0,za pos);jD push(S,1LL<<60)>0){}}}};Cut net;F mark xH version;J pr xf; qt split(Y jE&s){ll O x9 P=0 xa version; z1 x:s)O+=z7 o,P+=z7 p,mark z9=version,net.adj z9.jt xm z3 s xj>1){ net.adj x8.jt xm net.adj xf.jt xm z1 x:s){ll z=z7 p*O-z7 o*P; z3 z>0)net.add(0,x,z);qA z3 z<0)net.add(x,N,-z)xE y:z7 pre)z3 mark xp==version)net.add(x,y,1LL<<58 xk net.run xm jE a,b xE x:s)(net.lev z9?a:b)x0 x); xG a.jg()&&!b.jg()){split(a);split(b);I xs J f=5.*P/(O+5.*P)xE x:s)pr z9=f;} qt compute(){jE all(n);iota(all xv,all xW,1);split(all xk}qh tile(F l,F r,x5 F k=r-l+1 xB k<2||k>20 xd F id xF,pr[21]={},ok[21]={};F a[21]; xw k z8{xo xl l+i];a x2 x;id z9=1<<i;}xw k z8{
xo a z5 xE y:z7 pre)pr z5|=id xp;xA<k xP z3 l+j>=z7 l&&l+j<=q3)ok xe|=1<<i;} Y F L=1<<k;qE ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static qK char from[1<<20]; fill(f q9 f+L,inf);f x8 xb poff x8 xb z1 s xb s<L-1 xa s)z3 f[s]!=inf xJ(s&8191)==0&&xi>qn xd F v=ok[__builtin_popcount(s)]&~s;jD v xt j=qo(v);v&=v-1 xB pr xe&~s)Z; F t=s|(1<<j);Node&h=V[a xe];ll g=f[s]+ll(poff[s])*h.p xB g<f xr){f xr=g;poff xr=poff[s]+h.o;from xr=j xs} z3 f[L xU==inf xd F z=L-1;xz=r;i>=l;--i xt j=from[z];z^=1<<j;xq x2 a xe;}xZ} qt tiled(J qn xt rmax x9 l xn jH<=n&&xi<qn z8{rmax xg rmax,V x1.r); z3 rmax==i){tile(l,i,qn);l=i+1 xs qp.zI xm zC(xk qe Block{zz Bits=bitset<N>;zz U=zZ; qr Lot{U free[8]{},zu xb F qk xH zh xH high x9 zQ x9 zi xb qt open(){qk x8 xn xD){ qk xr=t+1;zh xr=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zu|=U(1)<<q;}zh[n xO=n;}qt put(F x){ F q=x>>6;U qS=free[q]&(~U(0)<<(x&63)jG!qS){U zp=zu&(~U(0)<<(q q0 jG!zp){high=n+1;I;} q=qs(zp);qS=free[q];}F j=q*64+qs(qS);free[q]^=qS&-qS xB!free[q])zu^=U(1)<<q; high xg high,j jG j<=zQ){--zi xB j==zQ)zQ=zh xe;}qk[zh xe]=qk xe;zh[qk xe]=zh xe;} F qJ(F d xJ d<=0)I 1;jD zi<d)++zi,zQ=qk[zQ];jD zi>d)--zi,zQ=zh[zQ]; I zQ+1 xs;Bits jB(Y F*jobs,F k xJ k<1||k>n)I{};F l=1,r=n+1-k;Bits pin,pre,post; xw k z8{xo jobs z5 xB pin z9||pre z9)I{};l xg l,z7 l-i);r xT r,q3-i jG l>r)I{}; pin xS x);pre|=anc z9;post|=zF z9;}pre&=~pin;post&=~pin xB(pre&post).any())I{};F jn xf{},link xf{};
xx xG pin z5 xJ pre z5)l xg l,xR l q0 xB post z5)r xT r,xR r-k);F d=pre z5?1:xR r; link x2 jn[d];jn[d]=i;}z3 l>r)I{};Lot p;p.open xm F m x9 zg xf{}xE b xn b z6 b){ xC=jn q2;j;j=link xe){p.put(post xe?n+1:V xe.l)xa m;}F h=b-k+1 xB!m||p.high<h)Z;
#line 79 "GT.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
z1 t=1,v xb t<=r xa t){v+=zg xr xB!v&&t>=l)ans xS t xk I ans xs qe Frame{qE F K=20; zz U=qK;F jx xH jj xH regret xf xH zn xf[K],pred xf[K],qT xH drop xf; ll zb,arcs,cuts;F jb;qh tighten(x5 xx{xG(i&31)&&xi>qn xd qg jB=Block::jB(&i,1 jG jB.none()xd F a=1,b=n;jD!jB[a])++a; jD!jB q2)--b;jx x2 a;jj x2 b;}fill(dl,dl+n q9 0);xx{ xR l=jx z5;xR r=jj z5 xa dl[jj z5];}xZ}ll tab[K][2][1024]; qf ll at(F s,F c,F j){I regret[zn[s][c]][zn[s]xe];}qh solve(x5 jb xb F id xF,qX xF,ja xb fill(qT,qT+n q9 0);fill(drop,drop+n q9 0);xD){ xI)z3 z7 l==t xt h=qo(~U(ja)jG h==K){jb=K+1;I X;} jb xg jb,h q0;id z9=h;ja|=1<<h;xC=t;j<=q3 xP zn xe[h]=x;drop[q3]|=1<<h;} qT xr=ja;ja^=drop xr;}z3 xi>qn||!jb xd ll lower=Cbase;xx xC xn j<i xP{ F u=xR o*V xe.p,v=V xe.o*xR p;F qL=(zF xQ||xR r<=V xe.l)?u:(zF xe z5||V xe.r<=xR l)?v:xc u,v); lower+=qL;regret xQ xg 0,u-qL);regret xe z5 xg 0,v-qL xk z3 lower>B xd Y F qm=1<<jb,qS=jb/2,lo=1<<qS,hi=qm>>qS;F frequency[K xO={},jk x9 done xb jE key(qm);xA<qm xP key xe=frequency[__builtin_popcount(j)]++;xD){ done+=__builtin_popcount(drop xr);qX xr=jk;jk+=frequency[t-done];}z3 xi>qn xd qE ll inf=1LL<<61;x3 qK char>history(jk); x3 ll>qP[]={x3 ll>(qm,inf),x3 ll>(qm,inf)};jE zu[2]; qP x8 x8=lower;zu x8 x0 0);xD xJ xi>qn xd F a=(t-1)&1,b=1-a;zu q2.jt xm ll constant[K]xE h xb h<jb xa h)z3 qT xr>>h&1){xo zn xr[h],q xb xL z3 xK r>=t)q|=1<<id xp;pred xr[h]=q;ll z xb xC q4 z3 V xe.r>=t)z+=regret z9 xe;
constant[h]=z;xC xn j<lo xP tab[h]x8 xe=tab[h]x8[j&(j-1)]+at(t,h,qo(j)); xC xn j<hi xP tab[h][1]xe=tab[h][1][j&(j-1)]+at(t,h,qS+qo(j)xk z1 s:zu[a]){ xG(++zb&8191)&&xi>qn xd ll ql=qP[a][s];qP[a][s]=inf; F qC=qT xr&~s,must=qC&drop xr xB must xJ must&(must-1))Z;qC=must;}jD qC){ F h=qo(qC);qC&=qC-1 xB pred xr[h]&~s)Z;F qk=(s|(1<<h))&~drop xr xa arcs; ll v=ql+constant[h]-tab[h]x8[s&(lo-1)]-tab[h][1][s>>qS]xB v>B){++cuts;Z;}z3 v>=qP q2[qk])Z; z3 qP q2[qk]==inf)zu q2 x0 qk);qP q2[qk]=v;history[qX xr+key[qk]]=h xs z3 zu q2.jg()xd}zD q=qp;F s xb xz=n;i;--i xt h=history[qX z5+key[s]]; q xM=zn z5[h];s=(s|drop z5)^(1<<h xk q.zI xm z3 s||q.c!=qP[n&1]x8||q.c>B xd F zi xF; xx{xo q xM xB!x||x>n||zi z9||z7 l>i||q3<i xd xL xG zi xp xd zi z9=i;}qp=q;zC xm xZ}qt zm(x5 xG tighten(qn))I;qp=qG;tiled(qn jG!qD)solve(qn xk}J zT xf; qt construct(J noise,qh iso=X xt cnt xH rem xF;J pri xf;ll O xH P xf;xz=n-1;i>=0;--i){ xo top z5;O z9=z7 o;P z9=z7 p;cnt z9=z7 pre xj;qg&s=z7 suc; z3 s xj>1)sort(s xv,s xW,q1 i,F j){I O z5*P xe<O xe*P z5;}); z1 y:s)z3 xK pre xj==1&&O z9*P xp>O xp*P z9){O z9+=O xp;P z9+=P xp;} zT z9=pri z9=5.*P z9/(O z9+5.*P z9)+noise*(uni()-.5 jG iso)pri z9=Density::pr z9+noise*(uni()-.5);rem z9=dl z9;} xD xt zc=t,q xb jD zc<n&&(q+=rem[zc])<zc-t q0++zc;J key=-1.e80;F x xb xC q4 xG cnt xe&&V xe.l<=t&&V xe.r<=zc&&pri xe>key){x=j;key=pri xe;}
#line 120 "GT.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix xH po xH pp xH jy xH zW xf;F sl xH sr xf;Edge lost xf;F tmp xf;qf F le(F x){ F v=jy z9 xB v)I v;v=z7 l xE y:z7 pre)v xg v,ix xp q0;I jy z9=v;}qf F ri(F x){ F v=zW z9 xB v)I v;v=q3 xE y:z7 suc)v xT v,ix xp-1);I zW z9=v;} qf qt jz(F l,F r,qh zj=X xt*a=xq;xz=l;i<=r z8{ xo a z5;Node&h=V z9;ix z9=i;po x2 po jI+h.o;pp x2 pp jI+h.p;sl x2 i-h.l;sr x2 h.r-i;lost jI=E[a jI]z9; xG zj){z1 u:h.pre)zW xV xb z1 u:h.suc)jy xV xb}}lost[r]=E[a[r]][a[r xO];}qt zj(){ zL(jy,0,za jy);zL(zW,0,za zW);jz(1,n,qv xk qf qh shift(F b,F c,F d){xG d)xZ F*z=d>0?sr:sl;F h=abs(d); xC=b+1;j<=c xP z3 z xe<h xd xZ}qf qh fwd(F a,F b,F d){ z3 b==a q0 I ri(xl b])>=d;xz=b;i>a;--i xJ sr z5<d-b xd xC:V x1.suc)z3 ix xe>b&&ix xe<=d xd}xZ}qf qh rev(F a,F c,F d){ z3 c+1==d)I le(xl d])<=a+1;xz=c+1;i<=d z8{z3 sl z5<c-a xd xC:V x1.pre)z3 ix xe>a&&ix xe<=c xd}xZ}qr Move{F a,b,c,d;ll dc;Edge dx; qf qh ok()Y{z3 b==c xJ b-a<=d-c)I fwd(a,b,d)&&shift(c,d,a-b);I rev(a,c,d)&&shift(a,b,d-c xk I fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)xk qf qt eval(xt*p=xq xB b==c){ dx=E[p[a]][p[b xO]+E[p q2][p[d xO]+E[p[d]][p[a xO]-lost[a]-lost q2-lost[d]; dc=ll(po[d]-po q2)*(pp q2-pp[a])-ll(po q2-po[a])*(pp[d]-pp q2 xk qA{ dx=E[p[a]][p[c xO]+E[p[d]][p[b xO]+E[p[c]][p[a xO]+E[p q2][p[d xO]-lost[a]-lost q2-lost[c]-lost[d]; dc=ll(po[d]-po q2)*(pp q2-pp[a])-ll(po q2-po[a])*(pp[d]-pp q2) +ll(po[d]-po[c])*(pp[c]-pp q2)-ll(po[c]-po q2)*(pp[d]-pp[c]xk}qf qt apply(xt*p=xq;xo b-a,y=c-b,z=d-c;
xG y xJ x<=z){zv(tmp,p+a q9 x*4);memmove(p+a q9 p+b q9 z*4);zv(p+a+z q9 tmp,x*4 xk qA{zv(tmp,p+b q9 z*4);memmove(p+a+z q9 p+a q9 x*4);zv(p+a q9 tmp,z*4 xk}qA z3 x==z){ jH<=x z8 swap(p[a+i],p[c+i]xk qA{ zv(tmp,p+a q9 x*4);zv(tmp+x,p+c q9 z*4);memmove(p+a+z q9 p+b q9 y*4); zv(p+a q9 tmp+x,z*4);zv(p+c+z-x q9 tmp,x*4 xk qp.g+=dx.g;qp.e+=dx.e;qp.c+=dc xB y&&x==z){ F u=po q2,v=pp q2;jz(a q9 b);u=po q2-u;v=pp q2-v xE k=b+1;k<=c xa k){po xu+=u;pp xu+=v;}jz(c q9 d); }qA jz(a q9 d xk};J qa xn F topK xH nbr xf xf;qt lists(J qx){J s x9 s2 xb F qd xb xx{qg h=q1 j){I E xQ.g-qx*q5 E xQ.e;};F t xb xC q4 z3 i!=j&&!anc xQ&&xR l+1<=V xe.r&&V xe.l<=xR r q0{ z3 zF xQ&&(zF z5&anc xe).any())Z;nbr z5[t x7 j;s+=h(j);s2+=h(j)*h(j)xa qd;} sort(nbr z5,nbr z5+t,q1 x,F y){I h(x)>h(y xk);topK x2 t;} z3 qd)qa xg 50.,sqrt(xh 0.,s2/qd-(s/qd)*(s/qd)))xk qf F drawSpan(F h xt t=rng()&7; z3 t<2)I h xB t<5)I xc h,12 jG t==5)I xc h,4);I 1+zM(h xk qf F length(){I 1+qo((rng()&0x3fff)|0x4000 xk qf qh suggest(Move&u,F kind){ F i=1+zM(n),x=xq z5 xB kind<4){qh dir=rng()&1;F h=dir?ri(x)-i:i-le(x jG h<1 xd F j=1+zM(drawSpan(h)jG dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qA{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}z3 kind>=2&&j>1){ z3 dir)u.c=u.d-1;qA u.b=u.a+1 xs qA z3 kind<8 xJ i==n xd F j=i+1+zM(drawSpan(n-i));u.a=i-1;u.d=j; z3 kind<6 xJ rng()&1)u.c=u.b xT i+length()-1,j-1);qA u.b=u.c xg i,j-length()xk qA{ F l=length(),r=(rng()&1)?l:length xm z3 l+r>j-i+1 xd u.b=u.a+l;u.c=u.d-r xs qA{
F k=topK z9 xB!k xd F v=nbr z9[zM(xc k,8+zM(48)))];F j=ix[v]xB i+1==j xd F t=length xm z3 i+1<j xJ rng()&1){u.a=i;u.b=u.c=j-1;u.d xT n,j+t-1 xk qA{u.a xg 0,i-t);u.b=u.c=i;u.d=j-1 xs qA{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?xc i-1,j+t-1):xh j,i-t xk}xZ}ll tries x9 legal x9 applied xb J logt[65536];qt anneal(J qJ,J stop,qh qP){xG(stop>qJ))I; J initial=qP?2.5e8:qa*.65;J terminal=qP?4e4:qa*.038 xE batch xb xa batch){ J f=(xi-qJ)/(stop-qJ jG!(f<1.)xY J T=initial*pow(terminal/initial,f)xE k xb k<4096 xa k){ Move v xa tries xB!suggest(v,zM(qP?8:12))||!v.ok())Z xa legal;v.eval xm xG qP&&qp.c+v.dc>B)Z; J diff=qP?-J(v.dc):v.dx.g-xh qp.g,1000)*(q5 v.dx.e+v.dc*invB); z3 diff<0&&diff<T*logt[rng()&65535])Z;v.apply()xa applied;zC xm z3 qP&&qD)I xs} alignas(64)F W xf xH oldW xf;J qx;qe Mast{F lo xH hi xH k0 xH zg xf xf;ll y0 xf xf;qt load(){ z1 x xn x<=n;x++xt a x9 b xb ll z xb jH<=n;i++)z3 i!=x xt c=xR o*z7 p,d=z7 o*xR p; z3 anc z9 z5||xR r<=z7 l){++a;}qA xG zF z9 z5&&q3>xR l){zg z9[b x7 c-d;z+=xh 0,d-c xk} k0 z9=a;lo z9 xg a,z7 l-1);q6 xT a+b,q3-1);sort(zg z9,zg z9+b);y0 z9[a]=z; z1 t xb t<b;t++)y0 z9[a+t xO=y0 z9[a+t]+zg z9 xr xs ll cone(F x,F y){ F a xg lo z9,lo xp-1),b xT q6,hi xp-1 jG a>b)I 1LL<<55;jD a<b xt t=(a+b)/2; z3 zg z9[t-k0 z9]+zg xp[t+1-k0 xp]<0)a=t+1;qA b=t;} F d=zF x6||q3<=xK l?0:xh 0,z7 o*xK p-xK o*z7 p);I max<ll>(d,y0 z9[a]+y0 xp[a xO-d xk} F wk xf xf;qt initW(){qx xg qp.g,1);F u xF,v xF;static qh good xf xf; xI)z1 t xb t<topK z9 xa t)good z9[nbr z9 xr]=qv;
z1 x xb x z6 x)z1 y xb y z6 y)W x6=E x6.g-lround(q5 qx*E x6.e);Mast::load xm z1 x xn x<=n;x++)xA<topK z9;j++xt y=nbr z9 xe; wk x6=lround(xc qa*.47,Mast::cone(x,y)*(qx*invB*.22)));W x6-=wk x6;}z1 it xb it<3 xa it){ xI xt a xH t xb z1 y xn y z6 y)z3 good x6)a[t x7 W x6-v xp; z3 t xt h xT 3,(t-1)/5);qO(a,a+h,a+t,greater<F>());u z9=a[h]xs z1 y xn y z6 y xt a xH t xb xI)z3 good x6)a[t x7 W x6-u z9; z3 t xt h xT 3,(t-1)/5);qO(a,a+h,a+t,greater<F>());v xp=a[h]xs}u x8=-accumulate(v q9 v+n q9 0)/n; v x8=-accumulate(u q9 u+n q9 0)/n xE x xb x z6 x)z1 y xb y z6 y)W x6-=u z9+v xp-wk x6;} alignas(64)jh noise[8192];qf J jitter(){uint32_t u=rng(),j=u&4095 xB j==4095)j=4096+((u>>12)&4095); I noise xe;}long long chains,steps,imps,zf;F spanCap[11]xH maxspan=760,swapprob=97,full xn
#define Ck(a) oldW[p[a]]
qt initSpan(){z1 h xb h<=10 xa h)xI)spanCap[h]z9=h==10?n:xc n,2+F(maxspan*(.22+h*.17)/x)xk F arcMode=1,arcGate=645,zs x9 arcExact=5;J arcMin=.16,arcMax=.395;ll arcCalls x9 arcPairs x9 arcWould xb qr Arm{F floor xH qk xH mid xH ok xf;}armF,armR;qe Pend{F mode=7,span=99,capacity=3; J weight=.85,minimum=.10,margin=0.,jc=.95;ll enqueued,promoted,held,cut,records;qr Hold{ F qd x9 x[3],y[3];F pos(F j=0)Y{I j>=qd?-1:ix[x xe];} F debt(F j=0)Y{I j>=qd?0:xh 0,-W[x xe][y xe]xk J rebate()Y{ qg v=q1 i){I zE(debt(i)-minimum*qa,0.,jc*qa xk;I weight*v(0 xk qh apply(Y Move&q,F&p xt*a=xq;F r[7],m x9 zh=-1;qg key=q1 j){I oldW[a xe];}; xw qd z8{F z=ix[x z5]xB a[z xO==y z5){++held;r[m x7 z xB zh<0)zh=z;}qA++cut;} qh jd=zh>=0&&key(zh)+margin*qa<xc 0,key(p)jG jd){++promoted;p=zh;} r[m x7 q.a;r[m x7 q.d;r[m x7 q.a+q.d-q.b xB q.b!=q.c)r[m x7 q.a+q.d-q.c;qd xb xw m z8{ F z=r z5,v=key(z jG z==p||v>=-minimum*qa)Z;F j=qd xB j==capacity&&oldW[x[j xU]<=v)Z; z3 j==capacity)--j;qA++qd;jD j&&oldW[x[j xU]>v){x xe=x[j xU;y xe=y[j xU;--j;}x xe=a[z];y xe=a[z xO xa enqueued; }I jd xs;}qe qq{qE F S=1<<23;F now,quota[2]={51,51},js[2]; J toll[2]={.30,.08};qf F code(F x){I(S/2-x)>>23;}qf F age(F i){I i!=now;} qf F lift(F&a,F&b,F&c,F&d,F m xt r=code(m),qT=age(r jG!js[qT])I-1; z3 m==a)a+=r*S;qA z3 m==b)b+=r*S;qA z3 m==c)c+=r*S;qA d+=r*S;I qT;}qr Entry{F*where,qH;}; qr Book{Entry a[512];F ja xb qt mark(F&x,F d){a[ja x7{&x,x};x+=d;}qt undo(F b=0){
jD ja>b){qg[p,v]=a[--ja];*p=v xs qt post(F&x xJ x<-S/2 xt r=code(x),k=age(r); mark(x,r*S);mark(js xu,-1 xk}};}qr Repair{F f[3],g[3],owed;J jv=0.,ju=0.,low,cap;qh qN; qt prepare(Y q8 Hold&wait,qh two,F k=0){ owed=wait.qd;xw 3 z8{f x2 wait.pos(i);g z5 xT 250000,wait.debt(i)xk qN=(q8 mode&2)&&(q8 span<0?owed||k<-1-q8 span:k<q8 span);ju=two?q8 weight:0.; low=q8 minimum*qa;cap=q8 jc*qa; jv=beta*xh g x8+ju*zE(g[1]-low,0.,cap),ju*cap)+.01;} qf J add(F a,F b,F c,F d,F x,F y,F z,F t=0 xt zh[2]={},s xb xw owed&&s<2 z8{ F h=f z5 xB h!=a&&h!=b&&h!=c&&h!=d)zh[s x7 g z5;}F j xT x,y),k xT z,t),l xg j,k),m xT xh x,y),xh z,t)); F one=zE(-xc j,k),0,250000),two=zE(-xc l,m),0,250000);F p xg{two,xc zh x8,one),zh[1]}); I beta*(xh 0,zh x8-one)+ju*zE(p-low,0.,cap)xk F qu;J beta,temp,coeff; J qQ,qU;Move zA,jl;F qk,zq;qf qt offer(J h,F a,F b,F c,F d,F nx){ z3 h>qQ){qU=qQ;jl=zA;zq=qk;qQ=h;zA.a=a;zA.b=b;zA.c=c;zA.d=d;qk=nx;}qA{ qU=h;jl.a=a;jl.b=b;jl.c=c;jl.d=d;zq=nx xs template<qh reverse>qf qt zY(F a,F b,F d){++zf;F*p=xq; xo W[p[a]][p[b xO],y=W[p q2][p[d xO],z=W[p[d]][p[a xO];F zk xT x,xc y,z)),zB=-1 xB zk<-x4 S/2){ F zero xb zB=x4 lift(x,y,z,zero,zk);zk xT x,xc y,z)jG zB<0||zk<-x4 S/2)I;} ll dc=ll(po[d]-po q2)*(pp q2-pp[a])-ll(po q2-po[a])*(pp[d]-pp q2 jG qp.c+dc>B)I; J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*xh-250000,xc 0,zk))-coeff*dc+temp*jitter xm z3 zB>=0)h-=x4 toll[zB]*qa xB qN&&h>qU-jv)h+=add(a,b,b,d,x,y,z);
z3 h>qU)offer(h,a,b,b,d,zk==x?a:zk==y?d:a+d-b xk template<qh reverse>qf qt doSwap(F i,F j){ ++zf;F*p=xq;xo W[p jI][p xe],y=W[p xe][p[i xO];F z=W[p[j xU][p z5],t=W[p z5][p[j xO]; F zk xT xc x,y),xc z,t)),zB=-1 xB zk<-x4 S/2){zB=x4 lift(x,y,z,t,zk); zk xT xc x,y),xc z,t)jG zB<0||zk<-x4 S/2)I;} ll dc=ll(po xe-po z5)*(pp z5-pp jI)-ll(po z5-po jI)*(pp xe-pp z5) +ll(po xe-po[j xU)*(pp[j xU-pp z5)-ll(po[j xU-po z5)*(pp xe-pp[j xU jG qp.c+dc>B)I; J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*xh-250000,xc 0,zk))-coeff*dc+temp*jitter xm z3 zB>=0)h-=x4 toll[zB]*qa xB qN&&h>qU-jv)h+=add(i-1,i,j-1,j,x,y,z,t); z3 h>qU)offer(h,i-1,i,j-1,j,zk==x?i-1:zk==y?i:zk==z?j-1:j xk template<F zX>qf F flank(Arm&f,Y F*zc,F tau){ Y xo zX>0?qu:n-qu,zt=n-x;F*p=xq;F room xH block xH stack xH in xf;F troom=n,flat=n,mid=n; z1 t xn t<=zt xa t xt i=x+t,j=zX>0?i:n+1-i;F a=zX>0?i:n-i,b=qu; F tail=zX>0?W[p q2][p[a xO]:W[p[a]][p[b xO];F jn=zX>0?W[p[a]][p[b xO]:W[p q2][p[a xO]; f.ok xr=tail-(oldW[p[a]]/2)>=tau;in xr=jn-(oldW[p[a]]/2)>=tau;F jx=zX>0?sl xe:sr xe,jj=zX>0?sr xe:sl xe; room xr=troom xT troom,jj);f.floor xr=flat xT flat,jx);F z=jx xE y:(zX>0?V[p xe].pre:V[p xe].suc)){ F s=(zX>0?ix xp:n+1-ix xp)-x xB s>0)z xT z,s-1);qA z3 zX<0)mid xT mid,-s xk block xr=z; z3 zX<0)f.mid xr xT mid,flat xk F top x9 take=zt q9 qk=zt q9 qd xb F follow xf xE t=zt;t>=1;--t){ f.qk xr=qk xB f.ok xr)qk=t;follow xr=take xB in xr)take=t;}f.qk x8=qk xE t=zt-1;t>=1;--t){
z3 block[t xO<t)stack[top x7 t+1;jD top&&block[stack[top xU]>=t)--top; F qn xT t+xc room xr,zc xr),top?stack[top xU-1:zt);qd+=qn-t xB f.ok xr){ z3 zX>0)z1 u=t+1;u<=qn xa u)zY<X>(qu,qu+t,qu+u); qA z1 u=t+1;u<=qn xa u)zY<qv>(qu-u,qu-t,qu xk qA{ z3 zX>0)z1 u=follow xr;u<=qn;u=follow xV)zY<X>(qu,qu+t,qu+u); qA z1 u=follow xr;u<=qn;u=follow xV)zY<qv>(qu-u,qu-t,qu xk}I qd;} qf qt filtered(Y F*zc xt tau=F(-qa*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qH=zf;F qd=flank<1>(armF,zc,tau);qd+=flank<-1>(armR,zc,tau);F cap=n-qu; z1 t xn t<=qu xa t){cap xT cap,armR.mid xr);jD cap&&armF.floor[cap]<t)--cap xB!cap xY F qn xT zc xr,cap);qd+=qn xB armR.ok xr){z1 u xn u<=qn xa u)zY<X>(qu-t,qu,qu+u xk qA z1 u=armF.qk x8;u<=qn;u=armF.qk xV)zY<X>(qu-t,qu,qu+u xk zs=(zs*15+qd)/16;arcPairs+=zf-qH;arcWould+=qd;}qt scan(){qU=qQ=-1e100; Y F*zc=spanCap[zM(1000)<full?10:zM(10)];Y xo qu;F*p=xq xB zM(100)<swapprob){ xz xg 1,x);i<=xc x q9 n)z8{F l=le(p z5),r=ri(p z5);xC=l;j<=r xP{ z3 j<i-1 xJ ri(p xe)<i)Z;doSwap<qv>(j,i xk z3 j>i+1 xJ le(p xe)>i)Z;doSwap<X>(i,j xk}}} z3 arcMode==2||(arcMode&&zs>=arcGate&&zM(100)>=arcExact)){filtered(zc);I;}ll from=zf;F cap=n; z1 b=x+1;b<n xa b){cap xT cap,sr q2 jG!cap xY F qn xT b+xc cap,zc[b-x]),n); z3 le(p[b xO)>x q0 Z;zY<X>(x,b,b q0 xE d=b+2;d<=qn xa d xJ sl[d]<b-x xY qh bad=X; xC:V[p[d]].pre)z3 ix xe>x&&ix xe<=b){bad=qv;qi;}z3 bad xY zY<X>(x,b,d xk}cap=n; z1 b=x-1;b>0;--b){cap xT cap,sl[b xO jG!cap xY F beg xg b-xc cap,zc[x-b]),0 jG ri(p q2)<x)Z;
zY<qv>(b-1,b,x)xE a=b-2;a>=beg;--a xJ sr[a xO<x-b xY qh bad=X; xC:V[p[a xO].suc)z3 ix xe>b&&ix xe<=x){bad=qv;qi;}z3 bad xY zY<qv>(a,b,x xk}cap=n; z1 a=x-1;a>=0;--a){cap xT cap,sr[a xO);xC:V[p[a xO].suc)z3 ix xe>x)cap xT cap,ix xe-x-1 jG!cap xY F qn xT n,x+xc cap,zc[x-a]))xE d=x+1;d<=qn xa d xJ sl[d]<x-a xY zY<X>(a,x,d xk} zs=(15*zs+F(zf-from))/16 xs;F widthChord=36,probChord=9,topChord=6; ll chordWins x9 chordReps x9 chordPairs xb F jp=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qh cross(Repair&f,Y Move*zm=nullptr){Y xo D>0?f.qu:n-f.qu;F*p=xq; qg qT=[](F i){I D>0?i:n+1-i;};qg node=q1 i){I p[qT(i)];}; qg qx=q1 i,F j){I D>0?W[p z5][p[j xO]:W[p[n-j]][p[n-i xO];}; qg rm=[](F i){I D>0?sr z5:sl[n+1-i];};qg lm=[](F i){I D>0?sl z5:sr[n+1-i];}; qr Chord{F a,c,v,w;J key;};Chord list[10];F qd xb qg top=q1 a,F c){xG rm(a q0)I; z3 D>0?le(p[c xO)>a+1:ri(p[n-c])<n-a)I;F v=qx(a,c),w=qx(c,a jG zm xt zk xT v,w); z3 zk>=-x4 S/2||x4 code(zk)!=x4 now||!x4 js x8)I; zk==v?v+=x4 now*x4 S:w+=x4 now*x4 S xB xc v,w)<-x4 S/2)I; list[qd x7{a,c,v,w,0.};I;}z3 xc v,w)<-x4 S/2)I; J key=v+w-qx(a,a)-qx(c,c)-f.beta*xc 0,xc v,w))*.83+f.temp*jitter xm z3 qd==topChord&&key<=list[qd xU.key)I;F idx=qd<topChord?qd++:qd-1; jD idx&&list[idx xU.key<key){list[idx]=list[idx xU;--idx;}list[idx]={a,c,v,w,key};}xB zm){++ropen; F h[]={zm->a,zm->a+zm->d-zm->b,zm->d};xA<3 xP z1 k=j+1;k<3 xa k){ F a=D>0?h xe:n-h xu,c=D>0?h xu:n-h xe xB(jp==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c xk}qA z3 x<n){
z1 c=x+2;c<n xa c)top(x,c)xE a xb a<x-1 xa a)top(a,x xk F ml xH mr xf;qh won=X xE u xb u<qd xa u){ ++chordReps;qg[a,c,v,w,ignore]=list xV;F len=c-a,umax=a,hi=c xE d=c+1;d<=xc n,c+widthChord)xa d){ z3 lm(d)<len xY qh bad=X xB d>c q0 z1 y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qT(ix xp jG t>a&&t<=c){bad=qv;qi xs z3 bad xY hi=d;}z3 hi==c)Z;ml[c]=mr[c]=n; xz=c-1;i>a;--i){ml z5 xT ml[i xO,lm(i q0);mr z5 xT mr[i xO,rm(i q0 xk F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; z1 b=a+1;b<=xc c-1,a+widthChord)xa b){lim xT lim,rm(b)jG!lim xY z1 y:(D>0?V[node(b)].suc:V[node(b)].pre)xt t=qT(ix xp jG t<=c)umax xg umax,t xk z3 umax>b)Z; F qn xT{hi,b+lim,b+len+mr q2})xE d xg c q9 b+len-ml q2);d<=qn xa d xJ b==a+1&&d==c q0 Z; ++chordPairs;rpairs+=zm!=nullptr;F oy=D>0?po[d]-po q2:po[n-b]-po[n-d];F py=D>0?pp[d]-pp q2:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py jG qp.c+dc>B)Z;F m=qx(b,d),t=qx(d,b); F zk xT xc v,w),xc m,t)jG zk<-x4 S/2)Z; J z=v+w+m+t-qx(a,a)-qx(b,b)-qx(c,c)-qx(d,d)-f.coeff*dc-f.beta*xh-250000,xc zk,0))+f.temp*jitter xm z3 zm){++rok;z-=x4 toll x8*qa;} z3 f.qN&&z>f.qQ-f.jv)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t jG z>f.qQ){ f.jl=f.zA;f.zq=f.qk;f.qU=f.qQ;f.qQ=z;won=qv; z3 D>0){f.zA.a=a;f.zA.b=b;f.zA.c=c;f.zA.d=d;}qA{f.zA.a=n-d;f.zA.b=n-c;f.zA.c=n-b;f.zA.d=n-a;} F where=zk==v?a:zk==w?a+d-b:zk==m?d:a+d-c;f.qk=D>0?where:n-where xs}}z3 zm&&won)++rhits;I won;}
qe Learn{J out xH in xH err xb ll samples x9 refreshed xb qr Note{F x,y,w;J ql;}; Note notes[128];F qd x9 every=2100,zt xb F prior xf xH blend xn J rho=.039,qZ=.1,debt=.25,ridge=.03; qt init(){xz=0 z4 zv(prior z5,W z5,za W z5 xk qt sample(F k,J ql){ xo xl k],y=xl k xO;notes[qd x7{x,y,prior x6,ql};}qt finish(qh truncated){ J jm=notes[qd xU.ql;xz=qd-1;i>=0;--i){qg[x,y,w,ql]=notes z5 xB i+1<qd||!truncated){ J gap=(jm-ql)*qx;J estimate=(-w+out z9+in xp jG estimate>qZ*qa){ J e=zE(gap-estimate,-qa,qa)xa samples;err+=abs(e); out z9=zE((1.-rho*ridge)*out z9+rho*e,-debt*qa,debt*qa); in xp=zE((1.-rho*ridge)*in xp+rho*e,-debt*qa,debt*qa xk}jm xg jm,ql xk qd xb} qt sync(xJ steps-zt<every)I xa refreshed;zt=steps; F x xH y xf;xz=0 z4 x x2 F(out z5),y x2 F(in z5); xz=0 z4 xA z6 j)W xQ=prior xQ-x z5-y xe; F*p=xq;xz=0 z4 oldW[p z5]=W[p z5][p[i xO]xs qe Flux{ qE F CAP=4096,ITEM=CAP*4,HASH=8192;zz U=zZ;qr Mask{U a[8]{}; qt set(F i){a[i>>6]|=U(1)<<(i&63 xk qt del(F i){a[i>>6]&=~(U(1)<<(i&63)xk qh has(F i)Y{I(a[i>>6]>>(i&63))&1;}qh zK(Y Mask&b)Y{ U v xb xA<8 xP v|=a xe&b.a xe;I v!=0 xs;qr zN{Mask qM,zG;U pre[16],zl;F d,jn,alt; qh anchor;};qr zr{ll dc;J val;jh zi;F zh,group,k,qk;};zN GA[CAP],GB[CAP]; zr pool[ITEM],zu[CAP];F links xf[CAP],qT[HASH],ji,groups;Mask need xH qY xH due xH cand xf; F succ xf xH cnt xf;U token xH op xH table[64][256]; J w xf xH arc xH mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qh rev; F jq=7,sequence xb J zR x9 freedom=89;J ja=0.,late=.862;
F beam=640,radius=120,zc=12,preserve xn qf F rk(F x){I rev&&x?n+1-x:x;} ll trials x9 joined x9 scans x9 survive x9 je x9 wins xb J tangent,gain;zD ze; F atB xH rankB xH preB xH sucB xf;qh weighted=X;J share=.285,shift=0.,bval xf;qt zq(){shift=0.; xD){xo ze.a[rk(t)],k=rk(ix z9);atB xr=k;rankB xu=t;preB xu=atB[t xU;sucB[atB[t xU]=k;} sucB[atB[n]]xb xz=0 z4{J v xg mean,w z5[sucB z5]);bval x2 v;shift+=share*(v-arc z5 xk} qf J credit(F k,Y Mask&r){xo sucB xu;J a=k==n||r xX k q0?arc xu:mean; J b=!x||r xX x)?bval xu:mean;I a+share*(b-a xk qf F diffB(Y zN&z,F t,F k){ I z.alt+z.qM xX atB xr)-(rankB xu<=t xk qt prepare(xt*p=xq; zN&jA=GA x8;jA={};jA.anchor=qv;jA.jn xb zu x8={0,0.,0.f,0,0,0,-1};groups xn J q=q5 xh qp.g,1);coef xg qp.g,1)*invB;mean=0.;U x=1399123439;xz=0 z4{ qY x2{};due x2{};need x2{};cand x2{};cnt z5 xb F u=p[rk(i)]; op x2 rev?(U(V xV.o)<<32)+V xV.p:(U(V xV.p)<<32)+V xV.o;x^=x<<13;x^=x>>7;x^=x<<17;token x2 x;xA z6 j){ F v=p[rk(j)];F r=rev?E[v]xV.e:E xV[v].e;w xQ=(rev?W[v]xV:W xV[v])+lround(q5 qx*r)-q*r; z3 w xQ>=qa*gate||j==i q0 cand z5 xS j xk arc x2 w z5[i==n?0:i xO;mean+=arc z5;} mean=mean/(n q0+impair*qa;zq xm xx{F u=p[rk(i)];Y Node&h=V xV; due[rev?n+1-h.l:h.r]xS i);qY[xh rev?n+1-h.r:h.l,i-radius)]xS i);Y qg&pred=rev?h.suc:h.pre; z3 pred.jg())jA.zG xS i)xE v:pred){ F j=rk(ix[v]jG!need z5 xX j)){need z5 xS j);succ xe[cnt xe x7 i xs jA.qM xS i);jA.zl^=token z5;} zu x8.val=shift-credit(0,jA.qM)xE t=2;t z6 t)z1 q xb q<8 xa q)qY xr.a[q]|=qY[t xU.a[q];
U jk xb xC q4{xG(j&31))jA.pre[j/32]=jk;jk+=op xe;} xA<=n/8 xP z1 k xn k<256 xa k xt i=j*8+qo(k);table xe xu=table xe[k&(k-1)]+(i<=n?op z5:0 xk }qf U qH(Y zN&g,F k xt i=k>>5,b=i*4;qK r=qK(g.qM.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); I g.pre z5+table q2[r&255]+table[b xO[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qe Fare{ J share=.41,cap=1.25;jh jm xf xf;qt init(){xx{ xo xl rk(i)],r=rev?n+1-z7 l:q3;ll qL xb z1 t=n;t>=i;--t xJ t<r&&!need[t xO xX i)){ qL+=ll(F(op z5))*F(op[t xO>>32)-ll(F(op z5>>32))*F(op[t xO);qL xg qL,0LL xk qA qL xb jm xr x2 jh(share*xc cap*qa,coef*qL)xk}}qf J subtotal(Y zN&g,F t,F jw){ z3 jw>t)I 0.;J q=0.;xz=jw>>6;i<=(t>>6)z8{ U qS=g.qM xM xB i==t>>6)qS&=~U(0)>>(63-(t&63)); jD qS){q+=jm xr[64*i+qs(qS)];qS&=qS-1 xs I q xs qf jh trim(){ z3 ji<=beam)I-1e30f; qO(pool,pool+beam,pool+ji,[](Y zr&a,Y zr&b){I a.zi>b.zi;});ji=beam; I pool[beam].zi;}qh optimize(x5 J old=qB;prepare xm Fare::init xm zN*qN=GA,*qk=GB; xD xJ xN ji xb jh worst=-1e30f xE g xb g<groups xa g){ xG(g&255)&&xN zN&z=qN[g]xa scans;F f x9 qF xb xw 8 z8{ U qS=z.qM xM xB!f&&qS)f=i*64+qs(qS);U d=qS&due xr xM xB d){ z3 qF||(d&(d-1))){qF=-1;qi;}qF=i*64+qs(d xk}z3 qF<0)Z; z3 t-f>radius xJ qF&&qF!=f)Z;qF=f;}J fare=Fare::subtotal(z,t,f); F d=z.d+z.qM xX t);qg add=q1 k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k jG xc nd,bd)>zc)I; U a=qH(z,k);ll diff=ll(F(op xu))*F(a>>32)-ll(F(a))*F(op xu>>32);J val=-1e100;F sel=-1;
z1 h=z.jn;h>=0;h=zu[h].qk){++joined;J r=zu[h].val+w[zu[h].k]xu xB r>val)val=r,sel=h;} val-=coef*diff xB z.qM xX k-1))val+=(1.-share)*(mean-arc[k xU); F b=preB xu xB z.qM xX b))val+=share*(mean-bval q2 jG t==n)val+=w xu x8-credit(k,z.qM); J env=weighted?nd+share*(bd-nd):J(xc nd,bd)); jh zT=val+fare-(k<=t?Fare::jm xr xu:0.f)+qa*env*(gamma+quad*env); z3 preserve&&((k==t&&z.anchor)||(k==atB xr&&!z.alt)))zT=1e30f xB zT<worst)I; pool[ji x7{zu[sel].dc+diff,val,zT,sel,g,k,nd}xB ji==ITEM)worst=trim(xk xB qF){ z3 z.zG xX qF)&&qY xr xX qF))add(qF xk qA{xw 8 z8{ U qS=z.zG xM&qY xr xM xB!qS)Z xB gate>-9.){U can xb z1 h=z.jn;h>=0;h=zu[h].qk)can|=cand[zu[h].k]xM xB i==f/64)can|=U(1)<<(f&63);qS&=can;} jD qS xt k=i*64+qs(qS);qS&=qS-1;add(k xk}}}xG ji xd trim xm survive+=ji; z3 t==n xY zL(qT,0,za qT);groups xb z1 h xb h<ji xa h){qg u=pool[h];F k=u.k; links xr[h]=(u.zh<<9)+k;Y zN&z=qN[u.group];Mask r=z.qM;r.del(k); U zl=z.zl^token xu;F idx=zl&(HASH-1);jD qT[idx]){qg&old=qk[qT[idx]xU; z3 old.zl==zl&&!memcmp(&old.qM,&r,za r)xY idx=(idx q0&(HASH-1 xk xG qT[idx]){ zN&y=qk[groups];qT[idx]=++groups;y=z;y.zl=zl;y.qM=r;y.alt=diffB(z,t,k); y.d=u.qk;y.jn=-1;y.anchor=!y.d;y.zG.del(k);xw cnt xu z8{ F v=succ xu z5 xB!r.zK(need[v]))y.zG xS v xk xz=(k>>5)+1;i<=n/32 z8 y.pre z5-=op xu;} zN&y=qk[qT[idx]xU;u.qk=y.jn;y.jn=h;u.val-=credit(k,r);zu[h]=u;}swap(qN,qk xk ++je;tangent=-1e90;F at=-1; xw ji z8 z3 pool z5.val>tangent&&qp.c+pool z5.dc<=B)tangent=pool z5.val,at=i xB at<0 xd
zD trial=qp;trial.a[rk(n)]=xl rk(pool[at].k)]; xz=n-1,h=pool[at].zh;i;--i xt z=links z5[h];trial.a[rk(i)]=xl rk(z&511)];h=z>>9;}trial.zI xm z3 trial.ql()>qB+1e-14){++wins;qL=trial;qB=trial.ql xm gain+=100.*(exp(qB)-exp(old))/(Q+100000*(n-1)xk xZ}qh recorded=X;qt capture(J qI){ xG recorded&&qI>=.25){ze=qL;recorded=qv xs qt final(x5 J qw=xi; z3 qw+.004>=qn)I;qp=qL;zj xm zR=0. xB!recorded)ze=qp;xx{xo xq z5; zR+=xc i-le(x),120)+xc ri(x)-i,120 xk zR*=.5/n xB zR>freedom)I; J stop=qw+(qn-qw)*(zR>53?.55:.92);J factor=sqrt(480./n)*zE(sqrt((stop-qw)/.49),.25,1.1); F qX=zE(F(beam*factor),64,1800),miss xb J pace=0.;xw jq z8{J a=xi,jx=stop-a; z3 jx<.004||miss>=3 xY rev=(i+sequence)&1;qp=qL;zj xm weighted=i>=3;beam=qX xB i>=2){ beam=zE(F(qX*(.72+uni()*.93)),64,2048);radius=43+zM(137);gate=-.95-.55*uni xm gamma=-.038-.14*uni xm impair=-.095-.215*uni xm quad=-.004-.018*uni(xk z3 pace>0 xJ jx<pace*74 xY beam xT beam,F(xc 3000.,jx*.82/pace))xk J mark=qB xB!optimize(stop)xY J speed=(xi-a)/beam; pace=pace?.4*pace+.6*speed:speed xB qB>mark+1e-14)miss xb qA++miss;}ja+=xi-qw xs qe Site{ J ql xH avg;J bonus(F t){I zE(.83*ql xr,-.65*qa,.65*qa xk qt note(F t,J qk){J y xg 0.,qk)-xh 0,-W[xl t]][xl t xO]); J a=zE(y,-2.*qa,2.*qa);avg+=.0017*(a-avg);ql xr+=.116*(a-avg-ql xr xk}qe qW{ F mode=1,maxBack=5;J margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; qr Pending{Move zS,other;F jo,qX,qd;J zB,alt;qh valid;
qt reverse(x4 Book&book){book.undo(qX);F a=zS.a,b=zS.b,c=zS.c,d=zS.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval xm m.apply xm xz:{a,b,c,d})jF; --Learn::qd xs;}F ctrl=7;J heat=.275,gumb=.067,wide=.94;J goal=.47,tmax=.59,targetEnd=.024,cut=.32; J coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;qe Cup{ qE F K=4;F zO xH qZ xH zy,nxt xH target xf xH degree xf;F q,task[K]xH qm[K]; qh augment(F i){z1 k xb k<degree z5 xa k xt j=target z5 xu xB qZ xe==zy)Z; xG zO xe){zO xe=i;I qv xs z1 k xb k<degree z5 xa k xt j=target z5 xu xB qZ xe==zy)Z; qZ xe=zy xB augment(zO xe)){zO xe=i;I qv xs I X;}qh cover(qh){xx{ zO x2 nxt x2 degree z5 xb xC=i+1;j z6 j){ xo xq z5,y=xq xe xB zF x6||q3<=xK l)target z5[degree z5 x7 j xs xz=n;i;--i){++zy;augment(i xk q xb xx z3 zO z5)nxt[zO z5]=i;qA++q; z3 q>K||q<2 xd q xb xx xG zO z5){qm[q]xb xC=i;j;j=nxt xe)task[q][++qm[q]]=xq xe xa q;}I qv xs qe Loom{zz Byte=qK char;qE J neg=-1e90;qE F cap=80000000; F d[4],x[4]xH ch xH r xH O[4]xH P[4]xH lo[4]xH hi[4]xf; F dep[4][4]xH qJ[4]xH finish[4]xH beg xH L xH H xf; F bot xf xH top xf xH zy xf xH rank0 xH jx[4][4]xH jj[4][4]xf;qr Arena{F r x9 m x9 c xb unique_ptr<J[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>zP;qt reserve(F a,F b,F t){ z3 r<a)buf.zj(),buf.zj(new J[r=a]jG m<b)addr.zj(),addr.zj(new F[m=b]); z3 c<t)zP.zj(),zP.zj(new Byte[c=t]xk}arena;J a xf xH b xf xH z xf xH w xf xH co; F why,zb,rows,ja;qf J fee(F i,F k,F y){
I co*(ll(O z5[d z5]-O z5 xu)*xK p-ll(P z5[d z5]-P z5 xu)*xK o xk qt setup(F rad xt id[]={0,1,2,3}; xw Cup::q z8 xA<i xP z3 Cup::qm[id z5]>Cup::qm[id xe])swap(id z5,id xe); xw 4 z8{d x2 i<Cup::q?Cup::qm[id z5]:0 xE u xn u<=d z5 xa u){ F y=x z5 xV=Cup::task[id z5]xV;ch xp=i;r xp=u;O z5 xV=O z5[u xU+xK o;P z5 xV=P z5[u xU+xK p xs xw 4 z8{z1 u xn u<=d z5 xa u xt y=x z5 xV;lo z5 xV xg xK l,lo z5[u xU q0; xA<4 xP dep xQ xV=dep xQ[u xU xE p:xK pre)dep z5[ch[p]]xV xg dep z5[ch[p]]xV,r[p]xk hi z5[d z5]=n xE u=d z5;u;--u)hi z5[u xU xT V[x z5 xV].r,hi z5 xV)-1;}F m xb xx{ F y=xq z5;rank0 xp=i xB ch xp)beg[++m]=i;}beg[m xO=n+1;xC xn j<4 xa j xt k xb z1 u xb u<=d xe xa u){ z3 u>rad)lo xe xV xg lo xe xV,rank0[x xe[u-rad]]jG u+rad<d xe)hi xe xV xT hi xe xV,rank0[x xe[u+rad xO]-1); jD k<d x8&&dep x8 xe[k xO<=u)++k;qJ xe xV=dep xe x8 xV;finish xe xV=k xs jH<4 z8 xC xn j<4 xP z3 i!=j xt a x9 b xb z1 u xb u<=d z5 xa u){ jD a<=d xe&&(hi xe[a]<lo z5 xV||a<dep xQ xV))++a;jD b<d xe&&lo xe[b xO<=hi z5 xV&&dep xe z5[b xO<=u)++b; jx xQ xV=a;jj xQ xV=b xs F l x9 h xb xz xb i<=m z8{jD h<d x8&&lo x8[h xO-h-1<=i)++h; jD l<d x8&&hi x8[l]-l<i)++l;L z5 xg l,beg[xh 0,i-rad)]-i);H z5 xT h,beg[xc m,i+rad)xO-1-i xk J g xg 1,qp.g);co=g*invB;qg qP=q1 u,F v){I E xV[v].g-q5 g*E xV[v].e;}; z1 v xn v z6 v){J qX=qP(x[ch[v]][r[v]xU,v)xE u xb u z6 u)w xV[v]=qP(u,v)-qX;} z1 u xb u z6 u)z1 k xb k<=d x8 xa k){a xV xu=w[x x8 xu]xV;b xV xu=w xV[x x8 xu];z xV xu=fee(0,k,u xk}
zz D2[[gnu::vector_size(16)]]=J;zz I2[[gnu::vector_size(16)]]=long long; qf D2 load(Y J*p){D2 v;zv(&v,p,16);I v;} qf I2 readTag(Y ll*p){I2 v;zv(&v,p,16);I v;} qf qt store(qt*p,Y qg&v){zv(p,&v,16 xk qf D2 mx(D2 x,D2 y){I x>y?x:y;} J solve(F rad,zD&out,x5 zb=rows=ja=why xb xG Cup::cover(X)||Cup::q>4){why=2;I neg;} setup(rad);F K=d x8 q9 A=d[1]q9 B=d[2]q9 C=d[3]q9 sz=B*C*K;arena.reserve(4*sz,A*B*C,xc cap,A*sz)); J*buf=arena.buf.get xm F*addr=arena.addr.get xm Byte*zP=arena.zP.get xm zL(zy,-1,za zy); F v[4]={},step[]={0,0,C,1}xE&u=v[1];u<A xa u) z1 v2=jx[1][2]xV;v2<=jj[1][2]xV xa v2){v[2]=v2; z1 v3 xg jx[1][3]xV,jx[2][3][v2]),e xT jj[1][3]xV,jj[2][3][v2]);v3<=e xa v3){ xG(rows++&1023)&&xi>=qn){why xn I neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; jH<4 z8{F j=v z5;l xg l,xh qJ xQ,lo xQ-h));p xT p,xc finish xQ,hi xQ-h)xk z3 l>p)Z xB zb+p-l+1>cap){why=3;I neg;}addr[u*B*C+id]=zb-l;Byte*qV=zP+zb; zb+=p-l+1;ll tag xf;zL(tag+l,0,(p-l q0*za(ll));J*dst=buf+id*K; F zt[]={0,x[1]xV,x[2][v2],x[3][v3]};jH<4 z8{J*row=dst+i*sz xB!v z5){ fill(row+l,row+p q9 neg jG!h)row x8 xb Z;}F j=v2-(i==2),k=v3-(i==3); z3 zy xe xu!=u-(i==1)){fill(row+l,row+p q9 neg);Z;}F ll xg l,bot xe xu),rr xT p,top xe xu); z3 ll>rr){fill(row+l,row+p q9 neg);Z;}fill(row+l,row+ll,neg);fill(row+rr q9 row+p q9 neg);F y=zt z5;J f xb z1 c xn c<i xa c)f+=fee(c,v[c],y);J d1=i==1?0:w[zt[1]]xp,d2=i==2?0:w[zt[2]]xp,d3=i==3?0:w[zt[3]]xp; J*src=dst-step z5*K;F k0=ll;z2;k0<rr;k0+=2 xt k=k0;
D2 e0=load(src+k)+load(a xp+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z xp+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))xk z1 k=k0;k<=rr xa k){ J e0=src xu+a xp xu,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0 xg e0,e1),p1 xg e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row xu xg p0,p1)+z xp xu+f;tag xu|=t<<(i*2 xk} dst[l]=h?neg:0.;qV x8=tag[l]xE k=l+1;k<=p xa k){ J e0=dst[k xU,e1=dst[sz+k xU+b[zt[1]]xu,e2=dst[2*sz+k xU+b[zt[2]]xu,e3=dst[3*sz+k xU+b[zt[3]]xu; J p0 xg e0,e1),p1 xg e2,e3);qV[k-l]=tag xu|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst xu xg p0,p1 xk++ja;zy[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p xs J qL=neg;F h=-1; xw 4 z8 z3 buf[(i q0*sz xU>qL)qL=buf[(i q0*sz xU,h=i xB h<0){why=4;I neg;} xw 4 z8 v x2 d z5;out=qp xE t=n;t;--t xt where=addr[(v[1]*B+v[2])*C+v[3]]+v x8;
#line 475 "GT.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g xg 1,qp.g),real=out.g-qp.g-co*(out.c-qp.c)-g*q5(out.e-qp.e);I real xs qe Loom{ F radius=8,passes,wins,all;J spent,saved;qh small(xt stack[4],c xb xx{ xo qL xM,j xb z2;j<c xa j xt z=stack xe xB zF[z]z9||V[z].r<=z7 l xY}z3 j==c xJ c==4 xd stack[c x7 x xs xZ}qt run(x5 J qJ=xi xB qJ+.01>=qn||!small())I;qp=qL; xG Cup::cover(X))I;F zb xn xw Cup::q z8 zb*=Cup::qm z5+1; F rad=zb<(qn-qJ)*25.e6?n:xc n,radius);F miss xb xw 20&&miss<2&&xi+.005<qn z8{zD out; J gain=solve(rad,out,qn-.003 jG why)qi xa passes;all+=rad==n; z3 gain>1.e-8&&out.c<=B&&out.ql()>qB+1.e-13){J old=qB;qp=out;zC()xa wins;miss xb saved+=100.*(exp(qB)-exp(old))/(Q+100000.*(n-1)xk qA{z3 rad==n xY rad xT n,rad*2)xa miss xs spent=xi-qJ xs qe qz{ zz Bits=bitset<N>; qE F W=13,H=4; qr Fixture{F zx xf[H]={},qd xF,lo xF,hi xF;}; qr zr{ll c,tail;F g,r,qV;}; qr Step{F ze;uint16_t item;}; qr Cell{x3 zr>h[H];}; qr Cover{ll o,p;Bits qZ;}; F jb,softEdges,ignored,contexts,expanded,je,accepts,statesUsed,fullLayers,countExtra; F horizonLo xf[H],horizonHi xf[H],extraDrop,arenaMax,arenaCollect; J zB,witness; F mn xf xf; qf J ql(zr a){I(a.g==0&&n>1?-60.:log(J(xh 1,a.g))))-a.c*invB-q5 a.r;} qh addSource(Fixture&f,Y zD&qX,Y zD&donor,F cap,x5 F pos xF,windows xF; xD){pos[qX.a xr]=t xE u=f.lo xr;u<=f.hi xr xa u)++windows xV;} Bits qZ;x3 x3 F>>ciclos; xD)xG qZ xr){ jE v; xC=t;!qZ xe;j=pos[donor.a xe]){qZ xS j);v x0 j xk z3 v xj>1)ciclos x0 zA(v)); } qg qP=[&](Y jE&v xt val xb z1 t:v)val+=abs(t-pos[donor.a xr]);I val;};
sort(ciclos xv,ciclos xW,[&](Y qg&a,Y qg&b){I qP(a)<qP(b xk); z2 Y qg&row:ciclos){ z3 xN F zg xF;qh room=qv; z1 t:row){xo donor.a xr xB f.qd xr>=H){room=X;qi;} z3 t<q7){++zg xr;--zg[q7];} z3 t>f.q6){++zg[f.q6 xO;--zg[t xO;} } z1 p=1,d xb p<=n&&room xa p){d+=zg[p]xB windows[p]+d>cap)room=X;} xG room){++ignored;Z;} z1 t:row){xo donor.a xr,k xb jD k<f.qd xr&&f.zx xr xu!=x)++k; z3 k==f.qd xr)f.zx xr[f.qd xr x7 x,++softEdges; q7 xT q7,t);f.q6 xg f.q6,t); } z1 p=1,d xb p z6 p){d+=zg[p];windows[p]+=d;} } xZ } F graph_cycles,graph_accepted,graph_max; qt graphPorts(Fixture&f,Y zD&a,F cap,J qn,F flavor){ qr Arc{F t;jh qx;}; qr Word{F n;F t[10];jh qx;}; F O xF,P xF,win xF,diff xF;Y J G xg 1,a.g),R=G*.000002; Y J c=G*invB*(flavor?.42:1.07); xx{xo a xM;O x2 O jI+z7 o;P x2 P jI+z7 p xa diff[q7];--diff[f.q6 xO;} xz=1,z=0 z4 z+=diff z5,win x2 z; x3 pair<jh,F>>zn;x3 Arc>arrows xf; qg choose=[](Y Arc&a,Y Arc&b){I a.qx>b.qx;}; xx{ xG(i&7)&&xi+.005>=qn xY Y xo a xM;qg qX=E[a.a jI]z9+E z9[a.a[i xO]; qg&s=arrows z5; xC xg z7 l,i-148);j<=xc q3,i+148)xP z3 j!=i){ Y F u=a.a[j xU,v=a.a[j xO;  qg now=E[u==x?0:u]z9+E z9[v==x?0:v];qg d=now-qX; ll LEFT=O[j xU-(i<j?z7 o:0),RIGHT=P[n]-P xe-(i>j?z7 p:0); ll qP=ll(LEFT-O jI)*z7 p+ll(RIGHT-P[n]+P z5)*z7 o; J r=d.g-R*d.e-c*qP+190.*xc 19,abs(i-j)); z3 r>-60000.)s x0{j,jh(r)}); } Y F K=12 xB s xj>K){qO(s xv,s xv+K,s xW,choose);s.resize(K xk xG s.jg()){sort(s xv,s xW,choose);zn.zo(-s x8.qx,i xk }
F K xT 34,F(zn xj)jG K<F(zn xj))qO(zn xv,zn xv+K,zn xW);zn.resize(K);sort(zn xv,zn xW); qg zi=[](Y Word&a,Y Word&b){I a.qx>b.qx;}; x3 Word>zw,qp,qk;x3 zZ>qZ; z2 qg[_,v]:zn){ z3 xi+.0005>=qn xY qp={{1,{v},0.}}; z1 k xn k<=8&&!qp.jg()xa k){ qk.jt xm z2 Y qg&a:qp)z2 qg[x,ql]:arrows[a.t[k xU]){ z3 x==v&&k>=3){ Word w=a;w.qx=(w.qx+ql)/k+520.f*k; qg i=min_element(w.t,w.t+k);rotate(w.t,i,w.t+k); zZ key=0xa740932458ac09bULL; xA<k xP key=(key^w.t xe)*0x9E3779B185EBCA83ULL; z3 find(qZ xv,qZ xW,key)==qZ xW)qZ x0 key),zw x0 w); }qA z3 k<8&&a.qx+ql>-100000.&&find(a.t,a.t+k,x)==a.t+k){ Word w=a;w.t xu=x;w.n=k+1;w.qx+=ql;qk x0 w); } } z3 qk xj>10){qO(qk xv,qk xv+10,qk xW,zi);qk.resize(10 xk qp.swap(qk); } } graph_cycles+=zw xj; Y F N0 xT 44,F(zw xj)jG N0<F(zw xj))qO(zw xv,zw xv+N0,zw xW,zi);zw.resize(N0);sort(zw xv,zw xW,zi); F employed xb z2 Y qg&w:zw){ z3 employed>=11||xi>=qn xY F d xF,newslots xb qh merge=qv; xw w.n z8{ Y xo a.a[w.t z5],j=w.t[(i q0%w.n]; z3 find(f.zx xe,f.zx xe+f.qd xe,x)==f.zx xe+f.qd xe){ z3 f.qd xe>=H){merge=X;qi;}++newslots; } z3 j<q7)++d xe,--d[q7]; z3 j>f.q6)++d[f.q6 xO,--d[j xO; } xG merge||!newslots)Z; xz=1,z=0 z4{z+=d z5 xB win z5+z>cap){merge=X;qi xs xG merge)Z; xz=1,z=0 z4 z+=d z5,win z5+=z; xw w.n z8{ Y xo a.a[w.t z5],j=w.t[(i q0%w.n]; z3 find(f.zx xe,f.zx xe+f.qd xe,x)==f.zx xe+f.qd xe)f.zx xe[f.qd xe x7 x,++countExtra; q7 xT q7,j);f.q6 xg f.q6,j); } ++employed xa graph_accepted;graph_max xg graph_max,w.n); } }
qh dominates(Y zr&a,Y zr&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;} qh above(Y zr&a,Y zr&b,F Lo,F Hi){ z3 dominates(a,b))xZ
#ifdef SLOT_CORRIDOR
z3 a.c>b.c xd zz W=__int128_t; Y W loss=W(a.c-b.c)*500000+W(a.r-b.r)*B,scale=W(B)*500000; z3 a.g==b.g)I loss<=0; Y ll s=a.g>b.g?Hi:Lo,x=a.g+s,y=b.g+s; xG x xd xG y)xZ Y qh yes=a.g>b.g?2*W(x-y)*scale>=loss*(x+y):W(x-y)*scale>=loss*x; z3 yes)++extraDrop; I yes;
#else
I X;
#endif
} qt add(x3 zr>&a,zr q,F cap,J scale,F actor,x3 Step>&p,F Lo,F Hi){ z2 Y qg&v:a)z3 above(v,q,Lo,Hi))I; jr w xb z2 jr j xb j<a xj xP xG above(q,a xe,Lo,Hi))a[w x7 a xe;a.resize(w);
#ifndef SLOT_ARENA
p x0{q.qV,uint16_t(actor)});q.qV=F(p xj)-1;a x0 q);
#else
a x0 q);
#endif
z3 cap<1||a xj<=jr(2*cap))I; x3 pair<J,F>>xy;x3 zr>b;x3 qK char>qZ(a xj); Y J c=scale*invB,r=scale*.000002; z1 k xb k<5 xa k){ Y J v=k==0?0.52:k==1?1.43:k==2?3.4:1.;Y J s=k==3?2.:k==4?.35:1.;xy.jt xm xA<F(a xj)xP{qg f=a xe;xy.zo(-(f.g-c*v*f.c-r*s*f.r),j xk sort(xy xv,xy xW);xz x9 x xb i<F(xy xj)&&x<xh 1,cap/5)z8 xG qZ[xy z5.qU]){ qZ[xy z5.qU]xn b x0 a[xy z5.qU])xa x; } } a.swap(b); }
#ifdef SLOT_ARENA
qh collect(x3 Step>&p,x3 Cell>&a,Y jE&qN,x5 z3 xi+.003>=qn xd jE keep(p xj,-1);keep x8 xb z1 m:qN)z2 qg&v:a[m].h)z2 qg u:v){ xC=u.qV;j>0&&keep xe<0;j=p xe.ze)keep xe xb } jr j xn z2 jr i xn i<p xj z8 z3 keep z5==0){qg u=p z5;Y F f=keep[u.ze]xB f<0 xd p xe={f,u.item};keep x2 j++; } z1 m:qN)z2 qg&v:a[m].h)z2 qg&q:v xJ keep[q.qV]<0 xd q.qV=keep[q.qV];} p.resize(j)xa arenaCollect;xZ }
#endif
qh run(zD&out,Y zD&qX,Y zD&b,Y zD&c,F w,F cap,J qn,F mutant=0){ Y J arrival=xi xB w<2||w>W||qn-arrival<.0048||n<3 xd Fixture f;F zX xF,qT xF,closing xF,lives xF;jE opens xH closes xf; xx{Y xo qX xM;q7=f.q6=i;f.zx z5 x8=x;f.qd z5 xn} addSource(f,qX,b,w,qn);addSource(f,qX,c,w,qn); z3 mutant>=3&&xi+.017<qn)graphPorts(f,qX,w,xc qn-.009,xi+.037),mutant==4);

F alternatives xb xx{opens[f.lo z5]x0 i);closes[f.hi z5]x0 i);alternatives+=f.qd z5-1;} z3 alternatives<3||qn-xi<.0028 xd
#ifdef SLOT_CORRIDOR
F sumLo x9 sumHi xb z1 h xb h<f.qd[n]xa h)horizonLo[n][h]=horizonHi[n][h]xb z1 t=n-1;t>=1;--t){ F baseLo=INT_MAX,baseHi xb xw f.qd xr z8{ F l=INT_MAX,r xb Y F u=f.zx xr z5; xA<f.qd[t xO xP{Y F e=E xV[f.zx[t xO xe].g;l xT l,e);r xg r,e xk horizonLo xr x2 sumLo+l;horizonHi xr x2 sumHi+r;baseLo xT baseLo,l);baseHi xg baseHi,r); } sumLo+=baseLo;sumHi+=baseHi; }
#endif
F zp x9 qS xb xx{ z1 x:opens z5 xt j=qo((qK)(zp q0&~(qK)zp);qT z9=j;zp|=1<<j;qS xg qS,j+1 xk z3 qS>w xd lives x2 zp; z1 x:closes z5)closing z5|=1<<qT z9;zp&=~closing z5; } jb=qS; Y F M=1<<qS;x3 Cell>a(M),b0(M);jE zJ{0},qk,qZ(M); x3 Step>qV;qV.reserve(2048);qV x0{-1,0}); ll totalP x9 floor x9 tail xF; xx{ xG(i&7)&&xN totalP+=xR p;mn z5 z5 xb xC xn j<i xa j xt v xT xR o*V xe.p,V xe.o*xR p);mn xQ=mn xe x2 v;tail z5+=v;tail xe+=v;floor+=v;} } Bits closed;ll closedO x9 closedP xb J baseValue xg{qX.ql(),b.ql(),c.ql()}),qL=baseValue;zr ans{}; a x8.h x8 x0{Cbase,floor,Q,0,0});f.qd x8 xn xD){ z3 xi>=qn||qV xj>800000 xY arenaMax xg arenaMax,F(qV xj));
#ifdef SLOT_ARENA
z3 qV xj>235000&&!collect(qV,a,zJ,qn)xY
#endif
z1 x:opens xr)zX[qT z9]=x; z1 p:qk)z2 qg&v:b0[p].h)v.jt xm qk.jt xm Y F dro=closing xr;F tick xb z3 t>1&&zJ.jg()xY z1 m:zJ){ z3(++tick&7)==0&&(xi>=qn||qV xj>800000)xY Bits ja=closed;ll O=closedO,P=closedP; z1 f=m;f;f&=f-1){xo zX[qo((qK)f)];ja xS x);O+=z7 o;P+=z7 p;} ++contexts; z1 k xb k<f.qd xr xa k){ Y xo f.zx xr xu,bit=1<<qT z9,chosen=m|bit; z3(m&bit)||(chosen&dro)!=dro||(anc z9&~ja).any())Z; ll mind=tail z9 xE m0=m;m0;m0&=m0-1)mind-=mn z9[zX[qo((qK)m0)]]; Y ll fee=O*z7 p,across=(O+z7 o)*(totalP-P-z7 p); Y F j=chosen&~dro xB qZ xe!=t){qZ xe=t;qk x0 j xk z1 z xb z<f.qd[t xU xa z){ Y qg e=E[f.zx[t xU[z]]z9; z2 Y qg&u:a[m].h[z]){ zr q{u.c+fee,u.tail-mind,u.g+e.g,u.r+e.e,u.qV}; z3 q.c+q.tail+across>B)Z xa expanded; z3 t==n){J v=ql(q jG v>qL+1.e-13){qL=v;qV x0{q.qV,uint16_t(x)});q.qV=F(qV xj)-1;ans=q xa accepts xs qA add(b0 xe.h xu,q,cap,xh{qX.g,b.g,c.g}),x,qV,horizonLo xr xu,horizonHi xr xu); } } } } z3 xi>=qn||qV xj>800000 xY z3 t==n){++je;qi;}
#ifdef SLOT_ARENA
z1 m:qk)z1 k xb k<f.qd xr xa k)z2 qg&q:b0[m].h xu){ qV x0{q.qV,uint16_t(f.zx xr xu)});q.qV=F(qV xj)-1; }
#endif
z1 x:closes xr){closed xS x);closedO+=z7 o;closedP+=z7 p;xC q4 tail xe-=mn xe z9;} a.swap(b0);zJ.swap(qk);statesUsed xg statesUsed,(F)zJ xj); } zB+=xi-arrival; z3 qL<=baseValue+1.e-13 xd xz=n,h=ans.qV;i>=1;--i xJ h<=0 xd Y qg u=qV[h];out xM=u.item;h=u.ze;} out.zI xm z3 out.c!=ans.c||out.g!=ans.g||out.e!=ans.r||ans.tail||out.c>B xd Bits t;xx{xo out xM xB x<1||x>n||t z9||z7 l>i||q3<i||(anc z9&~t).any()xd t xS x xk witness=qL-baseValue;xZ } } qt chained(J qn xJ xi>=qn)I;qp=qL;zj xm initW xm Learn::init xm xw 4096 z8{noise x2-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)xk J qJ=xi,blockT=heat*qa;xz=0 z4 jF; F accepted x9 attempt xb ll improves x9 turn x9 stuck x9 same x9 zy xb J now=qJ;jD qv){ z3(chains&15)==0||zf-zy>=250000){now=xi;zy=zf;}z3 now>=qn)I; J qI=(now-qJ)/(qn-qJ);static qh graph=X; xG graph&&qI>.43&&n>=38&&qn-now>.345){ graph=qv;zD q;Y J st=xi;F mode=3; z3 qz::run(q,qL,qL,qL,11,19,xc qn-.084,st+.143),mode)&&q.ql()>qB+1.e-13){ qp=q;zC xm zj xm xA z6 j)oldW[xq xe]=W[xq xe][xl j xO]; } now=xi xB now>=qn)I;qI=(now-qJ)/(qn-qJ); } Flux::capture(qI jG Flux::jq&&qI>=Flux::late){ zD zJ=qp;J old=qB;Loom::run(qn);Flux::final(qn);qp=qB>old+1e-12?qL:zJ;zj xm xz=0 z4 jF;Flux::jq xb now=xi xB now>=qn)I; qI=(now-qJ)/(qn-qJ xk Repair r{};r.qu=zM(n q0;F tour=(ctrl&2)?zM(tourMax):3; xA<tour xa j xt d=zM(n q0;qg w=[](F k){I W[xl k]][xl k xO];}xB w(d)<w(r.qu))r.qu=d;
}++chains;F lo=n,hi xb F depth=(ctrl&2)?dmin+zM(dband):4+zM(14);Move trail[64]; x4 Book book;copy_n(x4 quota,2,x4 js);qg forbid=q1 e){ xo xl e],y=xl e xO;F*p=&W x6;book.mark(*p,-x4 S*(1+x4 now)xk; J T=(ctrl&1)?blockT:qa*(heat*(1.-qI)+.006*qI);zD keep,origin=qp; J orig=qp.ql(),record=qB;J kbest=-1e100;F jd xb qW::Pending qy{}; q8 Hold wait{},saved{};qh jC=X,armed=X,had=X,waiting=X,contains=X; qh visited=X,pickedBackup=X xE k xb k<depth xa k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=qa*gumb*(1.-roll*qI)*uni xm r.coeff=qp.g*invB;x4 now=k;r.prepare(wait,k+2<depth,k);r.scan xm z3 k&&jp&&trail[k xU.b==trail[k xU.c&&x4 js x8&&zM(100)<rescueProb){qg p=&trail[k xU; z3 jp>1){cross<1>(r,p);cross<-1>(r,p xk qA z3 rng()&1)cross<1>(r,p);qA cross<-1>(r,p xk z3 zM(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins xB k)Site::note(r.qu,r.qQ); z3 qy.valid){zz qe qW xa offered;J continuation=qy.zB+xh 0.,r.qQ); qh back=continuation+margin*qa<qy.alt+Site::bonus(qy.jo jG mode==2)back=back&&k<=2; z3 mode==3)back=back&&qI>.42 xB back){ ++rewound;qy.reverse(book);wait=saved;jC=had;armed=waiting;--k;visited=qv; r.zA=qy.other;r.qk=qy.jo;r.qQ=qy.alt;r.qU=-1.e100 xa qy.qd;} qy.valid=X;}z3 r.qQ<-1e10 xY J qH=qp.ql xm F oldSize=book.ja;x4 now=k; saved=wait;had=jC;waiting=armed;jC|=armed;Move q=r.zA;trail xu=q;q.eval xm forbid(q.a);forbid(q.b);forbid(q.d jG q.b!=q.c)forbid(q.c);lo xT lo,q.a);hi xg hi,q.d);q.apply()xa steps;
qg update=q1 i xt&w=W x1[xl i xO];book.post(w);oldW x1=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c jG q.b!=q.c)update(q.a+q.d-q.b);zC xm r.qu=r.qk; z3(q8 mode&1)&&k+1<depth)armed=wait.apply(q,r.qu);J val=qp.ql xm Learn::sample(r.qu,val); z3 val>kbest){keep=qp;kbest=val;jd=k+1;pickedBackup=visited;contains=jC xB visited)++qW::won;} z3 qW::mode&&qy.qd<qW::maxBack&&r.qQ-r.qU<qW::spread*qa&&k+1<depth){ J zB=(val-qH)*qx xB zB<r.qU-qW::trigger*qa){ qy.zS=q;qy.other=r.jl;qy.qX=oldSize;qy.zB=zB;qy.jo=r.zq; qy.alt=r.qU-qW::faith*r.temp*3.;qy.valid=qv xs z3(steps&63)==0||zf-zy>=250000){now=xi;zy=zf xB now>=qn xY}z3 ctrl&4){ J residual=(val-orig)*qx-xc 0,W[xl r.qu]][xl r.qu xO]); z3(q8 mode&4)&&k+1<depth)residual+=wait.rebate xm z3 residual<-(cut*qa+branchTax*T)&&!qy.valid)qi xs book.undo xm z3 Learn::qd)Learn::finish(Learn::qd>=depth)xa attempt; z3 jd&&kbest>orig+T/qx*logt[rng()&65535]){qp=keep xB kbest!=orig){++accepted;turn+=jd;}qA++same; z3 qB>record){++improves xB contains)++q8 records xB pickedBackup)++qW::descended xs qA{++stuck; qp=origin;}z3(ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-qI,coolPow)+targetEnd; blockT=zE(blockT*exp(speed*(target-J(accepted)/attempt)),.004*qa,tmax*qa);accepted=attempt xb} z3(ctrl&8)&&qp.ql()<qB-24.*T/qx){qp=qL;lo xb hi=n;}z3 hi>lo xJ(hi-lo)*12>n)zj xm qA jz(lo q9 hi);xz=lo;i<=hi z8 jF;}Learn::sync(xk}qe Fray{ zz qe Flux;F task xH bound xH slack xH jw xf xH ht[CAP*8];ll must xH passes,zb,arcs,trims;
Mask by xf;qr Pick{ll ql;U zl;F ze,k;}qC[CAP*2];F cutoff(F t,Y Mask&qM xt d=t-1; z2;;xt b=jw xr[d],unselected xb xw 8 z8 unselected+=__builtin_popcountll(qM xM&by q2 xM); F qd=t-1-(b-slack q2)+unselected xB qd==slack q2)I b xB qd<0||qd>=d)I 0;d=qd xs qh solve(J qn,F cap,qh zd,ll jc){++passes;zN*qN=GA,*qk=GB; zN&jA=qN x8;jA={};F zi xH l xH o xH p xH freq xF;xx{task x2 i; o x2 zd?xR p:xR o;p x2 zd?xR o:xR p;}sort(task q9 task+n q9 q1 x,F y){ F z=o z9*p xp-o xp*p z9;I z?z<0:x<y;});xz=0 z4{cnt z5 xb need x2{};qY x2{};by x2{};} U jk x9 seed0=479811351;ll low=Cbase;op x8 xb xx{xo task z5;zi z9=i; bound x2 zd?n+1-z7 l:q3;l x2 zd?n+1-q3:z7 l; ++freq[bound z5];qY[l z5]xS i);by[bound z5]xS i jG!(i&31))jA.pre[i/32]=jk; op x2(U(p z9)<<32)+o z9;low+=ll(F(jk))*p z9;jk+=op z5;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token x2 seed0;jA.qM xS i);jA.zl^=token z5;}xx{xo task z5;must z5 xb xC xn j<i xa j xt y=task xe xB bound z5<=l xe||(zd?anc x6:zF x6)) must z5+=o z9*p xp-o xp*p z9;}low+=must z5;Y qg&zh=zd?z7 suc:z7 pre; z3 zh.jg())jA.zG xS i)xE y:zh){ F j=zi xp xB!need z5 xX j)){need z5 xS j);succ xe[cnt xe x7 i xs freq z5+=freq jI;slack x2 i-freq z5; xA<8 xP{qY z5.a xe|=qY jI.a xe;by z5.a xe|=by jI.a xe xs z3 low>jc xd z1 t=n;t;--t)z1 d xb d z6 d)jw xr[d]=slack xr<=d?t:jw[t xO[d]; xA<=n/8 xP z1 k xn k<256 xa k xt i=j*8+qo(k);table xe xu=table xe[k&(k-1)]+(i<=n?op z5:0 xk F qd=1,sz=8;jD sz<8*cap)sz*=2;zu x8.dc=low;xD xJ xN
F num xb ll worst=jc;zL(ht,0,sz*za(F));qg prune=[&](){++trims; qO(qC,qC+cap,qC+num,[](Y Pick&a,Y Pick&b){ I a.ql==b.ql?a.zl<b.zl:a.ql<b.ql;});worst=qC[cap].ql;num=cap;zL(ht,0,sz*za(F)); xA<num xa j xt u=qC xe.zl&(sz-1);jD ht xV)u=(u q0&(sz-1);ht xV=j+1 xs xE g xb g<qd xa g){ xG(g&63)&&xN qg&z=qN[g];F b=cutoff(t,z.qM)xa zb;xw 8 z8{ U zp=z.zG xM&qY xr xM&by q2 xM;jD zp xt k=i*64+qs(zp);zp&=zp-1 xa arcs; U a=qH(z,k);ll jv=ll(F(op xu))*F(a>>32)-ll(F(a))*F(op xu>>32)-must xu; ll v=zu[g].dc+jv xB v>worst)Z;U zl=z.zl^token xu;F u=zl&(sz-1);jD ht xV){ qg&old=qC[ht xV xU xB old.zl==zl){Mask x=z.qM,y=qN[old.ze].qM;x.del(k);y.del(old.k); xG memcmp(&x,&y,za x)xY}u=(u q0&(sz-1 xk xG ht xV){ht xV=++num;qC[num xU={v,zl,g,k};} qA z3 v<qC[ht xV xU.ql)qC[ht xV xU={v,zl,g,k}xB num==cap*2)prune(xk}}xG num xd z3 num>cap)prune xm qd=num;xA<num xP{qg u=qC xe;F k=u.k; links xr xe=(u.ze<<9)|k;zu xe.dc=u.ql; qg&y=qk xe;y=qN[u.ze];y.zl=u.zl;y.qM.del(k);y.zG.del(k)xE d xb d<cnt xu xa d){ F v=succ xu[d]xB!y.qM.zK(need[v]))y.zG xS v xk z1 d=(k>>5)+1;d<=n/32 xa d)y.pre[d]-=op xu;} swap(qN,qk xk zD q=qp;xz=n,h xb i;--i xt z=links z5[h];q.a[zd?n+1-i:i]=task[z&511];h=z>>9;} q.zI xm z3 q.c!=zu x8.dc||q.c>jc xd qh qZ xF;xx{ xo q xM xB!x||x>n||qZ z9||z7 l>i||q3<i xd xL xG qZ xp xd qZ z9=qv;}qp=q;zC xm xZ}qt find(x5 z1 cap:{128,1024,4096})z1 r xb r<2 xa r){ z3 qD||xi>=qn)I;solve(qn,cap,r,cap==128?qG.c:B xk}}qe Peel{zz qe Flux; qh pilot(Y jE&p,F*qH,F*after,J qn,zD&res){qE F Q=11;
F n0=p xj,q x9 l[Q]={},a[Q]xH o[Q]xF,band xF,qT xF,need0 xf[Q]={};U weight[Q],prod xn{ zz qe Cup;jH<=n0;i++){zO x2 nxt x2 degree z5 xb xC=i+1;j<=n0;j++)z3 zF[qG.a[p jI]][qG.a[p[j xU]])target z5[degree z5 x7 j;} xz=n0;i;--i)++zy,augment(i);jH<=n0;i++)z3 zO z5)nxt[zO z5]=i; jH<=n0;i++)xG zO z5 xJ q==Q xd xC=i;j;j=nxt xe xt y=qG.a[p[j xU]; o[q][l[q]xO=o[q][l[q]]+xK o;a[q][l[q]x7 y;}q++xs F jw xF,low xH high xf xE k xb k<n0;k++){ z3 k)band xu=band[k xU+(p xu!=p[k xU q0 xB k&&band xu!=band[k xU)jw[band xu]=k;qT[band xu]=k; xo qG.a[p xu];low z9 xb high z9=n0-1;jD low z9<n0&&!cand[low z9]xX x))low z9++; jD high z9>=0&&!cand[high z9]xX x))high z9--;}z3 q<2 xd F m=band[n0 xU,D x9 off[Q][Q]; xw q;i++){weight x2 prod xB prod>(~U(0))/(l z5 q0 xd prod*=l z5+1; xA<i;j++)off xQ=D,D+=(l z5 q0*(l xe q0; z1 k:p)z1 y xb y<l z5;y++)z3 anc[qG.a xu][a z5 xp])need0[qG.a xu]x2 y+1;}Y ll INF=1LL<<60; z3 ll(D)*(m q0>1300000||m>12||ll(n0 q0*D>4500000 xd F qX[Q],span xb xw q;i++)qX x2 span,span+=l z5+1;x3 ll>d((m q0*D),f((m q0*D),qP(m*span*q),mu(qP xj); ll tilt xF;qg pos=q1 b,F i,F s,F j){I((b*span+qX z5+s)*q+j xk; qg step=q1 k,F i,F s,F j,F t xt y=a z5[s];qg&x=V xp; qh fail=need0 xp xe>t||xh{s+t,low xp,jw[band xu]})>xc{s+t+n0-l z5-l xe,high xp,k}); I 4000000000LL*fail+ll(o z5[s]+qH xu+(q-1)*o xe xr)*x.p+ll(after xu)*x.o;}xE b xb b<m;b++){ F v=qT q2;F gp=after[v]-after[v xO,go=qH[v xO-qH[v];xw q;i++){ll x xb z1 z xn z<=l z5;z++){
qg&u=V[a z5[z xU];x+=ll(gp)*u.o-ll(go)*u.p;xA<q;j++)z3 i!=j)qP[pos(b,i,z,j)]=-x xs}F jq=m?20:0; z1 it xb it<=jq;it++){fill(d xv,d xW,INF);fill(f xv,f xW,INF);fill(mu xv,mu xW,INF); jH<q;i++)xA<i;j++xt w=l xe q9 h=off xQ;d[h+D*m+l z5*w+l xe]=f[h]xb z1 b=m;b>=0;b--)z1 s=l z5;s>=0;s--)z1 t=l xe;t>=0;t--xt r=h+D*b+s*w+t,k=qT q2;ll&v=d[r]; z3 b<m)v=d[r+D]+qP[pos(b,i,s,j)]+qP[pos(b,j,t,i)]xB s<l z5)v xT v,d[r+w]+step(k,i,s,j,t)); z3 t<l xe)v xT v,d[r xO+step(k,j,t,i,s)xk z3 it<jq)z1 b xb b<m;b++)z1 s xb s<=l z5;s++)z1 t xb t<=l xe;t++){ F r=h+D*b+s*w+t,k=qT q2,u=pos(b,i,s,j),v=pos(b,j,t,i jG s<l z5)f[r+w]xT f[r+w],f[r]+step(k,i,s,j,t)); z3 t<l xe)f[r xO xT f[r xO,f[r]+step(k,j,t,i,s));ll z=f[r]+qP xV+qP[v];f[r+D]xT f[r+D],z);z+=d[r+D]-d[h]; mu xV xT mu xV,z);mu[v]xT mu[v],z xk z3 xN}z1 b=m-1;b>=0;b--xt lim=qT q2+1; x3 ll>u(span),pref((q q0*(lim q0,INF),suf(pref);xw q;i++)z1 s xb s<=l z5;s++){ xA<q;j++)z3 j!=i)u[qX z5+s]-=qP[pos(b,i,s,j)];}F W=lim+1;pref x8=suf[q*W]xb z1 k xb k<q;k++)z1 y xb y<=lim;y++xt a=k*W+y,z=(q-k)*W+y xB pref[a]!=INF)z1 s xb s<=xc l xu,lim-y);s++) pref[a+W+s]xT pref[a+W+s],pref[a]+u[qX xu+s]jG suf[z]!=INF)z1 s xb s<=xc l[q-1-k],lim-y);s++) suf[z-W+s]xT suf[z-W+s],suf[z]+u[qX[q-1-k]+s]xk tilt q2=tilt[b xO+pref[q*W+lim]xB it==jq)Z; xw q;i++)z1 s xb s<=l z5;s++){ll h=INF; z1 v xb v+s<=lim;v++)z3 pref[i*W+v]!=INF&&suf[(i q0*W+lim-s-v]!=INF) h xT h,pref[i*W+v]+suf[(i q0*W+lim-s-v]jG h==INF)Z;ll avg=h+u[qX z5+s]-pref[q*W+lim];
xA<q;j++)z3 i!=j)avg+=mu[pos(b,i,s,j)];xA<q;j++)z3 i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu xu)/(m q0;qP xu+=z xB abs(qP xu)>(1LL<<45)xd}}}} x3 ll>().swap(f);x3 ll>().swap(d);x3 ll>cal((n0 q0*D);jH<q;i++)xA<i;j++){ F w=l xe q9 h=off xQ xE k=n0-1;k>=0;k--xt b=band xu,hole=qT q2==k&&b<m; z1 s=l z5;s>=0;s--)z1 t=l xe;t>=0;t--xt r=h+D*k+s*w+t;qg get=q1 x,F y){ I cal[D*(k q0+h+x*w+y]+(hole?qP[pos(b,i,x,j)]+qP[pos(b,j,y,i)]:0LL xk;ll z=get(s,t); z3 k==s+t+n0-l z5-l xe)z+=4000000000000LL; z3 s<l z5&&cand xu xX a z5[s])&&need0[a z5[s]]xe<=t)z xT z,get(s q9 t)+step(k,i,s,j,t)); z3 t<l xe&&cand xu xX a xe xr)&&need0[a xe xr]z5<=s)z xT z,get(s,t q0+step(k,j,t,i,s));cal[r]=z xs z3 xN}qr Item{ll zB;U key;F zt,ze;};x3 Item>row={{0,0,0,-1}}; F ht xT n0+2,19);jE index(1<<ht);x3 pair<ll,F>>heap={{0,0}};F num xb jD!heap.jg()){ pop_heap(heap xv,heap xW);qg[f,g]=heap.back xm heap.pop_back xm z3 row[g].zt<0)Z; row[g].zt=~row[g].zt xB!(++num&255)&&xN Item qp=row[g];F x[Q],k x9 mass xb xw q;i++)x x2 qp.key/weight z5%(l z5 q0,k+=x z5,mass+=o z5[x z5]xB k==n0){res=qG; jD k)res.a[p[--k]]=~row[g].zt,g=row[g].ze;xZ}xw q;i++)z3 x z5<l z5){ F y=a z5[x z5]xB!cand xu xX y))Z;qh ok=qv;xA<q;j++)z3 x xe<need0 xp xe)ok=X; xG ok)Z;U key=qp.key+weight z5;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); jD index[h]&&row[index[h]].key!=key)h=(h q0&((1<<ht)-1); ll fee=qp.zB+ll(mass+qH xu)*xK p+ll(after xu)*xK o xB!index[h]xJ row xj>=200000){I X;}
index[h]=row xj;row x0{1LL<<60,key,0,0}xk F id=index[h];qg&u=row[id]xB u.zt<0||u.zB<=fee)Z; u={fee,key,y,g};F z0=k+1==n0?m:band[k xO,h0=D*(k q0;ll key0=fee*(q-1)+tilt[z0]xa x z5; z1 z xn z<q;z++)xA<z;j++)key0+=cal[h0+off[z]xe+x[z]*(l xe q0+x xe];--x z5; z3 heap xj>=450000 xd heap.zo(-key0,id);push_heap(heap xv,heap xW xk}I X;} ll zb,arcs;F parts,done;qh leaf(Y jE&p,J qn xt m=p xj xB m<=1)xZ F zi xH qH xH after xH lo xH hi xf;Mask all;xx zi[qG xM]=i; xz:p)all xS qG xM);U zl x9 zU=37499816439ULL;xA<m xP{ xo qG.a[p xe],l=z7 l,r=q3;need z9={}; xL z3 all xX y))need z9 xS y);qA l xg l,zi xp q0; z1 y:z7 suc)xG all xX y))r xT r,zi xp-1); lo z9=l;q6=r xE t xb t<m xa t)z3 l<=p xr&&p xr<=r)cand xr xS x); zU^=zU<<13;zU^=zU>>7;zU^=zU<<17;token z9=zU;zl^=zU;}F o x9 w xb xx xG all xX qG xM))w+=V[qG xM].p;xz=1,t=0 z4{xo qG xM; z3 all xX x)){qH xr=o;after[t x7 w;}qA o+=z7 o,w-=z7 p;}zD q xB pilot(p,qH,after,qn,q))goto publish;{ Mask dom xF xE z:p xt y=qG.a[z]xE h:p){xo qG.a[h]; z3 y==x||q6>hi xp||anc x6||anc xp z9)Z;qh ok=qv; z1 a:xK suc)z3 all xX a)&&!zF z9[a]&&lo[a]<=q6){ok=X;qi;}xG ok)Z; F a=xK o-z7 o,b=z7 p-xK p;ll d=ll(xK o)*z7 p-ll(z7 o)*xK p xB a<0||b<0 xJ d<=0||m>96)Z; z1 t xn t<=n&&d>=0 xa t)z3 t!=x&&t!=y xt bottom=all xX t)?lo xr:zi xr,top=all xX t)?hi xr:zi xr; z3 top>xh lo z9,lo xp)&&bottom<q6) d+=xc 0LL,ll(a)*V xr.p+ll(b)*V xr.o xk}z3 d>0||(d==0&&x<y))dom xp xS x xk z3 xN} qr State{Mask qM;U h;F jn;ll val;};x3 State>a,b;x3 qK>zP;
static F tab[1<<17];F qJ xf;a.assign(1,State{all,zl,0,0});zP.jt xm z1 t xb t<m xa t){ qJ xr=zP xj xB qJ xr>12000000 xd zL(tab,0,za tab);b.jt xm xA<(F)a xj xP{xG(++zb&63)&&xN qg&u=a xe;Mask zG; z1 z xb z<8 xa z){U f=u.qM.a[z]&cand xr.a[z];jD f xt y=z*64+qs(f);f&=f-1; xG u.qM.zK(need xp))zG xS y xk}z1 z xb z<8 xa z){U f=zG.a[z];jD f){ F y=z*64+qs(f);f&=f-1 xB zG.zK(dom xp))Z xa arcs; ll ql=u.val+ll(u.jn+qH xr)*xK p+ll(after xr)*xK o;Mask qM=u.qM;qM.del(y);U h=u.h^token xp; F id=h&131071;jD tab[id]){qg&v=b[tab[id]xU xB h==v.h&&!memcmp(&v.qM,&qM,za qM)xY id=(id q0&131071;}xG tab[id]xJ b xj==65536 xd b x0{qM,h,u.jn+xK o,1LL<<61}); tab[id]=b xj;zP x0 0 xk F k=tab[id]-1 xB ql<b xu.val)b xu.val=ql,zP[qJ xr+k]=(j<<9)|y xs} z3 b.jg()xd a.swap(b xk q=qG; xz=m-1,k xb i>=0;--i){qK h=zP[qJ z5+k];q.a[p z5]=h&511;k=h>>9 xs publish: q.zI xm F qZ xF;xx{xo q xM xB x<1||x>n||qZ z9||z7 l>i||q3<i xd xL xG qZ xp xd qZ z9 xn}z3 q.c<qG.c){qp=q;zC(xk xZ} qt run(x5 x3 x3 F>>jf(1);xx jf x8 x0 i); jD!jf.jg()&&xi<qn){qg p=zA(jf.back());jf.pop_back xm F m=p xj,a x9 b x9 qL xb xw m z8{F lo=n,hi xb xC=i;j<m xP{qg&v=V[qG.a[p xe]];lo xT lo,v.l);hi xg hi,v.r); z3 i&&lo<=p jI)qi xB j+1<m&&hi>=p[j xO)Z;F d xT j+1-i,m-j-1+i jG d>qL)qL=d,a=i,b=j+1 xs z3 qL){ jf.zo(p xv+a,p xv+b);p.erase(p xv+a,p xv+b);jf x0 zA(p)xk qA{ ++parts;xA<m xP cand xe={};done+=leaf(p,qn xk}}}qe Trim{F dropped xb qh jv(F x,F y){ I q3<xK l||(zF z9&anc xp).any(xk qt run(){xI){
dropped+=erase_if(z7 suc,q1 y){I jv(x,y xk);erase_if(z7 pre,q1 y){I jv(y,x xk xk}} qe SP{ qr Block{F O,P;jE v;}; F para,seri,recursed; qh qH(Y Block&a,Y Block&b){I ll(a.P)*b.O>ll(b.P)*a.O;} x3 x3 F>>components(bitset<N>qM,qh compar){ x3 x3 F>>z; jD qM.any()){ jr x=qM._Find_first xm qM.zj(x);z.zo(1,x);qg&v=z.back xm z2 jr i xb i<v xj z8{ F u=v z5;qg zp=anc xV|zF xV;zp=(compar?zp:~zp)&qM;qM^=zp; z2 jr y=zp._Find_first xm y<N;y=zp._Find_next(y))v x0 y); } } I z; } qh solve(Y jE&jobs,x3 Block>&out,x5 z3 xN ++recursed xB jobs xj==1){xo jobs x8;out x0{z7 o,z7 p,{x}});xZ} bitset<N>zp xE x:jobs)zp xS x); qg z=components(zp,qv);qh parallel=z xj>1; xG parallel){ z=components(zp,X jG z xj==1 xd sort(z xv,z xW,[](Y jE&a,Y jE&b){I zF[a.front()][b.front()];})xa seri; }qA++para; z2 Y qg&v:z){ x3 Block>p xB!solve(v,p,qn)xd z2 qg&j:p){ out x0 zA(j)); jD!parallel&&out xj>=2&&qH(out.back(),out[out xj-2])){ Block b=zA(out.back());out.pop_back xm qg&a=out.back xm a.O+=b.O;a.P+=b.P;a.v.insert(a.v xW,b.v xv,b.v xW); } } } z3 parallel)stable_sort(out xv,out xW,qH); xZ } qh make(zD&q,x5 xI)z3 z7 l>1+(F)anc z9.qd()||q3<n-(F)zF z9.qd()xd jE z(n);iota(z xv,z xW,1);x3 Block>blocks; xG solve(z,blocks,qn)xd F p x9 at xF;z2 Y qg&b:blocks)z1 x:b.v){at z9=++p;q.a[p]=x;} z3 p!=n xd xI xJ at z9<z7 l||at z9>q3 xd z1 y:z7 suc)z3 at z9>=at xp xd} q.zI xm xZ } qt seed(xJ n<20)I;zD z xB make(z,xi+.014)&&z.c<=B){qp=z;zC(xk} }

F main(){zV xm qG.c=1LL<<62;construct(0. jG n>1){xw 65536 z8 logt x2 log((i+.5)/65536.); xw 8&&(!qD||i<2)z8 construct(uni()*.25 jG!qD)SP::seed xm xG qD){Density::compute xm construct(0.,qv); xG qD){qp=qG;tiled(LIMIT*.8 xk xG qD)Frame::zm(LIMIT*.81 jG!qD)Peel::run(LIMIT*.26); xG qD)Fray::find(LIMIT*.68 xk qp=qG;zj xm xG qD)anneal(xi,LIMIT,qv); z3 qD&&xi+.002<LIMIT){Trim::run xm qp=qL;zj xm lists(Q+n*85000.);J fr=.09; initSpan xm J now=xi;anneal(now,now+(LIMIT-now)*fr,X);chained(LIMIT xk}qg&res=qD?qL:qG;
#ifdef TRACE_SLOT_GRAPH
fprintf(stderr,"GGRAPH seen %d fed %d loop %d extra %d width %d sinks %d labels %d gains %d paid %.8f\n", qz::graph_cycles,qz::graph_accepted,qz::graph_max,qz::countExtra,qz::jb, qz::je,qz::expanded,qz::accepts,qz::zB);
#endif

xx printf("%d%c",res xM," \n"[i==n]xk
