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
#define Zt ;ll
#define Zu zA zb
#define Zv long long
#define Zw bitset<N>
#define Zx =[&]
#define Zy .clear zm
#define Zz zF<=n/8 zL za k zo k<256 zd k zt i=j*8+zi k
#define ZA =qn;
#define ZB a4=zh zG a4>=qo
#define ZC zd i
#define ZD -1;
#define ZE zE<
#define ZF j-1
#define ZG za s ze s<=
#define ZH qp=ae;qH zm
#define ZI qe&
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
#define ZY af=(a4-qt)
#define ZZ >=0;
#define Z0 ;zF<
#define Z1 ;qe
#define Z2 +1;
#define Z3 zI zo j<
#define Z4 ea()&
#define Z5 [z]
#define Z6 J x,J y
#define Z7 D>0?
#define Z8 ;qg
#define Z9 ;i++
#define Ya make_unique<array<array<iR,2>,N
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
#define Yw bZ+l,bZ+p z1 fi
#define Yx ;random^=random
#define Yy *aa
#define Yz zp[i+1]
#define YA zE zc i
#define YB bi<Y>(ag,ag+t,ag+u);qz za u
#define YC <=qo zd
#define YD zG!
#define YE p[a+1]
#define YF n+1-
#define YG bR>0?
#define YH all.ci
#define YI =i;
#define YJ ;j++
#define YK *p=zp
#define YL *64+qs
#define YM template<qg reverse>qi qu
#define YN beta*max(-250000,zf 0,qL)
#define YO +=100.*(exp(ab)-exp(ba))/
#define YP ze J
#define YQ zH i
#define YR qi J
#define YS q.c
#define YT bY::
#define YU aZ::
#define YV ;qk
#define YW .an
#define YX zu zb
#define YY zt j=
#define YZ zK y:
#define Y0 qo-qt
#define Y1 q.a
#define Y2 k-1
#define Y3 f.qO.
#define Y4 eF*jitter
#define Y5 J a,J
#define Y6 +n z1
#define Y7 &&!
#line 16 "BeaconHarbor-pass1.cpp"
#define F return
#define J int
#define X double
#define Y false
#define qa continue
#define qb const
#define qc namespace
#define qd vector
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
#define qB before
#define qC rank
#define qD sizeof
#define qE nth_element
#define qF assess
#define qG release
#define qH reset
#define qI second
#define qJ prev
#define qK last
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
#define zw .qf()
#define zx i){
#define zy F qn;
#define zz .qx(),
#define zA ));
#define zB .000002*
#define zC X qo){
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
#define zO zh>=qo zg
#define zP za x zo x zc x
#define zQ =zf
#define zR .set(
#define zS .qo(),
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
#line 16 "BeaconHarbor-short.cpp"
qN qc std;qN ll=Zv;qy J N=508;X bU=4.52;qi X zh{F clock()*(1./CLOCKS_PER_SEC zl qc hI{char eY[ZN 16];zn 0,y ze YR qr(zM x>=y){x ze y=(J)fread(eY,1,qD eY,stdin z5!y)F 0;}F eY[x++];}ll read(qg f=Y zt c=qr zm ql(c<=32&&c)c=qr zm ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qr(Yr f zt k=1000;a*=k zG c=='.'){c=qr zm ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qr(zl}}F a zu uint64_t dM=14536031621304249141ULL;qi uint32_t ea(){dM^=dM<<7;dM^=dM>>9;F(uint32_t)dM;}YR aV(J n){F J((uint64_t(ea())*n)>>32 zl qi X fC(){F(ea()+.5)*0x1p-32;}qk aQ{J g,e;};qi aQ operator+(aQ a,aQ b){F{a.g+b.g,a.e+b.e};}qi aQ operator-(aQ a,aQ b){F{a.g-b.g,a.e-b.e};}qk eL{J l,r,o,p;zV aX,suc;};J n,m Zt B,dO;X bD;eL V Ze;J Q;aQ E Ze Ze;J b4 Ze,nt;Zw b8 Ze,aM Ze;J dl Ze YV ad{J a Ze zZ ll c YP g zD e ze qu qF(){c=dO;g=Q;e ze ll o ze ZU a Za;c+=o*Zb p;o+=Zb o;aQ s=E[a[ZQ]]Zc;g+=s.g;e+=s.e zu X qf()qb{F(g==0&&n>1?-60.:log((X)max(g,1)))-c*bD-zB e zu qp,ae,am;X ab=-1e60 Z8 aj=Y;qu read(){qN hI::read;n Zq ll L Zq B Zq bD=1./B;z4 Q+=read(1);eL&h=V Za;h.o Zq h.p Zq dO+=L*h.p+read()*h.o;}YQ)z3)E Za Zd.g=read(1);YQ)z3)E Za Zd.e=read(1);m Zq za zk<=m ZC zt u=read(),v Zq V Zk.suc.qh(v);V[v].aX.qh(u zl J cnt Ze;z4 V Za.l Zq V Za.r Zq zJ(cnt Za=(J)V Za.aX zq))b4[nt++]YI}ZE n zN zn b4 Za;Zb l zj Zb l,1+(J)b8 Zc.qj(zA ZO:Zb suc){V Zf.l zj V Zf.l,Zb l z2;b8 Zf|=b8 Zc;b8 Zf Zc=qn YD--cnt Zf)b4[nt++]=y zu
za i=n ZD i ZZ--zx zn b4 Za;Zb r zQ Zb r,n-(J)aM Zc.qj(zA ZO:Zb aX){V Zf.r zQ V Zf.r,Zb r-1);aM Zf|=aM Zc;aM Zf Zc ZA}++dl[Zb r]zu qu qR(){zb Yv c<am.c)am=qp zG Yv c<=B){X v=Yv qf Zi v>ab){aj ZA ae=qp;ab=v zu}qc dP{qk hA{J u,d9 Zt fb;}YV Cut{ZP hA>dR[N+2];J fh[N+2],cw[N+2],q[N+2];qT qy J S zD T=N;qu dr(Z6,ll as){dR Zc.qh({y,J(dR Zf zq),as});dR Zf.qh({x,J(dR Zc zq)-1,0}zl qg bfs(){qY(fh,0,qD fh);fh Zn zo q Zn YP h zD t zo ql(h<t){zn q[h++];for(ZI a:dR Zc)zb a.fb>0 Y7 fh[a.u])fh[a.u]=fh Zc z1 q[t++]=a.u;}F fh[T];}ll push(J x,ll as){zb x==T)F as zK&k=cw Zc;k<(J)dR Zc zq Ye){hA&a=dR Zc Zg zG a.fb>0&&fh[a.u]==fh Zc z2{ll z=push(a.u,zf as,a.fb Zu z>0){a.fb-=z;dR[a.u][a.d9].fb+=z;F z zu}fh Zc ze F 0;}qu fu(){ql(bfs()){qY(cw,0,qD cw)Yc(push(S,ZV 60)>0){}}}};Cut gw;J c8 Ze,c0;X pr Ze;qu fw(ZX s){ll O zD P=0 zd c0 Zr x:s)O+=Zb o,P+=Zb p,c8 Zc=c0,gw.dR Zc.clear Zi s zq>1){gw.dR Zn Zy gw.dR Ze Zy za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gw.dr(0,x,z);Yt z<0)gw.dr(x,N,-z)YZ Zb aX)zb c8 Zf==c0)gw.dr(x,y,ZV 58 zl gw.fu zm zV a,b zK x:s)(gw.fh Zc?a:b).qh(x);zJ a zW Y7 b zW){fw(a);fw(b);F zu X f=5.*P/(O+5.*P)zK x:s)pr Zc=f;}qu fU(){zV all(n);iota(all zz all zS 1);fw(all zl}qg jr(J l,J r,zC J k=r-l+1 zG k<2||k>20 Yd id Ze Yl pr[21]Yl ok[21]zZ J a[21];ZE k zN zn zp[l+i];a Za=x;id Zc=ZN i;}ZE k zN zn a Za YZ Zb aX)pr Za|=id Zf Z0 k zL zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZN i;}
Yh L=ZN k;qy ll gt=ZV 61;qT ll f[ZN 20];qT J f7[ZN 20];qT qq char cA[ZN 20];fill(f z1 f+L,gt);f Zn ze f7 Zn Zo s ze s<L-1 zd s)zb f[s]!=gt zM(s&8191)==0 Yo>qo Yd v=ok[zs s)]&~s Yc(v YY zi v);v&=v-1 zG pr Zd&~s zr J t=s|(ZN j);eL&h=V[a Zd]Zt g=f[s]+zX f7[s])*h.p zG g<f Zh){f Zh=g;f7 Zh=f7[s]+h.o;cA Zh=j zu}zb f[L-1]==gt Yd z=L-1 Ys r;i>=l;--i YY cA Z5;z^=ZN j;zp Za=a Zd;}zy}qu gC(X qo zt hf zD l zo za zk<=n Yo<qo zN hf zj hf,V[zp Za].r)Zj hf==zx jr(l,i,qo);l=i+1 zu Yv qF zm qR(zl qc bm{qN Bits=Zw;qN U=uint64_t YV Lot{U free[8]{},aJ YP qr Ze,qJ Ze,qU zD a5 zD qC ze qu open(){qr Zn zo za zU){qr Zh=t Z2 qJ Zh=t ZD J q=t>>6;free[q]|=U(1)<<(t&63);aJ|=U(1)<<q;}qJ[n+1]=n;}qu put(J x){J q=x>>6;U az=free[q]&(~U(0)<<(x&63 zA zJ az){U qv=aJ&(~U(0)<<(q+1 zA zJ qv){qU=n Z2 F;}q=qs(qv);az=free[q];}J j=q YL(az);free[q]^=az&-az YD free[q])aJ^=U(1)<<q;qU zj qU,j z5 j<=a5){--qC zG j==a5)a5=qJ Zd;}qr[qJ Zd]=qr Zd;qJ[qr Zd]=qJ Zd;}J qt(J d zM d<=0)F 1 Yc(qC<d)++qC,a5=qr[a5]Yc(qC>d)--qC,a5=qJ[a5];F a5+1 zu;Bits bJ(Yh*ev,J k zM k<1||k>n)F{};J l=1,r=YF k;Bits ih,aX,dH;ZE k zN zn ev Za zG ih Zc||aX Zc)F{};l zj l,Zb l-i);r zQ r,Zb r-i z5 l>r)F{};ih zR x);aX|=b8 Zc;dH|=aM Zc;}aX&=~ih;dH&=~ih zG(aX&dH).any())F{};J bt Ze{},link Ze{};YQ)zJ ih Za zM aX Za)l zj l,V Za.l z2 zG dH Za)r zQ r,V Za.r-k);J d=aX Za?1:V Za.r;link Za=bt Yk;bt Yk YI}zb l>r)F{};Lot p;p.open zm J m zD delta Ze{}zK b zo b zc b){
zI=bt Zm;j;j=link Zd){p.put(dH Zd?n+1:V Zd.l)zd m;}J h=b-k+1 YD m||p.qU<h zr
#line 77 "BeaconHarbor-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YD v&&t>=l)ans zR t zl F ans zu qc hF{qy J K=20;qN U=qq;J qV Ze,qS Ze,cY Ze Ze,db Ze[K],de Ze[K],aA Ze,c4 Ze Zt ar,eU,i2;J width Z8 gh(zC z4 zJ(i&31)Yo>qo zg qe bJ=bm::bJ(&i,1 z5 bJ.none()Yd a=1,b=n Yc(!bJ Yb)++a Yc(!bJ Zm)--b;qV Za=a;qS Za=b;}fill(dl,dl Y6 0);z4 V Za.l=qV Za;V Za.r=qS Za zd dl[qS Za];}zy}ll ej[K][2][1024];qi ll at(J s,J c,J j){F cY[db[s][c]][db[s]Zd];}qg bp(zC width YP id Ze Yl qW Ze Yl used ze fill(aA,aA Y6 0);fill(c4,c4 Y6 0)zK zU){zP)zb Zb l==t zt h=zi~U(used Zu h==K){width=K Z2 F Y;}width zj width,h z2;id Zc=h;used|=ZN h;zI=t;j<=Zb r zL db Zd ZM=x;c4[Zb r]|=ZN h;}aA Zh=used;used^=c4 Zh;}zb zh>qo||!width zg ll lower=dO;YQ)Z3 i zL{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ae=(aM Za Zd||V Za.r<=V Zd.l)?u:(aM Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ae;cY Za Zd zj 0,u-ae);cY Zd Za zj 0,v-ae Yr lower>B zg Yh qw=ZN width,az=width/2,lo=ZN az,hi=qw>>az;J cE[K+1]Yl bq zD fX ze zV key(qw)Z0 qw zL key Zd=cE[zs j)]++zK zU){fX+=zs c4 Zh);qW Zh=bq;bq+=cE[t-fX];}zb zh>qo zg qy ll gt=ZV 61;ZP qq char>dW(bq);ZP ll>al[]={ZP ll>(qw,gt),ZP ll>(qw,gt)};zV aJ[2];al Zn Zn=lower;aJ Zn.qh(0)zK zU zM zh>qo Yd a=(t-1)&1,b=1-a;aJ Zm Zy ll constant[K]zK h ze h<width zd h)zb aA Zh>>h&1){zn db Zh ZM,q Zo y:Zb aX)zb V Zf.r>=t)q|=ZN id Zf;de Zh ZM=q Zt z ze z3)zb V Zd.r>=t)z+=cY Zc Zd;constant ZM=z;Z3 lo zL ej ZM Zn Zd=ej ZM Zn[j&(ZF)]+at(t,h,zi j zA
Z3 hi zL ej ZM[1]Zd=ej ZM[1][j&(ZF)]+at(t,h,az+zi j)zl za s:aJ Yb){zJ(++ar&8191)Yo>qo zg ll qf=al Yb[s];al Yb[s]=gt;J ai=aA Zh&~s,cV=ai&c4 Zh zG cV zM cV&(cV-1)zr ai=cV;}ql(ai){J h=zi ai);ai&=ai-1 zG de Zh ZM&~s zr J qr=(s|(ZN h))&~c4 Zh zd eU Zt v=qf+constant ZM-ej ZM Zn[s&(lo-1)]-ej ZM[1][s>>az]zG v>B){++i2;qa;}zb v>=al Zm[qr]zr zb al Zm[qr]==gt)aJ Zm.qh(qr);al Zm[qr]=v;dW[qW Zh+key[qr]]=h YX aJ Zm zW zg}ad q=qp;J s Zo i=n;i;--i zt h=dW[qW Za+key[s]];Y1 Za=db Za ZM;s=(s|c4 Za)^(ZN h zl q.qF Zi s||YS!=al[n&1]Zn||YS>B Yd qC Ze zZ ZU Y1 Za YD x||x>n||qC Zc||Zb l>i||Zb r<i zg ZO:Zb aX)zJ qC Zf zg qC Zc YI}qp=q;qR zm zy}qu aE(zC zJ gh(qo))F;qp=am;gC(qo z5!aj)bp(qo zl}X be Ze;qu construct(X cG,qg iso=Y zt cnt Ze,rem Ze zZ X iQ Ze Zt O Ze,P Ze Ys n ZD i ZZ--zx zn b4 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aX.qw zm ZI s=Zb suc Zj s zq>1)sort(s zz s zS[&](Yu j){F O Za*P Zd<O Zd*P Za;})Zr y:s)zb V Zf.aX zq==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}be Zc=iQ Zc=5.*P Zc/(O Zc+5.*P Zc)+cG*(fC()-.5 z5 iso)iQ Zc=dP::pr Zc+cG*(fC()-.5);rem Zc=dl Zc;}za zU zt aw=t,q ze ql(aw<n&&(q+=rem[aw])<aw-t z2++aw;X key=-1.e80;J x ze z3)zJ cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&iQ Zd>key){x=j;key=iQ Zd;}
#line 118 "BeaconHarbor-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bE Ze,bf Ze;J sl Ze,sr Ze;aQ cS Ze;J gD Ze;YR le(J x){J v=bE Zc zG v)F v;v=Zb l YZ Zb aX)v zj v,ix Zf z2;F bE Zc=v;}YR ri(J x){J v=bf Zc zG v)F v;v=Zb r YZ Zb suc)v zQ v,ix Zf-1);F bf Zc=v;}qi qu bH(J l,J r,qg qH=Y zt*a=zp Ys l;i<=r zN zn a Za;eL&h=V Zc;ix Zc YI po Za=po[ZQ]+h.o;pp Za=pp[ZQ]+h.p;sl Za=i-h.l;sr Za=h.r-i;cS[ZQ]=E[a[ZQ]]Zc;zJ qH){za u:h.aX)bf Zk Zo u:h.suc)bE Zk ze}}cS[r]=E[a[r]][a[r+1]];}qu qH(){qY(bE,0,qD bE);qY(bf,0,qD bf);bH(1,n,qn zl qi qg shift(J b,J c,J d){zJ d)zy J*z=d>0?sr:sl;J h=abs(d);zI=b Z2 j<=c zL zb z Zd<h zg zy}qi qg jE(Y5 b,J d){zb b==a z2 F ri(zp Zm)>=d Ys b;i>a;--zx zb sr Za<d-b zg zI:V[zp Za].suc)zb ix Zd>b&&ix Zd<=d zg}zy}qi qg d9(Y5 c,J d){zb c+1==d)F le(zp Yk)<=a+1 Ys c Z2 i<=d zN zb sl Za<c-a zg zI:V[zp Za].aX)zb ix Zd>a&&ix Zd<=c zg}zy}qk cK{J a,b,c,d Zt dc;aQ dx;qi qg ok()qb{zb b==c zM b-a<=d-c)F jE(a,b,d)&&shift(c,d,a-b);F d9(a,c,d)&&shift(a,b,d-c zl F jE(a,b,d)&&d9(a,c,d)&&shift(b,c,d-c-(b-a)zl qi qu gZ(zt YK zG b==c){dx=E[p Yb][p[b+1]]+E[p Zm][p[d+1]]+E[p Yk][YE]-cS Yb-cS Zm-cS Yk;dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm ZS{dx=E[p Yb][p[c+1]]+E[p Yk][p[b+1]]+E[p[c]][YE]+E[p Zm][p[d+1]]-cS Yb-cS Zm-cS[c]-cS Yk;dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm)+ZT Yk-po[c])*(pp[c]-pp Zm)-ZT[c]-po Zm)*(pp Yk-pp[c]zl}qi qu apply(zt YK;zn b-a,y=c-b,z=d-c;
zJ y zM x<=z){qQ(gD,p+a z1 x*4);memmove(p+a z1 p+b z1 z*4);qQ(p+a+z z1 gD,x*4 ZS{qQ(gD,p+b z1 z*4);memmove(p+a+z z1 p+a z1 x*4);qQ(p+a z1 gD,z*4 zl}Yt x==z){za zk<=x ZC)swap(p[a+i],p[c+i]ZS{qQ(gD,p+a z1 x*4);qQ(gD+x,p+c z1 z*4);memmove(p+a+z z1 p+b z1 y*4);qQ(p+a z1 gD+x,z*4);qQ(p+c+z-x z1 gD,x*4 zl Yv g+=dx.g;Yv e+=dx.e;Yv c+=dc zG y&&x==z){J u=po Zm,v=pp Zm;bH(a z1 b);u=po Zm-u;v=pp Zm-v zK k=b Z2 k<=c Ye){po Zg+=u;pp Zg+=v;}bH(c z1 d);}qz bH(a z1 d zl};X aa zo J gi Ze,hu Ze Ze;qu h9(X aq){X s zD s2 YP qj ze z4 qe h Zx(J j){F E Za Zd.g-aq*zB E Za Zd.e;};J t ze z3)zb i!=j Y7 b8 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r z2{zb aM Za Zd&&(aM Za&b8 Zd).any()zr hu Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hu Za,hu Za+t,[&](Z6){F h(x)>h(y zl);gi Za=t;}zb qj)aa zj 50.,sqrt(max(0.,s2/qj-(s/qj)*(s/qj)))zl YR c3(J h zt t=Z4 7 Zj t<2)F h zG t<5)F zf h,12 z5 t==5)F zf h,4);F 1+aV(h zl YR length(){F 1+zi(Z4 0x3fff)|0x4000 zl qi qg gf(cK&u,J f0){J i=1+aV(n),x=zp Za zG f0<4){qg i4=Z4 1;J h=i4?ri(x)-i:i-le(x z5 h<1 Yd j=1+aV(c3(h Zu i4){u.a=i ZD Yf c YI u.d=i+j;}qz{u.a=i-j ZD Yf c=i ZD u.d YI}zb f0>=2&&j>1){zb i4)u.c=u.d ZD qz Yf a+1 zu Yt f0<8 zM i==n Yd j=i+1+aV(c3(n-i zA u.a=i ZD u.d=j Zj f0<6 zM Z4 1)u.c=u.b zQ i+length()-1,ZF);qz Yf c zj i,j-length()ZS{J l=length(),r=(Z4 1)?l:length Zi l+r>j-i+1 zg Yf a+l;u.c=u.d-r zu qz{J k=gi Zc YD k Yd v=hu Zc[aV(zf k,8+aV(48)))];J j=ix[v]zG i+1==j zg
J t=length Zi i+1<j zM Z4 1){u.a YI Yf c=j ZD u.d zQ n,j+t-1 ZS{u.a zj 0,i-t);Yf c YI u.d=ZF zu qz{u.a=j ZD u.d YI Yf c=(Z4 1)?zf ZQ,j+t-1):max(j,i-t zl}zy}ll iH zD h6 zD fM ze qc aH{ad bg,ft,cj Z8 dN=Y,ew=Y,bh=Y;}X g6[65536];qu eO(X qt,X aF,qg al){zJ(aF>qt))F;X dY=al?2.5e8:aa*.65;X fz=al?4e4:aa*.038 zK hR ze zd hR){X f=(zh-qt)/(aF-qt z5!(f<1.))qm YD al Y7 aH::dN&&f>=.50){aH::bg=qp;aH::dN ZA}X T=dY*pow(fz/dY,f)zK k ze k<4096 Ye){cK v zd iH YD gf(v,aV(al?8:12))||!v.ok())qa zd h6;v.gZ zm zJ al&&Yv c+v.dc>B zr X e5=al?-X(v.dc):v.dx.g-max(Yv g,1000)*(zB v.dx.e+v.dc*bD)Zj e5<0&&e5<T*g6[Z4 65535]zr v.apply()zd fM;qR Zi al&&aj)F zu}alignas(64)J W Ze Ze,aO Ze;X aq;qc hK{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zt y0 Ze Ze;qu load(){za x zo x<=n;x++zt a zD b ze ll z Zo zk<=n Z9)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zj b8 Zc Za||V Za.r<=Zb l){++a;}qz zJ aM Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zl}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zQ a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yb=z Zr t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll i0(Z6){J a zj lo Zc,lo Zf-1),b zQ hi Zc,hi Zf-1 z5 a>b)F ZV 55 Yc(a<b zt t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z2 qz b=t;}J d=aM Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Yb+y0 Zf[a+1]-d zl}J wk Ze Ze;qu gu(){aq zj Yv g,1);J u Ze Yl v Ze zZ qT qg good Ze Ze;zP)za t ze t<gi Zc zd t)good Zc[hu Zc Zh]ZA
za x ze x zc x)ZO ze y zc y)W Zc Zf=E Zc Zf.g-lround(zB aq*E Zc Zf.e);hK::load zm za x zo x<=n;x++)zF<gi Zc YJ Yq hu Zc Zd;wk Zc Zf=lround(zf aa*.47,hK::i0(x,y)*(aq*bD*.22)zA W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zP zt a Ze,t Zo y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA u Zc=a ZM zu ZO zo y zc y zt a Ze,t ze zP)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zt h zQ 3,(t-1)/5);qE(a,a+h,a+t,greater<J>(zA v Zf=a ZM zu}u Zn=-accumulate(v z1 v Y6 0)/n;v Zn=-accumulate(u z1 u Y6 0)/n zK x ze x zc x)ZO ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cG[8192];qi X jitter(){uint32_t u=ea(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cG Zd;}Zv cb,ei,imps,aB;J ef[11]Ze,f2=760,fy=97,i8 zo

qu fg(){za h ze h<=10 zd h)zP)ef ZM Zc=h==10?n:zf n,2+J(f2*(.22+h*.17)/x)zl J dS=1,fN=645,aI zD eQ=5;X eR=.16,gP=.395 Zt eP zD eS zD eT ze qk Arm{J floor Ze,qr Ze,hs Ze,ok Ze;}fO,gQ;qc bY{J ck=7,qP=99,capacity=3;X bS=.85,cU=.10,dD=0.,bj=.95 Zt e7,fo,jc,i1,ga YV hG{J qj zD x[3],y[3];J cw(J j=0)qb{F j>=qj?-1:ix[x Zd];}J dz(J j=0)qb{F j>=qj?0:max(0,-W[x Zd][y Zd]zl X hd()qb{qe v Zx(J zx F qX(dz(i)-cU Yy,0.,bj Yy zl;F bS*v(0 zl qg apply(qb cK&q,J&p zt*a=zp;J r[7],m zD qJ=ZD qe key Zx(J j){F aO[a Zd];};ZE qj ZC zt z=ix[x Za]zG a[z+1]==y Za){++jc;r[m++]=z zG qJ<0)qJ=z;}qz++i1;}qg aR=qJ>=0&&key(qJ)+dD Yy<zf 0,key(p Zu aR){++fo;p=qJ;}r[m++]=Y1;r[m++]=q.d;r[m++]=Y1+q.d-q.b zG q.b!=YS)r[m++]=Y1+q.d-YS;qj ze ZE m zN J z=r Za,v=key(z z5 z==p||v>=-cU Yy zr J j=qj zG j==capacity&&aO[x[ZF]]<=v zr zb j==capacity)--j;qz++qj Yc(j&&aO[x[ZF]]>v){x Zd=x[ZF];y Zd=y[ZF];--j;}x Zd=a Z5;y Zd=a[z+1]zd e7;}F aR zu;}qc ac{qy J S=ZN 23;J a4,im[2]={51,51},bx[2];X hm[2]={.30,.08};YR code(J x){F(S/2-x)>>23;}YR jz(J zx F i!=a4;}YR h8(J&a,J&b,J&c,J&d,J m zt r=code(m),aA=jz(r z5!bx[aA])F-1 Zj m==a)a+=r*S;Yt m==b)b+=r*S;Yt m==c)c+=r*S;qz d+=r*S;F aA;}qk hE{J*where,qB;}YV hB{hE a[512];J used ze qu c8(J&x,J d){a[used++]={&x,x};x+=d;}qu iK(J b=0){ql(used>b){qe[p,v]=a[--used];*p=v zu qu dH(J&x zM x<-S/2 zt r=code(x),k=jz(r);c8(x,r*S);c8(bx Zg,-1 zl}};}qk eM{J f[3],g[3],g9;X bB=0.,bA=0.,d4,as Z8 av;qu cW(qb YT hG&wait,qg jv,J k=0){
g9=wait.qj;ZE 3 zN f Za=wait.cw(i);g Za zQ 250000,wait.dz(i)zl av=(YT ck&2)&&(YT qP<0?g9||k<-1-YT qP:k<YT qP);bA=jv?YT bS:0.;d4=YT cU Yy;as=YT bj Yy;bB=beta*max(g Zn+bA*qX(g[1]-d4,0.,as),bA*as)+.01;}qi X dr(Y5 b,J c,J d,Z6,J z,J t=0 zt qJ[2]Yl s ze ZE g9&&s<2 zN J h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qJ[s++]=g Za;}J j zQ x,y),k zQ z,t),l zj j,k),m zQ max(x,y),max(z,t zA J jH=qX(-zf j,k),0,250000),jv=qX(-zf l,m),0,250000);J p zj{jv,zf qJ Zn,jH),qJ[1]});F beta*(max(0,qJ Zn-jH)+bA*qX(p-d4,0.,as)zl J ag;X beta,eF,dV;X ap,qI;cK qO,br;J qr,aG;qi qu da(X h,Y5 b,J c,J d,J nx){zb h>ap){qI=ap;br=qO;aG=qr;ap=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qr=nx;}qz{qI=h;br.a=a;br.b=b;br.c=c;br.d=d;aG=nx zu YM bi(Y5 b,J d){++aB;J YK;zn W[p Yb][p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yk][YE];J qL zQ x,zf y,z)),aD=-1 zG qL ZK){J jw ze aD=zY h8(x,y,z,jw,qL);qL zQ x,zf y,z Zu aD<0||qL ZK)F;}ll dc=ZT Yk-po Zm)Zl)*(pp Yk-pp Zm z5 Yv c+dc>B)F;X h=x+y+z-aO[p Yb]-aO[p Zm]-aO[p Yk]-YN)-dV*dc+Y4 Zi aD>=0)h-=zY hm[aD]Yy zG av&&h>qI-bB)h+=dr(a,b,b,d,x,y,z)Zj h>qI)da(h,a,b,b,d,qL==x?a:qL==y?d:a+d-b zl YM e6(Yu j){++aB;J YK;zn W[p[ZQ]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[ZF]][p Za],t=W[p Za][p[j+1]];J qL zQ zf x,y),zf z,t)),aD=-1 zG qL ZK){aD=zY h8(x,y,z,t,qL);qL zQ zf x,y),zf z,t Zu aD<0||qL ZK)F;}
ll dc=ZT Zd-po Za)*(pp Za-pp[ZQ])-ZT Za-po[ZQ])*(pp Zd-pp Za)+ZT Zd-po[ZF])*(pp[ZF]-pp Za)-ZT[ZF]-po Za)*(pp Zd-pp[ZF]z5 Yv c+dc>B)F;X h=x+y+z+t-aO[p[ZQ]]-aO[p Za]-aO[p[ZF]]-aO[p Zd]-YN)-dV*dc+Y4 Zi aD>=0)h-=zY hm[aD]Yy zG av&&h>qI-bB)h+=dr(ZQ,i,ZF,j,x,y,z,t)Zj h>qI)da(h,ZQ,i,ZF,j,qL==x?ZQ:qL==y?i:qL==z?ZF:j zl template<J bR>YR gs(Arm&f,Yh*aw,J iE){qb zn YG ag:n-ag,qK=n-x;J YK;J iq Ze,eW Ze,cI Ze,in Ze;J gE=n,g1=n,hs=n Zr t zo t<=qK zd t zt i=x+t,j=YG i:YF i;J a=YG i:n-i,b=ag;J jq=YG W[p Zm][YE]:W[p Yb][p[b+1]];J bt=YG W[p Yb][p[b+1]]:W[p Zm][YE];f.ok Zh=jq-(aO[p Yb]/2)>=iE;in Zh=bt-(aO[p Yb]/2)>=iE;J qV=YG sl Zd:sr Zd,qS=YG sr Zd:sl Zd;iq Zh=gE zQ gE,qS);f.floor Zh=g1 zQ g1,qV);J z=qV YZ(YG V[p Zd].aX:V[p Zd].suc)){J s=(YG ix Zf:YF ix Zf)-x zG s>0)z zQ z,s-1);Yt bR<0)hs zQ hs,-s zl eW Zh=z Zj bR<0)f.hs Zh zQ hs,g1 zl J b4 zD bL=qK z1 qr=qK z1 qj YP cg Ze zK t=qK;t>=1;--t){f.qr Zh=qr zG f.ok Zh)qr=t;cg Zh=bL zG in Zh)bL=t;}f.qr Zn=qr zK t=qK ZD t>=1;--t){zb eW[t+1]<t)cI[b4++]=t Z2 ql(b4&&eW[cI[b4-1]]>=t)--b4;J qo zQ t+zf iq Zh,aw Zh),b4?cI[b4-1]-1:qK);qj+=qo-t zG f.ok Zh){zb bR>0)za u=t Z2 u YC u)YB=t Z2 u YC u)bi<qn>(ag-u,ag-t,ag ZS{zb bR>0)za u=cg Zh;u<=qo;u=cg Zk)YB=cg Zh;u<=qo;u=cg Zk)bi<qn>(ag-u,ag-t,ag zl}F qj;}qi qu fa(Yh*aw zt iE=J(-aa*(eR+fC()*(gP-eR)zA
++eP Zt qB=aB;J qj=gs<1>(fO,aw,iE);qj+=gs<-1>(gQ,aw,iE);J as=n-ag Zr t zo t<=ag zd t){Yi gQ.hs Zh)Yc(as&&fO.floor[as]<t)--as YD as zT J qo zQ aw Zh,as);qj+=qo zG gQ.ok Zh){za u zo u YC u)bi<Y>(ag-t,ag,ag+u ZS za u=fO.qr Zn;u<=qo;u=fO.qr Zk)bi<Y>(ag-t,ag,ag+u zl aI=(aI*15+qj)/16;eS+=aB-qB;eT+=qj;}qu scan(){qI=ap=-1e100;Yh*aw=ef[aV(1000)<i8?10:aV(10)];qb zn ag;J YK zG aV(100)<fy){za i zj 1,x);i<=zf x z1 n)ZC zt l=le(p Za),r=ri(p Za);zI=l;j<=r zL{zb j<ZQ zM ri(p Zd)<i zr e6<qn>(j,i Yr j>i+1 zM le(p Zd)>i zr e6<Y>(i,j zl}}}zb dS==2||(dS&&aI>=fN&&aV(100)>=eQ)){fa(aw);F;}ll cA=aB;J as=n Zr b=x Z2 b<n zd b){Yi sr Zm z5!as zT J qo zQ b+zf as,aw[b-x]),n)Zj le(p[b+1])>x+1 zr bi<Y>(x,b,b z2 zK d=b+2;d YC d zM sl Yk<b-x zT qg bad=Y;zI:V[p Yk].aX)zb ix Zd>x&&ix Zd<=b){bad ZA qm;}zb bad zT bi<Y>(x,b,d zl}as=n Zr b=x ZD b>0;--b){Yi sl[b+1]z5!as zT J beg zj b-zf as,aw[x-b]),0 z5 ri(p Zm)<x zr bi<qn>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a+1]<x-b zT qg bad=Y;zI:V[YE].suc)zb ix Zd>b&&ix Zd<=x){bad ZA qm;}zb bad zT bi<qn>(a,b,x zl}as=n Zr a=x ZD a ZZ--a){Yi sr[a+1]);zI:V[YE].suc)zb ix Zd>x)Yi ix Zd-x-1 z5!as zT J qo zQ n,x+zf as,aw[x-a]zA za d=x Z2 d YC d zM sl Yk<x-a zT bi<Y>(a,x,d zl}aI=(15*aI+J(aB-cA))/16 zu;J ct=36,ey=9,dk=6 Zt er zD ep zD dw YP bv=3,dL=100 Zt ir,ip,hg,rok;template<J D>qg bz(eM&f,qb cK*aE=nullptr){qb zn Z7 f.ag:n-f.ag;J YK;
qe aA=[](J zx F Z7 i:YF i;}Z1 node Zx(J zx F p[aA(i)];}Z1 aq Zx(Yu j){F Z7 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Z1 rm=[](J zx F Z7 sr Za:sl[YF i];}Z1 lm=[](J zx F Z7 sl Za:sr[YF i];}YV hC{J a,c,v,w;X key;};hC dC[10];J qj ze qe b4 Zx(Y5 c){zJ rm(a z2)F Zj Z7 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;J v=aq(a,c),w=aq(c,a z5 aE zt qL zQ v,w)Zj qL>=-zY S/2||zY code(qL)!=zY a4||!zY bx Zn)F;qL==v?v+=zY a4*zY S:w+=zY a4*zY S zG zf v,w)ZK)F;dC[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZK)F;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zf 0,zf v,w))*.83+f.Y4 Zi qj==dk&&key<=dC[qj-1].key)F;J dX=qj<dk?qj++:qj ZD ql(dX&&dC[dX-1].key<key){dC[dX]=dC[dX-1];--dX;}dC[dX]={a,c,v,w,key};}zG aE){++ir;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}Z0 3 zL za k=j Z2 k<3 Ye){J a=Z7 h Zd:n-h Zg,c=Z7 h Zg:n-h Zd zG(bv==3||x==a||x==c)&&c>=a+2&&c<n)b4(a,c zl}Yt x<n){za c=x+2;c<n zd c)b4(x,c)zK a ze a<x-1 zd a)b4(a,x zl J ml Ze,mr Ze Z8 fE=Y zK u ze u<qj zd u){++ep Z1[a,c,v,w,ignore]=dC Zk;J jf=c-a,ho=a,hi=c zK d=c Z2 d<=zf n,c+ct)zd d){zb lm(d)<jf zT qg bad=Y zG d>c z2 ZO:(Z7 V[node(d)].aX:V[node(d)].suc)){J t=aA(ix Zf z5 t>a&&t<=c){bad ZA qm YX bad zT hi=d;}zb hi==c zr ml[c]=mr[c]=n Zr i=c ZD i>a;--zx ml Za zQ ml[i+1],lm(i+1 zA mr Za zQ mr[i+1],rm(i z2 zl J dB=n;J ox=Z7 po[c]-po Yb:po[n-a]-po[n-c];J px=Z7 pp[c]-pp Yb:pp[n-a]-pp[n-c]Zr b=a Z2 b<=zf c-1,a+ct)zd b){dB zQ dB,rm(b zA zJ dB zT
ZO:(Z7 V[node(b)].suc:V[node(b)].aX)zt t=aA(ix Zf z5 t<=c)ho zj ho,t Yr ho>b zr J qo zQ{hi,b+dB,b+jf+mr Zm})zK d zj c z1 b+jf-ml Zm);d YC d zM b==a+1&&d==c+1 zr++dw;hg+=aE!=nullptr;J oy=Z7 po Yk-po Zm:po[n-b]-po[n-d];J py=Z7 pp Yk-pp Zm:pp[n-b]-pp[n-d]Zt dc=D*(zX px)*oy-zX ox)*py z5 Yv c+dc>B zr J m=aq(b,d),t=aq(d,b);J qL zQ zf v,w),zf m,t Zu qL ZK zr X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dV*dc-f.beta*max(-250000,zf qL,0))+f.Y4 Zi aE){++rok;z-=zY hm Zn Yy;}zb f.av&&z>f.ap-f.bB)z+=Z7 f.dr(a,b,c,d,v,w,m,t):f.dr(n-d,n-c,n-b,n-a,v,w,m,t z5 z>f.ap){f.br=f.qO;f.aG=f.qr;f.qI=f.ap;f.ap=z;fE=qn Zj D>0){Y3 a=a;Y3 b=b;Y3 c=c;Y3 d=d;}qz{Y3 a=n-d;Y3 b=n-c;Y3 c=n-b;Y3 d=n-a;}J where=qL==v?a:qL==w?a+d-b:qL==m?d:a+d-c;f.qr=Z7 where:n-where zu}}zb aE&&fE)++ip;F fE;}qc aZ{X out Ze,in Ze,err ze ll gc zD eD ze qk iU{J x,y,w;X qf;};iU fj[128];J qj zD h1=2100,qK YP d7 Ze Ze,jA zo X hx=.039,aK=.1,dz=.25,gA=.03;qu init(){YA)qQ(d7 Za,W Za,qD W Za zl qu sample(J k,X qf){zn zp Zg,y=zp[k+1];fj[qj++]={x,y,d7 Zc Zf,qf};}qu cP(qg eH){X bs=fj[qj-1].qf Ys qj ZD i ZZ--zx qe[x,y,w,qf]=fj Za zG i+1<qj||!eH){X gap=(bs-qf)*aq;X c5=(-w+out Zc+in Zf z5 c5>aK Yy){X e=qX(gap-c5,-aa,aa)zd gc;err+=abs(e);out Zc=qX((1.-hx*gA)*out Zc+hx*e,-dz Yy,dz Yy);in Zf=qX((1.-hx*gA)*in Zf+hx*e,-dz Yy,dz Yy zl}bs zj bs,qf zl qj ze}qu sync(zM ei-qK<h1)F zd eD;qK=ei;J x Ze,y Ze;YA)x Za=J(out Za),y Za=J(in Za);
YA)zF zc j)W Za Zd=d7 Za Zd-x Za-y Zd;J YK;YA)aO[p Za]=W[p Za][p[i+1]]zu qc dq{qy J gK=4096,hH=gK*4,gM=8192;qN U=uint64_t YV bO{U a[8]{};qu set(J zx a[i>>6]|=U(1)<<(i&63 zl qu gY(J zx a[i>>6]&=~(U(1)<<(i&63)zl qg ci(J i)qb{F(a[i>>6]>>(i&63))&1;}qg aT(qb bO&b)qb{U v ze zF<8 zL v|=a Zd&b.a Zd;F v!=0 zu YV aY{bO an,aP;U aX[16],qM;J d,bt,fH Z8 ds;}YV eK{ll dc;X val;float qC;J qJ,h3,k,qr;};aY GA[gK],GB[gK];eK cm[hH],aJ[gK];J cF Ze[gK],aA[gM],bo,a8;bO bl Ze,qG Ze,hY Ze,ca Ze;J ge Ze Ze,cnt Ze;U bW Ze,op Ze,table[64][256];X w Ze Ze,hQ Ze,cT,gU,g2=-1.25,fe=-.22,gamma=-.11,il=-.016 Z8 d9;J bw=7,fv ze X a9 zD fZ=89;X used=0.,g5=.862;J cz=640,cn=120,aw=12,fn zo YR rk(J x){F d9&&x?YF x:x;}ll hn zD g3 zD iw zD gg zD es zD hp ze X bM,a7;ad aU;J hq Ze,gz Ze,ij Ze,gd Ze Z8 dn=Y;X cr=.285,shift=0.,gS Ze;qu aG(){shift=0. Zr zU){zn aU.a[rk(t)],k=rk(ix Zc);hq Zh=k;gz Zg=t;ij Zg=hq[t-1];gd[hq[t-1]]=k;}gd[hq[n]]ze zE zc zx X v zj cT,w Za[gd Za]);gS Za=v;shift+=cr*(v-hQ Za zl}qi X dy(J k,qb bO&r){zn gd Zg;X a=k==n||r.ci(k z2?hQ Zg:cT;X b=!x||r.ci(x)?gS Zg:cT;F a+cr*(b-a zl YR gq(qb aY&z,J t,J k){F z.fH+z YW.ci(hq Zh)-(gz Zg<=t zl qu cW(zt YK;aY&bI=GA Zn;bI zZ bI.ds ZA bI.bt ze aJ Zn={0,0.,0.f,0,0,0,-1};a8 zo X q=zB max(Yv g,1);gU zj Yv g,1)*bD;cT=0.;U x=1399123439;zE zc zx qG Za zZ hY Za zZ bl Za zZ ca Za zZ cnt Za YP u=p[rk(i)];op Za=d9?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bW Za=x;zF zc j){
J v=p[rk(j)];J r=d9?E[v]Zk.e:E Zk[v].e;w Za Zd=(d9?W[v]Zk:W Zk[v])+lround(zB aq*r)-q*r Zj w Za Zd>=aa*g2||j==i z2 ca Za zR j zl hQ Za=w Za[i==n?0:i+1];cT+=hQ Za;}cT=cT/(n z2+fe Yy;aG zm YQ zt u=p[rk(i)];qb eL&h=V Zk;hY[d9?YF h.l:h.r]zR i);qG[max(d9?YF h.r:h.l,i-cn)]zR i);Zp de=d9?h.suc:h.aX Zj de zW)bI.aP zR i)zK v:de){J j=rk(ix[v]z5!bl Za.ci(j)){bl Za zR j);ge Zd[cnt Zd++]=i zu bI YW zR i);bI.qM^=bW Za;}aJ Zn.val=shift-dy(0,bI YW)zK t=2;t zc t)za q ze q<8 zd q)qG Zh.a[q]|=qG[t-1].a[q];U bq ze z3){zJ(j&31))bI.aX[j/32]=bq;bq+=op Zd;}Zz);table Zd Zg=table Zd[k&(Y2)]+(i<=n?op Za:0 zl}qi U qB(qb aY&g,J k zt i=k>>5,b=i*4;qq r=qq(g YW.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aX Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gL{X cr=.41,as=1.25;float bs Ze Ze;qu init(){ZU zp[rk(i)],r=d9?YF Zb l:Zb r Zt ae Zo t=n;t>=i;--t zM t<r Y7 bl[t+1].ci(i)){ae+=zX J(op Za))*J(op[t+1]>>32)-zX J(op Za>>32))*J(op[t+1]);ae zj ae,0LL ZS ae ze bs Zh Za=float(cr*zf as Yy,gU*ae)zl}}qi X fx(qb aY&g,J t,J first){zb first>t)F 0.;X q=0. Ys first>>6;i<=(t>>6)zN U az=g YW.a Za zG i==t>>6)az&=~U(0)>>(63-(t&63 zA ql(az){q+=bs Zh[64*i+qs(az)];az&=az-1 zu F q zu qi float iI(){zb bo<=cz)F-1e30f;qE(cm,cm+cz,cm+bo,[](qb eK&a,qb eK&b){F a.qC>b.qC;});bo=cz;F cm[cz].qC;}qg optimize(zC X ba=ab;cW zm gL::init zm aY*av=GA,*qr=GB Zr zU zM zO bo ze float dp=-1e30f zK g ze g<a8 zd g){
zJ(g&255)&&zO aY&z=av[g]zd iw;J f zD ak ze ZE 8 zN U az=z YW.a Za YD f&&az)f=i YL(az);U d=az&hY Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZD qm;}ak=i YL(d zl}zb ak<0 zr zb t-f>cn zM ak&&ak!=f zr ak=f;}X i6=gL::fx(z,t,f);J d=z.d+z YW.ci(t)Z1 dr Zx(J k){++hn;J nd=d-(k<=t),bd=gq(z,t,k z5 zf nd,bd)>aw)F;U a=qB(z,k)Zt e5=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32);X val=-1e100;J jo=-1 Zr h=z.bt;h ZZ h=aJ ZM.qr){++g3;X r=aJ ZM.val+w[aJ ZM.k]Zg zG r>val)val=r,jo=h;}val-=gU*e5 zG z YW.ci(Y2))val+=(1.-cr)*(cT-hQ[Y2]);J b=ij Zg zG z YW.ci(b))val+=cr*(cT-gS Zm z5 t==n)val+=w Zg Zn-dy(k,z YW);X jD=dn?nd+cr*(bd-nd):X(zf nd,bd zA float be=val+i6-(k<=t?gL::bs Zh Zg:0.f)+aa*jD*(gamma+il*jD)Zj fn&&((k==t&&z.ds)||(k==hq Zh Y7 z.fH)))be=1e30f zG be<dp)F;cm[bo++]={aJ[jo].dc+e5,val,be,jo,g,k,nd}zG bo==hH)dp=iI(zl zG ak){zb z.aP.ci(ak)&&qG Zh.ci(ak))dr(ak ZS{ZE 8 zN U az=z.aP.a Za&qG Zh.a Za YD az zr zb g2>-9.){U iZ Zo h=z.bt;h ZZ h=aJ ZM.qr)iZ|=ca[aJ ZM.k].a Za zG i==f/64)iZ|=U(1)<<(f&63);az&=iZ;}ql(az zt k=i YL(az);az&=az ZD dr(k zl}}}zJ bo zg iI zm gg+=bo Zj t==n zT qY(aA,0,qD aA);a8 Zo h ze h<bo zd h){qe u=cm ZM;J k=u.k;cF Zh ZM=(u.qJ<<9)+k;qb aY&z=av[u.h3];bO r=z YW;r.gY(k);U qM=z.qM^bW Zg;J dX=qM&(gM-1)Yc(aA[dX]){ZI ba=qr[aA[dX]-1]Zj ba.qM==qM Y7 memcmp(&ba YW,&r,qD r)zT dX=(dX z2&(gM-1 zl zJ aA[dX]){aY&y=qr[a8];aA[dX]=++a8;y=z;y.qM=qM;y YW=r;y.fH=gq(z,t,k);y.d=u.qr;y.bt=ZD y.ds=!y.d;y.aP.gY(k);ZE cnt Zg zN
J v=ge Zg Za YD r.aT(bl[v]))y.aP zR v zl za i=(k>>5)Z2 i<=n/32 ZC)y.aX Za-=op Zg;}aY&y=qr[aA[dX]-1];u.qr=y.bt;y.bt=h;u.val-=dy(k,r);aJ ZM=u;}swap(av,qr zl++es;bM=-1e90;J at=ZD ZE bo ZC)zb cm Za.val>bM&&Yv c+cm Za.dc<=B)bM=cm Za.val,at=i zG at<0 zg ad cJ=qp;cJ.a[rk(n)]=zp[rk(cm[at].k)]Zr i=n-1,h=cm[at].qJ;i;--i zt z=cF Za ZM;cJ.a[rk(i)]=zp[rk(z&511)];h=z>>9;}cJ.qF Zi cJ zw>ab+1e-14){++hp;ae=cJ;ab=cJ.qf zm a7 YO(Q+100000*(n-1)zl zy}qg cp=Y;qu fP(X af){zJ cp&&af>=.25){aU=ae;cp=qn zu qu final(zC X qx=zh Zj qx+.004>=qo)F;ZH a9=0. YD cp)aU=qp;ZU zp Za;a9+=zf i-le(x),120)+zf ri(x)-i,120 zl a9*=.5/n zG a9>fZ)F;X aF=qx+(qo-qx)*(a9>53?.55:.92);X g0=sqrt(480./n)*qX(sqrt((aF-qx)/.49),.25,1.1);J qW=qX(J(cz*g0),64,1800),dF ze X ex=0.;ZE bw zN X a=zh,qV=aF-a Zj qV<.004||dF>=3 zT d9=(i+fv)&1;ZH dn=i>=3;cz=qW zG i>=2){cz=qX(J(qW*(.72+fC()*.93)),64,2048);cn=43+aV(137);g2=-.95-.55*fC zm gamma=-.038-.14*fC zm fe=-.095-.215*fC zm il=-.004-.018*fC(Yr ex>0 zM qV<ex*74 zT cz zQ cz,J(zf 3000.,qV*.82/ex))zl X c8=ab YD optimize(aF)zT X eh=(zh-a)/cz;ex=ex?.4*ex+.6*eh:eh zG ab>c8+1e-14)dF ze qz++dF;}used+=zh-qx zu qc hM{X qf Ze,hr;X hS(J t){F qX(.83*qf Zh,-.65 Yy,.65 Yy zl qu jh(J t,X qr){X y zj 0.,qr)-max(0,-W[zp Zh][zp[t+1]]);X a=qX(y,-2. Yy,2. Yy);hr+=.0017*(a-hr);qf Zh+=.116*(a-hr-qf Zh zl}qc au{J ck=1,f1=5;X dD=.09,h2=.35,gk=.14,hj=.69 Zt f5,gb,fE,eu YV fK{cK bb,other;J bu,qW,qj;X aD,fH Z8 bN;
qu reverse(zY hB&du){du.iK(qW);J a=bb.a,b=bb.b,c=bb.c,d=bb.d;cK m{a,a+d-c,a+d-b,d,0,{}};m.gZ zm m.apply zm za i:{a,b,c,d})aO[zp Za]=W[zp Za][Yz];--YU qj zu;}J et=7;X h4=.275,jb=.067,iM=.94;X ja=.47,js=.59,eE=.024,i1=.32;X fV=1.,jk=.50,iL=1.012,eo=2.3,eh=.8;J i5=9,hX=43,fW=40,gj=3;qc eI{qy J K=4;J a2 Ze,aK Ze,aL,hv Ze,target Ze Ze,bQ Ze;J q,cC[K]Ze,qw[K]Z8 cL(J zx ZL<bQ Za Ye YY target Za Zg zG aK Zd==aL zr zJ a2 Zd){a2 Zd YI F qn zu ZL<bQ Za Ye YY target Za Zg zG aK Zd==aL zr aK Zd=aL zG cL(a2 Zd)){a2 Zd YI F qn zu F Y;}qg gn(qg){z4 a2 Za=hv Za=bQ Za ze zI=i Z2 j zc j){zn zp Za,y=zp Zd zG aM Zc Zf||Zb r<=V Zf.l)target Za[bQ Za++]=j zu za i=n;i;--zx++aL;cL(i zl q ze YQ)zb a2 Za)hv[a2 Za]YI qz++q Zj q>K||q<2 zg q ze YQ)zJ a2 Za){qw[q]ze zI YI j;j=hv Zd)cC[q][++qw[q]]=zp Zd zd q;}F qn zu qc hJ{qN fJ=qq char;qy X fi=-1e90;qy J as=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J fI[4][4]Ze,qt[4]Ze,cP[4]Ze,beg Ze,L Ze,H Ze;J jB Ze Ze,b4 Ze Ze,aL Ze Ze,fp Ze,qV[4][4]Ze,qS[4][4]Ze YV jx{J r zD m zD c ze unique_ptr<X[]>eY;unique_ptr<J[]>en;unique_ptr<fJ[]>trace;qu reserve(Y5 b,J t){zb r<a)eY.qH(),eY.qH(new X[r=a]z5 m<b)en.qH(),en.qH(new J[m=b])Zj c<t)trace.qH(),trace.qH(new fJ[c=t]zl}dT;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hz,ar,iu,used;qi X c6(Yu k,J y){F co*(zX O Za[d Za]-O Za Zg)*V Zf.p-zX P Za[d Za]-P Za Zg)*V Zf.o zl qu iy(J d8 zt id[]={0,1,2,3};
ZE eI::q ZC)zF<i zL zb eI::qw[id Za]>eI::qw[id Zd])swap(id Za,id Zd);ZE 4 zN d Za=i<eI::q?eI::qw[id Za]:0 zK u zo u<=d Za zd u){J y=x Za Zk=eI::cC[id Za]Zk;ch Zf YI r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZE 4 zN za u zo u<=d Za zd u Yq x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]z2 Z0 4 zL fI Za Zd Zk=fI Za Zd[u-1]zK p:V Zf.aX)fI Za[ch[p]]Zk zj fI Za[ch[p]]Zk,r[p]zl hi Za[d Za]=n zK u=d Za;u;--u)hi Za[u-1]zQ V[x Za Zk].r,hi Za Zk)ZD}J m ze z4 J y=zp Za;fp Zf=i zG ch Zf)beg[++m]YI}beg[m+1]=n Z2 Z3 4 zd j zt k Zo u ze u<=d Zd zd u){zb u>d8)lo Zd Zk zj lo Zd Zk,fp[x Zd[u-d8]]z5 u+d8<d Zd)hi Zd Zk zQ hi Zd Zk,fp[x Zd[u+d8+1]]-1)Yc(k<d Zn&&fI Zn Zd[k+1]<=u)++k;qt Zd Zk=fI Zd Zn Zk;cP Zd Zk=k zu za zk<4 ZC)Z3 4 zL zb i!=j zt a zD b Zo u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Yb<lo Za Zk||a<fI Za Zd Zk))++a Yc(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&fI Zd Za[b+1]<=u)++b;qV Za Zd Zk=a;qS Za Zd Zk=b zu J l zD h ze zE<=m zN ql(h<d Zn&&lo Zn[h+1]-h-1<=i)++h Yc(l<d Zn&&hi Zn[l]-l<i)++l;L Za zj l,beg[max(0,i-d8)]-i);H Za zQ h,beg[zf m,i+d8)+1]-1-i zl X g zj 1,Yv g);co=g*bD Z1 al Zx(J u,J v){F E Zk[v].g-zB g*E Zk[v].e;}Zr v zo v zc v){X qW=al(x[ch[v]][r[v]-1],v)zK u ze u zc u)w Zk[v]=al(u,v)-qW;}za u ze u zc u)ZL<=d Zn Ye){a Zk Zg=w[x Zn Zg]Zk;b Zk Zg=w Zk[x Zn Zg];z Zk Zg=c6(0,k,u zl}qN D2[[gnu::vector_size(16)]]=X;qN I2[[gnu::vector_size(16)]]=Zv;qi D2 load(qb X*p){D2 v;qQ(&v,p,16);F v;}
qi I2 f9(qb ll*p){I2 v;qQ(&v,p,16);F v;}qi qu store(qu*p,Zp v){qQ(p,&v,16 zl qi D2 mx(D2 x,D2 y){F x>y?x:y;}X bp(J d8,ad&out,zC ar=iu=used=hz ze zJ eI::gn(Y)||eI::q>4){hz=2;F fi;}iy(d8);J K=d Zn z1 A=d[1]z1 B=d[2]z1 C=d[3]z1 sz=B*C*K;dT.reserve(4*sz,A*B*C,zf as,A*sz zA X*eY=dT.eY.get zm J*en=dT.en.get zm fJ*trace=dT.trace.get zm qY(aL,-1,qD aL);J v[4]Yl dj[]={0,0,C,1}zK&u=v[1];u<A zd u)za v2=qV[1][2]Zk;v2<=qS[1][2]Zk zd v2){v[2]=v2 Zr v3 zj qV[1][3]Zk,qV[2][3][v2]),e zQ qS[1][3]Zk,qS[2][3][v2]);v3<=e zd v3){zJ(iu++&1023)Yo>=qo){hz zo F fi;}v[3]=v3;J h=u+v2+v3;J l=L ZM,p=H ZM,id=v2*C+v3 Zr zk<4 ZC YY v Za;l zj l,max(qt Za Zd,lo Za Zd-h zA p zQ p,zf cP Za Zd,hi Za Zd-h)Yr l>p zr zb ar+p-l+1>as){hz=3;F fi;}en[u*B*C+id]=ar-l;fJ*ic=trace+ar;ar+=p-l+1 Zt hy Ze;qY(hy+l,0,(p-l z2*qD(ll zA X*gr=eY+id*K;J qK[]={0,x[1]Zk,x[2][v2],x[3][v3]}zK zk<4 zN X*bZ=gr+i*sz YD v Za){fill(Yw z5!h)bZ Zn ze qa;}J j=v2-(i==2),k=v3-(i==3)Zj aL Zd Zg!=u-(i==1)){fill(Yw);qa;}J ll zj l,jB Zd Zg),rr zQ p,b4 Zd Zg)Zj ll>rr){fill(Yw);qa;}fill(bZ+l,bZ+ll,fi);fill(bZ+rr z1 bZ+p z1 fi);J y=qK Za;X f Zo c zo c<i zd c)f+=c6(c,v[c],y);X d1=i==1?0:w[qK[1]]Zf,d2=i==2?0:w[qK[2]]Zf,d3=i==3?0:w[qK[3]]Zf;X*gB=gr-dj Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gB+k)+load(a Zf+k),e1=load(gB+sz+k)+d1,e2=load(gB+2*sz+k)+d2,e3=load(gB+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bZ+k,e+load(z Zf+k)+f);store(hy+k,f9(hy+k)|(t<<(i*2))zl za k=k0;k<=rr Ye){X e0=gB Zg+a Zf Zg,e1=gB[sz+k]+d1,e2=gB[2*sz+k]+d2,e3=gB[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=Yn|((e1>e0)&(p1<=p0 zA bZ Zg zj p0,p1)+z Zf Zg+f;hy Zg|=t<<(i*2 zl}gr[l]=h?fi:0.;ic Zn=hy[l]zK k=l Z2 k<=p Ye){X e0=gr[Y2],e1=gr[sz+Y2]+b[qK[1]]Zg,e2=gr[2*sz+Y2]+b[qK[2]]Zg,e3=gr[3*sz+Y2]+b[qK[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ic[k-l]=hy Zg|Yn|((e1>e0)&(p1<=p0 zA gr Zg zj p0,p1 zl++used;aL[v2][v3]=u;jB[v2][v3]=l;b4[v2][v3]=p zu X ae=fi;J h=ZD ZE 4 ZC)zb eY[(i z2*sz-1]>ae)ae=eY[(i z2*sz-1],h=i zG h<0){hz=4;F fi;}ZE 4 ZC)v Za=d Za;out=qp zK t=n;t;--t zt where=en[(v[1]*B+v[2])*C+v[3]]+v Zn;
#line 474 "BeaconHarbor-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yv g),jj=ZJ g-Yv g-co*(ZJ c-Yv c)-g*zB(ZJ e-Yv e);F jj zu qc hJ{J cn=8,dG,hp,all;X di,eb Z8 iA(zt cI[4],c ze ZU ae.a Za,j ze for(;j<c zd j zt z=cI Zd zG aM Z5 Zc||V Z5.r<=Zb l zT}zb j==c zM c==4 zg cI[c++]=x zu zy}qu fu(zC X qt=zh zG qt+.01>=qo||!iA())F;qp=ae;zJ eI::gn(Y))F;J ar zo ZE eI::q ZC)ar*=eI::qw Za Z2 J d8=ar<(Y0)*25.e6?n:zf n,cn);J dF ze ZE 20&&dF<2 Yo+.005<qo zN ad out;X a7=bp(d8,out,qo-.003 z5 hz)qm zd dG;all+=d8==n Zj a7>1.e-8&&ZJ c<=B&&out zw>ab Zs){X ba=ab;qp=out;qR()zd hp;dF ze eb YO(Q+100000.*(n-1)ZS{zb d8==n zT d8 zQ n,d8*2)zd dF zu di=zh-qt zu qc bT{qN Bits=Zw;X qf(ll c,J g,J r){F(g==0&&n>1?-60.:log((X)max(1,g)))-c*bD-zB r;}qg fD(ad&p){Bits used;ZU p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(b8 Zc&~used).any()zg used zR x zl F p.c<=B;}}qc b5{qy J M=10,T=ZN M YV iV{J a,b,o,p,qt,l,r;}YV bX{ll c;J g,r,cA;}YV hO{J cA,v;}YV hD{J m zD L[M],R[M],bl[M],dm[M];iV q[M];aQ a7[M][M]Zt a6,ek[M][M];J dg,dh,i7[M+1]Zt O[T],P[T],cf[T],hP;J b2[M],qv[M+1];};J hh,cd,fY,iG,cO,fE,hU;X aD,dd Z8 iz(hD&d,Yp ZX aW,J qP){Yh m=d.m=aW.qw Zi m<2||m>M Yd bc Ze,qC Ze,fm Ze Yl d6 Ze zZ fill(bc,bc+N,-1);ZE m zN J t=aW Za zG t<1||t+qP-1>n||(i&&aW[ZQ]+qP>t)zg zn ZR Zh,y=ZR[t+qP-1];bc Zc=bc Zf YI d.q Za={x,y,Zb o+(qP>1?V Zf.o:0),Zb p+(qP>1?V Zf.p:0),t,max(Zb l,V Zf.l-qP z2,zf Zb r,V Zf.r-qP z2};d.dm Za=i&&aW[ZQ]+qP==t;}
z3 zt z=ZR Zd;qC Z5=j Z8 fixed=bc Z5<0;fm Zd=fm[ZF]+(fixed?V Z5.o:0);d6 Zd=d6[ZF]+(fixed?V Z5.p:0);}d.a6=a.c;d.dg=a.g;d.dh=a.e;d.hP Zo x ze x<m zd x){ZI u=d.q Zc;J l=u.l,r=u.r,hw Zo z zo z zc z)zb bc Z5<0){zb b8[u.a]Z5||b8[u.b]Z5)l zj l,qC Z5 z2 Zj aM[u.a]Z5||aM[u.b]Z5)r zQ r,qC Z5-qP);}Yt bc Z5!=x&&(b8[u.a]Z5||b8[u.b]Z5))hw|=ZN bc Z5;d.bl Zc=hw;d.L Zc=l;d.R Zc=r;d.hP+=u.p Zr k ze k<m Ye){Yh t=aW Zg;d.ek Zg Zc=zX fm[t-1])*u.p+zX d6[n]-d6[t+qP-1])*u.o;d.a7 Zg Zc={0,0};zJ d.dm Zg)d.a7 Zg Zc=d.a7 Zg Zc+E[ZR[t-1]][u.a]Zj k+1==m||!d.dm[k+1])d.a7 Zg Zc=d.a7 Zg Zc+E[u.b][ZR[t+qP]]Zj l<=t&&t<=r)d.b2 Zg|=ZN x;}d.a6-=d.ek Zc Zc;d.dg-=d.a7 Zc Zc.g;d.dh-=d.a7 Zc Zc.e Zj d.dm Zc){qe e=E[d.q[x-1].b][u.a];d.dg-=e.g;d.dh-=e.e;}ZO ze y<x zd y)d.a6-=zX d.q Zf.o)*u.p;}d.O Zn=d.P Zn=d.cf Zn ze Yh gH=(ZN m)-1 Zr qv zo qv<=gH zd qv){zn zi(qq)qv),k=qv^(ZN x);ZI u=d.q Zc;d.O[qv]=d.O Zg+u.o;d.P[qv]=d.P Zg+u.p;d.cf[qv]=d.cf Zg Zr v=k;v;v&=v-1){Zp y=d.q[zi(qq)v)];d.cf[qv]+=zf zX u.o)*y.p,zX y.o)*u.p zl}F d.a6>=0&&d.dg>=0&&d.dh ZZ}qg cD(qb bX&a,qb bX&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qg dr(ZP bX>&v,bX a,J as){for(Zp b:v)zb cD(b,a)){++cO;F Y;}size_t n ze for(Zp b:v)zJ cD(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qe key=[](qb bX&q)->X{F.000015*q.g-zB q.r-YS*bD;}Z1 it=min_element(v zz v zS[&](qe x,qe y){F key(x)<key(y zl)Zj key(*it)>=key(a)){++hU;F Y;}*it=v.back zm v.pop_back()zd hU;}zy}
qg bp(ad&out,Yp ZX aW,X qo,J as,J qP=2){qb X qt=zh zG Y0<.003 zg hD d{}YD iz(d,a,aW,qP))F Y zd hh;Yh m=d.m,gH=(ZN m)ZD ZP ZP bX>>h((ZN m)*m);ZP hO>a3{{0,-1}};a3.reserve(4096);X qW=a zw,ae=qW;J bP ze bX cM{}Z1 push Zx(J qv,J x,bX q){zb qv==gH){X cH=bT::qf(YS,q.g,q.r z5 cH<=ae Zs)F;ae=cH;bP=a3.qw zm a3.qh({q.cA,x});cM=q;}qz{ZI hV=h[qv*m+x]YD dr(hV,q,as))F;a3.qh({q.cA,x});q.cA=J(a3 zq)ZD hV.qh(q);}}Zt c7[M][M+1]zZ zF<m zL{c7 Zd[m]=ZV 55 zK k=m ZD k ZZ--k)c7 Zd Zg=(d.b2 Zg&(ZN j))?zf d.ek Zg Zd,c7 Zd[k+1]):c7 Zd[k+1];}qe e9 Zx(J qv,J k,J y,J x,J rem,bX v){qe e=d.a7 Zg Zc zG k&&d.dm Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ek Zg Zc+d.O[qv]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zt lower=d.cf[rem]+(d.O[qv]+d.q Zc.o)*d.P[rem]Zr d0=rem;d0;d0&=d0-1){lower+=c7[zi(qq)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iG;push(gH^rem,x,v zl}Zr x ze x<m zd x)zb(d.b2 Zn&(ZN x))Y7 d.bl Zc)e9(0,0,0,x,gH^(ZN x),{d.a6,d.dg,d.dh,0})Z8 fF=qn Zr qv zo qv<gH zd qv){zb zh>=qo||a3 zq>195000){fF=Y;qm;}J qV=d.b2[zs(qq)qv)]&~qv,k=zs(qq)qv z5!qV zr++fY Zr i=qV;i;i&=ZQ){zn zi(qq)i z5 d.bl Zc&~qv zr Yh rem=gH^(qv|(ZN x zA za b=qv;b;b&=b-1){J y=zi(qq)b);for(qe v:h[qv*m+y])e9(qv,k,y,x,rem,v);}}}cd+=fF;aD+=zh-qt;zJ bP zg out=a Zr i=m ZD i ZZ--zx zJ bP zg qb qe z=a3[bP];qb qe q=d.q[z.v];ZJ a[aW Za]=Y1 zG qP>1)ZJ a[aW Za+1]=q.b;bP=z.cA;}ZJ qF Zi bP||ZJ c!=cM.c||ZJ g!=cM.g||ZJ e!=cM.r||!bT::fD(out)zg++fE;dd zj dd,ae-qW);zy}}qc em{
qy J gN=11 YV hA{J to;float ao;}YV gJ{J n;J a[9];X v;}YV dQ{zV at;X ao;};J hT,eC,e8,gX,f3,fB,fL;X aD,dd;X qf(X G,ll c6,qb aQ&e){F e.g-G*(bD*c6+zB e.e zl ZP dQ>dv(Yp J ce,X aF){qb X G zj 1,a.g),i9=ce==0?.88:ce==1?.23:1.41;J P Ze Yl O Ze zZ za k zo k zc k){zn ZR Zg;P Zg=P[Y2]+Zb p;O Zg=O[Y2]+Zb o;}ZP pair<float,J>>qU;array<ZP hA>,N>dR Z1 bz Zx(Yu j){qb zn ZR Za,y=ZR Zd Zt o=O[ZF],p=P[n]-P Zd Zj i<j)o-=Zb o;qz p-=Zb p Zt gO=zX O[ZQ])*Zb p+zX P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gO;};z4 zJ(i&7)Yo>=aF zT qb zn ZR Za;qb qe ba=E[ZR[ZQ]]Zc+E Zc[ZR[i+1]];ZP hA>v;zI=Zb l;j<=Zb r zL zb abs(i-j)>1){Yh l=ZR[ZF],r=ZR[j+1],y=ZR Zd;qb qg a0=l&&aM Zc[l],b0=r&&b8 Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)zr qb qe e=E[l]Zc+E Zc[r]-ba;X ao=qf(G,bz(i,j),e)+(1-i9)*G*bD*bz(i,j)-14500.*(a0+b0);ao+=ce==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zu ao>-45000.)v.qh({j,float(ao)});}qe eV=[](qe a,qe b){F a.ao>b.ao;}Zj v zq>gN){qE(v zz v.qx()+gN,v zS eV);v.resize(gN zl zJ v zW){sort(v zz v zS eV);qU ZW(-v Zn.ao,i);dR Za=qO(v zl}J fc zQ 27,J(qU zq Zu J(qU zq)>fc)qE(qU zz qU.qx()+fc,qU.qo(zA qU.resize(fc);sort(qU zz qU.qo(zA ZP dQ>out,ba Z1 dr Zx(qb gJ&b,X cH){zV at(b.a,b.a+b.n);sort(at zz at.qo(zA cH+=480.*b.n;for(ZI u:ba)zb u.at==at){u.ao zj u.ao,cH);F;}ba.qh({qO(at),cH});}Z1 cmp=[](qe a,qe b){F a.v>b.v;};for(qe[_,u]:qU)zb zh<aF){ZP gJ>a4{{1,{u},0.}},qr;float jl=-95000.f;
za d zo d<=7 Y7 a4 zW Yo<aF zd d){qr Zy for(Zp b:a4)for(qe[j,ao]:dR[b.a[d-1]]){zb j==u&&d>=3){++gX;dr(b,b.v+ao);qa;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ao<jl zr gJ v=b;v.a Yk=j;v.n=d Z2 v.v+=ao;qr.qh(v)zd e8;}zb qr zq>11){qE(qr zz qr.qx()+11,qr zS cmp);qr.resize(11 zl a4.swap(qr);}}qe qC=[](Zp a,Zp b){F a.ao>b.ao;};sort(ba zz ba zS qC);Yh b4=min<J>(17,ba zq);f3+=ba.qw zm ZE b4 zN zb zh>=aF zT zb i<8)ZJ qh(ba Za);zI=i Z2 j<b4 zL{zV v;set_union(ba Za.at zz ba Za.at zS ba Zd.at zz ba Zd.at zS back_inserter(v Zu v zq<5||v zq>b5::M||v==ba Za.at||v==ba Zd.at zr qg dup=Y;for(Zp z:out)zb z.at==v){dup ZA qm;}zJ dup)ZJ qh({qO(v),.56*(ba Za.ao+ba Zd.ao)+2500.})Zj out zq>=27 zT}zb out zq>=27 zT}sort(out zz out zS qC);F out;}qg fu(ad&out,Yp J ce,zC qb X qt=zh zG n<31||Y0<.025 zg++hT Z1 a8=dv(a,ce,zf qo-.010,qt+.047 Zu a8 zW)F Y zd eC;ad ae=a Z8 good=Y;J k ze for(ZI[v,r]:a8){zb zh+.004>=qo||k>=10)qm Ye zd fB;ad p zG b5::bp(p,a,v,zf qo,zh+.018),19,1)&&p zw>ae zw Zs){ae=p;good=qn zd fL;}}aD+=zh-qt;zJ good zg out=ae;dd zj dd,ae zw-a zw);zy}}qc b6{qy J iN=6 YV cx{J i zD j zD k zD eZ zD e4 ze ll al ze aQ g{};X qC=-1e90;}YV iR{cx a[iN];J n ze};J ii,cd,gl,iD,dI,fk,dd,gv;Zv fB,cF,rej;X a7,aD;qu qA(iR&b,cx x){J k zQ b.n,iN-1 z5 b.n==iN&&x.qC<=b.a Zg.qC)F Yc(k&&x.qC>b.a[Y2].qC)b.a Zg=b.a[Y2],--k;b.a Zg=x;b.n zQ iN,b.n z2;}aQ qV(Yp Yu j){F E[ZR[ZQ]][ZR Zd]-E[ZR[ZQ]][ZR Za];}
aQ qS(Yp Yu j,J w){F E[ZR[j+w-1]][ZR[i+w]]-E[ZR[i+w-1]][ZR[i+w]];}cx fR(Yp qb ll*O,qb ll*P,Yu j,J w){ll q=O[i+w-1]-O[ZQ],r=O[j+w-1]-O[ZF],p=P[i+w-1]-P[ZQ],s=P[j+w-1]-P[ZF]Zt c6=(r-q)*(P[ZF]-P[i+w-1])+(p-s)*(O[ZF]-O[i+w-1])+r*p-q*s;aQ e=qV(a,i,j)+qS(a,i,j,w)+qV(a,j,i)+qS(a,j,i,w);F{i,j,w,J(r-q),J(s-p),c6,e};}qg fT(cx a,cx b){za i:{a.i,a.j})zI:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zy F Y;}pair<ll,aQ>ia(Yp cx x,cx y){ll c=x.al+y.al;aQ e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Z1 hZ Zx(J a0,J a1,J b0,J b1){F E[ZR[a1]][ZR[b1]]-E[ZR[a1]][ZR[b0]]-E[ZR[a0]][ZR[b1]]+E[ZR[a0]][ZR[b0]];}Zr p ze p<2 zd p)za q ze q<2 zd q){Yh i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=zX sign*x.eZ)*y.e4 Zj i+x.k==j)e=e+hZ(i+x.Y2,L[p^1]+x.Y2,j,R[q^1]);}qz{c+=zX sign*y.eZ)*x.e4 Zj j+y.k==i)e=e+hZ(j+y.Y2,R[q^1]+y.Y2,i,L[p^1]);}}F{c,e};}X ao(ll t,J g,J r){F(g?log(X(g)):-60.)-t*bD-zB r;}qg fu(ad&out,Yp X aF){zb n<24||zh+.009>=aF zg++ii;qb X t=zh,gF=t+.70*(aF-t),dE zj 1,a.g),hx=zB dE,pay=dE*bD Z1 L=Ya>>(),R=Ya>>zm ll O Ze{},P Ze{};z4 O Za=O[ZQ]+V[ZR Za].o;P Za=P[ZQ]+V[ZR Za].p;}qe bG Zx(aQ e){F e.g-hx*e.e;}Zr w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=gF zr J l Ze,r Ze;Zw d5 Ze,de Ze Zr zk+w-1 zc zx l Za zo r Za=n-w+1 Z0 w zL{zn ZR[i+j];l Za zj l Za,Zb l-j);r Za zQ r Za,Zb r-j);d5 Za zR x);de Za|=b8 Zc;}}za zk+w*2 zc zx zb(i&7)==0 Yo>=gF zT
J z=w>=5?1:0;zI zj i+w z1 l Za);j<=r Za zL{zb i<l Zd||i>r Zd||(de Zd&d5 Za).any()zr++fB;cx q=fR(a,O,P,i,j,w);X v=bG(q.g)-pay*q.al;q.qC=v-bG(qV(a,i,j zA qA((*L)Za Z5,q);q.qC=v-bG(qV(a,j,i zA qA((*L)Zd Z5,q);q.qC=v-bG(qS(a,i,j,w zA qA((*R)[i+w-1]Z5,q);q.qC=v-bG(qS(a,j,i,w zA qA((*R)[j+w-1]Z5,q);}}}X ba=a zw,ae=ba Zs Z8 fE=Y Zr k zo k<n Ye){zb(k&7)==0 Yo+.0007>=aF zT for(ZI a0:(*R)Zg)for(ZI a1:(*L)[k+1])ZE a0.n ZC)zF<a1.n zL{cx x=a0.a Za,y=a1.a Zd Zj fT(x,y)zr++cF Z1[c6,e]=ia(a,x,y);qb ll c=a.c+c6 Zj c>B zr qb qg m0=a.c+x.al>B||ao(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<ba Zs;qb qg m1=a.c+y.al>B||ao(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<ba Zs;zJ m0 Y7 m1 zr qb X v=ao(c,a.g+e.g,a.e+e.e z5 v<=ae zr ad q=a Z1 iC Zx(cx z){ZE z.k ZC)swap(Y1[z.i+i],Y1[z.j+i]zl;iC(x);iC(y);q.qF Zi q.g!=a.g+e.g||q.e!=a.e+e.e||YS!=c){++rej;qa;}Zw aK Z8 bN ZA ZU Y1 Za zG Zb l>i||Zb r<i||(b8 Zc&~aK).any()){bN=Y;qm;}aK zR x);}zJ bN zr Yh width zj x.k,y.k);dd zj dd,width);gv zj gv,2*(x.k+y.k zA dI+=m0&&m1;fk+=a.c+x.al>B||a.c+y.al>B;ae=v;out=q;fE ZA}}++cd Zj fE){++gl;a7 zj a7,ae-ba zl aD+=zh-t;F fE;}}

#ifndef TH_TEACH
#define TH_TEACH 1
#endif
#ifndef TH_BANK
#define TH_BANK 1
#endif
qc aC{qN I=__int128_t YV Z{J l,r,g,e Zt c;}YV hN{Zv hb,atomic,bM,ar,bN,gT;};qT hN cnt;qT qk jy{qg on;ad a;J cw Ze,o Ze,p Ze,g Ze,e Ze Zt c Ze;}st Z8 eq(Yp zv b){F memcmp(ZR z1 b.a z1 n*qD(J))==0;}qg bC(zv a zt aK Ze{};ZU ZR Za zG x<1||x>n||aK Zc||i<Zb l||i>Zb r zg za v:Zb aX)zJ aK[v]zg aK Zc zo}zy}qg load(zv r zM Yg on&&r.c==Yg a.c&&r.g==Yg a.g&&r.e==Yg a.e&&eq(r,Yg a))zy zb r.c>B||!bC(r)zg Yg on ZA Yg a=r;z3){zn r.a Zd;Yg cw Zc=j;Yg c Zd=Yg c[ZF]+zX Yg o[ZF])*Zb p;Yg o Zd=Yg o[ZF]+Zb o;Yg p Zd=Yg p[ZF]+Zb p Z1 z=E[r.a[ZF]]Zc;Yg g Zd=Yg g[ZF]+z.g;Yg e Zd=Yg e[ZF]+z.e;}zy}I t(qb Z&q,J dE){F I(500000)*B*q.g-I(dE)*(I(500000)*YS+I(B)*q.e zl qg da(zv r,zv b,ad&out,X eG,X aF){++cnt.hb YD load(r)||zh>=aF Yd hi zD qK zD k ze Z v Ze;qq char aK Ze{}Zr zk<=n+1 zN zb i<=n Yq b.a Za zG y<1||y>n||aK Zf zg aK Zf zo hi zj hi,Yg cw Zf z5 hi!=i||r.a Za!=y zr}zb i-qK>1)v[k++]={qK z1 ZQ,0,0,0};qK YI}zb k<2){++cnt.atomic;F Y;}qg cw=Y Z0 k zL{ZI q=v Zd;J l=q.l,R=q.r,oo ze YS=-(Yg c[R]-Yg c[l-1]-zX Yg o[l-1])*(Yg p[R]-Yg p[l-1]zA q.g=Yg g[l-1]-Yg g[R];q.e=Yg e[l-1]-Yg e[R]Zr i=l;i<=R zN zn b.a Za;YS+=zX oo)*Zb p;oo+=Zb o Z1 e=E[b.a[ZQ]]Zc;q.g+=e.g;q.e+=e.e;}qe e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;cw|=t(q,r.g)>0;}
zJ cw){++cnt.bM;F Y;}J as zQ 12,k);cnt.gT+=as<k;X mx zj eG,r zw z5 b.c<=B)mx zj mx,b zw)Z8 iO=Y zK dA ze dA<(k>as?2:1)zd dA zt ix Ze;iota(ix,ix+k,0 z5 as<k){qe io Zx(J a){qe w=t(v Yb,dA?b.g:r.g);F dA?-w:w;};sort(ix,ix+k,[&](Y5 b){I x=io(a),y=io(b);F x!=y?x>y:a<b;}zl zv a=dA?b:r;zv c=dA?r:b Zt c6=a.c;J g=a.g,e=a.e;qq qv zD b9 YP eg zD ee ze ll ec ze for(qq j zo j<(1u<<as)zL{zJ(j&511)Yo>=aF zT J d=zi j);qv^=1u<<d;J sign=((qv>>d&1)^dA)?1:ZD Zp w=v[ix Yk];c6+=sign*w.c;g+=sign*w.g;e+=sign*w.e zd cnt.ar Zj c6>B||g<=0)qa zd cnt.bN;X val=log(X(g))-c6*bD-zB e zG val>mx Zs){mx=val;b9=qv;ec=c6;eg=g;ee=e YX b9){ad q=a Z0 as zL zb b9>>j&1){ZI w=v[ix Zd];copy(c.a+w.l,c.a+w.r z1 Y1+w.l zl q.qF Zi YS==ec&&q.g==eg&&q.e==ee&&YS<=B&&bC(q)){out=q;iO=qn YX zh>=aF zT}F iO;}}

