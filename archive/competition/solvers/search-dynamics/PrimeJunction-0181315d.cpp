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
#define Zt .suc
#define Zu zh za
#define Zv st.bV->
#define Zw za t zh t
#define Zx i-1
#define Zy .qg()
#define Zz zC<=n/8 zH za k zn k<256 zg k zs i=j*8+zr k
#define ZA zB=0 zc
#define ZB [1]
#define ZC +1;
#define ZD zj 1,
#define ZE zD!
#define ZF -1;
#define ZG fill(bU+l,bU+p zZ dj)
#define ZH ;zB=
#define ZI zz q;i++
#define ZJ [z]
#define ZK =qp;
#define ZL =qa;
#define ZM <-zU S/2
#define ZN ;ll
#define ZO .qq()
#define ZP za s zh s
#define ZQ template<
#define ZR bitset<N>
#define ZS M x,M y
#define ZT .clear zo
#define ZU zg k
#define ZV .aP
#define ZW zm qt
#define ZX zX po
#define ZY z zh z<2 zg z
#define ZZ st.
#define Z0 1LL<<
#define Z1 .emplace_back
#define Z2 qd<ll>
#define Z3 qb zT&
#define Z4 qb qi&
#define Z5 out.
#define Z6 =[&]
#define Z7 .qg zo
#define Z8 {},
#define Z9 zm zb
#define Ya qi&
#define Yb i+1
#define Yc dZ()&
#define Yd beta*zk-250000,zi
#define Ye D>0?
#define Yf ;qm
#define Yg ;nth_element
#define Yh ;--
#define Yi make_unique<array<array<iV,2>,N
#define Yj j-1
#define Yk ;qf
#define Yl ze M
#define Ym u.b=u.
#define Yn qo.
#define Yo long long
#define Yp k-1
#define Yq an.a
#define Yr ab::
#define Ys aF zK aF,
#define Yt [a]
#define Yu [2]
#define Yv ;zC<
#define Yw ;qi
#define Yx ;qL zo
#define Yy ,i,s,j
#define Yz ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define YA zv zb
#define YB zQ a,
#define YC qt zb
#define YD ,b,
#define YE (M i)
#define YF a7<qa>(ae,ae+t,ae+u);qt za u
#define YG [d]
#define YH =i;
#define YI ;random^=random
#define YJ ;qj
#define YK *aa
#define YL {};
#define YM z2 zd j
#define YN <=qq zg
#define YO ,0,
#define YP +1.e-13
#define YQ zh zA
#define YR zh ll
#define YS p[a+1]
#define YT n+1-
#define YU bI>0?
#define YV all.ca
#define YW M k
#define YX M j
#define YY 1<<
#define YZ *p=zq
#define Y0 *64+qr
#define Y1 &&zl
#define Y2 +=100.*(exp(ad)-exp(cl))/
#define Y3 zh M
#define Y4 qe M
#define Y5 bQ::
#define Y6 >=qq
#define Y7 .ao
#define Y8 zs j=
#define Y9 za y zh y
#define Xa qo=aj
#define Xb qe ql
#define Xc q.qG=v-bx
#define Xd q.a
#define Xe f.qW.
#define Xf ev*jitter
#define Xg (1)<<
#line 16 "PrimeJunction-pass1.cpp"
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
#define qK release
#define qL reset
#define qM prev
#define qN weak
#define qO assess
#define qP hash
#define qQ memcpy
#define qR uint32_t
#define qS mask
#define qT trace
#define qU base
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
#define zh =0;
#define zi min(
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
#define zz za i zh i<
#define zA za i=1 zc
#define zB za i
#define zC za j zh j
#define zD ;zb
#define zE za j
#define zF za x zn x zd x
#define zG zb!
#define zH zg j)
#define zI ){zb
#define zJ za t zn t zd t
#define zK =zi
#define zL zl>=qq ze
#define zM za k zh k
#define zN __builtin_popcount(
#define zO .000002*
#define zP .set(
#define zQ qb ag&
#define zR ={};
#define zS za y:V
#define zT qd<M>
#define zU ac::
#define zV +1)
#define zW )qs;
#define zX ll(
#define zY k,M h,M b,M e
#define zZ +1,
#define z1 zB zn i
#define z2 zE zn j
#line 16 "PrimeJunction-short.cpp"
qI qc std;qI ll=Yo;qw M N=508;X bL=4.52;qe X zl{J clock()*(1./CLOCKS_PER_SEC zm qc hP{char eW[YY 16];zp 0,y zh Y4 qu(zI x>=y){x zh y=(M)fread(eW,1,qH eW,stdin)ZE y)J 0;}J eW[x++];}ll read(qf f=qa zs c=qu zo qm(c<=32&&c)c=qu zo ll a zh qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qu(Z9 f zs k=1000;a*=k zD c=='.'){c=qu zo qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qu(zm}}J a zt uint64_t bp=14536031621304249141ULL;qe qR dZ(){bp^=bp<<7;bp^=bp>>9;J(qR)bp;}Y4 aX(M n){J M((uint64_t(dZ())*n)>>32 zm qe X fL(){J(dZ()+.5)*0x1p-32;}qj aU{M g,e;};qe aU operator+(aU a,aU b){J{a.g+b.g,a.e+b.e};}qe aU operator-(aU a,aU b){J{a.g-b.g,a.e-b.e};}qj eG{M l,r,o,p;zT aP,suc;};M n,m ZN B,cV;X bR;eG V Zd;M Q;aU E Zd Zd;M cu Zd,nt;ZR cU Zd,aR Zd;M dl Zd YJ ag{M a Zd zR ll c Y3 g zu e zh ql qO(){c=cV;g=Q;e YR o YQ{zp a Za;c+=o*Zb p;o+=Zb o;aU s=E[a[Zx]]Zc;g+=s.g;e+=s.e zt X qg()qb{J(g==0&&n>1?-60.:log((X)zk g,1)))-c*bR-zO e zt qo,aj,an;X ad=-1e60 Yk ai ZL ql read(){qI hP::read;n Zr ll L Zr B Zr bR=1./B;zA{Q+=read(1);eG&h=V Za;h.o Zr h.p Zr cV+=L*h.p+read()*h.o;}zA YM)E Za Ze.g=read(1);zA YM)E Za Ze.e=read(1);m Zr z1<=m zf{M u=read(),v Zr V Zm Zt.qk(v);V[v]ZV.qk(u zm M cnt Zd;zA{V Za.l Zr V Za.r Zr zG(cnt Za=(M)V Za ZV zx))cu[nt++]YH}zz n zf{zp cu Za;Zb l zj Zb l,1+(M)cU Zc.qh(zv zS Zc Zt){V Zf.l zj V Zf.l,Zb l zV;cU Zf|=cU Zc;cU Zf Zc=qp ZE--cnt Zf)cu[nt++]=y zt
zB=n ZF i>=0 Yh i){zp cu Za;Zb r zK Zb r,n-(M)aR Zc.qh(zv zS Zc ZV){V Zf.r zK V Zf.r,Zb r-1);aR Zf|=aR Zc;aR Zf Zc ZK}++dl[Zb r]zt ql qX(){zb Yn c<an.c)an=qo zD Yn c<=B){X v=Yn qg Zn v>ad){ai ZK aj=qo;ad=v zt}qc dK{qj jF{M u,dY ZN fg;}YJ Cut{qd<jF>eL[N+2];M fl[N+2],bX[N+2],q[N+2];qn qw M S zu T=N;ql eK(ZS,ll aF){eL Zc.qk({y,M(eL Zf zx),aF});eL Zf.qk({x,M(eL Zc zx)-1,0}zm qf bfs(){qV(fl YO qH fl);fl Zi zn q Zi Y3 h zu t zn qm(h<t){zp q[h++];for(Ya a:eL Zc)zb a.fg>0&&!fl[a.u])fl[a.u]=fl Zc zZ q[t++]=a.u;}J fl[T];}ll push(M x,ll aF){zb x==T)J aF Zk&k=bX Zc;k<(M)eL Zc zx ZU){jF&a=eL Zc Zg zD a.fg>0&&fl[a.u]==fl Zc zV{ll z=push(a.u,zi aF,a.fg YA z>0){a.fg-=z;eL[a.u][a.dY].fg+=z;J z zt}fl Zc zh J 0;}ql eB(){qm(bfs()){qV(bX YO qH bX)Yf(push(S,Z0 60)>0){}}}};Cut gF;M c4 Zd,cT;X pr Zd;ql fF(Z3 s){ll O zu P=0 zg cT Zk x:s)O+=Zb o,P+=Zb p,c4 Zc=cT,gF.eL Zc.clear Zn s zx>1){gF.eL Zi ZT gF.eL Zd ZT za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gF.eK(0,x,z);YC z<0)gF.eK(x,N,-z);zS Zc ZV)zb c4 Zf==cT)gF.eK(x,y,Z0 58 zm gF.eB zo zT a,b Zk x:s)(gF.fl Zc?a:b).qk(x);zG a Zs&&!b Zs){fF(a);fF(b);J zt X f=5.*P/(O+5.*P)Zk x:s)pr Zc=f;}ql fX(){zT all(n);iota(all Zp all ZO,1);fF(all zm}qf ju(M l,M r,zy YW=r-l+1 zD k<2||k>20 Yl id Zd=Z8 pr[21]=Z8 ok[21]zR M a[21];zz k zf{zp zq[l+i];a Za=x;id Zc=YY i;}zz k zf{zp a Za;zS Zc ZV)pr Za|=id Zf Yv k zH zb l+j>=Zb l&&l+j<=Zb r)ok Ze|=YY i;}
qb M L=YY k;qw ll gE=Z0 61;qn ll f[YY 20];qn M gd[YY 20];qn qF char f4[YY 20];fill(f zZ f+L,gE);f Zi zh gd Zi Zu s zh s<L-1 zg s)zb f[s]!=gE zI(s&8191)==0 Y1>qq Yl v=ok[zN s)]&~s Yf(v Y8 zr v);v&=v-1 zD pr Ze&~s)Y;M t=s|(YY j);eG&h=V[a Ze]ZN g=f[s]+zX gd[s])*h.p zD g<f Zh){f Zh=g;gd Zh=gd[s]+h.o;f4 Zh=j zt}zb f[L-1]==gE Yl z=L ZF zB=r;i>=l Yh i Y8 f4 ZJ;z^=YY j;zq Za=a Ze;}zw}ql gN(X qq zs ho zu l zn z1<=n Y1<qq zf{ho zj ho,V[zq Za].r)Zj ho==i){ju(l,i,qq);l=Yb zt Yn qO zo qX(zm qc bc{qI Bits=ZR;qI U=uint64_t YJ Lot{U free[8]Z8 aJ Y3 qu Zd,qM Zd,high zu a2 zu qG zh ql open(){qu Zi zn zJ){qu Zh=t ZC qM Zh=t ZF M q=t>>6;free[q]|=U Xg(t&63);aJ|=U Xg q;}qM[n+1]=n;}ql put(M x){M q=x>>6;U aA=free[q]&(~U(0)<<(x&63 zv zG aA){U qS=aJ&(~U(0)<<(q+1 zv zG qS){high=n ZC J;}q=qr(qS);aA=free[q];}YX=q Y0(aA);free[q]^=aA&-aA ZE free[q])aJ^=U Xg q;high zj high,j)zD j<=a2){--qG zD j==a2)a2=qM Ze;}qu[qM Ze]=qu Ze;qM[qu Ze]=qM Ze;}M qy(M d zI d<=0)J 1 Yf(qG<d)++qG,a2=qu[a2]Yf(qG>d)--qG,a2=qM[a2];J a2+1 zt;Bits bA(qb M*eo,YW zI k<1||k>n)J YL M l=1,r=YT k;Bits io,aP,dG;zz k zf{zp eo Za zD io Zc||aP Zc)J YL l zj l,Zb l-i);r zK r,Zb r-i)zD l>r)J YL io zP x);aP|=cU Zc;dG|=aR Zc;}aP&=~io;dG&=~io zD(aP&dG).any())J YL M bj Zd Z8 link Zd YL zA zG io Za zI aP Za)l zj l,V Za.l zV zD dG Za)r zK r,V Za.r-k);M d=aP Za?1:V Za.r;link Za=bj YG;bj YG YH}zb l>r)J YL Lot p;p.open zo M m zu delta Zd{}Zk b zn b zd b){
zE=bj Zl;j;j=link Ze){p.put(dG Ze?n+1:V Ze.l)zg m;}M h=b-k+1 ZE m||p.high<h)Y;
#line 77 "PrimeJunction-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zh t<=r zg t){v+=delta Zh ZE v&&t>=l)ans zP t zm J ans zt qc hM{qw M K=20;qI U=qF;M qJ Zd,qC Zd,cQ Zd Zd,bv Zd[K],bl Zd[K],aC Zd,cZ Zd ZN av,eS,cG;M width Yk gr(zy zA{zG(i&31)Y1>qq ze qi bA=bc::bA(&i,1)zD bA.none()Yl a=1,b=n Yf(!bA Yt)++a Yf(!bA Zl)--b;qJ Za=a;qC Za=b;}fill(dl,dl+n zZ 0);zA{V Za.l=qJ Za;V Za.r=qC Za zg dl[qC Za];}zw}ll d9[K]Yu[1024];qe ll at(M s,M c,YX){J cQ[bv[s][c]][bv[s]Ze];}qf bf(zy width Y3 id Zd=Z8 qU Zd=Z8 used zh fill(aC,aC+n zZ 0);fill(cZ,cZ+n zZ 0);zJ){zF)zb Zb l==t zs h=zr~U(used YA h==K){width=K ZC J qa;}width zj width,h zV;id Zc=h;used|=YY h;zE=t;j<=Zb r zH bv Ze Zo=x;cZ[Zb r]|=YY h;}aC Zh=used;used^=cZ Zh;}zb zl>qq||!width ze ll lower=cV;zA z2<i zH{M u=V Za.o*V Ze.p,v=V Ze.o*V Za.p;M aj=(aR Za Ze||V Za.r<=V Ze.l)?u:(aR Ze Za||V Ze.r<=V Za.l)?v:zi u,v);lower+=aj;cQ Za Ze zj 0,u-aj);cQ Ze Za zj 0,v-aj Z9 lower>B ze qb M qv=YY width,aA=width/2,lo=YY aA,hi=qv>>aA;M cy[K+1]=Z8 bg zu f1 zh zT key(qv)Yv qv zH key Ze=cy[zN j)]++;zJ){f1+=zN cZ Zh);qU Zh=bg;bg+=cy[t-f1];}zb zl>qq ze qw ll gE=Z0 61;qd<qF char>dR(bg);Z2 ak[]={Z2(qv,gE),Z2(qv,gE)};zT aJ Yu;ak Zi Zi=lower;aJ Zi.qk(0);zJ zI zl>qq Yl a=(t-1)&1,b=1-a;aJ Zl ZT ll constant[K]Zk h zh h<width zg h)zb aC Zh>>h&1){zp bv Zh Zo,q zh zS Zc ZV)zb V Zf.r>=t)q|=YY id Zf;bl Zh Zo=q ZN z zh YM)zb V Ze.r>=t)z+=cQ Zc Ze;constant Zo=z;z2<lo zH d9 Zo Zi Ze=d9 Zo Zi[j&(Yj)]+at(t,h,zr j zv
z2<hi zH d9 Zo ZB Ze=d9 Zo ZB[j&(Yj)]+at(t,h,aA+zr j)zm za s:aJ Yt){zG(++av&8191)Y1>qq ze ll qg=ak Yt[s];ak Yt[s]=gE;M ah=aC Zh&~s,cO=ah&cZ Zh zD cO zI cO&(cO-1))Y;ah=cO;}qm(ah){M h=zr ah);ah&=ah-1 zD bl Zh Zo&~s)Y;M qu=(s|(YY h))&~cZ Zh zg eS ZN v=qg+constant Zo-d9 Zo Zi[s&(lo-1)]-d9 Zo ZB[s>>aA]zD v>B){++cG;Y;}zb v>=ak Zl[qu])Y Zj ak Zl[qu]==gE)aJ Zl.qk(qu);ak Zl[qu]=v;dR[qU Zh+key[qu]]=h zt zb aJ Zl Zs ze}ag q=qo;M s zh zB=n;i Yh i zs h=dR[qU Za+key[s]];Xd Za=bv Za Zo;s=(s|cZ Za)^(YY h zm q.qO Zn s||q.c!=ak[n&1]Zi||q.c>B Yl qG Zd zR zA{zp Xd Za ZE x||x>n||qG Zc||Zb l>i||Zb r<i ze zS Zc ZV)zG qG Zf ze qG Zc YH}qo=q;qX zo zw}ql aG(zy zG gr(qq))J;qo=an;gN(qq)ZE ai)bf(qq zm}X a5 Zd;ql construct(X bO,qf iso=qa zs cnt Zd,rem Zd zR X iT Zd ZN O Zd,P Zd ZH n ZF i>=0 Yh i){zp cu Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aP.qv zo Ya s=Zb suc Zj s zx>1)sort(s Zp s ZO,[&](M i,YX){J O Za*P Ze<O Ze*P Za;})Zk y:s)zb V Zf ZV zx==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a5 Zc=iT Zc=5.*P Zc/(O Zc+5.*P Zc)+bO*(fL()-.5)zD iso)iT Zc=dK::pr Zc+bO*(fL()-.5);rem Zc=dl Zc;}zJ zs ax=t,q zh qm(ax<n&&(q+=rem[ax])<ax-t zV++ax;X key=-1.e80;M x zh YM)zG cnt Ze&&V Ze.l<=t&&V Ze.r<=ax&&iT Ze>key){x=j;key=iT Ze;}
#line 118 "PrimeJunction-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
M ix Zd,po Zd,pp Zd,bu Zd,a6 Zd;M sl Zd,sr Zd;aU cL Zd;M gO Zd;Y4 le(M x){M v=bu Zc zD v)J v;v=Zb l;zS Zc ZV)v zj v,ix Zf zV;J bu Zc=v;}Y4 ri(M x){M v=a6 Zc zD v)J v;v=Zb r;zS Zc Zt)v zK v,ix Zf-1);J a6 Zc=v;}Xb bz(M l,M r,qf qL=qa zs*a=zq ZH l;i<=r zf{zp a Za;eG&h=V Zc;ix Zc YH po Za=po[Zx]+h.o;pp Za=pp[Zx]+h.p;sl Za=i-h.l;sr Za=h.r-i;cL[Zx]=E[a[Zx]]Zc;zG qL){za u:h ZV)a6 Zm Zu u:h Zt)bu Zm zh}}cL[r]=E[a[r]][a[r+1]];}ql qL(){qV(bu YO qH bu);qV(a6 YO qH a6);bz(1,n,qp zm qe qf shift(M b,M c,M d){zG d)zw M*z=d>0?sr:sl;M h=abs(d);zE=b ZC j<=c zH zb z Ze<h ze zw}qe qf jQ(M a,M b,M d){zb b==a zV J ri(zq Zl)>=d ZH b;i>a Yh i zI sr Za<d-b ze zE:V[zq Za]Zt)zb ix Ze>b&&ix Ze<=d ze}zw}qe qf dY(M a,M c,M d){zb c+1==d)J le(zq YG)<=a ZC zB=c ZC i<=d zf{zb sl Za<c-a ze zE:V[zq Za]ZV)zb ix Ze>a&&ix Ze<=c ze}zw}qj cD{M a YD c,d ZN dc;aU dx;qe qf ok()qb{zb b==c zI b-a<=d-c)J jQ(a YD d)&&shift(c,d,a-b);J dY(a,c,d)&&shift(a YD d-c zm J jQ(a YD d)&&dY(a,c,d)&&shift(b,c,d-c-(b-a)zm Xb g9(zs YZ zD b==c){dx=E[p Yt][p[b+1]]+E[p Zl][p[d+1]]+E[p YG][YS]-cL Yt-cL Zl-cL YG;dc=ZX YG-po Zl)*(pp Zl-pp Yt)-ZX Zl-po Yt)*(pp YG-pp Zl ZW{dx=E[p Yt][p[c+1]]+E[p YG][p[b+1]]+E[p[c]][YS]+E[p Zl][p[d+1]]-cL Yt-cL Zl-cL[c]-cL YG;dc=ZX YG-po Zl)*(pp Zl-pp Yt)-ZX Zl-po Yt)*(pp YG-pp Zl)+ZX YG-po[c])*(pp[c]-pp Zl)-ZX[c]-po Zl)*(pp YG-pp[c]zm}Xb apply(zs YZ;zp b-a,y=c-b,z=d-c;
zG y zI x<=z){qQ(gO,p+a zZ x*4);memmove(p+a zZ p+b zZ z*4);qQ(p+a+z zZ gO,x*4 ZW{qQ(gO,p+b zZ z*4);memmove(p+a+z zZ p+a zZ x*4);qQ(p+a zZ gO,z*4 zm}YC x==z){z1<=x zf swap(p[a+i],p[c+i]ZW{qQ(gO,p+a zZ x*4);qQ(gO+x,p+c zZ z*4);memmove(p+a+z zZ p+b zZ y*4);qQ(p+a zZ gO+x,z*4);qQ(p+c+z-x zZ gO,x*4 zm Yn g+=dx.g;Yn e+=dx.e;Yn c+=dc zD y&&x==z){M u=po Zl,v=pp Zl;bz(a zZ b);u=po Zl-u;v=pp Zl-v Zk k=b ZC k<=c ZU){po Zg+=u;pp Zg+=v;}bz(c zZ d);}qt bz(a zZ d zm};X aa zn M gs Zd,hD Zd Zd;ql ie(X aq){X s zu s2 Y3 qh YQ{qi h Z6(YX){J E Za Ze.g-aq*zO E Za Ze.e;};M t zh YM)zb i!=j&&!cU Za Ze&&V Za.l+1<=V Ze.r&&V Ze.l<=V Za.r zV{zb aR Za Ze&&(aR Za&cU Ze).any())Y;hD Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qh;}sort(hD Za,hD Za+t,[&](ZS){J h(x)>h(y zm);gs Za=t;}zb qh)aa zj 50.,sqrt(zk 0.,s2/qh-(s/qh)*(s/qh)))zm Y4 cY(M h zs t=Yc 7 Zj t<2)J h zD t<5)J zi h,12)zD t==5)J zi h,4);J 1+aX(h zm Y4 length(){J 1+zr(Yc 0x3fff)|0x4000 zm qe qf gn(cD&u,M cq){M i=1+aX(n),x=zq Za zD cq<4){qf i3=Yc 1;M h=i3?ri(x)-i:i-le(x)zD h<1 Yl j=1+aX(cY(h YA i3){u.a=Zx;Ym c YH u.d=i+j;}qt{u.a=i-j ZF Ym c=Zx;u.d YH}zb cq>=2&&j>1){zb i3)u.c=u.d ZF qt Ym a+1 zt YC cq<8 zI i==n Yl j=Yb+aX(cY(n-i zv u.a=Zx;u.d=j Zj cq<6 zI Yc 1)u.c=u.b zK i+length()-1,Yj);qt Ym c zj i,j-length()ZW{M l=length(),r=(Yc 1)?l:length Zn l+r>j-Yb ze Ym a+l;u.c=u.d-r zt qt{YW=gs Zc ZE k Yl v=hD Zc[aX(zi k,8+aX(48)))];YX=ix[v]zD Yb==j ze
M t=length Zn Yb<j zI Yc 1){u.a YH Ym c=j ZF u.d zK n,j+t-1 ZW{u.a zj 0,i-t);Ym c YH u.d=Yj zt qt{u.a=j ZF u.d YH Ym c=(Yc 1)?zi Zx,j+t-1):zk j,i-t zm}zw}ll iL zu ib zu fO zh X hd[65536];ql eM(X qy,X cs,qf ak){zG(cs>qy))J;X dS=ak?2.5e8:aa*.65;X fJ=ak?4e4:aa*.038 Zk hW zh zg hW){X f=(zl-qy)/(cs-qy)ZE(f<1.)zW X T=dS*pow(fJ/dS,f);zM<4096 ZU){cD v zg iL ZE gn(v,aX(ak?8:12))||!v.ok())Y zg ib;v.g9 zo zG ak&&Yn c+v.dc>B)Y;X e7=ak?-X(v.dc):v.dx.g-zk Yn g,1000)*(zO v.dx.e+v.dc*bR)Zj e7<0&&e7<T*hd[Yc 65535])Y;v.apply()zg fO;qX Zn ak&&ai)J zt}alignas(64)M W Zd Zd,aS Zd;X aq;qc hS{M lo Zd,hi Zd,k0 Zd,delta Zd Zd ZN y0 Zd Zd;ql load(){za x zn x<=n;x++zs a zu b YR z zh z1<=n;i++)zb i!=x zs c=V Za.o*Zb p,d=Zb o*V Za.p Zj cU Zc Za||V Za.r<=Zb l){++a;}qt zG aR Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=zk 0,d-c zm}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zK a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yt=z Zk t zh t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zt ll i2(ZS){M a zj lo Zc,lo Zf-1),b zK hi Zc,hi Zf-1)zD a>b)J Z0 55 Yf(a<b zs t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZC qt b=t;}M d=aR Zc Zf||Zb r<=V Zf.l?0:zk 0,Zb o*V Zf.p-V Zf.o*Zb p);J max<ll>(d,y0 Zc Yt+y0 Zf[a+1]-d zm}M wk Zd Zd;ql h7(){aq zj Yn g,1);M u Zd=Z8 v Zd zR qn qf good Zd Zd;zF)Zw<gs Zc zg t)good Zc[hD Zc Zh]=qp Zk x zh x zd x)Y9 zd y)W Zc Zf=E Zc Zf.g-lround(zO aq*E Zc Zf.e);hS::load zo
za x zn x<=n;x++)zC<gs Zc;j++zs y=hD Zc Ze;wk Zc Zf=lround(zi aa*.47,hS::i2(x,y)*(aq*bR*.22)zv W Zc Zf-=wk Zc Zf;}za it zh it<3 zg it){zF zs a Zd,t Zu y zn y zd y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zs h zK 3,(t-1)/5)Yg(a,a+h,a+t,greater<M>(zv u Zc=a Zo zt za y zn y zd y zs a Zd,t zh zF)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zs h zK 3,(t-1)/5)Yg(a,a+h,a+t,greater<M>(zv v Zf=a Zo zt}u Zi=-accumulate(v zZ v+n zZ 0)/n;v Zi=-accumulate(u zZ u+n zZ 0)/n Zk x zh x zd x)Y9 zd y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float bO[8192];qe X jitter(){qR u=dZ(),j=u&4095 zD j==4095)j=4096+((u>>12)&4095);J bO Ze;}Yo eX,d8,imps,aD;M d6[11]Zd,f8=760,fH=97,i8 zn

