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
#define Zj [u]
#define Zk ;zc
#define Zl [0]
#define Zm [b]
#define Zn zq zc
#define Zo ze za
#define Zp ;i zY
#define Zq +1,
#define Zr bitset<N>
#define Zs .clear zq
#define Zt ={};
#define Zu =read zq
#define Zv ;ll
#define Zw .qg()
#define Zx =[&]
#define Zy ;za
#define Zz zH<=n/8 zP za k zs k<256 zh k zx i=j*8+zp k
#define ZA zF zd i
#define ZB J x,J y
#define ZC zb qd
#define ZD [h]
#define ZE za y
#define ZF zF<
#define ZG a.a
#define ZH |((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
#define ZI zn qv
#define ZJ zY zc
#define ZK <-zZ S/2
#define ZL za s ze s
#define ZM za k ze k
#define ZN +1.e-13
#define ZO i-1
#define ZP ;qd
#define ZQ -1;
#define ZR +1;
#define ZS zn zc
#define ZT zA a,
#define ZU std::
#define ZV .emplace_back
#define ZW ,greater<J>()
#define ZX ,0,
#define ZY qa dd&
#define ZZ qa J
#define Z0 >=0;
#define Z1 ;zH<
#define Z2 ;qp
#define Z3 zL i=
#define Z4 z4 zd j
#define Z5 qv zc
#define Z6 qF zq
#define Z7 out.
#define Z8 j-1
#define Z9 eo()&
#define Ya beta*zl-250000,zf
#define Yb [z]
#define Yc J i,J
#define Yd D>0?
#define Ye >=qn
#define Yf 1LL<<
#define Yg 1<<
#define Yh make_unique<array<array<jo,2>,N
#define Yi ;qh
#define Yj zi J
#define Yk zh k
#define Yl zS ll>
#define Ym u.b=u.
#define Yn qq.
#define Yo qa z6&
#define Yp long long
#define Yq ax zQ ax,
#define Yr an.a
#define Ys [a]
#define Yt ={},
#define Yu &&zj
#define Yv zI!
#define Yw [d]
#define Yx (J i)
#define Yy =i;
#define Yz ;random^=random
#define YA *aa
#define YB zv,
#define YC bl<Z>(ae,ae+t,ae+u);qv za u
#define YD <=qn zh
#define YE ;qf
#define YF zb zW
#define YG t zs t<=
#define YH p[a+1]
#define YI n+1-
#define YJ all.cm
#define YK ak=(bo-qu)
#define YL aN>0?
#define YM [2]
#define YN ;sort
#define YO .qo()
#define YP *p=zu
#define YQ *64+qt
#define YR template<qf reverse>qj qr
#define YS [s]
#define YT ,i,
#define YU +=100.*(exp(ag)-exp(bf))/
#define YV qj J
#define YW b3::
#define YX J k
#define YY .ao
#define YZ zx y=
#define Y0 ze zG
#define Y1 q.qC=v-bK
#define Y2 q.c
#define Y3 q.a
#define Y4 k-1
#define Y5 f.qU.
#define Y6 eR*jitter
#define Y7 [1]
#define Y8 (1)<<
#define Y9 V Zf.
#define Xa Ze,
#define Xb aQ[zu Za]=W[zu Za][zu[i+1]]
#define Xc Za Zd
#define Xd V Za.
#define Xe Zb r
#define Xf a Za
#define Xg Zc Zf
#define Xh Zb l
#define Xi zu Za
#define Xj [ZO]
#define Xk l Za
#define Xl Za=
#define Xm d.bw Zg Zc
#define Xn bR Za Yk zx j=target Za Zg zI aS Zd==aM zX
#define Xo :Zb aX
#define Xp [Z8]
#define Xq Ze;
#define Xr (b YT s,j)
#define Xs zM aS Zf zi aS Zc
#define Xt b6 Zc
#define Xu aJ Zc
#define Xv a Zd
#define Xw Ze Zt
#define Xx Zc=
#define Xy ZF q Zp
#define Xz *J(a>>32)-ll(J(a))*J(op Zg>>32)
#define XA zc ix Zd>
#define XB l Zd
#define XC [p Ys]
#define XD Zb p
#define XE Zb o
#define XF J a,J b,J
#define XG ;table Zd Zg=table Zd[k&(Y4)]+
#define XH pp Yw-pp Zm
#define XI Ze Yt
#define XJ V Zd.
#define XK b4+l,b4+p Zq fE
#define XL -=zZ hN[aG]YA zI au&&h>qM-bH
#define XM index ZD
#define XN delta Zc
#define XO bo=zj zI bo Ye
#define XP [p Zd]
#define XQ [p Za]
#define XR Zb suc
#define XS Za Zj
#define XT ZQ i Z0--i
#define XU zI x<1||x>n||
#define XV ax zB J qn zQ
#define XW [Y4]
#define XX Z1 q;j ZJ i!=
#define XY ht Zj
#define XZ &&ix Zd<=
#line 16 "HarborCargo-pass1.cpp"
#define F return
#define J int
#define X double
#define Y continue
#define Z false
#define qa const
#define qb vector
#define qc namespace
#define qd auto
#define qe push_back
#define qf bool
#define qg value
#define qh struct
#define qi count
#define qj inline
#define qk break
#define ql size
#define qm true
#define qn end
#define qo begin
#define qp while
#define qq cur
#define qr void
#define qs next
#define qt __builtin_ctzll
#define qu start
#define qv else
#define qw constexpr
#define qx include
#define qy mask
#define qz unsigned
#define qA before
#define qB left
#define qC rank
#define qD static
#define qE nth_element
#define qF reset
#define qG release
#define qH sizeof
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
#define qX memset
#define za for(J
#define zb for(
#define zc if(
#define zd <=n;++
#define ze =0;
#define zf min(
#define zg ;++i)
#define zh ;++
#define zi )F Z;
#define zj cpu()
#define zk =max(
#define zl max(
#define zm .ql()
#define zn );}
#define zo i=1;i
#define zp __builtin_ctz(
#define zq ();
#define zr J x=
#define zs =1;
#define zt .qo(),
#define zu qq.a
#define zv .qn()
#define zw ;}}
#define zx ){J
#define zy =0,
#define zz .000002*
#define zA qa af&
#define zB )qk;
#define zC .set(
#define zD F qm;
#define zE __builtin_popcount(
#define zF za i ze i
#define zG za zo zd i)
#define zH za j ze j
#define zI ;zc
#define zJ za zo
#define zK za j
#define zL ;za
#define zM zc!
#define zN ){zc
#define zO za x zs x zd x
#define zP zh j)
#define zQ =zf
#define zR .empty()
#define zS qb<
#define zT zj>=qn zi
#define zU t zs t zd t
#define zV .qe(
#define zW qa qd&
#define zX )Y;
#define zY ++)
#define zZ ab::
#define z1 X qn){
#define z2 +1)
#define z3 =qm;
#define z4 zK zs j
#define z5 )zI
#define z6 zS J>
#line 16 "HarborCargo-short.cpp"
qP qc std;qP ll=Yp;qw J N=508;X bD=4.52;qj X zj{F clock()*(1./CLOCKS_PER_SEC zn qc h9{char fc[Yg 16];zr 0,y ze YV qs(zN x>=y){x ze y=(J)fread(fc,1,qH fc,stdin z5!y)F 0;}F fc[x++];}ll read(qf f=Z zx c=qs zq qp(c<=32&&c)c=qs zq ll a ze qp(c>='0'&&c<='9'){a=a*10+c-'0';c=qs(ZS f zx k=1000;a*=k zI c=='.'){c=qs zq qp(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qs(zn}}F a zw uint64_t dY=14536031621304249141ULL;qj uint32_t eo(){dY^=dY<<7;dY^=dY>>9;F(uint32_t)dY;}YV aV(J n){F J((uint64_t(eo())*n)>>32 zn qj X fW(){F(eo()+.5)*0x1p-32;}qh aO{J g,e;};qj aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qj aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qh eX{J l,r,o,p;z6 aX,suc;};J n,m Zv B,dZ;X bz;eX V Xq J Q;aO E Ze Xq J bO Xa nt;Zr b6 Xa aJ Xq J dl Ze Yi af{J a Xw ll c ze J g zy e ze qr qK(){c=dZ;g=Q;e ze ll o Y0{zr Xf;c+=o*XD;o+=XE;aO s=E[a Xj]Zc;g+=s.g;e+=s.e zw X qg()qa{F(g==0&&n>1?-60.:log((X)zl g,1)))-c*bz-zz e zw qq,ad,an;X ag=-1e60 YE ai=Z;qr read(){qP h9::read;n Zu ll L Zu B Zu bz=1./B;zG{Q+=read(1);eX&h=V Za;h.o Zu h.p Zu dZ+=L*h.p+read()*h.o;}zG Z4)E Xc.g=read(1);zG Z4)E Xc.e=read(1);m Zu zJ<=m zg{J u=read(),v Zu V Zj.suc zV v);V[v].aX zV u zn J cnt Xq zG{Xd l Zu Xd r Zu zM(cnt Xl(J)Xd aX zm))bO[nt++]Yy}ZF n zg{zr bO Za;Xh zk Xh,1+(J)Xt.qi())Zy y:XR){Y9 l zk Y9 l,Xh z2;b6 Zf|=Xt;b6 Zf Xx qm Yv--cnt Zf)bO[nt++]=y zw
za i=n XT){zr bO Za;Xe zQ Xe,n-(J)Xu.qi())Zy y Xo){Y9 r zQ Y9 r,Xe-1);aJ Zf|=Xu;aJ Zf Zc z3}++dl[Xe]zw qr qV(){zc Yn c<an.c)an=qq zI Yn c<=B){X v=Yn qg Zn v>ag){ai z3 ad=qq;ag=v zw}qc d4{qh h1{J u,em Zv fs;}Yi Cut{zS h1>d6[N+2];J eJ[N+2],cN[N+2],q[N+2];qD qw J S zy T=N;qr dG(ZB,ll ax){d6 Zc zV{y,J(d6 Zf zm),ax});d6 Zf zV{x,J(d6 Zc zm)-1,0}zn qf bfs(){qX(eJ ZX qH eJ);eJ Zl zs q Zl ze J h zy t zs qp(h<t){zr q[h++];ZC&a:d6 Zc)zc a.fs>0&&!eJ[a.u])eJ[a.u]=eJ Zc Zq q[t++]=a.u;}F eJ[T];}ll push(J x,ll ax){zc x==T)F ax zL&k=cN Zc;k<(J)d6 Zc zm Yk){h1&a=d6 Zc Zg zI a.fs>0&&eJ[a.u]==eJ Zc z2{ll z=push(a.u,zf ax,a.fs)z5 z>0){a.fs-=z;d6[a.u][a.em].fs+=z;F z zw}eJ Zc ze F 0;}qr fO(){qp(bfs()){qX(cN ZX qH cN)Z2(push(S,Yf 60)>0){}}}};Cut gS;J dm Xa c8;X pr Xq qr fR(Yo s){ll O zy P ze++c8 Zy x:s)O+=XE,P+=XD,dm Xx c8,gS.d6 Zc.clear Zn s zm>1){gS.d6 Zl Zs gS.d6 Ze Zs za x:s){ll z=XD*O-XE*P Zk z>0)gS.dG(0,x,z);Z5 z<0)gS.dG(x,N,-z)zL y Xo)zc dm Zf==c8)gS.dG(x,y,Yf 58 zn gS.fO zq z6 a,b zL x:s)(gS.eJ Zc?a:b)zV x);zM a zR&&!b zR){fR(a);fR(b);F zw X f=5.*P/(O+5.*P)zL x:s)pr Xx f;}qr gb(){z6 all(n);iota(all zt all YB 1);fR(all zn}qf jW(J l,J r,z1 YX=r-l+1 zI k<2||k>20 Yj id XI pr[21]Yt ok[21]Zt J a[21];ZF k zg{zr zu[l+i];Xf=x;id Xx Yg i;}ZF k zg{zr Xf zL y Xo)pr Za|=id Zf Z1 k zP zc l+j>=Xh&&l+j<=Xe)ok Zd|=Yg i;}
ZZ L=Yg k;qw ll gP=Yf 61;qD ll f[Yg 20];qD J gr[Yg 20];qD qz char cD[Yg 20];fill(f Zq f+L,gP);f Zl ze gr Zl Zo s ze s<L-1 zh s)zc f YS!=gP zN(s&8191)==0 Yu>qn Yj v=ok[zE s)]&~s Z2(v zx j=zp v);v&=v-1 zI pr Zd&~s zX J t=s|(Yg j);eX&h=V[Xv]Zv g=f YS+ll(gr YS)*h.p zI g<f Zh){f Zh=g;gr Zh=gr YS+h.o;cD Zh=j zw}zc f[L-1]==gP Yj z=L-1 Z3 r;i>=l;--i zx j=cD Yb;z^=Yg j;Xi=Xv;}zD}qr gY(X qn zx hI zy l zs zJ<=n Yu<qn zg{hI zk hI,V[Xi].r)Zk hI==i){jW(l YT qn);l=i+1 zw Yn qK zq qV(zn qc bU{qP Bits=Zr;qP U=uint64_t Yi Lot{U free[8]{},aK ze J qs Xa qI Xa qW zy a7 zy qC ze qr open(){qs Zl zs za zU){qs Zh=t ZR qI Zh=t ZQ J q=t>>6;free[q]|=U Y8(t&63);aK|=U Y8 q;}qI[n+1]=n;}qr put(J x){J q=x>>6;U aA=free[q]&(~U(0)<<(x&63)z5!aA){U qy=aK&(~U(0)<<(q z2 z5!qy){qW=n ZR F;}q=qt(qy);aA=free[q];}J j=q YQ(aA);free[q]^=aA&-aA Yv free[q])aK^=U Y8 q;qW zk qW,j z5 j<=a7){--qC zI j==a7)a7=qI Zd;}qs[qI Zd]=qs Zd;qI[qs Zd]=qI Zd;}J qu(J d zN d<=0)F 1 Z2(qC<d)++qC,a7=qs[a7]Z2(qC>d)--qC,a7=qI[a7];F a7+1 zw;Bits bM(ZZ*fA,YX zN k<1||k>n)F{};J l=1,r=YI k;Bits iN,aX,dV;ZF k zg{zr fA Za zI iN Zc||aX Zc)F{};l zk l,Xh-i);r zQ r,Xe-i z5 l>r)F{};iN zC x);aX|=Xt;dV|=Xu;}aX&=~iN;dV&=~iN zI(aX&dV).any())F{};J bx Ze{},link Ze{};zG zM iN Za zN aX Za)l zk l,Xd l z2 zI dV Za)r zQ r,Xd r-k);J d=aX Za?1:Xd r;link Xl bx Yw;bx Yw Yy}zc l>r)F{};Lot p;p.open zq J m zy delta Ze{}zL b zs b zd b){
zK=bx Zm;j;j=link Zd){p.put(dV Zd?n+1:XJ l)zh m;}J h=b-k+1 Yv m||p.qW<h zX
#line 77 "HarborCargo-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zh t){v+=delta Zh Yv v&&t>=l)ans zC t zn F ans zw qc h5{qw J K=20;qP U=qz;J qB Xa qO Xa c5 Ze Xa dq Ze[K],ds Ze[K],aB Xa di Ze Zv aw,e8,jv;J width YE gD(z1 zG{zM(i&31)Yu>qn zi qd bM=bU::bM(&i,1 z5 bM.none()Yj a=1,b=n Z2(!bM Ys)++a Z2(!bM Zm)--b;qB Xl a;qO Xl b;}fill(dl,dl+n Zq 0);zG{Xd l=qB Za;Xd r=qO Za zh dl[qO Za];}zD}ll ew[K]YM[1024];qj ll at(J s,J c,J j){F c5[dq YS[c]][dq YS Zd];}qf bs(z1 width ze J id XI qQ XI used ze fill(aB,aB+n Zq 0);fill(di,di+n Zq 0)zL zU){zO)zc Xh==t zx h=zp~U(used)z5 h==K){width=K ZR F Z;}width zk width,h z2;id Xx h;used|=Yg h;zK=t;j<=Xe zP dq Zd ZD=x;di[Xe]|=Yg h;}aB Zh=used;used^=di Zh;}zc zj>qn||!width zi ll lower=dZ;zG z4<i zP{J u=Xd o*XJ p,v=XJ o*Xd p;J ad=(aJ Xc||Xd r<=XJ l)?u:(aJ Zd Za||XJ r<=Xd l)?v:zf u,v);lower+=ad;c5 Xc zk 0,u-ad);c5 Zd Za zk 0,v-ad ZS lower>B zi ZZ ql=Yg width,aA=width/2,lo=Yg aA,hi=ql>>aA;J cI[K+1]Yt bt zy gf ze z6 key(ql)Z1 ql zP key Zd=cI[zE j)]++zL zU){gf+=zE di Zh);qQ Zh=bt;bt+=cI[t-gf];}zc zj>qn zi qw ll gP=Yf 61;zS qz char>ef(bt);Yl al[]={Yl(ql,gP),Yl(ql,gP)};z6 aK YM;al Zl Zl=lower;aK Zl zV 0)zL zU zN zj>qn Yj a=(t-1)&1,b=1-a;aK Zm Zs ll constant[K]zL h ze h<width zh h)zc aB Zh>>h&1){zr dq Zh ZD,q Zo y Xo)zc Y9 r>=t)q|=Yg id Zf;ds Zh ZD=q Zv z ze Z4)zc XJ r>=t)z+=c5 Zc Zd;constant ZD=z;z4<lo zP ew ZD Zl Zd=ew ZD Zl[j&(Z8)]+at(t,h,zp j));
z4<hi zP ew ZD Y7 Zd=ew ZD Y7[j&(Z8)]+at(t,h,aA+zp j)zn za s:aK Ys){zM(++aw&8191)Yu>qn zi ll qg=al Ys YS;al Ys YS=gP;J ac=aB Zh&~s,c2=ac&di Zh zI c2 zN c2&(c2-1)zX ac=c2;}qp(ac){J h=zp ac);ac&=ac-1 zI ds Zh ZD&~s zX J qs=(s|(Yg h))&~di Zh zh e8 Zv v=qg+constant ZD-ew ZD Zl[s&(lo-1)]-ew ZD Y7[s>>aA]zI v>B){++jv;Y;}zc v>=al Zm[qs]zX zc al Zm[qs]==gP)aK Zm zV qs);al Zm[qs]=v;ef[qQ Zh+key[qs]]=h zw zc aK Zm zR zi}af q=qq;J s Zo i=n;i;--i zx h=ef[qQ Za+key YS];Y3 Xl dq Za ZD;s=(s|di Za)^(Yg h zn q.qK Zn s||Y2!=al[n&1]Zl||Y2>B Yj qC Xw zG{zr Y3 Za Yv x||x>n||qC Zc||Xh>i||Xe<i zi ZE Xo)zM qC Zf zi qC Zc Yy}qq=q;qV zq zD}qr aE(z1 zM gD(qn))F;qq=an;gY(qn z5!ai)bs(qn zn}X bj Xq qr construct(X cL,qf iso=Z zx cnt Xa rem Xw X jm Ze Zv O Xa P Ze Z3 n XT){zr bO Za;O Xx XE;P Xx XD;cnt Xx Zb aX zm ZP&s=XR Zk s zm>1)sort(s zt s YB[&](Yc j){F O Za*P Zd<O Zd*P Za;})Zy y:s)zc Y9 aX zm==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}bj Xx jm Xx 5.*P Zc/(O Zc+5.*P Zc)+cL*(fW()-.5 z5 iso)jm Xx d4::pr Zc+cL*(fW()-.5);rem Xx dl Zc;}za zU zx ay=t,q ze qp(ay<n&&(q+=rem[ay])<ay-t z2++ay;X key=-1.e80;J x ze Z4)zM cnt Zd&&XJ l<=t&&XJ r<=ay&&jm Zd>key){x=j;key=jm Zd;}
#line 118 "HarborCargo-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Xa po Xa pp Xa bI Xa bk Xq J sl Xa sr Xq aO cY Xq J gZ Xq YV le(J x){J v=bI Zc zI v)F v;v=Xh zL y Xo)v zk v,ix Zf z2;F bI Xx v;}YV ri(J x){J v=bk Zc zI v)F v;v=Xe zL y:XR)v zQ v,ix Zf-1);F bk Xx v;}qj qr bL(J l,J r,qf qF=Z zx*a=zu Z3 l;i<=r zg{zr Xf;eX&h=V Zc;ix Zc Yy po Xl po Xj+h.o;pp Xl pp Xj+h.p;sl Xl i-h.l;sr Xl h.r-i;cY Xj=E[a Xj]Zc;zM qF){za u:h.aX)bk Zj Zo u:h.suc)bI Zj ze}}cY[r]=E[a[r]][a[r+1]];}qr qF(){qX(bI ZX qH bI);qX(bk ZX qH bk);bL(1,n,qm zn qj qf shift(J b,J c,J d){zM d)zD J*z=d>0?sr:sl;J h=abs(d);zK=b ZR j<=c zP zc z Zd<h zi zD}qj qf j9(XF d){zc b==a z2 F ri(zu Zm)>=d Z3 b;i>a;--i zN sr Za<d-b zi zK:V[Xi].suc)XA b XZ d zi}zD}qj qf em(J a,J c,J d){zc c+1==d)F le(zu Yw)<=a+1 Z3 c ZR i<=d zg{zc sl Za<c-a zi zK:V[Xi].aX)XA a XZ c zi}zD}qh cQ{J a,b,c,d Zv dc;aO dx;qj qf ok()qa{zc b==c zN b-a<=d-c)F j9(a,b,d)&&shift(c,d,a-b);F em(a,c,d)&&shift(a,b,d-c zn F j9(a,b,d)&&em(a,c,d)&&shift(b,c,d-c-(b-a)zn qj qr hq(zx YP zI b==c){dx=E XC[p[b+1]]+E[p Zm][p[d+1]]+E[p Yw][YH]-cY Ys-cY Zm-cY Yw;dc=ll Zi*(XH ZI{dx=E XC[p[c+1]]+E[p Yw][p[b+1]]+E[p[c]][YH]+E[p Zm][p[d+1]]-cY Ys-cY Zm-cY[c]-cY Yw;dc=ll Zi*(XH)+ll(po Yw-po[c])*(pp[c]-pp Zm)-ll(po[c]-po Zm)*(pp Yw-pp[c]zn}qj qr apply(zx YP;zr b-a,y=c-b,z=d-c;
zM y zN x<=z){qT(gZ,p+a Zq x*4);memmove(p+a Zq p+b Zq z*4);qT(p+a+z Zq gZ,x*4 ZI{qT(gZ,p+b Zq z*4);memmove(p+a+z Zq p+a Zq x*4);qT(p+a Zq gZ,z*4 zn}Z5 x==z){zJ<=x zg swap(p[a+i],p[c+i]ZI{qT(gZ,p+a Zq x*4);qT(gZ+x,p+c Zq z*4);memmove(p+a+z Zq p+b Zq y*4);qT(p+a Zq gZ+x,z*4);qT(p+c+z-x Zq gZ,x*4 zn Yn g+=dx.g;Yn e+=dx.e;Yn c+=dc zI y&&x==z){J u=po Zm,v=pp Zm;bL(a Zq b);u=po Zm-u;v=pp Zm-v zL k=b ZR k<=c Yk){po Zg+=u;pp Zg+=v;}bL(c Zq d);}qv bL(a Zq d zn};X aa zs J gE Xa hV Ze Xq qr iG(X ar){X s zy s2 ze J qi Y0{qd h Zx(J j){F E Xc.g-ar*zz E Xc.e;};J t ze Z4)zc i!=j&&!b6 Xc&&Xd l+1<=XJ r&&XJ l<=Xd r z2{zc aJ Xc&&(aJ Za&b6 Zd).any()zX hV Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zh qi;}sort(hV Za,hV Za+t,[&](ZB){F h(x)>h(y zn);gE Xl t;}zc qi)aa zk 50.,sqrt(zl 0.,s2/qi-(s/qi)*(s/qi)))zn YV dh(J h zx t=Z9 7 Zk t<2)F h zI t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aV(h zn YV length(){F 1+zp(Z9 0x3fff)|0x4000 zn qj qf gA(cQ&u,J gi){J i=1+aV(n),x=Xi zI gi<4){qf iu=Z9 1;J h=iu?ri(x)-i:i-le(x z5 h<1 Yj j=1+aV(dh(h)z5 iu){u.a=ZO;Ym c Yy u.d=i+j;}qv{u.a=i-j ZQ Ym c=ZO;u.d Yy}zc gi>=2&&j>1){zc iu)u.c=u.d ZQ qv Ym a+1 zw Z5 gi<8 zN i==n Yj j=i+1+aV(dh(n-i));u.a=ZO;u.d=j Zk gi<6 zN Z9 1)u.c=u.b zQ i+length()-1,Z8);qv Ym c zk i,j-length()ZI{J l=length(),r=(Z9 1)?l:length Zn l+r>j-i+1 zi Ym a+l;u.c=u.d-r zw qv{YX=gE Zc Yv k Yj v=hV Zc[aV(zf k,8+aV(48)))];J j=ix[v]zI i+1==j zi
J t=length Zn i+1<j zN Z9 1){u.a Yy Ym c=j ZQ u.d zQ n,j+t-1 ZI{u.a zk 0,i-t);Ym c Yy u.d=Z8 zw qv{u.a=j ZQ u.d Yy Ym c=(Z9 1)?zf ZO,j+t-1):zl j,i-t zn}zD}ll ja zy iE zy f5 ze qD af dU,bX;qD qf cp=Z,bS=Z;X hA[65536];qr dI(X qu,X a2,qf al){zM(a2>qu))F;X eh=al?2.5e8:aa*.65;X fU=al?4e4:aa*.038 zL il ze zh il){X f=(zj-qu)/(a2-qu z5!(f<1.)zB zM al&&!bS&&f>=.12){bS z3 bX=qq;}zM al&&!cp&&f>=.48){cp z3 dU=qq;}X T=eh*pow(fU/eh,f)zL k ze k<4096 Yk){cQ v zh ja Yv gA(v,aV(al?8:12))||!v.ok())Y zh iE;v.hq zq zM al&&Yn c+v.dc>B zX X fj=al?-X(v.dc):v.dx.g-zl Yn g,1000)*(zz v.dx.e+v.dc*bz)Zk fj<0&&fj<T*hA[Z9 65535]zX v.apply()zh f5;qV Zn al&&ai)F zw}alignas(64)J W Ze Xa aQ Xq X ar;qc ib{J lo Xa hi Xa k0 Xa delta Ze Ze Zv y0 Ze Xq qr load(){za x zs x<=n;x++zx a zy b ze ll z ze zJ<=n Zp zc i!=x zx c=Xd o*XD,d=XE*Xd p Zk Xt Za||Xd r<=Xh){++a;}qv zM Xu Za&&Xe>Xd l){XN[b++]=c-d;z+=zl 0,d-c zn}k0 Xx a;lo Zc zk a,Xh-1);hi Zc zQ a+b,Xe-1)YN(XN,XN+b);y0 Zc Ys=z Zy t ze t<b;t zY y0 Zc[a+t+1]=y0 Zc[a+t]+XN Zh zw ll ju(ZB){J a zk lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z5 a>b)F Yf 55 Z2(a<b zx t=(a+b)/2 Zk XN[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZR qv b=t;}J d=aJ Xg||Xe<=Y9 l?0:zl 0,XE*Y9 p-Y9 o*XD);F max<ll>(d,y0 Zc Ys+y0 Zf[a+1]-d zn}J wk Ze Xq qr iC(){ar zk Yn g,1);J u XI v Xw qD qf good Ze Xq zO)za t ze t<gE Zc zh t)good Zc[hV Zc Zh]z3
za x ze x zd x)ZE ze y zd y)W Xg=E Xg.g-lround(zz ar*E Xg.e);ib::load zq za x zs x<=n;x zY zH<gE Zc;j++YZ hV Zc Zd;wk Xg=lround(zf aa*.47,ib::ju(x,y)*(ar*bz*.22)));W Xg-=wk Xg;}za it ze it<3 zh it){zO zx a Xa t Zo y zs y zd y)zc good Xg)a[t++]=W Xg-v Zf Zk t zx h zQ 3,(t-1)/5);qE(a,a+h,a+t ZW);u Xx a ZD zw ZE zs y zd y zx a Xa t ze zO)zc good Xg)a[t++]=W Xg-u Zc Zk t zx h zQ 3,(t-1)/5);qE(a,a+h,a+t ZW);v Zf=a ZD zw}u Zl=-accumulate(v Zq v+n Zq 0)/n;v Zl=-accumulate(u Zq u+n Zq 0)/n zL x ze x zd x)ZE ze y zd y)W Xg-=u Zc+v Zf-wk Xg;}alignas(64)float cL[8192];qj X jitter(){uint32_t u=eo(),j=u&4095 zI j==4095)j=4096+((u>>12)&4095);F cL Zd;}Yp fe,ev,imps,aD;J et[11]Xa gl=760,fT=97,jA zs

