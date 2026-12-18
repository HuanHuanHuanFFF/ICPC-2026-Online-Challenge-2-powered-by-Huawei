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
#define Zi zn zb
#define Zj ;zb
#define Zk [u]
#define Zl [0]
#define Zm *(pp[b]-pp[a])-z2 po[b]-po[a]
#define Zn [b]
#define Zo +1,
#define Zp =read zn
#define Zq ze za
#define Zr zA zb
#define Zs =[&]
#define Zt .emplace_back
#define Zu long long
#define Zv bitset<N>
#define Zw ;ll
#define Zx .clear zn
#define Zy zF<=n/8 zM za k zp k<256 zd k zv i=j*8+zi k
#define Zz ;za
#define ZA zE<
#define ZB -1;
#define ZC zd i
#define ZD qd&
#define ZE =qo;
#define ZF [h]
#define ZG za y
#define ZH out.
#define ZI <-zZ S/2
#define ZJ za s ze s
#define ZK za k ze k
#define ZL z4 zc j
#define ZM qa<
#define ZN I x,I y
#define ZO 1<<
#define ZP i-1
#define ZQ a.a
#define ZR ;i++
#define ZS zm qy
#define ZT z2 po
#define ZU ;qh
#define ZV ;qd
#define ZW 1LL<<
#define ZX +1;
#define ZY g==0&&n>1?-60.:log
#define ZZ >=0;
#define Z0 ;zF<
#define Z1 j-1
#define Z2 zx a,
#define Z3 z5 zq
#define Z4 es()&
#define Z5 beta*zk-250000,zf
#define Z6 [z]
#define Z7 D>0?
#define Z8 make_unique<array<array<ja,2>,N
#define Z9 ;ql
#define Ya zd k
#define Yb u.b=u.
#define Yc as zR as,
#define Yd al.a
#define Ye [a]
#define Yf ={},
#define Yg ,i,s,j
#define Yh (bf-qp)/(qn-qp);
#define Yi zm zb
#define Yj zK i=
#define Yk qy zb
#define Yl qq=ad;qL zn
#define Ym [d]
#define Yn I i,I
#define Yo zg I
#define Yp qq.
#define Yq bf=zh zG bf>=qn
#define Yr =i;
#define Ys ;random^=random
#define Yt .qf
#define Yu *aa
#define Yv &&zh
#define Yw zE zc i
#define Yx i+1
#define Yy bc<X>(ae,ae+t,ae+u);qy za u
#define Yz <=qn zd
#define YA zv y=
#define YB zG!
#define YC p[a+1]
#define YD n+1-
#define YE bT>0?
#define YF all.bS
#define YG Z zU&
#define YH =-1e100;
#define YI ;j++
#define YJ +=zh-qp;
#define YK *p=zr
#define YL *64+qu
#define YM template<qh reverse>qi qv
#define YN ze I
#define YO zH i
#define YP qi I
#define YQ b3::
#define YR .ao
#define YS zv j=
#define YT zu zb
#define YU zK y:
#define YV q.qB=v-bF
#define YW q.a
#define YX k-1
#define YY f.qR.
#define YZ eV*jitter
#line 16 "ShelfGuard-pass1.cpp"
#define F return
#define I int
#define J double
#define X false
#define Y continue
#define Z const
#define qa vector
#define qb value
#define qc namespace
#define qd auto
#define qf push_back
#define qh bool
#define qi inline
#define qj count
#define qk struct
#define ql while
#define qm break
#define qn end
#define qo true
#define qp start
#define qq cur
#define qr unsigned
#define qs next
#define qt size
#define qu __builtin_ctzll
#define qv void
#define qw begin
#define qx mask
#define qy else
#define qz constexpr
#define qA include
#define qB rank
#define qC before
#define qD native
#define qE right
#define qF sizeof
#define qG nth_element
#define qH assess
#define qI last
#define qJ prev
#define qK release
#define qL reset
#define qM left
#define qN high
#define qO weak
#define qP hash
#define qQ second
#define qR move
#define qS span
#define qT memcpy
#define qU retain
#define qV using
#define qW base
#define qX clamp
#define qY memset
#define qZ static
#define za for(I
#define zb if(
#define zc <=n;++
#define zd ;++
#define ze =0;
#define zf min(
#define zg )F X;
#define zh cpu()
#define zi __builtin_ctz(
#define zj =max(
#define zk max(
#define zl i=1;i
#define zm );}
#define zn ();
#define zo .qt()
#define zp =1;
#define zq I x=
#define zr qq.a
#define zs .qb()
#define zt __builtin_popcount(
#define zu ;}}
#define zv ){I
#define zw .qw(),
#define zx Z ab&
#define zy i){
#define zz .000002*
#define zA ));
#define zB F qo;
#define zC =0,
#define zD J qn){
#define zE za i ze i
#define zF za j ze j
#define zG ;zb
#define zH za zl zc
#define zI za zl
#define zJ za j
#define zK ;za
#define zL zb!
#define zM zd j)
#define zN zd zy
#define zO ){zb
#define zP zh>=qn zg
#define zQ za x zp x zc x
#define zR =zf
#define zS .set(
#define zT .qn(),
#define zU qa<I>
#define zV +1.e-13
#define zW t zp t zc t
#define zX )qm;
#define zY .empty()
#define zZ ac::
#define z1 ={};
#define z2 ll(
#define z3 +1)
#define z4 zJ zp j
#define z5 zH zy
#define z6 )zG
#line 16 "ShelfGuard-short.cpp"
qV qc std;qV ll=Zu;qz I N=508;J bW=4.52;qi J zh{F clock()*(1./CLOCKS_PER_SEC zm qc h6{char fi[ZO 16];zq 0,y ze YP qs(zO x>=y){x ze y=(I)fread(fi,1,qF fi,stdin z6!y)F 0;}F fi[x++];}ll read(qh f=X zv c=qs zn ql(c<=32&&c)c=qs zn ll a ze ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qs(Yi f zv k=1000;a*=k zG c=='.'){c=qs zn ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qs(zm}}F a zu uint64_t d4=14536031621304249141ULL;qi uint32_t es(){d4^=d4<<7;d4^=d4>>9;F(uint32_t)d4;}YP aT(I n){F I((uint64_t(es())*n)>>32 zm qi J fU(){F(es()+.5)*0x1p-32;}qk aO{I g,e;};qi aO operator+(aO a,aO b){F{a.g+b.g,a.e+b.e};}qi aO operator-(aO a,aO b){F{a.g-b.g,a.e-b.e};}qk e5{I l,r,o,p;zU aV,suc;};I n,m Zw B,d6;J bt;e5 V Ze;I Q;aO E Ze Ze;I b8 Ze,nt;Zv cd Ze,aI Ze;I dl Ze;qk ab{I a Ze z1 ll c YN g zC e ze qv qH(){c=d6;g=Q;e ze ll o ze Z3 a Za;c+=o*Zb p;o+=Zb o;aO s=E[a[ZP]]Zc;g+=s.g;e+=s.e zu J qb()Z{F(ZY((J)zk g,1)))-c*bt-zz e zu qq,ad,al;J ai=-1e60 ZU aj=X;qv read(){qV h6::read;n Zp ll L Zp B Zp bt=1./B;z5 Q+=read(1);e5&h=V Za;h.o Zp h.p Zp d6+=L*h.p+read()*h.o;}YO)ZL)E Za Zd.g=read(1);YO)ZL)E Za Zd.e=read(1);m Zp zI<=m ZC zv u=read(),v Zp V Zk.suc Yt(v);V[v].aV Yt(u zm I cnt Ze;z5 V Za.l Zp V Za.r Zp zL(cnt Za=(I)V Za.aV zo))b8[nt++]Yr}ZA n zN zq b8 Za;Zb l zj Zb l,1+(I)cd Zc.qj(zA ZG:Zb suc){V Zf.l zj V Zf.l,Zb l z3;cd Zf|=cd Zc;cd Zf Zc=qo YB--cnt Zf)b8[nt++]=y zu
za i=n ZB i ZZ--zy zq b8 Za;Zb r zR Zb r,n-(I)aI Zc.qj(zA ZG:Zb aV){V Zf.r zR V Zf.r,Zb r-1);aI Zf|=aI Zc;aI Zf Zc ZE}++dl[Zb r]zu qv qU(){zb Yp c<al.c)al=qq zG Yp c<=B){J v=Yp qb Zi v>ai){aj ZE ad=qq;ai=v zu}qc d7{qk hW{I u,er Zw ft;};qk Cut{ZM hW>d9[N+2];I fA[N+2],c5[N+2],q[N+2];qZ qz I S zC T=N;qv de(ZN,ll as){d9 Zc Yt({y,I(d9 Zf zo),as});d9 Zf Yt({x,I(d9 Zc zo)-1,0}zm qh bfs(){qY(fA,0,qF fA);fA Zl zp q Zl YN h zC t zp ql(h<t){zq q[h++];for(ZD a:d9 Zc)zb a.ft>0&&!fA[a.u])fA[a.u]=fA Zc Zo q[t++]=a.u;}F fA[T];}ll push(I x,ll as){zb x==T)F as zK&k=c5 Zc;k<(I)d9 Zc zo Ya){hW&a=d9 Zc Zg zG a.ft>0&&fA[a.u]==fA Zc z3{ll z=push(a.u,zf as,a.ft Zr z>0){a.ft-=z;d9[a.u][a.er].ft+=z;F z zu}fA Zc ze F 0;}qv eT(){ql(bfs()){qY(c5,0,qF c5)Z9(push(S,ZW 60)>0){}}}};Cut gO;I dj Ze,da;J pr Ze;qv fP(YG s){ll O zC P=0 zd da Zz x:s)O+=Zb o,P+=Zb p,dj Zc=da,gO.d9 Zc.clear Zi s zo>1){gO.d9 Zl Zx gO.d9 Ze Zx za x:s){ll z=Zb p*O-Zb o*P Zj z>0)gO.de(0,x,z);Yk z<0)gO.de(x,N,-z)YU Zb aV)zb dj Zf==da)gO.de(x,y,ZW 58 zm gO.eT zn zU a,b zK x:s)(gO.fA Zc?a:b)Yt(x);zL a zY&&!b zY){fP(a);fP(b);F zu J f=5.*P/(O+5.*P)zK x:s)pr Zc=f;}qv f9(){zU all(n);iota(all zw all zT 1);fP(all zm}qh jJ(I l,I r,zD I k=r-l+1 zG k<2||k>20 Yo id Ze Yf pr[21]Yf ok[21]z1 I a[21];ZA k zN zq zr[l+i];a Za=x;id Zc=ZO i;}ZA k zN zq a Za YU Zb aV)pr Za|=id Zf Z0 k zM zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZO i;}
Z I L=ZO k;qz ll gM=ZW 61;qZ ll f[ZO 20];qZ I gq[ZO 20];qZ qr char cF[ZO 20];fill(f Zo f+L,gM);f Zl ze gq Zl Zq s ze s<L-1 zd s)zb f[s]!=gM zO(s&8191)==0 Yv>qn Yo v=ok[zt s)]&~s Z9(v YS zi v);v&=v-1 zG pr Zd&~s)Y;I t=s|(ZO j);e5&h=V[a Zd]Zw g=f[s]+z2 gq[s])*h.p zG g<f Zh){f Zh=g;gq Zh=gq[s]+h.o;cF Zh=j zu}zb f[L-1]==gM Yo z=L-1 Yj r;i>=l;--i YS cF Z6;z^=ZO j;zr Za=a Zd;}zB}qv gW(J qn zv hD zC l zp zI<=n Yv<qn zN hD zj hD,V[zr Za].r)Zj hD==zy jJ(l,i,qn);l=Yx zu Yp qH zn qU(zm qc aK{qV Bits=Zv;qV U=uint64_t;qk Lot{U free[8]{},aG YN qs Ze,qJ Ze,qN zC a2 zC qB ze qv open(){qs Zl zp za zW){qs Zh=t ZX qJ Zh=t ZB I q=t>>6;free[q]|=U(1)<<(t&63);aG|=U(1)<<q;}qJ[n+1]=n;}qv put(I x){I q=x>>6;U ay=free[q]&(~U(0)<<(x&63 zA zL ay){U qx=aG&(~U(0)<<(q+1 zA zL qx){qN=n ZX F;}q=qu(qx);ay=free[q];}I j=q YL(ay);free[q]^=ay&-ay YB free[q])aG^=U(1)<<q;qN zj qN,j z6 j<=a2){--qB zG j==a2)a2=qJ Zd;}qs[qJ Zd]=qs Zd;qJ[qs Zd]=qJ Zd;}I qp(I d zO d<=0)F 1 Z9(qB<d)++qB,a2=qs[a2]Z9(qB>d)--qB,a2=qJ[a2];F a2+1 zu;Bits bI(Z I*eK,I k zO k<1||k>n)F{};I l=1,r=YD k;Bits iH,aV,dV;ZA k zN zq eK Za zG iH Zc||aV Zc)F{};l zj l,Zb l-i);r zR r,Zb r-i z6 l>r)F{};iH zS x);aV|=cd Zc;dV|=aI Zc;}aV&=~iH;dV&=~iH zG(aV&dV).any())F{};I bs Ze{},link Ze{};YO)zL iH Za zO aV Za)l zj l,V Za.l z3 zG dV Za)r zR r,V Za.r-k);I d=aV Za?1:V Za.r;link Za=bs Ym;bs Ym Yr}zb l>r)F{};Lot p;p.open zn I m zC delta Ze{}zK b zp b zc b){
zJ=bs Zn;j;j=link Zd){p.put(dV Zd?n+1:V Zd.l)zd m;}I h=b-k+1 YB m||p.qN<h)Y;
#line 77 "ShelfGuard-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v ze t<=r zd t){v+=delta Zh YB v&&t>=l)ans zS t zm F ans zu qc h3{qz I K=20;qV U=qr;I qM Ze,qE Ze,c7 Ze Ze,dn Ze[K],dq Ze[K],az Ze,dg Ze Zw av,ff,jl;I width ZU gB(zD z5 zL(i&31)Yv>qn zg qd bI=aK::bI(&i,1 z6 bI.none()Yo a=1,b=n Z9(!bI Ye)++a Z9(!bI Zn)--b;qM Za=a;qE Za=b;}fill(dl,dl+n Zo 0);z5 V Za.l=qM Za;V Za.r=qE Za zd dl[qE Za];}zB}ll ex[K][2][1024];qi ll at(I s,I c,I j){F c7[dn[s][c]][dn[s]Zd];}qh bk(zD width YN id Ze Yf qW Ze Yf used ze fill(az,az+n Zo 0);fill(dg,dg+n Zo 0)zK zW){zQ)zb Zb l==t zv h=zi~U(used Zr h==K){width=K ZX F X;}width zj width,h z3;id Zc=h;used|=ZO h;zJ=t;j<=Zb r zM dn Zd ZF=x;dg[Zb r]|=ZO h;}az Zh=used;used^=dg Zh;}zb zh>qn||!width zg ll lower=d6;YO)z4<i zM{I u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;I ad=(aI Za Zd||V Za.r<=V Zd.l)?u:(aI Zd Za||V Zd.r<=V Za.l)?v:zf u,v);lower+=ad;c7 Za Zd zj 0,u-ad);c7 Zd Za zj 0,v-ad Yi lower>B zg Z I qt=ZO width,ay=width/2,lo=ZO ay,hi=qt>>ay;I cJ[K+1]Yf bl zC gd ze zU key(qt)Z0 qt zM key Zd=cJ[zt j)]++zK zW){gd+=zt dg Zh);qW Zh=bl;bl+=cJ[t-gd];}zb zh>qn zg qz ll gM=ZW 61;ZM qr char>ei(bl);ZM ll>am[]={ZM ll>(qt,gM),ZM ll>(qt,gM)};zU aG[2];am Zl Zl=lower;aG Zl Yt(0)zK zW zO zh>qn Yo a=(t-1)&1,b=1-a;aG Zn Zx ll constant[K]zK h ze h<width zd h)zb az Zh>>h&1){zq dn Zh ZF,q Zq y:Zb aV)zb V Zf.r>=t)q|=ZO id Zf;dq Zh ZF=q Zw z ze ZL)zb V Zd.r>=t)z+=c7 Zc Zd;constant ZF=z;z4<lo zM ex ZF Zl Zd=ex ZF Zl[j&(Z1)]+at(t,h,zi j zA
z4<hi zM ex ZF[1]Zd=ex ZF[1][j&(Z1)]+at(t,h,ay+zi j)zm za s:aG Ye){zL(++av&8191)Yv>qn zg ll qb=am Ye[s];am Ye[s]=gM;I af=az Zh&~s,c4=af&dg Zh zG c4 zO c4&(c4-1))Y;af=c4;}ql(af){I h=zi af);af&=af-1 zG dq Zh ZF&~s)Y;I qs=(s|(ZO h))&~dg Zh zd ff Zw v=qb+constant ZF-ex ZF Zl[s&(lo-1)]-ex ZF[1][s>>ay]zG v>B){++jl;Y;}zb v>=am Zn[qs])Y Zj am Zn[qs]==gM)aG Zn Yt(qs);am Zn[qs]=v;ei[qW Zh+key[qs]]=h YT aG Zn zY zg}ab q=qq;I s Zq i=n;i;--i zv h=ei[qW Za+key[s]];YW Za=dn Za ZF;s=(s|dg Za)^(ZO h zm q.qH Zi s||q.c!=am[n&1]Zl||q.c>B Yo qB Ze z1 Z3 YW Za YB x||x>n||qB Zc||Zb l>i||Zb r<i zg ZG:Zb aV)zL qB Zf zg qB Zc Yr}qq=q;qU zn zB}qv aC(zD zL gB(qn))F;qq=al;gW(qn z6!aj)bk(qn zm}J ba Ze;qv construct(J cL,qh iso=X zv cnt Ze,rem Ze z1 J i9 Ze Zw O Ze,P Ze Yj n ZB i ZZ--zy zq b8 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qt zn ZD s=Zb suc Zj s zo>1)sort(s zw s zT[&](Yn j){F O Za*P Zd<O Zd*P Za;})Zz y:s)zb V Zf.aV zo==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}ba Zc=i9 Zc=5.*P Zc/(O Zc+5.*P Zc)+cL*(fU()-.5 z6 iso)i9 Zc=d7::pr Zc+cL*(fU()-.5);rem Zc=dl Zc;}za zW zv aw=t,q ze ql(aw<n&&(q+=rem[aw])<aw-t z3++aw;J key=-1.e80;I x ze ZL)zL cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&i9 Zd>key){x=j;key=i9 Zd;}
#line 118 "ShelfGuard-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix Ze,po Ze,pp Ze,bD Ze,bb Ze;I sl Ze,sr Ze;aO c1 Ze;I gY Ze;YP le(I x){I v=bD Zc zG v)F v;v=Zb l YU Zb aV)v zj v,ix Zf z3;F bD Zc=v;}YP ri(I x){I v=bb Zc zG v)F v;v=Zb r YU Zb suc)v zR v,ix Zf-1);F bb Zc=v;}qi qv bG(I l,I r,qh qL=X zv*a=zr Yj l;i<=r zN zq a Za;e5&h=V Zc;ix Zc Yr po Za=po[ZP]+h.o;pp Za=pp[ZP]+h.p;sl Za=i-h.l;sr Za=h.r-i;c1[ZP]=E[a[ZP]]Zc;zL qL){za u:h.aV)bb Zk Zq u:h.suc)bD Zk ze}}c1[r]=E[a[r]][a[r+1]];}qv qL(){qY(bD,0,qF bD);qY(bb,0,qF bb);bG(1,n,qo zm qi qh shift(I b,I c,I d){zL d)zB I*z=d>0?sr:sl;I h=abs(d);zJ=b ZX j<=c zM zb z Zd<h zg zB}qi qh jV(I a,I b,I d){zb b==a z3 F ri(zr Zn)>=d Yj b;i>a;--zy zb sr Za<d-b zg zJ:V[zr Za].suc)zb ix Zd>b&&ix Zd<=d zg}zB}qi qh er(I a,I c,I d){zb c+1==d)F le(zr Ym)<=a+1 Yj c ZX i<=d zN zb sl Za<c-a zg zJ:V[zr Za].aV)zb ix Zd>a&&ix Zd<=c zg}zB}qk cQ{I a,b,c,d Zw dc;aO dx;qi qh ok()Z{zb b==c zO b-a<=d-c)F jV(a,b,d)&&shift(c,d,a-b);F er(a,c,d)&&shift(a,b,d-c zm F jV(a,b,d)&&er(a,c,d)&&shift(b,c,d-c-(b-a)zm qi qv ho(zv YK zG b==c){dx=E[p Ye][p[b+1]]+E[p Zn][p[d+1]]+E[p Ym][YC]-c1 Ye-c1 Zn-c1 Ym;dc=ZT Ym-po Zn)Zm)*(pp Ym-pp Zn ZS{dx=E[p Ye][p[c+1]]+E[p Ym][p[b+1]]+E[p[c]][YC]+E[p Zn][p[d+1]]-c1 Ye-c1 Zn-c1[c]-c1 Ym;dc=ZT Ym-po Zn)Zm)*(pp Ym-pp Zn)+ZT Ym-po[c])*(pp[c]-pp Zn)-ZT[c]-po Zn)*(pp Ym-pp[c]zm}qi qv apply(zv YK;zq b-a,y=c-b,z=d-c;
zL y zO x<=z){qT(gY,p+a Zo x*4);memmove(p+a Zo p+b Zo z*4);qT(p+a+z Zo gY,x*4 ZS{qT(gY,p+b Zo z*4);memmove(p+a+z Zo p+a Zo x*4);qT(p+a Zo gY,z*4 zm}Yk x==z){zI<=x ZC)swap(p[a+i],p[c+i]ZS{qT(gY,p+a Zo x*4);qT(gY+x,p+c Zo z*4);memmove(p+a+z Zo p+b Zo y*4);qT(p+a Zo gY+x,z*4);qT(p+c+z-x Zo gY,x*4 zm Yp g+=dx.g;Yp e+=dx.e;Yp c+=dc zG y&&x==z){I u=po Zn,v=pp Zn;bG(a Zo b);u=po Zn-u;v=pp Zn-v zK k=b ZX k<=c Ya){po Zg+=u;pp Zg+=v;}bG(c Zo d);}qy bG(a Zo d zm};J aa zp I gC Ze,hP Ze Ze;qv iC(J ar){J s zC s2 YN qj ze z5 qd h Zs(I j){F E Za Zd.g-ar*zz E Za Zd.e;};I t ze ZL)zb i!=j&&!cd Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r z3{zb aI Za Zd&&(aI Za&cd Zd).any())Y;hP Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zd qj;}sort(hP Za,hP Za+t,[&](ZN){F h(x)>h(y zm);gC Za=t;}zb qj)aa zj 50.,sqrt(zk 0.,s2/qj-(s/qj)*(s/qj)))zm YP df(I h zv t=Z4 7 Zj t<2)F h zG t<5)F zf h,12 z6 t==5)F zf h,4);F 1+aT(h zm YP length(){F 1+zi(Z4 0x3fff)|0x4000 zm qi qh gz(cQ&u,I gh){I i=1+aT(n),x=zr Za zG gh<4){qh jm=Z4 1;I h=jm?ri(x)-i:i-le(x z6 h<1 Yo j=1+aT(df(h Zr jm){u.a=i ZB Yb c Yr u.d=i+j;}qy{u.a=i-j ZB Yb c=i ZB u.d Yr}zb gh>=2&&j>1){zb jm)u.c=u.d ZB qy Yb a+1 zu Yk gh<8 zO i==n Yo j=Yx+aT(df(n-i zA u.a=i ZB u.d=j Zj gh<6 zO Z4 1)u.c=u.b zR i+length()-1,Z1);qy Yb c zj i,j-length()ZS{I l=length(),r=(Z4 1)?l:length Zi l+r>j-Yx zg Yb a+l;u.c=u.d-r zu qy{I k=gC Zc YB k Yo v=hP Zc[aT(zf k,8+aT(48)))];I j=ix[v]zG Yx==j zg
I t=length Zi Yx<j zO Z4 1){u.a Yr Yb c=j ZB u.d zR n,j+t-1 ZS{u.a zj 0,i-t);Yb c Yr u.d=Z1 zu qy{u.a=j ZB u.d Yr Yb c=(Z4 1)?zf ZP,j+t-1):zk j,i-t zm}zB}ll i0 zC fz zC f2 ze J hv[65536];qv e8(J qp,J aZ,qh am){zL(aZ>qp))F;J ek=am?2.5e8:aa*.65;J bL=am?4e4:aa*.038 zK ih ze zd ih){J f=(zh-qp)/(aZ-qp z6!(f<1.)zX J T=ek*pow(bL/ek,f)zK k ze k<4096 Ya){cQ v zd i0 YB gz(v,aT(am?8:12))||!v.ok())Y zd fz;v.ho zn zL am&&Yp c+v.dc>B)Y;J dO=am?-J(v.dc):v.dx.g-zk Yp g,1000)*(zz v.dx.e+v.dc*bt)Zj dO<0&&dO<T*hv[Z4 65535])Y;v.apply()zd f2;qU Zi am&&aj)F zu}alignas(64)I W Ze Ze,aL Ze;J ar;qc h8{I lo Ze,hi Ze,k0 Ze,delta Ze Ze Zw y0 Ze Ze;qv load(){za x zp x<=n;x++zv a zC b ze ll z ze zI<=n ZR)zb i!=x zv c=V Za.o*Zb p,d=Zb o*V Za.p Zj cd Zc Za||V Za.r<=Zb l){++a;}qy zL aI Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=zk 0,d-c zm}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zR a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Ye=z Zz t ze t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll jj(ZN){I a zj lo Zc,lo Zf-1),b zR hi Zc,hi Zf-1 z6 a>b)F ZW 55 Z9(a<b zv t=(a+b)/2 Zj delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZX qy b=t;}I d=aI Zc Zf||Zb r<=V Zf.l?0:zk 0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Ye+y0 Zf[a+1]-d zm}I wk Ze Ze;qv iz(){ar zj Yp g,1);I u Ze Yf v Ze z1 qZ qh good Ze Ze;zQ)za t ze t<gC Zc zd t)good Zc[hP Zc Zh]=qo Zz x ze x zc x)ZG ze y zc y)W Zc Zf=E Zc Zf.g-lround(zz ar*E Zc Zf.e);h8::load zn
za x zp x<=n;x++)zF<gC Zc YI YA hP Zc Zd;wk Zc Zf=lround(zf aa*.47,h8::jj(x,y)*(ar*bt*.22)zA W Zc Zf-=wk Zc Zf;}za it ze it<3 zd it){zQ zv a Ze,t Zq y zp y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zj t zv h zR 3,(t-1)/5);qG(a,a+h,a+t,greater<I>(zA u Zc=a ZF zu ZG zp y zc y zv a Ze,t ze zQ)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zj t zv h zR 3,(t-1)/5);qG(a,a+h,a+t,greater<I>(zA v Zf=a ZF zu}u Zl=-accumulate(v Zo v+n Zo 0)/n;v Zl=-accumulate(u Zo u+n Zo 0)/n zK x ze x zc x)ZG ze y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cL[8192];qi J jitter(){uint32_t u=es(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095);F cL Zd;}Zu dK,ew,imps,aA;I eu[11]Ze,gj=760,fR=97,jr zp

