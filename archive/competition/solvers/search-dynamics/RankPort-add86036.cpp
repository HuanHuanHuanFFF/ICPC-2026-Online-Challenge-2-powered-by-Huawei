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
#define Zi ;zb
#define Zj [u]
#define Zk zn zb
#define Zl [b]
#define Zm [0]
#define Zn +1,
#define Zo =read zn
#define Zp zg za
#define Zq ;ll
#define Zr zA<
#define Zs bitset<N>
#define Zt .clear zn
#define Zu zC<=n/8 zK za k zo k<256 zf k zt i=j*8+zk k
#define Zv [z]
#define Zw ;za
#define Zx zA zc i
#define Zy ar+=zi-qj;
#define Zz Z aq&a,
#define ZA =[&]
#define ZB out.
#define ZC [h]
#define ZD >=0;
#define ZE =qn;
#define ZF -1;
#define ZG zv zb
#define ZH za s zg s<=
#define ZI <-zV S/2
#define ZJ ;j++
#define ZK za k zg k
#define ZL long long
#define ZM F x,F y
#define ZN 1<<
#define ZO +1.e-13
#define ZP za y
#define ZQ qc&
#define ZR qa<
#define ZS zm qx
#define ZT zY po
#define ZU i-1
#define ZV [a]
#define ZW 1LL<<
#define ZX .emplace_back
#define ZY a.a
#define ZZ +1;
#define Z0 zC<
#define Z1 j-1
#define Z2 zt y=
#define Z3 zm zb
#define Z4 zZ zc j
#define Z5 qx zb
#define Z6 dZ()&
#define Z7 D>0?
#define Z8 >=ql
#define Z9 ;qc
#define Ya .qk()
#define Yb -bv::bY
#define Yc qo.
#define Yd make_unique<array<array<iD,2>,N
#define Ye ;qh
#define Yf ;qf
#define Yg zf k
#define Yh u.b=u.
#define Yi p[a+1]
#define Yj ak.a
#define Yk aA zM aA,
#define Yl [d]
#define Ym ={},
#define Yn ,i,s,j
#define Yo *aa
#define Yp (bf-qj)/(ql-qj);
#define Yq &&zi
#define Yr zH i=
#define Ys i+1
#define Yt F i,F
#define Yu F a,F
#define Yv (F i)
#define Yw zh F
#define Yx qe F
#define Yy ;random^=random
#define Yz ba<X>(ac,ac+t,ac+u);qx za u
#define YA J qj=zi
#define YB <=ql zf
#define YC ,0,
#define YD qF zn
#define YE n+1-
#define YF bQ>0?
#define YG all.cg
#define YH Z zR&
#define YI =i;
#define YJ *p=zr
#define YK *64+qq
#define YL !aA zP F ql zM
#define YM template<qf reverse>qe qr
#define YN beta*max(-250000,zd 0,qE)
#define YO +=100.*(exp(ae)-exp(aT))/
#define YP zD!
#define YQ qu F
#define YR bX::
#define YS I X;
#define YT .am
#define YU zg zB
#define YV zH y:
#define YW qE zM
#define YX q.qA=v-bD
#define YY k-1
#define YZ f.qM.
#define Y0 ev*jitter
#define Y1 ck zj ck,
#define Y2 ;fill
#line 16 "RankPort-pass1.cpp"
#define F int
#define I return
#define J double
#define X false
#define Y continue
#define Z const
#define qa vector
#define qb namespace
#define qc auto
#define qd push_back
#define qe inline
#define qf bool
#define qg count
#define qh while
#define qi break
#define qj start
#define qk value
#define ql end
#define qm struct
#define qn true
#define qo cur
#define qp next
#define qq __builtin_ctzll
#define qr void
#define qs size
#define qt begin
#define qu constexpr
#define qv unsigned
#define qw mask
#define qx else
#define qy include
#define qz before
#define qA rank
#define qB sizeof
#define qC nth_element
#define qD release
#define qE weak
#define qF reset
#define qG static
#define qH delta
#define qI prev
#define qJ hash
#define qK memset
#define qL second
#define qM move
#define qN span
#define qO assess
#define qP last
#define qQ memcpy
#define qR retain
#define qS right
#define qT high
#define qU left
#define qV used
#define qW using
#define qX base
#define qY clamp
#define za for(F
#define zb if(
#define zc <=n;++
#define zd min(
#define ze ;++i)
#define zf ;++
#define zg =0;
#define zh )I X;
#define zi cpu()
#define zj =max(
#define zk __builtin_ctz(
#define zl i=1;i
#define zm );}
#define zn ();
#define zo =1;
#define zp F x=
#define zq .qs()
#define zr qo.a
#define zs __builtin_popcount(
#define zt ){F
#define zu ;}}
#define zv ));
#define zw .qt(),
#define zx I qn;
#define zy .000002*
#define zz J ql){
#define zA za i zg i
#define zB za zl zc i)
#define zC za j zg j
#define zD ;zb
#define zE za zl
#define zF za j
#define zG zb!
#define zH ;za
#define zI za x zo x zc x
#define zJ ){zb
#define zK zf j)
#define zL zi>=ql zh
#define zM =zd
#define zN .set(
#define zO .ql(),
#define zP )qi;
#define zQ t zo t zc t
#define zR qa<F>
#define zS .empty()
#define zT ;i++)
#define zU +1)
#define zV ab::
#define zW ={};
#define zX =0,
#define zY ll(
#define zZ zF zo j
#define z1 )zD
#line 16 "RankPort-short.cpp"
qW qb std;qW ll=ZL;YQ N=508;J bT=4.52;qe J zi{I clock()*(1./CLOCKS_PER_SEC zm qb hw{char eN[ZN 16];zp 0,y zg Yx qp(zJ x>=y){x zg y=(F)fread(eN,1,qB eN,stdin z1!y)I 0;}I eN[x++];}ll read(qf f=X zt c=qp zn qh(c<=32&&c)c=qp zn ll a zg qh(c>='0'&&c<='9'){a=a*10+c-'0';c=qp(Z3 f zt k=1000;a*=k zD c=='.'){c=qp zn qh(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp(zm}}I a zu uint64_t dH=14536031621304249141ULL;qe uint32_t dZ(){dH^=dH<<7;dH^=dH>>9;I(uint32_t)dH;}Yx aQ(F n){I F((uint64_t(dZ())*n)>>32 zm qe J fu(){I(dZ()+.5)*0x1p-32;}qm aM{F g,e;};qe aM operator+(aM a,aM b){I{a.g+b.g,a.e+b.e};}qe aM operator-(aM a,aM b){I{a.g-b.g,a.e-b.e};}qm eB{F l,r,o,p;zR aV,suc;};F n,m Zq B,c3;J bN;eB V Ze;F Q;aM E Ze Ze;F b3 Ze,nt;Zs bZ Ze,aC Ze;F dl Ze;qm aq{F a Ze zW ll c zg F g zX e zg qr qO(){c=c3;g=Q;e zg ll o YU{zp a Za;c+=o*Zb p;o+=Zb o;aM s=E[a[ZU]]Zc;g+=s.g;e+=s.e zu J qk()Z{I(g==0&&n>1?-60.:log((J)max(g,1)))-c*bN-zy e zu qo,af,ak;J ae=-1e60 Yf ah=X;qr read(){qW hw::read;n Zo ll L Zo B Zo bN=1./B;zB{Q+=read(1);eB&h=V Za;h.o Zo h.p Zo c3+=L*h.p+read()*h.o;}zB Z4)E Za Zd.g=read(1);zB Z4)E Za Zd.e=read(1);m Zo zE<=m ze{F u=read(),v Zo V Zj.suc.qd(v);V[v].aV.qd(u zm F cnt Ze;zB{V Za.l Zo V Za.r Zo zG(cnt Za=(F)V Za.aV zq))b3[nt++]YI}Zr n ze{zp b3 Za;Zb l zj Zb l,1+(F)bZ Zc.qg(zv ZP:Zb suc){V Zf.l zj V Zf.l,Zb l zU;bZ Zf|=bZ Zc;bZ Zf Zc=qn YP--cnt Zf)b3[nt++]=y zu
za i=n ZF i ZD--i){zp b3 Za;Zb r zM Zb r,n-(F)aC Zc.qg(zv ZP:Zb aV){V Zf.r zM V Zf.r,Zb r-1);aC Zf|=aC Zc;aC Zf Zc ZE}++dl[Zb r]zu qr qR(){zb Yc c<ak.c)ak=qo zD Yc c<=B){J v=Yc qk Zk v>ae){ah ZE af=qo;ae=v zu}qb dJ{qm hn{F u,dY Zq eY;};qm Cut{ZR hn>dL[N+2];F e7[N+2],dn[N+2],q[N+2];qG YQ S zX T=N;qr cv(ZM,ll aA){dL Zc.qd({y,F(dL Zf zq),aA});dL Zf.qd({x,F(dL Zc zq)-1,0}zm qf bfs(){qK(e7 YC qB e7);e7 Zm zo q Zm zg F h zX t zo qh(h<t){zp q[h++];for(ZQ a:dL Zc)zb a.eY>0&&!e7[a.u])e7[a.u]=e7 Zc Zn q[t++]=a.u;}I e7[T];}ll push(F x,ll aA){zb x==T)I aA zH&k=dn Zc;k<(F)dL Zc zq Yg){hn&a=dL Zc Zg zD a.eY>0&&e7[a.u]==e7 Zc zU{ll z=push(a.u,zd aA,a.eY ZG z>0){a.eY-=z;dL[a.u][a.dY].eY+=z;I z zu}e7 Zc zg I 0;}qr et(){qh(bfs()){qK(dn YC qB dn)Ye(push(S,ZW 60)>0){}}}};Cut gk;F c7 Ze,c0;J pr Ze;qr fn(YH s){ll O zX P=0 zf c0 Zw x:s)O+=Zb o,P+=Zb p,c7 Zc=c0,gk.dL Zc.clear Zk s zq>1){gk.dL Zm Zt gk.dL Ze Zt za x:s){ll z=Zb p*O-Zb o*P Zi z>0)gk.cv(0,x,z);Z5 z<0)gk.cv(x,N,-z)YV Zb aV)zb c7 Zf==c0)gk.cv(x,y,ZW 58 zm gk.et zn zR a,b zH x:s)(gk.e7 Zc?a:b).qd(x);zG a zS&&!b zS){fn(a);fn(b);I zu J f=5.*P/(O+5.*P)zH x:s)pr Zc=f;}qr cM(){zR all(n);iota(all zw all zO 1);fn(all zm}qf je(F l,F r,zz F k=r-l+1 zD k<2||k>20 Yw id Ze Ym pr[21]Ym ok[21]zW F a[21];Zr k ze{zp zr[l+i];a Za=x;id Zc=ZN i;}Zr k ze{zp a Za YV Zb aV)pr Za|=id Zf;Z0 k zK zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZN i;}
Z F L=ZN k;qu ll gh=ZW 61;qG ll f[ZN 20];qG F fV[ZN 20];qG qv char cz[ZN 20]Y2(f Zn f+L,gh);f Zm zg fV Zm Zp s zg s<L-1 zf s)zb f[s]!=gh zJ(s&8191)==0 Yq>ql Yw v=ok[zs s)]&~s Ye(v zt j=zk v);v&=v-1 zD pr Zd&~s)Y;F t=s|(ZN j);eB&h=V[a Zd]Zq g=f[s]+zY fV[s])*h.p zD g<f Zh){f Zh=g;fV Zh=fV[s]+h.o;cz Zh=j zu}zb f[L-1]==gh Yw z=L-1 Yr r;i>=l;--i zt j=cz Zv;z^=ZN j;zr Za=a Zd;}zx}qr gt(J ql zt g3 zX l zo zE<=n Yq<ql ze{g3 zj g3,V[zr Za].r)Zi g3==i){je(l,i,ql);l=Ys zu Yc qO zn qR(zm qb bj{qW Bits=Zs;qW U=uint64_t;qm Lot{U free[8]{},aG zg F qp Ze,qI Ze,qT zX aZ zX qA zg qr open(){qp Zm zo za zQ){qp Zh=t ZZ qI Zh=t ZF F q=t>>6;free[q]|=U(1)<<(t&63);aG|=U(1)<<q;}qI[n+1]=n;}qr put(F x){F q=x>>6;U ay=free[q]&(~U(0)<<(x&63 zv zG ay){U qw=aG&(~U(0)<<(q+1 zv zG qw){qT=n ZZ I;}q=qq(qw);ay=free[q];}F j=q YK(ay);free[q]^=ay&-ay YP free[q])aG^=U(1)<<q;qT zj qT,j z1 j<=aZ){--qA zD j==aZ)aZ=qI Zd;}qp[qI Zd]=qp Zd;qI[qp Zd]=qI Zd;}F qj(F d zJ d<=0)I 1 Ye(qA<d)++qA,aZ=qp[aZ]Ye(qA>d)--qA,aZ=qI[aZ];I aZ+1 zu;Bits bG(Z F*ek,F k zJ k<1||k>n)I{};F l=1,r=YE k;Bits h4,aV,dC;Zr k ze{zp ek Za zD h4 Zc||aV Zc)I{};l zj l,Zb l-i);r zM r,Zb r-i z1 l>r)I{};h4 zN x);aV|=bZ Zc;dC|=aC Zc;}aV&=~h4;dC&=~h4 zD(aV&dC).any())I{};F bq Ze{},link Ze{};zB zG h4 Za zJ aV Za)l zj l,V Za.l zU zD dC Za)r zM r,V Za.r-k);F d=aV Za?1:V Za.r;link Za=bq Yl;bq Yl YI}zb l>r)I{};Lot p;p.open zn F m zX qH Ze{}zH b zo b zc b){
zF=bq Zl;j;j=link Zd){p.put(dC Zd?n+1:V Zd.l)zf m;}F h=b-k+1 YP m||p.qT<h)Y;
#line 77 "RankPort-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zg t<=r zf t){v+=qH Zh YP v&&t>=l)ans zN t zm I ans zu qb hs{YQ K=20;qW U=qv;F qU Ze,qS Ze,cX Ze Ze,db Ze[K],dd Ze[K],az Ze,c5 Ze Zq av,eJ,iN;F width Yf f7(zz zB{zG(i&31)Yq>ql zh qc bG=bj::bG(&i,1 z1 bG.none()Yw a=1,b=n Ye(!bG ZV)++a Ye(!bG Zl)--b;qU Za=a;qS Za=b;}fill(dl,dl+n Zn 0);zB{V Za.l=qU Za;V Za.r=qS Za zf dl[qS Za];}zx}ll d8[K][2][1024];qe ll at(F s,F c,F j){I cX[db[s][c]][db[s]Zd];}qf bm(zz width zg F id Ze Ym qX Ze Ym qV zg fill(az,az+n Zn 0)Y2(c5,c5+n Zn 0)zH zQ){zI)zb Zb l==t zt h=zk~U(qV ZG h==K){width=K ZZ YS}width zj width,h zU;id Zc=h;qV|=ZN h;zF=t;j<=Zb r zK db Zd ZC=x;c5[Zb r]|=ZN h;}az Zh=qV;qV^=c5 Zh;}zb zi>ql||!width zh ll lower=c3;zB zZ<i zK{F u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;F af=(aC Za Zd||V Za.r<=V Zd.l)?u:(aC Zd Za||V Zd.r<=V Za.l)?v:zd u,v);lower+=af;cX Za Zd zj 0,u-af);cX Zd Za zj 0,v-af Z3 lower>B zh Z F qs=ZN width,ay=width/2,lo=ZN ay,hi=qs>>ay;F cD[K+1]Ym aL zX fM zg zR key(qs);Z0 qs zK key Zd=cD[zs j)]++zH zQ){fM+=zs c5 Zh);qX Zh=aL;aL+=cD[t-fM];}zb zi>ql zh qu ll gh=ZW 61;ZR qv char>dR(aL);ZR ll>al[]={ZR ll>(qs,gh),ZR ll>(qs,gh)};zR aG[2];al Zm Zm=lower;aG Zm.qd(0)zH zQ zJ zi>ql Yw a=(t-1)&1,b=1-a;aG Zl Zt ll constant[K]zH h zg h<width zf h)zb az Zh>>h&1){zp db Zh ZC,q Zp y:Zb aV)zb V Zf.r>=t)q|=ZN id Zf;dd Zh ZC=q Zq z zg Z4)zb V Zd.r>=t)z+=cX Zc Zd;constant ZC=z;zZ<lo zK d8 ZC Zm Zd=d8 ZC Zm[j&(Z1)]+at(t,h,zk j zv
zZ<hi zK d8 ZC[1]Zd=d8 ZC[1][j&(Z1)]+at(t,h,ay+zk j)zm za s:aG ZV){zG(++av&8191)Yq>ql zh ll qk=al ZV[s];al ZV[s]=gh;F ag=az Zh&~s,aX=ag&c5 Zh zD aX zJ aX&(aX-1))Y;ag=aX;}qh(ag){F h=zk ag);ag&=ag-1 zD dd Zh ZC&~s)Y;F qp=(s|(ZN h))&~c5 Zh zf eJ Zq v=qk+constant ZC-d8 ZC Zm[s&(lo-1)]-d8 ZC[1][s>>ay]zD v>B){++iN;Y;}zb v>=al Zl[qp])Y Zi al Zl[qp]==gh)aG Zl.qd(qp);al Zl[qp]=v;dR[qX Zh+key[qp]]=h zu zb aG Zl zS zh}aq q=qo;F s Zp i=n;i;--i zt h=dR[qX Za+key[s]];q.a Za=db Za ZC;s=(s|c5 Za)^(ZN h zm q.qO Zk s||q.c!=al[n&1]Zm||q.c>B Yw qA Ze zW zB{zp q.a Za YP x||x>n||qA Zc||Zb l>i||Zb r<i zh ZP:Zb aV)zG qA Zf zh qA Zc YI}qo=q;qR zn zx}qr aD(zz zG f7(ql))I;qo=ak;gt(ql z1!ah)bm(ql zm}J a8 Ze;qr construct(J cF,qf iso=X zt cnt Ze,rem Ze zW J iC Ze Zq O Ze,P Ze Yr n ZF i ZD--i){zp b3 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aV.qs zn ZQ s=Zb suc Zi s zq>1)sort(s zw s zO[&](Yt j){I O Za*P Zd<O Zd*P Za;})Zw y:s)zb V Zf.aV zq==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a8 Zc=iC Zc=5.*P Zc/(O Zc+5.*P Zc)+cF*(fu()-.5 z1 iso)iC Zc=dJ::pr Zc+cF*(fu()-.5);rem Zc=dl Zc;}za zQ zt aw=t,q zg qh(aw<n&&(q+=rem[aw])<aw-t zU++aw;J key=-1.e80;F x zg Z4)zG cnt Zd&&V Zd.l<=t&&V Zd.r<=aw&&iC Zd>key){x=j;key=iC Zd;}
#line 118 "RankPort-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix Ze,po Ze,pp Ze,bB Ze,a9 Ze;F sl Ze,sr Ze;aM cT Ze;F gu Ze;Yx le(F x){F v=bB Zc zD v)I v;v=Zb l YV Zb aV)v zj v,ix Zf zU;I bB Zc=v;}Yx ri(F x){F v=a9 Zc zD v)I v;v=Zb r YV Zb suc)v zM v,ix Zf-1);I a9 Zc=v;}qe qr bE(F l,F r,qf qF=X zt*a=zr Yr l;i<=r ze{zp a Za;eB&h=V Zc;ix Zc YI po Za=po[ZU]+h.o;pp Za=pp[ZU]+h.p;sl Za=i-h.l;sr Za=h.r-i;cT[ZU]=E[a[ZU]]Zc;zG qF){za u:h.aV)a9 Zj Zp u:h.suc)bB Zj zg}}cT[r]=E[a[r]][a[r+1]];}qr qF(){qK(bB YC qB bB);qK(a9 YC qB a9);bE(1,n,qn zm qe qf shift(F b,F c,F d){zG d)zx F*z=d>0?sr:sl;F h=abs(d);zF=b ZZ j<=c zK zb z Zd<h zh zx}qe qf jr(Yu b,F d){zb b==a zU I ri(zr Zl)>=d Yr b;i>a;--i zJ sr Za<d-b zh zF:V[zr Za].suc)zb ix Zd>b&&ix Zd<=d zh}zx}qe qf dY(Yu c,F d){zb c+1==d)I le(zr Yl)<=a+1 Yr c ZZ i<=d ze{zb sl Za<c-a zh zF:V[zr Za].aV)zb ix Zd>a&&ix Zd<=c zh}zx}qm cJ{F a,b,c,d Zq dc;aM dx;qe qf ok()Z{zb b==c zJ b-a<=d-c)I jr(a,b,d)&&shift(c,d,a-b);I dY(a,c,d)&&shift(a,b,d-c zm I jr(a,b,d)&&dY(a,c,d)&&shift(b,c,d-c-(b-a)zm qe qr gR(zt YJ zD b==c){dx=E[p ZV][p[b+1]]+E[p Zl][p[d+1]]+E[p Yl][Yi]-cT ZV-cT Zl-cT Yl;dc=ZT Yl-po Zl)*(pp Zl-pp ZV)-ZT Zl-po ZV)*(pp Yl-pp Zl ZS{dx=E[p ZV][p[c+1]]+E[p Yl][p[b+1]]+E[p[c]][Yi]+E[p Zl][p[d+1]]-cT ZV-cT Zl-cT[c]-cT Yl;dc=ZT Yl-po Zl)*(pp Zl-pp ZV)-ZT Zl-po ZV)*(pp Yl-pp Zl)+ZT Yl-po[c])*(pp[c]-pp Zl)-ZT[c]-po Zl)*(pp Yl-pp[c]zm}qe qr apply(zt YJ;zp b-a,y=c-b,z=d-c;
zG y zJ x<=z){qQ(gu,p+a Zn x*4);memmove(p+a Zn p+b Zn z*4);qQ(p+a+z Zn gu,x*4 ZS{qQ(gu,p+b Zn z*4);memmove(p+a+z Zn p+a Zn x*4);qQ(p+a Zn gu,z*4 zm}Z5 x==z){zE<=x ze swap(p[a+i],p[c+i]ZS{qQ(gu,p+a Zn x*4);qQ(gu+x,p+c Zn z*4);memmove(p+a+z Zn p+b Zn y*4);qQ(p+a Zn gu+x,z*4);qQ(p+c+z-x Zn gu,x*4 zm Yc g+=dx.g;Yc e+=dx.e;Yc c+=dc zD y&&x==z){F u=po Zl,v=pp Zl;bE(a Zn b);u=po Zl-u;v=pp Zl-v zH k=b ZZ k<=c Yg){po Zg+=u;pp Zg+=v;}bE(c Zn d);}qx bE(a Zn d zm};J aa zo F dI Ze,gj Ze Ze;qr hX(J an){J s zX s2 zg F qg YU{qc h ZA(F j){I E Za Zd.g-an*zy E Za Zd.e;};F t zg Z4)zb i!=j&&!bZ Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r zU{zb aC Za Zd&&(aC Za&bZ Zd).any())Y;gj Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qg;}sort(gj Za,gj Za+t,[&](ZM){I h(x)>h(y zm);dI Za=t;}zb qg)aa zj 50.,sqrt(max(0.,s2/qg-(s/qg)*(s/qg)))zm Yx c4(F h zt t=Z6 7 Zi t<2)I h zD t<5)I zd h,12 z1 t==5)I zd h,4);I 1+aQ(h zm Yx length(){I 1+zk(Z6 0x3fff)|0x4000 zm qe qf f5(cJ&u,F fP){F i=1+aQ(n),x=zr Za zD fP<4){qf iO=Z6 1;F h=iO?ri(x)-i:i-le(x z1 h<1 Yw j=1+aQ(c4(h ZG iO){u.a=i ZF Yh c YI u.d=i+j;}qx{u.a=i-j ZF Yh c=i ZF u.d YI}zb fP>=2&&j>1){zb iO)u.c=u.d ZF qx Yh a+1 zu Z5 fP<8 zJ i==n Yw j=Ys+aQ(c4(n-i zv u.a=i ZF u.d=j Zi fP<6 zJ Z6 1)u.c=u.b zM i+length()-1,Z1);qx Yh c zj i,j-length()ZS{F l=length(),r=(Z6 1)?l:length Zk l+r>j-Ys zh Yh a+l;u.c=u.d-r zu qx{F k=dI Zc YP k Yw v=gj Zc[aQ(zd k,8+aQ(48)))];F j=ix[v]zD Ys==j zh
F t=length Zk Ys<j zJ Z6 1){u.a YI Yh c=j ZF u.d zM n,j+t-1 ZS{u.a zj 0,i-t);Yh c YI u.d=Z1 zu qx{u.a=j ZF u.d YI Yh c=(Z6 1)?zd ZU,j+t-1):max(j,i-t zm}zx}ll iu zX hV zX fB zg J gV[65536];qr eD(J qj,J bu,qf al){zG(bu>qj))I;J dT=al?2.5e8:aa*.65;J fq=al?4e4:aa*.038 zH hG zg zf hG){J f=(zi-qj)/(bu-qj z1!(f<1.)zP J T=dT*pow(fq/dT,f)zH k zg k<4096 Yg){cJ v zf iu YP f5(v,aQ(al?8:12))||!v.ok())Y zf hV;v.gR zn zG al&&Yc c+v.dc>B)Y;J eS=al?-J(v.dc):v.dx.g-max(Yc g,1000)*(zy v.dx.e+v.dc*bN)Zi eS<0&&eS<T*gV[Z6 65535])Y;v.apply()zf fB;qR Zk al&&ah)I zu}alignas(64)F W Ze Ze,aJ Ze;J an;qb hz{F lo Ze,hi Ze,k0 Ze,qH Ze Ze Zq y0 Ze Ze;qr load(){za x zo x<=n;x++zt a zX b zg ll z zg zE<=n zT zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zi bZ Zc Za||V Za.r<=Zb l){++a;}qx zG aC Zc Za&&Zb r>V Za.l){qH Zc[b++]=c-d;z+=max(0,d-c zm}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zM a+b,Zb r-1);sort(qH Zc,qH Zc+b);y0 Zc ZV=z Zw t zg t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+qH Zc Zh zu ll iL(ZM){F a zj lo Zc,lo Zf-1),b zM hi Zc,hi Zf-1 z1 a>b)I ZW 55 Ye(a<b zt t=(a+b)/2 Zi qH Zc[t-k0 Zc]+qH Zf[t+1-k0 Zf]<0)a=t ZZ qx b=t;}F d=aC Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);I max<ll>(d,y0 Zc ZV+y0 Zf[a+1]-d zm}F wk Ze Ze;qr hS(){an zj Yc g,1);F u Ze Ym v Ze zW qG qf good Ze Ze;zI)za t zg t<dI Zc zf t)good Zc[gj Zc Zh]=qn Zw x zg x zc x)ZP zg y zc y)W Zc Zf=E Zc Zf.g-lround(zy an*E Zc Zf.e);hz::load zn za x zo x<=n;x++)Z0 dI Zc ZJ Z2 gj Zc Zd;
wk Zc Zf=lround(zd aa*.47,hz::iL(x,y)*(an*bN*.22)zv W Zc Zf-=wk Zc Zf;}za it zg it<3 zf it){zI zt a Ze,t Zp y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zi t zt h zM 3,(t-1)/5);qC(a,a+h,a+t,greater<F>(zv u Zc=a ZC zu ZP zo y zc y zt a Ze,t zg zI)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zi t zt h zM 3,(t-1)/5);qC(a,a+h,a+t,greater<F>(zv v Zf=a ZC zu}u Zm=-accumulate(v Zn v+n Zn 0)/n;v Zm=-accumulate(u Zn u+n Zn 0)/n zH x zg x zc x)ZP zg y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cF[8192];qe J jitter(){uint32_t u=dZ(),j=u&4095 zD j==4095)j=4096+((u>>12)&4095);I cF Zd;}ZL eP,d7,imps,aB;F d5[11]Ze,fR=760,fp=97,iT zo

