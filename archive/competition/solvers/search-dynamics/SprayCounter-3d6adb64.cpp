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
#define Zi ;zb
#define Zj zn zb
#define Zk [u]
#define Zl [0]
#define Zm *(pp[b]-pp[a])-zV po[b]-po[a]
#define Zn [b]
#define Zo zf za
#define Zp +1,
#define Zq out.
#define Zr qa qd&
#define Zs qa am&
#define Zt =read zn
#define Zu ;za
#define Zv .qi()
#define Zw za k zf k
#define Zx bitset<N>
#define Zy ;ll
#define Zz .clear zn
#define ZA (aS-qr)/(qm-qr);
#define ZB zD<=n/8 zI za k zo k<256 ze k zt i=j*8+zk k
#define ZC qd&
#define ZD =[&]
#define ZE 1<<
#define ZF zV po
#define ZG aS=zi zE aS>=qm
#define ZH zB<
#define ZI -1;
#define ZJ zx zb
#define ZK zm qx
#define ZL =qo;
#define ZM <-zU S/2
#define ZN .suc
#define ZO za s zf s
#define ZP zY zc j
#define ZQ zE!
#define ZR i-1
#define ZS [h]
#define ZT za y
#define ZU qb<
#define ZV 1LL<<
#define ZW .emplace_back
#define ZX +1;
#define ZY qa zP&
#define ZZ qa J
#define Z0 a.a
#define Z1 >=0;
#define Z2 [z]
#define Z3 ze k
#define Z4 j-1
#define Z5 d6()&
#define Z6 J x,J y
#define Z7 D>0?
#define Z8 ;qj
#define Z9 ;i++
#define Ya make_unique<array<array<iQ,2>,N
#define Yb ;qd
#define Yc ;--
#define Yd u.b=u.
#define Ye qn.
#define Yf al.a
#define Yg aB zM aB,
#define Yh [a]
#define Yi ={},
#define Yj ;zD<
#define Yk ,i,s,j
#define Yl zt y=
#define Ym zm zb
#define Yn zH i=
#define Yo qx zb
#define Yp qH zn
#define Yq k-1
#define Yr [d]
#define Ys J i,J
#define Yt ;qf
#define Yu (J i)
#define Yv zh J
#define Yw ;random^=random
#define Yx *aa
#define Yy &&zi
#define Yz zp[i+1]
#define YA bb<Y>(ac,ac+t,ac+u);qx za u
#define YB <=qm ze
#define YC p[a+1]
#define YD n+1-
#define YE bP>0?
#define YF all.cj
#define YG =i;
#define YH ;j++
#define YI *p=zp
#define YJ *64+qq
#define YK template<qf reverse>qg qs
#define YL q.a
#define YM beta*max(-250000,zg 0,qJ)
#define YN +=100.*(exp(ae)-exp(a6))/
#define YO qv J
#define YP qg J
#define YQ out,
#define YR bW::
#define YS .ao
#define YT zf zC
#define YU zf ll
#define YV zH y:
#define YW long long
#define YX f.qO.
#define YY eD*jitter
#define YZ [m]
#define Y0 ;ql
#line 16 "CounterKeel-pass1.cpp"
#define I return
#define J int
#define X double
#define Y false
#define Z continue
#define qa const
#define qb vector
#define qc namespace
#define qd auto
#define qe push_back
#define qf bool
#define qg inline
#define qh count
#define qi value
#define qj while
#define qk break
#define ql struct
#define qm end
#define qn cur
#define qo true
#define qp next
#define qq __builtin_ctzll
#define qr start
#define qs void
#define qt size
#define qu begin
#define qv constexpr
#define qw unsigned
#define qx else
#define qy mask
#define qz include
#define qA rank
#define qB right
#define qC before
#define qD left
#define qE sizeof
#define qF nth_element
#define qG release
#define qH reset
#define qI prev
#define qJ weak
#define qK assess
#define qL hash
#define qM retain
#define qN second
#define qO move
#define qP span
#define qQ last
#define qR memcpy
#define qS high
#define qT using
#define qU base
#define qV memset
#define qW clamp
#define qX static
#define za for(J
#define zb if(
#define zc <=n;++
#define zd ;++i)
#define ze ;++
#define zf =0;
#define zg min(
#define zh )I Y;
#define zi cpu()
#define zj =max(
#define zk __builtin_ctz(
#define zl i=1;i
#define zm );}
#define zn ();
#define zo =1;
#define zp qn.a
#define zq J x=
#define zr .qt()
#define zs __builtin_popcount(
#define zt ){J
#define zu ;}}
#define zv .000002*
#define zw .qu(),
#define zx ));
#define zy I qo;
#define zz =0,
#define zA .set(
#define zB za i zf i
#define zC za zl zc i)
#define zD za j zf j
#define zE ;zb
#define zF za j
#define zG zb!
#define zH ;za
#define zI ze j)
#define zJ ){zb
#define zK zi>=qm zh
#define zL za x zo x zc x
#define zM =zg
#define zN .qm(),
#define zO t zo t zc t
#define zP qb<J>
#define zQ X qm){
#define zR .empty()
#define zS )qk;
#define zT ={};
#define zU ab::
#define zV ll(
#define zW +1.e-13
#define zX +1)
#define zY zF zo j
#define zZ zB zc i)
#line 16 "CounterKeel-short.cpp"
qT qc std;qT ll=YW;YO N=508;X bS=4.52;qg X zi{I clock()*(1./CLOCKS_PER_SEC zm qc hJ{char eW[ZE 16];zq 0,y zf YP qp(zJ x>=y){x zf y=(J)fread(eW,1,qE eW,stdin)ZQ y)I 0;}I eW[x++];}ll read(qf f=Y zt c=qp zn qj(c<=32&&c)c=qp zn ll a zf qj(c>='0'&&c<='9'){a=a*10+c-'0';c=qp(Ym f zt k=1000;a*=k zE c=='.'){c=qp zn qj(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp(zm}}I a zu uint64_t dK=14536031621304249141ULL;qg uint32_t d6(){dK^=dK<<7;dK^=dK>>9;I(uint32_t)dK;}YP aU(J n){I J((uint64_t(d6())*n)>>32 zm qg X fC(){I(d6()+.5)*0x1p-32;}ql aN{J g,e;};qg aN operator+(aN a,aN b){I{a.g+b.g,a.e+b.e};}qg aN operator-(aN a,aN b){I{a.g-b.g,a.e-b.e};}ql eI{J l,r,o,p;zP aW,suc;};J n,m Zy B,dL;X bg;eI V Ze;J Q;aN E Ze Ze;J b2 Ze,nt;Zx b6 Ze,aJ Ze;J dl Ze Y0 am{J a Ze zT ll c zf J g zz e zf qs qK(){c=dL;g=Q;e YU o YT{zq a Za;c+=o*Zb p;o+=Zb o;aN s=E[a[ZR]]Zc;g+=s.g;e+=s.e zu X qi()qa{I(g==0&&n>1?-60.:log((X)max(g,1)))-c*bg-zv e zu qn,ag,al;X ae=-1e60 Yt aj=Y;qs read(){qT hJ::read;n Zt ll L Zt B Zt bg=1./B;zC{Q+=read(1);eI&h=V Za;h.o Zt h.p Zt dL+=L*h.p+read()*h.o;}zC ZP)E Za Zd.g=read(1);zC ZP)E Za Zd.e=read(1);m Zt za zl<=m zd{J u=read(),v Zt V Zk ZN.qe(v);V[v].aW.qe(u zm J cnt Ze;zC{V Za.l Zt V Za.r Zt zG(cnt Za=(J)V Za.aW zr))b2[nt++]YG}ZH n zd{zq b2 Za;Zb l zj Zb l,1+(J)b6 Zc.qh(zx ZT:Zb suc){V Zf.l zj V Zf.l,Zb l zX;b6 Zf|=b6 Zc;b6 Zf Zc=qo ZQ--cnt Zf)b2[nt++]=y zu
za i=n ZI i Z1--i){zq b2 Za;Zb r zM Zb r,n-(J)aJ Zc.qh(zx ZT:Zb aW){V Zf.r zM V Zf.r,Zb r-1);aJ Zf|=aJ Zc;aJ Zf Zc ZL}++dl[Zb r]zu qs qM(){zb Ye c<al.c)al=qn zE Ye c<=B){X v=Ye qi Zj v>ae){aj ZL ag=qn;ae=v zu}qc dM{ql hB{J u,d5 Zy fb;}Y0 Cut{ZU hB>dO[N+2];J fh[N+2],ds[N+2],q[N+2];qX YO S zz T=N;qs du(Z6,ll aB){dO Zc.qe({y,J(dO Zf zr),aB});dO Zf.qe({x,J(dO Zc zr)-1,0}zm qf bfs(){qV(fh,0,qE fh);fh Zl zo q Zl zf J h zz t zo qj(h<t){zq q[h++];for(ZC a:dO Zc)zb a.fb>0&&!fh[a.u])fh[a.u]=fh Zc Zp q[t++]=a.u;}I fh[T];}ll push(J x,ll aB){zb x==T)I aB zH&k=ds Zc;k<(J)dO Zc zr Z3){hB&a=dO Zc Zg zE a.fb>0&&fh[a.u]==fh Zc zX{ll z=push(a.u,zg aB,a.fb ZJ z>0){a.fb-=z;dO[a.u][a.d5].fb+=z;I z zu}fh Zc zf I 0;}qs eB(){qj(bfs()){qV(ds,0,qE ds)Z8(push(S,ZV 60)>0){}}}};Cut gx;J da Ze,c2;X pr Ze;qs fw(ZY s){ll O zz P=0 ze c2 Zu x:s)O+=Zb o,P+=Zb p,da Zc=c2,gx.dO Zc.clear Zj s zr>1){gx.dO Zl Zz gx.dO Ze Zz za x:s){ll z=Zb p*O-Zb o*P Zi z>0)gx.du(0,x,z);Yo z<0)gx.du(x,N,-z)YV Zb aW)zb da Zf==c2)gx.du(x,y,ZV 58 zm gx.eB zn zP a,b zH x:s)(gx.fh Zc?a:b).qe(x);zG a zR&&!b zR){fw(a);fw(b);I zu X f=5.*P/(O+5.*P)zH x:s)pr Zc=f;}qs fS(){zP all(n);iota(all zw all zN 1);fw(all zm}qf jo(J l,J r,zQ J k=r-l+1 zE k<2||k>20 Yv id Ze Yi pr[21]Yi ok[21]zT J a[21];ZH k zd{zq zp[l+i];a Za=x;id Zc=ZE i;}ZH k zd{zq a Za YV Zb aW)pr Za|=id Zf Yj k zI zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZE i;}
ZZ L=ZE k;qv ll gv=ZV 61;qX ll f[ZE 20];qX J f6[ZE 20];qX qw char cy[ZE 20];fill(f Zp f+L,gv);f Zl zf f6 Zl Zo s zf s<L-1 ze s)zb f[s]!=gv zJ(s&8191)==0 Yy>qm Yv v=ok[zs s)]&~s Z8(v zt j=zk v);v&=v-1 zE pr Zd&~s)Z;J t=s|(ZE j);eI&h=V[a Zd]Zy g=f[s]+zV f6[s])*h.p zE g<f Zh){f Zh=g;f6 Zh=f6[s]+h.o;cy Zh=j zu}zb f[L-1]==gv Yv z=L-1 Yn r;i>=l Yc i zt j=cy Z2;z^=ZE j;zp Za=a Zd;}zy}qs gD(X qm zt hh zz l zo za zl<=n Yy<qm zd{hh zj hh,V[zp Za].r)Zi hh==i){jo(l,i,qm);l=i+1 zu Ye qK zn qM(zm qc bk{qT Bits=Zx;qT U=uint64_t Y0 Lot{U free[8]{},aH zf J qp Ze,qI Ze,qS zz a2 zz qA zf qs open(){qp Zl zo za zO){qp Zh=t ZX qI Zh=t ZI J q=t>>6;free[q]|=U(1)<<(t&63);aH|=U(1)<<q;}qI[n+1]=n;}qs put(J x){J q=x>>6;U az=free[q]&(~U(0)<<(x&63 zx zG az){U qy=aH&(~U(0)<<(q+1 zx zG qy){qS=n ZX I;}q=qq(qy);az=free[q];}J j=q YJ(az);free[q]^=az&-az ZQ free[q])aH^=U(1)<<q;qS zj qS,j)zE j<=a2){--qA zE j==a2)a2=qI Zd;}qp[qI Zd]=qp Zd;qI[qp Zd]=qI Zd;}J qr(J d zJ d<=0)I 1 Z8(qA<d)++qA,a2=qp[a2]Z8(qA>d)--qA,a2=qI[a2];I a2+1 zu;Bits bI(ZZ*ep,J k zJ k<1||k>n)I{};J l=1,r=YD k;Bits ii,aW,dF;ZH k zd{zq ep Za zE ii Zc||aW Zc)I{};l zj l,Zb l-i);r zM r,Zb r-i)zE l>r)I{};ii zA x);aW|=b6 Zc;dF|=aJ Zc;}aW&=~ii;dF&=~ii zE(aW&dF).any())I{};J br Ze{},link Ze{};zC zG ii Za zJ aW Za)l zj l,V Za.l zX zE dF Za)r zM r,V Za.r-k);J d=aW Za?1:V Za.r;link Za=br Yr;br Yr YG}zb l>r)I{};Lot p;p.open zn J m zz delta Ze{}zH b zo b zc b){
zF=br Zn;j;j=link Zd){p.put(dF Zd?n+1:V Zd.l)ze m;}J h=b-k+1 ZQ m||p.qS<h)Z;
#line 77 "CounterKeel-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zf t<=r ze t){v+=delta Zh ZQ v&&t>=l)ans zA t zm I ans zu qc hG{YO K=20;qT U=qw;J qD Ze,qB Ze,cZ Ze Ze,dd Ze[K],df Ze[K],aA Ze,c6 Ze Zy aw,eQ,i0;J width Yt gh(zQ zC{zG(i&31)Yy>qm zh qd bI=bk::bI(&i,1)zE bI.none()Yv a=1,b=n Z8(!bI Yh)++a Z8(!bI Zn)--b;qD Za=a;qB Za=b;}fill(dl,dl+n Zp 0);zC{V Za.l=qD Za;V Za.r=qB Za ze dl[qB Za];}zy}ll ed[K][2][1024];qg ll at(J s,J c,J j){I cZ[dd[s][c]][dd[s]Zd];}qf bn(zQ width zf J id Ze Yi qU Ze Yi used zf fill(aA,aA+n Zp 0);fill(c6,c6+n Zp 0)zH zO){zL)zb Zb l==t zt h=zk~U(used ZJ h==K){width=K ZX I Y;}width zj width,h zX;id Zc=h;used|=ZE h;zF=t;j<=Zb r zI dd Zd ZS=x;c6[Zb r]|=ZE h;}aA Zh=used;used^=c6 Zh;}zb zi>qm||!width zh ll lower=dL;zC zY<i zI{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ag=(aJ Za Zd||V Za.r<=V Zd.l)?u:(aJ Zd Za||V Zd.r<=V Za.l)?v:zg u,v);lower+=ag;cZ Za Zd zj 0,u-ag);cZ Zd Za zj 0,v-ag Ym lower>B zh ZZ qt=ZE width,az=width/2,lo=ZE az,hi=qt>>az;J cD[K+1]Yi bo zz fV zf zP key(qt)Yj qt zI key Zd=cD[zs j)]++zH zO){fV+=zs c6 Zh);qU Zh=bo;bo+=cD[t-fV];}zb zi>qm zh qv ll gv=ZV 61;ZU qw char>dU(bo);ZU ll>an[]={ZU ll>(qt,gv),ZU ll>(qt,gv)};zP aH[2];an Zl Zl=lower;aH Zl.qe(0)zH zO zJ zi>qm Yv a=(t-1)&1,b=1-a;aH Zn Zz ll constant[K]zH h zf h<width ze h)zb aA Zh>>h&1){zq dd Zh ZS,q Zo y:Zb aW)zb V Zf.r>=t)q|=ZE id Zf;df Zh ZS=q Zy z zf ZP)zb V Zd.r>=t)z+=cZ Zc Zd;constant ZS=z;zY<lo zI ed ZS Zl Zd=ed ZS Zl[j&(Z4)]+at(t,h,zk j zx
zY<hi zI ed ZS[1]Zd=ed ZS[1][j&(Z4)]+at(t,h,az+zk j)zm za s:aH Yh){zG(++aw&8191)Yy>qm zh ll qi=an Yh[s];an Yh[s]=gv;J ah=aA Zh&~s,cX=ah&c6 Zh zE cX zJ cX&(cX-1))Z;ah=cX;}qj(ah){J h=zk ah);ah&=ah-1 zE df Zh ZS&~s)Z;J qp=(s|(ZE h))&~c6 Zh ze eQ Zy v=qi+constant ZS-ed ZS Zl[s&(lo-1)]-ed ZS[1][s>>az]zE v>B){++i0;Z;}zb v>=an Zn[qp])Z Zi an Zn[qp]==gv)aH Zn.qe(qp);an Zn[qp]=v;dU[qU Zh+key[qp]]=h zu zb aH Zn zR zh}am q=qn;J s Zo i=n;i Yc i zt h=dU[qU Za+key[s]];YL Za=dd Za ZS;s=(s|c6 Za)^(ZE h zm q.qK Zj s||q.c!=an[n&1]Zl||q.c>B Yv qA Ze zT zC{zq YL Za ZQ x||x>n||qA Zc||Zb l>i||Zb r<i zh ZT:Zb aW)zG qA Zf zh qA Zc YG}qn=q;qM zn zy}qs aE(zQ zG gh(qm))I;qn=al;gD(qm)ZQ aj)bn(qm zm}X a9 Ze;qs construct(X cF,qf iso=Y zt cnt Ze,rem Ze zT X iP Ze Zy O Ze,P Ze Yn n ZI i Z1--i){zq b2 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aW.qt zn ZC s=Zb suc Zi s zr>1)sort(s zw s zN[&](Ys j){I O Za*P Zd<O Zd*P Za;})Zu y:s)zb V Zf.aW zr==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a9 Zc=iP Zc=5.*P Zc/(O Zc+5.*P Zc)+cF*(fC()-.5)zE iso)iP Zc=dM::pr Zc+cF*(fC()-.5);rem Zc=dl Zc;}za zO zt ax=t,q zf qj(ax<n&&(q+=rem[ax])<ax-t zX++ax;X key=-1.e80;J x zf ZP)zG cnt Zd&&V Zd.l<=t&&V Zd.r<=ax&&iP Zd>key){x=j;key=iP Zd;}
#line 118 "CounterKeel-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bC Ze,ba Ze;J sl Ze,sr Ze;aN cU Ze;J gE Ze;YP le(J x){J v=bC Zc zE v)I v;v=Zb l YV Zb aW)v zj v,ix Zf zX;I bC Zc=v;}YP ri(J x){J v=ba Zc zE v)I v;v=Zb r YV Zb suc)v zM v,ix Zf-1);I ba Zc=v;}qg qs bG(J l,J r,qf qH=Y zt*a=zp Yn l;i<=r zd{zq a Za;eI&h=V Zc;ix Zc YG po Za=po[ZR]+h.o;pp Za=pp[ZR]+h.p;sl Za=i-h.l;sr Za=h.r-i;cU[ZR]=E[a[ZR]]Zc;zG qH){za u:h.aW)ba Zk Zo u:h ZN)bC Zk zf}}cU[r]=E[a[r]][a[r+1]];}qs qH(){qV(bC,0,qE bC);qV(ba,0,qE ba);bG(1,n,qo zm qg qf shift(J b,J c,J d){zG d)zy J*z=d>0?sr:sl;J h=abs(d);zF=b ZX j<=c zI zb z Zd<h zh zy}qg qf jA(J a,J b,J d){zb b==a zX I ri(zp Zn)>=d Yn b;i>a Yc i zJ sr Za<d-b zh zF:V[zp Za]ZN)zb ix Zd>b&&ix Zd<=d zh}zy}qg qf d5(J a,J c,J d){zb c+1==d)I le(zp Yr)<=a+1 Yn c ZX i<=d zd{zb sl Za<c-a zh zF:V[zp Za].aW)zb ix Zd>a&&ix Zd<=c zh}zy}ql cK{J a,b,c,d Zy dc;aN dx;qg qf ok()qa{zb b==c zJ b-a<=d-c)I jA(a,b,d)&&shift(c,d,a-b);I d5(a,c,d)&&shift(a,b,d-c zm I jA(a,b,d)&&d5(a,c,d)&&shift(b,c,d-c-(b-a)zm qg qs g1(zt YI zE b==c){dx=E[p Yh][p[b+1]]+E[p Zn][p[d+1]]+E[p Yr][YC]-cU Yh-cU Zn-cU Yr;dc=ZF Yr-po Zn)Zm)*(pp Yr-pp Zn ZK{dx=E[p Yh][p[c+1]]+E[p Yr][p[b+1]]+E[p[c]][YC]+E[p Zn][p[d+1]]-cU Yh-cU Zn-cU[c]-cU Yr;dc=ZF Yr-po Zn)Zm)*(pp Yr-pp Zn)+ZF Yr-po[c])*(pp[c]-pp Zn)-ZF[c]-po Zn)*(pp Yr-pp[c]zm}qg qs apply(zt YI;zq b-a,y=c-b,z=d-c;
zG y zJ x<=z){qR(gE,p+a Zp x*4);memmove(p+a Zp p+b Zp z*4);qR(p+a+z Zp gE,x*4 ZK{qR(gE,p+b Zp z*4);memmove(p+a+z Zp p+a Zp x*4);qR(p+a Zp gE,z*4 zm}Yo x==z){za zl<=x zd swap(p[a+i],p[c+i]ZK{qR(gE,p+a Zp x*4);qR(gE+x,p+c Zp z*4);memmove(p+a+z Zp p+b Zp y*4);qR(p+a Zp gE+x,z*4);qR(p+c+z-x Zp gE,x*4 zm Ye g+=dx.g;Ye e+=dx.e;Ye c+=dc zE y&&x==z){J u=po Zn,v=pp Zn;bG(a Zp b);u=po Zn-u;v=pp Zn-v zH k=b ZX k<=c Z3){po Zg+=u;pp Zg+=v;}bG(c Zp d);}qx bG(a Zp d zm};X aa zo J gi Ze,hv Ze Ze;qs h8(X ar){X s zz s2 zf J qh YT{qd h ZD(J j){I E Za Zd.g-ar*zv E Za Zd.e;};J t zf ZP)zb i!=j&&!b6 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r zX{zb aJ Za Zd&&(aJ Za&b6 Zd).any())Z;hv Za[t++]=j;s+=h(j);s2+=h(j)*h(j)ze qh;}sort(hv Za,hv Za+t,[&](Z6){I h(x)>h(y zm);gi Za=t;}zb qh)aa zj 50.,sqrt(max(0.,s2/qh-(s/qh)*(s/qh)))zm YP c5(J h zt t=Z5 7 Zi t<2)I h zE t<5)I zg h,12)zE t==5)I zg h,4);I 1+aU(h zm YP length(){I 1+zk(Z5 0x3fff)|0x4000 zm qg qf gf(cK&u,J fZ){J i=1+aU(n),x=zp Za zE fZ<4){qf i1=Z5 1;J h=i1?ri(x)-i:i-le(x)zE h<1 Yv j=1+aU(c5(h ZJ i1){u.a=i ZI Yd c YG u.d=i+j;}qx{u.a=i-j ZI Yd c=i ZI u.d YG}zb fZ>=2&&j>1){zb i1)u.c=u.d ZI qx Yd a+1 zu Yo fZ<8 zJ i==n Yv j=i+1+aU(c5(n-i zx u.a=i ZI u.d=j Zi fZ<6 zJ Z5 1)u.c=u.b zM i+length()-1,Z4);qx Yd c zj i,j-length()ZK{J l=length(),r=(Z5 1)?l:length Zj l+r>j-i+1 zh Yd a+l;u.c=u.d-r zu qx{J k=gi Zc ZQ k Yv v=hv Zc[aU(zg k,8+aU(48)))];J j=ix[v]zE i+1==j zh
J t=length Zj i+1<j zJ Z5 1){u.a YG Yd c=j ZI u.d zM n,j+t-1 ZK{u.a zj 0,i-t);Yd c YG u.d=Z4 zu qx{u.a=j ZI u.d YG Yd c=(Z5 1)?zg ZR,j+t-1):max(j,i-t zm}zy}ll iH zz h5 zz fL zf X g8[65536];qs eK(X qr,X bw,qf an){zG(bw>qr))I;X dV=an?2.5e8:aa*.65;X fz=an?4e4:aa*.038 zH hR zf ze hR){X f=(zi-qr)/(bw-qr)ZQ(f<1.)zS X T=dV*pow(fz/dV,f)zH k zf k<4096 Z3){cK v ze iH ZQ gf(v,aU(an?8:12))||!v.ok())Z ze h5;v.g1 zn zG an&&Ye c+v.dc>B)Z;X e5=an?-X(v.dc):v.dx.g-max(Ye g,1000)*(zv v.dx.e+v.dc*bg)Zi e5<0&&e5<T*g8[Z5 65535])Z;v.apply()ze fL;qM Zj an&&aj)I zu}alignas(64)J W Ze Ze,aM Ze;X ar;qc hL{J lo Ze,hi Ze,k0 Ze,delta Ze Ze Zy y0 Ze Ze;qs load(){za x zo x<=n;x++zt a zz b YU z Zo zl<=n Z9)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zi b6 Zc Za||V Za.r<=Zb l){++a;}qx zG aJ Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zm}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zM a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yh=z Zu t zf t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll iY(Z6){J a zj lo Zc,lo Zf-1),b zM hi Zc,hi Zf-1)zE a>b)I ZV 55 Z8(a<b zt t=(a+b)/2 Zi delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZX qx b=t;}J d=aJ Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);I max<ll>(d,y0 Zc Yh+y0 Zf[a+1]-d zm}J wk Ze Ze;qs h3(){ar zj Ye g,1);J u Ze Yi v Ze zT qX qf good Ze Ze;zL)za t zf t<gi Zc ze t)good Zc[hv Zc Zh]=qo Zu x zf x zc x)ZT zf y zc y)W Zc Zf=E Zc Zf.g-lround(zv ar*E Zc Zf.e);hL::load zn
za x zo x<=n;x++)zD<gi Zc YH Yl hv Zc Zd;wk Zc Zf=lround(zg aa*.47,hL::iY(x,y)*(ar*bg*.22)zx W Zc Zf-=wk Zc Zf;}za it zf it<3 ze it){zL zt a Ze,t Zo y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zi t zt h zM 3,(t-1)/5);qF(a,a+h,a+t,greater<J>(zx u Zc=a ZS zu ZT zo y zc y zt a Ze,t zf zL)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zi t zt h zM 3,(t-1)/5);qF(a,a+h,a+t,greater<J>(zx v Zf=a ZS zu}u Zl=-accumulate(v Zp v+n Zp 0)/n;v Zl=-accumulate(u Zp u+n Zp 0)/n zH x zf x zc x)ZT zf y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cF[8192];qg X jitter(){uint32_t u=d6(),j=u&4095 zE j==4095)j=4096+((u>>12)&4095);I cF Zd;}YW eY,eb,imps,as;J d9[11]Ze,f2=760,fy=97,i6 zo

