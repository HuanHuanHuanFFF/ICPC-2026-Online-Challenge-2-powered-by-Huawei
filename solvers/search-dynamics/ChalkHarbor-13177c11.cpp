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
#define Zi zm zb
#define Zj ;zb
#define Zk [u]
#define Zl *(pp[b]-pp[a])-zW po[b]-po[a]
#define Zm [b]
#define Zn [0]
#define Zo ze za
#define Zp qa qe&
#define Zq =read zm
#define Zr ;za
#define Zs zz zb
#define Zt +1.e-13
#define Zu long long
#define Zv bitset<N>
#define Zw =[&]
#define Zx ;ll
#define Zy .clear zm
#define Zz zD<=n/8 zJ za k zo k<256 zd k zt i=j*8+zi k
#define ZA .qh()
#define ZB zd i
#define ZC zC<
#define ZD out.
#define ZE -1;
#define ZF j-1
#define ZG za s ze s<=
#define ZH qe&
#define ZI =qn;
#define ZJ <-zX S/2
#define ZK ;zD<
#define ZL za k ze k
#define ZM template<
#define ZN [h]
#define ZO 1<<
#define ZP .qh
#define ZQ za y
#define ZR qc<
#define ZS qa J
#define ZT i-1
#define ZU a.a
#define ZV zl qz
#define ZW zW po
#define ZX z2 zn
#define ZY 1LL<<
#define ZZ .emplace_back
#define Z0 qa zU&
#define Z1 >=0;
#define Z2 ;qe
#define Z3 +1;
#define Z4 zG zo j<
#define Z5 d9()&
#define Z6 [z]
#define Z7 J x,J y
#define Z8 D>0?
#define Z9 ;i++
#define Ya make_unique<array<array<iN,2>,N
#define Yb [a]
#define Yc ;ql
#define Yd zg J
#define Ye zd k
#define Yf u.b=u.
#define Yg st.
#define Yh qq.
#define Yi i+1
#define Yj as zO as,
#define Yk am.a
#define Yl [d]
#define Ym ={},
#define Yn ;qf
#define Yo ,i,s,j
#define Yp (bg-qw)/(qp-qw);
#define Yq &&zh
#define Yr zv a,
#define Ys zt y=
#define Yt zl zb
#define Yu zI i=
#define Yv qz zb
#define Yw J i,J
#define Yx bg=zh zF bg>=qp
#define Yy bY+l,bY+p zZ fg
#define Yz ;random^=random
#define YA *aa
#define YB zC zc i
#define YC be<Y>(ad,ad+t,ad+u);qz za u
#define YD <=qp zd
#define YE qi qt
#define YF qH zm
#define YG p[a+1]
#define YH out,
#define YI n+1-
#define YJ bQ>0?
#define YK all.ci
#define YL aO::
#define YM =i;
#define YN ;j++
#define YO *p=zq
#define YP *64+qs
#define YQ !as zS J qp zO
#define YR zF!
#define YS beta*max(-250000,zf 0,qL)
#define YT ;qk
#define YU +=100.*(exp(ag)-exp(a7))/
#define YV ze J
#define YW zE i
#define YX qy J
#define YY qi J
#define YZ bX::
#define Y0 .ao
#define Y1 zu zb
#define Y2 zt j=
#define Y3 zI y:
#define Y4 std::
#define Y5 q.qB=v-bE
#define Y6 q.a
#define Y7 k-1
#define Y8 f.qP.
#define Y9 eD*jitter
#define Xa J a,J
#line 16 "ChalkHarbor-pass1.cpp"
#define F return
#define J int
#define X double
#define Y false
#define qa const
#define qb continue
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
#define qo unsigned
#define qp end
#define qq cur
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
#define qN static
#define qO clamp
#define qP move
#define qQ span
#define qR memcpy
#define qS retain
#define qT right
#define qU using
#define qV high
#define qW left
#define qX base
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
#define zq qq.a
#define zr )qb;
#define zs __builtin_popcount(
#define zt ){J
#define zu ;}}
#define zv qa ac&
#define zw i){
#define zx F qn;
#define zy .qx(),
#define zz ));
#define zA .000002*
#define zB X qp){
#define zC za i ze i
#define zD za j ze j
#define zE za zk zc
#define zF ;zb
#define zG za j
#define zH zb!
#define zI ;za
#define zJ zd j)
#define zK ){zb
#define zL zd zw
#define zM zh>=qp zg
#define zN za x zo x zc x
#define zO =zf
#define zP .set(
#define zQ =0,
#define zR .qp(),
#define zS )qm;
#define zT t zo t zc t
#define zU qc<J>
#define zV .empty()
#define zW ll(
#define zX ab::
#define zY ={};
#define zZ +1,
#define z1 zG zo j zc j
#define z2 zE zw
#define z3 )zF
#line 16 "ChalkHarbor-short.cpp"
qU qd std;qU ll=Zu;YX N=508;X bT=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qd hE{char eV[ZO 16];zn 0,y ze YY qr(zK x>=y){x ze y=(J)fread(eV,1,qD eV,stdin z3!y)F 0;}F eV[x++];}ll read(qf f=Y zt c=qr zm ql(c<=32&&c)c=qr zm ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yt f zt k=1000;a*=k zF c=='.'){c=qr zm ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zu uint64_t dJ=14536031621304249141ULL;qi uint32_t d9(){dJ^=dJ<<7;dJ^=dJ>>9;F(uint32_t)dJ;}YY aV(J n){F J((uint64_t(d9())*n)>>32 zl qi X fA(){F(d9()+.5)*0x1p-32;}qk aR{J g,e;};qi aR operator+(aR a,aR b){F{a.g+b.g,a.e+b.e};}qi aR operator-(aR a,aR b){F{a.g-b.g,a.e-b.e};}qk eJ{J l,r,o,p;zU aX,suc;};J n,m Zx B,dM;X bA;eJ V Ze;J Q;aR E Ze Ze;J b3 Ze,nt;Zv b8 Ze,aL Ze;J dl Ze YT ac{J a Ze zY ll c YV g zQ e ze qt qI(){c=dM;g=Q;e ze ll o ze ZX a Za;c+=o*Zb p;o+=Zb o;aR s=E[a[ZT]]Zc;g+=s.g;e+=s.e zu X qh()qa{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bA-zA e zu qq,ah,am;X ag=-1e60 Yn aj=Y;qt read(){qU hE::read;n Zq ll L Zq B Zq bA=1./B;z2 Q+=read(1);eJ&h=V Za;h.o Zq h.p Zq dM+=L*h.p+read()*h.o;}YW)z1)E Za Zd.g=read(1);YW)z1)E Za Zd.e=read(1);m Zq za zk<=m ZB zt u=read(),v Zq V Zk.suc.qg(v);V[v].aX.qg(u zl J cnt Ze;z2 V Za.l Zq V Za.r Zq zH(cnt Za=(J)V Za.aX zp))b3[nt++]YM}ZC n zL zn b3 Za;Zb l zj Zb l,1+(J)b8 Zc.qj(zz ZQ:Zb suc){V Zf.l zj V Zf.l,Zb l+1);b8 Zf|=b8 Zc;b8 Zf Zc=qn YR--cnt Zf)b3[nt++]=y zu
za i=n ZE i Z1--zw zn b3 Za;Zb r zO Zb r,n-(J)aL Zc.qj(zz ZQ:Zb aX){V Zf.r zO V Zf.r,Zb r-1);aL Zf|=aL Zc;aL Zf Zc ZI}++dl[Zb r]zu qt qS(){zb Yh c<am.c)am=qq zF Yh c<=B){X v=qq ZP Zi v>ag){aj ZI ah=qq;ag=v zu}qd dN{qk hx{J u,d8 Zx e9;}YT Cut{ZR hx>dP[N+2];J ff[N+2],cu[N+2],q[N+2];qN YX S zQ T=N;qt dn(Z7,ll as){dP Zc.qg({y,J(dP Zf zp),as});dP Zf.qg({x,J(dP Zc zp)-1,0}zl qf bfs(){qY(ff,0,qD ff);ff Zn zo q Zn YV h zQ t zo ql(h<t){zn q[h++];for(ZH a:dP Zc)zb a.e9>0&&!ff[a.u])ff[a.u]=ff Zc zZ q[t++]=a.u;}F ff[T];}ll push(J x,ll as){zb x==T)F as zI&k=cu Zc;k<(J)dP Zc zp Ye){hx&a=dP Zc Zg zF a.e9>0&&ff[a.u]==ff Zc+1){ll z=push(a.u,zf as,a.e9 Zs z>0){a.e9-=z;dP[a.u][a.d8].e9+=z;F z zu}ff Zc ze F 0;}qt fs(){ql(bfs()){qY(cu,0,qD cu)Yc(push(S,ZY 60)>0){}}}};Cut gt;J c5 Ze,cX;X pr Ze;qt fu(Z0 s){ll O zQ P=0 zd cX Zr x:s)O+=Zb o,P+=Zb p,c5 Zc=cX,gt.dP Zc.clear Zi s zp>1){gt.dP Zn Zy gt.dP Ze Zy za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gt.dn(0,x,z);Yv z<0)gt.dn(x,N,-z)Y3 Zb aX)zb c5 Zf==cX)gt.dn(x,y,ZY 58 zl gt.fs zm zU a,b zI x:s)(gt.ff Zc?a:b).qg(x);zH a zV&&!b zV){fu(a);fu(b);F zu X f=5.*P/(O+5.*P)zI x:s)pr Zc=f;}qt fS(){zU all(n);iota(all zy all zR 1);fu(all zl}qf jo(J l,J r,zB J k=r-l+1 zF k<2||k>20 Yd id Ze Ym pr[21]Ym ok[21]zY J a[21];ZC k zL zn zq[l+i];a Za=x;id Zc=ZO i;}ZC k zL zn a Za Y3 Zb aX)pr Za|=id Zf ZK k zJ zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZO i;}
ZS L=ZO k;qy ll gr=ZY 61;qN ll f[ZO 20];qN J f5[ZO 20];qN qo char cy[ZO 20];fill(f zZ f+L,gr);f Zn ze f5 Zn Zo s ze s<L-1 zd s)zb f[s]!=gr zK(s&8191)==0 Yq>qp Yd v=ok[zs s)]&~s Yc(v Y2 zi v);v&=v-1 zF pr Zd&~s zr J t=s|(ZO j);eJ&h=V[a Zd]Zx g=f[s]+zW f5[s])*h.p zF g<f Zh){f Zh=g;f5 Zh=f5[s]+h.o;cy Zh=j zu}zb f[L-1]==gr Yd z=L-1 Yu r;i>=l;--i Y2 cy Z6;z^=ZO j;zq Za=a Zd;}zx}qt gA(X qp zt hc zQ l zo za zk<=n Yq<qp zL hc zj hc,V[zq Za].r)Zj hc==zw jo(l,i,qp);l=Yi zu Yh qI zm qS(zl qd bj{qU Bits=Zv;qU U=uint64_t YT Lot{U free[8]{},aI YV qr Ze,qK Ze,qV zQ a3 zQ qB ze qt open(){qr Zn zo za zT){qr Zh=t Z3 qK Zh=t ZE J q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qK[n+1]=n;}qt put(J x){J q=x>>6;U az=free[q]&(~U(0)<<(x&63 zz zH az){U qu=aI&(~U(0)<<(q+1 zz zH qu){qV=n Z3 F;}q=qs(qu);az=free[q];}J j=q YP(az);free[q]^=az&-az YR free[q])aI^=U(1)<<q;qV zj qV,j z3 j<=a3){--qB zF j==a3)a3=qK Zd;}qr[qK Zd]=qr Zd;qK[qr Zd]=qK Zd;}J qw(J d zK d<=0)F 1 Yc(qB<d)++qB,a3=qr[a3]Yc(qB>d)--qB,a3=qK[a3];F a3+1 zu;Bits bH(ZS*eu,J k zK k<1||k>n)F{};J l=1,r=YI k;Bits ic,aX,dE;ZC k zL zn eu Za zF ic Zc||aX Zc)F{};l zj l,Zb l-i);r zO r,Zb r-i z3 l>r)F{};ic zP x);aX|=b8 Zc;dE|=aL Zc;}aX&=~ic;dE&=~ic zF(aX&dE).any())F{};J br Ze{},link Ze{};YW)zH ic Za zK aX Za)l zj l,V Za.l+1 z3 dE Za)r zO r,V Za.r-k);J d=aX Za?1:V Za.r;link Za=br Yl;br Yl YM}zb l>r)F{};Lot p;p.open zm J m zQ delta Ze{}zI b zo b zc b){
zG=br Zm;j;j=link Zd){p.put(dE Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YR m||p.qV<h zr
#line 77 "ChalkHarbor-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YR v&&t>=l)ans zP t zl F ans zu qd hB{YX K=20;qU U=qo;J qW Ze,qT Ze,cV Ze Ze,c8 Ze[K],da Ze[K],aA Ze,c0 Ze Zx ar,eR,iY;J width Yn gf(zB z2 zH(i&31)Yq>qp zg qe bH=bj::bH(&i,1 z3 bH.none()Yd a=1,b=n Yc(!bH Yb)++a Yc(!bH Zm)--b;qW Za=a;qT Za=b;}fill(dl,dl+n zZ 0);z2 V Za.l=qW Za;V Za.r=qT Za zd dl[qT Za];}zx}ll ei[K][2][1024];qi ll at(J s,J c,J j){F cV[c8[s][c]][c8[s]Zd];}qf bm(zB width YV id Ze Ym qX Ze Ym used ze fill(aA,aA+n zZ 0);fill(c0,c0+n zZ 0)zI zT){zN)zb Zb l==t zt h=zi~U(used Zs h==K){width=K Z3 F Y;}width zj width,h+1);id Zc=h;used|=ZO h;zG=t;j<=Zb r zJ c8 Zd ZN=x;c0[Zb r]|=ZO h;}aA Zh=used;used^=c0 Zh;}zb zh>qp||!width zg ll lower=dM;YW)Z4 i zJ{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ah=(aL Za Zd||V Za.r<=V Zd.l)?u:(aL Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ah;cV Za Zd zj 0,u-ah);cV Zd Za zj 0,v-ah Yt lower>B zg ZS qv=ZO width,az=width/2,lo=ZO az,hi=qv>>az;J cE[K+1]Ym aN zQ fV ze zU key(qv)ZK qv zJ key Zd=cE[zs j)]++zI zT){fV+=zs c0 Zh);qX Zh=aN;aN+=cE[t-fV];}zb zh>qp zg qy ll gr=ZY 61;ZR qo char>dV(aN);ZR ll>al[]={ZR ll>(qv,gr),ZR ll>(qv,gr)};zU aI[2];al Zn Zn=lower;aI Zn.qg(0)zI zT zK zh>qp Yd a=(t-1)&1,b=1-a;aI Zm Zy ll constant[K]zI h ze h<width zd h)zb aA Zh>>h&1){zn c8 Zh ZN,q Zo y:Zb aX)zb V Zf.r>=t)q|=ZO id Zf;da Zh ZN=q Zx z ze z1)zb V Zd.r>=t)z+=cV Zc Zd;constant ZN=z;Z4 lo zJ ei ZN Zn Zd=ei ZN Zn[j&(ZF)]+at(t,h,zi j zz
Z4 hi zJ ei ZN[1]Zd=ei ZN[1][j&(ZF)]+at(t,h,az+zi j)zl za s:aI Yb){zH(++ar&8191)Yq>qp zg ll qh=al Yb[s];al Yb[s]=gr;J ai=aA Zh&~s,cT=ai&c0 Zh zF cT zK cT&(cT-1)zr ai=cT;}ql(ai){J h=zi ai);ai&=ai-1 zF da Zh ZN&~s zr J qr=(s|(ZO h))&~c0 Zh zd eR Zx v=qh+constant ZN-ei ZN Zn[s&(lo-1)]-ei ZN[1][s>>az]zF v>B){++iY;qb;}zb v>=al Zm[qr]zr zb al Zm[qr]==gr)aI Zm.qg(qr);al Zm[qr]=v;dV[qX Zh+key[qr]]=h Y1 aI Zm zV zg}ac q=qq;J s Zo i=n;i;--i zt h=dV[qX Za+key[s]];Y6 Za=c8 Za ZN;s=(s|c0 Za)^(ZO h zl q.qI Zi s||q.c!=al[n&1]Zn||q.c>B Yd qB Ze zY ZX Y6 Za YR x||x>n||qB Zc||Zb l>i||Zb r<i zg ZQ:Zb aX)zH qB Zf zg qB Zc YM}qq=q;qS zm zx}qt aD(zB zH gf(qp))F;qq=am;gA(qp z3!aj)bm(qp zl}X ba Ze;qt construct(X cG,qf iso=Y zt cnt Ze,rem Ze zY X iL Ze Zx O Ze,P Ze Yu n ZE i Z1--zw zn b3 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aX.qv zm ZH s=Zb suc Zj s zp>1)sort(s zy s zR[&](Yw j){F O Za*P Zd<O Zd*P Za;})Zr y:s)zb V Zf.aX zp==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}ba Zc=iL Zc=5.*P Zc/(O Zc+5.*P Zc)+cG*(fA()-.5 z3 iso)iL Zc=dN::pr Zc+cG*(fA()-.5);rem Zc=dl Zc;}za zT zt ax=t,q ze ql(ax<n&&(q+=rem[ax])<ax-t+1)++ax;X key=-1.e80;J x ze z1)zH cnt Zd&&V Zd.l<=t&&V Zd.r<=ax&&iL Zd>key){x=j;key=iL Zd;}
#line 118 "ChalkHarbor-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bB Ze,bb Ze;J sl Ze,sr Ze;aR cR Ze;J gB Ze;YY le(J x){J v=bB Zc zF v)F v;v=Zb l Y3 Zb aX)v zj v,ix Zf+1);F bB Zc=v;}YY ri(J x){J v=bb Zc zF v)F v;v=Zb r Y3 Zb suc)v zO v,ix Zf-1);F bb Zc=v;}YE bF(J l,J r,qf qH=Y zt*a=zq Yu l;i<=r zL zn a Za;eJ&h=V Zc;ix Zc YM po Za=po[ZT]+h.o;pp Za=pp[ZT]+h.p;sl Za=i-h.l;sr Za=h.r-i;cR[ZT]=E[a[ZT]]Zc;zH qH){za u:h.aX)bb Zk Zo u:h.suc)bB Zk ze}}cR[r]=E[a[r]][a[r+1]];}qt qH(){qY(bB,0,qD bB);qY(bb,0,qD bb);bF(1,n,qn zl qi qf shift(J b,J c,J d){zH d)zx J*z=d>0?sr:sl;J h=abs(d);zG=b Z3 j<=c zJ zb z Zd<h zg zx}qi qf jB(Xa b,J d){zb b==a+1)F ri(zq Zm)>=d Yu b;i>a;--zw zb sr Za<d-b zg zG:V[zq Za].suc)zb ix Zd>b&&ix Zd<=d zg}zx}qi qf d8(Xa c,J d){zb c+1==d)F le(zq Yl)<=a+1 Yu c Z3 i<=d zL zb sl Za<c-a zg zG:V[zq Za].aX)zb ix Zd>a&&ix Zd<=c zg}zx}qk b4{J a,b,c,d Zx dc;aR dx;qi qf ok()qa{zb b==c zK b-a<=d-c)F jB(a,b,d)&&shift(c,d,a-b);F d8(a,c,d)&&shift(a,b,d-c zl F jB(a,b,d)&&d8(a,c,d)&&shift(b,c,d-c-(b-a)zl YE gW(zt YO zF b==c){dx=E[p Yb][p[b+1]]+E[p Zm][p[d+1]]+E[p Yl][YG]-cR Yb-cR Zm-cR Yl;dc=ZW Yl-po Zm)Zl)*(pp Yl-pp Zm ZV{dx=E[p Yb][p[c+1]]+E[p Yl][p[b+1]]+E[p[c]][YG]+E[p Zm][p[d+1]]-cR Yb-cR Zm-cR[c]-cR Yl;dc=ZW Yl-po Zm)Zl)*(pp Yl-pp Zm)+ZW Yl-po[c])*(pp[c]-pp Zm)-ZW[c]-po Zm)*(pp Yl-pp[c]zl}YE apply(zt YO;zn b-a,y=c-b,z=d-c;
zH y zK x<=z){qR(gB,p+a zZ x*4);memmove(p+a zZ p+b zZ z*4);qR(p+a+z zZ gB,x*4 ZV{qR(gB,p+b zZ z*4);memmove(p+a+z zZ p+a zZ x*4);qR(p+a zZ gB,z*4 zl}Yv x==z){za zk<=x ZB)swap(p[a+i],p[c+i]ZV{qR(gB,p+a zZ x*4);qR(gB+x,p+c zZ z*4);memmove(p+a+z zZ p+b zZ y*4);qR(p+a zZ gB+x,z*4);qR(p+c+z-x zZ gB,x*4 zl Yh g+=dx.g;Yh e+=dx.e;Yh c+=dc zF y&&x==z){J u=po Zm,v=pp Zm;bF(a zZ b);u=po Zm-u;v=pp Zm-v zI k=b Z3 k<=c Ye){po Zg+=u;pp Zg+=v;}bF(c zZ d);}qz bF(a zZ d zl};X aa zo J gg Ze,hq Ze Ze;qt h7(X an){X s zQ s2 YV qj ze z2 qe h Zw(J j){F E Za Zd.g-an*zA E Za Zd.e;};J t ze z1)zb i!=j&&!b8 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r+1){zb aL Za Zd&&(aL Za&b8 Zd).any()zr hq Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hq Za,hq Za+t,[&](Z7){F h(x)>h(y zl);gg Za=t;}zb qj)aa zj 50.,sqrt(max(0.,s2/qj-(s/qj)*(s/qj)))zl YY cZ(J h zt t=Z5 7 Zj t<2)F h zF t<5)F zf h,12 z3 t==5)F zf h,4);F 1+aV(h zl YY length(){F 1+zi(Z5 0x3fff)|0x4000 zl qi qf gd(b4&u,J fY){J i=1+aV(n),x=zq Za zF fY<4){qf i0=Z5 1;J h=i0?ri(x)-i:i-le(x z3 h<1 Yd j=1+aV(cZ(h Zs i0){u.a=i ZE Yf c YM u.d=i+j;}qz{u.a=i-j ZE Yf c=i ZE u.d YM}zb fY>=2&&j>1){zb i0)u.c=u.d ZE qz Yf a+1 zu Yv fY<8 zK i==n Yd j=Yi+aV(cZ(n-i zz u.a=i ZE u.d=j Zj fY<6 zK Z5 1)u.c=u.b zO i+length()-1,ZF);qz Yf c zj i,j-length()ZV{J l=length(),r=(Z5 1)?l:length Zi l+r>j-Yi zg Yf a+l;u.c=u.d-r zu qz{J k=gg Zc YR k Yd v=hq Zc[aV(zf k,8+aV(48)))];J j=ix[v]zF Yi==j zg
J t=length Zi Yi<j zK Z5 1){u.a YM Yf c=j ZE u.d zO n,j+t-1 ZV{u.a zj 0,i-t);Yf c YM u.d=ZF zu qz{u.a=j ZE u.d YM Yf c=(Z5 1)?zf ZT,j+t-1):max(j,i-t zl}zx}ll iD zQ h4 zQ fK ze



qd cs{qk hK{qN YX C=2048,H=8 YT cC{X bc;qo short x[4],y[4];};cC iM[C]{};J e4 zQ aN zQ aw ze ZM class ac,class b4>YE f2(zv p,qa b4&v,X f){zb f<.09||f>=.60||(++e4&7))F;cC&e=iM[aN++&(C-1)];e.bc=p ZP zm ZS b[4]={v.a,v.b,v.c,v.d};ZC 4 Z9){e.x Za=p.a[b Za];e.y Za=p.a[b Za+1];}}ZM Y4 size_t N>J hb(J n,X an,X dK,ZS(&bD)Ze Ze,X*YH X*in,J cz=0){Y4 fill_n(YH n zZ 0.);Y4 fill_n(in,n zZ 0.);aw ze ZS k=Y4 zf aN,C),gu=aN-k,m=k-H zF m<=0)F 0;X d7[C],bP=0. ZK m zJ{qa cC&e=iM[(gu+j)&(C-1)];X hi=e.bc zI h zo h<=H;h++)hi=Y4 max(hi,iM[(gu+j+h)&(C-1)].bc);bP+=(d7 Zd=(hi-e.bc)*an zl bP/=m ZK m zJ{qa cC&e=iM[(gu+j)&(C-1)];J k Zo t zo t<4;t++)zb bD[e.x Zh][e.y Zh]<bD[e.x Zg][e.y Zg])k=t;zn e.x Zg,y=e.y Zg;X c2=-bD Zc Zf+out Zc+in Zf zF c2<=.1*dK zr X v=cz==2?bP:d7[cz==1?(j+m/2)%m:j];X a=Y4 qO(v-c2,-dK,dK);out Zc=Y4 qO((1.-.039*.03)*out Zc+.039*a,-.25*dK,.25*dK);in Zf=Y4 qO((1.-.039*.03)*in Zf+.039*a,-.25*dK,.25*dK)zd aw;}F aw;}};}

