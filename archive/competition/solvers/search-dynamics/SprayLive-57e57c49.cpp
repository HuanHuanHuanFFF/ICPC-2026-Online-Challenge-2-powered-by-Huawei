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
#define Zi zm zb
#define Zj ;zb
#define Zk [u]
#define Zl *(pp[b]-pp[a])-zX po[b]-po[a]
#define Zm [b]
#define Zn [0]
#define Zo +1.e-13
#define Zp ze za
#define Zq qb qf&
#define Zr =read zm
#define Zs ;za
#define Zt zA zb
#define Zu long long
#define Zv bitset<N>
#define Zw =[&]
#define Zx ;ll
#define Zy .clear zm
#define Zz zF<=n/8 zL za k zo k<256 zd k zt i=j*8+zi k
#define ZA =qn;
#define ZB a2=zh zG a2>=qp
#define ZC zd i
#define ZD -1;
#define ZE zE<
#define ZF j-1
#define ZG za s ze s<=
#define ZH qo=ab;qG zm
#define ZI qf&
#define ZJ out.
#define ZK <-zY S/2
#define ZL za k ze k
#define ZM [h]
#define ZN 1<<
#define ZO za y
#define ZP qd<
#define ZQ i-1
#define ZR a.a
#define ZS zl qz
#define ZT zX po
#define ZU z4 zn
#define ZV 1LL<<
#define ZW .emplace_back
#define ZX qb zV&
#define ZY ag=(a2-qt)
#define ZZ >=0;
#define Z0 ;zF<
#define Z1 .qe zm
#define Z2 ;qf
#define Z3 +1;
#define Z4 zI zo j<
#define Z5 eb()&
#define Z6 [z]
#define Z7 J x,J y
#define Z8 D>0?
#define Z9 ;qg
#define Ya ;i++
#define Yb make_unique<array<array<iP,2>,N
#define Yc [a]
#define Yd ;ql
#define Ye zg J
#define Yf zd k
#define Yg u.b=u.
#define Yh st.
#define Yi qb J
#define Yj au zQ au,
#define Yk am.a
#define Yl [d]
#define Ym ={},
#define Yn ,i,s,j
#define Yo ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define Yp &&zh
#define Yq zw a,
#define Yr zt y=
#define Ys zl zb
#define Yt zK i=
#define Yu qz zb
#define Yv qo.
#define Yw J i,J
#define Yx bZ+l,bZ+p z1 fh
#define Yy ;random^=random
#define Yz *aa
#define YA zp[i+1]
#define YB zE zc i
#define YC be<Y>(af,af+t,af+u);qz za u
#define YD <=qp zd
#define YE ze J
#define YF zG!
#define YG p[a+1]
#define YH n+1-
#define YI bR>0?
#define YJ all.ci
#define YK =i;
#define YL ;j++
#define YM *p=zp
#define YN *64+qs
#define YO template<qg reverse>qi qu
#define YP beta*max(-250000,zf 0,qL)
#define YQ +=100.*(exp(ae)-exp(a7))/
#define YR zH i
#define YS qi J
#define YT bY::
#define YU aX::
#define YV ;qk
#define YW .an
#define YX zu zb
#define YY zt j=
#define YZ zK y:
#define Y0 qp-qt
#define Y1 q.qB=v-bF
#define Y2 q.a
#define Y3 k-1
#define Y4 f.qO.
#define Y5 eF*jitter
#define Y6 J a,J
#define Y7 +n z1
#line 16 "ForwardHarbor-pass1.cpp"
#define F return
#define J int
#define X double
#define Y false
#define qa continue
#define qb const
#define qc namespace
#define qd vector
#define qe value
#define qf auto
#define qg bool
#define qh push_back
#define qi inline
#define qj count
#define qk struct
#define ql while
#define qm break
#define qn true
#define qo cur
#define qp end
#define qq unsigned
#define qr next
#define qs __builtin_ctzll
#define qt start
#define qu void
#define qv mask
#define qw size
#define qx begin
#define qy constexpr
#define qz else
#define qA include
#define qB rank
#define qC before
#define qD sizeof
#define qE nth_element
#define qF release
#define qG reset
#define qH second
#define qI assess
#define qJ last
#define qK prev
#define qL weak
#define qM hash
#define qN using
#define qO move
#define qP span
#define qQ memcpy
#define qR retain
#define qS right
#define qT static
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
#define zp qo.a
#define zq .qw()
#define zr )qa;
#define zs __builtin_popcount(
#define zt ){J
#define zu ;}}
#define zv .qe()
#define zw qb ad&
#define zx i){
#define zy F qn;
#define zz .qx(),
#define zA ));
#define zB .000002*
#define zC X qp){
#define zD =0,
#define zE za i ze i
#define zF za j ze j
#define zG ;zb
#define zH za zk zc
#define zI za j
#define zJ zb!
#define zK ;za
#define zL zd j)
#define zM ){zb
#define zN zd zx
#define zO zh>=qp zg
#define zP za x zo x zc x
#define zQ =zf
#define zR .set(
#define zS .qp(),
#define zT )qm;
#define zU t zo t zc t
#define zV qd<J>
#define zW .empty()
#define zX ll(
#define zY ac::
#define zZ ={};
#define z1 +1,
#define z2 +1)
#define z3 zI zo j zc j
#define z4 zH zx
#define z5 )zG
#line 16 "ForwardHarbor-short.cpp"
qN qc std;qN ll=Zu;qy J N=508;X bU=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qc hI{char eX[ZN 16];zn 0,y ze YS qr(zM x>=y){x ze y=(J)fread(eX,1,qD eX,stdin z5!y)F 0;}F eX[x++];}ll read(qg f=Y zt c=qr zm ql(c<=32&&c)c=qr zm ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Ys f zt k=1000;a*=k zG c=='.'){c=qr zm ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zu uint64_t dL=14536031621304249141ULL;qi uint32_t eb(){dL^=dL<<7;dL^=dL>>9;F(uint32_t)dL;}YS aT(J n){F J((uint64_t(eb())*n)>>32 zl qi X fD(){F(eb()+.5)*0x1p-32;}qk aO{J g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qk eL{J l,r,o,p;zV aV,suc;};J n,m Zx B,dO;X bC;eL V Ze;J Q;aO E Ze Ze;J b4 Ze,nt;Zv b8 Ze,aK Ze;J dl Ze YV ad{J a Ze zZ ll c YE g zD e ze qu qI(){c=dO;g=Q;e ze ll o ze ZU a Za;c+=o*Zb p;o+=Zb o;aO s=E[a[ZQ]]Zc;g+=s.g;e+=s.e zu X qe()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bC-zB e zu qo,ab,am;X ae=-1e60 Z9 aj=Y;qu read(){qN hI::read;n Zr ll L Zr B Zr bC=1./B;z4 Q+=read(1);eL&h=V Za;h.o Zr h.p Zr dO+=L*h.p+read()*h.o;}YR)z3)E Za Zd.g=read(1);YR)z3)E Za Zd.e=read(1);m Zr za zk<=m ZC zt u=read(),v Zr V Zk.suc.qh(v);V[v].aV.qh(u zl J cnt Ze;z4 V Za.l Zr V Za.r Zr zJ(cnt Za=(J)V Za.aV zq))b4[nt++]YK}ZE n zN zn b4 Za;Zb l zj Zb l,1+(J)b8 Zc.qj(zA ZO:Zb suc){V Zf.l zj V Zf.l,Zb l z2;b8 Zf|=b8 Zc;b8 Zf Zc=qn YF--cnt Zf)b4[nt++]=y zu
za i=n ZD i ZZ--zx zn b4 Za;Zb r zQ Zb r,n-(J)aK Zc.qj(zA ZO:Zb aV){V Zf.r zQ V Zf.r,Zb r-1);aK Zf|=aK Zc;aK Zf Zc ZA}++dl[Zb r]zu qu qR(){zb Yv c<am.c)am=qo zG Yv c<=B){X v=Yv qe Zi v>ae){aj ZA ab=qo;ae=v zu}qc dP{qk hA{J u,ea Zx fa;}YV Cut{ZP hA>dR[N+2];J fg[N+2],cu[N+2],q[N+2];qT qy J S zD T=N;qu dp(Z7,ll au){dR Zc.qh({y,J(dR Zf zq),au});dR Zf.qh({x,J(dR Zc zq)-1,0}zl qg bfs(){qY(fg,0,qD fg);fg Zn zo q Zn YE h zD t zo ql(h<t){zn q[h++];for(ZI a:dR Zc)zb a.fa>0&&!fg[a.u])fg[a.u]=fg Zc z1 q[t++]=a.u;}F fg[T];}ll push(J x,ll au){zb x==T)F au zK&k=cu Zc;k<(J)dR Zc zq Yf){hA&a=dR Zc Zg zG a.fa>0&&fg[a.u]==fg Zc z2{ll z=push(a.u,zf au,a.fa Zt z>0){a.fa-=z;dR[a.u][a.ea].fa+=z;F z zu}fg Zc ze F 0;}qu fu(){ql(bfs()){qY(cu,0,qD cu)Yd(push(S,ZV 60)>0){}}}};Cut gy;J c6 Ze,cZ;X pr Ze;qu fw(ZX s){ll O zD P=0 zd cZ Zs x:s)O+=Zb o,P+=Zb p,c6 Zc=cZ,gy.dR Zc.clear Zi s zq>1){gy.dR Zn Zy gy.dR Ze Zy za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gy.dp(0,x,z);Yu z<0)gy.dp(x,N,-z)YZ Zb aV)zb c6 Zf==cZ)gy.dp(x,y,ZV 58 zl gy.fu zm zV a,b zK x:s)(gy.fg Zc?a:b).qh(x);zJ a zW&&!b zW){fw(a);fw(b);F zu X f=5.*P/(O+5.*P)zK x:s)pr Zc=f;}qu fV(){zV all(n);iota(all zz all zS 1);fw(all zl}qg jq(J l,J r,zC J k=r-l+1 zG k<2||k>20 Ye id Ze Ym pr[21]Ym ok[21]zZ J a[21];ZE k zN zn zp[l+i];a Za=x;id Zc=ZN i;}ZE k zN zn a Za YZ Zb aV)pr Za|=id Zf Z0 k zL zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZN i;}
Yi L=ZN k;qy ll gv=ZV 61;qT ll f[ZN 20];qT J f8[ZN 20];qT qq char cy[ZN 20];fill(f z1 f+L,gv);f Zn ze f8 Zn Zp s ze s<L-1 zd s)zb f[s]!=gv zM(s&8191)==0 Yp>qp Ye v=ok[zs s)]&~s Yd(v YY zi v);v&=v-1 zG pr Zd&~s zr J t=s|(ZN j);eL&h=V[a Zd]Zx g=f[s]+zX f8[s])*h.p zG g<f Zh){f Zh=g;f8 Zh=f8[s]+h.o;cy Zh=j zu}zb f[L-1]==gv Ye z=L-1 Yt r;i>=l;--i YY cy Z6;z^=ZN j;zp Za=a Zd;}zy}qu gE(X qp zt hf zD l zo za zk<=n Yp<qp zN hf zj hf,V[zp Za].r)Zj hf==zx jq(l,i,qp);l=i+1 zu Yv qI zm qR(zl qc bi{qN Bits=Zv;qN U=uint64_t YV Lot{U free[8]{},aH YE qr Ze,qK Ze,qU zD a3 zD qB ze qu open(){qr Zn zo za zU){qr Zh=t Z3 qK Zh=t ZD J q=t>>6;free[q]|=U(1)<<(t&63);aH|=U(1)<<q;}qK[n+1]=n;}qu put(J x){J q=x>>6;U ay=free[q]&(~U(0)<<(x&63 zA zJ ay){U qv=aH&(~U(0)<<(q+1 zA zJ qv){qU=n Z3 F;}q=qs(qv);ay=free[q];}J j=q YN(ay);free[q]^=ay&-ay YF free[q])aH^=U(1)<<q;qU zj qU,j z5 j<=a3){--qB zG j==a3)a3=qK Zd;}qr[qK Zd]=qr Zd;qK[qr Zd]=qK Zd;}J qt(J d zM d<=0)F 1 Yd(qB<d)++qB,a3=qr[a3]Yd(qB>d)--qB,a3=qK[a3];F a3+1 zu;Bits bI(Yi*ew,J k zM k<1||k>n)F{};J l=1,r=YH k;Bits ig,aV,dG;ZE k zN zn ew Za zG ig Zc||aV Zc)F{};l zj l,Zb l-i);r zQ r,Zb r-i z5 l>r)F{};ig zR x);aV|=b8 Zc;dG|=aK Zc;}aV&=~ig;dG&=~ig zG(aV&dG).any())F{};J bs Ze{},link Ze{};YR)zJ ig Za zM aV Za)l zj l,V Za.l z2 zG dG Za)r zQ r,V Za.r-k);J d=aV Za?1:V Za.r;link Za=bs Yl;bs Yl YK}zb l>r)F{};Lot p;p.open zm J m zD delta Ze{}zK b zo b zc b){
zI=bs Zm;j;j=link Zd){p.put(dG Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YF m||p.qU<h zr
#line 77 "ForwardHarbor-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YF v&&t>=l)ans zR t zl F ans zu qc hF{qy J K=20;qN U=qq;J qV Ze,qS Ze,cX Ze Ze,c9 Ze[K],db Ze[K],az Ze,c2 Ze Zx as,eT,i0;J width Z9 gj(zC z4 zJ(i&31)Yp>qp zg qf bI=bi::bI(&i,1 z5 bI.none()Ye a=1,b=n Yd(!bI Yc)++a Yd(!bI Zm)--b;qV Za=a;qS Za=b;}fill(dl,dl Y7 0);z4 V Za.l=qV Za;V Za.r=qS Za zd dl[qS Za];}zy}ll ek[K][2][1024];qi ll at(J s,J c,J j){F cX[c9[s][c]][c9[s]Zd];}qg bl(zC width YE id Ze Ym qW Ze Ym used ze fill(az,az Y7 0);fill(c2,c2 Y7 0)zK zU){zP)zb Zb l==t zt h=zi~U(used Zt h==K){width=K Z3 F Y;}width zj width,h z2;id Zc=h;used|=ZN h;zI=t;j<=Zb r zL c9 Zd ZM=x;c2[Zb r]|=ZN h;}az Zh=used;used^=c2 Zh;}zb zh>qp||!width zg ll lower=dO;YR)Z4 i zL{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ab=(aK Za Zd||V Za.r<=V Zd.l)?u:(aK Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ab;cX Za Zd zj 0,u-ab);cX Zd Za zj 0,v-ab Ys lower>B zg Yi qw=ZN width,ay=width/2,lo=ZN ay,hi=qw>>ay;J cC[K+1]Ym bm zD fY ze zV key(qw)Z0 qw zL key Zd=cC[zs j)]++zK zU){fY+=zs c2 Zh);qW Zh=bm;bm+=cC[t-fY];}zb zh>qp zg qy ll gv=ZV 61;ZP qq char>dX(bm);ZP ll>al[]={ZP ll>(qw,gv),ZP ll>(qw,gv)};zV aH[2];al Zn Zn=lower;aH Zn.qh(0)zK zU zM zh>qp Ye a=(t-1)&1,b=1-a;aH Zm Zy ll constant[K]zK h ze h<width zd h)zb az Zh>>h&1){zn c9 Zh ZM,q Zp y:Zb aV)zb V Zf.r>=t)q|=ZN id Zf;db Zh ZM=q Zx z ze z3)zb V Zd.r>=t)z+=cX Zc Zd;constant ZM=z;Z4 lo zL ek ZM Zn Zd=ek ZM Zn[j&(ZF)]+at(t,h,zi j zA
Z4 hi zL ek ZM[1]Zd=ek ZM[1][j&(ZF)]+at(t,h,ay+zi j)zl za s:aH Yc){zJ(++as&8191)Yp>qp zg ll qe=al Yc[s];al Yc[s]=gv;J ai=az Zh&~s,cU=ai&c2 Zh zG cU zM cU&(cU-1)zr ai=cU;}ql(ai){J h=zi ai);ai&=ai-1 zG db Zh ZM&~s zr J qr=(s|(ZN h))&~c2 Zh zd eT Zx v=qe+constant ZM-ek ZM Zn[s&(lo-1)]-ek ZM[1][s>>ay]zG v>B){++i0;qa;}zb v>=al Zm[qr]zr zb al Zm[qr]==gv)aH Zm.qh(qr);al Zm[qr]=v;dX[qW Zh+key[qr]]=h YX aH Zm zW zg}ad q=qo;J s Zp i=n;i;--i zt h=dX[qW Za+key[s]];Y2 Za=c9 Za ZM;s=(s|c2 Za)^(ZN h zl q.qI Zi s||q.c!=al[n&1]Zn||q.c>B Ye qB Ze zZ ZU Y2 Za YF x||x>n||qB Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ qB Zf zg qB Zc YK}qo=q;qR zm zy}qu aC(zC zJ gj(qp))F;qo=am;gE(qp z5!aj)bl(qp zl}X ba Ze;qu construct(X cE,qg iso=Y zt cnt Ze,rem Ze zZ X iO Ze Zx O Ze,P Ze Yt n ZD i ZZ--zx zn b4 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qw zm ZI s=Zb suc Zj s zq>1)sort(s zz s zS[&](Yw j){F O Za*P Zd<O Zd*P Za;})Zs y:s)zb V Zf.aV zq==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}ba Zc=iO Zc=5.*P Zc/(O Zc+5.*P Zc)+cE*(fD()-.5 z5 iso)iO Zc=dP::pr Zc+cE*(fD()-.5);rem Zc=dl Zc;}za zU zt aw=t,q ze ql(aw<n&&(q+=rem[aw])<aw-t z2++aw;X key=-1.e80;J x ze z3)zJ cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&iO Zd>key){x=j;key=iO Zd;}
#line 118 "ForwardHarbor-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bD Ze,bb Ze;J sl Ze,sr Ze;aO cR Ze;J gF Ze;YS le(J x){J v=bD Zc zG v)F v;v=Zb l YZ Zb aV)v zj v,ix Zf z2;F bD Zc=v;}YS ri(J x){J v=bb Zc zG v)F v;v=Zb r YZ Zb suc)v zQ v,ix Zf-1);F bb Zc=v;}qi qu bG(J l,J r,qg qG=Y zt*a=zp Yt l;i<=r zN zn a Za;eL&h=V Zc;ix Zc YK po Za=po[ZQ]+h.o;pp Za=pp[ZQ]+h.p;sl Za=i-h.l;sr Za=h.r-i;cR[ZQ]=E[a[ZQ]]Zc;zJ qG){za u:h.aV)bb Zk Zp u:h.suc)bD Zk ze}}cR[r]=E[a[r]][a[r+1]];}qu qG(){qY(bD,0,qD bD);qY(bb,0,qD bb);bG(1,n,qn zl qi qg shift(J b,J c,J d){zJ d)zy J*z=d>0?sr:sl;J h=abs(d);zI=b Z3 j<=c zL zb z Zd<h zg zy}qi qg jD(Y6 b,J d){zb b==a z2 F ri(zp Zm)>=d Yt b;i>a;--zx zb sr Za<d-b zg zI:V[zp Za].suc)zb ix Zd>b&&ix Zd<=d zg}zy}qi qg ea(Y6 c,J d){zb c+1==d)F le(zp Yl)<=a+1 Yt c Z3 i<=d zN zb sl Za<c-a zg zI:V[zp Za].aV)zb ix Zd>a&&ix Zd<=c zg}zy}qk cI{J a,b,c,d Zx dc;aO dx;qi qg ok()qb{zb b==c zM b-a<=d-c)F jD(a,b,d)&&shift(c,d,a-b);F ea(a,c,d)&&shift(a,b,d-c zl F jD(a,b,d)&&ea(a,c,d)&&shift(b,c,d-c-(b-a)zl qi qu g0(zt YM zG b==c){dx=E[p Yc][p[b+1]]+E[p Zm][p[d+1]]+E[p Yl][YG]-cR Yc-cR Zm-cR Yl;dc=ZT Yl-po Zm)Zl)*(pp Yl-pp Zm ZS{dx=E[p Yc][p[c+1]]+E[p Yl][p[b+1]]+E[p[c]][YG]+E[p Zm][p[d+1]]-cR Yc-cR Zm-cR[c]-cR Yl;dc=ZT Yl-po Zm)Zl)*(pp Yl-pp Zm)+ZT Yl-po[c])*(pp[c]-pp Zm)-ZT[c]-po Zm)*(pp Yl-pp[c]zl}qi qu apply(zt YM;zn b-a,y=c-b,z=d-c;
zJ y zM x<=z){qQ(gF,p+a z1 x*4);memmove(p+a z1 p+b z1 z*4);qQ(p+a+z z1 gF,x*4 ZS{qQ(gF,p+b z1 z*4);memmove(p+a+z z1 p+a z1 x*4);qQ(p+a z1 gF,z*4 zl}Yu x==z){za zk<=x ZC)swap(p[a+i],p[c+i]ZS{qQ(gF,p+a z1 x*4);qQ(gF+x,p+c z1 z*4);memmove(p+a+z z1 p+b z1 y*4);qQ(p+a z1 gF+x,z*4);qQ(p+c+z-x z1 gF,x*4 zl Yv g+=dx.g;Yv e+=dx.e;Yv c+=dc zG y&&x==z){J u=po Zm,v=pp Zm;bG(a z1 b);u=po Zm-u;v=pp Zm-v zK k=b Z3 k<=c Yf){po Zg+=u;pp Zg+=v;}bG(c z1 d);}qz bG(a z1 d zl};X aa zo J gk Ze,hu Ze Ze;qu h9(X aq){X s zD s2 YE qj ze z4 qf h Zw(J j){F E Za Zd.g-aq*zB E Za Zd.e;};J t ze z3)zb i!=j&&!b8 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r z2{zb aK Za Zd&&(aK Za&b8 Zd).any()zr hu Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hu Za,hu Za+t,[&](Z7){F h(x)>h(y zl);gk Za=t;}zb qj)aa zj 50.,sqrt(max(0.,s2/qj-(s/qj)*(s/qj)))zl YS c1(J h zt t=Z5 7 Zj t<2)F h zG t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aT(h zl YS length(){F 1+zi(Z5 0x3fff)|0x4000 zl qi qg gg(cI&u,J f1){J i=1+aT(n),x=zp Za zG f1<4){qg i2=Z5 1;J h=i2?ri(x)-i:i-le(x z5 h<1 Ye j=1+aT(c1(h Zt i2){u.a=i ZD Yg c YK u.d=i+j;}qz{u.a=i-j ZD Yg c=i ZD u.d YK}zb f1>=2&&j>1){zb i2)u.c=u.d ZD qz Yg a+1 zu Yu f1<8 zM i==n Ye j=i+1+aT(c1(n-i zA u.a=i ZD u.d=j Zj f1<6 zM Z5 1)u.c=u.b zQ i+length()-1,ZF);qz Yg c zj i,j-length()ZS{J l=length(),r=(Z5 1)?l:length Zi l+r>j-i+1 zg Yg a+l;u.c=u.d-r zu qz{J k=gk Zc YF k Ye v=hu Zc[aT(zf k,8+aT(48)))];J j=ix[v]zG i+1==j zg
J t=length Zi i+1<j zM Z5 1){u.a YK Yg c=j ZD u.d zQ n,j+t-1 ZS{u.a zj 0,i-t);Yg c YK u.d=ZF zu qz{u.a=j ZD u.d YK Yg c=(Z5 1)?zf ZQ,j+t-1):max(j,i-t zl}zy}ll iF zD h6 zD fN ze qc bo{ad bc,cW,bQ Z9 dM=Y,f7=Y,cq=Y;}X g6[65536];qu eN(X qt,X aD,qg al){zJ(aD>qt))F;X dZ=al?2.5e8:aa*.65;X fA=al?4e4:aa*.038 zK hR ze zd hR){X f=(zh-qt)/(aD-qt z5!(f<1.))qm YF al&&!bo::dM&&f>=.50){bo::bc=qo;bo::dM ZA}X T=dZ*pow(fA/dZ,f)zK k ze k<4096 Yf){cI v zd iF YF gg(v,aT(al?8:12))||!v.ok())qa zd h6;v.g0 zm zJ al&&Yv c+v.dc>B zr X e4=al?-X(v.dc):v.dx.g-max(Yv g,1000)*(zB v.dx.e+v.dc*bC)Zj e4<0&&e4<T*g6[Z5 65535]zr v.apply()zd fN;qR Zi al&&aj)F zu}alignas(64)J W Ze Ze,aM Ze;X aq;qc hK{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zx y0 Ze Ze;qu load(){za x zo x<=n;x++zt a zD b ze ll z Zp zk<=n Ya)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zj b8 Zc Za||V Za.r<=Zb l){++a;}qz zJ aK Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zQ a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yc=z Zs t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll iY(Z7){J a zj lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z5 a>b)F ZV 55 Yd(a<b zt t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z3 qz b=t;}J d=aK Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Yc+y0 Zf[a+1]-d zl}J wk Ze Ze;qu gw(){aq zj Yv g,1);J u Ze Ym v Ze zZ qT qg good Ze Ze;zP)za t ze t<gk Zc zd t)good Zc[hu Zc Zh]ZA
za x ze x zc x)ZO ze y zc y)W Zc Zf=E Zc Zf.g-lround(zB aq*E Zc Zf.e);hK::load zm za x zo x<=n;x++)zF<gk Zc YL Yr hu Zc Zd;wk Zc Zf=lround(zf aa*.47,hK::iY(x,y)*(aq*bC*.22)zA W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zP zt a Ze,t Zp y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA u Zc=a ZM zu ZO zo y zc y zt a Ze,t ze zP)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA v Zf=a ZM zu}u Zn=-accumulate(v z1 v Y7 0)/n;v Zn=-accumulate(u z1 u Y7 0)/n zK x ze x zc x)ZO ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cE[8192];qi X jitter(){uint32_t u=eb(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cE Zd;}Zu cK,ej,imps,aA;J eh[11]Ze,f3=760,fz=97,i6 zo

qu ff(){za h ze h<=10 zd h)zP)eh ZM Zc=h==10?n:zf n,2+J(f3*(.22+h*.17)/x)zl J dS=1,fO=645,aG zD eP=5;X eQ=.16,gQ=.395 Zx eO zD eR zD eS ze qk Arm{J floor Ze,qr Ze,hs Ze,ok Ze;}fP,gR;qc bY{J dE=7,qP=99,capacity=3;X bS=.85,cT=.10,dB=0.,bf=.95 Zx e6,fn,ja,iZ,gb YV hG{J qj zD x[3],y[3];J cu(J j=0)qb{F j>=qj?-1:ix[x Zd];}J dw(J j=0)qb{F j>=qj?0:max(0,-W[x Zd][y Zd]zl X hd()qb{qf v Zw(J zx F qX(dw(i)-cT Yz,0.,bf Yz zl;F bS*v(0 zl qg apply(qb cI&q,J&p zt*a=zp;J r[7],m zD qK=ZD qf key Zw(J j){F aM[a Zd];};ZE qj ZC zt z=ix[x Za]zG a[z+1]==y Za){++ja;r[m++]=z zG qK<0)qK=z;}qz++iZ;}qg aP=qK>=0&&key(qK)+dB Yz<zf 0,key(p Zt aP){++fn;p=qK;}r[m++]=Y2;r[m++]=q.d;r[m++]=Y2+q.d-q.b zG q.b!=q.c)r[m++]=Y2+q.d-q.c;qj ze ZE m zN J z=r Za,v=key(z z5 z==p||v>=-cT Yz zr J j=qj zG j==capacity&&aM[x[ZF]]<=v zr zb j==capacity)--j;qz++qj Yd(j&&aM[x[ZF]]>v){x Zd=x[ZF];y Zd=y[ZF];--j;}x Zd=a Z6;y Zd=a[z+1]zd e6;}F aP zu;}qc ac{qy J S=ZN 23;J a2,il[2]={51,51},bx[2];X hm[2]={.30,.08};YS code(J x){F(S/2-x)>>23;}YS jy(J zx F i!=a2;}YS h8(J&a,J&b,J&c,J&d,J m zt r=code(m),az=jy(r z5!bx[az])F-1 Zj m==a)a+=r*S;Yu m==b)b+=r*S;Yu m==c)c+=r*S;qz d+=r*S;F az;}qk hE{J*where,qC;}YV hB{hE a[512];J used ze qu c6(J&x,J d){a[used++]={&x,x};x+=d;}qu iI(J b=0){ql(used>b){qf[p,v]=a[--used];*p=v zu qu dG(J&x zM x<-S/2 zt r=code(x),k=jy(r);c6(x,r*S);c6(bx Zg,-1 zl}};}qk eM{J f[3],g[3],g9;X bB=0.,bA=0.,d5,au Z9 ar;qu cV(qb YT hG&wait,qg ju,J k=0){
g9=wait.qj;ZE 3 zN f Za=wait.cu(i);g Za zQ 250000,wait.dw(i)zl ar=(YT dE&2)&&(YT qP<0?g9||k<-1-YT qP:k<YT qP);bA=ju?YT bS:0.;d5=YT cT Yz;au=YT bf Yz;bB=beta*max(g Zn+bA*qX(g[1]-d5,0.,au),bA*au)+.01;}qi X dp(Y6 b,J c,J d,Z7,J z,J t=0 zt qK[2]Ym s ze ZE g9&&s<2 zN J h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qK[s++]=g Za;}J j zQ x,y),k zQ z,t),l zj j,k),m zQ max(x,y),max(z,t zA J jG=qX(-zf j,k),0,250000),ju=qX(-zf l,m),0,250000);J p zj{ju,zf qK Zn,jG),qK[1]});F beta*(max(0,qK Zn-jG)+bA*qX(p-d5,0.,au)zl J af;X beta,eF,dW;X ao,qH;cI qO,bp;J qr,aE;qi qu c8(X h,Y6 b,J c,J d,J nx){zb h>ao){qH=ao;bp=qO;aE=qr;ao=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qr=nx;}qz{qH=h;bp.a=a;bp.b=b;bp.c=c;bp.d=d;aE=nx zu YO be(Y6 b,J d){++aA;J YM;zn W[p Yc][p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yl][YG];J qL zQ x,zf y,z)),aB=-1 zG qL ZK){J jv ze aB=zY h8(x,y,z,jv,qL);qL zQ x,zf y,z Zt aB<0||qL ZK)F;}ll dc=ZT Yl-po Zm)Zl)*(pp Yl-pp Zm z5 Yv c+dc>B)F;X h=x+y+z-aM[p Yc]-aM[p Zm]-aM[p Yl]-YP)-dW*dc+Y5 Zi aB>=0)h-=zY hm[aB]Yz zG ar&&h>qH-bB)h+=dp(a,b,b,d,x,y,z)Zj h>qH)c8(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b zl YO e5(Yw j){++aA;J YM;zn W[p[ZQ]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[ZF]][p Za],t=W[p Za][p[j+1]];J qL zQ zf x,y),zf z,t)),aB=-1 zG qL ZK){aB=zY h8(x,y,z,t,qL);qL zQ zf x,y),zf z,t Zt aB<0||qL ZK)F;}
ll dc=ZT Zd-po Za)*(pp Za-pp[ZQ])-ZT Za-po[ZQ])*(pp Zd-pp Za)+ZT Zd-po[ZF])*(pp[ZF]-pp Za)-ZT[ZF]-po Za)*(pp Zd-pp[ZF]z5 Yv c+dc>B)F;X h=x+y+z+t-aM[p[ZQ]]-aM[p Za]-aM[p[ZF]]-aM[p Zd]-YP)-dW*dc+Y5 Zi aB>=0)h-=zY hm[aB]Yz zG ar&&h>qH-bB)h+=dp(ZQ,i,ZF,j,x,y,z,t)Zj h>qH)c8(h,ZQ,i,ZF,j,qL==x?ZQ:qL==y?i:qL==z?ZF:j zl template<J bR>YS gu(Arm&f,Yi*aw,J iD){qb zn YI af:n-af,qJ=n-x;J YM;J ip Ze,eV Ze,cG Ze,in Ze;J gG=n,g2=n,hs=n Zs t zo t<=qJ zd t zt i=x+t,j=YI i:YH i;J a=YI i:n-i,b=af;J jp=YI W[p Zm][YG]:W[p Yc][p[b+1]];J bs=YI W[p Yc][p[b+1]]:W[p Zm][YG];f.ok Zh=jp-(aM[p Yc]/2)>=iD;in Zh=bs-(aM[p Yc]/2)>=iD;J qV=YI sl Zd:sr Zd,qS=YI sr Zd:sl Zd;ip Zh=gG zQ gG,qS);f.floor Zh=g2 zQ g2,qV);J z=qV YZ(YI V[p Zd].aV:V[p Zd].suc)){J s=(YI ix Zf:YH ix Zf)-x zG s>0)z zQ z,s-1);Yu bR<0)hs zQ hs,-s zl eV Zh=z Zj bR<0)f.hs Zh zQ hs,g2 zl J b4 zD bK=qJ z1 qr=qJ z1 qj YE cf Ze zK t=qJ;t>=1;--t){f.qr Zh=qr zG f.ok Zh)qr=t;cf Zh=bK zG in Zh)bK=t;}f.qr Zn=qr zK t=qJ ZD t>=1;--t){zb eV[t+1]<t)cG[b4++]=t Z3 ql(b4&&eV[cG[b4-1]]>=t)--b4;J qp zQ t+zf ip Zh,aw Zh),b4?cG[b4-1]-1:qJ);qj+=qp-t zG f.ok Zh){zb bR>0)za u=t Z3 u YD u)YC=t Z3 u YD u)be<qn>(af-u,af-t,af ZS{zb bR>0)za u=cf Zh;u<=qp;u=cf Zk)YC=cf Zh;u<=qp;u=cf Zk)be<qn>(af-u,af-t,af zl}F qj;}qi qu e9(Yi*aw zt iD=J(-aa*(eQ+fD()*(gQ-eQ)zA
++eO Zx qC=aA;J qj=gu<1>(fP,aw,iD);qj+=gu<-1>(gR,aw,iD);J au=n-af Zs t zo t<=af zd t){Yj gR.hs Zh)Yd(au&&fP.floor[au]<t)--au YF au zT J qp zQ aw Zh,au);qj+=qp zG gR.ok Zh){za u zo u YD u)be<Y>(af-t,af,af+u ZS za u=fP.qr Zn;u<=qp;u=fP.qr Zk)be<Y>(af-t,af,af+u zl aG=(aG*15+qj)/16;eR+=aA-qC;eS+=qj;}qu scan(){qH=ao=-1e100;Yi*aw=eh[aT(1000)<i6?10:aT(10)];qb zn af;J YM zG aT(100)<fz){za i zj 1,x);i<=zf x z1 n)ZC zt l=le(p Za),r=ri(p Za);zI=l;j<=r zL{zb j<ZQ zM ri(p Zd)<i zr e5<qn>(j,i Ys j>i+1 zM le(p Zd)>i zr e5<Y>(i,j zl}}}zb dS==2||(dS&&aG>=fO&&aT(100)>=eP)){e9(aw);F;}ll cy=aA;J au=n Zs b=x Z3 b<n zd b){Yj sr Zm z5!au zT J qp zQ b+zf au,aw[b-x]),n)Zj le(p[b+1])>x+1 zr be<Y>(x,b,b z2 zK d=b+2;d YD d zM sl Yl<b-x zT qg bad=Y;zI:V[p Yl].aV)zb ix Zd>x&&ix Zd<=b){bad ZA qm;}zb bad zT be<Y>(x,b,d zl}au=n Zs b=x ZD b>0;--b){Yj sl[b+1]z5!au zT J beg zj b-zf au,aw[x-b]),0 z5 ri(p Zm)<x zr be<qn>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a+1]<x-b zT qg bad=Y;zI:V[YG].suc)zb ix Zd>b&&ix Zd<=x){bad ZA qm;}zb bad zT be<qn>(a,b,x zl}au=n Zs a=x ZD a ZZ--a){Yj sr[a+1]);zI:V[YG].suc)zb ix Zd>x)Yj ix Zd-x-1 z5!au zT J qp zQ n,x+zf au,aw[x-a]zA za d=x Z3 d YD d zM sl Yl<x-a zT be<Y>(a,x,d zl}aG=(15*aG+J(aA-cy))/16 zu;J cs=36,ey=9,di=6 Zx es zD er zD du YE bu=3,dK=100 Zx iq,io,hg,rok;template<J D>qg bz(eM&f,qb cI*aC=nullptr){qb zn Z8 f.af:n-f.af;J YM;
qf az=[](J zx F Z8 i:YH i;}Z2 node Zw(J zx F p[az(i)];}Z2 aq Zw(Yw j){F Z8 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Z2 rm=[](J zx F Z8 sr Za:sl[YH i];}Z2 lm=[](J zx F Z8 sl Za:sr[YH i];}YV hC{J a,c,v,w;X key;};hC dA[10];J qj ze qf b4 Zw(Y6 c){zJ rm(a z2)F Zj Z8 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=aq(a,c),w=aq(c,a z5 aC zt qL zQ v,w)Zj qL>=-zY S/2||zY code(qL)!=zY a2||!zY bx Zn)F;qL==v?v+=zY a2*zY S:w+=zY a2*zY S zG zf v,w)ZK)F;dA[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZK)F;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y5 Zi qj==di&&key<=dA[qj-1].key)F;J dY=qj<di?qj++:qj ZD ql(dY&&dA[dY-1].key<key){dA[dY]=dA[dY-1];--dY;}dA[dY]={a,c,v,w,key};}zG aC){++iq;J h[]={aC->a,aC->a+aC->d-aC->b,aC->d}Z0 3 zL za k=j Z3 k<3 Yf){J a=Z8 h Zd:n-h Zg,c=Z8 h Zg:n-h Zd zG(bu==3||x==a||x==c)&&c>=a+2&&c<n)b4(a,c zl}Yu x<n){za c=x+2;c<n zd c)b4(x,c)zK a ze a<x-1 zd a)b4(a,x zl J ml Ze,mr Ze Z9 fF=Y zK u ze u<qj zd u){++er Z2[a,c,v,w,ignore]=dA Zk;J je=c-a,ho=a,hi=c zK d=c Z3 d<=zf n,c+cs)zd d){zb lm(d)<je zT qg bad=Y zG d>c z2 ZO:(Z8 V[node(d)].aV:V[node(d)].suc)){J t=az(ix Zf z5 t>a&&t<=c){bad ZA qm YX bad zT hi=d;}zb hi==c zr ml[c]=mr[c]=n Zs i=c ZD i>a;--zx ml Za zQ ml[i+1],lm(i+1 zA mr Za zQ mr[i+1],rm(i z2 zl J dz=n;J ox=Z8 po[c]-po Yc:po[n-a]-po[n-c];J px=Z8 pp[c]-pp Yc:pp[n-a]-pp[n-c]Zs b=a Z3 b<=zf c-1,a+cs)zd b){dz zQ dz,rm(b zA zJ dz zT
ZO:(Z8 V[node(b)].suc:V[node(b)].aV)zt t=az(ix Zf z5 t<=c)ho zj ho,t Ys ho>b zr J qp zQ{hi,b+dz,b+je+mr Zm})zK d zj c z1 b+je-ml Zm);d YD d zM b==a+1&&d==c+1 zr++du;hg+=aC!=nullptr;J oy=Z8 po Yl-po Zm:po[n-b]-po[n-d];J py=Z8 pp Yl-pp Zm:pp[n-b]-pp[n-d]Zx dc=D*(zX px)*oy-zX ox)*py z5 Yv c+dc>B zr J m=aq(b,d),t=aq(d,b);J qL zQ zf v,w),zf m,t Zt qL ZK zr X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dW*dc-f.beta*max(-250000,zf qL,0))+f.Y5 Zi aC){++rok;z-=zY hm Zn Yz;}zb f.ar&&z>f.ao-f.bB)z+=Z8 f.dp(a,b,c,d,v,w,m,t):f.dp(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ao){f.bp=f.qO;f.aE=f.qr;f.qH=f.ao;f.ao=z;fF=qn Zj D>0){Y4 a=a;Y4 b=b;Y4 c=c;Y4 d=d;}qz{Y4 a=n-d;Y4 b=n-c;Y4 c=n-b;Y4 d=n-a;}J where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qr=Z8 where:n-where zu}}zb aC&&fF)++io;F fF;}qc aX{X out Ze,in Ze,err ze ll gd zD eD ze qk iS{J x,y,w;X qe;};iS fi[128];J qj zD h1=2100,qJ YE d8 Ze Ze,jz zo X hx=.039,aI=.1,dw=.25,gC=.03;qu init(){YB)qQ(d8 Za,W Za,qD W Za zl qu sample(J k,X qe){zn zp Zg,y=zp[k+1];fi[qj++]={x,y,d8 Zc Zf,qe};}qu cO(qg eH){X bq=fi[qj-1].qe Yt qj ZD i ZZ--zx qf[x,y,w,qe]=fi Za zG i+1<qj||!eH){X gap=(bq-qe)*aq;X c3=(-w+out Zc+in Zf z5 c3>aI Yz){X e=qX(gap-c3,-aa,aa)zd gd;err+=abs(e);out Zc=qX((1.-hx*gC)*out Zc+hx*e,-dw Yz,dw Yz);in Zf=qX((1.-hx*gC)*in Zf+hx*e,-dw Yz,dw Yz zl}bq zj bq,qe zl qj ze}qu sync(zM ej-qJ<h1)F zd eD;qJ=ej;J x Ze,y Ze;YB)x Za=J(out Za),y Za=J(in Za);
YB)zF zc j)W Za Zd=d8 Za Zd-x Za-y Zd;J YM;YB)aM[p Za]=W[p Za][p[i+1]]zu qc dn{qy J gL=4096,hH=gL*4,gN=8192;qN U=uint64_t YV bN{U a[8]{};qu set(J zx a[i>>6]|=U(1)<<(i&63 zl qu gZ(J zx a[i>>6]&=~(U(1)<<(i&63)zl qg ci(J i)qb{F(a[i>>6]>>(i&63))&1;}qg aR(qb bN&b)qb{U v ze zF<8 zL v|=a Zd&b.a Zd;F v!=0 zu YV aW{bN an,aN;U aV[16],qM;J d,bs,fI Z9 dq;}YV eK{ll dc;X val;float qB;J qK,h3,k,qr;};aW GA[gL],GB[gL];eK ck[hH],aH[gL];J cD Ze[gL],az[gN],bk,a5;bN bh Ze,qF Ze,hY Ze,ca Ze;J gf Ze Ze,cnt Ze;U bW Ze,op Ze,table[64][256];X w Ze Ze,hQ Ze,cS,gV,g3=-1.25,fc=-.22,gamma=-.11,ik=-.016 Z9 ea;J bv=7,fv ze X a6 zD f0=89;X used=0.,jc=.862;J cx=640,cl=120,aw=12,fm zo YS rk(J x){F ea&&x?YH x:x;}ll hn zD g4 zD iv zD gh zD et zD hp ze X bL,br;ad aS;J hq Ze,gB Ze,ii Ze,ge Ze Z9 dk=Y;X cp=.285,shift=0.,gT Ze;qu aE(){shift=0. Zs zU){zn aS.a[rk(t)],k=rk(ix Zc);hq Zh=k;gB Zg=t;ii Zg=hq[t-1];ge[hq[t-1]]=k;}ge[hq[n]]ze zE zc zx X v zj cS,w Za[ge Za]);gT Za=v;shift+=cp*(v-hQ Za zl}qi X dv(J k,qb bN&r){zn ge Zg;X a=k==n||r.ci(k z2?hQ Zg:cS;X b=!x||r.ci(x)?gT Zg:cS;F a+cp*(b-a zl YS gs(qb aW&z,J t,J k){F z.fI+z YW.ci(hq Zh)-(gB Zg<=t zl qu cV(zt YM;aW&bH=GA Zn;bH zZ bH.dq ZA bH.bs ze aH Zn={0,0.,0.f,0,0,0,-1};a5 zo X q=zB max(Yv g,1);gV zj Yv g,1)*bC;cS=0.;U x=1399123439;zE zc zx qF Za zZ hY Za zZ bh Za zZ ca Za zZ cnt Za YE u=p[rk(i)];op Za=ea?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bW Za=x;zF zc j){
J v=p[rk(j)];J r=ea?E[v]Zk.e:E Zk[v].e;w Za Zd=(ea?W[v]Zk:W Zk[v])+lround(zB aq*r)-q*r Zj w Za Zd>=aa*g3||j==i z2 ca Za zR j zl hQ Za=w Za[i==n?0:i+1];cS+=hQ Za;}cS=cS/(n z2+fc Yz;aE zm YR zt u=p[rk(i)];qb eL&h=V Zk;hY[ea?YH h.l:h.r]zR i);qF[max(ea?YH h.r:h.l,i-cl)]zR i);Zq db=ea?h.suc:h.aV Zj db zW)bH.aN zR i)zK v:db){J j=rk(ix[v]z5!bh Za.ci(j)){bh Za zR j);gf Zd[cnt Zd++]=i zu bH YW zR i);bH.qM^=bW Za;}aH Zn.val=shift-dv(0,bH YW)zK t=2;t zc t)za q ze q<8 zd q)qF Zh.a[q]|=qF[t-1].a[q];U bm ze z3){zJ(j&31))bH.aV[j/32]=bm;bm+=op Zd;}Zz);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl}qi U qC(qb aW&g,J k zt i=k>>5,b=i*4;qq r=qq(g YW.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aV Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gM{X cp=.41,au=1.25;float bq Ze Ze;qu init(){ZU zp[rk(i)],r=ea?YH Zb l:Zb r Zx ab Zp t=n;t>=i;--t zM t<r&&!bh[t+1].ci(i)){ab+=zX J(op Za))*J(op[t+1]>>32)-zX J(op Za>>32))*J(op[t+1]);ab zj ab,0LL ZS ab ze bq Zh Za=float(cp*zf au Yz,gV*ab)zl}}qi X fx(qb aW&g,J t,J first){zb first>t)F 0.;X q=0. Yt first>>6;i<=(t>>6)zN U ay=g YW.a Za zG i==t>>6)ay&=~U(0)>>(63-(t&63 zA ql(ay){q+=bq Zh[64*i+qs(ay)];ay&=ay-1 zu F q zu qi float iG(){zb bk<=cx)F-1e30f;qE(ck,ck+cx,ck+bk,[](qb eK&a,qb eK&b){F a.qB>b.qB;});bk=cx;F ck[cx].qB;}qg optimize(zC X a7=ae;cV zm gM::init zm aW*ar=GA,*qr=GB Zs zU zM zO bk ze float dm=-1e30f zK g ze g<a5 zd g){
zJ(g&255)&&zO aW&z=ar[g]zd iv;J f zD ak ze ZE 8 zN U ay=z YW.a Za YF f&&ay)f=i YN(ay);U d=ay&hY Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZD qm;}ak=i YN(d zl}zb ak<0 zr zb t-f>cl zM ak&&ak!=f zr ak=f;}X i4=gM::fx(z,t,f);J d=z.d+z YW.ci(t)Z2 dp Zw(J k){++hn;J nd=d-(k<=t),bd=gs(z,t,k z5 zf nd,bd)>aw)F;U a=qC(z,k)Zx e4=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32);X val=-1e100;J jm=-1 Zs h=z.bs;h ZZ h=aH ZM.qr){++g4;X r=aH ZM.val+w[aH ZM.k]Zg zG r>val)val=r,jm=h;}val-=gV*e4 zG z YW.ci(Y3))val+=(1.-cp)*(cS-hQ[Y3]);J b=ii Zg zG z YW.ci(b))val+=cp*(cS-gT Zm z5 t==n)val+=w Zg Zn-dv(k,z YW);X jC=dk?nd+cp*(bd-nd):X(zf nd,bd zA float ba=val+i4-(k<=t?gM::bq Zh Zg:0.f)+aa*jC*(gamma+ik*jC)Zj fm&&((k==t&&z.dq)||(k==hq Zh&&!z.fI)))ba=1e30f zG ba<dm)F;ck[bk++]={aH[jm].dc+e4,val,ba,jm,g,k,nd}zG bk==hH)dm=iG(zl zG ak){zb z.aN.ci(ak)&&qF Zh.ci(ak))dp(ak ZS{ZE 8 zN U ay=z.aN.a Za&qF Zh.a Za YF ay zr zb g3>-9.){U iX Zp h=z.bs;h ZZ h=aH ZM.qr)iX|=ca[aH ZM.k].a Za zG i==f/64)iX|=U(1)<<(f&63);ay&=iX;}ql(ay zt k=i YN(ay);ay&=ay ZD dp(k zl}}}zJ bk zg iG zm gh+=bk Zj t==n zT qY(az,0,qD az);a5 Zp h ze h<bk zd h){qf u=ck ZM;J k=u.k;cD Zh ZM=(u.qK<<9)+k;qb aW&z=ar[u.h3];bN r=z YW;r.gZ(k);U qM=z.qM^bW Zg;J dY=qM&(gN-1)Yd(az[dY]){ZI a7=qr[az[dY]-1]Zj a7.qM==qM&&!memcmp(&a7 YW,&r,qD r)zT dY=(dY z2&(gN-1 zl zJ az[dY]){aW&y=qr[a5];az[dY]=++a5;y=z;y.qM=qM;y YW=r;y.fI=gs(z,t,k);y.d=u.qr;y.bs=ZD y.dq=!y.d;y.aN.gZ(k);ZE cnt Zg zN
J v=gf Zg Za YF r.aR(bh[v]))y.aN zR v zl za i=(k>>5)Z3 i<=n/32 ZC)y.aV Za-=op Zg;}aW&y=qr[az[dY]-1];u.qr=y.bs;y.bs=h;u.val-=dv(k,r);aH ZM=u;}swap(ar,qr zl++et;bL=-1e90;J at=ZD ZE bk ZC)zb ck Za.val>bL&&Yv c+ck Za.dc<=B)bL=ck Za.val,at=i zG at<0 zg ad cH=qo;cH.a[rk(n)]=zp[rk(ck[at].k)]Zs i=n-1,h=ck[at].qK;i;--i zt z=cD Za ZM;cH.a[rk(i)]=zp[rk(z&511)];h=z>>9;}cH.qI Zi cH zv>ae+1e-14){++hp;ab=cH;ae=cH Z1 br YQ(Q+100000*(n-1)zl zy}qg cm=Y;qu fQ(X ag){zJ cm&&ag>=.25){aS=ab;cm=qn zu qu final(zC X qx=zh Zj qx+.004>=qp)F;ZH a6=0. YF cm)aS=qo;ZU zp Za;a6+=zf i-le(x),120)+zf ri(x)-i,120 zl a6*=.5/n zG a6>f0)F;X aD=qx+(qp-qx)*(a6>53?.55:.92);X g1=sqrt(480./n)*qX(sqrt((aD-qx)/.49),.25,1.1);J qW=qX(J(cx*g1),64,1800),dD ze X ex=0.;ZE bv zN X a=zh,qV=aD-a Zj qV<.004||dD>=3 zT ea=(i+fv)&1;ZH dk=i>=3;cx=qW zG i>=2){cx=qX(J(qW*(.72+fD()*.93)),64,2048);cl=43+aT(137);g3=-.95-.55*fD zm gamma=-.038-.14*fD zm fc=-.095-.215*fD zm ik=-.004-.018*fD(Ys ex>0 zM qV<ex*74 zT cx zQ cx,J(zf 3000.,qV*.82/ex))zl X c6=ae YF optimize(aD)zT X ei=(zh-a)/cx;ex=ex?.4*ex+.6*ei:ei zG ae>c6+1e-14)dD ze qz++dD;}used+=zh-qx zu qc hM{X qe Ze,hr;X hS(J t){F qX(.83*qe Zh,-.65 Yz,.65 Yz zl qu jg(J t,X qr){X y zj 0.,qr)-max(0,-W[zp Zh][zp[t+1]]);X a=qX(y,-2. Yz,2. Yz);hr+=.0017*(a-hr);qe Zh+=.116*(a-hr-qe Zh zl}qc av{J dE=1,f2=5;X dB=.09,h2=.35,gm=.14,hj=.69 Zx f5,gc,fF,ev YV fL{cI a8,other;J bt,qW,qj;X aB,fI Z9 bM;
qu reverse(zY hB&ds){ds.iI(qW);J a=a8.a,b=a8.b,c=a8.c,d=a8.d;cI m{a,a+d-c,a+d-b,d,0,{}};m.g0 zm m.apply zm za i:{a,b,c,d})aM[zp Za]=W[zp Za][YA];--YU qj zu;}J eu=7;X h4=.275,i9=.067,iK=.94;X i8=.47,jr=.59,eE=.024,iZ=.32;X fW=1.,jj=.50,iJ=1.012,ep=2.3,ei=.8;J i3=9,hX=43,fX=40,gl=3;qc eI{qy J K=4;J aY Ze,aI Ze,aJ,hv Ze,target Ze Ze,bP Ze;J q,cA[K]Ze,qw[K]Z9 cJ(J zx ZL<bP Za Yf YY target Za Zg zG aI Zd==aJ zr zJ aY Zd){aY Zd YK F qn zu ZL<bP Za Yf YY target Za Zg zG aI Zd==aJ zr aI Zd=aJ zG cJ(aY Zd)){aY Zd YK F qn zu F Y;}qg gr(qg){z4 aY Za=hv Za=bP Za ze zI=i Z3 j zc j){zn zp Za,y=zp Zd zG aK Zc Zf||Zb r<=V Zf.l)target Za[bP Za++]=j zu za i=n;i;--zx++aJ;cJ(i zl q ze YR)zb aY Za)hv[aY Za]YK qz++q Zj q>K||q<2 zg q ze YR)zJ aY Za){qw[q]ze zI YK j;j=hv Zd)cA[q][++qw[q]]=zp Zd zd q;}F qn zu qc hJ{qN fK=qq char;qy X fh=-1e90;qy J au=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fJ[4][4]Ze,qt[4]Ze,cO[4]Ze,beg Ze,L Ze,H Ze;J jA Ze Ze,b4 Ze Ze,aJ Ze Ze,fp Ze,qV[4][4]Ze,qS[4][4]Ze YV jw{J r zD m zD c ze unique_ptr<X[]>eX;unique_ptr<J[]>eo;unique_ptr<fK[]>trace;qu reserve(Y6 b,J t){zb r<a)eX.qG(),eX.qG(new X[r=a]z5 m<b)eo.qG(),eo.qG(new J[m=b])Zj c<t)trace.qG(),trace.qG(new fK[c=t]zl}dT;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hz,as,ir,used;qi X c4(Yw k,J y){F co*(zX O Za[d Za]-O Za Zg)*V Zf.p-zX P Za[d Za]-P Za Zg)*V Zf.o zl qu iw(J d9 zt id[]={0,1,2,3};
ZE eI::q ZC)zF<i zL zb eI::qw[id Za]>eI::qw[id Zd])swap(id Za,id Zd);ZE 4 zN d Za=i<eI::q?eI::qw[id Za]:0 zK u zo u<=d Za zd u){J y=x Za Zk=eI::cA[id Za]Zk;ch Zf YK r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZE 4 zN za u zo u<=d Za zd u Yr x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]z2 Z0 4 zL fJ Za Zd Zk=fJ Za Zd[u-1]zK p:V Zf.aV)fJ Za[ch[p]]Zk zj fJ Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zK u=d Za;u;--u)hi Za[u-1]zQ V[x Za Zk].r,hi Za Zk)ZD}J m ze z4 J y=zp Za;fp Zf=i zG ch Zf)beg[++m]YK}beg[m+1]=n Z3 Z4 4 zd j zt k Zp u ze u<=d Zd zd u){zb u>d9)lo Zd Zk zj lo Zd Zk,fp[x Zd[u-d9]]z5 u+d9<d Zd)hi Zd Zk zQ hi Zd Zk,fp[x Zd[u+d9+1]]-1)Yd(k<d Zn&&fJ Zn Zd[k+1]<=u)++k;qt Zd Zk=fJ Zd Zn Zk;cO Zd Zk=k zu za zk<4 ZC)Z4 4 zL zb i!=j zt a zD b Zp u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Yc<lo Za Zk||a<fJ Za Zd Zk))++a Yd(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&fJ Zd Za[b+1]<=u)++b;qV Za Zd Zk=a;qS Za Zd Zk=b zu J l zD h ze zE<=m zN ql(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Yd(l<d Zn&&hi Zn[l]-l<i)++l;L Za zj l,beg[max(0,i-d9)]-i);H Za zQ h,beg[zf m,i+d9)+1]-1-i zl X g zj 1,Yv g);co=g*bC Z2 al Zw(J u,J v){F E Zk[v].g-zB g*E Zk[v].e;}Zs v zo v zc v){X qW=al(x[ch[v]][r[v]-1],v)zK u ze u zc u)w Zk[v]=al(u,v)-qW;}za u ze u zc u)ZL<=d Zn Yf){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=c4(0,k,u zl}qN D2[[gnu::vector_size(16)]]=X;qN I2[[gnu::vector_size(16)]]=Zu;qi D2 load(qb X*p){D2 v;qQ(&v,p,16);F v;}
qi I2 ga(qb ll*p){I2 v;qQ(&v,p,16);F v;}qi qu store(qu*p,Zq v){qQ(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bl(J d9,ad&out,zC as=ir=used=hz ze zJ eI::gr(Y)||eI::q>4){hz=2;F fh;}iw(d9);J K=d Zn z1 A=d[1]z1 B=d[2]z1 C=d[3]z1 sz=B*C*K;dT.reserve(4*sz,A*B*C,zf au,A*sz zA X*eX=dT.eX.get zm J*eo=dT.eo.get zm fK*trace=dT.trace.get zm qY(aJ,-1,qD aJ);J v[4]Ym dh[]={0,0,C,1}zK&u=v[1];u<A zd u)za v2=qV[1][2]Zk;v2<=qS[1][2]Zk zd v2){v[2]=v2 Zs v3 zj qV[1][3]Zk,qV[2][3][v2]),e zQ qS[1][3]Zk,qS[2][3][v2]);v3<=e zd v3){zJ(ir++&1023)Yp>=qp){hz zo F fh;}v[3]=v3;J h=u+v2+v3;J l=L ZM,p=H ZM,id=v2*C+v3 Zs zk<4 ZC YY v Za;l zj l,max(qt Za Zd,lo Za Zd-h zA p zQ p,zf cO Za Zd,hi Za Zd-h)Ys l>p zr zb as+p-l+1>au){hz=3;F fh;}eo[u*B*C+id]=as-l;fK*ic=trace+as;as+=p-l+1 Zx hy Ze;qY(hy+l,0,(p-l z2*qD(ll zA X*gt=eX+id*K;J qJ[]={0,x[1]Zk,x[2][v2],x[3][v3]}zK zk<4 zN X*bZ=gt+i*sz YF v Za){fill(Yx z5!h)bZ Zn ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aJ Zd Zg!=u-(i==1)){fill(Yx);qa;}J ll zj l,jA Zd Zg),rr zQ p,b4 Zd Zg)Zj ll>rr){fill(Yx);qa;}fill(bZ+l,bZ+ll,fh);fill(bZ+rr z1 bZ+p z1 fh);J y=qJ Za;X f Zp c zo c<i zd c)f+=c4(c,v[c],y);X d1=i==1?0:w[qJ[1]]Zf,d2=i==2?0:w[qJ[2]]Zf,d3=i==3?0:w[qJ[3]]Zf;X*gD=gt-dh Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gD+k)+load(a Zf+k),e1=load(gD+sz+k)+d1,e2=load(gD+2*sz+k)+d2,e3=load(gD+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bZ+k,e+load(z Zf+k)+f);store(hy+k,ga(hy+k)|(t<<(i*2))zl za k=k0;k<=rr Yf){X e0=gD Zg+a Zf Zg,e1=gD[sz+k]+d1,e2=gD[2*sz+k]+d2,e3=gD[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=Yo|((e1>e0)&(p1<=p0 zA bZ Zg zj p0,p1)+z Zf Zg+f;hy Zg|=t<<(i*2 zl}gt[l]=h?fh:0.;ic Zn=hy[l]zK k=l Z3 k<=p Yf){X e0=gt[Y3],e1=gt[sz+Y3]+b[qJ[1]]Zg,e2=gt[2*sz+Y3]+b[qJ[2]]Zg,e3=gt[3*sz+Y3]+b[qJ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ic[k-l]=hy Zg|Yo|((e1>e0)&(p1<=p0 zA gt Zg zj p0,p1 zl++used;aJ[v2][v3]=u;jA[v2][v3]=l;b4[v2][v3]=p zu X ab=fh;J h=ZD ZE 4 ZC)zb eX[(i z2*sz-1]>ab)ab=eX[(i z2*sz-1],h=i zG h<0){hz=4;F fh;}ZE 4 ZC)v Za=d Za;out=qo zK t=n;t;--t zt where=eo[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 474 "ForwardHarbor-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yv g),ji=ZJ g-Yv g-co*(ZJ c-Yv c)-g*zB(ZJ e-Yv e);F ji zu qc hJ{J cl=8,dF,hp,all;X dg,ed Z9 iz(zt cG[4],c ze ZU ab.a Za,j ze for(;j<c zd j zt z=cG Zd zG aK Z6 Zc||V Z6.r<=Zb l zT}zb j==c zM c==4 zg cG[c++]=x zu zy}qu fu(zC X qt=zh zG qt+.01>=qp||!iz())F;qo=ab;zJ eI::gr(Y))F;J as zo ZE eI::q ZC)as*=eI::qw Za Z3 J d9=as<(Y0)*25.e6?n:zf n,cl);J dD ze ZE 20&&dD<2 Yp+.005<qp zN ad out;X br=bl(d9,out,qp-.003 z5 hz)qm zd dF;all+=d9==n Zj br>1.e-8&&ZJ c<=B&&out zv>ae Zo){X a7=ae;qo=out;qR()zd hp;dD ze ed YQ(Q+100000.*(n-1)ZS{zb d9==n zT d9 zQ n,d9*2)zd dD zu dg=zh-qt zu qc bT{qN Bits=Zv;X qe(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bC-zB r;}qg fE(ad&p){Bits used;ZU p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(b8 Zc&~used).any()zg used zR x zl F p.c<=B;}}qc b5{qy J M=10,T=ZN M YV iT{J a,b,o,p,qt,l,r;}YV bX{ll c;J g,r,cy;}YV hO{J cy,v;}YV hD{J m zD L[M],R[M],bh[M],dj[M];iT q[M];aO br[M][M]Zx a4,el[M][M];J de,df,i5[M+1]Zx O[T],P[T],ce[T],hP;J b2[M],qv[M+1];};J hh,cc,fZ,iE,cN,fF,hU;X aB,da Z9 iy(hD&d,Yq ZX aU,J qP){Yi m=d.m=aU.qw Zi m<2||m>M Ye a9 Ze,qB Ze,fl Ze Ym d7 Ze zZ fill(a9,a9+N,-1);ZE m zN J t=aU Za zG t<1||t+qP-1>n||(i&&aU[ZQ]+qP>t)zg zn ZR Zh,y=ZR[t+qP-1];a9 Zc=a9 Zf YK d.q Za={x,y,Zb o+(qP>1?V Zf.o:0),Zb p+(qP>1?V Zf.p:0),t,max(Zb l,V Zf.l-qP z2,zf Zb r,V Zf.r-qP z2};d.dj Za=i&&aU[ZQ]+qP==t;}
z3 zt z=ZR Zd;qB Z6=j Z9 fixed=a9 Z6<0;fl Zd=fl[ZF]+(fixed?V Z6.o:0);d7 Zd=d7[ZF]+(fixed?V Z6.p:0);}d.a4=a.c;d.de=a.g;d.df=a.e;d.hP Zp x ze x<m zd x){ZI u=d.q Zc;J l=u.l,r=u.r,hw Zp z zo z zc z)zb a9 Z6<0){zb b8[u.a]Z6||b8[u.b]Z6)l zj l,qB Z6 z2 Zj aK[u.a]Z6||aK[u.b]Z6)r zQ r,qB Z6-qP);}Yu a9 Z6!=x&&(b8[u.a]Z6||b8[u.b]Z6))hw|=ZN a9 Z6;d.bh Zc=hw;d.L Zc=l;d.R Zc=r;d.hP+=u.p Zs k ze k<m Yf){Yi t=aU Zg;d.el Zg Zc=zX fl[t-1])*u.p+zX d7[n]-d7[t+qP-1])*u.o;d.br Zg Zc={0,0};zJ d.dj Zg)d.br Zg Zc=d.br Zg Zc+E[ZR[t-1]][u.a]Zj k+1==m||!d.dj[k+1])d.br Zg Zc=d.br Zg Zc+E[u.b][ZR[t+qP]]Zj l<=t&&t<=r)d.b2 Zg|=ZN x;}d.a4-=d.el Zc Zc;d.de-=d.br Zc Zc.g;d.df-=d.br Zc Zc.e Zj d.dj Zc){qf e=E[d.q[x-1].b][u.a];d.de-=e.g;d.df-=e.e;}ZO ze y<x zd y)d.a4-=zX d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.ce Zn ze Yi gJ=(ZN m)-1 Zs qv zo qv<=gJ zd qv){zn zi(qq)qv),k=qv^(ZN x);ZI u=d.q Zc;d.O[qv]=d.O Zg+u.o;d.P[qv]=d.P Zg+u.p;d.ce[qv]=d.ce Zg Zs v=k;v;v&=v-1){Zq y=d.q[zi(qq)v)];d.ce[qv]+=zf zX u.o)*y.p,zX y.o)*u.p zl}F d.a4>=0&&d.de>=0&&d.df ZZ}qg cB(qb bX&a,qb bX&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qg dp(ZP bX>&v,bX a,J au){for(Zq b:v)zb cB(b,a)){++cN;F Y;}size_t n ze for(Zq b:v)zJ cB(a,b))v[n++]=b;v.resize(n)Zj au>0&&n>=size_t(au)){qf key=[](qb bX&q)->X{F.000015*q.g-zB q.r-q.c*bC;}Z2 it=min_element(v zz v zS[&](qf x,qf y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hU;F Y;}*it=v.back zm v.pop_back()zd hU;}zy}
qg bl(ad&out,Yq ZX aU,X qp,J au,J qP=2){qb X qt=zh zG Y0<.003 zg hD d{}YF iy(d,a,aU,qP))F Y zd hh;Yi m=d.m,gJ=(ZN m)ZD ZP ZP bX>>h((ZN m)*m);ZP hO>aZ{{0,-1}};aZ.reserve(4096);X qW=a zv,ab=qW;J bO ze bX cL{}Z2 push Zw(J qv,J x,bX q){zb qv==gJ){X cF=bT::qe(q.c,q.g,q.r z5 cF<=ab Zo)F;ab=cF;bO=aZ.qw zm aZ.qh({q.cy,x});cL=q;}qz{ZI hV=h[qv*m+x]YF dp(hV,q,au))F;aZ.qh({q.cy,x});q.cy=J(aZ zq)ZD hV.qh(q);}}Zx c5[M][M+1]zZ zF<m zL{c5 Zd[m]=ZV 55 zK k=m ZD k ZZ--k)c5 Zd Zg=(d.b2 Zg&(ZN j))?zf d.el Zg Zd,c5 Zd[k+1]):c5 Zd[k+1];}qf e8 Zw(J qv,J k,J y,J x,J rem,bX v){qf e=d.br Zg Zc zG k&&d.dj Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.el Zg Zc+d.O[qv]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zx lower=d.ce[rem]+(d.O[qv]+d.q Zc.o)*d.P[rem]Zs d0=rem;d0;d0&=d0-1){lower+=c5[zi(qq)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iE;push(gJ^rem,x,v zl}Zs x ze x<m zd x)zb(d.b2 Zn&(ZN x))&&!d.bh Zc)e8(0,0,0,x,gJ^(ZN x),{d.a4,d.de,d.df,0})Z9 fG=qn Zs qv zo qv<gJ zd qv){zb zh>=qp||aZ zq>195000){fG=Y;qm;}J qV=d.b2[zs(qq)qv)]&~qv,k=zs(qq)qv z5!qV zr++fZ Zs i=qV;i;i&=ZQ){zn zi(qq)i z5 d.bh Zc&~qv zr Yi rem=gJ^(qv|(ZN x zA za b=qv;b;b&=b-1){J y=zi(qq)b);for(qf v:h[qv*m+y])e8(qv,k,y,x,rem,v);}}}cc+=fG;aB+=zh-qt;zJ bO zg out=a Zs i=m ZD i ZZ--zx zJ bO zg qb qf z=aZ[bO];qb qf q=d.q[z.v];ZJ a[aU Za]=Y2 zG qP>1)ZJ a[aU Za+1]=q.b;bO=z.cy;}ZJ qI Zi bO||ZJ c!=cL.c||ZJ g!=cL.g||ZJ e!=cL.r||!bT::fE(out)zg++fF;da zj da,ab-qW);zy}}qc en{
qy J gO=11 YV hA{J to;float ap;}YV gK{J n;J a[9];X v;}YV dQ{zV at;X ap;};J hT,eC,e7,gY,f4,fC,fM;X aB,da;X qe(X G,ll c4,qb aO&e){F e.g-G*(bC*c4+zB e.e zl ZP dQ>dt(Yq J cd,X aD){qb X G zj 1,a.g),i7=cd==0?.88:cd==1?.23:1.41;J P Ze Ym O Ze zZ za k zo k zc k){zn ZR Zg;P Zg=P[Y3]+Zb p;O Zg=O[Y3]+Zb o;}ZP pair<float,J>>qU;array<ZP hA>,N>dR Z2 bz Zw(Yw j){qb zn ZR Za,y=ZR Zd Zx o=O[ZF],p=P[n]-P Zd Zj i<j)o-=Zb o;qz p-=Zb p Zx gP=zX O[ZQ])*Zb p+zX P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gP;};z4 zJ(i&7)Yp>=aD zT qb zn ZR Za;qb qf a7=E[ZR[ZQ]]Zc+E Zc[ZR[i+1]];ZP hA>v;zI=Zb l;j<=Zb r zL zb abs(i-j)>1){Yi l=ZR[ZF],r=ZR[j+1],y=ZR Zd;qb qg a0=l&&aK Zc[l],b0=r&&b8 Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qf e=E[l]Zc+E Zc[r]-a7;X ap=qe(G,bz(i,j),e)+(1-i7)*G*bC*bz(i,j)-14500.*(a0+b0);ap+=cd==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zt ap>-45000.)v.qh({j,float(ap)});}qf eU=[](qf a,qf b){F a.ap>b.ap;}Zj v zq>gO){qE(v zz v.qx()+gO,v zS eU);v.resize(gO zl zJ v zW){sort(v zz v zS eU);qU ZW(-v Zn.ap,i);dR Za=qO(v zl}J fb zQ 27,J(qU zq Zt J(qU zq)>fb)qE(qU zz qU.qx()+fb,qU.qp(zA qU.resize(fb);sort(qU zz qU.qp(zA ZP dQ>out,a7 Z2 dp Zw(qb gK&b,X cF){zV at(b.a,b.a+b.n);sort(at zz at.qp(zA cF+=480.*b.n;for(ZI u:a7)zb u.at==at){u.ap zj u.ap,cF);F;}a7.qh({qO(at),cF});}Z2 cmp=[](qf a,qf b){F a.v>b.v;};for(qf[_,u]:qU)zb zh<aD){ZP gK>a2{{1,{u},0.}},qr;float jk=-95000.f;
za d zo d<=7&&!a2 zW Yp<aD zd d){qr Zy for(Zq b:a2)for(qf[j,ap]:dR[b.a[d-1]]){zb j==u&&d>=3){++gY;dp(b,b.v+ap);qa;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<jk zr gK v=b;v.a Yl=j;v.n=d Z3 v.v+=ap;qr.qh(v)zd e7;}zb qr zq>11){qE(qr zz qr.qx()+11,qr zS cmp);qr.resize(11 zl a2.swap(qr);}}qf qB=[](Zq a,Zq b){F a.ap>b.ap;};sort(a7 zz a7 zS qB);Yi b4=min<J>(17,a7 zq);f4+=a7.qw zm ZE b4 zN zb zh>=aD zT zb i<8)ZJ qh(a7 Za);zI=i Z3 j<b4 zL{zV v;set_union(a7 Za.at zz a7 Za.at zS a7 Zd.at zz a7 Zd.at zS back_inserter(v Zt v zq<5||v zq>b5::M||v==a7 Za.at||v==a7 Zd.at zr qg dup=Y;for(Zq z:out)zb z.at==v){dup ZA qm;}zJ dup)ZJ qh({qO(v),.56*(a7 Za.ap+a7 Zd.ap)+2500.})Zj out zq>=27 zT}zb out zq>=27 zT}sort(out zz out zS qB);F out;}qg fu(ad&out,Yq J cd,zC qb X qt=zh zG n<31||Y0<.025 zg++hT Z2 a5=dt(a,cd,zf qp-.010,qt+.047 Zt a5 zW)F Y zd eC;ad ab=a Z9 good=Y;J k ze for(ZI[v,r]:a5){zb zh+.004>=qp||k>=10)qm Yf zd fC;ad p zG b5::bl(p,a,v,zf qp,zh+.018),19,1)&&p zv>ab zv Zo){ab=p;good=qn zd fM;}}aB+=zh-qt;zJ good zg out=ab;da zj da,ab zv-a zv);zy}}qc b6{qy J iL=6 YV cv{J i zD j zD k zD eY zD eZ ze ll al ze aO g{};X qB=-1e90;}YV iP{cv a[iL];J n ze};J ih,cc,gn,iC,dH,fj,da,gx;Zu fC,cD,rej;X br,aB;qu qA(iP&b,cv x){J k zQ b.n,iL-1 z5 b.n==iL&&x.qB<=b.a Zg.qB)F Yd(k&&x.qB>b.a[Y3].qB)b.a Zg=b.a[Y3],--k;b.a Zg=x;b.n zQ iL,b.n z2;}aO qV(Yq Yw j){F E[ZR[ZQ]][ZR Zd]-E[ZR[ZQ]][ZR Za];}
aO qS(Yq Yw j,J w){F E[ZR[j+w-1]][ZR[i+w]]-E[ZR[i+w-1]][ZR[i+w]];}cv fS(Yq qb ll*O,qb ll*P,Yw j,J w){ll q=O[i+w-1]-O[ZQ],r=O[j+w-1]-O[ZF],p=P[i+w-1]-P[ZQ],s=P[j+w-1]-P[ZF]Zx c4=(r-q)*(P[ZF]-P[i+w-1])+(p-s)*(O[ZF]-O[i+w-1])+r*p-q*s;aO e=qV(a,i,j)+qS(a,i,j,w)+qV(a,j,i)+qS(a,j,i,w);F{i,j,w,J(r-q),J(s-p),c4,e};}qg fU(cv a,cv b){za i:{a.i,a.j})zI:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zy F Y;}pair<ll,aO>ia(Yq cv x,cv y){ll c=x.al+y.al;aO e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z2 hZ Zw(J a0,J a1,J b0,J b1){F E[ZR[a1]][ZR[b1]]-E[ZR[a1]][ZR[b0]]-E[ZR[a0]][ZR[b1]]+E[ZR[a0]][ZR[b0]];}Zs p ze p<2 zd p)za q ze q<2 zd q){Yi i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.eY)*y.eZ Zj i+x.k==j)e=e+hZ(i+x.Y3,L[p^1]+x.Y3,j,R[q^1]);}qz{c+=zX sign*y.eY)*x.eZ Zj j+y.k==i)e=e+hZ(j+y.Y3,R[q^1]+y.Y3,i,L[p^1]);}}F{c,e};}X ap(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bC-zB r;}qg fu(ad&out,Yq X aD){zb n<24||zh+.009>=aD zg++ih;qb X t=zh,gH=t+.70*(aD-t),dC zj 1,a.g),hx=zB dC,pay=dC*bC Z2 L=Yb>>(),R=Yb>>zm ll O Ze{},P Ze{};z4 O Za=O[ZQ]+V[ZR Za].o;P Za=P[ZQ]+V[ZR Za].p;}qf bF Zw(aO e){F e.g-hx*e.e;}Zs w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gH zr J l Ze,r Ze;Zv d6 Ze,db Ze Zs zk+w-1 zc zx l Za zo r Za=n-w+1 Z0 w zL{zn ZR[i+j];l Za zj l Za,Zb l-j);r Za zQ r Za,Zb r-j);d6 Za zR x);db Za|=b8 Zc;}}za zk+w*2 zc zx zb(i&7)==0 Yp>=gH zT
J z=w>=5?1:0;zI zj i+w z1 l Za);j<=r Za zL{zb i<l Zd||i>r Zd||(db Zd&d6 Za).any()zr++fC;cv q=fS(a,O,P,i,j,w);X v=bF(q.g)-pay*q.al;Y1(qV(a,i,j zA qA((*L)Za Z6,q);Y1(qV(a,j,i zA qA((*L)Zd Z6,q);Y1(qS(a,i,j,w zA qA((*R)[i+w-1]Z6,q);Y1(qS(a,j,i,w zA qA((*R)[j+w-1]Z6,q);}}}X a7=a zv,ab=a7 Zo Z9 fF=Y Zs k zo k<n Yf){zb(k&7)==0 Yp+.0007>=aD zT for(ZI a0:(*R)Zg)for(ZI a1:(*L)[k+1])ZE a0.n ZC)zF<a1.n zL{cv x=a0.a Za,y=a1.a Zd Zj fU(x,y)zr++cD Z2[c4,e]=ia(a,x,y);qb ll c=a.c+c4 Zj c>B zr qb qg m0=a.c+x.al>B||ap(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a7 Zo;qb qg m1=a.c+y.al>B||ap(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a7 Zo;zJ m0&&!m1 zr qb X v=ap(c,a.g+e.g,a.e+e.e z5 v<=ab zr ad q=a Z2 iB Zw(cv z){ZE z.k ZC)swap(Y2[z.i+i],Y2[z.j+i]zl;iB(x);iB(y);q.qI Zi q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qa;}Zv aI Z9 bM ZA ZU Y2 Za zG Zb l>i||Zb r<i||(b8 Zc&~aI).any()){bM=Y;qm;}aI zR x);}zJ bM zr Yi width zj x.k,y.k);da zj da,width);gx zj gx,2*(x.k+y.k zA dH+=m0&&m1;fj+=a.c+x.al>B||a.c+y.al>B;ab=v;out=q;fF ZA}}++cc Zj fF){++gn;br zj br,ab-a7 zl aB+=zh-t;F fF;}}

#ifndef TH_TEACH
#define TH_TEACH 1
#endif
#ifndef TH_BANK
#define TH_BANK 1
#endif
qc aF{qN I=__int128_t YV Z{J l,r,g,e Zx c;}YV hN{Zu hb,atomic,bL,as,bM,gU;};qT hN cnt;qT qk jx{qg on;ad a;J cu Ze,o Ze,p Ze,g Ze,e Ze Zx c Ze;}st Z9 eq(Yq zw b){F memcmp(ZR z1 b.a z1 n*qD(J))==0;}qg cg(zw a zt aI Ze{};ZU ZR Za zG x<1||x>n||aI Zc||i<Zb l||i>Zb r zg za v:Zb aV)zJ aI[v]zg aI Zc zo}zy}qg load(zw r zM Yh on&&r.c==Yh a.c&&r.g==Yh a.g&&r.e==Yh a.e&&eq(r,Yh a))zy zb r.c>B||!cg(r)zg Yh on ZA Yh a=r;z3){zn r.a Zd;Yh cu Zc=j;Yh c Zd=Yh c[ZF]+zX Yh o[ZF])*Zb p;Yh o Zd=Yh o[ZF]+Zb o;Yh p Zd=Yh p[ZF]+Zb p Z2 z=E[r.a[ZF]]Zc;Yh g Zd=Yh g[ZF]+z.g;Yh e Zd=Yh e[ZF]+z.e;}zy}I t(qb Z&q,J dC){F I(500000)*B*q.g-I(dC)*(I(500000)*q.c+I(B)*q.e zl qg c8(zw r,zw b,ad&out,X eG,X aD){++cnt.hb YF load(r)||zh>=aD Ye hi zD qJ zD k ze Z v Ze;qq char aI Ze{}Zs zk<=n+1 zN zb i<=n Yr b.a Za zG y<1||y>n||aI Zf zg aI Zf zo hi zj hi,Yh cu Zf z5 hi!=i||r.a Za!=y zr}zb i-qJ>1)v[k++]={qJ z1 ZQ,0,0,0};qJ YK}zb k<2){++cnt.atomic;F Y;}qg cu=Y Z0 k zL{ZI q=v Zd;J l=q.l,R=q.r,oo ze q.c=-(Yh c[R]-Yh c[l-1]-zX Yh o[l-1])*(Yh p[R]-Yh p[l-1]zA q.g=Yh g[l-1]-Yh g[R];q.e=Yh e[l-1]-Yh e[R]Zs i=l;i<=R zN zn b.a Za;q.c+=zX oo)*Zb p;oo+=Zb o Z2 e=E[b.a[ZQ]]Zc;q.g+=e.g;q.e+=e.e;}qf e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;cu|=t(q,r.g)>0;}
zJ cu){++cnt.bL;F Y;}J au zQ 12,k);cnt.gU+=au<k;X mx zj eG,r zv z5 b.c<=B)mx zj mx,b zv)Z9 iM=Y zK dy ze dy<(k>au?2:1)zd dy zt ix Ze;iota(ix,ix+k,0 z5 au<k){qf im Zw(J a){qf w=t(v Yc,dy?b.g:r.g);F dy?-w:w;};sort(ix,ix+k,[&](Y6 b){I x=im(a),y=im(b);F x!=y?x>y:a<b;}zl zw a=dy?b:r;zw c=dy?r:b Zx c4=a.c;J g=a.g,e=a.e;qq qv zD b9 YE eg zD ee ze ll ec ze for(qq j zo j<(1u<<au)zL{zJ(j&511)Yp>=aD zT J d=zi j);qv^=1u<<d;J sign=((qv>>d&1)^dy)?1:ZD Zq w=v[ix Yl];c4+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.as Zj c4>B||g<=0)qa zd cnt.bM;X val=log(X(g))-c4*bC-zB e zG val>mx Zo){mx=val;b9=qv;ec=c4;eg=g;ee=e YX b9){ad q=a Z0 au zL zb b9>>j&1){ZI w=v[ix Zd];copy(c.a+w.l,c.a+w.r z1 Y2+w.l zl q.qI Zi q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&cg(q)){out=q;iM=qn YX zh>=aD zT}F iM;}}