qr e6(){za h zg h<=10 zf h)zI)d5 ZC Zc=h==10?n:zd n,2+F(fR*(.22+h*.17)/x)zm F dM=1,fC=645,aF zX eF=5;J eG=.16,gG=.395 Zq eE zX eH zX eI zg qm Arm{F floor Ze,qp Ze,hf Ze,ok Ze;}fD,gH;qb bX{F ci=7,qN=99,capacity=3;J bR=.85,cV=.10,dz=0.,bc=.95 Zq eU,fi,iX,iM,fZ;qm hu{F qg zX x[3],y[3];F dn(F j=0)Z{I j>=qg?-1:ix[x Zd];}F ca(F j=0)Z{I j>=qg?0:max(0,-W[x Zd][y Zd]zm J g1()Z{qc v ZA Yv{I qY(ca(i)-cV Yo,0.,bc Yo zm;I bR*v(0 zm qf apply(Z cJ&q,F&p zt*a=zr;F r[7],m zX qI=ZF qc key ZA(F j){I aJ[a Zd];};Zr qg ze{F z=ix[x Za]zD a[z+1]==y Za){++iX;r[m++]=z zD qI<0)qI=z;}qx++iM;}qf be=qI>=0&&key(qI)+dz Yo<zd 0,key(p ZG be){++fi;p=qI;}r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zD q.b!=q.c)r[m++]=q.a+q.d-q.c;qg zg Zr m ze{F z=r Za,v=key(z z1 z==p||v>=-cV Yo)Y;F j=qg zD j==capacity&&aJ[x[Z1]]<=v)Y Zi j==capacity)--j;qx++qg Ye(j&&aJ[x[Z1]]>v){x Zd=x[Z1];y Zd=y[Z1];--j;}x Zd=a Zv;y Zd=a[z+1]zf eU;}I be zu;}qb ab{YQ S=ZN 23;F bf,h9[2]={51,51},bw[2];J g9[2]={.30,.08};Yx code(F x){I(S/2-x)>>23;}Yx jl Yv{I i!=bf;}Yx hW(F&a,F&b,F&c,F&d,F m zt r=code(m),az=jl(r z1!bw[az])I-1 Zi m==a)a+=r*S;Z5 m==b)b+=r*S;Z5 m==c)c+=r*S;qx d+=r*S;I az;}qm hr{F*where,qz;};qm ho{hr a[512];F qV zg qr c7(F&x,F d){a[qV++]={&x,x};x+=d;}qr iy(F b=0){qh(qV>b){qc[p,v]=a[--qV];*p=v zu qr dC(F&x zJ x<-S/2 zt r=code(x),k=jl(r);c7(x,r*S);c7(bw Zg,-1 zm}};}qb hx{qG ll bU,fX Ze Ze;qG F jd Ze Ze,r Ze Ze;qG signed char aX Ze Ze;qG ZL fI,dv,gI;qG F gs,ck;qG J ar;
Yx fH(ZM,F z,F lo,F hi){qf qz=aX Zv Zc||aX Zv Zf||V Zv.r<=lo,aY=aX Zc Zv||aX Zf Zv||V Zv.l>=hi+1 Zi qz&&aY)I-1 Zq a=zY r Zv Zc)+r Zv Zf,b=zY r Zc Zv)+r Zf Zv;I F(qz?a:aY?b:zd a,b zv}qr cM(zz YA;bU=c3;zE<=n zT zZ<i ZJ){F ix=V Za.o*V Zd.p,jx=V Zd.o*V Za.p;aX Za Zd=aC Za Zd||V Za.r<=V Zd.l;aX Zd Za=aC Zd Za||V Zd.r<=V Za.l;F m=aX Za Zd?ix:aX Zd Za?jx:zd ix,jx);bU+=m;r Za Zd zj 0,ix-m);r Zd Za zj 0,jx-m);}zI){zb(x&3)==0 Yq Z8 zP Z0(n<=30?dI Zc:zd 28,dI Zc))zf j Z2 gj Zc Zd,lo zj Zb l,V Zf.l-1),hi zM Zb r,V Zf.r-1)Zi lo>hi)Y Zq ca=2LL*r Zc Zf Yf ok=qn Zw z zo z<=n;z++zJ z==x||z==y)Y;F s=fH(x,y,z,lo,hi z1 s<0){ok=X;qi;}ca+=s;}zG ok){++dv;Y;}++fI;fX Zc Zf=ca Zq q=(__int128(ca)*max(1,Yc g))/(4LL*B);jd Zc Zf=F(zd q,100000000LL zv gI+=q>0;Y1 jd Zc Zf);}}ar=zi-qj;}}

