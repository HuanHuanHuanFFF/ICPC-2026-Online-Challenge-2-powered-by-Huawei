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
#define Za [i]
#define Zb V[x].
#define Zc [x]
#define Zd [N]
#define Ze [j]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi [0]
#define Zj ;zb
#define Zk ;za
#define Zl [b]
#define Zm [u]
#define Zn zo zb
#define Zo [h]
#define Zp .qD(),
#define Zq a.a
#define Zr =read zo
#define Zs .empty()
#define Zt [z]
#define Zu .suc
#define Zv zi za
#define Zw st.bY->
#define Zx .emplace_back
#define Zy za t zi t
#define Zz i-1
#define ZA .qg()
#define ZB zB<=n/8 zH za k zn k<256 zg k zs i=j*8+zr k
#define ZC +1;
#define ZD zA=0 zc
#define ZE [1]
#define ZF =qp;
#define ZG =qa;
#define ZH zj 1,
#define ZI zC!
#define ZJ -1;
#define ZK fill(bX+l,bX+p zZ dm)
#define ZL ;zA=
#define ZM ;ll
#define ZN zz q;i++
#define ZO <-zU S/2
#define ZP .qq()
#define ZQ za s zi s
#define ZR template<
#define ZS bitset<N>
#define ZT M x,M y
#define ZU .clear zo
#define ZV zg k
#define ZW .aO
#define ZX zm qt
#define ZY zX po
#define ZZ z zi z<2 zg z
#define Z0 st.
#define Z1 1LL<<
#define Z2 qd<ll>
#define Z3 qb zT&
#define Z4 qb qi&
#define Z5 out.
#define Z6 =[&]
#define Z7 .qg zo
#define Z8 i+1
#define Z9 ;qf
#define Ya {},
#define Yb zm zb
#define Yc qi&
#define Yd d0()&
#define Ye beta*zk-250000,zh
#define Yf D>0?
#define Yg ;qm
#define Yh ;nth_element
#define Yi ;--
#define Yj make_unique<array<array<i0,2>,N
#define Yk j-1
#define Yl ze M
#define Ym u.b=u.
#define Yn qo.
#define Yo long long
#define Yp k-1
#define Yq an.a
#define Yr ab::
#define Ys aG zK aG,
#define Yt [a]
#define Yu [2]
#define Yv ;zB<
#define Yw ;qi
#define Yx ;qM zo
#define Yy ,i,s,j
#define Yz ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define YA zv zb
#define YB zN a,
#define YC qt zb
#define YD ,b,
#define YE (M i)
#define YF a9<qa>(ae,ae+t,ae+u);qt za u
#define YG [d]
#define YH =i;
#define YI ;random^=random
#define YJ ;qj
#define YK *aa
#define YL {};
#define YM z3 zd j
#define YN <=qq zg
#define YO ,0,
#define YP +1.e-13
#define YQ zi z1
#define YR zi ll
#define YS p[a+1]
#define YT n+1-
#define YU bL>0?
#define YV all.ce
#define YW M k
#define YX M j
#define YY 1<<
#define YZ *p=zq
#define Y0 *64+qr
#define Y1 &&zl
#define Y2 +=100.*(exp(ad)-exp(cp))/
#define Y3 zi M
#define Y4 qe M
#define Y5 bT::
#define Y6 >=qq
#define Y7 ;j++
#define Y8 .ao
#define Y9 zs j=
#define Xa za y zi y
#define Xb qo=aj
#define Xc qe ql
#define Xd q.qG=v-bB
#define Xe q.a
#define Xf f.qW.
#define Xg ex*jitter
#define Xh (1)<<
#define Xi Zd,
#define Xj Zd Zd
#define Xk Za Ze
#define Xl V Zf.
#define Xm V Za.
#define Xn Zc Zf
#define Xo [Zz]
#define Xp Zb r
#define Xq [zq Za]
#define Xr Za=
#define Xs zS Zc ZW
#define Xt a Za
#define Xu Zb l
#define Xv l Za
#define Xw Za.
#define Xx (pp Zl-pp Yt)-ZY Zl-po
#define Xy Zd zR
#define Xz V Ze.
#define XA Zd;
#define XB Zd Ya
#define XC bJ Za ZV Y9 target Za Zg zC a2 Ze==az
#define XD Za;
#define XE [Z8]
#define XF [Yk]
#define XG Za zC
#define XH Zb p
#define XI zS Zc Zu
#define XJ zb ix Ze>
#define XK l Ze
#define XL k,h YD
#define XM [p Yt]
#define XN Zb o
#define XO ZI aG zW M qq zK
#define XP Yi i
#define XQ M a,M b,M
#define XR ;table Ze Zg=table Ze[k&(Yp)]+
#define XS pp YG-pp Zl
#define XT Z0 ew
#define XU -=zU hy[aF]YK zC aw&&h>qE-bv
#define XV c.t Zt.
#define XW index Zo
#define XX delta Zc
#define XY dc=ZY YG-po Zl
#define XZ b2(b Yy)
#define X0 a Ze
#define X1 [p Ze]
#define X2 [p Za]
#define X3 Za Zm
#define X4 T Zi.
#define X5 ,l,r,bk,b7,k,f
#define X6 zT z(n);iota(z Zp z ZP,1)
#define X7 Zc=
#define X8 ht Zm
#define X9 Zd=Ya
#define Wa Za zR
#define Wb &&ix Ze<=
#line 16 "BondJunction-pass1.cpp"
#define J return
#define M int
#define X double
#define Y continue
#define qa false
#define qb const
#define qc namespace
#define qd vector
#define qe inline
#define qf bool
#define qg value
#define qh count
#define qi auto
#define qj struct
#define qk push_back
#define ql void
#define qm while
#define qn static
#define qo cur
#define qp true
#define qq end
#define qr __builtin_ctzll
#define qs break
#define qt else
#define qu next
#define qv size
#define qw constexpr
#define qx include
#define qy start
#define qz last
#define qA before
#define qB first
#define qC right
#define qD begin
#define qE second
#define qF unsigned
#define qG rank
#define qH sizeof
#define qI using
#define qJ left
#define qK assess
#define qL release
#define qM reset
#define qN prev
#define qO weak
#define qP hash
#define qQ base
#define qR memcpy
#define qS uint32_t
#define qT mask
#define qU trace
#define qV memset
#define qW move
#define qX retain
#define qY clamp
#define za for(M
#define zb if(
#define zc ;i<=n;++i)
#define zd <=n;++
#define ze )J qa;
#define zf ;++i)
#define zg ;++
#define zh min(
#define zi =0;
#define zj =max(
#define zk max(
#define zl cpu()
#define zm );}
#define zn =1;
#define zo ();
#define zp M x=
#define zq qo.a
#define zr __builtin_ctz(
#define zs ){M
#define zt ;}}
#define zu =0,
#define zv ));
#define zw J qp;
#define zx .qv()
#define zy X qq){
#define zz za i zi i<
#define zA za i
#define zB za j zi j
#define zC ;zb
#define zD za j
#define zE za x zn x zd x
#define zF =1 zc
#define zG zb!
#define zH zg j)
#define zI ){zb
#define zJ za t zn t zd t
#define zK =zh
#define zL zl>=qq ze
#define zM za k zi k
#define zN qb ag&
#define zO __builtin_popcount(
#define zP .000002*
#define zQ .set(
#define zR ={};
#define zS za y:V
#define zT qd<M>
#define zU ac::
#define zV +1)
#define zW )qs;
#define zX ll(
#define zY k,M h,M b,M e
#define zZ +1,
#define z1 zA zF
#define z2 zA zn i
#define z3 zD zn j
#line 16 "BondJunction-short.cpp"
qI qc std;qI ll=Yo;qw M N=508;X bO=4.52;qe X zl{J clock()*(1./CLOCKS_PER_SEC zm qc hT{char eX[YY 16];zp 0,y zi Y4 qu(zI x>=y){x zi y=(M)fread(eX,1,qH eX,stdin)ZI y)J 0;}J eX[x++];}ll read(qf f=qa zs c=qu zo qm(c<=32&&c)c=qu zo ll a zi qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qu(Yb f zs k=1000;a*=k zC c=='.'){c=qu zo qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qu(zm}}J a zt uint64_t br=14536031621304249141ULL;qe qS d0(){br^=br<<7;br^=br>>9;J(qS)br;}Y4 aZ(M n){J M((uint64_t(d0())*n)>>32 zm qe X fN(){J(d0()+.5)*0x1p-32;}qj aW{M g,e;};qe aW operator+(aW a,aW b){J{a.g+b.g,a.e+b.e};}qe aW operator-(aW a,aW b){J{a.g-b.g,a.e-b.e};}qj eH{M l,r,o,p;zT aO,suc;};M n,m ZM B,cY;X bU;eH V XA M Q;aW E Xj;M cy Xi nt;ZS cX Xi aQ XA M dl Zd YJ ag{M a Xy ll c Y3 g zu e zi ql qK(){c=cY;g=Q;e YR o YQ{zp Xt;c+=o*XH;o+=XN;aW s=E[a Xo]Zc;g+=s.g;e+=s.e zt X qg()qb{J(g==0&&n>1?-60.:log((X)zk g,1)))-c*bU-zP e zt qo,aj,an;X ad=-1e60 Z9 ai ZG ql read(){qI hT::read;n Zr ll L Zr B Zr bU=1./B;z1{Q+=read(1);eH&h=V XD h.o Zr h.p Zr cY+=L*h.p+read()*h.o;}z1 YM)E Xk.g=read(1);z1 YM)E Xk.e=read(1);m Zr z2<=m zf{M u=read(),v Zr V Zm Zu.qk(v);V[v]ZW.qk(u zm M cnt XA z1{Xm l Zr Xm r Zr zG(cnt Xr(M)V Za ZW zx))cy[nt++]YH}zz n zf{zp cy XD Xu zj Xu,1+(M)cX Zc.qh(zv XI){Xl l zj Xl l,Xu zV;cX Zf|=cX Zc;cX Zf X7 qp ZI--cnt Zf)cy[nt++]=y zt
zA=n ZJ i>=0 XP){zp cy XD Xp zK Xp,n-(M)aQ Zc.qh(zv Xs){Xl r zK Xl r,Xp-1);aQ Zf|=aQ Zc;aQ Zf Zc ZF}++dl[Xp]zt ql qX(){zb Yn c<an.c)an=qo zC Yn c<=B){X v=Yn qg Zn v>ad){ai ZF aj=qo;ad=v zt}qc dL{qj jL{M u,dZ ZM fh;}YJ Cut{qd<jL>eM[N+2];M fm[N+2],b2[N+2],q[N+2];qn qw M S zu T=N;ql eL(ZT,ll aG){eM Zc.qk({y,M(eM Zf zx),aG});eM Zf.qk({x,M(eM Zc zx)-1,0}zm qf bfs(){qV(fm YO qH fm);fm Zi zn q Zi Y3 h zu t zn qm(h<t){zp q[h++];for(Yc a:eM Zc)zb a.fh>0&&!fm[a.u])fm[a.u]=fm Zc zZ q[t++]=a.u;}J fm[T];}ll push(M x,ll aG){zb x==T)J aG Zk&k=b2 Zc;k<(M)eM Zc zx ZV){jL&a=eM Zc Zg zC a.fh>0&&fm[a.u]==fm Zc zV{ll z=push(a.u,zh aG,a.fh YA z>0){a.fh-=z;eM[a.u][a.dZ].fh+=z;J z zt}fm Zc zi J 0;}ql eC(){qm(bfs()){qV(b2 YO qH b2)Yg(push(S,Z1 60)>0){}}}};Cut gH;M c7 Xi cW;X pr XA ql fH(Z3 s){ll O zu P=0 zg cW Zk x:s)O+=XN,P+=XH,c7 X7 cW,gH.eM Zc.clear Zn s zx>1){gH.eM Zi ZU gH.eM Zd ZU za x:s){ll z=XH*O-XN*P Zj z>0)gH.eL(0,x,z);YC z<0)gH.eL(x,N,-z);Xs)zb c7 Zf==cW)gH.eL(x,y,Z1 58 zm gH.eC zo zT a,b Zk x:s)(gH.fm Zc?a:b).qk(x);zG a Zs&&!b Zs){fH(a);fH(b);J zt X f=5.*P/(O+5.*P)Zk x:s)pr X7 f;}ql fZ(){zT all(n);iota(all Zp all ZP,1);fH(all zm}qf jz(M l,M r,zy YW=r-l+1 zC k<2||k>20 Yl id X9 pr[21]=Ya ok[21]zR M a[21];zz k zf{zp zq[l+i];a Xr x;id X7 YY i;}zz k zf{zp Xt;Xs)pr Za|=id Zf Yv k zH zb l+j>=Xu&&l+j<=Xp)ok Ze|=YY i;}
qb M L=YY k;qw ll gG=Z1 61;qn ll f[YY 20];qn M gf[YY 20];qn qF char f6[YY 20];fill(f zZ f+L,gG);f Zi zi gf Zi Zv s zi s<L-1 zg s)zb f[s]!=gG zI(s&8191)==0 Y1>qq Yl v=ok[zO s)]&~s Yg(v Y9 zr v);v&=v-1 zC pr Ze&~s)Y;M t=s|(YY j);eH&h=V[X0]ZM g=f[s]+zX gf[s])*h.p zC g<f Zh){f Zh=g;gf Zh=gf[s]+h.o;f6 Zh=j zt}zb f[L-1]==gG Yl z=L ZJ zA=r;i>=l XP Y9 f6 Zt;z^=YY j;zq Xr X0;}zw}ql gP(X qq zs hr zu l zn z2<=n Y1<qq zf{hr zj hr,V Xq.r)Zj hr==i){jz(l,i,qq);l=Z8 zt Yn qK zo qX(zm qc be{qI Bits=ZS;qI U=uint64_t YJ Lot{U free[8]Ya aL Y3 qu Xi qN Xi high zu a4 zu qG zi ql open(){qu Zi zn zJ){qu Zh=t ZC qN Zh=t ZJ M q=t>>6;free[q]|=U Xh(t&63);aL|=U Xh q;}qN[n+1]=n;}ql put(M x){M q=x>>6;U aB=free[q]&(~U(0)<<(x&63 zv zG aB){U qT=aL&(~U(0)<<(q+1 zv zG qT){high=n ZC J;}q=qr(qT);aB=free[q];}YX=q Y0(aB);free[q]^=aB&-aB ZI free[q])aL^=U Xh q;high zj high,j)zC j<=a4){--qG zC j==a4)a4=qN Ze;}qu[qN Ze]=qu Ze;qN[qu Ze]=qN Ze;}M qy(M d zI d<=0)J 1 Yg(qG<d)++qG,a4=qu[a4]Yg(qG>d)--qG,a4=qN[a4];J a4+1 zt;Bits bD(qb M*ep,YW zI k<1||k>n)J YL M l=1,r=YT k;Bits iv,aO,cu;zz k zf{zp ep XG iv Zc||aO Zc)J YL l zj l,Xu-i);r zK r,Xp-i)zC l>r)J YL iv zQ x);aO|=cX Zc;cu|=aQ Zc;}aO&=~iv;cu&=~iv zC(aO&cu).any())J YL M bl XB link Zd YL z1 zG iv Za zI aO Za)l zj l,Xm l zV zC cu Za)r zK r,Xm r-k);M d=aO Za?1:Xm r;link Xr bl YG;bl YG YH}zb l>r)J YL Lot p;p.open zo M m zu delta Zd{}Zk b zn b zd b){
zD=bl Zl;j;j=link Ze){p.put(cu Ze?n+1:Xz l)zg m;}M h=b-k+1 ZI m||p.high<h)Y;
#line 77 "BondJunction-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zi t<=r zg t){v+=delta Zh ZI v&&t>=l)ans zQ t zm J ans zt qc hQ{qw M K=20;qI U=qF;M qJ Xi qC Xi cT Zd Xi bz Zd[K],bn Zd[K],aD Xi c3 Zd ZM ax,eT,cK;M width Z9 gt(zy z1{zG(i&31)Y1>qq ze qi bD=be::bD(&i,1)zC bD.none()Yl a=1,b=n Yg(!bD Yt)++a Yg(!bD Zl)--b;qJ Xr a;qC Xr b;}fill(dl,dl+n zZ 0);z1{Xm l=qJ XD Xm r=qC Za zg dl[qC Za];}zw}ll ea[K]Yu[1024];qe ll at(M s,M c,YX){J cT[bz[s][c]][bz[s]Ze];}qf bg(zy width Y3 id X9 qQ X9 used zi fill(aD,aD+n zZ 0);fill(c3,c3+n zZ 0);zJ){zE)zb Xu==t zs h=zr~U(used YA h==K){width=K ZC J qa;}width zj width,h zV;id X7 h;used|=YY h;zD=t;j<=Xp zH bz Ze Zo=x;c3[Xp]|=YY h;}aD Zh=used;used^=c3 Zh;}zb zl>qq||!width ze ll lower=cY;z1 z3<i zH{M u=Xm o*Xz p,v=Xz o*Xm p;M aj=(aQ Xk||Xm r<=Xz l)?u:(aQ Ze Za||Xz r<=Xm l)?v:zh u,v);lower+=aj;cT Xk zj 0,u-aj);cT Ze Za zj 0,v-aj Yb lower>B ze qb M qv=YY width,aB=width/2,lo=YY aB,hi=qv>>aB;M cC[K+1]=Ya bh zu f3 zi zT key(qv)Yv qv zH key Ze=cC[zO j)]++;zJ){f3+=zO c3 Zh);qQ Zh=bh;bh+=cC[t-f3];}zb zl>qq ze qw ll gG=Z1 61;qd<qF char>dS(bh);Z2 ak[]={Z2(qv,gG),Z2(qv,gG)};zT aL Yu;ak Zi Zi=lower;aL Zi.qk(0);zJ zI zl>qq Yl a=(t-1)&1,b=1-a;aL Zl ZU ll constant[K]Zk h zi h<width zg h)zb aD Zh>>h&1){zp bz Zh Zo,q zi Xs)zb Xl r>=t)q|=YY id Zf;bn Zh Zo=q ZM z zi YM)zb Xz r>=t)z+=cT Zc Ze;constant Zo=z;z3<lo zH ea Zo Zi Ze=ea Zo Zi[j&(Yk)]+at(t,h,zr j zv
z3<hi zH ea Zo ZE Ze=ea Zo ZE[j&(Yk)]+at(t,h,aB+zr j)zm za s:aL Yt){zG(++ax&8191)Y1>qq ze ll qg=ak Yt[s];ak Yt[s]=gG;M ah=aD Zh&~s,cR=ah&c3 Zh zC cR zI cR&(cR-1))Y;ah=cR;}qm(ah){M h=zr ah);ah&=ah-1 zC bn Zh Zo&~s)Y;M qu=(s|(YY h))&~c3 Zh zg eT ZM v=qg+constant Zo-ea Zo Zi[s&(lo-1)]-ea Zo ZE[s>>aB]zC v>B){++cK;Y;}zb v>=ak Zl[qu])Y Zj ak Zl[qu]==gG)aL Zl.qk(qu);ak Zl[qu]=v;dS[qQ Zh+key[qu]]=h zt zb aL Zl Zs ze}ag q=qo;M s zi zA=n;i XP zs h=dS[qQ Za+key[s]];Xe Xr bz Za Zo;s=(s|c3 Za)^(YY h zm q.qK Zn s||q.c!=ak[n&1]Zi||q.c>B Yl qG Xy z1{zp Xe Za ZI x||x>n||qG Zc||Xu>i||Xp<i ze Xs)zG qG Zf ze qG Zc YH}qo=q;qX zo zw}ql aH(zy zG gt(qq))J;qo=an;gP(qq)ZI ai)bg(qq zm}X a7 XA ql construct(X bx,qf iso=qa zs cnt Xi rem Xy X iY Zd ZM O Xi P Zd ZL n ZJ i>=0 XP){zp cy XD O X7 XN;P X7 XH;cnt X7 Zb aO.qv zo Yc s=Zb suc Zj s zx>1)sort(s Zp s ZP,[&](M i,YX){J O Za*P Ze<O Ze*P XD})Zk y:s)zb V Zf ZW zx==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a7 X7 iY X7 5.*P Zc/(O Zc+5.*P Zc)+bx*(fN()-.5)zC iso)iY X7 dL::pr Zc+bx*(fN()-.5);rem X7 dl Zc;}zJ zs ay=t,q zi qm(ay<n&&(q+=rem[ay])<ay-t zV++ay;X key=-1.e80;M x zi YM)zG cnt Ze&&Xz l<=t&&Xz r<=ay&&iY Ze>key){x=j;key=iY Ze;}
#line 118 "BondJunction-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
M ix Xi po Xi pp Xi bw Xi a8 XA M sl Xi sr XA aW cO XA M gQ XA Y4 le(M x){M v=bw Zc zC v)J v;v=Xu;Xs)v zj v,ix Zf zV;J bw X7 v;}Y4 ri(M x){M v=a8 Zc zC v)J v;v=Xp;XI)v zK v,ix Zf-1);J a8 X7 v;}Xc bC(M l,M r,qf qM=qa zs*a=zq ZL l;i<=r zf{zp Xt;eH&h=V Zc;ix Zc YH po Xr po Xo+h.o;pp Xr pp Xo+h.p;sl Xr i-h.l;sr Xr h.r-i;cO Xo=E[a Xo]Zc;zG qM){za u:h ZW)a8 Zm Zv u:h Zu)bw Zm zi}}cO[r]=E[a[r]][a[r+1]];}ql qM(){qV(bw YO qH bw);qV(a8 YO qH a8);bC(1,n,qp zm qe qf shift(M b,M c,M d){zG d)zw M*z=d>0?sr:sl;M h=abs(d);zD=b ZC j<=c zH zb z Ze<h ze zw}qe qf jW(XQ d){zb b==a zV J ri(zq Zl)>=d ZL b;i>a XP zI sr Za<d-b ze zD:V Xq Zu)XJ b Wb d ze}zw}qe qf dZ(M a,M c,M d){zb c+1==d)J le(zq YG)<=a ZC zA=c ZC i<=d zf{zb sl Za<c-a ze zD:V Xq ZW)XJ a Wb c ze}zw}qj cH{M a YD c,d ZM dc;aW dx;qe qf ok()qb{zb b==c zI b-a<=d-c)J jW(a YD d)&&shift(c,d,a-b);J dZ(a,c,d)&&shift(a YD d-c zm J jW(a YD d)&&dZ(a,c,d)&&shift(b,c,d-c-(b-a)zm Xc hb(zs YZ zC b==c){dx=E XM[p[b+1]]+E[p Zl][p[d+1]]+E[p YG][YS]-cO Yt-cO Zl-cO YG;XY)*Xx Yt)*(XS ZX{dx=E XM[p[c+1]]+E[p YG][p[b+1]]+E[p[c]][YS]+E[p Zl][p[d+1]]-cO Yt-cO Zl-cO[c]-cO YG;XY)*Xx Yt)*(XS)+ZY YG-po[c])*(pp[c]-pp Zl)-ZY[c]-po Zl)*(pp YG-pp[c]zm}Xc apply(zs YZ;zp b-a,y=c-b,z=d-c;
zG y zI x<=z){qR(gQ,p+a zZ x*4);memmove(p+a zZ p+b zZ z*4);qR(p+a+z zZ gQ,x*4 ZX{qR(gQ,p+b zZ z*4);memmove(p+a+z zZ p+a zZ x*4);qR(p+a zZ gQ,z*4 zm}YC x==z){z2<=x zf swap(p[a+i],p[c+i]ZX{qR(gQ,p+a zZ x*4);qR(gQ+x,p+c zZ z*4);memmove(p+a+z zZ p+b zZ y*4);qR(p+a zZ gQ+x,z*4);qR(p+c+z-x zZ gQ,x*4 zm Yn g+=dx.g;Yn e+=dx.e;Yn c+=dc zC y&&x==z){M u=po Zl,v=pp Zl;bC(a zZ b);u=po Zl-u;v=pp Zl-v Zk k=b ZC k<=c ZV){po Zg+=u;pp Zg+=v;}bC(c zZ d);}qt bC(a zZ d zm};X aa zn M gu Xi hG Xj;ql il(X ar){X s zu s2 Y3 qh YQ{qi h Z6(YX){J E Xk.g-ar*zP E Xk.e;};M t zi YM)zb i!=j&&!cX Xk&&Xm l+1<=Xz r&&Xz l<=Xm r zV{zb aQ Xk&&(aQ Za&cX Ze).any())Y;hG Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qh;}sort(hG Za,hG Za+t,[&](ZT){J h(x)>h(y zm);gu Xr t;}zb qh)aa zj 50.,sqrt(zk 0.,s2/qh-(s/qh)*(s/qh)))zm Y4 c2(M h zs t=Yd 7 Zj t<2)J h zC t<5)J zh h,12)zC t==5)J zh h,4);J 1+aZ(h zm Y4 length(){J 1+zr(Yd 0x3fff)|0x4000 zm qe qf gr(cH&u,M ct){M i=1+aZ(n),x=zq XG ct<4){qf i8=Yd 1;M h=i8?ri(x)-i:i-le(x)zC h<1 Yl j=1+aZ(c2(h YA i8){u.a=Zz;Ym c YH u.d=i+j;}qt{u.a=i-j ZJ Ym c=Zz;u.d YH}zb ct>=2&&j>1){zb i8)u.c=u.d ZJ qt Ym a+1 zt YC ct<8 zI i==n Yl j=Z8+aZ(c2(n-i zv u.a=Zz;u.d=j Zj ct<6 zI Yd 1)u.c=u.b zK i+length()-1,Yk);qt Ym c zj i,j-length()ZX{M l=length(),r=(Yd 1)?l:length Zn l+r>j-Z8 ze Ym a+l;u.c=u.d-r zt qt{YW=gu Zc ZI k Yl v=hG Zc[aZ(zh k,8+aZ(48)))];YX=ix[v]zC Z8==j ze
M t=length Zn Z8<j zI Yd 1){u.a YH Ym c=j ZJ u.d zK n,j+t-1 ZX{u.a zj 0,i-t);Ym c YH u.d=Yk zt qt{u.a=j ZJ u.d YH Ym c=(Yd 1)?zh Zz,j+t-1):zk j,i-t zm}zw}ll iQ zu ij zu fQ zi X hf[65536];ql eN(X qy,X cw,qf ak){zG(cw>qy))J;X dT=ak?2.5e8:aa*.65;X fL=ak?4e4:aa*.038 Zk h1 zi zg h1){X f=(zl-qy)/(cw-qy)ZI(f<1.)zW X T=dT*pow(fL/dT,f);zM<4096 ZV){cH v zg iQ ZI gr(v,aZ(ak?8:12))||!v.ok())Y zg ij;v.hb zo zG ak&&Yn c+v.dc>B)Y;X e8=ak?-X(v.dc):v.dx.g-zk Yn g,1000)*(zP v.dx.e+v.dc*bU)Zj e8<0&&e8<T*hf[Yd 65535])Y;v.apply()zg fQ;qX Zn ak&&ai)J zt}alignas(64)M W Zd Xi aU XA X ar;qc hW{M lo Xi hi Xi k0 Xi delta Xj ZM y0 Xj;ql load(){za x zn x<=n;x++zs a zu b YR z zi z2<=n;i++)zb i!=x zs c=Xm o*XH,d=XN*Xm p Zj cX Zc Za||Xm r<=Xu){++a;}qt zG aQ Zc Za&&Xp>Xm l){XX[b++]=c-d;z+=zk 0,d-c zm}k0 X7 a;lo Zc zj a,Xu-1);hi Zc zK a+b,Xp-1);sort(XX,XX+b);y0 Zc Yt=z Zk t zi t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+XX Zh zt ll i7(ZT){M a zj lo Zc,lo Zf-1),b zK hi Zc,hi Zf-1)zC a>b)J Z1 55 Yg(a<b zs t=(a+b)/2 Zj XX[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZC qt b=t;}M d=aQ Xn||Xp<=Xl l?0:zk 0,XN*Xl p-Xl o*XH);J max<ll>(d,y0 Zc Yt+y0 Zf[a+1]-d zm}M wk Xj;ql ie(){ar zj Yn g,1);M u X9 v Xy qn qf good Xj;zE)Zy<gu Zc zg t)good Zc[hG Zc Zh]=qp Zk x zi x zd x)Xa zd y)W Xn=E Xn.g-lround(zP ar*E Xn.e);hW::load zo
za x zn x<=n;x++)zB<gu Zc Y7 zs y=hG Zc Ze;wk Xn=lround(zh aa*.47,hW::i7(x,y)*(ar*bU*.22)zv W Xn-=wk Xn;}za it zi it<3 zg it){zE zs a Xi t Zv y zn y zd y)zb good Xn)a[t++]=W Xn-v Zf Zj t zs h zK 3,(t-1)/5)Yh(a,a+h,a+t,greater<M>(zv u X7 a Zo zt za y zn y zd y zs a Xi t zi zE)zb good Xn)a[t++]=W Xn-u Zc Zj t zs h zK 3,(t-1)/5)Yh(a,a+h,a+t,greater<M>(zv v Zf=a Zo zt}u Zi=-accumulate(v zZ v+n zZ 0)/n;v Zi=-accumulate(u zZ u+n zZ 0)/n Zk x zi x zd x)Xa zd y)W Xn-=u Zc+v Zf-wk Xn;}alignas(64)float bx[8192];qe X jitter(){qS u=d0(),j=u&4095 zC j==4095)j=4096+((u>>12)&4095);J bx Ze;}Yo eY,d9,imps,aE;M d7[11]Xi ga=760,fJ=97,jd zn

