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
#define F int
#define G return
#define I double
#define J false
#define M continue
#define R edgeScale
#define X count
#define Y namespace
#define Z const
#define qa inline
#define qb vector
#define qc while
#define qd bestVal
#define qe bool
#define qf value
#define qg cur
#define qh Ledger
#define qi __builtin_ctzll
#define qj next
#define qk auto
#define ql void
#define qm pivot
#define qn break
#define qo push_back
#define qp reroute
#define qq true
#define qr end
#define qs else
#define qt struct
#define qu choices
#define qv feasible
#define qw right
#define qx best
#define qy constexpr
#define qz mandatory
#define qA cheap
#define qB before
#define qC rest
#define qD size
#define qE start
#define qF highest
#define qG include
#define qH price
#define qI sizeof
#define qJ progress
#define qK begin
#define qL hash
#define qM live
#define qN active
#define qO cost
#define qP release
#define qQ reset
#define qR scanned
#define qS states
#define qT limit
#define qU arcHistory
#define qV backwards
#define qW bits
#define qX second
#define qY slot
#define qZ last
#define za prev
#define zb rank
#define zc weak
#define zd desc
#define ze rescue
#define zf alternate
#define zg memcpy
#define zh memset
#define zi stamp
#define zj unsigned
#define zk colRent
#define zl Plan
#define zm parent
#define zn clamp
#define zo first
#define zp move
#define zq ready
#define zr uint64_t
#define zs using
#define zt assess
#define zu pick
#define zv reserve
#define zw retain
#define zx rowRent
#define zy for(F
#define zz if(
#define zA V[x].
#define zB <=n;++
#define zC [i]
#define zD [x]
#define zE ;++
#define zF =0;
#define zG min(
#define zH )G J;
#define zI [j]
#define zJ [N]
#define zK =max(
#define zL cpu()
#define zM );}
#define zN [y]
#define zO i=1;i
#define zP ();
#define zQ qg.a[
#define zR =1;
#define zS F x=
#define zT qg.a
#define zU ;}}
#define zV zy i zF i
#define zW zy zO zB i)
#define zX zy j zF j
#define zY ;zz
#define zZ zy x zR x zB x
#define z1 zE i)
#define z2 zy j
#define z3 ;zy
#define z4 V zN.
#define z5 zJ,
#define z6 zE j)
#define z7 [k]
#define z8 __builtin_ctz(
#define z9 ){zz
#define xa [t]
#define xb zC zI
#define xc .000002*
#define xd .a zC
#define xe +1]
#define xf ){F
#define xg zL>=qr zH
#define xh zJ={}
#define xi zD zN
#define xj =zG
#define xk .has(
#define xl zA r
#define xm [u]
#define xn Flux::
#define xo t zR t zB t
#define xp V zC.
#define xq -1]
#define xr [zT zC]
#define xs .set(
#define xt ++]=
#define xu [&](F
#define xv .qD()
#define xw zA l
#define xx y:zA pre)
#define xy qh::
#define xz Recourse::
#define xA z2 zR j
#define xB zV zB i)
#define xC oldW xr=W xr[zQ i xe]
#define xD )zY
#line 15 "TwinSearch-release.cpp"
zs Y std;zs ll=long long;qy F N=508;I LIMIT=4.52; qa I zL{G clock()*(1./CLOCKS_PER_SEC zM Y Input{char buf[1<<16];zS 0,y zF qa F qj(z9 x>=y){x zF y=(F)fread(buf,1,qI buf,stdin xD!y)G 0;}G buf[x++];} ll read(qe f=J xf c=qj zP qc(c<=32&&c)c=qj zP ll a zF qc(c>='0'&&c<='9'){a=a*10+c-'0';c=qj(zM zz f xf k=1000;a*=k zY c=='.'){c=qj zP qc(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qj(zM}}G a zU zr seed=14536031621304249141ULL;qa uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} qa F zu(F n){G F((zr(rng())*n)>>32 zM qa I uni(){G(rng()+.5)*0x1p-32;} qt Edge{F g,e;};qa Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} qa Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}qt Node{F l,r,o,p;qb<F>pre,suc;}; F n,m;ll B,Cbase;I invB;Node V zJ;F Q;Edge E zJ zJ;F top z5 nt;bitset<N>anc z5 zd zJ;F dl zJ; qt zl{F a xh;ll c zF F g=0,e zF ql zt(){c=Cbase;g=Q;e zF ll o zF zW{ zS a zC;c+=o*zA p;o+=zA o;Edge s=E[a[i xq]zD;g+=s.g;e+=s.e zU I qf()Z{G(g==0&&n>1?-60.:log((I)max(g,1)))-c*invB-xc e zU qg,qx,qA; I qd=-1e60;qe qv=J;ql read(){zs Input::read;n=read zP ll L=read zP B=read zP invB=1./B; zW{Q+=read(1);Node&h=V zC;h.o=read zP h.p=read zP Cbase+=L*h.p+read()*h.o;} zW xA zB j)E xb.g=read(1); zW xA zB j)E xb.e=read(1);m=read zP zy zO<=m z1{F u=read(),v=read zP V xm.suc.qo(v);V[v].pre.qo(u zM F cnt zJ; zW{xp l=read zP xp r=read zP zz!(cnt zC=(F)xp pre xv))top[nt xt i;}zV<n z1{ zS top zC;xw zK xw,1+(F)anc zD.X());
zy y:zA suc){z4 l zK z4 l,xw+1);anc zN|=anc zD;anc zN zD=qq zY!--cnt zN)top[nt xt y zU zy i=n-1;i>=0;--i){zS top zC;xl xj xl,n-(F)zd zD.X()); zy xx{z4 r xj z4 r,xl-1);zd zN|=zd zD;zd zN zD=qq;}++dl[xl]zU ql zw(){ zz qg.c<qA.c)qA=qg zY qg.c<=B){I v=qg.qf zP zz v>qd){qv=qq;qx=qg;qd=v zU} Y Density{qt Arc{F u,rev;ll flow;};qt Cut{qb<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qy F S=0,T=N;ql add(F x,F y,ll cap){ adj zD.qo({y,F(adj zN xv),cap});adj zN.qo({x,F(adj zD xv)-1,0}zM qe bfs(){ zh(lev,0,qI lev);lev[0]zR q[0]zF F h=0,t zR qc(h<t){zS q[h++]; for(qk&a:adj zD)zz a.flow>0&&!lev[a.u])lev[a.u]=lev zD+1,q[t xt a.u;}G lev[T];}ll push(F x,ll cap){ zz x==T)G cap z3&k=pos zD;k<(F)adj zD xv zE k){Arc&a=adj zD z7 zY a.flow>0&&lev[a.u]==lev zD+1){ ll z=push(a.u,zG cap,a.flow)xD z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z zU}lev zD zF G 0;}ql run(){ qc(bfs()){zh(pos,0,qI pos);qc(push(S,1LL<<60)>0){}}}};Cut net;F mark z5 version;I pr zJ; ql split(Z qb<F>&s){ll O=0,P=0 zE version; zy x:s)O+=zA o,P+=zA p,mark zD=version,net.adj zD.clear zP zz s xv>1){ net.adj[0].clear zP net.adj zJ.clear zP zy x:s){ll z=zA p*O-zA o*P; zz z>0)net.add(0,x,z);qs zz z<0)net.add(x,N,-z)z3 xx zz mark zN==version)net.add(x,y,1LL<<58 zM net.run zP qb<F>a,b z3 x:s)(net.lev zD?a:b).qo(x); zz!a.empty()&&!b.empty()){split(a);split(b);G zU I f=5.*P/(O+5.*P)z3 x:s)pr zD=f;} ql compute(){qb<F>all(n);iota(all.qK(),all.qr(),1);split(all zM}qe tile(F l,F r,I qr){
F k=r-l+1 zY k<2||k>20 zH F id xh,pr[21]={},ok[21]={};F a[21]; zV<k z1{zS zQ l+i];a zC=x;id zD=1<<i;}zV<k z1{ zS a zC z3 xx pr zC|=id zN;zX<k z6 zz l+j>=xw&&l+j<=xl)ok zI|=1<<i;} Z F L=1<<k;qy ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static zj char from[1<<20]; fill(f+1,f+L,inf);f[0]zF poff[0]zF zy s zF s<L-1 zE s)zz f[s]!=inf z9(s&8191)==0&&zL>qr zH F v=ok[__builtin_popcount(s)]&~s;qc(v xf j=z8 v);v&=v-1 zY pr zI&~s)M; F t=s|(1<<j);Node&h=V[a zI];ll g=f[s]+ll(poff[s])*h.p zY g<f xa){f xa=g;poff xa=poff[s]+h.o;from xa=j zU} zz f[L xq==inf zH F z=L-1 z3 i=r;i>=l;--i xf j=from[z];z^=1<<j;zT zC=a zI;}G qq;} ql tiled(I qr xf rmax=0,l zR zy zO<=n&&zL<qr z1{rmax zK rmax,V xr.r); zz rmax==i){tile(l,i,qr);l=i+1 zU qg.zt zP zw(zM Y Block{zs Bits=bitset<N>;zs U=zr; qt Lot{U free[8]{},qM zF F qj z5 za z5 high=0,cursor=0,zb zF ql open(){qj[0]zR zy xo){ qj xa=t+1;za xa=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);qM|=U(1)<<q;}za[n xe=n;}ql put(F x){ F q=x>>6;U qW=free[q]&(~U(0)<<(x&63)xD!qW){U mask=qM&(~U(0)<<(q+1)xD!mask){high=n+1;G;} q=qi(mask);qW=free[q];}F j=q*64+qi(qW);free[q]^=qW&-qW zY!free[q])qM^=U(1)<<q; high zK high,j xD j<=cursor){--zb zY j==cursor)cursor=za zI;}qj[za zI]=qj zI;za[qj zI]=za zI;} F qE(F d z9 d<=0)G 1;qc(zb<d)++zb,cursor=qj[cursor];qc(zb>d)--zb,cursor=za[cursor]; G cursor+1 zU;Bits support(Z F*jobs,F k z9 k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post; zV<k z1{zS jobs zC zY pin zD||pre zD)G{};l zK l,xw-i);r xj r,xl-i xD l>r)G{};
pin xs x);pre|=anc zD;post|=zd zD;}pre&=~pin;post&=~pin zY(pre&post).any())G{};F head zJ{},link zJ{}; zW zz!pin zC z9 pre zC)l zK l,xp l+1 xD post zC)r xj r,xp r-k);F d=pre zC?1:xp r; link zC=head[d];head[d]=i;}zz l>r)G{};Lot p;p.open zP F m=0,delta zJ{}z3 b zR b zB b){ z2=head[b];j;j=link zI){p.put(post zI?n+1:V zI.l)zE m;}F h=b-k+1 zY!m||p.high<h)M;
#line 76 "TwinSearch-release.cpp"
F lo=p.qE(h-m),hi xj b+1,p.high);assert(lo>=1&&lo<=hi)zE delta[lo];--delta[hi xe;}Bits ans;
zy t=1,v zF t<=r zE t){v+=delta xa zY!v&&t>=l)ans xs t zM G ans zU Y Frame{qy F K=20; zs U=zj;F left z5 qw z5 regret zJ z5 order zJ[K],pred zJ[K],qY z5 drop zJ; ll qS,arcs,cuts;F width;qe tighten(I qr){zW{zz!(i&31)&&zL>qr zH qk support=Block::support(&i,1 xD support.none()zH F a=1,b=n;qc(!support[a])++a; qc(!support[b])--b;left zC=a;qw zC=b;}fill(dl,dl+n+1,0);zW{ xp l=left zC;xp r=qw zC zE dl[qw zC];}G qq;}ll tab[K][2][1024]; qa ll at(F s,F c,F j){G regret[order[s][c]][order[s]zI];}qe solve(I qr){width zF F id xh,base xh,used zF fill(qY,qY+n+1,0);fill(drop,drop+n+1,0)z3 xo){ zZ)zz xw==t xf h=z8~U(used)xD h==K){width=K+1;G J;} width zK width,h+1);id zD=h;used|=1<<h;z2=t;j<=xl z6 order zI[h]=x;drop[xl]|=1<<h;} qY xa=used;used^=drop xa;}zz zL>qr||!width zH ll lower=Cbase;zW xA<i z6{ F u=xp o*V zI.p,v=V zI.o*xp p;F qx=(zd xb||xp r<=V zI.l)?u:(zd zI zC||V zI.r<=xp l)?v:zG u,v); lower+=qx;regret xb zK 0,u-qx);regret zI zC zK 0,v-qx zM zz lower>B zH Z F qD=1<<width,qW=width/2,lo=1<<qW,hi=qD>>qW;F frequency[K xe={},total=0,done zF qb<F>key(qD);zX<qD z6 key zI=frequency[__builtin_popcount(j)]++z3 xo){ done+=__builtin_popcount(drop xa);base xa=total;total+=frequency[t-done];}zz zL>qr zH qy ll inf=1LL<<61;qb<zj char>history(total); qb<ll>qO[]={qb<ll>(qD,inf),qb<ll>(qD,inf)};qb<F>qM[2]; qO[0][0]=lower;qM[0].qo(0)z3 xo z9 zL>qr zH F a=(t-1)&1,b=1-a;qM[b].clear zP ll constant[K]z3 h zF h<width zE h)zz qY xa>>h&1){zS order xa[h],q zF
zy xx zz z4 r>=t)q|=1<<id zN;pred xa[h]=q;ll z zF xA zB j)zz V zI.r>=t)z+=regret zD zI; constant[h]=z;xA<lo z6 tab[h][0]zI=tab[h][0][j&(j-1)]+at(t,h,z8 j)); xA<hi z6 tab[h][1]zI=tab[h][1][j&(j-1)]+at(t,h,qW+z8 j)zM zy s:qM[a]){ zz!(++qS&8191)&&zL>qr zH ll qf=qO[a][s];qO[a][s]=inf; F qu=qY xa&~s,must=qu&drop xa zY must z9 must&(must-1))M;qu=must;}qc(qu){ F h=z8 qu);qu&=qu-1 zY pred xa[h]&~s)M;F qj=(s|(1<<h))&~drop xa zE arcs; ll v=qf+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>qW]zY v>B){++cuts;M;}zz v>=qO[b][qj])M; zz qO[b][qj]==inf)qM[b].qo(qj);qO[b][qj]=v;history[base xa+key[qj]]=h zU zz qM[b].empty()zH}zl q=qg;F s zF zy i=n;i;--i xf h=history[base zC+key[s]]; q xd=order zC[h];s=(s|drop zC)^(1<<h zM q.zt zP zz s||q.c!=qO[n&1][0]||q.c>B zH F zb xh; zW{zS q xd zY!x||x>n||zb zD||xw>i||xl<i zH zy xx zz!zb zN zH zb zD=i;}qg=q;zw zP G qq;}ql ze(I qr){ zz!tighten(qr))G;qg=qA;tiled(qr xD!qv)solve(qr zM}I priority zJ; ql construct(I noise,qe iso=J xf cnt z5 rem xh;I pri zJ;ll O z5 P zJ z3 i=n-1;i>=0;--i){ zS top zC;O zD=zA o;P zD=zA p;cnt zD=zA pre.qD zP qk&s=zA suc; zz s xv>1)sort(s.qK(),s.qr(),xu i,F j){G O zC*P zI<O zI*P zC;}); zy y:s)zz z4 pre xv==1&&O zD*P zN>O zN*P zD){O zD+=O zN;P zD+=P zN;} priority zD=pri zD=5.*P zD/(O zD+5.*P zD)+noise*(uni()-.5 xD iso)pri zD=Density::pr zD+noise*(uni()-.5);rem zD=dl zD;} zy xo xf qT=t,q zF qc(qT<n&&(q+=rem[qT])<qT-t+1)++qT;I key=-1.e80;F x zF xA zB j)zz!cnt zI&&V zI.l<=t&&V zI.r<=qT&&pri zI>key){x=j;key=pri zI;}
#line 117 "TwinSearch-release.cpp"
assert(x);zQ t]=x;cnt zD=-1;--rem[xl]z3 y:zA suc)--cnt zN;}qg.zt zP zw(zM
F ix z5 po z5 pp z5 leftEnd z5 rightEnd zJ;F sl z5 sr zJ;Edge lost zJ;F tmp zJ;qa F le(F x){ F v=leftEnd zD zY v)G v;v=xw z3 xx v zK v,ix zN+1);G leftEnd zD=v;}qa F ri(F x){ F v=rightEnd zD zY v)G v;v=xl z3 y:zA suc)v xj v,ix zN-1);G rightEnd zD=v;} qa ql rebuild(F l,F r,qe qQ=J xf*a=zT z3 i=l;i<=r z1{ zS a zC;Node&h=V zD;ix zD=i;po zC=po[i xq+h.o;pp zC=pp[i xq+h.p;sl zC=i-h.l;sr zC=h.r-i;lost[i xq=E[a[i xq]zD; zz!qQ){zy u:h.pre)rightEnd xm zF zy u:h.suc)leftEnd xm zF}}lost[r]=E[a[r]][a[r xe];}ql qQ(){ zh(leftEnd,0,qI leftEnd);zh(rightEnd,0,qI rightEnd);rebuild(1,n,qq zM qa qe shift(F b,F c,F d z9!d)G qq;F*z=d>0?sr:sl;F h=abs(d); z2=b+1;j<=c z6 zz z zI<h zH G qq;}qa qe fwd(F a,F b,F d){ zz b==a+1)G ri(zQ b])>=d z3 i=b;i>a;--i z9 sr zC<d-b zH z2:V xr.suc)zz ix zI>b&&ix zI<=d zH}G qq;}qa qe rev(F a,F c,F d){ zz c+1==d)G le(zQ d])<=a+1 z3 i=c+1;i<=d z1{zz sl zC<c-a zH z2:V xr.pre)zz ix zI>a&&ix zI<=c zH}G qq;}qt Move{F a,b,c,d;ll dc;Edge dx; qa qe ok()Z{zz b==c z9 b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c zM G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zM qa ql eval(xf*p=zT zY b==c){ dx=E[p[a]][p[b xe]+E[p[b]][p[d xe]+E[p[d]][p[a xe]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zM qs{ dx=E[p[a]][p[c xe]+E[p[d]][p[b xe]+E[p[c]][p[a xe]+E[p[b]][p[d xe]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zM}qa ql apply(xf*p=zT;zS b-a,y=c-b,z=d-c; zz!y z9 x<=z){zg(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);zg(p+a+z+1,tmp,x*4 zM qs{zg(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);zg(p+a+1,tmp,z*4 zM}qs zz x==z){ zy zO<=x z1 swap(p[a+i],p[c+i]zM qs{ zg(tmp,p+a+1,x*4);zg(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4); zg(p+a+1,tmp+x,z*4);zg(p+c+z-x+1,tmp,x*4 zM qg.g+=dx.g;qg.e+=dx.e;qg.c+=dc zY y&&x==z){ F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v z3 k=b+1;k<=c zE k){po z7+=u;pp z7+=v;}rebuild(c+1,d); }qs rebuild(a+1,d zM};I R zR F topK z5 nbr zJ zJ;ql lists(I qH){I s=0,s2 zF F X zF zW{qk h=xu j){G E xb.g-qH*xc E xb.e;};F t zF xA zB j)zz i!=j&&!anc xb&&xp l+1<=V zI.r&&V zI.l<=xp r+1){ zz zd xb&&(zd zC&anc zI).any())M;nbr zC[t xt j;s+=h(j);s2+=h(j)*h(j)zE X;} sort(nbr zC,nbr zC+t,xu x,F y){G h(x)>h(y zM);topK zC=t;} zz X)R zK 50.,sqrt(max(0.,s2/X-(s/X)*(s/X)))zM qa F span(F h xf t=rng()&7; zz t<2)G h zY t<5)G zG h,12 xD t==5)G zG h,4);G 1+zu(h zM qa F length(){G 1+z8(rng()&0x3fff)|0x4000 zM qa qe suggest(Move&u,F kind){ F i=1+zu(n),x=zT zC zY kind<4){qe dir=rng()&1;F h=dir?ri(x)-i:i-le(x xD h<1 zH F j=1+zu(span(h)xD dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qs{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zz kind>=2&&j>1){ zz dir)u.c=u.d-1;qs u.b=u.a+1 zU qs zz kind<8 z9 i==n zH F j=i+1+zu(span(n-i));u.a=i-1;u.d=j; zz kind<6 z9 rng()&1)u.c=u.b xj i+length()-1,j-1);qs u.b=u.c zK i,j-length()zM qs{
F l=length(),r=(rng()&1)?l:length zP zz l+r>j-i+1 zH u.b=u.a+l;u.c=u.d-r zU qs{ F k=topK zD zY!k zH F v=nbr zD[zu(zG k,8+zu(48)))];F j=ix[v]zY i+1==j zH F t=length zP zz i+1<j z9 rng()&1){u.a=i;u.b=u.c=j-1;u.d xj n,j+t-1 zM qs{u.a zK 0,i-t);u.b=u.c=i;u.d=j-1 zU qs{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zG i-1,j+t-1):max(j,i-t zM}G qq;}ll tries=0,legal=0,applied zF I logt[65536];ql anneal(I qE,I stop,qe qO z9!(stop>qE))G; I initial=qO?2.5e8:R*.65;I terminal=qO?4e4:R*.038 z3 batch zF zE batch){ I f=(zL-qE)/(stop-qE xD!(f<1.))qn;I T=initial*pow(terminal/initial,f)z3 k zF k<4096 zE k){ Move v zE tries zY!suggest(v,zu(qO?8:12))||!v.ok())M zE legal;v.eval zP zz!qO&&qg.c+v.dc>B)M; I diff=qO?-I(v.dc):v.dx.g-max(qg.g,1000)*(xc v.dx.e+v.dc*invB); zz diff<0&&diff<T*logt[rng()&65535])M;v.apply()zE applied;zw zP zz qO&&qv)G zU} alignas(64)F W zJ z5 oldW zJ;I qH;Y Mast{F lo z5 hi z5 k0 z5 delta zJ zJ;ll y0 zJ zJ;ql load(){ zy x zR x<=n;x++xf a=0,b zF ll z zF zy zO<=n;i++)zz i!=x xf c=xp o*zA p,d=zA o*xp p; zz anc zD zC||xp r<=xw){++a;}qs zz!zd zD zC&&xl>xp l){delta zD[b xt c-d;z+=max(0,d-c zM} k0 zD=a;lo zD zK a,xw-1);hi zD xj a+b,xl-1);sort(delta zD,delta zD+b);y0 zD[a]=z; zy t zF t<b;t++)y0 zD[a+t xe=y0 zD[a+t]+delta zD xa zU ll cone(F x,F y){ F a zK lo zD,lo zN-1),b xj hi zD,hi zN-1 xD a>b)G 1LL<<55;qc(a<b xf t=(a+b)/2; zz delta zD[t-k0 zD]+delta zN[t+1-k0 zN]<0)a=t+1;qs b=t;} F d=zd xi||xl<=z4 l?0:max(0,zA o*z4 p-z4 o*zA p);G max<ll>(d,y0 zD[a]+y0 zN[a xe-d zM}
F wk zJ zJ;ql initW(){qH zK qg.g,1);F u xh,v xh;static qe good zJ zJ;zh(good,0,qI good); zZ)zy t zF t<topK zD zE t)good zD[nbr zD xa]=qq; zy x zF x zB x)zy y zF y zB y)W xi=E xi.g-lround(xc qH*E xi.e);Mast::load zP zy x zR x<=n;x++)zX<topK zD;j++xf y=nbr zD zI; wk xi=lround(zG R*.47,Mast::cone(x,y)*(qH*invB*.22)));W xi-=wk xi;}zy it zF it<3 zE it){ zZ xf a z5 t zF zy y zR y zB y)zz good xi)a[t xt W xi-v zN; zz t xf h xj 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u zD=a[h]zU zy y zR y zB y xf a z5 t zF zZ)zz good xi)a[t xt W xi-u zD; zz t xf h xj 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v zN=a[h]zU}u[0]=-accumulate(v+1,v+n+1,0)/n; v[0]=-accumulate(u+1,u+n+1,0)/n z3 x zF x zB x)zy y zF y zB y)W xi-=u zD+v zN-wk xi;} alignas(64)float noise[8192];qa I jitter(){uint32_t u=rng(),j=u&4095 zY j==4095)j=4096+((u>>12)&4095); G noise zI;}long long chains,steps,imps,qR;F spanCap[11]z5 maxspan=760,swapprob=97,full zR
#define Ck(a) oldW[p[a]]
ql initSpan(){zy h zF h<=10 zE h)zZ)spanCap[h]zD=h==10?n:zG n,2+F(maxspan*(.22+h*.17)/x)zM F arcMode=1,arcGate=645,qU=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould zF qt Arm{F floor z5 qj z5 mid z5 ok zJ;}armF,armR;Y Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qt Hold{ F X=0,x[3],y[3];F pos(F j=0)Z{G j>=X?-1:ix[x zI];} F debt(F j=0)Z{G j>=X?0:max(0,-W[x zI][y zI]zM I rebate()Z{ qk v=xu i){G zn(debt(i)-minimum*R,0.,ceiling*R zM;G weight*v(0 zM qe apply(Z Move&q,F&p xf*a=zT;F r[7],m=0,za=-1;qk key=xu j){G oldW[a zI];}; zV<X z1{F z=ix[x zC]zY a[z xe==y zC){++held;r[m xt z zY za<0)za=z;}qs++cut;} qe changed=za>=0&&key(za)+margin*R<zG 0,key(p)xD changed){++promoted;p=za;} r[m xt q.a;r[m xt q.d;r[m xt q.a+q.d-q.b zY q.b!=q.c)r[m xt q.a+q.d-q.c;X zF zV<m z1{ F z=r zC,v=key(z xD z==p||v>=-minimum*R)M;F j=X zY j==capacity&&oldW[x[j xq]<=v)M; zz j==capacity)--j;qs++X;qc(j&&oldW[x[j xq]>v){x zI=x[j xq;y zI=y[j xq;--j;}x zI=a[z];y zI=a[z xe zE enqueued; }G changed zU;}Y qh{qy F S=1<<23;F now,quota[2]={51,51},balance[2]; I toll[2]={.30,.08};qa F code(F x){G(S/2-x)>>23;}qa F age(F i){G i!=now;} qa F lift(F&a,F&b,F&c,F&d,F m xf r=code(m),qY=age(r xD!balance[qY])G-1; zz m==a)a+=r*S;qs zz m==b)b+=r*S;qs zz m==c)c+=r*S;qs d+=r*S;G qY;}qt Entry{F*where,qB;}; qt Book{Entry a[512];F used zF ql mark(F&x,F d){a[used xt{&x,x};x+=d;}ql undo(F b=0){
qc(used>b){qk[p,v]=a[--used];*p=v zU ql post(F&x z9 x<-S/2 xf r=code(x),k=age(r); mark(x,r*S);mark(balance z7,-1 zM}};}qt Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qe qN; ql prepare(Z Pend::Hold&wait,qe two,F k=0){ owed=wait.X;zV<3 z1{f zC=wait.pos(i);g zC xj 250000,wait.debt(i)zM qN=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*R;cap=Pend::ceiling*R; extra=beta*max(g[0]+discount*zn(g[1]-low,0.,cap),discount*cap)+.01;} qa I add(F a,F b,F c,F d,F x,F y,F z,F t=0 xf za[2]={},s zF zV<owed&&s<2 z1{ F h=f zC zY h!=a&&h!=b&&h!=c&&h!=d)za[s xt g zC;}F j xj x,y),k xj z,t),l zK j,k),m xj max(x,y),max(z,t)); F one=zn(-zG j,k),0,250000),two=zn(-zG l,m),0,250000);F p zK{two,zG za[0],one),za[1]}); G beta*(max(0,za[0]-one)+discount*zn(p-low,0.,cap)zM F qm;I beta,temp,coeff; I qF,qX;Move zp,backup;F qj,zf;qa ql offer(I h,F a,F b,F c,F d,F nx){ zz h>qF){qX=qF;backup=zp;zf=qj;qF=h;zp.a=a;zp.b=b;zp.c=c;zp.d=d;qj=nx;}qs{ qX=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;zf=nx zU template<qe reverse>qa ql tryIt(F a,F b,F d){++qR;F*p=zT; zS W[p[a]][p[b xe],y=W[p[b]][p[d xe],z=W[p[d]][p[a xe];F zc xj x,zG y,z)),paid=-1 zY zc<-xy S/2){ F zero zF paid=xy lift(x,y,z,zero,zc);zc xj x,zG y,z)xD paid<0||zc<-xy S/2)G;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]xD qg.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,zG 0,zc))-coeff*dc+temp*jitter zP
zz paid>=0)h-=xy toll[paid]*R zY qN&&h>qX-extra)h+=add(a,b,b,d,x,y,z); zz h>qX)offer(h,a,b,b,d,zc==x?a:zc==y?d:a+d-b zM template<qe reverse>qa ql doSwap(F i,F j){ ++qR;F*p=zT;zS W[p[i xq][p zI],y=W[p zI][p[i xe];F z=W[p[j xq][p zC],t=W[p zC][p[j xe]; F zc xj zG x,y),zG z,t)),paid=-1 zY zc<-xy S/2){paid=xy lift(x,y,z,t,zc); zc xj zG x,y),zG z,t)xD paid<0||zc<-xy S/2)G;} ll dc=ll(po zI-po zC)*(pp zC-pp[i xq)-ll(po zC-po[i xq)*(pp zI-pp zC) +ll(po zI-po[j xq)*(pp[j xq-pp zC)-ll(po[j xq-po zC)*(pp zI-pp[j xq xD qg.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,zG 0,zc))-coeff*dc+temp*jitter zP zz paid>=0)h-=xy toll[paid]*R zY qN&&h>qX-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zz h>qX)offer(h,i-1,i,j-1,j,zc==x?i-1:zc==y?i:zc==z?j-1:j zM template<F side>qa F flank(Arm&f,Z F*qT,F tau){ Z zS side>0?qm:n-qm,qZ=n-x;F*p=zT;F room z5 block z5 stack z5 in zJ;F troom=n,flat=n,mid=n; zy t zR t<=qZ zE t xf i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qm; F tail=side>0?W[p[b]][p[a xe]:W[p[a]][p[b xe];F head=side>0?W[p[a]][p[b xe]:W[p[b]][p[a xe]; f.ok xa=tail-(oldW[p[a]]/2)>=tau;in xa=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl zI:sr zI,qw=side>0?sr zI:sl zI; room xa=troom xj troom,qw);f.floor xa=flat xj flat,left);F z=left z3 y:(side>0?V[p zI].pre:V[p zI].suc)){ F s=(side>0?ix zN:n+1-ix zN)-x zY s>0)z xj z,s-1);qs zz side<0)mid xj mid,-s zM block xa=z; zz side<0)f.mid xa xj mid,flat zM F top=0,take=qZ+1,qj=qZ+1,X zF F follow zJ z3 t=qZ;t>=1;--t){
f.qj xa=qj zY f.ok xa)qj=t;follow xa=take zY in xa)take=t;}f.qj[0]=qj z3 t=qZ-1;t>=1;--t){ zz block[t xe<t)stack[top xt t+1;qc(top&&block[stack[top xq]>=t)--top; F qr xj t+zG room xa,qT xa),top?stack[top xq-1:qZ);X+=qr-t zY f.ok xa){ zz side>0)zy u=t+1;u<=qr zE u)tryIt<J>(qm,qm+t,qm+u); qs zy u=t+1;u<=qr zE u)tryIt<qq>(qm-u,qm-t,qm zM qs{ zz side>0)zy u=follow xa;u<=qr;u=follow xm)tryIt<J>(qm,qm+t,qm+u); qs zy u=follow xa;u<=qr;u=follow xm)tryIt<qq>(qm-u,qm-t,qm zM}G X;} qa ql filtered(Z F*qT xf tau=F(-R*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qB=qR;F X=flank<1>(armF,qT,tau);X+=flank<-1>(armR,qT,tau);F cap=n-qm; zy t zR t<=qm zE t){cap xj cap,armR.mid xa);qc(cap&&armF.floor[cap]<t)--cap zY!cap)qn; F qr xj qT xa,cap);X+=qr zY armR.ok xa){zy u zR u<=qr zE u)tryIt<J>(qm-t,qm,qm+u zM qs zy u=armF.qj[0];u<=qr;u=armF.qj xm)tryIt<J>(qm-t,qm,qm+u zM qU=(qU*15+X)/16;arcPairs+=qR-qB;arcWould+=X;}ql scan(){qX=qF=-1e100; Z F*qT=spanCap[zu(1000)<full?10:zu(10)];Z zS qm;F*p=zT zY zu(100)<swapprob){ zy i zK 1,x);i<=zG x+1,n)z1{F l=le(p zC),r=ri(p zC);z2=l;j<=r z6{ zz j<i-1 z9 ri(p zI)<i)M;doSwap<qq>(j,i zM zz j>i+1 z9 le(p zI)>i)M;doSwap<J>(i,j zM}}} zz arcMode==2||(arcMode&&qU>=arcGate&&zu(100)>=arcExact)){filtered(qT);G;}ll from=qR;F cap=n; zy b=x+1;b<n zE b){cap xj cap,sr[b]xD!cap)qn;F qr xj b+zG cap,qT[b-x]),n); zz le(p[b xe)>x+1)M;tryIt<J>(x,b,b+1)z3 d=b+2;d<=qr zE d z9 sl[d]<b-x)qn;qe bad=J;
z2:V[p[d]].pre)zz ix zI>x&&ix zI<=b){bad=qq;qn;}zz bad)qn;tryIt<J>(x,b,d zM}cap=n; zy b=x-1;b>0;--b){cap xj cap,sl[b xe xD!cap)qn;F beg zK b-zG cap,qT[x-b]),0 xD ri(p[b])<x)M; tryIt<qq>(b-1,b,x)z3 a=b-2;a>=beg;--a z9 sr[a xe<x-b)qn;qe bad=J; z2:V[p[a xe].suc)zz ix zI>b&&ix zI<=x){bad=qq;qn;}zz bad)qn;tryIt<qq>(a,b,x zM}cap=n; zy a=x-1;a>=0;--a){cap xj cap,sr[a xe);z2:V[p[a xe].suc)zz ix zI>x)cap xj cap,ix zI-x-1 xD!cap)qn; F qr xj n,x+zG cap,qT[x-a]))z3 d=x+1;d<=qr zE d z9 sl[d]<x-a)qn;tryIt<J>(a,x,d zM} qU=(15*qU+F(qR-from))/16 zU;F widthChord=36,probChord=9,topChord=6; ll chordWins=0,chordReps=0,chordPairs zF F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qe cross(Repair&f,Z Move*ze=nullptr){Z zS D>0?f.qm:n-f.qm;F*p=zT; qk qY=[](F i){G D>0?i:n+1-i;};qk node=xu i){G p[qY(i)];}; qk qH=xu i,F j){G D>0?W[p zC][p[j xe]:W[p[n-j]][p[n-i xe];}; qk rm=[](F i){G D>0?sr zC:sl[n+1-i];};qk lm=[](F i){G D>0?sl zC:sr[n+1-i];}; qt Chord{F a,c,v,w;I key;};Chord list[10];F X zF qk top=xu a,F c z9!rm(a+1))G; zz D>0?le(p[c xe)>a+1:ri(p[n-c])<n-a)G;F v=qH(a,c),w=qH(c,a xD ze xf zc xj v,w); zz zc>=-xy S/2||xy code(zc)!=xy now||!xy balance[0])G; zc==v?v+=xy now*xy S:w+=xy now*xy S zY zG v,w)<-xy S/2)G; list[X xt{a,c,v,w,0.};G;}zz zG v,w)<-xy S/2)G; I key=v+w-qH(a,a)-qH(c,c)-f.beta*zG 0,zG v,w))*.83+f.temp*jitter zP zz X==topChord&&key<=list[X xq.key)G;F idx=X<topChord?X++:X-1;
qc(idx&&list[idx xq.key<key){list[idx]=list[idx xq;--idx;}list[idx]={a,c,v,w,key};}zY ze){++ropen; F h[]={ze->a,ze->a+ze->d-ze->b,ze->d};zX<3 z6 zy k=j+1;k<3 zE k){ F a=D>0?h zI:n-h z7,c=D>0?h z7:n-h zI zY(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zM}qs zz x<n){ zy c=x+2;c<n zE c)top(x,c)z3 a zF a<x-1 zE a)top(a,x zM F ml z5 mr zJ;qe won=J z3 u zF u<X zE u){ ++chordReps;qk[a,c,v,w,ignore]=list xm;F len=c-a,umax=a,hi=c z3 d=c+1;d<=zG n,c+widthChord)zE d){ zz lm(d)<len)qn;qe bad=J zY d>c+1)zy y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qY(ix zN xD t>a&&t<=c){bad=qq;qn zU zz bad)qn;hi=d;}zz hi==c)M;ml[c]=mr[c]=n; zy i=c-1;i>a;--i){ml zC xj ml[i xe,lm(i+1));mr zC xj mr[i xe,rm(i+1)zM F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; zy b=a+1;b<=zG c-1,a+widthChord)zE b){lim xj lim,rm(b)xD!lim)qn; zy y:(D>0?V[node(b)].suc:V[node(b)].pre)xf t=qY(ix zN xD t<=c)umax zK umax,t zM zz umax>b)M; F qr xj{hi,b+lim,b+len+mr[b]})z3 d zK c+1,b+len-ml[b]);d<=qr zE d z9 b==a+1&&d==c+1)M; ++chordPairs;rpairs+=ze!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py xD qg.c+dc>B)M;F m=qH(b,d),t=qH(d,b); F zc xj zG v,w),zG m,t)xD zc<-xy S/2)M; I z=v+w+m+t-qH(a,a)-qH(b,b)-qH(c,c)-qH(d,d)-f.coeff*dc-f.beta*max(-250000,zG zc,0))+f.temp*jitter zP zz ze){++rok;z-=xy toll[0]*R;} zz f.qN&&z>f.qF-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t xD z>f.qF){
f.backup=f.zp;f.zf=f.qj;f.qX=f.qF;f.qF=z;won=qq; zz D>0){f.zp.a=a;f.zp.b=b;f.zp.c=c;f.zp.d=d;}qs{f.zp.a=n-d;f.zp.b=n-c;f.zp.c=n-b;f.zp.d=n-a;} F where=zc==v?a:zc==w?a+d-b:zc==m?d:a+d-c;f.qj=D>0?where:n-where zU}}zz ze&&won)++rhits;G won;} Y Learn{I out z5 in z5 err zF ll samples=0,refreshed zF qt Note{F x,y,w;I qf;}; Note notes[128];F X=0,every=2100,qZ zF F prior zJ z5 blend zR I rho=.039,seen=.1,debt=.25,ridge=.03; ql init(){xB zg(prior zC,W zC,qI W zC zM ql sample(F k,I qf){ zS zQ k],y=zQ k xe;notes[X xt{x,y,prior xi,qf};}ql finish(qe truncated){ I future=notes[X xq.qf z3 i=X-1;i>=0;--i){qk[x,y,w,qf]=notes zC zY i+1<X||!truncated){ I gap=(future-qf)*qH;I estimate=(-w+out zD+in zN xD estimate>seen*R){ I e=zn(gap-estimate,-R,R)zE samples;err+=abs(e); out zD=zn((1.-rho*ridge)*out zD+rho*e,-debt*R,debt*R); in zN=zn((1.-rho*ridge)*in zN+rho*e,-debt*R,debt*R zM}future zK future,qf zM X zF} ql sync(z9 steps-qZ<every)G zE refreshed;qZ=steps; F x z5 y zJ;xB x zC=F(out zC),y zC=F(in zC); xB zX zB j)W xb=prior xb-x zC-y zI; F*p=zT;xB oldW[p zC]=W[p zC][p[i xe]zU Y Flux{ qy F CAP=4096,ITEM=CAP*4,HASH=8192;zs U=zr;qt Mask{U a[8]{}; ql set(F i){a[i>>6]|=U(1)<<(i&63 zM ql del(F i){a[i>>6]&=~(U(1)<<(i&63)zM qe has(F i)Z{G(a[i>>6]>>(i&63))&1;}qe intersects(Z Mask&b)Z{ U v zF zX<8 z6 v|=a zI&b.a zI;G v!=0 zU;qt Group{Mask qC,zq;U pre[16],qL;F d,head,alt; qe anchor;};qt Label{ll dc;I val;float zb;F za,group,k,qj;};Group GA[CAP],GB[CAP];
Label pool[ITEM],qM[CAP];F links zJ[CAP],qY[HASH],items,groups;Mask need z5 qP z5 due z5 cand zJ; F succ zJ z5 cnt zJ;U token z5 op z5 table[64][256]; I w zJ z5 arc z5 mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qe rev; F rounds=7,sequence zF I mobility=0,freedom=89;I used=0.,late=.862; F beam=640,radius=120,qT=12,preserve zR qa F rk(F x){G rev&&x?n+1-x:x;} ll trials=0,joined=0,scans=0,survive=0,completed=0,wins zF I tangent,gain;zl zm; F atB z5 rankB z5 preB z5 sucB zJ;qe weighted=J;I share=.285,shift=0.,bval zJ;ql zf(){shift=0.; zy xo){zS zm.a[rk(t)],k=rk(ix zD);atB xa=k;rankB z7=t;preB z7=atB[t xq;sucB[atB[t xq]=k;} sucB[atB[n]]zF xB{I v zK mean,w zC[sucB zC]);bval zC=v;shift+=share*(v-arc zC zM} qa I credit(F k,Z Mask&r){zS sucB z7;I a=k==n||r xk k+1)?arc z7:mean; I b=!x||r xk x)?bval z7:mean;G a+share*(b-a zM qa F diffB(Z Group&z,F t,F k){ G z.alt+z.qC xk atB xa)-(rankB z7<=t zM ql prepare(xf*p=zT; Group&root=GA[0];root={};root.anchor=qq;root.head zF qM[0]={0,0.,0.f,0,0,0,-1};groups zR I q=xc max(qg.g,1);coef zK qg.g,1)*invB;mean=0.;U x=1399123439;xB{ qP zC={};due zC={};need zC={};cand zC={};cnt zC zF F u=p[rk(i)]; op zC=rev?(U(V xm.o)<<32)+V xm.p:(U(V xm.p)<<32)+V xm.o;x^=x<<13;x^=x>>7;x^=x<<17;token zC=x;zX zB j){ F v=p[rk(j)];F r=rev?E[v]xm.e:E xm[v].e;w xb=(rev?W[v]xm:W xm[v])+lround(xc qH*r)-q*r; zz w xb>=R*gate||j==i+1)cand zC xs j zM arc zC=w zC[i==n?0:i xe;mean+=arc zC;} mean=mean/(n+1)+impair*R;zf zP zW{F u=p[rk(i)];Z Node&h=V xm;
due[rev?n+1-h.l:h.r]xs i);qP[max(rev?n+1-h.r:h.l,i-radius)]xs i);Z qk&pred=rev?h.suc:h.pre; zz pred.empty())root.zq xs i)z3 v:pred){ F j=rk(ix[v]xD!need zC xk j)){need zC xs j);succ zI[cnt zI xt i zU root.qC xs i);root.qL^=token zC;} qM[0].val=shift-credit(0,root.qC)z3 t=2;t zB t)zy q zF q<8 zE q)qP xa.a[q]|=qP[t xq.a[q]; U total zF xA zB j z9!(j&31))root.pre[j/32]=total;total+=op zI;} zX<=n/8 z6 zy k zR k<256 zE k xf i=j*8+z8 k);table zI z7=table zI[k&(k-1)]+(i<=n?op zC:0 zM }qa U qB(Z Group&g,F k xf i=k>>5,b=i*4;zj r=zj(g.qC.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre zC+table[b][r&255]+table[b xe[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Y Fare{ I share=.41,cap=1.25;float future zJ zJ;ql init(){zW{ zS zQ rk(i)],r=rev?n+1-xw:xl;ll qx zF zy t=n;t>=i;--t z9 t<r&&!need[t xe xk i)){ qx+=ll(F(op zC))*F(op[t xe>>32)-ll(F(op zC>>32))*F(op[t xe);qx zK qx,0LL zM qs qx zF future xa zC=float(share*zG cap*R,coef*qx)zM}}qa I subtotal(Z Group&g,F t,F zo){ zz zo>t)G 0.;I q=0. z3 i=zo>>6;i<=(t>>6)z1{ U qW=g.qC xd zY i==t>>6)qW&=~U(0)>>(63-(t&63)); qc(qW){q+=future xa[64*i+qi(qW)];qW&=qW-1 zU G q zU qa float trim(){ zz items<=beam)G-1e30f; nth_element(pool,pool+beam,pool+items,[](Z Label&a,Z Label&b){G a.zb>b.zb;});items=beam; G pool[beam].zb;}qe optimize(I qr){I old=qd;prepare zP Fare::init zP Group*qN=GA,*qj=GB; zy xo z9 xg items zF float worst=-1e30f z3 g zF g<groups zE g){ zz!(g&255)&&xg Group&z=qN[g]zE scans;F f=0,qz zF zV<8 z1{
U qW=z.qC xd zY!f&&qW)f=i*64+qi(qW);U d=qW&due xa xd zY d){ zz qz||(d&(d-1))){qz=-1;qn;}qz=i*64+qi(d zM}zz qz<0)M; zz t-f>radius z9 qz&&qz!=f)M;qz=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z.qC xk t);qk add=xu k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k xD zG nd,bd)>qT)G; U a=qB(z,k);ll diff=ll(F(op z7))*F(a>>32)-ll(F(a))*F(op z7>>32);I val=-1e100;F sel=-1; zy h=z.head;h>=0;h=qM[h].qj){++joined;I r=qM[h].val+w[qM[h].k]z7 zY r>val)val=r,sel=h;} val-=coef*diff zY z.qC xk k-1))val+=(1.-share)*(mean-arc[k xq); F b=preB z7 zY z.qC xk b))val+=share*(mean-bval[b]xD t==n)val+=w z7[0]-credit(k,z.qC); I env=weighted?nd+share*(bd-nd):I(zG nd,bd)); float priority=val+fare-(k<=t?Fare::future xa z7:0.f)+R*env*(gamma+quad*env); zz preserve&&((k==t&&z.anchor)||(k==atB xa&&!z.alt)))priority=1e30f zY priority<worst)G; pool[items xt{qM[sel].dc+diff,val,priority,sel,g,k,nd}zY items==ITEM)worst=trim(zM zY qz){ zz z.zq xk qz)&&qP xa xk qz))add(qz zM qs{zV<8 z1{ U qW=z.zq xd&qP xa xd zY!qW)M zY gate>-9.){U can zF zy h=z.head;h>=0;h=qM[h].qj)can|=cand[qM[h].k]xd zY i==f/64)can|=U(1)<<(f&63);qW&=can;} qc(qW xf k=i*64+qi(qW);qW&=qW-1;add(k zM}}}zz!items zH trim zP survive+=items; zz t==n)qn;zh(qY,0,qI qY);groups zF zy h zF h<items zE h){qk u=pool[h];F k=u.k; links xa[h]=(u.za<<9)+k;Z Group&z=qN[u.group];Mask r=z.qC;r.del(k); U qL=z.qL^token z7;F idx=qL&(HASH-1);qc(qY[idx]){qk&old=qj[qY[idx]xq; zz old.qL==qL&&!memcmp(&old.qC,&r,qI r))qn;idx=(idx+1)&(HASH-1 zM zz!qY[idx]){
Group&y=qj[groups];qY[idx]=++groups;y=z;y.qL=qL;y.qC=r;y.alt=diffB(z,t,k); y.d=u.qj;y.head=-1;y.anchor=!y.d;y.zq.del(k);zV<cnt z7 z1{ F v=succ z7 zC zY!r.intersects(need[v]))y.zq xs v zM zy i=(k>>5)+1;i<=n/32 z1 y.pre zC-=op z7;} Group&y=qj[qY[idx]xq;u.qj=y.head;y.head=h;u.val-=credit(k,r);qM[h]=u;}swap(qN,qj zM ++completed;tangent=-1e90;F at=-1; zV<items z1 zz pool zC.val>tangent&&qg.c+pool zC.dc<=B)tangent=pool zC.val,at=i zY at<0 zH zl trial=qg;trial.a[rk(n)]=zQ rk(pool[at].k)]; zy i=n-1,h=pool[at].za;i;--i xf z=links zC[h];trial.a[rk(i)]=zQ rk(z&511)];h=z>>9;}trial.zt zP zz trial.qf()>qd+1e-14){++wins;qx=trial;qd=trial.qf zP gain+=100.*(exp(qd)-exp(old))/(Q+100000*(n-1)zM G qq;}qe recorded=J;ql capture(I qJ){ zz!recorded&&qJ>=.25){zm=qx;recorded=qq zU ql final(I qr){I qK=zL; zz qK+.004>=qr)G;qg=qx;qQ zP mobility=0. zY!recorded)zm=qg;zW{zS zT zC; mobility+=zG i-le(x),120)+zG ri(x)-i,120 zM mobility*=.5/n zY mobility>freedom)G; I stop=qK+(qr-qK)*(mobility>53?.55:.92);I factor=sqrt(480./n)*zn(sqrt((stop-qK)/.49),.25,1.1); F base=zn(F(beam*factor),64,1800),miss zF I pace=0.;zV<rounds z1{I a=zL,left=stop-a; zz left<.004||miss>=3)qn;rev=(i+sequence)&1;qg=qx;qQ zP weighted=i>=3;beam=base zY i>=2){ beam=zn(F(base*(.72+uni()*.93)),64,2048);radius=43+zu(137);gate=-.95-.55*uni zP gamma=-.038-.14*uni zP impair=-.095-.215*uni zP quad=-.004-.018*uni(zM zz pace>0 z9 left<pace*74)qn;
beam xj beam,F(zG 3000.,left*.82/pace))zM I mark=qd zY!optimize(stop))qn;I speed=(zL-a)/beam; pace=pace?.4*pace+.6*speed:speed zY qd>mark+1e-14)miss zF qs++miss;}used+=zL-qK zU Y Site{ I qf z5 avg;I bonus(F t){G zn(.83*qf xa,-.65*R,.65*R zM ql note(F t,I qj){I y zK 0.,qj)-max(0,-W[zQ t]][zQ t xe]); I a=zn(y,-2.*R,2.*R);avg+=.0017*(a-avg);qf xa+=.116*(a-avg-qf xa zM}Y Recourse{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; qt Pending{Move original,other;F otherPivot,base,X;I paid,alt;qe valid; ql reverse(xy Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zP m.apply zP zy i:{a,b,c,d})xC; --Learn::X zU;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Y Cup{ qy F K=4;F owner z5 seen z5 zi,nxt z5 target zJ z5 degree zJ;F q,task[K]z5 qD[K]; qe augment(F i){zy k zF k<degree zC zE k xf j=target zC z7 zY seen zI==zi)M; zz!owner zI){owner zI=i;G qq zU zy k zF k<degree zC zE k xf j=target zC z7 zY seen zI==zi)M; seen zI=zi zY augment(owner zI)){owner zI=i;G qq zU G J;}qe cover(qe){zW{ owner zC=nxt zC=degree zC zF z2=i+1;j zB j){ zS zT zC,y=zT zI zY zd xi||xl<=z4 l)target zC[degree zC xt j zU zy i=n;i;--i){++zi;augment(i zM q zF zW zz owner zC)nxt[owner zC]=i;qs++q; zz q>K||q<2 zH q zF zW zz!owner zC){qD[q]zF
z2=i;j;j=nxt zI)task[q][++qD[q]]=zT zI zE q;}G qq zU
#undef F
#undef G
#undef I
#undef J
#undef M
#undef R
#undef X
#undef Y
#undef Z
#undef qa
#undef qb
#undef qc
#undef qd
#undef qe
#undef qf
#undef qg
#undef qh
#undef qi
#undef qj
#undef qk
#undef ql
#undef qm
#undef qn
#undef qo
#undef qp
#undef qq
#undef qr
#undef qs
#undef qt
#undef qu
#undef qv
#undef qw
#undef qx
#undef qy
#undef qz
#undef qA
#undef qB
#undef qC
#undef qD
#undef qE
#undef qF
#undef qG
#undef qH
#undef qI
#undef qJ
#undef qK
#undef qL
#undef qM
#undef qN
#undef qO
#undef qP
#undef qQ
#undef qR
#undef qS
#undef qT
#undef qU
#undef qV
#undef qW
#undef qX
#undef qY
#undef qZ
#undef za
#undef zb
#undef zc
#undef zd
#undef ze
#undef zf
#undef zg
#undef zh
#undef zi
#undef zj
#undef zk
#undef zl
#undef zm
#undef zn
#undef zo
#undef zp
#undef zq
#undef zr
#undef zs
#undef zt
#undef zu
#undef zv
#undef zw
#undef zx
#undef zy
#undef zz
#undef zA
#undef zB
#undef zC
#undef zD
#undef zE
#undef zF
#undef zG
#undef zH
#undef zI
#undef zJ
#undef zK
#undef zL
#undef zM
#undef zN
#undef zO
#undef zP
#undef zQ
#undef zR
#undef zS
#undef zT
#undef zU
#undef zV
#undef zW
#undef zX
#undef zY
#undef zZ
#undef z1
#undef z2
#undef z3
#undef z4
#undef z5
#undef z6
#undef z7
#undef z8
#undef z9
#undef xa
#undef xb
#undef xc
#undef xd
#undef xe
#undef xf
#undef xg
#undef xh
#undef xi
#undef xj
#undef xk
#undef xl
#undef xm
#undef xn
#undef xo
#undef xp
#undef xq
#undef xr
#undef xs
#undef xt
#undef xu
#undef xv
#undef xw
#undef xx
#undef xy
#undef xz
#undef xA
#undef xB
#undef xC
#undef xD
#include <memory>
#define F int
#define G return
#define I double
#define J false
#define M continue
#define R edgeScale
#define X count
#define Y namespace
#define Z const
#define qa inline
#define qb vector
#define qc while
#define qd bestVal
#define qe bool
#define qf value
#define qg cur
#define qh Ledger
#define qi __builtin_ctzll
#define qj next
#define qk auto
#define ql void
#define qm pivot
#define qn break
#define qo push_back
#define qp reroute
#define qq true
#define qr end
#define qs else
#define qt struct
#define qu choices
#define qv feasible
#define qw right
#define qx best
#define qy constexpr
#define qz mandatory
#define qA cheap
#define qB before
#define qC rest
#define qD size
#define qE start
#define qF highest
#define qG include
#define qH price
#define qI sizeof
#define qJ progress
#define qK begin
#define qL hash
#define qM live
#define qN active
#define qO cost
#define qP release
#define qQ reset
#define qR scanned
#define qS states
#define qT limit
#define qU arcHistory
#define qV backwards
#define qW bits
#define qX second
#define qY slot
#define qZ last
#define za prev
#define zb rank
#define zc weak
#define zd desc
#define ze rescue
#define zf alternate
#define zg memcpy
#define zh memset
#define zi stamp
#define zj unsigned
#define zk colRent
#define zl Plan
#define zm parent
#define zn clamp
#define zo first
#define zp move
#define zq ready
#define zr uint64_t
#define zs using
#define zt assess
#define zu pick
#define zv reserve
#define zw retain
#define zx rowRent
#define zy for(F
#define zz if(
#define zA V[x].
#define zB <=n;++
#define zC [i]
#define zD [x]
#define zE ;++
#define zF =0;
#define zG min(
#define zH )G J;
#define zI [j]
#define zJ [N]
#define zK =max(
#define zL cpu()
#define zM );}
#define zN [y]
#define zO i=1;i
#define zP ();
#define zQ qg.a[
#define zR =1;
#define zS F x=
#define zT qg.a
#define zU ;}}
#define zV zy i zF i
#define zW zy zO zB i)
#define zX zy j zF j
#define zY ;zz
#define zZ zy x zR x zB x
#define z1 zE i)
#define z2 zy j
#define z3 ;zy
#define z4 V zN.
#define z5 zJ,
#define z6 zE j)
#define z7 [k]
#define z8 __builtin_ctz(
#define z9 ){zz
#define xa [t]
#define xb zC zI
#define xc .000002*
#define xd .a zC
#define xe +1]
#define xf ){F
#define xg zL>=qr zH
#define xh zJ={}
#define xi zD zN
#define xj =zG
#define xk .has(
#define xl zA r
#define xm [u]
#define xn Flux::
#define xo t zR t zB t
#define xp V zC.
#define xq -1]
#define xr [zT zC]
#define xs .set(
#define xt ++]=
#define xu [&](F
#define xv .qD()
#define xw zA l
#define xx y:zA pre)
#define xy qh::
#define xz Recourse::
#define xA z2 zR j
#define xB zV zB i)
#define xC oldW xr=W xr[zQ i xe]
#define xD )zY
#line 417 "TwinSearch-release.cpp"
Y Loom{zs Byte=zj char;qy I neg=-1e90;qy F cap=80000000; F d[4],x[4]z5 ch z5 r z5 O[4]z5 P[4]z5 lo[4]z5 hi[4]zJ; F dep[4][4]z5 qE[4]z5 finish[4]z5 beg z5 L z5 H zJ; F bot zJ z5 top zJ z5 zi zJ z5 rank0 z5 left[4][4]z5 qw[4][4]zJ;qt Arena{F r=0,m=0,c zF unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;ql zv(F a,F b,F t){ zz r<a)buf.qQ(),buf.qQ(new I[r=a]xD m<b)addr.qQ(),addr.qQ(new F[m=b]); zz c<t)trace.qQ(),trace.qQ(new Byte[c=t]zM}arena;I a zJ z5 b zJ z5 z zJ z5 w zJ z5 co; F why,qS,rows,used;qa I fee(F i,F k,F y){ G co*(ll(O zC[d zC]-O zC z7)*z4 p-ll(P zC[d zC]-P zC z7)*z4 o zM ql setup(F rad xf id[]={0,1,2,3}; zV<Cup::q z1 zX<i z6 zz Cup::qD[id zC]>Cup::qD[id zI])swap(id zC,id zI); zV<4 z1{d zC=i<Cup::q?Cup::qD[id zC]:0 z3 u zR u<=d zC zE u){ F y=x zC xm=Cup::task[id zC]xm;ch zN=i;r zN=u;O zC xm=O zC[u xq+z4 o;P zC xm=P zC[u xq+z4 p zU zV<4 z1{zy u zR u<=d zC zE u xf y=x zC xm;lo zC xm zK z4 l,lo zC[u xq+1); zX<4 z6 dep xb xm=dep xb[u xq z3 p:z4 pre)dep zC[ch[p]]xm zK dep zC[ch[p]]xm,r[p]zM hi zC[d zC]=n z3 u=d zC;u;--u)hi zC[u xq xj V[x zC xm].r,hi zC xm)-1;}F m zF zW{ F y=zT zC;rank0 zN=i zY ch zN)beg[++m]=i;}beg[m xe=n+1;xA<4 z6{F k zF zy u zF u<=d zI zE u){ zz u>rad)lo zI xm zK lo zI xm,rank0[x zI[u-rad]]xD u+rad<d zI)hi zI xm xj hi zI xm,rank0[x zI[u+rad xe]-1); qc(k<d[0]&&dep[0]zI[k xe<=u)++k;qE zI xm=dep zI[0]xm;finish zI xm=k zU zy zO<4 z1 xA<4 z6 zz i!=j xf a=0,b zF zy u zF u<=d zC zE u){
qc(a<=d zI&&(hi zI[a]<lo zC xm||a<dep xb xm))++a;qc(b<d zI&&lo zI[b xe<=hi zC xm&&dep zI zC[b xe<=u)++b; left xb xm=a;qw xb xm=b zU F l=0,h zF zV<=m z1{qc(h<d[0]&&lo[0][h xe-h-1<=i)++h; qc(l<d[0]&&hi[0][l]-l<i)++l;L zC zK l,beg[max(0,i-rad)]-i);H zC xj h,beg[zG m,i+rad)xe-1-i zM I g zK 1,qg.g);co=g*invB;qk qO=xu u,F v){G E xm[v].g-xc g*E xm[v].e;}; zy v zR v zB v){I base=qO(x[ch[v]][r[v]xq,v)z3 u zF u zB u)w xm[v]=qO(u,v)-base;} zy u zF u zB u)zy k zF k<=d[0]zE k){a xm z7=w[x[0]z7]xm;b xm z7=w xm[x[0]z7];z xm z7=fee(0,k,u zM} zs D2[[gnu::vector_size(16)]]=I;zs I2[[gnu::vector_size(16)]]=long long; qa D2 load(Z I*p){D2 v;zg(&v,p,16);G v;} qa I2 readTag(Z ll*p){I2 v;zg(&v,p,16);G v;} qa ql store(ql*p,Z qk&v){zg(p,&v,16 zM qa D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,zl&out,I qr){qS=rows=used=why zF zz!Cup::cover(J)||Cup::q>4){why=2;G neg;} setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.zv(4*sz,A*B*C,zG cap,A*sz)); I*buf=arena.buf.get zP F*addr=arena.addr.get zP Byte*trace=arena.trace.get zP zh(zi,-1,qI zi); F v[4]={},step[]={0,0,C,1}z3&u=v[1];u<A zE u) zy v2=left[1][2]xm;v2<=qw[1][2]xm zE v2){v[2]=v2; zy v3 zK left[1][3]xm,left[2][3][v2]),e xj qw[1][3]xm,qw[2][3][v2]);v3<=e zE v3){ zz!(rows++&1023)&&zL>=qr){why zR G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; zy zO<4 z1{F j=v zC;l zK l,max(qE xb,lo xb-h));p xj p,zG finish xb,hi xb-h)zM zz l>p)M zY qS+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=qS-l;Byte*path=trace+qS;
qS+=p-l+1;ll tag zJ;zh(tag+l,0,(p-l+1)*qI(ll));I*dst=buf+id*K; F qZ[]={0,x[1]xm,x[2][v2],x[3][v3]}z3 zO<4 z1{I*row=dst+i*sz zY!v zC){ fill(row+l,row+p+1,neg xD!h)row[0]zF M;}F j=v2-(i==2),k=v3-(i==3); zz zi zI z7!=u-(i==1)){fill(row+l,row+p+1,neg);M;}F ll zK l,bot zI z7),rr xj p,top zI z7); zz ll>rr){fill(row+l,row+p+1,neg);M;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=qZ zC;I f zF zy c zR c<i zE c)f+=fee(c,v[c],y);I d1=i==1?0:w[qZ[1]]zN,d2=i==2?0:w[qZ[2]]zN,d3=i==3?0:w[qZ[3]]zN; I*src=dst-step zC*K;F k0=ll;for(;k0<rr;k0+=2 xf k=k0; D2 e0=load(src+k)+load(a zN+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z zN+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))zM zy k=k0;k<=rr zE k){ I e0=src z7+a zN z7,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0 zK e0,e1),p1 zK e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row z7 zK p0,p1)+z zN z7+f;tag z7|=t<<(i*2 zM} dst[l]=h?neg:0.;path[0]=tag[l]z3 k=l+1;k<=p zE k){ I e0=dst[k xq,e1=dst[sz+k xq+b[qZ[1]]z7,e2=dst[2*sz+k xq+b[qZ[2]]z7,e3=dst[3*sz+k xq+b[qZ[3]]z7; I p0 zK e0,e1),p1 zK e2,e3);path[k-l]=tag z7|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst z7 zK p0,p1 zM++used;zi[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p zU I qx=neg;F h=-1; zV<4 z1 zz buf[(i+1)*sz xq>qx)qx=buf[(i+1)*sz xq,h=i zY h<0){why=4;G neg;}
zV<4 z1 v zC=d zC;out=qg z3 t=n;t;--t xf where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "TwinSearch-release.cpp"
F za=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a xa=x[h][v[h]--];h=za;}out.zt zP
I g zK 1,qg.g),real=out.g-qg.g-co*(out.c-qg.c)-g*xc(out.e-qg.e);G real zU Y Loom{ F radius=8,passes,wins,all;I spent,saved;qe small(xf stack[4],c zF zW{ zS qx xd,j zF for(;j<c z6{F z=stack zI zY zd[z]zD||V[z].r<=xw)qn;}zz j==c z9 c==4 zH stack[c xt x zU G qq;}ql run(I qr){I qE=zL zY qE+.01>=qr||!small())G;qg=qx; zz!Cup::cover(J))G;F qS zR zV<Cup::q z1 qS*=Cup::qD zC+1; F rad=qS<(qr-qE)*25.e6?n:zG n,radius);F miss zF zV<20&&miss<2&&zL+.005<qr z1{zl out; I gain=solve(rad,out,qr-.003 xD why)qn zE passes;all+=rad==n; zz gain>1.e-8&&out.c<=B&&out.qf()>qd+1.e-13){I old=qd;qg=out;zw()zE wins;miss zF saved+=100.*(exp(qd)-exp(old))/(Q+100000.*(n-1)zM qs{zz rad==n)qn;rad xj n,rad*2)zE miss zU spent=zL-qE zU ql chained(I qr z9 zL>=qr)G;qg=qx;qQ zP initW zP Learn::init zP zV<4096 z1{noise zC=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zM I qE=zL,blockT=heat*R;xB xC; F accepted=0,attempt zF ll improves=0,turn=0,stuck=0,same=0,zi zF I now=qE;qc(qq){ zz(chains&15)==0||qR-zi>=250000){now=zL;zi=qR;}zz now>=qr)G; I qJ=(now-qE)/(qr-qE);xn capture(qJ xD xn rounds&&qJ>=xn late){ zl current=qg;I old=qd;Loom::run(qr);xn final(qr);qg=qd>old+1e-12?qx:current;qQ zP xB xC;xn rounds zF now=zL zY now>=qr)G; qJ=(now-qE)/(qr-qE zM Repair r{};r.qm=zu(n+1);F tour=(ctrl&2)?zu(tourMax):3; zX<tour z6{F d=zu(n+1);qk w=[](F k){G W[zQ k]][zQ k xe];}zY w(d)<w(r.qm))r.qm=d; }++chains;F lo=n,hi zF F depth=(ctrl&2)?dmin+zu(dband):4+zu(14);Move trail[64];
xy Book book;copy_n(xy quota,2,xy balance);qk forbid=xu e){ zS zQ e],y=zQ e xe;F*p=&W xi;book.mark(*p,-xy S*(1+xy now)zM; I T=(ctrl&1)?blockT:R*(heat*(1.-qJ)+.006*qJ);zl keep,origin=qg; I orig=qg.qf(),record=qd;I kbest=-1e100;F changed zF xz Pending qp{}; Pend::Hold wait{},saved{};qe switched=J,armed=J,had=J,waiting=J,contains=J; qe visited=J,pickedBackup=J z3 k zF k<depth zE k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=R*gumb*(1.-roll*qJ)*uni zP r.coeff=qg.g*invB;xy now=k;r.prepare(wait,k+2<depth,k);r.scan zP zz k&&rescueMode&&trail[k xq.b==trail[k xq.c&&xy balance[0]&&zu(100)<rescueProb){qk p=&trail[k xq; zz rescueMode>1){cross<1>(r,p);cross<-1>(r,p zM qs zz rng()&1)cross<1>(r,p);qs cross<-1>(r,p zM zz zu(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zY k)Site::note(r.qm,r.qF); zz qp.valid){zs Y Recourse zE offered;I continuation=qp.paid+max(0.,r.qF); qe back=continuation+margin*R<qp.alt+Site::bonus(qp.otherPivot xD mode==2)back=back&&k<=2; zz mode==3)back=back&&qJ>.42 zY back){ ++rewound;qp.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qq; r.zp=qp.other;r.qj=qp.otherPivot;r.qF=qp.alt;r.qX=-1.e100 zE qp.X;} qp.valid=J;}zz r.qF<-1e10)qn;I qB=qg.qf zP F oldSize=book.used;xy now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.zp;trail z7=q;q.eval zP forbid(q.a);forbid(q.b);forbid(q.d xD q.b!=q.c)forbid(q.c);lo xj lo,q.a);hi zK hi,q.d);q.apply()zE steps;
qk update=xu i xf&w=W xr[zQ i xe];book.post(w);oldW xr=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c xD q.b!=q.c)update(q.a+q.d-q.b);zw zP r.qm=r.qj; zz(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qm);I val=qg.qf zP Learn::sample(r.qm,val); zz val>kbest){keep=qg;kbest=val;changed=k+1;pickedBackup=visited;contains=switched zY visited)++xz won;} zz xz mode&&qp.X<xz maxBack&&r.qF-r.qX<xz spread*R&&k+1<depth){ I paid=(val-qB)*qH zY paid<r.qX-xz trigger*R){ qp.original=q;qp.other=r.backup;qp.base=oldSize;qp.paid=paid;qp.otherPivot=r.zf; qp.alt=r.qX-xz faith*r.temp*3.;qp.valid=qq zU zz(steps&63)==0||qR-zi>=250000){now=zL;zi=qR zY now>=qr)qn;}zz ctrl&4){ I residual=(val-orig)*qH-zG 0,W[zQ r.qm]][zQ r.qm xe]); zz(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zP zz residual<-(cut*R+branchTax*T)&&!qp.valid)qn zU book.undo zP zz Learn::X)Learn::finish(Learn::X>=depth)zE attempt; zz changed&&kbest>orig+T/qH*logt[rng()&65535]){qg=keep zY kbest!=orig){++accepted;turn+=changed;}qs++same; zz qd>record){++improves zY contains)++Pend::records zY pickedBackup)++xz descended zU qs{++stuck; qg=origin;}zz(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-qJ,coolPow)+targetEnd; blockT=zn(blockT*exp(speed*(target-I(accepted)/attempt)),.004*R,tmax*R);accepted=attempt zF} zz(ctrl&8)&&qg.qf()<qd-24.*T/qH){qg=qx;lo zF hi=n;}zz hi>lo z9(hi-lo)*12>n)qQ zP qs rebuild(lo+1,hi)z3 i=lo;i<=hi z1 xC;}Learn::sync(zM}Y Fray{
zs Y Flux;F task z5 bound z5 slack z5 zo zJ z5 ht[CAP*8];ll must z5 passes,qS,arcs,trims; Mask by zJ;qt Pick{ll qf;U qL;F zm,k;}qu[CAP*2];F cutoff(F t,Z Mask&qC xf d=t-1; for(;;xf b=zo xa[d],unselected zF zV<8 z1 unselected+=__builtin_popcountll(qC xd&by[b]xd); F X=t-1-(b-slack[b])+unselected zY X==slack[b])G b zY X<0||X>=d)G 0;d=X zU qe solve(I qr,F cap,qe qV,ll ceiling){++passes;Group*qN=GA,*qj=GB; Group&root=qN[0];root={};F zb z5 l z5 o z5 p z5 freq xh;zW{task zC=i; o zC=qV?xp p:xp o;p zC=qV?xp o:xp p;}sort(task+1,task+n+1,xu x,F y){ F z=o zD*p zN-o zN*p zD;G z?z<0:x<y;});xB{cnt zC zF need zC={};qP zC={};by zC={};} U total=0,seed0=479811351;ll low=Cbase;op[0]zF zW{zS task zC;zb zD=i; bound zC=qV?n+1-xw:xl;l zC=qV?n+1-xl:xw; ++freq[bound zC];qP[l zC]xs i);by[bound zC]xs i xD!(i&31))root.pre[i/32]=total; op zC=(U(p zD)<<32)+o zD;low+=ll(F(total))*p zD;total+=op zC;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zC=seed0;root.qC xs i);root.qL^=token zC;}zW{zS task zC;must zC zF xA<i z6{F y=task zI zY bound zC<=l zI||(qV?anc xi:zd xi)) must zC+=o zD*p zN-o zN*p zD;}low+=must zC;Z qk&za=qV?zA suc:zA pre; zz za.empty())root.zq xs i)z3 y:za){ F j=zb zN zY!need zC xk j)){need zC xs j);succ zI[cnt zI xt i zU freq zC+=freq[i xq;slack zC=i-freq zC; zX<8 z6{qP zC.a zI|=qP[i xq.a zI;by zC.a zI|=by[i xq.a zI zU zz low>ceiling zH zy t=n;t;--t)zy d zF d zB d)zo xa[d]=slack xa<=d?t:zo[t xe[d];
zX<=n/8 z6 zy k zR k<256 zE k xf i=j*8+z8 k);table zI z7=table zI[k&(k-1)]+(i<=n?op zC:0 zM F X=1,sz=8;qc(sz<8*cap)sz*=2;qM[0].dc=low z3 xo z9 xg F num zF ll worst=ceiling;zh(ht,0,sz*qI(F));qk prune=[&](){++trims; nth_element(qu,qu+cap,qu+num,[](Z Pick&a,Z Pick&b){ G a.qf==b.qf?a.qL<b.qL:a.qf<b.qf;});worst=qu[cap].qf;num=cap;zh(ht,0,sz*qI(F)); zX<num z6{F u=qu zI.qL&(sz-1);qc(ht xm)u=(u+1)&(sz-1);ht xm=j+1 zU z3 g zF g<X zE g){ zz!(g&63)&&xg qk&z=qN[g];F b=cutoff(t,z.qC)zE qS;zV<8 z1{ U mask=z.zq xd&qP xa xd&by[b]xd;qc(mask xf k=i*64+qi(mask);mask&=mask-1 zE arcs; U a=qB(z,k);ll extra=ll(F(op z7))*F(a>>32)-ll(F(a))*F(op z7>>32)-must z7; ll v=qM[g].dc+extra zY v>worst)M;U qL=z.qL^token z7;F u=qL&(sz-1);qc(ht xm){ qk&old=qu[ht xm xq zY old.qL==qL){Mask x=z.qC,y=qN[old.zm].qC;x.del(k);y.del(old.k); zz!memcmp(&x,&y,qI x))qn;}u=(u+1)&(sz-1 zM zz!ht xm){ht xm=++num;qu[num xq={v,qL,g,k};} qs zz v<qu[ht xm xq.qf)qu[ht xm xq={v,qL,g,k}zY num==cap*2)prune(zM}}zz!num zH zz num>cap)prune zP X=num;zX<num z6{qk u=qu zI;F k=u.k; links xa zI=(u.zm<<9)|k;qM zI.dc=u.qf; qk&y=qj zI;y=qN[u.zm];y.qL=u.qL;y.qC.del(k);y.zq.del(k)z3 d zF d<cnt z7 zE d){ F v=succ z7[d]zY!y.qC.intersects(need[v]))y.zq xs v zM zy d=(k>>5)+1;d<=n/32 zE d)y.pre[d]-=op z7;} swap(qN,qj zM zl q=qg z3 i=n,h zF i;--i xf z=links zC[h];q.a[qV?n+1-i:i]=task[z&511];h=z>>9;} q.zt zP zz q.c!=qM[0].dc||q.c>ceiling zH qe seen xh;zW{ zS q xd zY!x||x>n||seen zD||xw>i||xl<i zH zy xx zz!seen zN zH
seen zD=qq;}qg=q;zw zP G qq;}ql find(I qr){zy cap:{128,1024,4096})zy r zF r<2 zE r){ zz qv||zL>=qr)G;solve(qr,cap,r,cap==128?qA.c:B zM}}Y Peel{zs Y Flux; qe pilot(Z qb<F>&p,F*qB,F*after,I qr,zl&res){qy F Q=11; F n0=p xv,q=0,l[Q]={},a[Q]z5 o[Q]xh,band xh,qY xh,need0 zJ[Q]={};U weight[Q],prod zR{ zs Y Cup z3 zO<=n0;i++){owner zC=nxt zC=degree zC zF z2=i+1;j<=n0;j++)zz zd[qA.a[p[i xq]][qA.a[p[j xq]])target zC[degree zC xt j;} zy i=n0;i;--i)++zi,augment(i)z3 zO<=n0;i++)zz owner zC)nxt[owner zC]=i; zy zO<=n0;i++)zz!owner zC z9 q==Q zH z2=i;j;j=nxt zI xf y=qA.a[p[j xq]; o[q][l[q]xe=o[q][l[q]]+z4 o;a[q][l[q]xt y;}q++zU F zo xh,low z5 high zJ z3 k zF k<n0;k++){ zz k)band z7=band[k xq+(p z7!=p[k xq+1 xD k&&band z7!=band[k xq)zo[band z7]=k;qY[band z7]=k; zS qA.a[p z7];low zD zF high zD=n0-1;qc(low zD<n0&&!cand[low zD]xk x))low zD++; qc(high zD>=0&&!cand[high zD]xk x))high zD--;}zz q<2 zH F m=band[n0 xq,D=0,off[Q][Q]; zV<q;i++){weight zC=prod zY prod>(~U(0))/(l zC+1)zH prod*=l zC+1; zX<i;j++)off xb=D,D+=(l zC+1)*(l zI+1); zy k:p)zy y zF y<l zC;y++)zz anc[qA.a z7][a zC zN])need0[qA.a z7]zC=y+1;}Z ll INF=1LL<<60; zz ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zH F base[Q],span zF zV<q;i++)base zC=span,span+=l zC+1;qb<ll>d((m+1)*D),f((m+1)*D),qO(m*span*q),mu(qO xv); ll tilt xh;qk pos=xu b,F i,F s,F j){G((b*span+base zC+s)*q+j zM; qk step=xu k,F i,F s,F j,F t xf y=a zC[s];qk&x=V zN; qe fail=need0 zN zI>t||max({s+t,low zN,zo[band z7]})>zG{s+t+n0-l zC-l zI,high zN,k});
G 4000000000LL*fail+ll(o zC[s]+qB z7+(q-1)*o zI xa)*x.p+ll(after z7)*x.o;}z3 b zF b<m;b++){ F v=qY[b];F gp=after[v]-after[v xe,go=qB[v xe-qB[v];zV<q;i++){ll x zF zy z zR z<=l zC;z++){ qk&u=V[a zC[z xq];x+=ll(gp)*u.o-ll(go)*u.p;zX<q;j++)zz i!=j)qO[pos(b,i,z,j)]=-x zU}F rounds=m?20:0; zy it zF it<=rounds;it++){fill(d.qK(),d.qr(),INF);fill(f.qK(),f.qr(),INF);fill(mu.qK(),mu.qr(),INF); zy zO<q;i++)zX<i;j++xf w=l zI+1,h=off xb;d[h+D*m+l zC*w+l zI]=f[h]zF zy b=m;b>=0;b--)zy s=l zC;s>=0;s--)zy t=l zI;t>=0;t--xf r=h+D*b+s*w+t,k=qY[b];ll&v=d[r]; zz b<m)v=d[r+D]+qO[pos(b,i,s,j)]+qO[pos(b,j,t,i)]zY s<l zC)v xj v,d[r+w]+step(k,i,s,j,t)); zz t<l zI)v xj v,d[r xe+step(k,j,t,i,s)zM zz it<rounds)zy b zF b<m;b++)zy s zF s<=l zC;s++)zy t zF t<=l zI;t++){ F r=h+D*b+s*w+t,k=qY[b],u=pos(b,i,s,j),v=pos(b,j,t,i xD s<l zC)f[r+w]xj f[r+w],f[r]+step(k,i,s,j,t)); zz t<l zI)f[r xe xj f[r xe,f[r]+step(k,j,t,i,s));ll z=f[r]+qO xm+qO[v];f[r+D]xj f[r+D],z);z+=d[r+D]-d[h]; mu xm xj mu xm,z);mu[v]xj mu[v],z zM zz xg}zy b=m-1;b>=0;b--xf lim=qY[b]+1; qb<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);zV<q;i++)zy s zF s<=l zC;s++){ zX<q;j++)zz j!=i)u[base zC+s]-=qO[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]zF zy k zF k<q;k++)zy y zF y<=lim;y++xf a=k*W+y,z=(q-k)*W+y zY pref[a]!=INF)zy s zF s<=zG l z7,lim-y);s++) pref[a+W+s]xj pref[a+W+s],pref[a]+u[base z7+s]xD suf[z]!=INF)zy s zF s<=zG l[q-1-k],lim-y);s++)
suf[z-W+s]xj suf[z-W+s],suf[z]+u[base[q-1-k]+s]zM tilt[b]=tilt[b xe+pref[q*W+lim]zY it==rounds)M; zV<q;i++)zy s zF s<=l zC;s++){ll h=INF; zy v zF v+s<=lim;v++)zz pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF) h xj h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]xD h==INF)M;ll avg=h+u[base zC+s]-pref[q*W+lim]; zX<q;j++)zz i!=j)avg+=mu[pos(b,i,s,j)];zX<q;j++)zz i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu z7)/(m+1);qO z7+=z zY abs(qO z7)>(1LL<<45)zH}}}} qb<ll>().swap(f);qb<ll>().swap(d);qb<ll>cal((n0+1)*D)z3 zO<q;i++)zX<i;j++){ F w=l zI+1,h=off xb z3 k=n0-1;k>=0;k--xf b=band z7,hole=qY[b]==k&&b<m; zy s=l zC;s>=0;s--)zy t=l zI;t>=0;t--xf r=h+D*k+s*w+t;qk get=xu x,F y){ G cal[D*(k+1)+h+x*w+y]+(hole?qO[pos(b,i,x,j)]+qO[pos(b,j,y,i)]:0LL zM;ll z=get(s,t); zz k==s+t+n0-l zC-l zI)z+=4000000000000LL; zz s<l zC&&cand z7 xk a zC[s])&&need0[a zC[s]]zI<=t)z xj z,get(s+1,t)+step(k,i,s,j,t)); zz t<l zI&&cand z7 xk a zI xa)&&need0[a zI xa]zC<=s)z xj z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z zU zz xg}qt Item{ll paid;U key;F qZ,zm;};qb<Item>row={{0,0,0,-1}}; F ht xj n0+2,19);qb<F>index(1<<ht);qb<pair<ll,F>>heap={{0,0}};F num zF qc(!heap.empty()){ pop_heap(heap.qK(),heap.qr());qk[f,g]=heap.back zP heap.pop_back zP zz row[g].qZ<0)M; row[g].qZ=~row[g].qZ zY!(++num&255)&&xg Item qg=row[g];F x[Q],k=0,mass zF zV<q;i++)x zC=qg.key/weight zC%(l zC+1),k+=x zC,mass+=o zC[x zC]zY k==n0){res=qA; qc(k)res.a[p[--k]]=~row[g].qZ,g=row[g].zm;G qq;}zV<q;i++)zz x zC<l zC){
F y=a zC[x zC]zY!cand z7 xk y))M;qe ok=qq;zX<q;j++)zz x zI<need0 zN zI)ok=J; zz!ok)M;U key=qg.key+weight zC;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qc(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1); ll fee=qg.paid+ll(mass+qB z7)*z4 p+ll(after z7)*z4 o zY!index[h]z9 row xv>=200000){G J;} index[h]=row.qD zP row.qo({1LL<<60,key,0,0}zM F id=index[h];qk&u=row[id]zY u.qZ<0||u.paid<=fee)M; u={fee,key,y,g};F z0=k+1==n0?m:band[k xe,h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0]zE x zC; zy z zR z<q;z++)zX<z;j++)key0+=cal[h0+off[z]zI+x[z]*(l zI+1)+x zI];--x zC; zz heap xv>=450000 zH heap.emplace_back(-key0,id);push_heap(heap.qK(),heap.qr()zM}G J;} ll qS,arcs;F parts,done;qe leaf(Z qb<F>&p,I qr xf m=p.qD zP zz m<=1)G qq; F zb z5 qB z5 after z5 lo z5 hi zJ;Mask all;zW zb[qA xd]=i; zy i:p)all xs qA xd);U qL=0,random=37499816439ULL;zX<m z6{ zS qA.a[p zI],l=xw,r=xl;need zD={}; zy xx zz all xk y))need zD xs y);qs l zK l,zb zN+1); zy y:zA suc)zz!all xk y))r xj r,zb zN-1); lo zD=l;hi zD=r z3 t zF t<m zE t)zz l<=p xa&&p xa<=r)cand xa xs x); random^=random<<13;random^=random>>7;random^=random<<17;token zD=random;qL^=random;}F o=0,w zF zW zz!all xk qA xd))w+=V[qA xd].p z3 i=1,t zF i zB i){zS qA xd; zz all xk x)){qB xa=o;after[t xt w;}qs o+=zA o,w-=zA p;}zl q zY pilot(p,qB,after,qr,q))goto publish;{ Mask dom xh z3 z:p xf y=qA.a[z]z3 h:p){zS qA.a[h]; zz y==x||hi zD>hi zN||anc xi||anc zN zD)M;qe ok=qq; zy a:z4 suc)zz all xk a)&&!zd zD[a]&&lo[a]<=hi zD){ok=J;qn;}zz!ok)M;
F a=z4 o-zA o,b=zA p-z4 p;ll d=ll(z4 o)*zA p-ll(zA o)*z4 p zY a<0||b<0 z9 d<=0||m>96)M; zy t zR t<=n&&d>=0 zE t)zz t!=x&&t!=y xf bottom=all xk t)?lo xa:zb xa,top=all xk t)?hi xa:zb xa; zz top>max(lo zD,lo zN)&&bottom<hi zD) d+=zG 0LL,ll(a)*V xa.p+ll(b)*V xa.o zM}zz d>0||(d==0&&x<y))dom zN xs x zM zz xg} qt State{Mask qC;U h;F head;ll val;};qb<State>a,b;qb<zj>trace; static F tab[1<<17];F qE zJ;a.assign(1,State{all,qL,0,0});trace.clear zP zy t zF t<m zE t){ qE xa=trace.qD zP zz qE xa>12000000 zH zh(tab,0,qI tab);b.clear zP zX<(F)a xv z6{zz!(++qS&63)&&xg qk&u=a zI;Mask zq; zy z zF z<8 zE z){U f=u.qC.a[z]&cand xa.a[z];qc(f xf y=z*64+qi(f);f&=f-1; zz!u.qC.intersects(need zN))zq xs y zM}zy z zF z<8 zE z){U f=zq.a[z];qc(f){ F y=z*64+qi(f);f&=f-1 zY zq.intersects(dom zN))M zE arcs; ll qf=u.val+ll(u.head+qB xa)*z4 p+ll(after xa)*z4 o;Mask qC=u.qC;qC.del(y);U h=u.h^token zN; F id=h&131071;qc(tab[id]){qk&v=b[tab[id]xq zY h==v.h&&!memcmp(&v.qC,&qC,qI qC))qn; id=(id+1)&131071;}zz!tab[id]z9 b xv==65536 zH b.qo({qC,h,u.head+z4 o,1LL<<61}); tab[id]=b.qD zP trace.qo(0 zM F k=tab[id]-1 zY qf<b z7.val)b z7.val=qf,trace[qE xa+k]=(j<<9)|y zU} zz b.empty()zH a.swap(b zM q=qA; zy i=m-1,k zF i>=0;--i){zj h=trace[qE zC+k];q.a[p zC]=h&511;k=h>>9 zU publish: q.zt zP F seen xh;zW{zS q xd zY x<1||x>n||seen zD||xw>i||xl<i zH zy xx zz!seen zN zH seen zD zR}zz q.c<qA.c){qg=q;zw(zM G qq;} ql run(I qr){qb<qb<F>>pending(1);zW pending[0].qo(i);
qc(!pending.empty()&&zL<qr){qk p=zp(pending.back());pending.pop_back zP F m=p xv,a=0,b=0,qx zF zV<m z1{F lo=n,hi zF z2=i;j<m z6{qk&v=V[qA.a[p zI]];lo xj lo,v.l);hi zK hi,v.r); zz i&&lo<=p[i xq)qn zY j+1<m&&hi>=p[j xe)M;F d xj j+1-i,m-j-1+i xD d>qx)qx=d,a=i,b=j+1 zU zz qx){ pending.emplace_back(p.qK()+a,p.qK()+b);p.erase(p.qK()+a,p.qK()+b);pending.qo(zp(p)zM qs{ ++parts;zX<m z6 cand zI={};done+=leaf(p,qr zM}}}Y Trim{F dropped zF qe extra(F x,F y){ G xl<z4 l||(zd zD&anc zN).any(zM ql run(){zZ){ dropped+=erase_if(zA suc,xu y){G extra(x,y zM);erase_if(zA pre,xu y){G extra(y,x zM zM}} Y Harbor{ qy F Wd=24; qt S{bitset<N>rem;zr qL;ll floor;F O,P,l,r,a,b,g,e,par,t;I zv,zb;}; S qM[Wd],qj[Wd],cand[Wd*16];ll pairLo zJ zJ;I out z5 in z5 zx z5 zk zJ;qe alt;F dualShared,dualCount;zr tag zJ;F father zJ[Wd],placed zJ[Wd];F stages,vis,complete;zl answer;ll checked; I estimate(Z S&s,I wt){G s.g-wt*xc s.e-wt*invB*(s.floor-Cbase)+(alt?.73:.43)*s.zv-75*abs(s.l-s.r zM qe legal(Z zl&s){ F p xh;zW{zS s xd zY x<1||x>n||p zD||i<xw||i>xl zH p zD=i;} zZ)zy y:zA suc)zz p zD>=p zN zH G qq; } qe run(I qr,qe mode){ alt=mode;zW{in zC=out zC zF tag zC=zr(i)*11995408973635179863ULL;tag zC^=tag zC>>31;tag zC*=3577261047291950181ULL;tag zC^=tag zC>>27;} I wt zK 100000,n*65000); S q{};q.floor=Cbase;q.g=Q;q.b zF q.a zF zZ){ q.rem zD zR q.qL^=tag zD;q.O+=zA o;q.P+=zA p; zy y=x+1;y zB y){ ll a=ll(zA o)*z4 p,b=ll(z4 o)*zA p; ll z=zd xi||xl<=z4 l?a:zd zN zD||z4 r<=xw?b:zG a,b);
q.floor+=z;pairLo xi=pairLo zN zD=z; } zy y zR y zB y)zz x!=y&&!zd zN zD&&xw<z4 r){ I z=E xi.g-wt*xc E xi.e;out zD zK out zD,z);in zN zK in zN,z); } } qk eok=[](F x,F y){G x==0||y==0||(x!=y&&!zd zN zD&&max(xw,z4 l-1)<=zG xl,z4 r-1)zM; qk scoreArc=xu i,F j){G E xb.g-wt*xc E xb.e;}; zz alt){fill_n(zk,n+1,0.); zy z zF z<2 zE z){ xB{I x=-1e100;zX zB j)zz eok(i,j))x zK x,scoreArc(i,j)-zk zI);zx zC=x;} zX zB j){I x=-1e100;xB zz eok(i,j))x zK x,scoreArc(i,j)-zx zC);zk zI=x;} } q.zv zF zy x zF x zB x)q.zv+=zx zD+zk zD;}qs zZ)q.zv+=in zD+out zD; zz q.floor>B zH qM[0]=q;F m zR I chosen=-1e100; zy d zF d<n zE d){ F nc zF zy f zF f<m zE f){ zz xg ++vis;Z S&s=qM[f];F lo=s.l+1,hi=n-s.r,dc xh,rc xh,ol=0,orr zF F ids z5 ct zF zZ)zz s.rem zD){ zz xl<lo||xw>hi){ct=-1;qn;} ids[ct xt x zE dc[zG hi,xl)]zE rc[max(lo,xw)];ol+=xl<=lo;orr+=xw>=hi; } zz ct<0||ol>1||orr>1)M; F a=0,b zF qe fail=J; zy i=lo;i<=hi z1{a+=dc zC;b+=rc[hi+lo-i]zY a>i-lo+1||b>i-lo+1){fail=qq;qn zU zz fail)M; zy qw zF qw<2 zE qw){ F pos=qw?hi:lo,qg=qw?s.b:s.a,low=-1;ll lowfee=1LL<<61; pair<I,F>top[7];F len zF zy ix zF ix<ct zE ix){ zS ids[ix]zY pos<xw||pos>xl)M; zz qw?(orr&&xw<hi):(ol&&xl>lo))M; zz(s.rem&(qw?zd zD:anc zD)).any())M; Edge e=qw?E zD[qg]:E[qg]zD; I slack=qw?pos-xw:xl-pos; I v=e.g-wt*xc e.e-(alt?.68*(qw?zx zD+zk[qg]:zx[qg]+zk zD):.25*(qw?out zD:in zD))+(alt?.12:.18)*(qw?in zD:out zD)+9500./(2+slack); ll fee=qw?ll(zA p)*(s.O-zA o):ll(zA o)*(s.P-zA p); zz fee<lowfee){lowfee=fee;low=x;}
F k xj len,6 xD len==7&&v<top z7.zo)M; qc(k&&v>top[k xq.zo){top z7=top[k xq;--k;}top z7={v,x};len xj 7,len+1); } zz low<0)M; qk add=xu x){ S t=s;ll fee=qw?ll(zA p)*(s.O-zA o):ll(zA o)*(s.P-zA p); zy h zF h<ct zE h)fee-=pairLo zD[ids[h]]; t.floor+=fee zY t.floor>B)G; t.rem zD zF t.qL^=tag zD;t.O-=zA o;t.P-=zA p;t.par=f;t.t=qw?-x:x; Edge e=qw?E zD[qg]:E[qg]zD;t.g+=e.g;t.e+=e.e;t.zv-=alt?(qw?zx zD+zk[qg]:zx[qg]+zk zD):in zD+out zD; zz qw){t.b=x zE t.r;}qs{t.a=x zE t.l;} zz d==n-1){Edge z=E[t.a][t.b];t.g+=z.g;t.e+=z.e;} t.zb=d==n-1?(t.g>0?log((I)t.g):-60.)-t.floor*invB-xc t.e:estimate(t,wt); cand[nc xt t; }; qe recv=J z3 k zF k<len zE k){zS top z7.qX;recv|=x==low;add(x zM zz!recv)add(low); } } zz!nc zH sort(cand,cand+nc,[](Z S&a,Z S&b){G a.zb>b.zb;}); m zF zy k zF k<nc&&m<13 zE k){ Z qk&s=cand z7;qe dup=J; zX<m z6 zz s.qL==qj zI.qL&&s.l==qj zI.l&&s.a==qj zI.a&&s.b==qj zI.b&&s.rem==qj zI.rem){dup=qq;qn;} zz dup)M; qj[m]=s;father[d][m]=s.par;placed[d][m]=s.t zE m; } copy_n(qj,m,qM);stages=d+1; } zy k zF k<m zE k){ F path z5 p=k z3 d=n-1;d>=0;--d){path[d]=placed[d][p];p=father[d][p];} zl s;F lo=1,hi=n z3 d zF d<n zE d)zz path[d]>0)s.a[lo xt path[d];qs s.a[hi--]=-path[d]; zz!legal(s))M;s.zt()zE checked; zz s.c!=qM z7.floor||s.g!=qM z7.g||s.e!=qM z7.e||s.c>B)M; zz s.qf()>chosen){chosen=s.qf zP answer=s;} } complete=chosen>-1e90;G complete; } }

