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
#define Zh (po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])
#define Zi [t]
#define Zj [u]
#define Zk ;zb
#define Zl [0]
#define Zm [b]
#define Zn zd za
#define Zo zp zb
#define Zp ;za
#define Zq =read zp
#define Zr ;j zD zb
#define Zs ;j zD
#define Zt .qi()
#define Zu qb qd
#define Zv =qo;
#define Zw qa<
#define Zx qd&
#define Zy cnt.
#define Zz zH<=n/8 zR za k zr k<256 ze k zu i=j*8+zl k
#define ZA ;ll
#define ZB ze k
#define ZC qg char
#define ZD qb zA&
#define ZE =[&]
#define ZF aU=zi zI aU>=ql
#define ZG ;qd
#define ZH -1;
#define ZI a.a
#define ZJ [h]
#define ZK |((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
#define ZL zn qz
#define ZM za s zd s<=
#define ZN zM i=
#define ZO I x,I
#define ZP <-z5 S/2
#define ZQ zG<
#define ZR bitset<N>
#define ZS 1<<
#define ZT ze i
#define ZU za y
#define ZV [a]
#define ZW I i,I
#define ZX 1LL<<
#define ZY i-1
#define ZZ af=(aU-qu)
#define Z0 >=0;
#define Z1 =i;
#define Z2 ;qf
#define Z3 .qi zp
#define Z4 +1;
#define Z5 j-1
#define Z6 [v]
#define Z7 zn zb
#define Z8 zE z9 zs q.a
#define Z9 z7 zc j
#define Ya qz zb
#define Yb d7()&
#define Yc beta*zk-250000,zg
#define Yd ai&out,z3 a,
#define Ye D>0?
#define Yf ={},
#define Yg ;qq
#define Yh qr.
#define Yi ;--
#define Yj zf I
#define Yk u.b=u.
#define Yl qb I
#define Ym out.
#define Yn as zT as,
#define Yo al.a
#define Yp ,i,s,j
#define Yq qD zp
#define Yr k zr k zc k
#define Ys [z]
#define Yt [d]
#define Yu zI!
#define Yv n+1-
#define Yw i+1
#define Yx b2+l,b2+p z6 fk
#define Yy ;zH<
#define Yz ;random^=random
#define YA *aa
#define YB zG zc i
#define YC bf<Y>(ae,ae+t,ae+u);qz za u
#define YD [2]
#define YE <=ql ze
#define YF .insert
#define YG zu y=
#define YH zu j=
#define YI zJ i
#define YJ qH(a,a+h,a+t,greater<I>())
#define YK p[a+1]
#define YL bP>0?
#define YM all.cj
#define YN ;for
#define YO +n z6
#define YP *p=zt
#define YQ *64+qt
#define YR template<qf reverse>qh qw
#define YS [1]
#define YT +=100.*(exp(ac)-exp(a7))/
#define YU {++fQ.bad;Z;}
#define YV qh I
#define YW bX::
#define YX b3(k,j,t,i,s)
#define YY a,b,
#define YZ .an
#define Y0 &&zi
#define Y1 zx,
#define Y2 zu u=
#define Y3 zM y:
#define Y4 zM k zd k
#define Y5 qr=ad
#define Y6 ql-qu
#define Y7 q.a+q.d-q
#define Y8 f.qL.
#define Y9 eA*jitter
#define Xa [3]
#define Xb I a,I
#define Xc V Zf.
#define Xd Ze,
#define Xe Za Zd
#define Xf V Za.
#define Xg [zt Za]
#define Xh a Za
#define Xi Zc||Zb l>i||Zb r<i zf
#define Xj Zc Zf
#define Xk Zb r
#define Xl aN[zt Zd]=W[zt Zd][zt[j+1]]
#define Xm Zb aO
#define Xn [ZY]
#define Xo Zb l
#define Xp Za=
#define Xq Ze zE
#define Xr ZI Zg
#define Xs l Za
#define Xt d.bZ Zg Zc
#define Xu [Z5]
#define Xv V Zd.
#define Xw bL Za ZB YH target Za Zg zI bc Zd==aK
#define Xx Zc=
#define Xy Za;
#define Xz Zw ll>
#define XA Ze;
#define XB Zb suc
#define XC Zb o
#define XD Ze Yf
#define XE Zb p
#define XF ZQ q zW
#define XG *I(a>>32)-ll(I(a))*I(op Zg>>32)
#define XH zb ix Zd>
#define XI [p ZV]
#define XJ [Yw]
#define XK table Zd Zg=table Zd[k&(k-1)]
#define XL pp Yt-pp Zm
#define XM ZH i Z0--zB
#define XN l Zd
#define XO -=z5 hH[aJ]YA zI ao&&h>qG-aH
#define XP index ZJ
#define XQ dk(b Yp)
#define XR delta Zc
#define XS a Zd
#define XT [p Zd]
#define XU [p Za]
#define XV Zw pair<
#define XW Za Zj
#define XX .qm()+
#define XY p zW zH<=r Zr ok[ix(i,j)]
#define XZ za x zr x<=n;
#define X0 zI x<1||x>n||
#define X1 as z2 I ql zT
#define X2 ,I i,ZO j,I y
#define X3 k Z1 k<i+
#define X4 ht Zj
#define X5 V Zj.
#define X6 &&ix Zd<=
#line 16 "EscortFlex-pass1.cpp"
#define I int
#define J return
#define X double
#define Y false
#define Z continue
#define qa vector
#define qb const
#define qc push_back
#define qd auto
#define qe namespace
#define qf bool
#define qg unsigned
#define qh inline
#define qi value
#define qj count
#define qk struct
#define ql end
#define qm begin
#define qn size
#define qo true
#define qp break
#define qq while
#define qr cur
#define qs next
#define qt __builtin_ctzll
#define qu start
#define qv static
#define qw void
#define qx mask
#define qy constexpr
#define qz else
#define qA rank
#define qB release
#define qC before
#define qD reset
#define qE emplace_back
#define qF include
#define qG second
#define qH nth_element
#define qI sizeof
#define qJ span
#define qK using
#define qL move
#define qM prev
#define qN weak
#define qO assess
#define qP hash
#define qQ clamp
#define qR last
#define qS memcpy
#define qT high
#define qU base
#define qV retain
#define qW used
#define qX left
#define qY memset
#define za for(I
#define zb if(
#define zc <=n;++
#define zd =0;
#define ze ;++
#define zf )J Y;
#define zg min(
#define zh i=1;i<=
#define zi cpu()
#define zj =max(
#define zk max(
#define zl __builtin_ctz(
#define zm .qn()
#define zn );}
#define zo i=1;i
#define zp ();
#define zq .qm(),
#define zr =1;
#define zs I x=
#define zt qr.a
#define zu ){I
#define zv __builtin_popcount(
#define zw =0,
#define zx .ql()
#define zy ;}}
#define zA qa<I>
#define zB i){
#define zC J qo;
#define zD ++)
#define zE ={};
#define zF .empty()
#define zG za i zd i
#define zH za j zd j
#define zI ;zb
#define zJ za zo zc
#define zK za j
#define zL zb!
#define zM ;za
#define zN ){zb
#define zO za k zd k
#define zP zi>=ql zf
#define zQ ze zB
#define zR ze j)
#define zS za x zr x zc x
#define zT =zg
#define zU .set(
#define zV +1)
#define zW ;i zD
#define zX .000002*
#define zY .qc(
#define zZ t zr t zc t
#define z1 .clear zp
#define z2 )qp;
#define z3 qb ai&
#define z4 X ql){
#define z5 ab::
#define z6 +1,
#define z7 zK zr j
#define z8 )zI
#define z9 zJ zB
#line 16 "EscortFlex-short.cpp"
qK qe std;qK ll=long long;qy I N=508;X bS=4.52;qh X zi{J clock()*(1./CLOCKS_PER_SEC zn qe h7{char eU[ZS 16];zs 0,y zd YV qs(zN x>=y){x zd y=(I)fread(eU,1,qI eU,stdin z8!y)J 0;}J eU[x++];}ll read(qf f=Y zu c=qs zp qq(c<=32&&c)c=qs zp ll a zd qq(c>='0'&&c<='9'){a=a*10+c-'0';c=qs(Z7 f zu k=1000;a*=k zI c=='.'){c=qs zp qq(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qs(zn}}J a zy uint64_t dJ=14536031621304249141ULL;qh uint32_t d7(){dJ^=dJ<<7;dJ^=dJ>>9;J(uint32_t)dJ;}YV aW(I n){J I((uint64_t(d7())*n)>>32 zn qh X fK(){J(d7()+.5)*0x1p-32;}qk bV{I g,e;};qh bV operator+(bV a,bV b){J{a.g+b.g,a.e+b.e};}qh bV operator-(bV a,bV b){J{a.g-b.g,a.e-b.e};}qk eF{I l,r,o,p;zA aO,suc;};I n,m ZA B,cX;X bM;eF V XA I Q;bV E Ze XA I b6 Xd nt;ZR ca Xd aG XA I dl XA qk ai{I a Xq ll c zd I g zw e zd qw qO(){c=cX;g=Q;e zd ll o zd z9 zs Xh;c+=o*XE;o+=XC;bV s=E[a Xn]Zc;g+=s.g;e+=s.e zy X qi()qb{J(g==0&&n>1?-60.:log((X)zk g,1)))-c*bM-zX e zy qr,ad,al;X ac=-1e60 Z2 ah=Y;qw read(){qK h7::read;n Zq ll L Zq B Zq bM=1./B;z9 Q+=read(1);eF&h=V Xy h.o Zq h.p Zq cX+=L*h.p+read()*h.o;}YI)Z9)E Xe.g=read(1);YI)Z9)E Xe.e=read(1);m Zq za zh m ZT Y2 read(),v Zq X5 suc zY v);V Z6.aO zY u zn I cnt XA z9 Xf l Zq Xf r Zq zL(cnt Xp(I)Xf aO zm))b6[nt++]Z1}ZQ n zQ zs b6 Xy Xo zj Xo,1+(I)ca Zc.qj())Zp y:XB){Xc l zj Xc l,Xo zV;ca Zf|=ca Zc;ca Zf Xx qo Yu--cnt Zf)b6[nt++]=y zy
za i=n XM zs b6 Xy Xk zT Xk,n-(I)aG Zc.qj())Zp y:Xm){Xc r zT Xc r,Xk-1);aG Zf|=aG Zc;aG Zf Zc Zv}++dl[Xk]zy qw qV(){zb Yh c<al.c)al=qr zI Yh c<=B){X v=Yh qi Zo v>ac){ah Zv ad=qr;ac=v zy}qe dL{qk hY{I u,d6 ZA fa;};qk Cut{Zw hY>dN[N+2];I fh[N+2],dk[N+2],q[N+2];qv qy I S zw T=N;qw dn(ZO y,ll as){dN Zc zY{y,I(dN Zf zm),as});dN Zf zY{x,I(dN Zc zm)-1,0}zn qf bfs(){qY(fh,0,qI fh);fh Zl zr q Zl zd I h zw t zr qq(h<t){zs q[h++]YN(Zx a:dN Zc)zb a.fa>0&&!fh[a.u])fh[a.u]=fh Zc z6 q[t++]=a.u;}J fh[T];}ll push(I x,ll as){zb x==T)J as zM&k=dk Zc;k<(I)dN Zc zm ZB){hY&a=dN Zc Zg zI a.fa>0&&fh[a.u]==fh Zc zV{ll z=push(a.u,zg as,a.fa)z8 z>0){a.fa-=z;dN[a.u][a.d6].fa+=z;J z zy}fh Zc zd J 0;}qw gl(){qq(bfs()){qY(dk,0,qI dk)Yg(push(S,ZX 60)>0){}}}};Cut gJ;I c6 Xd cV;X pr XA qw fD(ZD s){ll O zw P zd++cV Zp x:s)O+=XC,P+=XE,c6 Xx cV,gJ.dN Zc z1 zb s zm>1){gJ.dN Zl z1 gJ.dN Ze z1 za x:s){ll z=XE*O-XC*P Zk z>0)gJ.dn(0,x,z);Ya z<0)gJ.dn(x,N,-z)Y3 Xm)zb c6 Zf==cV)gJ.dn(x,y,ZX 58 zn gJ.gl zp zA a,b zM x:s)(gJ.fh Zc?a:b)zY x);zL a zF&&!b zF){fD(a);fD(b);J zy X f=5.*P/(O+5.*P)zM x:s)pr Xx f;}qw fZ(){zA all(n);iota(all zq all Y1 1);fD(all zn}qf jM(I l,I r,z4 I k=r-l+1 zI k<2||k>20 Yj id XD pr[21]Yf ok[21]zE I a[21];ZQ k zQ zs zt[l+i];Xh=x;id Xx ZS i;}ZQ k zQ zs Xh Y3 Xm)pr Za|=id Zf Yy k zR zb l+j>=Xo&&l+j<=Xk)ok Zd|=ZS i;}
Yl L=ZS k;qy ll gI=ZX 61;qv ll f[ZS 20];qv I gd[ZS 20];qv ZC cv[ZS 20];fill(f z6 f+L,gI);f Zl zd gd Zl Zn s zd s<L-1 ze s)zb f[s]!=gI zN(s&8191)==0 Y0>ql Yj v=ok[zv s)]&~s Yg(v YH zl v);v&=v-1 zI pr Zd&~s)Z;I t=s|(ZS j);eF&h=V[XS]ZA g=f[s]+ll(gd[s])*h.p zI g<f Zi){f Zi=g;gd Zi=gd[s]+h.o;cv Zi=j zy}zb f[L-1]==gI Yj z=L-1 ZN r;i>=l Yi i YH cv Ys;z^=ZS j;zt Xp XS;}zC}qw gQ(X ql zu hA zw l zr za zh n Y0<ql zQ hA zj hA,V Xg.r)Zk hA==zB jM(l,i,ql);l=Yw zy Yh qO zp qV(zn qe bl{qK Bits=ZR;qK U=uint64_t;qk Lot{U free[8]{},aI zd I qs Xd qM Xd qT zw a3 zw qA zd qw open(){qs Zl zr za zZ){qs Zi=t Z4 qM Zi=t ZH I q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qM[n+1]=n;}qw put(I x){I q=x>>6;U aA=free[q]&(~U(0)<<(x&63)z8!aA){U qx=aI&(~U(0)<<(q zV z8!qx){qT=n Z4 J;}q=qt(qx);aA=free[q];}I j=q YQ(aA);free[q]^=aA&-aA Yu free[q])aI^=U(1)<<q;qT zj qT,j z8 j<=a3){--qA zI j==a3)a3=qM Zd;}qs[qM Zd]=qs Zd;qM[qs Zd]=qM Zd;}I qu(I d zN d<=0)J 1 Yg(qA<d)++qA,a3=qs[a3]Yg(qA>d)--qA,a3=qM[a3];J a3+1 zy;Bits bF(Yl*er,I k zN k<1||k>n)J{};I l=1,r=Yv k;Bits iI,aO,dE;ZQ k zQ zs er Za zI iI Zc||aO Zc)J{};l zj l,Xo-i);r zT r,Xk-i z8 l>r)J{};iI zU x);aO|=ca Zc;dE|=aG Zc;}aO&=~iI;dE&=~iI zI(aO&dE).any())J{};I bt Ze{},link Ze{};YI)zL iI Za zN aO Za)l zj l,Xf l zV zI dE Za)r zT r,Xf r-k);I d=aO Za?1:Xf r;link Xp bt Yt;bt Yt Z1}zb l>r)J{};Lot p;p.open zp I m zw delta Ze{}zM b zr b zc b){
zK=bt Zm;j;j=link Zd){p.put(dE Zd?n+1:Xv l)ze m;}I h=b-k+1 Yu m||p.qT<h)Z;
#line 77 "EscortFlex-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zd t<=r ze t){v+=delta Zi Yu v&&t>=l)ans zU t zn J ans zy qe h4{qy I K=20;qK U=qg;I qX Xd right Xd cS Ze Xd c9 Ze[K],fn Ze[K],aB Xd c1 Ze ZA aw,eO,jm;I width Z2 gt(z4 z9 zL(i&31)Y0>ql zf qd bF=bl::bF(&i,1 z8 bF.none()Yj a=1,b=n Yg(!bF ZV)++a Yg(!bF Zm)--b;qX Xp a;right Xp b;}fill(dl,dl YO 0);z9 Xf l=qX Xy Xf r=right Za ze dl[right Za];}zC}ll ef[K]YD[1024];qh ll at(I s,I c,I j){J cS[c9[s][c]][c9[s]Zd];}qf bo(z4 width zd I id XD qU XD qW zd fill(aB,aB YO 0);fill(c1,c1 YO 0)zM zZ){zS)zb Xo==t zu h=zl~U(qW)z8 h==K){width=K Z4 J Y;}width zj width,h zV;id Xx h;qW|=ZS h;zK=t;j<=Xk zR c9 Zd ZJ=x;c1[Xk]|=ZS h;}aB Zi=qW;qW^=c1 Zi;}zb zi>ql||!width zf ll lower=cX;YI)z7<i zR{I u=Xf o*Xv p,v=Xv o*Xf p;I ad=(aG Xe||Xf r<=Xv l)?u:(aG Zd Za||Xv r<=Xf l)?v:zg u,v);lower+=ad;cS Xe zj 0,u-ad);cS Zd Za zj 0,v-ad Z7 lower>B zf Yl qn=ZS width,aA=width/2,lo=ZS aA,hi=qn>>aA;I cz[K+1]Yf bp zw e4 zd zA key(qn)Yy qn zR key Zd=cz[zv j)]++zM zZ){e4+=zv c1 Zi);qU Zi=bp;bp+=cz[t-e4];}zb zi>ql zf qy ll gI=ZX 61;Zw ZC>dV(bp);Xz ar[]={Xz(qn,gI),Xz(qn,gI)};zA aI YD;ar Zl Zl=lower;aI Zl zY 0)zM zZ zN zi>ql Yj a=(t-1)&1,b=1-a;aI Zm z1 ll constant[K]zM h zd h<width ze h)zb aB Zi>>h&1){zs c9 Zi ZJ,q Zn y:Xm)zb Xc r>=t)q|=ZS id Zf;fn Zi ZJ=q ZA z zd Z9)zb Xv r>=t)z+=cS Zc Zd;constant ZJ=z;z7<lo zR ef ZJ Zl Zd=ef ZJ Zl[j&(Z5)]+at(t,h,zl j));
z7<hi zR ef ZJ YS Zd=ef ZJ YS[j&(Z5)]+at(t,h,aA+zl j)zn za s:aI ZV){zL(++aw&8191)Y0>ql zf ll qi=ar ZV[s];ar ZV[s]=gI;I ak=aB Zi&~s,cQ=ak&c1 Zi zI cQ zN cQ&(cQ-1))Z;ak=cQ;}qq(ak){I h=zl ak);ak&=ak-1 zI fn Zi ZJ&~s)Z;I qs=(s|(ZS h))&~c1 Zi ze eO ZA v=qi+constant ZJ-ef ZJ Zl[s&(lo-1)]-ef ZJ YS[s>>aA]zI v>B){++jm;Z;}zb v>=ar Zm[qs])Z Zk ar Zm[qs]==gI)aI Zm zY qs);ar Zm[qs]=v;dV[qU Zi+key[qs]]=h zy zb aI Zm zF zf}ai q=qr;I s Zn i=n;i Yi i zu h=dV[qU Za+key[s]];q.Xh=c9 Za ZJ;s=(s|c1 Za)^(ZS h zn q.qO Zo s||q.c!=ar[n&1]Zl||q.c>B Yj qA Ze Z8 Za Yu x||x>n||qA Xi ZU:Xm)zL qA Zf zf qA Zc Z1}qr=q;qV zp zC}qw aC(z4 zL gt(ql))J;qr=al;gQ(ql z8!ah)bo(ql zn}X ba XA qw construct(X cA,qf iso=Y zu cnt Xd rem Xq X i9 Ze ZA O Xd P Ze ZN n XM zs b6 Xy O Xx XC;P Xx XE;cnt Xx Xm zm;Zx s=XB Zk s zm>1)sort(s zq s Y1[&](ZW j){J O Za*P Zd<O Zd*P Xy})Zp y:s)zb Xc aO zm==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}ba Xx i9 Xx 5.*P Zc/(O Zc+5.*P Zc)+cA*(fK()-.5 z8 iso)i9 Xx dL::pr Zc+cA*(fK()-.5);rem Xx dl Zc;}za zZ zu ax=t,q zd qq(ax<n&&(q+=rem[ax])<ax-t zV++ax;X key=-1.e80;I x zd Z9)zL cnt Zd&&Xv l<=t&&Xv r<=ax&&i9 Zd>key){x=j;key=i9 Zd;}
#line 118 "EscortFlex-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix Xd po Xd pp Xd bB Xd bb XA I sl Xd sr XA bV cN XA I gR XA YV le(I x){I v=bB Zc zI v)J v;v=Xo Y3 Xm)v zj v,ix Zf zV;J bB Xx v;}YV ri(I x){I v=bb Zc zI v)J v;v=Xk Y3 XB)v zT v,ix Zf-1);J bb Xx v;}qh qw bE(I l,I r,qf qD=Y zu*a=zt ZN l;i<=r zQ zs Xh;eF&h=V Zc;ix Zc Z1 po Xp po Xn+h.o;pp Xp pp Xn+h.p;sl Xp i-h.l;sr Xp h.r-i;cN Xn=E[a Xn]Zc;zL qD){za u:h.aO)bb Zj Zn u:h.suc)bB Zj zd}}cN[r]=E[a[r]][a[r+1]];}qw qD(){qY(bB,0,qI bB);qY(bb,0,qI bb);bE(1,n,qo zn qh qf shift(I b,I c,I d){zL d)zC I*z=d>0?sr:sl;I h=abs(d);zK=b Z4 j<=c zR zb z Zd<h zf zC}qh qf j5(Xb b,I d){zb b==a zV J ri(zt Zm)>=d ZN b;i>a Yi zB zb sr Za<d-b zf zK:V Xg.suc)XH b X6 d zf}zC}qh qf d6(Xb c,I d){zb c+1==d)J le(zt Yt)<=a+1 ZN c Z4 i<=d zQ zb sl Za<c-a zf zK:V Xg.aO)XH a X6 c zf}zC}qk cF{I YY c,d ZA dc;bV dx;qh qf ok()qb{zb b==c zN b-a<=d-c)J j5(YY d)&&shift(c,d,a-b);J d6(a,c,d)&&shift(YY d-c zn J j5(YY d)&&d6(a,c,d)&&shift(b,c,d-c-(b-a)zn qh qw he(zu YP zI b==c){dx=E XI[p[b+1]]+E[p Zm][p[d+1]]+E[p Yt][YK]-cN ZV-cN Zm-cN Yt;dc=ll Zh*(XL ZL{dx=E XI[p[c+1]]+E[p Yt][p[b+1]]+E[p[c]][YK]+E[p Zm][p[d+1]]-cN ZV-cN Zm-cN[c]-cN Yt;dc=ll Zh*(XL)+ll(po Yt-po[c])*(pp[c]-pp Zm)-ll(po[c]-po Zm)*(pp Yt-pp[c]zn}qh qw apply(zu YP;zs b-a,y=c-b,z=d-c;
zL y zN x<=z){qS(gR,p+a z6 x*4);memmove(p+a z6 p+b z6 z*4);qS(p+a+z z6 gR,x*4 ZL{qS(gR,p+b z6 z*4);memmove(p+a+z z6 p+a z6 x*4);qS(p+a z6 gR,z*4 zn}Ya x==z){za zh x ZT)swap(p[a+i],p[c+i]ZL{qS(gR,p+a z6 x*4);qS(gR+x,p+c z6 z*4);memmove(p+a+z z6 p+b z6 y*4);qS(p+a z6 gR+x,z*4);qS(p+c+z-x z6 gR,x*4 zn Yh g+=dx.g;Yh e+=dx.e;Yh c+=dc zI y&&x==z){I u=po Zm,v=pp Zm;bE(a z6 b);u=po Zm-u;v=pp Zm-v zM k=b Z4 k<=c ZB){po Zg+=u;pp Zg+=v;}bE(c z6 d);}qz bE(a z6 d zn};X aa zr I gu Xd hS Ze XA qw iD(X aj){X s zw s2 zd I qj zd z9 qd h ZE(I j){J E Xe.g-aj*zX E Xe.e;};I t zd Z9)zb i!=j&&!ca Xe&&Xf l+1<=Xv r&&Xv l<=Xf r zV{zb aG Xe&&(aG Za&ca Zd).any())Z;hS Za[t++]=j;s+=h(j);s2+=h(j)*h(j)ze qj;}sort(hS Za,hS Za+t,[&](ZO y){J h(x)>h(y zn);gu Xp t;}zb qj)aa zj 50.,sqrt(zk 0.,s2/qj-(s/qj)*(s/qj)))zn YV c0(I h zu t=Yb 7 Zk t<2)J h zI t<5)J zg h,12 z8 t==5)J zg h,4);J 1+aW(h zn YV length(){J 1+zl(Yb 0x3fff)|0x4000 zn qh qf gr(cF&u,I f6){I i=1+aW(n),x=zt Za zI f6<4){qf eX=Yb 1;I h=eX?ri(x)-i:i-le(x z8 h<1 Yj j=1+aW(c0(h)z8 eX){u.a=i ZH Yk c Z1 u.d=i+j;}qz{u.a=i-j ZH Yk c=i ZH u.d Z1}zb f6>=2&&j>1){zb eX)u.c=u.d ZH qz Yk a+1 zy Ya f6<8 zN i==n Yj j=Yw+aW(c0(n-i));u.a=i ZH u.d=j Zk f6<6 zN Yb 1)u.c=u.b zT i+length()-1,Z5);qz Yk c zj i,j-length()ZL{I l=length(),r=(Yb 1)?l:length Zo l+r>j-Yw zf Yk a+l;u.c=u.d-r zy qz{I k=gu Zc Yu k Yj v=hS Zc[aW(zg k,8+aW(48)))];I j=ix Z6 zI Yw==j zf
I t=length Zo Yw<j zN Yb 1){u.a Z1 Yk c=j ZH u.d zT n,j+t-1 ZL{u.a zj 0,i-t);Yk c Z1 u.d=Z5 zy qz{u.a=j ZH u.d Z1 Yk c=(Yb 1)?zg ZY,j+t-1):zk j,i-t zn}zC}ll i2 zw c4 zw fU zd X hn[65536];qw eI(X qu,X aQ,qf ar){zL(aQ>qu))J;X dW=ar?2.5e8:aa*.65;X fH=ar?4e4:aa*.038 zM ij zd ze ij){X f=(zi-qu)/(aQ-qu z8!(f<1.)z2 X T=dW*pow(fH/dW,f)Y4<4096 ZB){cF v ze i2 Yu gr(v,aW(ar?8:12))||!v.ok())Z ze c4;v.he zp zL ar&&Yh c+v.dc>B)Z;X eW=ar?-X(v.dc):v.dx.g-zk Yh g,1000)*(zX v.dx.e+v.dc*bM)Zk eW<0&&eW<T*hn[Yb 65535])Z;v.apply()ze fU;qV Zo ar&&ah)J zy}alignas(64)I W Ze Xd aN XA X aj;qe h9{I lo Xd hi Xd k0 Xd delta Ze Ze ZA y0 Ze XA qw load(){XZ x++zu a zw b zd ll z Zn zh n zW zb i!=x zu c=Xf o*XE,d=XC*Xf p Zk ca Zc Za||Xf r<=Xo){++a;}qz zL aG Zc Za&&Xk>Xf l){XR[b++]=c-d;z+=zk 0,d-c zn}k0 Xx a;lo Zc zj a,Xo-1);hi Zc zT a+b,Xk-1);sort(XR,XR+b);y0 Zc ZV=z Zp t zd t<b;t zD y0 Zc[a+t+1]=y0 Zc[a+t]+XR Zi zy ll jk(ZO y){I a zj lo Zc,lo Zf-1),b zT hi Zc,hi Zf-1 z8 a>b)J ZX 55 Yg(a<b zu t=(a+b)/2 Zk XR[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t Z4 qz b=t;}I d=aG Xj||Xk<=Xc l?0:zk 0,XC*Xc p-Xc o*XE);J max<ll>(d,y0 Zc ZV+y0 Zf[a+1]-d zn}I wk Ze XA qw iz(){aj zj Yh g,1);I u XD v Xq qv qf good Ze XA zS)za t zd t<gu Zc ze t)good Zc[hS Zc Zi]=qo Zp x zd x zc x)ZU zd y zc y)W Xj=E Xj.g-lround(zX aj*E Xj.e);h9::load zp
XZ x zD zH<gu Zc;j++YG hS Zc Zd;wk Xj=lround(zg aa*.47,h9::jk(x,y)*(aj*bM*.22)));W Xj-=wk Xj;}za it zd it<3 ze it){zS zu a Xd t Zn y zr y zc y)zb good Xj)a[t++]=W Xj-v Zf Zk t zu h zT 3,(t-1)/5);YJ;u Xx a ZJ zy ZU zr y zc y zu a Xd t zd zS)zb good Xj)a[t++]=W Xj-u Zc Zk t zu h zT 3,(t-1)/5);YJ;v Zf=a ZJ zy}u Zl=-accumulate(v z6 v YO 0)/n;v Zl=-accumulate(u z6 u YO 0)/n zM x zd x zc x)ZU zd y zc y)W Xj-=u Zc+v Zf-wk Xj;}alignas(64)float cA[8192];qh X jitter(){uint32_t u=d7(),j=u&4095 zI j==4095)j=4096+((u>>12)&4095);J cA Zd;}long long eV,ee,imps,aq;I eb[11]Xd f8=760,fG=97,f5 zr