qr fz(){za h ze h<=10 zh h)zO)et ZD Xx h==10?n:zf n,2+J(gl*(.22+h*.17)/x)zn J d7=1,f6=645,aI zy e4=5;X e5=.16,he=.395 Zv eZ zy e6 zy e7 ze qh Arm{J floor Xa qs Xa hU Xa ok Xq}f7,hf;qc b3{J c1=7,qR=99,capacity=3;X bT=.85,c0=.10,dR=0.,bn=.95 Zv fn,fL,jE,fg,gu Yi h6{J qi zy x[3],y[3];J cN(J j=0)qa{F j>=qi?-1:ix[x Zd];}J dO(J j=0)qa{F j>=qi?0:zl 0,-W[x Zd][y Zd]zn X hG()qa{qd v Zx Yx{F qN(dO(i)-c0 YA,0.,bn YA zn;F bT*v(0 zn qf apply(qa cQ&q,J&p zx*a=zu;J r[7],m zy qI=-1 ZP key Zx(J j){F aQ[Xv];};ZF qi zg{J z=ix[x Za]zI a[z+1]==y Za){++jE;r[m++]=z zI qI<0)qI=z;}qv++fg;}qf aF=qI>=0&&key(qI)+dR YA<zf 0,key(p)z5 aF){++fL;p=qI;}r[m++]=Y3;r[m++]=q.d;r[m++]=Y3+q.d-q.b zI q.b!=Y2)r[m++]=Y3+q.d-Y2;qi ze ZF m zg{J z=r Za,v=key(z z5 z==p||v>=-c0 YA zX J j=qi zI j==capacity&&aQ[x Xp]<=v zX zc j==capacity)--j;qv++qi Z2(j&&aQ[x Xp]>v){x Zd=x Xp;y Zd=y Xp;--j;}x Zd=a Yb;y Zd=a[z+1]zh fn;}F aF zw;}qc ab{qw J S=Yg 23;J bo,iR YM={51,51},bE YM;X hN YM={.30,.08};YV code(J x){F(S/2-x)>>23;}YV j5 Yx{F i!=bo;}YV iF(J&a,J&b,J&c,J&d,J m zx r=code(m),aB=j5(r z5!bE[aB])F-1 Zk m==a)a+=r*S;Z5 m==b)b+=r*S;Z5 m==c)c+=r*S;qv d+=r*S;F aB;}qh cG{J*where,qA;}Yi h2{cG a[512];J used ze qr dm(J&x,J d){a[used++]={&x,x};x+=d;}qr je(J b=0){qp(used>b){qd[p,v]=a[--used];*p=v zw qr dV(J&x zN x<-S/2 zx r=code(x),k=j5(r);dm(x,r*S);dm(bE Zg,-1 zn}};}qh eY{J f[3],g[3],hD;X bH=0.,bG=0.,da,ax YE au;qr c4(qa YW h6&wait,qf j2,YX=0){
hD=wait.qi;ZF 3 zg{f Xl wait.cN(i);g Za zQ 250000,wait.dO(i)zn au=(YW c1&2)&&(YW qR<0?hD||k<-1-YW qR:k<YW qR);bG=j2?YW bT:0.;da=YW c0 YA;ax=YW bn YA;bH=beta*zl g Zl+bG*qN(g Y7-da,0.,ax),bG*ax)+.01;}qj X dG(XF c,J d,ZB,J z,J t=0 zx qI YM Yt s ze ZF hD&&s<2 zg{J h=f Za zI h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g Za;}J j zQ x,y),k zQ z,t),l zk j,k),m zQ zl x,y),zl z,t));J kc=qN(-zf j,k)ZX 250000),j2=qN(-zf l,m)ZX 250000);J p zk{j2,zf qI Zl,kc),qI Y7});F beta*(zl 0,qI Zl-kc)+bG*qN(p-da,0.,ax)zn J ae;X beta,eR,ee;X ap,qM;cQ qU,bu;J qs,aH;qj qr cM(X h,XF c,J d,J nx){zc h>ap){qM=ap;bu=qU;aH=qs;ap=h;qU.a=a;qU.b=b;qU.c=c;qU.d=d;qs=nx;}qv{qM=h;bu.a=a;bu.b=b;bu.c=c;bu.d=d;aH=nx zw YR bl(XF d){++aD;J YP;zr W XC[p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yw][YH];J qJ zQ x,zf y,z)),aG=-1 zI qJ ZK){J j3 ze aG=zZ iF(x,y,z,j3,qJ);qJ zQ x,zf y,z)z5 aG<0||qJ ZK)F;}ll dc=ll Zi*(XH z5 Yn c+dc>B)F;X h=x+y+z-aQ XC-aQ[p Zm]-aQ[p Yw]-Ya 0,qJ))-ee*dc+Y6 Zn aG>=0)h XL)h+=dG(a,b,b,d,x,y,z)Zk h>qM)cM(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b zn YR fm(Yc j){++aD;J YP;zr W[p Xj]XP,y=W XP[p[i+1]];J z=W[p Xp]XQ,t=W XQ[p[j+1]];J qJ zQ zf x,y),zf z,t)),aG=-1 zI qJ ZK){aG=zZ iF(x,y,z,t,qJ);qJ zQ zf x,y),zf z,t)z5 aG<0||qJ ZK)F;}
ll dc=ll(po Zd-po Za)*(pp Za-pp Xj)-ll(po Za-po Xj)*(pp Zd-pp Za)+ll(po Zd-po Xp)*(pp Xp-pp Za)-ll(po Xp-po Za)*(pp Zd-pp Xp z5 Yn c+dc>B)F;X h=x+y+z+t-aQ[p Xj]-aQ XQ-aQ[p Xp]-aQ XP-Ya 0,qJ))-ee*dc+Y6 Zn aG>=0)h XL)h+=dG(ZO YT Z8,j,x,y,z,t)Zk h>qM)cM(h,ZO YT Z8,j,qJ==x?ZO:qJ==y?i:qJ==z?Z8:j zn template<J aN>YV gO(Arm&f,ZZ*ay,J i7){qa zr YL ae:n-ae,qS=n-x;J YP;J iV Xa fa Xa cO Xa in Xq J g0=n,hs=n,hU=n Zy YG qS zh t zx i=x+t,j=YL i:YI i;J a=YL i:n-i,b=ae;J jV=YL W[p Zm][YH]:W XC[p[b+1]];J bx=YL W XC[p[b+1]]:W[p Zm][YH];f.ok Zh=jV-(aQ XC/2)>=i7;in Zh=bx-(aQ XC/2)>=i7;J qB=YL sl Zd:sr Zd,qO=YL sr Zd:sl Zd;iV Zh=g0 zQ g0,qO);f.floor Zh=hs zQ hs,qB);J z=qB zL y:(YL V XP.aX:V XP.suc)){J s=(YL ix Zf:YI ix Zf)-x zI s>0)z zQ z,s-1);Z5 aN<0)hU zQ hU,-s zn fa Zh=z Zk aN<0)f.hU Zh zQ hU,hs zn J bO zy i5=qS Zq qs=qS Zq qi ze J cl Ze zL t=qS;t>=1;--t){f.qs Zh=qs zI f.ok Zh)qs=t;cl Zh=i5 zI in Zh)i5=t;}f.qs Zl=qs zL t=qS ZQ t>=1;--t){zc fa[t+1]<t)cO[bO++]=t ZR qp(bO&&fa[cO[bO-1]]>=t)--bO;J qn zQ t+zf iV Zh,ay Zh),bO?cO[bO-1]-1:qS);qi+=qn-t zI f.ok Zh){zc aN>0)za u=t ZR u YD u)YC=t ZR u YD u)bl<qm>(ae-u,ae-t,ae ZI{zc aN>0)za u=cl Zh;u<=qn;u=cl Zj)YC=cl Zh;u<=qn;u=cl Zj)bl<qm>(ae-u,ae-t,ae zn}F qi;}qj qr fq(ZZ*ay zx i7=J(-aa*(e5+fW()*(he-e5)));
++eZ Zv qA=aD;J qi=gO<1>(f7,ay,i7);qi+=gO<-1>(hf,ay,i7);J ax=n-ae Zy YG ae zh t){Yq hf.hU Zh)Z2(ax&&f7.floor[ax]<t)--ax Yv XV ay Zh,ax);qi+=qn zI hf.ok Zh){za u zs u YD u)bl<Z>(ae-t,ae,ae+u ZI za u=f7.qs Zl;u<=qn;u=f7.qs Zj)bl<Z>(ae-t,ae,ae+u zn aI=(aI*15+qi)/16;e6+=aD-qA;e7+=qi;}qr scan(){qM=ap=-1e100;ZZ*ay=et[aV(1000)<jA?10:aV(10)];qa zr ae;J YP zI aV(100)<fT){za i zk 1,x);i<=zf x Zq n)zg{J l=le(p Za),r=ri(p Za);zK=l;j<=r zP{zc j<ZO zN ri(p Zd)<i zX fm<qm>(j,i ZS j>i+1 zN le(p Zd)>i zX fm<Z>(i,j zn}}}zc d7==2||(d7&&aI>=f6&&aV(100)>=e4)){fq(ay);F;}ll cD=aD;J ax=n Zy b=x ZR b<n zh b){Yq sr Zm z5!XV b+zf ax,ay[b-x]),n)Zk le(p[b+1])>x+1 zX bl<Z>(x,b,b z2 zL d=b+2;d YD d zN sl Yw<b-x zB qf bad=Z;zK:V[p Yw].aX)XA x XZ b){bad z3 qk;}zc bad zB bl<Z>(x,b,d zn}ax=n Zy b=x ZQ b>0;--b){Yq sl[b+1]z5!ax zB J beg zk b-zf ax,ay[x-b]),0 z5 ri(p Zm)<x zX bl<qm>(b-1,b,x)zL a=b-2;a>=beg;--a zN sr[a+1]<x-b zB qf bad=Z;zK:V[YH].suc)XA b XZ x){bad z3 qk;}zc bad zB bl<qm>(a,b,x zn}ax=n Zy a=x ZQ a Z0--a){Yq sr[a+1]);zK:V[YH].suc)XA x)Yq ix Zd-x-1 z5!XV n,x+zf ax,ay[x-a]))zL d=x ZR d YD d zN sl Yw<x-a zB bl<Z>(a,x,d zn}aI=(15*aI+J(aD-cD))/16 zw;J cz=36,eM=9,dz=6 Zv eE zy eD zy dM ze J bB=3,dX=100 Zv iW,iU,hJ,rok;template<J D>qf bF(eY&f,qa cQ*aE=nullptr){qa zr Yd f.ae:n-f.ae;J YP ZP aB=[]Yx{F Yd i:YI i;}ZP node Zx Yx{F p[aB(i)];};
qd ar Zx(Yc j){F Yd W XQ[p[j+1]]:W[p[n-j]][p[n-i+1]];}ZP rm=[]Yx{F Yd sr Za:sl[YI i];}ZP lm=[]Yx{F Yd sl Za:sr[YI i];}Yi h3{J a,c,v,w;X key;};h3 dQ[10];J qi ze qd bO Zx(J a,J c){zM rm(a z2)F Zk Yd le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=ar(a,c),w=ar(c,a z5 aE zx qJ zQ v,w)Zk qJ>=-zZ S/2||zZ code(qJ)!=zZ bo||!zZ bE Zl)F;qJ==v?v+=zZ bo*zZ S:w+=zZ bo*zZ S zI zf v,w)ZK)F;dQ[qi++]={a,c,v,w,0.};F;}zc zf v,w)ZK)F;X key=v+w-ar(a,a)-ar(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y6 Zn qi==dz&&key<=dQ[qi-1].key)F;J eg=qi<dz?qi++:qi ZQ qp(eg&&dQ[eg-1].key<key){dQ[eg]=dQ[eg-1];--eg;}dQ[eg]={a,c,v,w,key};}zI aE){++iW;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}Z1 3 zP za k=j ZR k<3 Yk){J a=Yd h Zd:n-h Zg,c=Yd h Zg:n-h Zd zI(bB==3||x==a||x==c)&&c>=a+2&&c<n)bO(a,c zn}Z5 x<n){za c=x+2;c<n zh c)bO(x,c)zL a ze a<x-1 zh a)bO(a,x zn J ml Xa mr Ze YE fZ=Z zL u ze u<qi zh u){++eD ZP[a,c,v,w,ignore]=dQ Zj;J gQ=c-a,hQ=a,hi=c zL d=c ZR d<=zf n,c+cz)zh d){zc lm(d)<gQ zB qf bad=Z zI d>c z2 ZE:(Yd V[node(d)].aX:V[node(d)].suc)){J t=aB(ix Zf z5 t>a&&t<=c){bad z3 qk zw zc bad zB hi=d;}zc hi==c zX ml[c]=mr[c]=n Zy i=c ZQ i>a;--i){ml Za zQ ml[i+1],lm(i z2);mr Za zQ mr[i+1],rm(i z2 zn J dP=n;J ox=Yd po[c]-po Ys:po[n-a]-po[n-c];J px=Yd pp[c]-pp Ys:pp[n-a]-pp[n-c]Zy b=a ZR b<=zf c-1,a+cz)zh b){dP zQ dP,rm(b)z5!dP zB ZE:(Yd V[node(b)].suc:V[node(b)].aX)zx t=aB(ix Zf z5 t<=c)hQ zk hQ,t ZS hQ>b zX
J qn zQ{hi,b+dP,b+gQ+mr Zm})zL d zk c Zq b+gQ-ml Zm);d YD d zN b==a+1&&d==c+1 zX++dM;hJ+=aE!=nullptr;J oy=Yd po Yw-po Zm:po[n-b]-po[n-d];J py=Yd XH:pp[n-b]-pp[n-d]Zv dc=D*(ll(px)*oy-ll(ox)*py z5 Yn c+dc>B zX J m=ar(b,d),t=ar(d,b);J qJ zQ zf v,w),zf m,t)z5 qJ ZK zX X z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.ee*dc-f.Ya qJ,0))+f.Y6 Zn aE){++rok;z-=zZ hN Zl YA;}zc f.au&&z>f.ap-f.bH)z+=Yd f.dG(a,b,c,d,v,w,m,t):f.dG(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ap){f.bu=f.qU;f.aH=f.qs;f.qM=f.ap;f.ap=z;fZ z3 zc D>0){Y5 a=a;Y5 b=b;Y5 c=c;Y5 d=d;}qv{Y5 a=n-d;Y5 b=n-c;Y5 c=n-b;Y5 d=n-a;}J where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qs=Yd where:n-where zw}}zc aE&&fZ)++iU;F fZ;}qc b8{X out Xa in Xa err ze ll gw zy eO ze qh ie{J x,y,w;X qg;};ie fF[128];J qi zy iy=2100,qS ze J fK Ze Xa j6 zs X hX=.039,aS=.1,dO=.25,gU=.03;qr init(){ZA)qT(fK Za,W Za,qH W Za zn qr sample(YX,X qg){zr zu Zg,y=zu[k+1];fF[qi++]={x,y,fK Xg,qg};}qr cV(qf eS){X bv=fF[qi-1].qg Z3 qi XT){qd[x,y,w,qg]=fF Za zI i+1<qi||!eS){X gap=(bv-qg)*ar;X dj=(-w+out Zc+in Zf z5 dj>aS YA){X e=qN(gap-dj,-aa,aa)zh gw;err+=abs(e);out Xx qN((1.-hX*gU)*out Zc+hX*e,-dO YA,dO YA);in Zf=qN((1.-hX*gU)*in Zf+hX*e,-dO YA,dO YA zn}bv zk bv,qg zn qi ze}qr sync(zN ev-qS<iy)F zh eO;qS=ev;J x Xa y Xq ZA)x Xl J(out Za),y Xl J(in Za);ZA)zH zd j)W Xc=fK Xc-x Za-y Zd;J YP;ZA)aQ XQ=W XQ[p[i+1]]zw qc dE{
qw J g6=4096,h7=g6*4,g9=8192;qP U=uint64_t Yi bP{U a[8]{};qr set Yx{a[i>>6]|=U Y8(i&63 zn qr ho Yx{a[i>>6]&=~(U Y8(i&63)zn qf cm Yx qa{F(a[i>>6]>>(i&63))&1;}qf aT(qa bP&b)qa{U v ze zH<8 zP v|=Xv&b.Xv;F v!=0 zw Yi a3{bP ao,aR;U aX[16],qL;J d,bx,hd YE dH;}Yi eW{ll dc;X val;float qC;J qI,iA,k,qs;};a3 GA[g6],GB[g6];eW cq[h7],aK[g6];J cK Ze[g6],aB[g9],br,a9;bP bq Xa qG Xa jx Xa cd Xq J gy Ze Xa cnt Xq U bZ Xa op Xa table[64][256];X w Ze Xa ik Xa cZ,hl,hu=-1.25,fx=-.22,gamma=-.11,iQ=-.016 YE em;J bC=7,fQ ze X bb zy gh=89;X used=0.,jG=.862;J cC=640,cr=120,ay=12,fJ zs YV rk(J x){F em&&x?YI x:x;}ll hP zy hx zy gV zy gB zy eF zy hR ze X c6,bw;af aU;J hS Xa gT Xa iP Xa gx Ze YE dC=Z;X cv=.285,shift=0.,hh Xq qr aH(){shift=0. Zy zU){zr aU.a[rk(t)],k=rk(ix Zc);hS Zh=k;gT Zg=t;iP Zg=hS[t-1];gx[hS[t-1]]=k;}gx[hS[n]]ze ZA){X v zk cZ,w Za[gx Za]);hh Xl v;shift+=cv*(v-ik Za zn}qj X dN(YX,qa bP&r){zr gx Zg;X a=k==n||r.cm(k z2?ik Zg:cZ;X b=!x||r.cm(x)?hh Zg:cZ;F a+cv*(b-a zn YV gM(qa a3&z,J t,YX){F z.hd+z YY.cm(hS Zh)-(gT Zg<=t zn qr c4(zx YP;a3&aY=GA Zl;aY Zt aY.dH z3 aY.bx ze aK Zl={0,0.,0.f ZX 0 ZX-1};a9 zs X q=zz zl Yn g,1);hl zk Yn g,1)*bz;cZ=0.;U x=1399123439;ZA){qG Za Zt jx Za Zt bq Za Zt cd Za Zt cnt Za ze J u=p[rk(i)];op Xl em?(U(V Zj.o)<<32)+V Zj.p:(U(V Zj.p)<<32)+V Zj.o;x^=x<<13;x^=x>>7;x^=x<<17;bZ Xl x;zH zd j){J v=p[rk(j)];J r=em?E[v]Zj.e:E Zj[v].e;w Xc=(em?W[v]Zj:W Zj[v])+lround(zz ar*r)-q*r;
zc w Xc>=aa*hu||j==i z2 cd Za zC j zn ik Xl w Za[i==n?0:i+1];cZ+=ik Za;}cZ=cZ/(n z2+fx YA;aH zq zJ zd i zx u=p[rk(i)];qa eX&h=V Zj;jx[em?YI h.l:h.r]zC i);qG[zl em?YI h.r:h.l,i-cr)]zC i);zW ds=em?h.suc:h.aX Zk ds zR)aY.aR zC i)zL v:ds){J j=rk(ix[v]z5!bq Za.cm(j)){bq Za zC j);gy Zd[cnt Zd++]=i zw aY YY zC i);aY.qL^=bZ Za;}aK Zl.val=shift-dN(0,aY YY)zL t=2;t zd t)za q ze q<8 zh q)qG Zh.a[q]|=qG[t-1].a[q];U bt ze Z4){zM(j&31))aY.aX[j/32]=bt;bt+=op Zd;}Zz)XG(i<=n?op Za:0 zn}qj U qA(qa a3&g,YX zx i=k>>5,b=i*4;qz r=qz(g YY.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aX Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc g8{X cv=.41,ax=1.25;float bv Ze Xq qr init(){zG{zr zu[rk(i)],r=em?YI Xh:Xe Zv ad Zo t=n;t>=i;--t zN t<r&&!bq[t+1].cm(i)){ad+=ll(J(op Za))*J(op[t+1]>>32)-ll(J(op Za>>32))*J(op[t+1]);ad zk ad,0LL ZI ad ze bv Zh Xl float(cv*zf ax YA,hl*ad)zn}}qj X fS(qa a3&g,J t,J first){zc first>t)F 0.;X q=0. Z3 first>>6;i<=(t>>6)zg{U aA=g YY.Xf zI i==t>>6)aA&=~U(0)>>(63-(t&63))Z2(aA){q+=bv Zh[64*i+qt(aA)];aA&=aA-1 zw F q zw qj float jb(){zc br<=cC)F-1e30f;qE(cq,cq+cC,cq+br,[](qa eW&a,qa eW&b){F a.qC>b.qC;});br=cC;F cq[cC].qC;}qf optimize(z1 X bf=ag;c4 zq g8::init zq a3*au=GA,*qs=GB Zy zU zN zT br ze float dD=-1e30f zL g ze g<a9 zh g){zM(g&255)&&zT a3&z=au[g]zh gV;J f zy am ze ZF 8 zg{
U aA=z YY.Xf Yv f&&aA)f=i YQ(aA);U d=aA&jx Zh.Xf zI d){zc am||(d&(d-1))){am=ZQ qk;}am=i YQ(d zn}zc am<0 zX zc t-f>cr zN am&&am!=f zX am=f;}X jy=g8::fS(z,t,f);J d=z.d+z YY.cm(t)ZP dG Zx(YX){++hP;J nd=d-(k<=t),bd=gM(z,t,k z5 zf nd,bd)>ay)F;U a=qA(z,k)Zv fj=ll(J(op Zg))Xz;X val=-1e100;J jR=-1 Zy h=z.bx;h Z0 h=aK ZD.qs){++hx;X r=aK ZD.val+w[aK ZD.k]Zg zI r>val)val=r,jR=h;}val-=hl*fj zI z YY.cm(Y4))val+=(1.-cv)*(cZ-ik XW);J b=iP Zg zI z YY.cm(b))val+=cv*(cZ-hh Zm z5 t==n)val+=w Zg Zl-dN(k,z YY);X j8=dC?nd+cv*(bd-nd):X(zf nd,bd));float bj=val+jy-(k<=t?g8::bv Zh Zg:0.f)+aa*j8*(gamma+iQ*j8)Zk fJ&&((k==t&&z.dH)||(k==hS Zh&&!z.hd)))bj=1e30f zI bj<dD)F;cq[br++]={aK[jR].dc+fj,val,bj,jR,g,k,nd}zI br==h7)dD=jb(zn zI am){zc z.aR.cm(am)&&qG Zh.cm(am))dG(am ZI{ZF 8 zg{U aA=z.aR.Xf&qG Zh.Xf Yv aA)Y zI hu>-9.){U jt Zo h=z.bx;h Z0 h=aK ZD.qs)jt|=cd[aK ZD.k].Xf zI i==f/64)jt|=U Y8(f&63);aA&=jt;}qp(aA zx k=i YQ(aA);aA&=aA ZQ dG(k zn}}}zM br zi jb zq gB+=br Zk t==n zB qX(aB ZX qH aB);a9 Zo h ze h<br zh h){qd u=cq ZD;YX=u.k;cK Zh ZD=(u.qI<<9)+k;qa a3&z=au[u.iA];bP r=z YY;r.ho(k);U qL=z.qL^bZ Zg;J eg=qL&(g9-1)Z2(aB[eg]){qd&bf=qs[aB[eg]-1]Zk bf.qL==qL&&!memcmp(&bf YY,&r,qH r)zB eg=(eg z2&(g9-1 zn zM aB[eg]){a3&y=qs[a9];aB[eg]=++a9;y=z;y.qL=qL;y YY=r;y.hd=gM(z,t,k);y.d=u.qs;y.bx=ZQ y.dH=!y.d;y.aR.ho(k);ZF cnt Zg zg{J v=gy Zg Za Yv r.aT(bq[v]))y.aR zC v zn za i=(k>>5)ZR i<=n/32 zg y.aX Za-=op Zg;}
a3&y=qs[aB[eg]-1];u.qs=y.bx;y.bx=h;u.val-=dN(k,r);aK ZD=u;}swap(au,qs zn++eF;c6=-1e90;J at=ZQ ZF br zg zc cq Za.val>c6&&Yn c+cq Za.dc<=B)c6=cq Za.val,at=i zI at<0 zi af cP=qq;cP.a[rk(n)]=zu[rk(cq[at].k)]Zy i=n-1,h=cq[at].qI;i;--i zx z=cK Za ZD;cP.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cP.qK Zn cP Zw>ag+1e-14){++hR;ad=cP;ag=cP.qg zq bw YU(Q+100000*(n-1)zn zD}qf cs=Z;qr f8(X ak){zM cs&&ak>=.25){aU=ad;cs=qm zw qr final(z1 X qo=zj Zk qo+.004 Ye)F;qq=ad;Z6 bb=0. Yv cs)aU=qq;zG{zr Xi;bb+=zf i-le(x),120)+zf ri(x)-i,120 zn bb*=.5/n zI bb>gh)F;X a2=qo+(qn-qo)*(bb>53?.55:.92);X hr=sqrt(480./n)*qN(sqrt((a2-qo)/.49),.25,1.1);J qQ=qN(J(cC*hr),64,1800),dS ze X eL=0.;ZF bC zg{X a=zj,qB=a2-a Zk qB<.004||dS>=3 zB em=(i+fQ)&1;qq=ad;Z6 dC=i>=3;cC=qQ zI i>=2){cC=qN(J(qQ*(.72+fW()*.93)),64,2048);cr=43+aV(137);hu=-.95-.55*fW zq gamma=-.038-.14*fW zq fx=-.095-.215*fW zq iQ=-.004-.018*fW(ZS eL>0 zN qB<eL*74 zB cC zQ cC,J(zf 3000.,qB*.82/eL))zn X dm=ag Yv optimize(a2)zB X eu=(zj-a)/cC;eL=eL?.4*eL+.6*eu:eu zI ag>dm+1e-14)dS ze qv++dS;}used+=zj-qo zw qc ih{X qg Xa hT;X im(J t){F qN(.83*qg Zh,-.65 YA,.65 YA zn qr jK(J t,X qs){X y zk 0.,qs)-zl 0,-W[zu Zh][zu[t+1]]);X a=qN(y,-2. YA,2. YA);hT+=.0017*(a-hT);qg Zh+=.116*(a-hT-qg Zh zn}qc as{J c1=1,gk=5;X dR=.09,iz=.35,gG=.14,hL=.69 Zv gn,gv,fZ,eI Yi f3{cQ bh,other;J bA,qQ,qi;X aG,hd YE bm;qr reverse(zZ h2&dK){dK.je(qQ);J a=bh.a,b=bh.b,c=bh.c,d=bh.d;
cQ m{a,a+d-c,a+d-b,d ZX{}};m.hq zq m.apply zq za i:{a,b,c,d})Xb;--b8::qi zw;}J eG=7;X iB=.275,jD=.067,ji=.94;X jC=.47,jX=.59,eQ=.024,fg=.32;X gc=1.,jO=.50,jf=1.012,eC=2.3,eu=.8;J jw=9,ir=43,ge=40,gF=3;qc eT{qw J K=4;J a5 Xa aS Xa aM,hW Xa target Ze Xa bR Xq J q,cF[K]Xa ql[K]YE cR Yx{ZM<Xn zM a5 Zd){a5 Zd Yy F qm zw ZM<Xn aS Zd=aM zI cR(a5 Zd)){a5 Zd Yy F qm zw F Z;}qf gK(qf){zG{a5 Xl hW Xl bR Za ze zK=i ZR j zd j){zr Xi,y=zu Zd zI aJ Xg||Xe<=Y9 l)target Za[bR Za++]=j zw za i=n;i;--i){++aM;cR(i zn q Y0 zc a5 Za)hW[a5 Za]Yy qv++q Zk q>K||q<2 zi q Y0 zM a5 Za){ql[q]ze zK Yy j;j=hW Zd)cF[q][++ql[q]]=zu Zd zh q;}F qm zw qc ia{qP f2=qz char;qw X fE=-1e90;qw J ax=80000000;J d[4],x[4]Xa ch Xa r Xa O[4]Xa P[4]Xa lo[4]Xa hi[4]Xq J gL[4][4]Xa qu[4]Xa cV[4]Xa beg Xa L Xa H Xq J j7 Ze Xa bO Ze Xa aM Ze Xa fM Xa qB[4][4]Xa qO[4][4]Ze Yi j4{J r zy m zy c ze unique_ptr<X[]>fc;unique_ptr<J[]>eB;unique_ptr<f2[]>trace;qr reserve(XF t){zc r<a)fc.qF(),fc.qF(new X[r=a]z5 m<b)eB.qF(),eB.qF(new J[m=b])Zk c<t)trace.qF(),trace.qF(new f2[c=t]zn}d8;X a Ze Xa b Ze Xa z Ze Xa w Ze Xa co;J hZ,aw,iX,used;qj X eU(Yc k,J y){F co*(ll(O Za[d Za]-O Za Zg)*Y9 p-ll(P Za[d Za]-P Za Zg)*Y9 o zn qr iY(J el zx id[]={0,1,2,3};ZF eT::q zg zH<i zP zc eT::ql[id Za]>eT::ql[id Zd])swap(id Za,id Zd);
ZF 4 zg{d Xl i<eT::q?eT::ql[id Za]:0 zL u zs u<=d Za zh u){J y=x XS=eT::cF[id Za]Zj;ch Zf Yy r Zf=u;O XS=O Za[u-1]+Y9 o;P XS=P Za[u-1]+Y9 p zw ZF 4 zg{za u zs u<=d Za zh u YZ x XS;lo XS zk Y9 l,lo Za[u-1]z2 Z1 4 zP gL Xc Zj=gL Xc[u-1]zL p:Y9 aX)gL Za[ch[p]]Zj zk gL Za[ch[p]]Zj,r[p]zn hi Za[d Za]=n zL u=d Za;u;--u)hi Za[u-1]zQ V[x XS].r,hi XS)ZQ}J m Y0{J y=Xi;fM Zf=i zI ch Zf)beg[++m]Yy}beg[m+1]=n ZR z4<4 zh j zx k Zo u ze u<=d Zd zh u){zc u>el)lo Zd Zj zk lo Zd Zj,fM[x Zd[u-el]]z5 u+el<d Zd)hi Zd Zj zQ hi Zd Zj,fM[x Zd[u+el+1]]-1)Z2(k<d Zl&&gL Zl Zd[k+1]<=u)++k;qu Zd Zj=gL Zd Zl Zj;cV Zd Zj=k zw zJ<4 zg z4<4 zP zc i!=j zx a zy b Zo u ze u<=d Za zh u){qp(a<=d Zd&&(hi Zd Ys<lo XS||a<gL Xc Zj))++a Z2(b<d Zd&&lo Zd[b+1]<=hi XS&&gL Zd Za[b+1]<=u)++b;qB Xc Zj=a;qO Xc Zj=b zw J l zy h ze zF<=m zg{qp(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Z2(l<d Zl&&hi Zl[l]-l<i)++l;L Za zk l,beg[zl 0,i-el)]-i);H Za zQ h,beg[zf m,i+el)+1]-1-i zn X g zk 1,Yn g);co=g*bz ZP al Zx(J u,J v){F E Zj[v].g-zz g*E Zj[v].e;}Zy v zs v zd v){X qQ=al(x[ch[v]][r[v]-1],v)zL u ze u zd u)w Zj[v]=al(u,v)-qQ;}za u ze u zd u)ZM<=d Zl Yk){a Zj Zg=w[x Zl Zg]Zj;b Zj Zg=w Zj[x Zl Zg];z Zj Zg=eU(0,k,u zn}qP D2[[gnu::vector_size(16)]]=X;qP I2[[gnu::vector_size(16)]]=Yp;qj D2 load(qa X*p){D2 v;qT(&v,p,16);F v;}qj I2 gt(qa ll*p){I2 v;qT(&v,p,16);F v;}qj qr store(qr*p,zW v){qT(p,&v,16 zn qj D2 mx(D2 x,D2 y){F x>y?x:y;}
X bs(J el,af&out,z1 aw=iX=used=hZ ze zM eT::gK(Z)||eT::q>4){hZ=2;F fE;}iY(el);J K=d Zl Zq A=d Y7 Zq B=d YM Zq C=d[3]Zq sz=B*C*K;d8.reserve(4*sz,A*B*C,zf ax,A*sz));X*fc=d8.fc.get zq J*eB=d8.eB.get zq f2*trace=d8.trace.get zq qX(aM,-1,qH aM);J v[4]Yt dy[]={0 ZX C,1}zL&u=v Y7;u<A zh u)za v2=qB Y7 YM Zj;v2<=qO Y7 YM Zj zh v2){v YM=v2 Zy v3 zk qB Y7[3]Zj,qB YM[3][v2]),e zQ qO Y7[3]Zj,qO YM[3][v2]);v3<=e zh v3){zM(iX++&1023)Yu Ye){hZ zs F fE;}v[3]=v3;J h=u+v2+v3;J l=L ZD,p=H ZD,id=v2*C+v3;zJ<4 zg{J j=v Za;l zk l,zl qu Xc,lo Xc-h));p zQ p,zf cV Xc,hi Xc-h)ZS l>p)Y zI aw+p-l+1>ax){hZ=3;F fE;}eB[u*B*C+id]=aw-l;f2*iL=trace+aw;aw+=p-l+1 Zv hY Xq qX(hY+l ZX(p-l z2*qH(ll));X*gN=fc+id*K;J qS[]={0,x Y7 Zj,x YM[v2],x[3][v3]};zJ<4 zg{X*b4=gN+i*sz Yv v Za){fill(XK z5!h)b4 Zl ze Y;}J j=v2-(i==2),k=v3-(i==3)Zk aM Zd Zg!=u-(i==1)){fill(XK);Y;}J ll zk l,j7 Zd Zg),rr zQ p,bO Zd Zg)Zk ll>rr){fill(XK);Y;}fill(b4+l,b4+ll,fE);fill(b4+rr Zq b4+p Zq fE);J y=qS Za;X f Zo c zs c<i zh c)f+=eU(c,v[c],y);X d1=i==1?0:w[qS Y7]Zf,d2=i==2?0:w[qS YM]Zf,d3=i==3?0:w[qS[3]]Zf;X*gW=gN-dy Za*K;J k0=ll;zb;k0<rr;k0+=2 zx k=k0;D2 e0=load(gW+k)+load(a Zf+k),e1=load(gW+sz+k)+d1,e2=load(gW+2*sz+k)+d2,e3=load(gW+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b4+k,e+load(z Zf+k)+f);store(hY+k,gt(hY+k)|(t<<(i*2))zn za k=k0;k<=rr Yk){
X e0=gW Zg+a Zf Zg,e1=gW[sz+k]+d1,e2=gW[2*sz+k]+d2,e3=gW[3*sz+k]+d3;X p0 zk e0,e1),p1 zk e2,e3);J t=((p1>p0)<<1)ZH b4 Zg zk p0,p1)+z Zf Zg+f;hY Zg|=t<<(i*2 zn}gN[l]=h?fE:0.;iL Zl=hY[l]zL k=l ZR k<=p Yk){X e0=gN XW,e1=gN[sz+Y4]+b[qS Y7]Zg,e2=gN[2*sz+Y4]+b[qS YM]Zg,e3=gN[3*sz+Y4]+b[qS[3]]Zg;X p0 zk e0,e1),p1 zk e2,e3);iL[k-l]=hY Zg|((p1>p0)<<1)ZH gN Zg zk p0,p1 zn++used;aM[v2][v3]=u;j7[v2][v3]=l;bO[v2][v3]=p zw X ad=fE;J h=ZQ ZF 4 zg zc fc[(i z2*sz-1]>ad)ad=fc[(i z2*sz-1],h=i zI h<0){hZ=4;F fE;}ZF 4 zg v Xl d Za;out=qq zL t=n;t;--t zx where=eB[(v Y7*B+v YM)*C+v[3]]+v Zl;
#line 474 "HarborCargo-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zk 1,Yn g),jN=Z7 g-Yn g-co*(Z7 c-Yn c)-g*zz(Z7 e-Yn e);F jN zw qc ia{J cr=8,dT,hR,all;X i2,er YE i1(zx cO[4],c Y0{zr ad.Xf,j ze zb;j<c zh j zx z=cO Zd zI aJ Yb Zc||V Yb.r<=Xh zB}zc j==c zN c==4 zi cO[c++]=x zw zD}qr fO(z1 X qu=zj zI qu+.01 Ye||!i1())F;qq=ad;zM eT::gK(Z))F;J aw zs ZF eT::q zg aw*=eT::ql Za ZR J el=aw<(qn-qu)*25.e6?n:zf n,cr);J dS ze ZF 20&&dS<2 Yu+.005<qn zg{af out;X bw=bs(el,out,qn-.003 z5 hZ)qk zh dT;all+=el==n Zk bw>1.e-8&&Z7 c<=B&&out Zw>ag ZN){X bf=ag;qq=out;qV()zh hR;dS ze er YU(Q+100000.*(n-1)ZI{zc el==n zB el zQ n,el*2)zh dS zw i2=zj-qu zw qc bV{qP Bits=Zr;X qg(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)zl 1,g)))-c*bz-zz r;}qf fY(af&p){Bits used;zG{zr p.Xf XU used Zc||Xh>i||Xe<i||(Xt&~used).any()zi used zC x zn F p.c<=B;}}qc b9{qw J M=10,T=Yg M Yi eA{J a,b,o,p,qu,l,r;}Yi b2{ll c;J g,r,cD;}Yi ii{J cD,v;}Yi h4{J m zy L[M],R[M],bq[M],dA[M];eA q[M];aO bw[M][M]Zv a8,ex[M][M];J dv,dw,jz[M+1]Zv O[T],P[T],ck[T],ij;J b5[M],qy[M+1];};J hK,ci,gg,i9,cU,fZ,ip;X aG,dr YE iZ(h4&d,ZT Yo aW,J qR){ZZ m=d.m=aW zm zI m<2||m>M Yj bi Xa qC Xa fI XI ek Xw fill(bi,bi+N,-1);ZF m zg{J t=aW Za zI t<1||t+qR-1>n||(i&&aW Xj+qR>t)zi zr ZG Zh,y=ZG[t+qR-1];bi Xx bi Zf Yy d.q Xl{x,y,XE+(qR>1?Y9 o:0),XD+(qR>1?Y9 p:0),t,zl Xh,Y9 l-qR z2,zf Xe,Y9 r-qR z2};d.dA Xl i&&aW Xj+qR==t;}
Z4 zx z=ZG Zd;qC Yb=j YE fixed=bi Yb<0;fI Zd=fI Xp+(fixed?V Yb.o:0);ek Zd=ek Xp+(fixed?V Yb.p:0);}d.a8=a.c;d.dv=a.g;d.dw=a.e;d.ij Zo x ze x<m zh x){qd&u=d.q Zc;J l=u.l,r=u.r,ke Zo z zs z zd z)zc bi Yb<0){zc b6[u.a]Yb||b6[u.b]Yb)l zk l,qC Yb z2 Zk aJ[u.a]Yb||aJ[u.b]Yb)r zQ r,qC Yb-qR);}Z5 bi Yb!=x&&(b6[u.a]Yb||b6[u.b]Yb))ke|=Yg bi Yb;d.bq Xx ke;d.L Xx l;d.R Xx r;d.ij+=u.p Zy k ze k<m Yk){ZZ t=aW Zg;d.ex Zg Xx ll(fI[t-1])*u.p+ll(ek[n]-ek[t+qR-1])*u.o;Xm={0,0};zM d.dA Zg)Xm=Xm+E[ZG[t-1]][u.a]Zk k+1==m||!d.dA[k+1])Xm=Xm+E[u.b][ZG[t+qR]]Zk l<=t&&t<=r)d.b5 Zg|=Yg x;}d.a8-=d.ex Zc Zc;d.dv-=d.bw Zc Zc.g;d.dw-=d.bw Zc Zc.e Zk d.dA Zc){qd e=E[d.q[x-1].b][u.a];d.dv-=e.g;d.dw-=e.e;}ZE ze y<x zh y)d.a8-=ll(d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.ck Zl ze ZZ g4=(Yg m)-1 Zy qy zs qy<=g4 zh qy){zr zp(qz)qy),k=qy^(Yg x)ZP&u=d.q Zc;d.O[qy]=d.O Zg+u.o;d.P[qy]=d.P Zg+u.p;d.ck[qy]=d.ck Zg Zy v=k;v;v&=v-1){zW y=d.q[zp(qz)v)];d.ck[qy]+=zf ll(u.o)*y.p,ll(y.o)*u.p zn}F d.a8>=0&&d.dv>=0&&d.dw Z0}qf cH(qa b2&a,qa b2&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dG(zS b2>&v,b2 a,J ax){YF b:v)zc cH(b,a)){++cU;F Z;}size_t n ze YF b:v)zM cH(a,b))v[n++]=b;v.resize(n)Zk ax>0&&n>=size_t(ax)){qd key=[](qa b2&q)->X{F.000015*q.g-zz q.r-Y2*bz;}ZP it=min_element(v zt v YB[&](qd x,qd y){F key(x)<key(y zn)Zk key(*it)>=key(a)){++ip;F Z;}*it=v.back zq v.pop_back()zh ip;}zD}
qf bs(af&out,ZT Yo aW,X qn,J ax,J qR=2){qa X qu=zj zI qn-qu<.003 zi h4 d{}Yv iZ(d,a,aW,qR))F Z zh hK;ZZ m=d.m,g4=(Yg m)ZQ zS zS b2>>h((Yg m)*m);zS ii>a6{{0,-1}};a6.reserve(4096);X qQ=a Zw,ad=qQ;J bQ ze b2 cS{}ZP push Zx(J qy,J x,b2 q){zc qy==g4){X aL=bV::qg(Y2,q.g,q.r z5 aL<=ad ZN)F;ad=aL;bQ=a6 zm;a6 zV{q.cD,x});cS=q;}qv{qd&iq=h[qy*m+x]Yv dG(iq,q,ax))F;a6 zV{q.cD,x});q.cD=J(a6 zm)ZQ iq zV q);}}Zv dk[M][M+1]Zt zH<m zP{dk Zd[m]=Yf 55 zL k=m ZQ k Z0--k)dk Zd Zg=(d.b5 Zg&(Yg j))?zf d.ex Zg Zd,dk Zd[k+1]):dk Zd[k+1];}qd fp Zx(J qy,YX,J y,J x,J rem,b2 v){qd e=Xm zI k&&d.dA Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ex Zg Zc+d.O[qy]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zv lower=d.ck[rem]+(d.O[qy]+d.q Zc.o)*d.P[rem]Zy d0=rem;d0;d0&=d0-1){lower+=dk[zp(qz)d0)][k+1]zI v.c+lower>B)F;}zc v.c+lower<=B){++i9;push(g4^rem,x,v zn}Zy x ze x<m zh x)zc(d.b5 Zl&(Yg x))&&!d.bq Zc)fp(0 ZX 0,x,g4^(Yg x),{d.a8,d.dv,d.dw,0})YE f0 z3 za qy zs qy<g4 zh qy){zc zj Ye||a6 zm>195000){f0=Z;qk;}J qB=d.b5[zE(qz)qy)]&~qy,k=zE(qz)qy z5!qB zX++gg Zy i=qB;i;i&=ZO){zr zp(qz)i z5 d.bq Zc&~qy zX ZZ rem=g4^(qy|(Yg x))Zy b=qy;b;b&=b-1){J y=zp(qz)b);ZC v:h[qy*m+y])fp(qy,k,y,x,rem,v);}}}ci+=f0;aG+=zj-qu;zM bQ zi out=a Zy i=m XT){zM bQ zi qa qd z=a6[bQ];qa qd q=d.q[z.v];Z7 a[aW Za]=Y3 zI qR>1)Z7 a[aW Za+1]=q.b;bQ=z.cD;}Z7 qK Zn bQ||Z7 c!=cS.c||Z7 g!=cS.g||Z7 e!=cS.r||!bV::fY(out)zi++fZ;dr zk dr,ad-qQ);zD}}qc ez{
qw J ha=11 Yi h1{J to;float aq;}Yi g5{J n;J a[9];X v;}Yi d5{z6 at;X aq;};J io,eN,fo,hn,gm,fV,f4;X aG,dr;X qg(X G,ll eU,qa aO&e){F e.g-G*(bz*eU+zz e.e zn zS d5>dL(ZT J cj,X a2){qa X G zk 1,a.g),jB=cj==0?.88:cj==1?.23:1.41;J P XI O Xw za k zs k zd k){zr ZG Zg;P Zg=P XW+XD;O Zg=O XW+XE;}zS pair<float,J>>qW;array<zS h1>,N>d6 ZP bF Zx(Yc j){qa zr ZG Za,y=ZG Zd Zv o=O Xp,p=P[n]-P Zd Zk i<j)o-=XE;qv p-=XD Zv hc=ll(O Xj)*XD+ll(P[n]-P Za)*XE;F o*XD+p*XE-hc;};zG{zM(i&7)Yu>=a2 zB qa zr ZG Za;qa qd bf=E[ZG Xj]Zc+E Zc[ZG[i+1]];zS h1>v;zK=Xh;j<=Xe zP zc abs(i-j)>1){ZZ l=ZG Xp,r=ZG[j+1],y=ZG Zd;qa qf a0=l&&Xu[l],b0=r&&Xt[r]Zk(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zX qa qd e=E[l]Zc+E Zc[r]-bf;X aq=qg(G,bF(i,j),e)+(1-jB)*G*bz*bF(i,j)-14500.*(a0+b0);aq+=cj==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j))Zk aq>-45000.)v zV{j,float(aq)});}qd e9=[](qd a,qd b){F a.aq>b.aq;}Zk v zm>ha){qE(v zt v YO+ha,v YB e9);v.resize(ha zn zM v zR){sort(v zt v YB e9);qW ZV(-v Zl.aq,i);d6 Xl qU(v zn}J fu zQ 27,J(qW zm)z5 J(qW zm)>fu)qE(qW zt qW YO+fu,qW zv);qW.resize(fu)YN(qW zt qW zv);zS d5>out,bf ZP dG Zx(qa g5&b,X aL){z6 at(b.a,b.a+b.n)YN(at zt at zv);aL+=480.*b.n;ZC&u:bf)zc u.at==at){u.aq zk u.aq,aL);F;}bf zV{qU(at),aL});}ZP cmp=[](qd a,qd b){F a.v>b.v;};ZC[_,u]:qW)zc zj<a2){zS g5>bo{{1,{u},0.}},qs;float jP=-95000.f;
za d zs d<=7&&!bo zR Yu<a2 zh d){qs Zs YF b:bo)ZC[j,aq]:d6[b.a[d-1]]){zc j==u&&d>=3){++hn;dG(b,b.v+aq);Y;}zc d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<jP zX g5 v=b;v.a Yw=j;v.n=d ZR v.v+=aq;qs zV v)zh fo;}zc qs zm>11){qE(qs zt qs YO+11,qs YB cmp);qs.resize(11 zn bo.swap(qs);}}qd qC=[](zW a,zW b){F a.aq>b.aq;}YN(bf zt bf YB qC);ZZ bO=min<J>(17,bf zm);gm+=bf zm;ZF bO zg{zc zj>=a2 zB zc i<8)out zV bf Za);zK=i ZR j<bO zP{z6 v;set_union(bf Za.at zt bf Za.at YB bf Zd.at zt bf Zd.at YB back_inserter(v))Zk v zm<5||v zm>b9::M||v==bf Za.at||v==bf Zd.at zX qf dup=Z;YF z:out)zc z.at==v){dup z3 qk;}zM dup)out zV{qU(v),.56*(bf Za.aq+bf Zd.aq)+2500.})Zk out zm>=27 zB}zc out zm>=27 zB}sort(out zt out YB qC);F out;}qf fO(af&out,ZT J cj,z1 qa X qu=zj zI n<31||qn-qu<.025 zi++io ZP a9=dL(a,cj,zf qn-.010,qu+.047)z5 a9 zR)F Z zh eN;af ad=a YE good=Z;YX ze ZC&[v,r]:a9){zc zj+.004 Ye||k>=10)qk Yk zh fV;af p zI b9::bs(p,a,v,zf qn,zj+.018),19,1)&&p Zw>ad Zw ZN){ad=p;good=qm zh f4;}}aG+=zj-qu;zM good zi out=ad;dr zk dr,ad Zw-a Zw);zD}}qc ca{qw J jj=6 Yi cA{J i zy j zy k zy fh zy fi ze ll al ze aO g{};X qC=-1e90;}Yi jo{cA a[jj];J n ze};J iO,ci,gH,i6,dW,fG,dr,gR;Yp fV,cK,rej;X bw,aG;qr qx(jo&b,cA x){YX zQ b.n,jj-1 z5 b.n==jj&&x.qC<=b.a Zg.qC)F Z2(k&&x.qC>b.a XW.qC)b.a Zg=b.a XW,--k;b.a Zg=x;b.n zQ jj,b.n z2;}aO qB(ZT Yc j){F E[ZG Xj][ZG Zd]-E[ZG Xj][ZG Za];}
aO qO(ZT Yc j,J w){F E[ZG[j+w-1]][ZG[i+w]]-E[ZG[i+w-1]][ZG[i+w]];}cA f9(ZT qa ll*O,qa ll*P,Yc j,J w){ll q=O[i+w-1]-O Xj,r=O[j+w-1]-O Xp,p=P[i+w-1]-P Xj,s=P[j+w-1]-P Xp Zv eU=(r-q)*(P Xp-P[i+w-1])+(p-s)*(O Xp-O[i+w-1])+r*p-q*s;aO e=qB(a YT j)+qO(a YT j,w)+qB(a,j,i)+qO(a,j YT w);F{i,j,w,J(r-q),J(s-p),eU,e};}qf ga(cA a,cA b){za i:{a.i,a.j})zK:{b.i,b.j})zc i<j+b.k&&j<i+a.k)zD F Z;}pair<ll,aO>iH(ZT cA x,cA y){ll c=x.al+y.al;aO e=x.g+y.g;J L YM={x.i,x.j},R YM={y.i,y.j}ZP iw Zx(J a0,J a1,J b0,J b1){F E[ZG[a1]][ZG[b1]]-E[ZG[a1]][ZG[b0]]-E[ZG[a0]][ZG[b1]]+E[ZG[a0]][ZG[b0]];}Zy p ze p<2 zh p)za q ze q<2 zh q){ZZ i=L[p],j=R[q],sign=(p==q?1:-1)Zk i<j){c+=ll(sign*x.fh)*y.fi Zk i+x.k==j)e=e+iw(i+x.Y4,L[p^1]+x.Y4,j,R[q^1]);}qv{c+=ll(sign*y.fh)*x.fi Zk j+y.k==i)e=e+iw(j+y.Y4,R[q^1]+y.Y4 YT L[p^1]);}}F{c,e};}X aq(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bz-zz r;}qf fO(af&out,ZT X a2){zc n<24||zj+.009>=a2 zi++iO;qa X t=zj,g1=t+.70*(a2-t),fB zk 1,a.g),hX=zz fB,pay=fB*bz ZP L=Yh>>(),R=Yh>>zq ll O Ze{},P Ze{};zG{O Xl O Xj+V[ZG Za].o;P Xl P Xj+V[ZG Za].p;}qd bK Zx(aO e){F e.g-hX*e.e;}Zy w:{7,1,13,3,21,5,34,9}){zc w*2+1>n||zj>=g1 zX J l Xa r Xq Zr ej Xa ds Xq zJ+w-1 zd i){Xk zs r Xl n-w ZR zH<w zP{zr ZG[i+j];Xk zk Xk,Xh-j);r Za zQ r Za,Xe-j);ej Za zC x);ds Za|=Xt;}}zJ+w*2 zd i){zc(i&7)==0 Yu>=g1 zB J z=w>=5?1:0;
zK zk i+w Zq Xk);j<=r Za zP{zc i<XB||i>r Zd||(ds Zd&ej Za).any()zX++fV;cA q=f9(a,O,P YT j,w);X v=bK(q.g)-pay*q.al;Y1(qB(a YT j));qx((*L)Za Yb,q);Y1(qB(a,j,i));qx((*L)Zd Yb,q);Y1(qO(a YT j,w));qx((*R)[i+w-1]Yb,q);Y1(qO(a,j YT w));qx((*R)[j+w-1]Yb,q);}}}X bf=a Zw,ad=bf ZN YE fZ=Z Zy k zs k<n Yk){zc(k&7)==0 Yu+.0007>=a2 zB ZC&a0:(*R)Zg)ZC&a1:(*L)[k+1])ZF a0.n zg zH<a1.n zP{cA x=a0.Xf,y=a1.Xv Zk ga(x,y)zX++cK ZP[eU,e]=iH(a,x,y);qa ll c=a.c+eU Zk c>B zX qa qf m0=a.c+x.al>B||aq(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<bf ZN;qa qf m1=a.c+y.al>B||aq(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<bf ZN;zM m0&&!m1 zX qa X v=aq(c,a.g+e.g,a.e+e.e z5 v<=ad zX af q=a ZP i4 Zx(cA z){ZF z.k zg swap(Y3[z.i+i],Y3[z.j+i]zn;i4(x);i4(y);q.qK Zn q.g!=a.g+e.g||q.e!=a.e+e.e||Y2!=c){++rej;Y;}Zr aS YE bm z3 zG{zr Y3 Za zI Xh>i||Xe<i||(Xt&~aS).any()){bm=Z;qk;}aS zC x);}zM bm zX ZZ width zk x.k,y.k);dr zk dr,width);gR zk gR,2*(x.k+y.k));dW+=m0&&m1;fG+=a.c+x.al>B||a.c+y.al>B;ad=v;out=q;fZ z3}}++ci Zk fZ){++gH;bw zk bw,ad-bf zn aG+=zj-t;F fZ;}}

