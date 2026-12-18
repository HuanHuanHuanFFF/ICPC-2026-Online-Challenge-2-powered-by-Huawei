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
#define Zh [0]
#define Zi [t]
#define Zj (po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])
#define Zk ;zd
#define Zl ;qa
#define Zm [b]
#define Zn [u]
#define Zo ;zc
#define Zp zp zd
#define Zq [h]
#define Zr .qF(),
#define Zs .qh()
#define Zt =read zp
#define Zu .empty()
#define Zv [1]
#define Zw i-1
#define Zx .suc
#define Zy zj zc
#define Zz st.b2->
#define ZA bitset<N>
#define ZB zI!
#define ZC zH<=n/8 zN zc k zq k<256 zi k zu i=j*8+zy k
#define ZD +1;
#define ZE zG=0 ze
#define ZF out.
#define ZG ;zG=
#define ZH zl 1,
#define ZI fill(bZ+l,bZ+p zV dB)
#define ZJ -1;
#define ZK zi k
#define ZL zc s zj s<=
#define ZM zE q;i++
#define ZN qp=ag;qI zp
#define ZO [z]
#define ZP =qs;
#define ZQ <-zY S/2
#define ZR .qr()
#define ZS zc t zj t
#define ZT template<
#define ZU long long
#define ZV M x,M y
#define ZW .clear zp
#define ZX +1.e-13
#define ZY ;ll
#define ZZ .aM
#define Z0 zo qv
#define Z1 z zj z<2 zi z
#define Z2 st.
#define Z3 dX()&
#define Z4 [2]
#define Z5 .emplace_back
#define Z6 qp.
#define Z7 qd ql&
#define Z8 g==0&&n>1?-60.:log
#define Z9 =qc;
#define Ya =[&]
#define Yb {},
#define Yc ;qo
#define Yd zo zd
#define Ye zB a,
#define Yf ql&
#define Yg i+1
#define Yh beta*zm-250000,zk
#define Yi ab::
#define Yj D>0?
#define Yk ;nth_element
#define Yl ;--
#define Ym 1LL<<
#define Yn make_unique<array<array<i6,2>,N
#define Yo j-1
#define Yp ;ql
#define Yq ;qj
#define Yr u.b=u.
#define Ys qf<ll>
#define Yt qd zX&
#define Yu k-1
#define Yv am.a
#define Yw aE zP aE,
#define Yx [a]
#define Yy ;zH<
#define Yz ,i,s,j
#define YA zz zd
#define YB zj zF
#define YC zj ll
#define YD qv zd
#define YE ,0,
#define YF +n zV
#define YG (M i)
#define YH zg M
#define YI a7<qc>(ae,ae+t,ae+u);qv zc u
#define YJ [d]
#define YK =i;
#define YL ;random^=random
#define YM ;qk
#define YN ,b,
#define YO *aa
#define YP z4 zf j
#define YQ M k
#define YR <=qr zi
#define YS zr M
#define YT zj M
#define YU qh zp
#define YV p[a+1]
#define YW n+1-
#define YX bK>0?
#define YY all.ci
#define YZ M i,M
#define Y0 *p=zt
#define Y1 *64+qt
#define Y2 &&zn
#define Y3 +=100.*(exp(aj)-exp(bY))/
#define Y4 qg M
#define Y5 bV::
#define Y6 a zV
#define Y7 [r]
#define Y8 >=qr
#define Y9 ;j++
#define Xa .ap
#define Xb zc y zj y
#define Xc qg qn
#define Xd qg qa
#define Xe q.qJ=v-bx
#define Xf q.a
#define Xg f.za.
#define Xh ds*jitter
#define Xi ;qq
#define Xj (1)<<
#define Xk Zd,
#define Xl Zd Zd
#define Xm Za Ze
#define Xn [Zw]
#define Xo V Zf.
#define Xp Zc Zf
#define Xq Za=
#define Xr a Za
#define Xs [zt Za]
#define Xt Zb r
#define Xu V Za.
#define Xv zU Zc ZZ
#define Xw Zb l
#define Xx l Za
#define Xy z Za.
#define Xz Zd zR
#define XA bH Za ZK zu j=target Za Zg zI aX Ze==ax zr
#define XB Za;
#define XC Zd Yb
#define XD [Yo]
#define XE Zb p
#define XF Za zI
#define XG [Yg]
#define XH zU Zc Zx
#define XI Zd;
#define XJ Zb o
#define XK *M(a>>32)-ll(M(a))*M(op Zg>>32)
#define XL zd ix Ze>
#define XM l Ze
#define XN k,h YN
#define XO [p Yx]
#define XP ZB aE zW M qr zP
#define XQ Yl i
#define XR M a,M b,M
#define XS ;table Ze Zg=table Ze[k&(Yu)]+
#define XT ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define XU pp YJ-pp Zm
#define XV Z2 ew
#define XW V Ze.
#define XX -=zY hE[aD]YO zI an&&h>qG-br
#define XY c.t ZO.
#define XZ index Zq
#define X0 b4(b Yz)
#define X1 a Ze
#define X2 [p Ze]
#define X3 [p Za]
#define X4 Zd=Yb
#define X5 Za Zn
#define X6 T Zh.
#define X7 ,l,r,cS,b9,k,f
#define X8 zX z(n);iota(z Zr z ZR,1)
#define X9 Zc=
#define Wa ht Zn
#define Wb Za zR
#define Wc &&ix Ze<=
#define Wd Zd Xk
#define We aS Xs=W Xs[zt XG]
#define Wf ||Xw>i||Xt<i zg
#define Wg [b+1]
#define Wh aK Xq hM Xq bH Za zj zJ=i ZD j
#define Wi *gj[Z3 65535]
#define Wj [4]Xk
#line 16 "CohortRelay-pass1.cpp"
#define J return
#define M int
#define qa double
#define qb continue
#define qc false
#define qd const
#define qe namespace
#define qf vector
#define qg inline
#define qh value
#define qi count
#define qj bool
#define qk struct
#define ql auto
#define qm push_back
#define qn void
#define qo while
#define qp cur
#define qq static
#define qr end
#define qs true
#define qt __builtin_ctzll
#define qu break
#define qv else
#define qw start
#define qx next
#define qy constexpr
#define qz size
#define qA include
#define qB last
#define qC right
#define qD before
#define qE first
#define qF begin
#define qG second
#define qH left
#define qI reset
#define qJ rank
#define qK sizeof
#define qL using
#define qM release
#define qN unsigned
#define qO assess
#define qP base
#define qQ prev
#define qR weak
#define qS hash
#define qT retain
#define qU memcpy
#define qV uint32_t
#define qW trace
#define qX memset
#define qY clamp
#define qZ delta
#define za move
#define zb uint64_t
#define zc for(M
#define zd if(
#define ze ;i<=n;++i)
#define zf <=n;++
#define zg )J qc;
#define zh ;++i)
#define zi ;++
#define zj =0;
#define zk min(
#define zl =max(
#define zm max(
#define zn cpu()
#define zo );}
#define zp ();
#define zq =1;
#define zr )qb;
#define zs M x=
#define zt qp.a
#define zu ){M
#define zv ;}}
#define zw qa qr){
#define zx =0,
#define zy __builtin_ctz(
#define zz ));
#define zA .000002*
#define zB qd ad&
#define zC J qs;
#define zD .qz()
#define zE zc i zj i<
#define zF zc i=1 ze
#define zG zc i
#define zH zc j zj j
#define zI ;zd
#define zJ zc j
#define zK zc x zq x zf x
#define zL zd!
#define zM ){zd
#define zN zi j)
#define zO zc t zq t zf t
#define zP =zk
#define zQ zc k zj k
#define zR ={};
#define zS .set(
#define zT zn>=qr zg
#define zU zc y:V
#define zV +1,
#define zW )qu;
#define zX qf<M>
#define zY ac::
#define zZ a.a
#define z1 +1)
#define z2 k,M h,M b,M e
#define z3 zG zq i
#define z4 zJ zq j
#line 16 "CohortRelay-short.cpp"
qL qe std;qL ll=ZU;qy M N=508 Zl bO=4.52;Xd zn{J clock()*(1./CLOCKS_PER_SEC zo qe hW{char ff[1<<16];zs 0,y zj Y4 qx(zM x>=y){x zj y=(M)fread(ff,1,qK ff,stdin)ZB y)J 0;}J ff[x++];}ll read(qj f=qc zu c=qx zp qo(c<=32&&c)c=qx zp ll a zj qo(c>='0'&&c<='9'){a=a*10+c-'0';c=qx(Yd f zu k=1000;a*=k zI c=='.'){c=qx zp qo(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qx(zo}}J a zv zb cz=14536031621304249141ULL;qg qV dX(){cz^=cz<<7;cz^=cz>>9;J(qV)cz;}Y4 aT(M n){J M((zb(dX())*n)>>32 zo Xd fW(){J(dX()+.5)*0x1p-32;}qk aP{M g,e;};qg aP operator+(aP a,aP b){J{a.g+b.g,a.e+b.e};}qg aP operator-(aP a,aP b){J{a.g-b.g,a.e-b.e};}qk eU{M l,r,o,p;zX aM,suc;};M n,m ZY B,c5 Zl bs;eU V XI M Q;aP E Xl;M cB Xk nt;ZA c6 Xk aR XI M dl Zd YM ad{M a Xz ll c YT g zx e zj qn qO(){c=c5;g=Q;e YC o YB{zs Xr;c+=o*XE;o+=XJ;aP s=E[a Xn]Zc;g+=s.g;e+=s.e zv qa qh()qd{J(Z8((qa)zm g,1)))-c*bs-zA e zv qp,ag,am Zl aj=-1e60 Yq al Z9 qn read(){qL hW::read;n Zt ll L Zt B Zt bs=1./B;zF{Q+=read(1);eU&h=V XB h.o Zt h.p Zt c5+=L*h.p+read()*h.o;}zF YP)E Xm.g=read(1);zF YP)E Xm.e=read(1);m Zt z3<=m zh{M u=read(),v Zt V Zn Zx.qm(v);V[v]ZZ.qm(u zo M cnt XI zF{Xu l Zt Xu r Zt zL(cnt Xq(M)V Za ZZ zD))cB[nt++]YK}zE n zh{zs cB XB Xw zl Xw,1+(M)c6 Zc.qi(zz XH){Xo l zl Xo l,Xw z1;c6 Zf|=c6 Zc;c6 Zf X9 qs ZB--cnt Zf)cB[nt++]=y zv
zG=n ZJ i>=0 XQ){zs cB XB Xt zP Xt,n-(M)aR Zc.qi(zz Xv){Xo r zP Xo r,Xt-1);aR Zf|=aR Zc;aR Zf Zc ZP}++dl[Xt]zv qn qT(){zd Z6 c<am.c)am=qp zI Z6 c<=B){qa v=Z6 qh Zp v>aj){al ZP ag=qp;aj=v zv}qe dZ{qk jP{M u,eh ZY fu;}YM Cut{qf<jP>eZ[N+2];M fA[N+2],b4[N+2],q[N+2]Xi qy M S zx T=N;qn eY(ZV,ll aE){eZ Zc.qm({y,M(eZ Zf zD),aE});eZ Zf.qm({x,M(eZ Zc zD)-1,0}zo qj bfs(){qX(fA YE qK fA);fA Zh zq q Zh YT h zx t zq qo(h<t){zs q[h++];for(Yf a:eZ Zc)zd a.fu>0&&!fA[a.u])fA[a.u]=fA Zc zV q[t++]=a.u;}J fA[T];}ll push(M x,ll aE){zd x==T)J aE Zo&k=b4 Zc;k<(M)eZ Zc zD ZK){jP&a=eZ Zc Zg zI a.fu>0&&fA[a.u]==fA Zc z1{ll z=push(a.u,zk aE,a.fu YA z>0){a.fu-=z;eZ[a.u][a.eh].fu+=z;J z zv}fA Zc zj J 0;}qn ei(){qo(bfs()){qX(b4 YE qK b4)Yc(push(S,Ym 60)>0){}}}};Cut gT;M df Xk c4 Zl pr XI qn fS(Yt s){ll O zx P=0 zi c4 Zo x:s)O+=XJ,P+=XE,df X9 c4,gT.eZ Zc.clear Zp s zD>1){gT.eZ Zh ZW gT.eZ Zd ZW zc x:s){ll z=XE*O-XJ*P Zk z>0)gT.eY(0,x,z);YD z<0)gT.eY(x,N,-z);Xv)zd df Zf==c4)gT.eY(x,y,Ym 58 zo gT.ei zp zX a,b Zo x:s)(gT.fA Zc?a:b).qm(x);zL a Zu&&!b Zu){fS(a);fS(b);J zv qa f=5.*P/(O+5.*P)Zo x:s)pr X9 f;}qn ga(){zX all(n);iota(all Zr all ZR,1);fS(all zo}qj jG(M l,M r,zw YQ=r-l+1 zI k<2||k>20 YH id X4 pr[21]=Yb ok[21]zR M a[21];zE k zh{zs zt[l+i];a Xq x;id X9 1<<i;}zE k zh{zs Xr;Xv)pr Za|=id Zf Yy k zN zd l+j>=Xw&&l+j<=Xt)ok Ze|=1<<i;}
qd M L=1<<k;qy ll gS=Ym 61 Xi ll f[1<<20]Xi M gr[1<<20]Xi qN char gh[1<<20];fill(f zV f+L,gS);f Zh zj gr Zh Zy s zj s<L-1 zi s)zd f[s]!=gS zM(s&8191)==0 Y2>qr YH v=ok[__builtin_popcount(s)]&~s Yc(v zu j=zy v);v&=v-1 zI pr Ze&~s YS t=s|(1<<j);eU&h=V[X1]ZY g=f[s]+ll(gr[s])*h.p zI g<f Zi){f Zi=g;gr Zi=gr[s]+h.o;gh Zi=j zv}zd f[L-1]==gS YH z=L-1 ZG r;i>=l XQ zu j=gh ZO;z^=1<<j;zt Xq X1;}zC}qn g1(qa qr zu hy zx l zq z3<=n Y2<qr zh{hy zl hy,V Xs.r)Zk hy==i){jG(l,i,qr);l=Yg zv Z6 qO zp qT(zo qe bN{qL Bits=ZA;qL U=zb YM Lot{U free[8]Yb aI YT qx Xk qQ Xk high zx a2 zx qJ zj qn open(){qx Zh zq zO){qx Zi=t ZD qQ Zi=t ZJ M q=t>>6;free[q]|=U Xj(t&63);aI|=U Xj q;}qQ[n+1]=n;}qn put(M x){M q=x>>6;U az=free[q]&(~U(0)<<(x&63 zz zL az){U mask=aI&(~U(0)<<(q+1 zz zL mask){high=n ZD J;}q=qt(mask);az=free[q];}M j=q Y1(az);free[q]^=az&-az ZB free[q])aI^=U Xj q;high zl high,j)zI j<=a2){--qJ zI j==a2)a2=qQ Ze;}qx[qQ Ze]=qx Ze;qQ[qx Ze]=qQ Ze;}M qw(M d zM d<=0)J 1 Yc(qJ<d)++qJ,a2=qx[a2]Yc(qJ>d)--qJ,a2=qQ[a2];J a2+1 zv;Bits bB(qd M*fy,YQ zM k<1||k>n)J{};M l=1,r=YW k;Bits iA,aM,dT;zE k zh{zs fy XF iA Zc||aM Zc)J{};l zl l,Xw-i);r zP r,Xt-i)zI l>r)J{};iA zS x);aM|=c6 Zc;dT|=aR Zc;}aM&=~iA;dT&=~iA zI(aM&dT).any())J{};M bi XC link Zd{};zF zL iA Za zM aM Za)l zl l,Xu l z1 zI dT Za)r zP r,Xu r-k);M d=aM Za?1:Xu r;link Xq bi YJ;bi YJ YK}zd l>r)J{};Lot p;p.open zp M m zx qZ Zd{}Zo b zq b zf b){
zJ=bi Zm;j;j=link Ze){p.put(dT Ze?n+1:XW l)zi m;}M h=b-k+1 ZB m||p.high<h zr
#line 77 "CohortRelay-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
zc t=1,v zj t<=r zi t){v+=qZ Zi ZB v&&t>=l)ans zS t zo J ans zv qe hT{qy M K=20;qL U=qN;M qH Xk qC Xk c1 Wd bv Zd[K],bk Zd[K],aB Xk da Zd ZY av,e9,cP;M width Yq gE(zw zF{zL(i&31)Y2>qr zg ql bB=bN::bB(&i,1)zI bB.none()YH a=1,b=n Yc(!bB Yx)++a Yc(!bB Zm)--b;qH Xq a;qC Xq b;}fill(dl,dl YF 0);zF{Xu l=qH XB Xu r=qC Za zi dl[qC Za];}zC}ll es[K]Z4[1024];qg ll at(M s,M c,M j){J c1[bv[s][c]][bv[s]Ze];}qj be(zw width YT id X4 qP X4 used zj fill(aB,aB YF 0);fill(da,da YF 0);zO){zK)zd Xw==t zu h=zy~U(used YA h==K){width=K ZD J qc;}width zl width,h z1;id X9 h;used|=1<<h;zJ=t;j<=Xt zN bv Ze Zq=x;da[Xt]|=1<<h;}aB Zi=used;used^=da Zi;}zd zn>qr||!width zg ll lower=c5;zF z4<i zN{M u=Xu o*XW p,v=XW o*Xu p;M ag=(aR Xm||Xu r<=XW l)?u:(aR Ze Za||XW r<=Xu l)?v:zk u,v);lower+=ag;c1 Xm zl 0,u-ag);c1 Ze Za zl 0,v-ag Yd lower>B zg qd M qz=1<<width,az=width/2,lo=1<<az,hi=qz>>az;M cF[K+1]=Yb bf zx dK zj zX key(qz)Yy qz zN key Ze=cF[__builtin_popcount(j)]++;zO){dK+=__builtin_popcount(da Zi);qP Zi=bf;bf+=cF[t-dK];}zd zn>qr zg qy ll gS=Ym 61;qf<qN char>d9(bf);Ys ah[]={Ys(qz,gS),Ys(qz,gS)};zX aI Z4;ah Zh Zh=lower;aI Zh.qm(0);zO zM zn>qr YH a=(t-1)&1,b=1-a;aI Zm ZW ll constant[K]Zo h zj h<width zi h)zd aB Zi>>h&1){zs bv Zi Zq,q zj Xv)zd Xo r>=t)q|=1<<id Zf;bk Zi Zq=q ZY z zj YP)zd XW r>=t)z+=c1 Zc Ze;constant Zq=z;z4<lo zN es Zq Zh Ze=es Zq Zh[j&(Yo)]+at(t,h,zy j zz
z4<hi zN es Zq Zv Ze=es Zq Zv[j&(Yo)]+at(t,h,az+zy j)zo zc s:aI Yx){zL(++av&8191)Y2>qr zg ll qh=ah Yx[s];ah Yx[s]=gS;M ak=aB Zi&~s,cX=ak&da Zi zI cX zM cX&(cX-1)zr ak=cX;}qo(ak){M h=zy ak);ak&=ak-1 zI bk Zi Zq&~s YS qx=(s|(1<<h))&~da Zi zi e9 ZY v=qh+constant Zq-es Zq Zh[s&(lo-1)]-es Zq Zv[s>>az]zI v>B){++cP;qb;}zd v>=ah Zm[qx]zr zd ah Zm[qx]==gS)aI Zm.qm(qx);ah Zm[qx]=v;d9[qP Zi+key[qx]]=h zv zd aI Zm Zu zg}ad q=qp;M s zj zG=n;i XQ zu h=d9[qP Za+key[s]];Xf Xq bv Za Zq;s=(s|da Za)^(1<<h zo q.qO Zp s||q.c!=ah[n&1]Zh||q.c>B YH qJ Xz zF{zs Xf Za ZB x||x>n||qJ Zc Wf Xv)zL qJ Zf zg qJ Zc YK}qp=q;qT zp zC}qn aF(zw zL gE(qr))J;qp=am;g1(qr)ZB al)be(qr zo}qa a5 XI qn construct(qa bT,qj iso=qc zu cnt Xk rem Xz qa i4 Zd ZY O Xk P Zd ZG n ZJ i>=0 XQ){zs cB XB O X9 XJ;P X9 XE;cnt X9 Zb aM.qz zp Yf s=Zb suc Zk s zD>1)sort(s Zr s ZR,[&](YZ j){J O Za*P Ze<O Ze*P XB})Zo y:s)zd V Zf ZZ zD==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a5 X9 i4 X9 5.*P Zc/(O Zc+5.*P Zc)+bT*(fW()-.5)zI iso)i4 X9 dZ::pr Zc+bT*(fW()-.5);rem X9 dl Zc;}zO zu aw=t,q zj qo(aw<n&&(q+=rem[aw])<aw-t z1++aw Zl key=-1.e80;M x zj YP)zL cnt Ze&&XW l<=t&&XW r<=aw&&i4 Ze>key){x=j;key=i4 Ze;}
#line 118 "CohortRelay-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
M ix Xk po Xk pp Xk bt Xk a6 XI M sl Xk sr XI aP cU XI M g2 XI Y4 le(M x){M v=bt Zc zI v)J v;v=Xw;Xv)v zl v,ix Zf z1;J bt X9 v;}Y4 ri(M x){M v=a6 Zc zI v)J v;v=Xt;XH)v zP v,ix Zf-1);J a6 X9 v;}Xc bz(M l,M r,qj qI=qc zu*a=zt ZG l;i<=r zh{zs Xr;eU&h=V Zc;ix Zc YK po Xq po Xn+h.o;pp Xq pp Xn+h.p;sl Xq i-h.l;sr Xq h.r-i;cU Xn=E[a Xn]Zc;zL qI){zc u:h ZZ)a6 Zn Zy u:h Zx)bt Zn zj}}cU Y7=E[a Y7][a[r+1]];}qn qI(){qX(bt YE qK bt);qX(a6 YE qK a6);bz(1,n,qs zo qg qj shift(M b,M c,M d){zL d)zC M*z=d>0?sr:sl;M h=abs(d);zJ=b ZD j<=c zN zd z Ze<h zg zC}qg qj j2(XR d){zd b==a z1 J ri(zt Zm)>=d ZG b;i>a XQ zM sr Za<d-b zg zJ:V Xs Zx)XL b Wc d zg}zC}qg qj eh(M a,M c,M d){zd c+1==d)J le(zt YJ)<=a ZD zG=c ZD i<=d zh{zd sl Za<c-a zg zJ:V Xs ZZ)XL a Wc c zg}zC}qk cs{M a YN c,d ZY dc;aP dx;qg qj ok()qd{zd b==c zM b-a<=d-c)J j2(a YN d)&&shift(c,d,a-b);J eh(a,c,d)&&shift(a YN d-c zo J j2(a YN d)&&eh(a,c,d)&&shift(b,c,d-c-(b-a)zo Xc ge(zu Y0 zI b==c){dx=E XO[p Wg]+E[p Zm][p[d+1]]+E[p YJ][YV]-cU Yx-cU Zm-cU YJ;dc=ll Zj*(XU Z0{dx=E XO[p[c+1]]+E[p YJ][p Wg]+E[p[c]][YV]+E[p Zm][p[d+1]]-cU Yx-cU Zm-cU[c]-cU YJ;dc=ll Zj*(XU)+ll(po YJ-po[c])*(pp[c]-pp Zm)-ll(po[c]-po Zm)*(pp YJ-pp[c]zo}Xc apply(zu Y0;zs b-a,y=c-b,z=d-c;
zL y zM x<=z){qU(g2,p+Y6 x*4);memmove(p+Y6 p+b zV z*4);qU(p+a+z zV g2,x*4 Z0{qU(g2,p+b zV z*4);memmove(p+a+z zV p+Y6 x*4);qU(p+Y6 g2,z*4 zo}YD x==z){z3<=x zh swap(p[a+i],p[c+i]Z0{qU(g2,p+Y6 x*4);qU(g2+x,p+c zV z*4);memmove(p+a+z zV p+b zV y*4);qU(p+Y6 g2+x,z*4);qU(p+c+z-x zV g2,x*4 zo Z6 g+=dx.g;Z6 e+=dx.e;Z6 c+=dc zI y&&x==z){M u=po Zm,v=pp Zm;bz(Y6 b);u=po Zm-u;v=pp Zm-v Zo k=b ZD k<=c ZK){po Zg+=u;pp Zg+=v;}bz(c zV d);}qv bz(Y6 d zo}Zl aa zq M gF Xk hL Xl;qn ip(qa ar){qa s zx s2 YT qi YB{ql h Ya(M j){J E Xm.g-ar*zA E Xm.e;};M t zj YP)zd i!=j&&!c6 Xm&&Xu l+1<=XW r&&XW l<=Xu r z1{zd aR Xm&&(aR Za&c6 Ze).any()zr hL Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zi qi;}sort(hL Za,hL Za+t,[&](ZV){J h(x)>h(y zo);gF Xq t;}zd qi)aa zl 50.,sqrt(zm 0.,s2/qi-(s/qi)*(s/qi)))zo Y4 c9(M h zu t=Z3 7 Zk t<2)J h zI t<5)J zk h,12)zI t==5)J zk h,4);J 1+aT(h zo Y4 length(){J 1+zy(Z3 0x3fff)|0x4000 zo qg qj er(cs&u,M cx){M i=1+aT(n),x=zt XF cx<4){qj je=Z3 1;M h=je?ri(x)-i:i-le(x)zI h<1 YH j=1+aT(c9(h YA je){u.a=Zw;Yr c YK u.d=i+j;}qv{u.a=i-j ZJ Yr c=Zw;u.d YK}zd cx>=2&&j>1){zd je)u.c=u.d ZJ qv Yr a+1 zv YD cx<8 zM i==n YH j=Yg+aT(c9(n-i zz u.a=Zw;u.d=j Zk cx<6 zM Z3 1)u.c=u.b zP i+length()-1,Yo);qv Yr c zl i,j-length()Z0{M l=length(),r=(Z3 1)?l:length Zp l+r>j-Yg zg Yr a+l;u.c=u.d-r zv qv{YQ=gF Zc ZB k YH v=hL Zc[aT(zk k,8+aT(48)))];M j=ix[v]zI Yg==j zg
M t=length Zp Yg<j zM Z3 1){u.a YK Yr c=j ZJ u.d zP n,j+t-1 Z0{u.a zl 0,i-t);Yr c YK u.d=Yo zv qv{u.a=j ZJ u.d YK Yr c=(Z3 1)?zk Zw,j+t-1):zm j,i-t zo}zC}ll iT zx im zx f3 zj qa gj[65536];qn cM(qa qw,qa bn,qj ah){zL(bn>qw))J Zl ea=ah?2.5e8:aa*.65 Zl fV=ah?4e4:aa*.038 Zo h6 zj zi h6){qa f=(zn-qw)/(bn-qw)ZB(f<1.)zW qa T=ea*pow(fV/ea,f);zQ<4096 ZK){cs v zi iT ZB er(v,aT(ah?8:12))||!v.ok())qb zi im;v.ge zp zL ah&&Z6 c+v.dc>B zr qa bW=ah?-qa(v.dc):v.dx.g-zm Z6 g,1000)*(zA v.dx.e+v.dc*bs)Zk bW<0&&bW<T Wi zr v.apply()zi f3;qT Zp ah&&al)J zv}alignas(64)M W Wd aS Zd Zl ar;qe hZ{M lo Xk hi Xk k0 Xk qZ Xl ZY y0 Xl;qn load(){zc x zq x<=n;x++zu a zx b YC z zj z3<=n;i++)zd i!=x zu c=Xu o*XE,d=XJ*Xu p Zk c6 Zc Za||Xu r<=Xw){++a;}qv zL aR Zc Za&&Xt>Xu l){qZ Zc[b++]=c-d;z+=zm 0,d-c zo}k0 X9 a;lo Zc zl a,Xw-1);hi Zc zP a+b,Xt-1);sort(qZ Zc,qZ Zc+b);y0 Zc Yx=z Zo t zj t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+qZ Zc Zi zv ll jd(ZV){M a zl lo Zc,lo Zf-1),b zP hi Zc,hi Zf-1)zI a>b)J Ym 55 Yc(a<b zu t=(a+b)/2 Zk qZ Zc[t-k0 Zc]+qZ Zf[t+1-k0 Zf]<0)a=t ZD qv b=t;}M d=aR Xp||Xt<=Xo l?0:zm 0,XJ*Xo p-Xo o*XE);J max<ll>(d,y0 Zc Yx+y0 Zf[a+1]-d zo}M wk Xl;qn ii(){ar zl Z6 g,1);M u X4 v Xz qq qj good Xl;zK)ZS<gF Zc zi t)good Zc[hL Zc Zi]=qs Zo x zj x zf x)Xb zf y)W Xp=E Xp.g-lround(zA ar*E Xp.e);hZ::load zp
zc x zq x<=n;x++)zH<gF Zc Y9 zu y=hL Zc Ze;wk Xp=lround(zk aa*.47,hZ::jd(x,y)*(ar*bs*.22)zz W Xp-=wk Xp;}zc it zj it<3 zi it){zK zu a Xk t Zy y zq y zf y)zd good Xp)a[t++]=W Xp-v Zf Zk t zu h zP 3,(t-1)/5)Yk(a,a+h,a+t,greater<M>(zz u X9 a Zq zv zc y zq y zf y zu a Xk t zj zK)zd good Xp)a[t++]=W Xp-u Zc Zk t zu h zP 3,(t-1)/5)Yk(a,a+h,a+t,greater<M>(zz v Zf=a Zq zv}u Zh=-accumulate(v zV v YF 0)/n;v Zh=-accumulate(u zV u YF 0)/n Zo x zj x zf x)Xb zf y)W Xp-=u Zc+v Zf-wk Xp;}alignas(64)float bT[8192];Xd jitter(){qV u=dX(),j=u&4095 zI j==4095)j=4096+((u>>12)&4095);J bT Ze;}ZU fg,ep,imps,aC;M em[11]Xk gl=760,fU=97,jk zq

