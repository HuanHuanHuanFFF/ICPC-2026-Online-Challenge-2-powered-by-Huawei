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
#define Zk [b]
#define Zl ;za
#define Zm [u]
#define Zn zo zb
#define Zo [h]
#define Zp .qD(),
#define Zq a.a
#define Zr =read zo
#define Zs .suc
#define Zt .empty()
#define Zu zg za
#define Zv st.bW->
#define Zw za t zg t
#define Zx i-1
#define Zy .qg()
#define Zz zD<=n/8 zI za k zn k<256 zf k zt i=j*8+zs k
#define ZA zC=0 zc
#define ZB [1]
#define ZC -1;
#define ZD +1;
#define ZE zj 1,
#define ZF zE!
#define ZG fill(bV+l,bV+p zZ dj)
#define ZH ;zC=
#define ZI zA q;i++
#define ZJ [z]
#define ZK =qp;
#define ZL <-zV S/2
#define ZM .qq()
#define ZN .aN
#define ZO za s zg s
#define ZP template<
#define ZQ bitset<N>
#define ZR M x,M y
#define ZS ;ll
#define ZT .clear zo
#define ZU zf k
#define ZV zm qt
#define ZW zX po
#define ZX z zg z<2 zf z
#define ZY st.
#define ZZ 1LL<<
#define Z0 .emplace_back
#define Z1 qd<ll>
#define Z2 qb zU&
#define Z3 qb qh&
#define Z4 out.
#define Z5 =[&]
#define Z6 .qg zo
#define Z7 ;--
#define Z8 {},
#define Z9 zm zb
#define Ya qh&
#define Yb i+1
#define Yc d4()&
#define Yd beta*zk-250000,zh
#define Ye D>0?
#define Yf ;ql
#define Yg ;nth_element
#define Yh make_unique<array<array<i1,2>,N
#define Yi j-1
#define Yj zi M
#define Yk u.b=u.
#define Yl qo.
#define Ym long long
#define Yn k-1
#define Yo an.a
#define Yp ab::
#define Yq aF zL aF,
#define Yr [a]
#define Ys [2]
#define Yt =i;
#define Yu ;zD<
#define Yv ;qh
#define Yw ;qL zo
#define Yx ,i,s,j
#define Yy ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define Yz zw zb
#define YA zT a,
#define YB qt zb
#define YC ;qf
#define YD ,b,
#define YE (M i)
#define YF {};
#define YG zq M
#define YH [d]
#define YI ;random^=random
#define YJ ;qi
#define YK *aa
#define YL z3 zd j
#define YM a8<Y>(ae,ae+t,ae+u);qt za u
#define YN <=qq zf
#define YO ,0,
#define YP +1.e-13
#define YQ zg zB
#define YR zg ll
#define YS p[a+1]
#define YT n+1-
#define YU bJ>0?
#define YV all.cb
#define YW M k
#define YX M i,M
#define YY 1<<
#define YZ *p=zr
#define Y0 *64+qr
#define Y1 &&zl
#define Y2 q.a
#define Y3 +=100.*(exp(ad)-exp(cm))/
#define Y4 zg M
#define Y5 qe M
#define Y6 bR::
#define Y7 >=qq
#define Y8 ;j++
#define Y9 .ao
#define Xa zt y=
#define Xb zt j=
#define Xc za y zg y
#define Xd qo=aj
#define Xe qe qm
#define Xf f.qW.
#define Xg eB*jitter
#define Xh +n zZ
#define Xi (1)<<
#define Xj Zd,
#define Xk Zd Zd
#define Xl V Zf.
#define Xm Za Ze
#define Xn [Zx]
#define Xo Zc Zf
#define Xp [zr Za]
#define Xq Zb r
#define Xr V Za.
#define Xs Za=
#define Xt zS Zc ZN
#define Xu a Za
#define Xv Zb l
#define Xw l Za
#define Xx Zd zP
#define Xy z Za.
#define Xz zN<bH Za ZU Xb target Za Zg zE aY Ze==ay zq
#define XA (pp Zk-pp Yr)-ZW Zk-po
#define XB Za zE
#define XC Zd;
#define XD Zd Z8
#define XE V Ze.
#define XF Za;
#define XG [Yi]
#define XH [Yb]
#define XI Zb p
#define XJ zS Zc Zs
#define XK zb ix Ze>
#define XL za x zn x<=n;x++
#define XM l Ze
#define XN k,h YD
#define XO [p Yr]
#define XP Zb o
#define XQ ZF aF zW M qq zL
#define XR Z7 i
#define XS M a,M b,M
#define XT ;table Ze Zg=table Ze[k&(Yn)]+
#define XU pp YH-pp Zk
#define XV ZY ew
#define XW -=zV hB[aE]YK zE au&&h>qF-bu
#define XX c.t ZJ.
#define XY index Zo
#define XZ delta Zc
#define X0 dc=ZW YH-po Zk
#define X1 bY(b Yx)
#define X2 a Ze
#define X3 [p Ze]
#define X4 [p Za]
#define X5 Zc=
#define X6 Za Zm
#define X7 T Zi.
#define X8 ,l,r,cK,b5,k,f
#define X9 zU z(n);iota(z Zp z ZM,1)
#define Wa q.qE=v-bz
#define Wb ht Zm
#define Wc Zd=Z8
#define Wd Za zP
#define We &&ix Ze<=
#line 16 "RankJunction-pass1.cpp"
#define J return
#define M int
#define X double
#define Y false
#define qa continue
#define qb const
#define qc namespace
#define qd vector
#define qe inline
#define qf bool
#define qg value
#define qh auto
#define qi struct
#define qj count
#define qk push_back
#define ql while
#define qm void
#define qn static
#define qo cur
#define qp true
#define qq end
#define qr __builtin_ctzll
#define qs break
#define qt else
#define qu size
#define qv next
#define qw constexpr
#define qx include
#define qy start
#define qz last
#define qA before
#define qB first
#define qC right
#define qD begin
#define qE rank
#define qF second
#define qG unsigned
#define qH sizeof
#define qI using
#define qJ left
#define qK release
#define qL reset
#define qM assess
#define qN prev
#define qO weak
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
#define ze ;++i)
#define zf ;++
#define zg =0;
#define zh min(
#define zi )J Y;
#define zj =max(
#define zk max(
#define zl cpu()
#define zm );}
#define zn =1;
#define zo ();
#define zp M x=
#define zq )qa;
#define zr qo.a
#define zs __builtin_ctz(
#define zt ){M
#define zu ;}}
#define zv =0,
#define zw ));
#define zx J qp;
#define zy .qu()
#define zz X qq){
#define zA za i zg i<
#define zB za i=1 zc
#define zC za i
#define zD za j zg j
#define zE ;zb
#define zF za j
#define zG zb!
#define zH za x zn x zd x
#define zI zf j)
#define zJ ){zb
#define zK za t zn t zd t
#define zL =zh
#define zM zl>=qq zi
#define zN za k zg k
#define zO __builtin_popcount(
#define zP ={};
#define zQ .000002*
#define zR .set(
#define zS za y:V
#define zT qb ag&
#define zU qd<M>
#define zV ac::
#define zW )qs;
#define zX ll(
#define zY k,M h,M b,M e
#define zZ +1,
#define z1 +1)
#define z2 zC zn i
#define z3 zF zn j
#line 16 "RankJunction-short.cpp"
qI qc std;qI ll=Ym;qw M N=508;X bM=4.52;qe X zl{J clock()*(1./CLOCKS_PER_SEC zm qc hV{char e5[YY 16];zp 0,y zg Y5 qv(zJ x>=y){x zg y=(M)fread(e5,1,qH e5,stdin)ZF y)J 0;}J e5[x++];}ll read(qf f=Y zt c=qv zo ql(c<=32&&c)c=qv zo ll a zg ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qv(Z9 f zt k=1000;a*=k zE c=='.'){c=qv zo ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qv(zm}}J a zu uint64_t bq=14536031621304249141ULL;qe qR d4(){bq^=bq<<7;bq^=bq>>9;J(qR)bq;}Y5 aX(M n){J M((uint64_t(d4())*n)>>32 zm qe X fR(){J(d4()+.5)*0x1p-32;}qi aT{M g,e;};qe aT operator+(aT a,aT b){J{a.g+b.g,a.e+b.e};}qe aT operator-(aT a,aT b){J{a.g-b.g,a.e-b.e};}qi eL{M l,r,o,p;zU aN,suc;};M n,m ZS B,cV;X bS;eL V XC M Q;aT E Xk;M cv Xj nt;ZQ cW Xj aU XC M dl Zd YJ ag{M a Xx ll c Y4 g zv e zg qm qM(){c=cV;g=Q;e YR o YQ{zp Xu;c+=o*XI;o+=XP;aT s=E[a Xn]Zc;g+=s.g;e+=s.e zu X qg()qb{J(g==0&&n>1?-60.:log((X)zk g,1)))-c*bS-zQ e zu qo,aj,an;X ad=-1e60 YC ai=Y;qm read(){qI hV::read;n Zr ll L Zr B Zr bS=1./B;zB{Q+=read(1);eL&h=V XF h.o Zr h.p Zr cV+=L*h.p+read()*h.o;}zB YL)E Xm.g=read(1);zB YL)E Xm.e=read(1);m Zr z2<=m ze{M u=read(),v Zr V Zm Zs.qk(v);V[v]ZN.qk(u zm M cnt XC zB{Xr l Zr Xr r Zr zG(cnt Xs(M)V Za ZN zy))cv[nt++]Yt}zA n ze{zp cv XF Xv zj Xv,1+(M)cW Zc.qj(zw XJ){Xl l zj Xl l,Xv z1;cW Zf|=cW Zc;cW Zf X5 qp ZF--cnt Zf)cv[nt++]=y zu
zC=n ZC i>=0 XR){zp cv XF Xq zL Xq,n-(M)aU Zc.qj(zw Xt){Xl r zL Xl r,Xq-1);aU Zf|=aU Zc;aU Zf Zc ZK}++dl[Xq]zu qm qX(){zb Yl c<an.c)an=qo zE Yl c<=B){X v=Yl qg Zn v>ad){ai ZK aj=qo;ad=v zu}qc dM{qi jL{M u,d0 ZS fl;}YJ Cut{qd<jL>eQ[N+2];M fq[N+2],bY[N+2],q[N+2];qn qw M S zv T=N;qm eP(ZR,ll aF){eQ Zc.qk({y,M(eQ Zf zy),aF});eQ Zf.qk({x,M(eQ Zc zy)-1,0}zm qf bfs(){qV(fq YO qH fq);fq Zi zn q Zi Y4 h zv t zn ql(h<t){zp q[h++];for(Ya a:eQ Zc)zb a.fl>0&&!fq[a.u])fq[a.u]=fq Zc zZ q[t++]=a.u;}J fq[T];}ll push(M x,ll aF){zb x==T)J aF Zl&k=bY Zc;k<(M)eQ Zc zy ZU){jL&a=eQ Zc Zg zE a.fl>0&&fq[a.u]==fq Zc z1{ll z=push(a.u,zh aF,a.fl Yz z>0){a.fl-=z;eQ[a.u][a.d0].fl+=z;J z zu}fq Zc zg J 0;}qm eG(){ql(bfs()){qV(bY YO qH bY)Yf(push(S,ZZ 60)>0){}}}};Cut gL;M c5 Xj cU;X pr XC qm fL(Z2 s){ll O zv P=0 zf cU Zl x:s)O+=XP,P+=XI,c5 X5 cU,gL.eQ Zc.clear Zn s zy>1){gL.eQ Zi ZT gL.eQ Zd ZT za x:s){ll z=XI*O-XP*P Zj z>0)gL.eP(0,x,z);YB z<0)gL.eP(x,N,-z);Xt)zb c5 Zf==cU)gL.eP(x,y,ZZ 58 zm gL.eG zo zU a,b Zl x:s)(gL.fq Zc?a:b).qk(x);zG a Zt&&!b Zt){fL(a);fL(b);J zu X f=5.*P/(O+5.*P)Zl x:s)pr X5 f;}qm f3(){zU all(n);iota(all Zp all ZM,1);fL(all zm}qf jA(M l,M r,zz YW=r-l+1 zE k<2||k>20 Yj id Wc pr[21]=Z8 ok[21]zP M a[21];zA k ze{zp zr[l+i];a Xs x;id X5 YY i;}zA k ze{zp Xu;Xt)pr Za|=id Zf Yu k zI zb l+j>=Xv&&l+j<=Xq)ok Ze|=YY i;}
qb M L=YY k;qw ll gK=ZZ 61;qn ll f[YY 20];qn M gj[YY 20];qn qG char ga[YY 20];fill(f zZ f+L,gK);f Zi zg gj Zi Zu s zg s<L-1 zf s)zb f[s]!=gK zJ(s&8191)==0 Y1>qq Yj v=ok[zO s)]&~s Yf(v Xb zs v);v&=v-1 zE pr Ze&~s YG t=s|(YY j);eL&h=V[X2]ZS g=f[s]+zX gj[s])*h.p zE g<f Zh){f Zh=g;gj Zh=gj[s]+h.o;ga Zh=j zu}zb f[L-1]==gK Yj z=L ZC zC=r;i>=l XR Xb ga ZJ;z^=YY j;zr Xs X2;}zx}qm gT(X qq zt hv zv l zn z2<=n Y1<qq ze{hv zj hv,V Xp.r)Zj hv==i){jA(l,i,qq);l=Yb zu Yl qM zo qX(zm qc be{qI Bits=ZQ;qI U=uint64_t YJ Lot{U free[8]Z8 aJ Y4 qv Xj qN Xj high zv a2 zv qE zg qm open(){qv Zi zn zK){qv Zh=t ZD qN Zh=t ZC M q=t>>6;free[q]|=U Xi(t&63);aJ|=U Xi q;}qN[n+1]=n;}qm put(M x){M q=x>>6;U aA=free[q]&(~U(0)<<(x&63 zw zG aA){U qS=aJ&(~U(0)<<(q+1 zw zG qS){high=n ZD J;}q=qr(qS);aA=free[q];}M j=q Y0(aA);free[q]^=aA&-aA ZF free[q])aJ^=U Xi q;high zj high,j)zE j<=a2){--qE zE j==a2)a2=qN Ze;}qv[qN Ze]=qv Ze;qN[qv Ze]=qN Ze;}M qy(M d zJ d<=0)J 1 Yf(qE<d)++qE,a2=qv[a2]Yf(qE>d)--qE,a2=qN[a2];J a2+1 zu;Bits bB(qb M*er,YW zJ k<1||k>n)J YF M l=1,r=YT k;Bits iw,aN,dG;zA k ze{zp er XB iw Zc||aN Zc)J YF l zj l,Xv-i);r zL r,Xq-i)zE l>r)J YF iw zR x);aN|=cW Zc;dG|=aU Zc;}aN&=~iw;dG&=~iw zE(aN&dG).any())J YF M bk XD link Zd YF zB zG iw Za zJ aN Za)l zj l,Xr l z1 zE dG Za)r zL r,Xr r-k);M d=aN Za?1:Xr r;link Xs bk YH;bk YH Yt}zb l>r)J YF Lot p;p.open zo M m zv delta Zd{}Zl b zn b zd b){
zF=bk Zk;j;j=link Ze){p.put(dG Ze?n+1:XE l)zf m;}M h=b-k+1 ZF m||p.high<h zq
#line 77 "RankJunction-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zg t<=r zf t){v+=delta Zh ZF v&&t>=l)ans zR t zm J ans zu qc hS{qw M K=20;qI U=qG;M qJ Xj qC Xj cR Zd Xj bw Zd[K],bm Zd[K],aC Xj c1 Zd ZS av,eX,cH;M width YC gx(zz zB{zG(i&31)Y1>qq zi qh bB=be::bB(&i,1)zE bB.none()Yj a=1,b=n Yf(!bB Yr)++a Yf(!bB Zk)--b;qJ Xs a;qC Xs b;}fill(dl,dl Xh 0);zB{Xr l=qJ XF Xr r=qC Za zf dl[qC Za];}zx}ll eb[K]Ys[1024];qe ll at(M s,M c,M j){J cR[bw[s][c]][bw[s]Ze];}qf bg(zz width Y4 id Wc qU Wc used zg fill(aC,aC Xh 0);fill(c1,c1 Xh 0);zK){zH)zb Xv==t zt h=zs~U(used Yz h==K){width=K ZD J Y;}width zj width,h z1;id X5 h;used|=YY h;zF=t;j<=Xq zI bw Ze Zo=x;c1[Xq]|=YY h;}aC Zh=used;used^=c1 Zh;}zb zl>qq||!width zi ll lower=cV;zB z3<i zI{M u=Xr o*XE p,v=XE o*Xr p;M aj=(aU Xm||Xr r<=XE l)?u:(aU Ze Za||XE r<=Xr l)?v:zh u,v);lower+=aj;cR Xm zj 0,u-aj);cR Ze Za zj 0,v-aj Z9 lower>B zi qb M qu=YY width,aA=width/2,lo=YY aA,hi=qu>>aA;M cz[K+1]=Z8 bh zv f7 zg zU key(qu)Yu qu zI key Ze=cz[zO j)]++;zK){f7+=zO c1 Zh);qU Zh=bh;bh+=cz[t-f7];}zb zl>qq zi qw ll gK=ZZ 61;qd<qG char>dT(bh);Z1 ak[]={Z1(qu,gK),Z1(qu,gK)};zU aJ Ys;ak Zi Zi=lower;aJ Zi.qk(0);zK zJ zl>qq Yj a=(t-1)&1,b=1-a;aJ Zk ZT ll constant[K]Zl h zg h<width zf h)zb aC Zh>>h&1){zp bw Zh Zo,q zg Xt)zb Xl r>=t)q|=YY id Zf;bm Zh Zo=q ZS z zg YL)zb XE r>=t)z+=cR Zc Ze;constant Zo=z;z3<lo zI eb Zo Zi Ze=eb Zo Zi[j&(Yi)]+at(t,h,zs j zw
z3<hi zI eb Zo ZB Ze=eb Zo ZB[j&(Yi)]+at(t,h,aA+zs j)zm za s:aJ Yr){zG(++av&8191)Y1>qq zi ll qg=ak Yr[s];ak Yr[s]=gK;M ah=aC Zh&~s,cP=ah&c1 Zh zE cP zJ cP&(cP-1)zq ah=cP;}ql(ah){M h=zs ah);ah&=ah-1 zE bm Zh Zo&~s YG qv=(s|(YY h))&~c1 Zh zf eX ZS v=qg+constant Zo-eb Zo Zi[s&(lo-1)]-eb Zo ZB[s>>aA]zE v>B){++cH;qa;}zb v>=ak Zk[qv]zq zb ak Zk[qv]==gK)aJ Zk.qk(qv);ak Zk[qv]=v;dT[qU Zh+key[qv]]=h zu zb aJ Zk Zt zi}ag q=qo;M s zg zC=n;i XR zt h=dT[qU Za+key[s]];Y2 Xs bw Za Zo;s=(s|c1 Za)^(YY h zm q.qM Zn s||q.c!=ak[n&1]Zi||q.c>B Yj qE Xx zB{zp Y2 Za ZF x||x>n||qE Zc||Xv>i||Xq<i zi Xt)zG qE Zf zi qE Zc Yt}qo=q;qX zo zx}qm aG(zz zG gx(qq))J;qo=an;gT(qq)ZF ai)bg(qq zm}X a5 XC qm construct(X bP,qf iso=Y zt cnt Xj rem Xx X iZ Zd ZS O Xj P Zd ZH n ZC i>=0 XR){zp cv XF O X5 XP;P X5 XI;cnt X5 Zb aN.qu zo Ya s=Zb suc Zj s zy>1)sort(s Zp s ZM,[&](YX j){J O Za*P Ze<O Ze*P XF})Zl y:s)zb V Zf ZN zy==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a5 X5 iZ X5 5.*P Zc/(O Zc+5.*P Zc)+bP*(fR()-.5)zE iso)iZ X5 dM::pr Zc+bP*(fR()-.5);rem X5 dl Zc;}zK zt ax=t,q zg ql(ax<n&&(q+=rem[ax])<ax-t z1++ax;X key=-1.e80;M x zg YL)zG cnt Ze&&XE l<=t&&XE r<=ax&&iZ Ze>key){x=j;key=iZ Ze;}
#line 118 "RankJunction-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
M ix Xj po Xj pp Xj bv Xj a6 XC M sl Xj sr XC aT cM XC M gU XC Y5 le(M x){M v=bv Zc zE v)J v;v=Xv;Xt)v zj v,ix Zf z1;J bv X5 v;}Y5 ri(M x){M v=a6 Zc zE v)J v;v=Xq;XJ)v zL v,ix Zf-1);J a6 X5 v;}Xe bA(M l,M r,qf qL=Y zt*a=zr ZH l;i<=r ze{zp Xu;eL&h=V Zc;ix Zc Yt po Xs po Xn+h.o;pp Xs pp Xn+h.p;sl Xs i-h.l;sr Xs h.r-i;cM Xn=E[a Xn]Zc;zG qL){za u:h ZN)a6 Zm Zu u:h Zs)bv Zm zg}}cM[r]=E[a[r]][a[r+1]];}qm qL(){qV(bv YO qH bv);qV(a6 YO qH a6);bA(1,n,qp zm qe qf shift(M b,M c,M d){zG d)zx M*z=d>0?sr:sl;M h=abs(d);zF=b ZD j<=c zI zb z Ze<h zi zx}qe qf jW(XS d){zb b==a z1 J ri(zr Zk)>=d ZH b;i>a XR zJ sr Za<d-b zi zF:V Xp Zs)XK b We d zi}zx}qe qf d0(M a,M c,M d){zb c+1==d)J le(zr YH)<=a ZD zC=c ZD i<=d ze{zb sl Za<c-a zi zF:V Xp ZN)XK a We c zi}zx}qi cE{M a YD c,d ZS dc;aT dx;qe qf ok()qb{zb b==c zJ b-a<=d-c)J jW(a YD d)&&shift(c,d,a-b);J d0(a,c,d)&&shift(a YD d-c zm J jW(a YD d)&&d0(a,c,d)&&shift(b,c,d-c-(b-a)zm Xe hf(zt YZ zE b==c){dx=E XO[p[b+1]]+E[p Zk][p[d+1]]+E[p YH][YS]-cM Yr-cM Zk-cM YH;X0)*XA Yr)*(XU ZV{dx=E XO[p[c+1]]+E[p YH][p[b+1]]+E[p[c]][YS]+E[p Zk][p[d+1]]-cM Yr-cM Zk-cM[c]-cM YH;X0)*XA Yr)*(XU)+ZW YH-po[c])*(pp[c]-pp Zk)-ZW[c]-po Zk)*(pp YH-pp[c]zm}Xe apply(zt YZ;zp b-a,y=c-b,z=d-c;
zG y zJ x<=z){qQ(gU,p+a zZ x*4);memmove(p+a zZ p+b zZ z*4);qQ(p+a+z zZ gU,x*4 ZV{qQ(gU,p+b zZ z*4);memmove(p+a+z zZ p+a zZ x*4);qQ(p+a zZ gU,z*4 zm}YB x==z){z2<=x ze swap(p[a+i],p[c+i]ZV{qQ(gU,p+a zZ x*4);qQ(gU+x,p+c zZ z*4);memmove(p+a+z zZ p+b zZ y*4);qQ(p+a zZ gU+x,z*4);qQ(p+c+z-x zZ gU,x*4 zm Yl g+=dx.g;Yl e+=dx.e;Yl c+=dc zE y&&x==z){M u=po Zk,v=pp Zk;bA(a zZ b);u=po Zk-u;v=pp Zk-v Zl k=b ZD k<=c ZU){po Zg+=u;pp Zg+=v;}bA(c zZ d);}qt bA(a zZ d zm};X aa zn M gy Xj hJ Xk;qm il(X aq){X s zv s2 Y4 qj YQ{qh h Z5(M j){J E Xm.g-aq*zQ E Xm.e;};M t zg YL)zb i!=j&&!cW Xm&&Xr l+1<=XE r&&XE l<=Xr r z1{zb aU Xm&&(aU Za&cW Ze).any()zq hJ Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qj;}sort(hJ Za,hJ Za+t,[&](ZR){J h(x)>h(y zm);gy Xs t;}zb qj)aa zj 50.,sqrt(zk 0.,s2/qj-(s/qj)*(s/qj)))zm Y5 cZ(M h zt t=Yc 7 Zj t<2)J h zE t<5)J zh h,12)zE t==5)J zh h,4);J 1+aX(h zm Y5 length(){J 1+zs(Yc 0x3fff)|0x4000 zm qe qf gv(cE&u,M cr){M i=1+aX(n),x=zr XB cr<4){qf i9=Yc 1;M h=i9?ri(x)-i:i-le(x)zE h<1 Yj j=1+aX(cZ(h Yz i9){u.a=Zx;Yk c Yt u.d=i+j;}qt{u.a=i-j ZC Yk c=Zx;u.d Yt}zb cr>=2&&j>1){zb i9)u.c=u.d ZC qt Yk a+1 zu YB cr<8 zJ i==n Yj j=Yb+aX(cZ(n-i zw u.a=Zx;u.d=j Zj cr<6 zJ Yc 1)u.c=u.b zL i+length()-1,Yi);qt Yk c zj i,j-length()ZV{M l=length(),r=(Yc 1)?l:length Zn l+r>j-Yb zi Yk a+l;u.c=u.d-r zu qt{YW=gy Zc ZF k Yj v=hJ Zc[aX(zh k,8+aX(48)))];M j=ix[v]zE Yb==j zi
M t=length Zn Yb<j zJ Yc 1){u.a Yt Yk c=j ZC u.d zL n,j+t-1 ZV{u.a zj 0,i-t);Yk c Yt u.d=Yi zu qt{u.a=j ZC u.d Yt Yk c=(Yc 1)?zh Zx,j+t-1):zk j,i-t zm}zx}ll iR zv ij zv fU zg X hk[65536];qm eR(X qy,X ct,qf ak){zG(ct>qy))J;X dU=ak?2.5e8:aa*.65;X fP=ak?4e4:aa*.038 Zl h3 zg zf h3){X f=(zl-qy)/(ct-qy)ZF(f<1.)zW X T=dU*pow(fP/dU,f);zN<4096 ZU){cE v zf iR ZF gv(v,aX(ak?8:12))||!v.ok())qa zf ij;v.hf zo zG ak&&Yl c+v.dc>B zq X fe=ak?-X(v.dc):v.dx.g-zk Yl g,1000)*(zQ v.dx.e+v.dc*bS)Zj fe<0&&fe<T*hk[Yc 65535]zq v.apply()zf fU;qX Zn ak&&ai)J zu}alignas(64)M W Zd Xj aR XC X aq;qc hY{M lo Xj hi Xj k0 Xj delta Xk ZS y0 Xk;qm load(){XL zt a zv b YR z zg z2<=n;i++)zb i!=x zt c=Xr o*XI,d=XP*Xr p Zj cW Zc Za||Xr r<=Xv){++a;}qt zG aU Zc Za&&Xq>Xr l){XZ[b++]=c-d;z+=zk 0,d-c zm}k0 X5 a;lo Zc zj a,Xv-1);hi Zc zL a+b,Xq-1);sort(XZ,XZ+b);y0 Zc Yr=z Zl t zg t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+XZ Zh zu ll i8(ZR){M a zj lo Zc,lo Zf-1),b zL hi Zc,hi Zf-1)zE a>b)J ZZ 55 Yf(a<b zt t=(a+b)/2 Zj XZ[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZD qt b=t;}M d=aU Xo||Xq<=Xl l?0:zk 0,XP*Xl p-Xl o*XI);J max<ll>(d,y0 Zc Yr+y0 Zf[a+1]-d zm}M wk Xk;qm ie(){aq zj Yl g,1);M u Wc v Xx qn qf good Xk;zH)Zw<gy Zc zf t)good Zc[hJ Zc Zh]=qp Zl x zg x zd x)Xc zd y)W Xo=E Xo.g-lround(zQ aq*E Xo.e);hY::load zo
XL)zD<gy Zc Y8 Xa hJ Zc Ze;wk Xo=lround(zh aa*.47,hY::i8(x,y)*(aq*bS*.22)zw W Xo-=wk Xo;}za it zg it<3 zf it){zH zt a Xj t Zu y zn y zd y)zb good Xo)a[t++]=W Xo-v Zf Zj t zt h zL 3,(t-1)/5)Yg(a,a+h,a+t,greater<M>(zw u X5 a Zo zu za y zn y zd y zt a Xj t zg zH)zb good Xo)a[t++]=W Xo-u Zc Zj t zt h zL 3,(t-1)/5)Yg(a,a+h,a+t,greater<M>(zw v Zf=a Zo zu}u Zi=-accumulate(v zZ v Xh 0)/n;v Zi=-accumulate(u zZ u Xh 0)/n Zl x zg x zd x)Xc zd y)W Xo-=u Zc+v Zf-wk Xo;}alignas(64)float bP[8192];qe X jitter(){qR u=d4(),j=u&4095 zE j==4095)j=4096+((u>>12)&4095);J bP Ze;}Ym e6,ea,imps,aD;M d8[11]Xj ge=760,fN=97,je zn

