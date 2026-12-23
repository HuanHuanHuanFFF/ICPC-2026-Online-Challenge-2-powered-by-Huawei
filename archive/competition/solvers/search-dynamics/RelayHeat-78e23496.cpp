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
#define Zd [N]
#define Ze [j]
#define Zf [y]
#define Zg [k]
#define Zh [t]
#define Zi [0]
#define Zj (po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])
#define Zk ;zb
#define Zl [b]
#define Zm [u]
#define Zn ;za
#define Zo zn zb
#define Zp [h]
#define Zq .qD(),
#define Zr a.a
#define Zs =read zn
#define Zt .empty()
#define Zu .suc
#define Zv st.bS->
#define Zw [1]
#define Zx zi za
#define Zy i-1
#define Zz zE!
#define ZA zD<=n/8 zJ za k zo k<256 zg k zr i=j*8+zu k
#define ZB zC=0 zc
#define ZC +1;
#define ZD zj 1,
#define ZE .qj()
#define ZF fill(bR+l,bR+p zT dk)
#define ZG ;zC=
#define ZH -1;
#define ZI zg k
#define ZJ za s zi s<=
#define ZK zA q;i++
#define ZL qn=af;qH zn
#define ZM [z]
#define ZN <-zV S/2
#define ZO .qp()
#define ZP za t zi t
#define ZQ template<
#define ZR long long
#define ZS bitset<N>
#define ZT M x,M y
#define ZU .clear zn
#define ZV =qr;
#define ZW ;ll
#define ZX .aM
#define ZY zm qt
#define ZZ z zi z<2 zg z
#define Z0 st.
#define Z1 dK()&
#define Z2 .emplace_back
#define Z3 qn.
#define Z4 qb qh&
#define Z5 [2]
#define Z6 =[&]
#define Z7 ;qk
#define Z8 {},
#define Z9 zm zb
#define Ya qh&
#define Yb out.
#define Yc i+1
#define Yd beta*zk-250000,zh
#define Ye D>0?
#define Yf ;nth_element
#define Yg ;--
#define Yh 1LL<<
#define Yi make_unique<array<array<iP,2>,N
#define Yj j-1
#define Yk u.b=u.
#define Yl qe<ll>
#define Ym qb zY&
#define Yn k-1
#define Yo ak.a
#define Yp ab::
#define Yq aE zL aE,
#define Yr [a]
#define Ys =qa;
#define Yt ;zD<
#define Yu ;qh
#define Yv ,i,s,j
#define Yw zv zb
#define Yx qt zb
#define Yy ;qf
#define Yz (M i)
#define YA ze M
#define YB a6<qa>(ad,ad+t,ad+u);qt za u
#define YC [d]
#define YD =i;
#define YE ;random^=random
#define YF ;qi
#define YG ,b,
#define YH *aa
#define YI {};
#define YJ z1 zd j
#define YK <=qp zg
#define YL ,0,
#define YM +1.e-13
#define YN zi zB
#define YO zi ll
#define YP p[a+1]
#define YQ n+1-
#define YR bE>0?
#define YS all.b7
#define YT M k
#define YU M j
#define YV +n zT
#define YW *p=zq
#define YX *64+qq
#define YY &&zl
#define YZ +=100.*(exp(ah)-exp(ci))/
#define Y0 zi M
#define Y1 qd M
#define Y2 bO::
#define Y3 >=qp
#define Y4 .ao
#define Y5 za y zi y
#define Y6 qd qm
#define Y7 q.qF=v-bt
#define Y8 q.a
#define Y9 f.qY.
#define Xa db*jitter
#define Xb (1)<<
#line 16 "RelayHeat-pass1.cpp"
#define J return
#define M int
#define X double
#define Y continue
#define qa false
#define qb const
#define qc namespace
#define qd inline
#define qe vector
#define qf bool
#define qg count
#define qh auto
#define qi struct
#define qj value
#define qk while
#define ql push_back
#define qm void
#define qn cur
#define qo static
#define qp end
#define qq __builtin_ctzll
#define qr true
#define qs break
#define qt else
#define qu start
#define qv next
#define qw constexpr
#define qx size
#define qy include
#define qz last
#define qA before
#define qB first
#define qC right
#define qD begin
#define qE second
#define qF rank
#define qG sizeof
#define qH reset
#define qI using
#define qJ left
#define qK release
#define qL unsigned
#define qM prev
#define qN weak
#define qO assess
#define qP hash
#define qQ memcpy
#define qR retain
#define qS uint32_t
#define qT trace
#define qU base
#define qV memset
#define qW clamp
#define qX delta
#define qY move
#define qZ uint64_t
#define za for(M
#define zb if(
#define zc ;i<=n;++i)
#define zd <=n;++
#define ze )J qa;
#define zf ;++i)
#define zg ;++
#define zh min(
#define zi =0;
#define zj =max(
#define zk max(
#define zl cpu()
#define zm );}
#define zn ();
#define zo =1;
#define zp M x=
#define zq qn.a
#define zr ){M
#define zs ;}}
#define zt =0,
#define zu __builtin_ctz(
#define zv ));
#define zw J qr;
#define zx .000002*
#define zy .qx()
#define zz X qp){
#define zA za i zi i<
#define zB za i=1 zc
#define zC za i
#define zD za j zi j
#define zE ;zb
#define zF za j
#define zG za x zo x zd x
#define zH zb!
#define zI ){zb
#define zJ zg j)
#define zK za t zo t zd t
#define zL =zh
#define zM za k zi k
#define zN .set(
#define zO zl>=qp ze
#define zP ={};
#define zQ za y:V
#define zR qb ag&a
#define zS +1)
#define zT +1,
#define zU )Y;
#define zV ac::
#define zW )qs;
#define zX k,M h,M b,M e
#define zY qe<M>
#define zZ zC zo i
#define z1 zF zo j
#line 16 "RelayHeat-short.cpp"
qI qc std;qI ll=ZR;qw M N=508;X bI=4.52;qd X zl{J clock()*(1./CLOCKS_PER_SEC zm qc hG{char eV[1<<16];zp 0,y zi Y1 qv(zI x>=y){x zi y=(M)fread(eV,1,qG eV,stdin)Zz y)J 0;}J eV[x++];}ll read(qf f=qa zr c=qv zn qk(c<=32&&c)c=qv zn ll a zi qk(c>='0'&&c<='9'){a=a*10+c-'0';c=qv(Z9 f zr k=1000;a*=k zE c=='.'){c=qv zn qk(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qv(zm}}J a zs qZ cq=14536031621304249141ULL;qd qS dK(){cq^=cq<<7;cq^=cq>>9;J(qS)cq;}Y1 aQ(M n){J M((qZ(dK())*n)>>32 zm qd X fI(){J(dK()+.5)*0x1p-32;}qi aT{M g,e;};qd aT operator+(aT a,aT b){J{a.g+b.g,a.e+b.e};}qd aT operator-(aT a,aT b){J{a.g-b.g,a.e-b.e};}qi eG{M l,r,o,p;zY aM,suc;};M n,m ZW B,cU;X bC;eG V Zd;M Q;aT E Zd Zd;M ct Zd,nt;ZS cV Zd,aP Zd;M dl Zd YF ag{M a Zd zP ll c Y0 g zt e zi qm qO(){c=cU;g=Q;e YO o YN{zp a Za;c+=o*Zb p;o+=Zb o;aT s=E[a[Zy]]Zc;g+=s.g;e+=s.e zs X qj()qb{J(g==0&&n>1?-60.:log((X)zk g,1)))-c*bC-zx e zs qn,af,ak;X ah=-1e60 Yy aj Ys qm read(){qI hG::read;n Zs ll L Zs B Zs bC=1./B;zB{Q+=read(1);eG&h=V Za;h.o Zs h.p Zs cU+=L*h.p+read()*h.o;}zB YJ)E Za Ze.g=read(1);zB YJ)E Za Ze.e=read(1);m Zs zZ<=m zf{M u=read(),v Zs V Zm Zu.ql(v);V[v]ZX.ql(u zm M cnt Zd;zB{V Za.l Zs V Za.r Zs zH(cnt Za=(M)V Za ZX zy))ct[nt++]YD}zA n zf{zp ct Za;Zb l zj Zb l,1+(M)cV Zc.qg(zv zQ Zc Zu){V Zf.l zj V Zf.l,Zb l zS;cV Zf|=cV Zc;cV Zf Zc=qr Zz--cnt Zf)ct[nt++]=y zs
zC=n ZH i>=0 Yg i){zp ct Za;Zb r zL Zb r,n-(M)aP Zc.qg(zv zQ Zc ZX){V Zf.r zL V Zf.r,Zb r-1);aP Zf|=aP Zc;aP Zf Zc ZV}++dl[Zb r]zs qm qR(){zb Z3 c<ak.c)ak=qn zE Z3 c<=B){X v=Z3 qj Zo v>ah){aj ZV af=qn;ah=v zs}qc dM{qi jy{M u,dZ ZW fe;}YF Cut{qe<jy>eL[N+2];M fk[N+2],bU[N+2],q[N+2];qo qw M S zt T=N;qm eK(ZT,ll aE){eL Zc.ql({y,M(eL Zf zy),aE});eL Zf.ql({x,M(eL Zc zy)-1,0}zm qf bfs(){qV(fk YL qG fk);fk Zi zo q Zi Y0 h zt t zo qk(h<t){zp q[h++];for(Ya a:eL Zc)zb a.fe>0&&!fk[a.u])fk[a.u]=fk Zc zT q[t++]=a.u;}J fk[T];}ll push(M x,ll aE){zb x==T)J aE Zn&k=bU Zc;k<(M)eL Zc zy ZI){jy&a=eL Zc Zg zE a.fe>0&&fk[a.u]==fk Zc zS{ll z=push(a.u,zh aE,a.fe Yw z>0){a.fe-=z;eL[a.u][a.dZ].fe+=z;J z zs}fk Zc zi J 0;}qm d0(){qk(bfs()){qV(bU YL qG bU)Z7(push(S,Yh 60)>0){}}}};Cut gC;M c4 Zd,cT;X pr Zd;qm fD(Ym s){ll O zt P=0 zg cT Zn x:s)O+=Zb o,P+=Zb p,c4 Zc=cT,gC.eL Zc.clear Zo s zy>1){gC.eL Zi ZU gC.eL Zd ZU za x:s){ll z=Zb p*O-Zb o*P Zk z>0)gC.eK(0,x,z);Yx z<0)gC.eK(x,N,-z);zQ Zc ZX)zb c4 Zf==cT)gC.eK(x,y,Yh 58 zm gC.d0 zn zY a,b Zn x:s)(gC.fk Zc?a:b).ql(x);zH a Zt&&!b Zt){fD(a);fD(b);J zs X f=5.*P/(O+5.*P)Zn x:s)pr Zc=f;}qm fV(){zY all(n);iota(all Zq all ZO,1);fD(all zm}qf jp(M l,M r,zz YT=r-l+1 zE k<2||k>20 YA id Zd=Z8 pr[21]=Z8 ok[21]zP M a[21];zA k zf{zp zq[l+i];a Za=x;id Zc=1<<i;}zA k zf{zp a Za;zQ Zc ZX)pr Za|=id Zf Yt k zJ zb l+j>=Zb l&&l+j<=Zb r)ok Ze|=1<<i;}
qb M L=1<<k;qw ll gB=Yh 61;qo ll f[1<<20];qo M ga[1<<20];qo qL char f2[1<<20];fill(f zT f+L,gB);f Zi zi ga Zi Zx s zi s<L-1 zg s)zb f[s]!=gB zI(s&8191)==0 YY>qp YA v=ok[__builtin_popcount(s)]&~s Z7(v zr j=zu v);v&=v-1 zE pr Ze&~s zU M t=s|(1<<j);eG&h=V[a Ze]ZW g=f[s]+ll(ga[s])*h.p zE g<f Zh){f Zh=g;ga Zh=ga[s]+h.o;f2 Zh=j zs}zb f[L-1]==gB YA z=L-1 ZG r;i>=l Yg i zr j=f2 ZM;z^=1<<j;zq Za=a Ze;}zw}qm gK(X qp zr hf zt l zo zZ<=n YY<qp zf{hf zj hf,V[zq Za].r)Zk hf==i){jp(l,i,qp);l=Yc zs Z3 qO zn qR(zm qc bH{qI Bits=ZS;qI U=qZ YF Lot{U free[8]Z8 aI Y0 qv Zd,qM Zd,high zt aZ zt qF zi qm open(){qv Zi zo zK){qv Zh=t ZC qM Zh=t ZH M q=t>>6;free[q]|=U Xb(t&63);aI|=U Xb q;}qM[n+1]=n;}qm put(M x){M q=x>>6;U az=free[q]&(~U(0)<<(x&63 zv zH az){U mask=aI&(~U(0)<<(q+1 zv zH mask){high=n ZC J;}q=qq(mask);az=free[q];}YU=q YX(az);free[q]^=az&-az Zz free[q])aI^=U Xb q;high zj high,j)zE j<=aZ){--qF zE j==aZ)aZ=qM Ze;}qv[qM Ze]=qv Ze;qM[qv Ze]=qM Ze;}M qu(M d zI d<=0)J 1 Z7(qF<d)++qF,aZ=qv[aZ]Z7(qF>d)--qF,aZ=qM[aZ];J aZ+1 zs;Bits bv(qb M*fi,YT zI k<1||k>n)J YI M l=1,r=YQ k;Bits ig,aM,dH;zA k zf{zp fi Za zE ig Zc||aM Zc)J YI l zj l,Zb l-i);r zL r,Zb r-i)zE l>r)J YI ig zN x);aM|=cV Zc;dH|=aP Zc;}aM&=~ig;dH&=~ig zE(aM&dH).any())J YI M bh Zd Z8 link Zd YI zB zH ig Za zI aM Za)l zj l,V Za.l zS zE dH Za)r zL r,V Za.r-k);M d=aM Za?1:V Za.r;link Za=bh YC;bh YC YD}zb l>r)J YI Lot p;p.open zn M m zt qX Zd{}Zn b zo b zd b){
zF=bh Zl;j;j=link Ze){p.put(dH Ze?n+1:V Ze.l)zg m;}M h=b-k+1 Zz m||p.high<h zU
#line 77 "RelayHeat-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zi t<=r zg t){v+=qX Zh Zz v&&t>=l)ans zN t zm J ans zs qc hD{qw M K=20;qI U=qL;M qJ Zd,qC Zd,cR Zd Zd,br Zd[K],bj Zd[K],aB Zd,cZ Zd ZW au,eR,cG;M width Yy gn(zz zB{zH(i&31)YY>qp ze qh bv=bH::bv(&i,1)zE bv.none()YA a=1,b=n Z7(!bv Yr)++a Z7(!bv Zl)--b;qJ Za=a;qC Za=b;}fill(dl,dl YV 0);zB{V Za.l=qJ Za;V Za.r=qC Za zg dl[qC Za];}zw}ll eb[K]Z5[1024];qd ll at(M s,M c,YU){J cR[br[s][c]][br[s]Ze];}qf bc(zz width Y0 id Zd=Z8 qU Zd=Z8 used zi fill(aB,aB YV 0);fill(cZ,cZ YV 0);zK){zG)zb Zb l==t zr h=zu~U(used Yw h==K){width=K ZC J qa;}width zj width,h zS;id Zc=h;used|=1<<h;zF=t;j<=Zb r zJ br Ze Zp=x;cZ[Zb r]|=1<<h;}aB Zh=used;used^=cZ Zh;}zb zl>qp||!width ze ll lower=cU;zB z1<i zJ{M u=V Za.o*V Ze.p,v=V Ze.o*V Za.p;M af=(aP Za Ze||V Za.r<=V Ze.l)?u:(aP Ze Za||V Ze.r<=V Za.l)?v:zh u,v);lower+=af;cR Za Ze zj 0,u-af);cR Ze Za zj 0,v-af Z9 lower>B ze qb M qx=1<<width,az=width/2,lo=1<<az,hi=qx>>az;M cy[K+1]=Z8 be zt fY zi zY key(qx)Yt qx zJ key Ze=cy[__builtin_popcount(j)]++;zK){fY+=__builtin_popcount(cZ Zh);qU Zh=be;be+=cy[t-fY];}zb zl>qp ze qw ll gB=Yh 61;qe<qL char>dS(be);Yl al[]={Yl(qx,gB),Yl(qx,gB)};zY aI Z5;al Zi Zi=lower;aI Zi.ql(0);zK zI zl>qp YA a=(t-1)&1,b=1-a;aI Zl ZU ll constant[K]Zn h zi h<width zg h)zb aB Zh>>h&1){zp br Zh Zp,q zi zQ Zc ZX)zb V Zf.r>=t)q|=1<<id Zf;bj Zh Zp=q ZW z zi YJ)zb V Ze.r>=t)z+=cR Zc Ze;constant Zp=z;z1<lo zJ eb Zp Zi Ze=eb Zp Zi[j&(Yj)]+at(t,h,zu j zv
z1<hi zJ eb Zp Zw Ze=eb Zp Zw[j&(Yj)]+at(t,h,az+zu j)zm za s:aI Yr){zH(++au&8191)YY>qp ze ll qj=al Yr[s];al Yr[s]=gB;M ai=aB Zh&~s,cO=ai&cZ Zh zE cO zI cO&(cO-1)zU ai=cO;}qk(ai){M h=zu ai);ai&=ai-1 zE bj Zh Zp&~s zU M qv=(s|(1<<h))&~cZ Zh zg eR ZW v=qj+constant Zp-eb Zp Zi[s&(lo-1)]-eb Zp Zw[s>>az]zE v>B){++cG;Y;}zb v>=al Zl[qv]zU zb al Zl[qv]==gB)aI Zl.ql(qv);al Zl[qv]=v;dS[qU Zh+key[qv]]=h zs zb aI Zl Zt ze}ag q=qn;M s zi zC=n;i Yg i zr h=dS[qU Za+key[s]];Y8 Za=br Za Zp;s=(s|cZ Za)^(1<<h zm q.qO Zo s||q.c!=al[n&1]Zi||q.c>B YA qF Zd zP zB{zp Y8 Za Zz x||x>n||qF Zc||Zb l>i||Zb r<i ze zQ Zc ZX)zH qF Zf ze qF Zc YD}qn=q;qR zn zw}qm aF(zz zH gn(qp))J;qn=ak;gK(qp)Zz aj)bc(qp zm}X a4 Zd;qm construct(X bL,qf iso=qa zr cnt Zd,rem Zd zP X iN Zd ZW O Zd,P Zd ZG n ZH i>=0 Yg i){zp ct Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aM.qx zn Ya s=Zb suc Zk s zy>1)sort(s Zq s ZO,[&](M i,YU){J O Za*P Ze<O Ze*P Za;})Zn y:s)zb V Zf ZX zy==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a4 Zc=iN Zc=5.*P Zc/(O Zc+5.*P Zc)+bL*(fI()-.5)zE iso)iN Zc=dM::pr Zc+bL*(fI()-.5);rem Zc=dl Zc;}zK zr aw=t,q zi qk(aw<n&&(q+=rem[aw])<aw-t zS++aw;X key=-1.e80;M x zi YJ)zH cnt Ze&&V Ze.l<=t&&V Ze.r<=aw&&iN Ze>key){x=j;key=iN Ze;}
#line 118 "RelayHeat-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
M ix Zd,po Zd,pp Zd,bq Zd,a5 Zd;M sl Zd,sr Zd;aT cL Zd;M gL Zd;Y1 le(M x){M v=bq Zc zE v)J v;v=Zb l;zQ Zc ZX)v zj v,ix Zf zS;J bq Zc=v;}Y1 ri(M x){M v=a5 Zc zE v)J v;v=Zb r;zQ Zc Zu)v zL v,ix Zf-1);J a5 Zc=v;}Y6 bu(M l,M r,qf qH=qa zr*a=zq ZG l;i<=r zf{zp a Za;eG&h=V Zc;ix Zc YD po Za=po[Zy]+h.o;pp Za=pp[Zy]+h.p;sl Za=i-h.l;sr Za=h.r-i;cL[Zy]=E[a[Zy]]Zc;zH qH){za u:h ZX)a5 Zm Zx u:h Zu)bq Zm zi}}cL[r]=E[a[r]][a[r+1]];}qm qH(){qV(bq YL qG bq);qV(a5 YL qG a5);bu(1,n,qr zm qd qf shift(M b,M c,M d){zH d)zw M*z=d>0?sr:sl;M h=abs(d);zF=b ZC j<=c zJ zb z Ze<h ze zw}qd qf jJ(M a,M b,M d){zb b==a zS J ri(zq Zl)>=d ZG b;i>a Yg i zI sr Za<d-b ze zF:V[zq Za]Zu)zb ix Ze>b&&ix Ze<=d ze}zw}qd qf dZ(M a,M c,M d){zb c+1==d)J le(zq YC)<=a ZC zC=c ZC i<=d zf{zb sl Za<c-a ze zF:V[zq Za]ZX)zb ix Ze>a&&ix Ze<=c ze}zw}qi cj{M a YG c,d ZW dc;aT dx;qd qf ok()qb{zb b==c zI b-a<=d-c)J jJ(a YG d)&&shift(c,d,a-b);J dZ(a,c,d)&&shift(a YG d-c zm J jJ(a YG d)&&dZ(a,c,d)&&shift(b,c,d-c-(b-a)zm Y6 f0(zr YW zE b==c){dx=E[p Yr][p[b+1]]+E[p Zl][p[d+1]]+E[p YC][YP]-cL Yr-cL Zl-cL YC;dc=ll Zj*(pp YC-pp Zl ZY{dx=E[p Yr][p[c+1]]+E[p YC][p[b+1]]+E[p[c]][YP]+E[p Zl][p[d+1]]-cL Yr-cL Zl-cL[c]-cL YC;dc=ll Zj*(pp YC-pp Zl)+ll(po YC-po[c])*(pp[c]-pp Zl)-ll(po[c]-po Zl)*(pp YC-pp[c]zm}Y6 apply(zr YW;zp b-a,y=c-b,z=d-c;
zH y zI x<=z){qQ(gL,p+a zT x*4);memmove(p+a zT p+b zT z*4);qQ(p+a+z zT gL,x*4 ZY{qQ(gL,p+b zT z*4);memmove(p+a+z zT p+a zT x*4);qQ(p+a zT gL,z*4 zm}Yx x==z){zZ<=x zf swap(p[a+i],p[c+i]ZY{qQ(gL,p+a zT x*4);qQ(gL+x,p+c zT z*4);memmove(p+a+z zT p+b zT y*4);qQ(p+a zT gL+x,z*4);qQ(p+c+z-x zT gL,x*4 zm Z3 g+=dx.g;Z3 e+=dx.e;Z3 c+=dc zE y&&x==z){M u=po Zl,v=pp Zl;bu(a zT b);u=po Zl-u;v=pp Zl-v Zn k=b ZC k<=c ZI){po Zg+=u;pp Zg+=v;}bu(c zT d);}qt bu(a zT d zm};X aa zo M gq Zd,hu Zd Zd;qm h6(X aq){X s zt s2 Y0 qg YN{qh h Z6(YU){J E Za Ze.g-aq*zx E Za Ze.e;};M t zi YJ)zb i!=j&&!cV Za Ze&&V Za.l+1<=V Ze.r&&V Ze.l<=V Za.r zS{zb aP Za Ze&&(aP Za&cV Ze).any()zU hu Za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qg;}sort(hu Za,hu Za+t,[&](ZT){J h(x)>h(y zm);gq Za=t;}zb qg)aa zj 50.,sqrt(zk 0.,s2/qg-(s/qg)*(s/qg)))zm Y1 cY(M h zr t=Z1 7 Zk t<2)J h zE t<5)J zh h,12)zE t==5)J zh h,4);J 1+aQ(h zm Y1 length(){J 1+zu(Z1 0x3fff)|0x4000 zm qd qf ea(cj&u,M cn){M i=1+aQ(n),x=zq Za zE cn<4){qf iX=Z1 1;M h=iX?ri(x)-i:i-le(x)zE h<1 YA j=1+aQ(cY(h Yw iX){u.a=Zy;Yk c YD u.d=i+j;}qt{u.a=i-j ZH Yk c=Zy;u.d YD}zb cn>=2&&j>1){zb iX)u.c=u.d ZH qt Yk a+1 zs Yx cn<8 zI i==n YA j=Yc+aQ(cY(n-i zv u.a=Zy;u.d=j Zk cn<6 zI Z1 1)u.c=u.b zL i+length()-1,Yj);qt Yk c zj i,j-length()ZY{M l=length(),r=(Z1 1)?l:length Zo l+r>j-Yc ze Yk a+l;u.c=u.d-r zs qt{YT=gq Zc Zz k YA v=hu Zc[aQ(zh k,8+aQ(48)))];YU=ix[v]zE Yc==j ze
M t=length Zo Yc<j zI Z1 1){u.a YD Yk c=j ZH u.d zL n,j+t-1 ZY{u.a zj 0,i-t);Yk c YD u.d=Yj zs qt{u.a=j ZH u.d YD Yk c=(Z1 1)?zh Zy,j+t-1):zk j,i-t zm}zw}ll iD zt h4 zt fO zi X f4[65536];qm cD(X qu,X cr,qf al){zH(cr>qu))J;X dT=al?2.5e8:aa*.65;X fH=al?4e4:aa*.038 Zn hP zi zg hP){X f=(zl-qu)/(cr-qu)Zz(f<1.)zW X T=dT*pow(fH/dT,f);zM<4096 ZI){cj v zg iD Zz ea(v,aQ(al?8:12))||!v.ok())Y zg h4;v.f0 zn zH al&&Z3 c+v.dc>B zU X dy=al?-X(v.dc):v.dx.g-zk Z3 g,1000)*(zx v.dx.e+v.dc*bC)Zk dy<0&&dy<T*f4[Z1 65535]zU v.apply()zg fO;qR Zo al&&aj)J zs}alignas(64)M W Zd Zd,aV Zd;X aq;qc hJ{M lo Zd,hi Zd,k0 Zd,qX Zd Zd ZW y0 Zd Zd;qm load(){za x zo x<=n;x++zr a zt b YO z zi zZ<=n;i++)zb i!=x zr c=V Za.o*Zb p,d=Zb o*V Za.p Zk cV Zc Za||V Za.r<=Zb l){++a;}qt zH aP Zc Za&&Zb r>V Za.l){qX Zc[b++]=c-d;z+=zk 0,d-c zm}k0 Zc=a;lo Zc zj a,Zb l-1);hi Zc zL a+b,Zb r-1);sort(qX Zc,qX Zc+b);y0 Zc Yr=z Zn t zi t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+qX Zc Zh zs ll iW(ZT){M a zj lo Zc,lo Zf-1),b zL hi Zc,hi Zf-1)zE a>b)J Yh 55 Z7(a<b zr t=(a+b)/2 Zk qX Zc[t-k0 Zc]+qX Zf[t+1-k0 Zf]<0)a=t ZC qt b=t;}M d=aP Zc Zf||Zb r<=V Zf.l?0:zk 0,Zb o*V Zf.p-V Zf.o*Zb p);J max<ll>(d,y0 Zc Yr+y0 Zf[a+1]-d zm}M wk Zd Zd;qm hZ(){aq zj Z3 g,1);M u Zd=Z8 v Zd zP qo qf good Zd Zd;zG)ZP<gq Zc zg t)good Zc[hu Zc Zh]=qr Zn x zi x zd x)Y5 zd y)W Zc Zf=E Zc Zf.g-lround(zx aq*E Zc Zf.e);hJ::load zn za x zo x<=n;x++)zD<gq Zc;j++zr y=hu Zc Ze;
wk Zc Zf=lround(zh aa*.47,hJ::iW(x,y)*(aq*bC*.22)zv W Zc Zf-=wk Zc Zf;}za it zi it<3 zg it){zG zr a Zd,t Zx y zo y zd y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zk t zr h zL 3,(t-1)/5)Yf(a,a+h,a+t,greater<M>(zv u Zc=a Zp zs za y zo y zd y zr a Zd,t zi zG)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zk t zr h zL 3,(t-1)/5)Yf(a,a+h,a+t,greater<M>(zv v Zf=a Zp zs}u Zi=-accumulate(v zT v YV 0)/n;v Zi=-accumulate(u zT u YV 0)/n Zn x zi x zd x)Y5 zd y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float bL[8192];qd X jitter(){qS u=dK(),j=u&4095 zE j==4095)j=4096+((u>>12)&4095);J bL Ze;}ZR eW,d9,imps,aC;M d7[11]Zd,f6=760,fF=97,i4 zo

