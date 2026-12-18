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
#define Zn qa qd&
#define Zo [b]
#define Zp zf za
#define Zq out.
#define Zr qa am&
#define Zs =read zn
#define Zt ;za
#define Zu bitset<N>
#define Zv =[&]
#define Zw .qi()
#define Zx .clear zn
#define Zy (aS-qr)/(qm-qr);
#define Zz zD<=n/8 zI za k zo k<256 ze k zt i=j*8+zj k
#define ZA ;ll
#define ZB 1<<
#define ZC zV po
#define ZD zB<
#define ZE aS=zi zE aS>=qm
#define ZF fill(bX+l,bX+p zZ fl)
#define ZG -1;
#define ZH zx zb
#define ZI zm qw
#define ZJ za s zf s<=
#define ZK qd&
#define ZL =qo;
#define ZM <-zU S/2
#define ZN .suc
#define ZO za k zf k
#define ZP zE!
#define ZQ z1 zc j
#define ZR i-1
#define ZS [h]
#define ZT J i,J j
#define ZU za y
#define ZV qb<
#define ZW 1LL<<
#define ZX .emplace_back
#define ZY +1;
#define ZZ qa zQ&
#define Z0 qa J
#define Z1 a.a
#define Z2 >=0;
#define Z3 [z]
#define Z4 ze k
#define Z5 qw zb
#define Z6 j-1
#define Z7 ea()&
#define Z8 bU zY fi;all=Y;qj
#define Z9 D>0?
#define Ya ;zD<
#define Yb +n zZ 0
#define Yc &&zi
#define Yd make_unique<array<array<iV,2>,N
#define Ye ;qk
#define Yf ;qd
#define Yg u.b=u.
#define Yh qn.
#define Yi ax zM ax,
#define Yj al.a
#define Yk [a]
#define Yl ={},
#define Ym ;qf
#define Yn ;i++
#define Yo ,i,s,j
#define Yp zt y=
#define Yq zm zb
#define Yr zH i=
#define Ys qH zn
#define Yt k-1
#define Yu [d]
#define Yv (J i)
#define Yw zh J
#define Yx ;random^=random
#define Yy *aa
#define Yz zp[i+1]
#define YA bb<Y>(ac,ac+t,ac+u);qw za u
#define YB <=qm ze
#define YC ,0,
#define YD p[a+1]
#define YE n+1-
#define YF bO>0?
#define YG all.ci
#define YH =i;
#define YI *p=zp
#define YJ *64+qq
#define YK template<qf reverse>qg qs
#define YL q.a
#define YM beta*max(-250000,zg 0,qK)
#define YN +=100.*(exp(ae)-exp(a6))/
#define YO zf J
#define YP qv J
#define YQ qg J
#define YR out,
#define YS bW::
#define YT [r]
#define YU ;j++
#define YV .ao
#define YW zf zC
#define YX zf ll
#define YY zH y:
#define YZ long long
#define Y0 f.qP.
#define Y1 eF*jitter
#define Y2 [m]
#define Y3 J x,J
#define Y4 ;ql
#line 16 "TouchQuay-pass1.cpp"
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
#define qj break
#define qk while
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
#define qw else
#define qx unsigned
#define qy mask
#define qz include
#define qA right
#define qB rank
#define qC before
#define qD left
#define qE sizeof
#define qF nth_element
#define qG release
#define qH reset
#define qI base
#define qJ prev
#define qK weak
#define qL assess
#define qM hash
#define qN retain
#define qO second
#define qP move
#define qQ span
#define qR last
#define qS memcpy
#define qT static
#define qU high
#define qV using
#define qW memset
#define qX clamp
#define za for(J
#define zb if(
#define zc <=n;++
#define zd ;++i)
#define ze ;++
#define zf =0;
#define zg min(
#define zh )I Y;
#define zi cpu()
#define zj __builtin_ctz(
#define zk =max(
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
#define zA )qj;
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
#define zN .set(
#define zO .qm(),
#define zP t zo t zc t
#define zQ qb<J>
#define zR X qm){
#define zS .empty()
#define zT ={};
#define zU ab::
#define zV ll(
#define zW +1.e-13
#define zX +1)
#define zY ){++
#define zZ +1,
#define z1 zF zo j
#define z2 zB zc i)
#line 16 "TouchQuay-short.cpp"
qV qc std;qV ll=YZ;YP N=508;X bR=4.52;qg X zi{I clock()*(1./CLOCKS_PER_SEC zm qc hN{char eX[ZB 16];zq 0,y zf YQ qp(zJ x>=y){x zf y=(J)fread(eX,1,qE eX,stdin)ZP y)I 0;}I eX[x++];}ll read(qf f=Y zt c=qp zn qk(c<=32&&c)c=qp zn ll a zf qk(c>='0'&&c<='9'){a=a*10+c-'0';c=qp(Yq f zt k=1000;a*=k zE c=='.'){c=qp zn qk(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp(zm}}I a zu uint64_t dL=14536031621304249141ULL;qg uint32_t ea(){dL^=dL<<7;dL^=dL>>9;I(uint32_t)dL;}YQ aU(J n){I J((uint64_t(ea())*n)>>32 zm qg X fE(){I(ea()+.5)*0x1p-32;}ql aN{J g,e;};qg aN operator+(aN a,aN b){I{a.g+b.g,a.e+b.e};}qg aN operator-(aN a,aN b){I{a.g-b.g,a.e-b.e};}ql eK{J l,r,o,p;zQ aW,suc;};J n,m ZA B,dM;X br;eK V Ze;J Q;aN E Ze Ze;J b2 Ze,nt;Zu b6 Ze,aK Ze;J dl Ze Y4 am{J a Ze zT ll c YO g zz e zf qs qL(){c=dM;g=Q;e YX o YW{zq a Za;c+=o*Zb p;o+=Zb o;aN s=E[a[ZR]]Zc;g+=s.g;e+=s.e zu X qi()qa{I(g==0&&n>1?-60.:log((X)max(g,1)))-c*br-zv e zu qn,ag,al;X ae=-1e60 Ym aj=Y;qs read(){qV hN::read;n Zs ll L Zs B Zs br=1./B;zC{Q+=read(1);eK&h=V Za;h.o Zs h.p Zs dM+=L*h.p+read()*h.o;}zC ZQ)E Za Zd.g=read(1);zC ZQ)E Za Zd.e=read(1);m Zs za zl<=m zd{J u=read(),v Zs V Zk ZN.qe(v);V[v].aW.qe(u zm J cnt Ze;zC{V Za.l Zs V Za.r Zs zG(cnt Za=(J)V Za.aW zr))b2[nt++]YH}ZD n zd{zq b2 Za;Zb l zk Zb l,1+(J)b6 Zc.qh(zx ZU:Zb suc){V Zf.l zk V Zf.l,Zb l zX;b6 Zf|=b6 Zc;b6 Zf Zc=qo ZP--cnt Zf)b2[nt++]=y zu
za i=n ZG i Z2--i){zq b2 Za;Zb r zM Zb r,n-(J)aK Zc.qh(zx ZU:Zb aW){V Zf.r zM V Zf.r,Zb r-1);aK Zf|=aK Zc;aK Zf Zc ZL}++dl[Zb r]zu qs qN(){zb Yh c<al.c)al=qn zE Yh c<=B){X v=Yh qi Zj v>ae){aj ZL ag=qn;ae=v zu}qc dN{ql hF{J u,d9 ZA fc;}Y4 Cut{ZV hF>dP[N+2];J fj[N+2],dq[N+2],q[N+2];qT YP S zz T=N;qs dt(Y3 y,ll ax){dP Zc.qe({y,J(dP Zf zr),ax});dP Zf.qe({x,J(dP Zc zr)-1,0}zm qf bfs(){qW(fj YC qE fj);fj Zl zo q Zl YO h zz t zo qk(h<t){zq q[h++];for(ZK a:dP Zc)zb a.fc>0&&!fj[a.u])fj[a.u]=fj Zc zZ q[t++]=a.u;}I fj[T];}ll push(J x,ll ax){zb x==T)I ax zH&k=dq Zc;k<(J)dP Zc zr Z4){hF&a=dP Zc Zg zE a.fc>0&&fj[a.u]==fj Zc zX{ll z=push(a.u,zg ax,a.fc ZH z>0){a.fc-=z;dP[a.u][a.d9].fc+=z;I z zu}fj Zc zf I 0;}qs eD(){qk(bfs()){qW(dq YC qE dq)Ye(push(S,ZW 60)>0){}}}};Cut gz;J c8 Ze,c0;X pr Ze;qs fy(ZZ s){ll O zz P=0 ze c0 Zt x:s)O+=Zb o,P+=Zb p,c8 Zc=c0,gz.dP Zc.clear Zj s zr>1){gz.dP Zl Zx gz.dP Ze Zx za x:s){ll z=Zb p*O-Zb o*P Zi z>0)gz.dt(0,x,z);Z5 z<0)gz.dt(x,N,-z)YY Zb aW)zb c8 Zf==c0)gz.dt(x,y,ZW 58 zm gz.eD zn zQ a,b zH x:s)(gz.fj Zc?a:b).qe(x);zG a zS&&!b zS){fy(a);fy(b);I zu X f=5.*P/(O+5.*P)zH x:s)pr Zc=f;}qs fV(){zQ all(n);iota(all zw all zO 1);fy(all zm}qf ju(J l,J r,zR J k=r-l+1 zE k<2||k>20 Yw id Ze Yl pr[21]Yl ok[21]zT J a[21];ZD k zd{zq zp[l+i];a Za=x;id Zc=ZB i;}ZD k zd{zq a Za YY Zb aW)pr Za|=id Zf Ya k zI zb l+j>=Zb l&&l+j<=Zb r)ok Zd|=ZB i;}
Z0 L=ZB k;qv ll gx=ZW 61;qT ll f[ZB 20];qT J f9[ZB 20];qT qx char bN[ZB 20];fill(f zZ f+L,gx);f Zl zf f9 Zl Zp s zf s<L-1 ze s)zb f[s]!=gx zJ(s&8191)==0 Yc>qm Yw v=ok[zs s)]&~s Ye(v zt j=zj v);v&=v-1 zE pr Zd&~s)Z;J t=s|(ZB j);eK&h=V[a Zd]ZA g=f[s]+zV f9[s])*h.p zE g<f Zh){f Zh=g;f9 Zh=f9[s]+h.o;bN Zh=j zu}zb f[L-1]==gx Yw z=L-1 Yr r;i>=l;--i zt j=bN Z3;z^=ZB j;zp Za=a Zd;}zy}qs gH(X qm zt hm zz l zo za zl<=n Yc<qm zd{hm zk hm,V[zp Za].r)Zi hm==i){ju(l,i,qm);l=i+1 zu Yh qL zn qN(zm qc bk{qV Bits=Zu;qV U=uint64_t Y4 Lot{U free[8]{},aI YO qp Ze,qJ Ze,qU zz a2 zz qB zf qs open(){qp Zl zo za zP){qp Zh=t ZY qJ Zh=t ZG J q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qJ[n+1]=n;}qs put(J x){J q=x>>6;U aA=free[q]&(~U(0)<<(x&63 zx zG aA){U qy=aI&(~U(0)<<(q+1 zx zG qy){qU=n ZY I;}q=qq(qy);aA=free[q];}J j=q YJ(aA);free[q]^=aA&-aA ZP free[q])aI^=U(1)<<q;qU zk qU,j)zE j<=a2){--qB zE j==a2)a2=qJ Zd;}qp[qJ Zd]=qp Zd;qJ[qp Zd]=qJ Zd;}J qr(J d zJ d<=0)I 1 Ye(qB<d)++qB,a2=qp[a2]Ye(qB>d)--qB,a2=qJ[a2];I a2+1 zu;Bits bH(Z0*eu,J k zJ k<1||k>n)I{};J l=1,r=YE k;Bits ip,aW,dG;ZD k zd{zq eu Za zE ip Zc||aW Zc)I{};l zk l,Zb l-i);r zM r,Zb r-i)zE l>r)I{};ip zN x);aW|=b6 Zc;dG|=aK Zc;}aW&=~ip;dG&=~ip zE(aW&dG).any())I{};J bq Ze{},link Ze{};zC zG ip Za zJ aW Za)l zk l,V Za.l zX zE dG Za)r zM r,V Za.r-k);J d=aW Za?1:V Za.r;link Za=bq Yu;bq Yu YH}zb l>r)I{};Lot p;p.open zn J m zz delta Ze{}zH b zo b zc b){
zF=bq Zo;j;j=link Zd){p.put(dG Zd?n+1:V Zd.l)ze m;}J h=b-k+1 ZP m||p.qU<h)Z;
#line 77 "TouchQuay-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
za t=1,v zf t<=r ze t){v+=delta Zh ZP v&&t>=l)ans zN t zm I ans zu qc hK{YP K=20;qV U=qx;J qD Ze,qA Ze,cX Ze Ze,db Ze[K],de Ze[K],aB Ze,c5 Ze ZA aw,eS,i6;J width Ym gk(zR zC{zG(i&31)Yc>qm zh qd bH=bk::bH(&i,1)zE bH.none()Yw a=1,b=n Ye(!bH Yk)++a Ye(!bH Zo)--b;qD Za=a;qA Za=b;}fill(dl,dl Yb);zC{V Za.l=qD Za;V Za.r=qA Za ze dl[qA Za];}zy}ll eh[K][2][1024];qg ll at(J s,J c,J j){I cX[db[s][c]][db[s]Zd];}qf bm(zR width YO id Ze Yl qI Ze Yl used zf fill(aB,aB Yb);fill(c5,c5 Yb)zH zP){zL)zb Zb l==t zt h=zj~U(used ZH h==K){width=K ZY I Y;}width zk width,h zX;id Zc=h;used|=ZB h;zF=t;j<=Zb r zI db Zd ZS=x;c5[Zb r]|=ZB h;}aB Zh=used;used^=c5 Zh;}zb zi>qm||!width zh ll lower=dM;zC z1<i zI{J u=V Za.o*V Zd.p,v=V Zd.o*V Za.p;J ag=(aK Za Zd||V Za.r<=V Zd.l)?u:(aK Zd Za||V Zd.r<=V Za.l)?v:zg u,v);lower+=ag;cX Za Zd zk 0,u-ag);cX Zd Za zk 0,v-ag Yq lower>B zh Z0 qt=ZB width,aA=width/2,lo=ZB aA,hi=qt>>aA;J cC[K+1]Yl bn zz fY zf zQ key(qt)Ya qt zI key Zd=cC[zs j)]++zH zP){fY+=zs c5 Zh);qI Zh=bn;bn+=cC[t-fY];}zb zi>qm zh qv ll gx=ZW 61;ZV qx char>dX(bn);ZV ll>an[]={ZV ll>(qt,gx),ZV ll>(qt,gx)};zQ aI[2];an Zl Zl=lower;aI Zl.qe(0)zH zP zJ zi>qm Yw a=(t-1)&1,b=1-a;aI Zo Zx ll constant[K]zH h zf h<width ze h)zb aB Zh>>h&1){zq db Zh ZS,q Zp y:Zb aW)zb V Zf.r>=t)q|=ZB id Zf;de Zh ZS=q ZA z zf ZQ)zb V Zd.r>=t)z+=cX Zc Zd;constant ZS=z;z1<lo zI eh ZS Zl Zd=eh ZS Zl[j&(Z6)]+at(t,h,zj j zx
z1<hi zI eh ZS[1]Zd=eh ZS[1][j&(Z6)]+at(t,h,aA+zj j)zm za s:aI Yk){zG(++aw&8191)Yc>qm zh ll qi=an Yk[s];an Yk[s]=gx;J ah=aB Zh&~s,cV=ah&c5 Zh zE cV zJ cV&(cV-1))Z;ah=cV;}qk(ah){J h=zj ah);ah&=ah-1 zE de Zh ZS&~s)Z;J qp=(s|(ZB h))&~c5 Zh ze eS ZA v=qi+constant ZS-eh ZS Zl[s&(lo-1)]-eh ZS[1][s>>aA]zE v>B zY i6;Z;}zb v>=an Zo[qp])Z Zi an Zo[qp]==gx)aI Zo.qe(qp);an Zo[qp]=v;dX[qI Zh+key[qp]]=h zu zb aI Zo zS zh}am q=qn;J s Zp i=n;i;--i zt h=dX[qI Za+key[s]];YL Za=db Za ZS;s=(s|c5 Za)^(ZB h zm q.qL Zj s||q.c!=an[n&1]Zl||q.c>B Yw qB Ze zT zC{zq YL Za ZP x||x>n||qB Zc||Zb l>i||Zb r<i zh ZU:Zb aW)zG qB Zf zh qB Zc YH}qn=q;qN zn zy}qs aF(zR zG gk(qm))I;qn=al;gH(qm)ZP aj)bm(qm zm}X a9 Ze;qs construct(X cE,qf iso=Y zt cnt Ze,rem Ze zT X iU Ze ZA O Ze,P Ze Yr n ZG i Z2--i){zq b2 Za;O Zc=Zb o;P Zc=Zb p;cnt Zc=Zb aW.qt zn ZK s=Zb suc Zi s zr>1)sort(s zw s zO[&](ZT){I O Za*P Zd<O Zd*P Za;})Zt y:s)zb V Zf.aW zr==1&&O Zc*P Zf>O Zf*P Zc){O Zc+=O Zf;P Zc+=P Zf;}a9 Zc=iU Zc=5.*P Zc/(O Zc+5.*P Zc)+cE*(fE()-.5)zE iso)iU Zc=dN::pr Zc+cE*(fE()-.5);rem Zc=dl Zc;}za zP zt ay=t,q zf qk(ay<n&&(q+=rem[ay])<ay-t zX++ay;X key=-1.e80;J x zf ZQ)zG cnt Zd&&V Zd.l<=t&&V Zd.r<=ay&&iU Zd>key){x=j;key=iU Zd;}
#line 118 "TouchQuay-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
J ix Ze,po Ze,pp Ze,bC Ze,ba Ze;J sl Ze,sr Ze;aN cS Ze;J gI Ze;YQ le(J x){J v=bC Zc zE v)I v;v=Zb l YY Zb aW)v zk v,ix Zf zX;I bC Zc=v;}YQ ri(J x){J v=ba Zc zE v)I v;v=Zb r YY Zb suc)v zM v,ix Zf-1);I ba Zc=v;}qg qs bF(J l,J r,qf qH=Y zt*a=zp Yr l;i<=r zd{zq a Za;eK&h=V Zc;ix Zc YH po Za=po[ZR]+h.o;pp Za=pp[ZR]+h.p;sl Za=i-h.l;sr Za=h.r-i;cS[ZR]=E[a[ZR]]Zc;zG qH){za u:h.aW)ba Zk Zp u:h ZN)bC Zk zf}}cS YT=E[a YT][a[r+1]];}qs qH(){qW(bC YC qE bC);qW(ba YC qE ba);bF(1,n,qo zm qg qf shift(J b,J c,J d){zG d)zy J*z=d>0?sr:sl;J h=abs(d);zF=b ZY j<=c zI zb z Zd<h zh zy}qg qf jG(J a,J b,J d){zb b==a zX I ri(zp Zo)>=d Yr b;i>a;--i zJ sr Za<d-b zh zF:V[zp Za]ZN)zb ix Zd>b&&ix Zd<=d zh}zy}qg qf d9(J a,J c,J d){zb c+1==d)I le(zp Yu)<=a+1 Yr c ZY i<=d zd{zb sl Za<c-a zh zF:V[zp Za].aW)zb ix Zd>a&&ix Zd<=c zh}zy}ql cI{J a,b,c,d ZA dc;aN dx;qg qf ok()qa{zb b==c zJ b-a<=d-c)I jG(a,b,d)&&shift(c,d,a-b);I d9(a,c,d)&&shift(a,b,d-c zm I jG(a,b,d)&&d9(a,c,d)&&shift(b,c,d-c-(b-a)zm qg qs g5(zt YI zE b==c){dx=E[p Yk][p[b+1]]+E[p Zo][p[d+1]]+E[p Yu][YD]-cS Yk-cS Zo-cS Yu;dc=ZC Yu-po Zo)Zm)*(pp Yu-pp Zo ZI{dx=E[p Yk][p[c+1]]+E[p Yu][p[b+1]]+E[p[c]][YD]+E[p Zo][p[d+1]]-cS Yk-cS Zo-cS[c]-cS Yu;dc=ZC Yu-po Zo)Zm)*(pp Yu-pp Zo)+ZC Yu-po[c])*(pp[c]-pp Zo)-ZC[c]-po Zo)*(pp Yu-pp[c]zm}qg qs apply(zt YI;zq b-a,y=c-b,z=d-c;
zG y zJ x<=z){qS(gI,p+a zZ x*4);memmove(p+a zZ p+b zZ z*4);qS(p+a+z zZ gI,x*4 ZI{qS(gI,p+b zZ z*4);memmove(p+a+z zZ p+a zZ x*4);qS(p+a zZ gI,z*4 zm}Z5 x==z){za zl<=x zd swap(p[a+i],p[c+i]ZI{qS(gI,p+a zZ x*4);qS(gI+x,p+c zZ z*4);memmove(p+a+z zZ p+b zZ y*4);qS(p+a zZ gI+x,z*4);qS(p+c+z-x zZ gI,x*4 zm Yh g+=dx.g;Yh e+=dx.e;Yh c+=dc zE y&&x==z){J u=po Zo,v=pp Zo;bF(a zZ b);u=po Zo-u;v=pp Zo-v zH k=b ZY k<=c Z4){po Zg+=u;pp Zg+=v;}bF(c zZ d);}qw bF(a zZ d zm};X aa zo J gl Ze,hz Ze Ze;qs ie(X ar){X s zz s2 YO qh YW{qd h Zv(J j){I E Za Zd.g-ar*zv E Za Zd.e;};J t zf ZQ)zb i!=j&&!b6 Za Zd&&V Za.l+1<=V Zd.r&&V Zd.l<=V Za.r zX{zb aK Za Zd&&(aK Za&b6 Zd).any())Z;hz Za[t++]=j;s+=h(j);s2+=h(j)*h(j)ze qh;}sort(hz Za,hz Za+t,[&](Y3 y){I h(x)>h(y zm);gl Za=t;}zb qh)aa zk 50.,sqrt(max(0.,s2/qh-(s/qh)*(s/qh)))zm YQ c4(J h zt t=Z7 7 Zi t<2)I h zE t<5)I zg h,12)zE t==5)I zg h,4);I 1+aU(h zm YQ length(){I 1+zj(Z7 0x3fff)|0x4000 zm qg qf gi(cI&u,J f2){J i=1+aU(n),x=zp Za zE f2<4){qf i7=Z7 1;J h=i7?ri(x)-i:i-le(x)zE h<1 Yw j=1+aU(c4(h ZH i7){u.a=i ZG Yg c YH u.d=i+j;}qw{u.a=i-j ZG Yg c=i ZG u.d YH}zb f2>=2&&j>1){zb i7)u.c=u.d ZG qw Yg a+1 zu Z5 f2<8 zJ i==n Yw j=i+1+aU(c4(n-i zx u.a=i ZG u.d=j Zi f2<6 zJ Z7 1)u.c=u.b zM i+length()-1,Z6);qw Yg c zk i,j-length()ZI{J l=length(),r=(Z7 1)?l:length Zj l+r>j-i+1 zh Yg a+l;u.c=u.d-r zu qw{J k=gl Zc ZP k Yw v=hz Zc[aU(zg k,8+aU(48)))];J j=ix[v]zE i+1==j zh
J t=length Zj i+1<j zJ Z7 1){u.a YH Yg c=j ZG u.d zM n,j+t-1 ZI{u.a zk 0,i-t);Yg c YH u.d=Z6 zu qw{u.a=j ZG u.d YH Yg c=(Z7 1)?zg ZR,j+t-1):max(j,i-t zm}zy}ll iM zz ia zz fO zf X hc[65536];qs eM(X qr,X bw,qf an){zG(bw>qr))I;X dZ=an?2.5e8:aa*.65;X fB=an?4e4:aa*.038 zH hV zf ze hV){X f=(zi-qr)/(bw-qr)ZP(f<1.)zA X T=dZ*pow(fB/dZ,f)zH k zf k<4096 Z4){cI v ze iM ZP gi(v,aU(an?8:12))||!v.ok())Z ze ia;v.g5 zn zG an&&Yh c+v.dc>B)Z;X e6=an?-X(v.dc):v.dx.g-max(Yh g,1000)*(zv v.dx.e+v.dc*br)Zi e6<0&&e6<T*hc[Z7 65535])Z;v.apply()ze fO;qN Zj an&&aj)I zu}alignas(64)J W Ze Ze,aO Ze;X ar;qc hP{J lo Ze,hi Ze,k0 Ze,delta Ze Ze ZA y0 Ze Ze;qs load(){za x zo x<=n;x++zt a zz b YX z Zp zl<=n Yn)zb i!=x zt c=V Za.o*Zb p,d=Zb o*V Za.p Zi b6 Zc Za||V Za.r<=Zb l zY a;}qw zG aK Zc Za&&Zb r>V Za.l){delta Zc[b++]=c-d;z+=max(0,d-c zm}k0 Zc=a;lo Zc zk a,Zb l-1);hi Zc zM a+b,Zb r-1);sort(delta Zc,delta Zc+b);y0 Zc Yk=z Zt t zf t<b;t++)y0 Zc[a+t+1]=y0 Zc[a+t]+delta Zc Zh zu ll i4(Y3 y){J a zk lo Zc,lo Zf-1),b zM hi Zc,hi Zf-1)zE a>b)I ZW 55 Ye(a<b zt t=(a+b)/2 Zi delta Zc[t-k0 Zc]+delta Zf[t+1-k0 Zf]<0)a=t ZY qw b=t;}J d=aK Zc Zf||Zb r<=V Zf.l?0:max(0,Zb o*V Zf.p-V Zf.o*Zb p);I max<ll>(d,y0 Zc Yk+y0 Zf[a+1]-d zm}J wk Ze Ze;qs h7(){ar zk Yh g,1);J u Ze Yl v Ze zT qT qf good Ze Ze;zL)za t zf t<gl Zc ze t)good Zc[hz Zc Zh]=qo Zt x zf x zc x)ZU zf y zc y)W Zc Zf=E Zc Zf.g-lround(zv ar*E Zc Zf.e);hP::load zn
za x zo x<=n;x++)zD<gl Zc YU Yp hz Zc Zd;wk Zc Zf=lround(zg aa*.47,hP::i4(x,y)*(ar*br*.22)zx W Zc Zf-=wk Zc Zf;}za it zf it<3 ze it){zL zt a Ze,t Zp y zo y zc y)zb good Zc Zf)a[t++]=W Zc Zf-v Zf Zi t zt h zM 3,(t-1)/5);qF(a,a+h,a+t,greater<J>(zx u Zc=a ZS zu ZU zo y zc y zt a Ze,t zf zL)zb good Zc Zf)a[t++]=W Zc Zf-u Zc Zi t zt h zM 3,(t-1)/5);qF(a,a+h,a+t,greater<J>(zx v Zf=a ZS zu}u Zl=-accumulate(v zZ v Yb)/n;v Zl=-accumulate(u zZ u Yb)/n zH x zf x zc x)ZU zf y zc y)W Zc Zf-=u Zc+v Zf-wk Zc Zf;}alignas(64)float cE[8192];qg X jitter(){uint32_t u=ea(),j=u&4095 zE j==4095)j=4096+((u>>12)&4095);I cE Zd;}YZ eZ,eg,imps,as;J ee[11]Ze,f4=760,fA=97,jc zo