qv fy(){za h ze h<=10 zd h)zQ)eu ZF Zc=h==10?n:zf n,2+I(gj*(.22+h*.17)/x)zm I ea=1,f3=645,aF zC fa=5;J fb=.16,hd=.395 Zw e9 zC fc zC fe ze qk Arm{I floor Ze,qs Ze,hO Ze,ok Ze;}f4,he;qc b3{I cp=7,qS=99,capacity=3;J bU=.85,c3=.10,dR=0.,be=.95 Zw fo,fK,jv,jk,gt;qk h4{I qj zC x[3],y[3];I c5(I j=0)Z{F j>=qj?-1:ix[x Zd];}I dN(I j=0)Z{F j>=qj?0:zk 0,-W[x Zd][y Zd]zm J hB()Z{qd v Zs(I zy F qX(dN(i)-c3 Yu,0.,be Yu zm;F bU*v(0 zm qh apply(Z cQ&q,I&p zv*a=zr;I r[7],m zC qJ=ZB qd key Zs(I j){F aL[a Zd];};ZA qj ZC zv z=ix[x Za]zG a[z+1]==y Za){++jv;r[m++]=z zG qJ<0)qJ=z;}qy++jk;}qh aP=qJ>=0&&key(qJ)+dR Yu<zf 0,key(p Zr aP){++fK;p=qJ;}r[m++]=YW;r[m++]=q.d;r[m++]=YW+q.d-q.b zG q.b!=q.c)r[m++]=YW+q.d-q.c;qj ze ZA m zN I z=r Za,v=key(z z6 z==p||v>=-c3 Yu)Y;I j=qj zG j==capacity&&aL[x[Z1]]<=v)Y Zj j==capacity)--j;qy++qj Z9(j&&aL[x[Z1]]>v){x Zd=x[Z1];y Zd=y[Z1];--j;}x Zd=a Z6;y Zd=a[z+1]zd fo;}F aP zu;}qc ac{qz I S=ZO 23;I bf,iM[2]={51,51},bx[2];J hJ[2]={.30,.08};YP code(I x){F(S/2-x)>>23;}YP ic(I zy F i!=bf;}YP iB(I&a,I&b,I&c,I&d,I m zv r=code(m),az=ic(r z6!bx[az])F-1 Zj m==a)a+=r*S;Yk m==b)b+=r*S;Yk m==c)c+=r*S;qy d+=r*S;F az;}qk h2{I*where,qC;};qk hY{h2 a[512];I used ze qv dj(I&x,I d){a[used++]={&x,x};x+=d;}qv i3(I b=0){ql(used>b){qd[p,v]=a[--used];*p=v zu qv dV(I&x zO x<-S/2 zv r=code(x),k=ic(r);dj(x,r*S);dj(bx Zg,-1 zm}};}qk e6{I f[3],g[3],hy;J a3=0.,bC=0.,dE,as ZU an;qv c6(Z YQ h4&wait,qh jN,I k=0){
hy=wait.qj;ZA 3 zN f Za=wait.c5(i);g Za zR 250000,wait.dN(i)zm an=(YQ cp&2)&&(YQ qS<0?hy||k<-1-YQ qS:k<YQ qS);bC=jN?YQ bU:0.;dE=YQ c3 Yu;as=YQ be Yu;a3=beta*zk g Zl+bC*qX(g[1]-dE,0.,as),bC*as)+.01;}qi J de(I a,I b,I c,I d,ZN,I z,I t=0 zv qJ[2]Yf s ze ZA hy&&s<2 zN I h=f Za zG h!=a&&h!=b&&h!=c&&h!=d)qJ[s++]=g Za;}I j zR x,y),k zR z,t),l zj j,k),m zR zk x,y),zk z,t zA I jY=qX(-zf j,k),0,250000),jN=qX(-zf l,m),0,250000);I p zj{jN,zf qJ Zl,jY),qJ[1]});F beta*(zk 0,qJ Zl-jY)+bC*qX(p-dE,0.,as)zm I ae;J beta,eV,eg;J ap,qQ;cQ qR,bo;I qs,aE;qi qv gP(J h,I a,I b,I c,I d,I nx){zb h>ap){qQ=ap;bo=qR;aE=qs;ap=h;qR.a=a;qR.b=b;qR.c=c;qR.d=d;qs=nx;}qy{qQ=h;bo.a=a;bo.b=b;bo.c=c;bo.d=d;aE=nx zu YM bc(I a,I b,I d){++aA;I YK;zq W[p Ye][p[b+1]],y=W[p Zn][p[d+1]],z=W[p Ym][YC];I qO zR x,zf y,z)),aD=-1 zG qO ZI){I jP ze aD=zZ iB(x,y,z,jP,qO);qO zR x,zf y,z Zr aD<0||qO ZI)F;}ll dc=ZT Ym-po Zn)Zm)*(pp Ym-pp Zn z6 Yp c+dc>B)F;J h=x+y+z-aL[p Ye]-aL[p Zn]-aL[p Ym]-Z5 0,qO))-eg*dc+YZ Zi aD>=0)h-=zZ hJ[aD]Yu zG an&&h>qQ-a3)h+=de(a,b,b,d,x,y,z)Zj h>qQ)gP(h,a,b,b,d,qO==x?a:qO==y?d:a+d-b zm YM fm(Yn j){++aA;I YK;zq W[p[ZP]][p Zd],y=W[p Zd][p[Yx]];I z=W[p[Z1]][p Za],t=W[p Za][p[j+1]];I qO zR zf x,y),zf z,t)),aD=-1 zG qO ZI){aD=zZ iB(x,y,z,t,qO);qO zR zf x,y),zf z,t Zr aD<0||qO ZI)F;}
ll dc=ZT Zd-po Za)*(pp Za-pp[ZP])-ZT Za-po[ZP])*(pp Zd-pp Za)+ZT Zd-po[Z1])*(pp[Z1]-pp Za)-ZT[Z1]-po Za)*(pp Zd-pp[Z1]z6 Yp c+dc>B)F;J h=x+y+z+t-aL[p[ZP]]-aL[p Za]-aL[p[Z1]]-aL[p Zd]-Z5 0,qO))-eg*dc+YZ Zi aD>=0)h-=zZ hJ[aD]Yu zG an&&h>qQ-a3)h+=de(ZP,i,Z1,j,x,y,z,t)Zj h>qQ)gP(h,ZP,i,Z1,j,qO==x?ZP:qO==y?i:qO==z?Z1:j zm template<I bT>YP gL(Arm&f,Z I*aw,I iY){Z zq YE ae:n-ae,qI=n-x;I YK;I iO Ze,fh Ze,cN Ze,in Ze;I gZ=n,hq=n,hO=n Zz t zp t<=qI zd t zv i=x+t,j=YE i:YD i;I a=YE i:n-i,b=ae;I jI=YE W[p Zn][YC]:W[p Ye][p[b+1]];I bs=YE W[p Ye][p[b+1]]:W[p Zn][YC];f.ok Zh=jI-(aL[p Ye]/2)>=iY;in Zh=bs-(aL[p Ye]/2)>=iY;I qM=YE sl Zd:sr Zd,qE=YE sr Zd:sl Zd;iO Zh=gZ zR gZ,qE);f.floor Zh=hq zR hq,qM);I z=qM YU(YE V[p Zd].aV:V[p Zd].suc)){I s=(YE ix Zf:YD ix Zf)-x zG s>0)z zR z,s-1);Yk bT<0)hO zR hO,-s zm fh Zh=z Zj bT<0)f.hO Zh zR hO,hq zm I b8 zC bK=qI Zo qs=qI Zo qj YN cm Ze zK t=qI;t>=1;--t){f.qs Zh=qs zG f.ok Zh)qs=t;cm Zh=bK zG in Zh)bK=t;}f.qs Zl=qs zK t=qI ZB t>=1;--t){zb fh[t+1]<t)cN[b8++]=t ZX ql(b8&&fh[cN[b8-1]]>=t)--b8;I qn zR t+zf iO Zh,aw Zh),b8?cN[b8-1]-1:qI);qj+=qn-t zG f.ok Zh){zb bT>0)za u=t ZX u Yz u)Yy=t ZX u Yz u)bc<qo>(ae-u,ae-t,ae ZS{zb bT>0)za u=cm Zh;u<=qn;u=cm Zk)Yy=cm Zh;u<=qn;u=cm Zk)bc<qo>(ae-u,ae-t,ae zm}F qj;}qi qv fs(Z I*aw zv iY=I(-aa*(fb+fU()*(hd-fb)zA
++e9 Zw qC=aA;I qj=gL<1>(f4,aw,iY);qj+=gL<-1>(he,aw,iY);I as=n-ae Zz t zp t<=ae zd t){Yc he.hO Zh)Z9(as&&f4.floor[as]<t)--as YB as zX I qn zR aw Zh,as);qj+=qn zG he.ok Zh){za u zp u Yz u)bc<X>(ae-t,ae,ae+u ZS za u=f4.qs Zl;u<=qn;u=f4.qs Zk)bc<X>(ae-t,ae,ae+u zm aF=(aF*15+qj)/16;fc+=aA-qC;fe+=qj;}qv scan(){qQ=ap YH Z I*aw=eu[aT(1000)<jr?10:aT(10)];Z zq ae;I YK zG aT(100)<fR){za i zj 1,x);i<=zf x Zo n)ZC zv l=le(p Za),r=ri(p Za);zJ=l;j<=r zM{zb j<ZP zO ri(p Zd)<i)Y;fm<qo>(j,i Yi j>Yx zO le(p Zd)>i)Y;fm<X>(i,j zm}}}zb ea==2||(ea&&aF>=f3&&aT(100)>=fa)){fs(aw);F;}ll cF=aA;I as=n Zz b=x ZX b<n zd b){Yc sr Zn z6!as zX I qn zR b+zf as,aw[b-x]),n)Zj le(p[b+1])>x z3 Y;bc<X>(x,b,b z3 zK d=b+2;d Yz d zO sl Ym<b-x zX qh bad=X;zJ:V[p Ym].aV)zb ix Zd>x&&ix Zd<=b){bad ZE qm;}zb bad zX bc<X>(x,b,d zm}as=n Zz b=x ZB b>0;--b){Yc sl[b+1]z6!as zX I beg zj b-zf as,aw[x-b]),0 z6 ri(p Zn)<x)Y;bc<qo>(b-1,b,x)zK a=b-2;a>=beg;--a zO sr[a+1]<x-b zX qh bad=X;zJ:V[YC].suc)zb ix Zd>b&&ix Zd<=x){bad ZE qm;}zb bad zX bc<qo>(a,b,x zm}as=n Zz a=x ZB a ZZ--a){Yc sr[a+1]);zJ:V[YC].suc)zb ix Zd>x)Yc ix Zd-x-1 z6!as zX I qn zR n,x+zf as,aw[x-a]zA za d=x ZX d Yz d zO sl Ym<x-a zX bc<X>(a,x,d zm}aF=(15*aF+I(aA-cF))/16 zu;I cB=36,eN=9,dz=6 Zw eH zC eG zC dL YN bv=3,dZ=100 Zw iP,iN,hE,rok;template<I D>qh bA(e6&f,Z cQ*aC=nullptr){Z zq Z7 f.ae:n-f.ae;I YK ZV az=[](I zy F Z7 i:YD i;}ZV node Zs(I zy F p[az(i)];};
qd ar Zs(Yn j){F Z7 W[p Za][p[j+1]]:W[p[n-j]][p[n-Yx]];}ZV rm=[](I zy F Z7 sr Za:sl[YD i];}ZV lm=[](I zy F Z7 sl Za:sr[YD i];};qk hZ{I a,c,v,w;J key;};hZ dQ[10];I qj ze qd b8 Zs(I a,I c){zL rm(a z3)F Zj Z7 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ar(a,c),w=ar(c,a z6 aC zv qO zR v,w)Zj qO>=-zZ S/2||zZ code(qO)!=zZ bf||!zZ bx Zl)F;qO==v?v+=zZ bf*zZ S:w+=zZ bf*zZ S zG zf v,w)ZI)F;dQ[qj++]={a,c,v,w,0.};F;}zb zf v,w)ZI)F;J key=v+w-ar(a,a)-ar(c,c)-f.beta*zf 0,zf v,w))*.83+f.YZ Zi qj==dz&&key<=dQ[qj-1].key)F;I ej=qj<dz?qj++:qj ZB ql(ej&&dQ[ej-1].key<key){dQ[ej]=dQ[ej-1];--ej;}dQ[ej]={a,c,v,w,key};}zG aC){++iP;I h[]={aC->a,aC->a+aC->d-aC->b,aC->d}Z0 3 zM za k=j ZX k<3 Ya){I a=Z7 h Zd:n-h Zg,c=Z7 h Zg:n-h Zd zG(bv==3||x==a||x==c)&&c>=a+2&&c<n)b8(a,c zm}Yk x<n){za c=x+2;c<n zd c)b8(x,c)zK a ze a<x-1 zd a)b8(a,x zm I ml Ze,mr Ze ZU eA=X zK u ze u<qj zd u){++eG ZV[a,c,v,w,ignore]=dQ Zk;I jz=c-a,hK=a,hi=c zK d=c ZX d<=zf n,c+cB)zd d){zb lm(d)<jz zX qh bad=X zG d>c z3 ZG:(Z7 V[node(d)].aV:V[node(d)].suc)){I t=az(ix Zf z6 t>a&&t<=c){bad ZE qm YT bad zX hi=d;}zb hi==c)Y;ml[c]=mr[c]=n Zz i=c ZB i>a;--zy ml Za zR ml[Yx],lm(Yx zA mr Za zR mr[Yx],rm(i z3 zm I dP=n;I ox=Z7 po[c]-po Ye:po[n-a]-po[n-c];I px=Z7 pp[c]-pp Ye:pp[n-a]-pp[n-c]Zz b=a ZX b<=zf c-1,a+cB)zd b){dP zR dP,rm(b zA zL dP zX ZG:(Z7 V[node(b)].suc:V[node(b)].aV)zv t=az(ix Zf z6 t<=c)hK zj hK,t Yi hK>b)Y;
I qn zR{hi,b+dP,b+jz+mr Zn})zK d zj c Zo b+jz-ml Zn);d Yz d zO b==a+1&&d==c z3 Y;++dL;hE+=aC!=nullptr;I oy=Z7 po Ym-po Zn:po[n-b]-po[n-d];I py=Z7 pp Ym-pp Zn:pp[n-b]-pp[n-d]Zw dc=D*(z2 px)*oy-z2 ox)*py z6 Yp c+dc>B)Y;I m=ar(b,d),t=ar(d,b);I qO zR zf v,w),zf m,t Zr qO ZI)Y;J z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.eg*dc-f.Z5 qO,0))+f.YZ Zi aC){++rok;z-=zZ hJ Zl Yu;}zb f.an&&z>f.ap-f.a3)z+=Z7 f.de(a,b,c,d,v,w,m,t):f.de(n-d,n-c,n-b,n-a,v,w,m,t z6 z>f.ap){f.bo=f.qR;f.aE=f.qs;f.qQ=f.ap;f.ap=z;eA=qo Zj D>0){YY a=a;YY b=b;YY c=c;YY d=d;}qy{YY a=n-d;YY b=n-c;YY c=n-b;YY d=n-a;}I where=qO==v?a:qO==w?a+d-b:qO==m?d:a+d-c;f.qs=Z7 where:n-where zu}}zb aC&&eA)++iN;F eA;}qc b9{J out Ze,in Ze,err ze ll gw zC eS ze qk jc{I x,y,w;J qb;};jc fD[128];I qj zC ir=2100,qI YN fJ Ze Ze,jR zp J hS=.039,aN=.1,dN=.25,gT=.03;qv init(){Yw)qT(fJ Za,W Za,qF W Za zm qv sample(I k,J qb){zq zr Zg,y=zr[k+1];fD[qj++]={x,y,fJ Zc Zf,qb};}qv cY(qh eW){J bq=fD[qj-1].qb Yj qj ZB i ZZ--zy qd[x,y,w,qb]=fD Za zG Yx<qj||!eW){J gap=(bq-qb)*ar;J dh=(-w+out Zc+in Zf z6 dh>aN Yu){J e=qX(gap-dh,-aa,aa)zd gw;err+=abs(e);out Zc=qX((1.-hS*gT)*out Zc+hS*e,-dN Yu,dN Yu);in Zf=qX((1.-hS*gT)*in Zf+hS*e,-dN Yu,dN Yu zm}bq zj bq,qb zm qj ze}qv sync(zO ew-qI<ir)F zd eS;qI=ew;I x Ze,y Ze;Yw)x Za=I(out Za),y Za=I(in Za);Yw)zF zc j)W Za Zd=fJ Za Zd-x Za-y Zd;I YK;Yw)aL[p Za]=W[p Za][p[Yx]]zu qc dF{
qz I g6=4096,h5=g6*4,g8=8192;qV U=uint64_t;qk bM{U a[8]{};qv set(I zy a[i>>6]|=U(1)<<(i&63 zm qv hn(I zy a[i>>6]&=~(U(1)<<(i&63)zm qh bS(I i)Z{F(a[i>>6]>>(i&63))&1;}qh aR(Z bM&b)Z{U v ze zF<8 zM v|=a Zd&b.a Zd;F v!=0 zu;qk aW{bM ao,aM;U aV[16],qP;I d,bs,hc ZU dH;};qk e4{ll dc;J val;float qB;I qJ,iw,k,qs;};aW GA[g6],GB[g6];e4 cs[h5],aG[g6];I cK Ze[g6],az[g8],bj,a5;bM bi Ze,qK Ze,ip Ze,ce Ze;I gy Ze Ze,cnt Ze;U bZ Ze,op Ze,table[64][256];J w Ze Ze,ig Ze,c2,hj,hs=-1.25,fw=-.22,gamma=-.11,iL=-.016 ZU er;I bw=7,fO ze J a6 zC gf=89;J used=0.,jx=.862;I cE=640,ct=120,aw=12,fI zp YP rk(I x){F er&&x?YD x:x;}ll d5 zC hu zC iR zC gA zC bP zC hL ze J c8,br;ab aS;I hM Ze,gS Ze,iJ Ze,gx Ze ZU dC=X;J cx=.285,shift=0.,hh Ze;qv aE(){shift=0. Zz zW){zq aS.a[rk(t)],k=rk(ix Zc);hM Zh=k;gS Zg=t;iJ Zg=hM[t-1];gx[hM[t-1]]=k;}gx[hM[n]]ze zE zc zy J v zj c2,w Za[gx Za]);hh Za=v;shift+=cx*(v-ig Za zm}qi J dM(I k,Z bM&r){zq gx Zg;J a=k==n||r.bS(k z3?ig Zg:c2;J b=!x||r.bS(x)?hh Zg:c2;F a+cx*(b-a zm YP gJ(Z aW&z,I t,I k){F z.hc+z YR.bS(hM Zh)-(gS Zg<=t zm qv c6(zv YK;aW&bH=GA Zl;bH z1 bH.dH ZE bH.bs ze aG Zl={0,0.,0.f,0,0,0,-1};a5 zp J q=zz zk Yp g,1);hj zj Yp g,1)*bt;c2=0.;U x=1399123439;zE zc zy qK Za z1 ip Za z1 bi Za z1 ce Za z1 cnt Za YN u=p[rk(i)];op Za=er?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bZ Za=x;zF zc j){I v=p[rk(j)];I r=er?E[v]Zk.e:E Zk[v].e;w Za Zd=(er?W[v]Zk:W Zk[v])+lround(zz ar*r)-q*r;
zb w Za Zd>=aa*hs||j==i z3 ce Za zS j zm ig Za=w Za[i==n?0:Yx];c2+=ig Za;}c2=c2/(n z3+fw Yu;aE zn YO zv u=p[rk(i)];Z e5&h=V Zk;ip[er?YD h.l:h.r]zS i);qK[zk er?YD h.r:h.l,i-ct)]zS i);Z ZD dq=er?h.suc:h.aV Zj dq zY)bH.aM zS i)zK v:dq){I j=rk(ix[v]z6!bi Za.bS(j)){bi Za zS j);gy Zd[cnt Zd++]=i zu bH YR zS i);bH.qP^=bZ Za;}aG Zl.val=shift-dM(0,bH YR)zK t=2;t zc t)za q ze q<8 zd q)qK Zh.a[q]|=qK[t-1].a[q];U bl ze ZL){zL(j&31))bH.aV[j/32]=bl;bl+=op Zd;}Zy);table Zd Zg=table Zd[k&(YX)]+(i<=n?op Za:0 zm}qi U qC(Z aW&g,I k zv i=k>>5,b=i*4;qr r=qr(g YR.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aV Za+table Zn[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc g7{J cx=.41,as=1.25;float bq Ze Ze;qv init(){Z3 zr[rk(i)],r=er?YD Zb l:Zb r Zw ad Zq t=n;t>=i;--t zO t<r&&!bi[t+1].bS(i)){ad+=z2 I(op Za))*I(op[t+1]>>32)-z2 I(op Za>>32))*I(op[t+1]);ad zj ad,0LL ZS ad ze bq Zh Za=float(cx*zf as Yu,hj*ad)zm}}qi J fQ(Z aW&g,I t,I first){zb first>t)F 0.;J q=0. Yj first>>6;i<=(t>>6)zN U ay=g YR.a Za zG i==t>>6)ay&=~U(0)>>(63-(t&63 zA ql(ay){q+=bq Zh[64*i+qu(ay)];ay&=ay-1 zu F q zu qi float i1(){zb bj<=cE)F-1e30f;qG(cs,cs+cE,cs+bj,[](Z e4&a,Z e4&b){F a.qB>b.qB;});bj=cE;F cs[cE].qB;}qh optimize(zD J a7=ai;c6 zn g7::init zn aW*an=GA,*qs=GB Zz zW zO zP bj ze float dD=-1e30f zK g ze g<a5 zd g){zL(g&255)&&zP aW&z=an[g]zd iR;I f zC ak ze ZA 8 zN
U ay=z YR.a Za YB f&&ay)f=i YL(ay);U d=ay&ip Zh.a Za zG d){zb ak||(d&(d-1))){ak=ZB qm;}ak=i YL(d zm}zb ak<0)Y Zj t-f>ct zO ak&&ak!=f)Y;ak=f;}J jp=g7::fQ(z,t,f);I d=z.d+z YR.bS(t)ZV de Zs(I k){++d5;I nd=d-(k<=t),bd=gJ(z,t,k z6 zf nd,bd)>aw)F;U a=qC(z,k)Zw dO=z2 I(op Zg))*I(a>>32)-z2 I(a))*I(op Zg>>32);J val YH I jG=-1 Zz h=z.bs;h ZZ h=aG ZF.qs){++hu;J r=aG ZF.val+w[aG ZF.k]Zg zG r>val)val=r,jG=h;}val-=hj*dO zG z YR.bS(YX))val+=(1.-cx)*(c2-ig[YX]);I b=iJ Zg zG z YR.bS(b))val+=cx*(c2-hh Zn z6 t==n)val+=w Zg Zl-dM(k,z YR);J jU=dC?nd+cx*(bd-nd):J(zf nd,bd zA float ba=val+jp-(k<=t?g7::bq Zh Zg:0.f)+aa*jU*(gamma+iL*jU)Zj fI&&((k==t&&z.dH)||(k==hM Zh&&!z.hc)))ba=1e30f zG ba<dD)F;cs[bj++]={aG[jG].dc+dO,val,ba,jG,g,k,nd}zG bj==h5)dD=i1(zm zG ak){zb z.aM.bS(ak)&&qK Zh.bS(ak))de(ak ZS{ZA 8 zN U ay=z.aM.a Za&qK Zh.a Za YB ay)Y zG hs>-9.){U ji Zq h=z.bs;h ZZ h=aG ZF.qs)ji|=ce[aG ZF.k].a Za zG i==f/64)ji|=U(1)<<(f&63);ay&=ji;}ql(ay zv k=i YL(ay);ay&=ay ZB de(k zm}}}zL bj zg i1 zn gA+=bj Zj t==n zX qY(az,0,qF az);a5 Zq h ze h<bj zd h){qd u=cs ZF;I k=u.k;cK Zh ZF=(u.qJ<<9)+k;Z aW&z=an[u.iw];bM r=z YR;r.hn(k);U qP=z.qP^bZ Zg;I ej=qP&(g8-1)Z9(az[ej]){ZD a7=qs[az[ej]-1]Zj a7.qP==qP&&!memcmp(&a7 YR,&r,qF r)zX ej=(ej z3&(g8-1 zm zL az[ej]){aW&y=qs[a5];az[ej]=++a5;y=z;y.qP=qP;y YR=r;y.hc=gJ(z,t,k);y.d=u.qs;y.bs=ZB y.dH=!y.d;y.aM.hn(k);ZA cnt Zg zN I v=gy Zg Za YB r.aR(bi[v]))y.aM zS v zm za i=(k>>5)ZX i<=n/32 ZC)y.aV Za-=op Zg;}
aW&y=qs[az[ej]-1];u.qs=y.bs;y.bs=h;u.val-=dM(k,r);aG ZF=u;}swap(an,qs zm++bP;c8=-1e90;I at=ZB ZA bj ZC)zb cs Za.val>c8&&Yp c+cs Za.dc<=B)c8=cs Za.val,at=i zG at<0 zg ab cO=qq;cO.a[rk(n)]=zr[rk(cs[at].k)]Zz i=n-1,h=cs[at].qJ;i;--i zv z=cK Za ZF;cO.a[rk(i)]=zr[rk(z&511)];h=z>>9;}cO.qH Zi cO zs>ai+1e-14){++hL;ad=cO;ai=cO.qb zn br+=100.*(exp(ai)-exp(a7))/(Q+100000*(n-1)zm zB}qh cu=X;qv f5(J ah){zL cu&&ah>=.25){aS=ad;cu=qo zu qv final(zD J qw=zh Zj qw+.004>=qn)F;Yl a6=0. YB cu)aS=qq;Z3 zr Za;a6+=zf i-le(x),120)+zf ri(x)-i,120 zm a6*=.5/n zG a6>gf)F;J aZ=qw+(qn-qw)*(a6>53?.55:.92);J hp=sqrt(480./n)*qX(sqrt((aZ-qw)/.49),.25,1.1);I qW=qX(I(cE*hp),64,1800),dS ze J eM=0.;ZA bw zN J a=zh,qM=aZ-a Zj qM<.004||dS>=3 zX er=(i+fO)&1;Yl dC=i>=3;cE=qW zG i>=2){cE=qX(I(qW*(.72+fU()*.93)),64,2048);ct=43+aT(137);hs=-.95-.55*fU zn gamma=-.038-.14*fU zn fw=-.095-.215*fU zn iL=-.004-.018*fU(Yi eM>0 zO qM<eM*74 zX cE zR cE,I(zf 3000.,qM*.82/eM))zm J dj=ai YB optimize(aZ)zX J ev=(zh-a)/cE;eM=eM?.4*eM+.6*ev:ev zG ai>dj+1e-14)dS ze qy++dS;}used+=zh-qw zu qc ia{J qb Ze,hN;J ii(I t){F qX(.83*qb Zh,-.65 Yu,.65 Yu zm qv jB(I t,J qs){J y zj 0.,qs)-zk 0,-W[zr Zh][zr[t+1]]);J a=qX(y,-2. Yu,2. Yu);hN+=.0017*(a-hN);qb Zh+=.116*(a-hN-qb Zh zm}qc au{I cp=1,gi=5;J dR=.09,iu=.35,gE=.14,hG=.69 Zw gl,gu,eA,eJ;qk f0{cQ a8,other;I bu,qW,qj;J aD,hc ZU cA;qv reverse(zZ hY&dJ){dJ.i3(qW);I a=a8.a,b=a8.b,c=a8.c,d=a8.d;
cQ m{a,a+d-c,a+d-b,d,0,{}};m.ho zn m.apply zn za i:{a,b,c,d})aL[zr Za]=W[zr Za][zr[Yx]];--b9::qj zu;}I eI=7;J iy=.275,ju=.067,i6=.94;J jt=.47,jK=.59,eU=.024,jk=.32;J ga=1.,jE=.50,i4=1.012,eF=2.3,ev=.8;I jo=9,im=43,gb=40,gD=3;qc eX{qz I K=4;I aX Ze,aN Ze,aH,hQ Ze,target Ze Ze,bQ Ze;I q,cH[K]Ze,qt[K]ZU cR(I zy ZK<bQ Za Ya YS target Za Zg zG aN Zd==aH)Y;zL aX Zd){aX Zd Yr F qo zu ZK<bQ Za Ya YS target Za Zg zG aN Zd==aH)Y;aN Zd=aH zG cR(aX Zd)){aX Zd Yr F qo zu F X;}qh gH(qh){z5 aX Za=hQ Za=bQ Za ze zJ=i ZX j zc j){zq zr Za,y=zr Zd zG aI Zc Zf||Zb r<=V Zf.l)target Za[bQ Za++]=j zu za i=n;i;--zy++aH;cR(i zm q ze YO)zb aX Za)hQ[aX Za]Yr qy++q Zj q>K||q<2 zg q ze YO)zL aX Za){qt[q]ze zJ Yr j;j=hQ Zd)cH[q][++qt[q]]=zr Zd zd q;}F qo zu qc h7{qV fZ=qr char;qz J fC=-1e90;qz I as=80000000;I d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;I gI[4][4]Ze,qp[4]Ze,cY[4]Ze,beg Ze,L Ze,H Ze;I jS Ze Ze,b8 Ze Ze,aH Ze Ze,fL Ze,qM[4][4]Ze,qE[4][4]Ze;qk jQ{I r zC m zC c ze unique_ptr<J[]>fi;unique_ptr<I[]>eD;unique_ptr<fZ[]>trace;qv reserve(I a,I b,I t){zb r<a)fi.qL(),fi.qL(new J[r=a]z6 m<b)eD.qL(),eD.qL(new I[m=b])Zj c<t)trace.qL(),trace.qL(new fZ[c=t]zm}eb;J a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;I hV,av,iQ,used;qi J eY(Yn k,I y){F co*(z2 O Za[d Za]-O Za Zg)*V Zf.p-z2 P Za[d Za]-P Za Zg)*V Zf.o zm qv iS(I ep zv id[]={0,1,2,3};ZA eX::q ZC)zF<i zM zb eX::qt[id Za]>eX::qt[id Zd])swap(id Za,id Zd);
ZA 4 zN d Za=i<eX::q?eX::qt[id Za]:0 zK u zp u<=d Za zd u){I y=x Za Zk=eX::cH[id Za]Zk;ch Zf Yr r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZA 4 zN za u zp u<=d Za zd u YA x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]z3 Z0 4 zM gI Za Zd Zk=gI Za Zd[u-1]zK p:V Zf.aV)gI Za[ch[p]]Zk zj gI Za[ch[p]]Zk,r[p]zm hi Za[d Za]=n zK u=d Za;u;--u)hi Za[u-1]zR V[x Za Zk].r,hi Za Zk)ZB}I m ze z5 I y=zr Za;fL Zf=i zG ch Zf)beg[++m]Yr}beg[m+1]=n ZX z4<4 zd j zv k Zq u ze u<=d Zd zd u){zb u>ep)lo Zd Zk zj lo Zd Zk,fL[x Zd[u-ep]]z6 u+ep<d Zd)hi Zd Zk zR hi Zd Zk,fL[x Zd[u+ep+1]]-1)Z9(k<d Zl&&gI Zl Zd[k+1]<=u)++k;qp Zd Zk=gI Zd Zl Zk;cY Zd Zk=k zu zI<4 ZC)z4<4 zM zb i!=j zv a zC b Zq u ze u<=d Za zd u){ql(a<=d Zd&&(hi Zd Ye<lo Za Zk||a<gI Za Zd Zk))++a Z9(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&gI Zd Za[b+1]<=u)++b;qM Za Zd Zk=a;qE Za Zd Zk=b zu I l zC h ze zE<=m zN ql(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Z9(l<d Zl&&hi Zl[l]-l<i)++l;L Za zj l,beg[zk 0,i-ep)]-i);H Za zR h,beg[zf m,i+ep)+1]-1-i zm J g zj 1,Yp g);co=g*bt ZV am Zs(I u,I v){F E Zk[v].g-zz g*E Zk[v].e;}Zz v zp v zc v){J qW=am(x[ch[v]][r[v]-1],v)zK u ze u zc u)w Zk[v]=am(u,v)-qW;}za u ze u zc u)ZK<=d Zl Ya){a Zk Zg=w[x Zl Zg]Zk;b Zk Zg=w Zk[x Zl Zg];z Zk Zg=eY(0,k,u zm}qV D2[[gnu::vector_size(16)]]=J;qV I2[[gnu::vector_size(16)]]=Zu;qi D2 load(Z J*p){D2 v;qT(&v,p,16);F v;}qi I2 gs(Z ll*p){I2 v;qT(&v,p,16);F v;}qi qv store(qv*p,Z ZD v){qT(p,&v,16 zm qi D2 mx(D2 x,D2 y){F x>y?x:y;}
J bk(I ep,ab&out,zD av=iQ=used=hV ze zL eX::gH(X)||eX::q>4){hV=2;F fC;}iS(ep);I K=d Zl Zo A=d[1]Zo B=d[2]Zo C=d[3]Zo sz=B*C*K;eb.reserve(4*sz,A*B*C,zf as,A*sz zA J*fi=eb.fi.get zn I*eD=eb.eD.get zn fZ*trace=eb.trace.get zn qY(aH,-1,qF aH);I v[4]Yf dy[]={0,0,C,1}zK&u=v[1];u<A zd u)za v2=qM[1][2]Zk;v2<=qE[1][2]Zk zd v2){v[2]=v2 Zz v3 zj qM[1][3]Zk,qM[2][3][v2]),e zR qE[1][3]Zk,qE[2][3][v2]);v3<=e zd v3){zL(iQ++&1023)Yv>=qn){hV zp F fC;}v[3]=v3;I h=u+v2+v3;I l=L ZF,p=H ZF,id=v2*C+v3;zI<4 ZC YS v Za;l zj l,zk qp Za Zd,lo Za Zd-h zA p zR p,zf cY Za Zd,hi Za Zd-h)Yi l>p)Y zG av+p-l+1>as){hV=3;F fC;}eD[u*B*C+id]=av-l;fZ*iF=trace+av;av+=p-l+1 Zw hT Ze;qY(hT+l,0,(p-l z3*qF(ll zA J*gK=fi+id*K;I qI[]={0,x[1]Zk,x[2][v2],x[3][v3]};zI<4 zN J*b4=gK+i*sz YB v Za){fill(b4+l,b4+p Zo fC z6!h)b4 Zl ze Y;}I j=v2-(i==2),k=v3-(i==3)Zj aH Zd Zg!=u-(i==1)){fill(b4+l,b4+p Zo fC);Y;}I ll zj l,jS Zd Zg),rr zR p,b8 Zd Zg)Zj ll>rr){fill(b4+l,b4+p Zo fC);Y;}fill(b4+l,b4+ll,fC);fill(b4+rr Zo b4+p Zo fC);I y=qI Za;J f Zq c zp c<i zd c)f+=eY(c,v[c],y);J d1=i==1?0:w[qI[1]]Zf,d2=i==2?0:w[qI[2]]Zf,d3=i==3?0:w[qI[3]]Zf;J*gV=gK-dy Za*K;I k0=ll;for(;k0<rr;k0+=2 zv k=k0;D2 e0=load(gV+k)+load(a Zf+k),e1=load(gV+sz+k)+d1,e2=load(gV+2*sz+k)+d2,e3=load(gV+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b4+k,e+load(z Zf+k)+f);store(hT+k,gs(hT+k)|(t<<(i*2))zm za k=k0;k<=rr Ya){
J e0=gV Zg+a Zf Zg,e1=gV[sz+k]+d1,e2=gV[2*sz+k]+d2,e3=gV[3*sz+k]+d3;J p0 zj e0,e1),p1 zj e2,e3);I t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zA b4 Zg zj p0,p1)+z Zf Zg+f;hT Zg|=t<<(i*2 zm}gK[l]=h?fC:0.;iF Zl=hT[l]zK k=l ZX k<=p Ya){J e0=gK[YX],e1=gK[sz+YX]+b[qI[1]]Zg,e2=gK[2*sz+YX]+b[qI[2]]Zg,e3=gK[3*sz+YX]+b[qI[3]]Zg;J p0 zj e0,e1),p1 zj e2,e3);iF[k-l]=hT Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zA gK Zg zj p0,p1 zm++used;aH[v2][v3]=u;jS[v2][v3]=l;b8[v2][v3]=p zu J ad=fC;I h=ZB ZA 4 ZC)zb fi[(i z3*sz-1]>ad)ad=fi[(i z3*sz-1],h=i zG h<0){hV=4;F fC;}ZA 4 ZC)v Za=d Za;out=qq zK t=n;t;--t zv where=eD[(v[1]*B+v[2])*C+v[3]]+v Zl;
#line 473 "ShelfGuard-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zj 1,Yp g),jD=ZH g-Yp g-co*(ZH c-Yp c)-g*zz(ZH e-Yp e);F jD zu qc h7{I ct=8,dU,hL,all;J dw,cv ZU iU(zv cN[4],c ze Z3 ad.a Za,j ze for(;j<c zd j zv z=cN Zd zG aI Z6 Zc||V Z6.r<=Zb l zX}zb j==c zO c==4 zg cN[c++]=x zu zB}qv eT(zD J qp=zh zG qp+.01>=qn||!iU())F;qq=ad;zL eX::gH(X))F;I av zp ZA eX::q ZC)av*=eX::qt Za ZX I ep=av<(qn-qp)*25.e6?n:zf n,ct);I dS ze ZA 20&&dS<2 Yv+.005<qn zN ab out;J br=bk(ep,out,qn-.003 z6 hV)qm zd dU;all+=ep==n Zj br>1.e-8&&ZH c<=B&&out zs>ai zV){J a7=ai;qq=out;qU()zd hL;dS ze cv+=100.*(exp(ai)-exp(a7))/(Q+100000.*(n-1)ZS{zb ep==n zX ep zR n,ep*2)zd dS zu dw=zh-qp zu qc bV{qV Bits=Zv;J qb(ll c,I g,I r){F(ZY((J)zk 1,g)))-c*bt-zz r;}qh fV(ab&p){Bits used;Z3 p.a Za zG x<1||x>n||used Zc||Zb l>i||Zb r<i||(cd Zc&~used).any()zg used zS x zm F p.c<=B;}}qc ca{qz I M=10,T=ZO M;qk jd{I a,b,o,p,qp,l,r;};qk b2{ll c;I g,r,cF;};qk ib{I cF,v;};qk h1{I m zC L[M],R[M],bi[M],dA[M];jd q[M];aO br[M][M]Zw a4,ey[M][M];I ds,dt,jq[M+1]Zw O[T],P[T],cl[T],ie;I b5[M],qx[M+1];};I hF,cj,ge,iZ,cX,eA,ik;J aD,dp ZU iT(h1&d,Z2 YG aU,I qS){Z I m=d.m=aU.qt Zi m<2||m>M Yo a9 Ze,qB Ze,fH Ze Yf eo Ze z1 fill(a9,a9+N,-1);ZA m zN I t=aU Za zG t<1||t+qS-1>n||(i&&aU[ZP]+qS>t)zg zq ZQ Zh,y=ZQ[t+qS-1];a9 Zc=a9 Zf Yr d.q Za={x,y,Zb o+(qS>1?V Zf.o:0),Zb p+(qS>1?V Zf.p:0),t,zk Zb l,V Zf.l-qS z3,zf Zb r,V Zf.r-qS z3};d.dA Za=i&&aU[ZP]+qS==t;}
ZL zv z=ZQ Zd;qB Z6=j ZU fixed=a9 Z6<0;fH Zd=fH[Z1]+(fixed?V Z6.o:0);eo Zd=eo[Z1]+(fixed?V Z6.p:0);}d.a4=a.c;d.ds=a.g;d.dt=a.e;d.ie Zq x ze x<m zd x){ZD u=d.q Zc;I l=u.l,r=u.r,hR Zq z zp z zc z)zb a9 Z6<0){zb cd[u.a]Z6||cd[u.b]Z6)l zj l,qB Z6 z3 Zj aI[u.a]Z6||aI[u.b]Z6)r zR r,qB Z6-qS);}Yk a9 Z6!=x&&(cd[u.a]Z6||cd[u.b]Z6))hR|=ZO a9 Z6;d.bi Zc=hR;d.L Zc=l;d.R Zc=r;d.ie+=u.p Zz k ze k<m Ya){Z I t=aU Zg;d.ey Zg Zc=z2 fH[t-1])*u.p+z2 eo[n]-eo[t+qS-1])*u.o;d.br Zg Zc={0,0};zL d.dA Zg)d.br Zg Zc=d.br Zg Zc+E[ZQ[t-1]][u.a]Zj k+1==m||!d.dA[k+1])d.br Zg Zc=d.br Zg Zc+E[u.b][ZQ[t+qS]]Zj l<=t&&t<=r)d.b5 Zg|=ZO x;}d.a4-=d.ey Zc Zc;d.ds-=d.br Zc Zc.g;d.dt-=d.br Zc Zc.e Zj d.dA Zc){qd e=E[d.q[x-1].b][u.a];d.ds-=e.g;d.dt-=e.e;}ZG ze y<x zd y)d.a4-=z2 d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cl Zl ze Z I g4=(ZO m)-1 Zz qx zp qx<=g4 zd qx){zq zi(qr)qx),k=qx^(ZO x);ZD u=d.q Zc;d.O[qx]=d.O Zg+u.o;d.P[qx]=d.P Zg+u.p;d.cl[qx]=d.cl Zg Zz v=k;v;v&=v-1){Z ZD y=d.q[zi(qr)v)];d.cl[qx]+=zf z2 u.o)*y.p,z2 y.o)*u.p zm}F d.a4>=0&&d.ds>=0&&d.dt ZZ}qh cI(Z b2&a,Z b2&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qh de(ZM b2>&v,b2 a,I as){for(Z ZD b:v)zb cI(b,a)){++cX;F X;}size_t n ze for(Z ZD b:v)zL cI(a,b))v[n++]=b;v.resize(n)Zj as>0&&n>=size_t(as)){qd key=[](Z b2&q)->J{F.000015*q.g-zz q.r-q.c*bt;}ZV it=min_element(v zw v zT[&](qd x,qd y){F key(x)<key(y zm)Zj key(*it)>=key(a)){++ik;F X;}*it=v.back zn v.pop_back()zd ik;}zB}
qh bk(ab&out,Z2 YG aU,J qn,I as,I qS=2){Z J qp=zh zG qn-qp<.003 zg h1 d{}YB iT(d,a,aU,qS))F X zd hF;Z I m=d.m,g4=(ZO m)ZB ZM ZM b2>>h((ZO m)*m);ZM ib>aY{{0,-1}};aY.reserve(4096);J qW=a zs,ad=qW;I bN ze b2 cT{}ZV push Zs(I qx,I x,b2 q){zb qx==g4){J cM=bV::qb(q.c,q.g,q.r z6 cM<=ad zV)F;ad=cM;bN=aY.qt zn aY Yt({q.cF,x});cT=q;}qy{ZD il=h[qx*m+x]YB de(il,q,as))F;aY Yt({q.cF,x});q.cF=I(aY zo)ZB il Yt(q);}}Zw di[M][M+1]z1 zF<m zM{di Zd[m]=ZW 55 zK k=m ZB k ZZ--k)di Zd Zg=(d.b5 Zg&(ZO j))?zf d.ey Zg Zd,di Zd[k+1]):di Zd[k+1];}qd fq Zs(I qx,I k,I y,I x,I rem,b2 v){qd e=d.br Zg Zc zG k&&d.dA Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ey Zg Zc+d.O[qx]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zw lower=d.cl[rem]+(d.O[qx]+d.q Zc.o)*d.P[rem]Zz d0=rem;d0;d0&=d0-1){lower+=di[zi(qr)d0)][k+1]zG v.c+lower>B)F;}zb v.c+lower<=B){++iZ;push(g4^rem,x,v zm}Zz x ze x<m zd x)zb(d.b5 Zl&(ZO x))&&!d.bi Zc)fq(0,0,0,x,g4^(ZO x),{d.a4,d.ds,d.dt,0})ZU fX=qo Zz qx zp qx<g4 zd qx){zb zh>=qn||aY zo>195000){fX=X;qm;}I qM=d.b5[zt(qr)qx)]&~qx,k=zt(qr)qx z6!qM)Y;++ge Zz i=qM;i;i&=ZP){zq zi(qr)i z6 d.bi Zc&~qx)Y;Z I rem=g4^(qx|(ZO x zA za b=qx;b;b&=b-1){I y=zi(qr)b);for(qd v:h[qx*m+y])fq(qx,k,y,x,rem,v);}}}cj+=fX;aD YJ zL bN zg out=a Zz i=m ZB i ZZ--zy zL bN zg Z qd z=aY[bN];Z qd q=d.q[z.v];ZH a[aU Za]=YW zG qS>1)ZH a[aU Za+1]=q.b;bN=z.cF;}ZH qH Zi bN||ZH c!=cT.c||ZH g!=cT.g||ZH e!=cT.r||!bV::fV(out)zg++eA;dp zj dp,ad-qW);zB}}qc eB{qz I g9=11;
qk hW{I to;float aq;};qk g5{I n;I a[9];J v;};qk d8{zU at;J aq;};I ij,eR,fp,hm,gk,fT,f1;J aD,dp;J qb(J G,ll eY,Z aO&e){F e.g-G*(bt*eY+zz e.e zm ZM d8>cf(Z2 I ck,J aZ){Z J G zj 1,a.g),js=ck==0?.88:ck==1?.23:1.41;I P Ze Yf O Ze z1 za k zp k zc k){zq ZQ Zg;P Zg=P[YX]+Zb p;O Zg=O[YX]+Zb o;}ZM pair<float,I>>qN;array<ZM hW>,N>d9 ZV bA Zs(Yn j){Z zq ZQ Za,y=ZQ Zd Zw o=O[Z1],p=P[n]-P Zd Zj i<j)o-=Zb o;qy p-=Zb p Zw hb=z2 O[ZP])*Zb p+z2 P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-hb;};z5 zL(i&7)Yv>=aZ zX Z zq ZQ Za;Z qd a7=E[ZQ[ZP]]Zc+E Zc[ZQ[Yx]];ZM hW>v;zJ=Zb l;j<=Zb r zM zb abs(i-j)>1){Z I l=ZQ[Z1],r=ZQ[j+1],y=ZQ Zd;Z qh a0=l&&aI Zc[l],b0=r&&cd Zc[r]Zj(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;Z qd e=E[l]Zc+E Zc[r]-a7;J aq=qb(G,bA(i,j),e)+(1-js)*G*bt*bA(i,j)-14500.*(a0+b0);aq+=ck==1?45.*zf 70,abs(i-j)):20.*zf 25,abs(i-j Zr aq>-45000.)v Yt({j,float(aq)});}qd fg=[](qd a,qd b){F a.aq>b.aq;}Zj v zo>g9){qG(v zw v.qw()+g9,v zT fg);v.resize(g9 zm zL v zY){sort(v zw v zT fg);qN Zt(-v Zl.aq,i);d9 Za=qR(v zm}I fu zR 27,I(qN zo Zr I(qN zo)>fu)qG(qN zw qN.qw()+fu,qN.qn(zA qN.resize(fu);sort(qN zw qN.qn(zA ZM d8>out,a7 ZV de Zs(Z g5&b,J cM){zU at(b.a,b.a+b.n);sort(at zw at.qn(zA cM+=480.*b.n;for(ZD u:a7)zb u.at==at){u.aq zj u.aq,cM);F;}a7 Yt({qR(at),cM});}ZV cmp=[](qd a,qd b){F a.v>b.v;};for(qd[_,u]:qN)zb zh<aZ){ZM g5>bf{{1,{u},0.}},qs;float jF=-95000.f;
za d zp d<=7&&!bf zY Yv<aZ zd d){qs Zx for(Z ZD b:bf)for(qd[j,aq]:d9[b.a[d-1]]){zb j==u&&d>=3){++hm;de(b,b.v+aq);Y;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<jF)Y;g5 v=b;v.a Ym=j;v.n=d ZX v.v+=aq;qs Yt(v)zd fp;}zb qs zo>11){qG(qs zw qs.qw()+11,qs zT cmp);qs.resize(11 zm bf.swap(qs);}}qd qB=[](Z ZD a,Z ZD b){F a.aq>b.aq;};sort(a7 zw a7 zT qB);Z I b8=min<I>(17,a7 zo);gk+=a7.qt zn ZA b8 zN zb zh>=aZ zX zb i<8)ZH qf(a7 Za);zJ=i ZX j<b8 zM{zU v;set_union(a7 Za.at zw a7 Za.at zT a7 Zd.at zw a7 Zd.at zT back_inserter(v Zr v zo<5||v zo>ca::M||v==a7 Za.at||v==a7 Zd.at)Y ZU dup=X;for(Z ZD z:out)zb z.at==v){dup ZE qm;}zL dup)ZH qf({qR(v),.56*(a7 Za.aq+a7 Zd.aq)+2500.})Zj out zo>=27 zX}zb out zo>=27 zX}sort(out zw out zT qB);F out;}qh eT(ab&out,Z2 I ck,zD Z J qp=zh zG n<31||qn-qp<.025 zg++ij ZV a5=cf(a,ck,zf qn-.010,qp+.047 Zr a5 zY)F X zd eR;ab ad=a ZU good=X;I k ze for(ZD[v,r]:a5){zb zh+.004>=qn||k>=10)qm Ya zd fT;ab p zG ca::bk(p,a,v,zf qn,zh+.018),19,1)&&p zs>ad zs zV){ad=p;good=qo zd f1;}}aD YJ zL good zg out=ad;dp zj dp,ad zs-a zs);zB}}qc cb{qz I i7=6;qk cC{I i zC j zC k zC fk zC fl ze ll am ze aO g{};J qB=-1e90;};qk ja{cC a[i7];I n ze};I iI,cj,gF,iX,dW,fE,dp,gN;Zu fT,cK,rej;J br,aD;qv qA(ja&b,cC x){I k zR b.n,i7-1 z6 b.n==i7&&x.qB<=b.a Zg.qB)F Z9(k&&x.qB>b.a[YX].qB)b.a Zg=b.a[YX],--k;b.a Zg=x;b.n zR i7,b.n z3;}aO qM(Z2 Yn j){F E[ZQ[ZP]][ZQ Zd]-E[ZQ[ZP]][ZQ Za];}
aO qE(Z2 Yn j,I w){F E[ZQ[j+w-1]][ZQ[i+w]]-E[ZQ[i+w-1]][ZQ[i+w]];}cC b7(Z2 Z ll*O,Z ll*P,Yn j,I w){ll q=O[i+w-1]-O[ZP],r=O[j+w-1]-O[Z1],p=P[i+w-1]-P[ZP],s=P[j+w-1]-P[Z1]Zw eY=(r-q)*(P[Z1]-P[i+w-1])+(p-s)*(O[Z1]-O[i+w-1])+r*p-q*s;aO e=qM(a,i,j)+qE(a,i,j,w)+qM(a,j,i)+qE(a,j,i,w);F{i,j,w,I(r-q),I(s-p),eY,e};}qh f8(cC a,cC b){za i:{a.i,a.j})zJ:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zB F X;}pair<ll,aO>iD(Z2 cC x,cC y){ll c=x.am+y.am;aO e=x.g+y.g;I L[2]={x.i,x.j},R[2]={y.i,y.j}ZV iq Zs(I a0,I a1,I b0,I b1){F E[ZQ[a1]][ZQ[b1]]-E[ZQ[a1]][ZQ[b0]]-E[ZQ[a0]][ZQ[b1]]+E[ZQ[a0]][ZQ[b0]];}Zz p ze p<2 zd p)za q ze q<2 zd q){Z I i=L[p],j=R[q],sign=(p==q?1:-1)Zj i<j){c+=z2 sign*x.fk)*y.fl Zj i+x.k==j)e=e+iq(i+x.YX,L[p^1]+x.YX,j,R[q^1]);}qy{c+=z2 sign*y.fk)*x.fl Zj j+y.k==i)e=e+iq(j+y.YX,R[q^1]+y.YX,i,L[p^1]);}}F{c,e};}J aq(ll t,I g,I r){F(g?log(J(g)):-60.)-t*bt-zz r;}qh eT(ab&out,Z2 J aZ){zb n<24||zh+.009>=aZ zg++iI;Z J t=zh,cP=t+.70*(aZ-t),fB zj 1,a.g),hS=zz fB,pay=fB*bt ZV L=Z8>>(),R=Z8>>zn ll O Ze{},P Ze{};z5 O Za=O[ZP]+V[ZQ Za].o;P Za=P[ZP]+V[ZQ Za].p;}qd bF Zs(aO e){F e.g-hS*e.e;}Zz w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zh>=cP)Y;I l Ze,r Ze;Zv em Ze,dq Ze;zI+w-1 zc zy l Za zp r Za=n-w ZX zF<w zM{zq ZQ[i+j];l Za zj l Za,Zb l-j);r Za zR r Za,Zb r-j);em Za zS x);dq Za|=cd Zc;}}zI+w*2 zc zy zb(i&7)==0 Yv>=cP zX I z=w>=5?1:0;
zJ zj i+w Zo l Za);j<=r Za zM{zb i<l Zd||i>r Zd||(dq Zd&em Za).any())Y;++fT;cC q=b7(a,O,P,i,j,w);J v=bF(q.g)-pay*q.am;YV(qM(a,i,j zA qA((*L)Za Z6,q);YV(qM(a,j,i zA qA((*L)Zd Z6,q);YV(qE(a,i,j,w zA qA((*R)[i+w-1]Z6,q);YV(qE(a,j,i,w zA qA((*R)[j+w-1]Z6,q);}}}J a7=a zs,ad=a7 zV ZU eA=X Zz k zp k<n Ya){zb(k&7)==0 Yv+.0007>=aZ zX for(ZD a0:(*R)Zg)for(ZD a1:(*L)[k+1])ZA a0.n ZC)zF<a1.n zM{cC x=a0.a Za,y=a1.a Zd Zj f8(x,y))Y;++cK ZV[eY,e]=iD(a,x,y);Z ll c=a.c+eY Zj c>B)Y;Z qh m0=a.c+x.am>B||aq(a.c+x.am,a.g+x.g.g,a.e+x.g.e)<a7 zV;Z qh m1=a.c+y.am>B||aq(a.c+y.am,a.g+y.g.g,a.e+y.g.e)<a7 zV;zL m0&&!m1)Y;Z J v=aq(c,a.g+e.g,a.e+e.e z6 v<=ad)Y;ab q=a ZV iW Zs(cC z){ZA z.k ZC)swap(YW[z.i+i],YW[z.j+i]zm;iW(x);iW(y);q.qH Zi q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}Zv aN ZU cA ZE Z3 YW Za zG Zb l>i||Zb r<i||(cd Zc&~aN).any()){cA=X;qm;}aN zS x);}zL cA)Y;Z I width zj x.k,y.k);dp zj dp,width);gN zj gN,2*(x.k+y.k zA dW+=m0&&m1;fE+=a.c+x.am>B||a.c+y.am>B;ad=v;out=q;eA ZE}}++cj Zj eA){++gF;br zj br,ad-a7 zm aD+=zh-t;F eA;}}