qs fg(){za h zf h<=10 ze h)zL)d9 ZS Zc=h==10?n:zg n,2+J(f2*(.22+h*.17)/x)zm J dP=1,fM=645,aG zz eM=5;X eN=.16,gP=.395 Zy eL zz eO zz eP zf ql Arm{J floor Ze,qp Ze,hu Ze,ok Ze;}fN,gQ;qc bW{J ck=7,qP=99,capacity=3;X bQ=.85,cW=.10,dC=0.,bc=.95 Zy e7,fq,g5,iZ,f9 Y0 hH{J qh zz x[3],y[3];J ds(J j=0)qa{I j>=qh?-1:ix[x Zd];}J cP(J j=0)qa{I j>=qh?0:max(0,-W[x Zd][y Zd]zm X hf()qa{qd v ZD Yu{I qW(cP(i)-cW Yx,0.,bc Yx zm;I bQ*v(0 zm qf apply(qa cK&q,J&p zt*a=zp;J r[7],m zz qI=ZI qd key ZD(J j){I aM[a Zd];};ZH qh zd{J z=ix[x Za]zE a[z+1]==y Za){++g5;r[m++]=z zE qI<0)qI=z;}qx++iZ;}qf be=qI>=0&&key(qI)+dC Yx<zg 0,key(p ZJ be){++fq;p=qI;}r[m++]=YL;r[m++]=q.d;r[m++]=YL+q.d-q.b zE q.b!=q.c)r[m++]=YL+q.d-q.c;qh zf ZH m zd{J z=r Za,v=key(z)zE z==p||v>=-cW Yx)Z;J j=qh zE j==capacity&&aM[x[Z4]]<=v)Z Zi j==capacity)--j;qx++qh Z8(j&&aM[x[Z4]]>v){x Zd=x[Z4];y Zd=y[Z4]Yc j;}x Zd=a Z2;y Zd=a[z+1]ze e7;}I be zu;}qc ab{YO S=ZE 23;J aS,io[2]={51,51},bx[2];X ho[2]={.30,.08};YP code(J x){I(S/2-x)>>23;}YP jv Yu{I i!=aS;}YP h7(J&a,J&b,J&c,J&d,J m zt r=code(m),aA=jv(r)ZQ bx[aA])I-1 Zi m==a)a+=r*S;Yo m==b)b+=r*S;Yo m==c)c+=r*S;qx d+=r*S;I aA;}ql hF{J*where,qC;}Y0 hC{hF a[512];J used zf qs da(J&x,J d){a[used++]={&x,x};x+=d;}qs iK(J b=0){qj(used>b){qd[p,v]=a[--used];*p=v zu qs dF(J&x zJ x<-S/2 zt r=code(x),k=jv(r);da(x,r*S);da(bx Zg,-1 zm}};}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
ql eJ{J f[3],g[3],hb;X bB=0.,bA=0.,dX,aB Yt av;qs cY(qa YR hH&wait,qf js,J k=0){
hb=wait.qh;ZH 3 zd{f Za=wait.ds(i);g Za zM 250000,wait.cP(i)zm av=(YR ck&2)&&(YR qP<0?hb||k<-1-YR qP:k<YR qP);bA=js?YR bQ:0.;dX=YR cW Yx;aB=YR bc Yx;bB=beta*max(g Zl+bA*qW(g[1]-dX,0.,aB),bA*aB)+.01;}qg X du(J a,J b,J c,J d,Z6,J z,J t=0 zt qI[2]Yi s zf ZH hb&&s<2 zd{J h=f Za zE h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g Za;}J j zM x,y),k zM z,t),l zj j,k),m zM max(x,y),max(z,t zx J jC=qW(-zg j,k),0,250000),js=qW(-zg l,m),0,250000);J p zj{js,zg qI Zl,jC),qI[1]});I beta*(max(0,qI Zl-jC)+bA*qW(p-dX,0.,aB)zm J ac;X beta,eD,dT;X ap,qN;cK qO,bp;J qp,aF;qg qs gy(X h,J a,J b,J c,J d,J nx){zb h>ap){qN=ap;bp=qO;aF=qp;ap=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qp=nx;}qx{qN=h;bp.a=a;bp.b=b;bp.c=c;bp.d=d;aF=nx zu YK bb(J a,J b,J d){++as;J YI;zq W[p Yh][p[b+1]],y=W[p Zn][p[d+1]],z=W[p Yr][YC];J qJ zM x,zg y,z)),aD=-1 zE qJ ZM){J jt zf aD=zU h7(x,y,z,jt,qJ);qJ zM x,zg y,z ZJ aD<0||qJ ZM)I;}ll dc=ZF Yr-po Zn)Zm)*(pp Yr-pp Zn)zE Ye c+dc>B)I;X h=x+y+z-aM[p Yh]-aM[p Zn]-aM[p Yr]-YM)-dT*dc+YY Zj aD>=0)h-=zU ho[aD]Yx zE av&&h>qN-bB)h+=du(a,b,b,d,x,y,z)Zi h>qN)gy(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b zm YK e6(Ys j){++as;J YI;zq W[p[ZR]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[Z4]][p Za],t=W[p Za][p[j+1]];J qJ zM zg x,y),zg z,t)),aD=-1 zE qJ ZM){aD=zU h7(x,y,z,t,qJ);qJ zM zg x,y),zg z,t ZJ aD<0||qJ ZM)I;}
ll dc=ZF Zd-po Za)*(pp Za-pp[ZR])-ZF Za-po[ZR])*(pp Zd-pp Za)+ZF Zd-po[Z4])*(pp[Z4]-pp Za)-ZF[Z4]-po Za)*(pp Zd-pp[Z4])zE Ye c+dc>B)I;X h=x+y+z+t-aM[p[ZR]]-aM[p Za]-aM[p[Z4]]-aM[p Zd]-YM)-dT*dc+YY Zj aD>=0)h-=zU ho[aD]Yx zE av&&h>qN-bB)h+=du(ZR,i,Z4,j,x,y,z,t)Zi h>qN)gy(h,ZR,i,Z4,j,qJ==x?ZR:qJ==y?i:qJ==z?Z4:j zm template<J bP>YP gu(Arm&f,ZZ*ax,J iF){qa zq YE ac:n-ac,qQ=n-x;J YI;J iq Ze,eT Ze,cH Ze,in Ze;J gF=n,g3=n,hu=n Zu t zo t<=qQ ze t zt i=x+t,j=YE i:YD i;J a=YE i:n-i,b=ac;J jm=YE W[p Zn][YC]:W[p Yh][p[b+1]];J br=YE W[p Yh][p[b+1]]:W[p Zn][YC];f.ok Zh=jm-(aM[p Yh]/2)>=iF;in Zh=br-(aM[p Yh]/2)>=iF;J qD=YE sl Zd:sr Zd,qB=YE sr Zd:sl Zd;iq Zh=gF zM gF,qB);f.floor Zh=g3 zM g3,qD);J z=qD YV(YE V[p Zd].aW:V[p Zd]ZN)){J s=(YE ix Zf:YD ix Zf)-x zE s>0)z zM z,s-1);Yo bP<0)hu zM hu,-s zm eT Zh=z Zi bP<0)f.hu Zh zM hu,g3 zm J b2 zz bK=qQ Zp qp=qQ Zp qh zf J ci Ze zH t=qQ;t>=1 Yc t){f.qp Zh=qp zE f.ok Zh)qp=t;ci Zh=bK zE in Zh)bK=t;}f.qp Zl=qp zH t=qQ ZI t>=1 Yc t){zb eT[t+1]<t)cH[b2++]=t ZX qj(b2&&eT[cH[b2-1]]>=t)--b2;J qm zM t+zg iq Zh,ax Zh),b2?cH[b2-1]-1:qQ);qh+=qm-t zE f.ok Zh){zb bP>0)za u=t ZX u YB u)YA=t ZX u YB u)bb<qo>(ac-u,ac-t,ac ZK{zb bP>0)za u=ci Zh;u<=qm;u=ci Zk)YA=ci Zh;u<=qm;u=ci Zk)bb<qo>(ac-u,ac-t,ac zm}I qh;}qg qs fa(ZZ*ax zt iF=J(-aa*(eN+fC()*(gP-eN)zx
++eL Zy qC=as;J qh=gu<1>(fN,ax,iF);qh+=gu<-1>(gQ,ax,iF);J aB=n-ac Zu t zo t<=ac ze t){Yg gQ.hu Zh)Z8(aB&&fN.floor[aB]<t)--aB ZQ aB zS J qm zM ax Zh,aB);qh+=qm zE gQ.ok Zh){za u zo u YB u)bb<Y>(ac-t,ac,ac+u ZK za u=fN.qp Zl;u<=qm;u=fN.qp Zk)bb<Y>(ac-t,ac,ac+u zm aG=(aG*15+qh)/16;eO+=as-qC;eP+=qh;}qs scan(){qN=ap=-1e100;ZZ*ax=d9[aU(1000)<i6?10:aU(10)];qa zq ac;J YI zE aU(100)<fy){za i zj 1,x);i<=zg x Zp n)zd{J l=le(p Za),r=ri(p Za);zF=l;j<=r zI{zb j<ZR zJ ri(p Zd)<i)Z;e6<qo>(j,i Ym j>i+1 zJ le(p Zd)>i)Z;e6<Y>(i,j zm}}}zb dP==2||(dP&&aG>=fM&&aU(100)>=eM)){fa(ax);I;}ll cy=as;J aB=n Zu b=x ZX b<n ze b){Yg sr Zn)ZQ aB zS J qm zM b+zg aB,ax[b-x]),n)Zi le(p[b+1])>x zX Z;bb<Y>(x,b,b zX zH d=b+2;d YB d zJ sl Yr<b-x zS qf bad=Y;zF:V[p Yr].aW)zb ix Zd>x&&ix Zd<=b){bad ZL qk;}zb bad zS bb<Y>(x,b,d zm}aB=n Zu b=x ZI b>0 Yc b){Yg sl[b+1])ZQ aB zS J beg zj b-zg aB,ax[x-b]),0)zE ri(p Zn)<x)Z;bb<qo>(b-1,b,x)zH a=b-2;a>=beg Yc a zJ sr[a+1]<x-b zS qf bad=Y;zF:V[YC]ZN)zb ix Zd>b&&ix Zd<=x){bad ZL qk;}zb bad zS bb<qo>(a,b,x zm}aB=n Zu a=x ZI a Z1--a){Yg sr[a+1]);zF:V[YC]ZN)zb ix Zd>x)Yg ix Zd-x-1)ZQ aB zS J qm zM n,x+zg aB,ax[x-a]zx za d=x ZX d YB d zJ sl Yr<x-a zS bb<Y>(a,x,d zm}aG=(15*aG+J(as-cy))/16 zu;
#pragma GCC pop_options
J cu=36,eu=9,dm=6 Zy ek zz ej zz dz zf J bt=3,dJ=100 Zy ir,ip,hj,rok;template<J D>qf bz(eJ&f,qa cK*aE=nullptr){qa zq Z7 f.ac:n-f.ac;J YI Yb aA=[]Yu{I Z7 i:YD i;}Yb node ZD Yu{I p[aA(i)];};
qd ar ZD(Ys j){I Z7 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Yb rm=[]Yu{I Z7 sr Za:sl[YD i];}Yb lm=[]Yu{I Z7 sl Za:sr[YD i];}Y0 hD{J a,c,v,w;X key;};hD bD[10];J qh zf qd b2 ZD(J a,J c){zG rm(a zX)I Zi Z7 le(p[c+1])>a+1:ri(p[n-c])<n-a)I;J v=ar(a,c),w=ar(c,a)zE aE zt qJ zM v,w)Zi qJ>=-zU S/2||zU code(qJ)!=zU aS||!zU bx Zl)I;qJ==v?v+=zU aS*zU S:w+=zU aS*zU S zE zg v,w)ZM)I;bD[qh++]={a,c,v,w,0.};I;}zb zg v,w)ZM)I;X key=v+w-ar(a,a)-ar(c,c)-f.beta*zg 0,zg v,w))*.83+f.YY Zj qh==dm&&key<=bD[qh-1].key)I;J cz=qh<dm?qh++:qh ZI qj(cz&&bD[cz-1].key<key){bD[cz]=bD[cz-1]Yc cz;}bD[cz]={a,c,v,w,key};}zE aE){++ir;J h[]={aE->a,aE->a+aE->d-aE->b,aE->d}Yj 3 zI za k=j ZX k<3 Z3){J a=Z7 h Zd:n-h Zg,c=Z7 h Zg:n-h Zd zE(bt==3||x==a||x==c)&&c>=a+2&&c<n)b2(a,c zm}Yo x<n){za c=x+2;c<n ze c)b2(x,c)zH a zf a<x-1 ze a)b2(a,x zm J ml Ze,mr Ze Yt fF=Y zH u zf u<qh ze u){++ej Yb[a,c,v,w,ignore]=bD Zk;J jc=c-a,hq=a,hi=c zH d=c ZX d<=zg n,c+cu)ze d){zb lm(d)<jc zS qf bad=Y zE d>c zX ZT:(Z7 V[node(d)].aW:V[node(d)]ZN)){J t=aA(ix Zf)zE t>a&&t<=c){bad ZL qk zu zb bad zS hi=d;}zb hi==c)Z;ml[c]=mr[c]=n Zu i=c ZI i>a Yc i){ml Za zM ml[i+1],lm(i+1 zx mr Za zM mr[i+1],rm(i zX zm J c9=n;J ox=Z7 po[c]-po Yh:po[n-a]-po[n-c];J px=Z7 pp[c]-pp Yh:pp[n-a]-pp[n-c]Zu b=a ZX b<=zg c-1,a+cu)ze b){c9 zM c9,rm(b zx zG c9 zS ZT:(Z7 V[node(b)]ZN:V[node(b)].aW)zt t=aA(ix Zf)zE t<=c)hq zj hq,t Ym hq>b)Z;
J qm zM{hi,b+c9,b+jc+mr Zn})zH d zj c Zp b+jc-ml Zn);d YB d zJ b==a+1&&d==c zX Z;++dz;hj+=aE!=nullptr;J oy=Z7 po Yr-po Zn:po[n-b]-po[n-d];J py=Z7 pp Yr-pp Zn:pp[n-b]-pp[n-d]Zy dc=D*(zV px)*oy-zV ox)*py)zE Ye c+dc>B)Z;J m=ar(b,d),t=ar(d,b);J qJ zM zg v,w),zg m,t ZJ qJ ZM)Z;X z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.dT*dc-f.beta*max(-250000,zg qJ,0))+f.YY Zj aE){++rok;z-=zU ho Zl Yx;}zb f.av&&z>f.ap-f.bB)z+=Z7 f.du(a,b,c,d,v,w,m,t):f.du(n-d,n-c,n-b,n-a,v,w,m,t)zE z>f.ap){f.bp=f.qO;f.aF=f.qp;f.qN=f.ap;f.ap=z;fF=qo Zi D>0){YX a=a;YX b=b;YX c=c;YX d=d;}qx{YX a=n-d;YX b=n-c;YX c=n-b;YX d=n-a;}J where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qp=Z7 where:n-where zu}}zb aE&&fF)++ip;I fF;}qc b3{X out Ze,in Ze,err YU gb zz ez zf ql iS{J x,y,w;X qi;};iS fk[128];J qh zz hY=2100,qQ zf J fp Ze Ze,jw zo X hy=.039,bj=.1,cP=.25,gB=.03;qs init(){zZ qR(fp Za,W Za,qE W Za zm qs sample(J k,X qi){zq zp Zg,y=zp[k+1];fk[qh++]={x,y,fp Zc Zf,qi};}qs cR(qf eE){X bq=fk[qh-1].qi Yn qh ZI i Z1--i){qd[x,y,w,qi]=fk Za zE i+1<qh||!eE){X gap=(bq-qi)*ar;X c7=(-w+out Zc+in Zf)zE c7>bj Yx){X e=qW(gap-c7,-aa,aa)ze gb;err+=abs(e);out Zc=qW((1.-hy*gB)*out Zc+hy*e,-cP Yx,cP Yx);in Zf=qW((1.-hy*gB)*in Zf+hy*e,-cP Yx,cP Yx zm}bq zj bq,qi zm qh zf}qs sync(zJ eb-qQ<hY)I ze ez;qQ=eb;J x Ze,y Ze;zZ x Za=J(out Za),y Za=J(in Za);zZ zD zc j)W Za Zd=fp Za Zd-x Za-y Zd;J YI;zZ aM[p Za]=W[p Za][p[i+1]]zu qc dt{
YO gJ=4096,hI=gJ*4,gL=8192;qT U=uint64_t Y0 bL{U a[8]{};qs set Yu{a[i>>6]|=U(1)<<(i&63 zm qs gZ Yu{a[i>>6]&=~(U(1)<<(i&63)zm qf cj Yu qa{I(a[i>>6]>>(i&63))&1;}qf aR(qa bL&b)qa{U v zf zD<8 zI v|=a Zd&b.a Zd;I v!=0 zu Y0 aX{bL ao,aO;U aW[16],qL;J d,br,gO Yt dv;}Y0 eH{ll dc;X val;float qA;J qI,h1,k,qp;};aX GA[gJ],GB[gJ];eH cm[hI],aH[gJ];J cE Ze[gJ],aA[gL],bm,a4;bL bh Ze,qG Ze,i3 Ze,b7 Ze;J ge Ze Ze,cnt Ze;U bU Ze,op Ze,table[64][256];X w Ze Ze,hQ Ze,cV,gV,g4=-1.25,fe=-.22,gamma=-.11,im=-.016 Yt d5;J bu=7,fv zf X a5 zz fY=89;X used=0.,f0=.862;J cx=640,cn=120,ax=12,fo zo YP rk(J x){I d5&&x?YD x:x;}ll hp zz g6 zz iw zz gg zz el zz fE zf X c0,aK;am aT;J hr Ze,gA Ze,ik Ze,gd Ze Yt dq=Y;X cr=.285,shift=0.,gT Ze;qs aF(){shift=0. Zu zO){zq aT.a[rk(t)],k=rk(ix Zc);hr Zh=k;gA Zg=t;ik Zg=hr[t-1];gd[hr[t-1]]=k;}gd[hr[n]]zf zZ{X v zj cV,w Za[gd Za]);gT Za=v;shift+=cr*(v-hQ Za zm}qg X dA(J k,qa bL&r){zq gd Zg;X a=k==n||r.cj(k zX?hQ Zg:cV;X b=!x||r.cj(x)?gT Zg:cV;I a+cr*(b-a zm YP gs(qa aX&z,J t,J k){I z.gO+z YS.cj(hr Zh)-(gA Zg<=t zm qs cY(zt YI;aX&bH=GA Zl;bH zT bH.dv ZL bH.br zf aH Zl={0,0.,0.f,0,0,0,-1};a4 zo X q=zv max(Ye g,1);gV zj Ye g,1)*bg;cV=0.;U x=1399123439;zZ{qG Za zT i3 Za zT bh Za zT b7 Za zT cnt Za zf J u=p[rk(i)];op Za=d5?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bU Za=x;zD zc j){J v=p[rk(j)];J r=d5?E[v]Zk.e:E Zk[v].e;w Za Zd=(d5?W[v]Zk:W Zk[v])+lround(zv ar*r)-q*r;
zb w Za Zd>=aa*g4||j==i zX b7 Za zA j zm hQ Za=w Za[i==n?0:i+1];cV+=hQ Za;}cV=cV/(n zX+fe Yx;aF zn za zl zc i zt u=p[rk(i)];qa eI&h=V Zk;i3[d5?YD h.l:h.r]zA i);qG[max(d5?YD h.r:h.l,i-cn)]zA i);Zr df=d5?h ZN:h.aW Zi df zR)bH.aO zA i)zH v:df){J j=rk(ix[v])ZQ bh Za.cj(j)){bh Za zA j);ge Zd[cnt Zd++]=i zu bH YS zA i);bH.qL^=bU Za;}aH Zl.val=shift-dA(0,bH YS)zH t=2;t zc t)za q zf q<8 ze q)qG Zh.a[q]|=qG[t-1].a[q];U bo zf ZP){zG(j&31))bH.aW[j/32]=bo;bo+=op Zd;}ZB);table Zd Zg=table Zd[k&(Yq)]+(i<=n?op Za:0 zm}qg U qC(qa aX&g,J k zt i=k>>5,b=i*4;qw r=qw(g YS.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);I g.aW Za+table Zn[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gK{X cr=.41,aB=1.25;float bq Ze Ze;qs init(){zC{zq zp[rk(i)],r=d5?YD Zb l:Zb r Zy ag Zo t=n;t>=i Yc t zJ t<r&&!bh[t+1].cj(i)){ag+=zV J(op Za))*J(op[t+1]>>32)-zV J(op Za>>32))*J(op[t+1]);ag zj ag,0LL ZK ag zf bq Zh Za=float(cr*zg aB Yx,gV*ag)zm}}qg X fx(qa aX&g,J t,J first){zb first>t)I 0.;X q=0. Yn first>>6;i<=(t>>6)zd{U az=g YS.a Za zE i==t>>6)az&=~U(0)>>(63-(t&63 zx qj(az){q+=bq Zh[64*i+qq(az)];az&=az-1 zu I q zu qg float iI(){zb bm<=cx)I-1e30f;qF(cm,cm+cx,cm+bm,[](qa eH&a,qa eH&b){I a.qA>b.qA;});bm=cx;I cm[cx].qA;}qf optimize(zQ X a6=ae;cY zn gK::init zn aX*av=GA,*qp=GB Zu zO zJ zK bm zf float dr=-1e30f zH g zf g<a4 ze g){zG(g&255)&&zK aX&z=av[g]ze iw;J f zz ak zf ZH 8 zd{
U az=z YS.a Za ZQ f&&az)f=i YJ(az);U d=az&i3 Zh.a Za zE d){zb ak||(d&(d-1))){ak=ZI qk;}ak=i YJ(d zm}zb ak<0)Z Zi t-f>cn zJ ak&&ak!=f)Z;ak=f;}X i4=gK::fx(z,t,f);J d=z.d+z YS.cj(t)Yb du ZD(J k){++hp;J nd=d-(k<=t),bd=gs(z,t,k)zE zg nd,bd)>ax)I;U a=qC(z,k)Zy e5=zV J(op Zg))*J(a>>32)-zV J(a))*J(op Zg>>32);X val=-1e100;J jk=-1 Zu h=z.br;h Z1 h=aH ZS.qp){++g6;X r=aH ZS.val+w[aH ZS.k]Zg zE r>val)val=r,jk=h;}val-=gV*e5 zE z YS.cj(Yq))val+=(1.-cr)*(cV-hQ[Yq]);J b=ik Zg zE z YS.cj(b))val+=cr*(cV-gT Zn)zE t==n)val+=w Zg Zl-dA(k,z YS);X jz=dq?nd+cr*(bd-nd):X(zg nd,bd zx float a9=val+i4-(k<=t?gK::bq Zh Zg:0.f)+aa*jz*(gamma+im*jz)Zi fo&&((k==t&&z.dv)||(k==hr Zh&&!z.gO)))a9=1e30f zE a9<dr)I;cm[bm++]={aH[jk].dc+e5,val,a9,jk,g,k,nd}zE bm==hI)dr=iI(zm zE ak){zb z.aO.cj(ak)&&qG Zh.cj(ak))du(ak ZK{ZH 8 zd{U az=z.aO.a Za&qG Zh.a Za ZQ az)Z zE g4>-9.){U iX Zo h=z.br;h Z1 h=aH ZS.qp)iX|=b7[aH ZS.k].a Za zE i==f/64)iX|=U(1)<<(f&63);az&=iX;}qj(az zt k=i YJ(az);az&=az ZI du(k zm}}}zG bm zh iI zn gg+=bm Zi t==n zS qV(aA,0,qE aA);a4 Zo h zf h<bm ze h){qd u=cm ZS;J k=u.k;cE Zh ZS=(u.qI<<9)+k;qa aX&z=av[u.h1];bL r=z YS;r.gZ(k);U qL=z.qL^bU Zg;J cz=qL&(gL-1)Z8(aA[cz]){ZC a6=qp[aA[cz]-1]Zi a6.qL==qL&&!memcmp(&a6 YS,&r,qE r)zS cz=(cz zX&(gL-1 zm zG aA[cz]){aX&y=qp[a4];aA[cz]=++a4;y=z;y.qL=qL;y YS=r;y.gO=gs(z,t,k);y.d=u.qp;y.br=ZI y.dv=!y.d;y.aO.gZ(k);ZH cnt Zg zd{J v=ge Zg Za ZQ r.aR(bh[v]))y.aO zA v zm za i=(k>>5)ZX i<=n/32 zd y.aW Za-=op Zg;}
aX&y=qp[aA[cz]-1];u.qp=y.br;y.br=h;u.val-=dA(k,r);aH ZS=u;}swap(av,qp zm++el;c0=-1e90;J at=ZI ZH bm zd zb cm Za.val>c0&&Ye c+cm Za.dc<=B)c0=cm Za.val,at=i zE at<0 zh am cI=qn;cI.a[rk(n)]=zp[rk(cm[at].k)]Zu i=n-1,h=cm[at].qI;i Yc i zt z=cE Za ZS;cI.a[rk(i)]=zp[rk(z&511)];h=z>>9;}cI.qK Zj cI Zv>ae+1e-14){++fE;ag=cI;ae=cI.qi zn aK YN(Q+100000*(n-1)zm zy}qf cp=Y;qs fO(X ad){zG cp&&ad>=.25){aT=ag;cp=qo zu qs final(zQ X qu=zi Zi qu+.004>=qm)I;qn=ag;Yp a5=0. ZQ cp)aT=qn;zC{zq zp Za;a5+=zg i-le(x),120)+zg ri(x)-i,120 zm a5*=.5/n zE a5>fY)I;X bw=qu+(qm-qu)*(a5>53?.55:.92);X g2=sqrt(480./n)*qW(sqrt((bw-qu)/.49),.25,1.1);J qU=qW(J(cx*g2),64,1800),dD zf X et=0.;ZH bu zd{X a=zi,qD=bw-a Zi qD<.004||dD>=3 zS d5=(i+fv)&1;qn=ag;Yp dq=i>=3;cx=qU zE i>=2){cx=qW(J(qU*(.72+fC()*.93)),64,2048);cn=43+aU(137);g4=-.95-.55*fC zn gamma=-.038-.14*fC zn fe=-.095-.215*fC zn im=-.004-.018*fC(Ym et>0 zJ qD<et*74 zS cx zM cx,J(zg 3000.,qD*.82/et))zm X da=ae ZQ optimize(bw)zS X ea=(zi-a)/cx;et=et?.4*et+.6*ea:ea zE ae>da+1e-14)dD zf qx++dD;}used+=zi-qu zu qc hN{X qi Ze,hs;X hS(J t){I qW(.83*qi Zh,-.65 Yx,.65 Yx zm qs je(J t,X qp){X y zj 0.,qp)-max(0,-W[zp Zh][zp[t+1]]);X a=qW(y,-2. Yx,2. Yx);hs+=.0017*(a-hs);qi Zh+=.116*(a-hs-qi Zh zm}qc au{J ck=1,f1=5;X dC=.09,hZ=.35,gk=.14,hl=.69 Zy f4,ga,fF,en Y0 fJ{cK a7,other;J bs,qU,qh;X aD,gO Yt ct;qs reverse(zU hC&dy){dy.iK(qU);J a=a7.a,b=a7.b,c=a7.c,d=a7.d;
cK m{a,a+d-c,a+d-b,d,0,{}};m.g1 zn m.apply zn za i:{a,b,c,d})aM[zp Za]=W[zp Za][Yz]Yc b3::qh zu;}J em=7;X h2=.275,i9=.067,iM=.94;X i8=.47,jp=.59,eC=.024,iZ=.32;X fT=1.,jh=.50,iL=1.012,ei=2.3,ea=.8;J i2=9,hW=43,fU=40,gj=3;qc eF{YO K=4;J aY Ze,bj Ze,aI,hw Ze,target Ze Ze,bN Ze;J q,cB[K]Ze,qt[K]Yt cL Yu{Zw<bN Za Z3 zt j=target Za Zg zE bj Zd==aI)Z;zG aY Zd){aY Zd YG I qo zu Zw<bN Za Z3 zt j=target Za Zg zE bj Zd==aI)Z;bj Zd=aI zE cL(aY Zd)){aY Zd YG I qo zu I Y;}qf gq(qf){zC{aY Za=hw Za=bN Za zf zF=i ZX j zc j){zq zp Za,y=zp Zd zE aJ Zc Zf||Zb r<=V Zf.l)target Za[bN Za++]=j zu za i=n;i Yc i){++aI;cL(i zm q YT zb aY Za)hw[aY Za]YG qx++q Zi q>K||q<2 zh q YT zG aY Za){qt[q]zf zF YG j;j=hw Zd)cB[q][++qt[q]]=zp Zd ze q;}I qo zu qc hK{qT fI=qw char;qv X fj=-1e90;YO aB=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J gr[4][4]Ze,qr[4]Ze,cR[4]Ze,beg Ze,L Ze,H Ze;J jx Ze Ze,b2 Ze Ze,aI Ze Ze,fs Ze,qD[4][4]Ze,qB[4][4]Ze Y0 ju{J r zz m zz c zf unique_ptr<X[]>eW;unique_ptr<J[]>eh;unique_ptr<fI[]>trace;qs reserve(J a,J b,J t){zb r<a)eW.qH(),eW.qH(new X[r=a])zE m<b)eh.qH(),eh.qH(new J[m=b])Zi c<t)trace.qH(),trace.qH(new fI[c=t]zm}dQ;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hA,aw,iu,used;qg X ca(Ys k,J y){I co*(zV O Za[d Za]-O Za Zg)*V Zf.p-zV P Za[d Za]-P Za Zg)*V Zf.o zm qs iy(J d4 zt id[]={0,1,2,3};ZH eF::q zd zD<i zI zb eF::qt[id Za]>eF::qt[id Zd])swap(id Za,id Zd);
ZH 4 zd{d Za=i<eF::q?eF::qt[id Za]:0 zH u zo u<=d Za ze u){J y=x Za Zk=eF::cB[id Za]Zk;ch Zf YG r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZH 4 zd{za u zo u<=d Za ze u Yl x Za Zk;lo Za Zk zj V Zf.l,lo Za[u-1]zX Yj 4 zI gr Za Zd Zk=gr Za Zd[u-1]zH p:V Zf.aW)gr Za[ch[p]]Zk zj gr Za[ch[p]]Zk,r[p]zm hi Za[d Za]=n zH u=d Za;u Yc u)hi Za[u-1]zM V[x Za Zk].r,hi Za Zk)ZI}J m YT{J y=zp Za;fs Zf=i zE ch Zf)beg[++m]YG}beg[m+1]=n ZX zY<4 ze j zt k Zo u zf u<=d Zd ze u){zb u>d4)lo Zd Zk zj lo Zd Zk,fs[x Zd[u-d4]])zE u+d4<d Zd)hi Zd Zk zM hi Zd Zk,fs[x Zd[u+d4+1]]-1)Z8(k<d Zl&&gr Zl Zd[k+1]<=u)++k;qr Zd Zk=gr Zd Zl Zk;cR Zd Zk=k zu za zl<4 zd zY<4 zI zb i!=j zt a zz b Zo u zf u<=d Za ze u){qj(a<=d Zd&&(hi Zd Yh<lo Za Zk||a<gr Za Zd Zk))++a Z8(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&gr Zd Za[b+1]<=u)++b;qD Za Zd Zk=a;qB Za Zd Zk=b zu J l zz h zf zB<=m zd{qj(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Z8(l<d Zl&&hi Zl[l]-l<i)++l;L Za zj l,beg[max(0,i-d4)]-i);H Za zM h,beg[zg m,i+d4)+1]-1-i zm X g zj 1,Ye g);co=g*bg Yb an ZD(J u,J v){I E Zk[v].g-zv g*E Zk[v].e;}Zu v zo v zc v){X qU=an(x[ch[v]][r[v]-1],v)zH u zf u zc u)w Zk[v]=an(u,v)-qU;}za u zf u zc u)Zw<=d Zl Z3){a Zk Zg=w[x Zl Zg]Zk;b Zk Zg=w Zk[x Zl Zg];z Zk Zg=ca(0,k,u zm}qT D2[[gnu::vector_size(16)]]=X;qT I2[[gnu::vector_size(16)]]=YW;qg D2 load(qa X*p){D2 v;qR(&v,p,16);I v;}qg I2 f8(qa ll*p){I2 v;qR(&v,p,16);I v;}qg qs store(qs*p,Zr v){qR(p,&v,16 zm qg D2 mx(D2 x,D2 y){I x>y?x:y;}
X bn(J d4,am&YQ zQ aw=iu=used=hA zf zG eF::gq(Y)||eF::q>4){hA=2;I fj;}iy(d4);J K=d Zl Zp A=d[1]Zp B=d[2]Zp C=d[3]Zp sz=B*C*K;dQ.reserve(4*sz,A*B*C,zg aB,A*sz zx X*eW=dQ.eW.get zn J*eh=dQ.eh.get zn fI*trace=dQ.trace.get zn qV(aI,-1,qE aI);J v[4]Yi dk[]={0,0,C,1}zH&u=v[1];u<A ze u)za v2=qD[1][2]Zk;v2<=qB[1][2]Zk ze v2){v[2]=v2 Zu v3 zj qD[1][3]Zk,qD[2][3][v2]),e zM qB[1][3]Zk,qB[2][3][v2]);v3<=e ze v3){zG(iu++&1023)Yy>=qm){hA zo I fj;}v[3]=v3;J h=u+v2+v3;J l=L ZS,p=H ZS,id=v2*C+v3 Zu zl<4 zd{J j=v Za;l zj l,max(qr Za Zd,lo Za Zd-h zx p zM p,zg cR Za Zd,hi Za Zd-h)Ym l>p)Z zE aw+p-l+1>aB){hA=3;I fj;}eh[u*B*C+id]=aw-l;fI*ig=trace+aw;aw+=p-l+1 Zy hz Ze;qV(hz+l,0,(p-l zX*qE(ll zx X*gt=eW+id*K;J qQ[]={0,x[1]Zk,x[2][v2],x[3][v3]}zH zl<4 zd{X*bX=gt+i*sz ZQ v Za){fill(bX+l,bX+p Zp fj)ZQ h)bX Zl zf Z;}J j=v2-(i==2),k=v3-(i==3)Zi aI Zd Zg!=u-(i==1)){fill(bX+l,bX+p Zp fj);Z;}J ll zj l,jx Zd Zg),rr zM p,b2 Zd Zg)Zi ll>rr){fill(bX+l,bX+p Zp fj);Z;}fill(bX+l,bX+ll,fj);fill(bX+rr Zp bX+p Zp fj);J y=qQ Za;X f Zo c zo c<i ze c)f+=ca(c,v[c],y);X d1=i==1?0:w[qQ[1]]Zf,d2=i==2?0:w[qQ[2]]Zf,d3=i==3?0:w[qQ[3]]Zf;X*gC=gt-dk Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gC+k)+load(a Zf+k),e1=load(gC+sz+k)+d1,e2=load(gC+2*sz+k)+d2,e3=load(gC+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bX+k,e+load(z Zf+k)+f);store(hz+k,f8(hz+k)|(t<<(i*2))zm za k=k0;k<=rr Z3){
X e0=gC Zg+a Zf Zg,e1=gC[sz+k]+d1,e2=gC[2*sz+k]+d2,e3=gC[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zx bX Zg zj p0,p1)+z Zf Zg+f;hz Zg|=t<<(i*2 zm}gt[l]=h?fj:0.;ig Zl=hz[l]zH k=l ZX k<=p Z3){X e0=gt[Yq],e1=gt[sz+Yq]+b[qQ[1]]Zg,e2=gt[2*sz+Yq]+b[qQ[2]]Zg,e3=gt[3*sz+Yq]+b[qQ[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ig[k-l]=hz Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zx gt Zg zj p0,p1 zm++used;aI[v2][v3]=u;jx[v2][v3]=l;b2[v2][v3]=p zu X ag=fj;J h=ZI ZH 4 zd zb eW[(i zX*sz-1]>ag)ag=eW[(i zX*sz-1],h=i zE h<0){hA=4;I fj;}ZH 4 zd v Za=d Za;out=qn zH t=n;t Yc t zt where=eh[(v[1]*B+v[2])*C+v[3]]+v Zl;
#line 473 "CounterKeel-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Ye g),jg=Zq g-Ye g-co*(Zq c-Ye c)-g*zv(Zq e-Ye e);I jg zu qc hK{J cn=8,dE,fE,all;X iB,d7 Yt iA(zt cH[4],c YT{zq ag.a Za,j zf for(;j<c ze j zt z=cH Zd zE aJ Z2 Zc||V Z2.r<=Zb l zS}zb j==c zJ c==4 zh cH[c++]=x zu zy}qs eB(zQ X qr=zi zE qr+.01>=qm||!iA())I;qn=ag;zG eF::gq(Y))I;J aw zo ZH eF::q zd aw*=eF::qt Za ZX J d4=aw<(qm-qr)*25.e6?n:zg n,cn);J dD zf ZH 20&&dD<2 Yy+.005<qm zd{am out;X aK=bn(d4,YQ qm-.003)zE hA)qk ze dE;all+=d4==n Zi aK>1.e-8&&Zq c<=B&&Zq qi()>ae zW){X a6=ae;qn=out;qM()ze fE;dD zf d7 YN(Q+100000.*(n-1)ZK{zb d4==n zS d4 zM n,d4*2)ze dD zu iB=zi-qr zu qc bR{qT Bits=Zx;X qi(ll c,J g,J r){I(g==0&&n>1?-60.:log((X)max(1,g)))-c*bg-zv r;}qf fD(am&p){Bits used;zC{zq p.a Za zE x<1||x>n||used Zc||Zb l>i||Zb r<i||(b6 Zc&~used).any()zh used zA x zm I p.c<=B;}}qc b4{YO M=10,T=ZE M Y0 iT{J a,b,o,p,qr,l,r;}Y0 bV{ll c;J g,r,cy;}Y0 hO{J cy,v;}Y0 hE{J m zz L[M],R[M],bh[M],dn[M];iT q[M];aN aK[M][M]Zy a3,ee[M][M];J di,dj,i5[M+1]Zy O[T],P[T],cd[T],hP;J bY[M],qy[M+1];};J hk,cb,fX,iG,cQ,fF,hT;X aD,de Yt iz(hE&d,Zs a,ZY aV,J qP){ZZ m=d.m=aV.qt Zj m<2||m>M Yv a8 Ze,qA Ze,fn Ze Yi dZ Ze zT fill(a8,a8+N,-1);ZH m zd{J t=aV Za zE t<1||t+qP-1>n||(i&&aV[ZR]+qP>t)zh zq Z0 Zh,y=Z0[t+qP-1];a8 Zc=a8 Zf YG d.q Za={x,y,Zb o+(qP>1?V Zf.o:0),Zb p+(qP>1?V Zf.p:0),t,max(Zb l,V Zf.l-qP zX,zg Zb r,V Zf.r-qP zX};d.dn Za=i&&aV[ZR]+qP==t;}
ZP zt z=Z0 Zd;qA Z2=j Yt fixed=a8 Z2<0;fn Zd=fn[Z4]+(fixed?V Z2.o:0);dZ Zd=dZ[Z4]+(fixed?V Z2.p:0);}d.a3=a.c;d.di=a.g;d.dj=a.e;d.hP Zo x zf x<m ze x){ZC u=d.q Zc;J l=u.l,r=u.r,hx Zo z zo z zc z)zb a8 Z2<0){zb b6[u.a]Z2||b6[u.b]Z2)l zj l,qA Z2 zX Zi aJ[u.a]Z2||aJ[u.b]Z2)r zM r,qA Z2-qP);}Yo a8 Z2!=x&&(b6[u.a]Z2||b6[u.b]Z2))hx|=ZE a8 Z2;d.bh Zc=hx;d.L Zc=l;d.R Zc=r;d.hP+=u.p Zu k zf k<m Z3){ZZ t=aV Zg;d.ee Zg Zc=zV fn[t-1])*u.p+zV dZ[n]-dZ[t+qP-1])*u.o;d.aK Zg Zc={0,0};zG d.dn Zg)d.aK Zg Zc=d.aK Zg Zc+E[Z0[t-1]][u.a]Zi k+1==m||!d.dn[k+1])d.aK Zg Zc=d.aK Zg Zc+E[u.b][Z0[t+qP]]Zi l<=t&&t<=r)d.bY Zg|=ZE x;}d.a3-=d.ee Zc Zc;d.di-=d.aK Zc Zc.g;d.dj-=d.aK Zc Zc.e Zi d.dn Zc){qd e=E[d.q[x-1].b][u.a];d.di-=e.g;d.dj-=e.e;}ZT zf y<x ze y)d.a3-=zV d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cd Zl zf ZZ gH=(ZE m)-1 Zu qy zo qy<=gH ze qy){zq zk(qw)qy),k=qy^(ZE x);ZC u=d.q Zc;d.O[qy]=d.O Zg+u.o;d.P[qy]=d.P Zg+u.p;d.cd[qy]=d.cd Zg Zu v=k;v;v&=v-1){Zr y=d.q[zk(qw)v)];d.cd[qy]+=zg zV u.o)*y.p,zV y.o)*u.p zm}I d.a3>=0&&d.di>=0&&d.dj Z1}qf cC(qa bV&a,qa bV&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf du(ZU bV>&v,bV a,J aB){for(Zr b:v)zb cC(b,a)){++cQ;I Y;}size_t n zf for(Zr b:v)zG cC(a,b))v[n++]=b;v.resize(n)Zi aB>0&&n>=size_t(aB)){qd key=[](qa bV&q)->X{I.000015*q.g-zv q.r-q.c*bg;}Yb it=min_element(v zw v zN[&](qd x,qd y){I key(x)<key(y zm)Zi key(*it)>=key(a)){++hT;I Y;}*it=v.back zn v.pop_back()ze hT;}zy}
qf bn(am&YQ Zs a,ZY aV,X qm,J aB,J qP=2){qa X qr=zi zE qm-qr<.003 zh hE d{}ZQ iz(d,a,aV,qP))I Y ze hk;ZZ m=d.m,gH=(ZE m)ZI ZU ZU bV>>h((ZE m)*m);ZU hO>aZ{{0,-1}};aZ.reserve(4096);X qU=a Zv,ag=qU;J bM zf bV cN{}Yb push ZD(J qy,J x,bV q){zb qy==gH){X cG=bR::qi(q.c,q.g,q.r)zE cG<=ag zW)I;ag=cG;bM=aZ.qt zn aZ.qe({q.cy,x});cN=q;}qx{ZC hU=h[qy*m+x]ZQ du(hU,q,aB))I;aZ.qe({q.cy,x});q.cy=J(aZ zr)ZI hU.qe(q);}}Zy c8[M][M+1]zT zD<m zI{c8 Zd YZ=ZV 55 zH k=m ZI k Z1--k)c8 Zd Zg=(d.bY Zg&(ZE j))?zg d.ee Zg Zd,c8 Zd[k+1]):c8 Zd[k+1];}qd e9 ZD(J qy,J k,J y,J x,J rem,bV v){qd e=d.aK Zg Zc zE k&&d.dn Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ee Zg Zc+d.O[qy]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zy lower=d.cd[rem]+(d.O[qy]+d.q Zc.o)*d.P[rem]Zu d0=rem;d0;d0&=d0-1){lower+=c8[zk(qw)d0)][k+1]zE v.c+lower>B)I;}zb v.c+lower<=B){++iG;push(gH^rem,x,v zm}Zu x zf x<m ze x)zb(d.bY Zl&(ZE x))&&!d.bh Zc)e9(0,0,0,x,gH^(ZE x),{d.a3,d.di,d.dj,0})Yt fG=qo Zu qy zo qy<gH ze qy){zb zi>=qm||aZ zr>195000){fG=Y;qk;}J qD=d.bY[zs(qw)qy)]&~qy,k=zs(qw)qy)ZQ qD)Z;++fX Zu i=qD;i;i&=ZR){zq zk(qw)i)zE d.bh Zc&~qy)Z;ZZ rem=gH^(qy|(ZE x zx za b=qy;b;b&=b-1){J y=zk(qw)b);for(qd v:h[qy*m+y])e9(qy,k,y,x,rem,v);}}}cb+=fG;aD+=zi-qr;zG bM zh out=a Zu i=m ZI i Z1--i){zG bM zh qa qd z=aZ[bM];qa qd q=d.q[z.v];Zq a[aV Za]=YL zE qP>1)Zq a[aV Za+1]=q.b;bM=z.cy;}Zq qK Zj bM||Zq c!=cN.c||Zq g!=cN.g||Zq e!=cN.r||!bR::fD(out)zh++fF;de zj de,ag-qU);zy}}qc eg{
YO gM=11 Y0 hB{J to;float aq;}Y0 gI{J n;J a[9];X v;}Y0 dN{zP at;X aq;};J eX,ey,e8,gY,f3,fB,fK;X aD,de;X qi(X G,ll ca,qa aN&e){I e.g-G*(bg*ca+zv e.e zm ZU dN>gU(Zs a,J cc,X bw){qa X G zj 1,a.g),i7=cc==0?.88:cc==1?.23:1.41;J P Ze Yi O Ze zT za k zo k zc k){zq Z0 Zg;P Zg=P[Yq]+Zb p;O Zg=O[Yq]+Zb o;}ZU pair<float,J>>qS;array<ZU hB>,N>dO Yb bz ZD(Ys j){qa zq Z0 Za,y=Z0 Zd Zy o=O[Z4],p=P[n]-P Zd Zi i<j)o-=Zb o;qx p-=Zb p Zy gN=zV O[ZR])*Zb p+zV P[n]-P Za)*Zb o;I o*Zb p+p*Zb o-gN;};zC{zG(i&7)Yy>=bw zS qa zq Z0 Za;qa qd a6=E[Z0[ZR]]Zc+E Zc[Z0[i+1]];ZU hB>v;zF=Zb l;j<=Zb r zI zb abs(i-j)>1){ZZ l=Z0[Z4],r=Z0[j+1],y=Z0 Zd;qa qf a0=l&&aJ Zc[l],b0=r&&b6 Zc[r]Zi(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Z;qa qd e=E[l]Zc+E Zc[r]-a6;X aq=qi(G,bz(i,j),e)+(1-i7)*G*bg*bz(i,j)-14500.*(a0+b0);aq+=cc==1?45.*zg 70,abs(i-j)):20.*zg 25,abs(i-j ZJ aq>-45000.)v.qe({j,float(aq)});}qd eS=[](qd a,qd b){I a.aq>b.aq;}Zi v zr>gM){qF(v zw v.qu()+gM,v zN eS);v.resize(gM zm zG v zR){sort(v zw v zN eS);qS ZW(-v Zl.aq,i);dO Za=qO(v zm}J fc zM 27,J(qS zr ZJ J(qS zr)>fc)qF(qS zw qS.qu()+fc,qS.qm(zx qS.resize(fc);sort(qS zw qS.qm(zx ZU dN>YQ a6 Yb du ZD(qa gI&b,X cG){zP at(b.a,b.a+b.n);sort(at zw at.qm(zx cG+=480.*b.n;for(ZC u:a6)zb u.at==at){u.aq zj u.aq,cG);I;}a6.qe({qO(at),cG});}Yb cmp=[](qd a,qd b){I a.v>b.v;};for(qd[_,u]:qS)zb zi<bw){ZU gI>aS{{1,{u},0.}},qp;float ji=-95000.f;
za d zo d<=7&&!aS zR Yy<bw ze d){qp Zz for(Zr b:aS)for(qd[j,aq]:dO[b.a[d-1]]){zb j==u&&d>=3){++gY;du(b,b.v+aq);Z;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<ji)Z;gI v=b;v.a Yr=j;v.n=d ZX v.v+=aq;qp.qe(v)ze e8;}zb qp zr>11){qF(qp zw qp.qu()+11,qp zN cmp);qp.resize(11 zm aS.swap(qp);}}qd qA=[](Zr a,Zr b){I a.aq>b.aq;};sort(a6 zw a6 zN qA);ZZ b2=min<J>(17,a6 zr);f3+=a6.qt zn ZH b2 zd{zb zi>=bw zS zb i<8)Zq qe(a6 Za);zF=i ZX j<b2 zI{zP v;set_union(a6 Za.at zw a6 Za.at zN a6 Zd.at zw a6 Zd.at zN back_inserter(v ZJ v zr<5||v zr>b4::M||v==a6 Za.at||v==a6 Zd.at)Z Yt dup=Y;for(Zr z:out)zb z.at==v){dup ZL qk;}zG dup)Zq qe({qO(v),.56*(a6 Za.aq+a6 Zd.aq)+2500.})Zi out zr>=27 zS}zb out zr>=27 zS}sort(out zw out zN qA);I out;}qf eB(am&YQ Zs a,J cc,zQ qa X qr=zi zE n<31||qm-qr<.025 zh++eX Yb a4=gU(a,cc,zg qm-.010,qr+.047 ZJ a4 zR)I Y ze ey;am ag=a Yt good=Y;J k zf for(ZC[v,r]:a4){zb zi+.004>=qm||k>=10)qk Z3 ze fB;am p zE b4::bn(p,a,v,zg qm,zi+.018),19,1)&&p Zv>ag Zv zW){ag=p;good=qo ze fK;}}aD+=zi-qr;zG good zh out=ag;de zj de,ag Zv-a.qi(zx zy}}qc b5{YO iN=6 Y0 cv{J i zz j zz k zz eZ zz e4 YU an zf aN g{};X qA=-1e90;}Y0 iQ{cv a[iN];J n zf};J ij,cb,gl,iE,dG,fl,de,gw;YW fB,cE,rej;X aK,aD;qs qz(iQ&b,cv x){J k zM b.n,iN-1)zE b.n==iN&&x.qA<=b.a Zg.qA)I Z8(k&&x.qA>b.a[Yq].qA)b.a Zg=b.a[Yq],--k;b.a Zg=x;b.n zM iN,b.n zX;}
aN qD(Zs a,Ys j){I E[Z0[ZR]][Z0 Zd]-E[Z0[ZR]][Z0 Za];}aN qB(Zs a,Ys j,J w){I E[Z0[j+w-1]][Z0[i+w]]-E[Z0[i+w-1]][Z0[i+w]];}cv fQ(Zs a,qa ll*O,qa ll*P,Ys j,J w){ll q=O[i+w-1]-O[ZR],r=O[j+w-1]-O[Z4],p=P[i+w-1]-P[ZR],s=P[j+w-1]-P[Z4]Zy ca=(r-q)*(P[Z4]-P[i+w-1])+(p-s)*(O[Z4]-O[i+w-1])+r*p-q*s;aN e=qD(a,i,j)+qB(a,i,j,w)+qD(a,j,i)+qB(a,j,i,w);I{i,j,w,J(r-q),J(s-p),ca,e};}qf fR(cv a,cv b){za i:{a.i,a.j})zF:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zy I Y;}pair<ll,aN>h9(Zs a,cv x,cv y){ll c=x.an+y.an;aN e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Yb hX ZD(J a0,J a1,J b0,J b1){I E[Z0[a1]][Z0[b1]]-E[Z0[a1]][Z0[b0]]-E[Z0[a0]][Z0[b1]]+E[Z0[a0]][Z0[b0]];}Zu p zf p<2 ze p)za q zf q<2 ze q){ZZ i=L[p],j=R[q],sign=(p==q?1:-1)Zi i<j){c+=zV sign*x.eZ)*y.e4 Zi i+x.k==j)e=e+hX(i+x.Yq,L[p^1]+x.Yq,j,R[q^1]);}qx{c+=zV sign*y.eZ)*x.e4 Zi j+y.k==i)e=e+hX(j+y.Yq,R[q^1]+y.Yq,i,L[p^1]);}}I{c,e};}X aq(ll t,J g,J r){I(g?log(X(g)):-60.)-t*bg-zv r;}qf eB(am&YQ Zs a,X bw){zb n<24||zi+.009>=bw zh++ij;qa X t=zi,cJ=t+.70*(bw-t),fi zj 1,a.g),hy=zv fi,pay=fi*bg Yb L=Ya>>(),R=Ya>>zn ll O Ze{},P Ze{};zC{O Za=O[ZR]+V[Z0 Za].o;P Za=P[ZR]+V[Z0 Za].p;}qd bF ZD(aN e){I e.g-hy*e.e;}Zu w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zi>=cJ)Z;J l Ze,r Ze;Zx dY Ze,df Ze Zu zl+w-1 zc i){l Za zo r Za=n-w ZX zD<w zI{zq Z0[i+j];l Za zj l Za,Zb l-j);r Za zM r Za,Zb r-j);
dY Za zA x);df Za|=b6 Zc;}}za zl+w*2 zc i){zb(i&7)==0 Yy>=cJ zS J z=w>=5?1:0;zF zj i+w Zp l Za);j<=r Za zI{zb i<l Zd||i>r Zd||(df Zd&dY Za).any())Z;++fB;cv q=fQ(a,O,P,i,j,w);X v=bF(q.g)-pay*q.an;q.qA=v-bF(qD(a,i,j zx qz((*L)Za Z2,q);q.qA=v-bF(qD(a,j,i zx qz((*L)Zd Z2,q);q.qA=v-bF(qB(a,i,j,w zx qz((*R)[i+w-1]Z2,q);q.qA=v-bF(qB(a,j,i,w zx qz((*R)[j+w-1]Z2,q);}}}X a6=a Zv,ag=a6 zW Yt fF=Y Zu k zo k<n Z3){zb(k&7)==0 Yy+.0007>=bw zS for(ZC a0:(*R)Zg)for(ZC a1:(*L)[k+1])ZH a0.n zd zD<a1.n zI{cv x=a0.a Za,y=a1.a Zd Zi fR(x,y))Z;++cE Yb[ca,e]=h9(a,x,y);qa ll c=a.c+ca Zi c>B)Z;qa qf m0=a.c+x.an>B||aq(a.c+x.an,a.g+x.g.g,a.e+x.g.e)<a6 zW;qa qf m1=a.c+y.an>B||aq(a.c+y.an,a.g+y.g.g,a.e+y.g.e)<a6 zW;zG m0&&!m1)Z;qa X v=aq(c,a.g+e.g,a.e+e.e)zE v<=ag)Z;am q=a Yb iD ZD(cv z){ZH z.k zd swap(YL[z.i+i],YL[z.j+i]zm;iD(x);iD(y);q.qK Zj q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Z;}Zx bj Yt ct ZL zC{zq YL Za zE Zb l>i||Zb r<i||(b6 Zc&~bj).any()){ct=Y;qk;}bj zA x);}zG ct)Z;ZZ width zj x.k,y.k);de zj de,width);gw zj gw,2*(x.k+y.k zx dG+=m0&&m1;fl+=a.c+x.an>B||a.c+y.an>B;ag=v;out=q;fF ZL}}++cb Zi fF){++gl;aK zj aK,ag-a6 zm aD+=zi-t;I fF;}}

