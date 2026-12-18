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
#define Zi [u]
#define Zj ;zb
#define Zk [b]
#define Zl [0]
#define Zm ze za
#define Zn zB zb
#define Zo qb qe&
#define Zp =read zm
#define Zq ;za
#define Zr out.
#define Zs ;ll
#define Zt .qg()
#define Zu +1.e-13
#define Zv long long
#define Zw bitset<N>
#define Zx =[&]
#define Zy zF<=n/8 zL za k zo k<256 zd k zu i=j*8+zi k
#define Zz a.a
#define ZA eD*jitter zm zb
#define ZB zd i
#define ZC zE<
#define ZD =qn;
#define ZE -1;
#define ZF j-1
#define ZG .qg
#define ZH za s ze s<=
#define ZI qe&
#define ZJ [h]
#define ZK <-zY S/2
#define ZL za k ze k
#define ZM 1<<
#define ZN .clear zm
#define ZO za y
#define ZP qc<
#define ZQ i-1
#define ZR ;zF<
#define ZS zl qy
#define ZT zX po
#define ZU z4 zn
#define ZV 1LL<<
#define ZW .emplace_back
#define ZX qb zV&
#define ZY >=0;
#define ZZ ;qe
#define Z0 +1;
#define Z1 &&zh
#define Z2 zs a,
#define Z3 zg J
#define Z4 zK i=
#define Z5 zI zo j<
#define Z6 d8()&
#define Z7 [z]
#define Z8 J x,J y
#define Z9 D>0?
#define Ya ;qf
#define Yb ;i++
#define Yc make_unique<array<array<i0,2>,N
#define Yd [a]
#define Ye ;qm
#define Yf zd k
#define Yg u.b=u.
#define Yh st.
#define Yi qp.
#define Yj qb J
#define Yk as zQ as,
#define Yl al.a
#define Ym [d]
#define Yn ={},
#define Yo ,i,s,j
#define Yp (bc-qw)/(qo-qw);
#define Yq zu y=
#define Yr zl zb
#define Ys qy zb
#define Yt J i,J
#define Yu bc=zh zG bc>=qo
#define Yv bW+l,bW+p z1 fg
#define Yw =i;
#define Yx ;random^=random
#define Yy ,0,
#define Yz *aa
#define YA zE zc i
#define YB ba<Y>(ad,ad+t,ad+u);qy za u
#define YC ab&out,
#define YD <=qo zd
#define YE ;qj
#define YF ze J
#define YG qI zm
#define YH p[a+1]
#define YI n+1-
#define YJ bO>0?
#define YK all.cg
#define YL ;j++
#define YM *p=zq
#define YN *64+qs
#define YO !as zC J qo zQ
#define YP zG!
#define YQ template<qf reverse>qi qt
#define YR beta*max(-250000,zf 0,qM)
#define YS +=100.*(exp(ah)-exp(a5))/
#define YT zH i
#define YU qi J
#define YV q.c
#define YW bV::
#define YX .an
#define YY zv zb
#define YZ zu j=
#define Y0 ze ll
#define Y1 zK y:
#define Y2 q.a
#define Y3 k-1
#define Y4 f.qQ.
#define Y5 [v]
#define Y6 J a,J
#line 16 "RibbonTally-pass1.cpp"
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
#define qi inline
#define qj struct
#define qk count
#define ql break
#define qm while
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
#define qy else
#define qz constexpr
#define qA include
#define qB rank
#define qC before
#define qD sizeof
#define qE nth_element
#define qF assess
#define qG release
#define qH second
#define qI reset
#define qJ last
#define qK left
#define qL prev
#define qM weak
#define qN hash
#define qO right
#define qP base
#define qQ move
#define qR span
#define qS memcpy
#define qT retain
#define qU static
#define qV using
#define qW high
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
#define zs qb ab&
#define zt __builtin_popcount(
#define zu ){J
#define zv ;}}
#define zw =0,
#define zx F qn;
#define zy i){
#define zz .000002*
#define zA .qx(),
#define zB ));
#define zC )ql;
#define zD X qo){
#define zE za i ze i
#define zF za j ze j
#define zG ;zb
#define zH za zk zc
#define zI za j
#define zJ zb!
#define zK ;za
#define zL zd j)
#define zM ){zb
#define zN zd zy
#define zO zh>=qo zg
#define zP za x zo x zc x
#define zQ =zf
#define zR .set(
#define zS zm zb
#define zT .qo(),
#define zU t zo t zc t
#define zV qc<J>
#define zW .empty()
#define zX ll(
#define zY ac::
#define zZ ={};
#define z1 +1,
#define z2 +1)
#define z3 zI zo j zc j
#define z4 zH zy
#define z5 )zG
#line 16 "RibbonTally-short.cpp"
qV qd std;qV ll=Zv;qz J N=508;X bR=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qd hL{char eV[ZM 16];zn 0,y ze YU qr(zM x>=y){x ze y=(J)fread(eV,1,qD eV,stdin z5!y)F 0;}F eV[x++];}ll read(qf f=Y zu c=qr zm qm(c<=32&&c)c=qr zm ll a ze qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yr f zu k=1000;a*=k zG c=='.'){c=qr zm qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zv uint64_t dK=14536031621304249141ULL;qi uint32_t d8(){dK^=dK<<7;dK^=dK>>9;F(uint32_t)dK;}YU aT(J n){F J((uint64_t(d8())*n)>>32 zl qi X fA(){F(d8()+.5)*0x1p-32;}qj aN{J g,e;};qi aN operator+(aN a,aN b){F{a.g+b.g,a.e+b.e};}qi aN operator-(aN a,aN b){F{a.g-b.g,a.e-b.e};}qj eI{J l,r,o,p;zV aV,suc;};J n,m Zs B,dM;X bq;eI V Ze;J Q;aN E Ze Ze;J b2 Ze,nt;Zw bY Ze,aL Ze;J dl Ze YE ab{J a Ze zZ ll c YF g zw e ze qt qF(){c=dM;g=Q;e Y0 o ze ZU a Za;c+=o*Zb p;o+=Zb o;aN s=E[a[ZQ]]Zc;g+=s.g;e+=s.e zv X qg()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bq-zz e zv qp,af,al;X ah=-1e60 Ya aj=Y;qt read(){qV hL::read;n Zp ll L Zp B Zp bq=1./B;z4 Q+=read(1);eI&h=V Za;h.o Zp h.p Zp dM+=L*h.p+read()*h.o;}YT)z3)E Za Zd.g=read(1);YT)z3)E Za Zd.e=read(1);m Zp za zk<=m ZB zu u=read(),v Zp V Zi.suc.qh(v);V Y5.aV.qh(u zl J cnt Ze;z4 V Za.l Zp V Za.r Zp zJ(cnt Za=(J)V Za.aV zp))b2[nt++]Yw}ZC n zN zn b2 Za;Zb l zj Zb l,1+(J)bY Zc.qk(zB ZO:Zb suc){V Zf.l zj V Zf.l,Zb l z2;bY Zf|=bY Zc;bY Zf Zc=qn YP--cnt Zf)b2[nt++]=y zv
za i=n ZE i ZY--zy zn b2 Za;Zb r zQ Zb r,n-(J)aL Zc.qk(zB ZO:Zb aV){V Zf.r zQ V Zf.r,Zb r-1);aL Zf|=aL Zc;aL Zf Zc ZD}++dl[Zb r]zv qt qT(){zb Yi c<al.c)al=qp zG Yi c<=B){X v=qp ZG zS v>ah){aj ZD af=qp;ah=v zv}qd dN{qj hC{J u,d7 Zs e9;}YE hF{ZP hC>dP[N+2];J ff[N+2],cs[N+2],q[N+2];qU qz J S zw T=N;qt dq(Z8,ll as){dP Zc.qh({y,J(dP Zf zp),as});dP Zf.qh({x,J(dP Zc zp)-1,0}zl qf bfs(){qY(ff Yy qD ff);ff Zl zo q Zl YF h zw t zo qm(h<t){zn q[h++];for(ZI a:dP Zc)zb a.e9>0&&!ff[a.u])ff[a.u]=ff Zc z1 q[t++]=a.u;}F ff[T];}ll push(J x,ll as){zb x==T)F as zK&k=cs Zc;k<(J)dP Zc zp Yf){hC&a=dP Zc Zg zG a.e9>0&&ff[a.u]==ff Zc z2{ll z=push(a.u,zf as,a.e9 Zn z>0){a.e9-=z;dP[a.u][a.d7].e9+=z;F z zv}ff Zc ze F 0;}qt ft(){qm(bfs()){qY(cs Yy qD cs)Ye(push(S,ZV 60)>0){}}}};hF gw;J c4 Ze,cX;X pr Ze;qt fv(ZX s){ll O zw P=0 zd cX Zq x:s)O+=Zb o,P+=Zb p,c4 Zc=cX,gw.dP Zc.clear zS s zp>1){gw.dP Zl ZN gw.dP Ze ZN za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gw.dq(0,x,z);Ys z<0)gw.dq(x,N,-z)Y1 Zb aV)zb c4 Zf==cX)gw.dq(x,y,ZV 58 zl gw.ft zm zV a,b zK x:s)(gw.ff Zc?a:b).qh(x);zJ a zW&&!b zW){fv(a);fv(b);F zv X f=5.*P/(O+5.*P)zK x:s)pr Zc=f;}qt fS(){zV all(n);iota(all zA all zT 1);fv(all zl}qf jw(J l,J r,zD J k=r-l+1 zG k<2||k>20 Z3 id Ze Yn pr[21]Yn ok[21]zZ J a[21];ZC k zN zn zq[l+i];a Za=x;id Zc=ZM i;}ZC k zN zn a Za Y1 Zb aV)pr Za|=id Zf ZR k zL zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZM i;}
Yj L=ZM k;qz ll gt=ZV 61;qU ll f[ZM 20];qU J f5[ZM 20];qU qq char cw[ZM 20];fill(f z1 f+L,gt);f Zl ze f5 Zl Zm s ze s<L-1 zd s)zb f[s]!=gt zM(s&8191)==0 Z1>qo Z3 v=ok[zt s)]&~s Ye(v YZ zi v);v&=v-1 zG pr Zd&~s zr J t=s|(ZM j);eI&h=V[a Zd]Zs g=f[s]+zX f5[s])*h.p zG g<f Zh){f Zh=g;f5 Zh=f5[s]+h.o;cw Zh=j zv}zb f[L-1]==gt Z3 z=L-1 Z4 r;i>=l;--i YZ cw Z7;z^=ZM j;zq Za=a Zd;}zx}qt gD(X qo zu hg zw l zo za zk<=n Z1<qo zN hg zj hg,V[zq Za].r)Zj hg==zy jw(l,i,qo);l=i+1 zv Yi qF zm qT(zl qd bg{qV Bits=Zw;qV U=uint64_t YE Lot{U free[8]{},aI YF qr Ze,qL Ze,qW zw aZ zw qB ze qt open(){qr Zl zo za zU){qr Zh=t Z0 qL Zh=t ZE J q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qL[n+1]=n;}qt put(J x){J q=x>>6;U az=free[q]&(~U(0)<<(x&63 zB zJ az){U qu=aI&(~U(0)<<(q+1 zB zJ qu){qW=n Z0 F;}q=qs(qu);az=free[q];}J j=q YN(az);free[q]^=az&-az YP free[q])aI^=U(1)<<q;qW zj qW,j z5 j<=aZ){--qB zG j==aZ)aZ=qL Zd;}qr[qL Zd]=qr Zd;qL[qr Zd]=qL Zd;}J qw(J d zM d<=0)F 1 Ye(qB<d)++qB,aZ=qr[aZ]Ye(qB>d)--qB,aZ=qL[aZ];F aZ+1 zv;Bits bG(Yj*et,J k zM k<1||k>n)F{};J l=1,r=YI k;Bits ir,aV,dF;ZC k zN zn et Za zG ir Zc||aV Zc)F{};l zj l,Zb l-i);r zQ r,Zb r-i z5 l>r)F{};ir zR x);aV|=bY Zc;dF|=aL Zc;}aV&=~ir;dF&=~ir zG(aV&dF).any())F{};J bp Ze{},link Ze{};YT)zJ ir Za zM aV Za)l zj l,V Za.l z2 zG dF Za)r zQ r,V Za.r-k);J d=aV Za?1:V Za.r;link Za=bp Ym;bp Ym Yw}zb l>r)F{};Lot p;p.open zm J m zw delta Ze{}zK b zo b zc b){
zI=bp Zk;j;j=link Zd){p.put(dF Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YP m||p.qW<h zr
#line 77 "RibbonTally-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YP v&&t>=l)ans zR t zl F ans zv qd hI{qz J K=20;qV U=qq;J qK Ze,qO Ze,cV Ze Ze,c7 Ze[K],c9 Ze[K],aA Ze,c0 Ze Zs ar,eR,cb;J width Ya gf(zD z4 zJ(i&31)Z1>qo zg qe bG=bg::bG(&i,1 z5 bG.none()Z3 a=1,b=n Ye(!bG Yd)++a Ye(!bG Zk)--b;qK Za=a;qO Za=b;}fill(dl,dl+n z1 0);z4 V Za.l=qK Za;V Za.r=qO Za zd dl[qO Za];}zx}ll eh[K][2][1024];qi ll at(J s,J c,J j){F cV[c7[s][c]][c7[s]Zd];}qf bj(zD width YF id Ze Yn qP Ze Yn used ze fill(aA,aA+n z1 0);fill(c0,c0+n z1 0)zK zU){zP)zb Zb l==t zu h=zi~U(used Zn h==K){width=K Z0 F Y;}width zj width,h z2;id Zc=h;used|=ZM h;zI=t;j<=Zb r zL c7 Zd ZJ=x;c0[Zb r]|=ZM h;}aA Zh=used;used^=c0 Zh;}zb zh>qo||!width zg ll lower=dM;YT)Z5 i zL{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J af=(aL Za Zd||V Za.r<=V Zd.l)?u:(aL Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=af;cV Za Zd zj 0,u-af);cV Zd Za zj 0,v-af Yr lower>B zg Yj qv=ZM width,az=width/2,lo=ZM az,hi=qv>>az;J cA[K+1]Yn bk zw fW ze zV key(qv)ZR qv zL key Zd=cA[zt j)]++zK zU){fW+=zt c0 Zh);qP Zh=bk;bk+=cA[t-fW];}zb zh>qo zg qz ll gt=ZV 61;ZP qq char>dV(bk);ZP ll>am[]={ZP ll>(qv,gt),ZP ll>(qv,gt)};zV aI[2];am Zl Zl=lower;aI Zl.qh(0)zK zU zM zh>qo Z3 a=(t-1)&1,b=1-a;aI Zk ZN ll constant[K]zK h ze h<width zd h)zb aA Zh>>h&1){zn c7 Zh ZJ,q Zm y:Zb aV)zb V Zf.r>=t)q|=ZM id Zf;c9 Zh ZJ=q Zs z ze z3)zb V Zd.r>=t)z+=cV Zc Zd;constant ZJ=z;Z5 lo zL eh ZJ Zl Zd=eh ZJ Zl[j&(ZF)]+at(t,h,zi j zB
Z5 hi zL eh ZJ[1]Zd=eh ZJ[1][j&(ZF)]+at(t,h,az+zi j)zl za s:aI Yd){zJ(++ar&8191)Z1>qo zg ll qg=am Yd[s];am Yd[s]=gt;J ai=aA Zh&~s,cT=ai&c0 Zh zG cT zM cT&(cT-1)zr ai=cT;}qm(ai){J h=zi ai);ai&=ai-1 zG c9 Zh ZJ&~s zr J qr=(s|(ZM h))&~c0 Zh zd eR Zs v=qg+constant ZJ-eh ZJ Zl[s&(lo-1)]-eh ZJ[1][s>>az]zG v>B){++cb;qa;}zb v>=am Zk[qr]zr zb am Zk[qr]==gt)aI Zk.qh(qr);am Zk[qr]=v;dV[qP Zh+key[qr]]=h YY aI Zk zW zg}ab q=qp;J s Zm i=n;i;--i zu h=dV[qP Za+key[s]];Y2 Za=c7 Za ZJ;s=(s|c0 Za)^(ZM h zl q.qF zS s||YV!=am[n&1]Zl||YV>B Z3 qB Ze zZ ZU Y2 Za YP x||x>n||qB Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ qB Zf zg qB Zc Yw}qp=q;qT zm zx}qt aE(zD zJ gf(qo))F;qp=al;gD(qo z5!aj)bj(qo zl}X a8 Ze;qt construct(X cC,qf iso=Y zu cnt Ze,rem Ze zZ X iZ Ze Zs O Ze,P Ze Z4 n ZE i ZY--zy zn b2 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qv zm ZI s=Zb suc Zj s zp>1)sort(s zA s zT[&](Yt j){F O Za*P Zd<O Zd*P Za;})Zq y:s)zb V Zf.aV zp==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a8 Zc=iZ Zc=5.*P Zc/(O Zc+5.*P Zc)+cC*(fA()-.5 z5 iso)iZ Zc=dN::pr Zc+cC*(fA()-.5);rem Zc=dl Zc;}za zU zu ax=t,q ze qm(ax<n&&(q+=rem[ax])<ax-t z2++ax;X key=-1.e80;J x ze z3)zJ cnt Zd&&V Zd.l<=t&&V Zd.r<=ax&&iZ Zd>key){x=j;key=iZ Zd;}
#line 118 "RibbonTally-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bB Ze,a9 Ze;J sl Ze,sr Ze;aN cP Ze;J gE Ze;YU le(J x){J v=bB Zc zG v)F v;v=Zb l Y1 Zb aV)v zj v,ix Zf z2;F bB Zc=v;}YU ri(J x){J v=a9 Zc zG v)F v;v=Zb r Y1 Zb suc)v zQ v,ix Zf-1);F a9 Zc=v;}qi qt bE(J l,J r,qf qI=Y zu*a=zq Z4 l;i<=r zN zn a Za;eI&h=V Zc;ix Zc Yw po Za=po[ZQ]+h.o;pp Za=pp[ZQ]+h.p;sl Za=i-h.l;sr Za=h.r-i;cP[ZQ]=E[a[ZQ]]Zc;zJ qI){za u:h.aV)a9 Zi Zm u:h.suc)bB Zi ze}}cP[r]=E[a[r]][a[r+1]];}qt qI(){qY(bB Yy qD bB);qY(a9 Yy qD a9);bE(1,n,qn zl qi qf shift(J b,J c,J d){zJ d)zx J*z=d>0?sr:sl;J h=abs(d);zI=b Z0 j<=c zL zb z Zd<h zg zx}qi qf jJ(Y6 b,J d){zb b==a z2 F ri(zq Zk)>=d Z4 b;i>a;--zy zb sr Za<d-b zg zI:V[zq Za].suc)zb ix Zd>b&&ix Zd<=d zg}zx}qi qf d7(Y6 c,J d){zb c+1==d)F le(zq Ym)<=a+1 Z4 c Z0 i<=d zN zb sl Za<c-a zg zI:V[zq Za].aV)zb ix Zd>a&&ix Zd<=c zg}zx}qj cG{J a,b,c,d Zs dc;aN dx;qi qf ok()qb{zb b==c zM b-a<=d-c)F jJ(a,b,d)&&shift(c,d,a-b);F d7(a,c,d)&&shift(a,b,d-c zl F jJ(a,b,d)&&d7(a,c,d)&&shift(b,c,d-c-(b-a)zl qi qt g0(zu YM zG b==c){dx=E[p Yd][p[b+1]]+E[p Zk][p[d+1]]+E[p Ym][YH]-cP Yd-cP Zk-cP Ym;dc=ZT Ym-po Zk)*(pp Zk-pp Yd)-ZT Zk-po Yd)*(pp Ym-pp Zk ZS{dx=E[p Yd][p[c+1]]+E[p Ym][p[b+1]]+E[p[c]][YH]+E[p Zk][p[d+1]]-cP Yd-cP Zk-cP[c]-cP Ym;dc=ZT Ym-po Zk)*(pp Zk-pp Yd)-ZT Zk-po Yd)*(pp Ym-pp Zk)+ZT Ym-po[c])*(pp[c]-pp Zk)-ZT[c]-po Zk)*(pp Ym-pp[c]zl}qi qt apply(zu YM;zn b-a,y=c-b,z=d-c;
zJ y zM x<=z){qS(gE,p+a z1 x*4);memmove(p+a z1 p+b z1 z*4);qS(p+a+z z1 gE,x*4 ZS{qS(gE,p+b z1 z*4);memmove(p+a+z z1 p+a z1 x*4);qS(p+a z1 gE,z*4 zl}Ys x==z){za zk<=x ZB)swap(p[a+i],p[c+i]ZS{qS(gE,p+a z1 x*4);qS(gE+x,p+c z1 z*4);memmove(p+a+z z1 p+b z1 y*4);qS(p+a z1 gE+x,z*4);qS(p+c+z-x z1 gE,x*4 zl Yi g+=dx.g;Yi e+=dx.e;Yi c+=dc zG y&&x==z){J u=po Zk,v=pp Zk;bE(a z1 b);u=po Zk-u;v=pp Zk-v zK k=b Z0 k<=c Yf){po Zg+=u;pp Zg+=v;}bE(c z1 d);}qy bE(a z1 d zl};X aa zo J gg Ze,hw Ze Ze;qt ik(X aq){X s zw s2 YF qk ze z4 qe h Zx(J j){F E Za Zd.g-aq*zz E Za Zd.e;};J t ze z3)zb i!=j&&!bY Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r z2{zb aL Za Zd&&(aL Za&bY Zd).any()zr hw Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qk;}sort(hw Za,hw Za+t,[&](Z8){F h(x)>h(y zl);gg Za=t;}zb qk)aa zj 50.,sqrt(max(0.,s2/qk-(s/qk)*(s/qk)))zl YU cZ(J h zu t=Z6 7 Zj t<2)F h zG t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aT(h zl YU length(){F 1+zi(Z6 0x3fff)|0x4000 zl qi qf gd(cG&u,J fZ){J i=1+aT(n),x=zq Za zG fZ<4){qf h4=Z6 1;J h=h4?ri(x)-i:i-le(x z5 h<1 Z3 j=1+aT(cZ(h Zn h4){u.a=i ZE Yg c Yw u.d=i+j;}qy{u.a=i-j ZE Yg c=i ZE u.d Yw}zb fZ>=2&&j>1){zb h4)u.c=u.d ZE qy Yg a+1 zv Ys fZ<8 zM i==n Z3 j=i+1+aT(cZ(n-i zB u.a=i ZE u.d=j Zj fZ<6 zM Z6 1)u.c=u.b zQ i+length()-1,ZF);qy Yg c zj i,j-length()ZS{J l=length(),r=(Z6 1)?l:length zS l+r>j-i+1 zg Yg a+l;u.c=u.d-r zv qy{J k=gg Zc YP k Z3 v=hw Zc[aT(zf k,8+aT(48)))];J j=ix Y5 zG i+1==j zg
J t=length zS i+1<j zM Z6 1){u.a Yw Yg c=j ZE u.d zQ n,j+t-1 ZS{u.a zj 0,i-t);Yg c Yw u.d=ZF zv qy{u.a=j ZE u.d Yw Yg c=(Z6 1)?zf ZQ,j+t-1):max(j,i-t zl}zx}ll iO zw ih zw fK ze X g7[65536];qt eL(X qw,X aD,qf am){zJ(aD>qw))F;X dX=am?2.5e8:aa*.65;X fy=am?4e4:aa*.038 zK hW ze zd hW){X f=(zh-qw)/(aD-qw z5!(f<1.)zC X T=dX*pow(fy/dX,f)zK k ze k<4096 Yf){cG v zd iO YP gd(v,aT(am?8:12))||!v.ok())qa zd ih;v.g0 zm zJ am&&Yi c+v.dc>B zr X eY=am?-X(v.dc):v.dx.g-max(Yi g,1000)*(zz v.dx.e+v.dc*bq)Zj eY<0&&eY<T*g7[Z6 65535]zr v.apply()zd fK;qT zS am&&aj)F zv}alignas(64)J W Ze Ze,aO Ze;X aq;qd hN{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zs y0 Ze Ze;qt load(){za x zo x<=n;x++zu a zw b Y0 z Zm zk<=n Yb)zb i!=x zu c=V Za.o*Zb p,d=Zb o*V Za.p Zj bY Zc Za||V Za.r<=Zb l){++a;}qy zJ aL Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zQ a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yd=z Zq t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zv ll i7(Z8){J a zj lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z5 a>b)F ZV 55 Ye(a<b zu t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z0 qy b=t;}J d=aL Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Yd+y0 Zf[a+1]-d zl}J wk Ze Ze;qt ie(){aq zj Yi g,1);J u Ze Yn v Ze zZ qU qf good Ze Ze;zP)za t ze t<gg Zc zd t)good Zc[hw Zc Zh]=qn Zq x ze x zc x)ZO ze y zc y)W Zc Zf=E Zc Zf.g-lround(zz aq*E Zc Zf.e);hN::load zm
za x zo x<=n;x++)zF<gg Zc YL Yq hw Zc Zd;wk Zc Zf=lround(zf aa*.47,hN::i7(x,y)*(aq*bq*.22)zB W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zP zu a Ze,t Zm y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zu h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zB u Zc=a ZJ zv ZO zo y zc y zu a Ze,t ze zP)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zu h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zB v Zf=a ZJ zv}u Zl=-accumulate(v z1 v+n z1 0)/n;v Zl=-accumulate(u z1 u+n z1 0)/n zK x ze x zc x)ZO ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cC[8192];qi X jitter(){uint32_t u=d8(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cC Zd;}Zv cI,ef,imps,aB;J eb[11]Ze,f1=760,fx=97,jd zo

qt fe(){za h ze h<=10 zd h)zP)eb ZJ Zc=h==10?n:zf n,2+J(f1*(.22+h*.17)/x)zl J dQ=1,fL=645,aH zw eN=5;X eO=.16,gQ=.395 Zs eM zw eP zw eQ ze qj Arm{J floor Ze,qr Ze,hv Ze,ok Ze;}fM,gR;qd bV{J cS=7,qR=99,capacity=3;X bP=.85,cR=.10,dB=0.,bb=.95 Zs e5,fn,jh,gn,f8 YE hJ{J qk zw x[3],y[3];J cs(J j=0)qb{F j>=qk?-1:ix[x Zd];}J dw(J j=0)qb{F j>=qk?0:max(0,-W[x Zd][y Zd]zl X he()qb{qe v Zx(J zy F qX(dw(i)-cR Yz,0.,bb Yz zl;F bP*v(0 zl qf apply(qb cG&q,J&p zu*a=zq;J r[7],m zw qL=ZE qe key Zx(J j){F aO[a Zd];};ZC qk ZB zu z=ix[x Za]zG a[z+1]==y Za){++jh;r[m++]=z zG qL<0)qL=z;}qy++gn;}qf aF=qL>=0&&key(qL)+dB Yz<zf 0,key(p Zn aF){++fn;p=qL;}r[m++]=Y2;r[m++]=q.d;r[m++]=Y2+q.d-q.b zG q.b!=YV)r[m++]=Y2+q.d-YV;qk ze ZC m zN J z=r Za,v=key(z z5 z==p||v>=-cR Yz zr J j=qk zG j==capacity&&aO[x[ZF]]<=v zr zb j==capacity)--j;qy++qk Ye(j&&aO[x[ZF]]>v){x Zd=x[ZF];y Zd=y[ZF];--j;}x Zd=a Z7;y Zd=a[z+1]zd e5;}F aF zv;}qd ac{qz J S=ZM 23;J bc,iz[2]={51,51},bv[2];X ho[2]={.30,.08};YU code(J x){F(S/2-x)>>23;}YU jE(J zy F i!=bc;}YU ij(J&a,J&b,J&c,J&d,J m zu r=code(m),aA=jE(r z5!bv[aA])F-1 Zj m==a)a+=r*S;Ys m==b)b+=r*S;Ys m==c)c+=r*S;qy d+=r*S;F aA;}qj hH{J*where,qC;}YE hD{hH a[512];J used ze qt c4(J&x,J d){a[used++]={&x,x};x+=d;}qt iR(J b=0){qm(used>b){qe[p,v]=a[--used];*p=v zv qt dF(J&x zM x<-S/2 zu r=code(x),k=jE(r);c4(x,r*S);c4(bv Zg,-1 zl}};}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
qj eJ{J f[3],g[3],ha;X bz=0.,bx=0.,dZ,as Ya aw;qt cU(qb YW hJ&wait,qf jA,J k=0){ha=wait.qk;ZC 3 zN f Za=wait.cs(i);g Za zQ 250000,wait.dw(i)zl aw=(YW cS&2)&&(YW qR<0?ha||k<-1-YW qR:k<YW qR);bx=jA?YW bP:0.;dZ=YW cR Yz;as=YW bb Yz;bz=beta*max(g Zl+bx*qX(g[1]-dZ,0.,as),bx*as)+.01;}qi X dq(Y6 b,J c,J d,Z8,J z,J t=0 zu qL[2]Yn s ze ZC ha&&s<2 zN J h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qL[s++]=g Za;}J j zQ x,y),k zQ z,t),l zj j,k),m zQ max(x,y),max(z,t zB J jN=qX(-zf j,k)Yy 250000),jA=qX(-zf l,m)Yy 250000);J p zj{jA,zf qL Zl,jN),qL[1]});F beta*(max(0,qL Zl-jN)+bx*qX(p-dZ,0.,as)zl J ad;X beta,eD,dU;X ao,qH;cG qQ,bm;J qr,aG;qi qt c6(X h,Y6 b,J c,J d,J nx){zb h>ao){qH=ao;bm=qQ;aG=qr;ao=h;qQ.a=a;qQ.b=b;qQ.c=c;qQ.d=d;qr=nx;}qy{qH=h;bm.a=a;bm.b=b;bm.c=c;bm.d=d;aG=nx zv YQ ba(Y6 b,J d){++aB;J YM;zn W[p Yd][p[b+1]],y=W[p Zk][p[d+1]],z=W[p Ym][YH];J qM zQ x,zf y,z)),aC=-1 zG qM ZK){J jB ze aC=zY ij(x,y,z,jB,qM);qM zQ x,zf y,z Zn aC<0||qM ZK)F;}ll dc=ZT Ym-po Zk)*(pp Zk-pp Yd)-ZT Zk-po Yd)*(pp Ym-pp Zk z5 Yi c+dc>B)F;X h=x+y+z-aO[p Yd]-aO[p Zk]-aO[p Ym]-YR)-dU*dc+ZA aC>=0)h-=zY ho[aC]Yz zG aw&&h>qH-bz)h+=dq(a,b,b,d,x,y,z)Zj h>qH)c6(h,a,b,b,d,qM==x?a:qM==y?d:a+d-b zl YQ e4(Yt j){++aB;J YM;zn W[p[ZQ]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[ZF]][p Za],t=W[p Za][p[j+1]];J qM zQ zf x,y),zf z,t)),aC=-1 zG qM ZK){aC=zY ij(x,y,z,t,qM);
qM zQ zf x,y),zf z,t Zn aC<0||qM ZK)F;}ll dc=ZT Zd-po Za)*(pp Za-pp[ZQ])-ZT Za-po[ZQ])*(pp Zd-pp Za)+ZT Zd-po[ZF])*(pp[ZF]-pp Za)-ZT[ZF]-po Za)*(pp Zd-pp[ZF]z5 Yi c+dc>B)F;X h=x+y+z+t-aO[p[ZQ]]-aO[p Za]-aO[p[ZF]]-aO[p Zd]-YR)-dU*dc+ZA aC>=0)h-=zY ho[aC]Yz zG aw&&h>qH-bz)h+=dq(ZQ,i,ZF,j,x,y,z,t)Zj h>qH)c6(h,ZQ,i,ZF,j,qM==x?ZQ:qM==y?i:qM==z?ZF:j zl template<J bO>YU gs(Arm&f,Yj*ax,J iM){qb zn YJ ad:n-ad,qJ=n-x;J YM;J iD Ze,eT Ze,cE Ze,in Ze;J gF=n,g2=n,hv=n Zq t zo t<=qJ zd t zu i=x+t,j=YJ i:YI i;J a=YJ i:n-i,b=ad;J jv=YJ W[p Zk][YH]:W[p Yd][p[b+1]];J bp=YJ W[p Yd][p[b+1]]:W[p Zk][YH];f.ok Zh=jv-(aO[p Yd]/2)>=iM;in Zh=bp-(aO[p Yd]/2)>=iM;J qK=YJ sl Zd:sr Zd,qO=YJ sr Zd:sl Zd;iD Zh=gF zQ gF,qO);f.floor Zh=g2 zQ g2,qK);J z=qK Y1(YJ V[p Zd].aV:V[p Zd].suc)){J s=(YJ ix Zf:YI ix Zf)-x zG s>0)z zQ z,s-1);Ys bO<0)hv zQ hv,-s zl eT Zh=z Zj bO<0)f.hv Zh zQ hv,g2 zl J b2 zw bI=qJ z1 qr=qJ z1 qk YF cf Ze zK t=qJ;t>=1;--t){f.qr Zh=qr zG f.ok Zh)qr=t;cf Zh=bI zG in Zh)bI=t;}f.qr Zl=qr zK t=qJ ZE t>=1;--t){zb eT[t+1]<t)cE[b2++]=t Z0 qm(b2&&eT[cE[b2-1]]>=t)--b2;J qo zQ t+zf iD Zh,ax Zh),b2?cE[b2-1]-1:qJ);qk+=qo-t zG f.ok Zh){zb bO>0)za u=t Z0 u YD u)YB=t Z0 u YD u)ba<qn>(ad-u,ad-t,ad ZS{zb bO>0)za u=cf Zh;u<=qo;u=cf Zi)YB=cf Zh;u<=qo;u=cf Zi)ba<qn>(ad-u,ad-t,ad zl}F qk;}
qi qt e8(Yj*ax zu iM=J(-aa*(eO+fA()*(gQ-eO)zB++eM Zs qC=aB;J qk=gs<1>(fM,ax,iM);qk+=gs<-1>(gR,ax,iM);J as=n-ad Zq t zo t<=ad zd t){Yk gR.hv Zh)Ye(as&&fM.floor[as]<t)--as zG YO ax Zh,as);qk+=qo zG gR.ok Zh){za u zo u YD u)ba<Y>(ad-t,ad,ad+u ZS za u=fM.qr Zl;u<=qo;u=fM.qr Zi)ba<Y>(ad-t,ad,ad+u zl aH=(aH*15+qk)/16;eP+=aB-qC;eQ+=qk;}qt scan(){qH=ao=-1e100;Yj*ax=eb[aT(1000)<jd?10:aT(10)];qb zn ad;J YM zG aT(100)<fx){za i zj 1,x);i<=zf x z1 n)ZB zu l=le(p Za),r=ri(p Za);zI=l;j<=r zL{zb j<ZQ zM ri(p Zd)<i zr e4<qn>(j,i Yr j>i+1 zM le(p Zd)>i zr e4<Y>(i,j zl}}}zb dQ==2||(dQ&&aH>=fL&&aT(100)>=eN)){e8(ax);F;}ll cw=aB;J as=n Zq b=x Z0 b<n zd b){Yk sr Zk z5 YO b+zf as,ax[b-x]),n)Zj le(p[b+1])>x+1 zr ba<Y>(x,b,b z2 zK d=b+2;d YD d zM sl Ym<b-x zC qf bad=Y;zI:V[p Ym].aV)zb ix Zd>x&&ix Zd<=b){bad ZD ql;}zb bad zC ba<Y>(x,b,d zl}as=n Zq b=x ZE b>0;--b){Yk sl[b+1]z5!as zC J beg zj b-zf as,ax[x-b]),0 z5 ri(p Zk)<x zr ba<qn>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a+1]<x-b zC qf bad=Y;zI:V[YH].suc)zb ix Zd>b&&ix Zd<=x){bad ZD ql;}zb bad zC ba<qn>(a,b,x zl}as=n Zq a=x ZE a ZY--a){Yk sr[a+1]);zI:V[YH].suc)zb ix Zd>x)Yk ix Zd-x-1 z5 YO n,x+zf as,ax[x-a]zB za d=x Z0 d YD d zM sl Ym<x-a zC ba<Y>(a,x,d zl}aH=(15*aH+J(aB-cw))/16 zv;
#pragma GCC pop_options
J cq=36,ew=9,dh=6 Zs eo zw en zw dv YF bs=3,dJ=100 Zs iE,iC,hh,rok;template<J D>qf bw(eJ&f,qb cG*aE=nullptr){qb zn Z9 f.ad:n-f.ad;J YM ZZ aA=[](J zy F Z9 i:YI i;}ZZ node Zx(J zy F p[aA(i)];}ZZ aq Zx(Yt j){F Z9 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}ZZ rm=[](J zy F Z9 sr Za:sl[YI i];}ZZ lm=[](J zy F Z9 sl Za:sr[YI i];}YE hE{J a,c,v,w;X key;};hE dA[10];J qk ze qe b2 Zx(Y6 c){zJ rm(a z2)F Zj Z9 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=aq(a,c),w=aq(c,a z5 aE zu qM zQ v,w)Zj qM>=-zY S/2||zY code(qM)!=zY bc||!zY bv Zl)F;qM==v?v+=zY bc*zY S:w+=zY bc*zY S zG zf v,w)ZK)F;dA[qk++]={a,c,v,w,0.};F;}zb zf v,w)ZK)F;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zf 0,zf v,w))*.83+f.ZA qk==dh&&key<=dA[qk-1].key)F;J dW=qk<dh?qk++:qk ZE qm(dW&&dA[dW-1].key<key){dA[dW]=dA[dW-1];--dW;}dA[dW]={a,c,v,w,key};}zG aE){++iE;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}ZR 3 zL za k=j Z0 k<3 Yf){J a=Z9 h Zd:n-h Zg,c=Z9 h Zg:n-h Zd zG(bs==3||x==a||x==c)&&c>=a+2&&c<n)b2(a,c zl}Ys x<n){za c=x+2;c<n zd c)b2(x,c)zK a ze a<x-1 zd a)b2(a,x zl J ml Ze,mr Ze Ya fC=Y zK u ze u<qk zd u){++en ZZ[a,c,v,w,ignore]=dA Zi;J gu=c-a,hq=a,hi=c zK d=c Z0 d<=zf n,c+cq)zd d){zb lm(d)<gu zC qf bad=Y zG d>c z2 ZO:(Z9 V[node(d)].aV:V[node(d)].suc)){J t=aA(ix Zf z5 t>a&&t<=c){bad ZD ql YY bad zC hi=d;}zb hi==c zr ml[c]=mr[c]=n Zq i=c ZE i>a;--zy ml Za zQ ml[i+1],lm(i+1 zB mr Za zQ mr[i+1],rm(i z2 zl J dz=n;
J ox=Z9 po[c]-po Yd:po[n-a]-po[n-c];J px=Z9 pp[c]-pp Yd:pp[n-a]-pp[n-c]Zq b=a Z0 b<=zf c-1,a+cq)zd b){dz zQ dz,rm(b zB zJ dz zC ZO:(Z9 V[node(b)].suc:V[node(b)].aV)zu t=aA(ix Zf z5 t<=c)hq zj hq,t Yr hq>b zr J qo zQ{hi,b+dz,b+gu+mr Zk})zK d zj c z1 b+gu-ml Zk);d YD d zM b==a+1&&d==c+1 zr++dv;hh+=aE!=nullptr;J oy=Z9 po Ym-po Zk:po[n-b]-po[n-d];J py=Z9 pp Ym-pp Zk:pp[n-b]-pp[n-d]Zs dc=D*(zX px)*oy-zX ox)*py z5 Yi c+dc>B zr J m=aq(b,d),t=aq(d,b);J qM zQ zf v,w),zf m,t Zn qM ZK zr X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dU*dc-f.beta*max(-250000,zf qM,0))+f.ZA aE){++rok;z-=zY ho Zl Yz;}zb f.aw&&z>f.ao-f.bz)z+=Z9 f.dq(a,b,c,d,v,w,m,t):f.dq(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ao){f.bm=f.qQ;f.aG=f.qr;f.qH=f.ao;f.ao=z;fC=qn Zj D>0){Y4 a=a;Y4 b=b;Y4 c=c;Y4 d=d;}qy{Y4 a=n-d;Y4 b=n-c;Y4 c=n-b;Y4 d=n-a;}J where=qM==v?a:qM==w?a+d-b:qM==m?d:a+d-c;f.qr=Z9 where:n-where zv}}zb aE&&fC)++iC;F fC;}qd b3{X out Ze,in Ze,err Y0 ga zw eB ze qj hP{J x,y,w;X qg;};hP fh[128];J qk zw h7=2100,qJ YF fm Ze Ze,jF zo X hz=.039,aJ=.1,dw=.25,gA=.03;qt init(){YA)qS(fm Za,W Za,qD W Za zl qt sample(J k,X qg){zn zq Zg,y=zq[k+1];fh[qk++]={x,y,fm Zc Zf,qg};}qt cM(qf eF){X bn=fh[qk-1]ZG Z4 qk ZE i ZY--zy qe[x,y,w,qg]=fh Za zG i+1<qk||!eF){X gap=(bn-qg)*aq;X c1=(-w+out Zc+in Zf z5 c1>aJ Yz){X e=qX(gap-c1,-aa,aa)zd ga;err+=abs(e);out Zc=qX((1.-hz*gA)*out Zc+hz*e,-dw Yz,dw Yz);
in Zf=qX((1.-hz*gA)*in Zf+hz*e,-dw Yz,dw Yz zl}bn zj bn,qg zl qk ze}qt sync(zM ef-qJ<h7)F zd eB;qJ=ef;J x Ze,y Ze;YA)x Za=J(out Za),y Za=J(in Za);YA)zF zc j)W Za Zd=fm Za Zd-x Za-y Zd;J YM;YA)aO[p Za]=W[p Za][p[i+1]]zv qd dp{qz J gK=4096,hK=gK*4,gM=8192;qV U=uint64_t YE bL{U a[8]{};qt set(J zy a[i>>6]|=U(1)<<(i&63 zl qt gZ(J zy a[i>>6]&=~(U(1)<<(i&63)zl qf cg(J i)qb{F(a[i>>6]>>(i&63))&1;}qf aR(qb bL&b)qb{U v ze zF<8 zL v|=a Zd&b.a Zd;F v!=0 zv YE aW{bL an,aP;U aV[16],qN;J d,bp,fF Ya dr;}YE eH{ll dc;X val;float qB;J qL,h9,k,qr;};aW GA[gK],GB[gK];eH cj[hK],aI[gK];J cB Ze[gK],aA[gM],bi,a3;bL bf Ze,qG Ze,h5 Ze,b8 Ze;J gc Ze Ze,cnt Ze;U bT Ze,op Ze,table[64][256];X w Ze Ze,hV Ze,cQ,gV,g3=-1.25,fb=-.22,gamma=-.11,iy=-.016 Ya d7;J bt=7,fu ze X a4 zw fY=89;X used=0.,jj=.862;J cv=640,ck=120,ax=12,fl zo YU rk(J x){F d7&&x?YI x:x;}ll hp zw g5 zw gB zw ge zw ep zw hr ze X bJ,bo;ab aS;J hs Ze,gz Ze,iv Ze,gb Ze Ya dk=Y;X cn=.285,shift=0.,gT Ze;qt aG(){shift=0. Zq zU){zn aS.a[rk(t)],k=rk(ix Zc);hs Zh=k;gz Zg=t;iv Zg=hs[t-1];gb[hs[t-1]]=k;}gb[hs[n]]ze zE zc zy X v zj cQ,w Za[gb Za]);gT Za=v;shift+=cn*(v-hV Za zl}qi X ca(J k,qb bL&r){zn gb Zg;X a=k==n||r.cg(k z2?hV Zg:cQ;X b=!x||r.cg(x)?gT Zg:cQ;F a+cn*(b-a zl YU gq(qb aW&z,J t,J k){F z.fF+z YX.cg(hs Zh)-(gz Zg<=t zl qt cU(zu YM;aW&bF=GA Zl;bF zZ bF.dr ZD bF.bp ze aI Zl={0,0.,0.f Yy 0 Yy-1};a3 zo X q=zz max(Yi g,1);gV zj Yi g,1)*bq;cQ=0.;U x=1399123439;zE zc zy
qG Za zZ h5 Za zZ bf Za zZ b8 Za zZ cnt Za YF u=p[rk(i)];op Za=d7?(U(V Zi.o)<<32)+V Zi.p:(U(V Zi.p)<<32)+V Zi.o;x^=x<<13;x^=x>>7;x^=x<<17;bT Za=x;zF zc j){J v=p[rk(j)];J r=d7?E Y5 Zi.e:E Zi Y5.e;w Za Zd=(d7?W Y5 Zi:W Zi Y5)+lround(zz aq*r)-q*r Zj w Za Zd>=aa*g3||j==i z2 b8 Za zR j zl hV Za=w Za[i==n?0:i+1];cQ+=hV Za;}cQ=cQ/(n z2+fb Yz;aG zm YT zu u=p[rk(i)];qb eI&h=V Zi;h5[d7?YI h.l:h.r]zR i);qG[max(d7?YI h.r:h.l,i-ck)]zR i);Zo c9=d7?h.suc:h.aV Zj c9 zW)bF.aP zR i)zK v:c9){J j=rk(ix Y5 z5!bf Za.cg(j)){bf Za zR j);gc Zd[cnt Zd++]=i zv bF YX zR i);bF.qN^=bT Za;}aI Zl.val=shift-ca(0,bF YX)zK t=2;t zc t)za q ze q<8 zd q)qG Zh.a[q]|=qG[t-1].a[q];U bk ze z3){zJ(j&31))bF.aV[j/32]=bk;bk+=op Zd;}Zy);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl}qi U qC(qb aW&g,J k zu i=k>>5,b=i*4;qq r=qq(g YX.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aV Za+table Zk[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gL{X cn=.41,as=1.25;float bn Ze Ze;qt init(){ZU zq[rk(i)],r=d7?YI Zb l:Zb r Zs af Zm t=n;t>=i;--t zM t<r&&!bf[t+1].cg(i)){af+=zX J(op Za))*J(op[t+1]>>32)-zX J(op Za>>32))*J(op[t+1]);af zj af,0LL ZS af ze bn Zh Za=float(cn*zf as Yz,gV*af)zl}}qi X fw(qb aW&g,J t,J first){zb first>t)F 0.;X q=0. Z4 first>>6;i<=(t>>6)zN U az=g YX.a Za zG i==t>>6)az&=~U(0)>>(63-(t&63 zB qm(az){q+=bn Zh[64*i+qs(az)];az&=az-1 zv F q zv qi float iP(){zb bi<=cv)F-1e30f;
qE(cj,cj+cv,cj+bi,[](qb eH&a,qb eH&b){F a.qB>b.qB;});bi=cv;F cj[cv].qB;}qf optimize(zD X a5=ah;cU zm gL::init zm aW*aw=GA,*qr=GB Zq zU zM zO bi ze float dm=-1e30f zK g ze g<a3 zd g){zJ(g&255)&&zO aW&z=aw[g]zd gB;J f zw ak ze ZC 8 zN U az=z YX.a Za YP f&&az)f=i YN(az);U d=az&h5 Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZE ql;}ak=i YN(d zl}zb ak<0 zr zb t-f>ck zM ak&&ak!=f zr ak=f;}X jb=gL::fw(z,t,f);J d=z.d+z YX.cg(t)ZZ dq Zx(J k){++hp;J nd=d-(k<=t),bd=gq(z,t,k z5 zf nd,bd)>ax)F;U a=qC(z,k)Zs eY=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32);X val=-1e100;J jt=-1 Zq h=z.bp;h ZY h=aI ZJ.qr){++g5;X r=aI ZJ.val+w[aI ZJ.k]Zg zG r>val)val=r,jt=h;}val-=gV*eY zG z YX.cg(Y3))val+=(1.-cn)*(cQ-hV[Y3]);J b=iv Zg zG z YX.cg(b))val+=cn*(cQ-gT Zk z5 t==n)val+=w Zg Zl-ca(k,z YX);X jI=dk?nd+cn*(bd-nd):X(zf nd,bd zB float a8=val+jb-(k<=t?gL::bn Zh Zg:0.f)+aa*jI*(gamma+iy*jI)Zj fl&&((k==t&&z.dr)||(k==hs Zh&&!z.fF)))a8=1e30f zG a8<dm)F;cj[bi++]={aI[jt].dc+eY,val,a8,jt,g,k,nd}zG bi==hK)dm=iP(zl zG ak){zb z.aP.cg(ak)&&qG Zh.cg(ak))dq(ak ZS{ZC 8 zN U az=z.aP.a Za&qG Zh.a Za YP az zr zb g3>-9.){U i6 Zm h=z.bp;h ZY h=aI ZJ.qr)i6|=b8[aI ZJ.k].a Za zG i==f/64)i6|=U(1)<<(f&63);az&=i6;}qm(az zu k=i YN(az);az&=az ZE dq(k zl}}}zJ bi zg iP zm ge+=bi Zj t==n zC qY(aA Yy qD aA);a3 Zm h ze h<bi zd h){qe u=cj ZJ;J k=u.k;cB Zh ZJ=(u.qL<<9)+k;qb aW&z=aw[u.h9];bL r=z YX;r.gZ(k);U qN=z.qN^bT Zg;J dW=qN&(gM-1)Ye(aA[dW]){ZI a5=qr[aA[dW]-1];
zb a5.qN==qN&&!memcmp(&a5 YX,&r,qD r)zC dW=(dW z2&(gM-1 zl zJ aA[dW]){aW&y=qr[a3];aA[dW]=++a3;y=z;y.qN=qN;y YX=r;y.fF=gq(z,t,k);y.d=u.qr;y.bp=ZE y.dr=!y.d;y.aP.gZ(k);ZC cnt Zg zN J v=gc Zg Za YP r.aR(bf Y5))y.aP zR v zl za i=(k>>5)Z0 i<=n/32 ZB)y.aV Za-=op Zg;}aW&y=qr[aA[dW]-1];u.qr=y.bp;y.bp=h;u.val-=ca(k,r);aI ZJ=u;}swap(aw,qr zl++ep;bJ=-1e90;J at=ZE ZC bi ZB)zb cj Za.val>bJ&&Yi c+cj Za.dc<=B)bJ=cj Za.val,at=i zG at<0 zg ab cF=qp;cF.a[rk(n)]=zq[rk(cj[at].k)]Zq i=n-1,h=cj[at].qL;i;--i zu z=cB Za ZJ;cF.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cF.qF zm zb cF Zt>ah+1e-14){++hr;af=cF;ah=cF ZG zm bo YS(Q+100000*(n-1)zl zx}qf cl=Y;qt fN(X ag){zJ cl&&ag>=.25){aS=af;cl=qn zv qt final(zD X qx=zh Zj qx+.004>=qo)F;qp=af;YG a4=0. YP cl)aS=qp;ZU zq Za;a4+=zf i-le(x),120)+zf ri(x)-i,120 zl a4*=.5/n zG a4>fY)F;X aD=qx+(qo-qx)*(a4>53?.55:.92);X g1=sqrt(480./n)*qX(sqrt((aD-qx)/.49),.25,1.1);J qP=qX(J(cv*g1),64,1800),dD ze X eu=0.;ZC bt zN X a=zh,qK=aD-a Zj qK<.004||dD>=3 zC d7=(i+fu)&1;qp=af;YG dk=i>=3;cv=qP zG i>=2){cv=qX(J(qP*(.72+fA()*.93)),64,2048);ck=43+aT(137);g3=-.95-.55*fA zm gamma=-.038-.14*fA zm fb=-.095-.215*fA zm iy=-.004-.018*fA(Yr eu>0 zM qK<eu*74 zC cv zQ cv,J(zf 3000.,qK*.82/eu))zl X c4=ah YP optimize(aD)zC X ed=(zh-a)/cv;eu=eu?.4*eu+.6*ed:ed zG ah>c4+1e-14)dD ze qy++dD;}used+=zh-qx zv qd hR{X qg Ze,hu;X hX(J t){F qX(.83*qg Zh,-.65 Yz,.65 Yz zl qt jm(J t,X qr){X y zj 0.,qr)-max(0,-W[zq Zh][zq[t+1]]);
X a=qX(y,-2. Yz,2. Yz);hu+=.0017*(a-hu);qg Zh+=.116*(a-hu-qg Zh zl}qd av{J cS=1,f0=5;X dB=.09,h8=.35,gi=.14,hl=.69 Zs f3,f9,fC,es YE fI{cG a6,other;J br,qP,qk;X aC,fF Ya bK;qt reverse(zY hD&dt){dt.iR(qP);J a=a6.a,b=a6.b,c=a6.c,d=a6.d;cG m{a,a+d-c,a+d-b,d Yy{}};m.g0 zm m.apply zm za i:{a,b,c,d})aO[zq Za]=W[zq Za][zq[i+1]];--b3::qk zv;}J er=7;X ic=.275,jg=.067,iU=.94;X jf=.47,jx=.59,eC=.024,gn=.32;X fT=1.,jq=.50,iS=1.012,em=2.3,ed=.8;J i9=9,h3=43,fV=40,gh=3;qd eG{qz J K=4;J aX Ze,aJ Ze,aK,hx Ze,target Ze Ze,bN Ze;J q,cy[K]Ze,qv[K]Ya cH(J zy ZL<bN Za Yf YZ target Za Zg zG aJ Zd==aK zr zJ aX Zd){aX Zd Yw F qn zv ZL<bN Za Yf YZ target Za Zg zG aJ Zd==aK zr aJ Zd=aK zG cH(aX Zd)){aX Zd Yw F qn zv F Y;}qf gm(qf){z4 aX Za=hx Za=bN Za ze zI=i Z0 j zc j){zn zq Za,y=zq Zd zG aL Zc Zf||Zb r<=V Zf.l)target Za[bN Za++]=j zv za i=n;i;--zy++aK;cH(i zl q ze YT)zb aX Za)hx[aX Za]Yw qy++q Zj q>K||q<2 zg q ze YT)zJ aX Za){qv[q]ze zI Yw j;j=hx Zd)cy[q][++qv[q]]=zq Zd zd q;}F qn zv qd hM{qV fH=qq char;qz X fg=-1e90;qz J as=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fG[4][4]Ze,qw[4]Ze,cM[4]Ze,beg Ze,L Ze,H Ze;J jG Ze Ze,b2 Ze Ze,aK Ze Ze,fp Ze,qK[4][4]Ze,qO[4][4]Ze YE jC{J r zw m zw c ze unique_ptr<X[]>eV;unique_ptr<J[]>el;unique_ptr<fH[]>trace;qt reserve(Y6 b,J t){zb r<a)eV.qI(),eV.qI(new X[r=a]z5 m<b)el.qI(),el.qI(new J[m=b])Zj c<t)trace.qI(),trace.qI(new fH[c=t]zl}dR;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;
J hB,ar,iF,used;qi X c2(Yt k,J y){F co*(zX O Za[d Za]-O Za Zg)*V Zf.p-zX P Za[d Za]-P Za Zg)*V Zf.o zl qt iG(J d6 zu id[]={0,1,2,3};ZC eG::q ZB)zF<i zL zb eG::qv[id Za]>eG::qv[id Zd])swap(id Za,id Zd);ZC 4 zN d Za=i<eG::q?eG::qv[id Za]:0 zK u zo u<=d Za zd u){J y=x Za Zi=eG::cy[id Za]Zi;ch Zf Yw r Zf=u;O Za Zi=O Za[u-1]+V Zf.o;P Za Zi=P Za[u-1]+V Zf.p zv ZC 4 zN za u zo u<=d Za zd u Yq x Za Zi;lo Za Zi zj V Zf.l,lo Za[u-1]z2 ZR 4 zL fG Za Zd Zi=fG Za Zd[u-1]zK p:V Zf.aV)fG Za[ch[p]]Zi zj fG Za[ch[p]]Zi,r[p]zl hi Za[d Za]=n zK u=d Za;u;--u)hi Za[u-1]zQ V[x Za Zi].r,hi Za Zi)ZE}J m ze z4 J y=zq Za;fp Zf=i zG ch Zf)beg[++m]Yw}beg[m+1]=n Z0 Z5 4 zd j zu k Zm u ze u<=d Zd zd u){zb u>d6)lo Zd Zi zj lo Zd Zi,fp[x Zd[u-d6]]z5 u+d6<d Zd)hi Zd Zi zQ hi Zd Zi,fp[x Zd[u+d6+1]]-1)Ye(k<d Zl&&fG Zl Zd[k+1]<=u)++k;qw Zd Zi=fG Zd Zl Zi;cM Zd Zi=k zv za zk<4 ZB)Z5 4 zL zb i!=j zu a zw b Zm u ze u<=d Za zd u){qm(a<=d Zd&&(hi Zd Yd<lo Za Zi||a<fG Za Zd Zi))++a Ye(b<d Zd&&lo Zd[b+1]<=hi Za Zi&&fG Zd Za[b+1]<=u)++b;qK Za Zd Zi=a;qO Za Zd Zi=b zv J l zw h ze zE<=m zN qm(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Ye(l<d Zl&&hi Zl[l]-l<i)++l;L Za zj l,beg[max(0,i-d6)]-i);H Za zQ h,beg[zf m,i+d6)+1]-1-i zl X g zj 1,Yi g);co=g*bq ZZ am Zx(J u,J v){F E Zi Y5.g-zz g*E Zi Y5.e;}Zq v zo v zc v){X qP=am(x[ch Y5][r Y5-1],v)zK u ze u zc u)w Zi Y5=am(u,v)-qP;}za u ze u zc u)ZL<=d Zl Yf){a Zi Zg=w[x Zl Zg]Zi;b Zi Zg=w Zi[x Zl Zg];z Zi Zg=c2(0,k,u zl}
qV D2[[gnu::vector_size(16)]]=X;qV I2[[gnu::vector_size(16)]]=Zv;qi D2 load(qb X*p){D2 v;qS(&v,p,16);F v;}qi I2 f7(qb ll*p){I2 v;qS(&v,p,16);F v;}qi qt store(qt*p,Zo v){qS(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bj(J d6,YC zD ar=iF=used=hB ze zJ eG::gm(Y)||eG::q>4){hB=2;F fg;}iG(d6);J K=d Zl z1 A=d[1]z1 B=d[2]z1 C=d[3]z1 sz=B*C*K;dR.reserve(4*sz,A*B*C,zf as,A*sz zB X*eV=dR.eV.get zm J*el=dR.el.get zm fH*trace=dR.trace.get zm qY(aK,-1,qD aK);J v[4]Yn dg[]={0 Yy C,1}zK&u=v[1];u<A zd u)za v2=qK[1][2]Zi;v2<=qO[1][2]Zi zd v2){v[2]=v2 Zq v3 zj qK[1][3]Zi,qK[2][3][v2]),e zQ qO[1][3]Zi,qO[2][3][v2]);v3<=e zd v3){zJ(iF++&1023)Z1>=qo){hB zo F fg;}v[3]=v3;J h=u+v2+v3;J l=L ZJ,p=H ZJ,id=v2*C+v3 Zq zk<4 ZB YZ v Za;l zj l,max(qw Za Zd,lo Za Zd-h zB p zQ p,zf cM Za Zd,hi Za Zd-h)Yr l>p zr zb ar+p-l+1>as){hB=3;F fg;}el[u*B*C+id]=ar-l;fH*ip=trace+ar;ar+=p-l+1 Zs hA Ze;qY(hA+l Yy(p-l z2*qD(ll zB X*gr=eV+id*K;J qJ[]={0,x[1]Zi,x[2][v2],x[3][v3]}zK zk<4 zN X*bW=gr+i*sz YP v Za){fill(Yv z5!h)bW Zl ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aK Zd Zg!=u-(i==1)){fill(Yv);qa;}J ll zj l,jG Zd Zg),rr zQ p,b2 Zd Zg)Zj ll>rr){fill(Yv);qa;}fill(bW+l,bW+ll,fg);fill(bW+rr z1 bW+p z1 fg);J y=qJ Za;X f Zm c zo c<i zd c)f+=c2(c,v[c],y);X d1=i==1?0:w[qJ[1]]Zf,d2=i==2?0:w[qJ[2]]Zf,d3=i==3?0:w[qJ[3]]Zf;X*gC=gr-dg Za*K;J k0=ll;for(;k0<rr;k0+=2 zu k=k0;
D2 e0=load(gC+k)+load(a Zf+k),e1=load(gC+sz+k)+d1,e2=load(gC+2*sz+k)+d2,e3=load(gC+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bW+k,e+load(z Zf+k)+f);store(hA+k,f7(hA+k)|(t<<(i*2))zl za k=k0;k<=rr Yf){X e0=gC Zg+a Zf Zg,e1=gC[sz+k]+d1,e2=gC[2*sz+k]+d2,e3=gC[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zB bW Zg zj p0,p1)+z Zf Zg+f;hA Zg|=t<<(i*2 zl}gr[l]=h?fg:0.;ip Zl=hA[l]zK k=l Z0 k<=p Yf){X e0=gr[Y3],e1=gr[sz+Y3]+b[qJ[1]]Zg,e2=gr[2*sz+Y3]+b[qJ[2]]Zg,e3=gr[3*sz+Y3]+b[qJ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ip[k-l]=hA Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zB gr Zg zj p0,p1 zl++used;aK[v2][v3]=u;jG[v2][v3]=l;b2[v2][v3]=p zv X af=fg;J h=ZE ZC 4 ZB)zb eV[(i z2*sz-1]>af)af=eV[(i z2*sz-1],h=i zG h<0){hB=4;F fg;}ZC 4 ZB)v Za=d Za;out=qp zK t=n;t;--t zu where=el[(v[1]*B+v[2])*C+v[3]]+v Zl;
#line 478 "RibbonTally-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yi g),jp=Zr g-Yi g-co*(Zr c-Yi c)-g*zz(Zr e-Yi e);F jp zv qd hM{J ck=8,dE,hr,all;X df,d9 Ya iI(zu cE[4],c ze ZU af.a Za,j ze for(;j<c zd j zu z=cE Zd zG aL Z7 Zc||V Z7.r<=Zb l zC}zb j==c zM c==4 zg cE[c++]=x zv zx}qt ft(zD X qw=zh zG qw+.01>=qo||!iI())F;qp=af;zJ eG::gm(Y))F;J ar zo ZC eG::q ZB)ar*=eG::qv Za Z0 J d6=ar<(qo-qw)*25.e6?n:zf n,ck);J dD ze ZC 20&&dD<2 Z1+.005<qo zN ab out;X bo=bj(d6,out,qo-.003 z5 hB)ql zd dE;all+=d6==n Zj bo>1.e-8&&Zr c<=B&&Zr qg()>ah Zu){X a5=ah;qp=out;qT()zd hr;dD ze d9 YS(Q+100000.*(n-1)ZS{zb d6==n zC d6 zQ n,d6*2)zd dD zv df=zh-qw zv qd bQ{qV Bits=Zw;X qg(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bq-zz r;}qf fB(ab&p){Bits used;ZU p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(bY Zc&~used).any()zg used zR x zl F p.c<=B;}}qd b4{qz J M=10,T=ZM M YE gO{J a,b,o,p,qw,l,r;}YE bU{ll c;J g,r,cw;}YE hT{J cw,v;}YE hG{J m zw L[M],R[M],bf[M],di[M];gO q[M];aN bo[M][M]Zs a2,ei[M][M];J dd,de,jc[M+1]Zs O[T],P[T],ce[T],hU;J bX[M],qu[M+1];};J hk,cc,fX,iN,cL,fC,hZ;X aC,c8 Ya iH(hG&d,Z2 ZX aU,J qR){Yj m=d.m=aU.qv zS m<2||m>M Z3 a7 Ze,qB Ze,fk Ze Yn d5 Ze zZ fill(a7,a7+N,-1);ZC m zN J t=aU Za zG t<1||t+qR-1>n||(i&&aU[ZQ]+qR>t)zg zn Zz Zh,y=Zz[t+qR-1];a7 Zc=a7 Zf Yw d.q Za={x,y,Zb o+(qR>1?V Zf.o:0),Zb p+(qR>1?V Zf.p:0),t,max(Zb l,V Zf.l-qR z2,zf Zb r,V Zf.r-qR z2};d.di Za=i&&aU[ZQ]+qR==t;}
z3 zu z=Zz Zd;qB Z7=j Ya fixed=a7 Z7<0;fk Zd=fk[ZF]+(fixed?V Z7.o:0);d5 Zd=d5[ZF]+(fixed?V Z7.p:0);}d.a2=a.c;d.dd=a.g;d.de=a.e;d.hU Zm x ze x<m zd x){ZI u=d.q Zc;J l=u.l,r=u.r,hy Zm z zo z zc z)zb a7 Z7<0){zb bY[u.a]Z7||bY[u.b]Z7)l zj l,qB Z7 z2 Zj aL[u.a]Z7||aL[u.b]Z7)r zQ r,qB Z7-qR);}Ys a7 Z7!=x&&(bY[u.a]Z7||bY[u.b]Z7))hy|=ZM a7 Z7;d.bf Zc=hy;d.L Zc=l;d.R Zc=r;d.hU+=u.p Zq k ze k<m Yf){Yj t=aU Zg;d.ei Zg Zc=zX fk[t-1])*u.p+zX d5[n]-d5[t+qR-1])*u.o;d.bo Zg Zc={0,0};zJ d.di Zg)d.bo Zg Zc=d.bo Zg Zc+E[Zz[t-1]][u.a]Zj k+1==m||!d.di[k+1])d.bo Zg Zc=d.bo Zg Zc+E[u.b][Zz[t+qR]]Zj l<=t&&t<=r)d.bX Zg|=ZM x;}d.a2-=d.ei Zc Zc;d.dd-=d.bo Zc Zc.g;d.de-=d.bo Zc Zc.e Zj d.di Zc){qe e=E[d.q[x-1].b][u.a];d.dd-=e.g;d.de-=e.e;}ZO ze y<x zd y)d.a2-=zX d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.ce Zl ze Yj gI=(ZM m)-1 Zq qu zo qu<=gI zd qu){zn zi(qq)qu),k=qu^(ZM x);ZI u=d.q Zc;d.O[qu]=d.O Zg+u.o;d.P[qu]=d.P Zg+u.p;d.ce[qu]=d.ce Zg Zq v=k;v;v&=v-1){Zo y=d.q[zi(qq)v)];d.ce[qu]+=zf zX u.o)*y.p,zX y.o)*u.p zl}F d.a2>=0&&d.dd>=0&&d.de ZY}qf cz(qb bU&a,qb bU&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dq(ZP bU>&v,bU a,J as){for(Zo b:v)zb cz(b,a)){++cL;F Y;}size_t n ze for(Zo b:v)zJ cz(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qe key=[](qb bU&q)->X{F.000015*q.g-zz q.r-YV*bq;}ZZ it=min_element(v zA v zT[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hZ;F Y;}*it=v.back zm v.pop_back()zd hZ;}zx}
qf bj(YC Z2 ZX aU,X qo,J as,J qR=2){qb X qw=zh zG qo-qw<.003 zg hG d{}YP iH(d,a,aU,qR))F Y zd hk;Yj m=d.m,gI=(ZM m)ZE ZP ZP bU>>h((ZM m)*m);ZP hT>aY{{0,-1}};aY.reserve(4096);X qP=a Zt,af=qP;J bM ze bU cJ{}ZZ push Zx(J qu,J x,bU q){zb qu==gI){X cD=bQ::qg(YV,q.g,q.r z5 cD<=af Zu)F;af=cD;bM=aY.qv zm aY.qh({q.cw,x});cJ=q;}qy{ZI h1=h[qu*m+x]YP dq(h1,q,as))F;aY.qh({q.cw,x});q.cw=J(aY zp)ZE h1.qh(q);}}Zs c3[M][M+1]zZ zF<m zL{c3 Zd[m]=ZV 55 zK k=m ZE k ZY--k)c3 Zd Zg=(d.bX Zg&(ZM j))?zf d.ei Zg Zd,c3 Zd[k+1]):c3 Zd[k+1];}qe e7 Zx(J qu,J k,J y,J x,J rem,bU v){qe e=d.bo Zg Zc zG k&&d.di Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ei Zg Zc+d.O[qu]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zs lower=d.ce[rem]+(d.O[qu]+d.q Zc.o)*d.P[rem]Zq d0=rem;d0;d0&=d0-1){lower+=c3[zi(qq)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iN;push(gI^rem,x,v zl}Zq x ze x<m zd x)zb(d.bX Zl&(ZM x))&&!d.bf Zc)e7(0 Yy 0,x,gI^(ZM x),{d.a2,d.dd,d.de,0})Ya fD=qn Zq qu zo qu<gI zd qu){zb zh>=qo||aY zp>195000){fD=Y;ql;}J qK=d.bX[zt(qq)qu)]&~qu,k=zt(qq)qu z5!qK zr++fX Zq i=qK;i;i&=ZQ){zn zi(qq)i z5 d.bf Zc&~qu zr Yj rem=gI^(qu|(ZM x zB za b=qu;b;b&=b-1){J y=zi(qq)b);for(qe v:h[qu*m+y])e7(qu,k,y,x,rem,v);}}}cc+=fD;aC+=zh-qw;zJ bM zg out=a Zq i=m ZE i ZY--zy zJ bM zg qb qe z=aY[bM];qb qe q=d.q[z.v];Zr a[aU Za]=Y2 zG qR>1)Zr a[aU Za+1]=q.b;bM=z.cw;}Zr qF zS bM||Zr c!=cJ.c||Zr g!=cJ.g||Zr e!=cJ.r||!bQ::fB(out)zg++fC;c8 zj c8,af-qP);zx}}qd ek{
qz J gN=11 YE hC{J to;float ap;}YE gJ{J n;J a[9];X v;}YE dO{zV at;X ap;};J hY,eA,e6,gY,f2,dj,fJ;X aC,c8;X qg(X G,ll c2,qb aN&e){F e.g-G*(bq*c2+zz e.e zl ZP dO>du(Z2 J cd,X aD){qb X G zj 1,a.g),je=cd==0?.88:cd==1?.23:1.41;J P Ze Yn O Ze zZ za k zo k zc k){zn Zz Zg;P Zg=P[Y3]+Zb p;O Zg=O[Y3]+Zb o;}ZP pair<float,J>>qW;array<ZP hC>,N>dP ZZ bw Zx(Yt j){qb zn Zz Za,y=Zz Zd Zs o=O[ZF],p=P[n]-P Zd Zj i<j)o-=Zb o;qy p-=Zb p Zs gP=zX O[ZQ])*Zb p+zX P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gP;};z4 zJ(i&7)Z1>=aD zC qb zn Zz Za;qb qe a5=E[Zz[ZQ]]Zc+E Zc[Zz[i+1]];ZP hC>v;zI=Zb l;j<=Zb r zL zb abs(i-j)>1){Yj l=Zz[ZF],r=Zz[j+1],y=Zz Zd;qb qf a0=l&&aL Zc[l],b0=r&&bY Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qe e=E[l]Zc+E Zc[r]-a5;X ap=qg(G,bw(i,j),e)+(1-je)*G*bq*bw(i,j)-14500.*(a0+b0);ap+=cd==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zn ap>-45000.)v.qh({j,float(ap)});}qe eS=[](qe a,qe b){F a.ap>b.ap;}Zj v zp>gN){qE(v zA v.qx()+gN,v zT eS);v.resize(gN zl zJ v zW){sort(v zA v zT eS);qW ZW(-v Zl.ap,i);dP Za=qQ(v zl}J fa zQ 27,J(qW zp Zn J(qW zp)>fa)qE(qW zA qW.qx()+fa,qW.qo(zB qW.resize(fa);sort(qW zA qW.qo(zB ZP dO>out,a5 ZZ dq Zx(qb gJ&b,X cD){zV at(b.a,b.a+b.n);sort(at zA at.qo(zB cD+=480.*b.n;for(ZI u:a5)zb u.at==at){u.ap zj u.ap,cD);F;}a5.qh({qQ(at),cD});}ZZ cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qW)zb zh<aD){ZP gJ>bc{{1,{u},0.}},qr;float jr=-95000.f;
za d zo d<=7&&!bc zW Z1<aD zd d){qr ZN for(Zo b:bc)for(qe[j,ap]:dP[b.a[d-1]]){zb j==u&&d>=3){++gY;dq(b,b.v+ap);qa;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<jr zr gJ v=b;v.a Ym=j;v.n=d Z0 v.v+=ap;qr.qh(v)zd e6;}zb qr zp>11){qE(qr zA qr.qx()+11,qr zT cmp);qr.resize(11 zl bc.swap(qr);}}qe qB=[](Zo a,Zo b){F a.ap>b.ap;};sort(a5 zA a5 zT qB);Yj b2=min<J>(17,a5 zp);f2+=a5.qv zm ZC b2 zN zb zh>=aD zC zb i<8)Zr qh(a5 Za);zI=i Z0 j<b2 zL{zV v;set_union(a5 Za.at zA a5 Za.at zT a5 Zd.at zA a5 Zd.at zT back_inserter(v Zn v zp<5||v zp>b4::M||v==a5 Za.at||v==a5 Zd.at zr qf dup=Y;for(Zo z:out)zb z.at==v){dup ZD ql;}zJ dup)Zr qh({qQ(v),.56*(a5 Za.ap+a5 Zd.ap)+2500.})Zj out zp>=27 zC}zb out zp>=27 zC}sort(out zA out zT qB);F out;}qf ft(YC Z2 J cd,zD qb X qw=zh zG n<31||qo-qw<.025 zg++hY ZZ a3=du(a,cd,zf qo-.010,qw+.047 Zn a3 zW)F Y zd eA;ab af=a Ya good=Y;J k ze for(ZI[v,r]:a3){zb zh+.004>=qo||k>=10)ql Yf zd dj;ab p zG b4::bj(p,a,v,zf qo,zh+.018),19,1)&&p Zt>af Zt Zu){af=p;good=qn zd fJ;}}aC+=zh-qw;zJ good zg out=af;c8 zj c8,af Zt-a ZG(zB zx}}qd b5{qz J iV=6 YE ct{J i zw j zw k zw eW zw eX Y0 am ze aN g{};X qB=-1e90;}YE i0{ct a[iV];J n ze};J iu,cc,gj,iL,dG,fi,c8,gv;Zv dj,cB,rej;X bo,aC;qt qA(i0&b,ct x){J k zQ b.n,iV-1 z5 b.n==iV&&x.qB<=b.a Zg.qB)F Ye(k&&x.qB>b.a[Y3].qB)b.a Zg=b.a[Y3],--k;b.a Zg=x;b.n zQ iV,b.n z2;}
aN qK(Z2 Yt j){F E[Zz[ZQ]][Zz Zd]-E[Zz[ZQ]][Zz Za];}aN qO(Z2 Yt j,J w){F E[Zz[j+w-1]][Zz[i+w]]-E[Zz[i+w-1]][Zz[i+w]];}ct fP(Z2 qb ll*O,qb ll*P,Yt j,J w){ll q=O[i+w-1]-O[ZQ],r=O[j+w-1]-O[ZF],p=P[i+w-1]-P[ZQ],s=P[j+w-1]-P[ZF]Zs c2=(r-q)*(P[ZF]-P[i+w-1])+(p-s)*(O[ZF]-O[i+w-1])+r*p-q*s;aN e=qK(a,i,j)+qO(a,i,j,w)+qK(a,j,i)+qO(a,j,i,w);F{i,j,w,J(r-q),J(s-p),c2,e};}qf fR(ct a,ct b){za i:{a.i,a.j})zI:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx F Y;}pair<ll,aN>il(Z2 ct x,ct y){ll c=x.am+y.am;aN e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}ZZ h6 Zx(J a0,J a1,J b0,J b1){F E[Zz[a1]][Zz[b1]]-E[Zz[a1]][Zz[b0]]-E[Zz[a0]][Zz[b1]]+E[Zz[a0]][Zz[b0]];}Zq p ze p<2 zd p)za q ze q<2 zd q){Yj i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.eW)*y.eX Zj i+x.k==j)e=e+h6(i+x.Y3,L[p^1]+x.Y3,j,R[q^1]);}qy{c+=zX sign*y.eW)*x.eX Zj j+y.k==i)e=e+h6(j+y.Y3,R[q^1]+y.Y3,i,L[p^1]);}}F{c,e};}X ap(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bq-zz r;}qf ft(YC Z2 X aD){zb n<24||zh+.009>=aD zg++iu;qb X t=zh,gG=t+.70*(aD-t),dC zj 1,a.g),hz=zz dC,pay=dC*bq ZZ L=Yc>>(),R=Yc>>zm ll O Ze{},P Ze{};z4 O Za=O[ZQ]+V[Zz Za].o;P Za=P[ZQ]+V[Zz Za].p;}qe bD Zx(aN e){F e.g-hz*e.e;}Zq w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gG zr J l Ze,r Ze;Zw d4 Ze,c9 Ze Zq zk+w-1 zc zy l Za zo r Za=n-w+1 ZR w zL{zn Zz[i+j];l Za zj l Za,Zb l-j);r Za zQ r Za,Zb r-j);
d4 Za zR x);c9 Za|=bY Zc;}}za zk+w*2 zc zy zb(i&7)==0 Z1>=gG zC J z=w>=5?1:0;zI zj i+w z1 l Za);j<=r Za zL{zb i<l Zd||i>r Zd||(c9 Zd&d4 Za).any()zr++dj;ct q=fP(a,O,P,i,j,w);X v=bD(q.g)-pay*q.am;q.qB=v-bD(qK(a,i,j zB qA((*L)Za Z7,q);q.qB=v-bD(qK(a,j,i zB qA((*L)Zd Z7,q);q.qB=v-bD(qO(a,i,j,w zB qA((*R)[i+w-1]Z7,q);q.qB=v-bD(qO(a,j,i,w zB qA((*R)[j+w-1]Z7,q);}}}X a5=a Zt,af=a5 Zu Ya fC=Y Zq k zo k<n Yf){zb(k&7)==0 Z1+.0007>=aD zC for(ZI a0:(*R)Zg)for(ZI a1:(*L)[k+1])ZC a0.n ZB)zF<a1.n zL{ct x=a0.a Za,y=a1.a Zd Zj fR(x,y)zr++cB ZZ[c2,e]=il(a,x,y);qb ll c=a.c+c2 Zj c>B zr qb qf m0=a.c+x.am>B||ap(a.c+x.am,a.g+x.g.g,a.e+x.g.e)<a5 Zu;qb qf m1=a.c+y.am>B||ap(a.c+y.am,a.g+y.g.g,a.e+y.g.e)<a5 Zu;zJ m0&&!m1 zr qb X v=ap(c,a.g+e.g,a.e+e.e z5 v<=af zr ab q=a ZZ iK Zx(ct z){ZC z.k ZB)swap(Y2[z.i+i],Y2[z.j+i]zl;iK(x);iK(y);q.qF zm zb q.g!=a.g+e.g||q.e!=a.e+e.e||YV!=c){++rej;qa;}Zw aJ Ya bK ZD ZU Y2 Za zG Zb l>i||Zb r<i||(bY Zc&~aJ).any()){bK=Y;ql;}aJ zR x);}zJ bK zr Yj width zj x.k,y.k);c8 zj c8,width);gv zj gv,2*(x.k+y.k zB dG+=m0&&m1;fi+=a.c+x.am>B||a.c+y.am>B;af=v;out=q;fC ZD}}++cc Zj fC){++gj;bo zj bo,af-a5 zl aC+=zh-t;F fC;}}

