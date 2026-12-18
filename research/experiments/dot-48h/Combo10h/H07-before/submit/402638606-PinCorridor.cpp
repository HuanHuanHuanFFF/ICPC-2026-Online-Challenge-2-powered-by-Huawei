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
#define J false
#define X continue
#define Y edgeScale
#define Z namespace
#define qa vector
#define qb inline
#define qc count
#define qd const
#define qe push_back
#define qf while
#define qg auto
#define qh bool
#define qi Ledger
#define qj __builtin_ctzll
#define qk cur
#define ql break
#define qm pivot
#define qn next
#define qo void
#define qp value
#define qq true
#define qr end
#define qs size
#define qt reroute
#define qu struct
#define qv else
#define qw choices
#define qx feasible
#define qy __builtin_ctz
#define qz bestVal
#define qA mandatory
#define qB cheap
#define qC before
#define qD progress
#define qE start
#define qF constexpr
#define qG rank
#define qH rest
#define qI best
#define qJ highest
#define qK include
#define qL begin
#define qM price
#define qN Recourse
#define qO active
#define qP cost
#define qQ release
#define qR reset
#define qS sizeof
#define qT states
#define qU limit
#define qV backwards
#define qW bits
#define qX slot
#define qY scanned
#define qZ prev
#define za weak
#define zb hash
#define zc rescue
#define zd second
#define ze alternate
#define zf Group
#define zg arcHistory
#define zh heap
#define zi last
#define zj live
#define zk memcpy
#define zl stamp
#define zm unsigned
#define zn pick
#define zo root
#define zp clamp
#define zq Plan
#define zr desc
#define zs left
#define zt move
#define zu retain
#define zv side
#define zw ready
#define zx using
#define zy assess
#define zz backup
#define zA intersects
#define zB memset
#define zC parent
#define zD delta
#define zE owner
#define zF trace
#define zG base
#define zH mask
#define zI paid
#define zJ cursor
#define zK mobility
#define zL nth_element
#define zM original
#define zN priority
#define zO random
#define zP read
#define zQ rightEnd
#define zR tryIt
#define zS ceiling
#define zT changed
#define zU pending
#define zV seen
#define zW items
#define zX right
#define zY total
#define zZ bitset
#define ja future
#define jb head
#define jc mobile
#define jd otherPivot
#define je rescueMode
#define jf rounds
#define jg balance
#define jh bestOut
#define ji discount
#define jj extra
#define jk fill
#define jl first
#define jm leftEnd
#define jn rebuild
#define jo support
#define jp switched
#define jq used
#define z1 for(F
#define z2 if(
#define z3 <=n;++
#define z4 [i]
#define z5 [x]
#define z6 ;++i)
#define z7 ;++
#define z8 min(
#define z9 =0;
#define xa )G J;
#define xb [N],
#define xc [N]
#define xd [j]
#define xe max(
#define xf [y]
#define xg cpu()
#define xh );}
#define xi qk.a[
#define xj i=1;i
#define xk F x=
#define xl ();
#define xm =1;
#define xn qk.a
#define xo ;}}
#define xp .qs()
#define xq ){F
#define xr [t]
#define xs z1 i z9 i
#define xt V z5.
#define xu z1 xj z3 i)
#define xv z1 j z9 j
#define xw z1 x xm x z3 x
#define xx ;z2
#define xy z1 i
#define xz z1 j
#define xA z1 t xm t z3 t){
#define xB ;z1
#define xC z2!
#define xD V xf.
#define xE .a z4
#define xF ){z2
#define xG xg>=qr xa
#define xH [k]
#define xI z4 xd
#define xJ V z4.
#define xK .set(
#define xL +1]
#define xM xc={}
#define xN =z8
#define xO .has(
#define xP [u]
#define xQ z5 xf
#define xR -1]
#define xS z7 j)
#define xT [xn z4]
#define xU G qq;
#define xV z1 y
#define xW qi::
#define xX I qr){
#define xY z4=
#define xZ [&](F
#define x0 )ql;
#define x1 +1,
#define x2 +1)
#define x3 [b]
#define x4 [0]
#define x5 =0,
#define x6 =xe
#define x7 .000002*
#define x8 .qL(),
#define x9 ++]=
#define q0 qa<F>
#define q1 qf(
#define q2 Pend::
#define q3 oldW xT=W xT[xi i xL]
#define q4 xz xm j z3 j)
#define q5 :xt pre)
#define q6 )xx
#define q7 xt r
#define q8 xs z3 i)
#line 15 "PF.cpp"
zx Z std;zx ll=long long;qF F N=508;I LIMIT=4.52; qb I xg{G clock()*(1./CLOCKS_PER_SEC xh Z Input{char buf[1<<16];xk 0,y z9 qb F qn(xF x>=y){x z9 y=(F)fread(buf,1,qS buf,stdin q6!y)G 0;}G buf[x++];} ll zP(qh f=J xq c=qn xl q1 c<=32&&c)c=qn xl ll a z9 q1 c>='0'&&c<='9'){a=a*10+c-'0';c=qn(xh z2 f xq k=1000;a*=k xx c=='.'){c=qn xl q1 c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qn(xh}}G a xo uint64_t seed=14536031621304249141ULL;qb uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} qb F zn(F n){G F((uint64_t(rng())*n)>>32 xh qb I uni(){G(rng()+.5)*0x1p-32;} qu Edge{F g,e;};qb Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} qb Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}qu Node{F l,r,o,p;q0 pre,suc;}; F n,m;ll B,Cbase;I invB;Node V xc;F Q;Edge E xc xc;F top xb nt;zZ<N>anc xb zr xc;F dl xc; qu zq{F a xM;ll c z9 F g x5 e z9 qo zy(){c=Cbase;g=Q;e z9 ll o z9 xu{ xk a z4;c+=o*xt p;o+=xt o;Edge s=E[a[i xR]z5;g+=s.g;e+=s.e xo I qp()qd{G(g==0&&n>1?-60.:log((I)xe g,1)))-c*invB-x7 e xo qk,qI,qB; I qz=-1e60;qh qx=J;qo zP(){zx Input::zP;n=zP xl ll L=zP xl B=zP xl invB=1./B; xu{Q+=zP(1);Node&h=V z4;h.o=zP xl h.p=zP xl Cbase+=L*h.p+zP()*h.o;} xu q4 E xI.g=zP(1); xu q4 E xI.e=zP(1);m=zP xl z1 xj<=m z6{F u=zP(),v=zP xl V xP.suc.qe(v);V[v].pre.qe(u xh F cnt xc; xu{xJ l=zP xl xJ r=zP xl xC(cnt xY(F)xJ pre xp))top[nt x9 i;}xs<n z6{ xk top z4;xt l x6 xt l,1+(F)anc z5.qc()); xV:xt suc){xD l x6 xD l,xt l x2;anc xf|=anc z5;anc xf z5=qq xx!--cnt xf)top[nt x9 y xo
xy=n-1;i>=0;--i){xk top z4;q7 xN q7,n-(F)zr z5.qc()); xV q5{xD r xN xD r,q7-1);zr xf|=zr z5;zr xf z5=qq;}++dl[q7]xo qo zu(){ z2 qk.c<qB.c)qB=qk xx qk.c<=B){I v=qk.qp xl z2 v>qz){qx=qq;qI=qk;qz=v xo} Z Density{qu Arc{F u,rev;ll flow;};qu Cut{qa<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qF F S x5 T=N;qo add(F x,F y,ll cap){ adj z5.qe({y,F(adj xf xp),cap});adj xf.qe({x,F(adj z5 xp)-1,0}xh qh bfs(){ zB(lev,0,qS lev);lev x4 xm q x4 z9 F h x5 t xm q1 h<t){xk q[h++]; for(qg&a:adj z5)z2 a.flow>0&&!lev[a.u])lev[a.u]=lev z5 x1 q[t x9 a.u;}G lev[T];}ll push(F x,ll cap){ z2 x==T)G cap xB&k=pos z5;k<(F)adj z5 xp z7 k){Arc&a=adj z5 xH xx a.flow>0&&lev[a.u]==lev z5 x2{ ll z=push(a.u,z8 cap,a.flow)q6 z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z xo}lev z5 z9 G 0;}qo run(){ q1 bfs()){zB(pos,0,qS pos);q1 push(S,1LL<<60)>0){}}}};Cut net;F mark xb version;I pr xc; qo split(qd q0&s){ll O x5 P=0 z7 version; z1 x:s)O+=xt o,P+=xt p,mark z5=version,net.adj z5.clear xl z2 s xp>1){ net.adj x4.clear xl net.adj xc.clear xl z1 x:s){ll z=xt p*O-xt o*P; z2 z>0)net.add(0,x,z);qv z2 z<0)net.add(x,N,-z)xB y q5 z2 mark xf==version)net.add(x,y,1LL<<58 xh net.run xl q0 a,b xB x:s)(net.lev z5?a:b).qe(x); xC a.empty()&&!b.empty()){split(a);split(b);G xo I f=5.*P/(O+5.*P)xB x:s)pr z5=f;} qo compute(){q0 all(n);iota(all x8 all.qr(),1);split(all xh}qh tile(F l,F r,xX F k=r-l+1 xx k<2||k>20 xa F id xM,pr[21]={},ok[21]={};F a[21]; xs<k z6{xk xi l+i];a xY x;id z5=1<<i;}xs<k z6{
xk a z4 xB y q5 pr z4|=id xf;xv<k xS z2 l+j>=xt l&&l+j<=q7)ok xd|=1<<i;} qd F L=1<<k;qF ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static zm char from[1<<20]; jk(f x1 f+L,inf);f x4 z9 poff x4 z9 z1 s z9 s<L-1 z7 s)z2 f[s]!=inf xF(s&8191)==0&&xg>qr xa F v=ok[__builtin_popcount(s)]&~s;q1 v xq j=qy(v);v&=v-1 xx pr xd&~s)X; F t=s|(1<<j);Node&h=V[a xd];ll g=f[s]+ll(poff[s])*h.p xx g<f xr){f xr=g;poff xr=poff[s]+h.o;from xr=j xo} z2 f[L xR==inf xa F z=L-1;xy=r;i>=l;--i xq j=from[z];z^=1<<j;xn xY a xd;}xU} qo tiled(I qr xq rmax x5 l xm z1 xj<=n&&xg<qr z6{rmax x6 rmax,V xT.r); z2 rmax==i){tile(l,i,qr);l=i+1 xo qk.zy xl zu(xh Z Block{zx Bits=zZ<N>;zx U=uint64_t; qu Lot{U free[8]{},zj z9 F qn xb qZ xb high x5 zJ x5 qG z9 qo open(){qn x4 xm xA qn xr=t+1;qZ xr=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zj|=U(1)<<q;}qZ[n xL=n;}qo put(F x){ F q=x>>6;U qW=free[q]&(~U(0)<<(x&63)q6!qW){U zH=zj&(~U(0)<<(q x2 q6!zH){high=n+1;G;} q=qj(zH);qW=free[q];}F j=q*64+qj(qW);free[q]^=qW&-qW xx!free[q])zj^=U(1)<<q; high x6 high,j q6 j<=zJ){--qG xx j==zJ)zJ=qZ xd;}qn[qZ xd]=qn xd;qZ[qn xd]=qZ xd;} F qE(F d xF d<=0)G 1;q1 qG<d)++qG,zJ=qn[zJ];q1 qG>d)--qG,zJ=qZ[zJ]; G zJ+1 xo;Bits jo(qd F*jobs,F k xF k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post; xs<k z6{xk jobs z4 xx pin z5||pre z5)G{};l x6 l,xt l-i);r xN r,q7-i q6 l>r)G{}; pin xK x);pre|=anc z5;post|=zr z5;}pre&=~pin;post&=~pin xx(pre&post).any())G{};F jb xc{},link xc{};
xu xC pin z4 xF pre z4)l x6 l,xJ l x2 xx post z4)r xN r,xJ r-k);F d=pre z4?1:xJ r; link xY jb[d];jb[d]=i;}z2 l>r)G{};Lot p;p.open xl F m x5 zD xc{}xB b xm b z3 b){ xz=jb x3;j;j=link xd){p.put(post xd?n+1:V xd.l)z7 m;}F h=b-k+1 xx!m||p.high<h)X;
#line 76 "PF.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
z1 t=1,v z9 t<=r z7 t){v+=zD xr xx!v&&t>=l)ans xK t xh G ans xo Z Frame{qF F K=20; zx U=zm;F zs xb zX xb regret xc xb order xc[K],pred xc[K],qX xb drop xc; ll qT,arcs,cuts;F width;qh tighten(xX xu{xC(i&31)&&xg>qr xa qg jo=Block::jo(&i,1 q6 jo.none()xa F a=1,b=n;q1!jo[a])++a; q1!jo x3)--b;zs xY a;zX xY b;}jk(dl,dl+n x1 0);xu{ xJ l=zs z4;xJ r=zX z4 z7 dl[zX z4];}xU}ll tab[K][2][1024]; qb ll at(F s,F c,F j){G regret[order[s][c]][order[s]xd];}qh solve(xX width z9 F id xM,zG xM,jq z9 jk(qX,qX+n x1 0);jk(drop,drop+n x1 0);xA xw)z2 xt l==t xq h=qy(~U(jq)q6 h==K){width=K+1;G J;} width x6 width,h x2;id z5=h;jq|=1<<h;xz=t;j<=q7 xS order xd[h]=x;drop[q7]|=1<<h;} qX xr=jq;jq^=drop xr;}z2 xg>qr||!width xa ll lower=Cbase;xu xz xm j<i xS{ F u=xJ o*V xd.p,v=V xd.o*xJ p;F qI=(zr xI||xJ r<=V xd.l)?u:(zr xd z4||V xd.r<=xJ l)?v:z8 u,v); lower+=qI;regret xI x6 0,u-qI);regret xd xY xe 0,v-qI xh z2 lower>B xa qd F qs=1<<width,qW=width/2,lo=1<<qW,hi=qs>>qW;F frequency[K xL={},zY x5 done z9 q0 key(qs);xv<qs xS key xd=frequency[__builtin_popcount(j)]++;xA done+=__builtin_popcount(drop xr);zG xr=zY;zY+=frequency[t-done];}z2 xg>qr xa qF ll inf=1LL<<61;qa<zm char>history(zY); qa<ll>qP[]={qa<ll>(qs,inf),qa<ll>(qs,inf)};q0 zj[2]; qP x4 x4=lower;zj x4.qe(0);xA z2 xg>qr xa F a=(t-1)&1,b=1-a;zj x3.clear xl ll constant[K]xB h z9 h<width z7 h)z2 qX xr>>h&1){xk order xr[h],q z9 xV q5 z2 xD r>=t)q|=1<<id xf;pred xr[h]=q;ll z z9 q4 z2 V xd.r>=t)z+=regret z5 xd;
constant[h]=z;xz xm j<lo xS tab[h]x4 xd=tab[h]x4[j&(j-1)]+at(t,h,qy(j)); xz xm j<hi xS tab[h][1]xd=tab[h][1][j&(j-1)]+at(t,h,qW+qy(j)xh z1 s:zj[a]){ xC(++qT&8191)&&xg>qr xa ll qp=qP[a][s];qP[a][s]=inf; F qw=qX xr&~s,must=qw&drop xr xx must xF must&(must-1))X;qw=must;}q1 qw){ F h=qy(qw);qw&=qw-1 xx pred xr[h]&~s)X;F qn=(s|(1<<h))&~drop xr z7 arcs; ll v=qp+constant[h]-tab[h]x4[s&(lo-1)]-tab[h][1][s>>qW]xx v>B){++cuts;X;}z2 v>=qP x3[qn])X; z2 qP x3[qn]==inf)zj x3.qe(qn);qP x3[qn]=v;history[zG xr+key[qn]]=h xo z2 zj x3.empty()xa}zq q=qk;F s z9 xy=n;i;--i xq h=history[zG z4+key[s]]; q xE=order z4[h];s=(s|drop z4)^(1<<h xh q.zy xl z2 s||q.c!=qP[n&1]x4||q.c>B xa F qG xM; xu{xk q xE xx!x||x>n||qG z5||xt l>i||q7<i xa xV q5 xC qG xf xa qG z5=i;}qk=q;zu xl xU}qo zc(xX xC tighten(qr))G;qk=qB;tiled(qr q6!qx)solve(qr xh}I zN xc; qo construct(I noise,qh iso=J xq cnt xb rem xM;I pri xc;ll O xb P xc;xy=n-1;i>=0;--i){ xk top z4;O z5=xt o;P z5=xt p;cnt z5=xt pre.qs xl qg&s=xt suc; z2 s xp>1)sort(s x8 s.qr(),xZ i,F j){G O z4*P xd<O xd*P z4;}); xV:s)z2 xD pre xp==1&&O z5*P xf>O xf*P z5){O z5+=O xf;P z5+=P xf;} zN z5=pri z5=5.*P z5/(O z5+5.*P z5)+noise*(uni()-.5 q6 iso)pri z5=Density::pr z5+noise*(uni()-.5);rem z5=dl z5;} z1 t xm t z3 t xq qU=t,q z9 q1 qU<n&&(q+=rem[qU])<qU-t x2++qU;I key=-1.e80;F x z9 q4 xC cnt xd&&V xd.l<=t&&V xd.r<=qU&&pri xd>key){x=j;key=pri xd;}
#line 117 "PF.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix xb po xb pp xb jm xb zQ xc;F sl xb sr xc;Edge lost xc;F tmp xc;qb F le(F x){ F v=jm z5 xx v)G v;v=xt l xB y q5 v x6 v,ix xf x2;G jm z5=v;}qb F ri(F x){ F v=zQ z5 xx v)G v;v=q7 xB y:xt suc)v xN v,ix xf-1);G zQ z5=v;} qb qo jn(F l,F r,qh qR=J xq*a=xn;xy=l;i<=r z6{ xk a z4;Node&h=V z5;ix z5=i;po xY po[i xR+h.o;pp xY pp[i xR+h.p;sl xY i-h.l;sr xY h.r-i;lost[i xR=E[a[i xR]z5; xC qR){z1 u:h.pre)zQ xP z9 z1 u:h.suc)jm xP z9}}lost[r]=E[a[r]][a[r xL];}qo qR(){ zB(jm,0,qS jm);zB(zQ,0,qS zQ);jn(1,n,qq xh qb qh shift(F b,F c,F d){xC d)xU F*z=d>0?sr:sl;F h=abs(d); xz=b+1;j<=c xS z2 z xd<h xa xU}qb qh fwd(F a,F b,F d){ z2 b==a x2 G ri(xi b])>=d;xy=b;i>a;--i xF sr z4<d-b xa xz:V xT.suc)z2 ix xd>b&&ix xd<=d xa}xU}qb qh rev(F a,F c,F d){ z2 c+1==d)G le(xi d])<=a+1;xy=c+1;i<=d z6{z2 sl z4<c-a xa xz:V xT.pre)z2 ix xd>a&&ix xd<=c xa}xU}qu Move{F a,b,c,d;ll dc;Edge dx; qb qh ok()qd{z2 b==c xF b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c xh G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)xh qb qo eval(xq*p=xn xx b==c){ dx=E[p[a]][p[b xL]+E[p x3][p[d xL]+E[p[d]][p[a xL]-lost[a]-lost x3-lost[d]; dc=ll(po[d]-po x3)*(pp x3-pp[a])-ll(po x3-po[a])*(pp[d]-pp x3 xh qv{ dx=E[p[a]][p[c xL]+E[p[d]][p[b xL]+E[p[c]][p[a xL]+E[p x3][p[d xL]-lost[a]-lost x3-lost[c]-lost[d]; dc=ll(po[d]-po x3)*(pp x3-pp[a])-ll(po x3-po[a])*(pp[d]-pp x3) +ll(po[d]-po[c])*(pp[c]-pp x3)-ll(po[c]-po x3)*(pp[d]-pp[c]xh}qb qo apply(xq*p=xn;xk b-a,y=c-b,z=d-c;
xC y xF x<=z){zk(tmp,p+a x1 x*4);memmove(p+a x1 p+b x1 z*4);zk(p+a+z x1 tmp,x*4 xh qv{zk(tmp,p+b x1 z*4);memmove(p+a+z x1 p+a x1 x*4);zk(p+a x1 tmp,z*4 xh}qv z2 x==z){ z1 xj<=x z6 swap(p[a+i],p[c+i]xh qv{ zk(tmp,p+a x1 x*4);zk(tmp+x,p+c x1 z*4);memmove(p+a+z x1 p+b x1 y*4); zk(p+a x1 tmp+x,z*4);zk(p+c+z-x x1 tmp,x*4 xh qk.g+=dx.g;qk.e+=dx.e;qk.c+=dc xx y&&x==z){ F u=po x3,v=pp x3;jn(a x1 b);u=po x3-u;v=pp x3-v xB k=b+1;k<=c z7 k){po xH+=u;pp xH+=v;}jn(c x1 d); }qv jn(a x1 d xh};I Y xm F topK xb nbr xc xc;qo lists(I qM){I s x5 s2 z9 F qc z9 xu{qg h=xZ j){G E xI.g-qM*x7 E xI.e;};F t z9 q4 z2 i!=j&&!anc xI&&xJ l+1<=V xd.r&&V xd.l<=xJ r x2{ z2 zr xI&&(zr z4&anc xd).any())X;nbr z4[t x9 j;s+=h(j);s2+=h(j)*h(j)z7 qc;} sort(nbr z4,nbr z4+t,xZ x,F y){G h(x)>h(y xh);topK xY t;} z2 qc)Y x6 50.,sqrt(xe 0.,s2/qc-(s/qc)*(s/qc)))xh qb F span(F h xq t=rng()&7; z2 t<2)G h xx t<5)G z8 h,12 q6 t==5)G z8 h,4);G 1+zn(h xh qb F length(){G 1+qy((rng()&0x3fff)|0x4000 xh qb qh suggest(Move&u,F kind){ F i=1+zn(n),x=xn z4 xx kind<4){qh dir=rng()&1;F h=dir?ri(x)-i:i-le(x q6 h<1 xa F j=1+zn(span(h)q6 dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qv{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}z2 kind>=2&&j>1){ z2 dir)u.c=u.d-1;qv u.b=u.a+1 xo qv z2 kind<8 xF i==n xa F j=i+1+zn(span(n-i));u.a=i-1;u.d=j; z2 kind<6 xF rng()&1)u.c=u.b xN i+length()-1,j-1);qv u.b=u.c x6 i,j-length()xh qv{ F l=length(),r=(rng()&1)?l:length xl z2 l+r>j-i+1 xa u.b=u.a+l;u.c=u.d-r xo qv{
F k=topK z5 xx!k xa F v=nbr z5[zn(z8 k,8+zn(48)))];F j=ix[v]xx i+1==j xa F t=length xl z2 i+1<j xF rng()&1){u.a=i;u.b=u.c=j-1;u.d xN n,j+t-1 xh qv{u.a x6 0,i-t);u.b=u.c=i;u.d=j-1 xo qv{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?z8 i-1,j+t-1):xe j,i-t xh}xU}ll tries x5 legal x5 applied z9 I logt[65536];qo anneal(I qE,I stop,qh qP){xC(stop>qE))G; I initial=qP?2.5e8:Y*.65;I terminal=qP?4e4:Y*.038 xB batch z9 z7 batch){ I f=(xg-qE)/(stop-qE q6!(f<1.)x0 I T=initial*pow(terminal/initial,f)xB k z9 k<4096 z7 k){ Move v z7 tries xx!suggest(v,zn(qP?8:12))||!v.ok())X z7 legal;v.eval xl xC qP&&qk.c+v.dc>B)X; I diff=qP?-I(v.dc):v.dx.g-xe qk.g,1000)*(x7 v.dx.e+v.dc*invB); z2 diff<0&&diff<T*logt[rng()&65535])X;v.apply()z7 applied;zu xl z2 qP&&qx)G xo} alignas(64)F W xc xb oldW xc;I qM;Z Mast{F lo xb hi xb k0 xb zD xc xc;ll y0 xc xc;qo load(){ z1 x xm x<=n;x++xq a x5 b z9 ll z z9 z1 xj<=n;i++)z2 i!=x xq c=xJ o*xt p,d=xt o*xJ p; z2 anc z5 z4||xJ r<=xt l){++a;}qv xC zr z5 z4&&q7>xJ l){zD z5[b x9 c-d;z+=xe 0,d-c xh} k0 z5=a;lo z5 x6 a,xt l-1);hi z5 xN a+b,q7-1);sort(zD z5,zD z5+b);y0 z5[a]=z; z1 t z9 t<b;t++)y0 z5[a+t xL=y0 z5[a+t]+zD z5 xr xo ll cone(F x,F y){ F a x6 lo z5,lo xf-1),b xN hi z5,hi xf-1 q6 a>b)G 1LL<<55;q1 a<b xq t=(a+b)/2; z2 zD z5[t-k0 z5]+zD xf[t+1-k0 xf]<0)a=t+1;qv b=t;} F d=zr xQ||q7<=xD l?0:xe 0,xt o*xD p-xD o*xt p);G max<ll>(d,y0 z5[a]+y0 xf[a xL-d xh} F wk xc xc;qo initW(){qM x6 qk.g,1);F u xM,v xM;static qh good xc xc;
xw)z1 t z9 t<topK z5 z7 t)good z5[nbr z5 xr]=qq; z1 x z9 x z3 x)xV z9 y z3 y)W xQ=E xQ.g-lround(x7 qM*E xQ.e);Mast::load xl z1 x xm x<=n;x++)xv<topK z5;j++xq y=nbr z5 xd; wk xQ=lround(z8 Y*.47,Mast::cone(x,y)*(qM*invB*.22)));W xQ-=wk xQ;}z1 it z9 it<3 z7 it){ xw xq a xb t z9 xV xm y z3 y)z2 good xQ)a[t x9 W xQ-v xf; z2 t xq h xN 3,(t-1)/5);zL(a,a+h,a+t,greater<F>());u z5=a[h]xo xV xm y z3 y xq a xb t z9 xw)z2 good xQ)a[t x9 W xQ-u z5; z2 t xq h xN 3,(t-1)/5);zL(a,a+h,a+t,greater<F>());v xf=a[h]xo}u x4=-accumulate(v x1 v+n x1 0)/n; v x4=-accumulate(u x1 u+n x1 0)/n xB x z9 x z3 x)xV z9 y z3 y)W xQ-=u z5+v xf-wk xQ;} alignas(64)float noise[8192];qb I jitter(){uint32_t u=rng(),j=u&4095 xx j==4095)j=4096+((u>>12)&4095); G noise xd;}long long chains,steps,imps,qY;F spanCap[11]xb maxspan=760,swapprob=97,full xm
#define Ck(a) oldW[p[a]]
qo initSpan(){z1 h z9 h<=10 z7 h)xw)spanCap[h]z5=h==10?n:z8 n,2+F(maxspan*(.22+h*.17)/x)xh F arcMode=1,arcGate=645,zg x5 arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls x5 arcPairs x5 arcWould z9 qu Arm{F floor xb qn xb mid xb ok xc;}armF,armR;Z Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,zS=.95;ll enqueued,promoted,held,cut,records;qu Hold{ F qc x5 x[3],y[3];F pos(F j=0)qd{G j>=qc?-1:ix[x xd];} F debt(F j=0)qd{G j>=qc?0:xe 0,-W[x xd][y xd]xh I rebate()qd{ qg v=xZ i){G zp(debt(i)-minimum*Y,0.,zS*Y xh;G weight*v(0 xh qh apply(qd Move&q,F&p xq*a=xn;F r[7],m x5 qZ=-1;qg key=xZ j){G oldW[a xd];}; xs<qc z6{F z=ix[x z4]xx a[z xL==y z4){++held;r[m x9 z xx qZ<0)qZ=z;}qv++cut;} qh zT=qZ>=0&&key(qZ)+margin*Y<z8 0,key(p)q6 zT){++promoted;p=qZ;} r[m x9 q.a;r[m x9 q.d;r[m x9 q.a+q.d-q.b xx q.b!=q.c)r[m x9 q.a+q.d-q.c;qc z9 xs<m z6{ F z=r z4,v=key(z q6 z==p||v>=-minimum*Y)X;F j=qc xx j==capacity&&oldW[x[j xR]<=v)X; z2 j==capacity)--j;qv++qc;q1 j&&oldW[x[j xR]>v){x xd=x[j xR;y xd=y[j xR;--j;}x xd=a[z];y xd=a[z xL z7 enqueued; }G zT xo;}Z qi{qF F S=1<<23;F now,quota[2]={51,51},jg[2]; I toll[2]={.30,.08};qb F code(F x){G(S/2-x)>>23;}qb F age(F i){G i!=now;} qb F lift(F&a,F&b,F&c,F&d,F m xq r=code(m),qX=age(r q6!jg[qX])G-1; z2 m==a)a+=r*S;qv z2 m==b)b+=r*S;qv z2 m==c)c+=r*S;qv d+=r*S;G qX;}qu Entry{F*where,qC;}; qu Book{Entry a[512];F jq z9 qo mark(F&x,F d){a[jq x9{&x,x};x+=d;}qo undo(F b=0){
q1 jq>b){qg[p,v]=a[--jq];*p=v xo qo post(F&x xF x<-S/2 xq r=code(x),k=age(r); mark(x,r*S);mark(jg xH,-1 xh}};}qu Repair{F f[3],g[3],owed;I jj=0.,ji=0.,low,cap;qh qO; qo prepare(qd q2 Hold&wait,qh two,F k=0){ owed=wait.qc;xs<3 z6{f xY wait.pos(i);g z4 xN 250000,wait.debt(i)xh qO=(q2 mode&2)&&(q2 span<0?owed||k<-1-q2 span:k<q2 span);ji=two?q2 weight:0.; low=q2 minimum*Y;cap=q2 zS*Y; jj=beta*xe g x4+ji*zp(g[1]-low,0.,cap),ji*cap)+.01;} qb I add(F a,F b,F c,F d,F x,F y,F z,F t=0 xq qZ[2]={},s z9 xs<owed&&s<2 z6{ F h=f z4 xx h!=a&&h!=b&&h!=c&&h!=d)qZ[s x9 g z4;}F j xN x,y),k xN z,t),l x6 j,k),m xN xe x,y),xe z,t)); F one=zp(-z8 j,k),0,250000),two=zp(-z8 l,m),0,250000);F p x6{two,z8 qZ x4,one),qZ[1]}); G beta*(xe 0,qZ x4-one)+ji*zp(p-low,0.,cap)xh F qm;I beta,temp,coeff; I qJ,zd;Move zt,zz;F qn,ze;qb qo offer(I h,F a,F b,F c,F d,F nx){ z2 h>qJ){zd=qJ;zz=zt;ze=qn;qJ=h;zt.a=a;zt.b=b;zt.c=c;zt.d=d;qn=nx;}qv{ zd=h;zz.a=a;zz.b=b;zz.c=c;zz.d=d;ze=nx xo template<qh reverse>qb qo zR(F a,F b,F d){++qY;F*p=xn; xk W[p[a]][p[b xL],y=W[p x3][p[d xL],z=W[p[d]][p[a xL];F za xN x,z8 y,z)),zI=-1 xx za<-xW S/2){ F zero z9 zI=xW lift(x,y,z,zero,za);za xN x,z8 y,z)q6 zI<0||za<-xW S/2)G;} ll dc=ll(po[d]-po x3)*(pp x3-pp[a])-ll(po x3-po[a])*(pp[d]-pp x3 q6 qk.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*xe-250000,z8 0,za))-coeff*dc+temp*jitter xl z2 zI>=0)h-=xW toll[zI]*Y xx qO&&h>zd-jj)h+=add(a,b,b,d,x,y,z);
z2 h>zd)offer(h,a,b,b,d,za==x?a:za==y?d:a+d-b xh template<qh reverse>qb qo doSwap(F i,F j){ ++qY;F*p=xn;xk W[p[i xR][p xd],y=W[p xd][p[i xL];F z=W[p[j xR][p z4],t=W[p z4][p[j xL]; F za xN z8 x,y),z8 z,t)),zI=-1 xx za<-xW S/2){zI=xW lift(x,y,z,t,za); za xN z8 x,y),z8 z,t)q6 zI<0||za<-xW S/2)G;} ll dc=ll(po xd-po z4)*(pp z4-pp[i xR)-ll(po z4-po[i xR)*(pp xd-pp z4) +ll(po xd-po[j xR)*(pp[j xR-pp z4)-ll(po[j xR-po z4)*(pp xd-pp[j xR q6 qk.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*xe-250000,z8 0,za))-coeff*dc+temp*jitter xl z2 zI>=0)h-=xW toll[zI]*Y xx qO&&h>zd-jj)h+=add(i-1,i,j-1,j,x,y,z,t); z2 h>zd)offer(h,i-1,i,j-1,j,za==x?i-1:za==y?i:za==z?j-1:j xh template<F zv>qb F flank(Arm&f,qd F*qU,F tau){ qd xk zv>0?qm:n-qm,zi=n-x;F*p=xn;F room xb block xb stack xb in xc;F troom=n,flat=n,mid=n; z1 t xm t<=zi z7 t xq i=x+t,j=zv>0?i:n+1-i;F a=zv>0?i:n-i,b=qm; F tail=zv>0?W[p x3][p[a xL]:W[p[a]][p[b xL];F jb=zv>0?W[p[a]][p[b xL]:W[p x3][p[a xL]; f.ok xr=tail-(oldW[p[a]]/2)>=tau;in xr=jb-(oldW[p[a]]/2)>=tau;F zs=zv>0?sl xd:sr xd,zX=zv>0?sr xd:sl xd; room xr=troom xN troom,zX);f.floor xr=flat xN flat,zs);F z=zs xB y:(zv>0?V[p xd].pre:V[p xd].suc)){ F s=(zv>0?ix xf:n+1-ix xf)-x xx s>0)z xN z,s-1);qv z2 zv<0)mid xN mid,-s xh block xr=z; z2 zv<0)f.mid xr xN mid,flat xh F top x5 take=zi x1 qn=zi x1 qc z9 F follow xc xB t=zi;t>=1;--t){ f.qn xr=qn xx f.ok xr)qn=t;follow xr=take xx in xr)take=t;}f.qn x4=qn xB t=zi-1;t>=1;--t){
z2 block[t xL<t)stack[top x9 t+1;q1 top&&block[stack[top xR]>=t)--top; F qr xN t+z8 room xr,qU xr),top?stack[top xR-1:zi);qc+=qr-t xx f.ok xr){ z2 zv>0)z1 u=t+1;u<=qr z7 u)zR<J>(qm,qm+t,qm+u); qv z1 u=t+1;u<=qr z7 u)zR<qq>(qm-u,qm-t,qm xh qv{ z2 zv>0)z1 u=follow xr;u<=qr;u=follow xP)zR<J>(qm,qm+t,qm+u); qv z1 u=follow xr;u<=qr;u=follow xP)zR<qq>(qm-u,qm-t,qm xh}G qc;} qb qo filtered(qd F*qU xq tau=F(-Y*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qC=qY;F qc=flank<1>(armF,qU,tau);qc+=flank<-1>(armR,qU,tau);F cap=n-qm; z1 t xm t<=qm z7 t){cap xN cap,armR.mid xr);q1 cap&&armF.floor[cap]<t)--cap xx!cap x0 F qr xN qU xr,cap);qc+=qr xx armR.ok xr){z1 u xm u<=qr z7 u)zR<J>(qm-t,qm,qm+u xh qv z1 u=armF.qn x4;u<=qr;u=armF.qn xP)zR<J>(qm-t,qm,qm+u xh zg=(zg*15+qc)/16;arcPairs+=qY-qC;arcWould+=qc;}qo scan(){zd=qJ=-1e100; qd F*qU=spanCap[zn(1000)<full?10:zn(10)];qd xk qm;F*p=xn xx zn(100)<swapprob){ xy x6 1,x);i<=z8 x x1 n)z6{F l=le(p z4),r=ri(p z4);xz=l;j<=r xS{ z2 j<i-1 xF ri(p xd)<i)X;doSwap<qq>(j,i xh z2 j>i+1 xF le(p xd)>i)X;doSwap<J>(i,j xh}}} z2 arcMode==2||(arcMode&&zg>=arcGate&&zn(100)>=arcExact)){filtered(qU);G;}ll from=qY;F cap=n; z1 b=x+1;b<n z7 b){cap xN cap,sr x3 q6!cap x0 F qr xN b+z8 cap,qU[b-x]),n); z2 le(p[b xL)>x x2 X;zR<J>(x,b,b x2 xB d=b+2;d<=qr z7 d xF sl[d]<b-x x0 qh bad=J; xz:V[p[d]].pre)z2 ix xd>x&&ix xd<=b){bad=qq;ql;}z2 bad x0 zR<J>(x,b,d xh}cap=n; z1 b=x-1;b>0;--b){cap xN cap,sl[b xL q6!cap x0 F beg x6 b-z8 cap,qU[x-b]),0 q6 ri(p x3)<x)X;
zR<qq>(b-1,b,x)xB a=b-2;a>=beg;--a xF sr[a xL<x-b x0 qh bad=J; xz:V[p[a xL].suc)z2 ix xd>b&&ix xd<=x){bad=qq;ql;}z2 bad x0 zR<qq>(a,b,x xh}cap=n; z1 a=x-1;a>=0;--a){cap xN cap,sr[a xL);xz:V[p[a xL].suc)z2 ix xd>x)cap xN cap,ix xd-x-1 q6!cap x0 F qr xN n,x+z8 cap,qU[x-a]))xB d=x+1;d<=qr z7 d xF sl[d]<x-a x0 zR<J>(a,x,d xh} zg=(15*zg+F(qY-from))/16 xo;F widthChord=36,probChord=9,topChord=6; ll chordWins x5 chordReps x5 chordPairs z9 F je=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qh cross(Repair&f,qd Move*zc=nullptr){qd xk D>0?f.qm:n-f.qm;F*p=xn; qg qX=[](F i){G D>0?i:n+1-i;};qg node=xZ i){G p[qX(i)];}; qg qM=xZ i,F j){G D>0?W[p z4][p[j xL]:W[p[n-j]][p[n-i xL];}; qg rm=[](F i){G D>0?sr z4:sl[n+1-i];};qg lm=[](F i){G D>0?sl z4:sr[n+1-i];}; qu Chord{F a,c,v,w;I key;};Chord list[10];F qc z9 qg top=xZ a,F c){xC rm(a x2)G; z2 D>0?le(p[c xL)>a+1:ri(p[n-c])<n-a)G;F v=qM(a,c),w=qM(c,a q6 zc xq za xN v,w); z2 za>=-xW S/2||xW code(za)!=xW now||!xW jg x4)G; za==v?v+=xW now*xW S:w+=xW now*xW S xx z8 v,w)<-xW S/2)G; list[qc x9{a,c,v,w,0.};G;}z2 z8 v,w)<-xW S/2)G; I key=v+w-qM(a,a)-qM(c,c)-f.beta*z8 0,z8 v,w))*.83+f.temp*jitter xl z2 qc==topChord&&key<=list[qc xR.key)G;F idx=qc<topChord?qc++:qc-1; q1 idx&&list[idx xR.key<key){list[idx]=list[idx xR;--idx;}list[idx]={a,c,v,w,key};}xx zc){++ropen; F h[]={zc->a,zc->a+zc->d-zc->b,zc->d};xv<3 xS z1 k=j+1;k<3 z7 k){ F a=D>0?h xd:n-h xH,c=D>0?h xH:n-h xd xx(je==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c xh}qv z2 x<n){
z1 c=x+2;c<n z7 c)top(x,c)xB a z9 a<x-1 z7 a)top(a,x xh F ml xb mr xc;qh won=J xB u z9 u<qc z7 u){ ++chordReps;qg[a,c,v,w,ignore]=list xP;F len=c-a,umax=a,hi=c xB d=c+1;d<=z8 n,c+widthChord)z7 d){ z2 lm(d)<len x0 qh bad=J xx d>c x2 xV:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qX(ix xf q6 t>a&&t<=c){bad=qq;ql xo z2 bad x0 hi=d;}z2 hi==c)X;ml[c]=mr[c]=n; xy=c-1;i>a;--i){ml z4 xN ml[i xL,lm(i x2);mr z4 xN mr[i xL,rm(i x2 xh F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; z1 b=a+1;b<=z8 c-1,a+widthChord)z7 b){lim xN lim,rm(b)q6!lim x0 xV:(D>0?V[node(b)].suc:V[node(b)].pre)xq t=qX(ix xf q6 t<=c)umax x6 umax,t xh z2 umax>b)X; F qr xN{hi,b+lim,b+len+mr x3})xB d x6 c x1 b+len-ml x3);d<=qr z7 d xF b==a+1&&d==c x2 X; ++chordPairs;rpairs+=zc!=nullptr;F oy=D>0?po[d]-po x3:po[n-b]-po[n-d];F py=D>0?pp[d]-pp x3:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py q6 qk.c+dc>B)X;F m=qM(b,d),t=qM(d,b); F za xN z8 v,w),z8 m,t)q6 za<-xW S/2)X; I z=v+w+m+t-qM(a,a)-qM(b,b)-qM(c,c)-qM(d,d)-f.coeff*dc-f.beta*xe-250000,z8 za,0))+f.temp*jitter xl z2 zc){++rok;z-=xW toll x4*Y;} z2 f.qO&&z>f.qJ-f.jj)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t q6 z>f.qJ){ f.zz=f.zt;f.ze=f.qn;f.zd=f.qJ;f.qJ=z;won=qq; z2 D>0){f.zt.a=a;f.zt.b=b;f.zt.c=c;f.zt.d=d;}qv{f.zt.a=n-d;f.zt.b=n-c;f.zt.c=n-b;f.zt.d=n-a;} F where=za==v?a:za==w?a+d-b:za==m?d:a+d-c;f.qn=D>0?where:n-where xo}}z2 zc&&won)++rhits;G won;}
Z Learn{I out xb in xb err z9 ll samples x5 refreshed z9 qu Note{F x,y,w;I qp;}; Note notes[128];F qc x5 every=2100,zi z9 F prior xc xb blend xm I rho=.039,zV=.1,debt=.25,ridge=.03; qo init(){q8 zk(prior z4,W z4,qS W z4 xh qo sample(F k,I qp){ xk xi k],y=xi k xL;notes[qc x9{x,y,prior xQ,qp};}qo finish(qh truncated){ I ja=notes[qc xR.qp;xy=qc-1;i>=0;--i){qg[x,y,w,qp]=notes z4 xx i+1<qc||!truncated){ I gap=(ja-qp)*qM;I estimate=(-w+out z5+in xf q6 estimate>zV*Y){ I e=zp(gap-estimate,-Y,Y)z7 samples;err+=abs(e); out z5=zp((1.-rho*ridge)*out z5+rho*e,-debt*Y,debt*Y); in xf=zp((1.-rho*ridge)*in xf+rho*e,-debt*Y,debt*Y xh}ja x6 ja,qp xh qc z9} qo sync(xF steps-zi<every)G z7 refreshed;zi=steps; F x xb y xc;q8 x xY F(out z4),y xY F(in z4); q8 xv z3 j)W xI=prior xI-x z4-y xd; F*p=xn;q8 oldW[p z4]=W[p z4][p[i xL]xo Z Flux{ qF F CAP=4096,ITEM=CAP*4,HASH=8192;zx U=uint64_t;qu Mask{U a[8]{}; qo set(F i){a[i>>6]|=U(1)<<(i&63 xh qo del(F i){a[i>>6]&=~(U(1)<<(i&63)xh qh has(F i)qd{G(a[i>>6]>>(i&63))&1;}qh zA(qd Mask&b)qd{ U v z9 xv<8 xS v|=a xd&b.a xd;G v!=0 xo;qu zf{Mask qH,zw;U pre[16],zb;F d,jb,alt; qh anchor;};qu Label{ll dc;I val;float qG;F qZ,group,k,qn;};zf GA[CAP],GB[CAP]; Label pool[ITEM],zj[CAP];F links xc[CAP],qX[HASH],zW,groups;Mask need xb qQ xb due xb cand xc; F succ xc xb cnt xc;U token xb op xb table[64][256]; I w xc xb arc xb mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qh rev; F jf=7,sequence z9 I zK x5 freedom=89;I jq=0.,late=.862;
F beam=640,radius=120,qU=12,preserve xm qb F rk(F x){G rev&&x?n+1-x:x;} ll trials x5 joined x5 scans x5 survive x5 completed x5 wins z9 I tangent,gain;zq zC; F atB xb rankB xb preB xb sucB xc;qh weighted=J;I share=.285,shift=0.,bval xc;qo ze(){shift=0.; xA xk zC.a[rk(t)],k=rk(ix z5);atB xr=k;rankB xH=t;preB xH=atB[t xR;sucB[atB[t xR]=k;} sucB[atB[n]]z9 q8{I v x6 mean,w z4[sucB z4]);bval xY v;shift+=share*(v-arc z4 xh} qb I credit(F k,qd Mask&r){xk sucB xH;I a=k==n||r xO k x2?arc xH:mean; I b=!x||r xO x)?bval xH:mean;G a+share*(b-a xh qb F diffB(qd zf&z,F t,F k){ G z.alt+z.qH xO atB xr)-(rankB xH<=t xh qo prepare(xq*p=xn; zf&zo=GA x4;zo={};zo.anchor=qq;zo.jb z9 zj x4={0,0.,0.f,0,0,0,-1};groups xm I q=x7 xe qk.g,1);coef x6 qk.g,1)*invB;mean=0.;U x=1399123439;q8{ qQ xY{};due xY{};need xY{};cand xY{};cnt z4 z9 F u=p[rk(i)]; op xY rev?(U(V xP.o)<<32)+V xP.p:(U(V xP.p)<<32)+V xP.o;x^=x<<13;x^=x>>7;x^=x<<17;token xY x;xv z3 j){ F v=p[rk(j)];F r=rev?E[v]xP.e:E xP[v].e;w xI=(rev?W[v]xP:W xP[v])+lround(x7 qM*r)-q*r; z2 w xI>=Y*gate||j==i x2 cand z4 xK j xh arc xY w z4[i==n?0:i xL;mean+=arc z4;} mean=mean/(n x2+impair*Y;ze xl z1 xj z3 i xq u=p[rk(i)];qd Node&h=V xP; due[rev?n+1-h.l:h.r]xK i);qQ[xe rev?n+1-h.r:h.l,i-radius)]xK i);qd qg&pred=rev?h.suc:h.pre; z2 pred.empty())zo.zw xK i)xB v:pred){ F j=rk(ix[v]q6!need z4 xO j)){need z4 xK j);succ xd[cnt xd x9 i xo zo.qH xK i);zo.zb^=token z4;}
zj x4.val=shift-credit(0,zo.qH)xB t=2;t z3 t)z1 q z9 q<8 z7 q)qQ xr.a[q]|=qQ[t xR.a[q]; U zY z9 q4{xC(j&31))zo.pre[j/32]=zY;zY+=op xd;} xv<=n/8 xS z1 k xm k<256 z7 k xq i=j*8+qy(k);table xd xH=table xd[k&(k-1)]+(i<=n?op z4:0 xh }qb U qC(qd zf&g,F k xq i=k>>5,b=i*4;zm r=zm(g.qH.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre z4+table x3[r&255]+table[b xL[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Z Fare{ I share=.41,cap=1.25;float ja xc xc;qo init(){xu{ xk xi rk(i)],r=rev?n+1-xt l:q7;ll qI z9 z1 t=n;t>=i;--t xF t<r&&!need[t xL xO i)){ qI+=ll(F(op z4))*F(op[t xL>>32)-ll(F(op z4>>32))*F(op[t xL);qI x6 qI,0LL xh qv qI z9 ja xr xY float(share*z8 cap*Y,coef*qI)xh}}qb I subtotal(qd zf&g,F t,F jl){ z2 jl>t)G 0.;I q=0.;xy=jl>>6;i<=(t>>6)z6{ U qW=g.qH xE xx i==t>>6)qW&=~U(0)>>(63-(t&63)); q1 qW){q+=ja xr[64*i+qj(qW)];qW&=qW-1 xo G q xo qb float trim(){ z2 zW<=beam)G-1e30f; zL(pool,pool+beam,pool+zW,[](qd Label&a,qd Label&b){G a.qG>b.qG;});zW=beam; G pool[beam].qG;}qh optimize(xX I old=qz;prepare xl Fare::init xl zf*qO=GA,*qn=GB; xA z2 xG zW z9 float worst=-1e30f xB g z9 g<groups z7 g){ xC(g&255)&&xG zf&z=qO[g]z7 scans;F f x5 qA z9 xs<8 z6{ U qW=z.qH xE xx!f&&qW)f=i*64+qj(qW);U d=qW&due xr xE xx d){ z2 qA||(d&(d-1))){qA=-1;ql;}qA=i*64+qj(d xh}z2 qA<0)X; z2 t-f>radius xF qA&&qA!=f)X;qA=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z.qH xO t);qg add=xZ k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k q6 z8 nd,bd)>qU)G;
U a=qC(z,k);ll diff=ll(F(op xH))*F(a>>32)-ll(F(a))*F(op xH>>32);I val=-1e100;F sel=-1; z1 h=z.jb;h>=0;h=zj[h].qn){++joined;I r=zj[h].val+w[zj[h].k]xH xx r>val)val=r,sel=h;} val-=coef*diff xx z.qH xO k-1))val+=(1.-share)*(mean-arc[k xR); F b=preB xH xx z.qH xO b))val+=share*(mean-bval x3 q6 t==n)val+=w xH x4-credit(k,z.qH); I env=weighted?nd+share*(bd-nd):I(z8 nd,bd)); float zN=val+fare-(k<=t?Fare::ja xr xH:0.f)+Y*env*(gamma+quad*env); z2 preserve&&((k==t&&z.anchor)||(k==atB xr&&!z.alt)))zN=1e30f xx zN<worst)G; pool[zW x9{zj[sel].dc+diff,val,zN,sel,g,k,nd}xx zW==ITEM)worst=trim(xh xx qA){ z2 z.zw xO qA)&&qQ xr xO qA))add(qA xh qv{xs<8 z6{ U qW=z.zw xE&qQ xr xE xx!qW)X xx gate>-9.){U can z9 z1 h=z.jb;h>=0;h=zj[h].qn)can|=cand[zj[h].k]xE xx i==f/64)can|=U(1)<<(f&63);qW&=can;} q1 qW xq k=i*64+qj(qW);qW&=qW-1;add(k xh}}}xC zW xa trim xl survive+=zW; z2 t==n x0 zB(qX,0,qS qX);groups z9 z1 h z9 h<zW z7 h){qg u=pool[h];F k=u.k; links xr[h]=(u.qZ<<9)+k;qd zf&z=qO[u.group];Mask r=z.qH;r.del(k); U zb=z.zb^token xH;F idx=zb&(HASH-1);q1 qX[idx]){qg&old=qn[qX[idx]xR; z2 old.zb==zb&&!memcmp(&old.qH,&r,qS r)x0 idx=(idx x2&(HASH-1 xh xC qX[idx]){ zf&y=qn[groups];qX[idx]=++groups;y=z;y.zb=zb;y.qH=r;y.alt=diffB(z,t,k); y.d=u.qn;y.jb=-1;y.anchor=!y.d;y.zw.del(k);xs<cnt xH z6{ F v=succ xH z4 xx!r.zA(need[v]))y.zw xK v xh xy=(k>>5)+1;i<=n/32 z6 y.pre z4-=op xH;} zf&y=qn[qX[idx]xR;u.qn=y.jb;y.jb=h;u.val-=credit(k,r);zj[h]=u;}swap(qO,qn xh ++completed;tangent=-1e90;F at=-1;
xs<zW z6 z2 pool z4.val>tangent&&qk.c+pool z4.dc<=B)tangent=pool z4.val,at=i xx at<0 xa zq trial=qk;trial.a[rk(n)]=xi rk(pool[at].k)]; xy=n-1,h=pool[at].qZ;i;--i xq z=links z4[h];trial.a[rk(i)]=xi rk(z&511)];h=z>>9;}trial.zy xl z2 trial.qp()>qz+1e-14){++wins;qI=trial;qz=trial.qp xl gain+=100.*(exp(qz)-exp(old))/(Q+100000*(n-1)xh xU}qh recorded=J;qo capture(I qD){ xC recorded&&qD>=.25){zC=qI;recorded=qq xo qo final(xX I qL=xg; z2 qL+.004>=qr)G;qk=qI;qR xl zK=0. xx!recorded)zC=qk;xu{xk xn z4; zK+=z8 i-le(x),120)+z8 ri(x)-i,120 xh zK*=.5/n xx zK>freedom)G; I stop=qL+(qr-qL)*(zK>53?.55:.92);I factor=sqrt(480./n)*zp(sqrt((stop-qL)/.49),.25,1.1); F zG=zp(F(beam*factor),64,1800),miss z9 I pace=0.;xs<jf z6{I a=xg,zs=stop-a; z2 zs<.004||miss>=3 x0 rev=(i+sequence)&1;qk=qI;qR xl weighted=i>=3;beam=zG xx i>=2){ beam=zp(F(zG*(.72+uni()*.93)),64,2048);radius=43+zn(137);gate=-.95-.55*uni xl gamma=-.038-.14*uni xl impair=-.095-.215*uni xl quad=-.004-.018*uni(xh z2 pace>0 xF zs<pace*74 x0 beam xN beam,F(z8 3000.,zs*.82/pace))xh I mark=qz xx!optimize(stop)x0 I speed=(xg-a)/beam; pace=pace?.4*pace+.6*speed:speed xx qz>mark+1e-14)miss z9 qv++miss;}jq+=xg-qL xo Z Site{ I qp xb avg;I bonus(F t){G zp(.83*qp xr,-.65*Y,.65*Y xh qo note(F t,I qn){I y x6 0.,qn)-xe 0,-W[xi t]][xi t xL]); I a=zp(y,-2.*Y,2.*Y);avg+=.0017*(a-avg);qp xr+=.116*(a-avg-qp xr xh}Z qN{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
qu Pending{Move zM,other;F jd,zG,qc;I zI,alt;qh valid; qo reverse(xW Book&book){book.undo(zG);F a=zM.a,b=zM.b,c=zM.c,d=zM.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval xl m.apply xl xy:{a,b,c,d})q3; --Learn::qc xo;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Z Cup{ qF F K=4;F zE xb zV xb zl,nxt xb target xc xb degree xc;F q,task[K]xb qs[K]; qh augment(F i){z1 k z9 k<degree z4 z7 k xq j=target z4 xH xx zV xd==zl)X; xC zE xd){zE xd=i;G qq xo z1 k z9 k<degree z4 z7 k xq j=target z4 xH xx zV xd==zl)X; zV xd=zl xx augment(zE xd)){zE xd=i;G qq xo G J;}qh cover(qh){xu{ zE xY nxt xY degree z4 z9 xz=i+1;j z3 j){ xk xn z4,y=xn xd xx zr xQ||q7<=xD l)target z4[degree z4 x9 j xo xy=n;i;--i){++zl;augment(i xh q z9 xu z2 zE z4)nxt[zE z4]=i;qv++q; z2 q>K||q<2 xa q z9 xu xC zE z4){qs[q]z9 xz=i;j;j=nxt xd)task[q][++qs[q]]=xn xd z7 q;}G qq xo
#undef F
#undef G
#undef I
#undef J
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
#undef zx
#undef zy
#undef zz
#undef zA
#undef zB
#undef zC
#undef zD
#undef zE
#undef zF
#undef zG
#undef zH
#undef zI
#undef zJ
#undef zK
#undef zL
#undef zM
#undef zN
#undef zO
#undef zP
#undef zQ
#undef zR
#undef zS
#undef zT
#undef zU
#undef zV
#undef zW
#undef zX
#undef zY
#undef zZ
#undef ja
#undef jb
#undef jc
#undef jd
#undef je
#undef jf
#undef jg
#undef jh
#undef ji
#undef jj
#undef jk
#undef jl
#undef jm
#undef jn
#undef jo
#undef jp
#undef jq
#undef z1
#undef z2
#undef z3
#undef z4
#undef z5
#undef z6
#undef z7
#undef z8
#undef z9
#undef xa
#undef xb
#undef xc
#undef xd
#undef xe
#undef xf
#undef xg
#undef xh
#undef xi
#undef xj
#undef xk
#undef xl
#undef xm
#undef xn
#undef xo
#undef xp
#undef xq
#undef xr
#undef xs
#undef xt
#undef xu
#undef xv
#undef xw
#undef xx
#undef xy
#undef xz
#undef xA
#undef xB
#undef xC
#undef xD
#undef xE
#undef xF
#undef xG
#undef xH
#undef xI
#undef xJ
#undef xK
#undef xL
#undef xM
#undef xN
#undef xO
#undef xP
#undef xQ
#undef xR
#undef xS
#undef xT
#undef xU
#undef xV
#undef xW
#undef xX
#undef xY
#undef xZ
#undef x0
#undef x1
#undef x2
#undef x3
#undef x4
#undef x5
#undef x6
#undef x7
#undef x8
#undef x9
#undef q0
#undef q1
#undef q2
#undef q3
#undef q4
#undef q5
#undef q6
#undef q7
#undef q8
#include <memory>
#define F int
#define G return
#define I double
#define J false
#define X continue
#define Y edgeScale
#define Z namespace
#define qa vector
#define qb inline
#define qc count
#define qd const
#define qe push_back
#define qf while
#define qg auto
#define qh bool
#define qi Ledger
#define qj __builtin_ctzll
#define qk cur
#define ql break
#define qm pivot
#define qn next
#define qo void
#define qp value
#define qq true
#define qr end
#define qs size
#define qt reroute
#define qu struct
#define qv else
#define qw choices
#define qx feasible
#define qy __builtin_ctz
#define qz bestVal
#define qA mandatory
#define qB cheap
#define qC before
#define qD progress
#define qE start
#define qF constexpr
#define qG rank
#define qH rest
#define qI best
#define qJ highest
#define qK include
#define qL begin
#define qM price
#define qN Recourse
#define qO active
#define qP cost
#define qQ release
#define qR reset
#define qS sizeof
#define qT states
#define qU limit
#define qV backwards
#define qW bits
#define qX slot
#define qY scanned
#define qZ prev
#define za weak
#define zb hash
#define zc rescue
#define zd second
#define ze alternate
#define zf Group
#define zg arcHistory
#define zh heap
#define zi last
#define zj live
#define zk memcpy
#define zl stamp
#define zm unsigned
#define zn pick
#define zo root
#define zp clamp
#define zq Plan
#define zr desc
#define zs left
#define zt move
#define zu retain
#define zv side
#define zw ready
#define zx using
#define zy assess
#define zz backup
#define zA intersects
#define zB memset
#define zC parent
#define zD delta
#define zE owner
#define zF trace
#define zG base
#define zH mask
#define zI paid
#define zJ cursor
#define zK mobility
#define zL nth_element
#define zM original
#define zN priority
#define zO random
#define zP read
#define zQ rightEnd
#define zR tryIt
#define zS ceiling
#define zT changed
#define zU pending
#define zV seen
#define zW items
#define zX right
#define zY total
#define zZ bitset
#define ja future
#define jb head
#define jc mobile
#define jd otherPivot
#define je rescueMode
#define jf rounds
#define jg balance
#define jh bestOut
#define ji discount
#define jj extra
#define jk fill
#define jl first
#define jm leftEnd
#define jn rebuild
#define jo support
#define jp switched
#define jq used
#define z1 for(F
#define z2 if(
#define z3 <=n;++
#define z4 [i]
#define z5 [x]
#define z6 ;++i)
#define z7 ;++
#define z8 min(
#define z9 =0;
#define xa )G J;
#define xb [N],
#define xc [N]
#define xd [j]
#define xe max(
#define xf [y]
#define xg cpu()
#define xh );}
#define xi qk.a[
#define xj i=1;i
#define xk F x=
#define xl ();
#define xm =1;
#define xn qk.a
#define xo ;}}
#define xp .qs()
#define xq ){F
#define xr [t]
#define xs z1 i z9 i
#define xt V z5.
#define xu z1 xj z3 i)
#define xv z1 j z9 j
#define xw z1 x xm x z3 x
#define xx ;z2
#define xy z1 i
#define xz z1 j
#define xA z1 t xm t z3 t){
#define xB ;z1
#define xC z2!
#define xD V xf.
#define xE .a z4
#define xF ){z2
#define xG xg>=qr xa
#define xH [k]
#define xI z4 xd
#define xJ V z4.
#define xK .set(
#define xL +1]
#define xM xc={}
#define xN =z8
#define xO .has(
#define xP [u]
#define xQ z5 xf
#define xR -1]
#define xS z7 j)
#define xT [xn z4]
#define xU G qq;
#define xV z1 y
#define xW qi::
#define xX I qr){
#define xY z4=
#define xZ [&](F
#define x0 )ql;
#define x1 +1,
#define x2 +1)
#define x3 [b]
#define x4 [0]
#define x5 =0,
#define x6 =xe
#define x7 .000002*
#define x8 .qL(),
#define x9 ++]=
#define q0 qa<F>
#define q1 qf(
#define q2 Pend::
#define q3 oldW xT=W xT[xi i xL]
#define q4 xz xm j z3 j)
#define q5 :xt pre)
#define q6 )xx
#define q7 xt r
#define q8 xs z3 i)
#line 417 "PF.cpp"
Z Loom{zx Byte=zm char;qF I neg=-1e90;qF F cap=80000000; F d[4],x[4]xb ch xb r xb O[4]xb P[4]xb lo[4]xb hi[4]xc; F dep[4][4]xb qE[4]xb finish[4]xb beg xb L xb H xc; F bot xc xb top xc xb zl xc xb rank0 xb zs[4][4]xb zX[4][4]xc;qu Arena{F r x5 m x5 c z9 unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>zF;qo reserve(F a,F b,F t){ z2 r<a)buf.qR(),buf.qR(new I[r=a]q6 m<b)addr.qR(),addr.qR(new F[m=b]); z2 c<t)zF.qR(),zF.qR(new Byte[c=t]xh}arena;I a xc xb b xc xb z xc xb w xc xb co; F why,qT,rows,jq;qb I fee(F i,F k,F y){ G co*(ll(O z4[d z4]-O z4 xH)*xD p-ll(P z4[d z4]-P z4 xH)*xD o xh qo setup(F rad xq id[]={0,1,2,3}; xs<Cup::q z6 xv<i xS z2 Cup::qs[id z4]>Cup::qs[id xd])swap(id z4,id xd); xs<4 z6{d xY i<Cup::q?Cup::qs[id z4]:0 xB u xm u<=d z4 z7 u){ F y=x z4 xP=Cup::task[id z4]xP;ch xf=i;r xf=u;O z4 xP=O z4[u xR+xD o;P z4 xP=P z4[u xR+xD p xo xs<4 z6{z1 u xm u<=d z4 z7 u xq y=x z4 xP;lo z4 xP x6 xD l,lo z4[u xR x2; xv<4 xS dep xI xP=dep xI[u xR xB p:xD pre)dep z4[ch[p]]xP x6 dep z4[ch[p]]xP,r[p]xh hi z4[d z4]=n xB u=d z4;u;--u)hi z4[u xR xN V[x z4 xP].r,hi z4 xP)-1;}F m z9 xu{ F y=xn z4;rank0 xf=i xx ch xf)beg[++m]=i;}beg[m xL=n+1;xz xm j<4 z7 j xq k z9 z1 u z9 u<=d xd z7 u){ z2 u>rad)lo xd xP x6 lo xd xP,rank0[x xd[u-rad]]q6 u+rad<d xd)hi xd xP xN hi xd xP,rank0[x xd[u+rad xL]-1); q1 k<d x4&&dep x4 xd[k xL<=u)++k;qE xd xP=dep xd x4 xP;finish xd xP=k xo z1 xj<4 z6 xz xm j<4 xS z2 i!=j xq a x5 b z9 z1 u z9 u<=d z4 z7 u){
q1 a<=d xd&&(hi xd[a]<lo z4 xP||a<dep xI xP))++a;q1 b<d xd&&lo xd[b xL<=hi z4 xP&&dep xd z4[b xL<=u)++b; zs xI xP=a;zX xI xP=b xo F l x5 h z9 xs<=m z6{q1 h<d x4&&lo x4[h xL-h-1<=i)++h; q1 l<d x4&&hi x4[l]-l<i)++l;L xY xe l,beg[xe 0,i-rad)]-i);H z4 xN h,beg[z8 m,i+rad)xL-1-i xh I g x6 1,qk.g);co=g*invB;qg qP=xZ u,F v){G E xP[v].g-x7 g*E xP[v].e;}; z1 v xm v z3 v){I zG=qP(x[ch[v]][r[v]xR,v)xB u z9 u z3 u)w xP[v]=qP(u,v)-zG;} z1 u z9 u z3 u)z1 k z9 k<=d x4 z7 k){a xP xH=w[x x4 xH]xP;b xP xH=w xP[x x4 xH];z xP xH=fee(0,k,u xh} zx D2[[gnu::vector_size(16)]]=I;zx I2[[gnu::vector_size(16)]]=long long; qb D2 load(qd I*p){D2 v;zk(&v,p,16);G v;} qb I2 readTag(qd ll*p){I2 v;zk(&v,p,16);G v;} qb qo store(qo*p,qd qg&v){zk(p,&v,16 xh qb D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,zq&out,xX qT=rows=jq=why z9 xC Cup::cover(J)||Cup::q>4){why=2;G neg;} setup(rad);F K=d x4 x1 A=d[1]x1 B=d[2]x1 C=d[3]x1 sz=B*C*K;arena.reserve(4*sz,A*B*C,z8 cap,A*sz)); I*buf=arena.buf.get xl F*addr=arena.addr.get xl Byte*zF=arena.zF.get xl zB(zl,-1,qS zl); F v[4]={},step[]={0,0,C,1}xB&u=v[1];u<A z7 u) z1 v2=zs[1][2]xP;v2<=zX[1][2]xP z7 v2){v[2]=v2; z1 v3 x6 zs[1][3]xP,zs[2][3][v2]),e xN zX[1][3]xP,zX[2][3][v2]);v3<=e z7 v3){ xC(rows++&1023)&&xg>=qr){why xm G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; z1 xj<4 z6{F j=v z4;l x6 l,xe qE xI,lo xI-h));p xN p,z8 finish xI,hi xI-h)xh z2 l>p)X xx qT+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=qT-l;Byte*path=zF+qT;
qT+=p-l+1;ll tag xc;zB(tag+l,0,(p-l x2*qS(ll));I*dst=buf+id*K; F zi[]={0,x[1]xP,x[2][v2],x[3][v3]}xB xj<4 z6{I*row=dst+i*sz xx!v z4){ jk(row+l,row+p x1 neg q6!h)row x4 z9 X;}F j=v2-(i==2),k=v3-(i==3); z2 zl xd xH!=u-(i==1)){jk(row+l,row+p x1 neg);X;}F ll x6 l,bot xd xH),rr xN p,top xd xH); z2 ll>rr){jk(row+l,row+p x1 neg);X;}jk(row+l,row+ll,neg);jk(row+rr x1 row+p x1 neg);F y=zi z4;I f z9 z1 c xm c<i z7 c)f+=fee(c,v[c],y);I d1=i==1?0:w[zi[1]]xf,d2=i==2?0:w[zi[2]]xf,d3=i==3?0:w[zi[3]]xf; I*src=dst-step z4*K;F k0=ll;for(;k0<rr;k0+=2 xq k=k0; D2 e0=load(src+k)+load(a xf+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z xf+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))xh z1 k=k0;k<=rr z7 k){ I e0=src xH+a xf xH,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0 x6 e0,e1),p1 x6 e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row xH x6 p0,p1)+z xf xH+f;tag xH|=t<<(i*2 xh} dst[l]=h?neg:0.;path x4=tag[l]xB k=l+1;k<=p z7 k){ I e0=dst[k xR,e1=dst[sz+k xR+b[zi[1]]xH,e2=dst[2*sz+k xR+b[zi[2]]xH,e3=dst[3*sz+k xR+b[zi[3]]xH; I p0 x6 e0,e1),p1 x6 e2,e3);path[k-l]=tag xH|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst xH x6 p0,p1 xh++jq;zl[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p xo I qI=neg;F h=-1; xs<4 z6 z2 buf[(i x2*sz xR>qI)qI=buf[(i x2*sz xR,h=i xx h<0){why=4;G neg;}
xs<4 z6 v xY d z4;out=qk xB t=n;t;--t xq where=addr[(v[1]*B+v[2])*C+v[3]]+v x4;
#line 473 "PF.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
I g x6 1,qk.g),real=out.g-qk.g-co*(out.c-qk.c)-g*x7(out.e-qk.e);G real xo Z Loom{ F radius=8,passes,wins,all;I spent,saved;qh small(xq stack[4],c z9 xu{ xk qI xE,j z9 for(;j<c z7 j xq z=stack xd xx zr[z]z5||V[z].r<=xt l x0}z2 j==c xF c==4 xa stack[c x9 x xo xU}qo run(xX I qE=xg xx qE+.01>=qr||!small())G;qk=qI; xC Cup::cover(J))G;F qT xm xs<Cup::q z6 qT*=Cup::qs z4+1; F rad=qT<(qr-qE)*25.e6?n:z8 n,radius);F miss z9 xs<20&&miss<2&&xg+.005<qr z6{zq out; I gain=solve(rad,out,qr-.003 q6 why)ql z7 passes;all+=rad==n; z2 gain>1.e-8&&out.c<=B&&out.qp()>qz+1.e-13){I old=qz;qk=out;zu()z7 wins;miss z9 saved+=100.*(exp(qz)-exp(old))/(Q+100000.*(n-1)xh qv{z2 rad==n x0 rad xN n,rad*2)z7 miss xo spent=xg-qE xo  Z PinCohort131{ F L xb R xb cut,at xc; qh oracle(zq*out=nullptr){ F l xb r xb heads xM,qn xb zh xb sz z9 copy(L,L+n x1 l);copy(R,R+n x1 r); xs<n z6{xk top z4 xx l z5>r z5 xa xV:xt suc)l xf x6 l xf,l z5+1 xh xy=n-1;i>=0;--i){xk top z4 xx l z5>r z5 xa xV q5 r xf xN r xf,r z5-1 xh xw){qn z5=heads[l z5];heads[l z5]=x;} xA z1 x=heads xr;x;x=qn z5){ F v=r z5*512+x,j=++sz;q1 j>1&&v<zh[j/2])zh xd=zh[j/2],j/=2;zh xd=v; } xC sz||zh[1]/512<t xa z2 out)out->a xr=zh[1]&511; F v=zh[sz--],j xm q1 2*j<=sz xq a=2*j xx a<sz&&zh[a xL<zh[a])++a xx zh[a]>=v x0 zh xd=zh[a];j=a;}zh xd=v; } xU } qh project(qd zq&old,qd zq&membership,zq&q,xX F site xM,oldAt xb qG xb l xb r xb zv xc; xu{oldAt[old xE]=i;zv[membership xE]=i<cut?1:i>cut?2:0;} xw){
l z5=zv z5==1?xt l:zv z5==2?xe cut x1 xt l):cut; r z5=zv z5==1?z8 cut-1,q7):zv z5==2?q7:cut; z2 l z5>r z5 xa F t=oldAt z5;qG z5 z9 z2 l z5<=t&&t<=r z5)qG z5=t,site xr=x; } xw)xC qG z5){ z2 xG zZ<N>zV; qg aug=[&](qg self,F y)->qh{ F c=zp(oldAt xf,l xf,r xf); z1 pass z9 pass<2 z7 pass)z1 d z9 c-d>=l xf||c+d<=r xf z7 d)z1 t:{c-d,c+d}){ z2 t<l xf||t>r xf||zV xr||(!pass&&site xr)||(pass&&!site xr))X;zV xK t); xC site xr||self(self,site xr)){site xr=y;qG xf=t;xU} } G J; }; xC aug(aug,x)xa } z1 k z9 k<n&&xg<qr z7 k){ qh ok=qq; xw)xV:xt suc)z2 qG z5>qG xf){ z2 zv z5!=zv xf||qG xf<l z5||qG xf>r z5||qG z5<l xf||qG z5>r xf xa swap(site[qG z5],site[qG xf]);swap(qG z5,qG xf);ok=J; } z2 ok){copy(site x1 site+n x1 q.a x2;q.zy xl xU} } G J; }

