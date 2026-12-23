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
#define Za [i]
#define Zb V[x].
#define Zc [x]
#define Zd [j]
#define Ze [N]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi (po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])
#define Zj ;zc
#define Zk [u]
#define Zl [0]
#define Zm [b]
#define Zn zq zc
#define Zo -p.c*bf-zy p.e;dm[s]z1{p,z.at,I(500000)*p.c+I(B)*p.e,val}zn
#define Zp F a.aM!=b.aM?a.aM>b.aM:a.at!=b.at?a.at<b.at:a.x.t<b.x.t;
#define Zq qa qd&
#define Zr +1,
#define Zs ze za
#define Zt ;i zW
#define Zu bitset<N>
#define Zv .clear zq
#define Zw ={};
#define Zx =read zq
#define Zy =ql;
#define Zz ;za
#define ZA =[&]
#define ZB ;ll
#define ZC [s]
#define ZD zI<=n/8 zP za k zs k<256 zh k zx i=j*8+zp k
#define ZE zz,[](qa dB&a,qa dB&b)
#define ZF zG zd i
#define ZG X qo
#define ZH J i,J j
#define ZI zW zc
#define ZJ qd&
#define ZK za y
#define ZL a.a
#define ZM ;zI<
#define ZN ;qd
#define ZO zG<
#define ZP |((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
#define ZQ <-zY S/2
#define ZR za s ze s
#define ZS za k ze k
#define ZT [h]
#define ZU >=aP zA
#define ZV +1.e-13
#define ZW i-1
#define ZX -1;
#define ZY +1;
#define ZZ zn qw
#define Z0 std::
#define Z1 .emplace_back
#define Z2 ,greater<J>()
#define Z3 qa bP&
#define Z4 >=0;
#define Z5 ;qn
#define Z6 .qe zq
#define Z7 zM i=
#define Z8 zK zs j<
#define Z9 qw zc
#define Ya qa J
#define Yb qE zq
#define Yc j-1
#define Yd el()&
#define Ye beta*zl-250000,zf
#define Yf [z]
#define Yg D>0?
#define Yh 1LL<<
#define Yi 1<<
#define Yj zJ!
#define Yk make_unique<array<array<jd,2>,N
#define Yl [2]
#define Ym zh k
#define Yn zV ll>
#define Yo u.b=u.
#define Yp qa z4&
#define Yq out.
#define Yr long long
#define Ys az zQ az,
#define Yt an.a
#define Yu [a]
#define Yv >=qo
#define Yw ={},
#define Yx zn zc
#define Yy [d]
#define Yz (J i)
#define YA zi J
#define YB qq.
#define YC ;random^=random
#define YD ;qg
#define YE *aa
#define YF &&zk
#define YG bk<Z>(af,af+t,af+u);qw za u
#define YH =i;
#define YI <=qo zh
#define YJ ;qj
#define YK zc k<=0||k>=n||!r.g||r.c>B
#define YL t zs t<=
#define YM p[a+1]
#define YN n+1-
#define YO bU>0?
#define YP all.cr
#define YQ ak=(bm-qu)
#define YR J x,J
#define YS .qm()
#define YT *p=zu
#define YU *64+qt
#define YV template<qg reverse>qi qs
#define YW J k
#define YX ,i,
#define YY +=100.*(exp(ag)-exp(a7))/
#define YZ qi J
#define Y0 b6::
#define Y1 [1]
#define Y2 .ao
#define Y3 ze zH
#define Y4 zb qa dB&
#define Y5 zM t=
#define Y6 q.qB=v-bJ
#define Y7 q.a
#define Y8 k-1
#define Y9 f.qU.
#define Xa eL*jitter
#define Xb ;sort
#define Xc V Zf.
#define Xd Ze,
#define Xe aR[zu Za]=W[zu Za][zu[i+1]]
#define Xf nn Yl{}zM zj n Zt b2[ZL Za]=i zM zj n Zt zc(i>k)!=(b2[r.a Za]>k)zx s=i>k;ix
#define Xg Za Zd
#define Xh V Za.
#define Xi Zb r
#define Xj Y5(j?1:0);t<z.gL;t zW{qd p=z.a Zh;X val=X(p.g)/r.g Zo}v.j4 ZC
#define Xk a Za
#define Xl v.qX=nn Zl;zV dB>dm Yl;J aV Yl={r.a Zg,r.a[k+1]}zM s ze s
#define Xm Zc Zf
#define Xn Zb l
#define Xo zu Za
#define Xp [ZW]
#define Xq l Za
#define Xr Za=
#define Xs d.bu Zg Zc
#define Xt bS Za Ym zx j=target Za Zg zJ aU Zd==aN zU
#define Xu :Zb a2
#define Xv fs ZC=dm ZC zo Xb(dm ZC zt dm ZC ZE{Zp});
#define Xw [Yc]
#define Xx ,y=abs(b2[r.a Zd]-j);F x!=y?x>y:i<j;
#define Xy (b YX s,j)
#define Xz Ze;
#define XA zL aU Zf zi aU Zc
#define XB b9 Zc
#define XC aK Zc
#define XD a Zd
#define XE Ze Zw
#define XF Zc=
#define XG ZO q Zt
#define XH *J(a>>32)-ll(J(a))*J(op Zg>>32)
#define XI zc ix Zd>
#define XJ l Zd
#define XK [p Yu]
#define XL Zb p
#define XM Zb o
#define XN J a,J b,J
#define XO ;table Zd Zg=table Zd[k&(Y8)]+
#define XP pp Yy-pp Zm
#define XQ Ze Yw
#define XR V Zd.
#define XS b7+l,b7+p Zr fy
#define XT -=zY hI[aH]YE zJ ax&&h>qM-bF
#define XU z;aF::i6(z,r,ix ZC Zd,k,!s)
#define XV p Zd
#define XW index ZT
#define XX delta Zc
#define XY bm=zk zJ bm Yv
#define XZ [p Za]
#define X0 Zb suc
#define X1 Za Zk
#define X2 ZX i Z4--i
#define X3 ix ZC,ix ZC+nn ZC,[&](ZH)
#define X4 zJ x<1||x>n||
#define X5 az zA J qo zQ
#define X6 [Y8]
#define X7 ZM q;j ZI i!=
#define X8 zb Zq
#define X9 ht Zk
#define Wa +n Zr
#define Wb (1)<<
#define Wc &&ix Zd<=
#line 16 "ForkHaven-pass1.cpp"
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
#define qv constexpr
#define qw else
#define qx include
#define qy mask
#define qz unsigned
#define qA before
#define qB rank
#define qC nth_element
#define qD static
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
#define zV qb<
#define zW ++)
#define zX +1)
#define zY ab::
#define zZ =zl
#define z1 .qf(
#define z2 )zJ
#define z3 zK zs j zd j
#define z4 zV J>
#line 16 "ForkHaven-short.cpp"
qP qc std;qP ll=Yr;qv J N=508;X bA=4.52;qi X zk{F clock()*(1./CLOCKS_PER_SEC zn qc h3{char e8[Yi 16];zr 0,y ze YZ qr(zN x>=y){x ze y=(J)fread(e8,1,qG e8,stdin z2!y)F 0;}F e8[x++];}ll read(qg f=Z zx c=qr zq qn(c<=32&&c)c=qr zq ll a ze qn(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yx f zx k=1000;a*=k zJ c=='.'){c=qr zq qn(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zn}}F a zv uint64_t dW=14536031621304249141ULL;qi uint32_t el(){dW^=dW<<7;dW^=dW>>9;F(uint32_t)dW;}YZ aY(J n){F J((uint64_t(el())*n)>>32 zn qi X fS(){F(el()+.5)*0x1p-32;}qj aO{J g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qj eR{J l,r,o,p;z4 a2,suc;};J n,m ZB B,dX;X bf;eR V Xz J Q;aO E Ze Xz J cb Xd nt;Zu b9 Xd aK Xz J dl Ze YJ ac{J a XE ll c ze J g zB e ze qs qK(){c=dX;g=Q;e ze ll o Y3{zr Xk;c+=o*XL;o+=XM;aO s=E[a Xp]Zc;g+=s.g;e+=s.e zv X qe()qa{F(g==0&&n>1?-60.:log((X)zl g,1)))-c*bf-zy e zv qq,ae,an;X ag=-1e60 YD ai=Z;qs read(){qP h3::read;n Zx ll L Zx B Zx bf=1./B;zH{Q+=read(1);eR&h=V Za;h.o Zx h.p Zx dX+=L*h.p+read()*h.o;}zH z3)E Xg.g=read(1);zH z3)E Xg.e=read(1);m Zx za zj m zg{J u=read(),v Zx V Zk.suc z1 v);V[v].a2 z1 u zn J cnt Xz zH{Xh l Zx Xh r Zx zL(cnt Xr(J)Xh a2 zo))cb[nt++]YH}ZO n zg{zr cb Za;Xn zZ Xn,1+(J)XB.qh())Zz y:X0){Xc l zZ Xc l,Xn zX;b9 Zf|=XB;b9 Zf XF ql Yj--cnt Zf)cb[nt++]=y zv
za i=n X2){zr cb Za;Xi zQ Xi,n-(J)XC.qh())Zz y Xu){Xc r zQ Xc r,Xi-1);aK Zf|=XC;aK Zf Zc Zy}++dl[Xi]zv qs qV(){zc YB c<an.c)an=qq zJ YB c<=B){X v=YB qe Zn v>ag){ai Zy ae=qq;ag=v zv}qc dY{qj hU{J u,ek ZB fk;}YJ Cut{zV hU>d4[N+2];J eE[N+2],b2[N+2],q[N+2];qD qv J S zB T=N;qs dF(YR y,ll az){d4 Zc z1{y,J(d4 Zf zo),az});d4 Zf z1{x,J(d4 Zc zo)-1,0}zn qg bfs(){qY(eE,0,qG eE);eE Zl zs q Zl ze J h zB t zs qn(h<t){zr q[h++];zb ZJ a:d4 Zc)zc a.fk>0&&!eE[a.u])eE[a.u]=eE Zc Zr q[t++]=a.u;}F eE[T];}ll push(J x,ll az){zc x==T)F az zM&k=b2 Zc;k<(J)d4 Zc zo Ym){hU&a=d4 Zc Zg zJ a.fk>0&&eE[a.u]==eE Zc zX{ll z=push(a.u,zf az,a.fk)z2 z>0){a.fk-=z;d4[a.u][a.ek].fk+=z;F z zv}eE Zc ze F 0;}qs fI(){qn(bfs()){qY(b2,0,qG b2)Z5(push(S,Yh 60)>0){}}}};Cut gN;J di Xd c9;X pr Xz qs fM(Yp s){ll O zB P ze++c9 Zz x:s)O+=XM,P+=XL,di XF c9,gN.d4 Zc.clear Zn s zo>1){gN.d4 Zl Zv gN.d4 Ze Zv za x:s){ll z=XL*O-XM*P Zj z>0)gN.dF(0,x,z);Z9 z<0)gN.dF(x,N,-z)zM y Xu)zc di Zf==c9)gN.dF(x,y,Yh 58 zn gN.fI zq z4 a,b zM x:s)(gN.eE Zc?a:b)z1 x);zL a zR&&!b zR){fM(a);fM(b);F zv X f=5.*P/(O+5.*P)zM x:s)pr XF f;}qs f7(){z4 all(n);iota(all zt all zz,1);fM(all zn}qg jM(J l,J r,ZG){YW=r-l+1 zJ k<2||k>20 YA id XQ pr[21]Yw ok[21]Zw J a[21];ZO k zg{zr zu[l+i];Xk=x;id XF Yi i;}ZO k zg{zr Xk zM y Xu)pr Za|=id Zf ZM k zP zc l+j>=Xn&&l+j<=Xi)ok Zd|=Yi i;}
Ya L=Yi k;qv ll gK=Yh 61;qD ll f[Yi 20];qD J gk[Yi 20];qD qz char cG[Yi 20];fill(f Zr f+L,gK);f Zl ze gk Zl Zs s ze s<L-1 zh s)zc f ZC!=gK zN(s&8191)==0 YF>qo YA v=ok[zF s)]&~s Z5(v zx j=zp v);v&=v-1 zJ pr Zd&~s zU J t=s|(Yi j);eR&h=V[XD]ZB g=f ZC+ll(gk ZC)*h.p zJ g<f Zh){f Zh=g;gk Zh=gk ZC+h.o;cG Zh=j zv}zc f[L-1]==gK YA z=L-1 Z7 r;i>=l;--i zx j=cG Yf;z^=Yi j;Xo=XD;}zC}qs gX(ZG zx hC zB l zs za zj n YF<qo zg{hC zZ hC,V[Xo].r)Zj hC==i){jM(l YX qo);l=i+1 zv YB qK zq qV(zn qc bW{qP Bits=Zu;qP U=uint64_t YJ Lot{U free[8]{},aL ze J qr Xd qI Xd qW zB ba zB qB ze qs open(){qr Zl zs za zT){qr Zh=t ZY qI Zh=t ZX J q=t>>6;free[q]|=U Wb(t&63);aL|=U Wb q;}qI[n+1]=n;}qs put(J x){J q=x>>6;U aB=free[q]&(~U(0)<<(x&63)z2!aB){U qy=aL&(~U(0)<<(q zX z2!qy){qW=n ZY F;}q=qt(qy);aB=free[q];}J j=q YU(aB);free[q]^=aB&-aB Yj free[q])aL^=U Wb q;qW zZ qW,j z2 j<=ba){--qB zJ j==ba)ba=qI Zd;}qr[qI Zd]=qr Zd;qI[qr Zd]=qI Zd;}J qu(J d zN d<=0)F 1 Z5(qB<d)++qB,ba=qr[ba]Z5(qB>d)--qB,ba=qI[ba];F ba+1 zv;Bits bM(Ya*fq,YW zN k<1||k>n)F{};J l=1,r=YN k;Bits iE,a2,dT;ZO k zg{zr fq Za zJ iE Zc||a2 Zc)F{};l zZ l,Xn-i);r zQ r,Xi-i z2 l>r)F{};iE zD x);a2|=XB;dT|=XC;}a2&=~iE;dT&=~iE zJ(a2&dT).any())F{};J bv Ze{},link Ze{};zH zL iE Za zN a2 Za)l zZ l,Xh l zX zJ dT Za)r zQ r,Xh r-k);J d=a2 Za?1:Xh r;link Xr bv Yy;bv Yy YH}zc l>r)F{};Lot p;p.open zq J m zB delta Ze{}zM b zs b zd b){
zK=bv Zm;j;j=link Zd){p.put(dT Zd?n+1:XR l)zh m;}J h=b-k+1 Yj m||p.qW<h zU
#line 77 "ForkHaven-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zh t){v+=delta Zh Yj v&&t>=l)ans zD t zn F ans zv qc hZ{qv J K=20;qP U=qz;J qH Xd qO Xd c6 Ze Xd dn Ze[K],dq Ze[K],aC Xd df Ze ZB ay,eZ,jl;J qX YD gx(ZG){zH{zL(i&31)YF>qo zi qd bM=bW::bM(&i,1 z2 bM.none()YA a=1,b=n Z5(!bM Yu)++a Z5(!bM Zm)--b;qH Xr a;qO Xr b;}fill(dl,dl Wa 0);zH{Xh l=qH Za;Xh r=qO Za zh dl[qO Za];}zC}ll es[K]Yl[1024];qi ll at(J s,J c,J j){F c6[dn ZC[c]][dn ZC Zd];}qg bq(ZG){qX ze J id XQ qQ XQ used ze fill(aC,aC Wa 0);fill(df,df Wa 0)zM zT){zO)zc Xn==t zx h=zp~U(used)z2 h==K){qX=K ZY F Z;}qX zZ qX,h zX;id XF h;used|=Yi h;zK=t;j<=Xi zP dn Zd ZT=x;df[Xi]|=Yi h;}aC Zh=used;used^=df Zh;}zc zk>qo||!qX zi ll lower=dX;zH Z8 i zP{J u=Xh o*XR p,v=XR o*Xh p;J ae=(aK Xg||Xh r<=XR l)?u:(aK Zd Za||XR r<=Xh l)?v:zf u,v);lower+=ae;c6 Xg zZ 0,u-ae);c6 Zd Za zZ 0,v-ae Yx lower>B zi Ya qp=Yi qX,aB=qX/2,lo=Yi aB,hi=qp>>aB;J cL[K+1]Yw br zB ga ze z4 key(qp)ZM qp zP key Zd=cL[zF j)]++zM zT){ga+=zF df Zh);qQ Zh=br;br+=cL[t-ga];}zc zk>qo zi qv ll gK=Yh 61;zV qz char>eb(br);Yn al[]={Yn(qp,gK),Yn(qp,gK)};z4 aL Yl;al Zl Zl=lower;aL Zl z1 0)zM zT zN zk>qo YA a=(t-1)&1,b=1-a;aL Zm Zv ll constant[K]zM h ze h<qX zh h)zc aC Zh>>h&1){zr dn Zh ZT,q Zs y Xu)zc Xc r>=t)q|=Yi id Zf;dq Zh ZT=q ZB z ze z3)zc XR r>=t)z+=c6 Zc Zd;constant ZT=z;Z8 lo zP es ZT Zl Zd=es ZT Zl[j&(Yc)]+at(t,h,zp j));
Z8 hi zP es ZT Y1 Zd=es ZT Y1[j&(Yc)]+at(t,h,aB+zp j)zn za s:aL Yu){zL(++ay&8191)YF>qo zi ll qe=al Yu ZC;al Yu ZC=gK;J aj=aC Zh&~s,c4=aj&df Zh zJ c4 zN c4&(c4-1)zU aj=c4;}qn(aj){J h=zp aj);aj&=aj-1 zJ dq Zh ZT&~s zU J qr=(s|(Yi h))&~df Zh zh eZ ZB v=qe+constant ZT-es ZT Zl[s&(lo-1)]-es ZT Y1[s>>aB]zJ v>B){++jl;Y;}zc v>=al Zm[qr]zU zc al Zm[qr]==gK)aL Zm z1 qr);al Zm[qr]=v;eb[qQ Zh+key[qr]]=h zv zc aL Zm zR zi}ac q=qq;J s Zs i=n;i;--i zx h=eb[qQ Za+key ZC];Y7 Xr dn Za ZT;s=(s|df Za)^(Yi h zn q.qK Zn s||q.c!=al[n&1]Zl||q.c>B YA qB XE zH{zr Y7 Za Yj x||x>n||qB Zc||Xn>i||Xi<i zi ZK Xu)zL qB Zf zi qB Zc YH}qq=q;qV zq zC}qs aE(ZG){zL gx(qo))F;qq=an;gX(qo z2!ai)bq(qo zn}X bi Xz qs construct(X cN,qg iso=Z zx cnt Xd rem XE X jc Ze ZB O Xd P Ze Z7 n X2){zr cb Za;O XF XM;P XF XL;cnt XF Zb a2 zo;ZJ s=X0 Zj s zo>1)sort(s zt s zz,[&](ZH){F O Za*P Zd<O Zd*P Za;})Zz y:s)zc Xc a2 zo==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}bi XF jc XF 5.*P Zc/(O Zc+5.*P Zc)+cN*(fS()-.5 z2 iso)jc XF dY::pr Zc+cN*(fS()-.5);rem XF dl Zc;}za zT zx ar=t,q ze qn(ar<n&&(q+=rem[ar])<ar-t zX++ar;X key=-1.e80;J x ze z3)zL cnt Zd&&XR l<=t&&XR r<=ar&&jc Zd>key){x=j;key=jc Zd;}
#line 118 "ForkHaven-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Xd po Xd pp Xd bH Xd bj Xz J sl Xd sr Xz aO c1 Xz J gY Xz YZ le(J x){J v=bH Zc zJ v)F v;v=Xn zM y Xu)v zZ v,ix Zf zX;F bH XF v;}YZ ri(J x){J v=bj Zc zJ v)F v;v=Xi zM y:X0)v zQ v,ix Zf-1);F bj XF v;}qi qs bK(J l,J r,qg qE=Z zx*a=zu Z7 l;i<=r zg{zr Xk;eR&h=V Zc;ix Zc YH po Xr po Xp+h.o;pp Xr pp Xp+h.p;sl Xr i-h.l;sr Xr h.r-i;c1 Xp=E[a Xp]Zc;zL qE){za u:h.a2)bj Zk Zs u:h.suc)bH Zk ze}}c1[r]=E[a[r]][a[r+1]];}qs qE(){qY(bH,0,qG bH);qY(bj,0,qG bj);bK(1,n,ql zn qi qg shift(J b,J c,J d){zL d)zC J*z=d>0?sr:sl;J h=abs(d);zK=b ZY j<=c zP zc z Zd<h zi zC}qi qg jY(XN d){zc b==a zX F ri(zu Zm)>=d Z7 b;i>a;--i zN sr Za<d-b zi zK:V[Xo].suc)XI b Wc d zi}zC}qi qg ek(J a,J c,J d){zc c+1==d)F le(zu Yy)<=a+1 Z7 c ZY i<=d zg{zc sl Za<c-a zi zK:V[Xo].a2)XI a Wc c zi}zC}qj cS{J a,b,c,d ZB dc;aO dx;qi qg ok()qa{zc b==c zN b-a<=d-c)F jY(a,b,d)&&shift(c,d,a-b);F ek(a,c,d)&&shift(a,b,d-c zn F jY(a,b,d)&&ek(a,c,d)&&shift(b,c,d-c-(b-a)zn qi qs hm(zx YT zJ b==c){dx=E XK[p[b+1]]+E[p Zm][p[d+1]]+E[p Yy][YM]-c1 Yu-c1 Zm-c1 Yy;dc=ll Zi*(XP ZZ{dx=E XK[p[c+1]]+E[p Yy][p[b+1]]+E[p[c]][YM]+E[p Zm][p[d+1]]-c1 Yu-c1 Zm-c1[c]-c1 Yy;dc=ll Zi*(XP)+ll(po Yy-po[c])*(pp[c]-pp Zm)-ll(po[c]-po Zm)*(pp Yy-pp[c]zn}qi qs apply(zx YT;zr b-a,y=c-b,z=d-c;
zL y zN x<=z){qT(gY,p+a Zr x*4);memmove(p+a Zr p+b Zr z*4);qT(p+a+z Zr gY,x*4 ZZ{qT(gY,p+b Zr z*4);memmove(p+a+z Zr p+a Zr x*4);qT(p+a Zr gY,z*4 zn}Z9 x==z){za zj x zg swap(p[a+i],p[c+i]ZZ{qT(gY,p+a Zr x*4);qT(gY+x,p+c Zr z*4);memmove(p+a+z Zr p+b Zr y*4);qT(p+a Zr gY+x,z*4);qT(p+c+z-x Zr gY,x*4 zn YB g+=dx.g;YB e+=dx.e;YB c+=dc zJ y&&x==z){J u=po Zm,v=pp Zm;bK(a Zr b);u=po Zm-u;v=pp Zm-v zM k=b ZY k<=c Ym){po Zg+=u;pp Zg+=v;}bK(c Zr d);}qw bK(a Zr d zn};X aa zs J gy Xd hP Ze Xz qs iy(X av){X s zB s2 ze J qh Y3{qd h ZA(J j){F E Xg.g-av*zy E Xg.e;};J t ze z3)zc i!=j&&!b9 Xg&&Xh l+1<=XR r&&XR l<=Xh r zX{zc aK Xg&&(aK Za&b9 Zd).any()zU hP Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zh qh;}sort(hP Za,hP Za+t,[&](YR y){F h(x)>h(y zn);gy Xr t;}zc qh)aa zZ 50.,sqrt(zl 0.,s2/qh-(s/qh)*(s/qh)))zn YZ de(J h zx t=Yd 7 Zj t<2)F h zJ t<5)F zf h,12 z2 t==5)F zf h,4);F 1+aY(h zn YZ length(){F 1+zp(Yd 0x3fff)|0x4000 zn qi qg gv(cS&u,J gd){J i=1+aY(n),x=Xo zJ gd<4){qg ij=Yd 1;J h=ij?ri(x)-i:i-le(x z2 h<1 YA j=1+aY(de(h)z2 ij){u.a=ZW;Yo c YH u.d=i+j;}qw{u.a=i-j ZX Yo c=ZW;u.d YH}zc gd>=2&&j>1){zc ij)u.c=u.d ZX qw Yo a+1 zv Z9 gd<8 zN i==n YA j=i+1+aY(de(n-i));u.a=ZW;u.d=j Zj gd<6 zN Yd 1)u.c=u.b zQ i+length()-1,Yc);qw Yo c zZ i,j-length()ZZ{J l=length(),r=(Yd 1)?l:length Zn l+r>j-i+1 zi Yo a+l;u.c=u.d-r zv qw{YW=gy Zc Yj k YA v=hP Zc[aY(zf k,8+aY(48)))];J j=ix[v]zJ i+1==j zi
J t=length Zn i+1<j zN Yd 1){u.a YH Yo c=j ZX u.d zQ n,j+t-1 ZZ{u.a zZ 0,i-t);Yo c YH u.d=Yc zv qw{u.a=j ZX u.d YH Yo c=(Yd 1)?zf ZW,j+t-1):zl j,i-t zn}zC}ll i1 zB iv zB f1 ze qD ac dS,bZ;qD qg cu=Z,bT=Z;X hu[65536];qs dH(X qu,X aP,qg al){zL(aP>qu))F;X ee=al?2.5e8:aa*.65;X fQ=al?4e4:aa*.038 zM ib ze zh ib){X f=(zk-qu)/(aP-qu z2!(f<1.)zA zL al&&!bT&&f>=.12){bT Zy bZ=qq;}zL al&&!cu&&f>=.48){cu Zy dS=qq;}X T=ee*pow(fQ/ee,f)zM k ze k<4096 Ym){cS v zh i1 Yj gv(v,aY(al?8:12))||!v.ok())Y zh iv;v.hm zq zL al&&YB c+v.dc>B zU X fc=al?-X(v.dc):v.dx.g-zl YB g,1000)*(zy v.dx.e+v.dc*bf)Zj fc<0&&fc<T*hu[Yd 65535]zU v.apply()zh f1;qV Zn al&&ai)F zv}alignas(64)J W Ze Xd aR Xz X av;qc h5{J lo Xd hi Xd k0 Xd delta Ze Ze ZB y0 Ze Xz qs load(){za x zs x<=n;x++zx a zB b ze ll z Zs zj n Zt zc i!=x zx c=Xh o*XL,d=XM*Xh p Zj XB Za||Xh r<=Xn){++a;}qw zL XC Za&&Xi>Xh l){XX[b++]=c-d;z+=zl 0,d-c zn}k0 XF a;lo Zc zZ a,Xn-1);hi Zc zQ a+b,Xi-1)Xb(XX,XX+b);y0 Zc Yu=z Zz t ze t<b;t zW y0 Zc[a+t+1]=y0 Zc[a+t]+XX Zh zv ll jk(YR y){J a zZ lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z2 a>b)F Yh 55 Z5(a<b zx t=(a+b)/2 Zj XX[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZY qw b=t;}J d=aK Xm||Xi<=Xc l?0:zl 0,XM*Xc p-Xc o*XL);F max<ll>(d,y0 Zc Yu+y0 Zf[a+1]-d zn}J wk Ze Xz qs ir(){av zZ YB g,1);J u XQ v XE qD qg good Ze Xz zO)za t ze t<gy Zc zh t)good Zc[hP Zc Zh]Zy
za x ze x zd x)ZK ze y zd y)W Xm=E Xm.g-lround(zy av*E Xm.e);h5::load zq za x zs x<=n;x zW zI<gy Zc;j++zx y=hP Zc Zd;wk Xm=lround(zf aa*.47,h5::jk(x,y)*(av*bf*.22)));W Xm-=wk Xm;}za it ze it<3 zh it){zO zx a Xd t Zs y zs y zd y)zc good Xm)a[t++]=W Xm-v Zf Zj t zx h zQ 3,(t-1)/5);qC(a,a+h,a+t Z2);u XF a ZT zv ZK zs y zd y zx a Xd t ze zO)zc good Xm)a[t++]=W Xm-u Zc Zj t zx h zQ 3,(t-1)/5);qC(a,a+h,a+t Z2);v Zf=a ZT zv}u Zl=-accumulate(v Zr v Wa 0)/n;v Zl=-accumulate(u Zr u Wa 0)/n zM x ze x zd x)ZK ze y zd y)W Xm-=u Zc+v Zf-wk Xm;}alignas(64)float cN[8192];qi X jitter(){uint32_t u=el(),j=u&4095 zJ j==4095)j=4096+((u>>12)&4095);F cN Zd;}Yr e9,er,imps,aD;J eo[11]Xd gf=760,fO=97,jr zs