qd au{qV I=__int128_t YE Z{J l,r,g,e Zs c;}YE hS{Zv hc,atomic,bJ,ar,bK,gU;};qU hS cnt;qU qj jD{qf on;ab a;J cs Ze,o Ze,p Ze,g Ze,e Ze Zs c Ze;}st Ya eq(Z2 zs b){F memcmp(Zz z1 b.a z1 n*qD(J))==0;}qf bA(zs a zu aJ Ze{};ZU Zz Za zG x<1||x>n||aJ Zc||i<Zb l||i>Zb r zg za v:Zb aV)zJ aJ Y5 zg aJ Zc zo}zx}qf load(zs r zM Yh on&&r.c==Yh a.c&&r.g==Yh a.g&&r.e==Yh a.e&&eq(r,Yh a))zx zb r.c>B||!bA(r)zg Yh on ZD Yh a=r;z3){zn r.a Zd;Yh cs Zc=j;Yh c Zd=Yh c[ZF]+zX Yh o[ZF])*Zb p;Yh o Zd=Yh o[ZF]+Zb o;Yh p Zd=Yh p[ZF]+Zb p ZZ z=E[r.a[ZF]]Zc;Yh g Zd=Yh g[ZF]+z.g;Yh e Zd=Yh e[ZF]+z.e;}zx}I t(qb Z&q,J dC){F I(500000)*B*q.g-I(dC)*(I(500000)*YV+I(B)*q.e zl qf c6(zs r,zs b,YC X eE,X aD){++cnt.hc YP load(r)||zh>=aD Z3 hi zw qJ zw k ze Z v Ze;qq char aJ Ze{}Zq zk<=n+1 zN zb i<=n Yq b.a Za zG y<1||y>n||aJ Zf zg aJ Zf zo hi zj hi,Yh cs Zf z5 hi!=i||r.a Za!=y zr}zb i-qJ>1)v[k++]={qJ z1 ZQ Yy 0,0};qJ Yw}zb k<2){++cnt.atomic;F Y;}qf cs=Y ZR k zL{ZI q=v Zd;J l=q.l,R=q.r,oo ze YV=-(Yh c[R]-Yh c[l-1]-zX Yh o[l-1])*(Yh p[R]-Yh p[l-1]zB q.g=Yh g[l-1]-Yh g[R];q.e=Yh e[l-1]-Yh e[R]Zq i=l;i<=R zN zn b.a Za;YV+=zX oo)*Zb p;oo+=Zb o ZZ e=E[b.a[ZQ]]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;cs|=t(q,r.g)>0;}
zJ cs){++cnt.bJ;F Y;}J as zQ 12,k);cnt.gU+=as<k;X mx zj eE,r ZG(Zn b.c<=B)mx zj mx,b ZG(zB qf g4=Y zK dy ze dy<(k>as?2:1)zd dy zu ix Ze;iota(ix,ix+k,0 z5 as<k){qe iB Zx(J a){qe w=t(v Yd,dy?b.g:r.g);F dy?-w:w;};sort(ix,ix+k,[&](Y6 b){I x=iB(a),y=iB(b);F x!=y?x>y:a<b;}zl zs a=dy?b:r;zs c=dy?r:b Zs c2=a.c;J g=a.g,e=a.e;qq qu zw b7 YF eg zw ee Y0 ec ze for(qq j zo j<(1u<<as)zL{zJ(j&511)Z1>=aD zC J d=zi j);qu^=1u<<d;J sign=((qu>>d&1)^dy)?1:ZE Zo w=v[ix Ym];c2+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.ar Zj c2>B||g<=0)qa zd cnt.bK;X val=log(X(g))-c2*bq-zz e zG val>mx Zu){mx=val;b7=qu;ec=c2;eg=g;ee=e YY b7){ab q=a ZR as zL zb b7>>j&1){ZI w=v[ix Zd];copy(c.a+w.l,c.a+w.r z1 Y2+w.l zl q.qF zS YV==ec&&q.g==eg&&q.e==ee&&YV<=B&&bA(q)){out=q;g4=qn YY zh>=aD zC}F g4;}}

qd bu{qj gO{J t,iW,g,e Zs c;}YE hO{gO a Ze;J gu,x,at;}YE hP{J qK zw qO zw jM zw gB zw bad zw im zw over zw iX zw seam zw li zw ri ze};

qt iT(hO&m,zs p,J at,J gn,qf qK){J lo=qK?1:gn z1 hi=qK?gn:n,x=p.a[at],qP=qK?gn:gn Z0 m.gu zo m.at=at;m.x=x;m.a Zl={at,p.a[qP]Yy 0,0}Zq h4:{-1,1}zu a Ze;copy_n(p.a,n+2,a)Zs c ze aN d{}Z4 at,j;(j=i+h4)>=lo&&j<=hi;i=j){J u zQ i,j),y=a Zd,a0=a Zi,b=a[u+1]zG j<Zb l||j>Zb r||i<V Zf.l||i>V Zf.r||bY Zk[a0]zC c+=zX V Zk.o)*V[a0].p-zX V[a0].o)*V Zk.p;d=d+E[a[u-1]]Zk+E Zk[a0]+E[a0][a[u+2]]-E[a[u-1]][a0]-E[a0]Zk-E Zk[a[u+2]];swap(a Zi,a[u+1]);m.a[m.gu++]={j,a[qP],d.g,d.e,c};}}}qt da(ab&z,J p,J t zM p<t)rotate(z.a+p,z.a+p z1 z.a+t z2 zG p>t)rotate(z.a+t,z.a+p,z.a+p+1 zl}qd eK{qj hF{J k,x,y;X r;}YE gk{J eZ zw dj zw aF zw ja zw ca zw fU ze}Ya iA(YC Z2 zs b,J cS,X floor,X qo,gk&ev){zJ a.g||a.c>B||b.c>B||au::eq(a,b)Z3 ia Ze,ib Ze zK zk<=n Yb){ia[Zz Za]Yw ib[b.a Za]Yw}zn 0,y zw dn zw nc ze hF cb Ze zK k zo k<n;k++zu u=Zz Zg,v=b.a Zg zG u!=v zM ib Zi<k)y^=u;qy{x^=u;dn++;}zb ia Y5<k){x^=v;dn--;}qy y^=v;}zb dn!=1 zr X qB=(abs(ia Zc-ib Zc)+abs(ia Zf-ib Zf)+.01)*(1.+zf k,n-k)/X(2*n Zn nc&&cb[nc-1].x==x&&cb[nc-1].y==y zM qB>cb[nc-1].r)cb[nc-1]={k,x,y,qB};}qy cb[nc++]={k,x,y,qB};}ev.eZ=nc;J as zQ 6,nc);partial_sort(cb,cb+as,cb+nc,[](qb hF&u,qb hF&v){F u.r!=v.r?u.r>v.r:u.k<v.k;});X af zj a Zt,floor)Ya g4=Y;J ul zw ur zw vl zw vr Y0 C YF G zw R Zm h ze h<as Z1+.00007<qo;h++){qe t=cb ZJ;J k=t.k;bu::hO l,r;bu::iT(l,a,ia[t.x],k,qn);bu::iT(r,a,ia[t.y],k,Y)zd ev.dj;
ZC l.gu Yb zM(i&7)==0 Z1+.000045>=qo zC qe p=l.a Za ZR r.gu YL zM cS==0&&i&&j zr qe q=r.a Zd Zs c=a.c+p.c+YV zG c>B zr aN d=E[p.iW][q.iW]+E[Zz Zg][Zz[k+1]]-E[p.iW][Zz[k+1]]-E[Zz Zg][q.iW];J g=a.g+p.g+q.g+d.g,e=a.e+p.e+q.e+d.e zG g<=0 zr X nv=log(X(g))-c*bq-zz e zG nv<=af+1e-13 zr af=nv;g4 ZD ul=l.at;ur=r.at;vl=p.t;vr=q.t;C=c;G=g;R=e;ev.ja=i&&j;ev.ca=J(a.c+p.c>B||a.c+YV>B);ev.fU=d.g!=0||d.e!=0;}}}zJ g4 zg out=a;bu::da(out,ul,vl);bu::da(out,ur,vr);Zr qF zS Zr c!=C||Zr g!=G||Zr e!=R||!au::bA(out))F Y zd ev.aF;zx}}