qc bn{qk iQ{ad v;X qe=-1.e100,dg YE gz zD aB zD fo zD dN zD i1 zD bj zD hW zD qH ze};qT iQ a Z9 hY(Zu h,X ph,X target){F!(h&7)&&ph<.985&&a.gz<J(55+1024*ph)&&a.dg<.075*(.12+.88*ph)Yp+.0025<target;}qu iu(zw w,J fJ,Zu h zM w zv<=a.qe Zo||w.g<=0)F;ad q=w;q.qI Zi q.c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!aF::cg(q))F;a.v=q;a.qe=q Z1 a.bj=fJ;a.hW=h zd a.dN;}qu fT(zw r,zw t,zw m,zC++a.gz;J h=cK Z9 fI=(h/32+(h&31)/8+(h&7))&1;qb ad*b=fI?&t:&m zG aF::eq(r,*b))b=fI?&m:&t zG aF::eq(r,*b))F;X st=zh,aD zQ qp-.0015,st+zf.0025,.075-a.dg Zt st+.00006>=aD)F zd a.aB;ad p Z9 jF=aF::c8(r,*b,p,a.qe,aD z5 jF)++a.fo Zj a.dN Yp+.00005<aD&&!aF::eq(a.v,r)&&!aF::eq(a.v,*b)zt h7=a.bj;ad z zd a.qH zG aF::c8(a.v,*b,z,max(r zv,a.qe),aD)){++a.fo zd a.i1;iu(z,h7 z1 h zl}zb jF)iu(p,1,h);a.dg+=zh-st;}zw dt(zw r){F a.dN&&(r.c>B||a.qe>r zv+1e-13)?a.v:r;}}
#ifndef FORWARD_MODE
#define FORWARD_MODE 2
#endif
qc bw{X gi zD fs zD ar YE n zD fy ze}qu fR(zC qN qc bo zG zh>=qp)F;cW=bQ=ab Zj TH_TEACH&&dM&&bc.c<=B&&!equal(bc.a z1 bc.a Y7 ab.a z2){f7 ZA ab=bc;ae=ab.qe(zl ZH gw zm YU init zm ZE 4096 zN cE Za=-log(-log((i+.5)/4096. zA cE[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qt=zh,dr=h4 Yz;YB)aM[zp Za]=W[zp Za][YA];J b7 zD b3 ze ll fe zD jt zD iA zD jl zD aJ ze X a2=qt Yd(qn){zb(cK&15)==0||aA-aJ>=250000){a2=zh;aJ=aA;}zb a2>=qp)F;X ZY/(Y0 z5 f7&&!cq&&ag>=.125&&!YU qj){cq=qn zd bw::n;bw::gi=ab Z1 bw::fs=cW Z1 bw::ar=qo Z1 bw::fy=ab zv>cW zv Zo zG ab zv>bQ zv)bQ=ab zG FORWARD_MODE!=2){ab=(FORWARD_MODE==1?bQ:cW);ae=ab Z1 ZH gw zm YU init zm zE<=n Ya){zn(J)YU out Za;zF<=n YL)W Za Zd=YU d8 Za Zd-x-(J)YU in Zd;}zE<=n Ya)aM[zp Za]=W[zp Za][YA];}ZB)F;ZY/(Y0 zl qT qg gI=Y;zJ gI&&ag>.38&&n>=39&&qp-a2>.27){gI ZA ad q Zj en::fu(q,ab,0,zf qp-.084,a2+.164))&&q zv>ae Zo){qo=q;qR zm qG zm zF zc j)aM[zp Zd]=W[zp Zd][zp[j+1]];}ZB)F;ZY/(Y0);}qT qg fk=Y;zJ fk&&ag>.60&&n>=31&&qp-a2>.29){fk ZA ad q Z9 iM=b6::fu(q,ab,zf qp-.14,a2+.107 zA
#ifndef SEAM_BLOCKS_KEEP
zb iM&&q zv>ae Zo){qo=q;qR()zd b6::iC;qG zm ZL zc k)aM[zp Zg]=W[zp Zg][zp[k+1]];}
#endif
ZB)F;ZY/(Y0);}zJ f7||cq)dn::fQ(ag z5 dn::bv&&ag>=dn::jc){ad current=qo;X a7=ae;hJ::fu(qp);dn::final(qp);qo=ae>a7+1e-12?ab:current;qG zm YB)aM[zp Za]=W[zp Za][YA];dn::bv ze ZB)F;ZY/(Y0 zl eM r{};r.af=aT(n z2;J js=(eu&2)?aT(gl):3 Z0 js zd j zt d=aT(n z2 Z2 w=[](J k){F W[zp Zg][zp[k+1]];}zG w(d)<w(r.af))r.af=d;}++cK;J lo=n,hi YE bj=(eu&2)?i3+aT(hX):4+aT(14);cI aZ[64];zY hB ds;copy_n(zY il,2,zY bx)Z2 cP Zw(J e){zn zp[e],y=zp[e+1];J*p=&W Zc Zf;ds.c6(*p,-zY S*(1+zY a2)zl;X T=(eu&1)?dr:aa*(h4*(1.-ag)+.006*ag);ad g5,g8=qo;X g7=qo zv,he=ae;X d4=-1e100;J aP ze av::fL ah{};YT hG wait{},ed{}Z9 bJ=Y,dU=Y,jE=Y,em=Y,contains=Y Z9 c0=Y,bE=Y zK k ze k<bj Yf){r.beta=(k+1==bj)?0.:iK+fD()*(iJ-iK);r.eF=aa*i9*(1.-jj*ag)*fD zm r.dW=Yv g*bC;zY a2=k;r.cV(wait,k+2<bj,k);r.scan Zi k&&bu&&aZ[Y3].b==aZ[Y3].c&&zY bx Zn&&aT(100)<dK){qf p=&aZ[Y3]Zj bu>1){bz<1>(r,p);bz<-1>(r,p ZS zb Z5 1)bz<1>(r,p);qz bz<-1>(r,p Ys aT(100)<ey&&((Z5 1)?bz<1>(r):bz<-1>(r)))++es zG k)hM::jg(r.af,r.ao)Zj ah.bM){qN qc av zd f5;X cM=ah.aB+max(0.,r.ao)Z9 back=cM+dB Yz<ah.fI+hM::hS(ah.bt z5 dE==2)back=back&&k<=2 Zj dE==3)back=back&&ag>.42 zG back){++gc;ah.reverse(ds);wait=ed;bJ=jE;dU=em;--k;c0 ZA r.qO=ah.other;r.qr=ah.bt;r.ao=ah.fI;r.qH=-1.e100 zd ah.qj;}ah.bM=Y;}zb r.ao<-1e10 zT X qC=qo Z1 J f6=ds.used;zY a2=k;ed=wait;jE=bJ;em=dU;bJ|=dU;cI q=r.qO;aZ Zg=q;q.g0 zm
cP(Y2);cP(q.b);cP(q.d z5 q.b!=q.c)cP(q.c);lo zQ lo,Y2);hi zj hi,q.d);q.apply()zd ej Z2 cY Zw(J i zt&w=W[zp Za][YA];ds.dG(w);aM[zp Za]=w;};cY(Y2);cY(q.d);cY(Y2+q.d-q.c z5 q.b!=q.c)cY(Y2+q.d-q.b);qR zm r.af=r.qr Zj(YT dE&1)&&k+1<bj)dU=wait.apply(q,r.af);X val=qo Z1 YU sample(r.af,val)Zj val>d4){g5=qo;d4=val;aP=k Z3 bE=c0;contains=bJ zG c0)++av::fF;}zb av::dE&&ah.qj<av::f2&&r.ao-r.qH<av::hj Yz&&k+1<bj){X aB=(val-qC)*aq zG aB<r.qH-av::gm Yz){ah.a8=q;ah.other=r.bp;ah.qW=f6;ah.aB=aB;ah.bt=r.aE;ah.fI=r.qH-av::h2*r.eF*3.;ah.bM=qn YX(ej&63)==0||aA-aJ>=250000){a2=zh;aJ=aA zG a2>=qp zT}zb eu&4){X dd=(val-g7)*aq-zf 0,W[zp[r.af]][zp[r.af+1]])Zj(YT dE&4)&&k+1<bj)dd+=wait.hd Zi dd<-(iZ Yz+ep*T)&&!ah.bM)qm zu qg wv=TH_BANK&&aP&&bn::hY(cK,ag,qp);qT ad ct zG wv)ct=qo;ds.iI Zi YU qj)YU cO(YU qj>=bj)zd b3 Zj aP&&d4>g7+T/aq*g6[Z5 65535]){qo=g5 zG d4!=g7){++b7;jt+=aP;}qz++jl Zj ae>he){++fe zG contains)++YT gb zG bE)++av::ev zu qz{++iA;qo=g8;}zb(eu&1)&&b3>=fX){X target=i8*pow(1.-ag,fW)+eE;dr=qX(dr*exp(ei*(target-X(b7)/b3)),.004 Yz,jr Yz);b7=b3 ze}zb(eu&8)&&qo zv<ae-24.*T/aq){qo=ab;lo ze hi=n;}zb hi>lo zM(hi-lo)*12>n)qG zm qz bG(lo z1 hi)Yt lo;i<=hi ZC)aM[zp Za]=W[zp Za][YA];}YU sync Zi wv)bn::fT(ab,ct,g5,qp zl}qc iR{qN qc dn;J cA Ze,dV Ze,ef Ze,first Ze Ze,ht[gL*8]Zx cU Ze,dF,as,eT,iH;bN by Ze YV hL{ll qe;U qM;J aS,k;}ai[gL*2];J gX(J t,qb bN&an zt d=t ZD
for(;;zt b=first Zh Yl,cr ze ZE 8 ZC)cr+=__builtin_popcountll(an.a Za&by Zm.a Za);J qj=t-1-(b-ef Zm)+cr zG qj==ef Zm)F b zG qj<0||qj>=d)F 0;d=qj zu qg bl(X qp,J au,qg ax,ll bf){++dF;aW*ar=GA,*qr=GB;aW&bH=ar Zn;bH zZ J qB Ze,l Ze,o Ze,p Ze,freq Ze zZ z4 cA Za YK o Za=ax?V Za.p:V Za.o;p Za=ax?V Za.o:V Za.p;}sort(cA z1 cA Y7[&](Z7){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zE zc zx cnt Za ze bh Za zZ qF Za zZ by Za zZ}U bm zD cn=479811351 Zx d5=dO;op Zn ze ZU cA Za;qB Zc YK dV Za=ax?YH Zb l:Zb r;l Za=ax?YH Zb r:Zb l;++freq[dV Za];qF[l Za]zR i);by[dV Za]zR i z5!(i&31))bH.aV[i/32]=bm;op Za=(U(p Zc)<<32)+o Zc;d5+=zX J(bm))*p Zc;bm+=op Za;cn^=cn<<13;cn^=cn>>7;cn^=cn<<17;bW Za=cn;bH YW zR i);bH.qM^=bW Za;}ZU cA Za;cU Za ze Z4 i zd j Yr cA Zd zG dV Za<=l Zd||(ax?b8 Zc Zf:aK Zc Zf))cU Za+=o Zc*p Zf-o Zf*p Zc;}d5+=cU Za;Zq qK=ax?Zb suc:Zb aV Zj qK zW)bH.aN zR i)YZ qK){J j=qB Zf YF bh Za.ci(j)){bh Za zR j);gf Zd[cnt Zd++]=i zu freq Za+=freq[ZQ];ef Za=i-freq Za Z0 8 zL{qF Za.a Zd|=qF[ZQ].a Zd;by Za.a Zd|=by[ZQ].a Zd YX d5>bf zg za t=n;t;--t)za d ze d zc d)first Zh Yl=ef Zh<=d?t:first[t+1]Yl;Zz);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl J qj=1,sz=8 Yd(sz<8*au)sz*=2;aH Zn.dc=d5 zK zU zM zO J eJ ze ll dm=bf;qY(ht,0,sz*qD(J zA qf gA Zw(){++iH;qE(ai,ai+au,ai+eJ,[](qb hL&a,qb hL&b){F a.qe==b.qe?a.qM<b.qM:a.qe<b.qe;});dm=ai[au].qe;eJ=au;qY(ht,0,sz*qD(J zA
zF<eJ zd j zt u=ai Zd.qM&(sz-1)Yd(ht Zk)u=(u z2&(sz-1);ht Zk=j+1 zu zK g ze g<qj zd g){zJ(g&63)&&zO ZI z=ar[g];J b=gX(t,z YW)zd as;ZE 8 zN U qv=z.aN.a Za&qF Zh.a Za&by Zm.a Za Yd(qv zt k=i YN(qv);qv&=qv-1 zd eT;U a=qC(z,k)Zx bB=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32)-cU Zg Zx v=aH[g].dc+bB zG v>dm zr U qM=z.qM^bW Zg;J u=qM&(sz-1)Yd(ht Zk){ZI a7=ai[ht Zk-1]zG a7.qM==qM){bN x=z YW,y=ar[a7.aS]YW;x.gZ(k);y.gZ(a7.k);zJ memcmp(&x,&y,qD x)zT}u=(u z2&(sz-1 zl zJ ht Zk){ht Zk=++eJ;ai[eJ-1]={v,qM,g,k};}Yu v<ai[ht Zk-1].qe)ai[ht Zk-1]={v,qM,g,k}zG eJ==au*2)gA(zl}}zJ eJ zg zb eJ>au)gA zm qj=eJ Z0 eJ zL{qf u=ai Zd;J k=u.k;cD Zh Zd=(u.aS<<9)|k;aH Zd.dc=u.qe;ZI y=qr Zd;y=ar[u.aS];y.qM=u.qM;y YW.gZ(k);y.aN.gZ(k)zK d ze d<cnt Zg zd d){J v=gf Zg Yl YF y YW.aR(bh[v]))y.aN zR v zl za d=(k>>5)Z3 d<=n/32 zd d)y.aV Yl-=op Zg;}swap(ar,qr zl ad q=qo Yt n,h ze i;--i zt z=cD Za ZM;Y2[ax?YH i:i]=cA[z&511];h=z>>9;}q.qI Zi q.c!=aH Zn.dc||q.c>bf zg qg aI Ze zZ ZU Y2 Za YF x||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aI Zf zg aI Zc ZA}qo=q;qR zm zy}qu find(zC za au:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qp)F;bl(qp,au,r,au==128?am.c:B zl}}qc iU{qN qc dn Z9 ie(ZX p,J*qC,J*bV,X qp,ad&res){qy J Q=11;J n0=p zq,q zD l[Q]Ym a[Q]Ze,o[Q]Ze Ym cw Ze Ym az Ze Ym c7 Ze[Q]zZ U bS[Q],hc zo{qN qc eI zK zk<=n0 Ya){aY Za=hv Za=bP Za ze zI=i Z3 j<=n0 YL)zb aK[Yk[p[ZQ]]][Yk[p[ZF]]])target Za[bP Za++]=j;}
za i=n0;i;--i)++aJ,cJ(i)zK zk<=n0 Ya)zb aY Za)hv[aY Za]=i Zs zk<=n0 Ya)zJ aY Za zM q==Q zg zI YK j;j=hv Zd Yr Yk[p[ZF]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Ym d5 Ze,qU Ze zK k ze k<n0;k++){zb k)cw Zg=cw[Y3]+(p Zg!=p[Y3]z2 zG k&&cw Zg!=cw[Y3])first[cw Zg]=k;az[cw Zg]=k;zn Yk[p Zg];d5 Zc ze qU Zc=n0 ZD ql(d5 Zc<n0&&!ca[d5 Zc].ci(x))d5 Zc++Yd(qU Zc>=0&&!ca[qU Zc].ci(x))qU Zc--;}zb q<2 Ye m=cw[n0-1],D zD iN[Q][Q];ZE q Ya){bS Za=hc zG hc>(~U(0))/(l Za z2 zg hc*=l Za+1 Z0 i YL)iN Za Zd=D,D+=(l Za z2*(l Zd z2 Zs k:p)ZO ze y<l Za;y++)zb b8[Yk Zg][a Za Zf])c7[Yk Zg]Za=y Z3}qb ll fH=ZV 60 Zj zX D)*(m z2>1300000||m>12||zX n0 z2*D>4500000 Ye qW[Q],qP ze ZE q Ya)qW Za=qP,qP+=l Za Z3 ZP ll>d((m z2*D),f((m z2*D),al(m*qP*q),mu(al zq)Zx hl Ze zZ qf cu Zw(J b,Yw s,J j){F((b*qP+qW Za+s)*q+j zl Z2 dh Zw(J k,Yw s,J j,J t Yr a Za[s];ZI x=V Zf Z9 fail=c7 Zf Zd>t||max({s+t,d5 Zf,first[cw Zg]})>zf{s+t+n0-l Za-l Zd,qU Zf,k});F 4000000000LL*fail+zX o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zX bV Zg)*x.o;}zK b ze b<m;b++){J v=az Zm;J gp=bV[v]-bV[v+1],go=qC[v+1]-qC[v];ZE q Ya){ll x Zp z zo z<=l Za;z++){ZI u=V[a Za[z-1]];x+=zX gp)*u.o-zX go)*u.p Z0 q YL)zb i!=j)al[cu(b,i,z,j)]=-x zu}J bv=m?20:0 Zs it ze it<=bv;it++){fill(d zz d zS fH);fill(f zz f zS fH);fill(mu zz mu zS fH)Zs zk<q Ya)zF<i YL zt w=l Zd z1 h=iN Za Zd;d[h+D*m+l Za*w+l Zd]=f ZM ze
za b=m;b ZZ b--)za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*b+s*w+t,k=az Zm Zx&v=d[r]Zj b<m)v=d[r+D]+al[cu(b Yn)]+al[cu(b,j,t,i)]zG s<l Za)v zQ v,d[r+w]+dh(k Yn,t Zt t<l Zd)v zQ v,d[r+1]+dh(k,j,t,i,s)Ys it<bv)za b ze b<m;b++)ZG l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=az Zm,u=cu(b Yn),v=cu(b,j,t,i z5 s<l Za)f[r+w]zQ f[r+w],f[r]+dh(k Yn,t Zt t<l Zd)f[r+1]zQ f[r+1],f[r]+dh(k,j,t,i,s zA ll z=f[r]+al Zk+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZM;mu Zk zQ mu Zk,z);mu[v]zQ mu[v],z Ys zO}za b=m ZD b ZZ b--zt dz=az Zm Z3 ZP ll>u(qP),cz((q z2*(dz z2,fH),hk(cz);ZE q Ya)ZG l Za;s++){zF<q YL)zb j!=i)u[qW Za+s]-=al[cu(b Yn)];}J W=dz Z3 cz Zn=hk[q*W]Zp k ze k<q;k++)ZO ze y<=dz;y++zt a=k*W+y,z=(q-k)*W+y zG cz Yc!=fH)ZG zf l Zg,dz-y);s++)cz[a+W+s]zQ cz[a+W+s],cz Yc+u[qW Zg+s]z5 hk Z6!=fH)ZG zf l[q-1-k],dz-y);s++)hk[z-W+s]zQ hk[z-W+s],hk Z6+u[qW[q-1-k]+s]zl hl Zm=hl[b+1]+cz[q*W+dz]zG it==bv zr ZE q Ya)ZG l Za;s++){ll h=fH Zs v ze v+s<=dz;v++)zb cz[i*W+v]!=fH&&hk[(i z2*W+dz-s-v]!=fH)h zQ h,cz[i*W+v]+hk[(i z2*W+dz-s-v]z5 h==fH zr ll hr=h+u[qW Za+s]-cz[q*W+dz]Z0 q YL)zb i!=j)hr+=mu[cu(b Yn)]Z0 q YL)zb i!=j){J k=cu(b Yn)Zx z=(hr/q-mu Zg)/(m z2;al Zg+=z zG abs(al Zg)>(ZV 45)zg}}}}ZP ll>().swap(f);ZP ll>().swap(d);ZP ll>iW((n0 z2*D)zK zk<q Ya)zF<i YL){J w=l Zd z1 h=iN Za Zd zK k=n0 ZD k ZZ k--zt b=cw Zg,jb=az Zm==k&&b<m;
za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*k+s*w+t Z2 get Zw(Z7){F iW[D*(k z2+h+x*w+y]+(jb?al[cu(b,i,x,j)]+al[cu(b,j,y,i)]:0LL zl Zx z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&ca Zg.ci(a Za[s])&&c7[a Za[s]]Zd<=t)z zQ z,get(s z1 t)+dh(k Yn,t Zt t<l Zd&&ca Zg.ci(a Zd Zh)&&c7[a Zd Zh]Za<=s)z zQ z,get(s,t z2+dh(k,j,t,i,s zA iW[r]=z YX zO}qk bX{ll aB;U key;J qJ,aS;};ZP bX>bZ={{0,0,0,-1}};J ht zQ n0+2,19);zV index(ZN ht);ZP pair<ll,J>>cQ={{0,0}};J eJ ze ql(!cQ zW){pop_heap(cQ zz cQ.qp(zA qf[f,g]=cQ.back zm cQ.pop_back Zi bZ[g].qJ<0 zr bZ[g].qJ=~bZ[g].qJ YF(++eJ&255)&&zO bX qo=bZ[g];J x[Q],k zD dC ze ZE q Ya)x Za=Yv key/bS Za%(l Za z2,k+=x Za,dC+=o Za[x Za]zG k==n0){res=am Yd(k)res.a[p[--k]]=~bZ[g].qJ,g=bZ[g].aS;zy}ZE q Ya)zb x Za<l Za){J y=a Za[x Za]YF ca Zg.ci(y)zr qg ok ZA zF<q YL)zb x Zd<c7 Zf Zd)ok=Y;zJ ok zr U key=Yv key+bS Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yd(index ZM&&bZ[index ZM].key!=key)h=(h z2&((ZN ht)-1)Zx c4=Yv aB+zX dC+qC Zg)*V Zf.p+zX bV Zg)*V Zf.o YF index ZM zM bZ zq>=200000){F Y;}index ZM=bZ.qw zm bZ.qh({ZV 60,key,0,0}zl J id=index ZM;ZI u=bZ[id]zG u.qJ<0||u.aB<=c4 zr u={c4,key,y,g};J z0=k+1==n0?m:cw[k+1],h0=D*(k z2 Zx h5=c4*(q-1)+hl[z0]zd x Za Zs z zo z<q;z++)zF<z YL)h5+=iW[h0+iN Z6 Zd+x Z6*(l Zd z2+x Zd];--x Za Zj cQ zq>=450000 zg cQ ZW(-h5,id);push_heap(cQ zz cQ.qp()zl}F Y;}ll as,eT;J ib,fY Z9 jd(ZX p,X qp zt m=p.qw Zi m<=1)zy
J qB Ze,qC Ze,bV Ze,lo Ze,hi Ze;bN all;YR)qB[Yk Za]=i Zs i:p)all zR Yk Za);U qM zD random=37499816439ULL Z0 m zL{zn Yk[p Zd],l=Zb l,r=Zb r;bh Zc zZ ZO:Zb aV)zb YJ(y))bh Zc zR y);qz l zj l,qB Zf z2 Zs y:Zb suc)zJ YJ(y))r zQ r,qB Zf-1);lo Zc=l;hi Zc=r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)ca Zh zR x)Yy<<13 Yy>>7 Yy<<17;bW Zc=random;qM^=random;}J o zD w ze YR)zJ YJ(Yk Za))w+=V[Yk Za].p Yt 1,t ze i zc zx zn Yk Za Zj YJ(x)){qC Zh=o;bV[t++]=w;}qz o+=Zb o,w-=Zb p;}ad q zG ie(p,qC,bV,qp,q))goto f9;{bN jB Ze={}zK z:p Yr Yk Z6 zK h:p){zn Yk ZM Zj y==x||hi Zc>hi Zf||b8 Zc Zf||b8 Zf Zc zr qg ok=qn Zs a:V Zf.suc)zb YJ(a)&&!aK Zc Yc&&lo Yc<=hi Zc){ok=Y;qm;}zJ ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zx d=zX V Zf.o)*Zb p-zX Zb o)*V Zf.p zG a<0||b<0 zM d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zt gS=YJ(t)?lo Zh:qB Zh,b4=YJ(t)?hi Zh:qB Zh Zj b4>max(lo Zc,lo Zf)&&gS<hi Zc)d+=zf 0LL,zX a)*V Zh.p+zX b)*V Zh.o zl}zb d>0||(d==0&&x<y))jB Zf zR x Ys zO}qk gq{bN an;U h;J bs Zx val;};ZP gq>a,b;ZP qq>trace;qT J ek[ZN 17];J qt Ze;a.assign(1,gq{all,qM,0,0});trace Zy za t ze t<m zd t){qt Zh=trace.qw Zi qt Zh>12000000 zg qY(ek,0,qD ek);b Zy zF<(J)a zq zL{zJ(++as&63)&&zO ZI u=a Zd;bN aN Zs z ze z<8 zd z){U f=u YW.a Z6&ca Zh.a Z6 Yd(f Yr z YN(f);f&=f ZD zJ u YW.aR(bh Zf))aN zR y zl}za z ze z<8 zd z){U f=aN.a Z6 Yd(f){
J y=z YN(f);f&=f-1 zG aN.aR(jB Zf))qa zd eT Zx qe=u.val+zX u.bs+qC Zh)*V Zf.p+zX bV Zh)*V Zf.o;bN an=u YW;an.gZ(y);U h=u.h^bW Zf;J id=h&131071 Yd(ek[id]){ZI v=b[ek[id]-1]zG h==v.h&&!memcmp(&v YW,&an,qD an)zT id=(id z2&131071;}zJ ek[id]zM b zq==65536 zg b.qh({an,h,u.bs+V Zf.o,ZV 61});ek[id]=b.qw zm trace.qh(0 zl J k=ek[id]-1 zG qe<b Zg.val)b Zg.val=qe,trace[qt Zh+k]=(j<<9)|y zu}zb b zW zg a.swap(b zl q=am Zs i=m-1,k ze i ZZ--zx qq h=trace[qt Za+k];Y2[p Za]=h&511;k=h>>9 zu f9:q.qI zm J aI Ze zZ ZU Y2 Za zG x<1||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aI Zf zg aI Zc zo}zb q.c<am.c){qo=q;qR(zl zy}qu fu(zC ZP ZP J>>bg(1);YR)bg Zn.qh(i)Yd(!bg zW Yp<qp){qf p=qO(bg.back(zA bg.pop_back zm J m=p zq,a zD b zD ab ze ZE m ZC zt lo=n,hi ze zI YK j<m zL{ZI v=V[Yk[p Zd]];lo zQ lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZQ])qm zG j+1<m&&hi>=p[j+1]zr J d zQ j+1-i,m-ZF+i z5 d>ab)ab=d,a=i,b=j+1 YX ab){bg ZW(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);bg.qh(qO(p)ZS{++ib Z0 m zL ca Zd zZ fY+=jd(p,qp zl}}}qc iV{J cN ze qg bB(Z7){F Zb r<V Zf.l||(aK Zc&b8 Zf).any(zl qu fu(){zP){cN+=erase_if(Zb suc,[&](J y){F bB(x,y zl);erase_if(Zb aV,[&](J y){F bB(y,x zl zl}}qc SP{qk bi{J O,P;zV v;};J jh,jo,ft,ha Z9 qC(qb bi&a,qb bi&b){F zX a.P)*b.O>zX b.P)*a.O;}ZP ZP J>>cb(Zv an,qg gW){ZP ZP J>>z Yd(an.any()){size_t x=an._Find_first zm an.qG(x);z ZW(1,x);ZI v=z.back zm for(size_t i ze i<v zq zN
J u=v Za Z2 qv=b8 Zk|aK Zk;qv=(gW?qv:~qv)&an;an^=qv;for(size_t y=qv._Find_first zm y<N;y=qv._Find_next(y))v.qh(y);}}F z;}

qg ij(ZX v,ZP bi>&out,zC J n=v.qw Zi n>14 Ye aQ=ZN n;zV O(aQ),P(aQ),hw(aQ),jH(aQ);ZP ll>val(aQ);J qv Ze zZ ZE n ZC)zF<n zL zb b8[v Za][v Zd])qv Za|=ZN j Zs m zo m<aQ zd m YY zi m),r=m^(ZN j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hw[m]=hw[r]|qv Zd;}za fB=aQ ZD fB;){zb zO J aL Zp m=fB;m;m=(m-1)&fB)zJ(hw[m]&fB&~m)){zJ aL||zX P[m])*O[aL]>zX P[aL])*O[m]||(zX P[m])*O[aL]==zX P[aL])*O[m]&&zs(qq)m)<zs(qq)aL)))aL=m;}zJ aL zg za m zo m<=aL zd m)zb(m&~aL)==0){ll w=ZV 62;J bK=-1 Zs x=m;x;x&=x-1 YY zi x z5 qv Zd&m zr J q=m^(ZN j)Zx z=val[q]+zX V[v Zd].o)*P[q]zG z<w){w=z;bK=j zu val[m]=w;jH[m]=bK;}bi a{O[aL],P[aL],{}}Zs m=aL;m;YY jH[m]zG j<0 zg a.v.qh(v Zd);m^=ZN j;}ZJ qh(qO(a zA fB^=aL;}++ha;zy}qg bl(ZX ew,ZP bi>&out,zC zb zO++ft zG ew zq==1){zn ew Zn;ZJ qh({Zb o,Zb p,{x}});zy}Zv qv zK x:ew)qv zR x)Z2 z=cb(qv,qn)Z9 cj=z zq>1;zJ cj){z=cb(qv,Y z5 z zq==1)F ij(ew,out,qp);sort(z zz z zS[](ZX a,ZX b){F aK[a.front()][b.front()];})zd jo;}qz++jh;for(Zq v:z){ZP bi>p YF bl(v,p,qp)zg for(ZI j:p){ZJ qh(qO(j zA ql(!cj&&out zq>=2&&qC(ZJ back(),out[out zq-2])){bi b=qO(ZJ back(zA ZJ pop_back zm ZI a=ZJ back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zS b.v zz b.v.qp(zA}}}zb cj)stable_sort(out zz out zS qC);zy}

J ez zD eB zD dI zD eA ze X fq ze qg dJ(ad&q,zC++ez;X t0=zh;J qB Ze,cnt Ze,rem Ze zZ ad t{}Zs zk<=n Ya Yr Y2 Za zG y<1||y>n zg qB Zf YK}za x zo x<=n;x++){cnt Zc=J(Zb aV zq)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zO J L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0 z2++L;J bK ze zI zo j<=n YL)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bK||qB Zd<qB[bK]))bK=j;zJ bK zg t.a[t0]=bK;cnt[bK]=ZD--rem[V[bK].r]YZ V[bK].suc)--cnt Zf;}J at Ze zZ YR Yr t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aV)zJ at[v]zg at Zf YK}t.qI()zd eB;fq+=zh-t0;eA+=equal(t.a z1 t.a Y7 Y2 z2 zG t.c>B zg++dI;q=t;zy}