qs fp(){za h ze h<=10 zh h)zO)eo ZT XF h==10?n:zf n,2+J(gf*(.22+h*.17)/x)zn J d5=1,f2=645,aJ zB eV=5;X eW=.16,hb=.395 ZB eU zB eX zB eY ze qj Arm{J floor Xd qr Xd hO Xd ok Xz}f3,hc;qc b6{J cs=7,qR=99,capacity=3;X bV=.85,c3=.10,dP=0.,bl=.95 ZB fg,fF,jw,gE,gn YJ h1{J qh zB x[3],y[3];J b2(J j=0)qa{F j>=qh?-1:ix[x Zd];}J dM(J j=0)qa{F j>=qh?0:zl 0,-W[x Zd][y Zd]zn X hA()qa{qd v ZA Yz{F qN(dM(i)-c3 YE,0.,bl YE zn;F bV*v(0 zn qg apply(qa cS&q,J&p zx*a=zu;J r[7],m zB qI=-1 ZN key ZA(J j){F aR[XD];};ZO qh zg{J z=ix[x Za]zJ a[z+1]==y Za){++jw;r[m++]=z zJ qI<0)qI=z;}qw++gE;}qg aG=qI>=0&&key(qI)+dP YE<zf 0,key(p)z2 aG){++fF;p=qI;}r[m++]=Y7;r[m++]=q.d;r[m++]=Y7+q.d-q.b zJ q.b!=q.c)r[m++]=Y7+q.d-q.c;qh ze ZO m zg{J z=r Za,v=key(z z2 z==p||v>=-c3 YE zU J j=qh zJ j==capacity&&aR[x Xw]<=v zU zc j==capacity)--j;qw++qh Z5(j&&aR[x Xw]>v){x Zd=x Xw;y Zd=y Xw;--j;}x Zd=a Yf;y Zd=a[z+1]zh fg;}F aG zv;}qc ab{qv J S=Yi 23;J bm,iI Yl={51,51},bB Yl;X hI Yl={.30,.08};YZ code(J x){F(S/2-x)>>23;}YZ jT Yz{F i!=bm;}YZ iw(J&a,J&b,J&c,J&d,J m zx r=code(m),aC=jT(r z2!bB[aC])F-1 Zj m==a)a+=r*S;Z9 m==b)b+=r*S;Z9 m==c)c+=r*S;qw d+=r*S;F aC;}qj hY{J*where,qA;}YJ hV{hY a[512];J used ze qs di(J&x,J d){a[used++]={&x,x};x+=d;}qs i4(J b=0){qn(used>b){qd[p,v]=a[--used];*p=v zv qs dT(J&x zN x<-S/2 zx r=code(x),k=jT(r);di(x,r*S);di(bB Zg,-1 zn}};}qj eS{J f[3],g[3],hy;X bF=0.,bE=0.,db,az YD ax;qs c5(qa Y0 h1&wait,qg jQ,YW=0){
hy=wait.qh;ZO 3 zg{f Xr wait.b2(i);g Za zQ 250000,wait.dM(i)zn ax=(Y0 cs&2)&&(Y0 qR<0?hy||k<-1-Y0 qR:k<Y0 qR);bE=jQ?Y0 bV:0.;db=Y0 c3 YE;az=Y0 bl YE;bF=beta*zl g Zl+bE*qN(g Y1-db,0.,az),bE*az)+.01;}qi X dF(XN c,J d,YR y,J z,J t=0 zx qI Yl Yw s ze ZO hy&&s<2 zg{J h=f Za zJ h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g Za;}J j zQ x,y),k zQ z,t),l zZ j,k),m zQ zl x,y),zl z,t));J j3=qN(-zf j,k),0,250000),jQ=qN(-zf l,m),0,250000);J p zZ{jQ,zf qI Zl,j3),qI Y1});F beta*(zl 0,qI Zl-j3)+bE*qN(p-db,0.,az)zn J af;X beta,eL,ea;X aq,qM;cS qU,bs;J qr,aI;qi qs cO(X h,XN c,J d,J nx){zc h>aq){qM=aq;bs=qU;aI=qr;aq=h;qU.a=a;qU.b=b;qU.c=c;qU.d=d;qr=nx;}qw{qM=h;bs.a=a;bs.b=b;bs.c=c;bs.d=d;aI=nx zv YV bk(XN d){++aD;J YT;zr W XK[p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yy][YM];J qJ zQ x,zf y,z)),aH=-1 zJ qJ ZQ){J jR ze aH=zY iw(x,y,z,jR,qJ);qJ zQ x,zf y,z)z2 aH<0||qJ ZQ)F;}ll dc=ll Zi*(XP z2 YB c+dc>B)F;X h=x+y+z-aR XK-aR[p Zm]-aR[p Yy]-Ye 0,qJ))-ea*dc+Xa Zn aH>=0)h XT)h+=dF(a,b,b,d,x,y,z)Zj h>qM)cO(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b zn YV ff(ZH){++aD;J YT;zr W[p Xp][XV],y=W[XV][p[i+1]];J z=W[p Xw]XZ,t=W XZ[p[j+1]];J qJ zQ zf x,y),zf z,t)),aH=-1 zJ qJ ZQ){aH=zY iw(x,y,z,t,qJ);qJ zQ zf x,y),zf z,t)z2 aH<0||qJ ZQ)F;}
ll dc=ll(po Zd-po Za)*(pp Za-pp Xp)-ll(po Za-po Xp)*(pp Zd-pp Za)+ll(po Zd-po Xw)*(pp Xw-pp Za)-ll(po Xw-po Za)*(pp Zd-pp Xw z2 YB c+dc>B)F;X h=x+y+z+t-aR[p Xp]-aR XZ-aR[p Xw]-aR[XV]-Ye 0,qJ))-ea*dc+Xa Zn aH>=0)h XT)h+=dF(ZW YX Yc,j,x,y,z,t)Zj h>qM)cO(h,ZW YX Yc,j,qJ==x?ZW:qJ==y?i:qJ==z?Yc:j zn template<J bU>YZ gI(Arm&f,Ya*ar,J iY){qa zr YO af:n-af,qS=n-x;J YT;J iM Xd e6 Xd cP Xd in Xz J gZ=n,ho=n,hO=n Zz YL qS zh t zx i=x+t,j=YO i:YN i;J a=YO i:n-i,b=af;J jL=YO W[p Zm][YM]:W XK[p[b+1]];J bv=YO W XK[p[b+1]]:W[p Zm][YM];f.ok Zh=jL-(aR XK/2)>=iY;in Zh=bv-(aR XK/2)>=iY;J qH=YO sl Zd:sr Zd,qO=YO sr Zd:sl Zd;iM Zh=gZ zQ gZ,qO);f.floor Zh=ho zQ ho,qH);J z=qH zM y:(YO V[XV].a2:V[XV].suc)){J s=(YO ix Zf:YN ix Zf)-x zJ s>0)z zQ z,s-1);Z9 bU<0)hO zQ hO,-s zn e6 Zh=z Zj bU<0)f.hO Zh zQ hO,ho zn J cb zB fP=qS Zr qr=qS Zr qh ze J cq Ze Y5 qS;t>=1;--t){f.qr Zh=qr zJ f.ok Zh)qr=t;cq Zh=fP zJ in Zh)fP=t;}f.qr Zl=qr Y5 qS ZX t>=1;--t){zc e6[t+1]<t)cP[cb++]=t ZY qn(cb&&e6[cP[cb-1]]>=t)--cb;J qo zQ t+zf iM Zh,ar Zh),cb?cP[cb-1]-1:qS);qh+=qo-t zJ f.ok Zh){zc bU>0)za u=t ZY u YI u)YG=t ZY u YI u)bk<ql>(af-u,af-t,af ZZ{zc bU>0)za u=cq Zh;u<=qo;u=cq Zk)YG=cq Zh;u<=qo;u=cq Zk)bk<ql>(af-u,af-t,af zn}F qh;}qi qs fj(Ya*ar zx iY=J(-aa*(eW+fS()*(hb-eW)));
++eU ZB qA=aD;J qh=gI<1>(f3,ar,iY);qh+=gI<-1>(hc,ar,iY);J az=n-af Zz YL af zh t){Ys hc.hO Zh)Z5(az&&f3.floor[az]<t)--az Yj X5 ar Zh,az);qh+=qo zJ hc.ok Zh){za u zs u YI u)bk<Z>(af-t,af,af+u ZZ za u=f3.qr Zl;u<=qo;u=f3.qr Zk)bk<Z>(af-t,af,af+u zn aJ=(aJ*15+qh)/16;eX+=aD-qA;eY+=qh;}qs scan(){qM=aq=-1e100;Ya*ar=eo[aY(1000)<jr?10:aY(10)];qa zr af;J YT zJ aY(100)<fO){za i zZ 1,x);i<=zf x Zr n)zg{J l=le(p Za),r=ri(p Za);zK=l;j<=r zP{zc j<ZW zN ri(XV)<i zU ff<ql>(j,i Yx j>i+1 zN le(XV)>i zU ff<Z>(i,j zn}}}zc d5==2||(d5&&aJ>=f2&&aY(100)>=eV)){fj(ar);F;}ll cG=aD;J az=n Zz b=x ZY b<n zh b){Ys sr Zm z2!X5 b+zf az,ar[b-x]),n)Zj le(p[b+1])>x+1 zU bk<Z>(x,b,b zX zM d=b+2;d YI d zN sl Yy<b-x zA qg bad=Z;zK:V[p Yy].a2)XI x Wc b){bad Zy qk;}zc bad zA bk<Z>(x,b,d zn}az=n Zz b=x ZX b>0;--b){Ys sl[b+1]z2!az zA J beg zZ b-zf az,ar[x-b]),0 z2 ri(p Zm)<x zU bk<ql>(b-1,b,x)zM a=b-2;a>=beg;--a zN sr[a+1]<x-b zA qg bad=Z;zK:V[YM].suc)XI b Wc x){bad Zy qk;}zc bad zA bk<ql>(a,b,x zn}az=n Zz a=x ZX a Z4--a){Ys sr[a+1]);zK:V[YM].suc)XI x)Ys ix Zd-x-1 z2!X5 n,x+zf az,ar[x-a]))zM d=x ZY d YI d zN sl Yy<x-a zA bk<Z>(a,x,d zn}aJ=(15*aJ+J(aD-cG))/16 zv;J cC=36,eG=9,dv=6 ZB ez zB ey zB dK ze J bx=3,dV=100 ZB iN,iL,hD,rok;template<J D>qg bD(eS&f,qa cS*aE=nullptr){qa zr Yg f.af:n-f.af;J YT ZN aC=[]Yz{F Yg i:YN i;}ZN node ZA Yz{F p[aC(i)];};
qd av ZA(ZH){F Yg W XZ[p[j+1]]:W[p[n-j]][p[n-i+1]];}ZN rm=[]Yz{F Yg sr Za:sl[YN i];}ZN lm=[]Yz{F Yg sl Za:sr[YN i];}YJ hW{J a,c,v,w;X key;};hW dO[10];J qh ze qd cb ZA(J a,J c){zL rm(a zX)F Zj Yg le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=av(a,c),w=av(c,a z2 aE zx qJ zQ v,w)Zj qJ>=-zY S/2||zY code(qJ)!=zY bm||!zY bB Zl)F;qJ==v?v+=zY bm*zY S:w+=zY bm*zY S zJ zf v,w)ZQ)F;dO[qh++]={a,c,v,w,0.};F;}zc zf v,w)ZQ)F;X key=v+w-av(a,a)-av(c,c)-f.beta*zf 0,zf v,w))*.83+f.Xa Zn qh==dv&&key<=dO[qh-1].key)F;J ed=qh<dv?qh++:qh ZX qn(ed&&dO[ed-1].key<key){dO[ed]=dO[ed-1];--ed;}dO[ed]={a,c,v,w,key};}zJ aE){++iN;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}ZM 3 zP za k=j ZY k<3 Ym){J a=Yg h Zd:n-h Zg,c=Yg h Zg:n-h Zd zJ(bx==3||x==a||x==c)&&c>=a+2&&c<n)cb(a,c zn}Z9 x<n){za c=x+2;c<n zh c)cb(x,c)zM a ze a<x-1 zh a)cb(a,x zn J ml Xd mr Ze YD eN=Z zM u ze u<qh zh u){++ey ZN[a,c,v,w,ignore]=dO Zk;J gL=c-a,hK=a,hi=c zM d=c ZY d<=zf n,c+cC)zh d){zc lm(d)<gL zA qg bad=Z zJ d>c zX ZK:(Yg V[node(d)].a2:V[node(d)].suc)){J t=aC(ix Zf z2 t>a&&t<=c){bad Zy qk zv zc bad zA hi=d;}zc hi==c zU ml[c]=mr[c]=n Zz i=c ZX i>a;--i){ml Za zQ ml[i+1],lm(i zX);mr Za zQ mr[i+1],rm(i zX zn J dN=n;J ox=Yg po[c]-po Yu:po[n-a]-po[n-c];J px=Yg pp[c]-pp Yu:pp[n-a]-pp[n-c]Zz b=a ZY b<=zf c-1,a+cC)zh b){dN zQ dN,rm(b)z2!dN zA ZK:(Yg V[node(b)].suc:V[node(b)].a2)zx t=aC(ix Zf z2 t<=c)hK zZ hK,t Yx hK>b zU
J qo zQ{hi,b+dN,b+gL+mr Zm})zM d zZ c Zr b+gL-ml Zm);d YI d zN b==a+1&&d==c+1 zU++dK;hD+=aE!=nullptr;J oy=Yg po Yy-po Zm:po[n-b]-po[n-d];J py=Yg XP:pp[n-b]-pp[n-d]ZB dc=D*(ll(px)*oy-ll(ox)*py z2 YB c+dc>B zU J m=av(b,d),t=av(d,b);J qJ zQ zf v,w),zf m,t)z2 qJ ZQ zU X z=v+w+m+t-av(a,a)-av(b,b)-av(c,c)-av(d,d)-f.ea*dc-f.Ye qJ,0))+f.Xa Zn aE){++rok;z-=zY hI Zl YE;}zc f.ax&&z>f.aq-f.bF)z+=Yg f.dF(a,b,c,d,v,w,m,t):f.dF(n-d,n-c,n-b,n-a,v,w,m,t z2 z>f.aq){f.bs=f.qU;f.aI=f.qr;f.qM=f.aq;f.aq=z;eN=ql Zj D>0){Y9 a=a;Y9 b=b;Y9 c=c;Y9 d=d;}qw{Y9 a=n-d;Y9 b=n-c;Y9 c=n-b;Y9 d=n-a;}J where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qr=Yg where:n-where zv}}zc aE&&eN)++iL;F eN;}qc cc{X out Xd in Xd err ze ll gr zB eI ze qj h6{J x,y,w;X qe;};h6 fz[128];J qh zB il=2100,qS ze J fE Ze Xd jU zs X hR=.039,aU=.1,dM=.25,gT=.03;qs init(){ZF)qT(fE Za,W Za,qG W Za zn qs sample(YW,X qe){zr zu Zg,y=zu[k+1];fz[qh++]={x,y,fE Xm,qe};}qs cY(qg eM){X bt=fz[qh-1].qe Z7 qh X2){qd[x,y,w,qe]=fz Za zJ i+1<qh||!eM){X gap=(bt-qe)*av;X dg=(-w+out Zc+in Zf z2 dg>aU YE){X e=qN(gap-dg,-aa,aa)zh gr;err+=abs(e);out XF qN((1.-hR*gT)*out Zc+hR*e,-dM YE,dM YE);in Zf=qN((1.-hR*gT)*in Zf+hR*e,-dM YE,dM YE zn}bt zZ bt,qe zn qh ze}qs sync(zN er-qS<il)F zh eI;qS=er;J x Xd y Xz ZF)x Xr J(out Za),y Xr J(in Za);ZF)zI zd j)W Xg=fE Xg-x Za-y Zd;J YT;ZF)aR XZ=W XZ[p[i+1]]zv qc dD{
qv J g4=4096,h2=g4*4,g6=8192;qP U=uint64_t YJ bO{U a[8]{};qs set Yz{a[i>>6]|=U Wb(i&63 zn qs hk Yz{a[i>>6]&=~(U Wb(i&63)zn qg cr Yz qa{F(a[i>>6]>>(i&63))&1;}qg aW(qa bO&b)qa{U v ze zI<8 zP v|=XD&b.XD;F v!=0 zv YJ a5{bO ao,aT;U a2[16],qL;J d,bv,ha YD dG;}YJ eQ{ll dc;X val;float qB;J qI,ip,k,qr;};a5 GA[g4],GB[g4];eQ cv[h2],aL[g4];J cM Ze[g4],aC[g6],bp,bc;bO bo Xd qF Xd jo Xd ci Xz J gt Ze Xd cnt Xz U b4 Xd op Xd table[64][256];X w Ze Xd ia Xd c2,hg,hp=-1.25,fn=-.22,gamma=-.11,iH=-.016 YD ek;J bz=7,fK ze X bg zB gc=89;X used=0.,jy=.862;J cF=640,cw=120,ar=12,fD zs YZ rk(J x){F ek&&x?YN x:x;}ll hJ zB hr zB gU zB gw zB eA zB hL ze X c7,bu;ac aX;J hM Xd gS Xd iG Xd gs Ze YD dz=Z;X cz=.285,shift=0.,he Xz qs aI(){shift=0. Zz zT){zr aX.a[rk(t)],k=rk(ix Zc);hM Zh=k;gS Zg=t;iG Zg=hM[t-1];gs[hM[t-1]]=k;}gs[hM[n]]ze ZF){X v zZ c2,w Za[gs Za]);he Xr v;shift+=cz*(v-ia Za zn}qi X dL(YW,qa bO&r){zr gs Zg;X a=k==n||r.cr(k zX?ia Zg:c2;X b=!x||r.cr(x)?he Zg:c2;F a+cz*(b-a zn YZ gG(qa a5&z,J t,YW){F z.ha+z Y2.cr(hM Zh)-(gS Zg<=t zn qs c5(zx YT;a5&a3=GA Zl;a3 Zw a3.dG Zy a3.bv ze aL Zl={0,0.,0.f,0,0,0,-1};bc zs X q=zy zl YB g,1);hg zZ YB g,1)*bf;c2=0.;U x=1399123439;ZF){qF Za Zw jo Za Zw bo Za Zw ci Za Zw cnt Za ze J u=p[rk(i)];op Xr ek?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;b4 Xr x;zI zd j){J v=p[rk(j)];J r=ek?E[v]Zk.e:E Zk[v].e;w Xg=(ek?W[v]Zk:W Zk[v])+lround(zy av*r)-q*r;
zc w Xg>=aa*hp||j==i zX ci Za zD j zn ia Xr w Za[i==n?0:i+1];c2+=ia Za;}c2=c2/(n zX+fn YE;aI zq za zm zd i zx u=p[rk(i)];qa eR&h=V Zk;jo[ek?YN h.l:h.r]zD i);qF[zl ek?YN h.r:h.l,i-cw)]zD i);Zq dq=ek?h.suc:h.a2 Zj dq zR)a3.aT zD i)zM v:dq){J j=rk(ix[v]z2!bo Za.cr(j)){bo Za zD j);gt Zd[cnt Zd++]=i zv a3 Y2 zD i);a3.qL^=b4 Za;}aL Zl.val=shift-dL(0,a3 Y2)Y5 2;t zd t)za q ze q<8 zh q)qF Zh.a[q]|=qF[t-1].a[q];U br ze z3){zL(j&31))a3.a2[j/32]=br;br+=op Zd;}ZD)XO(i<=n?op Za:0 zn}qi U qA(qa a5&g,YW zx i=k>>5,b=i*4;qz r=qz(g Y2.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.a2 Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc g5{X cz=.41,az=1.25;float bt Ze Xz qs init(){zH{zr zu[rk(i)],r=ek?YN Xn:Xi ZB ae Zs t=n;t>=i;--t zN t<r&&!bo[t+1].cr(i)){ae+=ll(J(op Za))*J(op[t+1]>>32)-ll(J(op Za>>32))*J(op[t+1]);ae zZ ae,0LL ZZ ae ze bt Zh Xr float(cz*zf az YE,hg*ae)zn}}qi X fN(qa a5&g,J t,J first){zc first>t)F 0.;X q=0. Z7 first>>6;i<=(t>>6)zg{U aB=g Y2.Xk zJ i==t>>6)aB&=~U(0)>>(63-(t&63))Z5(aB){q+=bt Zh[64*i+qt(aB)];aB&=aB-1 zv F q zv qi float i2(){zc bp<=cF)F-1e30f;qC(cv,cv+cF,cv+bp,[](qa eQ&a,qa eQ&b){F a.qB>b.qB;});bp=cF;F cv[cF].qB;}qg optimize(ZG){X a7=ag;c5 zq g5::init zq a5*ax=GA,*qr=GB Zz zT zN zS bp ze float dA=-1e30f zM g ze g<bc zh g){zL(g&255)&&zS a5&z=ax[g]zh gU;J f zB am ze ZO 8 zg{
U aB=z Y2.Xk Yj f&&aB)f=i YU(aB);U d=aB&jo Zh.Xk zJ d){zc am||(d&(d-1))){am=ZX qk;}am=i YU(d zn}zc am<0 zU zc t-f>cw zN am&&am!=f zU am=f;}X jp=g5::fN(z,t,f);J d=z.d+z Y2.cr(t)ZN dF ZA(YW){++hJ;J nd=d-(k<=t),bd=gG(z,t,k z2 zf nd,bd)>ar)F;U a=qA(z,k)ZB fc=ll(J(op Zg))XH;X val=-1e100;J jI=-1 Zz h=z.bv;h Z4 h=aL ZT.qr){++hr;X r=aL ZT.val+w[aL ZT.k]Zg zJ r>val)val=r,jI=h;}val-=hg*fc zJ z Y2.cr(Y8))val+=(1.-cz)*(c2-ia X6);J b=iG Zg zJ z Y2.cr(b))val+=cz*(c2-he Zm z2 t==n)val+=w Zg Zl-dL(k,z Y2);X jX=dz?nd+cz*(bd-nd):X(zf nd,bd));float bi=val+jp-(k<=t?g5::bt Zh Zg:0.f)+aa*jX*(gamma+iH*jX)Zj fD&&((k==t&&z.dG)||(k==hM Zh&&!z.ha)))bi=1e30f zJ bi<dA)F;cv[bp++]={aL[jI].dc+fc,val,bi,jI,g,k,nd}zJ bp==h2)dA=i2(zn zJ am){zc z.aT.cr(am)&&qF Zh.cr(am))dF(am ZZ{ZO 8 zg{U aB=z.aT.Xk&qF Zh.Xk Yj aB)Y zJ hp>-9.){U ji Zs h=z.bv;h Z4 h=aL ZT.qr)ji|=ci[aL ZT.k].Xk zJ i==f/64)ji|=U Wb(f&63);aB&=ji;}qn(aB zx k=i YU(aB);aB&=aB ZX dF(k zn}}}zL bp zi i2 zq gw+=bp Zj t==n zA qY(aC,0,qG aC);bc Zs h ze h<bp zh h){qd u=cv ZT;YW=u.k;cM Zh ZT=(u.qI<<9)+k;qa a5&z=ax[u.ip];bO r=z Y2;r.hk(k);U qL=z.qL^b4 Zg;J ed=qL&(g6-1)Z5(aC[ed]){ZJ a7=qr[aC[ed]-1]Zj a7.qL==qL&&!memcmp(&a7 Y2,&r,qG r)zA ed=(ed zX&(g6-1 zn zL aC[ed]){a5&y=qr[bc];aC[ed]=++bc;y=z;y.qL=qL;y Y2=r;y.ha=gG(z,t,k);y.d=u.qr;y.bv=ZX y.dG=!y.d;y.aT.hk(k);ZO cnt Zg zg{J v=gt Zg Za Yj r.aW(bo[v]))y.aT zD v zn za i=(k>>5)ZY i<=n/32 zg y.a2 Za-=op Zg;}
a5&y=qr[aC[ed]-1];u.qr=y.bv;y.bv=h;u.val-=dL(k,r);aL ZT=u;}swap(ax,qr zn++eA;c7=-1e90;J at=ZX ZO bp zg zc cv Za.val>c7&&YB c+cv Za.dc<=B)c7=cv Za.val,at=i zJ at<0 zi ac cQ=qq;cQ.a[rk(n)]=zu[rk(cv[at].k)]Zz i=n-1,h=cv[at].qI;i;--i zx z=cM Za ZT;cQ.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cQ.qK Zn cQ zw>ag+1e-14){++hL;ae=cQ;ag=cQ Z6 bu YY(Q+100000*(n-1)zn zC}qg cx=Z;qs f4(X ak){zL cx&&ak>=.25){aX=ae;cx=ql zv qs final(ZG){X qm=zk Zj qm+.004 Yv)F;qq=ae;Yb bg=0. Yj cx)aX=qq;zH{zr Xo;bg+=zf i-le(x),120)+zf ri(x)-i,120 zn bg*=.5/n zJ bg>gc)F;X aP=qm+(qo-qm)*(bg>53?.55:.92);X hn=sqrt(480./n)*qN(sqrt((aP-qm)/.49),.25,1.1);J qQ=qN(J(cF*hn),64,1800),dQ ze X eF=0.;ZO bz zg{X a=zk,qH=aP-a Zj qH<.004||dQ>=3 zA ek=(i+fK)&1;qq=ae;Yb dz=i>=3;cF=qQ zJ i>=2){cF=qN(J(qQ*(.72+fS()*.93)),64,2048);cw=43+aY(137);hp=-.95-.55*fS zq gamma=-.038-.14*fS zq fn=-.095-.215*fS zq iH=-.004-.018*fS(Yx eF>0 zN qH<eF*74 zA cF zQ cF,J(zf 3000.,qH*.82/eF))zn X di=ag Yj optimize(aP)zA X ep=(zk-a)/cF;eF=eF?.4*eF+.6*ep:ep zJ ag>di+1e-14)dQ ze qw++dQ;}used+=zk-qm zv qc h7{X qe Xd hN;X ic(J t){F qN(.83*qe Zh,-.65 YE,.65 YE zn qs jB(J t,X qr){X y zZ 0.,qr)-zl 0,-W[zu Zh][zu[t+1]]);X a=qN(y,-2. YE,2. YE);hN+=.0017*(a-hN);qe Zh+=.116*(a-hN-qe Zh zn}qc aw{J cs=1,ge=5;X dP=.09,im=.35,gA=.14,hG=.69 ZB gh,gq,eN,eC YJ fZ{cS aS,other;J bw,qQ,qh;X aH,ha YD cB;qs reverse(zY hV&dJ){dJ.i4(qQ);J a=aS.a,b=aS.b,c=aS.c,d=aS.d;
cS m{a,a+d-c,a+d-b,d,0,{}};m.hm zq m.apply zq za i:{a,b,c,d})Xe;--cc::qh zv;}J eB=7;X iq=.275,ju=.067,i8=.94;X jt=.47,jN=.59,eK=.024,gE=.32;X f8=1.,jF=.50,i5=1.012,ex=2.3,ep=.8;J jm=9,ii=43,f9=40,gz=3;qc eO{qv J K=4;J a8 Xd aU Xd aN,hQ Xd target Ze Xd bS Xz J q,cI[K]Xd qp[K]YD cT Yz{ZS<Xt zL a8 Zd){a8 Zd YH F ql zv ZS<Xt aU Zd=aN zJ cT(a8 Zd)){a8 Zd YH F ql zv F Z;}qg gD(qg){zH{a8 Xr hQ Xr bS Za ze zK=i ZY j zd j){zr Xo,y=zu Zd zJ aK Xm||Xi<=Xc l)target Za[bS Za++]=j zv za i=n;i;--i){++aN;cT(i zn q Y3 zc a8 Za)hQ[a8 Za]YH qw++q Zj q>K||q<2 zi q Y3 zL a8 Za){qp[q]ze zK YH j;j=hQ Zd)cI[q][++qp[q]]=zu Zd zh q;}F ql zv qc h4{qP fX=qz char;qv X fy=-1e90;qv J az=80000000;J d[4],x[4]Xd ch Xd r Xd O[4]Xd P[4]Xd lo[4]Xd hi[4]Xz J gF[4][4]Xd qu[4]Xd cY[4]Xd beg Xd L Xd H Xz J jV Ze Xd cb Ze Xd aN Ze Xd fG Xd qH[4][4]Xd qO[4][4]Ze YJ jS{J r zB m zB c ze unique_ptr<X[]>e8;unique_ptr<J[]>ew;unique_ptr<fX[]>trace;qs reserve(XN t){zc r<a)e8.qE(),e8.qE(new X[r=a]z2 m<b)ew.qE(),ew.qE(new J[m=b])Zj c<t)trace.qE(),trace.qE(new fX[c=t]zn}d6;X a Ze Xd b Ze Xd z Ze Xd w Ze Xd co;J hT,ay,iO,used;qi X eP(J i,YW,J y){F co*(ll(O Za[d Za]-O Za Zg)*Xc p-ll(P Za[d Za]-P Za Zg)*Xc o zn qs iP(J ej zx id[]={0,1,2,3};ZO eO::q zg zI<i zP zc eO::qp[id Za]>eO::qp[id Zd])swap(id Za,id Zd);
ZO 4 zg{d Xr i<eO::q?eO::qp[id Za]:0 zM u zs u<=d Za zh u){J y=x X1=eO::cI[id Za]Zk;ch Zf YH r Zf=u;O X1=O Za[u-1]+Xc o;P X1=P Za[u-1]+Xc p zv ZO 4 zg{za u zs u<=d Za zh u zx y=x X1;lo X1 zZ Xc l,lo Za[u-1]zX ZM 4 zP gF Xg Zk=gF Xg[u-1]zM p:Xc a2)gF Za[ch[p]]Zk zZ gF Za[ch[p]]Zk,r[p]zn hi Za[d Za]=n zM u=d Za;u;--u)hi Za[u-1]zQ V[x X1].r,hi X1)ZX}J m Y3{J y=Xo;fG Zf=i zJ ch Zf)beg[++m]YH}beg[m+1]=n ZY Z8 4 zh j zx k Zs u ze u<=d Zd zh u){zc u>ej)lo Zd Zk zZ lo Zd Zk,fG[x Zd[u-ej]]z2 u+ej<d Zd)hi Zd Zk zQ hi Zd Zk,fG[x Zd[u+ej+1]]-1)Z5(k<d Zl&&gF Zl Zd[k+1]<=u)++k;qu Zd Zk=gF Zd Zl Zk;cY Zd Zk=k zv za zm<4 zg Z8 4 zP zc i!=j zx a zB b Zs u ze u<=d Za zh u){qn(a<=d Zd&&(hi Zd Yu<lo X1||a<gF Xg Zk))++a Z5(b<d Zd&&lo Zd[b+1]<=hi X1&&gF Zd Za[b+1]<=u)++b;qH Xg Zk=a;qO Xg Zk=b zv J l zB h ze zG<=m zg{qn(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Z5(l<d Zl&&hi Zl[l]-l<i)++l;L Za zZ l,beg[zl 0,i-ej)]-i);H Za zQ h,beg[zf m,i+ej)+1]-1-i zn X g zZ 1,YB g);co=g*bf ZN al ZA(J u,J v){F E Zk[v].g-zy g*E Zk[v].e;}Zz v zs v zd v){X qQ=al(x[ch[v]][r[v]-1],v)zM u ze u zd u)w Zk[v]=al(u,v)-qQ;}za u ze u zd u)ZS<=d Zl Ym){a Zk Zg=w[x Zl Zg]Zk;b Zk Zg=w Zk[x Zl Zg];z Zk Zg=eP(0,k,u zn}qP D2[[gnu::vector_size(16)]]=X;qP I2[[gnu::vector_size(16)]]=Yr;qi D2 load(qa X*p){D2 v;qT(&v,p,16);F v;}qi I2 gm(qa ll*p){I2 v;qT(&v,p,16);F v;}
qi qs store(qs*p,Zq v){qT(p,&v,16 zn qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bq(J ej,ac&out,ZG){ay=iO=used=hT ze zL eO::gD(Z)||eO::q>4){hT=2;F fy;}iP(ej);J K=d Zl Zr A=d Y1 Zr B=d Yl Zr C=d[3]Zr sz=B*C*K;d6.reserve(4*sz,A*B*C,zf az,A*sz));X*e8=d6.e8.get zq J*ew=d6.ew.get zq fX*trace=d6.trace.get zq qY(aN,-1,qG aN);J v[4]Yw du[]={0,0,C,1}zM&u=v Y1;u<A zh u)za v2=qH Y1 Yl Zk;v2<=qO Y1 Yl Zk zh v2){v Yl=v2 Zz v3 zZ qH Y1[3]Zk,qH Yl[3][v2]),e zQ qO Y1[3]Zk,qO Yl[3][v2]);v3<=e zh v3){zL(iO++&1023)YF Yv){hT zs F fy;}v[3]=v3;J h=u+v2+v3;J l=L ZT,p=H ZT,id=v2*C+v3 Zz zm<4 zg{J j=v Za;l zZ l,zl qu Xg,lo Xg-h));p zQ p,zf cY Xg,hi Xg-h)Yx l>p)Y zJ ay+p-l+1>az){hT=3;F fy;}ew[u*B*C+id]=ay-l;fX*iC=trace+ay;ay+=p-l+1 ZB hS Xz qY(hS+l,0,(p-l zX*qG(ll));X*gH=e8+id*K;J qS[]={0,x Y1 Zk,x Yl[v2],x[3][v3]}zM zm<4 zg{X*b7=gH+i*sz Yj v Za){fill(XS z2!h)b7 Zl ze Y;}J j=v2-(i==2),k=v3-(i==3)Zj aN Zd Zg!=u-(i==1)){fill(XS);Y;}J ll zZ l,jV Zd Zg),rr zQ p,cb Zd Zg)Zj ll>rr){fill(XS);Y;}fill(b7+l,b7+ll,fy);fill(b7+rr Zr b7+p Zr fy);J y=qS Za;X f Zs c zs c<i zh c)f+=eP(c,v[c],y);X d1=i==1?0:w[qS Y1]Zf,d2=i==2?0:w[qS Yl]Zf,d3=i==3?0:w[qS[3]]Zf;X*gV=gH-du Za*K;J k0=ll;zb;k0<rr;k0+=2 zx k=k0;D2 e0=load(gV+k)+load(a Zf+k),e1=load(gV+sz+k)+d1,e2=load(gV+2*sz+k)+d2,e3=load(gV+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b7+k,e+load(z Zf+k)+f);
store(hS+k,gm(hS+k)|(t<<(i*2))zn za k=k0;k<=rr Ym){X e0=gV Zg+a Zf Zg,e1=gV[sz+k]+d1,e2=gV[2*sz+k]+d2,e3=gV[3*sz+k]+d3;X p0 zZ e0,e1),p1 zZ e2,e3);J t=((p1>p0)<<1)ZP b7 Zg zZ p0,p1)+z Zf Zg+f;hS Zg|=t<<(i*2 zn}gH[l]=h?fy:0.;iC Zl=hS[l]zM k=l ZY k<=p Ym){X e0=gH X6,e1=gH[sz+Y8]+b[qS Y1]Zg,e2=gH[2*sz+Y8]+b[qS Yl]Zg,e3=gH[3*sz+Y8]+b[qS[3]]Zg;X p0 zZ e0,e1),p1 zZ e2,e3);iC[k-l]=hS Zg|((p1>p0)<<1)ZP gH Zg zZ p0,p1 zn++used;aN[v2][v3]=u;jV[v2][v3]=l;cb[v2][v3]=p zv X ae=fy;J h=ZX ZO 4 zg zc e8[(i zX*sz-1]>ae)ae=e8[(i zX*sz-1],h=i zJ h<0){hT=4;F fy;}ZO 4 zg v Xr d Za;out=qq Y5 n;t;--t zx where=ew[(v Y1*B+v Yl)*C+v[3]]+v Zl;
#line 474 "ForkHaven-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zZ 1,YB g),jE=Yq g-YB g-co*(Yq c-YB c)-g*zy(Yq e-YB e);F jE zv qc h4{J cw=8,dR,hL,all;X iU,b3 YD iT(zx cP[4],c Y3{zr ae.Xk,j ze zb;j<c zh j zx z=cP Zd zJ aK Yf Zc||V Yf.r<=Xn zA}zc j==c zN c==4 zi cP[c++]=x zv zC}qs fI(ZG){X qu=zk zJ qu+.01 Yv||!iT())F;qq=ae;zL eO::gD(Z))F;J ay zs ZO eO::q zg ay*=eO::qp Za ZY J ej=ay<(qo-qu)*25.e6?n:zf n,cw);J dQ ze ZO 20&&dQ<2 YF+.005<qo zg{ac out;X bu=bq(ej,out,qo-.003 z2 hT)qk zh dR;all+=ej==n Zj bu>1.e-8&&Yq c<=B&&out zw>ag ZV){X a7=ag;qq=out;qV()zh hL;dQ ze b3 YY(Q+100000.*(n-1)ZZ{zc ej==n zA ej zQ n,ej*2)zh dQ zv iU=zk-qu zv qc bX{qP Bits=Zu;X qe(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)zl 1,g)))-c*bf-zy r;}qg fU(ac&p){Bits used;zH{zr p.Xk X4 used Zc||Xn>i||Xi<i||(XB&~used).any()zi used zD x zn F p.c<=B;}}qc cd{qv J M=10,T=Yi M YJ fY{J a,b,o,p,qu,l,r;}YJ b5{ll c;J g,r,cG;}YJ h8{J cG,v;}YJ hX{J m zB L[M],R[M],bo[M],dw[M];fY q[M];aO bu[M][M]ZB bb,et[M][M];J ds,dt,jq[M+1]ZB O[T],P[T],cp[T],h9;J b8[M],qy[M+1];};J hE,cm,gb,i0,cX,eN,ig;X aH,dp YD iQ(hX&d,zE Yp aZ,J qR){Ya m=d.m=aZ zo zJ m<2||m>M YA bh Xd qB Xd fC XQ ei XE fill(bh,bh+N,-1);ZO m zg{J t=aZ Za zJ t<1||t+qR-1>n||(i&&aZ Xp+qR>t)zi zr ZL Zh,y=ZL[t+qR-1];bh XF bh Zf YH d.q Xr{x,y,XM+(qR>1?Xc o:0),XL+(qR>1?Xc p:0),t,zl Xn,Xc l-qR zX,zf Xi,Xc r-qR zX};d.dw Xr i&&aZ Xp+qR==t;}z3 zx z=ZL Zd;qB Yf=j YD fixed=bh Yf<0;
fC Zd=fC Xw+(fixed?V Yf.o:0);ei Zd=ei Xw+(fixed?V Yf.p:0);}d.bb=a.c;d.ds=a.g;d.dt=a.e;d.h9 Zs x ze x<m zh x){ZJ u=d.q Zc;J l=u.l,r=u.r,j5 Zs z zs z zd z)zc bh Yf<0){zc b9[u.a]Yf||b9[u.b]Yf)l zZ l,qB Yf zX Zj aK[u.a]Yf||aK[u.b]Yf)r zQ r,qB Yf-qR);}Z9 bh Yf!=x&&(b9[u.a]Yf||b9[u.b]Yf))j5|=Yi bh Yf;d.bo XF j5;d.L XF l;d.R XF r;d.h9+=u.p Zz k ze k<m Ym){Ya t=aZ Zg;d.et Zg XF ll(fC[t-1])*u.p+ll(ei[n]-ei[t+qR-1])*u.o;Xs={0,0};zL d.dw Zg)Xs=Xs+E[ZL[t-1]][u.a]Zj k+1==m||!d.dw[k+1])Xs=Xs+E[u.b][ZL[t+qR]]Zj l<=t&&t<=r)d.b8 Zg|=Yi x;}d.bb-=d.et Zc Zc;d.ds-=d.bu Zc Zc.g;d.dt-=d.bu Zc Zc.e Zj d.dw Zc){qd e=E[d.q[x-1].b][u.a];d.ds-=e.g;d.dt-=e.e;}ZK ze y<x zh y)d.bb-=ll(d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cp Zl ze Ya g2=(Yi m)-1 Zz qy zs qy<=g2 zh qy){zr zp(qz)qy),k=qy^(Yi x);ZJ u=d.q Zc;d.O[qy]=d.O Zg+u.o;d.P[qy]=d.P Zg+u.p;d.cp[qy]=d.cp Zg Zz v=k;v;v&=v-1){Zq y=d.q[zp(qz)v)];d.cp[qy]+=zf ll(u.o)*y.p,ll(y.o)*u.p zn}F d.bb>=0&&d.ds>=0&&d.dt Z4}qg cK(qa b5&a,qa b5&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qg dF(zV b5>&v,b5 a,J az){X8 b:v)zc cK(b,a)){++cX;F Z;}size_t n ze X8 b:v)zL cK(a,b))v[n++]=b;v.resize(n)Zj az>0&&n>=size_t(az)){qd key=[](qa b5&q)->X{F.000015*q.g-zy q.r-q.c*bf;}ZN it=min_element(v zt v zz,[&](qd x,qd y){F key(x)<key(y zn)Zj key(*it)>=key(a)){++ig;F Z;}*it=v.back zq v.pop_back()zh ig;}zC}qg bq(ac&out,zE Yp aZ,ZG,J az,J qR=2){
qa X qu=zk zJ qo-qu<.003 zi hX d{}Yj iQ(d,a,aZ,qR))F Z zh hE;Ya m=d.m,g2=(Yi m)ZX zV zV b5>>h((Yi m)*m);zV h8>a9{{0,-1}};a9.reserve(4096);X qQ=a zw,ae=qQ;J bQ ze b5 cV{}ZN push ZA(J qy,J x,b5 q){zc qy==g2){X aM=bX::qe(q.c,q.g,q.r z2 aM<=ae ZV)F;ae=aM;bQ=a9 zo;a9 z1{q.cG,x});cV=q;}qw{ZJ ih=h[qy*m+x]Yj dF(ih,q,az))F;a9 z1{q.cG,x});q.cG=J(a9 zo)ZX ih z1 q);}}ZB dh[M][M+1]Zw zI<m zP{dh Zd[m]=Yh 55 zM k=m ZX k Z4--k)dh Zd Zg=(d.b8 Zg&(Yi j))?zf d.et Zg Zd,dh Zd[k+1]):dh Zd[k+1];}qd fi ZA(J qy,YW,J y,YR rem,b5 v){qd e=Xs zJ k&&d.dw Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.et Zg Zc+d.O[qy]*d.q Zc.p;v.g+=e.g;v.r+=e.e ZB lower=d.cp[rem]+(d.O[qy]+d.q Zc.o)*d.P[rem]Zz d0=rem;d0;d0&=d0-1){lower+=dh[zp(qz)d0)][k+1]zJ v.c+lower>B)F;}zc v.c+lower<=B){++i0;push(g2^rem,x,v zn}Zz x ze x<m zh x)zc(d.b8 Zl&(Yi x))&&!d.bo Zc)fi(0,0,0,x,g2^(Yi x),{d.bb,d.ds,d.dt,0})YD fV Zy za qy zs qy<g2 zh qy){zc zk Yv||a9 zo>195000){fV=Z;qk;}J qH=d.b8[zF(qz)qy)]&~qy,k=zF(qz)qy z2!qH zU++gb Zz i=qH;i;i&=ZW){zr zp(qz)i z2 d.bo Zc&~qy zU Ya rem=g2^(qy|(Yi x))Zz b=qy;b;b&=b-1){J y=zp(qz)b);zb qd v:h[qy*m+y])fi(qy,k,y,x,rem,v);}}}cm+=fV;aH+=zk-qu;zL bQ zi out=a Zz i=m X2){zL bQ zi qa qd z=a9[bQ];qa qd q=d.q[z.v];Yq a[aZ Za]=Y7 zJ qR>1)Yq a[aZ Za+1]=q.b;bQ=z.cG;}Yq qK Zn bQ||Yq c!=cV.c||Yq g!=cV.g||Yq e!=cV.r||!bX::fU(out)zi++eN;dp zZ dp,ae-qQ);zC}}qc ev{qv J g7=11 YJ hU{J to;float au;};
qj g3{J n;J a[9];X v;}YJ dZ{z4 at;X au;};J ie,eH,fh,hj,gg,fR,f0;X aH,dp;X qe(X G,ll eP,qa aO&e){F e.g-G*(bf*eP+zy e.e zn zV dZ>cU(zE J cn,X aP){qa X G zZ 1,a.g),js=cn==0?.88:cn==1?.23:1.41;J P XQ O XE za k zs k zd k){zr ZL Zg;P Zg=P X6+XL;O Zg=O X6+XM;}zV pair<float,J>>qW;array<zV hU>,N>d4 ZN bD ZA(ZH){qa zr ZL Za,y=ZL Zd ZB o=O Xw,p=P[n]-P Zd Zj i<j)o-=XM;qw p-=XL ZB g9=ll(O Xp)*XL+ll(P[n]-P Za)*XM;F o*XL+p*XM-g9;};zH{zL(i&7)YF ZU qa zr ZL Za;qa qd a7=E[ZL Xp]Zc+E Zc[ZL[i+1]];zV hU>v;zK=Xn;j<=Xi zP zc abs(i-j)>1){Ya l=ZL Xw,r=ZL[j+1],y=ZL Zd;qa qg a0=l&&XC[l],b0=r&&XB[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zU qa qd e=E[l]Zc+E Zc[r]-a7;X au=qe(G,bD(i,j),e)+(1-js)*G*bf*bD(i,j)-14500.*(a0+b0);au+=cn==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j))Zj au>-45000.)v z1{j,float(au)});}qd e5=[](qd a,qd b){F a.au>b.au;}Zj v zo>g7){qC(v zt v YS+g7,v zz,e5);v.resize(g7 zn zL v zR){sort(v zt v zz,e5);qW Z1(-v Zl.au,i);d4 Xr qU(v zn}J fl zQ 27,J(qW zo)z2 J(qW zo)>fl)qC(qW zt qW YS+fl,qW zz);qW.resize(fl)Xb(qW zt qW zz);zV dZ>out,a7 ZN dF ZA(qa g3&b,X aM){z4 at(b.a,b.a+b.n)Xb(at zt at zz);aM+=480.*b.n;zb ZJ u:a7)zc u.at==at){u.au zZ u.au,aM);F;}a7 z1{qU(at),aM});}ZN jj=[](qd a,qd b){F a.v>b.v;};zb qd[_,u]:qW)zc zk<aP){zV g3>bm{{1,{u},0.}},qr;float jG=-95000.f Zz d zs d<=7&&!bm zR YF<aP zh d){qr Zv
X8 b:bm)zb qd[j,au]:d4[b.a[d-1]]){zc j==u&&d>=3){++hj;dF(b,b.v+au);Y;}zc d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+au<jG zU g3 v=b;v.a Yy=j;v.n=d ZY v.v+=au;qr z1 v)zh fh;}zc qr zo>11){qC(qr zt qr YS+11,qr zz,jj);qr.resize(11 zn bm.swap(qr);}}qd qB=[](Zq a,Zq b){F a.au>b.au;}Xb(a7 zt a7 zz,qB);Ya cb=min<J>(17,a7 zo);gg+=a7 zo;ZO cb zg{zc zk ZU zc i<8)out z1 a7 Za);zK=i ZY j<cb zP{z4 v;set_union(a7 Za.at zt a7 Za.at zz,a7 Zd.at zt a7 Zd.at zz,back_inserter(v))Zj v zo<5||v zo>cd::M||v==a7 Za.at||v==a7 Zd.at zU qg dup=Z;X8 z:out)zc z.at==v){dup Zy qk;}zL dup)out z1{qU(v),.56*(a7 Za.au+a7 Zd.au)+2500.})Zj out zo>=27 zA}zc out zo>=27 zA}sort(out zt out zz,qB);F out;}qg fI(ac&out,zE J cn,ZG){qa X qu=zk zJ n<31||qo-qu<.025 zi++ie ZN bc=cU(a,cn,zf qo-.010,qu+.047)z2 bc zR)F Z zh eH;ac ae=a YD good=Z;YW ze zb ZJ[v,r]:bc){zc zk+.004 Yv||k>=10)qk Ym zh fR;ac p zJ cd::bq(p,a,v,zf qo,zk+.018),19,1)&&p zw>ae zw ZV){ae=p;good=ql zh f0;}}aH+=zk-qu;zL good zi out=ae;dp zZ dp,ae zw-a zw);zC}}qc ce{qv J i9=6 YJ cD{J i zB j zB k zB fa zB fb ze ll al ze aO g{};X qB=-1e90;}YJ jd{cD a[i9];J n ze};J iF,cm,gB,iX,dU,fA,dp,gM;Yr fR,cM,rej;X bu,aH;qs qx(jd&b,cD x){YW zQ b.n,i9-1 z2 b.n==i9&&x.qB<=b.a Zg.qB)F Z5(k&&x.qB>b.a X6.qB)b.a Zg=b.a X6,--k;b.a Zg=x;b.n zQ i9,b.n zX;}aO qH(zE ZH){F E[ZL Xp][ZL Zd]-E[ZL Xp][ZL Za];}
aO qO(zE ZH,J w){F E[ZL[j+w-1]][ZL[i+w]]-E[ZL[i+w-1]][ZL[i+w]];}cD f5(zE qa ll*O,qa ll*P,ZH,J w){ll q=O[i+w-1]-O Xp,r=O[j+w-1]-O Xw,p=P[i+w-1]-P Xp,s=P[j+w-1]-P Xw ZB eP=(r-q)*(P Xw-P[i+w-1])+(p-s)*(O Xw-O[i+w-1])+r*p-q*s;aO e=qH(a YX j)+qO(a YX j,w)+qH(a,j,i)+qO(a,j YX w);F{i,j,w,J(r-q),J(s-p),eP,e};}qg f6(cD a,cD b){za i:{a.i,a.j})zK:{b.i,b.j})zc i<j+b.k&&j<i+a.k)zC F Z;}pair<ll,aO>iz(zE cD x,cD y){ll c=x.al+y.al;aO e=x.g+y.g;J L Yl={x.i,x.j},R Yl={y.i,y.j}ZN ik ZA(J a0,J a1,J b0,J b1){F E[ZL[a1]][ZL[b1]]-E[ZL[a1]][ZL[b0]]-E[ZL[a0]][ZL[b1]]+E[ZL[a0]][ZL[b0]];}Zz p ze p<2 zh p)za q ze q<2 zh q){Ya i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=ll(sign*x.fa)*y.fb Zj i+x.k==j)e=e+ik(i+x.Y8,L[p^1]+x.Y8,j,R[q^1]);}qw{c+=ll(sign*y.fa)*x.fb Zj j+y.k==i)e=e+ik(j+y.Y8,R[q^1]+y.Y8 YX L[p^1]);}}F{c,e};}X au(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bf-zy r;}qg fI(ac&out,zE X aP){zc n<24||zk+.009>=aP zi++iF;qa X t=zk,g0=t+.70*(aP-t),fu zZ 1,a.g),hR=zy fu,pay=fu*bf ZN L=Yk>>(),R=Yk>>zq ll O Ze{},P Ze{};zH{O Xr O Xp+V[ZL Za].o;P Xr P Xp+V[ZL Za].p;}qd bJ ZA(aO e){F e.g-hR*e.e;}Zz w:{7,1,13,3,21,5,34,9}){zc w*2+1>n||zk>=g0 zU J l Xd r Xz Zu eh Xd dq Ze Zz zm+w-1 zd i){Xq zs r Xr n-w+1 ZM w zP{zr ZL[i+j];Xq zZ Xq,Xn-j);r Za zQ r Za,Xi-j);eh Za zD x);dq Za|=XB;}}za zm+w*2 zd i){zc(i&7)==0 YF>=g0 zA J z=w>=5?1:0;
zK zZ i+w Zr Xq);j<=r Za zP{zc i<XJ||i>r Zd||(dq Zd&eh Za).any()zU++fR;cD q=f5(a,O,P YX j,w);X v=bJ(q.g)-pay*q.al;Y6(qH(a YX j));qx((*L)Za Yf,q);Y6(qH(a,j,i));qx((*L)Zd Yf,q);Y6(qO(a YX j,w));qx((*R)[i+w-1]Yf,q);Y6(qO(a,j YX w));qx((*R)[j+w-1]Yf,q);}}}X a7=a zw,ae=a7 ZV YD eN=Z Zz k zs k<n Ym){zc(k&7)==0 YF+.0007 ZU zb ZJ a0:(*R)Zg)zb ZJ a1:(*L)[k+1])ZO a0.n zg zI<a1.n zP{cD x=a0.Xk,y=a1.XD Zj f6(x,y)zU++cM ZN[eP,e]=iz(a,x,y);qa ll c=a.c+eP Zj c>B zU qa qg m0=a.c+x.al>B||au(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a7 ZV;qa qg m1=a.c+y.al>B||au(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a7 ZV;zL m0&&!m1 zU qa X v=au(c,a.g+e.g,a.e+e.e z2 v<=ae zU ac q=a ZN iW ZA(cD z){ZO z.k zg swap(Y7[z.i+i],Y7[z.j+i]zn;iW(x);iW(y);q.qK Zn q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}Zu aU YD cB Zy zH{zr Y7 Za zJ Xn>i||Xi<i||(XB&~aU).any()){cB=Z;qk;}aU zD x);}zL cB zU Ya qX zZ x.k,y.k);dp zZ dp,qX);gM zZ gM,2*(x.k+y.k));dU+=m0&&m1;fA+=a.c+x.al>B||a.c+y.al>B;ae=v;out=q;eN Zy}}++cm Zj eN){++gB;bu zZ bu,ae-a7 zn aH+=zk-t;F eN;}}