qm fo(){za h zg h<=10 zf h)zH)d8 Zo X5 h==10?n:zh n,2+M(ge*(.22+h*.17)/x)zm M dO=1,fV=645,aI zv eT=5;X eU=.16,g4=.395 ZS eS zv eV zv eW zg qi Arm{M floor Xj qv Xj gf Xj ok XC}fW,g5;qc bR{M dD=7,span=99,capacity=3;X bL=.85,cO=.10,dB=0.,a9=.95 ZS fg,fC,jh,f6,gn YJ hT{M qj zv x[3],y[3];M bY(M j=0)qb{J j>=qj?-1:ix[x Ze];}M dw(M j=0)qb{J j>=qj?0:zk 0,-W[x Ze][y Ze]zm X hs()qb{qh v Z5 YE{J qY(dw(i)-cO YK,0.,a9 YK zm;J bL*v(0 zm qf apply(qb cE&q,M&p zt*a=zr;M r[7],m zv qN=ZC qh key Z5(M j){J aR[X2];};zA qj ze{M z=ix[x Za]zE a[z+1]==y Za){++jh;r[m++]=z zE qN<0)qN=z;}qt++f6;}qf aO=qN>=0&&key(qN)+dB YK<zh 0,key(p Yz aO){++fC;p=qN;}r[m++]=Y2;r[m++]=q.d;r[m++]=Y2+q.d-q.b zE q.b!=q.c)r[m++]=Y2+q.d-q.c;qj zg zA m ze{M z=r Za,v=key(z)zE z==p||v>=-cO YK YG j=qj zE j==capacity&&aR[x XG]<=v zq zb j==capacity)--j;qt++qj Yf(j&&aR[x XG]>v){x Ze=x XG;y Ze=y XG Z7 j;}x Ze=a ZJ;y Ze=a[z+1]zf fg;}J aO zu;}qc ac{qw M S=YY 23;M bU,iC Ys={51,51},br Ys;X hB Ys={.30,.08};Y5 code(M x){J(S/2-x)>>23;}Y5 jO YE{J i!=bU;}Y5 ik(M&a,M&b,M&c,M&d,M m zt r=code(m),aC=jO(r)ZF br[aC])J-1 Zj m==a)a+=r*S;YB m==b)b+=r*S;YB m==c)c+=r*S;qt d+=r*S;J aC;}qi hR{M*where,qA;}YJ hP{hR a[512];M used zg qm c5(M&x,M d){a[used++]={&x,x};x+=d;}qm iU(M b=0){ql(used>b){qh[p,v]=a[--used];*p=v zu qm dG(M&x zJ x<-S/2 zt r=code(x),k=jO(r);c5(x,r*S);c5(br Zg,-1 zm}};}qi eM{M f[3],g[3],hp;X bu=0.,bs=0.,dW,aF YC au;qm cQ(qb Y6 hT&wait,qf jF,YW=0){
hp=wait.qj;zA 3 ze{f Xs wait.bY(i);g Za zL 250000,wait.dw(i)zm au=(Y6 dD&2)&&(Y6 span<0?hp||k<-1-Y6 span:k<Y6 span);bs=jF?Y6 bL:0.;dW=Y6 cO YK;aF=Y6 a9 YK;bu=beta*zk g Zi+bs*qY(g ZB-dW,0.,aF),bs*aF)+.01;}qe X eP(XS c,M d,ZR,M z,M t=0 zt qN Ys=Z8 s zg zA hp&&s<2 ze{M h=f XB h!=a&&h!=b&&h!=c&&h!=d)qN[s++]=g XF}M j zL x,y),k zL z,t),l zj j,k),m zL zk x,y),zk z,t zw M ip=qY(-zh j,k)YO 250000),jF=qY(-zh l,m)YO 250000);M p zj{jF,zh qN Zi,ip),qN ZB});J beta*(zk 0,qN Zi-ip)+bs*qY(p-dW,0.,aF)zm M ae;X beta,eB,dS;X ap,qF;cE qW,bi;M qv,aH;Xe gM(X h,XS c,M d,M nx){zb h>ap){qF=ap;bi=qW;aH=qv;ap=h;qW.a=a;qW.b=b;qW.c=c;qW.d=d;qv=nx;}qt{qF=h;bi.a=a;bi.b=b;bi.c=c;bi.d=d;aH=nx zu ZP qf reverse>Xe a8(XS d){++aD;M YZ;zp W XO[p[b+1]],y=W[p Zk][p[d+1]],z=W[p YH][YS];M qO zL x,zh y,z)),aE=-1 zE qO ZL){M jK zg aE=zV ik(x,y,z,jK,qO);qO zL x,zh y,z Yz aE<0||qO ZL)J;}ll X0)*XA Yr)*(XU)zE Yl c+dc>B)J;X h=x+y+z-aR XO-aR[p Zk]-aR[p YH]-Yd 0,qO))-dS*dc+Xg Zn aE>=0)h XW)h+=eP(a YD b,d,x,y,z)Zj h>qF)gM(h,a YD b,d,qO==x?a:qO==y?d:a+d-b zm ZP qf reverse>Xe ff(YX j){++aD;M YZ;zp W[p Xn]X3,y=W X3[p XH];M z=W[p XG]X4,t=W X4[p[j+1]];M qO zL zh x,y),zh z,t)),aE=-1 zE qO ZL){aE=zV ik(x,y,z,t,qO);qO zL zh x,y),zh z,t Yz aE<0||qO ZL)J;}
ll dc=ZW Ze-po Za)*(pp Za-pp Xn)-ZW Za-po Xn)*(pp Ze-pp Za)+ZW Ze-po XG)*(pp XG-pp Za)-ZW XG-po Za)*(pp Ze-pp XG)zE Yl c+dc>B)J;X h=x+y+z+t-aR[p Xn]-aR X4-aR[p XG]-aR X3-Yd 0,qO))-dS*dc+Xg Zn aE>=0)h XW)h+=eP(Zx,i,Yi,j,x,y,z,t)Zj h>qF)gM(h,Zx,i,Yi,j,qO==x?Zx:qO==y?i:qO==z?Yi:j zm ZP M bJ>Y5 gJ(Arm&f,qb M*ax,M iN){qb zp YU ae:n-ae,qz=n-x;M YZ;M iE Xj eZ Xj cB Xj in XC M gV=n,hh=n,gf=n Zl t zn t<=qz zf t zt i=x+t,j=YU i:YT i;M a=YU i:n-i,b=ae;M jz=YU W[p Zk][YS]:W XO[p[b+1]];M bk=YU W XO[p[b+1]]:W[p Zk][YS];f.ok Zh=jz-(aR XO/2)>=iN;in Zh=bk-(aR XO/2)>=iN;M qJ=YU sl Ze:sr Ze,qC=YU sr Ze:sl Ze;iE Zh=gV zL gV,qC);f.floor Zh=hh zL hh,qJ);M z=qJ Zl y:(YU V X3 ZN:V X3 Zs)){M s=(YU ix Zf:YT ix Zf)-x zE s>0)z zL z,s-1);YB bJ<0)gf zL gf,-s zm eZ Zh=z Zj bJ<0)f.gf Zh zL gf,hh zm M cv zv a7=qz zZ qv=qz zZ qj Y4 b9 Zd Zl t=qz;t>=1 Z7 t){f.qv Zh=qv zE f.ok Zh)qv=t;b9 Zh=a7 zE in Zh)a7=t;}f.qv Zi=qv Zl t=qz ZC t>=1 Z7 t){zb eZ[t+1]<t)cB[cv++]=t ZD ql(cv&&eZ[cB[cv-1]]>=t)--cv;M qq zL t+zh iE Zh,ax Zh),cv?cB[cv-1]-1:qz);qj+=qq-t zE f.ok Zh){zb bJ>0)za u=t ZD u YN u)YM=t ZD u YN u)a8<qp>(ae-u,ae-t,ae ZV{zb bJ>0)za u=b9 Zh;u<=qq;u=b9 Zm)YM=b9 Zh;u<=qq;u=b9 Zm)a8<qp>(ae-u,ae-t,ae zm}J qj;}Xe fj(qb M*ax zt iN=M(-aa*(eU+fR()*(g4-eU)zw
++eS ZS qA=aD;M qj=gJ<1>(fW,ax,iN);qj+=gJ<-1>(g5,ax,iN);M aF=n-ae Zl t zn t<=ae zf t){Yq g5.gf Zh)Yf(aF&&fW.floor[aF]<t)--aF XQ ax Zh,aF);qj+=qq zE g5.ok Zh){za u zn u YN u)a8<Y>(ae-t,ae,ae+u ZV za u=fW.qv Zi;u<=qq;u=fW.qv Zm)a8<Y>(ae-t,ae,ae+u zm aI=(aI*15+qj)/16;eV+=aD-qA;eW+=qj;}qm scan(){qF=ap=-1e100;qb M*ax=d8[aX(1000)<je?10:aX(10)];qb zp ae;M YZ zE aX(100)<fN){zC ZE x);i<=zh x zZ n)ze{M l=le(p Za),r=ri(p Za);zF=l;j<=r zI{zb j<Zx zJ ri(p Ze)<i zq ff<qp>(j,i Z9 j>Yb zJ le(p Ze)>i zq ff<Y>(i,j zm}}}zb dO==2||(dO&&aI>=fV&&aX(100)>=eT)){fj(ax);J;}ll ga=aD;M aF=n Zl b=x ZD b<n zf b){Yq sr Zk)XQ b+zh aF,ax[b-x]),n)Zj le(p[b+1])>x+1 zq a8<Y>(x YD b z1 Zl d=b+2;d YN d zJ sl YH<b-x zW qf bad=Y;zF:V[p YH]ZN)XK x We b){bad ZK qs;}zb bad zW a8<Y>(x YD d zm}aF=n Zl b=x ZC b>0 Z7 b){Yq sl[b+1])ZF aF zW M beg zj b-zh aF,ax[x-b]),0)zE ri(p Zk)<x zq a8<qp>(b-1 YD x)Zl a=b-2;a>=beg Z7 a zJ sr[a+1]<x-b zW qf bad=Y;zF:V[YS]Zs)XK b We x){bad ZK qs;}zb bad zW a8<qp>(a YD x zm}aF=n Zl a=x ZC a>=0 Z7 a){Yq sr[a+1]);zF:V[YS]Zs)XK x)Yq ix Ze-x-1)XQ n,x+zh aF,ax[x-a]zw za d=x ZD d YN d zJ sl YH<x-a zW a8<Y>(a,x,d zm}aI=(15*aI+M(aD-ga))/16 zu;M cl=36,eu=9,db=6 ZS ek zv ej zv du Y4 bo=3,dK=100 ZS iF,iD,hw,rok;ZP M D>qf cy(eM&f,qb cE*aG=nullptr){qb zp Ye f.ae:n-f.ae;M YZ;
qh aC=[]YE{J Ye i:YT i;}Yv node Z5 YE{J p[aC(i)];}Yv aq Z5(YX j){J Ye W X4[p[j+1]]:W[p[n-j]][p[n-Yb]];}Yv rm=[]YE{J Ye sr Za:sl[YT i];}Yv lm=[]YE{J Ye sl Za:sr[YT i];}YJ hQ{M a,c,v,w;X key;};hQ dA[10];M qj zg qh cv Z5(M a,M c){zG rm(a z1)J Zj Ye le(p[c+1])>a+1:ri(p[n-c])<n-a)J;M v=aq(a,c),w=aq(c,a)zE aG zt qO zL v,w)Zj qO>=-zV S/2||zV code(qO)!=zV bU||!zV br Zi)J;qO==v?v+=zV bU*zV S:w+=zV bU*zV S zE zh v,w)ZL)J;dA[qj++]={a,c,v,w,0.};J;}zb zh v,w)ZL)J;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zh 0,zh v,w))*.83+f.Xg Zn qj==db&&key<=dA[qj-1].key)J;M dh=qj<db?qj++:qj ZC ql(dh&&dA[dh-1].key<key){dA[dh]=dA[dh-1]Z7 dh;}dA[dh]={a,c,v,w,key};}zE aG){++iF;M h[]={aG->a,aG->a+aG->d-aG->b,aG->d}Yu 3 zI za k=j ZD k<3 ZU){M a=Ye h Ze:n-h Zg,c=Ye h Zg:n-h Ze zE(bo==3||x==a||x==c)&&c>=a+2&&c<n)cv(a,c zm}YB x<n){za c=x+2;c<n zf c)cv(x,c)Zl a zg a<x-1 zf a)cv(a,x zm M ml Xj mr Zd YC gD=Y Zl u zg u<qj zf u){++ej Yv[a,c,v,w,ignore]=dA Zm;M di=c-a,hD=a,hi=c Zl d=c ZD d<=zh n,c+cl)zf d){zb lm(d)<di zW qf bad=Y zE d>c z1 za y:(Ye V[node(d)]ZN:V[node(d)]Zs)){M t=aC(ix Zf)zE t>a&&t<=c){bad ZK qs zu zb bad zW hi=d;}zb hi==c zq ml[c]=mr[c]=n ZH c ZC i>a XR){ml Za zL ml XH,lm(Yb zw mr Za zL mr XH,rm(i z1 zm M dz=n;M ox=Ye po[c]-po Yr:po[n-a]-po[n-c];M px=Ye pp[c]-pp Yr:pp[n-a]-pp[n-c]Zl b=a ZD b<=zh c-1,a+cl)zf b){dz zL dz,rm(b zw zG dz zW
za y:(Ye V[node(b)]Zs:V[node(b)]ZN)zt t=aC(ix Zf)zE t<=c)hD zj hD,t Z9 hD>b YG qq zL{hi,b+dz,b+di+mr Zk})Zl d zj c zZ b+di-ml Zk);d YN d zJ b==a+1&&d==c+1 zq++du;hw+=aG!=nullptr;M oy=Ye po YH-po Zk:po[n-b]-po[n-d];M py=Ye XU:pp[n-b]-pp[n-d]ZS dc=D*(zX px)*oy-zX ox)*py)zE Yl c+dc>B YG m=aq(b,d),t=aq(d,b);M qO zL zh v,w),zh m,t Yz qO ZL zq X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dS*dc-f.Yd qO,0))+f.Xg Zn aG){++rok;z-=zV hB Zi YK;}zb f.au&&z>f.ap-f.bu)z+=Ye f.eP(a YD c,d,v,w,m,t):f.eP(n-d,n-c,n-b,n-a,v,w,m,t)zE z>f.ap){f.bi=f.qW;f.aH=f.qv;f.qF=f.ap;f.ap=z;gD=qp Zj D>0){Xf a=a;Xf b=b;Xf c=c;Xf d=d;}qt{Xf a=n-d;Xf b=n-c;Xf c=n-b;Xf d=n-a;}M where=qO==v?a:qO==w?a+d-b:qO==m?d:a+d-c;f.qv=Ye where:n-where zu}}zb aG&&gD)++iD;J gD;}qc bZ{X out Xj in Xj err YR gt zv ez zg qi i3{M x,y,w;X qg;};i3 fv[128];M qj zv h8=2100,qz Y4 fB Zd Xj jP zn X gr=.039,aY=.1,dw=.25,gQ=.03;qm init(){ZA qQ(fB Za,W Za,qH W Za zm qm sample(YW,X qg){zp zr Zg,y=zr[k+1];fv[qj++]={x,y,fB Xo,qg};}qm cI(qf eC){X bj=fv[qj-1].qg ZH qj ZC i>=0 XR){qh[x,y,w,qg]=fv XB Yb<qj||!eC){X gap=(bj-qg)*aq;X c2=(-w+out Zc+in Zf)zE c2>aY YK){X e=qY(gap-c2,-aa,aa)zf gt;err+=abs(e);out X5 qY((1.-gr*gQ)*out Zc+gr*e,-dw YK,dw YK);in Zf=qY((1.-gr*gQ)*in Zf+gr*e,-dw YK,dw YK zm}bj zj bj,qg zm qj zg}qm sync(zJ ea-qz<h8)J zf ez;qz=ea;M x Xj y XC ZA x Xs M(out Za),y Xs M(in Za);
ZA zD zd j)W Xm=fB Xm-x Za-y Ze;M YZ;ZA aR X4=W X4[p XH]zu qc dk{qw M gW=4096,hU=gW*4,gY=8192;qI U=uint64_t YJ bG{U a[8]YF qm set YE{a[i>>6]|=U Xi(i&63 zm qm hd YE{a[i>>6]&=~(U Xi(i&63)zm qf cb YE qb{J(a[i>>6]>>(i&63))&1;}qf aW(qb bG&b)qb{U v zg zD<8 zI v|=X2&b.X2;J v!=0 zu YJ aZ{bG ao,aS;U aN[16],qP;M d,bk,g3 YC dp;}YJ eJ{ll dc;X val;float qE;M qN,ib,k,qv;};aZ GA[gW],GB[gW];eJ ce[hU],aJ[gW];M cA Zd[gW],aC[gY],bf,a3;bG bT Xj qK Xj jb Xj b6 XC M cj Zd Xj cnt XC U bQ Xj op Xj table[64][256];X w Zd Xj eh Xj cN,g9,cK=-1.25,fm=-.22,gamma=-.11,iB=-.016 YC d0;M bp=7,fI zg X aK zv f9=89;X used=0.,jk=.862;M cq=640,bn=120,ax=12,fz zn Y5 rk(M x){J d0&&x?YT x:x;}ll hC zv hj zv iH zv gw zv el zv hF zg X aQ,ep;ag aB;M hH Xj gO Xj iz Xj gu Zd YC de=Y;X ci=.285,shift=0.,g7 XC qm aH(){shift=0.;zK){zp aB.a[rk(t)],k=rk(ix Zc);hH Zh=k;gO Zg=t;iz Zg=hH[t-1];gu[hH[t-1]]=k;}gu[hH[n]]zg ZA{X v zj cN,w Za[gu Za]);g7 Xs v;shift+=ci*(v-eh Za zm}qe X dv(YW,qb bG&r){zp gu Zg;X a=k==n||r.cb(k z1?eh Zg:cN;X b=!x||r.cb(x)?g7 Zg:cN;J a+ci*(b-a zm Y5 gH(qb aZ&z,M t,YW){J z.g3+z Y9.cb(hH Zh)-(gO Zg<=t zm qm cQ(zt YZ;aZ&ar=GA Zi;ar zP ar.dp ZK ar.bk zg aJ Zi={0,0.,0.f YO 0 YO-1};a3 zn X q=zQ zk Yl g,1);g9 zj Yl g,1)*bS;cN=0.;U x=1399123439;ZA{qK Wd jb Wd bT Wd b6 Wd cnt Za Y4 u=p[rk(i)];op Xs d0?(U(V Zm.o)<<32)+V Zm.p:(U(V Zm.p)<<32)+V Zm.o;x^=x<<13;x^=x>>7;x^=x<<17;bQ Xs x;zD zd j){
M v=p[rk(j)];M r=d0?E[v]Zm.e:E Zm[v].e;w Xm=(d0?W[v]Zm:W Zm[v])+lround(zQ aq*r)-q*r Zj w Xm>=aa*cK||j==i z1 b6 Za zR j zm eh Xs w Za[i==n?0:Yb];cN+=eh XF}cN=cN/(n z1+fm YK;aH zo zB{M u=p[rk(i)];qb eL&h=V Zm;jb[d0?YT h.l:h.r]zR i);qK[zk d0?YT h.r:h.l,i-bn)]zR i);Z3 bm=d0?h Zs:h ZN Zj bm Zt)ar.aS zR i)Zl v:bm){M j=rk(ix[v])ZF bT Za.cb(j)){bT Za zR j);cj Ze[cnt Ze++]=i zu ar Y9 zR i);ar.qP^=bQ XF}aJ Zi.val=shift-dv(0,ar Y9)Zl t=2;t zd t)za q zg q<8 zf q)qK Zh.a[q]|=qK[t-1].a[q];U bh zg YL){zG(j&31))ar ZN[j/32]=bh;bh+=op Ze;}Zz)XT(i<=n?op Za:0 zm}qe U qA(qb aZ&g,YW zt i=k>>5,b=i*4;qG r=qG(g Y9.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g ZN Za+table Zk[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gX{X ci=.41,aF=1.25;float bj Xk;qm init(){zB{zp zr[rk(i)],r=d0?YT Xv:Xq ZS aj Zu t=n;t>=i Z7 t zJ t<r&&!bT[t+1].cb(i)){aj+=zX M(op Za))*M(op[t+1]>>32)-zX M(op Za>>32))*M(op[t+1]);aj zj aj,0LL ZV aj zg bj Zh Xs float(ci*zh aF YK,g9*aj)zm}}qe X fM(qb aZ&g,M t,M qB){zb qB>t)J 0.;X q=0. ZH qB>>6;i<=(t>>6)ze{U aA=g Y9.Xu zE i==t>>6)aA&=~U(0)>>(63-(t&63 zw ql(aA){q+=bj Zh[64*i+qr(aA)];aA&=aA-1 zu J q zu qe float iS(){zb bf<=cq)J-1e30f Yg(ce,ce+cq,ce+bf,[](qb eJ&a,qb eJ&b){J a.qE>b.qE;});bf=cq;J ce[cq].qE;}qf optimize(zz X cm=ad;cQ zo gX::init zo aZ*au=GA,*qv=GB;
zK zJ zM bf zg float df=-1e30f Zl g zg g<a3 zf g){zG(g&255)&&zM aZ&z=au[g]zf iH;M f zv al zg zA 8 ze{U aA=z Y9.Xu ZF f&&aA)f=i Y0(aA);U d=aA&jb Zh.Xu zE d){zb al||(d&(d-1))){al=ZC qs;}al=i Y0(d zm}zb al<0 zq zb t-f>bn zJ al&&al!=f zq al=f;}X jd=gX::fM(z,t,f);M d=z.d+z Y9.cb(t)Yv eP Z5(YW){++hC;M nd=d-(k<=t),bd=gH(z,t,k)zE zh nd,bd)>ax)J;U a=qA(z,k)ZS fe=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32);X val=-1e100;M jx=-1 Zl h=z.bk;h>=0;h=aJ Zo.qv){++hj;X r=aJ Zo.val+w[aJ Zo.k]Zg zE r>val)val=r,jx=h;}val-=g9*fe zE z Y9.cb(Yn))val+=(1.-ci)*(cN-eh[Yn]);M b=iz Zg zE z Y9.cb(b))val+=ci*(cN-g7 Zk)zE t==n)val+=w Zg Zi-dv(k,z Y9);X jS=de?nd+ci*(bd-nd):X(zh nd,bd zw float a5=val+jd-(k<=t?gX::bj Zh Zg:0.f)+aa*jS*(gamma+iB*jS)Zj fz&&((k==t&&z.dp)||(k==hH Zh&&!z.g3)))a5=1e30f zE a5<df)J;ce[bf++]={aJ[jx].dc+fe,val,a5,jx,g,k,nd}zE bf==hU)df=iS(zm zE al){zb z.aS.cb(al)&&qK Zh.cb(al))eP(al ZV{zA 8 ze{U aA=z.aS.Xu&qK Zh.Xu ZF aA zq zb cK>-9.){U g8 Zu h=z.bk;h>=0;h=aJ Zo.qv)g8|=b6[aJ Zo.k].Xu zE i==f/64)g8|=U Xi(f&63);aA&=g8;}ql(aA zt k=i Y0(aA);aA&=aA ZC eP(k zm}}}zG bf zi iS zo gw+=bf Zj t==n zW qV(aC YO qH aC);a3 Zu h zg h<bf zf h){qh u=ce Zo;YW=u.k;cA Zh Zo=(u.qN<<9)+k;qb aZ&z=au[u.ib];bG r=z Y9;r.hd(k);U qP=z.qP^bQ Zg;M dh=qP&(gY-1)Yf(aC[dh]){Ya cm=qv[aC[dh]-1]Zj cm.qP==qP&&!memcmp(&cm Y9,&r,qH r)zW dh=(dh z1&(gY-1 zm zG aC[dh]){aZ&y=qv[a3];aC[dh]=++a3;y=z;y.qP=qP;y Y9=r;y.g3=gH(z,t,k);
y.d=u.qv;y.bk=ZC y.dp=!y.d;y.aS.hd(k);zA cnt Zg ze{M v=cj Zg Za ZF r.aW(bT[v]))y.aS zR v zm zC=(k>>5)ZD i<=n/32 ze y ZN Za-=op Zg;}aZ&y=qv[aC[dh]-1];u.qv=y.bk;y.bk=h;u.val-=dv(k,r);aJ Zo=u;}swap(au,qv zm++el;aQ=-1e90;M at=ZC zA bf ze zb ce Za.val>aQ&&Yl c+ce Za.dc<=B)aQ=ce Za.val,at=i zE at<0 zi ag cC=qo;cC.a[rk(n)]=zr[rk(ce[at].k)]ZH n-1,h=ce[at].qN;i XR zt z=cA Za Zo;cC.a[rk(i)]=zr[rk(z&511)];h=z>>9;}cC.qM Zn cC Zy>ad+1e-14){++hF;aj=cC;ad=cC Z6 ep Y3(Q+100000*(n-1)zm zx}qf cf=Y;qm fZ(X am){zG cf&&am>=.25){aB=aj;cf=qp zu qm final(zz X qD=zl Zj qD+.004 Y7)J;Xd Yw aK=0. ZF cf)aB=qo;zB{zp zr XF aK+=zh i-le(x),120)+zh ri(x)-i,120 zm aK*=.5/n zE aK>f9)J;X ct=qD+(qq-qD)*(aK>53?.55:.92);X hg=sqrt(480./n)*qY(sqrt((ct-qD)/.49),.25,1.1);M qU=qY(M(cq*hg),64,1800),dC zg X et=0.;zA bp ze{X a=zl,qJ=ct-a Zj qJ<.004||dC>=3 zW d0=(i+fI)&1;Xd Yw de=i>=3;cq=qU zE i>=2){cq=qY(M(qU*(.72+fR()*.93)),64,2048);bn=43+aX(137);cK=-.95-.55*fR zo gamma=-.038-.14*fR zo fm=-.095-.215*fR zo iB=-.004-.018*fR(Z9 et>0 zJ qJ<et*74 zW cq zL cq,M(zh 3000.,qJ*.82/et))zm X c5=ad ZF optimize(ct)zW X d9=(zl-a)/cq;et=et?.4*et+.6*d9:d9 zE ad>c5+1e-14)dC zg qt++dC;}used+=zl-qD zu qc h1{X qg Xj hI;X cY(M t){J qY(.83*qg Zh,-.65 YK,.65 YK zm qm jq(M t,X qv){X y zj 0.,qv)-zk 0,-W[zr Zh][zr[t+1]]);X a=qY(y,-2. YK,2. YK);hI+=.0017*(a-hI);qg Zh+=.116*(a-hI-qg Zh zm}qc as{M dD=1,gd=5;X dB=.09,h9=.35,gA=.14,hx=.69 ZS gg,gq,gD,en;
qi fT{cE a4,other;M bl,qU,qj;X aE,g3 YC aw;qm reverse(zV hP&ds){ds.iU(qU);M a=a4.a,b=a4.b,c=a4.c,d=a4.d;cE m{a,a+d-c,a+d-b,d YO{}};m.hf zo m.apply zo zC:{a YD c,d})aR Xp=W Xp[zr XH]Z7 bZ::qj zu;}M em=7;X ic=.275,jg=.067,iW=.94;X jf=.47,jB=.59,eA=.024,f6=.32;X f4=1.,jv=.50,iV=1.012,ei=2.3,d9=.8;M ja=9,h4=43,f5=40,gz=3;qc eD{qw M K=4;M aL Xj aY Xj ay,hK Xj target Zd Xj bH XC M q,cu[K]Xj qu[K]YC cF YE{Xz zG aL Ze){aL Ze Yt J qp zu Xz aY Ze=ay zE cF(aL Ze)){aL Ze Yt J qp zu J Y;}qf gF(qf){zB{aL Xs hK Xs bH Za zg zF=i ZD j zd j){zp zr Za,y=zr Ze zE aU Xo||Xq<=Xl l)target Za[bH Za++]=j zu zC=n;i XR){++ay;cF(i zm q YQ zb aL Za)hK[aL Za]Yt qt++q Zj q>K||q<2 zi q YQ zG aL Za){qu[q]zg zF Yt j;j=hK Ze)cu[q][++qu[q]]=zr Ze zf q;}J qp zu qc hX{qI fS=qG char;qw X dj=-1e90;qw M aF=80000000;M d[4],x[4]Xj ch Xj r Xj O[4]Xj P[4]Xj lo[4]Xj hi[4]XC M gG[4][4]Xj qy[4]Xj cI[4]Xj beg Xj L Xj H XC M jQ Zd Xj cv Zd Xj ay Zd Xj fD Xj qJ[4][4]Xj qC[4][4]Zd YJ jM{M r zv m zv c zg unique_ptr<X[]>e5;unique_ptr<M[]>eg;unique_ptr<fS[]>qT;qm reserve(XS t){zb r<a)e5.qL(),e5.qL(new X[r=a])zE m<b)eg.qL(),eg.qL(new M[m=b])Zj c<t)qT.qL(),qT.qL(new fS[c=t]zm}dP;X a Zd Xj b Zd Xj z Zd Xj w Zd Xj co;M hN,av,iG,used;qe X dy(M i,YW,M y){J co*(zX O Za[d Za]-O Za Zg)*Xl p-zX P Za[d Za]-P Za Zg)*Xl o zm qm d6(M dZ zt id[]={0,1,2,3};
zA eD::q ze zD<i zI zb eD::qu[id Za]>eD::qu[id Ze])swap(id Za,id Ze);zA 4 ze{d Xs i<eD::q?eD::qu[id Za]:0 Zl u zn u<=d Za zf u){M y=x X6=eD::cu[id Za]Zm;ch Zf Yt r Zf=u;O X6=O Za[u-1]+Xl o;P X6=P Za[u-1]+Xl p zu zA 4 ze{za u zn u<=d Za zf u Xa x X6;lo X6 zj Xl l,lo Za[u-1]z1 Yu 4 zI gG Xm Zm=gG Xm[u-1]Zl p:V Zf ZN)gG Za[ch[p]]Zm zj gG Za[ch[p]]Zm,r[p]zm hi Za[d Za]=n Zl u=d XF u Z7 u)hi Za[u-1]zL V[x X6].r,hi X6)ZC}M m YQ{M y=zr XF fD Zf=i zE ch Zf)beg[++m]Yt}beg[m+1]=n ZD z3<4 zf j zt k Zu u zg u<=d Ze zf u){zb u>dZ)lo Ze Zm zj lo Ze Zm,fD[x Ze[u-dZ]])zE u+dZ<d Ze)hi Ze Zm zL hi Ze Zm,fD[x Ze[u+dZ+1]]-1)Yf(k<d Zi&&gG Zi Ze[k+1]<=u)++k;qy Ze Zm=gG Ze Zi Zm;cI Ze Zm=k zu z2<4 ze z3<4 zI zb i!=j zt a zv b Zu u zg u<=d Za zf u){ql(a<=d Ze&&(hi Ze Yr<lo X6||a<gG Xm Zm))++a Yf(b<d Ze&&lo Ze[b+1]<=hi X6&&gG Ze Za[b+1]<=u)++b;qJ Xm Zm=a;qC Xm Zm=b zu M l zv h zg zC zg i<=m ze{ql(h<d Zi&&lo Zi[h+1]-h-1<=i)++h Yf(l<d Zi&&hi Zi[l]-l<i)++l;L Za zj l,beg[zk 0,i-dZ)]-i);H Za zL h,beg[zh m,i+dZ)+1]-1-i zm X g ZE Yl g);co=g*bS Yv ak Z5(M u,M v){J E Zm[v].g-zQ g*E Zm[v].e;}Zl v zn v zd v){X qU=ak(x[ch[v]][r[v]-1],v)Zl u zg u zd u)w Zm[v]=ak(u,v)-qU;}za u zg u zd u)zN<=d Zi ZU){a Zm Zg=w[x Zi Zg]Zm;b Zm Zg=w Zm[x Zi Zg];z Zm Zg=dy(0,k,u zm}qI D2[[gnu::vector_size(16)]]=X;qI I2[[gnu::vector_size(16)]]=Ym;qe D2 load(qb X*p){D2 v;qQ(&v,p,16);J v;}qe I2 gm(qb ll*p){I2 v;qQ(&v,p,16);J v;}
Xe store(qm*p,Z3 v){qQ(p,&v,16 zm qe D2 mx(D2 x,D2 y){J x>y?x:y;}X bg(M dZ,ag&out,zz av=iG=used=hN zg zG eD::gF(Y)||eD::q>4){hN=2;J dj;}d6(dZ);M K=d Zi zZ A=d ZB zZ B=d Ys zZ C=d[3]zZ sz=B*C*K;dP.reserve(4*sz,A*B*C,zh aF,A*sz zw X*e5=dP.e5.get zo M*eg=dP.eg.get zo fS*qT=dP.qT.get zo qV(ay,-1,qH ay);M v[4]=Z8 da[]={0 YO C,1}Zl&u=v ZB;u<A zf u)za v2=qJ ZB Ys Zm;v2<=qC ZB Ys Zm zf v2){v Ys=v2 Zl v3 zj qJ ZB[3]Zm,qJ Ys[3][v2]),e zL qC ZB[3]Zm,qC Ys[3][v2]);v3<=e zf v3){zG(iG++&1023)Y1 Y7){hN zn J dj;}v[3]=v3;M h=u+v2+v3;M l=L Zo,p=H Zo,id=v2*C+v3;z2<4 ze{M j=v XF l zj l,zk qy Xm,lo Xm-h zw p zL p,zh cI Xm,hi Xm-h)Z9 l>p zq zb av+p-l+1>aF){hN=3;J dj;}eg[u*B*C+id]=av-l;fS*ir=qT+av;av+=p-l ZD ll hL XC qV(hL+l YO(p-l z1*qH(ll zw X*gI=e5+id*K;M qz[]={0,x ZB Zm,x Ys[v2],x[3][v3]};z2<4 ze{X*bV=gI+i*sz ZF v Za){ZG ZF h)bV Zi zg qa;}M j=v2-(i==2),k=v3-(i==3)Zj ay Ze Zg!=u-(i==1)){ZG;qa;}M ll zj l,jQ Ze Zg),rr zL p,cv Ze Zg)Zj ll>rr){ZG;qa;}fill(bV+l,bV+ll,dj);fill(bV+rr zZ bV+p zZ dj);M y=qz XF X f Zu c zn c<i zf c)f+=dy(c,v[c],y);X d1=i==1?0:w[qz ZB]Zf,d2=i==2?0:w[qz Ys]Zf,d3=i==3?0:w[qz[3]]Zf;X*bW=gI-da Za*K;M k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(bW+k)+load(a Zf+k),e1=load(bW+sz+k)+d1,e2=load(bW+2*sz+k)+d2,e3=load(bW+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bV+k,e+load(z Zf+k)+f);
store(hL+k,gm(hL+k)|(t<<(i*2))zm za k=k0;k<=rr ZU){X e0=bW Zg+a Zf Zg,e1=bW[sz+k]+d1,e2=bW[2*sz+k]+d2,e3=bW[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);M t=Yy|((e1>e0)&(p1<=p0 zw bV Zg zj p0,p1)+z Zf Zg+f;hL Zg|=t<<(i*2 zm}gI[l]=h?dj:0.;ir Zi=hL[l]Zl k=l ZD k<=p ZU){X e0=gI[Yn],e1=gI[sz+Yn]+b[qz ZB]Zg,e2=gI[2*sz+Yn]+b[qz Ys]Zg,e3=gI[3*sz+Yn]+b[qz[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ir[k-l]=hL Zg|Yy|((e1>e0)&(p1<=p0 zw gI Zg zj p0,p1 zm++used;ay[v2][v3]=u;jQ[v2][v3]=l;cv[v2][v3]=p zu X aj=dj;M h=ZC zA 4 ze zb e5[(i z1*sz-1]>aj)aj=e5[(i z1*sz-1],h=i zE h<0){hN=4;J dj;}zA 4 ze v Xs d XF out=qo Zl t=n;t Z7 t zt where=eg[(v ZB*B+v Ys)*C+v[3]]+v Zi;
#line 473 "RankJunction-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g ZE Yl g),js=Z4 g-Yl g-co*(Z4 c-Yl c)-g*zQ(Z4 e-Yl e);J js zu qc hX{M bn=8,dF,hF,all;X iK,d5 YC iJ(zt cB[4],c YQ{zp aj.Xu,j zg for(;j<c zf j zt z=cB Ze zE aU ZJ Zc||V ZJ.r<=Xv zW}zb j==c zJ c==4 zi cB[c++]=x zu zx}qm eG(zz X qy=zl zE qy+.01 Y7||!iJ())J;Xd;zG eD::gF(Y))J;M av zn zA eD::q ze av*=eD::qu Za ZD M dZ=av<(qq-qy)*25.e6?n:zh n,bn);M dC zg zA 20&&dC<2 Y1+.005<qq ze{ag out;X ep=bg(dZ,out,qq-.003)zE hN)qs zf dF;all+=dZ==n Zj ep>1.e-8&&Z4 c<=B&&out Zy>ad YP){X cm=ad;qo=out;qX()zf hF;dC zg d5 Y3(Q+100000.*(n-1)ZV{zb dZ==n zW dZ zL n,dZ*2)zf dC zu iK=zl-qy zu qc cD{qi i0{M t zv k zv qB zv qz zv o zv p zv l zv r zv aN zv suc zg}YJ h2{M m zv bE zv eo zv bD zv fH zv fO zv c4 zv jZ zv interrupted zg Ym fJ zv fp zv hE zg X aE zg};qn h2 bK;qn i0 z XC qn M m,D;qn M e8 Xj hz XC qn M jj Xj dY Xj offset XC qn qf bt Xk;qn X eh Zd Xj bb,c3,aM;qn qb X dj=-1e90 YJ eK{qf ok Xk;X regular Ys Zd Xj c4 Zd Xj g8 XC};qn eK jp Ys;qn qd<uint64_t>bit;qn short jU Zd Xj jV Xk Ys,jT Xk YJ hG{X f;M e;};qn M cx(M zY){M d=m-k ZF h)J offset Zg+e ZC M k0=offset Zg+k Zj h<k)J k0+2*((h-1)*d+b-Yn)+(e==b);J k0+2*(Yn)*d+(b-Yn)*k+(e==b?0:e);}qn qm fA(M zY,M&g,M&x){zG h zJ e==k)g=x zg qt g=e,x=k;}YB h==k zJ e==b)g=x zg qt g=e,x=b;}qt{g=h;x=(e==k?b:k zm}qn qm qT(M zY,M g,M x,M cm){zG g){jU Zg[e]=cm;J;}zb g+1==k zJ x==k)jT Zg[e]=cm;qt jV Zg Zc[e!=k]=cm;J;}
M i=cx(XN e);Ya v=bit[i>>6];qb qh q=uint64_t Xi(i&63)Zj cm==x)v|=q;qt v&=~q;}qn M gB(M zY,M g,M x){zG g)J jU Zg[e]Zj g+1==k)J x==k?jT Zg[e]:jV Zg Zc[e!=k];M i=cx(XN e);J((bit[i>>6]>>(i&63))&1)?x:k ZC}qn qm define(YA Z2 cH){m Y4 beg zn za qq:cH){zb qq<beg||qq>n YG i=++m;z Wd Xy t=beg;Xy k=qq-beg ZD Xy qB=Zq[beg];Xy qz=Zq[qq];Xy l zn Xy r=n-Xy k ZD z Za Zs=n ZD zF=beg;j<=qq zI{zp Zq Ze;Xy o+=XP;Xy p+=XI;jj Zc Yt dY X5 j;Xy l zj Xy l,Xv-(j-beg zw Xy r zL Xy r,Xq-(j-beg zw}e8 Xs qq;hz Xs hz Xn+Xy o;beg=qq ZD}z Zi zP qV(bt YO qH bt);zH zt i=jj Zc;XJ Xb jj Zf zE i!=j){bt Xm ZK z Ze ZN zj z Ze ZN,i);z Za Zs zL z Za Zs,j);}}}zC zg i<=m ze z3<=m zI{aT e=E[Xy qz][z Ze.qB];eh Xm=e.g-bb*e.e;}offset ZB Zu k zn k<=m ZU)offset[k+1]=offset Zg+k+(3*k-2)*(m-k);bit.resize((offset[m+1]+63)/64);bK.m=m;}qn zU he(YA M div,M gS,M fy){zb div<=1){X9;J z;}zU f6 Zj gS==0 zt i ZE zh div,div-fy%div zw for(;i<n;i+=div)f6.qk(i);f6.qk(n);J f6;}qd<pair<X,M>>w;z2<n ze{qh e=E[Zq Za][Zq XH];qG u=qR(i z1*2654435761u^(qR(Zq Za)*0x589965cdu+qR(fy)*0x90c4b9bdu);u^=u>>15;u*=0x85ebca6bu;u^=u>>13;X bP=fy?(.000000000232830644*X(u)-.5)*24000.:0.;w Z0(e.g-bb*e.e+bP,i);}sort(w Zp w ZM,[](qh x,qh y){J x.qB!=y.qB?x.qB>y.qB:x.qF<y.qF;});M qJ Xj qC Xj lo Xj hi Zd YC ft Xx zB{qJ Xs qC Za Yt zp Zq XF lo Xs Xv;hi Xs Xq;}
M a3=n,jo=2*div ZD for(qh[_,i]:w){zb a3<=(n+div-1)/div zW M l=qJ Za,r=qC XH zE r-l+1>jo YG hl zj lo[l],lo XH-(Yb-l)),hm zL hi[l],hi XH-(Yb-l Yz hl>hm||gS>1&&hm-hl<zh 9,div+2)zq ft Za ZK--a3;qC[l]=r;qJ[r]=l;lo[l]=hl;hi[l]=hm;}zB zG ft Za)f6.qk(i);J f6;}qn hG eY(qb eK&p,M zY){M t=k ZC zG h){zG t)J{eh Zi[e],0};hG q{dj,-1};zF ZE t-D);j<=t zI{X v=p.g8 Ze+eh Ze[e]zE v>q.f){q={v,j}zu J q;}zb h<zk 1,t-D z1||h>t||b<=t||b>zh m,t+D)||!p.ok Zo Zk)J{dj,-1}Zj h<t){X a=p.regular Zi Zo Zk+eh Zh[e],f=p.regular ZB Zo Zk+eh Zk[e];J a>=f?hG{a,t}:hG{f,b};}hG q{p.c4 Zk Zi+eh Zk[e],b};zF ZE t-D);j<t zI{X v=p.c4 Zk Ze+eh Ze[e]zE v>q.f)q={v,j};}J q;}qn X b4(qb eK&p,M zY,M g,M x,M L,M Op,X cY){zb L-z[e].k+1<z[e].l||L-z[e].k+1>z[e].r)J dj;hG v=eY(p,k,g,x,e)zE v.f<-1e80)J dj;qT(XN e,g,x,v.e)zf bK.hE;J v.f-c3*(Op-z[e].o)*z[e].p+cY;}qn qm ii(YW){Z3 p=jp[(Yn)&1];Ya q=jp[k&1];M hi zL m,k+D),lo ZE k-D z1;qb M sz=e8 Zg,o=hz Zg Zl e ZE k-D);e<=k zf e){q.g8[e]=b4(p,k YO 0,e,e==k?0:e,e==k?0:k,sz,o,0. zm za h=lo;h<=k zf h){Z3 A=z Zo Zl b=k ZD b<=hi zf b){Z3 Z=z Zk;M L=sz-A.k+Z.k,Op=o-A.o+Z.o YC aw=A Zs>k&&Z ZN<=k&&!bt Zo Zk&&A.r>=L+1&&Z.l+Z.Yn<=L;q.ok Zo Zk=aw ZF aw)qa zf bK.fJ Zj h<k){q.regular Zi Zo Zk=b4(p,XN XN L,Op,aM);q.regular ZB Zo Zk=b4(p,XN b,h,k,L,Op,aM);bK.fp+=2;}qt{q.c4 Zk Zi=b4(p,XN b YO 0,L,Op,aM)Zl e ZE k-D);e<k zf e)q.c4 Zk[e]=b4(p,XN e,e YD L,Op,aM);bK.fp+=1+k-zk 1,k-D);}}}}
qn qf cS(ag&q,YA YW,M qz){M seq Xj h zv b zv e=qz;M i=k;for(;i>0 XR){zb e<1||e>m zi seq Xs e;M g,x;fA(i,h YD e,g,x);M j=gB(i,h YD e,g,x);h=g;b=x;e=j;}zb h||b||e zi for(i=k ZD i<=m ze seq Za Yt q=a;M di zv aY Xx z2<=m ze{M t=seq XB t<1||t>m||aY Zh zi aY Zh zn za s=z Zh.t;s<z Zh.t+z Zh.k zf s)Y2[++di]=Zq[s];}zb di!=n Yj at Xx for(i=1 zc{zp Y2 XB at Zc||Xv>i||Xq<i zi zF:Zb aN)zG at Ze zi at Zc Yt}q.qM zo zx}qn qf bg(ag&out,YA Z2 cH,M bn,X dy,X cY,M ca,zz X qy=zl;bK zP bb ZE a.g)*.000002;c3 ZE a.g)*bS*dy;aM=cY Zj cH Zt||cH.back()!=n zi define(a,cH);D zL m,zk 1,bn zw M qz Zu k zn k<=m ZU){zb k>1 Y1 Y7){bK.interrupted zn qs;}ii(k);qz=k;}bK.bE=qz;X qg=ca?-1e85:a Zy+1e-13 YC ia=Y Zl e ZE qz-D);e<=qz zf e){zb jp[qz&1].g8[e]<-1e80)qa zf bK.eo;ag q ZF cS(q,a,qz,e)){++bK.fH;qa;}++bK.bD zE q.c>B||q Zy<=qg zq zb ca zt c6 zv fF zg zH)zb Y2 Zc!=Zq Zc){++c6;fF zj fF,abs(x-dY[Y2 Zc])Z9 c6<zh 5,n-1)||fF<zh zk 3,n/35),n-1)zq}qg=q Z6 out=q;ia ZK}bK.fO=ia;bK.aE=zl-qy;J ia;}}qe qf e9(ag&out,zT aB,X qq,qf ca=qp,M gs=0){zb n<5||qq-zl<.003 zi cD::bb ZE aB.g)*.000002;M div=1+2*(gs%2!=0)Yv cH=cD::he(aB,div,2,gs z1;J cD::bg(out,aB,cH,(div==1?96:150),1.,ca?(div==1?110.:180.):0.,ca,qq);}