Y SP{ qt Block{F O,P;qb<F>v;}; F para,seri,recursed; qe qB(Z Block&a,Z Block&b){G ll(a.P)*b.O>ll(b.P)*a.O;} qb<qb<F>>components(bitset<N>qC,qe compar){ qb<qb<F>>z; qc(qC.any()){ size_t x=qC._Find_first zP qC.qQ(x);z.emplace_back(1,x);qk&v=z.back zP for(size_t i zF i<v xv z1{ F u=v zC;qk mask=anc xm|zd xm;mask=(compar?mask:~mask)&qC;qC^=mask; for(size_t y=mask._Find_first zP y<N;y=mask._Find_next(y))v.qo(y); } } G z; } qe solve(Z qb<F>&jobs,qb<Block>&out,I qr){ zz xg ++recursed zY jobs xv==1){zS jobs[0];out.qo({zA o,zA p,{x}});G qq;} bitset<N>mask z3 x:jobs)mask xs x); qk z=components(mask,qq);qe parallel=z xv>1; zz!parallel){ z=components(mask,J xD z xv==1 zH sort(z.qK(),z.qr(),[](Z qb<F>&a,Z qb<F>&b){G zd[a.front()][b.front()];})zE seri; }qs++para; for(Z qk&v:z){ qb<Block>p zY!solve(v,p,qr)zH for(qk&j:p){ out.qo(zp(j)); qc(!parallel&&out xv>=2&&qB(out.back(),out[out xv-2])){ Block b=zp(out.back());out.pop_back zP qk&a=out.back zP a.O+=b.O;a.P+=b.P;a.v.insert(a.v.qr(),b.v.qK(),b.v.qr()); } } } zz parallel)stable_sort(out.qK(),out.qr(),qB); G qq; } qe make(zl&q,I qr){ zZ)zz xw>1+(F)anc zD.X()||xl<n-(F)zd zD.X()zH qb<F>z(n);iota(z.qK(),z.qr(),1);qb<Block>blocks; zz!solve(z,blocks,qr)zH F p=0,at xh;for(Z qk&b:blocks)zy x:b.v){at zD=++p;q.a[p]=x;} zz p!=n zH zZ z9 at zD<xw||at zD>xl zH zy y:zA suc)zz at zD>=at zN zH} q.zt zP G qq; } ql seed(z9 n<20)G;zl z zY make(z,zL+.014)&&z.c<=B){qg=z;zw(zM} }