qs d9(ZG zN zk Yv)F;qq=ae;Yb ir zq cc::init zq ZO 4096 zg{cN Xr-log(-log((i+.5)/4096.));cN[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zn X qu=zk,dI=iq YE;ZF)Xe;J cf zB ca ze ll fo zB jP zB iV zB jH zB aN ze X bm=qu Z5(ql){zc(e9&15)==0||aD-aN>=250000){bm=zk;aN=aD;}zc bm Yv)F;X YQ/(qo-qu);qD qg g1=Z;zL g1&&ak>.38&&n>=39&&qo-bm>.27){g1 Zy ac q Zj ev::fI(q,ae,0,zf qo-.084,bm+.164))&&q zw>ag ZV){qq=q;qV zq Yb zI zd j)aR[zu Zd]=W[zu Zd][zu[j+1]];}XY)F;YQ/(qo-qu);}qD qg fB=Z;zL fB&&ak>.60&&n>=31&&qo-bm>.29){fB Zy ac q YD io=ce::fI(q,ae,zf qo-.14,bm+.107));
#ifndef SEAM_BLOCKS_KEEP
zc io&&q zw>ag ZV){qq=q;qV()zh ce::iX;Yb ZS zd k)aR[zu Zg]=W[zu Zg][zu[k+1]];}
#endif
XY)F;YQ/(qo-qu);}dD::f4(ak z2 dD::bz&&ak>=dD::jy){ac current=qq;X a7=ag;h4::fI(qo);dD::final(qo);qq=ag>a7+1e-12?ae:current;Yb ZF)Xe;dD::bz ze XY)F;YQ/(qo-qu zn eS r{};r.af=aY(n zX;J jO=(eB&2)?aY(gz):3 ZM jO zh j zx d=aY(n zX ZN w=[](YW){F W[zu Zg][zu[k+1]];}zJ w(d)<w(r.af))r.af=d;}++e9;J lo=n,hi ze J cl=(eB&2)?jm+aY(ii):4+aY(14);cS a9[64];zY hV dJ;copy_n(zY iI,2,zY bB)ZN cZ ZA(J e){zr zu[e],y=zu[e+1];J*p=&W Xm;dJ.di(*p,-zY S*(1+zY bm)zn;X T=(eB&1)?dI:aa*(iq*(1.-ak)+.006*ak);ac fs,hw=qq;X hv=qq zw,hB=ag;X ef=-1e100;J aG ze aw::fZ ah{};Y0 h1 wait{},b3{}YD bN=Z,d7=Z,jZ=Z,eu=Z,contains=Z YD da=Z,bI=Z zM k ze k<cl Ym){r.beta=(k+1==cl)?0.:i8+fS()*(i5-i8);r.eL=aa*ju*(1.-jF*ak)*fS zq r.ea=YB g*bf;zY bm=k;r.c5(wait,k+2<cl,k);r.scan Zn k&&bx&&a9 X6.b==a9 X6.c&&zY bB Zl&&aY(100)<dV){qd p=&a9 X6 Zj bx>1){bD<1>(r,p);bD<-1>(r,p ZZ zc Yd 1)bD<1>(r,p);qw bD<-1>(r,p Yx aY(100)<eG&&((Yd 1)?bD<1>(r):bD<-1>(r)))++ez zJ k)h7::jB(r.af,r.aq)Zj ah.cB){qP qc aw zh gh;X cW=ah.aH+zl 0.,r.aq)YD back=cW+dP YE<ah.ha+h7::ic(ah.bw z2 cs==2)back=back&&k<=2 Zj cs==3)back=back&&ak>.42 zJ back){++gq;ah.reverse(dJ);wait=b3;bN=jZ;d7=eu;--k;da Zy r.qU=ah.other;r.qr=ah.bw;r.aq=ah.ha;r.qM=-1.e100 zh ah.qh;}ah.cB=Z;}zc r.aq<-1e10 zA X qA=qq Z6 J gi=dJ.used;zY bm=k;b3=wait;jZ=bN;eu=d7;bN|=d7;cS q=r.qU;a9 Zg=q;q.hm zq
cZ(Y7);cZ(q.b);cZ(q.d z2 q.b!=q.c)cZ(q.c);lo zQ lo,Y7);hi zZ hi,q.d);q.apply()zh er ZN c8 ZA(J i zx&w=W[Xo][zu[i+1]];dJ.dT(w);aR[Xo]=w;};c8(Y7);c8(q.d);c8(Y7+q.d-q.c z2 q.b!=q.c)c8(Y7+q.d-q.b);qV zq r.af=r.qr Zj(Y0 cs&1)&&k+1<cl)d7=wait.apply(q,r.af);X val=qq Z6 cc::sample(r.af,val)Zj val>ef){fs=qq;ef=val;aG=k ZY bI=da;contains=bN zJ da)++aw::eN;}zc aw::cs&&ah.qh<aw::ge&&r.aq-r.qM<aw::hG YE&&k+1<cl){X aH=(val-qA)*av zJ aH<r.qM-aw::gA YE){ah.aS=q;ah.other=r.bs;ah.qQ=gi;ah.aH=aH;ah.bw=r.aI;ah.ha=r.qM-aw::im*r.eL*3.;ah.cB=ql zv zc(er&63)==0||aD-aN>=250000){bm=zk;aN=aD zJ bm Yv zA}zc eB&4){X dr=(val-hv)*av-zf 0,W[zu[r.af]][zu[r.af+1]])Zj(Y0 cs&4)&&k+1<cl)dr+=wait.hA Zn dr<-(gE YE+ex*T)&&!ah.cB)qk zv dJ.i4 Zn cc::qh)cc::cY(cc::qh>=cl)zh ca Zj aG&&ef>hv+T/av*hu[Yd 65535]){qq=fs zJ ef!=hv){++cf;jP+=aG;}qw++jH Zj ag>hB){++fo zJ contains)++Y0 gn zJ bI)++aw::eC zv qw{++iV;qq=hw;}zc(eB&1)&&ca>=f9){X target=jt*pow(1.-ak,f8)+eK;dI=qN(dI*exp(ep*(target-X(cf)/ca)),.004 YE,jN YE);cf=ca ze}zc(eB&8)&&qq zw<ag-24.*T/av){qq=ae;lo ze hi=n;}zc hi>lo zN(hi-lo)*12>n)Yb qw bK(lo Zr hi)Z7 lo;i<=hi zg Xe;}cc::sync(zn}qc je{qP qc dD;J cI Xd d8 Xd em Xd first Ze Xd ht[g4*8]ZB c4 Xd dR,ay,eZ,i3;bO by Ze YJ bP{ll qe;U qL;J aX,k;}aj[g4*2];J ck(J t,qa bO&ao zx d=t ZX zb;;zx b=first Zh Yy,cA ze ZO 8 zg cA+=__builtin_popcountll(ao.Xk&by Zm.Xk);J qh=t-1-(b-em Zm)+cA zJ qh==em Zm)F b zJ qh<0||qh>=d)F 0;d=qh zv
qg bq(ZG,J az,qg aA,ll bl){++dR;a5*ax=GA,*qr=GB;a5&a3=ax Zl;a3 Zw J qB Xd l Xd o Xd p Xd freq XE zH{cI Za YH o Xr aA?Xh p:Xh o;p Xr aA?Xh o:Xh p;}sort(cI Zr cI Wa[&](YR y){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});ZF){cnt Za ze bo Za Zw qF Za Zw by Za Zw}U br zB cy=479811351 ZB db=dX;op Zl Y3{zr cI Za;qB Zc YH d8 Xr aA?YN Xn:Xi;Xq=aA?YN Xi:Xn;++freq[d8 Za];qF[Xq]zD i);by[d8 Za]zD i z2!(i&31))a3.a2[i/32]=br;op Xr(U(p Zc)<<32)+o Zc;db+=ll(J(br))*p Zc;br+=op Za;cy^=cy<<13;cy^=cy>>7;cy^=cy<<17;b4 Xr cy;a3 Y2 zD i);a3.qL^=b4 Za;}zH{zr cI Za;c4 Za ze Z8 i zh j zx y=cI Zd zJ d8 Za<=XJ||(aA?b9 Xm:aK Xm))c4 Za+=o Zc*p Zf-o Zf*p Zc;}db+=c4 Za;Zq qI=aA?X0 Xu Zj qI zR)a3.aT zD i)zM y:qI){J j=qB Zf Yj bo Za.cr(j)){bo Za zD j);gt Zd[cnt Zd++]=i zv freq Za+=freq Xp;em Xr i-freq Za ZM 8 zP{qF Za.XD|=qF Xp.XD;by Za.XD|=by Xp.XD zv zc db>bl zi za t=n;t;--t)za d ze d zd d)first Zh Yy=em Zh<=d?t:first[t+1]Yy;ZD)XO(i<=n?op Za:0 zn J qh=1,sz=8 Z5(sz<8*az)sz*=2;aL Zl.dc=db zM zT zN zS J dC ze ll dA=bl;qY(ht,0,sz*qG(J))ZN gR ZA(){++i3;qC(aj,aj+az,aj+dC,[](Z3 a,Z3 b){F a.qe==b.qe?a.qL<b.qL:a.qe<b.qe;});dA=aj[az].qe;dC=az;qY(ht,0,sz*qG(J))ZM dC zh j zx u=aj Zd.qL&(sz-1)Z5(X9)u=(u zX&(sz-1);X9=j+1 zv zM g ze g<qh zh g){zL(g&63)&&zS ZJ z=ax[g];J b=ck(t,z Y2)zh ay;ZO 8 zg{
U qy=z.aT.Xk&qF Zh.Xk&by Zm.Xk Z5(qy zx k=i YU(qy);qy&=qy-1 zh eZ;U a=qA(z,k)ZB bF=ll(J(op Zg))XH-c4 Zg ZB v=aL[g].dc+bF zJ v>dA zU U qL=z.qL^b4 Zg;J u=qL&(sz-1)Z5(X9){ZJ a7=aj[X9-1]zJ a7.qL==qL){bO x=z Y2,y=ax[a7.aX]Y2;x.hk(k);y.hk(a7.k);zL memcmp(&x,&y,qG x)zA}u=(u zX&(sz-1 zn zL X9){X9=++dC;aj[dC-1]={v,qL,g,k};}Z9 v<aj[X9-1].qe)aj[X9-1]={v,qL,g,k}zJ dC==az*2)gR(zn}}zL dC zi zc dC>az)gR zq qh=dC ZM dC zP{qd u=aj Zd;YW=u.k;cM Zh Zd=(u.aX<<9)|k;aL Zd.dc=u.qe;ZJ y=qr Zd;y=ax[u.aX];y.qL=u.qL;y Y2.hk(k);y.aT.hk(k)zM d ze d<cnt Zg zh d){J v=gt Zg Yy Yj y Y2.aW(bo[v]))y.aT zD v zn za d=(k>>5)ZY d<=n/32 zh d)y.a2 Yy-=op Zg;}swap(ax,qr zn ac q=qq Z7 n,h ze i;--i zx z=cM Za ZT;Y7[aA?YN i:i]=cI[z&511];h=z>>9;}q.qK Zn q.c!=aL Zl.dc||q.c>bl zi qg aU XE zH{zr Y7 Za Yj x||x>n||aU Zc||Xn>i||Xi<i zi ZK Xu)XA Zy}qq=q;qV zq zC}qs find(ZG){za az:{128,1024,4096})za r ze r<2 zh r){zc ai||zk Yv)F;bq(qo,az,r,az==128?an.c:B zn}}qc jf{qP qc dD YD iD(Yp p,J*qA,J*bY,ZG,ac&res){qv J Q=11;J n0=p zo,q zB l[Q]Yw a[Q]Xd o[Q]XQ cE XQ aC XQ dk Ze[Q]Zw U bV[Q],hz zs{qP qc eO zM zj n0 Zt{a8 Xr hQ Xr bS Za ze zK=i ZY j<=n0;j ZI aK[Yt[p Xp]][Yt[p Xw]])target Za[bS Za++]=j;}za i=n0;i;--i)++aN,cT(i)zM zj n0 Zt zc a8 Za)hQ[a8 Za]=i Zz zj n0 Zt zL a8 Za zN q==Q zi zK YH j;j=hQ Zd zx y=Yt[p Xw];
o[q][l[q]+1]=o[q][l[q]]+Xc o;a[q][l[q]++]=y;}q++zv J first XQ db Xd qW Ze zM k ze k<n0;k zW{zc k)cE Zg=cE X6+(p Zg!=p X6 zX zJ k&&cE Zg!=cE X6)first[cE Zg]=k;aC[cE Zg]=k;zr Yt[p Zg];db Zc ze qW XF n0 ZX qn(db Zc<n0&&!ci[db Zc].cr(x))db Zc++Z5(qW Zc>=0&&!ci[qW Zc].cr(x))qW Zc--;}zc q<2 YA m=cE[n0-1],D zB jb[Q][Q];XG{bV Xr hz zJ hz>(~U(0))/(Xq zX zi hz*=Xq+1 ZM i;j zW jb Xg=D,D+=(Xq zX*(XJ zX Zz k:p)ZK ze y<Xq;y ZI b9[Yt Zg][Xk Zf])dk[Yt Zg]Xr y ZY}qa ll fW=Yh 60 Zj ll(D)*(m zX>1300000||m>12||ll(n0 zX*D>4500000 YA qQ[Q],qR ze XG qQ Xr qR,qR+=Xq ZY Yn d((m zX*D),f((m zX*D),al(m*qR*q),mu(al zo)ZB hH XE qd b2 ZA(J b,J i,J s,J j){F((b*qR+qQ Za+s)*q+j zn ZN du ZA(YW,J i,J s,J j,J t zx y=Xk ZC;ZJ x=V Zf YD fail=dk Zf Zd>t||zl{s+t,db Zf,first[cE Zg]})>zf{s+t+n0-Xq-XJ,qW Zf,k});F 4000000000LL*fail+ll(o Za ZC+qA Zg+(q-1)*o Zd Zh)*x.p+ll(bY Zg)*x.o;}zM b ze b<m;b zW{J v=aC Zm;J gp=bY[v]-bY[v+1],go=qA[v+1]-qA[v];XG{ll x Zs z zs z<=Xq;z zW{ZJ u=V[Xk[z-1]];x+=ll(gp)*u.o-ll(go)*u.p X7 j)al[b2(b YX z,j)]=-x zv}J bz=m?20:0 Zz it ze it<=bz;it zW{fill(d zt d zz,fW);fill(f zt f zz,fW);fill(mu zt mu zz,fW)Zz zm<q Zt zI<i;j++zx w=XJ Zr h=jb Xg;d[h+D*m+Xq*w+XJ]=f ZT Zs b=m;b Z4 b--)za s=Xq;s Z4 s--)za t=XJ;t Z4 t--zx r=h+D*b+s*w+t,k=aC Zm ZB&v=d[r]Zj b<m)v=d[r+D]+al[b2 Xy]+al[b2(b,j,t,i)]zJ s<Xq)v zQ v,d[r+w]+du(k YX s,j,t));
zc t<XJ)v zQ v,d[r+1]+du(k,j,t YX s)Yx it<bz)za b ze b<m;b zW ZR<=Xq;s zW za t ze t<=XJ;t zW{J r=h+D*b+s*w+t,k=aC Zm,u=b2 Xy,v=b2(b,j,t,i z2 s<Xq)f[r+w]zQ f[r+w],f[r]+du(k YX s,j,t))Zj t<XJ)f[r+1]zQ f[r+1],f[r]+du(k,j,t YX s))ZB z=f[r]+al Zk+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZT;mu Zk zQ mu Zk,z);mu[v]zQ mu[v],z Yx zS}za b=m ZX b Z4 b--zx dN=aC Zm ZY Yn u(qR),cH((q zX*(dN zX,fW),gu(cH);XG ZR<=Xq;s zW{zI<q;j ZI j!=i)u[qQ Za+s]-=al[b2 Xy];}J W=dN ZY cH Zl=gu[q*W]Zs k ze k<q;k zW ZK ze y<=dN;y++zx a=k*W+y,z=(q-k)*W+y zJ cH Yu!=fW)ZR<=zf l Zg,dN-y);s zW cH[a+W+s]zQ cH[a+W+s],cH Yu+u[qQ Zg+s]z2 gu Yf!=fW)ZR<=zf l[q-1-k],dN-y);s zW gu[z-W+s]zQ gu[z-W+s],gu Yf+u[qQ[q-1-k]+s]zn hH Zm=hH[b+1]+cH[q*W+dN]zJ it==bz zU XG ZR<=Xq;s zW{ll h=fW Zz v ze v+s<=dN;v ZI cH[i*W+v]!=fW&&gu[(i zX*W+dN-s-v]!=fW)h zQ h,cH[i*W+v]+gu[(i zX*W+dN-s-v]z2 h==fW zU ll hN=h+u[qQ Za+s]-cH[q*W+dN]X7 j)hN+=mu[b2 Xy]X7 j){YW=b2 Xy ZB z=(hN/q-mu Zg)/(m zX;al Zg+=z zJ abs(al Zg)>(Yh 45)zi}}}}Yn().swap(f);Yn().swap(d);Yn jh((n0 zX*D)zM zm<q Zt zI<i;j zW{J w=XJ Zr h=jb Xg zM k=n0 ZX k Z4 k--zx b=cE Zg,jx=aC Zm==k&&b<m Zz s=Xq;s Z4 s--)za t=XJ;t Z4 t--zx r=h+D*k+s*w+t ZN get ZA(YR y){F jh[D*(k zX+h+x*w+y]+(jx?al[b2(b YX x,j)]+al[b2(b,j,y,i)]:0LL zn ZB z=get(s,t)Zj k==s+t+n0-Xq-XJ)z+=4000000000000LL;
zc s<Xq&&ci Zg.cr(Xk ZC)&&dk[Xk ZC]Zd<=t)z zQ z,get(s Zr t)+du(k YX s,j,t))Zj t<XJ&&ci Zg.cr(XD Zh)&&dk[XD Zh]Za<=s)z zQ z,get(s,t zX+du(k,j,t YX s));jh[r]=z zv zc zS}qj b5{ll aH;U key;J qS,aX;};zV b5>b7={{0,0,0,-1}};J ht zQ n0+2,19);z4 index(Yi ht);zV pair<ll,J>>c0={{0,0}};J dC ze qn(!c0 zR){pop_heap(c0 zt c0 zz)ZN[f,g]=c0.back zq c0.pop_back Zn b7[g].qS<0 zU b7[g].qS=~b7[g].qS Yj(++dC&255)&&zS b5 qq=b7[g];J x[Q],k zB fu ze XG x Xr YB key/bV Za%(Xq zX,k+=x Za,fu+=o Za[x Za]zJ k==n0){res=an Z5(k)res.a[p[--k]]=~b7[g].qS,g=b7[g].aX;zC}XG zc x Za<Xq){J y=Xk[x Za]Yj ci Zg.cr(y)zU qg ok Zy zI<q;j ZI x Zd<dk Zf Zd)ok=Z;zL ok zU U key=YB key+bV Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z5(XW&&b7[XW].key!=key)h=(h zX&((Yi ht)-1)ZB eP=YB aH+ll(fu+qA Zg)*Xc p+ll(bY Zg)*Xc o Yj XW zN b7 zo>=200000){F Z;}XW=b7 zo;b7 z1{Yh 60,key,0,0}zn J id=XW;ZJ u=b7[id]zJ u.qS<0||u.aH<=eP zU u={eP,key,y,g};J z0=k+1==n0?m:cE[k+1],h0=D*(k zX ZB iu=eP*(q-1)+hH[z0]zh x Za Zz z zs z<q;z zW zI<z;j zW iu+=jh[h0+jb Yf Zd+x Yf*(XJ zX+x Zd];--x Za Zj c0 zo>=450000 zi c0 Z1(-iu,id);push_heap(c0 zt c0 zz zn}F Z;}ll ay,eZ;J iB,ga YD jz(Yp p,ZG zx m=p zo zJ m<=1)zC J qB Xd qA Xd bY Xd lo Xd hi Xz bO all;zH qB[Yt Za]=i Zz i:p)all zD Yt Za);U qL zB random=37499816439ULL ZM m zP{zr Yt[XV],l=Xn,r=Xi;bo Zc Zw ZK Xu)zc YP(y))bo Zc zD y);qw l zZ l,qB Zf zX;
ZK:X0)zL YP(y))r zQ r,qB Zf-1);lo XF l;hi XF r zM t ze t<m zh t)zc l<=p Zh&&p Zh<=r)ci Zh zD x)YC<<13 YC>>7 YC<<17;b4 XF random;qL^=random;}J o zB w Y3 zL YP(Yt Za))w+=V[Yt Za].p Z7 1,t ze i zd i){zr Yt Za Zj YP(x)){qA Zh=o;bY[t++]=w;}qw o+=XM,w-=XL;}ac q zJ iD(p,qA,bY,qo,q))goto gl;{bO jW Ze={}zM z:p zx y=Yt Yf zM h:p){zr Yt ZT Zj y==x||hi Zc>hi Zf||b9 Xm||b9 Zf Zc zU qg ok Zy za a:Xc suc)zc YP(a)&&!XC Yu&&lo Yu<=hi Zc){ok=Z;qk;}zL ok zU J a=Xc o-XM,b=XL-Xc p ZB d=ll(Xc o)*XL-ll(XM)*Xc p zJ a<0||b<0 zN d<=0||m>96 zU za YL n&&d>=0 zh t)zc t!=x&&t!=y zx hd=YP(t)?lo Zh:qB Zh,cb=YP(t)?hi Zh:qB Zh Zj cb>zl lo Zc,lo Zf)&&hd<hi Zc)d+=zf 0LL,ll(a)*V Zh.p+ll(b)*V Zh.o zn}zc d>0||(d==0&&x<y))jW Zf zD x Yx zS}qj gC{bO ao;U h;J bv ZB val;};zV gC>a,b;zV qz>trace;qD J es[Yi 17];J qu Xz a.assign(1,gC{all,qL,0,0});trace Zv za t ze t<m zh t){qu Zh=trace zo zJ qu Zh>12000000 zi qY(es,0,qG es);b Zv zI<(J)a zo zP{zL(++ay&63)&&zS ZJ u=XD;bO aT Zz z ze z<8 zh z){U f=u Y2.a Yf&ci Zh.a Yf Z5(f zx y=z YU(f);f&=f ZX zL u Y2.aW(bo Zf))aT zD y zn}za z ze z<8 zh z){U f=aT.a Yf Z5(f){J y=z YU(f);f&=f-1 zJ aT.aW(jW Zf))Y zh eZ ZB qe=u.val+ll(u.bv+qA Zh)*Xc p+ll(bY Zh)*Xc o;bO ao=u Y2;ao.hk(y);U h=u.h^b4 Zf;J id=h&131071 Z5(es[id]){ZJ v=b[es[id]-1]zJ h==v.h&&!memcmp(&v Y2,&ao,qG ao)zA
id=(id zX&131071;}zL es[id]zN b zo==65536 zi b z1{ao,h,u.bv+Xc o,Yh 61});es[id]=b zo;trace z1 0 zn YW=es[id]-1 zJ qe<b Zg.val)b Zg.val=qe,trace[qu Zh+k]=(j<<9)|y zv}zc b zR zi a.swap(b zn q=an Zz i=m-1,k ze i Z4--i){qz h=trace[qu Za+k];Y7 XZ=h&511;k=h>>9 zv gl:q.qK zq J aU XE zH{zr Y7 Za X4 aU Zc||Xn>i||Xi<i zi ZK Xu)XA zs}zc q.c<an.c){qq=q;qV(zn zC}qs fI(ZG){zV zV J>>bn(1);zH bn Zl z1 i)Z5(!bn zR YF<qo){qd p=qU(bn.back());bn.pop_back zq J m=p zo,a zB b zB ae ze ZO m zg{J lo=n,hi ze zK YH j<m zP{ZJ v=V[Yt[XV]];lo zQ lo,v.l);hi zZ hi,v.r)Zj i&&lo<=p Xp zA zc j+1<m&&hi>=p[j+1]zU J d zQ j+1-i,m-Yc+i z2 d>ae)ae=d,a=i,b=j+1 zv zc ae){bn Z1(p YS+a,p YS+b);p.erase(p YS+a,p YS+b);bn z1 qU(p)ZZ{++iB ZM m zP ci Zd Zw ga+=jz(p,qo zn}}}qc jg{J cX ze qg bF(YR y){F Xi<Xc l||(XC&b9 Zf).any(zn qs fI(){zO){cX+=erase_if(X0,[&](J y){F bF(x,y zn);erase_if(Zb a2,[&](J y){F bF(y,x zn zn}}qc SP{qj bW{J O,P;z4 v;};J jC,jJ,fH YD qA(qa bW&a,qa bW&b){F ll(a.P)*b.O>ll(b.P)*a.O;}zV zV J>>cj(Zu ao,qg hh){zV zV J>>z Z5(ao.any()){size_t x=ao._Find_first zq ao.qE(x);z Z1(1,x);ZJ v=z.back zq zb size_t i ze i<v zo zg{J u=v Za ZN qy=b9 Zk|aK Zk;qy=(hh?qy:~qy)&ao;ao^=qy;zb size_t y=qy._Find_first zq y<N;y=qy._Find_next(y))v z1 y);}}F z;}qg bq(Yp fq,zV bW>&out,ZG){zc zS++fH zJ fq zo==1){zr fq Zl;out z1{XM,XL,{x}});zC}
Zu qy zM x:fq)qy zD x)ZN z=cj(qy,ql)YD ct=z zo>1;zL ct){z=cj(qy,Z z2 z zo==1 zi sort(z zt z zz,[](Yp a,Yp b){F aK[a.front()][b.front()];})zh jJ;}qw++jC;X8 v:z){zV bW>p Yj bq(v,p,qo)zi zb ZJ j:p){out z1 qU(j))Z5(!ct&&out zo>=2&&qA(Yq back(),out[out zo-2])){bW b=qU(Yq back());Yq pop_back zq ZJ a=Yq back zq a.O+=b.O;a.P+=b.P;a.v.insert(a.v zz,b.v zt b.v zz);}}}zc ct)stable_sort(out zt out zz,qA);zC}qg jA(ac&q,ZG){zO)zc Xn>1+(J)XB.qh()||Xi<n-(J)XC.qh()zi z4 z(n);iota(z zt z zz,1);zV bW>e7;zL bq(z,e7,qo)YA p zB at XE X8 b:e7)za x:b.v){at XF++p;Y7[p]=x;}zc p!=n zi zO zN at Zc<Xn||at Zc>Xi zi ZK:X0)zc at Zc>=at Zf zi}q.qK zq zC}qs dW(zN n<20)F;ac z zJ jA(z,zk+.014)&&z.c<=B){qq=z;qV(zn}}