qc b2{qw M iX=6 YJ cn{M i zv j zv k zv fa zv fb YR ak zg aT g YF X qE=-1e90;}YJ i1{cn a[iX];M n zg};M iy,fk,gC,fO,dH,fw,iu,c6;Ym iQ,cA,rej;X ep,aE;qm qx(i1&b,cn x){YW zL b.n,iX-1)zE b.n==iX&&x.qE<=b.a Zg.qE)J Yf(k&&x.qE>b.a[Yn].qE)b.a Zg=b.a[Yn],--k;b.a Zg=x;b.n zL iX,b.n z1;}aT qJ(YA YX j){J E[Zq Xn][Zq Ze]-E[Zq Xn][Zq Za];}aT qC(YA YX j,M w){J E[Zq[j+w-1]][Zq[i+w]]-E[Zq[i+w-1]][Zq[i+w]];}cn f1(YA qb ll*O,qb ll*P,YX j,M w){ll q=O[i+w-1]-O Xn,r=O[j+w-1]-O XG,p=P[i+w-1]-P Xn,s=P[j+w-1]-P XG ZS dy=(r-q)*(P XG-P[i+w-1])+(p-s)*(O XG-O[i+w-1])+r*p-q*s;aT e=qJ(a,i,j)+qC(a,i,j,w)+qJ(a,j,i)+qC(a,j,i,w);J{i,j,w,M(r-q),M(s-p),dy,e};}qf f2(cn a,cn b){zC:{a.i,a.j})zF:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx J Y;}pair<ll,aT>io(YA cn x,cn y){ll c=x.ak+y.ak;aT e=x.g+y.g;M L Ys={x.i,x.j},R Ys={y.i,y.j}Yv h7 Z5(M a0,M a1,M b0,M b1){J E[Zq[a1]][Zq[b1]]-E[Zq[a1]][Zq[b0]]-E[Zq[a0]][Zq[b1]]+E[Zq[a0]][Zq[b0]];}Zl p zg p<2 zf p)za q zg q<2 zf q){qb M i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.fa)*y.fb Zj i+x.k==j)e=e+h7(i+x.Yn,L[p^1]+x.Yn,j,R[q^1]);}qt{c+=zX sign*y.fa)*x.fb Zj j+y.k==i)e=e+h7(j+y.Yn,R[q^1]+y.Yn,i,L[p^1]);}}J{c,e};}X bO(ll t,M g,M r){J(g?log(X(g)):-60.)-t*bS-zQ r;}qf eG(ag&out,YA X ct){zb n<24||zl+.009>=ct zi++iy;qb X t=zl,dd=t+.70*(ct-t),fs ZE a.g),gr=zQ fs,pay=fs*bS Yv L=Yh>>(),R=Yh>>zo
ll O XD P Zd YF zB{O Xs O Xn+V[Zq Za].o;P Xs P Xn+V[Zq Za].p;}qh bz Z5(aT e){J e.g-gr*e.e;}Zl w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zl>=dd YG l Xj r XC ZQ dX Xj bm XC z2+w-1 zd i){Xw zn r Xs n-w ZD zD<w zI{zp Zq[i+j];Xw zj Xw,Xv-j);r Za zL r Za,Xq-j);dX Za zR x);bm Za|=cW Zc;}}z2+w*2 zd i){zb(i&7)==0 Y1>=dd zW M z=w>=5?1:0;zF zj i+w zZ Xw);j<=r Za zI{zb i<XM||i>r Ze||(bm Ze&dX Za).any()zq++iQ;cn q=f1(a,O,P,i,j,w);X v=bz(q.g)-pay*q.ak;Wa(qJ(a,i,j zw qx((*L)Za ZJ,q);Wa(qJ(a,j,i zw qx((*L)Ze ZJ,q);Wa(qC(a,i,j,w zw qx((*R)[i+w-1]ZJ,q);Wa(qC(a,j,i,w zw qx((*R)[j+w-1]ZJ,q);}}}X cm=a Zy,aj=cm YP YC gD=Y Zl k zn k<n ZU){zb(k&7)==0 Y1+.0007>=ct zW for(Ya a0:(*R)Zg)for(Ya a1:(*L)[k+1])zA a0.n ze zD<a1.n zI{cn x=a0.Xu,y=a1.X2 Zj f2(x,y)zq++cA Yv[dy,e]=io(a,x,y);qb ll c=a.c+dy Zj c>B zq qb qf m0=a.c+x.ak>B||bO(a.c+x.ak,a.g+x.g.g,a.e+x.g.e)<cm YP;qb qf m1=a.c+y.ak>B||bO(a.c+y.ak,a.g+y.g.g,a.e+y.g.e)<cm YP;zG m0&&!m1 zq qb X v=bO(c,a.g+e.g,a.e+e.e)zE v<=aj zq ag q=a Yv iM Z5(cn z){zA z.k ze swap(Y2[z.i+i],Y2[z.j+i]zm;iM(x);iM(y);q.qM Zn q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qa;}ZQ aY YC aw ZK zB{zp Y2 XB Xv>i||Xq<i||(cW Zc&~aY).any()){aw=Y;qs;}aY zR x);}zG aw zq qb M width zj x.k,y.k);iu zj iu,width);c6 zj c6,2*(x.k+y.k zw dH+=m0&&m1;fw+=a.c+x.ak>B||a.c+y.ak>B;aj=v;out=q;gD ZK}}++fk Zj gD){++gC;ep zj ep,aj-cm zm
aE+=zl-t;J gD;}}

qc ab{qw M K=5,gZ=32 YJ jN{M l zv r=ZC M di()qb{J r-l+1 zu YJ hO{M qB zv qz zv di zv o zv p YR c Y4 g zv e zg}YJ eH{YW zg jN s[K];}YJ g0{ll c;M g,e;}YJ cw{qb ag*bW=nullptr;M bY XD O XD P XD G XD R Zd{}ZS C Zd YF short bm Xk Z8 cj Xk YF X gr zv dy zg qm load(zT a){bW=&a;gr=zQ a.g;dy=X(a.g)*bS;zB{zp Zq XF bY Zc Yt C Xs C Xn+zX O Xn)*XI;O Xs O Xn+XP;P Xs P Xn+XI Yv d=E[Zq Xn]Zc;G Xs G Xn+d.g;R Xs R Xn+d.e;}zH){fill_n(bm Zc,n+2,short(0 zw fill_n(cj Zc,n+2,short(n+1 zw Xt)bm Zc[bY Zf]=bY Zf;XJ)cj Zc[bY Zf]=bY Zf;zB bm Zc Za zj bm Zc Xn,bm Zc Za)ZH n;i>=1 XR)cj Zc Za zL cj Zc XH,cj Zc Za);}

}hO iI(M l,M r)qb{zb l>r)J YF J{bW->a[l],bW->a[r],r-l zZ O[r]-O[l-1],P[r]-P[l-1],C[r]-C[l-1]-zX O[l-1])*(P[r]-P[l-1]),G[r]-G[l],R[r]-R[l]};}qn qm hb(hO&b,qb hO&a){zG a.di)J ZF b.di){b=a;J;}aT d=E[b.qz][a.qB];b.c+=a.c+zX b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.di+=a.di;b.qz=a.qz;}X ew(ZR)qb{J E Xo.g-gr*E Xo.e;}};qn cw st;qe X fi(qb g0&w){J(w.g==0&&n>1?-60.:log(X(zk w.g,1))))-w.c*bS-zQ w.e;}qf aw(zT a){zb a.c>B Yj x Zd YF zB{M t=Zq XB t<1||t>n||x Zh||V Zh.l>i||V Zh.r<i zi za p:V Zh ZN)zG x[p]zi x Zh zn}zx}}qc eN{qI Yp jN;qI Yp eH;qI Yp cw;qI Yp hO;qI Yp g0;qI Yp st;qI I=__int128_t;qw ll eE=ZZ 62 YJ bF{eH t Ys;}YJ dn{bF c YF M h=-1,k=ZC X gR=-1e99;g0 gP YF}YJ D{bF c;hO T Ys Z8 back YF M w Xj m zv lo Ys Z8 hi Ys Z8 lb XD j2 Ys{-1,-1};M md XD ml XD dg Ys XD dr Ys Zd{}ZS fc Ys Zd YF g0 c0 YF I P1 XD qU YR bI[2*N+32];I upper[2*N+32];M qu zg qf d6(qb bF&cc){c=cc;T Zi zP T ZB zP back zP m zg j2 Zi=j2 ZB=ZC M qo zg qG char cr XD bw Zd YF M jY[Yp gZ],aL[Yp gZ],aw Zu ZX zJ XX k<1||XX k>Yp K zi zN<XX k ZU){qh s=XX s Zg zE s.l<1||s.r>n||s.l>s.r zi zC=s.l;i<=s.r ze{zb cr Za||qo==Yp gZ zi cr Xs z ZD bw Xs qo ZD jY[qo]Yt aL[qo++]=z;}cw::hb(T ZJ,ZY iI(s.l,s.r)zm}M L=X7 di+T ZB.di;M hM Zd YF w Zi YQ{zG cr Za){w[++m]=Zv Xu;hM Xs m zu w[m+1]Zu ZX){lo ZJ zg hi ZJ=m;}zN<qo ZU zt i=jY Zg,x=Zv Xu,z=aL Zg;
lo ZJ zj lo ZJ,Xv-Yn);hi ZJ zL hi ZJ,Xq-Yn)Zl p:Zb aN zt h=ZY bY[p]zE cr Zo zJ bw Zo>=bw Za zi}qt lo ZJ zj lo ZJ,hM Zo zm za p:Zb suc zt h=ZY bY[p]ZF cr Zo)hi ZJ zL hi ZJ,hM Zo-1 zm}M O zv P zv G zv R YR cX zg lb Zi zg z3<=m zI{zp w Ze;M l=Xv,r=Xq Zj j<l||j>r)hi Zi zL hi Zi,Yi)Zj j+L<l||j+L>r)lo ZB zj lo ZB,j);lb Ze=j+X7 di<l||j+X7 di>r?j:lb XG;cX+=zX O)*XI;O+=XP;P+=XI Yv e=E[w XG]Zc;G+=e.g;R+=e.e;}zb lo Zi>hi Zi||lo ZB>hi ZB||lo Zi>hi ZB zi c0={cV+cX+X7 c+T ZB.c+zX X7 o)*T ZB.p,Q+G+X7 g+T ZB.g,R+X7 e+T ZB.e};M so zv sp zg zD<=m zI{qb zp w Ze,y=w[j+1]zE j)so+=XP,sp+=XI Zl ZX){Z3 t=T ZJ Yv e=E Zc[t.qB]+E[t.qz]Zf-E Xo;dg ZJ Ze=e.g;dr ZJ Ze=e.e;fc ZJ Ze=zX so)*t.p+zX t.o)*(P-sp zm qh fu=E[X7 qz][T ZB.qB]+E Xo-E[X7 qz]Zf-E Zc[T ZB.qB];md Ze=fu.g;ml Ze=fu.e;}zx}qe g0 qg(M h,YW)qb{qf eq=h==k;J{c0.c+fc Zi Zo+fc ZB Zg,c0.g+dg Zi Zo+dg ZB Zg+(eq?md Zo:0),c0.e+dr Zi Zo+dr ZB Zg+(eq?ml Zo:0)};}ag jH(M h,YW)qb{ag out;M v zg zD<=m zI{za ZX)zb(z?k:h)==j){Zw<XX k zf t){qh s=XX s Zh ZH s.l;i<=s.r ze Z4 a[++v]=Zv Xu zu zb j<m)Z4 a[++v]=w[j+1];}Z4 qM zo J out;}qe I aQ(M g,ll ak,M ju)qb{J I(g)*(I(500000)*B)-I(Zv g)*(I(ak)*500000+I(ju)*B);}qm jD(){qU=aQ(c0.g-Zv g,c0.c-Zv c,c0.e-Zv e);qu zn ql(qu<m z1 qu<<=1;zA qu ze zb i<lo Zi||i>hi Zi){upper[qu+i]=-(I Xi 124);bI[qu+i]=eE;}
qt{upper[qu+i]=aQ(dg Zi Za,fc Zi Za,dr Zi Za);bI[qu+i]=fc Zi XF}zC=qu ZC i XR){upper Za zj upper[i*2],upper[i*2+1]);bI Za zL bI[i*2],bI[i*2+1]zm}ZP class F>qm visit(M t,M qJ,M qC,M l,M r,I cK,ll b5,YW,F&f)qb{zb r<qJ||qC<l||upper Zh<=cK||bI Zh>b5){J;}zb qJ==qC){f(qJ,k,qg(qJ,k zw J;}M gf=(qJ+qC)>>1;visit(2*t,qJ,gf X8);visit(2*t zZ gf zZ qC X8);}ZP class F>qm search(F&&f){jD zo za k=lo ZB;k<=hi ZB ZU zt l zj lo Zi,lb Zg),r zL hi Zi,k)zE l>r zq zb r==k){qh g=qg(k,k)zE g.c<=B&&aQ(g.g-Zv g,g.c-Zv c,g.e-Zv e)>0)f(k,k,g)Z7 r;}zb l>r zq I cK=-(qU+aQ(dg ZB Zg,fc ZB Zg,dr ZB Zg zw ll b5=B-c0.c-fc ZB Zg;visit(1 YO qu-1 X8);}}}YJ eI{X qy zg dn aj;qm init(zT a){aj.gR=a Z6 qy=zl;}qm e7(dn&r,qb bF&c,M h,YW,g0 g,X v){zb v>r.gR+1e-13)r={c,h,k,v,g};}qm eG(qb bF&c){D d ZF d.d6(c))J;d.search([&](M h,YW,g0 g zJ g.c>B){J;}X v=Yp fi(g);e7(aj,c,h,k,g,v);});}ag jc(qb dn&r)qb{zb r.h<0)J*ZY bW;D d ZF d.d6(r.c))J*ZY bW;ag z=d.jH(r.h,r.k)Zj z.c!=r.gP.c||z.g!=r.gP.g||z.e!=r.gP.e||!Yp aw(z))J*ZY bW;J z;}

}YJ dm{M u,v,a,b;float bO;};qe eH ip(M l,M r){eH c;c.k zn c.s Zi={l,r};J c;}qm gk(eI&u,YA M aF,zz u.init(a);ZY load(a);qd<dm>es;es.reserve(n*50);z3<n zI for(qh p:array<pair<M,M>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}){zp j-p.qB zZ y=j+p.qF zE x<1||y>n zq X jG=XV(Zq[x-1],Zq[y+1])+XV(Zq Ze,Zq[j+1])-XV(Zq[x-1],Zq[j+1])-XV(Zq Ze,Zq[y+1]);X aK=log1p(zh V[Zq Ze].r-V[Zq Ze].l,V[Zq[j+1]].r-V[Zq[j+1]].l zw es.qk({x,j,j zZ y,float(jG+(p.qB+p.qF==2?20000:0)+820*aK-1450*(p.qB+p.qF))}zm zB{zp Zq XF zG(i&15)Y1 Y7)J YJ Z{float v;M dh;};Z dL[5];for(Ya t:dL)t={-1e30f,0};zN zd k zJ k==i||k==Zx YG eO=k-(k>=i)+1 Zj eO<Xv-1||eO>Xq+1 YG j=Zq Zg,y=Zq[k+1];X gP=XV(j,x)+XV(x,y)-XV(j,y)+XV(Zq Xn,Zq XH)-XV(Zq Xn,x)-XV(x,Zq XH)ZS dc=zX ZY O Zg-ZY O Xn)*XI-zX ZY P Zg-ZY P Xn)*XP;gP-=ZY dy*dc Zj gP<=dL[4].v YG s=4 Yf(s&&gP>dL[s-1].v)dL[s]=dL[s-1],--s;dL[s]={float(gP),k};}for(qh z:dL)zb z.v>-1e25f zt k=z.dh;M p=ZY bm Zc Xn,q=ZY cj Zc XH;M im[]={k,k zZ p>k?p:0,q<=k?q:0};zF:im)zb j>=1&&j<=n&&abs(i-j)>1){M l zL i,j),r zj i,j);es.qk({l,l,r,r,z.v+float(21000.-95*zh 120,abs(i-j)))}zm}}sort(es Zp es ZM,[](qb dm&i,qb dm&j){J i.bO!=j.bO?i.bO>j.bO:array<M,4>{i.u,i.v,i.a,i.b}<array<M,4>{j.u,j.v,j.a,j.b};});qn qR ay Xk;qn qR fh=0 zf fh;M aE zg for(Ya a0:es zJ aE>=aF||(!(aE&7)Y1 Y7)zW zb a0.u==a0.v&&a0.a==a0.b zJ ay[a0.u][a0.a]==fh zq ay[a0.u][a0.a]=fh;}
eH f=ip(a0.u,a0.v),g=ip(a0.a,a0.b);bF c{{f,g}},d{{g,f}};u.eG(c);u.eG(d)zf aE;}}

}