qw fg(){za h zd h<=10 ze h)zS)eb ZJ Xx h==10?n:zg n,2+I(f8*(.22+h*.17)/x)zn I dO=1,fV=645,aF zw eK=5;X eL=.16,g4=.395 ZA eJ zw eM zw eN zd qk Arm{I floor Xd qs Xd hR Xd ok XA}fW,g5;qe bX{I bN=7,qJ=99,capacity=3;X bQ=.85,cP=.10,dB=0.,bg=.95 ZA e5,fs,jy,jl,gh;qk h5{I qj zw x Xa,y Xa;I dk(I j=0)qb{J j>=qj?-1:ix[x Zd];}I dy(I j=0)qb{J j>=qj?0:zk 0,-W[x Zd][y Zd]zn X hx()qb{qd v ZE(I zB J qQ(dy(i)-cP YA,0.,bg YA zn;J bQ*v(0 zn qf apply(qb cF&q,I&p zu*a=zt;I r[7],m zw qM=-1 ZG key ZE(I j){J aN[XS];};ZQ qj ZT zu z=ix[x Za]zI a[z+1]==y Za){++jy;r[m++]=z zI qM<0)qM=z;}qz++jl;}qf bh=qM>=0&&key(qM)+dB YA<zg 0,key(p)z8 bh){++fs;p=qM;}r[m++]=q.a;r[m++]=q.d;r[m++]=Y7.b zI q.b!=q.c)r[m++]=Y7.c;qj zd ZQ m zQ I z=r Za,v=key(z z8 z==p||v>=-cP YA)Z;I j=qj zI j==capacity&&aN[x Xu]<=v)Z Zk j==capacity)--j;qz++qj Yg(j&&aN[x Xu]>v){x Zd=x Xu;y Zd=y Xu Yi j;}x Zd=a Ys;y Zd=a[z+1]ze e5;}J bh zy;}qe ab{qy I S=ZS 23;I aU,iM YD={51,51},bx YD;X hH YD={.30,.08};YV code(I x){J(S/2-x)>>23;}YV jX(I zB J i!=aU;}YV iC(I&a,I&b,I&c,I&d,I m zu r=code(m),aB=jX(r z8!bx[aB])J-1 Zk m==a)a+=r*S;Ya m==b)b+=r*S;Ya m==c)c+=r*S;qz d+=r*S;J aB;}qk h3{I*where,qC;};qk hZ{h3 a[512];I qW zd qw c6(I&x,I d){a[qW++]={&x,x};x+=d;}qw i5(I b=0){qq(qW>b){qd[p,v]=a[--qW];*p=v zy qw dE(I&x zN x<-S/2 zu r=code(x),k=jX(r);c6(x,r*S);c6(bx Zg,-1 zn}};}qk eH{I f Xa,g Xa,hs;X aH=0.,bA=0.,dZ,as Z2 ao;qw cR(qb YW h5&wait,qf jR,I k=0){
hs=wait.qj;ZQ 3 zQ f Xp wait.dk(i);g Za zT 250000,wait.dy(i)zn ao=(YW bN&2)&&(YW qJ<0?hs||k<-1-YW qJ:k<YW qJ);bA=jR?YW bQ:0.;dZ=YW cP YA;as=YW bg YA;aH=beta*zk g Zl+bA*qQ(g YS-dZ,0.,as),bA*as)+.01;}qh X dn(Xb b,I c,I d,ZO y,I z,I t=0 zu qM YD Yf s zd ZQ hs&&s<2 zQ I h=f Za zI h!=a&&h!=b&&h!=c&&h!=d)qM[s++]=g Xy}I j zT x,y),k zT z,t),l zj j,k),m zT zk x,y),zk z,t));I j8=qQ(-zg j,k),0,250000),jR=qQ(-zg l,m),0,250000);I p zj{jR,zg qM Zl,j8),qM YS});J beta*(zk 0,qM Zl-j8)+bA*qQ(p-dZ,0.,as)zn I ae;X beta,eA,dU;X ap,qG;cF qL,bq;I qs,aE;qh qw gK(X h,Xb b,I c,I d,I nx){zb h>ap){qG=ap;bq=qL;aE=qs;ap=h;qL.a=a;qL.b=b;qL.c=c;qL.d=d;qs=nx;}qz{qG=h;bq.a=a;bq.b=b;bq.c=c;bq.d=d;aE=nx zy YR bf(Xb b,I d){++aq;I YP;zs W XI[p[b+1]],y=W[p Zm][p[d+1]],z=W[p Yt][YK];I qN zT x,zg y,z)),aJ=-1 zI qN ZP){I jU zd aJ=z5 iC(x,y,z,jU,qN);qN zT x,zg y,z)z8 aJ<0||qN ZP)J;}ll dc=ll Zh*(XL z8 Yh c+dc>B)J;X h=x+y+z-aN XI-aN[p Zm]-aN[p Yt]-Yc 0,qN))-dU*dc+Y9 Zo aJ>=0)h XO)h+=dn(YY b,d,x,y,z)Zk h>qG)gK(h,YY b,d,qN==x?a:qN==y?d:a+d-b zn YR eZ(ZW j){++aq;I YP;zs W[p Xn]XT,y=W XT[p XJ];I z=W[p Xu]XU,t=W XU[p[j+1]];I qN zT zg x,y),zg z,t)),aJ=-1 zI qN ZP){aJ=z5 iC(x,y,z,t,qN);qN zT zg x,y),zg z,t)z8 aJ<0||qN ZP)J;}
ll dc=ll(po Zd-po Za)*(pp Za-pp Xn)-ll(po Za-po Xn)*(pp Zd-pp Za)+ll(po Zd-po Xu)*(pp Xu-pp Za)-ll(po Xu-po Za)*(pp Zd-pp Xu z8 Yh c+dc>B)J;X h=x+y+z+t-aN[p Xn]-aN XU-aN[p Xu]-aN XT-Yc 0,qN))-dU*dc+Y9 Zo aJ>=0)h XO)h+=dn(ZY,i,Z5,j,x,y,z,t)Zk h>qG)gK(h,ZY,i,Z5,j,qN==x?ZY:qN==y?i:qN==z?Z5:j zn template<I bP>YV gF(Arm&f,Yl*ax,I i0){qb zs YL ae:n-ae,qR=n-x;I YP;I iQ Xd eR Xd cC Xd in XA I gT=n,hh=n,hR=n Zp t zr t<=qR ze t zu i=x+t,j=YL i:Yv i;I a=YL i:n-i,b=ae;I jL=YL W[p Zm][YK]:W XI[p[b+1]];I bt=YL W XI[p[b+1]]:W[p Zm][YK];f.ok Zi=jL-(aN XI/2)>=i0;in Zi=bt-(aN XI/2)>=i0;I qX=YL sl Zd:sr Zd,right=YL sr Zd:sl Zd;iQ Zi=gT zT gT,right);f.floor Zi=hh zT hh,qX);I z=qX Y3(YL V XT.aO:V XT.suc)){I s=(YL ix Zf:Yv ix Zf)-x zI s>0)z zT z,s-1);Ya bP<0)hR zT hR,-s zn eR Zi=z Zk bP<0)f.hR Zi zT hR,hh zn I b6 zw be=qR z6 qs=qR z6 qj zd I ci Ze zM t=qR;t>=1 Yi t){f.qs Zi=qs zI f.ok Zi)qs=t;ci Zi=be zI in Zi)be=t;}f.qs Zl=qs zM t=qR ZH t>=1 Yi t){zb eR[t+1]<t)cC[b6++]=t Z4 qq(b6&&eR[cC[b6-1]]>=t)--b6;I ql zT t+zg iQ Zi,ax Zi),b6?cC[b6-1]-1:qR);qj+=ql-t zI f.ok Zi){zb bP>0)za u=t Z4 u YE u)YC=t Z4 u YE u)bf<qo>(ae-u,ae-t,ae ZL{zb bP>0)za u=ci Zi;u<=ql;u=ci Zj)YC=ci Zi;u<=ql;u=ci Zj)bf<qo>(ae-u,ae-t,ae zn}J qj;}qh qw e8(Yl*ax zu i0=I(-aa*(eL+fK()*(g4-eL)));
++eJ ZA qC=aq;I qj=gF<1>(fW,ax,i0);qj+=gF<-1>(g5,ax,i0);I as=n-ae Zp t zr t<=ae ze t){Yn g5.hR Zi)Yg(as&&fW.floor[as]<t)--as Yu X1 ax Zi,as);qj+=ql zI g5.ok Zi){za u zr u YE u)bf<Y>(ae-t,ae,ae+u ZL za u=fW.qs Zl;u<=ql;u=fW.qs Zj)bf<Y>(ae-t,ae,ae+u zn aF=(aF*15+qj)/16;eM+=aq-qC;eN+=qj;}qw scan(){qG=ap=-1e100;Yl*ax=eb[aW(1000)<f5?10:aW(10)];qb zs ae;I YP zI aW(100)<fG){za i zj 1,x);i<=zg x z6 n)ZT zu l=le(p Za),r=ri(p Za);zK=l;j<=r zR{zb j<ZY zN ri(p Zd)<i)Z;eZ<qo>(j,i Z7 j>Yw zN le(p Zd)>i)Z;eZ<Y>(i,j zn}}}zb dO==2||(dO&&aF>=fV&&aW(100)>=eK)){e8(ax);J;}ll cv=aq;I as=n Zp b=x Z4 b<n ze b){Yn sr Zm z8!X1 b+zg as,ax[b-x]),n)Zk le(p[b+1])>x zV Z;bf<Y>(x,b,b zV zM d=b+2;d YE d zN sl Yt<b-x z2 qf bad=Y;zK:V[p Yt].aO)XH x X6 b){bad Zv qp;}zb bad z2 bf<Y>(x,b,d zn}as=n Zp b=x ZH b>0 Yi b){Yn sl[b+1]z8!as z2 I beg zj b-zg as,ax[x-b]),0 z8 ri(p Zm)<x)Z;bf<qo>(b-1,b,x)zM a=b-2;a>=beg Yi a zN sr[a+1]<x-b z2 qf bad=Y;zK:V[YK].suc)XH b X6 x){bad Zv qp;}zb bad z2 bf<qo>(YY x zn}as=n Zp a=x ZH a Z0--a){Yn sr[a+1]);zK:V[YK].suc)XH x)Yn ix Zd-x-1 z8!X1 n,x+zg as,ax[x-a]))zM d=x Z4 d YE d zN sl Yt<x-a z2 bf<Y>(a,x,d zn}aF=(15*aF+I(aq-cv))/16 zy;I cs=36,et=9,df=6 ZA em zw el zw du zd I bv=3,dH=100 ZA iR,iP,hB,rok;template<I D>qf bz(eH&f,qb cF*aC=nullptr){qb zs Ye f.ae:n-f.ae;I YP ZG aB=[](I zB J Ye i:Yv i;}ZG node ZE(I zB J p[aB(i)];};
qd aj ZE(ZW j){J Ye W XU[p[j+1]]:W[p[n-j]][p[n-Yw]];}ZG rm=[](I zB J Ye sr Za:sl[Yv i];}ZG lm=[](I zB J Ye sl Za:sr[Yv i];};qk h1{I a,c,v,w;X key;};h1 dA[10];I qj zd qd b6 ZE(Xb c){zL rm(a zV)J Zk Ye le(p[c+1])>a+1:ri(p[n-c])<n-a)J;I v=aj(a,c),w=aj(c,a z8 aC zu qN zT v,w)Zk qN>=-z5 S/2||z5 code(qN)!=z5 aU||!z5 bx Zl)J;qN==v?v+=z5 aU*z5 S:w+=z5 aU*z5 S zI zg v,w)ZP)J;dA[qj++]={a,c,v,w,0.};J;}zb zg v,w)ZP)J;X key=v+w-aj(a,a)-aj(c,c)-f.beta*zg 0,zg v,w))*.83+f.Y9 Zo qj==df&&key<=dA[qj-1].key)J;I cM=qj<df?qj++:qj ZH qq(cM&&dA[cM-1].key<key){dA[cM]=dA[cM-1]Yi cM;}dA[cM]={a,c,v,w,key};}zI aC){++iR;I h[]={aC->a,aC->a+aC->d-aC->b,aC->d}Yy 3 zR za k=j Z4 k<3 ZB){I a=Ye h Zd:n-h Zg,c=Ye h Zg:n-h Zd zI(bv==3||x==a||x==c)&&c>=a+2&&c<n)b6(a,c zn}Ya x<n){za c=x+2;c<n ze c)b6(x,c)zM a zd a<x-1 ze a)b6(a,x zn I ml Xd mr Ze Z2 hN=Y zM u zd u<qj ze u){++el ZG[a,c,v,w,ignore]=dA Zj;I jC=c-a,hJ=a,hi=c zM d=c Z4 d<=zg n,c+cs)ze d){zb lm(d)<jC z2 qf bad=Y zI d>c zV ZU:(Ye V[node(d)].aO:V[node(d)].suc)){I t=aB(ix Zf z8 t>a&&t<=c){bad Zv qp zy zb bad z2 hi=d;}zb hi==c)Z;ml[c]=mr[c]=n Zp i=c ZH i>a Yi zB ml Za zT ml XJ,lm(i zV);mr Za zT mr XJ,rm(i zV zn I c5=n;I ox=Ye po[c]-po ZV:po[n-a]-po[n-c];I px=Ye pp[c]-pp ZV:pp[n-a]-pp[n-c]Zp b=a Z4 b<=zg c-1,a+cs)ze b){c5 zT c5,rm(b)z8!c5 z2 ZU:(Ye V[node(b)].suc:V[node(b)].aO)zu t=aB(ix Zf z8 t<=c)hJ zj hJ,t Z7 hJ>b)Z;
I ql zT{hi,b+c5,b+jC+mr Zm})zM d zj c z6 b+jC-ml Zm);d YE d zN b==a+1&&d==c zV Z;++du;hB+=aC!=nullptr;I oy=Ye po Yt-po Zm:po[n-b]-po[n-d];I py=Ye XL:pp[n-b]-pp[n-d]ZA dc=D*(ll(px)*oy-ll(ox)*py z8 Yh c+dc>B)Z;I m=aj(b,d),t=aj(d,b);I qN zT zg v,w),zg m,t)z8 qN ZP)Z;X z=v+w+m+t-aj(a,a)-aj(b,b)-aj(c,c)-aj(d,d)-f.dU*dc-f.Yc qN,0))+f.Y9 Zo aC){++rok;z-=z5 hH Zl YA;}zb f.ao&&z>f.ap-f.aH)z+=Ye f.dn(YY c,d,v,w,m,t):f.dn(n-d,n-c,n-b,n-a,v,w,m,t z8 z>f.ap){f.bq=f.qL;f.aE=f.qs;f.qG=f.ap;f.ap=z;hN=qo Zk D>0){Y8 a=a;Y8 b=b;Y8 c=c;Y8 d=d;}qz{Y8 a=n-d;Y8 b=n-c;Y8 c=n-b;Y8 d=n-a;}I where=qN==v?a:qN==w?a+d-b:qN==m?d:a+d-c;f.qs=Ye where:n-where zy}}zb aC&&hN)++iP;J hN;}qe b7{X out Xd in Xd err zd ll gm zw ey zd qk je{I x,y,w;X qi;};je fl[128];I qj zw ip=2100,qR zd I fq Ze Xd jZ zr X ja=.039,bc=.1,dy=.25,gO=.03;qw init(){YB)qS(fq Za,W Za,qI W Za zn qw sample(I k,X qi){zs zt Zg,y=zt[k+1];fl[qj++]={x,y,fq Xj,qi};}qw br(qf eB){X bs=fl[qj-1].qi ZN qj XM qd[x,y,w,qi]=fl Za zI Yw<qj||!eB){X ju=(bs-qi)*aj;X c2=(-w+out Zc+in Zf z8 c2>bc YA){X e=qQ(ju-c2,-aa,aa)ze gm;err+=abs(e);out Xx qQ((1.-ja*gO)*out Zc+ja*e,-dy YA,dy YA);in Zf=qQ((1.-ja*gO)*in Zf+ja*e,-dy YA,dy YA zn}bs zj bs,qi zn qj zd}qw sync(zN ee-qR<ip)J ze ey;qR=ee;I x Xd y XA YB)x Xp I(out Za),y Xp I(in Za);YB)zH zc j)W Xe=fq Xe-x Za-y Zd;I YP;YB)aN XU=W XU[p XJ]zy qe dm{
qy I gY=4096,h6=gY*4,g1=8192;qK U=uint64_t;qk bI{U a[8]{};qw set(I zB a[i>>6]|=U(1)<<(i&63 zn qw hd(I zB a[i>>6]&=~(U(1)<<(i&63)zn qf cj(I i)qb{J(a[i>>6]>>(i&63))&1;}qf aT(qb bI&b)qb{U v zd zH<8 zR v|=XS&b.XS;J v!=0 zy;qk aY{bI an,aP;U aO[16],qP;I d,bt,fO Z2 dq;};qk eE{ll dc;X val;float qA;I qM,iv,k,qs;};aY GA[gY],GB[gY];eE bO[h6],aI[gY];I dY Ze[gY],aB[g1],bn,a5;bI aD Xd qB Xd jp Xd cb XA I gq Ze Xd cnt XA U bU Xd op Xd table[64][256];X w Ze Xd ct Xd cO,g9,hk=-1.25,fe=-.22,gamma=-.11,iL=-.016 Z2 d6;I bw=7,fA zd X a6 zw f4=89;X qW=0.,jA=.862;I cu=640,cm=120,ax=12,fp zr YV rk(I x){J d6&&x?Yv x:x;}ll hI zw hl zw fz zw gs zw en zw hM zd X cT,bZ;ai aV;I hO Xd gN Xd iJ Xd gn Ze Z2 di=Y;X cq=.285,shift=0.,g7 XA qw aE(){shift=0. Zp zZ){zs aV.a[rk(t)],k=rk(ix Zc);hO Zi=k;gN Zg=t;iJ Zg=hO[t-1];gn[hO[t-1]]=k;}gn[hO[n]]zd zG zc zB X v zj cO,w Za[gn Za]);g7 Xp v;shift+=cq*(v-ct Za zn}qh X dw(I k,qb bI&r){zs gn Zg;X a=k==n||r.cj(k zV?ct Zg:cO;X b=!x||r.cj(x)?g7 Zg:cO;J a+cq*(b-a zn YV gB(qb aY&z,I t,I k){J z.fO+z YZ.cj(hO Zi)-(gN Zg<=t zn qw cR(zu YP;aY&aL=GA Zl;aL zE aL.dq Zv aL.bt zd aI Zl={0,0.,0.f,0,0,0,-1};a5 zr X q=zX zk Yh g,1);g9 zj Yh g,1)*bM;cO=0.;U x=1399123439;zG zc zB qB Za zE jp Za zE aD Za zE cb Za zE cnt Za zd I u=p[rk(i)];op Xp d6?(U(X5 o)<<32)+X5 p:(U(X5 p)<<32)+X5 o;x^=x<<13;x^=x>>7;x^=x<<17;bU Xp x;zH zc j){I v=p[rk(j)];I r=d6?E Z6 Zj.e:E Zj Z6.e;w Xe=(d6?W Z6 Zj:W Zj Z6)+lround(zX aj*r)-q*r;
zb w Xe>=aa*hk||j==i zV cb Za zU j zn ct Xp w Za[i==n?0:Yw];cO+=ct Xy}cO=cO/(n zV+fe YA;aE zp YI Y2 p[rk(i)];qb eF&h=V Zj;jp[d6?Yv h.l:h.r]zU i);qB[zk d6?Yv h.r:h.l,i-cm)]zU i);Zu&fn=d6?h.suc:h.aO Zk fn zF)aL.aP zU i)zM v:fn){I j=rk(ix Z6 z8!aD Za.cj(j)){aD Za zU j);gq Zd[cnt Zd++]=i zy aL YZ zU i);aL.qP^=bU Xy}aI Zl.val=shift-dw(0,aL YZ)zM t=2;t zc t)za q zd q<8 ze q)qB Zi.a[q]|=qB[t-1].a[q];U bp zd Z9){zL(j&31))aL.aO[j/32]=bp;bp+=op Zd;}Zz);XK+(i<=n?op Za:0 zn}qh U qC(qb aY&g,I k zu i=k>>5,b=i*4;qg r=qg(g YZ.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g.aO Za+table Zm[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qe gZ{X cq=.41,as=1.25;float bs Ze XA qw init(){z9 zs zt[rk(i)],r=d6?Yv Xo:Xk ZA ad Zn t=n;t>=i Yi t zN t<r&&!aD[t+1].cj(i)){ad+=ll(I(op Za))*I(op[t+1]>>32)-ll(I(op Za>>32))*I(op[t+1]);ad zj ad,0LL ZL ad zd bs Zi Xp float(cq*zg as YA,g9*ad)zn}}qh X fF(qb aY&g,I t,I first){zb first>t)J 0.;X q=0. ZN first>>6;i<=(t>>6)zQ U aA=g YZ.Xh zI i==t>>6)aA&=~U(0)>>(63-(t&63))Yg(aA){q+=bs Zi[64*i+qt(aA)];aA&=aA-1 zy J q zy qh float i3(){zb bn<=cu)J-1e30f;qH(bO,bO+cu,bO+bn,[](qb eE&a,qb eE&b){J a.qA>b.qA;});bn=cu;J bO[cu].qA;}qf optimize(z4 X a7=ac;cR zp gZ::init zp aY*ao=GA,*qs=GB Zp zZ zN zP bn zd float dj=-1e30f zM g zd g<a5 ze g){zL(g&255)&&zP aY&z=ao[g]ze fz;I f zw am zd ZQ 8 zQ
U aA=z YZ.Xh Yu f&&aA)f=i YQ(aA);U d=aA&jp Zi.Xh zI d){zb am||(d&(d-1))){am=ZH qp;}am=i YQ(d zn}zb am<0)Z Zk t-f>cm zN am&&am!=f)Z;am=f;}X jr=gZ::fF(z,t,f);I d=z.d+z YZ.cj(t)ZG dn ZE(I k){++hI;I nd=d-(k<=t),bd=gB(z,t,k z8 zg nd,bd)>ax)J;U a=qC(z,k)ZA eW=ll(I(op Zg))XG;X val=-1e100;I hV=-1 Zp h=z.bt;h Z0 h=aI ZJ.qs){++hl;X r=aI ZJ.val+w[aI ZJ.k]Zg zI r>val)val=r,hV=h;}val-=g9*eW zI z YZ.cj(k-1))val+=(1.-cq)*(cO-ct[k-1]);I b=iJ Zg zI z YZ.cj(b))val+=cq*(cO-g7 Zm z8 t==n)val+=w Zg Zl-dw(k,z YZ);X j4=di?nd+cq*(bd-nd):X(zg nd,bd));float ba=val+jr-(k<=t?gZ::bs Zi Zg:0.f)+aa*j4*(gamma+iL*j4)Zk fp&&((k==t&&z.dq)||(k==hO Zi&&!z.fO)))ba=1e30f zI ba<dj)J;bO[bn++]={aI[hV].dc+eW,val,ba,hV,g,k,nd}zI bn==h6)dj=i3(zn zI am){zb z.aP.cj(am)&&qB Zi.cj(am))dn(am ZL{ZQ 8 zQ U aA=z.aP.Xh&qB Zi.Xh Yu aA)Z zI hk>-9.){U jj Zn h=z.bt;h Z0 h=aI ZJ.qs)jj|=cb[aI ZJ.k].Xh zI i==f/64)jj|=U(1)<<(f&63);aA&=jj;}qq(aA zu k=i YQ(aA);aA&=aA ZH dn(k zn}}}zL bn zf i3 zp gs+=bn Zk t==n z2 qY(aB,0,qI aB);a5 Zn h zd h<bn ze h){qd u=bO ZJ;I k=u.k;dY Zi ZJ=(u.qM<<9)+k;qb aY&z=ao[u.iv];bI r=z YZ;r.hd(k);U qP=z.qP^bU Zg;I cM=qP&(g1-1)Yg(aB[cM]){Zx a7=qs[aB[cM]-1]Zk a7.qP==qP&&!memcmp(&a7 YZ,&r,qI r)z2 cM=(cM zV&(g1-1 zn zL aB[cM]){aY&y=qs[a5];aB[cM]=++a5;y=z;y.qP=qP;y YZ=r;y.fO=gB(z,t,k);y.d=u.qs;y.bt=ZH y.dq=!y.d;y.aP.hd(k);ZQ cnt Zg zQ I v=gq Zg Za Yu r.aT(aD Z6))y.aP zU v zn za i=(k>>5)Z4 i<=n/32 ZT)y.aO Za-=op Zg;}
aY&y=qs[aB[cM]-1];u.qs=y.bt;y.bt=h;u.val-=dw(k,r);aI ZJ=u;}swap(ao,qs zn++en;cT=-1e90;I at=ZH ZQ bn ZT)zb bO Za.val>cT&&Yh c+bO Za.dc<=B)cT=bO Za.val,at=i zI at<0 zf ai cD=qr;cD.a[rk(n)]=zt[rk(bO[at].k)]Zp i=n-1,h=bO[at].qM;i Yi i zu z=dY Za ZJ;cD.a[rk(i)]=zt[rk(z&511)];h=z>>9;}cD.qO Zo cD Zt>ac+1e-14){++hM;ad=cD;ac=cD Z3 bZ YT(Q+100000*(n-1)zn zC}qf cn=Y;qw fX(X af){zL cn&&af>=.25){aV=ad;cn=qo zy qw final(z4 X qm=zi Zk qm+.004>=ql)J;Y5;Yq a6=0. Yu cn)aV=qr;z9 zs zt Xy a6+=zg i-le(x),120)+zg ri(x)-i,120 zn a6*=.5/n zI a6>f4)J;X aQ=qm+(ql-qm)*(a6>53?.55:.92);X hf=sqrt(480./n)*qQ(sqrt((aQ-qm)/.49),.25,1.1);I qU=qQ(I(cu*hf),64,1800),dC zd X es=0.;ZQ bw zQ X a=zi,qX=aQ-a Zk qX<.004||dC>=3 z2 d6=(i+fA)&1;Y5;Yq di=i>=3;cu=qU zI i>=2){cu=qQ(I(qU*(.72+fK()*.93)),64,2048);cm=43+aW(137);hk=-.95-.55*fK zp gamma=-.038-.14*fK zp fe=-.095-.215*fK zp iL=-.004-.018*fK(Z7 es>0 zN qX<es*74 z2 cu zT cu,I(zg 3000.,qX*.82/es))zn X c6=ac Yu optimize(aQ)z2 X ed=(zi-a)/cu;es=es?.4*es+.6*ed:ed zI ac>c6+1e-14)dC zd qz++dC;}qW+=zi-qm zy qe ic{X qi Xd hP;X ik(I t){J qQ(.83*qi Zi,-.65 YA,.65 YA zn qw jF(I t,X qs){X y zj 0.,qs)-zk 0,-W[zt Zi][zt[t+1]]);X a=qQ(y,-2. YA,2. YA);hP+=.0017*(a-hP);qi Zi+=.116*(a-hP-qi Zi zn}qe av{I bN=1,f7=5;X dB=.09,iq=.35,gw=.14,hE=.69 ZA ga,gj,hN,ep;qk fS{cF a8,other;I bu,qU,qj;X aJ,fO Z2 cE;qw reverse(z5 hZ&ds){ds.i5(qU);I a=a8.a,b=a8.b,c=a8.c,d=a8.d;
cF m{a,a+d-c,a+d-b,d,0,{}};m.he zp m.apply zp za i:{YY c,d})aN Xg=W Xg[zt XJ]Yi b7::qj zy;}I eo=7;X iy=.275,jw=.067,i7=.94;X jv=.47,jN=.59,ez=.024,jl=.32;X f0=1.,jH=.50,i6=1.012,ek=2.3,ed=.8;I jo=9,io=43,f1=40,gv=3;qe eC{qy I K=4;I a1 Xd bc Xd aK,hT Xd target Ze Xd bL XA I q,cx[K]Xd qn[K]Z2 cH(I zB zO<Xw)Z;zL a1 Zd){a1 Zd Z1 J qo zy zO<Xw)Z;bc Zd=aK zI cH(a1 Zd)){a1 Zd Z1 J qo zy J Y;}qf gz(qf){z9 a1 Xp hT Xp bL Za zd zK=i Z4 j zc j){zs zt Za,y=zt Zd zI aG Xj||Xk<=Xc l)target Za[bL Za++]=j zy za i=n;i Yi zB++aK;cH(i zn q zd YI)zb a1 Za)hT[a1 Za]Z1 qz++q Zk q>K||q<2 zf q zd YI)zL a1 Za){qn[q]zd zK Z1 j;j=hT Zd)cx[q][++qn[q]]=zt Zd ze q;}J qo zy qe h8{qK fR=ZC;qy X fk=-1e90;qy I as=80000000;I d[4],x[4]Xd ch Xd r Xd O[4]Xd P[4]Xd lo[4]Xd hi[4]XA I gA[4][4]Xd qu[4]Xd br[4]Xd beg Xd L Xd H XA I j2 Ze Xd b6 Ze Xd aK Ze Xd ft Xd qX[4][4]Xd right[4][4]XA qk jW{I r zw m zw c zd unique_ptr<X[]>eU;unique_ptr<I[]>ej;unique_ptr<fR[]>trace;qw reserve(Xb b,I t){zb r<a)eU.qD(),eU.qD(new X[r=a]z8 m<b)ej.qD(),ej.qD(new I[m=b])Zk c<t)trace.qD(),trace.qD(new fR[c=t]zn}dP;X a Ze Xd b Ze Xd z Ze Xd w Ze Xd co;I hX,aw,iS,qW;qh X gE(ZW k,I y){J co*(ll(O Za[d Za]-O Za Zg)*Xc p-ll(P Za[d Za]-P Za Zg)*Xc o zn qw iV(I d5 zu id[]={0,1,2,3};ZQ eC::q ZT)zH<i zR zb eC::qn[id Za]>eC::qn[id Zd])swap(id Za,id Zd);
ZQ 4 zQ d Xp i<eC::q?eC::qn[id Za]:0 zM u zr u<=d Za ze u){I y=x XW=eC::cx[id Za]Zj;ch Zf Z1 r Zf=u;O XW=O Za[u-1]+Xc o;P XW=P Za[u-1]+Xc p zy ZQ 4 zQ za u zr u<=d Za ze u YG x XW;lo XW zj Xc l,lo Za[u-1]zV Yy 4 zR gA Xe Zj=gA Xe[u-1]zM p:Xc aO)gA Za[ch[p]]Zj zj gA Za[ch[p]]Zj,r[p]zn hi Za[d Za]=n zM u=d Xy u Yi u)hi Za[u-1]zT V[x XW].r,hi XW)ZH}I m zd z9 I y=zt Xy ft Zf=i zI ch Zf)beg[++m]Z1}beg[m+1]=n Z4 z7<4 ze j zu k Zn u zd u<=d Zd ze u){zb u>d5)lo Zd Zj zj lo Zd Zj,ft[x Zd[u-d5]]z8 u+d5<d Zd)hi Zd Zj zT hi Zd Zj,ft[x Zd[u+d5+1]]-1)Yg(k<d Zl&&gA Zl Zd[k+1]<=u)++k;qu Zd Zj=gA Zd Zl Zj;br Zd Zj=k zy za zo<4 ZT)z7<4 zR zb i!=j zu a zw b Zn u zd u<=d Za ze u){qq(a<=d Zd&&(hi Zd ZV<lo XW||a<gA Xe Zj))++a Yg(b<d Zd&&lo Zd[b+1]<=hi XW&&gA Zd Za[b+1]<=u)++b;qX Xe Zj=a;right Xe Zj=b zy I l zw h zd zG<=m zQ qq(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Yg(l<d Zl&&hi Zl[l]-l<i)++l;L Za zj l,beg[zk 0,i-d5)]-i);H Za zT h,beg[zg m,i+d5)+1]-1-i zn X g zj 1,Yh g);co=g*bM ZG ar ZE(I u,I v){J E Zj Z6.g-zX g*E Zj Z6.e;}Zp v zr v zc v){X qU=ar(x[ch Z6][r Z6-1],v)zM u zd u zc u)w Zj Z6=ar(u,v)-qU;}za u zd u zc u)zO<=d Zl ZB){a Zj Zg=w[x Zl Zg]Zj;b Zj Zg=w Zj[x Zl Zg];z Zj Zg=gE(0,k,u zn}qK D2[[gnu::vector_size(16)]]=X;qK I2[[gnu::vector_size(16)]]=long long;qh D2 load(qb X*p){D2 v;qS(&v,p,16);J v;}qh I2 gg(qb ll*p){I2 v;qS(&v,p,16);J v;}qh qw store(qw*p,Zu&v){qS(p,&v,16 zn qh D2 mx(D2 x,D2 y){J x>y?x:y;}
X bo(I d5,ai&out,z4 aw=iS=qW=hX zd zL eC::gz(Y)||eC::q>4){hX=2;J fk;}iV(d5);I K=d Zl z6 A=d YS z6 B=d YD z6 C=d Xa z6 sz=B*C*K;dP.reserve(4*sz,A*B*C,zg as,A*sz));X*eU=dP.eU.get zp I*ej=dP.ej.get zp fR*trace=dP.trace.get zp qY(aK,-1,qI aK);I v[4]Yf b3[]={0,0,C,1}zM&u=v YS;u<A ze u)za v2=qX YS YD Zj;v2<=right YS YD Zj ze v2){v YD=v2 Zp v3 zj qX YS Xa Zj,qX YD Xa[v2]),e zT right YS Xa Zj,right YD Xa[v2]);v3<=e ze v3){zL(iS++&1023)Y0>=ql){hX zr J fk;}v Xa=v3;I h=u+v2+v3;I l=L ZJ,p=H ZJ,id=v2*C+v3 Zp zo<4 ZT YH v Xy l zj l,zk qu Xe,lo Xe-h));p zT p,zg br Xe,hi Xe-h)Z7 l>p)Z zI aw+p-l+1>as){hX=3;J fk;}ej[u*B*C+id]=aw-l;fR*iG=trace+aw;aw+=p-l+1 ZA hW XA qY(hW+l,0,(p-l zV*qI(ll));X*gD=eU+id*K;I qR[]={0,x YS Zj,x YD[v2],x Xa[v3]}zM zo<4 zQ X*b2=gD+i*sz Yu v Za){fill(Yx z8!h)b2 Zl zd Z;}I j=v2-(i==2),k=v3-(i==3)Zk aK Zd Zg!=u-(i==1)){fill(Yx);Z;}I ll zj l,j2 Zd Zg),rr zT p,b6 Zd Zg)Zk ll>rr){fill(Yx);Z;}fill(b2+l,b2+ll,fk);fill(b2+rr z6 b2+p z6 fk);I y=qR Xy X f Zn c zr c<i ze c)f+=gE(c,v[c],y);X d1=i==1?0:w[qR YS]Zf,d2=i==2?0:w[qR YD]Zf,d3=i==3?0:w[qR Xa]Zf;X*gP=gD-b3 Za*K;I k0=ll YN(;k0<rr;k0+=2 zu k=k0;D2 e0=load(gP+k)+load(a Zf+k),e1=load(gP+sz+k)+d1,e2=load(gP+2*sz+k)+d2,e3=load(gP+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(b2+k,e+load(z Zf+k)+f);store(hW+k,gg(hW+k)|(t<<(i*2))zn za k=k0;k<=rr ZB){
X e0=gP Zg+a Zf Zg,e1=gP[sz+k]+d1,e2=gP[2*sz+k]+d2,e3=gP[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);I t=((p1>p0)<<1)ZK b2 Zg zj p0,p1)+z Zf Zg+f;hW Zg|=t<<(i*2 zn}gD[l]=h?fk:0.;iG Zl=hW[l]zM k=l Z4 k<=p ZB){X e0=gD[k-1],e1=gD[sz+k-1]+b[qR YS]Zg,e2=gD[2*sz+k-1]+b[qR YD]Zg,e3=gD[3*sz+k-1]+b[qR Xa]Zg;X p0 zj e0,e1),p1 zj e2,e3);iG[k-l]=hW Zg|((p1>p0)<<1)ZK gD Zg zj p0,p1 zn++qW;aK[v2][v3]=u;j2[v2][v3]=l;b6[v2][v3]=p zy X ad=fk;I h=ZH ZQ 4 ZT)zb eU[(i zV*sz-1]>ad)ad=eU[(i zV*sz-1],h=i zI h<0){hX=4;J fk;}ZQ 4 ZT)v Xp d Xy out=qr zM t=n;t Yi t zu where=ej[(v YS*B+v YD)*C+v Xa]+v Zl;
#line 473 "EscortFlex-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zj 1,Yh g),iN=Ym g-Yh g-co*(Ym c-Yh c)-g*zX(Ym e-Yh e);J iN zy qe h8{I cm=8,dD,hM,all;X iX,d8 Z2 iW(zu cC[4],c zd z9 zs ad.Xh,j zd for(;j<c ze j zu z=cC Zd zI aG Ys Zc||V Ys.r<=Xo z2}zb j==c zN c==4 zf cC[c++]=x zy zC}qw gl(z4 X qu=zi zI qu+.01>=ql||!iW())J;Y5;zL eC::gz(Y))J;I aw zr ZQ eC::q ZT)aw*=eC::qn Za Z4 I d5=aw<(Y6)*25.e6?n:zg n,cm);I dC zd ZQ 20&&dC<2 Y0+.005<ql zQ ai out;X bZ=bo(d5,out,ql-.003 z8 hX)qp ze dD;all+=d5==n Zk bZ>1.e-8&&Ym c<=B&&out Zt>ac+1.e-13){X a7=ac;qr=out;qV()ze hM;dC zd d8 YT(Q+100000.*(n-1)ZL{zb d5==n z2 d5 zT n,d5*2)ze dC zy iX=zi-qu zy qe bR{qK Bits=ZR;X qi(ll c,I g,I r){J(g==0&&n>1?-60.:log((X)zk 1,g)))-c*bM-zX r;}qf fL(ai&p){Bits qW;z9 zs p.Xh X0 qW Zc||Xo>i||Xk<i||(ca Zc&~qW).any()zf qW zU x zn J p.c<=B;}}qe b8{qy I M=10,T=ZS M;qk jf{I YY o,p,qu,l,r;};qk bW{ll c;I g,r,cv;};qk ig{I cv,v;};qk h2{I m zw L[M],R[M],aD[M],dg[M];jf q[M];bV bZ[M][M]ZA a4,eg[M][M];I dd,de,js[M+1]ZA O[T],P[T],cg[T],ii;I b4[M],qx[M+1];};I hC,e9,f2,i1,cK,hN,il;X aJ,fm Z2 fC(h2&d,z3 a,ZD aX,I qJ){Yl m=d.m=aX zm zI m<2||m>M Yj a9 Xd qA Xd fo XD d4 Xq fill(a9,a9+N,-1);ZQ m zQ I t=aX Za zI t<1||t+qJ-1>n||(i&&aX Xn+qJ>t)zf zs ZI Zi,y=ZI[t+qJ-1];a9 Xx a9 Zf Z1 d.q Xp{x,y,XC+(qJ>1?Xc o:0),XE+(qJ>1?Xc p:0),t,zk Xo,Xc l-qJ zV,zg Xk,Xc r-qJ zV};d.dg Xp i&&aX Xn+qJ==t;}Z9 zu z=ZI Zd;qA Ys=j Z2 fixed=a9 Ys<0;
fo Zd=fo Xu+(fixed?V Ys.o:0);d4 Zd=d4 Xu+(fixed?V Ys.p:0);}d.a4=a.c;d.dd=a.g;d.de=a.e;d.ii Zn x zd x<m ze x){Zx u=d.q Zc;I l=u.l,r=u.r,hU Zn z zr z zc z)zb a9 Ys<0){zb ca[u.a]Ys||ca[u.b]Ys)l zj l,qA Ys zV Zk aG[u.a]Ys||aG[u.b]Ys)r zT r,qA Ys-qJ);}Ya a9 Ys!=x&&(ca[u.a]Ys||ca[u.b]Ys))hU|=ZS a9 Ys;d.aD Xx hU;d.L Xx l;d.R Xx r;d.ii+=u.p;zO<m ZB){Yl t=aX Zg;d.eg Zg Xx ll(fo[t-1])*u.p+ll(d4[n]-d4[t+qJ-1])*u.o;Xt={0,0};zL d.dg Zg)Xt=Xt+E[ZI[t-1]][u.a]Zk k+1==m||!d.dg[k+1])Xt=Xt+E[u.b][ZI[t+qJ]]Zk l<=t&&t<=r)d.b4 Zg|=ZS x;}d.a4-=d.eg Zc Zc;d.dd-=d.bZ Zc Zc.g;d.de-=d.bZ Zc Zc.e Zk d.dg Zc){qd e=E[d.q[x-1].b][u.a];d.dd-=e.g;d.de-=e.e;}ZU zd y<x ze y)d.a4-=ll(d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cg Zl zd Yl gV=(ZS m)-1 Zp qx zr qx<=gV ze qx){zs zl(qg)qx),k=qx^(ZS x);Zx u=d.q Zc;d.O[qx]=d.O Zg+u.o;d.P[qx]=d.P Zg+u.p;d.cg[qx]=d.cg Zg Zp v=k;v;v&=v-1){Zu&y=d.q[zl(qg)v)];d.cg[qx]+=zg ll(u.o)*y.p,ll(y.o)*u.p zn}J d.a4>=0&&d.dd>=0&&d.de Z0}qf cy(qb bW&a,qb bW&b){J a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dn(Zw bW>&v,bW a,I as){for(Zu&b:v)zb cy(b,a)){++cK;J Y;}size_t n zd for(Zu&b:v)zL cy(a,b))v[n++]=b;v.resize(n)Zk as>0&&n>=size_t(as)){qd key=[](qb bW&q)->X{J.000015*q.g-zX q.r-q.c*bM;}ZG it=min_element(v zq v Y1[&](qd x,qd y){J key(x)<key(y zn)Zk key(*it)>=key(a)){++il;J Y;}*it=v.back zp v.pop_back()ze il;}zC}qf bo(Yd ZD aX,X ql,I as,I qJ=2){
qb X qu=zi zI Y6<.003 zf h2 d{}Yu fC(d,a,aX,qJ))J Y ze hC;Yl m=d.m,gV=(ZS m)ZH Zw Zw bW>>h((ZS m)*m);Zw ig>a2{{0,-1}};a2.reserve(4096);X qU=a Zt,ad=qU;I bJ zd bW bK{}ZG push ZE(I qx,I x,bW q){zb qx==gV){X cB=bR::qi(q.c,q.g,q.r z8 cB<=ad+1.e-13)J;ad=cB;bJ=a2 zm;a2 zY{q.cv,x});bK=q;}qz{Zx im=h[qx*m+x]Yu dn(im,q,as))J;a2 zY{q.cv,x});q.cv=I(a2 zm)ZH im zY q);}}ZA c3[M][M+1]zE zH<m zR{c3 Zd[m]=ZX 55 zM k=m ZH k Z0--k)c3 Zd Zg=(d.b4 Zg&(ZS j))?zg d.eg Zg Zd,c3 Zd[k+1]):c3 Zd[k+1];}qd e7 ZE(I qx,I k,I y,ZO rem,bW v){qd e=Xt zI k&&d.dg Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.eg Zg Zc+d.O[qx]*d.q Zc.p;v.g+=e.g;v.r+=e.e ZA lower=d.cg[rem]+(d.O[qx]+d.q Zc.o)*d.P[rem]Zp d0=rem;d0;d0&=d0-1){lower+=c3[zl(qg)d0)][k+1]zI v.c+lower>B)J;}zb v.c+lower<=B){++i1;push(gV^rem,x,v zn}Zp x zd x<m ze x)zb(d.b4 Zl&(ZS x))&&!d.aD Zc)e7(0,0,0,x,gV^(ZS x),{d.a4,d.dd,d.de,0})Z2 fM=qo Zp qx zr qx<gV ze qx){zb zi>=ql||a2 zm>195000){fM=Y;qp;}I qX=d.b4[zv(qg)qx)]&~qx,k=zv(qg)qx z8!qX)Z;++f2 Zp i=qX;i;i&=ZY){zs zl(qg)i z8 d.aD Zc&~qx)Z;Yl rem=gV^(qx|(ZS x))Zp b=qx;b;b&=b-1){I y=zl(qg)b)YN(qd v:h[qx*m+y])e7(qx,k,y,x,rem,v);}}}e9+=fM;aJ+=zi-qu;zL bJ zf out=a Zp i=m XM zL bJ zf Zu z=a2[bJ];Zu q=d.q[z.v];Ym a[aX Za]=q.a zI qJ>1)Ym a[aX Za+1]=q.b;bJ=z.cv;}Ym qO Zo bJ||Ym c!=bK.c||Ym g!=bK.g||Ym e!=bK.r||!bR::fL(out)zf++hN;fm zj fm,ad-qU);zC}}qe ei{qy I g2=11;qk hY{I to;float ay;};
qk gX{I n;I a[9];X v;};qk dM{zA at;X ay;};I cZ,ex,e6,hc,f9,gS,fT;X aJ,fm;X qi(X G,ll gE,qb bV&e){J e.g-G*(bM*gE+zX e.e zn Zw dM>g8(z3 a,I cf,X aQ){qb X G zj 1,a.g),jt=cf==0?.88:cf==1?.23:1.41;I P XD O Xq za Yr){zs Xr;P Zg=P[k-1]+XE;O Zg=O[k-1]+XC;}XV float,I>>qT;array<Zw hY>,N>dN ZG bz ZE(ZW j){qb zs ZI Za,y=ZI Zd ZA o=O Xu,p=P[n]-P Zd Zk i<j)o-=XC;qz p-=XE ZA g3=ll(O Xn)*XE+ll(P[n]-P Za)*XC;J o*XE+p*XC-g3;};z9 zL(i&7)Y0>=aQ z2 qb zs ZI Xy Zu a7=E[ZI Xn]Zc+E Zc[ZI XJ];Zw hY>v;zK=Xo;j<=Xk zR zb abs(i-j)>1){Yl l=ZI Xu,r=ZI[j+1],y=ZI Zd;qb qf a0=l&&aG Zc[l],b0=r&&ca Zc[r]Zk(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Z;Zu e=E[l]Zc+E Zc[r]-a7;X ay=qi(G,bz(i,j),e)+(1-jt)*G*bM*bz(i,j)-14500.*(a0+b0);ay+=cf==1?45.*zg 70,abs(i-j)):20.*zg 25,abs(i-j))Zk ay>-45000.)v zY{j,float(ay)});}qd eQ=[](qd a,qd b){J a.ay>b.ay;}Zk v zm>g2){qH(v zq v XX g2,v Y1 eQ);v.resize(g2 zn zL v zF){sort(v zq v Y1 eQ);qT.qE(-v Zl.ay,i);dN Xp qL(v zn}I fb zT 27,I(qT zm)z8 I(qT zm)>fb)qH(qT zq qT XX fb,qT zx);qT.resize(fb);sort(qT zq qT zx);Zw dM>out,a7 ZG dn ZE(qb gX&b,X cB){zA at(b.a,b.a+b.n);sort(at zq at zx);cB+=480.*b.n YN(Zx u:a7)zb u.at==at){u.ay zj u.ay,cB);J;}a7 zY{qL(at),cB});}ZG cmp=[](qd a,qd b){J a.v>b.v;}YN(qd[_,u]:qT)zb zi<aQ){Zw gX>aU{{1,{u},0.}},qs;float jI=-95000.f Zp d zr d<=7&&!aU zF Y0<aQ ze d){qs z1
for(Zu&b:aU)for(qd[j,ay]:dN[b.a[d-1]]){zb j==u&&d>=3){++hc;dn(b,b.v+ay);Z;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ay<jI)Z;gX v=b;v.a Yt=j;v.n=d Z4 v.v+=ay;qs zY v)ze e6;}zb qs zm>11){qH(qs zq qs XX 11,qs Y1 cmp);qs.resize(11 zn aU.swap(qs);}}qd qA=[](Zu&a,Zu&b){J a.ay>b.ay;};sort(a7 zq a7 Y1 qA);Yl b6=min<I>(17,a7 zm);f9+=a7 zm;ZQ b6 zQ zb zi>=aQ z2 zb i<8)out zY a7 Za);zK=i Z4 j<b6 zR{zA v;set_union(a7 Za.at zq a7 Za.at Y1 a7 Zd.at zq a7 Zd.at Y1 back_inserter(v))Zk v zm<5||v zm>b8::M||v==a7 Za.at||v==a7 Zd.at)Z Z2 dup=Y YN(Zu&z:out)zb z.at==v){dup Zv qp;}zL dup)out zY{qL(v),.56*(a7 Za.ay+a7 Zd.ay)+2500.})Zk out zm>=27 z2}zb out zm>=27 z2}sort(out zq out Y1 qA);J out;}qf gl(Yd I cf,z4 qb X qu=zi zI n<31||Y6<.025 zf++cZ ZG a5=g8(a,cf,zg ql-.010,qu+.047)z8 a5 zF)J Y ze ex;ai ad=a Z2 good=Y;I k zd for(Zx[v,r]:a5){zb zi+.004>=ql||k>=10)qp ZB ze gS;ai p zI b8::bo(p,a,v,zg ql,zi+.018),19,1)&&p Zt>ad Zt+1.e-13){ad=p;good=qo ze fT;}}aJ+=zi-qu;zL good zf out=ad;fm zj fm,ad Zt-a Zt);zC}}