qc ap{qP Bits=Z0 Zu YJ dE{Bits set;J qp,i7,u,v;}YJ g8{J fv zB dj zB a4=-1,fw zB iJ zB fT zB dy zB bad zB cO zB gW zB eJ zB jD ze Yr iS ze Bits fJ{};};qD Bits pa Xd pb Xz qD g8 aQ;qD qg cJ(ac&z){Bits aU zM k zs k<=n;k zW{zr z.a Zg X4 aU Zc||Xn>k||Xi<k zi ZK Xu)XA Zy}z.qK zq F z.c<=B;}qD Z0 zV dE>fw(zE qa ac&b){Z0 zV dE>out;pa Zl.Yb pb Zl.Yb za zj n Zt{pa Xr pa Xp;pb Xr pb Xp;pa Za zD ZL Za);pb Za zD b.Xk zn J hs[]={5,3,7,1,9,4,6,2,8}zM eE:hs zx t=Z0 qN(n*eE/10,1,n-1)zM h:{0,Z0 zl 1,n/32),Z0 zl 1,n/14)})za s:{1,-1}){zL h&&s<0 zU J u=Z0 qN(t+s*h,1,n-1),v=Z0 qN(t-s*h,1,n-1)zM w ze w<2;w zW{Bits q=w?(pa Zk|pb[v]):(pa Zk&pb[v]);YW=(J)q.qh Zn k<2||k>n-2||q==pa Zg||q==pb Zg zU qg dup=Z;X8 m:out)zc m.set==q){dup Zy qk;}zL dup)out z1{q,k,w,u,v}zn}}F out;}qD qg cO(ac&out,qa ac&fm,qa ac&hq,ZG,qg cg=ql,qg jK=Z,qg iK=Z){aQ={}zJ n<5||zk+.0003 Yv zi ac a=fm,b=hq,q=fm Yj cJ(a)||!cJ(b)||Z0 equal(ZL Zr ZL Wa b.a zX zi qd ms=fw(a,b);aQ.fw=(J)ms zo;X ck=cg?-1e88:a zw+1e-14 YD ok=Z;J seq ze X8 m:ms zN zk+.00025 Yv zA YW=m.qp;qa Bits&set=jK?((seq++&1)?pb Zg:pa Zg):m.set;J fe=(J)Z0 zf(set^pa Zg).qh(),(set^pb Zg).qh())/2;aQ.fv=Z0 zl aQ.fv,fe)zM l ze l<2;l zW za r ze r<2;r++zx i zB j=k;qa ac&a2=l?b:a,&gu=r?b:a zM YL n;t zW{zr a2.a Zh,y=gu.a Zh zJ set Zc)Y7[++i]=x Yj set Zf)Y7[++j]=y;}++aQ.iJ;aQ.iS+=2*n zJ i!=k||j!=n){++aQ.bad;Y;}
qg j6 Zy J aG Zs YL n;t zW{zr Y7 Zh;j6&=Xn<=t&&t<=Xi;aG+=x!=ZL Zh;}zL j6)Y zh aQ.fT;q.qK Zn q.c>B)Y zh aQ.dy Zj aG<2 zU aQ.dj=Z0 zl aQ.dj,fe);X qe=q Z6 zL cg&&qe<=a zw+2e-14)Y zJ iK zN fe<aQ.a4||(fe==aQ.a4&&qe<=ck+1e-14)zU}Z9 qe<=ck+1e-14 zU ac v=q Yj cJ(v)||v.g!=q.g||v.e!=q.e||v.c!=q.c){++aQ.bad;Y;}ck=q Z6 out=q;ok=ql zh aQ.cO;aQ.gW=k;aQ.eJ=m.i7;aQ.a4=fe;aQ.jD=l*2+r;aQ.fJ=set zv F ok;}}

