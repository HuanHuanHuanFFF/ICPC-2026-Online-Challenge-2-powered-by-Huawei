#include <functional>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <chrono>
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
#define Za [i]
#define Zb V[x].
#define Zc [x]
#define Zd [j]
#define Ze [N]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi (po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])
#define Zj [u]
#define Zk ;zc
#define Zl [0]
#define Zm [b]
#define Zn zq zc
#define Zo -p.c*be-zy p.e;dh[s]z1{p,z.at,I(500000)*p.c+I(B)*p.e,val}zn
#define Zp F a.aM!=b.aM?a.aM>b.aM:a.at!=b.at?a.at<b.at:a.x.t<b.x.t;
#define Zq +1,
#define Zr ze za
#define Zs ;i zV
#define Zt bitset<N>
#define Zu .clear zq
#define Zv ={};
#define Zw =read zq
#define Zx =ql;
#define Zy ;za
#define Zz std::
#define ZA =[&]
#define ZB ;ll
#define ZC [s]
#define ZD zI<=n/8 zP za k zs k<256 zh k zx i=j*8+zp k
#define ZE zz,[](qa dw&a,qa dw&b)
#define ZF zG zd i
#define ZG X qo
#define ZH J i,J j
#define ZI zV zc
#define ZJ za y
#define ZK a.a
#define ZL ;zI<
#define ZM ;qd
#define ZN zG<
#define ZO |((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
#define ZP <-zY S/2
#define ZQ za s ze s
#define ZR za k ze k
#define ZS [h]
#define ZT >=aP zA
#define ZU +1.e-13
#define ZV i-1
#define ZW -1;
#define ZX +1;
#define ZY zn qx
#define ZZ .emplace_back
#define Z0 ,greater<J>()
#define Z1 qa bO&
#define Z2 >=0;
#define Z3 ;qn
#define Z4 .qe zq
#define Z5 zM i=
#define Z6 zK zs j<
#define Z7 qx zc
#define Z8 qa J
#define Z9 qE zq
#define Ya now=zk zJ now>=qo
#define Yb j-1
#define Yc eg()&
#define Yd beta*zl-250000,zf
#define Ye [z]
#define Yf D>0?
#define Yg 1LL<<
#define Yh 1<<
#define Yi zJ!
#define Yj make_unique<array<array<jb,2>,N
#define Yk [2]
#define Yl zh k
#define Ym zb z2&
#define Yn zW ll>
#define Yo u.b=u.
#define Yp qa z5&
#define Yq out.
#define Yr long long
#define Ys az zQ az,
#define Yt an.a
#define Yu [a]
#define Yv >=qo
#define Yw ={},
#define Yx zn zc
#define Yy ak=(now-qu)
#define Yz [d]
#define YA (J i)
#define YB zi J
#define YC qq.
#define YD ;random^=random
#define YE ;qg
#define YF *aa
#define YG &&zk
#define YH bk<Z>(af,af+t,af+u);qx za u
#define YI =i;
#define YJ <=qo zh
#define YK ;qj
#define YL zc k<=0||k>=n||!r.g||r.c>B
#define YM zb qd
#define YN t zs t<=
#define YO p[a+1]
#define YP n+1-
#define YQ bT>0?
#define YR all.cq
#define YS J x,J
#define YT .qm()
#define YU *p=zu
#define YV *64+qt
#define YW template<qg reverse>qi qs
#define YX chrono::steady_clock::now
#define YY J k
#define YZ ,i,
#define Y0 +=100.*(exp(ag)-exp(a6))/
#define Y1 qi J
#define Y2 b5::
#define Y3 [1]
#define Y4 .ao
#define Y5 ze zH
#define Y6 zb qa dw&
#define Y7 zM t=
#define Y8 q.qB=v-bI
#define Y9 q.a
#define Xa k-1
#define Xb f.qU.
#define Xc eG*jitter
#define Xd V Zf.
#define Xe Ze,
#define Xf aR[zu Za]=W[zu Za][zu[i+1]]
#define Xg nn Yk{}zM zj n Zs bZ[ZK Za]=i zM zj n Zs zc(i>k)!=(bZ[r.a Za]>k)zx s=i>k;ix
#define Xh Za Zd
#define Xi V Za.
#define Xj Zb r
#define Xk Y7(j?1:0);t<z.gG;t zV{qd p=z.a Zh;X val=X(p.g)/r.g Zo}v.jY ZC
#define Xl a Za
#define Xm v.qX=nn Zl;zW dw>dh Yk;J aU Yk={r.a Zg,r.a[k+1]}zM s ze s
#define Xn Zc Zf
#define Xo Zb l
#define Xp zu Za
#define Xq [ZV]
#define Xr l Za
#define Xs Za=
#define Xt ;v.fm ZC=dh ZC zo;sort(dh ZC zt dh ZC ZE{Zp});
#define Xu d.bt Zg Zc
#define Xv bQ Za Yl zx j=target Za Zg zJ aT Zd==aN zU
#define Xw :Zb aZ
#define Xx [Yb]
#define Xy ,y=abs(bZ[r.a Zd]-j);F x!=y?x>y:i<j;
#define Xz (b YZ s,j)
#define XA Ze;
#define XB zL aT Zf zi aT Zc
#define XC b8 Zc
#define XD aK Zc
#define XE a Zd
#define XF Ze Zv
#define XG Zc=
#define XH ZN q Zs
#define XI *J(a>>32)-ll(J(a))*J(op Zg>>32)
#define XJ zc ix Zd>
#define XK l Zd
#define XL [p Yu]
#define XM Zb p
#define XN Zb o
#define XO J a,J b,J
#define XP pp Yz-pp Zm
#define XQ Ze Yw
#define XR V Zd.
#define XS b6+l,b6+p Zq fs
#define XT -=zY hD[aH]YF zJ ax&&h>qM-bE
#define XU z;aF::i3(z,r,ix ZC Zd,k,!s)
#define XV p Zd
#define XW index ZS
#define XX delta Zc
#define XY [p Za]
#define XZ Zb suc
#define X0 Za Zj
#define X1 ZW i Z2--i
#define X2 ix ZC,ix ZC+nn ZC,[&](ZH)
#define X3 zJ x<1||x>n||
#define X4 az zA J qo zQ
#define X5 [Xa]
#define X6 ZL q;j ZI i!=
#define X7 ht Zj
#define X8 +n Zq
#define X9 (1)<<
#define Wa &&ix Zd<=
#line 17 "ClockHaven-pass1.cpp"
#define F return
#define J int
#define X double
#define Y continue
#define Z false
#define qa const
#define qb vector
#define qc namespace
#define qd auto
#define qe value
#define qf push_back
#define qg bool
#define qh count
#define qi inline
#define qj struct
#define qk break
#define ql true
#define qm begin
#define qn while
#define qo end
#define qp size
#define qq cur
#define qr next
#define qs void
#define qt __builtin_ctzll
#define qu start
#define qv include
#define qw constexpr
#define qx else
#define qy unsigned
#define qz mask
#define qA before
#define qB rank
#define qC static
#define qD nth_element
#define qE reset
#define qF release
#define qG sizeof
#define qH left
#define qI prev
#define qJ weak
#define qK assess
#define qL hash
#define qM second
#define qN clamp
#define qO right
#define qP using
#define qQ base
#define qR span
#define qS last
#define qT memcpy
#define qU move
#define qV retain
#define qW high
#define qX width
#define qY memset
#define za for(J
#define zb for(
#define zc if(
#define zd <=n;++
#define ze =0;
#define zf min(
#define zg ;++i)
#define zh ;++
#define zi )F Z;
#define zj i=1;i<=
#define zk cpu()
#define zl max(
#define zm i=1;i
#define zn );}
#define zo .qp()
#define zp __builtin_ctz(
#define zq ();
#define zr J x=
#define zs =1;
#define zt .qm(),
#define zu qq.a
#define zv ;}}
#define zw .qe()
#define zx ){J
#define zy .000002*
#define zz .qo()
#define zA )qk;
#define zB =0,
#define zC F ql;
#define zD .set(
#define zE qa ac&a,
#define zF __builtin_popcount(
#define zG za i ze i
#define zH za zm zd i)
#define zI za j ze j
#define zJ ;zc
#define zK za j
#define zL zc!
#define zM ;za
#define zN ){zc
#define zO za x zs x zd x
#define zP zh j)
#define zQ =zf
#define zR .empty()
#define zS zk>=qo zi
#define zT t zs t zd t
#define zU )Y;
#define zV ++)
#define zW qb<
#define zX +1)
#define zY ab::
#define zZ =zl
#define z1 .qf(
#define z2 qa qd
#define z3 )zJ
#define z4 zK zs j zd j
#define z5 zW J>
#line 17 "ClockHaven-short.cpp"
qP qc std;qP ll=Yr;qw J N=508;X bz=4.52;qC z2 ih=Zz YX zq qi X zk{qC X i4=0.;qC qy hF ze zc((hF zV&15u)==0)i4=Zz chrono::duration<X>(Zz YX()-ih).qh zq F Zz zl i4,clock()*(1./CLOCKS_PER_SEC)zn qc hY{char eZ[Yh 16];zr 0,y ze Y1 qr(zN x>=y){x ze y=(J)fread(eZ,1,qG eZ,stdin z3!y)F 0;}F eZ[x++];}ll read(qg f=Z zx c=qr zq qn(c<=32&&c)c=qr zq ll a ze qn(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yx f zx k=1000;a*=k zJ c=='.'){c=qr zq qn(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zn}}F a zv uint64_t dR=14536031621304249141ULL;qi uint32_t eg(){dR^=dR<<7;dR^=dR>>9;F(uint32_t)dR;}Y1 aX(J n){F J((uint64_t(eg())*n)>>32 zn qi X fN(){F(eg()+.5)*0x1p-32;}qj aO{J g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qj eM{J l,r,o,p;z5 aZ,suc;};J n,m ZB B,dS;X be;eM V XA J Q;aO E Ze XA J ca Xe nt;Zt b8 Xe aK XA J dl Ze YK ac{J a XF ll c ze J g zB e ze qs qK(){c=dS;g=Q;e ze ll o Y5{zr Xl;c+=o*XM;o+=XN;aO s=E[a Xq]Zc;g+=s.g;e+=s.e zv X qe()qa{F(g==0&&n>1?-60.:log((X)zl g,1)))-c*be-zy e zv qq,ae,an;X ag=-1e60 YE ai=Z;qs read(){qP hY::read;n Zw ll L Zw B Zw be=1./B;zH{Q+=read(1);eM&h=V Za;h.o Zw h.p Zw dS+=L*h.p+read()*h.o;}zH z4)E Xh.g=read(1);zH z4)E Xh.e=read(1);m Zw za zj m zg{J u=read(),v Zw V Zj.suc z1 v);V[v].aZ z1 u zn J cnt XA
zH{Xi l Zw Xi r Zw zL(cnt Xs(J)Xi aZ zo))ca[nt++]YI}ZN n zg{zr ca Za;Xo zZ Xo,1+(J)XC.qh())Zy y:XZ){Xd l zZ Xd l,Xo zX;b8 Zf|=XC;b8 Zf XG ql Yi--cnt Zf)ca[nt++]=y zv za i=n X1){zr ca Za;Xj zQ Xj,n-(J)XD.qh())Zy y Xw){Xd r zQ Xd r,Xj-1);aK Zf|=XD;aK Zf Zc Zx}++dl[Xj]zv qs qV(){zc YC c<an.c)an=qq zJ YC c<=B){X v=YC qe Zn v>ag){ai Zx ae=qq;ag=v zv}qc dT{qj hQ{J u,ef ZB ff;}YK Cut{zW hQ>dV[N+2];J ez[N+2],bZ[N+2],q[N+2];qC qw J S zB T=N;qs dA(YS y,ll az){dV Zc z1{y,J(dV Zf zo),az});dV Zf z1{x,J(dV Zc zo)-1,0}zn qg bfs(){qY(ez,0,qG ez);ez Zl zs q Zl ze J h zB t zs qn(h<t){zr q[h++];YM&a:dV Zc)zc a.ff>0&&!ez[a.u])ez[a.u]=ez Zc Zq q[t++]=a.u;}F ez[T];}ll push(J x,ll az){zc x==T)F az zM&k=bZ Zc;k<(J)dV Zc zo Yl){hQ&a=dV Zc Zg zJ a.ff>0&&ez[a.u]==ez Zc zX{ll z=push(a.u,zf az,a.ff)z3 z>0){a.ff-=z;dV[a.u][a.ef].ff+=z;F z zv}ez Zc ze F 0;}qs fD(){qn(bfs()){qY(bZ,0,qG bZ)Z3(push(S,Yg 60)>0){}}}};Cut gI;J de Xe version;X pr XA qs fH(Yp s){ll O zB P ze++version Zy x:s)O+=XN,P+=XM,de XG version,gI.dV Zc.clear Zn s zo>1){gI.dV Zl Zu gI.dV Ze Zu za x:s){ll z=XM*O-XN*P Zk z>0)gI.dA(0,x,z);Z7 z<0)gI.dA(x,N,-z)zM y Xw)zc de Zf==version)gI.dA(x,y,Yg 58 zn gI.fD zq z5 a,b zM x:s)(gI.ez Zc?a:b)z1 x);zL a zR&&!b zR){fH(a);fH(b);F zv X f=5.*P/(O+5.*P)zM x:s)pr XG f;}
qs f2(){z5 all(n);iota(all zt all zz,1);fH(all zn}qg jK(J l,J r,ZG){YY=r-l+1 zJ k<2||k>20 YB id XQ pr[21]Yw ok[21]Zv J a[21];ZN k zg{zr zu[l+i];Xl=x;id XG Yh i;}ZN k zg{zr Xl zM y Xw)pr Za|=id Zf ZL k zP zc l+j>=Xo&&l+j<=Xj)ok Zd|=Yh i;}Z8 L=Yh k;qw ll gF=Yg 61;qC ll f[Yh 20];qC J gf[Yh 20];qC qy char cF[Yh 20];fill(f Zq f+L,gF);f Zl ze gf Zl Zr s ze s<L-1 zh s)zc f ZC!=gF zN(s&8191)==0 YG>qo YB v=ok[zF s)]&~s Z3(v zx j=zp v);v&=v-1 zJ pr Zd&~s zU J t=s|(Yh j);eM&h=V[XE]ZB g=f ZC+ll(gf ZC)*h.p zJ g<f Zh){f Zh=g;gf Zh=gf ZC+h.o;cF Zh=j zv}zc f[L-1]==gF YB z=L-1 Z5 r;i>=l;--i zx j=cF Ye;z^=Yh j;Xp=XE;}zC}qs gS(ZG zx hx zB l zs za zj n YG<qo zg{hx zZ hx,V[Xp].r)Zk hx==i){jK(l YZ qo);l=i+1 zv YC qK zq qV(zn qc bV{qP Bits=Zt;qP U=uint64_t YK Lot{U free[8]{},aL ze J qr Xe qI Xe qW zB a9 zB qB ze qs open(){qr Zl zs za zT){qr Zh=t ZX qI Zh=t ZW J q=t>>6;free[q]|=U X9(t&63);aL|=U X9 q;}qI[n+1]=n;}qs put(J x){J q=x>>6;U aB=free[q]&(~U(0)<<(x&63)z3!aB){U qz=aL&(~U(0)<<(q zX z3!qz){qW=n ZX F;}q=qt(qz);aB=free[q];}J j=q YV(aB);free[q]^=aB&-aB Yi free[q])aL^=U X9 q;qW zZ qW,j z3 j<=a9){--qB zJ j==a9)a9=qI Zd;}qr[qI Zd]=qr Zd;qI[qr Zd]=qI Zd;}J qu(J d zN d<=0)F 1 Z3(qB<d)++qB,a9=qr[a9]Z3(qB>d)--qB,a9=qI[a9];F a9+1 zv;Bits bL(Z8*fl,YY zN k<1||k>n)F{};J l=1,r=YP k;Bits iB,aZ,dO;ZN k zg{zr fl Za zJ iB Zc||aZ Zc)F{};l zZ l,Xo-i);r zQ r,Xj-i z3 l>r)F{};
iB zD x);aZ|=XC;dO|=XD;}aZ&=~iB;dO&=~iB zJ(aZ&dO).any())F{};J bu Ze{},link Ze{};zH zL iB Za zN aZ Za)l zZ l,Xi l zX zJ dO Za)r zQ r,Xi r-k);J d=aZ Za?1:Xi r;link Xs bu Yz;bu Yz YI}zc l>r)F{};Lot p;p.open zq J m zB delta Ze{}zM b zs b zd b){zK=bu Zm;j;j=link Zd){p.put(dO Zd?n+1:XR l)zh m;}J h=b-k+1 Yi m||p.qW<h zU
#line 78 "ClockHaven-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zh t){v+=delta Zh Yi v&&t>=l)ans zD t zn F ans zv qc hV{qw J K=20;qP U=qy;J qH Xe qO Xe c3 Ze Xe di Ze[K],dk Ze[K],aC Xe da Ze ZB ay,eU,jj;J qX YE gs(ZG){zH{zL(i&31)YG>qo zi qd bL=bV::bL(&i,1 z3 bL.none()YB a=1,b=n Z3(!bL Yu)++a Z3(!bL Zm)--b;qH Xs a;qO Xs b;}fill(dl,dl X8 0);zH{Xi l=qH Za;Xi r=qO Za zh dl[qO Za];}zC}ll el[K]Yk[1024];qi ll at(J s,J c,J j){F c3[di ZC[c]][di ZC Zd];}qg bp(ZG){qX ze J id XQ qQ XQ used ze fill(aC,aC X8 0);fill(da,da X8 0)zM zT){zO)zc Xo==t zx h=zp~U(used)z3 h==K){qX=K ZX F Z;}qX zZ qX,h zX;id XG h;used|=Yh h;zK=t;j<=Xj zP di Zd ZS=x;da[Xj]|=Yh h;}aC Zh=used;used^=da Zh;}zc zk>qo||!qX zi ll lower=dS;zH Z6 i zP{J u=Xi o*XR p,v=XR o*Xi p;J ae=(aK Xh||Xi r<=XR l)?u:(aK Zd Za||XR r<=Xi l)?v:zf u,v);lower+=ae;c3 Xh zZ 0,u-ae);c3 Zd Za zZ 0,v-ae Yx lower>B zi Z8 qp=Yh qX,aB=qX/2,lo=Yh aB,hi=qp>>aB;J cK[K+1]Yw bq zB f5 ze z5 key(qp)ZL qp zP key Zd=cK[zF j)]++zM zT){f5+=zF da Zh);qQ Zh=bq;bq+=cK[t-f5];}zc zk>qo zi qw ll gF=Yg 61;zW qy char>d6(bq);Yn al[]={Yn(qp,gF),Yn(qp,gF)};z5 aL Yk;al Zl Zl=lower;aL Zl z1 0)zM zT zN zk>qo YB a=(t-1)&1,b=1-a;aL Zm Zu ll constant[K]zM h ze h<qX zh h)zc aC Zh>>h&1){zr di Zh ZS,q Zr y Xw)zc Xd r>=t)q|=Yh id Zf;dk Zh ZS=q ZB z ze z4)zc XR r>=t)z+=c3 Zc Zd;constant ZS=z;Z6 lo zP el ZS Zl Zd=el ZS Zl[j&(Yb)]+at(t,h,zp j));
Z6 hi zP el ZS Y3 Zd=el ZS Y3[j&(Yb)]+at(t,h,aB+zp j)zn za s:aL Yu){zL(++ay&8191)YG>qo zi ll qe=al Yu ZC;al Yu ZC=gF;J aj=aC Zh&~s,c1=aj&da Zh zJ c1 zN c1&(c1-1)zU aj=c1;}qn(aj){J h=zp aj);aj&=aj-1 zJ dk Zh ZS&~s zU J qr=(s|(Yh h))&~da Zh zh eU ZB v=qe+constant ZS-el ZS Zl[s&(lo-1)]-el ZS Y3[s>>aB]zJ v>B){++jj;Y;}zc v>=al Zm[qr]zU zc al Zm[qr]==gF)aL Zm z1 qr);al Zm[qr]=v;d6[qQ Zh+key[qr]]=h zv zc aL Zm zR zi}ac q=qq;J s Zr i=n;i;--i zx h=d6[qQ Za+key ZC];Y9 Xs di Za ZS;s=(s|da Za)^(Yh h zn q.qK Zn s||q.c!=al[n&1]Zl||q.c>B YB qB XF zH{zr Y9 Za Yi x||x>n||qB Zc||Xo>i||Xj<i zi ZJ Xw)zL qB Zf zi qB Zc YI}qq=q;qV zq zC}qs aE(ZG){zL gs(qo))F;qq=an;gS(qo z3!ai)bp(qo zn}X bi XA qs construct(X cL,qg iso=Z zx cnt Xe rem XF X ja Ze ZB O Xe P Ze Z5 n X1){zr ca Za;O XG XN;P XG XM;cnt XG Zb aZ zo ZM&s=XZ Zk s zo>1)sort(s zt s zz,[&](ZH){F O Za*P Zd<O Zd*P Za;})Zy y:s)zc Xd aZ zo==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}bi XG ja XG 5.*P Zc/(O Zc+5.*P Zc)+cL*(fN()-.5 z3 iso)ja XG dT::pr Zc+cL*(fN()-.5);rem XG dl Zc;}za zT zx ar=t,q ze qn(ar<n&&(q+=rem[ar])<ar-t zX++ar;X key=-1.e80;J x ze z4)zL cnt Zd&&XR l<=t&&XR r<=ar&&ja Zd>key){x=j;key=ja Zd;}
#line 119 "ClockHaven-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Xe po Xe pp Xe bF Xe bj XA J sl Xe sr XA aO cY XA J gT XA Y1 le(J x){J v=bF Zc zJ v)F v;v=Xo zM y Xw)v zZ v,ix Zf zX;F bF XG v;}Y1 ri(J x){J v=bj Zc zJ v)F v;v=Xj zM y:XZ)v zQ v,ix Zf-1);F bj XG v;}qi qs bJ(J l,J r,qg qE=Z zx*a=zu Z5 l;i<=r zg{zr Xl;eM&h=V Zc;ix Zc YI po Xs po Xq+h.o;pp Xs pp Xq+h.p;sl Xs i-h.l;sr Xs h.r-i;cY Xq=E[a Xq]Zc;zL qE){za u:h.aZ)bj Zj Zr u:h.suc)bF Zj ze}}cY[r]=E[a[r]][a[r+1]];}qs qE(){qY(bF,0,qG bF);qY(bj,0,qG bj);bJ(1,n,ql zn qi qg shift(J b,J c,J d){zL d)zC J*z=d>0?sr:sl;J h=abs(d);zK=b ZX j<=c zP zc z Zd<h zi zC}qi qg jU(XO d){zc b==a zX F ri(zu Zm)>=d Z5 b;i>a;--i zN sr Za<d-b zi zK:V[Xp].suc)XJ b Wa d zi}zC}qi qg ef(J a,J c,J d){zc c+1==d)F le(zu Yz)<=a+1 Z5 c ZX i<=d zg{zc sl Za<c-a zi zK:V[Xp].aZ)XJ a Wa c zi}zC}qj cQ{J a,b,c,d ZB dc;aO dx;qi qg ok()qa{zc b==c zN b-a<=d-c)F jU(a,b,d)&&shift(c,d,a-b);F ef(a,c,d)&&shift(a,b,d-c zn F jU(a,b,d)&&ef(a,c,d)&&shift(b,c,d-c-(b-a)zn qi qs hg(zx YU zJ b==c){dx=E XL[p[b+1]]+E[p Zm][p[d+1]]+E[p Yz][YO]-cY Yu-cY Zm-cY Yz;dc=ll Zi*(XP ZY{dx=E XL[p[c+1]]+E[p Yz][p[b+1]]+E[p[c]][YO]+E[p Zm][p[d+1]]-cY Yu-cY Zm-cY[c]-cY Yz;dc=ll Zi*(XP)+ll(po Yz-po[c])*(pp[c]-pp Zm)-ll(po[c]-po Zm)*(pp Yz-pp[c]zn}qi qs apply(zx YU;zr b-a,y=c-b,z=d-c;
zL y zN x<=z){qT(gT,p+a Zq x*4);memmove(p+a Zq p+b Zq z*4);qT(p+a+z Zq gT,x*4 ZY{qT(gT,p+b Zq z*4);memmove(p+a+z Zq p+a Zq x*4);qT(p+a Zq gT,z*4 zn}Z7 x==z){za zj x zg swap(p[a+i],p[c+i]ZY{qT(gT,p+a Zq x*4);qT(gT+x,p+c Zq z*4);memmove(p+a+z Zq p+b Zq y*4);qT(p+a Zq gT+x,z*4);qT(p+c+z-x Zq gT,x*4 zn YC g+=dx.g;YC e+=dx.e;YC c+=dc zJ y&&x==z){J u=po Zm,v=pp Zm;bJ(a Zq b);u=po Zm-u;v=pp Zm-v zM k=b ZX k<=c Yl){po Zg+=u;pp Zg+=v;}bJ(c Zq d);}qx bJ(a Zq d zn};X aa zs J gt Xe hL Ze XA qs iu(X av){X s zB s2 ze J qh Y5{qd h ZA(J j){F E Xh.g-av*zy E Xh.e;};J t ze z4)zc i!=j&&!b8 Xh&&Xi l+1<=XR r&&XR l<=Xi r zX{zc aK Xh&&(aK Za&b8 Zd).any()zU hL Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zh qh;}sort(hL Za,hL Za+t,[&](YS y){F h(x)>h(y zn);gt Xs t;}zc qh)aa zZ 50.,sqrt(zl 0.,s2/qh-(s/qh)*(s/qh)))zn Y1 c9(J h zx t=Yc 7 Zk t<2)F h zJ t<5)F zf h,12 z3 t==5)F zf h,4);F 1+aX(h zn Y1 length(){F 1+zp(Yc 0x3fff)|0x4000 zn qi qg gq(cQ&u,J f8){J i=1+aX(n),x=Xp zJ f8<4){qg ie=Yc 1;J h=ie?ri(x)-i:i-le(x z3 h<1 YB j=1+aX(c9(h)z3 ie){u.a=ZV;Yo c YI u.d=i+j;}qx{u.a=i-j ZW Yo c=ZV;u.d YI}zc f8>=2&&j>1){zc ie)u.c=u.d ZW qx Yo a+1 zv Z7 f8<8 zN i==n YB j=i+1+aX(c9(n-i));u.a=ZV;u.d=j Zk f8<6 zN Yc 1)u.c=u.b zQ i+length()-1,Yb);qx Yo c zZ i,j-length()ZY{J l=length(),r=(Yc 1)?l:length Zn l+r>j-i+1 zi Yo a+l;u.c=u.d-r zv qx{YY=gt Zc Yi k YB v=hL Zc[aX(zf k,8+aX(48)))];J j=ix[v]zJ i+1==j zi
J t=length Zn i+1<j zN Yc 1){u.a YI Yo c=j ZW u.d zQ n,j+t-1 ZY{u.a zZ 0,i-t);Yo c YI u.d=Yb zv qx{u.a=j ZW u.d YI Yo c=(Yc 1)?zf ZV,j+t-1):zl j,i-t zn}zC}ll iY zB iq zB fW ze qC ac dN,bY;qC qg ct=Z,bS=Z;X ho[65536];qs dC(X qu,X aP,qg al){zL(aP>qu))F;X d8=al?2.5e8:aa*.65;X fL=al?4e4:aa*.038 zM h7 ze zh h7){X f=(zk-qu)/(aP-qu z3!(f<1.)zA zL al&&!bS&&f>=.12){bS Zx bY=qq;}zL al&&!ct&&f>=.48){ct Zx dN=qq;}X T=d8*pow(fL/d8,f)zM k ze k<4096 Yl){cQ v zh iY Yi gq(v,aX(al?8:12))||!v.ok())Y zh iq;v.hg zq zL al&&YC c+v.dc>B zU X e7=al?-X(v.dc):v.dx.g-zl YC g,1000)*(zy v.dx.e+v.dc*be)Zk e7<0&&e7<T*ho[Yc 65535]zU v.apply()zh fW;qV Zn al&&ai)F zv}alignas(64)J W Ze Xe aR XA X av;qc h1{J lo Xe hi Xe k0 Xe delta Ze Ze ZB y0 Ze XA qs load(){za x zs x<=n;x++zx a zB b ze ll z Zr zj n Zs zc i!=x zx c=Xi o*XM,d=XN*Xi p Zk XC Za||Xi r<=Xo){++a;}qx zL XD Za&&Xj>Xi l){XX[b++]=c-d;z+=zl 0,d-c zn}k0 XG a;lo Zc zZ a,Xo-1);hi Zc zQ a+b,Xj-1);sort(XX,XX+b);y0 Zc Yu=z Zy t ze t<b;t zV y0 Zc[a+t+1]=y0 Zc[a+t]+XX Zh zv ll ji(YS y){J a zZ lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z3 a>b)F Yg 55 Z3(a<b zx t=(a+b)/2 Zk XX[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZX qx b=t;}J d=aK Xn||Xj<=Xd l?0:zl 0,XN*Xd p-Xd o*XM);F max<ll>(d,y0 Zc Yu+y0 Zf[a+1]-d zn}J wk Ze XA qs io(){av zZ YC g,1);J u XQ v XF qC qg good Ze XA zO)za t ze t<gt Zc zh t)good Zc[hL Zc Zh]Zx
za x ze x zd x)ZJ ze y zd y)W Xn=E Xn.g-lround(zy av*E Xn.e);h1::load zq za x zs x<=n;x zV zI<gt Zc;j++zx y=hL Zc Zd;wk Xn=lround(zf aa*.47,h1::ji(x,y)*(av*be*.22)));W Xn-=wk Xn;}za it ze it<3 zh it){zO zx a Xe t Zr y zs y zd y)zc good Xn)a[t++]=W Xn-v Zf Zk t zx h zQ 3,(t-1)/5);qD(a,a+h,a+t Z0);u XG a ZS zv ZJ zs y zd y zx a Xe t ze zO)zc good Xn)a[t++]=W Xn-u Zc Zk t zx h zQ 3,(t-1)/5);qD(a,a+h,a+t Z0);v Zf=a ZS zv}u Zl=-accumulate(v Zq v X8 0)/n;v Zl=-accumulate(u Zq u X8 0)/n zM x ze x zd x)ZJ ze y zd y)W Xn-=u Zc+v Zf-wk Xn;}alignas(64)float cL[8192];qi X jitter(){uint32_t u=eg(),j=u&4095 zJ j==4095)j=4096+((u>>12)&4095);F cL Zd;}Yr e4,ek,imps,aD;J ei[11]Xe ga=760,fJ=97,jp zs