qc aB{I cW ze qk aK{I l,r ZU hf;I h[2],t[2],g,e Zw c;I qg[4],qe[4];};qk jf{ab ad;J v YH I cS zC an zC k zC gX zC gc zC g2 ze Zu d5 zC fz ze}ZU fv(zx q zv aN Ze{}zK p zp p zc p){zq YW[p]zG x<1||x>n||aN Zc||p<Zb l||p>Zb r zg ZG:Zb aV)zL aN Zf zg aN Zc zp}zB}jf hr(zx A,zx B0,I as,qh sep,zD jf z;z.ad=A;z.v=A.qb Zi A.c>B||as<0||as>16||zh>=qn||!fv(A)||!fv(B0))F z Zj B0.c<=B&&B0 zs>z.v zV)z.ad=B0,z.v=B0 zs,z.g2 zp I c5 Ze{};ZL)c5[A.a Zd]=j;ZM aK>b(1);I l=1,qN ze z5 qN zj qN,c5[B0.a Za]z6 qN!=i)Y ZU gv=l==i zG sep&&!gv&&b zo>1&&!b.back().hf)b.back().r Yr qy{aK v{};v.l=l;v.r Yr v.hf=gv;b Yt(v zm l=i ZX}I m=I(b zo)ZB b Zt zn z.cS=m;Z ab*bY[2]={&A,&B0};zI<=m zN ZD v=b Za zK st ze st<2 zd st){zx p=*bY[st];I d=2*st-1,o ze v.h[st]=p.a[v.l];v.t[st]=p.a[v.r];zJ=v.l;j<=v.r zM{zq p.a Zd;v.c+=z2 d)*o*Zb p;o+=Zb o zG j>v.l){qd e=E[p.a[Z1]]Zc;v.g+=d*e.g;v.e+=d*e.e zu}}zU d;zI<=m zN ZD v=b Za zG v.hf)Y;d Yt(i)zK qM ze qM<2 zd qM)za qE ze qE<2 zd qE zv h=b[ZP].t[qM],t=b[Yx].h[qE]ZV e=E ZF[v.h[1]]+E[v.t[1]]Zh-E ZF[v.h Zl]-E[v.t Zl]Zh;v.qg[qM+2*qE]=v.g+e.g;v.qe[qM+2*qE]=v.e+e.e zu z.an=d.qt zn z.k zR as,z.an)zK cn ze cn<(z.an>as?2:1)zd cn){zU cy=d zG I(cy zo)>as){qd cq Zs(I zy Z ZD v=b Za;J x YH I du=cn?-1:1 Z0 4 zM x zj x,du*(v.qg Zd-J(zk 1,bY[cn]->g))*(bt*v.c+zz v.qe Zd)zA F x;};sort(cy zw cy zT[&](ZN){J a=cq(x),b=cq(y);F a!=b?a>b:x<y;});cy.resize(as zm
I k=cy zo,bO Ze{};fill(bO,bO+m+2,cn)Zw c=bY[cn]->c;I g=bY[cn]->g,e=bY[cn]->e;qr iv zC g3 ze qh eA=X;I wc zC we ze ll i5=0 zd z.gc ZV jO Zs(qr qx){ab p=*bY[cn]Z0 k zM zb qx>>j&1){ZD v=b[cy Zd];copy(bY[1-cn]->a+v.l,bY[1-cn]->a+v.r Zo p.a+v.l zm p.qH zn F p;};for(qr j ze j<(1u<<k)zM{zL(j&1023)Yv>=qn){z.gX zp qm;}zb j zv t=zi j);iv^=1u<<t;I i=cy Zh;ZD v=b Za;I f=bO[ZP]+2*bO[Yx],du=1-2*bO Za;c+=du*v.c;g+=du*v.qg[f];e+=du*v.qe[f];bO Za^=1;}++z.d5 zG c>B)Y zd z.fz;J v=((ZY(J(zk g,1))))-c*bt-zz e z6 v>z.v zV){z.v=v;g3=iv;eA ZE i5=c;wc=g;we=e YT eA){ab q=jO(g3 z6 q.c!=i5||q.g!=wc||q.e!=we||q.c>B||!fv(q)){++cW;jf fn;fn.ad=A;fn.v=A.qb zn F fn;}z.ad=q;z.g2=2;}zb z.gX zX}F z;}}