qn fx(){zc h zj h<=10 zi h)zK)em Zq X9 h==10?n:zk n,2+M(gl*(.22+h*.17)/x)zo M d0=1,f4=645,aH zx e5=5 Zl e6=.16,ha=.395 ZY e4 zx e7 zx e8 zj qk Arm{M floor Xk qx Xk gm Xk ok XI}f5,hb;qe bV{M dQ=7,span=99,capacity=3 Zl bM=.85,cW=.10,dO=0.,a8=.95 ZY fo,fK,jo,dy,gv YM hU{M qi zx x[3],y[3];M b4(M j=0)qd{J j>=qi?-1:ix[x Ze];}M dJ(M j=0)qd{J j>=qi?0:zm 0,-W[x Ze][y Ze]zo qa hw()qd{ql v Ya YG{J qY(dJ(i)-cW YO,0.,a8 YO zo;J bM*v(0 zo qj apply(qd cs&q,M&p zu*a=zt;M r[7],m zx qQ=ZJ ql key Ya(M j){J aS[X1];};zE qi zh{M z=ix[x Za]zI a[z+1]==y Za){++jo;r[m++]=z zI qQ<0)qQ=z;}qv++dy;}qj a9=qQ>=0&&key(qQ)+dO YO<zk 0,key(p YA a9){++fK;p=qQ;}r[m++]=Xf;r[m++]=q.d;r[m++]=Xf+q.d-q.b zI q.b!=q.c)r[m++]=Xf+q.d-q.c;qi zj zE m zh{M z=r Za,v=key(z)zI z==p||v>=-cW YO YS j=qi zI j==capacity&&aS[x XD]<=v zr zd j==capacity)--j;qv++qi Yc(j&&aS[x XD]>v){x Ze=x XD;y Ze=y XD Yl j;}x Ze=a ZO;y Ze=a[z+1]zi fo;}J a9 zv;}qe ac{qy M S=1<<23;M bu,iE Z4={51,51},bo Z4 Zl hE Z4={.30,.08};Y4 code(M x){J(S/2-x)>>23;}Y4 jS YG{J i!=bu;}Y4 io(M&a,M&b,M&c,M&d,M m zu r=code(m),aB=jS(r)ZB bo[aB])J-1 Zk m==a)a+=r*S;YD m==b)b+=r*S;YD m==c)c+=r*S;qv d+=r*S;J aB;}qk hS{M*where,qD;}YM hQ{hS a[512];M used zj qn df(M&x,M d){a[used++]={&x,x};x+=d;}qn iW(M b=0){qo(used>b){ql[p,v]=a[--used];*p=v zv qn dT(M&x zM x<-S/2 zu r=code(x),k=jS(r);df(x,r*S);df(bo Zg,-1 zo}};}qk eV{M f[3],g[3],hu Zl br=0.,bp=0.,ed,aE Yq an;qn cZ(qd Y5 hU&wait,qj jL,YQ=0){
hu=wait.qi;zE 3 zh{f Xq wait.b4(i);g Za zP 250000,wait.dJ(i)zo an=(Y5 dQ&2)&&(Y5 span<0?hu||k<-1-Y5 span:k<Y5 span);bp=jL?Y5 bM:0.;ed=Y5 cW YO;aE=Y5 a8 YO;br=beta*zm g Zh+bp*qY(g Zv-ed,0.,aE),bp*aE)+.01;}Xd eY(XR c,M d,ZV,M z,M t=0 zu qQ Z4=Yb s zj zE hu&&s<2 zh{M h=f XF h!=a&&h!=b&&h!=c&&h!=d)qQ[s++]=g XB}M j zP x,y),k zP z,t),l zl j,k),m zP zm x,y),zm z,t zz M iu=qY(-zk j,k)YE 250000),jL=qY(-zk l,m)YE 250000);M p zl{jL,zk qQ Zh,iu),qQ Zv});J beta*(zm 0,qQ Zh-iu)+bp*qY(p-ed,0.,aE)zo M ae Zl beta,ds,d7 Zl aq,qG;cs za,bg;M qx,aG;Xc gU(qa h,XR c,M d,M nx){zd h>aq){qG=aq;bg=za;aG=qx;aq=h;za.a=a;za.b=b;za.c=c;za.d=d;qx=nx;}qv{qG=h;bg.a=a;bg.b=b;bg.c=c;bg.d=d;aG=nx zv ZT qj reverse>Xc a7(XR d){++aC;M Y0;zs W XO[p Wg],y=W[p Zm][p[d+1]],z=W[p YJ][YV];M qR zP x,zk y,z)),aD=-1 zI qR ZQ){M jO zj aD=zY io(x,y,z,jO,qR);qR zP x,zk y,z YA aD<0||qR ZQ)J;}ll dc=ll Zj*(XU)zI Z6 c+dc>B)J Zl h=x+y+z-aS XO-aS[p Zm]-aS[p YJ]-Yh 0,qR))-d7*dc+Xh Zp aD>=0)h XX)h+=eY(a YN b,d,x,y,z)Zk h>qG)gU(h,a YN b,d,qR==x?a:qR==y?d:a+d-b zo ZT qj reverse>Xc fn(YZ j){++aC;M Y0;zs W[p Xn]X2,y=W X2[p XG];M z=W[p XD]X3,t=W X3[p[j+1]];M qR zP zk x,y),zk z,t)),aD=-1 zI qR ZQ){aD=zY io(x,y,z,t,qR);qR zP zk x,y),zk z,t YA aD<0||qR ZQ)J;}
ll dc=ll(po Ze-po Za)*(pp Za-pp Xn)-ll(po Za-po Xn)*(pp Ze-pp Za)+ll(po Ze-po XD)*(pp XD-pp Za)-ll(po XD-po Za)*(pp Ze-pp XD)zI Z6 c+dc>B)J Zl h=x+y+z+t-aS[p Xn]-aS X3-aS[p XD]-aS X2-Yh 0,qR))-d7*dc+Xh Zp aD>=0)h XX)h+=eY(Zw,i,Yo,j,x,y,z,t)Zk h>qG)gU(h,Zw,i,Yo,j,qR==x?Zw:qR==y?i:qR==z?Yo:j zo ZT M bK>Y4 gR(Arm&f,qd M*aw,M iR){qd zs YX ae:n-ae,qB=n-x;M Y0;M iG Xk fb Xk cI Xk in XI M g3=n,hn=n,gm=n Zo t zq t<=qB zi t zu i=x+t,j=YX i:YW i;M a=YX i:n-i,b=ae;M jF=YX W[p Zm][YV]:W XO[p Wg];M bi=YX W XO[p Wg]:W[p Zm][YV];f.ok Zi=jF-(aS XO/2)>=iR;in Zi=bi-(aS XO/2)>=iR;M qH=YX sl Ze:sr Ze,qC=YX sr Ze:sl Ze;iG Zi=g3 zP g3,qC);f.floor Zi=hn zP hn,qH);M z=qH Zo y:(YX V X2 ZZ:V X2 Zx)){M s=(YX ix Zf:YW ix Zf)-x zI s>0)z zP z,s-1);YD bK<0)gm zP gm,-s zo fb Zi=z Zk bK<0)f.gm Zi zP gm,hn zo M cB zx iQ=qB zV qx=qB zV qi YT cf Zd Zo t=qB;t>=1 Yl t){f.qx Zi=qx zI f.ok Zi)qx=t;cf Zi=iQ zI in Zi)iQ=t;}f.qx Zh=qx Zo t=qB ZJ t>=1 Yl t){zd fb[t+1]<t)cI[cB++]=t ZD qo(cB&&fb[cI[cB-1]]>=t)--cB;M qr zP t+zk iG Zi,aw Zi),cB?cI[cB-1]-1:qB);qi+=qr-t zI f.ok Zi){zd bK>0)zc u=t ZD u YR u)YI=t ZD u YR u)a7<qs>(ae-u,ae-t,ae Z0{zd bK>0)zc u=cf Zi;u<=qr;u=cf Zn)YI=cf Zi;u<=qr;u=cf Zn)a7<qs>(ae-u,ae-t,ae zo}J qi;}Xc fs(qd M*aw zu iR=M(-aa*(e6+fW()*(ha-e6)zz
++e4 ZY qD=aC;M qi=gR<1>(f5,aw,iR);qi+=gR<-1>(hb,aw,iR);M aE=n-ae Zo t zq t<=ae zi t){Yw hb.gm Zi)Yc(aE&&f5.floor[aE]<t)--aE XP aw Zi,aE);qi+=qr zI hb.ok Zi){zc u zq u YR u)a7<qc>(ae-t,ae,ae+u Z0 zc u=f5.qx Zh;u<=qr;u=f5.qx Zn)a7<qc>(ae-t,ae,ae+u zo aH=(aH*15+qi)/16;e7+=aC-qD;e8+=qi;}qn scan(){qG=aq=-1e100;qd M*aw=em[aT(1000)<jk?10:aT(10)];qd zs ae;M Y0 zI aT(100)<fU){zG ZH x);i<=zk x zV n)zh{M l=le(p Za),r=ri(p Za);zJ=l;j<=r zN{zd j<Zw zM ri(p Ze)<i zr fn<qs>(j,i Yd j>Yg zM le(p Ze)>i zr fn<qc>(i,j zo}}}zd d0==2||(d0&&aH>=f4&&aT(100)>=e5)){fs(aw);J;}ll gh=aC;M aE=n Zo b=x ZD b<n zi b){Yw sr Zm)XP b+zk aE,aw[b-x]),n)Zk le(p Wg)>x+1 zr a7<qc>(x YN b z1 Zo d=b+2;d YR d zM sl YJ<b-x zW qj bad Z9 zJ:V[p YJ]ZZ)XL x Wc b){bad ZP qu;}zd bad zW a7<qc>(x YN d zo}aE=n Zo b=x ZJ b>0 Yl b){Yw sl Wg)ZB aE zW M beg zl b-zk aE,aw[x-b]),0)zI ri(p Zm)<x zr a7<qs>(b-1 YN x)Zo a=b-2;a>=beg Yl a zM sr[a+1]<x-b zW qj bad Z9 zJ:V[YV]Zx)XL b Wc x){bad ZP qu;}zd bad zW a7<qs>(a YN x zo}aE=n Zo a=x ZJ a>=0 Yl a){Yw sr[a+1]);zJ:V[YV]Zx)XL x)Yw ix Ze-x-1)XP n,x+zk aE,aw[x-a]zz zc d=x ZD d YR d zM sl YJ<x-a zW a7<qc>(a,x,d zo}aH=(15*aH+M(aC-gh))/16 zv;M cr=36,eI=9,dt=6 ZY eB zx eA zx dH YT bm=3,dW=100 ZY iH,iF,hz,rok;ZT M D>qj bR(eV&f,qd cs*aF=nullptr){qd zs Yj f.ae:n-f.ae;M Y0;
ql aB=[]YG{J Yj i:YW i;}Yp node Ya YG{J p[aB(i)];}Yp ar Ya(YZ j){J Yj W X3[p[j+1]]:W[p[n-j]][p[n-Yg]];}Yp rm=[]YG{J Yj sr Za:sl[YW i];}Yp lm=[]YG{J Yj sl Za:sr[YW i];}YM hR{M a,c,v,w Zl key;};hR dN[10];M qi zj ql cB Ya(M a,M c){zL rm(a z1)J Zk Yj le(p[c+1])>a+1:ri(p[n-c])<n-a)J;M v=ar(a,c),w=ar(c,a)zI aF zu qR zP v,w)Zk qR>=-zY S/2||zY code(qR)!=zY bu||!zY bo Zh)J;qR==v?v+=zY bu*zY S:w+=zY bu*zY S zI zk v,w)ZQ)J;dN[qi++]={a,c,v,w,0.};J;}zd zk v,w)ZQ)J Zl key=v+w-ar(a,a)-ar(c,c)-f.beta*zk 0,zk v,w))*.83+f.Xh Zp qi==dt&&key<=dN[qi-1].key)J;M dz=qi<dt?qi++:qi ZJ qo(dz&&dN[dz-1].key<key){dN[dz]=dN[dz-1]Yl dz;}dN[dz]={a,c,v,w,key};}zI aF){++iH;M h[]={aF->a,aF->a+aF->d-aF->b,aF->d}Yy 3 zN zc k=j ZD k<3 ZK){M a=Yj h Ze:n-h Zg,c=Yj h Zg:n-h Ze zI(bm==3||x==a||x==c)&&c>=a+2&&c<n)cB(a,c zo}YD x<n){zc c=x+2;c<n zi c)cB(x,c)Zo a zj a<x-1 zi a)cB(a,x zo M ml Xk mr Zd Yq gL=qc Zo u zj u<qi zi u){++eA Yp[a,c,v,w,ignore]=dN Zn;M dA=c-a,hG=a,hi=c Zo d=c ZD d<=zk n,c+cr)zi d){zd lm(d)<dA zW qj bad=qc zI d>c z1 zc y:(Yj V[node(d)]ZZ:V[node(d)]Zx)){M t=aB(ix Zf)zI t>a&&t<=c){bad ZP qu zv zd bad zW hi=d;}zd hi==c zr ml[c]=mr[c]=n ZG c ZJ i>a XQ){ml Za zP ml XG,lm(Yg zz mr Za zP mr XG,rm(i z1 zo M dM=n;M ox=Yj po[c]-po Yx:po[n-a]-po[n-c];M px=Yj pp[c]-pp Yx:pp[n-a]-pp[n-c]Zo b=a ZD b<=zk c-1,a+cr)zi b){dM zP dM,rm(b zz zL dM zW
zc y:(Yj V[node(b)]Zx:V[node(b)]ZZ)zu t=aB(ix Zf)zI t<=c)hG zl hG,t Yd hG>b YS qr zP{hi,b+dM,b+dA+mr Zm})Zo d zl c zV b+dA-ml Zm);d YR d zM b==a+1&&d==c+1 zr++dH;hz+=aF!=nullptr;M oy=Yj po YJ-po Zm:po[n-b]-po[n-d];M py=Yj XU:pp[n-b]-pp[n-d]ZY dc=D*(ll(px)*oy-ll(ox)*py)zI Z6 c+dc>B YS m=ar(b,d),t=ar(d,b);M qR zP zk v,w),zk m,t YA qR ZQ zr qa z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.d7*dc-f.Yh qR,0))+f.Xh Zp aF){++rok;z-=zY hE Zh YO;}zd f.an&&z>f.aq-f.br)z+=Yj f.eY(a YN c,d,v,w,m,t):f.eY(n-d,n-c,n-b,n-a,v,w,m,t)zI z>f.aq){f.bg=f.za;f.aG=f.qx;f.qG=f.aq;f.aq=z;gL=qs Zk D>0){Xg a=a;Xg b=b;Xg c=c;Xg d=d;}qv{Xg a=n-d;Xg b=n-c;Xg c=n-b;Xg d=n-a;}M where=qR==v?a:qR==w?a+d-b:qR==m?d:a+d-c;f.qx=Yj where:n-where zv}}zd aF&&gL)++iF;J gL;}qe b6{qa out Xk in Xk err YC gA zx eJ zj qk i8{M x,y,w Zl qh;};i8 fE[128];M qi zx ia=2100,qB YT fJ Wd jT zq qa gz=.039,aX=.1,dJ=.25,gY=.03;qn init(){ZE qU(fJ Za,W Za,qK W Za zo qn sample(YQ,qa qh){zs zt Zg,y=zt[k+1];fE[qi++]={x,y,fJ Xp,qh};}qn cQ(qj eL){qa bh=fE[qi-1].qh ZG qi ZJ i>=0 XQ){ql[x,y,w,qh]=fE XF Yg<qi||!eL){qa gap=(bh-qh)*ar Zl db=(-w+out Zc+in Zf)zI db>aX YO){qa e=qY(gap-db,-aa,aa)zi gA;err+=abs(e);out X9 qY((1.-gz*gY)*out Zc+gz*e,-dJ YO,dJ YO);in Zf=qY((1.-gz*gY)*in Zf+gz*e,-dJ YO,dJ YO zo}bh zl bh,qh zo qi zj}qn sync(zM ep-qB<ia)J zi eJ;qB=ep;M x Xk y XI ZE x Xq M(out Za),y Xq M(in Za);
ZE zH zf j)W Xm=fJ Xm-x Za-y Ze;M Y0;ZE aS X3=W X3[p XG]zv qe dC{qy M g4=4096,hV=g4*4,g6=8192;qL U=zb YM bF{U a[8]{};qn set YG{a[i>>6]|=U Xj(i&63 zo qn hk YG{a[i>>6]&=~(U Xj(i&63)zo qj ci YG qd{J(a[i>>6]>>(i&63))&1;}qj aW(qd bF&b)qd{U v zj zH<8 zN v|=X1&b.X1;J v!=0 zv YM aY{bF ap,aU;U aM[16],qS;M d,bi,g9 Yq bG;}YM eS{ll dc Zl val;float qJ;M qQ,ie,k,qx;};aY GA[g4],GB[g4];eS ck[hV],aI[g4];M cG Zd[g4],aB[g6],bc,a3;bF bX Xk qM Xk jg Xk ca XI M cp Wd cnt XI U bU Xk op Xk table[64][256]Zl w Wd ey Xk cV,hf,cS=-1.25,fv=-.22,gamma=-.11,iD=-.016 Yq eh;M aO=7,fQ zj qa aJ zx gf=89 Zl used=0.,jr=.862;M cw=640,bl=120,aw=12,fH zq Y4 rk(M x){J eh&&x?YW x:x;}ll hF zx ho zx iK zx gD zx eC zx fZ zj qa aN,bI;ad aA;M hJ Xk gW Xk iC Xk gC Zd Yq dv=qc Zl cn=.285,shift=0.,hd XI qn aG(){shift=0.;zO){zs aA.a[rk(t)],k=rk(ix Zc);hJ Zi=k;gW Zg=t;iC Zg=hJ[t-1];gC[hJ[t-1]]=k;}gC[hJ[n]]zj ZE{qa v zl cV,w Za[gC Za]);hd Xq v;shift+=cn*(v-ey Za zo}Xd dI(YQ,qd bF&r){zs gC Zg Zl a=k==n||r.ci(k z1?ey Zg:cV Zl b=!x||r.ci(x)?hd Zg:cV;J a+cn*(b-a zo Y4 gO(qd aY&z,M t,YQ){J z.g9+z Xa.ci(hJ Zi)-(gW Zg<=t zo qn cZ(zu Y0;aY&aV=GA Zh;aV zR aV.bG ZP aV.bi zj aI Zh={0,0.,0.f YE 0 YE-1};a3 zq qa q=zA zm Z6 g,1);hf zl Z6 g,1)*bs;cV=0.;U x=1399123439;ZE{qM Wb jg Wb bX Wb ca Wb cnt Za YT u=p[rk(i)];op Xq eh?(U(V Zn.o)<<32)+V Zn.p:(U(V Zn.p)<<32)+V Zn.o;x^=x<<13;x^=x>>7;x^=x<<17;bU Xq x;zH zf j){
M v=p[rk(j)];M r=eh?E[v]Zn.e:E Zn[v].e;w Xm=(eh?W[v]Zn:W Zn[v])+lround(zA ar*r)-q*r Zk w Xm>=aa*cS||j==i z1 ca Za zS j zo ey Xq w Za[i==n?0:Yg];cV+=ey XB}cV=cV/(n z1+fv YO;aG zp zF{M u=p[rk(i)];qd eU&h=V Zn;jg[eh?YW h.l:h.r]zS i);qM[zm eh?YW h.r:h.l,i-bl)]zS i);Z7 bk=eh?h Zx:h ZZ Zk bk Zu)aV.aU zS i)Zo v:bk){M j=rk(ix[v])ZB bX Za.ci(j)){bX Za zS j);cp Ze[cnt Ze++]=i zv aV Xa zS i);aV.qS^=bU XB}aI Zh.val=shift-dI(0,aV Xa)Zo t=2;t zf t)zc q zj q<8 zi q)qM Zi.a[q]|=qM[t-1].a[q];U bf zj YP){zL(j&31))aV ZZ[j/32]=bf;bf+=op Ze;}ZC)XS(i<=n?op Za:0 zo}qg U qD(qd aY&g,YQ zu i=k>>5,b=i*4;qN r=qN(g Xa.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g ZZ Za+table Zm[r&255]+table Wg[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qe g5{qa cn=.41,aE=1.25;float bh Xl;qn init(){zF{zs zt[rk(i)],r=eh?YW Xw:Xt ZY ag Zy t=n;t>=i Yl t zM t<r&&!bX[t+1].ci(i)){ag+=ll(M(op Za))*M(op[t+1]>>32)-ll(M(op Za>>32))*M(op[t+1]);ag zl ag,0LL Z0 ag zj bh Zi Xq float(cn*zk aE YO,hf*ag)zo}}Xd fT(qd aY&g,M t,M qE){zd qE>t)J 0. Zl q=0. ZG qE>>6;i<=(t>>6)zh{U az=g Xa.Xr zI i==t>>6)az&=~U(0)>>(63-(t&63 zz qo(az){q+=bh Zi[64*i+qt(az)];az&=az-1 zv J q zv qg float iU(){zd bc<=cw)J-1e30f Yk(ck,ck+cw,ck+bc,[](qd eS&a,qd eS&b){J a.qJ>b.qJ;});bc=cw;J ck[cw].qJ;}qj optimize(zw qa bY=aj;cZ zp g5::init zp aY*an=GA,*qx=GB;
zO zM zT bc zj float dw=-1e30f Zo g zj g<a3 zi g){zL(g&255)&&zT aY&z=an[g]zi iK;M f zx ao zj zE 8 zh{U az=z Xa.Xr ZB f&&az)f=i Y1(az);U d=az&jg Zi.Xr zI d){zd ao||(d&(d-1))){ao=ZJ qu;}ao=i Y1(d zo}zd ao<0 zr zd t-f>bl zM ao&&ao!=f zr ao=f;}qa ji=g5::fT(z,t,f);M d=z.d+z Xa.ci(t)Yp eY Ya(YQ){++hF;M nd=d-(k<=t),bd=gO(z,t,k)zI zk nd,bd)>aw)J;U a=qD(z,k)ZY bW=ll(M(op Zg))XK Zl val=-1e100;M jD=-1 Zo h=z.bi;h>=0;h=aI Zq.qx){++ho Zl r=aI Zq.val+w[aI Zq.k]Zg zI r>val)val=r,jD=h;}val-=hf*bW zI z Xa.ci(Yu))val+=(1.-cn)*(cV-ey[Yu]);M b=iC Zg zI z Xa.ci(b))val+=cn*(cV-hd Zm)zI t==n)val+=w Zg Zh-dI(k,z Xa)Zl jW=dv?nd+cn*(bd-nd):qa(zk nd,bd zz float a5=val+ji-(k<=t?g5::bh Zi Zg:0.f)+aa*jW*(gamma+iD*jW)Zk fH&&((k==t&&z.bG)||(k==hJ Zi&&!z.g9)))a5=1e30f zI a5<dw)J;ck[bc++]={aI[jD].dc+bW,val,a5,jD,g,k,nd}zI bc==hV)dw=iU(zo zI ao){zd z.aU.ci(ao)&&qM Zi.ci(ao))eY(ao Z0{zE 8 zh{U az=z.aU.Xr&qM Zi.Xr ZB az zr zd cS>-9.){U he Zy h=z.bi;h>=0;h=aI Zq.qx)he|=ca[aI Zq.k].Xr zI i==f/64)he|=U Xj(f&63);az&=he;}qo(az zu k=i Y1(az);az&=az ZJ eY(k zo}}}zL bc zg iU zp gD+=bc Zk t==n zW qX(aB YE qK aB);a3 Zy h zj h<bc zi h){ql u=ck Zq;YQ=u.k;cG Zi Zq=(u.qQ<<9)+k;qd aY&z=an[u.ie];bF r=z Xa;r.hk(k);U qS=z.qS^bU Zg;M dz=qS&(g6-1)Yc(aB[dz]){Yf bY=qx[aB[dz]-1]Zk bY.qS==qS&&!memcmp(&bY Xa,&r,qK r)zW dz=(dz z1&(g6-1 zo zL aB[dz]){aY&y=qx[a3];aB[dz]=++a3;y=z;y.qS=qS;y Xa=r;y.g9=gO(z,t,k);
y.d=u.qx;y.bi=ZJ y.bG=!y.d;y.aU.hk(k);zE cnt Zg zh{M v=cp Zg Za ZB r.aW(bX[v]))y.aU zS v zo zG=(k>>5)ZD i<=n/32 zh y ZZ Za-=op Zg;}aY&y=qx[aB[dz]-1];u.qx=y.bi;y.bi=h;u.val-=dI(k,r);aI Zq=u;}swap(an,qx zo++eC;aN=-1e90;M at=ZJ zE bc zh zd ck Za.val>aN&&Z6 c+ck Za.dc<=B)aN=ck Za.val,at=i zI at<0 zg ad cK=qp;cK.a[rk(n)]=zt[rk(ck[at].k)]ZG n-1,h=ck[at].qQ;i XQ zu z=cG Za Zq;cK.a[rk(i)]=zt[rk(z&511)];h=z>>9;}cK.qO Zp cK Zs>aj+1e-14){++fZ;ag=cK;aj=cK.YU bI Y3(Q+100000*(n-1)zo zC}qj cl Z9 qn f6(qa ai){zL cl&&ai>=.25){aA=ag;cl=qs zv qn final(zw qa qF=zn Zk qF+.004 Y8)J;ZN aJ=0. ZB cl)aA=qp;zF{zs zt XB aJ+=zk i-le(x),120)+zk ri(x)-i,120 zo aJ*=.5/n zI aJ>gf)J Zl bn=qF+(qr-qF)*(aJ>53?.55:.92)Zl hm=sqrt(480./n)*qY(sqrt((bn-qF)/.49),.25,1.1);M qP=qY(M(cw*hm),64,1800),dP zj qa eH=0.;zE aO zh{qa a=zn,qH=bn-a Zk qH<.004||dP>=3 zW eh=(i+fQ)&1;ZN dv=i>=3;cw=qP zI i>=2){cw=qY(M(qP*(.72+fW()*.93)),64,2048);bl=43+aT(137);cS=-.95-.55*fW zp gamma=-.038-.14*fW zp fv=-.095-.215*fW zp iD=-.004-.018*fW(Yd eH>0 zM qH<eH*74 zW cw zP cw,M(zk 3000.,qH*.82/eH))zo qa df=aj ZB optimize(bn)zW qa en=(zn-a)/cw;eH=eH?.4*eH+.6*en:en zI aj>df+1e-14)dP zj qv++dP;}used+=zn-qF zv qe h3{qa qh Xk hK Zl c8(M t){J qY(.83*qh Zi,-.65 YO,.65 YO zo qn jx(M t,qa qx){qa y zl 0.,qx)-zm 0,-W[zt Zi][zt[t+1]])Zl a=qY(y,-2. YO,2. YO);hK+=.0017*(a-hK);qh Zi+=.116*(a-hK-qh Zi zo}qe au{M dQ=1,gk=5 Zl dO=.09,ib=.35,gH=.14,hA=.69 ZY cY,gy,gL,eE;
qk f1{cs a4,other;M bj,qP,qi Zl aD,g9 Yq as;qn reverse(zY hQ&dG){dG.iW(qP);M a=a4.a,b=a4.b,c=a4.c,d=a4.d;cs m{a,a+d-c,a+d-b,d YE{}};m.ge zp m.apply zp zG:{a YN c,d})We Yl b6::qi zv;}M eD=7 Zl ig=.275,jm=.067,i1=.94 Zl jl=.47,jH=.59,eK=.024,dy=.32 Zl gb=1.,jA=.50,iZ=1.012,ez=2.3,en=.8;M jf=9,h8=43,gc=40,gG=3;qe eM{qy M K=4;M aK Xk aX Xk ax,hM Xk target Wd bH XI M q,cA[K]Xk qz[K]Yq cN YG{zQ<XA zL aK Ze){aK Ze YK J qs zv zQ<XA aX Ze=ax zI cN(aK Ze)){aK Ze YK J qs zv J qc;}qj gM(qj){zF{Wh zf j){zs zt Za,y=zt Ze zI aR Xp||Xt<=Xo l)target Za[bH Za++]=j zv zG=n;i XQ){++ax;cN(i zo q YB zd aK Za)hM[aK Za]YK qv++q Zk q>K||q<2 zg q YB zL aK Za){qz[q]zj zJ YK j;j=hM Ze)cA[q][++qz[q]]=zt Ze zi q;}J qs zv qe hY{qL f0=qN char;qy qa dB=-1e90;qy M aE=80000000;M d[4],x Wj ch Xk r Xk O Wj P Wj lo Wj hi[4]XI M gN[4]Wj qw Wj cQ Wj beg Xk L Xk H XI M jU Wd cB Wd ax Wd fL Xk qH[4]Wj qC[4][4]Zd YM jQ{M r zx m zx c zj unique_ptr<qa[]>ff;unique_ptr<M[]>ex;unique_ptr<f0[]>qW;qn reserve(XR t){zd r<a)ff.qI(),ff.qI(new qa[r=a])zI m<b)ex.qI(),ex.qI(new M[m=b])Zk c<t)qW.qI(),qW.qI(new f0[c=t]zo}d4 Zl a Wd b Wd z Wd w Wd co;M hO,av,iI,used;Xd dL(M i,YQ,M y){J co*(ll(O Za[d Za]-O Za Zg)*Xo p-ll(P Za[d Za]-P Za Zg)*Xo o zo qn ek(M eg zu id[]={0,1,2,3};
zE eM::q zh zH<i zN zd eM::qz[id Za]>eM::qz[id Ze])swap(id Za,id Ze);zE 4 zh{d Xq i<eM::q?eM::qz[id Za]:0 Zo u zq u<=d Za zi u){M y=x X5=eM::cA[id Za]Zn;ch Zf YK r Zf=u;O X5=O Za[u-1]+Xo o;P X5=P Za[u-1]+Xo p zv zE 4 zh{zc u zq u<=d Za zi u zu y=x X5;lo X5 zl Xo l,lo Za[u-1]z1 Yy 4 zN gN Xm Zn=gN Xm[u-1]Zo p:V Zf ZZ)gN Za[ch[p]]Zn zl gN Za[ch[p]]Zn,r[p]zo hi Za[d Za]=n Zo u=d XB u Yl u)hi Za[u-1]zP V[x X5].r,hi X5)ZJ}M m YB{M y=zt XB fL Zf=i zI ch Zf)beg[++m]YK}beg[m+1]=n ZD z4<4 zi j zu k Zy u zj u<=d Ze zi u){zd u>eg)lo Ze Zn zl lo Ze Zn,fL[x Ze[u-eg]])zI u+eg<d Ze)hi Ze Zn zP hi Ze Zn,fL[x Ze[u+eg+1]]-1)Yc(k<d Zh&&gN Zh Ze[k+1]<=u)++k;qw Ze Zn=gN Ze Zh Zn;cQ Ze Zn=k zv z3<4 zh z4<4 zN zd i!=j zu a zx b Zy u zj u<=d Za zi u){qo(a<=d Ze&&(hi Ze Yx<lo X5||a<gN Xm Zn))++a Yc(b<d Ze&&lo Ze Wg<=hi X5&&gN Ze Za Wg<=u)++b;qH Xm Zn=a;qC Xm Zn=b zv M l zx h zj zG zj i<=m zh{qo(h<d Zh&&lo Zh[h+1]-h-1<=i)++h Yc(l<d Zh&&hi Zh[l]-l<i)++l;L Za zl l,beg[zm 0,i-eg)]-i);H Za zP h,beg[zk m,i+eg)+1]-1-i zo qa g ZH Z6 g);co=g*bs Yp ah Ya(M u,M v){J E Zn[v].g-zA g*E Zn[v].e;}Zo v zq v zf v){qa qP=ah(x[ch[v]][r[v]-1],v)Zo u zj u zf u)w Zn[v]=ah(u,v)-qP;}zc u zj u zf u)zQ<=d Zh ZK){a Zn Zg=w[x Zh Zg]Zn;b Zn Zg=w Zn[x Zh Zg];z Zn Zg=dL(0,k,u zo}qL D2[[gnu::vector_size(16)]]=qa;qL I2[[gnu::vector_size(16)]]=ZU;qg D2 load(qd qa*p){D2 v;qU(&v,p,16);J v;}qg I2 gu(qd ll*p){I2 v;qU(&v,p,16);J v;}
Xc store(qn*p,Z7 v){qU(p,&v,16 zo qg D2 mx(D2 x,D2 y){J x>y?x:y;}qa be(M eg,ad&out,zw av=iI=used=hO zj zL eM::gM(qc)||eM::q>4){hO=2;J dB;}ek(eg);M K=d Zh zV A=d Zv zV B=d Z4 zV C=d[3]zV sz=B*C*K;d4.reserve(4*sz,A*B*C,zk aE,A*sz zz qa*ff=d4.ff.get zp M*ex=d4.ex.get zp f0*qW=d4.qW.get zp qX(ax,-1,qK ax);M v[4]=Yb dn[]={0 YE C,1}Zo&u=v Zv;u<A zi u)zc v2=qH Zv Z4 Zn;v2<=qC Zv Z4 Zn zi v2){v Z4=v2 Zo v3 zl qH Zv[3]Zn,qH Z4[3][v2]),e zP qC Zv[3]Zn,qC Z4[3][v2]);v3<=e zi v3){zL(iI++&1023)Y2 Y8){hO zq J dB;}v[3]=v3;M h=u+v2+v3;M l=L Zq,p=H Zq,id=v2*C+v3;z3<4 zh{M j=v XB l zl l,zm qw Xm,lo Xm-h zz p zP p,zk cQ Xm,hi Xm-h)Yd l>p zr zd av+p-l+1>aE){hO=3;J dB;}ex[u*B*C+id]=av-l;f0*iw=qW+av;av+=p-l ZD ll hN XI qX(hN+l YE(p-l z1*qK(ll zz qa*gQ=ff+id*K;M qB[]={0,x Zv Zn,x Z4[v2],x[3][v3]};z3<4 zh{qa*bZ=gQ+i*sz ZB v Za){ZI ZB h)bZ Zh zj qb;}M j=v2-(i==2),k=v3-(i==3)Zk ax Ze Zg!=u-(i==1)){ZI;qb;}M ll zl l,jU Ze Zg),rr zP p,cB Ze Zg)Zk ll>rr){ZI;qb;}fill(bZ+l,bZ+ll,dB);fill(bZ+rr zV bZ+p zV dB);M y=qB Za Zl f Zy c zq c<i zi c)f+=dL(c,v[c],y)Zl d1=i==1?0:w[qB Zv]Zf,d2=i==2?0:w[qB Z4]Zf,d3=i==3?0:w[qB[3]]Zf Zl*b2=gQ-dn Za*K;M k0=ll;for(;k0<rr;k0+=2 zu k=k0;D2 e0=load(b2+k)+load(a Zf+k),e1=load(b2+sz+k)+d1,e2=load(b2+2*sz+k)+d2,e3=load(b2+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bZ+k,e+load(z Zf+k)+f);
store(hN+k,gu(hN+k)|(t<<(i*2))zo zc k=k0;k<=rr ZK){qa e0=b2 Zg+a Zf Zg,e1=b2[sz+k]+d1,e2=b2[2*sz+k]+d2,e3=b2[3*sz+k]+d3 Zl p0 zl e0,e1),p1 zl e2,e3);M t=XT|((e1>e0)&(p1<=p0 zz bZ Zg zl p0,p1)+z Zf Zg+f;hN Zg|=t<<(i*2 zo}gQ[l]=h?dB:0.;iw Zh=hN[l]Zo k=l ZD k<=p ZK){qa e0=gQ[Yu],e1=gQ[sz+Yu]+b[qB Zv]Zg,e2=gQ[2*sz+Yu]+b[qB Z4]Zg,e3=gQ[3*sz+Yu]+b[qB[3]]Zg Zl p0 zl e0,e1),p1 zl e2,e3);iw[k-l]=hN Zg|XT|((e1>e0)&(p1<=p0 zz gQ Zg zl p0,p1 zo++used;ax[v2][v3]=u;jU[v2][v3]=l;cB[v2][v3]=p zv qa ag=dB;M h=ZJ zE 4 zh zd ff[(i z1*sz-1]>ag)ag=ff[(i z1*sz-1],h=i zI h<0){hO=4;J dB;}zE 4 zh v Xq d XB out=qp Zo t=n;t Yl t zu where=ex[(v Zv*B+v Z4)*C+v[3]]+v Zh;
#line 473 "CohortRelay-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
qa g ZH Z6 g),jz=ZF g-Z6 g-co*(ZF c-Z6 c)-g*zA(ZF e-Z6 e);J jz zv qe hY{M bl=8,dS,fZ,all Zl iN,ej Yq iM(zu cI[4],c YB{zs ag.Xr,j zj for(;j<c zi j zu z=cI Ze zI aR ZO Zc||V ZO.r<=Xw zW}zd j==c zM c==4 zg cI[c++]=x zv zC}qn ei(zw qa qw=zn zI qw+.01 Y8||!iM())J;qp=ag;zL eM::gM(qc))J;M av zq zE eM::q zh av*=eM::qz Za ZD M eg=av<(qr-qw)*25.e6?n:zk n,bl);M dP zj zE 20&&dP<2 Y2+.005<qr zh{ad out Zl bI=be(eg,out,qr-.003)zI hO)qu zi dS;all+=eg==n Zk bI>1.e-8&&ZF c<=B&&out Zs>aj ZX){qa bY=aj;qp=out;qT()zi fZ;dP zj ej Y3(Q+100000.*(n-1)Z0{zd eg==n zW eg zP n,eg*2)zi dP zv iN=zn-qw zv qe cL{qk i5{M t zx k zx qE zx qB zx o zx p zx l zx r zx aM zx suc zj}YM h4{M m zx bD zx eF zx fX zx fP zx dp zx de zx j5 zx interrupted zj ZU fR zx fz zx hH zj qa aD zj}Xi h4 bL Xi i5 z Zd Xi M m,D Xi M fi Xk hC Zd Xi M jq Xk ef Xk offset Zd Xi qj bq Xl Xi qa ey Wd bb,dd,aL Xi qd qa dB=-1e90 YM eT{qj ok Xl Zl regular Z4 Wd de Wd he XI}Xi eT jv Z4 Xi qf<zb>bit Xi short jY Wd jZ Xl Z4,jX Xl YM hI{qa f;M e;}Xi M cD(M z2){M d=m-k ZB h)J offset Zg+e ZJ M k0=offset Zg+k Zk h<k)J k0+2*((h-1)*d+b-Yu)+(e==b);J k0+2*(Yu)*d+(b-Yu)*k+(e==b?0:e);}qq qn fI(M z2,M&g,M&x){zL h zM e==k)g=x zj qv g=e,x=k;}YD h==k zM e==b)g=x zj qv g=e,x=b;}qv{g=h;x=(e==k?b:k zo}qq qn qW(M z2,M g,M x,M bY){zL g){jY Zg[e]=bY;J;}zd g+1==k zM x==k)jX Zg[e]=bY;qv jZ Zg Zc[e!=k]=bY;J;}
M i=cD(XN e);Yf v=bit[i>>6];qd ql q=zb Xj(i&63)Zk bY==x)v|=q;qv v&=~q;}qq M gI(M z2,M g,M x){zL g)J jY Zg[e]Zk g+1==k)J x==k?jX Zg[e]:jZ Zg Zc[e!=k];M i=cD(XN e);J((bit[i>>6]>>(i&63))&1)?x:k ZJ}qq qn define(Ye Yt cP){m YT beg zq zc qr:cP){zd qr<beg||qr>n YS i=++m;z Wb Xy t=beg;Xy k=qr-beg ZD Xy qE=zZ[beg];Xy qB=zZ[qr];Xy l zq Xy r=n-Xy k ZD z Za Zx=n ZD zJ=beg;j<=qr zN{zs zZ Ze;Xy o+=XJ;Xy p+=XE;jq Zc YK ef X9 j;Xy l zl Xy l,Xw-(j-beg zz Xy r zP Xy r,Xt-(j-beg zz}fi Xq qr;hC Xq hC Xn+Xy o;beg=qr ZD}z Zh zR qX(bq YE qK bq);zK zu i=jq Zc;XH zu j=jq Zf zI i!=j){bq Xm ZP z Ze ZZ zl z Ze ZZ,i);z Za Zx zP z Za Zx,j);}}}zG zj i<=m zh z4<=m zN{aP e=E[Xy qB][z Ze.qE];ey Xm=e.g-bb*e.e;}offset Zv Zy k zq k<=m ZK)offset[k+1]=offset Zg+k+(3*k-2)*(m-k);bit.resize((offset[m+1]+63)/64);bL.m=m;}qq zX hl(Ye M div,M g0,M cH){zd div<=1){X8;J z;}zX dy Zk g0==0 zu i ZH zk div,div-cH%div zz for(;i<n;i+=div)dy.qm(i);dy.qm(n);J dy;}qf<pair<qa,M>>w;z3<n zh{ql e=E[zZ Za][zZ XG];qN u=qV(i z1*2654435761u^(qV(zZ Za)*0x589965cdu+qV(cH)*0x90c4b9bdu);u^=u>>15;u*=0x85ebca6bu;u^=u>>13 Zl bT=cH?(.000000000232830644*qa(u)-.5)*24000.:0.;w Z5(e.g-bb*e.e+bT,i);}sort(w Zr w ZR,[](ql x,ql y){J x.qE!=y.qE?x.qE>y.qE:x.qG<y.qG;});M qH Xk qC Xk lo Xk hi Zd Yq fC Xz zF{qH Xq qC Za YK zs zZ XB lo Xq Xw;hi Xq Xt;}M a3=n,ju=2*div ZD
for(ql[_,i]:w){zd a3<=(n+div-1)/div zW M l=qH Za,r=qC XG zI r-l+1>ju YS hp zl lo[l],lo XG-(Yg-l)),hq zP hi[l],hi XG-(Yg-l YA hp>hq||g0>1&&hq-hp<zk 9,div+2)zr fC Za ZP--a3;qC[l]=r;qH Y7=l;lo[l]=hp;hi[l]=hq;}zF zL fC Za)dy.qm(i);J dy;}qq hI fa(qd eT&p,M z2){M t=k ZJ zL h){zL t)J{ey Zh[e],0};hI q{dB,-1};zJ ZH t-D);j<=t zN{qa v=p.he Ze+ey Ze[e]zI v>q.f){q={v,j}zv J q;}zd h<zm 1,t-D z1||h>t||b<=t||b>zk m,t+D)||!p.ok Zq Zm)J{dB,-1}Zk h<t){qa a=p.regular Zh Zq Zm+ey Zi[e],f=p.regular Zv Zq Zm+ey Zm[e];J a>=f?hI{a,t}:hI{f,b};}hI q{p.de Zm Zh+ey Zm[e],b};zJ ZH t-D);j<t zN{qa v=p.de Zm Ze+ey Ze[e]zI v>q.f)q={v,j};}J q;}qq qa b8(qd eT&p,M z2,M g,M x,M L,M Op,qa c8){zd L-z[e].k+1<z[e].l||L-z[e].k+1>z[e].r)J dB;hI v=fa(p,k,g,x,e)zI v.f<-1e80)J dB;qW(XN e,g,x,v.e)zi bL.hH;J v.f-dd*(Op-z[e].o)*z[e].p+c8;}qq qn il(YQ){Z7 p=jv[(Yu)&1];Yf q=jv[k&1];M hi zP m,k+D),lo ZH k-D z1;qd M sz=fi Zg,o=hC Zg Zo e ZH k-D);e<=k zi e){q.he[e]=b8(p,k YE 0,e,e==k?0:e,e==k?0:k,sz,o,0. zo zc h=lo;h<=k zi h){Z7 A=z Zq Zo b=k ZD b<=hi zi b){Z7 Z=z Zm;M L=sz-A.k+Z.k,Op=o-A.o+Z.o Yq as=A Zx>k&&Z ZZ<=k&&!bq Zq Zm&&A.r>=L+1&&Z.l+Z.Yu<=L;q.ok Zq Zm=as ZB as)qb zi bL.fR Zk h<k){q.regular Zh Zq Zm=b8(p,XN XN L,Op,aL);q.regular Zv Zq Zm=b8(p,XN b,h,k,L,Op,aL);bL.fz+=2;}qv{q.de Zm Zh=b8(p,XN b YE 0,L,Op,aL)Zo e ZH k-D);e<k zi e)q.de Zm[e]=b8(p,XN e,e YN L,Op,aL);bL.fz+=1+k-zm 1,k-D);}}}}
qq qj gx(ad&q,Ye YQ,M qB){M seq Xk h zx b zx e=qB;M i=k;for(;i>0 XQ){zd e<1||e>m zg seq Xq e;M g,x;fI(i,h YN e,g,x);M j=gI(i,h YN e,g,x);h=g;b=x;e=j;}zd h||b||e zg for(i=k ZD i<=m zh seq Za YK q=a;M dA zx aX Xz z3<=m zh{M t=seq XF t<1||t>m||aX Zi zg aX Zi zq zc s=z Zi.t;s<z Zi.t+z Zi.k zi s)Xf[++dA]=zZ[s];}zd dA!=n YH at Xz for(i=1 ze{zs Xf XF at Zc Wf zJ:Zb aM)zL at Ze zg at Zc YK}q.qO zp zC}qq qj be(ad&out,Ye Yt cP,M bl,qa dL,qa c8,M cg,zw qa qw=zn;bL zR bb ZH a.g)*.000002;dd ZH a.g)*bs*dL;aL=c8 Zk cP Zu||cP.back()!=n zg define(a,cP);D zP m,zm 1,bl zz M qB Zy k zq k<=m ZK){zd k>1 Y2 Y8){bL.interrupted zq qu;}il(k);qB=k;}bL.bD=qB Zl qh=cg?-1e85:a Zs+1e-13 Yq ic=qc Zo e ZH qB-D);e<=qB zi e){zd jv[qB&1].he[e]<-1e80)qb zi bL.eF;ad q ZB gx(q,a,qB,e)){++bL.fP;qb;}++bL.fX zI q.c>B||q Zs<=qh zr zd cg zu dh zx fM zj zK)zd Xf Zc!=zZ Zc){++dh;fM zl fM,abs(x-ef[Xf Zc])Yd dh<zk 5,n-1)||fM<zk zm 3,n/35),n-1)zr}qh=q.YU out=q;ic ZP}bL.dp=ic;bL.aD=zn-qw;J ic;}}qg qj fj(ad&out,zB aA,qa qr,qj cg=qs,M iJ=0){zd n<5||qr-zn<.003 zg cL::bb ZH aA.g)*.000002;M div=1+2*(iJ%2!=0)Yp cP=cL::hl(aA,div,2,iJ z1;J cL::be(out,aA,cP,(div==1?96:150),1.,cg?(div==1?110.:180.):0.,cg,qr);}

