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
#define Zd [j]
#define Ze [N]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi ;ze
#define Zj [u]
#define Zk [0]
#define Zl zr ze
#define Zm [b]
#define Zn zg zd
#define Zo ;zd
#define Zp qa qd&
#define Zq =read zr
#define Zr ;j z1 ze
#define Zs ;j z1
#define Zt qd&
#define Zu =qq;
#define Zv +1.e-13
#define Zw qb<
#define Zx =[&]
#define Zy ;ll
#define Zz cnt.
#define ZA ;qd
#define ZB (I x,I y)
#define ZC zJ<=n/8 zQ zd k zt k<256 zh k zw i=j*8+zm k
#define ZD zh k
#define ZE qj char
#define ZF qa zB&
#define ZG .qh zr
#define ZH aX=zl zK aX>=qn
#define ZI [h]
#define ZJ -1;
#define ZK a.a
#define ZL ;qi
#define ZM |((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
#define ZN zq qA
#define ZO zd y
#define ZP zN i=
#define ZQ <-z8 S/2
#define ZR zd s zg s
#define ZS zI<
#define ZT xb zf j
#define ZU bitset<N>
#define ZV 1<<
#define ZW zh i
#define ZX i-1
#define ZY [a]
#define ZZ =i;
#define Z0 zK x<1||x>n||
#define Z1 xa po
#define Z2 I i,I
#define Z3 1LL<<
#define Z4 +1;
#define Z5 j-1
#define Z6 g==0&&n>1?-60.:log
#define Z7 ae=(aX-qx)
#define Z8 >=0;
#define Z9 ;zJ<
#define Ya [v]
#define Yb zx a,
#define Yc zq ze
#define Yd zV xe zu q.a
#define Ye qA ze
#define Yf ex()&
#define Yg beta*zn-250000,zj
#define Yh D>0?
#define Yi >=qn
#define Yj ={},
#define Yk ;qs
#define Yl i+1
#define Ym ;--
#define Yn zi I
#define Yo u.b=u.
#define Yp qa I
#define Yq long long
#define Yr ap zW ap,
#define Ys am.a
#define Yt [2]
#define Yu ;for
#define Yv ,i,s,j
#define Yw qt=ac;qG zr
#define Yx qt.
#define Yy k zt k zf k
#define Yz [z]
#define YA [d]
#define YB .back
#define YC zK!
#define YD n+1-
#define YE cb+l,cb+p z9 fH
#define YF ;random^=random
#define YG *aa
#define YH &&zl
#define YI zI zf i
#define YJ bk<Y>(ag,ag+t,ag+u);qA zd u
#define YK ab&out,
#define YL [1]
#define YM <=qn zh
#define YN .insert
#define YO zw y=
#define YP zw j=
#define YQ zL i
#define YR qK(a,a+h,a+t,greater<I>())
#define YS p[a+1]
#define YT bX>0?
#define YU all.cu
#define YV a z9
#define YW =-1e100;
#define YX +n z9
#define YY *p=zv
#define YZ *64+qw
#define Y0 template<qi reverse>qk qy
#define Y1 +=100.*(exp(af)-exp(bb))/
#define Y2 {++gc.bad;Z;}
#define Y3 zD,
#define Y4 qk I
#define Y5 cc(k,j,t,i,s)
#define Y6 b7::
#define Y7 a,b,
#define Y8 ;qu
#define Y9 .ao
#define Xa zw u=
#define Xb zg ll
#define Xc zN y:
#define Xd zN k zg k
#define Xe zC ze
#define Xf qn-qx
#define Xg q.a+q.d-q
#define Xh f.qO.
#define Xi eX*jitter
#define Xj [3]
#define Xk I a,I
#define Xl V Zf.
#define Xm Ze,
#define Xn Za Zd
#define Xo V Za.
#define Xp a Za
#define Xq [zv Za]
#define Xr Zb r
#define Xs Zc Zf
#define Xt Zb aO
#define Xu aN[zv Zd]=W[zv Zd][zv[j+1]]
#define Xv [ZX]
#define Xw Zb l
#define Xx Za=
#define Xy [Z5]
#define Xz ZK Zg
#define XA l Za
#define XB d.b9 Zg Zc
#define XC (pp Zm-pp ZY)-Z1 Zm-po
#define XD Ze zV
#define XE Za;
#define XF V Zd.
#define XG bT Za ZD YP target Za Zg zK aP Zd==aK
#define XH Zb o
#define XI Zc=
#define XJ [Yl]
#define XK Zw ll>
#define XL Zb suc
#define XM Zb p
#define XN zO aP Zf zi aP Zc
#define XO Ze Yj
#define XP Ze;
#define XQ ZS q xd
#define XR ze ix Zd>
#define XS a Zd
#define XT [p ZY]
#define XU table Zd Zg=table Zd[k&(k-1)]
#define XV pp YA-pp Zm
#define XW ZJ i Z8--zF
#define XX l Zd
#define XY -=z8 ii[aJ]YG zK ai&&h>qI-aH
#define XZ index ZI
#define X0 delta Zc
#define X1 dc=Z1 YA-po Zm
#define X2 c9(b Yv)
#define X3 [p Zd]
#define X4 [p Za]
#define X5 Zw pair<
#define X6 Za Zj
#define X7 .qo()+
#define X8 p xd zJ<=r Zr ok[ix(i,j)]
#define X9 zd x zt x<=n;
#define Wa ap z4 I qn zW
#define Wb k ZZ k<i+
#define Wc ht Zj
#define Wd V Zj.
#define We ;sort
#define Wf .pop_back
#define Wg &&ix Zd<=
#define Wh Zc||Xw>i||Xr<i
#define Wi aN Xq=W Xq[zv XJ]
#define Wj Ze Xm
#define Wk [b+1]
#define Wl zd t=XX;t Z8 t--zw r=h+D
#define Wm [4]Xm
#define Wn [k-1]
#define Wo [p Zm][p[d+1]]
#define Wp [j+1]
#define Wq [k+1]
#line 16 "TwinQuay-pass1.cpp"
#define I int
#define J return
#define X double
#define Y false
#define Z continue
#define qa const
#define qb vector
#define qc push_back
#define qd auto
#define qf namespace
#define qh value
#define qi bool
#define qj unsigned
#define qk inline
#define ql struct
#define qm count
#define qn end
#define qo begin
#define qp size
#define qq true
#define qr break
#define qs while
#define qt cur
#define qu static
#define qv next
#define qw __builtin_ctzll
#define qx start
#define qy void
#define qz mask
#define qA else
#define qB constexpr
#define qC rank
#define qD release
#define qE before
#define qF emplace_back
#define qG reset
#define qH include
#define qI second
#define qJ sizeof
#define qK nth_element
#define qL assess
#define qM span
#define qN using
#define qO move
#define qP high
#define qQ left
#define qR prev
#define qS weak
#define qT hash
#define qU right
#define qV clamp
#define qW last
#define qX memcpy
#define qY base
#define qZ retain
#define za used
#define zb memset
#define zc native
#define zd for(I
#define ze if(
#define zf <=n;++
#define zg =0;
#define zh ;++
#define zi )J Y;
#define zj min(
#define zk i=1;i<=
#define zl cpu()
#define zm __builtin_ctz(
#define zn max(
#define zo .qp()
#define zp i=1;i
#define zq );}
#define zr ();
#define zs .qo(),
#define zt =1;
#define zu I x=
#define zv qt.a
#define zw ){I
#define zx qa ab&
#define zy =0,
#define zA .qh()
#define zB qb<I>
#define zC ;}}
#define zD .qn()
#define zE __builtin_popcount(
#define zF i){
#define zG J qq;
#define zH .000002*
#define zI zd i zg i
#define zJ zd j zg j
#define zK ;ze
#define zL zd zp zf
#define zM zd j
#define zN ;zd
#define zO ze!
#define zP ){ze
#define zQ zh j)
#define zR zd k zg k
#define zS zh zF
#define zT zl>=qn zi
#define zU zd x zt x zf x
#define zV ={};
#define zW =zj
#define zX .qc(
#define zY .set(
#define zZ +1)
#define z1 ++)
#define z2 .empty()
#define z3 X qn){
#define z4 )qr;
#define z5 t zt t zf t
#define z6 .clear zr
#define z7 =zn
#define z8 ad::
#define z9 +1,
#define xa ll(
#define xb zM zt j
#define xc )zK
#define xd ;i z1
#define xe zL zF
#line 16 "TwinQuay-short.cpp"
qN qf std;qN ll=Yq;qB I N=508;X b1=4.52;qk X zl{J clock()*(1./CLOCKS_PER_SEC zq qf iK{char fl[ZV 16];zu 0,y zg Y4 qv(zP x>=y){x zg y=(I)fread(fl,1,qJ fl,stdin xc!y)J 0;}J fl[x++];}ll read(qi f=Y zw c=qv zr qs(c<=32&&c)c=qv zr ll a zg qs(c>='0'&&c<='9'){a=a*10+c-'0';c=qv(Yc f zw k=1000;a*=k zK c=='.'){c=qv zr qs(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qv(zq}}J a zC uint64_t d9=14536031621304249141ULL;qk uint32_t ex(){d9^=d9<<7;d9^=d9>>9;J(uint32_t)d9;}Y4 aZ(I n){J I((uint64_t(ex())*n)>>32 zq qk X f5(){J(ex()+.5)*0x1p-32;}ql b5{I g,e;};qk b5 operator+(b5 a,b5 b){J{a.g+b.g,a.e+b.e};}qk b5 operator-(b5 a,b5 b){J{a.g-b.g,a.e-b.e};}ql e6{I l,r,o,p;zB aO,suc;};I n,m Zy B,dh;X bx;e6 V XP I Q;b5 E Ze XP I cf Xm nt;ZU ck Xm aG XP I dl XP ql ab{I a XD ll c zg I g zy e zg qy qL(){c=dh;g=Q;e Xb o zg xe zu Xp;c+=o*XM;o+=XH;b5 s=E[a Xv]Zc;g+=s.g;e+=s.e zC X qh()qa{J(Z6((X)zn g,1)))-c*bx-zH e zC qt,ac,am;X af=-1e60 ZL aj=Y;qy read(){qN iK::read;n Zq ll L Zq B Zq bx=1./B;xe Q+=read(1);e6&h=V XE h.o Zq h.p Zq dh+=L*h.p+read()*h.o;}YQ)ZT)E Xn.g=read(1);YQ)ZT)E Xn.e=read(1);m Zq zd zk m ZW Xa read(),v Zq Wd suc zX v);V Ya.aO zX u zq I cnt XP xe Xo l Zq Xo r Zq zO(cnt Xx(I)Xo aO zo))cf[nt++]ZZ}ZS n zS zu cf XE Xw z7 Xw,1+(I)ck Zc.qm())Zo y:XL){Xl l z7 Xl l,Xw zZ;ck Zf|=ck Zc;ck Zf XI qq YC--cnt Zf)cf[nt++]=y zC
zd i=n XW zu cf XE Xr zW Xr,n-(I)aG Zc.qm())Zo y:Xt){Xl r zW Xl r,Xr-1);aG Zf|=aG Zc;aG Zf Zc Zu}++dl[Xr]zC qy qZ(){ze Yx c<am.c)am=qt zK Yx c<=B){X v=Yx qh Zl v>af){aj Zu ac=qt;af=v zC}qf ed{ql iB{I u,ew Zy fy;};ql Cut{Zw iB>ef[N+2];I fE[N+2],c9[N+2],q[N+2]Y8 qB I S zy T=N;qy dJ(I x,I y,ll ap){ef Zc zX{y,I(ef Zf zo),ap});ef Zf zX{x,I(ef Zc zo)-1,0}zq qi bfs(){zb(fE,0,qJ fE);fE Zk zt q Zk zg I h zy t zt qs(h<t){zu q[h++]Yu(Zt a:ef Zc)ze a.fy>0&&!fE[a.u])fE[a.u]=fE Zc z9 q[t++]=a.u;}J fE[T];}ll push(I x,ll ap){ze x==T)J ap zN&k=c9 Zc;k<(I)ef Zc zo ZD){iB&a=ef Zc Zg zK a.fy>0&&fE[a.u]==fE Zc zZ{ll z=push(a.u,zj ap,a.fy)xc z>0){a.fy-=z;ef[a.u][a.ew].fy+=z;J z zC}fE Zc zg J 0;}qy gN(){qs(bfs()){zb(c9,0,qJ c9)Yk(push(S,Z3 60)>0){}}}};Cut ha;I dr Xm df;X pr XP qy fZ(ZF s){ll O zy P zg++df Zo x:s)O+=XH,P+=XM,dr XI df,ha.ef Zc z6 ze s zo>1){ha.ef Zk z6 ha.ef Ze z6 zd x:s){ll z=XM*O-XH*P Zi z>0)ha.dJ(0,x,z);Ye z<0)ha.dJ(x,N,-z)Xc Xt)ze dr Zf==df)ha.dJ(x,y,Z3 58 zq ha.gN zr zB a,b zN x:s)(ha.fE Zc?a:b)zX x);zO a z2&&!b z2){fZ(a);fZ(b);J zC X f=5.*P/(O+5.*P)zN x:s)pr XI f;}qy gn(){zB all(n);iota(all zs all Y3 1);fZ(all zq}qi kl(I l,I r,z3 I k=r-l+1 zK k<2||k>20 Yn id XO pr[21]Yj ok[21]zV I a[21];ZS k zS zu zv[l+i];Xp=x;id XI ZV i;}ZS k zS zu Xp Xc Xt)pr Za|=id Zf Z9 k zQ ze l+j>=Xw&&l+j<=Xr)ok Zd|=ZV i;}
Yp L=ZV k;qB ll g9=Z3 61 Y8 ll f[ZV 20]Y8 I gF[ZV 20]Y8 ZE cK[ZV 20];fill(f z9 f+L,g9);f Zk zg gF Zk Zn s zg s<L-1 zh s)ze f[s]!=g9 zP(s&8191)==0 YH>qn Yn v=ok[zE s)]&~s Yk(v YP zm v);v&=v-1 zK pr Zd&~s)Z;I t=s|(ZV j);e6&h=V[XS]Zy g=f[s]+xa gF[s])*h.p zK g<f Zh){f Zh=g;gF Zh=gF[s]+h.o;cK Zh=j zC}ze f[L-1]==g9 Yn z=L-1 ZP r;i>=l Ym i YP cK Yz;z^=ZV j;zv Xx XS;}zG}qy hj(X qn zw h8 zy l zt zd zk n YH<qn zS h8 z7 h8,V Xq.r)Zi h8==zF kl(l,i,qn);l=Yl zC Yx qL zr qZ(zq qf aQ{qN Bits=ZU;qN U=uint64_t;ql Lot{U free[8]{},aI zg I qv Xm qR Xm qP zy a7 zy qC zg qy open(){qv Zk zt zd z5){qv Zh=t Z4 qR Zh=t ZJ I q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qR[n+1]=n;}qy put(I x){I q=x>>6;U aA=free[q]&(~U(0)<<(x&63)xc!aA){U qz=aI&(~U(0)<<(q zZ xc!qz){qP=n Z4 J;}q=qw(qz);aA=free[q];}I j=q YZ(aA);free[q]^=aA&-aA YC free[q])aI^=U(1)<<q;qP z7 qP,j xc j<=a7){--qC zK j==a7)a7=qR Zd;}qv[qR Zd]=qv Zd;qR[qv Zd]=qR Zd;}I qx(I d zP d<=0)J 1 Yk(qC<d)++qC,a7=qv[a7]Yk(qC>d)--qC,a7=qR[a7];J a7+1 zC;Bits bK(Yp*eN,I k zP k<1||k>n)J{};I l=1,r=YD k;Bits jg,aO,d4;ZS k zS zu eN Za zK jg Zc||aO Zc)J{};l z7 l,Xw-i);r zW r,Xr-i xc l>r)J{};jg zY x);aO|=ck Zc;d4|=aG Zc;}aO&=~jg;d4&=~jg zK(aO&d4).any())J{};I bw Ze{},link Ze{};YQ)zO jg Za zP aO Za)l z7 l,Xo l zZ zK d4 Za)r zW r,Xo r-k);I d=aO Za?1:Xo r;link Xx bw YA;bw YA ZZ}ze l>r)J{};Lot p;p.open zr I m zy delta Ze{}zN b zt b zf b){
zM=bw Zm;j;j=link Zd){p.put(d4 Zd?n+1:XF l)zh m;}I h=b-k+1 YC m||p.qP<h)Z;
#line 77 "TwinQuay-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
zd t=1,v zg t<=r zh t){v+=delta Zh YC v&&t>=l)ans zY t zq J ans zC qf iH{qB I K=20;qN U=qj;I qQ Xm qU Xm db Wj du Ze[K],fK Ze[K],aB Xm dm Ze Zy aw,fg,jW;I width ZL gU(z3 xe zO(i&31)YH>qn zi qd bK=aQ::bK(&i,1 xc bK.none()Yn a=1,b=n Yk(!bK ZY)++a Yk(!bK Zm)--b;qQ Xx a;qU Xx b;}fill(dl,dl YX 0);xe Xo l=qQ XE Xo r=qU Za zh dl[qU Za];}zG}ll eD[K]Yt[1024];qk ll at(I s,I c,I j){J db[du[s][c]][du[s]Zd];}qi bp(z3 width zg I id XO qY XO za zg fill(aB,aB YX 0);fill(dm,dm YX 0)zN z5){zU)ze Xw==t zw h=zm~U(za)xc h==K){width=K Z4 J Y;}width z7 width,h zZ;id XI h;za|=ZV h;zM=t;j<=Xr zQ du Zd ZI=x;dm[Xr]|=ZV h;}aB Zh=za;za^=dm Zh;}ze zl>qn||!width zi ll lower=dh;YQ)xb<i zQ{I u=Xo o*XF p,v=XF o*Xo p;I ac=(aG Xn||Xo r<=XF l)?u:(aG Zd Za||XF r<=Xo l)?v:zj u,v);lower+=ac;db Xn z7 0,u-ac);db Zd Za z7 0,v-ac Yc lower>B zi Yp qp=ZV width,aA=width/2,lo=ZV aA,hi=qp>>aA;I cO[K+1]Yj bq zy fq zg zB key(qp)Z9 qp zQ key Zd=cO[zE j)]++zN z5){fq+=zE dm Zh);qY Zh=bq;bq+=cO[t-fq];}ze zl>qn zi qB ll g9=Z3 61;Zw ZE>en(bq);XK as[]={XK(qp,g9),XK(qp,g9)};zB aI Yt;as Zk Zk=lower;aI Zk zX 0)zN z5 zP zl>qn Yn a=(t-1)&1,b=1-a;aI Zm z6 ll constant[K]zN h zg h<width zh h)ze aB Zh>>h&1){zu du Zh ZI,q Zn y:Xt)ze Xl r>=t)q|=ZV id Zf;fK Zh ZI=q Zy z zg ZT)ze XF r>=t)z+=db Zc Zd;constant ZI=z;xb<lo zQ eD ZI Zk Zd=eD ZI Zk[j&(Z5)]+at(t,h,zm j));
xb<hi zQ eD ZI YL Zd=eD ZI YL[j&(Z5)]+at(t,h,aA+zm j)zq zd s:aI ZY){zO(++aw&8191)YH>qn zi ll qh=as ZY[s];as ZY[s]=g9;I al=aB Zh&~s,c8=al&dm Zh zK c8 zP c8&(c8-1))Z;al=c8;}qs(al){I h=zm al);al&=al-1 zK fK Zh ZI&~s)Z;I qv=(s|(ZV h))&~dm Zh zh fg Zy v=qh+constant ZI-eD ZI Zk[s&(lo-1)]-eD ZI YL[s>>aA]zK v>B){++jW;Z;}ze v>=as Zm[qv])Z Zi as Zm[qv]==g9)aI Zm zX qv);as Zm[qv]=v;en[qY Zh+key[qv]]=h Xe aI Zm z2 zi}ab q=qt;I s Zn i=n;i Ym i zw h=en[qY Za+key[s]];q.Xp=du Za ZI;s=(s|dm Za)^(ZV h zq q.qL Zl s||q.c!=as[n&1]Zk||q.c>B Yn qC Ze Yd Za YC x||x>n||qC Wh zi ZO:Xt)zO qC Zf zi qC Zc ZZ}qt=q;qZ zr zG}qy aC(z3 zO gU(qn))J;qt=am;hj(qn xc!aj)bp(qn zq}X bf XP qy construct(X cP,qi iso=Y zw cnt Xm rem XD X jI Ze Zy O Xm P Ze ZP n XW zu cf XE O XI XH;P XI XM;cnt XI Xt zo;Zt s=XL Zi s zo>1)sort(s zs s Y3[&](Z2 j){J O Za*P Zd<O Zd*P XE})Zo y:s)ze Xl aO zo==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}bf XI jI XI 5.*P Zc/(O Zc+5.*P Zc)+cP*(f5()-.5 xc iso)jI XI ed::pr Zc+cP*(f5()-.5);rem XI dl Zc;}zd z5 zw ax=t,q zg qs(ax<n&&(q+=rem[ax])<ax-t zZ++ax;X key=-1.e80;I x zg ZT)zO cnt Zd&&XF l<=t&&XF r<=ax&&jI Zd>key){x=j;key=jI Zd;}
#line 118 "TwinQuay-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix Xm po Xm pp Xm bG Xm bg XP I sl Xm sr XP b5 c5 XP I hl XP Y4 le(I x){I v=bG Zc zK v)J v;v=Xw Xc Xt)v z7 v,ix Zf zZ;J bG XI v;}Y4 ri(I x){I v=bg Zc zK v)J v;v=Xr Xc XL)v zW v,ix Zf-1);J bg XI v;}qk qy bJ(I l,I r,qi qG=Y zw*a=zv ZP l;i<=r zS zu Xp;e6&h=V Zc;ix Zc ZZ po Xx po Xv+h.o;pp Xx pp Xv+h.p;sl Xx i-h.l;sr Xx h.r-i;c5 Xv=E[a Xv]Zc;zO qG){zd u:h.aO)bg Zj Zn u:h.suc)bG Zj zg}}c5[r]=E[a[r]][a[r+1]];}qy qG(){zb(bG,0,qJ bG);zb(bg,0,qJ bg);bJ(1,n,qq zq qk qi shift(I b,I c,I d){zO d)zG I*z=d>0?sr:sl;I h=abs(d);zM=b Z4 j<=c zQ ze z Zd<h zi zG}qk qi kD(Xk b,I d){ze b==a zZ J ri(zv Zm)>=d ZP b;i>a Ym zF ze sr Za<d-b zi zM:V Xq.suc)XR b Wg d zi}zG}qk qi ew(Xk c,I d){ze c+1==d)J le(zv YA)<=a+1 ZP c Z4 i<=d zS ze sl Za<c-a zi zM:V Xq.aO)XR a Wg c zi}zG}ql cV{I Y7 c,d Zy dc;b5 dx;qk qi ok()qa{ze b==c zP b-a<=d-c)J kD(Y7 d)&&shift(c,d,a-b);J ew(a,c,d)&&shift(Y7 d-c zq J kD(Y7 d)&&ew(a,c,d)&&shift(b,c,d-c-(b-a)zq qk qy hM(zw YY zK b==c){dx=E XT[p Wk]+E Wo+E[p YA][YS]-c5 ZY-c5 Zm-c5 YA;X1)*XC ZY)*(XV ZN{dx=E XT[p[c+1]]+E[p YA][p Wk]+E[p[c]][YS]+E Wo-c5 ZY-c5 Zm-c5[c]-c5 YA;X1)*XC ZY)*(XV)+Z1 YA-po[c])*(pp[c]-pp Zm)-Z1[c]-po Zm)*(pp YA-pp[c]zq}qk qy apply(zw YY;zu b-a,y=c-b,z=d-c;
zO y zP x<=z){qX(hl,p+YV x*4);memmove(p+YV p+b z9 z*4);qX(p+a+z z9 hl,x*4 ZN{qX(hl,p+b z9 z*4);memmove(p+a+z z9 p+YV x*4);qX(p+YV hl,z*4 zq}Ye x==z){zd zk x ZW)swap(p[a+i],p[c+i]ZN{qX(hl,p+YV x*4);qX(hl+x,p+c z9 z*4);memmove(p+a+z z9 p+b z9 y*4);qX(p+YV hl+x,z*4);qX(p+c+z-x z9 hl,x*4 zq Yx g+=dx.g;Yx e+=dx.e;Yx c+=dc zK y&&x==z){I u=po Zm,v=pp Zm;bJ(YV b);u=po Zm-u;v=pp Zm-v zN k=b Z4 k<=c ZD){po Zg+=u;pp Zg+=v;}bJ(c z9 d);}qA bJ(YV d zq};X aa zt I gV Xm iu Ze XP qy jb(X ak){X s zy s2 zg I qm zg xe qd h Zx(I j){J E Xn.g-ak*zH E Xn.e;};I t zg ZT)ze i!=j&&!ck Xn&&Xo l+1<=XF r&&XF l<=Xo r zZ{ze aG Xn&&(aG Za&ck Zd).any())Z;iu Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zh qm;}sort(iu Za,iu Za+t,[&]ZB{J h(x)>h(y zq);gV Xx t;}ze qm)aa z7 50.,sqrt(zn 0.,s2/qm-(s/qm)*(s/qm)))zq Y4 dk(I h zw t=Yf 7 Zi t<2)J h zK t<5)J zj h,12 xc t==5)J zj h,4);J 1+aZ(h zq Y4 length(){J 1+zm(Yf 0x3fff)|0x4000 zq qk qi gS(cV&u,I gy){I i=1+aZ(n),x=zv Za zK gy<4){qi fn=Yf 1;I h=fn?ri(x)-i:i-le(x xc h<1 Yn j=1+aZ(dk(h)xc fn){u.a=i ZJ Yo c ZZ u.d=i+j;}qA{u.a=i-j ZJ Yo c=i ZJ u.d ZZ}ze gy>=2&&j>1){ze fn)u.c=u.d ZJ qA Yo a+1 zC Ye gy<8 zP i==n Yn j=Yl+aZ(dk(n-i));u.a=i ZJ u.d=j Zi gy<6 zP Yf 1)u.c=u.b zW i+length()-1,Z5);qA Yo c z7 i,j-length()ZN{I l=length(),r=(Yf 1)?l:length Zl l+r>j-Yl zi Yo a+l;u.c=u.d-r zC qA{I k=gV Zc YC k Yn v=iu Zc[aZ(zj k,8+aZ(48)))];I j=ix Ya zK Yl==j zi
I t=length Zl Yl<j zP Yf 1){u.a ZZ Yo c=j ZJ u.d zW n,j+t-1 ZN{u.a z7 0,i-t);Yo c ZZ u.d=Z5 zC qA{u.a=j ZJ u.d ZZ Yo c=(Yf 1)?zj ZX,j+t-1):zn j,i-t zq}zG}ll jA zy cw zy gh zg X hU[65536];qy e9(X qx,X aS,qi as){zO(aS>qx))J;X eo=as?2.5e8:aa*.65;X bM=as?4e4:aa*.038 zN iT zg zh iT){X f=(zl-qx)/(aS-qx xc!(f<1.)z4 X T=eo*pow(bM/eo,f)Xd<4096 ZD){cV v zh jA YC gS(v,aZ(as?8:12))||!v.ok())Z zh cw;v.hM zr zO as&&Yx c+v.dc>B)Z;X fm=as?-X(v.dc):v.dx.g-zn Yx g,1000)*(zH v.dx.e+v.dc*bx)Zi fm<0&&fm<T*hU[Yf 65535])Z;v.apply()zh gh;qZ Zl as&&aj)J zC}alignas(64)I W Wj aN XP X ak;qf iM{I lo Xm hi Xm k0 Xm delta Ze Ze Zy y0 Ze XP qy load(){X9 x++zw a zy b Xb z Zn zk n xd ze i!=x zw c=Xo o*XM,d=XH*Xo p Zi ck Zc Za||Xo r<=Xw){++a;}qA zO aG Zc Za&&Xr>Xo l){X0[b++]=c-d;z+=zn 0,d-c zq}k0 XI a;lo Zc z7 a,Xw-1);hi Zc zW a+b,Xr-1)We(X0,X0+b);y0 Zc ZY=z Zo t zg t<b;t z1 y0 Zc[a+t+1]=y0 Zc[a+t]+X0 Zh zC ll jU ZB{I a z7 lo Zc,lo Zf-1),b zW hi Zc,hi Zf-1 xc a>b)J Z3 55 Yk(a<b zw t=(a+b)/2 Zi X0[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z4 qA b=t;}I d=aG Xs||Xr<=Xl l?0:zn 0,XH*Xl p-Xl o*XM);J max<ll>(d,y0 Zc ZY+y0 Zf[a+1]-d zq}I wk Ze XP qy i8(){ak z7 Yx g,1);I u XO v XD qu qi good Ze XP zU)zd t zg t<gV Zc zh t)good Zc[iu Zc Zh]=qq Zo x zg x zf x)ZO zg y zf y)W Xs=E Xs.g-lround(zH ak*E Xs.e);iM::load zr
X9 x z1 zJ<gV Zc;j++YO iu Zc Zd;wk Xs=lround(zj aa*.47,iM::jU(x,y)*(ak*bx*.22)));W Xs-=wk Xs;}zd it zg it<3 zh it){zU zw a Xm t Zn y zt y zf y)ze good Xs)a[t++]=W Xs-v Zf Zi t zw h zW 3,(t-1)/5);YR;u XI a ZI zC ZO zt y zf y zw a Xm t zg zU)ze good Xs)a[t++]=W Xs-u Zc Zi t zw h zW 3,(t-1)/5);YR;v Zf=a ZI zC}u Zk=-accumulate(v z9 v YX 0)/n;v Zk=-accumulate(u z9 u YX 0)/n zN x zg x zf x)ZO zg y zf y)W Xs-=u Zc+v Zf-wk Xs;}alignas(64)float cP[8192];qk X jitter(){uint32_t u=ex(),j=u&4095 zK j==4095)j=4096+((u>>12)&4095);J cP Zd;}Yq dP,eC,imps,ar;I eA[11]Xm gA=760,f2=97,gw zt