qm fh(){za h zi h<=10 zg h)zG)d7 Zp Zc=h==10?n:zh n,2+M(f6*(.22+h*.17)/x)zm M dN=1,fP=645,aH zt eN=5;X eO=.16,gT=.395 ZW eM zt eP zt eQ zi qi Arm{M floor Zd,qv Zd,f7 Zd,ok Zd;}fQ,gU;qc bO{M dE=7,span=99,capacity=3;X bG=.85,cN=.10,dC=0.,a7=.95 ZW e7,fw,i7,eA,gf YF hE{M qg zt x[3],y[3];M bU(YU=0)qb{J j>=qg?-1:ix[x Ze];}M dw(YU=0)qb{J j>=qg?0:zk 0,-W[x Ze][y Ze]zm X hd()qb{qh v Z6 Yz{J qW(dw(i)-cN YH,0.,a7 YH zm;J bG*v(0 zm qf apply(qb cj&q,M&p zr*a=zq;M r[7],m zt qM=ZH qh key Z6(YU){J aV[a Ze];};zA qg zf{M z=ix[x Za]zE a[z+1]==y Za){++i7;r[m++]=z zE qM<0)qM=z;}qt++eA;}qf a8=qM>=0&&key(qM)+dC YH<zh 0,key(p Yw a8){++fw;p=qM;}r[m++]=Y8;r[m++]=q.d;r[m++]=Y8+q.d-q.b zE q.b!=q.c)r[m++]=Y8+q.d-q.c;qg zi zA m zf{M z=r Za,v=key(z)zE z==p||v>=-cN YH zU YU=qg zE j==capacity&&aV[x[Yj]]<=v zU zb j==capacity)--j;qt++qg Z7(j&&aV[x[Yj]]>v){x Ze=x[Yj];y Ze=y[Yj]Yg j;}x Ze=a ZM;y Ze=a[z+1]zg e7;}J a8 zs;}qc ac{qw M S=1<<23;M bQ,ik Z5={51,51},bm Z5;X hm Z5={.30,.08};Y1 code(M x){J(S/2-x)>>23;}Y1 jB Yz{J i!=bQ;}Y1 h5(M&a,M&b,M&c,M&d,M m zr r=code(m),aB=jB(r)Zz bm[aB])J-1 Zk m==a)a+=r*S;Yx m==b)b+=r*S;Yx m==c)c+=r*S;qt d+=r*S;J aB;}qi hC{M*where,qA;}YF hA{hC a[512];M used zi qm c4(M&x,M d){a[used++]={&x,x};x+=d;}qm iG(M b=0){qk(used>b){qh[p,v]=a[--used];*p=v zs qm dH(M&x zI x<-S/2 zr r=code(x),k=jB(r);c4(x,r*S);c4(bm Zg,-1 zm}};}qi eH{M f[3],g[3],hb;X bp=0.,bn=0.,dV,aE Yy as;qm cQ(qb Y2 hE&wait,qf ju,YT=0){
hb=wait.qg;zA 3 zf{f Za=wait.bU(i);g Za zL 250000,wait.dw(i)zm as=(Y2 dE&2)&&(Y2 span<0?hb||k<-1-Y2 span:k<Y2 span);bn=ju?Y2 bG:0.;dV=Y2 cN YH;aE=Y2 a7 YH;bp=beta*zk g Zi+bn*qW(g Zw-dV,0.,aE),bn*aE)+.01;}qd X eK(M a,M b,M c,M d,ZT,M z,M t=0 zr qM Z5=Z8 s zi zA hb&&s<2 zf{M h=f Za zE h!=a&&h!=b&&h!=c&&h!=d)qM[s++]=g Za;}YU zL x,y),k zL z,t),l zj j,k),m zL zk x,y),zk z,t zv M h9=qW(-zh j,k)YL 250000),ju=qW(-zh l,m)YL 250000);M p zj{ju,zh qM Zi,h9),qM Zw});J beta*(zk 0,qM Zi-h9)+bn*qW(p-dV,0.,aE)zm M ad;X beta,db,dR;X ap,qE;cj qY,bf;M qv,aG;Y6 gD(X h,M a,M b,M c,M d,M nx){zb h>ap){qE=ap;bf=qY;aG=qv;ap=h;qY.a=a;qY.b=b;qY.c=c;qY.d=d;qv=nx;}qt{qE=h;bf.a=a;bf.b=b;bf.c=c;bf.d=d;aG=nx zs ZQ qf reverse>Y6 a6(M a,M b,M d){++aC;M YW;zp W[p Yr][p[b+1]],y=W[p Zl][p[d+1]],z=W[p YC][YP];M qN zL x,zh y,z)),aD=-1 zE qN ZN){M jx zi aD=zV h5(x,y,z,jx,qN);qN zL x,zh y,z Yw aD<0||qN ZN)J;}ll dc=ll Zj*(pp YC-pp Zl)zE Z3 c+dc>B)J;X h=x+y+z-aV[p Yr]-aV[p Zl]-aV[p YC]-Yd 0,qN))-dR*dc+Xa Zo aD>=0)h-=zV hm[aD]YH zE as&&h>qE-bp)h+=eK(a YG b,d,x,y,z)Zk h>qE)gD(h,a YG b,d,qN==x?a:qN==y?d:a+d-b zm ZQ qf reverse>Y6 e6(M i,YU){++aC;M YW;zp W[p[Zy]][p Ze],y=W[p Ze][p[Yc]];M z=W[p[Yj]][p Za],t=W[p Za][p[j+1]];M qN zL zh x,y),zh z,t)),aD=-1 zE qN ZN){aD=zV h5(x,y,z,t,qN);qN zL zh x,y),zh z,t Yw aD<0||qN ZN)J;}
ll dc=ll(po Ze-po Za)*(pp Za-pp[Zy])-ll(po Za-po[Zy])*(pp Ze-pp Za)+ll(po Ze-po[Yj])*(pp[Yj]-pp Za)-ll(po[Yj]-po Za)*(pp Ze-pp[Yj])zE Z3 c+dc>B)J;X h=x+y+z+t-aV[p[Zy]]-aV[p Za]-aV[p[Yj]]-aV[p Ze]-Yd 0,qN))-dR*dc+Xa Zo aD>=0)h-=zV hm[aD]YH zE as&&h>qE-bp)h+=eK(Zy,i,Yj,j,x,y,z,t)Zk h>qE)gD(h,Zy,i,Yj,j,qN==x?Zy:qN==y?i:qN==z?Yj:j zm ZQ M bE>Y1 gA(Arm&f,qb M*aw,M iB){qb zp YR ad:n-ad,qz=n-x;M YW;M im Zd,eT Zd,cA Zd,in Zd;M gM=n,g5=n,f7=n Zn t zo t<=qz zg t zr i=x+t,j=YR i:YQ i;M a=YR i:n-i,b=ad;M jo=YR W[p Zl][YP]:W[p Yr][p[b+1]];M bh=YR W[p Yr][p[b+1]]:W[p Zl][YP];f.ok Zh=jo-(aV[p Yr]/2)>=iB;in Zh=bh-(aV[p Yr]/2)>=iB;M qJ=YR sl Ze:sr Ze,qC=YR sr Ze:sl Ze;im Zh=gM zL gM,qC);f.floor Zh=g5 zL g5,qJ);M z=qJ Zn y:(YR V[p Ze]ZX:V[p Ze]Zu)){M s=(YR ix Zf:YQ ix Zf)-x zE s>0)z zL z,s-1);Yx bE<0)f7 zL f7,-s zm eT Zh=z Zk bE<0)f.f7 Zh zL f7,g5 zm M ct zt iA=qz zT qv=qz zT qg Y0 b5 Zd Zn t=qz;t>=1 Yg t){f.qv Zh=qv zE f.ok Zh)qv=t;b5 Zh=iA zE in Zh)iA=t;}f.qv Zi=qv Zn t=qz ZH t>=1 Yg t){zb eT[t+1]<t)cA[ct++]=t ZC qk(ct&&eT[cA[ct-1]]>=t)--ct;M qp zL t+zh im Zh,aw Zh),ct?cA[ct-1]-1:qz);qg+=qp-t zE f.ok Zh){zb bE>0)za u=t ZC u YK u)YB=t ZC u YK u)a6<qr>(ad-u,ad-t,ad ZY{zb bE>0)za u=b5 Zh;u<=qp;u=b5 Zm)YB=b5 Zh;u<=qp;u=b5 Zm)a6<qr>(ad-u,ad-t,ad zm}J qg;}Y6 fa(qb M*aw zr iB=M(-aa*(eO+fI()*(gT-eO)zv
++eM ZW qA=aC;M qg=gA<1>(fQ,aw,iB);qg+=gA<-1>(gU,aw,iB);M aE=n-ad Zn t zo t<=ad zg t){Yq gU.f7 Zh)Z7(aE&&fQ.floor[aE]<t)--aE Zz aE zW M qp zL aw Zh,aE);qg+=qp zE gU.ok Zh){za u zo u YK u)a6<qa>(ad-t,ad,ad+u ZY za u=fQ.qv Zi;u<=qp;u=fQ.qv Zm)a6<qa>(ad-t,ad,ad+u zm aH=(aH*15+qg)/16;eP+=aC-qA;eQ+=qg;}qm scan(){qE=ap=-1e100;qb M*aw=d7[aQ(1000)<i4?10:aQ(10)];qb zp ad;M YW zE aQ(100)<fF){zC ZD x);i<=zh x zT n)zf{M l=le(p Za),r=ri(p Za);zF=l;j<=r zJ{zb j<Zy zI ri(p Ze)<i zU e6<qr>(j,i Z9 j>Yc zI le(p Ze)>i zU e6<qa>(i,j zm}}}zb dN==2||(dN&&aH>=fP&&aQ(100)>=eN)){fa(aw);J;}ll f2=aC;M aE=n Zn b=x ZC b<n zg b){Yq sr Zl)Zz aE zW M qp zL b+zh aE,aw[b-x]),n)Zk le(p[b+1])>x zS Y;a6<qa>(x YG b zS Zn d=b+2;d YK d zI sl YC<b-x zW qf bad Ys zF:V[p YC]ZX)zb ix Ze>x&&ix Ze<=b){bad ZV qs;}zb bad zW a6<qa>(x YG d zm}aE=n Zn b=x ZH b>0 Yg b){Yq sl[b+1])Zz aE zW M beg zj b-zh aE,aw[x-b]),0)zE ri(p Zl)<x zU a6<qr>(b-1 YG x)Zn a=b-2;a>=beg Yg a zI sr[a+1]<x-b zW qf bad Ys zF:V[YP]Zu)zb ix Ze>b&&ix Ze<=x){bad ZV qs;}zb bad zW a6<qr>(a YG x zm}aE=n Zn a=x ZH a>=0 Yg a){Yq sr[a+1]);zF:V[YP]Zu)zb ix Ze>x)Yq ix Ze-x-1)Zz aE zW M qp zL n,x+zh aE,aw[x-a]zv za d=x ZC d YK d zI sl YC<x-a zW a6<qa>(a,x,d zm}aH=(15*aH+M(aC-f2))/16 zs;M cg=36,et=9,dd=6 ZW ek zt ej zt du Y0 bl=3,dJ=100 ZW io,il,hg,rok;ZQ M D>qf cw(eH&f,qb cj*aF=nullptr){qb zp Ye f.ad:n-f.ad;M YW;
qh aB=[]Yz{J Ye i:YQ i;}Yu node Z6 Yz{J p[aB(i)];}Yu aq Z6(M i,YU){J Ye W[p Za][p[j+1]]:W[p[n-j]][p[n-Yc]];}Yu rm=[]Yz{J Ye sr Za:sl[YQ i];}Yu lm=[]Yz{J Ye sl Za:sr[YQ i];}YF hB{M a,c,v,w;X key;};hB dB[10];M qg zi qh ct Z6(M a,M c){zH rm(a zS)J Zk Ye le(p[c+1])>a+1:ri(p[n-c])<n-a)J;M v=aq(a,c),w=aq(c,a)zE aF zr qN zL v,w)Zk qN>=-zV S/2||zV code(qN)!=zV bQ||!zV bm Zi)J;qN==v?v+=zV bQ*zV S:w+=zV bQ*zV S zE zh v,w)ZN)J;dB[qg++]={a,c,v,w,0.};J;}zb zh v,w)ZN)J;X key=v+w-aq(a,a)-aq(c,c)-f.beta*zh 0,zh v,w))*.83+f.Xa Zo qg==dd&&key<=dB[qg-1].key)J;M di=qg<dd?qg++:qg ZH qk(di&&dB[di-1].key<key){dB[di]=dB[di-1]Yg di;}dB[di]={a,c,v,w,key};}zE aF){++io;M h[]={aF->a,aF->a+aF->d-aF->b,aF->d}Yt 3 zJ za k=j ZC k<3 ZI){M a=Ye h Ze:n-h Zg,c=Ye h Zg:n-h Ze zE(bl==3||x==a||x==c)&&c>=a+2&&c<n)ct(a,c zm}Yx x<n){za c=x+2;c<n zg c)ct(x,c)Zn a zi a<x-1 zg a)ct(a,x zm M ml Zd,mr Zd Yy gv=qa Zn u zi u<qg zg u){++ej Yu[a,c,v,w,ignore]=dB Zm;M dj=c-a,ho=a,hi=c Zn d=c ZC d<=zh n,c+cg)zg d){zb lm(d)<dj zW qf bad=qa zE d>c zS za y:(Ye V[node(d)]ZX:V[node(d)]Zu)){M t=aB(ix Zf)zE t>a&&t<=c){bad ZV qs zs zb bad zW hi=d;}zb hi==c zU ml[c]=mr[c]=n ZG c ZH i>a Yg i){ml Za zL ml[Yc],lm(Yc zv mr Za zL mr[Yc],rm(i zS zm M dA=n;M ox=Ye po[c]-po Yr:po[n-a]-po[n-c];M px=Ye pp[c]-pp Yr:pp[n-a]-pp[n-c]Zn b=a ZC b<=zh c-1,a+cg)zg b){dA zL dA,rm(b zv zH dA zW
za y:(Ye V[node(b)]Zu:V[node(b)]ZX)zr t=aB(ix Zf)zE t<=c)ho zj ho,t Z9 ho>b zU M qp zL{hi,b+dA,b+dj+mr Zl})Zn d zj c zT b+dj-ml Zl);d YK d zI b==a+1&&d==c zS Y;++du;hg+=aF!=nullptr;M oy=Ye po YC-po Zl:po[n-b]-po[n-d];M py=Ye pp YC-pp Zl:pp[n-b]-pp[n-d]ZW dc=D*(ll(px)*oy-ll(ox)*py)zE Z3 c+dc>B zU M m=aq(b,d),t=aq(d,b);M qN zL zh v,w),zh m,t Yw qN ZN zU X z=v+w+m+t-aq(a,a)-aq(b,b)-aq(c,c)-aq(d,d)-f.dR*dc-f.Yd qN,0))+f.Xa Zo aF){++rok;z-=zV hm Zi YH;}zb f.as&&z>f.ap-f.bp)z+=Ye f.eK(a YG c,d,v,w,m,t):f.eK(n-d,n-c,n-b,n-a,v,w,m,t)zE z>f.ap){f.bf=f.qY;f.aG=f.qv;f.qE=f.ap;f.ap=z;gv=qr Zk D>0){Y9 a=a;Y9 b=b;Y9 c=c;Y9 d=d;}qt{Y9 a=n-d;Y9 b=n-c;Y9 c=n-b;Y9 d=n-a;}M where=qN==v?a:qN==w?a+d-b:qN==m?d:a+d-c;f.qv=Ye where:n-where zs}}zb aF&&gv)++il;J gv;}qc bV{X out Zd,in Zd,err YO gj zt eu zi qi iR{M x,y,w;X qj;};iR fo[128];M qg zt hT=2100,qz Y0 fv Zd Zd,jC zo X gi=.039,aW=.1,dw=.25,gH=.03;qm init(){ZB qQ(fv Za,W Za,qG W Za zm qm sample(YT,X qj){zp zq Zg,y=zq[k+1];fo[qg++]={x,y,fv Zc Zf,qj};}qm cH(qf ex){X bg=fo[qg-1].qj ZG qg ZH i>=0 Yg i){qh[x,y,w,qj]=fo Za zE Yc<qg||!ex){X gap=(bg-qj)*aq;X c1=(-w+out Zc+in Zf)zE c1>aW YH){X e=qW(gap-c1,-aa,aa)zg gj;err+=abs(e);out Zc=qW((1.-gi*gH)*out Zc+gi*e,-dw YH,dw YH);in Zf=qW((1.-gi*gH)*in Zf+gi*e,-dw YH,dw YH zm}bg zj bg,qj zm qg zi}qm sync(zI d9-qz<hT)J zg eu;qz=d9;M x Zd,y Zd;ZB x Za=M(out Za),y Za=M(in Za);
ZB zD zd j)W Za Ze=fv Za Ze-x Za-y Ze;M YW;ZB aV[p Za]=W[p Za][p[Yc]]zs qc dm{qw M gN=4096,hF=gN*4,gP=8192;qI U=qZ YF bA{U a[8]YI qm set Yz{a[i>>6]|=U Xb(i&63 zm qm g2 Yz{a[i>>6]&=~(U Xb(i&63)zm qf b7 Yz qb{J(a[i>>6]>>(i&63))&1;}qf aU(qb bA&b)qb{U v zi zD<8 zJ v|=a Ze&b.a Ze;J v!=0 zs YF aX{bA ao,aR;U aM[16],qP;M d,bh,gS Yy dq;}YF eE{ll dc;X val;float qF;M qM,hW,k,qv;};aX GA[gN],GB[gN];eE b9[hF],aI[gN];M cz Zd[gN],aB[gP],bb,a2;bA bP Zd,qK Zd,iZ Zd,bZ Zd;M ce Zd Zd,cnt Zd;U bN Zd,op Zd,table[64][256];X w Zd Zd,eh Zd,cM,gY,cJ=-1.25,ff=-.22,gamma=-.11,ij=-.016 Yy dZ;M aO=7,fB zi X aJ zt f1=89;X used=0.,ja=.862;M cm=640,bk=120,aw=12,ft zo Y1 rk(M x){J dZ&&x?YQ x:x;}ll hn zt g6 zt ir zt gm zt el zt fK zi X aN,ep;ag aA;M hr Zd,gF Zd,ii Zd,gl Zd Yy df Ys X cd=.285,shift=0.,gW Zd;qm aG(){shift=0.;zK){zp aA.a[rk(t)],k=rk(ix Zc);hr Zh=k;gF Zg=t;ii Zg=hr[t-1];gl[hr[t-1]]=k;}gl[hr[n]]zi ZB{X v zj cM,w Za[gl Za]);gW Za=v;shift+=cd*(v-eh Za zm}qd X dv(YT,qb bA&r){zp gl Zg;X a=k==n||r.b7(k zS?eh Zg:cM;X b=!x||r.b7(x)?gW Zg:cM;J a+cd*(b-a zm Y1 gy(qb aX&z,M t,YT){J z.gS+z Y4.b7(hr Zh)-(gF Zg<=t zm qm cQ(zr YW;aX&aS=GA Zi;aS zP aS.dq ZV aS.bh zi aI Zi={0,0.,0.f YL 0 YL-1};a2 zo X q=zx zk Z3 g,1);gY zj Z3 g,1)*bC;cM=0.;U x=1399123439;ZB{qK Za zP iZ Za zP bP Za zP bZ Za zP cnt Za Y0 u=p[rk(i)];op Za=dZ?(U(V Zm.o)<<32)+V Zm.p:(U(V Zm.p)<<32)+V Zm.o;x^=x<<13;x^=x>>7;x^=x<<17;bN Za=x;zD zd j){
M v=p[rk(j)];M r=dZ?E[v]Zm.e:E Zm[v].e;w Za Ze=(dZ?W[v]Zm:W Zm[v])+lround(zx aq*r)-q*r Zk w Za Ze>=aa*cJ||j==i zS bZ Za zN j zm eh Za=w Za[i==n?0:Yc];cM+=eh Za;}cM=cM/(n zS+ff YH;aG zn zB{M u=p[rk(i)];qb eG&h=V Zm;iZ[dZ?YQ h.l:h.r]zN i);qK[zk dZ?YQ h.r:h.l,i-bk)]zN i);Z4 bj=dZ?h Zu:h ZX Zk bj Zt)aS.aR zN i)Zn v:bj){YU=rk(ix[v])Zz bP Za.b7(j)){bP Za zN j);ce Ze[cnt Ze++]=i zs aS Y4 zN i);aS.qP^=bN Za;}aI Zi.val=shift-dv(0,aS Y4)Zn t=2;t zd t)za q zi q<8 zg q)qK Zh.a[q]|=qK[t-1].a[q];U be zi YJ){zH(j&31))aS ZX[j/32]=be;be+=op Ze;}ZA);table Ze Zg=table Ze[k&(Yn)]+(i<=n?op Za:0 zm}qd U qA(qb aX&g,YT zr i=k>>5,b=i*4;qL r=qL(g Y4.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);J g ZX Za+table Zl[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gO{X cd=.41,aE=1.25;float bg Zd Zd;qm init(){zB{zp zq[rk(i)],r=dZ?YQ Zb l:Zb r ZW af Zx t=n;t>=i Yg t zI t<r&&!bP[t+1].b7(i)){af+=ll(M(op Za))*M(op[t+1]>>32)-ll(M(op Za>>32))*M(op[t+1]);af zj af,0LL ZY af zi bg Zh Za=float(cd*zh aE YH,gY*af)zm}}qd X fE(qb aX&g,M t,M qB){zb qB>t)J 0.;X q=0. ZG qB>>6;i<=(t>>6)zf{U az=g Y4.a Za zE i==t>>6)az&=~U(0)>>(63-(t&63 zv qk(az){q+=bg Zh[64*i+qq(az)];az&=az-1 zs J q zs qd float iE(){zb bb<=cm)J-1e30f Yf(b9,b9+cm,b9+bb,[](qb eE&a,qb eE&b){J a.qF>b.qF;});bb=cm;J b9[cm].qF;}qf optimize(zz X ci=ah;cQ zn gO::init zn aX*as=GA,*qv=GB;
zK zI zO bb zi float dh=-1e30f Zn g zi g<a2 zg g){zH(g&255)&&zO aX&z=as[g]zg ir;M f zt am zi zA 8 zf{U az=z Y4.a Za Zz f&&az)f=i YX(az);U d=az&iZ Zh.a Za zE d){zb am||(d&(d-1))){am=ZH qs;}am=i YX(d zm}zb am<0 zU zb t-f>bk zI am&&am!=f zU am=f;}X i2=gO::fE(z,t,f);M d=z.d+z Y4.b7(t)Yu eK Z6(YT){++hn;M nd=d-(k<=t),bd=gy(z,t,k)zE zh nd,bd)>aw)J;U a=qA(z,k)ZW dy=ll(M(op Zg))*M(a>>32)-ll(M(a))*M(op Zg>>32);X val=-1e100;M jl=-1 Zn h=z.bh;h>=0;h=aI Zp.qv){++g6;X r=aI Zp.val+w[aI Zp.k]Zg zE r>val)val=r,jl=h;}val-=gY*dy zE z Y4.b7(Yn))val+=(1.-cd)*(cM-eh[Yn]);M b=ii Zg zE z Y4.b7(b))val+=cd*(cM-gW Zl)zE t==n)val+=w Zg Zi-dv(k,z Y4);X jF=df?nd+cd*(bd-nd):X(zh nd,bd zv float a4=val+i2-(k<=t?gO::bg Zh Zg:0.f)+aa*jF*(gamma+ij*jF)Zk ft&&((k==t&&z.dq)||(k==hr Zh&&!z.gS)))a4=1e30f zE a4<dh)J;b9[bb++]={aI[jl].dc+dy,val,a4,jl,g,k,nd}zE bb==hF)dh=iE(zm zE am){zb z.aR.b7(am)&&qK Zh.b7(am))eK(am ZY{zA 8 zf{U az=z.aR.a Za&qK Zh.a Za Zz az)Y zE cJ>-9.){U gX Zx h=z.bh;h>=0;h=aI Zp.qv)gX|=bZ[aI Zp.k].a Za zE i==f/64)gX|=U Xb(f&63);az&=gX;}qk(az zr k=i YX(az);az&=az ZH eK(k zm}}}zH bb ze iE zn gm+=bb Zk t==n zW qV(aB YL qG aB);a2 Zx h zi h<bb zg h){qh u=b9 Zp;YT=u.k;cz Zh Zp=(u.qM<<9)+k;qb aX&z=as[u.hW];bA r=z Y4;r.g2(k);U qP=z.qP^bN Zg;M di=qP&(gP-1)Z7(aB[di]){Ya ci=qv[aB[di]-1]Zk ci.qP==qP&&!memcmp(&ci Y4,&r,qG r)zW di=(di zS&(gP-1 zm zH aB[di]){aX&y=qv[a2];aB[di]=++a2;y=z;y.qP=qP;y Y4=r;y.gS=gy(z,t,k);
y.d=u.qv;y.bh=ZH y.dq=!y.d;y.aR.g2(k);zA cnt Zg zf{M v=ce Zg Za Zz r.aU(bP[v]))y.aR zN v zm zC=(k>>5)ZC i<=n/32 zf y ZX Za-=op Zg;}aX&y=qv[aB[di]-1];u.qv=y.bh;y.bh=h;u.val-=dv(k,r);aI Zp=u;}swap(as,qv zm++el;aN=-1e90;M at=ZH zA bb zf zb b9 Za.val>aN&&Z3 c+b9 Za.dc<=B)aN=b9 Za.val,at=i zE at<0 ze ag cB=qn;cB.a[rk(n)]=zq[rk(b9[at].k)]ZG n-1,h=b9[at].qM;i Yg i zr z=cz Za Zp;cB.a[rk(i)]=zq[rk(z&511)];h=z>>9;}cB.qO Zo cB ZE>ah+1e-14){++fK;af=cB;ah=cB.qj zn ep YZ(Q+100000*(n-1)zm zw}qf ca Ys qm fR(X an){zH ca&&an>=.25){aA=af;ca=qr zs qm final(zz X qD=zl Zk qD+.004 Y3)J;ZL aJ=0. Zz ca)aA=qn;zB{zp zq Za;aJ+=zh i-le(x),120)+zh ri(x)-i,120 zm aJ*=.5/n zE aJ>f1)J;X cr=qD+(qp-qD)*(aJ>53?.55:.92);X g4=sqrt(480./n)*qW(sqrt((cr-qD)/.49),.25,1.1);M qU=qW(M(cm*g4),64,1800),dD zi X es=0.;zA aO zf{X a=zl,qJ=cr-a Zk qJ<.004||dD>=3 zW dZ=(i+fB)&1;ZL df=i>=3;cm=qU zE i>=2){cm=qW(M(qU*(.72+fI()*.93)),64,2048);bk=43+aQ(137);cJ=-.95-.55*fI zn gamma=-.038-.14*fI zn ff=-.095-.215*fI zn ij=-.004-.018*fI(Z9 es>0 zI qJ<es*74 zW cm zL cm,M(zh 3000.,qJ*.82/es))zm X c4=ah Zz optimize(cr)zW X d8=(zl-a)/cm;es=es?.4*es+.6*d8:d8 zE ah>c4+1e-14)dD zi qt++dD;}used+=zl-qD zs qc hM{X qj Zd,hs;X cX(M t){J qW(.83*qj Zh,-.65 YH,.65 YH zm qm jf(M t,X qv){X y zj 0.,qv)-zk 0,-W[zq Zh][zq[t+1]]);X a=qW(y,-2. YH,2. YH);hs+=.0017*(a-hs);qj Zh+=.116*(a-hs-qj Zh zm}qc ar{M dE=1,f5=5;X dC=.09,hU=.35,gs=.14,hh=.69 ZW cP,gh,gv,en;
qi fM{cj a3,other;M bi,qU,qg;X aD,gS Yy av;qm reverse(zV hA&dt){dt.iG(qU);M a=a3.a,b=a3.b,c=a3.c,d=a3.d;cj m{a,a+d-c,a+d-b,d YL{}};m.f0 zn m.apply zn zC:{a YG c,d})aV[zq Za]=W[zq Za][zq[Yc]]Yg bV::qg zs;}M em=7;X hX=.275,i6=.067,iK=.94;X i5=.47,jq=.59,ev=.024,eA=.32;X fW=1.,jj=.50,iJ=1.012,ei=2.3,d8=.8;M iY=9,hR=43,fX=40,gr=3;qc ey{qw M K=4;M aK Zd,aW Zd,ax,hv Zd,target Zd Zd,bB Zd;M q,cs[K]Zd,qx[K]Yy cE Yz{zM<bB Za ZI zr j=target Za Zg zE aW Ze==ax zU zH aK Ze){aK Ze YD J qr zs zM<bB Za ZI zr j=target Za Zg zE aW Ze==ax zU aW Ze=ax zE cE(aK Ze)){aK Ze YD J qr zs J qa;}qf gw(qf){zB{aK Za=hv Za=bB Za zi zF=i ZC j zd j){zp zq Za,y=zq Ze zE aP Zc Zf||Zb r<=V Zf.l)target Za[bB Za++]=j zs zC=n;i Yg i){++ax;cE(i zm q YN zb aK Za)hv[aK Za]YD qt++q Zk q>K||q<2 ze q YN zH aK Za){qx[q]zi zF YD j;j=hv Ze)cs[q][++qx[q]]=zq Ze zg q;}J qr zs qc hI{qI fL=qL char;qw X dk=-1e90;qw M aE=80000000;M d[4],x[4]Zd,ch Zd,r Zd,O[4]Zd,P[4]Zd,lo[4]Zd,hi[4]Zd;M gx[4][4]Zd,qu[4]Zd,cH[4]Zd,beg Zd,L Zd,H Zd;M jD Zd Zd,ct Zd Zd,ax Zd Zd,fx Zd,qJ[4][4]Zd,qC[4][4]Zd YF jz{M r zt m zt c zi unique_ptr<X[]>eV;unique_ptr<M[]>eg;unique_ptr<fL[]>qT;qm reserve(M a,M b,M t){zb r<a)eV.qH(),eV.qH(new X[r=a])zE m<b)eg.qH(),eg.qH(new M[m=b])Zk c<t)qT.qH(),qT.qH(new fL[c=t]zm}dO;X a Zd Zd,b Zd Zd,z Zd Zd,w Zd Zd,co;M hy,au,ip,used;qd X dz(M i,YT,M y){J co*(ll(O Za[d Za]-O Za Zg)*V Zf.p-ll(P Za[d Za]-P Za Zg)*V Zf.o zm qm d5(M dY zr id[]={0,1,2,3};
zA ey::q zf zD<i zJ zb ey::qx[id Za]>ey::qx[id Ze])swap(id Za,id Ze);zA 4 zf{d Za=i<ey::q?ey::qx[id Za]:0 Zn u zo u<=d Za zg u){M y=x Za Zm=ey::cs[id Za]Zm;ch Zf YD r Zf=u;O Za Zm=O Za[u-1]+V Zf.o;P Za Zm=P Za[u-1]+V Zf.p zs zA 4 zf{za u zo u<=d Za zg u zr y=x Za Zm;lo Za Zm zj V Zf.l,lo Za[u-1]zS Yt 4 zJ gx Za Ze Zm=gx Za Ze[u-1]Zn p:V Zf ZX)gx Za[ch[p]]Zm zj gx Za[ch[p]]Zm,r[p]zm hi Za[d Za]=n Zn u=d Za;u Yg u)hi Za[u-1]zL V[x Za Zm].r,hi Za Zm)ZH}M m YN{M y=zq Za;fx Zf=i zE ch Zf)beg[++m]YD}beg[m+1]=n ZC z1<4 zg j zr k Zx u zi u<=d Ze zg u){zb u>dY)lo Ze Zm zj lo Ze Zm,fx[x Ze[u-dY]])zE u+dY<d Ze)hi Ze Zm zL hi Ze Zm,fx[x Ze[u+dY+1]]-1)Z7(k<d Zi&&gx Zi Ze[k+1]<=u)++k;qu Ze Zm=gx Ze Zi Zm;cH Ze Zm=k zs zZ<4 zf z1<4 zJ zb i!=j zr a zt b Zx u zi u<=d Za zg u){qk(a<=d Ze&&(hi Ze Yr<lo Za Zm||a<gx Za Ze Zm))++a Z7(b<d Ze&&lo Ze[b+1]<=hi Za Zm&&gx Ze Za[b+1]<=u)++b;qJ Za Ze Zm=a;qC Za Ze Zm=b zs M l zt h zi zC zi i<=m zf{qk(h<d Zi&&lo Zi[h+1]-h-1<=i)++h Z7(l<d Zi&&hi Zi[l]-l<i)++l;L Za zj l,beg[zk 0,i-dY)]-i);H Za zL h,beg[zh m,i+dY)+1]-1-i zm X g ZD Z3 g);co=g*bC Yu al Z6(M u,M v){J E Zm[v].g-zx g*E Zm[v].e;}Zn v zo v zd v){X qU=al(x[ch[v]][r[v]-1],v)Zn u zi u zd u)w Zm[v]=al(u,v)-qU;}za u zi u zd u)zM<=d Zi ZI){a Zm Zg=w[x Zi Zg]Zm;b Zm Zg=w Zm[x Zi Zg];z Zm Zg=dz(0,k,u zm}qI D2[[gnu::vector_size(16)]]=X;qI I2[[gnu::vector_size(16)]]=ZR;qd D2 load(qb X*p){D2 v;qQ(&v,p,16);J v;}qd I2 gd(qb ll*p){I2 v;qQ(&v,p,16);J v;}
Y6 store(qm*p,Z4 v){qQ(p,&v,16 zm qd D2 mx(D2 x,D2 y){J x>y?x:y;}X bc(M dY,ag&out,zz au=ip=used=hy zi zH ey::gw(qa)||ey::q>4){hy=2;J dk;}d5(dY);M K=d Zi zT A=d Zw zT B=d Z5 zT C=d[3]zT sz=B*C*K;dO.reserve(4*sz,A*B*C,zh aE,A*sz zv X*eV=dO.eV.get zn M*eg=dO.eg.get zn fL*qT=dO.qT.get zn qV(ax,-1,qG ax);M v[4]=Z8 c9[]={0 YL C,1}Zn&u=v Zw;u<A zg u)za v2=qJ Zw Z5 Zm;v2<=qC Zw Z5 Zm zg v2){v Z5=v2 Zn v3 zj qJ Zw[3]Zm,qJ Z5[3][v2]),e zL qC Zw[3]Zm,qC Z5[3][v2]);v3<=e zg v3){zH(ip++&1023)YY Y3){hy zo J dk;}v[3]=v3;M h=u+v2+v3;M l=L Zp,p=H Zp,id=v2*C+v3;zZ<4 zf{YU=v Za;l zj l,zk qu Za Ze,lo Za Ze-h zv p zL p,zh cH Za Ze,hi Za Ze-h)Z9 l>p)Y zE au+p-l+1>aE){hy=3;J dk;}eg[u*B*C+id]=au-l;fL*ib=qT+au;au+=p-l ZC ll hw Zd;qV(hw+l YL(p-l zS*qG(ll zv X*gz=eV+id*K;M qz[]={0,x Zw Zm,x Z5[v2],x[3][v3]};zZ<4 zf{X*bR=gz+i*sz Zz v Za){ZF Zz h)bR Zi zi Y;}YU=v2-(i==2),k=v3-(i==3)Zk ax Ze Zg!=u-(i==1)){ZF;Y;}M ll zj l,jD Ze Zg),rr zL p,ct Ze Zg)Zk ll>rr){ZF;Y;}fill(bR+l,bR+ll,dk);fill(bR+rr zT bR+p zT dk);M y=qz Za;X f Zx c zo c<i zg c)f+=dz(c,v[c],y);X d1=i==1?0:w[qz Zw]Zf,d2=i==2?0:w[qz Z5]Zf,d3=i==3?0:w[qz[3]]Zf;X*bS=gz-c9 Za*K;M k0=ll;for(;k0<rr;k0+=2 zr k=k0;D2 e0=load(bS+k)+load(a Zf+k),e1=load(bS+sz+k)+d1,e2=load(bS+2*sz+k)+d2,e3=load(bS+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bR+k,e+load(z Zf+k)+f);
store(hw+k,gd(hw+k)|(t<<(i*2))zm za k=k0;k<=rr ZI){X e0=bS Zg+a Zf Zg,e1=bS[sz+k]+d1,e2=bS[2*sz+k]+d2,e3=bS[3*sz+k]+d3;X p0 zj e0,e1),p1 zj e2,e3);M t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zv bR Zg zj p0,p1)+z Zf Zg+f;hw Zg|=t<<(i*2 zm}gz[l]=h?dk:0.;ib Zi=hw[l]Zn k=l ZC k<=p ZI){X e0=gz[Yn],e1=gz[sz+Yn]+b[qz Zw]Zg,e2=gz[2*sz+Yn]+b[qz Z5]Zg,e3=gz[3*sz+Yn]+b[qz[3]]Zg;X p0 zj e0,e1),p1 zj e2,e3);ib[k-l]=hw Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zv gz Zg zj p0,p1 zm++used;ax[v2][v3]=u;jD[v2][v3]=l;ct[v2][v3]=p zs X af=dk;M h=ZH zA 4 zf zb eV[(i zS*sz-1]>af)af=eV[(i zS*sz-1],h=i zE h<0){hy=4;J dk;}zA 4 zf v Za=d Za;out=qn Zn t=n;t Yg t zr where=eg[(v Zw*B+v Z5)*C+v[3]]+v Zi;
#line 473 "RelayHeat-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g ZD Z3 g),jh=Yb g-Z3 g-co*(Yb c-Z3 c)-g*zx(Yb e-Z3 e);J jh zs qc hI{M bk=8,dG,fK,all;X iw,d4 Yy iv(zr cA[4],c YN{zp af.a Za,j zi for(;j<c zg j zr z=cA Ze zE aP ZM Zc||V ZM.r<=Zb l zW}zb j==c zI c==4 ze cA[c++]=x zs zw}qm d0(zz X qu=zl zE qu+.01 Y3||!iv())J;qn=af;zH ey::gw(qa))J;M au zo zA ey::q zf au*=ey::qx Za ZC M dY=au<(qp-qu)*25.e6?n:zh n,bk);M dD zi zA 20&&dD<2 YY+.005<qp zf{ag out;X ep=bc(dY,out,qp-.003)zE hy)qs zg dG;all+=dY==n Zk ep>1.e-8&&Yb c<=B&&out ZE>ah YM){X ci=ah;qn=out;qR()zg fK;dD zi d4 YZ(Q+100000.*(n-1)ZY{zb dY==n zW dY zL n,dY*2)zg dD zs iw=zl-qu zs qc cC{qi iO{M t zt k zt qB zt qz zt o zt p zt l zt r zt aM zt suc zi}YF hN{M m zt bx zt eo zt fJ zt fA zt fG zt c3 zt jM zt interrupted zi ZR fC zt fj zt hp zi X aD zi};qo hN bF;qo iO z Zd;qo M m,D;qo M eY Zd,hk Zd;qo M i9 Zd,dX Zd,offset Zd;qo qf bo Zd Zd;qo X eh Zd Zd,ba,c2,aL;qo qb X dk=-1e90 YF eF{qf ok Zd Zd;X regular Z5 Zd Zd,c3 Zd Zd,gX Zd;};qo eF je Z5;qo qe<qZ>bit;qo short jH Zd Zd,jI Zd Zd Z5,jG Zd Zd YF hq{X f;M e;};qo M cv(M zX){M d=m-k Zz h)J offset Zg+e ZH M k0=offset Zg+k Zk h<k)J k0+2*((h-1)*d+b-Yn)+(e==b);J k0+2*(Yn)*d+(b-Yn)*k+(e==b?0:e);}qo qm fu(M zX,M&g,M&x){zH h zI e==k)g=x zi qt g=e,x=k;}Yx h==k zI e==b)g=x zi qt g=e,x=b;}qt{g=h;x=(e==k?b:k zm}qo qm qT(M zX,M g,M x,M ci){zH g){jH Zg[e]=ci;J;}zb g+1==k zI x==k)jG Zg[e]=ci;qt jI Zg Zc[e!=k]=ci;J;}
M i=cv(k,h YG e);Ya v=bit[i>>6];qb qh q=qZ Xb(i&63)Zk ci==x)v|=q;qt v&=~q;}qo M gt(M zX,M g,M x){zH g)J jH Zg[e]Zk g+1==k)J x==k?jG Zg[e]:jI Zg Zc[e!=k];M i=cv(k,h YG e);J((bit[i>>6]>>(i&63))&1)?x:k ZH}qo qm define(zR,Ym cG){m Y0 beg zo za qp:cG){zb qp<beg||qp>n zU M i=++m;z Za zP z Za.t=beg;z Za.k=qp-beg ZC z Za.qB=Zr[beg];z Za.qz=Zr[qp];z Za.l zo z Za.r=n-z Za.k ZC z Za Zu=n ZC zF=beg;j<=qp zJ{zp Zr Ze;z Za.o+=Zb o;z Za.p+=Zb p;i9 Zc YD dX Zc=j;z Za.l zj z Za.l,Zb l-(j-beg zv z Za.r zL z Za.r,Zb r-(j-beg zv}eY Za=qp;hk Za=hk[Zy]+z Za.o;beg=qp ZC}z Zi zP qV(bo YL qG bo);zG zr i=i9 Zc;zQ Zc Zu zr j=i9 Zf zE i!=j){bo Za Ze ZV z Ze ZX zj z Ze ZX,i);z Za Zu zL z Za Zu,j);}}}zC zi i<=m zf z1<=m zJ{aT e=E[z Za.qz][z Ze.qB];eh Za Ze=e.g-ba*e.e;}offset Zw Zx k zo k<=m ZI)offset[k+1]=offset Zg+k+(3*k-2)*(m-k);bit.resize((offset[m+1]+63)/64);bF.m=m;}qo zY g3(zR,M div,M gJ,M fs){zb div<=1){zY z(n);iota(z Zq z ZO,1);J z;}zY eA Zk gJ==0 zr i ZD zh div,div-fs%div zv for(;i<n;i+=div)eA.ql(i);eA.ql(n);J eA;}qe<pair<X,M>>w;zZ<n zf{qh e=E[Zr Za][Zr[Yc]];qL u=qS(i zS*2654435761u^(qS(Zr Za)*0x589965cdu+qS(fs)*0x90c4b9bdu);u^=u>>15;u*=0x85ebca6bu;u^=u>>13;X bL=fs?(.000000000232830644*X(u)-.5)*24000.:0.;w Z2(e.g-ba*e.e+bL,i);}sort(w Zq w ZO,[](qh x,qh y){J x.qB!=y.qB?x.qB>y.qB:x.qE<y.qE;});M qJ Zd,qC Zd,lo Zd,hi Zd Yy fm Zd zP zB{qJ Za=qC Za YD zp Zr Za;lo Za=Zb l;hi Za=Zb r;}M a2=n,jd=2*div ZC
for(qh[_,i]:w){zb a2<=(n+div-1)/div zW M l=qJ Za,r=qC[Yc]zE r-l+1>jd zU M g7 zj lo[l],lo[Yc]-(Yc-l)),g8 zL hi[l],hi[Yc]-(Yc-l Yw g7>g8||gJ>1&&g8-g7<zh 9,div+2)zU fm Za ZV--a2;qC[l]=r;qJ[r]=l;lo[l]=g7;hi[l]=g8;}zB zH fm Za)eA.ql(i);J eA;}qo hq eS(qb eF&p,M zX){M t=k ZH zH h){zH t)J{eh Zi[e],0};hq q{dk,-1};zF ZD t-D);j<=t zJ{X v=p.gX Ze+eh Ze[e]zE v>q.f){q={v,j}zs J q;}zb h<zk 1,t-D zS||h>t||b<=t||b>zh m,t+D)||!p.ok Zp Zl)J{dk,-1}Zk h<t){X a=p.regular Zi Zp Zl+eh Zh[e],f=p.regular Zw Zp Zl+eh Zl[e];J a>=f?hq{a,t}:hq{f,b};}hq q{p.c3 Zl Zi+eh Zl[e],b};zF ZD t-D);j<t zJ{X v=p.c3 Zl Ze+eh Ze[e]zE v>q.f)q={v,j};}J q;}qo X bX(qb eF&p,M zX,M g,M x,M L,M Op,X cX){zb L-z[e].k+1<z[e].l||L-z[e].k+1>z[e].r)J dk;hq v=eS(p,k,g,x,e)zE v.f<-1e80)J dk;qT(k,h YG e,g,x,v.e)zg bF.hp;J v.f-c2*(Op-z[e].o)*z[e].p+cX;}qo qm h3(YT){Z4 p=je[(Yn)&1];Ya q=je[k&1];M hi zL m,k+D),lo ZD k-D zS;qb M sz=eY Zg,o=hk Zg Zn e ZD k-D);e<=k zg e){q.gX[e]=bX(p,k YL 0,e,e==k?0:e,e==k?0:k,sz,o,0. zm za h=lo;h<=k zg h){Z4 A=z Zp Zn b=k ZC b<=hi zg b){Z4 Z=z Zl;M L=sz-A.k+Z.k,Op=o-A.o+Z.o Yy av=A Zu>k&&Z ZX<=k&&!bo Zp Zl&&A.r>=L+1&&Z.l+Z.Yn<=L;q.ok Zp Zl=av Zz av)Y zg bF.fC Zk h<k){q.regular Zi Zp Zl=bX(p,k,h YG k,h YG L,Op,aL);q.regular Zw Zp Zl=bX(p,k,h YG b,h,k,L,Op,aL);bF.fj+=2;}qt{q.c3 Zl Zi=bX(p,k,h YG b YL 0,L,Op,aL)Zn e ZD k-D);e<k zg e)q.c3 Zl[e]=bX(p,k,h YG e,e YG L,Op,aL);bF.fj+=1+k-zk 1,k-D);}}}}
qo qf gg(ag&q,zR,YT,M qz){M seq Zd,h zt b zt e=qz;M i=k;for(;i>0 Yg i){zb e<1||e>m ze seq Za=e;M g,x;fu(i,h YG e,g,x);YU=gt(i,h YG e,g,x);h=g;b=x;e=j;}zb h||b||e ze for(i=k ZC i<=m zf seq Za YD q=a;M dj zt aW Zd zP zZ<=m zf{M t=seq Za zE t<1||t>m||aW Zh ze aW Zh zo za s=z Zh.t;s<z Zh.t+z Zh.k zg s)Y8[++dj]=Zr[s];}zb dj!=n YA at Zd zP for(i=1 zc{zp Y8 Za zE at Zc||Zb l>i||Zb r<i ze zF:Zb aM)zH at Ze ze at Zc YD}q.qO zn zw}qo qf bc(ag&out,zR,Ym cG,M bk,X dz,X cX,M b6,zz X qu=zl;bF zP ba ZD a.g)*.000002;c2 ZD a.g)*bC*dz;aL=cX Zk cG Zt||cG.back()!=n ze define(a,cG);D zL m,zk 1,bk zv M qz Zx k zo k<=m ZI){zb k>1 YY Y3){bF.interrupted zo qs;}h3(k);qz=k;}bF.bx=qz;X qj=b6?-1e85:a ZE+1e-13 Yy hV=qa Zn e ZD qz-D);e<=qz zg e){zb je[qz&1].gX[e]<-1e80)Y zg bF.eo;ag q Zz gg(q,a,qz,e)){++bF.fA;Y;}++bF.fJ zE q.c>B||q ZE<=qj zU zb b6 zr c5 zt fy zi zG)zb Y8 Zc!=Zr Zc){++c5;fy zj fy,abs(x-dX[Y8 Zc])Z9 c5<zh 5,n-1)||fy<zh zk 3,n/35),n-1)zU}qj=q.qj zn out=q;hV ZV}bF.fG=hV;bF.aD=zl-qu;J hV;}}qd qf eZ(ag&out,qb ag&aA,X qp,qf b6=qr,M iq=0){zb n<5||qp-zl<.003 ze cC::ba ZD aA.g)*.000002;M div=1+2*(iq%2!=0)Yu cG=cC::g3(aA,div,2,iq zS;J cC::bc(out,aA,cG,(div==1?96:150),1.,b6?(div==1?110.:180.):0.,b6,qp);}

