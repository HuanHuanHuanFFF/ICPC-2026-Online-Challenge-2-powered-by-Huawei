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
#define Zl ;za
#define Zm *(pp[b]-pp[a])-zY po[b]-po[a]
#define Zn [b]
#define Zo [0]
#define Zp +1,
#define Zq =read zn
#define Zr Z ak&a,
#define Zs bitset<N>
#define Zt =[&]
#define Zu .clear zn
#define Zv zE<=n/8 zL za k zo k<256 zf k zu i=j*8+zk k
#define Zw zD=0 zc
#define Zx ;zD=
#define Zy ;ll
#define Zz zg za
#define ZA out.
#define ZB -1;
#define ZC zF!
#define ZD zw zb
#define ZE za s zg s<=
#define ZF zC q;i++
#define ZG <-zV S/2
#define ZH .qh()
#define ZI [h]
#define ZJ 1<<
#define ZK +1.e-13
#define ZL qc&
#define ZM qa<
#define ZN =qo;
#define ZO zm qy
#define ZP zY po
#define ZQ a.a
#define ZR 1LL<<
#define ZS .emplace_back
#define ZT +1;
#define ZU i-1
#define ZV >=0;
#define ZW zm zb
#define ZX z2 zd j
#define ZY j-1
#define ZZ dS()&
#define Z0 [z]
#define Z1 I x,I y
#define Z2 D>0?
#define Z3 ={},
#define Z4 ;qc
#define Z5 make_unique<array<array<io,2>,N
#define Z6 ;qi
#define Z7 ;qe
#define Z8 zf k
#define Z9 za y zg y
#define Ya u.b=u.
#define Yb ql.
#define Yc az zO az,
#define Yd af.a
#define Ye [a]
#define Yf ;zE<
#define Yg ,i,s,j
#define Yh (bb-qn)/(qm-qn);
#define Yi qy zb
#define Yj [d]
#define Yk I i,I
#define Yl (I i)
#define Ym zi I
#define Yn bb=zj zF bb>=qm
#define Yo ;random^=random
#define Yp *aa
#define Yq a8<X>(ac,ac+t,ac+u);qy za u
#define Yr =i;
#define Ys <=qm zf
#define Yt qF zn
#define Yu p[a+1]
#define Yv n+1-
#define Yw bK>0?
#define Yx all.ca
#define Yy Z zQ&
#define Yz *p=zr
#define YA *64+qq
#define YB template<qe reverse>qf qs
#define YC beta*max(-250000,zh 0,qI)
#define YD +=100.*(exp(ae)-exp(a3))/
#define YE qv I
#define YF qf I
#define YG bR::
#define YH ;j++
#define YI .an
#define YJ &&zj
#define YK zu y=
#define YL zg zZ
#define YM zb zj
#define YN ql=
#define YO q.qA=v-bz
#define YP long long
#define YQ k-1
#define YR f.qM.
#define YS em*jitter
#line 16 "DeltaDock-pass1.cpp"
#define F return
#define I int
#define J double
#define X false
#define Y continue
#define Z const
#define qa vector
#define qb namespace
#define qc auto
#define qd push_back
#define qe bool
#define qf inline
#define qg count
#define qh value
#define qi while
#define qj struct
#define qk break
#define ql cur
#define qm end
#define qn start
#define qo true
#define qp next
#define qq __builtin_ctzll
#define qr feasible
#define qs void
#define qt size
#define qu begin
#define qv constexpr
#define qw unsigned
#define qx mask
#define qy else
#define qz include
#define qA rank
#define qB before
#define qC nth_element
#define qD release
#define qE sizeof
#define qF reset
#define qG assess
#define qH prev
#define qI weak
#define qJ hash
#define qK retain
#define qL second
#define qM move
#define qN span
#define qO last
#define qP memcpy
#define qQ right
#define qR used
#define qS high
#define qT left
#define qU using
#define qV base
#define qW clamp
#define qX memset
#define qY sample
#define za for(I
#define zb if(
#define zc ;i<=n;++i)
#define zd <=n;++
#define ze ;++i)
#define zf ;++
#define zg =0;
#define zh min(
#define zi )F X;
#define zj cpu()
#define zk __builtin_ctz(
#define zl =max(
#define zm );}
#define zn ();
#define zo =1;
#define zp I x=
#define zq .qt()
#define zr ql.a
#define zs __builtin_popcount(
#define zt ;}}
#define zu ){I
#define zv .qu(),
#define zw ));
#define zx F qo;
#define zy .000002*
#define zz .set(
#define zA J qm){
#define zB =0,
#define zC za i zg i<
#define zD za i
#define zE za j zg j
#define zF ;zb
#define zG za j
#define zH zb!
#define zI =1 zc
#define zJ za t zo t zd t){
#define zK ){zb
#define zL zf j)
#define zM zj>=qm zi
#define zN za x zo x zd x
#define zO =zh
#define zP .qm(),
#define zQ qa<I>
#define zR .empty()
#define zS )qk;
#define zT ={};
#define zU za k zg k
#define zV ab::
#define zW +1)
#define zX za y:
#define zY ll(
#define zZ zD zI
#define z1 zD zo i
#define z2 zG zo j
#line 16 "DeltaDock-short.cpp"
qU qb std;qU ll=YP;YE N=508;J br=4.52;qf J zj{F clock()*(1./CLOCKS_PER_SEC zm qb hl{char eG[ZJ 16];zp 0,y zg YF qp(zK x>=y){x zg y=(I)fread(eG,1,qE eG,stdin)ZC y)F 0;}F eG[x++];}ll read(qe f=X zu c=qp zn qi(c<=32&&c)c=qp zn ll a zg qi(c>='0'&&c<='9'){a=a*10+c-'0';c=qp(ZW f zu k=1000;a*=k zF c=='.'){c=qp zn qi(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp(zm}}F a zt uint64_t dz=14536031621304249141ULL;qf uint32_t dS(){dz^=dz<<7;dz^=dz>>9;F(uint32_t)dz;}YF aH(I n){F I((uint64_t(dS())*n)>>32 zm qf J fl(){F(dS()+.5)*0x1p-32;}qj aN{I g,e;};qf aN operator+(aN a,aN b){F{a.g+b.g,a.e+b.e};}qf aN operator-(aN a,aN b){F{a.g-b.g,a.e-b.e};}qj et{I l,r,o,p;zQ aS,suc;};I n,m Zy B,dA;J bJ;et V Ze;I Q;aN E Ze Ze;I bV Ze,nt;Zs b2 Ze,aJ Ze;I dl Ze;qj ak{I a Ze zT ll c zg I g zB e zg qs qG(){c=dA;g=Q;e zg ll o YL{zp a Za;c+=o*Zb p;o+=Zb o;aN s=E[a[ZU]]Zc;g+=s.g;e+=s.e zt J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bJ-zy e zt ql,ag,af;J ae=-1e60 Z7 qr=X;qs read(){qU hl::read;n Zq ll L Zq B Zq bJ=1./B;zZ{Q+=read(1);et&h=V Za;h.o Zq h.p Zq dA+=L*h.p+read()*h.o;}zZ ZX)E Za Zd.g=read(1);zZ ZX)E Za Zd.e=read(1);m Zq z1<=m ze{I u=read(),v Zq V Zk.suc.qd(v);V[v].aS.qd(u zm I cnt Ze;zZ{V Za.l Zq V Za.r Zq zH(cnt Za=(I)V Za.aS zq))bV[nt++]Yr}zC n ze{zp bV Za;Zb l zl Zb l,1+(I)b2 Zc.qg(zw zX Zb suc){V Zf.l zl V Zf.l,Zb l zW;b2 Zf|=b2 Zc;b2 Zf Zc=qo ZC--cnt Zf)bV[nt++]=y zt
zD=n ZB i ZV--i){zp bV Za;Zb r zO Zb r,n-(I)aJ Zc.qg(zw zX Zb aS){V Zf.r zO V Zf.r,Zb r-1);aJ Zf|=aJ Zc;aJ Zf Zc ZN}++dl[Zb r]zt qs qK(){zb Yb c<af.c)af=ql zF Yb c<=B){J v=Yb qh Zj v>ae){qr ZN ag=ql;ae=v zt}qb TwinDebt{static YE K=10;ak qY[K];I qR zB aW zB hN zB hM zB cx zB eU zB ev zg J g2=0. Z7 hD(Z ak&x){I at Ze zT zZ{I y=x.a Za zF y<=0||y>n||at Zf||V Zf.l>i||V Zf.r<i zi za v:V Zf.aS)zH at[v]zi at Zf Yr}zx}qe mix(Zr Z ak&b,ak&w){I cF Ze Z3 open zB qn zo ll aO zB bO zB aF zB bF zB c=a.c;w=a Z4 tick Zt(I y,I delta zK cF Zf)--open;cF Zf+=delta zF cF Zf)++open;};zZ{zp ZQ Za,y=b.a Za;tick(x,1);tick(y,-1);aF+=aO*Zb p;bF+=bO*V Zf.p;aO+=Zb o;bO+=V Zf.o;zH open zK bF<aF){copy(b.a+qn,b.a+i Zp w.a+qn);c+=bF-aF;}aO=bO=aF=bF zg qn=i ZT}}zb open||c>=zh a.c,b.c)zi w.qG zn F c==w.c&&hD(w);}qs observe(){zb qr||n<20||g2>.018||zj>br-.008)F;J t=zj zf aW;ak am=ql;am.qG Zj am.c>B&&hD(am)){zC qR ze zb equal(am.a Zp am.a+n Zp qY Za.a zW){g2+=zj-t;F;}ak aH=af Z7 cU=X;zC qR ze{ak w zf hN Zi mix(am,qY Za,w)){++hM zF w.c<af.c){af=w zf cx;}zb w.c<=B){++eU ZC cU||w ZH>aH ZH){aH=w;cU=qo zt}}zb cU){++ev;YN aH;qK(ZW qR<K)qY[qR++]=am;qy{I cq zg z1<K ze zb qY[cq].c<qY Za.c)cq=i Zi am.c<qY[cq].c)qY[cq]=am;}}g2+=zj-t;}}

