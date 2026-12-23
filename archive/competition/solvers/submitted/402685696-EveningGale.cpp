#include <chrono>
#include <ctime>
static auto hgEpoch=std::chrono::steady_clock::now();static double hgTime(){static unsigned sample=0;static double w=0;double c=clock()*(1./CLOCKS_PER_SEC);if(((sample++)&15)==0)w=std::chrono::duration<double>(std::chrono::steady_clock::now()-hgEpoch).count();return c>w?c:w;}
#define Za [i]
#define Zb V[x].
#define Zc [x]
#define Zd [j]
#define Ze [N]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi zn zb
#define Zj ;zb
#define Zk [u]
#define Zl *(pp[b]-pp[a])-zX po[b]-po[a]
#define Zm [b]
#define Zn [0]
#define Zo +1,
#define Zp a.a
#define Zq +1.e-13
#define Zr ze za
#define Zs qb qe&
#define Zt =read zn
#define Zu ;j z2
#define Zv zA zb
#define Zw ;i z2
#define Zx .qg()
#define Zy =[&]
#define Zz long long
#define ZA bitset<N>
#define ZB ;za
#define ZC ;ll
#define ZD .clear zn
#define ZE zE<=n/8 zL za k zo k<256 zd k zs i=j*8+zj k
#define ZF i-1
#define ZG -1;
#define ZH zd i
#define ZI out.
#define ZJ j-1
#define ZK =qo;
#define ZL zD<
#define ZM .qg
#define ZN za s ze s<=
#define ZO qe&
#define ZP <-zY S/2
#define ZQ za k ze k
#define ZR z3 zc j
#define ZS [h]
#define ZT J x,J y
#define ZU 1<<
#define ZV +1;
#define ZW za y
#define ZX qc<
#define ZY ;zE<
#define ZZ zl qy
#define Z0 zX po
#define Z1 z4 zm
#define Z2 1LL<<
#define Z3 .emplace_back
#define Z4 qb zV&
#define Z5 >=0;
#define Z6 ;zH=
#define Z7 ;qe
#define Z8 zv a,
#define Z9 qy zb
#define Ya ek()&
#define Yb [z]
#define Yc D>0?
#define Yd ,aZ::
#define Ye &&zh
#define Yf make_unique<array<array<iW,2>,N
#define Yg b.a
#define Yh [a]
#define Yi ;qn
#define Yj zg J
#define Yk zd k
#define Yl zI=l;j<=r
#define Ym u.b=u.
#define Yn st.
#define Yo qq.
#define Yp qb J
#define Yq i+1
#define Yr cw[bA++]=
#define Ys au zP au,
#define Yt am.a
#define Yu [d]
#define Yv ={},
#define Yw ;qf
#define Yx (bi-qw)/(qp-qw);
#define Yy zs y=
#define Yz zl zb
#define YA J i,J
#define YB bi=zh zF bi>=qp
#define YC =i;
#define YD ;random^=random
#define YE *aa
#define YF zD zc i
#define YG bf<Y>(ad,ad+t,ad+u);qy za u
#define YH ab&out,
#define YI >=ax zC
#define YJ <=qp zd
#define YK zu zb
#define YL qK zn
#define YM p[a+1]
#define YN n+1-
#define YO k-1
#define YP bR>0?
#define YQ all.bQ
#define YR *p=zq
#define YS *64+qs
#define YT !au zC J qp zP
#define YU zF!
#define YV template<qf reverse>qj qt
#define YW beta*max(-250000,zf 0,qM)
#define YX ;qk
#define YY ,i,
#define YZ +=100.*(exp(ag)-exp(a9))/
#define Y0 ze J
#define Y1 zG i
#define Y2 qj J
#define Y3 bZ::
#define Y4 .an
#define Y5 zs j=
#define Y6 ze ll
#define Y7 zK y:
#define Y8 q.qz=v-aF
#define Y9 q.a
#define Xa f.qO.
#define Xb eL*jitter
#define Xc [v]
#define Xd J a,J
#define Xe V Zf.
#define Xf Ze,
#define Xg Za Zd
#define Xh Zc Zf
#define Xi V Za.
#define Xj [ZF]
#define Xk [zq Za]
#define Xl Zb r
#define Xm a Za
#define Xn [ZJ]
#define Xo Za=
#define Xp l Za
#define Xq Zb l
#define Xr Za zF
#define Xs ZQ<bP Za Yk Y5 target Za Zg zF aJ Zd==aK zr
#define Xt d.bt Zg Zc
#define Xu Ze zZ
#define Xv Zb aX
#define Xw k YY s,j,t Zv t<l Zd
#define Xx Zb p
#define Xy V Zd.
#define Xz Zb o
#define XA Ze;
#define XB Zc=
#define XC ZX ll>
#define XD (b YY s,j)
#define XE Za;
#define XF ix Zd
#define XG ZL q Zw
#define XH l Zd
#define XI [p Yh]
#define XJ ;table Zd Zg=table Zd[k&(YO)]+
#define XK pp Yu-pp Zm
#define XL ca Zc
#define XM Ze Yv
#define XN ZG i Z5--zx
#define XO b2+l,b2+p Zo fn
#define XP a Zd
#define XQ ZY q Zu zb i!=j
#define XR -=zY hq[aD]YE zF aw&&h>qJ-a2
#define XS q.qH Zi q.
#define XT index ZS
#define XU delta Zc
#define XV dc=Z0 Yu-po Zm
#define XW [p Zd]
#define XX [p Za]
#define XY Zb suc
#define XZ Za Zk
#define X0 .qx()+
#define X1 za x zo x<=n;
#define X2 [YO]
#define X3 zm Zp
#define X4 ht Zk
#define X5 Zd zF
#line 1 "KelpBarge-pass1.cpp"
#define TRAWL_MODE 2
#include <functional>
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
#pragma GCC optimize("O1,no-unroll-loops")
#define F return
#define J int
#define X double
#define Y false
#define qa continue
#define qb const
#define qc vector
#define qd namespace
#define qe auto
#define qf bool
#define qg value
#define qh push_back
#define qi count
#define qj inline
#define qk struct
#define ql break
#define qm next
#define qn while
#define qo true
#define qp end
#define qq cur
#define qr unsigned
#define qs __builtin_ctzll
#define qt void
#define qu mask
#define qv size
#define qw start
#define qx begin
#define qy else
#define qz rank
#define qA constexpr
#define qB include
#define qC before
#define qD static
#define qE prev
#define qF sizeof
#define qG nth_element
#define qH assess
#define qI release
#define qJ second
#define qK reset
#define qL last
#define qM weak
#define qN hash
#define qO move
#define qP span
#define qQ memcpy
#define qR retain
#define qS right
#define qT using
#define qU high
#define qV left
#define qW base
#define qX clamp
#define qY memset
#define za for(J
#define zb if(
#define zc <=n;++
#define zd ;++
#define ze =0;
#define zf min(
#define zg )F Y;
#define zh cpu()
#define zi =max(
#define zj __builtin_ctz(
#define zk i=1;i
#define zl );}
#define zm J x=
#define zn ();
#define zo =1;
#define zp .qv()
#define zq qq.a
#define zr )qa;
#define zs ){J
#define zt __builtin_popcount(
#define zu ;}}
#define zv qb ab&
#define zw .000002*
#define zx i){
#define zy F qo;
#define zz .qx(),
#define zA ));
#define zB X qp){
#define zC )ql;
#define zD za i ze i
#define zE za j ze j
#define zF ;zb
#define zG za zk zc
#define zH za i
#define zI za j
#define zJ zb!
#define zK ;za
#define zL zd j)
#define zM ){zb
#define zN zd zx
#define zO zh>=qp zg
#define zP =zf
#define zQ za x zo x zc x
#define zR =0,
#define zS .set(
#define zT .qp(),
#define zU t zo t zc t
#define zV qc<J>
#define zW .empty()
#define zX ll(
#define zY ac::
#define zZ ={};
#define z1 ){++
#define z2 ++)
#define z3 zI zo j
#define z4 zG zx
#define z5 )zF
#line 17 "KelpBarge-short.cpp"
qT qd std;qT ll=Zz;qA J N=508;X bU=4.52;qj X zh{F hgTime();} qd hM{char cw[ZU 16];zm 0,y ze Y2 qm(zM x>=y){x ze y=(J)fread(cw,1,qF cw,stdin z5!y)F 0;}F cw[x++];}ll read(qf f=Y zs c=qm zn qn(c<=32&&c)c=qm zn ll a ze qn(c>='0'&&c<='9'){a=a*10+c-'0';c=qm(Yz f zs k=1000;a*=k zF c=='.'){c=qm zn qn(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qm(zl}}F a zu uint64_t dP=14536031621304249141ULL;qj uint32_t ek(){dP^=dP<<7;dP^=dP>>9;F(uint32_t)dP;}Y2 aV(J n){F J((uint64_t(ek())*n)>>32 zl qj X fJ(){F(ek()+.5)*0x1p-32;}qk aQ{J g,e;};qj aQ operator+(aQ a,aQ b){F{a.g+b.g,a.e+b.e};}qj aQ operator-(aQ a,aQ b){F{a.g-b.g,a.e-b.e};}qk eT{J l,r,o,p;zV aX,suc;};J n,m ZC B,dR;X bv;eT V XA J Q;aQ E Ze XA J b5 Xf nt;ZA ca Xf aL XA J dl Ze YX ab{J a Xu ll c Y0 g zR e ze qt qH(){c=dR;g=Q;e Y6 o ze Z1 Xm;c+=o*Xx;o+=Xz;aQ s=E[a Xj]Zc;g+=s.g;e+=s.e zu X qg()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bv-zw e zu qq,ah,am;X ag=-1e60 Yw ak=Y;qt read(){qT hM::read;n Zt ll L Zt B Zt bv=1./B;z4 Q+=read(1);eT&h=V XE h.o Zt h.p Zt dR+=L*h.p+read()*h.o;}Y1)ZR)E Xg.g=read(1);Y1)ZR)E Xg.e=read(1);m Zt za zk<=m ZH zs u=read(),v Zt V Zk.suc.qh(v);V Xc.aX.qh(u zl J cnt XA z4 Xi l Zt Xi r Zt zJ(cnt Xo(J)Xi aX zp))b5[nt++]YC}ZL n zN zm b5 XE Xq zi Xq,1+(J)XL.qi(zA ZW:XY){Xe l zi Xe l,Xq+1);ca Zf|=XL;ca Zf XB qo YU--cnt Zf)b5[nt++]=y zu
zH=n XN zm b5 XE Xl zP Xl,n-(J)aL Zc.qi(zA ZW:Xv){Xe r zP Xe r,Xl-1);aL Zf|=aL Zc;aL Zf Zc ZK}++dl[Xl]zu qt qR(){zb Yo c<am.c)am=qq zF Yo c<=B){X v=qq ZM Zi v>ag){ak ZK ah=qq;ag=v zu}qd dS{qk hE{J u,ej ZC fh;}YX Cut{ZX hE>dU[N+2];J fm[N+2],bA[N+2],q[N+2];qD qA J S zR T=N;qt du(ZT,ll au){dU Zc.qh({y,J(dU Zf zp),au});dU Zf.qh({x,J(dU Zc zp)-1,0}zl qf bfs(){qY(fm,0,qF fm);fm Zn zo q Zn Y0 h zR t zo qn(h<t){zm q[h++];for(ZO a:dU Zc)zb a.fh>0&&!fm[a.u])fm[a.u]=fm Zc Zo q[t++]=a.u;}F fm[T];}ll push(J x,ll au){zb x==T)F au zK&k=bA Zc;k<(J)dU Zc zp Yk){hE&a=dU Zc Zg zF a.fh>0&&fm[a.u]==fm Zc+1){ll z=push(a.u,zf au,a.fh Zv z>0){a.fh-=z;dU[a.u][a.ej].fh+=z;F z zu}fm Zc ze F 0;}qt fB(){qn(bfs()){qY(bA,0,qF bA)Yi(push(S,Z2 60)>0){}}}};Cut gA;J c8 Xf c1;X pr XA qt fD(Z4 s){ll O zR P=0 zd c1 ZB x:s)O+=Xz,P+=Xx,c8 XB c1,gA.dU Zc.clear Zi s zp>1){gA.dU Zn ZD gA.dU Ze ZD za x:s){ll z=Xx*O-Xz*P Zj z>0)gA.du(0,x,z);Z9 z<0)gA.du(x,N,-z)Y7 Xv)zb c8 Zf==c1)gA.du(x,y,Z2 58 zl gA.fB zn zV a,b zK x:s)(gA.fm Zc?a:b).qh(x);zJ a zW&&!b zW){fD(a);fD(b);F zu X f=5.*P/(O+5.*P)zK x:s)pr XB f;}qt f1(){zV all(n);iota(all zz all zT 1);fD(all zl}qf jz(J l,J r,zB J k=r-l+1 zF k<2||k>20 Yj id XM pr[21]Yv ok[21]zZ J a[21];ZL k zN zm zq[l+i];Xm=x;id XB ZU i;}ZL k zN zm Xm Y7 Xv)pr Za|=id Zf ZY k zL zb l+j>=Xq&&l+j<=Xl)ok Zd|=ZU i;}
Yp L=ZU k;qA ll gz=Z2 61;qD ll f[ZU 20];qD J gd[ZU 20];qD qr char cA[ZU 20];fill(f Zo f+L,gz);f Zn ze gd Zn Zr s ze s<L-1 zd s)zb f[s]!=gz zM(s&8191)==0 Ye>qp Yj v=ok[zt s)]&~s Yi(v Y5 zj v);v&=v-1 zF pr Zd&~s zr J t=s|(ZU j);eT&h=V[XP]ZC g=f[s]+zX gd[s])*h.p zF g<f Zh){f Zh=g;gd Zh=gd[s]+h.o;cA Zh=j zu}zb f[L-1]==gz Yj z=L ZG zH=r;i>=l;--i Y5 cA Yb;z^=ZU j;zq Xo XP;}zy}qt gG(X qp zs hj zR l zo za zk<=n Ye<qp zN hj zi hj,V Xk.r)Zj hj==zx jz(l YY qp);l=Yq zu Yo qH zn qR(zl qd bl{qT Bits=ZA;qT U=uint64_t YX Lot{U free[8]{},aI Y0 qm Xf qE Xf qU zR a5 zR qz ze qt open(){qm Zn zo za zU){qm Zh=t ZV qE Zh=t ZG J q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qE[n+1]=n;}qt put(J x){J q=x>>6;U aA=free[q]&(~U(0)<<(x&63 zA zJ aA){U qu=aI&(~U(0)<<(q+1 zA zJ qu){qU=n ZV F;}q=qs(qu);aA=free[q];}J j=q YS(aA);free[q]^=aA&-aA YU free[q])aI^=U(1)<<q;qU zi qU,j z5 j<=a5){--qz zF j==a5)a5=qE Zd;}qm[qE Zd]=qm Zd;qE[qm Zd]=qE Zd;}J qw(J d zM d<=0)F 1 Yi(qz<d)++qz,a5=qm[a5]Yi(qz>d)--qz,a5=qE[a5];F a5+1 zu;Bits bI(Yp*eC,J k zM k<1||k>n)F{};J l=1,r=YN k;Bits im,aX,dK;ZL k zN zm eC Xr im Zc||aX Zc)F{};l zi l,Xq-i);r zP r,Xl-i z5 l>r)F{};im zS x);aX|=XL;dK|=aL Zc;}aX&=~im;dK&=~im zF(aX&dK).any())F{};J bu Ze{},link Ze{};Y1)zJ im Za zM aX Za)l zi l,Xi l+1 z5 dK Za)r zP r,Xi r-k);J d=aX Za?1:Xi r;link Xo bu Yu;bu Yu YC}zb l>r)F{};Lot p;p.open zn J m zR delta Ze{}zK b zo b zc b){
zI=bu Zm;j;j=link Zd){p.put(dK Zd?n+1:Xy l)zd m;}J h=b-k+1 YU m||p.qU<h zr
#line 78 "KelpBarge-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YU v&&t>=l)ans zS t zl F ans zu qd hJ{qA J K=20;qT U=qr;J qV Xf qS Xf cZ Ze Xf dd Ze[K],di Ze[K],aB Xf c4 Ze ZC as,e5,i7;J width Yw gn(zB z4 zJ(i&31)Ye>qp zg qe bI=bl::bI(&i,1 z5 bI.none()Yj a=1,b=n Yi(!bI Yh)++a Yi(!bI Zm)--b;qV Xo a;qS Xo b;}fill(dl,dl+n Zo 0);z4 Xi l=qV XE Xi r=qS Za zd dl[qS Za];}zy}ll er[K][2][1024];qj ll at(J s,J c,J j){F cZ[dd[s][c]][dd[s]Zd];}qf bo(zB width Y0 id XM qW XM used ze fill(aB,aB+n Zo 0);fill(c4,c4+n Zo 0)zK zU){zQ)zb Xq==t zs h=zj~U(used Zv h==K){width=K ZV F Y;}width zi width,h+1);id XB h;used|=ZU h;zI=t;j<=Xl zL dd Zd ZS=x;c4[Xl]|=ZU h;}aB Zh=used;used^=c4 Zh;}zb zh>qp||!width zg ll lower=dR;Y1)z3<i zL{J u=Xi o*Xy p,v=Xy o*Xi p;J ah=(aL Xg||Xi r<=Xy l)?u:(aL Zd Za||Xy r<=Xi l)?v:zf u,v);lower+=ah;cZ Xg zi 0,u-ah);cZ Zd Za zi 0,v-ah Yz lower>B zg Yp qv=ZU width,aA=width/2,lo=ZU aA,hi=qv>>aA;J cE[K+1]Yv bp zR f4 ze zV key(qv)ZY qv zL key Zd=cE[zt j)]++zK zU){f4+=zt c4 Zh);qW Zh=bp;bp+=cE[t-f4];}zb zh>qp zg qA ll gz=Z2 61;ZX qr char>d7(bp);XC ai[]={XC(qv,gz),XC(qv,gz)};zV aI[2];ai Zn Zn=lower;aI Zn.qh(0)zK zU zM zh>qp Yj a=(t-1)&1,b=1-a;aI Zm ZD ll constant[K]zK h ze h<width zd h)zb aB Zh>>h&1){zm dd Zh ZS,q Zr y:Xv)zb Xe r>=t)q|=ZU id Zf;di Zh ZS=q ZC z ze ZR)zb Xy r>=t)z+=cZ Zc Zd;constant ZS=z;z3<lo zL er ZS Zn Zd=er ZS Zn[j&(ZJ)]+at(t,h,zj j zA
z3<hi zL er ZS[1]Zd=er ZS[1][j&(ZJ)]+at(t,h,aA+zj j)zl za s:aI Yh){zJ(++as&8191)Ye>qp zg ll qg=ai Yh[s];ai Yh[s]=gz;J aj=aB Zh&~s,cX=aj&c4 Zh zF cX zM cX&(cX-1)zr aj=cX;}qn(aj){J h=zj aj);aj&=aj-1 zF di Zh ZS&~s zr J qm=(s|(ZU h))&~c4 Zh zd e5 ZC v=qg+constant ZS-er ZS Zn[s&(lo-1)]-er ZS[1][s>>aA]zF v>B z1 i7;qa;}zb v>=ai Zm[qm]zr zb ai Zm[qm]==gz)aI Zm.qh(qm);ai Zm[qm]=v;d7[qW Zh+key[qm]]=h YK aI Zm zW zg}ab q=qq;J s ze zH=n;i;--i zs h=d7[qW Za+key[s]];Y9 Xo dd Za ZS;s=(s|c4 Za)^(ZU h zl q.qH Zi s||q.c!=ai[n&1]Zn||q.c>B Yj qz Xu Z1 Y9 Za YU x||x>n||qz Zc||Xq>i||Xl<i zg ZW:Xv)zJ qz Zf zg qz Zc YC}qq=q;qR zn zy}qt aE(zB zJ gn(qp))F;qq=am;gG(qp z5!ak)bo(qp zl}X bc XA qt construct(X cG,qf iso=Y zs cnt Xf rem Xu X iV Ze ZC O Xf P Ze Z6 n XN zm b5 XE O XB Xz;P XB Xx;cnt XB Xv.qv zn ZO s=XY Zj s zp>1)sort(s zz s zT[&](YA j){F O Za*P Zd<O Zd*P XE})ZB y:s)zb Xe aX zp==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}bc XB iV XB 5.*P Zc/(O Zc+5.*P Zc)+cG*(fJ()-.5 z5 iso)iV XB dS::pr Zc+cG*(fJ()-.5);rem XB dl Zc;}za zU zs ay=t,q ze qn(ay<n&&(q+=rem[ay])<ay-t+1)++ay;X key=-1.e80;J x ze ZR)zJ cnt Zd&&Xy l<=t&&Xy r<=ay&&iV Zd>key){x=j;key=iV Zd;}
#line 119 "KelpBarge-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Xf po Xf pp Xf bE Xf be XA J sl Xf sr XA aQ cU XA J gH XA Y2 le(J x){J v=bE Zc zF v)F v;v=Xq Y7 Xv)v zi v,ix Zf+1);F bE XB v;}Y2 ri(J x){J v=be Zc zF v)F v;v=Xl Y7 XY)v zP v,ix Zf-1);F be XB v;}qj qt bG(J l,J r,qf qK=Y zs*a=zq Z6 l;i<=r zN zm Xm;eT&h=V Zc;ix Zc YC po Xo po Xj+h.o;pp Xo pp Xj+h.p;sl Xo i-h.l;sr Xo h.r-i;cU Xj=E[a Xj]Zc;zJ qK){za u:h.aX)be Zk Zr u:h.suc)bE Zk ze}}cU[r]=E[a[r]][a[r+1]];}qt qK(){qY(bE,0,qF bE);qY(be,0,qF be);bG(1,n,qo zl qj qf shift(J b,J c,J d){zJ d)zy J*z=d>0?sr:sl;J h=abs(d);zI=b ZV j<=c zL zb z Zd<h zg zy}qj qf jO(Xd b,J d){zb b==a+1)F ri(zq Zm)>=d Z6 b;i>a;--zx zb sr Za<d-b zg zI:V Xk.suc)zb XF>b&&XF<=d zg}zy}qj qf ej(Xd c,J d){zb c+1==d)F le(zq Yu)<=a ZV zH=c ZV i<=d zN zb sl Za<c-a zg zI:V Xk.aX)zb XF>a&&XF<=c zg}zy}qk cK{J a,b,c,d ZC dc;aQ dx;qj qf ok()qb{zb b==c zM b-a<=d-c)F jO(a,b,d)&&shift(c,d,a-b);F ej(a,c,d)&&shift(a,b,d-c zl F jO(a,b,d)&&ej(a,c,d)&&shift(b,c,d-c-(b-a)zl qj qt g3(zs YR zF b==c){dx=E XI[p[b+1]]+E[p Zm][p[d+1]]+E[p Yu][YM]-cU Yh-cU Zm-cU Yu;XV)Zl)*(XK ZZ{dx=E XI[p[c+1]]+E[p Yu][p[b+1]]+E[p[c]][YM]+E[p Zm][p[d+1]]-cU Yh-cU Zm-cU[c]-cU Yu;XV)Zl)*(XK)+Z0 Yu-po[c])*(pp[c]-pp Zm)-Z0[c]-po Zm)*(pp Yu-pp[c]zl}qj qt apply(zs YR;zm b-a,y=c-b,z=d-c;
zJ y zM x<=z){qQ(gH,p+a Zo x*4);memmove(p+a Zo p+b Zo z*4);qQ(p+a+z Zo gH,x*4 ZZ{qQ(gH,p+b Zo z*4);memmove(p+a+z Zo p+a Zo x*4);qQ(p+a Zo gH,z*4 zl}Z9 x==z){za zk<=x ZH)swap(p[a+i],p[c+i]ZZ{qQ(gH,p+a Zo x*4);qQ(gH+x,p+c Zo z*4);memmove(p+a+z Zo p+b Zo y*4);qQ(p+a Zo gH+x,z*4);qQ(p+c+z-x Zo gH,x*4 zl Yo g+=dx.g;Yo e+=dx.e;Yo c+=dc zF y&&x==z){J u=po Zm,v=pp Zm;bG(a Zo b);u=po Zm-u;v=pp Zm-v zK k=b ZV k<=c Yk){po Zg+=u;pp Zg+=v;}bG(c Zo d);}qy bG(a Zo d zl};X aa zo J gq Xf hy Ze XA qt ie(X ar){X s zR s2 Y0 qi ze z4 qe h Zy(J j){F E Xg.g-ar*zw E Xg.e;};J t ze ZR)zb i!=j&&!ca Xg&&Xi l+1<=Xy r&&Xy l<=Xi r+1){zb aL Xg&&(aL Za&ca Zd).any()zr hy Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qi;}sort(hy Za,hy Za+t,[&](ZT){F h(x)>h(y zl);gq Xo t;}zb qi)aa zi 50.,sqrt(max(0.,s2/qi-(s/qi)*(s/qi)))zl Y2 c3(J h zs t=Ya 7 Zj t<2)F h zF t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aV(h zl Y2 length(){F 1+zj(Ya 0x3fff)|0x4000 zl qj qf gl(cK&u,J f7){J i=1+aV(n),x=zq Xr f7<4){qf i9=Ya 1;J h=i9?ri(x)-i:i-le(x z5 h<1 Yj j=1+aV(c3(h Zv i9){u.a=ZF;Ym c YC u.d=i+j;}qy{u.a=i-j ZG Ym c=ZF;u.d YC}zb f7>=2&&j>1){zb i9)u.c=u.d ZG qy Ym a+1 zu Z9 f7<8 zM i==n Yj j=Yq+aV(c3(n-i zA u.a=ZF;u.d=j Zj f7<6 zM Ya 1)u.c=u.b zP i+length()-1,ZJ);qy Ym c zi i,j-length()ZZ{J l=length(),r=(Ya 1)?l:length Zi l+r>j-Yq zg Ym a+l;u.c=u.d-r zu qy{J k=gq Zc YU k Yj v=hy Zc[aV(zf k,8+aV(48)))];J j=ix Xc zF Yq==j zg
J t=length Zi Yq<j zM Ya 1){u.a YC Ym c=j ZG u.d zP n,j+t-1 ZZ{u.a zi 0,i-t);Ym c YC u.d=ZJ zu qy{u.a=j ZG u.d YC Ym c=(Ya 1)?zf ZF,j+t-1):max(j,i-t zl}zy}ll iN zR ia zR fT ze X g9[65536];qt eV(X qw,X ax,qf ai){zJ(ax>qw))F;X d9=ai?2.5e8:aa*.65;X fG=ai?4e4:aa*.038 zK hV ze zd hV){X f=(zh-qw)/(ax-qw z5!(f<1.)zC X T=d9*pow(fG/d9,f)zK k ze k<4096 Yk){cK v zd iN YU gl(v,aV(ai?8:12))||!v.ok())qa zd ia;v.g3 zn zJ ai&&Yo c+v.dc>B zr X fa=ai?-X(v.dc):v.dx.g-max(Yo g,1000)*(zw v.dx.e+v.dc*bv)Zj fa<0&&fa<T*g9[Ya 65535]zr v.apply()zd fT;qR Zi ai&&ak)F zu}alignas(64)J W Ze Xf aO XA X ar;qd hO{J lo Xf hi Xf k0 Xf delta Ze Ze ZC y0 Ze XA qt load(){X1 x++zs a zR b Y6 z Zr zk<=n Zw zb i!=x zs c=Xi o*Xx,d=Xz*Xi p Zj XL Za||Xi r<=Xq z1 a;}qy zJ aL Zc Za&&Xl>Xi l){XU[b++]=c-d;z+=max(0,d-c zl}k0 XB a;lo Zc zi a,Xq-1);hi Zc zP a+b,Xl-1);sort(XU,XU+b);y0 Zc Yh=z ZB t ze t<b;t z2 y0 Zc[a+t+1]=y0 Zc[a+t]+XU Zh zu ll i5(ZT){J a zi lo Zc,lo Zf-1),b zP hi Zc,hi Zf-1 z5 a>b)F Z2 55 Yi(a<b zs t=(a+b)/2 Zj XU[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZV qy b=t;}J d=aL Xh||Xl<=Xe l?0:max(0,Xz*Xe p-Xe o*Xx);F max<ll>(d,y0 Zc Yh+y0 Zf[a+1]-d zl}J wk Ze XA qt h8(){ar zi Yo g,1);J u XM v Xu qD qf good Ze XA zQ)za t ze t<gq Zc zd t)good Zc[hy Zc Zh]=qo ZB x ze x zc x)ZW ze y zc y)W Xh=E Xh.g-lround(zw ar*E Xh.e);hO::load zn
X1 x z2 zE<gq Zc;j++Yy hy Zc Zd;wk Xh=lround(zf aa*.47,hO::i5(x,y)*(ar*bv*.22)zA W Xh-=wk Xh;}za it ze it<3 zd it){zQ zs a Xf t Zr y zo y zc y)zb good Xh)a[t++]=W Xh-v Zf Zj t zs h zP 3,(t-1)/5);qG(a,a+h,a+t,greater<J>(zA u XB a ZS zu ZW zo y zc y zs a Xf t ze zQ)zb good Xh)a[t++]=W Xh-u Zc Zj t zs h zP 3,(t-1)/5);qG(a,a+h,a+t,greater<J>(zA v Zf=a ZS zu}u Zn=-accumulate(v Zo v+n Zo 0)/n;v Zn=-accumulate(u Zo u+n Zo 0)/n zK x ze x zc x)ZW ze y zc y)W Xh-=u Zc+v Zf-wk Xh;}alignas(64)float cG[8192];qj X jitter(){uint32_t u=ek(),j=u&4095 zF j==4095)j=4096+((u>>12)&4095);F cG Zd;}Zz cN,ep,imps,aC;J en[11]Xf f9=760,fF=97,je zo