qs fk(){za h ze h<=10 zh h)zO)ei ZS XG h==10?n:zf n,2+J(ga*(.22+h*.17)/x)zn J dW=1,fX=645,aJ zB eQ=5;X eR=.16,g6=.395 ZB eP zB eS zB eT ze qj Arm{J floor Xe qr Xe hK Xe ok XA}fY,g7;qc b5{J cr=7,qR=99,capacity=3;X bU=.85,c0=.10,dK=0.,bl=.95 ZB fa,fA,ju,gz,gi YK hW{J qh zB x[3],y[3];J bZ(J j=0)qa{F j>=qh?-1:ix[x Zd];}J dH(J j=0)qa{F j>=qh?0:zl 0,-W[x Zd][y Zd]zn X hv()qa{qd v ZA YA{F qN(dH(i)-c0 YF,0.,bl YF zn;F bU*v(0 zn qg apply(qa cQ&q,J&p zx*a=zu;J r[7],m zB qI=-1 ZM key ZA(J j){F aR[XE];};ZN qh zg{J z=ix[x Za]zJ a[z+1]==y Za){++ju;r[m++]=z zJ qI<0)qI=z;}qx++gz;}qg aG=qI>=0&&key(qI)+dK YF<zf 0,key(p)z3 aG){++fA;p=qI;}r[m++]=Y9;r[m++]=q.d;r[m++]=Y9+q.d-q.b zJ q.b!=q.c)r[m++]=Y9+q.d-q.c;qh ze ZN m zg{J z=r Za,v=key(z z3 z==p||v>=-c0 YF zU J j=qh zJ j==capacity&&aR[x Xx]<=v zU zc j==capacity)--j;qx++qh Z3(j&&aR[x Xx]>v){x Zd=x Xx;y Zd=y Xx;--j;}x Zd=a Ye;y Zd=a[z+1]zh fa;}F aG zv;}qc ab{qw J S=Yh 23;J now,iF Yk={51,51},bA Yk;X hD Yk={.30,.08};Y1 code(J x){F(S/2-x)>>23;}Y1 jP YA{F i!=now;}Y1 ir(J&a,J&b,J&c,J&d,J m zx r=code(m),aC=jP(r z3!bA[aC])F-1 Zk m==a)a+=r*S;Z7 m==b)b+=r*S;Z7 m==c)c+=r*S;qx d+=r*S;F aC;}qj hU{J*where,qA;}YK hR{hU a[512];J used ze qs de(J&x,J d){a[used++]={&x,x};x+=d;}qs i1(J b=0){qn(used>b){qd[p,v]=a[--used];*p=v zv qs dO(J&x zN x<-S/2 zx r=code(x),k=jP(r);de(x,r*S);de(bA Zg,-1 zn}};}qj eN{J f[3],g[3],hs;X bE=0.,bD=0.,c7,az YE ax;qs c2(qa Y2 hW&wait,qg jN,YY=0){
hs=wait.qh;ZN 3 zg{f Xs wait.bZ(i);g Za zQ 250000,wait.dH(i)zn ax=(Y2 cr&2)&&(Y2 qR<0?hs||k<-1-Y2 qR:k<Y2 qR);bD=jN?Y2 bU:0.;c7=Y2 c0 YF;az=Y2 bl YF;bE=beta*zl g Zl+bD*qN(g Y3-c7,0.,az),bD*az)+.01;}qi X dA(XO c,J d,YS y,J z,J t=0 zx qI Yk Yw s ze ZN hs&&s<2 zg{J h=f Za zJ h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g Za;}J j zQ x,y),k zQ z,t),l zZ j,k),m zQ zl x,y),zl z,t));J jX=qN(-zf j,k),0,250000),jN=qN(-zf l,m),0,250000);J p zZ{jN,zf qI Zl,jX),qI Y3});F beta*(zl 0,qI Zl-jX)+bD*qN(p-c7,0.,az)zn J af;X beta,eG,d5;X aq,qM;cQ qU,br;J qr,aI;qi qs cM(X h,XO c,J d,J nx){zc h>aq){qM=aq;br=qU;aI=qr;aq=h;qU.a=a;qU.b=b;qU.c=c;qU.d=d;qr=nx;}qx{qM=h;br.a=a;br.b=b;br.c=c;br.d=d;aI=nx zv YW bk(XO d){++aD;J YU;zr W XL[p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yz][YO];J qJ zQ x,zf y,z)),aH=-1 zJ qJ ZP){J zero ze aH=zY ir(x,y,z,zero,qJ);qJ zQ x,zf y,z)z3 aH<0||qJ ZP)F;}ll dc=ll Zi*(XP z3 YC c+dc>B)F;X h=x+y+z-aR XL-aR[p Zm]-aR[p Yz]-Yd 0,qJ))-d5*dc+Xc Zn aH>=0)h XT)h+=dA(a,b,b,d,x,y,z)Zk h>qM)cM(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b zn YW e9(ZH){++aD;J YU;zr W[p Xq][XV],y=W[XV][p[i+1]];J z=W[p Xx]XY,t=W XY[p[j+1]];J qJ zQ zf x,y),zf z,t)),aH=-1 zJ qJ ZP){aH=zY ir(x,y,z,t,qJ);qJ zQ zf x,y),zf z,t)z3 aH<0||qJ ZP)F;}
ll dc=ll(po Zd-po Za)*(pp Za-pp Xq)-ll(po Za-po Xq)*(pp Zd-pp Za)+ll(po Zd-po Xx)*(pp Xx-pp Za)-ll(po Xx-po Za)*(pp Zd-pp Xx z3 YC c+dc>B)F;X h=x+y+z+t-aR[p Xq]-aR XY-aR[p Xx]-aR[XV]-Yd 0,qJ))-d5*dc+Xc Zn aH>=0)h XT)h+=dA(ZV YZ Yb,j,x,y,z,t)Zk h>qM)cM(h,ZV YZ Yb,j,qJ==x?ZV:qJ==y?i:qJ==z?Yb:j zn template<J bT>Y1 gD(Arm&f,Z8*ar,J iV){qa zr YQ af:n-af,qS=n-x;J YU;J iJ Xe eX Xe cN Xe in XA J gU=n,hj=n,hK=n Zy YN qS zh t zx i=x+t,j=YQ i:YP i;J a=YQ i:n-i,b=af;J jJ=YQ W[p Zm][YO]:W XL[p[b+1]];J bu=YQ W XL[p[b+1]]:W[p Zm][YO];f.ok Zh=jJ-(aR XL/2)>=iV;in Zh=bu-(aR XL/2)>=iV;J qH=YQ sl Zd:sr Zd,qO=YQ sr Zd:sl Zd;iJ Zh=gU zQ gU,qO);f.floor Zh=hj zQ hj,qH);J z=qH zM y:(YQ V[XV].aZ:V[XV].suc)){J s=(YQ ix Zf:YP ix Zf)-x zJ s>0)z zQ z,s-1);Z7 bT<0)hK zQ hK,-s zn eX Zh=z Zk bT<0)f.hK Zh zQ hK,hj zn J ca zB fK=qS Zq qr=qS Zq qh ze J cp Ze Y7 qS;t>=1;--t){f.qr Zh=qr zJ f.ok Zh)qr=t;cp Zh=fK zJ in Zh)fK=t;}f.qr Zl=qr Y7 qS ZW t>=1;--t){zc eX[t+1]<t)cN[ca++]=t ZX qn(ca&&eX[cN[ca-1]]>=t)--ca;J qo zQ t+zf iJ Zh,ar Zh),ca?cN[ca-1]-1:qS);qh+=qo-t zJ f.ok Zh){zc bT>0)za u=t ZX u YJ u)YH=t ZX u YJ u)bk<ql>(af-u,af-t,af ZY{zc bT>0)za u=cp Zh;u<=qo;u=cp Zj)YH=cp Zh;u<=qo;u=cp Zj)bk<ql>(af-u,af-t,af zn}F qh;}qi qs fe(Z8*ar zx iV=J(-aa*(eR+fN()*(g6-eR)));
++eP ZB qA=aD;J qh=gD<1>(fY,ar,iV);qh+=gD<-1>(g7,ar,iV);J az=n-af Zy YN af zh t){Ys g7.hK Zh)Z3(az&&fY.floor[az]<t)--az Yi X4 ar Zh,az);qh+=qo zJ g7.ok Zh){za u zs u YJ u)bk<Z>(af-t,af,af+u ZY za u=fY.qr Zl;u<=qo;u=fY.qr Zj)bk<Z>(af-t,af,af+u zn aJ=(aJ*15+qh)/16;eS+=aD-qA;eT+=qh;}qs scan(){qM=aq=-1e100;Z8*ar=ei[aX(1000)<jp?10:aX(10)];qa zr af;J YU zJ aX(100)<fJ){za i zZ 1,x);i<=zf x Zq n)zg{J l=le(p Za),r=ri(p Za);zK=l;j<=r zP{zc j<ZV zN ri(XV)<i zU e9<ql>(j,i Yx j>i+1 zN le(XV)>i zU e9<Z>(i,j zn}}}zc dW==2||(dW&&aJ>=fX&&aX(100)>=eQ)){fe(ar);F;}ll cF=aD;J az=n Zy b=x ZX b<n zh b){Ys sr Zm z3!X4 b+zf az,ar[b-x]),n)Zk le(p[b+1])>x+1 zU bk<Z>(x,b,b zX zM d=b+2;d YJ d zN sl Yz<b-x zA qg bad=Z;zK:V[p Yz].aZ)XJ x Wa b){bad Zx qk;}zc bad zA bk<Z>(x,b,d zn}az=n Zy b=x ZW b>0;--b){Ys sl[b+1]z3!az zA J beg zZ b-zf az,ar[x-b]),0 z3 ri(p Zm)<x zU bk<ql>(b-1,b,x)zM a=b-2;a>=beg;--a zN sr[a+1]<x-b zA qg bad=Z;zK:V[YO].suc)XJ b Wa x){bad Zx qk;}zc bad zA bk<ql>(a,b,x zn}az=n Zy a=x ZW a Z2--a){Ys sr[a+1]);zK:V[YO].suc)XJ x)Ys ix Zd-x-1 z3!X4 n,x+zf az,ar[x-a]))zM d=x ZX d YJ d zN sl Yz<x-a zA bk<Z>(a,x,d zn}aJ=(15*aJ+J(aD-cF))/16 zv;J cB=36,eB=9,dr=6 ZB eu zB et zB dF ze J bw=3,dQ=100 ZB iK,iI,hy,rok;template<J D>qg bB(eN&f,qa cQ*aE=nullptr){qa zr Yf f.af:n-f.af;J YU ZM aC=[]YA{F Yf i:YP i;}ZM node ZA YA{F p[aC(i)];};
qd av ZA(ZH){F Yf W XY[p[j+1]]:W[p[n-j]][p[n-i+1]];}ZM rm=[]YA{F Yf sr Za:sl[YP i];}ZM lm=[]YA{F Yf sl Za:sr[YP i];}YK hS{J a,c,v,w;X key;};hS dJ[10];J qh ze qd ca ZA(J a,J c){zL rm(a zX)F Zk Yf le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=av(a,c),w=av(c,a z3 aE zx qJ zQ v,w)Zk qJ>=-zY S/2||zY code(qJ)!=zY now||!zY bA Zl)F;qJ==v?v+=zY now*zY S:w+=zY now*zY S zJ zf v,w)ZP)F;dJ[qh++]={a,c,v,w,0.};F;}zc zf v,w)ZP)F;X key=v+w-av(a,a)-av(c,c)-f.beta*zf 0,zf v,w))*.83+f.Xc Zn qh==dr&&key<=dJ[qh-1].key)F;J d7=qh<dr?qh++:qh ZW qn(d7&&dJ[d7-1].key<key){dJ[d7]=dJ[d7-1];--d7;}dJ[d7]={a,c,v,w,key};}zJ aE){++iK;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}ZL 3 zP za k=j ZX k<3 Yl){J a=Yf h Zd:n-h Zg,c=Yf h Zg:n-h Zd zJ(bw==3||x==a||x==c)&&c>=a+2&&c<n)ca(a,c zn}Z7 x<n){za c=x+2;c<n zh c)ca(x,c)zM a ze a<x-1 zh a)ca(a,x zn J ml Xe mr Ze YE eI=Z zM u ze u<qh zh u){++et ZM[a,c,v,w,ignore]=dJ Zj;J gG=c-a,hG=a,hi=c zM d=c ZX d<=zf n,c+cB)zh d){zc lm(d)<gG zA qg bad=Z zJ d>c zX ZJ:(Yf V[node(d)].aZ:V[node(d)].suc)){J t=aC(ix Zf z3 t>a&&t<=c){bad Zx qk zv zc bad zA hi=d;}zc hi==c zU ml[c]=mr[c]=n Zy i=c ZW i>a;--i){ml Za zQ ml[i+1],lm(i zX);mr Za zQ mr[i+1],rm(i zX zn J dI=n;J ox=Yf po[c]-po Yu:po[n-a]-po[n-c];J px=Yf pp[c]-pp Yu:pp[n-a]-pp[n-c]Zy b=a ZX b<=zf c-1,a+cB)zh b){dI zQ dI,rm(b)z3!dI zA ZJ:(Yf V[node(b)].suc:V[node(b)].aZ)zx t=aC(ix Zf z3 t<=c)hG zZ hG,t Yx hG>b zU
J qo zQ{hi,b+dI,b+gG+mr Zm})zM d zZ c Zq b+gG-ml Zm);d YJ d zN b==a+1&&d==c+1 zU++dF;hy+=aE!=nullptr;J oy=Yf po Yz-po Zm:po[n-b]-po[n-d];J py=Yf XP:pp[n-b]-pp[n-d]ZB dc=D*(ll(px)*oy-ll(ox)*py z3 YC c+dc>B zU J m=av(b,d),t=av(d,b);J qJ zQ zf v,w),zf m,t)z3 qJ ZP zU X z=v+w+m+t-av(a,a)-av(b,b)-av(c,c)-av(d,d)-f.d5*dc-f.Yd qJ,0))+f.Xc Zn aE){++rok;z-=zY hD Zl YF;}zc f.ax&&z>f.aq-f.bE)z+=Yf f.dA(a,b,c,d,v,w,m,t):f.dA(n-d,n-c,n-b,n-a,v,w,m,t z3 z>f.aq){f.br=f.qU;f.aI=f.qr;f.qM=f.aq;f.aq=z;eI=ql Zk D>0){Xb a=a;Xb b=b;Xb c=c;Xb d=d;}qx{Xb a=n-d;Xb b=n-c;Xb c=n-b;Xb d=n-a;}J where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qr=Yf where:n-where zv}}zc aE&&eI)++iI;F eI;}qc cb{X out Xe in Xe err ze ll gk zB eD ze qj h2{J x,y,w;X qe;};h2 fu[128];J qh zB ii=2100,qS ze J fz Ze Xe jQ zs X hN=.039,aT=.1,dH=.25,gO=.03;qs init(){ZF)qT(fz Za,W Za,qG W Za zn qs sample(YY,X qe){zr zu Zg,y=zu[k+1];fu[qh++]={x,y,fz Xn,qe};}qs cV(qg eH){X bs=fu[qh-1].qe Z5 qh X1){qd[x,y,w,qe]=fu Za zJ i+1<qh||!eH){X gap=(bs-qe)*av;X db=(-w+out Zc+in Zf z3 db>aT YF){X e=qN(gap-db,-aa,aa)zh gk;err+=abs(e);out XG qN((1.-hN*gO)*out Zc+hN*e,-dH YF,dH YF);in Zf=qN((1.-hN*gO)*in Zf+hN*e,-dH YF,dH YF zn}bs zZ bs,qe zn qh ze}qs sync(zN ek-qS<ii)F zh eD;qS=ek;J x Xe y XA ZF)x Xs J(out Za),y Xs J(in Za);ZF)zI zd j)W Xh=fz Xh-x Za-y Zd;J YU;ZF)aR XY=W XY[p[i+1]]zv qc dy{
qw J gZ=4096,hX=gZ*4,g1=8192;qP U=uint64_t YK bN{U a[8]{};qs set YA{a[i>>6]|=U X9(i&63 zn qs he YA{a[i>>6]&=~(U X9(i&63)zn qg cq YA qa{F(a[i>>6]>>(i&63))&1;}qg aV(qa bN&b)qa{U v ze zI<8 zP v|=XE&b.XE;F v!=0 zv YK a4{bN ao,aS;U aZ[16],qL;J d,bu,g5 YE dB;}YK eL{ll dc;X val;float qB;J qI,il,k,qr;};a4 GA[gZ],GB[gZ];eL cu[hX],aL[gZ];J links Ze[gZ],aC[g1],bo,bb;bN bn Xe qF Xe jl Xe cg XA J gm Ze Xe cnt XA U b3 Xe op Xe table[64][256];X w Ze Xe h6 Xe cZ,hb,hk=-1.25,fi=-.22,gamma=-.11,iE=-.016 YE ef;J bx=7,fF ze X bf zB f7=89;X used=0.,jw=.862;J cE=640,cv=120,ar=12,fy zs Y1 rk(J x){F ef&&x?YP x:x;}ll hE zB hm zB gP zB gr zB ev zB hH ze X c4,bt;ac aW;J hI Xe gN Xe iD Xe gl Ze YE du=Z;X cy=.285,shift=0.,g9 XA qs aI(){shift=0. Zy zT){zr aW.a[rk(t)],k=rk(ix Zc);hI Zh=k;gN Zg=t;iD Zg=hI[t-1];gl[hI[t-1]]=k;}gl[hI[n]]ze ZF){X v zZ cZ,w Za[gl Za]);g9 Xs v;shift+=cy*(v-h6 Za zn}qi X dG(YY,qa bN&r){zr gl Zg;X a=k==n||r.cq(k zX?h6 Zg:cZ;X b=!x||r.cq(x)?g9 Zg:cZ;F a+cy*(b-a zn Y1 gB(qa a4&z,J t,YY){F z.g5+z Y4.cq(hI Zh)-(gN Zg<=t zn qs c2(zx YU;a4&a2=GA Zl;a2 Zv a2.dB Zx a2.bu ze aL Zl={0,0.,0.f,0,0,0,-1};bb zs X q=zy zl YC g,1);hb zZ YC g,1)*be;cZ=0.;U x=1399123439;ZF){qF Za Zv jl Za Zv bn Za Zv cg Za Zv cnt Za ze J u=p[rk(i)];op Xs ef?(U(V Zj.o)<<32)+V Zj.p:(U(V Zj.p)<<32)+V Zj.o;x^=x<<13;x^=x>>7;x^=x<<17;b3 Xs x;zI zd j){J v=p[rk(j)];J r=ef?E[v]Zj.e:E Zj[v].e;w Xh=(ef?W[v]Zj:W Zj[v])+lround(zy av*r)-q*r;
zc w Xh>=aa*hk||j==i zX cg Za zD j zn h6 Xs w Za[i==n?0:i+1];cZ+=h6 Za;}cZ=cZ/(n zX+fi YF;aI zq za zm zd i zx u=p[rk(i)];qa eM&h=V Zj;jl[ef?YP h.l:h.r]zD i);qF[zl ef?YP h.r:h.l,i-cv)]zD i);z2&dk=ef?h.suc:h.aZ Zk dk zR)a2.aS zD i)zM v:dk){J j=rk(ix[v]z3!bn Za.cq(j)){bn Za zD j);gm Zd[cnt Zd++]=i zv a2 Y4 zD i);a2.qL^=b3 Za;}aL Zl.val=shift-dG(0,a2 Y4)Y7 2;t zd t)za q ze q<8 zh q)qF Zh.a[q]|=qF[t-1].a[q];U bq ze z4){zL(j&31))a2.aZ[j/32]=bq;bq+=op Zd;}ZD);table Zd Zg=table Zd[k&(Xa)]+(i<=n?op Za:0 zn}qi U qA(qa a4&g,YY zx i=k>>5,b=i*4;qy r=qy(g Y4.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aZ Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc g0{X cy=.41,az=1.25;float bs Ze XA qs init(){zH{zr zu[rk(i)],r=ef?YP Xo:Xj ZB ae Zr t=n;t>=i;--t zN t<r&&!bn[t+1].cq(i)){ae+=ll(J(op Za))*J(op[t+1]>>32)-ll(J(op Za>>32))*J(op[t+1]);ae zZ ae,0LL ZY ae ze bs Zh Xs float(cy*zf az YF,hb*ae)zn}}qi X fI(qa a4&g,J t,J first){zc first>t)F 0.;X q=0. Z5 first>>6;i<=(t>>6)zg{U aB=g Y4.Xl zJ i==t>>6)aB&=~U(0)>>(63-(t&63))Z3(aB){q+=bs Zh[64*i+qt(aB)];aB&=aB-1 zv F q zv qi float iZ(){zc bo<=cE)F-1e30f;qD(cu,cu+cE,cu+bo,[](qa eL&a,qa eL&b){F a.qB>b.qB;});bo=cE;F cu[cE].qB;}qg optimize(ZG){X a6=ag;c2 zq g0::init zq a4*ax=GA,*qr=GB Zy zT zN zS bo ze float dv=-1e30f zM g ze g<bb zh g){zL(g&255)&&zS a4&z=ax[g]zh gP;J f zB am ze ZN 8 zg{
U aB=z Y4.Xl Yi f&&aB)f=i YV(aB);U d=aB&jl Zh.Xl zJ d){zc am||(d&(d-1))){am=ZW qk;}am=i YV(d zn}zc am<0 zU zc t-f>cv zN am&&am!=f zU am=f;}X jm=g0::fI(z,t,f);J d=z.d+z Y4.cq(t)ZM dA ZA(YY){++hE;J nd=d-(k<=t),bd=gB(z,t,k z3 zf nd,bd)>ar)F;U a=qA(z,k)ZB e7=ll(J(op Zg))XI;X val=-1e100;J jG=-1 Zy h=z.bu;h Z2 h=aL ZS.qr){++hm;X r=aL ZS.val+w[aL ZS.k]Zg zJ r>val)val=r,jG=h;}val-=hb*e7 zJ z Y4.cq(Xa))val+=(1.-cy)*(cZ-h6 X5);J b=iD Zg zJ z Y4.cq(b))val+=cy*(cZ-g9 Zm z3 t==n)val+=w Zg Zl-dG(k,z Y4);X jT=du?nd+cy*(bd-nd):X(zf nd,bd));float bi=val+jm-(k<=t?g0::bs Zh Zg:0.f)+aa*jT*(gamma+iE*jT)Zk fy&&((k==t&&z.dB)||(k==hI Zh&&!z.g5)))bi=1e30f zJ bi<dv)F;cu[bo++]={aL[jG].dc+e7,val,bi,jG,g,k,nd}zJ bo==hX)dv=iZ(zn zJ am){zc z.aS.cq(am)&&qF Zh.cq(am))dA(am ZY{ZN 8 zg{U aB=z.aS.Xl&qF Zh.Xl Yi aB)Y zJ hk>-9.){U jg Zr h=z.bu;h Z2 h=aL ZS.qr)jg|=cg[aL ZS.k].Xl zJ i==f/64)jg|=U X9(f&63);aB&=jg;}qn(aB zx k=i YV(aB);aB&=aB ZW dA(k zn}}}zL bo zi iZ zq gr+=bo Zk t==n zA qY(aC,0,qG aC);bb Zr h ze h<bo zh h){qd u=cu ZS;YY=u.k;links Zh ZS=(u.qI<<9)+k;qa a4&z=ax[u.il];bN r=z Y4;r.he(k);U qL=z.qL^b3 Zg;J d7=qL&(g1-1)Z3(aC[d7]){qd&a6=qr[aC[d7]-1]Zk a6.qL==qL&&!memcmp(&a6 Y4,&r,qG r)zA d7=(d7 zX&(g1-1 zn zL aC[d7]){a4&y=qr[bb];aC[d7]=++bb;y=z;y.qL=qL;y Y4=r;y.g5=gB(z,t,k);y.d=u.qr;y.bu=ZW y.dB=!y.d;y.aS.he(k);ZN cnt Zg zg{J v=gm Zg Za Yi r.aV(bn[v]))y.aS zD v zn za i=(k>>5)ZX i<=n/32 zg y.aZ Za-=op Zg;}
a4&y=qr[aC[d7]-1];u.qr=y.bu;y.bu=h;u.val-=dG(k,r);aL ZS=u;}swap(ax,qr zn++ev;c4=-1e90;J at=ZW ZN bo zg zc cu Za.val>c4&&YC c+cu Za.dc<=B)c4=cu Za.val,at=i zJ at<0 zi ac cO=qq;cO.a[rk(n)]=zu[rk(cu[at].k)]Zy i=n-1,h=cu[at].qI;i;--i zx z=links Za ZS;cO.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cO.qK Zn cO zw>ag+1e-14){++hH;ae=cO;ag=cO Z4 bt Y0(Q+100000*(n-1)zn zC}qg cw=Z;qs fZ(X ak){zL cw&&ak>=.25){aW=ae;cw=ql zv qs final(ZG){X qm=zk Zk qm+.004 Yv)F;qq=ae;Z9 bf=0. Yi cw)aW=qq;zH{zr Xp;bf+=zf i-le(x),120)+zf ri(x)-i,120 zn bf*=.5/n zJ bf>f7)F;X aP=qm+(qo-qm)*(bf>53?.55:.92);X hh=sqrt(480./n)*qN(sqrt((aP-qm)/.49),.25,1.1);J qQ=qN(J(cE*hh),64,1800),dL ze X eA=0.;ZN bx zg{X a=zk,qH=aP-a Zk qH<.004||dL>=3 zA ef=(i+fF)&1;qq=ae;Z9 du=i>=3;cE=qQ zJ i>=2){cE=qN(J(qQ*(.72+fN()*.93)),64,2048);cv=43+aX(137);hk=-.95-.55*fN zq gamma=-.038-.14*fN zq fi=-.095-.215*fN zq iE=-.004-.018*fN(Yx eA>0 zN qH<eA*74 zA cE zQ cE,J(zf 3000.,qH*.82/eA))zn X de=ag Yi optimize(aP)zA X ej=(zk-a)/cE;eA=eA?.4*eA+.6*ej:ej zJ ag>de+1e-14)dL ze qx++dL;}used+=zk-qm zv qc h3{X qe Xe hJ;X h8(J t){F qN(.83*qe Zh,-.65 YF,.65 YF zn qs jz(J t,X qr){X y zZ 0.,qr)-zl 0,-W[zu Zh][zu[t+1]]);X a=qN(y,-2. YF,2. YF);hJ+=.0017*(a-hJ);qe Zh+=.116*(a-hJ-qe Zh zn}qc aw{J cr=1,f9=5;X dK=.09,ij=.35,gv=.14,hB=.69 ZB gc,gj,eI,ex YK fU{cQ bg,other;J bv,qQ,qh;X aH,g5 YE cA;qs reverse(zY hR&dE){dE.i1(qQ);J a=bg.a,b=bg.b,c=bg.c,d=bg.d;
cQ m{a,a+d-c,a+d-b,d,0,{}};m.hg zq m.apply zq za i:{a,b,c,d})Xf;--cb::qh zv;}J ew=7;X im=.275,js=.067,i6=.94;X jr=.47,jL=.59,eF=.024,gz=.32;X f3=1.,jD=.50,i2=1.012,es=2.3,ej=.8;J jk=9,ic=43,f4=40,gu=3;qc eJ{qw J K=4;J a7 Xe aT Xe aN,hM Xe target Ze Xe bQ XA J q,cH[K]Xe qp[K]YE cR YA{ZR<Xv zL a7 Zd){a7 Zd YI F ql zv ZR<Xv aT Zd=aN zJ cR(a7 Zd)){a7 Zd YI F ql zv F Z;}qg gy(qg){zH{a7 Xs hM Xs bQ Za ze zK=i ZX j zd j){zr Xp,y=zu Zd zJ aK Xn||Xj<=Xd l)target Za[bQ Za++]=j zv za i=n;i;--i){++aN;cR(i zn q Y5 zc a7 Za)hM[a7 Za]YI qx++q Zk q>K||q<2 zi q Y5 zL a7 Za){qp[q]ze zK YI j;j=hM Zd)cH[q][++qp[q]]=zu Zd zh q;}F ql zv qc hZ{qP fS=qy char;qw X fs=-1e90;qw J az=80000000;J d[4],x[4]Xe ch Xe r Xe O[4]Xe P[4]Xe lo[4]Xe hi[4]XA J gA[4][4]Xe qu[4]Xe cV[4]Xe beg Xe L Xe H XA J jR Ze Xe ca Ze Xe aN Ze Xe fB Xe qH[4][4]Xe qO[4][4]Ze YK jO{J r zB m zB c ze unique_ptr<X[]>eZ;unique_ptr<J[]>er;unique_ptr<fS[]>trace;qs reserve(XO t){zc r<a)eZ.qE(),eZ.qE(new X[r=a]z3 m<b)er.qE(),er.qE(new J[m=b])Zk c<t)trace.qE(),trace.qE(new fS[c=t]zn}dX;X a Ze Xe b Ze Xe z Ze Xe w Ze Xe co;J hP,ay,iL,used;qi X eK(J i,YY,J y){F co*(ll(O Za[d Za]-O Za Zg)*Xd p-ll(P Za[d Za]-P Za Zg)*Xd o zn qs iM(J ee zx id[]={0,1,2,3};ZN eJ::q zg zI<i zP zc eJ::qp[id Za]>eJ::qp[id Zd])swap(id Za,id Zd);
ZN 4 zg{d Xs i<eJ::q?eJ::qp[id Za]:0 zM u zs u<=d Za zh u){J y=x X0=eJ::cH[id Za]Zj;ch Zf YI r Zf=u;O X0=O Za[u-1]+Xd o;P X0=P Za[u-1]+Xd p zv ZN 4 zg{za u zs u<=d Za zh u zx y=x X0;lo X0 zZ Xd l,lo Za[u-1]zX ZL 4 zP gA Xh Zj=gA Xh[u-1]zM p:Xd aZ)gA Za[ch[p]]Zj zZ gA Za[ch[p]]Zj,r[p]zn hi Za[d Za]=n zM u=d Za;u;--u)hi Za[u-1]zQ V[x X0].r,hi X0)ZW}J m Y5{J y=Xp;fB Zf=i zJ ch Zf)beg[++m]YI}beg[m+1]=n ZX Z6 4 zh j zx k Zr u ze u<=d Zd zh u){zc u>ee)lo Zd Zj zZ lo Zd Zj,fB[x Zd[u-ee]]z3 u+ee<d Zd)hi Zd Zj zQ hi Zd Zj,fB[x Zd[u+ee+1]]-1)Z3(k<d Zl&&gA Zl Zd[k+1]<=u)++k;qu Zd Zj=gA Zd Zl Zj;cV Zd Zj=k zv za zm<4 zg Z6 4 zP zc i!=j zx a zB b Zr u ze u<=d Za zh u){qn(a<=d Zd&&(hi Zd Yu<lo X0||a<gA Xh Zj))++a Z3(b<d Zd&&lo Zd[b+1]<=hi X0&&gA Zd Za[b+1]<=u)++b;qH Xh Zj=a;qO Xh Zj=b zv J l zB h ze zG<=m zg{qn(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Z3(l<d Zl&&hi Zl[l]-l<i)++l;L Za zZ l,beg[zl 0,i-ee)]-i);H Za zQ h,beg[zf m,i+ee)+1]-1-i zn X g zZ 1,YC g);co=g*be ZM al ZA(J u,J v){F E Zj[v].g-zy g*E Zj[v].e;}Zy v zs v zd v){X qQ=al(x[ch[v]][r[v]-1],v)zM u ze u zd u)w Zj[v]=al(u,v)-qQ;}za u ze u zd u)ZR<=d Zl Yl){a Zj Zg=w[x Zl Zg]Zj;b Zj Zg=w Zj[x Zl Zg];z Zj Zg=eK(0,k,u zn}qP D2[[gnu::vector_size(16)]]=X;qP I2[[gnu::vector_size(16)]]=Yr;qi D2 load(qa X*p){D2 v;qT(&v,p,16);F v;}qi I2 gh(qa ll*p){I2 v;qT(&v,p,16);F v;}qi qs store(qs*p,z2&v){qT(p,&v,16 zn qi D2 mx(D2 x,D2 y){F x>y?x:y;}
X bp(J ee,ac&out,ZG){ay=iL=used=hP ze zL eJ::gy(Z)||eJ::q>4){hP=2;F fs;}iM(ee);J K=d Zl Zq A=d Y3 Zq B=d Yk Zq C=d[3]Zq sz=B*C*K;dX.reserve(4*sz,A*B*C,zf az,A*sz));X*eZ=dX.eZ.get zq J*er=dX.er.get zq fS*trace=dX.trace.get zq qY(aN,-1,qG aN);J v[4]Yw dq[]={0,0,C,1}zM&u=v Y3;u<A zh u)za v2=qH Y3 Yk Zj;v2<=qO Y3 Yk Zj zh v2){v Yk=v2 Zy v3 zZ qH Y3[3]Zj,qH Yk[3][v2]),e zQ qO Y3[3]Zj,qO Yk[3][v2]);v3<=e zh v3){zL(iL++&1023)YG Yv){hP zs F fs;}v[3]=v3;J h=u+v2+v3;J l=L ZS,p=H ZS,id=v2*C+v3 Zy zm<4 zg{J j=v Za;l zZ l,zl qu Xh,lo Xh-h));p zQ p,zf cV Xh,hi Xh-h)Yx l>p)Y zJ ay+p-l+1>az){hP=3;F fs;}er[u*B*C+id]=ay-l;fS*iz=trace+ay;ay+=p-l+1 ZB hO XA qY(hO+l,0,(p-l zX*qG(ll));X*gC=eZ+id*K;J qS[]={0,x Y3 Zj,x Yk[v2],x[3][v3]}zM zm<4 zg{X*b6=gC+i*sz Yi v Za){fill(XS z3!h)b6 Zl ze Y;}J j=v2-(i==2),k=v3-(i==3)Zk aN Zd Zg!=u-(i==1)){fill(XS);Y;}J ll zZ l,jR Zd Zg),rr zQ p,ca Zd Zg)Zk ll>rr){fill(XS);Y;}fill(b6+l,b6+ll,fs);fill(b6+rr Zq b6+p Zq fs);J y=qS Za;X f Zr c zs c<i zh c)f+=eK(c,v[c],y);X d1=i==1?0:w[qS Y3]Zf,d2=i==2?0:w[qS Yk]Zf,d3=i==3?0:w[qS[3]]Zf;X*gQ=gC-dq Za*K;J k0=ll;zb;k0<rr;k0+=2 zx k=k0;D2 e0=load(gQ+k)+load(a Zf+k),e1=load(gQ+sz+k)+d1,e2=load(gQ+2*sz+k)+d2,e3=load(gQ+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b6+k,e+load(z Zf+k)+f);store(hO+k,gh(hO+k)|(t<<(i*2))zn za k=k0;k<=rr Yl){
X e0=gQ Zg+a Zf Zg,e1=gQ[sz+k]+d1,e2=gQ[2*sz+k]+d2,e3=gQ[3*sz+k]+d3;X p0 zZ e0,e1),p1 zZ e2,e3);J t=((p1>p0)<<1)ZO b6 Zg zZ p0,p1)+z Zf Zg+f;hO Zg|=t<<(i*2 zn}gC[l]=h?fs:0.;iz Zl=hO[l]zM k=l ZX k<=p Yl){X e0=gC X5,e1=gC[sz+Xa]+b[qS Y3]Zg,e2=gC[2*sz+Xa]+b[qS Yk]Zg,e3=gC[3*sz+Xa]+b[qS[3]]Zg;X p0 zZ e0,e1),p1 zZ e2,e3);iz[k-l]=hO Zg|((p1>p0)<<1)ZO gC Zg zZ p0,p1 zn++used;aN[v2][v3]=u;jR[v2][v3]=l;ca[v2][v3]=p zv X ae=fs;J h=ZW ZN 4 zg zc eZ[(i zX*sz-1]>ae)ae=eZ[(i zX*sz-1],h=i zJ h<0){hP=4;F fs;}ZN 4 zg v Xs d Za;out=qq Y7 n;t;--t zx where=er[(v Y3*B+v Yk)*C+v[3]]+v Zl;
#line 475 "ClockHaven-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zZ 1,YC g),jC=Yq g-YC g-co*(Yq c-YC c)-g*zy(Yq e-YC e);F jC zv qc hZ{J cv=8,dM,hH,all;X iR,b2 YE iQ(zx cN[4],c Y5{zr ae.Xl,j ze zb;j<c zh j zx z=cN Zd zJ aK Ye Zc||V Ye.r<=Xo zA}zc j==c zN c==4 zi cN[c++]=x zv zC}qs fD(ZG){X qu=zk zJ qu+.01 Yv||!iQ())F;qq=ae;zL eJ::gy(Z))F;J ay zs ZN eJ::q zg ay*=eJ::qp Za ZX J ee=ay<(qo-qu)*25.e6?n:zf n,cv);J dL ze ZN 20&&dL<2 YG+.005<qo zg{ac out;X bt=bp(ee,out,qo-.003 z3 hP)qk zh dM;all+=ee==n Zk bt>1.e-8&&Yq c<=B&&out zw>ag ZU){X a6=ag;qq=out;qV()zh hH;dL ze b2 Y0(Q+100000.*(n-1)ZY{zc ee==n zA ee zQ n,ee*2)zh dL zv iR=zk-qu zv qc bW{qP Bits=Zt;X qe(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)zl 1,g)))-c*be-zy r;}qg fP(ac&p){Bits used;zH{zr p.Xl X3 used Zc||Xo>i||Xj<i||(XC&~used).any()zi used zD x zn F p.c<=B;}}qc cc{qw J M=10,T=Yh M YK fT{J a,b,o,p,qu,l,r;}YK b4{ll c;J g,r,cF;}YK h4{J cF,v;}YK hT{J m zB L[M],R[M],bn[M],ds[M];fT q[M];aO bt[M][M]ZB ba,em[M][M];J dn,dp,jo[M+1]ZB O[T],P[T],cn[T],h5;J b7[M],qz[M+1];};J hz,cl,f6,iX,cU,eI,ia;X aH,dj YE iN(hT&d,zE Yp aY,J qR){Z8 m=d.m=aY zo zJ m<2||m>M YB bh Xe qB Xe fx XQ ed XF fill(bh,bh+N,-1);ZN m zg{J t=aY Za zJ t<1||t+qR-1>n||(i&&aY Xq+qR>t)zi zr ZK Zh,y=ZK[t+qR-1];bh XG bh Zf YI d.q Xs{x,y,XN+(qR>1?Xd o:0),XM+(qR>1?Xd p:0),t,zl Xo,Xd l-qR zX,zf Xj,Xd r-qR zX};d.ds Xs i&&aY Xq+qR==t;}z4 zx z=ZK Zd;qB Ye=j YE fixed=bh Ye<0;
fx Zd=fx Xx+(fixed?V Ye.o:0);ed Zd=ed Xx+(fixed?V Ye.p:0);}d.ba=a.c;d.dn=a.g;d.dp=a.e;d.h5 Zr x ze x<m zh x){qd&u=d.q Zc;J l=u.l,r=u.r,jZ Zr z zs z zd z)zc bh Ye<0){zc b8[u.a]Ye||b8[u.b]Ye)l zZ l,qB Ye zX Zk aK[u.a]Ye||aK[u.b]Ye)r zQ r,qB Ye-qR);}Z7 bh Ye!=x&&(b8[u.a]Ye||b8[u.b]Ye))jZ|=Yh bh Ye;d.bn XG jZ;d.L XG l;d.R XG r;d.h5+=u.p Zy k ze k<m Yl){Z8 t=aY Zg;d.em Zg XG ll(fx[t-1])*u.p+ll(ed[n]-ed[t+qR-1])*u.o;Xu={0,0};zL d.ds Zg)Xu=Xu+E[ZK[t-1]][u.a]Zk k+1==m||!d.ds[k+1])Xu=Xu+E[u.b][ZK[t+qR]]Zk l<=t&&t<=r)d.b7 Zg|=Yh x;}d.ba-=d.em Zc Zc;d.dn-=d.bt Zc Zc.g;d.dp-=d.bt Zc Zc.e Zk d.ds Zc){qd e=E[d.q[x-1].b][u.a];d.dn-=e.g;d.dp-=e.e;}ZJ ze y<x zh y)d.ba-=ll(d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cn Zl ze Z8 gX=(Yh m)-1 Zy qz zs qz<=gX zh qz){zr zp(qy)qz),k=qz^(Yh x)ZM&u=d.q Zc;d.O[qz]=d.O Zg+u.o;d.P[qz]=d.P Zg+u.p;d.cn[qz]=d.cn Zg Zy v=k;v;v&=v-1){z2&y=d.q[zp(qy)v)];d.cn[qz]+=zf ll(u.o)*y.p,ll(y.o)*u.p zn}F d.ba>=0&&d.dn>=0&&d.dp Z2}qg cJ(qa b4&a,qa b4&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qg dA(zW b4>&v,b4 a,J az){Ym b:v)zc cJ(b,a)){++cU;F Z;}size_t n ze Ym b:v)zL cJ(a,b))v[n++]=b;v.resize(n)Zk az>0&&n>=size_t(az)){qd key=[](qa b4&q)->X{F.000015*q.g-zy q.r-q.c*be;}ZM it=min_element(v zt v zz,[&](qd x,qd y){F key(x)<key(y zn)Zk key(*it)>=key(a)){++ia;F Z;}*it=v.back zq v.pop_back()zh ia;}zC}qg bp(ac&out,zE Yp aY,ZG,J az,J qR=2){
qa X qu=zk zJ qo-qu<.003 zi hT d{}Yi iN(d,a,aY,qR))F Z zh hz;Z8 m=d.m,gX=(Yh m)ZW zW zW b4>>h((Yh m)*m);zW h4>a8{{0,-1}};a8.reserve(4096);X qQ=a zw,ae=qQ;J bP ze b4 cS{}ZM push ZA(J qz,J x,b4 q){zc qz==gX){X aM=bW::qe(q.c,q.g,q.r z3 aM<=ae ZU)F;ae=aM;bP=a8 zo;a8 z1{q.cF,x});cS=q;}qx{qd&ib=h[qz*m+x]Yi dA(ib,q,az))F;a8 z1{q.cF,x});q.cF=J(a8 zo)ZW ib z1 q);}}ZB dd[M][M+1]Zv zI<m zP{dd Zd[m]=Yg 55 zM k=m ZW k Z2--k)dd Zd Zg=(d.b7 Zg&(Yh j))?zf d.em Zg Zd,dd Zd[k+1]):dd Zd[k+1];}qd fc ZA(J qz,YY,J y,YS rem,b4 v){qd e=Xu zJ k&&d.ds Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.em Zg Zc+d.O[qz]*d.q Zc.p;v.g+=e.g;v.r+=e.e ZB lower=d.cn[rem]+(d.O[qz]+d.q Zc.o)*d.P[rem]Zy d0=rem;d0;d0&=d0-1){lower+=dd[zp(qy)d0)][k+1]zJ v.c+lower>B)F;}zc v.c+lower<=B){++iX;push(gX^rem,x,v zn}Zy x ze x<m zh x)zc(d.b7 Zl&(Yh x))&&!d.bn Zc)fc(0,0,0,x,gX^(Yh x),{d.ba,d.dn,d.dp,0})YE fQ Zx za qz zs qz<gX zh qz){zc zk Yv||a8 zo>195000){fQ=Z;qk;}J qH=d.b7[zF(qy)qz)]&~qz,k=zF(qy)qz z3!qH zU++f6 Zy i=qH;i;i&=ZV){zr zp(qy)i z3 d.bn Zc&~qz zU Z8 rem=gX^(qz|(Yh x))Zy b=qz;b;b&=b-1){J y=zp(qy)b);YM v:h[qz*m+y])fc(qz,k,y,x,rem,v);}}}cl+=fQ;aH+=zk-qu;zL bP zi out=a Zy i=m X1){zL bP zi z2 z=a8[bP];z2 q=d.q[z.v];Yq a[aY Za]=Y9 zJ qR>1)Yq a[aY Za+1]=q.b;bP=z.cF;}Yq qK Zn bP||Yq c!=cS.c||Yq g!=cS.g||Yq e!=cS.r||!bW::fP(out)zi++eI;dj zZ dj,ae-qQ);zC}}qc ep{qw J g2=11 YK hQ{J to;float au;}YK gY{J n;J a[9];X v;};
qj dU{z5 at;X au;};J h9,eC,fb,hd,gb,fM,fV;X aH,dj;X qe(X G,ll eK,qa aO&e){F e.g-G*(be*eK+zy e.e zn zW dU>choose(zE J cm,X aP){qa X G zZ 1,a.g),jq=cm==0?.88:cm==1?.23:1.41;J P XQ O XF za k zs k zd k){zr ZK Zg;P Zg=P X5+XM;O Zg=O X5+XN;}zW pair<float,J>>qW;array<zW hQ>,N>dV ZM bB ZA(ZH){qa zr ZK Za,y=ZK Zd ZB o=O Xx,p=P[n]-P Zd Zk i<j)o-=XN;qx p-=XM ZB g4=ll(O Xq)*XM+ll(P[n]-P Za)*XN;F o*XM+p*XN-g4;};zH{zL(i&7)YG ZT qa zr ZK Za;z2 a6=E[ZK Xq]Zc+E Zc[ZK[i+1]];zW hQ>v;zK=Xo;j<=Xj zP zc abs(i-j)>1){Z8 l=ZK Xx,r=ZK[j+1],y=ZK Zd;qa qg a0=l&&XD[l],b0=r&&XC[r]Zk(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zU z2 e=E[l]Zc+E Zc[r]-a6;X au=qe(G,bB(i,j),e)+(1-jq)*G*be*bB(i,j)-14500.*(a0+b0);au+=cm==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j))Zk au>-45000.)v z1{j,float(au)});}qd eW=[](qd a,qd b){F a.au>b.au;}Zk v zo>g2){qD(v zt v YT+g2,v zz,eW);v.resize(g2 zn zL v zR){sort(v zt v zz,eW);qW ZZ(-v Zl.au,i);dV Xs qU(v zn}J fg zQ 27,J(qW zo)z3 J(qW zo)>fg)qD(qW zt qW YT+fg,qW zz);qW.resize(fg);sort(qW zt qW zz);zW dU>out,a6 ZM dA ZA(qa gY&b,X aM){z5 at(b.a,b.a+b.n);sort(at zt at zz);aM+=480.*b.n;YM&u:a6)zc u.at==at){u.au zZ u.au,aM);F;}a6 z1{qU(at),aM});}ZM jh=[](qd a,qd b){F a.v>b.v;};YM[_,u]:qW)zc zk<aP){zW gY>now{{1,{u},0.}},qr;float jE=-95000.f Zy d zs d<=7&&!now zR YG<aP zh d){qr Zu
Ym b:now)YM[j,au]:dV[b.a[d-1]]){zc j==u&&d>=3){++hd;dA(b,b.v+au);Y;}zc d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+au<jE zU gY v=b;v.a Yz=j;v.n=d ZX v.v+=au;qr z1 v)zh fb;}zc qr zo>11){qD(qr zt qr YT+11,qr zz,jh);qr.resize(11 zn now.swap(qr);}}qd qB=[](z2&a,z2&b){F a.au>b.au;};sort(a6 zt a6 zz,qB);Z8 ca=min<J>(17,a6 zo);gb+=a6 zo;ZN ca zg{zc zk ZT zc i<8)out z1 a6 Za);zK=i ZX j<ca zP{z5 v;set_union(a6 Za.at zt a6 Za.at zz,a6 Zd.at zt a6 Zd.at zz,back_inserter(v))Zk v zo<5||v zo>cc::M||v==a6 Za.at||v==a6 Zd.at zU qg dup=Z;Ym z:out)zc z.at==v){dup Zx qk;}zL dup)out z1{qU(v),.56*(a6 Za.au+a6 Zd.au)+2500.})Zk out zo>=27 zA}zc out zo>=27 zA}sort(out zt out zz,qB);F out;}qg fD(ac&out,zE J cm,ZG){qa X qu=zk zJ n<31||qo-qu<.025 zi++h9 ZM bb=choose(a,cm,zf qo-.010,qu+.047)z3 bb zR)F Z zh eC;ac ae=a YE good=Z;YY ze YM&[v,r]:bb){zc zk+.004 Yv||k>=10)qk Yl zh fM;ac p zJ cc::bp(p,a,v,zf qo,zk+.018),19,1)&&p zw>ae zw ZU){ae=p;good=ql zh fV;}}aH+=zk-qu;zL good zi out=ae;dj zZ dj,ae zw-a zw);zC}}qc cd{qw J i7=6 YK cC{J i zB j zB k zB e5 zB e6 ze ll al ze aO g{};X qB=-1e90;}YK jb{cC a[i7];J n ze};J iC,cl,gw,iU,dP,fv,dj,gH;Yr fM,links,rej;X bt,aH;qs qv(jb&b,cC x){YY zQ b.n,i7-1 z3 b.n==i7&&x.qB<=b.a Zg.qB)F Z3(k&&x.qB>b.a X5.qB)b.a Zg=b.a X5,--k;b.a Zg=x;b.n zQ i7,b.n zX;}aO qH(zE ZH){F E[ZK Xq][ZK Zd]-E[ZK Xq][ZK Za];}
aO qO(zE ZH,J w){F E[ZK[j+w-1]][ZK[i+w]]-E[ZK[i+w-1]][ZK[i+w]];}cC f0(zE qa ll*O,qa ll*P,ZH,J w){ll q=O[i+w-1]-O Xq,r=O[j+w-1]-O Xx,p=P[i+w-1]-P Xq,s=P[j+w-1]-P Xx ZB eK=(r-q)*(P Xx-P[i+w-1])+(p-s)*(O Xx-O[i+w-1])+r*p-q*s;aO e=qH(a YZ j)+qO(a YZ j,w)+qH(a,j,i)+qO(a,j YZ w);F{i,j,w,J(r-q),J(s-p),eK,e};}qg f1(cC a,cC b){za i:{a.i,a.j})zK:{b.i,b.j})zc i<j+b.k&&j<i+a.k)zC F Z;}pair<ll,aO>iv(zE cC x,cC y){ll c=x.al+y.al;aO e=x.g+y.g;J L Yk={x.i,x.j},R Yk={y.i,y.j}ZM ig ZA(J a0,J a1,J b0,J b1){F E[ZK[a1]][ZK[b1]]-E[ZK[a1]][ZK[b0]]-E[ZK[a0]][ZK[b1]]+E[ZK[a0]][ZK[b0]];}Zy p ze p<2 zh p)za q ze q<2 zh q){Z8 i=L[p],j=R[q],sign=(p==q?1:-1)Zk i<j){c+=ll(sign*x.e5)*y.e6 Zk i+x.k==j)e=e+ig(i+x.Xa,L[p^1]+x.Xa,j,R[q^1]);}qx{c+=ll(sign*y.e5)*x.e6 Zk j+y.k==i)e=e+ig(j+y.Xa,R[q^1]+y.Xa YZ L[p^1]);}}F{c,e};}X au(ll t,J g,J r){F(g?log(X(g)):-60.)-t*be-zy r;}qg fD(ac&out,zE X aP){zc n<24||zk+.009>=aP zi++iC;qa X t=zk,gV=t+.70*(aP-t),fn zZ 1,a.g),hN=zy fn,pay=fn*be ZM L=Yj>>(),R=Yj>>zq ll O Ze{},P Ze{};zH{O Xs O Xq+V[ZK Za].o;P Xs P Xq+V[ZK Za].p;}qd bI ZA(aO e){F e.g-hN*e.e;}Zy w:{7,1,13,3,21,5,34,9}){zc w*2+1>n||zk>=gV zU J l Xe r XA Zt eb Xe dk Ze Zy zm+w-1 zd i){Xr zs r Xs n-w+1 ZL w zP{zr ZK[i+j];Xr zZ Xr,Xo-j);r Za zQ r Za,Xj-j);eb Za zD x);dk Za|=XC;}}za zm+w*2 zd i){zc(i&7)==0 YG>=gV zA J z=w>=5?1:0;
zK zZ i+w Zq Xr);j<=r Za zP{zc i<XK||i>r Zd||(dk Zd&eb Za).any()zU++fM;cC q=f0(a,O,P YZ j,w);X v=bI(q.g)-pay*q.al;Y8(qH(a YZ j));qv((*L)Za Ye,q);Y8(qH(a,j,i));qv((*L)Zd Ye,q);Y8(qO(a YZ j,w));qv((*R)[i+w-1]Ye,q);Y8(qO(a,j YZ w));qv((*R)[j+w-1]Ye,q);}}}X a6=a zw,ae=a6 ZU YE eI=Z Zy k zs k<n Yl){zc(k&7)==0 YG+.0007 ZT YM&a0:(*R)Zg)YM&a1:(*L)[k+1])ZN a0.n zg zI<a1.n zP{cC x=a0.Xl,y=a1.XE Zk f1(x,y)zU++links ZM[eK,e]=iv(a,x,y);qa ll c=a.c+eK Zk c>B zU qa qg m0=a.c+x.al>B||au(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a6 ZU;qa qg m1=a.c+y.al>B||au(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a6 ZU;zL m0&&!m1 zU qa X v=au(c,a.g+e.g,a.e+e.e z3 v<=ae zU ac q=a ZM iT ZA(cC z){ZN z.k zg swap(Y9[z.i+i],Y9[z.j+i]zn;iT(x);iT(y);q.qK Zn q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}Zt aT YE cA Zx zH{zr Y9 Za zJ Xo>i||Xj<i||(XC&~aT).any()){cA=Z;qk;}aT zD x);}zL cA zU Z8 qX zZ x.k,y.k);dj zZ dj,qX);gH zZ gH,2*(x.k+y.k));dP+=m0&&m1;fv+=a.c+x.al>B||a.c+y.al>B;ae=v;out=q;eI Zx}}++cl Zk eI){++gw;bt zZ bt,ae-a6 zn aH+=zk-t;F eI;}}