qe b7{qy M i2=6 YM cu{M i zx j zx k zx fk zx fl YC ah zj aP g{}Zl qJ=-1e90;}YM i6{cu a[i2];M n zj};M iB,ft,gK,dp,dV,fF,iy,dh;ZU iS,cG,rej Zl bI,aD;qn qA(i6&b,cu x){YQ zP b.n,i2-1)zI b.n==i2&&x.qJ<=b.a Zg.qJ)J Yc(k&&x.qJ>b.a[Yu].qJ)b.a Zg=b.a[Yu],--k;b.a Zg=x;b.n zP i2,b.n z1;}aP qH(Ye YZ j){J E[zZ Xn][zZ Ze]-E[zZ Xn][zZ Za];}aP qC(Ye YZ j,M w){J E[zZ[j+w-1]][zZ[i+w]]-E[zZ[i+w-1]][zZ[i+w]];}cu f8(Ye qd ll*O,qd ll*P,YZ j,M w){ll q=O[i+w-1]-O Xn,r=O[j+w-1]-O XD,p=P[i+w-1]-P Xn,s=P[j+w-1]-P XD ZY dL=(r-q)*(P XD-P[i+w-1])+(p-s)*(O XD-O[i+w-1])+r*p-q*s;aP e=qH(a,i,j)+qC(a,i,j,w)+qH(a,j,i)+qC(a,j,i,w);J{i,j,w,M(r-q),M(s-p),dL,e};}qj f9(cu a,cu b){zG:{a.i,a.j})zJ:{b.i,b.j})zd i<j+b.k&&j<i+a.k)zC J qc;}pair<ll,aP>ir(Ye cu x,cu y){ll c=x.ah+y.ah;aP e=x.g+y.g;M L Z4={x.i,x.j},R Z4={y.i,y.j}Yp h9 Ya(M a0,M a1,M b0,M b1){J E[zZ[a1]][zZ[b1]]-E[zZ[a1]][zZ[b0]]-E[zZ[a0]][zZ[b1]]+E[zZ[a0]][zZ[b0]];}Zo p zj p<2 zi p)zc q zj q<2 zi q){qd M i=L[p],j=R[q],sign=(p==q?1:-1)Zk i<j){c+=ll(sign*x.fk)*y.fl Zk i+x.k==j)e=e+h9(i+x.Yu,L[p^1]+x.Yu,j,R[q^1]);}qv{c+=ll(sign*y.fk)*x.fl Zk j+y.k==i)e=e+h9(j+y.Yu,R[q^1]+y.Yu,i,L[p^1]);}}J{c,e};}qa bS(ll t,M g,M r){J(g?log(qa(g)):-60.)-t*bs-zA r;}qj ei(ad&out,Ye qa bn){zd n<24||zn+.009>=bn zg++iB;qd qa t=zn,du=t+.70*(bn-t),fB ZH a.g),gz=zA fB,pay=fB*bs Yp L=Yn>>(),R=Yn>>zp
ll O XC P Zd{};zF{O Xq O Xn+V[zZ Za].o;P Xq P Xn+V[zZ Za].p;}ql bx Ya(aP e){J e.g-gz*e.e;}Zo w:{7,1,13,3,21,5,34,9}){zd w*2+1>n||zn>=du YS l Xk r XI ZA ee Xk bk XI z3+w-1 zf i){Xx zq r Xq n-w ZD zH<w zN{zs zZ[i+j];Xx zl Xx,Xw-j);r Za zP r Za,Xt-j);ee Za zS x);bk Za|=c6 Zc;}}z3+w*2 zf i){zd(i&7)==0 Y2>=du zW M z=w>=5?1:0;zJ zl i+w zV Xx);j<=r Za zN{zd i<XM||i>r Ze||(bk Ze&ee Za).any()zr++iS;cu q=f8(a,O,P,i,j,w)Zl v=bx(q.g)-pay*q.ah;Xe(qH(a,i,j zz qA((*L)Za ZO,q);Xe(qH(a,j,i zz qA((*L)Ze ZO,q);Xe(qC(a,i,j,w zz qA((*R)[i+w-1]ZO,q);Xe(qC(a,j,i,w zz qA((*R)[j+w-1]ZO,q);}}}qa bY=a Zs,ag=bY ZX Yq gL=qc Zo k zq k<n ZK){zd(k&7)==0 Y2+.0007>=bn zW for(Yf a0:(*R)Zg)for(Yf a1:(*L)[k+1])zE a0.n zh zH<a1.n zN{cu x=a0.Xr,y=a1.X1 Zk f9(x,y)zr++cG Yp[dL,e]=ir(a,x,y);qd ll c=a.c+dL Zk c>B zr qd qj m0=a.c+x.ah>B||bS(a.c+x.ah,a.g+x.g.g,a.e+x.g.e)<bY ZX;qd qj m1=a.c+y.ah>B||bS(a.c+y.ah,a.g+y.g.g,a.e+y.g.e)<bY ZX;zL m0&&!m1 zr qd qa v=bS(c,a.g+e.g,a.e+e.e)zI v<=ag zr ad q=a Yp iP Ya(cu z){zE z.k zh swap(Xf[z.i+i],Xf[z.j+i]zo;iP(x);iP(y);q.qO Zp q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qb;}ZA aX Yq as ZP zF{zs Xf XF Xw>i||Xt<i||(c6 Zc&~aX).any()){as Z9 qu;}aX zS x);}zL as zr qd M width zl x.k,y.k);iy zl iy,width);dh zl dh,2*(x.k+y.k zz dV+=m0&&m1;fF+=a.c+x.ah>B||a.c+y.ah>B;ag=v;out=q;gL ZP}}++ft Zk gL){++gK;bI zl bI,ag-bY zo
aD+=zn-t;J gL;}}

qe ab{qy M K=5,g7=32 YM jR{M l zx r=ZJ M dA()qd{J r-l+1 zv YM hP{M qE zx qB zx dA zx o zx p YC c YT g zx e zj}YM eP{YQ zj jR s[K];}YM g8{ll c;M g,e;}YM cC{qd ad*b2=nullptr;M b4 XC O XC P XC G XC R Zd{}ZY C Zd{};short bk Xl Yb cp Xl{}Zl gz zx dL zj qn load(zB a){b2=&a;gz=zA a.g;dL=qa(a.g)*bs;zF{zs zZ XB b4 Zc YK C Xq C Xn+ll(O Xn)*XE;O Xq O Xn+XJ;P Xq P Xn+XE Yp d=E[zZ Xn]Zc;G Xq G Xn+d.g;R Xq R Xn+d.e;}zK){fill_n(bk Zc,n+2,short(0 zz fill_n(cp Zc,n+2,short(n+1 zz Xv)bk Zc[b4 Zf]=b4 Zf;XH)cp Zc[b4 Zf]=b4 Zf;zF bk Zc Za zl bk Zc Xn,bk Zc Za)ZG n;i>=1 XQ)cp Zc Za zP cp Zc XG,cp Zc Za);}

}hP iL(M l,M r)qd{zd l>r)J{};J{b2->a[l],b2->a Y7,r-l zV O Y7-O[l-1],P Y7-P[l-1],C Y7-C[l-1]-ll(O[l-1])*(P Y7-P[l-1]),G Y7-G[l],R Y7-R[l]};}qq qn hh(hP&b,qd hP&a){zL a.dA)J ZB b.dA){b=a;J;}aP d=E[b.qB][a.qE];b.c+=a.c+ll(b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.dA+=a.dA;b.qB=a.qB;}qa ew(ZV)qd{J E Xp.g-gz*E Xp.e;}}Xi cC st;Xd fq(qd g8&w){J(w.Z8(qa(zm w.g,1))))-w.c*bs-zA w.e;}qj as(zB a){zd a.c>B YH x Zd{};zF{M t=zZ XF t<1||t>n||x Zi||V Zi.l>i||V Zi.r<i zg zc p:V Zi ZZ)zL x[p]zg x Zi zq}zC}}qe eW{qL Yi jR;qL Yi eP;qL Yi cC;qL Yi hP;qL Yi g8;qL Yi st;qL I=__int128_t;qy ll eN=Ym 62 YM bE{eP t Z4;}YM dE{bE c{};M h=-1,k=-1 Zl gZ=-1e99;g8 gX{};}YM D{bE c;hP T Z4 Yb back{};M w Xk m zx lo Z4 Yb hi Z4 Yb lb XC j6 Z4{-1,-1};M md XC ml XC dg Z4 XC dr Z4 Zd{}ZY fc Z4 Zd{};g8 c0{};I P1 XC qP YC bJ[2*N+32];I upper[2*N+32];M qz zj qj ek(qd bE&cc){c=cc;T Zh zR T Zv zR back zR m zj j6 Zh=j6 Zv=ZJ M qp zj qN char cx XC bv Zd{};M j4[Yi g7],aK[Yi g7],as Zy Z1 zM XY k<1||XY k>Yi K zg zQ<XY k ZK){ql s=XY s Zg zI s.l<1||s.r>n||s.l>s.r zg zG=s.l;i<=s.r zh{zd cx Za||qp==Yi g7 zg cx Xq z ZD bv Xq qp ZD j4[qp]YK aK[qp++]=z;}cC::hh(T ZO,Z2 iL(s.l,s.r)zo}M L=X6 dA+T Zv.dA;M gJ Zd{};w Zh YB{zL cx Za){w[++m]=Zz Xr;gJ Xq m zv w[m+1]Zy Z1){lo ZO zj hi ZO=m;}zQ<qp ZK zu i=j4 Zg,x=Zz Xr,z=aK Zg;
lo ZO zl lo ZO,Xw-Yu);hi ZO zP hi ZO,Xt-Yu)Zo p:Zb aM zu h=Z2 b4[p]zI cx Zq zM bv Zq>=bv Za zg}qv lo ZO zl lo ZO,gJ Zq zo zc p:Zb suc zu h=Z2 b4[p]ZB cx Zq)hi ZO zP hi ZO,gJ Zq-1 zo}M O zx P zx G zx R YC c7 zj lb Zh zj z4<=m zN{zs w Ze;M l=Xw,r=Xt Zk j<l||j>r)hi Zh zP hi Zh,Yo)Zk j+L<l||j+L>r)lo Zv zl lo Zv,j);lb Ze=j+X6 dA<l||j+X6 dA>r?j:lb XD;c7+=ll(O)*XE;O+=XJ;P+=XE Yp e=E[w XD]Zc;G+=e.g;R+=e.e;}zd lo Zh>hi Zh||lo Zv>hi Zv||lo Zh>hi Zv zg c0={c5+c7+X6 c+T Zv.c+ll(X6 o)*T Zv.p,Q+G+X6 g+T Zv.g,R+X6 e+T Zv.e};M so zx sp zj zH<=m zN{qd zs w Ze,y=w[j+1]zI j)so+=XJ,sp+=XE Zo Z1){Z7 t=T ZO Yp e=E Zc[t.qE]+E[t.qB]Zf-E Xp;dg ZO Ze=e.g;dr ZO Ze=e.e;fc ZO Ze=ll(so)*t.p+ll(t.o)*(P-sp zo ql fD=E[X6 qB][T Zv.qE]+E Xp-E[X6 qB]Zf-E Zc[T Zv.qE];md Ze=fD.g;ml Ze=fD.e;}zC}qg g8 qh(M h,YQ)qd{qj eq=h==k;J{c0.c+fc Zh Zq+fc Zv Zg,c0.g+dg Zh Zq+dg Zv Zg+(eq?md Zq:0),c0.e+dr Zh Zq+dr Zv Zg+(eq?ml Zq:0)};}ad jN(M h,YQ)qd{ad out;M v zj zH<=m zN{zc Z1)zd(z?k:h)==j){ZS<XY k zi t){ql s=XY s Zi ZG s.l;i<=s.r zh ZF a[++v]=Zz Xr zv zd j<m)ZF a[++v]=w[j+1];}ZF qO zp J out;}qg I aN(M g,ll ah,M dm)qd{J I(g)*(I(500000)*B)-I(Zz g)*(I(ah)*500000+I(dm)*B);}qn jJ(){qP=aN(c0.g-Zz g,c0.c-Zz c,c0.e-Zz e);qz zq qo(qz<m z1 qz<<=1;zE qz zh zd i<lo Zh||i>hi Zh){upper[qz+i]=-(I Xj 124);bJ[qz+i]=eN;}
qv{upper[qz+i]=aN(dg Zh Za,fc Zh Za,dr Zh Za);bJ[qz+i]=fc Zh XB}zG=qz ZJ i XQ){upper Za zl upper[i*2],upper[i*2+1]);bJ Za zP bJ[i*2],bJ[i*2+1]zo}ZT class F>qn visit(M t,M qH,M qC,M l,M r,I cS,ll b9,YQ,F&f)qd{zd r<qH||qC<l||upper Zi<=cS||bJ Zi>b9){J;}zd qH==qC){f(qH,k,qh(qH,k zz J;}M gm=(qH+qC)>>1;visit(2*t,qH,gm X7);visit(2*t zV gm zV qC X7);}ZT class F>qn search(F&&f){jJ zp zc k=lo Zv;k<=hi Zv ZK zu l zl lo Zh,lb Zg),r zP hi Zh,k)zI l>r zr zd r==k){ql g=qh(k,k)zI g.c<=B&&aN(g.g-Zz g,g.c-Zz c,g.e-Zz e)>0)f(k,k,g)Yl r;}zd l>r zr I cS=-(qP+aN(dg Zv Zg,fc Zv Zg,dr Zv Zg zz ll b9=B-c0.c-fc Zv Zg;visit(1 YE qz-1 X7);}}}YM eQ{qa qw zj dE ag;qn init(zB a){ag.gZ=a.YU qw=zn;}qn fh(dE&r,qd bE&c,M h,YQ,g8 g,qa v){zd v>r.gZ+1e-13)r={c,h,k,v,g};}qn ei(qd bE&c){D d ZB d.ek(c))J;d.search([&](M h,YQ,g8 g zM g.c>B){J;}qa v=Yi fq(g);fh(ag,c,h,k,g,v);});}ad jh(qd dE&r)qd{zd r.h<0)J*Z2 b2;D d ZB d.ek(r.c))J*Z2 b2;ad z=d.jN(r.h,r.k)Zk z.c!=r.gX.c||z.g!=r.gX.g||z.e!=r.gX.e||!Yi as(z))J*Z2 b2;J z;}

}YM dD{M u,v,a,b;float bS;};qg eP iu(M l,M r){eP c;c.k zq c.s Zh={l,r};J c;}qn gs(eQ&u,Ye M aE,zw u.init(a);Z2 load(a);qf<dD>eG;eG.reserve(n*50);z4<n zN for(ql p:array<pair<M,M>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}){zs j-p.qE zV y=j+p.qG zI x<1||y>n zr qa jM=XV(zZ[x-1],zZ[y+1])+XV(zZ Ze,zZ[j+1])-XV(zZ[x-1],zZ[j+1])-XV(zZ Ze,zZ[y+1])Zl aJ=log1p(zk V[zZ Ze].r-V[zZ Ze].l,V[zZ[j+1]].r-V[zZ[j+1]].l zz eG.qm({x,j,j zV y,float(jM+(p.qE+p.qG==2?20000:0)+820*aJ-1450*(p.qE+p.qG))}zo zF{zs zZ XB zL(i&15)Y2 Y8)J YM Z{float v;M dz;};Z dY[5];for(Yf t:dY)t={-1e30f,0};zQ zf k zM k==i||k==Zw YS eX=k-(k>=i)+1 Zk eX<Xw-1||eX>Xt+1 YS j=zZ Zg,y=zZ[k+1]Zl gX=XV(j,x)+XV(x,y)-XV(j,y)+XV(zZ Xn,zZ XG)-XV(zZ Xn,x)-XV(x,zZ XG)ZY dc=ll(Z2 O Zg-Z2 O Xn)*XE-ll(Z2 P Zg-Z2 P Xn)*XJ;gX-=Z2 dL*dc Zk gX<=dY[4].v YS s=4 Yc(s&&gX>dY[s-1].v)dY[s]=dY[s-1],--s;dY[s]={float(gX),k};}for(ql z:dY)zd z.v>-1e25f zu k=z.dz;M p=Z2 bk Zc Xn,q=Z2 cp Zc XG;M iq[]={k,k zV p>k?p:0,q<=k?q:0};zJ:iq)zd j>=1&&j<=n&&abs(i-j)>1){M l zP i,j),r zl i,j);eG.qm({l,l,r,r,z.v+float(21000.-95*zk 120,abs(i-j)))}zo}}sort(eG Zr eG ZR,[](qd dD&i,qd dD&j){J i.bS!=j.bS?i.bS>j.bS:array<M,4>{i.u,i.v,i.a,i.b}<array<M,4>{j.u,j.v,j.a,j.b};})Xi qV ax Xl Xi qV fp=0 zi fp;M aD zj for(Yf a0:eG zM aD>=aE||(!(aD&7)Y2 Y8)zW zd a0.u==a0.v&&a0.a==a0.b zM ax[a0.u][a0.a]==fp zr ax[a0.u][a0.a]=fp;}
eP f=iu(a0.u,a0.v),g=iu(a0.a,a0.b);bE c{{f,g}},d{{g,f}};u.ei(c);u.ei(d)zi aD;}}

}