qs fh(){za h zf h<=10 ze h)zL)ee ZS Zc=h==10?n:zg n,2+J(f4*(.22+h*.17)/x)zm J dQ=1,fP=645,aH zz eO=5;X eP=.16,gT=.395 ZA eN zz eQ zz eR zf ql Arm{J floor Ze,qp Ze,hy Ze,ok Ze;}fQ,gU;qc bW{J bg=7,qQ=99,capacity=3;X bP=.85,cU=.10,dD=0.,bc=.95 ZA e8,ft,g9,i5,gc Y4 hL{J qh zz x[3],y[3];J dq(J j=0)qa{I j>=qh?-1:ix[x Zd];}J cN(J j=0)qa{I j>=qh?0:max(0,-W[x Zd][y Zd]zm X hk()qa{qd v Zv Yv{I qX(cN(i)-cU Yy,0.,bc Yy zm;I bP*v(0 zm qf apply(qa cI&q,J&p zt*a=zp;J r[7],m zz qJ=ZG qd key Zv(J j){I aO[a Zd];};ZD qh zd{J z=ix[x Za]zE a[z+1]==y Za zY g9;r[m++]=z zE qJ<0)qJ=z;}qw++i5;}qf be=qJ>=0&&key(qJ)+dD Yy<zg 0,key(p ZH be zY ft;p=qJ;}r[m++]=YL;r[m++]=q.d;r[m++]=YL+q.d-q.b zE q.b!=q.c)r[m++]=YL+q.d-q.c;qh zf ZD m zd{J z=r Za,v=key(z)zE z==p||v>=-cU Yy)Z;J j=qh zE j==capacity&&aO[x[Z6]]<=v)Z Zi j==capacity)--j;qw++qh Ye(j&&aO[x[Z6]]>v){x Zd=x[Z6];y Zd=y[Z6];--j;}x Zd=a Z3;y Zd=a[z+1]ze e8;}I be zu;}qc ab{YP S=ZB 23;J aS,iw[2]={51,51},bx[2];X hs[2]={.30,.08};YQ code(J x){I(S/2-x)>>23;}YQ jB Yv{I i!=aS;}YQ ic(J&a,J&b,J&c,J&d,J m zt r=code(m),aB=jB(r)ZP bx[aB])I-1 Zi m==a)a+=r*S;Z5 m==b)b+=r*S;Z5 m==c)c+=r*S;qw d+=r*S;I aB;}ql hJ{J*where,qC;}Y4 hG{hJ a[512];J used zf qs c8(J&x,J d){a[used++]={&x,x};x+=d;}qs iP(J b=0){qk(used>b){qd[p,v]=a[--used];*p=v zu qs dG(J&x zJ x<-S/2 zt r=code(x),k=jB(r);c8(x,r*S);c8(bx Zg,-1 zm}};}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
ql eL{J f[3],g[3],hf;X bB=0.,bA=0.,d5,ax Ym av;qs cW(qa YS hL&wait,qf jy,J k=0){
hf=wait.qh;ZD 3 zd{f Za=wait.dq(i);g Za zM 250000,wait.cN(i)zm av=(YS bg&2)&&(YS qQ<0?hf||k<-1-YS qQ:k<YS qQ);bA=jy?YS bP:0.;d5=YS cU Yy;ax=YS bc Yy;bB=beta*max(g Zl+bA*qX(g[1]-d5,0.,ax),bA*ax)+.01;}qg X dt(J a,J b,J c,J d,Y3 y,J z,J t=0 zt qJ[2]Yl s zf ZD hf&&s<2 zd{J h=f Za zE h!=a&&h!=b&&h!=c&&h!=d)qJ[s++]=g Za;}J j zM x,y),k zM z,t),l zk j,k),m zM max(x,y),max(z,t zx J jI=qX(-zg j,k)YC 250000),jy=qX(-zg l,m)YC 250000);J p zk{jy,zg qJ Zl,jI),qJ[1]});I beta*(max(0,qJ Zl-jI)+bA*qX(p-d5,0.,ax)zm J ac;X beta,eF,dU;X ap,qO;cI qP,bo;J qp,aG;qg qs gA(X h,J a,J b,J c,J d,J nx){zb h>ap){qO=ap;bo=qP;aG=qp;ap=h;qP.a=a;qP.b=b;qP.c=c;qP.d=d;qp=nx;}qw{qO=h;bo.a=a;bo.b=b;bo.c=c;bo.d=d;aG=nx zu YK bb(J a,J b,J d zY as;J YI;zq W[p Yk][p[b+1]],y=W[p Zo][p[d+1]],z=W[p Yu][YD];J qK zM x,zg y,z)),aE=-1 zE qK ZM){J jz zf aE=zU ic(x,y,z,jz,qK);qK zM x,zg y,z ZH aE<0||qK ZM)I;}ll dc=ZC Yu-po Zo)Zm)*(pp Yu-pp Zo)zE Yh c+dc>B)I;X h=x+y+z-aO[p Yk]-aO[p Zo]-aO[p Yu]-YM)-dU*dc+Y1 Zj aE>=0)h-=zU hs[aE]Yy zE av&&h>qO-bB)h+=dt(a,b,b,d,x,y,z)Zi h>qO)gA(h,a,b,b,d,qK==x?a:qK==y?d:a+d-b zm YK e7(ZT){++as;J YI;zq W[p[ZR]][p Zd],y=W[p Zd][p[i+1]];J z=W[p[Z6]][p Za],t=W[p Za][p[j+1]];J qK zM zg x,y),zg z,t)),aE=-1 zE qK ZM){aE=zU ic(x,y,z,t,qK);qK zM zg x,y),zg z,t ZH aE<0||qK ZM)I;}
ll dc=ZC Zd-po Za)*(pp Za-pp[ZR])-ZC Za-po[ZR])*(pp Zd-pp Za)+ZC Zd-po[Z6])*(pp[Z6]-pp Za)-ZC[Z6]-po Za)*(pp Zd-pp[Z6])zE Yh c+dc>B)I;X h=x+y+z+t-aO[p[ZR]]-aO[p Za]-aO[p[Z6]]-aO[p Zd]-YM)-dU*dc+Y1 Zj aE>=0)h-=zU hs[aE]Yy zE av&&h>qO-bB)h+=dt(ZR,i,Z6,j,x,y,z,t)Zi h>qO)gA(h,ZR,i,Z6,j,qK==x?ZR:qK==y?i:qK==z?Z6:j zm template<J bO>YQ gw(Arm&f,Z0*ay,J iK){qa zq YF ac:n-ac,qR=n-x;J YI;J iz Ze,eU Ze,cG Ze,in Ze;J gJ=n,g7=n,hy=n Zt t zo t<=qR ze t zt i=x+t,j=YF i:YE i;J a=YF i:n-i,b=ac;J jt=YF W[p Zo][YD]:W[p Yk][p[b+1]];J bq=YF W[p Yk][p[b+1]]:W[p Zo][YD];f.ok Zh=jt-(aO[p Yk]/2)>=iK;in Zh=bq-(aO[p Yk]/2)>=iK;J qD=YF sl Zd:sr Zd,qA=YF sr Zd:sl Zd;iz Zh=gJ zM gJ,qA);f.floor Zh=g7 zM g7,qD);J z=qD YY(YF V[p Zd].aW:V[p Zd]ZN)){J s=(YF ix Zf:YE ix Zf)-x zE s>0)z zM z,s-1);Z5 bO<0)hy zM hy,-s zm eU Zh=z Zi bO<0)f.hy Zh zM hy,g7 zm J b2 zz bJ=qR zZ qp=qR zZ qh YO cd Ze zH t=qR;t>=1;--t){f.qp Zh=qp zE f.ok Zh)qp=t;cd Zh=bJ zE in Zh)bJ=t;}f.qp Zl=qp zH t=qR ZG t>=1;--t){zb eU[t+1]<t)cG[b2++]=t ZY qk(b2&&eU[cG[b2-1]]>=t)--b2;J qm zM t+zg iz Zh,ay Zh),b2?cG[b2-1]-1:qR);qh+=qm-t zE f.ok Zh){zb bO>0)za u=t ZY u YB u)YA=t ZY u YB u)bb<qo>(ac-u,ac-t,ac ZI{zb bO>0)za u=cd Zh;u<=qm;u=cd Zk)YA=cd Zh;u<=qm;u=cd Zk)bb<qo>(ac-u,ac-t,ac zm}I qh;}qg qs fb(Z0*ay zt iK=J(-aa*(eP+fE()*(gT-eP)zx
++eN ZA qC=as;J qh=gw<1>(fQ,ay,iK);qh+=gw<-1>(gU,ay,iK);J ax=n-ac Zt t zo t<=ac ze t){Yi gU.hy Zh)Ye(ax&&fQ.floor[ax]<t)--ax ZP ax zA J qm zM ay Zh,ax);qh+=qm zE gU.ok Zh){za u zo u YB u)bb<Y>(ac-t,ac,ac+u ZI za u=fQ.qp Zl;u<=qm;u=fQ.qp Zk)bb<Y>(ac-t,ac,ac+u zm aH=(aH*15+qh)/16;eQ+=as-qC;eR+=qh;}qs scan(){qO=ap=-1e100;Z0*ay=ee[aU(1000)<jc?10:aU(10)];qa zq ac;J YI zE aU(100)<fA){za i zk 1,x);i<=zg x zZ n)zd{J l=le(p Za),r=ri(p Za);zF=l;j<=r zI{zb j<ZR zJ ri(p Zd)<i)Z;e7<qo>(j,i Yq j>i+1 zJ le(p Zd)>i)Z;e7<Y>(i,j zm}}}zb dQ==2||(dQ&&aH>=fP&&aU(100)>=eO)){fb(ay);I;}ll bN=as;J ax=n Zt b=x ZY b<n ze b){Yi sr Zo)ZP ax zA J qm zM b+zg ax,ay[b-x]),n)Zi le(p[b+1])>x zX Z;bb<Y>(x,b,b zX zH d=b+2;d YB d zJ sl Yu<b-x zA qf bad=Y;zF:V[p Yu].aW)zb ix Zd>x&&ix Zd<=b){bad ZL qj;}zb bad zA bb<Y>(x,b,d zm}ax=n Zt b=x ZG b>0;--b){Yi sl[b+1])ZP ax zA J beg zk b-zg ax,ay[x-b]),0)zE ri(p Zo)<x)Z;bb<qo>(b-1,b,x)zH a=b-2;a>=beg;--a zJ sr[a+1]<x-b zA qf bad=Y;zF:V[YD]ZN)zb ix Zd>b&&ix Zd<=x){bad ZL qj;}zb bad zA bb<qo>(a,b,x zm}ax=n Zt a=x ZG a Z2--a){Yi sr[a+1]);zF:V[YD]ZN)zb ix Zd>x)Yi ix Zd-x-1)ZP ax zA J qm zM n,x+zg ax,ay[x-a]zx za d=x ZY d YB d zJ sl Yu<x-a zA bb<Y>(a,x,d zm}aH=(15*aH+J(as-bN))/16 zu;
#pragma GCC pop_options
J cu=36,ew=9,dm=6 ZA eo zz en zz dy YO bt=3,dK=100 ZA iA,iy,hn,rok;template<J D>qf bz(eL&f,qa cI*aF=nullptr){qa zq Z9 f.ac:n-f.ac;J YI Yf aB=[]Yv{I Z9 i:YE i;}Yf node Zv Yv{I p[aB(i)];};
qd ar Zv(ZT){I Z9 W[p Za][p[j+1]]:W[p[n-j]][p[n-i+1]];}Yf rm=[]Yv{I Z9 sr Za:sl[YE i];}Yf lm=[]Yv{I Z9 sl Za:sr[YE i];}Y4 hH{J a,c,v,w;X key;};hH dC[10];J qh zf qd b2 Zv(J a,J c){zG rm(a zX)I Zi Z9 le(p[c+1])>a+1:ri(p[n-c])<n-a)I;J v=ar(a,c),w=ar(c,a)zE aF zt qK zM v,w)Zi qK>=-zU S/2||zU code(qK)!=zU aS||!zU bx Zl)I;qK==v?v+=zU aS*zU S:w+=zU aS*zU S zE zg v,w)ZM)I;dC[qh++]={a,c,v,w,0.};I;}zb zg v,w)ZM)I;X key=v+w-ar(a,a)-ar(c,c)-f.beta*zg 0,zg v,w))*.83+f.Y1 Zj qh==dm&&key<=dC[qh-1].key)I;J dY=qh<dm?qh++:qh ZG qk(dY&&dC[dY-1].key<key){dC[dY]=dC[dY-1];--dY;}dC[dY]={a,c,v,w,key};}zE aF zY iA;J h[]={aF->a,aF->a+aF->d-aF->b,aF->d}Ya 3 zI za k=j ZY k<3 Z4){J a=Z9 h Zd:n-h Zg,c=Z9 h Zg:n-h Zd zE(bt==3||x==a||x==c)&&c>=a+2&&c<n)b2(a,c zm}Z5 x<n){za c=x+2;c<n ze c)b2(x,c)zH a zf a<x-1 ze a)b2(a,x zm J ml Ze,mr Ze Ym fH=Y zH u zf u<qh ze u){++en Yf[a,c,v,w,ignore]=dC Zk;J ji=c-a,hv=a,hi=c zH d=c ZY d<=zg n,c+cu)ze d){zb lm(d)<ji zA qf bad=Y zE d>c zX ZU:(Z9 V[node(d)].aW:V[node(d)]ZN)){J t=aB(ix Zf)zE t>a&&t<=c){bad ZL qj zu zb bad zA hi=d;}zb hi==c)Z;ml[c]=mr[c]=n Zt i=c ZG i>a;--i){ml Za zM ml[i+1],lm(i+1 zx mr Za zM mr[i+1],rm(i zX zm J dB=n;J ox=Z9 po[c]-po Yk:po[n-a]-po[n-c];J px=Z9 pp[c]-pp Yk:pp[n-a]-pp[n-c]Zt b=a ZY b<=zg c-1,a+cu)ze b){dB zM dB,rm(b zx zG dB zA ZU:(Z9 V[node(b)]ZN:V[node(b)].aW)zt t=aB(ix Zf)zE t<=c)hv zk hv,t Yq hv>b)Z;
J qm zM{hi,b+dB,b+ji+mr Zo})zH d zk c zZ b+ji-ml Zo);d YB d zJ b==a+1&&d==c zX Z;++dy;hn+=aF!=nullptr;J oy=Z9 po Yu-po Zo:po[n-b]-po[n-d];J py=Z9 pp Yu-pp Zo:pp[n-b]-pp[n-d]ZA dc=D*(zV px)*oy-zV ox)*py)zE Yh c+dc>B)Z;J m=ar(b,d),t=ar(d,b);J qK zM zg v,w),zg m,t ZH qK ZM)Z;X z=v+w+m+t-ar(a,a)-ar(b,b)-ar(c,c)-ar(d,d)-f.dU*dc-f.beta*max(-250000,zg qK,0))+f.Y1 Zj aF zY rok;z-=zU hs Zl Yy;}zb f.av&&z>f.ap-f.bB)z+=Z9 f.dt(a,b,c,d,v,w,m,t):f.dt(n-d,n-c,n-b,n-a,v,w,m,t)zE z>f.ap){f.bo=f.qP;f.aG=f.qp;f.qO=f.ap;f.ap=z;fH=qo Zi D>0){Y0 a=a;Y0 b=b;Y0 c=c;Y0 d=d;}qw{Y0 a=n-d;Y0 b=n-c;Y0 c=n-b;Y0 d=n-a;}J where=qK==v?a:qK==w?a+d-b:qK==m?d:a+d-c;f.qp=Z9 where:n-where zu}}zb aF&&fH)++iy;I fH;}qc b3{X out Ze,in Ze,err YX ge zz eB zf ql iX{J x,y,w;X qi;};iX fm[128];J qh zz h3=2100,qR YO fs Ze Ze,jC zo X hC=.039,bj=.1,cN=.25,gE=.03;qs init(){z2 qS(fs Za,W Za,qE W Za zm qs sample(J k,X qi){zq zp Zg,y=zp[k+1];fm[qh++]={x,y,fs Zc Zf,qi};}qs cP(qf eG){X bp=fm[qh-1].qi Yr qh ZG i Z2--i){qd[x,y,w,qi]=fm Za zE i+1<qh||!eG){X gap=(bp-qi)*ar;X c6=(-w+out Zc+in Zf)zE c6>bj Yy){X e=qX(gap-c6,-aa,aa)ze ge;err+=abs(e);out Zc=qX((1.-hC*gE)*out Zc+hC*e,-cN Yy,cN Yy);in Zf=qX((1.-hC*gE)*in Zf+hC*e,-cN Yy,cN Yy zm}bp zk bp,qi zm qh zf}qs sync(zJ eg-qR<h3)I ze eB;qR=eg;J x Ze,y Ze;z2 x Za=J(out Za),y Za=J(in Za);z2 zD zc j)W Za Zd=fs Za Zd-x Za-y Zd;J YI;z2 aO[p Za]=W[p Za][p[i+1]]zu qc ds{
YP gN=4096,hM=gN*4,gP=8192;qV U=uint64_t Y4 bK{U a[8]{};qs set Yv{a[i>>6]|=U(1)<<(i&63 zm qs g3 Yv{a[i>>6]&=~(U(1)<<(i&63)zm qf ci Yv qa{I(a[i>>6]>>(i&63))&1;}qf aR(qa bK&b)qa{U v zf zD<8 zI v|=a Zd&b.a Zd;I v!=0 zu Y4 aX{bK ao,aP;U aW[16],qM;J d,bq,gS Ym du;}Y4 eJ{ll dc;X val;float qB;J qJ,h5,k,qp;};aX GA[gN],GB[gN];eJ ck[hM],aI[gN];J cD Ze[gN],aB[gP],bl,a4;bK bh Ze,qG Ze,i9 Ze,b7 Ze;J gh Ze Ze,cnt Ze;U bT Ze,op Ze,table[64][256];X w Ze Ze,hU Ze,cT,gZ,g8=-1.25,ff=-.22,gamma=-.11,iv=-.016 Ym d9;J bu=7,fx zf X a5 zz f1=89;X used=0.,fi=.862;J cx=640,cl=120,ay=12,fq zo YQ rk(J x){I d9&&x?YE x:x;}ll hu zz ha zz iC zz gj zz ep zz fG zf X cY,aL;am aT;J hw Ze,gD Ze,ir Ze,gg Ze Ym dn=Y;X cp=.285,shift=0.,gW Ze;qs aG(){shift=0. Zt zP){zq aT.a[rk(t)],k=rk(ix Zc);hw Zh=k;gD Zg=t;ir Zg=hw[t-1];gg[hw[t-1]]=k;}gg[hw[n]]zf z2{X v zk cT,w Za[gg Za]);gW Za=v;shift+=cp*(v-hU Za zm}qg X dz(J k,qa bK&r){zq gg Zg;X a=k==n||r.ci(k zX?hU Zg:cT;X b=!x||r.ci(x)?gW Zg:cT;I a+cp*(b-a zm YQ gu(qa aX&z,J t,J k){I z.gS+z YV.ci(hw Zh)-(gD Zg<=t zm qs cW(zt YI;aX&bG=GA Zl;bG zT bG.du ZL bG.bq zf aI Zl={0,0.,0.f YC 0 YC-1};a4 zo X q=zv max(Yh g,1);gZ zk Yh g,1)*br;cT=0.;U x=1399123439;z2{qG Za zT i9 Za zT bh Za zT b7 Za zT cnt Za YO u=p[rk(i)];op Za=d9?(U(V Zk.o)<<32)+V Zk.p:(U(V Zk.p)<<32)+V Zk.o;x^=x<<13;x^=x>>7;x^=x<<17;bT Za=x;zD zc j){J v=p[rk(j)];J r=d9?E[v]Zk.e:E Zk[v].e;w Za Zd=(d9?W[v]Zk:W Zk[v])+lround(zv ar*r)-q*r;
zb w Za Zd>=aa*g8||j==i zX b7 Za zN j zm hU Za=w Za[i==n?0:i+1];cT+=hU Za;}cT=cT/(n zX+ff Yy;aG zn za zl zc i zt u=p[rk(i)];qa eK&h=V Zk;i9[d9?YE h.l:h.r]zN i);qG[max(d9?YE h.r:h.l,i-cl)]zN i);Zn de=d9?h ZN:h.aW Zi de zS)bG.aP zN i)zH v:de){J j=rk(ix[v])ZP bh Za.ci(j)){bh Za zN j);gh Zd[cnt Zd++]=i zu bG YV zN i);bG.qM^=bT Za;}aI Zl.val=shift-dz(0,bG YV)zH t=2;t zc t)za q zf q<8 ze q)qG Zh.a[q]|=qG[t-1].a[q];U bn zf ZQ){zG(j&31))bG.aW[j/32]=bn;bn+=op Zd;}Zz);table Zd Zg=table Zd[k&(Yt)]+(i<=n?op Za:0 zm}qg U qC(qa aX&g,J k zt i=k>>5,b=i*4;qx r=qx(g YV.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);I g.aW Za+table Zo[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gO{X cp=.41,ax=1.25;float bp Ze Ze;qs init(){zC{zq zp[rk(i)],r=d9?YE Zb l:Zb r ZA ag Zp t=n;t>=i;--t zJ t<r&&!bh[t+1].ci(i)){ag+=zV J(op Za))*J(op[t+1]>>32)-zV J(op Za>>32))*J(op[t+1]);ag zk ag,0LL ZI ag zf bp Zh Za=float(cp*zg ax Yy,gZ*ag)zm}}qg X fz(qa aX&g,J t,J first){zb first>t)I 0.;X q=0. Yr first>>6;i<=(t>>6)zd{U aA=g YV.a Za zE i==t>>6)aA&=~U(0)>>(63-(t&63 zx qk(aA){q+=bp Zh[64*i+qq(aA)];aA&=aA-1 zu I q zu qg float iN(){zb bl<=cx)I-1e30f;qF(ck,ck+cx,ck+bl,[](qa eJ&a,qa eJ&b){I a.qB>b.qB;});bl=cx;I ck[cx].qB;}qf optimize(zR X a6=ae;cW zn gO::init zn aX*av=GA,*qp=GB Zt zP zJ zK bl zf float dp=-1e30f zH g zf g<a4 ze g){zG(g&255)&&zK aX&z=av[g]ze iC;J f zz ak zf ZD 8 zd{
U aA=z YV.a Za ZP f&&aA)f=i YJ(aA);U d=aA&i9 Zh.a Za zE d){zb ak||(d&(d-1))){ak=ZG qj;}ak=i YJ(d zm}zb ak<0)Z Zi t-f>cl zJ ak&&ak!=f)Z;ak=f;}X ja=gO::fz(z,t,f);J d=z.d+z YV.ci(t)Yf dt Zv(J k zY hu;J nd=d-(k<=t),bd=gu(z,t,k)zE zg nd,bd)>ay)I;U a=qC(z,k)ZA e6=zV J(op Zg))*J(a>>32)-zV J(a))*J(op Zg>>32);X val=-1e100;J jr=-1 Zt h=z.bq;h Z2 h=aI ZS.qp zY ha;X r=aI ZS.val+w[aI ZS.k]Zg zE r>val)val=r,jr=h;}val-=gZ*e6 zE z YV.ci(Yt))val+=(1.-cp)*(cT-hU[Yt]);J b=ir Zg zE z YV.ci(b))val+=cp*(cT-gW Zo)zE t==n)val+=w Zg Zl-dz(k,z YV);X jF=dn?nd+cp*(bd-nd):X(zg nd,bd zx float a9=val+ja-(k<=t?gO::bp Zh Zg:0.f)+aa*jF*(gamma+iv*jF)Zi fq&&((k==t&&z.du)||(k==hw Zh&&!z.gS)))a9=1e30f zE a9<dp)I;ck[bl++]={aI[jr].dc+e6,val,a9,jr,g,k,nd}zE bl==hM)dp=iN(zm zE ak){zb z.aP.ci(ak)&&qG Zh.ci(ak))dt(ak ZI{ZD 8 zd{U aA=z.aP.a Za&qG Zh.a Za ZP aA)Z zE g8>-9.){U i2 Zp h=z.bq;h Z2 h=aI ZS.qp)i2|=b7[aI ZS.k].a Za zE i==f/64)i2|=U(1)<<(f&63);aA&=i2;}qk(aA zt k=i YJ(aA);aA&=aA ZG dt(k zm}}}zG bl zh iN zn gj+=bl Zi t==n zA qW(aB YC qE aB);a4 Zp h zf h<bl ze h){qd u=ck ZS;J k=u.k;cD Zh ZS=(u.qJ<<9)+k;qa aX&z=av[u.h5];bK r=z YV;r.g3(k);U qM=z.qM^bT Zg;J dY=qM&(gP-1)Ye(aB[dY]){ZK a6=qp[aB[dY]-1]Zi a6.qM==qM&&!memcmp(&a6 YV,&r,qE r)zA dY=(dY zX&(gP-1 zm zG aB[dY]){aX&y=qp[a4];aB[dY]=++a4;y=z;y.qM=qM;y YV=r;y.gS=gu(z,t,k);y.d=u.qp;y.bq=ZG y.du=!y.d;y.aP.g3(k);ZD cnt Zg zd{J v=gh Zg Za ZP r.aR(bh[v]))y.aP zN v zm za i=(k>>5)ZY i<=n/32 zd y.aW Za-=op Zg;}
aX&y=qp[aB[dY]-1];u.qp=y.bq;y.bq=h;u.val-=dz(k,r);aI ZS=u;}swap(av,qp zm++ep;cY=-1e90;J at=ZG ZD bl zd zb ck Za.val>cY&&Yh c+ck Za.dc<=B)cY=ck Za.val,at=i zE at<0 zh am cH=qn;cH.a[rk(n)]=zp[rk(ck[at].k)]Zt i=n-1,h=ck[at].qJ;i;--i zt z=cD Za ZS;cH.a[rk(i)]=zp[rk(z&511)];h=z>>9;}cH.qL Zj cH Zw>ae+1e-14 zY fG;ag=cH;ae=cH.qi zn aL YN(Q+100000*(n-1)zm zy}qf cm=Y;qs fR(X ad){zG cm&&ad>=.25){aT=ag;cm=qo zu qs final(zR X qu=zi Zi qu+.004>=qm)I;qn=ag;Ys a5=0. ZP cm)aT=qn;zC{zq zp Za;a5+=zg i-le(x),120)+zg ri(x)-i,120 zm a5*=.5/n zE a5>f1)I;X bw=qu+(qm-qu)*(a5>53?.55:.92);X g6=sqrt(480./n)*qX(sqrt((bw-qu)/.49),.25,1.1);J qI=qX(J(cx*g6),64,1800),dE zf X ev=0.;ZD bu zd{X a=zi,qD=bw-a Zi qD<.004||dE>=3 zA d9=(i+fx)&1;qn=ag;Ys dn=i>=3;cx=qI zE i>=2){cx=qX(J(qI*(.72+fE()*.93)),64,2048);cl=43+aU(137);g8=-.95-.55*fE zn gamma=-.038-.14*fE zn ff=-.095-.215*fE zn iv=-.004-.018*fE(Yq ev>0 zJ qD<ev*74 zA cx zM cx,J(zg 3000.,qD*.82/ev))zm X c8=ae ZP optimize(bw)zA X ef=(zi-a)/cx;ev=ev?.4*ev+.6*ef:ef zE ae>c8+1e-14)dE zf qw++dE;}used+=zi-qu zu qc hR{X qi Ze,hx;X hW(J t){I qX(.83*qi Zh,-.65 Yy,.65 Yy zm qs jk(J t,X qp){X y zk 0.,qp)-max(0,-W[zp Zh][zp[t+1]]);X a=qX(y,-2. Yy,2. Yy);hx+=.0017*(a-hx);qi Zh+=.116*(a-hx-qi Zh zm}qc au{J bg=1,f3=5;X dD=.09,h4=.35,gn=.14,hp=.69 ZA f7,gd,fH,es Y4 fM{cI a7,other;J bs,qI,qh;X aE,gS Ym ct;qs reverse(zU hG&dw){dw.iP(qI);J a=a7.a,b=a7.b,c=a7.c,d=a7.d;
cI m{a,a+d-c,a+d-b,d YC{}};m.g5 zn m.apply zn za i:{a,b,c,d})aO[zp Za]=W[zp Za][Yz];--b3::qh zu;}J er=7;X h6=.275,jf=.067,iR=.94;X je=.47,jv=.59,eE=.024,i5=.32;X fW=1.,jo=.50,iQ=1.012,em=2.3,ef=.8;J i8=9,h1=43,fX=40,gm=3;qc eH{YP K=4;J aY Ze,bj Ze,aJ,hA Ze,target Ze Ze,bM Ze;J q,cA[K]Ze,qt[K]Ym cJ Yv{ZO<bM Za Z4 zt j=target Za Zg zE bj Zd==aJ)Z;zG aY Zd){aY Zd YH I qo zu ZO<bM Za Z4 zt j=target Za Zg zE bj Zd==aJ)Z;bj Zd=aJ zE cJ(aY Zd)){aY Zd YH I qo zu I Y;}qf gs(qf){zC{aY Za=hA Za=bM Za zf zF=i ZY j zc j){zq zp Za,y=zp Zd zE aK Zc Zf||Zb r<=V Zf.l)target Za[bM Za++]=j zu za i=n;i;--i zY aJ;cJ(i zm q YW zb aY Za)hA[aY Za]YH qw++q Zi q>K||q<2 zh q YW zG aY Za){qt[q]zf zF YH j;j=hA Zd)cA[q][++qt[q]]=zp Zd ze q;}I qo zu qc hO{qV fK=qx char;qv X fl=-1e90;YP ax=80000000;J d[4],x[4]Ze,ch Ze,r Ze,O[4]Ze,P[4]Ze,lo[4]Ze,hi[4]Ze;J gt[4][4]Ze,qr[4]Ze,cP[4]Ze,beg Ze,L Ze,H Ze;J jD Ze Ze,b2 Ze Ze,aJ Ze Ze,fu Ze,qD[4][4]Ze,qA[4][4]Ze Y4 jA{J r zz m zz c zf unique_ptr<X[]>eX;unique_ptr<J[]>el;unique_ptr<fK[]>trace;qs reserve(J a,J b,J t){zb r<a)eX.qH(),eX.qH(new X[r=a])zE m<b)el.qH(),el.qH(new J[m=b])Zi c<t)trace.qH(),trace.qH(new fK[c=t]zm}dR;X a Ze Ze,b Ze Ze,z Ze Ze,w Ze Ze,co;J hE,aw,iB,used;qg X cy(J i,J k,J y){I co*(zV O Za[d Za]-O Za Zg)*V Zf.p-zV P Za[d Za]-P Za Zg)*V Zf.o zm qs iD(J d8 zt id[]={0,1,2,3};ZD eH::q zd zD<i zI zb eH::qt[id Za]>eH::qt[id Zd])swap(id Za,id Zd);
ZD 4 zd{d Za=i<eH::q?eH::qt[id Za]:0 zH u zo u<=d Za ze u){J y=x Za Zk=eH::cA[id Za]Zk;ch Zf YH r Zf=u;O Za Zk=O Za[u-1]+V Zf.o;P Za Zk=P Za[u-1]+V Zf.p zu ZD 4 zd{za u zo u<=d Za ze u Yp x Za Zk;lo Za Zk zk V Zf.l,lo Za[u-1]zX Ya 4 zI gt Za Zd Zk=gt Za Zd[u-1]zH p:V Zf.aW)gt Za[ch[p]]Zk zk gt Za[ch[p]]Zk,r[p]zm hi Za[d Za]=n zH u=d Za;u;--u)hi Za[u-1]zM V[x Za Zk].r,hi Za Zk)ZG}J m YW{J y=zp Za;fu Zf=i zE ch Zf)beg[++m]YH}beg[m+1]=n ZY z1<4 ze j zt k Zp u zf u<=d Zd ze u){zb u>d8)lo Zd Zk zk lo Zd Zk,fu[x Zd[u-d8]])zE u+d8<d Zd)hi Zd Zk zM hi Zd Zk,fu[x Zd[u+d8+1]]-1)Ye(k<d Zl&&gt Zl Zd[k+1]<=u)++k;qr Zd Zk=gt Zd Zl Zk;cP Zd Zk=k zu za zl<4 zd z1<4 zI zb i!=j zt a zz b Zp u zf u<=d Za ze u){qk(a<=d Zd&&(hi Zd Yk<lo Za Zk||a<gt Za Zd Zk))++a Ye(b<d Zd&&lo Zd[b+1]<=hi Za Zk&&gt Zd Za[b+1]<=u)++b;qD Za Zd Zk=a;qA Za Zd Zk=b zu J l zz h zf zB<=m zd{qk(h<d Zl&&lo Zl[h+1]-h-1<=i)++h Ye(l<d Zl&&hi Zl[l]-l<i)++l;L Za zk l,beg[max(0,i-d8)]-i);H Za zM h,beg[zg m,i+d8)+1]-1-i zm X g zk 1,Yh g);co=g*br Yf an Zv(J u,J v){I E Zk[v].g-zv g*E Zk[v].e;}Zt v zo v zc v){X qI=an(x[ch[v]][r[v]-1],v)zH u zf u zc u)w Zk[v]=an(u,v)-qI;}za u zf u zc u)ZO<=d Zl Z4){a Zk Zg=w[x Zl Zg]Zk;b Zk Zg=w Zk[x Zl Zg];z Zk Zg=cy(0,k,u zm}qV D2[[gnu::vector_size(16)]]=X;qV I2[[gnu::vector_size(16)]]=YZ;qg D2 load(qa X*p){D2 v;qS(&v,p,16);I v;}qg I2 gb(qa ll*p){I2 v;qS(&v,p,16);I v;}qg qs store(qs*p,Zn v){qS(p,&v,16 zm qg D2 mx(D2 x,D2 y){I x>y?x:y;}
X bm(J d8,am&YR zR aw=iB=used=hE zf zG eH::gs(Y)||eH::q>4){hE=2;I fl;}iD(d8);J K=d Zl zZ A=d[1]zZ B=d[2]zZ C=d[3]zZ sz=B*C*K;dR.reserve(4*sz,A*B*C,zg ax,A*sz zx X*eX=dR.eX.get zn J*el=dR.el.get zn fK*trace=dR.trace.get zn qW(aJ,-1,qE aJ);J v[4]Yl dk[]={0 YC C,1}zH&u=v[1];u<A ze u)za v2=qD[1][2]Zk;v2<=qA[1][2]Zk ze v2){v[2]=v2 Zt v3 zk qD[1][3]Zk,qD[2][3][v2]),e zM qA[1][3]Zk,qA[2][3][v2]);v3<=e ze v3){zG(iB++&1023)Yc>=qm){hE zo I fl;}v[3]=v3;J h=u+v2+v3;J l=L ZS,p=H ZS,id=v2*C+v3 Zt zl<4 zd{J j=v Za;l zk l,max(qr Za Zd,lo Za Zd-h zx p zM p,zg cP Za Zd,hi Za Zd-h)Yq l>p)Z zE aw+p-l+1>ax){hE=3;I fl;}el[u*B*C+id]=aw-l;fK*im=trace+aw;aw+=p-l+1 ZA hD Ze;qW(hD+l YC(p-l zX*qE(ll zx X*gv=eX+id*K;J qR[]={0,x[1]Zk,x[2][v2],x[3][v3]}zH zl<4 zd{X*bX=gv+i*sz ZP v Za){ZF ZP h)bX Zl zf Z;}J j=v2-(i==2),k=v3-(i==3)Zi aJ Zd Zg!=u-(i==1)){ZF;Z;}J ll zk l,jD Zd Zg),rr zM p,b2 Zd Zg)Zi ll>rr){ZF;Z;}fill(bX+l,bX+ll,fl);fill(bX+rr zZ bX+p zZ fl);J y=qR Za;X f Zp c zo c<i ze c)f+=cy(c,v[c],y);X d1=i==1?0:w[qR[1]]Zf,d2=i==2?0:w[qR[2]]Zf,d3=i==3?0:w[qR[3]]Zf;X*gG=gv-dk Za*K;J k0=ll;for(;k0<rr;k0+=2 zt k=k0;D2 e0=load(gG+k)+load(a Zf+k),e1=load(gG+sz+k)+d1,e2=load(gG+2*sz+k)+d2,e3=load(gG+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bX+k,e+load(z Zf+k)+f);store(hD+k,gb(hD+k)|(t<<(i*2))zm za k=k0;k<=rr Z4){
X e0=gG Zg+a Zf Zg,e1=gG[sz+k]+d1,e2=gG[2*sz+k]+d2,e3=gG[3*sz+k]+d3;X p0 zk e0,e1),p1 zk e2,e3);J t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zx bX Zg zk p0,p1)+z Zf Zg+f;hD Zg|=t<<(i*2 zm}gv[l]=h?fl:0.;im Zl=hD[l]zH k=l ZY k<=p Z4){X e0=gv[Yt],e1=gv[sz+Yt]+b[qR[1]]Zg,e2=gv[2*sz+Yt]+b[qR[2]]Zg,e3=gv[3*sz+Yt]+b[qR[3]]Zg;X p0 zk e0,e1),p1 zk e2,e3);im[k-l]=hD Zg|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0 zx gv Zg zk p0,p1 zm++used;aJ[v2][v3]=u;jD[v2][v3]=l;b2[v2][v3]=p zu X ag=fl;J h=ZG ZD 4 zd zb eX[(i zX*sz-1]>ag)ag=eX[(i zX*sz-1],h=i zE h<0){hE=4;I fl;}ZD 4 zd v Za=d Za;out=qn zH t=n;t;--t zt where=el[(v[1]*B+v[2])*C+v[3]]+v Zl;
#line 473 "TouchQuay-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
X g zk 1,Yh g),jm=Zq g-Yh g-co*(Zq c-Yh c)-g*zv(Zq e-Yh e);I jm zu qc hO{J cl=8,dF,fG,all;X iG,eb Ym iF(zt cG[4],c YW{zq ag.a Za,j zf for(;j<c ze j zt z=cG Zd zE aK Z3 Zc||V Z3.r<=Zb l zA}zb j==c zJ c==4 zh cG[c++]=x zu zy}qs eD(zR X qr=zi zE qr+.01>=qm||!iF())I;qn=ag;zG eH::gs(Y))I;J aw zo ZD eH::q zd aw*=eH::qt Za ZY J d8=aw<(qm-qr)*25.e6?n:zg n,cl);J dE zf ZD 20&&dE<2 Yc+.005<qm zd{am out;X aL=bm(d8,YR qm-.003)zE hE)qj ze dF;all+=d8==n Zi aL>1.e-8&&Zq c<=B&&Zq qi()>ae zW){X a6=ae;qn=out;qN()ze fG;dE zf eb YN(Q+100000.*(n-1)ZI{zb d8==n zA d8 zM n,d8*2)ze dE zu iG=zi-qr zu qc bQ{qV Bits=Zu;X qi(ll c,J g,J r){I(g==0&&n>1?-60.:log((X)max(1,g)))-c*br-zv r;}qf fF(am&p){Bits used;zC{zq p.a Za zE x<1||x>n||used Zc||Zb l>i||Zb r<i||(b6 Zc&~used).any()zh used zN x zm I p.c<=B;}}qc b4{YP M=10,T=ZB M Y4 iY{J a,b,o,p,qr,l,r;}Y4 bV{ll c;J g,r,bN;}Y4 hS{J bN,v;}Y4 hI{J m zz L[M],R[M],bh[M],cr[M];iY q[M];aN aL[M][M]ZA a3,ei[M][M];J di,dj,jb[M+1]ZA O[T],P[T],cc[T],hT;J bY[M],qy[M+1];};J ho,ca,f0,iL,cO,fH,hX;X aE,dd Ym iE(hI&d,Zr a,ZZ aV,J qQ){Z0 m=d.m=aV.qt Zj m<2||m>M Yw a8 Ze,qB Ze,fp Ze Yl d7 Ze zT fill(a8,a8+N,-1);ZD m zd{J t=aV Za zE t<1||t+qQ-1>n||(i&&aV[ZR]+qQ>t)zh zq Z1 Zh,y=Z1[t+qQ-1];a8 Zc=a8 Zf YH d.q Za={x,y,Zb o+(qQ>1?V Zf.o:0),Zb p+(qQ>1?V Zf.p:0),t,max(Zb l,V Zf.l-qQ zX,zg Zb r,V Zf.r-qQ zX};d.cr Za=i&&aV[ZR]+qQ==t;}
ZQ zt z=Z1 Zd;qB Z3=j Ym fixed=a8 Z3<0;fp Zd=fp[Z6]+(fixed?V Z3.o:0);d7 Zd=d7[Z6]+(fixed?V Z3.p:0);}d.a3=a.c;d.di=a.g;d.dj=a.e;d.hT Zp x zf x<m ze x){ZK u=d.q Zc;J l=u.l,r=u.r,hB Zp z zo z zc z)zb a8 Z3<0){zb b6[u.a]Z3||b6[u.b]Z3)l zk l,qB Z3 zX Zi aK[u.a]Z3||aK[u.b]Z3)r zM r,qB Z3-qQ);}Z5 a8 Z3!=x&&(b6[u.a]Z3||b6[u.b]Z3))hB|=ZB a8 Z3;d.bh Zc=hB;d.L Zc=l;d.R Zc=r;d.hT+=u.p Zt k zf k<m Z4){Z0 t=aV Zg;d.ei Zg Zc=zV fp[t-1])*u.p+zV d7[n]-d7[t+qQ-1])*u.o;d.aL Zg Zc={0,0};zG d.cr Zg)d.aL Zg Zc=d.aL Zg Zc+E[Z1[t-1]][u.a]Zi k+1==m||!d.cr[k+1])d.aL Zg Zc=d.aL Zg Zc+E[u.b][Z1[t+qQ]]Zi l<=t&&t<=r)d.bY Zg|=ZB x;}d.a3-=d.ei Zc Zc;d.di-=d.aL Zc Zc.g;d.dj-=d.aL Zc Zc.e Zi d.cr Zc){qd e=E[d.q[x-1].b][u.a];d.di-=e.g;d.dj-=e.e;}ZU zf y<x ze y)d.a3-=zV d.q Zf.o)*u.p;}d.O Zl=d.P Zl=d.cc Zl zf Z0 gL=(ZB m)-1 Zt qy zo qy<=gL ze qy){zq zj(qx)qy),k=qy^(ZB x);ZK u=d.q Zc;d.O[qy]=d.O Zg+u.o;d.P[qy]=d.P Zg+u.p;d.cc[qy]=d.cc Zg Zt v=k;v;v&=v-1){Zn y=d.q[zj(qx)v)];d.cc[qy]+=zg zV u.o)*y.p,zV y.o)*u.p zm}I d.a3>=0&&d.di>=0&&d.dj Z2}qf cB(qa bV&a,qa bV&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qf dt(ZV bV>&v,bV a,J ax){for(Zn b:v)zb cB(b,a)zY cO;I Y;}size_t n zf for(Zn b:v)zG cB(a,b))v[n++]=b;v.resize(n)Zi ax>0&&n>=size_t(ax)){qd key=[](qa bV&q)->X{I.000015*q.g-zv q.r-q.c*br;}Yf it=min_element(v zw v zO[&](qd x,qd y){I key(x)<key(y zm)Zi key(*it)>=key(a)zY hX;I Y;}*it=v.back zn v.pop_back()ze hX;}zy}
qf bm(am&YR Zr a,ZZ aV,X qm,J ax,J qQ=2){qa X qr=zi zE qm-qr<.003 zh hI d{}ZP iE(d,a,aV,qQ))I Y ze ho;Z0 m=d.m,gL=(ZB m)ZG ZV ZV bV>>h((ZB m)*m);ZV hS>aZ{{0,-1}};aZ.reserve(4096);X qI=a Zw,ag=qI;J bL zf bV cL{}Yf push Zv(J qy,J x,bV q){zb qy==gL){X cF=bQ::qi(q.c,q.g,q.r)zE cF<=ag zW)I;ag=cF;bL=aZ.qt zn aZ.qe({q.bN,x});cL=q;}qw{ZK hY=h[qy*m+x]ZP dt(hY,q,ax))I;aZ.qe({q.bN,x});q.bN=J(aZ zr)ZG hY.qe(q);}}ZA c7[M][M+1]zT zD<m zI{c7 Zd Y2=ZW 55 zH k=m ZG k Z2--k)c7 Zd Zg=(d.bY Zg&(ZB j))?zg d.ei Zg Zd,c7 Zd[k+1]):c7 Zd[k+1];}qd fa Zv(J qy,J k,J y,Y3 rem,bV v){qd e=d.aL Zg Zc zE k&&d.cr Zg)e=e+E[d.q Zf.b][d.q Zc.a];v.c+=d.ei Zg Zc+d.O[qy]*d.q Zc.p;v.g+=e.g;v.r+=e.e ZA lower=d.cc[rem]+(d.O[qy]+d.q Zc.o)*d.P[rem]Zt d0=rem;d0;d0&=d0-1){lower+=c7[zj(qx)d0)][k+1]zE v.c+lower>B)I;}zb v.c+lower<=B zY iL;push(gL^rem,x,v zm}Zt x zf x<m ze x)zb(d.bY Zl&(ZB x))&&!d.bh Zc)fa(0 YC 0,x,gL^(ZB x),{d.a3,d.di,d.dj,0})Ym fI=qo Zt qy zo qy<gL ze qy){zb zi>=qm||aZ zr>195000){fI=Y;qj;}J qD=d.bY[zs(qx)qy)]&~qy,k=zs(qx)qy)ZP qD)Z;++f0 Zt i=qD;i;i&=ZR){zq zj(qx)i)zE d.bh Zc&~qy)Z;Z0 rem=gL^(qy|(ZB x zx za b=qy;b;b&=b-1){J y=zj(qx)b);for(qd v:h[qy*m+y])fa(qy,k,y,x,rem,v);}}}ca+=fI;aE+=zi-qr;zG bL zh out=a Zt i=m ZG i Z2--i){zG bL zh qa qd z=aZ[bL];qa qd q=d.q[z.v];Zq a[aV Za]=YL zE qQ>1)Zq a[aV Za+1]=q.b;bL=z.bN;}Zq qL Zj bL||Zq c!=cL.c||Zq g!=cL.g||Zq e!=cL.r||!bQ::fF(out)zh++fH;dd zk dd,ag-qI);zy}}qc ek{
YP gQ=11 Y4 hF{J to;float aq;}Y4 gM{J n;J a[9];X v;}Y4 dO{zQ at;X aq;};J eY,eA,e9,g2,f6,fD,fN;X aE,dd;X qi(X G,ll cy,qa aN&e){I e.g-G*(br*cy+zv e.e zm ZV dO>gY(Zr a,J cb,X bw){qa X G zk 1,a.g),jd=cb==0?.88:cb==1?.23:1.41;J P Ze Yl O Ze zT za k zo k zc k){zq Z1 Zg;P Zg=P[Yt]+Zb p;O Zg=O[Yt]+Zb o;}ZV pair<float,J>>qU;array<ZV hF>,N>dP Yf bz Zv(ZT){qa zq Z1 Za,y=Z1 Zd ZA o=O[Z6],p=P[n]-P Zd Zi i<j)o-=Zb o;qw p-=Zb p ZA gR=zV O[ZR])*Zb p+zV P[n]-P Za)*Zb o;I o*Zb p+p*Zb o-gR;};zC{zG(i&7)Yc>=bw zA qa zq Z1 Za;qa qd a6=E[Z1[ZR]]Zc+E Zc[Z1[i+1]];ZV hF>v;zF=Zb l;j<=Zb r zI zb abs(i-j)>1){Z0 l=Z1[Z6],r=Z1[j+1],y=Z1 Zd;qa qf a0=l&&aK Zc[l],b0=r&&b6 Zc YT Zi(a0&&V[l].l==V[l].r)||(b0&&V YT.l==V YT.r))Z;qa qd e=E[l]Zc+E Zc YT-a6;X aq=qi(G,bz(i,j),e)+(1-jd)*G*br*bz(i,j)-14500.*(a0+b0);aq+=cb==1?45.*zg 70,abs(i-j)):20.*zg 25,abs(i-j ZH aq>-45000.)v.qe({j,float(aq)});}qd eT=[](qd a,qd b){I a.aq>b.aq;}Zi v zr>gQ){qF(v zw v.qu()+gQ,v zO eT);v.resize(gQ zm zG v zS){sort(v zw v zO eT);qU ZX(-v Zl.aq,i);dP Za=qP(v zm}J fe zM 27,J(qU zr ZH J(qU zr)>fe)qF(qU zw qU.qu()+fe,qU.qm(zx qU.resize(fe);sort(qU zw qU.qm(zx ZV dO>YR a6 Yf dt Zv(qa gM&b,X cF){zQ at(b.a,b.a+b.n);sort(at zw at.qm(zx cF+=480.*b.n;for(ZK u:a6)zb u.at==at){u.aq zk u.aq,cF);I;}a6.qe({qP(at),cF});}Yf cmp=[](qd a,qd b){I a.v>b.v;};for(qd[_,u]:qU)zb zi<bw){ZV gM>aS{{1,{u},0.}},qp;float jp=-95000.f;
za d zo d<=7&&!aS zS Yc<bw ze d){qp Zx for(Zn b:aS)for(qd[j,aq]:dP[b.a[d-1]]){zb j==u&&d>=3 zY g2;dt(b,b.v+aq);Z;}zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aq<jp)Z;gM v=b;v.a Yu=j;v.n=d ZY v.v+=aq;qp.qe(v)ze e9;}zb qp zr>11){qF(qp zw qp.qu()+11,qp zO cmp);qp.resize(11 zm aS.swap(qp);}}qd qB=[](Zn a,Zn b){I a.aq>b.aq;};sort(a6 zw a6 zO qB);Z0 b2=min<J>(17,a6 zr);f6+=a6.qt zn ZD b2 zd{zb zi>=bw zA zb i<8)Zq qe(a6 Za);zF=i ZY j<b2 zI{zQ v;set_union(a6 Za.at zw a6 Za.at zO a6 Zd.at zw a6 Zd.at zO back_inserter(v ZH v zr<5||v zr>b4::M||v==a6 Za.at||v==a6 Zd.at)Z Ym dup=Y;for(Zn z:out)zb z.at==v){dup ZL qj;}zG dup)Zq qe({qP(v),.56*(a6 Za.aq+a6 Zd.aq)+2500.})Zi out zr>=27 zA}zb out zr>=27 zA}sort(out zw out zO qB);I out;}qf eD(am&YR Zr a,J cb,zR qa X qr=zi zE n<31||qm-qr<.025 zh++eY Yf a4=gY(a,cb,zg qm-.010,qr+.047 ZH a4 zS)I Y ze eA;am ag=a Ym good=Y;J k zf for(ZK[v,r]:a4){zb zi+.004>=qm||k>=10)qj Z4 ze fD;am p zE b4::bm(p,a,v,zg qm,zi+.018),19,1)&&p Zw>ag Zw zW){ag=p;good=qo ze fN;}}aE+=zi-qr;zG good zh out=ag;dd zk dd,ag Zw-a.qi(zx zy}}qc b5{YP iS=6 Y4 cv{J i zz j zz k zz e4 zz e5 YX an zf aN g{};X qB=-1e90;}Y4 iV{cv a[iS];J n zf};J iq,ca,gq,iJ,dH,fn,dd,gy;YZ fD,cD,rej;X aL,aE;qs qz(iV&b,cv x){J k zM b.n,iS-1)zE b.n==iS&&x.qB<=b.a Zg.qB)I Ye(k&&x.qB>b.a[Yt].qB)b.a Zg=b.a[Yt],--k;b.a Zg=x;b.n zM iS,b.n zX;}
aN qD(Zr a,ZT){I E[Z1[ZR]][Z1 Zd]-E[Z1[ZR]][Z1 Za];}aN qA(Zr a,ZT,J w){I E[Z1[j+w-1]][Z1[i+w]]-E[Z1[i+w-1]][Z1[i+w]];}cv fT(Zr a,qa ll*O,qa ll*P,ZT,J w){ll q=O[i+w-1]-O[ZR],r=O[j+w-1]-O[Z6],p=P[i+w-1]-P[ZR],s=P[j+w-1]-P[Z6]ZA cy=(r-q)*(P[Z6]-P[i+w-1])+(p-s)*(O[Z6]-O[i+w-1])+r*p-q*s;aN e=qD(a,i,j)+qA(a,i,j,w)+qD(a,j,i)+qA(a,j,i,w);I{i,j,w,J(r-q),J(s-p),cy,e};}qf fU(cv a,cv b){za i:{a.i,a.j})zF:{b.i,b.j})zb i<j+b.k&&j<i+a.k)zy I Y;}pair<ll,aN>ig(Zr a,cv x,cv y){ll c=x.an+y.an;aN e=x.g+y.g;J L[2]={x.i,x.j},R[2]={y.i,y.j}Yf h2 Zv(J a0,J a1,J b0,J b1){I E[Z1[a1]][Z1[b1]]-E[Z1[a1]][Z1[b0]]-E[Z1[a0]][Z1[b1]]+E[Z1[a0]][Z1[b0]];}Zt p zf p<2 ze p)za q zf q<2 ze q){Z0 i=L[p],j=R[q],sign=(p==q?1:-1)Zi i<j){c+=zV sign*x.e4)*y.e5 Zi i+x.k==j)e=e+h2(i+x.Yt,L[p^1]+x.Yt,j,R[q^1]);}qw{c+=zV sign*y.e4)*x.e5 Zi j+y.k==i)e=e+h2(j+y.Yt,R[q^1]+y.Yt,i,L[p^1]);}}I{c,e};}X aq(ll t,J g,J r){I(g?log(X(g)):-60.)-t*br-zv r;}qf eD(am&YR Zr a,X bw){zb n<24||zi+.009>=bw zh++iq;qa X t=zi,bU=t+.70*(bw-t),fk zk 1,a.g),hC=zv fk,pay=fk*br Yf L=Yd>>(),R=Yd>>zn ll O Ze{},P Ze{};zC{O Za=O[ZR]+V[Z1 Za].o;P Za=P[ZR]+V[Z1 Za].p;}qd bE Zv(aN e){I e.g-hC*e.e;}Zt w:{7,1,13,3,21,5,34,9}){zb w*2+1>n||zi>=bU)Z;J l Ze,r Ze;Zu d6 Ze,de Ze Zt zl+w-1 zc i){l Za zo r Za=n-w ZY zD<w zI{zq Z1[i+j];l Za zk l Za,Zb l-j);r Za zM r Za,Zb r-j);
d6 Za zN x);de Za|=b6 Zc;}}za zl+w*2 zc i){zb(i&7)==0 Yc>=bU zA J z=w>=5?1:0;zF zk i+w zZ l Za);j<=r Za zI{zb i<l Zd||i>r Zd||(de Zd&d6 Za).any())Z;++fD;cv q=fT(a,O,P,i,j,w);X v=bE(q.g)-pay*q.an;q.qB=v-bE(qD(a,i,j zx qz((*L)Za Z3,q);q.qB=v-bE(qD(a,j,i zx qz((*L)Zd Z3,q);q.qB=v-bE(qA(a,i,j,w zx qz((*R)[i+w-1]Z3,q);q.qB=v-bE(qA(a,j,i,w zx qz((*R)[j+w-1]Z3,q);}}}X a6=a Zw,ag=a6 zW Ym fH=Y Zt k zo k<n Z4){zb(k&7)==0 Yc+.0007>=bw zA for(ZK a0:(*R)Zg)for(ZK a1:(*L)[k+1])ZD a0.n zd zD<a1.n zI{cv x=a0.a Za,y=a1.a Zd Zi fU(x,y))Z;++cD Yf[cy,e]=ig(a,x,y);qa ll c=a.c+cy Zi c>B)Z;qa qf m0=a.c+x.an>B||aq(a.c+x.an,a.g+x.g.g,a.e+x.g.e)<a6 zW;qa qf m1=a.c+y.an>B||aq(a.c+y.an,a.g+y.g.g,a.e+y.g.e)<a6 zW;zG m0&&!m1)Z;qa X v=aq(c,a.g+e.g,a.e+e.e)zE v<=ag)Z;am q=a Yf iI Zv(cv z){ZD z.k zd swap(YL[z.i+i],YL[z.j+i]zm;iI(x);iI(y);q.qL Zj q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c zY rej;Z;}Zu bj Ym ct ZL zC{zq YL Za zE Zb l>i||Zb r<i||(b6 Zc&~bj).any()){ct=Y;qj;}bj zN x);}zG ct)Z;Z0 width zk x.k,y.k);dd zk dd,width);gy zk gy,2*(x.k+y.k zx dH+=m0&&m1;fn+=a.c+x.an>B||a.c+y.an>B;ag=v;out=q;fH ZL}}++ca Zi fH zY gq;aL zk aL,ag-a6 zm aE+=zi-t;I fH;}}

