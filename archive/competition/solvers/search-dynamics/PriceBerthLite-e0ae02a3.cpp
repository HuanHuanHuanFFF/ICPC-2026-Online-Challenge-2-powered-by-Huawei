#include <functional>
#pragma GCC optimize("O1")
#if __has_include(<bits/chrono.h>)
#include <bits/chrono.h>
#else
#include <chrono>
#endif
namespace MfDeadlineClock{
static const auto epoch=std::chrono::steady_clock::now();
static inline double ticks(){double c=std::clock(),w=std::chrono::duration<double>(std::chrono::steady_clock::now()-epoch).count()*CLOCKS_PER_SEC;return c>w?c:w;}
}
#define clock() MfDeadlineClock::ticks()
#define Za for(
#define Zb if(
#define Zc zn(
#define Zd );}
#define Ze __builtin_ctz(
#define Zf (qa
#define Zg ){qa
#define Zh min(
#define Zi ;}}
#define Zj dc=ll(po[d]-po xg)*(pp xg-pp[a])-ll(po xg-po[a])*(pp
#define Zk zi(
#define Zl )qd;
#define Zm {qa
#define Zn +1]
#define Zo ;qb
#define Zp zw(
#define Zq )zm
#define Zr .set(
#define Zs __builtin_popcount(
#define Zt ;qp(
#define Zu zx(
#define Zv =[&](
#define Zw -1]
#define Zx zZ){
#define Zy ));
#define Zz zk k){
#define ZA max(
#define ZB +1)
#define ZC )qo;
#define ZD >=qs)
#define ZE -1)
#define ZF ll(
#define ZG zs>=qs
#define ZH zd 1;i
#define ZI ++]=
#define ZJ qa u=
#define ZK .a[
#define ZL +1,
#define ZM zh l
#define ZN ){J
#define ZO [z]
#define ZP ){++
#define ZQ zo r.L;j<=r.H z3)
#define ZR qe qh
#define ZS qe qa
#define ZT af=(bg-qx)/(qs-qx
#define ZU .qn()
#define ZV l ze
#define ZW ;}qa
#define ZX .ql(
#define ZY .cb(
#define ZZ ;ll
#define Z0 zV q;i++)
#define Z1 z3){
#define Z2 bitset<N>
#define Z3 =read zy
#define Z4 =qq;
#define Z5 <-xi S/2)
#define Z6 ++)
#define Z7 d.bp zE zj
#define Z8 ;};
#define Z9 ){zt
#define Ya zr zX
#define Yb fill(
#define Yc aO xd=W xd[zC[i
#define Yd [h]
#define Ye ;qa
#define Yf zj=
#define Yg -1;
#define Yh ){qb
#define Yi <<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0
#define Yj ;qi
#define Yk out.
#define Yl ][p[
#define Ym .emplace_back(
#define Yn &&zs
#define Yo qa s zl s
#define Yp +1.e-13
#define Yq +1;
#define Yr xc){
#define Ys [a]
#define Yt =qc;
#define Yu ;qh
#define Yv zg,zq
#define Yw qj qa
#define Yx zr;
#define Yy ze;
#define Yz qf<
#define YA de(b,i,s,j
#define YB a zp
#define YC >=0;
#define YD (a,
#define YE zu zz y
#define YF zi zU
#define YG Za qa
#define YH ){Zb
#define YI beta*ZA-250000,Zh 0,qL))-dJ*dc+em*jitter zy Zb aA>=0)h-=xi g6[aA]*aa Zc as&&h>qN-bz)h
#define YJ )Zc
#define YK zq zl j<=n/8 z3)Za zF 1;k<256 Zz zd j*8+Ze k);table zp zE=table zp[k&(k ZE]+(i<=n?
#define YL zi Zf
#define YM ;Zb
#define YN Za zV
#define YO Zb!
#define YP Za zT
#define YQ ;}Zb
#define YR ;Za
#define YS Zc!
#define YT t Zg h Zp 3,(t ZE/5);qH YD a+h,a+t,greater<qa>(Zy
#define YU ll Zf(op zE))*qa(a>>32)-ll Zf(a))*qa(op zE>>32)
#define YV Zd}
#define YW Zd qA
#define YX Zd Zb
#define YY [a ZK
#define YZ xa<bI ze Zz zo target ze zE Zc aP zp==aK Zl
#define Y0 k,i,s,j,t Zy Zb t<l zp
#define Y1 [k Zw
#define Y2 V ZO.
#define Y3 s=ZV;s YC s--)Za zD l zp;t YC t--Zg r=h+
#define Y4 bi ze ZY j)){bi ze Zr j);fZ zp[cnt zp ZI
#define Y5 Zn]
#define Y6 zj||ZM>i||xh<i
#define Y7 Za zo
#define Y8 =zs Zc bg ZD J;ZT Zd
#define Y9 )Zb
#define Xa Za zG zl y
#define Xb sort(
#define Xc qB qa
#define Xd qA Zb
#define Xe dU()&
#define Xf [k Zn
#define Xg Zq qa
#define Xh Z6 Zb
#define Xi D>0?
#define Xj 1LL<<
#define Xk 1<<
#define Xl *64+qu(
#define Xm make_unique<array<array<iw,2>,N
#define Xn zh p
#define Xo zh o
#define Xp u.b=u.
#define Xq template<
#define Xr qe zN&
#define Xs for z4
#define Xt aw Zp aw,
#define Xu Yz ll>
#define Xv qr=ah;qJ zy
#define Xw ix zp
#define Xx bc<qc>(ac,ac+t,ac+u);qA Za ZJ
#define Xy [1]
#define Xz Zo p0 Zu e0,e1),p1 Zu e2,e3);
#define XA Zk zd
#define XB Zg z=
#define XC Zd qa
#define XD ZG Zq
#define XE Z8 qm
#define XF Yb bT+l,bT+
#define XG V zp.
#define XH +w Zw
#define XI (zL zz b zz
#define XJ ||aC-aK>=250000){bg=zs;aK=aC
#define XK ZO,q);q.qD=v-bC
#define XL ;random^=random
#define XM *aa
#define XN length(
#define XO b ZN a.
#define XP an ZK p
#define XQ <=qs zk
#define XR ,0,
#define XS zl qa
#define XT zh suc
#define XU ze zS
#define XV zW Zc x<1||x>n
#define XW zH a,
#define XX swap(
#define XY qr.
#define XZ n+1-
#define X0 index Yd
#define X1 delta zj
#define X2 construct(
#define X3 bP zj
#define X4 bJ>0?
#define X5 all ZY
#define X6 [p xg Yl
#define X7 [p Ys Yl
#define X8 Zk zT
#define X9 ZL z*4);memmove(p+a+z ZL p
#define Wa Yg i YC--i
#define Wb I(500000)*
#define Wc .qz()+
#define Wd .clear
#define We *p=zC
#define Wf )&&
#define Wg au.
#define Wh [d]
#define Wi [2]
#define Wj +=100.*(exp(ag)-exp(aW))/
#define Wk zK}
#define Wl bS::
#define Wm [q]
#define Wn ){qh
#define Wo &255]+table[b
#define Wp ze]
#define Wq ze[
#define Wr read(
#define Ws r[m ZI q.
#define Wt qj qv
#define Wu long long
#define Wv load(
#define Ww ht zS
#define Wx gnu::vector_size(16)]]=
#define Wy f.qU.
#define Wz aH zj
#define WA [4]zX
#define WB [&]Zf
#define WC ;--
#define WD ){zG=
#line 2 "CF2291A-PriceBerth.cpp"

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
#define J return
#define qa int
#define qb double
#define qc false
#define qd continue
#define qe const
#define qf vector
#define qg namespace
#define qh auto
#define qi bool
#define qj inline
#define qk count
#define ql push_back
#define qm struct
#define qn value
#define qo break
#define qp while
#define qq true
#define qr cur
#define qs end
#define qt next
#define qu __builtin_ctzll
#define qv void
#define qw size
#define qx start
#define qy mask
#define qz begin
#define qA else
#define qB constexpr
#define qC include
#define qD rank
#define qE unsigned
#define qF before
#define qG sizeof
#define qH nth_element
#define qI release
#define qJ reset
#define qK prev
#define qL weak
#define qM hash
#define qN second
#define qO using
#define qP left
#define qQ span
#define qR assess
#define qS last
#define qT memcpy
#define qU move
#define qV retain
#define qW right
#define qX high
#define qY base
#define qZ clamp
#define za memset
#define zb static
#define zc qa i=1;i<=n;++
#define zd qa i=
#define ze [i]
#define zf <=n;++
#define zg qa i
#define zh V[x].
#define zi ;for
#define zj [x]
#define zk ;++
#define zl =0;
#define zm J qc;
#define zn ;if
#define zo qa j=
#define zp [j]
#define zq qa j
#define zr [N]
#define zs cpu()
#define zt qa x=
#define zu qa x
#define zv ;qa
#define zw =min
#define zx =max
#define zy ();
#define zz ,qa
#define zA [y]
#define zB .qw()
#define zC qr.a
#define zD qa t=
#define zE [k]
#define zF qa k=
#define zG qa y
#define zH qe ad&
#define zI .qz(),
#define zJ [t]
#define zK J qq;
#define zL qa a
#define zM 0;i<
#define zN qf<qa>
#define zO .000002*
#define zP [i-1]
#define zQ [0]
#define zR .qs()
#define zS [u]
#define zT zq zl j<
#define zU (zc i)
#define zV zd zM
#define zW .a ze
#define zX zr,
#define zY V zA.
#define zZ zk i
#define z1 =0 zi
#define z2 (zd 0;i zf i)
#define z3 zk j
#define z4 (zt 1;x zf x)
#define z5 (zD 1;t zf t)
#define z6 (zG:zh aY)
#define z7 ze zp
#define z8 (zo 1;j zf j)
#define z9 zr={}
#define xa qa k zl k
#define xb V ze.
#define xc qb qs
#define xd [zC ze]
#define xe .empty()
#define xf [j-1]
#define xg [b]
#define xh zh r
#define xi ab::
#define xj =0,
#define xk zj zA
#define xl ze=
#define xm for zU
#line 16 "short.cpp"
qO qg std;qO ll=Wu;Xc N=508 Zo bN=4.52;qj qb zs{J clock()*(1./CLOCKS_PER_SEC Zd qg hs{char eF[Xk 16];zt 0,y zl Yw qt(YH x>=y){x zl y=Zf)fread(eF,1,qG eF,stdin YJ!y)J 0;}J eF[x++];}ll Wr qi f=qc Zg c=qt zy qp(c<=32&&c)c=qt zy ll a zl qp(c>='0'&&c<='9'){a=a*10+c-'0';c=qt zy}Zb f){zF 1000;a*=k Zc c=='.'){c=qt zy qp(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qt zy}}}J a Zi uint64_t dA=14536031621304249141ULL;qj uint32_t dU(){dA^=dA<<7;dA^=dA>>9;J(uint32_t)dA;}Yw aT Zf n ZN qa((uint64_t(dU())*n)>>32 Zd qj qb fn(ZN(dU()+.5)*0x1p-32;}qm aM Zm g,e Z8 qj aM operator+(aM a,aM b ZN{a.g+b.g,a.e+b.e};}qj aM operator-(aM a,aM b ZN{a.g-b.g,a.e-b.e};}qm eu Zm l,r,o,p;zN aY,suc Z8 qa n,m ZZ B,cS Zo br;eu V zr zv Q;aM E zr zr zv bX zX nt;Z2 bP zX aH zr zv dl Yx qm ad{zL z9 ZZ c XS g xj e zl qv qR(){c=cS;g=Q;e zl ll o z1 zU{zt a Yy c+=o*Xn;o+=Xo;aM s=E[a zP]zj;g+=s.g;e+=s.e Zi qb qn()qe{J(g==0&&n>1?-60.:log((qb)ZA g,1)))-c*br-zO e Zi qr,ah,an Zo ag=-1e60 Yj aj Yt qv Wr){qO hs::read;n Z3 ll L Z3 B Z3 br=1./B;xm{Q+=Wr 1);eu&h=V Yy h.o Z3 h.p Z3 cS+=L*h.p+Wr)*h.o;}xm for z8 E z7.g=Wr 1);xm for z8 E z7.e=Wr 1);m Z3 Za ZH<=m zZ Zg u=Wr),v Z3 V zS.suc ZX v);V[v].aY ZX u XC cnt Yx xm{xb l Z3 xb r=Wr YJ!(cnt xl Zf)xb aY zB))bX[nt ZI i;}YN n Zx zt bX Yy ZM Zu ZM,1+Zf)X3.qk(Zy Za zG:XT){zY l Zu zY l,ZM ZB;bP zA|=X3;bP zA Yf qq YS--cnt zA)bX[nt ZI y Zi
Za zd n Wa Z9 bX Yy xh Zp xh,n-Zf)Wz.qk(Zy for z6{zY r Zp zY r,xh ZE;aH zA|=Wz;aH zA zj Z4}++dl[xh]Zi qv qV(YH XY c<an.c)an=qr Zc XY c<=B Yh v=qr ZU Zc v>ag){aj Z4 ah=qr;ag=v Zi}qg dC{qm hj Zm u,dT ZZ eP XE Cut{Yz hj>dE[N+2]zv eW[N+2],de[N+2],q[N+2];zb Xc S xj T=N;qv bU(YE,ll aw){dE zj ZX{y zz(dE zA zB),aw});dE zA ZX{x zz(dE zj zB)-1,0}Zd qi bfs(){za(eW XR qG eW);eW zQ=1;q zQ XS h xj t=1 Zt h<t Z9 q[h++]YR qh&a:dE zj Y9 a.eP>0&&!eW[a.u])eW[a.u]=eW zj ZL q[t ZI a.u;}J eW[T];}ll push(zu,ll aw YH x==T)J aw YL&k=de zj;k<Zf)dE zj zB Zz hj&a=dE zj zE Zc a.eP>0&&eW[a.u]==eW zj ZB{ll z=push(a.u,Zh aw,a.eP)YJ z>0){a.eP-=z;dE[a.u][a.dT].eP+=z;J z Zi}eW zj zl J 0;}qv fc(){qp(bfs()){za(de XR qG de)Zt push(S,Xj 60)>0){}}}};Cut gf zv cZ zX cQ Zo pr Yx qv fh(Xr s){ll O xj P=0 zk cQ YR zu:s)O+=Xo,P+=Xn,cZ Yf cQ,gf.dE zj Wd(YJ s zB>1){gf.dE zQ Wd zy gf.dE zr Wd()Zk zu:s){ll z=Xn*O-Xo*P YM z>0)gf.bU(0,x,z);Xd z<0)gf.bU(x,N,-z)zi z6 Zb cZ zA==cQ)gf.bU(x,y,Xj 58 Zd gf.fc zy zN a,b Zk zu:s)(gf.eW zj?a:b)ZX x)YM!a xe&&!b xe){fh(a);fh(b);J Zi qb f=5.*P/(O+5.*P)Zk zu:s)pr Yf f;}qv fF(){zN all(n);iota(all zI all zR,1);fh(all YV qi i3 Zf l zz r,Yr zF r-l+1 Zc k<2||k>20 Xg id z9,pr[21]={},ok[21]={}zv a[21];YN k Zx zt zC[l+i];a xl x;id Yf Xk i;}YN k Zx zt a ze zi z6 pr ze|=id zA X8 k z3 Y9 l+j>=ZM&&l+j<=xh)ok zp|=Xk i;}
ZS L=Xk k;qB ll gd=Xj 61;zb ll f[Xk 20];zb qa fR[Xk 20];zb qE char cr[Xk 20];Yb f ZL f+L,gd);f zQ zl fR zQ z1 Zf s zl s<L-1 zk s Y9 f[s]!=gd YH(s&8191)==0 Yn>qs Xg v=ok[Zs s)]&~s Zt v){zo Ze v);v&=v-1 Zc pr zp&~s Zl zD s|(Xk j);eu&h=V[YB]ZZ g=f[s]+ZF fR[s])*h.p Zc g<f zJ){f zJ=g;fR zJ=fR[s]+h.o;cr zJ=j Zi}Zb f[L Zw==gd Xg z=L-1 XA r;i>=l WC i){zo cr ZO;z^=Xk j;zC xl YB;}Wk qv gk(xc Zg gZ xj l=1 Zk ZH<=n Yn<qs Zx gZ Zu gZ,V xd.r)YM gZ==i){i3(l,i,qs);l=i+1 Zi XY qR zy qV zy}qg bL{qO Bits=Z2;qO U=uint64_t;qm Lot{U free[8]{},aI XS qt zX qK zX qX xj a4 xj qD zl qv open(){qt zQ=1 zi z5{qt zJ=t Yq qK zJ=t-1 zv q=t>>6;free Wm|=U(1)<<(t&63);aI|=U(1)<<q;}qK[n Zn=n;}qv put(zu Zg q=x>>6;U az=free Wm&(~U(0)<<(x&63)YJ!az){U qy=aI&(~U(0)<<(q ZB YJ!qy){qX=n Yq J;}q=qu(qy);az=free Wm;}zo q Xl az);free Wm^=az&-az YS free Wm)aI^=U(1)<<q;qX Zu qX,j YJ j<=a4){--qD Zc j==a4)a4=qK zp;}qt[qK zp]=qt zp;qK[qt zp]=qK zp ZW qx Zf d YH d<=0)J 1 Zt qD<d)++qD,a4=qt[a4]Zt qD>d)--qD,a4=qK[a4];J a4+1 Zi;Bits bE(ZS*eU zz k YH k<1||k>n)J{}zv l=1,r=XZ k;Bits hU,aY,dw;YN k Zx zt eU ze Zc hU zj||aY zj)J{};l Zu l,ZM-i);r Zp r,xh-i YJ l>r)J{};hU Zr x);aY|=X3;dw|=Wz;}aY&=~hU;dw&=~hU Zc(aY&dw).any())J{}zv bq zr{},link zr{};xm YO hU ze YH aY ze)l Zu l,xb l ZB Zc dw ze)r Zp r,xb r-k)zv d=aY ze?1:xb r;link xl bq Wh;bq Wh=i YQ l>r)J{};Lot p;p.open()zv m xj delta zr{}YL b=1;b zf b){
Y7 bq xg;j;j=link zp){p.put(dw zp?n+1:XG l)zk m ZW h=b-k+1 YS m||p.qX<h Zl
#line 77 "short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
Za zD 1,v zl t<=r zk t){v+=delta zJ YS v&&t>=l)ans Zr t Zd J ans Zi qg ho{Xc K=20;qO U=qE zv qP zX qW zX cN Ya c2 zr[K],c4 zr[K],aB zX cU zr ZZ av,eC,iH zv width Yj f2(Yr xm{YO(i&31)Yn>qs Zq qh bE=bL::bE(&i,1 YJ bE.none()Zq zL=1,b=n Zt!bE Ys)++a Zt!bE xg)--b;qP xl a;qW xl b;}Yb dl,dl+n ZL 0)YF{xb l=qP Yy xb r=qW ze zk dl[qW Wp;}Wk ll d4[K]Wi[1024];qj ll at Zf s zz c,zq ZN cN[c2[s][c]][c2[s]zp];}qi bk(Yr width XS id z9,qY z9,used zl Yb aB,aB+n ZL 0);Yb cU,cU+n ZL 0)zi z5{Xs Zb ZM==t Zg h=Ze~U(used)YJ h==K){width=K Yq zm}width Zu width,h ZB;id Yf h;used|=Xk h Zk zo t;j<=xh z3)c2 zp Yd=x;cU[xh]|=Xk h;}aB zJ=used;used^=cU zJ YQ zs>qs||!width Zq ll lower=cS YF Y7 1;j<i z3 Zg u=xb o*XG p,v=XG o*xb p zv ah=(aH z7||xb r<=XG l)?u:(aH zp ze||XG r<=xb l)?v:Zh u,v);lower+=ah;cN z7 Zu 0,u-ah);cN zp ze Zu 0,v-ah YX lower>B Zq ZS qw=Xk width,az=width/2,lo=Xk az,hi=qw>>az zv cv[K Zn={},aL xj fI zl zN key(qw)X8 qw z3)key zp=cv[Zs j)]++zi z5{fI+=Zs cU zJ);qY zJ=aL;aL+=cv[t-fI]YQ zs>qs Zq qB ll gd=Xj 61;Yz qE char>dK(aL);Xu al[]={Xu(qw,gd),Xu(qw,gd)};zN aI Wi;al zQ zQ=lower;aI zQ ZX 0)zi z5{Zb zs>qs Zq zL=(t ZE&1,b=1-a;aI xg Wd zy ll constant[K]YL h zl h<width zk h Y9 aB zJ>>h&1 Z9 c2 zJ Yd,q zl for z6 Zb zY r>=t)q|=Xk id zA;c4 zJ Yd=q ZZ z z1 z8 Zb XG r>=t)z+=cN zj zp;
constant Yd=z Zk zo 1;j<lo z3)d4 Yd zQ zp=d4 Yd zQ[j&(j ZE]+at(t,h,Ze j Zy Y7 1;j<hi z3)d4 Yd Xy zp=d4 Yd Xy[j&(j ZE]+at(t,h,az+Ze j)Zd YG s:aI Ys YH!(++av&8191)Yn>qs Zq ll qn=al Ys[s];al Ys[s]=gd Ye ai=aB zJ&~s,cL=ai&cU zJ Zc cL YH cL&(cL ZE Zl ai=cL;}qp(ai Zg h=Ze ai);ai&=ai-1 Zc c4 zJ Yd&~s)qd zv qt=(s|(Xk h))&~cU zJ zk eC ZZ v=qn+constant Yd-d4 Yd zQ[s&(lo ZE]-d4 Yd Xy[s>>az]Zc v>B ZP iH;qd YQ v>=al xg[qt]Zl Zb al xg[qt]==gd)aI xg ZX qt);al xg[qt]=v;dK[qY zJ+key[qt]]=h Zi Zb aI xg xe Zq}ad q=qr zv s z1(zd n;i WC i Zg h=dK[qY ze+key[s]];q zW=c2 ze Yd;s=(s|cU ze)^(Xk h Zd q.qR(YJ s||q.c!=al[n&1]zQ||q.c>B Xg qD z9;xm{zt q zW YS x||x>n||qD Y6 Zq for z6 YO qD zA Zq qD Yf i;}qr=q;qV zy Wk qv aD(Yr YO f2(qs))J;qr=an;gk(qs YJ!aj)bk(qs YV qb ba Yx qv X2 qb cx,qi iso=qc Zg cnt zX rem z9 Zo iv zr ZZ O zX P zr XA n Wa Z9 bX Yy O Yf Xo;P Yf Xn;cnt Yf zh aY.qw zy qh&s=XT YM s zB>1)Xb s zI s zR,[&](Yv ZN O ze*P zp<O zp*P Yy})YR zG:s Y9 zY aY zB==1&&O zj*P zA>O zA*P zj){O zj+=O zA;P zj+=P zA;}ba Yf iv Yf 5.*P zj/(O zj+5.*P zj)+cx*(fn()-.5 YJ iso)iv Yf dC::pr zj+cx*(fn()-.5);rem Yf dl zj;}for z5 Zm ax=t,q zl qp(ax<n&&(q+=rem[ax])<ax-t ZB++ax Zo key=-1.e80;zu zl for z8 YO cnt zp&&XG l<=t&&XG r<=ax&&iv zp>key){x=j;key=iv zp;}
#line 118 "short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
qa ix zX po zX pp zX bA zX bb zr zv sl zX sr Yx aM cI zr zv gl Yx Yw le(zu Zg v=bA zj Zc v)J v;v=ZM zi z6 v Zu v,ix zA ZB;J bA Yf v;}Yw ri(zu Zg v=bb zj Zc v)J v;v=xh Zk zG:XT)v Zp v,ix zA ZE;J bb Yf v;}Wt bD Zf l zz r,qi qJ=qc Zg*a=zC XA l;i<=r Zx zt a Yy eu&h=V zj;ix Yf i;po xl po zP+h.o;pp xl pp zP+h.p;sl xl i-h.l;sr xl h.r-i;cI zP=E[a zP]zj YM!qJ){YG u:h.aY)bb zS z1 Zf u:h.suc)bA zS zl}}cI[r]=E[a[r]][a[r Y5;}qv qJ(){za(bA XR qG bA);za(bb XR qG bb);bD(1,n,qq Zd qj qi shift Zf b zz c zz d YH!d)J qq zv*z=d>0?sr:sl zv h=abs(d)YR zo b Yq j<=c z3 Y9 z zp<h Zq Wk qj qi je XI d YH b==a ZB J ri(zC xg)>=d XA b;i>a WC i YH sr ze<d-b Zq Za zq:V xd.suc Y9 Xw>b&&Xw<=d Zq}Wk qj qi dT(zL zz c zz d YH c+1==d)J le(zC Wh)<=a+1 XA c Yq i<=d Zx Zb sl ze<c-a Zq Za zq:V xd.aY Y9 Xw>a&&Xw<=c Zq}Wk qm cB{zL,b,c,d ZZ dc;aM dx;qj qi ok()qe{Zb b==c YH b-a<=d-c)J je YD b,d Wf shift(c,d,a-b);J dT YD c,d Wf shift YD b,d-c Zd J je YD b,d Wf dT YD c,d Wf shift(b,c,d-c-(b-a)Zd Wt gI(Zg We Zc b==c){dx=E X7 b Y5+E X6 d Y5+E[p Wh Yl a Y5-cI Ys-cI xg-cI Wh;Zj Wh-pp xg YW{dx=E X7 c Y5+E[p Wh Yl b Y5+E[p[c]Yl a Y5+E X6 d Y5-cI Ys-cI xg-cI[c]-cI Wh;Zj Wh-pp xg)+ZF po Wh-po[c])*(pp[c]-pp xg)-ZF po[c]-po xg)*(pp Wh-pp[c]YV Wt apply(Zg We;zt b-a,y=c-b,z=d-c;
YO y YH x<=z){qT(gl,p+a ZL x*4);memmove(p+a ZL p+b ZL z*4);qT(p+a+z ZL gl,x*4 YW{qT(gl,p+b X9+a ZL x*4);qT(p+a ZL gl,z*4 YV Xd x==z){Za ZH<=x zZ)XX p[a+i],p[c+i]YW{qT(gl,p+a ZL x*4);qT(gl+x,p+c X9+b ZL y*4);qT(p+a ZL gl+x,z*4);qT(p+c+z-x ZL gl,x*4 Zd XY g+=dx.g;XY e+=dx.e;XY c+=dc Zc y&&x==z Zg u=po xg,v=pp xg;bD(a ZL b);u=po xg-u;v=pp xg-v Zk zF b Yq k<=c Zz po zE+=u;pp zE+=v;}bD(c ZL d YW bD(a ZL d YV Zo aa=1 zv f3 zX hc zr Yx qv hP(qb ak Yh s xj s2 XS qk zl xm{qh h Zv zq ZN E z7.g-ak*zO E z7.e;}zv t zl for z8 Zb i!=j&&!bP z7&&xb l+1<=XG r&&XG l<=xb r ZB{Zb aH z7&&(aH ze&bP zp).any()Zl hc Wq t ZI j;s+=h(j);s2+=h(j)*h(j)zk qk;}Xb hc ze,hc ze+t,[&](YE ZN h(x)>h(y Zd);f3 xl t YQ qk)aa Zu 50.,sqrt(ZA 0.,s2/qk-(s/qk)*(s/qk)))Zd Yw cT Zf h){zD Xe 7 YM t<2)J h Zc t<5)J Zh h,12 YJ t==5)J Zh h,4);J 1+aT(h Zd Yw XN ZN 1+Ze(Xe 0x3fff)|0x4000 Zd qj qi f0(cB&u zz fL){zd 1+aT(n),x=zC ze Zc fL<4){qi iI=Xe 1 zv h=iI?ri(x)-i:i-le(x YJ h<1 Zq zo 1+aT(cT(h)YJ iI){u.a=i Yg Xp c=i;u.d=i+j;}qA{u.a=i-j Yg Xp c=i Yg u.d=i YQ fL>=2&&j>1 YH iI)u.c=u.d Yg qA Xp a+1 Zi Xd fL<8 YH i==n Zq zo i+1+aT(cT(n-i Zy u.a=i Yg u.d=j YM fL<6 YH Xe 1)u.c=u.b Zp i+XN)-1,j ZE;qA Xp c Zu i,j-XN)YW Zm l=XN),r=(Xe 1)?l:XN YJ l+r>j-i+1 Zq Xp a+l;u.c=u.d-r Zi qA{zF f3 zj YS k Xg v=hc zj[aT(Zh k,8+aT(48)))];zo ix[v]Zc i+1==j Zq
zD XN YJ i+1<j YH Xe 1){u.a=i;Xp c=j Yg u.d Zp n,j+t-1 YW{u.a Zu 0,i-t);Xp c=i;u.d=j-1 Zi qA{u.a=j Yg u.d=i;Xp c=(Xe 1)?Zh i-1,j+t ZE:ZA j,i-t YV Wk ll ij xj cY xj fx zl qb gO[65536];qv ew(qb qx,qb aN,qi al YH!(aN>qx))J Zo dM=al?2.5e8:aa*.65 Zo fk=al?4e4:aa*.038 YL hB zl zk hB Yh f=(zs-qx)/(aN-qx YJ!(f<1.))qo Zo T=dM*pow(fk/dM,f)Zk xa<4096 Zz cB v zk ij YS f0(v,aT(al?8:12))||!v.ok())qd zk cY;v.gI(YJ!al&&XY c+v.dc>B Zl qb eJ=al?-qb(v.dc):v.dx.g-ZA XY g,1000)*(zO v.dx.e+v.dc*br)YM eJ<0&&eJ<T*gO[Xe 65535]Zl v.apply()zk fx;qV(YJ al&&aj)J Zi}alignas(64)qa W Ya aO zr Zo ak;qg hv Zm lo zX hi zX k0 zX delta zr zr ZZ y0 zr Yx qv Wv){Za zt 1;x<=n;x Z6{zL xj b zl ll z z1(ZH<=n;i Xh i!=x Zg c=xb o*Xn,d=Xo*xb p YM X3 ze||xb r<=ZM ZP a;}qA YO Wz ze&&xh>xb l){X1[b ZI c-d;z+=ZA 0,d-c YV k0 Yf a;lo zj Zu a,ZM ZE;hi zj Zp a+b,xh ZE;Xb X1,X1+b);y0 zj Ys=z;YG t zl t<b;t Z6 y0 zj[a+t Zn=y0 zj[a+t]+X1 zJ Zi ll iG(YE){zL Zu lo zj,lo zA ZE,b Zp hi zj,hi zA ZE Zc a>b)J Xj 55 Zt a<b){zD(a+b)/2 YM X1[t-k0 zj]+delta zA[t+1-k0 zA]<0)a=t Yq qA b=t ZW d=aH xk||xh<=zY l?0:ZA 0,Xo*zY p-zY o*Xn);J max<ll>(d,y0 zj Ys+y0 zA[a Zn-d YV qa wk zr Yx qv hM(){ak Zu XY g,1)zv u z9,v z9;zb qi good zr Yx Xs YG t zl t<f3 zj zk t)good zj[hc zj zJ]Z4 Za zu zl x zf x)Xa zf y)W xk=E xk.g-lround(zO ak*E xk.e);hv::load zy
Za zt 1;x<=n;x Z6 YP f3 zj;j Z6{zG=hc zj zp;wk xk=lround(Zh aa*.47,hv::iG(x,y)*(ak*br*.22)Zy W xk-=wk xk;}YG it zl it<3 zk it){Xs{zL zX t z1(zG=1;y zf y Y9 good xk)a[t ZI W xk-v zA YM YT u Yf a Yd Zi Za zG=1;y zf y){zL zX t zl Xs Zb good xk)a[t ZI W xk-u zj YM YT v zA=a Yd Zi}u zQ=-accumulate(v ZL v+n ZL 0)/n;v zQ=-accumulate(u ZL u+n ZL 0)/n Zk zu zl x zf x)Xa zf y)W xk-=u zj+v zA-wk xk;}alignas(64)float cx[8192];qj qb jitter(){uint32_t u=dU(),j=u&4095 Zc j==4095)j=4096+((u>>12)&4095);J cx zp;}Wu dj,dZ,imps,aC zv dX[11]zX fN=760,fj=97,iM=1;

qv eT(){YG h zl h<=10 zk h)Xs dX Yd Yf h==10?n:Zh n,2+qa(fN*(.22+h*.17)/x)XC dF=1,fy=645,aG xj ey=5 Zo ez=.16,gz=.395 ZZ ex xj eA xj eB zl qm Arm Zm floor zX qt zX er zX ok Yx}fz,gA;qg bS Zm aJ=7,qQ=99,capacity=3 Zo bK=.85,cK=.10,ds=0.,bf=.95 ZZ eL,e9,iQ,ir,fU;qm hp Zm qk xj x[3],y[3]zv de(zo 0)qe{J j>=qk?-1:ix[x zp]ZW dp(zo 0)qe{J j>=qk?0:ZA 0,-W[x zp][y zp]Zd qb gX()qe{qh v Zv zg ZN qZ(dp(i)-cK XM,0.,bf XM Zd;J bK*v(0 Zd qi apply(qe cB&q zz&p Zg*a=zC zv r[7],m xj qK=Yg qh key Zv zq ZN aO[YB]Z8 YN qk zZ XB ix[x Wp Zc a[z Zn==y ze ZP iQ;r[m ZI z Zc qK<0)qK=z;}qA++ir;}qi aQ=qK>=0&&key(qK)+ds XM<Zh 0,key(p)YJ aQ ZP e9;p=qK;}Ws a;Ws d;Ws a+q.d-q.b Zc q.b!=q.c)Ws a+q.d-q.c;qk z1(zV m zZ XB r ze,v=key(z YJ z==p||v>=-cK XM Zl zo qk Zc j==capacity&&aO[x xf]<=v Zl Zb j==capacity)--j;qA++qk Zt j&&aO[x xf]>v){x zp=x xf;y zp=y xf WC j;}x zp=a ZO;y zp=a[z Zn zk eL;}J aQ Zi;}qg ab{Xc S=Xk 23 zv bg,hY Wi={51,51},bv Wi Zo g6 Wi={.30,.08};Yw code(zu ZN(S/2-x)>>23;}Yw i9(zg ZN i!=bg;}Yw hO Zf&a zz&b zz&c zz&d zz m Zg r=code(m),aB=i9(r YJ!bv[aB])J Yg Zb m==a)a+=r*S;Xd m==b)b+=r*S;Xd m==c)c+=r*S;qA d+=r*S;J aB;}qm hn Zm*where,qF XE hk{hn a[512]zv used zl qv cZ Zf&x zz d){a[used ZI{&x,x};x+=d;}qv im Zf b=0){qp(used>b Wn[p,v]=a[--used];*p=v Zi qv dw Zf&x YH x<-S/2 Zg r=code(x),k=i9(r);cZ(x,r*S);cZ(bv zE,-1 YV};}qm ev Zm f[3],g[3],gU Zo bz=0.,bx=0.,dO,aw Yj as;
qv cM(qe Wl hp&wait,qi hg zz k=0){gU=wait.qk Zk zV 3 Zx f xl wait.de(i);g ze Zp 250000,wait.dp(i)Zd as=(Wl aJ&2 Wf(Wl qQ<0?gU||k<-1-Wl qQ:k<Wl qQ);bx=hg?Wl bK:0.;dO=Wl cK XM;aw=Wl bf XM;bz=beta*ZA g zQ+bx*qZ(g Xy-dO,0.,aw),bx*aw)+.01;}qj qb bU XI c zz d,YE zz z zz t=0 Zg qK Wi={},s z1(zV gU&&s<2 zZ Zg h=f ze Zc h!=a&&h!=b&&h!=c&&h!=d)qK[s ZI g Yy}zo Zh x,y),k Zp z,t),l Zu j,k),m Zp ZA x,y),ZA z,t Zy qa jg=qZ(-Zh j,k)XR 250000),hg=qZ(-Zh l,m)XR 250000)zv p Zu{hg,Zh qK zQ,jg),qK Xy});J beta*(ZA 0,qK zQ-jg)+bx*qZ(p-dO,0.,aw)XC ac Zo beta,em,dJ Zo ap,qN;cB qU,bm zv qt,aF;Wt dQ(qb h zz a zz b zz c zz d zz nx YH h>ap){qN=ap;bm=qU;aF=qt;ap=h;qU.a=a;qU.b=b;qU.c=c;qU.d=d;qt=nx;}qA{qN=h;bm.a=a;bm.b=b;bm.c=c;bm.d=d;aF=nx Zi Xq qi reverse>Wt bc XI d ZP aC zv We;zt W X7 b Y5,y=W X6 d Y5,z=W[p Wh Yl a Y5 zv qL Zp x,Zh y,z)),aA=-1 Zc qL<-xi S/2 Zg i7 zl aA=xi hO(x,y,z,i7,qL);qL Zp x,Zh y,z)YJ aA<0||qL Z5 J;}ll Zj Wh-pp xg YJ XY c+dc>B)J Zo h=x+y+z-aO[p Ys]-aO[p xg]-aO[p Wh]-YI+=bU YD b,b,d,x,y,z)YM h>qN)dQ(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b Zd Xq qi reverse>Wt eK(Yv ZP aC zv We;zt W[p zP][p zp],y=W[p zp Yl i Y5 zv z=W[p xf][p Wp,t=W[p ze Yl j Y5 Ye qL Zp Zh x,y),Zh z,t)),aA=-1 Zc qL Z5{aA=xi hO(x,y,z,t,qL);
qL Zp Zh x,y),Zh z,t)YJ aA<0||qL Z5 J;}ll dc=ZF po zp-po ze)*(pp ze-pp zP)-ZF po ze-po zP)*(pp zp-pp ze)+ZF po zp-po xf)*(pp xf-pp ze)-ZF po xf-po ze)*(pp zp-pp xf YJ XY c+dc>B)J Zo h=x+y+z+t-aO[p zP]-aO[p Wp-aO[p xf]-aO[p zp]-YI+=bU(i-1,i,j-1,j,x,y,z,t)YM h>qN)dQ(h,i-1,i,j-1,j,qL==x?i-1:qL==y?i:qL==z?j-1:j Zd Xq qa bJ>Yw gc(Arm&f,ZS*ax zz ih){qe zt X4 ac:n-ac,qS=n-x zv We zv h2 zX eD zX cz zX in zr zv gm=n,gK=n,er=n YR zD 1;t<=qS zk t){zd x+t,j=X4 i:XZ i zv a=X4 i:n-i,b=ac Ye i2=X4 W X6 a Y5:W X7 b Y5 zv bq=X4 W X7 b Y5:W X6 a Y5;f.ok zJ=i2-(aO[p Ys]/2)>=ih;in zJ=bq-(aO[p Ys]/2)>=ih zv qP=X4 sl zp:sr zp,qW=X4 sr zp:sl zp;h2 zJ=gm Zp gm,qW);f.floor zJ=gK Zp gK,qP)zv z=qP Zk zG:(X4 V[p zp].aY:V[p zp].suc)Zg s=(X4 ix zA:XZ ix zA)-x Zc s>0)z Zp z,s ZE;Xd bJ<0)er Zp er,-s Zd eD zJ=z YM bJ<0)f.er zJ Zp er,gK XC bX xj ie=qS ZL qt=qS ZL qk XS ca zr Zk zD qS;t>=1 WC t){f.qt zJ=qt Zc f.ok zJ)qt=t;ca zJ=ie Zc in zJ)ie=t;}f.qt zQ=qt Zk zD qS Yg t>=1 WC t YH eD[t Zn<t)cz[bX ZI t+1 Zt bX&&eD[cz[bX Zw]>=t)--bX Ye qs Zp t+Zh h2 zJ,ax zJ),bX?cz[bX Zw-1:qS);qk+=qs-t Zc f.ok zJ YH bJ>0)Za ZJ t Yq u XQ u)Xx t Yq u XQ u)bc<qq>(ac-u,ac-t,ac YW{Zb bJ>0)Za ZJ ca zJ;u<=qs;u=ca zS)Xx ca zJ;u<=qs;u=ca zS)bc<qq>(ac-u,ac-t,ac YV J qk;}
Wt eO(ZS*ax Zg ih=qa(-aa*(ez+fn()*(gz-ez)Zy++ex ZZ qF=aC zv qk=gc<1>(fz,ax,ih);qk+=gc<-1>(gA,ax,ih)zv aw=n-ac YR zD 1;t<=ac zk t){Xt gA.er zJ)Zt aw&&fz.floor[aw]<t)--aw YS aw ZC qa qs Zp ax zJ,aw);qk+=qs Zc gA.ok zJ){Za ZJ 1;u XQ u)bc<qc>(ac-t,ac,ac+u YW Za ZJ fz.qt zQ;u<=qs;u=fz.qt zS)bc<qc>(ac-t,ac,ac+u Zd aG=(aG*15+qk)/16;eA+=aC-qF;eB+=qk;}qv scan(){qN=ap=-1e100;ZS*ax=dX[aT(1000)<iM?10:aT(10)];qe zt ac zv We Zc aT(100)<fj){Za zd ZA 1,x);i<=Zh x ZL n)zZ Zg l=le(p ze),r=ri(p ze)Zk zo l;j<=r Z1 Zb j<i ZE{Zb ri(p zp)<i Zl eK<qq>(j,i YX j>i ZB{Zb le(p zp)>i Zl eK<qc>(i,j YV}}Zb dF==2||(dF&&aG>=fy&&aT(100)>=ey)){eO(ax);J;}ll cr=aC zv aw=n;YG b=x Yq b<n zk b){Xt sr xg YJ!aw)qo zv qs Zp b+Zh aw,ax[b-x]),n)YM le(p[b Zn)>x+1 Zl bc<qc>(x,b,b ZB YL d=b+2;d XQ d YH sl Wh<b-x ZC qi bad Yt Za zq:V[p Wh].aY Y9 Xw>x&&Xw<=b){bad Z4 qo YQ bad ZC bc<qc>(x,b,d YV aw=n;YG b=x Yg b>0 WC b){Xt sl[b Zn YJ!aw)qo zv beg Zu b-Zh aw,ax[x-b]),0 YJ ri(p xg)<x Zl bc<qq>(b-1,b,x)Zk zL=b-2;a>=beg WC a YH sr[a Zn<x-b ZC qi bad Yt Za zq:V[p[a Y5.suc Y9 Xw>b&&Xw<=x){bad Z4 qo YQ bad ZC bc<qq>YD b,x YV aw=n YR zL=x Yg a YC--a){Xt sr[a Zn)Zk zq:V[p[a Y5.suc Y9 Xw>x)Xt Xw-x ZE YS aw ZC qa qs Zp n,x+Zh aw,ax[x-a]))YL d=x Yq d XQ d YH sl Wh<x-a ZC bc<qc>YD x,d YV aG=(15*aG+qa(aC-cr))/16 Zi zv cl=36,ei=9,c9=6 ZZ eb xj ea xj dm XS bt=3,dz=100 ZZ h3,hZ,g1,rok;
Xq qa D>qi bw(ev&f,qe cB*aD=nullptr){qe zt Xi f.ac:n-f.ac zv We Yu aB=[](zg ZN Xi i:XZ i Z8 qh node Zv zg ZN p[aB(i)]Z8 qh ak Zv Yv ZN Xi W[p ze Yl j Y5:W[p[n-j]Yl n-i Y5 Z8 qh rm=[](zg ZN Xi sr ze:sl[XZ i]Z8 qh lm=[](zg ZN Xi sl ze:sr[XZ i]XE hl{zL,c,v,w Zo key Z8 hl dr[10]zv qk zl qh bX Zv zL zz c YH!rm(a ZB)J YM Xi le(p[c Zn)>a+1:ri(p[n-c])<n-a)J zv v=ak YD c),w=ak(c,a YJ aD Zg qL Zp v,w)YM qL>=-xi S/2||xi code(qL)!=xi bg||!xi bv zQ)J;qL==v?v+=xi bg*xi S:w+=xi bg*xi S Zc Zh v,w)Z5 J;dr[qk ZI{a,c,v,w,0.};J YQ Zh v,w)Z5 J Zo key=v+w-ak YD a)-ak(c,c)-f.beta*Zh 0,Zh v,w))*.83+f.em*jitter zy Zb qk==c9&&key<=dr[qk Zw.key)J zv dL=qk<c9?qk++:qk-1 Zt dL&&dr[dL Zw.key<key){dr[dL]=dr[dL Zw WC dL;}dr[dL]={a,c,v,w,key};}Zc aD ZP h3 Ye h[]={aD->a,aD->a+aD->d-aD->b,aD->d}X8 3 z3)Za zF j Yq k<3 Zz zL=Xi h zp:n-h zE,c=Xi h zE:n-h zp Zc(bt==3||x==a||x==c Wf c>=a+2&&c<n)bX YD c YV Xd x<n){YG c=x+2;c<n zk c)bX(x,c)Zk zL zl a<x-1 zk a)bX YD x XC ml zX mr zr Yj fp=qc YL u zl u<qk zk u ZP ea Yu[a,c,v,w,ignore]=dr zS zv eV=c-a,g8=a,hi=c YL d=c Yq d<=Zh n,c+cl)zk d YH lm(d)<eV ZC qi bad=qc Zc d>c ZB Za zG:(Xi V[node(d)].aY:V[node(d)].suc)){zD aB(ix zA YJ t>a&&t<=c){bad Z4 qo Zi Zb bad ZC hi=d YQ hi==c Zl ml[c]=mr[c]=n YR zd c Yg i>a WC i){ml ze Zp ml[i Zn,lm(i+1 Zy mr ze Zp mr[i Zn,rm(i ZB XC dq=n Ye ox=Xi po[c]-po Ys:po[n-a]-po[n-c]zv px=Xi pp[c]-pp Ys:pp[n-a]-pp[n-c];
YG b=a Yq b<=Zh c-1,a+cl)zk b){dq Zp dq,rm(b)YJ!dq ZC Za zG:(Xi V[node(b)].suc:V[node(b)].aY)){zD aB(ix zA YJ t<=c)g8 Zu g8,t YX g8>b Zl qa qs Zp{hi,b+dq,b+eV+mr xg})YL d Zu c ZL b+eV-ml xg);d XQ d YH b==a+1&&d==c+1 Zl++dm;g1+=aD!=nullptr zv oy=Xi po Wh-po xg:po[n-b]-po[n-d]zv py=Xi pp Wh-pp xg:pp[n-b]-pp[n-d]ZZ dc=D*(ZF px)*oy-ZF ox)*py YJ XY c+dc>B)qd zv m=ak(b,d),t=ak(d,b)Ye qL Zp Zh v,w),Zh m,t)YJ qL<-xi S/2 Zl qb z=v+w+m+t-ak YD a)-ak(b,b)-ak(c,c)-ak(d,d)-f.dJ*dc-f.beta*ZA-250000,Zh qL,0))+f.em*jitter zy Zb aD ZP rok;z-=xi g6 zQ XM YQ f.as&&z>f.ap-f.bz)z+=Xi f.bU YD b,c,d,v,w,m,t):f.bU(n-d,n-c,n-b,n-a,v,w,m,t YJ z>f.ap){f.bm=f.qU;f.aF=f.qt;f.qN=f.ap;f.ap=z;fp Z4 Zb D>0){Wy a=a;Wy b=b;Wy c=c;Wy d=d;}qA{Wy a=n-d;Wy b=n-c;Wy c=n-b;Wy d=n-a ZW where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qt=Xi where:n-where Zi}}Zb aD&&fp)++hZ;J fp;}qg bY{qb out zX in zX err zl ll fX xj ek zl qm iA{zu,y,w Zo qn Z8 iA eZ[128]zv qk xj hI=2100,qS XS e8 Ya ja=1 Zo he=.039,aP=.1,dp=.25,gi=.03;qv init(){for z2 qT(e8 ze,W ze,qG W ze Zd qv sample Zf k,qb qn Z9 zC zE,y=zC Xf;eZ[qk ZI{x,y,e8 xk,qn};}qv cF(qi en Yh bo=eZ[qk Zw.qn XA qk Wa Wn[x,y,w,qn]=eZ ze Zc i+1<qk||!en Yh gap=(bo-qn)*ak Zo cW=(-w+out zj+in zA YJ cW>aP XM Yh e=qZ(gap-cW,-aa,aa)zk fX;err+=abs(e);out Yf qZ((1.-he*gi)*out zj+he*e,-dp XM,dp XM);in zA=qZ((1.-he*gi)*in zA+he*e,-dp XM,dp XM YV bo Zu bo,qn Zd qk zl}
qv sync(YH dZ-qS<hI)J zk ek;qS=dZ;zu zX y zr zi z2 x xl qa(out ze),y xl qa(in ze);for z2 Za zq zl j zf j)W z7=e8 z7-x ze-y zp Ye We zi z2 aO[p Wp=W[p ze Yl i Y5 Zi qg df{Xc gt=4096,hr=gt*4,gv=8192;qO U=uint64_t;qm bG{U a[8]{};qv set(zg){a[i>>6]|=U(1)<<(i&63 Zd qv gH(zg){a[i>>6]&=~(U(1)<<(i&63)Zd qi cb(zg)qe{J(a[i>>6]>>(i&63))&1;}qi aR(qe bG&b)qe{U v z1(zT 8 z3)v|=YB&b.YB;J v!=0 Zi;qm aV{bG ao,aE;U aY[16],qM zv d,bq,gy Yj dg XE et{ll dc Zo val;float qD zv qK,hK,k,qt Z8 aV GA[gt],GB[gt];et cd[hr],aI[gt]zv cw zr[gt],aB[gv],bj,a6;bG bi zX qI zX hH zX b4 zr Ye fZ Ya cnt Yx U bQ zX op zX table[64][256]Zo w Ya hA zX cJ,gD,gL=-1.25,eR=-.22,gamma=-.11,hX=-.016 Yj dT Ye bu=7,fg zl qb a7 xj fK=89 Zo used=0.,iS=.862 Ye cq=640,ce=120,ax=12,e7=1;Yw rk(zu ZN dT&&x?XZ x:x;}ll g7 xj gM xj h6 xj f1 xj ee xj g9 zl qb cO,bp;ad aS Ye ha zX gh zX hW zX fY zr Yj db=qc Zo ci=.285,shift=0.,gC Yx qv aF(){shift=0.;for z5{zt aS ZK rk(t)],k=rk(ix zj);ha zJ=k;gh zE=t;hW zE=ha[t Zw;fY[ha[t Zw]=k;}fY[ha[n]]z1 z2{qb v Zu cJ,w Wq fY Wp);gC xl v;shift+=ci*(v-hA ze YV qj qb dn Zf k,qe bG&r Z9 fY zE Zo a=k==n||r ZY k ZB?hA zE:cJ Zo b=!x||r ZY x)?gC zE:cJ;J a+ci*(b-a Zd Yw ga(qe aV&z zz t zz k ZN z.gy+z.ao ZY ha zJ)-(gh zE<=t Zd qv cM(Zg We;aV&au=GA zQ;au={};Wg dg Z4 Wg bq zl aI zQ={0,0.,0.f XR 0 XR-1};a6=1 Zo q=zO ZA XY g,1);gD Zu XY g,1)*br;cJ=0.;U x=1399123439 zi z2{qI xl{};hH xl{};bi xl{};b4 xl{};cnt ze zl ZJ p[rk(i)];
op xl dT?(U(V zS.o)<<32)+V zS.p:(U(V zS.p)<<32)+V zS.o;x^=x<<13;x^=x>>7;x^=x<<17;bQ xl x Zk zq zl j zf j Zg v=p[rk(j)]zv r=dT?E[v]zS.e:E zS[v].e;w z7=(dT?W[v]zS:W zS[v])+lround(zO ak*r)-q*r YM w z7>=aa*gL||j==i ZB b4 ze Zr j Zd hA xl w Wq i==n?0:i Zn;cJ+=hA Yy}cJ=cJ/(n ZB+eR XM;aF()YF Zm u=p[rk(i)];qe eu&h=V zS;hH[dT?XZ h.l:h.r]Zr i);qI[ZA dT?XZ h.r:h.l,i-ce)]Zr i);ZR&c4=dT?h.suc:h.aY YM c4 xe)Wg aE Zr i)YL v:c4){zo rk(ix[v]YJ!Y4 i Zi Wg ao Zr i);Wg qM^=bQ Yy}aI zQ.val=shift-dn(0,Wg ao)Zk zD 2;t zf t)YG q zl q<8 zk q)qI zJ ZK q]|=qI[t Zw ZK q];U aL z1 z8{YO(j&31))Wg aY[j/32]=aL;aL+=op zp;}Za YK op ze:0 YV qj U qF(qe aV&g zz k){zd k>>5,b=i*4;qE r=qE(g.ao ZK k>>6]>>(i%2*32))&((1u<<(k&31))ZE;J g.aY ze+table xg[r Wo Zn[(r>>8)Wo+2][(r>>16)Wo+3][r>>24];}qg gu{qb ci=.41,aw=1.25;float bo zr Yx qv init(){xm{zt zC[rk(i)],r=dT?XZ ZM:xh ZZ ah z1(zD n;t>=i WC t YH t<r&&!bi[t Zn ZY i)){ah+=ll Zf(op ze))*qa(op[t Zn>>32)-ll Zf(op ze>>32))*qa(op[t Zn);ah Zu ah,0LL YW ah zl bo zJ xl float(ci*Zh aw XM,gD*ah)YV}qj qb fi(qe aV&g zz t zz first YH first>t)J 0. Zo q=0. XA first>>6;i<=(t>>6)Zx U az=g.ao zW Zc i==t>>6)az&=~U(0)>>(63-(t&63))Zt az){q+=bo zJ[64*i+qu(az)];az&=az-1 Zi J q Zi qj float ik(YH bj<=cq)J-1e30f;
qH(cd,cd+cq,cd+bj,[](qe et&a,qe et&XO qD>b.qD;});bj=cq;J cd[cq].qD;}qi optimize(xc Yh aW=ag;cM zy gu::init zy aV*as=GA,*qt=GB;for z5{Zb XD bj zl float dd=-1e30f YL g zl g<a6 zk g YH!(g&255 Wf XD aV&z=as[g]zk h6 zv f xj am z1(zV 8 Zx U az=z.ao zW YS f&&az)f=i Xl az);U d=az&hH zJ zW Zc d YH am||(d&(d ZE)){am=Yg qo;}am=i Xl d YV Zb am<0 Zl Zb t-f>ce YH am&&am!=f Zl am=f;}qb iK=gu::fi(z,t,f)Ye d=z.d+z.ao ZY t)Yu bU=WB k ZP g7 zv nd=d-(k<=t),bd=ga(z,t,k YJ Zh nd,bd)>ax)J;U a=qF(z,k)ZZ eJ=YU Zo val=-1e100 zv iZ=Yg YG h=z.bq;h YC h=aI Yd.qt ZP gM Zo r=aI Yd.val+w[aI Yd.k]zE Zc r>val)val=r,iZ=h;}val-=gD*eJ Zc z.ao ZY k ZE)val+=(1.-ci)*(cJ-hA Y1)Ye b=hW zE Zc z.ao ZY b))val+=ci*(cJ-gC xg YJ t==n)val+=w zE zQ-dn(k,z.ao)Zo jd=db?nd+ci*(bd-nd):qb(Zh nd,bd Zy float ba=val+iK-(k<=t?gu::bo zJ zE:0.f)+aa*jd*(gamma+hX*jd)YM e7&&((k==t&&z.dg)||(k==ha zJ&&!z.gy)))ba=1e30f Zc ba<dd)J;cd[bj ZI{aI[iZ].dc+eJ,val,ba,iZ,g,k,nd}Zc bj==hr)dd=ik zy}Zc am YH z.aE ZY am Wf qI zJ ZY am))bU(am YW{YN 8 Zx U az=z.aE zW&qI zJ zW YS az)qd Zc gL>-9.){U iF zl YG h=z.bq;h YC h=aI Yd.qt)iF|=b4[aI Yd.k]zW Zc i==f/64)iF|=U(1)<<(f&63);az&=iF;}qp(az){zF i Xl az);az&=az Yg bU(k YV}}YO bj Zq ik zy f1+=bj YM t==n ZC za(aB XR qG aB);a6 z1 Zf h zl h<bj zk h Wn u=cd Yd zv k=u.k;cw zJ Yd=(u.qK<<9)+k;qe aV&z=as[u.hK];bG r=z.ao;r.gH(k);
U qM=z.qM^bQ zE zv dL=qM&(gv ZE Zt aB[dL]Wn&aW=qt[aB[dL]Zw YM aW.qM==qM&&!memcmp(&aW.ao,&r,qG r)ZC dL=(dL ZB&(gv-1 Zd YO aB[dL]){aV&y=qt[a6];aB[dL]=++a6;y=z;y.qM=qM;y.ao=r;y.gy=ga(z,t,k);y.d=u.qt;y.bq=Yg y.dg=!y.d;y.aE.gH(k)Zk zV cnt zE zZ Zg v=fZ zE ze YS r.aR(bi[v]))y.aE Zr v Zd Za zd(k>>5)Yq i<=n/32 zZ)y.aY ze-=op zE;}aV&y=qt[aB[dL]Zw;u.qt=y.bq;y.bq=h;u.val-=dn(k,r);aI Yd=u;}XX as,qt Zd++ee;cO=-1e90 zv at=Yg YN bj zZ Y9 cd ze.val>cO&&XY c+cd ze.dc<=B)cO=cd ze.val,at=i Zc at<0 Zq ad cA=qr;cA ZK rk(n)]=zC[rk(cd[at].k)]YR zd n-1,h=cd[at].qK;i WC i XB cw ze Yd;cA ZK rk(i)]=zC[rk(z&511)];h=z>>9;}cA.qR zy Zb cA ZU>ag+1e-14 ZP g9;ah=cA;ag=cA.qn zy bp Wj(Q+100000*(n ZE Zd Wk qi cf Yt qv fA(qb af YH!cf&&af>=.25){aS=ah;cf=qq Zi qv final(xc Yh qz=zs YM qz+.004 ZD J;Xv a7=0. YS cf)aS=qr YF{zt zC Yy a7+=Zh i-le(x),120)+Zh ri(x)-i,120 Zd a7*=.5/n Zc a7>fK)J Zo aN=qz+(qs-qz)*(a7>53?.55:.92)Zo gJ=sqrt(480./n)*qZ(sqrt((aN-qz)/.49),.25,1.1)Ye qY=qZ Zf(cq*gJ),64,1800),du zl qb eh=0. Zk zV bu Zx qb a=zs,qP=aN-a YM qP<.004||du>=3 ZC dT=(i+fg)&1;Xv db=i>=3;cq=qY Zc i>=2){cq=qZ Zf(qY*(.72+fn()*.93)),64,2048);ce=43+aT(137);gL=-.95-.55*fn zy gamma=-.038-.14*fn zy eR=-.095-.215*fn zy hX=-.004-.018*fn zy}Zb eh>0 YH qP<eh*74 ZC cq Zp cq zz(Zh 3000.,qP*.82/eh))Zd qb cZ=ag YS optimize(aN))qo Zo dY=(zs-a)/cq;eh=eh?.4*eh+.6*dY:dY Zc ag>cZ+1e-14)du zl qA++du;}used+=zs-qz Zi qg hx{
qb qn zX hb Zo hC Zf t ZN qZ(.83*qn zJ,-.65 XM,.65 XM Zd qv iU Zf t,qb qt Yh y Zu 0.,qt)-ZA 0,-W[zC zJ][zC[t Y5)Zo a=qZ(y,-2. XM,2. XM);hb+=.0017*(a-hb);qn zJ+=.116*(a-hb-qn zJ YV qg ar Zm aJ=1,fM=5 Zo ds=.09,hJ=.35,f5=.14,g3=.69 ZZ fP,fV,fp,eg;qm fu{cB a8,other zv bs,qY,qk Zo aA,gy Yj ck;qv reverse(xi hk&di){di.im(qY)zv a=a8.a,b=a8.b,c=a8.c,d=a8.d;cB m{a,a+d-c,a+d-b,d XR{}};m.gI zy m.apply()Zk zg:{a,b,c,d})Yc Y5 WC bY::qk Zi ZW ef=7 Zo hL=.275,iP=.067,ip=.94 Zo iO=.47,i4=.59,el=.024,ir=.32 Zo fG=1.,iX=.50,io=1.012,d9=2.3,dY=.8 zv iJ=9,hG=43,fH=40,f4=3;qg eo{Xc K=4 zv aX zX aP zX aK,hd zX target Ya bI zr zv q,ct[K]zX qw[K]Yj cC(zg){Za YZ YO aX zp){aX zp=i;Wk}Za YZ aP zp=aK Zc cC(aX zp)){aX zp=i;Wk}zm}qi f8(qi){xm{aX xl hd xl bI ze z1(zo i Yq j zf j Z9 zC ze,y=zC zp Zc aH xk||xh<=zY l)target Wq bI ze ZI j Zi Za zd n;i WC i ZP aK;cC(i Zd q z1 zU Zb aX ze)hd[aX Wp=i;qA++q YM q>K||q<2 Zq q z1 zU YO aX ze){qw Wm zl Y7 i;j;j=hd zp)ct Wm[++qw Wm]=zC zp zk q;}Wk}qg hu{qO ft=qE char;qB qb eY=-1e90;Xc aw=80000000 Ye d[4],x WA ch zX r zX O WA P WA lo WA hi[4]zr Ye f9[4]WA qx WA cF WA beg zX L zX H zr Ye jb Ya bX Ya aK Ya fa zX qP[4]WA qW[4][4]Yx qm i8 Zm r xj m xj c zl unique_ptr<qb[]>eF;unique_ptr<qa[]>d8;unique_ptr<ft[]>trace;qv reserve XI t){
Zb r<a)eF.qJ(),eF.qJ(new qb[r=a]YJ m<b)d8.qJ(),d8.qJ(new qa[m=b])YM c<t)trace.qJ(),trace.qJ(new ft[c=t]YV dG Zo a Ya b Ya z Ya w Ya co Ye hh,av,h4,used;qj qb ep(zg zz k zz y ZN co*(ZF O Wq d Wp-O ze zE)*zY p-ZF P Wq d Wp-P ze zE)*zY o Zd qv h7 Zf dS Zg id[]={0,1,2,3};YN eo::q zZ)YP i z3 Y9 eo::qw[id Wp>eo::qw[id zp])XX id ze,id zp);YN 4 Zx d xl i<eo::q?eo::qw[id Wp:0 YL u=1;u<=d ze zk u WD x XU=eo::ct[id Wp zS;ch zA=i;r zA=u;O XU=O Wq u Zw+zY o;P XU=P Wq u Zw+zY p Zi YN 4 Zx Za ZJ 1;u<=d ze zk u WD x XU;lo XU Zu zY l,lo Wq u Zw ZB;YP 4 z3)f9 z7 zS=f9 z7[u Zw YL p:zY aY)f9 Wq ch[p]]zS Zu f9 Wq ch[p]]zS,r[p]Zd hi Wq d Wp=n YL u=d Yy u WC u)hi Wq u Zw Zp V[x XU].r,hi XU)-1 ZW m z1 zU{zG=zC Yy fa zA=i Zc ch zA)beg[++m]=i;}beg[m Zn=n+1 Zk zo 1;j<4 Z1 zF 0 YL u zl u<=d zp zk u YH u>dS)lo zp zS Zu lo zp zS,fa[x zp[u-dS]]YJ u+dS<d zp)hi zp zS Zp hi zp zS,fa[x zp[u+dS Y5 ZE Zt k<d zQ&&f9 zQ zp Xf<=u)++k;qx zp zS=f9 zp zQ zS;cF zp zS=k Zi Za ZH<4 zZ)Y7 1;j<4 z3 Y9 i!=j){zL xj b z1 Zf u zl u<=d ze zk u){qp(a<=d zp&&(hi zp Ys<lo XU||a<f9 z7 zS))++a Zt b<d zp&&lo zp[b Zn<=hi XU&&f9 zp Wq b Zn<=u)++b;qP z7 zS=a;qW z7 zS=b Zi qa l xj h z1(zd 0;i<=m Zx qp(h<d zQ&&lo zQ[h Zn-h-1<=i)++h Zt l<d zQ&&hi zQ[l]-l<i)++l;L ze Zu l,beg[ZA 0,i-dS)]-i);H ze Zp h,beg[Zh m,i+dS)Zn-1-i Zd qb g Zu 1,XY g);co=g*br Yu al=WB u zz v ZN E zS[v].g-zO g*E zS[v].e Z8
YG v=1;v zf v Yh qY=al(x[ch[v]][r[v]Zw,v)YL u zl u zf u)w zS[v]=al(u,v)-qY;}YG u zl u zf u)Za xa<=d zQ Zz a zS zE=w[x zQ zE]zS;b zS zE=w zS[x zQ zE];z zS zE=ep(0,k,u YV qO D2[[Wx qb;qO I2[[Wx Wu;qj D2 Wv qe qb*p){D2 v;qT(&v,p,16);J v;}qj I2 fT(qe ll*p){I2 v;qT(&v,p,16);J v;}Wt store(qv*p,ZR&v){qT(p,&v,16 Zd qj D2 mx(D2 x,D2 y ZN x>y?x:y;}qb bk Zf dS,ad&out,Yr av=h4=used=hh zl YO eo::f8(qc)||eo::q>4){hh=2;J eY;}h7(dS)zv K=d zQ ZL A=d Xy ZL B=d Wi ZL C=d[3]ZL sz=B*C*K;dG.reserve(4*sz,A*B*C,Zh aw,A*sz))Zo*eF=dG.eF.get()zv*d8=dG.d8.get zy ft*trace=dG.trace.get zy za(aK,-1,qG aK)Ye v[4]={},c8[]={0 XR C,1}YL&u=v Xy;u<A zk u)YG v2=qP Xy Wi zS;v2<=qW Xy Wi zS zk v2){v Wi=v2;YG v3 Zu qP Xy[3]zS,qP Wi[3][v2]),e Zp qW Xy[3]zS,qW Wi[3][v2]);v3<=e zk v3 YH!(h4++&1023)Yn ZD{hh=1;J eY;}v[3]=v3 zv h=u+v2+v3 zv l=L Yd,p=H Yd,id=v2*C+v3 YR ZH<4 Zx zo v Yy l Zu l,ZA qx z7,lo z7-h Zy p Zp p,Zh cF z7,hi z7-h)YX l>p)qd Zc av+p-l+1>aw){hh=3;J eY;}d8[u*B*C+id]=av-l;ft*hS=trace+av;av+=p-l+1 ZZ hf Yx za(hf+l XR(p-l ZB*qG(ll))Zo*gb=eF+id*K Ye qS[]={0,x Xy zS,x Wi[v2],x[3][v3]}Zk ZH<4 Zx qb*bT=gb+i*sz YS v ze){XF p ZL eY YJ!h)bT zQ zl qd;}zo v2-(i==2),k=v3-(i==3)YM aK zp zE!=u-(i==1)){XF p ZL eY);qd ZW ll Zu l,jb zp zE),rr Zp p,bX zp zE)YM ll>rr){XF p ZL eY);qd;}XF ll,eY);Yb bT+rr ZL bT+p ZL eY)zv y=qS ze Zo f zl
YG c=1;c<i zk c)f+=ep(c,v[c],y)Zo d1=i==1?0:w[qS Xy]zA,d2=i==2?0:w[qS Wi]zA,d3=i==3?0:w[qS[3]]zA Zo*gj=gb-c8 ze*K zv k0=ll Zk;k0<rr;k0+=2){zF k0;D2 e0=Wv gj+k)+Wv a zA+k),e1=Wv gj+sz+k)+d1,e2=Wv gj+2*sz+k)+d2,e3=Wv gj+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bT+k,e+Wv z zA+k)+f);store(hf+k,fT(hf+k)|(t<<(i*2))Zd Za zF k0;k<=rr Zz qb e0=gj zE+a zA zE,e1=gj[sz+k]+d1,e2=gj[2*sz+k]+d2,e3=gj[3*sz+k]+d3 Xz zD((p1>p0)Yi Zy bT zE Zu p0,p1)+z zA zE+f;hf zE|=t<<(i*2 YV gb[l]=h?eY:0.;hS zQ=hf[l]Zk zF l Yq k<=p Zz qb e0=gb Y1,e1=gb[sz+k Zw+b[qS Xy]zE,e2=gb[2*sz+k Zw+b[qS Wi]zE,e3=gb[3*sz+k Zw+b[qS[3]]zE Xz hS[k-l]=hf zE|((p1>p0)Yi Zy gb zE Zu p0,p1 Zd++used;aK[v2][v3]=u;jb[v2][v3]=l;bX[v2][v3]=p Zi qb ah=eY zv h=Yg YN 4 zZ Y9 eF[(i ZB*sz Zw>ah)ah=eF[(i ZB*sz Zw,h=i Zc h<0){hh=4;J eY;}YN 4 zZ)v xl d Yy out=qr Zk zD n;t WC t Zg where=d8[(v Xy*B+v Wi)*C+v[3]]+v zQ;
#line 473 "short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
qb g Zu 1,XY g),iW=Yk g-XY g-co*(Yk c-XY c)-g*zO(Yk e-XY e);J iW Zi qg hu Zm ce=8,dv,g9,all Zo ia,dV Yj h9(Zg cz[4],c z1 zU{zt ah zW,j z1(;j<c z3 XB cz zp Zc aH ZO zj||Y2 r<=ZM ZC}Zb j==c YH c==4 Zq cz[c ZI x Zi Wk qv fc(xc Yh qx=zs Zc qx+.01>=qs||!h9())J;qr=ah YM!eo::f8(qc))J zv av=1 Zk zV eo::q zZ)av*=eo::qw ze+1 Ye dS=av<(qs-qx)*25.e6?n:Zh n,ce)zv du z1(zV 20&&du<2 Yn+.005<qs Zx ad out Zo bp=bk(dS,out,qs-.003 YJ hh)qo zk dv;all+=dS==n YM bp>1.e-8&&Yk c<=B&&out ZU>ag Yp Yh aW=ag;qr=out;qV()zk g9;du zl dV Wj(Q+100000.*(n ZE YW{Zb dS==n ZC dS Zp n,dS*2)zk du Zi ia=zs-qx Zi qg bM{qO Bits=Z2 Zo qn(ll c zz g zz r ZN(g==0&&n>1?-60.:log((qb)ZA 1,g)))-c*br-zO r;}qi fo(ad&p){Bits used;xm{zt p XV||used Y6||(X3&~used).any()Zq used Zr x Zd J p.c<=B Zi qg bZ{Xc M=10,T=Xk M;qm iB{zL,b,o,p,qx,l,r XE bR{ll c zv g,r,cr XE hy Zm cr,v XE hm Zm m xj L[M],R[M],bi[M],da[M];iB q[M];aM bp[M][M]ZZ a5,d5[M][M]zv c6,c7,iL[M Zn ZZ O[T],P[T],b9[T],hz Ye bV[M],qy[M Zn Z8 qa g2,b7,fJ,ii,cE,fp,hD Zo aA,c3 Yj h8(hm&d,XW Xr aU zz qQ){ZS m=d.m=aU zB Zc m<2||m>M Xg a9 zX qD zX e6 z9,dR z9;Yb a9,a9+N,ZE;YN m Zx zD aU ze Zc t<1||t+qQ-1>n||(i&&aU zP+qQ>t)Zq zt a.a zJ,y=a ZK t+qQ Zw;a9 Yf a9 zA=i;d.q xl{x,y,Xo+(qQ>1?zY o:0),Xn+(qQ>1?zY p:0),t,ZA ZM,zY l-qQ ZB,Zh xh,zY r-qQ ZB};d.da xl i&&aU zP+qQ==t;}
for z8 Zm z=a.YB;qD ZO=j Yj fixed=a9 ZO<0;e6 zp=e6 xf+(fixed?Y2 o:0);dR zp=dR xf+(fixed?Y2 p:0 Zd d.a5=a.c;d.c6=a.g;d.c7=a.e;d.hz zl Za zu zl x<m zk x Wn&u=d.q zj zv l=u.l,r=u.r,jh zl YG z=1;z zf z Y9 a9 ZO<0 YH bP[u.a]ZO||bP[u.b]ZO)l Zu l,qD ZO ZB YM aH[u.a]ZO||aH[u.b]ZO)r Zp r,qD ZO-qQ YW Zb a9 ZO!=x&&(bP[u.a]ZO||bP[u.b]ZO))jh|=Xk a9 ZO;d.bi Yf jh;d.L Yf l;d.R Yf r;d.hz+=u.p YR xa<m Zz qe zD aU zE;d.d5 zE Yf ZF e6[t Zw)*u.p+ZF dR[n]-dR[t+qQ Zw)*u.o;Z7={0,0}YM!d.da zE)Z7=Z7+E YY t Zw][u.a]YM k+1==m||!d.da Xf)Z7=Z7+E[u.b]YY t+qQ]]YM l<=t&&t<=r)d.bV zE|=Xk x;}d.a5-=d.d5 zj zj;d.c6-=d.bp zj zj.g;d.c7-=d.bp zj zj.e YM d.da zj Wn e=E[d.q[x Zw.b][u.a];d.c6-=e.g;d.c7-=e.e;}Xa<x zk y)d.a5-=ZF d.q zA.o)*u.p;}d.O zQ=d.P zQ=d.b9 zQ zl ZS gr=(Xk m)Yg YG qy=1;qy<=gr zk qy Z9 Ze(qE)qy),k=qy^(Xk x)Yu&u=d.q zj;d.O[qy]=d.O zE+u.o;d.P[qy]=d.P zE+u.p;d.b9[qy]=d.b9 zE;YG v=k;v;v&=v ZE{ZR&y=d.q[Ze(qE)v)];d.b9[qy]+=Zh ZF u.o)*y.p,ZF y.o)*u.p YV J d.a5>=0&&d.c6>=0&&d.c7 YC}qi cu(qe bR&a,qe bR&XO c<=b.c&&a.g>=b.g&&a.r<=b.r;}qi bU(Yz bR>&v,bR a zz aw){Za ZR&b:v Y9 cu(b,a)ZP cE;zm}size_t n z1(ZR&b:v)YO cu YD b))v[n ZI b;v.resize(n)YM aw>0&&n>=size_t(aw)Wn key=[](qe bR&q)->qb{J.000015*q.g-zO q.r-q.c*br Z8 qh it=min_element(v zI v zR,[&](qh x,qh y ZN key(x)<key(y Zd);
Zb key(*it)>=key(a)ZP hD;zm}*it=v.back zy v.pop_back()zk hD;}Wk qi bk(ad&out,XW Xr aU,xc zz aw zz qQ=2){qe qb qx=zs Zc qs-qx<.003 Zq hm d{}YS h8(d,a,aU,qQ))J qc zk g2;ZS m=d.m,gr=(Xk m)Yg Yz Yz bR>>h((Xk m)*m);Yz hy>aZ{{0,-1}};aZ.reserve(4096)Zo qY=a ZU,ah=qY zv bH zl bR a3{}Yu push=WB qy,zu,bR q YH qy==gr Yh cy=bM::qn(q.c,q.g,q.r YJ cy<=ah Yp)J;ah=cy;bH=aZ.qw zy aZ ZX{q.cr,x});a3=q;}qA{qh&hE=h[qy*m+x]YS bU(hE,q,aw))J;aZ ZX{q.cr,x});q.cr=qa(aZ zB)Yg hE ZX q YV ZZ cX[M][M Zn={};YP m Z1 cX zp[m]=Xj 55 Zk zF m Yg k YC--k)cX zp zE=(d.bV zE&(Xk j))?Zh d.d5 zE zp,cX zp Xf):cX zp Xf;}qh eN=WB qy zz k zz y,zu zz rem,bR v Wn e=Z7 Zc k&&d.da zE)e=e+E[d.q zA.b][d.q zj.a];v.c+=d.d5 zE zj+d.O[qy]*d.q zj.p;v.g+=e.g;v.r+=e.e ZZ lower=d.b9[rem]+(d.O[qy]+d.q zj.o)*d.P[rem];YG d0=rem;d0;d0&=d0 ZE{lower+=cX[Ze(qE)d0)]Xf Zc v.c+lower>B)J YQ v.c+lower<=B ZP ii;push(gr^rem,x,v YV YR zu zl x<m zk x Y9(d.bV zQ&(Xk x)Wf!d.bi zj)eN(0 XR 0,x,gr^(Xk x),{d.a5,d.c6,d.c7,0})Yj fq Z4 YG qy=1;qy<gr zk qy YH ZG||aZ zB>195000){fq Yt qo ZW qP=d.bV[Zs(qE)qy)]&~qy,k=Zs(qE)qy YJ!qP Zl++fJ YR zd qP;i;i&=i ZE{zt Ze(qE)i YJ d.bi zj&~qy Zl ZS rem=gr^(qy|(Xk x Zy YG b=qy;b;b&=b ZE{zG=Ze(qE)b)YR qh v:h[qy*m+y])eN(qy,k,y,x,rem,v YV}b7+=fq;aA+=zs-qx YM!bH Zq out=a;
Za zd m Wa YH!bH Zq ZR z=aZ[bH];ZR q=d.q[z.v];out ZK aU Wp=q.a Zc qQ>1)out ZK aU ze Zn=q.b;bH=z.cr;}Yk qR(YJ bH||Yk c!=a3.c||Yk g!=a3.g||Yk e!=a3.r||!bM::fo(out)Zq++fp;c3 Zu c3,ah-qY);Wk}qg d7{Xc gw=11;qm hj Zm to;float aq XE gs Zm n zv a[9]Zo v XE dD{zN at Zo aq Z8 qa eG,ej,eM,gG,fO,fl,fw Zo aA,c3 Zo qn(qb G,ll ep,qe aM&e ZN e.g-G*(br*ep+zO e.e Zd Yz dD>dk(zH a zz b8,qb aN){qe qb G Zu 1,a.g),iN=b8==0?.88:b8==1?.23:1.41 Ye P z9,O z9 YR zF 1;k zf k Z9 a.a zE;P zE=P Y1+Xn;O zE=O Y1+Xo;}Yz pair<float zz>>qX;array<Yz hj>,N>dE Yu bw Zv Yv){qe zt a zW,y=a.YB ZZ o=O xf,p=P[n]-P zp YM i<j)o-=Xo;qA p-=Xn ZZ gx=ZF O zP)*Xn+ZF P[n]-P ze)*Xo;J o*Xn+p*Xo-gx Z8 xm{YO(i&7)Yn>=aN ZC qe zt a zW;ZR aW=E[a.a zP]zj+E zj YY i Y5;Yz hj>v YR zo ZM;j<=xh z3 Y9 abs(i-j)>1){ZS l=a.a xf,r=a ZK j Zn,y=a.YB;qe qi a0=l&&Wz[l],b0=r&&X3[r]YM(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)Zl ZR e=E[l]zj+E zj[r]-aW Zo aq=qn(G,bw(i,j),e)+(1-iN)*G*br*bw(i,j)-14500.*(a0+b0);aq+=b8==1?45.*Zh 70,abs(i-j)):20.*Zh 25,abs(i-j Zy Zb aq>-45000.)v ZX{j,float(aq)}Zd qh bn=[](qh a,qh XO aq>b.aq Z8 Zb v zB>gw){qH(v zI v Wc gw,v zR,bn);v.resize(gw Zd YO v xe){Xb v zI v zR,bn);qX Ym-v zQ.aq,i);dE xl qU(v YV qa eQ Zp 27 zz(qX zB)YJ qa(qX zB)>eQ)qH(qX zI qX Wc eQ,qX zR);qX.resize(eQ);Xb qX zI qX zR);Yz dD>out,aW Yu bU Zv qe gs&b,qb cy){
zN at(b.a,b.a+b.n);Xb at zI at zR);cy+=480.*b.n YR qh&u:aW Y9 u.at==at){u.aq Zu u.aq,cy);J;}aW ZX{qU(at),cy}Zd Yu hF=[](qh a,qh XO v>b.v Z8 Za qh[_,u]:qX Y9 zs<aN){Yz gs>bg{{1,{u},0.}},qt;float iY=-95000.f;YG d=1;d<=7&&!bg xe Yn<aN zk d){qt Wd zy Za ZR&b:bg)Za qh[j,aq]:dE[b ZK d Zw]YH j==u&&d>=3 ZP gG;bU(b,b.v+aq);qd YQ d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<iY Zl gs v=b;v ZK d]=j;v.n=d Yq v.v+=aq;qt ZX v)zk eM YQ qt zB>11){qH(qt zI qt Wc 11,qt zR,hF);qt.resize(11 Zd bg.XX qt YV qh qD=[](ZR&a,ZR&XO aq>b.aq Z8 Xb aW zI aW zR,qD);ZS bX zw<qa>(17,aW zB);fO+=aW.qw zy YN bX Zx Zb zs>=aN ZC Zb i<8)out ZX aW ze)YR zo i Yq j<bX Z1 zN v;set_union(aW ze.at zI aW ze.at zR,aW zp.at zI aW zp.at zR,back_inserter(v Zy Zb v zB<5||v zB>bZ::M||v==aW ze.at||v==aW zp.at Zl qi dup=qc Zk ZR&z:out Y9 z.at==v){dup Z4 qo;}YO dup)out ZX{qU(v),.56*(aW ze.aq+aW zp.aq)+2500.})YM out zB>=27 ZC}Zb out zB>=27 ZC}Xb out zI out zR,qD);J out;}qi fc(ad&out,zH a zz b8,Yr qe qb qx=zs Zc n<31||qs-qx<.025 Zq++eG Yu a6=dk YD b8,Zh qs-.010,qx+.047)YJ a6 xe)J qc zk ej;ad ah=a Yj good=qc zv k zl Za qh&[v,r]:a6 YH zs+.004>=qs||k>=10)qo zk k zk fl;ad p Zc bZ::bk(p,a,v,Zh qs,zs+.018),19,1 Wf p ZU>ah ZU Yp){ah=p;good=qq zk fw Zi aA+=zs-qx YM!good Zq out=ah;c3 Zu c3,ah ZU-a.qn(Zy Wk}qg b2{Xc iq=6;qm cn{zd 0,j xj k xj eH xj eI zl ll al zl aM g{}Zo qD=-1e90 XE iw{cn a[iq]zv n zl};
qa hV,b7,f6,ig,dy,e4,c3,ge;Wu fl,cw,rej Zo bp,aA;qv qC(iw&b,cn x Zg k Zp b.n,iq ZE Zc b.n==iq&&x.qD<=b.a zE.qD)J Zt k&&x.qD>b ZK k Zw.qD)b.a zE=b ZK k Zw,--k;b.a zE=x;b.n Zp iq,b.n+1 Zd aM qP(XW Yv ZN E[a.a zP][a.YB]-E[a.a zP][a zW];}aM qW(XW Yv zz w ZN E YY j XH]YY i+w]]-E YY i XH]YY i+w]];}cn fC(XW qe ll*O,qe ll*P,Yv zz w){ll q=O[i XH-O zP,r=O[j XH-O xf,p=P[i XH-P zP,s=P[j XH-P xf ZZ ep=(r-q)*(P xf-P[i XH)+(p-s)*(O xf-O[i XH)+r*p-q*s;aM e=qP YD i,j)+qW YD i,j,w)+qP YD j,i)+qW YD j,i,w);J{i,j,w zz(r-q)zz(s-p),ep,e};}qi fE(cn a,cn b){Za zg:{a.i,a.j})Za zq:{b.i,b.j}Y9 i<j+b.k&&j<i+a.k)zK zm}pair<ll,aM>hQ(XW cn x,cn y){ll c=x.al+y.al;aM e=x.g+y.g zv L Wi={x.i,x.j},R Wi={y.i,y.j}Yu cV=WB a0 zz a1 zz b0 zz b1 ZN E YY a1]]YY b1]]-E YY a1]]YY b0]]-E YY a0]]YY b1]]+E YY a0]]YY b0]]Z8 YG p zl p<2 zk p)YG q zl q<2 zk q){qe zd L[p],j=R Wm,sign=(p==q?1:ZE YM i<j){c+=ZF sign*x.eH)*y.eI YM i+x.k==j)e=e+cV(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]YW{c+=ZF sign*y.eH)*x.eI YM j+y.k==i)e=e+cV(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]YV J{c,e};}qb aq(ll t zz g zz r ZN(g?log(qb(g)):-60.)-t*br-zO r;}qi fc(ad&out,XW qb aN YH n<24||zs+.009>=aN Zq++hV;qe qb t=zs,gn=t+.70*(aN-t),eX Zu 1,a.g),he=zO eX,pay=eX*br Yu L=Xm>>(),R=Xm>>zy ll O zr{},P zr{};xm{O xl O zP+V[a zW].o;P xl P zP+V[a zW].p;}qh bC Zv aM e ZN e.g-he*e.e Z8
YG w:{7,1,13,3,21,5,34,9}YH w*2+1>n||zs>=gn Zl qa l zX r Yx Z2 dP zX c4 Yx Za ZH+w-1 zf i){l xl 1;r xl n-w Yq YP w Z1 zt a ZK i+j];ZV Zu ZV,ZM-j);r ze Zp r ze,xh-j);dP ze Zr x);c4 ze|=X3 Zi Za ZH+w*2 zf i YH(i&7)==0 Yn>=gn ZC qa z=w>=5?1:0 YR zo ZA i+w ZL ZV);j<=r ze Z1 Zb i<l zp||i>r zp||(c4 zp&dP ze).any()Zl++fl;cn q=fC YD O,P,i,j,w)Zo v=bC(q.g)-pay*q.al;q.qD=v-bC(qP YD i,j Zy qC((*L)ze XK(qP YD j,i Zy qC((*L)zp XK(qW YD i,j,w Zy qC((*R)[i XH XK(qW YD j,i,w Zy qC((*R)[j XH ZO,q YV}qb aW=a ZU,ah=aW Yp Yj fp Yt Za zF 1;k<n Zz Zb(k&7)==0 Yn+.0007>=aN ZC Za qh&a0:(*R)zE)Za qh&a1:(*L)Xf)YN a0.n zZ)YP a1.n Z1 cn x=a0 zW,y=a1.YB YM fE(x,y)Zl++cw Yu[ep,e]=hQ YD x,y);qe ll c=a.c+ep YM c>B Zl qe qi m0=a.c+x.al>B||aq(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<aW Yp;qe qi m1=a.c+y.al>B||aq(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<aW Yp YM!m0&&!m1 Zl qe qb v=aq(c,a.g+e.g,a.e+e.e YJ v<=ah Zl ad q=a Yu ic Zv cn z){YN z.k zZ)XX q ZK z.i+i],q ZK z.j+i]Zd;ic(x);ic(y);q.qR zy Zb q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c ZP rej;qd;}Z2 aP Yj ck Z4 xm{zt q zW Zc ZM>i||xh<i||(X3&~aP).any()){ck Yt qo;}aP Zr x Zd YO ck Zl ZS width Zu x.k,y.k);c3 Zu c3,width);ge Zu ge,2*(x.k+y.k Zy dy+=m0&&m1;e4+=a.c+x.al>B||a.c+y.al>B;ah=v;out=q;fp=qq Zi++b7 YM fp ZP f6;bp Zu bp,ah-aW Zd aA+=zs-t;J fp Zi

qg be{qO I=__int128_t Yj bn(XW zH r YH a.c>B||n==1 Zq Zb r.c>B)zK YO a.g||!r.g)J a.g>r.g;I d=Wb(a.c-r.c)+I(B)*(a.e-r.e),m=Wb B;ZJ a.g,v=r.g Zc u==v)J d<0 YM u>v)J m*2*(u-v)>=d*(u+v);J m*(u-v)*(u+v)>=d*(I(2)*u*v YV qg bl{

qm iy{ad w Zo ak=-1e80,aA[4]{}zv k xj eG[4]{},fe zl};zb iy a2 Yj fW(XW zH b ZN!memcmp(a.a ZL b.a ZL n*qG Zf)Zd qi cY(zH w Zg aP zr{}YF{zt w XV||aP zj||i<ZM||i>xh)J qc zi z6 YO aP zA Zq aP Yf i;}Wk qi hH(ll ch,qb f,Yr a2.k=f<.6?0:f<.91?1:f<.985?2:3;ZS dt[]={128,64,16,4};qe qb aw[]={.004,.007,.008,.010};J!(ch&(dt[a2.k]ZE Wf a2.aA[a2.k]<aw[a2.k]Yn+.0034<qs;}qm Mom{zF 0,s xj q zl qv bU(zu zz d){k+=d;s+=d*x;q+=d*x*x;}qi hg Zf*p YH k!=2 Xg v=2*q-s*s,z=qa(sqrt(qb(v))YJ z*z!=v||((s-z)&1)Zq p zQ=(s-z)/2;p Xy=s-p zQ;Wk};qm hq Zm dB[N*4],xs zX eV zl qe ll*al;qe aM*cV Yj bad Yt hq(){Yb dB,dB+N*4,-1 XC hF(Yv,zu YH i==j)J 0 Zc i<0)J-1 Zc j<0)J 1;zL=x+cV ze.g,b=x+cV zp.g Zc(a>0)!=(b>0)||((a<0)!=(b<0)))J a>b?1:-1 YS a)J 0;qO I=__int128_t;I d=Wb(al ze-al zp)+I(::B)*(cV ze.e-cV zp.e),m=Wb::B zv sign=1 Zc a<0){a=-a;b=-b;sign=Yg}Zb a==b)J((d<0)-(d>0))*sign Zc a<b){swap YD b);d=-d;sign=-sign YQ d<=0)J sign zv g=a-b YM m*2*g>=d*(a+b))J sign Zc m*g*(a+b)<=d*(I(2)*a*b))J-sign;bad Z4 J 0;}qv bU Zf q zz l zz r zz a YH dB Wm<0){dB Wm=a;J ZW h=(l+r)/2,p=dB Wm Yj qP=hF YD p,xs[l])>0,er=hF YD p,xs Yd)>0 Zc er)swap YD dB Wm YJ l==r)J Zc qP!=er)bU(q+q,l,h,a);qA bU(q+q ZL h ZL r,a XC get Zf q zz l zz r zz h){zL=dB Wm Zc l==r)J a zv m=(l+r)/2,b=h<=m?get(q+q,l,m,h):get(q+q ZL m ZL r,h);J hF(b,a,xs Yd)>0?b:a Zi;
qm fv Zm l,h,L,H Yj at(Yv)qe{J l<=i&&i<=h&&L<=j&&j<=H&&i<=j ZW qw()qe Zm z z1(zd l;i<=Zh h,H)zZ)z+=ZA 0,H-ZA i,L)ZB;J z Zi;qv gP(ad&w,ZS*s zz a zz b,Yv){zD 0 Zk xa<=n-2 Zz Zb k==i)w ZK++t]=a Zc k==j)w ZK++t]=b Zc k+1<n ZE w ZK++t]=s Xf;}w.qR zy}Xq class F>qv i6(zH A,zH B,qb aN,qb inv,F dQ Zg ix zX jx zr YF{ix[A zW]=i;jx[B zW]=i;}Mom X,Y zv gV zl Za zD 1;t<n zk t Zg u=A.a zJ,v=B.a zJ Zc u==v)qd YS(++gV&3)Yn>=aN)qo Zc jx zS<t)Y.bU(u,ZE;qA X.bU(u,1 YJ ix[v]<t)X.bU(v,ZE;qA Y.bU(v,1);zu Wi,y Wi YS X.hg(x)||!Y.hg(y)Zl YG qy zl qy<4 zk qy YH zs>=aN)J zv h0=qy&1?ix[x zQ]:jx[x zQ],h1=qy&2?ix[x Xy]:jx[x Xy],i0 Zp h0,h1)-1,j0 Zu h0,h1)-2,K=n-2,s zr{},qD zr{},os zr{},ps zr{},g0=Q,e0 xj k zl ll c0=cS;fv au{0,K XR K};YG h=1;h zf h Y9 h!=h0&&h!=h1 XB h<=t?A ZK h]:B ZK h];s[++k]=z;qD ZO=k Yu ed=E[s Y1]ZO;g0+=ed.g;e0+=ed.e;c0+=ZF os Y1)*Y2 p;os zE=os Y1+Y2 o;ps zE=ps Y1+Y2 p zv a=Y2 l-k,b=Y2 r-k Zc a>2||b<0){Wg h=Yg qo YQ a>=1)Wg h Zp Wg h,k ZE Zc a>=2)Wg H Zp Wg H,k ZE Zc b<=0)Wg l Zu Wg l,k YJ b<=1)Wg L Zu Wg L,k YX Wg l>Wg h||Wg L>Wg H)qd Zc qD[x zQ]<qD[x Xy]?bP[x zQ][x Xy]:bP[x Xy][x zQ]Zl fv Z Wi Yj aW Yt YG aJ zl aJ<2 zk aJ){zL=y[aJ],b=y[aJ^1];fv r=au Zc bP Ys xg)r.h=Yg YP 2 z3 XB j?b:a zv&lo=j?r.L:r.l zv&hi=j?r.H:r.h;lo Zu lo,Y2 l-j ZE;hi Zp hi,Y2 r-j ZE YL p:Y2 aY Y9 qD[p])lo Zu lo,qD[p])YL p:Y2 suc Y9 qD[p])hi Zp hi,qD[p]-1 Zd Z[aJ]=r;aW|=r.at(i0,j0 YX aW Zl
YG aJ zl aJ<2 zk aJ){fv r=Z[aJ]zv aL=r zB YS aL)qd zv a=y[aJ],b=y[aJ^1]ZZ pc Wi Yx aM ed Wi zr Zo ak Yx YP 2 z3 XB j?b:a YL w zl w<=K zk w){pc zp[w]=ZF os[w])*Y2 p+ZF ps[K]-ps[w])*Y2 o;ed zp[w]=E[s[w]]ZO+E ZO[s[w Y5-E[s[w]][s[w Y5 YS j)ak[w]=ed zQ[w].g*inv-pc zQ[w]*br-ed zQ[w].e*.000002 Zi qh ff Zv Yv){ll c=c0+pc zQ ze+pc Xy zp+ZF V Ys.o)*V xg.p;aM v=i==j?E[s Wp Ys+E Ys xg+E xg[s[i Y5-E[s Wp[s[i Y5:ed zQ ze+ed Xy zp zv g=g0+v.g,e=e0+v.e;dQ(s,t,qy,aJ,x zQ,x Xy,y zQ,y Xy,i0,j0,i,j,aL,c,g,e Zd YM aL<=640){Za zd r.l;i<=Zh r.h,r.H)zZ)Y7 ZA r.L,i);j<=r.H z3)ff(i,j YW{qi aE=qc ZZ gQ xj gR z1(zd r.l;i<=r.h zZ)gQ Zu gQ,pc zQ ze)Zk ZQ gR Zu gR,pc Xy zp)YM c0+ZF V Ys.o)*V xg.p+gQ+gR<=::B){hq h;h.al=pc zQ;h.cV=ed zQ Zk ZQ h.xs[h.eV ZI g0+ed Xy zp.g;Xb h.xs,h.xs+h.eV);h.eV=unique(h.xs,h.xs+h.eV)-h.xs zv a3 zX nx=r.l YR zo r.L;j<=r.H&&!h.bad Z1 Za;nx<=r.h&&nx<j&&!h.bad zk nx)h.bU(1 XR h.eV-1,nx)zv p=lower_bound(h.xs,h.xs+h.eV,g0+ed Xy zp.g)-h.xs;a3 zp=h.get(1 XR h.eV-1,p Zd YO h.bad){aE Z4 Za ZQ{Zb a3 zp>=0)ff(a3 zp,j YJ r.at(j,j))ff(j,j YV}Zb aE)qd zv nx=r.l,rk[3]={-1,-1,-1}Zk ZQ{Za;nx<=r.h&&nx<j zk nx){YG q zl q<3 zk q Y9 rk Wm<0||ak[nx]>ak[rk Wm]){Za zL=2;a>q WC a)rk Ys=rk[a Zw;rk Wm=nx;qo Zi Za zg:rk Y9 i>=0)ff(i,j YJ r.at(j,j))ff(j,j YV}}}}
qi fD(zH r,zH t,zH er,Yr zF a2.k,id=++a2.eG zE;qe ad*d=id&1?&t:&er Zc fW(r,*d))d=id&1?&er:&t Zc fW(r,*d)||r.c>B||!r.g Zq qb st=zs,aN Zp qs-.0017,st+.00255 YJ!cY(r)||!cY(*d)Zq qe ad*par Wi={&r,d}Yj h5=qc Zo floor Zu r ZU,a2.ak YJ d->c<=B)floor Zu floor,d->qn(Zy YG fm zl fm<2 Yn<aN zk fm XB(fm+id)&1;zH A=*par ZO,&D=*par[z^1];i6(A,D,aN,1./r.g,[&](ZS*s zz ir zz qy zz aJ zz x0 zz x1 zz y0 zz y1 zz i0 zz j0,Yv zz aL,ll c zz g zz e YH c>B||g<=0||log(qb(g))-c*br-e*.000002<=floor+1e-13)J zv a=aJ?y1:y0,b=aJ?y0:y1;ad w;gP(w,s,a,b,i,j YJ w.c!=c||w.g!=g||w.e!=e||!cY(w)||!be::bn(w,r)||!be::bn(w,*d)||(a2.fe&&!be::bn(w,a2.w)))J;a2.w=w;floor=a2.ak=w ZU zk a2.fe;h5 Z4}Zd a2.aA zE+=zs-st;J h5;}zH dk(zH p ZN a2.fe&&be::bn(a2.w,p)?a2.w:p Zi qv fB(Yr Zb zs ZD J;Xv hM zy bY::init zy YN 4096 Zx cx xl-log(-log((i+.5)/4096. Zy cx[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)Zd qb qx=zs,dh=hL XM zi z2 Yc Y5 Ye b3 xj bW zl ll eS xj fm xj ib xj fW xj aK zl qb bg=qx Zt qq YH(dj&15)==0 XJ YQ bg ZD J Zo ZT);zb qi gq Yt YO gq&&af>.38&&n>=39&&qs-bg>.27){gq Z4 ad q YM d7::fc(q,ah XR Zh qs-.084,bg+.164)Wf q ZU>ag Yp){qr=q;qV zy qJ()Zk zq zl j zf j)aO[zC zp]=W[zC zp][zC[j Y5;}bg Y8 zb qi e5 Yt YO e5&&af>.60&&n>=31&&qs-bg>.29){e5 Z4 ad q Yj got=b2::fc(q,ah,Zh qs-.14,bg+.107 Zy
#ifndef SEAM_BLOCKS_KEEP
Zb got&&q ZU>ag Yp){qr=q;qV()zk b2::ig;qJ zy Za xa zf k)aO[zC zE]=W[zC zE][zC[k Y5;}
#endif
bg Y8 df::fA(af YJ df::bu&&af>=df::iS){ad current=qr Zo aW=ag;hu::fc(qs);df::final(qs);qr=ag>aW+1e-12?ah:current;qJ zy for z2 Yc Y5;df::bu zl bg Y8 ev r{};r.ac=aT(n ZB zv i5=(ef&2)?aT(f4):3;YP i5 z3 Zg d=aT(n ZB Yu w=[]Zf k ZN W[zC zE][zC[k Y5;}Zc w(d)<w(r.ac))r.ac=d;}++dj zv lo=n,hi XS b6=(ef&2)?iJ+aT(hG):4+aT(14);cB aZ[64];xi hk di;copy_n(xi hY,2,xi bv)Yu cG=WB e Z9 zC[e],y=zC[e Zn zv*p=&W xk;di.cZ(*p,-xi S*(1+xi bg)Zd Zo T=(ef&1)?dh:aa*(hL*(1.-af)+.006*af);ad gN,gT=qr Zo gS=qr ZU,gY=ag Zo dN=-1e100 zv aQ zl ar::fu ae{};Wl hp wait{},dV{}Yj bF=qc,dH=qc,jf=qc,d6=qc,contains=qc Yj cR=qc,bB=qc Zk xa<b6 Zz r.beta=(k+1==b6)?0.:ip+fn()*(io-ip);r.em=aa*iP*(1.-iX*af)*fn zy r.dJ=XY g*br;xi bg=k;r.cM(wait,k+2<b6,k);r.scan zy Zb k&&bt&&aZ Y1.b==aZ Y1.c&&xi bv zQ&&aT(100)<dz Wn p=&aZ Y1 YM bt>1){bw<1>(r,p);bw<-1>(r,p YW Zb Xe 1)bw<1>(r,p);qA bw<-1>(r,p YX aT(100)<ei&&((Xe 1)?bw<1>(r):bw<-1>(r)))++eb Zc k)hx::iU(r.ac,r.ap)YM ae.ck){qO qg ar zk fP Zo cD=ae.aA+ZA 0.,r.ap)Yj back=cD+ds XM<ae.gy+hx::hC(ae.bs YJ aJ==2)back=back&&k<=2 YM aJ==3)back=back&&af>.42 Zc back ZP fV;ae.reverse(di);wait=dV;bF=jf;dH=d6 WC k;cR Z4 r.qU=ae.other;r.qt=ae.bs;r.ap=ae.gy;r.qN=-1.e100 zk ae.qk;}ae.ck Yt}Zb r.ap<-1e10)qo Zo qF=qr ZU zv fQ=di.used;xi bg=k;dV=wait;jf=bF;d6=dH;bF|=dH;cB q=r.qU;aZ zE=q;q.gI zy
cG(q.a);cG(q.b);cG(q.d YJ q.b!=q.c)cG(q.c);lo Zp lo,q.a);hi Zu hi,q.d);q.apply()zk dZ Yu cP Zv zg Zg&w=W xd[zC[i Y5;di.dw(w);aO xd=w Z8 cP(q.a);cP(q.d);cP(q.a+q.d-q.c YJ q.b!=q.c)cP(q.a+q.d-q.b);qV zy r.ac=r.qt YM(Wl aJ&1 Wf k+1<b6)dH=wait.apply(q,r.ac)Zo val=XY qn zy bY::sample(r.ac,val)YM val>dN){gN=qr;dN=val;aQ=k Yq bB=cR;contains=bF Zc cR)++ar::fp YQ ar::aJ&&ae.qk<ar::fM&&r.ap-r.qN<ar::g3 XM&&k+1<b6 Yh aA=(val-qF)*ak Zc aA<r.qN-ar::f5 XM){ae.a8=q;ae.other=r.bm;ae.qY=fQ;ae.aA=aA;ae.bs=r.aF;ae.gy=r.qN-ar::hJ*r.em*3.;ae.ck=qq Zi Zb(dZ&63)==0 XJ Zc bg>=qs ZC}Zb ef&4 Yh c5=(val-gS)*ak-Zh 0,W[zC[r.ac]][zC[r.ac Y5)YM(Wl aJ&4 Wf k+1<b6)c5+=wait.gX(YJ c5<-(ir XM+d9*T Wf!ae.ck)qo Zi qi wv=aQ&&bl::hH(dj,af,qs);zb ad cm Zc wv)cm=qr;di.im(YJ bY::qk)bY::cF(bY::qk>=b6)zk bW YM aQ&&dN>gS+T/ak*gO[Xe 65535]){qr=gN Zc dN!=gS ZP b3;fm+=aQ;}qA++fW YM ag>gY ZP eS Zc contains)++Wl fU Zc bB)++ar::eg Zi qA{++ib;qr=gT YQ(ef&1 Wf bW>=fH Yh target=iO*pow(1.-af,fG)+el;dh=qZ(dh*exp(dY*(target-qb(b3)/bW)),.004 XM,i4 XM);b3=bW zl}Zb(ef&8 Wf qr ZU<ag-24.*T/ak){qr=ah;lo zl hi=n YQ hi>lo YH(hi-lo)*12>n)qJ zy qA bD(lo ZL hi)XA lo;i<=hi zZ)Yc Y5;}bY::sync(YJ wv)bl::fD(ah,cm,gN,qs YV qg iz{qO qg df zv ct zX dI zX dW zX first Ya ht[gt*8]ZZ cL zX dv,av,eC,il;bG by Yx qm hw{ll qn;U qM zv aS,k;}ai[gt*2]zv gF Zf t,qe bG&ao Zg d=t Yg
Za;;Zg b=first zJ Wh,cj z1(zV 8 zZ)cj+=__builtin_popcountll(ao zW&by xg zW)Ye qk=t-1-(b-dW xg)+cj Zc qk==dW xg)J b Zc qk<0||qk>=d)J 0;d=qk Zi qi bk(xc zz aw,qi ay,ll bf ZP dv;aV*as=GA,*qt=GB;aV&au=as zQ;au={}zv qD zX l zX o zX p zX freq z9 YF{ct xl i;o xl ay?xb p:xb o;p xl ay?xb o:xb p;}Xb ct ZL ct+n ZL[&](YE XB o zj*p zA-o zA*p zj;J z?z<0:x<y;})zi z2{cnt ze zl bi xl{};qI xl{};by xl{};}U aL xj cg=479811351 ZZ dO=cS;op zQ z1 zU{zt ct Yy qD Yf i;dI xl ay?XZ ZM:xh;l xl ay?XZ xh:ZM;++freq[dI Wp;qI[ZV]Zr i);by[dI Wp Zr i YJ!(i&31))Wg aY[i/32]=aL;op xl(U(p zj)<<32)+o zj;dO+=ll Zf(aL))*p zj;aL+=op Yy cg^=cg<<13;cg^=cg>>7;cg^=cg<<17;bQ xl cg;Wg ao Zr i);Wg qM^=bQ Yy}xm{zt ct Yy cL ze zl Y7 1;j<i Z1 zG=ct zp Zc dI ze<=l zp||(ay?bP xk:aH xk))cL ze+=o zj*p zA-o zA*p zj;}dO+=cL Yy ZR&qK=ay?XT:zh aY YM qK xe)Wg aE Zr i)Zk zG:qK){zo qD zA YS Y4 i Zi freq ze+=freq zP;dW xl i-freq Yy YP 8 Z1 qI ze.YB|=qI zP.YB;by ze.YB|=by zP.YB Zi Zb dO>bf Zq Za zD n;t WC t)YG d zl d zf d)first zJ Wh=dW zJ<=d?t:first[t Zn Wh YR YK op ze:0 XC qk=1,sz=8 Zt sz<8*aw)sz*=2;aI zQ.dc=dO zi z5{Zb ZG Xg es zl ll dd=bf;za(ht XR sz*qG Zf Zy qh gg Zv ZP il;qH(ai,ai+aw,ai+es,[](qe hw&a,qe hw&XO qn==b.qn?a.qM<b.qM:a.qn<b.qn;});dd=ai[aw].qn;es=aw;za(ht XR sz*qG Zf Zy
YP es z3 Zg u=ai zp.qM&(sz ZE Zt Ww)u=(u ZB&(sz ZE;Ww=j+1 Zi YL g zl g<qk zk g YH!(g&63 Wf XD qh&z=as[g]zv b=gF(t,z.ao)zk av Zk zV 8 Zx U qy=z.aE zW&qI zJ zW&by xg zW Zt qy){zF i Xl qy);qy&=qy-1 zk eC;U a=qF(z,k)ZZ bz=YU-cL zE ZZ v=aI[g].dc+bz Zc v>dd Zl U qM=z.qM^bQ zE zv u=qM&(sz ZE Zt Ww Wn&aW=ai[Ww Zw Zc aW.qM==qM){bG x=z.ao,y=as[aW.aS].ao;x.gH(k);y.gH(aW.k)YM!memcmp(&x,&y,qG x)ZC}u=(u ZB&(sz-1 Zd YO Ww){Ww=++es;ai[es Zw={v,qM,g,k};}Xd v<ai[Ww Zw.qn)ai[Ww Zw={v,qM,g,k}Zc es==aw*2)gg zy}}}YO es Zq Zb es>aw)gg zy qk=es X8 es Z1 qh u=ai zp zv k=u.k;cw zJ zp=(u.aS<<9)|k;aI zp.dc=u.qn Yu&y=qt zp;y=as[u.aS];y.qM=u.qM;y.ao.gH(k);y.aE.gH(k)YL d zl d<cnt zE zk d Zg v=fZ zE Wh YS y.ao.aR(bi[v]))y.aE Zr v Zd YG d=(k>>5)Yq d<=n/32 zk d)y.aY Wh-=op zE;}XX as,qt Zd ad q=qr XA n,h zl i WC i XB cw ze Yd;q ZK ay?XZ i:i]=ct[z&511];h=z>>9;}q.qR(YJ q.c!=aI zQ.dc||q.c>bf Zq qi aP z9 YF{zt q zW YS x||x>n||aP Y6)J qc zi z6 YO aP zA Zq aP zj Z4}qr=q;qV zy Wk qv find(Yr YG aw:{128,1024,4096})YG r zl r<2 zk r YH aj||zs ZD J;bk(qs,aw,r,aw==128?an.c:B YV}qg iC{qO qg df Yj hT(Xr p zz*qF zz*bO,xc,ad&res){Xc Q=11 Ye n0=p zB,q xj l[Q]={},a[Q]zX o[Q]z9,cp z9,aB z9,c1 zr[Q]={};U bK[Q],gW=1;{qO qg eo Zk ZH<=n0;i Z6{aX xl hd xl bI ze zl Y7 i Yq j<=n0;j Xh aH[XP zP]][XP xf]])target Wq bI ze ZI j;}
Za zd n0;i WC i)++aK,cC(i)Zk ZH<=n0;i Xh aX ze)hd[aX Wp=i YR ZH<=n0;i Z6 YO aX ze YH q==Q)J qc Zk zo i;j;j=hd zp WD XP xf];o Wm[l Wm Zn=o Wm[l Wm]+zY o;a Wm[l Wm ZI y;}q++Zi qa first z9,dO zX qX zr Zk xa<n0;k Z6{Zb k)cp zE=cp Y1+(p zE!=p Y1 ZB Zc k&&cp zE!=cp Y1)first[cp zE]=k;aB[cp zE]=k;zt XP zE];dO zj zl qX Yf n0-1 Zt dO zj<n0&&!b4[dO zj]ZY x))dO zj++Zt qX zj>=0&&!b4[qX zj]ZY x))qX zj--YQ q<2 Xg m=cp[n0 Zw,D xj iu[Q][Q]YR Z0{bK xl gW Zc gW>(~U(0))/(ZV ZB Zq gW*=ZV Yq YP i;j Z6 iu z7=D,D+=(ZV ZB*(l zp ZB;YG k:p)Xa<ZV;y Xh bP[an.a zE][a ze zA])c1[an.a zE]xl y Yq}qe ll fs=Xj 60 YM ZF D)*(m ZB>1300000||m>12||ZF n0 ZB*D>4500000 Xg qY[Q],qQ zl Za Z0 qY xl qQ,qQ+=ZV Yq Xu d((m ZB*D),f((m ZB*D),al(m*qQ*q),mu(al zB)ZZ g5 z9 Yu de=WB b,zg zz s,zq ZN((b*qQ+qY ze+s)*q+j Zd Yu c8=WB k,zg zz s,zq zz t WD a Wq s]Yu&x=V zA Yj fail=c1 zA zp>t||ZA{s+t,dO zA,first[cp zE]})>Zh{s+t+n0-ZV-l zp,qX zA,k});J 4000000000LL*fail+ZF o Wq s]+qF zE+(q ZE*o zp zJ)*x.p+ZF bO zE)*x.o;}YL b zl b<m;b++Zg v=aB xg zv gp=bO[v]-bO[v Zn,go=qF[v Zn-qF[v]Zk Z0{ll x z1 Zf z=1;z<=ZV;z Z6{qh&u=V[a Wq z Zw];x+=ZF gp)*u.o-ZF go)*u.p X8 q;j Xh i!=j)al[de(b,i,z,j)]=-x Zi}qa bu=m?20:0;YG it zl it<=bu;it Z6{Yb d zI d zR,fs);Yb f zI f zR,fs);Yb mu zI mu zR,fs)YR ZH<q;i Z6 YP i;j++Zg w=l zp ZL h=iu z7;d[h+D*m+ZV*w+l zp]=f Yd zl
YG b=m;b YC b--)YG Y3 D*b+s*w+t,k=aB xg ZZ&v=d[r]YM b<m)v=d[r+D]+al[YA)]+al[de(b,j,t,i)]Zc s<ZV)v Zp v,d[r+w]+c8(Y0)v Zp v,d[r Zn+c8(k,j,t,i,s)YX it<bu)YG b zl b<m;b Z6 Za Yo<=ZV;s Z6 YG t zl t<=l zp;t++Zg r=h+D*b+s*w+t,k=aB xg,u=YA),v=de(b,j,t,i YJ s<ZV)f[r+w]Zp f[r+w],f[r]+c8(Y0)f[r Zn Zp f[r Zn,f[r]+c8(k,j,t,i,s Zy ll z=f[r]+al zS+al[v];f[r+D]Zp f[r+D],z);z+=d[r+D]-d Yd;mu zS Zp mu zS,z);mu[v]Zp mu[v],z YX XD}YG b=m Yg b YC b--Zg dq=aB xg Yq Xu u(qQ),cs((q ZB*(dq ZB,fs),g4(cs)Zk Z0 Za Yo<=ZV;s Z6{YP q;j Xh j!=i)u[qY ze+s]-=al[YA)]ZW W=dq Yq cs zQ=g4[q*W]zl Za xa<q;k Z6 Xa<=dq;y Z6{zL=k*W+y,z=(q-k)*W+y Zc cs Ys!=fs)Za Yo<=Zh l zE,dq-y);s Z6 cs[a+W+s]Zp cs[a+W+s],cs Ys+u[qY zE+s]YJ g4 ZO!=fs)Za Yo<=Zh l[q-1-k],dq-y);s Z6 g4[z-W+s]Zp g4[z-W+s],g4 ZO+u[qY[q-1-k]+s]Zd g5 xg=g5[b Zn+cs[q*W+dq]Zc it==bu Zl Za Z0 Za Yo<=ZV;s Z6{ll h=fs;YG v zl v+s<=dq;v Xh cs[i*W+v]!=fs&&g4[(i ZB*W+dq-s-v]!=fs)h Zp h,cs[i*W+v]+g4[(i ZB*W+dq-s-v]YJ h==fs Zl ll hb=h+u[qY ze+s]-cs[q*W+dq];YP q;j Xh i!=j)hb+=mu[YA)]X8 q;j Xh i!=j){zF YA)ZZ z=(hb/q-mu zE)/(m ZB;al zE+=z Zc abs(al zE)>(Xj 45)Zq}}}}Xu().XX f);Xu().XX d);Xu iE((n0 ZB*D)Zk ZH<q;i Z6 YP i;j Z6{
qa w=l zp ZL h=iu z7 Zk zF n0 Yg k YC k--Zg b=cp zE,iR=aB xg==k&&b<m;YG Y3 D*k+s*w+t Yu get Zv YE ZN iE[D*(k ZB+h+x*w+y]+(iR?al[de(b,i,x,j)]+al[de(b,j,y,i)]:0LL Zd ZZ z=get(s,t)YM k==s+t+n0-ZV-l zp)z+=4000000000000LL YM s<ZV&&b4 zE ZY a Wq s]Wf c1[a Wq s]]zp<=t)z Zp z,get(s ZL t)+c8(Y0&&b4 zE ZY YB zJ Wf c1[YB zJ]ze<=s)z Zp z,get(s,t ZB+c8(k,j,t,i,s Zy iE[r]=z Zi Zb XD}qm bR{ll aA;U key zv qS,aS Z8 Yz bR>bT={{0 XR 0,-1}}Ye ht Zp n0+2,19);zN index(Xk ht);Yz pair<ll zz>>cH={{0,0}}zv es zl qp(!cH xe){pop_heap(cH zI cH zR)Yu[f,g]=cH.back zy cH.pop_back(YJ bT[g].qS<0 Zl bT[g].qS=~bT[g].qS YS(++es&255 Wf XD bR qr=bT[g];zu[Q],k xj eX zl Za Z0 x xl XY key/bK ze%(ZV ZB,k+=x ze,eX+=o Wq x Wp Zc k==n0){res=an Zt k)res ZK p[--k]]=~bT[g].qS,g=bT[g].aS;Wk Za Z0 Zb x ze<ZV WD a Wq x Wp YS b4 zE ZY y)Zl qi ok=qq X8 q;j Xh x zp<c1 zA zp)ok Yt YO ok Zl U key=XY key+bK ze zv h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Zt X0&&bT[X0].key!=key)h=(h ZB&((Xk ht)ZE ZZ ep=XY aA+ZF eX+qF zE)*zY p+ZF bO zE)*zY o YS X0 YH bT zB>=200000){zm}X0=bT.qw zy bT ZX{Xj 60,key XR 0}XC id=X0 Yu&u=bT[id]Zc u.qS<0||u.aA<=ep Zl u={ep,key,y,g}zv z0=k+1==n0?m:cp Xf,h0=D*(k ZB ZZ hN=ep*(q ZE+g5[z0]zk x Yy YG z=1;z<q;z Z6 YP z;j Z6 hN+=iE[h0+iu ZO zp+x ZO*(l zp ZB+x zp]WC x Yy
Zb cH zB>=450000 Zq cH Ym-hN,id);push_heap(cH zI cH zR YV zm}ll av,eC zv hR,fI Yj iT(Xr p,xc Zg m=p zB Zc m<=1)zK qa qD zX qF zX bO zX lo zX hi Yx bG all YF qD[an zW]=i YR zg:p)all Zr an zW);U qM xj random=37499816439ULL X8 m Z1 zt XP zp],l=ZM,r=xh;bi Yf{};for z6 Zb X5 y))bi zj Zr y);qA l Zu l,qD zA ZB YR zG:XT)YO X5 y))r Zp r,qD zA ZE;lo Yf l;hi Yf r YL t zl t<m zk t Y9 l<=p zJ&&p zJ<=r)b4 zJ Zr x)XL<<13 XL>>7 XL<<17;bQ Yf random;qM^=random ZW o xj w zl xm YO X5 an zW))w+=V[an zW].p XA 1,t zl i zf i Z9 an zW YM X5 x)){qF zJ=o;bO[t ZI w;}qA o+=Xo,w-=Xn;}ad q Zc hT(p,qF,bO,qs,q))goto fS;{bG jc z9 YL z:p WD an ZK z]YL h:p Z9 an ZK h]YM y==x||hi zj>hi zA||bP xk||bP zA zj Zl qi ok Z4 Za zL:zY suc Y9 X5 a Wf!Wz Ys&&lo Ys<=hi zj){ok Yt qo;}YO ok Zl zL=zY o-Xo,b=Xn-zY p ZZ d=ZF zY o)*Xn-ZF Xo)*zY p Zc a<0||b<0 YH d<=0||m>96 Zl Za zD 1;t<=n&&d>=0 zk t Y9 t!=x&&t!=y Zg gB=X5 t)?lo zJ:qD zJ,bX=X5 t)?hi zJ:qD zJ YM bX>ZA lo zj,lo zA Wf gB<hi zj)d+=Zh 0LL,ZF a)*V zJ.p+ZF b)*V zJ.o YV Zb d>0||(d==0&&x<y))jc zA Zr x YX XD}qm f7{bG ao;U h zv bq ZZ val Z8 Yz f7>a,b;Yz qE>trace;zb qa d4[Xk 17]zv qx Yx a.assign(1,f7{all,qM XR 0});trace Wd()YL t zl t<m zk t){qx zJ=trace zB Zc qx zJ>12000000 Zq za(d4 XR qG d4);b Wd zy YP Zf)a zB Z1 YO(++av&63 Wf XD qh&u=YB;bG aE;
YG z zl z<8 zk z){U f=u.ao ZK z]&b4 zJ ZK z]Zt f WD z Xl f);f&=f Yg YO u.ao.aR(bi zA))aE Zr y YV YG z zl z<8 zk z){U f=aE ZK z]Zt f WD z Xl f);f&=f-1 Zc aE.aR(jc zA))qd zk eC ZZ qn=u.val+ZF u.bq+qF zJ)*zY p+ZF bO zJ)*zY o;bG ao=u.ao;ao.gH(y);U h=u.h^bQ zA Ye id=h&131071 Zt d4[id]Wn&v=b[d4[id]Zw Zc h==v.h&&!memcmp(&v.ao,&ao,qG ao)ZC id=(id ZB&131071;}YO d4[id]YH b zB==65536 Zq b ZX{ao,h,u.bq+zY o,Xj 61});d4[id]=b.qw zy trace ZX 0 Zd zF d4[id]-1 Zc qn<b zE.val)b zE.val=qn,trace[qx zJ+k]=(j<<9)|y Zi}Zb b xe Zq a.XX b Zd q=an YR zd m-1,k zl i YC--i){qE h=trace[qx ze+k];q ZK p Wp=h&511;k=h>>9 Zi fS:q.qR()zv aP z9 YF{zt q XV||aP Y6 Zq for z6 YO aP zA Zq aP Yf 1 YQ q.c<an.c){qr=q;qV zy}Wk qv fc(Yr Yz Yz qa>>bh(1)YF bh zQ ZX i)Zt!bh xe Yn<qs Wn p=qU(bh.back(Zy bh.pop_back()zv m=p zB,a xj b xj ah zl YN m zZ Zg lo=n,hi z1(zo i;j<m Z1 qh&v=V[XP zp]];lo Zp lo,v.l);hi Zu hi,v.r)YM i&&lo<=p zP)qo Zc j+1<m&&hi>=p[j Zn)qd zv d Zp j+1-i,m-j-1+i YJ d>ah)ah=d,a=i,b=j+1 Zi Zb ah){bh Ym p Wc a,p Wc b);p.erase(p Wc a,p Wc b);bh ZX qU(p)YW{++hR X8 m z3)b4 zp={};fI+=iT(p,qs YV}}qg iD Zm cE zl qi bz(YE ZN xh<zY l||(Wz&bP zA).any zy}qv fc(){Xs{cE+=erase_if(XT,[&](zG ZN bz(x,y Zd);erase_if(zh aY,[&](zG ZN bz(y,x Zd YV}qg SP{qm bL Zm O,P;zN v Z8 qa iV,i1,fb Yj qF(qe bL&a,qe bL&b ZN ZF a.P)*b.O>ZF b.P)*a.O;}Yz Yz qa>>b5(Z2 ao,qi gE){
Yz Yz qa>>z Zt ao.any()){size_t x=ao._Find_first zy ao.qJ(x);z Ym 1,x)Yu&v=z.back zy Za size_t i zl i<v zB zZ Zg u=v ze Yu qy=bP zS|aH zS;qy=(gE?qy:~qy)&ao;ao^=qy YR size_t y=qy._Find_first zy y<N;y=qy._Find_next(y))v ZX y YV J z;}qi bk(Xr eU,Yz bL>&out,Yr Zb XD++fb Zc eU zB==1 Z9 eU zQ;out ZX{Xo,Xn,{x}});Wk Z2 qy Zk zu:eU)qy Zr x)Yu z=b5(qy,qq)Yj cc=z zB>1 YM!cc){z=b5(qy,qc YJ z zB==1 Zq Xb z zI z zR,[](Xr a,Xr b ZN aH[a.front()][b.front()];})zk i1;}qA++iV YR ZR&v:z){Yz bL>p YS bk(v,p,qs)Zq Za qh&j:p){out ZX qU(j))Zt!cc&&out zB>=2&&qF(Yk back(),out[out zB-2])){bL b=qU(Yk back(Zy Yk pop_back zy qh&a=Yk back zy a.O+=b.O;a.P+=b.P;a.v.insert(a.v zR,b.v zI b.v zR YV}Zb cc)stable_sort(out zI out zR,qF);Wk qi gP(ad&q,Yr Xs Zb ZM>1+Zf)X3.qk()||xh<n-Zf)Wz.qk()Zq zN z(n);iota(z zI z zR,1);Yz bL>eE YM!bk(z,eE,qs)Xg p xj at z9 Zk ZR&b:eE)Za zu:b.v){at Yf++p;q ZK p]=x YQ p!=n Zq Xs{Zb at zj<ZM||at zj>xh)J qc Zk zG:XT Y9 at zj>=at zA Zq}q.qR zy Wk qv dA(YH n<20)J;ad z Zc gP(z,zs+.014 Wf z.c<=B){qr=z;qV zy}}}

qa main(){read zy an.c=Xj 62;X2 0. YJ n>1){YN 65536 zZ)gO xl log((i+.5)/65536.);YN 8&&(!aj||i<2)zZ)X2 fn()*.25 YJ!aj)SP::dA(YJ!aj){dC::fF zy X2 0.,qq)YM!aj){qr=an;gk(bN*.8 Zd YO aj)ho::aD(bN*.81 YJ!aj)iC::fc(bN*.26)YM!aj)iz::find(bN*.68 Zd qr=an;qJ(YJ!aj)ew(zs,bN,qq)YM aj Yn+.002<bN){iD::fc zy Xv hP(Q+n*85000.)Zo fr=.09;eT zy qb bg=zs;ew(bg,bg+(bN-bg)*fr,qc);fB(bN YV zH res=aj?bl::dk(ah):an;

xm printf("%d%c",res zW," \n"[i==n]Zd