ql fj(){za h zh h<=10 zg h)zF)d6 Zo Zc=h==10?n:zi n,2+M(f8*(.22+h*.17)/x)zm M dM=1,fP=645,aI zu eO=5;X eP=.16,gY=.395 ZN eN zu eQ zu eR zh qj Arm{M floor Zd,qu Zd,f9 Zd,ok Zd;}fQ,gZ;qc bQ{M dD=7,span=99,capacity=3;X bK=.85,cN=.10,dB=0.,a8=.95 ZN e9,fx,jb,f0,gh YJ hN{M qh zu x[3],y[3];M bX(YX=0)qb{J j>=qh?-1:ix[x Ze];}M dw(YX=0)qb{J j>=qh?0:zk 0,-W[x Ze][y Ze]zm X hm()qb{qi v Z6 YE{J qY(dw(i)-cN YK,0.,a8 YK zm;J bK*v(0 zm qf apply(qb cD&q,M&p zs*a=zq;M r[7],m zu qM=ZF qi key Z6(YX){J aS[a Ze];};zz qh zf{M z=ix[x Za]zD a[z+1]==y Za){++jb;r[m++]=z zD qM<0)qM=z;}qt++f0;}qf aN=qM>=0&&key(qM)+dB YK<zi 0,key(p YA aN){++fx;p=qM;}r[m++]=Xd;r[m++]=q.d;r[m++]=Xd+q.d-q.b zD q.b!=q.c)r[m++]=Xd+q.d-q.c;qh zh zz m zf{M z=r Za,v=key(z)zD z==p||v>=-cN YK)Y;YX=qh zD j==capacity&&aS[x[Yj]]<=v)Y Zj j==capacity)--j;qt++qh Yf(j&&aS[x[Yj]]>v){x Ze=x[Yj];y Ze=y[Yj]Yh j;}x Ze=a ZJ;y Ze=a[z+1]zg e9;}J aN zt;}qc ac{qw M S=YY 23;M bT,iv Yu={51,51},bq Yu;X hv Yu={.30,.08};Y4 code(M x){J(S/2-x)>>23;}Y4 jI YE{J i!=bT;}Y4 ic(M&a,M&b,M&c,M&d,M m zs r=code(m),aC=jI(r)ZE bq[aC])J-1 Zj m==a)a+=r*S;YC m==b)b+=r*S;YC m==c)c+=r*S;qt d+=r*S;J aC;}qj hL{M*where,qA;}YJ hJ{hL a[512];M used zh ql c4(M&x,M d){a[used++]={&x,x};x+=d;}ql iO(M b=0){qm(used>b){qi[p,v]=a[--used];*p=v zt ql dG(M&x zI x<-S/2 zs r=code(x),k=jI(r);c4(x,r*S);c4(bq Zg,-1 zm}};}qj eH{M f[3],g[3],hj;X bt=0.,br=0.,dU,aF Yk au;ql cP(qb Y5 hN&wait,qf jz,YW=0){
hj=wait.qh;zz 3 zf{f Za=wait.bX(i);g Za zK 250000,wait.dw(i)zm au=(Y5 dD&2)&&(Y5 span<0?hj||k<-1-Y5 span:k<Y5 span);br=jz?Y5 bK:0.;dU=Y5 cN YK;aF=Y5 a8 YK;bt=beta*zk g Zi+br*qY(g ZB-dU,0.,aF),br*aF)+.01;}qe X eK(M a,M b,M c,M d,ZS,M z,M t=0 zs qM Yu=Z8 s zh zz hj&&s<2 zf{M h=f Za zD h!=a&&h!=b&&h!=c&&h!=d)qM[s++]=g Za;}YX zK x,y),k zK z,t),l zj j,k),m zK zk x,y),zk z,t zv M ii=qY(-zi j,k)YO 250000),jz=qY(-zi l,m)YO 250000);M p zj{jz,zi qM Zi,ii),qM ZB});J beta*(zk 0,qM Zi-ii)+br*qY(p-dU,0.,aF)zm M ae;X beta,ev,dQ;X ap,qE;cD qW,bh;M qu,aH;Xb gG(X h,M a,M b,M c,M d,M nx){zb h>ap){qE=ap;bh=qW;aH=qu;ap=h;qW.a=a;qW.b=b;qW.c=c;qW.d=d;qu=nx;}qt{qE=h;bh.a=a;bh.b=b;bh.c=c;bh.d=d;aH=nx zt ZQ qf reverse>Xb a7(M a,M b,M d){++aD;M YZ;zp W[p Yt][p[b+1]],y=W[p Zl][p[d+1]],z=W[p YG][YS];M qN zK x,zi y,z)),aE=-1 zD qN ZM){M jE zh aE=zU ic(x,y,z,jE,qN);qN zK x,zi y,z YA aE<0||qN ZM)J;}ll dc=ZX YG-po Zl)*(pp Zl-pp Yt)-ZX Zl-po Yt)*(pp YG-pp Zl)zD Yn c+dc>B)J;X h=x+y+z-aS[p Yt]-aS[p Zl]-aS[p YG]-Yd 0,qN))-dQ*dc+Xf Zn aE>=0)h-=zU hv[aE]YK zD au&&h>qE-bt)h+=eK(a YD b,d,x,y,z)Zj h>qE)gG(h,a YD b,d,qN==x?a:qN==y?d:a+d-b zm ZQ qf reverse>Xb e8(M i,YX){++aD;M YZ;zp W[p[Zx]][p Ze],y=W[p Ze][p[Yb]];M z=W[p[Yj]][p Za],t=W[p Za][p[j+1]];M qN zK zi x,y),zi z,t)),aE=-1 zD qN ZM){aE=zU ic(x,y,z,t,qN);qN zK zi x,y),zi z,t YA aE<0||qN ZM)J;}
ll dc=ZX Ze-po Za)*(pp Za-pp[Zx])-ZX Za-po[Zx])*(pp Ze-pp Za)+ZX Ze-po[Yj])*(pp[Yj]-pp Za)-ZX[Yj]-po Za)*(pp Ze-pp[Yj])zD Yn c+dc>B)J;X h=x+y+z+t-aS[p[Zx]]-aS[p Za]-aS[p[Yj]]-aS[p Ze]-Yd 0,qN))-dQ*dc+Xf Zn aE>=0)h-=zU hv[aE]YK zD au&&h>qE-bt)h+=eK(Zx,i,Yj,j,x,y,z,t)Zj h>qE)gG(h,Zx,i,Yj,j,qN==x?Zx:qN==y?i:qN==z?Yj:j zm ZQ M bI>Y4 gD(Arm&f,qb M*ax,M iH){qb zp YU ae:n-ae,qz=n-x;M YZ;M iy Zd,eU Zd,cA Zd,in Zd;M gP=n,hb=n,f9=n Zk t zn t<=qz zg t zs i=x+t,j=YU i:YT i;M a=YU i:n-i,b=ae;M jt=YU W[p Zl][YS]:W[p Yt][p[b+1]];M bj=YU W[p Yt][p[b+1]]:W[p Zl][YS];f.ok Zh=jt-(aS[p Yt]/2)>=iH;in Zh=bj-(aS[p Yt]/2)>=iH;M qJ=YU sl Ze:sr Ze,qC=YU sr Ze:sl Ze;iy Zh=gP zK gP,qC);f.floor Zh=hb zK hb,qJ);M z=qJ Zk y:(YU V[p Ze]ZV:V[p Ze]Zt)){M s=(YU ix Zf:YT ix Zf)-x zD s>0)z zK z,s-1);YC bI<0)f9 zK f9,-s zm eU Zh=z Zj bI<0)f.f9 Zh zK f9,hb zm M cu zu da=qz zZ qu=qz zZ qh Y3 b8 Zd Zk t=qz;t>=1 Yh t){f.qu Zh=qu zD f.ok Zh)qu=t;b8 Zh=da zD in Zh)da=t;}f.qu Zi=qu Zk t=qz ZF t>=1 Yh t){zb eU[t+1]<t)cA[cu++]=t ZC qm(cu&&eU[cA[cu-1]]>=t)--cu;M qq zK t+zi iy Zh,ax Zh),cu?cA[cu-1]-1:qz);qh+=qq-t zD f.ok Zh){zb bI>0)za u=t ZC u YN u)YF=t ZC u YN u)a7<qp>(ae-u,ae-t,ae ZW{zb bI>0)za u=b8 Zh;u<=qq;u=b8 Zm)YF=b8 Zh;u<=qq;u=b8 Zm)a7<qp>(ae-u,ae-t,ae zm}J qh;}Xb fe(qb M*ax zs iH=M(-aa*(eP+fL()*(gY-eP)zv
++eN ZN qA=aD;M qh=gD<1>(fQ,ax,iH);qh+=gD<-1>(gZ,ax,iH);M aF=n-ae Zk t zn t<=ae zg t){Ys gZ.f9 Zh)Yf(aF&&fQ.floor[aF]<t)--aF ZE aF zW M qq zK ax Zh,aF);qh+=qq zD gZ.ok Zh){za u zn u YN u)a7<qa>(ae-t,ae,ae+u ZW za u=fQ.qu Zi;u<=qq;u=fQ.qu Zm)a7<qa>(ae-t,ae,ae+u zm aI=(aI*15+qh)/16;eQ+=aD-qA;eR+=qh;}ql scan(){qE=ap=-1e100;qb M*ax=d6[aX(1000)<i8?10:aX(10)];qb zp ae;M YZ zD aX(100)<fH){zB ZD x);i<=zi x zZ n)zf{M l=le(p Za),r=ri(p Za);zE=l;j<=r zH{zb j<Zx zI ri(p Ze)<i)Y;e8<qp>(j,i Z9 j>Yb zI le(p Ze)>i)Y;e8<qa>(i,j zm}}}zb dM==2||(dM&&aI>=fP&&aX(100)>=eO)){fe(ax);J;}ll f4=aD;M aF=n Zk b=x ZC b<n zg b){Ys sr Zl)ZE aF zW M qq zK b+zi aF,ax[b-x]),n)Zj le(p[b+1])>x zV Y;a7<qa>(x YD b zV Zk d=b+2;d YN d zI sl YG<b-x zW qf bad ZL zE:V[p YG]ZV)zb ix Ze>x&&ix Ze<=b){bad ZK qs;}zb bad zW a7<qa>(x YD d zm}aF=n Zk b=x ZF b>0 Yh b){Ys sl[b+1])ZE aF zW M beg zj b-zi aF,ax[x-b]),0)zD ri(p Zl)<x)Y;a7<qp>(b-1 YD x)Zk a=b-2;a>=beg Yh a zI sr[a+1]<x-b zW qf bad ZL zE:V[YS]Zt)zb ix Ze>b&&ix Ze<=x){bad ZK qs;}zb bad zW a7<qp>(a YD x zm}aF=n Zk a=x ZF a>=0 Yh a){Ys sr[a+1]);zE:V[YS]Zt)zb ix Ze>x)Ys ix Ze-x-1)ZE aF zW M qq zK n,x+zi aF,ax[x-a]zv za d=x ZC d YN d zI sl YG<x-a zW a7<qa>(a,x,d zm}aI=(15*aI+M(aD-f4))/16 zt;M ck=36,es=9,db=6 ZN ei zu eh zu du Y3 bn=3,dI=100 ZN iz,iw,hp,rok;ZQ M D>qf cx(eH&f,qb cD*aG=nullptr){qb zp Ye f.ae:n-f.ae;M YZ;
qi aC=[]YE{J Ye i:YT i;}Yw node Z6 YE{J p[aC(i)];}Yw aq Z6(M i,YX){J Ye W[p Za][p[j+1]]:W[p[n-j]][p[n-Yb]];}Yw rm=[]YE{J Ye sr Za:sl[YT i];}Yw lm=[]YE{J Ye sl Za:sr[YT i];}YJ hK{M a,c,v,w;X key;};hK dA[10];M qh zh qi cu Z6(M a,M c){zG rm(a zV)J Zj Ye le(p[c+1])>a+1:ri(p[n-c])<n-a)J;M v=aq(a,c),w=aq(c,a)zD aG zs qN zK v,w)Zj qN>=-zU S/2||zU code(qN)!=zU bT||!zU bq Zi)J;qN==v?v+=zU bT*zU S:w+=zU bT*zU S zD zi v,w)ZM)J;dA[qh++]={a,c,v,w,0.};J;}zb zi v,w)ZM)J;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zi 0,zi v,w))*.83+f.Xf Zn qh==db&&key<=dA[qh-1].key)J;M dh=qh<db?qh++:qh ZF qm(dh&&dA[dh-1].key<key){dA[dh]=dA[dh-1]Yh dh;}dA[dh]={a,c,v,w,key};}zD aG){++iz;M h[]={aG->a,aG->a+aG->d-aG->b,aG->d}Yv 3 zH za k=j ZC k<3 ZU){M a=Ye h Ze:n-h Zg,c=Ye h Zg:n-h Ze zD(bn==3||x==a||x==c)&&c>=a+2&&c<n)cu(a,c zm}YC x<n){za c=x+2;c<n zg c)cu(x,c)Zk a zh a<x-1 zg a)cu(a,x zm M ml Zd,mr Zd Yk gx=qa Zk u zh u<qh zg u){++eh Yw[a,c,v,w,ignore]=dA Zm;M di=c-a,hx=a,hi=c Zk d=c ZC d<=zi n,c+ck)zg d){zb lm(d)<di zW qf bad=qa zD d>c zV za y:(Ye V[node(d)]ZV:V[node(d)]Zt)){M t=aC(ix Zf)zD t>a&&t<=c){bad ZK qs zt zb bad zW hi=d;}zb hi==c)Y;ml[c]=mr[c]=n ZH c ZF i>a Yh i){ml Za zK ml[Yb],lm(Yb zv mr Za zK mr[Yb],rm(i zV zm M dz=n;M ox=Ye po[c]-po Yt:po[n-a]-po[n-c];M px=Ye pp[c]-pp Yt:pp[n-a]-pp[n-c]Zk b=a ZC b<=zi c-1,a+ck)zg b){dz zK dz,rm(b zv zG dz zW
za y:(Ye V[node(b)]Zt:V[node(b)]ZV)zs t=aC(ix Zf)zD t<=c)hx zj hx,t Z9 hx>b)Y;M qq zK{hi,b+dz,b+di+mr Zl})Zk d zj c zZ b+di-ml Zl);d YN d zI b==a+1&&d==c zV Y;++du;hp+=aG!=nullptr;M oy=Ye po YG-po Zl:po[n-b]-po[n-d];M py=Ye pp YG-pp Zl:pp[n-b]-pp[n-d]ZN dc=D*(zX px)*oy-zX ox)*py)zD Yn c+dc>B)Y;M m=aq(b,d),t=aq(d,b);M qN zK zi v,w),zi m,t YA qN ZM)Y;X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dQ*dc-f.Yd qN,0))+f.Xf Zn aG){++rok;z-=zU hv Zi YK;}zb f.au&&z>f.ap-f.bt)z+=Ye f.eK(a YD c,d,v,w,m,t):f.eK(n-d,n-c,n-b,n-a,v,w,m,t)zD z>f.ap){f.bh=f.qW;f.aH=f.qu;f.qE=f.ap;f.ap=z;gx=qp Zj D>0){Xe a=a;Xe b=b;Xe c=c;Xe d=d;}qt{Xe a=n-d;Xe b=n-c;Xe c=n-b;Xe d=n-a;}M where=qN==v?a:qN==w?a+d-b:qN==m?d:a+d-c;f.qu=Ye where:n-where zt}}zb aG&&gx)++iw;J gx;}qc bY{X out Zd,in Zd,err YR gl zu et zh qj iX{M x,y,w;X qg;};iX fp[128];M qh zu h2=2100,qz Y3 fw Zd Zd,jJ zn X gj=.039,aY=.1,dw=.25,gK=.03;ql init(){ZA qQ(fw Za,W Za,qH W Za zm ql sample(YW,X qg){zp zq Zg,y=zq[k+1];fp[qh++]={x,y,fw Zc Zf,qg};}ql cH(qf ex){X bi=fp[qh-1].qg ZH qh ZF i>=0 Yh i){qi[x,y,w,qg]=fp Za zD Yb<qh||!ex){X gap=(bi-qg)*aq;X c1=(-w+out Zc+in Zf)zD c1>aY YK){X e=qY(gap-c1,-aa,aa)zg gl;err+=abs(e);out Zc=qY((1.-gj*gK)*out Zc+gj*e,-dw YK,dw YK);in Zf=qY((1.-gj*gK)*in Zf+gj*e,-dw YK,dw YK zm}bi zj bi,qg zm qh zh}ql sync(zI d8-qz<h2)J zg et;qz=d8;M x Zd,y Zd;ZA x Za=M(out Za),y Za=M(in Za);
ZA zC zd j)W Za Ze=fw Za Ze-x Za-y Ze;M YZ;ZA aS[p Za]=W[p Za][p[Yb]]zt qc dk{qw M gQ=4096,hO=gQ*4,gS=8192;qI U=uint64_t YJ bF{U a[8]YL ql set YE{a[i>>6]|=U Xg(i&63 zm ql g7 YE{a[i>>6]&=~(U Xg(i&63)zm qf ca YE qb{J(a[i>>6]>>(i&63))&1;}qf aW(qb bF&b)qb{U v zh zC<8 zH v|=a Ze&b.a Ze;J v!=0 zt YJ aZ{bF ao,aT;U aP[16],qP;M d,bj,gX Yk dp;}YJ eE{ll dc;X val;float qG;M qM,h5,k,qu;};aZ GA[gQ],GB[gQ];eE cd[hO],aJ[gQ];M cz Zd[gQ],aC[gS],be,a3;bF bS Zd,qK Zd,i5 Zd,b5 Zd;M ci Zd Zd,cnt Zd;U bP Zd,op Zd,table[64][256];X w Zd Zd,ef Zd,cM,g3,cJ=-1.25,fh=-.22,gamma=-.11,iu=-.016 Yk dY;M bo=7,fC zh X aK zu f3=89;X used=0.,je=.862;M cp=640,bm=120,ax=12,fu zn Y4 rk(M x){J dY&&x?YT x:x;}ll hw zu hc zu iB zu gq zu ej zu hz zh X aQ,en;ag aB;M hB Zd,gI Zd,iq Zd,gm Zd Yk de ZL X cg=.285,shift=0.,g1 Zd;ql aH(){shift=0.;zJ){zp aB.a[rk(t)],k=rk(ix Zc);hB Zh=k;gI Zg=t;iq Zg=hB[t-1];gm[hB[t-1]]=k;}gm[hB[n]]zh ZA{X v zj cM,w Za[gm Za]);g1 Za=v;shift+=cg*(v-ef Za zm}qe X dv(YW,qb bF&r){zp gm Zg;X a=k==n||r.ca(k zV?ef Zg:cM;X b=!x||r.ca(x)?g1 Zg:cM;J a+cg*(b-a zm Y4 gB(qb aZ&z,M t,YW){J z.gX+z Y7.ca(hB Zh)-(gI Zg<=t zm ql cP(zs YZ;aZ&ar=GA Zi;ar zR ar.dp ZK ar.bj zh aJ Zi={0,0.,0.f YO 0 YO-1};a3 zn X q=zO zk Yn g,1);g3 zj Yn g,1)*bR;cM=0.;U x=1399123439;ZA{qK Za zR i5 Za zR bS Za zR b5 Za zR cnt Za Y3 u=p[rk(i)];op Za=dY?(U(V Zm.o)<<32)+V Zm.p:(U(V Zm.p)<<32)+V Zm.o;x^=x<<13;x^=x>>7;x^=x<<17;bP Za=x;zC zd j){
M v=p[rk(j)];M r=dY?E[v]Zm.e:E Zm[v].e;w Za Ze=(dY?W[v]Zm:W Zm[v])+lround(zO aq*r)-q*r Zj w Za Ze>=aa*cJ||j==i zV b5 Za zP j zm ef Za=w Za[i==n?0:Yb];cM+=ef Za;}cM=cM/(n zV+fh YK;aH zo zA{M u=p[rk(i)];qb eG&h=V Zm;i5[dY?YT h.l:h.r]zP i);qK[zk dY?YT h.r:h.l,i-bm)]zP i);Z4 bl=dY?h Zt:h ZV Zj bl Zs)ar.aT zP i)Zk v:bl){YX=rk(ix[v])ZE bS Za.ca(j)){bS Za zP j);ci Ze[cnt Ze++]=i zt ar Y7 zP i);ar.qP^=bP Za;}aJ Zi.val=shift-dv(0,ar Y7)Zk t=2;t zd t)za q zh q<8 zg q)qK Zh.a[q]|=qK[t-1].a[q];U bg zh YM){zG(j&31))ar ZV[j/32]=bg;bg+=op Ze;}Zz);table Ze Zg=table Ze[k&(Yp)]+(i<=n?op Za:0 zm}qe U qA(qb aZ&g,YW zs i=k>>5,b=i*4;qF r=qF(g Y7.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g ZV Za+table Zl[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gR{X cg=.41,aF=1.25;float bi Zd Zd;ql init(){zA{zp zq[rk(i)],r=dY?YT Zb l:Zb r ZN aj Zu t=n;t>=i Yh t zI t<r&&!bS[t+1].ca(i)){aj+=zX M(op Za))*M(op[t+1]>>32)-zX M(op Za>>32))*M(op[t+1]);aj zj aj,0LL ZW aj zh bi Zh Za=float(cg*zi aF YK,g3*aj)zm}}qe X fG(qb aZ&g,M t,M qB){zb qB>t)J 0.;X q=0. ZH qB>>6;i<=(t>>6)zf{U aA=g Y7.a Za zD i==t>>6)aA&=~U(0)>>(63-(t&63 zv qm(aA){q+=bi Zh[64*i+qr(aA)];aA&=aA-1 zt J q zt qe float iM(){zb be<=cp)J-1e30f Yg(cd,cd+cp,cd+be,[](qb eE&a,qb eE&b){J a.qG>b.qG;});be=cp;J cd[cp].qG;}qf optimize(zy X cl=ad;cP zo gR::init zo aZ*au=GA,*qu=GB;
zJ zI zL be zh float df=-1e30f Zk g zh g<a3 zg g){zG(g&255)&&zL aZ&z=au[g]zg iB;M f zu al zh zz 8 zf{U aA=z Y7.a Za ZE f&&aA)f=i Y0(aA);U d=aA&i5 Zh.a Za zD d){zb al||(d&(d-1))){al=ZF qs;}al=i Y0(d zm}zb al<0)Y Zj t-f>bm zI al&&al!=f)Y;al=f;}X i7=gR::fG(z,t,f);M d=z.d+z Y7.ca(t)Yw eK Z6(YW){++hw;M nd=d-(k<=t),bd=gB(z,t,k)zD zi nd,bd)>ax)J;U a=qA(z,k)ZN e7=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32);X val=-1e100;M jr=-1 Zk h=z.bj;h>=0;h=aJ Zo.qu){++hc;X r=aJ Zo.val+w[aJ Zo.k]Zg zD r>val)val=r,jr=h;}val-=g3*e7 zD z Y7.ca(Yp))val+=(1.-cg)*(cM-ef[Yp]);M b=iq Zg zD z Y7.ca(b))val+=cg*(cM-g1 Zl)zD t==n)val+=w Zg Zi-dv(k,z Y7);X jM=de?nd+cg*(bd-nd):X(zi nd,bd zv float a5=val+i7-(k<=t?gR::bi Zh Zg:0.f)+aa*jM*(gamma+iu*jM)Zj fu&&((k==t&&z.dp)||(k==hB Zh&&!z.gX)))a5=1e30f zD a5<df)J;cd[be++]={aJ[jr].dc+e7,val,a5,jr,g,k,nd}zD be==hO)df=iM(zm zD al){zb z.aT.ca(al)&&qK Zh.ca(al))eK(al ZW{zz 8 zf{U aA=z.aT.a Za&qK Zh.a Za ZE aA)Y zD cJ>-9.){U g2 Zu h=z.bj;h>=0;h=aJ Zo.qu)g2|=b5[aJ Zo.k].a Za zD i==f/64)g2|=U Xg(f&63);aA&=g2;}qm(aA zs k=i Y0(aA);aA&=aA ZF eK(k zm}}}zG be ze iM zo gq+=be Zj t==n zW qV(aC YO qH aC);a3 Zu h zh h<be zg h){qi u=cd Zo;YW=u.k;cz Zh Zo=(u.qM<<9)+k;qb aZ&z=au[u.h5];bF r=z Y7;r.g7(k);U qP=z.qP^bP Zg;M dh=qP&(gS-1)Yf(aC[dh]){Ya cl=qu[aC[dh]-1]Zj cl.qP==qP&&!memcmp(&cl Y7,&r,qH r)zW dh=(dh zV&(gS-1 zm zG aC[dh]){aZ&y=qu[a3];aC[dh]=++a3;y=z;y.qP=qP;y Y7=r;y.gX=gB(z,t,k);
y.d=u.qu;y.bj=ZF y.dp=!y.d;y.aT.g7(k);zz cnt Zg zf{M v=ci Zg Za ZE r.aW(bS[v]))y.aT zP v zm zB=(k>>5)ZC i<=n/32 zf y ZV Za-=op Zg;}aZ&y=qu[aC[dh]-1];u.qu=y.bj;y.bj=h;u.val-=dv(k,r);aJ Zo=u;}swap(au,qu zm++ej;aQ=-1e90;M at=ZF zz be zf zb cd Za.val>aQ&&Yn c+cd Za.dc<=B)aQ=cd Za.val,at=i zD at<0 ze ag cB=qo;cB.a[rk(n)]=zq[rk(cd[at].k)]ZH n-1,h=cd[at].qM;i Yh i zs z=cz Za Zo;cB.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cB.qO Zn cB Zy>ad+1e-14){++hz;aj=cB;ad=cB Z7 en Y2(Q+100000*(n-1)zm zw}qf ce ZL ql fT(X am){zG ce&&am>=.25){aB=aj;ce=qp zt ql final(zy X qD=zl Zj qD+.004 Y6)J;Xa Yx aK=0. ZE ce)aB=qo;zA{zp zq Za;aK+=zi i-le(x),120)+zi ri(x)-i,120 zm aK*=.5/n zD aK>f3)J;X cs=qD+(qq-qD)*(aK>53?.55:.92);X ha=sqrt(480./n)*qY(sqrt((cs-qD)/.49),.25,1.1);M qU=qY(M(cp*ha),64,1800),dC zh X er=0.;zz bo zf{X a=zl,qJ=cs-a Zj qJ<.004||dC>=3 zW dY=(i+fC)&1;Xa Yx de=i>=3;cp=qU zD i>=2){cp=qY(M(qU*(.72+fL()*.93)),64,2048);bm=43+aX(137);cJ=-.95-.55*fL zo gamma=-.038-.14*fL zo fh=-.095-.215*fL zo iu=-.004-.018*fL(Z9 er>0 zI qJ<er*74 zW cp zK cp,M(zi 3000.,qJ*.82/er))zm X c4=ad ZE optimize(cs)zW X d7=(zl-a)/cp;er=er?.4*er+.6*d7:d7 zD ad>c4+1e-14)dC zh qt++dC;}used+=zl-qD zt qc hU{X qg Zd,hC;X cX(M t){J qY(.83*qg Zh,-.65 YK,.65 YK zm ql jj(M t,X qu){X y zj 0.,qu)-zk 0,-W[zq Zh][zq[t+1]]);X a=qY(y,-2. YK,2. YK);hC+=.0017*(a-hC);qg Zh+=.116*(a-hC-qg Zh zm}qc as{M dD=1,f7=5;X dB=.09,h3=.35,gu=.14,hq=.69 ZN ga,gi,gx,el;
qj fN{cD a4,other;M bk,qU,qh;X aE,gX Yk aw;ql reverse(zU hJ&ds){ds.iO(qU);M a=a4.a,b=a4.b,c=a4.c,d=a4.d;cD m{a,a+d-c,a+d-b,d YO{}};m.g9 zo m.apply zo zB:{a YD c,d})aS[zq Za]=W[zq Za][zq[Yb]]Yh bY::qh zt;}M ek=7;X h6=.275,ja=.067,iQ=.94;X i9=.47,jv=.59,eu=.024,f0=.32;X fY=1.,jp=.50,iP=1.012,eg=2.3,d7=.8;M i4=9,hX=43,fZ=40,gt=3;qc ey{qw M K=4;M aL Zd,aY Zd,ay,hE Zd,target Zd Zd,bG Zd;M q,ct[K]Zd,qv[K]Yk cE YE{zM<bG Za ZU Y8 target Za Zg zD aY Ze==ay)Y;zG aL Ze){aL Ze YH J qp zt zM<bG Za ZU Y8 target Za Zg zD aY Ze==ay)Y;aY Ze=ay zD cE(aL Ze)){aL Ze YH J qp zt J qa;}qf gz(qf){zA{aL Za=hE Za=bG Za zh zE=i ZC j zd j){zp zq Za,y=zq Ze zD aR Zc Zf||Zb r<=V Zf.l)target Za[bG Za++]=j zt zB=n;i Yh i){++ay;cE(i zm q YQ zb aL Za)hE[aL Za]YH qt++q Zj q>K||q<2 ze q YQ zG aL Za){qv[q]zh zE YH j;j=hE Ze)ct[q][++qv[q]]=zq Ze zg q;}J qp zt qc hR{qI fM=qF char;qw X dj=-1e90;qw M aF=80000000;M d[4],x[4]Zd,ch Zd,r Zd,O[4]Zd,P[4]Zd,lo[4]Zd,hi[4]Zd;M gA[4][4]Zd,qy[4]Zd,cH[4]Zd,beg Zd,L Zd,H Zd;M jK Zd Zd,cu Zd Zd,ay Zd Zd,fy Zd,qJ[4][4]Zd,qC[4][4]Zd YJ jG{M r zu m zu c zh unique_ptr<X[]>eW;unique_ptr<M[]>ee;unique_ptr<fM[]>qT;ql reserve(M a,M b,M t){zb r<a)eW.qL(),eW.qL(new X[r=a])zD m<b)ee.qL(),ee.qL(new M[m=b])Zj c<t)qT.qL(),qT.qL(new fM[c=t]zm}dN;X a Zd Zd,b Zd Zd,z Zd Zd,w Zd Zd,co;M hH,av,iA,used;qe X dy(M i,YW,M y){J co*(zX O Za[d Za]-O Za Zg)*V Zf.p-zX P Za[d Za]-P Za Zg)*V Zf.o zm ql d4(M dX zs id[]={0,1,2,3};
zz ey::q zf zC<i zH zb ey::qv[id Za]>ey::qv[id Ze])swap(id Za,id Ze);zz 4 zf{d Za=i<ey::q?ey::qv[id Za]:0 Zk u zn u<=d Za zg u){M y=x Za Zm=ey::ct[id Za]Zm;ch Zf YH r Zf=u;O Za Zm=O Za[u-1]+V Zf.o;P Za Zm=P Za[u-1]+V Zf.p zt zz 4 zf{za u zn u<=d Za zg u zs y=x Za Zm;lo Za Zm zj V Zf.l,lo Za[u-1]zV Yv 4 zH gA Za Ze Zm=gA Za Ze[u-1]Zk p:V Zf ZV)gA Za[ch[p]]Zm zj gA Za[ch[p]]Zm,r[p]zm hi Za[d Za]=n Zk u=d Za;u Yh u)hi Za[u-1]zK V[x Za Zm].r,hi Za Zm)ZF}M m YQ{M y=zq Za;fy Zf=i zD ch Zf)beg[++m]YH}beg[m+1]=n ZC z2<4 zg j zs k Zu u zh u<=d Ze zg u){zb u>dX)lo Ze Zm zj lo Ze Zm,fy[x Ze[u-dX]])zD u+dX<d Ze)hi Ze Zm zK hi Ze Zm,fy[x Ze[u+dX+1]]-1)Yf(k<d Zi&&gA Zi Ze[k+1]<=u)++k;qy Ze Zm=gA Ze Zi Zm;cH Ze Zm=k zt z1<4 zf z2<4 zH zb i!=j zs a zu b Zu u zh u<=d Za zg u){qm(a<=d Ze&&(hi Ze Yt<lo Za Zm||a<gA Za Ze Zm))++a Yf(b<d Ze&&lo Ze[b+1]<=hi Za Zm&&gA Ze Za[b+1]<=u)++b;qJ Za Ze Zm=a;qC Za Ze Zm=b zt M l zu h zh zB zh i<=m zf{qm(h<d Zi&&lo Zi[h+1]-h-1<=i)++h Yf(l<d Zi&&hi Zi[l]-l<i)++l;L Za zj l,beg[zk 0,i-dX)]-i);H Za zK h,beg[zi m,i+dX)+1]-1-i zm X g ZD Yn g);co=g*bR Yw ak Z6(M u,M v){J E Zm[v].g-zO g*E Zm[v].e;}Zk v zn v zd v){X qU=ak(x[ch[v]][r[v]-1],v)Zk u zh u zd u)w Zm[v]=ak(u,v)-qU;}za u zh u zd u)zM<=d Zi ZU){a Zm Zg=w[x Zi Zg]Zm;b Zm Zg=w Zm[x Zi Zg];z Zm Zg=dy(0,k,u zm}qI D2[[gnu::vector_size(16)]]=X;qI I2[[gnu::vector_size(16)]]=Yo;qe D2 load(qb X*p){D2 v;qQ(&v,p,16);J v;}qe I2 gg(qb ll*p){I2 v;qQ(&v,p,16);J v;}
Xb store(ql*p,Z4 v){qQ(p,&v,16 zm qe D2 mx(D2 x,D2 y){J x>y?x:y;}X bf(M dX,ag&out,zy av=iA=used=hH zh zG ey::gz(qa)||ey::q>4){hH=2;J dj;}d4(dX);M K=d Zi zZ A=d ZB zZ B=d Yu zZ C=d[3]zZ sz=B*C*K;dN.reserve(4*sz,A*B*C,zi aF,A*sz zv X*eW=dN.eW.get zo M*ee=dN.ee.get zo fM*qT=dN.qT.get zo qV(ay,-1,qH ay);M v[4]=Z8 c9[]={0 YO C,1}Zk&u=v ZB;u<A zg u)za v2=qJ ZB Yu Zm;v2<=qC ZB Yu Zm zg v2){v Yu=v2 Zk v3 zj qJ ZB[3]Zm,qJ Yu[3][v2]),e zK qC ZB[3]Zm,qC Yu[3][v2]);v3<=e zg v3){zG(iA++&1023)Y1 Y6){hH zn J dj;}v[3]=v3;M h=u+v2+v3;M l=L Zo,p=H Zo,id=v2*C+v3;z1<4 zf{YX=v Za;l zj l,zk qy Za Ze,lo Za Ze-h zv p zK p,zi cH Za Ze,hi Za Ze-h)Z9 l>p)Y zD av+p-l+1>aF){hH=3;J dj;}ee[u*B*C+id]=av-l;fM*ik=qT+av;av+=p-l ZC ll hF Zd;qV(hF+l YO(p-l zV*qH(ll zv X*gC=eW+id*K;M qz[]={0,x ZB Zm,x Yu[v2],x[3][v3]};z1<4 zf{X*bU=gC+i*sz ZE v Za){ZG ZE h)bU Zi zh Y;}YX=v2-(i==2),k=v3-(i==3)Zj ay Ze Zg!=u-(i==1)){ZG;Y;}M ll zj l,jK Ze Zg),rr zK p,cu Ze Zg)Zj ll>rr){ZG;Y;}fill(bU+l,bU+ll,dj);fill(bU+rr zZ bU+p zZ dj);M y=qz Za;X f Zu c zn c<i zg c)f+=dy(c,v[c],y);X d1=i==1?0:w[qz ZB]Zf,d2=i==2?0:w[qz Yu]Zf,d3=i==3?0:w[qz[3]]Zf;X*bV=gC-c9 Za*K;M k0=ll;for(;k0<rr;k0+=2 zs k=k0;D2 e0=load(bV+k)+load(a Zf+k),e1=load(bV+sz+k)+d1,e2=load(bV+2*sz+k)+d2,e3=load(bV+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bU+k,e+load(z Zf+k)+f);
store(hF+k,gg(hF+k)|(t<<(i*2))zm za k=k0;k<=rr ZU){X e0=bV Zg+a Zf Zg,e1=bV[sz+k]+d1,e2=bV[2*sz+k]+d2,e3=bV[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);M t=Yz|((e1>e0)&(p1<=p0 zv bU Zg zj p0,p1)+z Zf Zg+f;hF Zg|=t<<(i*2 zm}gC[l]=h?dj:0.;ik Zi=hF[l]Zk k=l ZC k<=p ZU){X e0=gC[Yp],e1=gC[sz+Yp]+b[qz ZB]Zg,e2=gC[2*sz+Yp]+b[qz Yu]Zg,e3=gC[3*sz+Yp]+b[qz[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ik[k-l]=hF Zg|Yz|((e1>e0)&(p1<=p0 zv gC Zg zj p0,p1 zm++used;ay[v2][v3]=u;jK[v2][v3]=l;cu[v2][v3]=p zt X aj=dj;M h=ZF zz 4 zf zb eW[(i zV*sz-1]>aj)aj=eW[(i zV*sz-1],h=i zD h<0){hH=4;J dj;}zz 4 zf v Za=d Za;out=qo Zk t=n;t Yh t zs where=ee[(v ZB*B+v Yu)*C+v[3]]+v Zi;
#line 473 "PrimeJunction-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g ZD Yn g),jl=Z5 g-Yn g-co*(Z5 c-Yn c)-g*zO(Z5 e-Yn e);J jl zt qc hR{M bm=8,dF,hz,all;X iE,d0 Yk iD(zs cA[4],c YQ{zp aj.a Za,j zh for(;j<c zg j zs z=cA Ze zD aR ZJ Zc||V ZJ.r<=Zb l zW}zb j==c zI c==4 ze cA[c++]=x zt zw}ql eB(zy X qy=zl zD qy+.01 Y6||!iD())J;Xa;zG ey::gz(qa))J;M av zn zz ey::q zf av*=ey::qv Za ZC M dX=av<(qq-qy)*25.e6?n:zi n,bm);M dC zh zz 20&&dC<2 Y1+.005<qq zf{ag out;X en=bf(dX,out,qq-.003)zD hH)qs zg dF;all+=dX==n Zj en>1.e-8&&Z5 c<=B&&out Zy>ad YP){X cl=ad;qo=out;qX()zg hz;dC zh d0 Y2(Q+100000.*(n-1)ZW{zb dX==n zW dX zK n,dX*2)zg dC zt iE=zl-qy zt qc cC{qj iU{M t zu k zu qB zu qz zu o zu p zu l zu r zu aP zu suc zh}YJ hV{M m zu bD zu em zu bC zu fB zu fI zu c3 zu jT zu interrupted zh Yo fD zu fk zu hy zh X aE zh};qn hV bJ;qn iU z Zd;qn M m,D;qn M eZ Zd,hs Zd;qn M jd Zd,dW Zd,offset Zd;qn qf bs Zd Zd;qn X ef Zd Zd,ba,c2,aM;qn qb X dj=-1e90 YJ eF{qf ok Zd Zd;X regular Yu Zd Zd,c3 Zd Zd,g2 Zd;};qn eF ji Yu;qn qd<uint64_t>bit;qn short jO Zd Zd,jP Zd Zd Yu,jN Zd Zd YJ hA{X f;M e;};qn M cw(M zY){M d=m-k ZE h)J offset Zg+e ZF M k0=offset Zg+k Zj h<k)J k0+2*((h-1)*d+b-Yp)+(e==b);J k0+2*(Yp)*d+(b-Yp)*k+(e==b?0:e);}qn ql fv(M zY,M&g,M&x){zG h zI e==k)g=x zh qt g=e,x=k;}YC h==k zI e==b)g=x zh qt g=e,x=b;}qt{g=h;x=(e==k?b:k zm}qn ql qT(M zY,M g,M x,M cl){zG g){jO Zg[e]=cl;J;}zb g+1==k zI x==k)jN Zg[e]=cl;qt jP Zg Zc[e!=k]=cl;J;}
M i=cw(k,h YD e);Ya v=bit[i>>6];qb qi q=uint64_t Xg(i&63)Zj cl==x)v|=q;qt v&=~q;}qn M gv(M zY,M g,M x){zG g)J jO Zg[e]Zj g+1==k)J x==k?jN Zg[e]:jP Zg Zc[e!=k];M i=cw(k,h YD e);J((bit[i>>6]>>(i&63))&1)?x:k ZF}qn ql define(YB Z3 cG){m Y3 beg zn za qq:cG){zb qq<beg||qq>n)Y;M i=++m;z Za zR z Za.t=beg;z Za.k=qq-beg ZC z Za.qB=Zq[beg];z Za.qz=Zq[qq];z Za.l zn z Za.r=n-z Za.k ZC z Za Zt=n ZC zE=beg;j<=qq zH{zp Zq Ze;z Za.o+=Zb o;z Za.p+=Zb p;jd Zc YH dW Zc=j;z Za.l zj z Za.l,Zb l-(j-beg zv z Za.r zK z Za.r,Zb r-(j-beg zv}eZ Za=qq;hs Za=hs[Zx]+z Za.o;beg=qq ZC}z Zi zR qV(bs YO qH bs);zF zs i=jd Zc;zS Zc Zt Y8 jd Zf zD i!=j){bs Za Ze ZK z Ze ZV zj z Ze ZV,i);z Za Zt zK z Za Zt,j);}}}zB zh i<=m zf z2<=m zH{aU e=E[z Za.qz][z Ze.qB];ef Za Ze=e.g-ba*e.e;}offset ZB Zu k zn k<=m ZU)offset[k+1]=offset Zg+k+(3*k-2)*(m-k);bit.resize((offset[m+1]+63)/64);bJ.m=m;}qn zT g8(YB M div,M gM,M ft){zb div<=1){zT z(n);iota(z Zp z ZO,1);J z;}zT f0 Zj gM==0 zs i ZD zi div,div-ft%div zv for(;i<n;i+=div)f0.qk(i);f0.qk(n);J f0;}qd<pair<X,M>>w;z1<n zf{qi e=E[Zq Za][Zq[Yb]];qF u=qR(i zV*2654435761u^(qR(Zq Za)*0x589965cdu+qR(ft)*0x90c4b9bdu);u^=u>>15;u*=0x85ebca6bu;u^=u>>13;X bO=ft?(.000000000232830644*X(u)-.5)*24000.:0.;w Z1(e.g-ba*e.e+bO,i);}sort(w Zp w ZO,[](qi x,qi y){J x.qB!=y.qB?x.qB>y.qB:x.qE<y.qE;});M qJ Zd,qC Zd,lo Zd,hi Zd Yk fn Zd zR zA{qJ Za=qC Za YH zp Zq Za;lo Za=Zb l;hi Za=Zb r;}
M a3=n,jh=2*div ZC for(qi[_,i]:w){zb a3<=(n+div-1)/div zW M l=qJ Za,r=qC[Yb]zD r-l+1>jh)Y;M he zj lo[l],lo[Yb]-(Yb-l)),hf zK hi[l],hi[Yb]-(Yb-l YA he>hf||gM>1&&hf-he<zi 9,div+2))Y;fn Za ZK--a3;qC[l]=r;qJ[r]=l;lo[l]=he;hi[l]=hf;}zA zG fn Za)f0.qk(i);J f0;}qn hA eT(qb eF&p,M zY){M t=k ZF zG h){zG t)J{ef Zi[e],0};hA q{dj,-1};zE ZD t-D);j<=t zH{X v=p.g2 Ze+ef Ze[e]zD v>q.f){q={v,j}zt J q;}zb h<zk 1,t-D zV||h>t||b<=t||b>zi m,t+D)||!p.ok Zo Zl)J{dj,-1}Zj h<t){X a=p.regular Zi Zo Zl+ef Zh[e],f=p.regular ZB Zo Zl+ef Zl[e];J a>=f?hA{a,t}:hA{f,b};}hA q{p.c3 Zl Zi+ef Zl[e],b};zE ZD t-D);j<t zH{X v=p.c3 Zl Ze+ef Ze[e]zD v>q.f)q={v,j};}J q;}qn X b3(qb eF&p,M zY,M g,M x,M L,M Op,X cX){zb L-z[e].k+1<z[e].l||L-z[e].k+1>z[e].r)J dj;hA v=eT(p,k,g,x,e)zD v.f<-1e80)J dj;qT(k,h YD e,g,x,v.e)zg bJ.hy;J v.f-c2*(Op-z[e].o)*z[e].p+cX;}qn ql ia(YW){Z4 p=ji[(Yp)&1];Ya q=ji[k&1];M hi zK m,k+D),lo ZD k-D zV;qb M sz=eZ Zg,o=hs Zg Zk e ZD k-D);e<=k zg e){q.g2[e]=b3(p,k YO 0,e,e==k?0:e,e==k?0:k,sz,o,0. zm za h=lo;h<=k zg h){Z4 A=z Zo Zk b=k ZC b<=hi zg b){Z4 Z=z Zl;M L=sz-A.k+Z.k,Op=o-A.o+Z.o Yk aw=A Zt>k&&Z ZV<=k&&!bs Zo Zl&&A.r>=L+1&&Z.l+Z.Yp<=L;q.ok Zo Zl=aw ZE aw)Y zg bJ.fD Zj h<k){q.regular Zi Zo Zl=b3(p,k,h YD k,h YD L,Op,aM);q.regular ZB Zo Zl=b3(p,k,h YD b,h,k,L,Op,aM);bJ.fk+=2;}qt{q.c3 Zl Zi=b3(p,k,h YD b YO 0,L,Op,aM)Zk e ZD k-D);e<k zg e)q.c3 Zl[e]=b3(p,k,h YD e,e YD L,Op,aM);bJ.fk+=1+k-zk 1,k-D);}}}}
qn qf cR(ag&q,YB YW,M qz){M seq Zd,h zu b zu e=qz;M i=k;for(;i>0 Yh i){zb e<1||e>m ze seq Za=e;M g,x;fv(i,h YD e,g,x);YX=gv(i,h YD e,g,x);h=g;b=x;e=j;}zb h||b||e ze for(i=k ZC i<=m zf seq Za YH q=a;M di zu aY Zd zR z1<=m zf{M t=seq Za zD t<1||t>m||aY Zh ze aY Zh zn za s=z Zh.t;s<z Zh.t+z Zh.k zg s)Xd[++di]=Zq[s];}zb di!=n Yl at Zd zR for(i=1 zc{zp Xd Za zD at Zc||Zb l>i||Zb r<i ze zE:Zb aP)zG at Ze ze at Zc YH}q.qO zo zw}qn qf bf(ag&out,YB Z3 cG,M bm,X dy,X cX,M b9,zy X qy=zl;bJ zR ba ZD a.g)*.000002;c2 ZD a.g)*bR*dy;aM=cX Zj cG Zs||cG.back()!=n ze define(a,cG);D zK m,zk 1,bm zv M qz Zu k zn k<=m ZU){zb k>1 Y1 Y6){bJ.interrupted zn qs;}ia(k);qz=k;}bJ.bD=qz;X qg=b9?-1e85:a Zy+1e-13 Yk h4=qa Zk e ZD qz-D);e<=qz zg e){zb ji[qz&1].g2[e]<-1e80)Y zg bJ.em;ag q ZE cR(q,a,qz,e)){++bJ.fB;Y;}++bJ.bC zD q.c>B||q Zy<=qg)Y Zj b9 zs c5 zu fz zh zF)zb Xd Zc!=Zq Zc){++c5;fz zj fz,abs(x-dW[Xd Zc])Z9 c5<zi 5,n-1)||fz<zi zk 3,n/35),n-1))Y;}qg=q Z7 out=q;h4 ZK}bJ.fI=h4;bJ.aE=zl-qy;J h4;}}qe qf e4(ag&out,zQ aB,X qq,qf b9=qp,M gk=0){zb n<5||qq-zl<.003 ze cC::ba ZD aB.g)*.000002;M div=1+2*(gk%2!=0)Yw cG=cC::g8(aB,div,2,gk zV;J cC::bf(out,aB,cG,(div==1?96:150),1.,b9?(div==1?110.:180.):0.,b9,qq);}