qe au{qK i8=ZR;qy X gW=-1e90;qv I ia XA qv X aj,gk;qv qg mx(qg x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68bu;J x^(x>>16 zn qv X jq(ZO y){qd e=E Xj;J e.g-gk*e.e;}qv qf bC(ai&q){qf bc Ze Z8 Za X0 bc Xi za v:Xm)zL bc Z6 zf bc Zc Zv}q.qO zp J q.c<=B;}qk cY{qg short i,j;ZC x,y,bucket;X h Z2 operator<(qb cY&q)qb{J h>q.h zy;qk St{I fz zw bO zw gS zw iN zw dps zw f5 zw bad zw hr zw e4 zw iU zw bi zw bj zw wx zw wy zw sgn zd X rawH zw aJ zd};qv St zz;qv I hu Xd so Xd sp XA qv i8 S0;qv X ct(Xb b){J E ZV Zm.g-gk*E ZV Zm.e;}qv X iT(z3 A X2){I a=A.a Xn,b=A.a[j+y],x0=A.Xh,x1=A.a[i+x-1],m0=A.a[i+x],m1=A.a Xu,y0=A.XS,y1=A.a[j+y-1]ZA ox=so[i+x-1]-so Xn,px=sp[i+x-1]-sp Xn,oy=so[j+y-1]-so Xu,py=sp[j+y-1]-sp Xu,om=so Xu-so[i+x-1],pm=sp Xu-sp[i+x-1];qb ll xy=oy*px-ox*py,xm=om*px-ox*pm,my=oy*pm-om*py;X a7=ct(a,x0)+ct(x1,m0)+ct(m1,y0)+ct(y1,b);J zk{ct(a,y0)+ct(y1,m0)+ct(m1,x0)+ct(x1,b)-aj*(xy+xm+my),ct(a,m0)+ct(m1,y0)+ct(y1,x0)+ct(x1,b)-aj*(xy+xm),ct(a,y0)+ct(y1,x0)+ct(x1,m0)+ct(m1,b)-aj*(xy+my)})-a7;}qv qf dv(z3 a X2){za X3 x ZB)za h=j;h<j+y ze h Y2 Xr,v=ZI ZJ zI ca Z6 Zj||V Z6.l>=X5 r zf}zC}qv I typ(z3 a X2 zu hi zw lo=n z6 jS zw jT=n+1 Zp X3 x ZB zu r=hu[Xr];lo zT lo,r);hi zj hi,r zn za k=j;k<j+y ZB zu r=hu[Xr];jT zT jT,r);jS zj jS,r zn J hi<jT?1:lo>jS?-1:0;}
qv Zw cY>bH(z3 a,z3 b,I sign,I as,I dI,X aQ){YI Y2 ZI Xy ia Zj Z1 hu[b.Xh]Z1 so Xp so Xn+X5 o;sp Xp sp Xn+X5 p;}Zw cY>b1[16];I j9 zw fy zd Yl c5 zj 6,as/2);Yl hL[]YD={{1,1},{2,2},{4,4},{2,5},{5,2},{3,7},{7,3}}YN(Zx w:hL){zs w Zl,y=w YS;I b3=n>260?2:1 ZN 1+(dI+x)%b3;i+x+3<n;i+=b3){zL(++fy&7)Y0>=aQ)goto ql;zK=i+x+zk{3,n/28,1});j+y-1<=n;j+=b3){++zz.fz;I qJ=j-i,ty=typ(a,i,x,j,y z8 ty!=sign)Z Yu dv(a,i,x,j,y))Z;I bY=qJ>=n/2?3:qJ>=n/4?2:qJ>=n/8?1:0,fC=x+y<=2?0:x+y<=4?1:x+y<=8?2:3;I j7=fC*4+bY;X qA=iT(a,i,x,j,y)+0.065*(X(mx(893621u+dI+i*23393+j*251u+x*7351u+y*17377u)%9001)-4500.);cY v{(qg short)i,(qg short)j,(ZC)x,(ZC)y,(ZC)j7,qA};Zx H=b1[j7]Zk I(H zm)<c5){H zY v);push_heap(H zq H zx ZL zb v.h>H.front().h){pop_heap(H zq H zx);H.back()=v;push_heap(H zq H zx zn}}}ql:Zw cY>all,ans YN(Zx h:b1){all YF(all Y1 h zq h zx);j9+=I(h zm zn zz.bO=j9;sort(all zq all Y1[](qb cY&a,qb cY&b zN a.h!=b.h)J a.h>b.h zI a.i!=b.i)J a.i<b.i;J a.j<b.j;});I qW[16]zE za gc zd gc<3;gc zD for(qd z:all zN I(ans zm)>=as)J ans zI qW[z.bucket]>=(gc==0?zk 1,as/16):gc==1?zk 2,as/6):as))Z Z2 dup=Y YN(Zx t:ans)zb abs(t.i-z.i)<=2&&abs(t.j-z.j)<=2){dup Zv qp;}zL dup){ans zY z)ze qW[z.bucket]zy J ans;}qk gx{zA p,d;I bad zw qj zw ju zd};qv gx eS(z3 a,cY z,I fO){gx c;I i=z.i,j=z.j,l=z.x,r=z.y;i8 py,dx;
za X3 l ZB)dx|=aG[Xr]zM k=j;k<j+r ZB)py|=ca[Xr]zM X3 l ZB)py.qD(Xr),dx.qD(Xr)zM k=j;k<j+r ZB)py.qD(Xr),dx.qD(Xr);I qX Zn Yr Y2 Xr zI dx Zj)qX++zI py Zj)c.bad+=qX;}zL c.bad)J c;I ad=n z6 h0 zw aH Zn k zr k<=n;k zD aH+=py[Xr]Zp h zd h zc h zN h Y2 ZI ZJ;aH+=I(dx Zj)-I(py Zj zn I a7=abs(2*h0-i-j),qr=abs(2*h-i-j)Zk aH<ad||(aH==ad&&(qr<a7||(qr==a7&&h<h0))))ad=aH,h0=h;}c.qj=ad;c.ju=h0;I ir zw fj=n+1 zM Yr zN py[Xr])ir=k zI dx[Xr])fj zT fj,k zn za Yr Y2 Xr zI py Zj&&(fO?k>fj:k>h0))c.p zY u z8 dx Zj&&(fO?k<ir:k<=h0))c.d zY u zn J c;}qk eG{zA u Xa;I L Xa{},id Ze{},at Ze{},aD Xa Ze Xa{},iZ Xa Ze{}Z2 internal Zv eG(zA a,zA b,zA c):u{qL(a),qL(b),qL(c)}{zO<3;k zD{L Zg=I(u Zg zm);u Zg YF(u Zg zq 0)zM zh L Zg zQ zs u Zg Xy id Xx k;at Zc Z1 iZ Zg Xp iZ Zg Xn+XC zy zO<3;k zD za zh L Zg zW{zs u Zg Za zM p:Xm zN id[p]==k&&at[p]>=i)internal=Y;aD Zg Za[id[p]]zj aD Zg Za[id[p]],at[p]zn}}};qk cG{I iw zw hr zw bad zd ll dS zd};qv cG fQ;qv XV I,X>>fI;qv qf jP(Yd eG&h,X aQ,X&hi,qf iu){fI z1 zL h.internal Yj p=h.L Zl,s=h.L YS,r=h.L YD;qK T=array<X,3>;Zw T>jE(size_t(2)*(s zV*(r zV);qK jc=array<ZC,3>;Zw jc>back(size_t(p zV*(s zV*(r zV)ZG fP ZE(ZW j,I k){J(i*(s zV+j)*(r zV+k;}Z2 gG=Y;zG<=p zW{zL(i&3)Y0>aQ)J gG;zH<=s Zs zO<=r;k++zu ns Xa={i,j,k},t=i+j+k;Zx o=jE[fP(i&1,j,k)];o={gW,gW,gW}ze fQ.dS;
zL t){o={0.,0.,0.};Z;}ll jV=h.iZ Zl Za+h.iZ YS Zd+h.iZ YD Zg Zp v zd v<3;v++zu e=ns Z6 Yu e)Z;zs h.u Z6[e]zI Xo>t||Xk<t)Z;I gH Xa={i,j,k};gH Z6--;Zx aD=h.aD Z6[e]zI aD Zl>gH Zl||aD YS>gH YS||aD YD>gH YD)Z;Zx pv=jE[fP(gH Zl&1,gH YS,gH YD)];X ar=aj*ll(jV-XC)*XE,jb=gW;I arg Zn b zd b<3;b zD{zb pv Zm<gW*.5)Z;X z=pv Zm+jq(h.u Zm[gH Zm],x z8 z>jb){jb=z;arg=b zy zb jb>gW*.5){o Z6=jb-ar;back[fP(i,j,k)]Z6=arg;}}}}Zx ql=jE[fP(p&1,s,r)]zM v zd v<3 ze v zN ql Z6<gW*.5)Z;fI.qE(v,ql Z6)ze fQ.iw;I rem Xa={p,s,r},t=v;ai q=a zM l=n;l>0 Yi l YH back[fP(rem Zl,rem YS,rem YD)]Zi;q.a[l]=h.u Zi[rem Zi--];t=j;}zb rem Zl||rem YS||rem YD)YU q.qO zp X val=(q.g-Q)-gk*q.e-aj*(q.c-cX z8 abs(val-ql Z6)>.035)YU zb q.c>B){++fQ.hr;Z;}zL bC(q))YU zb q Zt>hi+1e-14&&(iu||!equal(q.a z6 q.a YO ZI zV)){hi=q Z3 out=q;gG Zv}}J gG;}qk g0{I cl zw front YD{},dt zd XV X,I>>qA;};qv g0 fc(ZD fi,ZD an){g0 g;X bT Xq qf in Xq za x:fi)in Xx qo Zp eX zd eX<2 ze eX){zA V0=fi,V1=an zI eX){reverse(V0 zq V0 zx);reverse(V1 zq V1 zx zn V0 YF(V0 zq 0);V1 YF(V1 zq 0);I p=I(V0 zm)-1,r=I(V1 zm)ZH I cM Xd fx XD gi Xq za zh p zW cM[V0 Za]Z1 z7<=r Zs cM[V1 Zd]=j ZG cI ZE(ZO t zu k=eX?Yv t:t;J Xo<=k&&k<=Xk;}Zp zh p zW{zs V0 Za zM a:(eX?XB:Xm))zL in ZV)fx Za zj fx Za,cM ZV zn z7<=r Zs{zs V1 Zd zM a:(eX?XB:Xm))zb in ZV)gi Zd zj gi Zd,cM ZV zn
I hQ zd Zw ZC>ok((p zV*(r zV)ZG ix ZE(ZW j){J i*(r zV+j;};ok Zl zr zG<=XY){hQ zj hQ,i+j);I k=i+j+1 zI i<p&&j>=fx XJ&&cI(V0 XJ,k))ok[ix(i z6 j)]zr zb j<r&&i>=gi[j+1]&&cI(V1[j+1],k))ok[ix(i,j zV]zr}g.front[eX]=hQ zI hQ==p+r){g.cl++;Z;}zG<=XY&&i+j>=hQ-4){X w=1./(1+hQ-i-j);I k=i+j+1 Zk j<r zu z=V1[j+1]Yu cI(z,k)||gi[j+1]>i)bT Ys+=4*w zM h=2;h<=4&&j+h<=r;h zD bT[V1[j+h]]+=.44*w/h;}zb i<p&&j<fx XJ zu e=fx XJ;bT[V1[e]]+=4*w zI e>j zV bT[V1[j+1]]+=2*w zM h zr h<=2&&e-h>j;h zD bT[V1[e-h]]+=.5*w/h;}zb j&&i<p&&!cI(V0 XJ,k))bT[V1 Zd]+=w;}}za x:an)zb bT Zc>0){g.qA.qE(bT Zc,x);g.dt++;}sort(g.qA zq g.qA Y1 greater<>());J g;}qk Cnt{I c7 zw aq zw dK zw dh zw aR zw ho zw gf zw hD zw jx zw bad zw f5 zw bK zw x zw y zw i zw j zw f zw eP zd ll dS zd};qv Cnt cnt;qv zA cc;qv qf open(Yd z3 b,I bN,I as,I dI,I f3,X aQ){cnt zE cc z1 X st=zi,G zj 1,a.g);gk=zX G;aj=G*bM ZG c7=bH(YY 1,as,dI,st+.2*(aQ-st));Zy c7=c7 zm;X hi=-1e90 Z2 gG=Y YN(qd z:c7 zN zi>=aQ)qp ze Zy aq ZG c=eS(a,z,0 z8 c.p zm+c.d zm>24)Z;zA M=c.p ZN z.j;i<z.j+z.y zW M zY ZI Za)ZN z.i;i<z.i+z.x zW M zY ZI Za);M YF(M Y1 c.d zq c.d zx);i8 hV YN(qd x:M)hV zU x);zA R zM zh n zW zL hV[ZI Za])R zY ZI Za);g0 g=fc(M,R z8 g.cl==1){++Zy bad;Z;}qf aR=!g.cl;Zy aR+=aR;Zy dK+=!aR;zA F Zk aR){zL bN||g.qA zF)Z ze Zy ho;I qn zT{I(g.qA zm),I(R zm),f3});XV X,I>>da=g.qA;
zb bN==2||bN==3){da z1 za x:R)da.qE(bN==2?-abs(2*ia Zc-z.i-z.j):X(mx(917531u+713327u*x+dI*13u+z.i*19u+z.j*443u)),x);sort(da zq da Y1 greater<>()zn i8 hj Y4<qn;k zD hj zU da Zg.qG)zM zh n zW{zs(bN==4?b:a).Xh zI hj Zc)F zY x zn zA R0 zM x:R)zL hj Zc)R0 zY x);R.swap(R0);}eG hm(M,F,R)Z2 any=Y,c4=Y;zO<2;k zD{aj=G*bM*(k?2.4:1.);ai q;X ad=-1e90;fQ zE qf hK=jP(q,a,hm,aQ,ad,qo);Zy bad+=fQ.bad;Zy jx+=fQ.hr;Zy dS+=fQ.dS;any|=!fI.empty Zo hK){c4=qo Zk ad>hi+1e-14){hi=ad;out=q;gG Zv Zy i=z.i;Zy j=z.j;Zy x=z.x;Zy y=z.y;Zy f=F zm;Zy eP=aR;cc=F ze Zy bK;}}zb zi>=aQ z2}zb aR){Zy gf+=any;Zy hD+=c4;}qz Zy dh+=c4;}Zy f5=Zy c7==Zy aq;J gG;}}qh qf dz(ai&out,z3 fv,z3 qG,X ql,qf dp=qo,I dI=317,I qB=6,I bH=12){qK qe au zI n<5||zi+.001>=ql zf ai a=fv,b=qG,q;ZI Zl=ZI[n+1]=b.a Zl=b.a[n+1]zd zL bC(a)||!bC(b)zf zz zE qB=qQ(qB,0,6);bH=qQ(bH,1,64);zL open(q,YY qB!=0,bH,I(qg(dI)%65521),qB,ql)zf zL dp&&q Zt<=a Zt+1e-14 zf out=q;zC}