ql fk(){za h zi h<=10 zg h)zE)d7 Zo X7 h==10?n:zh n,2+M(ga*(.22+h*.17)/x)zm M dN=1,fR=645,aK zu eP=5;X eQ=.16,g0=.395 ZM eO zu eR zu eS zi qj Arm{M floor Xi qu Xi gb Xi ok XA}fS,g1;qc bT{M dF=7,span=99,capacity=3;X bN=.85,cQ=.10,dD=0.,ba=.95 ZM fa,fz,jg,f2,gj YJ hR{M qh zu x[3],y[3];M b2(YX=0)qb{J j>=qh?-1:ix[x Ze];}M dz(YX=0)qb{J j>=qh?0:zk 0,-W[x Ze][y Ze]zm X hp()qb{qi v Z6 YE{J qY(dz(i)-cQ YK,0.,ba YK zm;J bN*v(0 zm qf apply(qb cH&q,M&p zs*a=zq;M r[7],m zu qN=ZJ qi key Z6(YX){J aU[X0];};zz qh zf{M z=ix[x Za]zC a[z+1]==y Za){++jg;r[m++]=z zC qN<0)qN=z;}qt++f2;}qf aR=qN>=0&&key(qN)+dD YK<zh 0,key(p YA aR){++fz;p=qN;}r[m++]=Xe;r[m++]=q.d;r[m++]=Xe+q.d-q.b zC q.b!=q.c)r[m++]=Xe+q.d-q.c;qh zi zz m zf{M z=r Za,v=key(z)zC z==p||v>=-cQ YK)Y;YX=qh zC j==capacity&&aU[x XF]<=v)Y Zj j==capacity)--j;qt++qh Yg(j&&aU[x XF]>v){x Ze=x XF;y Ze=y XF Yi j;}x Ze=a Zt;y Ze=a[z+1]zg fa;}J aR zt;}qc ac{qw M S=YY 23;M bW,iB Yu={51,51},bs Yu;X hy Yu={.30,.08};Y4 code(M x){J(S/2-x)>>23;}Y4 jO YE{J i!=bW;}Y4 ik(M&a,M&b,M&c,M&d,M m zs r=code(m),aD=jO(r)ZI bs[aD])J-1 Zj m==a)a+=r*S;YC m==b)b+=r*S;YC m==c)c+=r*S;qt d+=r*S;J aD;}qj hP{M*where,qA;}YJ hN{hP a[512];M used zi ql c7(M&x,M d){a[used++]={&x,x};x+=d;}ql iT(M b=0){qm(used>b){qi[p,v]=a[--used];*p=v zt ql cu(M&x zI x<-S/2 zs r=code(x),k=jO(r);c7(x,r*S);c7(bs Zg,-1 zm}};}qj eI{M f[3],g[3],hl;X bv=0.,bt=0.,dV,aG Z9 aw;ql cS(qb Y5 hR&wait,qf jE,YW=0){
hl=wait.qh;zz 3 zf{f Xr wait.b2(i);g Za zK 250000,wait.dz(i)zm aw=(Y5 dF&2)&&(Y5 span<0?hl||k<-1-Y5 span:k<Y5 span);bt=jE?Y5 bN:0.;dV=Y5 cQ YK;aG=Y5 ba YK;bv=beta*zk g Zi+bt*qY(g ZE-dV,0.,aG),bt*aG)+.01;}qe X eL(XQ c,M d,ZT,M z,M t=0 zs qN Yu=Ya s zi zz hl&&s<2 zf{M h=f XG h!=a&&h!=b&&h!=c&&h!=d)qN[s++]=g XD}YX zK x,y),k zK z,t),l zj j,k),m zK zk x,y),zk z,t zv M ip=qY(-zh j,k)YO 250000),jE=qY(-zh l,m)YO 250000);M p zj{jE,zh qN Zi,ip),qN ZE});J beta*(zk 0,qN Zi-ip)+bt*qY(p-dV,0.,aG)zm M ae;X beta,ex,dR;X ap,qE;cH qW,bi;M qu,aJ;Xc gI(X h,XQ c,M d,M nx){zb h>ap){qE=ap;bi=qW;aJ=qu;ap=h;qW.a=a;qW.b=b;qW.c=c;qW.d=d;qu=nx;}qt{qE=h;bi.a=a;bi.b=b;bi.c=c;bi.d=d;aJ=nx zt ZR qf reverse>Xc a9(XQ d){++aE;M YZ;zp W XM[p[b+1]],y=W[p Zl][p[d+1]],z=W[p YG][YS];M qO zK x,zh y,z)),aF=-1 zC qO ZO){M jK zi aF=zU ik(x,y,z,jK,qO);qO zK x,zh y,z YA aF<0||qO ZO)J;}ll XY)*Xx Yt)*(XS)zC Yn c+dc>B)J;X h=x+y+z-aU XM-aU[p Zl]-aU[p YG]-Ye 0,qO))-dR*dc+Xg Zn aF>=0)h XU)h+=eL(a YD b,d,x,y,z)Zj h>qE)gI(h,a YD b,d,qO==x?a:qO==y?d:a+d-b zm ZR qf reverse>Xc e9(M i,YX){++aE;M YZ;zp W[p Xo]X1,y=W X1[p XE];M z=W[p XF]X2,t=W X2[p[j+1]];M qO zK zh x,y),zh z,t)),aF=-1 zC qO ZO){aF=zU ik(x,y,z,t,qO);qO zK zh x,y),zh z,t YA aF<0||qO ZO)J;}
ll dc=ZY Ze-po Za)*(pp Za-pp Xo)-ZY Za-po Xo)*(pp Ze-pp Za)+ZY Ze-po XF)*(pp XF-pp Za)-ZY XF-po Za)*(pp Ze-pp XF)zC Yn c+dc>B)J;X h=x+y+z+t-aU[p Xo]-aU X2-aU[p XF]-aU X1-Ye 0,qO))-dR*dc+Xg Zn aF>=0)h XU)h+=eL(Zz,i,Yk,j,x,y,z,t)Zj h>qE)gI(h,Zz,i,Yk,j,qO==x?Zz:qO==y?i:qO==z?Yk:j zm ZR M bL>Y4 gF(Arm&f,qb M*ay,M iM){qb zp YU ae:n-ae,qz=n-x;M YZ;M iD Xi eV Xi cE Xi in XA M gR=n,hd=n,gb=n Zk t zn t<=qz zg t zs i=x+t,j=YU i:YT i;M a=YU i:n-i,b=ae;M jy=YU W[p Zl][YS]:W XM[p[b+1]];M bl=YU W XM[p[b+1]]:W[p Zl][YS];f.ok Zh=jy-(aU XM/2)>=iM;in Zh=bl-(aU XM/2)>=iM;M qJ=YU sl Ze:sr Ze,qC=YU sr Ze:sl Ze;iD Zh=gR zK gR,qC);f.floor Zh=hd zK hd,qJ);M z=qJ Zk y:(YU V X1 ZW:V X1 Zu)){M s=(YU ix Zf:YT ix Zf)-x zC s>0)z zK z,s-1);YC bL<0)gb zK gb,-s zm eV Zh=z Zj bL<0)f.gb Zh zK gb,hd zm M cy zu dd=qz zZ qu=qz zZ qh Y3 cb Zd Zk t=qz;t>=1 Yi t){f.qu Zh=qu zC f.ok Zh)qu=t;cb Zh=dd zC in Zh)dd=t;}f.qu Zi=qu Zk t=qz ZJ t>=1 Yi t){zb eV[t+1]<t)cE[cy++]=t ZC qm(cy&&eV[cE[cy-1]]>=t)--cy;M qq zK t+zh iD Zh,ay Zh),cy?cE[cy-1]-1:qz);qh+=qq-t zC f.ok Zh){zb bL>0)za u=t ZC u YN u)YF=t ZC u YN u)a9<qp>(ae-u,ae-t,ae ZX{zb bL>0)za u=cb Zh;u<=qq;u=cb Zm)YF=cb Zh;u<=qq;u=cb Zm)a9<qp>(ae-u,ae-t,ae zm}J qh;}Xc ff(qb M*ay zs iM=M(-aa*(eQ+fN()*(g0-eQ)zv
++eO ZM qA=aE;M qh=gF<1>(fS,ay,iM);qh+=gF<-1>(g1,ay,iM);M aG=n-ae Zk t zn t<=ae zg t){Ys g1.gb Zh)Yg(aG&&fS.floor[aG]<t)--aG XO ay Zh,aG);qh+=qq zC g1.ok Zh){za u zn u YN u)a9<qa>(ae-t,ae,ae+u ZX za u=fS.qu Zi;u<=qq;u=fS.qu Zm)a9<qa>(ae-t,ae,ae+u zm aK=(aK*15+qh)/16;eR+=aE-qA;eS+=qh;}ql scan(){qE=ap=-1e100;qb M*ay=d7[aZ(1000)<jd?10:aZ(10)];qb zp ae;M YZ zC aZ(100)<fJ){zA ZH x);i<=zh x zZ n)zf{M l=le(p Za),r=ri(p Za);zD=l;j<=r zH{zb j<Zz zI ri(p Ze)<i)Y;e9<qp>(j,i Yb j>Z8 zI le(p Ze)>i)Y;e9<qa>(i,j zm}}}zb dN==2||(dN&&aK>=fR&&aZ(100)>=eP)){ff(ay);J;}ll f6=aE;M aG=n Zk b=x ZC b<n zg b){Ys sr Zl)XO b+zh aG,ay[b-x]),n)Zj le(p[b+1])>x zV Y;a9<qa>(x YD b zV Zk d=b+2;d YN d zI sl YG<b-x zW qf bad ZG zD:V[p YG]ZW)XJ x Wb b){bad ZF qs;}zb bad zW a9<qa>(x YD d zm}aG=n Zk b=x ZJ b>0 Yi b){Ys sl[b+1])ZI aG zW M beg zj b-zh aG,ay[x-b]),0)zC ri(p Zl)<x)Y;a9<qp>(b-1 YD x)Zk a=b-2;a>=beg Yi a zI sr[a+1]<x-b zW qf bad ZG zD:V[YS]Zu)XJ b Wb x){bad ZF qs;}zb bad zW a9<qp>(a YD x zm}aG=n Zk a=x ZJ a>=0 Yi a){Ys sr[a+1]);zD:V[YS]Zu)XJ x)Ys ix Ze-x-1)XO n,x+zh aG,ay[x-a]zv za d=x ZC d YN d zI sl YG<x-a zW a9<qa>(a,x,d zm}aK=(15*aK+M(aE-f6))/16 zt;M cn=36,et=9,de=6 ZM ej zu ei zu dw Y3 bp=3,dJ=100 ZM iE,iC,hs,rok;ZR M D>qf cB(eI&f,qb cH*aH=nullptr){qb zp Yf f.ae:n-f.ae;M YZ;
qi aD=[]YE{J Yf i:YT i;}Yw node Z6 YE{J p[aD(i)];}Yw ar Z6(M i,YX){J Yf W X2[p[j+1]]:W[p[n-j]][p[n-Z8]];}Yw rm=[]YE{J Yf sr Za:sl[YT i];}Yw lm=[]YE{J Yf sl Za:sr[YT i];}YJ hO{M a,c,v,w;X key;};hO dC[10];M qh zi qi cy Z6(M a,M c){zG rm(a zV)J Zj Yf le(p[c+1])>a+1:ri(p[n-c])<n-a)J;M v=ar(a,c),w=ar(c,a)zC aH zs qO zK v,w)Zj qO>=-zU S/2||zU code(qO)!=zU bW||!zU bs Zi)J;qO==v?v+=zU bW*zU S:w+=zU bW*zU S zC zh v,w)ZO)J;dC[qh++]={a,c,v,w,0.};J;}zb zh v,w)ZO)J;X key=v+w-ar(a,a)-ar(c,c)-f.beta*zh 0,zh v,w))*.83+f.Xg Zn qh==de&&key<=dC[qh-1].key)J;M dj=qh<de?qh++:qh ZJ qm(dj&&dC[dj-1].key<key){dC[dj]=dC[dj-1]Yi dj;}dC[dj]={a,c,v,w,key};}zC aH){++iE;M h[]={aH->a,aH->a+aH->d-aH->b,aH->d}Yv 3 zH za k=j ZC k<3 ZV){M a=Yf h Ze:n-h Zg,c=Yf h Zg:n-h Ze zC(bp==3||x==a||x==c)&&c>=a+2&&c<n)cy(a,c zm}YC x<n){za c=x+2;c<n zg c)cy(x,c)Zk a zi a<x-1 zg a)cy(a,x zm M ml Xi mr Zd Z9 gz=qa Zk u zi u<qh zg u){++ei Yw[a,c,v,w,ignore]=dC Zm;M dk=c-a,hA=a,hi=c Zk d=c ZC d<=zh n,c+cn)zg d){zb lm(d)<dk zW qf bad=qa zC d>c zV za y:(Yf V[node(d)]ZW:V[node(d)]Zu)){M t=aD(ix Zf)zC t>a&&t<=c){bad ZF qs zt zb bad zW hi=d;}zb hi==c)Y;ml[c]=mr[c]=n ZL c ZJ i>a XP){ml Za zK ml XE,lm(Z8 zv mr Za zK mr XE,rm(i zV zm M dB=n;M ox=Yf po[c]-po Yt:po[n-a]-po[n-c];M px=Yf pp[c]-pp Yt:pp[n-a]-pp[n-c]Zk b=a ZC b<=zh c-1,a+cn)zg b){dB zK dB,rm(b zv zG dB zW
za y:(Yf V[node(b)]Zu:V[node(b)]ZW)zs t=aD(ix Zf)zC t<=c)hA zj hA,t Yb hA>b)Y;M qq zK{hi,b+dB,b+dk+mr Zl})Zk d zj c zZ b+dk-ml Zl);d YN d zI b==a+1&&d==c zV Y;++dw;hs+=aH!=nullptr;M oy=Yf po YG-po Zl:po[n-b]-po[n-d];M py=Yf XS:pp[n-b]-pp[n-d]ZM dc=D*(zX px)*oy-zX ox)*py)zC Yn c+dc>B)Y;M m=ar(b,d),t=ar(d,b);M qO zK zh v,w),zh m,t YA qO ZO)Y;X z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.dR*dc-f.Ye qO,0))+f.Xg Zn aH){++rok;z-=zU hy Zi YK;}zb f.aw&&z>f.ap-f.bv)z+=Yf f.eL(a YD c,d,v,w,m,t):f.eL(n-d,n-c,n-b,n-a,v,w,m,t)zC z>f.ap){f.bi=f.qW;f.aJ=f.qu;f.qE=f.ap;f.ap=z;gz=qp Zj D>0){Xf a=a;Xf b=b;Xf c=c;Xf d=d;}qt{Xf a=n-d;Xf b=n-c;Xf c=n-b;Xf d=n-a;}M where=qO==v?a:qO==w?a+d-b:qO==m?d:a+d-c;f.qu=Yf where:n-where zt}}zb aH&&gz)++iC;J gz;}qc b3{X out Xi in Xi err YR gn zu eu zi qj i2{M x,y,w;X qg;};i2 fq[128];M qh zu h8=2100,qz Y3 fy Zd Xi jP zn X gl=.039,a2=.1,dz=.25,gM=.03;ql init(){ZD qR(fy Za,W Za,qH W Za zm ql sample(YW,X qg){zp zq Zg,y=zq[k+1];fq[qh++]={x,y,fy Xn,qg};}ql cL(qf ey){X bj=fq[qh-1].qg ZL qh ZJ i>=0 XP){qi[x,y,w,qg]=fq XG Z8<qh||!ey){X gap=(bj-qg)*ar;X c4=(-w+out Zc+in Zf)zC c4>a2 YK){X e=qY(gap-c4,-aa,aa)zg gn;err+=abs(e);out X7 qY((1.-gl*gM)*out Zc+gl*e,-dz YK,dz YK);in Zf=qY((1.-gl*gM)*in Zf+gl*e,-dz YK,dz YK zm}bj zj bj,qg zm qh zi}ql sync(zI d9-qz<h8)J zg eu;qz=d9;M x Xi y XA ZD x Xr M(out Za),y Xr M(in Za);
ZD zB zd j)W Xk=fy Xk-x Za-y Ze;M YZ;ZD aU X2=W X2[p XE]zt qc dn{qw M gS=4096,hS=gS*4,gU=8192;qI U=uint64_t YJ bI{U a[8]YL ql set YE{a[i>>6]|=U Xh(i&63 zm ql g9 YE{a[i>>6]&=~(U Xh(i&63)zm qf ce YE qb{J(a[i>>6]>>(i&63))&1;}qf aY(qb bI&b)qb{U v zi zB<8 zH v|=X0&b.X0;J v!=0 zt YJ a3{bI ao,aI;U aO[16],qP;M d,bl,gZ Z9 ds;}YJ eF{ll dc;X val;float qG;M qN,ib,k,qu;};a3 GA[gS],GB[gS];eF cg[hS],aL[gS];M cD Zd[gS],aD[gU],bf,a5;bI bV Xi qL Xi ja Xi b8 XA M cl Zd Xi cnt XA U bS Xi op Xi table[64][256];X w Zd Xi eg Xi cP,g5,bk=-1.25,fi=-.22,gamma=-.11,iA=-.016 Z9 dZ;M bq=7,fE zi X aM zu f5=89;X used=0.,jj=.862;M cs=640,bo=120,ay=12,fw zn Y4 rk(M x){J dZ&&x?YT x:x;}ll hz zu he zu iG zu gs zu ek zu hC zi X aT,eo;ag aC;M hE Xi gK Xi iy Xi gq Zd Z9 dh ZG X ck=.285,shift=0.,g3 XA ql aJ(){shift=0.;zJ){zp aC.a[rk(t)],k=rk(ix Zc);hE Zh=k;gK Zg=t;iy Zg=hE[t-1];gq[hE[t-1]]=k;}gq[hE[n]]zi ZD{X v zj cP,w Za[gq Za]);g3 Xr v;shift+=ck*(v-eg Za zm}qe X dy(YW,qb bI&r){zp gq Zg;X a=k==n||r.ce(k zV?eg Zg:cP;X b=!x||r.ce(x)?g3 Zg:cP;J a+ck*(b-a zm Y4 gD(qb a3&z,M t,YW){J z.gZ+z Y8.ce(hE Zh)-(gK Zg<=t zm ql cS(zs YZ;a3&aq=GA Zi;aq zR aq.ds ZF aq.bl zi aL Zi={0,0.,0.f YO 0 YO-1};a5 zn X q=zP zk Yn g,1);g5 zj Yn g,1)*bU;cP=0.;U x=1399123439;ZD{qL Wa ja Wa bV Wa b8 Wa cnt Za Y3 u=p[rk(i)];op Xr dZ?(U(V Zm.o)<<32)+V Zm.p:(U(V Zm.p)<<32)+V Zm.o;x^=x<<13;x^=x>>7;x^=x<<17;bS Xr x;zB zd j){
M v=p[rk(j)];M r=dZ?E[v]Zm.e:E Zm[v].e;w Xk=(dZ?W[v]Zm:W Zm[v])+lround(zP ar*r)-q*r Zj w Xk>=aa*bk||j==i zV b8 Za zQ j zm eg Xr w Za[i==n?0:Z8];cP+=eg XD}cP=cP/(n zV+fi YK;aJ zo z1{M u=p[rk(i)];qb eH&h=V Zm;ja[dZ?YT h.l:h.r]zQ i);qL[zk dZ?YT h.r:h.l,i-bo)]zQ i);Z4 bn=dZ?h Zu:h ZW Zj bn Zs)aq.aI zQ i)Zk v:bn){YX=rk(ix[v])ZI bV Xw ce(j)){bV Za zQ j);cl Ze[cnt Ze++]=i zt aq Y8 zQ i);aq.qP^=bS XD}aL Zi.val=shift-dy(0,aq Y8)Zk t=2;t zd t)za q zi q<8 zg q)qL Zh.a[q]|=qL[t-1].a[q];U bh zi YM){zG(j&31))aq ZW[j/32]=bh;bh+=op Ze;}ZB)XR(i<=n?op Za:0 zm}qe U qA(qb a3&g,YW zs i=k>>5,b=i*4;qF r=qF(g Y8.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g ZW Za+table Zl[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gT{X ck=.41,aG=1.25;float bj Xj;ql init(){z1{zp zq[rk(i)],r=dZ?YT Xu:Xp ZM aj Zv t=n;t>=i Yi t zI t<r&&!bV[t+1].ce(i)){aj+=zX M(op Za))*M(op[t+1]>>32)-zX M(op Za>>32))*M(op[t+1]);aj zj aj,0LL ZX aj zi bj Zh Xr float(ck*zh aG YK,g5*aj)zm}}qe X fI(qb a3&g,M t,M qB){zb qB>t)J 0.;X q=0. ZL qB>>6;i<=(t>>6)zf{U aB=g Y8.Xt zC i==t>>6)aB&=~U(0)>>(63-(t&63 zv qm(aB){q+=bj Zh[64*i+qr(aB)];aB&=aB-1 zt J q zt qe float iR(){zb bf<=cs)J-1e30f Yh(cg,cg+cs,cg+bf,[](qb eF&a,qb eF&b){J a.qG>b.qG;});bf=cs;J cg[cs].qG;}qf optimize(zy X cp=ad;cS zo gT::init zo a3*aw=GA,*qu=GB;
zJ zI zL bf zi float di=-1e30f Zk g zi g<a5 zg g){zG(g&255)&&zL a3&z=aw[g]zg iG;M f zu al zi zz 8 zf{U aB=z Y8.Xt ZI f&&aB)f=i Y0(aB);U d=aB&ja Zh.Xt zC d){zb al||(d&(d-1))){al=ZJ qs;}al=i Y0(d zm}zb al<0)Y Zj t-f>bo zI al&&al!=f)Y;al=f;}X jc=gT::fI(z,t,f);M d=z.d+z Y8.ce(t)Yw eL Z6(YW){++hz;M nd=d-(k<=t),bd=gD(z,t,k)zC zh nd,bd)>ay)J;U a=qA(z,k)ZM e8=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32);X val=-1e100;M jw=-1 Zk h=z.bl;h>=0;h=aL Zo.qu){++he;X r=aL Zo.val+w[aL Zo.k]Zg zC r>val)val=r,jw=h;}val-=g5*e8 zC z Y8.ce(Yp))val+=(1.-ck)*(cP-eg[Yp]);M b=iy Zg zC z Y8.ce(b))val+=ck*(cP-g3 Zl)zC t==n)val+=w Zg Zi-dy(k,z Y8);X jS=dh?nd+ck*(bd-nd):X(zh nd,bd zv float a7=val+jc-(k<=t?gT::bj Zh Zg:0.f)+aa*jS*(gamma+iA*jS)Zj fw&&((k==t&&z.ds)||(k==hE Zh&&!z.gZ)))a7=1e30f zC a7<di)J;cg[bf++]={aL[jw].dc+e8,val,a7,jw,g,k,nd}zC bf==hS)di=iR(zm zC al){zb z.aI.ce(al)&&qL Zh.ce(al))eL(al ZX{zz 8 zf{U aB=z.aI.Xt&qL Zh.Xt ZI aB)Y zC bk>-9.){U g4 Zv h=z.bl;h>=0;h=aL Zo.qu)g4|=b8[aL Zo.k].Xt zC i==f/64)g4|=U Xh(f&63);aB&=g4;}qm(aB zs k=i Y0(aB);aB&=aB ZJ eL(k zm}}}zG bf ze iR zo gs+=bf Zj t==n zW qV(aD YO qH aD);a5 Zv h zi h<bf zg h){qi u=cg Zo;YW=u.k;cD Zh Zo=(u.qN<<9)+k;qb a3&z=aw[u.ib];bI r=z Y8;r.g9(k);U qP=z.qP^bS Zg;M dj=qP&(gU-1)Yg(aD[dj]){Yc cp=qu[aD[dj]-1]Zj cp.qP==qP&&!memcmp(&cp Y8,&r,qH r)zW dj=(dj zV&(gU-1 zm zG aD[dj]){a3&y=qu[a5];aD[dj]=++a5;y=z;y.qP=qP;y Y8=r;y.gZ=gD(z,t,k);
y.d=u.qu;y.bl=ZJ y.ds=!y.d;y.aI.g9(k);zz cnt Zg zf{M v=cl Zg Za ZI r.aY(bV[v]))y.aI zQ v zm zA=(k>>5)ZC i<=n/32 zf y ZW Za-=op Zg;}a3&y=qu[aD[dj]-1];u.qu=y.bl;y.bl=h;u.val-=dy(k,r);aL Zo=u;}swap(aw,qu zm++ek;aT=-1e90;M at=ZJ zz bf zf zb cg Xw val>aT&&Yn c+cg Xw dc<=B)aT=cg Xw val,at=i zC at<0 ze ag cF=qo;cF.a[rk(n)]=zq[rk(cg[at].k)]ZL n-1,h=cg[at].qN;i XP zs z=cD Za Zo;cF.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cF.qK Zn cF ZA>ad+1e-14){++hC;aj=cF;ad=cF Z7 eo Y2(Q+100000*(n-1)zm zw}qf ci ZG ql fV(X am){zG ci&&am>=.25){aC=aj;ci=qp zt ql final(zy X qD=zl Zj qD+.004 Y6)J;Xb Yx aM=0. ZI ci)aC=qo;z1{zp zq XD aM+=zh i-le(x),120)+zh ri(x)-i,120 zm aM*=.5/n zC aM>f5)J;X cw=qD+(qq-qD)*(aM>53?.55:.92);X hc=sqrt(480./n)*qY(sqrt((cw-qD)/.49),.25,1.1);M qQ=qY(M(cs*hc),64,1800),dE zi X es=0.;zz bq zf{X a=zl,qJ=cw-a Zj qJ<.004||dE>=3 zW dZ=(i+fE)&1;Xb Yx dh=i>=3;cs=qQ zC i>=2){cs=qY(M(qQ*(.72+fN()*.93)),64,2048);bo=43+aZ(137);bk=-.95-.55*fN zo gamma=-.038-.14*fN zo fi=-.095-.215*fN zo iA=-.004-.018*fN(Yb es>0 zI qJ<es*74 zW cs zK cs,M(zh 3000.,qJ*.82/es))zm X c7=ad ZI optimize(cw)zW X d8=(zl-a)/cs;es=es?.4*es+.6*d8:d8 zC ad>c7+1e-14)dE zi qt++dE;}used+=zl-qD zt qc hY{X qg Xi hF;X c1(M t){J qY(.83*qg Zh,-.65 YK,.65 YK zm ql jp(M t,X qu){X y zj 0.,qu)-zk 0,-W[zq Zh][zq[t+1]]);X a=qY(y,-2. YK,2. YK);hF+=.0017*(a-hF);qg Zh+=.116*(a-hF-qg Zh zm}qc av{M dF=1,f9=5;X dD=.09,h9=.35,gw=.14,hu=.69 ZM gc,gk,gz,em;
qj fP{cH a6,other;M bm,qQ,qh;X aF,gZ Z9 as;ql reverse(zU hN&du){du.iT(qQ);M a=a6.a,b=a6.b,c=a6.c,d=a6.d;cH m{a,a+d-c,a+d-b,d YO{}};m.hb zo m.apply zo zA:{a YD c,d})aU Xq=W Xq[zq XE]Yi b3::qh zt;}M el=7;X ic=.275,jf=.067,iV=.94;X je=.47,jA=.59,ev=.024,f2=.32;X f0=1.,ju=.50,iU=1.012,eh=2.3,d8=.8;M i9=9,h4=43,f1=40,gv=3;qc ez{qw M K=4;M aN Xi a2 Xi az,hH Xi target Zd Xi bJ XA M q,cx[K]Xi qv[K]Z9 cI YE{zM<XC)Y;zG aN Ze){aN Ze YH J qp zt zM<XC)Y;a2 Ze=az zC cI(aN Ze)){aN Ze YH J qp zt J qa;}qf gB(qf){z1{aN Xr hH Xr bJ Za zi zD=i ZC j zd j){zp zq Za,y=zq Ze zC aQ Xn||Xp<=Xl l)target Za[bJ Za++]=j zt zA=n;i XP){++az;cI(i zm q YQ zb aN Za)hH[aN Za]YH qt++q Zj q>K||q<2 ze q YQ zG aN Za){qv[q]zi zD YH j;j=hH Ze)cx[q][++qv[q]]=zq Ze zg q;}J qp zt qc hV{qI fO=qF char;qw X dm=-1e90;qw M aG=80000000;M d[4],x[4]Xi ch Xi r Xi O[4]Xi P[4]Xi lo[4]Xi hi[4]XA M gC[4][4]Xi qy[4]Xi cL[4]Xi beg Xi L Xi H XA M jQ Zd Xi cy Zd Xi az Zd Xi fA Xi qJ[4][4]Xi qC[4][4]Zd YJ jM{M r zu m zu c zi unique_ptr<X[]>eX;unique_ptr<M[]>ef;unique_ptr<fO[]>qU;ql reserve(XQ t){zb r<a)eX.qM(),eX.qM(new X[r=a])zC m<b)ef.qM(),ef.qM(new M[m=b])Zj c<t)qU.qM(),qU.qM(new fO[c=t]zm}dO;X a Zd Xi b Zd Xi z Zd Xi w Zd Xi co;M hK,ax,iF,used;qe X dA(M i,YW,M y){J co*(zX O Za[d Za]-O Za Zg)*Xl p-zX P Za[d Za]-P Za Zg)*Xl o zm ql d5(M dY zs id[]={0,1,2,3};
zz ez::q zf zB<i zH zb ez::qv[id Za]>ez::qv[id Ze])swap(id Za,id Ze);zz 4 zf{d Xr i<ez::q?ez::qv[id Za]:0 Zk u zn u<=d Za zg u){M y=x X3=ez::cx[id Za]Zm;ch Zf YH r Zf=u;O X3=O Za[u-1]+Xl o;P X3=P Za[u-1]+Xl p zt zz 4 zf{za u zn u<=d Za zg u zs y=x X3;lo X3 zj Xl l,lo Za[u-1]zV Yv 4 zH gC Xk Zm=gC Xk[u-1]Zk p:V Zf ZW)gC Za[ch[p]]Zm zj gC Za[ch[p]]Zm,r[p]zm hi Za[d Za]=n Zk u=d XD u Yi u)hi Za[u-1]zK V[x X3].r,hi X3)ZJ}M m YQ{M y=zq XD fA Zf=i zC ch Zf)beg[++m]YH}beg[m+1]=n ZC z3<4 zg j zs k Zv u zi u<=d Ze zg u){zb u>dY)lo Ze Zm zj lo Ze Zm,fA[x Ze[u-dY]])zC u+dY<d Ze)hi Ze Zm zK hi Ze Zm,fA[x Ze[u+dY+1]]-1)Yg(k<d Zi&&gC Zi Ze[k+1]<=u)++k;qy Ze Zm=gC Ze Zi Zm;cL Ze Zm=k zt z2<4 zf z3<4 zH zb i!=j zs a zu b Zv u zi u<=d Za zg u){qm(a<=d Ze&&(hi Ze Yt<lo X3||a<gC Xk Zm))++a Yg(b<d Ze&&lo Ze[b+1]<=hi X3&&gC Ze Za[b+1]<=u)++b;qJ Xk Zm=a;qC Xk Zm=b zt M l zu h zi zA zi i<=m zf{qm(h<d Zi&&lo Zi[h+1]-h-1<=i)++h Yg(l<d Zi&&hi Zi[l]-l<i)++l;L Za zj l,beg[zk 0,i-dY)]-i);H Za zK h,beg[zh m,i+dY)+1]-1-i zm X g ZH Yn g);co=g*bU Yw ak Z6(M u,M v){J E Zm[v].g-zP g*E Zm[v].e;}Zk v zn v zd v){X qQ=ak(x[ch[v]][r[v]-1],v)Zk u zi u zd u)w Zm[v]=ak(u,v)-qQ;}za u zi u zd u)zM<=d Zi ZV){a Zm Zg=w[x Zi Zg]Zm;b Zm Zg=w Zm[x Zi Zg];z Zm Zg=dA(0,k,u zm}qI D2[[gnu::vector_size(16)]]=X;qI I2[[gnu::vector_size(16)]]=Yo;qe D2 load(qb X*p){D2 v;qR(&v,p,16);J v;}qe I2 gi(qb ll*p){I2 v;qR(&v,p,16);J v;}
Xc store(ql*p,Z4 v){qR(p,&v,16 zm qe D2 mx(D2 x,D2 y){J x>y?x:y;}X bg(M dY,ag&out,zy ax=iF=used=hK zi zG ez::gB(qa)||ez::q>4){hK=2;J dm;}d5(dY);M K=d Zi zZ A=d ZE zZ B=d Yu zZ C=d[3]zZ sz=B*C*K;dO.reserve(4*sz,A*B*C,zh aG,A*sz zv X*eX=dO.eX.get zo M*ef=dO.ef.get zo fO*qU=dO.qU.get zo qV(az,-1,qH az);M v[4]=Ya db[]={0 YO C,1}Zk&u=v ZE;u<A zg u)za v2=qJ ZE Yu Zm;v2<=qC ZE Yu Zm zg v2){v Yu=v2 Zk v3 zj qJ ZE[3]Zm,qJ Yu[3][v2]),e zK qC ZE[3]Zm,qC Yu[3][v2]);v3<=e zg v3){zG(iF++&1023)Y1 Y6){hK zn J dm;}v[3]=v3;M h=u+v2+v3;M l=L Zo,p=H Zo,id=v2*C+v3;z2<4 zf{YX=v XD l zj l,zk qy Xk,lo Xk-h zv p zK p,zh cL Xk,hi Xk-h)Yb l>p)Y zC ax+p-l+1>aG){hK=3;J dm;}ef[u*B*C+id]=ax-l;fO*ir=qU+ax;ax+=p-l ZC ll hI XA qV(hI+l YO(p-l zV*qH(ll zv X*gE=eX+id*K;M qz[]={0,x ZE Zm,x Yu[v2],x[3][v3]};z2<4 zf{X*bX=gE+i*sz ZI v Za){ZK ZI h)bX Zi zi Y;}YX=v2-(i==2),k=v3-(i==3)Zj az Ze Zg!=u-(i==1)){ZK;Y;}M ll zj l,jQ Ze Zg),rr zK p,cy Ze Zg)Zj ll>rr){ZK;Y;}fill(bX+l,bX+ll,dm);fill(bX+rr zZ bX+p zZ dm);M y=qz XD X f Zv c zn c<i zg c)f+=dA(c,v[c],y);X d1=i==1?0:w[qz ZE]Zf,d2=i==2?0:w[qz Yu]Zf,d3=i==3?0:w[qz[3]]Zf;X*bY=gE-db Za*K;M k0=ll;for(;k0<rr;k0+=2 zs k=k0;D2 e0=load(bY+k)+load(a Zf+k),e1=load(bY+sz+k)+d1,e2=load(bY+2*sz+k)+d2,e3=load(bY+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bX+k,e+load(z Zf+k)+f);
store(hI+k,gi(hI+k)|(t<<(i*2))zm za k=k0;k<=rr ZV){X e0=bY Zg+a Zf Zg,e1=bY[sz+k]+d1,e2=bY[2*sz+k]+d2,e3=bY[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);M t=Yz|((e1>e0)&(p1<=p0 zv bX Zg zj p0,p1)+z Zf Zg+f;hI Zg|=t<<(i*2 zm}gE[l]=h?dm:0.;ir Zi=hI[l]Zk k=l ZC k<=p ZV){X e0=gE[Yp],e1=gE[sz+Yp]+b[qz ZE]Zg,e2=gE[2*sz+Yp]+b[qz Yu]Zg,e3=gE[3*sz+Yp]+b[qz[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ir[k-l]=hI Zg|Yz|((e1>e0)&(p1<=p0 zv gE Zg zj p0,p1 zm++used;az[v2][v3]=u;jQ[v2][v3]=l;cy[v2][v3]=p zt X aj=dm;M h=ZJ zz 4 zf zb eX[(i zV*sz-1]>aj)aj=eX[(i zV*sz-1],h=i zC h<0){hK=4;J dm;}zz 4 zf v Xr d XD out=qo Zk t=n;t Yi t zs where=ef[(v ZE*B+v Yu)*C+v[3]]+v Zi;
#line 473 "BondJunction-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g ZH Yn g),jr=Z5 g-Yn g-co*(Z5 c-Yn c)-g*zP(Z5 e-Yn e);J jr zt qc hV{M bo=8,dH,hC,all;X iJ,d4 Z9 iI(zs cE[4],c YQ{zp aj.Xt,j zi for(;j<c zg j zs z=cE Ze zC aQ Zt Zc||V Zt.r<=Xu zW}zb j==c zI c==4 ze cE[c++]=x zt zw}ql eC(zy X qy=zl zC qy+.01 Y6||!iI())J;Xb;zG ez::gB(qa))J;M ax zn zz ez::q zf ax*=ez::qv Za ZC M dY=ax<(qq-qy)*25.e6?n:zh n,bo);M dE zi zz 20&&dE<2 Y1+.005<qq zf{ag out;X eo=bg(dY,out,qq-.003)zC hK)qs zg dH;all+=dY==n Zj eo>1.e-8&&Z5 c<=B&&out ZA>ad YP){X cp=ad;qo=out;qX()zg hC;dE zi d4 Y2(Q+100000.*(n-1)ZX{zb dY==n zW dY zK n,dY*2)zg dE zt iJ=zl-qy zt

qc hM{M au Zd Xi bk Zd Z9 bQ Zd Xi aI ZG ll fu;X jH;M h2,hm,h3;ql qK(zN aq){X t=zl zg h2;zG aI){z2<=n;i++)z3<i Y7){M a=Xm o*Xz p,b=Xz o*Xm p;bQ Xk=aQ Xk||Xm r<=Xz l;bQ Ze Xr aQ Ze Za||Xz r<=Xm l;M qQ=bQ Xk?a:bQ Ze Za?b:zh a,b);au Xk zj 0,a-qQ);au Ze Za zj 0,b-qQ);}aI ZF}z2<n;i++){zp aq.Xt,y=aq.a XE,lo zj Xu,Xl l-1),hi zK Xp,Xl r-1)ZM q=2LL*au Xn Z9 as=qp Zk z zn z<=n;z++)zb z!=x&&z!=y){qf aO=bQ Zt Zc||bQ Zt Zf||V Zt.r<=lo,cu=bQ Zc Zt||bQ Zf Zt||V Zt.l>=hi+1 Zj aO&&cu){as ZG qs;}M l=au Zt Zc+au Zt Zf,r=au Zc Zt+au Zf Zt;q+=aO?l:cu?r:zh l,r);}zG as){++h3;bk Za zi Y;}bk Xr M(min<__int128>(100000000,(__int128(q)*zk 1,aq.g))/(4LL*B)zv hm+=bk Za>0;fu=max<ll>(fu,bk Za);}jH+=zl-t;}}qc cG{qj iZ{M t zu k zu qB zu qz zu o zu p zu l zu r zu aO zu suc zi}YJ hZ{M m zu bG zu en zu bF zu fD zu fK zu c6 zu jZ zu interrupted zi Yo fF zu fl zu hB zi X aF zi};qn hZ bM;qn iZ z XA qn M m,D;qn M e4 Xi hw XA qn M ji Xi dX Xi offset XA qn qf bu Xj;qn X eg Zd Xi aV,c5,aP;qn qb X dm=-1e90 YJ eG{qf ok Xj;X regular Yu Zd Xi c6 Zd Xi g4 XA};qn eG jo Yu;qn qd<uint64_t>bit;qn short jU Zd Xi jV Xj Yu,jT Xj YJ hD{X f;M e;};qn M cA(M zY){M d=m-k ZI h)J offset Zg+e ZJ M k0=offset Zg+k Zj h<k)J k0+2*((h-1)*d+b-Yp)+(e==b);J k0+2*(Yp)*d+(b-Yp)*k+(e==b?0:e);}qn ql fx(M zY,M&g,M&x){zG h zI e==k)g=x zi qt g=e,x=k;}YC h==k zI e==b)g=x zi qt g=e,x=b;}qt{g=h;x=(e==k?b:k zm}
qn ql qU(M zY,M g,M x,M cp){zG g){jU Zg[e]=cp;J;}zb g+1==k zI x==k)jT Zg[e]=cp;qt jV Zg Zc[e!=k]=cp;J;}M i=cA(XL e);Yc v=bit[i>>6];qb qi q=uint64_t Xh(i&63)Zj cp==x)v|=q;qt v&=~q;}qn M gx(M zY,M g,M x){zG g)J jU Zg[e]Zj g+1==k)J x==k?jT Zg[e]:jV Zg Zc[e!=k];M i=cA(XL e);J((bit[i>>6]>>(i&63))&1)?x:k ZJ}qn ql define(YB Z3 cK){m Y3 beg zn za qq:cK){zb qq<beg||qq>n)Y;M i=++m;z Wa z Xw t=beg;z Xw k=qq-beg ZC z Xw qB=Zq[beg];z Xw qz=Zq[qq];z Xw l zn z Xw r=n-z Xw k ZC z Za Zu=n ZC zD=beg;j<=qq zH{zp Zq Ze;z Xw o+=XN;z Xw p+=XH;ji Zc YH dX X7 j;z Xw l zj z Xw l,Xu-(j-beg zv z Xw r zK z Xw r,Xp-(j-beg zv}e4 Xr qq;hw Xr hw Xo+z Xw o;beg=qq ZC}z Zi zR qV(bu YO qH bu);zE zs i=ji Zc;XI Y9 ji Zf zC i!=j){bu Xk ZF z Ze ZW zj z Ze ZW,i);z Za Zu zK z Za Zu,j);}}}zA zi i<=m zf z3<=m zH{aW e=E[z Xw qz][z Ze.qB];eg Xk=e.g-aV*e.e;}offset ZE Zv k zn k<=m ZV)offset[k+1]=offset Zg+k+(3*k-2)*(m-k);bit.resize((offset[m+1]+63)/64);bM.m=m;}qn zT ha(YB M div,M gO,M fv){zb div<=1){X6;J z;}zT f2 Zj gO==0 zs i ZH zh div,div-fv%div zv for(;i<n;i+=div)f2.qk(i);f2.qk(n);J f2;}hM::qK(a);qd<pair<X,M>>w;z2<n zf{qi e=E[Zq Za][Zq XE];qF u=qS(i zV*2654435761u^(qS(Zq Za)*0x589965cdu+qS(fv)*0x90c4b9bdu);u^=u>>15;u*=0x85ebca6bu;u^=u>>13;X bx=fv?(.000000000232830644*X(u)-.5)*24000.:0.;

#ifdef BOND_IGNORE
w Zx(e.g-aV*e.e+bx,i);
#else
w Zx(e.g-aV*e.e+bx-hM::bk Za,i);
#endif
}sort(w Zp w ZP,[](qi x,qi y){J x.qB!=y.qB?x.qB>y.qB:x.qE<y.qE;});M qJ Xi qC Xi lo Xi hi Zd Z9 fo Xy z1{qJ Xr qC Za YH zp Zq XD lo Xr Xu;hi Xr Xp;}M a5=n,jm=2*div ZC for(qi[_,i]:w){zb a5<=(n+div-1)/div zW M l=qJ Za,r=qC XE zC r-l+1>jm)Y;M hg zj lo[l],lo XE-(Z8-l)),hh zK hi[l],hi XE-(Z8-l YA hg>hh||gO>1&&hh-hg<zh 9,div+2))Y;fo Za ZF--a5;qC[l]=r;qJ[r]=l;lo[l]=hg;hi[l]=hh;}z1 zG fo Za)f2.qk(i);J f2;}qn hD eU(qb eG&p,M zY){M t=k ZJ zG h){zG t)J{eg Zi[e],0};hD q{dm,-1};zD ZH t-D);j<=t zH{X v=p.g4 Ze+eg Ze[e]zC v>q.f){q={v,j}zt J q;}zb h<zk 1,t-D zV||h>t||b<=t||b>zh m,t+D)||!p.ok Zo Zl)J{dm,-1}Zj h<t){X a=p.regular Zi Zo Zl+eg Zh[e],f=p.regular ZE Zo Zl+eg Zl[e];J a>=f?hD{a,t}:hD{f,b};}hD q{p.c6 Zl Zi+eg Zl[e],b};zD ZH t-D);j<t zH{X v=p.c6 Zl Ze+eg Ze[e]zC v>q.f)q={v,j};}J q;}qn X b6(qb eG&p,M zY,M g,M x,M L,M Op,X c1){zb L-z[e].k+1<z[e].l||L-z[e].k+1>z[e].r)J dm;hD v=eU(p,k,g,x,e)zC v.f<-1e80)J dm;qU(XL e,g,x,v.e)zg bM.hB;J v.f-c5*(Op-z[e].o)*z[e].p+c1;}qn ql ii(YW){Z4 p=jo[(Yp)&1];Yc q=jo[k&1];M hi zK m,k+D),lo ZH k-D zV;qb M sz=e4 Zg,o=hw Zg Zk e ZH k-D);e<=k zg e){q.g4[e]=b6(p,k YO 0,e,e==k?0:e,e==k?0:k,sz,o,0. zm za h=lo;h<=k zg h){Z4 A=z Zo Zk b=k ZC b<=hi zg b){Z4 Z=z Zl;M L=sz-A.k+Z.k,Op=o-A.o+Z.o Z9 as=A Zu>k&&Z ZW<=k&&!bu Zo Zl&&A.r>=L+1&&Z.l+Z.Yp<=L;q.ok Zo Zl=as ZI as)Y zg bM.fF Zj h<k){q.regular Zi Zo Zl=b6(p,XL XL L,Op,aP);
q.regular ZE Zo Zl=b6(p,XL b,h,k,L,Op,aP);bM.fl+=2;}qt{q.c6 Zl Zi=b6(p,XL b YO 0,L,Op,aP)Zk e ZH k-D);e<k zg e)q.c6 Zl[e]=b6(p,XL e,e YD L,Op,aP);bM.fl+=1+k-zk 1,k-D);}}}}qn qf cU(ag&q,YB YW,M qz){M seq Xi h zu b zu e=qz;M i=k;for(;i>0 XP){zb e<1||e>m ze seq Xr e;M g,x;fx(i,h YD e,g,x);YX=gx(i,h YD e,g,x);h=g;b=x;e=j;}zb h||b||e ze for(i=k ZC i<=m zf seq Za YH q=a;M dk zu a2 Xy z2<=m zf{M t=seq XG t<1||t>m||a2 Zh ze a2 Zh zn za s=z Zh.t;s<z Zh.t+z Zh.k zg s)Xe[++dk]=Zq[s];}zb dk!=n Yl at Xy for(i zF{zp Xe XG at Zc||Xu>i||Xp<i ze zD:Zb aO)zG at Ze ze at Zc YH}q.qK zo zw}qn qf bg(ag&out,YB Z3 cK,M bo,X dA,X c1,M cd,zy X qy=zl;bM zR aV ZH a.g)*.000002;c5 ZH a.g)*bU*dA;aP=c1 Zj cK Zs||cK.back()!=n ze define(a,cK);D zK m,zk 1,bo zv M qz Zv k zn k<=m ZV){zb k>1 Y1 Y6){bM.interrupted zn qs;}ii(k);qz=k;}bM.bG=qz;X qg=cd?-1e85:a ZA+1e-13 Z9 ia=qa Zk e ZH qz-D);e<=qz zg e){zb jo[qz&1].g4[e]<-1e80)Y zg bM.en;ag q ZI cU(q,a,qz,e)){++bM.fD;Y;}++bM.bF zC q.c>B||q ZA<=qg)Y Zj cd zs c8 zu fB zi zE)zb Xe Zc!=Zq Zc){++c8;fB zj fB,abs(x-dX[Xe Zc])Yb c8<zh 5,n-1)||fB<zh zk 3,n/35),n-1))Y;}qg=q Z7 out=q;ia ZF}bM.fK=ia;bM.aF=zl-qy;J ia;}}qe qf e5(ag&out,zN aC,X qq,qf cd=qp,M gm=0){zb n<5||qq-zl<.003 ze cG::aV ZH aC.g)*.000002;M div=1+2*(gm%2!=0)Yw cK=cG::ha(aC,div,2,gm zV;J cG::bg(out,aC,cK,(div==1?96:150),1.,cd?(div==1?110.:180.):0.,cd,qq);}