qc bZ{qw M iR=6 YJ cm{M i zu j zu k zu e5 zu e6 YR ak zh aU g YL X qG=-1e90;}YJ iV{cm a[iR];M n zh};M ip,ff,gw,fI,dH,fq,il,c5;Yo iK,cz,rej;X en,aE;ql qx(iV&b,cm x){YW zK b.n,iR-1)zD b.n==iR&&x.qG<=b.a Zg.qG)J Yf(k&&x.qG>b.a[Yp].qG)b.a Zg=b.a[Yp],--k;b.a Zg=x;b.n zK iR,b.n zV;}aU qJ(YB M i,YX){J E[Zq[Zx]][Zq Ze]-E[Zq[Zx]][Zq Za];}aU qC(YB M i,YX,M w){J E[Zq[j+w-1]][Zq[i+w]]-E[Zq[i+w-1]][Zq[i+w]];}cm fV(YB qb ll*O,qb ll*P,M i,YX,M w){ll q=O[i+w-1]-O[Zx],r=O[j+w-1]-O[Yj],p=P[i+w-1]-P[Zx],s=P[j+w-1]-P[Yj]ZN dy=(r-q)*(P[Yj]-P[i+w-1])+(p-s)*(O[Yj]-O[i+w-1])+r*p-q*s;aU e=qJ(a,i,j)+qC(a,i,j,w)+qJ(a,j,i)+qC(a,j,i,w);J{i,j,w,M(r-q),M(s-p),dy,e};}qf fW(cm a,cm b){zB:{a.i,a.j})zE:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zw J qa;}pair<ll,aU>ih(YB cm x,cm y){ll c=x.ak+y.ak;aU e=x.g+y.g;M L Yu={x.i,x.j},R Yu={y.i,y.j}Yw h1 Z6(M a0,M a1,M b0,M b1){J E[Zq[a1]][Zq[b1]]-E[Zq[a1]][Zq[b0]]-E[Zq[a0]][Zq[b1]]+E[Zq[a0]][Zq[b0]];}Zk p zh p<2 zg p)za q zh q<2 zg q){qb M i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.e5)*y.e6 Zj i+x.k==j)e=e+h1(i+x.Yp,L[p^1]+x.Yp,j,R[q^1]);}qt{c+=zX sign*y.e5)*x.e6 Zj j+y.k==i)e=e+h1(j+y.Yp,R[q^1]+y.Yp,i,L[p^1]);}}J{c,e};}X bN(ll t,M g,M r){J(g?log(X(g)):-60.)-t*bR-zO r;}qf eB(ag&out,YB X cs){zb n<24||zl+.009>=cs ze++ip;qb X t=zl,dd=t+.70*(cs-t),fm ZD a.g),gj=zO fm,pay=fm*bR Yw L=Yi>>(),R=Yi>>zo
ll O Zd Z8 P Zd YL zA{O Za=O[Zx]+V[Zq Za].o;P Za=P[Zx]+V[Zq Za].p;}qi bx Z6(aU e){J e.g-gj*e.e;}Zk w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zl>=dd)Y;M l Zd,r Zd;ZR dV Zd,bl Zd;z1+w-1 zd i){l Za zn r Za=n-w ZC zC<w zH{zp Zq[i+j];l Za zj l Za,Zb l-j);r Za zK r Za,Zb r-j);dV Za zP x);bl Za|=cU Zc;}}z1+w*2 zd i){zb(i&7)==0 Y1>=dd zW M z=w>=5?1:0;zE zj i+w zZ l Za);j<=r Za zH{zb i<l Ze||i>r Ze||(bl Ze&dV Za).any())Y;++iK;cm q=fV(a,O,P,i,j,w);X v=bx(q.g)-pay*q.ak;Xc(qJ(a,i,j zv qx((*L)Za ZJ,q);Xc(qJ(a,j,i zv qx((*L)Ze ZJ,q);Xc(qC(a,i,j,w zv qx((*R)[i+w-1]ZJ,q);Xc(qC(a,j,i,w zv qx((*R)[j+w-1]ZJ,q);}}}X cl=a Zy,aj=cl YP Yk gx=qa Zk k zn k<n ZU){zb(k&7)==0 Y1+.0007>=cs zW for(Ya a0:(*R)Zg)for(Ya a1:(*L)[k+1])zz a0.n zf zC<a1.n zH{cm x=a0.a Za,y=a1.a Ze Zj fW(x,y))Y;++cz Yw[dy,e]=ih(a,x,y);qb ll c=a.c+dy Zj c>B)Y;qb qf m0=a.c+x.ak>B||bN(a.c+x.ak,a.g+x.g.g,a.e+x.g.e)<cl YP;qb qf m1=a.c+y.ak>B||bN(a.c+y.ak,a.g+y.g.g,a.e+y.g.e)<cl YP;zG m0&&!m1)Y;qb X v=bN(c,a.g+e.g,a.e+e.e)zD v<=aj)Y;ag q=a Yw iG Z6(cm z){zz z.k zf swap(Xd[z.i+i],Xd[z.j+i]zm;iG(x);iG(y);q.qO Zn q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}ZR aY Yk aw ZK zA{zp Xd Za zD Zb l>i||Zb r<i||(cU Zc&~aY).any()){aw ZL qs;}aY zP x);}zG aw)Y;qb M width zj x.k,y.k);il zj il,width);c5 zj c5,2*(x.k+y.k zv dH+=m0&&m1;fq+=a.c+x.ak>B||a.c+y.ak>B;aj=v;out=q;gx ZK}}++ff Zj gx){++gw;en zj en,aj-cl zm
aE+=zl-t;J gx;}}