#ifndef SHELF_MODE
#define SHELF_MODE 2
#endif
qc dG{qk ha{ab w;I ic ze};ha t[6];I nt zC qI=-1,tick zC cp=SHELF_MODE;ab bz ZU bS=X;I dT zC e7 zC eE zC dE zC a3 zC dO zC eC zC bh zC gg zC dv ze J fW ze Zu af YN io(Z2 zx b zv d ze zI<=n ZR)d+=ZQ Za!=b.a Za;F d;}qv de(zx p){zb p.g<=0||p.c>B)F;I dk=-1,cU=N ZX ZA nt ZR zv dd=io(t Za.w,p z6 dd<cU){cU=dd;dk=i YT dk>=0&&cU<=3 zO p zs>t[dk].w zs+1e-13){t[dk]={p,tick};qI=dk;}F;}I ix=nt<6?nt++:0 zG nt==6&&ix==0){zI<6 ZR)zb t Za.ic<t[ix].ic)ix Yr}t[ix]={p,tick};qI=ix zd e7;}qv eT(zx qD,J qn,J gn){++tick YB cp||nt==0||qI<0||tick%3!=1||fW>=.027||zh+.004>qn)F;J qp=zh;I hU=qI Zj cp!=1&&nt>1){I ee=ZB ZA nt ZR zv fj zC d ze qh qJ=X;z4<=n YI){qh a=t Za.w.a Zd!=qD.a Zd;fj+=a&&!qJ;d+=a;qJ=a;}zL d)Y;I key=2000*zf fj,10)-abs(d-28 z6 key>ee){ee=key;hU=i zu}zx eh=t[hU].w;I b7=io(qD,eh)zd dT;af+=b7;dO+=hU!=qI;zL b7){fW YJ F;}++a3;dE+=eh zs<qD zs-1e-13;J aZ zR qn-.002,qp+zf.0023,.027-fW Zr aZ<zh+.0002){fW YJ F;}qd r=aB::hr(qD,eh,12,X,aZ);zx w=r.ad Zj w.g>0&&w zs>zk qD zs,eh zs)+1e-13){++eC;bh+=w zs>gn+1e-13;ab v=w;v.qH Zi v.c==w.c&&v.g==w.g&&v.e==w.e&&v.c<=B&&aB::fv(v)){++eE YB bS||v zs>bz zs+1e-13){bz=v;bS ZE}}qy++gg;}fW YJ}zx cf(zx jX){F cp!=3&&bS&&bz zs>jX zs+1e-13?(dv++,bz):jX;}}