qd bl{qj i1{ab v;X qg=-1.e100,df YF gx zw aC zw fo zw dL zw i8 zw bh zw h2 zw qH ze};qU i1 a Ya h5(Zv h,X ph,X target){F!(h&7)&&ph<.985&&a.gx<J(55+1024*ph)&&a.df<.075*(.12+.88*ph)Z1+.0025<target;}qt hj(zs w,J fG,Zv h zM w Zt<=a ZG Zu||w.g<=0)F;ab q=w;q.qF zS YV!=w.c||q.g!=w.g||q.e!=w.e||YV>B||!au::bA(q))F;a.v=q;a ZG=q ZG zm a.bh=fG;a.h2=h zd a.dL;}qt fQ(zs r,zs t,zs m,zD++a.gx;J h=cI Ya fF=(h/32+(h&31)/8+(h&7))&1;qb ab*b=fF?&t:&m zG au::eq(r,*b))b=fF?&m:&t zG au::eq(r,*b))F;X st=zh,aD zQ qo-.0015,st+zf.0025,.075-a.df Zn st+.00006>=aD)F zd a.aC;ab p Ya jL=au::c6(r,*b,p,a ZG,aD z5 jL)++a.fo Zj a.dL Z1+.00005<aD&&!au::eq(a.v,r)&&!au::eq(a.v,*b)zu ii=a.bh;ab z zd a.qH zG au::c6(a.v,*b,z,max(r Zt,a ZG),aD)){++a.fo zd a.i8;hj(z,ii z1 h zl}zb jL)hj(p,1,h z5 zh+.00013<aD){ab q;eK::gk v zG eK::iA(q,r,*b,1,max(r Zt,a ZG),aD,v))hj(q,1,h zl a.df+=zh-st;}zs du(zs r){F a.dL&&(r.c>B||a ZG>r Zt+1e-13)?a.v:r;}}qt fO(zD zb zh>=qo)F;qp=af;YG ie zm b3::init zm ZC 4096 zN cC Za=-log(-log((i+.5)/4096. zB cC[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qw=zh,ds=ic Yz;YA)aO[zq Za]=W[zq Za][zq[i+1]];J b6 zw bZ Y0 fc zw jz zw iJ zw js zw aK ze X bc=qw Ye(qn){zb(cI&15)==0||aB-aK>=250000){bc=zh;aK=aB;}zb bc>=qo)F;X ag=Yp qU qf gH=Y;zJ gH&&ag>.38&&n>=39&&qo-bc>.27){gH ZD ab q Zj ek::ft(q,af Yy zf qo-.084,bc+.164))&&q Zt>ah Zu){qp=q;qT zm YG zF zc j)aO[zq Zd]=W[zq Zd][zq[j+1]];}
Yu)F;ag=Yp}qU qf fj=Y;zJ fj&&ag>.60&&n>=31&&qo-bc>.29){fj ZD ab q Ya g4=b5::ft(q,af,zf qo-.14,bc+.107 zB
#ifndef SEAM_BLOCKS_KEEP
zb g4&&q Zt>ah Zu){qp=q;qT()zd b5::iL;YG ZL zc k)aO[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
Yu)F;ag=Yp}dp::fN(ag z5 dp::bt&&ag>=dp::jj){ab current=qp;X a5=ah;hM::ft(qo);dp::final(qo);qp=ah>a5+1e-12?af:current;YG YA)aO[zq Za]=W[zq Za][zq[i+1]];dp::bt ze Yu)F;ag=(bc-qw)/(qo-qw zl eJ r{};r.ad=aT(n z2;J jy=(er&2)?aT(gh):3 ZR jy zd j zu d=aT(n z2 ZZ w=[](J k){F W[zq Zg][zq[k+1]];}zG w(d)<w(r.ad))r.ad=d;}++cI;J lo=n,hi YF bh=(er&2)?i9+aT(h3):4+aT(14);cG aY[64];zY hD dt;copy_n(zY iz,2,zY bv)ZZ cN Zx(J e){zn zq[e],y=zq[e+1];J*p=&W Zc Zf;dt.c4(*p,-zY S*(1+zY bc)zl;X T=(er&1)?ds:aa*(ic*(1.-ag)+.006*ag);ab g6,g9=qp;X g8=qp Zt,hf=ah;X dY=-1e100;J aF ze av::fI ae{};YW hJ wait{},d9{}Ya bH=Y,dS=Y,jK=Y,ej=Y,contains=Y Ya cY=Y,bC=Y zK k ze k<bh Yf){r.beta=(k+1==bh)?0.:iU+fA()*(iS-iU);r.eD=aa*jg*(1.-jq*ag)*fA zm r.dU=Yi g*bq;zY bc=k;r.cU(wait,k+2<bh,k);r.scan zm zb k&&bs&&aY[Y3].b==aY[Y3].c&&zY bv Zl&&aT(100)<dJ){qe p=&aY[Y3]Zj bs>1){bw<1>(r,p);bw<-1>(r,p ZS zb Z6 1)bw<1>(r,p);qy bw<-1>(r,p Yr aT(100)<ew&&((Z6 1)?bw<1>(r):bw<-1>(r)))++eo zG k)hR::jm(r.ad,r.ao)Zj ae.bK){qV qd av zd f3;X cK=ae.aC+max(0.,r.ao)Ya back=cK+dB Yz<ae.fF+hR::hX(ae.br z5 cS==2)back=back&&k<=2 Zj cS==3)back=back&&ag>.42 zG back){++f9;ae.reverse(dt);wait=d9;bH=jK;dS=ej;--k;cY ZD r.qQ=ae.other;r.qr=ae.br;r.ao=ae.fF;r.qH=-1.e100 zd ae.qk;}ae.bK=Y;}zb r.ao<-1e10 zC X qC=qp ZG zm J f4=dt.used;zY bc=k;d9=wait;jK=bH;ej=dS;bH|=dS;cG q=r.qQ;aY Zg=q;q.g0 zm
cN(Y2);cN(q.b);cN(q.d z5 q.b!=YV)cN(YV);lo zQ lo,Y2);hi zj hi,q.d);q.apply()zd ef ZZ cW Zx(J i zu&w=W[zq Za][zq[i+1]];dt.dF(w);aO[zq Za]=w;};cW(Y2);cW(q.d);cW(Y2+q.d-YV z5 q.b!=YV)cW(Y2+q.d-q.b);qT zm r.ad=r.qr Zj(YW cS&1)&&k+1<bh)dS=wait.apply(q,r.ad);X val=qp ZG zm b3::sample(r.ad,val)Zj val>dY){g6=qp;dY=val;aF=k Z0 bC=cY;contains=bH zG cY)++av::fC;}zb av::cS&&ae.qk<av::f0&&r.ao-r.qH<av::hl Yz&&k+1<bh){X aC=(val-qC)*aq zG aC<r.qH-av::gi Yz){ae.a6=q;ae.other=r.bm;ae.qP=f4;ae.aC=aC;ae.br=r.aG;ae.fF=r.qH-av::h8*r.eD*3.;ae.bK=qn YY(ef&63)==0||aB-aK>=250000){bc=zh;aK=aB zG bc>=qo zC}zb er&4){X db=(val-g8)*aq-zf 0,W[zq[r.ad]][zq[r.ad+1]])Zj(YW cS&4)&&k+1<bh)db+=wait.he zS db<-(gn Yz+em*T)&&!ae.bK)ql zv qf wv=aF&&bl::h5(cI,ag,qo);qU ab cr zG wv)cr=qp;dt.iR zS b3::qk)b3::cM(b3::qk>=bh)zd bZ Zj aF&&dY>g8+T/aq*g7[Z6 65535]){qp=g6 zG dY!=g8){++b6;jz+=aF;}qy++js Zj ah>hf){++fc zG contains)++YW f8 zG bC)++av::es zv qy{++iJ;qp=g9;}zb(er&1)&&bZ>=fV){X target=jf*pow(1.-ag,fT)+eC;ds=qX(ds*exp(ed*(target-X(b6)/bZ)),.004 Yz,jx Yz);b6=bZ ze}zb(er&8)&&qp Zt<ah-24.*T/aq){qp=af;lo ze hi=n;}zb hi>lo zM(hi-lo)*12>n)YG qy bE(lo z1 hi)Z4 lo;i<=hi ZB)aO[zq Za]=W[zq Za][zq[i+1]];}b3::sync zS wv)bl::fQ(af,cr,g6,qo zl}qd i2{qV qd dp;J cy Ze,dT Ze,ea Ze,first Ze Ze,ht[gK*8]Zs cT Ze,dE,ar,eR,iQ;bL by Ze YE hQ{ll qg;U qN;J aS,k;}ai[gK*2];J gX(J t,qb bL&an zu d=t ZE
for(;;zu b=first Zh Ym,cp ze ZC 8 ZB)cp+=__builtin_popcountll(an.a Za&by Zk.a Za);J qk=t-1-(b-ea Zk)+cp zG qk==ea Zk)F b zG qk<0||qk>=d)F 0;d=qk zv qf bj(X qo,J as,qf ay,ll bb){++dE;aW*aw=GA,*qr=GB;aW&bF=aw Zl;bF zZ J qB Ze,l Ze,o Ze,p Ze,freq Ze zZ z4 cy Za Yw o Za=ay?V Za.p:V Za.o;p Za=ay?V Za.o:V Za.p;}sort(cy z1 cy+n z1[&](Z8){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zE zc zy cnt Za ze bf Za zZ qG Za zZ by Za zZ}U bk zw cm=479811351 Zs dZ=dM;op Zl ze ZU cy Za;qB Zc Yw dT Za=ay?YI Zb l:Zb r;l Za=ay?YI Zb r:Zb l;++freq[dT Za];qG[l Za]zR i);by[dT Za]zR i z5!(i&31))bF.aV[i/32]=bk;op Za=(U(p Zc)<<32)+o Zc;dZ+=zX J(bk))*p Zc;bk+=op Za;cm^=cm<<13;cm^=cm>>7;cm^=cm<<17;bT Za=cm;bF YX zR i);bF.qN^=bT Za;}ZU cy Za;cT Za ze Z5 i zd j Yq cy Zd zG dT Za<=l Zd||(ay?bY Zc Zf:aL Zc Zf))cT Za+=o Zc*p Zf-o Zf*p Zc;}dZ+=cT Za;Zo qL=ay?Zb suc:Zb aV Zj qL zW)bF.aP zR i)Y1 qL){J j=qB Zf YP bf Za.cg(j)){bf Za zR j);gc Zd[cnt Zd++]=i zv freq Za+=freq[ZQ];ea Za=i-freq Za ZR 8 zL{qG Za.a Zd|=qG[ZQ].a Zd;by Za.a Zd|=by[ZQ].a Zd YY dZ>bb zg za t=n;t;--t)za d ze d zc d)first Zh Ym=ea Zh<=d?t:first[t+1]Ym;Zy);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl J qk=1,sz=8 Ye(sz<8*as)sz*=2;aI Zl.dc=dZ zK zU zM zO J dn Y0 dm=bb;qY(ht Yy sz*qD(J zB qe gy Zx(){++iQ;qE(ai,ai+as,ai+dn,[](qb hQ&a,qb hQ&b){F a ZG==b ZG?a.qN<b.qN:a ZG<b ZG;});dm=ai[as]ZG;dn=as;qY(ht Yy sz*qD(J zB
zF<dn zd j zu u=ai Zd.qN&(sz-1)Ye(ht Zi)u=(u z2&(sz-1);ht Zi=j+1 zv zK g ze g<qk zd g){zJ(g&63)&&zO ZI z=aw[g];J b=gX(t,z YX)zd ar;ZC 8 zN U qu=z.aP.a Za&qG Zh.a Za&by Zk.a Za Ye(qu zu k=i YN(qu);qu&=qu-1 zd eR;U a=qC(z,k)Zs bz=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32)-cT Zg Zs v=aI[g].dc+bz zG v>dm zr U qN=z.qN^bT Zg;J u=qN&(sz-1)Ye(ht Zi){ZI a5=ai[ht Zi-1]zG a5.qN==qN){bL x=z YX,y=aw[a5.aS]YX;x.gZ(k);y.gZ(a5.k);zJ memcmp(&x,&y,qD x)zC}u=(u z2&(sz-1 zl zJ ht Zi){ht Zi=++dn;ai[dn-1]={v,qN,g,k};}Ys v<ai[ht Zi-1]ZG)ai[ht Zi-1]={v,qN,g,k}zG dn==as*2)gy(zl}}zJ dn zg zb dn>as)gy zm qk=dn ZR dn zL{qe u=ai Zd;J k=u.k;cB Zh Zd=(u.aS<<9)|k;aI Zd.dc=u ZG;ZI y=qr Zd;y=aw[u.aS];y.qN=u.qN;y YX.gZ(k);y.aP.gZ(k)zK d ze d<cnt Zg zd d){J v=gc Zg Ym YP y YX.aR(bf Y5))y.aP zR v zl za d=(k>>5)Z0 d<=n/32 zd d)y.aV Ym-=op Zg;}swap(aw,qr zl ab q=qp Z4 n,h ze i;--i zu z=cB Za ZJ;Y2[ay?YI i:i]=cy[z&511];h=z>>9;}q.qF zS YV!=aI Zl.dc||YV>bb zg qf aJ Ze zZ ZU Y2 Za YP x||x>n||aJ Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aJ Zf zg aJ Zc ZD}qp=q;qT zm zx}qt find(zD za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qo)F;bj(qo,as,r,as==128?al.c:B zl}}qd i3{qV qd dp Ya iq(ZX p,J*qC,J*bS,X qo,ab&res){qz J Q=11;J n0=p zp,q zw l[Q]Yn a[Q]Ze,o[Q]Ze Yn cu Ze Yn aA Ze Yn c5 Ze[Q]zZ U bP[Q],hd zo{qV qd eG zK zk<=n0 Yb){aX Za=hx Za=bN Za ze zI=i Z0 j<=n0 YL)zb aL[Yl[p[ZQ]]][Yl[p[ZF]]])target Za[bN Za++]=j;}
za i=n0;i;--i)++aK,cH(i)zK zk<=n0 Yb)zb aX Za)hx[aX Za]=i Zq zk<=n0 Yb)zJ aX Za zM q==Q zg zI Yw j;j=hx Zd Yq Yl[p[ZF]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zv J first Ze Yn dZ Ze,qW Ze zK k ze k<n0;k++){zb k)cu Zg=cu[Y3]+(p Zg!=p[Y3]z2 zG k&&cu Zg!=cu[Y3])first[cu Zg]=k;aA[cu Zg]=k;zn Yl[p Zg];dZ Zc ze qW Zc=n0 ZE qm(dZ Zc<n0&&!b8[dZ Zc].cg(x))dZ Zc++Ye(qW Zc>=0&&!b8[qW Zc].cg(x))qW Zc--;}zb q<2 Z3 m=cu[n0-1],D zw iY[Q][Q];ZC q Yb){bP Za=hd zG hd>(~U(0))/(l Za z2 zg hd*=l Za+1 ZR i YL)iY Za Zd=D,D+=(l Za z2*(l Zd z2 Zq k:p)ZO ze y<l Za;y++)zb bY[Yl Zg][a Za Zf])c5[Yl Zg]Za=y Z0}qb ll fE=ZV 60 Zj zX D)*(m z2>1300000||m>12||zX n0 z2*D>4500000 Z3 qP[Q],qR ze ZC q Yb)qP Za=qR,qR+=l Za Z0 ZP ll>d((m z2*D),f((m z2*D),am(m*qR*q),mu(am zp)Zs hn Ze zZ qe cs Zx(J b,Yt s,J j){F((b*qR+qP Za+s)*q+j zl ZZ dg Zx(J k,Yt s,J j,J t Yq a Za[s];ZI x=V Zf Ya fail=c5 Zf Zd>t||max({s+t,dZ Zf,first[cu Zg]})>zf{s+t+n0-l Za-l Zd,qW Zf,k});F 4000000000LL*fail+zX o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zX bS Zg)*x.o;}zK b ze b<m;b++){J v=aA Zk;J gp=bS Y5-bS[v+1],go=qC[v+1]-qC Y5;ZC q Yb){ll x Zm z zo z<=l Za;z++){ZI u=V[a Za[z-1]];x+=zX gp)*u.o-zX go)*u.p ZR q YL)zb i!=j)am[cs(b,i,z,j)]=-x zv}J bt=m?20:0 Zq it ze it<=bt;it++){fill(d zA d zT fE);fill(f zA f zT fE);fill(mu zA mu zT fE)Zq zk<q Yb)zF<i YL zu w=l Zd z1 h=iY Za Zd;d[h+D*m+l Za*w+l Zd]=f ZJ ze
za b=m;b ZY b--)za s=l Za;s ZY s--)za t=l Zd;t ZY t--zu r=h+D*b+s*w+t,k=aA Zk Zs&v=d[r]Zj b<m)v=d[r+D]+am[cs(b Yo)]+am[cs(b,j,t,i)]zG s<l Za)v zQ v,d[r+w]+dg(k Yo,t Zn t<l Zd)v zQ v,d[r+1]+dg(k,j,t,i,s)Yr it<bt)za b ze b<m;b++)ZH l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=aA Zk,u=cs(b Yo),v=cs(b,j,t,i z5 s<l Za)f[r+w]zQ f[r+w],f[r]+dg(k Yo,t Zn t<l Zd)f[r+1]zQ f[r+1],f[r]+dg(k,j,t,i,s zB ll z=f[r]+am Zi+am Y5;f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZJ;mu Zi zQ mu Zi,z);mu Y5 zQ mu Y5,z Yr zO}za b=m ZE b ZY b--zu dz=aA Zk Z0 ZP ll>u(qR),cx((q z2*(dz z2,fE),hm(cx);ZC q Yb)ZH l Za;s++){zF<q YL)zb j!=i)u[qP Za+s]-=am[cs(b Yo)];}J W=dz Z0 cx Zl=hm[q*W]Zm k ze k<q;k++)ZO ze y<=dz;y++zu a=k*W+y,z=(q-k)*W+y zG cx Yd!=fE)ZH zf l Zg,dz-y);s++)cx[a+W+s]zQ cx[a+W+s],cx Yd+u[qP Zg+s]z5 hm Z7!=fE)ZH zf l[q-1-k],dz-y);s++)hm[z-W+s]zQ hm[z-W+s],hm Z7+u[qP[q-1-k]+s]zl hn Zk=hn[b+1]+cx[q*W+dz]zG it==bt zr ZC q Yb)ZH l Za;s++){ll h=fE Zq v ze v+s<=dz;v++)zb cx[i*W+v]!=fE&&hm[(i z2*W+dz-s-v]!=fE)h zQ h,cx[i*W+v]+hm[(i z2*W+dz-s-v]z5 h==fE zr ll hu=h+u[qP Za+s]-cx[q*W+dz]ZR q YL)zb i!=j)hu+=mu[cs(b Yo)]ZR q YL)zb i!=j){J k=cs(b Yo)Zs z=(hu/q-mu Zg)/(m z2;am Zg+=z zG abs(am Zg)>(ZV 45)zg}}}}ZP ll>().swap(f);ZP ll>().swap(d);ZP ll>i5((n0 z2*D)zK zk<q Yb)zF<i YL){J w=l Zd z1 h=iY Za Zd zK k=n0 ZE k ZY k--zu b=cu Zg,ji=aA Zk==k&&b<m;
za s=l Za;s ZY s--)za t=l Zd;t ZY t--zu r=h+D*k+s*w+t ZZ get Zx(Z8){F i5[D*(k z2+h+x*w+y]+(ji?am[cs(b,i,x,j)]+am[cs(b,j,y,i)]:0LL zl Zs z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&b8 Zg.cg(a Za[s])&&c5[a Za[s]]Zd<=t)z zQ z,get(s z1 t)+dg(k Yo,t Zn t<l Zd&&b8 Zg.cg(a Zd Zh)&&c5[a Zd Zh]Za<=s)z zQ z,get(s,t z2+dg(k,j,t,i,s zB i5[r]=z YY zO}qj bU{ll aC;U key;J qJ,aS;};ZP bU>bW={{0 Yy 0,-1}};J ht zQ n0+2,19);zV index(ZM ht);ZP pair<ll,J>>cO={{0,0}};J dn ze qm(!cO zW){pop_heap(cO zA cO.qo(zB qe[f,g]=cO.back zm cO.pop_back zS bW[g].qJ<0 zr bW[g].qJ=~bW[g].qJ YP(++dn&255)&&zO bU qp=bW[g];J x[Q],k zw dC ze ZC q Yb)x Za=Yi key/bP Za%(l Za z2,k+=x Za,dC+=o Za[x Za]zG k==n0){res=al Ye(k)res.a[p[--k]]=~bW[g].qJ,g=bW[g].aS;zx}ZC q Yb)zb x Za<l Za){J y=a Za[x Za]YP b8 Zg.cg(y)zr qf ok ZD zF<q YL)zb x Zd<c5 Zf Zd)ok=Y;zJ ok zr U key=Yi key+bP Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Ye(index ZJ&&bW[index ZJ].key!=key)h=(h z2&((ZM ht)-1)Zs c2=Yi aC+zX dC+qC Zg)*V Zf.p+zX bS Zg)*V Zf.o YP index ZJ zM bW zp>=200000){F Y;}index ZJ=bW.qv zm bW.qh({ZV 60,key Yy 0}zl J id=index ZJ;ZI u=bW[id]zG u.qJ<0||u.aC<=c2 zr u={c2,key,y,g};J z0=k+1==n0?m:cu[k+1],h0=D*(k z2 Zs ig=c2*(q-1)+hn[z0]zd x Za Zq z zo z<q;z++)zF<z YL)ig+=i5[h0+iY Z7 Zd+x Z7*(l Zd z2+x Zd];--x Za Zj cO zp>=450000 zg cO ZW(-ig,id);push_heap(cO zA cO.qo()zl}F Y;}ll ar,eR;J io,fW Ya jk(ZX p,X qo zu m=p.qv zS m<=1)zx
J qB Ze,qC Ze,bS Ze,lo Ze,hi Ze;bL all;YT)qB[Yl Za]=i Zq i:p)all zR Yl Za);U qN zw random=37499816439ULL ZR m zL{zn Yl[p Zd],l=Zb l,r=Zb r;bf Zc zZ ZO:Zb aV)zb YK(y))bf Zc zR y);qy l zj l,qB Zf z2 Zq y:Zb suc)zJ YK(y))r zQ r,qB Zf-1);lo Zc=l;hi Zc=r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)b8 Zh zR x)Yx<<13 Yx>>7 Yx<<17;bT Zc=random;qN^=random;}J o zw w ze YT)zJ YK(Yl Za))w+=V[Yl Za].p Z4 1,t ze i zc zy zn Yl Za Zj YK(x)){qC Zh=o;bS[t++]=w;}qy o+=Zb o,w-=Zb p;}ab q zG iq(p,qC,bS,qo,q))goto f6;{bL jH Ze={}zK z:p Yq Yl Z7 zK h:p){zn Yl ZJ Zj y==x||hi Zc>hi Zf||bY Zc Zf||bY Zf Zc zr qf ok=qn Zq a:V Zf.suc)zb YK(a)&&!aL Zc Yd&&lo Yd<=hi Zc){ok=Y;ql;}zJ ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zs d=zX V Zf.o)*Zb p-zX Zb o)*V Zf.p zG a<0||b<0 zM d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zu gS=YK(t)?lo Zh:qB Zh,b2=YK(t)?hi Zh:qB Zh Zj b2>max(lo Zc,lo Zf)&&gS<hi Zc)d+=zf 0LL,zX a)*V Zh.p+zX b)*V Zh.o zl}zb d>0||(d==0&&x<y))jH Zf zR x Yr zO}qj gl{bL an;U h;J bp Zs val;};ZP gl>a,b;ZP qq>trace;qU J eh[ZM 17];J qw Ze;a.assign(1,gl{all,qN Yy 0});trace ZN za t ze t<m zd t){qw Zh=trace.qv zS qw Zh>12000000 zg qY(eh Yy qD eh);b ZN zF<(J)a zp zL{zJ(++ar&63)&&zO ZI u=a Zd;bL aP Zq z ze z<8 zd z){U f=u YX.a Z7&b8 Zh.a Z7 Ye(f Yq z YN(f);f&=f ZE zJ u YX.aR(bf Zf))aP zR y zl}za z ze z<8 zd z){U f=aP.a Z7 Ye(f){
J y=z YN(f);f&=f-1 zG aP.aR(jH Zf))qa zd eR Zs qg=u.val+zX u.bp+qC Zh)*V Zf.p+zX bS Zh)*V Zf.o;bL an=u YX;an.gZ(y);U h=u.h^bT Zf;J id=h&131071 Ye(eh[id]){ZI v=b[eh[id]-1]zG h==v.h&&!memcmp(&v YX,&an,qD an)zC id=(id z2&131071;}zJ eh[id]zM b zp==65536 zg b.qh({an,h,u.bp+V Zf.o,ZV 61});eh[id]=b.qv zm trace.qh(0 zl J k=eh[id]-1 zG qg<b Zg.val)b Zg.val=qg,trace[qw Zh+k]=(j<<9)|y zv}zb b zW zg a.swap(b zl q=al Zq i=m-1,k ze i ZY--zy qq h=trace[qw Za+k];Y2[p Za]=h&511;k=h>>9 zv f6:q.qF zm J aJ Ze zZ ZU Y2 Za zG x<1||x>n||aJ Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aJ Zf zg aJ Zc zo}zb YV<al.c){qp=q;qT(zl zx}qt ft(zD ZP ZP J>>be(1);YT)be Zl.qh(i)Ye(!be zW Z1<qo){qe p=qQ(be.back(zB be.pop_back zm J m=p zp,a zw b zw af ze ZC m ZB zu lo=n,hi ze zI Yw j<m zL{ZI v=V[Yl[p Zd]];lo zQ lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZQ]zC zb j+1<m&&hi>=p[j+1]zr J d zQ j+1-i,m-ZF+i z5 d>af)af=d,a=i,b=j+1 YY af){be ZW(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);be.qh(qQ(p)ZS{++io ZR m zL b8 Zd zZ fW+=jk(p,qo zl}}}qd i4{J cL ze qf bz(Z8){F Zb r<V Zf.l||(aL Zc&bY Zf).any(zl qt ft(){zP){cL+=erase_if(Zb suc,[&](J y){F bz(x,y zl);erase_if(Zb aV,[&](J y){F bz(y,x zl zl}}qd SP{qj bg{J O,P;zV v;};J jo,ju,fs,hb Ya qC(qb bg&a,qb bg&b){F zX a.P)*b.O>zX b.P)*a.O;}ZP ZP J>>b9(Zw an,qf gW){ZP ZP J>>z Ye(an.any()){size_t x=an._Find_first zm an.qI(x);z ZW(1,x);ZI v=z.back zm for(size_t i ze i<v zp zN
J u=v Za ZZ qu=bY Zi|aL Zi;qu=(gW?qu:~qu)&an;an^=qu;for(size_t y=qu._Find_first zm y<N;y=qu._Find_next(y))v.qh(y);}}F z;}

qf iw(ZX v,ZP bg>&out,zD J n=v.qv zS n>14 Z3 aQ=ZM n;zV O(aQ),P(aQ),hy(aQ),jO(aQ);ZP ll>val(aQ);J qu Ze zZ ZC n ZB)zF<n zL zb bY[v Za][v Zd])qu Za|=ZM j Zq m zo m<aQ zd m YZ zi m),r=m^(ZM j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hy[m]=hy[r]|qu Zd;}za fz=aQ ZE fz;){zb zO J aM Zm m=fz;m;m=(m-1)&fz)zJ(hy[m]&fz&~m)){zJ aM||zX P[m])*O[aM]>zX P[aM])*O[m]||(zX P[m])*O[aM]==zX P[aM])*O[m]&&zt(qq)m)<zt(qq)aM)))aM=m;}zJ aM zg za m zo m<=aM zd m)zb(m&~aM)==0){ll w=ZV 62;J bI=-1 Zq x=m;x;x&=x-1 YZ zi x z5 qu Zd&m zr J q=m^(ZM j)Zs z=val[q]+zX V[v Zd].o)*P[q]zG z<w){w=z;bI=j zv val[m]=w;jO[m]=bI;}bg a{O[aM],P[aM],{}}Zq m=aM;m;YZ jO[m]zG j<0 zg a.v.qh(v Zd);m^=ZM j;}Zr qh(qQ(a zB fz^=aM;}++hb;zx}qf bj(ZX et,ZP bg>&out,zD zb zO++fs zG et zp==1){zn et Zl;Zr qh({Zb o,Zb p,{x}});zx}Zw qu zK x:et)qu zR x)ZZ z=b9(qu,qn)Ya ci=z zp>1;zJ ci){z=b9(qu,Y z5 z zp==1)F iw(et,out,qo);sort(z zA z zT[](ZX a,ZX b){F aL[a.front()][b.front()];})zd ju;}qy++jo;for(Zo v:z){ZP bg>p YP bj(v,p,qo)zg for(ZI j:p){Zr qh(qQ(j zB qm(!ci&&out zp>=2&&qC(Zr back(),out[out zp-2])){bg b=qQ(Zr back(zB Zr pop_back zm ZI a=Zr back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zT b.v zA b.v.qo(zB}}}zb ci)stable_sort(out zA out zT qC);zx}

J ex zw ez zw dH zw ey ze X fq ze qf dI(ab&q,zD++ex;X t0=zh;J qB Ze,cnt Ze,rem Ze zZ ab t{}Zq zk<=n Yb Yq Y2 Za zG y<1||y>n zg qB Zf Yw}za x zo x<=n;x++){cnt Zc=J(Zb aV zp)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zO J L=t0,b ze qm(L<n&&(b+=rem[L])<L-t0 z2++L;J bI ze zI zo j<=n YL)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bI||qB Zd<qB[bI]))bI=j;zJ bI zg t.a[t0]=bI;cnt[bI]=ZE--rem[V[bI].r]Y1 V[bI].suc)--cnt Zf;}J at Ze zZ YT Yq t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aV)zJ at Y5 zg at Zf Yw}t.qF()zd ez;fq+=zh-t0;ey+=equal(t.a z1 t.a+n z1 Y2 z2 zG t.c>B zg++dH;q=t;zx}