qt fl(){za h ze h<=10 zd h)zQ)en ZS XB h==10?n:zf n,2+J(f9*(.22+h*.17)/x)zl J dV=1,fU=645,aH zR eX=5;X eY=.16,gT=.395 ZC eW zR eZ zR e4 ze qk Arm{J floor Xf qm Xf hx Xf ok XA}fV,gU;qd bZ{J ck=7,qP=99,capacity=3;X bS=.85,cW=.10,dG=0.,bh=.95 ZC fc,fw,ji,i6,gg YX hK{J qi zR x[3],y[3];J bA(J j=0)qb{F j>=qi?-1:ix[x Zd];}J dC(J j=0)qb{F j>=qi?0:max(0,-W[x Zd][y Zd]zl X hg()qb{qe v Zy(J zx F qX(dC(i)-cW YE,0.,bh YE zl;F bS*v(0 zl qf apply(qb cK&q,J&p zs*a=zq;J r[7],m zR qE=ZG qe key Zy(J j){F aO[XP];};ZL qi ZH zs z=ix[x Za]zF a[z+1]==y Za z1 ji;r[m++]=z zF qE<0)qE=z;}qy++i6;}qf aR=qE>=0&&key(qE)+dG YE<zf 0,key(p Zv aR z1 fw;p=qE;}r[m++]=Y9;r[m++]=q.d;r[m++]=Y9+q.d-q.b zF q.b!=q.c)r[m++]=Y9+q.d-q.c;qi ze ZL m zN J z=r Za,v=key(z z5 z==p||v>=-cW YE zr J j=qi zF j==capacity&&aO[x Xn]<=v zr zb j==capacity)--j;qy++qi Yi(j&&aO[x Xn]>v){x Zd=x Xn;y Zd=y Xn;--j;}x Zd=a Yb;y Zd=a[z+1]zd fc;}F aR zu;}qd ac{qA J S=ZU 23;J bi,iv[2]={51,51},bB[2];X hq[2]={.30,.08};Y2 code(J x){F(S/2-x)>>23;}Y2 jJ(J zx F i!=bi;}Y2 ic(J&a,J&b,J&c,J&d,J m zs r=code(m),aB=jJ(r z5!bB[aB])F-1 Zj m==a)a+=r*S;Z9 m==b)b+=r*S;Z9 m==c)c+=r*S;qy d+=r*S;F aB;}qk hI{J*where,qC;}YX hF{hI a[512];J used ze qt c8(J&x,J d){a[used++]={&x,x};x+=d;}qt iQ(J b=0){qn(used>b){qe[p,v]=a[--used];*p=v zu qt dK(J&x zM x<-S/2 zs r=code(x),k=jJ(r);c8(x,r*S);c8(bB Zg,-1 zl}};}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
qk eU{J f[3],g[3],hc;X a2=0.,bD=0.,eb,au Yw aw;qt cY(qb Y3 hK&wait,qf jD,J k=0){
hc=wait.qi;ZL 3 zN f Xo wait.bA(i);g Za zP 250000,wait.dC(i)zl aw=(Y3 ck&2)&&(Y3 qP<0?hc||k<-1-Y3 qP:k<Y3 qP);bD=jD?Y3 bS:0.;eb=Y3 cW YE;au=Y3 bh YE;a2=beta*max(g Zn+bD*qX(g[1]-eb,0.,au),bD*au)+.01;}qj X du(Xd b,J c,J d,ZT,J z,J t=0 zs qE[2]Yv s ze ZL hc&&s<2 zN J h=f Xr h!=a&&h!=b&&h!=c&&h!=d)qE[s++]=g XE}J j zP x,y),k zP z,t),l zi j,k),m zP max(x,y),max(z,t zA J jR=qX(-zf j,k),0,250000),jD=qX(-zf l,m),0,250000);J p zi{jD,zf qE Zn,jR),qE[1]});F beta*(max(0,qE Zn-jR)+bD*qX(p-eb,0.,au)zl J ad;X beta,eL,d5;X ap,qJ;cK qO,br;J qm,aG;qj qt db(X h,Xd b,J c,J d,J nx){zb h>ap){qJ=ap;br=qO;aG=qm;ap=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qm=nx;}qy{qJ=h;br.a=a;br.b=b;br.c=c;br.d=d;aG=nx zu YV bf(Xd b,J d z1 aC;J YR;zm W XI[p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yu][YM];J qM zP x,zf y,z)),aD=-1 zF qM ZP){J jG ze aD=zY ic(x,y,z,jG,qM);qM zP x,zf y,z Zv aD<0||qM ZP)F;}ll XV)Zl)*(XK z5 Yo c+dc>B)F;X h=x+y+z-aO XI-aO[p Zm]-aO[p Yu]-YW)-d5*dc+Xb Zi aD>=0)h XR)h+=du(a,b,b,d,x,y,z)Zj h>qJ)db(h,a,b,b,d,qM==x?a:qM==y?d:a+d-b zl YV fb(YA j){++aC;J YR;zm W[p Xj]XW,y=W XW[p[Yq]];J z=W[p Xn]XX,t=W XX[p[j+1]];J qM zP zf x,y),zf z,t)),aD=-1 zF qM ZP){aD=zY ic(x,y,z,t,qM);qM zP zf x,y),zf z,t Zv aD<0||qM ZP)F;}
ll dc=Z0 Zd-po Za)*(pp Za-pp Xj)-Z0 Za-po Xj)*(pp Zd-pp Za)+Z0 Zd-po Xn)*(pp Xn-pp Za)-Z0 Xn-po Za)*(pp Zd-pp Xn z5 Yo c+dc>B)F;X h=x+y+z+t-aO[p Xj]-aO XX-aO[p Xn]-aO XW-YW)-d5*dc+Xb Zi aD>=0)h XR)h+=du(ZF YY ZJ,j,x,y,z,t)Zj h>qJ)db(h,ZF YY ZJ,j,qM==x?ZF:qM==y?i:qM==z?ZJ:j zl template<J bR>Y2 gy(Arm&f,Yp*ay,J iL){qb zm YP ad:n-ad,qL=n-x;J YR;J iA Xf e6 Xf cI Xf in XA J gI=n,g5=n,hx=n ZB t zo t<=qL zd t zs i=x+t,j=YP i:YN i;J a=YP i:n-i,b=ad;J jy=YP W[p Zm][YM]:W XI[p[b+1]];J bu=YP W XI[p[b+1]]:W[p Zm][YM];f.ok Zh=jy-(aO XI/2)>=iL;in Zh=bu-(aO XI/2)>=iL;J qV=YP sl Zd:sr Zd,qS=YP sr Zd:sl Zd;iA Zh=gI zP gI,qS);f.floor Zh=g5 zP g5,qV);J z=qV Y7(YP V XW.aX:V XW.suc)){J s=(YP ix Zf:YN ix Zf)-x zF s>0)z zP z,s-1);Z9 bR<0)hx zP hx,-s zl e6 Zh=z Zj bR<0)f.hx Zh zP hx,g5 zl J b5 zR bK=qL Zo qm=qL Zo qi Y0 cj Ze zK t=qL;t>=1;--t){f.qm Zh=qm zF f.ok Zh)qm=t;cj Zh=bK zF in Zh)bK=t;}f.qm Zn=qm zK t=qL ZG t>=1;--t){zb e6[t+1]<t)cI[b5++]=t ZV qn(b5&&e6[cI[b5-1]]>=t)--b5;J qp zP t+zf iA Zh,ay Zh),b5?cI[b5-1]-1:qL);qi+=qp-t zF f.ok Zh){zb bR>0)za u=t ZV u YJ u)YG=t ZV u YJ u)bf<qo>(ad-u,ad-t,ad ZZ{zb bR>0)za u=cj Zh;u<=qp;u=cj Zk)YG=cj Zh;u<=qp;u=cj Zk)bf<qo>(ad-u,ad-t,ad zl}F qi;}qj qt fg(Yp*ay zs iL=J(-aa*(eY+fJ()*(gT-eY)zA
++eW ZC qC=aC;J qi=gy<1>(fV,ay,iL);qi+=gy<-1>(gU,ay,iL);J au=n-ad ZB t zo t<=ad zd t){Ys gU.hx Zh)Yi(au&&fV.floor[au]<t)--au zF YT ay Zh,au);qi+=qp zF gU.ok Zh){za u zo u YJ u)bf<Y>(ad-t,ad,ad+u ZZ za u=fV.qm Zn;u<=qp;u=fV.qm Zk)bf<Y>(ad-t,ad,ad+u zl aH=(aH*15+qi)/16;eZ+=aC-qC;e4+=qi;}qt scan(){qJ=ap=-1e100;Yp*ay=en[aV(1000)<je?10:aV(10)];qb zm ad;J YR zF aV(100)<fF){zH zi 1,x);i<=zf x Zo n)ZH zs l=le(p Za),r=ri(p Za);Yl zL{zb j<ZF zM ri(p Zd)<i zr fb<qo>(j,i Yz j>Yq zM le(p Zd)>i zr fb<Y>(i,j zl}}}zb dV==2||(dV&&aH>=fU&&aV(100)>=eX)){fg(ay);F;}ll cA=aC;J au=n ZB b=x ZV b<n zd b){Ys sr Zm z5 YT b+zf au,ay[b-x]),n)Zj le(p[b+1])>x+1 zr bf<Y>(x,b,b+1)zK d=b+2;d YJ d zM sl Yu<b-x zC qf bad=Y;zI:V[p Yu].aX)zb XF>x&&XF<=b){bad ZK ql;}zb bad zC bf<Y>(x,b,d zl}au=n ZB b=x ZG b>0;--b){Ys sl[b+1]z5!au zC J beg zi b-zf au,ay[x-b]),0 z5 ri(p Zm)<x zr bf<qo>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a+1]<x-b zC qf bad=Y;zI:V[YM].suc)zb XF>b&&XF<=x){bad ZK ql;}zb bad zC bf<qo>(a,b,x zl}au=n ZB a=x ZG a Z5--a){Ys sr[a+1]);zI:V[YM].suc)zb XF>x)Ys XF-x-1 z5 YT n,x+zf au,ay[x-a]zA za d=x ZV d YJ d zM sl Yu<x-a zC bf<Y>(a,x,d zl}aH=(15*aH+J(aC-cA))/16 zu;
#pragma GCC pop_options
J cu=36,eE=9,dp=6 ZC ey zR ex zR dA Y0 bx=3,dO=100 ZC iB,iz,hk,rok;template<J D>qf bC(eU&f,qb cK*aE=nullptr){qb zm Yc f.ad:n-f.ad;J YR Z7 aB=[](J zx F Yc i:YN i;}Z7 node Zy(J zx F p[aB(i)];};
qe ar Zy(YA j){F Yc W XX[p[j+1]]:W[p[n-j]][p[n-Yq]];}Z7 rm=[](J zx F Yc sr Za:sl[YN i];}Z7 lm=[](J zx F Yc sl Za:sr[YN i];}YX hG{J a,c,v,w;X key;};hG dF[10];J qi ze qe b5 Zy(Xd c){zJ rm(a+1))F Zj Yc le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=ar(a,c),w=ar(c,a z5 aE zs qM zP v,w)Zj qM>=-zY S/2||zY code(qM)!=zY bi||!zY bB Zn)F;qM==v?v+=zY bi*zY S:w+=zY bi*zY S zF zf v,w)ZP)F;dF[qi++]={a,c,v,w,0.};F;}zb zf v,w)ZP)F;X key=v+w-ar(a,a)-ar(c,c)-f.beta*zf 0,zf v,w))*.83+f.Xb Zi qi==dp&&key<=dF[qi-1].key)F;J d8=qi<dp?qi++:qi ZG qn(d8&&dF[d8-1].key<key){dF[d8]=dF[d8-1];--d8;}dF[d8]={a,c,v,w,key};}zF aE z1 iB;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}ZY 3 zL za k=j ZV k<3 Yk){J a=Yc h Zd:n-h Zg,c=Yc h Zg:n-h X5(bx==3||x==a||x==c)&&c>=a+2&&c<n)b5(a,c zl}Z9 x<n){za c=x+2;c<n zd c)b5(x,c)zK a ze a<x-1 zd a)b5(a,x zl J ml Xf mr Ze Yw fL=Y zK u ze u<qi zd u){++ex Z7[a,c,v,w,ignore]=dF Zk;J jm=c-a,hu=a,hi=c zK d=c ZV d<=zf n,c+cu)zd d){zb lm(d)<jm zC qf bad=Y zF d>c+1)ZW:(Yc V[node(d)].aX:V[node(d)].suc)){J t=aB(ix Zf z5 t>a&&t<=c){bad ZK ql YK bad zC hi=d;}zb hi==c zr ml[c]=mr[c]=n Z6 c ZG i>a;--zx ml Za zP ml[Yq],lm(Yq zA mr Za zP mr[Yq],rm(Yq)zl J dE=n;J ox=Yc po[c]-po Yh:po[n-a]-po[n-c];J px=Yc pp[c]-pp Yh:pp[n-a]-pp[n-c]ZB b=a ZV b<=zf c-1,a+cu)zd b){dE zP dE,rm(b zA zJ dE zC ZW:(Yc V[node(b)].suc:V[node(b)].aX)zs t=aB(ix Zf z5 t<=c)hu zi hu,t Yz hu>b zr
J qp zP{hi,b+dE,b+jm+mr Zm})zK d zi c Zo b+jm-ml Zm);d YJ d zM b==a+1&&d==c+1 zr++dA;hk+=aE!=nullptr;J oy=Yc po Yu-po Zm:po[n-b]-po[n-d];J py=Yc XK:pp[n-b]-pp[n-d]ZC dc=D*(zX px)*oy-zX ox)*py z5 Yo c+dc>B zr J m=ar(b,d),t=ar(d,b);J qM zP zf v,w),zf m,t Zv qM ZP zr X z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.d5*dc-f.beta*max(-250000,zf qM,0))+f.Xb Zi aE z1 rok;z-=zY hq Zn YE;}zb f.aw&&z>f.ap-f.a2)z+=Yc f.du(a,b,c,d,v,w,m,t):f.du(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ap){f.br=f.qO;f.aG=f.qm;f.qJ=f.ap;f.ap=z;fL=qo Zj D>0){Xa a=a;Xa b=b;Xa c=c;Xa d=d;}qy{Xa a=n-d;Xa b=n-c;Xa c=n-b;Xa d=n-a;}J where=qM==v?a:qM==w?a+d-b:qM==m?d:a+d-c;f.qm=Yc where:n-where zu}}zb aE&&fL)++iz;F fL;}qd b6{X out Xf in Xf err Y6 gi zR eJ ze qk iZ{J x,y,w;X qg;};iZ fo[128];J qi zR h4=2100,qL Y0 fv Ze Xf jK zo X hB=.039,aJ=.1,dC=.25,gE=.03;qt init(){YF)qQ(fv Za,W Za,qF W Za zl qt sample(J k,X qg){zm zq Zg,y=zq[k+1];fo[qi++]={x,y,fv Xh,qg};}qt cR(qf eN){X bs=fo[qi-1]ZM Z6 qi XN qe[x,y,w,qg]=fo Xr Yq<qi||!eN){X gap=(bs-qg)*ar;X c5=(-w+out Zc+in Zf z5 c5>aJ YE){X e=qX(gap-c5,-aa,aa)zd gi;err+=abs(e);out XB qX((1.-hB*gE)*out Zc+hB*e,-dC YE,dC YE);in Zf=qX((1.-hB*gE)*in Zf+hB*e,-dC YE,dC YE zl}bs zi bs,qg zl qi ze}qt sync(zM ep-qL<h4)F zd eJ;qL=ep;J x Xf y XA YF)x Xo J(out Za),y Xo J(in Za);YF)zE zc j)W Xg=fv Xg-x Za-y Zd;J YR;YF)aO XX=W XX[p[Yq]]zu qd dt{
qA J gN=4096,hL=gN*4,gQ=8192;qT U=uint64_t YX bN{U a[8]{};qt set(J zx a[i>>6]|=U(1)<<(i&63 zl qt g2(J zx a[i>>6]&=~(U(1)<<(i&63)zl qf bQ(J i)qb{F(a[i>>6]>>(i&63))&1;}qf aT(qb bN&b)qb{U v ze zE<8 zL v|=XP&Yg Zd;F v!=0 zu YX aY{bN an,aP;U aX[16],qN;J d,bu,fO Yw dv;}YX eS{ll dc;X val;float qz;J qE,h6,k,qm;};aY GA[gN],GB[gN];eS cm[hL],aI[gN];J cF Ze[gN],aB[gQ],bn,a7;bN bk Xf qI Xf h2 Xf cc XA J gk Ze Xf cnt XA U bX Xf op Xf table[64][256];X w Ze Xf hU Xf cV,gY,g6=-1.25,fj=-.22,gamma=-.11,iu=-.016 Yw ej;J bz=7,fC ze X a8 zR f6=89;X used=0.,jk=.862;J cz=640,cn=120,ay=12,fu zo Y2 rk(J x){F ej&&x?YN x:x;}ll hr zR g7 zR iE zR gm zR ez zR eO ze X bL,bt;ab aU;J hv Xf gD Xf iq Xf gj Ze Yw dr=Y;X cr=.285,shift=0.,gW XA qt aG(){shift=0. ZB zU){zm aU.a[rk(t)],k=rk(ix Zc);hv Zh=k;gD Zg=t;iq Zg=hv[t-1];gj[hv[t-1]]=k;}gj[hv[n]]ze zD zc zx X v zi cV,w Za[gj Za]);gW Xo v;shift+=cr*(v-hU Za zl}qj X dB(J k,qb bN&r){zm gj Zg;X a=k==n||r.bQ(k+1)?hU Zg:cV;X b=!x||r.bQ(x)?gW Zg:cV;F a+cr*(b-a zl Y2 gw(qb aY&z,J t,J k){F z.fO+z Y4.bQ(hv Zh)-(gD Zg<=t zl qt cY(zs YR;aY&bH=GA Zn;bH zZ bH.dv ZK bH.bu ze aI Zn={0,0.,0.f,0,0,0,-1};a7 zo X q=zw max(Yo g,1);gY zi Yo g,1)*bv;cV=0.;U x=1399123439;zD zc zx qI Za zZ h2 Za zZ bk Za zZ cc Za zZ cnt Za Y0 u=p[rk(i)];op Xo ej?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bX Xo x;zE zc j){J v=p[rk(j)];J r=ej?E Xc Zk.e:E Zk Xc.e;w Xg=(ej?W Xc Zk:W Zk Xc)+lround(zw ar*r)-q*r;
zb w Xg>=aa*g6||j==Yq)cc Za zS j zl hU Xo w Za[i==n?0:Yq];cV+=hU XE}cV=cV/(n+1)+fj YE;aG zn Y1 zs u=p[rk(i)];qb eT&h=V Zk;h2[ej?YN h.l:h.r]zS i);qI[max(ej?YN h.r:h.l,i-cn)]zS i);Zs di=ej?h.suc:h.aX Zj di zW)bH.aP zS i)zK v:di){J j=rk(ix Xc z5!bk Za.bQ(j)){bk Za zS j);gk Zd[cnt Zd++]=i zu bH Y4 zS i);bH.qN^=bX XE}aI Zn.val=shift-dB(0,bH Y4)zK t=2;t zc t)za q ze q<8 zd q)qI Zh.a[q]|=qI[t-1].a[q];U bp ze ZR){zJ(j&31))bH.aX[j/32]=bp;bp+=op Zd;}ZE)XJ(i<=n?op Za:0 zl}qj U qC(qb aY&g,J k zs i=k>>5,b=i*4;qr r=qr(g Y4.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aX Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gP{X cr=.41,au=1.25;float bs Ze XA qt init(){Z1 zq[rk(i)],r=ej?YN Xq:Xl ZC ah Zr t=n;t>=i;--t zM t<r&&!bk[t+1].bQ(i)){ah+=zX J(op Za))*J(op[t+1]>>32)-zX J(op Za>>32))*J(op[t+1]);ah zi ah,0LL ZZ ah ze bs Zh Xo float(cr*zf au YE,gY*ah)zl}}qj X fE(qb aY&g,J t,J first){zb first>t)F 0.;X q=0. Z6 first>>6;i<=(t>>6)zN U aA=g Y4.Xm zF i==t>>6)aA&=~U(0)>>(63-(t&63 zA qn(aA){q+=bs Zh[64*i+qs(aA)];aA&=aA-1 zu F q zu qj float iO(){zb bn<=cz)F-1e30f;qG(cm,cm+cz,cm+bn,[](qb eS&a,qb eS&b){F a.qz>b.qz;});bn=cz;F cm[cz].qz;}qf optimize(zB X a9=ag;cY zn gP::init zn aY*aw=GA,*qm=GB ZB zU zM zO bn ze float ds=-1e30f zK g ze g<a7 zd g){zJ(g&255)&&zO aY&z=aw[g]zd iE;J f zR al ze ZL 8 zN
U aA=z Y4.Xm YU f&&aA)f=i YS(aA);U d=aA&h2 Zh.Xm zF d){zb al||(d&(d-1))){al=ZG ql;}al=i YS(d zl}zb al<0 zr zb t-f>cn zM al&&al!=f zr al=f;}X jc=gP::fE(z,t,f);J d=z.d+z Y4.bQ(t)Z7 du Zy(J k z1 hr;J nd=d-(k<=t),bd=gw(z,t,k z5 zf nd,bd)>ay)F;U a=qC(z,k)ZC fa=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32);X val=-1e100;J jw=-1 ZB h=z.bu;h Z5 h=aI ZS.qm z1 g7;X r=aI ZS.val+w[aI ZS.k]Zg zF r>val)val=r,jw=h;}val-=gY*fa zF z Y4.bQ(YO))val+=(1.-cr)*(cV-hU X2);J b=iq Zg zF z Y4.bQ(b))val+=cr*(cV-gW Zm z5 t==n)val+=w Zg Zn-dB(k,z Y4);X jN=dr?nd+cr*(bd-nd):X(zf nd,bd zA float bc=val+jc-(k<=t?gP::bs Zh Zg:0.f)+aa*jN*(gamma+iu*jN)Zj fu&&((k==t&&z.dv)||(k==hv Zh&&!z.fO)))bc=1e30f zF bc<ds)F;cm[bn++]={aI[jw].dc+fa,val,bc,jw,g,k,nd}zF bn==hL)ds=iO(zl zF al){zb z.aP.bQ(al)&&qI Zh.bQ(al))du(al ZZ{ZL 8 zN U aA=z.aP.Xm&qI Zh.Xm YU aA zr zb g6>-9.){U i4 Zr h=z.bu;h Z5 h=aI ZS.qm)i4|=cc[aI ZS.k].Xm zF i==f/64)i4|=U(1)<<(f&63);aA&=i4;}qn(aA zs k=i YS(aA);aA&=aA ZG du(k zl}}}zJ bn zg iO zn gm+=bn Zj t==n zC qY(aB,0,qF aB);a7 Zr h ze h<bn zd h){qe u=cm ZS;J k=u.k;cF Zh ZS=(u.qE<<9)+k;qb aY&z=aw[u.h6];bN r=z Y4;r.g2(k);U qN=z.qN^bX Zg;J d8=qN&(gQ-1)Yi(aB[d8]){ZO a9=qm[aB[d8]-1]Zj a9.qN==qN&&!memcmp(&a9 Y4,&r,qF r)zC d8=(d8+1)&(gQ-1 zl zJ aB[d8]){aY&y=qm[a7];aB[d8]=++a7;y=z;y.qN=qN;y Y4=r;y.fO=gw(z,t,k);y.d=u.qm;y.bu=ZG y.dv=!y.d;y.aP.g2(k);ZL cnt Zg zN J v=gk Zg Za YU r.aT(bk Xc))y.aP zS v zl zH=(k>>5)ZV i<=n/32 ZH)y.aX Za-=op Zg;}
aY&y=qm[aB[d8]-1];u.qm=y.bu;y.bu=h;u.val-=dB(k,r);aI ZS=u;}swap(aw,qm zl++ez;bL=-1e90;J at=ZG ZL bn ZH)zb cm Za.val>bL&&Yo c+cm Za.dc<=B)bL=cm Za.val,at=i zF at<0 zg ab cJ=qq;cJ.a[rk(n)]=zq[rk(cm[at].k)]Z6 n-1,h=cm[at].qE;i;--i zs z=cF Za ZS;cJ.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cJ.qH Zi cJ Zx>ag+1e-14 z1 eO;ah=cJ;ag=cJ ZM zn bt YZ(Q+100000*(n-1)zl zy}qf cp=Y;qt fW(X af){zJ cp&&af>=.25){aU=ah;cp=qo zu qt final(zB X qx=zh Zj qx+.004>=qp)F;qq=ah;YL a8=0. YU cp)aU=qq;Z1 zq XE a8+=zf i-le(x),120)+zf ri(x)-i,120 zl a8*=.5/n zF a8>f6)F;X ax=qx+(qp-qx)*(a8>53?.55:.92);X g4=sqrt(480./n)*qX(sqrt((ax-qx)/.49),.25,1.1);J qW=qX(J(cz*g4),64,1800),dI ze X eD=0.;ZL bz zN X a=zh,qV=ax-a Zj qV<.004||dI>=3 zC ej=(i+fC)&1;qq=ah;YL dr=i>=3;cz=qW zF i>=2){cz=qX(J(qW*(.72+fJ()*.93)),64,2048);cn=43+aV(137);g6=-.95-.55*fJ zn gamma=-.038-.14*fJ zn fj=-.095-.215*fJ zn iu=-.004-.018*fJ(Yz eD>0 zM qV<eD*74 zC cz zP cz,J(zf 3000.,qV*.82/eD))zl X c8=ag YU optimize(ax)zC X eo=(zh-a)/cz;eD=eD?.4*eD+.6*eo:eo zF ag>c8+1e-14)dI ze qy++dI;}used+=zh-qx zu qd hQ{X qg Xf hw;X hW(J t){F qX(.83*qg Zh,-.65 YE,.65 YE zl qt jq(J t,X qm){X y zi 0.,qm)-max(0,-W[zq Zh][zq[t+1]]);X a=qX(y,-2. YE,2. YE);hw+=.0017*(a-hw);qg Zh+=.116*(a-hw-qg Zh zl}qd av{J ck=1,f8=5;X dG=.09,h5=.35,gs=.14,hn=.69 ZC gb,gh,fL,eB YX fR{cK ba,other;J bw,qW,qi;X aD,fO Yw bM;qt reverse(zY hF&dy){dy.iQ(qW);J a=ba.a,b=ba.b,c=ba.c,d=ba.d;
cK m{a,a+d-c,a+d-b,d,0,{}};m.g3 zn m.apply zn zH:{a,b,c,d})aO Xk=W Xk[zq[Yq]];--b6::qi zu;}J eA=7;X h7=.275,jh=.067,iS=.94;X jg=.47,jA=.59,eK=.024,i6=.32;X f2=1.,jt=.50,iR=1.012,ew=2.3,eo=.8;J jb=9,h1=43,f3=40,gr=3;qd eP{qA J K=4;J a3 Xf aJ Xf aK,hz Xf target Ze Xf bP XA J q,cC[K]Xf qv[K]Yw cL(J zx Xs zJ a3 Zd){a3 Zd YC F qo zu Xs aJ Zd=aK zF cL(a3 Zd)){a3 Zd YC F qo zu F Y;}qf gv(qf){z4 a3 Xo hz Xo bP Za ze zI=i ZV j zc j){zm zq Za,y=zq X5 aL Xh||Xl<=Xe l)target Za[bP Za++]=j zu zH=n;i;--zx++aK;cL(i zl q ze Y1)zb a3 Za)hz[a3 Za]YC qy++q Zj q>K||q<2 zg q ze Y1)zJ a3 Za){qv[q]ze zI YC j;j=hz Zd)cC[q][++qv[q]]=zq Zd zd q;}F qo zu qd hN{qT fQ=qr char;qA X fn=-1e90;qA J au=80000000;J d[4],x[4]Xf ch Xf r Xf O[4]Xf P[4]Xf lo[4]Xf hi[4]XA J fP[4][4]Xf qw[4]Xf cR[4]Xf beg Xf L Xf H XA J jL Ze Xf b5 Ze Xf aK Ze Xf fy Xf qV[4][4]Xf qS[4][4]Ze YX jH{J r zR m zR c ze unique_ptr<X[]>cw;unique_ptr<J[]>ev;unique_ptr<fQ[]>trace;qt reserve(Xd b,J t){zb r<a)cw.qK(),cw.qK(new X[r=a]z5 m<b)ev.qK(),ev.qK(new J[m=b])Zj c<t)trace.qK(),trace.qK(new fQ[c=t]zl}dW;X a Ze Xf b Ze Xf z Ze Xf w Ze Xf co;J hD,as,iC,used;qj X c6(YA k,J y){F co*(zX O Za[d Za]-O Za Zg)*Xe p-zX P Za[d Za]-P Za Zg)*Xe o zl qt iF(J ei zs id[]={0,1,2,3};ZL eP::q ZH)zE<i zL zb eP::qv[id Za]>eP::qv[id Zd])swap(id Za,id Zd);
ZL 4 zN d Xo i<eP::q?eP::qv[id Za]:0 zK u zo u<=d Za zd u){J y=x XZ=eP::cC[id Za]Zk;ch Zf YC r Zf=u;O XZ=O Za[u-1]+Xe o;P XZ=P Za[u-1]+Xe p zu ZL 4 zN za u zo u<=d Za zd u Yy x XZ;lo XZ zi Xe l,lo Za[u-1]+1)ZY 4 zL fP Xg Zk=fP Xg[u-1]zK p:Xe aX)fP Za[ch[p]]Zk zi fP Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zK u=d XE u;--u)hi Za[u-1]zP V[x XZ].r,hi XZ)ZG}J m ze z4 J y=zq XE fy Zf=i zF ch Zf)beg[++m]YC}beg[m+1]=n ZV z3<4 zd j zs k Zr u ze u<=d Zd zd u){zb u>ei)lo Zd Zk zi lo Zd Zk,fy[x Zd[u-ei]]z5 u+ei<d Zd)hi Zd Zk zP hi Zd Zk,fy[x Zd[u+ei+1]]-1)Yi(k<d Zn&&fP Zn Zd[k+1]<=u)++k;qw Zd Zk=fP Zd Zn Zk;cR Zd Zk=k zu za zk<4 ZH)z3<4 zL zb i!=j zs a zR b Zr u ze u<=d Za zd u){qn(a<=d Zd&&(hi Zd Yh<lo XZ||a<fP Xg Zk))++a Yi(b<d Zd&&lo Zd[b+1]<=hi XZ&&fP Zd Za[b+1]<=u)++b;qV Xg Zk=a;qS Xg Zk=b zu J l zR h ze zD<=m zN qn(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Yi(l<d Zn&&hi Zn[l]-l<i)++l;L Za zi l,beg[max(0,i-ei)]-i);H Za zP h,beg[zf m,i+ei)+1]-1-i zl X g zi 1,Yo g);co=g*bv Z7 ai Zy(J u,J v){F E Zk Xc.g-zw g*E Zk Xc.e;}ZB v zo v zc v){X qW=ai(x[ch Xc][r Xc-1],v)zK u ze u zc u)w Zk Xc=ai(u,v)-qW;}za u ze u zc u)ZQ<=d Zn Yk){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=c6(0,k,u zl}qT D2[[gnu::vector_size(16)]]=X;qT I2[[gnu::vector_size(16)]]=Zz;qj D2 load(qb X*p){D2 v;qQ(&v,p,16);F v;}qj I2 gf(qb ll*p){I2 v;qQ(&v,p,16);F v;}qj qt store(qt*p,Zs v){qQ(p,&v,16 zl qj D2 mx(D2 x,D2 y){F x>y?x:y;}
X bo(J ei,YH zB as=iC=used=hD ze zJ eP::gv(Y)||eP::q>4){hD=2;F fn;}iF(ei);J K=d Zn Zo A=d[1]Zo B=d[2]Zo C=d[3]Zo sz=B*C*K;dW.reserve(4*sz,A*B*C,zf au,A*sz zA X*cw=dW.cw.get zn J*ev=dW.ev.get zn fQ*trace=dW.trace.get zn qY(aK,-1,qF aK);J v[4]Yv dn[]={0,0,C,1}zK&u=v[1];u<A zd u)za v2=qV[1][2]Zk;v2<=qS[1][2]Zk zd v2){v[2]=v2 ZB v3 zi qV[1][3]Zk,qV[2][3][v2]),e zP qS[1][3]Zk,qS[2][3][v2]);v3<=e zd v3){zJ(iC++&1023)Ye>=qp){hD zo F fn;}v[3]=v3;J h=u+v2+v3;J l=L ZS,p=H ZS,id=v2*C+v3 ZB zk<4 ZH Y5 v XE l zi l,max(qw Xg,lo Xg-h zA p zP p,zf cR Xg,hi Xg-h)Yz l>p zr zb as+p-l+1>au){hD=3;F fn;}ev[u*B*C+id]=as-l;fQ*ik=trace+as;as+=p-l+1 ZC hC XA qY(hC+l,0,(p-l+1)*qF(ll zA X*gx=cw+id*K;J qL[]={0,x[1]Zk,x[2][v2],x[3][v3]}zK zk<4 zN X*b2=gx+i*sz YU v Za){fill(XO z5!h)b2 Zn ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aK Zd Zg!=u-(i==1)){fill(XO);qa;}J ll zi l,jL Zd Zg),rr zP p,b5 Zd Zg)Zj ll>rr){fill(XO);qa;}fill(b2+l,b2+ll,fn);fill(b2+rr Zo b2+p Zo fn);J y=qL XE X f Zr c zo c<i zd c)f+=c6(c,v[c],y);X d1=i==1?0:w[qL[1]]Zf,d2=i==2?0:w[qL[2]]Zf,d3=i==3?0:w[qL[3]]Zf;X*gF=gx-dn Za*K;J k0=ll;for(;k0<rr;k0+=2 zs k=k0;D2 e0=load(gF+k)+load(a Zf+k),e1=load(gF+sz+k)+d1,e2=load(gF+2*sz+k)+d2,e3=load(gF+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b2+k,e+load(z Zf+k)+f);store(hC+k,gf(hC+k)|(t<<(i*2))zl za k=k0;k<=rr Yk){
X e0=gF Zg+a Zf Zg,e1=gF[sz+k]+d1,e2=gF[2*sz+k]+d2,e3=gF[3*sz+k]+d3;X p0 zi e0,e1),p1 zi e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zA b2 Zg zi p0,p1)+z Zf Zg+f;hC Zg|=t<<(i*2 zl}gx[l]=h?fn:0.;ik Zn=hC[l]zK k=l ZV k<=p Yk){X e0=gx X2,e1=gx[sz+YO]+b[qL[1]]Zg,e2=gx[2*sz+YO]+b[qL[2]]Zg,e3=gx[3*sz+YO]+b[qL[3]]Zg;X p0 zi e0,e1),p1 zi e2,e3);ik[k-l]=hC Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zA gx Zg zi p0,p1 zl++used;aK[v2][v3]=u;jL[v2][v3]=l;b5[v2][v3]=p zu X ah=fn;J h=ZG ZL 4 ZH)zb cw[(Yq)*sz-1]>ah)ah=cw[(Yq)*sz-1],h=i zF h<0){hD=4;F fn;}ZL 4 ZH)v Xo d XE out=qq zK t=n;t;--t zs where=ev[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 474 "KelpBarge-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zi 1,Yo g),js=ZI g-Yo g-co*(ZI c-Yo c)-g*zw(ZI e-Yo e);F js zu qd hN{J cn=8,dJ,eO,all;X bW,el Yw iH(zs cI[4],c ze Z1 ah.Xm,j ze for(;j<c zd j zs z=cI X5 aL Yb Zc||V Yb.r<=Xq zC}zb j==c zM c==4 zg cI[c++]=x zu zy}qt fB(zB X qw=zh zF qw+.01>=qp||!iH())F;qq=ah;zJ eP::gv(Y))F;J as zo ZL eP::q ZH)as*=eP::qv Za ZV J ei=as<(qp-qw)*25.e6?n:zf n,cn);J dI ze ZL 20&&dI<2 Ye+.005<qp zN ab out;X bt=bo(ei,out,qp-.003 z5 hD)ql zd dJ;all+=ei==n Zj bt>1.e-8&&ZI c<=B&&out Zx>ag Zq){X a9=ag;qq=out;qR()zd eO;dI ze el YZ(Q+100000.*(n-1)ZZ{zb ei==n zC ei zP n,ei*2)zd dI zu bW=zh-qw zu qd bT{qT Bits=ZA;X qg(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bv-zw r;}qf fK(ab&p){Bits used;Z1 p.Xm zF x<1||x>n||used Zc||Xq>i||Xl<i||(XL&~used).any()zg used zS x zl F p.c<=B;}}qd b7{qA J M=10,T=ZU M YX i0{J a,b,o,p,qw,l,r;}YX bY{ll c;J g,r,cA;}YX hS{J cA,v;}YX hH{J m zR L[M],R[M],bk[M],dq[M];i0 q[M];aQ bt[M][M]ZC a6,es[M][M];J dk,dm,jd[M+1]ZC O[T],P[T],ci[T],hT;J b3[M],qu[M+1];};J hm,cf,f5,iM,cQ,fL,hX;X aD,df Yw iG(hH&d,Z8 Z4 aW,J qP){Yp m=d.m=aW.qv Zi m<2||m>M Yj bb Xf qz Xf ft XM eh Xu fill(bb,bb+N,-1);ZL m zN J t=aW Xr t<1||t+qP-1>n||(i&&aW Xj+qP>t)zg X3 Zh,y=Zp[t+qP-1];bb XB bb Zf YC d.q Xo{x,y,Xz+(qP>1?Xe o:0),Xx+(qP>1?Xe p:0),t,max(Xq,Xe l-qP+1),zf Xl,Xe r-qP+1)};d.dq Xo i&&aW Xj+qP==t;}
ZR zs z=Zp Zd;qz Yb=j Yw fixed=bb Yb<0;ft Zd=ft Xn+(fixed?V Yb.o:0);eh Zd=eh Xn+(fixed?V Yb.p:0);}d.a6=a.c;d.dk=a.g;d.dm=a.e;d.hT Zr x ze x<m zd x){ZO u=d.q Zc;J l=u.l,r=u.r,hA Zr z zo z zc z)zb bb Yb<0){zb ca[u.a]Yb||ca[u.b]Yb)l zi l,qz Yb+1)Zj aL[u.a]Yb||aL[u.b]Yb)r zP r,qz Yb-qP);}Z9 bb Yb!=x&&(ca[u.a]Yb||ca[u.b]Yb))hA|=ZU bb Yb;d.bk XB hA;d.L XB l;d.R XB r;d.hT+=u.p ZB k ze k<m Yk){Yp t=aW Zg;d.es Zg XB zX ft[t-1])*u.p+zX eh[n]-eh[t+qP-1])*u.o;Xt={0,0};zJ d.dq Zg)Xt=Xt+E[Zp[t-1]][u.a]Zj k+1==m||!d.dq[k+1])Xt=Xt+E[u.b][Zp[t+qP]]Zj l<=t&&t<=r)d.b3 Zg|=ZU x;}d.a6-=d.es Zc Zc;d.dk-=d.bt Zc Zc.g;d.dm-=d.bt Zc Zc.e Zj d.dq Zc){qe e=E[d.q[x-1].b][u.a];d.dk-=e.g;d.dm-=e.e;}ZW ze y<x zd y)d.a6-=zX d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.ci Zn ze Yp gL=(ZU m)-1 ZB qu zo qu<=gL zd qu){zm zj(qr)qu),k=qu^(ZU x);ZO u=d.q Zc;d.O[qu]=d.O Zg+u.o;d.P[qu]=d.P Zg+u.p;d.ci[qu]=d.ci Zg ZB v=k;v;v&=v-1){Zs y=d.q[zj(qr)v)];d.ci[qu]+=zf zX u.o)*y.p,zX y.o)*u.p zl}F d.a6>=0&&d.dk>=0&&d.dm Z5}qf cD(qb bY&a,qb bY&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf du(ZX bY>&v,bY a,J au){for(Zs b:v)zb cD(b,a)z1 cQ;F Y;}size_t n ze for(Zs b:v)zJ cD(a,b))v[n++]=b;v.resize(n)Zj au>0&&n>=size_t(au)){qe key=[](qb bY&q)->X{F.000015*q.g-zw q.r-q.c*bv;}Z7 it=min_element(v zz v zT[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)z1 hX;F Y;}*it=v.back zn v.pop_back()zd hX;}zy}
qf bo(YH Z8 Z4 aW,X qp,J au,J qP=2){qb X qw=zh zF qp-qw<.003 zg hH d{}YU iG(d,a,aW,qP))F Y zd hm;Yp m=d.m,gL=(ZU m)ZG ZX ZX bY>>h((ZU m)*m);ZX hS>a4{{0,-1}};a4.reserve(4096);X qW=a Zx,ah=qW;J bO ze bY cO{}Z7 push Zy(J qu,J x,bY q){zb qu==gL){X cH=bT::qg(q.c,q.g,q.r z5 cH<=ah Zq)F;ah=cH;bO=a4.qv zn a4.qh({q.cA,x});cO=q;}qy{ZO hY=h[qu*m+x]YU du(hY,q,au))F;a4.qh({q.cA,x});q.cA=J(a4 zp)ZG hY.qh(q);}}ZC c7[M][M+1]zZ zE<m zL{c7 Zd[m]=Z2 55 zK k=m ZG k Z5--k)c7 Zd Zg=(d.b3 Zg&(ZU j))?zf d.es Zg Zd,c7 Zd[k+1]):c7 Zd[k+1];}qe ff Zy(J qu,J k,J y,J x,J rem,bY v){qe e=Xt zF k&&d.dq Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.es Zg Zc+d.O[qu]*d.q Zc.p;v.g+=e.g;v.r+=e.e ZC lower=d.ci[rem]+(d.O[qu]+d.q Zc.o)*d.P[rem]ZB d0=rem;d0;d0&=d0-1){lower+=c7[zj(qr)d0)][k+1]zF v.c+lower>B)F;}zb v.c+lower<=B z1 iM;push(gL^rem,x,v zl}ZB x ze x<m zd x)zb(d.b3 Zn&(ZU x))&&!d.bk Zc)ff(0,0,0,x,gL^(ZU x),{d.a6,d.dk,d.dm,0})Yw fM=qo ZB qu zo qu<gL zd qu){zb zh>=qp||a4 zp>195000){fM=Y;ql;}J qV=d.b3[zt(qr)qu)]&~qu,k=zt(qr)qu z5!qV zr++f5 Z6 qV;i;i&=ZF){zm zj(qr)i z5 d.bk Zc&~qu zr Yp rem=gL^(qu|(ZU x zA za b=qu;b;b&=b-1){J y=zj(qr)b);for(qe v:h[qu*m+y])ff(qu,k,y,x,rem,v);}}}cf+=fM;aD+=zh-qw;zJ bO zg out=a Z6 m XN zJ bO zg qb qe z=a4[bO];qb qe q=d.q[z.v];ZI a[aW Za]=Y9 zF qP>1)ZI a[aW Za+1]=q.b;bO=z.cA;}ZI qH Zi bO||ZI c!=cO.c||ZI g!=cO.g||ZI e!=cO.r||!bT::fK(out)zg++fL;df zi df,ah-qW);zy}}qd eu{
qA J gR=11 YX hE{J to;float aq;}YX gM{J n;J a[9];X v;}YX dT{zV at;X aq;};J dZ,eI,fe,g1,ga,fI,fS;X aD,df;X qg(X G,ll c6,qb aQ&e){F e.g-G*(bv*c6+zw e.e zl ZX dT>dz(Z8 J cg,X ax){qb X G zi 1,a.g),jf=cg==0?.88:cg==1?.23:1.41;J P XM O Xu za k zo k zc k){X3 Zg;P Zg=P X2+Xx;O Zg=O X2+Xz;}ZX pair<float,J>>qU;array<ZX hE>,N>dU Z7 bC Zy(YA j){qb X3 Za,y=Zp Zd ZC o=O Xn,p=P[n]-P Zd Zj i<j)o-=Xz;qy p-=Xx ZC gS=zX O Xj)*Xx+zX P[n]-P Za)*Xz;F o*Xx+p*Xz-gS;};z4 zJ(i&7)Ye YI qb X3 XE qb qe a9=E[Zp Xj]Zc+E Zc[Zp[Yq]];ZX hE>v;zI=Xq;j<=Xl zL zb abs(i-j)>1){Yp l=Zp Xn,r=Zp[j+1],y=Zp Zd;qb qf a0=l&&aL Zc[l],b0=r&&XL[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qe e=E[l]Zc+E Zc[r]-a9;X aq=qg(G,bC(i,j),e)+(1-jf)*G*bv*bC(i,j)-14500.*(a0+b0);aq+=cg==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zv aq>-45000.)v.qh({j,float(aq)});}qe cM=[](qe a,qe b){F a.aq>b.aq;}Zj v zp>gR){qG(v zz v X0 gR,v zT cM);v.resize(gR zl zJ v zW){sort(v zz v zT cM);qU Z3(-v Zn.aq,i);dU Xo qO(v zl}J fi zP 27,J(qU zp Zv J(qU zp)>fi)qG(qU zz qU X0 fi,qU.qp(zA qU.resize(fi);sort(qU zz qU.qp(zA ZX dT>out,a9 Z7 du Zy(qb gM&b,X cH){zV at(Yg,Yg+b.n);sort(at zz at.qp(zA cH+=480.*b.n;for(ZO u:a9)zb u.at==at){u.aq zi u.aq,cH);F;}a9.qh({qO(at),cH});}Z7 cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qU)zb zh<ax){ZX gM>bi{{1,{u},0.}},qm;float ju=-95000.f;
za d zo d<=7&&!bi zW Ye<ax zd d){qm ZD for(Zs b:bi)for(qe[j,aq]:dU[Yg[d-1]]){zb j==u&&d>=3 z1 g1;du(b,b.v+aq);qa;}zb d>=7||find(Yg,Yg+d,j)!=Yg+d||b.v+aq<ju zr gM v=b;v.a Yu=j;v.n=d ZV v.v+=aq;qm.qh(v)zd fe;}zb qm zp>11){qG(qm zz qm X0 11,qm zT cmp);qm.resize(11 zl bi.swap(qm);}}qe qz=[](Zs a,Zs b){F a.aq>b.aq;};sort(a9 zz a9 zT qz);Yp b5=min<J>(17,a9 zp);ga+=a9.qv zn ZL b5 zN zb zh YI zb i<8)ZI qh(a9 Za);zI=i ZV j<b5 zL{zV v;set_union(a9 Za.at zz a9 Za.at zT a9 Zd.at zz a9 Zd.at zT back_inserter(v Zv v zp<5||v zp>b7::M||v==a9 Za.at||v==a9 Zd.at zr qf dup=Y;for(Zs z:out)zb z.at==v){dup ZK ql;}zJ dup)ZI qh({qO(v),.56*(a9 Za.aq+a9 Zd.aq)+2500.})Zj out zp>=27 zC}zb out zp>=27 zC}sort(out zz out zT qz);F out;}qf fB(YH Z8 J cg,zB qb X qw=zh zF n<31||qp-qw<.025 zg++dZ Z7 a7=dz(a,cg,zf qp-.010,qw+.047 Zv a7 zW)F Y zd eI;ab ah=a Yw good=Y;J k ze for(ZO[v,r]:a7){zb zh+.004>=qp||k>=10)ql Yk zd fI;ab p zF b7::bo(p,a,v,zf qp,zh+.018),19,1)&&p Zx>ah Zx Zq){ah=p;good=qo zd fS;}}aD+=zh-qw;zJ good zg out=ah;df zi df,ah Zx-a ZM(zA zy}}qd b8{qA J iT=6 YX cx{J i zR j zR k zR e8 zR e9 Y6 ai ze aQ g{};X qz=-1e90;}YX iW{cx a[iT];J n ze};J io,cf,gt,iK,dL,fq,df,c9;Zz fI,cF,rej;X bt,aD;qt qB(iW&b,cx x){J k zP b.n,iT-1 z5 b.n==iT&&x.qz<=Yg Zg.qz)F Yi(k&&x.qz>Yg X2.qz)Yg Zg=Yg X2,--k;Yg Zg=x;b.n zP iT,b.n+1);}
aQ qV(Z8 YA j){F E[Zp Xj][Zp Zd]-E[Zp Xj][Zp Za];}aQ qS(Z8 YA j,J w){F E[Zp[j+w-1]][Zp[i+w]]-E[Zp[i+w-1]][Zp[i+w]];}cx fY(Z8 qb ll*O,qb ll*P,YA j,J w){ll q=O[i+w-1]-O Xj,r=O[j+w-1]-O Xn,p=P[i+w-1]-P Xj,s=P[j+w-1]-P Xn ZC c6=(r-q)*(P Xn-P[i+w-1])+(p-s)*(O Xn-O[i+w-1])+r*p-q*s;aQ e=qV(a YY j)+qS(a YY j,w)+qV(a,j,i)+qS(a,j YY w);F{i,j,w,J(r-q),J(s-p),c6,e};}qf f0(cx a,cx b){zH:{a.i,a.j})zI:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zy F Y;}pair<ll,aQ>ig(Z8 cx x,cx y){ll c=x.ai+y.ai;aQ e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z7 h3 Zy(J a0,J a1,J b0,J b1){F E[Zp[a1]][Zp[b1]]-E[Zp[a1]][Zp[b0]]-E[Zp[a0]][Zp[b1]]+E[Zp[a0]][Zp[b0]];}ZB p ze p<2 zd p)za q ze q<2 zd q){Yp i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.e8)*y.e9 Zj i+x.k==j)e=e+h3(i+x.YO,L[p^1]+x.YO,j,R[q^1]);}qy{c+=zX sign*y.e8)*x.e9 Zj j+y.k==i)e=e+h3(j+y.YO,R[q^1]+y.YO YY L[p^1]);}}F{c,e};}X aq(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bv-zw r;}qf fB(YH Z8 X ax){zb n<24||zh+.009>=ax zg++io;qb X t=zh,gJ=t+.70*(ax-t),dH zi 1,a.g),hB=zw dH,pay=dH*bv Z7 L=Yf>>(),R=Yf>>zn ll O Ze{},P Ze{};z4 O Xo O Xj+V[Zp Za].o;P Xo P Xj+V[Zp Za].p;}qe aF Zy(aQ e){F e.g-hB*e.e;}ZB w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gJ zr J l Xf r XA ZA ed Xf di Ze ZB zk+w-1 zc zx Xp zo r Xo n-w ZV zE<w zL{X3[i+j];Xp zi Xp,Xq-j);r Za zP r Za,Xl-j);
ed Za zS x);di Za|=XL;}}za zk+w*2 zc zx zb(i&7)==0 Ye>=gJ zC J z=w>=5?1:0;zI zi i+w Zo Xp);j<=r Za zL{zb i<XH||i>r Zd||(di Zd&ed Za).any()zr++fI;cx q=fY(a,O,P YY j,w);X v=aF(q.g)-pay*q.ai;Y8(qV(a YY j zA qB((*L)Za Yb,q);Y8(qV(a,j,i zA qB((*L)Zd Yb,q);Y8(qS(a YY j,w zA qB((*R)[i+w-1]Yb,q);Y8(qS(a,j YY w zA qB((*R)[j+w-1]Yb,q);}}}X a9=a Zx,ah=a9 Zq Yw fL=Y ZB k zo k<n Yk){zb(k&7)==0 Ye+.0007 YI for(ZO a0:(*R)Zg)for(ZO a1:(*L)[k+1])ZL a0.n ZH)zE<a1.n zL{cx x=a0.Xm,y=a1.XP Zj f0(x,y)zr++cF Z7[c6,e]=ig(a,x,y);qb ll c=a.c+c6 Zj c>B zr qb qf m0=a.c+x.ai>B||aq(a.c+x.ai,a.g+x.g.g,a.e+x.g.e)<a9 Zq;qb qf m1=a.c+y.ai>B||aq(a.c+y.ai,a.g+y.g.g,a.e+y.g.e)<a9 Zq;zJ m0&&!m1 zr qb X v=aq(c,a.g+e.g,a.e+e.e z5 v<=ah zr ab q=a Z7 iJ Zy(cx z){ZL z.k ZH)swap(Y9[z.i+i],Y9[z.j+i]zl;iJ(x);iJ(y);XS g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c z1 rej;qa;}ZA aJ Yw bM ZK Z1 Y9 Xr Xq>i||Xl<i||(XL&~aJ).any()){bM=Y;ql;}aJ zS x);}zJ bM zr Yp width zi x.k,y.k);df zi df,width);c9 zi c9,2*(x.k+y.k zA dL+=m0&&m1;fq+=a.c+x.ai>B||a.c+y.ai>B;ah=v;out=q;fL ZK}}++cf Zj fL z1 gt;bt zi bt,ah-a9 zl aD+=zh-t;F fL;}}