qb bv{YQ cu=1000000000;F co[N+1][N+1],u[N+1],v[N+1],p[N+1],ju[N+1],fb Ze[4],hR Ze[4],cO Ze Ze,bY Ze Ze;F nru Ze,ncu Ze,rd Ze,cd Ze;ZL bb,f2,hQ;F eO,a2,bM,c8;J ar,ij;F ci=2;F bO(Yu b){I E ZV Zl.g-F(lround(zy an*E ZV Zl.e)zm Yx bl(Yu b){I co[a+1][b+1]-u[a+1]-v[b+1];}qr insert(F q[4],F k,F c,F h,qf bP zt t zg for(;t<4&&q Zh ZD t++){F aT=bP?bl(h,q Zh):bl(q Zh,h z1 c<aT||(c==aT&&k<q Zh)zP}zb t==4)I zH z=3;z>t;z--)q Zv=q[z-1];q Zh=k;}F hY(Yu b){F c2=cu Zw h zg h<4&&hR ZV ZC ZD h++zt i=hR ZV ZC zD i==b)Y;Z0 4&&fb Zl Zd ZD j++zt k=fb Zl Zd Zi k!=a&&k!=i){c2 zM c2,bl(i,a)+bl(b,k zv qi zu}I c2;}qf et(zz++eO;YA;F m=n+1 zD n<4||qj+.001 Z8 zh hx::cM(zd ql-.015,qj+.048 zv qK(p YC(m zU*qB(F zv qK(u YC(m zU*qB(F zv qK(v YC(m zU*qB(F zv zE<=m ze fill(co Za Zn co Za+m Zn cu);zI){zb Zb l==1&&bZ Zc.none())co[1][x+1]=-bO(0,x)Zi Zb r==n&&aC Zc.none())co[x+1][1]=-bO(x,0)Zw h zg h<dI Zc zf h Z2 gj Zc ZC;co[x+1][y+1]=-bO(x,y)+hx::jd Zc Zf;}}zE<=m zT{F c9[N+1]Yf qV[N+1]{}Y2(c9 Zn c9+m Zn cu);p Zm YI F j0 zX iter zg do{zb(++iter&7)==0 Yq Z8){Zy YS}qV[j0]ZE F i0=p[j0],qH=cu,j1 zg zZ<=m zK zG qV Zd){F w=co[i0]Zd zD w<cu zt d=w-u[i0]-v Zd zD d<c9 Zd)c9 Zd=d,ju Zd=j0;}zb c9 Zd<qH){qH=c9 Zd;j1=j;}}zG j1||qH==cu){++bM;Zy YS}zC<=m ZJ zJ qV Zd)u[p Zd]+=qH,v Zd-=qH;Z5 j&&c9 Zd<cu)c9 Zd-=qH;}j0=j1;}qh(p[j0]!=0);do{F j1=ju[j0];p[j0]=p[j1];j0=j1;}qh(j0)Zi(i&7)==0 Yq Z8){Zy YS}}
zZ<=m ZJ)zG p Zd||co[p Zd]Zd==cu||co[p Zd]Zd-u[p Zd]-v Zd){++bM;YS}Zr m zT{fill(fb Za,fb Za+4,-1)Y2(hR Za,hR Za+4,-1)Y2(cO Za,cO Za+m,0 zm Zr m zT Z0 m ZJ)zb co[Ys][j+1]!=cu){F q=bl(i,j z1 q<0){++bM;YS}++bb;insert(fb Za,j,q,i,qn);insert(hR Zd,i,q,j,X);}F hF=bO(0,0)-W Zm Zm Zq aL zg Zr m zT{F a=bO(i,0)-W Za Zm-hF,b=bO(0,i)-W Zm Za;rd Za=lround(.64*(-u[Ys]-a zv cd Za=lround(.64*(-v[Ys]-b zv aL+=rd Za+cd Za;}F hh=lround(J(aL)/m);Zr m zT Z0 m ZJ)zb co[Ys][j+1]!=cu){F cv=hY(i,j z1 cv>=cu)cv=250000 zD cv>0){++f2;c8 zj c8,cv Z3 cv>.1 Yo)++hQ;cO Za Zd zj 0,min<F>(F(.8 Yo),cv zv}Zr m zT Z0 m ZJ zJ ci>=1)W Za Zd-=rd Za+cd Zd-hh;bY Za Zd=ci>=2?cO Za Zd:0;}++a2;Zy zx}}