qc b4{qw M iW=6 YJ cq{M i zu j zu k zu e6 zu e7 YR ak zi aW g YL X qG=-1e90;}YJ i0{cq a[iW];M n zi};M iw,fg,gy,fK,dI,fs,fu,c8;Yo iP,cD,rej;X eo,aF;ql qx(i0&b,cq x){YW zK b.n,iW-1)zC b.n==iW&&x.qG<=b.a Zg.qG)J Yg(k&&x.qG>b.a[Yp].qG)b.a Zg=b.a[Yp],--k;b.a Zg=x;b.n zK iW,b.n zV;}aW qJ(YB M i,YX){J E[Zq Xo][Zq Ze]-E[Zq Xo][Zq Za];}aW qC(YB M i,YX,M w){J E[Zq[j+w-1]][Zq[i+w]]-E[Zq[i+w-1]][Zq[i+w]];}cq fX(YB qb ll*O,qb ll*P,M i,YX,M w){ll q=O[i+w-1]-O Xo,r=O[j+w-1]-O XF,p=P[i+w-1]-P Xo,s=P[j+w-1]-P XF ZM dA=(r-q)*(P XF-P[i+w-1])+(p-s)*(O XF-O[i+w-1])+r*p-q*s;aW e=qJ(a,i,j)+qC(a,i,j,w)+qJ(a,j,i)+qC(a,j,i,w);J{i,j,w,M(r-q),M(s-p),dA,e};}qf fY(cq a,cq b){zA:{a.i,a.j})zD:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zw J qa;}pair<ll,aW>io(YB cq x,cq y){ll c=x.ak+y.ak;aW e=x.g+y.g;M L Yu={x.i,x.j},R Yu={y.i,y.j}Yw h7 Z6(M a0,M a1,M b0,M b1){J E[Zq[a1]][Zq[b1]]-E[Zq[a1]][Zq[b0]]-E[Zq[a0]][Zq[b1]]+E[Zq[a0]][Zq[b0]];}Zk p zi p<2 zg p)za q zi q<2 zg q){qb M i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.e6)*y.e7 Zj i+x.k==j)e=e+h7(i+x.Yp,L[p^1]+x.Yp,j,R[q^1]);}qt{c+=zX sign*y.e6)*x.e7 Zj j+y.k==i)e=e+h7(j+y.Yp,R[q^1]+y.Yp,i,L[p^1]);}}J{c,e};}X bR(ll t,M g,M r){J(g?log(X(g)):-60.)-t*bU-zP r;}qf eC(ag&out,YB X cw){zb n<24||zl+.009>=cw ze++iw;qb X t=zl,df=t+.70*(cw-t),fn ZH a.g),gl=zP fn,pay=fn*bU Yw L=Yj>>(),R=Yj>>zo
ll O XB P Zd YL z1{O Xr O Xo+V[Zq Za].o;P Xr P Xo+V[Zq Za].p;}qi bB Z6(aW e){J e.g-gl*e.e;}Zk w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zl>=df)Y;M l Xi r XA ZS dW Xi bn XA z2+w-1 zd i){Xv zn r Xr n-w ZC zB<w zH{zp Zq[i+j];Xv zj Xv,Xu-j);r Za zK r Za,Xp-j);dW Za zQ x);bn Za|=cX Zc;}}z2+w*2 zd i){zb(i&7)==0 Y1>=df zW M z=w>=5?1:0;zD zj i+w zZ Xv);j<=r Za zH{zb i<XK||i>r Ze||(bn Ze&dW Za).any())Y;++iP;cq q=fX(a,O,P,i,j,w);X v=bB(q.g)-pay*q.ak;Xd(qJ(a,i,j zv qx((*L)Za Zt,q);Xd(qJ(a,j,i zv qx((*L)Ze Zt,q);Xd(qC(a,i,j,w zv qx((*R)[i+w-1]Zt,q);Xd(qC(a,j,i,w zv qx((*R)[j+w-1]Zt,q);}}}X cp=a ZA,aj=cp YP Z9 gz=qa Zk k zn k<n ZV){zb(k&7)==0 Y1+.0007>=cw zW for(Yc a0:(*R)Zg)for(Yc a1:(*L)[k+1])zz a0.n zf zB<a1.n zH{cq x=a0.Xt,y=a1.X0 Zj fY(x,y))Y;++cD Yw[dA,e]=io(a,x,y);qb ll c=a.c+dA Zj c>B)Y;qb qf m0=a.c+x.ak>B||bR(a.c+x.ak,a.g+x.g.g,a.e+x.g.e)<cp YP;qb qf m1=a.c+y.ak>B||bR(a.c+y.ak,a.g+y.g.g,a.e+y.g.e)<cp YP;zG m0&&!m1)Y;qb X v=bR(c,a.g+e.g,a.e+e.e)zC v<=aj)Y;ag q=a Yw iL Z6(cq z){zz z.k zf swap(Xe[z.i+i],Xe[z.j+i]zm;iL(x);iL(y);q.qK Zn q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}ZS a2 Z9 as ZF z1{zp Xe XG Xu>i||Xp<i||(cX Zc&~a2).any()){as ZG qs;}a2 zQ x);}zG as)Y;qb M width zj x.k,y.k);fu zj fu,width);c8 zj c8,2*(x.k+y.k zv dI+=m0&&m1;fs+=a.c+x.ak>B||a.c+y.ak>B;aj=v;out=q;gz ZF}}++fg Zj gz){++gy;eo zj eo,aj-cp zm
aF+=zl-t;J gz;}}