qd ao{qT I=__int128_t YX Z{J l,r,g,e ZC c;}YX hR{Zz he,atomic,bL,as,bM,gX;};qD hR cnt;qD qk jI{qf on;ab a;J bA Xf o Xf p Xf g Xf e Ze ZC c XA}st Yw eq(Z8 zv b){F memcmp(Zp Zo Yg Zo n*qF(J))==0;}qf aN(zv a zs aJ Ze{};Z1 Zp Xr x<1||x>n||aJ Zc||i<Xq||i>Xl zg za v:Xv)zJ aJ Xc zg aJ Zc zo}zy}qf load(zv r zM Yn on&&r.c==Yn a.c&&r.g==Yn a.g&&r.e==Yn a.e&&eq(r,Yn a))zy zb r.c>B||!aN(r)zg Yn on ZK Yn a=r;ZR){zm r.XP;Yn bA XB j;Yn c Zd=Yn c Xn+zX Yn o Xn)*Xx;Yn o Zd=Yn o Xn+Xz;Yn p Zd=Yn p Xn+Xx Z7 z=E[r.a Xn]Zc;Yn g Zd=Yn g Xn+z.g;Yn e Zd=Yn e Xn+z.e;}zy}I t(qb Z&q,J dH){F I(500000)*B*q.g-I(dH)*(I(500000)*q.c+I(B)*q.e zl qf db(zv r,zv b,YH X eM,X ax z1 cnt.he YU load(r)||zh>=ax Yj hi zR qL zR k ze Z v XA qr char aJ Ze{}ZB zk<=n+1 zN zb i<=n Yy Yg Xr y<1||y>n||aJ Zf zg aJ Zf zo hi zi hi,Yn bA Zf z5 hi!=i||r.Xm!=y zr}zb i-qL>1)v[k++]={qL Zo ZF,0,0,0};qL YC}zb k<2 z1 cnt.atomic;F Y;}qf bA=Y ZY k zL{ZO q=v Zd;J l=q.l,R=q.r,oo ze q.c=-(Yn c[R]-Yn c[l-1]-zX Yn o[l-1])*(Yn p[R]-Yn p[l-1]zA q.g=Yn g[l-1]-Yn g[R];q.e=Yn e[l-1]-Yn e[R]Z6 l;i<=R zN zm Yg XE q.c+=zX oo)*Xx;oo+=Xz Z7 e=E[Yg Xj]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[Yg[R]][Yg[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;bA|=t(q,r.g)>0;}
zJ bA z1 cnt.bL;F Y;}J au zP 12,k);cnt.gX+=au<k;X mx zi eM,r ZM(Zv b.c<=B)mx zi mx,b ZM(zA qf iU=Y zK dD ze dD<(k>au?2:1)zd dD zs ix XA iota(ix,ix+k,0 z5 au<k){qe iy Zy(J a){qe w=t(v Yh,dD?b.g:r.g);F dD?-w:w;};sort(ix,ix+k,[&](Xd b){I x=iy(a),y=iy(b);F x!=y?x>y:a<b;}zl zv a=dD?b:r;zv c=dD?r:b ZC c6=a.c;J g=a.g,e=a.e;qr qu zR cb Y0 eg zR ee Y6 ec ze for(qr j zo j<(1u<<au)zL{zJ(j&511)Ye YI J d=zj j);qu^=1u<<d;J sign=((qu>>d&1)^dD)?1:ZG Zs w=v[ix Yu];c6+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.as Zj c6>B||g<=0)qa zd cnt.bM;X val=log(X(g))-c6*bv-zw e zF val>mx Zq){mx=val;cb=qu;ec=c6;eg=g;ee=e YK cb){ab q=a ZY au zL zb cb>>j&1){ZO w=v[XF];copy(c.a+w.l,c.a+w.r Zo Y9+w.l zl XS c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&aN(q)){out=q;iU=qo YK zh YI}F iU;}}

qd aZ{qD J ip Xf jp Xf P Xf O Xf G Xf D Xf cw XA qD ll C Ze YX gO{J t,k,l,r;X qz;};qD J fp,dZ,dh,good,ii,hs,cM,bg,d4,ce,eO;qD ll c9,d6;qD X bW;
#ifndef TRAWL_MODE
#define TRAWL_MODE 2
#endif
qf iw(YH Z8 zv b,J ck,X floor,X ax,J jF=36){zb n<4||a.c>B||a.g<=0||zh+.00008>=ax||ao::eq(a,b)||!ao::aN(a)||!ao::aN(b)zg++fp;X tm=zh,val zi{a Zx,floor,b.c<=B?b Zx:-1.e100});J jE Zr zk<=n Zw{ip[Zp Za]YC jp[Yg Za]YC J y=Zp Za,x=Zp Xj;P Xo P Xj+Xe p;O Xo O Xj+Xe o;C Xo C Xj+zX O Xj)*Xe p;G Xo G Xj+E Xh.g;D Xo D Xj+E Xh.e;}gO cs[N*2];J m ze X iD=1./a.g Z7 aF Zy(ZT){F E Xh.g*iD-zw E Xh.e;}ZB k=2;k<=3;k z2 za t zo t+YO<=n;t++zs l=n,r zR ef ze X qz=0. ZB s=t;s<t+k;s++zs p=ip[Yg[s]];l zP l,p);r zi r,p z5 s+1<t+k&&ip[Yg[s+1]]!=p+1 z1 ef;J j=ip[Yg[s+1]];qz+=aF(Yg[s],Yg[s+1])-.5*(aF(Zp[p],Zp[p+1])+aF(Zp Xn,Zp Zd)zl}zJ ef)qa zd dh;X ja=r-l ZV X ih=1./(1.+.017*ja);cs[m++]={t,k,l,r,qz/(YO)*(.55+.45*ih)+.00010*ih};}J qi zP m,jF);partial_sort(cs,cs+qi,cs+m,[](gO x,gO y){F x.qz!=y.qz?x.qz>y.qz:x.t!=y.t?x.t<y.t:x.k<y.k;})ZB v ze v<qi;v++zM(v&3)==0 Ye+.000035 YI qe h=cs Xc;J t=h.t,k=h.k,l=h.l,r=h.r,bA=l zd dZ Zj ck==1){zH=l;i<=r Zw{X3 Xr jp Zc>=t&&jp Zc<t+k zr Yr x;}J eR zP max(ip[Yg Zh]-l,0),r-l+1-k)zK p=r-k;p>=l+eR;p--)cw[p+k]=cw[p]ZY k Zu cw[l+eR+j]=Yg[t+j];bA=r ZV}Z9 ck==3){z3<=n Zu{zm Yg X5 ip Zc>=l&&ip Zc<=r)Yr x zu qy{Yl Zu{X3 X5 jp Zc<t)Yr x;}zI=t;j<t+k Zu Yr Yg Zd;Yl Zu{X3 X5 jp Zc>=t+k)Yr x YK bA!=r+1 z1 ce;qa;}
J qE=Zp[l-1],so zR dg zR de Y6 ai ze qf ok ZK Yl Zu{zm cw X5 j<Xq||j>Xl){ok=Y;ql;}ai+=zX so)*Xx;so+=Xz;dg+=E[qE]Zc.g;de+=E[qE]Zc.e;qE=x;}zJ ok z1 bg;qa;}++good;dg+=E[qE][Zp[r+1]].g-(G[r]-G[l-1]+E[Zp[r]][Zp[r+1]].g);de+=E[qE][Zp[r+1]].e-(D[r]-D[l-1]+E[Zp[r]][Zp[r+1]].e);ai-=C[r]-C[l-1]-zX O[l-1])*(P[r]-P[l-1]z5 a.c+ai>B||a.g+dg<=0 zr X q=log(X(a.g+dg))-(a.c+ai)*bv-zw(a.e+de z5 q<=val Zq zr ab qm=a;Yl Zu qm.XP=cw Zd;qm.qH()zd d4 Zj qm.c!=a.c+ai||qm.g!=a.g+dg||qm.e!=a.e+de z1 ce;qa;}zJ ao::aN(qm)zM ck!=1)++ce;qa;}qf bQ=Y Z6 l;i+YO<=r Zw zb qm.Xm==Yg Zh){bQ=qo zK eR zo eR<k;eR z2 bQ&=qm.a[i+eR]==Yg[t+eR];ql;}zJ bQ z1 ce;qa;}val=q;out=qm;jE++;ii+=(k==2);hs+=(k==3);d6++;c9+=r-l ZV cM++;}bW+=zh-tm zF jE)eO++;F jE;}}