Y TwinSearch{ I zo=-1e99,passed=-1e99,qZ=-1e99,work1,work2,overlap=-1.; F started,improved; I common(Z zl&a,Z zl&b){ F q xh;xA<n z6 q[a.a zI]=a.a[j xe; F same zF xA<n z6 same+=q[b.a zI]==b.a[j xe; G I(same)/(n-1); } ql clear(){ fill_n(Learn::out,n+1,0.);fill_n(Learn::in,n+1,0.);Learn::X=Learn::qZ zF fill_n(Site::qf,n+1,0.);Site::avg=0.;chains=steps=qR zF qU zF xn rounds=7;xn sequence zF xn recorded=J;xn zm=qx; xn beam=640;xn radius=120;xn gate=-1.25;xn impair=-.22;xn gamma=-.11;xn quad=-.016; xn weighted=xn rev=J; zh(wk,0,qI wk);R=1.;qg=qx;qQ zP lists(Q+n*85000.);initSpan zP seed^=0x6a09e667f3bcc909ULL zY!seed)seed=0xbb67ae8584caa73bULL; } ql run(Z zl*alt,F X,I qr){ I t=zL;F marked=-1;I choice=-1e91; zz qr-t>2.1&&n>=30){ zX<X z6{ I a=common(qx,alt zI xD a>.93)M; I v=alt zI.qf()+.0035*(1.-a); zz v>choice){choice=v;marked=j;overlap=a;} } } zz marked<0){chained(qr);G;} Z I fork=qr-zG.97,(qr-t)*.29); chained(fork);zo=qd;work1=zL-t; zz zL+.47>=qr)G; Z zl gold=qx;
#ifndef TWIN_SAME
qx=alt[marked];qd=qx.qf zP
#endif
++started;passed=qd;t=zL; clear zP chained(qr-.009);qZ=qd;work2=zL-t; zz qd>gold.qf()+1e-13)++improved; qs{qx=gold;qd=gold.qf(zM } }