qc c2{
#ifndef COUNTER_KIND
#define COUNTER_KIND 2
#endif
qT YP ax=52000 Y4 fL{short l zz m zz r YX cy YO aL zz eC zf X key=-1.e90;};J F Ze Ze,ih[10]Ze,ii[10]Ze,hb Ze,ix Ze,po Ze,pp Ze;qT fL hj[ax];qT J cq[ax],to Ze[110],ij Ze,bN Ze[110],da Ze,nr YO eY zz fG zz gf zz fZ zz cN zz eW zz fi zz g4 zz cr zz gX zz i3 YX as zz dA zz g9 zz ik zz c3 zf X aE=0.,et=0.;X Vg(Zr b,ll c,J g,J e zt q=b.g+g zE q<=0)I-1.e90;I log(X(q))-(b.c+c)*br-zv(b.e+e zm qf hZ(Zr p zt at Ze={}zH k zo k zc k Yp p.a Zg zE y<=0||y>n||at Zf||k<V Zf.l||k>V Zf.r zh za z:V Zf.aW)zG at Z3 zh at Zf=k;}zy}qs init(Zr b){z2 qW(F Za YC(n zX*qE(J zx zC{zq b.a Za;ix Zc YH po Za=po[ZR]+Zb o;pp Za=pp[ZR]+Zb p;ih Zl Za=i-Zb l;ii Zl Za=Zb r-i;hb Za=i<=1?0:hb[i/2]ZY}zC zF:V[b.a Za]ZN)++F Za[ix Zd]Zt zl zc i zt s zf ZQ){s+=F Za Zd;F Za Zd=s+F[ZR]Zd zu za k zo(ZB k)zc k)z1+(ZB k)-1 zc j){ih Zg Zd zM ih[Yt]Zd,ih[Yt][j+(ZB(Yt))]);ii Zg Zd zM ii[Yt]Zd,ii[Yt][j+(ZB(Yt))]zm nr zf fill(da,da Yb);fill(ij,ij Yb);}J df(Z0 a[10]Ze,J l,J r zt k=hb[r-l+1];I zg a Zg[l],a Zg[r-(ZB k)+1]zm qs jJ(am&q,qa fL&v){rotate(YL+v.l zZ YL+v.m zZ YL+v.r+1 zm qf eD(am&YR Zr b,X bU,J bg=COUNTER_KIND){zb b.c>B||b.g<=0||n<6||zi+.0006>=bU zh X st=zi ze eY;init(b);X gF=1./b.g;X qI=b.qi zn X aC=qI,bv=qI;fL qD,qA;J dV zz dW zf qf all ZL Z0 ib[]={1,2,3,5,8,13,21,34,55,89}Zt l zf l+1<n;l++){zG(l&15)Yc+.00022>=Z8;}za ai zf ai<10;ai++)za bi zf bi<10;bi++zJ ai>4&&bi>4)Z;
J m=l+ib[ai],r=m+ib[bi]zE r>n)Z ze as Zi df(ii,l zZ m)<r-m||df(ih,m zZ r)<m-l||F Y2 YT-F[l]YT-F Y2 Y2+F[l]Y2)Z ze dA ZA dc=ZC YT-po Y2)*(pp Y2-pp[l])-ZC Y2-po[l])*(pp YT-pp Y2);J*p=(J*)b.a;aN v=E[p[l]][p[m+1]]+E[p YT][p[l+1]]+E[p Y2][p[r+1]]-E[p[l]][p[l+1]]-E[p Y2][p[m+1]]-E[p YT][p[r+1]];fL h{(short)l,(short)m,(short)r,dc,v.g,v.e,0.};X u=v.g*gF-zv v.e Zi b.c+dc<=B){X x=Vg(b,dc,v.g,v.e)zE x>bv zW){bv=x;qD=h zu h.key=u-dc*br Zi nr<ax&&ij YT<110&&da[l]<110){cq[nr]=nr;to YT[ij YT++]=nr;bN[l][da[l]++]=nr;hj[nr++]=h;}qw all=Y;}}g9+=nr zE bg!=3)aC=bv;qw qD=fL zn qd gC Zv(qa fL&a,qa fL&h,J dg,J dr,qf f5){ll f=a.cy+h.cy zE b.c+f>B)I ze ik;c3+=f5;X upper=qI+a.key+h.key+dg*gF-zv dr Zi upper+2.e-12<aC)I;X z=Vg(b,f,a.aL+h.aL+dg,a.eC+h.eC+dr)Zi z>aC zW){aC=z;qD=a;qA=h;dV=dg;dW=dr;}}Zi bg!=1&&bg!=4){za k zo k<n Z4){zG(k&3)Yc+.00017>=Z8;}ZD ij Zg zd{Zn a=hj[to Zg Za];J x0=b.a Zg,x1=b.a[a.m],y0=b.a[k+1]Ya da Zg zI{Zn h=hj[bN Zg Zd];J y1=b.a[h.m+1];aN z=E[x1][y1]-E[x1][y0]-E[x0][y1]+E[x0][y0];gC(a,h,z.g,z.e,qo);}}}}zb bg!=1&&bg!=3 Yc+.00018<bU){sort(cq,cq+nr,[&](ZT){X a=hj Za.key,b=hj Zd.key;I a!=b?a>b:i<j;});ZD nr zd{zG(i&15)Yc+.00012>=Z8;}qa fL&a=hj[cq Za]Zi qI+2*a.key+2.e-12<aC zA zF=i ZY j<nr zI{qa fL&h=hj[cq Zd]zE qI+a.key+h.key+2.e-12<aC zA zG(a.r<h.l||h.r<a.l))Z;gC(a,h YC 0,Y zm}}Z5 bg==2||bg==4)all=Y;gX+=all;i3+=all&&bg==2 Ym aD=aC>b Zw zW&&qD.r;
zb aD){out=b;jJ(YR qD)zE qA.r)jJ(YR qA);Zq qL zn ll cf=b.c+qD.cy+qA.cy;J cg=b.g+qD.aL+qA.aL+dV,ce=b.e+qD.eC+qA.eC+dW Zi Zq c!=cf||Zq g!=cg||Zq e!=ce||Zq c>B||!hZ(out)zY g4;aD=Y;}zb aD zY fG;et+=Zq qi()-b.qi Zj qA.r zY fZ;cr+=qD.r==qA.l||qA.r==qD.l;cN+=b.c+qD.cy>B||b.c+qA.cy>B;eW+=Vg(b,qD.cy,qD.aL,qD.eC)<=b Zw&&Vg(b,qA.cy,qA.aL,qA.eC)<=b.qi(ZI++gf;}}aE+=zi-st;I aD;}}