qc ab{qw M K=5,gV=32 YJ jN{M l zu r=ZJ M dk()qb{J r-l+1 zt YJ hL{M qB zu qz zu dk zu o zu p YR c Y3 g zu e zi}YJ eD{YW zi jN s[K];}YJ gW{ll c;M g,e;}YJ cz{qb ag*bY=nullptr;M b2 XB O XB P XB G XB R Zd{}ZM C Zd YL short bn Xj Ya cl Xj YL X gl zu dA zi ql load(zN a){bY=&a;gl=zP a.g;dA=X(a.g)*bU;z1{zp Zq XD b2 Zc YH C Xr C Xo+zX O Xo)*XH;O Xr O Xo+XN;P Xr P Xo+XH Yw d=E[Zq Xo]Zc;G Xr G Xo+d.g;R Xr R Xo+d.e;}zE){fill_n(bn Zc,n+2,short(0 zv fill_n(cl Zc,n+2,short(n+1 zv Xs)bn Zc[b2 Zf]=b2 Zf;XI)cl Zc[b2 Zf]=b2 Zf;z1 bn Zc Za zj bn Zc Xo,bn Zc Za)ZL n;i>=1 XP)cl Zc Za zK cl Zc XE,cl Zc Za);}

}hL iH(M l,M r)qb{zb l>r)J YL J{bY->a[l],bY->a[r],r-l zZ O[r]-O[l-1],P[r]-P[l-1],C[r]-C[l-1]-zX O[l-1])*(P[r]-P[l-1]),G[r]-G[l],R[r]-R[l]};}qn ql g7(hL&b,qb hL&a){zG a.dk)J ZI b.dk){b=a;J;}aW d=E[b.qz][a.qB];b.c+=a.c+zX b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.dk+=a.dk;b.qz=a.qz;}X ew(ZT)qb{J E Xn.g-gl*E Xn.e;}};qn cz st;qe X fe(qb gW&w){J(w.g==0&&n>1?-60.:log(X(zk w.g,1))))-w.c*bU-zP w.e;}qf as(zN a){zb a.c>B Yl x Zd YL z1{M t=Zq XG t<1||t>n||x Zh||V Zh.l>i||V Zh.r<i ze za p:V Zh ZW)zG x[p]ze x Zh zn}zw}}qc eJ{qI Yr jN;qI Yr eD;qI Yr cz;qI Yr hL;qI Yr gW;qI Yr st;qI I=__int128_t;qw ll eA=Z1 62 YJ bH{eD t Yu;}YJ dq{bH c YL M h=-1,k=ZJ X gN=-1e99;gW gL YL}YJ D{bH c;hL T Yu Ya back YL M w Xi m zu lo Yu Ya hi Yu Ya lb XB j2 Yu{-1,-1};M md XB ml XB dg Yu XB dr Yu Zd{}ZM fc Yu Zd YL gW c0 YL I P1 XB qQ YR bK[2*N+32];I upper[2*N+32];M qv zi qf d5(qb bH&cc){c=cc;T Zi zR T ZE zR back zR m zi j2 Zi=j2 ZE=ZJ M qo zi qF char ct XB bz Zd YL M jY[Yr gV],aN[Yr gV],as Zv ZZ zI XV k<1||XV k>Yr K ze zM<XV k ZV){qi s=XV s Zg zC s.l<1||s.r>n||s.l>s.r ze zA=s.l;i<=s.r zf{zb ct Za||qo==Yr gV ze ct Xr z ZC bz Xr qo ZC jY[qo]YH aN[qo++]=z;}cz::g7(T Zt,Z0 iH(s.l,s.r)zm}M L=X4 dk+T ZE.dk;M hJ Zd YL w Zi YQ{zG ct Za){w[++m]=Zw Xt;hJ Xr m zt w[m+1]Zv ZZ){lo Zt zi hi Zt=m;}zM<qo ZV zs i=jY Zg,x=Zw Xt,z=aN Zg;
lo Zt zj lo Zt,Xu-Yp);hi Zt zK hi Zt,Xp-Yp)Zk p:Zb aO zs h=Z0 b2[p]zC ct Zo zI bz Zo>=bz Za ze}qt lo Zt zj lo Zt,hJ Zo zm za p:Zb suc zs h=Z0 b2[p]ZI ct Zo)hi Zt zK hi Zt,hJ Zo-1 zm}M O zu P zu G zu R YR cZ zi lb Zi zi z3<=m zH{zp w Ze;M l=Xu,r=Xp Zj j<l||j>r)hi Zi zK hi Zi,Yk)Zj j+L<l||j+L>r)lo ZE zj lo ZE,j);lb Ze=j+X4 dk<l||j+X4 dk>r?j:lb XF;cZ+=zX O)*XH;O+=XN;P+=XH Yw e=E[w XF]Zc;G+=e.g;R+=e.e;}zb lo Zi>hi Zi||lo ZE>hi ZE||lo Zi>hi ZE ze c0={cY+cZ+X4 c+T ZE.c+zX X4 o)*T ZE.p,Q+G+X4 g+T ZE.g,R+X4 e+T ZE.e};M so zu sp zi zB<=m zH{qb zp w Ze,y=w[j+1]zC j)so+=XN,sp+=XH Zk ZZ){Z4 t=T Zt Yw e=E Zc[t.qB]+E[t.qz]Zf-E Xn;dg Zt Ze=e.g;dr Zt Ze=e.e;fc Zt Ze=zX so)*t.p+zX t.o)*(P-sp zm qi fp=E[X4 qz][T ZE.qB]+E Xn-E[X4 qz]Zf-E Zc[T ZE.qB];md Ze=fp.g;ml Ze=fp.e;}zw}qe gW qg(M h,YW)qb{qf eq=h==k;J{c0.c+fc Zi Zo+fc ZE Zg,c0.g+dg Zi Zo+dg ZE Zg+(eq?md Zo:0),c0.e+dr Zi Zo+dr ZE Zg+(eq?ml Zo:0)};}ag jG(M h,YW)qb{ag out;M v zi zB<=m zH{za ZZ)zb(z?k:h)==j){Zy<XV k zg t){qi s=XV s Zh ZL s.l;i<=s.r zf Z5 a[++v]=Zw Xt zt zb j<m)Z5 a[++v]=w[j+1];}Z5 qK zo J out;}qe I aT(M g,ll ak,M jt)qb{J I(g)*(I(500000)*B)-I(Zw g)*(I(ak)*500000+I(jt)*B);}ql jC(){qQ=aT(c0.g-Zw g,c0.c-Zw c,c0.e-Zw e);qv zn qm(qv<m zV qv<<=1;zz qv zf zb i<lo Zi||i>hi Zi){upper[qv+i]=-(I Xh 124);bK[qv+i]=eA;}
qt{upper[qv+i]=aT(dg Zi Za,fc Zi Za,dr Zi Za);bK[qv+i]=fc Zi XD}zA=qv ZJ i XP){upper Za zj upper[i*2],upper[i*2+1]);bK Za zK bK[i*2],bK[i*2+1]zm}ZR class F>ql visit(M t,M qJ,M qC,M l,M r,I bk,ll b7,YW,F&f)qb{zb r<qJ||qC<l||upper Zh<=bk||bK Zh>b7){J;}zb qJ==qC){f(qJ,k,qg(qJ,k zv J;}M gb=(qJ+qC)>>1;visit(2*t,qJ,gb X5);visit(2*t zZ gb zZ qC X5);}ZR class F>ql search(F&&f){jC zo za k=lo ZE;k<=hi ZE ZV zs l zj lo Zi,lb Zg),r zK hi Zi,k)zC l>r)Y Zj r==k){qi g=qg(k,k)zC g.c<=B&&aT(g.g-Zw g,g.c-Zw c,g.e-Zw e)>0)f(k,k,g)Yi r;}zb l>r)Y;I bk=-(qQ+aT(dg ZE Zg,fc ZE Zg,dr ZE Zg zv ll b7=B-c0.c-fc ZE Zg;visit(1 YO qv-1 X5);}}}YJ eE{X qy zi dq aj;ql init(zN a){aj.gN=a Z7 qy=zl;}ql eZ(dq&r,qb bH&c,M h,YW,gW g,X v){zb v>r.gN+1e-13)r={c,h,k,v,g};}ql eC(qb bH&c){D d ZI d.d5(c))J;d.search([&](M h,YW,gW g zI g.c>B){J;}X v=Yr fe(g);eZ(aj,c,h,k,g,v);});}ag jb(qb dq&r)qb{zb r.h<0)J*Z0 bY;D d ZI d.d5(r.c))J*Z0 bY;ag z=d.jG(r.h,r.k)Zj z.c!=r.gL.c||z.g!=r.gL.g||z.e!=r.gL.e||!Yr as(z))J*Z0 bY;J z;}

}YJ dp{M u,v,a,b;float bR;};qe eD ip(M l,M r){eD c;c.k zn c.s Zi={l,r};J c;}ql gg(eE&u,YB M aG,zy u.init(a);Z0 load(a);qd<dp>er;er.reserve(n*50);z3<n zH for(qi p:array<pair<M,M>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}){zp j-p.qB zZ y=j+p.qE zC x<1||y>n)Y;X jF=XT(Zq[x-1],Zq[y+1])+XT(Zq Ze,Zq[j+1])-XT(Zq[x-1],Zq[j+1])-XT(Zq Ze,Zq[y+1]);X aM=log1p(zh V[Zq Ze].r-V[Zq Ze].l,V[Zq[j+1]].r-V[Zq[j+1]].l zv er.qk({x,j,j zZ y,float(jF+(p.qB+p.qE==2?20000:0)+820*aM-1450*(p.qB+p.qE))}zm z1{zp Zq XD zG(i&15)Y1 Y6)J YJ Z{float v;M dj;};Z dK[5];for(Yc t:dK)t={-1e30f,0};zM zd k zI k==i||k==Zz)Y;M eK=k-(k>=i)+1 Zj eK<Xu-1||eK>Xp zV Y;YX=Zq Zg,y=Zq[k+1];X gL=XT(j,x)+XT(x,y)-XT(j,y)+XT(Zq Xo,Zq XE)-XT(Zq Xo,x)-XT(x,Zq XE)ZM dc=zX Z0 O Zg-Z0 O Xo)*XH-zX Z0 P Zg-Z0 P Xo)*XN;gL-=Z0 dA*dc Zj gL<=dK[4].v)Y;M s=4 Yg(s&&gL>dK[s-1].v)dK[s]=dK[s-1],--s;dK[s]={float(gL),k};}for(qi z:dK)zb z.v>-1e25f zs k=z.dj;M p=Z0 bn Zc Xo,q=Z0 cl Zc XE;M im[]={k,k zZ p>k?p:0,q<=k?q:0};zD:im)zb j>=1&&j<=n&&abs(i-j)>1){M l zK i,j),r zj i,j);er.qk({l,l,r,r,z.v+float(21000.-95*zh 120,abs(i-j)))}zm}}sort(er Zp er ZP,[](qb dp&i,qb dp&j){J i.bR!=j.bR?i.bR>j.bR:array<M,4>{i.u,i.v,i.a,i.b}<array<M,4>{j.u,j.v,j.a,j.b};});qn qS az Xj;qn qS fb=0 zg fb;M aF zi for(Yc a0:er zI aF>=aG||(!(aF&7)Y1 Y6)zW zb a0.u==a0.v&&a0.a==a0.b zI az[a0.u][a0.a]==fb)Y;az[a0.u][a0.a]=fb;}
eD f=ip(a0.u,a0.v),g=ip(a0.a,a0.b);bH c{{f,g}},d{{g,f}};u.eC(c);u.eC(d)zg aF;}}

}