qc ef{qf gb(zT ar,ag&dE,X dd,M gi=680){zb&ar==&dE zi dE=ar Zj zl+.008>=dd||!Yp aw(ar)zi eN::eI f;eN::gk(f,ar,gi,dd);ag q=f.jc(f.aj)Zj q Zy<=ar Zy YP||!Yp aw(q)zi dE=q;zx}}


#ifndef JUN_ARM
#define JUN_ARM 3
#endif
#ifndef JUN_SALT
#define JUN_SALT 1
#endif
qc dN{ag c9 YC bc=Y;M gs=JUN_SALT,a7=JUN_ARM,fX,jI,fY,jJ,g1,g2,aO,cS,i6,bD;X warm,h5,h6,iO,iP,dt,gE YC aw(zT p){zG Yp aw(p)zi ag q=p;q.qM zo J q.c==p.c&&q.g==p.g&&q.e==p.e&&q.c<=B;}qm gc(zT ar,zz zb n<22||qq<zl+.45)J;c9=ar;ag a=ar,b=ar,bq=ar;X ts=zl YC A=e9(a,ar,zh qq-.3,ts+.073),qp,gs);iO=zl-ts;fX++;jI+=A Zj A&&!aw(a)){bD++;A=Y;}zb(a7&1)&&A){bq=a;g1++;}ts=zl YC B0=ef::gb(bq YD zh qq-.2,ts+.055),680);iP=zl-ts;fY++;jJ+=B0 Zj B0&&!aw(b)){bD++;B0=Y;}zb(a7&2)&&B0){bq=b;g2++;}zG equal(ar.a zZ ar.a Xh bq.a z1){aO++;h5=A?a Zy-ar Zy:0;h6=bq Zy-ar Z6 Xd=bq;ad=bq Z6 bc ZK}}qm fK(qf select){zG bc)J;dt=ad-c9.qg Zn ad<c9 Zy){aj=c9;ad=c9 Zy zf cS zE select)Xd;}qt++i6;bc=Y;}}