qd bq{qk iX{ab v;X qg=-1.e100,bW Y0 gB zR aD zR fx zR dQ zR i8 zR bm zR hZ zR qJ ze};qD iX a Yw h2(Zz h,X ph,X target){F!(h&7)&&ph<.9998&&(ph>=.985||a.gB<J(55+1024*ph))&&a.bW<(ph>=.985?.075:.055*(.12+.88*ph))Ye+.0025<target;}qt hl(zv w,J fP,Zz h zM w Zx<=a ZM Zq||w.g<=0)F;ab q=w;XS c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!ao::aN(q))F;a.v=q;a ZM=q ZM zn a.bm=fP;a.hZ=h zd a.dQ;}qt fZ(zv r,zv t,zv m,zB++a.gB;J h=cN Yw fO=(h/32+(h&31)/8+(h&7))&1;qb ab*b=fO?&t:&m zF ao::eq(r,*b))b=fO?&m:&t zF ao::eq(r,*b))F;X st=zh,ax zP qp-.0015,st+zf.0025,.075-a.bW Zv st+.00006>=ax)F zd a.aD;ab p Yw jQ=ao::db(r,*b,p,a ZM,ax z5 jQ)++a.fx Zj a.dQ Ye+.00005<ax&&!ao::eq(a.v,r)&&!ao::eq(a.v,*b)zs ib=a.bm;ab z zd a.qJ zF ao::db(a.v,*b,z,max(r Zx,a ZM),ax)z1 a.fx zd a.i8;hl(z,ib Zo h zl}zb jQ)hl(p,1,h)Zj zh+.00011<ax){ab a2 zF aZ::iw(a2,r,*b,TRAWL_MODE,a ZM,ax)
#ifndef TRAWL_SHELF
)hl(a2,1,h);
#else
){}
#endif
}a.bW+=zh-st;}zv dz(zv r){F a.dQ&&(r.c>B||a ZM>r Zx+1e-13)?a.v:r;}}qt fX(zB zb zh>=qp)F;qq=ah;YL h8 zn b6::init zn ZL 4096 zN cG Xo-log(-log((i+.5)/4096. zA cG[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qw=zh,dw=h7 YE;YF)aO Xk=W Xk[zq[Yq]];J b9 zR b4 Y6 fk zR jC zR iI zR jv zR aK ze X bi=qw Yi(qo){zb(cN&15)==0||aC-aK>=250000){bi=zh;aK=aC;}zb bi>=qp)F;X af=Yx qD qf gK=Y;zJ gK&&af>.38&&n>=39&&qp-bi>.27){gK ZK ab q Zj eu::fB(q,ah,0,zf qp-.084,bi+.164))&&q Zx>ag Zq){qq=q;qR zn YL zE zc j)aO[zq Zd]=W[zq Zd][zq[j+1]];}YB)F;af=Yx}qD qf fs=Y;zJ fs&&af>.60&&n>=31&&qp-bi>.29){fs ZK ab q Yw iU=b8::fB(q,ah,zf qp-.14,bi+.107 zA
#ifndef SEAM_BLOCKS_KEEP
zb iU&&q Zx>ag Zq){qq=q;qR()zd b8::iK;YL ZQ zc k)aO[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
YB)F;af=Yx}dt::fW(af z5 dt::bz&&af>=dt::jk){ab current=qq;X a9=ag;hN::fB(qp);dt::final(qp);qq=ag>a9+1e-12?ah:current;YL YF)aO Xk=W Xk[zq[Yq]];dt::bz ze YB)F;af=(bi-qw)/(qp-qw zl eU r{};r.ad=aV(n+1);J jB=(eA&2)?aV(gr):3 ZY jB zd j zs d=aV(n+1)Z7 w=[](J k){F W[zq Zg][zq[k+1]];}zF w(d)<w(r.ad))r.ad=d;}++cN;J lo=n,hi Y0 bm=(eA&2)?jb+aV(h1):4+aV(14);cK a4[64];zY hF dy;copy_n(zY iv,2,zY bB)Z7 cS Zy(J e){zm zq[e],y=zq[e+1];J*p=&W Xh;dy.c8(*p,-zY S*(1+zY bi)zl;X T=(eA&1)?dw:aa*(h7*(1.-af)+.006*af);ab g8,hb=qq;X ha=qq Zx,hh=ag;X ea=-1e100;J aR ze av::fR ae{};Y3 hK wait{},el{}Yw bJ=Y,dX=Y,jP=Y,et=Y,contains=Y Yw c2=Y,bF=Y zK k ze k<bm Yk){r.beta=(k+1==bm)?0.:iS+fJ()*(iR-iS);r.eL=aa*jh*(1.-jt*af)*fJ zn r.d5=Yo g*bv;zY bi=k;r.cY(wait,k+2<bm,k);r.scan Zi k&&bx&&a4 X2.b==a4 X2.c&&zY bB Zn&&aV(100)<dO){qe p=&a4 X2 Zj bx>1){bC<1>(r,p);bC<-1>(r,p ZZ zb Ya 1)bC<1>(r,p);qy bC<-1>(r,p Yz aV(100)<eE&&((Ya 1)?bC<1>(r):bC<-1>(r)))++ey zF k)hQ::jq(r.ad,r.ap)Zj ae.bM){qT qd av zd gb;X cP=ae.aD+max(0.,r.ap)Yw back=cP+dG YE<ae.fO+hQ::hW(ae.bw z5 ck==2)back=back&&k<=2 Zj ck==3)back=back&&af>.42 zF back){++gh;ae.reverse(dy);wait=el;bJ=jP;dX=et;--k;c2 ZK r.qO=ae.other;r.qm=ae.bw;r.ap=ae.fO;r.qJ=-1.e100 zd ae.qi;}ae.bM=Y;}zb r.ap<-1e10 zC X qC=qq ZM zn J gc=dy.used;zY bi=k;el=wait;jP=bJ;et=dX;bJ|=dX;cK q=r.qO;a4 Zg=q;q.g3 zn
cS(Y9);cS(q.b);cS(q.d z5 q.b!=q.c)cS(q.c);lo zP lo,Y9);hi zi hi,q.d);q.apply()zd ep Z7 c0 Zy(J i zs&w=W Xk[zq[Yq]];dy.dK(w);aO Xk=w;};c0(Y9);c0(q.d);c0(Y9+q.d-q.c z5 q.b!=q.c)c0(Y9+q.d-q.b);qR zn r.ad=r.qm Zj(Y3 ck&1)&&k+1<bm)dX=wait.apply(q,r.ad);X val=qq ZM zn b6::sample(r.ad,val)Zj val>ea){g8=qq;ea=val;aR=k ZV bF=c2;contains=bJ zF c2)++av::fL;}zb av::ck&&ae.qi<av::f8&&r.ap-r.qJ<av::hn YE&&k+1<bm){X aD=(val-qC)*ar zF aD<r.qJ-av::gs YE){ae.ba=q;ae.other=r.br;ae.qW=gc;ae.aD=aD;ae.bw=r.aG;ae.fO=r.qJ-av::h5*r.eL*3.;ae.bM=qo YK(ep&63)==0||aC-aK>=250000){bi=zh;aK=aC zF bi>=qp zC}zb eA&4){X dj=(val-ha)*ar-zf 0,W[zq[r.ad]][zq[r.ad+1]])Zj(Y3 ck&4)&&k+1<bm)dj+=wait.hg Zi dj<-(i6 YE+ew*T)&&!ae.bM)ql zu qf wv=aR&&bq::h2(cN,af,qp);qD ab cv zF wv)cv=qq;dy.iQ Zi b6::qi)b6::cR(b6::qi>=bm)zd b4 Zj aR&&ea>ha+T/ar*g9[Ya 65535]){qq=g8 zF ea!=ha z1 b9;jC+=aR;}qy++jv Zj ag>hh z1 fk zF contains)++Y3 gg zF bF)++av::eB zu qy{++iI;qq=hb;}zb(eA&1)&&b4>=f3){X target=jg*pow(1.-af,f2)+eK;dw=qX(dw*exp(eo*(target-X(b9)/b4)),.004 YE,jA YE);b9=b4 ze}zb(eA&8)&&qq Zx<ag-24.*T/ar){qq=ah;lo ze hi=n;}zb hi>lo zM(hi-lo)*12>n)YL qy bG(lo Zo hi)Z6 lo;i<=hi ZH)aO Xk=W Xk[zq[Yq]];}b6::sync Zi wv)bq::fZ(ah,cv,g8,qp zl}qd iY{qT qd dt;J cC Xf dY Xf em Xf first Ze Xf ht[gN*8]ZC cX Xf dJ,as,e5,iP;bN by Ze YX hP{ll qg;U qN;J aU,k;}aj[gN*2];J g0(J t,qb bN&an zs d=t ZG
for(;;zs b=first Zh Yu,ct ze ZL 8 ZH)ct+=__builtin_popcountll(an.Xm&by Zm.Xm);J qi=t-1-(b-em Zm)+ct zF qi==em Zm)F b zF qi<0||qi>=d)F 0;d=qi zu qf bo(X qp,J au,qf az,ll bh z1 dJ;aY*aw=GA,*qm=GB;aY&bH=aw Zn;bH zZ J qz Xf l Xf o Xf p Xf freq Xu z4 cC Za YC o Xo az?Xi p:Xi o;p Xo az?Xi o:Xi p;}sort(cC Zo cC+n Zo[&](ZT){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zD zc zx cnt Za ze bk Za zZ qI Za zZ by Za zZ}U bp zR cq=479811351 ZC eb=dR;op Zn ze Z1 cC XE qz Zc YC dY Xo az?YN Xq:Xl;l Xo az?YN Xl:Xq;++freq[dY Za];qI[Xp]zS i);by[dY Za]zS i z5!(i&31))bH.aX[i/32]=bp;op Xo(U(p Zc)<<32)+o Zc;eb+=zX J(bp))*p Zc;bp+=op XE cq^=cq<<13;cq^=cq>>7;cq^=cq<<17;bX Xo cq;bH Y4 zS i);bH.qN^=bX XE}Z1 cC XE cX Za ze z3<i zd j Yy cC X5 dY Za<=XH||(az?ca Xh:aL Xh))cX Za+=o Zc*p Zf-o Zf*p Zc;}eb+=cX XE Zs qE=az?XY:Xv Zj qE zW)bH.aP zS i)Y7 qE){J j=qz Zf YU bk Za.bQ(j)){bk Za zS j);gk Zd[cnt Zd++]=i zu freq Za+=freq Xj;em Xo i-freq Za ZY 8 zL{qI Za.XP|=qI Xj.XP;by Za.XP|=by Xj.XP YK eb>bh zg za t=n;t;--t)za d ze d zc d)first Zh Yu=em Zh<=d?t:first[t+1]Yu;ZE)XJ(i<=n?op Za:0 zl J qi=1,sz=8 Yi(sz<8*au)sz*=2;aI Zn.dc=eb zK zU zM zO J eQ Y6 ds=bh;qY(ht,0,sz*qF(J zA qe gC Zy(z1 iP;qG(aj,aj+au,aj+eQ,[](qb hP&a,qb hP&b){F a ZM==b ZM?a.qN<b.qN:a ZM<b ZM;});ds=aj[au]ZM;eQ=au;qY(ht,0,sz*qF(J zA
zE<eQ zd j zs u=aj Zd.qN&(sz-1)Yi(X4)u=(u+1)&(sz-1);X4=j+1 zu zK g ze g<qi zd g){zJ(g&63)&&zO ZO z=aw[g];J b=g0(t,z Y4)zd as;ZL 8 zN U qu=z.aP.Xm&qI Zh.Xm&by Zm.Xm Yi(qu zs k=i YS(qu);qu&=qu-1 zd e5;U a=qC(z,k)ZC a2=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32)-cX Zg ZC v=aI[g].dc+a2 zF v>ds zr U qN=z.qN^bX Zg;J u=qN&(sz-1)Yi(X4){ZO a9=aj[X4-1]zF a9.qN==qN){bN x=z Y4,y=aw[a9.aU]Y4;x.g2(k);y.g2(a9.k);zJ memcmp(&x,&y,qF x)zC}u=(u+1)&(sz-1 zl zJ X4){X4=++eQ;aj[eQ-1]={v,qN,g,k};}Z9 v<aj[X4-1]ZM)aj[X4-1]={v,qN,g,k}zF eQ==au*2)gC(zl}}zJ eQ zg zb eQ>au)gC zn qi=eQ ZY eQ zL{qe u=aj Zd;J k=u.k;cF Zh Zd=(u.aU<<9)|k;aI Zd.dc=u ZM;ZO y=qm Zd;y=aw[u.aU];y.qN=u.qN;y Y4.g2(k);y.aP.g2(k)zK d ze d<cnt Zg zd d){J v=gk Zg Yu YU y Y4.aT(bk Xc))y.aP zS v zl za d=(k>>5)ZV d<=n/32 zd d)y.aX Yu-=op Zg;}swap(aw,qm zl ab q=qq Z6 n,h ze i;--i zs z=cF Za ZS;Y9[az?YN i:i]=cC[z&511];h=z>>9;}XS c!=aI Zn.dc||q.c>bh zg qf aJ Xu Z1 Y9 Za YU x||x>n||aJ Zc||Xq>i||Xl<i zg ZW:Xv)zJ aJ Zf zg aJ Zc ZK}qq=q;qR zn zy}qt find(zB za au:{128,1024,4096})za r ze r<2 zd r){zb ak||zh>=qp)F;bo(qp,au,r,au==128?am.c:B zl}}qd i1{qT qd dt Yw il(Z4 p,J*qC,J*bV,X qp,ab&res){qA J Q=11;J n0=p zp,q zR l[Q]Yv a[Q]Xf o[Q]XM cy XM aB XM da Ze[Q]zZ U bS[Q],hf zo{qT qd eP zK zk<=n0 Zw{a3 Xo hz Xo bP Za ze zI=i ZV j<=n0 Zu zb aL[Yt[p Xj]][Yt[p Xn]])target Za[bP Za++]=j;}
zH=n0;i;--i)++aK,cL(i)zK zk<=n0 Zw zb a3 Za)hz[a3 Za]=i ZB zk<=n0 Zw zJ a3 Za zM q==Q zg zI YC j;j=hz Zd Yy Yt[p Xn];o[q][l[q]+1]=o[q][l[q]]+Xe o;a[q][l[q]++]=y;}q++zu J first XM eb Xf qU Ze zK k ze k<n0;k z2{zb k)cy Zg=cy X2+(p Zg!=p X2+1 z5 k&&cy Zg!=cy X2)first[cy Zg]=k;aB[cy Zg]=k;zm Yt[p Zg];eb Zc ze qU XB n0 ZG qn(eb Zc<n0&&!cc[eb Zc].bQ(x))eb Zc++Yi(qU Zc>=0&&!cc[qU Zc].bQ(x))qU Zc--;}zb q<2 Yj m=cy[n0-1],D zR eR[Q][Q];XG{bS Xo hf zF hf>(~U(0))/(Xp+1)zg hf*=Xp ZV zE<i Zu eR Xg=D,D+=(Xp+1)*(XH+1)ZB k:p)ZW ze y<Xp;y z2 zb ca[Yt Zg][Xm Zf])da[Yt Zg]Xo y ZV}qb ll fN=Z2 60 Zj zX D)*(m+1)>1300000||m>12||zX n0+1)*D>4500000 Yj qW[Q],qP ze XG qW Xo qP,qP+=Xp ZV XC d((m+1)*D),f((m+1)*D),ai(m*qP*q),mu(ai zp)ZC hp Xu qe bA Zy(J b,YA s,J j){F((b*qP+qW Za+s)*q+j zl Z7 dn Zy(J k,YA s,J j,J t Yy Xm[s];ZO x=V Zf Yw fail=da Zf Zd>t||max({s+t,eb Zf,first[cy Zg]})>zf{s+t+n0-Xp-XH,qU Zf,k});F 4000000000LL*fail+zX o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zX bV Zg)*x.o;}zK b ze b<m;b z2{J v=aB Zm;J gp=bV Xc-bV[v+1],go=qC[v+1]-qC Xc;XG{ll x Zr z zo z<=Xp;z z2{ZO u=V[Xm[z-1]];x+=zX gp)*u.o-zX go)*u.p XQ)ai[bA(b YY z,j)]=-x zu}J bz=m?20:0 ZB it ze it<=bz;it z2{fill(d zz d zT fN);fill(f zz f zT fN);fill(mu zz mu zT fN)ZB zk<q Zw zE<i;j++zs w=XH Zo h=eR Xg;d[h+D*m+Xp*w+XH]=f ZS ze
za b=m;b Z5 b--)za s=Xp;s Z5 s--)za t=XH;t Z5 t--zs r=h+D*b+s*w+t,k=aB Zm ZC&v=d[r]Zj b<m)v=d[r+D]+ai[bA XD]+ai[bA(b,j,t,i)]zF s<Xp)v zP v,d[r+w]+dn(Xw)v zP v,d[r+1]+dn(k,j,t YY s)Yz it<bz)za b ze b<m;b z2 ZN Xp;s z2 za t ze t<=XH;t z2{J r=h+D*b+s*w+t,k=aB Zm,u=bA XD,v=bA(b,j,t,i z5 s<Xp)f[r+w]zP f[r+w],f[r]+dn(Xw)f[r+1]zP f[r+1],f[r]+dn(k,j,t YY s zA ll z=f[r]+ai Zk+ai Xc;f[r+D]zP f[r+D],z);z+=d[r+D]-d ZS;mu Zk zP mu Zk,z);mu Xc zP mu Xc,z Yz zO}za b=m ZG b Z5 b--zs dE=aB Zm ZV XC u(qP),cB((q+1)*(dE+1),fN),ho(cB);XG ZN Xp;s z2{zE<q Zu zb j!=i)u[qW Za+s]-=ai[bA XD];}J W=dE ZV cB Zn=ho[q*W]Zr k ze k<q;k z2 ZW ze y<=dE;y++zs a=k*W+y,z=(q-k)*W+y zF cB Yh!=fN)ZN zf l Zg,dE-y);s z2 cB[a+W+s]zP cB[a+W+s],cB Yh+u[qW Zg+s]z5 ho Yb!=fN)ZN zf l[q-1-k],dE-y);s z2 ho[z-W+s]zP ho[z-W+s],ho Yb+u[qW[q-1-k]+s]zl hp Zm=hp[b+1]+cB[q*W+dE]zF it==bz zr XG ZN Xp;s z2{ll h=fN ZB v ze v+s<=dE;v z2 zb cB[i*W+v]!=fN&&ho[(Yq)*W+dE-s-v]!=fN)h zP h,cB[i*W+v]+ho[(Yq)*W+dE-s-v]z5 h==fN zr ll hw=h+u[qW Za+s]-cB[q*W+dE]XQ)hw+=mu[bA XD]XQ){J k=bA XD ZC z=(hw/q-mu Zg)/(m+1);ai Zg+=z zF abs(ai Zg)>(Z2 45)zg}}}}XC().swap(f);XC().swap(d);XC i3((n0+1)*D)zK zk<q Zw zE<i Zu{J w=XH Zo h=eR Xg zK k=n0 ZG k Z5 k--zs b=cy Zg,jj=aB Zm==k&&b<m;
za s=Xp;s Z5 s--)za t=XH;t Z5 t--zs r=h+D*k+s*w+t Z7 get Zy(ZT){F i3[D*(k+1)+h+x*w+y]+(jj?ai[bA(b YY x,j)]+ai[bA(b,j,y,i)]:0LL zl ZC z=get(s,t)Zj k==s+t+n0-Xp-XH)z+=4000000000000LL Zj s<Xp&&cc Zg.bQ(Xm[s])&&da[Xm[s]]Zd<=t)z zP z,get(s Zo t)+dn(Xw&&cc Zg.bQ(XP Zh)&&da[XP Zh]Za<=s)z zP z,get(s,t+1)+dn(k,j,t YY s zA i3[r]=z YK zO}qk bY{ll aD;U key;J qL,aU;};ZX bY>b2={{0,0,0,-1}};J ht zP n0+2,19);zV index(ZU ht);ZX pair<ll,J>>cT={{0,0}};J eQ ze qn(!cT zW){pop_heap(cT zz cT.qp(zA qe[f,g]=cT.back zn cT.pop_back Zi b2[g].qL<0 zr b2[g].qL=~b2[g].qL YU(++eQ&255)&&zO bY qq=b2[g];J x[Q],k zR dH ze XG x Xo Yo key/bS Za%(Xp+1),k+=x Za,dH+=o Za[x Za]zF k==n0){res=am Yi(k)res.a[p[--k]]=~b2[g].qL,g=b2[g].aU;zy}XG zb x Za<Xp){J y=Xm[x Za]YU cc Zg.bQ(y)zr qf ok ZK zE<q Zu zb x Zd<da Zf Zd)ok=Y;zJ ok zr U key=Yo key+bS XE J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yi(XT&&b2[XT].key!=key)h=(h+1)&((ZU ht)-1)ZC c6=Yo aD+zX dH+qC Zg)*Xe p+zX bV Zg)*Xe o YU XT zM b2 zp>=200000){F Y;}XT=b2.qv zn b2.qh({Z2 60,key,0,0}zl J id=XT;ZO u=b2[id]zF u.qL<0||u.aD<=c6 zr u={c6,key,y,g};J z0=k+1==n0?m:cy[k+1],h0=D*(k+1)ZC h9=c6*(q-1)+hp[z0]zd x Za ZB z zo z<q;z z2 zE<z Zu h9+=i3[h0+eR Yb Zd+x Yb*(XH+1)+x Zd];--x Za Zj cT zp>=450000 zg cT Z3(-h9,id);push_heap(cT zz cT.qp()zl}F Y;}ll as,e5;J ij,f4 Yw jl(Z4 p,X qp zs m=p.qv Zi m<=1)zy
J qz Xf qC Xf bV Xf lo Xf hi XA bN all;Y1)qz[Yt Za]YC zH:p)all zS Yt Za);U qN zR random=37499816439ULL ZY m zL{zm Yt XW,l=Xq,r=Xl;bk Zc zZ ZW:Xv)zb YQ(y))bk Zc zS y);qy l zi l,qz Zf+1)ZB y:XY)zJ YQ(y))r zP r,qz Zf-1);lo XB l;hi XB r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)cc Zh zS x)YD<<13 YD>>7 YD<<17;bX XB random;qN^=random;}J o zR w ze Y1)zJ YQ(Yt Za))w+=V[Yt Za].p Z6 1,t ze i zc zx zm Yt Za Zj YQ(x)){qC Zh=o;bV[t++]=w;}qy o+=Xz,w-=Xx;}ab q zF il(p,qC,bV,qp,q))goto ge;{bN jM Ze={}zK z:p Yy Yt Yb zK h:p){zm Yt ZS Zj y==x||hi Zc>hi Zf||ca Xh||ca Zf Zc zr qf ok=qo ZB a:Xe suc)zb YQ(a)&&!aL Zc Yh&&lo Yh<=hi Zc){ok=Y;ql;}zJ ok zr J a=Xe o-Xz,b=Xx-Xe p ZC d=zX Xe o)*Xx-zX Xz)*Xe p zF a<0||b<0 zM d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zs gV=YQ(t)?lo Zh:qz Zh,b5=YQ(t)?hi Zh:qz Zh Zj b5>max(lo Zc,lo Zf)&&gV<hi Zc)d+=zf 0LL,zX a)*V Zh.p+zX b)*V Zh.o zl}zb d>0||(d==0&&x<y))jM Zf zS x Yz zO}qk gu{bN an;U h;J bu ZC val;};ZX gu>a,b;ZX qr>trace;qD J er[ZU 17];J qw XA a.assign(1,gu{all,qN,0,0});trace ZD za t ze t<m zd t){qw Zh=trace.qv Zi qw Zh>12000000 zg qY(er,0,qF er);b ZD zE<(J)a zp zL{zJ(++as&63)&&zO ZO u=XP;bN aP ZB z ze z<8 zd z){U f=u Y4.a Yb&cc Zh.a Yb Yi(f Yy z YS(f);f&=f ZG zJ u Y4.aT(bk Zf))aP zS y zl}za z ze z<8 zd z){U f=aP.a Yb Yi(f){
J y=z YS(f);f&=f-1 zF aP.aT(jM Zf))qa zd e5 ZC qg=u.val+zX u.bu+qC Zh)*Xe p+zX bV Zh)*Xe o;bN an=u Y4;an.g2(y);U h=u.h^bX Zf;J id=h&131071 Yi(er[id]){ZO v=b[er[id]-1]zF h==v.h&&!memcmp(&v Y4,&an,qF an)zC id=(id+1)&131071;}zJ er[id]zM b zp==65536 zg b.qh({an,h,u.bu+Xe o,Z2 61});er[id]=b.qv zn trace.qh(0 zl J k=er[id]-1 zF qg<b Zg.val)b Zg.val=qg,trace[qw Zh+k]=(j<<9)|y zu}zb b zW zg a.swap(b zl q=am Z6 m-1,k ze i Z5--zx qr h=trace[qw Za+k];Y9 XX=h&511;k=h>>9 zu ge:q.qH zn J aJ Xu Z1 Y9 Xr x<1||x>n||aJ Zc||Xq>i||Xl<i zg ZW:Xv)zJ aJ Zf zg aJ Zc zo}zb q.c<am.c){qq=q;qR(zl zy}qt fB(zB ZX ZX J>>bj(1);Y1)bj Zn.qh(i)Yi(!bj zW Ye<qp){qe p=qO(bj.back(zA bj.pop_back zn J m=p zp,a zR b zR ah ze ZL m ZH zs lo=n,hi ze zI YC j<m zL{ZO v=V[Yt XW];lo zP lo,v.l);hi zi hi,v.r)Zj i&&lo<=p Xj zC zb j+1<m&&hi>=p[j+1]zr J d zP j+1-i,m-ZJ+i z5 d>ah)ah=d,a=i,b=j+1 YK ah){bj Z3(p X0 a,p X0 b);p.erase(p X0 a,p X0 b);bj.qh(qO(p)ZZ{++ij ZY m zL cc Zd zZ f4+=jl(p,qp zl}}}qd i2{J cQ ze qf a2(ZT){F Xl<Xe l||(aL Zc&ca Zf).any(zl qt fB(){zQ){cQ+=erase_if(XY,[&](J y){F a2(x,y zl);erase_if(Xv,[&](J y){F a2(y,x zl zl}}qd SP{qk bl{J O,P;zV v;};J jr,jx,fA,hd Yw qC(qb bl&a,qb bl&b){F zX a.P)*b.O>zX b.P)*a.O;}ZX ZX J>>cd(ZA an,qf gZ){ZX ZX J>>z Yi(an.any()){size_t x=an._Find_first zn an.qK(x);z Z3(1,x);ZO v=z.back zn for(size_t i ze i<v zp zN
J u=v Za Z7 qu=ca Zk|aL Zk;qu=(gZ?qu:~qu)&an;an^=qu;for(size_t y=qu._Find_first zn y<N;y=qu._Find_next(y))v.qh(y);}}F z;}

qf ir(Z4 v,ZX bl>&out,zB J n=v.qv Zi n>14 Yj aS=ZU n;zV O(aS),P(aS),hA(aS),jS(aS);XC val(aS);J qu Xu ZL n ZH)zE<n zL zb ca[v Za][v Zd])qu Za|=ZU j ZB m zo m<aS zd m Y5 zj m),r=m^(ZU j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hA[m]=hA[r]|qu Zd;}za fH=aS ZG fH;){zb zO J aM Zr m=fH;m;m=(m-1)&fH)zJ(hA[m]&fH&~m)){zJ aM||zX P[m])*O[aM]>zX P[aM])*O[m]||(zX P[m])*O[aM]==zX P[aM])*O[m]&&zt(qr)m)<zt(qr)aM)))aM=m;}zJ aM zg za m zo m<=aM zd m)zb(m&~aM)==0){ll w=Z2 62;J bK=-1 ZB x=m;x;x&=x-1 Y5 zj x z5 qu Zd&m zr J q=m^(ZU j)ZC z=val[q]+zX V[v Zd].o)*P[q]zF z<w){w=z;bK=j zu val[m]=w;jS[m]=bK;}bl a{O[aM],P[aM],{}}ZB m=aM;m;Y5 jS[m]zF j<0 zg a.v.qh(v Zd);m^=ZU j;}ZI qh(qO(a zA fH^=aM;}++hd;zy}qf bo(Z4 eC,ZX bl>&out,zB zb zO++fA zF eC zp==1){zm eC Zn;ZI qh({Xz,Xx,{x}});zy}ZA qu zK x:eC)qu zS x)Z7 z=cd(qu,qo)Yw cl=z zp>1;zJ cl){z=cd(qu,Y z5 z zp==1)F ir(eC,out,qp);sort(z zz z zT[](Z4 a,Z4 b){F aL[a.front()][b.front()];})zd jx;}qy++jr;for(Zs v:z){ZX bl>p YU bo(v,p,qp)zg for(ZO j:p){ZI qh(qO(j zA qn(!cl&&out zp>=2&&qC(ZI back(),out[out zp-2])){bl b=qO(ZI back(zA ZI pop_back zn ZO a=ZI back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zT b.v zz b.v.qp(zA}}}zb cl)stable_sort(out zz out zT qC);zy}

J eF zR eH zR dM zR eG ze X fz ze qf dN(ab&q,zB++eF;X t0=zh;J qz Xf cnt Xf rem Xu ab t{}ZB zk<=n;i++Yy Y9 Xr y<1||y>n zg qz Zf YC}X1 x z2{cnt XB J(Xv zp)zd rem[Xl];}za t0 zo t0<=n;t0 z2{zb(t0&31)==1&&zO J L=t0,b ze qn(L<n&&(b+=rem[L])<L-t0+1)++L;J bK ze z3<=n Zu zb cnt Zd==0&&Xy l<=t0&&t0<=Xy r&&Xy r<=L&&(!bK||qz Zd<qz[bK]))bK=j;zJ bK zg t.a[t0]=bK;cnt[bK]=ZG--rem[V[bK].r]Y7 V[bK].suc)--cnt Zf;}J at Xu Y1 Yy t.Xm zF at Zf||i<Xe l||i>Xe r zg za v:Xe aX)zJ at Xc zg at Zf YC}t.qH()zd eH;fz+=zh-t0;eG+=equal(t.a Zo t.a+n Zo Y9+1 z5 t.c>B zg++dM;q=t;zy}