#ifndef ESCORT_EXTRA
#define ESCORT_EXTRA 6
#endif
#ifndef CARGO_ARM
#define CARGO_ARM 2
#endif
qe bm{qk ie{I cZ zw cE zw div zw lower zw ih zw iO zw hz zd X eY zw aZ zw hg zd};ie d YD;ai d9,first Z2 ao;I gL,jY=CARGO_ARM;X br;qw combine(I i,X ql,X fE,z3 gC){Zx D=d Xy D.cZ++;ai aL=ad,z;X aU=zi zI ql<aU+.09||!ah)J Zk equal(aL.a z6 aL.a YO gC.a zV)J;D.div zr qf gG=dz(z,aL,gC,zg ql-.07,aU+.044),qo,1+I(i),ESCORT_EXTRA,12);D.hg=zi-aU;zL gG)J;ai dT=z Yu au::bC(dT)||dT.g!=z.g||dT.e!=z.e||dT.c!=z.c)J;D.cE zr D.eY=z Zt-aL Z3 D.lower=z Zt<aL Zt-1e-13 Z2 be=jY==2||(jY==1&&D.eY>1e-13);D.ih=be;d9=aL;ao Zv gL Z1 br=fE;Y5=be?z:aL;ac=qr Z3 Yq zH<=n Zs Xl;}qw fB(){zL ao)J;Zx D=d[gL];D.aZ=ac-d9 Z3 D.iO=D.aZ>1e-13;D.hz=D.aZ<-1e-13 Zk ac<d9 Zt){Y5=d9;ac=ad Z3 Yq zH<=n Zs Xl;}ao=Y;}}

