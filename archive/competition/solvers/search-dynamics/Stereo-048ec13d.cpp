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
#define Za for(
#define Zb if(
#define Zc zm(
#define Zd );}
#define Ze __builtin_ctz(
#define Zf min(
#define Zg ;}}
#define Zh ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp
#define Zi +1]
#define Zj zh(
#define Zk ){X
#define Zl )zl
#define Zm zs(
#define Zn .set(
#define Zo __builtin_popcount(
#define Zp ;qm(
#define Zq -1]
#define Zr zj k){
#define Zs Y qr){
#define Zt ));
#define Zu )qo;
#define Zv zw(
#define Zw zO){
#define Zx ae=(aR-qs)/(qr-qs
#define Zy =[&](
#define Zz ){++
#define ZA +1)
#define ZB ll(
#define ZC a.a[
#define ZD .a[
#define ZE max(
#define ZF [b]
#define ZG ++]=
#define ZH )xa
#define ZI +1,
#define ZJ st.bT->
#define ZK -1)
#define ZL qc qd&
#define ZM .qi(
#define ZN ;};
#define ZO zo{}
#define ZP ){zt
#define ZQ [h]
#define ZR ;--i)
#define ZS ){J
#define ZT {};
#define ZU l zd
#define ZV X k=
#define ZW ;ll
#define ZX .cj(
#define ZY (X x
#define ZZ zJ<q;i++)
#define Z0 out.
#define Z1 bitset<N>
#define Z2 ]][p[
#define Z3 [p[
#define Z4 =read zu
#define Z5 <-xd S/2)
#define Z6 ++)
#define Z7 X y
#define Z8 zf p
#define Z9 d.bl zx zg
#define Ya a zn
#define Yb -1;
#define Yc +1;
#define Yd zo zQ
#define Ye aM z8=W z8[zy[i
#define Yf ;qd
#define Yg .ql()
#define Yh zg=
#define Yi [1]
#define Yj zo;
#define Yk zd;
#define Yl zJ<
#define Ym <<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0
#define Yn zf o
#define Yo st.ew(
#define Yp fill(
#define Yq =qu;
#define Yr .emplace_back(
#define Ys zU)
#define Yt template<
#define Yu c.t xb.
#define Yv +1.e-13
#define Yw z zi z<2 zj z
#define Yx qe<
#define Yy [d]
#define Yz 1LL<<
#define YA zf suc
#define YB zd)
#define YC xe>i||z4<i
#define YD qn=q;qR zu
#define YE g==0&&n>1?-60.:log
#define YF for zR
#define YG b2(b,i,s,j
#define YH X u=
#define YI >=0;
#define YJ Za X
#define YK ){Zb
#define YL {Zb
#define YM ;Zb
#define YN beta*ZE-250000,Zf 0,qP))-dY*dc+eG*jitter zu Zb aw>=0)h-=xd hv[aw]*aa Zc as&&h>qF-bx)h
#define YO zK<=n/8 Ys Za ZV 1;k<256 Zr zk j*8+Ze k);table zn zx=table zn[k&(k ZK]+(i<=n?op zd:
#define YP )Zc
#define YQ aR=zp Zc aR>=qr)J;Zx Zd
#define YR Zj X
#define YS Za zK<
#define YT Za Yl
#define YU ;Za
#define YV Zb!
#define YW ;}Zb
#define YX Zc!
#define YY zi Za
#define YZ Zd}
#define Y0 t Zk h Zm 3,(t ZK/5);qG(a,a+h,a+t,greater<X>
#define Y1 Zd qy
#define Y2 ZN qg
#define Y3 zT<bL zd Zr zr target zd zx Zc bf zn==az ZH
#define Y4 ZB X(op zx))*X(a>>32)-ZB X(a))*X(op zx>>32)
#define Y5 k,i,s,j,t Zt Zb t<l zn
#define Y6 Zd Zb
#define Y7 s=ZU;s YI s--)Za zG l zn;t YI t--Zk r=h+
#define Y8 be zd ZX j)){be zd Zn j);ct zn[cnt zn ZG
#define Y9 Zi]
#define Xa )Zb
#define Xb Zj zK<
#define Xc Za Z7 zi y
#define Xd zr 1;j<
#define Xe sort(
#define Xf qy Zb
#define Xg k Zq
#define Xh ed()&
#define Xi a9<qa>(
#define Xj [k Zi
#define Xk Zk y=
#define Xl Zj zk
#define Xm Z6 Zb
#define Xn D>0?
#define Xo 1<<
#define Xp *64+qv(
#define Xq )&&
#define Xr make_unique<array<array<iY,2>,N
#define Xs u.b=u.
#define Xt qc xf&
#define Xu ax Zm ax,
#define Xv Yx ll>
#define Xw X a,X b,X
#define Xx zi ll
#define Xy zh zL
#define Xz z6 Zl
#define XA qn=af;qL zu
#define XB load(
#define XC ix zn
#define XD Yp bX+l,bX+
#define XE V zn.
#define XF =qa
#define XG +w Zq
#define XH (a,
#define XI ||aD-az>=250000){aR=zp;az=aD
#define XJ xb,q);q.qD=v-bC
#define XK d zi d<=c5 zj d
#define XL ac::
#define XM Y p0 Zv e0,e1),p1 Zv e2,e3);
#define XN ;random^=random
#define XO *aa
#define XP qn.
#define XQ length(
#define XR an ZD p
#define XS [2]
#define XT <=qr zj
#define XU {qw X
#define XV zq,X j
#define XW zp>qr Zl
#define XX zd zY
#define XY swap(
#define XZ s zi s<=
#define X0 qc X
#define X1 n+1-
#define X2 index ZQ
#define X3 delta zg
#define X4 construct(
#define X5 bN>0?
#define X6 b8 zg
#define X7 all ZX
#define X8 ZI z*4);memmove(p+a+z ZI p
#define X9 T zD.
#define Wa .qx()+
#define Wb .clear
#define Wc ,l,r,cR,bK,k,f
#define Wd *p=zy
#define We zN(
#define Wf +=100.*(exp(ag)-exp(a4))/
#define Wg zi X
#define Wh ze k)aM[zy zx]=W[zy zx][
#define Wi zd]
#define Wj zH}
#define Wk qh X
#define Wl bW::
#define Wm Zy X
#define Wn Z3 a
#define Wo .ap
#define Wp ){qd
#define Wq &255]+table[b
#define Wr zd[
#define Ws zO Zk
#define Wt xg{zt
#define Wu read(
#define Wv r[m ZG q.
#define Ww qh qq
#define Wx long long
#define Wy j++Zk w=l zn ZI h=iW zV
#define Wz ht zY
#define WA gnu::vector_size(16)]]=
#define WB f.qY.
#define WC c,h,k,g,v
#define WD aH zg
#define WE [4]zQ
#define WF E[a.a zA]
#line 16 "CF2291A-Stereo.cpp"
#define J return
#define X int
#define Y double
#define qa false
#define qb continue
#define qc const
#define qd auto
#define qe vector
#define qf namespace
#define qg struct
#define qh inline
#define qi push_back
#define qj bool
#define qk count
#define ql value
#define qm while
#define qn cur
#define qo break
#define qp size
#define qq void
#define qr end
#define qs start
#define qt next
#define qu true
#define qv __builtin_ctzll
#define qw constexpr
#define qx begin
#define qy else
#define qz unsigned
#define qA include
#define qB mask
#define qC before
#define qD rank
#define qE using
#define qF second
#define qG nth_element
#define qH right
#define qI last
#define qJ left
#define qK release
#define qL reset
#define qM sizeof
#define qN first
#define qO prev
#define qP weak
#define qQ hash
#define qR retain
#define qS static
#define qT base
#define qU span
#define qV assess
#define qW float
#define qX memcpy
#define qY move
#define qZ high
#define za clamp
#define zb memset
#define zc X i=1;i<=n;++
#define zd [i]
#define ze <=n;++
#define zf V[x].
#define zg [x]
#define zh ;for
#define zi =0;
#define zj ;++
#define zk X i=
#define zl J qa;
#define zm ;if
#define zn [j]
#define zo [N]
#define zp cpu()
#define zq X i
#define zr X j=
#define zs =min
#define zt X x=
#define zu ();
#define zv [y]
#define zw =max
#define zx [k]
#define zy qn.a
#define zz .qp()
#define zA [i-1]
#define zB .qx(),
#define zC [t]
#define zD [0]
#define zE .000002*
#define zF =0,
#define zG X t=
#define zH J qu;
#define zI .qr()
#define zJ zq zi i
#define zK X j zi j
#define zL (zc i)
#define zM .a zd
#define zN =0 zh
#define zO zj i
#define zP V zv.
#define zQ zo,
#define zR (zt 1;x ze x)
#define zS (zG 1;t ze t)
#define zT X k zi k
#define zU zj j
#define zV zd zn
#define zW zg zv
#define zX (zr 1;j ze j)
#define zY [u]
#define zZ zo={}
#define z1 [j-1]
#define z2 X y:zf aV
#define z3 V zd.
#define z4 zf r
#define z5 zd=
#define z6 zp>=qr
#define z7 qc ao&a
#define z8 [zy zd]
#define z9 .empty()
#define xa qb;
#define xb [z]
#define xc zk 1;i
#define xd ab::
#define xe zf l
#define xf qe<X>
#define xg for zL
#define xh (zJ ze i)
#line 16 "short.cpp"
qE qf std;qE ll=Wx;qw X N=508;Y bR=4.52;qh Y zp{J clock()*(1./CLOCKS_PER_SEC Zd qf hR{char eZ[Xo 16];zt 0,y zi Wk qt(YK x>=y){x zi y=(X)fread(eZ,1,qM eZ,stdin YP!y)J 0;}J eZ[x++];}ll Wu qj f XF Zk c=qt zu qm(c<=32&&c)c=qt zu ll a zi qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qt zu}Zb f Zk k=1000;a*=k Zc c=='.'){c=qt zu qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qt zu}}}J a Zg uint64_t dP=14536031621304249141ULL;qh uint32_t ed(){dP^=dP<<7;dP^=dP>>9;J(uint32_t)dP;}Wk aT(X n ZS X((uint64_t(ed())*n)>>32 Zd qh Y fL(ZS(ed()+.5)*0x1p-32;}qg aN{X g,e ZN qh aN operator+(aN a,aN b ZS{a.g+b.g,a.e+b.e};}qh aN operator-(aN a,aN b ZS{a.g-b.g,a.e-b.e};}qg eN{X l,r,o,p;xf aV,suc ZN X n,m ZW B,c4;Y bn;eN V Yj X Q;aN E zo Yj X b3 zQ nt;Z1 b8 zQ aH Yj X dl Yj qg ao{X a zZ ZW c Wg g zF e zi qq qV(){c=c4;g=Q;e Xx o zN zL{zt a Yk c+=o*Z8;o+=Yn;aN s=E[a zA]zg;g+=s.g;e+=s.e Zg Y ql()qc{J(YE((Y)ZE g,1)))-c*bn-zE e Zg qn,af,an;Y ag=-1e60;qj aj XF;qq Wu){qE hR::read;n Z4 ll L Z4 B Z4 bn=1./B;xg{Q+=Wu 1);eN&h=V Yk h.o Z4 h.p Z4 c4+=L*h.p+Wu)*h.o;}xg for zX E zV.g=Wu 1);xg for zX E zV.e=Wu 1);m Z4 Za xc<=m Ws u=Wu),v Z4 V zY.suc ZM v);V[v].aV ZM u Zd X cnt Yj xg{z3 l Z4 z3 r=Wu YP!(cnt z5(X)z3 aV zz))b3[nt ZG i;}YT n Zw zt b3 Yk xe Zv xe,1+(X)X6.qk(Zt Za Z7:YA){zP l Zv zP l,xe ZA;b8 zv|=X6;b8 zv Yh qu YX--cnt zv)b3[nt ZG y Zg
Za zk n Yb i YI--i ZP b3 Yk z4 Zm z4,n-(X)WD.qk(Zt Za z2){zP r Zm zP r,z4 ZK;aH zv|=WD;aH zv Yh qu;}++dl[z4]Zg qq qR(YK XP c<an.c)an=qn Zc XP c<=B){Y v=qn Yg Zc v>ag){aj Yq af=qn;ag=v Zg}qf dR{qg hJ{X u,eb ZW fh Y2 Cut{Yx hJ>dT[N+2];X fn[N+2],b2[N+2],q[N+2];qS qw X S zF T=N;qq dw ZY,Z7,ll ax){dT zg ZM{y,X(dT zv zz),ax});dT zv ZM{x,X(dT zg zz)-1,0}Zd qj bfs(){zb(fn,0,qM fn);fn zD=1;q zD Wg h zF t=1 Zp h<t ZP q[h++]YU qd&a:dT zg Xa a.fh>0&&!fn[a.u])fn[a.u]=fn zg ZI q[t ZG a.u;}J fn[T];}ll push ZY,ll ax YK x==T)J ax YR&k=b2 zg;k<(X)dT zg zz Zr hJ&a=dT zg zx Zc a.fh>0&&fn[a.u]==fn zg ZA{ll z=push(a.u,Zf ax,a.fh)YP z>0){a.fh-=z;dT[a.u][a.eb].fh+=z;J z Zg}fn zg zi J 0;}qq ee(){qm(bfs()){zb(b2,0,qM b2)Zp push(S,Yz 60)>0){}}}};Cut gF;X db zQ c2;Y pr Yj qq fE(Xt s){ll O zF P zi++c2;YJ x:s)O+=Yn,P+=Z8,db Yh c2,gF.dT zg Wb(YP s zz>1){gF.dT zD Wb zu gF.dT zo Wb()YR x:s){ll z=Z8*O-Yn*P YM z>0)gF.dw(0,x,z);Xf z<0)gF.dw(x,N,-z)Zj z2 Xa db zv==c2)gF.dw(x,y,Yz 58 Zd gF.ee zu xf a,b YR x:s)(gF.fn zg?a:b)ZM x)YM!a z9&&!b z9){fE(a);fE(b);J Zg Y f=5.*P/(O+5.*P)YR x:s)pr Yh f;}qq f0(){xf all(n);iota(all zB all zI,1);fE(all YZ qj jE(X l,X r,Y qr Zk k=r-l+1 Zc k<2||k>20 Zl X id zZ,pr[21]={},ok[21]=ZT X a[21];YT k Zw zt zy[l+i];a z5 x;id Yh Xo i;}YT k Zw zt a zd Zj z2)pr zd|=id zv Xb k Ys Zb l+j>=xe&&l+j<=z4)ok zn|=Xo i;}
X0 L=Xo k;qw ll gD=Yz 61;qS ll f[Xo 20];qS X gd[Xo 20];qS qz char cz[Xo 20];Yp f ZI f+L,gD);f zD zi gd zD We X s zi s<L-1 zj s Xa f[s]!=gD YK(s&8191)==0&&XW X v=ok[Zo s)]&~s Zp v){zr Ze v);v&=v-1 Zc pr zn&~s ZH zG s|(Xo j);eN&h=V[Ya]ZW g=f[s]+ZB gd[s])*h.p Zc g<f zC){f zC=g;gd zC=gd[s]+h.o;cz zC=j Zg}Zb f[L Zq==gD Zl X z=L-1 Xl r;i>=l ZR{zr cz xb;z^=Xo j;zy z5 Ya;}Wj qq gN(Y qr Zk ho zF l=1 Zj xc<=n&&zp<qr Zw ho Zv ho,V z8.r)YM ho==i){jE(l,i,qr);l=i+1 Zg XP qV zu qR zu}qf bP{qE Bits=Z1;qE U=uint64_t;qg Lot{U free[8]{},aI Wg qt zQ qO zQ qZ zF aZ zF qD zi qq open(){qt zD=1 zh zS{qt zC=t Yc qO zC=t Yb X q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qO[n Zi=n;}qq put ZY Zk q=x>>6;U aB=free[q]&(~U(0)<<(x&63)YP!aB){U qB=aI&(~U(0)<<(q ZA YP!qB){qZ=n Yc J;}q=qv(qB);aB=free[q];}zr q Xp aB);free[q]^=aB&-aB YX free[q])aI^=U(1)<<q;qZ Zv qZ,j YP j<=aZ){--qD Zc j==aZ)aZ=qO zn;}qt[qO zn]=qt zn;qO[qt zn]=qO zn;}X qs(X d YK d<=0)J 1 Zp qD<d)++qD,aZ=qt[aZ]Zp qD>d)--qD,aZ=qO[aZ];J aZ+1 Zg;Bits bF(X0*fm,X k YK k<1||k>n)J ZT X l=1,r=X1 k;Bits ir,aV,dM;YT k Zw zt fm zd Zc ir zg||aV zg)J ZT l Zv l,xe-i);r Zm r,z4-i YP l>r)J ZT ir Zn x);aV|=X6;dM|=WD;}aV&=~ir;dM&=~ir Zc(aV&dM).any())J ZT X bm ZO,link ZO;xg YV ir YB YL aV YB l Zv l,z3 l ZA Zc dM YB r Zm r,z3 r-k);X d=aV zd?1:z3 r;link z5 bm Yy;bm Yy=i YW l>r)J ZT Lot p;p.open zu X m zF delta ZO YR b=1;b ze b){
Za zr bm ZF;j;j=link zn){p.put(dM zn?n+1:XE l)zj m;}X h=b-k+1 YX m||p.qZ<h ZH
#line 77 "short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
Za zG 1,v zi t<=r zj t){v+=delta zC YX v&&t>=l)ans Zn t Zd J ans Zg qf hO XU K=20;qE U=qz;X qJ zQ qH zQ cY Yd bA zo[K],bp zo[K],aC zQ c8 zo ZW av,eV,i9;X width;qj gr(Zs xg YL!(i&31 Xq XW qd bF=bP::bF(&i,1 YP bF.none()Zl X a=1,b=n Zp!bF[a])++a Zp!bF ZF)--b;qJ z5 a;qH z5 b;}Yp dl,dl+n ZI 0)Xy{z3 l=qJ Yk z3 r=qH zd zj dl[qH Wi;}Wj ll el[K]XS[1024];qh ll at(X s,X c,X j ZS cY[bA[s][c]][bA[s]zn];}qj bh(Zs width Wg id zZ,qT zZ,used zi Yp aC,aC+n ZI 0);Yp c8,c8+n ZI 0)zh zS{YF Zb xe==t Zk h=Ze~U(used)YP h==K){width=K Yc zl}width Zv width,h ZA;id Yh h;used|=Xo h Zj zr t;j<=z4 Ys bA zn ZQ=x;c8[z4]|=Xo h;}aC zC=used;used^=c8 zC YW zp>qr||!width Zl ll lower=c4 Xy Za Xd i zU Zk u=z3 o*XE p,v=XE o*z3 p;X af=(aH zV||z3 r<=XE l)?u:(aH zn zd||XE r<=z3 l)?v:Zf u,v);lower+=af;cY zV Zv 0,u-af);cY zn zd Zv 0,v-af Y6 lower>B Zl X0 qp=Xo width,aB=width/2,lo=Xo aB,hi=qp>>aB;X cE[K Zi={},bi zF f4 zi xf key(qp)Xb qp Ys key zn=cE[Zo j)]++zh zS{f4+=Zo c8 zC);qT zC=bi;bi+=cE[t-f4]YW XW qw ll gD=Yz 61;Yx qz char>dZ(bi);Xv ak[]={Xv(qp,gD),Xv(qp,gD)};xf aI XS;ak zD zD=lower;aI zD ZM 0)zh zS YL XW X a=(t ZK&1,b=1-a;aI ZF Wb zu ll constant[K]YR h zi h<width zj h Xa aC zC>>h&1 ZP bA zC ZQ,q YY z2 Xa zP r>=t)q|=Xo id zv;bp zC ZQ=q ZW z zN zX Zb XE r>=t)z+=cY zg zn;
constant ZQ=z Zj Xd lo Ys el ZQ zD zn=el ZQ zD[j&(j ZK]+at(t,h,Ze j Zt Za Xd hi Ys el ZQ Yi zn=el ZQ Yi[j&(j ZK]+at(t,h,aB+Ze j)Zd YJ s:aI[a]YK!(++av&8191 Xq XW ll ql=ak[a][s];ak[a][s]=gD;X ai=aC zC&~s,cW=ai&c8 zC Zc cW YK cW&(cW ZK ZH ai=cW;}qm(ai Zk h=Ze ai);ai&=ai-1 Zc bp zC ZQ&~s ZH X qt=(s|(Xo h))&~c8 zC zj eV ZW v=ql+constant ZQ-el ZQ zD[s&(lo ZK]-el ZQ Yi[s>>aB]Zc v>B Zz i9;xa}Zb v>=ak ZF[qt]ZH Zb ak ZF[qt]==gD)aI ZF ZM qt);ak ZF[qt]=v;dZ[qT zC+key[qt]]=h Zg Zb aI ZF z9 Zl}ao q=qn;X s We zk n;i;--i Zk h=dZ[qT zd+key[s]];q zM=bA zd ZQ;s=(s|c8 YB^(Xo h Zd q.qV(YP s||q.c!=ak[n&1]zD||q.c>B Zl X qD zZ;Wt q zM YX x||x>n||qD zg||YC Zl Za z2)YV qD zv Zl qD Yh i;}YD Wj qq aE(Zs YV gr(qr))J;qn=an;gN(qr YP!aj)bh(qr YZ Y a7 Yj qq X4 Y cG,qj iso XF Zk cnt zQ rem zZ;Y iX zo ZW O zQ P zo Xl n Yb i YI--i ZP b3 Yk O Yh Yn;P Yh Z8;cnt Yh zf aV.qp zu qd&s=YA YM s zz>1)Xe s zB s zI,[&](XV ZS O zd*P zn<O zn*P Yk})YU Z7:s Xa zP aV zz==1&&O zg*P zv>O zv*P zg){O zg+=O zv;P zg+=P zv;}a7 Yh iX Yh 5.*P zg/(O zg+5.*P zg)+cG*(fL()-.5 YP iso)iX Yh dR::pr zg+cG*(fL()-.5);rem Yh dl zg;}for zS{X ay=t,q zi qm(ay<n&&(q+=rem[ay])<ay-t ZA++ay;Y key=-1.e80;X x zi for zX YV cnt zn&&XE l<=t&&XE r<=ay&&iX zn>key){x=j;key=iX zn;}
#line 118 "short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
X ix zQ po zQ pp zQ bz zQ a8 Yj X sl zQ sr Yj aN cT Yj X gO Yj Wk le ZY Zk v=bz zg Zc v)J v;v=xe Zj z2)v Zv v,ix zv ZA;J bz Yh v;}Wk ri ZY Zk v=a8 zg Zc v)J v;v=z4 Zj Z7:YA)v Zm v,ix zv ZK;J a8 Yh v;}Ww bD(X l,X r,qj qL XF Zk*a=zy Xl l;i<=r Zw zt a Yk eN&h=V zg;ix Yh i;po z5 po zA+h.o;pp z5 pp zA+h.p;sl z5 i-h.l;sr z5 h.r-i;cT zA=E[a zA]zg YM!qL){YJ u:h.aV)a8 zY We X u:h.suc)bz zY zi}}cT[r]=E[a[r]][a[r Y9;}qq qL(){zb(bz,0,qM bz);zb(a8,0,qM a8);bD(1,n,qu Zd qh qj shift(X b,X c,X d YK!d)zH X*z=d>0?sr:sl;X h=abs(d)YU zr b Yc j<=c Ys Zb z zn<h Zl Wj qh qj jX(Xw d YK b==a ZA J ri(zy ZF)>=d Xl b;i>a ZR YL sr zd<d-b Zl YJ j:V z8.suc Xa XC>b&&XC<=d Zl}Wj qh qj eb(X a,X c,X d YK c+1==d)J le(zy Yy)<=a+1 Xl c Yc i<=d Zw Zb sl zd<c-a Zl YJ j:V z8.aV Xa XC>a&&XC<=c Zl}Wj qg cJ{X a,b,c,d ZW dc;aN dx;qh qj ok()qc YL b==c YK b-a<=d-c)J jX XH b,d Xq shift(c,d,a-b);J eb XH c,d Xq shift XH b,d-c Zd J jX XH b,d Xq eb XH c,d Xq shift(b,c,d-c-(b-a)Zd Ww ha(Zk Wd Zc b==c){dx=E Wn Z2 b Y9+E[p ZF]Z3 d Y9+E Z3 d Z2 a Y9-cT[a]-cT ZF-cT Yy;dc=Zh ZF Y1{dx=E Wn Z2 c Y9+E Z3 d Z2 b Y9+E Z3 c Z2 a Y9+E[p ZF]Z3 d Y9-cT[a]-cT ZF-cT[c]-cT Yy;dc=Zh ZF)+ZB po Yy-po[c])*(pp[c]-pp ZF)-ZB po[c]-po ZF)*(pp Yy-pp[c]YZ Ww apply(Zk Wd;zt b-a,y=c-b,z=d-c;
YV y YK x<=z){qX(gO,p+a ZI x*4);memmove(p+a ZI p+b ZI z*4);qX(p+a+z ZI gO,x*4 Y1{qX(gO,p+b X8+a ZI x*4);qX(p+a ZI gO,z*4 YZ Xf x==z){Za xc<=x zO)XY p[a+i],p[c+i]Y1{qX(gO,p+a ZI x*4);qX(gO+x,p+c X8+b ZI y*4);qX(p+a ZI gO+x,z*4);qX(p+c+z-x ZI gO,x*4 Zd XP g+=dx.g;XP e+=dx.e;XP c+=dc Zc y&&x==z Zk u=po ZF,v=pp ZF;bD(a ZI b);u=po ZF-u;v=pp ZF-v Zj ZV b Yc k<=c Zr po zx+=u;pp zx+=v;}bD(c ZI d Y1 bD(a ZI d YZ;Y aa=1;X gs zQ hD zo Yj qq ij(Y ar){Y s zF s2 Wg qk zi xg{qd h Wm j ZS E zV.g-ar*zE E zV.e ZN X t zi for zX Zb i!=j&&!b8 zV&&z3 l+1<=XE r&&XE l<=z3 r ZA YL aH zV&&(aH zd&b8 zn).any()ZH hD Wr t ZG j;s+=h(j);s2+=h(j)*h(j)zj qk;}Xe hD zd,hD zd+t,[&]ZY,Z7 ZS h(x)>h(y Zd);gs z5 t YW qk)aa Zv 50.,sqrt(ZE 0.,s2/qk-(s/qk)*(s/qk)))Zd Wk c7(X h){zG Xh 7 YM t<2)J h Zc t<5)J Zf h,12 YP t==5)J Zf h,4);J 1+aT(h Zd Wk XQ ZS 1+Ze(Xh 0x3fff)|0x4000 Zd qh qj gn(cJ&u,X ck){zk 1+aT(n),x=zy zd Zc ck<4){qj ja=Xh 1;X h=ja?ri(x)-i:i-le(x YP h<1 Zl zr 1+aT(c7(h)YP ja){u.a=i Yb Xs c=i;u.d=i+j;}qy{u.a=i-j Yb Xs c=i Yb u.d=i YW ck>=2&&j>1 YK ja)u.c=u.d Yb qy Xs a+1 Zg Xf ck<8 YK i==n Zl zr i+1+aT(c7(n-i Zt u.a=i Yb u.d=j YM ck<6 YK Xh 1)u.c=u.b Zm i+XQ)-1,j ZK;qy Xs c Zv i,j-XQ)Y1{X l=XQ),r=(Xh 1)?l:XQ YP l+r>j-i+1 Zl Xs a+l;u.c=u.d-r Zg qy{ZV gs zg YX k Zl X v=hD zg[aT(Zf k,8+aT(48)))];zr ix[v]Zc i+1==j Zl
zG XQ YP i+1<j YK Xh 1){u.a=i;Xs c=j Yb u.d Zm n,j+t-1 Y1{u.a Zv 0,i-t);Xs c=i;u.d=j-1 Zg qy{u.a=j Yb u.d=i;Xs c=(Xh 1)?Zf i-1,j+t ZK:ZE j,i-t YZ Wj ll iM zF ih zF fT zi Y he[65536];qq eP(Y qs,Y bs,qj ak YK!(bs>qs))J;Y d4=ak?2.5e8:aa*.65;Y fI=ak?4e4:aa*.038 YR h1 zi zj h1){Y f=(zp-qs)/(bs-qs YP!(f<1.)Zu Y T=d4*pow(fI/d4,f)Zj zT<4096 Zr cJ v zj iM YX gn(v,aT(ak?8:12))||!v.ok())qb zj ih;v.ha(YP!ak&&XP c+v.dc>B ZH Y e7=ak?-Y(v.dc):v.dx.g-ZE XP g,1000)*(zE v.dx.e+v.dc*bn)YM e7<0&&e7<T*he[Xh 65535]ZH v.apply()zj fT;qR(YP ak&&aj)J Zg}alignas(64)X W Yd aM Yj Y ar;qf hT{X lo zQ hi zQ k0 zQ delta zo zo ZW y0 zo Yj qq XB){Za zt 1;x<=n;x++Zk a zF b Xx z We xc<=n;i Xm i!=x Zk c=z3 o*Z8,d=Yn*z3 p YM X6 zd||z3 r<=xe Zz a;}qy YV WD zd&&z4>z3 l){X3[b ZG c-d;z+=ZE 0,d-c YZ k0 Yh a;lo zg Zv a,xe ZK;hi zg Zm a+b,z4 ZK;Xe X3,X3+b);y0 zg[a]=z;YJ t zi t<b;t Z6 y0 zg[a+t Zi=y0 zg[a+t]+X3 zC Zg ll i7 ZY,Z7 Zk a Zv lo zg,lo zv ZK,b Zm hi zg,hi zv ZK Zc a>b)J Yz 55 Zp a<b){zG(a+b)/2 YM X3[t-k0 zg]+delta zv[t+1-k0 zv]<0)a=t Yc qy b=t;}X d=aH zW||z4<=zP l?0:ZE 0,Yn*zP p-zP o*Z8);J max<ll>(d,y0 zg[a]+y0 zv[a Zi-d YZ X wk zo Yj qq ic(){ar Zv XP g,1);X u zZ,v zZ;qS qj good zo Yj YF YJ t zi t<gs zg zj t)good zg[hD zg zC]Yq YJ x zi x ze x)Xc ze y)W zW=E zW.g-lround(zE ar*E zW.e);hT::load zu Za zt 1;x<=n;x Z6 YS gs zg;j++Xk hD zg zn;
wk zW=lround(Zf aa*.47,hT::i7(x,y)*(ar*bn*.22)Zt W zW-=wk zW;}YJ it zi it<3 zj it){YF{X a zQ t We Z7=1;y ze y Xa good zW)a[t ZG W zW-v zv YM Y0(Zt u Yh a ZQ Zg Za Z7=1;y ze y Zk a zQ t zi YF Zb good zW)a[t ZG W zW-u zg YM Y0(Zt v zv=a ZQ Zg}u zD=-accumulate(v ZI v+n ZI 0)/n;v zD=-accumulate(u ZI u+n ZI 0)/n YR x zi x ze x)Xc ze y)W zW-=u zg+v zv-wk zW;}alignas(64)qW cG[8192];qh Y jitter(){uint32_t u=ed(),j=u&4095 Zc j==4095)j=4096+((u>>12)&4095);J cG zn;}Wx e4,ek,imps,aD;X ei[11]zQ f8=760,fH=97,jh=1;

qq fl(){YJ h zi h<=10 zj h)YF ei ZQ Yh h==10?n:Zf n,2+X(f8*(.22+h*.17)/x)Zd X dU=1,fU=645,aG zF eR=5;Y eS=.16,gZ=.395 ZW eQ zF eT zF eU zi qg Arm{X floor zQ qt zQ f9 zQ ok Yj}fV,g0;qf bW{X dK=7,qU=99,capacity=3;Y bO=.85,cV=.10,dI=0.,bb=.95 ZW e9,fA,jl,i8,gh;qg hP{X qk zF x[3],y[3];X b2(zr 0)qc{J j>=qk?-1:ix[x zn];}X dE(zr 0)qc{J j>=qk?0:ZE 0,-W[x zn][y zn]Zd Y hm()qc{qd v Zy zq ZS za(dE(i)-cV XO,0.,bb XO Zd;J bO*v(0 Zd qj apply(qc cJ&q,X&p Zk*a=zy;X r[7],m zF qO=Yb qd key Wm j ZS aM[Ya]ZN YT qk Ws z=ix[x Wi Zc a[z Zi==y zd Zz jl;r[m ZG z Zc qO<0)qO=z;}qy++i8;}qj aP=qO>=0&&key(qO)+dI XO<Zf 0,key(p)YP aP Zz fA;p=qO;}Wv a;Wv d;Wv a+q.d-q.b Zc q.b!=q.c)Wv a+q.d-q.c;qk We Yl m Ws z=r zd,v=key(z YP z==p||v>=-cV XO ZH zr qk Zc j==capacity&&aM[x z1]<=v ZH Zb j==capacity)--j;qy++qk Zp j&&aM[x z1]>v){x zn=x z1;y zn=y z1;--j;}x zn=a xb;y zn=a[z Zi zj e9;}J aP Zg;}qf ab XU S=Xo 23;X aR,iy XS={51,51},bt XS;Y hv XS={.30,.08};Wk code ZY ZS(S/2-x)>>23;}Wk jS(zq ZS i!=aR;}Wk ii(X&a,X&b,X&c,X&d,X m Zk r=code(m),aC=jS(r YP!bt[aC])J Yb Zb m==a)a+=r*S;Xf m==b)b+=r*S;Xf m==c)c+=r*S;qy d+=r*S;J aC;}qg hN{X*where,qC Y2 hK{hN a[512];X used zi qq db(X&x,X d){a[used ZG{&x,x};x+=d;}qq iP(X b=0){qm(used>b Wp[p,v]=a[--used];*p=v Zg qq dM(X&x YK x<-S/2 Zk r=code(x),k=jS(r);db(x,r*S);db(bt zx,-1 YZ};}qg eO{X f[3],g[3],hh;Y bx=0.,bw=0.,d6,ax;qj as;qq cX(qc Wl hP&wait,qj jJ,ZV 0){
hh=wait.qk Zj Yl 3 Zw f z5 wait.b2(i);g zd Zm 250000,wait.dE(i)Zd as=(Wl dK&2 Xq(Wl qU<0?hh||k<-1-Wl qU:k<Wl qU);bw=jJ?Wl bO:0.;d6=Wl cV XO;ax=Wl bb XO;bx=beta*ZE g zD+bw*za(g Yi-d6,0.,ax),bw*ax)+.01;}qh Y dw(Xw c,X d,X x,Z7,X z,zG 0 Zk qO XS={},s We Yl hh&&s<2 Ws h=f zd Zc h!=a&&h!=b&&h!=c&&h!=d)qO[s ZG g Yk}zr Zf x,y),k Zm z,t),l Zv j,k),m Zm ZE x,y),ZE z,t Zt X hF=za(-Zf j,k),0,250000),jJ=za(-Zf l,m),0,250000);X p Zv{jJ,Zf qO zD,hF),qO Yi});J beta*(ZE 0,qO zD-hF)+bw*za(p-d6,0.,ax)Zd X ad;Y beta,eG,dY;Y aq,qF;cJ qY,bj;X qt,aF;Ww gG(Y h,Xw c,X d,X nx YK h>aq){qF=aq;bj=qY;aF=qt;aq=h;qY.a=a;qY.b=b;qY.c=c;qY.d=d;qt=nx;}qy{qF=h;bj.a=a;bj.b=b;bj.c=c;bj.d=d;aF=nx Zg Yt qj reverse>Ww a9(Xw d Zz aD;X Wd;zt W Wn Z2 b Y9,y=W[p ZF]Z3 d Y9,z=W Z3 d Z2 a Y9;X qP Zm x,Zf y,z)),aw=-1 Zc qP<-xd S/2 Zk jN zi aw=xd ii(x,y,z,jN,qP);qP Zm x,Zf y,z)YP aw<0||qP Z5 J;}ll dc=Zh ZF YP XP c+dc>B)J;Y h=x+y+z-aM Wn]]-aM[p ZF]-aM Z3 d]]-YN+=dw XH b,b,d,x,y,z)YM h>qF)gG(h,a,b,b,d,qP==x?a:qP==y?d:a+d-b Zd Yt qj reverse>Ww e8(XV Zz aD;X Wd;zt W[p zA][p zn],y=W[p zn]Z3 i Y9;X z=W[p z1][p Wi,t=W[p Wi Z3 j Y9;X qP Zm Zf x,y),Zf z,t)),aw=-1 Zc qP Z5{aw=xd ii(x,y,z,t,qP);qP Zm Zf x,y),Zf z,t)YP aw<0||qP Z5 J;}
ll dc=ZB po zn-po YB*(pp zd-pp zA)-ZB po zd-po zA)*(pp zn-pp YB+ZB po zn-po z1)*(pp z1-pp YB-ZB po z1-po YB*(pp zn-pp z1 YP XP c+dc>B)J;Y h=x+y+z+t-aM[p zA]-aM[p Wi-aM[p z1]-aM[p zn]-YN+=dw(i-1,i,j-1,j,x,y,z,t)YM h>qF)gG(h,i-1,i,j-1,j,qP==x?i-1:qP==y?i:qP==z?j-1:j Zd Yt X bN>Wk gC(Arm&f,X0*ay,X iK){qc zt X5 ad:n-ad,qI=n-x;X Wd;X iA zQ eX zQ cH zQ in Yj X gP=n,hc=n,f9=n YU zG 1;t<=qI zj t){zk x+t,j=X5 i:X1 i;X a=X5 i:n-i,b=ad;X jD=X5 W[p ZF]Wn Y9:W Wn Z2 b Y9;X bm=X5 W Wn Z2 b Y9:W[p ZF]Wn Y9;f.ok zC=jD-(aM Wn]]/2)>=iK;in zC=bm-(aM Wn]]/2)>=iK;X qJ=X5 sl zn:sr zn,qH=X5 sr zn:sl zn;iA zC=gP Zm gP,qH);f.floor zC=hc Zm hc,qJ);X z=qJ Zj Z7:(X5 V[p zn].aV:V[p zn].suc)Zk s=(X5 ix zv:X1 ix zv)-x Zc s>0)z Zm z,s ZK;Xf bN<0)f9 Zm f9,-s Zd eX zC=z YM bN<0)f.f9 zC Zm f9,hc Zd X b3 zF iJ=qI ZI qt=qI ZI qk Wg ci zo Zj zG qI;t>=1;--t){f.qt zC=qt Zc f.ok zC)qt=t;ci zC=iJ Zc in zC)iJ=t;}f.qt zD=qt Zj zG qI Yb t>=1;--t YK eX[t Zi<t)cH[b3 ZG t+1 Zp b3&&eX[cH[b3 Zq]>=t)--b3;X qr Zm t+Zf iA zC,ay zC),b3?cH[b3 Zq-1:qI);qk+=qr-t Zc f.ok zC YK bN>0)Za YH t Yc u XT u)Xi ad,ad+t,ad+u);qy Za YH t Yc u XT u)a9<qu>(ad-u,ad-t,ad Y1 YL bN>0)Za YH ci zC;u<=qr;u=ci zY)Xi ad,ad+t,ad+u);qy Za YH ci zC;u<=qr;u=ci zY)a9<qu>(ad-u,ad-t,ad YZ J qk;}Ww fg(X0*ay Zk iK=X(-aa*(eS+fL()*(gZ-eS)Zt
++eQ ZW qC=aD;X qk=gC<1>(fV,ay,iK);qk+=gC<-1>(g0,ay,iK);X ax=n-ad YU zG 1;t<=ad zj t){Xu g0.f9 zC)Zp ax&&fV.floor[ax]<t)--ax YX ax Zu X qr Zm ay zC,ax);qk+=qr Zc g0.ok zC){Za YH 1;u XT u)Xi ad-t,ad,ad+u Y1 Za YH fV.qt zD;u<=qr;u=fV.qt zY)Xi ad-t,ad,ad+u Zd aG=(aG*15+qk)/16;eT+=aD-qC;eU+=qk;}qq scan(){qF=aq=-1e100;X0*ay=ei[aT(1000)<jh?10:aT(10)];qc zt ad;X Wd Zc aT(100)<fH){Za zk ZE 1,x);i<=Zf x ZI n)Ws l=le(p YB,r=ri(p YB Zj zr l;j<=r Ys YL j<i ZK YL ri(p zn)<i ZH e8<qu>(j,i Y6 j>i ZA YL le(p zn)>i ZH e8<qa>(i,j YZ}}Zb dU==2||(dU&&aG>=fU&&aT(100)>=eR)){fg(ay);J;}ll cz=aD;X ax=n;YJ b=x Yc b<n zj b){Xu sr ZF YP!ax Zu X qr Zm b+Zf ax,ay[b-x]),n)YM le(p[b Zi)>x ZA xa Xi x,b,b ZA YR d=b+2;d XT d YK sl Yy<b-x Zu qj bad XF;YJ j:V Z3 d]].aV Xa XC>x&&XC<=b){bad Yq qo YW bad Zu Xi x,b,d YZ ax=n;YJ b=x Yb b>0;--b){Xu sl[b Zi YP!ax Zu X beg Zv b-Zf ax,ay[x-b]),0 YP ri(p ZF)<x ZH a9<qu>(b-1,b,x)YR a=b-2;a>=beg;--a YK sr[a Zi<x-b Zu qj bad XF;YJ j:V Wn Y9.suc Xa XC>b&&XC<=x){bad Yq qo YW bad Zu a9<qu>XH b,x YZ ax=n;YJ a=x Yb a YI--a){Xu sr[a Zi)YR j:V Wn Y9.suc Xa XC>x)Xu XC-x ZK YX ax Zu X qr Zm n,x+Zf ax,ay[x-a]))YR d=x Yc d XT d YK sl Yy<x-a Zu Xi a,x,d YZ aG=(15*aG+X(aD-cz))/16 Zg;X cv=36,eC=9,dk=6 ZW eu zF et zF dC Wg bq=3,dO=100 ZW iB,iz,hp,rok;
Yt X D>qj bv(eO&f,qc cJ*aE=nullptr){qc zt Xn f.ad:n-f.ad;X Wd Yf aC=[](zq ZS Xn i:X1 i ZN qd node Zy zq ZS p[aC(i)]ZN qd ar Zy XV ZS Xn W[p Wi Z3 j Y9:W Z3 n-j Z2 n-i Y9 ZN qd rm=[](zq ZS Xn sr zd:sl[X1 i]ZN qd lm=[](zq ZS Xn sl zd:sr[X1 i]Y2 hL{X a,c,v,w;Y key ZN hL dH[10];X qk zi qd b3 Wm a,X c YK!rm(a ZA)J YM Xn le(p[c Zi)>a+1:ri(p[n-c])<n-a)J;X v=ar XH c),w=ar(c,a YP aE Zk qP Zm v,w)YM qP>=-xd S/2||xd code(qP)!=xd aR||!xd bt zD)J;qP==v?v+=xd aR*xd S:w+=xd aR*xd S Zc Zf v,w)Z5 J;dH[qk ZG{a,c,v,w,0.};J YW Zf v,w)Z5 J;Y key=v+w-ar XH a)-ar(c,c)-f.beta*Zf 0,Zf v,w))*.83+f.eG*jitter zu Zb qk==dk&&key<=dH[qk Zq.key)J;X dq=qk<dk?qk++:qk-1 Zp dq&&dH[dq Zq.key<key){dH[dq]=dH[dq Zq;--dq;}dH[dq]={a,c,v,w,key};}Zc aE Zz iB;X h[]={aE->a,aE->a+aE->d-aE->b,aE->d}Xb 3 Ys Za ZV j Yc k<3 zj k Zk a=Xn h zn:n-h zx,c=Xn h zx:n-h zn Zc(bq==3||x==a||x==c Xq c>=a+2&&c<n)b3 XH c YZ Xf x<n){YJ c=x+2;c<n zj c)b3(x,c)YR a zi a<x-1 zj a)b3 XH x Zd X ml zQ mr Yj qj fN XF YR u zi u<qk zj u Zz et Yf[a,c,v,w,ignore]=dH zY;X ez=c-a,hx=a,hi=c YR d=c Yc d<=Zf n,c+cv)zj d YK lm(d)<ez Zu qj bad XF Zc d>c ZA Za Z7:(Xn V[node(d)].aV:V[node(d)].suc)){zG aC(ix zv YP t>a&&t<=c){bad Yq qo Zg Zb bad Zu hi=d YW hi==c ZH ml[c]=mr[c]=n YU zk c Yb i>a ZR{ml zd Zm ml[i Zi,lm(i+1 Zt mr zd Zm mr[i Zi,rm(i ZA Zd X dG=n;X ox=Xn po[c]-po[a]:po[n-a]-po[n-c];X px=Xn pp[c]-pp[a]:pp[n-a]-pp[n-c];
YJ b=a Yc b<=Zf c-1,a+cv)zj b){dG Zm dG,rm(b)YP!dG Zu Za Z7:(Xn V[node(b)].suc:V[node(b)].aV)){zG aC(ix zv YP t<=c)hx Zv hx,t Y6 hx>b ZH X qr Zm{hi,b+dG,b+ez+mr ZF})YR d Zv c ZI b+ez-ml ZF);d XT d YK b==a+1&&d==c ZA xa++dC;hp+=aE!=nullptr;X oy=Xn po Yy-po ZF:po[n-b]-po[n-d];X py=Xn pp Yy-pp ZF:pp[n-b]-pp[n-d]ZW dc=D*(ZB px)*oy-ZB ox)*py YP XP c+dc>B ZH X m=ar(b,d),t=ar(d,b);X qP Zm Zf v,w),Zf m,t)YP qP<-xd S/2 ZH Y z=v+w+m+t-ar XH a)-ar(b,b)-ar(c,c)-ar(d,d)-f.dY*dc-f.beta*ZE-250000,Zf qP,0))+f.eG*jitter zu Zb aE Zz rok;z-=xd hv zD XO YW f.as&&z>f.aq-f.bx)z+=Xn f.dw XH b,c,d,v,w,m,t):f.dw(n-d,n-c,n-b,n-a,v,w,m,t YP z>f.aq){f.bj=f.qY;f.aF=f.qt;f.qF=f.aq;f.aq=z;fN Yq Zb D>0){WB a=a;WB b=b;WB c=c;WB d=d;}qy{WB a=n-d;WB b=n-c;WB c=n-b;WB d=n-a;}X where=qP==v?a:qP==w?a+d-b:qP==m?d:a+d-c;f.qt=Xn where:n-where Zg}}Zb aE&&fN)++iz;J fN;}qf b4{Y out zQ in zQ err Xx gl zF eE zi qg i1{X x,y,w;Y ql ZN i1 fs[128];X qk zF h8=2100,qI Wg fz Yd jT=1;Y gj=.039,bf=.1,dE=.25,gL=.03;qq init(){for xh qX(fz zd,W zd,qM W zd Zd qq sample(X k,Y ql ZP zy zx,y=zy Xj;fs[qk ZG{x,y,fz zW,ql};}qq cP(qj eH){Y bk=fs[qk Zq.ql Xl qk Yb i>=0 ZR{qd[x,y,w,ql]=fs zd Zc i+1<qk||!eH){Y jY=(bk-ql)*ar;Y c9=(-w+out zg+in zv YP c9>bf XO){Y e=za(jY-c9,-aa,aa)zj gl;err+=abs(e);out Yh za((1.-gj*gL)*out zg+gj*e,-dE XO,dE XO);in zv=za((1.-gj*gL)*in zv+gj*e,-dE XO,dE XO YZ bk Zv bk,ql Zd qk zi}qq sync(YK ek-qI<h8)J zj eE;qI=ek;
X x zQ y zo zh xh x z5 X(out YB,y z5 X(in YB;for xh Za zK ze j)W zV=fz zV-x zd-y zn;X Wd zh xh aM[p Wi=W[p Wi Z3 i Y9 Zg qf ds XU gU=4096,hQ=gU*4,gW=8192;qE U=uint64_t;qg bI{U a[8]ZT qq set(zq){a[i>>6]|=U(1)<<(i&63 Zd qq g9(zq){a[i>>6]&=~(U(1)<<(i&63)Zd qj cj(zq)qc{J(a[i>>6]>>(i&63))&1;}qj aQ(qc bI&b)qc{U v We zK<8 Ys v|=Ya&b.Ya;J v!=0 Zg;qg aW{bI ap,aO;U aV[16],qQ;X d,bm,gY;qj dy Y2 eM{ll dc;Y val;qW qD;X qO,ia,k,qt ZN aW GA[gU],GB[gU];eM cn[hQ],aI[gU];X cF zo[gU],aC[gW],bg,a3;bI be zQ qK zQ jc zQ b9 Yj X ct Yd cnt Yj U bU zQ op zQ table[64][256];Y w Yd hY zQ cU,g4,cR=-1.25,fj=-.22,gamma=-.11,iw=-.016;qj eb;X br=7,fD zi Y aJ zF f6=89;Y used=0.,jp=.862;X cy=640,cp=120,ay=12,fy=1;Wk rk ZY ZS eb&&x?X1 x:x;}ll hw zF hd zF iC zF gq zF ev zF hz zi Y aL,bl;ao aS;X hA zQ gJ zQ iv zQ gm Yj qj dn XF;Y cs=.285,shift=0.,g2 Yj qq aF(){shift=0.;for zS{zt aS ZD rk(t)],k=rk(ix zg);hA zC=k;gJ zx=t;iv zx=hA[t Zq;gm[hA[t Zq]=k;}gm[hA[n]]zN xh{Y v Zv cU,w Wr gm Wi);g2 z5 v;shift+=cs*(v-hY zd YZ qh Y dD(X k,qc bI&r ZP gm zx;Y a=k==n||r ZX k ZA?hY zx:cU;Y b=!x||r ZX x)?g2 zx:cU;J a+cs*(b-a Zd Wk gA(qc aW&z,X t,X k ZS z.gY+z Wo ZX hA zC)-(gJ zx<=t Zd qq cX(Zk Wd;aW&bE=GA zD;bE=ZT bE.dy Yq bE.bm zi aI zD={0,0.,0.f,0,0,0,-1};a3=1;Y q=zE ZE XP g,1);g4 Zv XP g,1)*bn;cU=0.;U x=1399123439 zh xh{qK z5 ZT jc z5 ZT be z5 ZT b9 z5 ZT cnt zd zi YH p[rk(i)];
op z5 eb?(U(V zY.o)<<32)+V zY.p:(U(V zY.p)<<32)+V zY.o;x^=x<<13;x^=x>>7;x^=x<<17;bU z5 x Zj zK ze j Zk v=p[rk(j)];X r=eb?E[v]zY.e:E zY[v].e;w zV=(eb?W[v]zY:W zY[v])+lround(zE ar*r)-q*r YM w zV>=aa*cR||j==i ZA b9 zd Zn j Zd hY z5 w Wr i==n?0:i Zi;cU+=hY Yk}cU=cU/(n ZA+fj XO;aF()Xy{YH p[rk(i)];qc eN&h=V zY;jc[eb?X1 h.l:h.r]Zn i);qK[ZE eb?X1 h.r:h.l,i-cp)]Zn i);ZL bp=eb?h.suc:h.aV YM bp z9)bE.aO Zn i)YR v:bp){zr rk(ix[v]YP!Y8 i Zg bE Wo Zn i);bE.qQ^=bU Yk}aI zD.val=shift-dD(0,bE Wo)Zj zG 2;t ze t)YJ q zi q<8 zj q)qK zC ZD q]|=qK[t Zq ZD q];U bi zN zX YL!(j&31))bE.aV[j/32]=bi;bi+=op zn;}Za YO 0 YZ qh U qC(qc aW&g,X k){zk k>>5,b=i*4;qz r=qz(g Wo ZD k>>6]>>(i%2*32))&((1u<<(k&31))ZK;J g.aV zd+table ZF[r Wq Zi[(r>>8)Wq+2][(r>>16)Wq+3][r>>24];}qf gV{Y cs=.41,ax=1.25;qW bk zo Yj qq init(){Wt zy[rk(i)],r=eb?X1 xe:z4 ZW af We zG n;t>=i;--t YK t<r&&!be[t Zi ZX i)){af+=ZB X(op YB)*X(op[t Zi>>32)-ZB X(op zd>>32))*X(op[t Zi);af Zv af,0LL Y1 af zi bk zC z5 qW(cs*Zf ax XO,g4*af)YZ}qh Y fG(qc aW&g,X t,X qN YK qN>t)J 0.;Y q=0. Xl qN>>6;i<=(t>>6)Zw U aB=g Wo zM Zc i==t>>6)aB&=~U(0)>>(63-(t&63))Zp aB){q+=bk zC[64*i+qv(aB)];aB&=aB-1 Zg J q Zg qh qW iN(YK bg<=cy)J-1e30f;qG(cn,cn+cy,cn+bg,[](qc eM&a,qc eM&b ZS a.qD>b.qD;});bg=cy;
J cn[cy].qD;}qj optimize(Zs Y a4=ag;cX zu gV::init zu aW*as=GA,*qt=GB;for zS YL Xz bg zi qW dp=-1e30f YR g zi g<a3 zj g YK!(g&255 Xq Xz aW&z=as[g]zj iC;X f zF al We Yl 8 Zw U aB=z Wo zM YX f&&aB)f=i Xp aB);U d=aB&jc zC zM Zc d YK al||(d&(d ZK)){al=Yb qo;}al=i Xp d YZ Zb al<0 ZH Zb t-f>cp YK al&&al!=f ZH al=f;}Y je=gV::fG(z,t,f);X d=z.d+z Wo ZX t)Yf dw Wm k Zz hw;X nd=d-(k<=t),bd=gA(z,t,k YP Zf nd,bd)>ay)J;U a=qC(z,k)ZW e7=Y4;Y val=-1e100;X jz=Yb YJ h=z.bm;h YI h=aI ZQ.qt Zz hd;Y r=aI ZQ.val+w[aI ZQ.k]zx Zc r>val)val=r,jz=h;}val-=g4*e7 Zc z Wo ZX k ZK)val+=(1.-cs)*(cU-hY[Xg);X b=iv zx Zc z Wo ZX b))val+=cs*(cU-g2 ZF YP t==n)val+=w zx zD-dD(k,z Wo);Y jW=dn?nd+cs*(bd-nd):Y(Zf nd,bd Zt qW a7=val+je-(k<=t?gV::bk zC zx:0.f)+aa*jW*(gamma+iw*jW)YM fy&&((k==t&&z.dy)||(k==hA zC&&!z.gY)))a7=1e30f Zc a7<dp)J;cn[bg ZG{aI[jz].dc+e7,val,a7,jz,g,k,nd}Zc bg==hQ)dp=iN zu}Zc al YK z.aO ZX al Xq qK zC ZX al))dw(al Y1{YT 8 Zw U aB=z.aO zM&qK zC zM YX aB)qb Zc cR>-9.){U i6 zi YJ h=z.bm;h YI h=aI ZQ.qt)i6|=b9[aI ZQ.k]zM Zc i==f/64)i6|=U(1)<<(f&63);aB&=i6;}qm(aB Zk k=i Xp aB);aB&=aB Yb dw(k YZ}}YV bg Zl iN zu gq+=bg YM t==n Zu zb(aC,0,qM aC);a3 We X h zi h<bg zj h Wp u=cn ZQ;ZV u.k;cF zC ZQ=(u.qO<<9)+k;qc aW&z=as[u.ia];bI r=z Wo;r.g9(k);U qQ=z.qQ^bU zx;X dq=qQ&(gW ZK Zp aC[dq]Wp&a4=qt[aC[dq]Zq YM a4.qQ==qQ&&!memcmp(&a4 Wo,&r,qM r)Zu dq=(dq ZA&(gW-1 Zd YV aC[dq]){
aW&y=qt[a3];aC[dq]=++a3;y=z;y.qQ=qQ;y Wo=r;y.gY=gA(z,t,k);y.d=u.qt;y.bm=Yb y.dy=!y.d;y.aO.g9(k)Zj Yl cnt zx Ws v=ct zx zd YX r.aQ(be[v]))y.aO Zn v Zd Za zk(k>>5)Yc i<=n/32 zO)y.aV zd-=op zx;}aW&y=qt[aC[dq]Zq;u.qt=y.bm;y.bm=h;u.val-=dD(k,r);aI ZQ=u;}XY as,qt Zd++ev;aL=-1e90;X at=Yb YT bg zO Xa cn zd.val>aL&&XP c+cn zd.dc<=B)aL=cn zd.val,at=i Zc at<0 Zl ao cI=qn;cI ZD rk(n)]=zy[rk(cn[at].k)]YU zk n-1,h=cn[at].qO;i;--i Zk z=cF zd ZQ;cI ZD rk(i)]=zy[rk(z&511)];h=z>>9;}cI.qV zu Zb cI Yg>ag+1e-14 Zz hz;af=cI;ag=cI.ql zu bl Wf(Q+100000*(n ZK Zd Wj qj cq XF;qq fW(Y ae YK!cq&&ae>=.25){aS=af;cq=qu Zg qq final(Zs Y qx=zp YM qx+.004>=qr)J;XA aJ=0. YX cq)aS=qn Xy{zt zy Yk aJ+=Zf i-le(x),120)+Zf ri(x)-i,120 Zd aJ*=.5/n Zc aJ>f6)J;Y bs=qx+(qr-qx)*(aJ>53?.55:.92);Y hb=sqrt(480./n)*za(sqrt((bs-qx)/.49),.25,1.1);X qT=za(X(cy*hb),64,1800),dJ zi Y eB=0. Zj Yl br Zw Y a=zp,qJ=bs-a YM qJ<.004||dJ>=3 Zu eb=(i+fD)&1;XA dn=i>=3;cy=qT Zc i>=2){cy=za(X(qT*(.72+fL()*.93)),64,2048);cp=43+aT(137);cR=-.95-.55*fL zu gamma=-.038-.14*fL zu fj=-.095-.215*fL zu iw=-.004-.018*fL zu}Zb eB>0 YK qJ<eB*74 Zu cy Zm cy,X(Zf 3000.,qJ*.82/eB))Zd Y db=ag YX optimize(bs)Zu Y ej=(zp-a)/cy;eB=eB?.4*eB+.6*ej:ej Zc ag>db+1e-14)dJ zi qy++dJ;}used+=zp-qx Zg qf hV{Y ql zQ hB;Y h2(X t ZS za(.83*ql zC,-.65 XO,.65 XO Zd qq jt(X t,Y qt){Y y Zv 0.,qt)-ZE 0,-W[zy zC][zy[t Y9);
Y a=za(y,-2. XO,2. XO);hB+=.0017*(a-hB);ql zC+=.116*(a-hB-ql zC YZ qf au{X dK=1,f7=5;Y dI=.09,h9=.35,gu=.14,hr=.69 ZW gb,gi,fN,ey;qg fQ{cJ a5,other;X bo,qT,qk;Y aw,gY;qj ba;qq reverse(xd hK&dA){dA.iP(qT);X a=a5.a,b=a5.b,c=a5.c,d=a5.d;cJ m{a,a+d-c,a+d-b,d,0,{}};m.ha zu m.apply()Zj zq:{a,b,c,d})Ye Y9;--b4::qk Zg;}X ex=7;Y ib=.275,jk=.067,iR=.94;Y jj=.47,jF=.59,eF=.024,i8=.32;Y f1=1.,jw=.50,iQ=1.012,es=2.3,ej=.8;X jb=9,h6=43,f2=40,gt=3;qf eI XU K=4;X aK zQ bf zQ az,hE zQ target Yd bL Yj X q,cB[K]zQ qp[K];qj cL(zq){Za Y3 YV aK zn){aK zn=i;Wj}Za Y3 bf zn=az Zc cL(aK zn)){aK zn=i;Wj}zl}qj gy(qj){xg{aK z5 hE z5 bL zd We zr i Yc j ze j ZP zy zd,y=zy zn Zc aH zW||z4<=zP l)target Wr bL zd ZG j Zg Za zk n;i;--i Zz az;cL(i Zd q zN zL Zb aK YB hE[aK Wi=i;qy++q YM q>K||q<2 Zl q zN zL YV aK YB{qp[q]YY zr i;j;j=hE zn)cB[q][++qp[q]]=zy zn zj q;}Wj}qf hS{qE fP=qz char;qw Y fq=-1e90;qw X ax=80000000;X d[4],x WE ch zQ r zQ O WE P WE lo WE hi[4]Yj X gz[4]WE qs WE cP WE beg zQ L zQ H Yj X jU Yd b3 Yd az Yd fB zQ qJ[4]WE qH[4][4]Yj qg jO{X r zF m zF c zi unique_ptr<Y[]>eZ;unique_ptr<X[]>er;unique_ptr<fP[]>trace;qq reserve(Xw t YK r<a)eZ.qL(),eZ.qL(new Y[r=a]YP m<b)er.qL(),er.qL(new X[m=b])YM c<t)trace.qL(),trace.qL(new fP[c=t]YZ dV;Y a Yd b Yd z Yd w Yd co;X hH,av,gk,used;qh Y dF(zq,X k,Z7){
J co*(ZB O Wr d Wi-O zd zx)*zP p-ZB P Wr d Wi-P zd zx)*zP o Zd qq eg(X ea Zk id[]={0,1,2,3};YT eI::q zO)YS i Ys Zb eI::qp[id Wi>eI::qp[id zn])XY id zd,id zn);YT 4 Zw d z5 i<eI::q?eI::qp[id Wi:0 Zj YH 1;u<=d zd zj u Xk x XX=eI::cB[id Wi zY;ch zv=i;r zv=u;O XX=O Wr u Zq+zP o;P XX=P Wr u Zq+zP p Zg YT 4 Zw Za YH 1;u<=d zd zj u Xk x XX;lo XX Zv zP l,lo Wr u Zq ZA;YS 4 Ys gz zV zY=gz zV[u Zq YR p:zP aV)gz Wr ch[p]]zY Zv gz Wr ch[p]]zY,r[p]Zd hi Wr d Wi=n Zj YH d Yk u;--u)hi Wr u Zq Zm V[x XX].r,hi XX)Yb}X m zN zL{Z7=zy Yk fB zv=i Zc ch zv)beg[++m]=i;}beg[m Zi=n+1 Zj Xd 4 zU Zk k We X u zi u<=d zn zj u YK u>ea)lo zn zY Zv lo zn zY,fB[x zn[u-ea]]YP u+ea<d zn)hi zn zY Zm hi zn zY,fB[x zn[u+ea Y9 ZK Zp k<d zD&&gz zD zn Xj<=u)++k;qs zn zY=gz zn zD zY;cP zn zY=k Zg Za xc<4 zO)Za Xd 4 Ys Zb i!=j Zk a zF b We X u zi u<=d zd zj u){qm(a<=d zn&&(hi zn[a]<lo XX||a<gz zV zY))++a Zp b<d zn&&lo zn[b Zi<=hi XX&&gz zn Wr b Zi<=u)++b;qJ zV zY=a;qH zV zY=b Zg X l zF h We zJ<=m Zw qm(h<d zD&&lo zD[h Zi-h-1<=i)++h Zp l<d zD&&hi zD[l]-l<i)++l;L zd Zv l,beg[ZE 0,i-ea)]-i);H zd Zm h,beg[Zf m,i+ea)Zi-1-i Zd Y g Zv 1,XP g);co=g*bn Yf ak Wm u,X v ZS E zY[v].g-zE g*E zY[v].e ZN YJ v=1;v ze v){Y qT=ak(x[ch[v]][r[v]Zq,v)YR u zi u ze u)w zY[v]=ak(u,v)-qT;}YJ u zi u ze u)Za zT<=d zD Zr a zY zx=w[x zD zx]zY;b zY zx=w zY[x zD zx];z zY zx=dF(0,k,u YZ
qE D2[[WA Y;qE I2[[WA Wx;qh D2 XB qc Y*p){D2 v;qX(&v,p,16);J v;}qh I2 gg(qc ll*p){I2 v;qX(&v,p,16);J v;}Ww store(qq*p,ZL v){qX(p,&v,16 Zd qh D2 mx(D2 x,D2 y ZS x>y?x:y;}Y bh(X ea,ao&out,Zs av=gk=used=hH zi YV eI::gy(qa)||eI::q>4){hH=2;J fq;}eg(ea);X K=d zD ZI A=d Yi ZI B=d XS ZI C=d[3]ZI sz=B*C*K;dV.reserve(4*sz,A*B*C,Zf ax,A*sz Zt Y*eZ=dV.eZ.get zu X*er=dV.er.get zu fP*trace=dV.trace.get zu zb(az,-1,qM az);X v[4]={},dj[]={0,0,C,1}YR&u=v Yi;u<A zj u)YJ v2=qJ Yi XS zY;v2<=qH Yi XS zY zj v2){v XS=v2;YJ v3 Zv qJ Yi[3]zY,qJ XS[3][v2]),e Zm qH Yi[3]zY,qH XS[3][v2]);v3<=e zj v3 YK!(gk++&1023 Xq z6){hH=1;J fq;}v[3]=v3;X h=u+v2+v3;X l=L ZQ,p=H ZQ,id=v2*C+v3 YU xc<4 Zw zr v Yk l Zv l,ZE qs zV,lo zV-h Zt p Zm p,Zf cP zV,hi zV-h)Y6 l>p)qb Zc av+p-l+1>ax){hH=3;J fq;}er[u*B*C+id]=av-l;fP*ip=trace+av;av+=p-l+1 ZW hG Yj zb(hG+l,0,(p-l ZA*qM(ll Zt Y*gB=eZ+id*K;X qI[]={0,x Yi zY,x XS[v2],x[3][v3]}Zj xc<4 Zw Y*bX=gB+i*sz YX v YB{XD p ZI fq YP!h)bX zD zi xa}zr v2-(i==2),k=v3-(i==3)YM az zn zx!=u-(i==1)){XD p ZI fq);xa}X ll Zv l,jU zn zx),rr Zm p,b3 zn zx)YM ll>rr){XD p ZI fq);xa}XD ll,fq);Yp bX+rr ZI bX+p ZI fq);Z7=qI Yk Y f zi YJ c=1;c<i zj c)f+=dF(c,v[c],y);Y d1=i==1?0:w[qI Yi]zv,d2=i==2?0:w[qI XS]zv,d3=i==3?0:w[qI[3]]zv;Y*bT=gB-dj zd*K;X k0=ll Zj;k0<rr;k0+=2 Zk k=k0;
D2 e0=XB bT+k)+XB a zv+k),e1=XB bT+sz+k)+d1,e2=XB bT+2*sz+k)+d2,e3=XB bT+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bX+k,e+XB z zv+k)+f);store(hG+k,gg(hG+k)|(t<<(i*2))Zd Za ZV k0;k<=rr Zr Y e0=bT zx+a zv zx,e1=bT[sz+k]+d1,e2=bT[2*sz+k]+d2,e3=bT[3*sz+k]+d3;XM zG((p1>p0)Ym Zt bX zx Zv p0,p1)+z zv zx+f;hG zx|=t<<(i*2 YZ gB[l]=h?fq:0.;ip zD=hG[l]Zj ZV l Yc k<=p Zr Y e0=gB[Xg,e1=gB[sz+Xg+b[qI Yi]zx,e2=gB[2*sz+Xg+b[qI XS]zx,e3=gB[3*sz+Xg+b[qI[3]]zx;XM ip[k-l]=hG zx|((p1>p0)Ym Zt gB zx Zv p0,p1 Zd++used;az[v2][v3]=u;jU[v2][v3]=l;b3[v2][v3]=p Zg Y af=fq;X h=Yb YT 4 zO Xa eZ[(i ZA*sz Zq>af)af=eZ[(i ZA*sz Zq,h=i Zc h<0){hH=4;J fq;}YT 4 zO)v z5 d Yk out=qn Zj zG n;t;--t Zk where=er[(v Yi*B+v XS)*C+v[3]]+v zD;
#line 473 "short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
Y g Zv 1,XP g),hl=Z0 g-XP g-co*(Z0 c-XP c)-g*zE(Z0 e-XP e);J hl Zg qf hS{X cp=8,dL,hz,all;Y iG,ef;qj iF(Zk cH[4],c zN zL{zt af zM,j We;j<c zU Zk z=cH zn Zc aH xb zg||V xb.r<=xe Zu}Zb j==c YK c==4 Zl cH[c ZG x Zg Wj qq ee(Zs Y qs=zp Zc qs+.01>=qr||!iF())J;qn=af YM!eI::gy(qa))J;X av=1 Zj Yl eI::q zO)av*=eI::qp zd Yc X ea=av<(qr-qs)*25.e6?n:Zf n,cp);X dJ We Yl 20&&dJ<2&&zp+.005<qr Zw ao out;Y bl=bh(ea,out,qr-.003 YP hH)qo zj dL;all+=ea==n YM bl>1.e-8&&Z0 c<=B&&Z0 ql()>ag Yv){Y a4=ag;qn=out;qR()zj hz;dJ zi ef Wf(Q+100000.*(n ZK Y1 YL ea==n Zu ea Zm n,ea*2)zj dJ Zg iG=zp-qs Zg qf bQ{qE Bits=Z1;Y ql(ll c,X g,X r ZS(YE((Y)ZE 1,g)))-c*bn-zE r;}qj fM(ao&p){Bits used;Wt p zM Zc x<1||x>n||used zg||YC||(X6&~used).any()Zl used Zn x Zd J p.c<=B Zg qf b5 XU M=10,T=Xo M;qg i2{X a,b,o,p,qs,l,r Y2 bV{ll c;X g,r,cz Y2 hW{X cz,v Y2 hM{X m zF L[M],R[M],be[M],dm[M];i2 q[M];aN bl[M][M]ZW a2,em[M][M];X dh,di,jf[M Zi ZW O[T],P[T],cg[T],hX;X bY[M],qB[M Zi ZN X hq,ce,f5,iL,cO,fN,h4;Y aw,de;qj iD(hM&d,z7,Xt aU,X qU){X0 m=d.m=aU zz Zc m<2||m>M Zl X a6 zQ qD zQ fx zZ,d9 zZ;Yp a6,a6+N,ZK;YT m Zw zG aU zd Zc t<1||t+qU-1>n||(i&&aU zA+qU>t)Zl zt a.a zC,y=ZC t+qU Zq;a6 Yh a6 zv=i;d.q z5{x,y,Yn+(qU>1?zP o:0),Z8+(qU>1?zP p:0),t,ZE xe,zP l-qU ZA,Zf z4,zP r-qU ZA};d.dm z5 i&&aU zA+qU==t;}for zX{X z=a.Ya;qD xb=j;qj fixed=a6 xb<0;
fx zn=fx z1+(fixed?V xb.o:0);d9 zn=d9 z1+(fixed?V xb.p:0 Zd d.a2=a.c;d.dh=a.g;d.di=a.e;d.hX zi YJ x zi x<m zj x Wp&u=d.q zg;X l=u.l,r=u.r,j3 zi YJ z=1;z ze z Xa a6 xb<0 YK b8[u.a]xb||b8[u.b]xb)l Zv l,qD xb ZA YM aH[u.a]xb||aH[u.b]xb)r Zm r,qD xb-qU Y1 Zb a6 xb!=x&&(b8[u.a]xb||b8[u.b]xb))j3|=Xo a6 xb;d.be Yh j3;d.L Yh l;d.R Yh r;d.hX+=u.p YU zT<m Zr qc zG aU zx;d.em zx Yh ZB fx[t Zq)*u.p+ZB d9[n]-d9[t+qU Zq)*u.o;Z9={0,0}YM!d.dm zx)Z9=Z9+E[ZC t Zq][u.a]YM k+1==m||!d.dm Xj)Z9=Z9+E[u.b][ZC t+qU]]YM l<=t&&t<=r)d.bY zx|=Xo x;}d.a2-=d.em zg zg;d.dh-=d.bl zg zg.g;d.di-=d.bl zg zg.e YM d.dm zg Wp e=E[d.q[x Zq.b][u.a];d.dh-=e.g;d.di-=e.e;}Xc<x zj y)d.a2-=ZB d.q zv.o)*u.p;}d.O zD=d.P zD=d.cg zD zi X0 gS=(Xo m)Yb YJ qB=1;qB<=gS zj qB ZP Ze(qz)qB),k=qB^(Xo x)Yf&u=d.q zg;d.O[qB]=d.O zx+u.o;d.P[qB]=d.P zx+u.p;d.cg[qB]=d.cg zx;YJ v=k;v;v&=v ZK{ZL y=d.q[Ze(qz)v)];d.cg[qB]+=Zf ZB u.o)*y.p,ZB y.o)*u.p YZ J d.a2>=0&&d.dh>=0&&d.di YI}qj cD(qc bV&a,qc bV&b ZS a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}qj dw(Yx bV>&v,bV a,X ax){Za ZL b:v Xa cD(b,a)Zz cO;zl}size_t n We ZL b:v)YV cD XH b))v[n ZG b;v.resize(n)YM ax>0&&n>=size_t(ax)Wp key=[](qc bV&q)->Y{J.000015*q.g-zE q.r-q.c*bn ZN qd it=min_element(v zB v zI,[&](qd x,qd y ZS key(x)<key(y Zd)YM key(*it)>=key(a)Zz h4;zl}*it=v.back zu v.pop_back()zj h4;}Wj
qj bh(ao&out,z7,Xt aU,Y qr,X ax,X qU=2){qc Y qs=zp Zc qr-qs<.003 Zl hM d{}YX iD(d,a,aU,qU))J qa zj hq;X0 m=d.m,gS=(Xo m)Yb Yx Yx bV>>h((Xo m)*m);Yx hW>aY{{0,-1}};aY.reserve(4096);Y qT=a Yg,af=qT;X bJ zi bV cM ZT qd push Wm qB,X x,bV q YK qB==gS){Y aX=bQ::ql(q.c,q.g,q.r YP aX<=af Yv)J;af=aX;bJ=aY.qp zu aY ZM{q.cz,x});cM=q;}qy{qd&h5=h[qB*m+x]YX dw(h5,q,ax))J;aY ZM{q.cz,x});q.cz=X(aY zz)Yb h5 ZM q YZ ZW da[M][M Zi=ZT YS m Ys{da zn[m]=Yz 55 Zj ZV m Yb k YI--k)da zn zx=(d.bY zx&(Xo j))?Zf d.em zx zn,da zn Xj):da zn Xj;}qd ff Wm qB,X k,Z7,X x,X rem,bV v Wp e=Z9 Zc k&&d.dm zx)e=e+E[d.q zv.b][d.q zg.a];v.c+=d.em zx zg+d.O[qB]*d.q zg.p;v.g+=e.g;v.r+=e.e ZW lower=d.cg[rem]+(d.O[qB]+d.q zg.o)*d.P[rem];YJ d0=rem;d0;d0&=d0 ZK{lower+=da[Ze(qz)d0)]Xj Zc v.c+lower>B)J YW v.c+lower<=B Zz iL;push(gS^rem,x,v YZ;YJ x zi x<m zj x Xa(d.bY zD&(Xo x)Xq!d.be zg)ff(0,0,0,x,gS^(Xo x),{d.a2,d.dh,d.di,0});qj fO Yq YJ qB=1;qB<gS zj qB YK z6||aY zz>195000){fO XF;qo;}X qJ=d.bY[Zo(qz)qB)]&~qB,k=Zo(qz)qB YP!qJ ZH++f5 YU zk qJ;i;i&=i ZK{zt Ze(qz)i YP d.be zg&~qB ZH X0 rem=gS^(qB|(Xo x Zt YJ b=qB;b;b&=b-1 Xk Ze(qz)b)YU qd v:h[qB*m+y])ff(qB,k,y,x,rem,v YZ}ce+=fO;aw+=zp-qs YM!bJ Zl out=a YU zk m Yb i>=0 ZR YL!bJ Zl qc qd z=aY[bJ];qc qd q=d.q[z.v];out ZD aU Wi=q.a Zc qU>1)out ZD aU zd Zi=q.b;bJ=z.cz;}
Z0 qV(YP bJ||Z0 c!=cM.c||Z0 g!=cM.g||Z0 e!=cM.r||!bQ::fM(out)Zl++fN;de Zv de,af-qT);Wj}qf ep XU gX=11;qg hJ{X to;qW am Y2 gT{X n;X a[9];Y v Y2 dS{xf at;Y am ZN X h3,eD,fe,g8,ga,fK,fS;Y aw,de;Y ql(Y G,ll dF,qc aN&e ZS e.g-G*(bn*dF+zE e.e Zd Yx dS>g3(z7,X cf,Y bs){qc Y G Zv 1,a.g),ji=cf==0?.88:cf==1?.23:1.41;X P zZ,O zZ YU ZV 1;k ze k ZP a.a zx;P zx=P[Xg+Z8;O zx=O[Xg+Yn;}Yx pair<qW,X>>qZ;array<Yx hJ>,N>dT Yf bv Zy XV){qc zt a zM,y=a.Ya ZW o=O z1,p=P[n]-P zn YM i<j)o-=Yn;qy p-=Z8 ZW cK=ZB O zA)*Z8+ZB P[n]-P YB*Yn;J o*Z8+p*Yn-cK ZN xg YL!(i&7 Xq zp>=bs Zu qc zt a zM;qc qd a4=WF zg+E zg[ZC i Y9;Yx hJ>v YU zr xe;j<=z4 Ys Zb abs(i-j)>1){X0 l=a.a z1,r=ZC j Zi,y=a.Ya;qc qj a0=l&&WD[l],b0=r&&X6[r]YM(a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)ZH qc qd e=E[l]zg+E zg[r]-a4;Y am=ql(G,bv(i,j),e)+(1-ji)*G*bn*bv(i,j)-14500.*(a0+b0);am+=cf==1?45.*Zf 70,abs(i-j)):20.*Zf 25,abs(i-j Zt Zb am>-45000.)v ZM{j,qW(am)}Zd qd eW=[](qd a,qd b ZS a.am>b.am ZN Zb v zz>gX){qG(v zB v Wa gX,v zI,eW);v.resize(gX Zd YV v z9){Xe v zB v zI,eW);qZ Yr-v zD.am,i);dT z5 qY(v YZ X fi Zm 27,X(qZ zz)YP X(qZ zz)>fi)qG(qZ zB qZ Wa fi,qZ zI);qZ.resize(fi);Xe qZ zB qZ zI);Yx dS>out,a4 Yf dw Zy qc gT&b,Y aX){xf at(b.a,b.a+b.n);Xe at zB at zI);aX+=480.*b.n YU qd&u:a4 Xa u.at==at){u.am Zv u.am,aX);J;}a4 ZM{qY(at),aX}Zd Yf cmp=[](qd a,qd b ZS a.v>b.v ZN
Za qd[_,u]:qZ Xa zp<bs){Yx gT>aR{{1,{u},0.}},qt;qW jx=-95000.f;YJ d=1;d<=7&&!aR z9&&zp<bs zj d){qt Wb zu Za ZL b:aR)Za qd[j,am]:dT[b ZD d Zq]YK j==u&&d>=3 Zz g8;dw(b,b.v+am);xa}Zb d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+am<jx ZH gT v=b;v ZD d]=j;v.n=d Yc v.v+=am;qt ZM v)zj fe YW qt zz>11){qG(qt zB qt Wa 11,qt zI,cmp);qt.resize(11 Zd aR.XY qt YZ qd qD=[](ZL a,ZL b ZS a.am>b.am ZN Xe a4 zB a4 zI,qD);X0 b3 zs<X>(17,a4 zz);ga+=a4.qp zu YT b3 Zw Zb zp>=bs Zu Zb i<8)out ZM a4 YB YU zr i Yc j<b3 Ys{xf v;set_union(a4 zd.at zB a4 zd.at zI,a4 zn.at zB a4 zn.at zI,back_inserter(v Zt Zb v zz<5||v zz>b5::M||v==a4 zd.at||v==a4 zn.at ZH qj dup XF Zj ZL z:out Xa z.at==v){dup Yq qo;}YV dup)out ZM{qY(v),.56*(a4 zd.am+a4 zn.am)+2500.})YM out zz>=27 Zu}Zb out zz>=27 Zu}Xe out zB out zI,qD);J out;}qj ee(ao&out,z7,X cf,Zs qc Y qs=zp Zc n<31||qr-qs<.025 Zl++h3 Yf a3=g3 XH cf,Zf qr-.010,qs+.047)YP a3 z9)J qa zj eD;ao af=a;qj good XF;X k YY qd&[v,r]:a3 YK zp+.004>=qr||k>=10)qo zj k zj fK;ao p Zc b5::bh(p,a,v,Zf qr,zp+.018),19,1 Xq p Yg>af Yg Yv){af=p;good=qu zj fS Zg aw+=zp-qs YM!good Zl out=af;de Zv de,af Yg-a.ql(Zt Wj}qf b6 XU iS=6;qg cw{zk 0,j zF k zF e5 zF e6 Xx ak zi aN g ZT Y qD=-1e90 Y2 iY{cw a[iS];X n zi};X iu,ce,gv,gM,dN,ft,de,gE;Wx fK,cF,rej;Y bl,aw;qq qA(iY&b,cw x Zk k Zm b.n,iS ZK Zc b.n==iS&&x.qD<=b.a zx.qD)J Zp k&&x.qD>b ZD Xg.qD)b.a zx=b ZD Xg,--k;
b.a zx=x;b.n Zm iS,b.n+1 Zd aN qJ(z7,XV ZS WF[a.Ya]-WF[a zM];}aN qH(z7,XV,X w ZS E[ZC j XG][ZC i+w]]-E[ZC i XG][ZC i+w]];}cw fY(z7,qc ll*O,qc ll*P,XV,X w){ll q=O[i XG-O zA,r=O[j XG-O z1,p=P[i XG-P zA,s=P[j XG-P z1 ZW dF=(r-q)*(P z1-P[i XG)+(p-s)*(O z1-O[i XG)+r*p-q*s;aN e=qJ XH i,j)+qH XH i,j,w)+qJ XH j,i)+qH XH j,i,w);J{i,j,w,X(r-q),X(s-p),dF,e};}qj fZ(cw a,cw b){Za zq:{a.i,a.j})YJ j:{b.i,b.j}Xa i<j+b.k&&j<i+a.k)zH zl}pair<ll,aN>im(z7,cw x,cw y){ll c=x.ak+y.ak;aN e=x.g+y.g;X L XS={x.i,x.j},R XS={y.i,y.j}Yf h7 Wm a0,X a1,X b0,X b1 ZS E[ZC a1]][ZC b1]]-E[ZC a1]][ZC b0]]-E[ZC a0]][ZC b1]]+E[ZC a0]][ZC b0]]ZN YJ p zi p<2 zj p)YJ q zi q<2 zj q){qc zk L[p],j=R[q],sign=(p==q?1:ZK YM i<j){c+=ZB sign*x.e5)*y.e6 YM i+x.k==j)e=e+h7(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]Y1{c+=ZB sign*y.e5)*x.e6 YM j+y.k==i)e=e+h7(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]YZ J{c,e};}Y am(ll t,X g,X r ZS(g?log(Y(g)):-60.)-t*bn-zE r;}qj ee(ao&out,z7,Y bs YK n<24||zp+.009>=bs Zl++iu;qc Y t=zp,gQ=t+.70*(bs-t),fo Zv 1,a.g),gj=zE fo,pay=fo*bn Yf L=Xr>>(),R=Xr>>zu ll O ZO,P ZO;xg{O z5 O zA+V[a zM].o;P z5 P zA+V[a zM].p;}qd bC Zy aN e ZS e.g-gj*e.e ZN YJ w:{7,1,13,3,21,5,34,9}YK w*2+1>n||zp>=gQ ZH X l zQ r Yj Z1 d7 zQ bp Yj Za xc+w-1 ze i){l z5 1;r z5 n-w Yc YS w zU ZP ZC i+j];ZU Zv ZU,xe-j);r zd Zm r zd,z4-j);
d7 zd Zn x);bp zd|=X6 Zg Za xc+w*2 ze i YK(i&7)==0&&zp>=gQ Zu X z=w>=5?1:0 YU zr ZE i+w ZI ZU);j<=r zd Ys YL i<l zn||i>r zn||(bp zn&d7 YB.any()ZH++fK;cw q=fY XH O,P,i,j,w);Y v=bC(q.g)-pay*q.ak;q.qD=v-bC(qJ XH i,j Zt qA((*L)zd XJ(qJ XH j,i Zt qA((*L)zn XJ(qH XH i,j,w Zt qA((*R)[i XG XJ(qH XH j,i,w Zt qA((*R)[j XG xb,q YZ}Y a4=a Yg,af=a4 Yv;qj fN XF YU ZV 1;k<n Zr Zb(k&7)==0&&zp+.0007>=bs Zu Za qd&a0:(*R)zx)Za qd&a1:(*L)Xj)YT a0.n zO)YS a1.n Ys{cw x=a0 zM,y=a1.Ya YM fZ(x,y)ZH++cF Yf[dF,e]=im XH x,y);qc ll c=a.c+dF YM c>B ZH qc qj m0=a.c+x.ak>B||am(a.c+x.ak,a.g+x.g.g,a.e+x.g.e)<a4 Yv;qc qj m1=a.c+y.ak>B||am(a.c+y.ak,a.g+y.g.g,a.e+y.g.e)<a4 Yv YM!m0&&!m1 ZH qc Y v=am(c,a.g+e.g,a.e+e.e YP v<=af ZH ao q=a Yf iI Zy cw z){YT z.k zO)XY q ZD z.i+i],q ZD z.j+i]Zd;iI(x);iI(y);q.qV zu Zb q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c Zz rej;xa}Z1 bf;qj ba Yq Wt q zM Zc YC||(X6&~bf).any()){ba XF;qo;}bf Zn x Zd YV ba ZH X0 width Zv x.k,y.k);de Zv de,width);gE Zv gE,2*(x.k+y.k Zt dN+=m0&&m1;ft+=a.c+x.ak>B||a.c+y.ak>B;af=v;out=q;fN=qu Zg++ce YM fN Zz gv;bl Zv bl,af-a4 Zd aw+=zp-t;J fN Zg

qf ac XU K=5,c5=32;qg jP{X l zF r=Yb X ez()qc{J r-l+1 Zg;qg hI{X qN zF qI zF ez zF o zF p Xx c Wg g zF e zi};qg eo{X k zi jP s[K]Y2 gw{ll c;X g,e Y2 iZ{Y v=-1.e100;eo cars ZT X jY=-1,as zi gw d{}Y2 jQ{ll hZ zF iV zF hC zF gaps zF bK zF jC zF iU Xx ktry[K Zi{},jo[K Zi{},kgap[K Zi ZT Y iT Wg topk zF ik zF aP zF gM zi}j4;qg cC{qc ao*bT=nullptr;X b2 ZO,O ZO,P ZO,G ZO,R ZO ZW C ZO;short bp zo ZO,ct zo ZO,jg zo[c5 Zi{},jr zo[c5 Zi ZT Y gj zF dF zi qq XB z7){bT=&a;gj=zE a.g;dF=Y(a.g)*bn;Wt a zM;b2 Yh i;C z5 C zA+ZB O zA)*Z8;O z5 O zA+Yn;P z5 P zA+Z8 Yf d=WF zg;G z5 G zA+d.g;R z5 R zA+d.e;}YF{fill_n(bp zg,n+2,short(0 Zt fill_n(ct zg,n+2,short(n+1 Zt Za z2)bp zg[b2 zv]=b2 zv Zj Z7:YA)ct zg[b2 zv]=b2 zv;xg bp zg zd Zv bp zg zA,bp zg YB YU zk n;i>=1 ZR ct zg zd Zm ct zg[i Zi,ct zg zd Zd YJ XK){jg[n Zi Yy=n Yc jr zD Yy zi}Za zk n;i;--i ZP a zM YR XK)jg zd Yy=i-xe<d?i:jg[i Zi Yy;}Wt a zM YR XK)jr zd Yy=z4-i<d?i:jr zA Yy Zg hI iE(X l,X r)qc YL l>r)J ZT J{bT->a[l],bT->a[r],r-l ZI O[r]-O[l Zq,P[r]-P[l Zq,C[r]-C[l Zq-ZB O[l Zq)*(P[r]-P[l Zq),G[r]-G[l],R[r]-R[l]};}qS qq g6(hI&b,qc hI&a YK!a.ez)J YX b.ez){b=a;J;}aN d=E[b.qI][a.qN];b.c+=a.c+ZB b.o)*a.p;b.o+=a.o;b.p+=a.p;b.g+=a.g+d.g;b.e+=a.e+d.e;b.ez+=a.ez;b.qI=a.qI;}Y ew ZY,Z7)qc{J E zW.g-gj*E zW.e Zg;qS cC st;
qh Y fb(qc gw&w ZS(w.YE(Y(ZE w.g,1))))-w.c*bn-zE w.e;}qj ba(z7 YK a.c>B Zl X x ZO Xy{zG a zM Zc t<1||t>n||x zC||V zC.l>i||V zC.r<i Zl YJ p:V zC.aV)YV x[p]Zl x zC=1;}Wj}qf dv{qE XL jP;qE XL eo;qE XL cC;qE XL hI;qE XL gw;qE XL st;qE I=__int128_t;qw ll eJ=Yz 62;qg bH{eo t XS Y2 du{bH c ZT X h=-1,k=Yb Y aX=-1e99;gw gK{}Y2 jR{ll f3 zF hl zF gk zF fv zF fJ zF fw zF dB zF hy zF hk Wg fR zi Y sec zi}cl;qg D{bH c;hI T XS{},back ZT X w zQ m zF lo XS{},hi XS{},lb ZO,gH XS{-1,-1};X md ZO,ml ZO,dg XS ZO,dr XS ZO ZW fc XS ZO;gw c0 ZT I P1 ZO,qT Xx bM[2*N+32];I upper[2*N+32];X qp zi qj eg(qc bH&cc){c=cc;T zD=ZT T Yi=ZT back=ZT m zi gH zD=gH Yi=Yb X qn zi qz char ck ZO,bA ZO;X j2[XL c5],aK[XL c5],ba zi YJ Yw YK Yu k<1||Yu k>XL K Zl qj cb=qu Zj zT<Yu k Zr qd s=Yu s zx Zc s.l<1||s.r>n||s.l>s.r Zl Zb k&&s.l!=Yu s[Xg.r ZA cb XF YU zk s.l;i<=s.r Zw Zb ck zd||qn==XL c5 Zl ck z5 z Yc bA z5 qn Yc j2[qn]=i;aK[qn ZG z;}cC::g6(T xb,st.iE(s.l,s.r)Y6 cb)gH xb=Yu s zD.l;}X L=X9 ez+T Yi.ez;X jL ZO;w zD zN zL YL!ck YB{w[++m]=ZJ a Yk jL z5 m Zg w[m Zi zi YJ Yw YK gH xb>=0){zG 0 Zj xc<gH xb zO)t+=!ck Yk gH xb=t;}lo xb zi hi xb=m;}Za zT<qn Zr zk j2 zx,x=ZJ a zd,z=aK zx;lo xb Zv lo xb,xe-k ZK;hi xb Zm hi xb,z4-k ZK;YJ p:zf aV Zk h=st.b2[p]Zc ck ZQ YK bA ZQ>=bA zd Zl}qy lo xb Zv lo xb,jL ZQ Zd
YJ p:YA Zk h=st.b2[p]YX ck ZQ)hi xb Zm hi xb,jL ZQ-1 YZ X O zF P zF G zF R Xx c6 zi lb zD We zr 1;j<=m zU ZP w zn;X l=xe,r=z4 YM j<l||j>r)hi zD Zm hi zD,j ZK YM j+L<l||j+L>r)lo Yi Zv lo Yi,j);lb zn=j+X9 ez<l||j+X9 ez>r?j:lb z1;c6+=ZB O)*Z8;O+=Yn;P+=Z8 Yf e=E[w z1]zg;G+=e.g;R+=e.e YW lo zD>hi zD||lo Yi>hi Yi||lo zD>hi Yi Zl c0={c4+c6+X9 c+T Yi.c+ZB X9 o)*T Yi.p,Q+G+X9 g+T Yi.g,R+X9 e+T Yi.e};X so zF sp We zK<=m Ys{qc zt w zn,y=w[j Zi Zc j)so+=Yn,sp+=Z8;YJ Yw){ZL t=T xb Yf e=E zg[t.qN]+E[t.qI]zv-E zW;dg xb zn=e.g;dr xb zn=e.e;fc xb zn=ZB so)*t.p+ZB t.o)*(P-sp Zd qd fp=E[X9 qI][T Yi.qN]+E zW-E[X9 qI]zv-E zg[T Yi.qN];md zn=fp.g;ml zn=fp.e;}Wj qh gw ql(X h,X k)qc{qj eq=h==k;J{c0.c+fc zD ZQ+fc Yi zx,c0.g+dg zD ZQ+dg Yi zx+(eq?md ZQ:0),c0.e+dr zD ZQ+dr Yi zx+(eq?ml ZQ:0)};}ao jM(X h,X k)qc{ao out;X v We zK<=m Ys{YJ Yw Xa(z?k:h)==j){YJ t zi t<Yu k zj t Wp s=Yu s zC Xl s.l;i<=s.r zO)out ZD++v]=ZJ a zd Zg Zb j<m)out ZD++v]=w[j Zi;}Z0 qV zu J out;}qh I aL(X g,ll ak,X jv)qc{J I(g)*(I(500000)*B)-I(ZJ g)*(I(ak)*500000+I(jv)*B Zd qq jH(){qT=aL(c0.g-ZJ g,c0.c-ZJ c,c0.e-ZJ e);qp=1 Zp qp<m ZA qp<<=1;YT qp zO Xa i<lo zD||i>hi zD){upper[qp+i]=-(I(1)<<124);bM[qp+i]=eJ;}qy{upper[qp+i]=aL(dg zD zd,fc zD zd,dr zD YB;bM[qp+i]=fc zD Yk}Za zk qp Yb i ZR{upper zd Zv upper[i*2],upper[i*2 Zi);bM zd Zm bM[i*2],bM[i*2 Zi YZ
Yt class F>qq visit(X t,X qJ,X qH,X l,X r,I cR,ll bK,X k,F&f)qc YL r<qJ||qH<l||upper zC<=cR||bM zC>bK Zz cl.hk;J YW qJ==qH Zz cl.hy;f(qJ,k,ql(qJ,k Zt J;}X f9=(qJ+qH)>>1;visit(2*t,qJ,f9 Wc);visit(2*t ZI f9 ZI qH Wc Zd Yt class F>qq search(F&&f){jH()Zj ZV lo Yi;k<=hi Yi zj k Zk l Zv lo zD,lb zx),r Zm hi zD,k YP l>r ZH++cl.gk;cl.fv+=r-l+1 Zc r==k Zz cl.fJ Yf g=ql(k,k YP g.c<=B&&aL(g.g-ZJ g,g.c-ZJ c,g.e-ZJ e)>0)f(k,k,g);--r YW l>r ZH I cR=-(qT+aL(dg Yi zx,fc Yi zx,dr Yi zx Zt ll bK=B-c0.c-fc Yi zx;visit(1,0,qp-1 Wc YZ};qg eL{Y qs zi du af,fF,d8,gx;XL iZ jB;qq init(z7){af.aX=fF.aX=d8.aX=gx.aX=jB.v=a.ql zu qs=zp;}qq bu(du&r,qc bH&c,X h,X k,gw g,Y v YK v>r.aX+1e-13)r={c,h,k,v,g};}qq ee(qc bH&c Zz cl.f3;D d YX d.eg(c))J zj cl.hl;d.search([&](X h,X k,gw g YK g.c>B Zz cl.dB;J;}Y v=XL fb(g)YM v>ZJ ql()+1e-13)++cl.fw;bu(af,WC YP h==k)bu(fF,WC);qy bu(gx,WC)YM h==d.gH zD||k==d.gH Yi)bu(d8,WC Zd Zd ao jd(qc du&r)qc YL r.h<0)J*st.bT;D d YX d.eg(r.c))J*st.bT;ao z=d.jM(r.h,r.k)YM z.c!=r.gK.c||z.g!=r.gK.g||z.e!=r.gK.e||!XL ba(z))J*st.bT;J z;}

};qg dt{X u,v,a,b;qW am ZN qh eo hF(X l,X r){eo c;c.k=1;c.s zD={l,r};J c;}qq ge(eL&u,z7,X ax,Zs u.init(a);st.XB a);Yx dt>eA;eA.reserve(n*50)YU Xd n Ys Za qd p:array<pair<X,X>,9>{{{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,4},{4,2},{3,3}}}ZP j-p.qN ZI y=j+p.qF Zc x<1||y>n ZH Y jK=Yo ZC x Zq,ZC y Zi)+Yo a.Ya,ZC j Zi)-Yo ZC x Zq,ZC j Zi)-Yo a.Ya,ZC y Zi);Y aJ=log1p(Zf V[a.Ya].r-V[a.Ya].l,V[ZC j Y9.r-V[ZC j Y9.l Zt eA ZM{x,j,j ZI y,qW(jK+(p.qN+p.qF==2?20000:0)+820*aJ-1450*(p.qN+p.qF))}Zd Wt a zM Yf car=hF(i,i)YM!(i&15 Xq z6)J;qg Z{qW v;X dq ZN Z dQ[5]Zj qd&t:dQ)t={-1e30f,0}YU zT ze k YK k==i||k==i-1 ZH X cK=k-(k>=i)Yc Zb cK<xe-1||cK>z4 ZA xa zr a.a zx,y=ZC k Zi;Y gK=Yo j,x)+Yo x,y)-Yo j,y)+Yo a.a zA,ZC i Zi)-Yo a.a zA,x)-Yo x,ZC i Zi)ZW dc=ZB st.O zx-st.O zA)*Z8-ZB st.P zx-st.P zA)*Yn;gK-=st.dF*dc YM gK<=dQ[4].v ZH X s=4 Zp s&&gK>dQ[s Zq.v)dQ[s]=dQ[s Zq,--s;dQ[s]={qW(gK),k};}Za qd z:dQ Xa z.v>-1e25f Zk k=z.dq;X p=st.bp zg zA,q=st.ct zg[i Zi;X il[]={k,k ZI p>k?p:0,q<=k?q:0};YJ j:il Xa j>=1&&j<=n&&abs(i-j)>1 Zk l Zm i,j),r Zv i,j);eA ZM{l,l,r,r,z.v+qW(21000.-95*Zf 120,abs(i-j)))}YZ}Xe eA zB eA zI,[](qc dt&i,qc dt&j ZS i.am!=j.am?i.am>j.am:array<X,4>{i.u,i.v,i.a,i.b}<array<X,4>{j.u,j.v,j.a,j.b};});qS uint32_t az zo Yj qS uint32_t fa zi++fa;X aw YY qd&a0:eA YK aw>=ax||(!(aw&7 Xq z6)Zu Zb a0.u==a0.v&&a0.a==a0.b YK az[a0.u][a0.a]==fa ZH az[a0.u][a0.a]=fa;}
eo f=hF(a0.u,a0.v),g=hF(a0.a,a0.b);bH c{{f,g}},d{{g,f}};u.ee(c);u.ee(d)zj aw;}cl.sec+=zp-u.qs;}

}