qr ed(X qn zN zj Ye)F;qq=ad;Z6 iC zq b8::init zq ZF 4096 zg{cL Xl-log(-log((i+.5)/4096.));cL[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zn X qu=zj,dJ=iB YA;ZA)Xb;J cb zy b7 ze ll fy zy jZ zy i3 zy jQ zy aM ze X bo=qu Z2(qm){zc(fe&15)==0||aD-aM>=250000){bo=zj;aM=aD;}zc bo Ye)F;X YK/(qn-qu);qD qf g2=Z;zM g2&&ak>.38&&n>=39&&qn-bo>.27){g2 z3 af q Zk ez::fO(q,ad ZX zf qn-.084,bo+.164))&&q Zw>ag ZN){qq=q;qV zq Z6 zH zd j)aQ[zu Zd]=W[zu Zd][zu[j+1]];}XO)F;YK/(qn-qu);}qD qf fH=Z;zM fH&&ak>.60&&n>=31&&qn-bo>.29){fH z3 af q YE got=ca::fO(q,ad,zf qn-.14,bo+.107));
#ifndef SEAM_BLOCKS_KEEP
zc got&&q Zw>ag ZN){qq=q;qV()zh ca::i6;Z6 ZM zd k)aQ[zu Zg]=W[zu Zg][zu[k+1]];}
#endif
XO)F;YK/(qn-qu);}dE::f8(ak z5 dE::bC&&ak>=dE::jG){af current=qq;X bf=ag;ia::fO(qn);dE::final(qn);qq=ag>bf+1e-12?ad:current;Z6 ZA)Xb;dE::bC ze XO)F;YK/(qn-qu zn eY r{};r.ae=aV(n z2;J jY=(eG&2)?aV(gF):3 Z1 jY zh j zx d=aV(n z2 ZP w=[](YX){F W[zu Zg][zu[k+1]];}zI w(d)<w(r.ae))r.ae=d;}++fe;J lo=n,hi ze J cg=(eG&2)?jw+aV(ir):4+aV(14);cQ a6[64];zZ h2 dK;copy_n(zZ iR,2,zZ bE)ZP cW Zx(J e){zr zu[e],y=zu[e+1];J*p=&W Xg;dK.dm(*p,-zZ S*(1+zZ bo)zn;X T=(eG&1)?dJ:aa*(iB*(1.-ak)+.006*ak);af hy,hC=qq;X hB=qq Zw,hH=ag;X ei=-1e100;J aF ze as::f3 ah{};YW h6 wait{},er{}YE bN=Z,d9=Z,ka=Z,ey=Z,contains=Z YE c9=Z,bJ=Z zL k ze k<cg Yk){r.beta=(k+1==cg)?0.:ji+fW()*(jf-ji);r.eR=aa*jD*(1.-jO*ak)*fW zq r.ee=Yn g*bz;zZ bo=k;r.c4(wait,k+2<cg,k);r.scan Zn k&&bB&&a6 XW.b==a6 XW.c&&zZ bE Zl&&aV(100)<dX){qd p=&a6 XW Zk bB>1){bF<1>(r,p);bF<-1>(r,p ZI zc Z9 1)bF<1>(r,p);qv bF<-1>(r,p ZS aV(100)<eM&&((Z9 1)?bF<1>(r):bF<-1>(r)))++eE zI k)ih::jK(r.ae,r.ap)Zk ah.bm){qP qc as zh gn;X cT=ah.aG+zl 0.,r.ap)YE back=cT+dR YA<ah.hd+ih::im(ah.bA z5 c1==2)back=back&&k<=2 Zk c1==3)back=back&&ak>.42 zI back){++gv;ah.reverse(dK);wait=er;bN=ka;d9=ey;--k;c9 z3 r.qU=ah.other;r.qs=ah.bA;r.ap=ah.hd;r.qM=-1.e100 zh ah.qi;}ah.bm=Z;}zc r.ap<-1e10 zB X qA=Yn qg zq J gq=dK.used;zZ bo=k;er=wait;ka=bN;ey=d9;bN|=d9;cQ q=r.qU;a6 Zg=q;q.hq zq
cW(Y3);cW(q.b);cW(q.d z5 q.b!=Y2)cW(Y2);lo zQ lo,Y3);hi zk hi,q.d);q.apply()zh ev ZP c7 Zx(J i zx&w=W[Xi][zu[i+1]];dK.dV(w);aQ[Xi]=w;};c7(Y3);c7(q.d);c7(Y3+q.d-Y2 z5 q.b!=Y2)c7(Y3+q.d-q.b);qV zq r.ae=r.qs Zk(YW c1&1)&&k+1<cg)d9=wait.apply(q,r.ae);X val=Yn qg zq b8::sample(r.ae,val)Zk val>ei){hy=qq;ei=val;aF=k ZR bJ=c9;contains=bN zI c9)++as::fZ;}zc as::c1&&ah.qi<as::gk&&r.ap-r.qM<as::hL YA&&k+1<cg){X aG=(val-qA)*ar zI aG<r.qM-as::gG YA){ah.bh=q;ah.other=r.bu;ah.qQ=gq;ah.aG=aG;ah.bA=r.aH;ah.hd=r.qM-as::iz*r.eR*3.;ah.bm=qm zw zc(ev&63)==0||aD-aM>=250000){bo=zj;aM=aD zI bo Ye zB}zc eG&4){X du=(val-hB)*ar-zf 0,W[zu[r.ae]][zu[r.ae+1]])Zk(YW c1&4)&&k+1<cg)du+=wait.hG Zn du<-(fg YA+eC*T)&&!ah.bm)qk zw dK.je Zn b8::qi)b8::cV(b8::qi>=cg)zh b7 Zk aF&&ei>hB+T/ar*hA[Z9 65535]){qq=hy zI ei!=hB){++cb;jZ+=aF;}qv++jQ Zk ag>hH){++fy zI contains)++YW gu zI bJ)++as::eI zw qv{++i3;qq=hC;}zc(eG&1)&&b7>=ge){X target=jC*pow(1.-ak,gc)+eQ;dJ=qN(dJ*exp(eu*(target-X(cb)/b7)),.004 YA,jX YA);cb=b7 ze}zc(eG&8)&&qq Zw<ag-24.*T/ar){qq=ad;lo ze hi=n;}zc hi>lo zN(hi-lo)*12>n)Z6 qv bL(lo Zq hi)Z3 lo;i<=hi zg Xb;}b8::sync(zn}qc jp{qP qc dE;J cF Xa eb Xa es Xa first Ze Xa ht[g6*8]Zv c2 Xa dT,aw,e8,jc;bP by Ze Yi ig{ll qg;U qL;J aU,k;}ac[g6*2];J cf(J t,qa bP&ao zx d=t ZQ zb;;zx b=first Zh Yw,cw ze ZF 8 zg cw+=__builtin_popcountll(ao.Xf&by Zm.Xf);J qi=t-1-(b-es Zm)+cw zI qi==es Zm)F b zI qi<0||qi>=d)F 0;d=qi zw
qf bs(X qn,J ax,qf az,ll bn){++dT;a3*au=GA,*qs=GB;a3&aY=au Zl;aY Zt J qC Xa l Xa o Xa p Xa freq Xw zG{cF Za Yy o Xl az?Xd p:Xd o;p Xl az?Xd o:Xd p;}sort(cF Zq cF+n Zq[&](ZB){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});ZA){cnt Za ze bq Za Zt qG Za Zt by Za Zt}U bt zy cu=479811351 Zv da=dZ;op Zl Y0{zr cF Za;qC Zc Yy eb Xl az?YI Xh:Xe;Xk=az?YI Xe:Xh;++freq[eb Za];qG[Xk]zC i);by[eb Za]zC i z5!(i&31))aY.aX[i/32]=bt;op Xl(U(p Zc)<<32)+o Zc;da+=ll(J(bt))*p Zc;bt+=op Za;cu^=cu<<13;cu^=cu>>7;cu^=cu<<17;bZ Xl cu;aY YY zC i);aY.qL^=bZ Za;}zG{zr cF Za;c2 Za ze z4<i zh j YZ cF Zd zI eb Za<=XB||(az?b6 Xg:aJ Xg))c2 Za+=o Zc*p Zf-o Zf*p Zc;}da+=c2 Za;zW qI=az?XR Xo Zk qI zR)aY.aR zC i)zL y:qI){J j=qC Zf Yv bq Za.cm(j)){bq Za zC j);gy Zd[cnt Zd++]=i zw freq Za+=freq Xj;es Xl i-freq Za Z1 8 zP{qG Za.Xv|=qG Xj.Xv;by Za.Xv|=by Xj.Xv zw zc da>bn zi za t=n;t;--t)za d ze d zd d)first Zh Yw=es Zh<=d?t:first[t+1]Yw;Zz)XG(i<=n?op Za:0 zn J qi=1,sz=8 Z2(sz<8*ax)sz*=2;aK Zl.dc=da zL zU zN zT J eV ze ll dD=bn;qX(ht ZX sz*qH(J))ZP dt Zx(){++jc;qE(ac,ac+ax,ac+eV,[](qa ig&a,qa ig&b){F a.qg==b.qg?a.qL<b.qL:a.qg<b.qg;});dD=ac[ax].qg;eV=ax;qX(ht ZX sz*qH(J))Z1 eV zh j zx u=ac Zd.qL&(sz-1)Z2(XY)u=(u z2&(sz-1);XY=j+1 zw zL g ze g<qi zh g){zM(g&63)&&zT qd&z=au[g];J b=cf(t,z YY)zh aw;ZF 8 zg{
U qy=z.aR.Xf&qG Zh.Xf&by Zm.Xf Z2(qy zx k=i YQ(qy);qy&=qy-1 zh e8;U a=qA(z,k)Zv bH=ll(J(op Zg))Xz-c2 Zg Zv v=aK[g].dc+bH zI v>dD zX U qL=z.qL^bZ Zg;J u=qL&(sz-1)Z2(XY){qd&bf=ac[XY-1]zI bf.qL==qL){bP x=z YY,y=au[bf.aU]YY;x.ho(k);y.ho(bf.k);zM memcmp(&x,&y,qH x)zB}u=(u z2&(sz-1 zn zM XY){XY=++eV;ac[eV-1]={v,qL,g,k};}Z5 v<ac[XY-1].qg)ac[XY-1]={v,qL,g,k}zI eV==ax*2)dt(zn}}zM eV zi zc eV>ax)dt zq qi=eV Z1 eV zP{qd u=ac Zd;YX=u.k;cK Zh Zd=(u.aU<<9)|k;aK Zd.dc=u.qg ZP&y=qs Zd;y=au[u.aU];y.qL=u.qL;y YY.ho(k);y.aR.ho(k)zL d ze d<cnt Zg zh d){J v=gy Zg Yw Yv y YY.aT(bq[v]))y.aR zC v zn za d=(k>>5)ZR d<=n/32 zh d)y.aX Yw-=op Zg;}swap(au,qs zn af q=qq Z3 n,h ze i;--i zx z=cK Za ZD;Y3[az?YI i:i]=cF[z&511];h=z>>9;}q.qK Zn Y2!=aK Zl.dc||Y2>bn zi qf aS Xw zG{zr Y3 Za Yv x||x>n||aS Zc||Xh>i||Xe<i zi ZE Xo)Xs z3}qq=q;qV zq zD}qr find(z1 za ax:{128,1024,4096})za r ze r<2 zh r){zc ai||zj Ye)F;bs(qn,ax,r,ax==128?an.c:B zn}}qc jq{qP qc dE YE iM(Yo p,J*qA,J*bW,X qn,af&res){qw J Q=11;J n0=p zm,q zy l[Q]Yt a[Q]Xa o[Q]XI cB XI aB XI dp Ze[Q]Zt U bT[Q],hF zs{qP qc eT;zJ<=n0 Zp{a5 Xl hW Xl bR Za ze zK=i ZR j<=n0;j ZJ aJ[Yr[p Xj]][Yr[p Xp]])target Za[bR Za++]=j;}za i=n0;i;--i)++aM,cR(i);zJ<=n0 Zp zc a5 Za)hW[a5 Za]Yy zJ<=n0 Zp zM a5 Za zN q==Q zi zK Yy j;j=hW Zd YZ Yr[p Xp];
o[q][l[q]+1]=o[q][l[q]]+Y9 o;a[q][l[q]++]=y;}q++zw J first XI da Xa qW Ze zL k ze k<n0;k zY{zc k)cB Zg=cB XW+(p Zg!=p XW z2 zI k&&cB Zg!=cB XW)first[cB Zg]=k;aB[cB Zg]=k;zr Yr[p Zg];da Zc ze qW Xx n0 ZQ qp(da Zc<n0&&!cd[da Zc].cm(x))da Zc++Z2(qW Zc>=0&&!cd[qW Zc].cm(x))qW Zc--;}zc q<2 Yj m=cB[n0-1],D zy jl[Q][Q];Xy{bT Xl hF zI hF>(~U(0))/(Xk z2 zi hF*=Xk ZR zH<i;j zY jl Xc=D,D+=(Xk z2*(XB z2 Zy k:p)ZE ze y<Xk;y ZJ b6[Yr Zg][Xf Zf])dp[Yr Zg]Xl y ZR}qa ll f1=Yf 60 Zk ll(D)*(m z2>1300000||m>12||ll(n0 z2*D>4500000 Yj qQ[Q],qR ze Xy qQ Xl qR,qR+=Xk ZR Yl d((m z2*D),f((m z2*D),al(m*qR*q),mu(al zm)Zv hM Xw qd cN Zx(J b,Yc s,J j){F((b*qR+qQ Za+s)*q+j zn ZP dy Zx(YX,Yc s,J j,J t YZ Xf YS ZP&x=V Zf YE fail=dp Zf Zd>t||zl{s+t,da Zf,first[cB Zg]})>zf{s+t+n0-Xk-XB,qW Zf,k});F 4000000000LL*fail+ll(o Za YS+qA Zg+(q-1)*o Zd Zh)*x.p+ll(bW Zg)*x.o;}zL b ze b<m;b zY{J v=aB Zm;J gp=bW[v]-bW[v+1],go=qA[v+1]-qA[v];Xy{ll x Zo z zs z<=Xk;z zY{qd&u=V[Xf[z-1]];x+=ll(gp)*u.o-ll(go)*u.p XX j)al[cN(b YT z,j)]=-x zw}J bC=m?20:0 Zy it ze it<=bC;it zY{fill(d zt d YB f1);fill(f zt f YB f1);fill(mu zt mu YB f1);zJ<q Zp zH<i;j++zx w=XB Zq h=jl Xc;d[h+D*m+Xk*w+XB]=f ZD Zo b=m;b Z0 b--)za s=Xk;s Z0 s--)za t=XB;t Z0 t--zx r=h+D*b+s*w+t,k=aB Zm Zv&v=d[r]Zk b<m)v=d[r+D]+al[cN Xr]+al[cN(b,j,t,i)]zI s<Xk)v zQ v,d[r+w]+dy(k YT s,j,t));
zc t<XB)v zQ v,d[r+1]+dy(k,j,t YT s)ZS it<bC)za b ze b<m;b zY ZL<=Xk;s zY za t ze t<=XB;t zY{J r=h+D*b+s*w+t,k=aB Zm,u=cN Xr,v=cN(b,j,t,i z5 s<Xk)f[r+w]zQ f[r+w],f[r]+dy(k YT s,j,t))Zk t<XB)f[r+1]zQ f[r+1],f[r]+dy(k,j,t YT s))Zv z=f[r]+al Zj+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZD;mu Zj zQ mu Zj,z);mu[v]zQ mu[v],z ZS zT}za b=m ZQ b Z0 b--zx dP=aB Zm ZR Yl u(qR),cE((q z2*(dP z2,f1),gz(cE);Xy ZL<=Xk;s zY{zH<q;j ZJ j!=i)u[qQ Za+s]-=al[cN Xr];}J W=dP ZR cE Zl=gz[q*W]Zo k ze k<q;k zY ZE ze y<=dP;y++zx a=k*W+y,z=(q-k)*W+y zI cE Ys!=f1)ZL<=zf l Zg,dP-y);s zY cE[a+W+s]zQ cE[a+W+s],cE Ys+u[qQ Zg+s]z5 gz Yb!=f1)ZL<=zf l[q-1-k],dP-y);s zY gz[z-W+s]zQ gz[z-W+s],gz Yb+u[qQ[q-1-k]+s]zn hM Zm=hM[b+1]+cE[q*W+dP]zI it==bC zX Xy ZL<=Xk;s zY{ll h=f1 Zy v ze v+s<=dP;v ZJ cE[i*W+v]!=f1&&gz[(i z2*W+dP-s-v]!=f1)h zQ h,cE[i*W+v]+gz[(i z2*W+dP-s-v]z5 h==f1 zX ll hT=h+u[qQ Za+s]-cE[q*W+dP]XX j)hT+=mu[cN Xr]XX j){YX=cN Xr Zv z=(hT/q-mu Zg)/(m z2;al Zg+=z zI abs(al Zg)>(Yf 45)zi}}}}Yl().swap(f);Yl().swap(d);Yl js((n0 z2*D);zJ<q Zp zH<i;j zY{J w=XB Zq h=jl Xc zL k=n0 ZQ k Z0 k--zx b=cB Zg,jF=aB Zm==k&&b<m Zy s=Xk;s Z0 s--)za t=XB;t Z0 t--zx r=h+D*k+s*w+t ZP get Zx(ZB){F js[D*(k z2+h+x*w+y]+(jF?al[cN(b YT x,j)]+al[cN(b,j,y,i)]:0LL zn Zv z=get(s,t)Zk k==s+t+n0-Xk-XB)z+=4000000000000LL;
zc s<Xk&&cd Zg.cm(Xf YS)&&dp[Xf YS]Zd<=t)z zQ z,get(s Zq t)+dy(k YT s,j,t))Zk t<XB&&cd Zg.cm(Xv Zh)&&dp[Xv Zh]Za<=s)z zQ z,get(s,t z2+dy(k,j,t YT s));js[r]=z zw zc zT}qh b2{ll aG;U key;J qS,aU;};zS b2>b4={{0 ZX 0,-1}};J ht zQ n0+2,19);z6 index(Yg ht);zS pair<ll,J>>cX={{0,0}};J eV ze qp(!cX zR){pop_heap(cX zt cX zv)ZP[f,g]=cX.back zq cX.pop_back Zn b4[g].qS<0 zX b4[g].qS=~b4[g].qS Yv(++eV&255)&&zT b2 qq=b4[g];J x[Q],k zy fB ze Xy x Xl Yn key/bT Za%(Xk z2,k+=x Za,fB+=o Za[x Za]zI k==n0){res=an Z2(k)res.a[p[--k]]=~b4[g].qS,g=b4[g].aU;zD}Xy zc x Za<Xk){J y=Xf[x Za]Yv cd Zg.cm(y)zX qf ok z3 zH<q;j ZJ x Zd<dp Zf Zd)ok=Z;zM ok zX U key=Yn key+bT Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z2(XM&&b4[XM].key!=key)h=(h z2&((Yg ht)-1)Zv eU=Yn aG+ll(fB+qA Zg)*Y9 p+ll(bW Zg)*Y9 o Yv XM zN b4 zm>=200000){F Z;}XM=b4 zm;b4 zV{Yf 60,key ZX 0}zn J id=XM ZP&u=b4[id]zI u.qS<0||u.aG<=eU zX u={eU,key,y,g};J z0=k+1==n0?m:cB[k+1],h0=D*(k z2 Zv iD=eU*(q-1)+hM[z0]zh x Za Zy z zs z<q;z zY zH<z;j zY iD+=js[h0+jl Yb Zd+x Yb*(XB z2+x Zd];--x Za Zk cX zm>=450000 zi cX ZV(-iD,id);push_heap(cX zt cX zv zn}F Z;}ll aw,e8;J iK,gf YE jH(Yo p,X qn zx m=p zm zI m<=1)zD J qC Xa qA Xa bW Xa lo Xa hi Xq bP all;zG qC[Yr Za]=i Zy i:p)all zC Yr Za);U qL zy random=37499816439ULL Z1 m zP{zr Yr XP,l=Xh,r=Xe;bq Zc Zt ZE Xo)zc YJ(y))bq Zc zC y);qv l zk l,qC Zf z2;
ZE:XR)zM YJ(y))r zQ r,qC Zf-1);lo Xx l;hi Xx r zL t ze t<m zh t)zc l<=p Zh&&p Zh<=r)cd Zh zC x)Yz<<13 Yz>>7 Yz<<17;bZ Xx random;qL^=random;}J o zy w Y0 zM YJ(Yr Za))w+=V[Yr Za].p Z3 1,t ze i zd i){zr Yr Za Zk YJ(x)){qA Zh=o;bW[t++]=w;}qv o+=XE,w-=XD;}af q zI iM(p,qA,bW,qn,q))goto gs;{bP hp Ze={}zL z:p YZ Yr Yb zL h:p){zr Yr ZD Zk y==x||hi Zc>hi Zf||b6 Xg||b6 Zf Zc zX qf ok z3 za a:Y9 suc)zc YJ(a)&&!Xu Ys&&lo Ys<=hi Zc){ok=Z;qk;}zM ok zX J a=Y9 o-XE,b=XD-Y9 p Zv d=ll(Y9 o)*XD-ll(XE)*Y9 p zI a<0||b<0 zN d<=0||m>96 zX za YG n&&d>=0 zh t)zc t!=x&&t!=y zx hg=YJ(t)?lo Zh:qC Zh,bO=YJ(t)?hi Zh:qC Zh Zk bO>zl lo Zc,lo Zf)&&hg<hi Zc)d+=zf 0LL,ll(a)*V Zh.p+ll(b)*V Zh.o zn}zc d>0||(d==0&&x<y))hp Zf zC x ZS zT}qh gJ{bP ao;U h;J bx Zv val;};zS gJ>a,b;zS qz>trace;qD J ew[Yg 17];J qu Xq a.assign(1,gJ{all,qL ZX 0});trace Zs za t ze t<m zh t){qu Zh=trace zm zI qu Zh>12000000 zi qX(ew ZX qH ew);b Zs zH<(J)a zm zP{zM(++aw&63)&&zT qd&u=Xv;bP aR Zy z ze z<8 zh z){U f=u YY.a Yb&cd Zh.a Yb Z2(f YZ z YQ(f);f&=f ZQ zM u YY.aT(bq Zf))aR zC y zn}za z ze z<8 zh z){U f=aR.a Yb Z2(f){J y=z YQ(f);f&=f-1 zI aR.aT(hp Zf))Y zh e8 Zv qg=u.val+ll(u.bx+qA Zh)*Y9 p+ll(bW Zh)*Y9 o;bP ao=u YY;ao.ho(y);U h=u.h^bZ Zf;J id=h&131071 Z2(ew[id]){qd&v=b[ew[id]-1]zI h==v.h&&!memcmp(&v YY,&ao,qH ao)zB
id=(id z2&131071;}zM ew[id]zN b zm==65536 zi b zV{ao,h,u.bx+Y9 o,Yf 61});ew[id]=b zm;trace zV 0 zn YX=ew[id]-1 zI qg<b Zg.val)b Zg.val=qg,trace[qu Zh+k]=(j<<9)|y zw}zc b zR zi a.swap(b zn q=an Zy i=m-1,k ze i Z0--i){qz h=trace[qu Za+k];Y3 XQ=h&511;k=h>>9 zw gs:q.qK zq J aS Xw zG{zr Y3 Za XU aS Zc||Xh>i||Xe<i zi ZE Xo)Xs zs}zc Y2<an.c){qq=q;qV(zn zD}qr fO(z1 zS zS J>>bp(1);zG bp Zl zV i)Z2(!bp zR Yu<qn){qd p=qU(bp.back());bp.pop_back zq J m=p zm,a zy b zy ad ze ZF m zg{J lo=n,hi ze zK Yy j<m zP{qd&v=V[Yr XP];lo zQ lo,v.l);hi zk hi,v.r)Zk i&&lo<=p Xj zB zc j+1<m&&hi>=p[j+1]zX J d zQ j+1-i,m-Z8+i z5 d>ad)ad=d,a=i,b=j+1 zw zc ad){bp ZV(p YO+a,p YO+b);p.erase(p YO+a,p YO+b);bp zV qU(p)ZI{++iK Z1 m zP cd Zd Zt gf+=jH(p,qn zn}}}qc jr{J cU ze qf bH(ZB){F Xe<Y9 l||(Xu&b6 Zf).any(zn qr fO(){zO){cU+=erase_if(XR,[&](J y){F bH(x,y zn);erase_if(Zb aX,[&](J y){F bH(y,x zn zn}}qc SP{qh bU{J O,P;z6 v;};J jL,jS,fN YE qA(qa bU&a,qa bU&b){F ll(a.P)*b.O>ll(b.P)*a.O;}zS zS J>>ce(Zr ao,qf hm){zS zS J>>z Z2(ao.any()){size_t x=ao._Find_first zq ao.qF(x);z ZV(1,x)ZP&v=z.back zq zb size_t i ze i<v zm zg{J u=v Za ZP qy=b6 Zj|aJ Zj;qy=(hm?qy:~qy)&ao;ao^=qy;zb size_t y=qy._Find_first zq y<N;y=qy._Find_next(y))v zV y);}}F z;}qf bs(Yo fA,zS bU>&out,z1 zc zT++fN zI fA zm==1){zr fA Zl;out zV{XE,XD,{x}});zD}
Zr qy zL x:fA)qy zC x)ZP z=ce(qy,qm)YE cn=z zm>1;zM cn){z=ce(qy,Z z5 z zm==1 zi sort(z zt z YB[](Yo a,Yo b){F aJ[a.front()][b.front()];})zh jS;}qv++jL;YF v:z){zS bU>p Yv bs(v,p,qn)zi ZC&j:p){out zV qU(j))Z2(!cn&&out zm>=2&&qA(Z7 back(),out[out zm-2])){bU b=qU(Z7 back());Z7 pop_back zq qd&a=Z7 back zq a.O+=b.O;a.P+=b.P;a.v.insert(a.v YB b.v zt b.v zv);}}}zc cn)stable_sort(out zt out YB qA);zD}qf jJ(af&q,z1 zO)zc Xh>1+(J)Xt.qi()||Xe<n-(J)Xu.qi()zi z6 z(n);iota(z zt z YB 1);zS bU>fb;zM bs(z,fb,qn)Yj p zy at Xw YF b:fb)za x:b.v){at Xx++p;Y3[p]=x;}zc p!=n zi zO zN at Zc<Xh||at Zc>Xe zi ZE:XR)zc at Zc>=at Zf zi}q.qK zq zD}qr dY(zN n<20)F;af z zI jJ(z,zj+.014)&&z.c<=B){qq=z;qV(zn}}

