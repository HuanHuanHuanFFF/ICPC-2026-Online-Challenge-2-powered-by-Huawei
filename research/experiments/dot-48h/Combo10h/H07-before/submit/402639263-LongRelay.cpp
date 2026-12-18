#define SLOT_ARENA
#define SLOT_CORRIDOR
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
#define F int
#define I return
#define J double
#define X false
#define Y continue
#define Z const
#define qa edgeScale
#define qb vector
#define qc count
#define qd push_back
#define qe namespace
#define qf inline
#define qg auto
#define qh bool
#define qi while
#define qj size
#define qk break
#define ql __builtin_ctz
#define qm Ledger
#define qn end
#define qo struct
#define qp SlotTrellis
#define qq __builtin_ctzll
#define qr value
#define qs cur
#define qt next
#define qu true
#define qv void
#define qw pivot
#define qx else
#define qy reroute
#define qz begin
#define qA bestVal
#define qB choices
#define qC feasible
#define qD constexpr
#define qE mandatory
#define qF cheap
#define qG before
#define qH progress
#define qI start
#define qJ unsigned
#define qK best
#define qL rest
#define qM delta
#define qN active
#define qO highest
#define qP include
#define qQ price
#define qR bits
#define qS cost
#define qT pick
#define qU slot
#define qV second
#define qW path
#define qX Recourse
#define qY ready
#define qZ relay_length
#define za release
#define zb sizeof
#define zc states
#define zd limit
#define ze backwards
#define zf base
#define zg parent
#define zh scanned
#define zi nth_element
#define zj prev
#define zk reset
#define zl weak
#define zm width
#define zn hash
#define zo move
#define zp rank
#define zq rescue
#define zr emplace_back
#define zs mask
#define zt seen
#define zu alternate
#define zv Label
#define zw arcHistory
#define zx last
#define zy live
#define zz memcpy
#define zA stamp
#define zB using
#define zC mode
#define zD paid
#define zE retain
#define zF Plan
#define zG clamp
#define zH desc
#define zI side
#define zJ SLOT_ARENA
#define zK assess
#define zL current
#define zM from
#define zN intersects
#define zO memset
#define zP Group
#define zQ owner
#define zR slots
#define zS trace
#define zT Action
#define zU cursor
#define zV merit
#define zW mobility
#define zX original
#define zY pairs
#define zZ priority
#define ja random
#define jb read
#define jc rightEnd
#define jd tryIt
#define je used
#define jf ceiling
#define jg changed
#define jh completed
#define ji pending
#define jj empty
#define jk items
#define jl right
#define jm total
#define jn backup
#define jo future
#define jp head
#define jq otherPivot
#define jr rescueMode
#define js rounds
#define jt size_t
#define ju tail
#define jv balance
#define jw discount
#define jx extra
#define jy first
#define jz float
#define jA left
#define jB leftEnd
#define jC previous
#define jD rebuild
#define jE root
#define jF support
#define jG switched
#define z1 for(F
#define z2 for(
#define z3 if(
#define z4 [i]
#define z5 ;i<=n;++i)
#define z6 <=n;++
#define z7 V[x].
#define z8 [x]
#define z9 ;++i)
#define xa ;++
#define xb =0;
#define xc min(
#define xd )I X;
#define xe [j]
#define xf [N]
#define xg =max(
#define xh max(
#define xi cpu()
#define xj .qj()
#define xk );}
#define xl qs.a[
#define xm .a[
#define xn ();
#define xo [y]
#define xp [t]
#define xq F x=
#define xr =1;
#define xs qs.a
#define xt ;}}
#define xu ){F
#define xv [k]
#define xw -1]
#define xx z1 i xb i<
#define xz z1 i=1 z5
#define xA z1 i
#define xB z1 j xb j
#define xC ;z3
#define xD z1 j
#define xE z1 t xr t z6 t
#define xF xf={}
#define xG ;z1
#define xH z1 x xr x z6 x
#define xI z3!
#define xJ xf,
#define xK V xo.
#define xL ){z3
#define xM .a z4
#define xN +1]
#define xO z1 y:z7 pre)
#define xP xa j)
#define xQ xi>=qn xd
#define xR z4 xe
#define xS V z4.
#define xT .set(
#define xU .qz()
#define xV =xc
#define xW [u]
#define xX I qu;
#define xY .has(
#define xZ =[&](F
#define x0 z4=
#define x1 [i xw
#define x2 .qd(
#define x3 )qk;
#define x4 [xs z4]
#define x5 qb<
#define x6 z8 xo
#define x7 .qn()
#define x8 qm::
#define x9 J qn){
#define q1 .clear xn
#define q2 =0,
#define q3 ++]=
#define q4 z7 r
#define q5 [0]
#define q6 hi z8
#define q7 +1)
#define q8 f.qc xp
#define q9 [b]
#define jH xr j z6 j)
#define jI .000002*
#define jJ +1,
#define jK lo z8
#define jL [j xw
#define jM z7 l
#define jN Pend::
#define jO qi(
#define jP ll(
#define jQ x5 F>
#define jR oldW x4=W x4[xl i xN]
#define jS )xC
#define jT xA xr i
#line 18 "LR.cpp"
zB qe std;zB ll=long long;qD F N=508;J LIMIT=4.52; qf J xi{I clock()*(1./CLOCKS_PER_SEC xk qe Input{char buf[1<<16];xq 0,y xb qf F qt(xL x>=y){x xb y=(F)fread(buf,1,zb buf,stdin jS!y)I 0;}I buf[x++];} ll jb(qh f=X xu c=qt xn jO c<=32&&c)c=qt xn ll a xb jO c>='0'&&c<='9'){a=a*10+c-'0';c=qt(xk z3 f xu k=1000;a*=k xC c=='.'){c=qt xn jO c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qt(xk}}I a xt uint64_t seed=14536031621304249141ULL;qf uint32_t rng(){seed^=seed<<7;seed^=seed>>9;I(uint32_t)seed;} qf F qT(F n){I F((uint64_t(rng())*n)>>32 xk qf J uni(){I(rng()+.5)*0x1p-32;} qo Edge{F g,e;};qf Edge operator+(Edge a,Edge b){I{a.g+b.g,a.e+b.e};} qf Edge operator-(Edge a,Edge b){I{a.g-b.g,a.e-b.e};}qo Node{F l,r,o,p;jQ pre,suc;}; F n,m;ll B,Cbase;J invB;Node V xf;F Q;Edge E xf xf;F top xJ nt;bitset<N>anc xJ zH xf;F dl xf; qo zF{F a xF;ll c xb F g q2 e xb qv zK(){c=Cbase;g=Q;e xb ll o xb xz{ xq a z4;c+=o*z7 p;o+=z7 o;Edge s=E[a x1]z8;g+=s.g;e+=s.e xt J qr()Z{I(g==0&&n>1?-60.:log((J)xh g,1)))-c*invB-jI e xt qs,qK,qF; J qA=-1e60;qh qC=X;qv jb(){zB Input::jb;n=jb xn ll L=jb xn B=jb xn invB=1./B; xz{Q+=jb(1);Node&h=V z4;h.o=jb xn h.p=jb xn Cbase+=L*h.p+jb()*h.o;} xz xD jH E xR.g=jb(1); xz xD jH E xR.e=jb(1);m=jb xn jT<=m z9{F u=jb(),v=jb xn V xW.suc x2 v);V[v].pre x2 u xk F cnt xf; xz{xS l=jb xn xS r=jb xn xI(cnt x0(F)xS pre xj))top[nt q3 i;}xx n z9{ xq top z4;jM xg jM,1+(F)anc z8.qc()); z1 y:z7 suc){xK l xg xK l,jM q7;anc xo|=anc z8;anc xo z8=qu xC!--cnt xo)top[nt q3 y xt
xA=n-1;i>=0;--i){xq top z4;q4 xV q4,n-(F)zH z8.qc()); xO{xK r xV xK r,q4-1);zH xo|=zH z8;zH xo z8=qu;}++dl[q4]xt qv zE(){ z3 qs.c<qF.c)qF=qs xC qs.c<=B){J v=qs.qr xn z3 v>qA){qC=qu;qK=qs;qA=v xt} qe Density{qo Arc{F u,rev;ll flow;};qo Cut{x5 Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qD F S q2 T=N;qv add(F x,F y,ll cap){ adj z8 x2{y,F(adj xo xj),cap});adj xo x2{x,F(adj z8 xj)-1,0}xk qh bfs(){ zO(lev,0,zb lev);lev q5 xr q q5 xb F h q2 t xr jO h<t){xq q[h++]; z2 qg&a:adj z8)z3 a.flow>0&&!lev[a.u])lev[a.u]=lev z8 jJ q[t q3 a.u;}I lev[T];}ll push(F x,ll cap){ z3 x==T)I cap xG&k=pos z8;k<(F)adj z8 xj xa k){Arc&a=adj z8 xv xC a.flow>0&&lev[a.u]==lev z8 q7{ ll z=push(a.u,xc cap,a.flow)jS z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;I z xt}lev z8 xb I 0;}qv run(){ jO bfs()){zO(pos,0,zb pos);jO push(S,1LL<<60)>0){}}}};Cut net;F mark xJ version;J pr xf; qv split(Z jQ&s){ll O q2 P=0 xa version; z1 x:s)O+=z7 o,P+=z7 p,mark z8=version,net.adj z8 q1 z3 s xj>1){ net.adj q5 q1 net.adj xf q1 z1 x:s){ll z=z7 p*O-z7 o*P; z3 z>0)net.add(0,x,z);qx z3 z<0)net.add(x,N,-z)xG y:z7 pre)z3 mark xo==version)net.add(x,y,1LL<<58 xk net.run xn jQ a,b xG x:s)(net.lev z8?a:b)x2 x); xI a.jj()&&!b.jj()){split(a);split(b);I xt J f=5.*P/(O+5.*P)xG x:s)pr z8=f;} qv compute(){jQ all(n);iota(all xU,all x7,1);split(all xk}qh tile(F l,F r,x9 F k=r-l+1 xC k<2||k>20 xd F id xF,pr[21]={},ok[21]={};F a[21]; xx k z9{xq xl l+i];a x0 x;id z8=1<<i;}xx k z9{
xq a z4 xG y:z7 pre)pr z4|=id xo;xB<k xP z3 l+j>=jM&&l+j<=q4)ok xe|=1<<i;} Z F L=1<<k;qD ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static qJ char zM[1<<20]; fill(f jJ f+L,inf);f q5 xb poff q5 xb z1 s xb s<L-1 xa s)z3 f[s]!=inf xL(s&8191)==0&&xi>qn xd F v=ok[__builtin_popcount(s)]&~s;jO v xu j=ql(v);v&=v-1 xC pr xe&~s)Y; F t=s|(1<<j);Node&h=V[a xe];ll g=f[s]+jP poff[s])*h.p xC g<f xp){f xp=g;poff xp=poff[s]+h.o;zM xp=j xt} z3 f[L xw==inf xd F z=L-1;xA=r;i>=l;--i xu j=zM[z];z^=1<<j;xs x0 a xe;}xX} qv tiled(J qn xu rmax q2 l xr jT<=n&&xi<qn z9{rmax xg rmax,V x4.r); z3 rmax==i){tile(l,i,qn);l=i+1 xt qs.zK xn zE(xk qe Block{zB Bits=bitset<N>;zB U=uint64_t; qo Lot{U free[8]{},zy xb F qt xJ zj xJ high q2 zU q2 zp xb qv open(){qt q5 xr xE){ qt xp=t+1;zj xp=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zy|=U(1)<<q;}zj[n xN=n;}qv put(F x){ F q=x>>6;U qR=free[q]&(~U(0)<<(x&63)jS!qR){U zs=zy&(~U(0)<<(q q7 jS!zs){high=n+1;I;} q=qq(zs);qR=free[q];}F j=q*64+qq(qR);free[q]^=qR&-qR xC!free[q])zy^=U(1)<<q; high xg high,j jS j<=zU){--zp xC j==zU)zU=zj xe;}qt[zj xe]=qt xe;zj[qt xe]=zj xe;} F qI(F d xL d<=0)I 1;jO zp<d)++zp,zU=qt[zU];jO zp>d)--zp,zU=zj[zU]; I zU+1 xt;Bits jF(Z F*jobs,F k xL k<1||k>n)I{};F l=1,r=n+1-k;Bits pin,pre,post; xx k z9{xq jobs z4 xC pin z8||pre z8)I{};l xg l,jM-i);r xV r,q4-i jS l>r)I{}; pin xT x);pre|=anc z8;post|=zH z8;}pre&=~pin;post&=~pin xC(pre&post).any())I{};F jp xf{},link xf{};
xz xI pin z4 xL pre z4)l xg l,xS l q7 xC post z4)r xV r,xS r-k);F d=pre z4?1:xS r; link x0 jp[d];jp[d]=i;}z3 l>r)I{};Lot p;p.open xn F m q2 qM xf{}xG b xr b z6 b){ xD=jp q9;j;j=link xe){p.put(post xe?n+1:V xe.l)xa m;}F h=b-k+1 xC!m||p.high<h)Y;
#line 79 "LR.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
z1 t=1,v xb t<=r xa t){v+=qM xp xC!v&&t>=l)ans xT t xk I ans xt qe Frame{qD F K=20; zB U=qJ;F jA xJ jl xJ regret xf xJ order xf[K],pred xf[K],qU xJ drop xf; ll zc,arcs,cuts;F zm;qh tighten(x9 xz{xI(i&31)&&xi>qn xd qg jF=Block::jF(&i,1 jS jF.none()xd F a=1,b=n;jO!jF[a])++a; jO!jF q9)--b;jA x0 a;jl x0 b;}fill(dl,dl+n jJ 0);xz{ xS l=jA z4;xS r=jl z4 xa dl[jl z4];}xX}ll tab[K][2][1024]; qf ll at(F s,F c,F j){I regret[order[s][c]][order[s]xe];}qh solve(x9 zm xb F id xF,zf xF,je xb fill(qU,qU+n jJ 0);fill(drop,drop+n jJ 0);xE){ xH)z3 jM==t xu h=ql(~U(je)jS h==K){zm=K+1;I X;} zm xg zm,h q7;id z8=h;je|=1<<h;xD=t;j<=q4 xP order xe[h]=x;drop[q4]|=1<<h;} qU xp=je;je^=drop xp;}z3 xi>qn||!zm xd ll lower=Cbase;xz xD xr j<i xP{ F u=xS o*V xe.p,v=V xe.o*xS p;F qK=(zH xR||xS r<=V xe.l)?u:(zH xe z4||V xe.r<=xS l)?v:xc u,v); lower+=qK;regret xR xg 0,u-qK);regret xe z4 xg 0,v-qK xk z3 lower>B xd Z F qj=1<<zm,qR=zm/2,lo=1<<qR,hi=qj>>qR;F frequency[K xN={},jm q2 done xb jQ key(qj);xB<qj xP key xe=frequency[__builtin_popcount(j)]++;xE){ done+=__builtin_popcount(drop xp);zf xp=jm;jm+=frequency[t-done];}z3 xi>qn xd qD ll inf=1LL<<61;x5 qJ char>history(jm); x5 ll>qS[]={x5 ll>(qj,inf),x5 ll>(qj,inf)};jQ zy[2]; qS q5 q5=lower;zy q5 x2 0);xE xL xi>qn xd F a=(t-1)&1,b=1-a;zy q9 q1 ll constant[K]xG h xb h<zm xa h)z3 qU xp>>h&1){xq order xp[h],q xb xO z3 xK r>=t)q|=1<<id xo;pred xp[h]=q;ll z xb xD jH z3 V xe.r>=t)z+=regret z8 xe;
constant[h]=z;xD xr j<lo xP tab[h]q5 xe=tab[h]q5[j&(j-1)]+at(t,h,ql(j)); xD xr j<hi xP tab[h][1]xe=tab[h][1][j&(j-1)]+at(t,h,qR+ql(j)xk z1 s:zy[a]){ xI(++zc&8191)&&xi>qn xd ll qr=qS[a][s];qS[a][s]=inf; F qB=qU xp&~s,must=qB&drop xp xC must xL must&(must-1))Y;qB=must;}jO qB){ F h=ql(qB);qB&=qB-1 xC pred xp[h]&~s)Y;F qt=(s|(1<<h))&~drop xp xa arcs; ll v=qr+constant[h]-tab[h]q5[s&(lo-1)]-tab[h][1][s>>qR]xC v>B){++cuts;Y;}z3 v>=qS q9[qt])Y; z3 qS q9[qt]==inf)zy q9 x2 qt);qS q9[qt]=v;history[zf xp+key[qt]]=h xt z3 zy q9.jj()xd}zF q=qs;F s xb xA=n;i;--i xu h=history[zf z4+key[s]]; q xM=order z4[h];s=(s|drop z4)^(1<<h xk q.zK xn z3 s||q.c!=qS[n&1]q5||q.c>B xd F zp xF; xz{xq q xM xC!x||x>n||zp z8||jM>i||q4<i xd xO xI zp xo xd zp z8=i;}qs=q;zE xn xX}qv zq(x9 xI tighten(qn))I;qs=qF;tiled(qn jS!qC)solve(qn xk}J zZ xf; qv construct(J noise,qh iso=X xu cnt xJ rem xF;J pri xf;ll O xJ P xf;xA=n-1;i>=0;--i){ xq top z4;O z8=z7 o;P z8=z7 p;cnt z8=z7 pre xj;qg&s=z7 suc; z3 s xj>1)sort(s xU,s x7,[&](F i,F j){I O z4*P xe<O xe*P z4;}); z1 y:s)z3 xK pre xj==1&&O z8*P xo>O xo*P z8){O z8+=O xo;P z8+=P xo;} zZ z8=pri z8=5.*P z8/(O z8+5.*P z8)+noise*(uni()-.5 jS iso)pri z8=Density::pr z8+noise*(uni()-.5);rem z8=dl z8;} xE xu zd=t,q xb jO zd<n&&(q+=rem[zd])<zd-t q7++zd;J key=-1.e80;F x xb xD jH xI cnt xe&&V xe.l<=t&&V xe.r<=zd&&pri xe>key){x=j;key=pri xe;}
#line 120 "LR.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
F ix xJ po xJ pp xJ jB xJ jc xf;F sl xJ sr xf;Edge lost xf;F tmp xf;qf F le(F x){ F v=jB z8 xC v)I v;v=jM xG y:z7 pre)v xg v,ix xo q7;I jB z8=v;}qf F ri(F x){ F v=jc z8 xC v)I v;v=q4 xG y:z7 suc)v xV v,ix xo-1);I jc z8=v;} qf qv jD(F l,F r,qh zk=X xu*a=xs;xA=l;i<=r z9{ xq a z4;Node&h=V z8;ix z8=i;po x0 po x1+h.o;pp x0 pp x1+h.p;sl x0 i-h.l;sr x0 h.r-i;lost x1=E[a x1]z8; xI zk){z1 u:h.pre)jc xW xb z1 u:h.suc)jB xW xb}}lost[r]=E[a[r]][a[r xN];}qv zk(){ zO(jB,0,zb jB);zO(jc,0,zb jc);jD(1,n,qu xk qf qh shift(F b,F c,F d){xI d)xX F*z=d>0?sr:sl;F h=abs(d); xD=b+1;j<=c xP z3 z xe<h xd xX}qf qh fwd(F a,F b,F d){ z3 b==a q7 I ri(xl b])>=d;xA=b;i>a;--i xL sr z4<d-b xd xD:V x4.suc)z3 ix xe>b&&ix xe<=d xd}xX}qf qh rev(F a,F c,F d){ z3 c+1==d)I le(xl d])<=a+1;xA=c+1;i<=d z9{z3 sl z4<c-a xd xD:V x4.pre)z3 ix xe>a&&ix xe<=c xd}xX}qo Move{F a,b,c,d;ll dc;Edge dx; qf qh ok()Z{z3 b==c xL b-a<=d-c)I fwd(a,b,d)&&shift(c,d,a-b);I rev(a,c,d)&&shift(a,b,d-c xk I fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)xk qf qv eval(xu*p=xs xC b==c){ dx=E[p[a]][p[b xN]+E[p q9][p[d xN]+E[p[d]][p[a xN]-lost[a]-lost q9-lost[d]; dc=jP po[d]-po q9)*(pp q9-pp[a])-jP po q9-po[a])*(pp[d]-pp q9 xk qx{ dx=E[p[a]][p[c xN]+E[p[d]][p[b xN]+E[p[c]][p[a xN]+E[p q9][p[d xN]-lost[a]-lost q9-lost[c]-lost[d]; dc=jP po[d]-po q9)*(pp q9-pp[a])-jP po q9-po[a])*(pp[d]-pp q9) +jP po[d]-po[c])*(pp[c]-pp q9)-jP po[c]-po q9)*(pp[d]-pp[c]xk}qf qv apply(xu*p=xs;xq b-a,y=c-b,z=d-c;
xI y xL x<=z){zz(tmp,p+a jJ x*4);memmove(p+a jJ p+b jJ z*4);zz(p+a+z jJ tmp,x*4 xk qx{zz(tmp,p+b jJ z*4);memmove(p+a+z jJ p+a jJ x*4);zz(p+a jJ tmp,z*4 xk}qx z3 x==z){ jT<=x z9 swap(p[a+i],p[c+i]xk qx{ zz(tmp,p+a jJ x*4);zz(tmp+x,p+c jJ z*4);memmove(p+a+z jJ p+b jJ y*4); zz(p+a jJ tmp+x,z*4);zz(p+c+z-x jJ tmp,x*4 xk qs.g+=dx.g;qs.e+=dx.e;qs.c+=dc xC y&&x==z){ F u=po q9,v=pp q9;jD(a jJ b);u=po q9-u;v=pp q9-v xG k=b+1;k<=c xa k){po xv+=u;pp xv+=v;}jD(c jJ d); }qx jD(a jJ d xk};J qa xr F topK xJ nbr xf xf;qv lists(J qQ){J s q2 s2 xb F qc xb xz{qg h xZ j){I E xR.g-qQ*jI E xR.e;};F t xb xD jH z3 i!=j&&!anc xR&&xS l+1<=V xe.r&&V xe.l<=xS r q7{ z3 zH xR&&(zH z4&anc xe).any())Y;nbr z4[t q3 j;s+=h(j);s2+=h(j)*h(j)xa qc;} sort(nbr z4,nbr z4+t,[&](F x,F y){I h(x)>h(y xk);topK x0 t;} z3 qc)qa xg 50.,sqrt(xh 0.,s2/qc-(s/qc)*(s/qc)))xk qf F drawSpan(F h xu t=rng()&7; z3 t<2)I h xC t<5)I xc h,12 jS t==5)I xc h,4);I 1+qT(h xk qf F length(){I 1+ql((rng()&0x3fff)|0x4000 xk qf qh suggest(Move&u,F kind){ F i=1+qT(n),x=xs z4 xC kind<4){qh dir=rng()&1;F h=dir?ri(x)-i:i-le(x jS h<1 xd F j=1+qT(drawSpan(h)jS dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qx{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}z3 kind>=2&&j>1){ z3 dir)u.c=u.d-1;qx u.b=u.a+1 xt qx z3 kind<8 xL i==n xd F j=i+1+qT(drawSpan(n-i));u.a=i-1;u.d=j; z3 kind<6 xL rng()&1)u.c=u.b xV i+length()-1,j-1);qx u.b=u.c xg i,j-length()xk qx{ F l=length(),r=(rng()&1)?l:length xn z3 l+r>j-i+1 xd u.b=u.a+l;u.c=u.d-r xt qx{
F k=topK z8 xC!k xd F v=nbr z8[qT(xc k,8+qT(48)))];F j=ix[v]xC i+1==j xd F t=length xn z3 i+1<j xL rng()&1){u.a=i;u.b=u.c=j-1;u.d xV n,j+t-1 xk qx{u.a xg 0,i-t);u.b=u.c=i;u.d=j-1 xt qx{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?xc i-1,j+t-1):xh j,i-t xk}xX}ll tries q2 legal q2 applied xb J logt[65536];qv anneal(J qI,J stop,qh qS){xI(stop>qI))I; J initial=qS?2.5e8:qa*.65;J terminal=qS?4e4:qa*.038 xG batch xb xa batch){ J f=(xi-qI)/(stop-qI jS!(f<1.)x3 J T=initial*pow(terminal/initial,f)xG k xb k<4096 xa k){ Move v xa tries xC!suggest(v,qT(qS?8:12))||!v.ok())Y xa legal;v.eval xn xI qS&&qs.c+v.dc>B)Y; J diff=qS?-J(v.dc):v.dx.g-xh qs.g,1000)*(jI v.dx.e+v.dc*invB); z3 diff<0&&diff<T*logt[rng()&65535])Y;v.apply()xa applied;zE xn z3 qS&&qC)I xt} alignas(64)F W xf xJ oldW xf;J qQ;qe Mast{F lo xJ hi xJ k0 xJ qM xf xf;ll y0 xf xf;qv load(){ z1 x xr x<=n;x++xu a q2 b xb ll z xb jT<=n;i++)z3 i!=x xu c=xS o*z7 p,d=z7 o*xS p; z3 anc z8 z4||xS r<=jM){++a;}qx xI zH z8 z4&&q4>xS l){qM z8[b q3 c-d;z+=xh 0,d-c xk} k0 z8=a;jK xg a,jM-1);q6 xV a+b,q4-1);sort(qM z8,qM z8+b);y0 z8[a]=z; z1 t xb t<b;t++)y0 z8[a+t xN=y0 z8[a+t]+qM z8 xp xt ll cone(F x,F y){ F a xg jK,lo xo-1),b xV q6,hi xo-1 jS a>b)I 1LL<<55;jO a<b xu t=(a+b)/2; z3 qM z8[t-k0 z8]+qM xo[t+1-k0 xo]<0)a=t+1;qx b=t;} F d=zH x6||q4<=xK l?0:xh 0,z7 o*xK p-xK o*z7 p);I max<ll>(d,y0 z8[a]+y0 xo[a xN-d xk} F wk xf xf;qv initW(){qQ xg qs.g,1);F u xF,v xF;static qh good xf xf; xH)z1 t xb t<topK z8 xa t)good z8[nbr z8 xp]=qu;
z1 x xb x z6 x)z1 y xb y z6 y)W x6=E x6.g-lround(jI qQ*E x6.e);Mast::load xn z1 x xr x<=n;x++)xB<topK z8;j++xu y=nbr z8 xe; wk x6=lround(xc qa*.47,Mast::cone(x,y)*(qQ*invB*.22)));W x6-=wk x6;}z1 it xb it<3 xa it){ xH xu a xJ t xb z1 y xr y z6 y)z3 good x6)a[t q3 W x6-v xo; z3 t xu h xV 3,(t-1)/5);zi(a,a+h,a+t,greater<F>());u z8=a[h]xt z1 y xr y z6 y xu a xJ t xb xH)z3 good x6)a[t q3 W x6-u z8; z3 t xu h xV 3,(t-1)/5);zi(a,a+h,a+t,greater<F>());v xo=a[h]xt}u q5=-accumulate(v jJ v+n jJ 0)/n; v q5=-accumulate(u jJ u+n jJ 0)/n xG x xb x z6 x)z1 y xb y z6 y)W x6-=u z8+v xo-wk x6;} alignas(64)jz noise[8192];qf J jitter(){uint32_t u=rng(),j=u&4095 xC j==4095)j=4096+((u>>12)&4095); I noise xe;}long long chains,steps,imps,zh;F spanCap[11]xJ maxspan=760,swapprob=97,full xr
#define Ck(a) oldW[p[a]]
qv initSpan(){z1 h xb h<=10 xa h)xH)spanCap[h]z8=h==10?n:xc n,2+F(maxspan*(.22+h*.17)/x)xk F arcMode=1,arcGate=645,zw q2 arcExact=5;J arcMin=.16,arcMax=.395;ll arcCalls q2 arcPairs q2 arcWould xb qo Arm{F floor xJ qt xJ mid xJ ok xf;}armF,armR;qe Pend{F zC=7,span=99,capacity=3; J weight=.85,minimum=.10,margin=0.,jf=.95;ll enqueued,promoted,held,cut,records;qo Hold{ F qc q2 x[3],y[3];F pos(F j=0)Z{I j>=qc?-1:ix[x xe];} F debt(F j=0)Z{I j>=qc?0:xh 0,-W[x xe][y xe]xk J rebate()Z{ qg v xZ i){I zG(debt(i)-minimum*qa,0.,jf*qa xk;I weight*v(0 xk qh apply(Z Move&q,F&p xu*a=xs;F r[7],m q2 zj=-1;qg key xZ j){I oldW[a xe];}; xx qc z9{F z=ix[x z4]xC a[z xN==y z4){++held;r[m q3 z xC zj<0)zj=z;}qx++cut;} qh jg=zj>=0&&key(zj)+margin*qa<xc 0,key(p)jS jg){++promoted;p=zj;} r[m q3 q.a;r[m q3 q.d;r[m q3 q.a+q.d-q.b xC q.b!=q.c)r[m q3 q.a+q.d-q.c;qc xb xx m z9{ F z=r z4,v=key(z jS z==p||v>=-minimum*qa)Y;F j=qc xC j==capacity&&oldW[x jL]<=v)Y; z3 j==capacity)--j;qx++qc;jO j&&oldW[x jL]>v){x xe=x jL;y xe=y jL;--j;}x xe=a[z];y xe=a[z xN xa enqueued; }I jg xt;}qe qm{qD F S=1<<23;F now,quota[2]={51,51},jv[2]; J toll[2]={.30,.08};qf F code(F x){I(S/2-x)>>23;}qf F age(F i){I i!=now;} qf F lift(F&a,F&b,F&c,F&d,F m xu r=code(m),qU=age(r jS!jv[qU])I-1; z3 m==a)a+=r*S;qx z3 m==b)b+=r*S;qx z3 m==c)c+=r*S;qx d+=r*S;I qU;}qo Entry{F*where,qG;}; qo Book{Entry a[512];F je xb qv mark(F&x,F d){a[je q3{&x,x};x+=d;}qv undo(F b=0){
jO je>b){qg[p,v]=a[--je];*p=v xt qv post(F&x xL x<-S/2 xu r=code(x),k=age(r); mark(x,r*S);mark(jv xv,-1 xk}};}qo Repair{F f[3],g[3],owed;J jx=0.,jw=0.,low,cap;qh qN; qv prepare(Z jN Hold&wait,qh two,F k=0){ owed=wait.qc;xx 3 z9{f x0 wait.pos(i);g z4 xV 250000,wait.debt(i)xk qN=(jN zC&2)&&(jN span<0?owed||k<-1-jN span:k<jN span);jw=two?jN weight:0.; low=jN minimum*qa;cap=jN jf*qa; jx=beta*xh g q5+jw*zG(g[1]-low,0.,cap),jw*cap)+.01;} qf J add(F a,F b,F c,F d,F x,F y,F z,F t=0 xu zj[2]={},s xb xx owed&&s<2 z9{ F h=f z4 xC h!=a&&h!=b&&h!=c&&h!=d)zj[s q3 g z4;}F j xV x,y),k xV z,t),l xg j,k),m xV xh x,y),xh z,t)); F one=zG(-xc j,k),0,250000),two=zG(-xc l,m),0,250000);F p xg{two,xc zj q5,one),zj[1]}); I beta*(xh 0,zj q5-one)+jw*zG(p-low,0.,cap)xk F qw;J beta,temp,coeff; J qO,qV;Move zo,jn;F qt,zu;qf qv offer(J h,F a,F b,F c,F d,F nx){ z3 h>qO){qV=qO;jn=zo;zu=qt;qO=h;zo.a=a;zo.b=b;zo.c=c;zo.d=d;qt=nx;}qx{ qV=h;jn.a=a;jn.b=b;jn.c=c;jn.d=d;zu=nx xt template<qh reverse>qf qv jd(F a,F b,F d){++zh;F*p=xs; xq W[p[a]][p[b xN],y=W[p q9][p[d xN],z=W[p[d]][p[a xN];F zl xV x,xc y,z)),zD=-1 xC zl<-x8 S/2){ F zero xb zD=x8 lift(x,y,z,zero,zl);zl xV x,xc y,z)jS zD<0||zl<-x8 S/2)I;} ll dc=jP po[d]-po q9)*(pp q9-pp[a])-jP po q9-po[a])*(pp[d]-pp q9 jS qs.c+dc>B)I; J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*xh-250000,xc 0,zl))-coeff*dc+temp*jitter xn z3 zD>=0)h-=x8 toll[zD]*qa xC qN&&h>qV-jx)h+=add(a,b,b,d,x,y,z);
z3 h>qV)offer(h,a,b,b,d,zl==x?a:zl==y?d:a+d-b xk template<qh reverse>qf qv doSwap(F i,F j){ ++zh;F*p=xs;xq W[p x1][p xe],y=W[p xe][p[i xN];F z=W[p jL][p z4],t=W[p z4][p[j xN]; F zl xV xc x,y),xc z,t)),zD=-1 xC zl<-x8 S/2){zD=x8 lift(x,y,z,t,zl); zl xV xc x,y),xc z,t)jS zD<0||zl<-x8 S/2)I;} ll dc=jP po xe-po z4)*(pp z4-pp x1)-jP po z4-po x1)*(pp xe-pp z4) +jP po xe-po jL)*(pp jL-pp z4)-jP po jL-po z4)*(pp xe-pp jL jS qs.c+dc>B)I; J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*xh-250000,xc 0,zl))-coeff*dc+temp*jitter xn z3 zD>=0)h-=x8 toll[zD]*qa xC qN&&h>qV-jx)h+=add(i-1,i,j-1,j,x,y,z,t); z3 h>qV)offer(h,i-1,i,j-1,j,zl==x?i-1:zl==y?i:zl==z?j-1:j xk template<F zI>qf F flank(Arm&f,Z F*zd,F tau){ Z xq zI>0?qw:n-qw,zx=n-x;F*p=xs;F room xJ block xJ stack xJ in xf;F troom=n,flat=n,mid=n; z1 t xr t<=zx xa t xu i=x+t,j=zI>0?i:n+1-i;F a=zI>0?i:n-i,b=qw; F ju=zI>0?W[p q9][p[a xN]:W[p[a]][p[b xN];F jp=zI>0?W[p[a]][p[b xN]:W[p q9][p[a xN]; f.ok xp=ju-(oldW[p[a]]/2)>=tau;in xp=jp-(oldW[p[a]]/2)>=tau;F jA=zI>0?sl xe:sr xe,jl=zI>0?sr xe:sl xe; room xp=troom xV troom,jl);f.floor xp=flat xV flat,jA);F z=jA xG y:(zI>0?V[p xe].pre:V[p xe].suc)){ F s=(zI>0?ix xo:n+1-ix xo)-x xC s>0)z xV z,s-1);qx z3 zI<0)mid xV mid,-s xk block xp=z; z3 zI<0)f.mid xp xV mid,flat xk F top q2 take=zx jJ qt=zx jJ qc xb F follow xf xG t=zx;t>=1;--t){ f.qt xp=qt xC f.ok xp)qt=t;follow xp=take xC in xp)take=t;}f.qt q5=qt xG t=zx-1;t>=1;--t){
z3 block[t xN<t)stack[top q3 t+1;jO top&&block[stack[top xw]>=t)--top; F qn xV t+xc room xp,zd xp),top?stack[top xw-1:zx);qc+=qn-t xC f.ok xp){ z3 zI>0)z1 u=t+1;u<=qn xa u)jd<X>(qw,qw+t,qw+u); qx z1 u=t+1;u<=qn xa u)jd<qu>(qw-u,qw-t,qw xk qx{ z3 zI>0)z1 u=follow xp;u<=qn;u=follow xW)jd<X>(qw,qw+t,qw+u); qx z1 u=follow xp;u<=qn;u=follow xW)jd<qu>(qw-u,qw-t,qw xk}I qc;} qf qv filtered(Z F*zd xu tau=F(-qa*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qG=zh;F qc=flank<1>(armF,zd,tau);qc+=flank<-1>(armR,zd,tau);F cap=n-qw; z1 t xr t<=qw xa t){cap xV cap,armR.mid xp);jO cap&&armF.floor[cap]<t)--cap xC!cap x3 F qn xV zd xp,cap);qc+=qn xC armR.ok xp){z1 u xr u<=qn xa u)jd<X>(qw-t,qw,qw+u xk qx z1 u=armF.qt q5;u<=qn;u=armF.qt xW)jd<X>(qw-t,qw,qw+u xk zw=(zw*15+qc)/16;arcPairs+=zh-qG;arcWould+=qc;}qv scan(){qV=qO=-1e100; Z F*zd=spanCap[qT(1000)<full?10:qT(10)];Z xq qw;F*p=xs xC qT(100)<swapprob){ xA xg 1,x);i<=xc x jJ n)z9{F l=le(p z4),r=ri(p z4);xD=l;j<=r xP{ z3 j<i-1 xL ri(p xe)<i)Y;doSwap<qu>(j,i xk z3 j>i+1 xL le(p xe)>i)Y;doSwap<X>(i,j xk}}} z3 arcMode==2||(arcMode&&zw>=arcGate&&qT(100)>=arcExact)){filtered(zd);I;}ll zM=zh;F cap=n; z1 b=x+1;b<n xa b){cap xV cap,sr q9 jS!cap x3 F qn xV b+xc cap,zd[b-x]),n); z3 le(p[b xN)>x q7 Y;jd<X>(x,b,b q7 xG d=b+2;d<=qn xa d xL sl[d]<b-x x3 qh bad=X; xD:V[p[d]].pre)z3 ix xe>x&&ix xe<=b){bad=qu;qk;}z3 bad x3 jd<X>(x,b,d xk}cap=n; z1 b=x-1;b>0;--b){cap xV cap,sl[b xN jS!cap x3 F beg xg b-xc cap,zd[x-b]),0 jS ri(p q9)<x)Y;
jd<qu>(b-1,b,x)xG a=b-2;a>=beg;--a xL sr[a xN<x-b x3 qh bad=X; xD:V[p[a xN].suc)z3 ix xe>b&&ix xe<=x){bad=qu;qk;}z3 bad x3 jd<qu>(a,b,x xk}cap=n; z1 a=x-1;a>=0;--a){cap xV cap,sr[a xN);xD:V[p[a xN].suc)z3 ix xe>x)cap xV cap,ix xe-x-1 jS!cap x3 F qn xV n,x+xc cap,zd[x-a]))xG d=x+1;d<=qn xa d xL sl[d]<x-a x3 jd<X>(a,x,d xk} zw=(15*zw+F(zh-zM))/16 xt;F widthChord=36,probChord=9,topChord=6; ll chordWins q2 chordReps q2 chordPairs xb F jr=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qh cross(Repair&f,Z Move*zq=nullptr){Z xq D>0?f.qw:n-f.qw;F*p=xs; qg qU=[](F i){I D>0?i:n+1-i;};qg node xZ i){I p[qU(i)];}; qg qQ xZ i,F j){I D>0?W[p z4][p[j xN]:W[p[n-j]][p[n-i xN];}; qg rm=[](F i){I D>0?sr z4:sl[n+1-i];};qg lm=[](F i){I D>0?sl z4:sr[n+1-i];}; qo Chord{F a,c,v,w;J key;};Chord list[10];F qc xb qg top xZ a,F c){xI rm(a q7)I; z3 D>0?le(p[c xN)>a+1:ri(p[n-c])<n-a)I;F v=qQ(a,c),w=qQ(c,a jS zq xu zl xV v,w); z3 zl>=-x8 S/2||x8 code(zl)!=x8 now||!x8 jv q5)I; zl==v?v+=x8 now*x8 S:w+=x8 now*x8 S xC xc v,w)<-x8 S/2)I; list[qc q3{a,c,v,w,0.};I;}z3 xc v,w)<-x8 S/2)I; J key=v+w-qQ(a,a)-qQ(c,c)-f.beta*xc 0,xc v,w))*.83+f.temp*jitter xn z3 qc==topChord&&key<=list[qc xw.key)I;F idx=qc<topChord?qc++:qc-1; jO idx&&list[idx xw.key<key){list[idx]=list[idx xw;--idx;}list[idx]={a,c,v,w,key};}xC zq){++ropen; F h[]={zq->a,zq->a+zq->d-zq->b,zq->d};xB<3 xP z1 k=j+1;k<3 xa k){ F a=D>0?h xe:n-h xv,c=D>0?h xv:n-h xe xC(jr==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c xk}qx z3 x<n){
z1 c=x+2;c<n xa c)top(x,c)xG a xb a<x-1 xa a)top(a,x xk F ml xJ mr xf;qh won=X xG u xb u<qc xa u){ ++chordReps;qg[a,c,v,w,ignore]=list xW;F len=c-a,umax=a,hi=c xG d=c+1;d<=xc n,c+widthChord)xa d){ z3 lm(d)<len x3 qh bad=X xC d>c q7 z1 y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qU(ix xo jS t>a&&t<=c){bad=qu;qk xt z3 bad x3 hi=d;}z3 hi==c)Y;ml[c]=mr[c]=n; xA=c-1;i>a;--i){ml z4 xV ml[i xN,lm(i q7);mr z4 xV mr[i xN,rm(i q7 xk F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; z1 b=a+1;b<=xc c-1,a+widthChord)xa b){lim xV lim,rm(b)jS!lim x3 z1 y:(D>0?V[node(b)].suc:V[node(b)].pre)xu t=qU(ix xo jS t<=c)umax xg umax,t xk z3 umax>b)Y; F qn xV{hi,b+lim,b+len+mr q9})xG d xg c jJ b+len-ml q9);d<=qn xa d xL b==a+1&&d==c q7 Y; ++chordPairs;rpairs+=zq!=nullptr;F oy=D>0?po[d]-po q9:po[n-b]-po[n-d];F py=D>0?pp[d]-pp q9:pp[n-b]-pp[n-d]; ll dc=D*(jP px)*oy-jP ox)*py jS qs.c+dc>B)Y;F m=qQ(b,d),t=qQ(d,b); F zl xV xc v,w),xc m,t)jS zl<-x8 S/2)Y; J z=v+w+m+t-qQ(a,a)-qQ(b,b)-qQ(c,c)-qQ(d,d)-f.coeff*dc-f.beta*xh-250000,xc zl,0))+f.temp*jitter xn z3 zq){++rok;z-=x8 toll q5*qa;} z3 f.qN&&z>f.qO-f.jx)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t jS z>f.qO){ f.jn=f.zo;f.zu=f.qt;f.qV=f.qO;f.qO=z;won=qu; z3 D>0){f.zo.a=a;f.zo.b=b;f.zo.c=c;f.zo.d=d;}qx{f.zo.a=n-d;f.zo.b=n-c;f.zo.c=n-b;f.zo.d=n-a;} F where=zl==v?a:zl==w?a+d-b:zl==m?d:a+d-c;f.qt=D>0?where:n-where xt}}z3 zq&&won)++rhits;I won;}
qe Learn{J out xJ in xJ err xb ll samples q2 refreshed xb qo Note{F x,y,w;J qr;}; Note notes[128];F qc q2 every=2100,zx xb F prior xf xJ blend xr J rho=.039,zt=.1,debt=.25,ridge=.03; qv init(){xA=0 z5 zz(prior z4,W z4,zb W z4 xk qv sample(F k,J qr){ xq xl k],y=xl k xN;notes[qc q3{x,y,prior x6,qr};}qv finish(qh truncated){ J jo=notes[qc xw.qr;xA=qc-1;i>=0;--i){qg[x,y,w,qr]=notes z4 xC i+1<qc||!truncated){ J gap=(jo-qr)*qQ;J estimate=(-w+out z8+in xo jS estimate>zt*qa){ J e=zG(gap-estimate,-qa,qa)xa samples;err+=abs(e); out z8=zG((1.-rho*ridge)*out z8+rho*e,-debt*qa,debt*qa); in xo=zG((1.-rho*ridge)*in xo+rho*e,-debt*qa,debt*qa xk}jo xg jo,qr xk qc xb} qv sync(xL steps-zx<every)I xa refreshed;zx=steps; F x xJ y xf;xA=0 z5 x x0 F(out z4),y x0 F(in z4); xA=0 z5 xB z6 j)W xR=prior xR-x z4-y xe; F*p=xs;xA=0 z5 oldW[p z4]=W[p z4][p[i xN]xt qe Flux{ qD F CAP=4096,ITEM=CAP*4,HASH=8192;zB U=uint64_t;qo Mask{U a[8]{}; qv set(F i){a[i>>6]|=U(1)<<(i&63 xk qv del(F i){a[i>>6]&=~(U(1)<<(i&63)xk qh has(F i)Z{I(a[i>>6]>>(i&63))&1;}qh zN(Z Mask&b)Z{ U v xb xB<8 xP v|=a xe&b.a xe;I v!=0 xt;qo zP{Mask qL,qY;U pre[16],zn;F d,jp,alt; qh anchor;};qo zv{ll dc;J val;jz zp;F zj,group,k,qt;};zP GA[CAP],GB[CAP]; zv pool[ITEM],zy[CAP];F links xf[CAP],qU[HASH],jk,groups;Mask need xJ za xJ due xJ cand xf; F succ xf xJ cnt xf;U token xJ op xJ table[64][256]; J w xf xJ arc xJ mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qh rev;
F js=7,sequence xb J zW q2 freedom=89;J je=0.,late=.862; F beam=640,radius=120,zd=12,preserve xr qf F rk(F x){I rev&&x?n+1-x:x;} ll trials q2 joined q2 scans q2 survive q2 jh q2 wins xb J tangent,gain;zF zg; F atB xJ rankB xJ preB xJ sucB xf;qh weighted=X;J share=.285,shift=0.,bval xf;qv zu(){shift=0.; xE){xq zg xm rk(t)],k=rk(ix z8);atB xp=k;rankB xv=t;preB xv=atB[t xw;sucB[atB[t xw]=k;} sucB[atB[n]]xb xA=0 z5{J v xg mean,w z4[sucB z4]);bval x0 v;shift+=share*(v-arc z4 xk} qf J credit(F k,Z Mask&r){xq sucB xv;J a=k==n||r xY k q7?arc xv:mean; J b=!x||r xY x)?bval xv:mean;I a+share*(b-a xk qf F diffB(Z zP&z,F t,F k){ I z.alt+z.qL xY atB xp)-(rankB xv<=t xk qv prepare(xu*p=xs; zP&jE=GA q5;jE={};jE.anchor=qu;jE.jp xb zy q5={0,0.,0.f,0,0,0,-1};groups xr J q=jI xh qs.g,1);coef xg qs.g,1)*invB;mean=0.;U x=1399123439;xA=0 z5{ za x0{};due x0{};need x0{};cand x0{};cnt z4 xb F u=p[rk(i)]; op x0 rev?(U(V xW.o)<<32)+V xW.p:(U(V xW.p)<<32)+V xW.o;x^=x<<13;x^=x>>7;x^=x<<17;token x0 x;xB z6 j){ F v=p[rk(j)];F r=rev?E[v]xW.e:E xW[v].e;w xR=(rev?W[v]xW:W xW[v])+lround(jI qQ*r)-q*r; z3 w xR>=qa*gate||j==i q7 cand z4 xT j xk arc x0 w z4[i==n?0:i xN;mean+=arc z4;} mean=mean/(n q7+impair*qa;zu xn xz{F u=p[rk(i)];Z Node&h=V xW; due[rev?n+1-h.l:h.r]xT i);za[xh rev?n+1-h.r:h.l,i-radius)]xT i);Z qg&pred=rev?h.suc:h.pre; z3 pred.jj())jE.qY xT i)xG v:pred){ F j=rk(ix[v]jS!need z4 xY j)){need z4 xT j);succ xe[cnt xe q3 i xt jE.qL xT i);jE.zn^=token z4;}
zy q5.val=shift-credit(0,jE.qL)xG t=2;t z6 t)z1 q xb q<8 xa q)za xp xm q]|=za[t xw xm q]; U jm xb xD jH{xI(j&31))jE.pre[j/32]=jm;jm+=op xe;} xB<=n/8 xP z1 k xr k<256 xa k xu i=j*8+ql(k);table xe xv=table xe[k&(k-1)]+(i<=n?op z4:0 xk }qf U qG(Z zP&g,F k xu i=k>>5,b=i*4;qJ r=qJ(g.qL xm k>>6]>>(i%2*32))&((1u<<(k&31))-1); I g.pre z4+table q9[r&255]+table[b xN[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qe Fare{ J share=.41,cap=1.25;jz jo xf xf;qv init(){xz{ xq xl rk(i)],r=rev?n+1-jM:q4;ll qK xb z1 t=n;t>=i;--t xL t<r&&!need[t xN xY i)){ qK+=jP F(op z4))*F(op[t xN>>32)-jP F(op z4>>32))*F(op[t xN);qK xg qK,0LL xk qx qK xb jo xp x0 jz(share*xc cap*qa,coef*qK)xk}}qf J subtotal(Z zP&g,F t,F jy){ z3 jy>t)I 0.;J q=0.;xA=jy>>6;i<=(t>>6)z9{ U qR=g.qL xM xC i==t>>6)qR&=~U(0)>>(63-(t&63)); jO qR){q+=jo xp[64*i+qq(qR)];qR&=qR-1 xt I q xt qf jz trim(){ z3 jk<=beam)I-1e30f; zi(pool,pool+beam,pool+jk,[](Z zv&a,Z zv&b){I a.zp>b.zp;});jk=beam; I pool[beam].zp;}qh optimize(x9 J old=qA;prepare xn Fare::init xn zP*qN=GA,*qt=GB; xE xL xQ jk xb jz worst=-1e30f xG g xb g<groups xa g){ xI(g&255)&&xQ zP&z=qN[g]xa scans;F f q2 qE xb xx 8 z9{ U qR=z.qL xM xC!f&&qR)f=i*64+qq(qR);U d=qR&due xp xM xC d){ z3 qE||(d&(d-1))){qE=-1;qk;}qE=i*64+qq(d xk}z3 qE<0)Y; z3 t-f>radius xL qE&&qE!=f)Y;qE=f;}J fare=Fare::subtotal(z,t,f); F d=z.d+z.qL xY t);qg add xZ k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k jS xc nd,bd)>zd)I;
U a=qG(z,k);ll diff=jP F(op xv))*F(a>>32)-jP F(a))*F(op xv>>32);J val=-1e100;F sel=-1; z1 h=z.jp;h>=0;h=zy[h].qt){++joined;J r=zy[h].val+w[zy[h].k]xv xC r>val)val=r,sel=h;} val-=coef*diff xC z.qL xY k-1))val+=(1.-share)*(mean-arc[k xw); F b=preB xv xC z.qL xY b))val+=share*(mean-bval q9 jS t==n)val+=w xv q5-credit(k,z.qL); J env=weighted?nd+share*(bd-nd):J(xc nd,bd)); jz zZ=val+fare-(k<=t?Fare::jo xp xv:0.f)+qa*env*(gamma+quad*env); z3 preserve&&((k==t&&z.anchor)||(k==atB xp&&!z.alt)))zZ=1e30f xC zZ<worst)I; pool[jk q3{zy[sel].dc+diff,val,zZ,sel,g,k,nd}xC jk==ITEM)worst=trim(xk xC qE){ z3 z.qY xY qE)&&za xp xY qE))add(qE xk qx{xx 8 z9{ U qR=z.qY xM&za xp xM xC!qR)Y xC gate>-9.){U can xb z1 h=z.jp;h>=0;h=zy[h].qt)can|=cand[zy[h].k]xM xC i==f/64)can|=U(1)<<(f&63);qR&=can;} jO qR xu k=i*64+qq(qR);qR&=qR-1;add(k xk}}}xI jk xd trim xn survive+=jk; z3 t==n x3 zO(qU,0,zb qU);groups xb z1 h xb h<jk xa h){qg u=pool[h];F k=u.k; links xp[h]=(u.zj<<9)+k;Z zP&z=qN[u.group];Mask r=z.qL;r.del(k); U zn=z.zn^token xv;F idx=zn&(HASH-1);jO qU[idx]){qg&old=qt[qU[idx]xw; z3 old.zn==zn&&!memcmp(&old.qL,&r,zb r)x3 idx=(idx q7&(HASH-1 xk xI qU[idx]){ zP&y=qt[groups];qU[idx]=++groups;y=z;y.zn=zn;y.qL=r;y.alt=diffB(z,t,k); y.d=u.qt;y.jp=-1;y.anchor=!y.d;y.qY.del(k);xx cnt xv z9{ F v=succ xv z4 xC!r.zN(need[v]))y.qY xT v xk xA=(k>>5)+1;i<=n/32 z9 y.pre z4-=op xv;} zP&y=qt[qU[idx]xw;u.qt=y.jp;y.jp=h;u.val-=credit(k,r);zy[h]=u;}swap(qN,qt xk ++jh;tangent=-1e90;F at=-1;
xx jk z9 z3 pool z4.val>tangent&&qs.c+pool z4.dc<=B)tangent=pool z4.val,at=i xC at<0 xd zF trial=qs;trial xm rk(n)]=xl rk(pool[at].k)]; xA=n-1,h=pool[at].zj;i;--i xu z=links z4[h];trial xm rk(i)]=xl rk(z&511)];h=z>>9;}trial.zK xn z3 trial.qr()>qA+1e-14){++wins;qK=trial;qA=trial.qr xn gain+=100.*(exp(qA)-exp(old))/(Q+100000*(n-1)xk xX}qh recorded=X;qv capture(J qH){ xI recorded&&qH>=.25){zg=qK;recorded=qu xt qv final(x9 J qz=xi; z3 qz+.004>=qn)I;qs=qK;zk xn zW=0. xC!recorded)zg=qs;xz{xq xs z4; zW+=xc i-le(x),120)+xc ri(x)-i,120 xk zW*=.5/n xC zW>freedom)I; J stop=qz+(qn-qz)*(zW>53?.55:.92);J factor=sqrt(480./n)*zG(sqrt((stop-qz)/.49),.25,1.1); F zf=zG(F(beam*factor),64,1800),miss xb J pace=0.;xx js z9{J a=xi,jA=stop-a; z3 jA<.004||miss>=3 x3 rev=(i+sequence)&1;qs=qK;zk xn weighted=i>=3;beam=zf xC i>=2){ beam=zG(F(zf*(.72+uni()*.93)),64,2048);radius=43+qT(137);gate=-.95-.55*uni xn gamma=-.038-.14*uni xn impair=-.095-.215*uni xn quad=-.004-.018*uni(xk z3 pace>0 xL jA<pace*74 x3 beam xV beam,F(xc 3000.,jA*.82/pace))xk J mark=qA xC!optimize(stop)x3 J speed=(xi-a)/beam; pace=pace?.4*pace+.6*speed:speed xC qA>mark+1e-14)miss xb qx++miss;}je+=xi-qz xt qe Site{ J qr xJ avg;J bonus(F t){I zG(.83*qr xp,-.65*qa,.65*qa xk qv note(F t,J qt){J y xg 0.,qt)-xh 0,-W[xl t]][xl t xN]); J a=zG(y,-2.*qa,2.*qa);avg+=.0017*(a-avg);qr xp+=.116*(a-avg-qr xp xk}qe qX{ F zC=1,maxBack=5;J margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
qo Pending{Move zX,other;F jq,zf,qc;J zD,alt;qh valid; qv reverse(x8 Book&book){book.undo(zf);F a=zX.a,b=zX.b,c=zX.c,d=zX.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval xn m.apply xn xA:{a,b,c,d})jR; --Learn::qc xt;}F ctrl=7;J heat=.275,gumb=.067,wide=.94;J goal=.47,tmax=.59,targetEnd=.024,cut=.32; J coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;qe Cup{ qD F K=4;F zQ xJ zt xJ zA,nxt xJ target xf xJ degree xf;F q,task[K]xJ qj[K]; qh augment(F i){z1 k xb k<degree z4 xa k xu j=target z4 xv xC zt xe==zA)Y; xI zQ xe){zQ xe=i;I qu xt z1 k xb k<degree z4 xa k xu j=target z4 xv xC zt xe==zA)Y; zt xe=zA xC augment(zQ xe)){zQ xe=i;I qu xt I X;}qh cover(qh){xz{ zQ x0 nxt x0 degree z4 xb xD=i+1;j z6 j){ xq xs z4,y=xs xe xC zH x6||q4<=xK l)target z4[degree z4 q3 j xt xA=n;i;--i){++zA;augment(i xk q xb xz z3 zQ z4)nxt[zQ z4]=i;qx++q; z3 q>K||q<2 xd q xb xz xI zQ z4){qj[q]xb xD=i;j;j=nxt xe)task[q][++qj[q]]=xs xe xa q;}I qu xt qe Loom{zB Byte=qJ char;qD J neg=-1e90;qD F cap=80000000; F d[4],x[4]xJ ch xJ r xJ O[4]xJ P[4]xJ lo[4]xJ hi[4]xf; F dep[4][4]xJ qI[4]xJ finish[4]xJ beg xJ L xJ H xf; F bot xf xJ top xf xJ zA xf xJ rank0 xJ jA[4][4]xJ jl[4][4]xf;qo Arena{F r q2 m q2 c xb unique_ptr<J[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>zS;qv reserve(F a,F b,F t){ z3 r<a)buf.zk(),buf.zk(new J[r=a]jS m<b)addr.zk(),addr.zk(new F[m=b]); z3 c<t)zS.zk(),zS.zk(new Byte[c=t]xk}arena;J a xf xJ b xf xJ z xf xJ w xf xJ co;
F why,zc,rows,je;qf J fee(F i,F k,F y){ I co*(jP O z4[d z4]-O z4 xv)*xK p-jP P z4[d z4]-P z4 xv)*xK o xk qv setup(F rad xu id[]={0,1,2,3}; xx Cup::q z9 xB<i xP z3 Cup::qj[id z4]>Cup::qj[id xe])swap(id z4,id xe); xx 4 z9{d x0 i<Cup::q?Cup::qj[id z4]:0 xG u xr u<=d z4 xa u){ F y=x z4 xW=Cup::task[id z4]xW;ch xo=i;r xo=u;O z4 xW=O z4[u xw+xK o;P z4 xW=P z4[u xw+xK p xt xx 4 z9{z1 u xr u<=d z4 xa u xu y=x z4 xW;lo z4 xW xg xK l,lo z4[u xw q7; xB<4 xP dep xR xW=dep xR[u xw xG p:xK pre)dep z4[ch[p]]xW xg dep z4[ch[p]]xW,r[p]xk hi z4[d z4]=n xG u=d z4;u;--u)hi z4[u xw xV V[x z4 xW].r,hi z4 xW)-1;}F m xb xz{ F y=xs z4;rank0 xo=i xC ch xo)beg[++m]=i;}beg[m xN=n+1;xD xr j<4 xa j xu k xb z1 u xb u<=d xe xa u){ z3 u>rad)lo xe xW xg lo xe xW,rank0[x xe[u-rad]]jS u+rad<d xe)hi xe xW xV hi xe xW,rank0[x xe[u+rad xN]-1); jO k<d q5&&dep q5 xe[k xN<=u)++k;qI xe xW=dep xe q5 xW;finish xe xW=k xt jT<4 z9 xD xr j<4 xP z3 i!=j xu a q2 b xb z1 u xb u<=d z4 xa u){ jO a<=d xe&&(hi xe[a]<lo z4 xW||a<dep xR xW))++a;jO b<d xe&&lo xe[b xN<=hi z4 xW&&dep xe z4[b xN<=u)++b; jA xR xW=a;jl xR xW=b xt F l q2 h xb xA xb i<=m z9{jO h<d q5&&lo q5[h xN-h-1<=i)++h; jO l<d q5&&hi q5[l]-l<i)++l;L z4 xg l,beg[xh 0,i-rad)]-i);H z4 xV h,beg[xc m,i+rad)xN-1-i xk J g xg 1,qs.g);co=g*invB;qg qS xZ u,F v){I E xW[v].g-jI g*E xW[v].e;}; z1 v xr v z6 v){J zf=qS(x[ch[v]][r[v]xw,v)xG u xb u z6 u)w xW[v]=qS(u,v)-zf;}
z1 u xb u z6 u)z1 k xb k<=d q5 xa k){a xW xv=w[x q5 xv]xW;b xW xv=w xW[x q5 xv];z xW xv=fee(0,k,u xk} zB D2[[gnu::vector_size(16)]]=J;zB I2[[gnu::vector_size(16)]]=long long; qf D2 load(Z J*p){D2 v;zz(&v,p,16);I v;} qf I2 readTag(Z ll*p){I2 v;zz(&v,p,16);I v;} qf qv store(qv*p,Z qg&v){zz(p,&v,16 xk qf D2 mx(D2 x,D2 y){I x>y?x:y;} J solve(F rad,zF&out,x9 zc=rows=je=why xb xI Cup::cover(X)||Cup::q>4){why=2;I neg;} setup(rad);F K=d q5 jJ A=d[1]jJ B=d[2]jJ C=d[3]jJ sz=B*C*K;arena.reserve(4*sz,A*B*C,xc cap,A*sz)); J*buf=arena.buf.get xn F*addr=arena.addr.get xn Byte*zS=arena.zS.get xn zO(zA,-1,zb zA); F v[4]={},step[]={0,0,C,1}xG&u=v[1];u<A xa u) z1 v2=jA[1][2]xW;v2<=jl[1][2]xW xa v2){v[2]=v2; z1 v3 xg jA[1][3]xW,jA[2][3][v2]),e xV jl[1][3]xW,jl[2][3][v2]);v3<=e xa v3){ xI(rows++&1023)&&xi>=qn){why xr I neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; jT<4 z9{F j=v z4;l xg l,xh qI xR,lo xR-h));p xV p,xc finish xR,hi xR-h)xk z3 l>p)Y xC zc+p-l+1>cap){why=3;I neg;}addr[u*B*C+id]=zc-l;Byte*qW=zS+zc; zc+=p-l+1;ll tag xf;zO(tag+l,0,(p-l q7*zb(ll));J*dst=buf+id*K; F zx[]={0,x[1]xW,x[2][v2],x[3][v3]};jT<4 z9{J*row=dst+i*sz xC!v z4){ fill(row+l,row+p jJ neg jS!h)row q5 xb Y;}F j=v2-(i==2),k=v3-(i==3); z3 zA xe xv!=u-(i==1)){fill(row+l,row+p jJ neg);Y;}F ll xg l,bot xe xv),rr xV p,top xe xv); z3 ll>rr){fill(row+l,row+p jJ neg);Y;}fill(row+l,row+ll,neg);fill(row+rr jJ row+p jJ neg);F y=zx z4;J f xb
z1 c xr c<i xa c)f+=fee(c,v[c],y);J d1=i==1?0:w[zx[1]]xo,d2=i==2?0:w[zx[2]]xo,d3=i==3?0:w[zx[3]]xo; J*src=dst-step z4*K;F k0=ll;z2;k0<rr;k0+=2 xu k=k0; D2 e0=load(src+k)+load(a xo+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z xo+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))xk z1 k=k0;k<=rr xa k){ J e0=src xv+a xo xv,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0 xg e0,e1),p1 xg e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row xv xg p0,p1)+z xo xv+f;tag xv|=t<<(i*2 xk} dst[l]=h?neg:0.;qW q5=tag[l]xG k=l+1;k<=p xa k){ J e0=dst[k xw,e1=dst[sz+k xw+b[zx[1]]xv,e2=dst[2*sz+k xw+b[zx[2]]xv,e3=dst[3*sz+k xw+b[zx[3]]xv; J p0 xg e0,e1),p1 xg e2,e3);qW[k-l]=tag xv|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst xv xg p0,p1 xk++je;zA[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p xt J qK=neg;F h=-1; xx 4 z9 z3 buf[(i q7*sz xw>qK)qK=buf[(i q7*sz xw,h=i xC h<0){why=4;I neg;} xx 4 z9 v x0 d z4;out=qs xG t=n;t;--t xu where=addr[(v[1]*B+v[2])*C+v[3]]+v q5;
#line 475 "LR.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g xg 1,qs.g),real=out.g-qs.g-co*(out.c-qs.c)-g*jI(out.e-qs.e);I real xt qe Loom{ F radius=8,passes,wins,all;J spent,saved;qh small(xu stack[4],c xb xz{ xq qK xM,j xb z2;j<c xa j xu z=stack xe xC zH[z]z8||V[z].r<=jM x3}z3 j==c xL c==4 xd stack[c q3 x xt xX}qv run(x9 J qI=xi xC qI+.01>=qn||!small())I;qs=qK; xI Cup::cover(X))I;F zc xr xx Cup::q z9 zc*=Cup::qj z4+1; F rad=zc<(qn-qI)*25.e6?n:xc n,radius);F miss xb xx 20&&miss<2&&xi+.005<qn z9{zF out; J gain=solve(rad,out,qn-.003 jS why)qk xa passes;all+=rad==n; z3 gain>1.e-8&&out.c<=B&&out.qr()>qA+1.e-13){J old=qA;qs=out;zE()xa wins;miss xb saved+=100.*(exp(qA)-exp(old))/(Q+100000.*(n-1)xk qx{z3 rad==n x3 rad xV n,rad*2)xa miss xt spent=xi-qI xt qe qp{ zB Bits=bitset<N>; qD F W=13,H=4; qo Fixture{F zR xf[H]={},qc xF,lo xF,hi xF;}; qo zv{ll c,ju;F g,r,qW;}; qo Step{F zg;uint16_t item;}; qo Cell{x5 zv>h[H];}; qo Cover{ll o,p;Bits zt;}; F zm,softEdges,ignored,contexts,expanded,jh,accepts,statesUsed,fullLayers,countExtra; F horizonLo xf[H],horizonHi xf[H],extraDrop,arenaMax,arenaCollect; J zD,witness; F mn xf xf; qf J qr(zv a){I(a.g==0&&n>1?-60.:log(J(xh 1,a.g))))-a.c*invB-jI a.r;} qh addSource(Fixture&f,Z zF&zf,Z zF&donor,F cap,x9 F pos xF,windows xF; xE){pos[zf xm t]]=t xG u=f.lo xp;u<=f.hi xp xa u)++windows xW;} Bits zt;x5 x5 F>>ciclos; xE)xI zt xp){ jQ v; xD=t;!zt xe;j=pos[donor.a xe]){zt xT j);v x2 j xk z3 v xj>1)ciclos x2 zo(v)); } qg qS=[&](Z jQ&v xu val xb z1 t:v)val+=abs(t-pos[donor xm t]]);I val;};
sort(ciclos xU,ciclos x7,[&](Z qg&a,Z qg&b){I qS(a)<qS(b xk); z2 Z qg&row:ciclos){ z3 xQ F qM xF;qh room=qu; z1 t:row){xq donor xm t]xC q8>=H){room=X;qk;} z3 t<f.jK){++qM xp;--qM[f.jK];} z3 t>f.q6){++qM[f.q6 xN;--qM[t xN;} } z1 p=1,d xb p<=n&&room xa p){d+=qM[p]xC windows[p]+d>cap)room=X;} xI room){++ignored;Y;} z1 t:row){xq donor xm t],k xb jO k<q8&&f.zR xp xv!=x)++k; z3 k==q8)f.zR xp[q8 q3 x,++softEdges; f.jK xV f.jK,t);f.q6 xg f.q6,t); } z1 p=1,d xb p z6 p){d+=qM[p];windows[p]+=d;} } xX } F relay_proposals,relay_pairs,relay_installed,qZ,relay_partial,relay_dual,relay_overlap; qv longRelayPorts(Fixture&f,Z zF&a,F cap,J qn,F posture){ qo zT{F zM,to,holes;ll c;Edge e;jz zV;}; qo Cue{zT a,b;qh pair;jz zV;}; F O xF,P xF,L xF,R xF,D xF,zm xF,d0 xb xz{Z xq a xM;O x0 O x1+z7 o;P x0 P x1+z7 p; L x0 L x1+(i-1<jM);R x0 R x1+(i+1>q4)xa D[f.jK];--D[f.q6 xN; } xz d0+=D z4,zm x0 d0; Z J G xg 1,a.g),race=G*invB*(posture?.47:1.13),risk=G*.000002; qg los xZ x,F y){qg e=E x6;I e.g-risk*e.e;}; qg arc xZ j){I E[a.a xe][a xm j xN];}; qg build xZ i,F j){ zT u{};u.zM=i;u.to=j;Z xq a xM; Edge port; z3 i<j){ u.holes=L xe-L z4;u.c=jP O xe-O z4)*z7 p-jP z7 o)*(P xe-P z4); u.e=E[a xm i xw][a xm i xN]+E[a.a xe]z8+E z8[a xm j xN]-arc(i-1)-arc(i)-arc(j); port=E[a.a xe]z8;qg e=E z8[a xm j xN]xC e.g-risk*e.e>port.g-risk*port.e)port=e; }qx{ u.holes=R x1-R jL;u.c=jP z7 o)*(P x1-P jL)-jP O x1-O jL)*z7 p; u.e=E[a xm j xw]z8+E z8[a.a xe]+E[a xm i xw][a xm i xN]-arc(j-1)-arc(i-1)-arc(i);
port=E[a xm j xw]z8;qg e=E z8[a.a xe]xC e.g-risk*e.e>port.g-risk*port.e)port=e; } J qj=abs(i-j); u.zV=u.e.g-risk*u.e.e-race*u.c+.72*(port.g-risk*port.e)+135.*xc 138.,qj)-1060.*u.holes; I u; }; x5 zT>qT[2]; qg zp=[](zT a,zT b){I a.zV>b.zV;}; xz{ xI(i&7)&&xi+.005>=qn x3 Z xq a xM,l=jM,r=q4;zT p[2]{{0,0,0,0,{},-1.e30f},{0,0,0,0,{},-1.e30f}}; xD=l;j<=r xP z3 abs(i-j)>=9){ z3(i<j?L xe-L z4:R x1-R jL)>xc 19,abs(i-j)/3))Y; qg q=build(i,j);F zI=i<j; z3 q.zV>p[zI].zV)p[zI]=q; } xB<2 xP z3 p xe.zM)qT xe x2 p xe); } x5 Cue>qY; z1 p xb p<2 xa p){ Z F cp=min<F>(24,qT[p]xj jS cp<F(qT[p]xj))zi(qT[p]xU,qT[p]xU+cp,qT[p]x7,zp); qT[p].resize(cp);sort(qT[p]xU,qT[p]x7,zp);relay_proposals+=cp; z2 qg a:qT[p])qY x2{a,{},X,a.zV}); } z1 zC xb zC<2 xa zC){ z1 iv xb iv<min<F>(12,qT[zC]xj)&&xi+.0017<qn xa iv){ Z qg b=qT[zC][iv];Z F i=b.zM,j=b.to,k=zC?j+1:j-1,x=a xM; z3 k<2||k>=n)Y; x5 Cue>zY; z1 u=(zC?k+9:1);u<=(zC?n:k-9)xa u){ Z F y=a xm u]xC k<xK l||k>xK r||(zC?L xe-L z4+R[u xw-R[k xw:L xv-L xW+R x1-R jL)>16)Y; Z zT other=build(u,k),p0=zC?b:other,q0=zC?other:b; Z F t=p0.to,lead=a xm p0.zM],ju=a xm q0.zM]; z3 los(lead,ju)<36000.)Y; Edge exact=p0.e+q0.e+E[lead][ju]+E[a xm t]][a xm t xN]-E[lead][a xm t xN]-E[a xm t]][ju]; J score=exact.g-risk*exact.e-race*(p0.c+q0.c)+.62*los(lead,ju)+128.*(xc 120,t-p0.zM)+xc 120,q0.zM-t-1)); score-=1060.*(p0.holes+q0.holes); zY x2{p0,q0,qu,jz(score)}); } xI zY.jj()){ qg comp=[](Z Cue&a,Z Cue&b){I a.zV>b.zV;};
F k=min<F>(3,zY xj jS k<F(zY xj))zi(zY xU,zY xU+k,zY x7,comp); xB<k xP qY x2 zY xe),++relay_pairs; } } } sort(qY xU,qY x7,[](qg&a,qg&b){I a.zV>b.zV;}); F jC xF,placed xF,use q2 zY xb qg install=[&](Z Cue&q){ F lo xJ hi xJ qc xF;copy(f.lo,f.lo+n jJ lo);copy(f.hi,f.hi+n jJ hi); x5 pair<F,F>>put;qh eligible=qu;F gaps xb qg zo xZ p,F t,qh headline){ Z xq a xm p]xC t<jM||t>q4 xL headline)eligible=X;qx++gaps;I;} z3 find(f.zR xp,f.zR xp+q8,x)!=f.zR xp+q8||find(put xU,put x7,pair<F,F>{t,x})!=put x7)I; z3 q8+qc xp>=H xL headline)eligible=X;qx++gaps;I;} put.zr(t,x)xa qc xp;jK xV jK,t);q6 xg q6,t); }; qg shape=[&](zT z){ Z F i=z.zM,j=z.to;zo(i,j,qu); z3 i<j)z1 t=i+1;t<=j xa t)zo(t,t-1,X); qx z1 t=j;t<i xa t)zo(t,t jJ X); }; shape(q.a jS q.pair)shape(q.b); xI eligible||put.jj()xd F qM xF; xH){ z3 jK<f.jK)++qM[jK],--qM[f.jK]; z3 q6>f.q6)++qM[f.q6 xN,--qM[q6 xN; } xA=1,z=0 z5{z+=qM z4 xC zm z4+z>cap xd} z2 qg[t,x]:put){f.zR xp[q8 q3 x xa countExtra;} xA=1,z=0 z5{z+=qM z4;zm z4+=z;f.lo x0 lo z4;f.hi x0 hi z4;} relay_partial+=gaps;qZ xg qZ,abs(q.a.zM-q.a.to)); z3 q.pair)qZ xg qZ,abs(q.b.zM-q.b.to)),++relay_dual; ++relay_installed xa use;xX };  z1 zC xb zC<2 xa zC)z2 Z Cue&q:qY){ z3 xi>=qn||use>=8 x3 z3(zC==0&&!q.pair)||(q.pair&&zY>=3)||jC[q.a.zM]>=1||placed[q.a.to]>=2)Y; z3 q.pair&&(jC[q.b.zM]>=1||placed[q.b.to]>=2))Y; z3 install(q)){++jC[q.a.zM]xa placed[q.a.to]xC q.pair)++zY,++jC[q.b.zM],++placed[q.b.to];} } } qh dominates(Z zv&a,Z zv&b){I a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qh above(Z zv&a,Z zv&b,F Lo,F Hi){ z3 dominates(a,b))xX
#ifdef SLOT_CORRIDOR
z3 a.c>b.c xd zB W=__int128_t; Z W loss=W(a.c-b.c)*500000+W(a.r-b.r)*B,scale=W(B)*500000; z3 a.g==b.g)I loss<=0; Z ll s=a.g>b.g?Hi:Lo,x=a.g+s,y=b.g+s; xI x xd xI y)xX Z qh yes=a.g>b.g?2*W(x-y)*scale>=loss*(x+y):W(x-y)*scale>=loss*x; z3 yes)++extraDrop; I yes;
#else
I X;
#endif
} qv add(x5 zv>&a,zv q,F cap,J scale,F actor,x5 Step>&p,F Lo,F Hi){ z2 Z qg&v:a)z3 above(v,q,Lo,Hi))I; jt w xb z2 jt j xb j<a xj xP xI above(q,a xe,Lo,Hi))a[w q3 a xe;a.resize(w);
#ifndef SLOT_ARENA
p x2{q.qW,uint16_t(actor)});q.qW=F(p xj)-1;a x2 q);
#else
a x2 q);
#endif
z3 cap<1||a xj<=jt(2*cap))I; x5 pair<J,F>>xy;x5 zv>b;x5 qJ char>zt(a xj); Z J c=scale*invB,r=scale*.000002; z1 k xb k<5 xa k){ Z J v=k==0?0.52:k==1?1.43:k==2?3.4:1.;Z J s=k==3?2.:k==4?.35:1.;xy q1 xB<F(a xj)xP{qg f=a xe;xy.zr(-(f.g-c*v*f.c-r*s*f.r),j xk sort(xy xU,xy x7);xA q2 x xb i<F(xy xj)&&x<xh 1,cap/5)z9 xI zt[xy z4.qV]){ zt[xy z4.qV]xr b x2 a[xy z4.qV])xa x; } } a.swap(b); }
#ifdef SLOT_ARENA
qh collect(x5 Step>&p,x5 Cell>&a,Z jQ&qN,x9 z3 xi+.003>=qn xd jQ keep(p xj,-1);keep q5 xb z1 m:qN)z2 qg&v:a[m].h)z2 qg u:v){ xD=u.qW;j>0&&keep xe<0;j=p xe.zg)keep xe xb } jt j xr z2 jt i xr i<p xj z9 z3 keep z4==0){qg u=p z4;Z F f=keep[u.zg]xC f<0 xd p xe={f,u.item};keep x0 j++; } z1 m:qN)z2 qg&v:a[m].h)z2 qg&q:v xL keep[q.qW]<0 xd q.qW=keep[q.qW];} p.resize(j)xa arenaCollect;xX }
#endif
qh run(zF&out,Z zF&zf,Z zF&b,Z zF&c,F w,F cap,J qn,F mutant=0){ Z J arrival=xi xC w<2||w>W||qn-arrival<.0048||n<3 xd Fixture f;F zI xF,qU xF,closing xF,lives xF;jQ opens xJ closes xf; xz{Z xq zf xM;f.jK=f.q6=i;f.zR z4 q5=x;f.qc z4 xr} addSource(f,zf,b,w,qn);addSource(f,zf,c,w,qn); z3 mutant>=3&&xi+.030<qn)longRelayPorts(f,zf,w,xc qn-.014,xi+.064),mutant>=4);