qy fD(){zd h zg h<=10 zh h)zU)eA ZI XI h==10?n:zj n,2+I(gA*(.22+h*.17)/x)zq I eg=1,gi=645,aF zy fb=5;X fc=.16,hC=.395 Zy fa zy fe zy ff zg ql Arm{I floor Xm qv Xm ir Xm ok XP}gj,hD;qf b7{I bV=7,qM=99,capacity=3;X bY=.85,c7=.10,dX=0.,bl=.95 Zy ft,fO,j8,jV,gJ;ql iI{I qm zy x Xj,y Xj;I c9(I j=0)qa{J j>=qm?-1:ix[x Zd];}I dU(I j=0)qa{J j>=qm?0:zn 0,-W[x Zd][y Zd]zq X h5()qa{qd v Zx(I zF J qV(dU(i)-c7 YG,0.,bl YG zq;J bY*v(0 zq qi apply(qa cV&q,I&p zw*a=zv;I r[7],m zy qR=-1 ZA key Zx(I j){J aN[XS];};ZS qm ZW zw z=ix[x Za]zK a[z+1]==y Za){++j8;r[m++]=z zK qR<0)qR=z;}qA++jV;}qi aU=qR>=0&&key(qR)+dX YG<zj 0,key(p)xc aU){++fO;p=qR;}r[m++]=q.a;r[m++]=q.d;r[m++]=Xg.b zK q.b!=q.c)r[m++]=Xg.c;qm zg ZS m zS I z=r Za,v=key(z xc z==p||v>=-c7 YG)Z;I j=qm zK j==capacity&&aN[x Xy]<=v)Z Zi j==capacity)--j;qA++qm Yk(j&&aN[x Xy]>v){x Zd=x Xy;y Zd=y Xy Ym j;}x Zd=a Yz;y Zd=a[z+1]zh ft;}J aU zC;}qf ad{qB I S=ZV 23;I aX,jk Yt={51,51},bC Yt;X ii Yt={.30,.08};Y4 code(I x){J(S/2-x)>>23;}Y4 kx(I zF J i!=aX;}Y4 ja(I&a,I&b,I&c,I&d,I m zw r=code(m),aB=kx(r xc!bC[aB])J-1 Zi m==a)a+=r*S;Ye m==b)b+=r*S;Ye m==c)c+=r*S;qA d+=r*S;J aB;}ql iG{I*where,qE;};ql iD{iG a[512];I za zg qy dr(I&x,I d){a[za++]={&x,x};x+=d;}qy jD(I b=0){qs(za>b){qd[p,v]=a[--za];*p=v zC qy d4(I&x zP x<-S/2 zw r=code(x),k=kx(r);dr(x,r*S);dr(bC Zg,-1 zq}};}ql e8{I f Xj,g Xj,h1;X aH=0.,bF=0.,es,ap ZL ai;qy da(qa Y6 iI&wait,qi kq,I k=0){
h1=wait.qm;ZS 3 zS f Xx wait.c9(i);g Za zW 250000,wait.dU(i)zq ai=(Y6 bV&2)&&(Y6 qM<0?h1||k<-1-Y6 qM:k<Y6 qM);bF=kq?Y6 bY:0.;es=Y6 c7 YG;ap=Y6 bl YG;aH=beta*zn g Zk+bF*qV(g YL-es,0.,ap),bF*ap)+.01;}qk X dJ(Xk b,I c,I d,I x,I y,I z,I t=0 zw qR Yt Yj s zg ZS h1&&s<2 zS I h=f Za zK h!=a&&h!=b&&h!=c&&h!=d)qR[s++]=g XE}I j zW x,y),k zW z,t),l z7 j,k),m zW zn x,y),zn z,t));I kG=qV(-zj j,k),0,250000),kq=qV(-zj l,m),0,250000);I p z7{kq,zj qR Zk,kG),qR YL});J beta*(zn 0,qR Zk-kG)+bF*qV(p-es,0.,ap)zq I ag;X beta,eX,em;X aq,qI;cV qO,bt;I qv,aE;qk qy hb(X h,Xk b,I c,I d,I nx){ze h>aq){qI=aq;bt=qO;aE=qv;aq=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qv=nx;}qA{qI=h;bt.a=a;bt.b=b;bt.c=c;bt.d=d;aE=nx zC Y0 bk(Xk b,I d){++ar;I YY;zu W XT[p Wk],y=W Wo,z=W[p YA][YS];I qS zW x,zj y,z)),aJ=-1 zK qS ZQ){I ku zg aJ=z8 ja(x,y,z,ku,qS);qS zW x,zj y,z)xc aJ<0||qS ZQ)J;}ll X1)*XC ZY)*(XV xc Yx c+dc>B)J;X h=x+y+z-aN XT-aN[p Zm]-aN[p YA]-Yg 0,qS))-em*dc+Xi Zl aJ>=0)h XY)h+=dJ(Y7 b,d,x,y,z)Zi h>qI)hb(h,Y7 b,d,qS==x?a:qS==y?d:a+d-b zq Y0 fp(Z2 j){++ar;I YY;zu W[p Xv]X3,y=W X3[p XJ];I z=W[p Xy]X4,t=W X4[p Wp];I qS zW zj x,y),zj z,t)),aJ=-1 zK qS ZQ){aJ=z8 ja(x,y,z,t,qS);qS zW zj x,y),zj z,t)xc aJ<0||qS ZQ)J;}
ll dc=Z1 Zd-po Za)*(pp Za-pp Xv)-Z1 Za-po Xv)*(pp Zd-pp Za)+Z1 Zd-po Xy)*(pp Xy-pp Za)-Z1 Xy-po Za)*(pp Zd-pp Xy xc Yx c+dc>B)J;X h=x+y+z+t-aN[p Xv]-aN X4-aN[p Xy]-aN X3-Yg 0,qS))-em*dc+Xi Zl aJ>=0)h XY)h+=dJ(ZX,i,Z5,j,x,y,z,t)Zi h>qI)hb(h,ZX,i,Z5,j,qS==x?ZX:qS==y?i:qS==z?Z5:j zq template<I bX>Y4 g6(Arm&f,Yp*ax,I jy){qa zu YT ag:n-ag,qW=n-x;I YY;I jp Xm fj Xm cS Xm in XP I hn=n,hP=n,ir=n Zo t zt t<=qW zh t zw i=x+t,j=YT i:YD i;I a=YT i:n-i,b=ag;I kk=YT W[p Zm][YS]:W XT[p Wk];I bw=YT W XT[p Wk]:W[p Zm][YS];f.ok Zh=kk-(aN XT/2)>=jy;in Zh=bw-(aN XT/2)>=jy;I qQ=YT sl Zd:sr Zd,qU=YT sr Zd:sl Zd;jp Zh=hn zW hn,qU);f.floor Zh=hP zW hP,qQ);I z=qQ Xc(YT V X3.aO:V X3.suc)){I s=(YT ix Zf:YD ix Zf)-x zK s>0)z zW z,s-1);Ye bX<0)ir zW ir,-s zq fj Zh=z Zi bX<0)f.ir Zh zW ir,hP zq I cf zy bh=qW z9 qv=qW z9 qm zg I ct Ze zN t=qW;t>=1 Ym t){f.qv Zh=qv zK f.ok Zh)qv=t;ct Zh=bh zK in Zh)bh=t;}f.qv Zk=qv zN t=qW ZJ t>=1 Ym t){ze fj[t+1]<t)cS[cf++]=t Z4 qs(cf&&fj[cS[cf-1]]>=t)--cf;I qn zW t+zj jp Zh,ax Zh),cf?cS[cf-1]-1:qW);qm+=qn-t zK f.ok Zh){ze bX>0)zd u=t Z4 u YM u)YJ=t Z4 u YM u)bk<qq>(ag-u,ag-t,ag ZN{ze bX>0)zd u=ct Zh;u<=qn;u=ct Zj)YJ=ct Zh;u<=qn;u=ct Zj)bk<qq>(ag-u,ag-t,ag zq}J qm;}qk qy fw(Yp*ax zw jy=I(-aa*(fc+f5()*(hC-fc)));
++fa Zy qE=ar;I qm=g6<1>(gj,ax,jy);qm+=g6<-1>(hD,ax,jy);I ap=n-ag Zo t zt t<=ag zh t){Yr hD.ir Zh)Yk(ap&&gj.floor[ap]<t)--ap YC Wa ax Zh,ap);qm+=qn zK hD.ok Zh){zd u zt u YM u)bk<Y>(ag-t,ag,ag+u ZN zd u=gj.qv Zk;u<=qn;u=gj.qv Zj)bk<Y>(ag-t,ag,ag+u zq aF=(aF*15+qm)/16;fe+=ar-qE;ff+=qm;}qy scan(){qI=aq YW Yp*ax=eA[aZ(1000)<gw?10:aZ(10)];qa zu ag;I YY zK aZ(100)<f2){zd i z7 1,x);i<=zj x z9 n)ZW zw l=le(p Za),r=ri(p Za);zM=l;j<=r zQ{ze j<ZX zP ri(p Zd)<i)Z;fp<qq>(j,i Yc j>Yl zP le(p Zd)>i)Z;fp<Y>(i,j zq}}}ze eg==2||(eg&&aF>=gi&&aZ(100)>=fb)){fw(ax);J;}ll cK=ar;I ap=n Zo b=x Z4 b<n zh b){Yr sr Zm xc!Wa b+zj ap,ax[b-x]),n)Zi le(p Wk)>x zZ Z;bk<Y>(x,b,b zZ zN d=b+2;d YM d zP sl YA<b-x z4 qi bad=Y;zM:V[p YA].aO)XR x Wg b){bad Zu qr;}ze bad z4 bk<Y>(x,b,d zq}ap=n Zo b=x ZJ b>0 Ym b){Yr sl Wk xc!ap z4 I beg z7 b-zj ap,ax[x-b]),0 xc ri(p Zm)<x)Z;bk<qq>(b-1,b,x)zN a=b-2;a>=beg Ym a zP sr[a+1]<x-b z4 qi bad=Y;zM:V[YS].suc)XR b Wg x){bad Zu qr;}ze bad z4 bk<qq>(Y7 x zq}ap=n Zo a=x ZJ a Z8--a){Yr sr[a+1]);zM:V[YS].suc)XR x)Yr ix Zd-x-1 xc!Wa n,x+zj ap,ax[x-a]))zN d=x Z4 d YM d zP sl YA<x-a z4 bk<Y>(a,x,d zq}aF=(15*aF+I(ar-cK))/16 zC;I cH=36,eQ=9,dC=6 Zy eK zy eJ zy dR zg I bA=3,d7=100 Zy jq,jo,h9,rok;template<I D>qi bE(e8&f,qa cV*aC=nullptr){qa zu Yh f.ag:n-f.ag;I YY ZA aB=[](I zF J Yh i:YD i;}ZA node Zx(I zF J p[aB(i)];};
qd ak Zx(Z2 j){J Yh W X4[p Wp]:W[p[n-j]][p[n-Yl]];}ZA rm=[](I zF J Yh sr Za:sl[YD i];}ZA lm=[](I zF J Yh sl Za:sr[YD i];};ql iE{I a,c,v,w;X key;};iE dW[10];I qm zg qd cf Zx(Xk c){zO rm(a zZ)J Zi Yh le(p[c+1])>a+1:ri(p[n-c])<n-a)J;I v=ak(a,c),w=ak(c,a xc aC zw qS zW v,w)Zi qS>=-z8 S/2||z8 code(qS)!=z8 aX||!z8 bC Zk)J;qS==v?v+=z8 aX*z8 S:w+=z8 aX*z8 S zK zj v,w)ZQ)J;dW[qm++]={a,c,v,w,0.};J;}ze zj v,w)ZQ)J;X key=v+w-ak(a,a)-ak(c,c)-f.beta*zj 0,zj v,w))*.83+f.Xi Zl qm==dC&&key<=dW[qm-1].key)J;I c4=qm<dC?qm++:qm ZJ qs(c4&&dW[c4-1].key<key){dW[c4]=dW[c4-1]Ym c4;}dW[c4]={a,c,v,w,key};}zK aC){++jq;I h[]={aC->a,aC->a+aC->d-aC->b,aC->d}Z9 3 zQ zd k=j Z4 k<3 ZD){I a=Yh h Zd:n-h Zg,c=Yh h Zg:n-h Zd zK(bA==3||x==a||x==c)&&c>=a+2&&c<n)cf(a,c zq}Ye x<n){zd c=x+2;c<n zh c)cf(x,c)zN a zg a<x-1 zh a)cf(a,x zq I ml Xm mr Ze ZL gd=Y zN u zg u<qm zh u){++eJ ZA[a,c,v,w,ignore]=dW Zj;I kc=c-a,ij=a,hi=c zN d=c Z4 d<=zj n,c+cH)zh d){ze lm(d)<kc z4 qi bad=Y zK d>c zZ ZO:(Yh V[node(d)].aO:V[node(d)].suc)){I t=aB(ix Zf xc t>a&&t<=c){bad Zu qr Xe bad z4 hi=d;}ze hi==c)Z;ml[c]=mr[c]=n Zo i=c ZJ i>a Ym zF ml Za zW ml XJ,lm(i zZ);mr Za zW mr XJ,rm(i zZ zq I dq=n;I ox=Yh po[c]-po ZY:po[n-a]-po[n-c];I px=Yh pp[c]-pp ZY:pp[n-a]-pp[n-c]Zo b=a Z4 b<=zj c-1,a+cH)zh b){dq zW dq,rm(b)xc!dq z4 ZO:(Yh V[node(b)].suc:V[node(b)].aO)zw t=aB(ix Zf xc t<=c)ij z7 ij,t Yc ij>b)Z;
I qn zW{hi,b+dq,b+kc+mr Zm})zN d z7 c z9 b+kc-ml Zm);d YM d zP b==a+1&&d==c zZ Z;++dR;h9+=aC!=nullptr;I oy=Yh po YA-po Zm:po[n-b]-po[n-d];I py=Yh XV:pp[n-b]-pp[n-d]Zy dc=D*(xa px)*oy-xa ox)*py xc Yx c+dc>B)Z;I m=ak(b,d),t=ak(d,b);I qS zW zj v,w),zj m,t)xc qS ZQ)Z;X z=v+w+m+t-ak(a,a)-ak(b,b)-ak(c,c)-ak(d,d)-f.em*dc-f.Yg qS,0))+f.Xi Zl aC){++rok;z-=z8 ii Zk YG;}ze f.ai&&z>f.aq-f.aH)z+=Yh f.dJ(Y7 c,d,v,w,m,t):f.dJ(n-d,n-c,n-b,n-a,v,w,m,t xc z>f.aq){f.bt=f.qO;f.aE=f.qv;f.qI=f.aq;f.aq=z;gd=qq Zi D>0){Xh a=a;Xh b=b;Xh c=c;Xh d=d;}qA{Xh a=n-d;Xh b=n-c;Xh c=n-b;Xh d=n-a;}I where=qS==v?a:qS==w?a+d-b:qS==m?d:a+d-c;f.qv=Yh where:n-where zC}}ze aC&&gd)++jo;J gd;}qf cg{X out Xm in Xm err Xb gP zy eV zg ql jN{I x,y,w;X qh;};jN fI[128];I qm zy iZ=2100,qW zg I fN Wj kz zt X jJ=.039,aP=.1,dU=.25,hf=.03;qy init(){YI)qX(fN Za,W Za,qJ W Za zq qy sample(I k,X qh){zu zv Zg,y=zv Wq;fI[qm++]={x,y,fN Xs,qh};}qy bu(qi eY){X bv=fI[qm-1].qh ZP qm XW qd[x,y,w,qh]=fI Za zK Yl<qm||!eY){X j4=(bv-qh)*ak;X dn=(-w+out Zc+in Zf xc dn>aP YG){X e=qV(j4-dn,-aa,aa)zh gP;err+=abs(e);out XI qV((1.-jJ*hf)*out Zc+jJ*e,-dU YG,dU YG);in Zf=qV((1.-jJ*hf)*in Zf+jJ*e,-dU YG,dU YG zq}bv z7 bv,qh zq qm zg}qy sync(zP eC-qW<iZ)J zh eV;qW=eC;I x Xm y XP YI)x Xx I(out Za),y Xx I(in Za);YI)zJ zf j)W Xn=fN Xn-x Za-y Zd;I YY;YI)aN X4=W X4[p XJ]zC qf dI{
qB I hw=4096,iJ=hw*4,hz=8192;qN U=uint64_t;ql bO{U a[8]{};qy set(I zF a[i>>6]|=U(1)<<(i&63 zq qy hL(I zF a[i>>6]&=~(U(1)<<(i&63)zq qi cu(I i)qa{J(a[i>>6]>>(i&63))&1;}qi aW(qa bO&b)qa{U v zg zJ<8 zQ v|=XS&b.XS;J v!=0 zC;ql a2{bO ao,aR;U aO[16],qT;I d,bw,ga ZL dL;};ql e5{ll dc;X val;float qC;I qR,i5,k,qv;};a2 GA[hw],GB[hw];e5 bW[iJ],aI[hw];I er Ze[hw],aB[hz],bo,a9;bO aD Xm qD Xm iY Xm cl XP I gR Wj cnt XP U b4 Xm op Xm table[64][256];X w Wj cI Xm c6,hH,hR=-1.25,fB=-.22,gamma=-.11,jj=-.016 ZL ew;I bB=7,fW zg X ba zy gv=89;X za=0.,ka=.862;I cJ=640,cA=120,ax=12,fM zt Y4 rk(I x){J ew&&x?YD x:x;}ll eb zy hS zy fV zy gT zy bS zy im zg X dd,b9;ab aY;I io Xm he Xm jh Xm gQ Ze ZL dG=Y;X cE=.285,shift=0.,hG XP qy aE(){shift=0. Zo z5){zu aY.a[rk(t)],k=rk(ix Zc);io Zh=k;he Zg=t;jh Zg=io[t-1];gQ[io[t-1]]=k;}gQ[io[n]]zg zI zf zF X v z7 c6,w Za[gQ Za]);hG Xx v;shift+=cE*(v-cI Za zq}qk X dT(I k,qa bO&r){zu gQ Zg;X a=k==n||r.cu(k zZ?cI Zg:c6;X b=!x||r.cu(x)?hG Zg:c6;J a+cE*(b-a zq Y4 g2(qa a2&z,I t,I k){J z.ga+z Y9.cu(io Zh)-(he Zg<=t zq qy da(zw YY;a2&aL=GA Zk;aL zV aL.dL Zu aL.bw zg aI Zk={0,0.,0.f,0,0,0,-1};a9 zt X q=zH zn Yx g,1);hH z7 Yx g,1)*bx;c6=0.;U x=1399123439;zI zf zF qD Za zV iY Za zV aD Za zV cl Za zV cnt Za zg I u=p[rk(i)];op Xx ew?(U(Wd o)<<32)+Wd p:(U(Wd p)<<32)+Wd o;x^=x<<13;x^=x>>7;x^=x<<17;b4 Xx x;zJ zf j){I v=p[rk(j)];I r=ew?E Ya Zj.e:E Zj Ya.e;w Xn=(ew?W Ya Zj:W Zj Ya)+lround(zH ak*r)-q*r;
ze w Xn>=aa*hR||j==i zZ cl Za zY j zq cI Xx w Za[i==n?0:Yl];c6+=cI XE}c6=c6/(n zZ+fB YG;aE zr YQ Xa p[rk(i)];qa e6&h=V Zj;iY[ew?YD h.l:h.r]zY i);qD[zn ew?YD h.r:h.l,i-cA)]zY i);Zp fK=ew?h.suc:h.aO Zi fK z2)aL.aR zY i)zN v:fK){I j=rk(ix Ya xc!aD Za.cu(j)){aD Za zY j);gR Zd[cnt Zd++]=i zC aL Y9 zY i);aL.qT^=b4 XE}aI Zk.val=shift-dT(0,aL Y9)zN t=2;t zf t)zd q zg q<8 zh q)qD Zh.a[q]|=qD[t-1].a[q];U bq zg ZT){zO(j&31))aL.aO[j/32]=bq;bq+=op Zd;}ZC);XU+(i<=n?op Za:0 zq}qk U qE(qa a2&g,I k zw i=k>>5,b=i*4;qj r=qj(g Y9.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g.aO Za+table Zm[r&255]+table Wk[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qf hx{X cE=.41,ap=1.25;float bv Ze XP qy init(){xe zu zv[rk(i)],r=ew?YD Xw:Xr Zy ac Zn t=n;t>=i Ym t zP t<r&&!aD[t+1].cu(i)){ac+=xa I(op Za))*I(op[t+1]>>32)-xa I(op Za>>32))*I(op[t+1]);ac z7 ac,0LL ZN ac zg bv Zh Xx float(cE*zj ap YG,hH*ac)zq}}qk X f1(qa a2&g,I t,I first){ze first>t)J 0.;X q=0. ZP first>>6;i<=(t>>6)zS U aA=g Y9.Xp zK i==t>>6)aA&=~U(0)>>(63-(t&63))Yk(aA){q+=bv Zh[64*i+qw(aA)];aA&=aA-1 zC J q zC qk float jB(){ze bo<=cJ)J-1e30f;qK(bW,bW+cJ,bW+bo,[](qa e5&a,qa e5&b){J a.qC>b.qC;});bo=cJ;J bW[cJ].qC;}qi optimize(z3 X bb=af;da zr hx::init zr a2*ai=GA,*qv=GB Zo z5 zP zT bo zg float dH=-1e30f zN g zg g<a9 zh g){zO(g&255)&&zT a2&z=ai[g]zh fV;I f zy an zg ZS 8 zS
U aA=z Y9.Xp YC f&&aA)f=i YZ(aA);U d=aA&iY Zh.Xp zK d){ze an||(d&(d-1))){an=ZJ qr;}an=i YZ(d zq}ze an<0)Z Zi t-f>cA zP an&&an!=f)Z;an=f;}X jZ=hx::f1(z,t,f);I d=z.d+z Y9.cu(t)ZA dJ Zx(I k){++eb;I nd=d-(k<=t),bd=g2(z,t,k xc zj nd,bd)>ax)J;U a=qE(z,k)Zy fm=xa I(op Zg))*I(a>>32)-xa I(a))*I(op Zg>>32);X val YW I iy=-1 Zo h=z.bw;h Z8 h=aI ZI.qv){++hS;X r=aI ZI.val+w[aI ZI.k]Zg zK r>val)val=r,iy=h;}val-=hH*fm zK z Y9.cu(k-1))val+=(1.-cE)*(c6-cI Wn);I b=jh Zg zK z Y9.cu(b))val+=cE*(c6-hG Zm xc t==n)val+=w Zg Zk-dT(k,z Y9);X kC=dG?nd+cE*(bd-nd):X(zj nd,bd));float bf=val+jZ-(k<=t?hx::bv Zh Zg:0.f)+aa*kC*(gamma+jj*kC)Zi fM&&((k==t&&z.dL)||(k==io Zh&&!z.ga)))bf=1e30f zK bf<dH)J;bW[bo++]={aI[iy].dc+fm,val,bf,iy,g,k,nd}zK bo==iJ)dH=jB(zq zK an){ze z.aR.cu(an)&&qD Zh.cu(an))dJ(an ZN{ZS 8 zS U aA=z.aR.Xp&qD Zh.Xp YC aA)Z zK hR>-9.){U jT Zn h=z.bw;h Z8 h=aI ZI.qv)jT|=cl[aI ZI.k].Xp zK i==f/64)jT|=U(1)<<(f&63);aA&=jT;}qs(aA zw k=i YZ(aA);aA&=aA ZJ dJ(k zq}}}zO bo zi jB zr gT+=bo Zi t==n z4 zb(aB,0,qJ aB);a9 Zn h zg h<bo zh h){qd u=bW ZI;I k=u.k;er Zh ZI=(u.qR<<9)+k;qa a2&z=ai[u.i5];bO r=z Y9;r.hL(k);U qT=z.qT^b4 Zg;I c4=qT&(hz-1)Yk(aB[c4]){Zt bb=qv[aB[c4]-1]Zi bb.qT==qT&&!memcmp(&bb Y9,&r,qJ r)z4 c4=(c4 zZ&(hz-1 zq zO aB[c4]){a2&y=qv[a9];aB[c4]=++a9;y=z;y.qT=qT;y Y9=r;y.ga=g2(z,t,k);y.d=u.qv;y.bw=ZJ y.dL=!y.d;y.aR.hL(k);ZS cnt Zg zS I v=gR Zg Za YC r.aW(aD Ya))y.aR zY v zq zd i=(k>>5)Z4 i<=n/32 ZW)y.aO Za-=op Zg;}
a2&y=qv[aB[c4]-1];u.qv=y.bw;y.bw=h;u.val-=dT(k,r);aI ZI=u;}swap(ai,qv zq++bS;dd=-1e90;I at=ZJ ZS bo ZW)ze bW Za.val>dd&&Yx c+bW Za.dc<=B)dd=bW Za.val,at=i zK at<0 zi ab cT=qt;cT.a[rk(n)]=zv[rk(bW[at].k)]Zo i=n-1,h=bW[at].qR;i Ym i zw z=er Za ZI;cT.a[rk(i)]=zv[rk(z&511)];h=z>>9;}cT.qL Zl cT zA>af+1e-14){++im;ac=cT;af=cT ZG b9 Y1(Q+100000*(n-1)zq zG}qi cB=Y;qy gk(X ae){zO cB&&ae>=.25){aY=ac;cB=qq zC qy final(z3 X qo=zl Zi qo+.004 Yi)J;Yw ba=0. YC cB)aY=qt;xe zu zv XE ba+=zj i-le(x),120)+zj ri(x)-i,120 zq ba*=.5/n zK ba>gv)J;X aS=qo+(qn-qo)*(ba>53?.55:.92);X hN=sqrt(480./n)*qV(sqrt((aS-qo)/.49),.25,1.1);I qY=qV(I(cJ*hN),64,1800),dY zg X eP=0.;ZS bB zS X a=zl,qQ=aS-a Zi qQ<.004||dY>=3 z4 ew=(i+fW)&1;Yw dG=i>=3;cJ=qY zK i>=2){cJ=qV(I(qY*(.72+f5()*.93)),64,2048);cA=43+aZ(137);hR=-.95-.55*f5 zr gamma=-.038-.14*f5 zr fB=-.095-.215*f5 zr jj=-.004-.018*f5(Yc eP>0 zP qQ<eP*74 z4 cJ zW cJ,I(zj 3000.,qQ*.82/eP))zq X dr=af YC optimize(aS)z4 X eB=(zl-a)/cJ;eP=eP?.4*eP+.6*eB:eB zK af>dr+1e-14)dY zg qA++dY;}za+=zl-qo zC qf iO{X qh Xm ip;X iU(I t){J qV(.83*qh Zh,-.65 YG,.65 YG zq qy kf(I t,X qv){X y z7 0.,qv)-zn 0,-W[zv Zh][zv[t+1]]);X a=qV(y,-2. YG,2. YG);ip+=.0017*(a-ip);qh Zh+=.116*(a-ip-qh Zh zq}qf av{I bV=1,gz=5;X dX=.09,i0=.35,gX=.14,ie=.69 Zy gC,gL,gd,eM;ql gf{cV bc,other;I bz,qY,qm;X aJ,ga ZL cU;qy reverse(z8 iD&dN){dN.jD(qY);I a=bc.a,b=bc.b,c=bc.c,d=bc.d;
cV m{a,a+d-c,a+d-b,d,0,{}};m.hM zr m.apply zr zd i:{Y7 c,d})Wi Ym cg::qm zC;}I eL=7;X i7=.275,j6=.067,jG=.94;X j5=.47,km=.59,eW=.024,jV=.32;X gq=1.,kh=.50,jE=1.012,eI=2.3,eB=.8;I jX=9,iX=43,gr=40,gW=3;qf eZ{qB I K=4;I a4 Xm aP Xm aK,iv Xm target Wj bT XP I q,cM[K]Xm qp[K]ZL cX(I zF zR<XG)Z;zO a4 Zd){a4 Zd ZZ J qq zC zR<XG)Z;aP Zd=aK zK cX(a4 Zd)){a4 Zd ZZ J qq zC J Y;}qi g0(qi){xe a4 Xx iv Xx bT Za zg zM=i Z4 j zf j){zu zv Za,y=zv Zd zK aG Xs||Xr<=Xl l)target Za[bT Za++]=j zC zd i=n;i Ym zF++aK;cX(i zq q zg YQ)ze a4 Za)iv[a4 Za]ZZ qA++q Zi q>K||q<2 zi q zg YQ)zO a4 Za){qp[q]zg zM ZZ j;j=iv Zd)cM[q][++qp[q]]=zv Zd zh q;}J qq zC qf iL{qN ge=ZE;qB X fH=-1e90;qB I ap=80000000;I d[4],x Wm ch Xm r Xm O Wm P Wm lo Wm hi[4]XP I g1[4]Wm qx Wm bu Wm beg Xm L Xm H XP I kA Wj cf Wj aK Wj fP Xm qQ[4]Wm qU[4][4]XP ql kw{I r zy m zy c zg unique_ptr<X[]>fl;unique_ptr<I[]>eH;unique_ptr<ge[]>trace;qy reserve(Xk b,I t){ze r<a)fl.qG(),fl.qG(new X[r=a]xc m<b)eH.qG(),eH.qG(new I[m=b])Zi c<t)trace.qG(),trace.qG(new ge[c=t]zq}eh;X a Wj b Wj z Wj w Wj co;I iA,aw,jr,za;qk X g5(Z2 k,I y){J co*(xa O Za[d Za]-O Za Zg)*Xl p-xa P Za[d Za]-P Za Zg)*Xl o zq qy ju(I ev zw id[]={0,1,2,3};ZS eZ::q ZW)zJ<i zQ ze eZ::qp[id Za]>eZ::qp[id Zd])swap(id Za,id Zd);
ZS 4 zS d Xx i<eZ::q?eZ::qp[id Za]:0 zN u zt u<=d Za zh u){I y=x X6=eZ::cM[id Za]Zj;ch Zf ZZ r Zf=u;O X6=O Za[u-1]+Xl o;P X6=P Za[u-1]+Xl p zC ZS 4 zS zd u zt u<=d Za zh u YO x X6;lo X6 z7 Xl l,lo Za[u-1]zZ Z9 4 zQ g1 Xn Zj=g1 Xn[u-1]zN p:Xl aO)g1 Za[ch[p]]Zj z7 g1 Za[ch[p]]Zj,r[p]zq hi Za[d Za]=n zN u=d XE u Ym u)hi Za[u-1]zW V[x X6].r,hi X6)ZJ}I m zg xe I y=zv XE fP Zf=i zK ch Zf)beg[++m]ZZ}beg[m+1]=n Z4 xb<4 zh j zw k Zn u zg u<=d Zd zh u){ze u>ev)lo Zd Zj z7 lo Zd Zj,fP[x Zd[u-ev]]xc u+ev<d Zd)hi Zd Zj zW hi Zd Zj,fP[x Zd[u+ev+1]]-1)Yk(k<d Zk&&g1 Zk Zd Wq<=u)++k;qx Zd Zj=g1 Zd Zk Zj;bu Zd Zj=k zC zd zp<4 ZW)xb<4 zQ ze i!=j zw a zy b Zn u zg u<=d Za zh u){qs(a<=d Zd&&(hi Zd ZY<lo X6||a<g1 Xn Zj))++a Yk(b<d Zd&&lo Zd Wk<=hi X6&&g1 Zd Za Wk<=u)++b;qQ Xn Zj=a;qU Xn Zj=b zC I l zy h zg zI<=m zS qs(h<d Zk&&lo Zk[h+1]-h-1<=i)++h Yk(l<d Zk&&hi Zk[l]-l<i)++l;L Za z7 l,beg[zn 0,i-ev)]-i);H Za zW h,beg[zj m,i+ev)+1]-1-i zq X g z7 1,Yx g);co=g*bx ZA as Zx(I u,I v){J E Zj Ya.g-zH g*E Zj Ya.e;}Zo v zt v zf v){X qY=as(x[ch Ya][r Ya-1],v)zN u zg u zf u)w Zj Ya=as(u,v)-qY;}zd u zg u zf u)zR<=d Zk ZD){a Zj Zg=w[x Zk Zg]Zj;b Zj Zg=w Zj[x Zk Zg];z Zj Zg=g5(0,k,u zq}qN D2[[gnu::vector_size(16)]]=X;qN I2[[gnu::vector_size(16)]]=Yq;qk D2 load(qa X*p){D2 v;qX(&v,p,16);J v;}qk I2 gI(qa ll*p){I2 v;qX(&v,p,16);J v;}qk qy store(qy*p,Zp v){qX(p,&v,16 zq qk D2 mx(D2 x,D2 y){J x>y?x:y;}
X bp(I ev,YK z3 aw=jr=za=iA zg zO eZ::g0(Y)||eZ::q>4){iA=2;J fH;}ju(ev);I K=d Zk z9 A=d YL z9 B=d Yt z9 C=d Xj z9 sz=B*C*K;eh.reserve(4*sz,A*B*C,zj ap,A*sz));X*fl=eh.fl.get zr I*eH=eh.eH.get zr ge*trace=eh.trace.get zr zb(aK,-1,qJ aK);I v[4]Yj cc[]={0,0,C,1}zN&u=v YL;u<A zh u)zd v2=qQ YL Yt Zj;v2<=qU YL Yt Zj zh v2){v Yt=v2 Zo v3 z7 qQ YL Xj Zj,qQ Yt Xj[v2]),e zW qU YL Xj Zj,qU Yt Xj[v2]);v3<=e zh v3){zO(jr++&1023)YH Yi){iA zt J fH;}v Xj=v3;I h=u+v2+v3;I l=L ZI,p=H ZI,id=v2*C+v3 Zo zp<4 ZW YP v XE l z7 l,zn qx Xn,lo Xn-h));p zW p,zj bu Xn,hi Xn-h)Yc l>p)Z zK aw+p-l+1>ap){iA=3;J fH;}eH[u*B*C+id]=aw-l;ge*je=trace+aw;aw+=p-l+1 Zy iz XP zb(iz+l,0,(p-l zZ*qJ(ll));X*g4=fl+id*K;I qW[]={0,x YL Zj,x Yt[v2],x Xj[v3]}zN zp<4 zS X*cb=g4+i*sz YC v Za){fill(YE xc!h)cb Zk zg Z;}I j=v2-(i==2),k=v3-(i==3)Zi aK Zd Zg!=u-(i==1)){fill(YE);Z;}I ll z7 l,kA Zd Zg),rr zW p,cf Zd Zg)Zi ll>rr){fill(YE);Z;}fill(cb+l,cb+ll,fH);fill(cb+rr z9 cb+p z9 fH);I y=qW XE X f Zn c zt c<i zh c)f+=g5(c,v[c],y);X d1=i==1?0:w[qW YL]Zf,d2=i==2?0:w[qW Yt]Zf,d3=i==3?0:w[qW Xj]Zf;X*hh=g4-cc Za*K;I k0=ll Yu(;k0<rr;k0+=2 zw k=k0;D2 e0=load(hh+k)+load(a Zf+k),e1=load(hh+sz+k)+d1,e2=load(hh+2*sz+k)+d2,e3=load(hh+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(cb+k,e+load(z Zf+k)+f);store(iz+k,gI(iz+k)|(t<<(i*2))zq zd k=k0;k<=rr ZD){
X e0=hh Zg+a Zf Zg,e1=hh[sz+k]+d1,e2=hh[2*sz+k]+d2,e3=hh[3*sz+k]+d3;X p0 z7 e0,e1),p1 z7 e2,e3);I t=((p1>p0)<<1)ZM cb Zg z7 p0,p1)+z Zf Zg+f;iz Zg|=t<<(i*2 zq}g4[l]=h?fH:0.;je Zk=iz[l]zN k=l Z4 k<=p ZD){X e0=g4 Wn,e1=g4[sz+k-1]+b[qW YL]Zg,e2=g4[2*sz+k-1]+b[qW Yt]Zg,e3=g4[3*sz+k-1]+b[qW Xj]Zg;X p0 z7 e0,e1),p1 z7 e2,e3);je[k-l]=iz Zg|((p1>p0)<<1)ZM g4 Zg z7 p0,p1 zq++za;aK[v2][v3]=u;kA[v2][v3]=l;cf[v2][v3]=p zC X ac=fH;I h=ZJ ZS 4 ZW)ze fl[(i zZ*sz-1]>ac)ac=fl[(i zZ*sz-1],h=i zK h<0){iA=4;J fH;}ZS 4 ZW)v Xx d XE out=qt zN t=n;t Ym t zw where=eH[(v YL*B+v Yt)*C+v Xj]+v Zk;
#line 473 "TwinQuay-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g z7 1,Yx g),jl=out.g-Yx g-co*(out.c-Yx c)-g*zH(out.e-Yx e);J jl zC qf iL{I cA=8,dZ,im,all;X dB,cC ZL jv(zw cS[4],c zg xe zu ac.Xp,j zg for(;j<c zh j zw z=cS Zd zK aG Yz Zc||V Yz.r<=Xw z4}ze j==c zP c==4 zi cS[c++]=x zC zG}qy gN(z3 X qx=zl zK qx+.01 Yi||!jv())J;qt=ac;zO eZ::g0(Y))J;I aw zt ZS eZ::q ZW)aw*=eZ::qp Za Z4 I ev=aw<(Xf)*25.e6?n:zj n,cA);I dY zg ZS 20&&dY<2 YH+.005<qn zS ab out;X b9=bp(ev,out,qn-.003 xc iA)qr zh dZ;all+=ev==n Zi b9>1.e-8&&out.c<=B&&out zA>af Zv){X bb=af;qt=out;qZ()zh im;dY zg cC Y1(Q+100000.*(n-1)ZN{ze ev==n z4 ev zW n,ev*2)zh dY zC dB=zl-qx zC qf bZ{qN Bits=ZU;X qh(ll c,I g,I r){J(Z6((X)zn 1,g)))-c*bx-zH r;}qi f7(ab&p){Bits za;xe zu p.Xp Z0 za Wh||(ck Zc&~za).any()zi za zY x zq J p.c<=B;}}qf ci{qB I M=10,T=ZV M;ql jO{I Y7 o,p,qx,l,r;};ql b6{ll c;I g,r,cK;};ql iQ{I cK,v;};ql iF{I m zy L[M],R[M],aD[M],dD[M];jO q[M];b5 b9[M][M]Zy a8,eE[M][M];I dy,dz,j2[M+1]Zy O[T],P[T],cs[T],iS;I cd[M],qz[M+1];};I ib,fx,gt,jz,c2,gd,iV;X aJ,fJ ZL fY(iF&d,Yb ZF a1,I qM){Yp m=d.m=a1 zo zK m<2||m>M Yn be Xm qC Xm fL XO eu XD fill(be,be+N,-1);ZS m zS I t=a1 Za zK t<1||t+qM-1>n||(i&&a1 Xv+qM>t)zi zu ZK Zh,y=ZK[t+qM-1];be XI be Zf ZZ d.q Xx{x,y,XH+(qM>1?Xl o:0),XM+(qM>1?Xl p:0),t,zn Xw,Xl l-qM zZ,zj Xr,Xl r-qM zZ};d.dD Xx i&&a1 Xv+qM==t;}ZT zw z=ZK Zd;qC Yz=j ZL fixed=be Yz<0;
fL Zd=fL Xy+(fixed?V Yz.o:0);eu Zd=eu Xy+(fixed?V Yz.p:0);}d.a8=a.c;d.dy=a.g;d.dz=a.e;d.iS Zn x zg x<m zh x){Zt u=d.q Zc;I l=u.l,r=u.r,iw Zn z zt z zf z)ze be Yz<0){ze ck[u.a]Yz||ck[u.b]Yz)l z7 l,qC Yz zZ Zi aG[u.a]Yz||aG[u.b]Yz)r zW r,qC Yz-qM);}Ye be Yz!=x&&(ck[u.a]Yz||ck[u.b]Yz))iw|=ZV be Yz;d.aD XI iw;d.L XI l;d.R XI r;d.iS+=u.p;zR<m ZD){Yp t=a1 Zg;d.eE Zg XI xa fL[t-1])*u.p+xa eu[n]-eu[t+qM-1])*u.o;XB={0,0};zO d.dD Zg)XB=XB+E[ZK[t-1]][u.a]Zi k+1==m||!d.dD Wq)XB=XB+E[u.b][ZK[t+qM]]Zi l<=t&&t<=r)d.cd Zg|=ZV x;}d.a8-=d.eE Zc Zc;d.dy-=d.b9 Zc Zc.g;d.dz-=d.b9 Zc Zc.e Zi d.dD Zc){qd e=E[d.q[x-1].b][u.a];d.dy-=e.g;d.dz-=e.e;}ZO zg y<x zh y)d.a8-=xa d.q Zf.o)*u.p;}d.O Zk=d.P Zk=d.cs Zk zg Yp hs=(ZV m)-1 Zo qz zt qz<=hs zh qz){zu zm(qj)qz),k=qz^(ZV x);Zt u=d.q Zc;d.O[qz]=d.O Zg+u.o;d.P[qz]=d.P Zg+u.p;d.cs[qz]=d.cs Zg Zo v=k;v;v&=v-1){Zp y=d.q[zm(qj)v)];d.cs[qz]+=zj xa u.o)*y.p,xa y.o)*u.p zq}J d.a8>=0&&d.dy>=0&&d.dz Z8}qi cN(qa b6&a,qa b6&b){J a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qi dJ(Zw b6>&v,b6 a,I ap){for(Zp b:v)ze cN(b,a)){++c2;J Y;}size_t n zg for(Zp b:v)zO cN(a,b))v[n++]=b;v.resize(n)Zi ap>0&&n>=size_t(ap)){qd key=[](qa b6&q)->X{J.000015*q.g-zH q.r-q.c*bx;}ZA it=min_element(v zs v Y3[&](qd x,qd y){J key(x)<key(y zq)Zi key(*it)>=key(a)){++iV;J Y;}*it=v YB zr v Wf()zh iV;}zG}qi bp(YK Yb ZF a1,X qn,I ap,I qM=2){
qa X qx=zl zK Xf<.003 zi iF d{}YC fY(d,a,a1,qM))J Y zh ib;Yp m=d.m,hs=(ZV m)ZJ Zw Zw b6>>h((ZV m)*m);Zw iQ>a5{{0,-1}};a5.reserve(4096);X qY=a zA,ac=qY;I bP zg b6 bR{}ZA push Zx(I qz,I x,b6 q){ze qz==hs){X cR=bZ::qh(q.c,q.g,q.r xc cR<=ac Zv)J;ac=cR;bP=a5 zo;a5 zX{q.cK,x});bR=q;}qA{Zt iW=h[qz*m+x]YC dJ(iW,q,ap))J;a5 zX{q.cK,x});q.cK=I(a5 zo)ZJ iW zX q);}}Zy dp[M][M+1]zV zJ<m zQ{dp Zd[m]=Z3 55 zN k=m ZJ k Z8--k)dp Zd Zg=(d.cd Zg&(ZV j))?zj d.eE Zg Zd,dp Zd Wq):dp Zd Wq;}qd fv Zx(I qz,I k,I y,I x,I rem,b6 v){qd e=XB zK k&&d.dD Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.eE Zg Zc+d.O[qz]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zy lower=d.cs[rem]+(d.O[qz]+d.q Zc.o)*d.P[rem]Zo d0=rem;d0;d0&=d0-1){lower+=dp[zm(qj)d0)]Wq zK v.c+lower>B)J;}ze v.c+lower<=B){++jz;push(hs^rem,x,v zq}Zo x zg x<m zh x)ze(d.cd Zk&(ZV x))&&!d.aD Zc)fv(0,0,0,x,hs^(ZV x),{d.a8,d.dy,d.dz,0})ZL f8=qq Zo qz zt qz<hs zh qz){ze zl Yi||a5 zo>195000){f8=Y;qr;}I qQ=d.cd[zE(qj)qz)]&~qz,k=zE(qj)qz xc!qQ)Z;++gt Zo i=qQ;i;i&=ZX){zu zm(qj)i xc d.aD Zc&~qz)Z;Yp rem=hs^(qz|(ZV x))Zo b=qz;b;b&=b-1){I y=zm(qj)b)Yu(qd v:h[qz*m+y])fv(qz,k,y,x,rem,v);}}}fx+=f8;aJ+=zl-qx;zO bP zi out=a Zo i=m XW zO bP zi qa qd z=a5[bP];qa qd q=d.q[z.v];out.a[a1 Za]=q.a zK qM>1)out.a[a1 Za+1]=q.b;bP=z.cK;}out.qL Zl bP||out.c!=bR.c||out.g!=bR.g||out.e!=bR.r||!bZ::f7(out)zi++gd;fJ z7 fJ,ac-qY);zG}}qf eG{qB I hA=11;ql iB{I to;float ay;};
ql hv{I n;I a[9];X v;};ql ee{zB at;X ay;};I dj,eU,fu,hK,gB,hm,gg;X aJ,fJ;X qh(X G,ll g5,qa b5&e){J e.g-G*(bx*g5+zH e.e zq Zw ee>dQ(Yb I cr,X aS){qa X G z7 1,a.g),j3=cr==0?.88:cr==1?.23:1.41;I P XO O XD zd Yy){zu Xz;P Zg=P Wn+XM;O Zg=O Wn+XH;}X5 float,I>>qP;array<Zw iB>,N>ef ZA bE Zx(Z2 j){qa zu ZK Za,y=ZK Zd Zy o=O Xy,p=P[n]-P Zd Zi i<j)o-=XH;qA p-=XM Zy hB=xa O Xv)*XM+xa P[n]-P Za)*XH;J o*XM+p*XH-hB;};xe zO(i&7)YH>=aS z4 qa zu ZK XE qa qd bb=E[ZK Xv]Zc+E Zc[ZK XJ];Zw iB>v;zM=Xw;j<=Xr zQ ze abs(i-j)>1){Yp l=ZK Xy,r=ZK Wp,y=ZK Zd;qa qi a0=l&&aG Zc[l],b0=r&&ck Zc[r]Zi(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Z;qa qd e=E[l]Zc+E Zc[r]-bb;X ay=qh(G,bE(i,j),e)+(1-j3)*G*bx*bE(i,j)-14500.*(a0+b0);ay+=cr==1?45.*zj 70,abs(i-j)):20.*zj 25,abs(i-j))Zi ay>-45000.)v zX{j,float(ay)});}qd fi=[](qd a,qd b){J a.ay>b.ay;}Zi v zo>hA){qK(v zs v X7 hA,v Y3 fi);v.resize(hA zq zO v z2){sort(v zs v Y3 fi);qP.qF(-v Zk.ay,i);ef Xx qO(v zq}I fz zW 27,I(qP zo)xc I(qP zo)>fz)qK(qP zs qP X7 fz,qP zD);qP.resize(fz)We(qP zs qP zD);Zw ee>out,bb ZA dJ Zx(qa hv&b,X cR){zB at(b.a,b.a+b.n)We(at zs at zD);cR+=480.*b.n Yu(Zt u:bb)ze u.at==at){u.ay z7 u.ay,cR);J;}bb zX{qO(at),cR});}ZA cmp=[](qd a,qd b){J a.v>b.v;}Yu(qd[_,u]:qP)ze zl<aS){Zw hv>aX{{1,{u},0.}},qv;float ki=-95000.f Zo d zt d<=7&&!aX z2 YH<aS zh d){qv z6
for(Zp b:aX)for(qd[j,ay]:ef[b.a[d-1]]){ze j==u&&d>=3){++hK;dJ(b,b.v+ay);Z;}ze d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ay<ki)Z;hv v=b;v.a YA=j;v.n=d Z4 v.v+=ay;qv zX v)zh fu;}ze qv zo>11){qK(qv zs qv X7 11,qv Y3 cmp);qv.resize(11 zq aX.swap(qv);}}qd qC=[](Zp a,Zp b){J a.ay>b.ay;}We(bb zs bb Y3 qC);Yp cf=min<I>(17,bb zo);gB+=bb zo;ZS cf zS ze zl>=aS z4 ze i<8)out zX bb Za);zM=i Z4 j<cf zQ{zB v;set_union(bb Za.at zs bb Za.at Y3 bb Zd.at zs bb Zd.at Y3 back_inserter(v))Zi v zo<5||v zo>ci::M||v==bb Za.at||v==bb Zd.at)Z ZL dup=Y Yu(Zp z:out)ze z.at==v){dup Zu qr;}zO dup)out zX{qO(v),.56*(bb Za.ay+bb Zd.ay)+2500.})Zi out zo>=27 z4}ze out zo>=27 z4}sort(out zs out Y3 qC);J out;}qi gN(YK Yb I cr,z3 qa X qx=zl zK n<31||Xf<.025 zi++dj ZA a9=dQ(a,cr,zj qn-.010,qx+.047)xc a9 z2)J Y zh eU;ab ac=a ZL good=Y;I k zg for(Zt[v,r]:a9){ze zl+.004 Yi||k>=10)qr ZD zh hm;ab p zK ci::bp(p,a,v,zj qn,zl+.018),19,1)&&p zA>ac zA Zv){ac=p;good=qq zh gg;}}aJ+=zl-qx;zO good zi out=ac;fJ z7 fJ,ac zA-a zA);zG}}