qc ax{qk iS{ad v;X qf=-1.e100,di YP gx zD aD zD cX zD cu zD i3 zD bn zD hW zD qI ze};qT iS a Z8 hY(Zv h,X ph,X target){F!(h&7)&&ph<.985&&a.gx<J(55+1024*ph)&&a.di<.075*(.12+.88*ph)Yo+.0025<target;}qu iv(zv w,J fI,Zv h zM w zw<=a.qf Zs||w.g<=0)F;ad q=w;q.qF Zi YS!=w.c||q.g!=w.g||q.e!=w.e||YS>B||!aC::bC(q))F;a.v=q;a.qf=q.qf zm a.bn=fI;a.hW=h zd a.cu;}qu fS(zv r,zv t,zv m,zC++a.gx;J h=cb Z8 fH=(h/32+(h&31)/8+(h&7))&1;qb ad*b=fH?&t:&m zG aC::eq(r,*b))b=fH?&m:&t zG aC::eq(r,*b))F;X st=zh,aF zQ qo-.0015,st+zf.0025,.075-a.di Zu st+.00006>=aF)F zd a.aD;ad p Z8 jG=aC::da(r,*b,p,a.qf,aF z5 jG)++a.cX Zj a.cu Yo+.00005<aF Y7 aC::eq(a.v,r)Y7 aC::eq(a.v,*b)zt h7=a.bn;ad z zd a.qI zG aC::da(a.v,*b,z,max(r zw,a.qf),aF)){++a.cX zd a.i3;iv(z,h7 z1 h zl}zb jG)iv(p,1,h);a.di+=zh-st;}zv dv(zv r){F a.cu&&(r.c>B||a.qf>r zw+1e-13)?a.v:r;}}