qc c4{
#ifndef COUNTER_KIND
#define COUNTER_KIND 2
#endif
qX YO gR=16,bO=7,dp=2,c9=gR*bO*dp Y0 gm{short l zz m zz r YU ca zf J aK zz eA zf X key=-1.e90;};J F Ze Ze,ia[10]Ze,ib[10]Ze,g7 Ze,ix Ze,po Ze,pp Ze;gm er[gR][bO][dp],bD[c9];J eX zz fE zz gc zz fW zz cP zz eV zz f0 zz g0 YU as zz dB zz g5 zz ic zf X aD=0.,eo=0.;X Vg(Zs b,ll c,J g,J e zt q=b.g+g zE q<=0)I-1.e90;I log(X(q))-(b.c+c)*bg-zv(b.e+e zm qf hV(Zs p zt at Ze={}zH k zo k zc k Yl p.a Zg zE y<=0||y>n||at Zf||k<V Zf.l||k>V Zf.r zh za z:V Zf.aW)zG at Z2 zh at Zf=k;}zy}qs init(Zs b){zZ qV(F Za,0,(n zX*qE(J zx zC{zq b.a Za;ix Zc YG po Za=po[ZR]+Zb o;pp Za=pp[ZR]+Zb p;ia Zl Za=i-Zb l;ib Zl Za=Zb r-i;g7 Za=i<=1?0:g7[i/2]ZX}zC zF:V[b.a Za]ZN)++F Za[ix Zd]Zu zl zc i zt s zf ZP){s+=F Za Zd;F Za Zd=s+F[ZR]Zd zu za k zo(ZE k)zc k)zY+(ZE k)-1 zc j){ia Zg Zd zM ia[Yq]Zd,ia[Yq][j+(ZE(Yq))]);ib Zg Zd zM ib[Yq]Zd,ib[Yq][j+(ZE(Yq))]zm for(ZC u:er)for(ZC v:u)for(ZC t:v)t=gm zn}J dg(ZZ a[10]Ze,J l,J r zt k=g7[r-l+1];I zg a Zg[l],a Zg[r-(ZE k)+1]zm qs jD(am&q,qa gm&v){rotate(YL+v.l Zp YL+v.m Zp YL+v.r+1 zm qf eB(am&YQ Zs b,X cJ,J ck=COUNTER_KIND){zb b.c>B||b.g<=0||n<6||zi+.0006>=cJ zh X st=zi;J rep=++eX;init(b);X iv=1./b.g;X aP=b Zv,bv=aP;gm qD,qB;qa X hc[bO]={0.,.25,.65,1.,1.8,4.,18.};ZZ h6[]={1,2,3,5,8,13,21,34,55,89}Zu l zf l+1<n;l++){zG(l&15)Yy+.00022>=cJ){++f0;qk;}J bl=l*gR/n Zu ai zf ai<10;ai++)za bi zf bi<10;bi++zJ ai>4&&bi>4)Z;J m=l+h6[ai],r=m+h6[bi]zE r>n)Z ze as;
zb dg(ib,l Zp m)<r-m||dg(ia,m Zp r)<m-l||F YZ[r]-F[l][r]-F YZ YZ+F[l]YZ)Z ze dB Zy dc=ZF[r]-po YZ)*(pp YZ-pp[l])-ZF YZ-po[l])*(pp[r]-pp YZ);J*p=(J*)b.a;aN v=E[p[l]][p[m+1]]+E[p[r]][p[l+1]]+E[p YZ][p[r+1]]-E[p[l]][p[l+1]]-E[p YZ][p[m+1]]-E[p[r]][p[r+1]];gm h{(short)l,(short)m,(short)r,dc,v.g,v.e,0.};X u=v.g*iv-zv v.e Zi b.c+dc<=B){X x=Vg(b,dc,v.g,v.e)zE x>bv zW){bv=x;qD=h zu Zw<bO Z3){ZC eR=er[bl]Zg;X key=k+1==bO?-X(dc)*bg+.002*u:u-hc Zg*dc*bg Zi key<=eR[dp-1].key)Z;h.key=key;J cz=dp ZI qj(cz&&key>eR[cz-1].key){eR[cz]=eR[cz-1]Yc cz;}eR[cz]=h;}}}zb ck!=3)aP=bv;qx qD=gm zn J es zf for(ZC g:er)for(ZC v:g)for(Zr x:v)zb x.r){qf dup=Y;zF zj es-bO*dp,0);j<es zI zb bD Zd.l==x.l&&bD Zd.m==x.m&&bD Zd.r==x.r){dup ZL qk;}zG dup)bD[es++]=x;}g5+=es Zi ck!=1)ZH es Z9){zG(i&15)Yy+.00015>=cJ){++f0;qk;}qa gm&a=bD Za;zF=i ZX j<es YH){qa gm&h=bD Zd;zG(a.r<h.l||h.r<a.l))Z Zy f=a.ca+h.ca zE b.c+f>B)Z ze ic Zi ck==3&&b.c+a.ca<=B&&b.c+h.ca<=B)Z;X val=Vg(b,f,a.aK+h.aK,a.eA+h.eA)Zi val>aP zW){aP=val;qD=a;qB=h;}}}qf aC=aP>b Zv zW&&qD.r Zi aC){out=b;jD(YQ qD)zE qB.r)jD(YQ qB);Zq qK zn ll cf=b.c+qD.ca+qB.ca;J cg=b.g+qD.aK+qB.aK,ce=b.e+qD.eA+qB.eA Zi Zq c!=cf||Zq g!=cg||Zq e!=ce||Zq c>B||!hV(out)){++g0;aC=Y;}zb aC){++fE;eo+=Zq qi()-b.qi Zj qB.r){++fW;cP+=b.c+qD.ca>B||b.c+qB.ca>B;eV+=Vg(b,qD.ca,qD.aK,qD.eA)<=b Zv&&Vg(b,qB.ca,qB.aK,qB.eA)<=b.qi(ZK++gc;}}aD+=zi-st;I aC;}}