qs d4(ZG zN zk Yv)F;qq=ae;Z9 io zq cb::init zq ZN 4096 zg{cL Xs-log(-log((i+.5)/4096.));cL[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zn X qu=zk,dD=im YF;ZF)Xf;J ce zB b9 ze ll fj zB hF zB iS zB jF zB aN ze X now=qu Z3(ql){zc(e4&15)==0||aD-aN>=250000){now=zk;aN=aD;}zc now Yv)F;X Yy/(qo-qu);qC qg gW=Z;zL gW&&ak>.38&&n>=39&&qo-now>.27){gW Zx ac q Zk ep::fD(q,ae,0,zf qo-.084,now+.164))&&q zw>ag ZU){qq=q;qV zq Z9 zI zd j)aR[zu Zd]=W[zu Zd][zu[j+1]];}Ya)F;Yy/(qo-qu);}qC qg fw=Z;zL fw&&ak>.60&&n>=31&&qo-now>.29){fw Zx ac q YE ik=cd::fD(q,ae,zf qo-.14,now+.107));
#ifndef SEAM_BLOCKS_KEEP
zc ik&&q zw>ag ZU){qq=q;qV()zh cd::iU;Z9 ZR zd k)aR[zu Zg]=W[zu Zg][zu[k+1]];}
#endif
Ya)F;Yy/(qo-qu);}dy::fZ(ak z3 dy::bx&&ak>=dy::jw){ac current=qq;X a6=ag;hZ::fD(qo);dy::final(qo);qq=ag>a6+1e-12?ae:current;Z9 ZF)Xf;dy::bx ze Ya)F;Yy/(qo-qu zn eN r{};r.af=aX(n zX;J jM=(ew&2)?aX(gu):3 ZL jM zh j zx d=aX(n zX ZM w=[](YY){F W[zu Zg][zu[k+1]];}zJ w(d)<w(r.af))r.af=d;}++e4;J lo=n,hi ze J ck=(ew&2)?jk+aX(ic):4+aX(14);cQ a8[64];zY hR dE;copy_n(zY iF,2,zY bA)ZM cW ZA(J e){zr zu[e],y=zu[e+1];J*p=&W Xn;dE.de(*p,-zY S*(1+zY now)zn;X T=(ew&1)?dD:aa*(im*(1.-ak)+.006*ak);ac fm,hq=qq;X hp=qq zw,hw=ag;X d9=-1e100;J aG ze aw::fU ah{};Y2 hW wait{},b2{}YE bM=Z,dY=Z,jV=Z,eo=Z,contains=Z YE c6=Z,bH=Z zM k ze k<ck Yl){r.beta=(k+1==ck)?0.:i6+fN()*(i2-i6);r.eG=aa*js*(1.-jD*ak)*fN zq r.d5=YC g*be;zY now=k;r.c2(wait,k+2<ck,k);r.scan Zn k&&bw&&a8 X5.b==a8 X5.c&&zY bA Zl&&aX(100)<dQ){qd p=&a8 X5 Zk bw>1){bB<1>(r,p);bB<-1>(r,p ZY zc Yc 1)bB<1>(r,p);qx bB<-1>(r,p Yx aX(100)<eB&&((Yc 1)?bB<1>(r):bB<-1>(r)))++eu zJ k)h3::jz(r.af,r.aq)Zk ah.cA){qP qc aw zh gc;X cT=ah.aH+zl 0.,r.aq)YE back=cT+dK YF<ah.g5+h3::h8(ah.bv z3 cr==2)back=back&&k<=2 Zk cr==3)back=back&&ak>.42 zJ back){++gj;ah.reverse(dE);wait=b2;bM=jV;dY=eo;--k;c6 Zx r.qU=ah.other;r.qr=ah.bv;r.aq=ah.g5;r.qM=-1.e100 zh ah.qh;}ah.cA=Z;}zc r.aq<-1e10 zA X qA=qq Z4 J gd=dE.used;zY now=k;b2=wait;jV=bM;eo=dY;bM|=dY;cQ q=r.qU;a8 Zg=q;q.hg zq
cW(Y9);cW(q.b);cW(q.d z3 q.b!=q.c)cW(q.c);lo zQ lo,Y9);hi zZ hi,q.d);q.apply()zh ek ZM c5 ZA(J i zx&w=W[Xp][zu[i+1]];dE.dO(w);aR[Xp]=w;};c5(Y9);c5(q.d);c5(Y9+q.d-q.c z3 q.b!=q.c)c5(Y9+q.d-q.b);qV zq r.af=r.qr Zk(Y2 cr&1)&&k+1<ck)dY=wait.apply(q,r.af);X val=qq Z4 cb::sample(r.af,val)Zk val>d9){fm=qq;d9=val;aG=k ZX bH=c6;contains=bM zJ c6)++aw::eI;}zc aw::cr&&ah.qh<aw::f9&&r.aq-r.qM<aw::hB YF&&k+1<ck){X aH=(val-qA)*av zJ aH<r.qM-aw::gv YF){ah.bg=q;ah.other=r.br;ah.qQ=gd;ah.aH=aH;ah.bv=r.aI;ah.g5=r.qM-aw::ij*r.eG*3.;ah.cA=ql zv zc(ek&63)==0||aD-aN>=250000){now=zk;aN=aD zJ now Yv zA}zc ew&4){X dm=(val-hp)*av-zf 0,W[zu[r.af]][zu[r.af+1]])Zk(Y2 cr&4)&&k+1<ck)dm+=wait.hv Zn dm<-(gz YF+es*T)&&!ah.cA)qk zv dE.i1 Zn cb::qh)cb::cV(cb::qh>=ck)zh b9 Zk aG&&d9>hp+T/av*ho[Yc 65535]){qq=fm zJ d9!=hp){++ce;hF+=aG;}qx++jF Zk ag>hw){++fj zJ contains)++Y2 gi zJ bH)++aw::ex zv qx{++iS;qq=hq;}zc(ew&1)&&b9>=f4){X target=jr*pow(1.-ak,f3)+eF;dD=qN(dD*exp(ej*(target-X(ce)/b9)),.004 YF,jL YF);ce=b9 ze}zc(ew&8)&&qq zw<ag-24.*T/av){qq=ae;lo ze hi=n;}zc hi>lo zN(hi-lo)*12>n)Z9 qx bJ(lo Zq hi)Z5 lo;i<=hi zg Xf;}cb::sync(zn}qc jc{qP qc dy;J cH Xe dZ Xe eh Xe first Ze Xe ht[gZ*8]ZB c1 Xe dM,ay,eU,i0;bN by Ze YK bO{ll qe;U qL;J aW,k;}aj[gZ*2];J cj(J t,qa bN&ao zx d=t ZW zb;;zx b=first Zh Yz,cz ze ZN 8 zg cz+=__builtin_popcountll(ao.Xl&by Zm.Xl);J qh=t-1-(b-eh Zm)+cz zJ qh==eh Zm)F b zJ qh<0||qh>=d)F 0;d=qh zv
qg bp(ZG,J az,qg aA,ll bl){++dM;a4*ax=GA,*qr=GB;a4&a2=ax Zl;a2 Zv J qB Xe l Xe o Xe p Xe freq XF zH{cH Za YI o Xs aA?Xi p:Xi o;p Xs aA?Xi o:Xi p;}sort(cH Zq cH X8[&](YS y){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});ZF){cnt Za ze bn Za Zv qF Za Zv by Za Zv}U bq zB cx=479811351 ZB c7=dS;op Zl Y5{zr cH Za;qB Zc YI dZ Xs aA?YP Xo:Xj;Xr=aA?YP Xj:Xo;++freq[dZ Za];qF[Xr]zD i);by[dZ Za]zD i z3!(i&31))a2.aZ[i/32]=bq;op Xs(U(p Zc)<<32)+o Zc;c7+=ll(J(bq))*p Zc;bq+=op Za;cx^=cx<<13;cx^=cx>>7;cx^=cx<<17;b3 Xs cx;a2 Y4 zD i);a2.qL^=b3 Za;}zH{zr cH Za;c1 Za ze Z6 i zh j zx y=cH Zd zJ dZ Za<=XK||(aA?b8 Xn:aK Xn))c1 Za+=o Zc*p Zf-o Zf*p Zc;}c7+=c1 Za;z2&qI=aA?XZ Xw Zk qI zR)a2.aS zD i)zM y:qI){J j=qB Zf Yi bn Za.cq(j)){bn Za zD j);gm Zd[cnt Zd++]=i zv freq Za+=freq Xq;eh Xs i-freq Za ZL 8 zP{qF Za.XE|=qF Xq.XE;by Za.XE|=by Xq.XE zv zc c7>bl zi za t=n;t;--t)za d ze d zd d)first Zh Yz=eh Zh<=d?t:first[t+1]Yz;ZD);table Zd Zg=table Zd[k&(Xa)]+(i<=n?op Za:0 zn J qh=1,sz=8 Z3(sz<8*az)sz*=2;aL Zl.dc=c7 zM zT zN zS J num ze ll dv=bl;qY(ht,0,sz*qG(J))ZM gM ZA(){++i0;qD(aj,aj+az,aj+num,[](Z1 a,Z1 b){F a.qe==b.qe?a.qL<b.qL:a.qe<b.qe;});dv=aj[az].qe;num=az;qY(ht,0,sz*qG(J))ZL num zh j zx u=aj Zd.qL&(sz-1)Z3(X7)u=(u zX&(sz-1);X7=j+1 zv zM g ze g<qh zh g){zL(g&63)&&zS qd&z=ax[g];J b=cj(t,z Y4)zh ay;ZN 8 zg{
U qz=z.aS.Xl&qF Zh.Xl&by Zm.Xl Z3(qz zx k=i YV(qz);qz&=qz-1 zh eU;U a=qA(z,k)ZB bE=ll(J(op Zg))XI-c1 Zg ZB v=aL[g].dc+bE zJ v>dv zU U qL=z.qL^b3 Zg;J u=qL&(sz-1)Z3(X7){qd&a6=aj[X7-1]zJ a6.qL==qL){bN x=z Y4,y=ax[a6.aW]Y4;x.he(k);y.he(a6.k);zL memcmp(&x,&y,qG x)zA}u=(u zX&(sz-1 zn zL X7){X7=++num;aj[num-1]={v,qL,g,k};}Z7 v<aj[X7-1].qe)aj[X7-1]={v,qL,g,k}zJ num==az*2)gM(zn}}zL num zi zc num>az)gM zq qh=num ZL num zP{qd u=aj Zd;YY=u.k;links Zh Zd=(u.aW<<9)|k;aL Zd.dc=u.qe ZM&y=qr Zd;y=ax[u.aW];y.qL=u.qL;y Y4.he(k);y.aS.he(k)zM d ze d<cnt Zg zh d){J v=gm Zg Yz Yi y Y4.aV(bn[v]))y.aS zD v zn za d=(k>>5)ZX d<=n/32 zh d)y.aZ Yz-=op Zg;}swap(ax,qr zn ac q=qq Z5 n,h ze i;--i zx z=links Za ZS;Y9[aA?YP i:i]=cH[z&511];h=z>>9;}q.qK Zn q.c!=aL Zl.dc||q.c>bl zi qg aT XF zH{zr Y9 Za Yi x||x>n||aT Zc||Xo>i||Xj<i zi ZJ Xw)XB Zx}qq=q;qV zq zC}qs find(ZG){za az:{128,1024,4096})za r ze r<2 zh r){zc ai||zk Yv)F;bp(qo,az,r,az==128?an.c:B zn}}qc jd{qP qc dy YE iA(Yp p,J*qA,J*bX,ZG,ac&res){qw J Q=11;J n0=p zo,q zB l[Q]Yw a[Q]Xe o[Q]XQ cD XQ aC XQ dg Ze[Q]Zv U bU[Q],hu zs{qP qc eJ zM zj n0 Zs{a7 Xs hM Xs bQ Za ze zK=i ZX j<=n0;j ZI aK[Yt[p Xq]][Yt[p Xx]])target Za[bQ Za++]=j;}za i=n0;i;--i)++aN,cR(i)zM zj n0 Zs zc a7 Za)hM[a7 Za]=i Zy zj n0 Zs zL a7 Za zN q==Q zi zK YI j;j=hM Zd zx y=Yt[p Xx];
o[q][l[q]+1]=o[q][l[q]]+Xd o;a[q][l[q]++]=y;}q++zv J first XQ c7 Xe qW Ze zM k ze k<n0;k zV{zc k)cD Zg=cD X5+(p Zg!=p X5 zX zJ k&&cD Zg!=cD X5)first[cD Zg]=k;aC[cD Zg]=k;zr Yt[p Zg];c7 Zc ze qW XG n0 ZW qn(c7 Zc<n0&&!cg[c7 Zc].cq(x))c7 Zc++Z3(qW Zc>=0&&!cg[qW Zc].cq(x))qW Zc--;}zc q<2 YB m=cD[n0-1],D zB i9[Q][Q];XH{bU Xs hu zJ hu>(~U(0))/(Xr zX zi hu*=Xr+1 ZL i;j zV i9 Xh=D,D+=(Xr zX*(XK zX Zy k:p)ZJ ze y<Xr;y ZI b8[Yt Zg][Xl Zf])dg[Yt Zg]Xs y ZX}qa ll fR=Yg 60 Zk ll(D)*(m zX>1300000||m>12||ll(n0 zX*D>4500000 YB qQ[Q],qR ze XH qQ Xs qR,qR+=Xr ZX Yn d((m zX*D),f((m zX*D),al(m*qR*q),mu(al zo)ZB hC XF qd bZ ZA(J b,J i,J s,J j){F((b*qR+qQ Za+s)*q+j zn ZM dq ZA(YY,J i,J s,J j,J t zx y=Xl ZC ZM&x=V Zf YE fail=dg Zf Zd>t||zl{s+t,c7 Zf,first[cD Zg]})>zf{s+t+n0-Xr-XK,qW Zf,k});F 4000000000LL*fail+ll(o Za ZC+qA Zg+(q-1)*o Zd Zh)*x.p+ll(bX Zg)*x.o;}zM b ze b<m;b zV{J v=aC Zm;J gp=bX[v]-bX[v+1],go=qA[v+1]-qA[v];XH{ll x Zr z zs z<=Xr;z zV{qd&u=V[Xl[z-1]];x+=ll(gp)*u.o-ll(go)*u.p X6 j)al[bZ(b YZ z,j)]=-x zv}J bx=m?20:0 Zy it ze it<=bx;it zV{fill(d zt d zz,fR);fill(f zt f zz,fR);fill(mu zt mu zz,fR)Zy zm<q Zs zI<i;j++zx w=XK Zq h=i9 Xh;d[h+D*m+Xr*w+XK]=f ZS Zr b=m;b Z2 b--)za s=Xr;s Z2 s--)za t=XK;t Z2 t--zx r=h+D*b+s*w+t,k=aC Zm ZB&v=d[r]Zk b<m)v=d[r+D]+al[bZ Xz]+al[bZ(b,j,t,i)]zJ s<Xr)v zQ v,d[r+w]+dq(k YZ s,j,t));
zc t<XK)v zQ v,d[r+1]+dq(k,j,t YZ s)Yx it<bx)za b ze b<m;b zV ZQ<=Xr;s zV za t ze t<=XK;t zV{J r=h+D*b+s*w+t,k=aC Zm,u=bZ Xz,v=bZ(b,j,t,i z3 s<Xr)f[r+w]zQ f[r+w],f[r]+dq(k YZ s,j,t))Zk t<XK)f[r+1]zQ f[r+1],f[r]+dq(k,j,t YZ s))ZB z=f[r]+al Zj+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZS;mu Zj zQ mu Zj,z);mu[v]zQ mu[v],z Yx zS}za b=m ZW b Z2 b--zx dI=aC Zm ZX Yn u(qR),cG((q zX*(dI zX,fR),gn(cG);XH ZQ<=Xr;s zV{zI<q;j ZI j!=i)u[qQ Za+s]-=al[bZ Xz];}J W=dI ZX cG Zl=gn[q*W]Zr k ze k<q;k zV ZJ ze y<=dI;y++zx a=k*W+y,z=(q-k)*W+y zJ cG Yu!=fR)ZQ<=zf l Zg,dI-y);s zV cG[a+W+s]zQ cG[a+W+s],cG Yu+u[qQ Zg+s]z3 gn Ye!=fR)ZQ<=zf l[q-1-k],dI-y);s zV gn[z-W+s]zQ gn[z-W+s],gn Ye+u[qQ[q-1-k]+s]zn hC Zm=hC[b+1]+cG[q*W+dI]zJ it==bx zU XH ZQ<=Xr;s zV{ll h=fR Zy v ze v+s<=dI;v ZI cG[i*W+v]!=fR&&gn[(i zX*W+dI-s-v]!=fR)h zQ h,cG[i*W+v]+gn[(i zX*W+dI-s-v]z3 h==fR zU ll hJ=h+u[qQ Za+s]-cG[q*W+dI]X6 j)hJ+=mu[bZ Xz]X6 j){YY=bZ Xz ZB z=(hJ/q-mu Zg)/(m zX;al Zg+=z zJ abs(al Zg)>(Yg 45)zi}}}}Yn().swap(f);Yn().swap(d);Yn jf((n0 zX*D)zM zm<q Zs zI<i;j zV{J w=XK Zq h=i9 Xh zM k=n0 ZW k Z2 k--zx b=cD Zg,jv=aC Zm==k&&b<m Zy s=Xr;s Z2 s--)za t=XK;t Z2 t--zx r=h+D*k+s*w+t ZM get ZA(YS y){F jf[D*(k zX+h+x*w+y]+(jv?al[bZ(b YZ x,j)]+al[bZ(b,j,y,i)]:0LL zn ZB z=get(s,t)Zk k==s+t+n0-Xr-XK)z+=4000000000000LL;
zc s<Xr&&cg Zg.cq(Xl ZC)&&dg[Xl ZC]Zd<=t)z zQ z,get(s Zq t)+dq(k YZ s,j,t))Zk t<XK&&cg Zg.cq(XE Zh)&&dg[XE Zh]Za<=s)z zQ z,get(s,t zX+dq(k,j,t YZ s));jf[r]=z zv zc zS}qj b4{ll aH;U key;J qS,aW;};zW b4>b6={{0,0,0,-1}};J ht zQ n0+2,19);z5 index(Yh ht);zW pair<ll,J>>cX={{0,0}};J num ze qn(!cX zR){pop_heap(cX zt cX zz)ZM[f,g]=cX.back zq cX.pop_back Zn b6[g].qS<0 zU b6[g].qS=~b6[g].qS Yi(++num&255)&&zS b4 qq=b6[g];J x[Q],k zB fn ze XH x Xs YC key/bU Za%(Xr zX,k+=x Za,fn+=o Za[x Za]zJ k==n0){res=an Z3(k)res.a[p[--k]]=~b6[g].qS,g=b6[g].aW;zC}XH zc x Za<Xr){J y=Xl[x Za]Yi cg Zg.cq(y)zU qg ok Zx zI<q;j ZI x Zd<dg Zf Zd)ok=Z;zL ok zU U key=YC key+bU Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z3(XW&&b6[XW].key!=key)h=(h zX&((Yh ht)-1)ZB eK=YC aH+ll(fn+qA Zg)*Xd p+ll(bX Zg)*Xd o Yi XW zN b6 zo>=200000){F Z;}XW=b6 zo;b6 z1{Yg 60,key,0,0}zn J id=XW ZM&u=b6[id]zJ u.qS<0||u.aH<=eK zU u={eK,key,y,g};J z0=k+1==n0?m:cD[k+1],h0=D*(k zX ZB ip=eK*(q-1)+hC[z0]zh x Za Zy z zs z<q;z zV zI<z;j zV ip+=jf[h0+i9 Ye Zd+x Ye*(XK zX+x Zd];--x Za Zk cX zo>=450000 zi cX ZZ(-ip,id);push_heap(cX zt cX zz zn}F Z;}ll ay,eU;J iy,f5 YE jx(Yp p,ZG zx m=p zo zJ m<=1)zC J qB Xe qA Xe bX Xe lo Xe hi XA bN all;zH qB[Yt Za]=i Zy i:p)all zD Yt Za);U qL zB random=37499816439ULL ZL m zP{zr Yt[XV],l=Xo,r=Xj;bn Zc Zv ZJ Xw)zc YR(y))bn Zc zD y);qx l zZ l,qB Zf zX;
ZJ:XZ)zL YR(y))r zQ r,qB Zf-1);lo XG l;hi XG r zM t ze t<m zh t)zc l<=p Zh&&p Zh<=r)cg Zh zD x)YD<<13 YD>>7 YD<<17;b3 XG random;qL^=random;}J o zB w Y5 zL YR(Yt Za))w+=V[Yt Za].p Z5 1,t ze i zd i){zr Yt Za Zk YR(x)){qA Zh=o;bX[t++]=w;}qx o+=XN,w-=XM;}ac q zJ iA(p,qA,bX,qo,q))goto gg;{bN jS Ze={}zM z:p zx y=Yt Ye zM h:p){zr Yt ZS Zk y==x||hi Zc>hi Zf||b8 Xn||b8 Zf Zc zU qg ok Zx za a:Xd suc)zc YR(a)&&!XD Yu&&lo Yu<=hi Zc){ok=Z;qk;}zL ok zU J a=Xd o-XN,b=XM-Xd p ZB d=ll(Xd o)*XM-ll(XN)*Xd p zJ a<0||b<0 zN d<=0||m>96 zU za YN n&&d>=0 zh t)zc t!=x&&t!=y zx g8=YR(t)?lo Zh:qB Zh,ca=YR(t)?hi Zh:qB Zh Zk ca>zl lo Zc,lo Zf)&&g8<hi Zc)d+=zf 0LL,ll(a)*V Zh.p+ll(b)*V Zh.o zn}zc d>0||(d==0&&x<y))jS Zf zD x Yx zS}qj gx{bN ao;U h;J bu ZB val;};zW gx>a,b;zW qy>trace;qC J el[Yh 17];J qu XA a.assign(1,gx{all,qL,0,0});trace Zu za t ze t<m zh t){qu Zh=trace zo zJ qu Zh>12000000 zi qY(el,0,qG el);b Zu zI<(J)a zo zP{zL(++ay&63)&&zS qd&u=XE;bN aS Zy z ze z<8 zh z){U f=u Y4.a Ye&cg Zh.a Ye Z3(f zx y=z YV(f);f&=f ZW zL u Y4.aV(bn Zf))aS zD y zn}za z ze z<8 zh z){U f=aS.a Ye Z3(f){J y=z YV(f);f&=f-1 zJ aS.aV(jS Zf))Y zh eU ZB qe=u.val+ll(u.bu+qA Zh)*Xd p+ll(bX Zh)*Xd o;bN ao=u Y4;ao.he(y);U h=u.h^b3 Zf;J id=h&131071 Z3(el[id]){qd&v=b[el[id]-1]zJ h==v.h&&!memcmp(&v Y4,&ao,qG ao)zA
id=(id zX&131071;}zL el[id]zN b zo==65536 zi b z1{ao,h,u.bu+Xd o,Yg 61});el[id]=b zo;trace z1 0 zn YY=el[id]-1 zJ qe<b Zg.val)b Zg.val=qe,trace[qu Zh+k]=(j<<9)|y zv}zc b zR zi a.swap(b zn q=an Zy i=m-1,k ze i Z2--i){qy h=trace[qu Za+k];Y9 XY=h&511;k=h>>9 zv gg:q.qK zq J aT XF zH{zr Y9 Za X3 aT Zc||Xo>i||Xj<i zi ZJ Xw)XB zs}zc q.c<an.c){qq=q;qV(zn zC}qs fD(ZG){zW zW J>>bm(1);zH bm Zl z1 i)Z3(!bm zR YG<qo){qd p=qU(bm.back());bm.pop_back zq J m=p zo,a zB b zB ae ze ZN m zg{J lo=n,hi ze zK YI j<m zP{qd&v=V[Yt[XV]];lo zQ lo,v.l);hi zZ hi,v.r)Zk i&&lo<=p Xq zA zc j+1<m&&hi>=p[j+1]zU J d zQ j+1-i,m-Yb+i z3 d>ae)ae=d,a=i,b=j+1 zv zc ae){bm ZZ(p YT+a,p YT+b);p.erase(p YT+a,p YT+b);bm z1 qU(p)ZY{++iy ZL m zP cg Zd Zv f5+=jx(p,qo zn}}}qc je{J cU ze qg bE(YS y){F Xj<Xd l||(XD&b8 Zf).any(zn qs fD(){zO){cU+=erase_if(XZ,[&](J y){F bE(x,y zn);erase_if(Zb aZ,[&](J y){F bE(y,x zn zn}}qc SP{qj bV{J O,P;z5 v;};J jA,jH,fC YE qA(qa bV&a,qa bV&b){F ll(a.P)*b.O>ll(b.P)*a.O;}zW zW J>>ci(Zt ao,qg hc){zW zW J>>z Z3(ao.any()){size_t x=ao._Find_first zq ao.qE(x);z ZZ(1,x)ZM&v=z.back zq zb size_t i ze i<v zo zg{J u=v Za ZM qz=b8 Zj|aK Zj;qz=(hc?qz:~qz)&ao;ao^=qz;zb size_t y=qz._Find_first zq y<N;y=qz._Find_next(y))v z1 y);}}F z;}qg bp(Yp fl,zW bV>&out,ZG){zc zS++fC zJ fl zo==1){zr fl Zl;out z1{XN,XM,{x}});zC}
Zt qz zM x:fl)qz zD x)ZM z=ci(qz,ql)YE cs=z zo>1;zL cs){z=ci(qz,Z z3 z zo==1 zi sort(z zt z zz,[](Yp a,Yp b){F aK[a.front()][b.front()];})zh jH;}qx++jA;Ym v:z){zW bV>p Yi bp(v,p,qo)zi YM&j:p){out z1 qU(j))Z3(!cs&&out zo>=2&&qA(Yq back(),out[out zo-2])){bV b=qU(Yq back());Yq pop_back zq qd&a=Yq back zq a.O+=b.O;a.P+=b.P;a.v.insert(a.v zz,b.v zt b.v zz);}}}zc cs)stable_sort(out zt out zz,qA);zC}qg jy(ac&q,ZG){zO)zc Xo>1+(J)XC.qh()||Xj<n-(J)XD.qh()zi z5 z(n);iota(z zt z zz,1);zW bV>eY;zL bp(z,eY,qo)YB p zB at XF Ym b:eY)za x:b.v){at XG++p;Y9[p]=x;}zc p!=n zi zO zN at Zc<Xo||at Zc>Xj zi ZJ:XZ)zc at Zc>=at Zf zi}q.qK zq zC}qs dR(zN n<20)F;ac z zJ jy(z,zk+.014)&&z.c<=B){qq=z;qV(zn}}