F main(){read zP qA.c=1LL<<62;construct(0. xD n>1){zV<65536 z1 logt zC=log((i+.5)/65536.); zV<8&&(!qv||i<2)z1 construct(uni()*.25 xD!qv)SP::seed zP zz!qv){Density::compute zP construct(0.,qq); zz!qv){qg=qA;tiled(LIMIT*.8 zM zz!qv)Frame::ze(LIMIT*.81 xD!qv)Peel::run(LIMIT*.26); zz!qv)Fray::find(LIMIT*.68 zM qg=qA;qQ zP zz!qv)anneal(zL,LIMIT,qq); zz qv&&zL+.002<LIMIT){Trim::run zP qg=qx;qQ zP lists(Q+n*85000.);I fr=.09;zl white[2];F X zF I t0=zL; qe allow=zL+0.53<LIMIT zY allow&&Harbor::run(t0+.122,J))white[X xt Harbor::answer; zz allow&&Harbor::run(t0+.244,qq))white[X xt Harbor::answer; zz X==2 xf nx xh z3 zO<n z1 nx[white[0]xd]=white[0].a[i xe; zy zO<n z1 Harbor::dualShared+=nx[white[1]xd]==white[1].a[i xe; zz Harbor::dualShared==n-1)X zR} Harbor::dualCount=X;  zz X){qk saved=seed;zl winner=qx; zV<X z1{ qg=qx=white zC;qd=qx.qf zP qQ zP seed=saved^(i?15241094284759029579ULL:0); I t=zL;anneal(t,zG LIMIT-.025,t+.19/X),J); white zC=qx zY qd>winner.qf())winner=qx; } qx=qg=winner;qd=winner.qf zP qQ zP }

initSpan zP I now=zL;anneal(now,now+(LIMIT-now)*fr,J);TwinSearch::run(white,X,LIMIT zM}qk&res=qv?qx:qA;

zW printf("%d%c",res xd," \n"[i==n]zM