cs::hK cr;X g2[65536];qt eL(X qw,X aE,qf al){zH(aE>qw))F;X dX=al?2.5e8:aa*.65;X fx=al?4e4:aa*.038 zI hO ze zd hO){X f=(zh-qw)/(aE-qw z3!(f<1.)zS X T=dX*pow(fx/dX,f)zI k ze k<4096 Ye){b4 v zd iD YR gd(v,aV(al?8:12))||!v.ok())qb zd h4;v.gW zm zH al&&Yh c+v.dc>B zr X eY=al?-X(v.dc):v.dx.g-max(Yh g,1000)*(zA v.dx.e+v.dc*bA)Zj eY<0&&eY<T*g2[Z5 65535]zr zH al)cr.f2(qq,v,f);v.apply()zd fK;qS Zi al&&aj)F zu}alignas(64)J W Ze Ze,aP Ze;X an;qd hG{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zx y0 Ze Ze;qt load(){za x zo x<=n;x++zt a zQ b ze ll z Zo zk<=n Z9)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zj b8 Zc Za||V Za.r<=Zb l){++a;}qz zH aL Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zO a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yb=z Zr t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll iW(Z7){J a zj lo Zc,lo Zf-1),b zO hi Zc,hi Zf-1 z3 a>b)F ZY 55 Yc(a<b zt t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z3 qz b=t;}J d=aL Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Yb+y0 Zf[a+1]-d zl}J wk Ze Ze;qt h2(){an zj Yh g,1);J u Ze Ym v Ze zY qN qf good Ze Ze;zN)za t ze t<gg Zc zd t)good Zc[hq Zc Zh]=qn Zr x ze x zc x)ZQ ze y zc y)W Zc Zf=E Zc Zf.g-lround(zA an*E Zc Zf.e);hG::load zm za x zo x<=n;x++)zD<gg Zc YN Ys hq Zc Zd;wk Zc Zf=lround(zf aa*.47,hG::iW(x,y)*(an*bA*.22)zz W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){
zN zt a Ze,t Zo y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zt h zO 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zz u Zc=a ZN zu ZQ zo y zc y zt a Ze,t ze zN)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zt h zO 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zz v Zf=a ZN zu}u Zn=-accumulate(v zZ v+n zZ 0)/n;v Zn=-accumulate(u zZ u+n zZ 0)/n zI x ze x zc x)ZQ ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cG[8192];qi X jitter(){uint32_t u=d9(),j=u&4095 zF j==4095)j=4096+((u>>12)&4095);F cG Zd;}Zu cK,eh,imps,aB;J ed[11]Ze,f0=760,fw=97,i4 zo