#ifndef BEACON_MODE
#define BEACON_MODE 1
#endif
qc gI{J cX zD ao zD eN zD iF zD g5 zD first ze X a7=0. Zt c2 ze qu f4(J qB,X ie){zb ax::a.cu==qB)F zd cX;zv q=ax::a.v Zj YS>B||q.g<=0||q zw<=ab+1e-13)F zd ao;J ck=BEACON_MODE;zJ ck||(ck==2&&eN)||(ck==3&&aH::ew Y7 aH::bh))F;zJ aC::bC(q))F;ad p=q;p.qF Zi p.c!=YS||p.g!=q.g||p.e!=q.e||p.c>B)F;zJ eN)first=cb zd eN;iF+=aH::ew Y7 aH::bh;g5+=ie>.75;a7+=p zw-ab;ae=p;ab=p.qf zm}}qu fQ(zC qN qc aH zG zh>=qo)F;ft=cj=ae Zj TH_TEACH&&dN&&bg.c<=B Y7 equal(bg.a z1 bg.a Y6 ae.a z2){ew ZA ae=bg;ab=ae.qf(zl ZH gu zm YU init zm ZE 4096 zN cG Za=-log(-log((i+.5)/4096. zA cG[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zl X qt=zh,dt=h4 Yy;YA)aO[zp Za]=W[zp Za][Yz];J b7 zD b3 ze ll ff zD ju zD iB zD jm zD aL ze X a4=qt Yc(qn){zb(cb&15)==0||aB-aL>=250000){a4=zh;aL=aB;}zb a4>=qo)F;X ZY/(Y0 z5 ew Y7 bh&&af>=.125 Y7 YU qj){bh=qn zG ae zw>cj zw)cj=ae;ae=ft;ab=ae.qf zm ZH gu zm YU init zm zE<=n Z9){zn(J)YU out Za;zF<=n YJ)W Za Zd=YU d7 Za Zd-x-(J)YU in Zd;}zE<=n Z9)aO[zp Za]=W[zp Za][Yz];ZB)F;ZY/(Y0 zl qT qg gG=Y;zJ gG&&af>.38&&n>=39&&qo-a4>.27){gG ZA ad q Zj em::fu(q,ae,0,zf qo-.084,a4+.164))&&q zw>ab Zs){qp=q;qR zm qH zm zF zc j)aO[zp Zd]=W[zp Zd][zp[j+1]];}ZB)F;ZY/(Y0);}qT qg fl=Y;zJ fl&&af>.60&&n>=31&&qo-a4>.29){fl ZA ad q Z8 iO=b6::fu(q,ae,zf qo-.14,a4+.107 zA
#ifndef SEAM_BLOCKS_KEEP
zb iO&&q zw>ab Zs){qp=q;qR()zd b6::iD;qH zm ZL zc k)aO[zp Zg]=W[zp Zg][zp[k+1]];}
#endif
ZB)F;ZY/(Y0);}zJ ew||bh)dq::fP(af z5 dq::bw&&af>=dq::g5){ad current=qp;X ba=ab;hJ::fu(qo);dq::final(qo);qp=ab>ba+1e-12?ae:current;qH zm YA)aO[zp Za]=W[zp Za][Yz];dq::bw ze ZB)F;ZY/(Y0 zl eM r{};r.ag=aV(n z2;J jt=(et&2)?aV(gj):3 Z0 jt zd j zt d=aV(n z2 Z1 w=[](J k){F W[zp Zg][zp[k+1]];}zG w(d)<w(r.ag))r.ag=d;}++cb;J lo=n,hi YP bn=(et&2)?i5+aV(hX):4+aV(14);cK a3[64];zY hB du;copy_n(zY im,2,zY bx)Z1 cQ Zx(J e){zn zp[e],y=zp[e+1];J*p=&W Zc Zf;du.c8(*p,-zY S*(1+zY a4)zl;X T=(et&1)?dt:aa*(h4*(1.-af)+.006*af);ad g4,g8=qp;X g7=qp zw,he=ab;X dZ=-1e100;J aR ze au::fK ah{};YT hG wait{},eb{}Z8 bK=Y,c2=Y,jF=Y,el=Y,contains=Y Z8 c1=Y,bF=Y zK k ze k<bn Ye){r.beta=(k+1==bn)?0.:iM+fC()*(iL-iM);r.eF=aa*jb*(1.-jk*af)*fC zm r.dV=Yv g*bD;zY a4=k;r.cW(wait,k+2<bn,k);r.scan Zi k&&bv&&a3[Y2].b==a3[Y2].c&&zY bx Zn&&aV(100)<dL){qe p=&a3[Y2]Zj bv>1){bz<1>(r,p);bz<-1>(r,p ZS zb Z4 1)bz<1>(r,p);qz bz<-1>(r,p Yr aV(100)<ey&&((Z4 1)?bz<1>(r):bz<-1>(r)))++er zG k)hM::jh(r.ag,r.ap)Zj ah.bN){qN qc au zd f5;X cN=ah.aD+max(0.,r.ap)Z8 back=cN+dD Yy<ah.fH+hM::hS(ah.bu z5 ck==2)back=back&&k<=2 Zj ck==3)back=back&&af>.42 zG back){++gb;ah.reverse(du);wait=eb;bK=jF;c2=el;--k;c1 ZA r.qO=ah.other;r.qr=ah.bu;r.ap=ah.fH;r.qI=-1.e100 zd ah.qj;}ah.bN=Y;}zb r.ap<-1e10 zT X qB=Yv qf zm J f6=du.used;zY a4=k;eb=wait;jF=bK;el=c2;bK|=c2;cK q=r.qO;a3 Zg=q;q.gZ zm
cQ(Y1);cQ(q.b);cQ(q.d z5 q.b!=YS)cQ(YS);lo zQ lo,Y1);hi zj hi,q.d);q.apply()zd ei Z1 cZ Zx(J i zt&w=W[zp Za][Yz];du.dH(w);aO[zp Za]=w;};cZ(Y1);cZ(q.d);cZ(Y1+q.d-YS z5 q.b!=YS)cZ(Y1+q.d-q.b);qR zm r.ag=r.qr Zj(YT ck&1)&&k+1<bn)c2=wait.apply(q,r.ag);X val=Yv qf zm YU sample(r.ag,val)Zj val>dZ){g4=qp;dZ=val;aR=k Z2 bF=c1;contains=bK zG c1)++au::fE;}zb au::ck&&ah.qj<au::f1&&r.ap-r.qI<au::hj Yy&&k+1<bn){X aD=(val-qB)*aq zG aD<r.qI-au::gk Yy){ah.bb=q;ah.other=r.br;ah.qW=f6;ah.aD=aD;ah.bu=r.aG;ah.fH=r.qI-au::h2*r.eF*3.;ah.bN=qn YX(ei&63)==0||aB-aL>=250000){a4=zh;aL=aB zG a4>=qo zT}zb et&4){X df=(val-g7)*aq-zf 0,W[zp[r.ag]][zp[r.ag+1]])Zj(YT ck&4)&&k+1<bn)df+=wait.hd Zi df<-(i1 Yy+eo*T)Y7 ah.bN)qm zu qg wv=TH_BANK&&aR&&ax::hY(cb,af,qo);qT ad cv zG wv)cv=qp;du.iK Zi YU qj)YU cP(YU qj>=bn)zd b3 Zj aR&&dZ>g7+T/aq*g6[Z4 65535]){qp=g4 zG dZ!=g7){++b7;ju+=aR;}qz++jm Zj ab>he){++ff zG contains)++YT ga zG bF)++au::eu zu qz{++iB;qp=g8;}zb(et&1)&&b3>=fW){X target=ja*pow(1.-af,fV)+eE;dt=qX(dt*exp(eh*(target-X(b7)/b3)),.004 Yy,js Yy);b7=b3 ze}zb(et&8)&&qp zw<ab-24.*T/aq){qp=ae;lo ze hi=n;}zb hi>lo zM(hi-lo)*12>n)qH zm qz bH(lo z1 hi)Ys lo;i<=hi ZC)aO[zp Za]=W[zp Za][Yz];}YU sync Zi wv zt qJ=ax::a.cu;ax::fS(ae,cv,g4,qo);gI::f4(qJ,af zl}}qc iT{qN qc dq;J cC Ze,dU Ze,ed Ze,first Ze Ze,ht[gK*8]Zt cV Ze,dG,ar,eU,iJ;bO by Ze YV hL{ll qf;U qM;J aU,k;}ai[gK*2];J gW(J t,qb bO&an zt d=t ZD
for(;;zt b=first Zh Yk,cs ze ZE 8 ZC)cs+=__builtin_popcountll(an.a Za&by Zm.a Za);J qj=t-1-(b-ed Zm)+cs zG qj==ed Zm)F b zG qj<0||qj>=d)F 0;d=qj zu qg bp(X qo,J as,qg ay,ll bj){++dG;aY*av=GA,*qr=GB;aY&bI=av Zn;bI zZ J qC Ze,l Ze,o Ze,p Ze,freq Ze zZ z4 cC Za YI o Za=ay?V Za.p:V Za.o;p Za=ay?V Za.o:V Za.p;}sort(cC z1 cC Y6[&](Z6){J z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zE zc zx cnt Za ze bl Za zZ qG Za zZ by Za zZ}U bq zD cq=479811351 Zt d4=dO;op Zn ze ZU cC Za;qC Zc YI dU Za=ay?YF Zb l:Zb r;l Za=ay?YF Zb r:Zb l;++freq[dU Za];qG[l Za]zR i);by[dU Za]zR i z5!(i&31))bI.aX[i/32]=bq;op Za=(U(p Zc)<<32)+o Zc;d4+=zX J(bq))*p Zc;bq+=op Za;cq^=cq<<13;cq^=cq>>7;cq^=cq<<17;bW Za=cq;bI YW zR i);bI.qM^=bW Za;}ZU cC Za;cV Za ze Z3 i zd j Yq cC Zd zG dU Za<=l Zd||(ay?b8 Zc Zf:aM Zc Zf))cV Za+=o Zc*p Zf-o Zf*p Zc;}d4+=cV Za;Zp qJ=ay?Zb suc:Zb aX Zj qJ zW)bI.aP zR i)YZ qJ){J j=qC Zf YD bl Za.ci(j)){bl Za zR j);ge Zd[cnt Zd++]=i zu freq Za+=freq[ZQ];ed Za=i-freq Za Z0 8 zL{qG Za.a Zd|=qG[ZQ].a Zd;by Za.a Zd|=by[ZQ].a Zd YX d4>bj zg za t=n;t;--t)za d ze d zc d)first Zh Yk=ed Zh<=d?t:first[t+1]Yk;Zz);table Zd Zg=table Zd[k&(Y2)]+(i<=n?op Za:0 zl J qj=1,sz=8 Yc(sz<8*as)sz*=2;aJ Zn.dc=d4 zK zU zM zO J eJ ze ll dp=bj;qY(ht,0,sz*qD(J zA qe gy Zx(){++iJ;qE(ai,ai+as,ai+eJ,[](qb hL&a,qb hL&b){F a.qf==b.qf?a.qM<b.qM:a.qf<b.qf;});dp=ai[as].qf;eJ=as;qY(ht,0,sz*qD(J zA
zF<eJ zd j zt u=ai Zd.qM&(sz-1)Yc(ht Zk)u=(u z2&(sz-1);ht Zk=j+1 zu zK g ze g<qj zd g){zJ(g&63)&&zO ZI z=av[g];J b=gW(t,z YW)zd ar;ZE 8 zN U qv=z.aP.a Za&qG Zh.a Za&by Zm.a Za Yc(qv zt k=i YL(qv);qv&=qv-1 zd eU;U a=qB(z,k)Zt bB=zX J(op Zg))*J(a>>32)-zX J(a))*J(op Zg>>32)-cV Zg Zt v=aJ[g].dc+bB zG v>dp zr U qM=z.qM^bW Zg;J u=qM&(sz-1)Yc(ht Zk){ZI ba=ai[ht Zk-1]zG ba.qM==qM){bO x=z YW,y=av[ba.aU]YW;x.gY(k);y.gY(ba.k);zJ memcmp(&x,&y,qD x)zT}u=(u z2&(sz-1 zl zJ ht Zk){ht Zk=++eJ;ai[eJ-1]={v,qM,g,k};}Yt v<ai[ht Zk-1].qf)ai[ht Zk-1]={v,qM,g,k}zG eJ==as*2)gy(zl}}zJ eJ zg zb eJ>as)gy zm qj=eJ Z0 eJ zL{qe u=ai Zd;J k=u.k;cF Zh Zd=(u.aU<<9)|k;aJ Zd.dc=u.qf;ZI y=qr Zd;y=av[u.aU];y.qM=u.qM;y YW.gY(k);y.aP.gY(k)zK d ze d<cnt Zg zd d){J v=ge Zg Yk YD y YW.aT(bl[v]))y.aP zR v zl za d=(k>>5)Z2 d<=n/32 zd d)y.aX Yk-=op Zg;}swap(av,qr zl ad q=qp Ys n,h ze i;--i zt z=cF Za ZM;Y1[ay?YF i:i]=cC[z&511];h=z>>9;}q.qF Zi YS!=aJ Zn.dc||YS>bj zg qg aK Ze zZ ZU Y1 Za YD x||x>n||aK Zc||Zb l>i||Zb r<i zg ZO:Zb aX)zJ aK Zf zg aK Zc ZA}qp=q;qR zm zy}qu find(zC za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qo)F;bp(qo,as,r,as==128?am.c:B zl}}qc iW{qN qc dq Z8 ig(ZX p,J*qB,J*bV,X qo,ad&res){qy J Q=11;J n0=p zq,q zD l[Q]Yl a[Q]Ze,o[Q]Ze Yl cy Ze Yl aA Ze Yl c9 Ze[Q]zZ U bS[Q],hc zo{qN qc eI zK zk<=n0 Z9){a2 Za=hv Za=bQ Za ze zI=i Z2 j<=n0 YJ)zb aM[Yj[p[ZQ]]][Yj[p[ZF]]])target Za[bQ Za++]=j;}
za i=n0;i;--i)++aL,cL(i)zK zk<=n0 Z9)zb a2 Za)hv[a2 Za]=i Zr zk<=n0 Z9)zJ a2 Za zM q==Q zg zI YI j;j=hv Zd Yq Yj[p[ZF]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Yl d4 Ze,qU Ze zK k ze k<n0;k++){zb k)cy Zg=cy[Y2]+(p Zg!=p[Y2]z2 zG k&&cy Zg!=cy[Y2])first[cy Zg]=k;aA[cy Zg]=k;zn Yj[p Zg];d4 Zc ze qU Zc=n0 ZD ql(d4 Zc<n0 Y7 ca[d4 Zc].ci(x))d4 Zc++Yc(qU Zc>=0 Y7 ca[qU Zc].ci(x))qU Zc--;}zb q<2 Yd m=cy[n0-1],D zD iP[Q][Q];ZE q Z9){bS Za=hc zG hc>(~U(0))/(l Za z2 zg hc*=l Za+1 Z0 i YJ)iP Za Zd=D,D+=(l Za z2*(l Zd z2 Zr k:p)ZO ze y<l Za;y++)zb b8[Yj Zg][a Za Zf])c9[Yj Zg]Za=y Z2}qb ll fG=ZV 60 Zj zX D)*(m z2>1300000||m>12||zX n0 z2*D>4500000 Yd qW[Q],qP ze ZE q Z9)qW Za=qP,qP+=l Za Z2 ZP ll>d((m z2*D),f((m z2*D),al(m*qP*q),mu(al zq)Zt hl Ze zZ qe cw Zx(J b,Yu s,J j){F((b*qP+qW Za+s)*q+j zl Z1 dj Zx(J k,Yu s,J j,J t Yq a Za[s];ZI x=V Zf Z8 fail=c9 Zf Zd>t||max({s+t,d4 Zf,first[cy Zg]})>zf{s+t+n0-l Za-l Zd,qU Zf,k});F 4000000000LL*fail+zX o Za[s]+qB Zg+(q-1)*o Zd Zh)*x.p+zX bV Zg)*x.o;}zK b ze b<m;b++){J v=aA Zm;J gp=bV[v]-bV[v+1],go=qB[v+1]-qB[v];ZE q Z9){ll x Zo z zo z<=l Za;z++){ZI u=V[a Za[z-1]];x+=zX gp)*u.o-zX go)*u.p Z0 q YJ)zb i!=j)al[cw(b,i,z,j)]=-x zu}J bw=m?20:0 Zr it ze it<=bw;it++){fill(d zz d zS fG);fill(f zz f zS fG);fill(mu zz mu zS fG)Zr zk<q Z9)zF<i YJ zt w=l Zd z1 h=iP Za Zd;d[h+D*m+l Za*w+l Zd]=f ZM ze
za b=m;b ZZ b--)za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*b+s*w+t,k=aA Zm Zt&v=d[r]Zj b<m)v=d[r+D]+al[cw(b Ym)]+al[cw(b,j,t,i)]zG s<l Za)v zQ v,d[r+w]+dj(k Ym,t Zu t<l Zd)v zQ v,d[r+1]+dj(k,j,t,i,s)Yr it<bw)za b ze b<m;b++)ZG l Za;s++)za t ze t<=l Zd;t++){J r=h+D*b+s*w+t,k=aA Zm,u=cw(b Ym),v=cw(b,j,t,i z5 s<l Za)f[r+w]zQ f[r+w],f[r]+dj(k Ym,t Zu t<l Zd)f[r+1]zQ f[r+1],f[r]+dj(k,j,t,i,s zA ll z=f[r]+al Zk+al[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d ZM;mu Zk zQ mu Zk,z);mu[v]zQ mu[v],z Yr zO}za b=m ZD b ZZ b--zt dB=aA Zm Z2 ZP ll>u(qP),cB((q z2*(dB z2,fG),hk(cB);ZE q Z9)ZG l Za;s++){zF<q YJ)zb j!=i)u[qW Za+s]-=al[cw(b Ym)];}J W=dB Z2 cB Zn=hk[q*W]Zo k ze k<q;k++)ZO ze y<=dB;y++zt a=k*W+y,z=(q-k)*W+y zG cB Yb!=fG)ZG zf l Zg,dB-y);s++)cB[a+W+s]zQ cB[a+W+s],cB Yb+u[qW Zg+s]z5 hk Z5!=fG)ZG zf l[q-1-k],dB-y);s++)hk[z-W+s]zQ hk[z-W+s],hk Z5+u[qW[q-1-k]+s]zl hl Zm=hl[b+1]+cB[q*W+dB]zG it==bw zr ZE q Z9)ZG l Za;s++){ll h=fG Zr v ze v+s<=dB;v++)zb cB[i*W+v]!=fG&&hk[(i z2*W+dB-s-v]!=fG)h zQ h,cB[i*W+v]+hk[(i z2*W+dB-s-v]z5 h==fG zr ll hr=h+u[qW Za+s]-cB[q*W+dB]Z0 q YJ)zb i!=j)hr+=mu[cw(b Ym)]Z0 q YJ)zb i!=j){J k=cw(b Ym)Zt z=(hr/q-mu Zg)/(m z2;al Zg+=z zG abs(al Zg)>(ZV 45)zg}}}}ZP ll>().swap(f);ZP ll>().swap(d);ZP ll>iY((n0 z2*D)zK zk<q Z9)zF<i YJ){J w=l Zd z1 h=iP Za Zd zK k=n0 ZD k ZZ k--zt b=cy Zg,jd=aA Zm==k&&b<m;
za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zt r=h+D*k+s*w+t Z1 get Zx(Z6){F iY[D*(k z2+h+x*w+y]+(jd?al[cw(b,i,x,j)]+al[cw(b,j,y,i)]:0LL zl Zt z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&ca Zg.ci(a Za[s])&&c9[a Za[s]]Zd<=t)z zQ z,get(s z1 t)+dj(k Ym,t Zu t<l Zd&&ca Zg.ci(a Zd Zh)&&c9[a Zd Zh]Za<=s)z zQ z,get(s,t z2+dj(k,j,t,i,s zA iY[r]=z YX zO}qk bX{ll aD;U key;J qK,aU;};ZP bX>bZ={{0,0,0,-1}};J ht zQ n0+2,19);zV index(ZN ht);ZP pair<ll,J>>cR={{0,0}};J eJ ze ql(!cR zW){pop_heap(cR zz cR.qo(zA qe[f,g]=cR.back zm cR.pop_back Zi bZ[g].qK<0 zr bZ[g].qK=~bZ[g].qK YD(++eJ&255)&&zO bX qp=bZ[g];J x[Q],k zD dE ze ZE q Z9)x Za=Yv key/bS Za%(l Za z2,k+=x Za,dE+=o Za[x Za]zG k==n0){res=am Yc(k)res.a[p[--k]]=~bZ[g].qK,g=bZ[g].aU;zy}ZE q Z9)zb x Za<l Za){J y=a Za[x Za]YD ca Zg.ci(y)zr qg ok ZA zF<q YJ)zb x Zd<c9 Zf Zd)ok=Y;zJ ok zr U key=Yv key+bS Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yc(index ZM&&bZ[index ZM].key!=key)h=(h z2&((ZN ht)-1)Zt c6=Yv aD+zX dE+qB Zg)*V Zf.p+zX bV Zg)*V Zf.o YD index ZM zM bZ zq>=200000){F Y;}index ZM=bZ.qw zm bZ.qh({ZV 60,key,0,0}zl J id=index ZM;ZI u=bZ[id]zG u.qK<0||u.aD<=c6 zr u={c6,key,y,g};J z0=k+1==n0?m:cy[k+1],h0=D*(k z2 Zt h5=c6*(q-1)+hl[z0]zd x Za Zr z zo z<q;z++)zF<z YJ)h5+=iY[h0+iP Z5 Zd+x Z5*(l Zd z2+x Zd];--x Za Zj cR zq>=450000 zg cR ZW(-h5,id);push_heap(cR zz cR.qo()zl}F Y;}ll ar,eU;J ib,fX Z8 je(ZX p,X qo zt m=p.qw Zi m<=1)zy
J qC Ze,qB Ze,bV Ze,lo Ze,hi Ze;bO all;YQ)qC[Yj Za]=i Zr i:p)all zR Yj Za);U qM zD random=37499816439ULL Z0 m zL{zn Yj[p Zd],l=Zb l,r=Zb r;bl Zc zZ ZO:Zb aX)zb YH(y))bl Zc zR y);qz l zj l,qC Zf z2 Zr y:Zb suc)zJ YH(y))r zQ r,qC Zf-1);lo Zc=l;hi Zc=r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)ca Zh zR x)Yx<<13 Yx>>7 Yx<<17;bW Zc=random;qM^=random;}J o zD w ze YQ)zJ YH(Yj Za))w+=V[Yj Za].p Ys 1,t ze i zc zx zn Yj Za Zj YH(x)){qB Zh=o;bV[t++]=w;}qz o+=Zb o,w-=Zb p;}ad q zG ig(p,qB,bV,qo,q))goto f8;{bO jC Ze={}zK z:p Yq Yj Z5 zK h:p){zn Yj ZM Zj y==x||hi Zc>hi Zf||b8 Zc Zf||b8 Zf Zc zr qg ok=qn Zr a:V Zf.suc)zb YH(a)Y7 aM Zc Yb&&lo Yb<=hi Zc){ok=Y;qm;}zJ ok zr J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zt d=zX V Zf.o)*Zb p-zX Zb o)*V Zf.p zG a<0||b<0 zM d<=0||m>96 zr za t zo t<=n&&d>=0 zd t)zb t!=x&&t!=y zt gR=YH(t)?lo Zh:qC Zh,b4=YH(t)?hi Zh:qC Zh Zj b4>max(lo Zc,lo Zf)&&gR<hi Zc)d+=zf 0LL,zX a)*V Zh.p+zX b)*V Zh.o zl}zb d>0||(d==0&&x<y))jC Zf zR x Yr zO}qk gm{bO an;U h;J bt Zt val;};ZP gm>a,b;ZP qq>trace;qT J ej[ZN 17];J qt Ze;a.assign(1,gm{all,qM,0,0});trace Zy za t ze t<m zd t){qt Zh=trace.qw Zi qt Zh>12000000 zg qY(ej,0,qD ej);b Zy zF<(J)a zq zL{zJ(++ar&63)&&zO ZI u=a Zd;bO aP Zr z ze z<8 zd z){U f=u YW.a Z5&ca Zh.a Z5 Yc(f Yq z YL(f);f&=f ZD zJ u YW.aT(bl Zf))aP zR y zl}za z ze z<8 zd z){U f=aP.a Z5 Yc(f){
J y=z YL(f);f&=f-1 zG aP.aT(jC Zf))qa zd eU Zt qf=u.val+zX u.bt+qB Zh)*V Zf.p+zX bV Zh)*V Zf.o;bO an=u YW;an.gY(y);U h=u.h^bW Zf;J id=h&131071 Yc(ej[id]){ZI v=b[ej[id]-1]zG h==v.h Y7 memcmp(&v YW,&an,qD an)zT id=(id z2&131071;}zJ ej[id]zM b zq==65536 zg b.qh({an,h,u.bt+V Zf.o,ZV 61});ej[id]=b.qw zm trace.qh(0 zl J k=ej[id]-1 zG qf<b Zg.val)b Zg.val=qf,trace[qt Zh+k]=(j<<9)|y zu}zb b zW zg a.swap(b zl q=am Zr i=m-1,k ze i ZZ--zx qq h=trace[qt Za+k];Y1[p Za]=h&511;k=h>>9 zu f8:q.qF zm J aK Ze zZ ZU Y1 Za zG x<1||x>n||aK Zc||Zb l>i||Zb r<i zg ZO:Zb aX)zJ aK Zf zg aK Zc zo}zb YS<am.c){qp=q;qR(zl zy}qu fu(zC ZP ZP J>>bk(1);YQ)bk Zn.qh(i)Yc(!bk zW Yo<qo){qe p=qO(bk.back(zA bk.pop_back zm J m=p zq,a zD b zD ae ze ZE m ZC zt lo=n,hi ze zI YI j<m zL{ZI v=V[Yj[p Zd]];lo zQ lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZQ])qm zG j+1<m&&hi>=p[j+1]zr J d zQ j+1-i,m-ZF+i z5 d>ae)ae=d,a=i,b=j+1 YX ae){bk ZW(p.qx()+a,p.qx()+b);p.erase(p.qx()+a,p.qx()+b);bk.qh(qO(p)ZS{++ib Z0 m zL ca Zd zZ fX+=je(p,qo zl}}}qc iX{J cO ze qg bB(Z6){F Zb r<V Zf.l||(aM Zc&b8 Zf).any(zl qu fu(){zP){cO+=erase_if(Zb suc,[&](J y){F bB(x,y zl);erase_if(Zb aX,[&](J y){F bB(y,x zl zl}}qc SP{qk bm{J O,P;zV v;};J ji,jp,fs,ha Z8 qB(qb bm&a,qb bm&b){F zX a.P)*b.O>zX b.P)*a.O;}ZP ZP J>>cc(Zw an,qg gV){ZP ZP J>>z Yc(an.any()){size_t x=an._Find_first zm an.qH(x);z ZW(1,x);ZI v=z.back zm for(size_t i ze i<v zq zN
J u=v Za Z1 qv=b8 Zk|aM Zk;qv=(gV?qv:~qv)&an;an^=qv;for(size_t y=qv._Find_first zm y<N;y=qv._Find_next(y))v.qh(y);}}F z;}

qg ik(ZX v,ZP bm>&out,zC J n=v.qw Zi n>14 Yd aS=ZN n;zV O(aS),P(aS),hw(aS),jI(aS);ZP ll>val(aS);J qv Ze zZ ZE n ZC)zF<n zL zb b8[v Za][v Zd])qv Za|=ZN j Zr m zo m<aS zd m YY zi m),r=m^(ZN j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hw[m]=hw[r]|qv Zd;}za fA=aS ZD fA;){zb zO J aN Zo m=fA;m;m=(m-1)&fA)zJ(hw[m]&fA&~m)){zJ aN||zX P[m])*O[aN]>zX P[aN])*O[m]||(zX P[m])*O[aN]==zX P[aN])*O[m]&&zs(qq)m)<zs(qq)aN)))aN=m;}zJ aN zg za m zo m<=aN zd m)zb(m&~aN)==0){ll w=ZV 62;J bL=-1 Zr x=m;x;x&=x-1 YY zi x z5 qv Zd&m zr J q=m^(ZN j)Zt z=val[q]+zX V[v Zd].o)*P[q]zG z<w){w=z;bL=j zu val[m]=w;jI[m]=bL;}bm a{O[aN],P[aN],{}}Zr m=aN;m;YY jI[m]zG j<0 zg a.v.qh(v Zd);m^=ZN j;}ZJ qh(qO(a zA fA^=aN;}++ha;zy}qg bp(ZX ev,ZP bm>&out,zC zb zO++fs zG ev zq==1){zn ev Zn;ZJ qh({Zb o,Zb p,{x}});zy}Zw qv zK x:ev)qv zR x)Z1 z=cc(qv,qn)Z8 cl=z zq>1;zJ cl){z=cc(qv,Y z5 z zq==1)F ik(ev,out,qo);sort(z zz z zS[](ZX a,ZX b){F aM[a.front()][b.front()];})zd jp;}qz++ji;for(Zp v:z){ZP bm>p YD bp(v,p,qo)zg for(ZI j:p){ZJ qh(qO(j zA ql(!cl&&out zq>=2&&qB(ZJ back(),out[out zq-2])){bm b=qO(ZJ back(zA ZJ pop_back zm ZI a=ZJ back zm a.O+=b.O;a.P+=b.P;a.v.insert(a.v zS b.v zz b.v.qo(zA}}}zb cl)stable_sort(out zz out zS qB);zy}

J ez zD eB zD dJ zD eA ze X fq ze qg dK(ad&q,zC++ez;X t0=zh;J qC Ze,cnt Ze,rem Ze zZ ad t{}Zr zk<=n Z9 Yq Y1 Za zG y<1||y>n zg qC Zf YI}za x zo x<=n;x++){cnt Zc=J(Zb aX zq)zd rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zO J L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0 z2++L;J bL ze zI zo j<=n YJ)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bL||qC Zd<qC[bL]))bL=j;zJ bL zg t.a[t0]=bL;cnt[bL]=ZD--rem[V[bL].r]YZ V[bL].suc)--cnt Zf;}J at Ze zZ YQ Yq t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aX)zJ at[v]zg at Zf YI}t.qF()zd eB;fq+=zh-t0;eA+=equal(t.a z1 t.a Y6 Y1 z2 zG t.c>B zg++dJ;q=t;zy}