qf au{qN jH=ZU;qB X hu=-1e90 Y8 I ia Ze Y8 X ak,gM Y8 qj mx(qj x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68bu;J x^(x>>16 zq qu X jY ZB{qd e=E Xs;J e.g-gM*e.e;}qu qi bH(ab&q){qi aP Ze Yd Za Z0 aP Wh zi zd v:Xt)zO aP Ya zi aP Zc Zu}q.qL zr J q.c<=B;}ql di{qj short i,j;ZE x,y,bucket;X h ZL operator<(qa di&q)qa{J h>q.h zC;ql St{I fV zy bW zy hm zy jl zy dps zy gw zy bad zy hZ zy fq zy jt zy bi zy bj zy wx zy wy zy sgn zg X rawH zy aJ zg}Y8 St zz Y8 I h2 Xm so Xm sp Ze Y8 jH S0 Y8 X cI(Xk b){J E ZY Zm.g-gM*E ZY Zm.e;}qu X js(zx A,Z2 x,I j,I y){I a=A.a Xv,b=A.a[j+y],x0=A.Xp,x1=A.a[i+x-1],m0=A.a[i+x],m1=A.a Xy,y0=A.XS,y1=A.a[j+y-1]Zy ox=so[i+x-1]-so Xv,px=sp[i+x-1]-sp Xv,oy=so[j+y-1]-so Xy,py=sp[j+y-1]-sp Xy,om=so Xy-so[i+x-1],pm=sp Xy-sp[i+x-1];qa ll xy=oy*px-ox*py,xm=om*px-ox*pm,my=oy*pm-om*py;X bb=cI(a,x0)+cI(x1,m0)+cI(m1,y0)+cI(y1,b);J zn{cI(a,y0)+cI(y1,m0)+cI(m1,x0)+cI(x1,b)-ak*(xy+xm+my),cI(a,m0)+cI(m1,y0)+cI(y1,x0)+cI(x1,b)-ak*(xy+xm),cI(a,y0)+cI(y1,x0)+cI(x1,m0)+cI(m1,b)-ak*(xy+my)})-bb;}qu qi dS(Yb Z2 x,I j,I y){zd Wb x ZD)zd h=j;h<j+y zh h Xa Xz,v=ZK ZI zK ck Ya Zj||V Ya.l>=Wd r zi}zG}qu I typ(Yb Z2 x,I j,I y zw hi zy lo=n z9 kr zy ks=n+1 Zo Wb x ZD zw r=h2[Xz];lo zW lo,r);hi z7 hi,r zq zd k=j;k<j+y ZD zw r=h2[Xz];ks zW ks,r);kr z7 kr,r zq J hi<ks?1:lo>kr?-1:0;}
qu Zw di>bN(Yb zx b,I sign,I ap,I d8,X aS){YQ Xa ZK XE ia Zj ZZ h2[b.Xp]ZZ so Xx so Xv+Wd o;sp Xx sp Xv+Wd p;}Zw di>ca[16];I kH zy fU zg Yp dq z7 6,ap/2);Yp il[]Yt={{1,1},{2,2},{4,4},{2,5},{5,2},{3,7},{7,3}}Yu(Zt w:il){zu w Zk,y=w YL;I cc=n>260?2:1 ZP 1+(d8+x)%cc;i+x+3<n;i+=cc){zO(++fU&7)YH>=aS)goto qn;zM=i+x+zn{3,n/28,1});j+y-1<=n;j+=cc){++zz.fV;I qM=j-i,ty=typ(a,i,x,j,y xc ty!=sign)Z YC dS(a,i,x,j,y))Z;I b8=qM>=n/2?3:qM>=n/4?2:qM>=n/8?1:0,fY=x+y<=2?0:x+y<=4?1:x+y<=8?2:3;I kF=fY*4+b8;X qC=js(a,i,x,j,y)+0.065*(X(mx(893621u+d8+i*23393+j*251u+x*7351u+y*17377u)%9001)-4500.);di v{(qj short)i,(qj short)j,(ZE)x,(ZE)y,(ZE)kF,qC};Zt H=ca[kF]Zi I(H zo)<dq){H zX v);push_heap(H zs H zD ZN ze v.h>H.front().h){pop_heap(H zs H zD);H YB()=v;push_heap(H zs H zD zq}}}qn:Zw di>all,ans Yu(Zt h:ca){all YN(all Y3 h zs h zD);kH+=I(h zo zq zz.bW=kH We(all zs all Y3[](qa di&a,qa di&b zP a.h!=b.h)J a.h>b.h zK a.i!=b.i)J a.i<b.i;J a.j<b.j;});I za[16]zV zd gE zg gE<3;gE z1 for(qd z:all zP I(ans zo)>=ap)J ans zK za[z.bucket]>=(gE==0?zn 1,ap/16):gE==1?zn 2,ap/6):ap))Z ZL dup=Y Yu(Zt t:ans)ze abs(t.i-z.i)<=2&&abs(t.j-z.j)<=2){dup Zu qr;}zO dup){ans zX z)zh za[z.bucket]zC J ans;}ql gY{zB p,d;I bad zy qm zy j4 zg}Y8 gY fk(Yb di z,I ga){gY c;I i=z.i,j=z.j,l=z.x,r=z.y;jH py,dx;
zd Wb l ZD)dx|=aG[Xz]zN k=j;k<j+r ZD)py|=ck[Xz]zN Wb l ZD)py.qG(Xz),dx.qG(Xz)zN k=j;k<j+r ZD)py.qG(Xz),dx.qG(Xz);I qQ Zn Yy Xa Xz zK dx Zj)qQ++zK py Zj)c.bad+=qQ;}zO c.bad)J c;I ac=n z9 h0 zy aH Zn k zt k<=n;k z1 aH+=py[Xz]Zo h zg h zf h zP h Xa ZK ZI;aH+=I(dx Zj)-I(py Zj zq I bb=abs(2*h0-i-j),qt=abs(2*h-i-j)Zi aH<ac||(aH==ac&&(qt<bb||(qt==bb&&h<h0))))ac=aH,h0=h;}c.qm=ac;c.j4=h0;I i1 zy fG=n+1 zN Yy zP py[Xz])i1=k zK dx[Xz])fG zW fG,k zq zd Yy Xa Xz zK py Zj&&(ga?k>fG:k>h0))c.p zX u xc dx Zj&&(ga?k<i1:k<=h0))c.d zX u zq J c;}ql e7{zB u Xj;I L Xj{},id Ze{},at Ze{},aD Xj Ze Xj{},jx Xj Ze{}ZL internal Zu e7(zB a,zB b,zB c):u{qO(a),qO(b),qO(c)}{zR<3;k z1{L Zg=I(u Zg zo);u Zg YN(u Zg zs 0)zN zk L Zg zS zu u Zg XE id XI k;at Zc ZZ jx Zg Xx jx Zg Xv+XH zC zR<3;k z1 zd zk L Zg xd{zu u Zg Za zN p:Xt zP id[p]==k&&at[p]>=i)internal=Y;aD Zg Za[id[p]]z7 aD Zg Za[id[p]],at[p]zq}}};ql cW{I i6 zy hZ zy bad Xb ek zg}Y8 cW gc Y8 X5 I,X>>f3 Y8 qi ko(YK Yb e7&h,X aS,X&hi,qi i2){f3 z6 zO h.internal Yn p=h.L Zk,s=h.L YL,r=h.L Yt;qN T=array<X,3>;Zw T>ke(size_t(2)*(s zZ*(r zZ);qN jL=array<ZE,3>;Zw jL>back(size_t(p zZ*(s zZ*(r zZ)ZA gb Zx(Z2 j,I k){J(i*(s zZ+j)*(r zZ+k;}ZL g7=Y;zI<=p xd{zO(i&3)YH>aS)J g7;zJ<=s Zs zR<=r;k++zw ns Xj={i,j,k},t=i+j+k;Zt o=ke[gb(i&1,j,k)];o={hu,hu,hu}zh gc.ek;
zO t){o={0.,0.,0.};Z;}ll kv=h.jx Zk Za+h.jx YL Zd+h.jx Yt Zg Zo v zg v<3;v++zw e=ns Ya YC e)Z;zu h.u Ya[e]zK Xw>t||Xr<t)Z;I g8 Xj={i,j,k};g8 Ya--;Zt aD=h.aD Ya[e]zK aD Zk>g8 Zk||aD YL>g8 YL||aD Yt>g8 Yt)Z;Zt pv=ke[gb(g8 Zk&1,g8 YL,g8 Yt)];X as=ak*xa kv-XH)*XM,jK=hu;I arg Zn b zg b<3;b++zP pv Zm<hu*.5)Z;X z=pv Zm+jY(h.u Zm[g8 Zm],x xc z>jK){jK=z;arg=b Xe jK>hu*.5){o Ya=jK-as;back[gb(i,j,k)]Ya=arg;}}}}Zt qn=ke[gb(p&1,s,r)]zN v zg v<3 zh v zP qn Ya<hu*.5)Z;f3.qF(v,qn Ya)zh gc.i6;I rem Xj={p,s,r},t=v;ab q=a zN l=n;l>0 Ym l YP back[gb(rem Zk,rem YL,rem Yt)]Zh;q.a[l]=h.u Zh[rem Zh--];t=j;}ze rem Zk||rem YL||rem Yt)Y2 q.qL zr X val=(q.g-Q)-gM*q.e-ak*(q.c-dh xc abs(val-qn Ya)>.035)Y2 ze q.c>B){++gc.hZ;Z;}zO bH(q))Y2 ze q zA>hi+1e-14&&(i2||!equal(q.YV q.a YX ZK zZ)){hi=q ZG out=q;g7 Zu}}J g7;}ql hy{I cz zy front Yt{},dO zg X5 X,I>>qC;}Y8 hy fA(ZF fF,ZF ao){hy g;X b3 XD qi in Ze={}zN x:fF)in XI qq Zo fn zg fn<2 zh fn){zB V0=fF,V1=ao zK fn){reverse(V0 zs V0 zD);reverse(V1 zs V1 zD zq V0 YN(V0 zs 0);V1 YN(V1 zs 0);I p=I(V0 zo)-1,r=I(V1 zo)ZJ I c4 Xm fT XO gK XD zd zk p xd c4[V0 Za]ZZ xb<=r Zs c4[V1 Zd]=j ZA cZ Zx(I x,I t zw k=fn?YD t:t;J Xw<=k&&k<=Xr;}Zo zk p xd{zu V0 Za zN a:(fn?XL:Xt))zO in ZY)fT Za z7 fT Za,c4 ZY zq xb<=r Zs{zu V1 Zd zN a:(fn?XL:Xt))ze in ZY)gK Zd z7 gK Zd,c4 ZY zq
I iq zg Zw ZE>ok((p zZ*(r zZ)ZA ix Zx(Z2 j){J i*(r zZ+j;};ok Zk zt zI<=X8){iq z7 iq,i+j);I k=i+j+1 zK i<p&&j>=fT XJ&&cZ(V0 XJ,k))ok[ix(i z9 j)]zt ze j<r&&i>=gK Wp&&cZ(V1 Wp,k))ok[ix(i,j zZ]zt}g.front[fn]=iq zK iq==p+r){g.cz++;Z;}zI<=X8&&i+j>=iq-4){X w=1./(1+iq-i-j);I k=i+j+1 Zi j<r zw z=V1 Wp YC cZ(z,k)||gK Wp>i)b3 Yz+=4*w zN h=2;h<=4&&j+h<=r;h z1 b3[V1[j+h]]+=.44*w/h;}ze i<p&&j<fT XJ zw e=fT XJ;b3[V1[e]]+=4*w zK e>j zZ b3[V1 Wp]+=2*w zN h zt h<=2&&e-h>j;h z1 b3[V1[e-h]]+=.5*w/h;}ze j&&i<p&&!cZ(V0 XJ,k))b3[V1 Zd]+=w;}}zd x:ao)ze b3 Zc>0){g.qC.qF(b3 Zc,x);g.dO++;}sort(g.qC zs g.qC Y3 greater<>());J g;}ql Cnt{I ds zy ar zy ea zy dE zy aT zy hV zy gH zy ic zy j7 zy bad zy gw zy bR zy x zy y zy i zy j zy f zy fh Xb ek zg}Y8 Cnt cnt Y8 zB cm Y8 qi open(YK Yb zx b,I bV,I ap,I d8,I gu,X aS){cnt zV cm z6 X st=zl,G z7 1,a.g);gM=zH G;ak=G*bx ZA ds=bN(Y7 1,ap,d8,st+.2*(aS-st));Zz ds=ds zo;X hi=-1e90 ZL g7=Y Yu(qd z:ds zP zl>=aS)qr zh Zz ar ZA c=fk(a,z,0 xc c.p zo+c.d zo>24)Z;zB M=c.p ZP z.j;i<z.j+z.y xd M zX ZK Za)ZP z.i;i<z.i+z.x xd M zX ZK Za);M YN(M Y3 c.d zs c.d zD);jH iy Yu(qd x:M)iy zY x);zB R zN zk n xd zO iy[ZK Za])R zX ZK Za);hy g=fA(M,R xc g.cz==1){++Zz bad;Z;}qi aT=!g.cz;Zz aT+=aT;Zz ea+=!aT;zB F Zi aT){zO bV||g.qC z2)Z zh Zz hV;I qp zW{I(g.qC zo),I(R zo),gu});X5 X,I>>dv=g.qC;
ze bV==2||bV==3){dv z6 zd x:R)dv.qF(bV==2?-abs(2*ia Zc-z.i-z.j):X(mx(917531u+713327u*x+d8*13u+z.i*19u+z.j*443u)),x)We(dv zs dv Y3 greater<>()zq jH hQ Xd<qp;k z1 hQ zY dv Zg.qI)zN zk n xd{zu(bV==4?b:a).Xp zK hQ Zc)F zX x zq zB R0 zN x:R)zO hQ Zc)R0 zX x);R.swap(R0);}e7 hT(M,F,R)ZL any=Y,cw=Y;zR<2;k z1{ak=G*bx*(k?2.4:1.);ab q;X ac=-1e90;gc zV qi ik=ko(q,a,hT,aS,ac,qq);Zz bad+=gc.bad;Zz j7+=gc.hZ;Zz ek+=gc.ek;any|=!f3.empty Zl ik){cw=qq Zi ac>hi+1e-14){hi=ac;out=q;g7 Zu Zz i=z.i;Zz j=z.j;Zz x=z.x;Zz y=z.y;Zz f=F zo;Zz fh=aT;cm=F zh Zz bR;}}ze zl>=aS z4}ze aT){Zz gH+=any;Zz ic+=cw;}qA Zz dE+=cw;}Zz gw=Zz ds==Zz ar;J g7;}}qk qi dV(YK zx fR,zx qI,X qn,qi dK=qq,I d8=317,I qD=6,I bN=12){qN qf au zK n<5||zl+.001 Yi zi ab a=fR,b=qI,q;ZK Zk=ZK[n+1]=b.a Zk=b.a[n+1]zg zO bH(a)||!bH(b)zi zz zV qD=qV(qD,0,6);bN=qV(bN,1,64);zO open(q,Y7 qD!=0,bN,I(qj(d8)%65521),qD,qn)zi zO dK&&q zA<=a zA+1e-14 zi out=q;zG}