qm eC{F f[3],g[3],gY;J bA=0.,bz=0.,c2,aA Yf au;qr cW(Z YR hu&wait,qf ji,F k=0){gY=wait.qg;Zr 3 ze{f Za=wait.dn(i);g Za zM 250000,wait.ca(i)zm au=(YR ci&2)&&(YR qN<0?gY||k<-1-YR qN:k<YR qN);bz=ji?YR bR:0.;c2=YR cV Yo;aA=YR bc Yo;bA=beta*max(g Zm+bz*qY(g[1]-c2,0.,aA),bz*aA)+.01;}qe J cv(Yu b,F c,F d,ZM,F z,F t=0 zt qI[2]Ym s zg Zr gY&&s<2 ze{F h=f Za zD h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g Za;}F j zM x,y),k zM z,t),l zj j,k),m zM max(x,y),max(z,t zv F jt=qY(-zd j,k)YC 250000),ji=qY(-zd l,m)YC 250000);F p zj{ji,zd qI Zm,jt),qI[1]});I beta*(max(0,qI Zm-jt)+bz*qY(p-c2,0.,aA)zm F ac;J beta,ev,dQ;J ao,qL;cJ qM,bn;F qp,aE;qe qr gl(J h,Yu b,F c,F d,F nx){zb h>ao){qL=ao;bn=qM;aE=qp;ao=h;qM.a=a;qM.b=b;qM.c=c;qM.d=d;qp=nx;}qx{qL=h;bn.a=a;bn.b=b;bn.c=c;bn.d=d;aE=nx zu YM ba(Yu b,F d){++aB;F YJ;zp W[p ZV][p[b+1]],y=W[p Zl][p[d+1]],z=W[p Yl][Yi];F YW x,zd y,z)),ar=-1 zD qE ZI){F jj zg ar=zV hW(x,y,z,jj,qE);YW x,zd y,z ZG ar<0||qE ZI)I;}ll dc=ZT Yl-po Zl)*(pp Zl-pp ZV)-ZT Zl-po ZV)*(pp Yl-pp Zl z1 Yc c+dc>B)I;F rx=x Yb[p ZV][p[b+1]],ry=y Yb[p Zl][p[d+1]],rz=z Yb[p Yl][Yi];YW{rx,ry,rz});J h=x+y+z-aJ[p ZV]-aJ[p Zl]-aJ[p Yl]-YN)-dQ*dc+Y0 Zk ar>=0)h-=zV g9[ar]Yo zD au&&h>qL-bA)h+=cv(a,b,b,d,x,y,z)Zi h>qL)gl(h,a,b,b,d,qE==rx?a:qE==ry?d:a+d-b zm YM eT(Yt j){
++aB;F YJ;zp W[p[ZU]][p Zd],y=W[p Zd][p[Ys]];F z=W[p[Z1]][p Za],t=W[p Za][p[j+1]];F YW zd x,y),zd z,t)),ar=-1 zD qE ZI){ar=zV hW(x,y,z,t,qE);YW zd x,y),zd z,t ZG ar<0||qE ZI)I;}ll dc=ZT Zd-po Za)*(pp Za-pp[ZU])-ZT Za-po[ZU])*(pp Zd-pp Za)+ZT Zd-po[Z1])*(pp[Z1]-pp Za)-ZT[Z1]-po Za)*(pp Zd-pp[Z1]z1 Yc c+dc>B)I;F rx=x Yb[p[ZU]][p Zd],ry=y Yb[p Zd][p[Ys]],rz=z Yb[p[Z1]][p Za],rt=t Yb[p Za][p[j+1]];YW{rx,ry,rz,rt});J h=x+y+z+t-aJ[p[ZU]]-aJ[p Za]-aJ[p[Z1]]-aJ[p Zd]-YN)-dQ*dc+Y0 Zk ar>=0)h-=zV g9[ar]Yo zD au&&h>qL-bA)h+=cv(ZU,i,Z1,j,x,y,z,t)Zi h>qL)gl(h,ZU,i,Z1,j,qE==rx?ZU:qE==ry?i:qE==rz?Z1:j zm template<F bQ>Yx gg(Arm&f,Z F*aw,F iq){Z zp YF ac:n-ac,qP=n-x;F YJ;F ib Ze,eL Ze,cH Ze,in Ze;F gv=n,gT=n,hf=n Zw t zo t<=qP zf t zt i=x+t,j=YF i:YE i;F a=YF i:n-i,b=ac;F jc=YF W[p Zl][Yi]:W[p ZV][p[b+1]];F bq=YF W[p ZV][p[b+1]]:W[p Zl][Yi];f.ok Zh=jc-(aJ[p ZV]/2)>=iq;in Zh=bq-(aJ[p ZV]/2)>=iq;F qU=YF sl Zd:sr Zd,qS=YF sr Zd:sl Zd;ib Zh=gv zM gv,qS);f.floor Zh=gT zM gT,qU);F z=qU YV(YF V[p Zd].aV:V[p Zd].suc)){F s=(YF ix Zf:YE ix Zf)-x zD s>0)z zM z,s-1);Z5 bQ<0)hf zM hf,-s zm eL Zh=z Zi bQ<0)f.hf Zh zM hf,gT zm F b3 zX bI=qP Zn qp=qP Zn qg zg F cf Ze zH t=qP;t>=1;--t){f.qp Zh=qp zD f.ok Zh)qp=t;cf Zh=bI zD in Zh)bI=t;}f.qp Zm=qp zH t=qP ZF t>=1;--t){zb eL[t+1]<t)cH[b3++]=t ZZ qh(b3&&eL[cH[b3-1]]>=t)--b3;
F ql zM t+zd ib Zh,aw Zh),b3?cH[b3-1]-1:qP);qg+=ql-t zD f.ok Zh){zb bQ>0)za u=t ZZ u YB u)Yz=t ZZ u YB u)ba<qn>(ac-u,ac-t,ac ZS{zb bQ>0)za u=cf Zh;u<=ql;u=cf Zj)Yz=cf Zh;u<=ql;u=cf Zj)ba<qn>(ac-u,ac-t,ac zm}I qg;}qe qr eX(Z F*aw zt iq=F(-aa*(eG+fu()*(gG-eG)zv++eE Zq qz=aB;F qg=gg<1>(fD,aw,iq);qg+=gg<-1>(gH,aw,iq);F aA=n-ac Zw t zo t<=ac zf t){Yk gH.hf Zh)Ye(aA&&fD.floor[aA]<t)--aA zD YL aw Zh,aA);qg+=ql zD gH.ok Zh){za u zo u YB u)ba<X>(ac-t,ac,ac+u ZS za u=fD.qp Zm;u<=ql;u=fD.qp Zj)ba<X>(ac-t,ac,ac+u zm aF=(aF*15+qg)/16;eH+=aB-qz;eI+=qg;}qr scan(){qL=ao=-1e100;Z F*aw=d5[aQ(1000)<iT?10:aQ(10)];Z zp ac;F YJ zD aQ(100)<fp){za i zj 1,x);i<=zd x Zn n)ze{F l=le(p Za),r=ri(p Za);zF=l;j<=r zK{zb j<ZU zJ ri(p Zd)<i)Y;eT<qn>(j,i Z3 j>Ys zJ le(p Zd)>i)Y;eT<X>(i,j zm}}}zb dM==2||(dM&&aF>=fC&&aQ(100)>=eF)){eX(aw);I;}ll cz=aB;F aA=n Zw b=x ZZ b<n zf b){Yk sr Zl z1 YL b+zd aA,aw[b-x]),n)Zi le(p[b+1])>x zU Y;ba<X>(x,b,b zU zH d=b+2;d YB d zJ sl Yl<b-x zP qf bad=X;zF:V[p Yl].aV)zb ix Zd>x&&ix Zd<=b){bad ZE qi;}zb bad zP ba<X>(x,b,d zm}aA=n Zw b=x ZF b>0;--b){Yk sl[b+1]z1!aA zP F beg zj b-zd aA,aw[x-b]),0 z1 ri(p Zl)<x)Y;ba<qn>(b-1,b,x)zH a=b-2;a>=beg;--a zJ sr[a+1]<x-b zP qf bad=X;zF:V[Yi].suc)zb ix Zd>b&&ix Zd<=x){bad ZE qi;}zb bad zP ba<qn>(a,b,x zm}aA=n;
za a=x ZF a ZD--a){Yk sr[a+1]);zF:V[Yi].suc)zb ix Zd>x)Yk ix Zd-x-1 z1 YL n,x+zd aA,aw[x-a]zv za d=x ZZ d YB d zJ sl Yl<x-a zP ba<X>(a,x,d zm}aF=(15*aF+F(aB-cz))/16 zu;F ct=36,em=9,di=6 Zq eg zX ef zX dt zg F bs=3,dG=100 Zq ic,ia,g4,rok;template<F D>qf bx(eC&f,Z cJ*aD=nullptr){Z zp Z7 f.ac:n-f.ac;F YJ Z9 az=[]Yv{I Z7 i:YE i;}Z9 node ZA Yv{I p[az(i)];}Z9 an ZA(Yt j){I Z7 W[p Za][p[j+1]]:W[p[n-j]][p[n-Ys]];}Z9 rm=[]Yv{I Z7 sr Za:sl[YE i];}Z9 lm=[]Yv{I Z7 sl Za:sr[YE i];};qm hp{F a,c,v,w;J key;};hp dy[10];F qg zg qc b3 ZA(Yu c){zG rm(a zU)I Zi Z7 le(p[c+1])>a+1:ri(p[n-c])<n-a)I;F v=an(a,c),w=an(c,a z1 aD zt YW v,w)Zi qE>=-zV S/2||zV code(qE)!=zV bf||!zV bw Zm)I;qE==v?v+=zV bf*zV S:w+=zV bf*zV S zD zd v,w)ZI)I;dy[qg++]={a,c,v,w,0.};I;}zb zd v,w)ZI)I;J key=v+w-an(a,a)-an(c,c)-f.beta*zd 0,zd v,w))*.83+f.Y0 Zk qg==di&&key<=dy[qg-1].key)I;F dS=qg<di?qg++:qg ZF qh(dS&&dy[dS-1].key<key){dy[dS]=dy[dS-1];--dS;}dy[dS]={a,c,v,w,key};}zD aD){++ic;F h[]={aD->a,aD->a+aD->d-aD->b,aD->d};Z0 3 zK za k=j ZZ k<3 Yg){F a=Z7 h Zd:n-h Zg,c=Z7 h Zg:n-h Zd zD(bs==3||x==a||x==c)&&c>=a+2&&c<n)b3(a,c zm}Z5 x<n){za c=x+2;c<n zf c)b3(x,c)zH a zg a<x-1 zf a)b3(a,x zm F ml Ze,mr Ze Yf fw=X zH u zg u<qg zf u){++ef Z9[a,c,v,w,ignore]=dy Zj;F i2=c-a,hb=a,hi=c zH d=c ZZ d<=zd n,c+ct)zf d){zb lm(d)<i2 zP qf bad=X zD d>c zU ZP:(Z7 V[node(d)].aV:V[node(d)].suc)){
F t=az(ix Zf z1 t>a&&t<=c){bad ZE qi zu zb bad zP hi=d;}zb hi==c)Y;ml[c]=mr[c]=n Zw i=c ZF i>a;--i){ml Za zM ml[Ys],lm(Ys zv mr Za zM mr[Ys],rm(i zU zm F dw=n;F ox=Z7 po[c]-po ZV:po[n-a]-po[n-c];F px=Z7 pp[c]-pp ZV:pp[n-a]-pp[n-c]Zw b=a ZZ b<=zd c-1,a+ct)zf b){dw zM dw,rm(b zv zG dw zP ZP:(Z7 V[node(b)].suc:V[node(b)].aV)zt t=az(ix Zf z1 t<=c)hb zj hb,t Z3 hb>b)Y;F ql zM{hi,b+dw,b+i2+mr Zl})zH d zj c Zn b+i2-ml Zl);d YB d zJ b==a+1&&d==c zU Y;++dt;g4+=aD!=nullptr;F oy=Z7 po Yl-po Zl:po[n-b]-po[n-d];F py=Z7 pp Yl-pp Zl:pp[n-b]-pp[n-d]Zq dc=D*(zY px)*oy-zY ox)*py z1 Yc c+dc>B)Y;F m=an(b,d),t=an(d,b);F YW zd v,w),zd m,t ZG qE ZI)Y;J z=v+w+m+t-an(a,a)-an(b,b)-an(c,c)-an(d,d)-f.dQ*dc-f.beta*max(-250000,zd qE,0))+f.Y0 Zk aD){++rok;z-=zV g9 Zm Yo;}zb f.au&&z>f.ao-f.bA)z+=Z7 f.cv(a,b,c,d,v,w,m,t):f.cv(n-d,n-c,n-b,n-a,v,w,m,t z1 z>f.ao){f.bn=f.qM;f.aE=f.qp;f.qL=f.ao;f.ao=z;fw=qn Zi D>0){YZ a=a;YZ b=b;YZ c=c;YZ d=d;}qx{YZ a=n-d;YZ b=n-c;YZ c=n-b;YZ d=n-a;}F where=qE==v?a:qE==w?a+d-b:qE==m?d:a+d-c;f.qp=Z7 where:n-where zu}}zb aD&&fw)++ia;I fw;}qb b4{J out Ze,in Ze,err zg ll f1 zX es zg qm iF{F x,y,w;J qk;};iF fa[128];F qg zX hM=2100,qP zg F fh Ze Ze,jm zo J hk=.039,bi=.1,ca=.25,gq=.03;qr init(){Zx)qQ(fh Za,W Za,qB W Za zm qr sample(F k,J qk){zp zr Zg,y=zr[k+1];fa[qg++]={x,y,fh Zc Zf,qk};}qr cQ(qf ew){J bo=fa[qg-1].qk Yr qg ZF i ZD--i){qc[x,y,w,qk]=fa Za zD Ys<qg||!ew){
J gap=(bo-qk)*an;J c6=(-w+out Zc+in Zf z1 c6>bi Yo){J e=qY(gap-c6,-aa,aa)zf f1;err+=abs(e);out Zc=qY((1.-hk*gq)*out Zc+hk*e,-ca Yo,ca Yo);in Zf=qY((1.-hk*gq)*in Zf+hk*e,-ca Yo,ca Yo zm}bo zj bo,qk zm qg zg}qr sync(zJ d7-qP<hM)I zf es;qP=d7;F x Ze,y Ze;Zx)x Za=F(out Za),y Za=F(in Za);Zx)zC zc j)W Za Zd=fh Za Zd-x Za-y Zd;F YJ;Zx)aJ[p Za]=W[p Za][p[Ys]]zu qb dp{YQ gA=4096,hv=gA*4,gC=8192;qW U=uint64_t;qm bJ{U a[8]{};qr set Yv{a[i>>6]|=U(1)<<(i&63 zm qr gQ Yv{a[i>>6]&=~(U(1)<<(i&63)zm qf cg Yv Z{I(a[i>>6]>>(i&63))&1;}qf aO(Z bJ&b)Z{U v zg Z0 8 zK v|=a Zd&b.a Zd;I v!=0 zu;qm aS{bJ am,aK;U aV[16],qJ;F d,bq,gF Yf dq;};qm eA{ll dc;J val;float qA;F qI,hO,k,qp;};aS GA[gA],GB[gA];eA cl[hv],aG[gA];F cE Ze[gA],az[gC],bk,a4;bJ bh Ze,qD Ze,iQ Ze,b8 Ze;F f4 Ze Ze,cnt Ze;U bV Ze,op Ze,table[64][256];J w Ze Ze,hE Ze,cU,gM,bY=-1.25,e4=-.22,gamma=-.11,h8=-.016 Yf dY;F bt=7,fm zg J a5 zX fO=89;J qV=0.,iZ=.862;F cy=640,cm=120,aw=12,fg zo Yx rk(F x){I dY&&x?YE x:x;}ll ha zX gU zX ig zX f6 zX eh zX hc zg J cY,bp;aq aP;F hd Ze,gn Ze,h6 Ze,f3 Ze Yf dk=X;J cq=.285,shift=0.,gK Ze;qr aE(){shift=0. Zw zQ){zp aP.a[rk(t)],k=rk(ix Zc);hd Zh=k;gn Zg=t;h6 Zg=hd[t-1];f3[hd[t-1]]=k;}f3[hd[n]]zg Zx){J v zj cU,w Za[f3 Za]);gK Za=v;shift+=cq*(v-hE Za zm}qe J du(F k,Z bJ&r){zp f3 Zg;J a=k==n||r.cg(k zU?hE Zg:cU;J b=!x||r.cg(x)?gK Zg:cU;I a+cq*(b-a zm Yx ge(Z aS&z,F t,F k){I z.gF+z YT.cg(hd Zh)-(gn Zg<=t zm qr cW(zt YJ;
aS&bF=GA Zm;bF zW bF.dq ZE bF.bq zg aG Zm={0,0.,0.f YC 0 YC-1};a4 zo J q=zy max(Yc g,1);gM zj Yc g,1)*bN;cU=0.;U x=1399123439;Zx){qD Za zW iQ Za zW bh Za zW b8 Za zW cnt Za zg F u=p[rk(i)];op Za=dY?(U(V Zj.o)<<32)+V Zj.p:(U(V Zj.p)<<32)+V Zj.o;x^=x<<13;x^=x>>7;x^=x<<17;bV Za=x;zC zc j){F v=p[rk(j)];F r=dY?E[v]Zj.e:E Zj[v].e;w Za Zd=(dY?W[v]Zj:W Zj[v])+lround(zy an*r)-q*r Zi w Za Zd>=aa*bY||j==i zU b8 Za zN j zm hE Za=w Za[i==n?0:Ys];cU+=hE Za;}cU=cU/(n zU+e4 Yo;aE zn zE zc i zt u=p[rk(i)];Z eB&h=V Zj;iQ[dY?YE h.l:h.r]zN i);qD[max(dY?YE h.r:h.l,i-cm)]zN i);Z ZQ dd=dY?h.suc:h.aV Zi dd zS)bF.aK zN i)zH v:dd){F j=rk(ix[v]z1!bh Za.cg(j)){bh Za zN j);f4 Zd[cnt Zd++]=i zu bF YT zN i);bF.qJ^=bV Za;}aG Zm.val=shift-du(0,bF YT)zH t=2;t zc t)za q zg q<8 zf q)qD Zh.a[q]|=qD[t-1].a[q];U aL zg Z4){zG(j&31))bF.aV[j/32]=aL;aL+=op Zd;}Zu);table Zd Zg=table Zd[k&(YY)]+(i<=n?op Za:0 zm}qe U qz(Z aS&g,F k zt i=k>>5,b=i*4;qv r=qv(g YT.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);I g.aV Za+table Zl[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb gB{J cq=.41,aA=1.25;float bo Ze Ze;qr init(){zB{zp zr[rk(i)],r=dY?YE Zb l:Zb r Zq af Zp t=n;t>=i;--t zJ t<r&&!bh[t+1].cg(i)){af+=zY F(op Za))*F(op[t+1]>>32)-zY F(op Za>>32))*F(op[t+1]);af zj af,0LL ZS af zg bo Zh Za=float(cq*zd aA Yo,gM*af)zm}}qe J fo(Z aS&g,F t,F first){zb first>t)I 0.;J q=0. Yr first>>6;i<=(t>>6)ze{
U ay=g YT.a Za zD i==t>>6)ay&=~U(0)>>(63-(t&63 zv qh(ay){q+=bo Zh[64*i+qq(ay)];ay&=ay-1 zu I q zu qe float iv(){zb bk<=cy)I-1e30f;qC(cl,cl+cy,cl+bk,[](Z eA&a,Z eA&b){I a.qA>b.qA;});bk=cy;I cl[cy].qA;}qf optimize(zz J aT=ae;cW zn gB::init zn aS*au=GA,*qp=GB Zw zQ zJ zL bk zg float dm=-1e30f zH g zg g<a4 zf g){zG(g&255)&&zL aS&z=au[g]zf ig;F f zX aj zg Zr 8 ze{U ay=z YT.a Za YP f&&ay)f=i YK(ay);U d=ay&iQ Zh.a Za zD d){zb aj||(d&(d-1))){aj=ZF qi;}aj=i YK(d zm}zb aj<0)Y Zi t-f>cm zJ aj&&aj!=f)Y;aj=f;}J iR=gB::fo(z,t,f);F d=z.d+z YT.cg(t)Z9 cv ZA(F k){++ha;F nd=d-(k<=t),bd=ge(z,t,k z1 zd nd,bd)>aw)I;U a=qz(z,k)Zq eS=zY F(op Zg))*F(a>>32)-zY F(a))*F(op Zg>>32);J val=-1e100;F ja=-1 Zw h=z.bq;h ZD h=aG ZC.qp){++gU;J r=aG ZC.val+w[aG ZC.k]Zg zD r>val)val=r,ja=h;}val-=gM*eS zD z YT.cg(YY))val+=(1.-cq)*(cU-hE[YY]);F b=h6 Zg zD z YT.cg(b))val+=cq*(cU-gK Zl z1 t==n)val+=w Zg Zm-du(k,z YT);J jq=dk?nd+cq*(bd-nd):J(zd nd,bd zv float a8=val+iR-(k<=t?gB::bo Zh Zg:0.f)+aa*jq*(gamma+h8*jq)Zi fg&&((k==t&&z.dq)||(k==hd Zh&&!z.gF)))a8=1e30f zD a8<dm)I;cl[bk++]={aG[ja].dc+eS,val,a8,ja,g,k,nd}zD bk==hv)dm=iv(zm zD aj){zb z.aK.cg(aj)&&qD Zh.cg(aj))cv(aj ZS{Zr 8 ze{U ay=z.aK.a Za&qD Zh.a Za YP ay)Y zD bY>-9.){U iK Zp h=z.bq;h ZD h=aG ZC.qp)iK|=b8[aG ZC.k].a Za zD i==f/64)iK|=U(1)<<(f&63);ay&=iK;}qh(ay zt k=i YK(ay);ay&=ay ZF cv(k zm}}}zG bk zh iv zn f6+=bk Zi t==n zP qK(az YC qB az);a4 Zp h zg h<bk zf h){qc u=cl ZC;F k=u.k;
cE Zh ZC=(u.qI<<9)+k;Z aS&z=au[u.hO];bJ r=z YT;r.gQ(k);U qJ=z.qJ^bV Zg;F dS=qJ&(gC-1)Ye(az[dS]){ZQ aT=qp[az[dS]-1]Zi aT.qJ==qJ&&!memcmp(&aT YT,&r,qB r)zP dS=(dS zU&(gC-1 zm zG az[dS]){aS&y=qp[a4];az[dS]=++a4;y=z;y.qJ=qJ;y YT=r;y.gF=ge(z,t,k);y.d=u.qp;y.bq=ZF y.dq=!y.d;y.aK.gQ(k);Zr cnt Zg ze{F v=f4 Zg Za YP r.aO(bh[v]))y.aK zN v zm za i=(k>>5)ZZ i<=n/32 ze y.aV Za-=op Zg;}aS&y=qp[az[dS]-1];u.qp=y.bq;y.bq=h;u.val-=du(k,r);aG ZC=u;}swap(au,qp zm++eh;cY=-1e90;F at=ZF Zr bk ze zb cl Za.val>cY&&Yc c+cl Za.dc<=B)cY=cl Za.val,at=i zD at<0 zh aq cI=qo;cI.a[rk(n)]=zr[rk(cl[at].k)]Zw i=n-1,h=cl[at].qI;i;--i zt z=cE Za ZC;cI.a[rk(i)]=zr[rk(z&511)];h=z>>9;}cI.qO Zk cI Ya>ae+1e-14){++hc;af=cI;ae=cI.qk zn bp YO(Q+100000*(n-1)zm zx}qf cn=X;qr fE(J ai){zG cn&&ai>=.25){aP=af;cn=qn zu qr final(zz J qt=zi Zi qt+.004 Z8)I;qo=af;YD a5=0. YP cn)aP=qo;zB{zp zr Za;a5+=zd i-le(x),120)+zd ri(x)-i,120 zm a5*=.5/n zD a5>fO)I;J bu=qt+(ql-qt)*(a5>53?.55:.92);J gS=sqrt(480./n)*qY(sqrt((bu-qt)/.49),.25,1.1);F qX=qY(F(cy*gS),64,1800),dA zg J el=0.;Zr bt ze{J a=zi,qU=bu-a Zi qU<.004||dA>=3 zP dY=(i+fm)&1;qo=af;YD dk=i>=3;cy=qX zD i>=2){cy=qY(F(qX*(.72+fu()*.93)),64,2048);cm=43+aQ(137);bY=-.95-.55*fu zn gamma=-.038-.14*fu zn e4=-.095-.215*fu zn h8=-.004-.018*fu(Z3 el>0 zJ qU<el*74 zP cy zM cy,F(zd 3000.,qU*.82/el))zm J c7=ae YP optimize(bu)zP J d6=(zi-a)/cy;el=el?.4*el+.6*d6:d6 zD ae>c7+1e-14)dA zg qx++dA;}qV+=zi-qt zu qb hB{
J qk Ze,he;J hH(F t){I qY(.83*qk Zh,-.65 Yo,.65 Yo zm qr i4(F t,J qp){J y zj 0.,qp)-max(0,-W[zr Zh][zr[t+1]]);J a=qY(y,-2. Yo,2. Yo);he+=.0017*(a-he);qk Zh+=.116*(a-he-qk Zh zm}qb as{F ci=1,fQ=5;J dz=.09,hN=.35,f9=.14,g6=.69 Zq fT,f0,fw,ej;qm fz{cJ a6,other;F br,qX,qg;J ar,gF Yf cs;qr reverse(zV ho&ds){ds.iy(qX);F a=a6.a,b=a6.b,c=a6.c,d=a6.d;cJ m{a,a+d-c,a+d-b,d YC{}};m.gR zn m.apply zn za i:{a,b,c,d})aJ[zr Za]=W[zr Za][zr[Ys]];--b4::qg zu;}F ei=7;J hP=.275,iW=.067,iA=.94;J iV=.47,jf=.59,eu=.024,iM=.32;J fK=1.,i7=.50,iz=1.012,ee=2.3,d6=.8;F iP=9,hK=43,fL=40,f8=3;qb ex{YQ K=4;F aU Ze,bi Ze,aH,hg Ze,target Ze Ze,bL Ze;F q,cB[K]Ze,qs[K]Yf cK Yv{ZK<bL Za Yg zt j=target Za Zg zD bi Zd==aH)Y;zG aU Zd){aU Zd YI I qn zu ZK<bL Za Yg zt j=target Za Zg zD bi Zd==aH)Y;bi Zd=aH zD cK(aU Zd)){aU Zd YI I qn zu YS}qf gc(qf){zB{aU Za=hg Za=bL Za zg zF=i ZZ j zc j){zp zr Za,y=zr Zd zD aC Zc Zf||Zb r<=V Zf.l)target Za[bL Za++]=j zu za i=n;i;--i){++aH;cK(i zm q YU zb aU Za)hg[aU Za]YI qx++q Zi q>K||q<2 zh q YU zG aU Za){qs[q]zg zF YI j;j=hg Zd)cB[q][++qs[q]]=zr Zd zf q;}I qn zu qb hy{qW fy=qv char;qu J e9=-1e90;YQ aA=80000000;F d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;F gd[4][4]Ze,qj[4]Ze,cQ[4]Ze,beg Ze,L Ze,H Ze;F jo Ze Ze,b3 Ze Ze,aH Ze Ze,fj Ze,qU[4][4]Ze,qS[4][4]Ze;qm jk{F r zX m zX c zg unique_ptr<J[]>eN;unique_ptr<F[]>ed;unique_ptr<fy[]>trace;qr reserve(Yu b,F t){
zb r<a)eN.qF(),eN.qF(new J[r=a]z1 m<b)ed.qF(),ed.qF(new F[m=b])Zi c<t)trace.qF(),trace.qF(new fy[c=t]zm}dN;J a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;F hm,av,ie,qV;qe J ey(Yt k,F y){I co*(zY O Za[d Za]-O Za Zg)*V Zf.p-zY P Za[d Za]-P Za Zg)*V Zf.o zm qr ih(F dX zt id[]={0,1,2,3};Zr ex::q ze Z0 i zK zb ex::qs[id Za]>ex::qs[id Zd])swap(id Za,id Zd);Zr 4 ze{d Za=i<ex::q?ex::qs[id Za]:0 zH u zo u<=d Za zf u){F y=x Za Zj=ex::cB[id Za]Zj;ch Zf YI r Zf=u;O Za Zj=O Za[u-1]+V Zf.o;P Za Zj=P Za[u-1]+V Zf.p zu Zr 4 ze{za u zo u<=d Za zf u Z2 x Za Zj;lo Za Zj zj V Zf.l,lo Za[u-1]zU;Z0 4 zK gd Za Zd Zj=gd Za Zd[u-1]zH p:V Zf.aV)gd Za[ch[p]]Zj zj gd Za[ch[p]]Zj,r[p]zm hi Za[d Za]=n zH u=d Za;u;--u)hi Za[u-1]zM V[x Za Zj].r,hi Za Zj)ZF}F m YU{F y=zr Za;fj Zf=i zD ch Zf)beg[++m]YI}beg[m+1]=n ZZ zZ<4 zf j zt k Zp u zg u<=d Zd zf u){zb u>dX)lo Zd Zj zj lo Zd Zj,fj[x Zd[u-dX]]z1 u+dX<d Zd)hi Zd Zj zM hi Zd Zj,fj[x Zd[u+dX+1]]-1)Ye(k<d Zm&&gd Zm Zd[k+1]<=u)++k;qj Zd Zj=gd Zd Zm Zj;cQ Zd Zj=k zu zE<4 ze zZ<4 zK zb i!=j zt a zX b Zp u zg u<=d Za zf u){qh(a<=d Zd&&(hi Zd ZV<lo Za Zj||a<gd Za Zd Zj))++a Ye(b<d Zd&&lo Zd[b+1]<=hi Za Zj&&gd Zd Za[b+1]<=u)++b;qU Za Zd Zj=a;qS Za Zd Zj=b zu F l zX h zg zA<=m ze{qh(h<d Zm&&lo Zm[h+1]-h-1<=i)++h Ye(l<d Zm&&hi Zm[l]-l<i)++l;L Za zj l,beg[max(0,i-dX)]-i);H Za zM h,beg[zd m,i+dX)+1]-1-i zm J g zj 1,Yc g);co=g*bN Z9 al ZA(F u,F v){I E Zj[v].g-zy g*E Zj[v].e;};
za v zo v zc v){J qX=al(x[ch[v]][r[v]-1],v)zH u zg u zc u)w Zj[v]=al(u,v)-qX;}za u zg u zc u)ZK<=d Zm Yg){a Zj Zg=w[x Zm Zg]Zj;b Zj Zg=w Zj[x Zm Zg];z Zj Zg=ey(0,k,u zm}qW D2[[gnu::vector_size(16)]]=J;qW I2[[gnu::vector_size(16)]]=ZL;qe D2 load(Z J*p){D2 v;qQ(&v,p,16);I v;}qe I2 fY(Z ll*p){I2 v;qQ(&v,p,16);I v;}qe qr store(qr*p,Z ZQ v){qQ(p,&v,16 zm qe D2 mx(D2 x,D2 y){I x>y?x:y;}J bm(F dX,aq&out,zz av=ie=qV=hm zg zG ex::gc(X)||ex::q>4){hm=2;I e9;}ih(dX);F K=d Zm Zn A=d[1]Zn B=d[2]Zn C=d[3]Zn sz=B*C*K;dN.reserve(4*sz,A*B*C,zd aA,A*sz zv J*eN=dN.eN.get zn F*ed=dN.ed.get zn fy*trace=dN.trace.get zn qK(aH,-1,qB aH);F v[4]Ym dh[]={0 YC C,1}zH&u=v[1];u<A zf u)za v2=qU[1][2]Zj;v2<=qS[1][2]Zj zf v2){v[2]=v2 Zw v3 zj qU[1][3]Zj,qU[2][3][v2]),e zM qS[1][3]Zj,qS[2][3][v2]);v3<=e zf v3){zG(ie++&1023)Yq Z8){hm zo I e9;}v[3]=v3;F h=u+v2+v3;F l=L ZC,p=H ZC,id=v2*C+v3;zE<4 ze{F j=v Za;l zj l,max(qj Za Zd,lo Za Zd-h zv p zM p,zd cQ Za Zd,hi Za Zd-h)Z3 l>p)Y zD av+p-l+1>aA){hm=3;I e9;}ed[u*B*C+id]=av-l;fy*h2=trace+av;av+=p-l+1 Zq hl Ze;qK(hl+l YC(p-l zU*qB(ll zv J*gf=eN+id*K;F qP[]={0,x[1]Zj,x[2][v2],x[3][v3]};zE<4 ze{J*bP=gf+i*sz YP v Za){fill(bP+l,bP+p Zn e9 z1!h)bP Zm zg Y;}F j=v2-(i==2),k=v3-(i==3)Zi aH Zd Zg!=u-(i==1)){fill(bP+l,bP+p Zn e9);Y;}F ll zj l,jo Zd Zg),rr zM p,b3 Zd Zg)Zi ll>rr){fill(bP+l,bP+p Zn e9);Y;}fill(bP+l,bP+ll,e9)Y2(bP+rr Zn bP+p Zn e9);F y=qP Za;J f zg
za c zo c<i zf c)f+=ey(c,v[c],y);J d1=i==1?0:w[qP[1]]Zf,d2=i==2?0:w[qP[2]]Zf,d3=i==3?0:w[qP[3]]Zf;J*gr=gf-dh Za*K;F k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gr+k)+load(a Zf+k),e1=load(gr+sz+k)+d1,e2=load(gr+2*sz+k)+d2,e3=load(gr+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bP+k,e+load(z Zf+k)+f);store(hl+k,fY(hl+k)|(t<<(i*2))zm za k=k0;k<=rr Yg){J e0=gr Zg+a Zf Zg,e1=gr[sz+k]+d1,e2=gr[2*sz+k]+d2,e3=gr[3*sz+k]+d3;J p0 zj e0,e1),p1 zj e2,e3);F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zv bP Zg zj p0,p1)+z Zf Zg+f;hl Zg|=t<<(i*2 zm}gf[l]=h?e9:0.;h2 Zm=hl[l]zH k=l ZZ k<=p Yg){J e0=gf[YY],e1=gf[sz+YY]+b[qP[1]]Zg,e2=gf[2*sz+YY]+b[qP[2]]Zg,e3=gf[3*sz+YY]+b[qP[3]]Zg;J p0 zj e0,e1),p1 zj e2,e3);h2[k-l]=hl Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zv gf Zg zj p0,p1 zm++qV;aH[v2][v3]=u;jo[v2][v3]=l;b3[v2][v3]=p zu J af=e9;F h=ZF Zr 4 ze zb eN[(i zU*sz-1]>af)af=eN[(i zU*sz-1],h=i zD h<0){hm=4;I e9;}Zr 4 ze v Za=d Za;out=qo zH t=n;t;--t zt where=ed[(v[1]*B+v[2])*C+v[3]]+v Zm;
#line 577 "RankPort-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zj 1,Yc g),i6=ZB g-Yc g-co*(ZB c-Yc c)-g*zy(ZB e-Yc e);I i6 zu qb hy{F cm=8,dB,hc,all;J il,d4 Yf ik(zt cH[4],c YU{zp af.a Za,j zg for(;j<c zf j zt z=cH Zd zD aC Zv Zc||V Zv.r<=Zb l zP}zb j==c zJ c==4 zh cH[c++]=x zu zx}qr et(zz YA zD qj+.01 Z8||!ik())I;qo=af;zG ex::gc(X))I;F av zo Zr ex::q ze av*=ex::qs Za ZZ F dX=av<(ql-qj)*25.e6?n:zd n,cm);F dA zg Zr 20&&dA<2 Yq+.005<ql ze{aq out;J bp=bm(dX,out,ql-.003 z1 hm)qi zf dB;all+=dX==n Zi bp>1.e-8&&ZB c<=B&&ZB qk()>ae ZO){J aT=ae;qo=out;qR()zf hc;dA zg d4 YO(Q+100000.*(n-1)ZS{zb dX==n zP dX zM n,dX*2)zf dA zu il=zi-qj zu qb bS{qW Bits=Zs;J qk(ll c,F g,F r){I(g==0&&n>1?-60.:log((J)max(1,g)))-c*bN-zy r;}qf fv(aq&p){Bits qV;zB{zp p.a Za zD x<1||x>n||qV Zc||Zb l>i||Zb r<i||(bZ Zc&~qV).any()zh qV zN x zm I p.c<=B;}}qb b5{YQ M=10,T=ZN M;qm iG{F a,b,o,p,qj,l,r;};qm bW{ll c;F g,r,cz;};qm hC{F cz,v;};qm hq{F m zX L[M],R[M],bh[M],dj[M];iG q[M];aM bp[M][M]Zq a3,d9[M][M];F df,dg,iS[M+1]Zq O[T],P[T],ce[T],hD;F bb[M],qw[M+1];};F g5,a2,fN,ir,cP,fw,hI;J ar,ck Yf ii(hq&d,Zz YH aR,F qN){Z F m=d.m=aR.qs Zk m<2||m>M Yw a7 Ze,qA Ze,ff Ze Ym dW Ze zW fill(a7,a7+N,-1);Zr m ze{F t=aR Za zD t<1||t+qN-1>n||(i&&aR[ZU]+qN>t)zh zp ZY Zh,y=ZY[t+qN-1];a7 Zc=a7 Zf YI d.q Za={x,y,Zb o+(qN>1?V Zf.o:0),Zb p+(qN>1?V Zf.p:0),t,max(Zb l,V Zf.l-qN zU,zd Zb r,V Zf.r-qN zU};d.dj Za=i&&aR[ZU]+qN==t;}
Z4 zt z=ZY Zd;qA Zv=j Yf fixed=a7 Zv<0;ff Zd=ff[Z1]+(fixed?V Zv.o:0);dW Zd=dW[Z1]+(fixed?V Zv.p:0);}d.a3=a.c;d.df=a.g;d.dg=a.e;d.hD Zp x zg x<m zf x){ZQ u=d.q Zc;F l=u.l,r=u.r,hj Zp z zo z zc z)zb a7 Zv<0){zb bZ[u.a]Zv||bZ[u.b]Zv)l zj l,qA Zv zU Zi aC[u.a]Zv||aC[u.b]Zv)r zM r,qA Zv-qN);}Z5 a7 Zv!=x&&(bZ[u.a]Zv||bZ[u.b]Zv))hj|=ZN a7 Zv;d.bh Zc=hj;d.L Zc=l;d.R Zc=r;d.hD+=u.p Zw k zg k<m Yg){Z F t=aR Zg;d.d9 Zg Zc=zY ff[t-1])*u.p+zY dW[n]-dW[t+qN-1])*u.o;d.bp Zg Zc={0,0};zG d.dj Zg)d.bp Zg Zc=d.bp Zg Zc+E[ZY[t-1]][u.a]Zi k+1==m||!d.dj[k+1])d.bp Zg Zc=d.bp Zg Zc+E[u.b][ZY[t+qN]]Zi l<=t&&t<=r)d.bb Zg|=ZN x;}d.a3-=d.d9 Zc Zc;d.df-=d.bp Zc Zc.g;d.dg-=d.bp Zc Zc.e Zi d.dj Zc){qc e=E[d.q[x-1].b][u.a];d.df-=e.g;d.dg-=e.e;}ZP zg y<x zf y)d.a3-=zY d.q Zf.o)*u.p;}d.O Zm=d.P Zm=d.ce Zm zg Z F gy=(ZN m)-1 Zw qw zo qw<=gy zf qw){zp zk(qv)qw),k=qw^(ZN x);ZQ u=d.q Zc;d.O[qw]=d.O Zg+u.o;d.P[qw]=d.P Zg+u.p;d.ce[qw]=d.ce Zg Zw v=k;v;v&=v-1){Z ZQ y=d.q[zk(qv)v)];d.ce[qw]+=zd zY u.o)*y.p,zY y.o)*u.p zm}I d.a3>=0&&d.df>=0&&d.dg ZD}qf cC(Z bW&a,Z bW&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf cv(ZR bW>&v,bW a,F aA){for(Z ZQ b:v)zb cC(b,a)){++cP;YS}size_t n zg for(Z ZQ b:v)zG cC(a,b))v[n++]=b;v.resize(n)Zi aA>0&&n>=size_t(aA)){qc key=[](Z bW&q)->J{I.000015*q.g-zy q.r-q.c*bN;}Z9 it=min_element(v zw v zO[&](qc x,qc y){I key(x)<key(y zm)Zi key(*it)>=key(a)){++hI;YS}*it=v.back zn v.pop_back()zf hI;}zx}
qf bm(aq&out,Zz YH aR,J ql,F aA,F qN=2){Z YA zD ql-qj<.003 zh hq d{}YP ii(d,a,aR,qN))I X zf g5;Z F m=d.m,gy=(ZN m)ZF ZR ZR bW>>h((ZN m)*m);ZR hC>aW{{0,-1}};aW.reserve(4096);J qX=a Ya,af=qX;F bK zg bW cL{}Z9 push ZA(F qw,F x,bW q){zb qw==gy){J cG=bS::qk(q.c,q.g,q.r z1 cG<=af ZO)I;af=cG;bK=aW.qs zn aW.qd({q.cz,x});cL=q;}qx{ZQ hJ=h[qw*m+x]YP cv(hJ,q,aA))I;aW.qd({q.cz,x});q.cz=F(aW zq)ZF hJ.qd(q);}}Zq bU[M][M+1]zW Z0 m zK{bU Zd[m]=ZW 55 zH k=m ZF k ZD--k)bU Zd Zg=(d.bb Zg&(ZN j))?zd d.d9 Zg Zd,bU Zd[k+1]):bU Zd[k+1];}qc eW ZA(F qw,F k,F y,F x,F rem,bW v){qc e=d.bp Zg Zc zD k&&d.dj Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.d9 Zg Zc+d.O[qw]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zq lower=d.ce[rem]+(d.O[qw]+d.q Zc.o)*d.P[rem]Zw d0=rem;d0;d0&=d0-1){lower+=bU[zk(qv)d0)][k+1]zD v.c+lower>B)I;}zb v.c+lower<=B){++ir;push(gy^rem,x,v zm}Zw x zg x<m zf x)zb(d.bb Zm&(ZN x))&&!d.bh Zc)eW(0 YC 0,x,gy^(ZN x),{d.a3,d.df,d.dg,0})Yf fx=qn Zw qw zo qw<gy zf qw){zb zi Z8||aW zq>195000){fx=X;qi;}F qU=d.bb[zs(qv)qw)]&~qw,k=zs(qv)qw z1!qU)Y;++fN Zw i=qU;i;i&=ZU){zp zk(qv)i z1 d.bh Zc&~qw)Y;Z F rem=gy^(qw|(ZN x zv za b=qw;b;b&=b-1){F y=zk(qv)b);for(qc v:h[qw*m+y])eW(qw,k,y,x,rem,v);}}}a2+=fx;Zy zG bK zh out=a Zw i=m ZF i ZD--i){zG bK zh Z qc z=aW[bK];Z qc q=d.q[z.v];ZB a[aR Za]=q.a zD qN>1)ZB a[aR Za+1]=q.b;bK=z.cz;}ZB qO Zk bK||ZB c!=cL.c||ZB g!=cL.g||ZB e!=cL.r||!bS::fv(out)zh++fw;Y1 af-qX);zx}}qb eb{
YQ gD=11;qm hn{F to;float ap;};qm gz{F n;F a[9];J v;};qm dK{zR at;J ap;};F eO,er,eV,gP,fS,ft,fA;J ar,ck;J qk(J G,ll ey,Z aM&e){I e.g-G*(bN*ey+zy e.e zm ZR dK>gL(Zz F cc,J bu){Z J G zj 1,a.g),iU=cc==0?.88:cc==1?.23:1.41;F P Ze Ym O Ze zW za k zo k zc k){zp ZY Zg;P Zg=P[YY]+Zb p;O Zg=O[YY]+Zb o;}ZR pair<float,F>>qT;array<ZR hn>,N>dL Z9 bx ZA(Yt j){Z zp ZY Za,y=ZY Zd Zq o=O[Z1],p=P[n]-P Zd Zi i<j)o-=Zb o;qx p-=Zb p Zq gE=zY O[ZU])*Zb p+zY P[n]-P Za)*Zb o;I o*Zb p+p*Zb o-gE;};zB{zG(i&7)Yq>=bu zP Z zp ZY Za;Z qc aT=E[ZY[ZU]]Zc+E Zc[ZY[Ys]];ZR hn>v;zF=Zb l;j<=Zb r zK zb abs(i-j)>1){Z F l=ZY[Z1],r=ZY[j+1],y=ZY Zd;Z qf a0=l&&aC Zc[l],b0=r&&bZ Zc[r]Zi(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;Z qc e=E[l]Zc+E Zc[r]-aT;J ap=qk(G,bx(i,j),e)+(1-iU)*G*bN*bx(i,j)-14500.*(a0+b0);ap+=cc==1?45.*zd 70,abs(i-j)):20.*zd 25,abs(i-j ZG ap>-45000.)v.qd({j,float(ap)});}qc eK=[](qc a,qc b){I a.ap>b.ap;}Zi v zq>gD){qC(v zw v.qt()+gD,v zO eK);v.resize(gD zm zG v zS){sort(v zw v zO eK);qT ZX(-v Zm.ap,i);dL Za=qM(v zm}F eZ zM 27,F(qT zq ZG F(qT zq)>eZ)qC(qT zw qT.qt()+eZ,qT.ql(zv qT.resize(eZ);sort(qT zw qT.ql(zv ZR dK>out,aT Z9 cv ZA(Z gz&b,J cG){zR at(b.a,b.a+b.n);sort(at zw at.ql(zv cG+=480.*b.n;for(ZQ u:aT)zb u.at==at){u.ap zj u.ap,cG);I;}aT.qd({qM(at),cG});}Z9 cmp=[](qc a,qc b){I a.v>b.v;};for(qc[_,u]:qT)zb zi<bu){ZR gz>bf{{1,{u},0.}},qp;float i8=-95000.f;
za d zo d<=7&&!bf zS Yq<bu zf d){qp Zt for(Z ZQ b:bf)for(qc[j,ap]:dL[b.a[d-1]]){zb j==u&&d>=3){++gP;cv(b,b.v+ap);Y;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<i8)Y;gz v=b;v.a Yl=j;v.n=d ZZ v.v+=ap;qp.qd(v)zf eV;}zb qp zq>11){qC(qp zw qp.qt()+11,qp zO cmp);qp.resize(11 zm bf.swap(qp);}}qc qA=[](Z ZQ a,Z ZQ b){I a.ap>b.ap;};sort(aT zw aT zO qA);Z F b3=min<F>(17,aT zq);fS+=aT.qs zn Zr b3 ze{zb zi>=bu zP zb i<8)ZB qd(aT Za);zF=i ZZ j<b3 zK{zR v;set_union(aT Za.at zw aT Za.at zO aT Zd.at zw aT Zd.at zO back_inserter(v ZG v zq<5||v zq>b5::M||v==aT Za.at||v==aT Zd.at)Y Yf dup=X;for(Z ZQ z:out)zb z.at==v){dup ZE qi;}zG dup)ZB qd({qM(v),.56*(aT Za.ap+aT Zd.ap)+2500.})Zi out zq>=27 zP}zb out zq>=27 zP}sort(out zw out zO qA);I out;}qf et(aq&out,Zz F cc,zz Z YA zD n<31||ql-qj<.025 zh++eO Z9 a4=gL(a,cc,zd ql-.010,qj+.047 ZG a4 zS)I X zf er;aq af=a Yf good=X;F k zg for(ZQ[v,r]:a4){zb zi+.004 Z8||k>=10)qi Yg zf ft;aq p zD b5::bm(p,a,v,zd ql,zi+.018),19,1)&&p Ya>af Ya ZO){af=p;good=qn zf fA;}}Zy zG good zh out=af;Y1 af Ya-a.qk(zv zx}}qb b6{YQ iB=6;qm cw{F i zX j zX k zX eQ zX eR zg ll al zg aM g{};J qA=-1e90;};qm iD{cw a[iB];F n zg};F h5,a2,ga,ip,dD,fc,ck,gi;ZL ft,cE,rej;J bp,ar;qr qy(iD&b,cw x){F k zM b.n,iB-1 z1 b.n==iB&&x.qA<=b.a Zg.qA)I Ye(k&&x.qA>b.a[YY].qA)b.a Zg=b.a[YY],--k;b.a Zg=x;b.n zM iB,b.n zU;}
aM qU(Zz Yt j){I E[ZY[ZU]][ZY Zd]-E[ZY[ZU]][ZY Za];}aM qS(Zz Yt j,F w){I E[ZY[j+w-1]][ZY[i+w]]-E[ZY[i+w-1]][ZY[i+w]];}cw fG(Zz Z ll*O,Z ll*P,Yt j,F w){ll q=O[i+w-1]-O[ZU],r=O[j+w-1]-O[Z1],p=P[i+w-1]-P[ZU],s=P[j+w-1]-P[Z1]Zq ey=(r-q)*(P[Z1]-P[i+w-1])+(p-s)*(O[Z1]-O[i+w-1])+r*p-q*s;aM e=qU(a,i,j)+qS(a,i,j,w)+qU(a,j,i)+qS(a,j,i,w);I{i,j,w,F(r-q),F(s-p),ey,e};}qf fJ(cw a,cw b){za i:{a.i,a.j})zF:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx YS}pair<ll,aM>hZ(Zz cw x,cw y){ll c=x.al+y.al;aM e=x.g+y.g;F L[2]={x.i,x.j},R[2]={y.i,y.j}Z9 hL ZA(F a0,F a1,F b0,F b1){I E[ZY[a1]][ZY[b1]]-E[ZY[a1]][ZY[b0]]-E[ZY[a0]][ZY[b1]]+E[ZY[a0]][ZY[b0]];}Zw p zg p<2 zf p)za q zg q<2 zf q){Z F i=L[p],j=R[q],sign=(p==q?1:-1)Zi i<j){c+=zY sign*x.eQ)*y.eR Zi i+x.k==j)e=e+hL(i+x.YY,L[p^1]+x.YY,j,R[q^1]);}qx{c+=zY sign*y.eQ)*x.eR Zi j+y.k==i)e=e+hL(j+y.YY,R[q^1]+y.YY,i,L[p^1]);}}I{c,e};}J ap(ll t,F g,F r){I(g?log(J(g)):-60.)-t*bN-zy r;}qf et(aq&out,Zz J bu){zb n<24||zi+.009>=bu zh++h5;Z J t=zi,gw=t+.70*(bu-t),e8 zj 1,a.g),hk=zy e8,pay=e8*bN Z9 L=Yd>>(),R=Yd>>zn ll O Ze{},P Ze{};zB{O Za=O[ZU]+V[ZY Za].o;P Za=P[ZU]+V[ZY Za].p;}qc bD ZA(aM e){I e.g-hk*e.e;}Zw w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zi>=gw)Y;F l Ze,r Ze;Zs dV Ze,dd Ze;zE+w-1 zc i){l Za zo r Za=n-w ZZ Z0 w zK{zp ZY[i+j];l Za zj l Za,Zb l-j);r Za zM r Za,Zb r-j);
dV Za zN x);dd Za|=bZ Zc;}}zE+w*2 zc i){zb(i&7)==0 Yq>=gw zP F z=w>=5?1:0;zF zj i+w Zn l Za);j<=r Za zK{zb i<l Zd||i>r Zd||(dd Zd&dV Za).any())Y;++ft;cw q=fG(a,O,P,i,j,w);J v=bD(q.g)-pay*q.al;YX(qU(a,i,j zv qy((*L)Za Zv,q);YX(qU(a,j,i zv qy((*L)Zd Zv,q);YX(qS(a,i,j,w zv qy((*R)[i+w-1]Zv,q);YX(qS(a,j,i,w zv qy((*R)[j+w-1]Zv,q);}}}J aT=a Ya,af=aT ZO Yf fw=X Zw k zo k<n Yg){zb(k&7)==0 Yq+.0007>=bu zP for(ZQ a0:(*R)Zg)for(ZQ a1:(*L)[k+1])Zr a0.n ze Z0 a1.n zK{cw x=a0.a Za,y=a1.a Zd Zi fJ(x,y))Y;++cE Z9[ey,e]=hZ(a,x,y);Z ll c=a.c+ey Zi c>B)Y;Z qf m0=a.c+x.al>B||ap(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<aT ZO;Z qf m1=a.c+y.al>B||ap(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<aT ZO;zG m0&&!m1)Y;Z J v=ap(c,a.g+e.g,a.e+e.e z1 v<=af)Y;aq q=a Z9 io ZA(cw z){Zr z.k ze swap(q.a[z.i+i],q.a[z.j+i]zm;io(x);io(y);q.qO Zk q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}Zs bi Yf cs ZE zB{zp q.a Za zD Zb l>i||Zb r<i||(bZ Zc&~bi).any()){cs=X;qi;}bi zN x);}zG cs)Y;Z F width zj x.k,y.k);Y1 width);gi zj gi,2*(x.k+y.k zv dD+=m0&&m1;fc+=a.c+x.al>B||a.c+y.al>B;af=v;out=q;fw ZE}}++a2 Zi fw){++ga;bp zj bp,af-aT zm ar+=zi-t;I fw;}}