qe ev{qj gi(zB aV,ad&dR,qa du,M gq=680){zd&aV==&dR zg dR=aV Zk zn+.008>=du||!Yi as(aV)zg eW::eQ f;eW::gs(f,aV,gq,du);ad q=f.jh(f.ag)Zk q Zs<=aV Zs ZX||!Yi as(q)zg dR=q;zC}}



qe ct{qk eR{ll ah Xz M bI X4 dm Xz};


qn fm(eR&t,zB u){ll bP YB{zs u.Xr Yp e=E[u.a Xn]Zc;t.ah Xq t.ah Xn+bP*XE;t.bI Xq t.bI Xn+e.g;t.dm Xq t.dm Xn+e.e;bP+=XJ;}}qj gw(ad&out,Ye zB d,M an,qa bn){zd zn+.001>=bn zg ZA bW;zX c2{0}Yq bG Z9 zF{bW.flip(zZ Za);bW.flip(d.Xr)Zk i==an)bG=bW.any Zp bW.none())c2.qm(i);}zd an&&!bG zg eR X,Y;fm(X,a);fm(Y,d)Yq dK=qc Zl bY=-1e90;M qH zx qC YC cc YT gg zx rr Zy l:c2){zd(an&&l>=an)||zn>=bn zW zc r:c2){zd r<=l||r<=an zr ll c=a.c+Y.ah Y7-Y.ah[l]-X.ah Y7+X.ah[l]Zk c>B zr aP e=E[zZ[l]][d.a[l+1]]-E[zZ[l]][zZ[l+1]]Zk r<n)e=e+E[d.a Y7][zZ[r+1]]-E[zZ Y7][zZ[r+1]];M g=a.g+Y.bI Y7-Y.bI[l+1]-X.bI Y7+X.bI[l+1]+e.g;YQ=a.e+Y.dm Y7-Y.dm[l+1]-X.dm Y7+X.dm[l+1]+e.e Zl s=(Z8(qa(zm 1,g))))-c*bs-zA k Zk s>bY ZX){bY=s;qH=l;qC=r;dK ZP cc=c;gg=g;rr=k;}}}zL dK zg out=a ZG qH ZD i<=qC zh ZF a Xq d.Xr;ZF qO Zp ZF c!=cc||ZF g!=gg||ZF e!=rr||!Yi as(out)zg zC}}