qc ab{qw M K=5,gT=32 YJ jH{M l zu r=ZF M di()qb{J r-l+1 zt YJ hI{M qB zu qz zu di zu o zu p YR c Y3 g zu e zh}YJ eC{YW zh jH s[K];}YJ gU{ll c;M g,e;}YJ cv{qb ag*bV=nullptr;M bX Zd Z8 O Zd Z8 P Zd Z8 G Zd Z8 R Zd{}ZN C Zd YL short bl Zd Zd Z8 ci Zd Zd YL X gj zu dy zh ql load(zQ a){bV=&a;gj=zO a.g;dy=X(a.g)*bR;zA{zp Zq Za;bX Zc YH C Za=C[Zx]+zX O[Zx])*Zb p;O Za=O[Zx]+Zb o;P Za=P[Zx]+Zb p Yw d=E[Zq[Zx]]Zc;G Za=G[Zx]+d.g;R Za=R[Zx]+d.e;}zF){fill_n(bl Zc,n+2,short(0 zv fill_n(ci Zc,n+2,short(n+1 zv zS Zc ZV)bl Zc[bX Zf]=bX Zf;zS Zc Zt)ci Zc[bX Zf]=bX Zf;zA bl Zc Za zj bl Zc[Zx],bl Zc Za)ZH n;i>=1 Yh i)ci Zc Za zK ci Zc[Yb],ci Zc Za);}

}hI iC(M l,M r)qb{zb l>r)J YL J{bV->a[l],bV->a[r],r-l zZ O[r]-O[l-1],P[r]-P[l-1],C[r]-C[l-1]-zX O[l-1])*(P[r]-P[l-1]),G[r]-G[l],R[r]-R[l]};}qn ql g5(hI&b,qb hI&a){zG a.di)J ZE b.di){b=a;J;}aU d=E[b.qz][a.qB];b.c+=a.c+zX b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.di+=a.di;b.qz=a.qz;}X ew(ZS)qb{J E Zc Zf.g-gj*E Zc Zf.e;}};qn cv st;qe X fb(qb gU&w){J(w.g==0&&n>1?-60.:log(X(zk w.g,1))))-w.c*bR-zO w.e;}qf aw(zQ a){zb a.c>B Yl x Zd YL zA{M t=Zq Za zD t<1||t>n||x Zh||V Zh.l>i||V Zh.r<i ze za p:V Zh ZV)zG x[p]ze x Zh zn}zw}}qc eI{qI Yr jH;qI Yr eC;qI Yr cv;qI Yr hI;qI Yr gU;qI Yr st;qI I=__int128_t;qw ll ez=Z0 62 YJ bE{eC t Yu;}YJ dn{bE c YL M h=-1,k=ZF X gL=-1e99;gU gJ YL}YJ D{bE c;hI T Yu Z8 back YL M w Zd,m zu lo Yu Z8 hi Yu Z8 lb Zd Z8 jU Yu{-1,-1};M md Zd Z8 ml Zd Z8 dg Yu Zd Z8 dr Yu Zd{}ZN fc Yu Zd YL gU c0 YL I P1 Zd Z8 qU YR bH[2*N+32];I upper[2*N+32];M qv zh qf d4(qb bE&cc){c=cc;T Zi zR T ZB zR back zR m zh jU Zi=jU ZB=ZF M qo zh qF char cq Zd Z8 bv Zd YL M jS[Yr gT],aL[Yr gT],aw Zu ZY zI c.t ZJ.k<1||c.t ZJ.k>Yr K ze zM<c.t ZJ.k ZU){qi s=c.t ZJ.s Zg zD s.l<1||s.r>n||s.l>s.r ze zB=s.l;i<=s.r zf{zb cq Za||qo==Yr gT ze cq Za=z ZC bv Za=qo ZC jS[qo]YH aL[qo++]=z;}cv::g5(T ZJ,ZZ iC(s.l,s.r)zm}M L=T Zi.di+T ZB.di;M hG Zd YL w Zi YQ{zG cq Za){w[++m]=Zv a Za;hG Za=m zt w[m+1]Zu ZY){lo ZJ zh hi ZJ=m;}zM<qo ZU zs i=jS Zg,x=Zv a Za,z=aL Zg;
lo ZJ zj lo ZJ,Zb l-Yp);hi ZJ zK hi ZJ,Zb r-Yp)Zk p:Zb aP zs h=ZZ bX[p]zD cq Zo zI bv Zo>=bv Za ze}qt lo ZJ zj lo ZJ,hG Zo zm za p:Zb suc zs h=ZZ bX[p]ZE cq Zo)hi ZJ zK hi ZJ,hG Zo-1 zm}M O zu P zu G zu R YR cW zh lb Zi zh z2<=m zH{zp w Ze;M l=Zb l,r=Zb r Zj j<l||j>r)hi Zi zK hi Zi,Yj)Zj j+L<l||j+L>r)lo ZB zj lo ZB,j);lb Ze=j+T Zi.di<l||j+T Zi.di>r?j:lb[Yj];cW+=zX O)*Zb p;O+=Zb o;P+=Zb p Yw e=E[w[Yj]]Zc;G+=e.g;R+=e.e;}zb lo Zi>hi Zi||lo ZB>hi ZB||lo Zi>hi ZB ze c0={cV+cW+T Zi.c+T ZB.c+zX T Zi.o)*T ZB.p,Q+G+T Zi.g+T ZB.g,R+T Zi.e+T ZB.e};M so zu sp zh zC<=m zH{qb zp w Ze,y=w[j+1]zD j)so+=Zb o,sp+=Zb p Zk ZY){Z4 t=T ZJ Yw e=E Zc[t.qB]+E[t.qz]Zf-E Zc Zf;dg ZJ Ze=e.g;dr ZJ Ze=e.e;fc ZJ Ze=zX so)*t.p+zX t.o)*(P-sp zm qi fo=E[T Zi.qz][T ZB.qB]+E Zc Zf-E[T Zi.qz]Zf-E Zc[T ZB.qB];md Ze=fo.g;ml Ze=fo.e;}zw}qe gU qg(M h,YW)qb{qf eq=h==k;J{c0.c+fc Zi Zo+fc ZB Zg,c0.g+dg Zi Zo+dg ZB Zg+(eq?md Zo:0),c0.e+dr Zi Zo+dr ZB Zg+(eq?ml Zo:0)};}ag jB(M h,YW)qb{ag out;M v zh zC<=m zH{za ZY)zb(z?k:h)==j){Zw<c.t ZJ.k zg t){qi s=c.t ZJ.s Zh ZH s.l;i<=s.r zf Z5 a[++v]=Zv a Za zt zb j<m)Z5 a[++v]=w[j+1];}Z5 qO zo J out;}qe I aQ(M g,ll ak,M jo)qb{J I(g)*(I(500000)*B)-I(Zv g)*(I(ak)*500000+I(jo)*B);}ql jx(){qU=aQ(c0.g-Zv g,c0.c-Zv c,c0.e-Zv e);qv zn qm(qv<m zV qv<<=1;zz qv zf zb i<lo Zi||i>hi Zi){upper[qv+i]=-(I Xg 124);bH[qv+i]=ez;}
qt{upper[qv+i]=aQ(dg Zi Za,fc Zi Za,dr Zi Za);bH[qv+i]=fc Zi Za;}zB=qv ZF i Yh i){upper Za zj upper[i*2],upper[i*2+1]);bH Za zK bH[i*2],bH[i*2+1]zm}ZQ class F>ql visit(M t,M qJ,M qC,M l,M r,I cJ,ll b4,YW,F&f)qb{zb r<qJ||qC<l||upper Zh<=cJ||bH Zh>b4){J;}zb qJ==qC){f(qJ,k,qg(qJ,k zv J;}M f9=(qJ+qC)>>1;visit(2*t,qJ,f9,l,r,cJ,b4,k,f);visit(2*t zZ f9 zZ qC,l,r,cJ,b4,k,f);}ZQ class F>ql search(F&&f){jx zo za k=lo ZB;k<=hi ZB ZU zs l zj lo Zi,lb Zg),r zK hi Zi,k)zD l>r)Y Zj r==k){qi g=qg(k,k)zD g.c<=B&&aQ(g.g-Zv g,g.c-Zv c,g.e-Zv e)>0)f(k,k,g)Yh r;}zb l>r)Y;I cJ=-(qU+aQ(dg ZB Zg,fc ZB Zg,dr ZB Zg zv ll b4=B-c0.c-fc ZB Zg;visit(1 YO qv-1,l,r,cJ,b4,k,f);}}}YJ eD{X qy zh dn aj;ql init(zQ a){aj.gL=a Z7 qy=zl;}ql eY(dn&r,qb bE&c,M h,YW,gU g,X v){zb v>r.gL+1e-13)r={c,h,k,v,g};}ql eB(qb bE&c){D d ZE d.d4(c))J;d.search([&](M h,YW,gU g zI g.c>B){J;}X v=Yr fb(g);eY(aj,c,h,k,g,v);});}ag i6(qb dn&r)qb{zb r.h<0)J*ZZ bV;D d ZE d.d4(r.c))J*ZZ bV;ag z=d.jB(r.h,r.k)Zj z.c!=r.gJ.c||z.g!=r.gJ.g||z.e!=r.gJ.e||!Yr aw(z))J*ZZ bV;J z;}

}YJ dm{M u,v,a,b;float bN;};qe eC ii(M l,M r){eC c;c.k zn c.s Zi={l,r};J c;}ql ge(eD&u,YB M aF,zy u.init(a);ZZ load(a);qd<dm>ep;ep.reserve(n*50);z2<n zH for(qi p:array<pair<M,M>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}){zp j-p.qB zZ y=j+p.qE zD x<1||y>n)Y;X jA=ZZ ew(Zq[x-1],Zq[y+1])+ZZ ew(Zq Ze,Zq[j+1])-ZZ ew(Zq[x-1],Zq[j+1])-ZZ ew(Zq Ze,Zq[y+1]);X aK=log1p(zi V[Zq Ze].r-V[Zq Ze].l,V[Zq[j+1]].r-V[Zq[j+1]].l zv ep.qk({x,j,j zZ y,float(jA+(p.qB+p.qE==2?20000:0)+820*aK-1450*(p.qB+p.qE))}zm zA{zp Zq Za;zG(i&15)Y1 Y6)J YJ Z{float v;M dh;};Z dJ[5];for(Ya t:dJ)t={-1e30f,0};zM zd k zI k==i||k==Zx)Y;M eJ=k-(k>=i)+1 Zj eJ<Zb l-1||eJ>Zb r zV Y;YX=Zq Zg,y=Zq[k+1];X gJ=ZZ ew(j,x)+ZZ ew(x,y)-ZZ ew(j,y)+ZZ ew(Zq[Zx],Zq[Yb])-ZZ ew(Zq[Zx],x)-ZZ ew(x,Zq[Yb])ZN dc=zX ZZ O Zg-ZZ O[Zx])*Zb p-zX ZZ P Zg-ZZ P[Zx])*Zb o;gJ-=ZZ dy*dc Zj gJ<=dJ[4].v)Y;M s=4 Yf(s&&gJ>dJ[s-1].v)dJ[s]=dJ[s-1],--s;dJ[s]={float(gJ),k};}for(qi z:dJ)zb z.v>-1e25f zs k=z.dh;M p=ZZ bl Zc[Zx],q=ZZ ci Zc[Yb];M ig[]={k,k zZ p>k?p:0,q<=k?q:0};zE:ig)zb j>=1&&j<=n&&abs(i-j)>1){M l zK i,j),r zj i,j);ep.qk({l,l,r,r,z.v+float(21000.-95*zi 120,abs(i-j)))}zm}}sort(ep Zp ep ZO,[](qb dm&i,qb dm&j){J i.bN!=j.bN?i.bN>j.bN:array<M,4>{i.u,i.v,i.a,i.b}<array<M,4>{j.u,j.v,j.a,j.b};});qn qR ay Zd Zd;qn qR fa=0 zg fa;M aE zh for(Ya a0:ep zI aE>=aF||(!(aE&7)Y1 Y6)zW zb a0.u==a0.v&&a0.a==a0.b zI ay[a0.u][a0.a]==fa)Y;ay[a0.u][a0.a]=fa;}
eC f=ii(a0.u,a0.v),g=ii(a0.a,a0.b);bE c{{f,g}},d{{g,f}};u.eB(c);u.eB(d)zg aE;}}

}