qc bW{qw M iL=6 YF ck{M i zt j zt k zt e4 zt e5 YO al zi aT g YI X qF=-1e90;}YF iP{ck a[iL];M n zi};M ih,fb,gu,fG,dI,fp,ic,c5;ZR iC,cz,rej;X ep,aD;qm qy(iP&b,ck x){YT zL b.n,iL-1)zE b.n==iL&&x.qF<=b.a Zg.qF)J Z7(k&&x.qF>b.a[Yn].qF)b.a Zg=b.a[Yn],--k;b.a Zg=x;b.n zL iL,b.n zS;}aT qJ(zR,M i,YU){J E[Zr[Zy]][Zr Ze]-E[Zr[Zy]][Zr Za];}aT qC(zR,M i,YU,M w){J E[Zr[j+w-1]][Zr[i+w]]-E[Zr[i+w-1]][Zr[i+w]];}ck fT(zR,qb ll*O,qb ll*P,M i,YU,M w){ll q=O[i+w-1]-O[Zy],r=O[j+w-1]-O[Yj],p=P[i+w-1]-P[Zy],s=P[j+w-1]-P[Yj]ZW dz=(r-q)*(P[Yj]-P[i+w-1])+(p-s)*(O[Yj]-O[i+w-1])+r*p-q*s;aT e=qJ(a,i,j)+qC(a,i,j,w)+qJ(a,j,i)+qC(a,j,i,w);J{i,j,w,M(r-q),M(s-p),dz,e};}qf fU(ck a,ck b){zC:{a.i,a.j})zF:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zw J qa;}pair<ll,aT>h8(zR,ck x,ck y){ll c=x.al+y.al;aT e=x.g+y.g;M L Z5={x.i,x.j},R Z5={y.i,y.j}Yu hS Z6(M a0,M a1,M b0,M b1){J E[Zr[a1]][Zr[b1]]-E[Zr[a1]][Zr[b0]]-E[Zr[a0]][Zr[b1]]+E[Zr[a0]][Zr[b0]];}Zn p zi p<2 zg p)za q zi q<2 zg q){qb M i=L[p],j=R[q],sign=(p==q?1:-1)Zk i<j){c+=ll(sign*x.e4)*y.e5 Zk i+x.k==j)e=e+hS(i+x.Yn,L[p^1]+x.Yn,j,R[q^1]);}qt{c+=ll(sign*y.e4)*x.e5 Zk j+y.k==i)e=e+hS(j+y.Yn,R[q^1]+y.Yn,i,L[p^1]);}}J{c,e};}X bK(ll t,M g,M r){J(g?log(X(g)):-60.)-t*bC-zx r;}qf d0(ag&out,zR,X cr){zb n<24||zl+.009>=cr ze++ih;qb X t=zl,de=t+.70*(cr-t),fl ZD a.g),gi=zx fl,pay=fl*bC Yu L=Yi>>(),R=Yi>>zn
ll O Zd Z8 P Zd YI zB{O Za=O[Zy]+V[Zr Za].o;P Za=P[Zy]+V[Zr Za].p;}qh bt Z6(aT e){J e.g-gi*e.e;}Zn w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zl>=de zU M l Zd,r Zd;ZS dW Zd,bj Zd;zZ+w-1 zd i){l Za zo r Za=n-w ZC zD<w zJ{zp Zr[i+j];l Za zj l Za,Zb l-j);r Za zL r Za,Zb r-j);dW Za zN x);bj Za|=cV Zc;}}zZ+w*2 zd i){zb(i&7)==0 YY>=de zW M z=w>=5?1:0;zF zj i+w zT l Za);j<=r Za zJ{zb i<l Ze||i>r Ze||(bj Ze&dW Za).any()zU++iC;ck q=fT(a,O,P,i,j,w);X v=bt(q.g)-pay*q.al;Y7(qJ(a,i,j zv qy((*L)Za ZM,q);Y7(qJ(a,j,i zv qy((*L)Ze ZM,q);Y7(qC(a,i,j,w zv qy((*R)[i+w-1]ZM,q);Y7(qC(a,j,i,w zv qy((*R)[j+w-1]ZM,q);}}}X ci=a ZE,af=ci YM Yy gv=qa Zn k zo k<n ZI){zb(k&7)==0 YY+.0007>=cr zW for(Ya a0:(*R)Zg)for(Ya a1:(*L)[k+1])zA a0.n zf zD<a1.n zJ{ck x=a0.a Za,y=a1.a Ze Zk fU(x,y)zU++cz Yu[dz,e]=h8(a,x,y);qb ll c=a.c+dz Zk c>B zU qb qf m0=a.c+x.al>B||bK(a.c+x.al,a.g+x.g.g,a.e+x.g.e)<ci YM;qb qf m1=a.c+y.al>B||bK(a.c+y.al,a.g+y.g.g,a.e+y.g.e)<ci YM;zH m0&&!m1 zU qb X v=bK(c,a.g+e.g,a.e+e.e)zE v<=af zU ag q=a Yu iz Z6(ck z){zA z.k zf swap(Y8[z.i+i],Y8[z.j+i]zm;iz(x);iz(y);q.qO Zo q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;Y;}ZS aW Yy av ZV zB{zp Y8 Za zE Zb l>i||Zb r<i||(cV Zc&~aW).any()){av Ys qs;}aW zN x);}zH av zU qb M width zj x.k,y.k);ic zj ic,width);c5 zj c5,2*(x.k+y.k zv dI+=m0&&m1;fp+=a.c+x.al>B||a.c+y.al>B;af=v;out=q;gv ZV}}++fb Zk gv){++gu;ep zj ep,af-ci zm
aD+=zl-t;J gv;}}

qc ab{qw M K=5,gQ=32 YF jA{M l zt r=ZH M dj()qb{J r-l+1 zs YF hz{M qB zt qz zt dj zt o zt p YO c Y0 g zt e zi}YF eC{YT zi jA s[K];}YF gR{ll c;M g,e;}YF cu{qb ag*bS=nullptr;M bU Zd Z8 O Zd Z8 P Zd Z8 G Zd Z8 R Zd{}ZW C Zd YI short bj Zd Zd Z8 ce Zd Zd YI X gi zt dz zi qm load(zR){bS=&a;gi=zx a.g;dz=X(a.g)*bC;zB{zp Zr Za;bU Zc YD C Za=C[Zy]+ll(O[Zy])*Zb p;O Za=O[Zy]+Zb o;P Za=P[Zy]+Zb p Yu d=E[Zr[Zy]]Zc;G Za=G[Zy]+d.g;R Za=R[Zy]+d.e;}zG){fill_n(bj Zc,n+2,short(0 zv fill_n(ce Zc,n+2,short(n+1 zv zQ Zc ZX)bj Zc[bU Zf]=bU Zf;zQ Zc Zu)ce Zc[bU Zf]=bU Zf;zB bj Zc Za zj bj Zc[Zy],bj Zc Za)ZG n;i>=1 Yg i)ce Zc Za zL ce Zc[Yc],ce Zc Za);}

}hz iu(M l,M r)qb{zb l>r)J YI J{bS->a[l],bS->a[r],r-l zT O[r]-O[l-1],P[r]-P[l-1],C[r]-C[l-1]-ll(O[l-1])*(P[r]-P[l-1]),G[r]-G[l],R[r]-R[l]};}qo qm g0(hz&b,qb hz&a){zH a.dj)J Zz b.dj){b=a;J;}aT d=E[b.qz][a.qB];b.c+=a.c+ll(b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.dj+=a.dj;b.qz=a.qz;}X ew(ZT)qb{J E Zc Zf.g-gi*E Zc Zf.e;}};qo cu st;qd X e9(qb gR&w){J(w.g==0&&n>1?-60.:log(X(zk w.g,1))))-w.c*bC-zx w.e;}qf av(zR){zb a.c>B YA x Zd YI zB{M t=Zr Za zE t<1||t>n||x Zh||V Zh.l>i||V Zh.r<i ze za p:V Zh ZX)zH x[p]ze x Zh zo}zw}}qc eI{qI Yp jA;qI Yp eC;qI Yp cu;qI Yp hz;qI Yp gR;qI Yp st;qI I=__int128_t;qw ll ez=Yh 62 YF bz{eC t Z5;}YF dp{bz c YI M h=-1,k=ZH X gI=-1e99;gR gG YI}YF D{bz c;hz T Z5 Z8 back YI M w Zd,m zt lo Z5 Z8 hi Z5 Z8 lb Zd Z8 jN Z5{-1,-1};M md Zd Z8 ml Zd Z8 dg Z5 Zd Z8 dr Z5 Zd{}ZW fc Z5 Zd YI gR c0 YI I P1 Zd Z8 qU YO bD[2*N+32];I upper[2*N+32];M qx zi qf d5(qb bz&cc){c=cc;T Zi zP T Zw zP back zP m zi jN Zi=jN Zw=ZH M qn zi qL char cn Zd Z8 br Zd YI M jL[Yp gQ],aK[Yp gQ],av Zx ZZ zI c.t ZM.k<1||c.t ZM.k>Yp K ze zM<c.t ZM.k ZI){qh s=c.t ZM.s Zg zE s.l<1||s.r>n||s.l>s.r ze zC=s.l;i<=s.r zf{zb cn Za||qn==Yp gQ ze cn Za=z ZC br Za=qn ZC jL[qn]YD aK[qn++]=z;}cu::g0(T ZM,Z0 iu(s.l,s.r)zm}M L=T Zi.dj+T Zw.dj;M hx Zd YI w Zi YN{zH cn Za){w[++m]=Zv a Za;hx Za=m zs w[m+1]Zx ZZ){lo ZM zi hi ZM=m;}zM<qn ZI zr i=jL Zg,x=Zv a Za,z=aK Zg;
lo ZM zj lo ZM,Zb l-Yn);hi ZM zL hi ZM,Zb r-Yn)Zn p:Zb aM zr h=Z0 bU[p]zE cn Zp zI br Zp>=br Za ze}qt lo ZM zj lo ZM,hx Zp zm za p:Zb suc zr h=Z0 bU[p]Zz cn Zp)hi ZM zL hi ZM,hx Zp-1 zm}M O zt P zt G zt R YO cW zi lb Zi zi z1<=m zJ{zp w Ze;M l=Zb l,r=Zb r Zk j<l||j>r)hi Zi zL hi Zi,Yj)Zk j+L<l||j+L>r)lo Zw zj lo Zw,j);lb Ze=j+T Zi.dj<l||j+T Zi.dj>r?j:lb[Yj];cW+=ll(O)*Zb p;O+=Zb o;P+=Zb p Yu e=E[w[Yj]]Zc;G+=e.g;R+=e.e;}zb lo Zi>hi Zi||lo Zw>hi Zw||lo Zi>hi Zw ze c0={cU+cW+T Zi.c+T Zw.c+ll(T Zi.o)*T Zw.p,Q+G+T Zi.g+T Zw.g,R+T Zi.e+T Zw.e};M so zt sp zi zD<=m zJ{qb zp w Ze,y=w[j+1]zE j)so+=Zb o,sp+=Zb p Zn ZZ){Z4 t=T ZM Yu e=E Zc[t.qB]+E[t.qz]Zf-E Zc Zf;dg ZM Ze=e.g;dr ZM Ze=e.e;fc ZM Ze=ll(so)*t.p+ll(t.o)*(P-sp zm qh fn=E[T Zi.qz][T Zw.qB]+E Zc Zf-E[T Zi.qz]Zf-E Zc[T Zw.qB];md Ze=fn.g;ml Ze=fn.e;}zw}qd gR qj(M h,YT)qb{qf eq=h==k;J{c0.c+fc Zi Zp+fc Zw Zg,c0.g+dg Zi Zp+dg Zw Zg+(eq?md Zp:0),c0.e+dr Zi Zp+dr Zw Zg+(eq?ml Zp:0)};}ag jw(M h,YT)qb{ag out;M v zi zD<=m zJ{za ZZ)zb(z?k:h)==j){ZP<c.t ZM.k zg t){qh s=c.t ZM.s Zh ZG s.l;i<=s.r zf Yb a[++v]=Zv a Za zs zb j<m)Yb a[++v]=w[j+1];}Yb qO zn J out;}qd I aN(M g,ll al,M ji)qb{J I(g)*(I(500000)*B)-I(Zv g)*(I(al)*500000+I(ji)*B);}qm js(){qU=aN(c0.g-Zv g,c0.c-Zv c,c0.e-Zv e);qx zo qk(qx<m zS qx<<=1;zA qx zf zb i<lo Zi||i>hi Zi){upper[qx+i]=-(I Xb 124);bD[qx+i]=ez;}
qt{upper[qx+i]=aN(dg Zi Za,fc Zi Za,dr Zi Za);bD[qx+i]=fc Zi Za;}zC=qx ZH i Yg i){upper Za zj upper[i*2],upper[i*2+1]);bD Za zL bD[i*2],bD[i*2+1]zm}ZQ class F>qm visit(M t,M qJ,M qC,M l,M r,I cJ,ll bY,YT,F&f)qb{zb r<qJ||qC<l||upper Zh<=cJ||bD Zh>bY){J;}zb qJ==qC){f(qJ,k,qj(qJ,k zv J;}M f7=(qJ+qC)>>1;visit(2*t,qJ,f7,l,r,cJ,bY,k,f);visit(2*t zT f7 zT qC,l,r,cJ,bY,k,f);}ZQ class F>qm search(F&&f){js zn za k=lo Zw;k<=hi Zw ZI zr l zj lo Zi,lb Zg),r zL hi Zi,k)zE l>r zU zb r==k){qh g=qj(k,k)zE g.c<=B&&aN(g.g-Zv g,g.c-Zv c,g.e-Zv e)>0)f(k,k,g)Yg r;}zb l>r zU I cJ=-(qU+aN(dg Zw Zg,fc Zw Zg,dr Zw Zg zv ll bY=B-c0.c-fc Zw Zg;visit(1 YL qx-1,l,r,cJ,bY,k,f);}}}YF eD{X qu zi dp af;qm init(zR){af.gI=a.qj zn qu=zl;}qm eX(dp&r,qb bz&c,M h,YT,gR g,X v){zb v>r.gI+1e-13)r={c,h,k,v,g};}qm d0(qb bz&c){D d Zz d.d5(c))J;d.search([&](M h,YT,gR g zI g.c>B){J;}X v=Yp e9(g);eX(af,c,h,k,g,v);});}ag i1(qb dp&r)qb{zb r.h<0)J*Z0 bS;D d Zz d.d5(r.c))J*Z0 bS;ag z=d.jw(r.h,r.k)Zk z.c!=r.gG.c||z.g!=r.gG.g||z.e!=r.gG.e||!Yp av(z))J*Z0 bS;J z;}

}YF dn{M u,v,a,b;float bK;};qd eC h9(M l,M r){eC c;c.k zo c.s Zi={l,r};J c;}qm gb(eD&u,zR,M aE,zz u.init(a);Z0 load(a);qe<dn>er;er.reserve(n*50);z1<n zJ for(qh p:array<pair<M,M>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}){zp j-p.qB zT y=j+p.qE zE x<1||y>n zU X jv=Z0 ew(Zr[x-1],Zr[y+1])+Z0 ew(Zr Ze,Zr[j+1])-Z0 ew(Zr[x-1],Zr[j+1])-Z0 ew(Zr Ze,Zr[y+1]);X aJ=log1p(zh V[Zr Ze].r-V[Zr Ze].l,V[Zr[j+1]].r-V[Zr[j+1]].l zv er.ql({x,j,j zT y,float(jv+(p.qB+p.qE==2?20000:0)+820*aJ-1450*(p.qB+p.qE))}zm zB{zp Zr Za;zH(i&15)YY Y3)J YF Z{float v;M di;};Z dL[5];for(Ya t:dL)t={-1e30f,0};zM zd k zI k==i||k==Zy zU M eJ=k-(k>=i)+1 Zk eJ<Zb l-1||eJ>Zb r zS Y;YU=Zr Zg,y=Zr[k+1];X gG=Z0 ew(j,x)+Z0 ew(x,y)-Z0 ew(j,y)+Z0 ew(Zr[Zy],Zr[Yc])-Z0 ew(Zr[Zy],x)-Z0 ew(x,Zr[Yc])ZW dc=ll(Z0 O Zg-Z0 O[Zy])*Zb p-ll(Z0 P Zg-Z0 P[Zy])*Zb o;gG-=Z0 dz*dc Zk gG<=dL[4].v zU M s=4 Z7(s&&gG>dL[s-1].v)dL[s]=dL[s-1],--s;dL[s]={float(gG),k};}for(qh z:dL)zb z.v>-1e25f zr k=z.di;M p=Z0 bj Zc[Zy],q=Z0 ce Zc[Yc];M h7[]={k,k zT p>k?p:0,q<=k?q:0};zF:h7)zb j>=1&&j<=n&&abs(i-j)>1){M l zL i,j),r zj i,j);er.ql({l,l,r,r,z.v+float(21000.-95*zh 120,abs(i-j)))}zm}}sort(er Zq er ZO,[](qb dn&i,qb dn&j){J i.bK!=j.bK?i.bK>j.bK:array<M,4>{i.u,i.v,i.a,i.b}<array<M,4>{j.u,j.v,j.a,j.b};});qo qS ax Zd Zd;qo qS e8=0 zg e8;M aD zi for(Ya a0:er zI aD>=aE||(!(aD&7)YY Y3)zW zb a0.u==a0.v&&a0.a==a0.b zI ax[a0.u][a0.a]==e8 zU ax[a0.u][a0.a]=e8;}
eC f=h9(a0.u,a0.v),g=h9(a0.a,a0.b);bz c{{f,g}},d{{g,f}};u.d0(c);u.d0(d)zg aD;}}

}