qc ee{qf f7(zN aq,ag&dG,X df,M ge=680){zb&aq==&dG ze dG=aq Zj zl+.008>=df||!Yr as(aq)ze eJ::eE f;eJ::gg(f,aq,ge,df);ag q=f.jb(f.aj)Zj q ZA<=aq ZA YP||!Yr as(q)ze dG=q;zw}}


#ifndef JUN_ARM
#define JUN_ARM 3
#endif
#ifndef JUN_SALT
#define JUN_SALT 1
#endif
qc dM{ag da Z9 bc ZG M gm=JUN_SALT,dd=JUN_ARM,fT,jI,fU,jJ,gX,gY,aR,cU,i5,bF;X warm,h5,h6,iN,iO,dv,gA Z9 as(zN p){zG Yr as(p)ze ag q=p;q.qK zo J q.c==p.c&&q.g==p.g&&q.e==p.e&&q.c<=B;}ql f8(zN aq,zy zb n<22||qq<zl+.45)J;da=aq;ag a=aq,b=aq,br=aq;X ts=zl Z9 A=e5(a,aq,zh qq-.3,ts+.073),qp,gm);iN=zl-ts;fT++;jI+=A Zj A&&!as(a)){bF++;A ZG}zb(dd&1)&&A){br=a;gX++;}ts=zl Z9 B0=ee::f7(br YD zh qq-.2,ts+.055),680);iO=zl-ts;fU++;jJ+=B0 Zj B0&&!as(b)){bF++;B0 ZG}zb(dd&2)&&B0){br=b;gY++;}zG equal(aq.a zZ aq.a+n zZ br.a zV){aR++;h5=A?a ZA-aq ZA:0;h6=br ZA-aq Z7 Xb=br;ad=br Z7 bc ZF}}ql fG(qf select){zG bc)J;dv=ad-da.qg Zn ad<da ZA){aj=da;ad=da ZA zg cU zC select)Xb;}qt++i5;bc ZG}}