qf jo(ab&q,zB zV z(n);iota(z zz z zT 1);ZX bl>e7;zJ bo(z,e7,qp)Yj p zR at Xu for(Zs b:e7)za x:b.v){at XB++p;Y9[p]=x;}zb p!=n zg zQ zM at Zc<Xq||at Zc>Xl)F dN(q,qp)Y7 XY)zb at Zc>=at Zf zg}q.qH zn zy}qt dP(zM n<20)F;ab z zF jo(z,zh+.028)&&z.c<=B){qq=z;qR(zl}}

J main(){read zn am.c=Z2 62;construct(0. z5 n>1){ZL 65536 ZH)g9 Xo log((i+.5)/65536.);ZL 8&&(!ak||i<2)ZH)construct(fJ()*.25 z5!ak)SP::dP zn zJ ak){dS::f1 zn construct(0.,qo);zJ ak){qq=am;gG(bU*.8 zl zJ ak)hJ::aE(bU*.81 z5!ak)i1::fB(bU*.26);zJ ak)iY::find(bU*.68 zl qq=am;YL zJ ak)eV(zh,bU,qo)Zj ak Ye+.002<bU){i2::fB zn qq=ah;YL ie(Q+n*85000.);X fr=.09;fl zn X bi=zh;eV(bi,bi+(bU-bi)*fr,Y);fX(bU zl}zv res=ak?bq::dz(ah):am;


#ifdef TRAWL_TRACE
fprintf(stderr,"TRAWL offers %d candidates %d examined %d windows %d guards %d physical %d changed %d distinctArcs %lld span %lld errors %d paid %.8f\n"Yd fp Yd dh Yd dZ Yd bg Yd good Yd d4 Yd eO Yd d6 Yd c9 Yd ce Yd bW);
#endif
Y1)printf("%d%c",res.Xm," \n"[i==n]zl