F alternatives xb xz{opens[f.lo z4]x2 i);closes[f.hi z4]x2 i);alternatives+=f.qc z4-1;} z3 alternatives<3||qn-xi<.0028 xd
#ifdef SLOT_CORRIDOR
F sumLo q2 sumHi xb z1 h xb h<f.qc[n]xa h)horizonLo[n][h]=horizonHi[n][h]xb z1 t=n-1;t>=1;--t){ F baseLo=INT_MAX,baseHi xb xx q8 z9{ F l=INT_MAX,r xb Z F u=f.zR xp z4; xB<f.qc[t xN xP{Z F e=E xW[f.zR[t xN xe].g;l xV l,e);r xg r,e xk horizonLo xp x0 sumLo+l;horizonHi xp x0 sumHi+r;baseLo xV baseLo,l);baseHi xg baseHi,r); } sumLo+=baseLo;sumHi+=baseHi; }
#endif
F zs q2 qR xb xz{ z1 x:opens z4 xu j=ql((qJ)(zs q7&~(qJ)zs);qU z8=j;zs|=1<<j;qR xg qR,j+1 xk z3 qR>w xd lives x0 zs; z1 x:closes z4)closing z4|=1<<qU z8;zs&=~closing z4; } zm=qR; Z F M=1<<qR;x5 Cell>a(M),b0(M);jQ zL{0},qt,zt(M); x5 Step>qW;qW.reserve(2048);qW x2{-1,0}); ll totalP q2 floor q2 ju xF; xz{ xI(i&7)&&xQ totalP+=xS p;mn z4 z4 xb xD xr j<i xa j xu v xV xS o*V xe.p,V xe.o*xS p);mn xR=mn xe x0 v;ju z4+=v;ju xe+=v;floor+=v;} } Bits closed;ll closedO q2 closedP xb J baseValue xg{zf.qr(),b.qr(),c.qr()}),qK=baseValue;zv ans{}; a q5.h q5 x2{Cbase,floor,Q,0,0});f.qc q5 xr xE){ z3 xi>=qn||qW xj>800000 x3 arenaMax xg arenaMax,F(qW xj));
#ifdef SLOT_ARENA
z3 qW xj>235000&&!collect(qW,a,zL,qn)x3
#endif
z1 x:opens xp)zI[qU z8]=x; z1 p:qt)z2 qg&v:b0[p].h)v q1 qt q1 Z F dro=closing xp;F tick xb z3 t>1&&zL.jj()x3 z1 m:zL){ z3(++tick&7)==0&&(xi>=qn||qW xj>800000)x3 Bits je=closed;ll O=closedO,P=closedP; z1 f=m;f;f&=f-1){xq zI[ql((qJ)f)];je xT x);O+=z7 o;P+=z7 p;} ++contexts; z1 k xb k<q8 xa k){ Z xq f.zR xp xv,bit=1<<qU z8,chosen=m|bit; z3(m&bit)||(chosen&dro)!=dro||(anc z8&~je).any())Y; ll mind=ju z8 xG m0=m;m0;m0&=m0-1)mind-=mn z8[zI[ql((qJ)m0)]]; Z ll fee=O*z7 p,across=(O+z7 o)*(totalP-P-z7 p); Z F j=chosen&~dro xC zt xe!=t){zt xe=t;qt x2 j xk z1 z xb z<f.qc[t xw xa z){ Z qg e=E[f.zR[t xw[z]]z8; z2 Z qg&u:a[m].h[z]){ zv q{u.c+fee,u.ju-mind,u.g+e.g,u.r+e.e,u.qW}; z3 q.c+q.ju+across>B)Y xa expanded; z3 t==n){J v=qr(q jS v>qK+1.e-13){qK=v;qW x2{q.qW,uint16_t(x)});q.qW=F(qW xj)-1;ans=q xa accepts xt qx add(b0 xe.h xv,q,cap,xh{zf.g,b.g,c.g}),x,qW,horizonLo xp xv,horizonHi xp xv); } } } } z3 xi>=qn||qW xj>800000 x3 z3 t==n){++jh;qk;}
#ifdef SLOT_ARENA
z1 m:qt)z1 k xb k<q8 xa k)z2 qg&q:b0[m].h xv){ qW x2{q.qW,uint16_t(f.zR xp xv)});q.qW=F(qW xj)-1; }
#endif
z1 x:closes xp){closed xT x);closedO+=z7 o;closedP+=z7 p;xD jH ju xe-=mn xe z8;} a.swap(b0);zL.swap(qt);statesUsed xg statesUsed,(F)zL xj); } zD+=xi-arrival; z3 qK<=baseValue+1.e-13 xd xA=n,h=ans.qW;i>=1;--i xL h<=0 xd Z qg u=qW[h];out xM=u.item;h=u.zg;} out.zK xn z3 out.c!=ans.c||out.g!=ans.g||out.e!=ans.r||ans.ju||out.c>B xd Bits t;xz{xq out xM xC x<1||x>n||t z8||jM>i||q4<i||(anc z8&~t).any()xd t xT x xk witness=qK-baseValue;xX } } qv chained(J qn xL xi>=qn)I;qs=qK;zk xn initW xn Learn::init xn xx 4096 z9{noise x0-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)xk J qI=xi,blockT=heat*qa;xA=0 z5 jR; F accepted q2 attempt xb ll improves q2 turn q2 stuck q2 same q2 zA xb J now=qI;jO qu){ z3(chains&15)==0||zh-zA>=250000){now=xi;zA=zh;}z3 now>=qn)I; J qH=(now-qI)/(qn-qI);static qh relay=X; xI relay&&qH>.39&&n>=50&&qn-now>.38){ relay=qu;zF q;Z J st=xi;F zm=10; z3 qp::run(q,qK,qK,qK,zm,19,xc qn-.106,st+.214),3)&&q.qr()>qA+1.e-13){ qs=q;zE xn zk xn xB z6 j)oldW[xs xe]=W[xs xe][xl j xN]; } now=xi xC now>=qn)I;qH=(now-qI)/(qn-qI); } Flux::capture(qH jS Flux::js&&qH>=Flux::late){ zF zL=qs;J old=qA;Loom::run(qn);Flux::final(qn);qs=qA>old+1e-12?qK:zL;zk xn xA=0 z5 jR;Flux::js xb now=xi xC now>=qn)I; qH=(now-qI)/(qn-qI xk Repair r{};r.qw=qT(n q7;F tour=(ctrl&2)?qT(tourMax):3; xB<tour xa j xu d=qT(n q7;qg w=[](F k){I W[xl k]][xl k xN];}xC w(d)<w(r.qw))r.qw=d; }++chains;F lo=n,hi xb F depth=(ctrl&2)?dmin+qT(dband):4+qT(14);Move trail[64];
x8 Book book;copy_n(x8 quota,2,x8 jv);qg forbid xZ e){ xq xl e],y=xl e xN;F*p=&W x6;book.mark(*p,-x8 S*(1+x8 now)xk; J T=(ctrl&1)?blockT:qa*(heat*(1.-qH)+.006*qH);zF keep,origin=qs; J orig=qs.qr(),record=qA;J kbest=-1e100;F jg xb qX::Pending qy{}; jN Hold wait{},saved{};qh jG=X,armed=X,had=X,waiting=X,contains=X; qh visited=X,pickedBackup=X xG k xb k<depth xa k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=qa*gumb*(1.-roll*qH)*uni xn r.coeff=qs.g*invB;x8 now=k;r.prepare(wait,k+2<depth,k);r.scan xn z3 k&&jr&&trail[k xw.b==trail[k xw.c&&x8 jv q5&&qT(100)<rescueProb){qg p=&trail[k xw; z3 jr>1){cross<1>(r,p);cross<-1>(r,p xk qx z3 rng()&1)cross<1>(r,p);qx cross<-1>(r,p xk z3 qT(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins xC k)Site::note(r.qw,r.qO); z3 qy.valid){zB qe qX xa offered;J continuation=qy.zD+xh 0.,r.qO); qh back=continuation+margin*qa<qy.alt+Site::bonus(qy.jq jS zC==2)back=back&&k<=2; z3 zC==3)back=back&&qH>.42 xC back){ ++rewound;qy.reverse(book);wait=saved;jG=had;armed=waiting;--k;visited=qu; r.zo=qy.other;r.qt=qy.jq;r.qO=qy.alt;r.qV=-1.e100 xa qy.qc;} qy.valid=X;}z3 r.qO<-1e10 x3 J qG=qs.qr xn F oldSize=book.je;x8 now=k; saved=wait;had=jG;waiting=armed;jG|=armed;Move q=r.zo;trail xv=q;q.eval xn forbid(q.a);forbid(q.b);forbid(q.d jS q.b!=q.c)forbid(q.c);lo xV lo,q.a);hi xg hi,q.d);q.apply()xa steps; qg update xZ i xu&w=W x4[xl i xN];book.post(w);oldW x4=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c jS q.b!=q.c)update(q.a+q.d-q.b);zE xn r.qw=r.qt; z3(jN zC&1)&&k+1<depth)armed=wait.apply(q,r.qw);J val=qs.qr xn Learn::sample(r.qw,val); z3 val>kbest){keep=qs;kbest=val;jg=k+1;pickedBackup=visited;contains=jG xC visited)++qX::won;} z3 qX::zC&&qy.qc<qX::maxBack&&r.qO-r.qV<qX::spread*qa&&k+1<depth){ J zD=(val-qG)*qQ xC zD<r.qV-qX::trigger*qa){ qy.zX=q;qy.other=r.jn;qy.zf=oldSize;qy.zD=zD;qy.jq=r.zu; qy.alt=r.qV-qX::faith*r.temp*3.;qy.valid=qu xt z3(steps&63)==0||zh-zA>=250000){now=xi;zA=zh xC now>=qn x3}z3 ctrl&4){ J residual=(val-orig)*qQ-xc 0,W[xl r.qw]][xl r.qw xN]); z3(jN zC&4)&&k+1<depth)residual+=wait.rebate xn z3 residual<-(cut*qa+branchTax*T)&&!qy.valid)qk xt book.undo xn z3 Learn::qc)Learn::finish(Learn::qc>=depth)xa attempt; z3 jg&&kbest>orig+T/qQ*logt[rng()&65535]){qs=keep xC kbest!=orig){++accepted;turn+=jg;}qx++same; z3 qA>record){++improves xC contains)++jN records xC pickedBackup)++qX::descended xt qx{++stuck; qs=origin;}z3(ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-qH,coolPow)+targetEnd; blockT=zG(blockT*exp(speed*(target-J(accepted)/attempt)),.004*qa,tmax*qa);accepted=attempt xb} z3(ctrl&8)&&qs.qr()<qA-24.*T/qQ){qs=qK;lo xb hi=n;}z3 hi>lo xL(hi-lo)*12>n)zk xn qx jD(lo jJ hi);xA=lo;i<=hi z9 jR;}Learn::sync(xk}qe Fray{ zB qe Flux;F task xJ bound xJ slack xJ jy xf xJ ht[CAP*8];ll must xJ passes,zc,arcs,trims; Mask by xf;qo Pick{ll qr;U zn;F zg,k;}qB[CAP*2];F cutoff(F t,Z Mask&qL xu d=t-1;
z2;;xu b=jy xp[d],unselected xb xx 8 z9 unselected+=__builtin_popcountll(qL xM&by q9 xM); F qc=t-1-(b-slack q9)+unselected xC qc==slack q9)I b xC qc<0||qc>=d)I 0;d=qc xt qh solve(J qn,F cap,qh ze,ll jf){++passes;zP*qN=GA,*qt=GB; zP&jE=qN q5;jE={};F zp xJ l xJ o xJ p xJ freq xF;xz{task x0 i; o x0 ze?xS p:xS o;p x0 ze?xS o:xS p;}sort(task jJ task+n jJ[&](F x,F y){ F z=o z8*p xo-o xo*p z8;I z?z<0:x<y;});xA=0 z5{cnt z4 xb need x0{};za x0{};by x0{};} U jm q2 seed0=479811351;ll low=Cbase;op q5 xb xz{xq task z4;zp z8=i; bound x0 ze?n+1-jM:q4;l x0 ze?n+1-q4:jM; ++freq[bound z4];za[l z4]xT i);by[bound z4]xT i jS!(i&31))jE.pre[i/32]=jm; op x0(U(p z8)<<32)+o z8;low+=jP F(jm))*p z8;jm+=op z4;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token x0 seed0;jE.qL xT i);jE.zn^=token z4;}xz{xq task z4;must z4 xb xD xr j<i xa j xu y=task xe xC bound z4<=l xe||(ze?anc x6:zH x6)) must z4+=o z8*p xo-o xo*p z8;}low+=must z4;Z qg&zj=ze?z7 suc:z7 pre; z3 zj.jj())jE.qY xT i)xG y:zj){ F j=zp xo xC!need z4 xY j)){need z4 xT j);succ xe[cnt xe q3 i xt freq z4+=freq x1;slack x0 i-freq z4; xB<8 xP{za z4.a xe|=za x1.a xe;by z4.a xe|=by x1.a xe xt z3 low>jf xd z1 t=n;t;--t)z1 d xb d z6 d)jy xp[d]=slack xp<=d?t:jy[t xN[d]; xB<=n/8 xP z1 k xr k<256 xa k xu i=j*8+ql(k);table xe xv=table xe[k&(k-1)]+(i<=n?op z4:0 xk F qc=1,sz=8;jO sz<8*cap)sz*=2;zy q5.dc=low;xE xL xQ F num xb ll worst=jf;zO(ht,0,sz*zb(F));qg prune=[&](){++trims; zi(qB,qB+cap,qB+num,[](Z Pick&a,Z Pick&b){
I a.qr==b.qr?a.zn<b.zn:a.qr<b.qr;});worst=qB[cap].qr;num=cap;zO(ht,0,sz*zb(F)); xB<num xa j xu u=qB xe.zn&(sz-1);jO ht xW)u=(u q7&(sz-1);ht xW=j+1 xt xG g xb g<qc xa g){ xI(g&63)&&xQ qg&z=qN[g];F b=cutoff(t,z.qL)xa zc;xx 8 z9{ U zs=z.qY xM&za xp xM&by q9 xM;jO zs xu k=i*64+qq(zs);zs&=zs-1 xa arcs; U a=qG(z,k);ll jx=jP F(op xv))*F(a>>32)-jP F(a))*F(op xv>>32)-must xv; ll v=zy[g].dc+jx xC v>worst)Y;U zn=z.zn^token xv;F u=zn&(sz-1);jO ht xW){ qg&old=qB[ht xW xw xC old.zn==zn){Mask x=z.qL,y=qN[old.zg].qL;x.del(k);y.del(old.k); xI memcmp(&x,&y,zb x)x3}u=(u q7&(sz-1 xk xI ht xW){ht xW=++num;qB[num xw={v,zn,g,k};} qx z3 v<qB[ht xW xw.qr)qB[ht xW xw={v,zn,g,k}xC num==cap*2)prune(xk}}xI num xd z3 num>cap)prune xn qc=num;xB<num xP{qg u=qB xe;F k=u.k; links xp xe=(u.zg<<9)|k;zy xe.dc=u.qr; qg&y=qt xe;y=qN[u.zg];y.zn=u.zn;y.qL.del(k);y.qY.del(k)xG d xb d<cnt xv xa d){ F v=succ xv[d]xC!y.qL.zN(need[v]))y.qY xT v xk z1 d=(k>>5)+1;d<=n/32 xa d)y.pre[d]-=op xv;} swap(qN,qt xk zF q=qs;xA=n,h xb i;--i xu z=links z4[h];q xm ze?n+1-i:i]=task[z&511];h=z>>9;} q.zK xn z3 q.c!=zy q5.dc||q.c>jf xd qh zt xF;xz{ xq q xM xC!x||x>n||zt z8||jM>i||q4<i xd xO xI zt xo xd zt z8=qu;}qs=q;zE xn xX}qv find(x9 z1 cap:{128,1024,4096})z1 r xb r<2 xa r){ z3 qC||xi>=qn)I;solve(qn,cap,r,cap==128?qF.c:B xk}}qe Peel{zB qe Flux; qh pilot(Z jQ&p,F*qG,F*after,J qn,zF&res){qD F Q=11; F n0=p xj,q q2 l[Q]={},a[Q]xJ o[Q]xF,band xF,qU xF,need0 xf[Q]={};U weight[Q],prod xr{
zB qe Cup;jT<=n0;i++){zQ x0 nxt x0 degree z4 xb xD=i+1;j<=n0;j++)z3 zH[qF xm p x1]][qF xm p jL]])target z4[degree z4 q3 j;} xA=n0;i;--i)++zA,augment(i);jT<=n0;i++)z3 zQ z4)nxt[zQ z4]=i; jT<=n0;i++)xI zQ z4 xL q==Q xd xD=i;j;j=nxt xe xu y=qF xm p jL]; o[q][l[q]xN=o[q][l[q]]+xK o;a[q][l[q]q3 y;}q++xt F jy xF,low xJ high xf xG k xb k<n0;k++){ z3 k)band xv=band[k xw+(p xv!=p[k xw q7 xC k&&band xv!=band[k xw)jy[band xv]=k;qU[band xv]=k; xq qF xm p xv];low z8 xb high z8=n0-1;jO low z8<n0&&!cand[low z8]xY x))low z8++; jO high z8>=0&&!cand[high z8]xY x))high z8--;}z3 q<2 xd F m=band[n0 xw,D q2 off[Q][Q]; xx q;i++){weight x0 prod xC prod>(~U(0))/(l z4 q7 xd prod*=l z4+1; xB<i;j++)off xR=D,D+=(l z4 q7*(l xe q7; z1 k:p)z1 y xb y<l z4;y++)z3 anc[qF xm k]][a z4 xo])need0[qF xm k]]x0 y+1;}Z ll INF=1LL<<60; z3 jP D)*(m q7>1300000||m>12||jP n0 q7*D>4500000 xd F zf[Q],span xb xx q;i++)zf x0 span,span+=l z4+1;x5 ll>d((m q7*D),f((m q7*D),qS(m*span*q),mu(qS xj); ll tilt xF;qg pos xZ b,F i,F s,F j){I((b*span+zf z4+s)*q+j xk; qg step xZ k,F i,F s,F j,F t xu y=a z4[s];qg&x=V xo; qh fail=need0 xo xe>t||xh{s+t,low xo,jy[band xv]})>xc{s+t+n0-l z4-l xe,high xo,k}); I 4000000000LL*fail+jP o z4[s]+qG xv+(q-1)*o xe xp)*x.p+jP after xv)*x.o;}xG b xb b<m;b++){ F v=qU q9;F gp=after[v]-after[v xN,go=qG[v xN-qG[v];xx q;i++){ll x xb z1 z xr z<=l z4;z++){ qg&u=V[a z4[z xw];x+=jP gp)*u.o-jP go)*u.p;xB<q;j++)z3 i!=j)qS[pos(b,i,z,j)]=-x xt}F js=m?20:0;
z1 it xb it<=js;it++){fill(d xU,d x7,INF);fill(f xU,f x7,INF);fill(mu xU,mu x7,INF); jT<q;i++)xB<i;j++xu w=l xe jJ h=off xR;d[h+D*m+l z4*w+l xe]=f[h]xb z1 b=m;b>=0;b--)z1 s=l z4;s>=0;s--)z1 t=l xe;t>=0;t--xu r=h+D*b+s*w+t,k=qU q9;ll&v=d[r]; z3 b<m)v=d[r+D]+qS[pos(b,i,s,j)]+qS[pos(b,j,t,i)]xC s<l z4)v xV v,d[r+w]+step(k,i,s,j,t)); z3 t<l xe)v xV v,d[r xN+step(k,j,t,i,s)xk z3 it<js)z1 b xb b<m;b++)z1 s xb s<=l z4;s++)z1 t xb t<=l xe;t++){ F r=h+D*b+s*w+t,k=qU q9,u=pos(b,i,s,j),v=pos(b,j,t,i jS s<l z4)f[r+w]xV f[r+w],f[r]+step(k,i,s,j,t)); z3 t<l xe)f[r xN xV f[r xN,f[r]+step(k,j,t,i,s));ll z=f[r]+qS xW+qS[v];f[r+D]xV f[r+D],z);z+=d[r+D]-d[h]; mu xW xV mu xW,z);mu[v]xV mu[v],z xk z3 xQ}z1 b=m-1;b>=0;b--xu lim=qU q9+1; x5 ll>u(span),pref((q q7*(lim q7,INF),suf(pref);xx q;i++)z1 s xb s<=l z4;s++){ xB<q;j++)z3 j!=i)u[zf z4+s]-=qS[pos(b,i,s,j)];}F W=lim+1;pref q5=suf[q*W]xb z1 k xb k<q;k++)z1 y xb y<=lim;y++xu a=k*W+y,z=(q-k)*W+y xC pref[a]!=INF)z1 s xb s<=xc l xv,lim-y);s++) pref[a+W+s]xV pref[a+W+s],pref[a]+u[zf xv+s]jS suf[z]!=INF)z1 s xb s<=xc l[q-1-k],lim-y);s++) suf[z-W+s]xV suf[z-W+s],suf[z]+u[zf[q-1-k]+s]xk tilt q9=tilt[b xN+pref[q*W+lim]xC it==js)Y; xx q;i++)z1 s xb s<=l z4;s++){ll h=INF; z1 v xb v+s<=lim;v++)z3 pref[i*W+v]!=INF&&suf[(i q7*W+lim-s-v]!=INF) h xV h,pref[i*W+v]+suf[(i q7*W+lim-s-v]jS h==INF)Y;ll avg=h+u[zf z4+s]-pref[q*W+lim]; xB<q;j++)z3 i!=j)avg+=mu[pos(b,i,s,j)];xB<q;j++)z3 i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu xv)/(m q7;qS xv+=z xC abs(qS xv)>(1LL<<45)xd}}}} x5 ll>().swap(f);x5 ll>().swap(d);x5 ll>cal((n0 q7*D);jT<q;i++)xB<i;j++){ F w=l xe jJ h=off xR xG k=n0-1;k>=0;k--xu b=band xv,hole=qU q9==k&&b<m; z1 s=l z4;s>=0;s--)z1 t=l xe;t>=0;t--xu r=h+D*k+s*w+t;qg get xZ x,F y){ I cal[D*(k q7+h+x*w+y]+(hole?qS[pos(b,i,x,j)]+qS[pos(b,j,y,i)]:0LL xk;ll z=get(s,t); z3 k==s+t+n0-l z4-l xe)z+=4000000000000LL; z3 s<l z4&&cand xv xY a z4[s])&&need0[a z4[s]]xe<=t)z xV z,get(s jJ t)+step(k,i,s,j,t)); z3 t<l xe&&cand xv xY a xe xp)&&need0[a xe xp]z4<=s)z xV z,get(s,t q7+step(k,j,t,i,s));cal[r]=z xt z3 xQ}qo Item{ll zD;U key;F zx,zg;};x5 Item>row={{0,0,0,-1}}; F ht xV n0+2,19);jQ index(1<<ht);x5 pair<ll,F>>heap={{0,0}};F num xb jO!heap.jj()){ pop_heap(heap xU,heap x7);qg[f,g]=heap.back xn heap.pop_back xn z3 row[g].zx<0)Y; row[g].zx=~row[g].zx xC!(++num&255)&&xQ Item qs=row[g];F x[Q],k q2 mass xb xx q;i++)x x0 qs.key/weight z4%(l z4 q7,k+=x z4,mass+=o z4[x z4]xC k==n0){res=qF; jO k)res xm p[--k]]=~row[g].zx,g=row[g].zg;xX}xx q;i++)z3 x z4<l z4){ F y=a z4[x z4]xC!cand xv xY y))Y;qh ok=qu;xB<q;j++)z3 x xe<need0 xo xe)ok=X; xI ok)Y;U key=qs.key+weight z4;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); jO index[h]&&row[index[h]].key!=key)h=(h q7&((1<<ht)-1); ll fee=qs.zD+jP mass+qG xv)*xK p+jP after xv)*xK o xC!index[h]xL row xj>=200000){I X;} index[h]=row xj;row x2{1LL<<60,key,0,0}xk F id=index[h];qg&u=row[id]xC u.zx<0||u.zD<=fee)Y;
u={fee,key,y,g};F z0=k+1==n0?m:band[k xN,h0=D*(k q7;ll key0=fee*(q-1)+tilt[z0]xa x z4; z1 z xr z<q;z++)xB<z;j++)key0+=cal[h0+off[z]xe+x[z]*(l xe q7+x xe];--x z4; z3 heap xj>=450000 xd heap.zr(-key0,id);push_heap(heap xU,heap x7 xk}I X;} ll zc,arcs;F parts,done;qh leaf(Z jQ&p,J qn xu m=p xj xC m<=1)xX F zp xJ qG xJ after xJ lo xJ hi xf;Mask all;xz zp[qF xM]=i; xA:p)all xT qF xM);U zn q2 ja=37499816439ULL;xB<m xP{ xq qF xm p xe],l=jM,r=q4;need z8={}; xO z3 all xY y))need z8 xT y);qx l xg l,zp xo q7; z1 y:z7 suc)xI all xY y))r xV r,zp xo-1); jK=l;q6=r xG t xb t<m xa t)z3 l<=p xp&&p xp<=r)cand xp xT x); ja^=ja<<13;ja^=ja>>7;ja^=ja<<17;token z8=ja;zn^=ja;}F o q2 w xb xz xI all xY qF xM))w+=V[qF xM].p;xA=1,t=0 z5{xq qF xM; z3 all xY x)){qG xp=o;after[t q3 w;}qx o+=z7 o,w-=z7 p;}zF q xC pilot(p,qG,after,qn,q))goto publish;{ Mask dom xF xG z:p xu y=qF xm z]xG h:p){xq qF xm h]; z3 y==x||q6>hi xo||anc x6||anc xo z8)Y;qh ok=qu; z1 a:xK suc)z3 all xY a)&&!zH z8[a]&&lo[a]<=q6){ok=X;qk;}xI ok)Y; F a=xK o-z7 o,b=z7 p-xK p;ll d=jP xK o)*z7 p-jP z7 o)*xK p xC a<0||b<0 xL d<=0||m>96)Y; z1 t xr t<=n&&d>=0 xa t)z3 t!=x&&t!=y xu bottom=all xY t)?lo xp:zp xp,top=all xY t)?hi xp:zp xp; z3 top>xh jK,lo xo)&&bottom<q6) d+=xc 0LL,jP a)*V xp.p+jP b)*V xp.o xk}z3 d>0||(d==0&&x<y))dom xo xT x xk z3 xQ} qo State{Mask qL;U h;F jp;ll val;};x5 State>a,b;x5 qJ>zS; static F tab[1<<17];F qI xf;a.assign(1,State{all,zn,0,0});zS q1 z1 t xb t<m xa t){
qI xp=zS xj xC qI xp>12000000 xd zO(tab,0,zb tab);b q1 xB<(F)a xj xP{xI(++zc&63)&&xQ qg&u=a xe;Mask qY; z1 z xb z<8 xa z){U f=u.qL xm z]&cand xp xm z];jO f xu y=z*64+qq(f);f&=f-1; xI u.qL.zN(need xo))qY xT y xk}z1 z xb z<8 xa z){U f=qY xm z];jO f){ F y=z*64+qq(f);f&=f-1 xC qY.zN(dom xo))Y xa arcs; ll qr=u.val+jP u.jp+qG xp)*xK p+jP after xp)*xK o;Mask qL=u.qL;qL.del(y);U h=u.h^token xo; F id=h&131071;jO tab[id]){qg&v=b[tab[id]xw xC h==v.h&&!memcmp(&v.qL,&qL,zb qL)x3 id=(id q7&131071;}xI tab[id]xL b xj==65536 xd b x2{qL,h,u.jp+xK o,1LL<<61}); tab[id]=b xj;zS x2 0 xk F k=tab[id]-1 xC qr<b xv.val)b xv.val=qr,zS[qI xp+k]=(j<<9)|y xt} z3 b.jj()xd a.swap(b xk q=qF; xA=m-1,k xb i>=0;--i){qJ h=zS[qI z4+k];q xm p z4]=h&511;k=h>>9 xt publish: q.zK xn F zt xF;xz{xq q xM xC x<1||x>n||zt z8||jM>i||q4<i xd xO xI zt xo xd zt z8 xr}z3 q.c<qF.c){qs=q;zE(xk xX} qv run(x9 x5 x5 F>>ji(1);xz ji q5 x2 i); jO!ji.jj()&&xi<qn){qg p=zo(ji.back());ji.pop_back xn F m=p xj,a q2 b q2 qK xb xx m z9{F lo=n,hi xb xD=i;j<m xP{qg&v=V[qF xm p xe]];lo xV lo,v.l);hi xg hi,v.r); z3 i&&lo<=p x1)qk xC j+1<m&&hi>=p[j xN)Y;F d xV j+1-i,m-j-1+i jS d>qK)qK=d,a=i,b=j+1 xt z3 qK){ ji.zr(p xU+a,p xU+b);p.erase(p xU+a,p xU+b);ji x2 zo(p)xk qx{ ++parts;xB<m xP cand xe={};done+=leaf(p,qn xk}}}qe Trim{F dropped xb qh jx(F x,F y){ I q4<xK l||(zH z8&anc xo).any(xk qv run(){xH){ dropped+=erase_if(z7 suc,[&](F y){I jx(x,y xk);erase_if(z7 pre,[&](F y){I jx(y,x xk xk}} qe SP{ qo Block{F O,P;jQ v;};
F para,seri,recursed; qh qG(Z Block&a,Z Block&b){I jP a.P)*b.O>jP b.P)*a.O;} x5 x5 F>>components(bitset<N>qL,qh compar){ x5 x5 F>>z; jO qL.any()){ jt x=qL._Find_first xn qL.zk(x);z.zr(1,x);qg&v=z.back xn z2 jt i xb i<v xj z9{ F u=v z4;qg zs=anc xW|zH xW;zs=(compar?zs:~zs)&qL;qL^=zs; z2 jt y=zs._Find_first xn y<N;y=zs._Find_next(y))v x2 y); } } I z; } qh solve(Z jQ&jobs,x5 Block>&out,x9 z3 xQ ++recursed xC jobs xj==1){xq jobs q5;out x2{z7 o,z7 p,{x}});xX} bitset<N>zs xG x:jobs)zs xT x); qg z=components(zs,qu);qh parallel=z xj>1; xI parallel){ z=components(zs,X jS z xj==1 xd sort(z xU,z x7,[](Z jQ&a,Z jQ&b){I zH[a.front()][b.front()];})xa seri; }qx++para; z2 Z qg&v:z){ x5 Block>p xC!solve(v,p,qn)xd z2 qg&j:p){ out x2 zo(j)); jO!parallel&&out xj>=2&&qG(out.back(),out[out xj-2])){ Block b=zo(out.back());out.pop_back xn qg&a=out.back xn a.O+=b.O;a.P+=b.P;a.v.insert(a.v x7,b.v xU,b.v x7); } } } z3 parallel)stable_sort(out xU,out x7,qG); xX } qh make(zF&q,x9 xH)z3 jM>1+(F)anc z8.qc()||q4<n-(F)zH z8.qc()xd jQ z(n);iota(z xU,z x7,1);x5 Block>blocks; xI solve(z,blocks,qn)xd F p q2 at xF;z2 Z qg&b:blocks)z1 x:b.v){at z8=++p;q xm p]=x;} z3 p!=n xd xH xL at z8<jM||at z8>q4 xd z1 y:z7 suc)z3 at z8>=at xo xd} q.zK xn xX } qv seed(xL n<20)I;zF z xC make(z,xi+.014)&&z.c<=B){qs=z;zE(xk} }