qc ed{qf f5(zQ ar,ag&dE,X dd,M gc=680){zb&ar==&dE ze dE=ar Zj zl+.008>=dd||!Yr aw(ar)ze eI::eD f;eI::ge(f,ar,gc,dd);ag q=f.i6(f.aj)Zj q Zy<=ar Zy YP||!Yr aw(q)ze dE=q;zw}}


#ifndef JUN_ARM
#define JUN_ARM 3
#endif
#ifndef JUN_SALT
#define JUN_SALT 1
#endif
qc dL{ag c8 Yk bb ZL M gk=JUN_SALT,da=JUN_ARM,fR,jC,fS,jD,gV,gW,aN,cR,i0,bC;X warm,hY,hZ,iI,iJ,dt,gy Yk aw(zQ p){zG Yr aw(p)ze ag q=p;q.qO zo J q.c==p.c&&q.g==p.g&&q.e==p.e&&q.c<=B;}ql f6(zQ ar,zy zb n<22||qq<zl+.45)J;c8=ar;ag a=ar,b=ar,bp=ar;X ts=zl Yk A=e4(a,ar,zi qq-.3,ts+.073),qp,gk);iI=zl-ts;fR++;jC+=A Zj A&&!aw(a)){bC++;A ZL}zb(da&1)&&A){bp=a;gV++;}ts=zl Yk B0=ed::f5(bp YD zi qq-.2,ts+.055),680);iJ=zl-ts;fS++;jD+=B0 Zj B0&&!aw(b)){bC++;B0 ZL}zb(da&2)&&B0){bp=b;gW++;}zG equal(ar.a zZ ar.a+n zZ bp.a zV){aN++;hY=A?a Zy-ar Zy:0;hZ=bp Zy-ar Z7 Xa=bp;ad=bp Z7 bb ZK}}ql fE(qf select){zG bb)J;dt=ad-c8.qg Zn ad<c8 Zy){aj=c8;ad=c8 Zy zg cR zD select)Xa;}qt++i0;bb ZL}}