qb dB{qj hc{I u,dR Zy eP;};qj Cut{ZM hc>dD[N+2];I eV[N+2],cq[N+2],q[N+2];static YE S zB T=N;qs de(Z1,ll az){dD Zc.qd({y,I(dD Zf zq),az});dD Zf.qd({x,I(dD Zc zq)-1,0}zm qe bfs(){qX(eV,0,qE eV);eV Zo zo q Zo zg I h zB t zo qi(h<t){zp q[h++];for(ZL a:dD Zc)zb a.eP>0&&!eV[a.u])eV[a.u]=eV Zc Zp q[t++]=a.u;}F eV[T];}ll push(I x,ll az){zb x==T)F az Zl&k=cq Zc;k<(I)dD Zc zq Z8){hc&a=dD Zc Zg zF a.eP>0&&eV[a.u]==eV Zc zW{ll z=push(a.u,zh az,a.eP ZD z>0){a.eP-=z;dD[a.u][a.dR].eP+=z;F z zt}eV Zc zg F 0;}qs fc(){qi(bfs()){qX(cq,0,qE cq)Z6(push(S,ZR 60)>0){}}}};Cut ga;I cZ Ze,cS;J pr Ze;qs ff(Yy s){ll O zB P=0 zf cS Zl x:s)O+=Zb o,P+=Zb p,cZ Zc=cS,ga.dD Zc.clear Zj s zq>1){ga.dD Zo Zu ga.dD Ze Zu za x:s){ll z=Zb p*O-Zb o*P Zi z>0)ga.de(0,x,z);Yi z<0)ga.de(x,N,-z);zX Zb aS)zb cZ Zf==cS)ga.de(x,y,ZR 58 zm ga.fc zn zQ a,b Zl x:s)(ga.eV Zc?a:b).qd(x);zH a zR&&!b zR){ff(a);ff(b);F zt J f=5.*P/(O+5.*P)Zl x:s)pr Zc=f;}qs fB(){zQ all(n);iota(all zv all zP 1);ff(all zm}qe i0(I l,I r,zA I k=r-l+1 zF k<2||k>20 Ym id Ze Z3 pr[21]Z3 ok[21]zT I a[21];zC k ze{zp zr[l+i];a Za=x;id Zc=ZJ i;}zC k ze{zp a Za;zX Zb aS)pr Za|=id Zf Yf k zL zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZJ i;}Z I L=ZJ k;qv ll f8=ZR 61;static ll f[ZJ 20];static I fN[ZJ 20];static qw char cp[ZJ 20];fill(f Zp f+L,f8);f Zo zg fN Zo Zz s zg s<L-1 zf s)zb f[s]!=f8 zK(s&8191)==0 YJ>qm Ym v=ok[zs s)]&~s Z6(v zu j=zk v);v&=v-1 zF pr Zd&~s)Y;
I t=s|(ZJ j);et&h=V[a Zd]Zy g=f[s]+zY fN[s])*h.p zF g<f Zh){f Zh=g;fN Zh=fN[s]+h.o;cp Zh=j zt}zb f[L-1]==f8 Ym z=L-1 Zx r;i>=l;--i zu j=cp Z0;z^=ZJ j;zr Za=a Zd;}zx}qs gg(J qm zu gS zB l zo z1<=n YJ<qm ze{gS zl gS,V[zr Za].r)Zi gS==i){i0(l,i,qm);l=i+1 zt Yb qG zn qK(zm qb bf{qU Bits=Zs;qU U=uint64_t;qj Lot{U free[8]{},aG zg I qp Ze,qH Ze,qS zB aX zB qA zg qs open(){qp Zo zo zJ qp Zh=t ZT qH Zh=t ZB I q=t>>6;free[q]|=U(1)<<(t&63);aG|=U(1)<<q;}qH[n+1]=n;}qs put(I x){I q=x>>6;U ax=free[q]&(~U(0)<<(x&63 zw zH ax){U qx=aG&(~U(0)<<(q+1 zw zH qx){qS=n ZT F;}q=qq(qx);ax=free[q];}I j=q YA(ax);free[q]^=ax&-ax ZC free[q])aG^=U(1)<<q;qS zl qS,j)zF j<=aX){--qA zF j==aX)aX=qH Zd;}qp[qH Zd]=qp Zd;qH[qp Zd]=qH Zd;}I qn(I d zK d<=0)F 1 Z6(qA<d)++qA,aX=qp[aX]Z6(qA>d)--qA,aX=qH[aX];F aX+1 zt;Bits bC(Z I*ed,I k zK k<1||k>n)F{};I l=1,r=Yv k;Bits hR,aS,dt;zC k ze{zp ed Za zF hR Zc||aS Zc)F{};l zl l,Zb l-i);r zO r,Zb r-i)zF l>r)F{};hR zz x);aS|=b2 Zc;dt|=aJ Zc;}aS&=~hR;dt&=~hR zF(aS&dt).any())F{};I bm Ze{},link Ze{};zZ zH hR Za zK aS Za)l zl l,V Za.l zW zF dt Za)r zO r,V Za.r-k);I d=aS Za?1:V Za.r;link Za=bm Yj;bm Yj Yr}zb l>r)F{};Lot p;p.open zn I m zB delta Ze{}Zl b zo b zd b){zG=bm Zn;j;j=link Zd){p.put(dt Zd?n+1:V Zd.l)zf m;}I h=b-k+1 ZC m||p.qS<h)Y;
#line 121 "DeltaDock-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zg t<=r zf t){v+=delta Zh ZC v&&t>=l)ans zz t zm F ans zt qb hh{YE K=20;qU U=qw;I qT Ze,qQ Ze,cP Ze Ze,c1 Ze[K],c3 Ze[K],ay Ze,cW Ze Zy au,eC,iB;I width Z7 fX(zA zZ{zH(i&31)YJ>qm zi qc bC=bf::bC(&i,1)zF bC.none()Ym a=1,b=n Z6(!bC Ye)++a Z6(!bC Zn)--b;qT Za=a;qQ Za=b;}fill(dl,dl+n Zp 0);zZ{V Za.l=qT Za;V Za.r=qQ Za zf dl[qQ Za];}zx}ll dX[K][2][1024];qf ll at(I s,I c,I j){F cP[c1[s][c]][c1[s]Zd];}qe bh(zA width zg I id Ze Z3 qV Ze Z3 qR zg fill(ay,ay+n Zp 0);fill(cW,cW+n Zp 0);zJ zN)zb Zb l==t zu h=zk~U(qR ZD h==K){width=K ZT F X;}width zl width,h zW;id Zc=h;qR|=ZJ h;zG=t;j<=Zb r zL c1 Zd ZI=x;cW[Zb r]|=ZJ h;}ay Zh=qR;qR^=cW Zh;}YM>qm||!width zi ll lower=dA;zZ z2<i zL{I u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;I ag=(aJ Za Zd||V Za.r<=V Zd.l)?u:(aJ Zd Za||V Zd.r<=V Za.l)?v:zh u,v);lower+=ag;cP Za Zd zl 0,u-ag);cP Zd Za zl 0,v-ag ZW lower>B zi Z I qt=ZJ width,ax=width/2,lo=ZJ ax,hi=qt>>ax;I cu[K+1]Z3 bi zB fE zg zQ key(qt)Yf qt zL key Zd=cu[zs j)]++;zJ fE+=zs cW Zh);qV Zh=bi;bi+=cu[t-fE];}YM>qm zi qv ll f8=ZR 61;ZM qw char>dJ(bi);ZM ll>al[]={ZM ll>(qt,f8),ZM ll>(qt,f8)};zQ aG[2];al Zo Zo=lower;aG Zo.qd(0);zJ YM>qm Ym a=(t-1)&1,b=1-a;aG Zn Zu ll constant[K]Zl h zg h<width zf h)zb ay Zh>>h&1){zp c1 Zh ZI,q zg zX Zb aS)zb V Zf.r>=t)q|=ZJ id Zf;c3 Zh ZI=q Zy z zg ZX)zb V Zd.r>=t)z+=cP Zc Zd;constant ZI=z;z2<lo zL dX ZI Zo Zd=dX ZI Zo[j&(ZY)]+at(t,h,zk j zw
z2<hi zL dX ZI[1]Zd=dX ZI[1][j&(ZY)]+at(t,h,ax+zk j)zm za s:aG Ye){zH(++au&8191)YJ>qm zi ll qh=al Ye[s];al Ye[s]=f8;I ah=ay Zh&~s,cN=ah&cW Zh zF cN zK cN&(cN-1))Y;ah=cN;}qi(ah){I h=zk ah);ah&=ah-1 zF c3 Zh ZI&~s)Y;I qp=(s|(ZJ h))&~cW Zh zf eC Zy v=qh+constant ZI-dX ZI Zo[s&(lo-1)]-dX ZI[1][s>>ax]zF v>B){++iB;Y;}zb v>=al Zn[qp])Y Zi al Zn[qp]==f8)aG Zn.qd(qp);al Zn[qp]=v;dJ[qV Zh+key[qp]]=h zt zb aG Zn zR zi}ak q=ql;I s zg zD=n;i;--i zu h=dJ[qV Za+key[s]];q.a Za=c1 Za ZI;s=(s|cW Za)^(ZJ h zm q.qG Zj s||q.c!=al[n&1]Zo||q.c>B Ym qA Ze zT zZ{zp q.a Za ZC x||x>n||qA Zc||Zb l>i||Zb r<i zi zX Zb aS)zH qA Zf zi qA Zc Yr}YN q;qK zn zx}qs aB(zA zH fX(qm))F;YN af;gg(qm)ZC qr)bh(qm zm}J a6 Ze;qs construct(J cw,qe iso=X zu cnt Ze,rem Ze zT J im Ze Zy O Ze,P Ze Zx n ZB i ZV--i){zp bV Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aS.qt zn ZL s=Zb suc Zi s zq>1)sort(s zv s zP[&](Yk j){F O Za*P Zd<O Zd*P Za;});zX s)zb V Zf.aS zq==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a6 Zc=im Zc=5.*P Zc/(O Zc+5.*P Zc)+cw*(fl()-.5)zF iso)im Zc=dB::pr Zc+cw*(fl()-.5);rem Zc=dl Zc;}za t zo t zd t zu av=t,q zg qi(av<n&&(q+=rem[av])<av-t zW++av;J key=-1.e80;I x zg ZX)zH cnt Zd&&V Zd.l<=t&&V Zd.r<=av&&im Zd>key){x=j;key=im Zd;}
#line 162 "DeltaDock-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();if(!feasible)TwinDebt::observe();}
I ix Ze,po Ze,pp Ze,bw Ze,a7 Ze;I sl Ze,sr Ze;aN cK Ze;I gh Ze;YF le(I x){I v=bw Zc zF v)F v;v=Zb l;zX Zb aS)v zl v,ix Zf zW;F bw Zc=v;}YF ri(I x){I v=a7 Zc zF v)F v;v=Zb r;zX Zb suc)v zO v,ix Zf-1);F a7 Zc=v;}qf qs bA(I l,I r,qe qF=X zu*a=zr Zx l;i<=r ze{zp a Za;et&h=V Zc;ix Zc Yr po Za=po[ZU]+h.o;pp Za=pp[ZU]+h.p;sl Za=i-h.l;sr Za=h.r-i;cK[ZU]=E[a[ZU]]Zc;zH qF){za u:h.aS)a7 Zk Zz u:h.suc)bw Zk zg}}cK[r]=E[a[r]][a[r+1]];}qs qF(){qX(bw,0,qE bw);qX(a7,0,qE a7);bA(1,n,qo zm qf qe shift(I b,I c,I d){zH d)zx I*z=d>0?sr:sl;I h=abs(d);zG=b ZT j<=c zL zb z Zd<h zi zx}qf qe jc(I a,I b,I d){zb b==a zW F ri(zr Zn)>=d Zx b;i>a;--i zK sr Za<d-b zi zG:V[zr Za].suc)zb ix Zd>b&&ix Zd<=d zi}zx}qf qe dR(I a,I c,I d){zb c+1==d)F le(zr Yj)<=a+1 Zx c ZT i<=d ze{zb sl Za<c-a zi zG:V[zr Za].aS)zb ix Zd>a&&ix Zd<=c zi}zx}qj cB{I a,b,c,d Zy dc;aN dx;qf qe ok()Z{zb b==c zK b-a<=d-c)F jc(a,b,d)&&shift(c,d,a-b);F dR(a,c,d)&&shift(a,b,d-c zm F jc(a,b,d)&&dR(a,c,d)&&shift(b,c,d-c-(b-a)zm qf qs gF(zu Yz zF b==c){dx=E[p Ye][p[b+1]]+E[p Zn][p[d+1]]+E[p Yj][Yu]-cK Ye-cK Zn-cK Yj;dc=ZP Yj-po Zn)Zm)*(pp Yj-pp Zn ZO{dx=E[p Ye][p[c+1]]+E[p Yj][p[b+1]]+E[p[c]][Yu]+E[p Zn][p[d+1]]-cK Ye-cK Zn-cK[c]-cK Yj;dc=ZP Yj-po Zn)Zm)*(pp Yj-pp Zn)+ZP Yj-po[c])*(pp[c]-pp Zn)-ZP[c]-po Zn)*(pp Yj-pp[c]zm}qf qs apply(zu Yz;zp b-a,y=c-b,z=d-c;
zH y zK x<=z){qP(gh,p+a Zp x*4);memmove(p+a Zp p+b Zp z*4);qP(p+a+z Zp gh,x*4 ZO{qP(gh,p+b Zp z*4);memmove(p+a+z Zp p+a Zp x*4);qP(p+a Zp gh,z*4 zm}Yi x==z){z1<=x ze swap(p[a+i],p[c+i]ZO{qP(gh,p+a Zp x*4);qP(gh+x,p+c Zp z*4);memmove(p+a+z Zp p+b Zp y*4);qP(p+a Zp gh+x,z*4);qP(p+c+z-x Zp gh,x*4 zm Yb g+=dx.g;Yb e+=dx.e;Yb c+=dc zF y&&x==z){I u=po Zn,v=pp Zn;bA(a Zp b);u=po Zn-u;v=pp Zn-v Zl k=b ZT k<=c Z8){po Zg+=u;pp Zg+=v;}bA(c Zp d);}qy bA(a Zp d zm};J aa zo I fY Ze,g6 Ze Ze;qs hK(J aq){J s zB s2 zg I qg YL{qc h Zt(I j){F E Za Zd.g-aq*zy E Za Zd.e;};I t zg ZX)zb i!=j&&!b2 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r zW{zb aJ Za Zd&&(aJ Za&b2 Zd).any())Y;g6 Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qg;}sort(g6 Za,g6 Za+t,[&](Z1){F h(x)>h(y zm);fY Za=t;}zb qg)aa zl 50.,sqrt(max(0.,s2/qg-(s/qg)*(s/qg)))zm YF cV(I h zu t=ZZ 7 Zi t<2)F h zF t<5)F zh h,12)zF t==5)F zh h,4);F 1+aH(h zm YF length(){F 1+zk(ZZ 0x3fff)|0x4000 zm qf qe fV(cB&u,I fH){I i=1+aH(n),x=zr Za zF fH<4){qe iC=ZZ 1;I h=iC?ri(x)-i:i-le(x)zF h<1 Ym j=1+aH(cV(h ZD iC){u.a=i ZB Ya c Yr u.d=i+j;}qy{u.a=i-j ZB Ya c=i ZB u.d Yr}zb fH>=2&&j>1){zb iC)u.c=u.d ZB qy Ya a+1 zt Yi fH<8 zK i==n Ym j=i+1+aH(cV(n-i zw u.a=i ZB u.d=j Zi fH<6 zK ZZ 1)u.c=u.b zO i+length()-1,ZY);qy Ya c zl i,j-length()ZO{I l=length(),r=(ZZ 1)?l:length Zj l+r>j-i+1 zi Ya a+l;u.c=u.d-r zt qy{I k=fY Zc ZC k Ym v=g6 Zc[aH(zh k,8+aH(48)))];I j=ix[v]zF i+1==j zi
I t=length Zj i+1<j zK ZZ 1){u.a Yr Ya c=j ZB u.d zO n,j+t-1 ZO{u.a zl 0,i-t);Ya c Yr u.d=ZY zt qy{u.a=j ZB u.d Yr Ya c=(ZZ 1)?zh ZU,j+t-1):max(j,i-t zm}zx}ll ic zB eU zB fu zg J gK[65536];qs ew(J qn,J bq,qe al){zH(bq>qn))F;J dL=al?2.5e8:aa*.65;J fi=al?4e4:aa*.038 Zl hu zg zf hu){J f=(zj-qn)/(bq-qn)ZC(f<1.)zS J T=dL*pow(fi/dL,f);zU<4096 Z8){cB v zf ic ZC fV(v,aH(al?8:12))||!v.ok())Y zf eU;v.gF zn zH al&&Yb c+v.dc>B)Y;J cF=al?-J(v.dc):v.dx.g-max(Yb g,1000)*(zy v.dx.e+v.dc*bJ)Zi cF<0&&cF<T*gK[ZZ 65535])Y;v.apply()zf fu;qK Zj al&&qr)F zt}alignas(64)I W Ze Ze,aL Ze;J aq;qb hn{I lo Ze,hi Ze,k0 Ze,delta Ze Ze Zy y0 Ze Ze;qs load(){za x zo x<=n;x++zu a zB b zg ll z zg z1<=n;i++)zb i!=x zu c=V Za.o*Zb p,d=Zb o*V Za.p Zi b2 Zc Za||V Za.r<=Zb l){++a;}qy zH aJ Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zm}k0 Zc=a;lo Zc zl a,Zb l-1);hi Zc zO a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Ye=z Zl t zg t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zt ll iz(Z1){I a zl lo Zc,lo Zf-1),b zO hi Zc,hi Zf-1)zF a>b)F ZR 55 Z6(a<b zu t=(a+b)/2 Zi delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZT qy b=t;}I d=aJ Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);F max<ll>(d,y0 Zc Ye+y0 Zf[a+1]-d zm}I wk Ze Ze;qs hG(){aq zl Yb g,1);I u Ze Z3 v Ze zT static qe good Ze Ze;zN)za t zg t<fY Zc zf t)good Zc[g6 Zc Zh]=qo Zl x zg x zd x)Z9 zd y)W Zc Zf=E Zc Zf.g-lround(zy aq*E Zc Zf.e);hn::load zn
za x zo x<=n;x++)zE<fY Zc YH YK g6 Zc Zd;wk Zc Zf=lround(zh aa*.47,hn::iz(x,y)*(aq*bJ*.22)zw W Zc Zf-=wk Zc Zf;}za it zg it<3 zf it){zN zu a Ze,t Zz y zo y zd y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zi t zu h zO 3,(t-1)/5);qC(a,a+h,a+t,greater<I>(zw u Zc=a ZI zt za y zo y zd y zu a Ze,t zg zN)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zi t zu h zO 3,(t-1)/5);qC(a,a+h,a+t,greater<I>(zw v Zf=a ZI zt}u Zo=-accumulate(v Zp v+n Zp 0)/n;v Zo=-accumulate(u Zp u+n Zp 0)/n Zl x zg x zd x)Z9 zd y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cw[8192];qf J jitter(){uint32_t u=dS(),j=u&4095 zF j==4095)j=4096+((u>>12)&4095);F cw Zd;}YP eH,dW,imps,aA;I dU[11]Ze,fJ=760,fh=97,iH zo