qc aF{qj fY{J t,eg,g,e ZB c;}YJ dE{fY a Xz J gL,x,at;}YJ h6{J qH zB qO zB j2 zB gU zB bad zB iA zB over zB ja zB seam zB li zB ri ze};qD dE menu Yl[3];qs i6(dE&m,qa ac&p,J at,J gE,qg qH){J lo=qH?1:gE Zr hi=qH?gE:n,x=p.a[at],qQ=qH?gE:gE ZY m.gL zs m.at=at;m.x=x;m.a Zl={at,p.a[qQ],0,0,0}Zz ij:{-1,1}zx a Xz copy_n(p.a,n+2,a)ZB c ze aO d{}Z7 at,j;(j=i+ij)>=lo&&j<=hi;i=j){J u zQ i,j),y=XD,a0=a Zk,b=a[u+1]zJ j<Xn||j>Xi||i<Xc l||i>Xc r||b9 Zm[a0]zA c+=ll(V Zm.o)*V[a0].p-ll(V[a0].o)*V Zm.p;d=d+E[a[u-1]]Zm+E Zm[a0]+E[a0][a[u+2]]-E[a[u-1]][a0]-E[a0]Zm-E Zm[a[u+2]];swap(a Zk,a[u+1]);m.a[m.gL++]={j,a[qQ],d.g,d.e,c};}}}qs bL(ac&z,J p,J t zN p<t)rotate(z.a+p,z.a+p Zr z.a+t zX zJ p>t)rotate(z.a+t,z.a+p,z.a+p+1 zn}qc cR{qP I=__int128_t YJ dB{aF::fY x;J at;I wt;X aM;}YJ eT{J j4 Yl{},fs Yl{},qX zB gO zB iR zB hf zB jv ze};qs front(zV dB>&v){sort(v zt v ZE{ZJ p=a.x,&q=b.x zJ p.eg!=q.eg)F p.eg<q.eg zJ p.c!=q.c)F p.c<q.c zJ p.g!=q.g)F p.g>q.g zJ a.wt!=b.wt)F a.wt<b.wt;F a.at!=b.at?a.at<b.at:p.t<q.t;});zV dB>out;Yq reserve(v zo);z4 a6;zV I>ft;ZO J(v zo);zx j=i ZY qn(j<J(v zo)&&v Zd.x.eg==v Za.x.eg)++j;a6 Zv za k YH k<j;k zW a6 z1 v Zg.x.g)Xb(a6 zt a6 zz Z2);a6.erase(unique(a6 zt a6 zz),a6 zz);ft.assign(a6 zo Zr I Wb 120);
za k YH k<j;k zW{qa dB&p=v Zg;J a=J(lower_bound(a6 zt a6 zz,p.x.g Z2)-a6 YS)ZY I db=I Wb 120 Y5 a;t;t-=t&-t)db zQ db,ft Zh z2 db<=p.wt zU out z1 p)Y5 a;t<J(ft zo);t+=t&-t)ft Zh zQ ft Zh,p.wt zn i=j;}v.swap(out);}qg cU(ac&r,zE YW,J az,qg hF,X aP,eT&v){YK YA b2 Xd ix Yl Xd Xf ZC[nn ZC++]YH}zL nn Zl||!nn Y1 zi Xl<2;s zW{sort(X3{zr abs(b2[r.Xk]-i)Xx});J dC zQ nn ZC,az)ZM dC;j zW{aF::dE XU Xj=dm ZC zo zJ hF)front(dm ZC);v.Xv}ll C=r.c,bC=C;J G=r.g,R=r.e,bG=G,bR=R;X ae=r Z6 qa dB*wl=nullptr,*wr=nullptr;Y4 l:dm Zl zN zk+.00006 ZU Y4 d:dm Y1){zc(++v.gO&255)==0 YF+.00005 ZU ZJ p=l.x,&q=d.x ZB c=C+p.c+q.c zJ c>B){++v.iR;Y;}aO ad=E[p.eg][q.eg]+E[aV Zl][aV Y1]-E[p.eg][aV Y1]-E[aV Zl][q.eg];J g=G+p.g+q.g+ad.g,e=R+p.e+q.e+ad.e Yj g zU X nv=log(X(g))-c*bf-zy e zJ nv<=ae+1e-13 zU ae=nv;wl=&l;wr=&d;bC=c;bG=g;bR=e zv
zL wl zi ac p=r;aF::bL(p,wl->at,wl->x.t);aF::bL(p,wr->at,wr->x.t)zh v.hf Yj ap::cJ(p)||p.c!=bC||p.g!=bG||p.e!=bR||p zw<=r zw+1e-13){++v.jv;F Z;}r=p;zC}J fL(ac&o1,ac&o2,ac&o3,qa ac&r,zE YW,X aP,eT&v){YK)F 0;J b2 Xd ix Yl Xd Xf ZC[nn ZC++]YH}zL nn Zl||!nn Y1)F 0;Xl<2;s zW{sort(X3{zr abs(b2[r.Xk]-i)Xx});J dC zQ nn ZC,12)ZM dC;j zW{aF::dE XU Xj=dm ZC zo;front(dm ZC);v.Xv}