qq fX(Zs Zb z6)J;XA ic zu b4::init zu YT 4096 Zw cG z5-log(-log((i+.5)/4096. Zt cG[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)Zd Y qs=zp,dz=ib XO zh xh Ye Y9;X b7 zF bZ Xx fk zF jI zF iH zF jy zF az zi Y aR=qs Zp qu YK(e4&15)==0 XI YW aR>=qr)J;Y Zx);qS qj gR XF YM!gR&&ae>.38&&n>=39&&qr-aR>.27){gR Yq ao q YM ep::ee(q,af,0,Zf qr-.084,aR+.164)Xq q Yg>ag Yv){YD qL()Zj zK ze j)aM[zy zn]=W[zy zn][zy[j Y9;}YQ qS qj fu XF YM!fu&&ae>.60&&n>=31&&qr-aR>.29){fu Yq ao q;qj got=b6::ee(q,af,Zf qr-.14,aR+.107 Zt
#ifndef SEAM_BLOCKS_KEEP
Zb got&&q Yg>ag Yv){qn=q;qR()zj b6::gM;qL zu Za zT Wh zy[k Y9;}
#endif
YQ

qS X cZ zi Zb cZ<2&&ae>(cZ?.68:.22 Xq n>=28&&qr-aR>.23 Zz cZ;dv::eL u;dv::ge(u,af,680,Zf qr-.09,aR+.078 Zt qd q=u.jd(u.af)YM 0!=1&&q Yg>ag+1e-13&&XL ba(q)Zz dv::cl.fR;YD qL()Zj zT Wh zy[k Y9;}YQ ds::fW(ae YP ds::br&&ae>=ds::jp){ao current=qn;Y a4=ag;hS::ee(qr);ds::final(qr);qn=ag>a4+1e-12?af:current;qL zu for xh Ye Y9;ds::br zi YQ eO r ZT r.ad=aT(n ZA;X jG=(ex&2)?aT(gt):3;YS jG zU Zk d=aT(n ZA Yf w=[](X k ZS W[zy zx][zy[k Y9;}Zc w(d)<w(r.ad))r.ad=d;}++e4;X lo=n,hi Wg cd=(ex&2)?jb+aT(h6):4+aT(14);cJ aY[64];xd hK dA;copy_n(xd iy,2,xd bt)Yf cQ Wm e ZP zy[e],y=zy[e Zi;X*p=&W zW;dA.db(*p,-xd S*(1+xd aR)Zd;Y T=(ex&1)?dz:aa*(ib*(1.-ae)+.006*ae);ao ie,hg=qn;Y hf=qn Yg,hn=ag;Y d5=-1e100;X aP zi au::fQ ah ZT Wl hP wait{},ef ZT qj bG XF,dW XF,jZ XF,en XF,contains XF;qj c3 XF,bB XF Zj zT<cd Zr r.beta=(k+1==cd)?0.:iR+fL()*(iQ-iR);r.eG=aa*jk*(1.-jw*ae)*fL zu r.dY=XP g*bn;xd aR=k;r.cX(wait,k+2<cd,k);r.scan zu Zb k&&bq&&aY[Xg.b==aY[Xg.c&&xd bt zD&&aT(100)<dO Wp p=&aY[Xg YM bq>1){bv<1>(r,p);bv<-1>(r,p Y1 Zb Xh 1)bv<1>(r,p);qy bv<-1>(r,p Y6 aT(100)<eC&&((Xh 1)?bv<1>(r):bv<-1>(r)))++eu Zc k)hV::jt(r.ad,r.aq)YM ah.ba){qE qf au zj gb;Y cN=ah.aw+ZE 0.,r.aq);qj back=cN+dI XO<ah.gY+hV::h2(ah.bo YP dK==2)back=back&&k<=2 YM dK==3)back=back&&ae>.42 Zc back Zz gi;ah.reverse(dA);wait=ef;bG=jZ;dW=en;--k;c3 Yq
r.qY=ah.other;r.qt=ah.bo;r.aq=ah.gY;r.qF=-1.e100 zj ah.qk;}ah.ba XF YW r.aq<-1e10 Zu Y qC=XP ql zu X gc=dA.used;xd aR=k;ef=wait;jZ=bG;en=dW;bG|=dW;cJ q=r.qY;aY zx=q;q.ha zu cQ(q.a);cQ(q.b);cQ(q.d YP q.b!=q.c)cQ(q.c);lo Zm lo,q.a);hi Zv hi,q.d);q.apply()zj ek Yf c1 Zy zq Zk&w=W z8[zy[i Y9;dA.dM(w);aM z8=w ZN c1(q.a);c1(q.d);c1(q.a+q.d-q.c YP q.b!=q.c)c1(q.a+q.d-q.b);qR zu r.ad=r.qt YM(Wl dK&1 Xq k+1<cd)dW=wait.apply(q,r.ad);Y val=XP ql zu b4::sample(r.ad,val)YM val>d5){ie=qn;d5=val;aP=k Yc bB=c3;contains=bG Zc c3)++au::fN YW au::dK&&ah.qk<au::f7&&r.aq-r.qF<au::hr XO&&k+1<cd){Y aw=(val-qC)*ar Zc aw<r.qF-au::gu XO){ah.a5=q;ah.other=r.bj;ah.qT=gc;ah.aw=aw;ah.bo=r.aF;ah.gY=r.qF-au::h9*r.eG*3.;ah.ba=qu Zg Zb(ek&63)==0 XI Zc aR>=qr Zu}Zb ex&4){Y df=(val-hf)*ar-Zf 0,W[zy[r.ad]][zy[r.ad Y9)YM(Wl dK&4 Xq k+1<cd)df+=wait.hm(YP df<-(i8 XO+es*T Xq!ah.ba)qo Zg dA.iP(YP b4::qk)b4::cP(b4::qk>=cd)zj bZ YM aP&&d5>hf+T/ar*he[Xh 65535]){qn=ie Zc d5!=hf Zz b7;jI+=aP;}qy++jy YM ag>hn Zz fk Zc contains)++Wl gh Zc bB)++au::ey Zg qy{++iH;qn=hg YW(ex&1 Xq bZ>=f2){Y target=jj*pow(1.-ae,f1)+eF;dz=za(dz*exp(ej*(target-Y(b7)/bZ)),.004 XO,jF XO);b7=bZ zi}Zb(ex&8 Xq qn Yg<ag-24.*T/ar){qn=af;lo zi hi=n YW hi>lo YK(hi-lo)*12>n)qL zu qy bD(lo ZI hi)Xl lo;i<=hi zO)Ye Y9;}b4::sync zu}}qf i0{qE qf ds;X cB zQ dX zQ eh zQ qN Yd ht[gU*8]ZW cW zQ dL,av,eV,iO;
bI by Yj qg hU{ll ql;U qQ;X aS,k;}ai[gU*2];X g7(X t,qc bI&ap Zk d=t Yb Za;;Zk b=qN zC Yy,cu We Yl 8 zO)cu+=__builtin_popcountll(ap zM&by ZF zM);X qk=t-1-(b-eh ZF)+cu Zc qk==eh ZF)J b Zc qk<0||qk>=d)J 0;d=qk Zg qj bh(Y qr,X ax,qj aA,ll bb Zz dL;aW*as=GA,*qt=GB;aW&bE=as zD;bE=ZT X qD zQ l zQ o zQ p zQ freq zZ Xy{cB z5 i;o z5 aA?z3 p:z3 o;p z5 aA?z3 o:z3 p;}Xe cB ZI cB+n ZI[&]ZY,Z7 Zk z=o zg*p zv-o zv*p zg;J z?z<0:x<y;})zh xh{cnt zd zi be z5 ZT qK z5 ZT by z5 ZT}U bi zF cr=479811351 ZW d6=c4;op zD zN zL{zt cB Yk qD Yh i;dX z5 aA?X1 xe:z4;l z5 aA?X1 z4:xe;++freq[dX Wi;qK[ZU]Zn i);by[dX Wi Zn i YP!(i&31))bE.aV[i/32]=bi;op z5(U(p zg)<<32)+o zg;d6+=ZB X(bi))*p zg;bi+=op Yk cr^=cr<<13;cr^=cr>>7;cr^=cr<<17;bU z5 cr;bE Wo Zn i);bE.qQ^=bU Yk}Wt cB Yk cW zd YY Xd i zU Xk cB zn Zc dX zd<=l zn||(aA?b8 zW:aH zW))cW zd+=o zg*p zv-o zv*p zg;}d6+=cW Yk ZL qO=aA?YA:zf aV YM qO z9)bE.aO Zn i)Zj Z7:qO){zr qD zv YX Y8 i Zg freq zd+=freq zA;eh z5 i-freq Yk YS 8 Ys{qK zd.Ya|=qK zA.Ya;by zd.Ya|=by zA.Ya Zg Zb d6>bb Zl Za zG n;t;--t)YJ d zi d ze d)qN zC Yy=eh zC<=d?t:qN[t Zi Yy YU YO 0 Zd X qk=1,sz=8 Zp sz<8*ax)sz*=2;aI zD.dc=d6 zh zS YL Xz X eK Xx dp=bb;zb(ht,0,sz*qM(X Zt qd gI Zy Zz iO;qG(ai,ai+ax,ai+eK,[](qc hU&a,qc hU&b){
J a.ql==b.ql?a.qQ<b.qQ:a.ql<b.ql;});dp=ai[ax].ql;eK=ax;zb(ht,0,sz*qM(X Zt YS eK zU Zk u=ai zn.qQ&(sz ZK Zp Wz)u=(u ZA&(sz ZK;Wz=j+1 Zg YR g zi g<qk zj g YK!(g&63 Xq Xz qd&z=as[g];X b=g7(t,z Wo)zj av Zj Yl 8 Zw U qB=z.aO zM&qK zC zM&by ZF zM Zp qB Zk k=i Xp qB);qB&=qB-1 zj eV;U a=qC(z,k)ZW bx=Y4-cW zx ZW v=aI[g].dc+bx Zc v>dp ZH U qQ=z.qQ^bU zx;YH qQ&(sz ZK Zp Wz Wp&a4=ai[Wz Zq Zc a4.qQ==qQ){bI x=z Wo,y=as[a4.aS]Wo;x.g9(k);y.g9(a4.k)YM!memcmp(&x,&y,qM x)Zu}u=(u ZA&(sz-1 Zd YV Wz){Wz=++eK;ai[eK Zq={v,qQ,g,k};}Xf v<ai[Wz Zq.ql)ai[Wz Zq={v,qQ,g,k}Zc eK==ax*2)gI zu}}}YV eK Zl Zb eK>ax)gI zu qk=eK Xb eK Ys{qd u=ai zn;ZV u.k;cF zC zn=(u.aS<<9)|k;aI zn.dc=u.ql Yf&y=qt zn;y=as[u.aS];y.qQ=u.qQ;y Wo.g9(k);y.aO.g9(k)YR d zi d<cnt zx zj d Zk v=ct zx Yy YX y Wo.aQ(be[v]))y.aO Zn v Zd YJ d=(k>>5)Yc d<=n/32 zj d)y.aV Yy-=op zx;}XY as,qt Zd ao q=qn Xl n,h zi i;--i Zk z=cF zd ZQ;q ZD aA?X1 i:i]=cB[z&511];h=z>>9;}q.qV(YP q.c!=aI zD.dc||q.c>bb Zl qj bf zZ Xy{zt q zM YX x||x>n||bf zg||YC)J qa Zj z2)YV bf zv Zl bf Yh qu;}YD Wj qq find(Zs YJ ax:{128,1024,4096})YJ r zi r<2 zj r YK aj||z6)J;bh(qr,ax,r,ax==128?an.c:B YZ}qf i3{qE qf ds;qj iq(Xt p,X*qC,X*bS,Y qr,ao&res)XU Q=11;X n0=p zz,q zF l[Q]={},a[Q]zQ o[Q]zZ,cx zZ,aC zZ,dd zo[Q]=ZT U bO[Q],hj=1;{qE qf eI Zj xc<=n0;i Z6{aK z5 hE z5 bL zd zi
Za zr i Yc j<=n0;j Xm aH[XR zA]][XR z1]])target Wr bL zd ZG j;}Za zk n0;i ZR++az,cL(i)Zj xc<=n0;i Xm aK YB hE[aK Wi=i YU xc<=n0;i Z6 YV aK YB YL q==Q)J qa Zj zr i;j;j=hE zn Xk XR z1];o[q][l[q]Zi=o[q][l[q]]+zP o;a[q][l[q]ZG y;}q++Zg X qN zZ,d6 zQ qZ zo Zj zT<n0;k Z6 YL k)cx zx=cx[Xg+(p zx!=p[Xg ZA Zc k&&cx zx!=cx[Xg)qN[cx zx]=k;aC[cx zx]=k;zt XR zx];d6 zg zi qZ Yh n0-1 Zp d6 zg<n0&&!b9[d6 zg]ZX x))d6 zg++Zp qZ zg>=0&&!b9[qZ zg]ZX x))qZ zg--YW q<2 Zl X m=cx[n0 Zq,D zF iW[Q][Q]YU ZZ{bO z5 hj Zc hj>(~U(0))/(ZU ZA Zl hj*=ZU Yc YS i;j Z6 iW zV=D,D+=(ZU ZA*(l zn ZA;YJ k:p)Xc<ZU;y Xm b8[an.a zx][a zd zv])dd[an.a zx]z5 y Yc}qc ll eJ=Yz 60 YM ZB D)*(m ZA>1300000||m>12||ZB n0 ZA*D>4500000 Zl X qT[Q],qU YY ZZ qT z5 qU,qU+=ZU Yc Xv d((m ZA*D),f((m ZA*D),ak(m*qU*q),mu(ak zz)ZW hu zZ Yf b2 Wm b,zq,X s,X j ZS((b*qU+qT zd+s)*q+j Zd Yf dj Wm k,zq,X s,X j,X t Xk a Wr s]Yf&x=V zv;qj fail=dd zv zn>t||ZE{s+t,d6 zv,qN[cx zx]})>Zf{s+t+n0-ZU-l zn,qZ zv,k});J 4000000000LL*fail+ZB o Wr s]+qC zx+(q ZK*o zn zC)*x.p+ZB bS zx)*x.o;}YR b zi b<m;b++Zk v=aC ZF;X gp=bS[v]-bS[v Zi,go=qC[v Zi-qC[v]Zj ZZ{ll x We X z=1;z<=ZU;z Z6{qd&u=V[a Wr z Zq];x+=ZB gp)*u.o-ZB go)*u.p Xb q;j Xm i!=j)ak[b2(b,i,z,j)]=-x Zg}X br=m?20:0;YJ it zi it<=br;it Z6{Yp d zB d zI,eJ);Yp f zB f zI,eJ);Yp mu zB mu zI,eJ);
Za xc<q;i Z6 YS i;Wy;d[h+D*m+ZU*w+l zn]=f ZQ zi YJ b=m;b YI b--)YJ Y7 D*b+s*w+t,k=aC ZF ZW&v=d[r]YM b<m)v=d[r+D]+ak[YG)]+ak[b2(b,j,t,i)]Zc s<ZU)v Zm v,d[r+w]+dj(Y5)v Zm v,d[r Zi+dj(k,j,t,i,s)Y6 it<br)YJ b zi b<m;b Z6 YJ XZ ZU;s Z6 YJ t zi t<=l zn;t++Zk r=h+D*b+s*w+t,k=aC ZF,u=YG),v=b2(b,j,t,i YP s<ZU)f[r+w]Zm f[r+w],f[r]+dj(Y5)f[r Zi Zm f[r Zi,f[r]+dj(k,j,t,i,s Zt ll z=f[r]+ak zY+ak[v];f[r+D]Zm f[r+D],z);z+=d[r+D]-d ZQ;mu zY Zm mu zY,z);mu[v]Zm mu[v],z Y6 Xz}YJ b=m Yb b YI b--Zk dG=aC ZF Yc Xv u(qU),cA((q ZA*(dG ZA,eJ),hs(cA)Zj ZZ YJ XZ ZU;s Z6{YS q;j Xm j!=i)u[qT zd+s]-=ak[YG)];}X W=dG Yc cA zD=hs[q*W]YY zT<q;k Z6 Xc<=dG;y++Zk a=k*W+y,z=(q-k)*W+y Zc cA[a]!=eJ)YJ XZ Zf l zx,dG-y);s Z6 cA[a+W+s]Zm cA[a+W+s],cA[a]+u[qT zx+s]YP hs xb!=eJ)YJ XZ Zf l[q-1-k],dG-y);s Z6 hs[z-W+s]Zm hs[z-W+s],hs xb+u[qT[q-1-k]+s]Zd hu ZF=hu[b Zi+cA[q*W+dG]Zc it==br ZH Za ZZ YJ XZ ZU;s Z6{ll h=eJ;YJ v zi v+s<=dG;v Xm cA[i*W+v]!=eJ&&hs[(i ZA*W+dG-s-v]!=eJ)h Zm h,cA[i*W+v]+hs[(i ZA*W+dG-s-v]YP h==eJ ZH ll hB=h+u[qT zd+s]-cA[q*W+dG];YS q;j Xm i!=j)hB+=mu[YG)]Xb q;j Xm i!=j Zk k=YG)ZW z=(hB/q-mu zx)/(m ZA;ak zx+=z Zc abs(ak zx)>(Yz 45)Zl}}}}
Xv().XY f);Xv().XY d);Xv i5((n0 ZA*D)Zj xc<q;i Z6 YS i;Wy Zj ZV n0 Yb k YI k--Zk b=cx zx,jm=aC ZF==k&&b<m;YJ Y7 D*k+s*w+t Yf get Wm x,Z7 ZS i5[D*(k ZA+h+x*w+y]+(jm?ak[b2(b,i,x,j)]+ak[b2(b,j,y,i)]:0LL Zd ZW z=get(s,t)YM k==s+t+n0-ZU-l zn)z+=4000000000000LL YM s<ZU&&b9 zx ZX a Wr s]Xq dd[a Wr s]]zn<=t)z Zm z,get(s ZI t)+dj(Y5&&b9 zx ZX Ya zC Xq dd[Ya zC]zd<=s)z Zm z,get(s,t ZA+dj(k,j,t,i,s Zt i5[r]=z Zg Zb Xz}qg bV{ll aw;U key;X qI,aS ZN Yx bV>bX={{0,0,0,-1}};X ht Zm n0+2,19);xf index(Xo ht);Yx pair<ll,X>>cS={{0,0}};X eK zi qm(!cS z9){pop_heap(cS zB cS zI)Yf[f,g]=cS.back zu cS.pop_back(YP bX[g].qI<0 ZH bX[g].qI=~bX[g].qI YX(++eK&255 Xq Xz bV qn=bX[g];X x[Q],k zF fo YY ZZ x z5 XP key/bO zd%(ZU ZA,k+=x zd,fo+=o Wr x Wi Zc k==n0){res=an Zp k)res ZD p[--k]]=~bX[g].qI,g=bX[g].aS;Wj Za ZZ Zb x zd<ZU Xk a Wr x Wi YX b9 zx ZX y)ZH qj ok=qu Xb q;j Xm x zn<dd zv zn)ok XF YM!ok ZH U key=XP key+bO Yk X h=(key*0xd15503cb18acdeb7ULL)>>(64-ht)Zp X2&&bX[X2].key!=key)h=(h ZA&((Xo ht)ZK ZW dF=XP aw+ZB fo+qC zx)*zP p+ZB bS zx)*zP o YX X2 YK bX zz>=200000){zl}X2=bX.qp zu bX ZM{Yz 60,key,0,0}Zd X id=X2 Yf&u=bX[id]Zc u.qI<0||u.aw<=dF ZH u={dF,key,y,g};X z0=k+1==n0?m:cx Xj,h0=D*(k ZA ZW ig=dF*(q ZK+hu[z0]zj x Yk
YJ z=1;z<q;z Z6 YS z;j Z6 ig+=i5[h0+iW xb zn+x xb*(l zn ZA+x zn];--x Yk Zb cS zz>=450000 Zl cS Yr-ig,id);push_heap(cS zB cS zI YZ zl}ll av,eV;X io,f4;qj jq(Xt p,Y qr Zk m=p zz Zc m<=1)zH X qD zQ qC zQ bS zQ lo zQ hi Yj bI all Xy qD[an zM]=i YU zq:p)all Zn an zM);U qQ zF random=37499816439ULL Xb m zU ZP XR zn],l=xe,r=z4;be Yh ZT Za z2 Xa X7 y))be zg Zn y);qy l Zv l,qD zv ZA YU Z7:YA)YV X7 y))r Zm r,qD zv ZK;lo Yh l;hi Yh r YR t zi t<m zj t Xa l<=p zC&&p zC<=r)b9 zC Zn x)XN<<13 XN>>7 XN<<17;bU Yh random;qQ^=random;}X o zF w zi xg YV X7 an zM))w+=V[an zM].p Xl 1,t zi i ze i ZP an zM YM X7 x)){qC zC=o;bS[t ZG w;}qy o+=Yn,w-=Z8;}ao q Zc iq(p,qC,bS,qr,q))goto gf;{bI jV zZ YR z:p Xk an.a xb YR h:p ZP an ZD h]YM y==x||hi zg>hi zv||b8 zW||b8 zv zg ZH qj ok Yq YJ a:zP suc Xa X7 a Xq!WD[a]&&lo[a]<=hi zg){ok XF;qo;}YV ok ZH X a=zP o-Yn,b=Z8-zP p ZW d=ZB zP o)*Z8-ZB Yn)*zP p Zc a<0||b<0 YK d<=0||m>96 ZH Za zG 1;t<=n&&d>=0 zj t Xa t!=x&&t!=y Zk g1=X7 t)?lo zC:qD zC,b3=X7 t)?hi zC:qD zC YM b3>ZE lo zg,lo zv Xq g1<hi zg)d+=Zf 0LL,ZB a)*V zC.p+ZB b)*V zC.o YZ Zb d>0||(d==0&&x<y))jV zv Zn x Y6 Xz}qg cC{bI ap;U h;X bm ZW val ZN Yx cC>a,b;Yx qz>trace;qS X el[Xo 17];X qs Yj a.assign(1,cC{all,qQ,0,0});trace Wb()YR t zi t<m zj t){qs zC=trace zz Zc qs zC>12000000 Zl zb(el,0,qM el);b Wb zu
YS(X)a zz Ys YL!(++av&63 Xq Xz qd&u=Ya;bI aO;YJ z zi z<8 zj z){U f=u Wo.a xb&b9 zC.a xb Zp f Xk z Xp f);f&=f Yb YV u Wo.aQ(be zv))aO Zn y YZ YJ z zi z<8 zj z){U f=aO.a xb Zp f Xk z Xp f);f&=f-1 Zc aO.aQ(jV zv))qb zj eV ZW ql=u.val+ZB u.bm+qC zC)*zP p+ZB bS zC)*zP o;bI ap=u Wo;ap.g9(y);U h=u.h^bU zv;X id=h&131071 Zp el[id]Wp&v=b[el[id]Zq Zc h==v.h&&!memcmp(&v Wo,&ap,qM ap)Zu id=(id ZA&131071;}YV el[id]YK b zz==65536 Zl b ZM{ap,h,u.bm+zP o,Yz 61});el[id]=b.qp zu trace ZM 0 Zd ZV el[id]-1 Zc ql<b zx.val)b zx.val=ql,trace[qs zC+k]=(j<<9)|y Zg}Zb b z9 Zl a.XY b Zd q=an YU zk m-1,k zi i>=0 ZR{qz h=trace[qs zd+k];q ZD p Wi=h&511;k=h>>9 Zg gf:q.qV zu X bf zZ Xy{zt q zM Zc x<1||x>n||bf zg||YC Zl Za z2)YV bf zv Zl bf Yh 1 YW q.c<an.c){YD}Wj qq ee(Zs Yx Yx X>>bc(1)Xy bc zD ZM i)Zp!bc z9&&zp<qr Wp p=qY(bc.back(Zt bc.pop_back zu X m=p zz,a zF b zF af zi YT m Ws lo=n,hi We zr i;j<m Ys{qd&v=V[XR zn]];lo Zm lo,v.l);hi Zv hi,v.r)YM i&&lo<=p zA)qo Zc j+1<m&&hi>=p[j Zi ZH X d Zm j+1-i,m-j-1+i YP d>af)af=d,a=i,b=j+1 Zg Zb af){bc Yr p Wa a,p Wa b);p.erase(p Wa a,p Wa b);bc ZM qY(p)Y1{++io Xb m Ys b9 zn=ZT f4+=jq(p,qr YZ}}qf i4{X cO zi qj bx ZY,Z7 ZS z4<zP l||(WD&b8 zv).any zu}qq ee(){YF{cO+=erase_if(YA,[&](Z7 ZS bx(x,y Zd);erase_if(zf aV,[&](Z7 ZS bx(y,x Zd YZ}qf SP{qg bP{X O,P;xf v ZN X ju,jA,fC;
qj qC(qc bP&a,qc bP&b ZS ZB a.P)*b.O>ZB b.P)*a.O;}Yx Yx X>>ca(Z1 ap,qj g5){Yx Yx X>>z Zp ap.any()){size_t x=ap._Find_first zu ap.qL(x);z Yr 1,x)Yf&v=z.back zu Za size_t i zi i<v zz Ws u=v zd Yf qB=b8 zY|aH zY;qB=(g5?qB:~qB)&ap;ap^=qB YU size_t y=qB._Find_first zu y<N;y=qB._Find_next(y))v ZM y YZ J z;}qj bh(Xt fm,Yx bP>&out,Zs Zb Xz++fC Zc fm zz==1 ZP fm zD;out ZM{Yn,Z8,{x}});Wj Z1 qB YR x:fm)qB Zn x)Yf z=ca(qB,qu);qj cm=z zz>1 YM!cm){z=ca(qB,qa YP z zz==1 Zl Xe z zB z zI,[](Xt a,Xt b ZS aH[a.front()][b.front()];})zj jA;}qy++ju YU ZL v:z){Yx bP>p YX bh(v,p,qr)Zl Za qd&j:p){out ZM qY(j))Zp!cm&&out zz>=2&&qC(Z0 back(),out[out zz-2])){bP b=qY(Z0 back(Zt Z0 pop_back zu qd&a=Z0 back zu a.O+=b.O;a.P+=b.P;a.v.insert(a.v zI,b.v zB b.v zI YZ}Zb cm)stable_sort(out zB out zI,qC);Wj qj js(ao&q,Zs YF Zb xe>1+(X)X6.qk()||z4<n-(X)WD.qk()Zl xf z(n);iota(z zB z zI,1);Yx bP>eY YM!bh(z,eY,qr)Zl X p zF at zZ Zj ZL b:eY)YJ x:b.v){at Yh++p;q ZD p]=x YW p!=n Zl YF YL at zg<xe||at zg>z4)J qa Zj Z7:YA Xa at zg>=at zv Zl}q.qV zu Wj qq dP(YK n<20)J;ao z Zc js(z,zp+.014 Xq z.c<=B){qn=z;qR zu}}}

X main(){read zu an.c=Yz 62;X4 0. YP n>1){YT 65536 zO)he z5 log((i+.5)/65536.);YT 8&&(!aj||i<2)zO)X4 fL()*.25 YP!aj)SP::dP(YP!aj){dR::f0 zu X4 0.,qu)YM!aj){qn=an;gN(bR*.8 Zd YV aj)hO::aE(bR*.81 YP!aj)i3::ee(bR*.26)YM!aj)i0::find(bR*.68 Zd qn=an;qL(YP!aj)eP(zp,bR,qu)YM aj&&zp+.002<bR){i4::ee zu XA ij(Q+n*85000.);Y fr=.09;fl zu Y aR=zp;eP(aR,aR+(bR-aR)*fr,qa);fX(bR YZ qd&res=aj?af:an;

xg printf("%d%c",res zM," \n"[i==n]Zd