qs fS(X qm zJ zi>=qm)I;qn=ag;Ys h7 zn b3::init zn ZD 4096 zd{cE Za=-log(-log((i+.5)/4096. zx cE[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zm X qr=zi,dv=h6 Yy;z2 aO[zp Za]=W[zp Za][Yz];J aD zz bZ YX fg zz jx zz iH zz jq zz aJ zf X aS=qr Ye(qo){zb(eZ&15)==0||as-aJ>=250000){aS=zi;aJ=as;}zb aS>=qm)I;X ad=Zy qT J cK zf zb cK<4&&ad>.22+.20*cK&&qm-aS>.09 zY cK;am z Zi c2::eD(z,ag,zg qm-.012,aS+.022))&&z Zw>ae zW){
#ifndef COUNTER_SHELF
qn=z;qN zn Ys zB<=n Yn)aO[zp Za]=W[zp Za][Yz];
#endif
}ZE)I;ad=Zy}qT qf gK=Y;zG gK&&ad>.38&&n>=39&&qm-aS>.27){gK ZL am q Zi ek::eD(q,ag YC zg qm-.084,aS+.164))&&q Zw>ae zW){qn=q;qN zn Ys zD zc j)aO[zp Zd]=W[zp Zd][zp[j+1]];}ZE)I;ad=Zy}qT qf fo=Y;zG fo&&ad>.60&&n>=31&&qm-aS>.29){fo ZL am q Ym got=b5::eD(q,ag,zg qm-.14,aS+.107 zx
#ifndef SEAM_BLOCKS_KEEP
zb got&&q Zw>ae zW){qn=q;qN()ze b5::iJ;Ys ZO zc k)aO[zp Zg]=W[zp Zg][zp[k+1]];}
#endif
ZE)I;ad=Zy}ds::fR(ad)zE ds::bu&&ad>=ds::fi){am current=qn;X a6=ae;hO::eD(qm);ds::final(qm);qn=ae>a6+1e-12?ag:current;Ys z2 aO[zp Za]=W[zp Za][Yz];ds::bu zf ZE)I;ad=(aS-qr)/(qm-qr zm eL r{};r.ac=aU(n zX;J jw=(er&2)?aU(gm):3 Ya jw ze j zt d=aU(n zX Yf w=[](J k){I W[zp Zg][zp[k+1]];}zE w(d)<w(r.ac))r.ac=d;}++eZ;J lo=n,hi YO b9=(er&2)?i8+aU(h1):4+aU(14);cI aZ[64];zU hG dw;copy_n(zU iw,2,zU bx)Yf cQ Zv(J e){zq zp[e],y=zp[e+1];J*p=&W Zc Zf;dw.c8(*p,-zU S*(1+zU aS)zm;X T=(er&1)?dv:aa*(h6*(1.-ad)+.006*ad);am h8,he=qn;X hd=qn Zw,hl=ae;X d4=-1e100;J be zf au::fM af{};YS hL wait{},eb{}Ym bI=Y,dS=Y,jH=Y,ej=Y,contains=Y Ym c1=Y,bD=Y zH k zf k<b9 Z4){r.beta=(k+1==b9)?0.:iR+fE()*(iQ-iR);r.eF=aa*jf*(1.-jo*ad)*fE zn r.dU=Yh g*br;zU aS=k;r.cW(wait,k+2<b9,k);r.scan Zj k&&bt&&aZ[Yt].b==aZ[Yt].c&&zU bx Zl&&aU(100)<dK){qd p=&aZ[Yt]Zi bt>1){bz<1>(r,p);bz<-1>(r,p ZI zb Z7 1)bz<1>(r,p);qw bz<-1>(r,p Yq aU(100)<ew&&((Z7 1)?bz<1>(r):bz<-1>(r)))++eo zE k)hR::jk(r.ac,r.ap)Zi af.ct){qV qc au ze f7;X cM=af.aE+max(0.,r.ap)Ym back=cM+dD Yy<af.gS+hR::hW(af.bs)zE bg==2)back=back&&k<=2 Zi bg==3)back=back&&ad>.42 zE back){++gd;af.reverse(dw);wait=eb;bI=jH;dS=ej;--k;c1 ZL r.qP=af.other;r.qp=af.bs;r.ap=af.gS;r.qO=-1.e100 ze af.qh;}af.ct=Y;}zb r.ap<-1e10 zA X qC=Yh qi zn J f8=dw.used;zU aS=k;eb=wait;jH=bI;ej=dS;bI|=dS;cI q=r.qP;aZ Zg=q;q.g5 zn
cQ(YL);cQ(q.b);cQ(q.d)zE q.b!=q.c)cQ(q.c);lo zM lo,YL);hi zk hi,q.d);q.apply()ze eg Yf cZ Zv(J i zt&w=W[zp Za][Yz];dw.dG(w);aO[zp Za]=w;};cZ(YL);cZ(q.d);cZ(YL+q.d-q.c)zE q.b!=q.c)cZ(YL+q.d-q.b);qN zn r.ac=r.qp Zi(YS bg&1)&&k+1<b9)dS=wait.apply(q,r.ac);X val=Yh qi zn b3::sample(r.ac,val)Zi val>d4){h8=qn;d4=val;be=k ZY bD=c1;contains=bI zE c1)++au::fH;}zb au::bg&&af.qh<au::f3&&r.ap-r.qO<au::hp Yy&&k+1<b9){X aE=(val-qC)*ar zE aE<r.qO-au::gn Yy){af.a7=q;af.other=r.bo;af.qI=f8;af.aE=aE;af.bs=r.aG;af.gS=r.qO-au::h4*r.eF*3.;af.ct=qo zu zb(eg&63)==0||as-aJ>=250000){aS=zi;aJ=as zE aS>=qm zA}zb er&4){X dh=(val-hd)*ar-zg 0,W[zp[r.ac]][zp[r.ac+1]])Zi(YS bg&4)&&k+1<b9)dh+=wait.hk Zj dh<-(i5 Yy+em*T)&&!af.ct)qj zu dw.iP Zj b3::qh)b3::cP(b3::qh>=b9)ze bZ Zi be&&d4>hd+T/ar*hc[Z7 65535]){qn=h8 zE d4!=hd zY aD;jx+=be;}qw++jq Zi ae>hl zY fg zE contains)++YS gc zE bD)++au::es zu qw{++iH;qn=he;}zb(er&1)&&bZ>=fX){X target=je*pow(1.-ad,fW)+eE;dv=qX(dv*exp(ef*(target-X(aD)/bZ)),.004 Yy,jv Yy);aD=bZ zf}zb(er&8)&&qn Zw<ae-24.*T/ar){qn=ag;lo zf hi=n;}zb hi>lo zJ(hi-lo)*12>n)Ys qw bF(lo zZ hi)Yr lo;i<=hi zd aO[zp Za]=W[zp Za][Yz];}b3::sync(zm}qc iW{qV qc ds;J cA Ze,dT Ze,ed Ze,first Ze Ze,ht[gN*8]ZA cV Ze,dF,aw,eS,iO;bK by Ze Y4 hQ{ll qi;U qM;J aT,k;}ah[gN*2];J g1(J t,qa bK&ao zt d=t ZG for(;;zt b=first Zh Yu,cs zf ZD 8 zd cs+=__builtin_popcountll(ao.a Za&by Zo.a Za);J qh=t-1-(b-ed Zo)+cs zE qh==ed Zo)I b zE qh<0||qh>=d)I 0;d=qh zu
qf bm(X qm,J ax,qf az,ll bc zY dF;aX*av=GA,*qp=GB;aX&bG=av Zl;bG zT J qB Ze,l Ze,o Ze,p Ze,freq Ze zT zC{cA Za YH o Za=az?V Za.p:V Za.o;p Za=az?V Za.o:V Za.p;}sort(cA zZ cA+n zZ[&](Y3 y){J z=o Zc*p Zf-o Zf*p Zc;I z?z<0:x<y;});z2{cnt Za zf bh Za zT qG Za zT by Za zT}U bn zz cn=479811351 ZA d5=dM;op Zl YW{zq cA Za;qB Zc YH dT Za=az?YE Zb l:Zb r;l Za=az?YE Zb r:Zb l;++freq[dT Za];qG[l Za]zN i);by[dT Za]zN i)ZP(i&31))bG.aW[i/32]=bn;op Za=(U(p Zc)<<32)+o Zc;d5+=zV J(bn))*p Zc;bn+=op Za;cn^=cn<<13;cn^=cn>>7;cn^=cn<<17;bT Za=cn;bG YV zN i);bG.qM^=bT Za;}zC{zq cA Za;cV Za zf z1<i ze j Yp cA Zd zE dT Za<=l Zd||(az?b6 Zc Zf:aK Zc Zf))cV Za+=o Zc*p Zf-o Zf*p Zc;}d5+=cV Za;Zn qJ=az?Zb suc:Zb aW Zi qJ zS)bG.aP zN i)YY qJ){J j=qB Zf ZP bh Za.ci(j)){bh Za zN j);gh Zd[cnt Zd++]=i zu freq Za+=freq[ZR];ed Za=i-freq Za Ya 8 zI{qG Za.a Zd|=qG[ZR].a Zd;by Za.a Zd|=by[ZR].a Zd zu zb d5>bc zh za t=n;t;--t)za d zf d zc d)first Zh Yu=ed Zh<=d?t:first[t+1]Yu;Zz);table Zd Zg=table Zd[k&(Yt)]+(i<=n?op Za:0 zm J qh=1,sz=8 Ye(sz<8*ax)sz*=2;aI Zl.dc=d5 zH zP zJ zK J eI YX dp=bc;qW(ht YC sz*qE(J zx qd gB Zv(zY iO;qF(ah,ah+ax,ah+eI,[](qa hQ&a,qa hQ&b){I a.qi==b.qi?a.qM<b.qM:a.qi<b.qi;});dp=ah[ax].qi;eI=ax;qW(ht YC sz*qE(J zx zD<eI ze j zt u=ah Zd.qM&(sz-1)Ye(ht Zk)u=(u zX&(sz-1);ht Zk=j+1 zu zH g zf g<qh ze g){zG(g&63)&&zK ZK z=av[g];J b=g1(t,z YV)ze aw;ZD 8 zd{
U qy=z.aP.a Za&qG Zh.a Za&by Zo.a Za Ye(qy zt k=i YJ(qy);qy&=qy-1 ze eS;U a=qC(z,k)ZA bB=zV J(op Zg))*J(a>>32)-zV J(a))*J(op Zg>>32)-cV Zg ZA v=aI[g].dc+bB zE v>dp)Z;U qM=z.qM^bT Zg;J u=qM&(sz-1)Ye(ht Zk){ZK a6=ah[ht Zk-1]zE a6.qM==qM){bK x=z YV,y=av[a6.aT]YV;x.g3(k);y.g3(a6.k);zG memcmp(&x,&y,qE x)zA}u=(u zX&(sz-1 zm zG ht Zk){ht Zk=++eI;ah[eI-1]={v,qM,g,k};}Z5 v<ah[ht Zk-1].qi)ah[ht Zk-1]={v,qM,g,k}zE eI==ax*2)gB(zm}}zG eI zh zb eI>ax)gB zn qh=eI Ya eI zI{qd u=ah Zd;J k=u.k;cD Zh Zd=(u.aT<<9)|k;aI Zd.dc=u.qi;ZK y=qp Zd;y=av[u.aT];y.qM=u.qM;y YV.g3(k);y.aP.g3(k)zH d zf d<cnt Zg ze d){J v=gh Zg Yu ZP y YV.aR(bh[v]))y.aP zN v zm za d=(k>>5)ZY d<=n/32 ze d)y.aW Yu-=op Zg;}swap(av,qp zm am q=qn Yr n,h zf i;--i zt z=cD Za ZS;YL[az?YE i:i]=cA[z&511];h=z>>9;}q.qL Zj q.c!=aI Zl.dc||q.c>bc zh qf bj Ze zT zC{zq YL Za ZP x||x>n||bj Zc||Zb l>i||Zb r<i zh ZU:Zb aW)zG bj Zf zh bj Zc ZL}qn=q;qN zn zy}qs find(zR za ax:{128,1024,4096})za r zf r<2 ze r){zb aj||zi>=qm)I;bm(qm,ax,r,ax==128?al.c:B zm}}qc iZ{qV qc ds Ym io(ZZ p,J*qC,J*bS,X qm,am&res){YP Q=11;J n0=p zr,q zz l[Q]Yl a[Q]Ze,o[Q]Ze Yl cw Ze Yl aB Ze Yl c9 Ze[Q]zT U bP[Q],hh zo{qV qc eH zH zl<=n0 Yn){aY Za=hA Za=bM Za zf zF=i ZY j<=n0 YU)zb aK[Yj[p[ZR]]][Yj[p[Z6]]])target Za[bM Za++]=j;}za i=n0;i;--i)++aJ,cJ(i)zH zl<=n0 Yn)zb aY Za)hA[aY Za]=i Zt zl<=n0 Yn)zG aY Za zJ q==Q zh zF YH j;j=hA Zd Yp Yj[p[Z6]];
o[q][l[q]+1]=o[q][l[q]]+V Zf.o;a[q][l[q]++]=y;}q++zu J first Ze Yl d5 Ze,qU Ze zH k zf k<n0;k++){zb k)cw Zg=cw[Yt]+(p Zg!=p[Yt]zX zE k&&cw Zg!=cw[Yt])first[cw Zg]=k;aB[cw Zg]=k;zq Yj[p Zg];d5 Zc zf qU Zc=n0 ZG qk(d5 Zc<n0&&!b7[d5 Zc].ci(x))d5 Zc++Ye(qU Zc>=0&&!b7[qU Zc].ci(x))qU Zc--;}zb q<2 Yw m=cw[n0-1],D zz iT[Q][Q];ZD q Yn){bP Za=hh zE hh>(~U(0))/(l Za zX zh hh*=l Za ZY zD<i YU)iT Za Zd=D,D+=(l Za zX*(l Zd zX Zt k:p)ZU zf y<l Za;y++)zb b6[Yj Zg][a Za Zf])c9[Yj Zg]Za=y ZY}qa ll fJ=ZW 60 Zi zV D)*(m zX>1300000||m>12||zV n0 zX*D>4500000 Yw qI[Q],qQ zf ZD q Yn)qI Za=qQ,qQ+=l Za ZY ZV ll>d((m zX*D),f((m zX*D),an(m*qQ*q),mu(an zr)ZA hr Ze zT qd dq Zv(J b,J i,J s,J j){I((b*qQ+qI Za+s)*q+j zm Yf dk Zv(J k,J i,J s,J j,J t Yp a Za[s];ZK x=V Zf Ym fail=c9 Zf Zd>t||max({s+t,d5 Zf,first[cw Zg]})>zg{s+t+n0-l Za-l Zd,qU Zf,k});I 4000000000LL*fail+zV o Za[s]+qC Zg+(q-1)*o Zd Zh)*x.p+zV bS Zg)*x.o;}zH b zf b<m;b++){J v=aB Zo;J gp=bS[v]-bS[v+1],go=qC[v+1]-qC[v];ZD q Yn){ll x Zp z zo z<=l Za;z++){ZK u=V[a Za[z-1]];x+=zV gp)*u.o-zV go)*u.p Ya q YU)zb i!=j)an[dq(b,i,z,j)]=-x zu}J bu=m?20:0 Zt it zf it<=bu;it++){fill(d zw d zO fJ);fill(f zw f zO fJ);fill(mu zw mu zO fJ)Zt zl<q Yn)zD<i YU zt w=l Zd zZ h=iT Za Zd;d[h+D*m+l Za*w+l Zd]=f ZS Zp b=m;b Z2 b--)za s=l Za;s Z2 s--)za t=l Zd;t Z2 t--zt r=h+D*b+s*w+t,k=aB Zo ZA&v=d YT Zi b<m)v=d[r+D]+an[dq(b Yo)]+an[dq(b,j,t,i)]zE s<l Za)v zM v,d[r+w]+dk(k Yo,t zx
zb t<l Zd)v zM v,d[r+1]+dk(k,j,t,i,s)Yq it<bu)za b zf b<m;b++)ZJ l Za;s++)za t zf t<=l Zd;t++){J r=h+D*b+s*w+t,k=aB Zo,u=dq(b Yo),v=dq(b,j,t,i)zE s<l Za)f[r+w]zM f[r+w],f YT+dk(k Yo,t ZH t<l Zd)f[r+1]zM f[r+1],f YT+dk(k,j,t,i,s zx ll z=f YT+an Zk+an[v];f[r+D]zM f[r+D],z);z+=d[r+D]-d ZS;mu Zk zM mu Zk,z);mu[v]zM mu[v],z Yq zK}za b=m ZG b Z2 b--zt dB=aB Zo ZY ZV ll>u(qQ),cz((q zX*(dB zX,fJ),hq(cz);ZD q Yn)ZJ l Za;s++){zD<q YU)zb j!=i)u[qI Za+s]-=an[dq(b Yo)];}J W=dB ZY cz Zl=hq[q*W]Zp k zf k<q;k++)ZU zf y<=dB;y++zt a=k*W+y,z=(q-k)*W+y zE cz Yk!=fJ)ZJ zg l Zg,dB-y);s++)cz[a+W+s]zM cz[a+W+s],cz Yk+u[qI Zg+s])zE hq Z3!=fJ)ZJ zg l[q-1-k],dB-y);s++)hq[z-W+s]zM hq[z-W+s],hq Z3+u[qI[q-1-k]+s]zm hr Zo=hr[b+1]+cz[q*W+dB]zE it==bu)Z;ZD q Yn)ZJ l Za;s++){ll h=fJ Zt v zf v+s<=dB;v++)zb cz[i*W+v]!=fJ&&hq[(i zX*W+dB-s-v]!=fJ)h zM h,cz[i*W+v]+hq[(i zX*W+dB-s-v])zE h==fJ)Z ZA hx=h+u[qI Za+s]-cz[q*W+dB]Ya q YU)zb i!=j)hx+=mu[dq(b Yo)]Ya q YU)zb i!=j){J k=dq(b Yo)ZA z=(hx/q-mu Zg)/(m zX;an Zg+=z zE abs(an Zg)>(ZW 45)zh}}}}ZV ll>().swap(f);ZV ll>().swap(d);ZV ll>i1((n0 zX*D)zH zl<q Yn)zD<i YU){J w=l Zd zZ h=iT Za Zd zH k=n0 ZG k Z2 k--zt b=cw Zg,jg=aB Zo==k&&b<m Zt s=l Za;s Z2 s--)za t=l Zd;t Z2 t--zt r=h+D*k+s*w+t Yf get Zv(Y3 y){I i1[D*(k zX+h+x*w+y]+(jg?an[dq(b,i,x,j)]+an[dq(b,j,y,i)]:0LL zm ZA z=get(s,t)Zi k==s+t+n0-l Za-l Zd)z+=4000000000000LL;
zb s<l Za&&b7 Zg.ci(a Za[s])&&c9[a Za[s]]Zd<=t)z zM z,get(s zZ t)+dk(k Yo,t ZH t<l Zd&&b7 Zg.ci(a Zd Zh)&&c9[a Zd Zh]Za<=s)z zM z,get(s,t zX+dk(k,j,t,i,s zx i1 YT=z zu zb zK}ql bV{ll aE;U key;J qR,aT;};ZV bV>bX={{0 YC 0,-1}};J ht zM n0+2,19);zQ index(ZB ht);ZV pair<ll,J>>cR={{0,0}};J eI zf qk(!cR zS){pop_heap(cR zw cR.qm(zx qd[f,g]=cR.back zn cR.pop_back Zj bX[g].qR<0)Z;bX[g].qR=~bX[g].qR ZP(++eI&255)&&zK bV qn=bX[g];J x[Q],k zz fk zf ZD q Yn)x Za=Yh key/bP Za%(l Za zX,k+=x Za,fk+=o Za[x Za]zE k==n0){res=al Ye(k)res.a[p[--k]]=~bX[g].qR,g=bX[g].aT;zy}ZD q Yn)zb x Za<l Za){J y=a Za[x Za]ZP b7 Zg.ci(y))Z Ym ok ZL zD<q YU)zb x Zd<c9 Zf Zd)ok=Y;zG ok)Z;U key=Yh key+bP Za;J h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Ye(index ZS&&bX[index ZS].key!=key)h=(h zX&((ZB ht)-1)ZA cy=Yh aE+zV fk+qC Zg)*V Zf.p+zV bS Zg)*V Zf.o ZP index ZS zJ bX zr>=200000){I Y;}index ZS=bX.qt zn bX.qe({ZW 60,key YC 0}zm J id=index ZS;ZK u=bX[id]zE u.qR<0||u.aE<=cy)Z;u={cy,key,y,g};J z0=k+1==n0?m:cw[k+1],h0=D*(k zX ZA h9=cy*(q-1)+hr[z0]ze x Za Zt z zo z<q;z++)zD<z YU)h9+=i1[h0+iT Z3 Zd+x Z3*(l Zd zX+x Zd];--x Za Zi cR zr>=450000 zh cR ZX(-h9,id);push_heap(cR zw cR.qm()zm}I Y;}ll aw,eS;J il,fY Ym jh(ZZ p,X qm zt m=p.qt Zj m<=1)zy J qB Ze,qC Ze,bS Ze,lo Ze,hi Ze;bK all;zC qB[Yj Za]=i Zt i:p)all zN Yj Za);U qM zz random=37499816439ULL Ya m zI{zq Yj[p Zd],l=Zb l,r=Zb r;bh Zc zT ZU:Zb aW)zb YG(y))bh Zc zN y);qw l zk l,qB Zf zX;
ZU:Zb suc)zG YG(y))r zM r,qB Zf-1);lo Zc=l;hi Zc=r zH t zf t<m ze t)zb l<=p Zh&&p Zh<=r)b7 Zh zN x)Yx<<13 Yx>>7 Yx<<17;bT Zc=random;qM^=random;}J o zz w YW zG YG(Yj Za))w+=V[Yj Za].p Yr 1,t zf i zc i){zq Yj Za Zi YG(x)){qC Zh=o;bS[t++]=w;}qw o+=Zb o,w-=Zb p;}am q zE io(p,qC,bS,qm,q))goto ga;{bK jE Ze={}zH z:p Yp Yj Z3 zH h:p){zq Yj ZS Zi y==x||hi Zc>hi Zf||b6 Zc Zf||b6 Zf Zc)Z Ym ok=qo Zt a:V Zf ZN)zb YG(a)&&!aK Zc Yk&&lo Yk<=hi Zc){ok=Y;qj;}zG ok)Z;J a=V Zf.o-Zb o,b=Zb p-V Zf.p ZA d=zV V Zf.o)*Zb p-zV Zb o)*V Zf.p zE a<0||b<0 zJ d<=0||m>96)Z Zt t zo t<=n&&d>=0 ze t)zb t!=x&&t!=y zt gV=YG(t)?lo Zh:qB Zh,b2=YG(t)?hi Zh:qB Zh Zi b2>max(lo Zc,lo Zf)&&gV<hi Zc)d+=zg 0LL,zV a)*V Zh.p+zV b)*V Zh.o zm}zb d>0||(d==0&&x<y))jE Zf zN x Yq zK}ql gr{bK ao;U h;J bq ZA val;};ZV gr>a,b;ZV qx>trace;qT J eh[ZB 17];J qr Ze;a.assign(1,gr{all,qM YC 0});trace Zx za t zf t<m ze t){qr Zh=trace.qt Zj qr Zh>12000000 zh qW(eh YC qE eh);b Zx zD<(J)a zr zI{zG(++aw&63)&&zK ZK u=a Zd;bK aP Zt z zf z<8 ze z){U f=u YV.a Z3&b7 Zh.a Z3 Ye(f Yp z YJ(f);f&=f ZG zG u YV.aR(bh Zf))aP zN y zm}za z zf z<8 ze z){U f=aP.a Z3 Ye(f){J y=z YJ(f);f&=f-1 zE aP.aR(jE Zf))Z ze eS ZA qi=u.val+zV u.bq+qC Zh)*V Zf.p+zV bS Zh)*V Zf.o;bK ao=u YV;ao.g3(y);U h=u.h^bT Zf;J id=h&131071 Ye(eh[id]){ZK v=b[eh[id]-1]zE h==v.h&&!memcmp(&v YV,&ao,qE ao)zA
id=(id zX&131071;}zG eh[id]zJ b zr==65536 zh b.qe({ao,h,u.bq+V Zf.o,ZW 61});eh[id]=b.qt zn trace.qe(0 zm J k=eh[id]-1 zE qi<b Zg.val)b Zg.val=qi,trace[qr Zh+k]=(j<<9)|y zu}zb b zS zh a.swap(b zm q=al Zt i=m-1,k zf i Z2--i){qx h=trace[qr Za+k];YL[p Za]=h&511;k=h>>9 zu ga:q.qL zn J bj Ze zT zC{zq YL Za zE x<1||x>n||bj Zc||Zb l>i||Zb r<i zh ZU:Zb aW)zG bj Zf zh bj Zc zo}zb q.c<al.c){qn=q;qN(zm zy}qs eD(zR ZV ZV J>>bf(1);zC bf Zl.qe(i)Ye(!bf zS Yc<qm){qd p=qP(bf.back(zx bf.pop_back zn J m=p zr,a zz b zz ag zf ZD m zd{J lo=n,hi zf zF YH j<m zI{ZK v=V[Yj[p Zd]];lo zM lo,v.l);hi zk hi,v.r)Zi i&&lo<=p[ZR]zA zb j+1<m&&hi>=p[j+1])Z;J d zM j+1-i,m-Z6+i)zE d>ag)ag=d,a=i,b=j+1 zu zb ag){bf ZX(p.qu()+a,p.qu()+b);p.erase(p.qu()+a,p.qu()+b);bf.qe(qP(p)ZI{++il Ya m zI b7 Zd zT fY+=jh(p,qm zm}}}qc i0{J cO zf qf bB(Y3 y){I Zb r<V Zf.l||(aK Zc&b6 Zf).any(zm qs eD(){zL){cO+=erase_if(Zb suc,[&](J y){I bB(x,y zm);erase_if(Zb aW,[&](J y){I bB(y,x zm zm}}qc SP{ql bk{J O,P;zQ v;};J jl,js,fw,hg Ym qC(qa bk&a,qa bk&b){I zV a.P)*b.O>zV b.P)*a.O;}ZV ZV J>>b8(Zu ao,qf g0){ZV ZV J>>z Ye(ao.any()){size_t x=ao._Find_first zn ao.qH(x);z ZX(1,x);ZK v=z.back zn for(size_t i zf i<v zr zd{J u=v Za Yf qy=b6 Zk|aK Zk;qy=(g0?qy:~qy)&ao;ao^=qy;for(size_t y=qy._Find_first zn y<N;y=qy._Find_next(y))v.qe(y);}}I z;}

qf iu(ZZ v,ZV bk>&YR zR J n=v.qt Zj n>14 Yw aQ=ZB n;zQ O(aQ),P(aQ),hB(aQ),jK(aQ);ZV ll>val(aQ);J qy Ze zT ZD n zd zD<n zI zb b6[v Za][v Zd])qy Za|=ZB j Zt m zo m<aQ ze m zt j=zj m),r=m^(ZB j);O Y2=O YT+V[v Zd].o;P Y2=P YT+V[v Zd].p;hB Y2=hB YT|qy Zd;}za fC=aQ ZG fC;){zb zK J aM Zp m=fC;m;m=(m-1)&fC)zG(hB Y2&fC&~m)){zG aM||zV P Y2)*O[aM]>zV P[aM])*O Y2||(zV P Y2)*O[aM]==zV P[aM])*O Y2&&zs(qx)m)<zs(qx)aM)))aM=m;}zG aM zh za m zo m<=aM ze m)zb(m&~aM)==0){ll w=ZW 62;J bJ=-1 Zt x=m;x;x&=x-1 zt j=zj x)zE qy Zd&m)Z;J q=m^(ZB j)ZA z=val[q]+zV V[v Zd].o)*P[q]zE z<w){w=z;bJ=j zu val Y2=w;jK Y2=bJ;}bk a{O[aM],P[aM],{}}Zt m=aM;m;zt j=jK Y2 zE j<0 zh a.v.qe(v Zd);m^=ZB j;}Zq qe(qP(a zx fC^=aM;}++hg;zy}qf bm(ZZ eu,ZV bk>&YR zR zb zK++fw zE eu zr==1){zq eu Zl;Zq qe({Zb o,Zb p,{x}});zy}Zu qy zH x:eu)qy zN x)Yf z=b8(qy,qo)Ym cj=z zr>1;zG cj){z=b8(qy,Y)zE z zr==1)I iu(eu,YR qm);sort(z zw z zO[](ZZ a,ZZ b){I aK[a.front()][b.front()];})ze js;}qw++jl;for(Zn v:z){ZV bk>p ZP bm(v,p,qm)zh for(ZK j:p){Zq qe(qP(j zx qk(!cj&&out zr>=2&&qC(Zq back(),out[out zr-2])){bk b=qP(Zq back(zx Zq pop_back zn ZK a=Zq back zn a.O+=b.O;a.P+=b.P;a.v.insert(a.v zO b.v zw b.v.qm(zx}}}zb cj)stable_sort(out zw out zO qC);zy}

J ex zz ez zz dI zz ey zf X fv zf qf dJ(am&q,zR++ex;X t0=zi;J qB Ze,cnt Ze,rem Ze zT am t{}Zt zl<=n Yn Yp YL Za zE y<1||y>n zh qB Zf YH}za x zo x<=n;x++){cnt Zc=J(Zb aW zr)ze rem[Zb r];}za t0 zo t0<=n;t0++){zb(t0&31)==1&&zK J L=t0,b zf qk(L<n&&(b+=rem[L])<L-t0 zX++L;J bJ zf z1<=n YU)zb cnt Zd==0&&V Zd.l<=t0&&t0<=V Zd.r&&V Zd.r<=L&&(!bJ||qB Zd<qB[bJ]))bJ=j;zG bJ zh t.a[t0]=bJ;cnt[bJ]=ZG--rem[V[bJ].r]YY V[bJ]ZN)--cnt Zf;}J at Ze={}zH zl zc i Yp t.a Za zE at Zf||i<V Zf.l||i>V Zf.r zh za v:V Zf.aW)zG at[v]zh at Zf YH}t.qL()ze ez;fv+=zi-t0;ey+=equal(t.a zZ t.a+n zZ YL zX zE t.c>B zh++dI;q=t;zy}