qh run(qd zq&zo,zq&candidate,xX z2 n<5||zo.c>B||xG F pin z9 I zn=1e90; xu at[zo xE]=i,L xY xJ l,R xY xJ r; xw)z2 L z5==R z5&&L z5>=xe 3,n/9)&&L z5<=n-xe 3,n/9)){ F t=L z5,w z9 xu w+=L z4<t&&t<R z4; z2 w>=2&&abs(t-.5*n)-.15*w<zn)zn=abs(t-.5*n)-.15*w,pin=x; } xC pin xa cut=L[pin]; qh jc xM;q0 M; xw)z2 L z5<cut&&R z5>cut){ z2 xg>qr-.002 xa F a=L z5,b=R z5 xx at z5<cut)L z5=cut+1;qv R z5=cut-1; jc z5=oracle xl L z5=a;R z5=b xx jc z5)M.qe(x); } z2 M xp<2 xa qd I gInv=1./xe 1,zo.g); qg u=xZ x,F y){G E xQ.g*gInv-x7 E xQ.e;}; qu Edge{F x,y;I v;}; qa<Edge>es;I bestIn xb jh xc; jk(bestIn,bestIn+n x1-1e10);jk(jh,jh+n x1-1e10); xw)z2 x!=pin)xV xm y z3 y)z2 y!=pin&&(jc z5||jc xf)&& x!=y&&!anc xQ&&(zr z5&anc xf).none()&& xe L z5,L xf-1)<=z8 R z5,R xf-1)&&((L z5<cut&&L xf<cut)||(R z5>cut&&R xf>cut))){ I v=u(x,y);bestIn xf x6 bestIn xf,v);jh z5 x6 jh z5,v); z2 jc z5&&jc xf&&(at z5<cut)==(at xf<cut))es.qe({x,y,v}); } for(qg&e:es)e.v=2.6*e.v-jh[e.x]-bestIn[e.y]; sort(es x8 es.qr(),[](qg a,qg b){G a.v>b.v;}); F dsu xb qs xb nxt xM,pre xM;iota(dsu,dsu+n x1 0);jk(qs,qs+n x1 1); qg get=[&](qg self,F x)->F{G dsu z5==x?x:dsu z5=self(self,dsu z5 xh; for(qg e:es){ z2 e.v<-.0008 x0 xk get(get,e.x),y=get(get,e.y); z2 x==y||nxt[e.x]||pre[e.y]||qs z5+qs xf>6)X; dsu xf=x;qs z5+=qs xf;nxt[e.x]=e.y;pre[e.y]=e.x; } qu zf{q0 a;ll o x5 p z9 I gain z9}; qa<zf>sides[2];ll leftO x5 rightP z9 zZ<N>oldLeft; z1 xj<cut z6{leftO+=V[zo xE].o;oldLeft xK zo xE xh xy=cut+1;i z3 i)rightP+=V[zo xE].p;
z1 x:M)xC pre z5){ F d=at z5>cut;zf a; xV=x;y;y=nxt xf){ a.a.qe(y);a.p+=xD p;a.o+=xD o; I b[2]={}xB z xm z z3 z)z2 z!=pin&&!jc[z])b[at[z]>cut]x6 b[at[z]>cut],xe u(y,z),u(z,y))); a.gain+=b[1-d]-b[d]; } sides[d].qe(zt(a)); } qa<Edge>options; z1 a z9 a<(F)sides x4 xp z7 a)z1 b z9 b<(F)sides[1]xp z7 b){ qg&x=sides x4[a];qg&y=sides[1]x3 xx x.a xp!=y.a xp)X; ll zD=(leftO-x.o+y.o)*(rightP-y.p+x.p)-leftO*rightP; options.qe({a,b,x.gain+y.gain-.3*zD*invB+.0006*x.a xp}); } sort(options x8 options.qr(),[](qg a,qg b){G a.v>b.v;}); qh got=J;F decoded x5 examined z9 zq qI; for(qg e:options){ z2 xg>qr-.001||decoded>=12||examined++>=100 x0 qg&a=sides x4[e.x].a;qg&b=sides[1][e.y].a; zZ<N>zs=oldLeft xB x:a)zs.qR(x)xB x:b)zs xK x); qh valid=qq; for(size_t x=zs._Find_first xl x<N;x=zs._Find_next(x))z2(anc z5&~zs).any()){valid=J;ql;} xC valid)X; xw){ L z5=xt l;R z5=q7; z2 x==pin)L z5=R z5=cut;qv z2 zs z5)R z5 xN R z5,cut-1);qv L z5 x6 L z5,cut x2; } zq shape,q; xC oracle(&shape))X; ++decoded; xC project(zo,shape,q,qr-.0005)||q.c>B)X; xC got||q.qp()>qI.qp())qI=q,got=qq; } z2 got)candidate=qI; G got; } }

