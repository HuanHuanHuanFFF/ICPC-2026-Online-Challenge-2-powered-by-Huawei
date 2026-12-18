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
#define Zl *(pp[b]-pp[a])-zX po[b]-po[a]
#define Zm [b]
#define Zn [0]
#define Zo ze za
#define Zp qb qe&
#define Zq =read zm
#define Zr ;za
#define Zs +1.e-13
#define Zt zA zb
#define Zu long long
#define Zv bitset<N>
#define Zw =[&]
#define Zx ;ll
#define Zy .clear zm
#define Zz zF<=n/8 zL za k zo k<256 zd k zt i=j*8+zi k
#define ZA =qn;
#define ZB a2=zh zG a2>=qo
#define ZC zd i
#define ZD -1;
#define ZE zE<
#define ZF j-1
#define ZG za s ze s<=
#define ZH qp=ac;qG zm
#define ZI qe&
#define ZJ out.
#define ZK <-zY S/2
#define ZL za k ze k
#define ZM [h]
#define ZN 1<<
#define ZO za y
#define ZP qc<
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
#define Z1 ;qe
#define Z2 +1;
#define Z3 zI zo j<
#define Z4 d9()&
#define Z5 [z]
#define Z6 J x,J y
#define Z7 D>0?
#define Z8 ;qg
#define Z9 ;i++
#define Ya make_unique<array<array<iL,2>,N
#define Yb [a]
#define Yc ;ql
#define Yd zg J
#define Ye zd k
#define Yf u.b=u.
#define Yg st.
#define Yh qb J
#define Yi as zQ as,
#define Yj am.a
#define Yk [d]
#define Yl ={},
#define Ym ,i,s,j
#define Yn ((p1>p0)<<1)|((e3>e2)&(p1>p0))
#define Yo &&zh
#define Yp zv a,
#define Yq zt y=
#define Yr zl zb
#define Ys zK i=
#define Yt qz zb
#define Yu J i,J
#define Yv qp.
#define Yw bX+l,bX+p z1 ff
#define Yx ;random^=random
#define Yy *aa
#define Yz zp[i+1]
#define YA zE zc i
#define YB be<Y>(af,af+t,af+u);qz za u
#define YC <=qo zd
#define YD p[a+1]
#define YE n+1-
#define YF bP>0?
#define YG all.cf
#define YH =i;
#define YI ;j++
#define YJ *p=zp
#define YK *64+qs
#define YL !as zD J qo zQ
#define YM zG!
#define YN template<qg reverse>qi qu
#define YO beta*max(-250000,zf 0,qL)
#define YP +=100.*(exp(ae)-exp(a7))/
#define YQ ze J
#define YR zH i
#define YS qi J
#define YT bW::
#define YU aX::
#define YV ;qk
#define YW .an
#define YX zu zb
#define YY zt j=
#define YZ zK y:
#define Y0 qo-qt
#define Y1 q.qB=v-bE
#define Y2 q.a
#define Y3 k-1
#define Y4 f.qO.
#define Y5 eD*jitter
#define Y6 J a,J
#define Y7 +n z1
#line 16 "TutorHarbor-pass1.cpp"
#define F return
#define J int
#define X double
#define Y false
#define qa continue
#define qb const
#define qc vector
#define qd namespace
#define qe auto
#define qf value
#define qg bool
#define qh push_back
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
#define zp qp.a
#define zq .qw()
#define zr )qa;
#define zs __builtin_popcount(
#define zt ){J
#define zu ;}}
#define zv qb ad&
#define zw i){
#define zx F qn;
#define zy .qx(),
#define zz .qf()
#define zA ));
#define zB .000002*
#define zC X qo){
#define zD )qm;
#define zE za i ze i
#define zF za j ze j
#define zG ;zb
#define zH za zk zc
#define zI za j
#define zJ zb!
#define zK ;za
#define zL zd j)
#define zM ){zb
#define zN zd zw
#define zO zh>=qo zg
#define zP za x zo x zc x
#define zQ =zf
#define zR .set(
#define zS =0,
#define zT .qo(),
#define zU t zo t zc t
#define zV qc<J>
#define zW .empty()
#define zX ll(
#define zY ab::
#define zZ ={};
#define z1 +1,
#define z2 +1)
#define z3 zI zo j zc j
#define z4 zH zw
#define z5 )zG
#line 16 "TutorHarbor-short.cpp"
qN qd std;qN ll=Zu;qy J N=508;X bS=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qd hE{char eV[ZN 16];zn 0,y ze YS qr(zM x>=y){x ze y=(J)fread(eV,1,qD eV,stdin z5!y)F 0;}F eV[x++];}ll read(qg f=Y zt c=qr zm ql(c<=32&&c)c=qr zm ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yr f zt k=1000;a*=k zG c=='.'){c=qr zm ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zu uint64_t dJ=14536031621304249141ULL;qi uint32_t d9(){dJ^=dJ<<7;dJ^=dJ>>9;F(uint32_t)dJ;}YS aT(J n){F J((uint64_t(d9())*n)>>32 zl qi X fA(){F(d9()+.5)*0x1p-32;}qk aO{J g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qk eJ{J l,r,o,p;zV aV,suc;};J n,m Zx B,dM;X bB;eJ V Ze;J Q;aO E Ze Ze;J b2 Ze,nt;Zv b6 Ze,aK Ze;J dl Ze YV ad{J a Ze zZ ll c YQ g zS e ze qu qI(){c=dM;g=Q;e ze ll o ze ZU a Za;c+=o*Zb p;o+=Zb o;aO s=E[a[ZQ]]Zc;g+=s.g;e+=s.e zu X qf()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bB-zB e zu qp,ac,am;X ae=-1e60 Z8 aj=Y;qu read(){qN hE::read;n Zq ll L Zq B Zq bB=1./B;z4 Q+=read(1);eJ&h=V Za;h.o Zq h.p Zq dM+=L*h.p+read()*h.o;}YR)z3)E Za Zd.g=read(1);YR)z3)E Za Zd.e=read(1);m Zq za zk<=m ZC zt u=read(),v Zq V Zk.suc.qh(v);V[v].aV.qh(u zl J cnt Ze;z4 V Za.l Zq V Za.r Zq zJ(cnt Za=(J)V Za.aV zq))b2[nt++]YH}ZE n zN zn b2 Za;Zb l zj Zb l,1+(J)b6 Zc.qj(zA ZO:Zb suc){V Zf.l zj V Zf.l,Zb l z2;b6 Zf|=b6 Zc;b6 Zf Zc=qn YM--cnt Zf)b2[nt++]=y zu
za i=n ZD i ZZ--zw zn b2 Za;Zb r zQ Zb r,n-(J)aK Zc.qj(zA ZO:Zb aV){V Zf.r zQ V Zf.r,Zb r-1);aK Zf|=aK Zc;aK Zf Zc ZA}++dl[Zb r]zu qu qR(){zb Yv c<am.c)am=qp zG Yv c<=B){X v=Yv qf Zi v>ae){aj ZA ac=qp;ae=v zu}qd dN{qk hw{J u,d8 Zx e8;}YV Cut{ZP hw>dP[N+2];J fe[N+2],ct[N+2],q[N+2];qT qy J S zS T=N;qu dm(Z6,ll as){dP Zc.qh({y,J(dP Zf zq),as});dP Zf.qh({x,J(dP Zc zq)-1,0}zl qg bfs(){qY(fe,0,qD fe);fe Zn zo q Zn YQ h zS t zo ql(h<t){zn q[h++];for(ZI a:dP Zc)zb a.e8>0&&!fe[a.u])fe[a.u]=fe Zc z1 q[t++]=a.u;}F fe[T];}ll push(J x,ll as){zb x==T)F as zK&k=ct Zc;k<(J)dP Zc zq Ye){hw&a=dP Zc Zg zG a.e8>0&&fe[a.u]==fe Zc z2{ll z=push(a.u,zf as,a.e8 Zt z>0){a.e8-=z;dP[a.u][a.d8].e8+=z;F z zu}fe Zc ze F 0;}qu fs(){ql(bfs()){qY(ct,0,qD ct)Yc(push(S,ZV 60)>0){}}}};Cut gu;J c4 Ze,cX;X pr Ze;qu fu(ZX s){ll O zS P=0 zd cX Zr x:s)O+=Zb o,P+=Zb p,c4 Zc=cX,gu.dP Zc.clear Zi s zq>1){gu.dP Zn Zy gu.dP Ze Zy za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gu.dm(0,x,z);Yt z<0)gu.dm(x,N,-z)YZ Zb aV)zb c4 Zf==cX)gu.dm(x,y,ZV 58 zl gu.fs zm zV a,b zK x:s)(gu.fe Zc?a:b).qh(x);zJ a zW&&!b zW){fu(a);fu(b);F zu X f=5.*P/(O+5.*P)zK x:s)pr Zc=f;}qu fS(){zV all(n);iota(all zy all zT 1);fu(all zl}qg jl(J l,J r,zC J k=r-l+1 zG k<2||k>20 Yd id Ze Yl pr[21]Yl ok[21]zZ J a[21];ZE k zN zn zp[l+i];a Za=x;id Zc=ZN i;}ZE k zN zn a Za YZ Zb aV)pr Za|=id Zf Z0 k zL zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZN i;}
Yh L=ZN k;qy ll gr=ZV 61;qT ll f[ZN 20];qT J f5[ZN 20];qT qq char cx[ZN 20];fill(f z1 f+L,gr);f Zn ze f5 Zn Zo s ze s<L-1 zd s)zb f[s]!=gr zM(s&8191)==0 Yo>qo Yd v=ok[zs s)]&~s Yc(v YY zi v);v&=v-1 zG pr Zd&~s zr J t=s|(ZN j);eJ&h=V[a Zd]Zx g=f[s]+zX f5[s])*h.p zG g<f Zh){f Zh=g;f5 Zh=f5[s]+h.o;cx Zh=j zu}zb f[L-1]==gr Yd z=L-1 Ys r;i>=l;--i YY cx Z5;z^=ZN j;zp Za=a Zd;}zx}qu gA(X qo zt hb zS l zo za zk<=n Yo<qo zN hb zj hb,V[zp Za].r)Zj hb==zw jl(l,i,qo);l=i+1 zu Yv qI zm qR(zl qd bi{qN Bits=Zv;qN U=uint64_t YV Lot{U free[8]{},aH YQ qr Ze,qK Ze,qU zS a3 zS qB ze qu open(){qr Zn zo za zU){qr Zh=t Z2 qK Zh=t ZD J q=t>>6;free[q]|=U(1)<<(t&63);aH|=U(1)<<q;}qK[n+1]=n;}qu put(J x){J q=x>>6;U ay=free[q]&(~U(0)<<(x&63 zA zJ ay){U qv=aH&(~U(0)<<(q+1 zA zJ qv){qU=n Z2 F;}q=qs(qv);ay=free[q];}J j=q YK(ay);free[q]^=ay&-ay YM free[q])aH^=U(1)<<q;qU zj qU,j z5 j<=a3){--qB zG j==a3)a3=qK Zd;}qr[qK Zd]=qr Zd;qK[qr Zd]=qK Zd;}J qt(J d zM d<=0)F 1 Yc(qB<d)++qB,a3=qr[a3]Yc(qB>d)--qB,a3=qK[a3];F a3+1 zu;Bits bH(Yh*eu,J k zM k<1||k>n)F{};J l=1,r=YE k;Bits ia,aV,dE;ZE k zN zn eu Za zG ia Zc||aV Zc)F{};l zj l,Zb l-i);r zQ r,Zb r-i z5 l>r)F{};ia zR x);aV|=b6 Zc;dE|=aK Zc;}aV&=~ia;dE&=~ia zG(aV&dE).any())F{};J bs Ze{},link Ze{};YR)zJ ia Za zM aV Za)l zj l,V Za.l z2 zG dE Za)r zQ r,V Za.r-k);J d=aV Za?1:V Za.r;link Za=bs Yk;bs Yk YH}zb l>r)F{};Lot p;p.open zm J m zS delta Ze{}zK b zo b zc b){
zI=bs Zm;j;j=link Zd){p.put(dE Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YM m||p.qU<h zr
#line 77 "TutorHarbor-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YM v&&t>=l)ans zR t zl F ans zu qd hB{qy J K=20;qN U=qq;J qV Ze,qS Ze,cV Ze Ze,c7 Ze[K],c9 Ze[K],az Ze,c0 Ze Zx ar,eR,iW;J width Z8 gf(zC z4 zJ(i&31)Yo>qo zg qe bH=bi::bH(&i,1 z5 bH.none()Yd a=1,b=n Yc(!bH Yb)++a Yc(!bH Zm)--b;qV Za=a;qS Za=b;}fill(dl,dl Y7 0);z4 V Za.l=qV Za;V Za.r=qS Za zd dl[qS Za];}zx}ll ei[K][2][1024];qi ll at(J s,J c,J j){F cV[c7[s][c]][c7[s]Zd];}qg bl(zC width YQ id Ze Yl qW Ze Yl used ze fill(az,az Y7 0);fill(c0,c0 Y7 0)zK zU){zP)zb Zb l==t zt h=zi~U(used Zt h==K){width=K Z2 F Y;}width zj width,h z2;id Zc=h;used|=ZN h;zI=t;j<=Zb r zL c7 Zd ZM=x;c0[Zb r]|=ZN h;}az Zh=used;used^=c0 Zh;}zb zh>qo||!width zg ll lower=dM;YR)Z3 i zL{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ac=(aK Za Zd||V Za.r<=V Zd.l)?u:(aK Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ac;cV Za Zd zj 0,u-ac);cV Zd Za zj 0,v-ac Yr lower>B zg Yh qw=ZN width,ay=width/2,lo=ZN ay,hi=qw>>ay;J cB[K+1]Yl bm zS fV ze zV key(qw)Z0 qw zL key Zd=cB[zs j)]++zK zU){fV+=zs c0 Zh);qW Zh=bm;bm+=cB[t-fV];}zb zh>qo zg qy ll gr=ZV 61;ZP qq char>dV(bm);ZP ll>al[]={ZP ll>(qw,gr),ZP ll>(qw,gr)};zV aH[2];al Zn Zn=lower;aH Zn.qh(0)zK zU zM zh>qo Yd a=(t-1)&1,b=1-a;aH Zm Zy ll constant[K]zK h ze h<width zd h)zb az Zh>>h&1){zn c7 Zh ZM,q Zo y:Zb aV)zb V Zf.r>=t)q|=ZN id Zf;c9 Zh ZM=q Zx z ze z3)zb V Zd.r>=t)z+=cV Zc Zd;constant ZM=z;Z3 lo zL ei ZM Zn Zd=ei ZM Zn[j&(ZF)]+at(t,h,zi j zA
Z3 hi zL ei ZM[1]Zd=ei ZM[1][j&(ZF)]+at(t,h,ay+zi j)zl za s:aH Yb){zJ(++ar&8191)Yo>qo zg ll qf=al Yb[s];al Yb[s]=gr;J ai=az Zh&~s,cT=ai&c0 Zh zG cT zM cT&(cT-1)zr ai=cT;}ql(ai){J h=zi ai);ai&=ai-1 zG c9 Zh ZM&~s zr J qr=(s|(ZN h))&~c0 Zh zd eR Zx v=qf+constant ZM-ei ZM Zn[s&(lo-1)]-ei ZM[1][s>>ay]zG v>B){++iW;qa;}zb v>=al Zm[qr]zr zb al Zm[qr]==gr)aH Zm.qh(qr);al Zm[qr]=v;dV[qW Zh+key[qr]]=h YX aH Zm zW zg}ad q=qp;J s Zo i=n;i;--i zt h=dV[qW Za+key[s]];Y2 Za=c7 Za ZM;s=(s|c0 Za)^(ZN h zl q.qI Zi s||q.c!=al[n&1]Zn||q.c>B Yd qB Ze zZ ZU Y2 Za YM x||x>n||qB Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ qB Zf zg qB Zc YH}qp=q;qR zm zx}qu aC(zC zJ gf(qo))F;qp=am;gA(qo z5!aj)bl(qo zl}X ba Ze;qu construct(X cD,qg iso=Y zt cnt Ze,rem Ze zZ X iK Ze Zx O Ze,P Ze Ys n ZD i ZZ--zw zn b2 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qw zm ZI s=Zb suc Zj s zq>1)sort(s zy s zT[&](Yu j){F O Za*P Zd<O Zd*P Za;})Zr y:s)zb V Zf.aV zq==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}ba Zc=iK Zc=5.*P Zc/(O Zc+5.*P Zc)+cD*(fA()-.5 z5 iso)iK Zc=dN::pr Zc+cD*(fA()-.5);rem Zc=dl Zc;}za zU zt aw=t,q ze ql(aw<n&&(q+=rem[aw])<aw-t z2++aw;X key=-1.e80;J x ze z3)zJ cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&iK Zd>key){x=j;key=iK Zd;}
#line 118 "TutorHarbor-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bC Ze,bb Ze;J sl Ze,sr Ze;aO cQ Ze;J gB Ze;YS le(J x){J v=bC Zc zG v)F v;v=Zb l YZ Zb aV)v zj v,ix Zf z2;F bC Zc=v;}YS ri(J x){J v=bb Zc zG v)F v;v=Zb r YZ Zb suc)v zQ v,ix Zf-1);F bb Zc=v;}qi qu bF(J l,J r,qg qG=Y zt*a=zp Ys l;i<=r zN zn a Za;eJ&h=V Zc;ix Zc YH po Za=po[ZQ]+h.o;pp Za=pp[ZQ]+h.p;sl Za=i-h.l;sr Za=h.r-i;cQ[ZQ]=E[a[ZQ]]Zc;zJ qG){za u:h.aV)bb Zk Zo u:h.suc)bC Zk ze}}cQ[r]=E[a[r]][a[r+1]];}qu qG(){qY(bC,0,qD bC);qY(bb,0,qD bb);bF(1,n,qn zl qi qg shift(J b,J c,J d){zJ d)zx J*z=d>0?sr:sl;J h=abs(d);zI=b Z2 j<=c zL zb z Zd<h zg zx}qi qg jz(Y6 b,J d){zb b==a z2 F ri(zp Zm)>=d Ys b;i>a;--zw zb sr Za<d-b zg zI:V[zp Za].suc)zb ix Zd>b&&ix Zd<=d zg}zx}qi qg d8(Y6 c,J d){zb c+1==d)F le(zp Yk)<=a+1 Ys c Z2 i<=d zN zb sl Za<c-a zg zI:V[zp Za].aV)zb ix Zd>a&&ix Zd<=c zg}zx}qk cH{J a,b,c,d Zx dc;aO dx;qi qg ok()qb{zb b==c zM b-a<=d-c)F jz(a,b,d)&&shift(c,d,a-b);F d8(a,c,d)&&shift(a,b,d-c zl F jz(a,b,d)&&d8(a,c,d)&&shift(b,c,d-c-(b-a)zl qi qu gW(zt YJ zG b==c){dx=E[p Yb][p[b+1]]+E[p Zm][p[d+1]]+E[p Yk][YD]-cQ Yb-cQ Zm-cQ Yk;dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm ZS{dx=E[p Yb][p[c+1]]+E[p Yk][p[b+1]]+E[p[c]][YD]+E[p Zm][p[d+1]]-cQ Yb-cQ Zm-cQ[c]-cQ Yk;dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm)+ZT Yk-po[c])*(pp[c]-pp Zm)-ZT[c]-po Zm)*(pp Yk-pp[c]zl}qi qu apply(zt YJ;zn b-a,y=c-b,z=d-c;
zJ y zM x<=z){qQ(gB,p+a z1 x*4);memmove(p+a z1 p+b z1 z*4);qQ(p+a+z z1 gB,x*4 ZS{qQ(gB,p+b z1 z*4);memmove(p+a+z z1 p+a z1 x*4);qQ(p+a z1 gB,z*4 zl}Yt x==z){za zk<=x ZC)swap(p[a+i],p[c+i]ZS{qQ(gB,p+a z1 x*4);qQ(gB+x,p+c z1 z*4);memmove(p+a+z z1 p+b z1 y*4);qQ(p+a z1 gB+x,z*4);qQ(p+c+z-x z1 gB,x*4 zl Yv g+=dx.g;Yv e+=dx.e;Yv c+=dc zG y&&x==z){J u=po Zm,v=pp Zm;bF(a z1 b);u=po Zm-u;v=pp Zm-v zK k=b Z2 k<=c Ye){po Zg+=u;pp Zg+=v;}bF(c z1 d);}qz bF(a z1 d zl};X aa zo J gg Ze,hp Ze Ze;qu h5(X aq){X s zS s2 YQ qj ze z4 qe h Zw(J j){F E Za Zd.g-aq*zB E Za Zd.e;};J t ze z3)zb i!=j&&!b6 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r z2{zb aK Za Zd&&(aK Za&b6 Zd).any()zr hp Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hp Za,hp Za+t,[&](Z6){F h(x)>h(y zl);gg Za=t;}zb qj)aa zj 50.,sqrt(max(0.,s2/qj-(s/qj)*(s/qj)))zl YS cZ(J h zt t=Z4 7 Zj t<2)F h zG t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aT(h zl YS length(){F 1+zi(Z4 0x3fff)|0x4000 zl qi qg gd(cH&u,J fY){J i=1+aT(n),x=zp Za zG fY<4){qg iY=Z4 1;J h=iY?ri(x)-i:i-le(x z5 h<1 Yd j=1+aT(cZ(h Zt iY){u.a=i ZD Yf c YH u.d=i+j;}qz{u.a=i-j ZD Yf c=i ZD u.d YH}zb fY>=2&&j>1){zb iY)u.c=u.d ZD qz Yf a+1 zu Yt fY<8 zM i==n Yd j=i+1+aT(cZ(n-i zA u.a=i ZD u.d=j Zj fY<6 zM Z4 1)u.c=u.b zQ i+length()-1,ZF);qz Yf c zj i,j-length()ZS{J l=length(),r=(Z4 1)?l:length Zi l+r>j-i+1 zg Yf a+l;u.c=u.d-r zu qz{J k=gg Zc YM k Yd v=hp Zc[aT(zf k,8+aT(48)))];J j=ix[v]zG i+1==j zg
J t=length Zi i+1<j zM Z4 1){u.a YH Yf c=j ZD u.d zQ n,j+t-1 ZS{u.a zj 0,i-t);Yf c YH u.d=ZF zu qz{u.a=j ZD u.d YH Yf c=(Z4 1)?zf ZQ,j+t-1):max(j,i-t zl}zx}ll iB zS h2 zS fK ze qd bo{ad bc,fq,cg Z8 dK=Y,f4=Y,cp=Y;}X g2[65536];qu eL(X qt,X aD,qg al){zJ(aD>qt))F;X dX=al?2.5e8:aa*.65;X fx=al?4e4:aa*.038 zK hN ze zd hN){X f=(zh-qt)/(aD-qt z5!(f<1.)zD zJ al&&!bo::dK&&f>=.50){bo::bc=qp;bo::dK ZA}X T=dX*pow(fx/dX,f)zK k ze k<4096 Ye){cH v zd iB YM gd(v,aT(al?8:12))||!v.ok())qa zd h2;v.gW zm zJ al&&Yv c+v.dc>B zr X eY=al?-X(v.dc):v.dx.g-max(Yv g,1000)*(zB v.dx.e+v.dc*bB)Zj eY<0&&eY<T*g2[Z4 65535]zr v.apply()zd fK;qR Zi al&&aj)F zu}alignas(64)J W Ze Ze,aM Ze;X aq;qd hG{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zx y0 Ze Ze;qu load(){za x zo x<=n;x++zt a zS b ze ll z Zo zk<=n Z9)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zj b6 Zc Za||V Za.r<=Zb l){++a;}qz zJ aK Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zQ a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yb=z Zr t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll iU(Z6){J a zj lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z5 a>b)F ZV 55 Yc(a<b zt t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z2 qz b=t;}J d=aK Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Yb+y0 Zf[a+1]-d zl}J wk Ze Ze;qu gs(){aq zj Yv g,1);J u Ze Yl v Ze zZ qT qg good Ze Ze;zP)za t ze t<gg Zc zd t)good Zc[hp Zc Zh]ZA
za x ze x zc x)ZO ze y zc y)W Zc Zf=E Zc Zf.g-lround(zB aq*E Zc Zf.e);hG::load zm za x zo x<=n;x++)zF<gg Zc YI Yq hp Zc Zd;wk Zc Zf=lround(zf aa*.47,hG::iU(x,y)*(aq*bB*.22)zA W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zP zt a Ze,t Zo y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA u Zc=a ZM zu ZO zo y zc y zt a Ze,t ze zP)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA v Zf=a ZM zu}u Zn=-accumulate(v z1 v Y7 0)/n;v Zn=-accumulate(u z1 u Y7 0)/n zK x ze x zc x)ZO ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cD[8192];qi X jitter(){uint32_t u=d9(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cD Zd;}Zu cJ,eh,imps,aA;J ed[11]Ze,f0=760,fw=97,i2 zo

qu fc(){za h ze h<=10 zd h)zP)ed ZM Zc=h==10?n:zf n,2+J(f0*(.22+h*.17)/x)zl J dQ=1,fL=645,aG zS eN=5;X eO=.16,gM=.395 Zx eM zS eP zS eQ ze qk Arm{J floor Ze,qr Ze,ho Ze,ok Ze;}fM,gN;qd bW{J dC=7,qP=99,capacity=3;X bQ=.85,cS=.10,dz=0.,bf=.95 Zx e4,fl,i6,iV,f8 YV hC{J qj zS x[3],y[3];J ct(J j=0)qb{F j>=qj?-1:ix[x Zd];}J du(J j=0)qb{F j>=qj?0:max(0,-W[x Zd][y Zd]zl X g9()qb{qe v Zw(J zw F qX(du(i)-cS Yy,0.,bf Yy zl;F bQ*v(0 zl qg apply(qb cH&q,J&p zt*a=zp;J r[7],m zS qK=ZD qe key Zw(J j){F aM[a Zd];};ZE qj ZC zt z=ix[x Za]zG a[z+1]==y Za){++i6;r[m++]=z zG qK<0)qK=z;}qz++iV;}qg aP=qK>=0&&key(qK)+dz Yy<zf 0,key(p Zt aP){++fl;p=qK;}r[m++]=Y2;r[m++]=q.d;r[m++]=Y2+q.d-q.b zG q.b!=q.c)r[m++]=Y2+q.d-q.c;qj ze ZE m zN J z=r Za,v=key(z z5 z==p||v>=-cS Yy zr J j=qj zG j==capacity&&aM[x[ZF]]<=v zr zb j==capacity)--j;qz++qj Yc(j&&aM[x[ZF]]>v){x Zd=x[ZF];y Zd=y[ZF];--j;}x Zd=a Z5;y Zd=a[z+1]zd e4;}F aP zu;}qd ab{qy J S=ZN 23;J a2,ih[2]={51,51},bw[2];X hh[2]={.30,.08};YS code(J x){F(S/2-x)>>23;}YS ju(J zw F i!=a2;}YS h4(J&a,J&b,J&c,J&d,J m zt r=code(m),az=ju(r z5!bw[az])F-1 Zj m==a)a+=r*S;Yt m==b)b+=r*S;Yt m==c)c+=r*S;qz d+=r*S;F az;}qk hA{J*where,qC;}YV hx{hA a[512];J used ze qu c4(J&x,J d){a[used++]={&x,x};x+=d;}qu iE(J b=0){ql(used>b){qe[p,v]=a[--used];*p=v zu qu dE(J&x zM x<-S/2 zt r=code(x),k=ju(r);c4(x,r*S);c4(bw Zg,-1 zl}};}qk eK{J f[3],g[3],g5;X bA=0.,bz=0.,dZ,as Z8 av;qu cU(qb YT hC&wait,qg jq,J k=0){
g5=wait.qj;ZE 3 zN f Za=wait.ct(i);g Za zQ 250000,wait.du(i)zl av=(YT dC&2)&&(YT qP<0?g5||k<-1-YT qP:k<YT qP);bz=jq?YT bQ:0.;dZ=YT cS Yy;as=YT bf Yy;bA=beta*max(g Zn+bz*qX(g[1]-dZ,0.,as),bz*as)+.01;}qi X dm(Y6 b,J c,J d,Z6,J z,J t=0 zt qK[2]Yl s ze ZE g5&&s<2 zN J h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qK[s++]=g Za;}J j zQ x,y),k zQ z,t),l zj j,k),m zQ max(x,y),max(z,t zA J jC=qX(-zf j,k),0,250000),jq=qX(-zf l,m),0,250000);J p zj{jq,zf qK Zn,jC),qK[1]});F beta*(max(0,qK Zn-jC)+bz*qX(p-dZ,0.,as)zl J af;X beta,eD,dU;X ao,qH;cH qO,bp;J qr,aE;qi qu c6(X h,Y6 b,J c,J d,J nx){zb h>ao){qH=ao;bp=qO;aE=qr;ao=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qr=nx;}qz{qH=h;bp.a=a;bp.b=b;bp.c=c;bp.d=d;aE=nx zu YN be(Y6 b,J d){++aA;J YJ;zn W[p Yb][p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yk][YD];J qL zQ x,zf y,z)),aB=-1 zG qL ZK){J jr ze aB=zY h4(x,y,z,jr,qL);qL zQ x,zf y,z Zt aB<0||qL ZK)F;}ll dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm z5 Yv c+dc>B)F;X h=x+y+z-aM[p Yb]-aM[p Zm]-aM[p Yk]-YO)-dU*dc+Y5 Zi aB>=0)h-=zY hh[aB]Yy zG av&&h>qH-bA)h+=dm(a,b,b,d,x,y,z)Zj h>qH)c6(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b zl YN eZ(Yu j){++aA;J YJ;zn W[p[ZQ]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[ZF]][p Za],t=W[p Za][p[j+1]];J qL zQ zf x,y),zf z,t)),aB=-1 zG qL ZK){aB=zY h4(x,y,z,t,qL);qL zQ zf x,y),zf z,t Zt aB<0||qL ZK)F;}
ll dc=ZT Zd-po Za)*(pp Za-pp[ZQ])-ZT Za-po[ZQ])*(pp Zd-pp Za)+ZT Zd-po[ZF])*(pp[ZF]-pp Za)-ZT[ZF]-po Za)*(pp Zd-pp[ZF]z5 Yv c+dc>B)F;X h=x+y+z+t-aM[p[ZQ]]-aM[p Za]-aM[p[ZF]]-aM[p Zd]-YO)-dU*dc+Y5 Zi aB>=0)h-=zY hh[aB]Yy zG av&&h>qH-bA)h+=dm(ZQ,i,ZF,j,x,y,z,t)Zj h>qH)c6(h,ZQ,i,ZF,j,qL==x?ZQ:qL==y?i:qL==z?ZF:j zl template<J bP>YS gq(Arm&f,Yh*aw,J iz){qb zn YF af:n-af,qJ=n-x;J YJ;J ik Ze,eT Ze,cF Ze,in Ze;J gC=n,gY=n,ho=n Zr t zo t<=qJ zd t zt i=x+t,j=YF i:YE i;J a=YF i:n-i,b=af;J jk=YF W[p Zm][YD]:W[p Yb][p[b+1]];J bs=YF W[p Yb][p[b+1]]:W[p Zm][YD];f.ok Zh=jk-(aM[p Yb]/2)>=iz;in Zh=bs-(aM[p Yb]/2)>=iz;J qV=YF sl Zd:sr Zd,qS=YF sr Zd:sl Zd;ik Zh=gC zQ gC,qS);f.floor Zh=gY zQ gY,qV);J z=qV YZ(YF V[p Zd].aV:V[p Zd].suc)){J s=(YF ix Zf:YE ix Zf)-x zG s>0)z zQ z,s-1);Yt bP<0)ho zQ ho,-s zl eT Zh=z Zj bP<0)f.ho Zh zQ ho,gY zl J b2 zS bJ=qJ z1 qr=qJ z1 qj YQ cd Ze zK t=qJ;t>=1;--t){f.qr Zh=qr zG f.ok Zh)qr=t;cd Zh=bJ zG in Zh)bJ=t;}f.qr Zn=qr zK t=qJ ZD t>=1;--t){zb eT[t+1]<t)cF[b2++]=t Z2 ql(b2&&eT[cF[b2-1]]>=t)--b2;J qo zQ t+zf ik Zh,aw Zh),b2?cF[b2-1]-1:qJ);qj+=qo-t zG f.ok Zh){zb bP>0)za u=t Z2 u YC u)YB=t Z2 u YC u)be<qn>(af-u,af-t,af ZS{zb bP>0)za u=cd Zh;u<=qo;u=cd Zk)YB=cd Zh;u<=qo;u=cd Zk)be<qn>(af-u,af-t,af zl}F qj;}qi qu e7(Yh*aw zt iz=J(-aa*(eO+fA()*(gM-eO)zA
++eM Zx qC=aA;J qj=gq<1>(fM,aw,iz);qj+=gq<-1>(gN,aw,iz);J as=n-af Zr t zo t<=af zd t){Yi gN.ho Zh)Yc(as&&fM.floor[as]<t)--as zG YL aw Zh,as);qj+=qo zG gN.ok Zh){za u zo u YC u)be<Y>(af-t,af,af+u ZS za u=fM.qr Zn;u<=qo;u=fM.qr Zk)be<Y>(af-t,af,af+u zl aG=(aG*15+qj)/16;eP+=aA-qC;eQ+=qj;}qu scan(){qH=ao=-1e100;Yh*aw=ed[aT(1000)<i2?10:aT(10)];qb zn af;J YJ zG aT(100)<fw){za i zj 1,x);i<=zf x z1 n)ZC zt l=le(p Za),r=ri(p Za);zI=l;j<=r zL{zb j<ZQ zM ri(p Zd)<i zr eZ<qn>(j,i Yr j>i+1 zM le(p Zd)>i zr eZ<Y>(i,j zl}}}zb dQ==2||(dQ&&aG>=fL&&aT(100)>=eN)){e7(aw);F;}ll cx=aA;J as=n Zr b=x Z2 b<n zd b){Yi sr Zm z5 YL b+zf as,aw[b-x]),n)Zj le(p[b+1])>x+1 zr be<Y>(x,b,b z2 zK d=b+2;d YC d zM sl Yk<b-x zD qg bad=Y;zI:V[p Yk].aV)zb ix Zd>x&&ix Zd<=b){bad ZA qm;}zb bad zD be<Y>(x,b,d zl}as=n Zr b=x ZD b>0;--b){Yi sl[b+1]z5!as zD J beg zj b-zf as,aw[x-b]),0 z5 ri(p Zm)<x zr be<qn>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a+1]<x-b zD qg bad=Y;zI:V[YD].suc)zb ix Zd>b&&ix Zd<=x){bad ZA qm;}zb bad zD be<qn>(a,b,x zl}as=n Zr a=x ZD a ZZ--a){Yi sr[a+1]);zI:V[YD].suc)zb ix Zd>x)Yi ix Zd-x-1 z5 YL n,x+zf as,aw[x-a]zA za d=x Z2 d YC d zM sl Yk<x-a zD be<Y>(a,x,d zl}aG=(15*aG+J(aA-cx))/16 zu;J cr=36,ew=9,dg=6 Zx ep zS eo zS ds YQ bu=3,dI=100 Zx il,ij,hc,rok;template<J D>qg bx(eK&f,qb cH*aC=nullptr){qb zn Z7 f.af:n-f.af;J YJ;
qe az=[](J zw F Z7 i:YE i;}Z1 node Zw(J zw F p[az(i)];}Z1 aq Zw(Yu j){F Z7 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Z1 rm=[](J zw F Z7 sr Za:sl[YE i];}Z1 lm=[](J zw F Z7 sl Za:sr[YE i];}YV hy{J a,c,v,w;X key;};hy dy[10];J qj ze qe b2 Zw(Y6 c){zJ rm(a z2)F Zj Z7 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=aq(a,c),w=aq(c,a z5 aC zt qL zQ v,w)Zj qL>=-zY S/2||zY code(qL)!=zY a2||!zY bw Zn)F;qL==v?v+=zY a2*zY S:w+=zY a2*zY S zG zf v,w)ZK)F;dy[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZK)F;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y5 Zi qj==dg&&key<=dy[qj-1].key)F;J dW=qj<dg?qj++:qj ZD ql(dW&&dy[dW-1].key<key){dy[dW]=dy[dW-1];--dW;}dy[dW]={a,c,v,w,key};}zG aC){++il;J h[]={aC->a,aC->a+aC->d-aC->b,aC->d}Z0 3 zL za k=j Z2 k<3 Ye){J a=Z7 h Zd:n-h Zg,c=Z7 h Zg:n-h Zd zG(bu==3||x==a||x==c)&&c>=a+2&&c<n)b2(a,c zl}Yt x<n){za c=x+2;c<n zd c)b2(x,c)zK a ze a<x-1 zd a)b2(a,x zl J ml Ze,mr Ze Z8 fC=Y zK u ze u<qj zd u){++eo Z1[a,c,v,w,ignore]=dy Zk;J ja=c-a,hk=a,hi=c zK d=c Z2 d<=zf n,c+cr)zd d){zb lm(d)<ja zD qg bad=Y zG d>c z2 ZO:(Z7 V[node(d)].aV:V[node(d)].suc)){J t=az(ix Zf z5 t>a&&t<=c){bad ZA qm YX bad zD hi=d;}zb hi==c zr ml[c]=mr[c]=n Zr i=c ZD i>a;--zw ml Za zQ ml[i+1],lm(i+1 zA mr Za zQ mr[i+1],rm(i z2 zl J dw=n;J ox=Z7 po[c]-po Yb:po[n-a]-po[n-c];J px=Z7 pp[c]-pp Yb:pp[n-a]-pp[n-c]Zr b=a Z2 b<=zf c-1,a+cr)zd b){dw zQ dw,rm(b zA zJ dw zD
ZO:(Z7 V[node(b)].suc:V[node(b)].aV)zt t=az(ix Zf z5 t<=c)hk zj hk,t Yr hk>b zr J qo zQ{hi,b+dw,b+ja+mr Zm})zK d zj c z1 b+ja-ml Zm);d YC d zM b==a+1&&d==c+1 zr++ds;hc+=aC!=nullptr;J oy=Z7 po Yk-po Zm:po[n-b]-po[n-d];J py=Z7 pp Yk-pp Zm:pp[n-b]-pp[n-d]Zx dc=D*(zX px)*oy-zX ox)*py z5 Yv c+dc>B zr J m=aq(b,d),t=aq(d,b);J qL zQ zf v,w),zf m,t Zt qL ZK zr X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dU*dc-f.beta*max(-250000,zf qL,0))+f.Y5 Zi aC){++rok;z-=zY hh Zn Yy;}zb f.av&&z>f.ao-f.bA)z+=Z7 f.dm(a,b,c,d,v,w,m,t):f.dm(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ao){f.bp=f.qO;f.aE=f.qr;f.qH=f.ao;f.ao=z;fC=qn Zj D>0){Y4 a=a;Y4 b=b;Y4 c=c;Y4 d=d;}qz{Y4 a=n-d;Y4 b=n-c;Y4 c=n-b;Y4 d=n-a;}J where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qr=Z7 where:n-where zu}}zb aC&&fC)++ij;F fC;}qd aX{X out Ze,in Ze,err ze ll ga zS eB ze qk iO{J x,y,w;X qf;};iO fg[128];J qj zS hW=2100,qJ YQ d6 Ze Ze,jv zo X hs=.039,aI=.1,du=.25,gy=.03;qu init(){YA)qQ(d6 Za,W Za,qD W Za zl qu sample(J k,X qf){zn zp Zg,y=zp[k+1];fg[qj++]={x,y,d6 Zc Zf,qf};}qu cN(qg eF){X bq=fg[qj-1].qf Ys qj ZD i ZZ--zw qe[x,y,w,qf]=fg Za zG i+1<qj||!eF){X gap=(bq-qf)*aq;X c1=(-w+out Zc+in Zf z5 c1>aI Yy){X e=qX(gap-c1,-aa,aa)zd ga;err+=abs(e);out Zc=qX((1.-hs*gy)*out Zc+hs*e,-du Yy,du Yy);in Zf=qX((1.-hs*gy)*in Zf+hs*e,-du Yy,du Yy zl}bq zj bq,qf zl qj ze}qu sync(zM eh-qJ<hW)F zd eB;qJ=eh;J x Ze,y Ze;YA)x Za=J(out Za),y Za=J(in Za);
YA)zF zc j)W Za Zd=d6 Za Zd-x Za-y Zd;J YJ;YA)aM[p Za]=W[p Za][p[i+1]]zu qd dk{qy J gH=4096,hD=gH*4,gJ=8192;qN U=uint64_t YV bM{U a[8]{};qu set(J zw a[i>>6]|=U(1)<<(i&63 zl qu gV(J zw a[i>>6]&=~(U(1)<<(i&63)zl qg cf(J i)qb{F(a[i>>6]>>(i&63))&1;}qg aR(qb bM&b)qb{U v ze zF<8 zL v|=a Zd&b.a Zd;F v!=0 zu YV aW{bM an,aN;U aV[16],qM;J d,bs,fF Z8 dn;}YV eI{ll dc;X val;float qB;J qK,hY,k,qr;};aW GA[gH],GB[gH];eI cj[hD],aH[gH];J cC Ze[gH],az[gJ],bk,a5;bM bh Ze,qF Ze,hU Ze,b8 Ze;J gc Ze Ze,cnt Ze;U bU Ze,op Ze,table[64][256];X w Ze Ze,hM Ze,cR,gR,gZ=-1.25,fa=-.22,gamma=-.11,ig=-.016 Z8 d8;J bv=7,ft ze X a6 zS fX=89;X used=0.,i8=.862;J cw=640,ck=120,aw=12,fk zo YS rk(J x){F d8&&x?YE x:x;}ll hj zS g0 zS ip zS ge zS er zS hl ze X bK,br;ad aS;J hm Ze,gx Ze,ic Ze,gb Ze Z8 di=Y;X cn=.285,shift=0.,gP Ze;qu aE(){shift=0. Zr zU){zn aS.a[rk(t)],k=rk(ix Zc);hm Zh=k;gx Zg=t;ic Zg=hm[t-1];gb[hm[t-1]]=k;}gb[hm[n]]ze zE zc zw X v zj cR,w Za[gb Za]);gP Za=v;shift+=cn*(v-hM Za zl}qi X dt(J k,qb bM&r){zn gb Zg;X a=k==n||r.cf(k z2?hM Zg:cR;X b=!x||r.cf(x)?gP Zg:cR;F a+cn*(b-a zl YS gm(qb aW&z,J t,J k){F z.fF+z YW.cf(hm Zh)-(gx Zg<=t zl qu cU(zt YJ;aW&bG=GA Zn;bG zZ bG.dn ZA bG.bs ze aH Zn={0,0.,0.f,0,0,0,-1};a5 zo X q=zB max(Yv g,1);gR zj Yv g,1)*bB;cR=0.;U x=1399123439;zE zc zw qF Za zZ hU Za zZ bh Za zZ b8 Za zZ cnt Za YQ u=p[rk(i)];op Za=d8?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bU Za=x;zF zc j){
J v=p[rk(j)];J r=d8?E[v]Zk.e:E Zk[v].e;w Za Zd=(d8?W[v]Zk:W Zk[v])+lround(zB aq*r)-q*r Zj w Za Zd>=aa*gZ||j==i z2 b8 Za zR j zl hM Za=w Za[i==n?0:i+1];cR+=hM Za;}cR=cR/(n z2+fa Yy;aE zm YR zt u=p[rk(i)];qb eJ&h=V Zk;hU[d8?YE h.l:h.r]zR i);qF[max(d8?YE h.r:h.l,i-ck)]zR i);Zp c9=d8?h.suc:h.aV Zj c9 zW)bG.aN zR i)zK v:c9){J j=rk(ix[v]z5!bh Za.cf(j)){bh Za zR j);gc Zd[cnt Zd++]=i zu bG YW zR i);bG.qM^=bU Za;}aH Zn.val=shift-dt(0,bG YW)zK t=2;t zc t)za q ze q<8 zd q)qF Zh.a[q]|=qF[t-1].a[q];U bm ze z3){zJ(j&31))bG.aV[j/32]=bm;bm+=op Zd;}Zz);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl}qi U qC(qb aW&g,J k zt i=k>>5,b=i*4;qq r=qq(g YW.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aV Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gI{X cn=.41,as=1.25;float bq Ze Ze;qu init(){ZU zp[rk(i)],r=d8?YE Zb l:Zb r Zx ac Zo t=n;t>=i;--t zM t<r&&!bh[t+1].cf(i)){ac+=zX J(op Za))*J(op[t+1]>>32)-zX J(op Za>>32))*J(op[t+1]);ac zj ac,0LL ZS ac ze bq Zh Za=float(cn*zf as Yy,gR*ac)zl}}qi X fv(qb aW&g,J t,J first){zb first>t)F 0.;X q=0. Ys first>>6;i<=(t>>6)zN U ay=g YW.a Za zG i==t>>6)ay&=~U(0)>>(63-(t&63 zA ql(ay){q+=bq Zh[64*i+qs(ay)];ay&=ay-1 zu F q zu qi float iC(){zb bk<=cw)F-1e30f;qE(cj,cj+cw,cj+bk,[](qb eI&a,qb eI&b){F a.qB>b.qB;});bk=cw;F cj[cw].qB;}qg optimize(zC X a7=ae;cU zm gI::init zm aW*av=GA,*qr=GB Zr zU zM zO bk ze float dj=-1e30f zK g ze g<a5 zd g){
zJ(g&255)&&zO aW&z=av[g]zd ip;J f zS ak ze ZE 8 zN U ay=z YW.a Za YM f&&ay)f=i YK(ay);U d=ay&hU Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZD qm;}ak=i YK(d zl}zb ak<0 zr zb t-f>ck zM ak&&ak!=f zr ak=f;}X i0=gI::fv(z,t,f);J d=z.d+z YW.cf(t)Z1 dm Zw(J k){++hj;J nd=d-(k<=t),bd=gm(z,t,k z5 zf nd,bd)>aw)F;U a=qC(z,k)Zx eY=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32);X val=-1e100;J ji=-1 Zr h=z.bs;h ZZ h=aH ZM.qr){++g0;X r=aH ZM.val+w[aH ZM.k]Zg zG r>val)val=r,ji=h;}val-=gR*eY zG z YW.cf(Y3))val+=(1.-cn)*(cR-hM[Y3]);J b=ic Zg zG z YW.cf(b))val+=cn*(cR-gP Zm z5 t==n)val+=w Zg Zn-dt(k,z YW);X jy=di?nd+cn*(bd-nd):X(zf nd,bd zA float ba=val+i0-(k<=t?gI::bq Zh Zg:0.f)+aa*jy*(gamma+ig*jy)Zj fk&&((k==t&&z.dn)||(k==hm Zh&&!z.fF)))ba=1e30f zG ba<dj)F;cj[bk++]={aH[ji].dc+eY,val,ba,ji,g,k,nd}zG bk==hD)dj=iC(zl zG ak){zb z.aN.cf(ak)&&qF Zh.cf(ak))dm(ak ZS{ZE 8 zN U ay=z.aN.a Za&qF Zh.a Za YM ay zr zb gZ>-9.){U iT Zo h=z.bs;h ZZ h=aH ZM.qr)iT|=b8[aH ZM.k].a Za zG i==f/64)iT|=U(1)<<(f&63);ay&=iT;}ql(ay zt k=i YK(ay);ay&=ay ZD dm(k zl}}}zJ bk zg iC zm ge+=bk Zj t==n zD qY(az,0,qD az);a5 Zo h ze h<bk zd h){qe u=cj ZM;J k=u.k;cC Zh ZM=(u.qK<<9)+k;qb aW&z=av[u.hY];bM r=z YW;r.gV(k);U qM=z.qM^bU Zg;J dW=qM&(gJ-1)Yc(az[dW]){ZI a7=qr[az[dW]-1]Zj a7.qM==qM&&!memcmp(&a7 YW,&r,qD r)zD dW=(dW z2&(gJ-1 zl zJ az[dW]){aW&y=qr[a5];az[dW]=++a5;y=z;y.qM=qM;y YW=r;y.fF=gm(z,t,k);y.d=u.qr;y.bs=ZD y.dn=!y.d;y.aN.gV(k);ZE cnt Zg zN
J v=gc Zg Za YM r.aR(bh[v]))y.aN zR v zl za i=(k>>5)Z2 i<=n/32 ZC)y.aV Za-=op Zg;}aW&y=qr[az[dW]-1];u.qr=y.bs;y.bs=h;u.val-=dt(k,r);aH ZM=u;}swap(av,qr zl++er;bK=-1e90;J at=ZD ZE bk ZC)zb cj Za.val>bK&&Yv c+cj Za.dc<=B)bK=cj Za.val,at=i zG at<0 zg ad cG=qp;cG.a[rk(n)]=zp[rk(cj[at].k)]Zr i=n-1,h=cj[at].qK;i;--i zt z=cC Za ZM;cG.a[rk(i)]=zp[rk(z&511)];h=z>>9;}cG.qI Zi cG zz>ae+1e-14){++hl;ac=cG;ae=cG.qf zm br YP(Q+100000*(n-1)zl zx}qg cl=Y;qu fN(X ag){zJ cl&&ag>=.25){aS=ac;cl=qn zu qu final(zC X qx=zh Zj qx+.004>=qo)F;ZH a6=0. YM cl)aS=qp;ZU zp Za;a6+=zf i-le(x),120)+zf ri(x)-i,120 zl a6*=.5/n zG a6>fX)F;X aD=qx+(qo-qx)*(a6>53?.55:.92);X gX=sqrt(480./n)*qX(sqrt((aD-qx)/.49),.25,1.1);J qW=qX(J(cw*gX),64,1800),dB ze X ev=0.;ZE bv zN X a=zh,qV=aD-a Zj qV<.004||dB>=3 zD d8=(i+ft)&1;ZH di=i>=3;cw=qW zG i>=2){cw=qX(J(qW*(.72+fA()*.93)),64,2048);ck=43+aT(137);gZ=-.95-.55*fA zm gamma=-.038-.14*fA zm fa=-.095-.215*fA zm ig=-.004-.018*fA(Yr ev>0 zM qV<ev*74 zD cw zQ cw,J(zf 3000.,qV*.82/ev))zl X c4=ae YM optimize(aD)zD X ef=(zh-a)/cw;ev=ev?.4*ev+.6*ef:ef zG ae>c4+1e-14)dB ze qz++dB;}used+=zh-qx zu qd hI{X qf Ze,hn;X hO(J t){F qX(.83*qf Zh,-.65 Yy,.65 Yy zl qu jc(J t,X qr){X y zj 0.,qr)-max(0,-W[zp Zh][zp[t+1]]);X a=qX(y,-2. Yy,2. Yy);hn+=.0017*(a-hn);qf Zh+=.116*(a-hn-qf Zh zl}qd au{J dC=1,fZ=5;X dz=.09,hX=.35,gi=.14,he=.69 Zx f2,f9,fC,et YV fI{cH a8,other;J bt,qW,qj;X aB,fF Z8 bL;
qu reverse(zY hx&dq){dq.iE(qW);J a=a8.a,b=a8.b,c=a8.c,d=a8.d;cH m{a,a+d-c,a+d-b,d,0,{}};m.gW zm m.apply zm za i:{a,b,c,d})aM[zp Za]=W[zp Za][Yz];--YU qj zu;}J es=7;X hZ=.275,i5=.067,iG=.94;X i4=.47,jm=.59,eC=.024,iV=.32;X fT=1.,jf=.50,iF=1.012,en=2.3,ef=.8;J iZ=9,hT=43,fU=40,gh=3;qd eG{qy J K=4;J aY Ze,aI Ze,aJ,hq Ze,target Ze Ze,bO Ze;J q,cz[K]Ze,qw[K]Z8 cI(J zw ZL<bO Za Ye YY target Za Zg zG aI Zd==aJ zr zJ aY Zd){aY Zd YH F qn zu ZL<bO Za Ye YY target Za Zg zG aI Zd==aJ zr aI Zd=aJ zG cI(aY Zd)){aY Zd YH F qn zu F Y;}qg gl(qg){z4 aY Za=hq Za=bO Za ze zI=i Z2 j zc j){zn zp Za,y=zp Zd zG aK Zc Zf||Zb r<=V Zf.l)target Za[bO Za++]=j zu za i=n;i;--zw++aJ;cI(i zl q ze YR)zb aY Za)hq[aY Za]YH qz++q Zj q>K||q<2 zg q ze YR)zJ aY Za){qw[q]ze zI YH j;j=hq Zd)cz[q][++qw[q]]=zp Zd zd q;}F qn zu qd hF{qN fH=qq char;qy X ff=-1e90;qy J as=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fG[4][4]Ze,qt[4]Ze,cN[4]Ze,beg Ze,L Ze,H Ze;J jw Ze Ze,b2 Ze Ze,aJ Ze Ze,fn Ze,qV[4][4]Ze,qS[4][4]Ze YV js{J r zS m zS c ze unique_ptr<X[]>eV;unique_ptr<J[]>em;unique_ptr<fH[]>trace;qu reserve(Y6 b,J t){zb r<a)eV.qG(),eV.qG(new X[r=a]z5 m<b)em.qG(),em.qG(new J[m=b])Zj c<t)trace.qG(),trace.qG(new fH[c=t]zl}dR;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hv,ar,im,used;qi X c2(Yu k,J y){F co*(zX O Za[d Za]-O Za Zg)*V Zf.p-zX P Za[d Za]-P Za Zg)*V Zf.o zl qu iq(J d7 zt id[]={0,1,2,3};
ZE eG::q ZC)zF<i zL zb eG::qw[id Za]>eG::qw[id Zd])swap(id Za,id Zd);ZE 4 zN d Za=i<eG::q?eG::qw[id Za]:0 zK u zo u<=d Za zd u){J y=x Za Zk=eG::cz[id Za]Zk;ch Zf YH r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZE 4 zN za u zo u<=d Za zd u Yq x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]z2 Z0 4 zL fG Za Zd Zk=fG Za Zd[u-1]zK p:V Zf.aV)fG Za[ch[p]]Zk zj fG Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zK u=d Za;u;--u)hi Za[u-1]zQ V[x Za Zk].r,hi Za Zk)ZD}J m ze z4 J y=zp Za;fn Zf=i zG ch Zf)beg[++m]YH}beg[m+1]=n Z2 Z3 4 zd j zt k Zo u ze u<=d Zd zd u){zb u>d7)lo Zd Zk zj lo Zd Zk,fn[x Zd[u-d7]]z5 u+d7<d Zd)hi Zd Zk zQ hi Zd Zk,fn[x Zd[u+d7+1]]-1)Yc(k<d Zn&&fG Zn Zd[k+1]<=u)++k;qt Zd Zk=fG Zd Zn Zk;cN Zd Zk=k zu za zk<4 ZC)Z3 4 zL zb i!=j zt a zS b Zo u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Yb<lo Za Zk||a<fG Za Zd Zk))++a Yc(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&fG Zd Za[b+1]<=u)++b;qV Za Zd Zk=a;qS Za Zd Zk=b zu J l zS h ze zE<=m zN ql(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Yc(l<d Zn&&hi Zn[l]-l<i)++l;L Za zj l,beg[max(0,i-d7)]-i);H Za zQ h,beg[zf m,i+d7)+1]-1-i zl X g zj 1,Yv g);co=g*bB Z1 al Zw(J u,J v){F E Zk[v].g-zB g*E Zk[v].e;}Zr v zo v zc v){X qW=al(x[ch[v]][r[v]-1],v)zK u ze u zc u)w Zk[v]=al(u,v)-qW;}za u ze u zc u)ZL<=d Zn Ye){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=c2(0,k,u zl}qN D2[[gnu::vector_size(16)]]=X;qN I2[[gnu::vector_size(16)]]=Zu;qi D2 load(qb X*p){D2 v;qQ(&v,p,16);F v;}
qi I2 f7(qb ll*p){I2 v;qQ(&v,p,16);F v;}qi qu store(qu*p,Zp v){qQ(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bl(J d7,ad&out,zC ar=im=used=hv ze zJ eG::gl(Y)||eG::q>4){hv=2;F ff;}iq(d7);J K=d Zn z1 A=d[1]z1 B=d[2]z1 C=d[3]z1 sz=B*C*K;dR.reserve(4*sz,A*B*C,zf as,A*sz zA X*eV=dR.eV.get zm J*em=dR.em.get zm fH*trace=dR.trace.get zm qY(aJ,-1,qD aJ);J v[4]Yl df[]={0,0,C,1}zK&u=v[1];u<A zd u)za v2=qV[1][2]Zk;v2<=qS[1][2]Zk zd v2){v[2]=v2 Zr v3 zj qV[1][3]Zk,qV[2][3][v2]),e zQ qS[1][3]Zk,qS[2][3][v2]);v3<=e zd v3){zJ(im++&1023)Yo>=qo){hv zo F ff;}v[3]=v3;J h=u+v2+v3;J l=L ZM,p=H ZM,id=v2*C+v3 Zr zk<4 ZC YY v Za;l zj l,max(qt Za Zd,lo Za Zd-h zA p zQ p,zf cN Za Zd,hi Za Zd-h)Yr l>p zr zb ar+p-l+1>as){hv=3;F ff;}em[u*B*C+id]=ar-l;fH*h8=trace+ar;ar+=p-l+1 Zx hu Ze;qY(hu+l,0,(p-l z2*qD(ll zA X*gn=eV+id*K;J qJ[]={0,x[1]Zk,x[2][v2],x[3][v3]}zK zk<4 zN X*bX=gn+i*sz YM v Za){fill(Yw z5!h)bX Zn ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aJ Zd Zg!=u-(i==1)){fill(Yw);qa;}J ll zj l,jw Zd Zg),rr zQ p,b2 Zd Zg)Zj ll>rr){fill(Yw);qa;}fill(bX+l,bX+ll,ff);fill(bX+rr z1 bX+p z1 ff);J y=qJ Za;X f Zo c zo c<i zd c)f+=c2(c,v[c],y);X d1=i==1?0:w[qJ[1]]Zf,d2=i==2?0:w[qJ[2]]Zf,d3=i==3?0:w[qJ[3]]Zf;X*gz=gn-df Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gz+k)+load(a Zf+k),e1=load(gz+sz+k)+d1,e2=load(gz+2*sz+k)+d2,e3=load(gz+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bX+k,e+load(z Zf+k)+f);store(hu+k,f7(hu+k)|(t<<(i*2))zl za k=k0;k<=rr Ye){X e0=gz Zg+a Zf Zg,e1=gz[sz+k]+d1,e2=gz[2*sz+k]+d2,e3=gz[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=Yn|((e1>e0)&(p1<=p0 zA bX Zg zj p0,p1)+z Zf Zg+f;hu Zg|=t<<(i*2 zl}gn[l]=h?ff:0.;h8 Zn=hu[l]zK k=l Z2 k<=p Ye){X e0=gn[Y3],e1=gn[sz+Y3]+b[qJ[1]]Zg,e2=gn[2*sz+Y3]+b[qJ[2]]Zg,e3=gn[3*sz+Y3]+b[qJ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);h8[k-l]=hu Zg|Yn|((e1>e0)&(p1<=p0 zA gn Zg zj p0,p1 zl++used;aJ[v2][v3]=u;jw[v2][v3]=l;b2[v2][v3]=p zu X ac=ff;J h=ZD ZE 4 ZC)zb eV[(i z2*sz-1]>ac)ac=eV[(i z2*sz-1],h=i zG h<0){hv=4;F ff;}ZE 4 ZC)v Za=d Za;out=qp zK t=n;t;--t zt where=em[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 474 "TutorHarbor-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yv g),je=ZJ g-Yv g-co*(ZJ c-Yv c)-g*zB(ZJ e-Yv e);F je zu qd hF{J ck=8,dD,hl,all;X de,ea Z8 iu(zt cF[4],c ze ZU ac.a Za,j ze for(;j<c zd j zt z=cF Zd zG aK Z5 Zc||V Z5.r<=Zb l zD}zb j==c zM c==4 zg cF[c++]=x zu zx}qu fs(zC X qt=zh zG qt+.01>=qo||!iu())F;qp=ac;zJ eG::gl(Y))F;J ar zo ZE eG::q ZC)ar*=eG::qw Za Z2 J d7=ar<(Y0)*25.e6?n:zf n,ck);J dB ze ZE 20&&dB<2 Yo+.005<qo zN ad out;X br=bl(d7,out,qo-.003 z5 hv)qm zd dD;all+=d7==n Zj br>1.e-8&&ZJ c<=B&&out zz>ae Zs){X a7=ae;qp=out;qR()zd hl;dB ze ea YP(Q+100000.*(n-1)ZS{zb d7==n zD d7 zQ n,d7*2)zd dB zu de=zh-qt zu qd bR{qN Bits=Zv;X qf(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bB-zB r;}qg fB(ad&p){Bits used;ZU p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(b6 Zc&~used).any()zg used zR x zl F p.c<=B;}}qd b3{qy J M=10,T=ZN M YV iP{J a,b,o,p,qt,l,r;}YV bV{ll c;J g,r,cx;}YV hK{J cx,v;}YV hz{J m zS L[M],R[M],bh[M],dh[M];iP q[M];aO br[M][M]Zx a4,ej[M][M];J db,dd,i1[M+1]Zx O[T],P[T],cc[T],hL;J bY[M],qv[M+1];};J hd,ca,fW,iA,cM,fC,hQ;X aB,c8 Z8 ir(hz&d,Yp ZX aU,J qP){Yh m=d.m=aU.qw Zi m<2||m>M Yd a9 Ze,qB Ze,fj Ze Yl d5 Ze zZ fill(a9,a9+N,-1);ZE m zN J t=aU Za zG t<1||t+qP-1>n||(i&&aU[ZQ]+qP>t)zg zn ZR Zh,y=ZR[t+qP-1];a9 Zc=a9 Zf YH d.q Za={x,y,Zb o+(qP>1?V Zf.o:0),Zb p+(qP>1?V Zf.p:0),t,max(Zb l,V Zf.l-qP z2,zf Zb r,V Zf.r-qP z2};d.dh Za=i&&aU[ZQ]+qP==t;}
z3 zt z=ZR Zd;qB Z5=j Z8 fixed=a9 Z5<0;fj Zd=fj[ZF]+(fixed?V Z5.o:0);d5 Zd=d5[ZF]+(fixed?V Z5.p:0);}d.a4=a.c;d.db=a.g;d.dd=a.e;d.hL Zo x ze x<m zd x){ZI u=d.q Zc;J l=u.l,r=u.r,hr Zo z zo z zc z)zb a9 Z5<0){zb b6[u.a]Z5||b6[u.b]Z5)l zj l,qB Z5 z2 Zj aK[u.a]Z5||aK[u.b]Z5)r zQ r,qB Z5-qP);}Yt a9 Z5!=x&&(b6[u.a]Z5||b6[u.b]Z5))hr|=ZN a9 Z5;d.bh Zc=hr;d.L Zc=l;d.R Zc=r;d.hL+=u.p Zr k ze k<m Ye){Yh t=aU Zg;d.ej Zg Zc=zX fj[t-1])*u.p+zX d5[n]-d5[t+qP-1])*u.o;d.br Zg Zc={0,0};zJ d.dh Zg)d.br Zg Zc=d.br Zg Zc+E[ZR[t-1]][u.a]Zj k+1==m||!d.dh[k+1])d.br Zg Zc=d.br Zg Zc+E[u.b][ZR[t+qP]]Zj l<=t&&t<=r)d.bY Zg|=ZN x;}d.a4-=d.ej Zc Zc;d.db-=d.br Zc Zc.g;d.dd-=d.br Zc Zc.e Zj d.dh Zc){qe e=E[d.q[x-1].b][u.a];d.db-=e.g;d.dd-=e.e;}ZO ze y<x zd y)d.a4-=zX d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.cc Zn ze Yh gF=(ZN m)-1 Zr qv zo qv<=gF zd qv){zn zi(qq)qv),k=qv^(ZN x);ZI u=d.q Zc;d.O[qv]=d.O Zg+u.o;d.P[qv]=d.P Zg+u.p;d.cc[qv]=d.cc Zg Zr v=k;v;v&=v-1){Zp y=d.q[zi(qq)v)];d.cc[qv]+=zf zX u.o)*y.p,zX y.o)*u.p zl}F d.a4>=0&&d.db>=0&&d.dd ZZ}qg cA(qb bV&a,qb bV&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qg dm(ZP bV>&v,bV a,J as){for(Zp b:v)zb cA(b,a)){++cM;F Y;}size_t n ze for(Zp b:v)zJ cA(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qe key=[](qb bV&q)->X{F.000015*q.g-zB q.r-q.c*bB;}Z1 it=min_element(v zy v zT[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hQ;F Y;}*it=v.back zm v.pop_back()zd hQ;}zx}
qg bl(ad&out,Yp ZX aU,X qo,J as,J qP=2){qb X qt=zh zG Y0<.003 zg hz d{}YM ir(d,a,aU,qP))F Y zd hd;Yh m=d.m,gF=(ZN m)ZD ZP ZP bV>>h((ZN m)*m);ZP hK>aZ{{0,-1}};aZ.reserve(4096);X qW=a zz,ac=qW;J bN ze bV cK{}Z1 push Zw(J qv,J x,bV q){zb qv==gF){X cE=bR::qf(q.c,q.g,q.r z5 cE<=ac Zs)F;ac=cE;bN=aZ.qw zm aZ.qh({q.cx,x});cK=q;}qz{ZI hR=h[qv*m+x]YM dm(hR,q,as))F;aZ.qh({q.cx,x});q.cx=J(aZ zq)ZD hR.qh(q);}}Zx c3[M][M+1]zZ zF<m zL{c3 Zd[m]=ZV 55 zK k=m ZD k ZZ--k)c3 Zd Zg=(d.bY Zg&(ZN j))?zf d.ej Zg Zd,c3 Zd[k+1]):c3 Zd[k+1];}qe e6 Zw(J qv,J k,J y,J x,J rem,bV v){qe e=d.br Zg Zc zG k&&d.dh Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ej Zg Zc+d.O[qv]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zx lower=d.cc[rem]+(d.O[qv]+d.q Zc.o)*d.P[rem]Zr d0=rem;d0;d0&=d0-1){lower+=c3[zi(qq)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iA;push(gF^rem,x,v zl}Zr x ze x<m zd x)zb(d.bY Zn&(ZN x))&&!d.bh Zc)e6(0,0,0,x,gF^(ZN x),{d.a4,d.db,d.dd,0})Z8 fD=qn Zr qv zo qv<gF zd qv){zb zh>=qo||aZ zq>195000){fD=Y;qm;}J qV=d.bY[zs(qq)qv)]&~qv,k=zs(qq)qv z5!qV zr++fW Zr i=qV;i;i&=ZQ){zn zi(qq)i z5 d.bh Zc&~qv zr Yh rem=gF^(qv|(ZN x zA za b=qv;b;b&=b-1){J y=zi(qq)b);for(qe v:h[qv*m+y])e6(qv,k,y,x,rem,v);}}}ca+=fD;aB+=zh-qt;zJ bN zg out=a Zr i=m ZD i ZZ--zw zJ bN zg qb qe z=aZ[bN];qb qe q=d.q[z.v];ZJ a[aU Za]=Y2 zG qP>1)ZJ a[aU Za+1]=q.b;bN=z.cx;}ZJ qI Zi bN||ZJ c!=cK.c||ZJ g!=cK.g||ZJ e!=cK.r||!bR::fB(out)zg++fC;c8 zj c8,ac-qW);zx}}qd el{
qy J gK=11 YV hw{J to;float ap;}YV gG{J n;J a[9];X v;}YV dO{zV at;X ap;};J hP,eA,e5,gU,f1,fz,fJ;X aB,c8;X qf(X G,ll c2,qb aO&e){F e.g-G*(bB*c2+zB e.e zl ZP dO>dr(Yp J cb,X aD){qb X G zj 1,a.g),i3=cb==0?.88:cb==1?.23:1.41;J P Ze Yl O Ze zZ za k zo k zc k){zn ZR Zg;P Zg=P[Y3]+Zb p;O Zg=O[Y3]+Zb o;}ZP pair<float,J>>qU;array<ZP hw>,N>dP Z1 bx Zw(Yu j){qb zn ZR Za,y=ZR Zd Zx o=O[ZF],p=P[n]-P Zd Zj i<j)o-=Zb o;qz p-=Zb p Zx gL=zX O[ZQ])*Zb p+zX P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gL;};z4 zJ(i&7)Yo>=aD zD qb zn ZR Za;qb qe a7=E[ZR[ZQ]]Zc+E Zc[ZR[i+1]];ZP hw>v;zI=Zb l;j<=Zb r zL zb abs(i-j)>1){Yh l=ZR[ZF],r=ZR[j+1],y=ZR Zd;qb qg a0=l&&aK Zc[l],b0=r&&b6 Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qe e=E[l]Zc+E Zc[r]-a7;X ap=qf(G,bx(i,j),e)+(1-i3)*G*bB*bx(i,j)-14500.*(a0+b0);ap+=cb==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zt ap>-45000.)v.qh({j,float(ap)});}qe eS=[](qe a,qe b){F a.ap>b.ap;}Zj v zq>gK){qE(v zy v.qx()+gK,v zT eS);v.resize(gK zl zJ v zW){sort(v zy v zT eS);qU ZW(-v Zn.ap,i);dP Za=qO(v zl}J e9 zQ 27,J(qU zq Zt J(qU zq)>e9)qE(qU zy qU.qx()+e9,qU.qo(zA qU.resize(e9);sort(qU zy qU.qo(zA ZP dO>out,a7 Z1 dm Zw(qb gG&b,X cE){zV at(b.a,b.a+b.n);sort(at zy at.qo(zA cE+=480.*b.n;for(ZI u:a7)zb u.at==at){u.ap zj u.ap,cE);F;}a7.qh({qO(at),cE});}Z1 cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qU)zb zh<aD){ZP gG>a2{{1,{u},0.}},qr;float jg=-95000.f;
za d zo d<=7&&!a2 zW Yo<aD zd d){qr Zy for(Zp b:a2)for(qe[j,ap]:dP[b.a[d-1]]){zb j==u&&d>=3){++gU;dm(b,b.v+ap);qa;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<jg zr gG v=b;v.a Yk=j;v.n=d Z2 v.v+=ap;qr.qh(v)zd e5;}zb qr zq>11){qE(qr zy qr.qx()+11,qr zT cmp);qr.resize(11 zl a2.swap(qr);}}qe qB=[](Zp a,Zp b){F a.ap>b.ap;};sort(a7 zy a7 zT qB);Yh b2=min<J>(17,a7 zq);f1+=a7.qw zm ZE b2 zN zb zh>=aD zD zb i<8)ZJ qh(a7 Za);zI=i Z2 j<b2 zL{zV v;set_union(a7 Za.at zy a7 Za.at zT a7 Zd.at zy a7 Zd.at zT back_inserter(v Zt v zq<5||v zq>b3::M||v==a7 Za.at||v==a7 Zd.at zr qg dup=Y;for(Zp z:out)zb z.at==v){dup ZA qm;}zJ dup)ZJ qh({qO(v),.56*(a7 Za.ap+a7 Zd.ap)+2500.})Zj out zq>=27 zD}zb out zq>=27 zD}sort(out zy out zT qB);F out;}qg fs(ad&out,Yp J cb,zC qb X qt=zh zG n<31||Y0<.025 zg++hP Z1 a5=dr(a,cb,zf qo-.010,qt+.047 Zt a5 zW)F Y zd eA;ad ac=a Z8 good=Y;J k ze for(ZI[v,r]:a5){zb zh+.004>=qo||k>=10)qm Ye zd fz;ad p zG b3::bl(p,a,v,zf qo,zh+.018),19,1)&&p zz>ac zz Zs){ac=p;good=qn zd fJ;}}aB+=zh-qt;zJ good zg out=ac;c8 zj c8,ac zz-a zz);zx}}qd b4{qy J iH=6 YV cu{J i zS j zS k zS eW zS eX ze ll al ze aO g{};X qB=-1e90;}YV iL{cu a[iH];J n ze};J ib,ca,gj,iy,dF,fh,c8,gt;Zu fz,cC,rej;X br,aB;qu qA(iL&b,cu x){J k zQ b.n,iH-1 z5 b.n==iH&&x.qB<=b.a Zg.qB)F Yc(k&&x.qB>b.a[Y3].qB)b.a Zg=b.a[Y3],--k;b.a Zg=x;b.n zQ iH,b.n z2;}aO qV(Yp Yu j){F E[ZR[ZQ]][ZR Zd]-E[ZR[ZQ]][ZR Za];}
aO qS(Yp Yu j,J w){F E[ZR[j+w-1]][ZR[i+w]]-E[ZR[i+w-1]][ZR[i+w]];}cu fP(Yp qb ll*O,qb ll*P,Yu j,J w){ll q=O[i+w-1]-O[ZQ],r=O[j+w-1]-O[ZF],p=P[i+w-1]-P[ZQ],s=P[j+w-1]-P[ZF]Zx c2=(r-q)*(P[ZF]-P[i+w-1])+(p-s)*(O[ZF]-O[i+w-1])+r*p-q*s;aO e=qV(a,i,j)+qS(a,i,j,w)+qV(a,j,i)+qS(a,j,i,w);F{i,j,w,J(r-q),J(s-p),c2,e};}qg fR(cu a,cu b){za i:{a.i,a.j})zI:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx F Y;}pair<ll,aO>h6(Yp cu x,cu y){ll c=x.al+y.al;aO e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z1 hV Zw(J a0,J a1,J b0,J b1){F E[ZR[a1]][ZR[b1]]-E[ZR[a1]][ZR[b0]]-E[ZR[a0]][ZR[b1]]+E[ZR[a0]][ZR[b0]];}Zr p ze p<2 zd p)za q ze q<2 zd q){Yh i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.eW)*y.eX Zj i+x.k==j)e=e+hV(i+x.Y3,L[p^1]+x.Y3,j,R[q^1]);}qz{c+=zX sign*y.eW)*x.eX Zj j+y.k==i)e=e+hV(j+y.Y3,R[q^1]+y.Y3,i,L[p^1]);}}F{c,e};}X ap(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bB-zB r;}qg fs(ad&out,Yp X aD){zb n<24||zh+.009>=aD zg++ib;qb X t=zh,gD=t+.70*(aD-t),dA zj 1,a.g),hs=zB dA,pay=dA*bB Z1 L=Ya>>(),R=Ya>>zm ll O Ze{},P Ze{};z4 O Za=O[ZQ]+V[ZR Za].o;P Za=P[ZQ]+V[ZR Za].p;}qe bE Zw(aO e){F e.g-hs*e.e;}Zr w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gD zr J l Ze,r Ze;Zv d4 Ze,c9 Ze Zr zk+w-1 zc zw l Za zo r Za=n-w+1 Z0 w zL{zn ZR[i+j];l Za zj l Za,Zb l-j);r Za zQ r Za,Zb r-j);d4 Za zR x);c9 Za|=b6 Zc;}}za zk+w*2 zc zw zb(i&7)==0 Yo>=gD zD
J z=w>=5?1:0;zI zj i+w z1 l Za);j<=r Za zL{zb i<l Zd||i>r Zd||(c9 Zd&d4 Za).any()zr++fz;cu q=fP(a,O,P,i,j,w);X v=bE(q.g)-pay*q.al;Y1(qV(a,i,j zA qA((*L)Za Z5,q);Y1(qV(a,j,i zA qA((*L)Zd Z5,q);Y1(qS(a,i,j,w zA qA((*R)[i+w-1]Z5,q);Y1(qS(a,j,i,w zA qA((*R)[j+w-1]Z5,q);}}}X a7=a zz,ac=a7 Zs Z8 fC=Y Zr k zo k<n Ye){zb(k&7)==0 Yo+.0007>=aD zD for(ZI a0:(*R)Zg)for(ZI a1:(*L)[k+1])ZE a0.n ZC)zF<a1.n zL{cu x=a0.a Za,y=a1.a Zd Zj fR(x,y)zr++cC Z1[c2,e]=h6(a,x,y);qb ll c=a.c+c2 Zj c>B zr qb qg m0=a.c+x.al>B||ap(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a7 Zs;qb qg m1=a.c+y.al>B||ap(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a7 Zs;zJ m0&&!m1 zr qb X v=ap(c,a.g+e.g,a.e+e.e z5 v<=ac zr ad q=a Z1 iw Zw(cu z){ZE z.k ZC)swap(Y2[z.i+i],Y2[z.j+i]zl;iw(x);iw(y);q.qI Zi q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;qa;}Zv aI Z8 bL ZA ZU Y2 Za zG Zb l>i||Zb r<i||(b6 Zc&~aI).any()){bL=Y;qm;}aI zR x);}zJ bL zr Yh width zj x.k,y.k);c8 zj c8,width);gt zj gt,2*(x.k+y.k zA dF+=m0&&m1;fh+=a.c+x.al>B||a.c+y.al>B;ac=v;out=q;fC ZA}}++ca Zj fC){++gj;br zj br,ac-a7 zl aB+=zh-t;F fC;}}

#ifndef TH_TEACH
#define TH_TEACH 1
#endif
#ifndef TH_BANK
#define TH_BANK 1
#endif
qd aF{qN I=__int128_t YV Z{J l,r,g,e Zx c;}YV hJ{Zu g7,atomic,bK,ar,bL,gQ;};qT hJ cnt;qT qk jt{qg on;ad a;J ct Ze,o Ze,p Ze,g Ze,e Ze Zx c Ze;}st Z8 eq(Yp zv b){F memcmp(ZR z1 b.a z1 n*qD(J))==0;}qg ce(zv a zt aI Ze{};ZU ZR Za zG x<1||x>n||aI Zc||i<Zb l||i>Zb r zg za v:Zb aV)zJ aI[v]zg aI Zc zo}zx}qg load(zv r zM Yg on&&r.c==Yg a.c&&r.g==Yg a.g&&r.e==Yg a.e&&eq(r,Yg a))zx zb r.c>B||!ce(r)zg Yg on ZA Yg a=r;z3){zn r.a Zd;Yg ct Zc=j;Yg c Zd=Yg c[ZF]+zX Yg o[ZF])*Zb p;Yg o Zd=Yg o[ZF]+Zb o;Yg p Zd=Yg p[ZF]+Zb p Z1 z=E[r.a[ZF]]Zc;Yg g Zd=Yg g[ZF]+z.g;Yg e Zd=Yg e[ZF]+z.e;}zx}I t(qb Z&q,J dA){F I(500000)*B*q.g-I(dA)*(I(500000)*q.c+I(B)*q.e zl qg c6(zv r,zv b,ad&out,X eE,X aD){++cnt.g7 YM load(r)||zh>=aD Yd hi zS qJ zS k ze Z v Ze;qq char aI Ze{}Zr zk<=n+1 zN zb i<=n Yq b.a Za zG y<1||y>n||aI Zf zg aI Zf zo hi zj hi,Yg ct Zf z5 hi!=i||r.a Za!=y zr}zb i-qJ>1)v[k++]={qJ z1 ZQ,0,0,0};qJ YH}zb k<2){++cnt.atomic;F Y;}qg ct=Y Z0 k zL{ZI q=v Zd;J l=q.l,R=q.r,oo ze q.c=-(Yg c[R]-Yg c[l-1]-zX Yg o[l-1])*(Yg p[R]-Yg p[l-1]zA q.g=Yg g[l-1]-Yg g[R];q.e=Yg e[l-1]-Yg e[R]Zr i=l;i<=R zN zn b.a Za;q.c+=zX oo)*Zb p;oo+=Zb o Z1 e=E[b.a[ZQ]]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;ct|=t(q,r.g)>0;}
zJ ct){++cnt.bK;F Y;}J as zQ 12,k);cnt.gQ+=as<k;X mx zj eE,r zz z5 b.c<=B)mx zj mx,b zz)Z8 iI=Y zK dv ze dv<(k>as?2:1)zd dv zt ix Ze;iota(ix,ix+k,0 z5 as<k){qe ii Zw(J a){qe w=t(v Yb,dv?b.g:r.g);F dv?-w:w;};sort(ix,ix+k,[&](Y6 b){I x=ii(a),y=ii(b);F x!=y?x>y:a<b;}zl zv a=dv?b:r;zv c=dv?r:b Zx c2=a.c;J g=a.g,e=a.e;qq qv zS b7 YQ eg zS ee ze ll ec ze for(qq j zo j<(1u<<as)zL{zJ(j&511)Yo>=aD zD J d=zi j);qv^=1u<<d;J sign=((qv>>d&1)^dv)?1:ZD Zp w=v[ix Yk];c2+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.ar Zj c2>B||g<=0)qa zd cnt.bL;X val=log(X(g))-c2*bB-zB e zG val>mx Zs){mx=val;b7=qv;ec=c2;eg=g;ee=e YX b7){ad q=a Z0 as zL zb b7>>j&1){ZI w=v[ix Zd];copy(c.a+w.l,c.a+w.r z1 Y2+w.l zl q.qI Zi q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&ce(q)){out=q;iI=qn YX zh>=aD zD}F iI;}}