qc av{qP Bits=ZU Zr Yi dF{Bits set;J ql,jh,u,v;}Yi hb{J fC zy dn zy aZ=-1,fD zy iS zy fX zy dB zy bad zy cM zy gX zy eP zy jM ze Yp i0 ze Bits fP{};};qD Bits pa Xa pb Xq qD hb aP;qD qf df(af&z){Bits aS zL k zs k<=n;k zY{zr z.a Zg XU aS Zc||Xh>k||Xe<k zi ZE Xo)Xs z3}z.qK zq F z.c<=B;}qD ZU zS dF>fD(ZT zA b){ZU zS dF>out;pa Zl.Z6 pb Zl.Z6 zJ<=n Zp{pa Xl pa Xj;pb Xl pb Xj;pa Za zC ZG Za);pb Za zC b.Xf zn J hz[]={5,3,7,1,9,4,6,2,8}zL eJ:hz zx t=ZU qN(n*eJ/10,1,n-1)zL h:{0,ZU zl 1,n/32),ZU zl 1,n/14)})za s:{1,-1}){zM h&&s<0 zX J u=ZU qN(t+s*h,1,n-1),v=ZU qN(t-s*h,1,n-1)zL w ze w<2;w zY{Bits q=w?(pa Zj|pb[v]):(pa Zj&pb[v]);YX=(J)q.qi Zn k<2||k>n-2||q==pa Zg||q==pb Zg zX qf dup=Z;YF m:out)zc m.set==q){dup z3 qk;}zM dup)out zV{q,k,w,u,v}zn}}F out;}qD qf cM(af&out,zA fv,zA hv,X qn,qf cc=qm,qf jT=Z,qf iT=Z){aP={}zI n<5||zj+.0003 Ye zi af a=fv,b=hv,q=fv Yv df(a)||!df(b)||ZU equal(ZG Zq ZG+n Zq b.a z2 zi qd ms=fD(a,b);aP.fD=(J)ms zm;X cf=cc?-1e88:a Zw+1e-14 YE ok=Z;J seq ze YF m:ms zN zj+.00025 Ye zB YX=m.ql;qa Bits&set=jT?((seq++&1)?pb Zg:pa Zg):m.set;J fl=(J)ZU zf(set^pa Zg).qi(),(set^pb Zg).qi())/2;aP.fC=ZU zl aP.fC,fl)zL l ze l<2;l zY za r ze r<2;r++zx i zy j=k;zA aX=l?b:a,&gz=r?b:a zL YG n;t zY{zr aX.a Zh,y=gz.a Zh zI set Zc)Y3[++i]=x Yv set Zf)Y3[++j]=y;}++aP.iS;aP.i0+=2*n zI i!=k||j!=n){++aP.bad;Y;}
qf kh z3 J aF Zo YG n;t zY{zr Y3 Zh;kh&=Xh<=t&&t<=Xe;aF+=x!=ZG Zh;}zM kh)Y zh aP.fX;q.qK Zn Y2>B)Y zh aP.dB Zk aF<2 zX aP.dn=ZU zl aP.dn,fl);X qg=q.qg zq zM cc&&qg<=a Zw+2e-14)Y zI iT zN fl<aP.aZ||(fl==aP.aZ&&qg<=cf+1e-14)zX}Z5 qg<=cf+1e-14 zX af v=q Yv df(v)||v.g!=q.g||v.e!=q.e||v.c!=Y2){++aP.bad;Y;}cf=q.qg zq out=q;ok=qm zh aP.cM;aP.gX=k;aP.eP=m.jh;aP.aZ=fl;aP.jM=l*2+r;aP.fP=set zw F ok;}}