qg jf(ad&q,zC zV z(n);iota(z zz z zS 1);ZP bi>eW;zJ bl(z,eW,qp)Ye p zD at Ze zZ for(Zq b:eW)za x:b.v){at Zc=++p;Y2[p]=x;}zb p!=n zg zP zM at Zc<Zb l||at Zc>Zb r)F dJ(q,qp)YZ Zb suc)zb at Zc>=at Zf zg}q.qI zm zy}qu dL(zM n<20)F;ad z zG jf(z,zh+.028)&&z.c<=B){qo=z;qR(zl}}

J main(){read zm am.c=ZV 62;construct(0. z5 n>1){ZE 65536 ZC)g6 Za=log((i+.5)/65536.);ZE 8&&(!aj||i<2)ZC)construct(fD()*.25 z5!aj)SP::dL zm zJ aj){dP::fV zm construct(0.,qn);zJ aj){qo=am;gE(bU*.8 zl zJ aj)hF::aC(bU*.81 z5!aj)iU::fu(bU*.26);zJ aj)iR::find(bU*.68 zl qo=am;qG zm zJ aj)eN(zh,bU,qn)Zj aj Yp+.002<bU){iV::fu zm ZH h9(Q+n*85000.);X fr=.09;ff zm X a2=zh;eN(a2,a2+(bU-a2)*fr,Y);fR(bU z5 bo::f7&&bo::bQ zv>ab zv){ab=bo::bQ;ae=ab.qe(zl}}zw res=aj?(TH_BANK==1?bn::dt(ab):ab):am;

YR)printf("%d%c",res.a Za," \n"[i==n]zl