qc ap{qP Bits=Zz Zt YK dz{Bits set;J qp,i5,u,v;}YK g3{J fo zB df zB a3=-1,fp zB iG zB fO zB dt zB bad zB cM zB gR zB eE zB jB ze Yr iP ze Bits fE{};};qC Bits pa Xe pb XA qC g3 aQ;qC qg cI(ac&z){Bits aT zM k zs k<=n;k zV{zr z.a Zg X3 aT Zc||Xo>k||Xj<k zi ZJ Xw)XB Zx}z.qK zq F z.c<=B;}qC Zz zW dz>fp(zE qa ac&b){Zz zW dz>out;pa Zl.Z9 pb Zl.Z9 za zj n Zs{pa Xs pa Xq;pb Xs pb Xq;pa Za zD ZK Za);pb Za zD b.Xl zn J hn[]={5,3,7,1,9,4,6,2,8}zM ez:hn zx t=Zz qN(n*ez/10,1,n-1)zM h:{0,Zz zl 1,n/32),Zz zl 1,n/14)})za s:{1,-1}){zL h&&s<0 zU J u=Zz qN(t+s*h,1,n-1),v=Zz qN(t-s*h,1,n-1)zM w ze w<2;w zV{Bits q=w?(pa Zj|pb[v]):(pa Zj&pb[v]);YY=(J)q.qh Zn k<2||k>n-2||q==pa Zg||q==pb Zg zU qg dup=Z;Ym m:out)zc m.set==q){dup Zx qk;}zL dup)out z1{q,k,w,u,v}zn}}F out;}qC qg cM(ac&out,qa ac&fh,qa ac&hl,ZG,qg cf=ql,qg jI=Z,qg iH=Z){aQ={}zJ n<5||zk+.0003 Yv zi ac a=fh,b=hl,q=fh Yi cI(a)||!cI(b)||Zz equal(ZK Zq ZK X8 b.a zX zi qd ms=fp(a,b);aQ.fp=(J)ms zo;X cj=cf?-1e88:a zw+1e-14 YE ok=Z;J seq ze Ym m:ms zN zk+.00025 Yv zA YY=m.qp;qa Bits&set=jI?((seq++&1)?pb Zg:pa Zg):m.set;J e8=(J)Zz zf(set^pa Zg).qh(),(set^pb Zg).qh())/2;aQ.fo=Zz zl aQ.fo,e8)zM l ze l<2;l zV za r ze r<2;r++zx i zB j=k;qa ac&aZ=l?b:a,&gn=r?b:a zM YN n;t zV{zr aZ.a Zh,y=gn.a Zh zJ set Zc)Y9[++i]=x Yi set Zf)Y9[++j]=y;}++aQ.iG;aQ.iP+=2*n zJ i!=k||j!=n){++aQ.bad;Y;}
qg j2 Zx J aG Zr YN n;t zV{zr Y9 Zh;j2&=Xo<=t&&t<=Xj;aG+=x!=ZK Zh;}zL j2)Y zh aQ.fO;q.qK Zn q.c>B)Y zh aQ.dt Zk aG<2 zU aQ.df=Zz zl aQ.df,e8);X qe=q Z4 zL cf&&qe<=a zw+2e-14)Y zJ iH zN e8<aQ.a3||(e8==aQ.a3&&qe<=cj+1e-14)zU}Z7 qe<=cj+1e-14 zU ac v=q Yi cI(v)||v.g!=q.g||v.e!=q.e||v.c!=q.c){++aQ.bad;Y;}cj=q Z4 out=q;ok=ql zh aQ.cM;aQ.gR=k;aQ.eE=m.i5;aQ.a3=e8;aQ.jB=l*2+r;aQ.fE=set zv F ok;}}