qc aC{qh eA{J t,cJ,g,e Zv c;}Yi dF{eA a Xq J gQ,x,at;}Yi ie{J qB zy qO zy kb zy gV zy bad zy iJ zy over zy jk zy seam zy li zy ri ze};qD dF menu YM[3];qr jg(dF&m,zA p,J at,J fg,qf qB){J lo=qB?1:fg Zq hi=qB?fg:n,x=p.a[at],qQ=qB?fg:fg ZR m.gQ zs m.at=at;m.x=x;m.a Zl={at,p.a[qQ]ZX 0,0}Zy iu:{-1,1}zx a Xq copy_n(p.a,n+2,a)Zv c ze aO d{}Z3 at,j;(j=i+iu)>=lo&&j<=hi;i=j){J u zQ i,j),y=Xv,a0=a Zj,b=a[u+1]zI j<Xh||j>Xe||i<Y9 l||i>Y9 r||b6 Zm[a0]zB c+=ll(V Zm.o)*V[a0].p-ll(V[a0].o)*V Zm.p;d=d+E[a[u-1]]Zm+E Zm[a0]+E[a0][a[u+2]]-E[a[u-1]][a0]-E[a0]Zm-E Zm[a[u+2]];swap(a Zj,a[u+1]);m.a[m.gQ++]={j,a[qQ],d.g,d.e,c};}}}qr ct(af&z,J p,J t zN p<t)rotate(z.a+p,z.a+p Zq z.a+t z2 zI p>t)rotate(z.a+t,z.a+p,z.a+p+1 zn}qc aj{qP I=__int128_t Yi dd{aC::eA x;J at;I wt;X aL;}Yi View{J raw YM{},hy YM{},width zy kd zy kf zy ff zy hard ze};qr front(zS dd>&v){sort(v zt v YB[](ZY a,ZY b){qd&p=a.x,&q=b.x zI p.cJ!=q.cJ)F p.cJ<q.cJ zI p.c!=Y2)F p.c<Y2 zI p.g!=q.g)F p.g>q.g zI a.wt!=b.wt)F a.wt<b.wt;F a.at!=b.at?a.at<b.at:p.t<q.t;});zS dd>out;Z7 reserve(v zm);z6 a4;zS I>ft;ZF J(v zm);zx j=i ZR qp(j<J(v zm)&&v Zd.x.cJ==v Za.x.cJ)++j;a4 Zs za k Yy k<j;k zY a4 zV v Zg.x.g)YN(a4 zt a4 zv ZW);a4.erase(unique(a4 zt a4 zv),a4 zv);ft.assign(a4 zm Zq I Y8 120);
za k Yy k<j;k zY{ZY p=v Zg;J a=J(lower_bound(a4 zt a4 YB p.x.g ZW)-a4 YO)ZR I da=I Y8 120 zL t=a;t;t-=t&-t)da zQ da,ft Zh z5 da<=p.wt zX out zV p)zL t=a;t<J(ft zm);t+=t&-t)ft Zh zQ ft Zh,p.wt zn i=j;}v.swap(out);}qh g7{J p,lo,hi Zv hk,hj;};qD J dg zy gj zy fk zy hO zy eK ze qr fw(zS dd>&c3,qa zS dd>&other,zA r,J fg,J aN,J c1,X a2){zc c3 zm<2||other zR||zj+.00014>=a2)F;ZZ l0=r.a[fg],r0=r.a[fg+1];J at Xq fill_n(at,N,-1);zS g7>hp;ZC&w:other){qd&v=w.x zI at[v.cJ]<0){at[v.cJ]=J(hp zm);hp zV{v.cJ,v.g,v.g,v.c,v.c}ZI{qd&t=hp[at[v.cJ]];t.lo zQ t.lo,v.g);t.hi zk t.hi,v.g);t.hk zQ t.hk,v.c);t.hj zk t.hj,v.c zn}qd de Zx(ZB zN aN)swap(x,y);F E Xg+E[l0][r0]-E Zc[r0]-E[l0]Zf;}ZP iv Zx(ZY wa,ZY wb zN((++dg)&15)==0 Yu+.00010>=a2 zi zW p=wa.x,&q=wb.x zI c1==1&&p.cJ!=q.cJ zi qf bm=Z;YF o:hp zN r.c+Y2+o.hk>B)Y zI p.c>Y2&&r.c+p.c+o.hj>B zi aO cx=de(p.cJ,o.p),cy=de(q.cJ,o.p);J gd=p.g+cx.g-q.g-cy.g;J b0=r.g+p.g+cx.g Zk b0+o.lo<=0||r.g+q.g+cy.g+o.lo<=0 Yj g=gd>=0?b0+o.hi:b0+o.lo;I w=wa.wt-wb.wt+I(B)*(cx.e-cy.e z5 I(500000)*B*gd<w*g zi bm z3}zc bm){gj++;fk+=p.cJ!=q.cJ;hO+=p.g<q.g;eK+=p.c>Y2;}F bm;}YN(c3 zt c3 YB[](ZY a,ZY b){F a.aL!=b.aL?a.aL>b.aL:a.x.c!=b.x.c?a.x.c<b.x.c:a.at!=b.at?a.at<b.at:a.x.t<b.x.t;});zS dd>qB;qB.reserve(c3 zm)Zy ix ze ix<J(c3 zm);ix zY{ZY x=c3[ix]zI zj+.00014>=a2){qB.insert(qB YB c3 YO+ix,c3 zv);qk;}qf ea=Z;ZC&z:qB)zc iv(z,x)){ea z3 qk;}zc ea zX
qB.erase(remove_if(qB zt qB YB[&](ZY z){F iv(x,z zn),qB zv);qB zV x zn c3.swap(qB);}

}qc gI{qD J bY=2 Yi ic{J a,b,c,d;}Yi cG{aC::eA p;ic z;J gC,tag2;X key;}Yi h8{J kg zy jI YM{},front YM{},ff zy bad zy g3 zy jU ze};qD X key(qa aC::eA&p,zA r){F X(p.g)/r.g-p.c*bz-zz p.e;}qr gen(zS cG>&v,zA r,ZT YX,J aN,ZZ*hw,J ax,qf jd,z1 J ix Xa cnt Zo i=aN?k+1:1;i<=(aN?n:k)Zp zc(hw[r.Xf]>k)!=aN)ix[cnt++]Yy sort(ix,ix+cnt,[&](Yc j){zr abs(hw[r.Xf]-i),y=abs(hw[r.Xv]-j);F x!=y?x>y:i<j;});cnt zQ cnt,ax);J ep=aN?k+1:k;v zV{{0,r.a[ep]ZX 0,0},{0 ZX 0,0}ZX 0,0})Zy h ze h<cnt;h zY{aC::dF z;aC::jg(z,r,ix ZD,k,aN==0);z4<z.gQ;j zY{qd p=z.Xv;v zV{p,{ix ZD,p.t ZX 0},r.a[ix ZD]ZX key(p,r)}zn}zM jd||cnt<2||v zm<2)F;J ql=v zm;z6 ac(ql-1);iota(ac zt ac YB 1)YN(ac zt ac YB[&](ZB){F v Zc.key!=v Zf.key?v Zc.key>v Zf.key:x<y;});J bO[5],nt Zo hE ze hE<2&&nt<5;hE zY za id:ac){qf ok z3 zH<nt;j ZJ id==bO Zd||(!hE&&v[bO Zd].gC==v[id].gC))ok=Z zI ok)bO[nt++]=id zI nt==5 zB}zH<nt Yu+.00016<qn;j zY{cG m=v[bO Zd];af p=r;aC::ct(p,m.z.a,m.z.b);J where Xq zJ<=n Zp where[p.Xf]=i Zy h ze h<cnt;h++YZ r.a[ix ZD]zI y==m.gC zX aC::dF z;aC::jg(z,p,where Zf,k,!aN)zL b zs b<z.gQ;b zY{qd p2=z.a Zm;p2.g+=m.p.g;p2.e+=m.p.e;p2.c+=m.p.c;v zV{p2,{m.z.a,m.z.b,where Zf,p2.t},m.gC,y,key(p2,r)}zn}}}qf dL(af&r,ZT YX,J ax,qf iI,qf dt,X qn,h8&v){zc k<1||k>=n||r.c>B||r.g<=0 Yj cN Xq zJ<=n Zp cN[ZG Za]Yy zJ<=k Zp v.kg+=cN[r.Xf]>k Yv v.kg zi zS cG>eH YM;zS aj::dd>fr YM zL s ze s<2;s zY{gen(eH YS,r,a,k,s,cN,ax,iI,qn);
v.jI YS=eH YS zm Z1 J(eH YS zm);j zY{qd&t=eH YS Zd;fr YS zV{t.p,j,aj::I(500000)*t.p.c+aj::I(B)*t.p.e,t.key}ZS dt)aj::front(fr YS);v.front YS=fr YS zm YN(fr YS zt fr YS YB[](qa aj::dd&x,qa aj::dd&y){F x.aL!=y.aL?x.aL>y.aL:x.at<y.at;}ZS dt&&bY&&1LL*fr Zl zm*fr Y7 zm>=(bY==2?1024:0)){aj::fw(fr Zl,fr Y7,r,k ZX 2,qn);aj::fw(fr Y7,fr Zl,r,k,1,2,qn);v.front Zl=fr Zl zm;v.front Y7=fr Y7 zm;}X ad=r.qg zq qa cG*x=nullptr,*y=nullptr Zv bc ze J bg zy be zy l=r.a Zg,rr=r.a[k+1];ZC&i:fr Zl zN zj+.00009 Ye zB ZC&j:fr Y7 zN(++v.ff&255)==0 Yu+.00007 Ye zB qd&p=i.x,&q=j.x Zv c=r.c+p.c+Y2 zI c>B zX qd d=E[p.cJ][q.cJ]+E[l][rr]-E[p.cJ][rr]-E[l][q.cJ];J g=r.g+p.g+q.g+d.g,e=r.e+p.e+q.e+d.e zI g<=0 zX X nv=log(X(g))-c*bz-zz e zI nv<=ad+1e-13 zX ad=nv;x=&eH Zl[i.at];y=&eH Y7[j.at];bc=c;bg=g;be=e zw zM x zi af z=r;v.jU=J(r.c+x->p.c>B||r.c+y->p.c>B);ZC*t:{x,y}){qd&m=t->z zI m.a){aC::ct(z,m.a,m.b);v.g3++;}zc m.c){aC::ct(z,m.c,m.d);v.g3++zw zM av::df(z)||z.c!=bc||z.g!=bg||z.e!=be){++v.bad;F Z;}r=z;zD}}