#ifndef ESCORT_EXTRA
#define ESCORT_EXTRA 6
#endif
#ifndef CARGO_ARM
#define CARGO_ARM 2
#endif
qf bn{ql iP{I dj zy cU zy div zy lower zy iR zy jm zy h7 zg X fo zy a3 zy hO zg};iP d Yt;ab ey,first ZL ai;I cQ,ky=CARGO_ARM;X bu;qy combine(I i,X qn,X f0,zx g3){Zt D=d XE D.dj++;ab aL=ac,z;X aX=zl zK qn<aX+.09||!aj)J Zi equal(aL.YV aL.a YX g3.a zZ)J;D.div zt qi g7=dV(z,aL,g3,zj qn-.07,aX+.044),qq,1+I(i),ESCORT_EXTRA,12);D.hO=zl-aX;zO g7)J;ab el=z YC au::bH(el)||el.g!=z.g||el.e!=z.e||el.c!=z.c)J;D.cU zt D.fo=z zA-aL ZG D.lower=z zA<aL zA-1e-13 ZL bh=ky==2||(ky==1&&D.fo>1e-13);D.iR=bh;ey=aL;ai Zu cQ ZZ bu=f0;qt=ac=bh?z:aL;af=qt ZG qG zr zJ<=n Zs Xu;}qy fX(){zO ai)J;Zt D=d[cQ];D.a3=af-ey ZG D.jm=D.a3>1e-13;D.h7=D.a3<-1e-13 Zi af<ey zA){qt=ac=ey;af=ac ZG qG zr zJ<=n Zs Xu;}ai=Y;}}