qs fP(X qm zJ zi>=qm)I;qn=ag;Yp h3 zn b3::init zn ZH 4096 zd{cF Za=-log(-log((i+.5)/4096. zx cF[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qr=zi,dw=h2 Yx;zZ aM[zp Za]=W[zp Za][Yz];J aC zz bZ YU ff zz jr zz iC zz jj zz aI zf X aS=qr Z8(qo){zb(eY&15)==0||as-aI>=250000){aS=zi;aI=as;}zb aS>=qm)I;X ad=ZA qX J cM zf zb cM<4&&ad>.22+.20*cM&&qm-aS>.09){++cM;am z Zi c4::eB(z,ag,zg qm-.012,aS+.016))&&z Zv>ae zW){
#ifndef COUNTER_SHELF
qn=z;qM zn Yp zB<=n Z9)aM[zp Za]=W[zp Za][Yz];
#endif
}ZG)I;ad=ZA}qX qf gG=Y;zG gG&&ad>.38&&n>=39&&qm-aS>.27){gG ZL am q Zi eg::eB(q,ag,0,zg qm-.084,aS+.164))&&q Zv>ae zW){qn=q;qM zn Yp zD zc j)aM[zp Zd]=W[zp Zd][zp[j+1]];}ZG)I;ad=ZA}qX qf fm=Y;zG fm&&ad>.60&&n>=31&&qm-aS>.29){fm ZL am q Yt got=b5::eB(q,ag,zg qm-.14,aS+.107 zx
#ifndef SEAM_BLOCKS_KEEP
zb got&&q Zv>ae zW){qn=q;qM()ze b5::iE;Yp Zw zc k)aM[zp Zg]=W[zp Zg][zp[k+1]];}
#endif
ZG)I;ad=ZA}dt::fO(ad)zE dt::bu&&ad>=dt::f0){am current=qn;X a6=ae;hK::eB(qm);dt::final(qm);qn=ae>a6+1e-12?ag:current;Yp zZ aM[zp Za]=W[zp Za][Yz];dt::bu zf ZG)I;ad=(aS-qr)/(qm-qr zm eJ r{};r.ac=aU(n zX;J jq=(em&2)?aU(gj):3 Yj jq ze j zt d=aU(n zX Yb w=[](J k){I W[zp Zg][zp[k+1]];}zE w(d)<w(r.ac))r.ac=d;}++eY;J lo=n,hi zf J b9=(em&2)?i2+aU(hW):4+aU(14);cK aZ[64];zU hC dy;copy_n(zU io,2,zU bx)Yb cS ZD(J e){zq zp[e],y=zp[e+1];J*p=&W Zc Zf;dy.da(*p,-zU S*(1+zU aS)zm;X T=(em&1)?dw:aa*(h2*(1.-ad)+.006*ad);am er,ha=qn;X g9=qn Zv,hg=ae;X dW=-1e100;J be zf au::fJ af{};YR hH wait{},d7{}Yt bJ=Y,dR=Y,jB=Y,ef=Y,contains=Y Yt c3=Y,bE=Y zH k zf k<b9 Z3){r.beta=(k+1==b9)?0.:iM+fC()*(iL-iM);r.eD=aa*i9*(1.-jh*ad)*fC zn r.dT=Ye g*bg;zU aS=k;r.cY(wait,k+2<b9,k);r.scan Zj k&&bt&&aZ[Yq].b==aZ[Yq].c&&zU bx Zl&&aU(100)<dJ){qd p=&aZ[Yq]Zi bt>1){bz<1>(r,p);bz<-1>(r,p ZK zb Z5 1)bz<1>(r,p);qx bz<-1>(r,p Ym aU(100)<eu&&((Z5 1)?bz<1>(r):bz<-1>(r)))++ek zE k)hN::je(r.ac,r.ap)Zi af.ct){qT qc au ze f4;X cO=af.aD+max(0.,r.ap)Yt back=cO+dC Yx<af.gO+hN::hS(af.bs)zE ck==2)back=back&&k<=2 Zi ck==3)back=back&&ad>.42 zE back){++ga;af.reverse(dy);wait=d7;bJ=jB;dR=ef Yc k;c3 ZL r.qO=af.other;r.qp=af.bs;r.ap=af.gO;r.qN=-1.e100 ze af.qh;}af.ct=Y;}zb r.ap<-1e10 zS X qC=Ye qi zn J f5=dy.used;zU aS=k;d7=wait;jB=bJ;ef=dR;bJ|=dR;cK q=r.qO;aZ Zg=q;q.g1 zn
cS(YL);cS(q.b);cS(q.d)zE q.b!=q.c)cS(q.c);lo zM lo,YL);hi zj hi,q.d);q.apply()ze eb Yb c1 ZD(J i zt&w=W[zp Za][Yz];dy.dF(w);aM[zp Za]=w;};c1(YL);c1(q.d);c1(YL+q.d-q.c)zE q.b!=q.c)c1(YL+q.d-q.b);qM zn r.ac=r.qp Zi(YR ck&1)&&k+1<b9)dR=wait.apply(q,r.ac);X val=Ye qi zn b3::sample(r.ac,val)Zi val>dW){er=qn;dW=val;be=k ZX bE=c3;contains=bJ zE c3)++au::fF;}zb au::ck&&af.qh<au::f1&&r.ap-r.qN<au::hl Yx&&k+1<b9){X aD=(val-qC)*ar zE aD<r.qN-au::gk Yx){af.a7=q;af.other=r.bp;af.qU=f5;af.aD=aD;af.bs=r.aF;af.gO=r.qN-au::hZ*r.eD*3.;af.ct=qo zu zb(eb&63)==0||as-aI>=250000){aS=zi;aI=as zE aS>=qm zS}zb em&4){X dh=(val-g9)*ar-zg 0,W[zp[r.ac]][zp[r.ac+1]])Zi(YR ck&4)&&k+1<b9)dh+=wait.hf Zj dh<-(iZ Yx+ei*T)&&!af.ct)qk zu dy.iK Zj b3::qh)b3::cR(b3::qh>=b9)ze bZ Zi be&&dW>g9+T/ar*g8[Z5 65535]){qn=er zE dW!=g9){++aC;jr+=be;}qx++jj Zi ae>hg){++ff zE contains)++YR f9 zE bE)++au::en zu qx{++iC;qn=ha;}zb(em&1)&&bZ>=fU){X target=i8*pow(1.-ad,fT)+eC;dw=qW(dw*exp(ea*(target-X(aC)/bZ)),.004 Yx,jp Yx);aC=bZ zf}zb(em&8)&&qn Zv<ae-24.*T/ar){qn=ag;lo zf hi=n;}zb hi>lo zJ(hi-lo)*12>n)Yp qx bG(lo Zp hi)Yn lo;i<=hi zd aM[zp Za]=W[zp Za][Yz];}b3::sync(zm}qc iR{qT qc dt;J cB Ze,dS Ze,d8 Ze,first Ze Ze,ht[gJ*8]Zy cX Ze,dE,aw,eQ,iJ;bL by Ze Y0 hM{ll qi;U qL;J aT,k;}ah[gJ*2];J gX(J t,qa bL&ao zt d=t ZI for(;;zt b=first Zh Yr,cs zf ZH 8 zd cs+=__builtin_popcountll(ao.a Za&by Zn.a Za);J qh=t-1-(b-d8 Zn)+cs zE qh==d8 Zn)I b zE qh<0||qh>=d)I 0;d=qh zu
qf bn(X qm,J aB,qf ay,ll bc){++dE;aX*av=GA,*qp=GB;aX&bH=av Zl;bH zT J qA Ze,l Ze,o Ze,p Ze,freq Ze zT zC{cB Za YG o Za=ay?V Za.p:V Za.o;p Za=ay?V Za.o:V Za.p;}sort(cB Zp cB+n Zp[&](Z6){J z=o Zc*p Zf-o Zf*p Zc;I z?z<0:x<y;});zZ{cnt Za zf bh Za zT qG Za zT by Za zT}U bo zz cq=479811351 Zy dX=dL;op Zl YT{zq cB Za;qA Zc YG dS Za=ay?YD Zb l:Zb r;l Za=ay?YD Zb r:Zb l;++freq[dS Za];qG[l Za]zA i);by[dS Za]zA i)ZQ(i&31))bH.aW[i/32]=bo;op Za=(U(p Zc)<<32)+o Zc;dX+=zV J(bo))*p Zc;bo+=op Za;cq^=cq<<13;cq^=cq>>7;cq^=cq<<17;bU Za=cq;bH YS zA i);bH.qL^=bU Za;}zC{zq cB Za;cX Za zf zY<i ze j Yl cB Zd zE dS Za<=l Zd||(ay?b6 Zc Zf:aJ Zc Zf))cX Za+=o Zc*p Zf-o Zf*p Zc;}dX+=cX Za;Zr qI=ay?Zb suc:Zb aW Zi qI zR)bH.aO zA i)YV qI){J j=qA Zf ZQ bh Za.cj(j)){bh Za zA j);ge Zd[cnt Zd++]=i zu freq Za+=freq[ZR];d8 Za=i-freq Za Yj 8 zI{qG Za.a Zd|=qG[ZR].a Zd;by Za.a Zd|=by[ZR].a Zd zu zb dX>bc zh za t=n;t Yc t)za d zf d zc d)first Zh Yr=d8 Zh<=d?t:first[t+1]Yr;ZB);table Zd Zg=table Zd[k&(Yq)]+(i<=n?op Za:0 zm J qh=1,sz=8 Z8(sz<8*aB)sz*=2;aH Zl.dc=dX zH zO zJ zK J eG YU dr=bc;qV(ht,0,sz*qE(J zx qd gz ZD(){++iJ;qF(ah,ah+aB,ah+eG,[](qa hM&a,qa hM&b){I a.qi==b.qi?a.qL<b.qL:a.qi<b.qi;});dr=ah[aB].qi;eG=aB;qV(ht,0,sz*qE(J zx zD<eG ze j zt u=ah Zd.qL&(sz-1)Z8(ht Zk)u=(u zX&(sz-1);ht Zk=j+1 zu zH g zf g<qh ze g){zG(g&63)&&zK ZC z=av[g];J b=gX(t,z YS)ze aw;ZH 8 zd{
U qy=z.aO.a Za&qG Zh.a Za&by Zn.a Za Z8(qy zt k=i YJ(qy);qy&=qy-1 ze eQ;U a=qC(z,k)Zy bB=zV J(op Zg))*J(a>>32)-zV J(a))*J(op Zg>>32)-cX Zg Zy v=aH[g].dc+bB zE v>dr)Z;U qL=z.qL^bU Zg;J u=qL&(sz-1)Z8(ht Zk){ZC a6=ah[ht Zk-1]zE a6.qL==qL){bL x=z YS,y=av[a6.aT]YS;x.gZ(k);y.gZ(a6.k);zG memcmp(&x,&y,qE x)zS}u=(u zX&(sz-1 zm zG ht Zk){ht Zk=++eG;ah[eG-1]={v,qL,g,k};}Yo v<ah[ht Zk-1].qi)ah[ht Zk-1]={v,qL,g,k}zE eG==aB*2)gz(zm}}zG eG zh zb eG>aB)gz zn qh=eG Yj eG zI{qd u=ah Zd;J k=u.k;cE Zh Zd=(u.aT<<9)|k;aH Zd.dc=u.qi;ZC y=qp Zd;y=av[u.aT];y.qL=u.qL;y YS.gZ(k);y.aO.gZ(k)zH d zf d<cnt Zg ze d){J v=ge Zg Yr ZQ y YS.aR(bh[v]))y.aO zA v zm za d=(k>>5)ZX d<=n/32 ze d)y.aW Yr-=op Zg;}swap(av,qp zm am q=qn Yn n,h zf i Yc i zt z=cE Za ZS;YL[ay?YD i:i]=cB[z&511];h=z>>9;}q.qK Zj q.c!=aH Zl.dc||q.c>bc zh qf bj Ze zT zC{zq YL Za ZQ x||x>n||bj Zc||Zb l>i||Zb r<i zh ZT:Zb aW)zG bj Zf zh bj Zc ZL}qn=q;qM zn zy}qs find(zQ za aB:{128,1024,4096})za r zf r<2 ze r){zb aj||zi>=qm)I;bn(qm,aB,r,aB==128?al.c:B zm}}qc iU{qT qc dt Yt ih(ZY p,J*qC,J*bT,X qm,am&res){YO Q=11;J n0=p zr,q zz l[Q]Yi a[Q]Ze,o[Q]Ze Yi cw Ze Yi aA Ze Yi db Ze[Q]zT U bQ[Q],he zo{qT qc eF zH zl<=n0 Z9){aY Za=hw Za=bN Za zf zF=i ZX j<=n0 YH)zb aJ[Yf[p[ZR]]][Yf[p[Z4]]])target Za[bN Za++]=j;}za i=n0;i Yc i)++aI,cL(i)zH zl<=n0 Z9)zb aY Za)hw[aY Za]=i Zu zl<=n0 Z9)zG aY Za zJ q==Q zh zF YG j;j=hw Zd Yl Yf[p[Z4]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Yi dX Ze,qS Ze zH k zf k<n0;k++){zb k)cw Zg=cw[Yq]+(p Zg!=p[Yq]zX zE k&&cw Zg!=cw[Yq])first[cw Zg]=k;aA[cw Zg]=k;zq Yf[p Zg];dX Zc zf qS Zc=n0 ZI qj(dX Zc<n0&&!b7[dX Zc].cj(x))dX Zc++Z8(qS Zc>=0&&!b7[qS Zc].cj(x))qS Zc--;}zb q<2 Yv m=cw[n0-1],D zz iO[Q][Q];ZH q Z9){bQ Za=he zE he>(~U(0))/(l Za zX zh he*=l Za ZX zD<i YH)iO Za Zd=D,D+=(l Za zX*(l Zd zX Zu k:p)ZT zf y<l Za;y++)zb b6[Yf Zg][a Za Zf])db[Yf Zg]Za=y ZX}qa ll fH=ZV 60 Zi zV D)*(m zX>1300000||m>12||zV n0 zX*D>4500000 Yv qU[Q],qP zf ZH q Z9)qU Za=qP,qP+=l Za ZX ZU ll>d((m zX*D),f((m zX*D),an(m*qP*q),mu(an zr)Zy hn Ze zT qd ds ZD(J b,Ys s,J j){I((b*qP+qU Za+s)*q+j zm Yb dk ZD(J k,Ys s,J j,J t Yl a Za[s];ZC x=V Zf Yt fail=db Zf Zd>t||max({s+t,dX Zf,first[cw Zg]})>zg{s+t+n0-l Za-l Zd,qS Zf,k});I 4000000000LL*fail+zV o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zV bT Zg)*x.o;}zH b zf b<m;b++){J v=aA Zn;J gp=bT[v]-bT[v+1],go=qC[v+1]-qC[v];ZH q Z9){ll x Zo z zo z<=l Za;z++){ZC u=V[a Za[z-1]];x+=zV gp)*u.o-zV go)*u.p Yj q YH)zb i!=j)an[ds(b,i,z,j)]=-x zu}J bu=m?20:0 Zu it zf it<=bu;it++){fill(d zw d zN fH);fill(f zw f zN fH);fill(mu zw mu zN fH)Zu zl<q Z9)zD<i YH zt w=l Zd Zp h=iO Za Zd;d[h+D*m+l Za*w+l Zd]=f ZS Zo b=m;b Z1 b--)za s=l Za;s Z1 s--)za t=l Zd;t Z1 t--zt r=h+D*b+s*w+t,k=aA Zn Zy&v=d[r]Zi b<m)v=d[r+D]+an[ds(b Yk)]+an[ds(b,j,t,i)]zE s<l Za)v zM v,d[r+w]+dk(k Yk,t zx
zb t<l Zd)v zM v,d[r+1]+dk(k,j,t,i,s)Ym it<bu)za b zf b<m;b++)ZO<=l Za;s++)za t zf t<=l Zd;t++){J r=h+D*b+s*w+t,k=aA Zn,u=ds(b Yk),v=ds(b,j,t,i)zE s<l Za)f[r+w]zM f[r+w],f[r]+dk(k Yk,t ZJ t<l Zd)f[r+1]zM f[r+1],f[r]+dk(k,j,t,i,s zx ll z=f[r]+an Zk+an[v];f[r+D]zM f[r+D],z);z+=d[r+D]-d ZS;mu Zk zM mu Zk,z);mu[v]zM mu[v],z Ym zK}za b=m ZI b Z1 b--zt c9=aA Zn ZX ZU ll>u(qP),cA((q zX*(c9 zX,fH),hm(cA);ZH q Z9)ZO<=l Za;s++){zD<q YH)zb j!=i)u[qU Za+s]-=an[ds(b Yk)];}J W=c9 ZX cA Zl=hm[q*W]Zo k zf k<q;k++)ZT zf y<=c9;y++zt a=k*W+y,z=(q-k)*W+y zE cA Yh!=fH)ZO<=zg l Zg,c9-y);s++)cA[a+W+s]zM cA[a+W+s],cA Yh+u[qU Zg+s])zE hm Z2!=fH)ZO<=zg l[q-1-k],c9-y);s++)hm[z-W+s]zM hm[z-W+s],hm Z2+u[qU[q-1-k]+s]zm hn Zn=hn[b+1]+cA[q*W+c9]zE it==bu)Z;ZH q Z9)ZO<=l Za;s++){ll h=fH Zu v zf v+s<=c9;v++)zb cA[i*W+v]!=fH&&hm[(i zX*W+c9-s-v]!=fH)h zM h,cA[i*W+v]+hm[(i zX*W+c9-s-v])zE h==fH)Z Zy hs=h+u[qU Za+s]-cA[q*W+c9]Yj q YH)zb i!=j)hs+=mu[ds(b Yk)]Yj q YH)zb i!=j){J k=ds(b Yk)Zy z=(hs/q-mu Zg)/(m zX;an Zg+=z zE abs(an Zg)>(ZV 45)zh}}}}ZU ll>().swap(f);ZU ll>().swap(d);ZU ll>iW((n0 zX*D)zH zl<q Z9)zD<i YH){J w=l Zd Zp h=iO Za Zd zH k=n0 ZI k Z1 k--zt b=cw Zg,ja=aA Zn==k&&b<m Zu s=l Za;s Z1 s--)za t=l Zd;t Z1 t--zt r=h+D*k+s*w+t Yb get ZD(Z6){I iW[D*(k zX+h+x*w+y]+(ja?an[ds(b,i,x,j)]+an[ds(b,j,y,i)]:0LL zm Zy z=get(s,t)Zi k==s+t+n0-l Za-l Zd)z+=4000000000000LL;
zb s<l Za&&b7 Zg.cj(a Za[s])&&db[a Za[s]]Zd<=t)z zM z,get(s Zp t)+dk(k Yk,t ZJ t<l Zd&&b7 Zg.cj(a Zd Zh)&&db[a Zd Zh]Za<=s)z zM z,get(s,t zX+dk(k,j,t,i,s zx iW[r]=z zu zb zK}ql bV{ll aD;U key;J qQ,aT;};ZU bV>bX={{0,0,0,-1}};J ht zM n0+2,19);zP index(ZE ht);ZU pair<ll,J>>cT={{0,0}};J eG zf qj(!cT zR){pop_heap(cT zw cT.qm(zx qd[f,g]=cT.back zn cT.pop_back Zj bX[g].qQ<0)Z;bX[g].qQ=~bX[g].qQ ZQ(++eG&255)&&zK bV qn=bX[g];J x[Q],k zz fi zf ZH q Z9)x Za=Ye key/bQ Za%(l Za zX,k+=x Za,fi+=o Za[x Za]zE k==n0){res=al Z8(k)res.a[p[--k]]=~bX[g].qQ,g=bX[g].aT;zy}ZH q Z9)zb x Za<l Za){J y=a Za[x Za]ZQ b7 Zg.cj(y))Z Yt ok ZL zD<q YH)zb x Zd<db Zf Zd)ok=Y;zG ok)Z;U key=Ye key+bQ Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z8(index ZS&&bX[index ZS].key!=key)h=(h zX&((ZE ht)-1)Zy ca=Ye aD+zV fi+qC Zg)*V Zf.p+zV bT Zg)*V Zf.o ZQ index ZS zJ bX zr>=200000){I Y;}index ZS=bX.qt zn bX.qe({ZV 60,key,0,0}zm J id=index ZS;ZC u=bX[id]zE u.qQ<0||u.aD<=ca)Z;u={ca,key,y,g};J z0=k+1==n0?m:cw[k+1],h0=D*(k zX Zy h4=ca*(q-1)+hn[z0]ze x Za Zu z zo z<q;z++)zD<z YH)h4+=iW[h0+iO Z2 Zd+x Z2*(l Zd zX+x Zd]Yc x Za Zi cT zr>=450000 zh cT ZW(-h4,id);push_heap(cT zw cT.qm()zm}I Y;}ll aw,eQ;J ie,fV Yt jb(ZY p,X qm zt m=p.qt Zj m<=1)zy J qA Ze,qC Ze,bT Ze,lo Ze,hi Ze;bL all;zC qA[Yf Za]=i Zu i:p)all zA Yf Za);U qL zz random=37499816439ULL Yj m zI{zq Yf[p Zd],l=Zb l,r=Zb r;bh Zc zT ZT:Zb aW)zb YF(y))bh Zc zA y);qx l zj l,qA Zf zX;
ZT:Zb suc)zG YF(y))r zM r,qA Zf-1);lo Zc=l;hi Zc=r zH t zf t<m ze t)zb l<=p Zh&&p Zh<=r)b7 Zh zA x)Yw<<13 Yw>>7 Yw<<17;bU Zc=random;qL^=random;}J o zz w YT zG YF(Yf Za))w+=V[Yf Za].p Yn 1,t zf i zc i){zq Yf Za Zi YF(x)){qC Zh=o;bT[t++]=w;}qx o+=Zb o,w-=Zb p;}am q zE ih(p,qC,bT,qm,q))goto f7;{bL jy Ze={}zH z:p Yl Yf Z2 zH h:p){zq Yf ZS Zi y==x||hi Zc>hi Zf||b6 Zc Zf||b6 Zf Zc)Z Yt ok=qo Zu a:V Zf ZN)zb YF(a)&&!aJ Zc Yh&&lo Yh<=hi Zc){ok=Y;qk;}zG ok)Z;J a=V Zf.o-Zb o,b=Zb p-V Zf.p Zy d=zV V Zf.o)*Zb p-zV Zb o)*V Zf.p zE a<0||b<0 zJ d<=0||m>96)Z Zu t zo t<=n&&d>=0 ze t)zb t!=x&&t!=y zt gS=YF(t)?lo Zh:qA Zh,b2=YF(t)?hi Zh:qA Zh Zi b2>max(lo Zc,lo Zf)&&gS<hi Zc)d+=zg 0LL,zV a)*V Zh.p+zV b)*V Zh.o zm}zb d>0||(d==0&&x<y))jy Zf zA x Ym zK}ql gn{bL ao;U h;J br Zy val;};ZU gn>a,b;ZU qw>trace;qX J ed[ZE 17];J qr Ze;a.assign(1,gn{all,qL,0,0});trace Zz za t zf t<m ze t){qr Zh=trace.qt Zj qr Zh>12000000 zh qV(ed,0,qE ed);b Zz zD<(J)a zr zI{zG(++aw&63)&&zK ZC u=a Zd;bL aO Zu z zf z<8 ze z){U f=u YS.a Z2&b7 Zh.a Z2 Z8(f Yl z YJ(f);f&=f ZI zG u YS.aR(bh Zf))aO zA y zm}za z zf z<8 ze z){U f=aO.a Z2 Z8(f){J y=z YJ(f);f&=f-1 zE aO.aR(jy Zf))Z ze eQ Zy qi=u.val+zV u.br+qC Zh)*V Zf.p+zV bT Zh)*V Zf.o;bL ao=u YS;ao.gZ(y);U h=u.h^bU Zf;J id=h&131071 Z8(ed[id]){ZC v=b[ed[id]-1]zE h==v.h&&!memcmp(&v YS,&ao,qE ao)zS
id=(id zX&131071;}zG ed[id]zJ b zr==65536 zh b.qe({ao,h,u.br+V Zf.o,ZV 61});ed[id]=b.qt zn trace.qe(0 zm J k=ed[id]-1 zE qi<b Zg.val)b Zg.val=qi,trace[qr Zh+k]=(j<<9)|y zu}zb b zR zh a.swap(b zm q=al Zu i=m-1,k zf i Z1--i){qw h=trace[qr Za+k];YL[p Za]=h&511;k=h>>9 zu f7:q.qK zn J bj Ze zT zC{zq YL Za zE x<1||x>n||bj Zc||Zb l>i||Zb r<i zh ZT:Zb aW)zG bj Zf zh bj Zc zo}zb q.c<al.c){qn=q;qM(zm zy}qs eB(zQ ZU ZU J>>bf(1);zC bf Zl.qe(i)Z8(!bf zR Yy<qm){qd p=qO(bf.back(zx bf.pop_back zn J m=p zr,a zz b zz ag zf ZH m zd{J lo=n,hi zf zF YG j<m zI{ZC v=V[Yf[p Zd]];lo zM lo,v.l);hi zj hi,v.r)Zi i&&lo<=p[ZR])qk zE j+1<m&&hi>=p[j+1])Z;J d zM j+1-i,m-Z4+i)zE d>ag)ag=d,a=i,b=j+1 zu zb ag){bf ZW(p.qu()+a,p.qu()+b);p.erase(p.qu()+a,p.qu()+b);bf.qe(qO(p)ZK{++ie Yj m zI b7 Zd zT fV+=jb(p,qm zm}}}qc iV{J cQ zf qf bB(Z6){I Zb r<V Zf.l||(aJ Zc&b6 Zf).any(zm qs eB(){zL){cQ+=erase_if(Zb suc,[&](J y){I bB(x,y zm);erase_if(Zb aW,[&](J y){I bB(y,x zm zm}}qc SP{ql bk{J O,P;zP v;};J jf,jl,fu,hd Yt qC(qa bk&a,qa bk&b){I zV a.P)*b.O>zV b.P)*a.O;}ZU ZU J>>b8(Zx ao,qf gW){ZU ZU J>>z Z8(ao.any()){size_t x=ao._Find_first zn ao.qH(x);z ZW(1,x);ZC v=z.back zn for(size_t i zf i<v zr zd{J u=v Za Yb qy=b6 Zk|aJ Zk;qy=(gW?qy:~qy)&ao;ao^=qy;for(size_t y=qy._Find_first zn y<N;y=qy._Find_next(y))v.qe(y);}}I z;}

qf il(ZY v,ZU bk>&YQ zQ J n=v.qt Zj n>14 Yv aQ=ZE n;zP O(aQ),P(aQ),hx(aQ),jE(aQ);ZU ll>val(aQ);J qy Ze zT ZH n zd zD<n zI zb b6[v Za][v Zd])qy Za|=ZE j Zu m zo m<aQ ze m zt j=zk m),r=m^(ZE j);O YZ=O[r]+V[v Zd].o;P YZ=P[r]+V[v Zd].p;hx YZ=hx[r]|qy Zd;}za fA=aQ ZI fA;){zb zK J aL Zo m=fA;m;m=(m-1)&fA)zG(hx YZ&fA&~m)){zG aL||zV P YZ)*O[aL]>zV P[aL])*O YZ||(zV P YZ)*O[aL]==zV P[aL])*O YZ&&zs(qw)m)<zs(qw)aL)))aL=m;}zG aL zh za m zo m<=aL ze m)zb(m&~aL)==0){ll w=ZV 62;J bK=-1 Zu x=m;x;x&=x-1 zt j=zk x)zE qy Zd&m)Z;J q=m^(ZE j)Zy z=val[q]+zV V[v Zd].o)*P[q]zE z<w){w=z;bK=j zu val YZ=w;jE YZ=bK;}bk a{O[aL],P[aL],{}}Zu m=aL;m;zt j=jE YZ zE j<0 zh a.v.qe(v Zd);m^=ZE j;}Zq qe(qO(a zx fA^=aL;}++hd;zy}qf bn(ZY ep,ZU bk>&YQ zQ zb zK++fu zE ep zr==1){zq ep Zl;Zq qe({Zb o,Zb p,{x}});zy}Zx qy zH x:ep)qy zA x)Yb z=b8(qy,qo)Yt cl=z zr>1;zG cl){z=b8(qy,Y)zE z zr==1)I il(ep,YQ qm);sort(z zw z zN[](ZY a,ZY b){I aJ[a.front()][b.front()];})ze jl;}qx++jf;for(Zr v:z){ZU bk>p ZQ bn(v,p,qm)zh for(ZC j:p){Zq qe(qO(j zx qj(!cl&&out zr>=2&&qC(Zq back(),out[out zr-2])){bk b=qO(Zq back(zx Zq pop_back zn ZC a=Zq back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zN b.v zw b.v.qm(zx}}}zb cl)stable_sort(out zw out zN qC);zy}

J ev zz ex zz dH zz ew zf X ft zf qf dI(am&q,zQ++ev;X t0=zi;J qA Ze,cnt Ze,rem Ze zT am t{}Zu zl<=n Z9 Yl YL Za zE y<1||y>n zh qA Zf YG}za x zo x<=n;x++){cnt Zc=J(Zb aW zr)ze rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zK J L=t0,b zf qj(L<n&&(b+=rem[L])<L-t0 zX++L;J bK zf zY<=n YH)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bK||qA Zd<qA[bK]))bK=j;zG bK zh t.a[t0]=bK;cnt[bK]=ZI--rem[V[bK].r]YV V[bK]ZN)--cnt Zf;}J at Ze={}zH zl zc i Yl t.a Za zE at Zf||i<V Zf.l||i>V Zf.r zh za v:V Zf.aW)zG at[v]zh at Zf YG}t.qK()ze ex;ft+=zi-t0;ew+=equal(t.a Zp t.a+n Zp YL zX zE t.c>B zh++dH;q=t;zy}