qs eT(){za h zg h<=10 zf h)zN)dU ZI Zc=h==10?n:zh n,2+I(fJ*(.22+h*.17)/x)zm I dE=1,fv=645,aE zB ey=5;J ez=.16,gv=.395 Zy ex zB eA zB eB zg qj Arm{I floor Ze,qp Ze,g5 Ze,ok Ze;}fw,gw;qb bR{I dr=7,qN=99,capacity=3;J bL=.85,cM=.10,dp=0.,a9=.95 Zy eL,e8,iL,iA,fQ;qj hj{I qg zB x[3],y[3];I cq(I j=0)Z{F j>=qg?-1:ix[x Zd];}I dk(I j=0)Z{F j>=qg?0:max(0,-W[x Zd][y Zd]zm J gQ()Z{qc v Zt Yl{F qW(dk(i)-cM Yp,0.,a9 Yp zm;F bL*v(0 zm qe apply(Z cB&q,I&p zu*a=zr;I r[7],m zB qH=ZB qc key Zt(I j){F aL[a Zd];};zC qg ze{I z=ix[x Za]zF a[z+1]==y Za){++iL;r[m++]=z zF qH<0)qH=z;}qy++iA;}qe ba=qH>=0&&key(qH)+dp Yp<zh 0,key(p ZD ba){++e8;p=qH;}r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zF q.b!=q.c)r[m++]=q.a+q.d-q.c;qg zg zC m ze{I z=r Za,v=key(z)zF z==p||v>=-cM Yp)Y;I j=qg zF j==capacity&&aL[x[ZY]]<=v)Y Zi j==capacity)--j;qy++qg Z6(j&&aL[x[ZY]]>v){x Zd=x[ZY];y Zd=y[ZY];--j;}x Zd=a Z0;y Zd=a[z+1]zf eL;}F ba zt;}qb ab{YE S=ZJ 23;I bb,hW[2]={51,51},bs[2];J gY[2]={.30,.08};YF code(I x){F(S/2-x)>>23;}YF i7 Yl{F i!=bb;}YF hJ(I&a,I&b,I&c,I&d,I m zu r=code(m),ay=i7(r)ZC bs[ay])F-1 Zi m==a)a+=r*S;Yi m==b)b+=r*S;Yi m==c)c+=r*S;qy d+=r*S;F ay;}qj hg{I*where,qB;};qj hd{hg a[512];I qR zg qs cZ(I&x,I d){a[qR++]={&x,x};x+=d;}qs ih(I b=0){qi(qR>b){qc[p,v]=a[--qR];*p=v zt qs dt(I&x zK x<-S/2 zu r=code(x),k=i7(r);cZ(x,r*S);cZ(bs Zg,-1 zm}};}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
qj eu{I f[3],g[3],gN;J bv=0.,bu=0.,dN,az Z7 as;qs cO(Z YG hj&wait,qe i4,I k=0){
gN=wait.qg;zC 3 ze{f Za=wait.cq(i);g Za zO 250000,wait.dk(i)zm as=(YG dr&2)&&(YG qN<0?gN||k<-1-YG qN:k<YG qN);bu=i4?YG bL:0.;dN=YG cM Yp;az=YG a9 Yp;bv=beta*max(g Zo+bu*qW(g[1]-dN,0.,az),bu*az)+.01;}qf J de(I a,I b,I c,I d,Z1,I z,I t=0 zu qH[2]Z3 s zg zC gN&&s<2 ze{I h=f Za zF h!=a&&h!=b&&h!=c&&h!=d)qH[s++]=g Za;}I j zO x,y),k zO z,t),l zl j,k),m zO max(x,y),max(z,t zw I je=qW(-zh j,k),0,250000),i4=qW(-zh l,m),0,250000);I p zl{i4,zh qH Zo,je),qH[1]});F beta*(max(0,qH Zo-je)+bu*qW(p-dN,0.,az)zm I ac;J beta,em,dI;J ao,qL;cB qM,bj;I qp,aD;qf qs gb(J h,I a,I b,I c,I d,I nx){zb h>ao){qL=ao;bj=qM;aD=qp;ao=h;qM.a=a;qM.b=b;qM.c=c;qM.d=d;qp=nx;}qy{qL=h;bj.a=a;bj.b=b;bj.c=c;bj.d=d;aD=nx zt YB a8(I a,I b,I d){++aA;I Yz;zp W[p Ye][p[b+1]],y=W[p Zn][p[d+1]],z=W[p Yj][Yu];I qI zO x,zh y,z)),aC=-1 zF qI ZG){I i5 zg aC=zV hJ(x,y,z,i5,qI);qI zO x,zh y,z ZD aC<0||qI ZG)F;}ll dc=ZP Yj-po Zn)Zm)*(pp Yj-pp Zn)zF Yb c+dc>B)F;J h=x+y+z-aL[p Ye]-aL[p Zn]-aL[p Yj]-YC)-dI*dc+YS Zj aC>=0)h-=zV gY[aC]Yp zF as&&h>qL-bv)h+=de(a,b,b,d,x,y,z)Zi h>qL)gb(h,a,b,b,d,qI==x?a:qI==y?d:a+d-b zm YB eK(Yk j){++aA;I Yz;zp W[p[ZU]][p Zd],y=W[p Zd][p[i+1]];I z=W[p[ZY]][p Za],t=W[p Za][p[j+1]];I qI zO zh x,y),zh z,t)),aC=-1 zF qI ZG){aC=zV hJ(x,y,z,t,qI);qI zO zh x,y),zh z,t ZD aC<0||qI ZG)F;}
ll dc=ZP Zd-po Za)*(pp Za-pp[ZU])-ZP Za-po[ZU])*(pp Zd-pp Za)+ZP Zd-po[ZY])*(pp[ZY]-pp Za)-ZP[ZY]-po Za)*(pp Zd-pp[ZY])zF Yb c+dc>B)F;J h=x+y+z+t-aL[p[ZU]]-aL[p Za]-aL[p[ZY]]-aL[p Zd]-YC)-dI*dc+YS Zj aC>=0)h-=zV gY[aC]Yp zF as&&h>qL-bv)h+=de(ZU,i,ZY,j,x,y,z,t)Zi h>qL)gb(h,ZU,i,ZY,j,qI==x?ZU:qI==y?i:qI==z?ZY:j zm template<I bK>YF f7(Arm&f,Z I*av,I ia){Z zp Yw ac:n-ac,qO=n-x;I Yz;I hY Ze,eE Ze,cz Ze,in Ze;I gi=n,gH=n,g5=n Zl t zo t<=qO zf t zu i=x+t,j=Yw i:Yv i;I a=Yw i:n-i,b=ac;I iZ=Yw W[p Zn][Yu]:W[p Ye][p[b+1]];I bm=Yw W[p Ye][p[b+1]]:W[p Zn][Yu];f.ok Zh=iZ-(aL[p Ye]/2)>=ia;in Zh=bm-(aL[p Ye]/2)>=ia;I qT=Yw sl Zd:sr Zd,qQ=Yw sr Zd:sl Zd;hY Zh=gi zO gi,qQ);f.floor Zh=gH zO gH,qT);I z=qT;zX(Yw V[p Zd].aS:V[p Zd].suc)){I s=(Yw ix Zf:Yv ix Zf)-x zF s>0)z zO z,s-1);Yi bK<0)g5 zO g5,-s zm eE Zh=z Zi bK<0)f.g5 Zh zO g5,gH zm I bV zB bE=qO Zp qp=qO Zp qg zg I b9 Ze Zl t=qO;t>=1;--t){f.qp Zh=qp zF f.ok Zh)qp=t;b9 Zh=bE zF in Zh)bE=t;}f.qp Zo=qp Zl t=qO ZB t>=1;--t){zb eE[t+1]<t)cz[bV++]=t ZT qi(bV&&eE[cz[bV-1]]>=t)--bV;I qm zO t+zh hY Zh,av Zh),bV?cz[bV-1]-1:qO);qg+=qm-t zF f.ok Zh){zb bK>0)za u=t ZT u Ys u)Yq=t ZT u Ys u)a8<qo>(ac-u,ac-t,ac ZO{zb bK>0)za u=b9 Zh;u<=qm;u=b9 Zk)Yq=b9 Zh;u<=qm;u=b9 Zk)a8<qo>(ac-u,ac-t,ac zm}F qg;}qf qs eO(Z I*av zu ia=I(-aa*(ez+fl()*(gv-ez)zw
++ex Zy qB=aA;I qg=f7<1>(fw,av,ia);qg+=f7<-1>(gw,av,ia);I az=n-ac Zl t zo t<=ac zf t){Yc gw.g5 Zh)Z6(az&&fw.floor[az]<t)--az ZC az zS I qm zO av Zh,az);qg+=qm zF gw.ok Zh){za u zo u Ys u)a8<X>(ac-t,ac,ac+u ZO za u=fw.qp Zo;u<=qm;u=fw.qp Zk)a8<X>(ac-t,ac,ac+u zm aE=(aE*15+qg)/16;eA+=aA-qB;eB+=qg;}qs scan(){qL=ao=-1e100;Z I*av=dU[aH(1000)<iH?10:aH(10)];Z zp ac;I Yz zF aH(100)<fh){zD zl 1,x);i<=zh x Zp n)ze{I l=le(p Za),r=ri(p Za);zG=l;j<=r zL{zb j<ZU zK ri(p Zd)<i)Y;eK<qo>(j,i ZW j>i+1 zK le(p Zd)>i)Y;eK<X>(i,j zm}}}zb dE==2||(dE&&aE>=fv&&aH(100)>=ey)){eO(av);F;}ll cp=aA;I az=n Zl b=x ZT b<n zf b){Yc sr Zn)ZC az zS I qm zO b+zh az,av[b-x]),n)Zi le(p[b+1])>x zW Y;a8<X>(x,b,b zW Zl d=b+2;d Ys d zK sl Yj<b-x zS qe bad=X;zG:V[p Yj].aS)zb ix Zd>x&&ix Zd<=b){bad ZN qk;}zb bad zS a8<X>(x,b,d zm}az=n Zl b=x ZB b>0;--b){Yc sl[b+1])ZC az zS I beg zl b-zh az,av[x-b]),0)zF ri(p Zn)<x)Y;a8<qo>(b-1,b,x)Zl a=b-2;a>=beg;--a zK sr[a+1]<x-b zS qe bad=X;zG:V[Yu].suc)zb ix Zd>b&&ix Zd<=x){bad ZN qk;}zb bad zS a8<qo>(a,b,x zm}az=n Zl a=x ZB a ZV--a){Yc sr[a+1]);zG:V[Yu].suc)zb ix Zd>x)Yc ix Zd-x-1)ZC az zS I qm zO n,x+zh az,av[x-a]zw za d=x ZT d Ys d zK sl Yj<x-a zS a8<X>(a,x,d zm}aE=(15*aE+I(aA-cp))/16 zt;
#pragma GCC pop_options
I ck=36,ef=9,c8=6 Zy d8 zB d7 zB di zg I bo=3,dy=100 Zy hZ,hX,gT,rok;template<I D>qe bt(eu&f,Z cB*aB=nullptr){Z zp Z2 f.ac:n-f.ac;I Yz Z4 ay=[]Yl{F Z2 i:Yv i;}Z4 node Zt Yl{F p[ay(i)];};
qc aq Zt(Yk j){F Z2 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Z4 rm=[]Yl{F Z2 sr Za:sl[Yv i];}Z4 lm=[]Yl{F Z2 sl Za:sr[Yv i];};qj he{I a,c,v,w;J key;};he dn[10];I qg zg qc bV Zt(I a,I c){zH rm(a zW)F Zi Z2 le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=aq(a,c),w=aq(c,a)zF aB zu qI zO v,w)Zi qI>=-zV S/2||zV code(qI)!=zV bb||!zV bs Zo)F;qI==v?v+=zV bb*zV S:w+=zV bb*zV S zF zh v,w)ZG)F;dn[qg++]={a,c,v,w,0.};F;}zb zh v,w)ZG)F;J key=v+w-aq(a,a)-aq(c,c)-f.beta*zh 0,zh v,w))*.83+f.YS Zj qg==c8&&key<=dn[qg-1].key)F;I dK=qg<c8?qg++:qg ZB qi(dK&&dn[dK-1].key<key){dn[dK]=dn[dK-1];--dK;}dn[dK]={a,c,v,w,key};}zF aB){++hZ;I h[]={aB->a,aB->a+aB->d-aB->b,aB->d}Yf 3 zL za k=j ZT k<3 Z8){I a=Z2 h Zd:n-h Zg,c=Z2 h Zg:n-h Zd zF(bo==3||x==a||x==c)&&c>=a+2&&c<n)bV(a,c zm}Yi x<n){za c=x+2;c<n zf c)bV(x,c)Zl a zg a<x-1 zf a)bV(a,x zm I ml Ze,mr Ze Z7 fn=X Zl u zg u<qg zf u){++d7 Z4[a,c,v,w,ignore]=dn Zk;I iP=c-a,g0=a,hi=c Zl d=c ZT d<=zh n,c+ck)zf d){zb lm(d)<iP zS qe bad=X zF d>c zW zX(Z2 V[node(d)].aS:V[node(d)].suc)){I t=ay(ix Zf)zF t>a&&t<=c){bad ZN qk zt zb bad zS hi=d;}zb hi==c)Y;ml[c]=mr[c]=n Zx c ZB i>a;--i){ml Za zO ml[i+1],lm(i+1 zw mr Za zO mr[i+1],rm(i zW zm I dm=n;I ox=Z2 po[c]-po Ye:po[n-a]-po[n-c];I px=Z2 pp[c]-pp Ye:pp[n-a]-pp[n-c]Zl b=a ZT b<=zh c-1,a+ck)zf b){dm zO dm,rm(b zw zH dm zS zX(Z2 V[node(b)].suc:V[node(b)].aS)zu t=ay(ix Zf)zF t<=c)g0 zl g0,t ZW g0>b)Y;
I qm zO{hi,b+dm,b+iP+mr Zn})Zl d zl c Zp b+iP-ml Zn);d Ys d zK b==a+1&&d==c zW Y;++di;gT+=aB!=nullptr;I oy=Z2 po Yj-po Zn:po[n-b]-po[n-d];I py=Z2 pp Yj-pp Zn:pp[n-b]-pp[n-d]Zy dc=D*(zY px)*oy-zY ox)*py)zF Yb c+dc>B)Y;I m=aq(b,d),t=aq(d,b);I qI zO zh v,w),zh m,t ZD qI ZG)Y;J z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dI*dc-f.beta*max(-250000,zh qI,0))+f.YS Zj aB){++rok;z-=zV gY Zo Yp;}zb f.as&&z>f.ao-f.bv)z+=Z2 f.de(a,b,c,d,v,w,m,t):f.de(n-d,n-c,n-b,n-a,v,w,m,t)zF z>f.ao){f.bj=f.qM;f.aD=f.qp;f.qL=f.ao;f.ao=z;fn=qo Zi D>0){YR a=a;YR b=b;YR c=c;YR d=d;}qy{YR a=n-d;YR b=n-c;YR c=n-b;YR d=n-a;}I where=qI==v?a:qI==w?a+d-b:qI==m?d:a+d-c;f.qp=Z2 where:n-where zt}}zb aB&&fn)++hX;F fn;}qb bW{J out Ze,in Ze,err zg ll fS zB ek zg qj iq{I x,y,w;J qh;};iq eY[128];I qg zB hB=2100,qO zg I e7 Ze Ze,i8 zo J g9=.039,aW=.1,dk=.25,ge=.03;qs init(){Zw qP(e7 Za,W Za,qE W Za zm qs qY(I k,J qh){zp zr Zg,y=zr[k+1];eY[qg++]={x,y,e7 Zc Zf,qh};}qs cH(qe en){J bk=eY[qg-1].qh Zx qg ZB i ZV--i){qc[x,y,w,qh]=eY Za zF i+1<qg||!en){J gap=(bk-qh)*aq;J cX=(-w+out Zc+in Zf)zF cX>aW Yp){J e=qW(gap-cX,-aa,aa)zf fS;err+=abs(e);out Zc=qW((1.-g9*ge)*out Zc+g9*e,-dk Yp,dk Yp);in Zf=qW((1.-g9*ge)*in Zf+g9*e,-dk Yp,dk Yp zm}bk zl bk,qh zm qg zg}qs sync(zK dW-qO<hB)F zf ek;qO=dW;I x Ze,y Ze;Zw x Za=I(out Za),y Za=I(in Za);Zw zE zd j)W Za Zd=e7 Za Zd-x Za-y Zd;I Yz;Zw aL[p Za]=W[p Za][p[i+1]]zt qb dd{
YE gn=4096,hk=gn*4,gr=8192;qU U=uint64_t;qj bG{U a[8]{};qs set Yl{a[i>>6]|=U(1)<<(i&63 zm qs gE Yl{a[i>>6]&=~(U(1)<<(i&63)zm qe ca Yl Z{F(a[i>>6]>>(i&63))&1;}qe aQ(Z bG&b)Z{U v zg zE<8 zL v|=a Zd&b.a Zd;F v!=0 zt;qj aT{bG an,aM;U aS[16],qJ;I d,bm,gu Z7 df;};qj es{ll dc;J val;float qA;I qH,hE,k,qp;};aT GA[gn],GB[gn];es cc[hk],aG[gn];I cv Ze[gn],ay[gr],bg,aZ;bG be Ze,qD Ze,iE Ze,b3 Ze;I fU Ze Ze,cnt Ze;U bP Ze,op Ze,table[64][256];J w Ze Ze,hs Ze,cL,gA,gI=-1.25,eR=-.22,gamma=-.11,hV=-.016 Z7 dR;I bp=7,fe zg J a2 zB fG=89;J qR=0.,iN=.862;I cn=640,cd=120,av=12,e6 zo YF rk(I x){F dR&&x?Yv x:x;}ll gZ zB gJ zB h2 zB fW zB d9 zB g1 zg J cQ,bl;ak am;I g3 Ze,gd Ze,hT Ze,fT Ze Z7 da=X;J cg=.285,shift=0.,gy Ze;qs aD(){shift=0.;zJ zp am.a[rk(t)],k=rk(ix Zc);g3 Zh=k;gd Zg=t;hT Zg=g3[t-1];fT[g3[t-1]]=k;}fT[g3[n]]zg Zw{J v zl cL,w Za[fT Za]);gy Za=v;shift+=cg*(v-hs Za zm}qf J dj(I k,Z bG&r){zp fT Zg;J a=k==n||r.ca(k zW?hs Zg:cL;J b=!x||r.ca(x)?gy Zg:cL;F a+cg*(b-a zm YF f5(Z aT&z,I t,I k){F z.gu+z YI.ca(g3 Zh)-(gd Zg<=t zm qs cO(zu Yz;aT&bB=GA Zo;bB zT bB.df ZN bB.bm zg aG Zo={0,0.,0.f,0,0,0,-1};aZ zo J q=zy max(Yb g,1);gA zl Yb g,1)*bJ;cL=0.;U x=1399123439;Zw{qD Za zT iE Za zT be Za zT b3 Za zT cnt Za zg I u=p[rk(i)];op Za=dR?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bP Za=x;zE zd j){I v=p[rk(j)];I r=dR?E[v]Zk.e:E Zk[v].e;w Za Zd=(dR?W[v]Zk:W Zk[v])+lround(zy aq*r)-q*r;
zb w Za Zd>=aa*gI||j==i zW b3 Za zz j zm hs Za=w Za[i==n?0:i+1];cL+=hs Za;}cL=cL/(n zW+eR Yp;aD zn zZ{I u=p[rk(i)];Z et&h=V Zk;iE[dR?Yv h.l:h.r]zz i);qD[max(dR?Yv h.r:h.l,i-cd)]zz i);Z ZL c3=dR?h.suc:h.aS Zi c3 zR)bB.aM zz i)Zl v:c3){I j=rk(ix[v])ZC be Za.ca(j)){be Za zz j);fU Zd[cnt Zd++]=i zt bB YI zz i);bB.qJ^=bP Za;}aG Zo.val=shift-dj(0,bB YI)Zl t=2;t zd t)za q zg q<8 zf q)qD Zh.a[q]|=qD[t-1].a[q];U bi zg ZX){zH(j&31))bB.aS[j/32]=bi;bi+=op Zd;}Zv);table Zd Zg=table Zd[k&(YQ)]+(i<=n?op Za:0 zm}qf U qB(Z aT&g,I k zu i=k>>5,b=i*4;qw r=qw(g YI.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);F g.aS Za+table Zn[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb gq{J cg=.41,az=1.25;float bk Ze Ze;qs init(){zZ{zp zr[rk(i)],r=dR?Yv Zb l:Zb r Zy ag Zz t=n;t>=i;--t zK t<r&&!be[t+1].ca(i)){ag+=zY I(op Za))*I(op[t+1]>>32)-zY I(op Za>>32))*I(op[t+1]);ag zl ag,0LL ZO ag zg bk Zh Za=float(cg*zh az Yp,gA*ag)zm}}qf J fg(Z aT&g,I t,I first){zb first>t)F 0.;J q=0. Zx first>>6;i<=(t>>6)ze{U ax=g YI.a Za zF i==t>>6)ax&=~U(0)>>(63-(t&63 zw qi(ax){q+=bk Zh[64*i+qq(ax)];ax&=ax-1 zt F q zt qf float ie(){zb bg<=cn)F-1e30f;qC(cc,cc+cn,cc+bg,[](Z es&a,Z es&b){F a.qA>b.qA;});bg=cn;F cc[cn].qA;}qe optimize(zA J a3=ae;cO zn gq::init zn aT*as=GA,*qp=GB;zJ zb zM bg zg float db=-1e30f Zl g zg g<aZ zf g){zH(g&255)&&zM aT&z=as[g]zf h2;I f zB aj zg zC 8 ze{
U ax=z YI.a Za ZC f&&ax)f=i YA(ax);U d=ax&iE Zh.a Za zF d){zb aj||(d&(d-1))){aj=ZB qk;}aj=i YA(d zm}zb aj<0)Y Zi t-f>cd zK aj&&aj!=f)Y;aj=f;}J iF=gq::fg(z,t,f);I d=z.d+z YI.ca(t)Z4 de Zt(I k){++gZ;I nd=d-(k<=t),bd=f5(z,t,k)zF zh nd,bd)>av)F;U a=qB(z,k)Zy cF=zY I(op Zg))*I(a>>32)-zY I(a))*I(op Zg>>32);J val=-1e100;I iX=-1 Zl h=z.bm;h ZV h=aG ZI.qp){++gJ;J r=aG ZI.val+w[aG ZI.k]Zg zF r>val)val=r,iX=h;}val-=gA*cF zF z YI.ca(YQ))val+=(1.-cg)*(cL-hs[YQ]);I b=hT Zg zF z YI.ca(b))val+=cg*(cL-gy Zn)zF t==n)val+=w Zg Zo-dj(k,z YI);J jb=da?nd+cg*(bd-nd):J(zh nd,bd zw float a6=val+iF-(k<=t?gq::bk Zh Zg:0.f)+aa*jb*(gamma+hV*jb)Zi e6&&((k==t&&z.df)||(k==g3 Zh&&!z.gu)))a6=1e30f zF a6<db)F;cc[bg++]={aG[iX].dc+cF,val,a6,iX,g,k,nd}zF bg==hk)db=ie(zm zF aj){zb z.aM.ca(aj)&&qD Zh.ca(aj))de(aj ZO{zC 8 ze{U ax=z.aM.a Za&qD Zh.a Za ZC ax)Y zF gI>-9.){U iy Zz h=z.bm;h ZV h=aG ZI.qp)iy|=b3[aG ZI.k].a Za zF i==f/64)iy|=U(1)<<(f&63);ax&=iy;}qi(ax zu k=i YA(ax);ax&=ax ZB de(k zm}}}zH bg zi ie zn fW+=bg Zi t==n zS qX(ay,0,qE ay);aZ Zz h zg h<bg zf h){qc u=cc ZI;I k=u.k;cv Zh ZI=(u.qH<<9)+k;Z aT&z=as[u.hE];bG r=z YI;r.gE(k);U qJ=z.qJ^bP Zg;I dK=qJ&(gr-1)Z6(ay[dK]){ZL a3=qp[ay[dK]-1]Zi a3.qJ==qJ&&!memcmp(&a3 YI,&r,qE r)zS dK=(dK zW&(gr-1 zm zH ay[dK]){aT&y=qp[aZ];ay[dK]=++aZ;y=z;y.qJ=qJ;y YI=r;y.gu=f5(z,t,k);y.d=u.qp;y.bm=ZB y.df=!y.d;y.aM.gE(k);zC cnt Zg ze{I v=fU Zg Za ZC r.aQ(be[v]))y.aM zz v zm zD=(k>>5)ZT i<=n/32 ze y.aS Za-=op Zg;}
aT&y=qp[ay[dK]-1];u.qp=y.bm;y.bm=h;u.val-=dj(k,r);aG ZI=u;}swap(as,qp zm++d9;cQ=-1e90;I at=ZB zC bg ze zb cc Za.val>cQ&&Yb c+cc Za.dc<=B)cQ=cc Za.val,at=i zF at<0 zi ak cA=ql;cA.a[rk(n)]=zr[rk(cc[at].k)]Zx n-1,h=cc[at].qH;i;--i zu z=cv Za ZI;cA.a[rk(i)]=zr[rk(z&511)];h=z>>9;}cA.qG Zj cA ZH>ae+1e-14){++g1;ag=cA;ae=cA.qh zn bl YD(Q+100000*(n-1)zm zx}qe ce=X;qs fx(J ai){zH ce&&ai>=.25){am=ag;ce=qo zt qs final(zA J qu=zj Zi qu+.004>=qm)F;YN ag;Yt a2=0. ZC ce)am=ql;zZ{zp zr Za;a2+=zh i-le(x),120)+zh ri(x)-i,120 zm a2*=.5/n zF a2>fG)F;J bq=qu+(qm-qu)*(a2>53?.55:.92);J gG=sqrt(480./n)*qW(sqrt((bq-qu)/.49),.25,1.1);I qV=qW(I(cn*gG),64,1800),dq zg J ee=0.;zC bp ze{J a=zj,qT=bq-a Zi qT<.004||dq>=3 zS dR=(i+fe)&1;YN ag;Yt da=i>=3;cn=qV zF i>=2){cn=qW(I(qV*(.72+fl()*.93)),64,2048);cd=43+aH(137);gI=-.95-.55*fl zn gamma=-.038-.14*fl zn eR=-.095-.215*fl zn hV=-.004-.018*fl(ZW ee>0 zK qT<ee*74 zS cn zO cn,I(zh 3000.,qT*.82/ee))zm J cZ=ae ZC optimize(bq)zS J dV=(zj-a)/cn;ee=ee?.4*ee+.6*dV:dV zF ae>cZ+1e-14)dq zg qy++dq;}qR+=zj-qu zt qb hp{J qh Ze,g4;J hv(I t){F qW(.83*qh Zh,-.65 Yp,.65 Yp zm qs iR(I t,J qp){J y zl 0.,qp)-max(0,-W[zr Zh][zr[t+1]]);J a=qW(y,-2. Yp,2. Yp);g4+=.0017*(a-g4);qh Zh+=.116*(a-g4-qh Zh zm}qb ar{I dr=1,fI=5;J dp=.09,hC=.35,f0=.14,gV=.69 Zy fL,fR,fn,eb;qj fs{cB a4,other;I bn,qV,qg;J aC,gu Z7 cj;qs reverse(zV hd&dh){dh.ih(qV);I a=a4.a,b=a4.b,c=a4.c,d=a4.d;
cB m{a,a+d-c,a+d-b,d,0,{}};m.gF zn m.apply zn zD:{a,b,c,d})aL[zr Za]=W[zr Za][zr[i+1]];--bW::qg zt;}I ea=7;J hF=.275,iK=.067,ij=.94;J iJ=.47,i1=.59,el=.024,iA=.32;J fC=1.,iU=.50,ii=1.012,d6=2.3,dV=.8;I iD=9,hz=43,fD=40,fZ=3;qb eo{YE K=4;I aU Ze,aW Ze,aI,g7 Ze,target Ze Ze,bI Ze;I q,cs[K]Ze,qt[K]Z7 cC Yl{zU<bI Za Z8 zu j=target Za Zg zF aW Zd==aI)Y;zH aU Zd){aU Zd Yr F qo zt zU<bI Za Z8 zu j=target Za Zg zF aW Zd==aI)Y;aW Zd=aI zF cC(aU Zd)){aU Zd Yr F qo zt F X;}qe f3(qe){zZ{aU Za=g7 Za=bI Za zg zG=i ZT j zd j){zp zr Za,y=zr Zd zF aJ Zc Zf||Zb r<=V Zf.l)target Za[bI Za++]=j zt zD=n;i;--i){++aI;cC(i zm q YL zb aU Za)g7[aU Za]Yr qy++q Zi q>K||q<2 zi q YL zH aU Za){qt[q]zg zG Yr j;j=g7 Zd)cs[q][++qt[q]]=zr Zd zf q;}F qo zt qb hm{qU fq=qw char;qv J eX=-1e90;YE az=80000000;I d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;I f4[4][4]Ze,qn[4]Ze,cH[4]Ze,beg Ze,L Ze,H Ze;I i9 Ze Ze,bV Ze Ze,aI Ze Ze,e9 Ze,qT[4][4]Ze,qQ[4][4]Ze;qj i6{I r zB m zB c zg unique_ptr<J[]>eG;unique_ptr<I[]>d5;unique_ptr<fq[]>trace;qs reserve(I a,I b,I t){zb r<a)eG.qF(),eG.qF(new J[r=a])zF m<b)d5.qF(),d5.qF(new I[m=b])Zi c<t)trace.qF(),trace.qF(new fq[c=t]zm}dF;J a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;I hb,au,h1,qR;qf J ep(Yk k,I y){F co*(zY O Za[d Za]-O Za Zg)*V Zf.p-zY P Za[d Za]-P Za Zg)*V Zf.o zm qs h3(I dQ zu id[]={0,1,2,3};zC eo::q ze zE<i zL zb eo::qt[id Za]>eo::qt[id Zd])swap(id Za,id Zd);
zC 4 ze{d Za=i<eo::q?eo::qt[id Za]:0 Zl u zo u<=d Za zf u){I y=x Za Zk=eo::cs[id Za]Zk;ch Zf Yr r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zt zC 4 ze{za u zo u<=d Za zf u YK x Za Zk;lo Za Zk zl V Zf.l,lo Za[u-1]zW Yf 4 zL f4 Za Zd Zk=f4 Za Zd[u-1]Zl p:V Zf.aS)f4 Za[ch[p]]Zk zl f4 Za[ch[p]]Zk,r[p]zm hi Za[d Za]=n Zl u=d Za;u;--u)hi Za[u-1]zO V[x Za Zk].r,hi Za Zk)ZB}I m YL{I y=zr Za;e9 Zf=i zF ch Zf)beg[++m]Yr}beg[m+1]=n ZT z2<4 zf j zu k Zz u zg u<=d Zd zf u){zb u>dQ)lo Zd Zk zl lo Zd Zk,e9[x Zd[u-dQ]])zF u+dQ<d Zd)hi Zd Zk zO hi Zd Zk,e9[x Zd[u+dQ+1]]-1)Z6(k<d Zo&&f4 Zo Zd[k+1]<=u)++k;qn Zd Zk=f4 Zd Zo Zk;cH Zd Zk=k zt z1<4 ze z2<4 zL zb i!=j zu a zB b Zz u zg u<=d Za zf u){qi(a<=d Zd&&(hi Zd Ye<lo Za Zk||a<f4 Za Zd Zk))++a Z6(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&f4 Zd Za[b+1]<=u)++b;qT Za Zd Zk=a;qQ Za Zd Zk=b zt I l zB h zg zD zg i<=m ze{qi(h<d Zo&&lo Zo[h+1]-h-1<=i)++h Z6(l<d Zo&&hi Zo[l]-l<i)++l;L Za zl l,beg[max(0,i-dQ)]-i);H Za zO h,beg[zh m,i+dQ)+1]-1-i zm J g zl 1,Yb g);co=g*bJ Z4 al Zt(I u,I v){F E Zk[v].g-zy g*E Zk[v].e;}Zl v zo v zd v){J qV=al(x[ch[v]][r[v]-1],v)Zl u zg u zd u)w Zk[v]=al(u,v)-qV;}za u zg u zd u)zU<=d Zo Z8){a Zk Zg=w[x Zo Zg]Zk;b Zk Zg=w Zk[x Zo Zg];z Zk Zg=ep(0,k,u zm}qU D2[[gnu::vector_size(16)]]=J;qU I2[[gnu::vector_size(16)]]=YP;qf D2 load(Z J*p){D2 v;qP(&v,p,16);F v;}qf I2 fP(Z ll*p){I2 v;qP(&v,p,16);F v;}qf qs store(qs*p,Z ZL v){qP(p,&v,16 zm qf D2 mx(D2 x,D2 y){F x>y?x:y;}
J bh(I dQ,ak&out,zA au=h1=qR=hb zg zH eo::f3(X)||eo::q>4){hb=2;F eX;}h3(dQ);I K=d Zo Zp A=d[1]Zp B=d[2]Zp C=d[3]Zp sz=B*C*K;dF.reserve(4*sz,A*B*C,zh az,A*sz zw J*eG=dF.eG.get zn I*d5=dF.d5.get zn fq*trace=dF.trace.get zn qX(aI,-1,qE aI);I v[4]Z3 c7[]={0,0,C,1}Zl&u=v[1];u<A zf u)za v2=qT[1][2]Zk;v2<=qQ[1][2]Zk zf v2){v[2]=v2 Zl v3 zl qT[1][3]Zk,qT[2][3][v2]),e zO qQ[1][3]Zk,qQ[2][3][v2]);v3<=e zf v3){zH(h1++&1023)YJ>=qm){hb zo F eX;}v[3]=v3;I h=u+v2+v3;I l=L ZI,p=H ZI,id=v2*C+v3;z1<4 ze{I j=v Za;l zl l,max(qn Za Zd,lo Za Zd-h zw p zO p,zh cH Za Zd,hi Za Zd-h)ZW l>p)Y zF au+p-l+1>az){hb=3;F eX;}d5[u*B*C+id]=au-l;fq*hP=trace+au;au+=p-l+1 Zy ha Ze;qX(ha+l,0,(p-l zW*qE(ll zw J*f6=eG+id*K;I qO[]={0,x[1]Zk,x[2][v2],x[3][v3]};z1<4 ze{J*bS=f6+i*sz ZC v Za){fill(bS+l,bS+p Zp eX)ZC h)bS Zo zg Y;}I j=v2-(i==2),k=v3-(i==3)Zi aI Zd Zg!=u-(i==1)){fill(bS+l,bS+p Zp eX);Y;}I ll zl l,i9 Zd Zg),rr zO p,bV Zd Zg)Zi ll>rr){fill(bS+l,bS+p Zp eX);Y;}fill(bS+l,bS+ll,eX);fill(bS+rr Zp bS+p Zp eX);I y=qO Za;J f Zz c zo c<i zf c)f+=ep(c,v[c],y);J d1=i==1?0:w[qO[1]]Zf,d2=i==2?0:w[qO[2]]Zf,d3=i==3?0:w[qO[3]]Zf;J*gf=f6-c7 Za*K;I k0=ll;for(;k0<rr;k0+=2 zu k=k0;D2 e0=load(gf+k)+load(a Zf+k),e1=load(gf+sz+k)+d1,e2=load(gf+2*sz+k)+d2,e3=load(gf+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bS+k,e+load(z Zf+k)+f);store(ha+k,fP(ha+k)|(t<<(i*2))zm za k=k0;k<=rr Z8){
J e0=gf Zg+a Zf Zg,e1=gf[sz+k]+d1,e2=gf[2*sz+k]+d2,e3=gf[3*sz+k]+d3;J p0 zl e0,e1),p1 zl e2,e3);I t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zw bS Zg zl p0,p1)+z Zf Zg+f;ha Zg|=t<<(i*2 zm}f6[l]=h?eX:0.;hP Zo=ha[l]Zl k=l ZT k<=p Z8){J e0=f6[YQ],e1=f6[sz+YQ]+b[qO[1]]Zg,e2=f6[2*sz+YQ]+b[qO[2]]Zg,e3=f6[3*sz+YQ]+b[qO[3]]Zg;J p0 zl e0,e1),p1 zl e2,e3);hP[k-l]=ha Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zw f6 Zg zl p0,p1 zm++qR;aI[v2][v3]=u;i9[v2][v3]=l;bV[v2][v3]=p zt J ag=eX;I h=ZB zC 4 ze zb eG[(i zW*sz-1]>ag)ag=eG[(i zW*sz-1],h=i zF h<0){hb=4;F eX;}zC 4 ze v Za=d Za;out=ql Zl t=n;t;--t zu where=d5[(v[1]*B+v[2])*C+v[3]]+v Zo;
#line 517 "DeltaDock-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zl 1,Yb g),iT=ZA g-Yb g-co*(ZA c-Yb c)-g*zy(ZA e-Yb e);F iT zt qb hm{I cd=8,ds,g1,all;J h6,cx Z7 h5(zu cz[4],c YL{zp ag.a Za,j zg for(;j<c zf j zu z=cz Zd zF aJ Z0 Zc||V Z0.r<=Zb l zS}zb j==c zK c==4 zi cz[c++]=x zt zx}qs fc(zA J qn=zj zF qn+.01>=qm||!h5())F;YN ag;zH eo::f3(X))F;I au zo zC eo::q ze au*=eo::qt Za ZT I dQ=au<(qm-qn)*25.e6?n:zh n,cd);I dq zg zC 20&&dq<2 YJ+.005<qm ze{ak out;J bl=bh(dQ,out,qm-.003)zF hb)qk zf ds;all+=dQ==n Zi bl>1.e-8&&ZA c<=B&&ZA qh()>ae ZK){J a3=ae;YN out;qK()zf g1;dq zg cx YD(Q+100000.*(n-1)ZO{zb dQ==n zS dQ zO n,dQ*2)zf dq zt h6=zj-qn zt qb bM{qU Bits=Zs;J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bJ-zy r;}qe fm(ak&p){Bits qR;zZ{zp p.a Za zF x<1||x>n||qR Zc||Zb l>i||Zb r<i||(b2 Zc&~qR).any()zi qR zz x zm F p.c<=B;}}qb bX{YE M=10,T=ZJ M;qj ir{I a,b,o,p,qn,l,r;};qj bQ{ll c;I g,r,cp;};qj hq{I cp,v;};qj hf{I m zB L[M],R[M],be[M],c9[M];ir q[M];aN bl[M][M]Zy aY,dY[M][M];I c5,c6,iG[M+1]Zy O[T],P[T],b8[T],hr;I bT[M],qx[M+1];};I gU,b6,fF,ib,cG,fn,hx;J aC,c2 Z7 h4(hf&d,Zr Yy aR,I qN){Z I m=d.m=aR.qt Zj m<2||m>M Ym a5 Ze,qA Ze,e5 Ze Z3 dP Ze zT fill(a5,a5+N,-1);zC m ze{I t=aR Za zF t<1||t+qN-1>n||(i&&aR[ZU]+qN>t)zi zp ZQ Zh,y=ZQ[t+qN-1];a5 Zc=a5 Zf Yr d.q Za={x,y,Zb o+(qN>1?V Zf.o:0),Zb p+(qN>1?V Zf.p:0),t,max(Zb l,V Zf.l-qN zW,zh Zb r,V Zf.r-qN zW};d.c9 Za=i&&aR[ZU]+qN==t;}
ZX zu z=ZQ Zd;qA Z0=j Z7 fixed=a5 Z0<0;e5 Zd=e5[ZY]+(fixed?V Z0.o:0);dP Zd=dP[ZY]+(fixed?V Z0.p:0);}d.aY=a.c;d.c5=a.g;d.c6=a.e;d.hr Zz x zg x<m zf x){ZL u=d.q Zc;I l=u.l,r=u.r,g8 Zz z zo z zd z)zb a5 Z0<0){zb b2[u.a]Z0||b2[u.b]Z0)l zl l,qA Z0 zW Zi aJ[u.a]Z0||aJ[u.b]Z0)r zO r,qA Z0-qN);}Yi a5 Z0!=x&&(b2[u.a]Z0||b2[u.b]Z0))g8|=ZJ a5 Z0;d.be Zc=g8;d.L Zc=l;d.R Zc=r;d.hr+=u.p;zU<m Z8){Z I t=aR Zg;d.dY Zg Zc=zY e5[t-1])*u.p+zY dP[n]-dP[t+qN-1])*u.o;d.bl Zg Zc={0,0};zH d.c9 Zg)d.bl Zg Zc=d.bl Zg Zc+E[ZQ[t-1]][u.a]Zi k+1==m||!d.c9[k+1])d.bl Zg Zc=d.bl Zg Zc+E[u.b][ZQ[t+qN]]Zi l<=t&&t<=r)d.bT Zg|=ZJ x;}d.aY-=d.dY Zc Zc;d.c5-=d.bl Zc Zc.g;d.c6-=d.bl Zc Zc.e Zi d.c9 Zc){qc e=E[d.q[x-1].b][u.a];d.c5-=e.g;d.c6-=e.e;}Z9<x zf y)d.aY-=zY d.q Zf.o)*u.p;}d.O Zo=d.P Zo=d.b8 Zo zg Z I gl=(ZJ m)-1 Zl qx zo qx<=gl zf qx){zp zk(qw)qx),k=qx^(ZJ x);ZL u=d.q Zc;d.O[qx]=d.O Zg+u.o;d.P[qx]=d.P Zg+u.p;d.b8[qx]=d.b8 Zg Zl v=k;v;v&=v-1){Z ZL y=d.q[zk(qw)v)];d.b8[qx]+=zh zY u.o)*y.p,zY y.o)*u.p zm}F d.aY>=0&&d.c5>=0&&d.c6 ZV}qe ct(Z bQ&a,Z bQ&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qe de(ZM bQ>&v,bQ a,I az){for(Z ZL b:v)zb ct(b,a)){++cG;F X;}size_t n zg for(Z ZL b:v)zH ct(a,b))v[n++]=b;v.resize(n)Zi az>0&&n>=size_t(az)){qc key=[](Z bQ&q)->J{F.000015*q.g-zy q.r-q.c*bJ;}Z4 it=min_element(v zv v zP[&](qc x,qc y){F key(x)<key(y zm)Zi key(*it)>=key(a)){++hx;F X;}*it=v.back zn v.pop_back()zf hx;}zx}
qe bh(ak&out,Zr Yy aR,J qm,I az,I qN=2){Z J qn=zj zF qm-qn<.003 zi hf d{}ZC h4(d,a,aR,qN))F X zf gU;Z I m=d.m,gl=(ZJ m)ZB ZM ZM bQ>>h((ZJ m)*m);ZM hq>aV{{0,-1}};aV.reserve(4096);J qV=a ZH,ag=qV;I bH zg bQ cD{}Z4 push Zt(I qx,I x,bQ q){zb qx==gl){J cy=bM::qh(q.c,q.g,q.r)zF cy<=ag ZK)F;ag=cy;bH=aV.qt zn aV.qd({q.cp,x});cD=q;}qy{ZL hy=h[qx*m+x]ZC de(hy,q,az))F;aV.qd({q.cp,x});q.cp=I(aV zq)ZB hy.qd(q);}}Zy cY[M][M+1]zT zE<m zL{cY Zd[m]=ZR 55 Zl k=m ZB k ZV--k)cY Zd Zg=(d.bT Zg&(ZJ j))?zh d.dY Zg Zd,cY Zd[k+1]):cY Zd[k+1];}qc eN Zt(I qx,I k,I y,I x,I rem,bQ v){qc e=d.bl Zg Zc zF k&&d.c9 Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.dY Zg Zc+d.O[qx]*d.q Zc.p;v.g+=e.g;v.r+=e.e Zy lower=d.b8[rem]+(d.O[qx]+d.q Zc.o)*d.P[rem]Zl d0=rem;d0;d0&=d0-1){lower+=cY[zk(qw)d0)][k+1]zF v.c+lower>B)F;}zb v.c+lower<=B){++ib;push(gl^rem,x,v zm}Zl x zg x<m zf x)zb(d.bT Zo&(ZJ x))&&!d.be Zc)eN(0,0,0,x,gl^(ZJ x),{d.aY,d.c5,d.c6,0})Z7 fo=qo Zl qx zo qx<gl zf qx){YM>=qm||aV zq>195000){fo=X;qk;}I qT=d.bT[zs(qw)qx)]&~qx,k=zs(qw)qx)ZC qT)Y;++fF Zx qT;i;i&=ZU){zp zk(qw)i)zF d.be Zc&~qx)Y;Z I rem=gl^(qx|(ZJ x zw za b=qx;b;b&=b-1){I y=zk(qw)b);for(qc v:h[qx*m+y])eN(qx,k,y,x,rem,v);}}}b6+=fo;aC+=zj-qn;zH bH zi out=a Zx m ZB i ZV--i){zH bH zi Z qc z=aV[bH];Z qc q=d.q[z.v];ZA a[aR Za]=q.a zF qN>1)ZA a[aR Za+1]=q.b;bH=z.cp;}ZA qG Zj bH||ZA c!=cD.c||ZA g!=cD.g||ZA e!=cD.r||!bM::fm(out)zi++fn;c2 zl c2,ag-qV);zx}}qb d4{YE gs=11;
qj hc{I to;float ap;};qj gm{I n;I a[9];J v;};qj dC{zQ at;J ap;};I hw,ej,eM,gD,fK,fk,ft;J aC,c2;J qh(J G,ll ep,Z aN&e){F e.g-G*(bJ*ep+zy e.e zm ZM dC>gz(Zr I b7,J bq){Z J G zl 1,a.g),iI=b7==0?.88:b7==1?.23:1.41;I P Ze Z3 O Ze zT za k zo k zd k){zp ZQ Zg;P Zg=P[YQ]+Zb p;O Zg=O[YQ]+Zb o;}ZM pair<float,I>>qS;array<ZM hc>,N>dD Z4 bt Zt(Yk j){Z zp ZQ Za,y=ZQ Zd Zy o=O[ZY],p=P[n]-P Zd Zi i<j)o-=Zb o;qy p-=Zb p Zy gt=zY O[ZU])*Zb p+zY P[n]-P Za)*Zb o;F o*Zb p+p*Zb o-gt;};zZ{zH(i&7)YJ>=bq zS Z zp ZQ Za;Z qc a3=E[ZQ[ZU]]Zc+E Zc[ZQ[i+1]];ZM hc>v;zG=Zb l;j<=Zb r zL zb abs(i-j)>1){Z I l=ZQ[ZY],r=ZQ[j+1],y=ZQ Zd;Z qe a0=l&&aJ Zc[l],b0=r&&b2 Zc[r]Zi(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;Z qc e=E[l]Zc+E Zc[r]-a3;J ap=qh(G,bt(i,j),e)+(1-iI)*G*bJ*bt(i,j)-14500.*(a0+b0);ap+=b7==1?45.*zh 70,abs(i-j)):20.*zh 25,abs(i-j ZD ap>-45000.)v.qd({j,float(ap)});}qc eD=[](qc a,qc b){F a.ap>b.ap;}Zi v zq>gs){qC(v zv v.qu()+gs,v zP eD);v.resize(gs zm zH v zR){sort(v zv v zP eD);qS ZS(-v Zo.ap,i);dD Za=qM(v zm}I eQ zO 27,I(qS zq ZD I(qS zq)>eQ)qC(qS zv qS.qu()+eQ,qS.qm(zw qS.resize(eQ);sort(qS zv qS.qm(zw ZM dC>out,a3 Z4 de Zt(Z gm&b,J cy){zQ at(b.a,b.a+b.n);sort(at zv at.qm(zw cy+=480.*b.n;for(ZL u:a3)zb u.at==at){u.ap zl u.ap,cy);F;}a3.qd({qM(at),cy});}Z4 cmp=[](qc a,qc b){F a.v>b.v;};for(qc[_,u]:qS)YM<bq){ZM gm>bb{{1,{u},0.}},qp;float iV=-95000.f;
za d zo d<=7&&!bb zR YJ<bq zf d){qp Zu for(Z ZL b:bb)for(qc[j,ap]:dD[b.a[d-1]]){zb j==u&&d>=3){++gD;de(b,b.v+ap);Y;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ap<iV)Y;gm v=b;v.a Yj=j;v.n=d ZT v.v+=ap;qp.qd(v)zf eM;}zb qp zq>11){qC(qp zv qp.qu()+11,qp zP cmp);qp.resize(11 zm bb.swap(qp);}}qc qA=[](Z ZL a,Z ZL b){F a.ap>b.ap;};sort(a3 zv a3 zP qA);Z I bV=min<I>(17,a3 zq);fK+=a3.qt zn zC bV ze{YM>=bq zS zb i<8)ZA qd(a3 Za);zG=i ZT j<bV zL{zQ v;set_union(a3 Za.at zv a3 Za.at zP a3 Zd.at zv a3 Zd.at zP back_inserter(v ZD v zq<5||v zq>bX::M||v==a3 Za.at||v==a3 Zd.at)Y Z7 dup=X;for(Z ZL z:out)zb z.at==v){dup ZN qk;}zH dup)ZA qd({qM(v),.56*(a3 Za.ap+a3 Zd.ap)+2500.})Zi out zq>=27 zS}zb out zq>=27 zS}sort(out zv out zP qA);F out;}qe fc(ak&out,Zr I b7,zA Z J qn=zj zF n<31||qm-qn<.025 zi++hw Z4 aZ=gz(a,b7,zh qm-.010,qn+.047 ZD aZ zR)F X zf ej;ak ag=a Z7 good=X;I k zg for(ZL[v,r]:aZ){YM+.004>=qm||k>=10)qk Z8 zf fk;ak p zF bX::bh(p,a,v,zh qm,zj+.018),19,1)&&p ZH>ag ZH ZK){ag=p;good=qo zf ft;}}aC+=zj-qn;zH good zi out=ag;c2 zl c2,ag ZH-a.qh(zw zx}}qb bY{YE ik=6;qj cl{I i zB j zB k zB eI zB eJ zg ll al zg aN g{};J qA=-1e90;};qj io{cl a[ik];I n zg};I hS,b6,f1,h9,du,eZ,c2,f9;YP fk,cv,rej;J bl,aC;qs qz(io&b,cl x){I k zO b.n,ik-1)zF b.n==ik&&x.qA<=b.a Zg.qA)F Z6(k&&x.qA>b.a[YQ].qA)b.a Zg=b.a[YQ],--k;b.a Zg=x;b.n zO ik,b.n zW;}
aN qT(Zr Yk j){F E[ZQ[ZU]][ZQ Zd]-E[ZQ[ZU]][ZQ Za];}aN qQ(Zr Yk j,I w){F E[ZQ[j+w-1]][ZQ[i+w]]-E[ZQ[i+w-1]][ZQ[i+w]];}cl fz(Zr Z ll*O,Z ll*P,Yk j,I w){ll q=O[i+w-1]-O[ZU],r=O[j+w-1]-O[ZY],p=P[i+w-1]-P[ZU],s=P[j+w-1]-P[ZY]Zy ep=(r-q)*(P[ZY]-P[i+w-1])+(p-s)*(O[ZY]-O[i+w-1])+r*p-q*s;aN e=qT(a,i,j)+qQ(a,i,j,w)+qT(a,j,i)+qQ(a,j,i,w);F{i,j,w,I(r-q),I(s-p),ep,e};}qe fA(cl a,cl b){zD:{a.i,a.j})zG:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zx F X;}pair<ll,aN>hL(Zr cl x,cl y){ll c=x.al+y.al;aN e=x.g+y.g;I L[2]={x.i,x.j},R[2]={y.i,y.j}Z4 hA Zt(I a0,I a1,I b0,I b1){F E[ZQ[a1]][ZQ[b1]]-E[ZQ[a1]][ZQ[b0]]-E[ZQ[a0]][ZQ[b1]]+E[ZQ[a0]][ZQ[b0]];}Zl p zg p<2 zf p)za q zg q<2 zf q){Z I i=L[p],j=R[q],sign=(p==q?1:-1)Zi i<j){c+=zY sign*x.eI)*y.eJ Zi i+x.k==j)e=e+hA(i+x.YQ,L[p^1]+x.YQ,j,R[q^1]);}qy{c+=zY sign*y.eI)*x.eJ Zi j+y.k==i)e=e+hA(j+y.YQ,R[q^1]+y.YQ,i,L[p^1]);}}F{c,e};}J ap(ll t,I g,I r){F(g?log(J(g)):-60.)-t*bJ-zy r;}qe fc(ak&out,Zr J bq){zb n<24||zj+.009>=bq zi++hS;Z J t=zj,gj=t+.70*(bq-t),eW zl 1,a.g),g9=zy eW,pay=eW*bJ Z4 L=Z5>>(),R=Z5>>zn ll O Ze{},P Ze{};zZ{O Za=O[ZU]+V[ZQ Za].o;P Za=P[ZU]+V[ZQ Za].p;}qc bz Zt(aN e){F e.g-g9*e.e;}Zl w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zj>=gj)Y;I l Ze,r Ze;Zs dO Ze,c3 Ze;z1+w-1 zd i){l Za zo r Za=n-w ZT zE<w zL{zp ZQ[i+j];l Za zl l Za,Zb l-j);r Za zO r Za,Zb r-j);
dO Za zz x);c3 Za|=b2 Zc;}}z1+w*2 zd i){zb(i&7)==0 YJ>=gj zS I z=w>=5?1:0;zG zl i+w Zp l Za);j<=r Za zL{zb i<l Zd||i>r Zd||(c3 Zd&dO Za).any())Y;++fk;cl q=fz(a,O,P,i,j,w);J v=bz(q.g)-pay*q.al;YO(qT(a,i,j zw qz((*L)Za Z0,q);YO(qT(a,j,i zw qz((*L)Zd Z0,q);YO(qQ(a,i,j,w zw qz((*R)[i+w-1]Z0,q);YO(qQ(a,j,i,w zw qz((*R)[j+w-1]Z0,q);}}}J a3=a ZH,ag=a3 ZK Z7 fn=X Zl k zo k<n Z8){zb(k&7)==0 YJ+.0007>=bq zS for(ZL a0:(*R)Zg)for(ZL a1:(*L)[k+1])zC a0.n ze zE<a1.n zL{cl x=a0.a Za,y=a1.a Zd Zi fA(x,y))Y;++cv Z4[ep,e]=hL(a,x,y);Z ll c=a.c+ep Zi c>B)Y;Z qe m0=a.c+x.al>B||ap(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<a3 ZK;Z qe m1=a.c+y.al>B||ap(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<a3 ZK;zH m0&&!m1)Y;Z J v=ap(c,a.g+e.g,a.e+e.e)zF v<=ag)Y;ak q=a Z4 h8 Zt(cl z){zC z.k ze swap(q.a[z.i+i],q.a[z.j+i]zm;h8(x);h8(y);q.qG Zj q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}Zs aW Z7 cj ZN zZ{zp q.a Za zF Zb l>i||Zb r<i||(b2 Zc&~aW).any()){cj=X;qk;}aW zz x);}zH cj)Y;Z I width zl x.k,y.k);c2 zl c2,width);f9 zl f9,2*(x.k+y.k zw du+=m0&&m1;eZ+=a.c+x.al>B||a.c+y.al>B;ag=v;out=q;fn ZN}}++b6 Zi fn){++f1;bl zl bl,ag-a3 zm aC+=zj-t;F fn;}}