qc aF{qj fT{J t,ea,g,e ZB c;}YK dz{fT a XA J gG,x,at;}YK h2{J qH zB qO zB jW zB gP zB bad zB iw zB over zB i8 zB seam zB li zB ri ze};qC dz menu Yk[3];qs i3(dz&m,qa ac&p,J at,J gz,qg qH){J lo=qH?1:gz Zq hi=qH?gz:n,x=p.a[at],qQ=qH?gz:gz ZX m.gG zs m.at=at;m.x=x;m.a Zl={at,p.a[qQ],0,0,0}Zy ie:{-1,1}zx a XA copy_n(p.a,n+2,a)ZB c ze aO d{}Z5 at,j;(j=i+ie)>=lo&&j<=hi;i=j){J u zQ i,j),y=XE,a0=a Zj,b=a[u+1]zJ j<Xo||j>Xj||i<Xd l||i>Xd r||b8 Zm[a0]zA c+=ll(V Zm.o)*V[a0].p-ll(V[a0].o)*V Zm.p;d=d+E[a[u-1]]Zm+E Zm[a0]+E[a0][a[u+2]]-E[a[u-1]][a0]-E[a0]Zm-E Zm[a[u+2]];swap(a Zj,a[u+1]);m.a[m.gG++]={j,a[qQ],d.g,d.e,c};}}}qs bK(ac&z,J p,J t zN p<t)rotate(z.a+p,z.a+p Zq z.a+t zX zJ p>t)rotate(z.a+t,z.a+p,z.a+p+1 zn}qc cP{qP I=__int128_t YK dw{aF::fT x;J at;I wt;X aM;}YK eO{J jY Yk{},fm Yk{},qX zB gJ zB iO zB ha zB jt ze};qs front(zW dw>&v){sort(v zt v ZE{qd&p=a.x,&q=b.x zJ p.ea!=q.ea)F p.ea<q.ea zJ p.c!=q.c)F p.c<q.c zJ p.g!=q.g)F p.g>q.g zJ a.wt!=b.wt)F a.wt<b.wt;F a.at!=b.at?a.at<b.at:p.t<q.t;});zW dw>out;Yq reserve(v zo);z5 a5;zW I>ft;ZN J(v zo);zx j=i ZX qn(j<J(v zo)&&v Zd.x.ea==v Za.x.ea)++j;a5 Zu za k YI k<j;k zV a5 z1 v Zg.x.g);sort(a5 zt a5 zz Z0);a5.erase(unique(a5 zt a5 zz),a5 zz);ft.assign(a5 zo Zq I X9 120);
za k YI k<j;k zV{qa dw&p=v Zg;J a=J(lower_bound(a5 zt a5 zz,p.x.g Z0)-a5 YT)ZX I c7=I X9 120 Y7 a;t;t-=t&-t)c7 zQ c7,ft Zh z3 c7<=p.wt zU out z1 p)Y7 a;t<J(ft zo);t+=t&-t)ft Zh zQ ft Zh,p.wt zn i=j;}v.swap(out);}qg choose(ac&r,zE YY,J az,qg hA,X aP,eO&v){YL YB bZ Xe ix Yk Xe Xg ZC[nn ZC++]YI}zL nn Zl||!nn Y3 zi Xm<2;s zV{sort(X2{zr abs(bZ[r.Xl]-i)Xy});J num zQ nn ZC,az)ZL num;j zV{aF::dz XU Xk=dh ZC zo zJ hA)front(dh ZC)Xt}ll C=r.c,bC=C;J G=r.g,R=r.e,bG=G,bR=R;X ae=r Z4 qa dw*wl=nullptr,*wr=nullptr;Y6 l:dh Zl zN zk+.00006 ZT Y6 d:dh Y3){zc(++v.gJ&255)==0 YG+.00005 ZT qd&p=l.x,&q=d.x ZB c=C+p.c+q.c zJ c>B){++v.iO;Y;}aO ad=E[p.ea][q.ea]+E[aU Zl][aU Y3]-E[p.ea][aU Y3]-E[aU Zl][q.ea];J g=G+p.g+q.g+ad.g,e=R+p.e+q.e+ad.e Yi g zU X nv=log(X(g))-c*be-zy e zJ nv<=ae+1e-13 zU ae=nv;wl=&l;wr=&d;bC=c;bG=g;bR=e zv
zL wl zi ac p=r;aF::bK(p,wl->at,wl->x.t);aF::bK(p,wr->at,wr->x.t)zh v.ha Yi ap::cI(p)||p.c!=bC||p.g!=bG||p.e!=bR||p zw<=r zw+1e-13){++v.jt;F Z;}r=p;zC}J fG(ac&o1,ac&o2,ac&o3,qa ac&r,zE YY,X aP,eO&v){YL)F 0;J bZ Xe ix Yk Xe Xg ZC[nn ZC++]YI}zL nn Zl||!nn Y3)F 0;Xm<2;s zV{sort(X2{zr abs(bZ[r.Xl]-i)Xy});J num zQ nn ZC,12)ZL num;j zV{aF::dz XU Xk=dh ZC zo;front(dh ZC)Xt}