ql fU(zy zb zl Y6)J;Xa;dL::f6(qo,qq)Yx h7 zo bY::init zo zz 4096 zf{bO Za=-log(-log((i+.5)/4096. zv bO[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qy=zl,dq=h6 YK;ZA aS[zq Za]=W[zq Za][zq[Yb]];M b2 zu bW YR fi zu jy zu iF zu jq zu ay zh X bT=qy Yf(qp){zb(eX&15)==0||aD-ay>=250000){bT=zl;ay=aD;}zb bT Y6)J;X am=(bT-qy)/(qq-qy)Zj dL::bb&&am>=.19){dL::fE(qp)Yx Zw zd t)aS[zq Zh]=W[zq Zh][zq[t+1]];}qn qf fs ZL zG fs&&am>.60&&n>=31&&qq-bT>.29){fs ZK ag q Yk h4=bZ::eB(q,aj,zi qq-.14,bT+.107 zv
#ifndef SEAM_BLOCKS_KEEP
zb h4&&q Zy>ad YP){qo=q;qX()zg bZ::fI Yx zM zd k)aS[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
bT=zl zD bT Y6)J;am=(bT-qy)/(qq-qy);}dk::fT(am)zD dk::bo&&am>=dk::je){ag current=qo;X cl=ad;hR::eB(qq);dk::final(qq);qo=ad>cl+1e-12?aj:current Yx ZA aS[zq Za]=W[zq Za][zq[Yb]];dk::bo zh bT=zl zD bT Y6)J;am=(bT-qy)/(qq-qy zm eH r YL r.ae=aX(n zV;M jw=(ek&2)?aX(gt):3 Yv jw zg j zs d=aX(n zV Yw w=[](YW){J W[zq Zg][zq[k+1]];}zD w(d)<w(r.ae))r.ae=d;}++eX;M lo=n,hi Y3 b7=(ek&2)?i4+aX(hX):4+aX(14);cD ea[64];zU hJ ds;copy_n(zU iv,2,zU bq)Yw cI Z6(M e){zp zq[e],y=zq[e+1];M*p=&W Zc Zf;ds.c4(*p,-zU S*(1+zU bT)zm;X T=(ek&1)?dq:aa*(h6*(1.-am)+.006*am);ag h8,hh=qo;X hg=qo Zy,hn=ad;X dT=-1e100;M aN zh as::fN af YL Y5 hN wait Z8 d0{}Yk bB=qa,dO=qa,jR=qa,eb=qa,contains ZL qf bD=qa,bw ZL zM<b7 ZU){r.beta=(k+1==b7)?0.:iQ+fL()*(iP-iQ);r.ev=aa*ja*(1.-jp*am)*fL zo r.dQ=Yn g*bR;zU bT=k;r.cP(wait,k+2<b7,k);r.scan Zn k&&bn&&ea[Yp].b==ea[Yp].c&&zU bq Zi&&aX(100)<dI){qi p=&ea[Yp]Zj bn>1){cx<1>(r,p);cx<-1>(r,p ZW zb Yc 1)cx<1>(r,p);qt cx<-1>(r,p Z9 aX(100)<es&&((Yc 1)?cx<1>(r):cx<-1>(r)))++ei zD k)hU::jj(r.ae,r.ap)Zj af.aw){qI qc as zg ga;X cF=af.aE+zk 0.,r.ap)Yk back=cF+dB YK<af.gX+hU::cX(af.bk)zD dD==2)back=back&&k<=2 Zj dD==3)back=back&&am>.42 zD back){++gi;af.reverse(ds);wait=d0;bB=jR;dO=eb Yh k;bD ZK r.qW=af.other;r.qu=af.bk;r.ap=af.gX;r.qE=-1.e100 zg af.qh;}af.aw ZL}zb r.ap<-1e10 zW X qA=qo Z7 M gb=ds.used;zU bT=k;d0=wait;jR=bB;eb=dO;bB|=dO;cD q=r.qW;ea Zg=q;q.g9 zo
cI(Xd);cI(q.b);cI(q.d)zD q.b!=q.c)cI(q.c);lo zK lo,Xd);hi zj hi,q.d);q.apply()zg d8 Yw cS Z6(M i zs&w=W[zq Za][zq[Yb]];ds.dG(w);aS[zq Za]=w;};cS(Xd);cS(q.d);cS(Xd+q.d-q.c)zD q.b!=q.c)cS(Xd+q.d-q.b);qX zo r.ae=r.qu Zj(Y5 dD&1)&&k+1<b7)dO=wait.apply(q,r.ae);X val=qo Z7 bY::sample(r.ae,val)Zj val>dT){h8=qo;dT=val;aN=k ZC bw=bD;contains=bB zD bD)++as::gx;}zb as::dD&&af.qh<as::f7&&r.ap-r.qE<as::hq YK&&k+1<b7){X aE=(val-qA)*aq zD aE<r.qE-as::gu YK){af.a4=q;af.other=r.bh;af.qU=gb;af.aE=aE;af.bk=r.aH;af.gX=r.qE-as::h3*r.ev*3.;af.aw=qp zt zb(d8&63)==0||aD-ay>=250000){bT=zl;ay=aD zD bT Y6 zW}zb ek&4){X c7=(val-hg)*aq-zi 0,W[zq[r.ae]][zq[r.ae+1]])Zj(Y5 dD&4)&&k+1<b7)c7+=wait.hm Zn c7<-(f0 YK+eg*T)&&!af.aw)qs zt ds.iO Zn bY::qh)bY::cH(bY::qh>=b7)zg bW Zj aN&&dT>hg+T/aq*hd[Yc 65535]){qo=h8 zD dT!=hg){++b2;jy+=aN;}qt++jq Zj ad>hn){++fi zD contains)++Y5 gh zD bw)++as::el zt qt{++iF;qo=hh;}zb(ek&1)&&bW>=fZ){X target=i9*pow(1.-am,fY)+eu;dq=qY(dq*exp(d7*(target-X(b2)/bW)),.004 YK,jv YK);b2=bW zh}zb(ek&8)&&qo Zy<ad-24.*T/aq){Xa;lo zh hi=n;}zb hi>lo zI(hi-lo)*12>n)qL zo qt bz(lo zZ hi)ZH lo;i<=hi zf aS[zq Za]=W[zq Za][zq[Yb]];}bY::sync(zm}qc iW{qI qc dk;M ct Zd,dP Zd,d5 Zd,qB Zd Zd,ht[gQ*8]ZN cO Zd,dF,av,eS,iN;bF by Zd YJ hT{ll qg;U qP;M aB,k;}ah[gQ*2];M g6(M t,qb bF&ao zs d=t ZF for(;;zs b=qB Zh YG,cj zh zz 8 zf cj+=__builtin_popcountll(ao.a Za&by Zl.a Za);M qh=t-1-(b-d5 Zl)+cj zD qh==d5 Zl)J b zD qh<0||qh>=d)J 0;d=qh zt
qf bf(X qq,M aF,qf az,ll a8){++dF;aZ*au=GA,*qu=GB;aZ&ar=au Zi;ar zR M qG Zd,l Zd,o Zd,p Zd,freq Zd zR zA{ct Za YH o Za=az?V Za.p:V Za.o;p Za=az?V Za.o:V Za.p;}sort(ct zZ ct+n zZ[&](ZS){M z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});ZA{cnt Za zh bS Za zR qK Za zR by Za zR}U bg zu cf=479811351 ZN dU=cV;op Zi YQ{zp ct Za;qG Zc YH dP Za=az?YT Zb l:Zb r;l Za=az?YT Zb r:Zb l;++freq[dP Za];qK[l Za]zP i);by[dP Za]zP i)ZE(i&31))ar ZV[i/32]=bg;op Za=(U(p Zc)<<32)+o Zc;dU+=zX M(bg))*p Zc;bg+=op Za;cf^=cf<<13;cf^=cf>>7;cf^=cf<<17;bP Za=cf;ar Y7 zP i);ar.qP^=bP Za;}zA{zp ct Za;cO Za zh z2<i zg j zs y=ct Ze zD dP Za<=l Ze||(az?cU Zc Zf:aR Zc Zf))cO Za+=o Zc*p Zf-o Zf*p Zc;}dU+=cO Za;Z4 qM=az?Zb suc:Zb aP Zj qM Zs)ar.aT zP i)Zk y:qM){YX=qG Zf ZE bS Za.ca(j)){bS Za zP j);ci Ze[cnt Ze++]=i zt freq Za+=freq[Zx];d5 Za=i-freq Za Yv 8 zH{qK Za.a Ze|=qK[Zx].a Ze;by Za.a Ze|=by[Zx].a Ze zt zb dU>a8 ze za t=n;t Yh t)za d zh d zd d)qB Zh YG=d5 Zh<=d?t:qB[t+1]YG;Zz);table Ze Zg=table Ze[k&(Yp)]+(i<=n?op Za:0 zm M qh=1,sz=8 Yf(sz<8*aF)sz*=2;aJ Zi.dc=dU;zJ zI zL M eA YR df=a8;qV(ht YO sz*qH(M zv qi gH Z6(){++iN Yg(ah,ah+aF,ah+eA,[](qb hT&a,qb hT&b){J a.qg==b.qg?a.qP<b.qP:a.qg<b.qg;});df=ah[aF].qg;eA=aF;qV(ht YO sz*qH(M zv zC<eA zg j zs u=ah Ze.qP&(sz-1)Yf(ht Zm)u=(u zV&(sz-1);ht Zm=j+1 zt Zk g zh g<qh zg g){zG(g&63)&&zL Ya z=au[g];M b=g6(t,z Y7)zg av;zz 8 zf{
U qS=z.aT.a Za&qK Zh.a Za&by Zl.a Za Yf(qS zs k=i Y0(qS);qS&=qS-1 zg eS;U a=qA(z,k)ZN bt=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32)-cO Zg ZN v=aJ[g].dc+bt zD v>df)Y;U qP=z.qP^bP Zg;M u=qP&(sz-1)Yf(ht Zm){Ya cl=ah[ht Zm-1]zD cl.qP==qP){bF x=z Y7,y=au[cl.aB]Y7;x.g7(k);y.g7(cl.k);zG memcmp(&x,&y,qH x)zW}u=(u zV&(sz-1 zm zG ht Zm){ht Zm=++eA;ah[eA-1]={v,qP,g,k};}YC v<ah[ht Zm-1].qg)ah[ht Zm-1]={v,qP,g,k}zD eA==aF*2)gH(zm}}zG eA ze zb eA>aF)gH zo qh=eA Yv eA zH{qi u=ah Ze;YW=u.k;cz Zh Ze=(u.aB<<9)|k;aJ Ze.dc=u.qg;Ya y=qu Ze;y=au[u.aB];y.qP=u.qP;y Y7.g7(k);y.aT.g7(k)Zk d zh d<cnt Zg zg d){M v=ci Zg YG ZE y Y7.aW(bS[v]))y.aT zP v zm za d=(k>>5)ZC d<=n/32 zg d)y ZV YG-=op Zg;}swap(au,qu zm ag q=qo ZH n,h zh i Yh i zs z=cz Za Zo;Xd[az?YT i:i]=ct[z&511];h=z>>9;}q.qO Zn q.c!=aJ Zi.dc||q.c>a8 ze qf aY Zd zR zA{zp Xd Za ZE x||x>n||aY Zc||Zb l>i||Zb r<i ze zS Zc ZV)zG aY Zf ze aY Zc ZK}qo=q;qX zo zw}ql find(zy za aF:{128,1024,4096})za r zh r<2 zg r){zb ai||zl Y6)J;bf(qq,aF,r,aF==128?an.c:B zm}}qc iY{qI qc dk Yk im(Z3 p,M*qA,M*bM,X qq,ag&res){qw M Q=11;M n0=p zx,q zu l[Q]=Z8 a[Q]Zd,o[Q]Zd=Z8 cn Zd=Z8 aC Zd=Z8 c6 Zd[Q]zR U bK[Q],hl zn{qI qc ey;z1<=n0;i++){aL Za=hE Za=bG Za zh zE=i ZC j<=n0;j++)zb aR[Yq[p[Zx]]][Yq[p[Yj]]])target Za[bG Za++]=j;}zB=n0;i Yh i)++ay,cE(i);z1<=n0;i++)zb aL Za)hE[aL Za]YH z1<=n0;i++)zG aL Za zI q==Q ze zE YH j;j=hE Ze zs y=Yq[p[Yj]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zt M qB Zd=Z8 dU Zd,high Zd;zM<n0;k++){zb k)cn Zg=cn[Yp]+(p Zg!=p[Yp]zV zD k&&cn Zg!=cn[Yp])qB[cn Zg]=k;aC[cn Zg]=k;zp Yq[p Zg];dU Zc zh high Zc=n0 ZF qm(dU Zc<n0&&!b5[dU Zc].ca(x))dU Zc++Yf(high Zc>=0&&!b5[high Zc].ca(x))high Zc--;}zb q<2 Yl m=cn[n0-1],D zu iS[Q][Q];ZI){bK Za=hl zD hl>(~U(0))/(l Za zV ze hl*=l Za ZC zC<i;j++)iS Za Ze=D,D+=(l Za zV*(l Ze zV Zk k:p)Y9<l Za;y++)zb cU[Yq Zg][a Za Zf])c6[Yq Zg]Za=y ZC}qb ll ez=Z0 60 Zj zX D)*(m zV>1300000||m>12||zX n0 zV*D>4500000 Yl qU[Q],span zh ZI)qU Za=span,span+=l Za ZC Z2 d((m zV*D),f((m zV*D),ak(m*span*q),mu(ak.qv(zv ll hu Zd zR qi bX Z6(M b,M i,M s,YX){J((b*span+qU Za+s)*q+j zm Yw c9 Z6(YW,M i,M s,YX,M t zs y=a Za[s];Ya x=V Zf Yk fail=c6 Zf Ze>t||zk{s+t,dU Zf,qB[cn Zg]})>zi{s+t+n0-l Za-l Ze,high Zf,k});J 4000000000LL*fail+zX o Za[s]+qA Zg+(q-1)*o Ze Zh)*x.p+zX bM Zg)*x.o;}Zk b zh b<m;b++){M v=aC Zl;M gp=bM[v]-bM[v+1],go=qA[v+1]-qA[v];ZI){ll x Zu z zn z<=l Za;z++){Ya u=V[a Za[z-1]];x+=zX gp)*u.o-zX go)*u.p Yv q;j++)zb i!=j)ak[bX(b,i,z,j)]=-x zt}M bo=m?20:0 Zk it zh it<=bo;it++){fill(d Zp d ZO,ez);fill(f Zp f ZO,ez);fill(mu Zp mu ZO,ez);z1<q;i++)zC<i;j++zs w=l Ze zZ h=iS Za Ze;d[h+D*m+l Za*w+l Ze]=f Zo Zu b=m;b>=0;b--)za s=l Za;s>=0;s--)za t=l Ze;t>=0;t--zs r=h+D*b+s*w+t,k=aC Zl ZN&v=d[r]Zj b<m)v=d[r+D]+ak[bX(b Yy)]+ak[bX(b,j,t,i)]zD s<l Za)v zK v,d[r+w]+c9(k Yy,t zv
zb t<l Ze)v zK v,d[r+1]+c9(k,j,t,i,s)Z9 it<bo)za b zh b<m;b++)ZP<=l Za;s++)Zw<=l Ze;t++){M r=h+D*b+s*w+t,k=aC Zl,u=bX(b Yy),v=bX(b,j,t,i)zD s<l Za)f[r+w]zK f[r+w],f[r]+c9(k Yy,t YA t<l Ze)f[r+1]zK f[r+1],f[r]+c9(k,j,t,i,s zv ll z=f[r]+ak Zm+ak[v];f[r+D]zK f[r+D],z);z+=d[r+D]-d Zo;mu Zm zK mu Zm,z);mu[v]zK mu[v],z Z9 zL}za b=m ZF b>=0;b--zs dz=aC Zl ZC Z2 u(span),cr((q zV*(dz zV,ez),hr(cr);ZI)ZP<=l Za;s++){zC<q;j++)zb j!=i)u[qU Za+s]-=ak[bX(b Yy)];}M W=dz ZC cr Zi=hr[q*W]zh zM<q;k++)Y9<=dz;y++zs a=k*W+y,z=(q-k)*W+y zD cr Yt!=ez)ZP<=zi l Zg,dz-y);s++)cr[a+W+s]zK cr[a+W+s],cr Yt+u[qU Zg+s])zD hr ZJ!=ez)ZP<=zi l[q-1-k],dz-y);s++)hr[z-W+s]zK hr[z-W+s],hr ZJ+u[qU[q-1-k]+s]zm hu Zl=hu[b+1]+cr[q*W+dz]zD it==bo)Y;ZI)ZP<=l Za;s++){ll h=ez Zk v zh v+s<=dz;v++)zb cr[i*W+v]!=ez&&hr[(i zV*W+dz-s-v]!=ez)h zK h,cr[i*W+v]+hr[(i zV*W+dz-s-v])zD h==ez)Y ZN hC=h+u[qU Za+s]-cr[q*W+dz]Yv q;j++)zb i!=j)hC+=mu[bX(b Yy)]Yv q;j++)zb i!=j){YW=bX(b Yy)ZN z=(hC/q-mu Zg)/(m zV;ak Zg+=z zD abs(ak Zg)>(Z0 45)ze}}}}Z2().swap(f);Z2().swap(d);Z2 i1((n0 zV*D);z1<q;i++)zC<i;j++){M w=l Ze zZ h=iS Za Ze Zk k=n0 ZF k>=0;k--zs b=cn Zg,jc=aC Zl==k&&b<m Zk s=l Za;s>=0;s--)za t=l Ze;t>=0;t--zs r=h+D*k+s*w+t Yw get Z6(ZS){J i1[D*(k zV+h+x*w+y]+(jc?ak[bX(b,i,x,j)]+ak[bX(b,j,y,i)]:0LL zm ZN z=get(s,t)Zj k==s+t+n0-l Za-l Ze)z+=4000000000000LL;
zb s<l Za&&b5 Zg.ca(a Za[s])&&c6[a Za[s]]Ze<=t)z zK z,get(s zZ t)+c9(k Yy,t YA t<l Ze&&b5 Zg.ca(a Ze Zh)&&c6[a Ze Zh]Za<=s)z zK z,get(s,t zV+c9(k,j,t,i,s zv i1[r]=z zt zb zL}qj hQ{ll aE;U key;M qz,aB;};qd<hQ>bU={{0 YO 0,-1}};M ht zK n0+2,19);zT index(YY ht);qd<pair<ll,M>>cK={{0,0}};M eA zh qm(!cK Zs){pop_heap(cK Zp cK.qq(zv qi[f,g]=cK.back zo cK.pop_back Zn bU[g].qz<0)Y;bU[g].qz=~bU[g].qz ZE(++eA&255)&&zL hQ qo=bU[g];M x[Q],k zu fm zh ZI)x Za=Yn key/bK Za%(l Za zV,k+=x Za,fm+=o Za[x Za]zD k==n0){res=an Yf(k)res.a[p[--k]]=~bU[g].qz,g=bU[g].aB;zw}ZI)zb x Za<l Za){M y=a Za[x Za]ZE b5 Zg.ca(y))Y Yk ok ZK zC<q;j++)zb x Ze<c6 Zf Ze)ok ZL zG ok)Y;U key=Yn key+bK Za;M h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yf(index Zo&&bU[index Zo].key!=key)h=(h zV&((YY ht)-1)ZN dy=Yn aE+zX fm+qA Zg)*V Zf.p+zX bM Zg)*V Zf.o ZE index Zo zI bU zx>=200000){J qa;}index Zo=bU.qv zo bU.qk({Z0 60,key YO 0}zm M id=index Zo;Ya u=bU[id]zD u.qz<0||u.aE<=dy)Y;u={dy,key,y,g};M z0=k+1==n0?m:cn[k+1],h0=D*(k zV ZN h9=dy*(q-1)+hu[z0]zg x Za Zk z zn z<q;z++)zC<z;j++)h9+=i1[h0+iS ZJ Ze+x ZJ*(l Ze zV+x Ze]Yh x Za Zj cK zx>=450000 ze cK Z1(-h9,id);push_heap(cK Zp cK ZO zm}J qa;}ll av,eS;M ij,f1 Yk jf(Z3 p,X qq zs m=p.qv Zn m<=1)zw M qG Zd,qA Zd,bM Zd,lo Zd,hi Zd;bF all;zA qG[Yq Za]YH zB:p)all zP Yq Za);U qP zu random=37499816439ULL Yv m zH{zp Yq[p Ze],l=Zb l,r=Zb r;bS Zc zR zS Zc ZV)zb YV(y))bS Zc zP y);qt l zj l,qG Zf zV;
zS Zc Zt)zG YV(y))r zK r,qG Zf-1);lo Zc=l;hi Zc=r Zk t zh t<m zg t)zb l<=p Zh&&p Zh<=r)b5 Zh zP x)YI<<13 YI>>7 YI<<17;bP Zc=random;qP^=random;}M o zu w YQ zG YV(Yq Za))w+=V[Yq Za].p ZH 1,t=0 zc{zp Yq Za Zj YV(x)){qA Zh=o;bM[t++]=w;}qt o+=Zb o,w-=Zb p;}ag q zD im(p,qA,bM,qq,q))goto gf;{bF jL Zd zR za z:p zs y=Yq ZJ Zk h:p){zp Yq Zo Zj y==x||hi Zc>hi Zf||cU Zc Zf||cU Zf Zc)Y Yk ok=qp Zk a:V Zf Zt)zb YV(a)&&!aR Zc Yt&&lo Yt<=hi Zc){ok ZL qs;}zG ok)Y;M a=V Zf.o-Zb o,b=Zb p-V Zf.p ZN d=zX V Zf.o)*Zb p-zX Zb o)*V Zf.p zD a<0||b<0 zI d<=0||m>96)Y Zk t zn t<=n&&d>=0 zg t)zb t!=x&&t!=y zs g0=YV(t)?lo Zh:qG Zh,cu=YV(t)?hi Zh:qG Zh Zj cu>zk lo Zc,lo Zf)&&g0<hi Zc)d+=zi 0LL,zX a)*V Zh.p+zX b)*V Zh.o zm}zb d>0||(d==0&&x<y))jL Zf zP x Z9 zL}qj cv{bF ao;U h;M bj ZN val;};qd<cv>a,b;qd<qF>qT;qn M d9[YY 17];M qy Zd;a.assign(1,cv{all,qP YO 0});qT ZT Zw<m zg t){qy Zh=qT.qv Zn qy Zh>12000000 ze qV(d9 YO qH d9);b ZT zC<(M)a zx zH{zG(++av&63)&&zL Ya u=a Ze;bF aT Zk z zh z<8 zg z){U f=u Y7.a ZJ&b5 Zh.a ZJ Yf(f zs y=z Y0(f);f&=f ZF zG u Y7.aW(bS Zf))aT zP y zm}za z zh z<8 zg z){U f=aT.a ZJ Yf(f){M y=z Y0(f);f&=f-1 zD aT.aW(jL Zf))Y zg eS ZN qg=u.val+zX u.bj+qA Zh)*V Zf.p+zX bM Zh)*V Zf.o;bF ao=u Y7;ao.g7(y);U h=u.h^bP Zf;M id=h&131071 Yf(d9[id]){Ya v=b[d9[id]-1]zD h==v.h&&!memcmp(&v Y7,&ao,qH ao)zW
id=(id zV&131071;}zG d9[id]zI b zx==65536 ze b.qk({ao,h,u.bj+V Zf.o,Z0 61});d9[id]=b.qv zo qT.qk(0 zm YW=d9[id]-1 zD qg<b Zg.val)b Zg.val=qg,qT[qy Zh+k]=(j<<9)|y zt}zb b Zs ze a.swap(b zm q=an ZH m-1,k zh i>=0 Yh i){qF h=qT[qy Za+k];Xd[p Za]=h&511;k=h>>9 zt gf:q.qO zo M aY Zd zR zA{zp Xd Za zD x<1||x>n||aY Zc||Zb l>i||Zb r<i ze zS Zc ZV)zG aY Zf ze aY Zc zn}zb q.c<an.c){qo=q;qX(zm zw}ql eB(zy qd<qd<M>>a9(1);zA a9 Zi.qk(i)Yf(!a9 Zs Y1<qq){qi p=qW(a9.back(zv a9.pop_back zo M m=p zx,a zu b zu aj zh zz m zf{M lo=n,hi zh zE YH j<m zH{Ya v=V[Yq[p Ze]];lo zK lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[Zx])qs zD j+1<m&&hi>=p[j+1])Y;M d zK j+1-i,m-Yj+i)zD d>aj)aj=d,a=i,b=j+1 zt zb aj){a9 Z1(p.qD()+a,p.qD()+b);p.erase(p.qD()+a,p.qD()+b);a9.qk(qW(p)ZW{++ij Yv m zH b5 Ze zR f1+=jf(p,qq zm}}}qc iZ{M f2 zh qf bt(ZS){J Zb r<V Zf.l||(aR Zc&cU Zf).any(zm ql eB(){zF){f2+=erase_if(Zb suc,[&](M y){J bt(x,y zm);erase_if(Zb aP,[&](M y){J bt(y,x zm zm}}qc SP{qj bc{M O,P;zT v;};M jk,js,fA,hk Yk qA(qb bc&a,qb bc&b){J zX a.P)*b.O>zX b.P)*a.O;}qd<qd<M>>b6(ZR ao,qf g4){qd<qd<M>>z Yf(ao.any()){size_t x=ao._Find_first zo ao.qL(x);z Z1(1,x);Ya v=z.back zo for(size_t i zh i<v zx zf{M u=v Za Yw qS=cU Zm|aR Zm;qS=(g4?qS:~qS)&ao;ao^=qS;for(size_t y=qS._Find_first zo y<N;y=qS._Find_next(y))v.qk(y);}}J z;}

qf ir(Z3 v,qd<bc>&out,zy M n=v.qv Zn n>14 Yl aV=YY n;zT O(aV),P(aV),jm(aV),hG(aV);Z2 val(aV);M qS Zd zR zz n zf zC<n zH zb cU[v Za][v Ze])qS Za|=YY j Zk m zn m<aV zg m Y8 zr m),r=m^(YY j);O[m]=O[r]+V[v Ze].o;P[m]=P[r]+V[v Ze].p;jm[m]=jm[r]|qS Ze;}za fK=aV ZF fK;){zb zL M aO Zu m=fK;m;m=(m-1)&fK)zG(jm[m]&fK&~m)){zG aO||zX P[m])*O[aO]>zX P[aO])*O[m]||(zX P[m])*O[aO]==zX P[aO])*O[m]&&zN(qF)m)<zN(qF)aO)))aO=m;}zG aO ze za m zn m<=aO zg m)zb(m&~aO)==0){ll w=Z0 62;M da=-1 Zk x=m;x;x&=x-1 Y8 zr x)zD qS Ze&m)Y;M q=m^(YY j)ZN z=val[q]+zX V[v Ze].o)*P[q]zD z<w){w=z;da=j zt val[m]=w;hG[m]=da;}bc a{O[aO],P[aO],{}}Zk m=aO;m;Y8 hG[m]zD j<0 ze a.v.qk(v Ze);m^=YY j;}Z5 qk(qW(a zv fK^=aO;}++hk;zw}qf bf(Z3 eo,qd<bc>&out,zy zb zL++fA zD eo zx==1){zp eo Zi;Z5 qk({Zb o,Zb p,{x}});zw}ZR qS Zk x:eo)qS zP x)Yw z=b6(qS,qp)Yk cb=z zx>1;zG cb){z=b6(qS,qa)zD z zx==1)J ir(eo,out,qq);sort(z Zp z ZO,[](Z3 a,Z3 b){J aR[a.front()][b.front()];})zg js;}qt++jk;for(Z4 v:z){qd<bc>p ZE bf(v,p,qq)ze for(Ya j:p){Z5 qk(qW(j zv qm(!cb&&out zx>=2&&qA(Z5 back(),out[out zx-2])){bc b=qW(Z5 back(zv Z5 pop_back zo Ya a=Z5 back zo a.O+=b.O;a.P+=b.P;a.v.insert(a.v ZO,b.v Zp b.v.qq(zv}}}zb cb)stable_sort(out Zp out ZO,qA);zw}qf jg(ag&q,zy zF)zb Zb l>1+(M)cU Zc.qh()||Zb r<n-(M)aR Zc.qh()ze zT z(n);iota(z Zp z ZO,1);qd<bc>eV;zG bf(z,eV,qq)Yl p zu at Zd zR for(Z4 b:eV)za x:b.v){at Zc=++p;Xd[p]=x;}
zb p!=n ze zF zI at Zc<Zb l||at Zc>Zb r ze zS Zc Zt)zb at Zc>=at Zf ze}q.qO zo zw}ql bp(zI n<20)J;ag z zD jg(z,zl+.028)&&z.c<=B){qo=z;qX(zm}}

M main(){read zo an.c=Z0 62;construct(0.)zD n>1){zz 65536 zf hd Za=log((i+.5)/65536.);zz 8&&(!ai||i<2)zf construct(fL()*.25)ZE ai)SP::bp zo zG ai){dK::fX zo construct(0.,qp);zG ai){qo=an;gN(bL*.8 zm zG ai)hM::aG(bL*.81)ZE ai)iY::eB(bL*.26);zG ai)iW::find(bL*.68 zm qo=an Yx zG ai)eM(zl,bL,qp)Zj ai Y1+.002<bL){iZ::eB zo Xa Yx ie(Q+n*85000.);X fr=.09;fj zo X bT=zl;eM(bT,bT+(bL-bT)*fr,qa);fU(bL);dL::fE(qa zm}Ya res=ai?aj:an;

zA printf("%d%c",res.a Za," \n"[i==n]zm