qo chained(I qr xF xg>=qr)G;qk=qI;qR xl initW xl Learn::init xl xs<4096 z6{noise xY-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)xh I qE=xg,blockT=heat*Y;q8 q3; F accepted x5 attempt z9 ll improves x5 turn x5 stuck x5 same x5 zl z9 I now=qE;q1 qq){ z2(chains&15)==0||qY-zl>=250000){now=xg;zl=qY;}z2 now>=qr)G; I qD=(now-qE)/(qr-qE);static qh pinGate=J; xC pinGate&&qD>.32&&n>=17&&qr-now>.52){ pinGate=qq; zq q;qd I st=xg; qh got=PinCohort131::run(qI,q,z8 qr-.32,st+.024)); z2 got){ qg zz=seed;qd I z=xg,w xN qr-.21,z+.103); qk=q;zu xl qR xl anneal(z,w,J); seed=zz;qk=qI;qR xl xv z3 j)oldW[xn xd]=W[xn xd][xi j xL]; } now=xg xx now>=qr)G;qD=(now-qE)/(qr-qE); } Flux::capture(qD q6 Flux::jf&&qD>=Flux::late){ zq current=qk;I old=qz;Loom::run(qr);Flux::final(qr);qk=qz>old+1e-12?qI:current;qR xl q8 q3;Flux::jf z9 now=xg xx now>=qr)G; qD=(now-qE)/(qr-qE xh Repair r{};r.qm=zn(n x2;F tour=(ctrl&2)?zn(tourMax):3; xv<tour z7 j xq d=zn(n x2;qg w=[](F k){G W[xi k]][xi k xL];}xx w(d)<w(r.qm))r.qm=d; }++chains;F lo=n,hi z9 F depth=(ctrl&2)?dmin+zn(dband):4+zn(14);Move trail[64]; xW Book book;copy_n(xW quota,2,xW jg);qg forbid=xZ e){ xk xi e],y=xi e xL;F*p=&W xQ;book.mark(*p,-xW S*(1+xW now)xh; I T=(ctrl&1)?blockT:Y*(heat*(1.-qD)+.006*qD);zq keep,origin=qk; I orig=qk.qp(),record=qz;I kbest=-1e100;F zT z9 qN::Pending qt{}; q2 Hold wait{},saved{};qh jp=J,armed=J,had=J,waiting=J,contains=J;
qh visited=J,pickedBackup=J xB k z9 k<depth z7 k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=Y*gumb*(1.-roll*qD)*uni xl r.coeff=qk.g*invB;xW now=k;r.prepare(wait,k+2<depth,k);r.scan xl z2 k&&je&&trail[k xR.b==trail[k xR.c&&xW jg x4&&zn(100)<rescueProb){qg p=&trail[k xR; z2 je>1){cross<1>(r,p);cross<-1>(r,p xh qv z2 rng()&1)cross<1>(r,p);qv cross<-1>(r,p xh z2 zn(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins xx k)Site::note(r.qm,r.qJ); z2 qt.valid){zx Z qN z7 offered;I continuation=qt.zI+xe 0.,r.qJ); qh back=continuation+margin*Y<qt.alt+Site::bonus(qt.jd q6 mode==2)back=back&&k<=2; z2 mode==3)back=back&&qD>.42 xx back){ ++rewound;qt.reverse(book);wait=saved;jp=had;armed=waiting;--k;visited=qq; r.zt=qt.other;r.qn=qt.jd;r.qJ=qt.alt;r.zd=-1.e100 z7 qt.qc;} qt.valid=J;}z2 r.qJ<-1e10 x0 I qC=qk.qp xl F oldSize=book.jq;xW now=k; saved=wait;had=jp;waiting=armed;jp|=armed;Move q=r.zt;trail xH=q;q.eval xl forbid(q.a);forbid(q.b);forbid(q.d q6 q.b!=q.c)forbid(q.c);lo xN lo,q.a);hi x6 hi,q.d);q.apply()z7 steps; qg update=xZ i xq&w=W xT[xi i xL];book.post(w);oldW xT=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c q6 q.b!=q.c)update(q.a+q.d-q.b);zu xl r.qm=r.qn; z2(q2 mode&1)&&k+1<depth)armed=wait.apply(q,r.qm);I val=qk.qp xl Learn::sample(r.qm,val); z2 val>kbest){keep=qk;kbest=val;zT=k+1;pickedBackup=visited;contains=jp xx visited)++qN::won;} z2 qN::mode&&qt.qc<qN::maxBack&&r.qJ-r.zd<qN::spread*Y&&k+1<depth){
I zI=(val-qC)*qM xx zI<r.zd-qN::trigger*Y){ qt.zM=q;qt.other=r.zz;qt.zG=oldSize;qt.zI=zI;qt.jd=r.ze; qt.alt=r.zd-qN::faith*r.temp*3.;qt.valid=qq xo z2(steps&63)==0||qY-zl>=250000){now=xg;zl=qY xx now>=qr x0}z2 ctrl&4){ I residual=(val-orig)*qM-z8 0,W[xi r.qm]][xi r.qm xL]); z2(q2 mode&4)&&k+1<depth)residual+=wait.rebate xl z2 residual<-(cut*Y+branchTax*T)&&!qt.valid)ql xo book.undo xl z2 Learn::qc)Learn::finish(Learn::qc>=depth)z7 attempt; z2 zT&&kbest>orig+T/qM*logt[rng()&65535]){qk=keep xx kbest!=orig){++accepted;turn+=zT;}qv++same; z2 qz>record){++improves xx contains)++q2 records xx pickedBackup)++qN::descended xo qv{++stuck; qk=origin;}z2(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-qD,coolPow)+targetEnd; blockT=zp(blockT*exp(speed*(target-I(accepted)/attempt)),.004*Y,tmax*Y);accepted=attempt z9} z2(ctrl&8)&&qk.qp()<qz-24.*T/qM){qk=qI;lo z9 hi=n;}z2 hi>lo xF(hi-lo)*12>n)qR xl qv jn(lo x1 hi);xy=lo;i<=hi z6 q3;}Learn::sync(xh}Z Fray{ zx Z Flux;F task xb bound xb slack xb jl xc xb ht[CAP*8];ll must xb passes,qT,arcs,trims; Mask by xc;qu Pick{ll qp;U zb;F zC,k;}qw[CAP*2];F cutoff(F t,qd Mask&qH xq d=t-1; for(;;xq b=jl xr[d],unselected z9 xs<8 z6 unselected+=__builtin_popcountll(qH xE&by x3 xE); F qc=t-1-(b-slack x3)+unselected xx qc==slack x3)G b xx qc<0||qc>=d)G 0;d=qc xo qh solve(I qr,F cap,qh qV,ll zS){++passes;zf*qO=GA,*qn=GB; zf&zo=qO x4;zo={};F qG xb l xb o xb p xb freq xM;xu{task xY i;
o xY qV?xJ p:xJ o;p xY qV?xJ o:xJ p;}sort(task x1 task+n x1 xZ x,F y){ F z=o z5*p xf-o xf*p z5;G z?z<0:x<y;});q8{cnt z4 z9 need xY{};qQ xY{};by xY{};} U zY x5 seed0=479811351;ll low=Cbase;op x4 z9 xu{xk task z4;qG z5=i; bound xY qV?n+1-xt l:q7;l xY qV?n+1-q7:xt l; ++freq[bound z4];qQ[l z4]xK i);by[bound z4]xK i q6!(i&31))zo.pre[i/32]=zY; op xY(U(p z5)<<32)+o z5;low+=ll(F(zY))*p z5;zY+=op z4;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token xY seed0;zo.qH xK i);zo.zb^=token z4;}xu{xk task z4;must z4 z9 xz xm j<i z7 j xq y=task xd xx bound z4<=l xd||(qV?anc xQ:zr xQ)) must z4+=o z5*p xf-o xf*p z5;}low+=must z4;qd qg&qZ=qV?xt suc:xt pre; z2 qZ.empty())zo.zw xK i)xB y:qZ){ F j=qG xf xx!need z4 xO j)){need z4 xK j);succ xd[cnt xd x9 i xo freq z4+=freq[i xR;slack xY i-freq z4; xv<8 xS{qQ z4.a xd|=qQ[i xR.a xd;by z4.a xd|=by[i xR.a xd xo z2 low>zS xa z1 t=n;t;--t)z1 d z9 d z3 d)jl xr[d]=slack xr<=d?t:jl[t xL[d]; xv<=n/8 xS z1 k xm k<256 z7 k xq i=j*8+qy(k);table xd xH=table xd[k&(k-1)]+(i<=n?op z4:0 xh F qc=1,sz=8;q1 sz<8*cap)sz*=2;zj x4.dc=low;xA z2 xG F num z9 ll worst=zS;zB(ht,0,sz*qS(F));qg prune=[&](){++trims; zL(qw,qw+cap,qw+num,[](qd Pick&a,qd Pick&b){ G a.qp==b.qp?a.zb<b.zb:a.qp<b.qp;});worst=qw[cap].qp;num=cap;zB(ht,0,sz*qS(F)); xv<num z7 j xq u=qw xd.zb&(sz-1);q1 ht xP)u=(u x2&(sz-1);ht xP=j+1 xo xB g z9 g<qc z7 g){ xC(g&63)&&xG qg&z=qO[g];F b=cutoff(t,z.qH)z7 qT;xs<8 z6{ U zH=z.zw xE&qQ xr xE&by x3 xE;q1 zH xq k=i*64+qj(zH);zH&=zH-1 z7 arcs;
U a=qC(z,k);ll jj=ll(F(op xH))*F(a>>32)-ll(F(a))*F(op xH>>32)-must xH; ll v=zj[g].dc+jj xx v>worst)X;U zb=z.zb^token xH;F u=zb&(sz-1);q1 ht xP){ qg&old=qw[ht xP xR xx old.zb==zb){Mask x=z.qH,y=qO[old.zC].qH;x.del(k);y.del(old.k); xC memcmp(&x,&y,qS x)x0}u=(u x2&(sz-1 xh xC ht xP){ht xP=++num;qw[num xR={v,zb,g,k};} qv z2 v<qw[ht xP xR.qp)qw[ht xP xR={v,zb,g,k}xx num==cap*2)prune(xh}}xC num xa z2 num>cap)prune xl qc=num;xv<num xS{qg u=qw xd;F k=u.k; links xr xd=(u.zC<<9)|k;zj xd.dc=u.qp; qg&y=qn xd;y=qO[u.zC];y.zb=u.zb;y.qH.del(k);y.zw.del(k)xB d z9 d<cnt xH z7 d){ F v=succ xH[d]xx!y.qH.zA(need[v]))y.zw xK v xh z1 d=(k>>5)+1;d<=n/32 z7 d)y.pre[d]-=op xH;} swap(qO,qn xh zq q=qk;xy=n,h z9 i;--i xq z=links z4[h];q.a[qV?n+1-i:i]=task[z&511];h=z>>9;} q.zy xl z2 q.c!=zj x4.dc||q.c>zS xa qh zV xM;xu{ xk q xE xx!x||x>n||zV z5||xt l>i||q7<i xa xV q5 xC zV xf xa zV z5=qq;}qk=q;zu xl xU}qo find(xX z1 cap:{128,1024,4096})z1 r z9 r<2 z7 r){ z2 qx||xg>=qr)G;solve(qr,cap,r,cap==128?qB.c:B xh}}Z Peel{zx Z Flux; qh pilot(qd q0&p,F*qC,F*after,I qr,zq&res){qF F Q=11; F n0=p xp,q x5 l[Q]={},a[Q]xb o[Q]xM,band xM,qX xM,need0 xc[Q]={};U weight[Q],prod xm{ zx Z Cup xB xj<=n0;i++){zE xY nxt xY degree z4 z9 xz=i+1;j<=n0;j++)z2 zr[qB.a[p[i xR]][qB.a[p[j xR]])target z4[degree z4 x9 j;} xy=n0;i;--i)++zl,augment(i)xB xj<=n0;i++)z2 zE z4)nxt[zE z4]=i; z1 xj<=n0;i++)xC zE z4 xF q==Q xa xz=i;j;j=nxt xd xq y=qB.a[p[j xR];
o[q][l[q]xL=o[q][l[q]]+xD o;a[q][l[q]x9 y;}q++xo F jl xM,low xb high xc xB k z9 k<n0;k++){ z2 k)band xH=band[k xR+(p xH!=p[k xR x2 xx k&&band xH!=band[k xR)jl[band xH]=k;qX[band xH]=k; xk qB.a[p xH];low z5 z9 high z5=n0-1;q1 low z5<n0&&!cand[low z5]xO x))low z5++; q1 high z5>=0&&!cand[high z5]xO x))high z5--;}z2 q<2 xa F m=band[n0 xR,D x5 off[Q][Q]; xs<q;i++){weight xY prod xx prod>(~U(0))/(l z4 x2 xa prod*=l z4+1; xv<i;j++)off xI=D,D+=(l z4 x2*(l xd x2; z1 k:p)xV z9 y<l z4;y++)z2 anc[qB.a xH][a z4 xf])need0[qB.a xH]xY y+1;}qd ll INF=1LL<<60; z2 ll(D)*(m x2>1300000||m>12||ll(n0 x2*D>4500000 xa F zG[Q],span z9 xs<q;i++)zG xY span,span+=l z4+1;qa<ll>d((m x2*D),f((m x2*D),qP(m*span*q),mu(qP xp); ll tilt xM;qg pos=xZ b,F i,F s,F j){G((b*span+zG z4+s)*q+j xh; qg step=xZ k,F i,F s,F j,F t xq y=a z4[s];qg&x=V xf; qh fail=need0 xf xd>t||xe{s+t,low xf,jl[band xH]})>z8{s+t+n0-l z4-l xd,high xf,k}); G 4000000000LL*fail+ll(o z4[s]+qC xH+(q-1)*o xd xr)*x.p+ll(after xH)*x.o;}xB b z9 b<m;b++){ F v=qX x3;F gp=after[v]-after[v xL,go=qC[v xL-qC[v];xs<q;i++){ll x z9 z1 z xm z<=l z4;z++){ qg&u=V[a z4[z xR];x+=ll(gp)*u.o-ll(go)*u.p;xv<q;j++)z2 i!=j)qP[pos(b,i,z,j)]=-x xo}F jf=m?20:0; z1 it z9 it<=jf;it++){jk(d x8 d.qr(),INF);jk(f x8 f.qr(),INF);jk(mu x8 mu.qr(),INF); z1 xj<q;i++)xv<i;j++xq w=l xd x1 h=off xI;d[h+D*m+l z4*w+l xd]=f[h]z9 z1 b=m;b>=0;b--)z1 s=l z4;s>=0;s--)z1 t=l xd;t>=0;t--xq r=h+D*b+s*w+t,k=qX x3;ll&v=d[r];
z2 b<m)v=d[r+D]+qP[pos(b,i,s,j)]+qP[pos(b,j,t,i)]xx s<l z4)v xN v,d[r+w]+step(k,i,s,j,t)); z2 t<l xd)v xN v,d[r xL+step(k,j,t,i,s)xh z2 it<jf)z1 b z9 b<m;b++)z1 s z9 s<=l z4;s++)z1 t z9 t<=l xd;t++){ F r=h+D*b+s*w+t,k=qX x3,u=pos(b,i,s,j),v=pos(b,j,t,i q6 s<l z4)f[r+w]xN f[r+w],f[r]+step(k,i,s,j,t)); z2 t<l xd)f[r xL xN f[r xL,f[r]+step(k,j,t,i,s));ll z=f[r]+qP xP+qP[v];f[r+D]xN f[r+D],z);z+=d[r+D]-d[h]; mu xP xN mu xP,z);mu[v]xN mu[v],z xh z2 xG}z1 b=m-1;b>=0;b--xq lim=qX x3+1; qa<ll>u(span),pref((q x2*(lim x2,INF),suf(pref);xs<q;i++)z1 s z9 s<=l z4;s++){ xv<q;j++)z2 j!=i)u[zG z4+s]-=qP[pos(b,i,s,j)];}F W=lim+1;pref x4=suf[q*W]z9 z1 k z9 k<q;k++)xV z9 y<=lim;y++xq a=k*W+y,z=(q-k)*W+y xx pref[a]!=INF)z1 s z9 s<=z8 l xH,lim-y);s++) pref[a+W+s]xN pref[a+W+s],pref[a]+u[zG xH+s]q6 suf[z]!=INF)z1 s z9 s<=z8 l[q-1-k],lim-y);s++) suf[z-W+s]xN suf[z-W+s],suf[z]+u[zG[q-1-k]+s]xh tilt x3=tilt[b xL+pref[q*W+lim]xx it==jf)X; xs<q;i++)z1 s z9 s<=l z4;s++){ll h=INF; z1 v z9 v+s<=lim;v++)z2 pref[i*W+v]!=INF&&suf[(i x2*W+lim-s-v]!=INF) h xN h,pref[i*W+v]+suf[(i x2*W+lim-s-v]q6 h==INF)X;ll avg=h+u[zG z4+s]-pref[q*W+lim]; xv<q;j++)z2 i!=j)avg+=mu[pos(b,i,s,j)];xv<q;j++)z2 i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu xH)/(m x2;qP xH+=z xx abs(qP xH)>(1LL<<45)xa}}}} qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>cal((n0 x2*D)xB xj<q;i++)xv<i;j++){ F w=l xd x1 h=off xI xB k=n0-1;k>=0;k--xq b=band xH,hole=qX x3==k&&b<m; z1 s=l z4;s>=0;s--)z1 t=l xd;t>=0;t--xq r=h+D*k+s*w+t;qg get=xZ x,F y){
G cal[D*(k x2+h+x*w+y]+(hole?qP[pos(b,i,x,j)]+qP[pos(b,j,y,i)]:0LL xh;ll z=get(s,t); z2 k==s+t+n0-l z4-l xd)z+=4000000000000LL; z2 s<l z4&&cand xH xO a z4[s])&&need0[a z4[s]]xd<=t)z xN z,get(s x1 t)+step(k,i,s,j,t)); z2 t<l xd&&cand xH xO a xd xr)&&need0[a xd xr]z4<=s)z xN z,get(s,t x2+step(k,j,t,i,s));cal[r]=z xo z2 xG}qu Item{ll zI;U key;F zi,zC;};qa<Item>row={{0,0,0,-1}}; F ht xN n0+2,19);q0 index(1<<ht);qa<pair<ll,F>>zh={{0,0}};F num z9 q1!zh.empty()){ pop_heap(zh x8 zh.qr());qg[f,g]=zh.back xl zh.pop_back xl z2 row[g].zi<0)X; row[g].zi=~row[g].zi xx!(++num&255)&&xG Item qk=row[g];F x[Q],k x5 mass z9 xs<q;i++)x xY qk.key/weight z4%(l z4 x2,k+=x z4,mass+=o z4[x z4]xx k==n0){res=qB; q1 k)res.a[p[--k]]=~row[g].zi,g=row[g].zC;xU}xs<q;i++)z2 x z4<l z4){ F y=a z4[x z4]xx!cand xH xO y))X;qh ok=qq;xv<q;j++)z2 x xd<need0 xf xd)ok=J; xC ok)X;U key=qk.key+weight z4;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); q1 index[h]&&row[index[h]].key!=key)h=(h x2&((1<<ht)-1); ll fee=qk.zI+ll(mass+qC xH)*xD p+ll(after xH)*xD o xx!index[h]xF row xp>=200000){G J;} index[h]=row.qs xl row.qe({1LL<<60,key,0,0}xh F id=index[h];qg&u=row[id]xx u.zi<0||u.zI<=fee)X; u={fee,key,y,g};F z0=k+1==n0?m:band[k xL,h0=D*(k x2;ll key0=fee*(q-1)+tilt[z0]z7 x z4; z1 z xm z<q;z++)xv<z;j++)key0+=cal[h0+off[z]xd+x[z]*(l xd x2+x xd];--x z4; z2 zh xp>=450000 xa zh.emplace_back(-key0,id);push_heap(zh x8 zh.qr()xh}G J;} ll qT,arcs;F parts,done;qh leaf(qd q0&p,I qr xq m=p.qs xl z2 m<=1)xU
F qG xb qC xb after xb lo xb hi xc;Mask all;xu qG[qB xE]=i; xy:p)all xK qB xE);U zb x5 zO=37499816439ULL;xv<m xS{ xk qB.a[p xd],l=xt l,r=q7;need z5={}; xV q5 z2 all xO y))need z5 xK y);qv l x6 l,qG xf x2; xV:xt suc)xC all xO y))r xN r,qG xf-1); lo z5=l;hi z5=r xB t z9 t<m z7 t)z2 l<=p xr&&p xr<=r)cand xr xK x); zO^=zO<<13;zO^=zO>>7;zO^=zO<<17;token z5=zO;zb^=zO;}F o x5 w z9 xu xC all xO qB xE))w+=V[qB xE].p;xy=1,t z9 i z3 i){xk qB xE; z2 all xO x)){qC xr=o;after[t x9 w;}qv o+=xt o,w-=xt p;}zq q xx pilot(p,qC,after,qr,q))goto publish;{ Mask dom xM xB z:p xq y=qB.a[z]xB h:p){xk qB.a[h]; z2 y==x||hi z5>hi xf||anc xQ||anc xf z5)X;qh ok=qq; z1 a:xD suc)z2 all xO a)&&!zr z5[a]&&lo[a]<=hi z5){ok=J;ql;}xC ok)X; F a=xD o-xt o,b=xt p-xD p;ll d=ll(xD o)*xt p-ll(xt o)*xD p xx a<0||b<0 xF d<=0||m>96)X; z1 t xm t<=n&&d>=0 z7 t)z2 t!=x&&t!=y xq bottom=all xO t)?lo xr:qG xr,top=all xO t)?hi xr:qG xr; z2 top>xe lo z5,lo xf)&&bottom<hi z5) d+=z8 0LL,ll(a)*V xr.p+ll(b)*V xr.o xh}z2 d>0||(d==0&&x<y))dom xf xK x xh z2 xG} qu State{Mask qH;U h;F jb;ll val;};qa<State>a,b;qa<zm>zF; static F tab[1<<17];F qE xc;a.assign(1,State{all,zb,0,0});zF.clear xl z1 t z9 t<m z7 t){ qE xr=zF.qs xl z2 qE xr>12000000 xa zB(tab,0,qS tab);b.clear xl xv<(F)a xp xS{xC(++qT&63)&&xG qg&u=a xd;Mask zw; z1 z z9 z<8 z7 z){U f=u.qH.a[z]&cand xr.a[z];q1 f xq y=z*64+qj(f);f&=f-1; xC u.qH.zA(need xf))zw xK y xh}z1 z z9 z<8 z7 z){U f=zw.a[z];q1 f){ F y=z*64+qj(f);f&=f-1 xx zw.zA(dom xf))X z7 arcs;
ll qp=u.val+ll(u.jb+qC xr)*xD p+ll(after xr)*xD o;Mask qH=u.qH;qH.del(y);U h=u.h^token xf; F id=h&131071;q1 tab[id]){qg&v=b[tab[id]xR xx h==v.h&&!memcmp(&v.qH,&qH,qS qH)x0 id=(id x2&131071;}xC tab[id]xF b xp==65536 xa b.qe({qH,h,u.jb+xD o,1LL<<61}); tab[id]=b.qs xl zF.qe(0 xh F k=tab[id]-1 xx qp<b xH.val)b xH.val=qp,zF[qE xr+k]=(j<<9)|y xo} z2 b.empty()xa a.swap(b xh q=qB; xy=m-1,k z9 i>=0;--i){zm h=zF[qE z4+k];q.a[p z4]=h&511;k=h>>9 xo publish: q.zy xl F zV xM;xu{xk q xE xx x<1||x>n||zV z5||xt l>i||q7<i xa xV q5 xC zV xf xa zV z5 xm}z2 q.c<qB.c){qk=q;zu(xh xU} qo run(xX qa<qa<F>>zU(1);xu zU x4.qe(i); q1!zU.empty()&&xg<qr){qg p=zt(zU.back());zU.pop_back xl F m=p xp,a x5 b x5 qI z9 xs<m z6{F lo=n,hi z9 xz=i;j<m xS{qg&v=V[qB.a[p xd]];lo xN lo,v.l);hi x6 hi,v.r); z2 i&&lo<=p[i xR)ql xx j+1<m&&hi>=p[j xL)X;F d xN j+1-i,m-j-1+i q6 d>qI)qI=d,a=i,b=j+1 xo z2 qI){ zU.emplace_back(p.qL()+a,p.qL()+b);p.erase(p.qL()+a,p.qL()+b);zU.qe(zt(p)xh qv{ ++parts;xv<m xS cand xd={};done+=leaf(p,qr xh}}}Z Trim{F dropped z9 qh jj(F x,F y){ G q7<xD l||(zr z5&anc xf).any(xh qo run(){xw){ dropped+=erase_if(xt suc,xZ y){G jj(x,y xh);erase_if(xt pre,xZ y){G jj(y,x xh xh}} Z SP{ qu Block{F O,P;q0 v;}; F para,seri,recursed; qh qC(qd Block&a,qd Block&b){G ll(a.P)*b.O>ll(b.P)*a.O;} qa<qa<F>>components(zZ<N>qH,qh compar){ qa<qa<F>>z; q1 qH.any()){ size_t x=qH._Find_first xl qH.qR(x);z.emplace_back(1,x);qg&v=z.back xl for(size_t i z9 i<v xp z6{
F u=v z4;qg zH=anc xP|zr xP;zH=(compar?zH:~zH)&qH;qH^=zH; for(size_t y=zH._Find_first xl y<N;y=zH._Find_next(y))v.qe(y); } } G z; } qh solve(qd q0&jobs,qa<Block>&out,xX z2 xG ++recursed xx jobs xp==1){xk jobs x4;out.qe({xt o,xt p,{x}});xU} zZ<N>zH xB x:jobs)zH xK x); qg z=components(zH,qq);qh parallel=z xp>1; xC parallel){ z=components(zH,J q6 z xp==1 xa sort(z x8 z.qr(),[](qd q0&a,qd q0&b){G zr[a.front()][b.front()];})z7 seri; }qv++para; for(qd qg&v:z){ qa<Block>p xx!solve(v,p,qr)xa for(qg&j:p){ out.qe(zt(j)); q1!parallel&&out xp>=2&&qC(out.back(),out[out xp-2])){ Block b=zt(out.back());out.pop_back xl qg&a=out.back xl a.O+=b.O;a.P+=b.P;a.v.insert(a.v.qr(),b.v x8 b.v.qr()); } } } z2 parallel)stable_sort(out x8 out.qr(),qC); xU } qh make(zq&q,xX xw)z2 xt l>1+(F)anc z5.qc()||q7<n-(F)zr z5.qc()xa q0 z(n);iota(z x8 z.qr(),1);qa<Block>blocks; xC solve(z,blocks,qr)xa F p x5 at xM;for(qd qg&b:blocks)z1 x:b.v){at z5=++p;q.a[p]=x;} z2 p!=n xa xw xF at z5<xt l||at z5>q7 xa xV:xt suc)z2 at z5>=at xf xa} q.zy xl xU } qo seed(xF n<20)G;zq z xx make(z,xg+.014)&&z.c<=B){qk=z;zu(xh} }

F main(){zP xl qB.c=1LL<<62;construct(0. q6 n>1){xs<65536 z6 logt xY log((i+.5)/65536.); xs<8&&(!qx||i<2)z6 construct(uni()*.25 q6!qx)SP::seed xl xC qx){Density::compute xl construct(0.,qq); xC qx){qk=qB;tiled(LIMIT*.8 xh xC qx)Frame::zc(LIMIT*.81 q6!qx)Peel::run(LIMIT*.26); xC qx)Fray::find(LIMIT*.68 xh qk=qB;qR xl xC qx)anneal(xg,LIMIT,qq); z2 qx&&xg+.002<LIMIT){Trim::run xl qk=qI;qR xl lists(Q+n*85000.);I fr=.09; initSpan xl I now=xg;anneal(now,now+(LIMIT-now)*fr,J);chained(LIMIT xh}qg&res=qx?qI:qB;

xu printf("%d%c",res xE," \n"[i==n]xh