qj bO{J ls,ld,rs,rd,gK,gL;X sc ZB c;J g,e;};zW bO>eV;J ar=1024;Z8 l0=aU Zl,r0=aU Y3 ZM ng=[](X a,X b){F a>b+1e-13;};Y6 l:dh Zl zN zk+.00009 ZT Y6 d:dh Y3 zN(++v.gJ&255)==0 YG+.00006 ZT qd&p=l.x,&q=d.x zJ p.t==l.at&&q.t==d.at zU ll c=r.c+p.c+q.c zJ c>B zU aO ad=E[p.ea][q.ea]+E[l0][r0]-E[p.ea][r0]-E[l0][q.ea];J g=r.g+p.g+q.g+ad.g,e=r.e+p.e+q.e+ad.e zJ g<=0 zU X nv=log(X(g))-c*be-zy e ZM as ZA(YS t){F x==t?0:r.a Zc;};bO z={l.at,p.t,d.at,q.t,as(l.at,p.t),as(d.at,q.t),nv,c,g,e};eV z1 z z3(J)eV zo>=2*ar){qD(eV zt eV YT+ar,eV zz,[](Z1 x,Z1 y){F x.sc>y.sc;});eV.resize(ar zn}}zc eV zR)F 0 ZM jh=[](Z1 x,Z1 y zN x.sc!=y.sc)F x.sc>y.sc zJ x.c!=y.c)F x.c<y.c zJ x.ls!=y.ls)F x.ls<y.ls zJ x.ld!=y.ld)F x.ld<y.ld zJ x.rs!=y.rs)F x.rs<y.rs;F x.rd<y.rd;};sort(eV zt eV zz,jh);J cnt ze ac*hr[]={&o1,&o2,&o3};bO ik[3]ZM fK ZA(Z1 t){ac w=r;aF::bK(w,t.ls,t.ld);aF::bK(w,t.rs,t.rd z3!ap::cI(w)||w.c!=t.c||w.g!=t.g||w.e!=t.e zi zI<cnt;j ZI equal(hr Zd->a Zq hr Zd->a X8 w.a zX zi ik[cnt]=t;*hr[cnt++]=w;zC};zb Z1 t:eV)zc fK(t)zA zL cnt)F 0 Zy ge ze ge<3&&cnt<3;ge zV zb Z1 t:eV zN zk+.00005 ZT qg gE Zx zI<cnt;j++zx a6=J(t.gK==ik Zd.gK)+J(t.gL==ik Zd.gL z3(ge==0&&a6>0)||(ge==1&&a6==2))gE=Z;}zL gE)Y zJ fK(t)&&cnt==3 zA}F cnt;}qs fq(ac&r,zE YY,ZG,J cr,J&cnt,J&ey,J&eI){zc cr==0){za m ze m<4;m zV{eO w{}Yi choose(r,a,k,12,ql,qo,w)zA}F;}ac p[3];eO v{};cnt=fG(p Zl,p Y3,p Yk,r,a,k,qo,v);X qu=r Z4 J b2 ze
zc cr==1 zN cnt&&p Zl zw>r zw)r=p Zl;F;}zI<cnt;j zV{qg hf=XV zw<qu-1e-13;ey+=hf zJ cr==3&&hf)Y zJ XV zw>r zw+1e-13){r=XV;b2 ze}zc zk+.00014 Yv zU eO w{}ZM q=XV YE buy=choose(q,a,k,12,ql,qo,w z3 buy&&q zw>r zw+1e-13){r=q;b2=1+8*hf+j zv eI=b2;}}