qf jj(am&q,zR zQ z(n);iota(z zw z zO 1);ZV bk>eV;zG bm(z,eV,qm)Yw p zz at Ze zT for(Zn b:eV)za x:b.v){at Zc=++p;YL[p]=x;}zb p!=n zh zL zJ at Zc<Zb l||at Zc>Zb r)I dJ(q,qm)YY Zb suc)zb at Zc>=at Zf zh}q.qL zn zy}qs dL(zJ n<20)I;am z zE jj(z,zi+.028)&&z.c<=B){qn=z;qN(zm}}

J main(){read zn al.c=ZW 62;construct(0.)zE n>1){ZD 65536 zd hc Za=log((i+.5)/65536.);ZD 8&&(!aj||i<2)zd construct(fE()*.25)ZP aj)SP::dL zn zG aj){dN::fV zn construct(0.,qo);zG aj){qn=al;gH(bR*.8 zm zG aj)hK::aF(bR*.81)ZP aj)iZ::eD(bR*.26);zG aj)iW::find(bR*.68 zm qn=al;Ys zG aj)eM(zi,bR,qo)Zi aj Yc+.002<bR){i0::eD zn qn=ag;Ys ie(Q+n*85000.);X fr=.09;fh zn X aS=zi;eM(aS,aS+(bR-aS)*fr,Y);fS(bR zm}ZK res=aj?ag:al;

zC printf("%d%c",res.a Za," \n"[i==n]zm