qt fe(){za h ze h<=10 zd h)zN)ed ZN Zc=h==10?n:zf n,2+J(f0*(.22+h*.17)/x)zl J dQ=1,fL=645,aH zQ eN=5;X eO=.16,gM=.395 Zx eM zQ eP zQ eQ ze qk Arm{J floor Ze,qr Ze,hp Ze,ok Ze;}fM,gN;qd bX{J cz=7,qQ=99,capacity=3;X bR=.85,cS=.10,dA=0.,bf=.95 Zx e5,fm,i8,iX,f8 YT hC{J qj zQ x[3],y[3];J cu(J j=0)qa{F j>=qj?-1:ix[x Zd];}J dv(J j=0)qa{F j>=qj?0:max(0,-W[x Zd][y Zd]zl X g9()qa{qe v Zw(J zw F qO(dv(i)-cS YA,0.,bf YA zl;F bR*v(0 zl qf apply(qa b4&q,J&p zt*a=zq;J r[7],m zQ qK=ZE qe key Zw(J j){F aP[a Zd];};ZC qj ZB zt z=ix[x Za]zF a[z+1]==y Za){++i8;r[m++]=z zF qK<0)qK=z;}qz++iX;}qf aw=qK>=0&&key(qK)+dA YA<zf 0,key(p Zs aw){++fm;p=qK;}r[m++]=Y6;r[m++]=q.d;r[m++]=Y6+q.d-q.b zF q.b!=q.c)r[m++]=Y6+q.d-q.c;qj ze ZC m zL J z=r Za,v=key(z z3 z==p||v>=-cS YA zr J j=qj zF j==capacity&&aP[x[ZF]]<=v zr zb j==capacity)--j;qz++qj Yc(j&&aP[x[ZF]]>v){x Zd=x[ZF];y Zd=y[ZF];--j;}x Zd=a Z6;y Zd=a[z+1]zd e5;}F aw zu;}qd ab{YX S=ZO 23;J bg,ij[2]={51,51},bv[2];X hj[2]={.30,.08};YY code(J x){F(S/2-x)>>23;}YY jw(J zw F i!=bg;}YY h6(J&a,J&b,J&c,J&d,J m zt r=code(m),aA=jw(r z3!bv[aA])F-1 Zj m==a)a+=r*S;Yv m==b)b+=r*S;Yv m==c)c+=r*S;qz d+=r*S;F aA;}qk cC{J*where,qC;}YT hy{cC a[512];J used ze qt c5(J&x,J d){a[used++]={&x,x};x+=d;}qt iG(J b=0){ql(used>b){qe[p,v]=a[--used];*p=v zu qt dE(J&x zK x<-S/2 zt r=code(x),k=jw(r);c5(x,r*S);c5(bv Zg,-1 zl}};}qk eK{J f[3],g[3],g5;X bz=0.,bx=0.,dZ,as Yn av;qt cU(qa YZ hC&wait,qf js,J k=0){
g5=wait.qj;ZC 3 zL f Za=wait.cu(i);g Za zO 250000,wait.dv(i)zl av=(YZ cz&2)&&(YZ qQ<0?g5||k<-1-YZ qQ:k<YZ qQ);bx=js?YZ bR:0.;dZ=YZ cS YA;as=YZ bf YA;bz=beta*max(g Zn+bx*qO(g[1]-dZ,0.,as),bx*as)+.01;}qi X dn(Xa b,J c,J d,Z7,J z,J t=0 zt qK[2]Ym s ze ZC g5&&s<2 zL J h=f Za zF h!=a&&h!=b&&h!=c&&h!=d)qK[s++]=g Za;}J j zO x,y),k zO z,t),l zj j,k),m zO max(x,y),max(z,t zz J jE=qO(-zf j,k),0,250000),js=qO(-zf l,m),0,250000);J p zj{js,zf qK Zn,jE),qK[1]});F beta*(max(0,qK Zn-jE)+bx*qO(p-dZ,0.,as)zl J ad;X beta,eD,dU;X ap,qG;b4 qP,bo;J qr,aF;YE c7(X h,Xa b,J c,J d,J nx){zb h>ap){qG=ap;bo=qP;aF=qr;ap=h;qP.a=a;qP.b=b;qP.c=c;qP.d=d;qr=nx;}qz{qG=h;bo.a=a;bo.b=b;bo.c=c;bo.d=d;aF=nx zu ZM qf reverse>YE be(Xa b,J d){++aB;J YO;zn W[p Yb][p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yl][YG];J qL zO x,zf y,z)),aC=-1 zF qL ZJ){J jt ze aC=zX h6(x,y,z,jt,qL);qL zO x,zf y,z Zs aC<0||qL ZJ)F;}ll dc=ZW Yl-po Zm)Zl)*(pp Yl-pp Zm z3 Yh c+dc>B)F;X h=x+y+z-aP[p Yb]-aP[p Zm]-aP[p Yl]-YS)-dU*dc+Y9 Zi aC>=0)h-=zX hj[aC]YA zF av&&h>qG-bz)h+=dn(a,b,b,d,x,y,z)Zj h>qG)c7(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b zl ZM qf reverse>YE eZ(Yw j){++aB;J YO;zn W[p[ZT]][p Zd],y=W[p Zd][p[Yi]];J z=W[p[ZF]][p Za],t=W[p Za][p[j+1]];J qL zO zf x,y),zf z,t)),aC=-1 zF qL ZJ){aC=zX h6(x,y,z,t,qL);qL zO zf x,y),zf z,t Zs aC<0||qL ZJ)F;}
ll dc=ZW Zd-po Za)*(pp Za-pp[ZT])-ZW Za-po[ZT])*(pp Zd-pp Za)+ZW Zd-po[ZF])*(pp[ZF]-pp Za)-ZW[ZF]-po Za)*(pp Zd-pp[ZF]z3 Yh c+dc>B)F;X h=x+y+z+t-aP[p[ZT]]-aP[p Za]-aP[p[ZF]]-aP[p Zd]-YS)-dU*dc+Y9 Zi aC>=0)h-=zX hj[aC]YA zF av&&h>qG-bz)h+=dn(ZT,i,ZF,j,x,y,z,t)Zj h>qG)c7(h,ZT,i,ZF,j,qL==x?ZT:qL==y?i:qL==z?ZF:j zl ZM J bQ>YY gq(Arm&f,ZS*ax,J iB){qa zn YJ ad:n-ad,qJ=n-x;J YO;J im Ze,eT Ze,cH Ze,in Ze;J gC=n,gY=n,hp=n Zr t zo t<=qJ zd t zt i=x+t,j=YJ i:YI i;J a=YJ i:n-i,b=ad;J jm=YJ W[p Zm][YG]:W[p Yb][p[b+1]];J br=YJ W[p Yb][p[b+1]]:W[p Zm][YG];f.ok Zh=jm-(aP[p Yb]/2)>=iB;in Zh=br-(aP[p Yb]/2)>=iB;J qW=YJ sl Zd:sr Zd,qT=YJ sr Zd:sl Zd;im Zh=gC zO gC,qT);f.floor Zh=gY zO gY,qW);J z=qW Y3(YJ V[p Zd].aX:V[p Zd].suc)){J s=(YJ ix Zf:YI ix Zf)-x zF s>0)z zO z,s-1);Yv bQ<0)hp zO hp,-s zl eT Zh=z Zj bQ<0)f.hp Zh zO hp,gY zl J b3 zQ bJ=qJ zZ qr=qJ zZ qj YV cf Ze zI t=qJ;t>=1;--t){f.qr Zh=qr zF f.ok Zh)qr=t;cf Zh=bJ zF in Zh)bJ=t;}f.qr Zn=qr zI t=qJ ZE t>=1;--t){zb eT[t+1]<t)cH[b3++]=t Z3 ql(b3&&eT[cH[b3-1]]>=t)--b3;J qp zO t+zf im Zh,ax Zh),b3?cH[b3-1]-1:qJ);qj+=qp-t zF f.ok Zh){zb bQ>0)za u=t Z3 u YD u)YC=t Z3 u YD u)be<qn>(ad-u,ad-t,ad ZV{zb bQ>0)za u=cf Zh;u<=qp;u=cf Zk)YC=cf Zh;u<=qp;u=cf Zk)be<qn>(ad-u,ad-t,ad zl}F qj;}YE e8(ZS*ax zt iB=J(-aa*(eO+fA()*(gM-eO)zz
++eM Zx qC=aB;J qj=gq<1>(fM,ax,iB);qj+=gq<-1>(gN,ax,iB);J as=n-ad Zr t zo t<=ad zd t){Yj gN.hp Zh)Yc(as&&fM.floor[as]<t)--as zF YQ ax Zh,as);qj+=qp zF gN.ok Zh){za u zo u YD u)be<Y>(ad-t,ad,ad+u ZV za u=fM.qr Zn;u<=qp;u=fM.qr Zk)be<Y>(ad-t,ad,ad+u zl aH=(aH*15+qj)/16;eP+=aB-qC;eQ+=qj;}qt scan(){qG=ap=-1e100;ZS*ax=ed[aV(1000)<i4?10:aV(10)];qa zn ad;J YO zF aV(100)<fw){za i zj 1,x);i<=zf x zZ n)ZB zt l=le(p Za),r=ri(p Za);zG=l;j<=r zJ{zb j<ZT zK ri(p Zd)<i zr eZ<qn>(j,i Yt j>Yi zK le(p Zd)>i zr eZ<Y>(i,j zl}}}zb dQ==2||(dQ&&aH>=fL&&aV(100)>=eN)){e8(ax);F;}ll cy=aB;J as=n Zr b=x Z3 b<n zd b){Yj sr Zm z3 YQ b+zf as,ax[b-x]),n)Zj le(p[b+1])>x+1 zr be<Y>(x,b,b+1)zI d=b+2;d YD d zK sl Yl<b-x zS qf bad=Y;zG:V[p Yl].aX)zb ix Zd>x&&ix Zd<=b){bad ZI qm;}zb bad zS be<Y>(x,b,d zl}as=n Zr b=x ZE b>0;--b){Yj sl[b+1]z3!as zS J beg zj b-zf as,ax[x-b]),0 z3 ri(p Zm)<x zr be<qn>(b-1,b,x)zI a=b-2;a>=beg;--a zK sr[a+1]<x-b zS qf bad=Y;zG:V[YG].suc)zb ix Zd>b&&ix Zd<=x){bad ZI qm;}zb bad zS be<qn>(a,b,x zl}as=n Zr a=x ZE a Z1--a){Yj sr[a+1]);zG:V[YG].suc)zb ix Zd>x)Yj ix Zd-x-1 z3 YQ n,x+zf as,ax[x-a]zz za d=x Z3 d YD d zK sl Yl<x-a zS be<Y>(a,x,d zl}aH=(15*aH+J(aB-cy))/16 zu;J ct=36,ew=9,dh=6 Zx ep zQ eo zQ dt YV bt=3,dI=100 Zx io,il,hd,rok;ZM J D>qf bw(eK&f,qa b4*aD=nullptr){qa zn Z8 f.ad:n-f.ad;J YO;
qe aA=[](J zw F Z8 i:YI i;}Z2 node Zw(J zw F p[aA(i)];}Z2 an Zw(Yw j){F Z8 W[p Za][p[j+1]]:W[p[n-j]][p[n-Yi]];}Z2 rm=[](J zw F Z8 sr Za:sl[YI i];}Z2 lm=[](J zw F Z8 sl Za:sr[YI i];}YT hz{J a,c,v,w;X key;};hz dz[10];J qj ze qe b3 Zw(Xa c){zH rm(a+1))F Zj Z8 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=an(a,c),w=an(c,a z3 aD zt qL zO v,w)Zj qL>=-zX S/2||zX code(qL)!=zX bg||!zX bv Zn)F;qL==v?v+=zX bg*zX S:w+=zX bg*zX S zF zf v,w)ZJ)F;dz[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZJ)F;X key=v+w-an(a,a)-an(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y9 Zi qj==dh&&key<=dz[qj-1].key)F;J dW=qj<dh?qj++:qj ZE ql(dW&&dz[dW-1].key<key){dz[dW]=dz[dW-1];--dW;}dz[dW]={a,c,v,w,key};}zF aD){++io;J h[]={aD->a,aD->a+aD->d-aD->b,aD->d}ZK 3 zJ za k=j Z3 k<3 Ye){J a=Z8 h Zd:n-h Zg,c=Z8 h Zg:n-h Zd zF(bt==3||x==a||x==c)&&c>=a+2&&c<n)b3(a,c zl}Yv x<n){za c=x+2;c<n zd c)b3(x,c)zI a ze a<x-1 zd a)b3(a,x zl J ml Ze,mr Ze Yn fC=Y zI u ze u<qj zd u){++eo Z2[a,c,v,w,ignore]=dz Zk;J jc=c-a,hl=a,hi=c zI d=c Z3 d<=zf n,c+ct)zd d){zb lm(d)<jc zS qf bad=Y zF d>c+1)ZQ:(Z8 V[node(d)].aX:V[node(d)].suc)){J t=aA(ix Zf z3 t>a&&t<=c){bad ZI qm Y1 bad zS hi=d;}zb hi==c zr ml[c]=mr[c]=n Zr i=c ZE i>a;--zw ml Za zO ml[Yi],lm(Yi zz mr Za zO mr[Yi],rm(Yi)zl J dy=n;J ox=Z8 po[c]-po Yb:po[n-a]-po[n-c];J px=Z8 pp[c]-pp Yb:pp[n-a]-pp[n-c]Zr b=a Z3 b<=zf c-1,a+ct)zd b){dy zO dy,rm(b zz zH dy zS
ZQ:(Z8 V[node(b)].suc:V[node(b)].aX)zt t=aA(ix Zf z3 t<=c)hl zj hl,t Yt hl>b zr J qp zO{hi,b+dy,b+jc+mr Zm})zI d zj c zZ b+jc-ml Zm);d YD d zK b==a+1&&d==c+1 zr++dt;hd+=aD!=nullptr;J oy=Z8 po Yl-po Zm:po[n-b]-po[n-d];J py=Z8 pp Yl-pp Zm:pp[n-b]-pp[n-d]Zx dc=D*(zW px)*oy-zW ox)*py z3 Yh c+dc>B zr J m=an(b,d),t=an(d,b);J qL zO zf v,w),zf m,t Zs qL ZJ zr X z=v+w+m+t-an(a,a)-an(b,b)-an(c,c)-an(d,d)-f.dU*dc-f.beta*max(-250000,zf qL,0))+f.Y9 Zi aD){++rok;z-=zX hj Zn YA;}zb f.av&&z>f.ap-f.bz)z+=Z8 f.dn(a,b,c,d,v,w,m,t):f.dn(n-d,n-c,n-b,n-a,v,w,m,t z3 z>f.ap){f.bo=f.qP;f.aF=f.qr;f.qG=f.ap;f.ap=z;fC=qn Zj D>0){Y8 a=a;Y8 b=b;Y8 c=c;Y8 d=d;}qz{Y8 a=n-d;Y8 b=n-c;Y8 c=n-b;Y8 d=n-a;}J where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qr=Z8 where:n-where zu}}zb aD&&fC)++il;F fC;}qd aO{X out Ze,in Ze,err ze ll ga zQ eB ze qk iQ{J x,y,w;X qh;};iQ fh[128];J qj zQ hX=2100,qJ YV bD Ze Ze,jx zo X hu=.039,aJ=.1,dv=.25,gy=.03;qt init(){YB)qR(bD Za,W Za,qD W Za zl qt sample(J k,X qh){zn zq Zg,y=zq[k+1];fh[qj++]={x,y,bD Zc Zf,qh};}qt cO(qf eF){X bp=fh[qj-1]ZP Yu qj ZE i Z1--zw qe[x,y,w,qh]=fh Za zF Yi<qj||!eF){X gap=(bp-qh)*an;X c1=(-w+out Zc+in Zf z3 c1>aJ YA){X e=qO(gap-c1,-aa,aa)zd ga;err+=abs(e);out Zc=qO((1.-hu*gy)*out Zc+hu*e,-dv YA,dv YA);in Zf=qO((1.-hu*gy)*in Zf+hu*e,-dv YA,dv YA zl}bp zj bp,qh zl qj ze}qt sync(zK eh-qJ<hX)F zd eB;qJ=eh;J x Ze,y Ze;YB)x Za=J(out Za),y Za=J(in Za);
YB)zD zc j)W Za Zd=bD Za Zd-x Za-y Zd;J YO;YB)aP[p Za]=W[p Za][p[Yi]]zu qd dm{YX gH=4096,hD=gH*4,gJ=8192;qU U=uint64_t YT bM{U a[8]{};qt set(J zw a[i>>6]|=U(1)<<(i&63 zl qt gV(J zw a[i>>6]&=~(U(1)<<(i&63)zl qf ci(J i)qa{F(a[i>>6]>>(i&63))&1;}qf aT(qa bM&b)qa{U v ze zD<8 zJ v|=a Zd&b.a Zd;F v!=0 zu YT aY{bM ao,aQ;U aX[16],qM;J d,br,fF Yn dp;}YT eI{ll dc;X val;float qB;J qK,hZ,k,qr;};aY GA[gH],GB[gH];eI ck[hD],aI[gH];J cF Ze[gH],aA[gJ],bl,a5;bM bi Ze,qF Ze,hV Ze,ca Ze;J gc Ze Ze,cnt Ze;U bV Ze,op Ze,table[64][256];X w Ze Ze,hN Ze,bP,gR,gZ=-1.25,fb=-.22,gamma=-.11,ii=-.016 Yn d8;J bu=7,ft ze X a6 zQ fX=89;X used=0.,ja=.862;J cx=640,cl=120,ax=12,fl zo YY rk(J x){F d8&&x?YI x:x;}ll hk zQ g0 zQ ir zQ ge zQ er zQ hm ze X bK,bq;ac aU;J hn Ze,gx Ze,ig Ze,gb Ze Yn dj=Y;X cp=.285,shift=0.,gP Ze;qt aF(){shift=0. Zr zT){zn aU.a[rk(t)],k=rk(ix Zc);hn Zh=k;gx Zg=t;ig Zg=hn[t-1];gb[hn[t-1]]=k;}gb[hn[n]]ze zC zc zw X v zj bP,w Za[gb Za]);gP Za=v;shift+=cp*(v-hN Za zl}qi X du(J k,qa bM&r){zn gb Zg;X a=k==n||r.ci(k+1)?hN Zg:bP;X b=!x||r.ci(x)?gP Zg:bP;F a+cp*(b-a zl YY gm(qa aY&z,J t,J k){F z.fF+z Y0.ci(hn Zh)-(gx Zg<=t zl qt cU(zt YO;aY&bG=GA Zn;bG zY bG.dp ZI bG.br ze aI Zn={0,0.,0.f,0,0,0,-1};a5 zo X q=zA max(Yh g,1);gR zj Yh g,1)*bA;bP=0.;U x=1399123439;zC zc zw qF Za zY hV Za zY bi Za zY ca Za zY cnt Za YV u=p[rk(i)];op Za=d8?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bV Za=x;zD zc j){
J v=p[rk(j)];J r=d8?E[v]Zk.e:E Zk[v].e;w Za Zd=(d8?W[v]Zk:W Zk[v])+lround(zA an*r)-q*r Zj w Za Zd>=aa*gZ||j==Yi)ca Za zP j zl hN Za=w Za[i==n?0:Yi];bP+=hN Za;}bP=bP/(n+1)+fb YA;aF zm YW zt u=p[rk(i)];qa eJ&h=V Zk;hV[d8?YI h.l:h.r]zP i);qF[max(d8?YI h.r:h.l,i-cl)]zP i);Zp da=d8?h.suc:h.aX Zj da zV)bG.aQ zP i)zI v:da){J j=rk(ix[v]z3!bi Za.ci(j)){bi Za zP j);gc Zd[cnt Zd++]=i zu bG Y0 zP i);bG.qM^=bV Za;}aI Zn.val=shift-du(0,bG Y0)zI t=2;t zc t)za q ze q<8 zd q)qF Zh.a[q]|=qF[t-1].a[q];U aN ze z1){zH(j&31))bG.aX[j/32]=aN;aN+=op Zd;}Zz);table Zd Zg=table Zd[k&(Y7)]+(i<=n?op Za:0 zl}qi U qC(qa aY&g,J k zt i=k>>5,b=i*4;qo r=qo(g Y0.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aX Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gI{X cp=.41,as=1.25;float bp Ze Ze;qt init(){ZX zq[rk(i)],r=d8?YI Zb l:Zb r Zx ah Zo t=n;t>=i;--t zK t<r&&!bi[t+1].ci(i)){ah+=zW J(op Za))*J(op[t+1]>>32)-zW J(op Za>>32))*J(op[t+1]);ah zj ah,0LL ZV ah ze bp Zh Za=float(cp*zf as YA,gR*ah)zl}}qi X fv(qa aY&g,J t,J first){zb first>t)F 0.;X q=0. Yu first>>6;i<=(t>>6)zL U az=g Y0.a Za zF i==t>>6)az&=~U(0)>>(63-(t&63 zz ql(az){q+=bp Zh[64*i+qs(az)];az&=az-1 zu F q zu qi float iE(){zb bl<=cx)F-1e30f;qE(ck,ck+cx,ck+bl,[](qa eI&a,qa eI&b){F a.qB>b.qB;});bl=cx;F ck[cx].qB;}qf optimize(zB X a7=ag;cU zm gI::init zm aY*av=GA,*qr=GB Zr zT zK zM bl ze float dk=-1e30f zI g ze g<a5 zd g){
zH(g&255)&&zM aY&z=av[g]zd ir;J f zQ ak ze ZC 8 zL U az=z Y0.a Za YR f&&az)f=i YP(az);U d=az&hV Zh.a Za zF d){zb ak||(d&(d-1))){ak=ZE qm;}ak=i YP(d zl}zb ak<0 zr zb t-f>cl zK ak&&ak!=f zr ak=f;}X i2=gI::fv(z,t,f);J d=z.d+z Y0.ci(t)Z2 dn Zw(J k){++hk;J nd=d-(k<=t),bd=gm(z,t,k z3 zf nd,bd)>ax)F;U a=qC(z,k)Zx eY=zW J(op Zg))*J(a>>32)-zW J(a))*J(op Zg>>32);X val=-1e100;J jk=-1 Zr h=z.br;h Z1 h=aI ZN.qr){++g0;X r=aI ZN.val+w[aI ZN.k]Zg zF r>val)val=r,jk=h;}val-=gR*eY zF z Y0.ci(Y7))val+=(1.-cp)*(bP-hN[Y7]);J b=ig Zg zF z Y0.ci(b))val+=cp*(bP-gP Zm z3 t==n)val+=w Zg Zn-du(k,z Y0);X jA=dj?nd+cp*(bd-nd):X(zf nd,bd zz float ba=val+i2-(k<=t?gI::bp Zh Zg:0.f)+aa*jA*(gamma+ii*jA)Zj fl&&((k==t&&z.dp)||(k==hn Zh&&!z.fF)))ba=1e30f zF ba<dk)F;ck[bl++]={aI[jk].dc+eY,val,ba,jk,g,k,nd}zF bl==hD)dk=iE(zl zF ak){zb z.aQ.ci(ak)&&qF Zh.ci(ak))dn(ak ZV{ZC 8 zL U az=z.aQ.a Za&qF Zh.a Za YR az zr zb gZ>-9.){U iV Zo h=z.br;h Z1 h=aI ZN.qr)iV|=ca[aI ZN.k].a Za zF i==f/64)iV|=U(1)<<(f&63);az&=iV;}ql(az zt k=i YP(az);az&=az ZE dn(k zl}}}zH bl zg iE zm ge+=bl Zj t==n zS qY(aA,0,qD aA);a5 Zo h ze h<bl zd h){qe u=ck ZN;J k=u.k;cF Zh ZN=(u.qK<<9)+k;qa aY&z=av[u.hZ];bM r=z Y0;r.gV(k);U qM=z.qM^bV Zg;J dW=qM&(gJ-1)Yc(aA[dW]){ZH a7=qr[aA[dW]-1]Zj a7.qM==qM&&!memcmp(&a7 Y0,&r,qD r)zS dW=(dW+1)&(gJ-1 zl zH aA[dW]){aY&y=qr[a5];aA[dW]=++a5;y=z;y.qM=qM;y Y0=r;y.fF=gm(z,t,k);y.d=u.qr;y.br=ZE y.dp=!y.d;y.aQ.gV(k);ZC cnt Zg zL
J v=gc Zg Za YR r.aT(bi[v]))y.aQ zP v zl za i=(k>>5)Z3 i<=n/32 ZB)y.aX Za-=op Zg;}aY&y=qr[aA[dW]-1];u.qr=y.br;y.br=h;u.val-=du(k,r);aI ZN=u;}swap(av,qr zl++er;bK=-1e90;J at=ZE ZC bl ZB)zb ck Za.val>bK&&Yh c+ck Za.dc<=B)bK=ck Za.val,at=i zF at<0 zg ac cI=qq;cI.a[rk(n)]=zq[rk(ck[at].k)]Zr i=n-1,h=ck[at].qK;i;--i zt z=cF Za ZN;cI.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cI.qI Zi cI ZA>ag+1e-14){++hm;ah=cI;ag=cI ZP zm bq YU(Q+100000*(n-1)zl zx}qf cm=Y;qt fN(X af){zH cm&&af>=.25){aU=ah;cm=qn zu qt final(zB X qx=zh Zj qx+.004>=qp)F;qq=ah;YF a6=0. YR cm)aU=qq;ZX zq Za;a6+=zf i-le(x),120)+zf ri(x)-i,120 zl a6*=.5/n zF a6>fX)F;X aE=qx+(qp-qx)*(a6>53?.55:.92);X gX=sqrt(480./n)*qO(sqrt((aE-qx)/.49),.25,1.1);J qX=qO(J(cx*gX),64,1800),dC ze X ev=0.;ZC bu zL X a=zh,qW=aE-a Zj qW<.004||dC>=3 zS d8=(i+ft)&1;qq=ah;YF dj=i>=3;cx=qX zF i>=2){cx=qO(J(qX*(.72+fA()*.93)),64,2048);cl=43+aV(137);gZ=-.95-.55*fA zm gamma=-.038-.14*fA zm fb=-.095-.215*fA zm ii=-.004-.018*fA(Yt ev>0 zK qW<ev*74 zS cx zO cx,J(zf 3000.,qW*.82/ev))zl X c5=ag YR optimize(aE)zS X ef=(zh-a)/cx;ev=ev?.4*ev+.6*ef:ef zF ag>c5+1e-14)dC ze qz++dC;}used+=zh-qx zu qd hI{X qh Ze,ho;X hP(J t){F qO(.83*qh Zh,-.65 YA,.65 YA zl qt je(J t,X qr){X y zj 0.,qr)-max(0,-W[zq Zh][zq[t+1]]);X a=qO(y,-2. YA,2. YA);ho+=.0017*(a-ho);qh Zh+=.116*(a-ho-qh Zh zl}qd au{J cz=1,fZ=5;X dA=.09,hY=.35,gi=.14,hf=.69 Zx f3,f9,fC,et YT fI{b4 a8,other;J bs,qX,qj;X aC,fF Yn bL;
qt reverse(zX hy&dr){dr.iG(qX);J a=a8.a,b=a8.b,c=a8.c,d=a8.d;b4 m{a,a+d-c,a+d-b,d,0,{}};m.gW zm m.apply zm za i:{a,b,c,d})aP[zq Za]=W[zq Za][zq[Yi]];--YL qj zu;}J es=7;X h1=.275,i7=.067,iI=.94;X i6=.47,jp=.59,eC=.024,iX=.32;X fT=1.,jh=.50,iH=1.012,en=2.3,ef=.8;J i1=9,hU=43,fU=40,gh=3;qd eG{YX K=4;J aZ Ze,aJ Ze,aK,hr Ze,target Ze Ze,bO Ze;J q,cB[K]Ze,qv[K]Yn cJ(J zw ZL<bO Za Ye Y2 target Za Zg zF aJ Zd==aK zr zH aZ Zd){aZ Zd YM F qn zu ZL<bO Za Ye Y2 target Za Zg zF aJ Zd==aK zr aJ Zd=aK zF cJ(aZ Zd)){aZ Zd YM F qn zu F Y;}qf gl(qf){z2 aZ Za=hr Za=bO Za ze zG=i Z3 j zc j){zn zq Za,y=zq Zd zF aL Zc Zf||Zb r<=V Zf.l)target Za[bO Za++]=j zu za i=n;i;--zw++aK;cJ(i zl q ze YW)zb aZ Za)hr[aZ Za]YM qz++q Zj q>K||q<2 zg q ze YW)zH aZ Za){qv[q]ze zG YM j;j=hr Zd)cB[q][++qv[q]]=zq Zd zd q;}F qn zu qd hF{qU fH=qo char;qy X fg=-1e90;YX as=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fG[4][4]Ze,qw[4]Ze,cO[4]Ze,beg Ze,L Ze,H Ze;J jy Ze Ze,b3 Ze Ze,aK Ze Ze,fo Ze,qW[4][4]Ze,qT[4][4]Ze YT ju{J r zQ m zQ c ze unique_ptr<X[]>eV;unique_ptr<J[]>em;unique_ptr<fH[]>trace;qt reserve(Xa b,J t){zb r<a)eV.qH(),eV.qH(new X[r=a]z3 m<b)em.qH(),em.qH(new J[m=b])Zj c<t)trace.qH(),trace.qH(new fH[c=t]zl}dR;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hw,ar,ip,used;qi X c3(Yw k,J y){F co*(zW O Za[d Za]-O Za Zg)*V Zf.p-zW P Za[d Za]-P Za Zg)*V Zf.o zl qt iu(J d6 zt id[]={0,1,2,3};
ZC eG::q ZB)zD<i zJ zb eG::qv[id Za]>eG::qv[id Zd])swap(id Za,id Zd);ZC 4 zL d Za=i<eG::q?eG::qv[id Za]:0 zI u zo u<=d Za zd u){J y=x Za Zk=eG::cB[id Za]Zk;ch Zf YM r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZC 4 zL za u zo u<=d Za zd u Ys x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]+1)ZK 4 zJ fG Za Zd Zk=fG Za Zd[u-1]zI p:V Zf.aX)fG Za[ch[p]]Zk zj fG Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zI u=d Za;u;--u)hi Za[u-1]zO V[x Za Zk].r,hi Za Zk)ZE}J m ze z2 J y=zq Za;fo Zf=i zF ch Zf)beg[++m]YM}beg[m+1]=n Z3 Z4 4 zd j zt k Zo u ze u<=d Zd zd u){zb u>d6)lo Zd Zk zj lo Zd Zk,fo[x Zd[u-d6]]z3 u+d6<d Zd)hi Zd Zk zO hi Zd Zk,fo[x Zd[u+d6+1]]-1)Yc(k<d Zn&&fG Zn Zd[k+1]<=u)++k;qw Zd Zk=fG Zd Zn Zk;cO Zd Zk=k zu za zk<4 ZB)Z4 4 zJ zb i!=j zt a zQ b Zo u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Yb<lo Za Zk||a<fG Za Zd Zk))++a Yc(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&fG Zd Za[b+1]<=u)++b;qW Za Zd Zk=a;qT Za Zd Zk=b zu J l zQ h ze zC<=m zL ql(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Yc(l<d Zn&&hi Zn[l]-l<i)++l;L Za zj l,beg[max(0,i-d6)]-i);H Za zO h,beg[zf m,i+d6)+1]-1-i zl X g zj 1,Yh g);co=g*bA Z2 al Zw(J u,J v){F E Zk[v].g-zA g*E Zk[v].e;}Zr v zo v zc v){X qX=al(x[ch[v]][r[v]-1],v)zI u ze u zc u)w Zk[v]=al(u,v)-qX;}za u ze u zc u)ZL<=d Zn Ye){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=c3(0,k,u zl}qU D2[[gnu::vector_size(16)]]=X;qU I2[[gnu::vector_size(16)]]=Zu;qi D2 load(qa X*p){D2 v;qR(&v,p,16);F v;}
qi I2 f7(qa ll*p){I2 v;qR(&v,p,16);F v;}YE store(qt*p,Zp v){qR(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bm(J d6,ac&YH zB ar=ip=used=hw ze zH eG::gl(Y)||eG::q>4){hw=2;F fg;}iu(d6);J K=d Zn zZ A=d[1]zZ B=d[2]zZ C=d[3]zZ sz=B*C*K;dR.reserve(4*sz,A*B*C,zf as,A*sz zz X*eV=dR.eV.get zm J*em=dR.em.get zm fH*trace=dR.trace.get zm qY(aK,-1,qD aK);J v[4]Ym dg[]={0,0,C,1}zI&u=v[1];u<A zd u)za v2=qW[1][2]Zk;v2<=qT[1][2]Zk zd v2){v[2]=v2 Zr v3 zj qW[1][3]Zk,qW[2][3][v2]),e zO qT[1][3]Zk,qT[2][3][v2]);v3<=e zd v3){zH(ip++&1023)Yq>=qp){hw zo F fg;}v[3]=v3;J h=u+v2+v3;J l=L ZN,p=H ZN,id=v2*C+v3 Zr zk<4 ZB Y2 v Za;l zj l,max(qw Za Zd,lo Za Zd-h zz p zO p,zf cO Za Zd,hi Za Zd-h)Yt l>p zr zb ar+p-l+1>as){hw=3;F fg;}em[u*B*C+id]=ar-l;fH*ia=trace+ar;ar+=p-l+1 Zx hv Ze;qY(hv+l,0,(p-l+1)*qD(ll zz X*gn=eV+id*K;J qJ[]={0,x[1]Zk,x[2][v2],x[3][v3]}zI zk<4 zL X*bY=gn+i*sz YR v Za){fill(Yy z3!h)bY Zn ze qb;}J j=v2-(i==2),k=v3-(i==3)Zj aK Zd Zg!=u-(i==1)){fill(Yy);qb;}J ll zj l,jy Zd Zg),rr zO p,b3 Zd Zg)Zj ll>rr){fill(Yy);qb;}fill(bY+l,bY+ll,fg);fill(bY+rr zZ bY+p zZ fg);J y=qJ Za;X f Zo c zo c<i zd c)f+=c3(c,v[c],y);X d1=i==1?0:w[qJ[1]]Zf,d2=i==2?0:w[qJ[2]]Zf,d3=i==3?0:w[qJ[3]]Zf;X*gz=gn-dg Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gz+k)+load(a Zf+k),e1=load(gz+sz+k)+d1,e2=load(gz+2*sz+k)+d2,e3=load(gz+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bY+k,e+load(z Zf+k)+f);store(hv+k,f7(hv+k)|(t<<(i*2))zl za k=k0;k<=rr Ye){X e0=gz Zg+a Zf Zg,e1=gz[sz+k]+d1,e2=gz[2*sz+k]+d2,e3=gz[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zz bY Zg zj p0,p1)+z Zf Zg+f;hv Zg|=t<<(i*2 zl}gn[l]=h?fg:0.;ia Zn=hv[l]zI k=l Z3 k<=p Ye){X e0=gn[Y7],e1=gn[sz+Y7]+b[qJ[1]]Zg,e2=gn[2*sz+Y7]+b[qJ[2]]Zg,e3=gn[3*sz+Y7]+b[qJ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ia[k-l]=hv Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zz gn Zg zj p0,p1 zl++used;aK[v2][v3]=u;jy[v2][v3]=l;b3[v2][v3]=p zu X ah=fg;J h=ZE ZC 4 ZB)zb eV[(Yi)*sz-1]>ah)ah=eV[(Yi)*sz-1],h=i zF h<0){hw=4;F fg;}ZC 4 ZB)v Za=d Za;out=qq zI t=n;t;--t zt where=em[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 501 "ChalkHarbor-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yh g),jg=ZD g-Yh g-co*(ZD c-Yh c)-g*zA(ZD e-Yh e);F jg zu qd hF{J cl=8,dD,hm,all;X df,ea Yn iw(zt cH[4],c ze ZX ah.a Za,j ze for(;j<c zd j zt z=cH Zd zF aL Z6 Zc||V Z6.r<=Zb l zS}zb j==c zK c==4 zg cH[c++]=x zu zx}qt fs(zB X qw=zh zF qw+.01>=qp||!iw())F;qq=ah;zH eG::gl(Y))F;J ar zo ZC eG::q ZB)ar*=eG::qv Za Z3 J d6=ar<(qp-qw)*25.e6?n:zf n,cl);J dC ze ZC 20&&dC<2 Yq+.005<qp zL ac out;X bq=bm(d6,YH qp-.003 z3 hw)qm zd dD;all+=d6==n Zj bq>1.e-8&&ZD c<=B&&out ZA>ag Zt){X a7=ag;qq=out;qS()zd hm;dC ze ea YU(Q+100000.*(n-1)ZV{zb d6==n zS d6 zO n,d6*2)zd dC zu df=zh-qw zu qd bS{qU Bits=Zv;X qh(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bA-zA r;}qf fB(ac&p){Bits used;ZX p.a Za zF x<1||x>n||used Zc||Zb l>i||Zb r<i||(b8 Zc&~used).any()zg used zP x zl F p.c<=B;}}qd b5{YX M=10,T=ZO M YT iR{J a,b,o,p,qw,l,r;}YT bW{ll c;J g,r,cy;}YT hL{J cy,v;}YT hA{J m zQ L[M],R[M],bi[M],di[M];iR q[M];aR bq[M][M]Zx a4,ej[M][M];J dd,de,i3[M+1]Zx O[T],P[T],ce[T],hM;J bZ[M],qu[M+1];};J he,cc,fW,iC,cN,fC,hR;X aC,c9 Yn iv(hA&d,Yr Z0 aW,J qQ){ZS m=d.m=aW.qv Zi m<2||m>M Yd a9 Ze,qB Ze,fk Ze Ym d5 Ze zY fill(a9,a9+N,-1);ZC m zL J t=aW Za zF t<1||t+qQ-1>n||(i&&aW[ZT]+qQ>t)zg zn ZU Zh,y=ZU[t+qQ-1];a9 Zc=a9 Zf YM d.q Za={x,y,Zb o+(qQ>1?V Zf.o:0),Zb p+(qQ>1?V Zf.p:0),t,max(Zb l,V Zf.l-qQ+1),zf Zb r,V Zf.r-qQ+1)};d.di Za=i&&aW[ZT]+qQ==t;}
z1 zt z=ZU Zd;qB Z6=j Yn fixed=a9 Z6<0;fk Zd=fk[ZF]+(fixed?V Z6.o:0);d5 Zd=d5[ZF]+(fixed?V Z6.p:0);}d.a4=a.c;d.dd=a.g;d.de=a.e;d.hM Zo x ze x<m zd x){ZH u=d.q Zc;J l=u.l,r=u.r,hs Zo z zo z zc z)zb a9 Z6<0){zb b8[u.a]Z6||b8[u.b]Z6)l zj l,qB Z6+1)Zj aL[u.a]Z6||aL[u.b]Z6)r zO r,qB Z6-qQ);}Yv a9 Z6!=x&&(b8[u.a]Z6||b8[u.b]Z6))hs|=ZO a9 Z6;d.bi Zc=hs;d.L Zc=l;d.R Zc=r;d.hM+=u.p Zr k ze k<m Ye){ZS t=aW Zg;d.ej Zg Zc=zW fk[t-1])*u.p+zW d5[n]-d5[t+qQ-1])*u.o;d.bq Zg Zc={0,0};zH d.di Zg)d.bq Zg Zc=d.bq Zg Zc+E[ZU[t-1]][u.a]Zj k+1==m||!d.di[k+1])d.bq Zg Zc=d.bq Zg Zc+E[u.b][ZU[t+qQ]]Zj l<=t&&t<=r)d.bZ Zg|=ZO x;}d.a4-=d.ej Zc Zc;d.dd-=d.bq Zc Zc.g;d.de-=d.bq Zc Zc.e Zj d.di Zc){qe e=E[d.q[x-1].b][u.a];d.dd-=e.g;d.de-=e.e;}ZQ ze y<x zd y)d.a4-=zW d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.ce Zn ze ZS gF=(ZO m)-1 Zr qu zo qu<=gF zd qu){zn zi(qo)qu),k=qu^(ZO x);ZH u=d.q Zc;d.O[qu]=d.O Zg+u.o;d.P[qu]=d.P Zg+u.p;d.ce[qu]=d.ce Zg Zr v=k;v;v&=v-1){Zp y=d.q[zi(qo)v)];d.ce[qu]+=zf zW u.o)*y.p,zW y.o)*u.p zl}F d.a4>=0&&d.dd>=0&&d.de Z1}qf cD(qa bW&a,qa bW&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dn(ZR bW>&v,bW a,J as){for(Zp b:v)zb cD(b,a)){++cN;F Y;}size_t n ze for(Zp b:v)zH cD(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qe key=[](qa bW&q)->X{F.000015*q.g-zA q.r-q.c*bA;}Z2 it=min_element(v zy v zR[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hR;F Y;}*it=v.back zm v.pop_back()zd hR;}zx}
qf bm(ac&YH Yr Z0 aW,X qp,J as,J qQ=2){qa X qw=zh zF qp-qw<.003 zg hA d{}YR iv(d,a,aW,qQ))F Y zd he;ZS m=d.m,gF=(ZO m)ZE ZR ZR bW>>h((ZO m)*m);ZR hL>a2{{0,-1}};a2.reserve(4096);X qX=a ZA,ah=qX;J bN ze bW cL{}Z2 push Zw(J qu,J x,bW q){zb qu==gF){X bc=bS::qh(q.c,q.g,q.r z3 bc<=ah Zt)F;ah=bc;bN=a2.qv zm a2.qg({q.cy,x});cL=q;}qz{ZH hS=h[qu*m+x]YR dn(hS,q,as))F;a2.qg({q.cy,x});q.cy=J(a2 zp)ZE hS.qg(q);}}Zx c4[M][M+1]zY zD<m zJ{c4 Zd[m]=ZY 55 zI k=m ZE k Z1--k)c4 Zd Zg=(d.bZ Zg&(ZO j))?zf d.ej Zg Zd,c4 Zd[k+1]):c4 Zd[k+1];}qe e7 Zw(J qu,J k,J y,J x,J rem,bW v){qe e=d.bq Zg Zc zF k&&d.di Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ej Zg Zc+d.O[qu]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zx lower=d.ce[rem]+(d.O[qu]+d.q Zc.o)*d.P[rem]Zr d0=rem;d0;d0&=d0-1){lower+=c4[zi(qo)d0)][k+1]zF v.c+lower>B)F;}zb v.c+lower<=B){++iC;push(gF^rem,x,v zl}Zr x ze x<m zd x)zb(d.bZ Zn&(ZO x))&&!d.bi Zc)e7(0,0,0,x,gF^(ZO x),{d.a4,d.dd,d.de,0})Yn fD=qn Zr qu zo qu<gF zd qu){zb zh>=qp||a2 zp>195000){fD=Y;qm;}J qW=d.bZ[zs(qo)qu)]&~qu,k=zs(qo)qu z3!qW zr++fW Zr i=qW;i;i&=ZT){zn zi(qo)i z3 d.bi Zc&~qu zr ZS rem=gF^(qu|(ZO x zz za b=qu;b;b&=b-1){J y=zi(qo)b);for(qe v:h[qu*m+y])e7(qu,k,y,x,rem,v);}}}cc+=fD;aC+=zh-qw;zH bN zg out=a Zr i=m ZE i Z1--zw zH bN zg qa qe z=a2[bN];qa qe q=d.q[z.v];ZD a[aW Za]=Y6 zF qQ>1)ZD a[aW Za+1]=q.b;bN=z.cy;}ZD qI Zi bN||ZD c!=cL.c||ZD g!=cL.g||ZD e!=cL.r||!bS::fB(out)zg++fC;c9 zj c9,ah-qX);zx}}qd el{
YX gK=11 YT hx{J to;float aq;}YT gG{J n;J a[9];X v;}YT dO{zU at;X aq;};J hQ,eA,e6,gU,f1,fz,fJ;X aC,c9;X qh(X G,ll c3,qa aR&e){F e.g-G*(bA*c3+zA e.e zl ZR dO>ds(Yr J cd,X aE){qa X G zj 1,a.g),i5=cd==0?.88:cd==1?.23:1.41;J P Ze Ym O Ze zY za k zo k zc k){zn ZU Zg;P Zg=P[Y7]+Zb p;O Zg=O[Y7]+Zb o;}ZR pair<float,J>>qV;array<ZR hx>,N>dP Z2 bw Zw(Yw j){qa zn ZU Za,y=ZU Zd Zx o=O[ZF],p=P[n]-P Zd Zj i<j)o-=Zb o;qz p-=Zb p Zx gL=zW O[ZT])*Zb p+zW P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gL;};z2 zH(i&7)Yq>=aE zS qa zn ZU Za;qa qe a7=E[ZU[ZT]]Zc+E Zc[ZU[Yi]];ZR hx>v;zG=Zb l;j<=Zb r zJ zb abs(i-j)>1){ZS l=ZU[ZF],r=ZU[j+1],y=ZU Zd;qa qf a0=l&&aL Zc[l],b0=r&&b8 Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qa qe e=E[l]Zc+E Zc[r]-a7;X aq=qh(G,bw(i,j),e)+(1-i5)*G*bA*bw(i,j)-14500.*(a0+b0);aq+=cd==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zs aq>-45000.)v.qg({j,float(aq)});}qe eS=[](qe a,qe b){F a.aq>b.aq;}Zj v zp>gK){qE(v zy v.qx()+gK,v zR eS);v.resize(gK zl zH v zV){sort(v zy v zR eS);qV ZZ(-v Zn.aq,i);dP Za=qP(v zl}J fa zO 27,J(qV zp Zs J(qV zp)>fa)qE(qV zy qV.qx()+fa,qV.qp(zz qV.resize(fa);sort(qV zy qV.qp(zz ZR dO>YH a7 Z2 dn Zw(qa gG&b,X bc){zU at(b.a,b.a+b.n);sort(at zy at.qp(zz bc+=480.*b.n;for(ZH u:a7)zb u.at==at){u.aq zj u.aq,bc);F;}a7.qg({qP(at),bc});}Z2 cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qV)zb zh<aE){ZR gG>bg{{1,{u},0.}},qr;float ji=-95000.f;
za d zo d<=7&&!bg zV Yq<aE zd d){qr Zy for(Zp b:bg)for(qe[j,aq]:dP[b.a[d-1]]){zb j==u&&d>=3){++gU;dn(b,b.v+aq);qb;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<ji zr gG v=b;v.a Yl=j;v.n=d Z3 v.v+=aq;qr.qg(v)zd e6;}zb qr zp>11){qE(qr zy qr.qx()+11,qr zR cmp);qr.resize(11 zl bg.swap(qr);}}qe qB=[](Zp a,Zp b){F a.aq>b.aq;};sort(a7 zy a7 zR qB);ZS b3=min<J>(17,a7 zp);f1+=a7.qv zm ZC b3 zL zb zh>=aE zS zb i<8)ZD qg(a7 Za);zG=i Z3 j<b3 zJ{zU v;set_union(a7 Za.at zy a7 Za.at zR a7 Zd.at zy a7 Zd.at zR back_inserter(v Zs v zp<5||v zp>b5::M||v==a7 Za.at||v==a7 Zd.at zr qf dup=Y;for(Zp z:out)zb z.at==v){dup ZI qm;}zH dup)ZD qg({qP(v),.56*(a7 Za.aq+a7 Zd.aq)+2500.})Zj out zp>=27 zS}zb out zp>=27 zS}sort(out zy out zR qB);F out;}qf fs(ac&YH Yr J cd,zB qa X qw=zh zF n<31||qp-qw<.025 zg++hQ Z2 a5=ds(a,cd,zf qp-.010,qw+.047 Zs a5 zV)F Y zd eA;ac ah=a Yn good=Y;J k ze for(ZH[v,r]:a5){zb zh+.004>=qp||k>=10)qm Ye zd fz;ac p zF b5::bm(p,a,v,zf qp,zh+.018),19,1)&&p ZA>ah ZA Zt){ah=p;good=qn zd fJ;}}aC+=zh-qw;zH good zg out=ah;c9 zj c9,ah ZA-a ZP(zz zx}}qd b6{YX iJ=6 YT cv{J i zQ j zQ k zQ eW zQ eX ze ll al ze aR g{};X qB=-1e90;}YT iN{cv a[iJ];J n ze};J ie,cc,gj,iA,dF,fi,c9,gs;Zu fz,cF,rej;X bq,aC;qt qA(iN&b,cv x){J k zO b.n,iJ-1 z3 b.n==iJ&&x.qB<=b.a Zg.qB)F Yc(k&&x.qB>b.a[Y7].qB)b.a Zg=b.a[Y7],--k;b.a Zg=x;b.n zO iJ,b.n+1);}
aR qW(Yr Yw j){F E[ZU[ZT]][ZU Zd]-E[ZU[ZT]][ZU Za];}aR qT(Yr Yw j,J w){F E[ZU[j+w-1]][ZU[i+w]]-E[ZU[i+w-1]][ZU[i+w]];}cv fP(Yr qa ll*O,qa ll*P,Yw j,J w){ll q=O[i+w-1]-O[ZT],r=O[j+w-1]-O[ZF],p=P[i+w-1]-P[ZT],s=P[j+w-1]-P[ZF]Zx c3=(r-q)*(P[ZF]-P[i+w-1])+(p-s)*(O[ZF]-O[i+w-1])+r*p-q*s;aR e=qW(a,i,j)+qT(a,i,j,w)+qW(a,j,i)+qT(a,j,i,w);F{i,j,w,J(r-q),J(s-p),c3,e};}qf fR(cv a,cv b){za i:{a.i,a.j})zG:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx F Y;}pair<ll,aR>h8(Yr cv x,cv y){ll c=x.al+y.al;aR e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z2 hW Zw(J a0,J a1,J b0,J b1){F E[ZU[a1]][ZU[b1]]-E[ZU[a1]][ZU[b0]]-E[ZU[a0]][ZU[b1]]+E[ZU[a0]][ZU[b0]];}Zr p ze p<2 zd p)za q ze q<2 zd q){ZS i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zW sign*x.eW)*y.eX Zj i+x.k==j)e=e+hW(i+x.Y7,L[p^1]+x.Y7,j,R[q^1]);}qz{c+=zW sign*y.eW)*x.eX Zj j+y.k==i)e=e+hW(j+y.Y7,R[q^1]+y.Y7,i,L[p^1]);}}F{c,e};}X aq(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bA-zA r;}qf fs(ac&YH Yr X aE){zb n<24||zh+.009>=aE zg++ie;qa X t=zh,gD=t+.70*(aE-t),dB zj 1,a.g),hu=zA dB,pay=dB*bA Z2 L=Ya>>(),R=Ya>>zm ll O Ze{},P Ze{};z2 O Za=O[ZT]+V[ZU Za].o;P Za=P[ZT]+V[ZU Za].p;}qe bE Zw(aR e){F e.g-hu*e.e;}Zr w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gD zr J l Ze,r Ze;Zv d4 Ze,da Ze Zr zk+w-1 zc zw l Za zo r Za=n-w+1 ZK w zJ{zn ZU[i+j];l Za zj l Za,Zb l-j);r Za zO r Za,Zb r-j);
d4 Za zP x);da Za|=b8 Zc;}}za zk+w*2 zc zw zb(i&7)==0 Yq>=gD zS J z=w>=5?1:0;zG zj i+w zZ l Za);j<=r Za zJ{zb i<l Zd||i>r Zd||(da Zd&d4 Za).any()zr++fz;cv q=fP(a,O,P,i,j,w);X v=bE(q.g)-pay*q.al;Y5(qW(a,i,j zz qA((*L)Za Z6,q);Y5(qW(a,j,i zz qA((*L)Zd Z6,q);Y5(qT(a,i,j,w zz qA((*R)[i+w-1]Z6,q);Y5(qT(a,j,i,w zz qA((*R)[j+w-1]Z6,q);}}}X a7=a ZA,ah=a7 Zt Yn fC=Y Zr k zo k<n Ye){zb(k&7)==0 Yq+.0007>=aE zS for(ZH a0:(*R)Zg)for(ZH a1:(*L)[k+1])ZC a0.n ZB)zD<a1.n zJ{cv x=a0.a Za,y=a1.a Zd Zj fR(x,y)zr++cF Z2[c3,e]=h8(a,x,y);qa ll c=a.c+c3 Zj c>B zr qa qf m0=a.c+x.al>B||aq(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a7 Zt;qa qf m1=a.c+y.al>B||aq(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a7 Zt;zH m0&&!m1 zr qa X v=aq(c,a.g+e.g,a.e+e.e z3 v<=ah zr ac q=a Z2 iz Zw(cv z){ZC z.k ZB)swap(Y6[z.i+i],Y6[z.j+i]zl;iz(x);iz(y);q.qI Zi q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qb;}Zv aJ Yn bL ZI ZX Y6 Za zF Zb l>i||Zb r<i||(b8 Zc&~aJ).any()){bL=Y;qm;}aJ zP x);}zH bL zr ZS width zj x.k,y.k);c9 zj c9,width);gs zj gs,2*(x.k+y.k zz dF+=m0&&m1;fi+=a.c+x.al>B||a.c+y.al>B;ah=v;out=q;fC ZI}}++cc Zj fC){++gj;bq zj bq,ah-a7 zl aC+=zh-t;F fC;}}

#ifndef CHALK_APPLY
#define CHALK_APPLY 1
#endif
#ifndef CHALK_BANK
#define CHALK_BANK 1
#endif
qd aG{qU I=__int128_t YT Z{J l,r,g,e Zx c;}YT hJ{Zu g7,atomic,bK,ar,bL,gQ;};qN hJ cnt;qN qk jv{qf on;ac a;J cu Ze,o Ze,p Ze,g Ze,e Ze Zx c Ze;}st Yn eq(Yr zv b){F memcmp(ZU zZ b.a zZ n*qD(J))==0;}qf cg(zv a zt aJ Ze{};ZX ZU Za zF x<1||x>n||aJ Zc||i<Zb l||i>Zb r zg za v:Zb aX)zH aJ[v]zg aJ Zc zo}zx}qf load(zv r zK Yg on&&r.c==Yg a.c&&r.g==Yg a.g&&r.e==Yg a.e&&eq(r,Yg a))zx zb r.c>B||!cg(r)zg Yg on ZI Yg a=r;z1){zn r.a Zd;Yg cu Zc=j;Yg c Zd=Yg c[ZF]+zW Yg o[ZF])*Zb p;Yg o Zd=Yg o[ZF]+Zb o;Yg p Zd=Yg p[ZF]+Zb p Z2 z=E[r.a[ZF]]Zc;Yg g Zd=Yg g[ZF]+z.g;Yg e Zd=Yg e[ZF]+z.e;}zx}I t(qa Z&q,J dB){F I(500000)*B*q.g-I(dB)*(I(500000)*q.c+I(B)*q.e zl qf c7(zv r,zv b,ac&YH X eE,X aE){++cnt.g7 YR load(r)||zh>=aE Yd hi zQ qJ zQ k ze Z v Ze;qo char aJ Ze{}Zr zk<=n+1 zL zb i<=n Ys b.a Za zF y<1||y>n||aJ Zf zg aJ Zf zo hi zj hi,Yg cu Zf z3 hi!=i||r.a Za!=y zr}zb i-qJ>1)v[k++]={qJ zZ ZT,0,0,0};qJ YM}zb k<2){++cnt.atomic;F Y;}qf cu=Y ZK k zJ{ZH q=v Zd;J l=q.l,R=q.r,oo ze q.c=-(Yg c[R]-Yg c[l-1]-zW Yg o[l-1])*(Yg p[R]-Yg p[l-1]zz q.g=Yg g[l-1]-Yg g[R];q.e=Yg e[l-1]-Yg e[R]Zr i=l;i<=R zL zn b.a Za;q.c+=zW oo)*Zb p;oo+=Zb o Z2 e=E[b.a[ZT]]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;cu|=t(q,r.g)>0;}
zH cu){++cnt.bK;F Y;}J as zO 12,k);cnt.gQ+=as<k;X mx zj eE,r ZP(Zs b.c<=B)mx zj mx,b ZP(zz qf iK=Y zI dw ze dw<(k>as?2:1)zd dw zt ix Ze;iota(ix,ix+k,0 z3 as<k){qe ik Zw(J a){qe w=t(v Yb,dw?b.g:r.g);F dw?-w:w;};sort(ix,ix+k,[&](Xa b){I x=ik(a),y=ik(b);F x!=y?x>y:a<b;}zl zv a=dw?b:r;zv c=dw?r:b Zx c3=a.c;J g=a.g,e=a.e;qo qu zQ b9 YV eg zQ ee ze ll ec ze for(qo j zo j<(1u<<as)zJ{zH(j&511)Yq>=aE zS J d=zi j);qu^=1u<<d;J sign=((qu>>d&1)^dw)?1:ZE Zp w=v[ix Yl];c3+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.ar Zj c3>B||g<=0)qb zd cnt.bL;X val=log(X(g))-c3*bA-zA e zF val>mx Zt){mx=val;b9=qu;ec=c3;eg=g;ee=e Y1 b9){ac q=a ZK as zJ zb b9>>j&1){ZH w=v[ix Zd];copy(c.a+w.l,c.a+w.r zZ Y6+w.l zl q.qI Zi q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&cg(q)){out=q;iK=qn Y1 zh>=aE zS}F iK;}}

qd bn{qk iO{ac v;X qh=-1.e100,df YV gv zQ aC zQ fn zQ dL zQ iZ zQ bk zQ hT zQ qG ze};qN iO a Yn hV(Zu h,X ph,X target){F!(h&7)&&ph<.985&&a.gv<J(55+1024*ph)&&a.df<.075*(.12+.88*ph)Yq+.0025<target;}qt iq(zv w,J fG,Zu h zK w ZA<=a ZP Zt||w.g<=0)F;ac q=w;q.qI Zi q.c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!aG::cg(q))F;a.v=q;a ZP=q ZP zm a.bk=fG;a.hT=h zd a.dL;}qt fQ(zv r,zv t,zv m,zB++a.gv;J h=cK Yn fF=(h/32+(h&31)/8+(h&7))&1;qa ac*b=fF?&t:&m zF aG::eq(r,*b))b=fF?&m:&t zF aG::eq(r,*b))F;X st=zh,aE zO qp-.0015,st+zf.0025,.075-a.df Zs st+.00006>=aE)F zd a.aC;ac p Yn jD=aG::c7(r,*b,p,a ZP,aE z3 jD)++a.fn Zj a.dL Yq+.00005<aE&&!aG::eq(a.v,r)&&!aG::eq(a.v,*b)zt h5=a.bk;ac z zd a.qG zF aG::c7(a.v,*b,z,max(r ZA,a ZP),aE)){++a.fn zd a.iZ;iq(z,h5 zZ h zl}zb jD)iq(p,1,h);a.df+=zh-st;}zv ds(zv r){F a.dL&&(r.c>B||a ZP>r ZA+1e-13)?a.v:r;}}qt fO(zB zb zh>=qp)F;qq=ah;YF h2 zm YL init Zi CHALK_APPLY&&cr.hb(n,an,aa,YL bD,YL YH YL in)){zC<=n Z9 zt a=(J)YL out Za;zD<=n YN)W Za Zd=YL bD Za Zd-a-(J)YL in Zd zu ZC 4096 zL cG Za=-log(-log((i+.5)/4096. zz cG[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qw=zh,dq=h1 YA;YB)aP[zq Za]=W[zq Za][zq[Yi]];J b7 zQ b2 ze ll fc zQ jr zQ iy zQ jj zQ aK ze X bg=qw Yc(qn){zb(cK&15)==0||aB-aK>=250000){bg=zh;aK=aB;}zb bg>=qp)F;X af=Yp qN qf gE=Y;zH gE&&af>.38&&n>=39&&qp-bg>.27){gE ZI ac q Zj el::fs(q,ah,0,zf qp-.084,bg+.164))&&q ZA>ag Zt){
qq=q;qS zm YF zD zc j)aP[zq Zd]=W[zq Zd][zq[j+1]];}Yx)F;af=Yp}qN qf fj=Y;zH fj&&af>.60&&n>=31&&qp-bg>.29){fj ZI ac q Yn iK=b6::fs(q,ah,zf qp-.14,bg+.107 zz
#ifndef SEAM_BLOCKS_KEEP
zb iK&&q ZA>ag Zt){qq=q;qS()zd b6::iA;YF ZL zc k)aP[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
Yx)F;af=Yp}dm::fN(af z3 dm::bu&&af>=dm::ja){ac current=qq;X a7=ag;hF::fs(qp);dm::final(qp);qq=ag>a7+1e-12?ah:current;YF YB)aP[zq Za]=W[zq Za][zq[Yi]];dm::bu ze Yx)F;af=(bg-qw)/(qp-qw zl eK r{};r.ad=aV(n+1);J jq=(es&2)?aV(gh):3 ZK jq zd j zt d=aV(n+1)Z2 w=[](J k){F W[zq Zg][zq[k+1]];}zF w(d)<w(r.ad))r.ad=d;}++cK;J lo=n,hi YV bk=(es&2)?i1+aV(hU):4+aV(14);b4 a2[64];zX hy dr;copy_n(zX ij,2,zX bv)Z2 cP Zw(J e){zn zq[e],y=zq[e+1];J*p=&W Zc Zf;dr.c5(*p,-zX S*(1+zX bg)zl;X T=(es&1)?dq:aa*(h1*(1.-af)+.006*af);ac g1,g4=qq;X g3=qq ZA,ha=ag;X dY=-1e100;J aw ze au::fI ae{};YZ hC wait{},ea{}Yn bI=Y,dS=Y,jC=Y,ek=Y,contains=Y Yn cY=Y,bC=Y zI k ze k<bk Ye){r.beta=(k+1==bk)?0.:iI+fA()*(iH-iI);r.eD=aa*i7*(1.-jh*af)*fA zm r.dU=Yh g*bA;zX bg=k;r.cU(wait,k+2<bk,k);r.scan Zi k&&bt&&a2[Y7].b==a2[Y7].c&&zX bv Zn&&aV(100)<dI){qe p=&a2[Y7]Zj bt>1){bw<1>(r,p);bw<-1>(r,p ZV zb Z5 1)bw<1>(r,p);qz bw<-1>(r,p Yt aV(100)<ew&&((Z5 1)?bw<1>(r):bw<-1>(r)))++ep zF k)hI::je(r.ad,r.ap)Zj ae.bL){qU qd au zd f3;X cM=ae.aC+max(0.,r.ap)Yn back=cM+dA YA<ae.fF+hI::hP(ae.bs z3 cz==2)back=back&&k<=2 Zj cz==3)back=back&&af>.42 zF back){++f9;ae.reverse(dr);wait=ea;bI=jC;dS=ek;--k;cY ZI r.qP=ae.other;r.qr=ae.bs;r.ap=ae.fF;r.qG=-1.e100 zd ae.qj;}ae.bL=Y;}zb r.ap<-1e10 zS X qC=qq ZP zm J f4=dr.used;zX bg=k;ea=wait;jC=bI;ek=dS;bI|=dS;b4 q=r.qP;a2 Zg=q;q.gW zm
cP(Y6);cP(q.b);cP(q.d z3 q.b!=q.c)cP(q.c);lo zO lo,Y6);hi zj hi,q.d);q.apply()zd eh Z2 cW Zw(J i zt&w=W[zq Za][zq[Yi]];dr.dE(w);aP[zq Za]=w;};cW(Y6);cW(q.d);cW(Y6+q.d-q.c z3 q.b!=q.c)cW(Y6+q.d-q.b);qS zm r.ad=r.qr Zj(YZ cz&1)&&k+1<bk)dS=wait.apply(q,r.ad);X val=qq ZP zm YL sample(r.ad,val)Zj val>dY){g1=qq;dY=val;aw=k Z3 bC=cY;contains=bI zF cY)++au::fC;}zb au::cz&&ae.qj<au::fZ&&r.ap-r.qG<au::hf YA&&k+1<bk){X aC=(val-qC)*an zF aC<r.qG-au::gi YA){ae.a8=q;ae.other=r.bo;ae.qX=f4;ae.aC=aC;ae.bs=r.aF;ae.fF=r.qG-au::hY*r.eD*3.;ae.bL=qn Y1(eh&63)==0||aB-aK>=250000){bg=zh;aK=aB zF bg>=qp zS}zb es&4){X db=(val-g3)*an-zf 0,W[zq[r.ad]][zq[r.ad+1]])Zj(YZ cz&4)&&k+1<bk)db+=wait.g9 Zi db<-(iX YA+en*T)&&!ae.bL)qm zu qf wv=CHALK_BANK&&aw&&bn::hV(cK,af,qp);qN ac jG zF wv)jG=qq;dr.iG Zi YL qj)YL cO(YL qj>=bk)zd b2 Zj aw&&dY>g3+T/an*g2[Z5 65535]){qq=g1 zF dY!=g3){++b7;jr+=aw;}qz++jj Zj ag>ha){++fc zF contains)++YZ f8 zF bC)++au::et zu qz{++iy;qq=g4;}zb(es&1)&&b2>=fU){X target=i6*pow(1.-af,fT)+eC;dq=qO(dq*exp(ef*(target-X(b7)/b2)),.004 YA,jp YA);b7=b2 ze}zb(es&8)&&qq ZA<ag-24.*T/an){qq=ah;lo ze hi=n;}zb hi>lo zK(hi-lo)*12>n)YF qz bF(lo zZ hi)Yu lo;i<=hi ZB)aP[zq Za]=W[zq Za][zq[Yi]];}YL sync Zi wv)bn::fQ(ah,jG,g1,qp zl}qd iP{qU qd dm;J cB Ze,dT Ze,eb Ze,first Ze Ze,ht[gH*8]Zx cT Ze,dD,ar,eR,iF;bM by Ze YT hH{ll qh;U qM;J aU,k;}ai[gH*2];J gT(J t,qa bM&ao zt d=t ZE
for(;;zt b=first Zh Yl,cq ze ZC 8 ZB)cq+=__builtin_popcountll(ao.a Za&by Zm.a Za);J qj=t-1-(b-eb Zm)+cq zF qj==eb Zm)F b zF qj<0||qj>=d)F 0;d=qj zu qf bm(X qp,J as,qf ay,ll bf){++dD;aY*av=GA,*qr=GB;aY&bG=av Zn;bG zY J qB Ze,l Ze,o Ze,p Ze,freq Ze zY z2 cB Za YM o Za=ay?V Za.p:V Za.o;p Za=ay?V Za.o:V Za.p;}sort(cB zZ cB+n zZ[&](Z7){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zC zc zw cnt Za ze bi Za zY qF Za zY by Za zY}U aN zQ cn=479811351 Zx dZ=dM;op Zn ze ZX cB Za;qB Zc YM dT Za=ay?YI Zb l:Zb r;l Za=ay?YI Zb r:Zb l;++freq[dT Za];qF[l Za]zP i);by[dT Za]zP i z3!(i&31))bG.aX[i/32]=aN;op Za=(U(p Zc)<<32)+o Zc;dZ+=zW J(aN))*p Zc;aN+=op Za;cn^=cn<<13;cn^=cn>>7;cn^=cn<<17;bV Za=cn;bG Y0 zP i);bG.qM^=bV Za;}ZX cB Za;cT Za ze Z4 i zd j Ys cB Zd zF dT Za<=l Zd||(ay?b8 Zc Zf:aL Zc Zf))cT Za+=o Zc*p Zf-o Zf*p Zc;}dZ+=cT Za;Zp qK=ay?Zb suc:Zb aX Zj qK zV)bG.aQ zP i)Y3 qK){J j=qB Zf YR bi Za.ci(j)){bi Za zP j);gc Zd[cnt Zd++]=i zu freq Za+=freq[ZT];eb Za=i-freq Za ZK 8 zJ{qF Za.a Zd|=qF[ZT].a Zd;by Za.a Zd|=by[ZT].a Zd Y1 dZ>bf zg za t=n;t;--t)za d ze d zc d)first Zh Yl=eb Zh<=d?t:first[t+1]Yl;Zz);table Zd Zg=table Zd[k&(Y7)]+(i<=n?op Za:0 zl J qj=1,sz=8 Yc(sz<8*as)sz*=2;aI Zn.dc=dZ zI zT zK zM J eH ze ll dk=bf;qY(ht,0,sz*qD(J zz qe gw Zw(){++iF;qE(ai,ai+as,ai+eH,[](qa hH&a,qa hH&b){F a ZP==b ZP?a.qM<b.qM:a ZP<b ZP;});dk=ai[as]ZP;eH=as;qY(ht,0,sz*qD(J zz
zD<eH zd j zt u=ai Zd.qM&(sz-1)Yc(ht Zk)u=(u+1)&(sz-1);ht Zk=j+1 zu zI g ze g<qj zd g){zH(g&63)&&zM ZH z=av[g];J b=gT(t,z Y0)zd ar;ZC 8 zL U qu=z.aQ.a Za&qF Zh.a Za&by Zm.a Za Yc(qu zt k=i YP(qu);qu&=qu-1 zd eR;U a=qC(z,k)Zx bz=zW J(op Zg))*J(a>>32)-zW J(a))*J(op Zg>>32)-cT Zg Zx v=aI[g].dc+bz zF v>dk zr U qM=z.qM^bV Zg;J u=qM&(sz-1)Yc(ht Zk){ZH a7=ai[ht Zk-1]zF a7.qM==qM){bM x=z Y0,y=av[a7.aU]Y0;x.gV(k);y.gV(a7.k);zH memcmp(&x,&y,qD x)zS}u=(u+1)&(sz-1 zl zH ht Zk){ht Zk=++eH;ai[eH-1]={v,qM,g,k};}Yv v<ai[ht Zk-1]ZP)ai[ht Zk-1]={v,qM,g,k}zF eH==as*2)gw(zl}}zH eH zg zb eH>as)gw zm qj=eH ZK eH zJ{qe u=ai Zd;J k=u.k;cF Zh Zd=(u.aU<<9)|k;aI Zd.dc=u ZP;ZH y=qr Zd;y=av[u.aU];y.qM=u.qM;y Y0.gV(k);y.aQ.gV(k)zI d ze d<cnt Zg zd d){J v=gc Zg Yl YR y Y0.aT(bi[v]))y.aQ zP v zl za d=(k>>5)Z3 d<=n/32 zd d)y.aX Yl-=op Zg;}swap(av,qr zl ac q=qq Yu n,h ze i;--i zt z=cF Za ZN;Y6[ay?YI i:i]=cB[z&511];h=z>>9;}q.qI Zi q.c!=aI Zn.dc||q.c>bf zg qf aJ Ze zY ZX Y6 Za YR x||x>n||aJ Zc||Zb l>i||Zb r<i zg ZQ:Zb aX)zH aJ Zf zg aJ Zc ZI}qq=q;qS zm zx}qt find(zB za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qp)F;bm(qp,as,r,as==128?am.c:B zl}}qd iS{qU qd dm Yn ib(Z0 p,J*qC,J*bU,X qp,ac&res){YX Q=11;J n0=p zp,q zQ l[Q]Ym a[Q]Ze,o[Q]Ze Ym cw Ze Ym aA Ze Ym c6 Ze[Q]zY U bR[Q],g8 zo{qU qd eG zI zk<=n0 Z9){aZ Za=hr Za=bO Za ze zG=i Z3 j<=n0 YN)zb aL[Yk[p[ZT]]][Yk[p[ZF]]])target Za[bO Za++]=j;}
za i=n0;i;--i)++aK,cJ(i)zI zk<=n0 Z9)zb aZ Za)hr[aZ Za]=i Zr zk<=n0 Z9)zH aZ Za zK q==Q zg zG YM j;j=hr Zd Ys Yk[p[ZF]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Ym dZ Ze,qV Ze zI k ze k<n0;k++){zb k)cw Zg=cw[Y7]+(p Zg!=p[Y7]+1 z3 k&&cw Zg!=cw[Y7])first[cw Zg]=k;aA[cw Zg]=k;zn Yk[p Zg];dZ Zc ze qV Zc=n0 ZE ql(dZ Zc<n0&&!ca[dZ Zc].ci(x))dZ Zc++Yc(qV Zc>=0&&!ca[qV Zc].ci(x))qV Zc--;}zb q<2 Yd m=cw[n0-1],D zQ gu[Q][Q];ZC q Z9){bR Za=g8 zF g8>(~U(0))/(l Za+1)zg g8*=l Za+1 ZK i YN)gu Za Zd=D,D+=(l Za+1)*(l Zd+1)Zr k:p)ZQ ze y<l Za;y++)zb b8[Yk Zg][a Za Zf])c6[Yk Zg]Za=y Z3}qa ll fE=ZY 60 Zj zW D)*(m+1)>1300000||m>12||zW n0+1)*D>4500000 Yd qX[Q],qQ ze ZC q Z9)qX Za=qQ,qQ+=l Za Z3 ZR ll>d((m+1)*D),f((m+1)*D),al(m*qQ*q),mu(al zp)Zx hh Ze zY qe cu Zw(J b,Yw s,J j){F((b*qQ+qX Za+s)*q+j zl Z2 dg Zw(J k,Yw s,J j,J t Ys a Za[s];ZH x=V Zf Yn fail=c6 Zf Zd>t||max({s+t,dZ Zf,first[cw Zg]})>zf{s+t+n0-l Za-l Zd,qV Zf,k});F 4000000000LL*fail+zW o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zW bU Zg)*x.o;}zI b ze b<m;b++){J v=aA Zm;J gp=bU[v]-bU[v+1],go=qC[v+1]-qC[v];ZC q Z9){ll x Zo z zo z<=l Za;z++){ZH u=V[a Za[z-1]];x+=zW gp)*u.o-zW go)*u.p ZK q YN)zb i!=j)al[cu(b,i,z,j)]=-x zu}J bu=m?20:0 Zr it ze it<=bu;it++){fill(d zy d zR fE);fill(f zy f zR fE);fill(mu zy mu zR fE)Zr zk<q Z9)zD<i YN zt w=l Zd zZ h=gu Za Zd;d[h+D*m+l Za*w+l Zd]=f ZN ze
za b=m;b Z1 b--)za s=l Za;s Z1 s--)za t=l Zd;t Z1 t--zt r=h+D*b+s*w+t,k=aA Zm Zx&v=d[r]Zj b<m)v=d[r+D]+al[cu(b Yo)]+al[cu(b,j,t,i)]zF s<l Za)v zO v,d[r+w]+dg(k Yo,t Zs t<l Zd)v zO v,d[r+1]+dg(k,j,t,i,s)Yt it<bu)za b ze b<m;b++)ZG l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=aA Zm,u=cu(b Yo),v=cu(b,j,t,i z3 s<l Za)f[r+w]zO f[r+w],f[r]+dg(k Yo,t Zs t<l Zd)f[r+1]zO f[r+1],f[r]+dg(k,j,t,i,s zz ll z=f[r]+al Zk+al[v];f[r+D]zO f[r+D],z);z+=d[r+D]-d ZN;mu Zk zO mu Zk,z);mu[v]zO mu[v],z Yt zM}za b=m ZE b Z1 b--zt dy=aA Zm Z3 ZR ll>u(qQ),cA((q+1)*(dy+1),fE),hg(cA);ZC q Z9)ZG l Za;s++){zD<q YN)zb j!=i)u[qX Za+s]-=al[cu(b Yo)];}J W=dy Z3 cA Zn=hg[q*W]Zo k ze k<q;k++)ZQ ze y<=dy;y++zt a=k*W+y,z=(q-k)*W+y zF cA Yb!=fE)ZG zf l Zg,dy-y);s++)cA[a+W+s]zO cA[a+W+s],cA Yb+u[qX Zg+s]z3 hg Z6!=fE)ZG zf l[q-1-k],dy-y);s++)hg[z-W+s]zO hg[z-W+s],hg Z6+u[qX[q-1-k]+s]zl hh Zm=hh[b+1]+cA[q*W+dy]zF it==bu zr ZC q Z9)ZG l Za;s++){ll h=fE Zr v ze v+s<=dy;v++)zb cA[i*W+v]!=fE&&hg[(Yi)*W+dy-s-v]!=fE)h zO h,cA[i*W+v]+hg[(Yi)*W+dy-s-v]z3 h==fE zr ll ho=h+u[qX Za+s]-cA[q*W+dy]ZK q YN)zb i!=j)ho+=mu[cu(b Yo)]ZK q YN)zb i!=j){J k=cu(b Yo)Zx z=(ho/q-mu Zg)/(m+1);al Zg+=z zF abs(al Zg)>(ZY 45)zg}}}}ZR ll>().swap(f);ZR ll>().swap(d);ZR ll>iU((n0+1)*D)zI zk<q Z9)zD<i YN){J w=l Zd zZ h=gu Za Zd zI k=n0 ZE k Z1 k--zt b=cw Zg,i9=aA Zm==k&&b<m;
za s=l Za;s Z1 s--)za t=l Zd;t Z1 t--zt r=h+D*k+s*w+t Z2 get Zw(Z7){F iU[D*(k+1)+h+x*w+y]+(i9?al[cu(b,i,x,j)]+al[cu(b,j,y,i)]:0LL zl Zx z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&ca Zg.ci(a Za[s])&&c6[a Za[s]]Zd<=t)z zO z,get(s zZ t)+dg(k Yo,t Zs t<l Zd&&ca Zg.ci(a Zd Zh)&&c6[a Zd Zh]Za<=s)z zO z,get(s,t+1)+dg(k,j,t,i,s zz iU[r]=z Y1 zM}qk bW{ll aC;U key;J qJ,aU;};ZR bW>bY={{0,0,0,-1}};J ht zO n0+2,19);zU index(ZO ht);ZR pair<ll,J>>cQ={{0,0}};J eH ze ql(!cQ zV){pop_heap(cQ zy cQ.qp(zz qe[f,g]=cQ.back zm cQ.pop_back Zi bY[g].qJ<0 zr bY[g].qJ=~bY[g].qJ YR(++eH&255)&&zM bW qq=bY[g];J x[Q],k zQ dB ze ZC q Z9)x Za=Yh key/bR Za%(l Za+1),k+=x Za,dB+=o Za[x Za]zF k==n0){res=am Yc(k)res.a[p[--k]]=~bY[g].qJ,g=bY[g].aU;zx}ZC q Z9)zb x Za<l Za){J y=a Za[x Za]YR ca Zg.ci(y)zr qf ok ZI zD<q YN)zb x Zd<c6 Zf Zd)ok=Y;zH ok zr U key=Yh key+bR Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yc(index ZN&&bY[index ZN].key!=key)h=(h+1)&((ZO ht)-1)Zx c3=Yh aC+zW dB+qC Zg)*V Zf.p+zW bU Zg)*V Zf.o YR index ZN zK bY zp>=200000){F Y;}index ZN=bY.qv zm bY.qg({ZY 60,key,0,0}zl J id=index ZN;ZH u=bY[id]zF u.qJ<0||u.aC<=c3 zr u={c3,key,y,g};J z0=k+1==n0?m:cw[k+1],h0=D*(k+1)Zx h3=c3*(q-1)+hh[z0]zd x Za Zr z zo z<q;z++)zD<z YN)h3+=iU[h0+gu Z6 Zd+x Z6*(l Zd+1)+x Zd];--x Za Zj cQ zp>=450000 zg cQ ZZ(-h3,id);push_heap(cQ zy cQ.qp()zl}F Y;}ll ar,eR;J h9,fV Yn jb(Z0 p,X qp zt m=p.qv Zi m<=1)zx
J qB Ze,qC Ze,bU Ze,lo Ze,hi Ze;bM all;YW)qB[Yk Za]=i Zr i:p)all zP Yk Za);U qM zQ random=37499816439ULL ZK m zJ{zn Yk[p Zd],l=Zb l,r=Zb r;bi Zc zY ZQ:Zb aX)zb YK(y))bi Zc zP y);qz l zj l,qB Zf+1)Zr y:Zb suc)zH YK(y))r zO r,qB Zf-1);lo Zc=l;hi Zc=r zI t ze t<m zd t)zb l<=p Zh&&p Zh<=r)ca Zh zP x)Yz<<13 Yz>>7 Yz<<17;bV Zc=random;qM^=random;}J o zQ w ze YW)zH YK(Yk Za))w+=V[Yk Za].p Yu 1,t ze i zc zw zn Yk Za Zj YK(x)){qC Zh=o;bU[t++]=w;}qz o+=Zb o,w-=Zb p;}ac q zF ib(p,qC,bU,qp,q))goto f6;{bM jz Ze={}zI z:p Ys Yk Z6 zI h:p){zn Yk ZN Zj y==x||hi Zc>hi Zf||b8 Zc Zf||b8 Zf Zc zr qf ok=qn Zr a:V Zf.suc)zb YK(a)&&!aL Zc Yb&&lo Yb<=hi Zc){ok=Y;qm;}zH ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zx d=zW V Zf.o)*Zb p-zW Zb o)*V Zf.p zF a<0||b<0 zK d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zt gO=YK(t)?lo Zh:qB Zh,b3=YK(t)?hi Zh:qB Zh Zj b3>max(lo Zc,lo Zf)&&gO<hi Zc)d+=zf 0LL,zW a)*V Zh.p+zW b)*V Zh.o zl}zb d>0||(d==0&&x<y))jz Zf zP x Yt zM}qk gk{bM ao;U h;J br Zx val;};ZR gk>a,b;ZR qo>trace;qN J ei[ZO 17];J qw Ze;a.assign(1,gk{all,qM,0,0});trace Zy za t ze t<m zd t){qw Zh=trace.qv Zi qw Zh>12000000 zg qY(ei,0,qD ei);b Zy zD<(J)a zp zJ{zH(++ar&63)&&zM ZH u=a Zd;bM aQ Zr z ze z<8 zd z){U f=u Y0.a Z6&ca Zh.a Z6 Yc(f Ys z YP(f);f&=f ZE zH u Y0.aT(bi Zf))aQ zP y zl}za z ze z<8 zd z){U f=aQ.a Z6 Yc(f){
J y=z YP(f);f&=f-1 zF aQ.aT(jz Zf))qb zd eR Zx qh=u.val+zW u.br+qC Zh)*V Zf.p+zW bU Zh)*V Zf.o;bM ao=u Y0;ao.gV(y);U h=u.h^bV Zf;J id=h&131071 Yc(ei[id]){ZH v=b[ei[id]-1]zF h==v.h&&!memcmp(&v Y0,&ao,qD ao)zS id=(id+1)&131071;}zH ei[id]zK b zp==65536 zg b.qg({ao,h,u.br+V Zf.o,ZY 61});ei[id]=b.qv zm trace.qg(0 zl J k=ei[id]-1 zF qh<b Zg.val)b Zg.val=qh,trace[qw Zh+k]=(j<<9)|y zu}zb b zV zg a.swap(b zl q=am Zr i=m-1,k ze i Z1--zw qo h=trace[qw Za+k];Y6[p Za]=h&511;k=h>>9 zu f6:q.qI zm J aJ Ze zY ZX Y6 Za zF x<1||x>n||aJ Zc||Zb l>i||Zb r<i zg ZQ:Zb aX)zH aJ Zf zg aJ Zc zo}zb q.c<am.c){qq=q;qS(zl zx}qt fs(zB ZR ZR J>>bh(1);YW)bh Zn.qg(i)Yc(!bh zV Yq<qp){qe p=qP(bh.back(zz bh.pop_back zm J m=p zp,a zQ b zQ ah ze ZC m ZB zt lo=n,hi ze zG YM j<m zJ{ZH v=V[Yk[p Zd]];lo zO lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZT])qm zF j+1<m&&hi>=p[j+1]zr J d zO j+1-i,m-ZF+i z3 d>ah)ah=d,a=i,b=j+1 Y1 ah){bh ZZ(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);bh.qg(qP(p)ZV{++h9 ZK m zJ ca Zd zY fV+=jb(p,qp zl}}}qd iT{J cN ze qf bz(Z7){F Zb r<V Zf.l||(aL Zc&b8 Zf).any(zl qt fs(){zN){cN+=erase_if(Zb suc,[&](J y){F bz(x,y zl);erase_if(Zb aX,[&](J y){F bz(y,x zl zl}}qd SP{qk bj{J O,P;zU v;};J jf,jl,fq,g6 Yn qC(qa bj&a,qa bj&b){F zW a.P)*b.O>zW b.P)*a.O;}ZR ZR J>>cb(Zv ao,qf gS){ZR ZR J>>z Yc(ao.any()){size_t x=ao._Find_first zm ao.qH(x);z ZZ(1,x);ZH v=z.back zm for(size_t i ze i<v zp zL
J u=v Za Z2 qu=b8 Zk|aL Zk;qu=(gS?qu:~qu)&ao;ao^=qu;for(size_t y=qu._Find_first zm y<N;y=qu._Find_next(y))v.qg(y);}}F z;}

qf ih(Z0 v,ZR bj>&YH zB J n=v.qv Zi n>14 Yd aS=ZO n;zU O(aS),P(aS),hs(aS),jF(aS);ZR ll>val(aS);J qu Ze zY ZC n ZB)zD<n zJ zb b8[v Za][v Zd])qu Za|=ZO j Zr m zo m<aS zd m Y2 zi m),r=m^(ZO j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hs[m]=hs[r]|qu Zd;}za fy=aS ZE fy;){zb zM J aM Zo m=fy;m;m=(m-1)&fy)zH(hs[m]&fy&~m)){zH aM||zW P[m])*O[aM]>zW P[aM])*O[m]||(zW P[m])*O[aM]==zW P[aM])*O[m]&&zs(qo)m)<zs(qo)aM)))aM=m;}zH aM zg za m zo m<=aM zd m)zb(m&~aM)==0){ll w=ZY 62;J bJ=-1 Zr x=m;x;x&=x-1 Y2 zi x z3 qu Zd&m zr J q=m^(ZO j)Zx z=val[q]+zW V[v Zd].o)*P[q]zF z<w){w=z;bJ=j zu val[m]=w;jF[m]=bJ;}bj a{O[aM],P[aM],{}}Zr m=aM;m;Y2 jF[m]zF j<0 zg a.v.qg(v Zd);m^=ZO j;}ZD qg(qP(a zz fy^=aM;}++g6;zx}qf bm(Z0 eu,ZR bj>&YH zB zb zM++fq zF eu zp==1){zn eu Zn;ZD qg({Zb o,Zb p,{x}});zx}Zv qu zI x:eu)qu zP x)Z2 z=cb(qu,qn)Yn cj=z zp>1;zH cj){z=cb(qu,Y z3 z zp==1)F ih(eu,YH qp);sort(z zy z zR[](Z0 a,Z0 b){F aL[a.front()][b.front()];})zd jl;}qz++jf;for(Zp v:z){ZR bj>p YR bm(v,p,qp)zg for(ZH j:p){ZD qg(qP(j zz ql(!cj&&out zp>=2&&qC(ZD back(),out[out zp-2])){bj b=qP(ZD back(zz ZD pop_back zm ZH a=ZD back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zR b.v zy b.v.qp(zz}}}zb cj)stable_sort(out zy out zR qC);zx}

J ex zQ ez zQ dG zQ ey ze X fp ze qf dH(ac&q,zB++ex;X t0=zh;J qB Ze,cnt Ze,rem Ze zY ac t{}Zr zk<=n Z9 Ys Y6 Za zF y<1||y>n zg qB Zf YM}za x zo x<=n;x++){cnt Zc=J(Zb aX zp)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zM J L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0+1)++L;J bJ ze zG zo j<=n YN)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bJ||qB Zd<qB[bJ]))bJ=j;zH bJ zg t.a[t0]=bJ;cnt[bJ]=ZE--rem[V[bJ].r]Y3 V[bJ].suc)--cnt Zf;}J at Ze zY YW Ys t.a Za zF at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aX)zH at[v]zg at Zf YM}t.qI()zd ez;fp+=zh-t0;ey+=equal(t.a zZ t.a+n zZ Y6+1 z3 t.c>B zg++dG;q=t;zx}