qr fF(zz zb zi Z8)I;qo=af;YD hS zn bv::et(zd ql-.2,zi+.15 zv b4::init zn Zr 4096 ze{cF Za=-log(-log((i+.5)/4096. zv cF[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm YA,dr=hP Yo;Zx)aJ[zr Za]=W[zr Za][zr[Ys]];F b7 zX b2 zg ll e5 zX jh zX im zX i9 zX aH zg J bf=qj Ye(qn){zb(eP&15)==0||aB-aH>=250000){bf=zi;aH=aB;}zb bf Z8)I;J ai=Yp qG qf gx=X;zG gx&&ai>.38&&n>=39&&ql-bf>.27){gx ZE aq q Zi eb::et(q,af YC zd ql-.084,bf+.164))&&q Ya>ae ZO){qo=q;qR zn YD zC zc j)aJ[zr Zd]=W[zr Zd][zr[j+1]];}bf=zi zD bf Z8)I;ai=Yp}qG qf fe=X;zG fe&&ai>.60&&n>=31&&ql-bf>.29){fe ZE aq q Yf got=b6::et(q,af,zd ql-.14,bf+.107 zv
#ifndef SEAM_BLOCKS_KEEP
zb got&&q Ya>ae ZO){qo=q;qR()zf b6::ip;YD ZK zc k)aJ[zr Zg]=W[zr Zg][zr[k+1]];}
#endif
bf=zi zD bf Z8)I;ai=Yp}dp::fE(ai z1 dp::bt&&ai>=dp::iZ){aq current=qo;J aT=ae;hy::et(ql);dp::final(ql);qo=ae>aT+1e-12?af:current;YD Zx)aJ[zr Za]=W[zr Za][zr[Ys]];dp::bt zg bf=zi zD bf Z8)I;ai=(bf-qj)/(ql-qj zm eC r{};r.ac=aQ(n zU;F jg=(ei&2)?aQ(f8):3;Z0 jg zf j zt d=aQ(n zU Z9 w=[](F k){I W[zr Zg][zr[k+1]];}zD w(d)<w(r.ac))r.ac=d;}++eP;F lo=n,hi zg F cb=(ei&2)?iP+aQ(hK):4+aQ(14);cJ aW[64];zV ho ds;copy_n(zV h9,2,zV bw)Z9 cR ZA(F e){zp zr[e],y=zr[e+1];F*p=&W Zc Zf;ds.c7(*p,-zV S*(1+zV bf)zm;J T=(ei&1)?dr:aa*(hP*(1.-ai)+.006*ai);aq hT,gX=qo;J gW=qo Ya,g2=ae;J dU=-1e100;F be zg as::fz ad{};YR hu wait{},d4{}Yf bH=X,dO=X,js=X,ea=X,contains=X Yf c1=X,bC=X zH k zg k<cb Yg){r.beta=(k+1==cb)?0.:iA+fu()*(iz-iA);r.ev=aa*iW*(1.-i7*ai)*fu zn r.dQ=Yc g*bN;zV bf=k;r.cW(wait,k+2<cb,k);r.scan Zk k&&bs&&aW[YY].b==aW[YY].c&&zV bw Zm&&aQ(100)<dG){qc p=&aW[YY]Zi bs>1){bx<1>(r,p);bx<-1>(r,p ZS zb Z6 1)bx<1>(r,p);qx bx<-1>(r,p Z3 aQ(100)<em&&((Z6 1)?bx<1>(r):bx<-1>(r)))++eg zD k)hB::i4(r.ac,r.ao)Zi ad.cs){qW qb as zf fT;J cN=ad.ar+max(0.,r.ao)Yf back=cN+dz Yo<ad.gF+hB::hH(ad.br z1 ci==2)back=back&&k<=2 Zi ci==3)back=back&&ai>.42 zD back){++f0;ad.reverse(ds);wait=d4;bH=js;dO=ea;--k;c1 ZE r.qM=ad.other;r.qp=ad.br;r.ao=ad.gF;r.qL=-1.e100 zf ad.qg;}ad.cs=X;}zb r.ao<-1e10 zP J qz=Yc qk zn F fU=ds.qV;zV bf=k;d4=wait;js=bH;ea=dO;bH|=dO;cJ q=r.qM;aW Zg=q;q.gR zn
cR(q.a);cR(q.b);cR(q.d z1 q.b!=q.c)cR(q.c);lo zM lo,q.a);hi zj hi,q.d);q.apply()zf d7 Z9 cZ ZA(F i zt&w=W[zr Za][zr[Ys]];ds.dC(w);aJ[zr Za]=w;};cZ(q.a);cZ(q.d);cZ(q.a+q.d-q.c z1 q.b!=q.c)cZ(q.a+q.d-q.b);qR zn r.ac=r.qp Zi(YR ci&1)&&k+1<cb)dO=wait.apply(q,r.ac);J val=Yc qk zn b4::sample(r.ac,val)Zi val>dU){hT=qo;dU=val;be=k ZZ bC=c1;contains=bH zD c1)++as::fw;}zb as::ci&&ad.qg<as::fQ&&r.ao-r.qL<as::g6 Yo&&k+1<cb){J ar=(val-qz)*an zD ar<r.qL-as::f9 Yo){ad.a6=q;ad.other=r.bn;ad.qX=fU;ad.ar=ar;ad.br=r.aE;ad.gF=r.qL-as::hN*r.ev*3.;ad.cs=qn zu zb(d7&63)==0||aB-aH>=250000){bf=zi;aH=aB zD bf Z8 zP}zb ei&4){J de=(val-gW)*an-zd 0,W[zr[r.ac]][zr[r.ac+1]])Zi(YR ci&4)&&k+1<cb)de+=wait.g1 Zk de<-(iM Yo+ee*T)&&!ad.cs)qi zu ds.iy Zk b4::qg)b4::cQ(b4::qg>=cb)zf b2 Zi be&&dU>gW+T/an*gV[Z6 65535]){qo=hT zD dU!=gW){++b7;jh+=be;}qx++i9 Zi ae>g2){++e5 zD contains)++YR fZ zD bC)++as::ej zu qx{++im;qo=gX;}zb(ei&1)&&b2>=fL){J target=iV*pow(1.-ai,fK)+eu;dr=qY(dr*exp(d6*(target-J(b7)/b2)),.004 Yo,jf Yo);b7=b2 zg}zb(ei&8)&&qo Ya<ae-24.*T/an){qo=af;lo zg hi=n;}zb hi>lo zJ(hi-lo)*12>n)YD qx bE(lo Zn hi)Yr lo;i<=hi ze aJ[zr Za]=W[zr Za][zr[Ys]];}b4::sync(zm}qb iE{qW qb dp;F cB Ze,dP Ze,bl Ze,first Ze Ze,ht[gA*8]Zq aX Ze,dB,av,eJ,iw;bJ by Ze;qm hA{ll qk;U qJ;F aP,k;}ag[gA*2];F gO(F t,Z bJ&am zt d=t ZF for(;;zt b=first Zh Yl,cr zg Zr 8 ze cr+=__builtin_popcountll(am.a Za&by Zl.a Za);F qg=t-1-(b-bl Zl)+cr zD qg==bl Zl)I b zD qg<0||qg>=d)I 0;d=qg zu
qf bm(J ql,F aA,qf ax,ll bc){++dB;aS*au=GA,*qp=GB;aS&bF=au Zm;bF zW F qA Ze,l Ze,o Ze,p Ze,freq Ze zW zB{cB Za YI o Za=ax?V Za.p:V Za.o;p Za=ax?V Za.o:V Za.p;}sort(cB Zn cB+n Zn[&](ZM){F z=o Zc*p Zf-o Zf*p Zc;I z?z<0:x<y;});Zx){cnt Za zg bh Za zW qD Za zW by Za zW}U aL zX cp=479811351 Zq c2=c3;op Zm YU{zp cB Za;qA Zc YI dP Za=ax?YE Zb l:Zb r;l Za=ax?YE Zb r:Zb l;++freq[dP Za];qD[l Za]zN i);by[dP Za]zN i z1!(i&31))bF.aV[i/32]=aL;op Za=(U(p Zc)<<32)+o Zc;c2+=zY F(aL))*p Zc;aL+=op Za;cp^=cp<<13;cp^=cp>>7;cp^=cp<<17;bV Za=cp;bF YT zN i);bF.qJ^=bV Za;}zB{zp cB Za;aX Za zg zZ<i zf j Z2 cB Zd zD dP Za<=l Zd||(ax?bZ Zc Zf:aC Zc Zf))aX Za+=o Zc*p Zf-o Zf*p Zc;}c2+=aX Za;Z ZQ qI=ax?Zb suc:Zb aV Zi qI zS)bF.aK zN i)YV qI){F j=qA Zf YP bh Za.cg(j)){bh Za zN j);f4 Zd[cnt Zd++]=i zu freq Za+=freq[ZU];bl Za=i-freq Za;Z0 8 zK{qD Za.a Zd|=qD[ZU].a Zd;by Za.a Zd|=by[ZU].a Zd zu zb c2>bc zh za t=n;t;--t)za d zg d zc d)first Zh Yl=bl Zh<=d?t:first[t+1]Yl;Zu);table Zd Zg=table Zd[k&(YY)]+(i<=n?op Za:0 zm F qg=1,sz=8 Ye(sz<8*aA)sz*=2;aG Zm.dc=c2 zH zQ zJ zL F ez zg ll dm=bc;qK(ht YC sz*qB(F zv qc gm ZA(){++iw;qC(ag,ag+aA,ag+ez,[](Z hA&a,Z hA&b){I a.qk==b.qk?a.qJ<b.qJ:a.qk<b.qk;});dm=ag[aA].qk;ez=aA;qK(ht YC sz*qB(F zv Z0 ez zf j zt u=ag Zd.qJ&(sz-1)Ye(ht Zj)u=(u zU&(sz-1);ht Zj=j+1 zu zH g zg g<qg zf g){zG(g&63)&&zL ZQ z=au[g];F b=gO(t,z YT)zf av;Zr 8 ze{
U qw=z.aK.a Za&qD Zh.a Za&by Zl.a Za Ye(qw zt k=i YK(qw);qw&=qw-1 zf eJ;U a=qz(z,k)Zq bA=zY F(op Zg))*F(a>>32)-zY F(a))*F(op Zg>>32)-aX Zg Zq v=aG[g].dc+bA zD v>dm)Y;U qJ=z.qJ^bV Zg;F u=qJ&(sz-1)Ye(ht Zj){ZQ aT=ag[ht Zj-1]zD aT.qJ==qJ){bJ x=z YT,y=au[aT.aP]YT;x.gQ(k);y.gQ(aT.k);zG memcmp(&x,&y,qB x)zP}u=(u zU&(sz-1 zm zG ht Zj){ht Zj=++ez;ag[ez-1]={v,qJ,g,k};}Z5 v<ag[ht Zj-1].qk)ag[ht Zj-1]={v,qJ,g,k}zD ez==aA*2)gm(zm}}zG ez zh zb ez>aA)gm zn qg=ez;Z0 ez zK{qc u=ag Zd;F k=u.k;cE Zh Zd=(u.aP<<9)|k;aG Zd.dc=u.qk;ZQ y=qp Zd;y=au[u.aP];y.qJ=u.qJ;y YT.gQ(k);y.aK.gQ(k)zH d zg d<cnt Zg zf d){F v=f4 Zg Yl YP y YT.aO(bh[v]))y.aK zN v zm za d=(k>>5)ZZ d<=n/32 zf d)y.aV Yl-=op Zg;}swap(au,qp zm aq q=qo Yr n,h zg i;--i zt z=cE Za ZC;q.a[ax?YE i:i]=cB[z&511];h=z>>9;}q.qO Zk q.c!=aG Zm.dc||q.c>bc zh qf bi Ze zW zB{zp q.a Za YP x||x>n||bi Zc||Zb l>i||Zb r<i zh ZP:Zb aV)zG bi Zf zh bi Zc ZE}qo=q;qR zn zx}qr find(zz za aA:{128,1024,4096})za r zg r<2 zf r){zb ah||zi Z8)I;bm(ql,aA,r,aA==128?ak.c:B zm}}qb iH{qW qb dp Yf h3(YH p,F*qz,F*aY,J ql,aq&res){YQ Q=11;F n0=p zq,q zX l[Q]Ym a[Q]Ze,o[Q]Ze Ym cx Ze Ym az Ze Ym da Ze[Q]zW U bR[Q],g0 zo{qW qb ex;zE<=n0 zT{aU Za=hg Za=bL Za zg zF=i ZZ j<=n0 ZJ)zb aC[Yj[p[ZU]]][Yj[p[Z1]]])target Za[bL Za++]=j;}za i=n0;i;--i)++aH,cK(i);zE<=n0 zT zb aU Za)hg[aU Za]YI zE<=n0 zT zG aU Za zJ q==Q zh zF YI j;j=hg Zd Z2 Yj[p[Z1]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu F first Ze Ym c2 Ze,qT Ze zH k zg k<n0;k++){zb k)cx Zg=cx[YY]+(p Zg!=p[YY]zU zD k&&cx Zg!=cx[YY])first[cx Zg]=k;az[cx Zg]=k;zp Yj[p Zg];c2 Zc zg qT Zc=n0 ZF qh(c2 Zc<n0&&!b8[c2 Zc].cg(x))c2 Zc++Ye(qT Zc>=0&&!b8[qT Zc].cg(x))qT Zc--;}zb q<2 Yw m=cx[n0-1],D zX hh[Q][Q];Zr q zT{bR Za=g0 zD g0>(~U(0))/(l Za zU zh g0*=l Za ZZ Z0 i ZJ)hh Za Zd=D,D+=(l Za zU*(l Zd zU Zw k:p)ZP zg y<l Za;y++)zb bZ[Yj Zg][a Za Zf])da[Yj Zg]Za=y ZZ}Z ll cu=ZW 60 Zi zY D)*(m zU>1300000||m>12||zY n0 zU*D>4500000 Yw qX[Q],qN zg Zr q zT qX Za=qN,qN+=l Za ZZ ZR ll>d((m zU*D),f((m zU*D),al(m*qN*q),mu(al zq)Zq g8 Ze zW qc dn ZA(F b,Yt s,F j){I((b*qN+qX Za+s)*q+j zm Z9 dh ZA(F k,Yt s,F j,F t Z2 a Za[s];ZQ x=V Zf Yf fail=da Zf Zd>t||max({s+t,c2 Zf,first[cx Zg]})>zd{s+t+n0-l Za-l Zd,qT Zf,k});I 4000000000LL*fail+zY o Za[s]+qz Zg+(q-1)*o Zd Zh)*x.p+zY aY Zg)*x.o;}zH b zg b<m;b++){F v=az Zl;F gp=aY[v]-aY[v+1],go=qz[v+1]-qz[v];Zr q zT{ll x Zp z zo z<=l Za;z++){ZQ u=V[a Za[z-1]];x+=zY gp)*u.o-zY go)*u.p;Z0 q ZJ)zb i!=j)al[dn(b,i,z,j)]=-x zu}F bt=m?20:0 Zw it zg it<=bt;it++){fill(d zw d zO cu)Y2(f zw f zO cu)Y2(mu zw mu zO cu);zE<q zT Z0 i ZJ zt w=l Zd Zn h=hh Za Zd;d[h+D*m+l Za*w+l Zd]=f ZC Zp b=m;b ZD b--)za s=l Za;s ZD s--)za t=l Zd;t ZD t--zt r=h+D*b+s*w+t,k=az Zl Zq&v=d[r]Zi b<m)v=d[r+D]+al[dn(b Yn)]+al[dn(b,j,t,i)]zD s<l Za)v zM v,d[r+w]+dh(k Yn,t zv
zb t<l Zd)v zM v,d[r+1]+dh(k,j,t,i,s)Z3 it<bt)za b zg b<m;b++)ZH l Za;s++)za t zg t<=l Zd;t++){F r=h+D*b+s*w+t,k=az Zl,u=dn(b Yn),v=dn(b,j,t,i z1 s<l Za)f[r+w]zM f[r+w],f[r]+dh(k Yn,t ZG t<l Zd)f[r+1]zM f[r+1],f[r]+dh(k,j,t,i,s zv ll z=f[r]+al Zj+al[v];f[r+D]zM f[r+D],z);z+=d[r+D]-d ZC;mu Zj zM mu Zj,z);mu[v]zM mu[v],z Z3 zL}za b=m ZF b ZD b--zt dw=az Zl ZZ ZR ll>u(qN),cA((q zU*(dw zU,cu),g7(cA);Zr q zT ZH l Za;s++){Z0 q ZJ)zb j!=i)u[qX Za+s]-=al[dn(b Yn)];}F W=dw ZZ cA Zm=g7[q*W]Zp k zg k<q;k++)ZP zg y<=dw;y++zt a=k*W+y,z=(q-k)*W+y zD cA ZV!=cu)ZH zd l Zg,dw-y);s++)cA[a+W+s]zM cA[a+W+s],cA ZV+u[qX Zg+s]z1 g7 Zv!=cu)ZH zd l[q-1-k],dw-y);s++)g7[z-W+s]zM g7[z-W+s],g7 Zv+u[qX[q-1-k]+s]zm g8 Zl=g8[b+1]+cA[q*W+dw]zD it==bt)Y;Zr q zT ZH l Za;s++){ll h=cu Zw v zg v+s<=dw;v++)zb cA[i*W+v]!=cu&&g7[(i zU*W+dw-s-v]!=cu)h zM h,cA[i*W+v]+g7[(i zU*W+dw-s-v]z1 h==cu)Y Zq he=h+u[qX Za+s]-cA[q*W+dw];Z0 q ZJ)zb i!=j)he+=mu[dn(b Yn)];Z0 q ZJ)zb i!=j){F k=dn(b Yn)Zq z=(he/q-mu Zg)/(m zU;al Zg+=z zD abs(al Zg)>(ZW 45)zh}}}}ZR ll>().swap(f);ZR ll>().swap(d);ZR ll>iJ((n0 zU*D);zE<q zT Z0 i ZJ){F w=l Zd Zn h=hh Za Zd zH k=n0 ZF k ZD k--zt b=cx Zg,iY=az Zl==k&&b<m Zw s=l Za;s ZD s--)za t=l Zd;t ZD t--zt r=h+D*k+s*w+t Z9 get ZA(ZM){I iJ[D*(k zU+h+x*w+y]+(iY?al[dn(b,i,x,j)]+al[dn(b,j,y,i)]:0LL zm Zq z=get(s,t)Zi k==s+t+n0-l Za-l Zd)z+=4000000000000LL;
zb s<l Za&&b8 Zg.cg(a Za[s])&&da[a Za[s]]Zd<=t)z zM z,get(s Zn t)+dh(k Yn,t ZG t<l Zd&&b8 Zg.cg(a Zd Zh)&&da[a Zd Zh]Za<=s)z zM z,get(s,t zU+dh(k,j,t,i,s zv iJ[r]=z zu zb zL}qm bW{ll ar;U key;F qP,aP;};ZR bW>bP={{0 YC 0,-1}};F ht zM n0+2,19);zR index(ZN ht);ZR pair<ll,F>>cS={{0,0}};F ez zg qh(!cS zS){pop_heap(cS zw cS.ql(zv qc[f,g]=cS.back zn cS.pop_back Zk bP[g].qP<0)Y;bP[g].qP=~bP[g].qP YP(++ez&255)&&zL bW qo=bP[g];F x[Q],k zX e8 zg Zr q zT x Za=Yc key/bR Za%(l Za zU,k+=x Za,e8+=o Za[x Za]zD k==n0){res=ak Ye(k)res.a[p[--k]]=~bP[g].qP,g=bP[g].aP;zx}Zr q zT zb x Za<l Za){F y=a Za[x Za]YP b8 Zg.cg(y))Y Yf ok ZE Z0 q ZJ)zb x Zd<da Zf Zd)ok=X;zG ok)Y;U key=Yc key+bR Za;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Ye(index ZC&&bP[index ZC].key!=key)h=(h zU&((ZN ht)-1)Zq ey=Yc ar+zY e8+qz Zg)*V Zf.p+zY aY Zg)*V Zf.o YP index ZC zJ bP zq>=200000){YS}index ZC=bP.qs zn bP.qd({ZW 60,key YC 0}zm F id=index ZC;ZQ u=bP[id]zD u.qP<0||u.ar<=ey)Y;u={ey,key,y,g};F z0=k+1==n0?m:cx[k+1],h0=D*(k zU Zq hU=ey*(q-1)+g8[z0]zf x Za Zw z zo z<q;z++)Z0 z ZJ)hU+=iJ[h0+hh Zv Zd+x Zv*(l Zd zU+x Zd];--x Za Zi cS zq>=450000 zh cS ZX(-hU,id);push_heap(cS zw cS.ql()zm}YS}ll av,eJ;F h1,fM Yf i1(YH p,J ql zt m=p.qs Zk m<=1)zx F qA Ze,qz Ze,aY Ze,lo Ze,hi Ze;bJ all;zB qA[Yj Za]=i Zw i:p)all zN Yj Za);U qJ zX random=37499816439ULL;Z0 m zK{zp Yj[p Zd],l=Zb l,r=Zb r;bh Zc zW ZP:Zb aV)zb YG(y))bh Zc zN y);qx l zj l,qA Zf zU;
ZP:Zb suc)zG YG(y))r zM r,qA Zf-1);lo Zc=l;hi Zc=r zH t zg t<m zf t)zb l<=p Zh&&p Zh<=r)b8 Zh zN x)Yy<<13 Yy>>7 Yy<<17;bV Zc=random;qJ^=random;}F o zX w YU zG YG(Yj Za))w+=V[Yj Za].p Yr 1,t zg i zc i){zp Yj Za Zi YG(x)){qz Zh=o;aY[t++]=w;}qx o+=Zb o,w-=Zb p;}aq q zD h3(p,qz,aY,ql,q))goto fW;{bJ jp Ze={}zH z:p Z2 Yj Zv zH h:p){zp Yj ZC Zi y==x||hi Zc>hi Zf||bZ Zc Zf||bZ Zf Zc)Y Yf ok=qn Zw a:V Zf.suc)zb YG(a)&&!aC Zc ZV&&lo ZV<=hi Zc){ok=X;qi;}zG ok)Y;F a=V Zf.o-Zb o,b=Zb p-V Zf.p Zq d=zY V Zf.o)*Zb p-zY Zb o)*V Zf.p zD a<0||b<0 zJ d<=0||m>96)Y Zw t zo t<=n&&d>=0 zf t)zb t!=x&&t!=y zt gJ=YG(t)?lo Zh:qA Zh,b3=YG(t)?hi Zh:qA Zh Zi b3>max(lo Zc,lo Zf)&&gJ<hi Zc)d+=zd 0LL,zY a)*V Zh.p+zY b)*V Zh.o zm}zb d>0||(d==0&&x<y))jp Zf zN x Z3 zL}qm gb{bJ am;U h;F bq Zq val;};ZR gb>a,b;ZR qv>trace;qG F d8[ZN 17];F qj Ze;a.assign(1,gb{all,qJ YC 0});trace Zt za t zg t<m zf t){qj Zh=trace.qs Zk qj Zh>12000000 zh qK(d8 YC qB d8);b Zt Z0(F)a zq zK{zG(++av&63)&&zL ZQ u=a Zd;bJ aK Zw z zg z<8 zf z){U f=u YT.a Zv&b8 Zh.a Zv Ye(f Z2 z YK(f);f&=f ZF zG u YT.aO(bh Zf))aK zN y zm}za z zg z<8 zf z){U f=aK.a Zv Ye(f){F y=z YK(f);f&=f-1 zD aK.aO(jp Zf))Y zf eJ Zq qk=u.val+zY u.bq+qz Zh)*V Zf.p+zY aY Zh)*V Zf.o;bJ am=u YT;am.gQ(y);U h=u.h^bV Zf;F id=h&131071 Ye(d8[id]){ZQ v=b[d8[id]-1]zD h==v.h&&!memcmp(&v YT,&am,qB am)zP
id=(id zU&131071;}zG d8[id]zJ b zq==65536 zh b.qd({am,h,u.bq+V Zf.o,ZW 61});d8[id]=b.qs zn trace.qd(0 zm F k=d8[id]-1 zD qk<b Zg.val)b Zg.val=qk,trace[qj Zh+k]=(j<<9)|y zu}zb b zS zh a.swap(b zm q=ak Zw i=m-1,k zg i ZD--i){qv h=trace[qj Za+k];q.a[p Za]=h&511;k=h>>9 zu fW:q.qO zn F bi Ze zW zB{zp q.a Za zD x<1||x>n||bi Zc||Zb l>i||Zb r<i zh ZP:Zb aV)zG bi Zf zh bi Zc zo}zb q.c<ak.c){qo=q;qR(zm zx}qr et(zz ZR ZR F>>bg(1);zB bg Zm.qd(i)Ye(!bg zS Yq<ql){qc p=qM(bg.back(zv bg.pop_back zn F m=p zq,a zX b zX af zg Zr m ze{F lo=n,hi zg zF YI j<m zK{ZQ v=V[Yj[p Zd]];lo zM lo,v.l);hi zj hi,v.r)Zi i&&lo<=p[ZU])qi zD j+1<m&&hi>=p[j+1])Y;F d zM j+1-i,m-Z1+i z1 d>af)af=d,a=i,b=j+1 zu zb af){bg ZX(p.qt()+a,p.qt()+b);p.erase(p.qt()+a,p.qt()+b);bg.qd(qM(p)ZS{++h1;Z0 m zK b8 Zd zW fM+=i1(p,ql zm}}}qb iI{F cP zg qf bA(ZM){I Zb r<V Zf.l||(aC Zc&bZ Zf).any(zm qr et(){zI){cP+=erase_if(Zb suc,[&](F y){I bA(x,y zm);erase_if(Zb aV,[&](F y){I bA(y,x zm zm}}qb SP{qm bj{F O,P;zR v;};F i5,jb,fl,gZ Yf qz(Z bj&a,Z bj&b){I zY a.P)*b.O>zY b.P)*a.O;}ZR ZR F>>b9(Zs am,qf gN){ZR ZR F>>z Ye(am.any()){size_t x=am._Find_first zn am.qF(x);z ZX(1,x);ZQ v=z.back zn for(size_t i zg i<v zq ze{F u=v Za Z9 qw=bZ Zj|aC Zj;qw=(gN?qw:~qw)&am;am^=qw;for(size_t y=qw._Find_first zn y<N;y=qw._Find_next(y))v.qd(y);}}I z;}

qf h7(YH v,ZR bj>&out,zz F n=v.qs Zk n>14 Yw aN=ZN n;zR O(aN),P(aN),hj(aN),jv(aN);ZR ll>val(aN);F qw Ze zW Zr n ze Z0 n zK zb bZ[v Za][v Zd])qw Za|=ZN j Zw m zo m<aN zf m zt j=zk m),r=m^(ZN j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hj[m]=hj[r]|qw Zd;}za fs=aN ZF fs;){zb zL F aI Zp m=fs;m;m=(m-1)&fs)zG(hj[m]&fs&~m)){zG aI||zY P[m])*O[aI]>zY P[aI])*O[m]||(zY P[m])*O[aI]==zY P[aI])*O[m]&&zs(qv)m)<zs(qv)aI)))aI=m;}zG aI zh za m zo m<=aI zf m)zb(m&~aI)==0){ll w=ZW 62;F bI=-1 Zw x=m;x;x&=x-1 zt j=zk x z1 qw Zd&m)Y;F q=m^(ZN j)Zq z=val[q]+zY V[v Zd].o)*P[q]zD z<w){w=z;bI=j zu val[m]=w;jv[m]=bI;}bj a{O[aI],P[aI],{}}Zw m=aI;m;zt j=jv[m]zD j<0 zh a.v.qd(v Zd);m^=ZN j;}ZB qd(qM(a zv fs^=aI;}++gZ;zx}qf bm(YH ek,ZR bj>&out,zz zb zL++fl zD ek zq==1){zp ek Zm;ZB qd({Zb o,Zb p,{x}});zx}Zs qw zH x:ek)qw zN x)Z9 z=b9(qw,qn)Yf cj=z zq>1;zG cj){z=b9(qw,X z1 z zq==1)I h7(ek,out,ql);sort(z zw z zO[](YH a,YH b){I aC[a.front()][b.front()];})zf jb;}qx++i5;for(Z ZQ v:z){ZR bj>p YP bm(v,p,ql)zh for(ZQ j:p){ZB qd(qM(j zv qh(!cj&&out zq>=2&&qz(ZB back(),out[out zq-2])){bj b=qM(ZB back(zv ZB pop_back zn ZQ a=ZB back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zO b.v zw b.v.ql(zv}}}zb cj)stable_sort(out zw out zO qz);zx}

F en zX ep zX dE zX eo zg J fk zg qf dF(aq&q,zz++en;J t0=zi;F qA Ze,cnt Ze,rem Ze zW aq t{};zE<=n;i++Z2 q.a Za zD y<1||y>n zh qA Zf YI}za x zo x<=n;x++){cnt Zc=F(Zb aV zq)zf rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zL F L=t0,b zg qh(L<n&&(b+=rem[L])<L-t0 zU++L;F bI zg zZ<=n ZJ)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bI||qA Zd<qA[bI]))bI=j;zG bI zh t.a[t0]=bI;cnt[bI]=ZF--rem[V[bI].r]YV V[bI].suc)--cnt Zf;}F at Ze zW zE zc i Z2 t.a Za zD at Zf||i<V Zf.l||i>V Zf.r zh za v:V Zf.aV)zG at[v]zh at Zf YI}t.qO()zf ep;fk+=zi-t0;eo+=equal(t.a Zn t.a+n Zn q.a zU zD t.c>B zh++dE;q=t;zx}