qw fY(X ql zN zi>=ql)J;Y5;Yq iz zp b7::init zp ZQ 4096 zQ cA Xp-log(-log((i+.5)/4096.));cA[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zn bm::first=ad;X qu=zi,dr=iy YA;YB)aN Xg=W Xg[zt XJ];I b9 zw b5 zd ll ff zw jQ zw iY zw jJ zw aK zd X aU=qu Yg(qo){zb(eV&15)==0||aq-aK>=250000){aU=zi;aK=aq;}zb aU>=ql)J;X ZZ/(Y6);qv qf gU=Y Zk bm::ao&&af>=bm::br)bm::fB Zo n>=24&&!bm::d Zl.cZ&&af>=.035){bm::combine(0,ql,.105,al);ZF z2 ZZ/(Y6 Z7 n>=24&&!bm::d YS.cZ&&af>=.24){bm::combine(1,ql,.305,bm::first);ZF z2 ZZ/(Y6 zn

zL gU&&af>.38&&n>=39&&ql-aU>.27){gU Zv ai q Zk ei::gl(q,ad,0,zg ql-.084,aU+.164))&&q Zt>ac+1.e-13){qr=q;qV zp Yq zH zc j)Xl;}ZF)J;ZZ/(Y6);}dm::fX(af z8 dm::bw&&af>=dm::jA){ai current=qr;X a7=ac;h8::gl(ql);dm::final(ql);qr=ac>a7+1e-12?ad:current;Yq YB)aN Xg=W Xg[zt XJ];dm::bw zd ZF)J;ZZ/(Y6 zn eH r{};r.ae=aW(n zV;I jO=(eo&2)?aW(gv):3 Yy jO ze j zu d=aW(n zV ZG w=[](I k){J W[zt Zg][zt[k+1]];}zI w(d)<w(r.ae))r.ae=d;}++eV;I lo=n,hi zd I ce=(eo&2)?jo+aW(io):4+aW(14);cF a2[64];z5 hZ ds;copy_n(z5 iM,2,z5 bx)ZG cL ZE(I e){zs zt[e],y=zt[e+1];I*p=&W Xj;ds.c6(*p,-z5 S*(1+z5 aU)zn;X T=(eo&1)?dr:aa*(iy*(1.-af)+.006*af);ai iA,hq=qr;X hp=qr Zt,hy=ac;X dX=-1e100;I bh zd av::fS ag{};YW h5 wait{},d8{}Z2 bG=Y,dQ=Y,j6=Y,eh=Y,contains=Y Z2 cW=Y,bD=Y Y4<ce ZB){r.beta=(k+1==ce)?0.:i7+fK()*(i6-i7);r.eA=aa*jw*(1.-jH*af)*fK zp r.dU=Yh g*bM;z5 aU=k;r.cR(wait,k+2<ce,k);r.scan Zo k&&bv&&a2[k-1].b==a2[k-1].c&&z5 bx Zl&&aW(100)<dH){qd p=&a2[k-1]Zk bv>1){bz<1>(r,p);bz<-1>(r,p ZL zb Yb 1)bz<1>(r,p);qz bz<-1>(r,p Z7 aW(100)<et&&((Yb 1)?bz<1>(r):bz<-1>(r)))++em zI k)ic::jF(r.ae,r.ap)Zk ag.cE){qK qe av ze ga;X cJ=ag.aJ+zk 0.,r.ap)Z2 back=cJ+dB YA<ag.fO+ic::ik(ag.bu z8 bN==2)back=back&&k<=2 Zk bN==3)back=back&&af>.42 zI back){++gj;ag.reverse(ds);wait=d8;bG=j6;dQ=eh Yi k;cW Zv r.qL=ag.other;r.qs=ag.bu;r.ap=ag.fO;r.qG=-1.e100 ze ag.qj;}
ag.cE=Y;}zb r.ap<-1e10 z2 X qC=qr Z3 I gb=ds.qW;z5 aU=k;d8=wait;j6=bG;eh=dQ;bG|=dQ;cF q=r.qL;a2 Zg=q;q.he zp cL(q.a);cL(q.b);cL(q.d z8 q.b!=q.c)cL(q.c);lo zT lo,q.a);hi zj hi,q.d);q.apply()ze ee ZG cU ZE(I i zu&w=W Xg[zt XJ];ds.dE(w);aN Xg=w;};cU(q.a);cU(q.d);cU(Y7.c z8 q.b!=q.c)cU(Y7.b);qV zp r.ae=r.qs Zk(YW bN&1)&&k+1<ce)dQ=wait.apply(q,r.ae);X val=qr Z3 b7::sample(r.ae,val)Zk val>dX){iA=qr;dX=val;bh=k Z4 bD=cW;contains=bG zI cW)++av::hN;}zb av::bN&&ag.qj<av::f7&&r.ap-r.qG<av::hE YA&&k+1<ce){X aJ=(val-qC)*aj zI aJ<r.qG-av::gw YA){ag.a8=q;ag.other=r.bq;ag.qU=gb;ag.aJ=aJ;ag.bu=r.aE;ag.fO=r.qG-av::iq*r.eA*3.;ag.cE=qo zy zb(ee&63)==0||aq-aK>=250000){aU=zi;aK=aq zI aU>=ql z2}zb eo&4){X db=(val-hp)*aj-zg 0,W[zt[r.ae]][zt[r.ae+1]])Zk(YW bN&4)&&k+1<ce)db+=wait.hx Zo db<-(jl YA+ek*T)&&!ag.cE)qp zy ds.i5 Zo b7::qj)b7::br(b7::qj>=ce)ze b5 Zk bh&&dX>hp+T/aj*hn[Yb 65535]){qr=iA zI dX!=hp){++b9;jQ+=bh;}qz++jJ Zk ac>hy){++ff zI contains)++YW gh zI bD)++av::ep zy qz{++iY;qr=hq;}zb(eo&1)&&b5>=f1){X target=jv*pow(1.-af,f0)+ez;dr=qQ(dr*exp(ed*(target-X(b9)/b5)),.004 YA,jN YA);b9=b5 zd}zb(eo&8)&&qr Zt<ac-24.*T/aj){Y5;lo zd hi=n;}zb hi>lo zN(hi-lo)*12>n)Yq qz bE(lo z6 hi)ZN lo;i<=hi ZT)aN Xg=W Xg[zt XJ];}b7::sync(zn}qe jd{qK qe dm;I cx Xd dR Xd ea Xd first Ze Xd ht[gY*8]ZA cQ Xd dD,aw,eO,i4;bI by XA qk ib{ll qi;U qP;I aV,k;}ak[gY*2];I hb(I t,qb bI&an zu d=t ZH
for(;;zu b=first Zi Yt,cr zd ZQ 8 ZT)cr+=__builtin_popcountll(an.Xh&by Zm.Xh);I qj=t-1-(b-ea Zm)+cr zI qj==ea Zm)J b zI qj<0||qj>=d)J 0;d=qj zy qf bo(X ql,I as,qf az,ll bg){++dD;aY*ao=GA,*qs=GB;aY&aL=ao Zl;aL zE I qA Xd l Xd o Xd p Xd freq Xq z9 cx Za Z1 o Xp az?Xf p:Xf o;p Xp az?Xf o:Xf p;}sort(cx z6 cx YO[&](ZO y){I z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});zG zc zB cnt Za zd aD Za zE qB Za zE by Za zE}U bp zw cp=479811351 ZA dZ=cX;op Zl zd z9 zs cx Xy qA Zc Z1 dR Xp az?Yv Xo:Xk;l Xp az?Yv Xk:Xo;++freq[dR Za];qB[Xs]zU i);by[dR Za]zU i z8!(i&31))aL.aO[i/32]=bp;op Xp(U(p Zc)<<32)+o Zc;dZ+=ll(I(bp))*p Zc;bp+=op Xy cp^=cp<<13;cp^=cp>>7;cp^=cp<<17;bU Xp cp;aL YZ zU i);aL.qP^=bU Xy}z9 zs cx Xy cQ Za zd z7<i ze j YG cx Zd zI dR Za<=XN||(az?ca Xj:aG Xj))cQ Za+=o Zc*p Zf-o Zf*p Zc;}dZ+=cQ Xy Zu&qM=az?XB:Xm Zk qM zF)aL.aP zU i)Y3 qM){I j=qA Zf Yu aD Za.cj(j)){aD Za zU j);gq Zd[cnt Zd++]=i zy freq Za+=freq Xn;ea Xp i-freq Za Yy 8 zR{qB Za.XS|=qB Xn.XS;by Za.XS|=by Xn.XS zy zb dZ>bg zf za t=n;t Yi t)za d zd d zc d)first Zi Yt=ea Zi<=d?t:first[t+1]Yt;Zz);XK+(i<=n?op Za:0 zn I qj=1,sz=8 Yg(sz<8*as)sz*=2;aI Zl.dc=dZ zM zZ zN zP I eD zd ll dj=bg;qY(ht,0,sz*qI(I))ZG gM ZE(){++i4;qH(ak,ak+as,ak+eD,[](qb ib&a,qb ib&b){J a.qi==b.qi?a.qP<b.qP:a.qi<b.qi;});dj=ak[as].qi;eD=as;qY(ht,0,sz*qI(I));
zH<eD ze j Y2 ak Zd.qP&(sz-1)Yg(X4)u=(u zV&(sz-1);X4=j+1 zy zM g zd g<qj ze g){zL(g&63)&&zP Zx z=ao[g];I b=hb(t,z YZ)ze aw;ZQ 8 zQ U qx=z.aP.Xh&qB Zi.Xh&by Zm.Xh Yg(qx zu k=i YQ(qx);qx&=qx-1 ze eO;U a=qC(z,k)ZA aH=ll(I(op Zg))XG-cQ Zg ZA v=aI[g].dc+aH zI v>dj)Z;U qP=z.qP^bU Zg;I u=qP&(sz-1)Yg(X4){Zx a7=ak[X4-1]zI a7.qP==qP){bI x=z YZ,y=ao[a7.aV]YZ;x.hd(k);y.hd(a7.k);zL memcmp(&x,&y,qI x)z2}u=(u zV&(sz-1 zn zL X4){X4=++eD;ak[eD-1]={v,qP,g,k};}Ya v<ak[X4-1].qi)ak[X4-1]={v,qP,g,k}zI eD==as*2)gM(zn}}zL eD zf zb eD>as)gM zp qj=eD Yy eD zR{qd u=ak Zd;I k=u.k;dY Zi Zd=(u.aV<<9)|k;aI Zd.dc=u.qi;Zx y=qs Zd;y=ao[u.aV];y.qP=u.qP;y YZ.hd(k);y.aP.hd(k)zM d zd d<cnt Zg ze d){I v=gq Zg Yt Yu y YZ.aT(aD Z6))y.aP zU v zn za d=(k>>5)Z4 d<=n/32 ze d)y.aO Yt-=op Zg;}swap(ao,qs zn ai q=qr ZN n,h zd i Yi i zu z=dY Za ZJ;q.a[az?Yv i:i]=cx[z&511];h=z>>9;}q.qO Zo q.c!=aI Zl.dc||q.c>bg zf qf bc Ze Z8 Za Yu x||x>n||bc Xi ZU:Xm)zL bc Zf zf bc Zc Zv}qr=q;qV zp zC}qw find(z4 za as:{128,1024,4096})za r zd r<2 ze r){zb ah||zi>=ql)J;bo(ql,as,r,as==128?al.c:B zn}}qe jg{qK qe dm Z2 iH(ZD p,I*qC,I*aZ,X ql,ai&res){qy I Q=11;I n0=p zm,q zw l[Q]Yf a[Q]Xd o[Q]XD bY XD aB XD c8 Ze[Q]zE U bQ[Q],hw zr{qK qe eC zM zh n0 zW{a1 Xp hT Xp bL Za zd zK=i Z4 j<=n0 Zr aG[Yo[p Xn]][Yo[p Xu]])target Za[bL Za++]=j;}
za i=n0;i Yi i)++aK,cH(i)zM zh n0 zW zb a1 Za)hT[a1 Za]=i Zp zh n0 zW zL a1 Za zN q==Q zf zK Z1 j;j=hT Zd YG Yo[p Xu];o[q][l[q]+1]=o[q][l[q]]+Xc o;a[q][l[q]++]=y;}q++zy I first XD dZ Xd qT Ze Y4<n0;k zD{zb k)bY Zg=bY[k-1]+(p Zg!=p[k-1]zV zI k&&bY Zg!=bY[k-1])first[bY Zg]=k;aB[bY Zg]=k;zs Yo[p Zg];dZ Zc zd qT Xx n0 ZH qq(dZ Zc<n0&&!cb[dZ Zc].cj(x))dZ Zc++Yg(qT Zc>=0&&!cb[qT Zc].cj(x))qT Zc--;}zb q<2 Yj m=bY[n0-1],D zw fP[Q][Q];XF{bQ Xp hw zI hw>(~U(0))/(Xs zV zf hw*=Xs Z4 zH<i Zs fP Xe=D,D+=(Xs zV*(XN zV Zp k:p)ZU zd y<Xs;y zD zb ca[Yo Zg][Xh Zf])c8[Yo Zg]Xp y Z4}qb ll fN=ZX 60 Zk ll(D)*(m zV>1300000||m>12||ll(n0 zV*D>4500000 Yj qU[Q],qJ zd XF qU Xp qJ,qJ+=Xs Z4 Xz d((m zV*D),f((m zV*D),ar(m*qJ*q),mu(ar zm)ZA hG Xq qd dk ZE(I b,ZW s,I j){J((b*qJ+qU Za+s)*q+j zn ZG b3 ZE(I k,ZW s,I j,I t YG Xh[s];Zx x=V Zf Z2 fail=c8 Zf Zd>t||zk{s+t,dZ Zf,first[bY Zg]})>zg{s+t+n0-Xs-XN,qT Zf,k});J 4000000000LL*fail+ll(o Za[s]+qC Zg+(q-1)*o Zd Zi)*x.p+ll(aZ Zg)*x.o;}zM b zd b<m;b zD{I v=aB Zm;I gp=aZ Z6-aZ[v+1],go=qC[v+1]-qC Z6;XF{ll x Zn z zr z<=Xs;z zD{Zx u=V[Xh[z-1]];x+=ll(gp)*u.o-ll(go)*u.p Yy q Zr i!=j)ar[dk(b,i,z,j)]=-x zy}I bw=m?20:0 Zp it zd it<=bw;it zD{fill(d zq d Y1 fN);fill(f zq f Y1 fN);fill(mu zq mu Y1 fN)Zp zo<q zW zH<i;j++zu w=XN z6 h=fP Xe;d[h+D*m+Xs*w+XN]=f ZJ zd
za b=m;b Z0 b--)za s=Xs;s Z0 s--)za t=XN;t Z0 t--zu r=h+D*b+s*w+t,k=aB Zm ZA&v=d[r]Zk b<m)v=d[r+D]+ar[XQ]+ar[dk(b,j,t,i)]zI s<Xs)v zT v,d[r+w]+b3(k Yp,t))Zk t<XN)v zT v,d[r+1]+YX Z7 it<bw)za b zd b<m;b zD ZM Xs;s zD za t zd t<=XN;t zD{I r=h+D*b+s*w+t,k=aB Zm,u=XQ,v=dk(b,j,t,i z8 s<Xs)f[r+w]zT f[r+w],f[r]+b3(k Yp,t))Zk t<XN)f[r+1]zT f[r+1],f[r]+YX)ZA z=f[r]+ar Zj+ar Z6;f[r+D]zT f[r+D],z);z+=d[r+D]-d ZJ;mu Zj zT mu Zj,z);mu Z6 zT mu Z6,z Z7 zP}za b=m ZH b Z0 b--zu c5=aB Zm Z4 Xz u(qJ),cw((q zV*(c5 zV,fN),hF(cw);XF ZM Xs;s zD{zH<q Zr j!=i)u[qU Za+s]-=ar[XQ];}I W=c5 Z4 cw Zl=hF[q*W]zd zO<q;k zD ZU zd y<=c5;y++zu a=k*W+y,z=(q-k)*W+y zI cw ZV!=fN)ZM zg l Zg,c5-y);s zD cw[a+W+s]zT cw[a+W+s],cw ZV+u[qU Zg+s]z8 hF Ys!=fN)ZM zg l[q-1-k],c5-y);s zD hF[z-W+s]zT hF[z-W+s],hF Ys+u[qU[q-1-k]+s]zn hG Zm=hG[b+1]+cw[q*W+c5]zI it==bw)Z;XF ZM Xs;s zD{ll h=fN Zp v zd v+s<=c5;v zD zb cw[i*W+v]!=fN&&hF[(i zV*W+c5-s-v]!=fN)h zT h,cw[i*W+v]+hF[(i zV*W+c5-s-v]z8 h==fN)Z ZA hP=h+u[qU Za+s]-cw[q*W+c5]Yy q Zr i!=j)hP+=mu[XQ]Yy q Zr i!=j){I k=XQ ZA z=(hP/q-mu Zg)/(m zV;ar Zg+=z zI abs(ar Zg)>(ZX 45)zf}}}}Xz().swap(f);Xz().swap(d);Xz ji((n0 zV*D)zM zo<q zW zH<i Zs{I w=XN z6 h=fP Xe zM k=n0 ZH k Z0 k--zu b=bY Zg,jz=aB Zm==k&&b<m;
za s=Xs;s Z0 s--)za t=XN;t Z0 t--zu r=h+D*k+s*w+t ZG get ZE(ZO y){J ji[D*(k zV+h+x*w+y]+(jz?ar[dk(b,i,x,j)]+ar[dk(b,j,y,i)]:0LL zn ZA z=get(s,t)Zk k==s+t+n0-Xs-XN)z+=4000000000000LL Zk s<Xs&&cb Zg.cj(Xh[s])&&c8[Xh[s]]Zd<=t)z zT z,get(s z6 t)+b3(k Yp,t))Zk t<XN&&cb Zg.cj(XS Zi)&&c8[XS Zi]Za<=s)z zT z,get(s,t zV+YX);ji[r]=z zy zb zP}qk bW{ll aJ;U key;I qR,aV;};Zw bW>b2={{0,0,0,-1}};I ht zT n0+2,19);zA index(ZS ht);XV ll,I>>b1={{0,0}};I eD zd qq(!b1 zF){pop_heap(b1 zq b1 zx)ZG[f,g]=b1.back zp b1.pop_back Zo b2[g].qR<0)Z;b2[g].qR=~b2[g].qR Yu(++eD&255)&&zP bW qr=b2[g];I x[Q],k zw iE zd XF x Xp Yh key/bQ Za%(Xs zV,k+=x Za,iE+=o Za[x Za]zI k==n0){res=al Yg(k)res.a[p[--k]]=~b2[g].qR,g=b2[g].aV;zC}XF zb x Za<Xs){I y=Xh[x Za]Yu cb Zg.cj(y))Z Z2 ok Zv zH<q Zr x Zd<c8 Zf Zd)ok=Y;zL ok)Z;U key=Yh key+bQ Xy I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Yg(XP&&b2[XP].key!=key)h=(h zV&((ZS ht)-1)ZA gE=Yh aJ+ll(iE+qC Zg)*Xc p+ll(aZ Zg)*Xc o Yu XP zN b2 zm>=200000){J Y;}XP=b2 zm;b2 zY{ZX 60,key,0,0}zn I id=XP;Zx u=b2[id]zI u.qR<0||u.aJ<=gE)Z;u={gE,key,y,g};I z0=k+1==n0?m:bY[k+1],h0=D*(k zV ZA iB=gE*(q-1)+hG[z0]ze x Za Zp z zr z<q;z zD zH<z Zs iB+=ji[h0+fP Ys Zd+x Ys*(XN zV+x Zd]Yi x Za Zk b1 zm>=450000 zf b1.qE(-iB,id);push_heap(b1 zq b1 zx zn}J Y;}ll aw,eO;I iF,e4 Z2 jB(ZD p,X ql zu m=p zm zI m<=1)zC
I qA Xd qC Xd aZ Xd lo Xd hi XA bI all;YI)qA[Yo Za]=i Zp i:p)all zU Yo Za);U qP zw random=37499816439ULL Yy m zR{zs Yo XT,l=Xo,r=Xk;aD Zc zE ZU:Xm)zb YM(y))aD Zc zU y);qz l zj l,qA Zf zV Zp y:XB)zL YM(y))r zT r,qA Zf-1);lo Xx l;hi Xx r zM t zd t<m ze t)zb l<=p Zi&&p Zi<=r)cb Zi zU x)Yz<<13 Yz>>7 Yz<<17;bU Xx random;qP^=random;}I o zw w zd YI)zL YM(Yo Za))w+=V[Yo Za].p ZN 1,t zd i zc zB zs Yo Za Zk YM(x)){qC Zi=o;aZ[t++]=w;}qz o+=XC,w-=XE;}ai q zI iH(p,qC,aZ,ql,q))goto ge;{bI j3 Xq za z:p YG Yo Ys zM h:p){zs Yo ZJ Zk y==x||hi Zc>hi Zf||ca Xj||ca Zf Zc)Z Z2 ok=qo Zp a:Xc suc)zb YM(a)&&!aG Zc ZV&&lo ZV<=hi Zc){ok=Y;qp;}zL ok)Z;I a=Xc o-XC,b=XE-Xc p ZA d=ll(Xc o)*XE-ll(XC)*Xc p zI a<0||b<0 zN d<=0||m>96)Z Zp t zr t<=n&&d>=0 ze t)zb t!=x&&t!=y zu g6=YM(t)?lo Zi:qA Zi,b6=YM(t)?hi Zi:qA Zi Zk b6>zk lo Zc,lo Zf)&&g6<hi Zc)d+=zg 0LL,ll(a)*V Zi.p+ll(b)*V Zi.o zn}zb d>0||(d==0&&x<y))j3 Zf zU x Z7 zP}qk gy{bI an;U h;I bt ZA val;};Zw gy>a,b;Zw qg>trace;qv I ef[ZS 17];I qu XA a.assign(1,gy{all,qP,0,0});trace z1 za t zd t<m ze t){qu Zi=trace zm zI qu Zi>12000000 zf qY(ef,0,qI ef);b z1 zH<(I)a zm zR{zL(++aw&63)&&zP Zx u=XS;bI aP Zp z zd z<8 ze z){U f=u YZ.a Ys&cb Zi.a Ys Yg(f YG z YQ(f);f&=f ZH zL u YZ.aT(aD Zf))aP zU y zn}za z zd z<8 ze z){U f=aP.a Ys Yg(f){
I y=z YQ(f);f&=f-1 zI aP.aT(j3 Zf))Z ze eO ZA qi=u.val+ll(u.bt+qC Zi)*Xc p+ll(aZ Zi)*Xc o;bI an=u YZ;an.hd(y);U h=u.h^bU Zf;I id=h&131071 Yg(ef[id]){Zx v=b[ef[id]-1]zI h==v.h&&!memcmp(&v YZ,&an,qI an)z2 id=(id zV&131071;}zL ef[id]zN b zm==65536 zf b zY{an,h,u.bt+Xc o,ZX 61});ef[id]=b zm;trace zY 0 zn I k=ef[id]-1 zI qi<b Zg.val)b Zg.val=qi,trace[qu Zi+k]=(j<<9)|y zy}zb b zF zf a.swap(b zn q=al Zp i=m-1,k zd i Z0--zB qg h=trace[qu Za+k];q.a XU=h&511;k=h>>9 zy ge:q.qO zp I bc Ze Z8 Za X0 bc Xi ZU:Xm)zL bc Zf zf bc Zc zr}zb q.c<al.c){qr=q;qV(zn zC}qw gl(z4 Zw Zw I>>bk(1);YI)bk Zl zY i)Yg(!bk zF Y0<ql){qd p=qL(bk.back());bk.pop_back zp I m=p zm,a zw b zw ad zd ZQ m ZT zu lo=n,hi zd zK Z1 j<m zR{Zx v=V[Yo XT];lo zT lo,v.l);hi zj hi,v.r)Zk i&&lo<=p Xn)qp zI j+1<m&&hi>=p[j+1])Z;I d zT j+1-i,m-Z5+i z8 d>ad)ad=d,a=i,b=j+1 zy zb ad){bk.qE(p XX a,p XX b);p.erase(p XX a,p XX b);bk zY qL(p)ZL{++iF Yy m zR cb Zd zE e4+=jB(p,ql zn}}}qe jh{I cK zd qf aH(ZO y){J Xk<Xc l||(aG Zc&ca Zf).any(zn qw gl(){zS){cK+=erase_if(XB,[&](I y){J aH(x,y zn);erase_if(Xm,[&](I y){J aH(y,x zn zn}}qe SP{qk bl{I O,P;zA v;};I jG,jK,fw,hv Z2 qC(qb bl&a,qb bl&b){J ll(a.P)*b.O>ll(b.P)*a.O;}Zw Zw I>>cd(ZR an,qf ha){Zw Zw I>>z Yg(an.any()){size_t x=an._Find_first zp an.qD(x);z.qE(1,x);Zx v=z.back zp for(size_t i zd i<v zm zQ
I u=v Za ZG qx=ca Zj|aG Zj;qx=(ha?qx:~qx)&an;an^=qx YN(size_t y=qx._Find_first zp y<N;y=qx._Find_next(y))v zY y);}}J z;}

qf iK(ZD v,Zw bl>&out,z4 I n=v zm zI n>14 Yj aS=ZS n;zA O(aS),P(aS),hU(aS),ka(aS);Xz val(aS);I qx Xq ZQ n ZT)zH<n zR zb ca[v Za][v Zd])qx Za|=ZS j Zp m zr m<aS ze m YH zl m),r=m^(ZS j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;hU[m]=hU[r]|qx Zd;}za fJ=aS ZH fJ;){zb zP I aM Zn m=fJ;m;m=(m-1)&fJ)zL(hU[m]&fJ&~m)){zL aM||ll(P[m])*O[aM]>ll(P[aM])*O[m]||(ll(P[m])*O[aM]==ll(P[aM])*O[m]&&zv(qg)m)<zv(qg)aM)))aM=m;}zL aM zf za m zr m<=aM ze m)zb(m&~aM)==0){ll w=ZX 62;I be=-1 Zp x=m;x;x&=x-1 YH zl x z8 qx Zd&m)Z;I q=m^(ZS j)ZA z=val[q]+ll(V[v Zd].o)*P[q]zI z<w){w=z;be=j zy val[m]=w;ka[m]=be;}bl a{O[aM],P[aM],{}}Zp m=aM;m;YH ka[m]zI j<0 zf a.v zY v Zd);m^=ZS j;}out zY qL(a));fJ^=aM;}++hv;zC}qf bo(ZD er,Zw bl>&out,z4 zb zP++fw zI er zm==1){zs er Zl;out zY{XC,XE,{x}});zC}ZR qx zM x:er)qx zU x)ZG z=cd(qx,qo)Z2 ck=z zm>1;zL ck){z=cd(qx,Y z8 z zm==1)J iK(er,out,ql);sort(z zq z Y1[](ZD a,ZD b){J aG[a.front()][b.front()];})ze jK;}qz++jG YN(Zu&v:z){Zw bl>p Yu bo(v,p,ql)zf for(Zx j:p){out zY qL(j))Yg(!ck&&out zm>=2&&qC(Ym back(),out[out zm-2])){bl b=qL(Ym back());Ym pop_back zp Zx a=Ym back zp a.O+=b.O;a.P+=b.P;a.v YF(a.v Y1 b.v zq b.v zx);}}}zb ck)stable_sort(out zq out Y1 qC);zC}