qf jd(ac&q,zB zU z(n);iota(z zy z zR 1);ZR bj>eU;zH bm(z,eU,qp)Yd p zQ at Ze zY for(Zp b:eU)za x:b.v){at Zc=++p;Y6[p]=x;}zb p!=n zg zN zK at Zc<Zb l||at Zc>Zb r)F dH(q,qp)Y3 Zb suc)zb at Zc>=at Zf zg}q.qI zm zx}qt dJ(zK n<20)F;ac z zF jd(z,zh+.028)&&z.c<=B){qq=z;qS(zl}}

J main(){read zm am.c=ZY 62;construct(0. z3 n>1){ZC 65536 ZB)g2 Za=log((i+.5)/65536.);ZC 8&&(!aj||i<2)ZB)construct(fA()*.25 z3!aj)SP::dJ zm zH aj){dN::fS zm construct(0.,qn);zH aj){qq=am;gA(bT*.8 zl zH aj)hB::aD(bT*.81 z3!aj)iS::fs(bT*.26);zH aj)iP::find(bT*.68 zl qq=am;YF zH aj)eL(zh,bT,qn)Zj aj Yq+.002<bT){iT::fs zm qq=ah;YF h7(Q+n*85000.);X fr=.09;fe zm X bg=zh;eL(bg,bg+(bT-bg)*fr,Y);fO(bT zl}zv res=aj?(CHALK_BANK==1?bn::ds(ah):ah):am;

YW)printf("%d%c",res.a Za," \n"[i==n]zl
