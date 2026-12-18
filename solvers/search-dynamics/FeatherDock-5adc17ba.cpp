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
#pragma GCC optimize("Og,no-unroll-loops")
#define Za [i]
#define Zb V[x].
#define Zc [x]
#define Zd [j]
#define Ze [N]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi zm zb
#define Zj ;zb
#define Zk [u]
#define Zl *(pp[b]-pp[a])-zW po[b]-po[a]
#define Zm [b]
#define Zn [0]
#define Zo +1,
#define Zp ze za
#define Zq qb qe&
#define Zr =read zm
#define Zs ;za
#define Zt zz zb
#define Zu +1.e-13
#define Zv long long
#define Zw bitset<N>
#define Zx =[&]
#define Zy ;ll
#define Zz .clear zm
#define ZA zE<=n/8 zK za k zo k<256 zd k zt i=j*8+zi k
#define ZB .qh()
#define ZC zd i
#define ZD out.
#define ZE -1;
#define ZF zD<
#define ZG j-1
#define ZH za s ze s<=
#define ZI qe&
#define ZJ =qn;
#define ZK <-zX S/2
#define ZL za k ze k
#define ZM [h]
#define ZN 1<<
#define ZO za y
#define ZP qc<
#define ZQ i-1
#define ZR a.a
#define ZS zl qz
#define ZT zW po
#define ZU z1 zn
#define ZV 1LL<<
#define ZW .emplace_back
#define ZX qb zU&
#define ZY >=0;
#define ZZ ;zE<
#define Z0 ;qe
#define Z1 +1;
#define Z2 zH zo j<
#define Z3 dZ()&
#define Z4 [z]
#define Z5 J x,J y
#define Z6 D>0?
#define Z7 make_unique<array<array<iE,2>,N
#define Z8 [a]
#define Z9 ;ql
#define Ya zg J
#define Yb zd k
#define Yc u.b=u.
#define Yd st.
#define Ye qp.
#define Yf qb J
#define Yg i+1
#define Yh as zP as,
#define Yi al.a
#define Yj [d]
#define Yk ={},
#define Yl ;qf
#define Ym ,i,s,j
#define Yn (bc-qw)/(qo-qw);
#define Yo &&zh
#define Yp zv a,
#define Yq zt y=
#define Yr zl zb
#define Ys zJ i=
#define Yt qz zb
#define Yu J i,J
#define Yv bc=zh zG bc>=qo
#define Yw ;random^=random
#define Yx ;i++
#define Yy *aa
#define Yz zD zc i
#define YA ba<Y>(ad,ad+t,ad+u);qz za u
#define YB <=qo zd
#define YC qH zm
#define YD p[a+1]
#define YE n+1-
#define YF bM>0?
#define YG all.cd
#define YH =i;
#define YI *p=zq
#define YJ *64+qs
#define YK !as zC J qo zP
#define YL zG!
#define YM template<qf reverse>qi qt
#define YN beta*max(-250000,zf 0,qL)
#define YO +=100.*(exp(ag)-exp(a5))/
#define YP ze J
#define YQ zF i
#define YR qi J
#define YS bT::
#define YT ;qk
#define YU ;j++
#define YV .an
#define YW zu zb
#define YX zt j=
#define YY zJ y:
#define YZ q.qB=v-bB
#define Y0 q.a
#define Y1 k-1
#define Y2 f.qN.
#define Y3 ex*jitter
#define Y4 J a,J
#line 16 "FeatherDock-pass1.cpp"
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
#define qg push_back
#define qh value
#define qi inline
#define qj count
#define qk struct
#define ql while
#define qm break
#define qn true
#define qo end
#define qp cur
#define qq unsigned
#define qr next
#define qs __builtin_ctzll
#define qt void
#define qu mask
#define qv size
#define qw start
#define qx begin
#define qy constexpr
#define qz else
#define qA include
#define qB rank
#define qC before
#define qD sizeof
#define qE nth_element
#define qF release
#define qG second
#define qH reset
#define qI assess
#define qJ last
#define qK prev
#define qL weak
#define qM hash
#define qN move
#define qO span
#define qP memcpy
#define qQ retain
#define qR right
#define qS static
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
#define zi __builtin_ctz(
#define zj =max(
#define zk i=1;i
#define zl );}
#define zm ();
#define zn J x=
#define zo =1;
#define zp .qv()
#define zq qp.a
#define zr )qa;
#define zs __builtin_popcount(
#define zt ){J
#define zu ;}}
#define zv qb ac&
#define zw i){
#define zx F qn;
#define zy .qx(),
#define zz ));
#define zA .000002*
#define zB X qo){
#define zC )qm;
#define zD za i ze i
#define zE za j ze j
#define zF za zk zc
#define zG ;zb
#define zH za j
#define zI zb!
#define zJ ;za
#define zK zd j)
#define zL ){zb
#define zM zd zw
#define zN zh>=qo zg
#define zO za x zo x zc x
#define zP =zf
#define zQ .set(
#define zR =0,
#define zS .qo(),
#define zT t zo t zc t
#define zU qc<J>
#define zV .empty()
#define zW ll(
#define zX ab::
#define zY ={};
#define zZ zH zo j zc j
#define z1 zF zw
#define z2 )zG
#line 16 "FeatherDock-short.cpp"
qT qd std;qT ll=Zv;qy J N=508;X bP=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qd hw{char eP[ZN 16];zn 0,y ze YR qr(zL x>=y){x ze y=(J)fread(eP,1,qD eP,stdin z2!y)F 0;}F eP[x++];}ll read(qf f=Y zt c=qr zm ql(c<=32&&c)c=qr zm ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yr f zt k=1000;a*=k zG c=='.'){c=qr zm ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zu uint64_t dF=14536031621304249141ULL;qi uint32_t dZ(){dF^=dF<<7;dF^=dF>>9;F(uint32_t)dF;}YR aT(J n){F J((uint64_t(dZ())*n)>>32 zl qi X fu(){F(dZ()+.5)*0x1p-32;}qk aO{J g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qk eD{J l,r,o,p;zU aV,suc;};J n,m Zy B,dH;X bx;eD V Ze;J Q;aO E Ze Ze;J bX Ze,nt;Zw b4 Ze,aK Ze;J dl Ze YT ac{J a Ze zY ll c YP g zR e ze qt qI(){c=dH;g=Q;e ze ll o ze ZU a Za;c+=o*Zb p;o+=Zb o;aO s=E[a[ZQ]]Zc;g+=s.g;e+=s.e zu X qh()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bx-zA e zu qp,ah,al;X ag=-1e60 Yl aj=Y;qt read(){qT hw::read;n Zr ll L Zr B Zr bx=1./B;z1 Q+=read(1);eD&h=V Za;h.o Zr h.p Zr dH+=L*h.p+read()*h.o;}YQ)zZ)E Za Zd.g=read(1);YQ)zZ)E Za Zd.e=read(1);m Zr za zk<=m ZC zt u=read(),v Zr V Zk.suc.qg(v);V[v].aV.qg(u zl J cnt Ze;z1 V Za.l Zr V Za.r Zr zI(cnt Za=(J)V Za.aV zp))bX[nt++]YH}ZF n zM zn bX Za;Zb l zj Zb l,1+(J)b4 Zc.qj(zz ZO:Zb suc){V Zf.l zj V Zf.l,Zb l+1);b4 Zf|=b4 Zc;b4 Zf Zc=qn YL--cnt Zf)bX[nt++]=y zu
za i=n ZE i ZY--zw zn bX Za;Zb r zP Zb r,n-(J)aK Zc.qj(zz ZO:Zb aV){V Zf.r zP V Zf.r,Zb r-1);aK Zf|=aK Zc;aK Zf Zc ZJ}++dl[Zb r]zu qt qQ(){zb Ye c<al.c)al=qp zG Ye c<=B){X v=Ye qh Zi v>ag){aj ZJ ah=qp;ag=v zu}qd dI{qk hn{J u,dY Zy eY;}YT Cut{ZP hn>dK[N+2];J e7[N+2],cp[N+2],q[N+2];qS qy J S zR T=N;qt dh(Z5,ll as){dK Zc.qg({y,J(dK Zf zp),as});dK Zf.qg({x,J(dK Zc zp)-1,0}zl qf bfs(){qY(e7,0,qD e7);e7 Zn zo q Zn YP h zR t zo ql(h<t){zn q[h++];for(ZI a:dK Zc)zb a.eY>0&&!e7[a.u])e7[a.u]=e7 Zc Zo q[t++]=a.u;}F e7[T];}ll push(J x,ll as){zb x==T)F as zJ&k=cp Zc;k<(J)dK Zc zp Yb){hn&a=dK Zc Zg zG a.eY>0&&e7[a.u]==e7 Zc+1){ll z=push(a.u,zf as,a.eY Zt z>0){a.eY-=z;dK[a.u][a.dY].eY+=z;F z zu}e7 Zc ze F 0;}qt fl(){ql(bfs()){qY(cp,0,qD cp)Z9(push(S,ZV 60)>0){}}}};Cut gk;J c0 Ze,cT;X pr Ze;qt fn(ZX s){ll O zR P=0 zd cT Zs x:s)O+=Zb o,P+=Zb p,c0 Zc=cT,gk.dK Zc.clear Zi s zp>1){gk.dK Zn Zz gk.dK Ze Zz za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gk.dh(0,x,z);Yt z<0)gk.dh(x,N,-z)YY Zb aV)zb c0 Zf==cT)gk.dh(x,y,ZV 58 zl gk.fl zm zU a,b zJ x:s)(gk.e7 Zc?a:b).qg(x);zI a zV&&!b zV){fn(a);fn(b);F zu X f=5.*P/(O+5.*P)zJ x:s)pr Zc=f;}qt fM(){zU all(n);iota(all zy all zS 1);fn(all zl}qf je(J l,J r,zB J k=r-l+1 zG k<2||k>20 Ya id Ze Yk pr[21]Yk ok[21]zY J a[21];ZF k zM zn zq[l+i];a Za=x;id Zc=ZN i;}ZF k zM zn a Za YY Zb aV)pr Za|=id Zf ZZ k zK zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZN i;}
Yf L=ZN k;qy ll gi=ZV 61;qS ll f[ZN 20];qS J fY[ZN 20];qS qq char ct[ZN 20];fill(f Zo f+L,gi);f Zn ze fY Zn Zp s ze s<L-1 zd s)zb f[s]!=gi zL(s&8191)==0 Yo>qo Ya v=ok[zs s)]&~s Z9(v YX zi v);v&=v-1 zG pr Zd&~s zr J t=s|(ZN j);eD&h=V[a Zd]Zy g=f[s]+zW fY[s])*h.p zG g<f Zh){f Zh=g;fY Zh=fY[s]+h.o;ct Zh=j zu}zb f[L-1]==gi Ya z=L-1 Ys r;i>=l;--i YX ct Z4;z^=ZN j;zq Za=a Zd;}zx}qt gs(X qo zt g3 zR l zo za zk<=n Yo<qo zM g3 zj g3,V[zq Za].r)Zj g3==zw je(l,i,qo);l=Yg zu Ye qI zm qQ(zl qd bg{qT Bits=Zw;qT U=uint64_t YT Lot{U free[8]{},aH YP qr Ze,qK Ze,qU zR aZ zR qB ze qt open(){qr Zn zo za zT){qr Zh=t Z1 qK Zh=t ZE J q=t>>6;free[q]|=U(1)<<(t&63);aH|=U(1)<<q;}qK[n+1]=n;}qt put(J x){J q=x>>6;U ay=free[q]&(~U(0)<<(x&63 zz zI ay){U qu=aH&(~U(0)<<(q+1 zz zI qu){qU=n Z1 F;}q=qs(qu);ay=free[q];}J j=q YJ(ay);free[q]^=ay&-ay YL free[q])aH^=U(1)<<q;qU zj qU,j z2 j<=aZ){--qB zG j==aZ)aZ=qK Zd;}qr[qK Zd]=qr Zd;qK[qr Zd]=qK Zd;}J qw(J d zL d<=0)F 1 Z9(qB<d)++qB,aZ=qr[aZ]Z9(qB>d)--qB,aZ=qK[aZ];F aZ+1 zu;Bits bE(Yf*en,J k zL k<1||k>n)F{};J l=1,r=YE k;Bits h3,aV,dA;ZF k zM zn en Za zG h3 Zc||aV Zc)F{};l zj l,Zb l-i);r zP r,Zb r-i z2 l>r)F{};h3 zQ x);aV|=b4 Zc;dA|=aK Zc;}aV&=~h3;dA&=~h3 zG(aV&dA).any())F{};J bp Ze{},link Ze{};YQ)zI h3 Za zL aV Za)l zj l,V Za.l+1 z2 dA Za)r zP r,V Za.r-k);J d=aV Za?1:V Za.r;link Za=bp Yj;bp Yj YH}zb l>r)F{};Lot p;p.open zm J m zR delta Ze{}zJ b zo b zc b){
zH=bp Zm;j;j=link Zd){p.put(dA Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YL m||p.qU<h zr
#line 77 "FeatherDock-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YL v&&t>=l)ans zQ t zl F ans zu qd hs{qy J K=20;qT U=qq;J qV Ze,qR Ze,cR Ze Ze,c3 Ze[K],c5 Ze[K],az Ze,cW Ze Zy ar,eL,iP;J width Yl f8(zB z1 zI(i&31)Yo>qo zg qe bE=bg::bE(&i,1 z2 bE.none()Ya a=1,b=n Z9(!bE Z8)++a Z9(!bE Zm)--b;qV Za=a;qR Za=b;}fill(dl,dl+n Zo 0);z1 V Za.l=qV Za;V Za.r=qR Za zd dl[qR Za];}zx}ll d9[K][2][1024];qi ll at(J s,J c,J j){F cR[c3[s][c]][c3[s]Zd];}qf bj(zB width YP id Ze Yk qW Ze Yk used ze fill(az,az+n Zo 0);fill(cW,cW+n Zo 0)zJ zT){zO)zb Zb l==t zt h=zi~U(used Zt h==K){width=K Z1 F Y;}width zj width,h+1);id Zc=h;used|=ZN h;zH=t;j<=Zb r zK c3 Zd ZM=x;cW[Zb r]|=ZN h;}az Zh=used;used^=cW Zh;}zb zh>qo||!width zg ll lower=dH;YQ)Z2 i zK{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ah=(aK Za Zd||V Za.r<=V Zd.l)?u:(aK Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ah;cR Za Zd zj 0,u-ah);cR Zd Za zj 0,v-ah Yr lower>B zg Yf qv=ZN width,ay=width/2,lo=ZN ay,hi=qv>>ay;J cx[K+1]Yk bk zR fP ze zU key(qv)ZZ qv zK key Zd=cx[zs j)]++zJ zT){fP+=zs cW Zh);qW Zh=bk;bk+=cx[t-fP];}zb zh>qo zg qy ll gi=ZV 61;ZP qq char>dQ(bk);ZP ll>am[]={ZP ll>(qv,gi),ZP ll>(qv,gi)};zU aH[2];am Zn Zn=lower;aH Zn.qg(0)zJ zT zL zh>qo Ya a=(t-1)&1,b=1-a;aH Zm Zz ll constant[K]zJ h ze h<width zd h)zb az Zh>>h&1){zn c3 Zh ZM,q Zp y:Zb aV)zb V Zf.r>=t)q|=ZN id Zf;c5 Zh ZM=q Zy z ze zZ)zb V Zd.r>=t)z+=cR Zc Zd;constant ZM=z;Z2 lo zK d9 ZM Zn Zd=d9 ZM Zn[j&(ZG)]+at(t,h,zi j zz
Z2 hi zK d9 ZM[1]Zd=d9 ZM[1][j&(ZG)]+at(t,h,ay+zi j)zl za s:aH Z8){zI(++ar&8191)Yo>qo zg ll qh=am Z8[s];am Z8[s]=gi;J ai=az Zh&~s,cP=ai&cW Zh zG cP zL cP&(cP-1)zr ai=cP;}ql(ai){J h=zi ai);ai&=ai-1 zG c5 Zh ZM&~s zr J qr=(s|(ZN h))&~cW Zh zd eL Zy v=qh+constant ZM-d9 ZM Zn[s&(lo-1)]-d9 ZM[1][s>>ay]zG v>B){++iP;qa;}zb v>=am Zm[qr]zr zb am Zm[qr]==gi)aH Zm.qg(qr);am Zm[qr]=v;dQ[qW Zh+key[qr]]=h YW aH Zm zV zg}ac q=qp;J s Zp i=n;i;--i zt h=dQ[qW Za+key[s]];Y0 Za=c3 Za ZM;s=(s|cW Za)^(ZN h zl q.qI Zi s||q.c!=am[n&1]Zn||q.c>B Ya qB Ze zY ZU Y0 Za YL x||x>n||qB Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zI qB Zf zg qB Zc YH}qp=q;qQ zm zx}qt aC(zB zI f8(qo))F;qp=al;gs(qo z2!aj)bj(qo zl}X a8 Ze;qt construct(X cz,qf iso=Y zt cnt Ze,rem Ze zY X iD Ze Zy O Ze,P Ze Ys n ZE i ZY--zw zn bX Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qv zm ZI s=Zb suc Zj s zp>1)sort(s zy s zS[&](Yu j){F O Za*P Zd<O Zd*P Za;})Zs y:s)zb V Zf.aV zp==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a8 Zc=iD Zc=5.*P Zc/(O Zc+5.*P Zc)+cz*(fu()-.5 z2 iso)iD Zc=dI::pr Zc+cz*(fu()-.5);rem Zc=dl Zc;}za zT zt aw=t,q ze ql(aw<n&&(q+=rem[aw])<aw-t+1)++aw;X key=-1.e80;J x ze zZ)zI cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&iD Zd>key){x=j;key=iD Zd;}
#line 118 "FeatherDock-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bz Ze,a9 Ze;J sl Ze,sr Ze;aO cM Ze;J gt Ze;YR le(J x){J v=bz Zc zG v)F v;v=Zb l YY Zb aV)v zj v,ix Zf+1);F bz Zc=v;}YR ri(J x){J v=a9 Zc zG v)F v;v=Zb r YY Zb suc)v zP v,ix Zf-1);F a9 Zc=v;}qi qt bC(J l,J r,qf qH=Y zt*a=zq Ys l;i<=r zM zn a Za;eD&h=V Zc;ix Zc YH po Za=po[ZQ]+h.o;pp Za=pp[ZQ]+h.p;sl Za=i-h.l;sr Za=h.r-i;cM[ZQ]=E[a[ZQ]]Zc;zI qH){za u:h.aV)a9 Zk Zp u:h.suc)bz Zk ze}}cM[r]=E[a[r]][a[r+1]];}qt qH(){qY(bz,0,qD bz);qY(a9,0,qD a9);bC(1,n,qn zl qi qf shift(J b,J c,J d){zI d)zx J*z=d>0?sr:sl;J h=abs(d);zH=b Z1 j<=c zK zb z Zd<h zg zx}qi qf js(Y4 b,J d){zb b==a+1)F ri(zq Zm)>=d Ys b;i>a;--zw zb sr Za<d-b zg zH:V[zq Za].suc)zb ix Zd>b&&ix Zd<=d zg}zx}qi qf dY(Y4 c,J d){zb c+1==d)F le(zq Yj)<=a+1 Ys c Z1 i<=d zM zb sl Za<c-a zg zH:V[zq Za].aV)zb ix Zd>a&&ix Zd<=c zg}zx}qk cD{J a,b,c,d Zy dc;aO dx;qi qf ok()qb{zb b==c zL b-a<=d-c)F js(a,b,d)&&shift(c,d,a-b);F dY(a,c,d)&&shift(a,b,d-c zl F js(a,b,d)&&dY(a,c,d)&&shift(b,c,d-c-(b-a)zl qi qt gO(zt YI zG b==c){dx=E[p Z8][p[b+1]]+E[p Zm][p[d+1]]+E[p Yj][YD]-cM Z8-cM Zm-cM Yj;dc=ZT Yj-po Zm)Zl)*(pp Yj-pp Zm ZS{dx=E[p Z8][p[c+1]]+E[p Yj][p[b+1]]+E[p[c]][YD]+E[p Zm][p[d+1]]-cM Z8-cM Zm-cM[c]-cM Yj;dc=ZT Yj-po Zm)Zl)*(pp Yj-pp Zm)+ZT Yj-po[c])*(pp[c]-pp Zm)-ZT[c]-po Zm)*(pp Yj-pp[c]zl}qi qt apply(zt YI;zn b-a,y=c-b,z=d-c;
zI y zL x<=z){qP(gt,p+a Zo x*4);memmove(p+a Zo p+b Zo z*4);qP(p+a+z Zo gt,x*4 ZS{qP(gt,p+b Zo z*4);memmove(p+a+z Zo p+a Zo x*4);qP(p+a Zo gt,z*4 zl}Yt x==z){za zk<=x ZC)swap(p[a+i],p[c+i]ZS{qP(gt,p+a Zo x*4);qP(gt+x,p+c Zo z*4);memmove(p+a+z Zo p+b Zo y*4);qP(p+a Zo gt+x,z*4);qP(p+c+z-x Zo gt,x*4 zl Ye g+=dx.g;Ye e+=dx.e;Ye c+=dc zG y&&x==z){J u=po Zm,v=pp Zm;bC(a Zo b);u=po Zm-u;v=pp Zm-v zJ k=b Z1 k<=c Yb){po Zg+=u;pp Zg+=v;}bC(c Zo d);}qz bC(a Zo d zl};X aa zo J f9 Ze,hg Ze Ze;qt hX(X aq){X s zR s2 YP qj ze z1 qe h Zx(J j){F E Za Zd.g-aq*zA E Za Zd.e;};J t ze zZ)zb i!=j&&!b4 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r+1){zb aK Za Zd&&(aK Za&b4 Zd).any()zr hg Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hg Za,hg Za+t,[&](Z5){F h(x)>h(y zl);f9 Za=t;}zb qj)aa zj 50.,sqrt(max(0.,s2/qj-(s/qj)*(s/qj)))zl YR cV(J h zt t=Z3 7 Zj t<2)F h zG t<5)F zf h,12 z2 t==5)F zf h,4);F 1+aT(h zl YR length(){F 1+zi(Z3 0x3fff)|0x4000 zl qi qf f6(cD&u,J fS){J i=1+aT(n),x=zq Za zG fS<4){qf iR=Z3 1;J h=iR?ri(x)-i:i-le(x z2 h<1 Ya j=1+aT(cV(h Zt iR){u.a=i ZE Yc c YH u.d=i+j;}qz{u.a=i-j ZE Yc c=i ZE u.d YH}zb fS>=2&&j>1){zb iR)u.c=u.d ZE qz Yc a+1 zu Yt fS<8 zL i==n Ya j=Yg+aT(cV(n-i zz u.a=i ZE u.d=j Zj fS<6 zL Z3 1)u.c=u.b zP i+length()-1,ZG);qz Yc c zj i,j-length()ZS{J l=length(),r=(Z3 1)?l:length Zi l+r>j-Yg zg Yc a+l;u.c=u.d-r zu qz{J k=f9 Zc YL k Ya v=hg Zc[aT(zf k,8+aT(48)))];J j=ix[v]zG Yg==j zg
J t=length Zi Yg<j zL Z3 1){u.a YH Yc c=j ZE u.d zP n,j+t-1 ZS{u.a zj 0,i-t);Yc c YH u.d=ZG zu qz{u.a=j ZE u.d YH Yc c=(Z3 1)?zf ZQ,j+t-1):max(j,i-t zl}zx}ll ir zR hU zR fE ze X gU[65536];qt eF(X qw,X aD,qf am){zI(aD>qw))F;X dS=am?2.5e8:aa*.65;X fq=am?4e4:aa*.038 zJ hF ze zd hF){X f=(zh-qw)/(aD-qw z2!(f<1.)zC X T=dS*pow(fq/dS,f)zJ k ze k<4096 Yb){cD v zd ir YL f6(v,aT(am?8:12))||!v.ok())qa zd hU;v.gO zm zI am&&Ye c+v.dc>B zr X eS=am?-X(v.dc):v.dx.g-max(Ye g,1000)*(zA v.dx.e+v.dc*bx)Zj eS<0&&eS<T*gU[Z3 65535]zr v.apply()zd fE;qQ Zi am&&aj)F zu}alignas(64)J W Ze Ze,aM Ze;X aq;qd hy{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zy y0 Ze Ze;qt load(){za x zo x<=n;x++zt a zR b ze ll z Zp zk<=n Yx)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zj b4 Zc Za||V Za.r<=Zb l){++a;}qz zI aK Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zP a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Z8=z Zs t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll iN(Z5){J a zj lo Zc,lo Zf-1),b zP hi Zc,hi Zf-1 z2 a>b)F ZV 55 Z9(a<b zt t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z1 qz b=t;}J d=aK Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Z8+y0 Zf[a+1]-d zl}J wk Ze Ze;qt hS(){aq zj Ye g,1);J u Ze Yk v Ze zY qS qf good Ze Ze;zO)za t ze t<f9 Zc zd t)good Zc[hg Zc Zh]=qn Zs x ze x zc x)ZO ze y zc y)W Zc Zf=E Zc Zf.g-lround(zA aq*E Zc Zf.e);hy::load zm
za x zo x<=n;x++)zE<f9 Zc YU Yq hg Zc Zd;wk Zc Zf=lround(zf aa*.47,hy::iN(x,y)*(aq*bx*.22)zz W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zO zt a Ze,t Zp y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zt h zP 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zz u Zc=a ZM zu ZO zo y zc y zt a Ze,t ze zO)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zt h zP 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zz v Zf=a ZM zu}u Zn=-accumulate(v Zo v+n Zo 0)/n;v Zn=-accumulate(u Zo u+n Zo 0)/n zJ x ze x zc x)ZO ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cz[8192];qi X jitter(){uint32_t u=dZ(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cz Zd;}Zv cF,d8,imps,aA;J d6[11]Ze,fU=760,fp=97,iV zo

qt e6(){za h ze h<=10 zd h)zO)d6 ZM Zc=h==10?n:zf n,2+J(fU*(.22+h*.17)/x)zl J dL=1,fF=645,aG zR eH=5;X eI=.16,gE=.395 Zy eG zR eJ zR eK ze qk Arm{J floor Ze,qr Ze,hf Ze,ok Ze;}fG,gF;qd bT{J dy=7,qO=99,capacity=3;X bN=.85,cO=.10,du=0.,bb=.95 Zy eU,fg,iZ,iO,f1 YT hu{J qj zR x[3],y[3];J cp(J j=0)qb{F j>=qj?-1:ix[x Zd];}J dq(J j=0)qb{F j>=qj?0:max(0,-W[x Zd][y Zd]zl X g1()qb{qe v Zx(J zw F qX(dq(i)-cO Yy,0.,bb Yy zl;F bN*v(0 zl qf apply(qb cD&q,J&p zt*a=zq;J r[7],m zR qK=ZE qe key Zx(J j){F aM[a Zd];};ZF qj ZC zt z=ix[x Za]zG a[z+1]==y Za){++iZ;r[m++]=z zG qK<0)qK=z;}qz++iO;}qf aP=qK>=0&&key(qK)+du Yy<zf 0,key(p Zt aP){++fg;p=qK;}r[m++]=Y0;r[m++]=q.d;r[m++]=Y0+q.d-q.b zG q.b!=q.c)r[m++]=Y0+q.d-q.c;qj ze ZF m zM J z=r Za,v=key(z z2 z==p||v>=-cO Yy zr J j=qj zG j==capacity&&aM[x[ZG]]<=v zr zb j==capacity)--j;qz++qj Z9(j&&aM[x[ZG]]>v){x Zd=x[ZG];y Zd=y[ZG];--j;}x Zd=a Z4;y Zd=a[z+1]zd eU;}F aP zu;}qd ab{qy J S=ZN 23;J bc,h8[2]={51,51},bt[2];X g9[2]={.30,.08};YR code(J x){F(S/2-x)>>23;}YR jm(J zw F i!=bc;}YR hW(J&a,J&b,J&c,J&d,J m zt r=code(m),az=jm(r z2!bt[az])F-1 Zj m==a)a+=r*S;Yt m==b)b+=r*S;Yt m==c)c+=r*S;qz d+=r*S;F az;}qk hr{J*where,qC;}YT ho{hr a[512];J used ze qt c0(J&x,J d){a[used++]={&x,x};x+=d;}qt iw(J b=0){ql(used>b){qe[p,v]=a[--used];*p=v zu qt dA(J&x zL x<-S/2 zt r=code(x),k=jm(r);c0(x,r*S);c0(bt Zg,-1 zl}};}
#pragma GCC push_options
#pragma GCC optimize("O2,no-unroll-loops")
qk eE{J f[3],g[3],gX;X bw=0.,bv=0.,dU,as Yl av;qt cQ(qb YS hu&wait,qf ji,J k=0){gX=wait.qj;ZF 3 zM f Za=wait.cp(i);g Za zP 250000,wait.dq(i)zl av=(YS dy&2)&&(YS qO<0?gX||k<-1-YS qO:k<YS qO);bv=ji?YS bN:0.;dU=YS cO Yy;as=YS bb Yy;bw=beta*max(g Zn+bv*qX(g[1]-dU,0.,as),bv*as)+.01;}qi X dh(Y4 b,J c,J d,Z5,J z,J t=0 zt qK[2]Yk s ze ZF gX&&s<2 zM J h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qK[s++]=g Za;}J j zP x,y),k zP z,t),l zj j,k),m zP max(x,y),max(z,t zz J jv=qX(-zf j,k),0,250000),ji=qX(-zf l,m),0,250000);J p zj{ji,zf qK Zn,jv),qK[1]});F beta*(max(0,qK Zn-jv)+bv*qX(p-dU,0.,as)zl J ad;X beta,ex,dP;X ao,qG;cD qN,bm;J qr,aE;qi qt c2(X h,Y4 b,J c,J d,J nx){zb h>ao){qG=ao;bm=qN;aE=qr;ao=h;qN.a=a;qN.b=b;qN.c=c;qN.d=d;qr=nx;}qz{qG=h;bm.a=a;bm.b=b;bm.c=c;bm.d=d;aE=nx zu YM ba(Y4 b,J d){++aA;J YI;zn W[p Z8][p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yj][YD];J qL zP x,zf y,z)),aB=-1 zG qL ZK){J jj ze aB=zX hW(x,y,z,jj,qL);qL zP x,zf y,z Zt aB<0||qL ZK)F;}ll dc=ZT Yj-po Zm)Zl)*(pp Yj-pp Zm z2 Ye c+dc>B)F;X h=x+y+z-aM[p Z8]-aM[p Zm]-aM[p Yj]-YN)-dP*dc+Y3 Zi aB>=0)h-=zX g9[aB]Yy zG av&&h>qG-bw)h+=dh(a,b,b,d,x,y,z)Zj h>qG)c2(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b zl YM eT(Yu j){++aA;J YI;zn W[p[ZQ]][p Zd],y=W[p Zd][p[Yg]];J z=W[p[ZG]][p Za],t=W[p Za][p[j+1]];J qL zP zf x,y),zf z,t)),aB=-1 zG qL ZK){aB=zX hW(x,y,z,t,qL);
qL zP zf x,y),zf z,t Zt aB<0||qL ZK)F;}ll dc=ZT Zd-po Za)*(pp Za-pp[ZQ])-ZT Za-po[ZQ])*(pp Zd-pp Za)+ZT Zd-po[ZG])*(pp[ZG]-pp Za)-ZT[ZG]-po Za)*(pp Zd-pp[ZG]z2 Ye c+dc>B)F;X h=x+y+z+t-aM[p[ZQ]]-aM[p Za]-aM[p[ZG]]-aM[p Zd]-YN)-dP*dc+Y3 Zi aB>=0)h-=zX g9[aB]Yy zG av&&h>qG-bw)h+=dh(ZQ,i,ZG,j,x,y,z,t)Zj h>qG)c2(h,ZQ,i,ZG,j,qL==x?ZQ:qL==y?i:qL==z?ZG:j zl template<J bM>YR gh(Arm&f,Yf*aw,J ip){qb zn YF ad:n-ad,qJ=n-x;J YI;J ib Ze,eN Ze,cB Ze,in Ze;J gu=n,gQ=n,hf=n Zs t zo t<=qJ zd t zt i=x+t,j=YF i:YE i;J a=YF i:n-i,b=ad;J jd=YF W[p Zm][YD]:W[p Z8][p[b+1]];J bp=YF W[p Z8][p[b+1]]:W[p Zm][YD];f.ok Zh=jd-(aM[p Z8]/2)>=ip;in Zh=bp-(aM[p Z8]/2)>=ip;J qV=YF sl Zd:sr Zd,qR=YF sr Zd:sl Zd;ib Zh=gu zP gu,qR);f.floor Zh=gQ zP gQ,qV);J z=qV YY(YF V[p Zd].aV:V[p Zd].suc)){J s=(YF ix Zf:YE ix Zf)-x zG s>0)z zP z,s-1);Yt bM<0)hf zP hf,-s zl eN Zh=z Zj bM<0)f.hf Zh zP hf,gQ zl J bX zR bG=qJ Zo qr=qJ Zo qj YP cb Ze zJ t=qJ;t>=1;--t){f.qr Zh=qr zG f.ok Zh)qr=t;cb Zh=bG zG in Zh)bG=t;}f.qr Zn=qr zJ t=qJ ZE t>=1;--t){zb eN[t+1]<t)cB[bX++]=t Z1 ql(bX&&eN[cB[bX-1]]>=t)--bX;J qo zP t+zf ib Zh,aw Zh),bX?cB[bX-1]-1:qJ);qj+=qo-t zG f.ok Zh){zb bM>0)za u=t Z1 u YB u)YA=t Z1 u YB u)ba<qn>(ad-u,ad-t,ad ZS{zb bM>0)za u=cb Zh;u<=qo;u=cb Zk)YA=cb Zh;u<=qo;u=cb Zk)ba<qn>(ad-u,ad-t,ad zl}F qj;}
qi qt eX(Yf*aw zt ip=J(-aa*(eI+fu()*(gE-eI)zz++eG Zy qC=aA;J qj=gh<1>(fG,aw,ip);qj+=gh<-1>(gF,aw,ip);J as=n-ad Zs t zo t<=ad zd t){Yh gF.hf Zh)Z9(as&&fG.floor[as]<t)--as zG YK aw Zh,as);qj+=qo zG gF.ok Zh){za u zo u YB u)ba<Y>(ad-t,ad,ad+u ZS za u=fG.qr Zn;u<=qo;u=fG.qr Zk)ba<Y>(ad-t,ad,ad+u zl aG=(aG*15+qj)/16;eJ+=aA-qC;eK+=qj;}qt scan(){qG=ao=-1e100;Yf*aw=d6[aT(1000)<iV?10:aT(10)];qb zn ad;J YI zG aT(100)<fp){za i zj 1,x);i<=zf x Zo n)ZC zt l=le(p Za),r=ri(p Za);zH=l;j<=r zK{zb j<ZQ zL ri(p Zd)<i zr eT<qn>(j,i Yr j>Yg zL le(p Zd)>i zr eT<Y>(i,j zl}}}zb dL==2||(dL&&aG>=fF&&aT(100)>=eH)){eX(aw);F;}ll ct=aA;J as=n Zs b=x Z1 b<n zd b){Yh sr Zm z2 YK b+zf as,aw[b-x]),n)Zj le(p[b+1])>x+1 zr ba<Y>(x,b,b+1)zJ d=b+2;d YB d zL sl Yj<b-x zC qf bad=Y;zH:V[p Yj].aV)zb ix Zd>x&&ix Zd<=b){bad ZJ qm;}zb bad zC ba<Y>(x,b,d zl}as=n Zs b=x ZE b>0;--b){Yh sl[b+1]z2!as zC J beg zj b-zf as,aw[x-b]),0 z2 ri(p Zm)<x zr ba<qn>(b-1,b,x)zJ a=b-2;a>=beg;--a zL sr[a+1]<x-b zC qf bad=Y;zH:V[YD].suc)zb ix Zd>b&&ix Zd<=x){bad ZJ qm;}zb bad zC ba<qn>(a,b,x zl}as=n Zs a=x ZE a ZY--a){Yh sr[a+1]);zH:V[YD].suc)zb ix Zd>x)Yh ix Zd-x-1 z2 YK n,x+zf as,aw[x-a]zz za d=x Z1 d YB d zL sl Yj<x-a zC ba<Y>(a,x,d zl}aG=(15*aG+J(aA-ct))/16 zu;
#pragma GCC pop_options
J cm=36,ep=9,db=6 Zy ej zR ei zR dn YP br=3,dE=100 Zy ic,ia,g4,rok;template<J D>qf bu(eE&f,qb cD*aC=nullptr){qb zn Z6 f.ad:n-f.ad;J YI Z0 az=[](J zw F Z6 i:YE i;}Z0 node Zx(J zw F p[az(i)];}Z0 aq Zx(Yu j){F Z6 W[p Za][p[j+1]]:W[p[n-j]][p[n-Yg]];}Z0 rm=[](J zw F Z6 sr Za:sl[YE i];}Z0 lm=[](J zw F Z6 sl Za:sr[YE i];}YT hp{J a,c,v,w;X key;};hp dt[10];J qj ze qe bX Zx(Y4 c){zI rm(a+1))F Zj Z6 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=aq(a,c),w=aq(c,a z2 aC zt qL zP v,w)Zj qL>=-zX S/2||zX code(qL)!=zX bc||!zX bt Zn)F;qL==v?v+=zX bc*zX S:w+=zX bc*zX S zG zf v,w)ZK)F;dt[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZK)F;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y3 Zi qj==db&&key<=dt[qj-1].key)F;J dR=qj<db?qj++:qj ZE ql(dR&&dt[dR-1].key<key){dt[dR]=dt[dR-1];--dR;}dt[dR]={a,c,v,w,key};}zG aC){++ic;J h[]={aC->a,aC->a+aC->d-aC->b,aC->d}ZZ 3 zK za k=j Z1 k<3 Yb){J a=Z6 h Zd:n-h Zg,c=Z6 h Zg:n-h Zd zG(br==3||x==a||x==c)&&c>=a+2&&c<n)bX(a,c zl}Yt x<n){za c=x+2;c<n zd c)bX(x,c)zJ a ze a<x-1 zd a)bX(a,x zl J ml Ze,mr Ze Yl fw=Y zJ u ze u<qj zd u){++ei Z0[a,c,v,w,ignore]=dt Zk;J i3=c-a,hb=a,hi=c zJ d=c Z1 d<=zf n,c+cm)zd d){zb lm(d)<i3 zC qf bad=Y zG d>c+1)ZO:(Z6 V[node(d)].aV:V[node(d)].suc)){J t=az(ix Zf z2 t>a&&t<=c){bad ZJ qm YW bad zC hi=d;}zb hi==c zr ml[c]=mr[c]=n Zs i=c ZE i>a;--zw ml Za zP ml[Yg],lm(Yg zz mr Za zP mr[Yg],rm(Yg)zl J ds=n;
J ox=Z6 po[c]-po Z8:po[n-a]-po[n-c];J px=Z6 pp[c]-pp Z8:pp[n-a]-pp[n-c]Zs b=a Z1 b<=zf c-1,a+cm)zd b){ds zP ds,rm(b zz zI ds zC ZO:(Z6 V[node(b)].suc:V[node(b)].aV)zt t=az(ix Zf z2 t<=c)hb zj hb,t Yr hb>b zr J qo zP{hi,b+ds,b+i3+mr Zm})zJ d zj c Zo b+i3-ml Zm);d YB d zL b==a+1&&d==c+1 zr++dn;g4+=aC!=nullptr;J oy=Z6 po Yj-po Zm:po[n-b]-po[n-d];J py=Z6 pp Yj-pp Zm:pp[n-b]-pp[n-d]Zy dc=D*(zW px)*oy-zW ox)*py z2 Ye c+dc>B zr J m=aq(b,d),t=aq(d,b);J qL zP zf v,w),zf m,t Zt qL ZK zr X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dP*dc-f.beta*max(-250000,zf qL,0))+f.Y3 Zi aC){++rok;z-=zX g9 Zn Yy;}zb f.av&&z>f.ao-f.bw)z+=Z6 f.dh(a,b,c,d,v,w,m,t):f.dh(n-d,n-c,n-b,n-a,v,w,m,t z2 z>f.ao){f.bm=f.qN;f.aE=f.qr;f.qG=f.ao;f.ao=z;fw=qn Zj D>0){Y2 a=a;Y2 b=b;Y2 c=c;Y2 d=d;}qz{Y2 a=n-d;Y2 b=n-c;Y2 c=n-b;Y2 d=n-a;}J where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qr=Z6 where:n-where zu}}zb aC&&fw)++ia;F fw;}qd bY{X out Ze,in Ze,err ze ll f3 zR ev ze qk iH{J x,y,w;X qh;};iH e9[128];J qj zR hO=2100,qJ YP ff Ze Ze,jo zo X hk=.039,aI=.1,dq=.25,gq=.03;qt init(){Yz)qP(ff Za,W Za,qD W Za zl qt sample(J k,X qh){zn zq Zg,y=zq[k+1];e9[qj++]={x,y,ff Zc Zf,qh};}qt cJ(qf ez){X bn=e9[qj-1].qh Ys qj ZE i ZY--zw qe[x,y,w,qh]=e9 Za zG Yg<qj||!ez){X gap=(bn-qh)*aq;X cX=(-w+out Zc+in Zf z2 cX>aI Yy){X e=qX(gap-cX,-aa,aa)zd f3;err+=abs(e);out Zc=qX((1.-hk*gq)*out Zc+hk*e,-dq Yy,dq Yy);
in Zf=qX((1.-hk*gq)*in Zf+hk*e,-dq Yy,dq Yy zl}bn zj bn,qh zl qj ze}qt sync(zL d8-qJ<hO)F zd ev;qJ=d8;J x Ze,y Ze;Yz)x Za=J(out Za),y Za=J(in Za);Yz)zE zc j)W Za Zd=ff Za Zd-x Za-y Zd;J YI;Yz)aM[p Za]=W[p Za][p[Yg]]zu qd dg{qy J gz=4096,hv=gz*4,gB=8192;qT U=uint64_t YT bJ{U a[8]{};qt set(J zw a[i>>6]|=U(1)<<(i&63 zl qt gN(J zw a[i>>6]&=~(U(1)<<(i&63)zl qf cd(J i)qb{F(a[i>>6]>>(i&63))&1;}qf aR(qb bJ&b)qb{U v ze zE<8 zK v|=a Zd&b.a Zd;F v!=0 zu YT aW{bJ an,aN;U aV[16],qM;J d,bp,fz Yl di;}YT eC{ll dc;X val;float qB;J qK,hQ,k,qr;};aW GA[gz],GB[gz];eC cf[hv],aH[gz];J cy Ze[gz],az[gB],bi,a3;bJ bf Ze,qF Ze,hM Ze,b6 Ze;J f5 Ze Ze,cnt Ze;U bR Ze,op Ze,table[64][256];X w Ze Ze,hE Ze,cN,gJ,gR=-1.25,e4=-.22,gamma=-.11,h7=-.016 Yl dY;J bs=7,fm ze X a4 zR fR=89;X used=0.,i1=.862;J cs=640,cg=120,aw=12,fe zo YR rk(J x){F dY&&x?YE x:x;}ll ha zR gS zR ih zR f7 zR ek zR hc ze X bH,bo;ac aS;J hd Ze,gn Ze,h5 Ze,f4 Ze Yl de=Y;X ck=.285,shift=0.,gH Ze;qt aE(){shift=0. Zs zT){zn aS.a[rk(t)],k=rk(ix Zc);hd Zh=k;gn Zg=t;h5 Zg=hd[t-1];f4[hd[t-1]]=k;}f4[hd[n]]ze zD zc zw X v zj cN,w Za[f4 Za]);gH Za=v;shift+=ck*(v-hE Za zl}qi X dp(J k,qb bJ&r){zn f4 Zg;X a=k==n||r.cd(k+1)?hE Zg:cN;X b=!x||r.cd(x)?gH Zg:cN;F a+ck*(b-a zl YR gf(qb aW&z,J t,J k){F z.fz+z YV.cd(hd Zh)-(gn Zg<=t zl qt cQ(zt YI;aW&bD=GA Zn;bD zY bD.di ZJ bD.bp ze aH Zn={0,0.,0.f,0,0,0,-1};a3 zo X q=zA max(Ye g,1);gJ zj Ye g,1)*bx;cN=0.;U x=1399123439;zD zc zw
qF Za zY hM Za zY bf Za zY b6 Za zY cnt Za YP u=p[rk(i)];op Za=dY?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bR Za=x;zE zc j){J v=p[rk(j)];J r=dY?E[v]Zk.e:E Zk[v].e;w Za Zd=(dY?W[v]Zk:W Zk[v])+lround(zA aq*r)-q*r Zj w Za Zd>=aa*gR||j==Yg)b6 Za zQ j zl hE Za=w Za[i==n?0:Yg];cN+=hE Za;}cN=cN/(n+1)+e4 Yy;aE zm YQ zt u=p[rk(i)];qb eD&h=V Zk;hM[dY?YE h.l:h.r]zQ i);qF[max(dY?YE h.r:h.l,i-cg)]zQ i);Zq c5=dY?h.suc:h.aV Zj c5 zV)bD.aN zQ i)zJ v:c5){J j=rk(ix[v]z2!bf Za.cd(j)){bf Za zQ j);f5 Zd[cnt Zd++]=i zu bD YV zQ i);bD.qM^=bR Za;}aH Zn.val=shift-dp(0,bD YV)zJ t=2;t zc t)za q ze q<8 zd q)qF Zh.a[q]|=qF[t-1].a[q];U bk ze zZ){zI(j&31))bD.aV[j/32]=bk;bk+=op Zd;}ZA);table Zd Zg=table Zd[k&(Y1)]+(i<=n?op Za:0 zl}qi U qC(qb aW&g,J k zt i=k>>5,b=i*4;qq r=qq(g YV.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aV Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gA{X ck=.41,as=1.25;float bn Ze Ze;qt init(){ZU zq[rk(i)],r=dY?YE Zb l:Zb r Zy ah Zp t=n;t>=i;--t zL t<r&&!bf[t+1].cd(i)){ah+=zW J(op Za))*J(op[t+1]>>32)-zW J(op Za>>32))*J(op[t+1]);ah zj ah,0LL ZS ah ze bn Zh Za=float(ck*zf as Yy,gJ*ah)zl}}qi X fo(qb aW&g,J t,J first){zb first>t)F 0.;X q=0. Ys first>>6;i<=(t>>6)zM U ay=g YV.a Za zG i==t>>6)ay&=~U(0)>>(63-(t&63 zz ql(ay){q+=bn Zh[64*i+qs(ay)];ay&=ay-1 zu F q zu qi float iu(){zb bi<=cs)F-1e30f;
qE(cf,cf+cs,cf+bi,[](qb eC&a,qb eC&b){F a.qB>b.qB;});bi=cs;F cf[cs].qB;}qf optimize(zB X a5=ag;cQ zm gA::init zm aW*av=GA,*qr=GB Zs zT zL zN bi ze float df=-1e30f zJ g ze g<a3 zd g){zI(g&255)&&zN aW&z=av[g]zd ih;J f zR ak ze ZF 8 zM U ay=z YV.a Za YL f&&ay)f=i YJ(ay);U d=ay&hM Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZE qm;}ak=i YJ(d zl}zb ak<0 zr zb t-f>cg zL ak&&ak!=f zr ak=f;}X iT=gA::fo(z,t,f);J d=z.d+z YV.cd(t)Z0 dh Zx(J k){++ha;J nd=d-(k<=t),bd=gf(z,t,k z2 zf nd,bd)>aw)F;U a=qC(z,k)Zy eS=zW J(op Zg))*J(a>>32)-zW J(a))*J(op Zg>>32);X val=-1e100;J jb=-1 Zs h=z.bp;h ZY h=aH ZM.qr){++gS;X r=aH ZM.val+w[aH ZM.k]Zg zG r>val)val=r,jb=h;}val-=gJ*eS zG z YV.cd(Y1))val+=(1.-ck)*(cN-hE[Y1]);J b=h5 Zg zG z YV.cd(b))val+=ck*(cN-gH Zm z2 t==n)val+=w Zg Zn-dp(k,z YV);X jr=de?nd+ck*(bd-nd):X(zf nd,bd zz float a8=val+iT-(k<=t?gA::bn Zh Zg:0.f)+aa*jr*(gamma+h7*jr)Zj fe&&((k==t&&z.di)||(k==hd Zh&&!z.fz)))a8=1e30f zG a8<df)F;cf[bi++]={aH[jb].dc+eS,val,a8,jb,g,k,nd}zG bi==hv)df=iu(zl zG ak){zb z.aN.cd(ak)&&qF Zh.cd(ak))dh(ak ZS{ZF 8 zM U ay=z.aN.a Za&qF Zh.a Za YL ay zr zb gR>-9.){U iM Zp h=z.bp;h ZY h=aH ZM.qr)iM|=b6[aH ZM.k].a Za zG i==f/64)iM|=U(1)<<(f&63);ay&=iM;}ql(ay zt k=i YJ(ay);ay&=ay ZE dh(k zl}}}zI bi zg iu zm f7+=bi Zj t==n zC qY(az,0,qD az);a3 Zp h ze h<bi zd h){qe u=cf ZM;J k=u.k;cy Zh ZM=(u.qK<<9)+k;qb aW&z=av[u.hQ];bJ r=z YV;r.gN(k);U qM=z.qM^bR Zg;J dR=qM&(gB-1)Z9(az[dR]){ZI a5=qr[az[dR]-1];
zb a5.qM==qM&&!memcmp(&a5 YV,&r,qD r)zC dR=(dR+1)&(gB-1 zl zI az[dR]){aW&y=qr[a3];az[dR]=++a3;y=z;y.qM=qM;y YV=r;y.fz=gf(z,t,k);y.d=u.qr;y.bp=ZE y.di=!y.d;y.aN.gN(k);ZF cnt Zg zM J v=f5 Zg Za YL r.aR(bf[v]))y.aN zQ v zl za i=(k>>5)Z1 i<=n/32 ZC)y.aV Za-=op Zg;}aW&y=qr[az[dR]-1];u.qr=y.bp;y.bp=h;u.val-=dp(k,r);aH ZM=u;}swap(av,qr zl++ek;bH=-1e90;J at=ZE ZF bi ZC)zb cf Za.val>bH&&Ye c+cf Za.dc<=B)bH=cf Za.val,at=i zG at<0 zg ac cC=qp;cC.a[rk(n)]=zq[rk(cf[at].k)]Zs i=n-1,h=cf[at].qK;i;--i zt z=cy Za ZM;cC.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cC.qI Zi cC ZB>ag+1e-14){++hc;ah=cC;ag=cC.qh zm bo YO(Q+100000*(n-1)zl zx}qf ci=Y;qt fH(X af){zI ci&&af>=.25){aS=ah;ci=qn zu qt final(zB X qx=zh Zj qx+.004>=qo)F;qp=ah;YC a4=0. YL ci)aS=qp;ZU zq Za;a4+=zf i-le(x),120)+zf ri(x)-i,120 zl a4*=.5/n zG a4>fR)F;X aD=qx+(qo-qx)*(a4>53?.55:.92);X gP=sqrt(480./n)*qX(sqrt((aD-qx)/.49),.25,1.1);J qW=qX(J(cs*gP),64,1800),dw ze X eo=0.;ZF bs zM X a=zh,qV=aD-a Zj qV<.004||dw>=3 zC dY=(i+fm)&1;qp=ah;YC de=i>=3;cs=qW zG i>=2){cs=qX(J(qW*(.72+fu()*.93)),64,2048);cg=43+aT(137);gR=-.95-.55*fu zm gamma=-.038-.14*fu zm e4=-.095-.215*fu zm h7=-.004-.018*fu(Yr eo>0 zL qV<eo*74 zC cs zP cs,J(zf 3000.,qV*.82/eo))zl X c0=ag YL optimize(aD)zC X d7=(zh-a)/cs;eo=eo?.4*eo+.6*d7:d7 zG ag>c0+1e-14)dw ze qz++dw;}used+=zh-qx zu qd hA{X qh Ze,he;X hG(J t){F qX(.83*qh Zh,-.65 Yy,.65 Yy zl qt i5(J t,X qr){X y zj 0.,qr)-max(0,-W[zq Zh][zq[t+1]]);
X a=qX(y,-2. Yy,2. Yy);he+=.0017*(a-he);qh Zh+=.116*(a-he-qh Zh zl}qd au{J dy=1,fT=5;X du=.09,hP=.35,gb=.14,g6=.69 Zy fW,f2,fw,em YT fC{cD a6,other;J bq,qW,qj;X aB,fz Yl bI;qt reverse(zX ho&dk){dk.iw(qW);J a=a6.a,b=a6.b,c=a6.c,d=a6.d;cD m{a,a+d-c,a+d-b,d,0,{}};m.gO zm m.apply zm za i:{a,b,c,d})aM[zq Za]=W[zq Za][zq[Yg]];--bY::qj zu;}J el=7;X hR=.275,iY=.067,iz=.94;X iX=.47,jf=.59,ew=.024,iO=.32;X fN=1.,i8=.50,iy=1.012,eh=2.3,d7=.8;J iS=9,hL=43,fO=40,ga=3;qd eA{qy J K=4;J aX Ze,aI Ze,aJ,hh Ze,target Ze Ze,bL Ze;J q,cv[K]Ze,qv[K]Yl cE(J zw ZL<bL Za Yb YX target Za Zg zG aI Zd==aJ zr zI aX Zd){aX Zd YH F qn zu ZL<bL Za Yb YX target Za Zg zG aI Zd==aJ zr aI Zd=aJ zG cE(aX Zd)){aX Zd YH F qn zu F Y;}qf ge(qf){z1 aX Za=hh Za=bL Za ze zH=i Z1 j zc j){zn zq Za,y=zq Zd zG aK Zc Zf||Zb r<=V Zf.l)target Za[bL Za++]=j zu za i=n;i;--zw++aJ;cE(i zl q ze YQ)zb aX Za)hh[aX Za]YH qz++q Zj q>K||q<2 zg q ze YQ)zI aX Za){qv[q]ze zH YH j;j=hh Zd)cv[q][++qv[q]]=zq Zd zd q;}F qn zu qd hx{qT fB=qq char;qy X e8=-1e90;qy J as=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fA[4][4]Ze,qw[4]Ze,cJ[4]Ze,beg Ze,L Ze,H Ze;J jp Ze Ze,bX Ze Ze,aJ Ze Ze,fi Ze,qV[4][4]Ze,qR[4][4]Ze YT jk{J r zR m zR c ze unique_ptr<X[]>eP;unique_ptr<J[]>ef;unique_ptr<fB[]>trace;qt reserve(Y4 b,J t){zb r<a)eP.qH(),eP.qH(new X[r=a]z2 m<b)ef.qH(),ef.qH(new J[m=b])Zj c<t)trace.qH(),trace.qH(new fB[c=t]zl}dM;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;
J hm,ar,ie,used;qi X cY(Yu k,J y){F co*(zW O Za[d Za]-O Za Zg)*V Zf.p-zW P Za[d Za]-P Za Zg)*V Zf.o zl qt ii(J dX zt id[]={0,1,2,3};ZF eA::q ZC)zE<i zK zb eA::qv[id Za]>eA::qv[id Zd])swap(id Za,id Zd);ZF 4 zM d Za=i<eA::q?eA::qv[id Za]:0 zJ u zo u<=d Za zd u){J y=x Za Zk=eA::cv[id Za]Zk;ch Zf YH r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZF 4 zM za u zo u<=d Za zd u Yq x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]+1)ZZ 4 zK fA Za Zd Zk=fA Za Zd[u-1]zJ p:V Zf.aV)fA Za[ch[p]]Zk zj fA Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zJ u=d Za;u;--u)hi Za[u-1]zP V[x Za Zk].r,hi Za Zk)ZE}J m ze z1 J y=zq Za;fi Zf=i zG ch Zf)beg[++m]YH}beg[m+1]=n Z1 Z2 4 zd j zt k Zp u ze u<=d Zd zd u){zb u>dX)lo Zd Zk zj lo Zd Zk,fi[x Zd[u-dX]]z2 u+dX<d Zd)hi Zd Zk zP hi Zd Zk,fi[x Zd[u+dX+1]]-1)Z9(k<d Zn&&fA Zn Zd[k+1]<=u)++k;qw Zd Zk=fA Zd Zn Zk;cJ Zd Zk=k zu za zk<4 ZC)Z2 4 zK zb i!=j zt a zR b Zp u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Z8<lo Za Zk||a<fA Za Zd Zk))++a Z9(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&fA Zd Za[b+1]<=u)++b;qV Za Zd Zk=a;qR Za Zd Zk=b zu J l zR h ze zD<=m zM ql(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Z9(l<d Zn&&hi Zn[l]-l<i)++l;L Za zj l,beg[max(0,i-dX)]-i);H Za zP h,beg[zf m,i+dX)+1]-1-i zl X g zj 1,Ye g);co=g*bx Z0 am Zx(J u,J v){F E Zk[v].g-zA g*E Zk[v].e;}Zs v zo v zc v){X qW=am(x[ch[v]][r[v]-1],v)zJ u ze u zc u)w Zk[v]=am(u,v)-qW;}za u ze u zc u)ZL<=d Zn Yb){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=cY(0,k,u zl}
qT D2[[gnu::vector_size(16)]]=X;qT I2[[gnu::vector_size(16)]]=Zv;qi D2 load(qb X*p){D2 v;qP(&v,p,16);F v;}qi I2 f0(qb ll*p){I2 v;qP(&v,p,16);F v;}qi qt store(qt*p,Zq v){qP(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bj(J dX,ac&out,zB ar=ie=used=hm ze zI eA::ge(Y)||eA::q>4){hm=2;F e8;}ii(dX);J K=d Zn Zo A=d[1]Zo B=d[2]Zo C=d[3]Zo sz=B*C*K;dM.reserve(4*sz,A*B*C,zf as,A*sz zz X*eP=dM.eP.get zm J*ef=dM.ef.get zm fB*trace=dM.trace.get zm qY(aJ,-1,qD aJ);J v[4]Yk da[]={0,0,C,1}zJ&u=v[1];u<A zd u)za v2=qV[1][2]Zk;v2<=qR[1][2]Zk zd v2){v[2]=v2 Zs v3 zj qV[1][3]Zk,qV[2][3][v2]),e zP qR[1][3]Zk,qR[2][3][v2]);v3<=e zd v3){zI(ie++&1023)Yo>=qo){hm zo F e8;}v[3]=v3;J h=u+v2+v3;J l=L ZM,p=H ZM,id=v2*C+v3 Zs zk<4 ZC YX v Za;l zj l,max(qw Za Zd,lo Za Zd-h zz p zP p,zf cJ Za Zd,hi Za Zd-h)Yr l>p zr zb ar+p-l+1>as){hm=3;F e8;}ef[u*B*C+id]=ar-l;fB*h1=trace+ar;ar+=p-l+1 Zy hl Ze;qY(hl+l,0,(p-l+1)*qD(ll zz X*gg=eP+id*K;J qJ[]={0,x[1]Zk,x[2][v2],x[3][v3]}zJ zk<4 zM X*bU=gg+i*sz YL v Za){fill(bU+l,bU+p Zo e8 z2!h)bU Zn ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aJ Zd Zg!=u-(i==1)){fill(bU+l,bU+p Zo e8);qa;}J ll zj l,jp Zd Zg),rr zP p,bX Zd Zg)Zj ll>rr){fill(bU+l,bU+p Zo e8);qa;}fill(bU+l,bU+ll,e8);fill(bU+rr Zo bU+p Zo e8);J y=qJ Za;X f Zp c zo c<i zd c)f+=cY(c,v[c],y);X d1=i==1?0:w[qJ[1]]Zf,d2=i==2?0:w[qJ[2]]Zf,d3=i==3?0:w[qJ[3]]Zf;X*gr=gg-da Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;
D2 e0=load(gr+k)+load(a Zf+k),e1=load(gr+sz+k)+d1,e2=load(gr+2*sz+k)+d2,e3=load(gr+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bU+k,e+load(z Zf+k)+f);store(hl+k,f0(hl+k)|(t<<(i*2))zl za k=k0;k<=rr Yb){X e0=gr Zg+a Zf Zg,e1=gr[sz+k]+d1,e2=gr[2*sz+k]+d2,e3=gr[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zz bU Zg zj p0,p1)+z Zf Zg+f;hl Zg|=t<<(i*2 zl}gg[l]=h?e8:0.;h1 Zn=hl[l]zJ k=l Z1 k<=p Yb){X e0=gg[Y1],e1=gg[sz+Y1]+b[qJ[1]]Zg,e2=gg[2*sz+Y1]+b[qJ[2]]Zg,e3=gg[3*sz+Y1]+b[qJ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);h1[k-l]=hl Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zz gg Zg zj p0,p1 zl++used;aJ[v2][v3]=u;jp[v2][v3]=l;bX[v2][v3]=p zu X ah=e8;J h=ZE ZF 4 ZC)zb eP[(Yg)*sz-1]>ah)ah=eP[(Yg)*sz-1],h=i zG h<0){hm=4;F e8;}ZF 4 ZC)v Za=d Za;out=qp zJ t=n;t;--t zt where=ef[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 478 "FeatherDock-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Ye g),i7=ZD g-Ye g-co*(ZD c-Ye c)-g*zA(ZD e-Ye e);F i7 zu qd hx{J cg=8,dz,hc,all;X c9,d4 Yl ik(zt cB[4],c ze ZU ah.a Za,j ze for(;j<c zd j zt z=cB Zd zG aK Z4 Zc||V Z4.r<=Zb l zC}zb j==c zL c==4 zg cB[c++]=x zu zx}qt fl(zB X qw=zh zG qw+.01>=qo||!ik())F;qp=ah;zI eA::ge(Y))F;J ar zo ZF eA::q ZC)ar*=eA::qv Za Z1 J dX=ar<(qo-qw)*25.e6?n:zf n,cg);J dw ze ZF 20&&dw<2 Yo+.005<qo zM ac out;X bo=bj(dX,out,qo-.003 z2 hm)qm zd dz;all+=dX==n Zj bo>1.e-8&&ZD c<=B&&out ZB>ag Zu){X a5=ag;qp=out;qQ()zd hc;dw ze d4 YO(Q+100000.*(n-1)ZS{zb dX==n zC dX zP n,dX*2)zd dw zu c9=zh-qw zu qd bO{qT Bits=Zw;X qh(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bx-zA r;}qf fv(ac&p){Bits used;ZU p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(b4 Zc&~used).any()zg used zQ x zl F p.c<=B;}}qd bZ{qy J M=10,T=ZN M YT iI{J a,b,o,p,qw,l,r;}YT bS{ll c;J g,r,ct;}YT hC{J ct,v;}YT hq{J m zR L[M],R[M],bf[M],dd[M];iI q[M];aO bo[M][M]Zy a2,ea[M][M];J c7,c8,iU[M+1]Zy O[T],P[T],ca[T],hD;J bV[M],qu[M+1];};J g5,b8,fQ,iq,cI,fw,hI;X aB,c4 Yl ij(hq&d,Yp ZX aU,J qO){Yf m=d.m=aU.qv Zi m<2||m>M Ya a7 Ze,qB Ze,fc Ze Yk dW Ze zY fill(a7,a7+N,-1);ZF m zM J t=aU Za zG t<1||t+qO-1>n||(i&&aU[ZQ]+qO>t)zg zn ZR Zh,y=ZR[t+qO-1];a7 Zc=a7 Zf YH d.q Za={x,y,Zb o+(qO>1?V Zf.o:0),Zb p+(qO>1?V Zf.p:0),t,max(Zb l,V Zf.l-qO+1),zf Zb r,V Zf.r-qO+1)};d.dd Za=i&&aU[ZQ]+qO==t;}
zZ zt z=ZR Zd;qB Z4=j Yl fixed=a7 Z4<0;fc Zd=fc[ZG]+(fixed?V Z4.o:0);dW Zd=dW[ZG]+(fixed?V Z4.p:0);}d.a2=a.c;d.c7=a.g;d.c8=a.e;d.hD Zp x ze x<m zd x){ZI u=d.q Zc;J l=u.l,r=u.r,hj Zp z zo z zc z)zb a7 Z4<0){zb b4[u.a]Z4||b4[u.b]Z4)l zj l,qB Z4+1)Zj aK[u.a]Z4||aK[u.b]Z4)r zP r,qB Z4-qO);}Yt a7 Z4!=x&&(b4[u.a]Z4||b4[u.b]Z4))hj|=ZN a7 Z4;d.bf Zc=hj;d.L Zc=l;d.R Zc=r;d.hD+=u.p Zs k ze k<m Yb){Yf t=aU Zg;d.ea Zg Zc=zW fc[t-1])*u.p+zW dW[n]-dW[t+qO-1])*u.o;d.bo Zg Zc={0,0};zI d.dd Zg)d.bo Zg Zc=d.bo Zg Zc+E[ZR[t-1]][u.a]Zj k+1==m||!d.dd[k+1])d.bo Zg Zc=d.bo Zg Zc+E[u.b][ZR[t+qO]]Zj l<=t&&t<=r)d.bV Zg|=ZN x;}d.a2-=d.ea Zc Zc;d.c7-=d.bo Zc Zc.g;d.c8-=d.bo Zc Zc.e Zj d.dd Zc){qe e=E[d.q[x-1].b][u.a];d.c7-=e.g;d.c8-=e.e;}ZO ze y<x zd y)d.a2-=zW d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.ca Zn ze Yf gx=(ZN m)-1 Zs qu zo qu<=gx zd qu){zn zi(qq)qu),k=qu^(ZN x);ZI u=d.q Zc;d.O[qu]=d.O Zg+u.o;d.P[qu]=d.P Zg+u.p;d.ca[qu]=d.ca Zg Zs v=k;v;v&=v-1){Zq y=d.q[zi(qq)v)];d.ca[qu]+=zf zW u.o)*y.p,zW y.o)*u.p zl}F d.a2>=0&&d.c7>=0&&d.c8 ZY}qf cw(qb bS&a,qb bS&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dh(ZP bS>&v,bS a,J as){for(Zq b:v)zb cw(b,a)){++cI;F Y;}size_t n ze for(Zq b:v)zI cw(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qe key=[](qb bS&q)->X{F.000015*q.g-zA q.r-q.c*bx;}Z0 it=min_element(v zy v zS[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hI;F Y;}*it=v.back zm v.pop_back()zd hI;}zx}
qf bj(ac&out,Yp ZX aU,X qo,J as,J qO=2){qb X qw=zh zG qo-qw<.003 zg hq d{}YL ij(d,a,aU,qO))F Y zd g5;Yf m=d.m,gx=(ZN m)ZE ZP ZP bS>>h((ZN m)*m);ZP hC>aY{{0,-1}};aY.reserve(4096);X qW=a ZB,ah=qW;J bK ze bS cG{}Z0 push Zx(J qu,J x,bS q){zb qu==gx){X cA=bO::qh(q.c,q.g,q.r z2 cA<=ah Zu)F;ah=cA;bK=aY.qv zm aY.qg({q.ct,x});cG=q;}qz{ZI hJ=h[qu*m+x]YL dh(hJ,q,as))F;aY.qg({q.ct,x});q.ct=J(aY zp)ZE hJ.qg(q);}}Zy cZ[M][M+1]zY zE<m zK{cZ Zd[m]=ZV 55 zJ k=m ZE k ZY--k)cZ Zd Zg=(d.bV Zg&(ZN j))?zf d.ea Zg Zd,cZ Zd[k+1]):cZ Zd[k+1];}qe eW Zx(J qu,J k,J y,J x,J rem,bS v){qe e=d.bo Zg Zc zG k&&d.dd Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ea Zg Zc+d.O[qu]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zy lower=d.ca[rem]+(d.O[qu]+d.q Zc.o)*d.P[rem]Zs d0=rem;d0;d0&=d0-1){lower+=cZ[zi(qq)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iq;push(gx^rem,x,v zl}Zs x ze x<m zd x)zb(d.bV Zn&(ZN x))&&!d.bf Zc)eW(0,0,0,x,gx^(ZN x),{d.a2,d.c7,d.c8,0})Yl fx=qn Zs qu zo qu<gx zd qu){zb zh>=qo||aY zp>195000){fx=Y;qm;}J qV=d.bV[zs(qq)qu)]&~qu,k=zs(qq)qu z2!qV zr++fQ Zs i=qV;i;i&=ZQ){zn zi(qq)i z2 d.bf Zc&~qu zr Yf rem=gx^(qu|(ZN x zz za b=qu;b;b&=b-1){J y=zi(qq)b);for(qe v:h[qu*m+y])eW(qu,k,y,x,rem,v);}}}b8+=fx;aB+=zh-qw;zI bK zg out=a Zs i=m ZE i ZY--zw zI bK zg qb qe z=aY[bK];qb qe q=d.q[z.v];ZD a[aU Za]=Y0 zG qO>1)ZD a[aU Za+1]=q.b;bK=z.ct;}ZD qI Zi bK||ZD c!=cG.c||ZD g!=cG.g||ZD e!=cG.r||!bO::fv(out)zg++fw;c4 zj c4,ah-qW);zx}}qd ed{
qy J gC=11 YT hn{J to;float ap;}YT gy{J n;J a[9];X v;}YT dJ{zU at;X ap;};J hH,eu,eV,gM,fV,ft,fD;X aB,c4;X qh(X G,ll cY,qb aO&e){F e.g-G*(bx*cY+zA e.e zl ZP dJ>dm(Yp J b9,X aD){qb X G zj 1,a.g),iW=b9==0?.88:b9==1?.23:1.41;J P Ze Yk O Ze zY za k zo k zc k){zn ZR Zg;P Zg=P[Y1]+Zb p;O Zg=O[Y1]+Zb o;}ZP pair<float,J>>qU;array<ZP hn>,N>dK Z0 bu Zx(Yu j){qb zn ZR Za,y=ZR Zd Zy o=O[ZG],p=P[n]-P Zd Zj i<j)o-=Zb o;qz p-=Zb p Zy gD=zW O[ZQ])*Zb p+zW P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gD;};z1 zI(i&7)Yo>=aD zC qb zn ZR Za;qb qe a5=E[ZR[ZQ]]Zc+E Zc[ZR[Yg]];ZP hn>v;zH=Zb l;j<=Zb r zK zb abs(i-j)>1){Yf l=ZR[ZG],r=ZR[j+1],y=ZR Zd;qb qf a0=l&&aK Zc[l],b0=r&&b4 Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qe e=E[l]Zc+E Zc[r]-a5;X ap=qh(G,bu(i,j),e)+(1-iW)*G*bx*bu(i,j)-14500.*(a0+b0);ap+=b9==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zt ap>-45000.)v.qg({j,float(ap)});}qe eM=[](qe a,qe b){F a.ap>b.ap;}Zj v zp>gC){qE(v zy v.qx()+gC,v zS eM);v.resize(gC zl zI v zV){sort(v zy v zS eM);qU ZW(-v Zn.ap,i);dK Za=qN(v zl}J eZ zP 27,J(qU zp Zt J(qU zp)>eZ)qE(qU zy qU.qx()+eZ,qU.qo(zz qU.resize(eZ);sort(qU zy qU.qo(zz ZP dJ>out,a5 Z0 dh Zx(qb gy&b,X cA){zU at(b.a,b.a+b.n);sort(at zy at.qo(zz cA+=480.*b.n;for(ZI u:a5)zb u.at==at){u.ap zj u.ap,cA);F;}a5.qg({qN(at),cA});}Z0 cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qU)zb zh<aD){ZP gy>bc{{1,{u},0.}},qr;float i9=-95000.f;
za d zo d<=7&&!bc zV Yo<aD zd d){qr Zz for(Zq b:bc)for(qe[j,ap]:dK[b.a[d-1]]){zb j==u&&d>=3){++gM;dh(b,b.v+ap);qa;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<i9 zr gy v=b;v.a Yj=j;v.n=d Z1 v.v+=ap;qr.qg(v)zd eV;}zb qr zp>11){qE(qr zy qr.qx()+11,qr zS cmp);qr.resize(11 zl bc.swap(qr);}}qe qB=[](Zq a,Zq b){F a.ap>b.ap;};sort(a5 zy a5 zS qB);Yf bX=min<J>(17,a5 zp);fV+=a5.qv zm ZF bX zM zb zh>=aD zC zb i<8)ZD qg(a5 Za);zH=i Z1 j<bX zK{zU v;set_union(a5 Za.at zy a5 Za.at zS a5 Zd.at zy a5 Zd.at zS back_inserter(v Zt v zp<5||v zp>bZ::M||v==a5 Za.at||v==a5 Zd.at zr qf dup=Y;for(Zq z:out)zb z.at==v){dup ZJ qm;}zI dup)ZD qg({qN(v),.56*(a5 Za.ap+a5 Zd.ap)+2500.})Zj out zp>=27 zC}zb out zp>=27 zC}sort(out zy out zS qB);F out;}qf fl(ac&out,Yp J b9,zB qb X qw=zh zG n<31||qo-qw<.025 zg++hH Z0 a3=dm(a,b9,zf qo-.010,qw+.047 Zt a3 zV)F Y zd eu;ac ah=a Yl good=Y;J k ze for(ZI[v,r]:a3){zb zh+.004>=qo||k>=10)qm Yb zd ft;ac p zG bZ::bj(p,a,v,zf qo,zh+.018),19,1)&&p ZB>ah ZB Zu){ah=p;good=qn zd fD;}}aB+=zh-qw;zI good zg out=ah;c4 zj c4,ah ZB-a.qh(zz zx}}qd b2{qy J iA=6 YT cq{J i zR j zR k zR eQ zR eR ze ll am ze aO g{};X qB=-1e90;}YT iE{cq a[iA];J n ze};J h4,b8,gc,io,dB,fa,c4,gj;Zv ft,cy,rej;X bo,aB;qt qA(iE&b,cq x){J k zP b.n,iA-1 z2 b.n==iA&&x.qB<=b.a Zg.qB)F Z9(k&&x.qB>b.a[Y1].qB)b.a Zg=b.a[Y1],--k;b.a Zg=x;b.n zP iA,b.n+1);}
aO qV(Yp Yu j){F E[ZR[ZQ]][ZR Zd]-E[ZR[ZQ]][ZR Za];}aO qR(Yp Yu j,J w){F E[ZR[j+w-1]][ZR[i+w]]-E[ZR[i+w-1]][ZR[i+w]];}cq fJ(Yp qb ll*O,qb ll*P,Yu j,J w){ll q=O[i+w-1]-O[ZQ],r=O[j+w-1]-O[ZG],p=P[i+w-1]-P[ZQ],s=P[j+w-1]-P[ZG]Zy cY=(r-q)*(P[ZG]-P[i+w-1])+(p-s)*(O[ZG]-O[i+w-1])+r*p-q*s;aO e=qV(a,i,j)+qR(a,i,j,w)+qV(a,j,i)+qR(a,j,i,w);F{i,j,w,J(r-q),J(s-p),cY,e};}qf fL(cq a,cq b){za i:{a.i,a.j})zH:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx F Y;}pair<ll,aO>hY(Yp cq x,cq y){ll c=x.am+y.am;aO e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z0 hN Zx(J a0,J a1,J b0,J b1){F E[ZR[a1]][ZR[b1]]-E[ZR[a1]][ZR[b0]]-E[ZR[a0]][ZR[b1]]+E[ZR[a0]][ZR[b0]];}Zs p ze p<2 zd p)za q ze q<2 zd q){Yf i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zW sign*x.eQ)*y.eR Zj i+x.k==j)e=e+hN(i+x.Y1,L[p^1]+x.Y1,j,R[q^1]);}qz{c+=zW sign*y.eQ)*x.eR Zj j+y.k==i)e=e+hN(j+y.Y1,R[q^1]+y.Y1,i,L[p^1]);}}F{c,e};}X ap(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bx-zA r;}qf fl(ac&out,Yp X aD){zb n<24||zh+.009>=aD zg++h4;qb X t=zh,gv=t+.70*(aD-t),dv zj 1,a.g),hk=zA dv,pay=dv*bx Z0 L=Z7>>(),R=Z7>>zm ll O Ze{},P Ze{};z1 O Za=O[ZQ]+V[ZR Za].o;P Za=P[ZQ]+V[ZR Za].p;}qe bB Zx(aO e){F e.g-hk*e.e;}Zs w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gv zr J l Ze,r Ze;Zw dV Ze,c5 Ze Zs zk+w-1 zc zw l Za zo r Za=n-w+1 ZZ w zK{zn ZR[i+j];l Za zj l Za,Zb l-j);r Za zP r Za,Zb r-j);
dV Za zQ x);c5 Za|=b4 Zc;}}za zk+w*2 zc zw zb(i&7)==0 Yo>=gv zC J z=w>=5?1:0;zH zj i+w Zo l Za);j<=r Za zK{zb i<l Zd||i>r Zd||(c5 Zd&dV Za).any()zr++ft;cq q=fJ(a,O,P,i,j,w);X v=bB(q.g)-pay*q.am;YZ(qV(a,i,j zz qA((*L)Za Z4,q);YZ(qV(a,j,i zz qA((*L)Zd Z4,q);YZ(qR(a,i,j,w zz qA((*R)[i+w-1]Z4,q);YZ(qR(a,j,i,w zz qA((*R)[j+w-1]Z4,q);}}}X a5=a ZB,ah=a5 Zu Yl fw=Y Zs k zo k<n Yb){zb(k&7)==0 Yo+.0007>=aD zC for(ZI a0:(*R)Zg)for(ZI a1:(*L)[k+1])ZF a0.n ZC)zE<a1.n zK{cq x=a0.a Za,y=a1.a Zd Zj fL(x,y)zr++cy Z0[cY,e]=hY(a,x,y);qb ll c=a.c+cY Zj c>B zr qb qf m0=a.c+x.am>B||ap(a.c+x.am,a.g+x.g.g,a.e+x.g.e)<a5 Zu;qb qf m1=a.c+y.am>B||ap(a.c+y.am,a.g+y.g.g,a.e+y.g.e)<a5 Zu;zI m0&&!m1 zr qb X v=ap(c,a.g+e.g,a.e+e.e z2 v<=ah zr ac q=a Z0 im Zx(cq z){ZF z.k ZC)swap(Y0[z.i+i],Y0[z.j+i]zl;im(x);im(y);q.qI Zi q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qa;}Zw aI Yl bI ZJ ZU Y0 Za zG Zb l>i||Zb r<i||(b4 Zc&~aI).any()){bI=Y;qm;}aI zQ x);}zI bI zr Yf width zj x.k,y.k);c4 zj c4,width);gj zj gj,2*(x.k+y.k zz dB+=m0&&m1;fa+=a.c+x.am>B||a.c+y.am>B;ah=v;out=q;fw ZJ}}++b8 Zj fw){++gc;bo zj bo,ah-a5 zl aB+=zh-t;F fw;}}