qm f0(zz zb zl Y7)J;Xd;dN::gc(qo,qq)Yw ie zo bZ::init zo zA 4096 ze{bP Xs-log(-log((i+.5)/4096. zw bP[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qy=zl,dq=ic YK;ZA aR Xp=W Xp[zr XH];M b3 zv bX YR fn zv jE zv iL zv jw zv ay zg X bU=qy Yf(qp){zb(e6&15)==0||aD-ay>=250000){bU=zl;ay=aD;}zb bU Y7)J;X am=(bU-qy)/(qq-qy)Zj dN::bc&&am>=.19){dN::fK(qp)Yw Zw zd t)aR[zr Zh]=W[zr Zh][zr[t+1]];}qn qf fx=Y;zG fx&&am>.60&&n>=31&&qq-bU>.29){fx ZK ag q YC ia=b2::eG(q,aj,zh qq-.14,bU+.107 zw
#ifndef SEAM_BLOCKS_KEEP
zb ia&&q Zy>ad YP){qo=q;qX()zf b2::fO Yw zN zd k)aR[zr Zg]=W[zr Zg][zr[k+1]];}
#endif
bU=zl zE bU Y7)J;am=(bU-qy)/(qq-qy);}dk::fZ(am)zE dk::bp&&am>=dk::jk){ag current=qo;X cm=ad;hX::eG(qq);dk::final(qq);qo=ad>cm+1e-12?aj:current Yw ZA aR Xp=W Xp[zr XH];dk::bp zg bU=zl zE bU Y7)J;am=(bU-qy)/(qq-qy zm eM r YF r.ae=aX(n z1;M jC=(em&2)?aX(gz):3 Yu jC zf j zt d=aX(n z1 Yv w=[](YW){J W[zr Zg][zr[k+1]];}zE w(d)<w(r.ae))r.ae=d;}++e6;M lo=n,hi Y4 b8=(em&2)?ja+aX(h4):4+aX(14);cE ed[64];zV hP ds;copy_n(zV iC,2,zV br)Yv cJ Z5(M e){zp zr[e],y=zr[e+1];M*p=&W Xo;ds.c5(*p,-zV S*(1+zV bU)zm;X T=(em&1)?dq:aa*(ic*(1.-am)+.006*am);ag ig,ho=qo;X hn=qo Zy,hu=ad;X dV=-1e100;M aO zg as::fT af YF Y6 hT wait Z8 d5{}YC bC=Y,dQ=Y,jX=Y,ee=Y,contains=Y YC bE=Y,bx=Y;zN<b8 ZU){r.beta=(k+1==b8)?0.:iW+fR()*(iV-iW);r.eB=aa*jg*(1.-jv*am)*fR zo r.dS=Yl g*bS;zV bU=k;r.cQ(wait,k+2<b8,k);r.scan Zn k&&bo&&ed[Yn].b==ed[Yn].c&&zV br Zi&&aX(100)<dK){qh p=&ed[Yn]Zj bo>1){cy<1>(r,p);cy<-1>(r,p ZV zb Yc 1)cy<1>(r,p);qt cy<-1>(r,p Z9 aX(100)<eu&&((Yc 1)?cy<1>(r):cy<-1>(r)))++ek zE k)h1::jq(r.ae,r.ap)Zj af.aw){qI qc as zf gg;X cG=af.aE+zk 0.,r.ap)YC back=cG+dB YK<af.g3+h1::cY(af.bl)zE dD==2)back=back&&k<=2 Zj dD==3)back=back&&am>.42 zE back){++gq;af.reverse(ds);wait=d5;bC=jX;dQ=ee Z7 k;bE ZK r.qW=af.other;r.qv=af.bl;r.ap=af.g3;r.qF=-1.e100 zf af.qj;}af.aw=Y;}zb r.ap<-1e10 zW X qA=qo Z6 M gh=ds.used;zV bU=k;d5=wait;jX=bC;ee=dQ;bC|=dQ;cE q=r.qW;ed Zg=q;q.hf zo
cJ(Y2);cJ(q.b);cJ(q.d)zE q.b!=q.c)cJ(q.c);lo zL lo,Y2);hi zj hi,q.d);q.apply()zf ea Yv cT Z5(M i zt&w=W Xp[zr XH];ds.dG(w);aR Xp=w;};cT(Y2);cT(q.d);cT(Y2+q.d-q.c)zE q.b!=q.c)cT(Y2+q.d-q.b);qX zo r.ae=r.qv Zj(Y6 dD&1)&&k+1<b8)dQ=wait.apply(q,r.ae);X val=qo Z6 bZ::sample(r.ae,val)Zj val>dV){ig=qo;dV=val;aO=k ZD bx=bE;contains=bC zE bE)++as::gD;}zb as::dD&&af.qj<as::gd&&r.ap-r.qF<as::hx YK&&k+1<b8){X aE=(val-qA)*aq zE aE<r.qF-as::gA YK){af.a4=q;af.other=r.bi;af.qU=gh;af.aE=aE;af.bl=r.aH;af.g3=r.qF-as::h9*r.eB*3.;af.aw=qp zu zb(ea&63)==0||aD-ay>=250000){bU=zl;ay=aD zE bU Y7 zW}zb em&4){X c8=(val-hn)*aq-zh 0,W[zr[r.ae]][zr[r.ae+1]])Zj(Y6 dD&4)&&k+1<b8)c8+=wait.hs Zn c8<-(f6 YK+ei*T)&&!af.aw)qs zu ds.iU Zn bZ::qj)bZ::cI(bZ::qj>=b8)zf bX Zj aO&&dV>hn+T/aq*hk[Yc 65535]){qo=ig zE dV!=hn){++b3;jE+=aO;}qt++jw Zj ad>hu){++fn zE contains)++Y6 gn zE bx)++as::en zu qt{++iL;qo=ho;}zb(em&1)&&bX>=f5){X target=jf*pow(1.-am,f4)+eA;dq=qY(dq*exp(d9*(target-X(b3)/bX)),.004 YK,jB YK);b3=bX zg}zb(em&8)&&qo Zy<ad-24.*T/aq){Xd;lo zg hi=n;}zb hi>lo zJ(hi-lo)*12>n)qL zo qt bA(lo zZ hi)ZH lo;i<=hi ze aR Xp=W Xp[zr XH];}bZ::sync(zm}qc i2{qI qc dk;M cu Xj dR Xj d7 Xj qB Zd Xj ht[gW*8]ZS cP Xj dF,av,eX,iT;bG by Zd YJ hZ{ll qg;U qP;M aB,k;}ah[gW*2];M hc(M t,qb bG&ao zt d=t ZC for(;;zt b=qB Zh YH,ck zg zA 8 ze ck+=__builtin_popcountll(ao.Xu&by Zk.Xu);M qj=t-1-(b-d7 Zk)+ck zE qj==d7 Zk)J b zE qj<0||qj>=d)J 0;d=qj zu
qf bg(X qq,M aF,qf az,ll a9){++dF;aZ*au=GA,*qv=GB;aZ&ar=au Zi;ar zP M qE Xj l Xj o Xj p Xj freq Xx zB{cu Za Yt o Xs az?Xr p:Xr o;p Xs az?Xr o:Xr p;}sort(cu zZ cu Xh[&](ZR){M z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});ZA{cnt Za zg bT Wd qK Wd by Wd}U bh zv cg=479811351 ZS dW=cV;op Zi YQ{zp cu XF qE Zc Yt dR Xs az?YT Xv:Xq;l Xs az?YT Xq:Xv;++freq[dR Za];qK[Xw]zR i);by[dR Za]zR i)ZF(i&31))ar ZN[i/32]=bh;op Xs(U(p Zc)<<32)+o Zc;dW+=zX M(bh))*p Zc;bh+=op XF cg^=cg<<13;cg^=cg>>7;cg^=cg<<17;bQ Xs cg;ar Y9 zR i);ar.qP^=bQ XF}zB{zp cu XF cP Za zg z3<i zf j Xa cu Ze zE dR Za<=XM||(az?cW Xo:aU Xo))cP Za+=o Zc*p Zf-o Zf*p Zc;}dW+=cP XF Z3 qN=az?Zb suc:Zb aN Zj qN Zt)ar.aS zR i)Zl y:qN){M j=qE Zf ZF bT Za.cb(j)){bT Za zR j);cj Ze[cnt Ze++]=i zu freq Za+=freq Xn;d7 Xs i-freq Za Yu 8 zI{qK Za.X2|=qK Xn.X2;by Za.X2|=by Xn.X2 zu zb dW>a9 zi za t=n;t Z7 t)za d zg d zd d)qB Zh YH=d7 Zh<=d?t:qB[t+1]YH;Zz)XT(i<=n?op Za:0 zm M qj=1,sz=8 Yf(sz<8*aF)sz*=2;aJ Zi.dc=dW;zK zJ zM M eF YR df=a9;qV(ht YO sz*qH(M zw qh gN Z5(){++iT Yg(ah,ah+aF,ah+eF,[](qb hZ&a,qb hZ&b){J a.qg==b.qg?a.qP<b.qP:a.qg<b.qg;});df=ah[aF].qg;eF=aF;qV(ht YO sz*qH(M zw zD<eF zf j zt u=ah Ze.qP&(sz-1)Yf(Wb)u=(u z1&(sz-1);Wb=j+1 zu Zl g zg g<qj zf g){zG(g&63)&&zM Ya z=au[g];M b=hc(t,z Y9)zf av;zA 8 ze{
U qS=z.aS.Xu&qK Zh.Xu&by Zk.Xu Yf(qS zt k=i Y0(qS);qS&=qS-1 zf eX;U a=qA(z,k)ZS bu=zX M(op Zg))*M(a>>32)-zX M(a))*M(op Zg>>32)-cP Zg ZS v=aJ[g].dc+bu zE v>df zq U qP=z.qP^bQ Zg;M u=qP&(sz-1)Yf(Wb){Ya cm=ah[Wb-1]zE cm.qP==qP){bG x=z Y9,y=au[cm.aB]Y9;x.hd(k);y.hd(cm.k);zG memcmp(&x,&y,qH x)zW}u=(u z1&(sz-1 zm zG Wb){Wb=++eF;ah[eF-1]={v,qP,g,k};}YB v<ah[Wb-1].qg)ah[Wb-1]={v,qP,g,k}zE eF==aF*2)gN(zm}}zG eF zi zb eF>aF)gN zo qj=eF Yu eF zI{qh u=ah Ze;YW=u.k;cA Zh Ze=(u.aB<<9)|k;aJ Ze.dc=u.qg;Ya y=qv Ze;y=au[u.aB];y.qP=u.qP;y Y9.hd(k);y.aS.hd(k)Zl d zg d<cnt Zg zf d){M v=cj Zg YH ZF y Y9.aW(bT[v]))y.aS zR v zm za d=(k>>5)ZD d<=n/32 zf d)y ZN YH-=op Zg;}swap(au,qv zm ag q=qo ZH n,h zg i XR zt z=cA Za Zo;Y2[az?YT i:i]=cu[z&511];h=z>>9;}q.qM Zn q.c!=aJ Zi.dc||q.c>a9 zi qf aY Xx zB{zp Y2 Za ZF x||x>n||aY Zc||Xv>i||Xq<i zi Xt)zG aY Zf zi aY Zc ZK}qo=q;qX zo zx}qm find(zz za aF:{128,1024,4096})za r zg r<2 zf r){zb ai||zl Y7)J;bg(qq,aF,r,aF==128?an.c:B zm}}qc i4{qI qc dk YC iv(Z2 p,M*qA,M*bN,X qq,ag&res){qw M Q=11;M n0=p zy,q zv l[Q]=Z8 a[Q]Xj o[Q]Wc cp Wc aC Wc c7 Zd[Q]zP U bL[Q],hr zn{qI qc eD;z2<=n0;i++){aL Xs hK Xs bH Za zg zF=i ZD j<=n0 Y8)zb aU[Yo[p Xn]][Yo[p XG]])target Za[bH Za++]=j;}zC=n0;i XR)++ay,cF(i);z2<=n0;i++)zb aL Za)hK[aL Za]Yt z2<=n0;i++)zG aL Za zJ q==Q zi zF Yt j;j=hK Ze Xa Yo[p XG];
o[q][l[q]+1]=o[q][l[q]]+Xl o;a[q][l[q]++]=y;}q++zu M qB Wc dW Xj high XC zN<n0;k++){zb k)cp Zg=cp[Yn]+(p Zg!=p[Yn]z1 zE k&&cp Zg!=cp[Yn])qB[cp Zg]=k;aC[cp Zg]=k;zp Yo[p Zg];dW Zc zg high X5 n0 ZC ql(dW Zc<n0&&!b6[dW Zc].cb(x))dW Zc++Yf(high Zc>=0&&!b6[high Zc].cb(x))high Zc--;}zb q<2 Yj m=cp[n0-1],D zv iY[Q][Q];ZI){bL Xs hr zE hr>(~U(0))/(Xw z1 zi hr*=Xw ZD zD<i Y8)iY Xm=D,D+=(Xw z1*(XM z1 Zl k:p)Xc<Xw;y++)zb cW[Yo Zg][Xu Zf])c7[Yo Zg]Xs y ZD}qb ll eE=ZZ 60 Zj zX D)*(m z1>1300000||m>12||zX n0 z1*D>4500000 Yj qU[Q],span zg ZI)qU Xs span,span+=Xw ZD Z1 d((m z1*D),f((m z1*D),ak(m*span*q),mu(ak.qu(zw ll hA Xx qh bY Z5(M b,YX s,M j){J((b*span+qU Za+s)*q+j zm Yv da Z5(YW,YX s,M j,M t Xa Xu[s];Ya x=V Zf YC fail=c7 Zf Ze>t||zk{s+t,dW Zf,qB[cp Zg]})>zh{s+t+n0-Xw-XM,high Zf,k});J 4000000000LL*fail+zX o Za[s]+qA Zg+(q-1)*o Ze Zh)*x.p+zX bN Zg)*x.o;}Zl b zg b<m;b++){M v=aC Zk;M gp=bN[v]-bN[v+1],go=qA[v+1]-qA[v];ZI){ll x Zu z zn z<=Xw;z++){Ya u=V[Xu[z-1]];x+=zX gp)*u.o-zX go)*u.p Yu q Y8)zb i!=j)ak[bY(b,i,z,j)]=-x zu}M bp=m?20:0 Zl it zg it<=bp;it++){fill(d Zp d ZM,eE);fill(f Zp f ZM,eE);fill(mu Zp mu ZM,eE);z2<q;i++)zD<i Y8 zt w=XM zZ h=iY Xm;d[h+D*m+Xw*w+XM]=f Zo Zu b=m;b>=0;b--)za s=Xw;s>=0;s--)za t=XM;t>=0;t--zt r=h+D*b+s*w+t,k=aC Zk ZS&v=d[r]Zj b<m)v=d[r+D]+ak[X1]+ak[bY(b,j,t,i)]zE s<Xw)v zL v,d[r+w]+da(k Yx,t zw
zb t<XM)v zL v,d[r+1]+da(k,j,t,i,s)Z9 it<bp)za b zg b<m;b++)ZO<=Xw;s++)Zw<=XM;t++){M r=h+D*b+s*w+t,k=aC Zk,u=X1,v=bY(b,j,t,i)zE s<Xw)f[r+w]zL f[r+w],f[r]+da(k Yx,t Yz t<XM)f[r+1]zL f[r+1],f[r]+da(k,j,t,i,s zw ll z=f[r]+ak Zm+ak[v];f[r+D]zL f[r+D],z);z+=d[r+D]-d Zo;mu Zm zL mu Zm,z);mu[v]zL mu[v],z Z9 zM}za b=m ZC b>=0;b--zt dz=aC Zk ZD Z1 u(span),cs((q z1*(dz z1,eE),hy(cs);ZI)ZO<=Xw;s++){zD<q Y8)zb j!=i)u[qU Za+s]-=ak[X1];}M W=dz ZD cs Zi=hy[q*W]zg zN<q;k++)Xc<=dz;y++zt a=k*W+y,z=(q-k)*W+y zE cs Yr!=eE)ZO<=zh l Zg,dz-y);s++)cs[a+W+s]zL cs[a+W+s],cs Yr+u[qU Zg+s])zE hy ZJ!=eE)ZO<=zh l[q-1-k],dz-y);s++)hy[z-W+s]zL hy[z-W+s],hy ZJ+u[qU[q-1-k]+s]zm hA Zk=hA[b+1]+cs[q*W+dz]zE it==bp zq ZI)ZO<=Xw;s++){ll h=eE Zl v zg v+s<=dz;v++)zb cs[i*W+v]!=eE&&hy[(i z1*W+dz-s-v]!=eE)h zL h,cs[i*W+v]+hy[(i z1*W+dz-s-v])zE h==eE zq ll hI=h+u[qU Za+s]-cs[q*W+dz]Yu q Y8)zb i!=j)hI+=mu[X1]Yu q Y8)zb i!=j){YW=X1 ZS z=(hI/q-mu Zg)/(m z1;ak Zg+=z zE abs(ak Zg)>(ZZ 45)zi}}}}Z1().swap(f);Z1().swap(d);Z1 i7((n0 z1*D);z2<q;i++)zD<i Y8){M w=XM zZ h=iY Xm Zl k=n0 ZC k>=0;k--zt b=cp Zg,ji=aC Zk==k&&b<m Zl s=Xw;s>=0;s--)za t=XM;t>=0;t--zt r=h+D*k+s*w+t Yv get Z5(ZR){J i7[D*(k z1+h+x*w+y]+(ji?ak[bY(b,i,x,j)]+ak[bY(b,j,y,i)]:0LL zm ZS z=get(s,t)Zj k==s+t+n0-Xw-XM)z+=4000000000000LL;
zb s<Xw&&b6 Zg.cb(Xu[s])&&c7[Xu[s]]Ze<=t)z zL z,get(s zZ t)+da(k Yx,t Yz t<XM&&b6 Zg.cb(X2 Zh)&&c7[X2 Zh]Za<=s)z zL z,get(s,t z1+da(k,j,t,i,s zw i7[r]=z zu zb zM}qi hW{ll aE;U key;M qz,aB;};qd<hW>bV={{0 YO 0,-1}};M ht zL n0+2,19);zU index(YY ht);qd<pair<ll,M>>cL={{0,0}};M eF zg ql(!cL Zt){pop_heap(cL Zp cL.qq(zw qh[f,g]=cL.back zo cL.pop_back Zn bV[g].qz<0 zq bV[g].qz=~bV[g].qz ZF(++eF&255)&&zM hW qo=bV[g];M x[Q],k zv fs zg ZI)x Xs Yl key/bL Za%(Xw z1,k+=x Za,fs+=o Za[x Za]zE k==n0){res=an Yf(k)res.a[p[--k]]=~bV[g].qz,g=bV[g].aB;zx}ZI)zb x Za<Xw){M y=Xu[x Za]ZF b6 Zg.cb(y)zq qf ok ZK zD<q Y8)zb x Ze<c7 Zf Ze)ok=Y;zG ok zq U key=Yl key+bL XF M h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yf(XY&&bV[XY].key!=key)h=(h z1&((YY ht)-1)ZS dy=Yl aE+zX fs+qA Zg)*Xl p+zX bN Zg)*Xl o ZF XY zJ bV zy>=200000){J Y;}XY=bV.qu zo bV.qk({ZZ 60,key YO 0}zm M id=XY;Ya u=bV[id]zE u.qz<0||u.aE<=dy zq u={dy,key,y,g};M z0=k+1==n0?m:cp[k+1],h0=D*(k z1 ZS ih=dy*(q-1)+hA[z0]zf x Za Zl z zn z<q;z++)zD<z Y8)ih+=i7[h0+iY ZJ Ze+x ZJ*(XM z1+x Ze]Z7 x Za Zj cL zy>=450000 zi cL Z0(-ih,id);push_heap(cL Zp cL ZM zm}J Y;}ll av,eX;M iq,f7 YC jl(Z2 p,X qq zt m=p.qu Zn m<=1)zx M qE Xj qA Xj bN Xj lo Xj hi XC bG all;zB qE[Yo Za]Yt zC:p)all zR Yo Za);U qP zv random=37499816439ULL Yu m zI{zp Yo X3,l=Xv,r=Xq;bT Zc zP Xt)zb YV(y))bT Zc zR y);qt l zj l,qE Zf z1;
XJ)zG YV(y))r zL r,qE Zf-1);lo X5 l;hi X5 r Zl t zg t<m zf t)zb l<=p Zh&&p Zh<=r)b6 Zh zR x)YI<<13 YI>>7 YI<<17;bQ X5 random;qP^=random;}M o zv w YQ zG YV(Yo Za))w+=V[Yo Za].p ZH 1,t=0 zc{zp Yo Za Zj YV(x)){qA Zh=o;bN[t++]=w;}qt o+=XP,w-=XI;}ag q zE iv(p,qA,bN,qq,q))goto gl;{bG jR Xx za z:p Xa Yo ZJ Zl h:p){zp Yo Zo Zj y==x||hi Zc>hi Zf||cW Xo||cW Zf Zc zq qf ok=qp Zl a:V Zf Zs)zb YV(a)&&!aU Zc Yr&&lo Yr<=hi Zc){ok=Y;qs;}zG ok YG a=Xl o-XP,b=XI-Xl p ZS d=zX Xl o)*XI-zX XP)*Xl p zE a<0||b<0 zJ d<=0||m>96 zq za t zn t<=n&&d>=0 zf t)zb t!=x&&t!=y zt g6=YV(t)?lo Zh:qE Zh,cv=YV(t)?hi Zh:qE Zh Zj cv>zk lo Zc,lo Zf)&&g6<hi Zc)d+=zh 0LL,zX a)*V Zh.p+zX b)*V Zh.o zm}zb d>0||(d==0&&x<y))jR Zf zR x Z9 zM}qi cw{bG ao;U h;M bk ZS val;};qd<cw>a,b;qd<qG>qT;qn M eb[YY 17];M qy XC a.assign(1,cw{all,qP YO 0});qT ZT Zw<m zf t){qy Zh=qT.qu Zn qy Zh>12000000 zi qV(eb YO qH eb);b ZT zD<(M)a zy zI{zG(++av&63)&&zM Ya u=X2;bG aS Zl z zg z<8 zf z){U f=u Y9.a ZJ&b6 Zh.a ZJ Yf(f Xa z Y0(f);f&=f ZC zG u Y9.aW(bT Zf))aS zR y zm}za z zg z<8 zf z){U f=aS.a ZJ Yf(f){M y=z Y0(f);f&=f-1 zE aS.aW(jR Zf))qa zf eX ZS qg=u.val+zX u.bk+qA Zh)*Xl p+zX bN Zh)*Xl o;bG ao=u Y9;ao.hd(y);U h=u.h^bQ Zf;M id=h&131071 Yf(eb[id]){Ya v=b[eb[id]-1]zE h==v.h&&!memcmp(&v Y9,&ao,qH ao)zW
id=(id z1&131071;}zG eb[id]zJ b zy==65536 zi b.qk({ao,h,u.bk+Xl o,ZZ 61});eb[id]=b.qu zo qT.qk(0 zm YW=eb[id]-1 zE qg<b Zg.val)b Zg.val=qg,qT[qy Zh+k]=(j<<9)|y zu}zb b Zt zi a.swap(b zm q=an ZH m-1,k zg i>=0 XR){qG h=qT[qy Za+k];Y2 X4=h&511;k=h>>9 zu gl:q.qM zo M aY Xx zB{zp Y2 XB x<1||x>n||aY Zc||Xv>i||Xq<i zi Xt)zG aY Zf zi aY Zc zn}zb q.c<an.c){qo=q;qX(zm zx}qm eG(zz qd<qd<M>>ba(1);zB ba Zi.qk(i)Yf(!ba Zt Y1<qq){qh p=qW(ba.back(zw ba.pop_back zo M m=p zy,a zv b zv aj zg zA m ze{M lo=n,hi zg zF Yt j<m zI{Ya v=V[Yo X3];lo zL lo,v.l);hi zj hi,v.r)Zj i&&lo<=p Xn)qs zE j+1<m&&hi>=p[j+1]YG d zL j+1-i,m-Yi+i)zE d>aj)aj=d,a=i,b=j+1 zu zb aj){ba Z0(p.qD()+a,p.qD()+b);p.erase(p.qD()+a,p.qD()+b);ba.qk(qW(p)ZV{++iq Yu m zI b6 Ze zP f7+=jl(p,qq zm}}}qc i5{M f8 zg qf bu(ZR){J Xq<Xl l||(aU Zc&cW Zf).any(zm qm eG(){zH){f8+=erase_if(Zb suc,[&](M y){J bu(x,y zm);erase_if(Zb aN,[&](M y){J bu(y,x zm zm}}qc SP{qi be{M O,P;zU v;};M jr,jy,fG,hq YC qA(qb be&a,qb be&b){J zX a.P)*b.O>zX b.P)*a.O;}qd<qd<M>>b7(ZQ ao,qf ha){qd<qd<M>>z Yf(ao.any()){size_t x=ao._Find_first zo ao.qL(x);z Z0(1,x);Ya v=z.back zo for(size_t i zg i<v zy ze{M u=v Za Yv qS=cW Zm|aU Zm;qS=(ha?qS:~qS)&ao;ao^=qS;for(size_t y=qS._Find_first zo y<N;y=qS._Find_next(y))v.qk(y);}}J z;}

qf iA(Z2 v,qd<be>&out,zz M n=v.qu Zn n>14 Yj aV=YY n;zU O(aV),P(aV),jt(aV),hM(aV);Z1 val(aV);M qS Xx zA n ze zD<n zI zb cW[v Za][v Ze])qS Za|=YY j Zl m zn m<aV zf m Xb zs m),r=m^(YY j);O[m]=O[r]+V[v Ze].o;P[m]=P[r]+V[v Ze].p;jt[m]=jt[r]|qS Ze;}za fQ=aV ZC fQ;){zb zM M aP Zu m=fQ;m;m=(m-1)&fQ)zG(jt[m]&fQ&~m)){zG aP||zX P[m])*O[aP]>zX P[aP])*O[m]||(zX P[m])*O[aP]==zX P[aP])*O[m]&&zO(qG)m)<zO(qG)aP)))aP=m;}zG aP zi za m zn m<=aP zf m)zb(m&~aP)==0){ll w=ZZ 62;M a7=-1 Zl x=m;x;x&=x-1 Xb zs x)zE qS Ze&m YG q=m^(YY j)ZS z=val[q]+zX V[v Ze].o)*P[q]zE z<w){w=z;a7=j zu val[m]=w;hM[m]=a7;}be a{O[aP],P[aP],{}}Zl m=aP;m;Xb hM[m]zE j<0 zi a.v.qk(v Ze);m^=YY j;}Z4 qk(qW(a zw fQ^=aP;}++hq;zx}qf bg(Z2 er,qd<be>&out,zz zb zM++fG zE er zy==1){zp er Zi;Z4 qk({XP,XI,{x}});zx}ZQ qS Zl x:er)qS zR x)Yv z=b7(qS,qp)YC cd=z zy>1;zG cd){z=b7(qS,Y)zE z zy==1)J iA(er,out,qq);sort(z Zp z ZM,[](Z2 a,Z2 b){J aU[a.front()][b.front()];})zf jy;}qt++jr;for(Z3 v:z){qd<be>p ZF bg(v,p,qq)zi for(Ya j:p){Z4 qk(qW(j zw ql(!cd&&out zy>=2&&qA(Z4 back(),out[out zy-2])){be b=qW(Z4 back(zw Z4 pop_back zo Ya a=Z4 back zo a.O+=b.O;a.P+=b.P;a.v.insert(a.v ZM,b.v Zp b.v.qq(zw}}}zb cd)stable_sort(out Zp out ZM,qA);zx}

M ev zv ey zv dI zv ex zg X fE zg qf dJ(ag&q,zz++ev;X t0=zl;M qE Xj cnt Xj rem Xx ag t YF z2<=n;i++Xa Y2 XB y<1||y>n zi qE Zf Yt}XL){cnt X5 M(Zb aN zy)zf rem[Xq];}za t0 zn t0<=n;t0++){zb(t0&31)==1&&zM M L=t0,b zg ql(L<n&&(b+=rem[L])<L-t0 z1++L;M a7 zg z3<=n Y8)zb cnt Ze==0&&XE l<=t0&&t0<=XE r&&XE r<=L&&(!a7||qE Ze<qE[a7]))a7=j;zG a7 zi t.a[t0]=a7;cnt[a7]=ZC--rem[V[a7].r];zS[a7]Zs)--cnt Zf;}M at Xx zB{M y=t.Xu zE at Zf||i<Xl l||i>Xl r zi za v:V Zf ZN)zG at[v]zi at Zf Yt}t.qM()zf ey;fE+=zl-t0;ex+=equal(t.a zZ t.a Xh Y2 z1 zE t.c>B zi++dI;q=t;zx}