qf jd(am&q,zQ zP z(n);iota(z zw z zN 1);ZU bk>eU;zG bn(z,eU,qm)Yv p zz at Ze zT for(Zr b:eU)za x:b.v){at Zc=++p;YL[p]=x;}zb p!=n zh zL zJ at Zc<Zb l||at Zc>Zb r)I dI(q,qm)YV Zb suc)zb at Zc>=at Zf zh}q.qK zn zy}qs dK(zJ n<20)I;am z zE jd(z,zi+.028)&&z.c<=B){qn=z;qM(zm}}

J main(){read zn al.c=ZV 62;construct(0.)zE n>1){ZH 65536 zd g8 Za=log((i+.5)/65536.);ZH 8&&(!aj||i<2)zd construct(fC()*.25)ZQ aj)SP::dK zn zG aj){dM::fS zn construct(0.,qo);zG aj){qn=al;gD(bS*.8 zm zG aj)hG::aE(bS*.81)ZQ aj)iU::eB(bS*.26);zG aj)iR::find(bS*.68 zm qn=al;Yp zG aj)eK(zi,bS,qo)Zi aj Yy+.002<bS){iV::eB zn qn=ag;Yp h8(Q+n*85000.);X fr=.09;fg zn X aS=zi;eK(aS,aS+(bS-aS)*fr,Y);fP(bS zm}ZC res=aj?ag:al;

zC printf("%d%c",res.a Za," \n"[i==n]zm