qj bP{J ls,ld,rs,rd,gP,gQ;X sc ZB c;J g,e;};zV bP>e4;J ar=1024;Ya l0=aV Zl,r0=aV Y1 ZN ng=[](X a,X b){F a>b+1e-13;};Y4 l:dm Zl zN zk+.00009 ZU Y4 d:dm Y1 zN(++v.gO&255)==0 YF+.00006 ZU ZJ p=l.x,&q=d.x zJ p.t==l.at&&q.t==d.at zU ll c=r.c+p.c+q.c zJ c>B zU aO ad=E[p.eg][q.eg]+E[l0][r0]-E[p.eg][r0]-E[l0][q.eg];J g=r.g+p.g+q.g+ad.g,e=r.e+p.e+q.e+ad.e zJ g<=0 zU X nv=log(X(g))-c*bf-zy e ZN as ZA(YR t){F x==t?0:r.a Zc;};bP z={l.at,p.t,d.at,q.t,as(l.at,p.t),as(d.at,q.t),nv,c,g,e};e4 z1 z z2(J)e4 zo>=2*ar){qC(e4 zt e4 YS+ar,e4 zz,[](Z3 x,Z3 y){F x.sc>y.sc;});e4.resize(ar zn}}zc e4 zR)F 0 ZN jj=[](Z3 x,Z3 y zN x.sc!=y.sc)F x.sc>y.sc zJ x.c!=y.c)F x.c<y.c zJ x.ls!=y.ls)F x.ls<y.ls zJ x.ld!=y.ld)F x.ld<y.ld zJ x.rs!=y.rs)F x.rs<y.rs;F x.rd<y.rd;}Xb(e4 zt e4 zz,jj);J cnt ze ac*hx[]={&o1,&o2,&o3};bP io[3]ZN fP ZA(Z3 t){ac w=r;aF::bL(w,t.ls,t.ld);aF::bL(w,t.rs,t.rd z2!ap::cJ(w)||w.c!=t.c||w.g!=t.g||w.e!=t.e zi zI<cnt;j ZI equal(hx Zd->a Zr hx Zd->a Wa w.a zX zi io[cnt]=t;*hx[cnt++]=w;zC};zb Z3 t:e4)zc fP(t)zA zL cnt)F 0 Zz gj ze gj<3&&cnt<3;gj zW zb Z3 t:e4 zN zk+.00005 ZU qg gJ Zy zI<cnt;j++zx a7=J(t.gP==io Zd.gP)+J(t.gQ==io Zd.gQ z2(gj==0&&a7>0)||(gj==1&&a7==2))gJ=Z;}zL gJ)Y zJ fP(t)&&cnt==3 zA}F cnt;}qs fx(ac&r,zE YW,ZG,J cs,J&cnt,J&eD,J&eN){ac p[3];eT v{};cnt=fL(p Zl,p Y1,p Yl,r,a,k,qo,v);X qu=r Z6 J b3 ze qa ac aS=r Zj cs==0){za m ze m<4;m zW{eT w{}Yj cU(r,a,k,12,ql,qo,w)zA}F;}
zc cs==1 zN cnt&&p Zl zw>r zw)r=p Zl;F;}zI<cnt;j zW{qg hl=XV zw<qu-1e-13;eD+=hl zJ cs==3&&hl)Y zJ XV zw>r zw+1e-13){r=XV;b3 ze}zc zk+.00014 Yv zU eT w{}ZN q=XV YD buy=cU(q,a,k,12,ql,qo,w z2 buy&&q zw>r zw+1e-13){r=q;b3=1+8*hl+j zv eN=b3;}}