qf a6{I c1 zg ql aQ{I l,r ZL hE;I h Yt,t Yt,g,e Zy c;I qg[4],qe[4];};ql jQ{ab ac;X v YW I cY zy ai zy k zy hk zy gs zy hq zg Yq eb zy cw zg}ZL gx(zx q zw aP Ze{}zN p zt p zf p){zu q.a[p]Z0 aP Zc||p<Xw||p>Xr zi ZO:Xt)XN zt}zG}jQ i3(zx A,zx B0,I ap,qi sep,z3 jQ z;z.ac=A;z.v=A.qh Zl A.c>B||ap<0||ap>16||zl Yi||!gx(A)||!gx(B0))J z Zi B0.c<=B&&B0 zA>z.v Zv)z.ac=B0,z.v=B0 zA,z.hq zt I c9 Ze{};ZT)c9[A.XS]=j;Zw aQ>b(1);I l=1,qP zg xe qP z7 qP,c9[B0.Xp]xc qP!=i)Z ZL gO=l==i zK sep&&!gO&&b zo>1&&!b YB().hE)b YB().r ZZ qA{aQ v{};v.l=l;v.r ZZ v.hE=gO;b zX v zq l=i Z4}I m=I(b zo)ZJ b.qF zr z.cY=m;qa ab*b2 Yt={&A,&B0}zN zk m zS Zt v=b Za zN st zg st<2 zh st){zx p=*b2[st];I d=2*st-1,o zg v.h[st]=p.a[v.l];v.t[st]=p.a[v.r];zM=v.l;j<=v.r zQ{zu p.XS;v.c+=xa d)*o*XM;o+=XH zK j>v.l){qd e=E[p.a Xy]Zc;v.g+=d*e.g;v.e+=d*e.e zC}}zB d zN zk m zS Zt v=b Za zK v.hE)Z;d zX i)zN qQ zg qQ<2 zh qQ)zd qU zg qU<2 zh qU zw h=b Xv.t[qQ],t=b XJ.h[qU]ZA e=E ZI[v.h YL]+E[v.t YL]Zh-E ZI[v.h Zk]-E[v.t Zk]Zh;v.qg[qQ+2*qU]=v.g+e.g;v.qe[qQ+2*qU]=v.e+e.e zC z.ai=d zo;z.k zW ap,z.ai)zN cv zg cv<(z.ai>ap?2:1)zh cv){zB cF=d zK I(cF zo)>ap){qd cx Zx(I zF Zp v=b XE X x YW I dA=cv?-1:1 Z9 4 zQ x z7 x,dA*(v.qg Zd-X(zn 1,b2[cv]->g))*(bx*v.c+zH v.qe Zd)));J x;}We(cF zs cF Y3[&]ZB{X a=cx(x),b=cx(y);J a!=b?a>b:x<y;});cF.resize(ap zq
I k=cF zo,bQ Ze{};fill(bQ,bQ+m+2,cv)Zy c=b2[cv]->c;I g=b2[cv]->g,e=b2[cv]->e;qj i4 zy hr zg qi gd=Y;I wc zy we Xb jF zg++z.gs ZA kt Zx(qj qz){ab p=*b2[cv]Z9 k zQ ze qz>>j&1){Zt v=b[cF Zd];copy(b2[1-cv]->a+v.l,b2[1-cv]->a+v.r z9 p.a+v.l zq p.qL zr J p;}Yu(qj j zg j<(1u<<k)zQ{zO(j&1023)YH Yi){z.hk zt qr;}ze j zw t=zm j);i4^=1u<<t;I i=cF Zh;Zt v=b XE I f=bQ Xv+2*bQ XJ,dA=1-2*bQ XE c+=dA*v.c;g+=dA*v.qg[f];e+=dA*v.qe[f];bQ Za^=1;}++z.eb zK c>B)Z zh z.cw;X v=((Z6(X(zn g,1))))-c*bx-zH e xc v>z.v Zv){z.v=v;hr=i4;gd Zu jF=c;wc=g;we=e Xe gd){ab q=kt(hr xc q.c!=jF||q.g!=wc||q.e!=we||q.c>B||!gx(q)){++c1;jQ fs;fs.ac=A;fs.v=A ZG J fs;}z.ac=q;z.hq=2;}ze z.hk z4}J z;}}