qc ef{qf f3(qb ag&aS,ag&dF,X de,M f9=680){zb&aS==&dF ze dF=aS Zk zl+.008>=de||!Yp av(aS)ze eI::eD f;eI::gb(f,aS,f9,de);ag q=f.i1(f.af)Zk q ZE<=aS ZE YM||!Yp av(q)ze dF=q;zw}}



#ifndef RELAY_MODE
#define RELAY_MODE 2
#endif
qc hL{M iU=RELAY_MODE,aOk,bOk,fK,hQ,dy,hY,aO,hO,mismatch;ZR cP Z5,aY Z5;X gk,b4,iH,iI,c7 Yy av(qb ag&p){zH Yp av(p)ze ag t=p;t.qO zn J t.c==p.c&&t.g==p.g&&t.e==p.e;}qm d0(X t0,zz qb X fN=qp-t0 Zk n<24||fN<.17){cD(t0,qp,qa);J;}++hQ;ag bM Z5{af,af},ge Z5{af,af},p=af,q=p;X t=zl Yy A=eZ(p,bM Zi,zh qp-.11,t+.18*fN),qr,1);iH=zl-t;zH A||!av(p))p=bM Zi;qt++aOk;t=zl Yy found=ef::f3(p,q,zh qp-.09,t+.12*fN),520);iI=zl-t Zk found&&av(q))p=q,++bOk Yy cx=!equal(p.a zT p.a YV af.a zS;dy=cx;gk=p ZE-af.qj zn bM Zw=ge Zw=iU?p:af;zH cx){++hY;ZL cD(zl,qp,qa);J;}qZ da=cq;X qu=zl,eA=t0+.72*fN Z7(zl<eA){qb X i3 zL 1.,(zl-qu)/zk.001,eA-qu zv X db=aa*(.30*pow(.12,i3 zv da^=da<<7;da^=da>>9 Zz da)da=21 Zn i0 zi i0<2;i0++zr i=(i0+aO)%2;qn=bM Za;qH zn cq=da;zM<1536 ZI){++cP Za;cj u Zz ea(u,aQ(12))||!u.ok()zU u.f0 Zo Z3 c+u.dc>B zU X qX=u.dx.g-zk Z3 g,1000)*(zx u.dx.e+u.dc*bC)Zk qX<0&&qX<db*f4[Z1 65535]zU u.apply()zg aY Za Zk qn ZE>ge Za ZE)ge Za=qn zE Z3 c<ak.c)ak=qn;}bM Za=qn;}zH iU&&(!equal(ge Zi.a zT ge Zi.a YV ge Zw.a zS||!equal(bM Zi.a zT bM Zi.a YV bM Zw.a zS))++mismatch zg aO;}cq=da;c7=zl-qu;b4=ge Zw ZE-ge Zi.qj zn M hx=iU==2&&b4>1e-13;fK=b4>1e-13;hO=hx;qn=ge[hx];qR zn qH zn cD(zl,qp,qa);}}qm fS(zz zb zl Y3)J;ZL hZ zn bV::init zn zA 4096 zf{bL Za=-log(-log((i+.5)/4096. zv bL[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qu=zl,ds=hX YH;ZB aV[zq Za]=W[zq Za][zq[Yc]];
M aY zt bT YO fg zt jt zt iy zt jk zt ax zi X bQ=qu Z7(qr){zb(eW&15)==0||aC-ax>=250000){bQ=zl;ax=aC;}zb bQ Y3)J;X an=(bQ-qu)/(qp-qu);qo qf fq Ys zH fq&&an>.60&&n>=31&&qp-bQ>.29){fq ZV ag q Yy hV=bW::d0(q,af,zh qp-.14,bQ+.107 zv
#ifndef SEAM_BLOCKS_KEEP
zb hV&&q ZE>ah YM){qn=q;qR()zg bW::fG;qH zn zM zd k)aV[zq Zg]=W[zq Zg][zq[k+1]];}
#endif
bQ=zl zE bQ Y3)J;an=(bQ-qu)/(qp-qu);}dm::fR(an)zE dm::aO&&an>=dm::ja){ag current=qn;X ci=ah;hI::d0(qp);dm::final(qp);qn=ah>ci+1e-12?af:current;qH zn ZB aV[zq Za]=W[zq Za][zq[Yc]];dm::aO zi bQ=zl zE bQ Y3)J;an=(bQ-qu)/(qp-qu zm eH r YI r.ad=aQ(n zS;M jr=(em&2)?aQ(gr):3 Yt jr zg j zr d=aQ(n zS Yu w=[](YT){J W[zq Zg][zq[k+1]];}zE w(d)<w(r.ad))r.ad=d;}++eW;M lo=n,hi Y0 b3=(em&2)?iY+aQ(hR):4+aQ(14);cj ed[64];zV hA dt;copy_n(zV ik,2,zV bm)Yu cI Z6(M e){zp zq[e],y=zq[e+1];M*p=&W Zc Zf;dt.c4(*p,-zV S*(1+zV bQ)zm;X T=(em&1)?ds:aa*(hX*(1.-an)+.006*an);ag h1,ha=qn;X g9=qn ZE,he=ah;X dU=-1e100;M a8 zi ar::fM ae YI Y2 hE wait Z8 d4{}Yy bw=qa,dP=qa,jK=qa,ee=qa,contains Ys qf bx=qa,bs Ys zM<b3 ZI){r.beta=(k+1==b3)?0.:iK+fI()*(iJ-iK);r.db=aa*i6*(1.-jj*an)*fI zn r.dR=Z3 g*bC;zV bQ=k;r.cQ(wait,k+2<b3,k);r.scan Zo k&&bl&&ed[Yn].b==ed[Yn].c&&zV bm Zi&&aQ(100)<dJ){qh p=&ed[Yn]Zk bl>1){cw<1>(r,p);cw<-1>(r,p ZY zb Z1 1)cw<1>(r,p);qt cw<-1>(r,p Z9 aQ(100)<et&&((Z1 1)?cw<1>(r):cw<-1>(r)))++ek zE k)hM::jf(r.ad,r.ap)Zk ae.av){qI qc ar zg cP;X cF=ae.aD+zk 0.,r.ap)Yy back=cF+dC YH<ae.gS+hM::cX(ae.bi)zE dE==2)back=back&&k<=2 Zk dE==3)back=back&&an>.42 zE back){++gh;ae.reverse(dt);wait=d4;bw=jK;dP=ee Yg k;bx ZV r.qY=ae.other;r.qv=ae.bi;r.ap=ae.gS;r.qE=-1.e100 zg ae.qg;}ae.av Ys}zb r.ap<-1e10 zW X qA=Z3 qj zn M f8=dt.used;zV bQ=k;d4=wait;jK=bw;ee=dP;bw|=dP;cj q=r.qY;ed Zg=q;q.f0 zn
cI(Y8);cI(q.b);cI(q.d)zE q.b!=q.c)cI(q.c);lo zL lo,Y8);hi zj hi,q.d);q.apply()zg d9 Yu cS Z6(M i zr&w=W[zq Za][zq[Yc]];dt.dH(w);aV[zq Za]=w;};cS(Y8);cS(q.d);cS(Y8+q.d-q.c)zE q.b!=q.c)cS(Y8+q.d-q.b);qR zn r.ad=r.qv Zk(Y2 dE&1)&&k+1<b3)dP=wait.apply(q,r.ad);X val=Z3 qj zn bV::sample(r.ad,val)Zk val>dU){h1=qn;dU=val;a8=k ZC bs=bx;contains=bw zE bx)++ar::gv;}zb ar::dE&&ae.qg<ar::f5&&r.ap-r.qE<ar::hh YH&&k+1<b3){X aD=(val-qA)*aq zE aD<r.qE-ar::gs YH){ae.a3=q;ae.other=r.bf;ae.qU=f8;ae.aD=aD;ae.bi=r.aG;ae.gS=r.qE-ar::hU*r.db*3.;ae.av=qr zs zb(d9&63)==0||aC-ax>=250000){bQ=zl;ax=aC zE bQ Y3 zW}zb em&4){X c8=(val-g9)*aq-zh 0,W[zq[r.ad]][zq[r.ad+1]])Zk(Y2 dE&4)&&k+1<b3)c8+=wait.hd Zo c8<-(eA YH+ei*T)&&!ae.av)qs zs dt.iG Zo bV::qg)bV::cH(bV::qg>=b3)zg bT Zk a8&&dU>g9+T/aq*f4[Z1 65535]){qn=h1 zE dU!=g9){++aY;jt+=a8;}qt++jk Zk ah>he){++fg zE contains)++Y2 gf zE bs)++ar::en zs qt{++iy;qn=ha;}zb(em&1)&&bT>=fX){X target=i5*pow(1.-an,fW)+ev;ds=qW(ds*exp(d8*(target-X(aY)/bT)),.004 YH,jq YH);aY=bT zi}zb(em&8)&&qn ZE<ah-24.*T/aq){qn=af;lo zi hi=n;}zb hi>lo zI(hi-lo)*12>n)qH zn qt bu(lo zT hi)ZG lo;i<=hi zf aV[zq Za]=W[zq Za][zq[Yc]];}bV::sync(zm}qc iQ{qI qc dm;M cs Zd,dQ Zd,d6 Zd,qB Zd Zd,ht[gN*8]ZW cO Zd,dG,au,eR,iF;bA by Zd YF hK{ll qj;U qP;M aA,k;}ai[gN*2];M g1(M t,qb bA&ao zr d=t ZH for(;;zr b=qB Zh YC,cf zi zA 8 zf cf+=__builtin_popcountll(ao.a Za&by Zl.a Za);M qg=t-1-(b-d6 Zl)+cf zE qg==d6 Zl)J b zE qg<0||qg>=d)J 0;d=qg zs
qf bc(X qp,M aE,qf ay,ll a7){++dG;aX*as=GA,*qv=GB;aX&aS=as Zi;aS zP M qF Zd,l Zd,o Zd,p Zd,freq Zd zP zB{cs Za YD o Za=ay?V Za.p:V Za.o;p Za=ay?V Za.o:V Za.p;}sort(cs zT cs YV[&](ZT){M z=o Zc*p Zf-o Zf*p Zc;J z?z<0:x<y;});ZB{cnt Za zi bP Za zP qK Za zP by Za zP}U be zt cb=479811351 ZW dV=cU;op Zi YN{zp cs Za;qF Zc YD dQ Za=ay?YQ Zb l:Zb r;l Za=ay?YQ Zb r:Zb l;++freq[dQ Za];qK[l Za]zN i);by[dQ Za]zN i)Zz(i&31))aS ZX[i/32]=be;op Za=(U(p Zc)<<32)+o Zc;dV+=ll(M(be))*p Zc;be+=op Za;cb^=cb<<13;cb^=cb>>7;cb^=cb<<17;bN Za=cb;aS Y4 zN i);aS.qP^=bN Za;}zB{zp cs Za;cO Za zi z1<i zg j zr y=cs Ze zE dQ Za<=l Ze||(ay?cV Zc Zf:aP Zc Zf))cO Za+=o Zc*p Zf-o Zf*p Zc;}dV+=cO Za;Z4 qM=ay?Zb suc:Zb aM Zk qM Zt)aS.aR zN i)Zn y:qM){YU=qF Zf Zz bP Za.b7(j)){bP Za zN j);ce Ze[cnt Ze++]=i zs freq Za+=freq[Zy];d6 Za=i-freq Za Yt 8 zJ{qK Za.a Ze|=qK[Zy].a Ze;by Za.a Ze|=by[Zy].a Ze zs zb dV>a7 ze za t=n;t Yg t)za d zi d zd d)qB Zh YC=d6 Zh<=d?t:qB[t+1]YC;ZA);table Ze Zg=table Ze[k&(Yn)]+(i<=n?op Za:0 zm M qg=1,sz=8 Z7(sz<8*aE)sz*=2;aI Zi.dc=dV;zK zI zO M eB YO dh=a7;qV(ht YL sz*qG(M zv qh gE Z6(){++iF Yf(ai,ai+aE,ai+eB,[](qb hK&a,qb hK&b){J a.qj==b.qj?a.qP<b.qP:a.qj<b.qj;});dh=ai[aE].qj;eB=aE;qV(ht YL sz*qG(M zv zD<eB zg j zr u=ai Ze.qP&(sz-1)Z7(ht Zm)u=(u zS&(sz-1);ht Zm=j+1 zs Zn g zi g<qg zg g){zH(g&63)&&zO Ya z=as[g];M b=g1(t,z Y4)zg au;zA 8 zf{
U mask=z.aR.a Za&qK Zh.a Za&by Zl.a Za Z7(mask zr k=i YX(mask);mask&=mask-1 zg eR;U a=qA(z,k)ZW bp=ll(M(op Zg))*M(a>>32)-ll(M(a))*M(op Zg>>32)-cO Zg ZW v=aI[g].dc+bp zE v>dh zU U qP=z.qP^bN Zg;M u=qP&(sz-1)Z7(ht Zm){Ya ci=ai[ht Zm-1]zE ci.qP==qP){bA x=z Y4,y=as[ci.aA]Y4;x.g2(k);y.g2(ci.k);zH memcmp(&x,&y,qG x)zW}u=(u zS&(sz-1 zm zH ht Zm){ht Zm=++eB;ai[eB-1]={v,qP,g,k};}Yx v<ai[ht Zm-1].qj)ai[ht Zm-1]={v,qP,g,k}zE eB==aE*2)gE(zm}}zH eB ze zb eB>aE)gE zn qg=eB Yt eB zJ{qh u=ai Ze;YT=u.k;cz Zh Ze=(u.aA<<9)|k;aI Ze.dc=u.qj;Ya y=qv Ze;y=as[u.aA];y.qP=u.qP;y Y4.g2(k);y.aR.g2(k)Zn d zi d<cnt Zg zg d){M v=ce Zg YC Zz y Y4.aU(bP[v]))y.aR zN v zm za d=(k>>5)ZC d<=n/32 zg d)y ZX YC-=op Zg;}swap(as,qv zm ag q=qn ZG n,h zi i Yg i zr z=cz Za Zp;Y8[ay?YQ i:i]=cs[z&511];h=z>>9;}q.qO Zo q.c!=aI Zi.dc||q.c>a7 ze qf aW Zd zP zB{zp Y8 Za Zz x||x>n||aW Zc||Zb l>i||Zb r<i ze zQ Zc ZX)zH aW Zf ze aW Zc ZV}qn=q;qR zn zw}qm find(zz za aE:{128,1024,4096})za r zi r<2 zg r){zb aj||zl Y3)J;bc(qp,aE,r,aE==128?ak.c:B zm}}qc iS{qI qc dm Yy ie(Ym p,M*qA,M*bJ,X qp,ag&res){qw M Q=11;M n0=p zy,q zt l[Q]=Z8 a[Q]Zd,o[Q]Zd=Z8 cl Zd=Z8 aB Zd=Z8 c6 Zd[Q]zP U bG[Q],hc zo{qI qc ey;zZ<=n0;i++){aK Za=hv Za=bB Za zi zF=i ZC j<=n0;j++)zb aP[Yo[p[Zy]]][Yo[p[Yj]]])target Za[bB Za++]=j;}zC=n0;i Yg i)++ax,cE(i);zZ<=n0;i++)zb aK Za)hv[aK Za]YD zZ<=n0;i++)zH aK Za zI q==Q ze zF YD j;j=hv Ze zr y=Yo[p[Yj]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zs M qB Zd=Z8 dV Zd,high Zd;zM<n0;k++){zb k)cl Zg=cl[Yn]+(p Zg!=p[Yn]zS zE k&&cl Zg!=cl[Yn])qB[cl Zg]=k;aB[cl Zg]=k;zp Yo[p Zg];dV Zc zi high Zc=n0 ZH qk(dV Zc<n0&&!bZ[dV Zc].b7(x))dV Zc++Z7(high Zc>=0&&!bZ[high Zc].b7(x))high Zc--;}zb q<2 YA m=cl[n0-1],D zt iM[Q][Q];ZK){bG Za=hc zE hc>(~U(0))/(l Za zS ze hc*=l Za ZC zD<i;j++)iM Za Ze=D,D+=(l Za zS*(l Ze zS Zn k:p)Y5<l Za;y++)zb cV[Yo Zg][a Za Zf])c6[Yo Zg]Za=y ZC}qb ll ez=Yh 60 Zk ll(D)*(m zS>1300000||m>12||ll(n0 zS*D>4500000 YA qU[Q],span zi ZK)qU Za=span,span+=l Za ZC Yl d((m zS*D),f((m zS*D),al(m*span*q),mu(al.qx(zv ll hl Zd zP qh bU Z6(M b,M i,M s,YU){J((b*span+qU Za+s)*q+j zm Yu c9 Z6(YT,M i,M s,YU,M t zr y=a Za[s];Ya x=V Zf Yy fail=c6 Zf Ze>t||zk{s+t,dV Zf,qB[cl Zg]})>zh{s+t+n0-l Za-l Ze,high Zf,k});J 4000000000LL*fail+ll(o Za[s]+qA Zg+(q-1)*o Ze Zh)*x.p+ll(bJ Zg)*x.o;}Zn b zi b<m;b++){M v=aB Zl;M gp=bJ[v]-bJ[v+1],go=qA[v+1]-qA[v];ZK){ll x Zx z zo z<=l Za;z++){Ya u=V[a Za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p Yt q;j++)zb i!=j)al[bU(b,i,z,j)]=-x zs}M aO=m?20:0 Zn it zi it<=aO;it++){fill(d Zq d ZO,ez);fill(f Zq f ZO,ez);fill(mu Zq mu ZO,ez);zZ<q;i++)zD<i;j++zr w=l Ze zT h=iM Za Ze;d[h+D*m+l Za*w+l Ze]=f Zp Zx b=m;b>=0;b--)za s=l Za;s>=0;s--)za t=l Ze;t>=0;t--zr r=h+D*b+s*w+t,k=aB Zl ZW&v=d[r]Zk b<m)v=d[r+D]+al[bU(b Yv)]+al[bU(b,j,t,i)]zE s<l Za)v zL v,d[r+w]+c9(k Yv,t zv
zb t<l Ze)v zL v,d[r+1]+c9(k,j,t,i,s)Z9 it<aO)za b zi b<m;b++)ZJ l Za;s++)ZP<=l Ze;t++){M r=h+D*b+s*w+t,k=aB Zl,u=bU(b Yv),v=bU(b,j,t,i)zE s<l Za)f[r+w]zL f[r+w],f[r]+c9(k Yv,t Yw t<l Ze)f[r+1]zL f[r+1],f[r]+c9(k,j,t,i,s zv ll z=f[r]+al Zm+al[v];f[r+D]zL f[r+D],z);z+=d[r+D]-d Zp;mu Zm zL mu Zm,z);mu[v]zL mu[v],z Z9 zO}za b=m ZH b>=0;b--zr dA=aB Zl ZC Yl u(span),cp((q zS*(dA zS,ez),hj(cp);ZK)ZJ l Za;s++){zD<q;j++)zb j!=i)u[qU Za+s]-=al[bU(b Yv)];}M W=dA ZC cp Zi=hj[q*W]zi zM<q;k++)Y5<=dA;y++zr a=k*W+y,z=(q-k)*W+y zE cp Yr!=ez)ZJ zh l Zg,dA-y);s++)cp[a+W+s]zL cp[a+W+s],cp Yr+u[qU Zg+s])zE hj ZM!=ez)ZJ zh l[q-1-k],dA-y);s++)hj[z-W+s]zL hj[z-W+s],hj ZM+u[qU[q-1-k]+s]zm hl Zl=hl[b+1]+cp[q*W+dA]zE it==aO zU ZK)ZJ l Za;s++){ll h=ez Zn v zi v+s<=dA;v++)zb cp[i*W+v]!=ez&&hj[(i zS*W+dA-s-v]!=ez)h zL h,cp[i*W+v]+hj[(i zS*W+dA-s-v])zE h==ez zU ll hs=h+u[qU Za+s]-cp[q*W+dA]Yt q;j++)zb i!=j)hs+=mu[bU(b Yv)]Yt q;j++)zb i!=j){YT=bU(b Yv)ZW z=(hs/q-mu Zg)/(m zS;al Zg+=z zE abs(al Zg)>(Yh 45)ze}}}}Yl().swap(f);Yl().swap(d);Yl iV((n0 zS*D);zZ<q;i++)zD<i;j++){M w=l Ze zT h=iM Za Ze Zn k=n0 ZH k>=0;k--zr b=cl Zg,i8=aB Zl==k&&b<m Zn s=l Za;s>=0;s--)za t=l Ze;t>=0;t--zr r=h+D*k+s*w+t Yu get Z6(ZT){J iV[D*(k zS+h+x*w+y]+(i8?al[bU(b,i,x,j)]+al[bU(b,j,y,i)]:0LL zm ZW z=get(s,t)Zk k==s+t+n0-l Za-l Ze)z+=4000000000000LL;
zb s<l Za&&bZ Zg.b7(a Za[s])&&c6[a Za[s]]Ze<=t)z zL z,get(s zT t)+c9(k Yv,t Yw t<l Ze&&bZ Zg.b7(a Ze Zh)&&c6[a Ze Zh]Za<=s)z zL z,get(s,t zS+c9(k,j,t,i,s zv iV[r]=z zs zb zO}qi hH{ll aD;U key;M qz,aA;};qe<hH>bR={{0 YL 0,-1}};M ht zL n0+2,19);zY index(1<<ht);qe<pair<ll,M>>cK={{0,0}};M eB zi qk(!cK Zt){pop_heap(cK Zq cK.qp(zv qh[f,g]=cK.back zn cK.pop_back Zo bR[g].qz<0 zU bR[g].qz=~bR[g].qz Zz(++eB&255)&&zO hH qn=bR[g];M x[Q],k zt fl zi ZK)x Za=Z3 key/bG Za%(l Za zS,k+=x Za,fl+=o Za[x Za]zE k==n0){res=ak Z7(k)res.a[p[--k]]=~bR[g].qz,g=bR[g].aA;zw}ZK)zb x Za<l Za){M y=a Za[x Za]Zz bZ Zg.b7(y)zU qf ok ZV zD<q;j++)zb x Ze<c6 Zf Ze)ok Ys zH ok zU U key=Z3 key+bG Za;M h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Z7(index Zp&&bR[index Zp].key!=key)h=(h zS&((1<<ht)-1)ZW dz=Z3 aD+ll(fl+qA Zg)*V Zf.p+ll(bJ Zg)*V Zf.o Zz index Zp zI bR zy>=200000){J qa;}index Zp=bR.qx zn bR.ql({Yh 60,key YL 0}zm M id=index Zp;Ya u=bR[id]zE u.qz<0||u.aD<=dz zU u={dz,key,y,g};M z0=k+1==n0?m:cl[k+1],h0=D*(k zS ZW h2=dz*(q-1)+hl[z0]zg x Za Zn z zo z<q;z++)zD<z;j++)h2+=iV[h0+iM ZM Ze+x ZM*(l Ze zS+x Ze]Yg x Za Zk cK zy>=450000 ze cK Z2(-h2,id);push_heap(cK Zq cK ZO zm}J qa;}ll au,eR;M ia,fY Yy jb(Ym p,X qp zr m=p.qx Zo m<=1)zw M qF Zd,qA Zd,bJ Zd,lo Zd,hi Zd;bA all;zB qF[Yo Za]YD zC:p)all zN Yo Za);U qP zt random=37499816439ULL Yt m zJ{zp Yo[p Ze],l=Zb l,r=Zb r;bP Zc zP zQ Zc ZX)zb YS(y))bP Zc zN y);qt l zj l,qF Zf zS;
zQ Zc Zu)zH YS(y))r zL r,qF Zf-1);lo Zc=l;hi Zc=r Zn t zi t<m zg t)zb l<=p Zh&&p Zh<=r)bZ Zh zN x)YE<<13 YE>>7 YE<<17;bN Zc=random;qP^=random;}M o zt w YN zH YS(Yo Za))w+=V[Yo Za].p ZG 1,t=0 zc{zp Yo Za Zk YS(x)){qA Zh=o;bJ[t++]=w;}qt o+=Zb o,w-=Zb p;}ag q zE ie(p,qA,bJ,qp,q))goto gc;{bA jE Zd zP za z:p zr y=Yo ZM Zn h:p){zp Yo Zp Zk y==x||hi Zc>hi Zf||cV Zc Zf||cV Zf Zc zU qf ok=qr Zn a:V Zf Zu)zb YS(a)&&!aP Zc Yr&&lo Yr<=hi Zc){ok Ys qs;}zH ok zU M a=V Zf.o-Zb o,b=Zb p-V Zf.p ZW d=ll(V Zf.o)*Zb p-ll(Zb o)*V Zf.p zE a<0||b<0 zI d<=0||m>96 zU za t zo t<=n&&d>=0 zg t)zb t!=x&&t!=y zr gV=YS(t)?lo Zh:qF Zh,ct=YS(t)?hi Zh:qF Zh Zk ct>zk lo Zc,lo Zf)&&gV<hi Zc)d+=zh 0LL,ll(a)*V Zh.p+ll(b)*V Zh.o zm}zb d>0||(d==0&&x<y))jE Zf zN x Z9 zO}qi cu{bA ao;U h;M bh ZW val;};qe<cu>a,b;qe<qL>qT;qo M eb[1<<17];M qu Zd;a.assign(1,cu{all,qP YL 0});qT ZU ZP<m zg t){qu Zh=qT.qx Zo qu Zh>12000000 ze qV(eb YL qG eb);b ZU zD<(M)a zy zJ{zH(++au&63)&&zO Ya u=a Ze;bA aR Zn z zi z<8 zg z){U f=u Y4.a ZM&bZ Zh.a ZM Z7(f zr y=z YX(f);f&=f ZH zH u Y4.aU(bP Zf))aR zN y zm}za z zi z<8 zg z){U f=aR.a ZM Z7(f){M y=z YX(f);f&=f-1 zE aR.aU(jE Zf))Y zg eR ZW qj=u.val+ll(u.bh+qA Zh)*V Zf.p+ll(bJ Zh)*V Zf.o;bA ao=u Y4;ao.g2(y);U h=u.h^bN Zf;M id=h&131071 Z7(eb[id]){Ya v=b[eb[id]-1]zE h==v.h&&!memcmp(&v Y4,&ao,qG ao)zW
id=(id zS&131071;}zH eb[id]zI b zy==65536 ze b.ql({ao,h,u.bh+V Zf.o,Yh 61});eb[id]=b.qx zn qT.ql(0 zm YT=eb[id]-1 zE qj<b Zg.val)b Zg.val=qj,qT[qu Zh+k]=(j<<9)|y zs}zb b Zt ze a.swap(b zm q=ak ZG m-1,k zi i>=0 Yg i){qL h=qT[qu Za+k];Y8[p Za]=h&511;k=h>>9 zs gc:q.qO zn M aW Zd zP zB{zp Y8 Za zE x<1||x>n||aW Zc||Zb l>i||Zb r<i ze zQ Zc ZX)zH aW Zf ze aW Zc zo}zb q.c<ak.c){qn=q;qR(zm zw}qm d0(zz qe<qe<M>>a9(1);zB a9 Zi.ql(i)Z7(!a9 Zt YY<qp){qh p=qY(a9.back(zv a9.pop_back zn M m=p zy,a zt b zt af zi zA m zf{M lo=n,hi zi zF YD j<m zJ{Ya v=V[Yo[p Ze]];lo zL lo,v.l);hi zj hi,v.r)Zk i&&lo<=p[Zy])qs zE j+1<m&&hi>=p[j+1]zU M d zL j+1-i,m-Yj+i)zE d>af)af=d,a=i,b=j+1 zs zb af){a9 Z2(p.qD()+a,p.qD()+b);p.erase(p.qD()+a,p.qD()+b);a9.ql(qY(p)ZY{++ia Yt m zJ bZ Ze zP fY+=jb(p,qp zm}}}qc iT{M fZ zi qf bp(ZT){J Zb r<V Zf.l||(aP Zc&cV Zf).any(zm qm d0(){zG){fZ+=erase_if(Zb suc,[&](M y){J bp(x,y zm);erase_if(Zb aM,[&](M y){J bp(y,x zm zm}}qc SP{qi bH{M O,P;zY v;};M jg,jm,fz Yy qA(qb bH&a,qb bH&b){J ll(a.P)*b.O>ll(b.P)*a.O;}qe<qe<M>>b2(ZS ao,qf gZ){qe<qe<M>>z Z7(ao.any()){size_t x=ao._Find_first zn ao.qH(x);z Z2(1,x);Ya v=z.back zn for(size_t i zi i<v zy zf{M u=v Za Yu mask=cV Zm|aP Zm;mask=(gZ?mask:~mask)&ao;ao^=mask;for(size_t y=mask._Find_first zn y<N;y=mask._Find_next(y))v.ql(y);}}J z;}qf bc(Ym fi,qe<bH>&out,zz zb zO++fz zE fi zy==1){zp fi Zi;Yb ql({Zb o,Zb p,{x}});zw}
ZS mask Zn x:fi)mask zN x)Yu z=b2(mask,qr)Yy b8=z zy>1;zH b8){z=b2(mask,qa)zE z zy==1 ze sort(z Zq z ZO,[](Ym a,Ym b){J aP[a.front()][b.front()];})zg jm;}qt++jg;for(Z4 v:z){qe<bH>p Zz bc(v,p,qp)ze for(Ya j:p){Yb ql(qY(j zv qk(!b8&&out zy>=2&&qA(Yb back(),out[out zy-2])){bH b=qY(Yb back(zv Yb pop_back zn Ya a=Yb back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v ZO,b.v Zq b.v.qp(zv}}}zb b8)stable_sort(out Zq out ZO,qA);zw}qf jc(ag&q,zz zG)zb Zb l>1+(M)cV Zc.qg()||Zb r<n-(M)aP Zc.qg()ze zY z(n);iota(z Zq z ZO,1);qe<bH>eU;zH bc(z,eU,qp)YA p zt at Zd zP for(Z4 b:eU)za x:b.v){at Zc=++p;Y8[p]=x;}zb p!=n ze zG zI at Zc<Zb l||at Zc>Zb r ze zQ Zc Zu)zb at Zc>=at Zf ze}q.qO zn zw}qm cq(zI n<20)J;ag z zE jc(z,zl+.014)&&z.c<=B){qn=z;qR(zm}}

M main(){read zn ak.c=Yh 62;construct(0.)zE n>1){zA 65536 zf f4 Za=log((i+.5)/65536.);zA 8&&(!aj||i<2)zf construct(fI()*.25)Zz aj)SP::cq zn zH aj){dM::fV zn construct(0.,qr);zH aj){qn=ak;gK(bI*.8 zm zH aj)hD::aF(bI*.81)Zz aj)iS::d0(bI*.26);zH aj)iQ::find(bI*.68 zm qn=ak;qH zn zH aj)cD(zl,bI,qr)Zk aj YY+.002<bI){iT::d0 zn ZL h6(Q+n*85000.);X fr=.09;fh zn X bQ=zl;hL::d0(bQ,bQ+(bI-bQ)*fr);fS(bI zm}Ya res=aj?af:ak;

zB printf("%d%c",res.a Za," \n"[i==n]zm