qc bn{qk hX{ab g0;J qb=-1.e100,dw YN gQ zC dT zC gU ze};qZ hX bp ZU bR(Z2 zx b){F memcmp(ZQ Zo b.a Zo n*qF(I))==0;}qv qL(){bp=hX{};}qh ip(Zu bP,J fG,J bB){F!(bP&31)&&fG<.91&&bp.gQ<I(18+166*fG)&&bp.dw<.075*(.13+.87*fG)Yv+.0035<bB;}qh f7(zx qD,zx bL,zx eL,J bB zv en=++bp.gQ;dG::eT(qD,bB,bp.qb);Z ab*d=en&1?&bL:&eL zG bR(qD,*d))d=en&1?&eL:&bL zG bR(qD,*d)zg J st=zh,cP zR bB-.002,st+zf.0045,.075-bp.dw Zr st+.0003>=cP zg qd s=aB::hr(qD,*d,12,qo,cP)ZV t=aB::hr(qD,*d,12,X,cP);zx w=t.ad zs>s.ad zs zV?t.ad:s.ad ZU cv=X zG w.c<=B&&!bR(w,*d)&&w zs>qD zs zV){++bp.dT;dG::de(w)Zj w zs>bp.qb zV){ab q=w;q.qH Zi q.c==w.c&&q.g==w.g&&q.e==w.e&&q.c<=B&&aB::fv(q)){bp.g0=q;bp.qb=q zs zd bp.gU;cv=qo zu}bp.dw+=zh-st;F cv;}zx cf(zx qD){F bp.gU&&(qD.c>B||bp.qb>qD zs zV)?bp.g0:qD;}}