qf bs{ql iC{ab ho;X qh=-1.e100,dB zg I hc zy hW zy hg zg}Y8 iC bD ZL bU(Yb zx b){J memcmp(ZK z9 b.YV n*qJ(I))==0;}qy qG(){bD=iC{};}qi iY(Yq bS,X cQ,X cp){J!(bS&31)&&cQ<.91&&bD.hc<I(18+166*cQ)&&bD.dB<.075*(.13+.87*cQ)YH+.0035<cp;}qi gm(zx zc,zx bM,zx eO,X cp zw et=++bD.hc;qa ab*d=et&1?&bM:&eO zK bU(zc,*d))d=et&1?&eO:&bM zK bU(zc,*d)zi X st=zl,f6 zW cp-.002,st+zj.0045,.075-bD.dB)xc st+.0003>=f6 zi qd s=a6::i3(zc,*d,12,qq,f6)ZA t=a6::i3(zc,*d,12,Y,f6);zx w=t.ac zA>s.ac zA Zv?t.ac:s.ac ZL cC=Y zK w.c<=B&&!bU(w,*d)&&w zA>zc zA Zv){++bD.hW Zi w zA>bD.qh Zv){ab q=w;q.qL Zl q.c==w.c&&q.g==w.g&&q.e==w.e&&q.c<=B&&a6::gx(q)){bD.ho=q;bD.qh=q zA zh bD.hg;cC=qq zC}bD.dB+=zl-st;J cC;}zx dQ(zx zc){J bD.hg&&(zc.c>B||bD.qh>zc zA Zv)?bD.ho:zc;}}