qg jg(ad&q,zC zV z(n);iota(z zz z zS 1);ZP bm>eX;zJ bp(z,eX,qo)Yd p zD at Ze zZ for(Zp b:eX)za x:b.v){at Zc=++p;Y1[p]=x;}zb p!=n zg zP zM at Zc<Zb l||at Zc>Zb r)F dK(q,qo)YZ Zb suc)zb at Zc>=at Zf zg}q.qF zm zy}qu dM(zM n<20)F;ad z zG jg(z,zh+.028)&&z.c<=B){qp=z;qR(zl}}

J main(){read zm am.c=ZV 62;construct(0. z5 n>1){ZE 65536 ZC)g6 Za=log((i+.5)/65536.);ZE 8&&(!aj||i<2)ZC)construct(fC()*.25 z5!aj)SP::dM zm zJ aj){dP::fU zm construct(0.,qn);zJ aj){qp=am;gC(bU*.8 zl zJ aj)hF::aE(bU*.81 z5!aj)iW::fu(bU*.26);zJ aj)iT::find(bU*.68 zl qp=am;qH zm zJ aj)eO(zh,bU,qn)Zj aj Yo+.002<bU){iX::fu zm ZH h9(Q+n*85000.);X fr=.09;fg zm X a4=zh;eO(a4,a4+(bU-a4)*fr,Y);fQ(bU z5 aH::ew&&aH::cj zw>ae zw){ae=aH::cj;ab=ae.qf(zl}}zv res=aj?(TH_BANK==1?ax::dv(ae):ae):am;

YQ)printf("%d%c",res.a Za," \n"[i==n]zl