qd aF{qT I=__int128_t YT Z{J l,r,g,e Zy c;}YT hB{Zv gZ,atomic,bH,ar,bI,gI;};qS hB cnt;qS qk jl{qf on;ac a;J cp Ze,o Ze,p Ze,g Ze,e Ze Zy c Ze;}st Yl eq(Yp zv b){F memcmp(ZR Zo b.a Zo n*qD(J))==0;}qf cc(zv a zt aI Ze{};ZU ZR Za zG x<1||x>n||aI Zc||i<Zb l||i>Zb r zg za v:Zb aV)zI aI[v]zg aI Zc zo}zx}qf load(zv r zL Yd on&&r.c==Yd a.c&&r.g==Yd a.g&&r.e==Yd a.e&&eq(r,Yd a))zx zb r.c>B||!cc(r)zg Yd on ZJ Yd a=r;zZ){zn r.a Zd;Yd cp Zc=j;Yd c Zd=Yd c[ZG]+zW Yd o[ZG])*Zb p;Yd o Zd=Yd o[ZG]+Zb o;Yd p Zd=Yd p[ZG]+Zb p Z0 z=E[r.a[ZG]]Zc;Yd g Zd=Yd g[ZG]+z.g;Yd e Zd=Yd e[ZG]+z.e;}zx}I t(qb Z&q,J dv){F I(500000)*B*q.g-I(dv)*(I(500000)*q.c+I(B)*q.e zl qf c2(zv r,zv b,ac&out,X ey,X aD){++cnt.gZ YL load(r)||zh>=aD Ya hi zR qJ zR k ze Z v Ze;qq char aI Ze{}Zs zk<=n+1 zM zb i<=n Yq b.a Za zG y<1||y>n||aI Zf zg aI Zf zo hi zj hi,Yd cp Zf z2 hi!=i||r.a Za!=y zr}zb i-qJ>1)v[k++]={qJ Zo ZQ,0,0,0};qJ YH}zb k<2){++cnt.atomic;F Y;}qf cp=Y ZZ k zK{ZI q=v Zd;J l=q.l,R=q.r,oo ze q.c=-(Yd c[R]-Yd c[l-1]-zW Yd o[l-1])*(Yd p[R]-Yd p[l-1]zz q.g=Yd g[l-1]-Yd g[R];q.e=Yd e[l-1]-Yd e[R]Zs i=l;i<=R zM zn b.a Za;q.c+=zW oo)*Zb p;oo+=Zb o Z0 e=E[b.a[ZQ]]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;cp|=t(q,r.g)>0;}
zI cp){++cnt.bH;F Y;}J as zP 12,k);cnt.gI+=as<k;X mx zj ey,r.qh(Zt b.c<=B)mx zj mx,b.qh(zz qf iB=Y zJ dr ze dr<(k>as?2:1)zd dr zt ix Ze;iota(ix,ix+k,0 z2 as<k){qe h9 Zx(J a){qe w=t(v Z8,dr?b.g:r.g);F dr?-w:w;};sort(ix,ix+k,[&](Y4 b){I x=h9(a),y=h9(b);F x!=y?x>y:a<b;}zl zv a=dr?b:r;zv c=dr?r:b Zy cY=a.c;J g=a.g,e=a.e;qq qu zR b5 YP eg zR ee ze ll ec ze for(qq j zo j<(1u<<as)zK{zI(j&511)Yo>=aD zC J d=zi j);qu^=1u<<d;J sign=((qu>>d&1)^dr)?1:ZE Zq w=v[ix Yj];cY+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.ar Zj cY>B||g<=0)qa zd cnt.bI;X val=log(X(g))-cY*bx-zA e zG val>mx Zu){mx=val;b5=qu;ec=cY;eg=g;ee=e YW b5){ac q=a ZZ as zK zb b5>>j&1){ZI w=v[ix Zd];copy(c.a+w.l,c.a+w.r Zo Y0+w.l zl q.qI Zi q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&cc(q)){out=q;iB=qn YW zh>=aD zC}F iB;}}

qd bl{qk iF{ac v;X qh=-1.e100,c9 YP gl zR aB zR fh zR dG zR iQ zR bh zR hK zR qG ze};qS iF a Yl hM(Zv h,X ph,X target){F!(h&7)&&ph<.985&&a.gl<J(55+1024*ph)&&a.c9<.075*(.12+.88*ph)Yo+.0025<target;}qt ig(zv w,J fA,Zv h zL w ZB<=a.qh Zu||w.g<=0)F;ac q=w;q.qI Zi q.c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!aF::cc(q))F;a.v=q;a.qh=q.qh zm a.bh=fA;a.hK=h zd a.dG;}qt fK(zv r,zv t,zv m,zB++a.gl;J h=cF Yl fz=(h/32+(h&31)/8+(h&7))&1;qb ac*b=fz?&t:&m zG aF::eq(r,*b))b=fz?&m:&t zG aF::eq(r,*b))F;X st=zh,aD zP qo-.0015,st+zf.0025,.075-a.c9 Zt st+.00006>=aD)F zd a.aB;ac p Yl ju=aF::c2(r,*b,p,a.qh,aD z2 ju)++a.fh Zj a.dG Yo+.00005<aD&&!aF::eq(a.v,r)&&!aF::eq(a.v,*b)zt hV=a.bh;ac z zd a.qG zG aF::c2(a.v,*b,z,max(r ZB,a.qh),aD)){++a.fh zd a.iQ;ig(z,hV Zo h zl}zb ju)ig(p,1,h);a.c9+=zh-st;}zv dm(zv r){F a.dG&&(r.c>B||a.qh>r ZB+1e-13)?a.v:r;}}qt fI(zB zb zh>=qo)F;qp=ah;YC hS zm bY::init zm ZF 4096 zM cz Za=-log(-log((i+.5)/4096. zz cz[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qw=zh,dj=hR Yy;Yz)aM[zq Za]=W[zq Za][zq[Yg]];J b3 zR bW ze ll e5 zR jh zR il zR ja zR aJ ze X bc=qw Z9(qn){zb(cF&15)==0||aA-aJ>=250000){bc=zh;aJ=aA;}zb bc>=qo)F;X af=Yn qS qf gw=Y;zI gw&&af>.38&&n>=39&&qo-bc>.27){gw ZJ ac q Zj ed::fl(q,ah,0,zf qo-.084,bc+.164))&&q ZB>ag Zu){qp=q;qQ zm YC zE zc j)aM[zq Zd]=W[zq Zd][zq[j+1]];}Yv)F;af=Yn}qS qf fb=Y;zI fb&&af>.60&&n>=31&&qo-bc>.29){
fb ZJ ac q Yl iB=b2::fl(q,ah,zf qo-.14,bc+.107 zz
#ifndef SEAM_BLOCKS_KEEP
zb iB&&q ZB>ag Zu){qp=q;qQ()zd b2::io;YC ZL zc k)aM[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
Yv)F;af=Yn}dg::fH(af z2 dg::bs&&af>=dg::i1){ac current=qp;X a5=ag;hx::fl(qo);dg::final(qo);qp=ag>a5+1e-12?ah:current;YC Yz)aM[zq Za]=W[zq Za][zq[Yg]];dg::bs ze Yv)F;af=(bc-qw)/(qo-qw zl eE r{};r.ad=aT(n+1);J jg=(el&2)?aT(ga):3 ZZ jg zd j zt d=aT(n+1)Z0 w=[](J k){F W[zq Zg][zq[k+1]];}zG w(d)<w(r.ad))r.ad=d;}++cF;J lo=n,hi YP bh=(el&2)?iS+aT(hL):4+aT(14);cD aY[64];zX ho dk;copy_n(zX h8,2,zX bt)Z0 cK Zx(J e){zn zq[e],y=zq[e+1];J*p=&W Zc Zf;dk.c0(*p,-zX S*(1+zX bc)zl;X T=(el&1)?dj:aa*(hR*(1.-af)+.006*af);ac gT,gW=qp;X gV=qp ZB,g2=ag;X dT=-1e100;J aP ze au::fC ae{};YS hu wait{},d4{}Yl bF=Y,dN=Y,jt=Y,eb=Y,contains=Y Yl cU=Y,bA=Y zJ k ze k<bh Yb){r.beta=(k+1==bh)?0.:iz+fu()*(iy-iz);r.ex=aa*iY*(1.-i8*af)*fu zm r.dP=Ye g*bx;zX bc=k;r.cQ(wait,k+2<bh,k);r.scan Zi k&&br&&aY[Y1].b==aY[Y1].c&&zX bt Zn&&aT(100)<dE){qe p=&aY[Y1]Zj br>1){bu<1>(r,p);bu<-1>(r,p ZS zb Z3 1)bu<1>(r,p);qz bu<-1>(r,p Yr aT(100)<ep&&((Z3 1)?bu<1>(r):bu<-1>(r)))++ej zG k)hA::i5(r.ad,r.ao)Zj ae.bI){qT qd au zd fW;X cH=ae.aB+max(0.,r.ao)Yl back=cH+du Yy<ae.fz+hA::hG(ae.bq z2 dy==2)back=back&&k<=2 Zj dy==3)back=back&&af>.42 zG back){++f2;ae.reverse(dk);wait=d4;bF=jt;dN=eb;--k;cU ZJ r.qN=ae.other;r.qr=ae.bq;r.ao=ae.fz;r.qG=-1.e100 zd ae.qj;}ae.bI=Y;}zb r.ao<-1e10 zC X qC=Ye qh zm J fX=dk.used;zX bc=k;d4=wait;jt=bF;eb=dN;bF|=dN;cD q=r.qN;aY Zg=q;q.gO zm
cK(Y0);cK(q.b);cK(q.d z2 q.b!=q.c)cK(q.c);lo zP lo,Y0);hi zj hi,q.d);q.apply()zd d8 Z0 cS Zx(J i zt&w=W[zq Za][zq[Yg]];dk.dA(w);aM[zq Za]=w;};cS(Y0);cS(q.d);cS(Y0+q.d-q.c z2 q.b!=q.c)cS(Y0+q.d-q.b);qQ zm r.ad=r.qr Zj(YS dy&1)&&k+1<bh)dN=wait.apply(q,r.ad);X val=Ye qh zm bY::sample(r.ad,val)Zj val>dT){gT=qp;dT=val;aP=k Z1 bA=cU;contains=bF zG cU)++au::fw;}zb au::dy&&ae.qj<au::fT&&r.ao-r.qG<au::g6 Yy&&k+1<bh){X aB=(val-qC)*aq zG aB<r.qG-au::gb Yy){ae.a6=q;ae.other=r.bm;ae.qW=fX;ae.aB=aB;ae.bq=r.aE;ae.fz=r.qG-au::hP*r.ex*3.;ae.bI=qn YW(d8&63)==0||aA-aJ>=250000){bc=zh;aJ=aA zG bc>=qo zC}zb el&4){X c6=(val-gV)*aq-zf 0,W[zq[r.ad]][zq[r.ad+1]])Zj(YS dy&4)&&k+1<bh)c6+=wait.g1 Zi c6<-(iO Yy+eh*T)&&!ae.bI)qm zu qf wv=aP&&bl::hM(cF,af,qo);qS ac cn zG wv)cn=qp;dk.iw Zi bY::qj)bY::cJ(bY::qj>=bh)zd bW Zj aP&&dT>gV+T/aq*gU[Z3 65535]){qp=gT zG dT!=gV){++b3;jh+=aP;}qz++ja Zj ag>g2){++e5 zG contains)++YS f1 zG bA)++au::em zu qz{++il;qp=gW;}zb(el&1)&&bW>=fO){X target=iX*pow(1.-af,fN)+ew;dj=qX(dj*exp(d7*(target-X(b3)/bW)),.004 Yy,jf Yy);b3=bW ze}zb(el&8)&&qp ZB<ag-24.*T/aq){qp=ah;lo ze hi=n;}zb hi>lo zL(hi-lo)*12>n)YC qz bC(lo Zo hi)Ys lo;i<=hi ZC)aM[zq Za]=W[zq Za][zq[Yg]];}bY::sync Zi wv)bl::fK(ah,cn,gT,qo zl}qd iG{qT qd dg;J cv Ze,dO Ze,d5 Ze,first Ze Ze,ht[gz*8]Zy cP Ze,dz,ar,eL,iv;bJ by Ze YT hz{ll qh;U qM;J aS,k;}ai[gz*2];J gL(J t,qb bJ&an zt d=t ZE
for(;;zt b=first Zh Yj,cl ze ZF 8 ZC)cl+=__builtin_popcountll(an.a Za&by Zm.a Za);J qj=t-1-(b-d5 Zm)+cl zG qj==d5 Zm)F b zG qj<0||qj>=d)F 0;d=qj zu qf bj(X qo,J as,qf ax,ll bb){++dz;aW*av=GA,*qr=GB;aW&bD=av Zn;bD zY J qB Ze,l Ze,o Ze,p Ze,freq Ze zY z1 cv Za YH o Za=ax?V Za.p:V Za.o;p Za=ax?V Za.o:V Za.p;}sort(cv Zo cv+n Zo[&](Z5){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zD zc zw cnt Za ze bf Za zY qF Za zY by Za zY}U bk zR cj=479811351 Zy dU=dH;op Zn ze ZU cv Za;qB Zc YH dO Za=ax?YE Zb l:Zb r;l Za=ax?YE Zb r:Zb l;++freq[dO Za];qF[l Za]zQ i);by[dO Za]zQ i z2!(i&31))bD.aV[i/32]=bk;op Za=(U(p Zc)<<32)+o Zc;dU+=zW J(bk))*p Zc;bk+=op Za;cj^=cj<<13;cj^=cj>>7;cj^=cj<<17;bR Za=cj;bD YV zQ i);bD.qM^=bR Za;}ZU cv Za;cP Za ze Z2 i zd j Yq cv Zd zG dO Za<=l Zd||(ax?b4 Zc Zf:aK Zc Zf))cP Za+=o Zc*p Zf-o Zf*p Zc;}dU+=cP Za;Zq qK=ax?Zb suc:Zb aV Zj qK zV)bD.aN zQ i)YY qK){J j=qB Zf YL bf Za.cd(j)){bf Za zQ j);f5 Zd[cnt Zd++]=i zu freq Za+=freq[ZQ];d5 Za=i-freq Za ZZ 8 zK{qF Za.a Zd|=qF[ZQ].a Zd;by Za.a Zd|=by[ZQ].a Zd YW dU>bb zg za t=n;t;--t)za d ze d zc d)first Zh Yj=d5 Zh<=d?t:first[t+1]Yj;ZA);table Zd Zg=table Zd[k&(Y1)]+(i<=n?op Za:0 zl J qj=1,sz=8 Z9(sz<8*as)sz*=2;aH Zn.dc=dU zJ zT zL zN J eB ze ll df=bb;qY(ht,0,sz*qD(J zz qe gm Zx(){++iv;qE(ai,ai+as,ai+eB,[](qb hz&a,qb hz&b){F a.qh==b.qh?a.qM<b.qM:a.qh<b.qh;});df=ai[as].qh;eB=as;qY(ht,0,sz*qD(J zz
zE<eB zd j zt u=ai Zd.qM&(sz-1)Z9(ht Zk)u=(u+1)&(sz-1);ht Zk=j+1 zu zJ g ze g<qj zd g){zI(g&63)&&zN ZI z=av[g];J b=gL(t,z YV)zd ar;ZF 8 zM U qu=z.aN.a Za&qF Zh.a Za&by Zm.a Za Z9(qu zt k=i YJ(qu);qu&=qu-1 zd eL;U a=qC(z,k)Zy bw=zW J(op Zg))*J(a>>32)-zW J(a))*J(op Zg>>32)-cP Zg Zy v=aH[g].dc+bw zG v>df zr U qM=z.qM^bR Zg;J u=qM&(sz-1)Z9(ht Zk){ZI a5=ai[ht Zk-1]zG a5.qM==qM){bJ x=z YV,y=av[a5.aS]YV;x.gN(k);y.gN(a5.k);zI memcmp(&x,&y,qD x)zC}u=(u+1)&(sz-1 zl zI ht Zk){ht Zk=++eB;ai[eB-1]={v,qM,g,k};}Yt v<ai[ht Zk-1].qh)ai[ht Zk-1]={v,qM,g,k}zG eB==as*2)gm(zl}}zI eB zg zb eB>as)gm zm qj=eB ZZ eB zK{qe u=ai Zd;J k=u.k;cy Zh Zd=(u.aS<<9)|k;aH Zd.dc=u.qh;ZI y=qr Zd;y=av[u.aS];y.qM=u.qM;y YV.gN(k);y.aN.gN(k)zJ d ze d<cnt Zg zd d){J v=f5 Zg Yj YL y YV.aR(bf[v]))y.aN zQ v zl za d=(k>>5)Z1 d<=n/32 zd d)y.aV Yj-=op Zg;}swap(av,qr zl ac q=qp Ys n,h ze i;--i zt z=cy Za ZM;Y0[ax?YE i:i]=cv[z&511];h=z>>9;}q.qI Zi q.c!=aH Zn.dc||q.c>bb zg qf aI Ze zY ZU Y0 Za YL x||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zI aI Zf zg aI Zc ZJ}qp=q;qQ zm zx}qt find(zB za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qo)F;bj(qo,as,r,as==128?al.c:B zl}}qd iJ{qT qd dg Yl h2(ZX p,J*qC,J*bQ,X qo,ac&res){qy J Q=11;J n0=p zp,q zR l[Q]Yk a[Q]Ze,o[Q]Ze Yk cr Ze Yk az Ze Yk c1 Ze[Q]zY U bN[Q],g0 zo{qT qd eA zJ zk<=n0 Yx){aX Za=hh Za=bL Za ze zH=i Z1 j<=n0 YU)zb aK[Yi[p[ZQ]]][Yi[p[ZG]]])target Za[bL Za++]=j;}
za i=n0;i;--i)++aJ,cE(i)zJ zk<=n0 Yx)zb aX Za)hh[aX Za]=i Zs zk<=n0 Yx)zI aX Za zL q==Q zg zH YH j;j=hh Zd Yq Yi[p[ZG]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Yk dU Ze,qU Ze zJ k ze k<n0;k++){zb k)cr Zg=cr[Y1]+(p Zg!=p[Y1]+1 z2 k&&cr Zg!=cr[Y1])first[cr Zg]=k;az[cr Zg]=k;zn Yi[p Zg];dU Zc ze qU Zc=n0 ZE ql(dU Zc<n0&&!b6[dU Zc].cd(x))dU Zc++Z9(qU Zc>=0&&!b6[qU Zc].cd(x))qU Zc--;}zb q<2 Ya m=cr[n0-1],D zR iC[Q][Q];ZF q Yx){bN Za=g0 zG g0>(~U(0))/(l Za+1)zg g0*=l Za+1 ZZ i YU)iC Za Zd=D,D+=(l Za+1)*(l Zd+1)Zs k:p)ZO ze y<l Za;y++)zb b4[Yi Zg][a Za Zf])c1[Yi Zg]Za=y Z1}qb ll fy=ZV 60 Zj zW D)*(m+1)>1300000||m>12||zW n0+1)*D>4500000 Ya qW[Q],qO ze ZF q Yx)qW Za=qO,qO+=l Za Z1 ZP ll>d((m+1)*D),f((m+1)*D),am(m*qO*q),mu(am zp)Zy g8 Ze zY qe cp Zx(J b,Yu s,J j){F((b*qO+qW Za+s)*q+j zl Z0 da Zx(J k,Yu s,J j,J t Yq a Za[s];ZI x=V Zf Yl fail=c1 Zf Zd>t||max({s+t,dU Zf,first[cr Zg]})>zf{s+t+n0-l Za-l Zd,qU Zf,k});F 4000000000LL*fail+zW o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zW bQ Zg)*x.o;}zJ b ze b<m;b++){J v=az Zm;J gp=bQ[v]-bQ[v+1],go=qC[v+1]-qC[v];ZF q Yx){ll x Zp z zo z<=l Za;z++){ZI u=V[a Za[z-1]];x+=zW gp)*u.o-zW go)*u.p ZZ q YU)zb i!=j)am[cp(b,i,z,j)]=-x zu}J bs=m?20:0 Zs it ze it<=bs;it++){fill(d zy d zS fy);fill(f zy f zS fy);fill(mu zy mu zS fy)Zs zk<q Yx)zE<i YU zt w=l Zd Zo h=iC Za Zd;d[h+D*m+l Za*w+l Zd]=f ZM ze
za b=m;b ZY b--)za s=l Za;s ZY s--)za t=l Zd;t ZY t--zt r=h+D*b+s*w+t,k=az Zm Zy&v=d[r]Zj b<m)v=d[r+D]+am[cp(b Ym)]+am[cp(b,j,t,i)]zG s<l Za)v zP v,d[r+w]+da(k Ym,t Zt t<l Zd)v zP v,d[r+1]+da(k,j,t,i,s)Yr it<bs)za b ze b<m;b++)ZH l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=az Zm,u=cp(b Ym),v=cp(b,j,t,i z2 s<l Za)f[r+w]zP f[r+w],f[r]+da(k Ym,t Zt t<l Zd)f[r+1]zP f[r+1],f[r]+da(k,j,t,i,s zz ll z=f[r]+am Zk+am[v];f[r+D]zP f[r+D],z);z+=d[r+D]-d ZM;mu Zk zP mu Zk,z);mu[v]zP mu[v],z Yr zN}za b=m ZE b ZY b--zt ds=az Zm Z1 ZP ll>u(qO),cu((q+1)*(ds+1),fy),g7(cu);ZF q Yx)ZH l Za;s++){zE<q YU)zb j!=i)u[qW Za+s]-=am[cp(b Ym)];}J W=ds Z1 cu Zn=g7[q*W]Zp k ze k<q;k++)ZO ze y<=ds;y++zt a=k*W+y,z=(q-k)*W+y zG cu Z8!=fy)ZH zf l Zg,ds-y);s++)cu[a+W+s]zP cu[a+W+s],cu Z8+u[qW Zg+s]z2 g7 Z4!=fy)ZH zf l[q-1-k],ds-y);s++)g7[z-W+s]zP g7[z-W+s],g7 Z4+u[qW[q-1-k]+s]zl g8 Zm=g8[b+1]+cu[q*W+ds]zG it==bs zr ZF q Yx)ZH l Za;s++){ll h=fy Zs v ze v+s<=ds;v++)zb cu[i*W+v]!=fy&&g7[(Yg)*W+ds-s-v]!=fy)h zP h,cu[i*W+v]+g7[(Yg)*W+ds-s-v]z2 h==fy zr ll he=h+u[qW Za+s]-cu[q*W+ds]ZZ q YU)zb i!=j)he+=mu[cp(b Ym)]ZZ q YU)zb i!=j){J k=cp(b Ym)Zy z=(he/q-mu Zg)/(m+1);am Zg+=z zG abs(am Zg)>(ZV 45)zg}}}}ZP ll>().swap(f);ZP ll>().swap(d);ZP ll>iL((n0+1)*D)zJ zk<q Yx)zE<i YU){J w=l Zd Zo h=iC Za Zd zJ k=n0 ZE k ZY k--zt b=cr Zg,i0=az Zm==k&&b<m;
za s=l Za;s ZY s--)za t=l Zd;t ZY t--zt r=h+D*k+s*w+t Z0 get Zx(Z5){F iL[D*(k+1)+h+x*w+y]+(i0?am[cp(b,i,x,j)]+am[cp(b,j,y,i)]:0LL zl Zy z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&b6 Zg.cd(a Za[s])&&c1[a Za[s]]Zd<=t)z zP z,get(s Zo t)+da(k Ym,t Zt t<l Zd&&b6 Zg.cd(a Zd Zh)&&c1[a Zd Zh]Za<=s)z zP z,get(s,t+1)+da(k,j,t,i,s zz iL[r]=z YW zN}qk bS{ll aB;U key;J qJ,aS;};ZP bS>bU={{0,0,0,-1}};J ht zP n0+2,19);zU index(ZN ht);ZP pair<ll,J>>cL={{0,0}};J eB ze ql(!cL zV){pop_heap(cL zy cL.qo(zz qe[f,g]=cL.back zm cL.pop_back Zi bU[g].qJ<0 zr bU[g].qJ=~bU[g].qJ YL(++eB&255)&&zN bS qp=bU[g];J x[Q],k zR dv ze ZF q Yx)x Za=Ye key/bN Za%(l Za+1),k+=x Za,dv+=o Za[x Za]zG k==n0){res=al Z9(k)res.a[p[--k]]=~bU[g].qJ,g=bU[g].aS;zx}ZF q Yx)zb x Za<l Za){J y=a Za[x Za]YL b6 Zg.cd(y)zr qf ok ZJ zE<q YU)zb x Zd<c1 Zf Zd)ok=Y;zI ok zr U key=Ye key+bN Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z9(index ZM&&bU[index ZM].key!=key)h=(h+1)&((ZN ht)-1)Zy cY=Ye aB+zW dv+qC Zg)*V Zf.p+zW bQ Zg)*V Zf.o YL index ZM zL bU zp>=200000){F Y;}index ZM=bU.qv zm bU.qg({ZV 60,key,0,0}zl J id=index ZM;ZI u=bU[id]zG u.qJ<0||u.aB<=cY zr u={cY,key,y,g};J z0=k+1==n0?m:cr[k+1],h0=D*(k+1)Zy hT=cY*(q-1)+g8[z0]zd x Za Zs z zo z<q;z++)zE<z YU)hT+=iL[h0+iC Z4 Zd+x Z4*(l Zd+1)+x Zd];--x Za Zj cL zp>=450000 zg cL ZW(-hT,id);push_heap(cL zy cL.qo()zl}F Y;}ll ar,eL;J hZ,fP Yl i2(ZX p,X qo zt m=p.qv Zi m<=1)zx
J qB Ze,qC Ze,bQ Ze,lo Ze,hi Ze;bJ all;YQ)qB[Yi Za]=i Zs i:p)all zQ Yi Za);U qM zR random=37499816439ULL ZZ m zK{zn Yi[p Zd],l=Zb l,r=Zb r;bf Zc zY ZO:Zb aV)zb YG(y))bf Zc zQ y);qz l zj l,qB Zf+1)Zs y:Zb suc)zI YG(y))r zP r,qB Zf-1);lo Zc=l;hi Zc=r zJ t ze t<m zd t)zb l<=p Zh&&p Zh<=r)b6 Zh zQ x)Yw<<13 Yw>>7 Yw<<17;bR Zc=random;qM^=random;}J o zR w ze YQ)zI YG(Yi Za))w+=V[Yi Za].p Ys 1,t ze i zc zw zn Yi Za Zj YG(x)){qC Zh=o;bQ[t++]=w;}qz o+=Zb o,w-=Zb p;}ac q zG h2(p,qC,bQ,qo,q))goto fZ;{bJ jq Ze={}zJ z:p Yq Yi Z4 zJ h:p){zn Yi ZM Zj y==x||hi Zc>hi Zf||b4 Zc Zf||b4 Zf Zc zr qf ok=qn Zs a:V Zf.suc)zb YG(a)&&!aK Zc Z8&&lo Z8<=hi Zc){ok=Y;qm;}zI ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zy d=zW V Zf.o)*Zb p-zW Zb o)*V Zf.p zG a<0||b<0 zL d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zt gG=YG(t)?lo Zh:qB Zh,bX=YG(t)?hi Zh:qB Zh Zj bX>max(lo Zc,lo Zf)&&gG<hi Zc)d+=zf 0LL,zW a)*V Zh.p+zW b)*V Zh.o zl}zb d>0||(d==0&&x<y))jq Zf zQ x Yr zN}qk gd{bJ an;U h;J bp Zy val;};ZP gd>a,b;ZP qq>trace;qS J d9[ZN 17];J qw Ze;a.assign(1,gd{all,qM,0,0});trace Zz za t ze t<m zd t){qw Zh=trace.qv Zi qw Zh>12000000 zg qY(d9,0,qD d9);b Zz zE<(J)a zp zK{zI(++ar&63)&&zN ZI u=a Zd;bJ aN Zs z ze z<8 zd z){U f=u YV.a Z4&b6 Zh.a Z4 Z9(f Yq z YJ(f);f&=f ZE zI u YV.aR(bf Zf))aN zQ y zl}za z ze z<8 zd z){U f=aN.a Z4 Z9(f){
J y=z YJ(f);f&=f-1 zG aN.aR(jq Zf))qa zd eL Zy qh=u.val+zW u.bp+qC Zh)*V Zf.p+zW bQ Zh)*V Zf.o;bJ an=u YV;an.gN(y);U h=u.h^bR Zf;J id=h&131071 Z9(d9[id]){ZI v=b[d9[id]-1]zG h==v.h&&!memcmp(&v YV,&an,qD an)zC id=(id+1)&131071;}zI d9[id]zL b zp==65536 zg b.qg({an,h,u.bp+V Zf.o,ZV 61});d9[id]=b.qv zm trace.qg(0 zl J k=d9[id]-1 zG qh<b Zg.val)b Zg.val=qh,trace[qw Zh+k]=(j<<9)|y zu}zb b zV zg a.swap(b zl q=al Zs i=m-1,k ze i ZY--zw qq h=trace[qw Za+k];Y0[p Za]=h&511;k=h>>9 zu fZ:q.qI zm J aI Ze zY ZU Y0 Za zG x<1||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zI aI Zf zg aI Zc zo}zb q.c<al.c){qp=q;qQ(zl zx}qt fl(zB ZP ZP J>>be(1);YQ)be Zn.qg(i)Z9(!be zV Yo<qo){qe p=qN(be.back(zz be.pop_back zm J m=p zp,a zR b zR ah ze ZF m ZC zt lo=n,hi ze zH YH j<m zK{ZI v=V[Yi[p Zd]];lo zP lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZQ]zC zb j+1<m&&hi>=p[j+1]zr J d zP j+1-i,m-ZG+i z2 d>ah)ah=d,a=i,b=j+1 YW ah){be ZW(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);be.qg(qN(p)ZS{++hZ ZZ m zK b6 Zd zY fP+=i2(p,qo zl}}}qd iK{J cI ze qf bw(Z5){F Zb r<V Zf.l||(aK Zc&b4 Zf).any(zl qt fl(){zO){cI+=erase_if(Zb suc,[&](J y){F bw(x,y zl);erase_if(Zb aV,[&](J y){F bw(y,x zl zl}}qd SP{qk bg{J O,P;zU v;};J i6,jc,fk,gY Yl qC(qb bg&a,qb bg&b){F zW a.P)*b.O>zW b.P)*a.O;}ZP ZP J>>b7(Zw an,qf gK){ZP ZP J>>z Z9(an.any()){size_t x=an._Find_first zm an.qH(x);z ZW(1,x);ZI v=z.back zm for(size_t i ze i<v zp zM
J u=v Za Z0 qu=b4 Zk|aK Zk;qu=(gK?qu:~qu)&an;an^=qu;for(size_t y=qu._Find_first zm y<N;y=qu._Find_next(y))v.qg(y);}}F z;}

qf h6(ZX v,ZP bg>&out,zB J n=v.qv Zi n>14 Ya aQ=ZN n;zU O(aQ),P(aQ),hj(aQ),jw(aQ);ZP ll>val(aQ);J qu Ze zY ZF n ZC)zE<n zK zb b4[v Za][v Zd])qu Za|=ZN j Zs m zo m<aQ zd m YX zi m),r=m^(ZN j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hj[m]=hj[r]|qu Zd;}za fs=aQ ZE fs;){zb zN J aL Zp m=fs;m;m=(m-1)&fs)zI(hj[m]&fs&~m)){zI aL||zW P[m])*O[aL]>zW P[aL])*O[m]||(zW P[m])*O[aL]==zW P[aL])*O[m]&&zs(qq)m)<zs(qq)aL)))aL=m;}zI aL zg za m zo m<=aL zd m)zb(m&~aL)==0){ll w=ZV 62;J bG=-1 Zs x=m;x;x&=x-1 YX zi x z2 qu Zd&m zr J q=m^(ZN j)Zy z=val[q]+zW V[v Zd].o)*P[q]zG z<w){w=z;bG=j zu val[m]=w;jw[m]=bG;}bg a{O[aL],P[aL],{}}Zs m=aL;m;YX jw[m]zG j<0 zg a.v.qg(v Zd);m^=ZN j;}ZD qg(qN(a zz fs^=aL;}++gY;zx}qf bj(ZX en,ZP bg>&out,zB zb zN++fk zG en zp==1){zn en Zn;ZD qg({Zb o,Zb p,{x}});zx}Zw qu zJ x:en)qu zQ x)Z0 z=b7(qu,qn)Yl ce=z zp>1;zI ce){z=b7(qu,Y z2 z zp==1)F h6(en,out,qo);sort(z zy z zS[](ZX a,ZX b){F aK[a.front()][b.front()];})zd jc;}qz++i6;for(Zq v:z){ZP bg>p YL bj(v,p,qo)zg for(ZI j:p){ZD qg(qN(j zz ql(!ce&&out zp>=2&&qC(ZD back(),out[out zp-2])){bg b=qN(ZD back(zz ZD pop_back zm ZI a=ZD back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zS b.v zy b.v.qo(zz}}}zb ce)stable_sort(out zy out zS qC);zx}

J er zR et zR dC zR es ze X fj ze qf dD(ac&q,zB++er;X t0=zh;J qB Ze,cnt Ze,rem Ze zY ac t{}Zs zk<=n Yx Yq Y0 Za zG y<1||y>n zg qB Zf YH}za x zo x<=n;x++){cnt Zc=J(Zb aV zp)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zN J L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0+1)++L;J bG ze zH zo j<=n YU)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bG||qB Zd<qB[bG]))bG=j;zI bG zg t.a[t0]=bG;cnt[bG]=ZE--rem[V[bG].r]YY V[bG].suc)--cnt Zf;}J at Ze zY YQ Yq t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aV)zI at[v]zg at Zf YH}t.qI()zd et;fj+=zh-t0;es+=equal(t.a Zo t.a+n Zo Y0+1 z2 t.c>B zg++dC;q=t;zx}