qd bn{qk iM{ad v;X qf=-1.e100,de YQ gv zS aB zS fm zS dL zS iX zS bj zS hS zS qH ze};qT iM a Z8 hU(Zu h,X ph,X target){F!(h&7)&&ph<.985&&a.gv<J(55+1024*ph)&&a.de<.075*(.12+.88*ph)Yo+.0025<target;}qu io(zv w,J fG,Zu h zM w zz<=a.qf Zs||w.g<=0)F;ad q=w;q.qI Zi q.c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!aF::ce(q))F;a.v=q;a.qf=q.qf zm a.bj=fG;a.hS=h zd a.dL;}qu fQ(zv r,zv t,zv m,zC++a.gv;J h=cJ Z8 fF=(h/32+(h&31)/8+(h&7))&1;qb ad*b=fF?&t:&m zG aF::eq(r,*b))b=fF?&m:&t zG aF::eq(r,*b))F;X st=zh,aD zQ qo-.0015,st+zf.0025,.075-a.de Zt st+.00006>=aD)F zd a.aB;ad p Z8 jB=aF::c6(r,*b,p,a.qf,aD z5 jB)++a.fm Zj a.dL Yo+.00005<aD&&!aF::eq(a.v,r)&&!aF::eq(a.v,*b)zt h3=a.bj;ad z zd a.qH zG aF::c6(a.v,*b,z,max(r zz,a.qf),aD)){++a.fm zd a.iX;io(z,h3 z1 h zl}zb jB)io(p,1,h);a.de+=zh-st;}zv dr(zv r){F a.dL&&(r.c>B||a.qf>r zz+1e-13)?a.v:r;}}qu fO(zC qN qd bo zG zh>=qo)F;fq=cg=ac Zj TH_TEACH&&dK&&bc.c<=B&&!equal(bc.a z1 bc.a Y7 ac.a z2){f4 ZA ac=bc;ae=ac.qf(zl ZH gs zm YU init zm ZE 4096 zN cD Za=-log(-log((i+.5)/4096. zA cD[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qt=zh,dp=hZ Yy;YA)aM[zp Za]=W[zp Za][Yz];J b5 zS bZ ze ll fb zS jp zS iv zS jh zS aJ ze X a2=qt Yc(qn){zb(cJ&15)==0||aA-aJ>=250000){a2=zh;aJ=aA;}zb a2>=qo)F;X ZY/(Y0 z5 f4&&!cp&&ag>=.125&&!YU qj){cp=qn zG ac zz>cg zz)cg=ac;ac=fq;ae=ac.qf zm ZH gs zm YU init zm
zE<=n Z9){zn(J)YU out Za;zF<=n YI)W Za Zd=YU d6 Za Zd-x-(J)YU in Zd;}zE<=n Z9)aM[zp Za]=W[zp Za][Yz];ZB)F;ZY/(Y0 zl qT qg gE=Y;zJ gE&&ag>.38&&n>=39&&qo-a2>.27){gE ZA ad q Zj el::fs(q,ac,0,zf qo-.084,a2+.164))&&q zz>ae Zs){qp=q;qR zm qG zm zF zc j)aM[zp Zd]=W[zp Zd][zp[j+1]];}ZB)F;ZY/(Y0);}qT qg fi=Y;zJ fi&&ag>.60&&n>=31&&qo-a2>.29){fi ZA ad q Z8 iI=b4::fs(q,ac,zf qo-.14,a2+.107 zA
#ifndef SEAM_BLOCKS_KEEP
zb iI&&q zz>ae Zs){qp=q;qR()zd b4::iy;qG zm ZL zc k)aM[zp Zg]=W[zp Zg][zp[k+1]];}
#endif
ZB)F;ZY/(Y0);}zJ f4||cp)dk::fN(ag z5 dk::bv&&ag>=dk::i8){ad current=qp;X a7=ae;hF::fs(qo);dk::final(qo);qp=ae>a7+1e-12?ac:current;qG zm YA)aM[zp Za]=W[zp Za][Yz];dk::bv ze ZB)F;ZY/(Y0 zl eK r{};r.af=aT(n z2;J jo=(es&2)?aT(gh):3 Z0 jo zd j zt d=aT(n z2 Z1 w=[](J k){F W[zp Zg][zp[k+1]];}zG w(d)<w(r.af))r.af=d;}++cJ;J lo=n,hi YQ bj=(es&2)?iZ+aT(hT):4+aT(14);cH aZ[64];zY hx dq;copy_n(zY ih,2,zY bw)Z1 cO Zw(J e){zn zp[e],y=zp[e+1];J*p=&W Zc Zf;dq.c4(*p,-zY S*(1+zY a2)zl;X T=(es&1)?dp:aa*(hZ*(1.-ag)+.006*ag);ad g1,g4=qp;X g3=qp zz,ha=ae;X dY=-1e100;J aP ze au::fI ah{};YT hC wait{},ea{}Z8 bI=Y,dS=Y,jA=Y,ek=Y,contains=Y Z8 cY=Y,bD=Y zK k ze k<bj Ye){r.beta=(k+1==bj)?0.:iG+fA()*(iF-iG);r.eD=aa*i5*(1.-jf*ag)*fA zm r.dU=Yv g*bB;zY a2=k;r.cU(wait,k+2<bj,k);r.scan Zi k&&bu&&aZ[Y3].b==aZ[Y3].c&&zY bw Zn&&aT(100)<dI){qe p=&aZ[Y3]Zj bu>1){bx<1>(r,p);bx<-1>(r,p ZS zb Z4 1)bx<1>(r,p);qz bx<-1>(r,p Yr aT(100)<ew&&((Z4 1)?bx<1>(r):bx<-1>(r)))++ep zG k)hI::jc(r.af,r.ao)Zj ah.bL){qN qd au zd f2;X cL=ah.aB+max(0.,r.ao)Z8 back=cL+dz Yy<ah.fF+hI::hO(ah.bt z5 dC==2)back=back&&k<=2 Zj dC==3)back=back&&ag>.42 zG back){++f9;ah.reverse(dq);wait=ea;bI=jA;dS=ek;--k;cY ZA r.qO=ah.other;r.qr=ah.bt;r.ao=ah.fF;r.qH=-1.e100 zd ah.qj;}ah.bL=Y;}zb r.ao<-1e10 zD X qC=Yv qf zm J f3=dq.used;zY a2=k;ea=wait;jA=bI;ek=dS;bI|=dS;cH q=r.qO;aZ Zg=q;q.gW zm
cO(Y2);cO(q.b);cO(q.d z5 q.b!=q.c)cO(q.c);lo zQ lo,Y2);hi zj hi,q.d);q.apply()zd eh Z1 cW Zw(J i zt&w=W[zp Za][Yz];dq.dE(w);aM[zp Za]=w;};cW(Y2);cW(q.d);cW(Y2+q.d-q.c z5 q.b!=q.c)cW(Y2+q.d-q.b);qR zm r.af=r.qr Zj(YT dC&1)&&k+1<bj)dS=wait.apply(q,r.af);X val=Yv qf zm YU sample(r.af,val)Zj val>dY){g1=qp;dY=val;aP=k Z2 bD=cY;contains=bI zG cY)++au::fC;}zb au::dC&&ah.qj<au::fZ&&r.ao-r.qH<au::he Yy&&k+1<bj){X aB=(val-qC)*aq zG aB<r.qH-au::gi Yy){ah.a8=q;ah.other=r.bp;ah.qW=f3;ah.aB=aB;ah.bt=r.aE;ah.fF=r.qH-au::hX*r.eD*3.;ah.bL=qn YX(eh&63)==0||aA-aJ>=250000){a2=zh;aJ=aA zG a2>=qo zD}zb es&4){X da=(val-g3)*aq-zf 0,W[zp[r.af]][zp[r.af+1]])Zj(YT dC&4)&&k+1<bj)da+=wait.g9 Zi da<-(iV Yy+en*T)&&!ah.bL)qm zu qg wv=TH_BANK&&aP&&bn::hU(cJ,ag,qo);qT ad cs zG wv)cs=qp;dq.iE Zi YU qj)YU cN(YU qj>=bj)zd bZ Zj aP&&dY>g3+T/aq*g2[Z4 65535]){qp=g1 zG dY!=g3){++b5;jp+=aP;}qz++jh Zj ae>ha){++fb zG contains)++YT f8 zG bD)++au::et zu qz{++iv;qp=g4;}zb(es&1)&&bZ>=fU){X target=i4*pow(1.-ag,fT)+eC;dp=qX(dp*exp(ef*(target-X(b5)/bZ)),.004 Yy,jm Yy);b5=bZ ze}zb(es&8)&&qp zz<ae-24.*T/aq){qp=ac;lo ze hi=n;}zb hi>lo zM(hi-lo)*12>n)qG zm qz bF(lo z1 hi)Ys lo;i<=hi ZC)aM[zp Za]=W[zp Za][Yz];}YU sync Zi wv)bn::fQ(ac,cs,g1,qo zl}qd iN{qN qd dk;J cz Ze,dT Ze,eb Ze,first Ze Ze,ht[gH*8]Zx cT Ze,dD,ar,eR,iD;bM by Ze YV hH{ll qf;U qM;J aS,k;}ai[gH*2];J gT(J t,qb bM&an zt d=t ZD
for(;;zt b=first Zh Yk,cq ze ZE 8 ZC)cq+=__builtin_popcountll(an.a Za&by Zm.a Za);J qj=t-1-(b-eb Zm)+cq zG qj==eb Zm)F b zG qj<0||qj>=d)F 0;d=qj zu qg bl(X qo,J as,qg ax,ll bf){++dD;aW*av=GA,*qr=GB;aW&bG=av Zn;bG zZ J qB Ze,l Ze,o Ze,p Ze,freq Ze zZ z4 cz Za YH o Za=ax?V Za.p:V Za.o;p Za=ax?V Za.o:V Za.p;}sort(cz z1 cz Y7[&](Z6){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zE zc zw cnt Za ze bh Za zZ qF Za zZ by Za zZ}U bm zS cm=479811351 Zx dZ=dM;op Zn ze ZU cz Za;qB Zc YH dT Za=ax?YE Zb l:Zb r;l Za=ax?YE Zb r:Zb l;++freq[dT Za];qF[l Za]zR i);by[dT Za]zR i z5!(i&31))bG.aV[i/32]=bm;op Za=(U(p Zc)<<32)+o Zc;dZ+=zX J(bm))*p Zc;bm+=op Za;cm^=cm<<13;cm^=cm>>7;cm^=cm<<17;bU Za=cm;bG YW zR i);bG.qM^=bU Za;}ZU cz Za;cT Za ze Z3 i zd j Yq cz Zd zG dT Za<=l Zd||(ax?b6 Zc Zf:aK Zc Zf))cT Za+=o Zc*p Zf-o Zf*p Zc;}dZ+=cT Za;Zp qK=ax?Zb suc:Zb aV Zj qK zW)bG.aN zR i)YZ qK){J j=qB Zf YM bh Za.cf(j)){bh Za zR j);gc Zd[cnt Zd++]=i zu freq Za+=freq[ZQ];eb Za=i-freq Za Z0 8 zL{qF Za.a Zd|=qF[ZQ].a Zd;by Za.a Zd|=by[ZQ].a Zd YX dZ>bf zg za t=n;t;--t)za d ze d zc d)first Zh Yk=eb Zh<=d?t:first[t+1]Yk;Zz);table Zd Zg=table Zd[k&(Y3)]+(i<=n?op Za:0 zl J qj=1,sz=8 Yc(sz<8*as)sz*=2;aH Zn.dc=dZ zK zU zM zO J eH ze ll dj=bf;qY(ht,0,sz*qD(J zA qe gw Zw(){++iD;qE(ai,ai+as,ai+eH,[](qb hH&a,qb hH&b){F a.qf==b.qf?a.qM<b.qM:a.qf<b.qf;});dj=ai[as].qf;eH=as;qY(ht,0,sz*qD(J zA
zF<eH zd j zt u=ai Zd.qM&(sz-1)Yc(ht Zk)u=(u z2&(sz-1);ht Zk=j+1 zu zK g ze g<qj zd g){zJ(g&63)&&zO ZI z=av[g];J b=gT(t,z YW)zd ar;ZE 8 zN U qv=z.aN.a Za&qF Zh.a Za&by Zm.a Za Yc(qv zt k=i YK(qv);qv&=qv-1 zd eR;U a=qC(z,k)Zx bA=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32)-cT Zg Zx v=aH[g].dc+bA zG v>dj zr U qM=z.qM^bU Zg;J u=qM&(sz-1)Yc(ht Zk){ZI a7=ai[ht Zk-1]zG a7.qM==qM){bM x=z YW,y=av[a7.aS]YW;x.gV(k);y.gV(a7.k);zJ memcmp(&x,&y,qD x)zD}u=(u z2&(sz-1 zl zJ ht Zk){ht Zk=++eH;ai[eH-1]={v,qM,g,k};}Yt v<ai[ht Zk-1].qf)ai[ht Zk-1]={v,qM,g,k}zG eH==as*2)gw(zl}}zJ eH zg zb eH>as)gw zm qj=eH Z0 eH zL{qe u=ai Zd;J k=u.k;cC Zh Zd=(u.aS<<9)|k;aH Zd.dc=u.qf;ZI y=qr Zd;y=av[u.aS];y.qM=u.qM;y YW.gV(k);y.aN.gV(k)zK d ze d<cnt Zg zd d){J v=gc Zg Yk YM y YW.aR(bh[v]))y.aN zR v zl za d=(k>>5)Z2 d<=n/32 zd d)y.aV Yk-=op Zg;}swap(av,qr zl ad q=qp Ys n,h ze i;--i zt z=cC Za ZM;Y2[ax?YE i:i]=cz[z&511];h=z>>9;}q.qI Zi q.c!=aH Zn.dc||q.c>bf zg qg aI Ze zZ ZU Y2 Za YM x||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aI Zf zg aI Zc ZA}qp=q;qR zm zx}qu find(zC za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qo)F;bl(qo,as,r,as==128?am.c:B zl}}qd iQ{qN qd dk Z8 h9(ZX p,J*qC,J*bT,X qo,ad&res){qy J Q=11;J n0=p zq,q zS l[Q]Yl a[Q]Ze,o[Q]Ze Yl cv Ze Yl az Ze Yl c5 Ze[Q]zZ U bQ[Q],g8 zo{qN qd eG zK zk<=n0 Z9){aY Za=hq Za=bO Za ze zI=i Z2 j<=n0 YI)zb aK[Yj[p[ZQ]]][Yj[p[ZF]]])target Za[bO Za++]=j;}
za i=n0;i;--i)++aJ,cI(i)zK zk<=n0 Z9)zb aY Za)hq[aY Za]=i Zr zk<=n0 Z9)zJ aY Za zM q==Q zg zI YH j;j=hq Zd Yq Yj[p[ZF]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Yl dZ Ze,qU Ze zK k ze k<n0;k++){zb k)cv Zg=cv[Y3]+(p Zg!=p[Y3]z2 zG k&&cv Zg!=cv[Y3])first[cv Zg]=k;az[cv Zg]=k;zn Yj[p Zg];dZ Zc ze qU Zc=n0 ZD ql(dZ Zc<n0&&!b8[dZ Zc].cf(x))dZ Zc++Yc(qU Zc>=0&&!b8[qU Zc].cf(x))qU Zc--;}zb q<2 Yd m=cv[n0-1],D zS iJ[Q][Q];ZE q Z9){bQ Za=g8 zG g8>(~U(0))/(l Za z2 zg g8*=l Za+1 Z0 i YI)iJ Za Zd=D,D+=(l Za z2*(l Zd z2 Zr k:p)ZO ze y<l Za;y++)zb b6[Yj Zg][a Za Zf])c5[Yj Zg]Za=y Z2}qb ll fE=ZV 60 Zj zX D)*(m z2>1300000||m>12||zX n0 z2*D>4500000 Yd qW[Q],qP ze ZE q Z9)qW Za=qP,qP+=l Za Z2 ZP ll>d((m z2*D),f((m z2*D),al(m*qP*q),mu(al zq)Zx hg Ze zZ qe ct Zw(J b,Yu s,J j){F((b*qP+qW Za+s)*q+j zl Z1 df Zw(J k,Yu s,J j,J t Yq a Za[s];ZI x=V Zf Z8 fail=c5 Zf Zd>t||max({s+t,dZ Zf,first[cv Zg]})>zf{s+t+n0-l Za-l Zd,qU Zf,k});F 4000000000LL*fail+zX o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zX bT Zg)*x.o;}zK b ze b<m;b++){J v=az Zm;J gp=bT[v]-bT[v+1],go=qC[v+1]-qC[v];ZE q Z9){ll x Zo z zo z<=l Za;z++){ZI u=V[a Za[z-1]];x+=zX gp)*u.o-zX go)*u.p Z0 q YI)zb i!=j)al[ct(b,i,z,j)]=-x zu}J bv=m?20:0 Zr it ze it<=bv;it++){fill(d zy d zT fE);fill(f zy f zT fE);fill(mu zy mu zT fE)Zr zk<q Z9)zF<i YI zt w=l Zd z1 h=iJ Za Zd;d[h+D*m+l Za*w+l Zd]=f ZM ze
za b=m;b ZZ b--)za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*b+s*w+t,k=az Zm Zx&v=d[r]Zj b<m)v=d[r+D]+al[ct(b Ym)]+al[ct(b,j,t,i)]zG s<l Za)v zQ v,d[r+w]+df(k Ym,t Zt t<l Zd)v zQ v,d[r+1]+df(k,j,t,i,s)Yr it<bv)za b ze b<m;b++)ZG l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=az Zm,u=ct(b Ym),v=ct(b,j,t,i z5 s<l Za)f[r+w]zQ f[r+w],f[r]+df(k Ym,t Zt t<l Zd)f[r+1]zQ f[r+1],f[r]+df(k,j,t,i,s zA ll z=f[r]+al Zk+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZM;mu Zk zQ mu Zk,z);mu[v]zQ mu[v],z Yr zO}za b=m ZD b ZZ b--zt dw=az Zm Z2 ZP ll>u(qP),cy((q z2*(dw z2,fE),hf(cy);ZE q Z9)ZG l Za;s++){zF<q YI)zb j!=i)u[qW Za+s]-=al[ct(b Ym)];}J W=dw Z2 cy Zn=hf[q*W]Zo k ze k<q;k++)ZO ze y<=dw;y++zt a=k*W+y,z=(q-k)*W+y zG cy Yb!=fE)ZG zf l Zg,dw-y);s++)cy[a+W+s]zQ cy[a+W+s],cy Yb+u[qW Zg+s]z5 hf Z5!=fE)ZG zf l[q-1-k],dw-y);s++)hf[z-W+s]zQ hf[z-W+s],hf Z5+u[qW[q-1-k]+s]zl hg Zm=hg[b+1]+cy[q*W+dw]zG it==bv zr ZE q Z9)ZG l Za;s++){ll h=fE Zr v ze v+s<=dw;v++)zb cy[i*W+v]!=fE&&hf[(i z2*W+dw-s-v]!=fE)h zQ h,cy[i*W+v]+hf[(i z2*W+dw-s-v]z5 h==fE zr ll hn=h+u[qW Za+s]-cy[q*W+dw]Z0 q YI)zb i!=j)hn+=mu[ct(b Ym)]Z0 q YI)zb i!=j){J k=ct(b Ym)Zx z=(hn/q-mu Zg)/(m z2;al Zg+=z zG abs(al Zg)>(ZV 45)zg}}}}ZP ll>().swap(f);ZP ll>().swap(d);ZP ll>iS((n0 z2*D)zK zk<q Z9)zF<i YI){J w=l Zd z1 h=iJ Za Zd zK k=n0 ZD k ZZ k--zt b=cv Zg,i7=az Zm==k&&b<m;
za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*k+s*w+t Z1 get Zw(Z6){F iS[D*(k z2+h+x*w+y]+(i7?al[ct(b,i,x,j)]+al[ct(b,j,y,i)]:0LL zl Zx z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&b8 Zg.cf(a Za[s])&&c5[a Za[s]]Zd<=t)z zQ z,get(s z1 t)+df(k Ym,t Zt t<l Zd&&b8 Zg.cf(a Zd Zh)&&c5[a Zd Zh]Za<=s)z zQ z,get(s,t z2+df(k,j,t,i,s zA iS[r]=z YX zO}qk bV{ll aB;U key;J qJ,aS;};ZP bV>bX={{0,0,0,-1}};J ht zQ n0+2,19);zV index(ZN ht);ZP pair<ll,J>>cP={{0,0}};J eH ze ql(!cP zW){pop_heap(cP zy cP.qo(zA qe[f,g]=cP.back zm cP.pop_back Zi bX[g].qJ<0 zr bX[g].qJ=~bX[g].qJ YM(++eH&255)&&zO bV qp=bX[g];J x[Q],k zS dA ze ZE q Z9)x Za=Yv key/bQ Za%(l Za z2,k+=x Za,dA+=o Za[x Za]zG k==n0){res=am Yc(k)res.a[p[--k]]=~bX[g].qJ,g=bX[g].aS;zx}ZE q Z9)zb x Za<l Za){J y=a Za[x Za]YM b8 Zg.cf(y)zr qg ok ZA zF<q YI)zb x Zd<c5 Zf Zd)ok=Y;zJ ok zr U key=Yv key+bQ Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yc(index ZM&&bX[index ZM].key!=key)h=(h z2&((ZN ht)-1)Zx c2=Yv aB+zX dA+qC Zg)*V Zf.p+zX bT Zg)*V Zf.o YM index ZM zM bX zq>=200000){F Y;}index ZM=bX.qw zm bX.qh({ZV 60,key,0,0}zl J id=index ZM;ZI u=bX[id]zG u.qJ<0||u.aB<=c2 zr u={c2,key,y,g};J z0=k+1==n0?m:cv[k+1],h0=D*(k z2 Zx h1=c2*(q-1)+hg[z0]zd x Za Zr z zo z<q;z++)zF<z YI)h1+=iS[h0+iJ Z5 Zd+x Z5*(l Zd z2+x Zd];--x Za Zj cP zq>=450000 zg cP ZW(-h1,id);push_heap(cP zy cP.qo()zl}F Y;}ll ar,eR;J h7,fV Z8 i9(ZX p,X qo zt m=p.qw Zi m<=1)zx
J qB Ze,qC Ze,bT Ze,lo Ze,hi Ze;bM all;YR)qB[Yj Za]=i Zr i:p)all zR Yj Za);U qM zS random=37499816439ULL Z0 m zL{zn Yj[p Zd],l=Zb l,r=Zb r;bh Zc zZ ZO:Zb aV)zb YG(y))bh Zc zR y);qz l zj l,qB Zf z2 Zr y:Zb suc)zJ YG(y))r zQ r,qB Zf-1);lo Zc=l;hi Zc=r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)b8 Zh zR x)Yx<<13 Yx>>7 Yx<<17;bU Zc=random;qM^=random;}J o zS w ze YR)zJ YG(Yj Za))w+=V[Yj Za].p Ys 1,t ze i zc zw zn Yj Za Zj YG(x)){qC Zh=o;bT[t++]=w;}qz o+=Zb o,w-=Zb p;}ad q zG h9(p,qC,bT,qo,q))goto f6;{bM jx Ze={}zK z:p Yq Yj Z5 zK h:p){zn Yj ZM Zj y==x||hi Zc>hi Zf||b6 Zc Zf||b6 Zf Zc zr qg ok=qn Zr a:V Zf.suc)zb YG(a)&&!aK Zc Yb&&lo Yb<=hi Zc){ok=Y;qm;}zJ ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zx d=zX V Zf.o)*Zb p-zX Zb o)*V Zf.p zG a<0||b<0 zM d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zt gO=YG(t)?lo Zh:qB Zh,b2=YG(t)?hi Zh:qB Zh Zj b2>max(lo Zc,lo Zf)&&gO<hi Zc)d+=zf 0LL,zX a)*V Zh.p+zX b)*V Zh.o zl}zb d>0||(d==0&&x<y))jx Zf zR x Yr zO}qk gk{bM an;U h;J bs Zx val;};ZP gk>a,b;ZP qq>trace;qT J ei[ZN 17];J qt Ze;a.assign(1,gk{all,qM,0,0});trace Zy za t ze t<m zd t){qt Zh=trace.qw Zi qt Zh>12000000 zg qY(ei,0,qD ei);b Zy zF<(J)a zq zL{zJ(++ar&63)&&zO ZI u=a Zd;bM aN Zr z ze z<8 zd z){U f=u YW.a Z5&b8 Zh.a Z5 Yc(f Yq z YK(f);f&=f ZD zJ u YW.aR(bh Zf))aN zR y zl}za z ze z<8 zd z){U f=aN.a Z5 Yc(f){
J y=z YK(f);f&=f-1 zG aN.aR(jx Zf))qa zd eR Zx qf=u.val+zX u.bs+qC Zh)*V Zf.p+zX bT Zh)*V Zf.o;bM an=u YW;an.gV(y);U h=u.h^bU Zf;J id=h&131071 Yc(ei[id]){ZI v=b[ei[id]-1]zG h==v.h&&!memcmp(&v YW,&an,qD an)zD id=(id z2&131071;}zJ ei[id]zM b zq==65536 zg b.qh({an,h,u.bs+V Zf.o,ZV 61});ei[id]=b.qw zm trace.qh(0 zl J k=ei[id]-1 zG qf<b Zg.val)b Zg.val=qf,trace[qt Zh+k]=(j<<9)|y zu}zb b zW zg a.swap(b zl q=am Zr i=m-1,k ze i ZZ--zw qq h=trace[qt Za+k];Y2[p Za]=h&511;k=h>>9 zu f6:q.qI zm J aI Ze zZ ZU Y2 Za zG x<1||x>n||aI Zc||Zb l>i||Zb r<i zg ZO:Zb aV)zJ aI Zf zg aI Zc zo}zb q.c<am.c){qp=q;qR(zl zx}qu fs(zC ZP ZP J>>bg(1);YR)bg Zn.qh(i)Yc(!bg zW Yo<qo){qe p=qO(bg.back(zA bg.pop_back zm J m=p zq,a zS b zS ac ze ZE m ZC zt lo=n,hi ze zI YH j<m zL{ZI v=V[Yj[p Zd]];lo zQ lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZQ]zD zb j+1<m&&hi>=p[j+1]zr J d zQ j+1-i,m-ZF+i z5 d>ac)ac=d,a=i,b=j+1 YX ac){bg ZW(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);bg.qh(qO(p)ZS{++h7 Z0 m zL b8 Zd zZ fV+=i9(p,qo zl}}}qd iR{J cM ze qg bA(Z6){F Zb r<V Zf.l||(aK Zc&b6 Zf).any(zl qu fs(){zP){cM+=erase_if(Zb suc,[&](J y){F bA(x,y zl);erase_if(Zb aV,[&](J y){F bA(y,x zl zl}}qd SP{qk bi{J O,P;zV v;};J jd,jj,fp,g6 Z8 qC(qb bi&a,qb bi&b){F zX a.P)*b.O>zX b.P)*a.O;}ZP ZP J>>b9(Zv an,qg gS){ZP ZP J>>z Yc(an.any()){size_t x=an._Find_first zm an.qG(x);z ZW(1,x);ZI v=z.back zm for(size_t i ze i<v zq zN
J u=v Za Z1 qv=b6 Zk|aK Zk;qv=(gS?qv:~qv)&an;an^=qv;for(size_t y=qv._Find_first zm y<N;y=qv._Find_next(y))v.qh(y);}}F z;}

qg ie(ZX v,ZP bi>&out,zC J n=v.qw Zi n>14 Yd aQ=ZN n;zV O(aQ),P(aQ),hr(aQ),jD(aQ);ZP ll>val(aQ);J qv Ze zZ ZE n ZC)zF<n zL zb b6[v Za][v Zd])qv Za|=ZN j Zr m zo m<aQ zd m YY zi m),r=m^(ZN j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hr[m]=hr[r]|qv Zd;}za fy=aQ ZD fy;){zb zO J aL Zo m=fy;m;m=(m-1)&fy)zJ(hr[m]&fy&~m)){zJ aL||zX P[m])*O[aL]>zX P[aL])*O[m]||(zX P[m])*O[aL]==zX P[aL])*O[m]&&zs(qq)m)<zs(qq)aL)))aL=m;}zJ aL zg za m zo m<=aL zd m)zb(m&~aL)==0){ll w=ZV 62;J bJ=-1 Zr x=m;x;x&=x-1 YY zi x z5 qv Zd&m zr J q=m^(ZN j)Zx z=val[q]+zX V[v Zd].o)*P[q]zG z<w){w=z;bJ=j zu val[m]=w;jD[m]=bJ;}bi a{O[aL],P[aL],{}}Zr m=aL;m;YY jD[m]zG j<0 zg a.v.qh(v Zd);m^=ZN j;}ZJ qh(qO(a zA fy^=aL;}++g6;zx}qg bl(ZX eu,ZP bi>&out,zC zb zO++fp zG eu zq==1){zn eu Zn;ZJ qh({Zb o,Zb p,{x}});zx}Zv qv zK x:eu)qv zR x)Z1 z=b9(qv,qn)Z8 ci=z zq>1;zJ ci){z=b9(qv,Y z5 z zq==1)F ie(eu,out,qo);sort(z zy z zT[](ZX a,ZX b){F aK[a.front()][b.front()];})zd jj;}qz++jd;for(Zp v:z){ZP bi>p YM bl(v,p,qo)zg for(ZI j:p){ZJ qh(qO(j zA ql(!ci&&out zq>=2&&qC(ZJ back(),out[out zq-2])){bi b=qO(ZJ back(zA ZJ pop_back zm ZI a=ZJ back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zT b.v zy b.v.qo(zA}}}zb ci)stable_sort(out zy out zT qC);zx}

J ex zS ez zS dG zS ey ze X fo ze qg dH(ad&q,zC++ex;X t0=zh;J qB Ze,cnt Ze,rem Ze zZ ad t{}Zr zk<=n Z9 Yq Y2 Za zG y<1||y>n zg qB Zf YH}za x zo x<=n;x++){cnt Zc=J(Zb aV zq)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zO J L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0 z2++L;J bJ ze zI zo j<=n YI)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bJ||qB Zd<qB[bJ]))bJ=j;zJ bJ zg t.a[t0]=bJ;cnt[bJ]=ZD--rem[V[bJ].r]YZ V[bJ].suc)--cnt Zf;}J at Ze zZ YR Yq t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aV)zJ at[v]zg at Zf YH}t.qI()zd ez;fo+=zh-t0;ey+=equal(t.a z1 t.a Y7 Y2 z2 zG t.c>B zg++dG;q=t;zx}