ql fW(zy zb zl Y6)J;Xb;dM::f8(qo,qq)Yx ie zo b3::init zo zz 4096 zf{bx Xr-log(-log((i+.5)/4096. zv bx[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qy=zl,dt=ic YK;ZD aU Xq=W Xq[zq XE];M b5 zu bZ YR fj zu jD zu iK zu jv zu az zi X bW=qy Yg(qp){zb(eY&15)==0||aE-az>=250000){bW=zl;az=aE;}zb bW Y6)J;X am=(bW-qy)/(qq-qy)Zj dM::bc&&am>=.19){dM::fG(qp)Yx Zy zd t)aU[zq Zh]=W[zq Zh][zq[t+1]];}qn qf ft ZG zG ft&&am>.60&&n>=31&&qq-bW>.29){ft ZF ag q Z9 ia=b4::eC(q,aj,zh qq-.14,bW+.107 zv
#ifndef SEAM_BLOCKS_KEEP
zb ia&&q ZA>ad YP){qo=q;qX()zg b4::fK Yx zM zd k)aU[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
bW=zl zC bW Y6)J;am=(bW-qy)/(qq-qy);}dn::fV(am)zC dn::bq&&am>=dn::jj){ag current=qo;X cp=ad;hV::eC(qq);dn::final(qq);qo=ad>cp+1e-12?aj:current Yx ZD aU Xq=W Xq[zq XE];dn::bq zi bW=zl zC bW Y6)J;am=(bW-qy)/(qq-qy zm eI r YL r.ae=aZ(n zV;M jB=(el&2)?aZ(gv):3 Yv jB zg j zs d=aZ(n zV Yw w=[](YW){J W[zq Zg][zq[k+1]];}zC w(d)<w(r.ae))r.ae=d;}++eY;M lo=n,hi Y3 ca=(el&2)?i9+aZ(h4):4+aZ(14);cH eb[64];zU hN du;copy_n(zU iB,2,zU bs)Yw cM Z6(M e){zp zq[e],y=zq[e+1];M*p=&W Xn;du.c7(*p,-zU S*(1+zU bW)zm;X T=(el&1)?dt:aa*(ic*(1.-am)+.006*am);ag ig,hk=qo;X hj=qo ZA,hq=ad;X dU=-1e100;M aR zi av::fP af YL Y5 hR wait Ya d4{}Z9 bE=qa,dP=qa,jX=qa,ed=qa,contains ZG qf bG=qa,bA ZG zM<ca ZV){r.beta=(k+1==ca)?0.:iV+fN()*(iU-iV);r.ex=aa*jf*(1.-ju*am)*fN zo r.dR=Yn g*bU;zU bW=k;r.cS(wait,k+2<ca,k);r.scan Zn k&&bp&&eb[Yp].b==eb[Yp].c&&zU bs Zi&&aZ(100)<dJ){qi p=&eb[Yp]Zj bp>1){cB<1>(r,p);cB<-1>(r,p ZX zb Yd 1)cB<1>(r,p);qt cB<-1>(r,p Yb aZ(100)<et&&((Yd 1)?cB<1>(r):cB<-1>(r)))++ej zC k)hY::jp(r.ae,r.ap)Zj af.as){qI qc av zg gc;X cJ=af.aF+zk 0.,r.ap)Z9 back=cJ+dD YK<af.gZ+hY::c1(af.bm)zC dF==2)back=back&&k<=2 Zj dF==3)back=back&&am>.42 zC back){++gk;af.reverse(du);wait=d4;bE=jX;dP=ed Yi k;bG ZF r.qW=af.other;r.qu=af.bm;r.ap=af.gZ;r.qE=-1.e100 zg af.qh;}af.as ZG}zb r.ap<-1e10 zW X qA=qo Z7 M gd=du.used;zU bW=k;d4=wait;jX=bE;ed=dP;bE|=dP;cH q=r.qW;eb Zg=q;q.hb zo
cM(Xe);cM(q.b);cM(q.d)zC q.b!=q.c)cM(q.c);lo zK lo,Xe);hi zj hi,q.d);q.apply()zg d9 Yw cV Z6(M i zs&w=W Xq[zq XE];du.cu(w);aU Xq=w;};cV(Xe);cV(q.d);cV(Xe+q.d-q.c)zC q.b!=q.c)cV(Xe+q.d-q.b);qX zo r.ae=r.qu Zj(Y5 dF&1)&&k+1<ca)dP=wait.apply(q,r.ae);X val=qo Z7 b3::sample(r.ae,val)Zj val>dU){ig=qo;dU=val;aR=k ZC bA=bG;contains=bE zC bG)++av::gz;}zb av::dF&&af.qh<av::f9&&r.ap-r.qE<av::hu YK&&k+1<ca){X aF=(val-qA)*ar zC aF<r.qE-av::gw YK){af.a6=q;af.other=r.bi;af.qQ=gd;af.aF=aF;af.bm=r.aJ;af.gZ=r.qE-av::h9*r.ex*3.;af.as=qp zt zb(d9&63)==0||aE-az>=250000){bW=zl;az=aE zC bW Y6 zW}zb el&4){X au=(val-hj)*ar-zh 0,W[zq[r.ae]][zq[r.ae+1]])Zj(Y5 dF&4)&&k+1<ca)au+=wait.hp Zn au<-(f2 YK+eh*T)&&!af.as)qs zt du.iT Zn b3::qh)b3::cL(b3::qh>=ca)zg bZ Zj aR&&dU>hj+T/ar*hf[Yd 65535]){qo=ig zC dU!=hj){++b5;jD+=aR;}qt++jv Zj ad>hq){++fj zC contains)++Y5 gj zC bA)++av::em zt qt{++iK;qo=hk;}zb(el&1)&&bZ>=f1){X target=je*pow(1.-am,f0)+ev;dt=qY(dt*exp(d8*(target-X(b5)/bZ)),.004 YK,jA YK);b5=bZ zi}zb(el&8)&&qo ZA<ad-24.*T/ar){Xb;lo zi hi=n;}zb hi>lo zI(hi-lo)*12>n)qM zo qt bC(lo zZ hi)ZL lo;i<=hi zf aU Xq=W Xq[zq XE];}b3::sync(zm}qc i1{qI qc dn;M cx Xi dQ Xi d6 Xi qB Zd Xi ht[gS*8]ZM cR Xi dH,ax,eT,iS;bI by Zd YJ hX{ll qg;U qP;M aC,k;}ah[gS*2];M g8(M t,qb bI&ao zs d=t ZJ for(;;zs b=qB Zh YG,cm zi zz 8 zf cm+=__builtin_popcountll(ao.Xt&by Zl.Xt);M qh=t-1-(b-d6 Zl)+cm zC qh==d6 Zl)J b zC qh<0||qh>=d)J 0;d=qh zt
qf bg(X qq,M aG,qf aA,ll ba){++dH;a3*aw=GA,*qu=GB;a3&aq=aw Zi;aq zR M qG Xi l Xi o Xi p Xi freq Xy z1{cx Za YH o Xr aA?Xm p:Xm o;p Xr aA?Xm o:Xm p;}sort(cx zZ cx+n zZ[&](ZT){M z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});ZD{cnt Za zi bV Wa qL Wa by Wa}U bh zu cj=479811351 ZM dV=cY;op Zi YQ{zp cx XD qG Zc YH dQ Xr aA?YT Xu:Xp;l Xr aA?YT Xp:Xu;++freq[dQ Za];qL[Xv]zQ i);by[dQ Za]zQ i)ZI(i&31))aq ZW[i/32]=bh;op Xr(U(p Zc)<<32)+o Zc;dV+=zX M(bh))*p Zc;bh+=op XD cj^=cj<<13;cj^=cj>>7;cj^=cj<<17;bS Xr cj;aq Y8 zQ i);aq.qP^=bS XD}z1{zp cx XD cR Za zi z3<i zg j zs y=cx Ze zC dQ Za<=XK||(aA?cX Xn:aQ Xn))cR Za+=o Zc*p Zf-o Zf*p Zc;}dV+=cR XD Z4 qN=aA?Zb suc:Zb aO Zj qN Zs)aq.aI zQ i)Zk y:qN){YX=qG Zf ZI bV Xw ce(j)){bV Za zQ j);cl Ze[cnt Ze++]=i zt freq Za+=freq Xo;d6 Xr i-freq Za Yv 8 zH{qL Xw X0|=qL Xo.X0;by Xw X0|=by Xo.X0 zt zb dV>ba ze za t=n;t Yi t)za d zi d zd d)qB Zh YG=d6 Zh<=d?t:qB[t+1]YG;ZB)XR(i<=n?op Za:0 zm M qh=1,sz=8 Yg(sz<8*aG)sz*=2;aL Zi.dc=dV;zJ zI zL M eB YR di=ba;qV(ht YO sz*qH(M zv qi gJ Z6(){++iS Yh(ah,ah+aG,ah+eB,[](qb hX&a,qb hX&b){J a.qg==b.qg?a.qP<b.qP:a.qg<b.qg;});di=ah[aG].qg;eB=aG;qV(ht YO sz*qH(M zv zB<eB zg j zs u=ah Ze.qP&(sz-1)Yg(X8)u=(u zV&(sz-1);X8=j+1 zt Zk g zi g<qh zg g){zG(g&63)&&zL Yc z=aw[g];M b=g8(t,z Y8)zg ax;zz 8 zf{
U qT=z.aI.Xt&qL Zh.Xt&by Zl.Xt Yg(qT zs k=i Y0(qT);qT&=qT-1 zg eT;U a=qA(z,k)ZM bv=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32)-cR Zg ZM v=aL[g].dc+bv zC v>di)Y;U qP=z.qP^bS Zg;M u=qP&(sz-1)Yg(X8){Yc cp=ah[X8-1]zC cp.qP==qP){bI x=z Y8,y=aw[cp.aC]Y8;x.g9(k);y.g9(cp.k);zG memcmp(&x,&y,qH x)zW}u=(u zV&(sz-1 zm zG X8){X8=++eB;ah[eB-1]={v,qP,g,k};}YC v<ah[X8-1].qg)ah[X8-1]={v,qP,g,k}zC eB==aG*2)gJ(zm}}zG eB ze zb eB>aG)gJ zo qh=eB Yv eB zH{qi u=ah Ze;YW=u.k;cD Zh Ze=(u.aC<<9)|k;aL Ze.dc=u.qg;Yc y=qu Ze;y=aw[u.aC];y.qP=u.qP;y Y8.g9(k);y.aI.g9(k)Zk d zi d<cnt Zg zg d){M v=cl Zg YG ZI y Y8.aY(bV[v]))y.aI zQ v zm za d=(k>>5)ZC d<=n/32 zg d)y ZW YG-=op Zg;}swap(aw,qu zm ag q=qo ZL n,h zi i XP zs z=cD Za Zo;Xe[aA?YT i:i]=cx[z&511];h=z>>9;}q.qK Zn q.c!=aL Zi.dc||q.c>ba ze qf a2 Xy z1{zp Xe Za ZI x||x>n||a2 Zc||Xu>i||Xp<i ze Xs)zG a2 Zf ze a2 Zc ZF}qo=q;qX zo zw}ql find(zy za aG:{128,1024,4096})za r zi r<2 zg r){zb ai||zl Y6)J;bg(qq,aG,r,aG==128?an.c:B zm}}qc i3{qI qc dn Z9 iu(Z3 p,M*qA,M*bP,X qq,ag&res){qw M Q=11;M n0=p zx,q zu l[Q]=Ya a[Q]Xi o[Q]X9 cr X9 aD X9 c9 Zd[Q]zR U bN[Q],ho zn{qI qc ez;z2<=n0;i++){aN Xr hH Xr bJ Za zi zD=i ZC j<=n0 Y7)zb aQ[Yq[p Xo]][Yq[p XF]])target Za[bJ Za++]=j;}zA=n0;i XP)++az,cI(i);z2<=n0;i++)zb aN Za)hH[aN Za]YH z2<=n0;i++)zG aN Za zI q==Q ze zD YH j;j=hH Ze zs y=Yq[p XF];
o[q][l[q]+1]=o[q][l[q]]+Xl o;a[q][l[q]++]=y;}q++zt M qB X9 dV Xi high XA zM<n0;k++){zb k)cr Zg=cr[Yp]+(p Zg!=p[Yp]zV zC k&&cr Zg!=cr[Yp])qB[cr Zg]=k;aD[cr Zg]=k;zp Yq[p Zg];dV Zc zi high X7 n0 ZJ qm(dV Zc<n0&&!b8[dV Zc].ce(x))dV Zc++Yg(high Zc>=0&&!b8[high Zc].ce(x))high Zc--;}zb q<2 Yl m=cr[n0-1],D zu iX[Q][Q];ZN){bN Xr ho zC ho>(~U(0))/(Xv zV ze ho*=Xv ZC zB<i Y7)iX Xk=D,D+=(Xv zV*(XK zV Zk k:p)Xa<Xv;y++)zb cX[Yq Zg][Xt Zf])c9[Yq Zg]Xr y ZC}qb ll eA=Z1 60 Zj zX D)*(m zV>1300000||m>12||zX n0 zV*D>4500000 Yl qQ[Q],span zi ZN)qQ Xr span,span+=Xv ZC Z2 d((m zV*D),f((m zV*D),ak(m*span*q),mu(ak.qv(zv ll hx Xy qi b2 Z6(M b,M i,M s,YX){J((b*span+qQ Za+s)*q+j zm Yw db Z6(YW,M i,M s,YX,M t zs y=Xt[s];Yc x=V Zf Z9 fail=c9 Zf Ze>t||zk{s+t,dV Zf,qB[cr Zg]})>zh{s+t+n0-Xv-XK,high Zf,k});J 4000000000LL*fail+zX o Za[s]+qA Zg+(q-1)*o Ze Zh)*x.p+zX bP Zg)*x.o;}Zk b zi b<m;b++){M v=aD Zl;M gp=bP[v]-bP[v+1],go=qA[v+1]-qA[v];ZN){ll x Zv z zn z<=Xv;z++){Yc u=V[Xt[z-1]];x+=zX gp)*u.o-zX go)*u.p Yv q Y7)zb i!=j)ak[b2(b,i,z,j)]=-x zt}M bq=m?20:0 Zk it zi it<=bq;it++){fill(d Zp d ZP,eA);fill(f Zp f ZP,eA);fill(mu Zp mu ZP,eA);z2<q;i++)zB<i Y7 zs w=XK zZ h=iX Xk;d[h+D*m+Xv*w+XK]=f Zo Zv b=m;b>=0;b--)za s=Xv;s>=0;s--)za t=XK;t>=0;t--zs r=h+D*b+s*w+t,k=aD Zl ZM&v=d[r]Zj b<m)v=d[r+D]+ak[XZ]+ak[b2(b,j,t,i)]zC s<Xv)v zK v,d[r+w]+db(k Yy,t zv
zb t<XK)v zK v,d[r+1]+db(k,j,t,i,s)Yb it<bq)za b zi b<m;b++)ZQ<=Xv;s++)Zy<=XK;t++){M r=h+D*b+s*w+t,k=aD Zl,u=XZ,v=b2(b,j,t,i)zC s<Xv)f[r+w]zK f[r+w],f[r]+db(k Yy,t YA t<XK)f[r+1]zK f[r+1],f[r]+db(k,j,t,i,s zv ll z=f[r]+ak Zm+ak[v];f[r+D]zK f[r+D],z);z+=d[r+D]-d Zo;mu Zm zK mu Zm,z);mu[v]zK mu[v],z Yb zL}za b=m ZJ b>=0;b--zs dB=aD Zl ZC Z2 u(span),cv((q zV*(dB zV,eA),hv(cv);ZN)ZQ<=Xv;s++){zB<q Y7)zb j!=i)u[qQ Za+s]-=ak[XZ];}M W=dB ZC cv Zi=hv[q*W]zi zM<q;k++)Xa<=dB;y++zs a=k*W+y,z=(q-k)*W+y zC cv Yt!=eA)ZQ<=zh l Zg,dB-y);s++)cv[a+W+s]zK cv[a+W+s],cv Yt+u[qQ Zg+s])zC hv Zt!=eA)ZQ<=zh l[q-1-k],dB-y);s++)hv[z-W+s]zK hv[z-W+s],hv Zt+u[qQ[q-1-k]+s]zm hx Zl=hx[b+1]+cv[q*W+dB]zC it==bq)Y;ZN)ZQ<=Xv;s++){ll h=eA Zk v zi v+s<=dB;v++)zb cv[i*W+v]!=eA&&hv[(i zV*W+dB-s-v]!=eA)h zK h,cv[i*W+v]+hv[(i zV*W+dB-s-v])zC h==eA)Y ZM hF=h+u[qQ Za+s]-cv[q*W+dB]Yv q Y7)zb i!=j)hF+=mu[XZ]Yv q Y7)zb i!=j){YW=XZ ZM z=(hF/q-mu Zg)/(m zV;ak Zg+=z zC abs(ak Zg)>(Z1 45)ze}}}}Z2().swap(f);Z2().swap(d);Z2 i6((n0 zV*D);z2<q;i++)zB<i Y7){M w=XK zZ h=iX Xk Zk k=n0 ZJ k>=0;k--zs b=cr Zg,jh=aD Zl==k&&b<m Zk s=Xv;s>=0;s--)za t=XK;t>=0;t--zs r=h+D*k+s*w+t Yw get Z6(ZT){J i6[D*(k zV+h+x*w+y]+(jh?ak[b2(b,i,x,j)]+ak[b2(b,j,y,i)]:0LL zm ZM z=get(s,t)Zj k==s+t+n0-Xv-XK)z+=4000000000000LL;
zb s<Xv&&b8 Zg.ce(Xt[s])&&c9[Xt[s]]Ze<=t)z zK z,get(s zZ t)+db(k Yy,t YA t<XK&&b8 Zg.ce(X0 Zh)&&c9[X0 Zh]Za<=s)z zK z,get(s,t zV+db(k,j,t,i,s zv i6[r]=z zt zb zL}qj hU{ll aF;U key;M qz,aC;};qd<hU>bX={{0 YO 0,-1}};M ht zK n0+2,19);zT index(YY ht);qd<pair<ll,M>>cN={{0,0}};M eB zi qm(!cN Zs){pop_heap(cN Zp cN.qq(zv qi[f,g]=cN.back zo cN.pop_back Zn bX[g].qz<0)Y;bX[g].qz=~bX[g].qz ZI(++eB&255)&&zL hU qo=bX[g];M x[Q],k zu fn zi ZN)x Xr Yn key/bN Za%(Xv zV,k+=x Za,fn+=o Za[x Za]zC k==n0){res=an Yg(k)res.a[p[--k]]=~bX[g].qz,g=bX[g].aC;zw}ZN)zb x Za<Xv){M y=Xt[x Za]ZI b8 Zg.ce(y))Y Z9 ok ZF zB<q Y7)zb x Ze<c9 Zf Ze)ok ZG zG ok)Y;U key=Yn key+bN XD M h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yg(XW&&bX[XW].key!=key)h=(h zV&((YY ht)-1)ZM dA=Yn aF+zX fn+qA Zg)*Xl p+zX bP Zg)*Xl o ZI XW zI bX zx>=200000){J qa;}XW=bX.qv zo bX.qk({Z1 60,key YO 0}zm M id=XW;Yc u=bX[id]zC u.qz<0||u.aF<=dA)Y;u={dA,key,y,g};M z0=k+1==n0?m:cr[k+1],h0=D*(k zV ZM ih=dA*(q-1)+hx[z0]zg x Za Zk z zn z<q;z++)zB<z Y7)ih+=i6[h0+iX Zt Ze+x Zt*(XK zV+x Ze]Yi x Za Zj cN zx>=450000 ze cN Zx(-ih,id);push_heap(cN Zp cN ZP zm}J qa;}ll ax,eT;M iq,f3 Z9 jk(Z3 p,X qq zs m=p.qv Zn m<=1)zw M qG Xi qA Xi bP Xi lo Xi hi XA bI all;z1 qG[Yq Za]YH zA:p)all zQ Yq Za);U qP zu random=37499816439ULL Yv m zH{zp Yq X1,l=Xu,r=Xp;bV Zc zR Xs)zb YV(y))bV Zc zQ y);qt l zj l,qG Zf zV;
XI)zG YV(y))r zK r,qG Zf-1);lo X7 l;hi X7 r Zk t zi t<m zg t)zb l<=p Zh&&p Zh<=r)b8 Zh zQ x)YI<<13 YI>>7 YI<<17;bS X7 random;qP^=random;}M o zu w YQ zG YV(Yq Za))w+=V[Yq Za].p ZL 1,t=0 zc{zp Yq Za Zj YV(x)){qA Zh=o;bP[t++]=w;}qt o+=XN,w-=XH;}ag q zC iu(p,qA,bP,qq,q))goto gh;{bI jR Xy za z:p zs y=Yq Zt Zk h:p){zp Yq Zo Zj y==x||hi Zc>hi Zf||cX Xn||cX Zf Zc)Y Z9 ok=qp Zk a:V Zf Zu)zb YV(a)&&!aQ Zc Yt&&lo Yt<=hi Zc){ok ZG qs;}zG ok)Y;M a=Xl o-XN,b=XH-Xl p ZM d=zX Xl o)*XH-zX XN)*Xl p zC a<0||b<0 zI d<=0||m>96)Y Zk t zn t<=n&&d>=0 zg t)zb t!=x&&t!=y zs g2=YV(t)?lo Zh:qG Zh,cy=YV(t)?hi Zh:qG Zh Zj cy>zk lo Zc,lo Zf)&&g2<hi Zc)d+=zh 0LL,zX a)*V Zh.p+zX b)*V Zh.o zm}zb d>0||(d==0&&x<y))jR Zf zQ x Yb zL}qj cz{bI ao;U h;M bl ZM val;};qd<cz>a,b;qd<qF>qU;qn M ea[YY 17];M qy XA a.assign(1,cz{all,qP YO 0});qU ZU Zy<m zg t){qy Zh=qU.qv Zn qy Zh>12000000 ze qV(ea YO qH ea);b ZU zB<(M)a zx zH{zG(++ax&63)&&zL Yc u=X0;bI aI Zk z zi z<8 zg z){U f=u Y8.a Zt&b8 Zh.a Zt Yg(f zs y=z Y0(f);f&=f ZJ zG u Y8.aY(bV Zf))aI zQ y zm}za z zi z<8 zg z){U f=aI.a Zt Yg(f){M y=z Y0(f);f&=f-1 zC aI.aY(jR Zf))Y zg eT ZM qg=u.val+zX u.bl+qA Zh)*Xl p+zX bP Zh)*Xl o;bI ao=u Y8;ao.g9(y);U h=u.h^bS Zf;M id=h&131071 Yg(ea[id]){Yc v=b[ea[id]-1]zC h==v.h&&!memcmp(&v Y8,&ao,qH ao)zW
id=(id zV&131071;}zG ea[id]zI b zx==65536 ze b.qk({ao,h,u.bl+Xl o,Z1 61});ea[id]=b.qv zo qU.qk(0 zm YW=ea[id]-1 zC qg<b Zg.val)b Zg.val=qg,qU[qy Zh+k]=(j<<9)|y zt}zb b Zs ze a.swap(b zm q=an ZL m-1,k zi i>=0 XP){qF h=qU[qy Za+k];Xe X2=h&511;k=h>>9 zt gh:q.qK zo M a2 Xy z1{zp Xe XG x<1||x>n||a2 Zc||Xu>i||Xp<i ze Xs)zG a2 Zf ze a2 Zc zn}zb q.c<an.c){qo=q;qX(zm zw}ql eC(zy qd<qd<M>>bb(1);z1 bb Zi.qk(i)Yg(!bb Zs Y1<qq){qi p=qW(bb.back(zv bb.pop_back zo M m=p zx,a zu b zu aj zi zz m zf{M lo=n,hi zi zD YH j<m zH{Yc v=V[Yq X1];lo zK lo,v.l);hi zj hi,v.r)Zj i&&lo<=p Xo)qs zC j+1<m&&hi>=p[j+1])Y;M d zK j+1-i,m-Yk+i)zC d>aj)aj=d,a=i,b=j+1 zt zb aj){bb Zx(p.qD()+a,p.qD()+b);p.erase(p.qD()+a,p.qD()+b);bb.qk(qW(p)ZX{++iq Yv m zH b8 Ze zR f3+=jk(p,qq zm}}}qc i4{M f4 zi qf bv(ZT){J Xp<Xl l||(aQ Zc&cX Zf).any(zm ql eC(){zE){f4+=erase_if(Zb suc,[&](M y){J bv(x,y zm);erase_if(Zb aO,[&](M y){J bv(y,x zm zm}}qc SP{qj be{M O,P;zT v;};M jq,jx,fC,hn Z9 qA(qb be&a,qb be&b){J zX a.P)*b.O>zX b.P)*a.O;}qd<qd<M>>b9(ZS ao,qf g6){qd<qd<M>>z Yg(ao.any()){size_t x=ao._Find_first zo ao.qM(x);z Zx(1,x);Yc v=z.back zo for(size_t i zi i<v zx zf{M u=v Za Yw qT=cX Zm|aQ Zm;qT=(g6?qT:~qT)&ao;ao^=qT;for(size_t y=qT._Find_first zo y<N;y=qT._Find_next(y))v.qk(y);}}J z;}

qf iz(Z3 v,qd<be>&out,zy M n=v.qv Zn n>14 Yl aX=YY n;zT O(aX),P(aX),js(aX),hJ(aX);Z2 val(aX);M qT Xy zz n zf zB<n zH zb cX[v Za][v Ze])qT Za|=YY j Zk m zn m<aX zg m Y9 zr m),r=m^(YY j);O[m]=O[r]+V[v Ze].o;P[m]=P[r]+V[v Ze].p;js[m]=js[r]|qT Ze;}za fM=aX ZJ fM;){zb zL M aS Zv m=fM;m;m=(m-1)&fM)zG(js[m]&fM&~m)){zG aS||zX P[m])*O[aS]>zX P[aS])*O[m]||(zX P[m])*O[aS]==zX P[aS])*O[m]&&zO(qF)m)<zO(qF)aS)))aS=m;}zG aS ze za m zn m<=aS zg m)zb(m&~aS)==0){ll w=Z1 62;M dd=-1 Zk x=m;x;x&=x-1 Y9 zr x)zC qT Ze&m)Y;M q=m^(YY j)ZM z=val[q]+zX V[v Ze].o)*P[q]zC z<w){w=z;dd=j zt val[m]=w;hJ[m]=dd;}be a{O[aS],P[aS],{}}Zk m=aS;m;Y9 hJ[m]zC j<0 ze a.v.qk(v Ze);m^=YY j;}Z5 qk(qW(a zv fM^=aS;}++hn;zw}qf bg(Z3 ep,qd<be>&out,zy zb zL++fC zC ep zx==1){zp ep Zi;Z5 qk({XN,XH,{x}});zw}ZS qT Zk x:ep)qT zQ x)Yw z=b9(qT,qp)Z9 cf=z zx>1;zG cf){z=b9(qT,qa)zC z zx==1)J iz(ep,out,qq);sort(z Zp z ZP,[](Z3 a,Z3 b){J aQ[a.front()][b.front()];})zg jx;}qt++jq;for(Z4 v:z){qd<be>p ZI bg(v,p,qq)ze for(Yc j:p){Z5 qk(qW(j zv qm(!cf&&out zx>=2&&qA(Z5 back(),out[out zx-2])){be b=qW(Z5 back(zv Z5 pop_back zo Yc a=Z5 back zo a.O+=b.O;a.P+=b.P;a.v.insert(a.v ZP,b.v Zp b.v.qq(zv}}}zb cf)stable_sort(out Zp out ZP,qA);zw}qf jl(ag&q,zy zE)zb Xu>1+(M)cX Zc.qh()||Xp<n-(M)aQ Zc.qh()ze X6;qd<be>eW;zG bg(z,eW,qq)Yl p zu at Xy for(Z4 b:eW)za x:b.v){at X7++p;Xe[p]=x;}
zb p!=n ze zE zI at Zc<Xu||at Zc>Xp ze XI)zb at Zc>=at Zf ze}q.qK zo zw}ql br(zI n<20)J;ag z zC jl(z,zl+.028)&&z.c<=B){qo=z;qX(zm}}

M main(){read zo an.c=Z1 62;construct(0.)zC n>1){zz 65536 zf hf Xr log((i+.5)/65536.);zz 8&&(!ai||i<2)zf construct(fN()*.25)ZI ai)SP::br zo zG ai){dL::fZ zo construct(0.,qp);zG ai){qo=an;gP(bO*.8 zm zG ai)hQ::aH(bO*.81)ZI ai)i3::eC(bO*.26);zG ai)i1::find(bO*.68 zm qo=an Yx zG ai)eN(zl,bO,qp)Zj ai Y1+.002<bO){i4::eC zo Xb Yx il(Q+n*85000.);X fr=.09;fk zo X bW=zl;eN(bW,bW+(bO-bW)*fr,qa);fW(bO);dM::fG(qa zm}Yc res=ai?aj:an;

z1 printf("%d%c",res.Xt," \n"[i==n]zm