qe b5{ad eo Z4;M qi,bR,dU,dp Zl cJ,d8[3];qn jw(ad&qP,zB gP,M cH,qa bn){zd equal(qP.Y6 qP.a YF gP.a z1)J zi bR;ad aQ Zl v=qP.YU zL ct::gw(aQ,qP,gP YE bn)||aQ Zs<v+1e-13)J;++dU;cJ zl cJ,aQ Zs-v);d8[cH]zl d8[cH],aQ Zs-v);
#ifdef COHORT_HOLD
J;
#else
++dp;qP=aQ;
#endif
}qn jC(qa ai,zw zL qi)J Xi M bu zj zd bu>1||ai<(bu?.69:.29)||zn+.10>qr)J;M ph=++bu;ad p=ag Zl dy zP qr-.070,zn+.007);jw(p,eo Zh,ph,dy)zI zn<dy)jw(p,eo Zv,ph,dy)Zk p Zs>aj ZX){qp=p;qT zp qI zp zH<=n Y9)aS[zt Ze]=W[zt Ze][zt[j+1]];}}}
#ifndef RELAY_MODE
#define RELAY_MODE 2
#endif
qe h2{M jb=RELAY_MODE,aOk,bOk,fZ,h7,bW,ih,aO,h5,mismatch;ZU cY Z4,aZ Z4 Zl gB,ce,iX,iY,dj Yq as(zB p){zL Yi as(p)zg ad t=p;t.qO zp J t.c==p.c&&t.g==p.g&&t.e==p.e;}qn ei(qa t0,zw qd qa f2=qr-t0 Zk n<24||f2<.17){cM(t0,qr,qc);J;}++h7;ad bA Z4{ag,ag},fN Z4{ag,ag},p=ag,q=p Zl t=zn Yq A=fj(p,bA Zh,zk qr-.11,t+.18*f2),qs,1);iX=zn-t;zL A||!as(p))p=bA Zh;qv++aOk;t=zn Yq found=ev::gi(p,q,zk qr-.09,t+.12*f2),520);iY=zn-t Zk found&&as(q))p=q,++bOk Yq cE=!equal(p.Y6 p.a YF ag.a z1;bW=cE;gB=p Zs-ag.YU bA Zv=fN Zv=jb?p:ag;zL cE){++ih;ZN cM(zn,qr,qc);J;}zb dq=cz Zl qw=zn,dy=t0+.72*f2 Yc(zn<dy){qd qa jj zP 1.,(zn-qw)/zm.001,dy-qw zz qa ds=aa*(.30*pow(.12,jj zz dq^=dq<<7;dq^=dq>>9 ZB dq)dq=21 Zo i0 zj i0<2;i0++zu i=(i0+aO)%2;qp=bA XB qI zp cz=dq;zQ<1536 ZK){++cY XB cs u ZB er(u,aT(12))||!u.ok()zr u.ge Zp Z6 c+u.dc>B zr qa qZ=u.dx.g-zm Z6 g,1000)*(zA u.dx.e+u.dc*bs)Zk qZ<0&&qZ<ds Wi zr u.apply()zi aZ Za Zk qp Zs>fN Za Zs)fN Xq qp zI Z6 c<am.c)am=qp;}bA Xq qp;}zL jb&&(!equal(fN Zh.Y6 fN Zh.a YF fN Zv.a z1||!equal(bA Zh.Y6 bA Zh.a YF bA Zv.a z1))++mismatch zi aO;}cz=dq;dj=zn-qw;ce=fN Zv Zs-fN Zh.YU M gJ=jb==2&&ce>1e-13;fZ=ce>1e-13;h5=gJ;b5::eo Zh=fN[1-gJ];b5::eo Zv=bA[1-gJ];b5::qi=2;ad fY=fN[gJ];b5::jw(fY,fN[1-gJ]YE zk qr-.03,zn+.005 zz qp=fY;qT zp qI zp cM(zn,qr,qc);}}qn f7(zw zd zn Y8)J;ZN ii zp b6::init zp
zE 4096 zh{bT Xq-log(-log((i+.5)/4096. zz bT[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zo qa qw=zn,dF=ig YO;ZE We;M aZ zx b3 YC fw zx jK zx iO zx jB zx ax zj qa bu=qw Yc(qs){zd(fg&15)==0||aC-ax>=250000){bu=zn;ax=aC;}zd bu Y8)J Zl ai=(bu-qw)/(qr-qw);b5::jC(ai,qr)Xi qj fG Z9 zL fG&&ai>.60&&n>=31&&qr-bu>.29){fG ZP ad q Yq ic=b7::ei(q,ag,zk qr-.14,bu+.107 zz
#ifndef SEAM_BLOCKS_KEEP
zd ic&&q Zs>aj ZX){qp=q;qT()zi b7::dp;qI zp zQ zf k)aS[zt Zg]=W[zt Zg][zt[k+1]];}
#endif
bu=zn zI bu Y8)J;ai=(bu-qw)/(qr-qw);}dC::f6(ai)zI dC::aO&&ai>=dC::jr){ad current=qp Zl bY=aj;hY::ei(qr);dC::final(qr);qp=aj>bY+1e-12?ag:current;qI zp ZE We;dC::aO zj bu=zn zI bu Y8)J;ai=(bu-qw)/(qr-qw zo eV r{};r.ae=aT(n z1;M jI=(eD&2)?aT(gG):3 Yy jI zi j zu d=aT(n z1 Yp w=[](YQ){J W[zt Zg][zt[k+1]];}zI w(d)<w(r.ae))r.ae=d;}++fg;M lo=n,hi YT cd=(eD&2)?jf+aT(h8):4+aT(14);cs et[64];zY hQ dG;copy_n(zY iE,2,zY bo)Yp cR Ya(M e){zs zt[e],y=zt[e+1];M*p=&W Xp;dG.df(*p,-zY S*(1+zY bu)zo Zl T=(eD&1)?dF:aa*(ig*(1.-ai)+.006*ai);ad ij,hs=qp Zl hr=qp Zs,hx=aj Zl eb=-1e100;M a9 zj au::f1 af{};Y5 hU wait Yb ej{}Yq bC=qc,d5=qc,j3=qc,eu=qc,contains Z9 qj bD=qc,bw Z9 zQ<cd ZK){r.beta=(k+1==cd)?0.:i1+fW()*(iZ-i1);r.ds=aa*jm*(1.-jA*ai)*fW zp r.d7=Z6 g*bs;zY bu=k;r.cZ(wait,k+2<cd,k);r.scan Zp k&&bm&&et[Yu].b==et[Yu].c&&zY bo Zh&&aT(100)<dW){ql p=&et[Yu]Zk bm>1){bR<1>(r,p);bR<-1>(r,p Z0 zd Z3 1)bR<1>(r,p);qv bR<-1>(r,p Yd aT(100)<eI&&((Z3 1)?bR<1>(r):bR<-1>(r)))++eB zI k)h3::jx(r.ae,r.aq)Zk af.as){qL qe au zi cY Zl cO=af.aD+zm 0.,r.aq)Yq back=cO+dO YO<af.g9+h3::c8(af.bj)zI dQ==2)back=back&&k<=2 Zk dQ==3)back=back&&ai>.42 zI back){++gy;af.reverse(dG);wait=ej;bC=j3;d5=eu Yl k;bD ZP r.za=af.other;r.qx=af.bj;r.aq=af.g9;r.qG=-1.e100 zi af.qi;}af.as Z9}zd r.aq<-1e10 zW qa qD=Z6 YU M gn=dG.used;zY bu=k;ej=wait;j3=bC;eu=d5;bC|=d5;cs q=r.za;et Zg=q;q.ge zp
cR(Xf);cR(q.b);cR(q.d)zI q.b!=q.c)cR(q.c);lo zP lo,Xf);hi zl hi,q.d);q.apply()zi ep Yp c3 Ya(M i zu&w=W Xs[zt XG];dG.dT(w);aS Xs=w;};c3(Xf);c3(q.d);c3(Xf+q.d-q.c)zI q.b!=q.c)c3(Xf+q.d-q.b);qT zp r.ae=r.qx Zk(Y5 dQ&1)&&k+1<cd)d5=wait.apply(q,r.ae)Zl val=Z6 YU b6::sample(r.ae,val)Zk val>eb){ij=qp;eb=val;a9=k ZD bw=bD;contains=bC zI bD)++au::gL;}zd au::dQ&&af.qi<au::gk&&r.aq-r.qG<au::hA YO&&k+1<cd){qa aD=(val-qD)*ar zI aD<r.qG-au::gH YO){af.a4=q;af.other=r.bg;af.qP=gn;af.aD=aD;af.bj=r.aG;af.g9=r.qG-au::ib*r.ds*3.;af.as=qs zv zd(ep&63)==0||aC-ax>=250000){bu=zn;ax=aC zI bu Y8 zW}zd eD&4){qa dk=(val-hr)*ar-zk 0,W[zt[r.ae]][zt[r.ae+1]])Zk(Y5 dQ&4)&&k+1<cd)dk+=wait.hw Zp dk<-(dy YO+ez*T)&&!af.as)qu zv dG.iW Zp b6::qi)b6::cQ(b6::qi>=cd)zi b3 Zk a9&&eb>hr+T/ar Wi){qp=ij zI eb!=hr){++aZ;jK+=a9;}qv++jB Zk aj>hx){++fw zI contains)++Y5 gv zI bw)++au::eE zv qv{++iO;qp=hs;}zd(eD&1)&&b3>=gc){qa target=jl*pow(1.-ai,gb)+eK;dF=qY(dF*exp(en*(target-qa(aZ)/b3)),.004 YO,jH YO);aZ=b3 zj}zd(eD&8)&&qp Zs<aj-24.*T/ar){qp=ag;lo zj hi=n;}zd hi>lo zM(hi-lo)*12>n)qI zp qv bz(lo zV hi)ZG lo;i<=hi zh We;}b6::sync(zo}qe i7{qL qe dC;M cA Xk d6 Xk el Xk qE Wd ht[g4*8]ZY cX Xk dS,av,e9,iV;bF by Zd YM h1{ll qh;U qS;M aA,k;}ak[g4*2];M hj(M t,qd bF&ap zu d=t ZJ for(;;zu b=qE Zi YJ,cq zj zE 8 zh cq+=__builtin_popcountll(ap.Xr&by Zm.Xr);M qi=t-1-(b-el Zm)+cq zI qi==el Zm)J b zI qi<0||qi>=d)J 0;d=qi zv
qj be(qa qr,M aE,qj ay,ll a8){++dS;aY*an=GA,*qx=GB;aY&aV=an Zh;aV zR M qJ Xk l Xk o Xk p Xk freq Xz zF{cA Za YK o Xq ay?Xu p:Xu o;p Xq ay?Xu o:Xu p;}sort(cA zV cA YF[&](ZV){M z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});ZE{cnt Za zj bX Wb qM Wb by Wb}U bf zx cm=479811351 ZY ed=c5;op Zh YB{zs cA XB qJ Zc YK d6 Xq ay?YW Xw:Xt;l Xq ay?YW Xt:Xw;++freq[d6 Za];qM[Xx]zS i);by[d6 Za]zS i)ZB(i&31))aV ZZ[i/32]=bf;op Xq(U(p Zc)<<32)+o Zc;ed+=ll(M(bf))*p Zc;bf+=op XB cm^=cm<<13;cm^=cm>>7;cm^=cm<<17;bU Xq cm;aV Xa zS i);aV.qS^=bU XB}zF{zs cA XB cX Za zj z4<i zi j zu y=cA Ze zI d6 Za<=XM||(ay?c6 Xp:aR Xp))cX Za+=o Zc*p Zf-o Zf*p Zc;}ed+=cX XB Z7 qQ=ay?Zb suc:Zb aM Zk qQ Zu)aV.aU zS i)Zo y:qQ){M j=qJ Zf ZB bX Za.ci(j)){bX Za zS j);cp Ze[cnt Ze++]=i zv freq Za+=freq Xn;el Xq i-freq Za Yy 8 zN{qM Za.X1|=qM Xn.X1;by Za.X1|=by Xn.X1 zv zd ed>a8 zg zc t=n;t Yl t)zc d zj d zf d)qE Zi YJ=el Zi<=d?t:qE[t+1]YJ;ZC)XS(i<=n?op Za:0 zo M qi=1,sz=8 Yc(sz<8*aE)sz*=2;aI Zh.dc=ed;zO zM zT M eO YC dw=a8;qX(ht YE sz*qK(M zz ql gV Ya(){++iV Yk(ak,ak+aE,ak+eO,[](qd h1&a,qd h1&b){J a.qh==b.qh?a.qS<b.qS:a.qh<b.qh;});dw=ak[aE].qh;eO=aE;qX(ht YE sz*qK(M zz zH<eO zi j zu u=ak Ze.qS&(sz-1)Yc(Wa)u=(u z1&(sz-1);Wa=j+1 zv Zo g zj g<qi zi g){zL(g&63)&&zT Yf z=an[g];M b=hj(t,z Xa)zi av;zE 8 zh{
U mask=z.aU.Xr&qM Zi.Xr&by Zm.Xr Yc(mask zu k=i Y1(mask);mask&=mask-1 zi e9;U a=qD(z,k)ZY br=ll(M(op Zg))XK-cX Zg ZY v=aI[g].dc+br zI v>dw zr U qS=z.qS^bU Zg;M u=qS&(sz-1)Yc(Wa){Yf bY=ak[Wa-1]zI bY.qS==qS){bF x=z Xa,y=an[bY.aA]Xa;x.hk(k);y.hk(bY.k);zL memcmp(&x,&y,qK x)zW}u=(u z1&(sz-1 zo zL Wa){Wa=++eO;ak[eO-1]={v,qS,g,k};}YD v<ak[Wa-1].qh)ak[Wa-1]={v,qS,g,k}zI eO==aE*2)gV(zo}}zL eO zg zd eO>aE)gV zp qi=eO Yy eO zN{ql u=ak Ze;YQ=u.k;cG Zi Ze=(u.aA<<9)|k;aI Ze.dc=u.qh;Yf y=qx Ze;y=an[u.aA];y.qS=u.qS;y Xa.hk(k);y.aU.hk(k)Zo d zj d<cnt Zg zi d){M v=cp Zg YJ ZB y Xa.aW(bX[v]))y.aU zS v zo zc d=(k>>5)ZD d<=n/32 zi d)y ZZ YJ-=op Zg;}swap(an,qx zo ad q=qp ZG n,h zj i XQ zu z=cG Za Zq;Xf[ay?YW i:i]=cA[z&511];h=z>>9;}q.qO Zp q.c!=aI Zh.dc||q.c>a8 zg qj aX Xz zF{zs Xf Za ZB x||x>n||aX Zc Wf Xv)zL aX Zf zg aX Zc ZP}qp=q;qT zp zC}qn find(zw zc aE:{128,1024,4096})zc r zj r<2 zi r){zd al||zn Y8)J;be(qr,aE,r,aE==128?am.c:B zo}}qe i9{qL qe dC Yq iz(Yt p,M*qD,M*bQ,qa qr,ad&res){qy M Q=11;M n0=p zD,q zx l[Q]=Yb a[Q]Xk o[Q]X4 cv X4 aB X4 di Zd[Q]zR U bM[Q],hv zq{qL qe eM;z3<=n0;i++){Wh<=n0 Y9)zd aR[Yv[p Xn]][Yv[p XD]])target Za[bH Za++]=j;}zG=n0;i XQ)++ax,cN(i);z3<=n0;i++)zd aK Za)hM[aK Za]YK z3<=n0;i++)zL aK Za zM q==Q zg zJ YK j;j=hM Ze zu y=Yv[p XD];
o[q][l[q]+1]=o[q][l[q]]+Xo o;a[q][l[q]++]=y;}q++zv M qE X4 ed Xk high XI zQ<n0;k++){zd k)cv Zg=cv[Yu]+(p Zg!=p[Yu]z1 zI k&&cv Zg!=cv[Yu])qE[cv Zg]=k;aB[cv Zg]=k;zs Yv[p Zg];ed Zc zj high X9 n0 ZJ qo(ed Zc<n0&&!ca[ed Zc].ci(x))ed Zc++Yc(high Zc>=0&&!ca[high Zc].ci(x))high Zc--;}zd q<2 YH m=cv[n0-1],D zx i3[Q][Q];ZM){bM Xq hv zI hv>(~U(0))/(Xx z1 zg hv*=Xx ZD zH<i Y9)i3 Xm=D,D+=(Xx z1*(XM z1 Zo k:p)Xb<Xx;y++)zd c6[Yv Zg][Xr Zf])di[Yv Zg]Xq y ZD}qd ll eN=Ym 60 Zk ll(D)*(m z1>1300000||m>12||ll(n0 z1*D>4500000 YH qP[Q],span zj ZM)qP Xq span,span+=Xx ZD Ys d((m z1*D),f((m z1*D),ah(m*span*q),mu(ah.qz(zz ll hD Xz ql b4 Ya(M b,YZ s,M j){J((b*span+qP Za+s)*q+j zo Yp dn Ya(YQ,YZ s,M j,M t zu y=Xr[s];Yf x=V Zf Yq fail=di Zf Ze>t||zm{s+t,ed Zf,qE[cv Zg]})>zk{s+t+n0-Xx-XM,high Zf,k});J 4000000000LL*fail+ll(o Za[s]+qD Zg+(q-1)*o Ze Zi)*x.p+ll(bQ Zg)*x.o;}Zo b zj b<m;b++){M v=aB Zm;M gp=bQ[v]-bQ[v+1],go=qD[v+1]-qD[v];ZM){ll x Zy z zq z<=Xx;z++){Yf u=V[Xr[z-1]];x+=ll(gp)*u.o-ll(go)*u.p Yy q Y9)zd i!=j)ah[b4(b,i,z,j)]=-x zv}M aO=m?20:0 Zo it zj it<=aO;it++){fill(d Zr d ZR,eN);fill(f Zr f ZR,eN);fill(mu Zr mu ZR,eN);z3<q;i++)zH<i Y9 zu w=XM zV h=i3 Xm;d[h+D*m+Xx*w+XM]=f Zq Zy b=m;b>=0;b--)zc s=Xx;s>=0;s--)zc t=XM;t>=0;t--zu r=h+D*b+s*w+t,k=aB Zm ZY&v=d Y7 Zk b<m)v=d[r+D]+ah[X0]+ah[b4(b,j,t,i)]zI s<Xx)v zP v,d[r+w]+dn(k Yz,t zz
zd t<XM)v zP v,d[r+1]+dn(k,j,t,i,s)Yd it<aO)zc b zj b<m;b++)ZL Xx;s++)ZS<=XM;t++){M r=h+D*b+s*w+t,k=aB Zm,u=X0,v=b4(b,j,t,i)zI s<Xx)f[r+w]zP f[r+w],f Y7+dn(k Yz,t YA t<XM)f[r+1]zP f[r+1],f Y7+dn(k,j,t,i,s zz ll z=f Y7+ah Zn+ah[v];f[r+D]zP f[r+D],z);z+=d[r+D]-d Zq;mu Zn zP mu Zn,z);mu[v]zP mu[v],z Yd zT}zc b=m ZJ b>=0;b--zu dM=aB Zm ZD Ys u(span),cy((q z1*(dM z1,eN),hB(cy);ZM)ZL Xx;s++){zH<q Y9)zd j!=i)u[qP Za+s]-=ah[X0];}M W=dM ZD cy Zh=hB[q*W]zj zQ<q;k++)Xb<=dM;y++zu a=k*W+y,z=(q-k)*W+y zI cy Yx!=eN)ZL zk l Zg,dM-y);s++)cy[a+W+s]zP cy[a+W+s],cy Yx+u[qP Zg+s])zI hB ZO!=eN)ZL zk l[q-1-k],dM-y);s++)hB[z-W+s]zP hB[z-W+s],hB ZO+u[qP[q-1-k]+s]zo hD Zm=hD Wg+cy[q*W+dM]zI it==aO zr ZM)ZL Xx;s++){ll h=eN Zo v zj v+s<=dM;v++)zd cy[i*W+v]!=eN&&hB[(i z1*W+dM-s-v]!=eN)h zP h,cy[i*W+v]+hB[(i z1*W+dM-s-v])zI h==eN zr ll hK=h+u[qP Za+s]-cy[q*W+dM]Yy q Y9)zd i!=j)hK+=mu[X0]Yy q Y9)zd i!=j){YQ=X0 ZY z=(hK/q-mu Zg)/(m z1;ah Zg+=z zI abs(ah Zg)>(Ym 45)zg}}}}Ys().swap(f);Ys().swap(d);Ys jc((n0 z1*D);z3<q;i++)zH<i Y9){M w=XM zV h=i3 Xm Zo k=n0 ZJ k>=0;k--zu b=cv Zg,jp=aB Zm==k&&b<m Zo s=Xx;s>=0;s--)zc t=XM;t>=0;t--zu r=h+D*k+s*w+t Yp get Ya(ZV){J jc[D*(k z1+h+x*w+y]+(jp?ah[b4(b,i,x,j)]+ah[b4(b,j,y,i)]:0LL zo ZY z=get(s,t)Zk k==s+t+n0-Xx-XM)z+=4000000000000LL;
zd s<Xx&&ca Zg.ci(Xr[s])&&di[Xr[s]]Ze<=t)z zP z,get(s zV t)+dn(k Yz,t YA t<XM&&ca Zg.ci(X1 Zi)&&di[X1 Zi]Za<=s)z zP z,get(s,t z1+dn(k,j,t,i,s zz jc Y7=z zv zd zT}qk hX{ll aD;U key;M qB,aA;};qf<hX>bZ={{0 YE 0,-1}};M ht zP n0+2,19);zX index(1<<ht);qf<pair<ll,M>>cT={{0,0}};M eO zj qo(!cT Zu){pop_heap(cT Zr cT.qr(zz ql[f,g]=cT.back zp cT.pop_back Zp bZ[g].qB<0 zr bZ[g].qB=~bZ[g].qB ZB(++eO&255)&&zT hX qp=bZ[g];M x[Q],k zx fB zj ZM)x Xq Z6 key/bM Za%(Xx z1,k+=x Za,fB+=o Za[x Za]zI k==n0){res=am Yc(k)res.a[p[--k]]=~bZ[g].qB,g=bZ[g].aA;zC}ZM)zd x Za<Xx){M y=Xr[x Za]ZB ca Zg.ci(y)zr qj ok ZP zH<q Y9)zd x Ze<di Zf Ze)ok Z9 zL ok zr U key=Z6 key+bM XB M h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yc(XZ&&bZ[XZ].key!=key)h=(h z1&((1<<ht)-1)ZY dL=Z6 aD+ll(fB+qD Zg)*Xo p+ll(bQ Zg)*Xo o ZB XZ zM bZ zD>=200000){J qc;}XZ=bZ.qz zp bZ.qm({Ym 60,key YE 0}zo M id=XZ;Yf u=bZ[id]zI u.qB<0||u.aD<=dL zr u={dL,key,y,g};M z0=k+1==n0?m:cv[k+1],h0=D*(k z1 ZY ik=dL*(q-1)+hD[z0]zi x Za Zo z zq z<q;z++)zH<z Y9)ik+=jc[h0+i3 ZO Ze+x ZO*(XM z1+x Ze]Yl x Za Zk cT zD>=450000 zg cT Z5(-ik,id);push_heap(cT Zr cT ZR zo}J qc;}ll av,e9;M iv,dK Yq js(Yt p,qa qr zu m=p.qz Zp m<=1)zC M qJ Xk qD Xk bQ Xk lo Xk hi XI bF all;zF qJ[Yv Za]YK zG:p)all zS Yv Za);U qS zx random=37499816439ULL Yy m zN{zs Yv X2,l=Xw,r=Xt;bX Zc zR Xv)zd YY(y))bX Zc zS y);qv l zl l,qJ Zf z1;
XH)zL YY(y))r zP r,qJ Zf-1);lo X9 l;hi X9 r Zo t zj t<m zi t)zd l<=p Zi&&p Zi<=r)ca Zi zS x)YL<<13 YL>>7 YL<<17;bU X9 random;qS^=random;}M o zx w YB zL YY(Yv Za))w+=V[Yv Za].p ZG 1,t=0 ze{zs Yv Za Zk YY(x)){qD Zi=o;bQ[t++]=w;}qv o+=XJ,w-=XE;}ad q zI iz(p,qD,bQ,qr,q))goto gt;{bF jV Xz zc z:p zu y=Yv ZO Zo h:p){zs Yv Zq Zk y==x||hi Zc>hi Zf||c6 Xp||c6 Zf Zc zr qj ok=qs Zo a:V Zf Zx)zd YY(a)&&!aR Zc Yx&&lo Yx<=hi Zc){ok Z9 qu;}zL ok YS a=Xo o-XJ,b=XE-Xo p ZY d=ll(Xo o)*XE-ll(XJ)*Xo p zI a<0||b<0 zM d<=0||m>96 zr zc t zq t<=n&&d>=0 zi t)zd t!=x&&t!=y zu hc=YY(t)?lo Zi:qJ Zi,cB=YY(t)?hi Zi:qJ Zi Zk cB>zm lo Zc,lo Zf)&&hc<hi Zc)d+=zk 0LL,ll(a)*V Zi.p+ll(b)*V Zi.o zo}zd d>0||(d==0&&x<y))jV Zf zS x Yd zT}qk cC{bF ap;U h;M bi ZY val;};qf<cC>a,b;qf<qN>qW Xi M es[1<<17];M qw XI a.assign(1,cC{all,qS YE 0});qW ZW ZS<m zi t){qw Zi=qW.qz Zp qw Zi>12000000 zg qX(es YE qK es);b ZW zH<(M)a zD zN{zL(++av&63)&&zT Yf u=X1;bF aU Zo z zj z<8 zi z){U f=u Xa.a ZO&ca Zi.a ZO Yc(f zu y=z Y1(f);f&=f ZJ zL u Xa.aW(bX Zf))aU zS y zo}zc z zj z<8 zi z){U f=aU.a ZO Yc(f){M y=z Y1(f);f&=f-1 zI aU.aW(jV Zf))qb zi e9 ZY qh=u.val+ll(u.bi+qD Zi)*Xo p+ll(bQ Zi)*Xo o;bF ap=u Xa;ap.hk(y);U h=u.h^bU Zf;M id=h&131071 Yc(es[id]){Yf v=b[es[id]-1]zI h==v.h&&!memcmp(&v Xa,&ap,qK ap)zW
id=(id z1&131071;}zL es[id]zM b zD==65536 zg b.qm({ap,h,u.bi+Xo o,Ym 61});es[id]=b.qz zp qW.qm(0 zo YQ=es[id]-1 zI qh<b Zg.val)b Zg.val=qh,qW[qw Zi+k]=(j<<9)|y zv}zd b Zu zg a.swap(b zo q=am ZG m-1,k zj i>=0 XQ){qN h=qW[qw Za+k];Xf X3=h&511;k=h>>9 zv gt:q.qO zp M aX Xz zF{zs Xf XF x<1||x>n||aX Zc Wf Xv)zL aX Zf zg aX Zc zq}zd q.c<am.c){qp=q;qT(zo zC}qn ei(zw qf<qf<M>>ba(1);zF ba Zh.qm(i)Yc(!ba Zu Y2<qr){ql p=za(ba.back(zz ba.pop_back zp M m=p zD,a zx b zx ag zj zE m zh{M lo=n,hi zj zJ YK j<m zN{Yf v=V[Yv X2];lo zP lo,v.l);hi zl hi,v.r)Zk i&&lo<=p Xn)qu zI j+1<m&&hi>=p[j+1]YS d zP j+1-i,m-Yo+i)zI d>ag)ag=d,a=i,b=j+1 zv zd ag){ba Z5(p.qF()+a,p.qF()+b);p.erase(p.qF()+a,p.qF()+b);ba.qm(za(p)Z0{++iv Yy m zN ca Ze zR dK+=js(p,qr zo}}}qe ja{M gd zj qj br(ZV){J Xt<Xo l||(aR Zc&c6 Zf).any(zo qn ei(){zK){gd+=erase_if(Zb suc,[&](M y){J br(x,y zo);erase_if(Zb aM,[&](M y){J br(y,x zo zo}}qe SP{qk bN{M O,P;zX v;};M jy,jE,fO Yq qD(qd bN&a,qd bN&b){J ll(a.P)*b.O>ll(b.P)*a.O;}qf<qf<M>>cb(ZA ap,qj hg){qf<qf<M>>z Yc(ap.any()){size_t x=ap._Find_first zp ap.qI(x);z Z5(1,x);Yf v=z.back zp for(size_t i zj i<v zD zh{M u=v Za Yp mask=c6 Zn|aR Zn;mask=(hg?mask:~mask)&ap;ap^=mask;for(size_t y=mask._Find_first zp y<N;y=mask._Find_next(y))v.qm(y);}}J z;}qj be(Yt fy,qf<bN>&out,zw zd zT++fO zI fy zD==1){zs fy Zh;ZF qm({XJ,XE,{x}});zC}
ZA mask Zo x:fy)mask zS x)Yp z=cb(mask,qs)Yq cj=z zD>1;zL cj){z=cb(mask,qc)zI z zD==1 zg sort(z Zr z ZR,[](Yt a,Yt b){J aR[a.front()][b.front()];})zi jE;}qv++jy;for(Z7 v:z){qf<bN>p ZB be(v,p,qr)zg for(Yf j:p){ZF qm(za(j zz qo(!cj&&out zD>=2&&qD(ZF back(),out[out zD-2])){bN b=za(ZF back(zz ZF pop_back zp Yf a=ZF back zp a.O+=b.O;a.P+=b.P;a.v.insert(a.v ZR,b.v Zr b.v.qr(zz}}}zd cj)stable_sort(out Zr ZF qr(),qD);zC}qj jt(ad&q,zw zK)zd Xw>1+(M)c6 Zc.qi()||Xt<n-(M)aR Zc.qi()zg X8;qf<bN>fe;zL be(z,fe,qr)YH p zx at Xz for(Z7 b:fe)zc x:b.v){at X9++p;Xf[p]=x;}zd p!=n zg zK zM at Zc<Xw||at Zc>Xt zg XH)zd at Zc>=at Zf zg}q.qO zp zC}qn cz(zM n<20)J;ad z zI jt(z,zn+.014)&&z.c<=B){qp=z;qT(zo}}

M main(){read zp am.c=Ym 62;construct(0.)zI n>1){zE 65536 zh gj Xq log((i+.5)/65536.);zE 8&&(!al||i<2)zh construct(fW()*.25)ZB al)SP::cz zp zL al){dZ::ga zp construct(0.,qs);zL al){qp=am;g1(bO*.8 zo zL al)hT::aF(bO*.81)ZB al)i9::ei(bO*.26);zL al)i7::find(bO*.68 zo qp=am;qI zp zL al)cM(zn,bO,qs)Zk al Y2+.002<bO){ja::ei zp ZN ip(Q+n*85000.)Zl fr=.09;fx zp qa bu=zn;h2::ei(bu,bu+(bO-bu)*fr);f7(bO zo}Yf res=al?ag:am;

zF printf("%d%c",res.Xr," \n"[i==n]zo
