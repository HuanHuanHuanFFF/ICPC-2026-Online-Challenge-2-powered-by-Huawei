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
#define Za for(
#define Zb if(
#define Zc zk(
#define Zd );}
#define Ze __builtin_ctz(
#define Zf min(
#define Zg ;}}
#define Zh ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp
#define Zi ze(
#define Zj +1]
#define Zk ){X
#define Zl )zo
#define Zm zq(
#define Zn =[&](
#define Zo .set(
#define Zp __builtin_popcount(
#define Zq )ql;
#define Zr -1]
#define Zs ;qm(
#define Zt zP){
#define Zu zu(
#define Zv af=(aS-qu)/(qs-qu
#define Zw Y qs){
#define Zx +1)
#define Zy ));
#define Zz >=qs)
#define ZA ll(
#define ZB ++]=
#define ZC zn>=qs
#define ZD zf k){
#define ZE max(
#define ZF [b]
#define ZG ;}qy
#define ZH ){++
#define ZI .qj()
#define ZJ ;ll
#define ZK +1,
#define ZL )z9
#define ZM zd l
#define ZN ;};
#define ZO .a[
#define ZP -1)
#define ZQ ){J
#define ZR zm zO
#define ZS ]-pp[
#define ZT ]-po[
#define ZU l zc
#define ZV .ce(
#define ZW ){zw
#define ZX zm;
#define ZY zK<q;i++)
#define ZZ bitset<N>
#define Z0 a zl
#define Z1 [p[
#define Z2 X k=
#define Z3 =read zs
#define Z4 =qn;
#define Z5 <-xa S/2)
#define Z6 ++)
#define Z7 )*(pp
#define Z8 X y
#define Z9 d.bo zz zg
#define Ya [h]
#define Yb -1;
#define Yc aO z3=W z3[zy[i
#define Yd zg=
#define Ye .qh(
#define Yf +1;
#define Yg <<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0
#define Yh ;qe
#define Yi zT)
#define Yj zK<
#define Yk fill(
#define Yl .emplace_back(
#define Ym &&zn
#define Yn X u=
#define Yo =1;
#define Yp zc;
#define Yq qd<
#define Yr [r]
#define Ys zd p
#define Yt zd o
#define Yu Za X
#define Yv ){Zb
#define Yw ;Zb
#define Yx beta*ZE-250000,Zf 0,qO))-dT*dc+ez*jitter zs Zb aH>=0)h-=xa hw[aH]*aa Zc aw&&h>qS-bx)h
#define Yy zL<=n/8 Yi Za Z2 1;k<256 ZD zj j*8+Ze k);table zl zz=table zl[k&(k ZP]+(i<=n?op zc:
#define Yz )Zc
#define YA Za zL<
#define YB ;Za
#define YC ()Zi zL zb j)aO[zy zl]=W[zy zl][zy[j Zj];}aS=zn Zc aS Zz J;Zv Zd
#define YD Zb!
#define YE Zi X
#define YF Za Yj
#define YG ;}Zb
#define YH Zc!
#define YI Zd}
#define YJ t Zk h Zm 3,(t ZP/5);qG(a,a+h,a+t,greater<X>
#define YK [a ZO
#define YL Zd qy
#define YM xd<bM zc ZD zp target zc zz Zc bj zl==aN ZL
#define YN ZA X(op zz))*X(a>>32)-ZA X(a))*X(op zz>>32)
#define YO s=ZU;s>=0;s--)Za zH l zl;t>=0;t--Zk r=h+D*
#define YP k,i,s,j,t Zy Zb t<l zl
#define YQ Za Z8 zh y
#define YR bi zc ZV j)){bi zc Zo j);gh zl[cnt zl ZB
#define YS zg||ZM>i||z7<i
#define YT Zd Zb
#define YU Z1 a Zj]
#define YV Zj]
#define YW Zi zL
#define YX ZN qk
#define YY cE(b,i,s,j
#define YZ >=0;
#define Y0 )Zb
#define Y1 sort(
#define Y2 d9()&
#define Y3 Zk y=
#define Y4 Z6 Zb
#define Y5 D>0?
#define Y6 1LL<<
#define Y7 1<<
#define Y8 *64+qt(
#define Y9 make_unique<array<array<iZ,2>,N
#define Xa (a,
#define Xb u.b=u.
#define Xc qb xc&
#define Xd out,
#define Xe k Zr
#define Xf for zR
#define Xg aC Zm aC,
#define Xh Zl X
#define Xi Z1 a]]
#define Xj Yq ll>
#define Xk X a,X b,X
#define Xl zm ZX
#define Xm ze zJ
#define Xn zE a,
#define Xo qy Zb
#define Xp qr=ae;qJ zs
#define Xq load(
#define Xr ix zl
#define Xs [k Zj
#define Xt Zi zj
#define Xu ZC Zl
#define Xv Yk aD+l,aD+
#define Xw V zl.
#define Xx J out
#define Xy +w Zr
#define Xz ||aE-aN>=250000){aS=zn;aN=aE
#define XA {};
#define XB be<Z>(ad,ad+t,ad+u);qy Za Yn
#define XC [z]
#define XD Y p0 Zu e0,e1),p1 Zu e2,e3);
#define XE ;random^=random
#define XF *aa
#define XG ){qe
#define XH zp 1;j<
#define XI qr.
#define XJ n ZK 0)
#define XK length(
#define XL dU[l Zr
#define XM am ZO p
#define XN <=qs zf
#define XO ,0,
#define XP zr,X j
#define XQ zh ll
#define XR zd suc
#define XS zc zY
#define XT zD}
#define XU swap(
#define XV s zh s<=
#define XW qg qw
#define XX qb X
#define XY n+1-
#define XZ index Ya
#define X0 delta zg
#define X1 construct(
#define X2 bO>0?
#define X3 b5 zg
#define X4 all ZV
#define X5 [m Zj
#define X6 [aD]
#define X7 ZK z*4);memmove(p+a+z ZK p
#define X8 ZA po
#define X9 X x,Z8
#define Wa U(1)<<
#define Wb .resize(
#define Wc .clear
#define Wd *p=zy
#define We )&&
#define Wf zc[
#define Wg +=100.*(exp(ah)-exp(a7))/
#define Wh zh X
#define Wi zc]
#define Wj qo X
#define Wk qg X
#define Wl bW::
#define Wm [l]
#define Wn ;qf
#define Wo .val
#define Wp .an
#define Wq &255]+table[b
#line 16 "CF2291A-TideConvoy.cpp"
#define J return
#define X int
#define Y double
#define Z false
#define qa continue
#define qb const
#define qc namespace
#define qd vector
#define qe auto
#define qf bool
#define qg inline
#define qh push_back
#define qi count
#define qj value
#define qk struct
#define ql break
#define qm while
#define qn true
#define qo constexpr
#define qp next
#define qq unsigned
#define qr cur
#define qs end
#define qt __builtin_ctzll
#define qu start
#define qv size
#define qw void
#define qx begin
#define qy else
#define qz mask
#define qA include
#define qB rank
#define qC before
#define qD span
#define qE static
#define qF last
#define qG nth_element
#define qH high
#define qI release
#define qJ reset
#define qK sizeof
#define qL prev
#define qM assess
#define qN first
#define qO weak
#define qP base
#define qQ hash
#define qR retain
#define qS second
#define qT using
#define qU left
#define qV good
#define qW memcpy
#define qX move
#define qY right
#define qZ clamp
#define za memset
#define zb <=n;++
#define zc [i]
#define zd V[x].
#define ze ;for
#define zf ;++
#define zg [x]
#define zh =0;
#define zi X i=1;i
#define zj X i=
#define zk ;if
#define zl [j]
#define zm [N]
#define zn cpu()
#define zo J Z;
#define zp X j=
#define zq =min
#define zr X i
#define zs ();
#define zt out.
#define zu =max
#define zv .qv()
#define zw X x=
#define zx [y]
#define zy qr.a
#define zz [k]
#define zA .000002*
#define zB .qx(),
#define zC [t]
#define zD J qn;
#define zE qb ac&
#define zF =0,
#define zG [i-1]
#define zH X t=
#define zI .qs()
#define zJ (zi zb i)
#define zK zr zh i
#define zL X j zh j
#define zM .a zc
#define zN V zx.
#define zO zm,
#define zP zf i
#define zQ =0 ze
#define zR (zw 1;x zb x)
#define zS (zH 1;t zb t)
#define zT zf j
#define zU zc zl
#define zV .empty()
#define zW (zp 1;j zb j)
#define zX +1.e-13
#define zY [u]
#define zZ zm={}
#define z1 V zc.
#define z2 qb qe&
#define z3 [zy zc]
#define z4 [j-1]
#define z5 zg zx
#define z6 [0]
#define z7 zd r
#define z8 zc=
#define z9 qa;
#define xa ab::
#define xb X y:zd aZ
#define xc qd<X>
#define xd X k zh k
#define xe for zJ
#define xf (zK zb i)
#line 16 "short.cpp"
qT qc std;qT ll=long long;Wj N=508;Y bS=4.52;qg Y zn{J clock()*(1./CLOCKS_PER_SEC Zd qc hS{char eQ[Y7 16];zw 0,y zh Wk qp(Yv x>=y){x zh y=(X)fread(eQ,1,qK eQ,stdin Yz!y)J 0;}J eQ[x++];}ll read(qf f=Z Zk c=qp zs qm(c<=32&&c)c=qp zs ll a zh qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qp zs}Zb f Zk k=1000;a*=k Zc c=='.'){c=qp zs qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp zs}}}J a Zg uint64_t dK=14536031621304249141ULL;qg uint32_t d9(){dK^=dK<<7;dK^=dK>>9;J(uint32_t)dK;}Wk aU(X n ZQ X((uint64_t(d9())*n)>>32 Zd qg Y fE(ZQ(d9()+.5)*0x1p-32;}qk aJ{X g,e ZN qg aJ operator+(aJ a,aJ b ZQ{a.g+b.g,a.e+b.e};}qg aJ operator-(aJ a,aJ b ZQ{a.g-b.g,a.e-b.e};}qk eE{X l,r,o,p;xc aZ,suc ZN X n,m ZJ B,dM;Y bq;eE V ZX X Q;aJ E Xl X bZ zO nt;ZZ b5 zO aL ZX X dl ZX qk ac{X a zZ ZJ c Wh g zF e zh qw qM(){c=dM;g=Q;e XQ o zQ zJ{zw a Yp c+=o*Ys;o+=Yt;aJ s=E[a zG]zg;g+=s.g;e+=s.e Zg Y qj()qb{J(g==0&&n>1?-60.:log((Y)ZE g,1)))-c*bq-zA e Zg qr,ae,am;Y ah=-1e60 Wn aj=Z;qw read(){qT hS::read;n Z3 ll L Z3 B Z3 bq=1./B;xe{Q+=read(1);eE&h=V Yp h.o Z3 h.p Z3 dM+=L*h.p+read()*h.o;}xe for zW E zU.g=read(1);xe for zW E zU.e=read(1);m Z3 Za zi<=m zP Zk u=read(),v Z3 V zY.suc Ye v);V[v].aZ Ye u Zd X cnt ZX xe{z1 l Z3 z1 r=read(Yz!(cnt z8(X)z1 aZ zv))bZ[nt ZB i;}YF n Zt zw bZ Yp ZM Zu ZM,1+(X)X3.qi(Zy Za Z8:XR){zN l Zu zN l,ZM Zx;b5 zx|=X3;b5 zx Yd qn YH--cnt zx)bZ[nt ZB y Zg
Za zj n Yb i YZ--i ZW bZ Yp z7 Zm z7,n-(X)aL zg.qi(Zy Za xb){zN r Zm zN r,z7 ZP;aL zx|=aL zg;aL zx zg Z4}++dl[z7]Zg qw qR(Yv XI c<am.c)am=qr Zc XI c<=B){Y v=qr ZI Zc v>ah){aj Z4 ae=qr;ah=v Zg}qc dN{qk hK{X u,d8 ZJ e8 YX Cut{Yq hK>c3[N+2];X fh[N+2],cE[N+2],q[N+2];qE Wj S zF T=N;qw c2(X9,ll aC){c3 zg Ye{y,X(c3 zx zv),aC});c3 zx Ye{x,X(c3 zg zv)-1,0}Zd qf bfs(){za(fh XO qK fh);fh z6 Yo q z6 Wh h zF t=1 Zs h<t ZW q[h++]YB qe&a:c3 zg Y0 a.e8>0&&!fh[a.u])fh[a.u]=fh zg ZK q[t ZB a.u;}J fh[T];}ll push(X x,ll aC Yv x==T)J aC YE&k=cE zg;k<(X)c3 zg zv ZD hK&a=c3 zg zz Zc a.e8>0&&fh[a.u]==fh zg Zx{ll z=push(a.u,Zf aC,a.e8)Yz z>0){a.e8-=z;c3[a.u][a.d8].e8+=z;J z Zg}fh zg zh J 0;}qw fx(){qm(bfs()){za(cE XO qK cE)Zs push(S,Y6 60)>0){}}}};Cut gC;X dd zO c0;Y pr ZX qw fz(Xc s){ll O zF P=0 zf c0;Yu x:s)O+=Yt,P+=Ys,dd Yd c0,gC.c3 zg Wc(Yz s zv>1){gC.c3 z6 Wc zs gC.c3 zm Wc()YE x:s){ll z=Ys*O-Yt*P Yw z>0)gC.c2(0,x,z);Xo z<0)gC.c2(x,N,-z)Zi xb Y0 dd zx==c0)gC.c2(x,y,Y6 58 Zd gC.fx zs xc a,b YE x:s)(gC.fh zg?a:b)Ye x)Yw!a zV&&!b zV){fz(a);fz(b);J Zg Y f=5.*P/(O+5.*P)YE x:s)pr Yd f;}qw fV(){xc all(n);iota(all zB all zI,1);fz(all YI qf jE(X l,X r,Y qs Zk k=r-l+1 Zc k<2||k>20 Xh id zZ,pr[21]={},ok[21]=XA X a[21]YB Yj k Zt zw zy[l+i];a z8 x;id Yd Y7 i;}YF k Zt zw a zc Zi xb)pr zc|=id zx YW<k Yi Zb l+j>=ZM&&l+j<=z7)ok zl|=Y7 i;}
XX L=Y7 k;qo ll gA=Y6 61;qE ll f[Y7 20];qE X f7[Y7 20];qE qq char ct[Y7 20];Yk f ZK f+L,gA);f z6 zh f7 z6 zQ(X s zh s<L-1 zf s Y0 f[s]!=gA Yv(s&8191)==0 Ym>qs Xh v=ok[Zp s)]&~s Zs v){zp Ze v);v&=v-1 Zc pr zl&~s ZL zH s|(Y7 j);eE&h=V[Z0]ZJ g=f[s]+ZA f7[s])*h.p Zc g<f zC){f zC=g;f7 zC=f7[s]+h.o;ct zC=j Zg}Zb f[L Zr==gA Xh z=L-1 Xt r;i>=l;--i){zp ct XC;z^=Y7 j;zy z8 Z0;}XT qw gK(Y qs Zk hm zF l=1 Zi zi<=n Ym<qs Zt hm Zu hm,V z3.r)Yw hm==i){jE(l,i,qs);l=i+1 Zg XI qM zs qR zs}qc bQ{qT Bits=ZZ;qT U=uint64_t;qk Lot{U free[8]{},aM Wh qp zO qL zO qH zF a3 zF qB zh qw open(){qp z6=1 ze zS{qp zC=t Yf qL zC=t Yb X q=t>>6;free[q]|=Wa(t&63);aM|=Wa q;}qL[n Zj=n;}qw put(X x Zk q=x>>6;U aA=free[q]&(~U(0)<<(x&63)Yz!aA){U qz=aM&(~U(0)<<(q Zx Yz!qz){qH=n Yf J;}q=qt(qz);aA=free[q];}zp q Y8 aA);free[q]^=aA&-aA YH free[q])aM^=Wa q;qH Zu qH,j Yz j<=a3){--qB Zc j==a3)a3=qL zl;}qp[qL zl]=qp zl;qL[qp zl]=qL zl;}X qu(X d Yv d<=0)J 1 Zs qB<d)++qB,a3=qp[a3]Zs qB>d)--qB,a3=qL[a3];J a3+1 Zg;Bits bF(XX*ff,X k Yv k<1||k>n)J XA X l=1,r=XY k;Bits ip,aZ,dH YB Yj k Zt zw ff zc Zc ip zg||aZ zg)J XA l Zu l,ZM-i);r Zm r,z7-i Yz l>r)J XA ip Zo x);aZ|=X3;dH|=aL zg;}aZ&=~ip;dH&=~ip Zc(aZ&dH).any())J XA X bp zm{},link zm XA xe YD ip zc Yv aZ zc)l Zu l,z1 l Zx Zc dH zc)r Zm r,z1 r-k);X d=aZ zc?1:z1 r;link z8 bp[d];bp[d]=i YG l>r)J XA Lot p;p.open zs X m zF delta zm{}YE b Yo b zb b){
Za zp bp ZF;j;j=link zl){p.put(dH zl?n+1:Xw l)zf m;}X h=b-k+1 YH m||p.qH<h ZL
#line 77 "short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
Za zH 1,v zh t<=r zf t){v+=delta zC YH v&&t>=l)ans Zo t Zd J ans Zg qc hP{Wj K=20;qT U=qq;X qU zO qY zO cX ZR di zm[K],dk zm[K],aB zO c7 zm ZJ au,eM,jb;X width Wn gk(Zw xe{YD(i&31)Ym>qs Zl qe bF=bQ::bF(&i,1 Yz bF.none()Xh a=1,b=n Zs!bF[a])++a Zs!bF ZF)--b;qU z8 a;qY z8 b;}Yk dl,dl+XJ Xm{z1 l=qU Yp z1 r=qY zc zf dl[qY Wi;}XT ll eg[K][2][1024];qg ll at(X s,X c,X j ZQ cX[di[s][c]][di[s]zl];}qf aP(Zw width Wh id zZ,qP zZ,used zh Yk aB,aB+XJ;Yk c7,c7+XJ ze zS{Xf Zb ZM==t Zk h=Ze~U(used)Yz h==K){width=K Yf zo}width Zu width,h Zx;id Yd h;used|=Y7 h Zi zp t;j<=z7 Yi di zl Ya=x;c7[z7]|=Y7 h;}aB zC=used;used^=c7 zC YG zn>qs||!width Zl ll lower=dM Xm Za XH i zT Zk u=z1 o*Xw p,v=Xw o*z1 p;X ae=(aL zU||z1 r<=Xw l)?u:(aL zl zc||Xw r<=z1 l)?v:Zf u,v);lower+=ae;cX zU Zu 0,u-ae);cX zl zc Zu 0,v-ae YT lower>B Zl XX qv=Y7 width,aA=width/2,lo=Y7 aA,hi=qv>>aA;X cy[K Zj={},bl zF c5 zh xc key(qv)YW<qv Yi key zl=cy[Zp j)]++ze zS{c5+=Zp c7 zC);qP zC=bl;bl+=cy[t-c5]YG zn>qs Zl qo ll gA=Y6 61;Yq qq char>dV(bl);Xj al[]={Xj(qv,gA),Xj(qv,gA)};xc aM[2];al z6 z6=lower;aM z6 Ye 0)ze zS{Zb zn>qs Xh a=(t ZP&1,b=1-a;aM ZF Wc zs ll constant[K]YE h zh h<width zf h Y0 aB zC>>h&1 ZW di zC Ya,q zh Za xb Y0 zN r>=t)q|=Y7 id zx;dk zC Ya=q ZJ z zQ zW Zb Xw r>=t)z+=cX zg zl;
constant Ya=z Zi XH lo Yi eg Ya z6 zl=eg Ya z6[j&(j ZP]+at(t,h,Ze j Zy Za XH hi Yi eg Ya[1]zl=eg Ya[1][j&(j ZP]+at(t,h,aA+Ze j)Zd Yu s:aM[a]Yv!(++au&8191)Ym>qs Zl ll qj=al[a][s];al[a][s]=gA;X ai=aB zC&~s,cV=ai&c7 zC Zc cV Yv cV&(cV ZP ZL ai=cV;}qm(ai Zk h=Ze ai);ai&=ai-1 Zc dk zC Ya&~s ZL X qp=(s|(Y7 h))&~c7 zC zf eM ZJ v=qj+constant Ya-eg Ya z6[s&(lo ZP]-eg Ya[1][s>>aA]Zc v>B ZH jb;z9}Zb v>=al ZF[qp]ZL Zb al ZF[qp]==gA)aM ZF Ye qp);al ZF[qp]=v;dV[qP zC+key[qp]]=h Zg Zb aM ZF zV Zl}ac q=qr;X s zQ(zj n;i;--i Zk h=dV[qP zc+key[s]];q zM=di zc Ya;s=(s|c7 zc)^(Y7 h Zd q.qM(Yz s||q.c!=al[n&1]z6||q.c>B Xh qB zZ;xe{zw q zM YH x||x>n||qB YS Zl Za xb)YD qB zx Zl qB Yd i;}qr=q;qR zs XT qw aF(Zw YD gk(qs))J;qr=am;gK(qs Yz!aj)aP(qs YI Y ba ZX qw X1 Y cA,qf iso=Z Zk cnt zO rem zZ;Y iY zm ZJ O zO P zm Xt n Yb i YZ--i ZW bZ Yp O Yd Yt;P Yd Ys;cnt Yd zd aZ.qv zs qe&s=XR Yw s zv>1)Y1 s zB s zI,[&](XP ZQ O zc*P zl<O zl*P Yp})YB Z8:s Y0 zN aZ zv==1&&O zg*P zx>O zx*P zg){O zg+=O zx;P zg+=P zx;}ba Yd iY Yd 5.*P zg/(O zg+5.*P zg)+cA*(fE()-.5 Yz iso)iY Yd dN::pr zg+cA*(fE()-.5);rem Yd dl zg;}for zS{X aq=t,q zh qm(aq<n&&(q+=rem[aq])<aq-t Zx++aq;Y key=-1.e80;X x zh for zW YD cnt zl&&Xw l<=t&&Xw r<=aq&&iY zl>key){x=j;key=iY zl;}
#line 118 "short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
X ix zO po zO pp zO bA zO bb ZX X sl zO sr ZX aJ cS ZX X gL ZX Wk le(X x Zk v=bA zg Zc v)J v;v=ZM Zi xb)v Zu v,ix zx Zx;J bA Yd v;}Wk ri(X x Zk v=bb zg Zc v)J v;v=z7 Zi Z8:XR)v Zm v,ix zx ZP;J bb Yd v;}XW bE(X l,X r,qf qJ=Z Zk*a=zy Xt l;i<=r Zt zw a Yp eE&h=V zg;ix Yd i;po z8 po zG+h.o;pp z8 pp zG+h.p;sl z8 i-h.l;sr z8 h.r-i;cS zG=E[a zG]zg Yw!qJ){Yu u:h.aZ)bb zY zQ(X u:h.suc)bA zY zh}}cS Yr=E[a Yr][a[r YV;}qw qJ(){za(bA XO qK bA);za(bb XO qK bb);bE(1,n,qn Zd qg qf shift(X b,X c,X d Yv!d)zD X*z=d>0?sr:sl;X h=abs(d)YB zp b Yf j<=c Yi Zb z zl<h Zl XT qg qf jR(Xk d Yv b==a Zx J ri(zy ZF)>=d Xt b;i>a;--i Yv sr zc<d-b Zl Yu j:V z3.suc Y0 Xr>b&&Xr<=d Zl}XT qg qf d8(X a,X c,X d Yv c+1==d)J le(zy[d])<=a+1 Xt c Yf i<=d Zt Zb sl zc<c-a Zl Yu j:V z3.aZ Y0 Xr>a&&Xr<=c Zl}XT qk cK{X a,b,c,d ZJ dc;aJ dx;qg qf ok()qb{Zb b==c Yv b-a<=d-c)J jR Xa b,d We shift(c,d,a-b);J d8 Xa c,d We shift Xa b,d-c Zd J jR Xa b,d We d8 Xa c,d We shift(b,c,d-c-(b-a)Zd XW g8(Zk Wd Zc b==c){dx=E Xi Z1 b YV+E[p ZF]Z1 d YV+E Z1 d]]YU-cS[a]-cS ZF-cS[d];dc=Zh ZF YL{dx=E Xi Z1 c YV+E Z1 d]]Z1 b YV+E Z1 c]]YU+E[p ZF]Z1 d YV-cS[a]-cS ZF-cS[c]-cS[d];dc=Zh ZF)+X8[d ZT c]Z7[c]-pp ZF)-X8[c]-po ZF Z7[d ZS c]YI XW apply(Zk Wd;zw b-a,y=c-b,z=d-c;
YD y Yv x<=z){qW(gL,p+a ZK x*4);memmove(p+a ZK p+b ZK z*4);qW(p+a+z ZK gL,x*4 YL{qW(gL,p+b X7+a ZK x*4);qW(p+a ZK gL,z*4 YI Xo x==z){Za zi<=x zP)XU p[a+i],p[c+i]YL{qW(gL,p+a ZK x*4);qW(gL+x,p+c X7+b ZK y*4);qW(p+a ZK gL+x,z*4);qW(p+c+z-x ZK gL,x*4 Zd XI g+=dx.g;XI e+=dx.e;XI c+=dc Zc y&&x==z Zk u=po ZF,v=pp ZF;bE(a ZK b);u=po ZF-u;v=pp ZF-v Zi Z2 b Yf k<=c ZD po zz+=u;pp zz+=v;}bE(c ZK d YL bE(a ZK d YI;Y aa Yo X gl zO hE Xl qw ij(Y as){Y s zF s2 Wh qi zh xe{qe h Zn X j ZQ E zU.g-as*zA E zU.e ZN X t zh for zW Zb i!=j&&!b5 zU&&z1 l+1<=Xw r&&Xw l<=z1 r Zx{Zb aL zU&&(aL zc&b5 zl).any()ZL hE Wf t ZB j;s+=h(j);s2+=h(j)*h(j)zf qi;}Y1 hE zc,hE zc+t,[&](X9 ZQ h(x)>h(y Zd);gl z8 t YG qi)aa Zu 50.,sqrt(ZE 0.,s2/qi-(s/qi)*(s/qi)))Zd Wk c6(X h){zH Y2 7 Yw t<2)J h Zc t<5)J Zf h,12 Yz t==5)J Zf h,4);J 1+aU(h Zd Wk XK ZQ 1+Ze(Y2 0x3fff)|0x4000 Zd qg qf gi(cK&u,X f1){zj 1+aU(n),x=zy zc Zc f1<4){qf jc=Y2 1;X h=jc?ri(x)-i:i-le(x Yz h<1 Zl zp 1+aU(c6(h)Yz jc){u.a=i Yb Xb c=i;u.d=i+j ZG{u.a=i-j Yb Xb c=i Yb u.d=i YG f1>=2&&j>1 Yv jc)u.c=u.d Yb qy Xb a+1 Zg Xo f1<8 Yv i==n Zl zp i+1+aU(c6(n-i Zy u.a=i Yb u.d=j Yw f1<6 Yv Y2 1)u.c=u.b Zm i+XK)-1,j ZP;qy Xb c Zu i,j-XK)YL{X l=XK),r=(Y2 1)?l:XK Yz l+r>j-i+1 Zl Xb a+l;u.c=u.d-r Zg qy{Z2 gl zg YH k Xh v=hE zg[aU(Zf k,8+aU(48)))];zp ix[v]Zc i+1==j Zl
zH XK Yz i+1<j Yv Y2 1){u.a=i;Xb c=j Yb u.d Zm n,j+t-1 YL{u.a Zu 0,i-t);Xb c=i;u.d=j-1 Zg qy{u.a=j Yb u.d=i;Xb c=(Y2 1)?Zf i-1,j+t ZP:ZE j,i-t YI XT ll iN zF ih zF fO zh Y hd[65536];qw eG(Y qu,Y ax,qf al Yv!(ax>qu))J;Y dX=al?2.5e8:aa*.65;Y fC=al?4e4:aa*.038 YE h2 zh zf h2){Y f=(zn-qu)/(ax-qu Yz!(f<1.)Zq Y T=dX*pow(fC/dX,f)Zi xd<4096 ZD cK v zf iN YH gi(v,aU(al?8:12))||!v.ok())qa zf ih;v.g8(Yz!al&&XI c+v.dc>B ZL Y eW=al?-Y(v.dc):v.dx.g-ZE XI g,1000)*(zA v.dx.e+v.dc*bq)Yw eW<0&&eW<T*hd[Y2 65535]ZL v.apply()zf fO;qR(Yz al&&aj)J Zg}alignas(64)X W ZR aO ZX Y as;qc hU{X lo zO hi zO k0 zO delta zm zm ZJ y0 Xl qw Xq){Za zw 1;x<=n;x++Zk a zF b XQ z zQ(zi<=n;i Y4 i!=x Zk c=z1 o*Ys,d=Yt*z1 p Yw X3 zc||z1 r<=ZM ZH a ZG YD aL zg zc&&z7>z1 l){X0[b ZB c-d;z+=ZE 0,d-c YI k0 Yd a;lo zg Zu a,ZM ZP;hi zg Zm a+b,z7 ZP;Y1 X0,X0+b);y0 zg[a]=z;Yu t zh t<b;t Z6 y0 zg[a+t Zj=y0 zg[a+t]+X0 zC Zg ll i9(X9 Zk a Zu lo zg,lo zx ZP,b Zm hi zg,hi zx ZP Zc a>b)J Y6 55 Zs a<b){zH(a+b)/2 Yw X0[t-k0 zg]+delta zx[t+1-k0 zx]<0)a=t Yf qy b=t;}X d=aL z5||z7<=zN l?0:ZE 0,Yt*zN p-zN o*Ys);J max<ll>(d,y0 zg[a]+y0 zx[a Zj-d YI X wk Xl qw ie(){as Zu XI g,1);X u zZ,v zZ;qE qf qV Xl Xf Yu t zh t<gl zg zf t)qV zg[hE zg zC]Z4 Yu x zh x zb x)YQ zb y)W z5=E z5.g-lround(zA as*E z5.e);hU::load zs Za zw 1;x<=n;x Z6 YA gl zg;j++Y3 hE zg zl;
wk z5=lround(Zf aa*.47,hU::i9(x,y)*(as*bq*.22)Zy W z5-=wk z5;}Yu it zh it<3 zf it){Xf{X a zO t zQ(Z8 Yo y zb y Y0 qV z5)a[t ZB W z5-v zx Yw YJ(Zy u Yd a Ya Zg Za Z8 Yo y zb y Zk a zO t zh Xf Zb qV z5)a[t ZB W z5-u zg Yw YJ(Zy v zx=a Ya Zg}u z6=-accumulate(v ZK v+XJ/n;v z6=-accumulate(u ZK u+XJ/n YE x zh x zb x)YQ zb y)W z5-=u zg+v zx-wk z5;}alignas(64)float cA[8192];qg Y jitter(){uint32_t u=d9(),j=u&4095 Zc j==4095)j=4096+((u>>12)&4095);J cA zl;}long long eS,ef,imps,aE;X ed[11]zO f3=760,fB=97,jh Yo

qw fe(){Yu h zh h<=10 zf h)Xf ed Ya Yd h==10?n:Zf n,2+X(f3*(.22+h*.17)/x)Zd X dP=1,fP=645,aK zF eI=5;Y eJ=.16,gX=.395 ZJ eH zF eK zF eL zh qk Arm{X floor zO qp zO hD zO ok ZX}fQ,gY;qc bW{X df=7,qD=99,capacity=3;Y bP=.85,cU=.10,dE=0.,aG=.95 ZJ eZ,fs,jm,ja,ga;qk hQ{X qi zF x[3],y[3];X cE(zp 0)qb{J j>=qi?-1:ix[x zl];}X dB(zp 0)qb{J j>=qi?0:ZE 0,-W[x zl][y zl]Zd Y hk()qb{qe v Zn zr ZQ qZ(dB(i)-cU XF,0.,aG XF Zd;J bP*v(0 Zd qf apply(qb cK&q,X&p Zk*a=zy;X r[7],m zF qL=Yb qe key Zn X j ZQ aO[Z0]ZN YF qi zP Zk z=ix[x Wi Zc a[z Zj==y zc ZH jm;r[m ZB z Zc qL<0)qL=z ZG++ja;}qf bg=qL>=0&&key(qL)+dE XF<Zf 0,key(p)Yz bg ZH fs;p=qL;}r[m ZB q.a;r[m ZB q.d;r[m ZB q.a+q.d-q.b Zc q.b!=q.c)r[m ZB q.a+q.d-q.c;qi zQ(Yj m zP Zk z=r zc,v=key(z Yz z==p||v>=-cU XF ZL zp qi Zc j==capacity&&aO[x z4]<=v ZL Zb j==capacity)--j;qy++qi Zs j&&aO[x z4]>v){x zl=x z4;y zl=y z4;--j;}x zl=a XC;y zl=a[z Zj zf eZ;}J bg Zg;}qc ab{Wj S=Y7 23;X aS,iv[2]={51,51},bu[2];Y hw[2]={.30,.08};Wk code(X x ZQ(S/2-x)>>23;}Wk jL(zr ZQ i!=aS;}Wk ii(X&a,X&b,X&c,X&d,X m Zk r=code(m),aB=jL(r Yz!bu[aB])J Yb Zb m==a)a+=r*S;Xo m==b)b+=r*S;Xo m==c)c+=r*S;qy d+=r*S;J aB;}qk hO{X*where,qC YX hL{hO a[512];X used zh qw dd(X&x,X d){a[used ZB{&x,x};x+=d;}qw iR(X b=0){qm(used>b XG[p,v]=a[--used];*p=v Zg qw dH(X&x Yv x<-S/2 Zk r=code(x),k=jL(r);dd(x,r*S);dd(bu zz,-1 YI};}qk eF{X f[3],g[3],hh;Y bx=0.,bw=0.,bN,aC Wn aw;qw cW(qb Wl hQ&wait,qf jI,Z2 0){
hh=wait.qi Zi Yj 3 Zt f z8 wait.cE(i);g zc Zm 250000,wait.dB(i)Zd aw=(Wl df&2 We(Wl qD<0?hh||k<-1-Wl qD:k<Wl qD);bw=jI?Wl bP:0.;bN=Wl cU XF;aC=Wl aG XF;bx=beta*ZE g z6+bw*qZ(g[1]-bN,0.,aC),bw*aC)+.01;}qg Y c2(Xk c,X d,X9,X z,zH 0 Zk qL[2]={},s zQ(Yj hh&&s<2 zP Zk h=f zc Zc h!=a&&h!=b&&h!=c&&h!=d)qL[s ZB g Yp}zp Zf x,y),k Zm z,t),l Zu j,k),m Zm ZE x,y),ZE z,t Zy X hG=qZ(-Zf j,k)XO 250000),jI=qZ(-Zf l,m)XO 250000);X p Zu{jI,Zf qL z6,hG),qL[1]});J beta*(ZE 0,qL z6-hG)+bw*qZ(p-bN,0.,aC)Zd X ad;Y beta,ez,dT;Y ap,qS;cK qX,bm;X qp,aI;XW gD(Y h,Xk c,X d,X nx Yv h>ap){qS=ap;bm=qX;aI=qp;ap=h;qX.a=a;qX.b=b;qX.c=c;qX.d=d;qp=nx ZG{qS=h;bm.a=a;bm.b=b;bm.c=c;bm.d=d;aI=nx Zg template<qf reverse>XW be(Xk d ZH aE;X Wd;zw W Xi Z1 b YV,y=W[p ZF]Z1 d YV,z=W Z1 d]]YU;X qO Zm x,Zf y,z)),aH=-1 Zc qO<-xa S/2 Zk jJ zh aH=xa ii(x,y,z,jJ,qO);qO Zm x,Zf y,z)Yz aH<0||qO Z5 J;}ll dc=Zh ZF Yz XI c+dc>B)J;Y h=x+y+z-aO Xi-aO[p ZF]-aO Z1 d]]-Yx+=c2 Xa b,b,d,x,y,z)Yw h>qS)gD(h,a,b,b,d,qO==x?a:qO==y?d:a+d-b Zd template<qf reverse>XW eX(XP ZH aE;X Wd;zw W[p zG][p zl],y=W[p zl]Z1 i YV;X z=W[p z4][p Wi,t=W[p Wi Z1 j YV;X qO Zm Zf x,y),Zf z,t)),aH=-1 Zc qO Z5{aH=xa ii(x,y,z,t,qO);qO Zm Zf x,y),Zf z,t)Yz aH<0||qO Z5 J;}
ll dc=X8 zl-po zc Z7 zc-pp zG)-X8 zc-po zG Z7 zl-pp zc)+X8 zl-po z4 Z7 z4-pp zc)-X8 z4-po zc Z7 zl-pp z4 Yz XI c+dc>B)J;Y h=x+y+z+t-aO[p zG]-aO[p Wi-aO[p z4]-aO[p zl]-Yx+=c2(i-1,i,j-1,j,x,y,z,t)Yw h>qS)gD(h,i-1,i,j-1,j,qO==x?i-1:qO==y?i:qO==z?j-1:j Zd template<X bO>Wk gy(Arm&f,XX*aq,X iK){qb zw X2 ad:n-ad,qF=n-x;X Wd;X iy zO eO zO cI zO in ZX X gM=n,ha=n,hD=n YB zH 1;t<=qF zf t){zj x+t,j=X2 i:XY i;X a=X2 i:n-i,b=ad;X jC=X2 W[p ZF]YU:W Xi Z1 b YV;X bp=X2 W Xi Z1 b YV:W[p ZF]YU;f.ok zC=jC-(aO Xi/2)>=iK;in zC=bp-(aO Xi/2)>=iK;X qU=X2 sl zl:sr zl,qY=X2 sr zl:sl zl;iy zC=gM Zm gM,qY);f.floor zC=ha Zm ha,qU);X z=qU Zi Z8:(X2 V[p zl].aZ:V[p zl].suc)Zk s=(X2 ix zx:XY ix zx)-x Zc s>0)z Zm z,s ZP;Xo bO<0)hD Zm hD,-s Zd eO zC=z Yw bO<0)f.hD zC Zm hD,ha Zd X bZ zF iI=qF ZK qp=qF ZK qi Wh cd zm Zi zH qF;t>=1;--t){f.qp zC=qp Zc f.ok zC)qp=t;cd zC=iI Zc in zC)iI=t;}f.qp z6=qp Zi zH qF Yb t>=1;--t Yv eO[t Zj<t)cI[bZ ZB t+1 Zs bZ&&eO[cI[bZ Zr]>=t)--bZ;X qs Zm t+Zf iy zC,aq zC),bZ?cI[bZ Zr-1:qF);qi+=qs-t Zc f.ok zC Yv bO>0)Za Yn t Yf u XN u)XB t Yf u XN u)be<qn>(ad-u,ad-t,ad YL{Zb bO>0)Za Yn cd zC;u<=qs;u=cd zY)XB cd zC;u<=qs;u=cd zY)be<qn>(ad-u,ad-t,ad YI J qi;}XW e7(XX*aq Zk iK=X(-aa*(eJ+fE()*(gX-eJ)Zy
++eH ZJ qC=aE;X qi=gy<1>(fQ,aq,iK);qi+=gy<-1>(gY,aq,iK);X aC=n-ad YB zH 1;t<=ad zf t){Xg gY.hD zC)Zs aC&&fQ.floor[aC]<t)--aC YH aC Zq X qs Zm aq zC,aC);qi+=qs Zc gY.ok zC){Za Yn 1;u XN u)be<Z>(ad-t,ad,ad+u YL Za Yn fQ.qp z6;u<=qs;u=fQ.qp zY)be<Z>(ad-t,ad,ad+u Zd aK=(aK*15+qi)/16;eK+=aE-qC;eL+=qi;}qw scan(){qS=ap=-1e100;XX*aq=ed[aU(1000)<jh?10:aU(10)];qb zw ad;X Wd Zc aU(100)<fB){Za zj ZE 1,x);i<=Zf x ZK n)zP Zk l=le(p zc),r=ri(p zc)Zi zp l;j<=r Yi{Zb j<i ZP{Zb ri(p zl)<i ZL eX<qn>(j,i YT j>i Zx{Zb le(p zl)>i ZL eX<Z>(i,j YI}}Zb dP==2||(dP&&aK>=fP&&aU(100)>=eI)){e7(aq);J;}ll ct=aE;X aC=n;Yu b=x Yf b<n zf b){Xg sr ZF Yz!aC Zq X qs Zm b+Zf aC,aq[b-x]),n)Yw le(p[b Zj)>x Zx z9 be<Z>(x,b,b Zx YE d=b+2;d XN d Yv sl[d]<b-x Zq qf bad=Z;Yu j:V Z1 d]].aZ Y0 Xr>x&&Xr<=b){bad Z4 ql YG bad Zq be<Z>(x,b,d YI aC=n;Yu b=x Yb b>0;--b){Xg sl[b Zj Yz!aC Zq X beg Zu b-Zf aC,aq[x-b]),0 Yz ri(p ZF)<x ZL be<qn>(b-1,b,x)YE a=b-2;a>=beg;--a Yv sr[a Zj<x-b Zq qf bad=Z;Yu j:V YU.suc Y0 Xr>b&&Xr<=x){bad Z4 ql YG bad Zq be<qn>Xa b,x YI aC=n;Yu a=x Yb a YZ--a){Xg sr[a Zj)YE j:V YU.suc Y0 Xr>x)Xg Xr-x ZP YH aC Zq X qs Zm n,x+Zf aC,aq[x-a]))YE d=x Yf d XN d Yv sl[d]<x-a Zq be<Z>Xa x,d YI aK=(15*aK+X(aE-ct))/16 Zg;X cp=36,eu=9,dr=6 ZJ eo zF en zF dz Wh bs=3,dJ=100 ZJ iz,iw,hn,rok;template<X D>qf bv(eF&f,qb cK*aF=nullptr){qb zw Y5 f.ad:n-f.ad;X Wd;
qe aB=[](zr ZQ Y5 i:XY i ZN qe node Zn zr ZQ p[aB(i)]ZN qe as Zn XP ZQ Y5 W[p Wi Z1 j YV:W Z1 n-j]]Z1 n-i YV ZN qe rm=[](zr ZQ Y5 sr zc:sl[XY i]ZN qe lm=[](zr ZQ Y5 sl zc:sr[XY i]YX hM{X a,c,v,w;Y key ZN hM dD[10];X qi zh qe bZ Zn X a,X c Yv!rm(a Zx)J Yw Y5 le(p[c Zj)>a+1:ri(p[n-c])<n-a)J;X v=as Xa c),w=as(c,a Yz aF Zk qO Zm v,w)Yw qO>=-xa S/2||xa code(qO)!=xa aS||!xa bu z6)J;qO==v?v+=xa aS*xa S:w+=xa aS*xa S Zc Zf v,w)Z5 J;dD[qi ZB{a,c,v,w,0.};J YG Zf v,w)Z5 J;Y key=v+w-as Xa a)-as(c,c)-f.beta*Zf 0,Zf v,w))*.83+f.ez*jitter zs Zb qi==dr&&key<=dD[qi Zr.key)J;X dW=qi<dr?qi++:qi-1 Zs dW&&dD[dW Zr.key<key){dD[dW]=dD[dW Zr;--dW;}dD[dW]={a,c,v,w,key};}Zc aF ZH iz;X h[]={aF->a,aF->a+aF->d-aF->b,aF->d}YW<3 Yi Za Z2 j Yf k<3 zf k Zk a=Y5 h zl:n-h zz,c=Y5 h zz:n-h zl Zc(bs==3||x==a||x==c We c>=a+2&&c<n)bZ Xa c YI Xo x<n){Yu c=x+2;c<n zf c)bZ(x,c)YE a zh a<x-1 zf a)bZ Xa x Zd X ml zO mr ZX qf fH=Z YE u zh u<qi zf u ZH en Yh[a,c,v,w,ignore]=dD zY;X jt=c-a,hy=a,hi=c YE d=c Yf d<=Zf n,c+cp)zf d Yv lm(d)<jt Zq qf bad=Z Zc d>c Zx Za Z8:(Y5 V[node(d)].aZ:V[node(d)].suc)){zH aB(ix zx Yz t>a&&t<=c){bad Z4 ql Zg Zb bad Zq hi=d YG hi==c ZL ml[c]=mr[c]=n YB zj c Yb i>a;--i){ml zc Zm ml[i Zj,lm(i Zx);mr zc Zm mr[i Zj,rm(i Zx Zd X dC=n;X ox=Y5 po[c ZT a]:po[n-a ZT n-c];X px=Y5 pp[c ZS a]:pp[n-a ZS n-c];Yu b=a Yf b<=Zf c-1,a+cp)zf b){dC Zm dC,rm(b)Yz!dC Zq
Za Z8:(Y5 V[node(b)].suc:V[node(b)].aZ)){zH aB(ix zx Yz t<=c)hy Zu hy,t YT hy>b ZL X qs Zm{hi,b+dC,b+jt+mr ZF})YE d Zu c ZK b+jt-ml ZF);d XN d Yv b==a+1&&d==c Zx z9++dz;hn+=aF!=nullptr;X oy=Y5 po[d]-po ZF:po[n-b ZT n-d];X py=Y5 pp[d]-pp ZF:pp[n-b ZS n-d]ZJ dc=D*(ZA px)*oy-ZA ox)*py Yz XI c+dc>B ZL X m=as(b,d),t=as(d,b);X qO Zm Zf v,w),Zf m,t)Yz qO<-xa S/2 ZL Y z=v+w+m+t-as Xa a)-as(b,b)-as(c,c)-as(d,d)-f.dT*dc-f.beta*ZE-250000,Zf qO,0))+f.ez*jitter zs Zb aF ZH rok;z-=xa hw z6 XF YG f.aw&&z>f.ap-f.bx)z+=Y5 f.c2 Xa b,c,d,v,w,m,t):f.c2(n-d,n-c,n-b,n-a,v,w,m,t Yz z>f.ap){f.bm=f.qX;f.aI=f.qp;f.qS=f.ap;f.ap=z;fH Z4 Zb D>0){f.qX.a=a;f.qX.b=b;f.qX.c=c;f.qX.d=d ZG{f.qX.a=n-d;f.qX.b=n-c;f.qX.c=n-b;f.qX.d=n-a;}X where=qO==v?a:qO==w?a+d-b:qO==m?d:a+d-c;f.qp=Y5 where:n-where Zg}}Zb aF&&fH)++iw;J fH;}qc b2{Y out zO in zO err XQ ge zF ew zh qk i1{X x,y,w;Y qj ZN i1 fk[128];X qi zF h9=2100,qF Wh fq ZR jM Yo Y hH=.039,bj=.1,dB=.25,gI=.03;qw init(){for xf qW(fq zc,W zc,qK W zc Zd qw sample(X k,Y qj ZW zy zz,y=zy Xs;fk[qi ZB{x,y,fq z5,qj};}qw cP(qf eA){Y bn=fk[qi Zr.qj Xt qi Yb i YZ--i XG[x,y,w,qj]=fk zc Zc i+1<qi||!eA){Y jj=(bn-qj)*as;Y c8=(-w+out zg+in zx Yz c8>bj XF){Y e=qZ(jj-c8,-aa,aa)zf ge;err+=abs(e);out Yd qZ((1.-hH*gI)*out zg+hH*e,-dB XF,dB XF);in zx=qZ((1.-hH*gI)*in zx+hH*e,-dB XF,dB XF YI bn Zu bn,qj Zd qi zh}qw sync(Yv ef-qF<h9)J zf ew;qF=ef;X x zO y zm ze xf x z8 X(out zc),y z8 X(in zc);
for xf Za zL zb j)W zU=fq zU-x zc-y zl;X Wd ze xf aO[p Wi=W[p Wi Z1 i YV Zg qc du{Wj gR=4096,hR=gR*4,gT=8192;qT U=uint64_t;qk bI{U a[8]XA qw set(zr){a[i>>6]|=Wa(i&63 Zd qw g6(zr){a[i>>6]&=~(Wa(i&63)Zd qf ce(zr)qb{J(a[i>>6]>>(i&63))&1;}qf aR(qb bI&b)qb{U v zQ(zL<8 Yi v|=Z0&b.Z0;J v!=0 Zg;qk aW{bI an,ay;U aZ[16],qQ;X d,bp,gW Wn dv YX eD{ll dc;Y val;float qB;X qL,ib,k,qp ZN aW GA[gR],GB[gR];eD ci[hR],aM[gR];X cz zm[gR],aB[gT],bk,a5;bI bi zO qI zO je zO b7 ZX X gh ZR cnt ZX U bU zO op zO table[64][256];Y w ZR h1 zO cT,g2,hb=-1.25,fa=-.22,gamma=-.11,iu=-.016 Wn d8;X bt=7,fy zh Y a6 zF f0=89;Y used=0.,jr=.862;X cs=640,cj=120,aq=12,fp Yo Wk rk(X x ZQ d8&&x?XY x:x;}ll hx zF hc zF iB zF gj zF ep zF hz zh Y cY,bo;ac aT;X hA zO gH zO ir zO gg ZX qf ds=Z;Y cm=.285,shift=0.,g0 ZX qw aI(){shift=0.;for zS{zw aT ZO rk(t)],k=rk(ix zg);hA zC=k;gH zz=t;ir zz=hA[t Zr;gg[hA[t Zr]=k;}gg[hA[n]]zQ xf{Y v Zu cT,w Wf gg Wi);g0 z8 v;shift+=cm*(v-h1 zc YI qg Y dA(X k,qb bI&r ZW gg zz;Y a=k==n||r ZV k Zx?h1 zz:cT;Y b=!x||r ZV x)?g0 zz:cT;J a+cm*(b-a Zd Wk gw(qb aW&z,X t,X k ZQ z.gW+z Wp ZV hA zC)-(gH zz<=t Zd qw cW(Zk Wd;aW&ao=GA z6;ao=XA ao.dv Z4 ao.bp zh aM z6={0,0.,0.f XO 0 XO-1};a5 Yo Y q=zA ZE XI g,1);g2 Zu XI g,1)*bq;cT=0.;U x=1399123439 ze xf{qI z8 XA je z8 XA bi z8 XA b7 z8 XA cnt zc zh Yn p[rk(i)];op z8 d8?(U(V zY.o)<<32)+V zY.p:(U(V zY.p)<<32)+V zY.o;x^=x<<13;x^=x>>7;x^=x<<17;bU z8 x YW zb j){
X v=p[rk(j)];X r=d8?E[v]zY.e:E zY[v].e;w zU=(d8?W[v]zY:W zY[v])+lround(zA as*r)-q*r Yw w zU>=aa*hb||j==i Zx b7 zc Zo j Zd h1 z8 w Wf i==n?0:i Zj;cT+=h1 Yp}cT=cT/(n Zx+fa XF;aI()Xm{Yn p[rk(i)];qb eE&h=V zY;je[d8?XY h.l:h.r]Zo i);qI[ZE d8?XY h.r:h.l,i-cj)]Zo i);z2 dk=d8?h.suc:h.aZ Yw dk zV)ao.ay Zo i)YE v:dk){zp rk(ix[v]Yz!YR i Zg ao Wp Zo i);ao.qQ^=bU Yp}aM z6 Wo=shift-dA(0,ao Wp)Zi zH 2;t zb t)Yu q zh q<8 zf q)qI zC ZO q]|=qI[t Zr ZO q];U bl zQ zW{YD(j&31))ao.aZ[j/32]=bl;bl+=op zl;}Za Yy 0 YI qg U qC(qb aW&g,X k){zj k>>5,b=i*4;qq r=qq(g Wp ZO k>>6]>>(i%2*32))&((1u<<(k&31))ZP;J g.aZ zc+table ZF[r Wq Zj[(r>>8)Wq+2][(r>>16)Wq+3][r>>24];}qc gS{Y cm=.41,aC=1.25;float bn Xl qw init(){xe{zw zy[rk(i)],r=d8?XY ZM:z7 ZJ ae zQ(zH n;t>=i;--t Yv t<r&&!bi[t Zj ZV i)){ae+=ZA X(op zc))*X(op[t Zj>>32)-ZA X(op zc>>32))*X(op[t Zj);ae Zu ae,0LL YL ae zh bn zC z8 float(cm*Zf aC XF,g2*ae)YI}qg Y fA(qb aW&g,X t,X qN Yv qN>t)J 0.;Y q=0. Xt qN>>6;i<=(t>>6)Zt U aA=g Wp zM Zc i==t>>6)aA&=~U(0)>>(63-(t&63))Zs aA){q+=bn zC[64*i+qt(aA)];aA&=aA-1 Zg J q Zg qg float iO(Yv bk<=cs)J-1e30f;qG(ci,ci+cs,ci+bk,[](qb eD&a,qb eD&b ZQ a.qB>b.qB;});bk=cs;J ci[cs].qB;}qf optimize(Zw Y a7=ah;cW zs gS::init zs aW*aw=GA,*qp=GB;
for zS{Zb Xu bk zh float dt=-1e30f YE g zh g<a5 zf g Yv!(g&255 We Xu aW&z=aw[g]zf iB;X f zF ak zQ(Yj 8 Zt U aA=z Wp zM YH f&&aA)f=i Y8 aA);U d=aA&je zC zM Zc d Yv ak||(d&(d ZP)){ak=Yb ql;}ak=i Y8 d YI Zb ak<0 ZL Zb t-f>cj Yv ak&&ak!=f ZL ak=f;}Y jf=gS::fA(z,t,f);X d=z.d+z Wp ZV t)Yh c2 Zn X k ZH hx;X nd=d-(k<=t),bd=gw(z,t,k Yz Zf nd,bd)>aq)J;U a=qC(z,k)ZJ eW=YN;Y val=-1e100;X jA=Yb Yu h=z.bp;h YZ h=aM Ya.qp ZH hc;Y r=aM Ya Wo+w[aM Ya.k]zz Zc r>val)val=r,jA=h;}val-=g2*eW Zc z Wp ZV k ZP)val+=(1.-cm)*(cT-h1[Xe);X b=ir zz Zc z Wp ZV b))val+=cm*(cT-g0 ZF Yz t==n)val+=w zz z6-dA(k,z Wp);Y jQ=ds?nd+cm*(bd-nd):Y(Zf nd,bd Zy float ba=val+jf-(k<=t?gS::bn zC zz:0.f)+aa*jQ*(gamma+iu*jQ)Yw fp&&((k==t&&z.dv)||(k==hA zC&&!z.gW)))ba=1e30f Zc ba<dt)J;ci[bk ZB{aM[jA].dc+eW,val,ba,jA,g,k,nd}Zc bk==hR)dt=iO zs}Zc ak Yv z.ay ZV ak We qI zC ZV ak))c2(ak YL{YF 8 Zt U aA=z.ay zM&qI zC zM YH aA)qa Zc hb>-9.){U i7 zh Yu h=z.bp;h YZ h=aM Ya.qp)i7|=b7[aM Ya.k]zM Zc i==f/64)i7|=Wa(f&63);aA&=i7;}qm(aA Zk k=i Y8 aA);aA&=aA Yb c2(k YI}}YD bk Zl iO zs gj+=bk Yw t==n Zq za(aB XO qK aB);a5 zQ(X h zh h<bk zf h XG u=ci Ya;Z2 u.k;cz zC Ya=(u.qL<<9)+k;qb aW&z=aw[u.ib];bI r=z Wp;r.g6(k);U qQ=z.qQ^bU zz;X dW=qQ&(gT ZP Zs aB[dW]XG&a7=qp[aB[dW]Zr Yw a7.qQ==qQ&&!memcmp(&a7 Wp,&r,qK r)Zq dW=(dW Zx&(gT-1 Zd YD aB[dW]){aW&y=qp[a5];aB[dW]=++a5;y=z;y.qQ=qQ;y Wp=r;y.gW=gw(z,t,k);
y.d=u.qp;y.bp=Yb y.dv=!y.d;y.ay.g6(k)Zi Yj cnt zz zP Zk v=gh zz zc YH r.aR(bi[v]))y.ay Zo v Zd Za zj(k>>5)Yf i<=n/32 zP)y.aZ zc-=op zz;}aW&y=qp[aB[dW]Zr;u.qp=y.bp;y.bp=h;u Wo-=dA(k,r);aM Ya=u;}XU aw,qp Zd++ep;cY=-1e90;X at=Yb YF bk zP Y0 ci zc Wo>cY&&XI c+ci zc.dc<=B)cY=ci zc Wo,at=i Zc at<0 Zl ac cJ=qr;cJ ZO rk(n)]=zy[rk(ci[at].k)]YB zj n-1,h=ci[at].qL;i;--i Zk z=cz zc Ya;cJ ZO rk(i)]=zy[rk(z&511)];h=z>>9;}cJ.qM zs Zb cJ ZI>ah+1e-14 ZH hz;ae=cJ;ah=cJ.qj zs bo Wg(Q+100000*(n ZP Zd XT qf ck=Z;qw fR(Y af Yv!ck&&af>=.25){aT=ae;ck=qn Zg qw final(Zw Y qx=zn Yw qx+.004 Zz J;Xp a6=0. YH ck)aT=qr Xm{zw zy Yp a6+=Zf i-le(x),120)+Zf ri(x)-i,120 Zd a6*=.5/n Zc a6>f0)J;Y ax=qx+(qs-qx)*(a6>53?.55:.92);Y g9=sqrt(480./n)*qZ(sqrt((ax-qx)/.49),.25,1.1);X qP=qZ(X(cs*g9),64,1800),dF zh Y et=0. Zi Yj bt Zt Y a=zn,qU=ax-a Yw qU<.004||dF>=3 Zq d8=(i+fy)&1;Xp ds=i>=3;cs=qP Zc i>=2){cs=qZ(X(qP*(.72+fE()*.93)),64,2048);cj=43+aU(137);hb=-.95-.55*fE zs gamma=-.038-.14*fE zs fa=-.095-.215*fE zs iu=-.004-.018*fE zs}Zb et>0 Yv qU<et*74 Zq cs Zm cs,X(Zf 3000.,qU*.82/et))Zd Y dd=ah YH optimize(ax)Zq Y ee=(zn-a)/cs;et=et?.4*et+.6*ee:ee Zc ah>dd+1e-14)dF zh qy++dF;}used+=zn-qx Zg qc hW{Y qj zO hB;Y h3(X t ZQ qZ(.83*qj zC,-.65 XF,.65 XF Zd qw jv(X t,Y qp){Y y Zu 0.,qp)-ZE 0,-W[zy zC][zy[t YV);Y a=qZ(y,-2. XF,2. XF);hB+=.0017*(a-hB);qj zC+=.116*(a-hB-qj zC YI qc av{
X df=1,f2=5;Y dE=.09,ia=.35,gn=.14,hq=.69 ZJ f5,gb,fH,es;qk fM{cK a8,other;X br,qP,qi;Y aH,gW Wn bH;qw reverse(xa hL&dy){dy.iR(qP);X a=a8.a,b=a8.b,c=a8.c,d=a8.d;cK m{a,a+d-c,a+d-b,d XO{}};m.g8 zs m.apply()Zi zr:{a,b,c,d})Yc YV;--b2::qi Zg;}X er=7;Y ic=.275,jl=.067,iT=.94;Y jk=.47,jF=.59,ey=.024,ja=.32;Y fW=1.,jy=.50,iS=1.012,em=2.3,ee=.8;X jd=9,h7=43,fX=40,gm=3;qc eB{Wj K=4;X aX zO bj zO aN,hF zO target ZR bM ZX X q,cw[K]zO qv[K]Wn cL(zr){Za YM YD aX zl){aX zl=i;XT}Za YM bj zl=aN Zc cL(aX zl)){aX zl=i;XT}zo}qf gu(qf){xe{aX z8 hF z8 bM zc zQ(zp i Yf j zb j ZW zy zc,y=zy zl Zc aL z5||z7<=zN l)target Wf bM zc ZB j Zg Za zj n;i;--i ZH aN;cL(i Zd q zQ zJ Zb aX zc)hF[aX Wi=i;qy++q Yw q>K||q<2 Zl q zQ zJ YD aX zc){qv[q]zh Za zp i;j;j=hF zl)cw[q][++qv[q]]=zy zl zf q;}XT}qc hT{qT fK=qq char;qo Y fj=-1e90;Wj aC=80000000;X d[4],x[4]zO ch zO r zO O[4]zO P[4]zO lo[4]zO hi[4]ZX X gv[4][4]zO qu[4]zO cP[4]zO beg zO L zO H ZX X jN ZR bZ ZR aN ZR fu zO qU[4][4]zO qY[4][4]ZX qk jK{X r zF m zF c zh unique_ptr<Y[]>eQ;unique_ptr<X[]>el;unique_ptr<fK[]>trace;qw reserve(Xk t Yv r<a)eQ.qJ(),eQ.qJ(new Y[r=a]Yz m<b)el.qJ(),el.qJ(new X[m=b])Yw c<t)trace.qJ(),trace.qJ(new fK[c=t]YI dQ;Y a ZR b ZR z ZR w ZR co;X hJ,au,iA,used;qg Y c9(zr,X k,Z8){
J co*(ZA O Wf d Wi-O zc zz)*zN p-ZA P Wf d Wi-P zc zz)*zN o Zd qw iC(X d7 Zk id[]={0,1,2,3}YB Yj eB::q zP)YA i Yi Zb eB::qv[id Wi>eB::qv[id zl])XU id zc,id zl)YB Yj 4 Zt d z8 i<eB::q?eB::qv[id Wi:0 Zi Yn 1;u<=d zc zf u Y3 x XS=eB::cw[id Wi zY;ch zx=i;r zx=u;O XS=O Wf u Zr+zN o;P XS=P Wf u Zr+zN p Zg YF 4 Zt Za Yn 1;u<=d zc zf u Y3 x XS;lo XS Zu zN l,lo Wf u Zr Zx;YA 4 Yi gv zU zY=gv zU[u Zr YE p:zN aZ)gv Wf ch[p]]zY Zu gv Wf ch[p]]zY,r[p]Zd hi Wf d Wi=n Zi Yn d Yp u;--u)hi Wf u Zr Zm V[x XS].r,hi XS)Yb}X m zQ zJ{Z8=zy Yp fu zx=i Zc ch zx)beg[++m]=i;}beg X5=n+1 Zi XH 4 zT Zk k zQ(X u zh u<=d zl zf u Yv u>d7)lo zl zY Zu lo zl zY,fu[x zl[u-d7]]Yz u+d7<d zl)hi zl zY Zm hi zl zY,fu[x zl[u+d7 YV ZP Zs k<d z6&&gv z6 zl Xs<=u)++k;qu zl zY=gv zl z6 zY;cP zl zY=k Zg Za zi<4 zP)Za XH 4 Yi Zb i!=j Zk a zF b zQ(X u zh u<=d zc zf u){qm(a<=d zl&&(hi zl[a]<lo XS||a<gv zU zY))++a Zs b<d zl&&lo zl[b Zj<=hi XS&&gv zl Wf b Zj<=u)++b;qU zU zY=a;qY zU zY=b Zg X l zF h zQ(zK<=m Zt qm(h<d z6&&lo z6[h Zj-h-1<=i)++h Zs l<d z6&&hi z6 Wm-l<i)++l;L zc Zu l,beg[ZE 0,i-d7)]-i);H zc Zm h,beg[Zf m,i+d7)Zj-1-i Zd Y g Zu 1,XI g);co=g*bq Yh al Zn X u,X v ZQ E zY[v].g-zA g*E zY[v].e ZN Yu v Yo v zb v){Y qP=al(x[ch[v]][r[v]Zr,v)YE u zh u zb u)w zY[v]=al(u,v)-qP;}Yu u zh u zb u)Za xd<=d z6 ZD a zY zz=w[x z6 zz]zY;b zY zz=w zY[x z6 zz];z zY zz=c9(0,k,u YI
qT D2[[gnu::vector_size(16)]]=Y;qT I2[[gnu::vector_size(16)]]=long long;qg D2 Xq qb Y*p){D2 v;qW(&v,p,16);J v;}qg I2 f9(qb ll*p){I2 v;qW(&v,p,16);J v;}XW store(qw*p,z2 v){qW(p,&v,16 Zd qg D2 mx(D2 x,D2 y ZQ x>y?x:y;}Y aP(X d7,ac&Xd Zw au=iA=used=hJ zh YD eB::gu(Z)||eB::q>4){hJ=2;J fj;}iC(d7);X K=d z6 ZK A=d[1]ZK B=d[2]ZK C=d[3]ZK sz=B*C*K;dQ.reserve(4*sz,A*B*C,Zf aC,A*sz Zy Y*eQ=dQ.eQ.get zs X*el=dQ.el.get zs fK*trace=dQ.trace.get zs za(aN,-1,qK aN);X v[4]={},dq[]={0 XO C,1}YE&u=v[1];u<A zf u)Yu v2=qU[1][2]zY;v2<=qY[1][2]zY zf v2){v[2]=v2;Yu v3 Zu qU[1][3]zY,qU[2][3][v2]),e Zm qY[1][3]zY,qY[2][3][v2]);v3<=e zf v3 Yv!(iA++&1023)Ym Zz{hJ Yo J fj;}v[3]=v3;X h=u+v2+v3;X l=L Ya,p=H Ya,id=v2*C+v3 YB zi<4 Zt zp v Yp l Zu l,ZE qu zU,lo zU-h Zy p Zm p,Zf cP zU,hi zU-h)YT l>p)qa Zc au+p-l+1>aC){hJ=3;J fj;}el[u*B*C+id]=au-l;fK*il=trace+au;au+=p-l+1 ZJ hI ZX za(hI+l XO(p-l Zx*qK(ll Zy Y*gx=eQ+id*K;X qF[]={0,x[1]zY,x[2][v2],x[3][v3]}Zi zi<4 Zt Y*aD=gx+i*sz YH v zc){Xv p ZK fj Yz!h)aD z6 zh z9}zp v2-(i==2),k=v3-(i==3)Yw aN zl zz!=u-(i==1)){Xv p ZK fj);z9}X ll Zu l,jN zl zz),rr Zm p,bZ zl zz)Yw ll>rr){Xv p ZK fj);z9}Xv ll,fj);Yk aD+rr ZK aD+p ZK fj);Z8=qF Yp Y f zh Yu c Yo c<i zf c)f+=c9(c,v[c],y);Y d1=i==1?0:w[qF[1]]zx,d2=i==2?0:w[qF[2]]zx,d3=i==3?0:w[qF[3]]zx;Y*gJ=gx-dq zc*K;X k0=ll Zi;k0<rr;k0+=2 Zk k=k0;
D2 e0=Xq gJ+k)+Xq a zx+k),e1=Xq gJ+sz+k)+d1,e2=Xq gJ+2*sz+k)+d2,e3=Xq gJ+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(aD+k,e+Xq z zx+k)+f);store(hI+k,f9(hI+k)|(t<<(i*2))Zd Za Z2 k0;k<=rr ZD Y e0=gJ zz+a zx zz,e1=gJ[sz+k]+d1,e2=gJ[2*sz+k]+d2,e3=gJ[3*sz+k]+d3;XD zH((p1>p0)Yg Zy aD zz Zu p0,p1)+z zx zz+f;hI zz|=t<<(i*2 YI gx Wm=h?fj:0.;il z6=hI Wm Zi Z2 l Yf k<=p ZD Y e0=gx[Xe,e1=gx[sz+Xe+b[qF[1]]zz,e2=gx[2*sz+Xe+b[qF[2]]zz,e3=gx[3*sz+Xe+b[qF[3]]zz;XD il[k-l]=hI zz|((p1>p0)Yg Zy gx zz Zu p0,p1 Zd++used;aN[v2][v3]=u;jN[v2][v3]=l;bZ[v2][v3]=p Zg Y ae=fj;X h=Yb YF 4 zP Y0 eQ[(i Zx*sz Zr>ae)ae=eQ[(i Zx*sz Zr,h=i Zc h<0){hJ=4;J fj;}YF 4 zP)v z8 d Yp out=qr Zi zH n;t;--t Zk where=el[(v[1]*B+v[2])*C+v[3]]+v z6;
#line 473 "short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
Y g Zu 1,XI g),jx=zt g-XI g-co*(zt c-XI c)-g*zA(zt e-XI e);J jx Zg qc hT{X cj=8,dG,hz,all;Y iF,ea Wn iE(Zk cI[4],c zQ zJ{zw ae zM,j zQ(;j<c zT Zk z=cI zl Zc aL XC zg||V XC.r<=ZM Zq}Zb j==c Yv c==4 Zl cI[c ZB x Zg XT qw fx(Zw Y qu=zn Zc qu+.01>=qs||!iE())J;qr=ae Yw!eB::gu(Z))J;X au=1 Zi Yj eB::q zP)au*=eB::qv zc Yf X d7=au<(qs-qu)*25.e6?n:Zf n,cj);X dF zQ(Yj 20&&dF<2 Ym+.005<qs Zt ac out;Y bo=aP(d7,Xd qs-.003 Yz hJ)ql zf dG;all+=d7==n Yw bo>1.e-8&&zt c<=B&&zt qj()>ah zX){Y a7=ah;qr=out;qR()zf hz;dF zh ea Wg(Q+100000.*(n ZP YL{Zb d7==n Zq d7 Zm n,d7*2)zf dF Zg iF=zn-qu Zg qc bR{qT Bits=ZZ;Y qj(ll c,X g,X r ZQ(g==0&&n>1?-60.:log((Y)ZE 1,g)))-c*bq-zA r;}qf fF(ac&p){Bits used;xe{zw p zM Zc x<1||x>n||used YS||(X3&~used).any()Zl used Zo x Zd J p.c<=B Zg qc b3{Wj M=10,T=Y7 M;qk i2{X a,b,o,p,qu,l,r YX bV{ll c;X g,r,ct YX hX{X ct,v YX hN{X m zF L[M],R[M],bi[M],aQ[M];i2 q[M];aJ bo[M][M]ZJ a4,eh[M][M];X dn,dp,jg[M Zj ZJ O[T],P[T],cc[T],hZ;X bX[M],qz[M Zj ZN X ho,ca,fY,iM,cO,fH,h5;Y aH,dj Wn iD(hN&d,Xn Xc aV,X qD){XX m=d.m=aV zv Zc m<2||m>M Xh a9 zO qB zO fo zZ,d6 zZ;Yk a9,a9+N,ZP YB Yj m Zt zH aV zc Zc t<1||t+qD-1>n||(i&&aV zG+qD>t)Zl zw a.a zC,y=a ZO t+qD Zr;a9 Yd a9 zx=i;d.q z8{x,y,Yt+(qD>1?zN o:0),Ys+(qD>1?zN p:0),t,ZE ZM,zN l-qD Zx,Zf z7,zN r-qD Zx};d.aQ z8 i&&aV zG+qD==t;}for zW{X z=a.Z0;qB XC=j Wn fixed=a9 XC<0;
fo zl=fo z4+(fixed?V XC.o:0);d6 zl=d6 z4+(fixed?V XC.p:0 Zd d.a4=a.c;d.dn=a.g;d.dp=a.e;d.hZ zh Yu x zh x<m zf x XG&u=d.q zg;X l=u.l,r=u.r,jW zh Yu z Yo z zb z Y0 a9 XC<0 Yv b5[u.a]XC||b5[u.b]XC)l Zu l,qB XC Zx Yw aL[u.a]XC||aL[u.b]XC)r Zm r,qB XC-qD YL Zb a9 XC!=x&&(b5[u.a]XC||b5[u.b]XC))jW|=Y7 a9 XC;d.bi Yd jW;d.L Yd l;d.R Yd r;d.hZ+=u.p YB xd<m ZD qb zH aV zz;d.eh zz Yd ZA fo[t Zr)*u.p+ZA d6[n]-d6[t+qD Zr)*u.o;Z9={0,0}Yw!d.aQ zz)Z9=Z9+E YK t Zr][u.a]Yw k+1==m||!d.aQ Xs)Z9=Z9+E[u.b]YK t+qD]]Yw l<=t&&t<=r)d.bX zz|=Y7 x;}d.a4-=d.eh zg zg;d.dn-=d.bo zg zg.g;d.dp-=d.bo zg zg.e Yw d.aQ zg XG e=E[d.q[x Zr.b][u.a];d.dn-=e.g;d.dp-=e.e;}YQ<x zf y)d.a4-=ZA d.q zx.o)*u.p;}d.O z6=d.P z6=d.cc z6 zh XX gP=(Y7 m)Yb Yu qz Yo qz<=gP zf qz ZW Ze(qq)qz),k=qz^(Y7 x)Yh&u=d.q zg;d.O[qz]=d.O zz+u.o;d.P[qz]=d.P zz+u.p;d.cc[qz]=d.cc zz;Yu v=k;v;v&=v ZP{z2 y=d.q[Ze(qq)v)];d.cc[qz]+=Zf ZA u.o)*y.p,ZA y.o)*u.p YI J d.a4>=0&&d.dn>=0&&d.dp YZ}qf cx(qb bV&a,qb bV&b ZQ a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf c2(Yq bV>&v,bV a,X aC){Za z2 b:v Y0 cx(b,a)ZH cO;zo}size_t n zQ(z2 b:v)YD cx Xa b))v[n ZB b;v Wb n)Yw aC>0&&n>=size_t(aC)XG key=[](qb bV&q)->Y{J.000015*q.g-zA q.r-q.c*bq ZN qe it=min_element(v zB v zI,[&](qe x,qe y ZQ key(x)<key(y Zd)Yw key(*it)>=key(a)ZH h5;zo}*it=v.back zs v.pop_back()zf h5;}XT
qf aP(ac&Xd Xn Xc aV,Y qs,X aC,X qD=2){qb Y qu=zn Zc qs-qu<.003 Zl hN d{}YH iD(d,a,aV,qD))J Z zf ho;XX m=d.m,gP=(Y7 m)Yb Yq Yq bV>>h((Y7 m)*m);Yq hX>aY{{0,-1}};aY.reserve(4096);Y qP=a ZI,ae=qP;X bK zh bV bL{}Yh push Zn X qz,X x,bV q Yv qz==gP){Y cF=bR::qj(q.c,q.g,q.r Yz cF<=ae zX)J;ae=cF;bK=aY.qv zs aY Ye{q.ct,x});bL=q ZG{qe&h6=h[qz*m+x]YH c2(h6,q,aC))J;aY Ye{q.ct,x});q.ct=X(aY zv)Yb h6 Ye q YI ZJ db[M][M Zj=XA YA m Yi{db zl[m]=Y6 55 Zi Z2 m Yb k YZ--k)db zl zz=(d.bX zz&(Y7 j))?Zf d.eh zz zl,db zl Xs):db zl Xs;}qe e5 Zn X qz,X k,Z8,X x,X rem,bV v XG e=Z9 Zc k&&d.aQ zz)e=e+E[d.q zx.b][d.q zg.a];v.c+=d.eh zz zg+d.O[qz]*d.q zg.p;v.g+=e.g;v.r+=e.e ZJ lower=d.cc[rem]+(d.O[qz]+d.q zg.o)*d.P[rem];Yu d0=rem;d0;d0&=d0 ZP{lower+=db[Ze(qq)d0)]Xs Zc v.c+lower>B)J YG v.c+lower<=B ZH iM;push(gP^rem,x,v YI;Yu x zh x<m zf x Y0(d.bX z6&(Y7 x)We!d.bi zg)e5(0 XO 0,x,gP^(Y7 x),{d.a4,d.dn,d.dp,0})Wn fI Z4 Yu qz Yo qz<gP zf qz Yv ZC||aY zv>195000){fI=Z;ql;}X qU=d.bX[Zp(qq)qz)]&~qz,k=Zp(qq)qz Yz!qU ZL++fY YB zj qU;i;i&=i ZP{zw Ze(qq)i Yz d.bi zg&~qz ZL XX rem=gP^(qz|(Y7 x Zy Yu b=qz;b;b&=b-1 Y3 Ze(qq)b)YB qe v:h[qz*m+y])e5(qz,k,y,x,rem,v YI}ca+=fI;aH+=zn-qu Yw!bK Zl out=a YB zj m Yb i YZ--i Yv!bK Zl qb qe z=aY[bK];qb qe q=d.q[z.v];zt a[aV Wi=q.a Zc qD>1)zt a[aV zc Zj=q.b;bK=z.ct;}
zt qM(Yz bK||zt c!=bL.c||zt g!=bL.g||zt e!=bL.r||!bR::fF(out)Zl++fH;dj Zu dj,ae-qP);XT}qc ej{Wj gU=11;qk hK{X to;float ar YX gQ{X n;X a[9];Y v YX dO{xc at;Y ar ZN X h4,ev,e4,g5,f4,fD,fN;Y aH,dj;Y qj(Y G,ll c9,qb aJ&e ZQ e.g-G*(bq*c9+zA e.e Zd Yq dO>g1(Xn X cb,Y ax){qb Y G Zu 1,a.g),ji=cb==0?.88:cb==1?.23:1.41;X P zZ,O zZ YB Z2 1;k zb k ZW a.a zz;P zz=P[Xe+Ys;O zz=O[Xe+Yt;}Yq pair<float,X>>qH;array<Yq hK>,N>c3 Yh bv Zn XP){qb zw a zM,y=a.Z0 ZJ o=O z4,p=P[n]-P zl Yw i<j)o-=Yt;qy p-=Ys ZJ gV=ZA O zG)*Ys+ZA P[n]-P zc)*Yt;J o*Ys+p*Yt-gV ZN xe{YD(i&7)Ym>=ax Zq qb zw a zM;qb qe a7=E[a.a zG]zg+E zg YK i YV;Yq hK>v YB zp ZM;j<=z7 Yi Zb abs(i-j)>1){XX l=a.a z4,r=a ZO j Zj,y=a.Z0;qb qf a0=l&&aL zg Wm,b0=r&&X3 Yr Yw(a0&&V Wm.l==V Wm.r)||(b0&&V Yr.l==V Yr.r)ZL qb qe e=E Wm zg+E zg Yr-a7;Y ar=qj(G,bv(i,j),e)+(1-ji)*G*bq*bv(i,j)-14500.*(a0+b0);ar+=cb==1?45.*Zf 70,abs(i-j)):20.*Zf 25,abs(i-j Zy Zb ar>-45000.)v Ye{j,float(ar)}Zd qe eN=[](qe a,qe b ZQ a.ar>b.ar ZN Zb v zv>gU){qG(v zB v.qx()+gU,v zI,eN);v Wb gU Zd YD v zV){Y1 v zB v zI,eN);qH Yl-v z6.ar,i);c3 z8 qX(v YI X e9 Zm 27,X(qH zv)Yz X(qH zv)>e9)qG(qH zB qH.qx()+e9,qH zI);qH Wb e9);Y1 qH zB qH zI);Yq dO>Xd a7 Yh c2 Zn qb gQ&b,Y cF){xc at(b.a,b.a+b.n);Y1 at zB at zI);cF+=480.*b.n YB qe&u:a7 Y0 u.at==at){u.ar Zu u.ar,cF);J;}a7 Ye{qX(at),cF}Zd Yh cmp=[](qe a,qe b ZQ a.v>b.v ZN
Za qe[_,u]:qH Y0 zn<ax){Yq gQ>aS{{1,{u},0.}},qp;float jz=-95000.f;Yu d Yo d<=7&&!aS zV Ym<ax zf d){qp Wc zs Za z2 b:aS)Za qe[j,ar]:c3[b ZO d Zr]Yv j==u&&d>=3 ZH g5;c2(b,b.v+ar);z9}Zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ar<jz ZL gQ v=b;v ZO d]=j;v.n=d Yf v.v+=ar;qp Ye v)zf e4 YG qp zv>11){qG(qp zB qp.qx()+11,qp zI,cmp);qp Wb 11 Zd aS.XU qp YI qe qB=[](z2 a,z2 b ZQ a.ar>b.ar ZN Y1 a7 zB a7 zI,qB);XX bZ zq<X>(17,a7 zv);f4+=a7.qv zs YF bZ Zt Zb zn>=ax Zq Zb i<8)zt qh(a7 zc)YB zp i Yf j<bZ Yi{xc v;set_union(a7 zc.at zB a7 zc.at zI,a7 zl.at zB a7 zl.at zI,back_inserter(v Zy Zb v zv<5||v zv>b3::M||v==a7 zc.at||v==a7 zl.at ZL qf dup=Z Zi z2 z:out Y0 z.at==v){dup Z4 ql;}YD dup)zt qh({qX(v),.56*(a7 zc.ar+a7 zl.ar)+2500.})Yw zt qv()>=27 Zq}Zb zt qv()>=27 Zq}Y1 zt qx(),zt qs(),qB);Xx;}qf fx(ac&Xd Xn X cb,Zw qb Y qu=zn Zc n<31||qs-qu<.025 Zl++h4 Yh a5=g1 Xa cb,Zf qs-.010,qu+.047)Yz a5 zV)J Z zf ev;ac ae=a Wn qV=Z;X k zh Za qe&[v,r]:a5 Yv zn+.004>=qs||k>=10)ql zf k zf fD;ac p Zc b3::aP(p,a,v,Zf qs,zn+.018),19,1 We p ZI>ae ZI zX){ae=p;qV=qn zf fN Zg aH+=zn-qu Yw!qV Zl out=ae;dj Zu dj,ae ZI-a.qj(Zy XT}qc b4{Wj iW=6;qk cq{zj 0,j zF k zF eU zF eV XQ al zh aJ g XA Y qB=-1e90 YX iZ{cq a[iW];X n zh};X iq,ca,gr,iJ,dI,fl,dj,gB;long long fD,cz,rej;Y bo,aH;qw qA(iZ&b,cq x Zk k Zm b.n,iW ZP Zc b.n==iW&&x.qB<=b.a zz.qB)J Zs k&&x.qB>b ZO Xe.qB)b.a zz=b ZO Xe,--k;
b.a zz=x;b.n Zm iW,b.n+1 Zd aJ qU(Xn XP ZQ E[a.a zG][a.Z0]-E[a.a zG][a zM];}aJ qY(Xn XP,X w ZQ E YK j Xy]YK i+w]]-E YK i Xy]YK i+w]];}cq fT(Xn qb ll*O,qb ll*P,XP,X w){ll q=O[i Xy-O zG,r=O[j Xy-O z4,p=P[i Xy-P zG,s=P[j Xy-P z4 ZJ c9=(r-q)*(P z4-P[i Xy)+(p-s)*(O z4-O[i Xy)+r*p-q*s;aJ e=qU Xa i,j)+qY Xa i,j,w)+qU Xa j,i)+qY Xa j,i,w);J{i,j,w,X(r-q),X(s-p),c9,e};}qf fU(cq a,cq b){Za zr:{a.i,a.j})Yu j:{b.i,b.j}Y0 i<j+b.k&&j<i+a.k)zD zo}pair<ll,aJ>d5(Xn cq x,cq y){ll c=x.al+y.al;aJ e=x.g+y.g;X L[2]={x.i,x.j},R[2]={y.i,y.j}Yh eY Zn X a0,X a1,X b0,X b1 ZQ E YK a1]]YK b1]]-E YK a1]]YK b0]]-E YK a0]]YK b1]]+E YK a0]]YK b0]]ZN Yu p zh p<2 zf p)Yu q zh q<2 zf q){qb zj L[p],j=R[q],sign=(p==q?1:ZP Yw i<j){c+=ZA sign*x.eU)*y.eV Yw i+x.k==j)e=e+eY(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]YL{c+=ZA sign*y.eU)*x.eV Yw j+y.k==i)e=e+eY(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]YI J{c,e};}Y ar(ll t,X g,X r ZQ(g?log(Y(g)):-60.)-t*bq-zA r;}qf fx(ac&Xd Xn Y ax Yv n<24||zn+.009>=ax Zl++iq;qb Y t=zn,gN=t+.70*(ax-t),fi Zu 1,a.g),hH=zA fi,im=fi*bq Yh L=Y9>>(),R=Y9>>zs ll O zm{},P zm XA xe{O z8 O zG+V[a zM].o;P z8 P zG+V[a zM].p;}qe bD Zn aJ e ZQ e.g-hH*e.e ZN Yu w:{7,1,13,3,21,5,34,9}Yv w*2+1>n||zn>=gN ZL X l zO r ZX ZZ d4 zO dk ZX Za zi+w-1 zb i){l z8 1;r z8 n-w Yf YA w zT ZW a ZO i+j];ZU Zu ZU,ZM-j);r zc Zm r zc,z7-j);
d4 zc Zo x);dk zc|=X3 Zg Za zi+w*2 zb i Yv(i&7)==0 Ym>=gN Zq X z=w>=5?1:0 YB zp ZE i+w ZK ZU);j<=r zc Yi{Zb i<l zl||i>r zl||(dk zl&d4 zc).any()ZL++fD;cq q=fT Xa O,P,i,j,w);Y v=bD(q.g)-im*q.al;q.qB=v-bD(qU Xa i,j Zy qA((*L)zc XC,q);q.qB=v-bD(qU Xa j,i Zy qA((*L)zl XC,q);q.qB=v-bD(qY Xa i,j,w Zy qA((*R)[i Xy XC,q);q.qB=v-bD(qY Xa j,i,w Zy qA((*R)[j Xy XC,q YI}Y a7=a ZI,ae=a7 zX Wn fH=Z YB Z2 1;k<n ZD Zb(k&7)==0 Ym+.0007>=ax Zq Za qe&a0:(*R)zz)Za qe&a1:(*L)Xs)YF a0.n zP)YA a1.n Yi{cq x=a0 zM,y=a1.Z0 Yw fU(x,y)ZL++cz Yh[c9,e]=d5 Xa x,y);qb ll c=a.c+c9 Yw c>B ZL qb qf m0=a.c+x.al>B||ar(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a7 zX;qb qf m1=a.c+y.al>B||ar(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a7 zX Yw!m0&&!m1 ZL qb Y v=ar(c,a.g+e.g,a.e+e.e Yz v<=ae ZL ac q=a Yh iH Zn cq z){YF z.k zP)XU q ZO z.i+i],q ZO z.j+i]Zd;iH(x);iH(y);q.qM zs Zb q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c ZH rej;z9}ZZ bj Wn bH Z4 xe{zw q zM Zc ZM>i||z7<i||(X3&~bj).any()){bH=Z;ql;}bj Zo x Zd YD bH ZL XX width Zu x.k,y.k);dj Zu dj,width);gB Zu gB,2*(x.k+y.k Zy dI+=m0&&m1;fl+=a.c+x.al>B||a.c+y.al>B;ae=v;out=q;fH=qn Zg++ca Yw fH ZH gr;bo Zu bo,ae-a7 Zd aH+=zn-t;J fH Zg

qc ek{qf bH(zE a Yv a.c>B Xh x zm{}Xm{zH a zM Zc t<1||t>n||x zC||V zC.l>i||V zC.r<i Zl Yu p:V zC.aZ)YD x[p]Zl x zC Yo}XT}qc bJ{qT I=__int128_t;qT U=__uint128_t;qo I no=-(I(1)<<120);qo U aG=Wa 126;qk i4{I v ZJ dc;short l,qL YX R{qf c5=Z,eR=Z,ex=Z;X cC zF aQ zF jD XQ hs zF iL zF gf zF gq zh I max zF h8 zF dh zh U iV zh ac ae,hG,fG ZN qE i4 d Xl qE X dU ZR up ZR g7 Xl qE I w Xl qE short jU Xl qk K{qb ac*a=nullptr;X qB zm{},po zm{},pp zm{}ZJ c9 zh qf ay=Z Wn Xq zE ao,Y ax){a=&ao;ay=Z YH ao.g Zl c9=ZA 500000)*ao.g;xe{zw ao zM;qB Yd i;po z8 po zG+Yt;pp z8 pp zG+Ys;}Yu x zh x zb x Yv!(x&31)Ym>=ax Zl fill_n(dU zg,XJ YB Z8 zh y zb y){aJ g=E[ao.a zg][ao.a zx];w z5=I(ZA 500000)*g.g-ZA ao.g)*g.e)*B Zg xe Za Z8:V[ao zM].suc)++dU Wf qB zx];Yu l Yo l zb l Zk u=N,f=N YE r Yo r zb r){dU Wm Yr+=XL Yr+dU Wm[r Zr-XL[r Zr Yw r>=l ZW ao ZO r];up Wm Yr=u Zm u,z7-r);g7 Wm Yr=f Zm f,r-ZM YI}ay Z4 XT qg qf ok(X l,X m,X r)qb{J up Wm[m]>=r-m&&g7 X5 Yr>=m-l+1&&dU[m]Yr-XL Yr==dU[m][m]-XL[m];}qg ll al(X l,X m,X r)qb{J X8[r ZT m]Z7[m ZS l Zr)-X8[m ZT l Zr Z7[r ZS m]Zd qE qf greater(I v,ll c,qb i4&x ZQ v>x.v||(v==x.v&&c<x.dc Zd qf iU(X aD,X f,ac&Xd X*cC=nullptr,X*aQ=nullptr)qb{X cB zF t zF c3 zF gF=n+3 Zs aD>0){qb i4&v=d X6[f];X l=v.l Yw l<1||l>aD||v.v==no Zl Zb f==aD){zt a X6=a->a X6 Zc l!=aD Zl}
qy{Zb f<l||f>=aD Xh p=l Zi zp f Yf j<=aD Yi zt a[p ZB a->Z0 Zi zp l;j<=f Yi zt a[p ZB a->Z0 zf cB;c3+=aD+1==gF;gF=l;}f=v.qL;aD=l-1 Zc++t>n Zl}Zb f Zl zt qM(Yz cC)*cC=cB Zc aQ)*aQ=c3;XT qE qw fZ(zE ao,ac&s,X l,X m,X r){s=ao;rotate(s.a+l,s.a+m ZK s.a+r Zx;s.qM zs}R aP(X qD,qf cG,X cB,X hC,Y ax,qf c4=Z,qf cv=Z,qf print=Z){R out;zt ae=zt hG=zt fG=*a YH ay||qD<2||cB<hC||hC<1||zn>=ax)Xx;qD Zm qD,n);Y cM=a->qj(),cH=cM;Yu r zh r zb r)Yu f Zu 0,r-qD Zx;f<=r zf f)d Yr[f]={no XO-1,-1};d z6 z6={0 XO 0,0};U cnt zm XA cnt z6=1 Yh c2 Zn U&qP,U x Yv qP>=aG-x){qP=aG;zt ex=qn ZG qP+=x ZN Yu l Yo l zb l Yv zn>=ax)Xx;X aD=l-1,qF Zm n,l+qD ZP,qU Zu aD?1:0,aD-qD Zx;I i8 zm ZJ cf ZX X par ZX Yu f=l;f<=qF zf f){I v=no ZJ c Wh e6=Yb X bN=cG&&f>l?aD:qU;Yu h=bN;h<=aD zf h Yv d X6 Ya.v==no ZL I z=d X6 Ya.v+I(hC)*(w Ya[f]-w X6 Wm)Yw z>v||(z==v&&d X6 Ya.dc<c)){v=z;c=d X6 Ya.dc;e6=h Zg i8[f]=v;cf[f]=c;par[f]=e6;}d Wm Wm={i8 Wm,cf Wm,short(l),short(par Wm)}Zc c4)c2(cnt Wm,cnt X6);Yu m=l;m<qF zf m Zk OO=po[m ZT aD],PP=pp[m ZS aD];X hi Zm qF,m+up Wm[m]);Yu r=m Yf r<=hi zf r ZH zt hs Zc g7 X5 Yr<m-l+1||dU[m]Yr-XL Yr!=dU[m][m]-XL[m]Zq++zt iL Zc c4)c2(cnt Yr,cG?(l==1?U(1):cnt[l-2]):cnt X6)ZJ dc=X8[r ZT m])*PP-ZA OO Z7[r ZS m]);I eY=w Yr Wm-w[m]X5,im=I(c9)*dc;I v=i8 X5+I(hC)*eY-I(cB)*im ZJ c=cf X5+dc Yw greater(v,c,d Yr[m])){d Yr[m]={v,c,short(l),short(par X5)}zf zt gq;}
Zb cv){I pr=eY+w X6 X5-w X6 Wm Yw r<n)pr+=w[m][r Zj-w Yr[r Zj;I h=I(hC)*pr-I(cB)*im;zt dh Zu zt dh,h)Yw dc<=B-a->c&&pr>im ZH zt gf;X z[6]={a->a X6,a->a Wm,a->a[m],a->a X5,a->a Yr,a->a[r Zj};aJ e=E[z z6][z[3]]+E[z[4]][z[1]]+E[z[2]][z[5]]-E[z z6][z[1]]-E[z[2]][z[3]]-E[z[4]][z[5]]Yw a->g+e.g>0){Y val=log(Y(a->g+e.g))-(a->c+dc)*bq-zA(a->e+e.e)Yw val>cH zX){ac s;fZ(*a,s,l,m,r Yz s.c==a->c+dc&&s.g==a->g+e.g&&s.e==a->e+e.e){cH=val;zt hG=s Zg}}}}}}I mx=no,fw=I(cB-hC)*c9*(B-a->c)ZJ bN Wh arg zh Yu f Zu 1,n-qD Zx;f zb f){z2 v=d[n][f]Zc v.v==no ZL Zb v.v>mx||(v.v==mx&&v.dc<bN)){mx=v.v;bN=v.dc;arg=f YG v.v+fw<=0||a->c+v.dc>B ZL ac q;X fn zF aQ zh YD iU(n,f,q,&fn,&aQ)||q.c!=a->c+v.dc)qa zf zt jD Yw q.g&&q ZI>cM zX){zt ae=q;cM=q.qj zs zt cC=fn;zt aQ=aQ Zg Zb mx==no||!iU(n,arg,zt fG))Xx;zt max=mx;zt h8=mx+fw;zt eR=zt h8<=0;zt c5 Z4 zt iV=cnt[n];Xx Zg;}qc bJ{qk eC{X l,r ZJ c;X g,e YX fL{ac Xd gE,d5;X dL zF ik zF all zF bL zF dZ zF iQ zF ft zF fc XQ au zh Y val=-1e90 ZN qE I eT(zE u,zE a ZQ I(500000)*B*(u.g-a.g)-I(a.g)*(I(500000)*(u.c-a.c)+I(B)*(u.e-a.e)Zd qE XW da(fL&t,zE p Yv p.c<=B&&p.g&&p ZI>t Wo zX){t.out=p;t Wo=p.qj zs}}qf jT(zE ao,zE qV,zE bad,fL&t,Y ax,X bB=16,qf all=Z Yv zn>=ax||qV.c>B Xh cE zm{},qF zF jp zF jo zQ zJ cE[ao zM]=i;Yq eC>q Zi zi<=n+1 Zt Zb i<=n){jp Zu jp,cE[qV zM]);jo Zu jo,cE[bad zM])Yw jp!=i||jo!=i||qV zM!=ao zM||bad zM!=ao zM ZL}
Zb qF+1<i Zk l=qF ZK r=i Yb qf gd=qn Zi zp l;j<=r Yi Zb qV.Z0!=bad.Z0){gd=Z;ql;}YD gd XG jV Zn zE p){ll c Wh o zh aJ z{}Zi zp l;j<=r zT ZW p.Z0;c+=ZA o)*Ys;o+=Yt;z=z+E[p.a z4]zg YG r<n)z=z+E[p ZO r]][p ZO r YV;J pair<ll,aJ>{c,z}ZN qe[gc,gz]=jV(qV)Yh[bc,bz]=jV(bad);q Ye{l,r,bc-gc,bz.g-gz.g,bz.e-gz.e}YI qF=i YG q zV Zl t.dZ Zu t.dZ,X(q zv))zf t.ik Yw X(q zv)>bB){Y1 q zB q zI,[&](z2 x,z2 y XG qB Zn qb eC&z ZQ fabs(B*(Y(z.g)/ZE 1,ao.g)-zA z.e)-z.c)/(1.+fabs(Y(z.c))Zd;J qB(x)<qB(y Zd);q Wb bB Zd Z2 q.qv zs qq qz zF b6 XQ c=qV.c;X g=qV.g,e=qV.e;Y mx=t Wo YB qq i Yo i<(1u<<k)Zt YD(i&2047)Ym>=ax Zq qq bit=Ze i);qz^=1u<<bit;z2 z=q[bit];X he=qz>>bit&1?1:Yb c+=he*z.c;g+=he*z.g;e+=he*z.e zf t.au Yw c>B||g<=0 ZL Y val=log(Y(g))-c*bq-zA e Zc val>mx zX){mx=val;b6=qz Zg Zb b6){ac p=qV Zi xd<X(q zv)zf k Y0 b6>>k&1)copy(bad.a+q zz.l,bad.a+q zz.r ZK p.a+q zz.l);p.qM(Yz p.c<=B&&p ZI>t Wo zX){t.d5=p zf t.bL;da(t,p);XT}zo}fL hY(K&k,Xn X qD,Y ax,X de=6,X bB=16,qf hp=qn,qf jX=Z){fL out;zt out=zt gE=zt d5=a;zt val=a ZI YH k.ay)Xx Yh qN=k.aP(qD,jX,1,1,ax,Z,hp Yz!qN.c5)Xx zf zt dL;zt ft=qN.eR;da(Xd qN.hG);da(Xd qN.ae);zt gE=zt out Yw qN.eR||qN.fG.c<=B||!de)Xx;zt fc Yo Wj D=65536,F=D*16;ac bad=qN.fG,qV=a;X bN zF qH=F ZJ jj=bad.c-qV.c Zc jj<=0)Xx;jT Xa qV,bad,Xd ax,bB);YA de Ym<ax&&qH-bN>1 Yi{I z=eT(bad,a)-eT(qV,a)ZJ jO=bad.c-qV.c Zc jO<=0 Zq
long Y x=(long Y)z*D/(static_cast<long Y>(k.c9)*jO);X m Yw x>=qH ZP m=qH Yb Xo x<=bN Zx m=bN Yf qy m=(X)llround(x);m=qZ(m,bN ZK qH ZP Yw j==0&&m==bN+1&&x<0)m Zm qH-1,bN+32)Yh v=k.aP(qD,jX,D+m,D,ax)Yw!v.c5)ql zf zt dL;zt ft|=v.eR;da(Xd v.ae);ac p=v.fG Yw p.c>B){bN=m;bad=p ZG{qH=m;qV=p;da(Xd p Zd jT Xa qV,bad,Xd ax,bB)zf zt iQ Zc v.eR Zq}Xx Zg

qc bf{X cD zF a2 zh volatile qq gt zh qf go(zE ao,ac&qp,X s,Y aq,X df Yv ao.c>B||!ao.g||zn>=aq Zl bJ::K fg YH fg.Xq ao,aq)Zl qe z=bJ::hY(fg,ao,s,aq,5,15,qn,Z);gt=gt^qq(z.zt c)^qq(z.zt g);qp=z.out;J z.dL&&qp ZI>ao ZI zX&&ek::bH(qp YI

qw fS(Zw Zb zn Zz J;Xp ie zs b2::init zs YF 4096 Zt cA z8-log(-log((i+.5)/4096. Zy cA[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)Zd Y qu=zn,dw=ic XF ze xf Yc YV;X a2 zF bY XQ fb zF jH zF iG zF gd zF aN zh Y aS=qu Zs qn Yv(eS&15)==0 Xz YG aS Zz J;Y Zv);qE qf gO=Z Yw!gO&&af>.38&&n>=39&&qs-aS>.27){gO Z4 ac q Yw ej::fx(q,ae XO Zf qs-.084,aS+.164)We q ZI>ah zX){qr=q;qR zs qJ YC qE qf fm=Z Yw!fm&&af>.60&&n>=31&&qs-aS>.29){fm Z4 ac q Wn got=b4::fx(q,ae,Zf qs-.14,aS+.107 Zy
#ifndef SEAM_BLOCKS_KEEP
Zb got&&q ZI>ah zX){qr=q;qR()zf b4::iJ;qJ zs Za xd zb k)aO[zy zz]=W[zy zz][zy[k YV;}
#endif
aS=zn Zc aS Zz J;Zv Zd

qE qo Y hu[5]={.055,.20,.43,.69,.88};X cD=bf::cD Yw cD<5&&af>hu[cD]&&n>=16&&qs-aS>.13 ZH bf::cD;ac q Yw bf::go(ae,q,cD==4?64:40,Zf aS+.037,qs-.077),0 We qn){qr=q;qR()zf bf::a2;qJ YC du::fR(af Yz du::bt&&af>=du::jr){ac current=qr;Y a7=ah;hT::fx(qs);du::final(qs);qr=ah>a7+1e-12?ae:current;qJ zs for xf Yc YV;du::bt zh aS=zn Zc aS Zz J;Zv Zd eF r XA r.ad=aU(n Zx;X jG=(er&2)?aU(gm):3;YA jG zT Zk d=aU(n Zx Yh w=[](X k ZQ W[zy zz][zy[k YV;}Zc w(d)<w(r.ad))r.ad=d;}++eS;X lo=n,hi Wh b9=(er&2)?jd+aU(h7):4+aU(14);cK aY[64];xa hL dy;copy_n(xa iv,2,xa bu)Yh cQ Zn X e ZW zy[e],y=zy[e Zj;X*p=&W z5;dy.dd(*p,-xa S*(1+xa aS)Zd;Y T=(er&1)?dw:aa*(ic*(1.-af)+.006*af);ac da,hg=qr;Y hf=qr ZI,hl=ah;Y dY=-1e100;X bg zh av::fM ag XA Wl hQ wait{},ea XA qf bG=Z,dR=Z,jS=Z,ei=Z,contains=Z Wn c1=Z,bC=Z Zi xd<b9 ZD r.beta=(k+1==b9)?0.:iT+fE()*(iS-iT);r.ez=aa*jl*(1.-jy*af)*fE zs r.dT=XI g*bq;xa aS=k;r.cW(wait,k+2<b9,k);r.scan zs Zb k&&bs&&aY[Xe.b==aY[Xe.c&&xa bu z6&&aU(100)<dJ XG p=&aY[Xe Yw bs>1){bv<1>(r,p);bv<-1>(r,p YL Zb Y2 1)bv<1>(r,p);qy bv<-1>(r,p YT aU(100)<eu&&((Y2 1)?bv<1>(r):bv<-1>(r)))++eo Zc k)hW::jv(r.ad,r.ap)Yw ag.bH){qT qc av zf f5;Y cN=ag.aH+ZE 0.,r.ap)Wn back=cN+dE XF<ag.gW+hW::h3(ag.br Yz df==2)back=back&&k<=2 Yw df==3)back=back&&af>.42 Zc back ZH gb;ag.reverse(dy);wait=ea;bG=jS;dR=ei;--k;c1 Z4
r.qX=ag.other;r.qp=ag.br;r.ap=ag.gW;r.qS=-1.e100 zf ag.qi;}ag.bH=Z YG r.ap<-1e10 Zq Y qC=XI qj zs X f6=dy.used;xa aS=k;ea=wait;jS=bG;ei=dR;bG|=dR;cK q=r.qX;aY zz=q;q.g8 zs cQ(q.a);cQ(q.b);cQ(q.d Yz q.b!=q.c)cQ(q.c);lo Zm lo,q.a);hi Zu hi,q.d);q.apply()zf ef Yh cZ Zn zr Zk&w=W z3[zy[i YV;dy.dH(w);aO z3=w ZN cZ(q.a);cZ(q.d);cZ(q.a+q.d-q.c Yz q.b!=q.c)cZ(q.a+q.d-q.b);qR zs r.ad=r.qp Yw(Wl df&1 We k+1<b9)dR=wait.apply(q,r.ad);Y val=XI qj zs b2::sample(r.ad,val)Yw val>dY){da=qr;dY=val;bg=k Yf bC=c1;contains=bG Zc c1)++av::fH YG av::df&&ag.qi<av::f2&&r.ap-r.qS<av::hq XF&&k+1<b9){Y aH=(val-qC)*as Zc aH<r.qS-av::gn XF){ag.a8=q;ag.other=r.bm;ag.qP=f6;ag.aH=aH;ag.br=r.aI;ag.gW=r.qS-av::ia*r.ez*3.;ag.bH=qn Zg Zb(ef&63)==0 Xz Zc aS>=qs Zq}Zb er&4){Y dm=(val-hf)*as-Zf 0,W[zy[r.ad]][zy[r.ad YV)Yw(Wl df&4 We k+1<b9)dm+=wait.hk(Yz dm<-(ja XF+em*T We!ag.bH)ql Zg dy.iR(Yz b2::qi)b2::cP(b2::qi>=b9)zf bY Yw bg&&dY>hf+T/as*hd[Y2 65535]){qr=da Zc dY!=hf ZH a2;jH+=bg ZG++gd Yw ah>hl ZH fb Zc contains)++Wl ga Zc bC)++av::es Zg qy{++iG;qr=hg YG(er&1 We bY>=fX){Y target=jk*pow(1.-af,fW)+ey;dw=qZ(dw*exp(ee*(target-Y(a2)/bY)),.004 XF,jF XF);a2=bY zh}Zb(er&8 We qr ZI<ah-24.*T/as){qr=ae;lo zh hi=n YG hi>lo Yv(hi-lo)*12>n)qJ zs qy bE(lo ZK hi)Xt lo;i<=hi zP)Yc YV;}b2::sync zs}}qc i0{qT qc du;X cw zO dS zO eb zO qN ZR ht[gR*8]ZJ cV zO dG,au,eM,iP;
bI by ZX qk hV{ll qj;U qQ;X aT,k;}ai[gR*2];X g4(X t,qb bI&an Zk d=t Yb Za;;Zk b=qN zC[d],cn zQ(Yj 8 zP)cn+=__builtin_popcountll(an zM&by ZF zM);X qi=t-1-(b-eb ZF)+cn Zc qi==eb ZF)J b Zc qi<0||qi>=d)J 0;d=qi Zg qf aP(Y qs,X aC,qf az,ll aG ZH dG;aW*aw=GA,*qp=GB;aW&ao=aw z6;ao=XA X qB zO l zO o zO p zO freq zZ Xm{cw z8 i;o z8 az?z1 p:z1 o;p z8 az?z1 o:z1 p;}Y1 cw ZK cw+n ZK[&](X9 Zk z=o zg*p zx-o zx*p zg;J z?z<0:x<y;})ze xf{cnt zc zh bi z8 XA qI z8 XA by z8 XA}U bl zF cl=479811351 ZJ bN=dM;op z6 zQ zJ{zw cw Yp qB Yd i;dS z8 az?XY ZM:z7;l z8 az?XY z7:ZM;++freq[dS Wi;qI[ZU]Zo i);by[dS Wi Zo i Yz!(i&31))ao.aZ[i/32]=bl;op z8(U(p zg)<<32)+o zg;bN+=ZA X(bl))*p zg;bl+=op Yp cl^=cl<<13;cl^=cl>>7;cl^=cl<<17;bU z8 cl;ao Wp Zo i);ao.qQ^=bU Yp}xe{zw cw Yp cV zc zh Za XH i zT Y3 cw zl Zc dS zc<=l zl||(az?b5 z5:aL z5))cV zc+=o zg*p zx-o zx*p zg;}bN+=cV Yp z2 qL=az?XR:zd aZ Yw qL zV)ao.ay Zo i)Zi Z8:qL){zp qB zx YH YR i Zg freq zc+=freq zG;eb z8 i-freq Yp YA 8 Yi{qI zc.Z0|=qI zG.Z0;by zc.Z0|=by zG.Z0 Zg Zb bN>aG Zl Za zH n;t;--t)Yu d zh d zb d)qN zC[d]=eb zC<=d?t:qN[t Zj[d]YB Yy 0 Zd X qi=1,sz=8 Zs sz<8*aC)sz*=2;aM z6.dc=bN ze zS{Zb ZC Xh cB XQ dt=aG;za(ht XO sz*qK(X Zy qe gG Zn ZH iP;qG(ai,ai+aC,ai+cB,[](qb hV&a,qb hV&b){
J a.qj==b.qj?a.qQ<b.qQ:a.qj<b.qj;});dt=ai[aC].qj;cB=aC;za(ht XO sz*qK(X Zy YA cB zT Zk u=ai zl.qQ&(sz ZP Zs ht zY)u=(u Zx&(sz ZP;ht zY=j+1 Zg YE g zh g<qi zf g Yv!(g&63 We Xu qe&z=aw[g];X b=g4(t,z Wp)zf au Zi Yj 8 Zt U qz=z.ay zM&qI zC zM&by ZF zM Zs qz Zk k=i Y8 qz);qz&=qz-1 zf eM;U a=qC(z,k)ZJ bx=YN-cV zz ZJ v=aM[g].dc+bx Zc v>dt ZL U qQ=z.qQ^bU zz;Yn qQ&(sz ZP Zs ht zY XG&a7=ai[ht zY Zr Zc a7.qQ==qQ){bI x=z Wp,y=aw[a7.aT]Wp;x.g6(k);y.g6(a7.k)Yw!memcmp(&x,&y,qK x)Zq}u=(u Zx&(sz-1 Zd YD ht zY){ht zY=++cB;ai[cB Zr={v,qQ,g,k}ZG Zb v<ai[ht zY Zr.qj)ai[ht zY Zr={v,qQ,g,k}Zc cB==aC*2)gG zs}}}YD cB Zl Zb cB>aC)gG zs qi=cB YW<cB Yi{qe u=ai zl;Z2 u.k;cz zC zl=(u.aT<<9)|k;aM zl.dc=u.qj Yh&y=qp zl;y=aw[u.aT];y.qQ=u.qQ;y Wp.g6(k);y.ay.g6(k)YE d zh d<cnt zz zf d Zk v=gh zz[d]YH y Wp.aR(bi[v]))y.ay Zo v Zd Yu d=(k>>5)Yf d<=n/32 zf d)y.aZ[d]-=op zz;}XU aw,qp Zd ac q=qr Xt n,h zh i;--i Zk z=cz zc Ya;q ZO az?XY i:i]=cw[z&511];h=z>>9;}q.qM(Yz q.c!=aM z6.dc||q.c>aG Zl qf bj zZ Xm{zw q zM YH x||x>n||bj YS)J Z Zi xb)YD bj zx Zl bj zg Z4}qr=q;qR zs XT qw find(Zw Yu aC:{128,1024,4096})Yu r zh r<2 zf r Yv aj||zn Zz J;aP(qs,aC,r,aC==128?am.c:B YI}qc i3{qT qc du Wn io(Xc p,X*qC,X*bT,Y qs,ac&res){Wj Q=11;X n0=p zv,q zF l[Q]={},a[Q]zO o[Q]zZ,cr zZ,aB zZ,dg zm[Q]=XA U bP[Q],hj Yo{qT qc eB Zi zi<=n0;i Z6{aX z8 hF z8 bM zc zh
Za zp i Yf j<=n0;j Y4 aL[XM zG]][XM z4]])target Wf bM zc ZB j;}Za zj n0;i;--i)++aN,cL(i)Zi zi<=n0;i Y4 aX zc)hF[aX Wi=i YB zi<=n0;i Z6 YD aX zc Yv q==Q)J Z Zi zp i;j;j=hF zl Y3 XM z4];o[q][l[q]Zj=o[q][l[q]]+zN o;a[q][l[q]ZB y;}q++Zg X qN zZ,bN zO qH zm Zi xd<n0;k Z6{Zb k)cr zz=cr[Xe+(p zz!=p[Xe Zx Zc k&&cr zz!=cr[Xe)qN[cr zz]=k;aB[cr zz]=k;zw XM zz];bN zg zh qH Yd n0-1 Zs bN zg<n0&&!b7[bN zg]ZV x))bN zg++Zs qH zg>=0&&!b7[qH zg]ZV x))qH zg--YG q<2 Xh m=cr[n0 Zr,D zF iX[Q][Q]YB ZY{bP z8 hj Zc hj>(~U(0))/(ZU Zx Zl hj*=ZU Yf YA i;j Z6 iX zU=D,D+=(ZU Zx*(l zl Zx;Yu k:p)YQ<ZU;y Y4 b5[am.a zz][a zc zx])dg[am.a zz]z8 y Yf}qb ll fJ=Y6 60 Yw ZA D)*(m Zx>1300000||m>12||ZA n0 Zx*D>4500000 Xh qP[Q],qD zh Za ZY qP z8 qD,qD+=ZU Yf Xj d((m Zx*D),f((m Zx*D),al(m*qD*q),mu(al zv)ZJ hv zZ Yh cE Zn X b,zr,X s,X j ZQ((b*qD+qP zc+s)*q+j Zd Yh dq Zn X k,zr,X s,X j,X t Y3 a Wf s]Yh&x=V zx Wn fail=dg zx zl>t||ZE{s+t,bN zx,qN[cr zz]})>Zf{s+t+n0-ZU-l zl,qH zx,k});J 4000000000LL*fail+ZA o Wf s]+qC zz+(q ZP*o zl zC)*x.p+ZA bT zz)*x.o;}YE b zh b<m;b++Zk v=aB ZF;X gp=bT[v]-bT[v Zj,go=qC[v Zj-qC[v]Zi ZY{ll x zQ(X z Yo z<=ZU;z Z6{qe&u=V[a Wf z Zr];x+=ZA gp)*u.o-ZA go)*u.p YW<q;j Y4 i!=j)al[cE(b,i,z,j)]=-x Zg}X bt=m?20:0;Yu it zh it<=bt;it Z6{Yk d zB d zI,fJ);Yk f zB f zI,fJ);Yk mu zB mu zI,fJ);
Za zi<q;i Z6 YA i;j++Zk w=l zl ZK h=iX zU;d[h+D*m+ZU*w+l zl]=f Ya zh Yu b=m;b YZ b--)Yu YO b+s*w+t,k=aB ZF ZJ&v=d Yr Yw b<m)v=d[r+D]+al[YY)]+al[cE(b,j,t,i)]Zc s<ZU)v Zm v,d[r+w]+dq(YP)v Zm v,d[r Zj+dq(k,j,t,i,s)YT it<bt)Yu b zh b<m;b Z6 Yu XV ZU;s Z6 Yu t zh t<=l zl;t++Zk r=h+D*b+s*w+t,k=aB ZF,u=YY),v=cE(b,j,t,i Yz s<ZU)f[r+w]Zm f[r+w],f Yr+dq(YP)f[r Zj Zm f[r Zj,f Yr+dq(k,j,t,i,s Zy ll z=f Yr+al zY+al[v];f[r+D]Zm f[r+D],z);z+=d[r+D]-d Ya;mu zY Zm mu zY,z);mu[v]Zm mu[v],z YT Xu}Yu b=m Yb b YZ b--Zk dC=aB ZF Yf Xj u(qD),cu((q Zx*(dC Zx,fJ),hr(cu)Zi ZY Yu XV ZU;s Z6{YA q;j Y4 j!=i)u[qP zc+s]-=al[YY)];}X W=dC Yf cu z6=hr[q*W]zh Za xd<q;k Z6 YQ<=dC;y++Zk a=k*W+y,z=(q-k)*W+y Zc cu[a]!=fJ)Yu XV Zf l zz,dC-y);s Z6 cu[a+W+s]Zm cu[a+W+s],cu[a]+u[qP zz+s]Yz hr XC!=fJ)Yu XV Zf l[q-1-k],dC-y);s Z6 hr[z-W+s]Zm hr[z-W+s],hr XC+u[qP[q-1-k]+s]Zd hv ZF=hv[b Zj+cu[q*W+dC]Zc it==bt ZL Za ZY Yu XV ZU;s Z6{ll h=fJ;Yu v zh v+s<=dC;v Y4 cu[i*W+v]!=fJ&&hr[(i Zx*W+dC-s-v]!=fJ)h Zm h,cu[i*W+v]+hr[(i Zx*W+dC-s-v]Yz h==fJ ZL ll hB=h+u[qP zc+s]-cu[q*W+dC];YA q;j Y4 i!=j)hB+=mu[YY)]YW<q;j Y4 i!=j Zk k=YY)ZJ z=(hB/q-mu zz)/(m Zx;al zz+=z Zc abs(al zz)>(Y6 45)Zl}}}}
Xj().XU f);Xj().XU d);Xj i6((n0 Zx*D)Zi zi<q;i Z6 YA i;j++Zk w=l zl ZK h=iX zU Zi Z2 n0 Yb k YZ k--Zk b=cr zz,jq=aB ZF==k&&b<m;Yu YO k+s*w+t Yh get Zn X9 ZQ i6[D*(k Zx+h+x*w+y]+(jq?al[cE(b,i,x,j)]+al[cE(b,j,y,i)]:0LL Zd ZJ z=get(s,t)Yw k==s+t+n0-ZU-l zl)z+=4000000000000LL Yw s<ZU&&b7 zz ZV a Wf s]We dg[a Wf s]]zl<=t)z Zm z,get(s ZK t)+dq(YP&&b7 zz ZV Z0 zC We dg[Z0 zC]zc<=s)z Zm z,get(s,t Zx+dq(k,j,t,i,s Zy i6 Yr=z Zg Zb Xu}qk bV{ll aH;U key;X qF,aT ZN Yq bV>aD={{0 XO 0,-1}};X ht Zm n0+2,19);xc index(Y7 ht);Yq pair<ll,X>>cR={{0,0}};X cB zh qm(!cR zV){pop_heap(cR zB cR zI)Yh[f,g]=cR.back zs cR.pop_back(Yz aD[g].qF<0 ZL aD[g].qF=~aD[g].qF YH(++cB&255 We Xu bV qr=aD[g];X x[Q],k zF fi zh Za ZY x z8 XI key/bP zc%(ZU Zx,k+=x zc,fi+=o Wf x Wi Zc k==n0){res=am Zs k)res ZO p[--k]]=~aD[g].qF,g=aD[g].aT;XT Za ZY Zb x zc<ZU Y3 a Wf x Wi YH b7 zz ZV y)ZL qf ok=qn YW<q;j Y4 x zl<dg zx zl)ok=Z Yw!ok ZL U key=XI key+bP Yp X h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Zs XZ&&aD[XZ].key!=key)h=(h Zx&((Y7 ht)ZP ZJ c9=XI aH+ZA fi+qC zz)*zN p+ZA bT zz)*zN o YH XZ Yv aD zv>=200000){zo}XZ=aD.qv zs aD Ye{Y6 60,key XO 0}Zd X id=XZ Yh&u=aD[id]Zc u.qF<0||u.aH<=c9 ZL u={c9,key,y,g};X z0=k+1==n0?m:cr Xs,h0=D*(k Zx ZJ ig=c9*(q ZP+hv[z0]zf x Yp
Yu z Yo z<q;z Z6 YA z;j Z6 ig+=i6[h0+iX XC zl+x XC*(l zl Zx+x zl];--x Yp Zb cR zv>=450000 Zl cR Yl-ig,id);push_heap(cR zB cR zI YI zo}ll au,eM;X cC,c5 Wn js(Xc p,Y qs Zk m=p zv Zc m<=1)zD X qB zO qC zO bT zO lo zO hi ZX bI all Xm qB[am zM]=i YB zr:p)all Zo am zM);U qQ zF random=37499816439ULL YW<m zT ZW XM zl],l=ZM,r=z7;bi Yd{}YB xb Y0 X4 y))bi zg Zo y);qy l Zu l,qB zx Zx YB Z8:XR)YD X4 y))r Zm r,qB zx ZP;lo Yd l;hi Yd r YE t zh t<m zf t Y0 l<=p zC&&p zC<=r)b7 zC Zo x)XE<<13 XE>>7 XE<<17;bU Yd random;qQ^=random;}X o zF w zh xe YD X4 am zM))w+=V[am zM].p Xt 1,t zh i zb i ZW am zM Yw X4 x)){qC zC=o;bT[t ZB w ZG o+=Yt,w-=Ys;}ac q Zc io(p,qC,bT,qs,q))goto f8;{bI jP zZ YE z:p Y3 am ZO z]YE h:p ZW am ZO h]Yw y==x||hi zg>hi zx||b5 z5||b5 zx zg ZL qf ok Z4 Yu a:zN suc Y0 X4 a We!aL zg[a]&&lo[a]<=hi zg){ok=Z;ql;}YD ok ZL X a=zN o-Yt,b=Ys-zN p ZJ d=ZA zN o)*Ys-ZA Yt)*zN p Zc a<0||b<0 Yv d<=0||m>96 ZL Za zH 1;t<=n&&d>=0 zf t Y0 t!=x&&t!=y Zk gZ=X4 t)?lo zC:qB zC,bZ=X4 t)?hi zC:qB zC Yw bZ>ZE lo zg,lo zx We gZ<hi zg)d+=Zf 0LL,ZA a)*V zC.p+ZA b)*V zC.o YI Zb d>0||(d==0&&x<y))jP zx Zo x YT Xu}qk gs{bI an;U h;X bp ZJ val ZN Yq gs>a,b;Yq qq>trace;qE X eg[Y7 17];X qu ZX a.assign(1,gs{all,qQ XO 0});trace Wc()YE t zh t<m zf t){qu zC=trace zv Zc qu zC>12000000 Zl za(eg XO qK eg);b Wc zs
YA(X)a zv Yi{YD(++au&63 We Xu qe&u=Z0;bI ay;Yu z zh z<8 zf z){U f=u Wp ZO z]&b7 zC ZO z]Zs f Y3 z Y8 f);f&=f Yb YD u Wp.aR(bi zx))ay Zo y YI Yu z zh z<8 zf z){U f=ay ZO z]Zs f Y3 z Y8 f);f&=f-1 Zc ay.aR(jP zx))qa zf eM ZJ qj=u Wo+ZA u.bp+qC zC)*zN p+ZA bT zC)*zN o;bI an=u Wp;an.g6(y);U h=u.h^bU zx;X id=h&131071 Zs eg[id]XG&v=b[eg[id]Zr Zc h==v.h&&!memcmp(&v Wp,&an,qK an)Zq id=(id Zx&131071;}YD eg[id]Yv b zv==65536 Zl b Ye{an,h,u.bp+zN o,Y6 61});eg[id]=b.qv zs trace Ye 0 Zd Z2 eg[id]-1 Zc qj<b zz Wo)b zz Wo=qj,trace[qu zC+k]=(j<<9)|y Zg}Zb b zV Zl a.XU b Zd q=am YB zj m-1,k zh i YZ--i){qq h=trace[qu zc+k];q ZO p Wi=h&511;k=h>>9 Zg f8:q.qM zs X bj zZ Xm{zw q zM Zc x<1||x>n||bj YS Zl Za xb)YD bj zx Zl bj Yd 1 YG q.c<am.c){qr=q;qR zs}XT qw fx(Zw Yq Yq X>>bh(1)Xm bh z6 Ye i)Zs!bh zV Ym<qs XG p=qX(bh.back(Zy bh.pop_back zs X m=p zv,a zF b zF ae zh YF m zP Zk lo=n,hi zQ(zp i;j<m Yi{qe&v=V[XM zl]];lo Zm lo,v.l);hi Zu hi,v.r)Yw i&&lo<=p zG)ql Zc j+1<m&&hi>=p[j Zj ZL X d Zm j+1-i,m-j-1+i Yz d>ae)ae=d,a=i,b=j+1 Zg Zb ae){bh Yl p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);bh Ye qX(p)YL{++cC YW<m Yi b7 zl=XA c5+=js(p,qs YI}}qc i5{X cO zh qf bx(X9 ZQ z7<zN l||(aL zg&b5 zx).any zs}qw fx(){Xf{cO+=erase_if(XR,[&](Z8 ZQ bx(x,y Zd);erase_if(zd aZ,[&](Z8 ZQ bx(y,x Zd YI}qc SP{qk bQ{X O,P;xc v ZN X jw,jB,fv;
qf qC(qb bQ&a,qb bQ&b ZQ ZA a.P)*b.O>ZA b.P)*a.O;}Yq Yq X>>b8(ZZ an,qf g3){Yq Yq X>>z Zs an.any()){size_t x=an._Find_first zs an.qJ(x);z Yl 1,x)Yh&v=z.back zs Za size_t i zh i<v zv zP Zk u=v zc Yh qz=b5 zY|aL zY;qz=(g3?qz:~qz)&an;an^=qz YB size_t y=qz._Find_first zs y<N;y=qz._Find_next(y))v Ye y YI J z;}qf aP(Xc ff,Yq bQ>&Xd Zw Zb Xu++fv Zc ff zv==1 ZW ff z6;zt qh({Yt,Ys,{x}});XT ZZ qz YE x:ff)qz Zo x)Yh z=b8(qz,qn)Wn cg=z zv>1 Yw!cg){z=b8(qz,Z Yz z zv==1 Zl Y1 z zB z zI,[](Xc a,Xc b ZQ aL[a.front()][b.front()];})zf jB ZG++jw YB z2 v:z){Yq bQ>p YH aP(v,p,qs)Zl Za qe&j:p){zt qh(qX(j))Zs!cg&&zt qv()>=2&&qC(zt back(),out[zt qv()-2])){bQ b=qX(zt back(Zy zt pop_back zs qe&a=zt back zs a.O+=b.O;a.P+=b.P;a.v.insert(a.v zI,b.v zB b.v zI YI}Zb cg)stable_sort(zt qx(),zt qs(),qC);XT qf ju(ac&q,Zw Xf Zb ZM>1+(X)X3.qi()||z7<n-(X)aL zg.qi()Zl xc z(n);iota(z zB z zI,1);Yq bQ>eP Yw!aP(z,eP,qs)Xh p zF at zZ Zi z2 b:eP)Yu x:b.v){at Yd++p;q ZO p]=x YG p!=n Zl Xf{Zb at zg<ZM||at zg>z7)J Z Zi Z8:XR Y0 at zg>=at zx Zl}q.qM zs XT qw dK(Yv n<20)J;ac z Zc ju(z,zn+.014 We z.c<=B){qr=z;qR zs}}}

X main(){read zs am.c=Y6 62;X1 0. Yz n>1){YF 65536 zP)hd z8 log((i+.5)/65536.)YB Yj 8&&(!aj||i<2)zP)X1 fE()*.25 Yz!aj)SP::dK(Yz!aj){dN::fV zs X1 0.,qn)Yw!aj){qr=am;gK(bS*.8 Zd YD aj)hP::aF(bS*.81 Yz!aj)i3::fx(bS*.26)Yw!aj)i0::find(bS*.68 Zd qr=am;qJ(Yz!aj)eG(zn,bS,qn)Yw aj Ym+.002<bS){i5::fx zs Xp ij(Q+n*85000.);Y fr=.09;fe zs Y aS=zn;eG(aS,aS+(bS-aS)*fr,Z);fS(bS YI qe&res=aj?ae:am;

xe printf("%d%c",res zM," \n"[i==n]Zd