qs fy(zA YM>=qm)F;YN ag;Yt hG zn bW::init zn zC 4096 ze{cw Za=-log(-log((i+.5)/4096. zw cw[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm J qn=zj,dg=hF Yp;Zw aL[zr Za]=W[zr Za][zr[i+1]];I bZ zB bU zg ll eS zB i3 zB h7 zB iW zB aI zg J bb=qn Z6(qo){zb(eH&15)==0||aA-aI>=250000){bb=zj;aI=aA;}zb bb>=qm)F;J ai=Yh static qe gk=X;zH gk&&ai>.38&&n>=39&&qm-bb>.27){gk ZN ak q Zi d4::fc(q,ag,0,zh qm-.084,bb+.164))&&q ZH>ae ZK){YN q;qK zn Yt zE zd j)aL[zr Zd]=W[zr Zd][zr[j+1]];}Yn)F;ai=Yh}static qe e4=X;zH e4&&ai>.60&&n>=31&&qm-bb>.29){e4 ZN ak q Z7 got=bY::fc(q,ag,zh qm-.14,bb+.107 zw
#ifndef SEAM_BLOCKS_KEEP
zb got&&q ZH>ae ZK){YN q;qK()zf bY::h9;Yt zU zd k)aL[zr Zg]=W[zr Zg][zr[k+1]];}
#endif
Yn)F;ai=Yh}dd::fx(ai)zF dd::bp&&ai>=dd::iN){ak current=ql;J a3=ae;hm::fc(qm);dd::final(qm);YN ae>a3+1e-12?ag:current;Yt Zw aL[zr Za]=W[zr Za][zr[i+1]];dd::bp zg Yn)F;ai=(bb-qn)/(qm-qn zm eu r{};r.ac=aH(n zW;I i2=(ea&2)?aH(fZ):3 Yf i2 zf j zu d=aH(n zW Z4 w=[](I k){F W[zr Zg][zr[k+1]];}zF w(d)<w(r.ac))r.ac=d;}++eH;I lo=n,hi zg I b5=(ea&2)?iD+aH(hz):4+aH(14);cB aV[64];zV hd dh;copy_n(zV hW,2,zV bs)Z4 cI Zt(I e){zp zr[e],y=zr[e+1];I*p=&W Zc Zf;dh.cZ(*p,-zV S*(1+zV bb)zm;J T=(ea&1)?dg:aa*(hF*(1.-ai)+.006*ai);ak hH,gM=ql;J gL=ql ZH,gR=ae;J dM=-1e100;I ba zg ar::fs ad{};YG hj wait{},cx{}Z7 bD=X,dG=X,jd=X,dZ=X,contains=X Z7 cT=X,bx=X;zU<b5 Z8){r.beta=(k+1==b5)?0.:ij+fl()*(ii-ij);r.em=aa*iK*(1.-iU*ai)*fl zn r.dI=Yb g*bJ;zV bb=k;r.cO(wait,k+2<b5,k);r.scan Zj k&&bo&&aV[YQ].b==aV[YQ].c&&zV bs Zo&&aH(100)<dy){qc p=&aV[YQ]Zi bo>1){bt<1>(r,p);bt<-1>(r,p ZO zb ZZ 1)bt<1>(r,p);qy bt<-1>(r,p ZW aH(100)<ef&&((ZZ 1)?bt<1>(r):bt<-1>(r)))++d8 zF k)hp::iR(r.ac,r.ao)Zi ad.cj){qU qb ar zf fL;J cE=ad.aC+max(0.,r.ao)Z7 back=cE+dp Yp<ad.gu+hp::hv(ad.bn)zF dr==2)back=back&&k<=2 Zi dr==3)back=back&&ai>.42 zF back){++fR;ad.reverse(dh);wait=cx;bD=jd;dG=dZ;--k;cT ZN r.qM=ad.other;r.qp=ad.bn;r.ao=ad.gu;r.qL=-1.e100 zf ad.qg;}ad.cj=X;}zb r.ao<-1e10 zS J qB=Yb qh zn I fM=dh.qR;zV bb=k;cx=wait;jd=bD;dZ=dG;bD|=dG;cB q=r.qM;aV Zg=q;q.gF zn
cI(q.a);cI(q.b);cI(q.d)zF q.b!=q.c)cI(q.c);lo zO lo,q.a);hi zl hi,q.d);q.apply()zf dW Z4 cR Zt(I i zu&w=W[zr Za][zr[i+1]];dh.dt(w);aL[zr Za]=w;};cR(q.a);cR(q.d);cR(q.a+q.d-q.c)zF q.b!=q.c)cR(q.a+q.d-q.b);qK zn r.ac=r.qp Zi(YG dr&1)&&k+1<b5)dG=wait.apply(q,r.ac);J val=Yb qh zn bW::qY(r.ac,val)Zi val>dM){hH=ql;dM=val;ba=k ZT bx=cT;contains=bD zF cT)++ar::fn;}zb ar::dr&&ad.qg<ar::fI&&r.ao-r.qL<ar::gV Yp&&k+1<b5){J aC=(val-qB)*aq zF aC<r.qL-ar::f0 Yp){ad.a4=q;ad.other=r.bj;ad.qV=fM;ad.aC=aC;ad.bn=r.aD;ad.gu=r.qL-ar::hC*r.em*3.;ad.cj=qo zt zb(dW&63)==0||aA-aI>=250000){bb=zj;aI=aA zF bb>=qm zS}zb ea&4){J c4=(val-gL)*aq-zh 0,W[zr[r.ac]][zr[r.ac+1]])Zi(YG dr&4)&&k+1<b5)c4+=wait.gQ Zj c4<-(iA Yp+d6*T)&&!ad.cj)qk zt dh.ih Zj bW::qg)bW::cH(bW::qg>=b5)zf bU Zi ba&&dM>gL+T/aq*gK[ZZ 65535]){YN hH zF dM!=gL){++bZ;i3+=ba;}qy++iW Zi ae>gR){++eS zF contains)++YG fQ zF bx)++ar::eb zt qy{++h7;YN gM;}zb(ea&1)&&bU>=fD){J target=iJ*pow(1.-ai,fC)+el;dg=qW(dg*exp(dV*(target-J(bZ)/bU)),.004 Yp,i1 Yp);bZ=bU zg}zb(ea&8)&&ql ZH<ae-24.*T/aq){YN ag;lo zg hi=n;}zb hi>lo zK(hi-lo)*12>n)Yt qy bA(lo Zp hi)Zx lo;i<=hi ze aL[zr Za]=W[zr Za][zr[i+1]];}bW::sync(zm}qb ip{qU qb dd;I cs Ze,dH Ze,dT Ze,first Ze Ze,ht[gn*8]Zy cN Ze,ds,au,eC,ig;bG by Ze;qj ho{ll qh;U qJ;I am,k;}ah[gn*2];I gC(I t,Z bG&an zu d=t ZB for(;;zu b=first Zh Yj,ci zg zC 8 ze ci+=__builtin_popcountll(an.a Za&by Zn.a Za);I qg=t-1-(b-dT Zn)+ci zF qg==dT Zn)F b zF qg<0||qg>=d)F 0;d=qg zt
qe bh(J qm,I az,qe aw,ll a9){++ds;aT*as=GA,*qp=GB;aT&bB=as Zo;bB zT I qA Ze,l Ze,o Ze,p Ze,freq Ze zT zZ{cs Za Yr o Za=aw?V Za.p:V Za.o;p Za=aw?V Za.o:V Za.p;}sort(cs Zp cs+n Zp[&](Z1){I z=o Zc*p Zf-o Zf*p Zc;F z?z<0:x<y;});Zw{cnt Za zg be Za zT qD Za zT by Za zT}U bi zB cf=479811351 Zy dN=dA;op Zo YL{zp cs Za;qA Zc Yr dH Za=aw?Yv Zb l:Zb r;l Za=aw?Yv Zb r:Zb l;++freq[dH Za];qD[l Za]zz i);by[dH Za]zz i)ZC(i&31))bB.aS[i/32]=bi;op Za=(U(p Zc)<<32)+o Zc;dN+=zY I(bi))*p Zc;bi+=op Za;cf^=cf<<13;cf^=cf>>7;cf^=cf<<17;bP Za=cf;bB YI zz i);bB.qJ^=bP Za;}zZ{zp cs Za;cN Za zg z2<i zf j YK cs Zd zF dH Za<=l Zd||(aw?b2 Zc Zf:aJ Zc Zf))cN Za+=o Zc*p Zf-o Zf*p Zc;}dN+=cN Za;Z ZL qH=aw?Zb suc:Zb aS Zi qH zR)bB.aM zz i);zX qH){I j=qA Zf ZC be Za.ca(j)){be Za zz j);fU Zd[cnt Zd++]=i zt freq Za+=freq[ZU];dT Za=i-freq Za Yf 8 zL{qD Za.a Zd|=qD[ZU].a Zd;by Za.a Zd|=by[ZU].a Zd zt zb dN>a9 zi za t=n;t;--t)za d zg d zd d)first Zh Yj=dT Zh<=d?t:first[t+1]Yj;Zv);table Zd Zg=table Zd[k&(YQ)]+(i<=n?op Za:0 zm I qg=1,sz=8 Z6(sz<8*az)sz*=2;aG Zo.dc=dN;zJ zb zM I er zg ll db=a9;qX(ht,0,sz*qE(I zw qc gc Zt(){++ig;qC(ah,ah+az,ah+er,[](Z ho&a,Z ho&b){F a.qh==b.qh?a.qJ<b.qJ:a.qh<b.qh;});db=ah[az].qh;er=az;qX(ht,0,sz*qE(I zw zE<er zf j zu u=ah Zd.qJ&(sz-1)Z6(ht Zk)u=(u zW&(sz-1);ht Zk=j+1 zt Zl g zg g<qg zf g){zH(g&63)&&zM ZL z=as[g];I b=gC(t,z YI)zf au;zC 8 ze{
U qx=z.aM.a Za&qD Zh.a Za&by Zn.a Za Z6(qx zu k=i YA(qx);qx&=qx-1 zf eC;U a=qB(z,k)Zy bv=zY I(op Zg))*I(a>>32)-zY I(a))*I(op Zg>>32)-cN Zg Zy v=aG[g].dc+bv zF v>db)Y;U qJ=z.qJ^bP Zg;I u=qJ&(sz-1)Z6(ht Zk){ZL a3=ah[ht Zk-1]zF a3.qJ==qJ){bG x=z YI,y=as[a3.am]YI;x.gE(k);y.gE(a3.k);zH memcmp(&x,&y,qE x)zS}u=(u zW&(sz-1 zm zH ht Zk){ht Zk=++er;ah[er-1]={v,qJ,g,k};}Yi v<ah[ht Zk-1].qh)ah[ht Zk-1]={v,qJ,g,k}zF er==az*2)gc(zm}}zH er zi zb er>az)gc zn qg=er Yf er zL{qc u=ah Zd;I k=u.k;cv Zh Zd=(u.am<<9)|k;aG Zd.dc=u.qh;ZL y=qp Zd;y=as[u.am];y.qJ=u.qJ;y YI.gE(k);y.aM.gE(k)Zl d zg d<cnt Zg zf d){I v=fU Zg Yj ZC y YI.aQ(be[v]))y.aM zz v zm za d=(k>>5)ZT d<=n/32 zf d)y.aS Yj-=op Zg;}swap(as,qp zm ak q=ql Zx n,h zg i;--i zu z=cv Za ZI;q.a[aw?Yv i:i]=cs[z&511];h=z>>9;}q.qG Zj q.c!=aG Zo.dc||q.c>a9 zi qe aW Ze zT zZ{zp q.a Za ZC x||x>n||aW Zc||Zb l>i||Zb r<i zi zX Zb aS)zH aW Zf zi aW Zc ZN}YN q;qK zn zx}qs find(zA za az:{128,1024,4096})za r zg r<2 zf r){zb qr||zj>=qm)F;bh(qm,az,r,az==128?af.c:B zm}}qb iu{qU qb dd Z7 hQ(Yy p,I*qB,I*bN,J qm,ak&res){YE Q=11;I n0=p zq,q zB l[Q]Z3 a[Q]Ze,o[Q]Ze Z3 cm Ze Z3 ay Ze Z3 c0 Ze[Q]zT U bL[Q],gP zo{qU qb eo;z1<=n0;i++){aU Za=g7 Za=bI Za zg zG=i ZT j<=n0 YH)zb aJ[Yd[p[ZU]]][Yd[p[ZY]]])target Za[bI Za++]=j;}zD=n0;i;--i)++aI,cC(i);z1<=n0;i++)zb aU Za)g7[aU Za]Yr z1<=n0;i++)zH aU Za zK q==Q zi zG Yr j;j=g7 Zd YK Yd[p[ZY]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zt I first Ze Z3 dN Ze,qS Ze;zU<n0;k++){zb k)cm Zg=cm[YQ]+(p Zg!=p[YQ]zW zF k&&cm Zg!=cm[YQ])first[cm Zg]=k;ay[cm Zg]=k;zp Yd[p Zg];dN Zc zg qS Zc=n0 ZB qi(dN Zc<n0&&!b3[dN Zc].ca(x))dN Zc++Z6(qS Zc>=0&&!b3[qS Zc].ca(x))qS Zc--;}zb q<2 Ym m=cm[n0-1],D zB il[Q][Q];ZF){bL Za=gP zF gP>(~U(0))/(l Za zW zi gP*=l Za ZT zE<i YH)il Za Zd=D,D+=(l Za zW*(l Zd zW Zl k:p)Z9<l Za;y++)zb b2[Yd Zg][a Za Zf])c0[Yd Zg]Za=y ZT}Z ll fp=ZR 60 Zi zY D)*(m zW>1300000||m>12||zY n0 zW*D>4500000 Ym qV[Q],qN zg ZF)qV Za=qN,qN+=l Za ZT ZM ll>d((m zW*D),f((m zW*D),al(m*qN*q),mu(al zq)Zy gX Ze zT qc cq Zt(I b,Yk s,I j){F((b*qN+qV Za+s)*q+j zm Z4 c7 Zt(I k,Yk s,I j,I t YK a Za[s];ZL x=V Zf Z7 fail=c0 Zf Zd>t||max({s+t,dN Zf,first[cm Zg]})>zh{s+t+n0-l Za-l Zd,qS Zf,k});F 4000000000LL*fail+zY o Za[s]+qB Zg+(q-1)*o Zd Zh)*x.p+zY bN Zg)*x.o;}Zl b zg b<m;b++){I v=ay Zn;I gp=bN[v]-bN[v+1],go=qB[v+1]-qB[v];ZF){ll x Zz z zo z<=l Za;z++){ZL u=V[a Za[z-1]];x+=zY gp)*u.o-zY go)*u.p Yf q YH)zb i!=j)al[cq(b,i,z,j)]=-x zt}I bp=m?20:0 Zl it zg it<=bp;it++){fill(d zv d zP fp);fill(f zv f zP fp);fill(mu zv mu zP fp);z1<q;i++)zE<i YH zu w=l Zd Zp h=il Za Zd;d[h+D*m+l Za*w+l Zd]=f ZI Zz b=m;b ZV b--)za s=l Za;s ZV s--)za t=l Zd;t ZV t--zu r=h+D*b+s*w+t,k=ay Zn Zy&v=d[r]Zi b<m)v=d[r+D]+al[cq(b Yg)]+al[cq(b,j,t,i)]zF s<l Za)v zO v,d[r+w]+c7(k Yg,t zw
zb t<l Zd)v zO v,d[r+1]+c7(k,j,t,i,s)ZW it<bp)za b zg b<m;b++)ZE l Za;s++)za t zg t<=l Zd;t++){I r=h+D*b+s*w+t,k=ay Zn,u=cq(b Yg),v=cq(b,j,t,i)zF s<l Za)f[r+w]zO f[r+w],f[r]+c7(k Yg,t ZD t<l Zd)f[r+1]zO f[r+1],f[r]+c7(k,j,t,i,s zw ll z=f[r]+al Zk+al[v];f[r+D]zO f[r+D],z);z+=d[r+D]-d ZI;mu Zk zO mu Zk,z);mu[v]zO mu[v],z ZW zM}za b=m ZB b ZV b--zu dm=ay Zn ZT ZM ll>u(qN),cr((q zW*(dm zW,fp),gW(cr);ZF)ZE l Za;s++){zE<q YH)zb j!=i)u[qV Za+s]-=al[cq(b Yg)];}I W=dm ZT cr Zo=gW[q*W]zg zU<q;k++)Z9<=dm;y++zu a=k*W+y,z=(q-k)*W+y zF cr Ye!=fp)ZE zh l Zg,dm-y);s++)cr[a+W+s]zO cr[a+W+s],cr Ye+u[qV Zg+s])zF gW Z0!=fp)ZE zh l[q-1-k],dm-y);s++)gW[z-W+s]zO gW[z-W+s],gW Z0+u[qV[q-1-k]+s]zm gX Zn=gX[b+1]+cr[q*W+dm]zF it==bp)Y;ZF)ZE l Za;s++){ll h=fp Zl v zg v+s<=dm;v++)zb cr[i*W+v]!=fp&&gW[(i zW*W+dm-s-v]!=fp)h zO h,cr[i*W+v]+gW[(i zW*W+dm-s-v])zF h==fp)Y Zy g4=h+u[qV Za+s]-cr[q*W+dm]Yf q YH)zb i!=j)g4+=mu[cq(b Yg)]Yf q YH)zb i!=j){I k=cq(b Yg)Zy z=(g4/q-mu Zg)/(m zW;al Zg+=z zF abs(al Zg)>(ZR 45)zi}}}}ZM ll>().swap(f);ZM ll>().swap(d);ZM ll>iw((n0 zW*D);z1<q;i++)zE<i YH){I w=l Zd Zp h=il Za Zd Zl k=n0 ZB k ZV k--zu b=cm Zg,iM=ay Zn==k&&b<m Zl s=l Za;s ZV s--)za t=l Zd;t ZV t--zu r=h+D*k+s*w+t Z4 get Zt(Z1){F iw[D*(k zW+h+x*w+y]+(iM?al[cq(b,i,x,j)]+al[cq(b,j,y,i)]:0LL zm Zy z=get(s,t)Zi k==s+t+n0-l Za-l Zd)z+=4000000000000LL;
zb s<l Za&&b3 Zg.ca(a Za[s])&&c0[a Za[s]]Zd<=t)z zO z,get(s Zp t)+c7(k Yg,t ZD t<l Zd&&b3 Zg.ca(a Zd Zh)&&c0[a Zd Zh]Za<=s)z zO z,get(s,t zW+c7(k,j,t,i,s zw iw[r]=z zt zb zM}qj bQ{ll aC;U key;I qO,am;};ZM bQ>bS={{0,0,0,-1}};I ht zO n0+2,19);zQ index(ZJ ht);ZM pair<ll,I>>cJ={{0,0}};I er zg qi(!cJ zR){pop_heap(cJ zv cJ.qm(zw qc[f,g]=cJ.back zn cJ.pop_back Zj bS[g].qO<0)Y;bS[g].qO=~bS[g].qO ZC(++er&255)&&zM bQ YN bS[g];I x[Q],k zB eW zg ZF)x Za=Yb key/bL Za%(l Za zW,k+=x Za,eW+=o Za[x Za]zF k==n0){res=af Z6(k)res.a[p[--k]]=~bS[g].qO,g=bS[g].am;zx}ZF)zb x Za<l Za){I y=a Za[x Za]ZC b3 Zg.ca(y))Y Z7 ok ZN zE<q YH)zb x Zd<c0 Zf Zd)ok=X;zH ok)Y;U key=Yb key+bL Za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z6(index ZI&&bS[index ZI].key!=key)h=(h zW&((ZJ ht)-1)Zy ep=Yb aC+zY eW+qB Zg)*V Zf.p+zY bN Zg)*V Zf.o ZC index ZI zK bS zq>=200000){F X;}index ZI=bS.qt zn bS.qd({ZR 60,key,0,0}zm I id=index ZI;ZL u=bS[id]zF u.qO<0||u.aC<=ep)Y;u={ep,key,y,g};I z0=k+1==n0?m:cm[k+1],h0=D*(k zW Zy hI=ep*(q-1)+gX[z0]zf x Za Zl z zo z<q;z++)zE<z YH)hI+=iw[h0+il Z0 Zd+x Z0*(l Zd zW+x Zd];--x Za Zi cJ zq>=450000 zi cJ ZS(-hI,id);push_heap(cJ zv cJ.qm()zm}F X;}ll au,eC;I hO,fE Z7 iO(Yy p,J qm zu m=p.qt Zj m<=1)zx I qA Ze,qB Ze,bN Ze,lo Ze,hi Ze;bG all;zZ qA[Yd Za]Yr zD:p)all zz Yd Za);U qJ zB random=37499816439ULL Yf m zL{zp Yd[p Zd],l=Zb l,r=Zb r;be Zc zT zX Zb aS)zb Yx(y))be Zc zz y);qy l zl l,qA Zf zW;
zX Zb suc)zH Yx(y))r zO r,qA Zf-1);lo Zc=l;hi Zc=r Zl t zg t<m zf t)zb l<=p Zh&&p Zh<=r)b3 Zh zz x)Yo<<13 Yo>>7 Yo<<17;bP Zc=random;qJ^=random;}I o zB w YL zH Yx(Yd Za))w+=V[Yd Za].p Zx 1,t=0 zc{zp Yd Za Zi Yx(x)){qB Zh=o;bN[t++]=w;}qy o+=Zb o,w-=Zb p;}ak q zF hQ(p,qB,bN,qm,q))goto fO;{bG ja Ze zT za z:p YK Yd Z0 Zl h:p){zp Yd ZI Zi y==x||hi Zc>hi Zf||b2 Zc Zf||b2 Zf Zc)Y Z7 ok=qo Zl a:V Zf.suc)zb Yx(a)&&!aJ Zc Ye&&lo Ye<=hi Zc){ok=X;qk;}zH ok)Y;I a=V Zf.o-Zb o,b=Zb p-V Zf.p Zy d=zY V Zf.o)*Zb p-zY Zb o)*V Zf.p zF a<0||b<0 zK d<=0||m>96)Y Zl t zo t<=n&&d>=0 zf t)zb t!=x&&t!=y zu gx=Yx(t)?lo Zh:qA Zh,bV=Yx(t)?hi Zh:qA Zh Zi bV>max(lo Zc,lo Zf)&&gx<hi Zc)d+=zh 0LL,zY a)*V Zh.p+zY b)*V Zh.o zm}zb d>0||(d==0&&x<y))ja Zf zz x ZW zM}qj f2{bG an;U h;I bm Zy val;};ZM f2>a,b;ZM qw>trace;static I dX[ZJ 17];I qn Ze;a.assign(1,f2{all,qJ,0,0});trace Zu za t zg t<m zf t){qn Zh=trace.qt Zj qn Zh>12000000 zi qX(dX,0,qE dX);b Zu zE<(I)a zq zL{zH(++au&63)&&zM ZL u=a Zd;bG aM Zl z zg z<8 zf z){U f=u YI.a Z0&b3 Zh.a Z0 Z6(f YK z YA(f);f&=f ZB zH u YI.aQ(be Zf))aM zz y zm}za z zg z<8 zf z){U f=aM.a Z0 Z6(f){I y=z YA(f);f&=f-1 zF aM.aQ(ja Zf))Y zf eC Zy qh=u.val+zY u.bm+qB Zh)*V Zf.p+zY bN Zh)*V Zf.o;bG an=u YI;an.gE(y);U h=u.h^bP Zf;I id=h&131071 Z6(dX[id]){ZL v=b[dX[id]-1]zF h==v.h&&!memcmp(&v YI,&an,qE an)zS
id=(id zW&131071;}zH dX[id]zK b zq==65536 zi b.qd({an,h,u.bm+V Zf.o,ZR 61});dX[id]=b.qt zn trace.qd(0 zm I k=dX[id]-1 zF qh<b Zg.val)b Zg.val=qh,trace[qn Zh+k]=(j<<9)|y zt}zb b zR zi a.swap(b zm q=af Zx m-1,k zg i ZV--i){qw h=trace[qn Za+k];q.a[p Za]=h&511;k=h>>9 zt fO:q.qG zn I aW Ze zT zZ{zp q.a Za zF x<1||x>n||aW Zc||Zb l>i||Zb r<i zi zX Zb aS)zH aW Zf zi aW Zc zo}zb q.c<af.c){YN q;qK(zm zx}qs fc(zA ZM ZM I>>bc(1);zZ bc Zo.qd(i)Z6(!bc zR YJ<qm){qc p=qM(bc.back(zw bc.pop_back zn I m=p zq,a zB b zB ag zg zC m ze{I lo=n,hi zg zG Yr j<m zL{ZL v=V[Yd[p Zd]];lo zO lo,v.l);hi zl hi,v.r)Zi i&&lo<=p[ZU])qk zF j+1<m&&hi>=p[j+1])Y;I d zO j+1-i,m-ZY+i)zF d>ag)ag=d,a=i,b=j+1 zt zb ag){bc ZS(p.qu()+a,p.qu()+b);p.erase(p.qu()+a,p.qu()+b);bc.qd(qM(p)ZO{++hO Yf m zL b3 Zd zT fE+=iO(p,qm zm}}}qb iv{I cG zg qe bv(Z1){F Zb r<V Zf.l||(aJ Zc&b2 Zf).any(zm qs fc(){zN){cG+=erase_if(Zb suc,[&](I y){F bv(x,y zm);erase_if(Zb aS,[&](I y){F bv(y,x zm zm}}qb SP{qj bf{I O,P;zQ v;};I iS,iY,fb,gO Z7 qB(Z bf&a,Z bf&b){F zY a.P)*b.O>zY b.P)*a.O;}ZM ZM I>>b4(Zs an,qe gB){ZM ZM I>>z Z6(an.any()){size_t x=an._Find_first zn an.qF(x);z ZS(1,x);ZL v=z.back zn for(size_t i zg i<v zq ze{I u=v Za Z4 qx=b2 Zk|aJ Zk;qx=(gB?qx:~qx)&an;an^=qx;for(size_t y=qx._Find_first zn y<N;y=qx._Find_next(y))v.qd(y);}}F z;}

qe hU(Yy v,ZM bf>&out,zA I n=v.qt Zj n>14 Ym aP=ZJ n;zQ O(aP),P(aP),g8(aP),jf(aP);ZM ll>val(aP);I qx Ze zT zC n ze zE<n zL zb b2[v Za][v Zd])qx Za|=ZJ j Zl m zo m<aP zf m zu j=zk m),r=m^(ZJ j);O[m]=O[r]+V[v Zd].o;P[m]=P[r]+V[v Zd].p;g8[m]=g8[r]|qx Zd;}za fj=aP ZB fj;){zb zM I aK Zz m=fj;m;m=(m-1)&fj)zH(g8[m]&fj&~m)){zH aK||zY P[m])*O[aK]>zY P[aK])*O[m]||(zY P[m])*O[aK]==zY P[aK])*O[m]&&zs(qw)m)<zs(qw)aK)))aK=m;}zH aK zi za m zo m<=aK zf m)zb(m&~aK)==0){ll w=ZR 62;I bE=-1 Zl x=m;x;x&=x-1 zu j=zk x)zF qx Zd&m)Y;I q=m^(ZJ j)Zy z=val[q]+zY V[v Zd].o)*P[q]zF z<w){w=z;bE=j zt val[m]=w;jf[m]=bE;}bf a{O[aK],P[aK],{}}Zl m=aK;m;zu j=jf[m]zF j<0 zi a.v.qd(v Zd);m^=ZJ j;}ZA qd(qM(a zw fj^=aK;}++gO;zx}qe bh(Yy ed,ZM bf>&out,zA zb zM++fb zF ed zq==1){zp ed Zo;ZA qd({Zb o,Zb p,{x}});zx}Zs qx Zl x:ed)qx zz x)Z4 z=b4(qx,qo)Z7 cb=z zq>1;zH cb){z=b4(qx,X)zF z zq==1)F hU(ed,out,qm);sort(z zv z zP[](Yy a,Yy b){F aJ[a.front()][b.front()];})zf iY;}qy++iS;for(Z ZL v:z){ZM bf>p ZC bh(v,p,qm)zi for(ZL j:p){ZA qd(qM(j zw qi(!cb&&out zq>=2&&qB(ZA back(),out[out zq-2])){bf b=qM(ZA back(zw ZA pop_back zn ZL a=ZA back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zP b.v zv b.v.qm(zw}}}zb cb)stable_sort(out zv out zP qB);zx}

I eg zB ei zB dv zB eh zg J fa zg qe dw(ak&q,zA++eg;J t0=zj;I qA Ze,cnt Ze,rem Ze zT ak t{};z1<=n;i++YK q.a Za zF y<1||y>n zi qA Zf Yr}za x zo x<=n;x++){cnt Zc=I(Zb aS zq)zf rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zM I L=t0,b zg qi(L<n&&(b+=rem[L])<L-t0 zW++L;I bE zg z2<=n YH)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bE||qA Zd<qA[bE]))bE=j;zH bE zi t.a[t0]=bE;cnt[bE]=ZB--rem[V[bE].r];zX V[bE].suc)--cnt Zf;}I at Ze zT zZ{I y=t.a Za zF at Zf||i<V Zf.l||i>V Zf.r zi za v:V Zf.aS)zH at[v]zi at Zf Yr}t.qG()zf ei;fa+=zj-t0;eh+=equal(t.a Zp t.a+n Zp q.a zW zF t.c>B zi++dv;q=t;zx}