qf i4(ac&q,zB zU z(n);iota(z zy z zS 1);ZP bg>eO;zI bj(z,eO,qo)Ya p zR at Ze zY for(Zq b:eO)za x:b.v){at Zc=++p;Y0[p]=x;}zb p!=n zg zO zL at Zc<Zb l||at Zc>Zb r)F dD(q,qo)YY Zb suc)zb at Zc>=at Zf zg}q.qI zm zx}qt dF(zL n<20)F;ac z zG i4(z,zh+.028)&&z.c<=B){qp=z;qQ(zl}}

J main(){read zm al.c=ZV 62;construct(0. z2 n>1){ZF 65536 ZC)gU Za=log((i+.5)/65536.);ZF 8&&(!aj||i<2)ZC)construct(fu()*.25 z2!aj)SP::dF zm zI aj){dI::fM zm construct(0.,qn);zI aj){qp=al;gs(bP*.8 zl zI aj)hs::aC(bP*.81 z2!aj)iJ::fl(bP*.26);zI aj)iG::find(bP*.68 zl qp=al;YC zI aj)eF(zh,bP,qn)Zj aj Yo+.002<bP){iK::fl zm qp=ah;YC hX(Q+n*85000.);X fr=.09;e6 zm X bc=zh;eF(bc,bc+(bP-bc)*fr,Y);fI(bP zl}zv res=aj?bl::dm(ah):al;

YQ)printf("%d%c",res.a Za," \n"[i==n]zl