#ifndef VAULT_ARM
#define VAULT_ARM 2
#endif
qy gl(X qn zP zl Yi)J;Yw i8 zr cg::init zr ZS 4096 zS cP Xx-log(-log((i+.5)/4096.));cP[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zq bn::first=ac;X qx=zl,dM=i7 YG;YI)Wi;I cj zy ce Xb fC zy kp zy jw zy gO zy aK zg X aX=qx Yk(qq){ze(dP&15)==0||ar-aK>=250000){aX=zl;aK=ar;}ze aX Yi)J;X Z7/(Xf)Y8 qi hp=Y Zi bn::ai&&ae>=bn::bu)bn::fX Zl n>=24&&!bn::d Zk.dj&&ae>=.035){bn::combine(0,qn,.105,am);ZH z4 Z7/(Xf Yc n>=24&&!bn::d YL.dj&&ae>=.24){bn::combine(1,qn,.305,bn::first);ZH z4 Z7/(Xf zq

zO hp&&ae>.38&&n>=39&&qn-aX>.27){hp Zu ab q Zi eG::gN(q,ac,0,zj qn-.084,aX+.164))&&q zA>af Zv){qt=q;qZ zr qG zr zJ zf j)Xu;}ZH)J;Z7/(Xf);}dI::gk(ae xc dI::bB&&ae>=dI::ka){ab current=qt;X bb=af;iL::gN(qn);dI::final(qn);qt=af>bb+1e-12?ac:current;qG zr YI)Wi;dI::bB zg ZH)J;Z7/(Xf zq e8 r{};r.ag=aZ(n zZ;I kn=(eL&2)?aZ(gW):3 Z9 kn zh j zw d=aZ(n zZ ZA w=[](I k){J W[zv Zg][zv Wq];}zK w(d)<w(r.ag))r.ag=d;}++dP;I lo=n,hi zg I cq=(eL&2)?jX+aZ(iX):4+aZ(14);cV a5[64];z8 iD dN;copy_n(z8 jk,2,z8 bC)ZA c3 Zx(I e){zu zv[e],y=zv[e+1];I*p=&W Xs;dN.dr(*p,-z8 S*(1+z8 aX)zq;X T=(eL&1)?dM:aa*(i7*(1.-ae)+.006*ae);ab eO,hY=qt;X hX=qt zA,h6=af;X ep YW I aU zg av::gf ah{};Y6 iI wait{},cC{}ZL bL=Y,ei=Y,kE=Y,eF=Y,contains=Y ZL dg=Y,bI=Y Xd<cq ZD){r.beta=(k+1==cq)?0.:jG+f5()*(jE-jG);r.eX=aa*j6*(1.-kh*ae)*f5 zr r.em=Yx g*bx;z8 aX=k;r.da(wait,k+2<cq,k);r.scan Zl k&&bA&&a5 Wn.b==a5 Wn.c&&z8 bC Zk&&aZ(100)<d7){qd p=&a5 Wn Zi bA>1){bE<1>(r,p);bE<-1>(r,p ZN ze Yf 1)bE<1>(r,p);qA bE<-1>(r,p Yc aZ(100)<eQ&&((Yf 1)?bE<1>(r):bE<-1>(r)))++eK zK k)iO::kf(r.ag,r.aq)Zi ah.cU){qN qf av zh gC;X c0=ah.aJ+zn 0.,r.aq)ZL back=c0+dX YG<ah.ga+iO::iU(ah.bz xc bV==2)back=back&&k<=2 Zi bV==3)back=back&&ae>.42 zK back){++gL;ah.reverse(dN);wait=cC;bL=kE;ei=eF Ym k;dg Zu r.qO=ah.other;r.qv=ah.bz;r.aq=ah.ga;r.qI=-1.e100 zh ah.qm;}
ah.cU=Y;}ze r.aq<-1e10 z4 X qE=qt ZG I gD=dN.za;z8 aX=k;cC=wait;kE=bL;eF=ei;bL|=ei;cV q=r.qO;a5 Zg=q;q.hM zr c3(q.a);c3(q.b);c3(q.d xc q.b!=q.c)c3(q.c);lo zW lo,q.a);hi z7 hi,q.d);q.apply()zh eC ZA de Zx(I i zw&w=W Xq[zv XJ];dN.d4(w);aN Xq=w;};de(q.a);de(q.d);de(Xg.c xc q.b!=q.c)de(Xg.b);qZ zr r.ag=r.qv Zi(Y6 bV&1)&&k+1<cq)ei=wait.apply(q,r.ag);X val=qt ZG cg::sample(r.ag,val)Zi val>ep){eO=qt;ep=val;aU=k Z4 bI=dg;contains=bL zK dg)++av::gd;}ze av::bV&&ah.qm<av::gz&&r.aq-r.qI<av::ie YG&&k+1<cq){X aJ=(val-qE)*ak zK aJ<r.qI-av::gX YG){ah.bc=q;ah.other=r.bt;ah.qY=gD;ah.aJ=aJ;ah.bz=r.aE;ah.ga=r.qI-av::i0*r.eX*3.;ah.cU=qq Xe(eC&63)==0||ar-aK>=250000){aX=zl;aK=ar zK aX Yi z4}ze eL&4){X dw=(val-hX)*ak-zj 0,W[zv[r.ag]][zv[r.ag+1]])Zi(Y6 bV&4)&&k+1<cq)dw+=wait.h5 Zl dw<-(jV YG+eI*T)&&!ah.cU)qr zC qi dF=VAULT_ARM&&aU&&bs::iY(dP,ae,qn)Y8 ab br zK dF)br=qt;dN.jD Zl cg::qm)cg::bu(cg::qm>=cq)zh ce Zi aU&&ep>hX+T/ak*hU[Yf 65535]){qt=eO zK ep!=hX){++cj;kp+=aU;}qA++gO Zi af>h6){++fC zK contains)++Y6 gJ zK bI)++av::eM zC qA{++jw;qt=hY;}ze(eL&1)&&ce>=gr){X target=j5*pow(1.-ae,gq)+eW;dM=qV(dM*exp(eB*(target-X(cj)/ce)),.004 YG,km YG);cj=ce zg}ze(eL&8)&&qt zA<af-24.*T/ak){qt=ac;lo zg hi=n;}ze hi>lo zP(hi-lo)*12>n)qG zr qA bJ(lo z9 hi)ZP lo;i<=hi ZW)Wi;}cg::sync Zl dF)bs::gm(ac,br,eO,qn zq}qf jM{qN qf dI;I cM Xm ej Xm ez Xm first Wj ht[hw*8]Zy c8 Xm dZ,aw,fg,jC;
bO by XP ql iN{ll qh;U qT;I aY,k;}al[hw*2];I hJ(I t,qa bO&ao zw d=t ZJ for(;;zw b=first Zh YA,cG zg ZS 8 ZW)cG+=__builtin_popcountll(ao.Xp&by Zm.Xp);I qm=t-1-(b-ez Zm)+cG zK qm==ez Zm)J b zK qm<0||qm>=d)J 0;d=qm zC qi bp(X qn,I ap,qi az,ll bl){++dZ;a2*ai=GA,*qv=GB;a2&aL=ai Zk;aL zV I qC Xm l Xm o Xm p Xm freq XD xe cM Za ZZ o Xx az?Xo p:Xo o;p Xx az?Xo o:Xo p;}sort(cM z9 cM YX[&]ZB{I z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});zI zf zF cnt Za zg aD Za zV qD Za zV by Za zV}U bq zy cD=479811351 Zy es=dh;op Zk zg xe zu cM XE qC Zc ZZ ej Xx az?YD Xw:Xr;l Xx az?YD Xr:Xw;++freq[ej Za];qD[XA]zY i);by[ej Za]zY i xc!(i&31))aL.aO[i/32]=bq;op Xx(U(p Zc)<<32)+o Zc;es+=xa I(bq))*p Zc;bq+=op XE cD^=cD<<13;cD^=cD>>7;cD^=cD<<17;b4 Xx cD;aL Y9 zY i);aL.qT^=b4 XE}xe zu cM XE c8 Za zg xb<i zh j YO cM Zd zK ej Za<=XX||(az?ck Xs:aG Xs))c8 Za+=o Zc*p Zf-o Zf*p Zc;}es+=c8 XE Zp qR=az?XL:Xt Zi qR z2)aL.aR zY i)Xc qR){I j=qC Zf YC aD Za.cu(j)){aD Za zY j);gR Zd[cnt Zd++]=i zC freq Za+=freq Xv;ez Xx i-freq Za Z9 8 zQ{qD Za.XS|=qD Xv.XS;by Za.XS|=by Xv.XS Xe es>bl zi zd t=n;t Ym t)zd d zg d zf d)first Zh YA=ez Zh<=d?t:first[t+1]YA;ZC);XU+(i<=n?op Za:0 zq I qm=1,sz=8 Yk(sz<8*ap)sz*=2;aI Zk.dc=es zN z5 zP zT I e4 Xb dH=bl;zb(ht,0,sz*qJ(I))ZA hd Zx(){++jC;qK(al,al+ap,al+e4,[](qa iN&a,qa iN&b){
J a.qh==b.qh?a.qT<b.qT:a.qh<b.qh;});dH=al[ap].qh;e4=ap;zb(ht,0,sz*qJ(I))Z9 e4 zh j Xa al Zd.qT&(sz-1)Yk(Wc)u=(u zZ&(sz-1);Wc=j+1 zC zN g zg g<qm zh g){zO(g&63)&&zT Zt z=ai[g];I b=hJ(t,z Y9)zh aw;ZS 8 zS U qz=z.aR.Xp&qD Zh.Xp&by Zm.Xp Yk(qz zw k=i YZ(qz);qz&=qz-1 zh fg;U a=qE(z,k)Zy aH=xa I(op Zg))*I(a>>32)-xa I(a))*I(op Zg>>32)-c8 Zg Zy v=aI[g].dc+aH zK v>dH)Z;U qT=z.qT^b4 Zg;I u=qT&(sz-1)Yk(Wc){Zt bb=al[Wc-1]zK bb.qT==qT){bO x=z Y9,y=ai[bb.aY]Y9;x.hL(k);y.hL(bb.k);zO memcmp(&x,&y,qJ x)z4}u=(u zZ&(sz-1 zq zO Wc){Wc=++e4;al[e4-1]={v,qT,g,k};}Ye v<al[Wc-1].qh)al[Wc-1]={v,qT,g,k}zK e4==ap*2)hd(zq}}zO e4 zi ze e4>ap)hd zr qm=e4 Z9 e4 zQ{qd u=al Zd;I k=u.k;er Zh Zd=(u.aY<<9)|k;aI Zd.dc=u.qh;Zt y=qv Zd;y=ai[u.aY];y.qT=u.qT;y Y9.hL(k);y.aR.hL(k)zN d zg d<cnt Zg zh d){I v=gR Zg YA YC y Y9.aW(aD Ya))y.aR zY v zq zd d=(k>>5)Z4 d<=n/32 zh d)y.aO YA-=op Zg;}swap(ai,qv zq ab q=qt ZP n,h zg i Ym i zw z=er Za ZI;q.a[az?YD i:i]=cM[z&511];h=z>>9;}q.qL Zl q.c!=aI Zk.dc||q.c>bl zi qi aP Ze Yd Za YC x||x>n||aP Wh zi ZO:Xt)XN Zu}qt=q;qZ zr zG}qy find(z3 zd ap:{128,1024,4096})zd r zg r<2 zh r){ze aj||zl Yi)J;bp(qn,ap,r,ap==128?am.c:B zq}}qf jP{qN qf dI ZL jf(ZF p,I*qE,I*a3,X qn,ab&res){qB I Q=11;I n0=p zo,q zy l[Q]Yj a[Q]Xm o[Q]XO b8 XO aB XO dt Ze[Q]zV U bY[Q],h4 zt{qN qf eZ zN zk n0 xd{a4 Xx iv Xx bT Za zg
zM=i Z4 j<=n0 Zr aG[Ys[p Xv]][Ys[p Xy]])target Za[bT Za++]=j;}zd i=n0;i Ym i)++aK,cX(i)zN zk n0 xd ze a4 Za)iv[a4 Za]=i Zo zk n0 xd zO a4 Za zP q==Q zi zM ZZ j;j=iv Zd YO Ys[p Xy];o[q][l[q]+1]=o[q][l[q]]+Xl o;a[q][l[q]++]=y;}q++zC I first XO es Xm qP Ze Xd<n0;k z1{ze k)b8 Zg=b8 Wn+(p Zg!=p Wn zZ zK k&&b8 Zg!=b8 Wn)first[b8 Zg]=k;aB[b8 Zg]=k;zu Ys[p Zg];es Zc zg qP XI n0 ZJ qs(es Zc<n0&&!cl[es Zc].cu(x))es Zc++Yk(qP Zc>=0&&!cl[qP Zc].cu(x))qP Zc--;}ze q<2 Yn m=b8[n0-1],D zy gb[Q][Q];XQ{bY Xx h4 zK h4>(~U(0))/(XA zZ zi h4*=XA Z4 zJ<i Zs gb Xn=D,D+=(XA zZ*(XX zZ Zo k:p)ZO zg y<XA;y z1 ze ck[Ys Zg][Xp Zf])dt[Ys Zg]Xx y Z4}qa ll f9=Z3 60 Zi xa D)*(m zZ>1300000||m>12||xa n0 zZ*D>4500000 Yn qY[Q],qM zg XQ qY Xx qM,qM+=XA Z4 XK d((m zZ*D),f((m zZ*D),as(m*qM*q),mu(as zo)Zy ih XD qd c9 Zx(I b,Z2 s,I j){J((b*qM+qY Za+s)*q+j zq ZA cc Zx(I k,Z2 s,I j,I t YO Xp[s];Zt x=V Zf ZL fail=dt Zf Zd>t||zn{s+t,es Zf,first[b8 Zg]})>zj{s+t+n0-XA-XX,qP Zf,k});J 4000000000LL*fail+xa o Za[s]+qE Zg+(q-1)*o Zd Zh)*x.p+xa a3 Zg)*x.o;}zN b zg b<m;b z1{I v=aB Zm;I gp=a3 Ya-a3[v+1],go=qE[v+1]-qE Ya;XQ{ll x Zn z zt z<=XA;z z1{Zt u=V[Xp[z-1]];x+=xa gp)*u.o-xa go)*u.p Z9 q Zr i!=j)as[c9(b,i,z,j)]=-x zC}I bB=m?20:0 Zo it zg it<=bB;it z1{fill(d zs d Y3 f9);fill(f zs f Y3 f9);fill(mu zs mu Y3 f9)Zo zp<q xd zJ<i;j++zw w=XX z9 h=gb Xn;d[h+D*m+XA*w+XX]=f ZI zg
zd b=m;b Z8 b--)zd s=XA;s Z8 s--)Wl*b+s*w+t,k=aB Zm Zy&v=d[r]Zi b<m)v=d[r+D]+as[X2]+as[c9(b,j,t,i)]zK s<XA)v zW v,d[r+w]+cc(k Yv,t))Zi t<XX)v zW v,d[r+1]+Y5 Yc it<bB)zd b zg b<m;b z1 ZR<=XA;s z1 zd t zg t<=XX;t z1{I r=h+D*b+s*w+t,k=aB Zm,u=X2,v=c9(b,j,t,i xc s<XA)f[r+w]zW f[r+w],f[r]+cc(k Yv,t))Zi t<XX)f[r+1]zW f[r+1],f[r]+Y5)Zy z=f[r]+as Zj+as Ya;f[r+D]zW f[r+D],z);z+=d[r+D]-d ZI;mu Zj zW mu Zj,z);mu Ya zW mu Ya,z Yc zT}zd b=m ZJ b Z8 b--zw dq=aB Zm Z4 XK u(qM),cL((q zZ*(dq zZ,f9),ig(cL);XQ ZR<=XA;s z1{zJ<q Zr j!=i)u[qY Za+s]-=as[X2];}I W=dq Z4 cL Zk=ig[q*W]zg zR<q;k z1 ZO zg y<=dq;y++zw a=k*W+y,z=(q-k)*W+y zK cL ZY!=f9)ZR<=zj l Zg,dq-y);s z1 cL[a+W+s]zW cL[a+W+s],cL ZY+u[qY Zg+s]xc ig Yz!=f9)ZR<=zj l[q-1-k],dq-y);s z1 ig[z-W+s]zW ig[z-W+s],ig Yz+u[qY[q-1-k]+s]zq ih Zm=ih Wk+cL[q*W+dq]zK it==bB)Z;XQ ZR<=XA;s z1{ll h=f9 Zo v zg v+s<=dq;v z1 ze cL[i*W+v]!=f9&&ig[(i zZ*W+dq-s-v]!=f9)h zW h,cL[i*W+v]+ig[(i zZ*W+dq-s-v]xc h==f9)Z Zy ip=h+u[qY Za+s]-cL[q*W+dq]Z9 q Zr i!=j)ip+=mu[X2]Z9 q Zr i!=j){I k=X2 Zy z=(ip/q-mu Zg)/(m zZ;as Zg+=z zK abs(as Zg)>(Z3 45)zi}}}}XK().swap(f);XK().swap(d);XK jS((n0 zZ*D)zN zp<q xd zJ<i Zs{I w=XX z9 h=gb Xn zN k=n0 ZJ k Z8 k--zw b=b8 Zg,j9=aB Zm==k&&b<m;
zd s=XA;s Z8 s--)Wl*k+s*w+t ZA get Zx ZB{J jS[D*(k zZ+h+x*w+y]+(j9?as[c9(b,i,x,j)]+as[c9(b,j,y,i)]:0LL zq Zy z=get(s,t)Zi k==s+t+n0-XA-XX)z+=4000000000000LL Zi s<XA&&cl Zg.cu(Xp[s])&&dt[Xp[s]]Zd<=t)z zW z,get(s z9 t)+cc(k Yv,t))Zi t<XX&&cl Zg.cu(XS Zh)&&dt[XS Zh]Za<=s)z zW z,get(s,t zZ+Y5);jS[r]=z Xe zT}ql b6{ll aJ;U key;I qW,aY;};Zw b6>cb={{0,0,0,-1}};I ht zW n0+2,19);zB index(ZV ht);X5 ll,I>>ca={{0,0}};I e4 zg qs(!ca z2){pop_heap(ca zs ca zD)ZA[f,g]=ca YB zr ca Wf Zl cb[g].qW<0)Z;cb[g].qW=~cb[g].qW YC(++e4&255)&&zT b6 qt=cb[g];I x[Q],k zy jc zg XQ x Xx Yx key/bY Za%(XA zZ,k+=x Za,jc+=o Za[x Za]zK k==n0){res=am Yk(k)res.a[p[--k]]=~cb[g].qW,g=cb[g].aY;zG}XQ ze x Za<XA){I y=Xp[x Za]YC cl Zg.cu(y))Z ZL ok Zu zJ<q Zr x Zd<dt Zf Zd)ok=Y;zO ok)Z;U key=Yx key+bY XE I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yk(XZ&&cb[XZ].key!=key)h=(h zZ&((ZV ht)-1)Zy g5=Yx aJ+xa jc+qE Zg)*Xl p+xa a3 Zg)*Xl o YC XZ zP cb zo>=200000){J Y;}XZ=cb zo;cb zX{Z3 60,key,0,0}zq I id=XZ;Zt u=cb[id]zK u.qW<0||u.aJ<=g5)Z;u={g5,key,y,g};I z0=k+1==n0?m:b8 Wq,h0=D*(k zZ Zy i9=g5*(q-1)+ih[z0]zh x Za Zo z zt z<q;z z1 zJ<z Zs i9+=jS[h0+gb Yz Zd+x Yz*(XX zZ+x Zd]Ym x Za Zi ca zo>=450000 zi ca.qF(-i9,id);push_heap(ca zs ca zD zq}J Y;}ll aw,fg;I jd,fq ZL kb(ZF p,X qn zw m=p zo zK m<=1)zG
I qC Xm qE Xm a3 Xm lo Xm hi XP bO all;YQ)qC[Ys Za]=i Zo i:p)all zY Ys Za);U qT zy random=37499816439ULL Z9 m zQ{zu Ys X3,l=Xw,r=Xr;aD Zc zV ZO:Xt)ze YU(y))aD Zc zY y);qA l z7 l,qC Zf zZ Zo y:XL)zO YU(y))r zW r,qC Zf-1);lo XI l;hi XI r zN t zg t<m zh t)ze l<=p Zh&&p Zh<=r)cl Zh zY x)YF<<13 YF>>7 YF<<17;b4 XI random;qT^=random;}I o zy w zg YQ)zO YU(Ys Za))w+=V[Ys Za].p ZP 1,t zg i zf zF zu Ys Za Zi YU(x)){qE Zh=o;a3[t++]=w;}qA o+=XH,w-=XM;}ab q zK jf(p,qE,a3,qn,q))goto gG;{bO kB Ze={}zN z:p YO Ys Yz zN h:p){zu Ys ZI Zi y==x||hi Zc>hi Zf||ck Xs||ck Zf Zc)Z ZL ok=qq Zo a:Xl suc)ze YU(a)&&!aG Zc ZY&&lo ZY<=hi Zc){ok=Y;qr;}zO ok)Z;I a=Xl o-XH,b=XM-Xl p Zy d=xa Xl o)*XM-xa XH)*Xl p zK a<0||b<0 zP d<=0||m>96)Z Zo t zt t<=n&&d>=0 zh t)ze t!=x&&t!=y zw hF=YU(t)?lo Zh:qC Zh,cf=YU(t)?hi Zh:qC Zh Zi cf>zn lo Zc,lo Zf)&&hF<hi Zc)d+=zj 0LL,xa a)*V Zh.p+xa b)*V Zh.o zq}ze d>0||(d==0&&x<y))kB Zf zY x Yc zT}ql gZ{bO ao;U h;I bw Zy val;};Zw gZ>a,b;Zw qj>trace Y8 I eD[ZV 17];I qx XP a.assign(1,gZ{all,qT,0,0});trace z6 zd t zg t<m zh t){qx Zh=trace zo zK qx Zh>12000000 zi zb(eD,0,qJ eD);b z6 zJ<(I)a zo zQ{zO(++aw&63)&&zT Zt u=XS;bO aR Zo z zg z<8 zh z){U f=u Y9.a Yz&cl Zh.a Yz Yk(f YO z YZ(f);f&=f ZJ zO u Y9.aW(aD Zf))aR zY y zq}zd z zg z<8 zh z){U f=aR.a Yz Yk(f){
I y=z YZ(f);f&=f-1 zK aR.aW(kB Zf))Z zh fg Zy qh=u.val+xa u.bw+qE Zh)*Xl p+xa a3 Zh)*Xl o;bO ao=u Y9;ao.hL(y);U h=u.h^b4 Zf;I id=h&131071 Yk(eD[id]){Zt v=b[eD[id]-1]zK h==v.h&&!memcmp(&v Y9,&ao,qJ ao)z4 id=(id zZ&131071;}zO eD[id]zP b zo==65536 zi b zX{ao,h,u.bw+Xl o,Z3 61});eD[id]=b zo;trace zX 0 zq I k=eD[id]-1 zK qh<b Zg.val)b Zg.val=qh,trace[qx Zh+k]=(j<<9)|y zC}ze b z2 zi a.swap(b zq q=am Zo i=m-1,k zg i Z8--zF qj h=trace[qx Za+k];q.a X4=h&511;k=h>>9 zC gG:q.qL zr I aP Ze Yd Za Z0 aP Wh zi ZO:Xt)XN zt}ze q.c<am.c){qt=q;qZ(zq zG}qy gN(z3 Zw Zw I>>bm(1);YQ)bm Zk zX i)Yk(!bm z2 YH<qn){qd p=qO(bm YB());bm Wf zr I m=p zo,a zy b zy ac zg ZS m ZW zw lo=n,hi zg zM ZZ j<m zQ{Zt v=V[Ys X3];lo zW lo,v.l);hi z7 hi,v.r)Zi i&&lo<=p Xv)qr zK j+1<m&&hi>=p Wp)Z;I d zW j+1-i,m-Z5+i xc d>ac)ac=d,a=i,b=j+1 Xe ac){bm.qF(p X7 a,p X7 b);p.erase(p X7 a,p X7 b);bm zX qO(p)ZN{++jd Z9 m zQ cl Zd zV fq+=kb(p,qn zq}}}qf jR{I c2 zg qi aH ZB{J Xr<Xl l||(aG Zc&ck Zf).any(zq qy gN(){zU){c2+=erase_if(XL,[&](I y){J aH(x,y zq);erase_if(Xt,[&](I y){J aH(y,x zq zq}}qf SP{ql aQ{I O,P;zB v;};I kg,kj,fS,h3 ZL qE(qa aQ&a,qa aQ&b){J xa a.P)*b.O>xa b.P)*a.O;}Zw Zw I>>cn(ZU ao,qi hI){Zw Zw I>>z Yk(ao.any()){size_t x=ao._Find_first zr ao.qG(x);z.qF(1,x);Zt v=z YB zr for(size_t i zg i<v zo zS
I u=v Za ZA qz=ck Zj|aG Zj;qz=(hI?qz:~qz)&ao;ao^=qz Yu(size_t y=qz._Find_first zr y<N;y=qz._Find_next(y))v zX y);}}J z;}

qi ji(ZF v,Zw aQ>&out,z3 I n=v zo zK n>14 Yn aV=ZV n;zB O(aV),P(aV),iw(aV),kI(aV);XK val(aV);I qz XD ZS n ZW)zJ<n zQ ze ck[v Za][v Zd])qz Za|=ZV j Zo m zt m<aV zh m YP zm m),r=m^(ZV j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;iw[m]=iw[r]|qz Zd;}zd f4=aV ZJ f4;){ze zT I aM Zn m=f4;m;m=(m-1)&f4)zO(iw[m]&f4&~m)){zO aM||xa P[m])*O[aM]>xa P[aM])*O[m]||(xa P[m])*O[aM]==xa P[aM])*O[m]&&zE(qj)m)<zE(qj)aM)))aM=m;}zO aM zi zd m zt m<=aM zh m)ze(m&~aM)==0){ll w=Z3 62;I bh=-1 Zo x=m;x;x&=x-1 YP zm x xc qz Zd&m)Z;I q=m^(ZV j)Zy z=val[q]+xa V[v Zd].o)*P[q]zK z<w){w=z;bh=j zC val[m]=w;kI[m]=bh;}aQ a{O[aM],P[aM],{}}Zo m=aM;m;YP kI[m]zK j<0 zi a.v zX v Zd);m^=ZV j;}out zX qO(a));f4^=aM;}++h3;zG}qi bp(ZF eN,Zw aQ>&out,z3 ze zT++fS zK eN zo==1){zu eN Zk;out zX{XH,XM,{x}});zG}ZU qz zN x:eN)qz zY x)ZA z=cn(qz,qq)ZL cy=z zo>1;zO cy){z=cn(qz,Y xc z zo==1)J ji(eN,out,qn)We(z zs z Y3[](ZF a,ZF b){J aG[a.front()][b.front()];})zh kj;}qA++kg Yu(Zp v:z){Zw aQ>p YC bp(v,p,qn)zi for(Zt j:p){out zX qO(j))Yk(!cy&&out zo>=2&&qE(out YB(),out[out zo-2])){aQ b=qO(out YB());out Wf zr Zt a=out YB zr a.O+=b.O;a.P+=b.P;a.v YN(a.v Y3 b.v zs b.v zD);}}}ze cy)stable_sort(out zs out Y3 qE);zG}