qc dd{qs iZ(X st,X en){X p=en-st zJ p<.04){dH(st,en,Z);d9(bA);F;}dH(st,st+.96*p,Z);ac be=ae,a3=ae zJ bT&&ap::cO(a3,be,bZ,en,ql,Z,ql)zx a zB b zB c ze cR::fx(a3,be,ap::aQ.gW,zk+.0062,2,a,b,c zn qq=ae=a3;ag=a3 Z6 ai Zy d9(bA);ac z=ae Yj ap::cJ(z)||z.c!=ae.c||z.e!=ae.e||z.g!=ae.g||ae zw<be zw){ae=be;ag=be.qe(zn}}J main(){read zq an.c=Yh 62;construct(0. z2 n>1){ZO 65536 zg hu Xr log((i+.5)/65536.);ZO 8&&(!ai||i<2)zg construct(fS()*.25 z2!ai)SP::dW zq zL ai){dY::f7 zq construct(0.,ql);zL ai){qq=an;gX(bA*.8 zn zL ai)hZ::aE(bA*.81 z2!ai)jf::fI(bA*.26);zL ai)je::find(bA*.68 zn qq=an;Yb zL ai)dH(zk,bA,ql)Zj ai YF+.002<bA){jg::fI zq qq=ae;Yb iy(Q+n*85000.);X fr=.09;fp zq X bm=zk;dd::iZ(bm,bm+(bA-bm)*fr zn}ZJ res=ai?ae:an;

zH printf("%d%c",res.Xk," \n"[i==n]zn