I eu zw ew zw dF zw ev zd X fu zd qf dG(ai&q,z4++eu;X t0=zi;I qA Xd cnt Xd rem Xq ai t{}Zp zh n;i++YG q.Xh zI y<1||y>n zf qA Zf Z1}XZ x zD{cnt Xx I(Xm zm)ze rem[Xk];}za t0 zr t0<=n;t0 zD{zb(t0&31)==1&&zP I L=t0,b zd qq(L<n&&(b+=rem[L])<L-t0 zV++L;I be zd z7<=n Zr cnt Zd==0&&Xv l<=t0&&t0<=Xv r&&Xv r<=L&&(!be||qA Zd<qA[be]))be=j;zL be zf t.a[t0]=be;cnt[be]=ZH--rem[V[be].r]Y3 V[be].suc)--cnt Zf;}I at Xq YI YG t.Xh zI at Zf||i<Xc l||i>Xc r zf za v:Xc aO)zL at Z6 zf at Zf Z1}t.qO()ze ew;fu+=zi-t0;ev+=equal(t.a z6 t.a YO q.a zV zI t.c>B zf++dF;q=t;zC}

qf jD(ai&q,z4 zA z(n);iota(z zq z Y1 1);Zw bl>eT;zL bo(z,eT,ql)Yj p zw at Xq for(Zu&b:eT)za x:b.v){at Xx++p;q.a[p]=x;}zb p!=n zf zS zN at Zc<Xo||at Zc>Xk)J dG(q,ql)Y3 XB)zb at Zc>=at Zf zf}q.qO zp zC}qw dJ(zN n<20)J;ai z zI jD(z,zi+.028)&&z.c<=B){qr=z;qV(zn}}

I main(){read zp al.c=ZX 62;construct(0. z8 n>1){ZQ 65536 ZT)hn Xp log((i+.5)/65536.);ZQ 8&&(!ah||i<2)ZT)construct(fK()*.25 z8!ah)SP::dJ zp zL ah){dL::fZ zp construct(0.,qo);zL ah){qr=al;gQ(bS*.8 zn zL ah)h4::aC(bS*.81 z8!ah)jg::gl(bS*.26);zL ah)jd::find(bS*.68 zn qr=al;Yq zL ah)eI(zi,bS,qo)Zk ah Y0+.002<bS){jh::gl zp Y5;Yq iD(Q+n*85000.);X fr=.09;fg zp X aU=zi;eI(aU,aU+(bS-aU)*fr,Y);fY(bS);bm::fB(zn}Zx res=ah?ad:al;

YI)printf("%d%c",res.Xh," \n"[i==n]zn