I eR zy eT zy d5 zy eS zg X fQ zg qi d6(ab&q,z3++eR;X t0=zl;I qC Xm cnt Xm rem XD ab t{}Zo zk n;i++YO q.Xp zK y<1||y>n zi qC Zf ZZ}X9 x z1{cnt XI I(Xt zo)zh rem[Xr];}zd t0 zt t0<=n;t0 z1{ze(t0&31)==1&&zT I L=t0,b zg qs(L<n&&(b+=rem[L])<L-t0 zZ++L;I bh zg xb<=n Zr cnt Zd==0&&XF l<=t0&&t0<=XF r&&XF r<=L&&(!bh||qC Zd<qC[bh]))bh=j;zO bh zi t.a[t0]=bh;cnt[bh]=ZJ--rem[V[bh].r]Xc V[bh].suc)--cnt Zf;}I at XD YQ YO t.Xp zK at Zf||i<Xl l||i>Xl r zi zd v:Xl aO)zO at Ya zi at Zf ZZ}t.qL()zh eT;fQ+=zl-t0;eS+=equal(t.YV t.a YX q.a zZ zK t.c>B zi++d5;q=t;zG}

qi kd(ab&q,z3 zB z(n);iota(z zs z Y3 1);Zw aQ>cY;zO bp(z,cY,qn)Yn p zy at XD for(Zp b:cY)zd x:b.v){at XI++p;q.a[p]=x;}ze p!=n zi zU zP at Zc<Xw||at Zc>Xr)J d6(q,qn)Xc XL)ze at Zc>=at Zf zi}q.qL zr zG}qy d9(zP n<20)J;ab z zK kd(z,zl+.028)&&z.c<=B){qt=z;qZ(zq}}

I main(){read zr am.c=Z3 62;construct(0. xc n>1){ZS 65536 ZW)hU Xx log((i+.5)/65536.);ZS 8&&(!aj||i<2)ZW)construct(f5()*.25 xc!aj)SP::d9 zr zO aj){ed::gn zr construct(0.,qq);zO aj){qt=am;hj(b1*.8 zq zO aj)iH::aC(b1*.81 xc!aj)jP::gN(b1*.26);zO aj)jM::find(b1*.68 zq qt=am;qG zr zO aj)e9(zl,b1,qq)Zi aj YH+.002<b1){jR::gN zr Yw jb(Q+n*85000.);X fr=.09;fD zr X aX=zl;e9(aX,aX+(b1-aX)*fr,Y);gl(b1);bn::fX(zq}zx res=aj?(VAULT_ARM==2?bs::dQ(ac):ac):am;

YQ)printf("%d%c",res.Xp," \n"[i==n]zq