qf i3(aq&q,zz zR z(n);iota(z zw z zO 1);ZR bj>eM;zG bm(z,eM,ql)Yw p zX at Ze zW for(Z ZQ b:eM)za x:b.v){at Zc=++p;q.a[p]=x;}zb p!=n zh zI zJ at Zc<Zb l||at Zc>Zb r)I dF(q,ql)YV Zb suc)zb at Zc>=at Zf zh}q.qO zn zx}qr dH(zJ n<20)I;aq z zD i3(z,zi+.028)&&z.c<=B){qo=z;qR(zm}}

F main(){
#ifdef PORT_MODE
bv::ci=PORT_MODE;
#endif
read zn ak.c=ZW 62;construct(0. z1 n>1){Zr 65536 ze gV Za=log((i+.5)/65536.);Zr 8&&(!ah||i<2)ze construct(fu()*.25 z1!ah)SP::dH zn zG ah){dJ::cM zn construct(0.,qn);zG ah){qo=ak;gt(bT*.8 zm zG ah)hs::aD(bT*.81 z1!ah)iH::et(bT*.26);zG ah)iE::find(bT*.68 zm qo=ak;YD zG ah)eD(zi,bT,qn)Zi ah Yq+.002<bT){iI::et zn qo=af;YD hX(Q+n*85000.);J fr=.09;e6 zn J bf=zi;eD(bf,bf+(bT-bf)*fr,X);fF(bT zm}ZQ res=ah?af:ak;

zB printf("%d%c",res.a Za," \n"[i==n]zm