#ifndef VAULT_ARM
#define VAULT_ARM 2
#endif
qv f6(zD zb zh>=qn)F;Yl iz zn b9::init zn ZA 4096 zN cL Za=-log(-log((i+.5)/4096. zA cL[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm J qp=zh,dI=iy Yu;Yw)aL[zr Za]=W[zr Za][zr[Yx]];I cc zC b6 ze ll fx zC jM zC iV zC gv zC aH ze J bf=qp Z9(qo){zb(dK&15)==0||aA-aH>=250000){bf=zh;aH=aA;}zb bf>=qn)F;J ah=Yh qZ qh g1=X;zL g1&&ah>.38&&n>=39&&qn-bf>.27){g1 ZE ab q Zj eB::eT(q,ad,0,zf qn-.084,bf+.164))&&q zs>ai zV){qq=q;qU zn qL zn zF zc j)aL[zr Zd]=W[zr Zd][zr[j+1]];}Yq)F;ah=Yh}qZ qh fF=X;zL fF&&ah>.60&&n>=31&&qn-bf>.29){fF ZE ab q ZU got=cb::eT(q,ad,zf qn-.14,bf+.107 zA
#ifndef SEAM_BLOCKS_KEEP
zb got&&q zs>ai zV){qq=q;qU()zd cb::iX;qL zn ZK zc k)aL[zr Zg]=W[zr Zg][zr[k+1]];}
#endif
Yq)F;ah=Yh}dF::f5(ah z6 dF::bw&&ah>=dF::jx){ab current=qq;J a7=ai;h7::eT(qn);dF::final(qn);qq=ai>a7+1e-12?ad:current;qL zn Yw)aL[zr Za]=W[zr Za][zr[Yx]];dF::bw ze Yq)F;ah=(bf-qp)/(qn-qp zm e6 r{};r.ae=aT(n z3;I jL=(eI&2)?aT(gD):3 Z0 jL zd j zv d=aT(n z3 ZV w=[](I k){F W[zr Zg][zr[k+1]];}zG w(d)<w(r.ae))r.ae=d;}++dK;I lo=n,hi YN ci=(eI&2)?jo+aT(im):4+aT(14);cQ aY[64];zZ hY dJ;copy_n(zZ iM,2,zZ bx)ZV cZ Zs(I e){zq zr[e],y=zr[e+1];I*p=&W Zc Zf;dJ.dj(*p,-zZ S*(1+zZ bf)zm;J T=(eI&1)?dI:aa*(iy*(1.-ah)+.006*ah);ab eL,hx=qq;J hw=qq zs,hC=ai;J el YH I aP ze au::f0 ag{};YQ h4 wait{},cv{}ZU bJ=X,ed=X,jW=X,ez=X,contains=X ZU db=X,bE=X zK k ze k<ci Ya){r.beta=(k+1==ci)?0.:i6+fU()*(i4-i6);r.eV=aa*ju*(1.-jE*ah)*fU zn r.eg=Yp g*bt;zZ bf=k;r.c6(wait,k+2<ci,k);r.scan Zi k&&bv&&aY[YX].b==aY[YX].c&&zZ bx Zl&&aT(100)<dZ){qd p=&aY[YX]Zj bv>1){bA<1>(r,p);bA<-1>(r,p ZS zb Z4 1)bA<1>(r,p);qy bA<-1>(r,p Yi aT(100)<eN&&((Z4 1)?bA<1>(r):bA<-1>(r)))++eH zG k)ia::jB(r.ae,r.ap)Zj ag.cA){qV qc au zd gl;J cV=ag.aD+zk 0.,r.ap)ZU back=cV+dR Yu<ag.hc+ia::ii(ag.bu z6 cp==2)back=back&&k<=2 Zj cp==3)back=back&&ah>.42 zG back){++gu;ag.reverse(dJ);wait=cv;bJ=jW;ed=ez;--k;db ZE r.qR=ag.other;r.qs=ag.bu;r.ap=ag.hc;r.qQ=-1.e100 zd ag.qj;}ag.cA=X;}zb r.ap<-1e10 zX J qC=Yp qb zn I gm=dJ.used;zZ bf=k;cv=wait;jW=bJ;ez=ed;bJ|=ed;cQ q=r.qR;aY Zg=q;q.ho zn
cZ(YW);cZ(q.b);cZ(q.d z6 q.b!=q.c)cZ(q.c);lo zR lo,YW);hi zj hi,q.d);q.apply()zd ew ZV c9 Zs(I i zv&w=W[zr Za][zr[Yx]];dJ.dV(w);aL[zr Za]=w;};c9(YW);c9(q.d);c9(YW+q.d-q.c z6 q.b!=q.c)c9(YW+q.d-q.b);qU zn r.ae=r.qs Zj(YQ cp&1)&&k+1<ci)ed=wait.apply(q,r.ae);J val=Yp qb zn b9::sample(r.ae,val)Zj val>el){eL=qq;el=val;aP=k ZX bE=db;contains=bJ zG db)++au::eA;}zb au::cp&&ag.qj<au::gi&&r.ap-r.qQ<au::hG Yu&&k+1<ci){J aD=(val-qC)*ar zG aD<r.qQ-au::gE Yu){ag.a8=q;ag.other=r.bo;ag.qW=gm;ag.aD=aD;ag.bu=r.aE;ag.hc=r.qQ-au::iu*r.eV*3.;ag.cA=qo YT(ew&63)==0||aA-aH>=250000){bf=zh;aH=aA zG bf>=qn zX}zb eI&4){J dr=(val-hw)*ar-zf 0,W[zr[r.ae]][zr[r.ae+1]])Zj(YQ cp&4)&&k+1<ci)dr+=wait.hB Zi dr<-(jk Yu+eF*T)&&!ag.cA)qm zu qh dB=VAULT_ARM&&aP&&bn::ip(dK,ah,qn);qZ ab bm zG dB)bm=qq;dJ.i3 Zi b9::qj)b9::cY(b9::qj>=ci)zd b6 Zj aP&&el>hw+T/ar*hv[Z4 65535]){qq=eL zG el!=hw){++cc;jM+=aP;}qy++gv Zj ai>hC){++fx zG contains)++YQ gt zG bE)++au::eJ zu qy{++iV;qq=hx;}zb(eI&1)&&b6>=gb){J target=jt*pow(1.-ah,ga)+eU;dI=qX(dI*exp(ev*(target-J(cc)/b6)),.004 Yu,jK Yu);cc=b6 ze}zb(eI&8)&&qq zs<ai-24.*T/ar){qq=ad;lo ze hi=n;}zb hi>lo zO(hi-lo)*12>n)qL zn qy bG(lo Zo hi)Yj lo;i<=hi ZC)aL[zr Za]=W[zr Za][zr[Yx]];}b9::sync Zi dB)bn::f7(ad,bm,eL,qn zm}qc jb{qV qc dF;I cH Ze,ef Ze,et Ze,first Ze Ze,ht[g6*8]Zw c4 Ze,dU,av,ff,i2;bM by Ze;qk h9{ll qb;U qP;I aS,k;}af[g6*2];I hl(I t,Z bM&ao zv d=t ZB
for(;;zv b=first Zh Ym,cz ze ZA 8 ZC)cz+=__builtin_popcountll(ao.a Za&by Zn.a Za);I qj=t-1-(b-et Zn)+cz zG qj==et Zn)F b zG qj<0||qj>=d)F 0;d=qj zu qh bk(J qn,I as,qh ax,ll be){++dU;aW*an=GA,*qs=GB;aW&bH=an Zl;bH z1 I qB Ze,l Ze,o Ze,p Ze,freq Ze z1 z5 cH Za Yr o Za=ax?V Za.p:V Za.o;p Za=ax?V Za.o:V Za.p;}sort(cH Zo cH+n Zo[&](ZN){I z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});zE zc zy cnt Za ze bi Za z1 qK Za z1 by Za z1}U bl zC cw=479811351 Zw dE=d6;op Zl ze Z3 cH Za;qB Zc Yr ef Za=ax?YD Zb l:Zb r;l Za=ax?YD Zb r:Zb l;++freq[ef Za];qK[l Za]zS i);by[ef Za]zS i z6!(i&31))bH.aV[i/32]=bl;op Za=(U(p Zc)<<32)+o Zc;dE+=z2 I(bl))*p Zc;bl+=op Za;cw^=cw<<13;cw^=cw>>7;cw^=cw<<17;bZ Za=cw;bH YR zS i);bH.qP^=bZ Za;}Z3 cH Za;c4 Za ze z4<i zd j YA cH Zd zG ef Za<=l Zd||(ax?cd Zc Zf:aI Zc Zf))c4 Za+=o Zc*p Zf-o Zf*p Zc;}dE+=c4 Za;Z ZD qJ=ax?Zb suc:Zb aV Zj qJ zY)bH.aM zS i)YU qJ){I j=qB Zf YB bi Za.bS(j)){bi Za zS j);gy Zd[cnt Zd++]=i zu freq Za+=freq[ZP];et Za=i-freq Za Z0 8 zM{qK Za.a Zd|=qK[ZP].a Zd;by Za.a Zd|=by[ZP].a Zd YT dE>be zg za t=n;t;--t)za d ze d zc d)first Zh Ym=et Zh<=d?t:first[t+1]Ym;Zy);table Zd Zg=table Zd[k&(YX)]+(i<=n?op Za:0 zm I qj=1,sz=8 Z9(sz<8*as)sz*=2;aG Zl.dc=dE zK zW zO zP I eZ ze ll dD=be;qY(ht,0,sz*qF(I zA qd gR Zs(){++i2;qG(af,af+as,af+eZ,[](Z h9&a,Z h9&b){F a.qb==b.qb?a.qP<b.qP:a.qb<b.qb;});dD=af[as].qb;eZ=as;qY(ht,0,sz*qF(I zA
zF<eZ zd j zv u=af Zd.qP&(sz-1)Z9(ht Zk)u=(u z3&(sz-1);ht Zk=j+1 zu zK g ze g<qj zd g){zL(g&63)&&zP ZD z=an[g];I b=hl(t,z YR)zd av;ZA 8 zN U qx=z.aM.a Za&qK Zh.a Za&by Zn.a Za Z9(qx zv k=i YL(qx);qx&=qx-1 zd ff;U a=qC(z,k)Zw a3=z2 I(op Zg))*I(a>>32)-z2 I(a))*I(op Zg>>32)-c4 Zg Zw v=aG[g].dc+a3 zG v>dD)Y;U qP=z.qP^bZ Zg;I u=qP&(sz-1)Z9(ht Zk){ZD a7=af[ht Zk-1]zG a7.qP==qP){bM x=z YR,y=an[a7.aS]YR;x.hn(k);y.hn(a7.k);zL memcmp(&x,&y,qF x)zX}u=(u z3&(sz-1 zm zL ht Zk){ht Zk=++eZ;af[eZ-1]={v,qP,g,k};}Yk v<af[ht Zk-1].qb)af[ht Zk-1]={v,qP,g,k}zG eZ==as*2)gR(zm}}zL eZ zg zb eZ>as)gR zn qj=eZ Z0 eZ zM{qd u=af Zd;I k=u.k;cK Zh Zd=(u.aS<<9)|k;aG Zd.dc=u.qb;ZD y=qs Zd;y=an[u.aS];y.qP=u.qP;y YR.hn(k);y.aM.hn(k)zK d ze d<cnt Zg zd d){I v=gy Zg Ym YB y YR.aR(bi[v]))y.aM zS v zm za d=(k>>5)ZX d<=n/32 zd d)y.aV Ym-=op Zg;}swap(an,qs zm ab q=qq Yj n,h ze i;--i zv z=cK Za ZF;YW[ax?YD i:i]=cH[z&511];h=z>>9;}q.qH Zi q.c!=aG Zl.dc||q.c>be zg qh aN Ze z1 Z3 YW Za YB x||x>n||aN Zc||Zb l>i||Zb r<i zg ZG:Zb aV)zL aN Zf zg aN Zc ZE}qq=q;qU zn zB}qv find(zD za as:{128,1024,4096})za r ze r<2 zd r){zb aj||zh>=qn)F;bk(qn,as,r,as==128?al.c:B zm}}qc je{qV qc dF ZU iG(YG p,I*qC,I*bX,J qn,ab&res){qz I Q=11;I n0=p zo,q zC l[Q]Yf a[Q]Ze,o[Q]Ze Yf cD Ze Yf az Ze Yf dm Ze[Q]z1 U bU[Q],hA zp{qV qc eX;zI<=n0 ZR){aX Za=hQ Za=bQ Za ze zJ=i ZX j<=n0 YI)zb aI[Yd[p[ZP]]][Yd[p[Z1]]])target Za[bQ Za++]=j;}
za i=n0;i;--i)++aH,cR(i);zI<=n0 ZR)zb aX Za)hQ[aX Za]Yr zI<=n0 ZR)zL aX Za zO q==Q zg zJ Yr j;j=hQ Zd YA Yd[p[Z1]];o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu I first Ze Yf dE Ze,qN Ze zK k ze k<n0;k++){zb k)cD Zg=cD[YX]+(p Zg!=p[YX]z3 zG k&&cD Zg!=cD[YX])first[cD Zg]=k;az[cD Zg]=k;zq Yd[p Zg];dE Zc ze qN Zc=n0 ZB ql(dE Zc<n0&&!ce[dE Zc].bS(x))dE Zc++Z9(qN Zc>=0&&!ce[qN Zc].bS(x))qN Zc--;}zb q<2 Yo m=cD[n0-1],D zC i8[Q][Q];ZA q ZR){bU Za=hA zG hA>(~U(0))/(l Za z3 zg hA*=l Za ZX zF<i YI)i8 Za Zd=D,D+=(l Za z3*(l Zd z3 Zz k:p)ZG ze y<l Za;y++)zb cd[Yd Zg][a Za Zf])dm[Yd Zg]Za=y ZX}Z ll fY=ZW 60 Zj z2 D)*(m z3>1300000||m>12||z2 n0 z3*D>4500000 Yo qW[Q],qS ze ZA q ZR)qW Za=qS,qS+=l Za ZX ZM ll>d((m z3*D),f((m z3*D),am(m*qS*q),mu(am zo)Zw hI Ze z1 qd c5 Zs(I b,Yn s,I j){F((b*qS+qW Za+s)*q+j zm ZV dy Zs(I k,Yn s,I j,I t YA a Za[s];ZD x=V Zf ZU fail=dm Zf Zd>t||zk{s+t,dE Zf,first[cD Zg]})>zf{s+t+n0-l Za-l Zd,qN Zf,k});F 4000000000LL*fail+z2 o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+z2 bX Zg)*x.o;}zK b ze b<m;b++){I v=az Zn;I gp=bX[v]-bX[v+1],go=qC[v+1]-qC[v];ZA q ZR){ll x Zq z zp z<=l Za;z++){ZD u=V[a Za[z-1]];x+=z2 gp)*u.o-z2 go)*u.p Z0 q YI)zb i!=j)am[c5(b,i,z,j)]=-x zu}I bw=m?20:0 Zz it ze it<=bw;it++){fill(d zw d zT fY);fill(f zw f zT fY);fill(mu zw mu zT fY);zI<q ZR)zF<i YI zv w=l Zd Zo h=i8 Za Zd;d[h+D*m+l Za*w+l Zd]=f ZF ze
za b=m;b ZZ b--)za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zv r=h+D*b+s*w+t,k=az Zn Zw&v=d[r]Zj b<m)v=d[r+D]+am[c5(b Yg)]+am[c5(b,j,t,i)]zG s<l Za)v zR v,d[r+w]+dy(k Yg,t Zr t<l Zd)v zR v,d[r+1]+dy(k,j,t,i,s)Yi it<bw)za b ze b<m;b++)ZJ<=l Za;s++)za t ze t<=l Zd;t++){I r=h+D*b+s*w+t,k=az Zn,u=c5(b Yg),v=c5(b,j,t,i z6 s<l Za)f[r+w]zR f[r+w],f[r]+dy(k Yg,t Zr t<l Zd)f[r+1]zR f[r+1],f[r]+dy(k,j,t,i,s zA ll z=f[r]+am Zk+am[v];f[r+D]zR f[r+D],z);z+=d[r+D]-d ZF;mu Zk zR mu Zk,z);mu[v]zR mu[v],z Yi zP}za b=m ZB b ZZ b--zv dP=az Zn ZX ZM ll>u(qS),cG((q z3*(dP z3,fY),hH(cG);ZA q ZR)ZJ<=l Za;s++){zF<q YI)zb j!=i)u[qW Za+s]-=am[c5(b Yg)];}I W=dP ZX cG Zl=hH[q*W]Zq k ze k<q;k++)ZG ze y<=dP;y++zv a=k*W+y,z=(q-k)*W+y zG cG Ye!=fY)ZJ<=zf l Zg,dP-y);s++)cG[a+W+s]zR cG[a+W+s],cG Ye+u[qW Zg+s]z6 hH Z6!=fY)ZJ<=zf l[q-1-k],dP-y);s++)hH[z-W+s]zR hH[z-W+s],hH Z6+u[qW[q-1-k]+s]zm hI Zn=hI[b+1]+cG[q*W+dP]zG it==bw)Y;ZA q ZR)ZJ<=l Za;s++){ll h=fY Zz v ze v+s<=dP;v++)zb cG[i*W+v]!=fY&&hH[(i z3*W+dP-s-v]!=fY)h zR h,cG[i*W+v]+hH[(i z3*W+dP-s-v]z6 h==fY)Y Zw hN=h+u[qW Za+s]-cG[q*W+dP]Z0 q YI)zb i!=j)hN+=mu[c5(b Yg)]Z0 q YI)zb i!=j){I k=c5(b Yg)Zw z=(hN/q-mu Zg)/(m z3;am Zg+=z zG abs(am Zg)>(ZW 45)zg}}}}ZM ll>().swap(f);ZM ll>().swap(d);ZM ll>jh((n0 z3*D);zI<q ZR)zF<i YI){I w=l Zd Zo h=i8 Za Zd zK k=n0 ZB k ZZ k--zv b=cD Zg,jw=az Zn==k&&b<m;
za s=l Za;s ZZ s--)za t=l Zd;t ZZ t--zv r=h+D*k+s*w+t ZV get Zs(ZN){F jh[D*(k z3+h+x*w+y]+(jw?am[c5(b,i,x,j)]+am[c5(b,j,y,i)]:0LL zm Zw z=get(s,t)Zj k==s+t+n0-l Za-l Zd)z+=4000000000000LL Zj s<l Za&&ce Zg.bS(a Za[s])&&dm[a Za[s]]Zd<=t)z zR z,get(s Zo t)+dy(k Yg,t Zr t<l Zd&&ce Zg.bS(a Zd Zh)&&dm[a Zd Zh]Za<=s)z zR z,get(s,t z3+dy(k,j,t,i,s zA jh[r]=z YT zP}qk b2{ll aD;U key;I qI,aS;};ZM b2>b4={{0,0,0,-1}};I ht zR n0+2,19);zU index(ZO ht);ZM pair<ll,I>>c0={{0,0}};I eZ ze ql(!c0 zY){pop_heap(c0 zw c0.qn(zA qd[f,g]=c0.back zn c0.pop_back Zi b4[g].qI<0)Y;b4[g].qI=~b4[g].qI YB(++eZ&255)&&zP b2 qq=b4[g];I x[Q],k zC fB ze ZA q ZR)x Za=Yp key/bU Za%(l Za z3,k+=x Za,fB+=o Za[x Za]zG k==n0){res=al Z9(k)res.a[p[--k]]=~b4[g].qI,g=b4[g].aS;zB}ZA q ZR)zb x Za<l Za){I y=a Za[x Za]YB ce Zg.bS(y))Y ZU ok ZE zF<q YI)zb x Zd<dm Zf Zd)ok=X;zL ok)Y;U key=Yp key+bU Za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z9(index ZF&&b4[index ZF].key!=key)h=(h z3&((ZO ht)-1)Zw eY=Yp aD+z2 fB+qC Zg)*V Zf.p+z2 bX Zg)*V Zf.o YB index ZF zO b4 zo>=200000){F X;}index ZF=b4.qt zn b4 Yt({ZW 60,key,0,0}zm I id=index ZF;ZD u=b4[id]zG u.qI<0||u.aD<=eY)Y;u={eY,key,y,g};I z0=k+1==n0?m:cD[k+1],h0=D*(k z3 Zw iA=eY*(q-1)+hI[z0]zd x Za Zz z zp z<q;z++)zF<z YI)iA+=jh[h0+i8 Z6 Zd+x Z6*(l Zd z3+x Zd];--x Za Zj c0 zo>=450000 zg c0 Zt(-iA,id);push_heap(c0 zw c0.qn()zm}F X;}ll av,ff;I iE,gd ZU jy(YG p,J qn zv m=p.qt Zi m<=1)zB
I qB Ze,qC Ze,bX Ze,lo Ze,hi Ze;bM all;YO)qB[Yd Za]=i Zz i:p)all zS Yd Za);U qP zC random=37499816439ULL Z0 m zM{zq Yd[p Zd],l=Zb l,r=Zb r;bi Zc z1 ZG:Zb aV)zb YF(y))bi Zc zS y);qy l zj l,qB Zf z3 Zz y:Zb suc)zL YF(y))r zR r,qB Zf-1);lo Zc=l;hi Zc=r zK t ze t<m zd t)zb l<=p Zh&&p Zh<=r)ce Zh zS x)Ys<<13 Ys>>7 Ys<<17;bZ Zc=random;qP^=random;}I o zC w ze YO)zL YF(Yd Za))w+=V[Yd Za].p Yj 1,t ze i zc zy zq Yd Za Zj YF(x)){qC Zh=o;bX[t++]=w;}qy o+=Zb o,w-=Zb p;}ab q zG iG(p,qC,bX,qn,q))goto gr;{bM jT Ze={}zK z:p YA Yd Z6 zK h:p){zq Yd ZF Zj y==x||hi Zc>hi Zf||cd Zc Zf||cd Zf Zc)Y ZU ok=qo Zz a:V Zf.suc)zb YF(a)&&!aI Zc Ye&&lo Ye<=hi Zc){ok=X;qm;}zL ok)Y;I a=V Zf.o-Zb o,b=Zb p-V Zf.p Zw d=z2 V Zf.o)*Zb p-z2 Zb o)*V Zf.p zG a<0||b<0 zO d<=0||m>96)Y Zz t zp t<=n&&d>=0 zd t)zb t!=x&&t!=y zv hg=YF(t)?lo Zh:qB Zh,b8=YF(t)?hi Zh:qB Zh Zj b8>zk lo Zc,lo Zf)&&hg<hi Zc)d+=zf 0LL,z2 a)*V Zh.p+z2 b)*V Zh.o zm}zb d>0||(d==0&&x<y))jT Zf zS x Yi zP}qk gG{bM ao;U h;I bs Zw val;};ZM gG>a,b;ZM qr>trace;qZ I ex[ZO 17];I qp Ze;a.assign(1,gG{all,qP,0,0});trace Zx za t ze t<m zd t){qp Zh=trace.qt Zi qp Zh>12000000 zg qY(ex,0,qF ex);b Zx zF<(I)a zo zM{zL(++av&63)&&zP ZD u=a Zd;bM aM Zz z ze z<8 zd z){U f=u YR.a Z6&ce Zh.a Z6 Z9(f YA z YL(f);f&=f ZB zL u YR.aR(bi Zf))aM zS y zm}za z ze z<8 zd z){U f=aM.a Z6 Z9(f){
I y=z YL(f);f&=f-1 zG aM.aR(jT Zf))Y zd ff Zw qb=u.val+z2 u.bs+qC Zh)*V Zf.p+z2 bX Zh)*V Zf.o;bM ao=u YR;ao.hn(y);U h=u.h^bZ Zf;I id=h&131071 Z9(ex[id]){ZD v=b[ex[id]-1]zG h==v.h&&!memcmp(&v YR,&ao,qF ao)zX id=(id z3&131071;}zL ex[id]zO b zo==65536 zg b Yt({ao,h,u.bs+V Zf.o,ZW 61});ex[id]=b.qt zn trace Yt(0 zm I k=ex[id]-1 zG qb<b Zg.val)b Zg.val=qb,trace[qp Zh+k]=(j<<9)|y zu}zb b zY zg a.swap(b zm q=al Zz i=m-1,k ze i ZZ--zy qr h=trace[qp Za+k];YW[p Za]=h&511;k=h>>9 zu gr:q.qH zn I aN Ze z1 Z3 YW Za zG x<1||x>n||aN Zc||Zb l>i||Zb r<i zg ZG:Zb aV)zL aN Zf zg aN Zc zp}zb q.c<al.c){qq=q;qU(zm zB}qv eT(zD ZM ZM I>>bg(1);YO)bg Zl Yt(i)Z9(!bg zY Yv<qn){qd p=qR(bg.back(zA bg.pop_back zn I m=p zo,a zC b zC ad ze ZA m ZC zv lo=n,hi ze zJ Yr j<m zM{ZD v=V[Yd[p Zd]];lo zR lo,v.l);hi zj hi,v.r)Zj i&&lo<=p[ZP])qm zG j+1<m&&hi>=p[j+1])Y;I d zR j+1-i,m-Z1+i z6 d>ad)ad=d,a=i,b=j+1 YT ad){bg Zt(p.qw()+a,p.qw()+b);p.erase(p.qw()+a,p.qw()+b);bg Yt(qR(p)ZS{++iE Z0 m zM ce Zd z1 gd+=jy(p,qn zm}}}qc jg{I cX ze qh a3(ZN){F Zb r<V Zf.l||(aI Zc&cd Zf).any(zm qv eT(){zQ){cX+=erase_if(Zb suc,[&](I y){F a3(x,y zm);erase_if(Zb aV,[&](I y){F a3(y,x zm zm}}qc SP{qk aK{I O,P;zU v;};I jC,jH,fN,hz ZU qC(Z aK&a,Z aK&b){F z2 a.P)*b.O>z2 b.P)*a.O;}ZM ZM I>>cg(Zv ao,qh hk){ZM ZM I>>z Z9(ao.any()){size_t x=ao._Find_first zn ao.qL(x);z Zt(1,x);ZD v=z.back zn for(size_t i ze i<v zo zN
I u=v Za ZV qx=cd Zk|aI Zk;qx=(hk?qx:~qx)&ao;ao^=qx;for(size_t y=qx._Find_first zn y<N;y=qx._Find_next(y))v Yt(y);}}F z;}

qh iK(YG v,ZM aK>&out,zD I n=v.qt Zi n>14 Yo aQ=ZO n;zU O(aQ),P(aQ),hR(aQ),hU(aQ);ZM ll>val(aQ);I qx Ze z1 ZA n ZC)zF<n zM zb cd[v Za][v Zd])qx Za|=ZO j Zz m zp m<aQ zd m YS zi m),r=m^(ZO j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hR[m]=hR[r]|qx Zd;}za fS=aQ ZB fS;){zb zP I aJ Zq m=fS;m;m=(m-1)&fS)zL(hR[m]&fS&~m)){zL aJ||z2 P[m])*O[aJ]>z2 P[aJ])*O[m]||(z2 P[m])*O[aJ]==z2 P[aJ])*O[m]&&zt(qr)m)<zt(qr)aJ)))aJ=m;}zL aJ zg za m zp m<=aJ zd m)zb(m&~aJ)==0){ll w=ZW 62;I bK=-1 Zz x=m;x;x&=x-1 YS zi x z6 qx Zd&m)Y;I q=m^(ZO j)Zw z=val[q]+z2 V[v Zd].o)*P[q]zG z<w){w=z;bK=j zu val[m]=w;hU[m]=bK;}aK a{O[aJ],P[aJ],{}}Zz m=aJ;m;YS hU[m]zG j<0 zg a.v Yt(v Zd);m^=ZO j;}ZH qf(qR(a zA fS^=aJ;}++hz;zB}qh bk(YG eK,ZM aK>&out,zD zb zP++fN zG eK zo==1){zq eK Zl;ZH qf({Zb o,Zb p,{x}});zB}Zv qx zK x:eK)qx zS x)ZV z=cg(qx,qo)ZU cr=z zo>1;zL cr){z=cg(qx,X z6 z zo==1)F iK(eK,out,qn);sort(z zw z zT[](YG a,YG b){F aI[a.front()][b.front()];})zd jH;}qy++jC;for(Z ZD v:z){ZM aK>p YB bk(v,p,qn)zg for(ZD j:p){ZH qf(qR(j zA ql(!cr&&out zo>=2&&qC(ZH back(),out[out zo-2])){aK b=qR(ZH back(zA ZH pop_back zn ZD a=ZH back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zT b.v zw b.v.qn(zA}}}zb cr)stable_sort(out zw out zT qC);zB}

I eO zC eQ zC dX zC eP ze J fM ze qh dY(ab&q,zD++eO;J t0=zh;I qB Ze,cnt Ze,rem Ze z1 ab t{};zI<=n ZR YA YW Za zG y<1||y>n zg qB Zf Yr}za x zp x<=n;x++){cnt Zc=I(Zb aV zo)zd rem[Zb r];}za t0 zp t0<=n;t0++){zb(t0&31)==1&&zP I L=t0,b ze ql(L<n&&(b+=rem[L])<L-t0 z3++L;I bK ze z4<=n YI)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bK||qB Zd<qB[bK]))bK=j;zL bK zg t.a[t0]=bK;cnt[bK]=ZB--rem[V[bK].r]YU V[bK].suc)--cnt Zf;}I at Ze z1 YO YA t.a Za zG at Zf||i<V Zf.l||i>V Zf.r zg za v:V Zf.aV)zL at[v]zg at Zf Yr}t.qH()zd eQ;fM+=zh-t0;eP+=equal(t.a Zo t.a+n Zo YW z3 zG t.c>B zg++dX;q=t;zB}