qc db{qr i8(X st,X en){X p=en-st zI p<.04){dI(st,en,Z);ed(bD);F;}dI(st,st+.96*p,Z);af ba=ad,aY=ad zI bS&&av::cM(aY,ba,bX,en,qm,Z,qm)){gI::h8 v{};gI::dL(aY,ba,av::aP.gX,6,qm,qm,zj+.0062,v zn qq=ad=aY;ag=aY.qg zq ai z3 ed(bD);af z=ad Yv av::df(z)||z.c!=ad.c||z.e!=ad.e||z.g!=ad.g||ad Zw<ba Zw){ad=ba;ag=ba.qg(zn}}J main(){read zq an.c=Yf 62;construct(0. z5 n>1){ZF 65536 zg hA Xl log((i+.5)/65536.);ZF 8&&(!ai||i<2)zg construct(fW()*.25 z5!ai)SP::dY zq zM ai){d4::gb zq construct(0.,qm);zM ai){qq=an;gY(bD*.8 zn zM ai)h5::aE(bD*.81 z5!ai)jq::fO(bD*.26);zM ai)jp::find(bD*.68 zn qq=an;Z6 zM ai)dI(zj,bD,qm)Zk ai Yu+.002<bD){jr::fO zq qq=ad;Z6 iG(Q+n*85000.);X fr=.09;fz zq X bo=zj;db::i8(bo,bo+(bD-bo)*fr zn}qd&res=ai?ad:an;

zG printf("%d%c",res.Xf," \n"[i==n]zn
