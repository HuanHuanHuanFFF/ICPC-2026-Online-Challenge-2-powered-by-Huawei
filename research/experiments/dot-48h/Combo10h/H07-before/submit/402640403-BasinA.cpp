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
#define R edgeScale
#define X continue
#define Y namespace
#define Z inline
#define qa count
#define qb const
#define qc while
#define qd Ledger
#define qe bool
#define qf __builtin_ctzll
#define qg cur
#define qh pivot
#define qi vector
#define qj value
#define qk void
#define ql break
#define qm next
#define qn reroute
#define qo struct
#define qp true
#define qq end
#define qr push_back
#define qs choices
#define qt else
#define qu __builtin_ctz
#define qv auto
#define qw bestVal
#define qx feasible
#define qy mandatory
#define qz cheap
#define qA constexpr
#define qB start
#define qC highest
#define qD include
#define qE price
#define qF before
#define qG progress
#define qH size
#define qI best
#define qJ rest
#define qK Recourse
#define qL active
#define qM cost
#define qN last
#define qO rank
#define qP release
#define qQ sizeof
#define qR states
#define qS limit
#define qT backwards
#define qU bits
#define qV second
#define qW slot
#define qX scanned
#define qY begin
#define qZ prev
#define ea weak
#define eb hash
#define ec rescue
#define ed reset
#define ee alternate
#define ef __builtin_popcount
#define eg arcHistory
#define eh live
#define ei memcpy
#define ej stamp
#define ek unsigned
#define el desc
#define em clamp
#define en ready
#define eo using
#define ep intersects
#define eq memset
#define er parent
#define es pick
#define et retain
#define eu seen
#define za for(F
#define zb if(
#define zc [i]
#define zd <=n;++
#define ze V[x].
#define zf [x]
#define zg min(
#define zh ;++i)
#define zi ;++
#define zj =0;
#define zk [N]
#define zl [j]
#define zm )G J;
#define zn [y]
#define zo max(
#define zp );}
#define zq qg.a[
#define zr cpu()
#define zs i=1;i
#define zt ();
#define zu =1;
#define zv qg.a
#define zw F x=
#define zx ;}}
#define zy ){F
#define zz [t]
#define zA [k]
#define zB +1]
#define zC za i zj i
#define zD za zs zd i)
#define zE za j zj j
#define zF ;zb
#define zG za t zu t zd t){
#define zH V zn.
#define zI za x zu x zd x
#define zJ za j
#define zK ;za
#define zL zk,
#define zM za y:ze pre)
#define zN ){zb
#define zO zf zn
#define zP zc zl
#define zQ =zg
#define zR .has(
#define zS zk={}
#define zT V zc.
#define zU .a zc
#define zV -1]
#define zW [u]
#define zX zi j)
#define zY [zv zc]
#define zZ .set(
#define z1 zr>=qq zm
#define z2 qd::
#define z3 .assess zt
#define z4 oldW zY=W zY[zq i zB]
#define z5 zJ zu j
#define z6 )zF
#line 15 "BasinA.cpp"
eo Y std;eo ll=long long;qA F N=508;I LIMIT=4.52; Z I zr{G clock()*(1./CLOCKS_PER_SEC zp Y Input{char buf[1<<16];zw 0,y zj Z F qm(zN x>=y){x zj y=(F)fread(buf,1,qQ buf,stdin z6!y)G 0;}G buf[x++];} ll read(qe f=J zy c=qm zt qc(c<=32&&c)c=qm zt ll a zj qc(c>='0'&&c<='9'){a=a*10+c-'0';c=qm(zp zb f zy k=1000;a*=k zF c=='.'){c=qm zt qc(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qm(zp}}G a zx uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} Z F es(F n){G F((uint64_t(rng())*n)>>32 zp Z I uni(){G(rng()+.5)*0x1p-32;} qo Edge{F g,e;};Z Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} Z Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}qo Node{F l,r,o,p;qi<F>pre,suc;}; F n,m;ll B,Cbase;I invB;Node V zk;F Q;Edge E zk zk;F top zL nt;bitset<N>anc zL el zk;F dl zk; qo Plan{F a zS;ll c zj F g=0,e zj qk assess(){c=Cbase;g=Q;e zj ll o zj zD{ zw a zc;c+=o*ze p;o+=ze o;Edge s=E[a[i zV]zf;g+=s.g;e+=s.e zx I qj()qb{G(g==0&&n>1?-60.:log((I)zo g,1)))-c*invB-.000002*e zx qg,qI,qz; I qw=-1e60;qe qx=J;qk read(){eo Input::read;n=read zt ll L=read zt B=read zt invB=1./B; zD{Q+=read(1);Node&h=V zc;h.o=read zt h.p=read zt Cbase+=L*h.p+read()*h.o;} zD z5 zd j)E zP.g=read(1); zD z5 zd j)E zP.e=read(1);m=read zt za zs<=m zh{F u=read(),v=read zt V zW.suc.qr(v);V[v].pre.qr(u zp F cnt zk; zD{zT l=read zt zT r=read zt zb!(cnt zc=(F)zT pre.qH()))top[nt++]=i;}zC<n zh{ zw top zc;ze l=zo ze l,1+(F)anc zf.qa());
za y:ze suc){zH l=zo zH l,ze l+1);anc zn|=anc zf;anc zn zf=qp zF!--cnt zn)top[nt++]=y zx za i=n-1;i>=0;--i){zw top zc;ze r zQ ze r,n-(F)el zf.qa()); zM{zH r zQ zH r,ze r-1);el zn|=el zf;el zn zf=qp;}++dl[ze r]zx qk et(){ zb qg.c<qz.c)qz=qg zF qg.c<=B){I v=qg.qj zt zb v>qw){qx=qp;qI=qg;qw=v zx} Y Density{qo Arc{F u,rev;ll flow;};qo Cut{qi<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qA F S=0,T=N;qk add(F x,F y,ll cap){ adj zf.qr({y,F(adj zn.qH()),cap});adj zn.qr({x,F(adj zf.qH())-1,0}zp qe bfs(){ eq(lev,0,qQ lev);lev[0]zu q[0]zj F h=0,t zu qc(h<t){zw q[h++]; for(qv&a:adj zf)zb a.flow>0&&!lev[a.u])lev[a.u]=lev zf+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll cap){ zb x==T)G cap zK&k=pos zf;k<(F)adj zf.qH()zi k){Arc&a=adj zf zA zF a.flow>0&&lev[a.u]==lev zf+1){ ll z=push(a.u,zg cap,a.flow)z6 z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z zx}lev zf zj G 0;}qk run(){ qc(bfs()){eq(pos,0,qQ pos);qc(push(S,1LL<<60)>0){}}}};Cut net;F mark zL version;I pr zk; qk split(qb qi<F>&s){ll O=0,P=0 zi version; za x:s)O+=ze o,P+=ze p,mark zf=version,net.adj zf.clear zt zb s.qH()>1){ net.adj[0].clear zt net.adj zk.clear zt za x:s){ll z=ze p*O-ze o*P; zb z>0)net.add(0,x,z);qt zb z<0)net.add(x,N,-z)zK y:ze pre)zb mark zn==version)net.add(x,y,1LL<<58 zp net.run zt qi<F>a,b zK x:s)(net.lev zf?a:b).qr(x); zb!a.empty()&&!b.empty()){split(a);split(b);G zx I f=5.*P/(O+5.*P)zK x:s)pr zf=f;} qk compute(){qi<F>all(n);iota(all.qY(),all.qq(),1);split(all zp}qe tile(F l,F r,I qq){
F k=r-l+1 zF k<2||k>20 zm F id zS,pr[21]={},ok[21]={};F a[21]; zC<k zh{zw zq l+i];a zc=x;id zf=1<<i;}zC<k zh{ zw a zc zK y:ze pre)pr zc|=id zn;zE<k zX zb l+j>=ze l&&l+j<=ze r)ok zl|=1<<i;} qb F L=1<<k;qA ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static ek char from[1<<20]; fill(f+1,f+L,inf);f[0]zj poff[0]zj za s zj s<L-1 zi s)zb f[s]!=inf zN(s&8191)==0&&zr>qq zm F v=ok[ef(s)]&~s;qc(v zy j=qu(v);v&=v-1 zF pr zl&~s)X; F t=s|(1<<j);Node&h=V[a zl];ll g=f[s]+ll(poff[s])*h.p zF g<f zz){f zz=g;poff zz=poff[s]+h.o;from zz=j zx} zb f[L zV==inf zm F z=L-1 zK i=r;i>=l;--i zy j=from[z];z^=1<<j;zv zc=a zl;}G qp;} qk tiled(I qq zy rmax=0,l zu za zs<=n&&zr<qq zh{rmax=zo rmax,V zY.r); zb rmax==i){tile(l,i,qq);l=i+1 zx qg z3 et(zp Y Block{eo Bits=bitset<N>;eo U=uint64_t; qo Lot{U free[8]{},eh zj F qm zL qZ zL high=0,cursor=0,qO zj qk open(){qm[0]zu zG qm zz=t+1;qZ zz=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);eh|=U(1)<<q;}qZ[n zB=n;}qk put(F x){ F q=x>>6;U qU=free[q]&(~U(0)<<(x&63)z6!qU){U mask=eh&(~U(0)<<(q+1)z6!mask){high=n+1;G;} q=qf(mask);qU=free[q];}F j=q*64+qf(qU);free[q]^=qU&-qU zF!free[q])eh^=U(1)<<q; high=zo high,j z6 j<=cursor){--qO zF j==cursor)cursor=qZ zl;}qm[qZ zl]=qm zl;qZ[qm zl]=qZ zl;} F qB(F d zN d<=0)G 1;qc(qO<d)++qO,cursor=qm[cursor];qc(qO>d)--qO,cursor=qZ[cursor]; G cursor+1 zx;Bits support(qb F*jobs,F k zN k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post; zC<k zh{zw jobs zc zF pin zf||pre zf)G{};l=zo l,ze l-i);r zQ r,ze r-i z6 l>r)G{};
pin zZ x);pre|=anc zf;post|=el zf;}pre&=~pin;post&=~pin zF(pre&post).any())G{};F head zk{},link zk{}; zD zb!pin zc zN pre zc)l=zo l,zT l+1 z6 post zc)r zQ r,zT r-k);F d=pre zc?1:zT r; link zc=head[d];head[d]=i;}zb l>r)G{};Lot p;p.open zt F m=0,delta zk{}zK b zu b zd b){ zJ=head[b];j;j=link zl){p.put(post zl?n+1:V zl.l)zi m;}F h=b-k+1 zF!m||p.high<h)X;
#line 76 "BasinA.cpp"
F lo=p.qB(h-m),hi zQ b+1,p.high);assert(lo>=1&&lo<=hi)zi delta[lo];--delta[hi zB;}Bits ans;
za t=1,v zj t<=r zi t){v+=delta zz zF!v&&t>=l)ans zZ t zp G ans zx Y Frame{qA F K=20; eo U=ek;F left zL right zL regret zk zL order zk[K],pred zk[K],qW zL drop zk; ll qR,arcs,cuts;F width;qe tighten(I qq){zD{zb!(i&31)&&zr>qq zm qv support=Block::support(&i,1 z6 support.none()zm F a=1,b=n;qc(!support[a])++a; qc(!support[b])--b;left zc=a;right zc=b;}fill(dl,dl+n+1,0);zD{ zT l=left zc;zT r=right zc zi dl[right zc];}G qp;}ll tab[K][2][1024]; Z ll at(F s,F c,F j){G regret[order[s][c]][order[s]zl];}qe solve(I qq){width zj F id zS,base zS,used zj fill(qW,qW+n+1,0);fill(drop,drop+n+1,0);zG zI)zb ze l==t zy h=qu(~U(used)z6 h==K){width=K+1;G J;} width=zo width,h+1);id zf=h;used|=1<<h;zJ=t;j<=ze r zX order zl[h]=x;drop[ze r]|=1<<h;} qW zz=used;used^=drop zz;}zb zr>qq||!width zm ll lower=Cbase;zD z5<i zX{ F u=zT o*V zl.p,v=V zl.o*zT p;F qI=(el zP||zT r<=V zl.l)?u:(el zl zc||V zl.r<=zT l)?v:zg u,v); lower+=qI;regret zP=zo 0,u-qI);regret zl zc=zo 0,v-qI zp zb lower>B zm qb F qH=1<<width,qU=width/2,lo=1<<qU,hi=qH>>qU;F frequency[K zB={},total=0,done zj qi<F>key(qH);zE<qH zX key zl=frequency[ef(j)]++;zG done+=ef(drop zz);base zz=total;total+=frequency[t-done];}zb zr>qq zm qA ll inf=1LL<<61;qi<ek char>history(total); qi<ll>qM[]={qi<ll>(qH,inf),qi<ll>(qH,inf)};qi<F>eh[2]; qM[0][0]=lower;eh[0].qr(0);zG zb zr>qq zm F a=(t-1)&1,b=1-a;eh[b].clear zt ll constant[K]zK h zj h<width zi h)zb qW zz>>h&1){zw order zz[h],q zj
zM zb zH r>=t)q|=1<<id zn;pred zz[h]=q;ll z zj z5 zd j)zb V zl.r>=t)z+=regret zf zl; constant[h]=z;z5<lo zX tab[h][0]zl=tab[h][0][j&(j-1)]+at(t,h,qu(j)); z5<hi zX tab[h][1]zl=tab[h][1][j&(j-1)]+at(t,h,qU+qu(j)zp za s:eh[a]){ zb!(++qR&8191)&&zr>qq zm ll qj=qM[a][s];qM[a][s]=inf; F qs=qW zz&~s,must=qs&drop zz zF must zN must&(must-1))X;qs=must;}qc(qs){ F h=qu(qs);qs&=qs-1 zF pred zz[h]&~s)X;F qm=(s|(1<<h))&~drop zz zi arcs; ll v=qj+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>qU]zF v>B){++cuts;X;}zb v>=qM[b][qm])X; zb qM[b][qm]==inf)eh[b].qr(qm);qM[b][qm]=v;history[base zz+key[qm]]=h zx zb eh[b].empty()zm}Plan q=qg;F s zj za i=n;i;--i zy h=history[base zc+key[s]]; q zU=order zc[h];s=(s|drop zc)^(1<<h zp q z3 zb s||q.c!=qM[n&1][0]||q.c>B zm F qO zS; zD{zw q zU zF!x||x>n||qO zf||ze l>i||ze r<i zm zM zb!qO zn zm qO zf=i;}qg=q;et zt G qp;}qk ec(I qq){ zb!tighten(qq))G;qg=qz;tiled(qq z6!qx)solve(qq zp}I priority zk; qk construct(I noise,qe iso=J zy cnt zL rem zS;I pri zk;ll O zL P zk zK i=n-1;i>=0;--i){ zw top zc;O zf=ze o;P zf=ze p;cnt zf=ze pre.qH zt qv&s=ze suc; zb s.qH()>1)sort(s.qY(),s.qq(),[&](F i,F j){G O zc*P zl<O zl*P zc;}); za y:s)zb zH pre.qH()==1&&O zf*P zn>O zn*P zf){O zf+=O zn;P zf+=P zn;} priority zf=pri zf=5.*P zf/(O zf+5.*P zf)+noise*(uni()-.5 z6 iso)pri zf=Density::pr zf+noise*(uni()-.5);rem zf=dl zf;} za t zu t zd t zy qS=t,q zj qc(qS<n&&(q+=rem[qS])<qS-t+1)++qS;I key=-1.e80;F x zj
z5 zd j)zb!cnt zl&&V zl.l<=t&&V zl.r<=qS&&pri zl>key){x=j;key=pri zl;}
#line 117 "BasinA.cpp"
assert(x);zq t]=x;cnt zf=-1;--rem[ze r]zK y:ze suc)--cnt zn;}qg z3 et(zp
F ix zL po zL pp zL leftEnd zL rightEnd zk;F sl zL sr zk;Edge lost zk;F tmp zk;Z F le(F x){ F v=leftEnd zf zF v)G v;v=ze l zK y:ze pre)v=zo v,ix zn+1);G leftEnd zf=v;}Z F ri(F x){ F v=rightEnd zf zF v)G v;v=ze r zK y:ze suc)v zQ v,ix zn-1);G rightEnd zf=v;} Z qk rebuild(F l,F r,qe ed=J zy*a=zv zK i=l;i<=r zh{ zw a zc;Node&h=V zf;ix zf=i;po zc=po[i zV+h.o;pp zc=pp[i zV+h.p;sl zc=i-h.l;sr zc=h.r-i;lost[i zV=E[a[i zV]zf; zb!ed){za u:h.pre)rightEnd zW zj za u:h.suc)leftEnd zW zj}}lost[r]=E[a[r]][a[r zB];}qk ed(){ eq(leftEnd,0,qQ leftEnd);eq(rightEnd,0,qQ rightEnd);rebuild(1,n,qp zp Z qe shift(F b,F c,F d zN!d)G qp;F*z=d>0?sr:sl;F h=abs(d); zJ=b+1;j<=c zX zb z zl<h zm G qp;}Z qe fwd(F a,F b,F d){ zb b==a+1)G ri(zq b])>=d zK i=b;i>a;--i zN sr zc<d-b zm zJ:V zY.suc)zb ix zl>b&&ix zl<=d zm}G qp;}Z qe rev(F a,F c,F d){ zb c+1==d)G le(zq d])<=a+1 zK i=c+1;i<=d zh{zb sl zc<c-a zm zJ:V zY.pre)zb ix zl>a&&ix zl<=c zm}G qp;}qo Move{F a,b,c,d;ll dc;Edge dx; Z qe ok()qb{zb b==c zN b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c zp G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zp Z qk eval(zy*p=zv zF b==c){ dx=E[p[a]][p[b zB]+E[p[b]][p[d zB]+E[p[d]][p[a zB]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zp qt{ dx=E[p[a]][p[c zB]+E[p[d]][p[b zB]+E[p[c]][p[a zB]+E[p[b]][p[d zB]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zp}Z qk apply(zy*p=zv;zw b-a,y=c-b,z=d-c; zb!y zN x<=z){ei(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);ei(p+a+z+1,tmp,x*4 zp qt{ei(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);ei(p+a+1,tmp,z*4 zp}qt zb x==z){ za zs<=x zh swap(p[a+i],p[c+i]zp qt{ ei(tmp,p+a+1,x*4);ei(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4); ei(p+a+1,tmp+x,z*4);ei(p+c+z-x+1,tmp,x*4 zp qg.g+=dx.g;qg.e+=dx.e;qg.c+=dc zF y&&x==z){ F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v zK k=b+1;k<=c zi k){po zA+=u;pp zA+=v;}rebuild(c+1,d); }qt rebuild(a+1,d zp};I R zu F topK zL nbr zk zk;qk lists(I qE){I s=0,s2 zj F qa zj zD{qv h=[&](F j){G E zP.g-qE*.000002*E zP.e;};F t zj z5 zd j)zb i!=j&&!anc zP&&zT l+1<=V zl.r&&V zl.l<=zT r+1){ zb el zP&&(el zc&anc zl).any())X;nbr zc[t++]=j;s+=h(j);s2+=h(j)*h(j)zi qa;} sort(nbr zc,nbr zc+t,[&](F x,F y){G h(x)>h(y zp);topK zc=t;} zb qa)R=zo 50.,sqrt(zo 0.,s2/qa-(s/qa)*(s/qa)))zp Z F span(F h zy t=rng()&7; zb t<2)G h zF t<5)G zg h,12 z6 t==5)G zg h,4);G 1+es(h zp Z F length(){G 1+qu((rng()&0x3fff)|0x4000 zp Z qe suggest(Move&u,F kind){ F i=1+es(n),x=zv zc zF kind<4){qe dir=rng()&1;F h=dir?ri(x)-i:i-le(x z6 h<1 zm F j=1+es(span(h)z6 dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qt{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zb kind>=2&&j>1){ zb dir)u.c=u.d-1;qt u.b=u.a+1 zx qt zb kind<8 zN i==n zm F j=i+1+es(span(n-i));u.a=i-1;u.d=j; zb kind<6 zN rng()&1)u.c=u.b zQ i+length()-1,j-1);qt u.b=u.c=zo i,j-length()zp qt{
F l=length(),r=(rng()&1)?l:length zt zb l+r>j-i+1 zm u.b=u.a+l;u.c=u.d-r zx qt{ F k=topK zf zF!k zm F v=nbr zf[es(zg k,8+es(48)))];F j=ix[v]zF i+1==j zm F t=length zt zb i+1<j zN rng()&1){u.a=i;u.b=u.c=j-1;u.d zQ n,j+t-1 zp qt{u.a=zo 0,i-t);u.b=u.c=i;u.d=j-1 zx qt{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zg i-1,j+t-1):zo j,i-t zp}G qp;}ll tries=0,legal=0,applied zj I logt[65536];qk anneal(I qB,I stop,qe qM zN!(stop>qB))G; I initial=qM?2.5e8:R*.65;I terminal=qM?4e4:R*.038 zK batch zj zi batch){ I f=(zr-qB)/(stop-qB z6!(f<1.))ql;I T=initial*pow(terminal/initial,f)zK k zj k<4096 zi k){ Move v zi tries zF!suggest(v,es(qM?8:12))||!v.ok())X zi legal;v.eval zt zb!qM&&qg.c+v.dc>B)X; I diff=qM?-I(v.dc):v.dx.g-zo qg.g,1000)*(.000002*v.dx.e+v.dc*invB); zb diff<0&&diff<T*logt[rng()&65535])X;v.apply()zi applied;et zt zb qM&&qx)G zx} alignas(64)F W zk zL oldW zk;I qE;Y Mast{F lo zL hi zL k0 zL delta zk zk;ll y0 zk zk;qk load(){ za x zu x<=n;x++zy a=0,b zj ll z zj za zs<=n;i++)zb i!=x zy c=zT o*ze p,d=ze o*zT p; zb anc zf zc||zT r<=ze l){++a;}qt zb!el zf zc&&ze r>zT l){delta zf[b++]=c-d;z+=zo 0,d-c zp} k0 zf=a;lo zf=zo a,ze l-1);hi zf zQ a+b,ze r-1);sort(delta zf,delta zf+b);y0 zf[a]=z; za t zj t<b;t++)y0 zf[a+t zB=y0 zf[a+t]+delta zf zz zx ll cone(F x,F y){ F a=zo lo zf,lo zn-1),b zQ hi zf,hi zn-1 z6 a>b)G 1LL<<55;qc(a<b zy t=(a+b)/2; zb delta zf[t-k0 zf]+delta zn[t+1-k0 zn]<0)a=t+1;qt b=t;} F d=el zO||ze r<=zH l?0:zo 0,ze o*zH p-zH o*ze p);G max<ll>(d,y0 zf[a]+y0 zn[a zB-d zp}
F wk zk zk;qk initW(){qE=zo qg.g,1);F u zS,v zS;static qe good zk zk; zI)za t zj t<topK zf zi t)good zf[nbr zf zz]=qp; za x zj x zd x)za y zj y zd y)W zO=E zO.g-lround(.000002*qE*E zO.e);Mast::load zt za x zu x<=n;x++)zE<topK zf;j++zy y=nbr zf zl; wk zO=lround(zg R*.47,Mast::cone(x,y)*(qE*invB*.22)));W zO-=wk zO;}za it zj it<3 zi it){ zI zy a zL t zj za y zu y zd y)zb good zO)a[t++]=W zO-v zn; zb t zy h zQ 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u zf=a[h]zx za y zu y zd y zy a zL t zj zI)zb good zO)a[t++]=W zO-u zf; zb t zy h zQ 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v zn=a[h]zx}u[0]=-accumulate(v+1,v+n+1,0)/n; v[0]=-accumulate(u+1,u+n+1,0)/n zK x zj x zd x)za y zj y zd y)W zO-=u zf+v zn-wk zO;} alignas(64)float noise[8192];Z I jitter(){uint32_t u=rng(),j=u&4095 zF j==4095)j=4096+((u>>12)&4095); G noise zl;}long long chains,steps,imps,qX;F spanCap[11]zL maxspan=760,swapprob=97,full zu
#define Ck(a) oldW[p[a]]
qk initSpan(){za h zj h<=10 zi h)zI)spanCap[h]zf=h==10?n:zg n,2+F(maxspan*(.22+h*.17)/x)zp F arcMode=1,arcGate=645,eg=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould zj qo Arm{F floor zL qm zL mid zL ok zk;}armF,armR;Y Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qo Hold{ F qa=0,x[3],y[3];F pos(F j=0)qb{G j>=qa?-1:ix[x zl];} F debt(F j=0)qb{G j>=qa?0:zo 0,-W[x zl][y zl]zp I rebate()qb{ qv v=[&](F i){G em(debt(i)-minimum*R,0.,ceiling*R zp;G weight*v(0 zp qe apply(qb Move&q,F&p zy*a=zv;F r[7],m=0,qZ=-1;qv key=[&](F j){G oldW[a zl];}; zC<qa zh{F z=ix[x zc]zF a[z zB==y zc){++held;r[m++]=z zF qZ<0)qZ=z;}qt++cut;} qe changed=qZ>=0&&key(qZ)+margin*R<zg 0,key(p)z6 changed){++promoted;p=qZ;} r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zF q.b!=q.c)r[m++]=q.a+q.d-q.c;qa zj zC<m zh{ F z=r zc,v=key(z z6 z==p||v>=-minimum*R)X;F j=qa zF j==capacity&&oldW[x[j zV]<=v)X; zb j==capacity)--j;qt++qa;qc(j&&oldW[x[j zV]>v){x zl=x[j zV;y zl=y[j zV;--j;}x zl=a[z];y zl=a[z zB zi enqueued; }G changed zx;}Y qd{qA F S=1<<23;F now,quota[2]={51,51},balance[2]; I toll[2]={.30,.08};Z F code(F x){G(S/2-x)>>23;}Z F age(F i){G i!=now;} Z F lift(F&a,F&b,F&c,F&d,F m zy r=code(m),qW=age(r z6!balance[qW])G-1; zb m==a)a+=r*S;qt zb m==b)b+=r*S;qt zb m==c)c+=r*S;qt d+=r*S;G qW;}qo Entry{F*where,qF;}; qo Book{Entry a[512];F used zj qk mark(F&x,F d){a[used++]={&x,x};x+=d;}qk undo(F b=0){
qc(used>b){qv[p,v]=a[--used];*p=v zx qk post(F&x zN x<-S/2 zy r=code(x),k=age(r); mark(x,r*S);mark(balance zA,-1 zp}};}qo Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qe qL; qk prepare(qb Pend::Hold&wait,qe two,F k=0){ owed=wait.qa;zC<3 zh{f zc=wait.pos(i);g zc zQ 250000,wait.debt(i)zp qL=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*R;cap=Pend::ceiling*R; extra=beta*zo g[0]+discount*em(g[1]-low,0.,cap),discount*cap)+.01;} Z I add(F a,F b,F c,F d,F x,F y,F z,F t=0 zy qZ[2]={},s zj zC<owed&&s<2 zh{ F h=f zc zF h!=a&&h!=b&&h!=c&&h!=d)qZ[s++]=g zc;}F j zQ x,y),k zQ z,t),l=zo j,k),m zQ zo x,y),zo z,t)); F one=em(-zg j,k),0,250000),two=em(-zg l,m),0,250000);F p=zo{two,zg qZ[0],one),qZ[1]}); G beta*(zo 0,qZ[0]-one)+discount*em(p-low,0.,cap)zp F qh;I beta,temp,coeff; I qC,qV;Move move,backup;F qm,ee;Z qk offer(I h,F a,F b,F c,F d,F nx){ zb h>qC){qV=qC;backup=move;ee=qm;qC=h;move.a=a;move.b=b;move.c=c;move.d=d;qm=nx;}qt{ qV=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;ee=nx zx template<qe reverse>Z qk tryIt(F a,F b,F d){++qX;F*p=zv; zw W[p[a]][p[b zB],y=W[p[b]][p[d zB],z=W[p[d]][p[a zB];F ea zQ x,zg y,z)),paid=-1 zF ea<-z2 S/2){ F zero zj paid=z2 lift(x,y,z,zero,ea);ea zQ x,zg y,z)z6 paid<0||ea<-z2 S/2)G;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]z6 qg.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*zo-250000,zg 0,ea))-coeff*dc+temp*jitter zt
zb paid>=0)h-=z2 toll[paid]*R zF qL&&h>qV-extra)h+=add(a,b,b,d,x,y,z); zb h>qV)offer(h,a,b,b,d,ea==x?a:ea==y?d:a+d-b zp template<qe reverse>Z qk doSwap(F i,F j){ ++qX;F*p=zv;zw W[p[i zV][p zl],y=W[p zl][p[i zB];F z=W[p[j zV][p zc],t=W[p zc][p[j zB]; F ea zQ zg x,y),zg z,t)),paid=-1 zF ea<-z2 S/2){paid=z2 lift(x,y,z,t,ea); ea zQ zg x,y),zg z,t)z6 paid<0||ea<-z2 S/2)G;} ll dc=ll(po zl-po zc)*(pp zc-pp[i zV)-ll(po zc-po[i zV)*(pp zl-pp zc) +ll(po zl-po[j zV)*(pp[j zV-pp zc)-ll(po[j zV-po zc)*(pp zl-pp[j zV z6 qg.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*zo-250000,zg 0,ea))-coeff*dc+temp*jitter zt zb paid>=0)h-=z2 toll[paid]*R zF qL&&h>qV-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zb h>qV)offer(h,i-1,i,j-1,j,ea==x?i-1:ea==y?i:ea==z?j-1:j zp template<F side>Z F flank(Arm&f,qb F*qS,F tau){ qb zw side>0?qh:n-qh,qN=n-x;F*p=zv;F room zL block zL stack zL in zk;F troom=n,flat=n,mid=n; za t zu t<=qN zi t zy i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qh; F tail=side>0?W[p[b]][p[a zB]:W[p[a]][p[b zB];F head=side>0?W[p[a]][p[b zB]:W[p[b]][p[a zB]; f.ok zz=tail-(oldW[p[a]]/2)>=tau;in zz=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl zl:sr zl,right=side>0?sr zl:sl zl; room zz=troom zQ troom,right);f.floor zz=flat zQ flat,left);F z=left zK y:(side>0?V[p zl].pre:V[p zl].suc)){ F s=(side>0?ix zn:n+1-ix zn)-x zF s>0)z zQ z,s-1);qt zb side<0)mid zQ mid,-s zp block zz=z; zb side<0)f.mid zz zQ mid,flat zp F top=0,take=qN+1,qm=qN+1,qa zj F follow zk zK t=qN;t>=1;--t){
f.qm zz=qm zF f.ok zz)qm=t;follow zz=take zF in zz)take=t;}f.qm[0]=qm zK t=qN-1;t>=1;--t){ zb block[t zB<t)stack[top++]=t+1;qc(top&&block[stack[top zV]>=t)--top; F qq zQ t+zg room zz,qS zz),top?stack[top zV-1:qN);qa+=qq-t zF f.ok zz){ zb side>0)za u=t+1;u<=qq zi u)tryIt<J>(qh,qh+t,qh+u); qt za u=t+1;u<=qq zi u)tryIt<qp>(qh-u,qh-t,qh zp qt{ zb side>0)za u=follow zz;u<=qq;u=follow zW)tryIt<J>(qh,qh+t,qh+u); qt za u=follow zz;u<=qq;u=follow zW)tryIt<qp>(qh-u,qh-t,qh zp}G qa;} Z qk filtered(qb F*qS zy tau=F(-R*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qF=qX;F qa=flank<1>(armF,qS,tau);qa+=flank<-1>(armR,qS,tau);F cap=n-qh; za t zu t<=qh zi t){cap zQ cap,armR.mid zz);qc(cap&&armF.floor[cap]<t)--cap zF!cap)ql; F qq zQ qS zz,cap);qa+=qq zF armR.ok zz){za u zu u<=qq zi u)tryIt<J>(qh-t,qh,qh+u zp qt za u=armF.qm[0];u<=qq;u=armF.qm zW)tryIt<J>(qh-t,qh,qh+u zp eg=(eg*15+qa)/16;arcPairs+=qX-qF;arcWould+=qa;}qk scan(){qV=qC=-1e100; qb F*qS=spanCap[es(1000)<full?10:es(10)];qb zw qh;F*p=zv zF es(100)<swapprob){ za i=zo 1,x);i<=zg x+1,n)zh{F l=le(p zc),r=ri(p zc);zJ=l;j<=r zX{ zb j<i-1 zN ri(p zl)<i)X;doSwap<qp>(j,i zp zb j>i+1 zN le(p zl)>i)X;doSwap<J>(i,j zp}}} zb arcMode==2||(arcMode&&eg>=arcGate&&es(100)>=arcExact)){filtered(qS);G;}ll from=qX;F cap=n; za b=x+1;b<n zi b){cap zQ cap,sr[b]z6!cap)ql;F qq zQ b+zg cap,qS[b-x]),n); zb le(p[b zB)>x+1)X;tryIt<J>(x,b,b+1)zK d=b+2;d<=qq zi d zN sl[d]<b-x)ql;qe bad=J;
zJ:V[p[d]].pre)zb ix zl>x&&ix zl<=b){bad=qp;ql;}zb bad)ql;tryIt<J>(x,b,d zp}cap=n; za b=x-1;b>0;--b){cap zQ cap,sl[b zB z6!cap)ql;F beg=zo b-zg cap,qS[x-b]),0 z6 ri(p[b])<x)X; tryIt<qp>(b-1,b,x)zK a=b-2;a>=beg;--a zN sr[a zB<x-b)ql;qe bad=J; zJ:V[p[a zB].suc)zb ix zl>b&&ix zl<=x){bad=qp;ql;}zb bad)ql;tryIt<qp>(a,b,x zp}cap=n; za a=x-1;a>=0;--a){cap zQ cap,sr[a zB);zJ:V[p[a zB].suc)zb ix zl>x)cap zQ cap,ix zl-x-1 z6!cap)ql; F qq zQ n,x+zg cap,qS[x-a]))zK d=x+1;d<=qq zi d zN sl[d]<x-a)ql;tryIt<J>(a,x,d zp} eg=(15*eg+F(qX-from))/16 zx;F widthChord=36,probChord=9,topChord=6; ll chordWins=0,chordReps=0,chordPairs zj F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qe cross(Repair&f,qb Move*ec=nullptr){qb zw D>0?f.qh:n-f.qh;F*p=zv; qv qW=[](F i){G D>0?i:n+1-i;};qv node=[&](F i){G p[qW(i)];}; qv qE=[&](F i,F j){G D>0?W[p zc][p[j zB]:W[p[n-j]][p[n-i zB];}; qv rm=[](F i){G D>0?sr zc:sl[n+1-i];};qv lm=[](F i){G D>0?sl zc:sr[n+1-i];}; qo Chord{F a,c,v,w;I key;};Chord list[10];F qa zj qv top=[&](F a,F c zN!rm(a+1))G; zb D>0?le(p[c zB)>a+1:ri(p[n-c])<n-a)G;F v=qE(a,c),w=qE(c,a z6 ec zy ea zQ v,w); zb ea>=-z2 S/2||z2 code(ea)!=z2 now||!z2 balance[0])G; ea==v?v+=z2 now*z2 S:w+=z2 now*z2 S zF zg v,w)<-z2 S/2)G; list[qa++]={a,c,v,w,0.};G;}zb zg v,w)<-z2 S/2)G; I key=v+w-qE(a,a)-qE(c,c)-f.beta*zg 0,zg v,w))*.83+f.temp*jitter zt zb qa==topChord&&key<=list[qa zV.key)G;F idx=qa<topChord?qa++:qa-1;
qc(idx&&list[idx zV.key<key){list[idx]=list[idx zV;--idx;}list[idx]={a,c,v,w,key};}zF ec){++ropen; F h[]={ec->a,ec->a+ec->d-ec->b,ec->d};zE<3 zX za k=j+1;k<3 zi k){ F a=D>0?h zl:n-h zA,c=D>0?h zA:n-h zl zF(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zp}qt zb x<n){ za c=x+2;c<n zi c)top(x,c)zK a zj a<x-1 zi a)top(a,x zp F ml zL mr zk;qe won=J zK u zj u<qa zi u){ ++chordReps;qv[a,c,v,w,ignore]=list zW;F len=c-a,umax=a,hi=c zK d=c+1;d<=zg n,c+widthChord)zi d){ zb lm(d)<len)ql;qe bad=J zF d>c+1)za y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qW(ix zn z6 t>a&&t<=c){bad=qp;ql zx zb bad)ql;hi=d;}zb hi==c)X;ml[c]=mr[c]=n; za i=c-1;i>a;--i){ml zc zQ ml[i zB,lm(i+1));mr zc zQ mr[i zB,rm(i+1)zp F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; za b=a+1;b<=zg c-1,a+widthChord)zi b){lim zQ lim,rm(b)z6!lim)ql; za y:(D>0?V[node(b)].suc:V[node(b)].pre)zy t=qW(ix zn z6 t<=c)umax=zo umax,t zp zb umax>b)X; F qq zQ{hi,b+lim,b+len+mr[b]})zK d=zo c+1,b+len-ml[b]);d<=qq zi d zN b==a+1&&d==c+1)X; ++chordPairs;rpairs+=ec!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py z6 qg.c+dc>B)X;F m=qE(b,d),t=qE(d,b); F ea zQ zg v,w),zg m,t)z6 ea<-z2 S/2)X; I z=v+w+m+t-qE(a,a)-qE(b,b)-qE(c,c)-qE(d,d)-f.coeff*dc-f.beta*zo-250000,zg ea,0))+f.temp*jitter zt zb ec){++rok;z-=z2 toll[0]*R;} zb f.qL&&z>f.qC-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t z6 z>f.qC){
f.backup=f.move;f.ee=f.qm;f.qV=f.qC;f.qC=z;won=qp; zb D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}qt{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;} F where=ea==v?a:ea==w?a+d-b:ea==m?d:a+d-c;f.qm=D>0?where:n-where zx}}zb ec&&won)++rhits;G won;} Y Learn{I out zL in zL err zj ll samples=0,refreshed zj qo Note{F x,y,w;I qj;}; Note notes[128];F qa=0,every=2100,qN zj F prior zk zL blend zu I rho=.039,eu=.1,debt=.25,ridge=.03; qk init(){zC zd i)ei(prior zc,W zc,qQ W zc zp qk sample(F k,I qj){ zw zq k],y=zq k zB;notes[qa++]={x,y,prior zO,qj};}qk finish(qe truncated){ I future=notes[qa zV.qj zK i=qa-1;i>=0;--i){qv[x,y,w,qj]=notes zc zF i+1<qa||!truncated){ I gap=(future-qj)*qE;I estimate=(-w+out zf+in zn z6 estimate>eu*R){ I e=em(gap-estimate,-R,R)zi samples;err+=abs(e); out zf=em((1.-rho*ridge)*out zf+rho*e,-debt*R,debt*R); in zn=em((1.-rho*ridge)*in zn+rho*e,-debt*R,debt*R zp}future=zo future,qj zp qa zj} qk sync(zN steps-qN<every)G zi refreshed;qN=steps; F x zL y zk;zC zd i)x zc=F(out zc),y zc=F(in zc); zC zd i)zE zd j)W zP=prior zP-x zc-y zl; F*p=zv;zC zd i)oldW[p zc]=W[p zc][p[i zB]zx Y Flux{ qA F CAP=4096,ITEM=CAP*4,HASH=8192;eo U=uint64_t;qo Mask{U a[8]{}; qk set(F i){a[i>>6]|=U(1)<<(i&63 zp qk del(F i){a[i>>6]&=~(U(1)<<(i&63)zp qe has(F i)qb{G(a[i>>6]>>(i&63))&1;}qe ep(qb Mask&b)qb{ U v zj zE<8 zX v|=a zl&b.a zl;G v!=0 zx;qo Group{Mask qJ,en;U pre[16],eb;F d,head,alt;
qe anchor;};qo Label{ll dc;I val;float qO;F qZ,group,k,qm;};Group GA[CAP],GB[CAP]; Label pool[ITEM],eh[CAP];F links zk[CAP],qW[HASH],items,groups;Mask need zL qP zL due zL cand zk; F succ zk zL cnt zk;U token zL op zL table[64][256]; I w zk zL arc zL mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qe rev; F rounds=7,sequence zj I mobility=0,freedom=89;I used=0.,late=.862; F beam=640,radius=120,qS=12,preserve zu Z F rk(F x){G rev&&x?n+1-x:x;} ll trials=0,joined=0,scans=0,survive=0,completed=0,wins zj I tangent,gain;Plan er; F atB zL rankB zL preB zL sucB zk;qe weighted=J;I share=.285,shift=0.,bval zk;qk ee(){shift=0.; zG zw er.a[rk(t)],k=rk(ix zf);atB zz=k;rankB zA=t;preB zA=atB[t zV;sucB[atB[t zV]=k;} sucB[atB[n]]zj zC zd i){I v=zo mean,w zc[sucB zc]);bval zc=v;shift+=share*(v-arc zc zp} Z I credit(F k,qb Mask&r){zw sucB zA;I a=k==n||r zR k+1)?arc zA:mean; I b=!x||r zR x)?bval zA:mean;G a+share*(b-a zp Z F diffB(qb Group&z,F t,F k){ G z.alt+z.qJ zR atB zz)-(rankB zA<=t zp qk prepare(zy*p=zv; Group&root=GA[0];root={};root.anchor=qp;root.head zj eh[0]={0,0.,0.f,0,0,0,-1};groups zu I q=.000002*zo qg.g,1);coef=zo qg.g,1)*invB;mean=0.;U x=1399123439;zC zd i){ qP zc={};due zc={};need zc={};cand zc={};cnt zc zj F u=p[rk(i)]; op zc=rev?(U(V zW.o)<<32)+V zW.p:(U(V zW.p)<<32)+V zW.o;x^=x<<13;x^=x>>7;x^=x<<17;token zc=x;zE zd j){ F v=p[rk(j)];F r=rev?E[v]zW.e:E zW[v].e;w zP=(rev?W[v]zW:W zW[v])+lround(.000002*qE*r)-q*r;
zb w zP>=R*gate||j==i+1)cand zc zZ j zp arc zc=w zc[i==n?0:i zB;mean+=arc zc;} mean=mean/(n+1)+impair*R;ee zt za zs zd i zy u=p[rk(i)];qb Node&h=V zW; due[rev?n+1-h.l:h.r]zZ i);qP[zo rev?n+1-h.r:h.l,i-radius)]zZ i);qb qv&pred=rev?h.suc:h.pre; zb pred.empty())root.en zZ i)zK v:pred){ F j=rk(ix[v]z6!need zc zR j)){need zc zZ j);succ zl[cnt zl++]=i zx root.qJ zZ i);root.eb^=token zc;} eh[0].val=shift-credit(0,root.qJ)zK t=2;t zd t)za q zj q<8 zi q)qP zz.a[q]|=qP[t zV.a[q]; U total zj z5 zd j zN!(j&31))root.pre[j/32]=total;total+=op zl;} zE<=n/8 zX za k zu k<256 zi k zy i=j*8+qu(k);table zl zA=table zl[k&(k-1)]+(i<=n?op zc:0 zp }Z U qF(qb Group&g,F k zy i=k>>5,b=i*4;ek r=ek(g.qJ.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre zc+table[b][r&255]+table[b zB[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Y Fare{ I share=.41,cap=1.25;float future zk zk;qk init(){zD{ zw zq rk(i)],r=rev?n+1-ze l:ze r;ll qI zj za t=n;t>=i;--t zN t<r&&!need[t zB zR i)){ qI+=ll(F(op zc))*F(op[t zB>>32)-ll(F(op zc>>32))*F(op[t zB);qI=zo qI,0LL zp qt qI zj future zz zc=float(share*zg cap*R,coef*qI)zp}}Z I subtotal(qb Group&g,F t,F first){ zb first>t)G 0.;I q=0. zK i=first>>6;i<=(t>>6)zh{ U qU=g.qJ zU zF i==t>>6)qU&=~U(0)>>(63-(t&63)); qc(qU){q+=future zz[64*i+qf(qU)];qU&=qU-1 zx G q zx Z float trim(){ zb items<=beam)G-1e30f; nth_element(pool,pool+beam,pool+items,[](qb Label&a,qb Label&b){G a.qO>b.qO;});items=beam;
G pool[beam].qO;}qe optimize(I qq){I old=qw;prepare zt Fare::init zt Group*qL=GA,*qm=GB; zG zb z1 items zj float worst=-1e30f zK g zj g<groups zi g){ zb!(g&255)&&z1 Group&z=qL[g]zi scans;F f=0,qy zj zC<8 zh{ U qU=z.qJ zU zF!f&&qU)f=i*64+qf(qU);U d=qU&due zz zU zF d){ zb qy||(d&(d-1))){qy=-1;ql;}qy=i*64+qf(d zp}zb qy<0)X; zb t-f>radius zN qy&&qy!=f)X;qy=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z.qJ zR t);qv add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k z6 zg nd,bd)>qS)G; U a=qF(z,k);ll diff=ll(F(op zA))*F(a>>32)-ll(F(a))*F(op zA>>32);I val=-1e100;F sel=-1; za h=z.head;h>=0;h=eh[h].qm){++joined;I r=eh[h].val+w[eh[h].k]zA zF r>val)val=r,sel=h;} val-=coef*diff zF z.qJ zR k-1))val+=(1.-share)*(mean-arc[k zV); F b=preB zA zF z.qJ zR b))val+=share*(mean-bval[b]z6 t==n)val+=w zA[0]-credit(k,z.qJ); I env=weighted?nd+share*(bd-nd):I(zg nd,bd)); float priority=val+fare-(k<=t?Fare::future zz zA:0.f)+R*env*(gamma+quad*env); zb preserve&&((k==t&&z.anchor)||(k==atB zz&&!z.alt)))priority=1e30f zF priority<worst)G; pool[items++]={eh[sel].dc+diff,val,priority,sel,g,k,nd}zF items==ITEM)worst=trim(zp zF qy){ zb z.en zR qy)&&qP zz zR qy))add(qy zp qt{zC<8 zh{ U qU=z.en zU&qP zz zU zF!qU)X zF gate>-9.){U can zj za h=z.head;h>=0;h=eh[h].qm)can|=cand[eh[h].k]zU zF i==f/64)can|=U(1)<<(f&63);qU&=can;} qc(qU zy k=i*64+qf(qU);qU&=qU-1;add(k zp}}}zb!items zm trim zt survive+=items; zb t==n)ql;eq(qW,0,qQ qW);groups zj za h zj h<items zi h){qv u=pool[h];F k=u.k;
links zz[h]=(u.qZ<<9)+k;qb Group&z=qL[u.group];Mask r=z.qJ;r.del(k); U eb=z.eb^token zA;F idx=eb&(HASH-1);qc(qW[idx]){qv&old=qm[qW[idx]zV; zb old.eb==eb&&!memcmp(&old.qJ,&r,qQ r))ql;idx=(idx+1)&(HASH-1 zp zb!qW[idx]){ Group&y=qm[groups];qW[idx]=++groups;y=z;y.eb=eb;y.qJ=r;y.alt=diffB(z,t,k); y.d=u.qm;y.head=-1;y.anchor=!y.d;y.en.del(k);zC<cnt zA zh{ F v=succ zA zc zF!r.ep(need[v]))y.en zZ v zp za i=(k>>5)+1;i<=n/32 zh y.pre zc-=op zA;} Group&y=qm[qW[idx]zV;u.qm=y.head;y.head=h;u.val-=credit(k,r);eh[h]=u;}swap(qL,qm zp ++completed;tangent=-1e90;F at=-1; zC<items zh zb pool zc.val>tangent&&qg.c+pool zc.dc<=B)tangent=pool zc.val,at=i zF at<0 zm Plan trial=qg;trial.a[rk(n)]=zq rk(pool[at].k)]; za i=n-1,h=pool[at].qZ;i;--i zy z=links zc[h];trial.a[rk(i)]=zq rk(z&511)];h=z>>9;}trial z3 zb trial.qj()>qw+1e-14){++wins;qI=trial;qw=trial.qj zt gain+=100.*(exp(qw)-exp(old))/(Q+100000*(n-1)zp G qp;}qe recorded=J;qk capture(I qG){ zb!recorded&&qG>=.25){er=qI;recorded=qp zx qk final(I qq){I qY=zr; zb qY+.004>=qq)G;qg=qI;ed zt mobility=0. zF!recorded)er=qg;zD{zw zv zc; mobility+=zg i-le(x),120)+zg ri(x)-i,120 zp mobility*=.5/n zF mobility>freedom)G; I stop=qY+(qq-qY)*(mobility>53?.55:.92);I factor=sqrt(480./n)*em(sqrt((stop-qY)/.49),.25,1.1); F base=em(F(beam*factor),64,1800),miss zj I pace=0.;zC<rounds zh{I a=zr,left=stop-a; zb left<.004||miss>=3)ql;rev=(i+sequence)&1;qg=qI;ed zt weighted=i>=3;beam=base zF i>=2){
beam=em(F(base*(.72+uni()*.93)),64,2048);radius=43+es(137);gate=-.95-.55*uni zt gamma=-.038-.14*uni zt impair=-.095-.215*uni zt quad=-.004-.018*uni(zp zb pace>0 zN left<pace*74)ql; beam zQ beam,F(zg 3000.,left*.82/pace))zp I mark=qw zF!optimize(stop))ql;I speed=(zr-a)/beam; pace=pace?.4*pace+.6*speed:speed zF qw>mark+1e-14)miss zj qt++miss;}used+=zr-qY zx Y Site{ I qj zL avg;I bonus(F t){G em(.83*qj zz,-.65*R,.65*R zp qk note(F t,I qm){I y=zo 0.,qm)-zo 0,-W[zq t]][zq t zB]); I a=em(y,-2.*R,2.*R);avg+=.0017*(a-avg);qj zz+=.116*(a-avg-qj zz zp}Y qK{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; qo Pending{Move original,other;F otherPivot,base,qa;I paid,alt;qe valid; qk reverse(z2 Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zt m.apply zt za i:{a,b,c,d})z4; --Learn::qa zx;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Y Cup{ qA F K=4;F owner zL eu zL ej,nxt zL target zk zL degree zk;F q,task[K]zL qH[K]; qe augment(F i){za k zj k<degree zc zi k zy j=target zc zA zF eu zl==ej)X; zb!owner zl){owner zl=i;G qp zx za k zj k<degree zc zi k zy j=target zc zA zF eu zl==ej)X; eu zl=ej zF augment(owner zl)){owner zl=i;G qp zx G J;}qe cover(qe){zD{ owner zc=nxt zc=degree zc zj zJ=i+1;j zd j){
zw zv zc,y=zv zl zF el zO||ze r<=zH l)target zc[degree zc++]=j zx za i=n;i;--i){++ej;augment(i zp q zj zD zb owner zc)nxt[owner zc]=i;qt++q; zb q>K||q<2 zm q zj zD zb!owner zc){qH[q]zj zJ=i;j;j=nxt zl)task[q][++qH[q]]=zv zl zi q;}G qp zx
#undef F
#undef G
#undef I
#undef J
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
#undef ea
#undef eb
#undef ec
#undef ed
#undef ee
#undef ef
#undef eg
#undef eh
#undef ei
#undef ej
#undef ek
#undef el
#undef em
#undef en
#undef eo
#undef ep
#undef eq
#undef er
#undef es
#undef et
#undef eu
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
#include <memory>
#define F int
#define G return
#define I double
#define J false
#define R edgeScale
#define X continue
#define Y namespace
#define Z inline
#define qa count
#define qb const
#define qc while
#define qd Ledger
#define qe bool
#define qf __builtin_ctzll
#define qg cur
#define qh pivot
#define qi vector
#define qj value
#define qk void
#define ql break
#define qm next
#define qn reroute
#define qo struct
#define qp true
#define qq end
#define qr push_back
#define qs choices
#define qt else
#define qu __builtin_ctz
#define qv auto
#define qw bestVal
#define qx feasible
#define qy mandatory
#define qz cheap
#define qA constexpr
#define qB start
#define qC highest
#define qD include
#define qE price
#define qF before
#define qG progress
#define qH size
#define qI best
#define qJ rest
#define qK Recourse
#define qL active
#define qM cost
#define qN last
#define qO rank
#define qP release
#define qQ sizeof
#define qR states
#define qS limit
#define qT backwards
#define qU bits
#define qV second
#define qW slot
#define qX scanned
#define qY begin
#define qZ prev
#define ea weak
#define eb hash
#define ec rescue
#define ed reset
#define ee alternate
#define ef __builtin_popcount
#define eg arcHistory
#define eh live
#define ei memcpy
#define ej stamp
#define ek unsigned
#define el desc
#define em clamp
#define en ready
#define eo using
#define ep intersects
#define eq memset
#define er parent
#define es pick
#define et retain
#define eu seen
#define za for(F
#define zb if(
#define zc [i]
#define zd <=n;++
#define ze V[x].
#define zf [x]
#define zg min(
#define zh ;++i)
#define zi ;++
#define zj =0;
#define zk [N]
#define zl [j]
#define zm )G J;
#define zn [y]
#define zo max(
#define zp );}
#define zq qg.a[
#define zr cpu()
#define zs i=1;i
#define zt ();
#define zu =1;
#define zv qg.a
#define zw F x=
#define zx ;}}
#define zy ){F
#define zz [t]
#define zA [k]
#define zB +1]
#define zC za i zj i
#define zD za zs zd i)
#define zE za j zj j
#define zF ;zb
#define zG za t zu t zd t){
#define zH V zn.
#define zI za x zu x zd x
#define zJ za j
#define zK ;za
#define zL zk,
#define zM za y:ze pre)
#define zN ){zb
#define zO zf zn
#define zP zc zl
#define zQ =zg
#define zR .has(
#define zS zk={}
#define zT V zc.
#define zU .a zc
#define zV -1]
#define zW [u]
#define zX zi j)
#define zY [zv zc]
#define zZ .set(
#define z1 zr>=qq zm
#define z2 qd::
#define z3 .assess zt
#define z4 oldW zY=W zY[zq i zB]
#define z5 zJ zu j
#define z6 )zF
#line 417 "BasinA.cpp"
Y Loom{eo Byte=ek char;qA I neg=-1e90;qA F cap=80000000; F d[4],x[4]zL ch zL r zL O[4]zL P[4]zL lo[4]zL hi[4]zk; F dep[4][4]zL qB[4]zL finish[4]zL beg zL L zL H zk; F bot zk zL top zk zL ej zk zL rank0 zL left[4][4]zL right[4][4]zk;qo Arena{F r=0,m=0,c zj unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qk reserve(F a,F b,F t){ zb r<a)buf.ed(),buf.ed(new I[r=a]z6 m<b)addr.ed(),addr.ed(new F[m=b]); zb c<t)trace.ed(),trace.ed(new Byte[c=t]zp}arena;I a zk zL b zk zL z zk zL w zk zL co; F why,qR,rows,used;Z I fee(F i,F k,F y){ G co*(ll(O zc[d zc]-O zc zA)*zH p-ll(P zc[d zc]-P zc zA)*zH o zp qk setup(F rad zy id[]={0,1,2,3}; zC<Cup::q zh zE<i zX zb Cup::qH[id zc]>Cup::qH[id zl])swap(id zc,id zl); zC<4 zh{d zc=i<Cup::q?Cup::qH[id zc]:0 zK u zu u<=d zc zi u){ F y=x zc zW=Cup::task[id zc]zW;ch zn=i;r zn=u;O zc zW=O zc[u zV+zH o;P zc zW=P zc[u zV+zH p zx zC<4 zh{za u zu u<=d zc zi u zy y=x zc zW;lo zc zW=zo zH l,lo zc[u zV+1); zE<4 zX dep zP zW=dep zP[u zV zK p:zH pre)dep zc[ch[p]]zW=zo dep zc[ch[p]]zW,r[p]zp hi zc[d zc]=n zK u=d zc;u;--u)hi zc[u zV zQ V[x zc zW].r,hi zc zW)-1;}F m zj zD{ F y=zv zc;rank0 zn=i zF ch zn)beg[++m]=i;}beg[m zB=n+1;z5<4 zi j zy k zj za u zj u<=d zl zi u){ zb u>rad)lo zl zW=zo lo zl zW,rank0[x zl[u-rad]]z6 u+rad<d zl)hi zl zW zQ hi zl zW,rank0[x zl[u+rad zB]-1); qc(k<d[0]&&dep[0]zl[k zB<=u)++k;qB zl zW=dep zl[0]zW;finish zl zW=k zx za zs<4 zh z5<4 zX zb i!=j zy a=0,b zj za u zj u<=d zc zi u){
qc(a<=d zl&&(hi zl[a]<lo zc zW||a<dep zP zW))++a;qc(b<d zl&&lo zl[b zB<=hi zc zW&&dep zl zc[b zB<=u)++b; left zP zW=a;right zP zW=b zx F l=0,h zj zC<=m zh{qc(h<d[0]&&lo[0][h zB-h-1<=i)++h; qc(l<d[0]&&hi[0][l]-l<i)++l;L zc=zo l,beg[zo 0,i-rad)]-i);H zc zQ h,beg[zg m,i+rad)zB-1-i zp I g=zo 1,qg.g);co=g*invB;qv qM=[&](F u,F v){G E zW[v].g-.000002*g*E zW[v].e;}; za v zu v zd v){I base=qM(x[ch[v]][r[v]zV,v)zK u zj u zd u)w zW[v]=qM(u,v)-base;} za u zj u zd u)za k zj k<=d[0]zi k){a zW zA=w[x[0]zA]zW;b zW zA=w zW[x[0]zA];z zW zA=fee(0,k,u zp} eo D2[[gnu::vector_size(16)]]=I;eo I2[[gnu::vector_size(16)]]=long long; Z D2 load(qb I*p){D2 v;ei(&v,p,16);G v;} Z I2 readTag(qb ll*p){I2 v;ei(&v,p,16);G v;} Z qk store(qk*p,qb qv&v){ei(p,&v,16 zp Z D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,Plan&out,I qq){qR=rows=used=why zj zb!Cup::cover(J)||Cup::q>4){why=2;G neg;} setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,zg cap,A*sz)); I*buf=arena.buf.get zt F*addr=arena.addr.get zt Byte*trace=arena.trace.get zt eq(ej,-1,qQ ej); F v[4]={},step[]={0,0,C,1}zK&u=v[1];u<A zi u) za v2=left[1][2]zW;v2<=right[1][2]zW zi v2){v[2]=v2; za v3=zo left[1][3]zW,left[2][3][v2]),e zQ right[1][3]zW,right[2][3][v2]);v3<=e zi v3){ zb!(rows++&1023)&&zr>=qq){why zu G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; za zs<4 zh{F j=v zc;l=zo l,zo qB zP,lo zP-h));p zQ p,zg finish zP,hi zP-h)zp
zb l>p)X zF qR+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=qR-l;Byte*path=trace+qR; qR+=p-l+1;ll tag zk;eq(tag+l,0,(p-l+1)*qQ(ll));I*dst=buf+id*K; F qN[]={0,x[1]zW,x[2][v2],x[3][v3]}zK zs<4 zh{I*row=dst+i*sz zF!v zc){ fill(row+l,row+p+1,neg z6!h)row[0]zj X;}F j=v2-(i==2),k=v3-(i==3); zb ej zl zA!=u-(i==1)){fill(row+l,row+p+1,neg);X;}F ll=zo l,bot zl zA),rr zQ p,top zl zA); zb ll>rr){fill(row+l,row+p+1,neg);X;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=qN zc;I f zj za c zu c<i zi c)f+=fee(c,v[c],y);I d1=i==1?0:w[qN[1]]zn,d2=i==2?0:w[qN[2]]zn,d3=i==3?0:w[qN[3]]zn; I*src=dst-step zc*K;F k0=ll;for(;k0<rr;k0+=2 zy k=k0; D2 e0=load(src+k)+load(a zn+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z zn+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))zp za k=k0;k<=rr zi k){ I e0=src zA+a zn zA,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0=zo e0,e1),p1=zo e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row zA=zo p0,p1)+z zn zA+f;tag zA|=t<<(i*2 zp} dst[l]=h?neg:0.;path[0]=tag[l]zK k=l+1;k<=p zi k){ I e0=dst[k zV,e1=dst[sz+k zV+b[qN[1]]zA,e2=dst[2*sz+k zV+b[qN[2]]zA,e3=dst[3*sz+k zV+b[qN[3]]zA; I p0=zo e0,e1),p1=zo e2,e3);path[k-l]=tag zA|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst zA=zo p0,p1 zp++used;ej[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p zx I qI=neg;F h=-1;
zC<4 zh zb buf[(i+1)*sz zV>qI)qI=buf[(i+1)*sz zV,h=i zF h<0){why=4;G neg;} zC<4 zh v zc=d zc;out=qg zK t=n;t;--t zy where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "BasinA.cpp"
F qZ=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a zz=x[h][v[h]--];h=qZ;}out z3
I g=zo 1,qg.g),real=out.g-qg.g-co*(out.c-qg.c)-g*.000002*(out.e-qg.e);G real zx Y Loom{ F radius=8,passes,wins,all;I spent,saved;qe small(zy stack[4],c zj zD{ zw qI zU,j zj for(;j<c zi j zy z=stack zl zF el[z]zf||V[z].r<=ze l)ql;}zb j==c zN c==4 zm stack[c++]=x zx G qp;}qk run(I qq){I qB=zr zF qB+.01>=qq||!small())G;qg=qI; zb!Cup::cover(J))G;F qR zu zC<Cup::q zh qR*=Cup::qH zc+1; F rad=qR<(qq-qB)*25.e6?n:zg n,radius);F miss zj zC<20&&miss<2&&zr+.005<qq zh{Plan out; I gain=solve(rad,out,qq-.003 z6 why)ql zi passes;all+=rad==n; zb gain>1.e-8&&out.c<=B&&out.qj()>qw+1.e-13){I old=qw;qg=out;et()zi wins;miss zj saved+=100.*(exp(qw)-exp(old))/(Q+100000.*(n-1)zp qt{zb rad==n)ql;rad zQ n,rad*2)zi miss zx spent=zr-qB zx qk chained(I qq zN zr>=qq)G;qg=qI;ed zt initW zt Learn::init zt zC<4096 zh{noise zc=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zp I qB=zr,blockT=heat*R;zC zd i)z4; F accepted=0,attempt zj ll improves=0,turn=0,stuck=0,same=0,ej zj I now=qB;qc(qp){ zb(chains&15)==0||qX-ej>=250000){now=zr;ej=qX;}zb now>=qq)G; I qG=(now-qB)/(qq-qB);Flux::capture(qG z6 Flux::rounds&&qG>=Flux::late){ Plan current=qg;I old=qw;Loom::run(qq);Flux::final(qq);qg=qw>old+1e-12?qI:current;ed zt zC zd i)z4;Flux::rounds zj now=zr zF now>=qq)G; qG=(now-qB)/(qq-qB zp Repair r{};r.qh=es(n+1);F tour=(ctrl&2)?es(tourMax):3; zE<tour zi j zy d=es(n+1);qv w=[](F k){G W[zq k]][zq k zB];}zF w(d)<w(r.qh))r.qh=d;
}++chains;F lo=n,hi zj F depth=(ctrl&2)?dmin+es(dband):4+es(14);Move trail[64]; z2 Book book;copy_n(z2 quota,2,z2 balance);qv forbid=[&](F e){ zw zq e],y=zq e zB;F*p=&W zO;book.mark(*p,-z2 S*(1+z2 now)zp; I T=(ctrl&1)?blockT:R*(heat*(1.-qG)+.006*qG);Plan keep,origin=qg; I orig=qg.qj(),record=qw;I kbest=-1e100;F changed zj qK::Pending qn{}; Pend::Hold wait{},saved{};qe switched=J,armed=J,had=J,waiting=J,contains=J; qe visited=J,pickedBackup=J zK k zj k<depth zi k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=R*gumb*(1.-roll*qG)*uni zt r.coeff=qg.g*invB;z2 now=k;r.prepare(wait,k+2<depth,k);r.scan zt zb k&&rescueMode&&trail[k zV.b==trail[k zV.c&&z2 balance[0]&&es(100)<rescueProb){qv p=&trail[k zV; zb rescueMode>1){cross<1>(r,p);cross<-1>(r,p zp qt zb rng()&1)cross<1>(r,p);qt cross<-1>(r,p zp zb es(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zF k)Site::note(r.qh,r.qC); zb qn.valid){eo Y qK zi offered;I continuation=qn.paid+zo 0.,r.qC); qe back=continuation+margin*R<qn.alt+Site::bonus(qn.otherPivot z6 mode==2)back=back&&k<=2; zb mode==3)back=back&&qG>.42 zF back){ ++rewound;qn.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qp; r.move=qn.other;r.qm=qn.otherPivot;r.qC=qn.alt;r.qV=-1.e100 zi qn.qa;} qn.valid=J;}zb r.qC<-1e10)ql;I qF=qg.qj zt F oldSize=book.used;z2 now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail zA=q;q.eval zt
forbid(q.a);forbid(q.b);forbid(q.d z6 q.b!=q.c)forbid(q.c);lo zQ lo,q.a);hi=zo hi,q.d);q.apply()zi steps; qv update=[&](F i zy&w=W zY[zq i zB];book.post(w);oldW zY=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c z6 q.b!=q.c)update(q.a+q.d-q.b);et zt r.qh=r.qm; zb(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qh);I val=qg.qj zt Learn::sample(r.qh,val); zb val>kbest){keep=qg;kbest=val;changed=k+1;pickedBackup=visited;contains=switched zF visited)++qK::won;} zb qK::mode&&qn.qa<qK::maxBack&&r.qC-r.qV<qK::spread*R&&k+1<depth){ I paid=(val-qF)*qE zF paid<r.qV-qK::trigger*R){ qn.original=q;qn.other=r.backup;qn.base=oldSize;qn.paid=paid;qn.otherPivot=r.ee; qn.alt=r.qV-qK::faith*r.temp*3.;qn.valid=qp zx zb(steps&63)==0||qX-ej>=250000){now=zr;ej=qX zF now>=qq)ql;}zb ctrl&4){ I residual=(val-orig)*qE-zg 0,W[zq r.qh]][zq r.qh zB]); zb(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zt zb residual<-(cut*R+branchTax*T)&&!qn.valid)ql zx book.undo zt zb Learn::qa)Learn::finish(Learn::qa>=depth)zi attempt; zb changed&&kbest>orig+T/qE*logt[rng()&65535]){qg=keep zF kbest!=orig){++accepted;turn+=changed;}qt++same; zb qw>record){++improves zF contains)++Pend::records zF pickedBackup)++qK::descended zx qt{++stuck; qg=origin;}zb(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-qG,coolPow)+targetEnd; blockT=em(blockT*exp(speed*(target-I(accepted)/attempt)),.004*R,tmax*R);accepted=attempt zj} zb(ctrl&8)&&qg.qj()<qw-24.*T/qE){qg=qI;lo zj hi=n;}zb hi>lo zN(hi-lo)*12>n)ed zt
qt rebuild(lo+1,hi)zK i=lo;i<=hi zh z4;}Learn::sync(zp}Y Fray{ eo Y Flux;F task zL bound zL slack zL first zk zL ht[CAP*8];ll must zL passes,qR,arcs,trims; Mask by zk;qo Pick{ll qj;U eb;F er,k;}qs[CAP*2];F cutoff(F t,qb Mask&qJ zy d=t-1; for(;;zy b=first zz[d],unselected zj zC<8 zh unselected+=__builtin_popcountll(qJ zU&by[b]zU); F qa=t-1-(b-slack[b])+unselected zF qa==slack[b])G b zF qa<0||qa>=d)G 0;d=qa zx qe solve(I qq,F cap,qe qT,ll ceiling){++passes;Group*qL=GA,*qm=GB; Group&root=qL[0];root={};F qO zL l zL o zL p zL freq zS;zD{task zc=i; o zc=qT?zT p:zT o;p zc=qT?zT o:zT p;}sort(task+1,task+n+1,[&](F x,F y){ F z=o zf*p zn-o zn*p zf;G z?z<0:x<y;});zC zd i){cnt zc zj need zc={};qP zc={};by zc={};} U total=0,seed0=479811351;ll low=Cbase;op[0]zj zD{zw task zc;qO zf=i; bound zc=qT?n+1-ze l:ze r;l zc=qT?n+1-ze r:ze l; ++freq[bound zc];qP[l zc]zZ i);by[bound zc]zZ i z6!(i&31))root.pre[i/32]=total; op zc=(U(p zf)<<32)+o zf;low+=ll(F(total))*p zf;total+=op zc;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zc=seed0;root.qJ zZ i);root.eb^=token zc;}zD{zw task zc;must zc zj z5<i zi j zy y=task zl zF bound zc<=l zl||(qT?anc zO:el zO)) must zc+=o zf*p zn-o zn*p zf;}low+=must zc;qb qv&qZ=qT?ze suc:ze pre; zb qZ.empty())root.en zZ i)zK y:qZ){ F j=qO zn zF!need zc zR j)){need zc zZ j);succ zl[cnt zl++]=i zx freq zc+=freq[i zV;slack zc=i-freq zc; zE<8 zX{qP zc.a zl|=qP[i zV.a zl;by zc.a zl|=by[i zV.a zl zx zb low>ceiling zm
za t=n;t;--t)za d zj d zd d)first zz[d]=slack zz<=d?t:first[t zB[d]; zE<=n/8 zX za k zu k<256 zi k zy i=j*8+qu(k);table zl zA=table zl[k&(k-1)]+(i<=n?op zc:0 zp F qa=1,sz=8;qc(sz<8*cap)sz*=2;eh[0].dc=low;zG zb z1 F num zj ll worst=ceiling;eq(ht,0,sz*qQ(F));qv prune=[&](){++trims; nth_element(qs,qs+cap,qs+num,[](qb Pick&a,qb Pick&b){ G a.qj==b.qj?a.eb<b.eb:a.qj<b.qj;});worst=qs[cap].qj;num=cap;eq(ht,0,sz*qQ(F)); zE<num zi j zy u=qs zl.eb&(sz-1);qc(ht zW)u=(u+1)&(sz-1);ht zW=j+1 zx zK g zj g<qa zi g){ zb!(g&63)&&z1 qv&z=qL[g];F b=cutoff(t,z.qJ)zi qR;zC<8 zh{ U mask=z.en zU&qP zz zU&by[b]zU;qc(mask zy k=i*64+qf(mask);mask&=mask-1 zi arcs; U a=qF(z,k);ll extra=ll(F(op zA))*F(a>>32)-ll(F(a))*F(op zA>>32)-must zA; ll v=eh[g].dc+extra zF v>worst)X;U eb=z.eb^token zA;F u=eb&(sz-1);qc(ht zW){ qv&old=qs[ht zW zV zF old.eb==eb){Mask x=z.qJ,y=qL[old.er].qJ;x.del(k);y.del(old.k); zb!memcmp(&x,&y,qQ x))ql;}u=(u+1)&(sz-1 zp zb!ht zW){ht zW=++num;qs[num zV={v,eb,g,k};} qt zb v<qs[ht zW zV.qj)qs[ht zW zV={v,eb,g,k}zF num==cap*2)prune(zp}}zb!num zm zb num>cap)prune zt qa=num;zE<num zX{qv u=qs zl;F k=u.k; links zz zl=(u.er<<9)|k;eh zl.dc=u.qj; qv&y=qm zl;y=qL[u.er];y.eb=u.eb;y.qJ.del(k);y.en.del(k)zK d zj d<cnt zA zi d){ F v=succ zA[d]zF!y.qJ.ep(need[v]))y.en zZ v zp za d=(k>>5)+1;d<=n/32 zi d)y.pre[d]-=op zA;} swap(qL,qm zp Plan q=qg zK i=n,h zj i;--i zy z=links zc[h];q.a[qT?n+1-i:i]=task[z&511];h=z>>9;} q z3 zb q.c!=eh[0].dc||q.c>ceiling zm qe eu zS;zD{
zw q zU zF!x||x>n||eu zf||ze l>i||ze r<i zm zM zb!eu zn zm eu zf=qp;}qg=q;et zt G qp;}qk find(I qq){za cap:{128,1024,4096})za r zj r<2 zi r){ zb qx||zr>=qq)G;solve(qq,cap,r,cap==128?qz.c:B zp}}Y Peel{eo Y Flux; qe pilot(qb qi<F>&p,F*qF,F*after,I qq,Plan&res){qA F Q=11; F n0=p.qH(),q=0,l[Q]={},a[Q]zL o[Q]zS,band zS,qW zS,need0 zk[Q]={};U weight[Q],prod zu{ eo Y Cup zK zs<=n0;i++){owner zc=nxt zc=degree zc zj zJ=i+1;j<=n0;j++)zb el[qz.a[p[i zV]][qz.a[p[j zV]])target zc[degree zc++]=j;} za i=n0;i;--i)++ej,augment(i)zK zs<=n0;i++)zb owner zc)nxt[owner zc]=i; za zs<=n0;i++)zb!owner zc zN q==Q zm zJ=i;j;j=nxt zl zy y=qz.a[p[j zV]; o[q][l[q]zB=o[q][l[q]]+zH o;a[q][l[q]++]=y;}q++zx F first zS,low zL high zk zK k zj k<n0;k++){ zb k)band zA=band[k zV+(p zA!=p[k zV+1 z6 k&&band zA!=band[k zV)first[band zA]=k;qW[band zA]=k; zw qz.a[p zA];low zf zj high zf=n0-1;qc(low zf<n0&&!cand[low zf]zR x))low zf++; qc(high zf>=0&&!cand[high zf]zR x))high zf--;}zb q<2 zm F m=band[n0 zV,D=0,off[Q][Q]; zC<q;i++){weight zc=prod zF prod>(~U(0))/(l zc+1)zm prod*=l zc+1; zE<i;j++)off zP=D,D+=(l zc+1)*(l zl+1); za k:p)za y zj y<l zc;y++)zb anc[qz.a zA][a zc zn])need0[qz.a zA]zc=y+1;}qb ll INF=1LL<<60; zb ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zm F base[Q],span zj zC<q;i++)base zc=span,span+=l zc+1;qi<ll>d((m+1)*D),f((m+1)*D),qM(m*span*q),mu(qM.qH()); ll tilt zS;qv pos=[&](F b,F i,F s,F j){G((b*span+base zc+s)*q+j zp; qv step=[&](F k,F i,F s,F j,F t zy y=a zc[s];qv&x=V zn;
qe fail=need0 zn zl>t||zo{s+t,low zn,first[band zA]})>zg{s+t+n0-l zc-l zl,high zn,k}); G 4000000000LL*fail+ll(o zc[s]+qF zA+(q-1)*o zl zz)*x.p+ll(after zA)*x.o;}zK b zj b<m;b++){ F v=qW[b];F gp=after[v]-after[v zB,go=qF[v zB-qF[v];zC<q;i++){ll x zj za z zu z<=l zc;z++){ qv&u=V[a zc[z zV];x+=ll(gp)*u.o-ll(go)*u.p;zE<q;j++)zb i!=j)qM[pos(b,i,z,j)]=-x zx}F rounds=m?20:0; za it zj it<=rounds;it++){fill(d.qY(),d.qq(),INF);fill(f.qY(),f.qq(),INF);fill(mu.qY(),mu.qq(),INF); za zs<q;i++)zE<i;j++zy w=l zl+1,h=off zP;d[h+D*m+l zc*w+l zl]=f[h]zj za b=m;b>=0;b--)za s=l zc;s>=0;s--)za t=l zl;t>=0;t--zy r=h+D*b+s*w+t,k=qW[b];ll&v=d[r]; zb b<m)v=d[r+D]+qM[pos(b,i,s,j)]+qM[pos(b,j,t,i)]zF s<l zc)v zQ v,d[r+w]+step(k,i,s,j,t)); zb t<l zl)v zQ v,d[r zB+step(k,j,t,i,s)zp zb it<rounds)za b zj b<m;b++)za s zj s<=l zc;s++)za t zj t<=l zl;t++){ F r=h+D*b+s*w+t,k=qW[b],u=pos(b,i,s,j),v=pos(b,j,t,i z6 s<l zc)f[r+w]zQ f[r+w],f[r]+step(k,i,s,j,t)); zb t<l zl)f[r zB zQ f[r zB,f[r]+step(k,j,t,i,s));ll z=f[r]+qM zW+qM[v];f[r+D]zQ f[r+D],z);z+=d[r+D]-d[h]; mu zW zQ mu zW,z);mu[v]zQ mu[v],z zp zb z1}za b=m-1;b>=0;b--zy lim=qW[b]+1; qi<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);zC<q;i++)za s zj s<=l zc;s++){ zE<q;j++)zb j!=i)u[base zc+s]-=qM[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]zj za k zj k<q;k++)za y zj y<=lim;y++zy a=k*W+y,z=(q-k)*W+y zF pref[a]!=INF)za s zj s<=zg l zA,lim-y);s++) pref[a+W+s]zQ pref[a+W+s],pref[a]+u[base zA+s]z6 suf[z]!=INF)za s zj s<=zg l[q-1-k],lim-y);s++)
suf[z-W+s]zQ suf[z-W+s],suf[z]+u[base[q-1-k]+s]zp tilt[b]=tilt[b zB+pref[q*W+lim]zF it==rounds)X; zC<q;i++)za s zj s<=l zc;s++){ll h=INF; za v zj v+s<=lim;v++)zb pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF) h zQ h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]z6 h==INF)X;ll avg=h+u[base zc+s]-pref[q*W+lim]; zE<q;j++)zb i!=j)avg+=mu[pos(b,i,s,j)];zE<q;j++)zb i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu zA)/(m+1);qM zA+=z zF abs(qM zA)>(1LL<<45)zm}}}} qi<ll>().swap(f);qi<ll>().swap(d);qi<ll>cal((n0+1)*D)zK zs<q;i++)zE<i;j++){ F w=l zl+1,h=off zP zK k=n0-1;k>=0;k--zy b=band zA,hole=qW[b]==k&&b<m; za s=l zc;s>=0;s--)za t=l zl;t>=0;t--zy r=h+D*k+s*w+t;qv get=[&](F x,F y){ G cal[D*(k+1)+h+x*w+y]+(hole?qM[pos(b,i,x,j)]+qM[pos(b,j,y,i)]:0LL zp;ll z=get(s,t); zb k==s+t+n0-l zc-l zl)z+=4000000000000LL; zb s<l zc&&cand zA zR a zc[s])&&need0[a zc[s]]zl<=t)z zQ z,get(s+1,t)+step(k,i,s,j,t)); zb t<l zl&&cand zA zR a zl zz)&&need0[a zl zz]zc<=s)z zQ z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z zx zb z1}qo Item{ll paid;U key;F qN,er;};qi<Item>row={{0,0,0,-1}}; F ht zQ n0+2,19);qi<F>index(1<<ht);qi<pair<ll,F>>heap={{0,0}};F num zj qc(!heap.empty()){ pop_heap(heap.qY(),heap.qq());qv[f,g]=heap.back zt heap.pop_back zt zb row[g].qN<0)X; row[g].qN=~row[g].qN zF!(++num&255)&&z1 Item qg=row[g];F x[Q],k=0,mass zj zC<q;i++)x zc=qg.key/weight zc%(l zc+1),k+=x zc,mass+=o zc[x zc]zF k==n0){res=qz; qc(k)res.a[p[--k]]=~row[g].qN,g=row[g].er;G qp;}zC<q;i++)zb x zc<l zc){
F y=a zc[x zc]zF!cand zA zR y))X;qe ok=qp;zE<q;j++)zb x zl<need0 zn zl)ok=J; zb!ok)X;U key=qg.key+weight zc;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qc(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1); ll fee=qg.paid+ll(mass+qF zA)*zH p+ll(after zA)*zH o zF!index[h]zN row.qH()>=200000){G J;} index[h]=row.qH zt row.qr({1LL<<60,key,0,0}zp F id=index[h];qv&u=row[id]zF u.qN<0||u.paid<=fee)X; u={fee,key,y,g};F z0=k+1==n0?m:band[k zB,h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0]zi x zc; za z zu z<q;z++)zE<z;j++)key0+=cal[h0+off[z]zl+x[z]*(l zl+1)+x zl];--x zc; zb heap.qH()>=450000 zm heap.emplace_back(-key0,id);push_heap(heap.qY(),heap.qq()zp}G J;} ll qR,arcs;F parts,done;qe leaf(qb qi<F>&p,I qq zy m=p.qH zt zb m<=1)G qp; F qO zL qF zL after zL lo zL hi zk;Mask all;zD qO[qz zU]=i; za i:p)all zZ qz zU);U eb=0,random=37499816439ULL;zE<m zX{ zw qz.a[p zl],l=ze l,r=ze r;need zf={}; zM zb all zR y))need zf zZ y);qt l=zo l,qO zn+1); za y:ze suc)zb!all zR y))r zQ r,qO zn-1); lo zf=l;hi zf=r zK t zj t<m zi t)zb l<=p zz&&p zz<=r)cand zz zZ x); random^=random<<13;random^=random>>7;random^=random<<17;token zf=random;eb^=random;}F o=0,w zj zD zb!all zR qz zU))w+=V[qz zU].p zK i=1,t zj i zd i){zw qz zU; zb all zR x)){qF zz=o;after[t++]=w;}qt o+=ze o,w-=ze p;}Plan q zF pilot(p,qF,after,qq,q))goto publish;{ Mask dom zS zK z:p zy y=qz.a[z]zK h:p){zw qz.a[h]; zb y==x||hi zf>hi zn||anc zO||anc zn zf)X;qe ok=qp; za a:zH suc)zb all zR a)&&!el zf[a]&&lo[a]<=hi zf){ok=J;ql;}zb!ok)X;
F a=zH o-ze o,b=ze p-zH p;ll d=ll(zH o)*ze p-ll(ze o)*zH p zF a<0||b<0 zN d<=0||m>96)X; za t zu t<=n&&d>=0 zi t)zb t!=x&&t!=y zy bottom=all zR t)?lo zz:qO zz,top=all zR t)?hi zz:qO zz; zb top>zo lo zf,lo zn)&&bottom<hi zf) d+=zg 0LL,ll(a)*V zz.p+ll(b)*V zz.o zp}zb d>0||(d==0&&x<y))dom zn zZ x zp zb z1} qo State{Mask qJ;U h;F head;ll val;};qi<State>a,b;qi<ek>trace; static F tab[1<<17];F qB zk;a.assign(1,State{all,eb,0,0});trace.clear zt za t zj t<m zi t){ qB zz=trace.qH zt zb qB zz>12000000 zm eq(tab,0,qQ tab);b.clear zt zE<(F)a.qH()zi j zN!(++qR&63)&&z1 qv&u=a zl;Mask en; za z zj z<8 zi z){U f=u.qJ.a[z]&cand zz.a[z];qc(f zy y=z*64+qf(f);f&=f-1; zb!u.qJ.ep(need zn))en zZ y zp}za z zj z<8 zi z){U f=en.a[z];qc(f){ F y=z*64+qf(f);f&=f-1 zF en.ep(dom zn))X zi arcs; ll qj=u.val+ll(u.head+qF zz)*zH p+ll(after zz)*zH o;Mask qJ=u.qJ;qJ.del(y);U h=u.h^token zn; F id=h&131071;qc(tab[id]){qv&v=b[tab[id]zV zF h==v.h&&!memcmp(&v.qJ,&qJ,qQ qJ))ql; id=(id+1)&131071;}zb!tab[id]zN b.qH()==65536 zm b.qr({qJ,h,u.head+zH o,1LL<<61}); tab[id]=b.qH zt trace.qr(0 zp F k=tab[id]-1 zF qj<b zA.val)b zA.val=qj,trace[qB zz+k]=(j<<9)|y zx} zb b.empty()zm a.swap(b zp q=qz; za i=m-1,k zj i>=0;--i){ek h=trace[qB zc+k];q.a[p zc]=h&511;k=h>>9 zx publish: q z3 F eu zS;zD{zw q zU zF x<1||x>n||eu zf||ze l>i||ze r<i zm zM zb!eu zn zm eu zf zu}zb q.c<qz.c){qg=q;et(zp G qp;} qk run(I qq){qi<qi<F>>pending(1);zD pending[0].qr(i);
qc(!pending.empty()&&zr<qq){qv p=move(pending.back());pending.pop_back zt F m=p.qH(),a=0,b=0,qI zj zC<m zh{F lo=n,hi zj zJ=i;j<m zX{qv&v=V[qz.a[p zl]];lo zQ lo,v.l);hi=zo hi,v.r); zb i&&lo<=p[i zV)ql zF j+1<m&&hi>=p[j zB)X;F d zQ j+1-i,m-j-1+i z6 d>qI)qI=d,a=i,b=j+1 zx zb qI){ pending.emplace_back(p.qY()+a,p.qY()+b);p.erase(p.qY()+a,p.qY()+b);pending.qr(move(p)zp qt{ ++parts;zE<m zX cand zl={};done+=leaf(p,qq zp}}}Y Trim{F dropped zj qe extra(F x,F y){ G ze r<zH l||(el zf&anc zn).any(zp qk run(){zI){ dropped+=erase_if(ze suc,[&](F y){G extra(x,y zp);erase_if(ze pre,[&](F y){G extra(y,x zp zp}} Y Basin{ ll f zk zL debt zL flo; F g zL cnt zL qO zL par zk; qo Link{float w;F a,b;}; F own(F x){qc(g zf!=x)x=g zf;G x;} qe groups(I qq,I rr,F lim,qe randomize){ qi<Link>edge;edge.reserve(6*n); zI){g zf=x;cnt zf zu zb!(x&15)&&zr>qq zm pair<float,F>near[6];F k zj za y zu y zd y)zb y!=x){ F gap=zo ze l,zH l)-zg ze r,zH r); zb gap>n/4)X; I a=E zO.g-rr*E zO.e,b=E zn zf.g-rr*E zn zf.e; zb el zn zf)a=-1e5 zF el zO)b=-1e5; float w=randomize?float((x*9127u+y*8329u)^(x*y*371u)):float(zo a,b)+.28*zg a,b)-390*zo 0,gap)); zb k==6&&near[5].first>=w)X; F i zQ k,5);qc(i&&near[i zV.first<w)near zc=near[i zV,--i;near zc={w,y};k zQ k+1,6); } zC<k zh edge.qr({near zc.first,x,near zc.qV}); } sort(edge.qY(),edge.qq(),[](qb Link&u,qb Link&v){G u.w>v.w;}); for(qv a:edge){zw own(a.a),y=own(a.b z6 x!=y&&cnt zf+cnt zn<=lim zN cnt zf<cnt zn)swap(x,y);g zn=x;cnt zf+=cnt zn zx zI)qO zf=own(x);
G qp; } qe decode(Plan&q,I qq,F arm,I key,qe clustered){ ll dt zk;F due zS,eu zS,remain zS,M zS;copy_n(debt,n+1,dt); F p=0,qN zj ll low=flo;I ref=zo 1,qI.g),rr=ref*.000002,cf=ref*invB*key; zI){++due[ze r];p+=ze p;eu zf=ze pre.qH()zi remain[qO zf];} zG zb!(t&7)&&zr>qq zm F c=0,b=n;zJ=t;j zd j){c+=due zl zF c==j-t+1){b=j;ql zx F x zj ll pay zj I v=-1e99; za y zu y zd y)zb eu zn==0&&zH l<=t&&zH r<=b){ ll advance=ll(zH o)*(p-zH p)-dt zn zF low+advance>B)X; I h=E[qN]zn.g-rr*E[qN]zn.e-cf*advance; zb clustered){ qb F a=qO zn,z=qO[qN]; zb qN&&a==z)h+=35000;  zb remain[a]>0)h+=arm*1300.*zg 14,remain[a]-1); h+=3600.*M[a]/zo 1,remain[a]); } zb h>v)v=h,x=y,pay=advance; } zb!x zm q.a zz=qN=x;--due[ze r];low+=pay;p-=ze p;eu zf=-1;--remain[qO zf]; za y:ze suc zN!--eu zn)++M[qO zn];} za y zu y zd y)zb eu zn>=0)dt zn-=f zO; } q z3 zb q.c!=low||q.c>B zm F seen0 zS; zG zw q.a zz zF!x||seen0 zf||ze l>t||ze r<t zm zM zb!seen0 zn zm seen0 zf=t;} G qp; } qe run(I qq,Plan&out){ flo=Cbase;fill_n(debt,n+1,0); zI)za y=x+1;y zd y){ ll a=ll(ze o)*zH p,b=ll(zH o)*ze p; ll k=el zO||ze r<=zH l?a:el zn zf||zH r<=ze l?b:zg a,b); f zO=f zn zf=k;debt zf+=k;debt zn+=k;flo+=k; } qe got=J;I v=-1e99; za z zj z<3&&zr+.01<qq zi z){ qe valid=groups(qq,zo 1,qI.g)*.000002,9+8*z,
#ifdef RAND_BASIN
qp
#else
J
#endif
); zb!valid)ql; za a zj a<2&&zr+.006<qq zi a){ Plan q; zb decode(q,qq,1+a,.35+.45*z,
#ifdef SINGLE_BASIN
J
#else
qp
#endif
)&&q.qj()>v){out=q;got=qp;v=q.qj(zp } } G got; } }

F main(){read zt qz.c=1LL<<62;construct(0. z6 n>1){zC<65536 zh logt zc=log((i+.5)/65536.); zC<8&&(!qx||i<2)zh construct(uni()*.25 z6!qx){Density::compute zt construct(0.,qp); zb!qx){qg=qz;tiled(LIMIT*.8 zp zb!qx)Frame::ec(LIMIT*.81 z6!qx)Peel::run(LIMIT*.26); zb!qx)Fray::find(LIMIT*.68 zp qg=qz;ed zt zb!qx)anneal(zr,LIMIT,qp); zb qx&&zr+.002<LIMIT){Trim::run zt qg=qI;ed zt lists(Q+n*85000.);I fr=.09; initSpan zt I now=zr,qq=now+(LIMIT-now)*fr;
#ifndef BASELINE
zb LIMIT-now>3.5){Plan q zF Basin::run(zg now+.18,qq-.12),q)){qg=q;et zt ed(zp}
#endif
anneal(zr,qq,J);chained(LIMIT zp}qv&res=qx?qI:qz; zD printf("%d%c",res zU," \n"[i==n]zp