qf jl(ab&q,zD zV z(n);iota(z zA z zT 1);ZP bg>eU;zJ bj(z,eU,qo)Z3 p zw at Ze zZ for(Zo b:eU)za x:b.v){at Zc=++p;Y2[p]=x;}zb p!=n zg zP zM at Zc<Zb l||at Zc>Zb r)F dI(q,qo)Y1 Zb suc)zb at Zc>=at Zf zg}q.qF zm zx}qt dK(zM n<20)F;ab z zG jl(z,zh+.028)&&z.c<=B){qp=z;qT(zl}}

J main(){read zm al.c=ZV 62;construct(0. z5 n>1){ZC 65536 ZB)g7 Za=log((i+.5)/65536.);ZC 8&&(!aj||i<2)ZB)construct(fA()*.25 z5!aj)SP::dK zm zJ aj){dN::fS zm construct(0.,qn);zJ aj){qp=al;gD(bR*.8 zl zJ aj)hI::aE(bR*.81 z5!aj)i3::ft(bR*.26);zJ aj)i2::find(bR*.68 zl qp=al;YG zJ aj)eL(zh,bR,qn)Zj aj Z1+.002<bR){i4::ft zm qp=af;YG ik(Q+n*85000.);X fr=.09;fe zm X bc=zh;eL(bc,bc+(bR-bc)*fr,Y);fO(bR zl}zs res=aj?bl::du(af):al;

YT)printf("%d%c",res.a Za," \n"[i==n]zl