qh jA(ab&q,zD zU z(n);iota(z zw z zT 1);ZM aK>cS;zL bk(z,cS,qn)Yo p zC at Ze z1 for(Z ZD b:cS)za x:b.v){at Zc=++p;YW[p]=x;}zb p!=n zg zQ zO at Zc<Zb l||at Zc>Zb r)F dY(q,qn)YU Zb suc)zb at Zc>=at Zf zg}q.qH zn zB}qv d4(zO n<20)F;ab z zG jA(z,zh+.028)&&z.c<=B){qq=z;qU(zm}}

I main(){read zn al.c=ZW 62;construct(0. z6 n>1){ZA 65536 ZC)hv Za=log((i+.5)/65536.);ZA 8&&(!aj||i<2)ZC)construct(fU()*.25 z6!aj)SP::d4 zn zL aj){d7::f9 zn construct(0.,qo);zL aj){qq=al;gW(bW*.8 zm zL aj)h3::aC(bW*.81 z6!aj)je::eT(bW*.26);zL aj)jb::find(bW*.68 zm qq=al;qL zn zL aj)e8(zh,bW,qo)Zj aj Yv+.002<bW){jg::eT zn Yl iC(Q+n*85000.);J fr=.09;fy zn J bf=zh;e8(bf,bf+(bW-bf)*fr,X);f6(bW zm}zx res=aj?(VAULT_ARM==2?dG::cf(bn::cf(ad)):ad):al;

YO)printf("%d%c",res.a Za," \n"[i==n]zm