qg jb(ad&q,zC zV z(n);iota(z zy z zT 1);ZP bi>eU;zJ bl(z,eU,qo)Yd p zS at Ze zZ for(Zp b:eU)za x:b.v){at Zc=++p;Y2[p]=x;}zb p!=n zg zP zM at Zc<Zb l||at Zc>Zb r)F dH(q,qo)YZ Zb suc)zb at Zc>=at Zf zg}q.qI zm zx}qu dJ(zM n<20)F;ad z zG jb(z,zh+.028)&&z.c<=B){qp=z;qR(zl}}

J main(){read zm am.c=ZV 62;construct(0. z5 n>1){ZE 65536 ZC)g2 Za=log((i+.5)/65536.);ZE 8&&(!aj||i<2)ZC)construct(fA()*.25 z5!aj)SP::dJ zm zJ aj){dN::fS zm construct(0.,qn);zJ aj){qp=am;gA(bS*.8 zl zJ aj)hB::aC(bS*.81 z5!aj)iQ::fs(bS*.26);zJ aj)iN::find(bS*.68 zl qp=am;qG zm zJ aj)eL(zh,bS,qn)Zj aj Yo+.002<bS){iR::fs zm ZH h5(Q+n*85000.);X fr=.09;fc zm X a2=zh;eL(a2,a2+(bS-a2)*fr,Y);fO(bS z5 bo::f4&&bo::cg zz>ac zz){ac=bo::cg;ae=ac.qf(zl}}zv res=aj?(TH_BANK==1?bn::dr(ac):ac):am;

YR)printf("%d%c",res.a Za," \n"[i==n]zl