F main(){jb xn qF.c=1LL<<62;construct(0. jS n>1){xx 65536 z9 logt x0 log((i+.5)/65536.); xx 8&&(!qC||i<2)z9 construct(uni()*.25 jS!qC)SP::seed xn xI qC){Density::compute xn construct(0.,qu); xI qC){qs=qF;tiled(LIMIT*.8 xk xI qC)Frame::zq(LIMIT*.81 jS!qC)Peel::run(LIMIT*.26); xI qC)Fray::find(LIMIT*.68 xk qs=qF;zk xn xI qC)anneal(xi,LIMIT,qu); z3 qC&&xi+.002<LIMIT){Trim::run xn qs=qK;zk xn lists(Q+n*85000.);J fr=.09; initSpan xn J now=xi;anneal(now,now+(LIMIT-now)*fr,X);chained(LIMIT xk}qg&res=qC?qK:qF;
#ifdef TRACE_RELAY
fprintf(stderr,"ARBRELAY raw %d proposedPair %d put %d joined %d span %d lost %d width %d sinks %d forks %d gain %d cpu %.8f\n", qp::relay_proposals,qp::relay_pairs,qp::relay_installed,qp::relay_dual, qp::qZ,qp::relay_partial,qp::zm,qp::jh,qp::expanded,qp::accepts,qp::zD);
#endif

xz printf("%d%c",res xM," \n"[i==n]xk