qe iQ(ak&q,zA zQ z(n);iota(z zv z zP 1);ZM bf>eF;zH bh(z,eF,qm)Ym p zB at Ze zT for(Z ZL b:eF)za x:b.v){at Zc=++p;q.a[p]=x;}zb p!=n zi zN zK at Zc<Zb l||at Zc>Zb r)F dw(q,qm);zX Zb suc)zb at Zc>=at Zf zi}q.qG zn zx}qs dz(zK n<20)F;ak z zF iQ(z,zj+.028)&&z.c<=B){YN z;qK(zm}}

I main(){read zn af.c=ZR 62;construct(0.)zF n>1){zC 65536 ze gK Za=log((i+.5)/65536.);zC 8&&(!qr||i<2)ze construct(fl()*.25)ZC qr)SP::dz zn zH qr){dB::fB zn construct(0.,qo);zH qr){YN af;gg(br*.8)ZC qr)TwinDebt::observe(zm zH qr){hh::aB(br*.81)ZC qr){YN af;TwinDebt::observe(zm}zH qr)iu::fc(br*.26);zH qr)ip::find(br*.68 zm YN af;Yt zH qr)ew(zj,br,qo)Zi qr YJ+.002<br){iv::fc zn YN ag;Yt hK(Q+n*85000.);J fr=.09;eT zn J bb=zj;ew(bb,bb+(br-bb)*fr,X);fy(br zm}ZL res=qr?ag:af;


zZ printf("%d%c",res.a Za," \n"[i==n]zm