qf jm(ag&q,zz X9;qd<be>e4;zG bg(z,e4,qq)Yj p zv at Xx for(Z3 b:e4)za x:b.v){at X5++p;Y2[p]=x;}zb p!=n zi zH zJ at Zc<Xv||at Zc>Xq)J dJ(q,qq);XJ)zb at Zc>=at Zf zi}q.qM zo zx}qm bq(zJ n<20)J;ag z zE jm(z,zl+.028)&&z.c<=B){qo=z;qX(zm}}

M main(){read zo an.c=ZZ 62;construct(0.)zE n>1){zA 65536 ze hk Xs log((i+.5)/65536.);zA 8&&(!ai||i<2)ze construct(fR()*.25)ZF ai)SP::bq zo zG ai){dM::f3 zo construct(0.,qp);zG ai){qo=an;gT(bM*.8 zm zG ai)hS::aG(bM*.81)ZF ai)i4::eG(bM*.26);zG ai)i2::find(bM*.68 zm qo=an Yw zG ai)eR(zl,bM,qp)Zj ai Y1+.002<bM){i5::eG zo Xd Yw il(Q+n*85000.);X fr=.09;fo zo X bU=zl;eR(bU,bU+(bM-bU)*fr,Y);f0(bM);dN::fK(Y zm}Ya res=ai?aj:an;

zB printf("%d%c",res.Xu," \n"[i==n]zm