qc c8{qs iW(X st,X en){X p=en-st zJ p<.04){dC(st,en,Z);d4(bz);F;}dC(st,st+.96*p,Z);ac bc=ae,a2=ae zJ bS&&ap::cM(a2,bc,bY,en,ql,Z,ql)zx a zB b zB c ze cP::fq(a2,bc,ap::aQ.gR,zk+.0062,2,a,b,c zn qq=ae=a2;ag=a2 Z4 ai Zx d4(bz);ac z=ae Yi ap::cI(z)||z.c!=ae.c||z.e!=ae.e||z.g!=ae.g||ae zw<bc zw){ae=bc;ag=bc.qe(zn}}J main(){read zq an.c=Yg 62;construct(0. z3 n>1){ZN 65536 zg ho Xs log((i+.5)/65536.);ZN 8&&(!ai||i<2)zg construct(fN()*.25 z3!ai)SP::dR zq zL ai){dT::f2 zq construct(0.,ql);zL ai){qq=an;gS(bz*.8 zn zL ai)hV::aE(bz*.81 z3!ai)jd::fD(bz*.26);zL ai)jc::find(bz*.68 zn qq=an;Z9 zL ai)dC(zk,bz,ql)Zk ai YG+.002<bz){je::fD zq qq=ae;Z9 iu(Q+n*85000.);X fr=.09;fk zq X now=zk;c8::iW(now,now+(bz-now)*fr zn}qd&res=ai?ae:an;

zH printf("%d%c",res.Xl," \n"[i==n]zn
