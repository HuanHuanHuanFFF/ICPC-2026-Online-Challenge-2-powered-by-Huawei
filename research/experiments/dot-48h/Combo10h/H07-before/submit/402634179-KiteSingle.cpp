#define NO_SPLICE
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
#define J continue
#define M false
#define R edgeScale
#define X const
#define Y count
#define Z namespace
#define qa inline
#define qb __builtin_ctzll
#define qc while
#define qd Ledger
#define qe vector
#define qf push_back
#define qg bool
#define qh value
#define qi cur
#define qj break
#define qk auto
#define ql pivot
#define qm void
#define qn next
#define qo reroute
#define qp struct
#define qq rest
#define qr constexpr
#define qs choices
#define qt true
#define qu else
#define qv end
#define qw cheap
#define qx bestVal
#define qy before
#define qz feasible
#define qA mandatory
#define qB states
#define qC start
#define qD highest
#define qE include
#define qF size
#define qG price
#define qH last
#define qI prev
#define qJ hash
#define qK progress
#define qL best
#define qM active
#define qN bits
#define qO cost
#define qP fixedPenalty
#define qQ release
#define qR sizeof
#define qS limit
#define qT backwards
#define qU slot
#define qV scanned
#define qW begin
#define qX weak
#define qY rescue
#define qZ second
#define za reset
#define zb trace
#define zc alternate
#define zd arcHistory
#define ze first
#define zf live
#define zg memcpy
#define zh stamp
#define zi unsigned
#define zj using
#define zk rank
#define zl accepted
#define zm clamp
#define zn ready
#define zo slack
#define zp desc
#define zq memset
#define zr parent
#define zs pick
#define zt retain
#define zu for(F
#define zv if(
#define zw [i]
#define zx <=n;++
#define zy V[x].
#define zz [x]
#define zA =0;
#define zB ;++
#define zC min(
#define zD [N],
#define zE [j]
#define zF [N]
#define zG )G M;
#define zH =max(
#define zI );}
#define zJ [y]
#define zK cpu()
#define zL qi.a[
#define zM i=1;i
#define zN ();
#define zO [k]
#define zP qi.a
#define zQ =1;
#define zR __builtin_ctz(
#define zS F x=
#define zT ;}}
#define zU ){F
#define zV zu i zA i
#define zW zu zM zx i)
#define zX zu j zA j<
#define zY ;zv
#define zZ zu j
#define z1 zB i)
#define z2 V zJ.
#define z3 zu t zQ t zx t){
#define z4 ;zu
#define z5 zu y:zy pre)
#define z6 zv!
#define z7 [t]
#define z8 ){zv
#define z9 zK>=qv zG
#define xa .has(
#define xb .a zw
#define xc +1]
#define xd zB j)
#define xe .set(
#define xf zw zE
#define xg -1]
#define xh =zC
#define xi V zw.
#define xj [u]
#define xk zu x zQ x zx x
#define xl [zP zw]
#define xm zz zJ
#define xn zQ j zx j)
#define xo qd::
#define xp Recourse::
#define xq fill(
#define xr oldW xl=W xl[zL i xc]
#define xs )zY
#line 16 "KiteSingle-live.cpp"
zj Z std;zj ll=long long;qr F N=508;I LIMIT=4.52; qa I zK{G clock()*(1./CLOCKS_PER_SEC zI Z Input{char buf[1<<16];zS 0,y zA qa F qn(z8 x>=y){x zA y=(F)fread(buf,1,qR buf,stdin xs!y)G 0;}G buf[x++];} ll read(qg f=M zU c=qn zN qc(c<=32&&c)c=qn zN ll a zA qc(c>='0'&&c<='9'){a=a*10+c-'0';c=qn(zI zv f zU k=1000;a*=k zY c=='.'){c=qn zN qc(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qn(zI}}G a zT uint64_t seed=14536031621304249141ULL;qa uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} qa F zs(F n){G F((uint64_t(rng())*n)>>32 zI qa I uni(){G(rng()+.5)*0x1p-32;} qp Edge{F g,e;};qa Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} qa Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}qp Node{F l,r,o,p;qe<F>pre,suc;}; F n,m;ll B,Cbase;I invB;Node V zF;F Q;Edge E zF zF;F top zD nt;bitset<N>anc zD zp zF;F dl zF; qp Plan{F a zF={};ll c zA F g=0,e zA qm assess(){c=Cbase;g=Q;e zA ll o zA zW{ zS a zw;c+=o*zy p;o+=zy o;Edge s=E[a[i xg]zz;g+=s.g;e+=s.e zT I qh()X{G(g==0&&n>1?-60.:log((I)max(g,1)))-c*invB-.000002*e zT qi,qL,qw; I qx=-1e60;qg qz=M;qm read(){zj Input::read;n=read zN ll L=read zN B=read zN invB=1./B; zW{Q+=read(1);Node&h=V zw;h.o=read zN h.p=read zN Cbase+=L*h.p+read()*h.o;} zW zZ xn E xf.g=read(1); zW zZ xn E xf.e=read(1);m=read zN zu zM<=m zB i zU u=read(),v=read zN V xj.suc.qf(v);V[v].pre.qf(u zI F cnt zF; zW{xi l=read zN xi r=read zN z6(cnt zw=(F)xi pre.qF()))top[nt++]=i;}zV<n z1{ zS top zw;zy l zH zy l,1+(F)anc zz.Y());
zu y:zy suc){z2 l zH z2 l,zy l+1);anc zJ|=anc zz;anc zJ zz=qt zY!--cnt zJ)top[nt++]=y zT zu i=n-1;i>=0;--i){zS top zw;zy r xh zy r,n-(F)zp zz.Y()); z5{z2 r xh z2 r,zy r-1);zp zJ|=zp zz;zp zJ zz=qt;}++dl[zy r]zT qm zt(){ zv qi.c<qw.c)qw=qi zY qi.c<=B){I v=qi.qh zN zv v>qx){qz=qt;qL=qi;qx=v zT} Z Density{qp Arc{F u,rev;ll flow;};qp Cut{qe<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qr F S=0,T=N;qm add(F x,F y,ll cap){ adj zz.qf({y,F(adj zJ.qF()),cap});adj zJ.qf({x,F(adj zz.qF())-1,0}zI qg bfs(){ zq(lev,0,qR lev);lev[0]zQ q[0]zA F h=0,t zQ qc(h<t){zS q[h++]; for(qk&a:adj zz)zv a.flow>0&&!lev[a.u])lev[a.u]=lev zz+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll cap){ zv x==T)G cap z4&k=pos zz;k<(F)adj zz.qF()zB k){Arc&a=adj zz zO zY a.flow>0&&lev[a.u]==lev zz+1){ ll z=push(a.u,zC cap,a.flow)xs z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z zT}lev zz zA G 0;}qm run(){ qc(bfs()){zq(pos,0,qR pos);qc(push(S,1LL<<60)>0){}}}};Cut net;F mark zD version;I pr zF; qm split(X qe<F>&s){ll O=0,P zA++version; zu x:s)O+=zy o,P+=zy p,mark zz=version,net.adj zz.clear zN zv s.qF()>1){ net.adj[0].clear zN net.adj zF.clear zN zu x:s){ll z=zy p*O-zy o*P; zv z>0)net.add(0,x,z);qu zv z<0)net.add(x,N,-z)z4 y:zy pre)zv mark zJ==version)net.add(x,y,1LL<<58 zI net.run zN qe<F>a,b z4 x:s)(net.lev zz?a:b).qf(x); z6 a.empty()&&!b.empty()){split(a);split(b);G zT I f=5.*P/(O+5.*P)z4 x:s)pr zz=f;} qm compute(){qe<F>all(n);iota(all.qW(),all.qv(),1);split(all zI}qg tile(F l,F r,I qv){
F k=r-l+1 zY k<2||k>20 zG F id zF={},pr[21]={},ok[21]={};F a[21]; zV<k z1{zS zL l+i];a zw=x;id zz=1<<i;}zV<k z1{ zS a zw z4 y:zy pre)pr zw|=id zJ;zX k xd zv l+j>=zy l&&l+j<=zy r)ok zE|=1<<i;} X F L=1<<k;qr ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static zi char from[1<<20]; xq f+1,f+L,inf);f[0]zA poff[0]zA zu s zA s<L-1 zB s)zv f[s]!=inf z8(s&8191)==0&&zK>qv zG F v=ok[__builtin_popcount(s)]&~s;qc(v zU j=zR v);v&=v-1 zY pr zE&~s)J; F t=s|(1<<j);Node&h=V[a zE];ll g=f[s]+ll(poff[s])*h.p zY g<f z7){f z7=g;poff z7=poff[s]+h.o;from z7=j zT} zv f[L xg==inf zG F z=L-1 z4 i=r;i>=l;--i zU j=from[z];z^=1<<j;zP zw=a zE;}G qt;} qm tiled(I qv zU rmax=0,l zQ zu zM<=n&&zK<qv z1{rmax zH rmax,V xl.r); zv rmax==i){tile(l,i,qv);l=i+1 zT qi.assess zN zt(zI Z Block{zj Bits=bitset<N>;zj U=uint64_t; qp Lot{U free[8]{},zf zA F qn zD qI zD high=0,cursor=0,zk zA qm open(){qn[0]zQ z3 qn z7=t+1;qI z7=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);zf|=U(1)<<q;}qI[n xc=n;}qm put(F x){ F q=x>>6;U qN=free[q]&(~U(0)<<(x&63)xs!qN){U mask=zf&(~U(0)<<(q+1)xs!mask){high=n+1;G;} q=qb(mask);qN=free[q];}F j=q*64+qb(qN);free[q]^=qN&-qN zY!free[q])zf^=U(1)<<q; high zH high,j xs j<=cursor){--zk zY j==cursor)cursor=qI zE;}qn[qI zE]=qn zE;qI[qn zE]=qI zE;} F qC(F d z8 d<=0)G 1;qc(zk<d)++zk,cursor=qn[cursor];qc(zk>d)--zk,cursor=qI[cursor]; G cursor+1 zT;Bits support(X F*jobs,F k z8 k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post;
zV<k z1{zS jobs zw zY pin zz||pre zz)G{};l zH l,zy l-i);r xh r,zy r-i xs l>r)G{}; pin xe x);pre|=anc zz;post|=zp zz;}pre&=~pin;post&=~pin zY(pre&post).any())G{};F head zF{},link zF{}; zW z6 pin zw z8 pre zw)l zH l,xi l+1 xs post zw)r xh r,xi r-k);F d=pre zw?1:xi r; link zw=head[d];head[d]=i;}zv l>r)G{};Lot p;p.open zN F m=0,delta zF{}z4 b zQ b zx b){ zZ=head[b];j;j=link zE){p.put(post zE?n+1:V zE.l)zB m;}F h=b-k+1 zY!m||p.high<h)J;
#line 77 "KiteSingle-live.cpp"
F lo=p.qC(h-m),hi xh b+1,p.high);assert(lo>=1&&lo<=hi)zB delta[lo];--delta[hi xc;}Bits ans;
zu t=1,v zA t<=r zB t){v+=delta z7 zY!v&&t>=l)ans xe t zI G ans zT Z Frame{qr F K=20; zj U=zi;F left zD right zD regret zF zD order zF[K],pred zF[K],qU zD drop zF; ll qB,arcs,cuts;F width;qg tighten(I qv){zW{z6(i&31)&&zK>qv zG qk support=Block::support(&i,1 xs support.none()zG F a=1,b=n;qc(!support[a])++a; qc(!support[b])--b;left zw=a;right zw=b;}xq dl,dl+n+1,0);zW{ xi l=left zw;xi r=right zw zB dl[right zw];}G qt;}ll tab[K][2][1024]; qa ll at(F s,F c,F j){G regret[order[s][c]][order[s]zE];}qg solve(I qv){width zA F id zF={},base zF={},used zA xq qU,qU+n+1,0);xq drop,drop+n+1,0);z3 xk)zv zy l==t zU h=zR~U(used)xs h==K){width=K+1;G M;} width zH width,h+1);id zz=h;used|=1<<h;zZ=t;j<=zy r xd order zE[h]=x;drop[zy r]|=1<<h;} qU z7=used;used^=drop z7;}zv zK>qv||!width zG ll lower=Cbase;zW zZ zQ j<i xd{ F u=xi o*V zE.p,v=V zE.o*xi p;F qL=(zp xf||xi r<=V zE.l)?u:(zp zE zw||V zE.r<=xi l)?v:zC u,v); lower+=qL;regret xf zH 0,u-qL);regret zE zw zH 0,v-qL zI zv lower>B zG X F qF=1<<width,qN=width/2,lo=1<<qN,hi=qF>>qN;F frequency[K xc={},total=0,done zA qe<F>key(qF);zX qF xd key zE=frequency[__builtin_popcount(j)]++;z3 done+=__builtin_popcount(drop z7);base z7=total;total+=frequency[t-done];}zv zK>qv zG qr ll inf=1LL<<61;qe<zi char>history(total); qe<ll>qO[]={qe<ll>(qF,inf),qe<ll>(qF,inf)};qe<F>zf[2]; qO[0][0]=lower;zf[0].qf(0);z3 zv zK>qv zG F a=(t-1)&1,b=1-a;zf[b].clear zN ll constant[K]z4 h zA h<width zB h)zv qU z7>>h&1){zS order z7[h],q zA
z5 zv z2 r>=t)q|=1<<id zJ;pred z7[h]=q;ll z zA zZ xn zv V zE.r>=t)z+=regret zz zE; constant[h]=z;zZ zQ j<lo xd tab[h][0]zE=tab[h][0][j&(j-1)]+at(t,h,zR j)); zZ zQ j<hi xd tab[h][1]zE=tab[h][1][j&(j-1)]+at(t,h,qN+zR j)zI zu s:zf[a]){ z6(++qB&8191)&&zK>qv zG ll qh=qO[a][s];qO[a][s]=inf; F qs=qU z7&~s,must=qs&drop z7 zY must z8 must&(must-1))J;qs=must;}qc(qs){ F h=zR qs);qs&=qs-1 zY pred z7[h]&~s)J;F qn=(s|(1<<h))&~drop z7 zB arcs; ll v=qh+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>qN]zY v>B){++cuts;J;}zv v>=qO[b][qn])J; zv qO[b][qn]==inf)zf[b].qf(qn);qO[b][qn]=v;history[base z7+key[qn]]=h zT zv zf[b].empty()zG}Plan q=qi;F s zA zu i=n;i;--i zU h=history[base zw+key[s]]; q xb=order zw[h];s=(s|drop zw)^(1<<h zI q.assess zN zv s||q.c!=qO[n&1][0]||q.c>B zG F zk zF={}; zW{zS q xb zY!x||x>n||zk zz||zy l>i||zy r<i zG z5 z6 zk zJ zG zk zz=i;}qi=q;zt zN G qt;}qm qY(I qv){ z6 tighten(qv))G;qi=qw;tiled(qv xs!qz)solve(qv zI}I priority zF; qm construct(I noise,qg iso=M zU cnt zD rem zF={};I pri zF;ll O zD P zF z4 i=n-1;i>=0;--i){ zS top zw;O zz=zy o;P zz=zy p;cnt zz=zy pre.qF zN qk&s=zy suc; zv s.qF()>1)sort(s.qW(),s.qv(),[&](F i,F j){G O zw*P zE<O zE*P zw;}); zu y:s)zv z2 pre.qF()==1&&O zz*P zJ>O zJ*P zz){O zz+=O zJ;P zz+=P zJ;} priority zz=pri zz=5.*P zz/(O zz+5.*P zz)+noise*(uni()-.5 xs iso)pri zz=Density::pr zz+noise*(uni()-.5);rem zz=dl zz;} zu t zQ t zx t zU qS=t,q zA qc(qS<n&&(q+=rem[qS])<qS-t+1)++qS;I key=-1.e80;F x zA
zZ xn z6 cnt zE&&V zE.l<=t&&V zE.r<=qS&&pri zE>key){x=j;key=pri zE;}
#line 118 "KiteSingle-live.cpp"
assert(x);zL t]=x;cnt zz=-1;--rem[zy r]z4 y:zy suc)--cnt zJ;}qi.assess zN zt(zI
F ix zD po zD pp zD leftEnd zD rightEnd zF;F sl zD sr zF;Edge lost zF;F tmp zF;qa F le(F x){ F v=leftEnd zz zY v)G v;v=zy l z4 y:zy pre)v zH v,ix zJ+1);G leftEnd zz=v;}qa F ri(F x){ F v=rightEnd zz zY v)G v;v=zy r z4 y:zy suc)v xh v,ix zJ-1);G rightEnd zz=v;} qa qm rebuild(F l,F r,qg za=M zU*a=zP z4 i=l;i<=r z1{ zS a zw;Node&h=V zz;ix zz=i;po zw=po[i xg+h.o;pp zw=pp[i xg+h.p;sl zw=i-h.l;sr zw=h.r-i;lost[i xg=E[a[i xg]zz; z6 za){zu u:h.pre)rightEnd xj zA zu u:h.suc)leftEnd xj zA}}lost[r]=E[a[r]][a[r xc];}qm za(){ zq(leftEnd,0,qR leftEnd);zq(rightEnd,0,qR rightEnd);rebuild(1,n,qt zI qa qg shift(F b,F c,F d){z6 d)G qt;F*z=d>0?sr:sl;F h=abs(d); zZ=b+1;j<=c xd zv z zE<h zG G qt;}qa qg fwd(F a,F b,F d){ zv b==a+1)G ri(zL b])>=d z4 i=b;i>a;--i z8 sr zw<d-b zG zZ:V xl.suc)zv ix zE>b&&ix zE<=d zG}G qt;}qa qg rev(F a,F c,F d){ zv c+1==d)G le(zL d])<=a+1 z4 i=c+1;i<=d z1{zv sl zw<c-a zG zZ:V xl.pre)zv ix zE>a&&ix zE<=c zG}G qt;}qp Move{F a,b,c,d;ll dc;Edge dx; qa qg ok()X{zv b==c z8 b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c zI G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zI qa qm eval(zU*p=zP zY b==c){ dx=E[p[a]][p[b xc]+E[p[b]][p[d xc]+E[p[d]][p[a xc]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zI qu{ dx=E[p[a]][p[c xc]+E[p[d]][p[b xc]+E[p[c]][p[a xc]+E[p[b]][p[d xc]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zI}qa qm apply(zU*p=zP;zS b-a,y=c-b,z=d-c; z6 y z8 x<=z){zg(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);zg(p+a+z+1,tmp,x*4 zI qu{zg(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);zg(p+a+1,tmp,z*4 zI}qu zv x==z){ zu zM<=x z1 swap(p[a+i],p[c+i]zI qu{ zg(tmp,p+a+1,x*4);zg(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4); zg(p+a+1,tmp+x,z*4);zg(p+c+z-x+1,tmp,x*4 zI qi.g+=dx.g;qi.e+=dx.e;qi.c+=dc zY y&&x==z){ F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v z4 k=b+1;k<=c zB k){po zO+=u;pp zO+=v;}rebuild(c+1,d); }qu rebuild(a+1,d zI};I R zQ F topK zD nbr zF zF;qm lists(I qG){I s=0,s2 zA F Y zA zW{qk h=[&](F j){G E xf.g-qG*.000002*E xf.e;};F t zA zZ xn zv i!=j&&!anc xf&&xi l+1<=V zE.r&&V zE.l<=xi r+1){ zv zp xf&&(zp zw&anc zE).any())J;nbr zw[t++]=j;s+=h(j);s2+=h(j)*h(j)zB Y;} sort(nbr zw,nbr zw+t,[&](F x,F y){G h(x)>h(y zI);topK zw=t;} zv Y)R zH 50.,sqrt(max(0.,s2/Y-(s/Y)*(s/Y)))zI qa F span(F h zU t=rng()&7; zv t<2)G h zY t<5)G zC h,12 xs t==5)G zC h,4);G 1+zs(h zI qa F length(){G 1+zR(rng()&0x3fff)|0x4000 zI qa qg suggest(Move&u,F kind){ F i=1+zs(n),x=zP zw zY kind<4){qg dir=rng()&1;F h=dir?ri(x)-i:i-le(x xs h<1 zG F j=1+zs(span(h)xs dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qu{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zv kind>=2&&j>1){ zv dir)u.c=u.d-1;qu u.b=u.a+1 zT qu zv kind<8 z8 i==n zG F j=i+1+zs(span(n-i));u.a=i-1;u.d=j; zv kind<6 z8 rng()&1)u.c=u.b xh i+length()-1,j-1);qu u.b=u.c zH i,j-length()zI qu{
F l=length(),r=(rng()&1)?l:length zN zv l+r>j-i+1 zG u.b=u.a+l;u.c=u.d-r zT qu{ F k=topK zz zY!k zG F v=nbr zz[zs(zC k,8+zs(48)))];F j=ix[v]zY i+1==j zG F t=length zN zv i+1<j z8 rng()&1){u.a=i;u.b=u.c=j-1;u.d xh n,j+t-1 zI qu{u.a zH 0,i-t);u.b=u.c=i;u.d=j-1 zT qu{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zC i-1,j+t-1):max(j,i-t zI}G qt;}ll tries=0,legal=0,applied zA I logt[65536];qm anneal(I qC,I stop,qg qO){z6(stop>qC))G; I initial=qO?2.5e8:R*.65;I terminal=qO?4e4:R*.038 z4 batch zA zB batch){ I f=(zK-qC)/(stop-qC xs!(f<1.))qj;I T=initial*pow(terminal/initial,f)z4 k zA k<4096 zB k){ Move v zB tries zY!suggest(v,zs(qO?8:12))||!v.ok())J zB legal;v.eval zN z6 qO&&qi.c+v.dc>B)J; I diff=qO?-I(v.dc):v.dx.g-max(qi.g,1000)*(.000002*v.dx.e+v.dc*invB); zv diff<0&&diff<T*logt[rng()&65535])J;v.apply()zB applied;zt zN zv qO&&qz)G zT} alignas(64)F W zF zD oldW zF;I qG;Z Mast{F lo zD hi zD k0 zD delta zF zF;ll y0 zF zF;qm load(){ zu x zQ x<=n;x++zU a=0,b zA ll z zA zu zM<=n;i++)zv i!=x zU c=xi o*zy p,d=zy o*xi p; zv anc zz zw||xi r<=zy l){++a;}qu z6 zp zz zw&&zy r>xi l){delta zz[b++]=c-d;z+=max(0,d-c zI} k0 zz=a;lo zz zH a,zy l-1);hi zz xh a+b,zy r-1);sort(delta zz,delta zz+b);y0 zz[a]=z; zu t zA t<b;t++)y0 zz[a+t xc=y0 zz[a+t]+delta zz z7 zT ll cone(F x,F y){ F a zH lo zz,lo zJ-1),b xh hi zz,hi zJ-1 xs a>b)G 1LL<<55;qc(a<b zU t=(a+b)/2; zv delta zz[t-k0 zz]+delta zJ[t+1-k0 zJ]<0)a=t+1;qu b=t;}
F d=zp xm||zy r<=z2 l?0:max(0,zy o*z2 p-z2 o*zy p);G max<ll>(d,y0 zz[a]+y0 zJ[a xc-d zI} F wk zF zF;qm initW(){qG zH qi.g,1);F u zF={},v zF={};static qg good zF zF; xk)zu t zA t<topK zz zB t)good zz[nbr zz z7]=qt; zu x zA x zx x)zu y zA y zx y)W xm=E xm.g-lround(.000002*qG*E xm.e);Mast::load zN zu x zQ x<=n;x++)zX topK zz;j++zU y=nbr zz zE; wk xm=lround(zC R*.47,Mast::cone(x,y)*(qG*invB*.22)));W xm-=wk xm;}zu it zA it<3 zB it){ xk zU a zD t zA zu y zQ y zx y)zv good xm)a[t++]=W xm-v zJ; zv t zU h xh 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u zz=a[h]zT zu y zQ y zx y zU a zD t zA xk)zv good xm)a[t++]=W xm-u zz; zv t zU h xh 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v zJ=a[h]zT}u[0]=-accumulate(v+1,v+n+1,0)/n; v[0]=-accumulate(u+1,u+n+1,0)/n z4 x zA x zx x)zu y zA y zx y)W xm-=u zz+v zJ-wk xm;} alignas(64)float noise[8192];qa I jitter(){uint32_t u=rng(),j=u&4095 zY j==4095)j=4096+((u>>12)&4095); G noise zE;}long long chains,steps,imps,qV;F spanCap[11]zD maxspan=760,swapprob=97,full zQ
#define Ck(a) oldW[p[a]]
qm initSpan(){zu h zA h<=10 zB h)xk)spanCap[h]zz=h==10?n:zC n,2+F(maxspan*(.22+h*.17)/x)zI F arcMode=1,arcGate=645,zd=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould zA qp Arm{F floor zD qn zD mid zD ok zF;}armF,armR;Z Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qp Hold{ F Y=0,x[3],y[3];F pos(F j=0)X{G j>=Y?-1:ix[x zE];} F debt(F j=0)X{G j>=Y?0:max(0,-W[x zE][y zE]zI I rebate()X{ qk v=[&](F i){G zm(debt(i)-minimum*R,0.,ceiling*R zI;G weight*v(0 zI qg apply(X Move&q,F&p zU*a=zP;F r[7],m=0,qI=-1;qk key=[&](F j){G oldW[a zE];}; zV<Y zB i zU z=ix[x zw]zY a[z xc==y zw){++held;r[m++]=z zY qI<0)qI=z;}qu++cut;} qg changed=qI>=0&&key(qI)+margin*R<zC 0,key(p)xs changed){++promoted;p=qI;} r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zY q.b!=q.c)r[m++]=q.a+q.d-q.c;Y zA zV<m z1{ F z=r zw,v=key(z xs z==p||v>=-minimum*R)J;F j=Y zY j==capacity&&oldW[x[j xg]<=v)J; zv j==capacity)--j;qu++Y;qc(j&&oldW[x[j xg]>v){x zE=x[j xg;y zE=y[j xg;--j;}x zE=a[z];y zE=a[z xc zB enqueued; }G changed zT;}Z qd{qr F S=1<<23;F now,quota[2]={51,51},balance[2]; I toll[2]={.30,.08};qa F code(F x){G(S/2-x)>>23;}qa F age(F i){G i!=now;} qa F lift(F&a,F&b,F&c,F&d,F m zU r=code(m),qU=age(r xs!balance[qU])G-1; zv m==a)a+=r*S;qu zv m==b)b+=r*S;qu zv m==c)c+=r*S;qu d+=r*S;G qU;}qp Entry{F*where,qy;}; qp Book{Entry a[512];F used zA qm mark(F&x,F d){a[used++]={&x,x};x+=d;}qm undo(F b=0){
qc(used>b){qk[p,v]=a[--used];*p=v zT qm post(F&x z8 x<-S/2 zU r=code(x),k=age(r); mark(x,r*S);mark(balance zO,-1 zI}};}qp Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qg qM; qm prepare(X Pend::Hold&wait,qg two,F k=0){ owed=wait.Y;zV<3 z1{f zw=wait.pos(i);g zw xh 250000,wait.debt(i)zI qM=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*R;cap=Pend::ceiling*R; extra=beta*max(g[0]+discount*zm(g[1]-low,0.,cap),discount*cap)+.01;} qa I add(F a,F b,F c,F d,F x,F y,F z,F t=0 zU qI[2]={},s zA zV<owed&&s<2 z1{ F h=f zw zY h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g zw;}F j xh x,y),k xh z,t),l zH j,k),m xh max(x,y),max(z,t)); F one=zm(-zC j,k),0,250000),two=zm(-zC l,m),0,250000);F p zH{two,zC qI[0],one),qI[1]}); G beta*(max(0,qI[0]-one)+discount*zm(p-low,0.,cap)zI F ql;I beta,temp,coeff; I qD,qZ;Move move,backup;F qn,zc;qa qm offer(I h,F a,F b,F c,F d,F nx){ zv h>qD){qZ=qD;backup=move;zc=qn;qD=h;move.a=a;move.b=b;move.c=c;move.d=d;qn=nx;}qu{ qZ=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;zc=nx zT template<qg reverse>qa qm tryIt(F a,F b,F d){++qV;F*p=zP; zS W[p[a]][p[b xc],y=W[p[b]][p[d xc],z=W[p[d]][p[a xc];F qX xh x,zC y,z)),paid=-1 zY qX<-xo S/2){ F zero zA paid=xo lift(x,y,z,zero,qX);qX xh x,zC y,z)xs paid<0||qX<-xo S/2)G;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]xs qi.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,zC 0,qX))-coeff*dc+temp*jitter zN
zv paid>=0)h-=xo toll[paid]*R zY qM&&h>qZ-extra)h+=add(a,b,b,d,x,y,z); zv h>qZ)offer(h,a,b,b,d,qX==x?a:qX==y?d:a+d-b zI template<qg reverse>qa qm doSwap(F i,F j){ ++qV;F*p=zP;zS W[p[i xg][p zE],y=W[p zE][p[i xc];F z=W[p[j xg][p zw],t=W[p zw][p[j xc]; F qX xh zC x,y),zC z,t)),paid=-1 zY qX<-xo S/2){paid=xo lift(x,y,z,t,qX); qX xh zC x,y),zC z,t)xs paid<0||qX<-xo S/2)G;} ll dc=ll(po zE-po zw)*(pp zw-pp[i xg)-ll(po zw-po[i xg)*(pp zE-pp zw) +ll(po zE-po[j xg)*(pp[j xg-pp zw)-ll(po[j xg-po zw)*(pp zE-pp[j xg xs qi.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,zC 0,qX))-coeff*dc+temp*jitter zN zv paid>=0)h-=xo toll[paid]*R zY qM&&h>qZ-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zv h>qZ)offer(h,i-1,i,j-1,j,qX==x?i-1:qX==y?i:qX==z?j-1:j zI template<F side>qa F flank(Arm&f,X F*qS,F tau){ X zS side>0?ql:n-ql,qH=n-x;F*p=zP;F room zD block zD stack zD in zF;F troom=n,flat=n,mid=n; zu t zQ t<=qH zB t zU i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=ql; F tail=side>0?W[p[b]][p[a xc]:W[p[a]][p[b xc];F head=side>0?W[p[a]][p[b xc]:W[p[b]][p[a xc]; f.ok z7=tail-(oldW[p[a]]/2)>=tau;in z7=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl zE:sr zE,right=side>0?sr zE:sl zE; room z7=troom xh troom,right);f.floor z7=flat xh flat,left);F z=left z4 y:(side>0?V[p zE].pre:V[p zE].suc)){ F s=(side>0?ix zJ:n+1-ix zJ)-x zY s>0)z xh z,s-1);qu zv side<0)mid xh mid,-s zI block z7=z; zv side<0)f.mid z7 xh mid,flat zI F top=0,take=qH+1,qn=qH+1,Y zA F follow zF z4 t=qH;t>=1;--t){
f.qn z7=qn zY f.ok z7)qn=t;follow z7=take zY in z7)take=t;}f.qn[0]=qn z4 t=qH-1;t>=1;--t){ zv block[t xc<t)stack[top++]=t+1;qc(top&&block[stack[top xg]>=t)--top; F qv xh t+zC room z7,qS z7),top?stack[top xg-1:qH);Y+=qv-t zY f.ok z7){ zv side>0)zu u=t+1;u<=qv zB u)tryIt<M>(ql,ql+t,ql+u); qu zu u=t+1;u<=qv zB u)tryIt<qt>(ql-u,ql-t,ql zI qu{ zv side>0)zu u=follow z7;u<=qv;u=follow xj)tryIt<M>(ql,ql+t,ql+u); qu zu u=follow z7;u<=qv;u=follow xj)tryIt<qt>(ql-u,ql-t,ql zI}G Y;} qa qm filtered(X F*qS zU tau=F(-R*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qy=qV;F Y=flank<1>(armF,qS,tau);Y+=flank<-1>(armR,qS,tau);F cap=n-ql; zu t zQ t<=ql zB t){cap xh cap,armR.mid z7);qc(cap&&armF.floor[cap]<t)--cap zY!cap)qj; F qv xh qS z7,cap);Y+=qv zY armR.ok z7){zu u zQ u<=qv zB u)tryIt<M>(ql-t,ql,ql+u zI qu zu u=armF.qn[0];u<=qv;u=armF.qn xj)tryIt<M>(ql-t,ql,ql+u zI zd=(zd*15+Y)/16;arcPairs+=qV-qy;arcWould+=Y;}qm scan(){qZ=qD=-1e100; X F*qS=spanCap[zs(1000)<full?10:zs(10)];X zS ql;F*p=zP zY zs(100)<swapprob){ zu i zH 1,x);i<=zC x+1,n)zB i zU l=le(p zw),r=ri(p zw);zZ=l;j<=r xd{ zv j<i-1 z8 ri(p zE)<i)J;doSwap<qt>(j,i zI zv j>i+1 z8 le(p zE)>i)J;doSwap<M>(i,j zI}}} zv arcMode==2||(arcMode&&zd>=arcGate&&zs(100)>=arcExact)){filtered(qS);G;}ll from=qV;F cap=n; zu b=x+1;b<n zB b){cap xh cap,sr[b]xs!cap)qj;F qv xh b+zC cap,qS[b-x]),n); zv le(p[b xc)>x+1)J;tryIt<M>(x,b,b+1)z4 d=b+2;d<=qv zB d z8 sl[d]<b-x)qj;qg bad=M;
zZ:V[p[d]].pre)zv ix zE>x&&ix zE<=b){bad=qt;qj;}zv bad)qj;tryIt<M>(x,b,d zI}cap=n; zu b=x-1;b>0;--b){cap xh cap,sl[b xc xs!cap)qj;F beg zH b-zC cap,qS[x-b]),0 xs ri(p[b])<x)J; tryIt<qt>(b-1,b,x)z4 a=b-2;a>=beg;--a z8 sr[a xc<x-b)qj;qg bad=M; zZ:V[p[a xc].suc)zv ix zE>b&&ix zE<=x){bad=qt;qj;}zv bad)qj;tryIt<qt>(a,b,x zI}cap=n; zu a=x-1;a>=0;--a){cap xh cap,sr[a xc);zZ:V[p[a xc].suc)zv ix zE>x)cap xh cap,ix zE-x-1 xs!cap)qj; F qv xh n,x+zC cap,qS[x-a]))z4 d=x+1;d<=qv zB d z8 sl[d]<x-a)qj;tryIt<M>(a,x,d zI} zd=(15*zd+F(qV-from))/16 zT;F widthChord=36,probChord=9,topChord=6; ll chordWins=0,chordReps=0,chordPairs zA F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qg cross(Repair&f,X Move*qY=nullptr){X zS D>0?f.ql:n-f.ql;F*p=zP; qk qU=[](F i){G D>0?i:n+1-i;};qk node=[&](F i){G p[qU(i)];}; qk qG=[&](F i,F j){G D>0?W[p zw][p[j xc]:W[p[n-j]][p[n-i xc];}; qk rm=[](F i){G D>0?sr zw:sl[n+1-i];};qk lm=[](F i){G D>0?sl zw:sr[n+1-i];}; qp Chord{F a,c,v,w;I key;};Chord list[10];F Y zA qk top=[&](F a,F c){z6 rm(a+1))G; zv D>0?le(p[c xc)>a+1:ri(p[n-c])<n-a)G;F v=qG(a,c),w=qG(c,a xs qY zU qX xh v,w); zv qX>=-xo S/2||xo code(qX)!=xo now||!xo balance[0])G; qX==v?v+=xo now*xo S:w+=xo now*xo S zY zC v,w)<-xo S/2)G; list[Y++]={a,c,v,w,0.};G;}zv zC v,w)<-xo S/2)G; I key=v+w-qG(a,a)-qG(c,c)-f.beta*zC 0,zC v,w))*.83+f.temp*jitter zN zv Y==topChord&&key<=list[Y xg.key)G;F idx=Y<topChord?Y++:Y-1;
qc(idx&&list[idx xg.key<key){list[idx]=list[idx xg;--idx;}list[idx]={a,c,v,w,key};}zY qY){++ropen; F h[]={qY->a,qY->a+qY->d-qY->b,qY->d};zX 3 xd zu k=j+1;k<3 zB k){ F a=D>0?h zE:n-h zO,c=D>0?h zO:n-h zE zY(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zI}qu zv x<n){ zu c=x+2;c<n zB c)top(x,c)z4 a zA a<x-1 zB a)top(a,x zI F ml zD mr zF;qg won=M z4 u zA u<Y zB u){ ++chordReps;qk[a,c,v,w,ignore]=list xj;F len=c-a,umax=a,hi=c z4 d=c+1;d<=zC n,c+widthChord)zB d){ zv lm(d)<len)qj;qg bad=M zY d>c+1)zu y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qU(ix zJ xs t>a&&t<=c){bad=qt;qj zT zv bad)qj;hi=d;}zv hi==c)J;ml[c]=mr[c]=n; zu i=c-1;i>a;--i){ml zw xh ml[i xc,lm(i+1));mr zw xh mr[i xc,rm(i+1)zI F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; zu b=a+1;b<=zC c-1,a+widthChord)zB b){lim xh lim,rm(b)xs!lim)qj; zu y:(D>0?V[node(b)].suc:V[node(b)].pre)zU t=qU(ix zJ xs t<=c)umax zH umax,t zI zv umax>b)J; F qv xh{hi,b+lim,b+len+mr[b]})z4 d zH c+1,b+len-ml[b]);d<=qv zB d z8 b==a+1&&d==c+1)J; ++chordPairs;rpairs+=qY!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py xs qi.c+dc>B)J;F m=qG(b,d),t=qG(d,b); F qX xh zC v,w),zC m,t)xs qX<-xo S/2)J; I z=v+w+m+t-qG(a,a)-qG(b,b)-qG(c,c)-qG(d,d)-f.coeff*dc-f.beta*max(-250000,zC qX,0))+f.temp*jitter zN zv qY){++rok;z-=xo toll[0]*R;} zv f.qM&&z>f.qD-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t xs z>f.qD){
f.backup=f.move;f.zc=f.qn;f.qZ=f.qD;f.qD=z;won=qt; zv D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}qu{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;} F where=qX==v?a:qX==w?a+d-b:qX==m?d:a+d-c;f.qn=D>0?where:n-where zT}}zv qY&&won)++rhits;G won;} Z Learn{I out zD in zD err zA ll samples=0,refreshed zA qp Note{F x,y,w;I qh;}; Note notes[128];F Y=0,every=2100,qH zA F prior zF zD blend zQ I rho=.039,seen=.1,debt=.25,ridge=.03; qm init(){zV zx i)zg(prior zw,W zw,qR W zw zI qm sample(F k,I qh){ zS zL k],y=zL k xc;notes[Y++]={x,y,prior xm,qh};}qm finish(qg truncated){ I future=notes[Y xg.qh z4 i=Y-1;i>=0;--i){qk[x,y,w,qh]=notes zw zY i+1<Y||!truncated){ I gap=(future-qh)*qG;I estimate=(-w+out zz+in zJ xs estimate>seen*R){ I e=zm(gap-estimate,-R,R)zB samples;err+=abs(e); out zz=zm((1.-rho*ridge)*out zz+rho*e,-debt*R,debt*R); in zJ=zm((1.-rho*ridge)*in zJ+rho*e,-debt*R,debt*R zI}future zH future,qh zI Y zA} qm sync(z8 steps-qH<every)G zB refreshed;qH=steps; F x zD y zF;zV zx i)x zw=F(out zw),y zw=F(in zw); zV zx i)zZ zA j zx j)W xf=prior xf-x zw-y zE; F*p=zP;zV zx i)oldW[p zw]=W[p zw][p[i xc]zT Z Flux{ qr F CAP=4096,ITEM=CAP*4,HASH=8192;zj U=uint64_t;qp Mask{U a[8]{}; qm set(F i){a[i>>6]|=U(1)<<(i&63 zI qm del(F i){a[i>>6]&=~(U(1)<<(i&63)zI qg has(F i)X{G(a[i>>6]>>(i&63))&1;}qg intersects(X Mask&b)X{ U v zA zX 8 xd v|=a zE&b.a zE;G v!=0 zT;qp Group{Mask qq,zn;U pre[16],qJ;F d,head,alt;
qg anchor;};qp Label{ll dc;I val;float zk;F qI,group,k,qn;};Group GA[CAP],GB[CAP]; Label pool[ITEM],zf[CAP];F links zF[CAP],qU[HASH],items,groups;Mask need zD qQ zD due zD cand zF; F succ zF zD cnt zF;U token zD op zD table[64][256]; I w zF zD arc zD mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qg rev; F rounds=7,sequence zA I mobility=0,freedom=89;I used=0.,late=.862; F beam=640,radius=120,qS=12,preserve zQ qa F rk(F x){G rev&&x?n+1-x:x;} ll trials=0,joined=0,scans=0,survive=0,completed=0,wins zA I tangent,gain;Plan zr; F atB zD rankB zD preB zD sucB zF;qg weighted=M;I share=.285,shift=0.,bval zF;qm zc(){shift=0.; z3 zS zr.a[rk(t)],k=rk(ix zz);atB z7=k;rankB zO=t;preB zO=atB[t xg;sucB[atB[t xg]=k;} sucB[atB[n]]zA zV zx i){I v zH mean,w zw[sucB zw]);bval zw=v;shift+=share*(v-arc zw zI} qa I credit(F k,X Mask&r){zS sucB zO;I a=k==n||r xa k+1)?arc zO:mean; I b=!x||r xa x)?bval zO:mean;G a+share*(b-a zI qa F diffB(X Group&z,F t,F k){ G z.alt+z.qq xa atB z7)-(rankB zO<=t zI qm prepare(zU*p=zP; Group&root=GA[0];root={};root.anchor=qt;root.head zA zf[0]={0,0.,0.f,0,0,0,-1};groups zQ I q=.000002*max(qi.g,1);coef zH qi.g,1)*invB;mean=0.;U x=1399123439;zV zx i){ qQ zw={};due zw={};need zw={};cand zw={};cnt zw zA F u=p[rk(i)]; op zw=rev?(U(V xj.o)<<32)+V xj.p:(U(V xj.p)<<32)+V xj.o;x^=x<<13;x^=x>>7;x^=x<<17;token zw=x;zZ zA j zx j){ F v=p[rk(j)];F r=rev?E[v]xj.e:E xj[v].e;w xf=(rev?W[v]xj:W xj[v])+lround(.000002*qG*r)-q*r;
zv w xf>=R*gate||j==i+1)cand zw xe j zI arc zw=w zw[i==n?0:i xc;mean+=arc zw;} mean=mean/(n+1)+impair*R;zc zN zu zM zx i zU u=p[rk(i)];X Node&h=V xj; due[rev?n+1-h.l:h.r]xe i);qQ[max(rev?n+1-h.r:h.l,i-radius)]xe i);X qk&pred=rev?h.suc:h.pre; zv pred.empty())root.zn xe i)z4 v:pred){ F j=rk(ix[v]xs!need zw xa j)){need zw xe j);succ zE[cnt zE++]=i zT root.qq xe i);root.qJ^=token zw;} zf[0].val=shift-credit(0,root.qq)z4 t=2;t zx t)zu q zA q<8 zB q)qQ z7.a[q]|=qQ[t xg.a[q]; U total zA zZ xn{z6(j&31))root.pre[j/32]=total;total+=op zE;} zZ zA j<=n/8 xd zu k zQ k<256 zB k zU i=j*8+zR k);table zE zO=table zE[k&(k-1)]+(i<=n?op zw:0 zI }qa U qy(X Group&g,F k zU i=k>>5,b=i*4;zi r=zi(g.qq.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre zw+table[b][r&255]+table[b xc[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Z Fare{ I share=.41,cap=1.25;float future zF zF;qm init(){zW{ zS zL rk(i)],r=rev?n+1-zy l:zy r;ll qL zA zu t=n;t>=i;--t z8 t<r&&!need[t xc xa i)){ qL+=ll(F(op zw))*F(op[t xc>>32)-ll(F(op zw>>32))*F(op[t xc);qL zH qL,0LL zI qu qL zA future z7 zw=float(share*zC cap*R,coef*qL)zI}}qa I subtotal(X Group&g,F t,F ze){ zv ze>t)G 0.;I q=0. z4 i=ze>>6;i<=(t>>6)z1{ U qN=g.qq xb zY i==t>>6)qN&=~U(0)>>(63-(t&63)); qc(qN){q+=future z7[64*i+qb(qN)];qN&=qN-1 zT G q zT qa float trim(){ zv items<=beam)G-1e30f; nth_element(pool,pool+beam,pool+items,[](X Label&a,X Label&b){G a.zk>b.zk;});items=beam;
G pool[beam].zk;}qg optimize(I qv){I old=qx;prepare zN Fare::init zN Group*qM=GA,*qn=GB; z3 zv z9 items zA float worst=-1e30f z4 g zA g<groups zB g){ z6(g&255)&&z9 Group&z=qM[g]zB scans;F f=0,qA zA zV<8 z1{ U qN=z.qq xb zY!f&&qN)f=i*64+qb(qN);U d=qN&due z7 xb zY d){ zv qA||(d&(d-1))){qA=-1;qj;}qA=i*64+qb(d zI}zv qA<0)J; zv t-f>radius z8 qA&&qA!=f)J;qA=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z.qq xa t);qk add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k xs zC nd,bd)>qS)G; U a=qy(z,k);ll diff=ll(F(op zO))*F(a>>32)-ll(F(a))*F(op zO>>32);I val=-1e100;F sel=-1; zu h=z.head;h>=0;h=zf[h].qn){++joined;I r=zf[h].val+w[zf[h].k]zO zY r>val)val=r,sel=h;} val-=coef*diff zY z.qq xa k-1))val+=(1.-share)*(mean-arc[k xg); F b=preB zO zY z.qq xa b))val+=share*(mean-bval[b]xs t==n)val+=w zO[0]-credit(k,z.qq); I env=weighted?nd+share*(bd-nd):I(zC nd,bd)); float priority=val+fare-(k<=t?Fare::future z7 zO:0.f)+R*env*(gamma+quad*env); zv preserve&&((k==t&&z.anchor)||(k==atB z7&&!z.alt)))priority=1e30f zY priority<worst)G; pool[items++]={zf[sel].dc+diff,val,priority,sel,g,k,nd}zY items==ITEM)worst=trim(zI zY qA){ zv z.zn xa qA)&&qQ z7 xa qA))add(qA zI qu{zV<8 z1{ U qN=z.zn xb&qQ z7 xb zY!qN)J zY gate>-9.){U can zA zu h=z.head;h>=0;h=zf[h].qn)can|=cand[zf[h].k]xb zY i==f/64)can|=U(1)<<(f&63);qN&=can;} qc(qN zU k=i*64+qb(qN);qN&=qN-1;add(k zI}}}z6 items zG trim zN survive+=items; zv t==n)qj;zq(qU,0,qR qU);groups zA zu h zA h<items zB h){qk u=pool[h];F k=u.k;
links z7[h]=(u.qI<<9)+k;X Group&z=qM[u.group];Mask r=z.qq;r.del(k); U qJ=z.qJ^token zO;F idx=qJ&(HASH-1);qc(qU[idx]){qk&old=qn[qU[idx]xg; zv old.qJ==qJ&&!memcmp(&old.qq,&r,qR r))qj;idx=(idx+1)&(HASH-1 zI z6 qU[idx]){ Group&y=qn[groups];qU[idx]=++groups;y=z;y.qJ=qJ;y.qq=r;y.alt=diffB(z,t,k); y.d=u.qn;y.head=-1;y.anchor=!y.d;y.zn.del(k);zV<cnt zO z1{ F v=succ zO zw zY!r.intersects(need[v]))y.zn xe v zI zu i=(k>>5)+1;i<=n/32 z1 y.pre zw-=op zO;} Group&y=qn[qU[idx]xg;u.qn=y.head;y.head=h;u.val-=credit(k,r);zf[h]=u;}swap(qM,qn zI ++completed;tangent=-1e90;F at=-1; zV<items z1 zv pool zw.val>tangent&&qi.c+pool zw.dc<=B)tangent=pool zw.val,at=i zY at<0 zG Plan trial=qi;trial.a[rk(n)]=zL rk(pool[at].k)]; zu i=n-1,h=pool[at].qI;i;--i zU z=links zw[h];trial.a[rk(i)]=zL rk(z&511)];h=z>>9;}trial.assess zN zv trial.qh()>qx+1e-14){++wins;qL=trial;qx=trial.qh zN gain+=100.*(exp(qx)-exp(old))/(Q+100000*(n-1)zI G qt;}qg recorded=M;qm capture(I qK){ z6 recorded&&qK>=.25){zr=qL;recorded=qt zT qm final(I qv){I qW=zK; zv qW+.004>=qv)G;qi=qL;za zN mobility=0. zY!recorded)zr=qi;zW{zS zP zw; mobility+=zC i-le(x),120)+zC ri(x)-i,120 zI mobility*=.5/n zY mobility>freedom)G; I stop=qW+(qv-qW)*(mobility>53?.55:.92);I factor=sqrt(480./n)*zm(sqrt((stop-qW)/.49),.25,1.1); F base=zm(F(beam*factor),64,1800),miss zA I pace=0.;zV<rounds z1{I a=zK,left=stop-a; zv left<.004||miss>=3)qj;rev=(i+sequence)&1;qi=qL;za zN weighted=i>=3;beam=base zY i>=2){
beam=zm(F(base*(.72+uni()*.93)),64,2048);radius=43+zs(137);gate=-.95-.55*uni zN gamma=-.038-.14*uni zN impair=-.095-.215*uni zN quad=-.004-.018*uni(zI zv pace>0 z8 left<pace*74)qj; beam xh beam,F(zC 3000.,left*.82/pace))zI I mark=qx zY!optimize(stop))qj;I speed=(zK-a)/beam; pace=pace?.4*pace+.6*speed:speed zY qx>mark+1e-14)miss zA qu++miss;}used+=zK-qW zT Z Site{ I qh zD avg;I bonus(F t){G zm(.83*qh z7,-.65*R,.65*R zI qm note(F t,I qn){I y zH 0.,qn)-max(0,-W[zL t]][zL t xc]); I a=zm(y,-2.*R,2.*R);avg+=.0017*(a-avg);qh z7+=.116*(a-avg-qh z7 zI}Z Recourse{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; qp Pending{Move original,other;F otherPivot,base,Y;I paid,alt;qg valid; qm reverse(xo Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zN m.apply zN zu i:{a,b,c,d})xr; --Learn::Y zT;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Z Cup{ qr F K=4;F owner zD seen zD zh,nxt zD target zF zD degree zF;F q,task[K]zD qF[K]; qg augment(F i){zu k zA k<degree zw zB k zU j=target zw zO zY seen zE==zh)J; z6 owner zE){owner zE=i;G qt zT zu k zA k<degree zw zB k zU j=target zw zO zY seen zE==zh)J; seen zE=zh zY augment(owner zE)){owner zE=i;G qt zT G M;}qg cover(qg){zW{ owner zw=nxt zw=degree zw zA zZ=i+1;j zx j){
zS zP zw,y=zP zE zY zp xm||zy r<=z2 l)target zw[degree zw++]=j zT zu i=n;i;--i){++zh;augment(i zI q zA zW zv owner zw)nxt[owner zw]=i;qu++q; zv q>K||q<2 zG q zA zW z6 owner zw){qF[q]zA zZ=i;j;j=nxt zE)task[q][++qF[q]]=zP zE zB q;}G qt zT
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
#include <memory>
#define F int
#define G return
#define I double
#define J continue
#define M false
#define R edgeScale
#define X const
#define Y count
#define Z namespace
#define qa inline
#define qb __builtin_ctzll
#define qc while
#define qd Ledger
#define qe vector
#define qf push_back
#define qg bool
#define qh value
#define qi cur
#define qj break
#define qk auto
#define ql pivot
#define qm void
#define qn next
#define qo reroute
#define qp struct
#define qq rest
#define qr constexpr
#define qs choices
#define qt true
#define qu else
#define qv end
#define qw cheap
#define qx bestVal
#define qy before
#define qz feasible
#define qA mandatory
#define qB states
#define qC start
#define qD highest
#define qE include
#define qF size
#define qG price
#define qH last
#define qI prev
#define qJ hash
#define qK progress
#define qL best
#define qM active
#define qN bits
#define qO cost
#define qP fixedPenalty
#define qQ release
#define qR sizeof
#define qS limit
#define qT backwards
#define qU slot
#define qV scanned
#define qW begin
#define qX weak
#define qY rescue
#define qZ second
#define za reset
#define zb trace
#define zc alternate
#define zd arcHistory
#define ze first
#define zf live
#define zg memcpy
#define zh stamp
#define zi unsigned
#define zj using
#define zk rank
#define zl accepted
#define zm clamp
#define zn ready
#define zo slack
#define zp desc
#define zq memset
#define zr parent
#define zs pick
#define zt retain
#define zu for(F
#define zv if(
#define zw [i]
#define zx <=n;++
#define zy V[x].
#define zz [x]
#define zA =0;
#define zB ;++
#define zC min(
#define zD [N],
#define zE [j]
#define zF [N]
#define zG )G M;
#define zH =max(
#define zI );}
#define zJ [y]
#define zK cpu()
#define zL qi.a[
#define zM i=1;i
#define zN ();
#define zO [k]
#define zP qi.a
#define zQ =1;
#define zR __builtin_ctz(
#define zS F x=
#define zT ;}}
#define zU ){F
#define zV zu i zA i
#define zW zu zM zx i)
#define zX zu j zA j<
#define zY ;zv
#define zZ zu j
#define z1 zB i)
#define z2 V zJ.
#define z3 zu t zQ t zx t){
#define z4 ;zu
#define z5 zu y:zy pre)
#define z6 zv!
#define z7 [t]
#define z8 ){zv
#define z9 zK>=qv zG
#define xa .has(
#define xb .a zw
#define xc +1]
#define xd zB j)
#define xe .set(
#define xf zw zE
#define xg -1]
#define xh =zC
#define xi V zw.
#define xj [u]
#define xk zu x zQ x zx x
#define xl [zP zw]
#define xm zz zJ
#define xn zQ j zx j)
#define xo qd::
#define xp Recourse::
#define xq fill(
#define xr oldW xl=W xl[zL i xc]
#define xs )zY
#line 418 "KiteSingle-live.cpp"
Z Loom{zj Byte=zi char;qr I neg=-1e90;qr F cap=80000000; F d[4],x[4]zD ch zD r zD O[4]zD P[4]zD lo[4]zD hi[4]zF; F dep[4][4]zD qC[4]zD finish[4]zD beg zD L zD H zF; F bot zF zD top zF zD zh zF zD rank0 zD left[4][4]zD right[4][4]zF;qp Arena{F r=0,m=0,c zA unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>zb;qm reserve(F a,F b,F t){ zv r<a)buf.za(),buf.za(new I[r=a]xs m<b)addr.za(),addr.za(new F[m=b]); zv c<t)zb.za(),zb.za(new Byte[c=t]zI}arena;I a zF zD b zF zD z zF zD w zF zD co; F why,qB,rows,used;qa I fee(F i,F k,F y){ G co*(ll(O zw[d zw]-O zw zO)*z2 p-ll(P zw[d zw]-P zw zO)*z2 o zI qm setup(F rad zU id[]={0,1,2,3}; zV<Cup::q z1 zX i xd zv Cup::qF[id zw]>Cup::qF[id zE])swap(id zw,id zE); zV<4 z1{d zw=i<Cup::q?Cup::qF[id zw]:0 z4 u zQ u<=d zw zB u){ F y=x zw xj=Cup::task[id zw]xj;ch zJ=i;r zJ=u;O zw xj=O zw[u xg+z2 o;P zw xj=P zw[u xg+z2 p zT zV<4 z1{zu u zQ u<=d zw zB u zU y=x zw xj;lo zw xj zH z2 l,lo zw[u xg+1); zX 4 xd dep xf xj=dep xf[u xg z4 p:z2 pre)dep zw[ch[p]]xj zH dep zw[ch[p]]xj,r[p]zI hi zw[d zw]=n z4 u=d zw;u;--u)hi zw[u xg xh V[x zw xj].r,hi zw xj)-1;}F m zA zW{ F y=zP zw;rank0 zJ=i zY ch zJ)beg[++m]=i;}beg[m xc=n+1;zZ zQ j<4 zB j zU k zA zu u zA u<=d zE zB u){ zv u>rad)lo zE xj zH lo zE xj,rank0[x zE[u-rad]]xs u+rad<d zE)hi zE xj xh hi zE xj,rank0[x zE[u+rad xc]-1); qc(k<d[0]&&dep[0]zE[k xc<=u)++k;qC zE xj=dep zE[0]xj;finish zE xj=k zT zu zM<4 z1 zZ zQ j<4 xd zv i!=j zU a=0,b zA zu u zA u<=d zw zB u){
qc(a<=d zE&&(hi zE[a]<lo zw xj||a<dep xf xj))++a;qc(b<d zE&&lo zE[b xc<=hi zw xj&&dep zE zw[b xc<=u)++b; left xf xj=a;right xf xj=b zT F l=0,h zA zV<=m z1{qc(h<d[0]&&lo[0][h xc-h-1<=i)++h; qc(l<d[0]&&hi[0][l]-l<i)++l;L zw zH l,beg[max(0,i-rad)]-i);H zw xh h,beg[zC m,i+rad)xc-1-i zI I g zH 1,qi.g);co=g*invB;qk qO=[&](F u,F v){G E xj[v].g-.000002*g*E xj[v].e;}; zu v zQ v zx v){I base=qO(x[ch[v]][r[v]xg,v)z4 u zA u zx u)w xj[v]=qO(u,v)-base;} zu u zA u zx u)zu k zA k<=d[0]zB k){a xj zO=w[x[0]zO]xj;b xj zO=w xj[x[0]zO];z xj zO=fee(0,k,u zI} zj D2[[gnu::vector_size(16)]]=I;zj I2[[gnu::vector_size(16)]]=long long; qa D2 load(X I*p){D2 v;zg(&v,p,16);G v;} qa I2 readTag(X ll*p){I2 v;zg(&v,p,16);G v;} qa qm store(qm*p,X qk&v){zg(p,&v,16 zI qa D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,Plan&out,I qv){qB=rows=used=why zA z6 Cup::cover(M)||Cup::q>4){why=2;G neg;} setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,zC cap,A*sz)); I*buf=arena.buf.get zN F*addr=arena.addr.get zN Byte*zb=arena.zb.get zN zq(zh,-1,qR zh); F v[4]={},step[]={0,0,C,1}z4&u=v[1];u<A zB u) zu v2=left[1][2]xj;v2<=right[1][2]xj zB v2){v[2]=v2; zu v3 zH left[1][3]xj,left[2][3][v2]),e xh right[1][3]xj,right[2][3][v2]);v3<=e zB v3){ z6(rows++&1023)&&zK>=qv){why zQ G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; zu zM<4 zB i zU j=v zw;l zH l,max(qC xf,lo xf-h));p xh p,zC finish xf,hi xf-h)zI zv l>p)J zY qB+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=qB-l;Byte*path=zb+qB;
qB+=p-l+1;ll tag zF;zq(tag+l,0,(p-l+1)*qR(ll));I*dst=buf+id*K; F qH[]={0,x[1]xj,x[2][v2],x[3][v3]}z4 zM<4 z1{I*row=dst+i*sz zY!v zw){ xq row+l,row+p+1,neg xs!h)row[0]zA J;}F j=v2-(i==2),k=v3-(i==3); zv zh zE zO!=u-(i==1)){xq row+l,row+p+1,neg);J;}F ll zH l,bot zE zO),rr xh p,top zE zO); zv ll>rr){xq row+l,row+p+1,neg);J;}xq row+l,row+ll,neg);xq row+rr+1,row+p+1,neg);F y=qH zw;I f zA zu c zQ c<i zB c)f+=fee(c,v[c],y);I d1=i==1?0:w[qH[1]]zJ,d2=i==2?0:w[qH[2]]zJ,d3=i==3?0:w[qH[3]]zJ; I*src=dst-step zw*K;F k0=ll;for(;k0<rr;k0+=2 zU k=k0; D2 e0=load(src+k)+load(a zJ+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z zJ+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))zI zu k=k0;k<=rr zB k){ I e0=src zO+a zJ zO,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0 zH e0,e1),p1 zH e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row zO zH p0,p1)+z zJ zO+f;tag zO|=t<<(i*2 zI} dst[l]=h?neg:0.;path[0]=tag[l]z4 k=l+1;k<=p zB k){ I e0=dst[k xg,e1=dst[sz+k xg+b[qH[1]]zO,e2=dst[2*sz+k xg+b[qH[2]]zO,e3=dst[3*sz+k xg+b[qH[3]]zO; I p0 zH e0,e1),p1 zH e2,e3);path[k-l]=tag zO|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst zO zH p0,p1 zI++used;zh[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p zT I qL=neg;F h=-1; zV<4 z1 zv buf[(i+1)*sz xg>qL)qL=buf[(i+1)*sz xg,h=i zY h<0){why=4;G neg;}
zV<4 z1 v zw=d zw;out=qi z4 t=n;t;--t zU where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 474 "KiteSingle-live.cpp"
F qI=(zb[where]>>(2*h))&3;assert(v[h]>0);out.a z7=x[h][v[h]--];h=qI;}out.assess zN
I g zH 1,qi.g),real=out.g-qi.g-co*(out.c-qi.c)-g*.000002*(out.e-qi.e);G real zT Z Loom{ F radius=8,passes,wins,all;I spent,saved;qg small(zU stack[4],c zA zW{ zS qL xb,j zA for(;j<c zB j zU z=stack zE zY zp[z]zz||V[z].r<=zy l)qj;}zv j==c z8 c==4 zG stack[c++]=x zT G qt;}qm run(I qv){I qC=zK zY qC+.01>=qv||!small())G;qi=qL; z6 Cup::cover(M))G;F qB zQ zV<Cup::q z1 qB*=Cup::qF zw+1; F rad=qB<(qv-qC)*25.e6?n:zC n,radius);F miss zA zV<20&&miss<2&&zK+.005<qv z1{Plan out; I gain=solve(rad,out,qv-.003 xs why)qj zB passes;all+=rad==n; zv gain>1.e-8&&out.c<=B&&out.qh()>qx+1.e-13){I old=qx;qi=out;zt()zB wins;miss zA saved+=100.*(exp(qx)-exp(old))/(Q+100000.*(n-1)zI qu{zv rad==n)qj;rad xh n,rad*2)zB miss zT spent=zK-qC zT qm chained(I qv z8 zK>=qv)G;qi=qL;za zN initW zN Learn::init zN zV<4096 z1{noise zw=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zI I qC=zK,blockT=heat*R;zV zx i)xr; F zl=0,attempt zA ll improves=0,turn=0,stuck=0,same=0,zh zA I now=qC;qc(qt){ zv(chains&15)==0||qV-zh>=250000){now=zK;zh=qV;}zv now>=qv)G; I qK=(now-qC)/(qv-qC);Flux::capture(qK xs Flux::rounds&&qK>=Flux::late){ Plan current=qi;I old=qx;Loom::run(qv);Flux::final(qv);qi=qx>old+1e-12?qL:current;za zN zV zx i)xr;Flux::rounds zA now=zK zY now>=qv)G; qK=(now-qC)/(qv-qC zI Repair r{};r.ql=zs(n+1);F tour=(ctrl&2)?zs(tourMax):3; zX tour zB j zU d=zs(n+1);qk w=[](F k){G W[zL k]][zL k xc];}zY w(d)<w(r.ql))r.ql=d;
}++chains;F lo=n,hi zA F depth=(ctrl&2)?dmin+zs(dband):4+zs(14);Move trail[64]; xo Book book;copy_n(xo quota,2,xo balance);qk forbid=[&](F e){ zS zL e],y=zL e xc;F*p=&W xm;book.mark(*p,-xo S*(1+xo now)zI; I T=(ctrl&1)?blockT:R*(heat*(1.-qK)+.006*qK);Plan keep,origin=qi; I orig=qi.qh(),record=qx;I kbest=-1e100;F changed zA xp Pending qo{}; Pend::Hold wait{},saved{};qg switched=M,armed=M,had=M,waiting=M,contains=M; qg visited=M,pickedBackup=M z4 k zA k<depth zB k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=R*gumb*(1.-roll*qK)*uni zN r.coeff=qi.g*invB;xo now=k;r.prepare(wait,k+2<depth,k);r.scan zN zv k&&rescueMode&&trail[k xg.b==trail[k xg.c&&xo balance[0]&&zs(100)<rescueProb){qk p=&trail[k xg; zv rescueMode>1){cross<1>(r,p);cross<-1>(r,p zI qu zv rng()&1)cross<1>(r,p);qu cross<-1>(r,p zI zv zs(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zY k)Site::note(r.ql,r.qD); zv qo.valid){zj Z Recourse zB offered;I continuation=qo.paid+max(0.,r.qD); qg back=continuation+margin*R<qo.alt+Site::bonus(qo.otherPivot xs mode==2)back=back&&k<=2; zv mode==3)back=back&&qK>.42 zY back){ ++rewound;qo.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qt; r.move=qo.other;r.qn=qo.otherPivot;r.qD=qo.alt;r.qZ=-1.e100 zB qo.Y;} qo.valid=M;}zv r.qD<-1e10)qj;I qy=qi.qh zN F oldSize=book.used;xo now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail zO=q;q.eval zN
forbid(q.a);forbid(q.b);forbid(q.d xs q.b!=q.c)forbid(q.c);lo xh lo,q.a);hi zH hi,q.d);q.apply()zB steps; qk update=[&](F i zU&w=W xl[zL i xc];book.post(w);oldW xl=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c xs q.b!=q.c)update(q.a+q.d-q.b);zt zN r.ql=r.qn; zv(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.ql);I val=qi.qh zN Learn::sample(r.ql,val); zv val>kbest){keep=qi;kbest=val;changed=k+1;pickedBackup=visited;contains=switched zY visited)++xp won;} zv xp mode&&qo.Y<xp maxBack&&r.qD-r.qZ<xp spread*R&&k+1<depth){ I paid=(val-qy)*qG zY paid<r.qZ-xp trigger*R){ qo.original=q;qo.other=r.backup;qo.base=oldSize;qo.paid=paid;qo.otherPivot=r.zc; qo.alt=r.qZ-xp faith*r.temp*3.;qo.valid=qt zT zv(steps&63)==0||qV-zh>=250000){now=zK;zh=qV zY now>=qv)qj;}zv ctrl&4){ I residual=(val-orig)*qG-zC 0,W[zL r.ql]][zL r.ql xc]); zv(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zN zv residual<-(cut*R+branchTax*T)&&!qo.valid)qj zT book.undo zN zv Learn::Y)Learn::finish(Learn::Y>=depth)zB attempt; zv changed&&kbest>orig+T/qG*logt[rng()&65535]){qi=keep zY kbest!=orig){++zl;turn+=changed;}qu++same; zv qx>record){++improves zY contains)++Pend::records zY pickedBackup)++xp descended zT qu{++stuck; qi=origin;}zv(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-qK,coolPow)+targetEnd; blockT=zm(blockT*exp(speed*(target-I(zl)/attempt)),.004*R,tmax*R);zl=attempt zA} zv(ctrl&8)&&qi.qh()<qx-24.*T/qG){qi=qL;lo zA hi=n;}zv hi>lo z8(hi-lo)*12>n)za zN
qu rebuild(lo+1,hi)z4 i=lo;i<=hi z1 xr;}Learn::sync(zI}Z Fray{ zj Z Flux;F task zD bound zD zo zD ze zF zD ht[CAP*8];ll must zD passes,qB,arcs,trims; Mask by zF;qp Pick{ll qh;U qJ;F zr,k;}qs[CAP*2];F cutoff(F t,X Mask&qq zU d=t-1; for(;;zU b=ze z7[d],unselected zA zV<8 z1 unselected+=__builtin_popcountll(qq xb&by[b]xb); F Y=t-1-(b-zo[b])+unselected zY Y==zo[b])G b zY Y<0||Y>=d)G 0;d=Y zT qg solve(I qv,F cap,qg qT,ll ceiling){++passes;Group*qM=GA,*qn=GB; Group&root=qM[0];root={};F zk zD l zD o zD p zD freq zF={};zW{task zw=i; o zw=qT?xi p:xi o;p zw=qT?xi o:xi p;}sort(task+1,task+n+1,[&](F x,F y){ F z=o zz*p zJ-o zJ*p zz;G z?z<0:x<y;});zV zx i){cnt zw zA need zw={};qQ zw={};by zw={};} U total=0,seed0=479811351;ll low=Cbase;op[0]zA zW{zS task zw;zk zz=i; bound zw=qT?n+1-zy l:zy r;l zw=qT?n+1-zy r:zy l; ++freq[bound zw];qQ[l zw]xe i);by[bound zw]xe i xs!(i&31))root.pre[i/32]=total; op zw=(U(p zz)<<32)+o zz;low+=ll(F(total))*p zz;total+=op zw;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zw=seed0;root.qq xe i);root.qJ^=token zw;}zW{zS task zw;must zw zA zZ zQ j<i zB j zU y=task zE zY bound zw<=l zE||(qT?anc xm:zp xm)) must zw+=o zz*p zJ-o zJ*p zz;}low+=must zw;X qk&qI=qT?zy suc:zy pre; zv qI.empty())root.zn xe i)z4 y:qI){ F j=zk zJ zY!need zw xa j)){need zw xe j);succ zE[cnt zE++]=i zT freq zw+=freq[i xg;zo zw=i-freq zw; zX 8 xd{qQ zw.a zE|=qQ[i xg.a zE;by zw.a zE|=by[i xg.a zE zT zv low>ceiling zG
zu t=n;t;--t)zu d zA d zx d)ze z7[d]=zo z7<=d?t:ze[t xc[d]; zZ zA j<=n/8 xd zu k zQ k<256 zB k zU i=j*8+zR k);table zE zO=table zE[k&(k-1)]+(i<=n?op zw:0 zI F Y=1,sz=8;qc(sz<8*cap)sz*=2;zf[0].dc=low;z3 zv z9 F num zA ll worst=ceiling;zq(ht,0,sz*qR(F));qk prune=[&](){++trims; nth_element(qs,qs+cap,qs+num,[](X Pick&a,X Pick&b){ G a.qh==b.qh?a.qJ<b.qJ:a.qh<b.qh;});worst=qs[cap].qh;num=cap;zq(ht,0,sz*qR(F)); zX num zB j zU u=qs zE.qJ&(sz-1);qc(ht xj)u=(u+1)&(sz-1);ht xj=j+1 zT z4 g zA g<Y zB g){ z6(g&63)&&z9 qk&z=qM[g];F b=cutoff(t,z.qq)zB qB;zV<8 z1{ U mask=z.zn xb&qQ z7 xb&by[b]xb;qc(mask zU k=i*64+qb(mask);mask&=mask-1 zB arcs; U a=qy(z,k);ll extra=ll(F(op zO))*F(a>>32)-ll(F(a))*F(op zO>>32)-must zO; ll v=zf[g].dc+extra zY v>worst)J;U qJ=z.qJ^token zO;F u=qJ&(sz-1);qc(ht xj){ qk&old=qs[ht xj xg zY old.qJ==qJ){Mask x=z.qq,y=qM[old.zr].qq;x.del(k);y.del(old.k); z6 memcmp(&x,&y,qR x))qj;}u=(u+1)&(sz-1 zI z6 ht xj){ht xj=++num;qs[num xg={v,qJ,g,k};} qu zv v<qs[ht xj xg.qh)qs[ht xj xg={v,qJ,g,k}zY num==cap*2)prune(zI}}z6 num zG zv num>cap)prune zN Y=num;zX num xd{qk u=qs zE;F k=u.k; links z7 zE=(u.zr<<9)|k;zf zE.dc=u.qh; qk&y=qn zE;y=qM[u.zr];y.qJ=u.qJ;y.qq.del(k);y.zn.del(k)z4 d zA d<cnt zO zB d){ F v=succ zO[d]zY!y.qq.intersects(need[v]))y.zn xe v zI zu d=(k>>5)+1;d<=n/32 zB d)y.pre[d]-=op zO;} swap(qM,qn zI Plan q=qi z4 i=n,h zA i;--i zU z=links zw[h];q.a[qT?n+1-i:i]=task[z&511];h=z>>9;} q.assess zN zv q.c!=zf[0].dc||q.c>ceiling zG qg seen zF={};zW{
zS q xb zY!x||x>n||seen zz||zy l>i||zy r<i zG z5 z6 seen zJ zG seen zz=qt;}qi=q;zt zN G qt;}qm find(I qv){zu cap:{128,1024,4096})zu r zA r<2 zB r){ zv qz||zK>=qv)G;solve(qv,cap,r,cap==128?qw.c:B zI}}Z Peel{zj Z Flux; qg pilot(X qe<F>&p,F*qy,F*after,I qv,Plan&res){qr F Q=11; F n0=p.qF(),q=0,l[Q]={},a[Q]zD o[Q]zF={},band zF={},qU zF={},need0 zF[Q]={};U weight[Q],prod zQ{ zj Z Cup z4 zM<=n0;i++){owner zw=nxt zw=degree zw zA zZ=i+1;j<=n0;j++)zv zp[qw.a[p[i xg]][qw.a[p[j xg]])target zw[degree zw++]=j;} zu i=n0;i;--i)++zh,augment(i)z4 zM<=n0;i++)zv owner zw)nxt[owner zw]=i; zu zM<=n0;i++)z6 owner zw z8 q==Q zG zZ=i;j;j=nxt zE zU y=qw.a[p[j xg]; o[q][l[q]xc=o[q][l[q]]+z2 o;a[q][l[q]++]=y;}q++zT F ze zF={},low zD high zF z4 k zA k<n0;k++){ zv k)band zO=band[k xg+(p zO!=p[k xg+1 xs k&&band zO!=band[k xg)ze[band zO]=k;qU[band zO]=k; zS qw.a[p zO];low zz zA high zz=n0-1;qc(low zz<n0&&!cand[low zz]xa x))low zz++; qc(high zz>=0&&!cand[high zz]xa x))high zz--;}zv q<2 zG F m=band[n0 xg,D=0,off[Q][Q]; zV<q;i++){weight zw=prod zY prod>(~U(0))/(l zw+1)zG prod*=l zw+1; zX i;j++)off xf=D,D+=(l zw+1)*(l zE+1); zu k:p)zu y zA y<l zw;y++)zv anc[qw.a zO][a zw zJ])need0[qw.a zO]zw=y+1;}X ll INF=1LL<<60; zv ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zG F base[Q],span zA zV<q;i++)base zw=span,span+=l zw+1;qe<ll>d((m+1)*D),f((m+1)*D),qO(m*span*q),mu(qO.qF()); ll tilt zF={};qk pos=[&](F b,F i,F s,F j){G((b*span+base zw+s)*q+j zI;
qk step=[&](F k,F i,F s,F j,F t zU y=a zw[s];qk&x=V zJ; qg fail=need0 zJ zE>t||max({s+t,low zJ,ze[band zO]})>zC{s+t+n0-l zw-l zE,high zJ,k}); G 4000000000LL*fail+ll(o zw[s]+qy zO+(q-1)*o zE z7)*x.p+ll(after zO)*x.o;}z4 b zA b<m;b++){ F v=qU[b];F gp=after[v]-after[v xc,go=qy[v xc-qy[v];zV<q;i++){ll x zA zu z zQ z<=l zw;z++){ qk&u=V[a zw[z xg];x+=ll(gp)*u.o-ll(go)*u.p;zX q;j++)zv i!=j)qO[pos(b,i,z,j)]=-x zT}F rounds=m?20:0; zu it zA it<=rounds;it++){xq d.qW(),d.qv(),INF);xq f.qW(),f.qv(),INF);xq mu.qW(),mu.qv(),INF); zu zM<q;i++)zX i;j++zU w=l zE+1,h=off xf;d[h+D*m+l zw*w+l zE]=f[h]zA zu b=m;b>=0;b--)zu s=l zw;s>=0;s--)zu t=l zE;t>=0;t--zU r=h+D*b+s*w+t,k=qU[b];ll&v=d[r]; zv b<m)v=d[r+D]+qO[pos(b,i,s,j)]+qO[pos(b,j,t,i)]zY s<l zw)v xh v,d[r+w]+step(k,i,s,j,t)); zv t<l zE)v xh v,d[r xc+step(k,j,t,i,s)zI zv it<rounds)zu b zA b<m;b++)zu s zA s<=l zw;s++)zu t zA t<=l zE;t++){ F r=h+D*b+s*w+t,k=qU[b],u=pos(b,i,s,j),v=pos(b,j,t,i xs s<l zw)f[r+w]xh f[r+w],f[r]+step(k,i,s,j,t)); zv t<l zE)f[r xc xh f[r xc,f[r]+step(k,j,t,i,s));ll z=f[r]+qO xj+qO[v];f[r+D]xh f[r+D],z);z+=d[r+D]-d[h]; mu xj xh mu xj,z);mu[v]xh mu[v],z zI zv z9}zu b=m-1;b>=0;b--zU lim=qU[b]+1; qe<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);zV<q;i++)zu s zA s<=l zw;s++){ zX q;j++)zv j!=i)u[base zw+s]-=qO[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]zA zu k zA k<q;k++)zu y zA y<=lim;y++zU a=k*W+y,z=(q-k)*W+y zY pref[a]!=INF)zu s zA s<=zC l zO,lim-y);s++)
pref[a+W+s]xh pref[a+W+s],pref[a]+u[base zO+s]xs suf[z]!=INF)zu s zA s<=zC l[q-1-k],lim-y);s++) suf[z-W+s]xh suf[z-W+s],suf[z]+u[base[q-1-k]+s]zI tilt[b]=tilt[b xc+pref[q*W+lim]zY it==rounds)J; zV<q;i++)zu s zA s<=l zw;s++){ll h=INF; zu v zA v+s<=lim;v++)zv pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF) h xh h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]xs h==INF)J;ll avg=h+u[base zw+s]-pref[q*W+lim]; zX q;j++)zv i!=j)avg+=mu[pos(b,i,s,j)];zX q;j++)zv i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu zO)/(m+1);qO zO+=z zY abs(qO zO)>(1LL<<45)zG}}}} qe<ll>().swap(f);qe<ll>().swap(d);qe<ll>cal((n0+1)*D)z4 zM<q;i++)zX i;j++){ F w=l zE+1,h=off xf z4 k=n0-1;k>=0;k--zU b=band zO,hole=qU[b]==k&&b<m; zu s=l zw;s>=0;s--)zu t=l zE;t>=0;t--zU r=h+D*k+s*w+t;qk get=[&](F x,F y){ G cal[D*(k+1)+h+x*w+y]+(hole?qO[pos(b,i,x,j)]+qO[pos(b,j,y,i)]:0LL zI;ll z=get(s,t); zv k==s+t+n0-l zw-l zE)z+=4000000000000LL; zv s<l zw&&cand zO xa a zw[s])&&need0[a zw[s]]zE<=t)z xh z,get(s+1,t)+step(k,i,s,j,t)); zv t<l zE&&cand zO xa a zE z7)&&need0[a zE z7]zw<=s)z xh z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z zT zv z9}qp Item{ll paid;U key;F qH,zr;};qe<Item>row={{0,0,0,-1}}; F ht xh n0+2,19);qe<F>index(1<<ht);qe<pair<ll,F>>heap={{0,0}};F num zA qc(!heap.empty()){ pop_heap(heap.qW(),heap.qv());qk[f,g]=heap.back zN heap.pop_back zN zv row[g].qH<0)J; row[g].qH=~row[g].qH zY!(++num&255)&&z9 Item qi=row[g];F x[Q],k=0,mass zA zV<q;i++)x zw=qi.key/weight zw%(l zw+1),k+=x zw,mass+=o zw[x zw]zY k==n0){res=qw;
qc(k)res.a[p[--k]]=~row[g].qH,g=row[g].zr;G qt;}zV<q;i++)zv x zw<l zw){ F y=a zw[x zw]zY!cand zO xa y))J;qg ok=qt;zX q;j++)zv x zE<need0 zJ zE)ok=M; z6 ok)J;U key=qi.key+weight zw;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qc(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1); ll fee=qi.paid+ll(mass+qy zO)*z2 p+ll(after zO)*z2 o zY!index[h]z8 row.qF()>=200000){G M;} index[h]=row.qF zN row.qf({1LL<<60,key,0,0}zI F id=index[h];qk&u=row[id]zY u.qH<0||u.paid<=fee)J; u={fee,key,y,g};F z0=k+1==n0?m:band[k xc,h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0]zB x zw; zu z zQ z<q;z++)zX z;j++)key0+=cal[h0+off[z]zE+x[z]*(l zE+1)+x zE];--x zw; zv heap.qF()>=450000 zG heap.emplace_back(-key0,id);push_heap(heap.qW(),heap.qv()zI}G M;} ll qB,arcs;F parts,done;qg leaf(X qe<F>&p,I qv zU m=p.qF zN zv m<=1)G qt; F zk zD qy zD after zD lo zD hi zF;Mask all;zW zk[qw xb]=i; zu i:p)all xe qw xb);U qJ=0,random=37499816439ULL;zX m xd{ zS qw.a[p zE],l=zy l,r=zy r;need zz={}; z5 zv all xa y))need zz xe y);qu l zH l,zk zJ+1); zu y:zy suc)z6 all xa y))r xh r,zk zJ-1); lo zz=l;hi zz=r z4 t zA t<m zB t)zv l<=p z7&&p z7<=r)cand z7 xe x); random^=random<<13;random^=random>>7;random^=random<<17;token zz=random;qJ^=random;}F o=0,w zA zW z6 all xa qw xb))w+=V[qw xb].p z4 i=1,t zA i zx i){zS qw xb; zv all xa x)){qy z7=o;after[t++]=w;}qu o+=zy o,w-=zy p;}Plan q zY pilot(p,qy,after,qv,q))goto publish;{ Mask dom zF={}z4 z:p zU y=qw.a[z]z4 h:p){zS qw.a[h]; zv y==x||hi zz>hi zJ||anc xm||anc zJ zz)J;qg ok=qt;
zu a:z2 suc)zv all xa a)&&!zp zz[a]&&lo[a]<=hi zz){ok=M;qj;}z6 ok)J; F a=z2 o-zy o,b=zy p-z2 p;ll d=ll(z2 o)*zy p-ll(zy o)*z2 p zY a<0||b<0 z8 d<=0||m>96)J; zu t zQ t<=n&&d>=0 zB t)zv t!=x&&t!=y zU bottom=all xa t)?lo z7:zk z7,top=all xa t)?hi z7:zk z7; zv top>max(lo zz,lo zJ)&&bottom<hi zz) d+=zC 0LL,ll(a)*V z7.p+ll(b)*V z7.o zI}zv d>0||(d==0&&x<y))dom zJ xe x zI zv z9} qp State{Mask qq;U h;F head;ll val;};qe<State>a,b;qe<zi>zb; static F tab[1<<17];F qC zF;a.assign(1,State{all,qJ,0,0});zb.clear zN zu t zA t<m zB t){ qC z7=zb.qF zN zv qC z7>12000000 zG zq(tab,0,qR tab);b.clear zN zX(F)a.qF()xd{z6(++qB&63)&&z9 qk&u=a zE;Mask zn; zu z zA z<8 zB z){U f=u.qq.a[z]&cand z7.a[z];qc(f zU y=z*64+qb(f);f&=f-1; z6 u.qq.intersects(need zJ))zn xe y zI}zu z zA z<8 zB z){U f=zn.a[z];qc(f){ F y=z*64+qb(f);f&=f-1 zY zn.intersects(dom zJ))J zB arcs; ll qh=u.val+ll(u.head+qy z7)*z2 p+ll(after z7)*z2 o;Mask qq=u.qq;qq.del(y);U h=u.h^token zJ; F id=h&131071;qc(tab[id]){qk&v=b[tab[id]xg zY h==v.h&&!memcmp(&v.qq,&qq,qR qq))qj; id=(id+1)&131071;}z6 tab[id]z8 b.qF()==65536 zG b.qf({qq,h,u.head+z2 o,1LL<<61}); tab[id]=b.qF zN zb.qf(0 zI F k=tab[id]-1 zY qh<b zO.val)b zO.val=qh,zb[qC z7+k]=(j<<9)|y zT} zv b.empty()zG a.swap(b zI q=qw; zu i=m-1,k zA i>=0;--i){zi h=zb[qC zw+k];q.a[p zw]=h&511;k=h>>9 zT publish: q.assess zN F seen zF={};zW{zS q xb zY x<1||x>n||seen zz||zy l>i||zy r<i zG z5 z6 seen zJ zG seen zz zQ}zv q.c<qw.c){qi=q;zt(zI G qt;}
qm run(I qv){qe<qe<F>>pending(1);zW pending[0].qf(i); qc(!pending.empty()&&zK<qv){qk p=move(pending.back());pending.pop_back zN F m=p.qF(),a=0,b=0,qL zA zV<m zB i zU lo=n,hi zA zZ=i;j<m xd{qk&v=V[qw.a[p zE]];lo xh lo,v.l);hi zH hi,v.r); zv i&&lo<=p[i xg)qj zY j+1<m&&hi>=p[j xc)J;F d xh j+1-i,m-j-1+i xs d>qL)qL=d,a=i,b=j+1 zT zv qL){ pending.emplace_back(p.qW()+a,p.qW()+b);p.erase(p.qW()+a,p.qW()+b);pending.qf(move(p)zI qu{ ++parts;zX m xd cand zE={};done+=leaf(p,qv zI}}}Z Trim{F dropped zA qg extra(F x,F y){ G zy r<z2 l||(zp zz&anc zJ).any(zI qm run(){xk){ dropped+=erase_if(zy suc,[&](F y){G extra(x,y zI);erase_if(zy pre,[&](F y){G extra(y,x zI zI}} Z Kite{ zj U=uint64_t;zj Bits=bitset<N>; qp Back{F qI,ct,tail[4];}; F K,expanded,abstained,zl,lvl,splice; I spent,fit; F rank0 zD job zD at0 zD at1 zD after0 zD after1 zD ddl zD zo zD ze zF zF; ll qP zF; U pack zD pay[64][256]; F port zD scaled zD seek zF[4]; qp BM{U b[8]={};qm set(F k){b[k>>6]|=1ull<<(k&63 zI qm del(F k){b[k>>6]&=~(1ull<<(k&63)zI qg has(F k)X{G b[k>>6]>>(k&63)&1;} qg need(X BM&r)X{zX 8 xd zv b zE&r.b zE)G qt;G M;} F cnt(X BM&r)X{F a zA zX 8 xd a+=__builtin_popcountll(b zE&r.b zE);G a;} qg operator==(X BM&x)X{zX 8 xd zv b zE!=x.b zE zG G qt;} }; qp Leaf{ BM qq; U qy[17],qJ; ll fee; F g,e,qH,cover,qI,Y,tail[4]; I score; }; BM Anc zD Deadline zD Release zF;U token zF; F gate(F t,X BM&r){ F d=t-1; for(;;){ zS ze z7[d]; z6 x)G 0; F s=t-1-(x-zo zz)+r.cnt(Deadline zz); zv s==zo zz)G x;
zv s<0||s>=d)G 0; d=s; } } U massBefore(X Leaf&v,F k){ F b=k>>5,h=b<<2,off=(k&31)>>3;U u=v.qy[b]; zX off zB j zU z=h+j;u+=pay[z][(v.qq.b[z>>3]>>((z&7)*8))&255];} F z=h+off,qN=(v.qq.b[z>>3]>>((z&7)*8))&255;G u+pay[z][qN&((1u<<(k&7))-1)]; } qg take(Leaf&v,F k,F t,F b,I gRef,I gamma,F mode){ z6 v.qq xa k)||b==0||!Release z7 xa k)||ddl zO>b||v.qq.need(Anc zO)zG zS job zO; qk y=massBefore(v,k); ll qh=v.fee+ll(zy o)*(F(y>>32))-ll(zy p)*(F(y))-qP zO; zv qh>B zG v.fee=qh; v.qq.del(k);v.qJ^=token zO; zu h=(k>>5)+1;h<=n/32 zB h)v.qy[h]-=pack zO; qk e=E[v.qH]zz;v.g+=e.g;v.e+=e.e;v.qH=x; v.cover-=port zO; v.tail[v.Y++]=x; I more=(mode&1)?.44*v.cover:v.cover; v.score=v.g-gamma*v.e-gRef*invB*v.fee+more; zv t==n)v.score=(v.g?log((I)v.g):-60.)-invB*v.fee-.000002*v.e; G qt; } qg legal(X Plan&p){ Bits got; z3 zS p.a z7; zv x<1||x>n||got zz||t<zy l||t>zy r||(anc zz&~got).any()zG got xe x); } G p.c<=B; } qg build(Plan&res,X Plan&a,X Plan&b,F W,F mode,I qv){ ++K;X I qC=zK;fit=-1e90;lvl zA zv n<3||W<1||W>36||qC+.009>=qv zG zW{job[i xg=i;after0[a xb]=i<n?a.a[i xc:0;after1[b xb]=i<n?b.a[i xc:0;at0[a xb]=at1[b xb]=i;} sort(job,job+n,[](F x,F y zU v=zy o*z2 p-z2 o*zy p;G v?v<0:x<y;}); zu k zA k<n zB k)rank0[job zO]=k; I gRef zH 1,a.g),gamma=gRef*.000002;U g0 zA ll low=Cbase;Leaf u{};u.g=Q;u.qI=-1; xq Anc,Anc+N,BM{});xq Deadline,Deadline+n+1,BM{});xq Release,Release+n+1,BM{}); xq zo,zo+n+1,0);U xor0=0xa888f53f283d9abeULL; zu k zA k<n zB k){ zv(k&15)==0&&z9 zS job zO,l=zy l,r=zy r;
ddl zO=r;--zo[r];Deadline[r]xe k);Release[l]xe k); z5 Anc zO xe rank0 zJ); z6(k&31))u.qy[k/32]=g0; pack zO=(U(zy p)<<32)|zy o;low+=ll(F(g0))*zy p; g0+=pack zO;u.qq xe k); xor0^=xor0<<13;xor0^=xor0>>7;xor0^=xor0<<17;token zO=xor0;u.qJ^=xor0; qP zO zA zX k zB j zU y=job zE zY zy r<=z2 l||zp xm)qP zO+=ll(zy o)*z2 p-ll(zy p)*z2 o;} low+=qP zO; F in=0,out=0,choice zA F zbest[4]={-1000000000,-1000000000,-1000000000,-1000000000};xq seek zz,seek zz+4,0); zZ xn zv j!=x&&!anc zz zE&&zy l<V zE.r){ qk z=E zz zE;F s=F(z.g-gamma*z.e xs s>out){out=s;choice=j;} zu h zA(mode&4)&&h<4 zB h)zv s>zbest[h]){ zu z=3;z>h;--z)zbest[z]=zbest[z xg,seek zz[z]=seek zz[z xg; zbest[h]=s;seek zz[h]=j;qj; } } zZ xn zv j!=x&&!zp zz zE&&V zE.l<zy r){ qk z=E zE zz;F s=F(z.g-gamma*z.e);in zH in,s); } port zO=(in+out)/2; scaled zz=choice;u.cover+=port zO; } zv low>B zG u.fee=low; zu l zQ l zx l){ zo[l]+=zo[l xg+1; zu d zA d<8 zB d){Deadline[l].b[d]|=Deadline[l xg.b[d];Release[l].b[d]|=Release[l xg.b[d];} } xq ze[n xc,ze[n xc+n+1,0); zZ=n;j>=1;--j)zu d zA d<n zB d)ze zE[d]=zo zE<=d?j:ze[j xc[d]; zu h zA h<64 zB h)zu v zQ v<256 zB v){ F z=h*8+zR v);pay[h][v]=pay[h][v&(v-1)]+(z<n?pack[z]:0); } zv z9 qe<Back>zb; qe<Leaf>qB zF;qB[0].qf(u); F done zA zu d zA d zx d){ zv zK>=qv||qB[d].empty()){++abstained;G M;} qk&stage=qB[d]; sort(stage.qW(),stage.qv(),[](X Leaf&x,X Leaf&y){ zv x.score!=y.score)G x.score>y.score; G x.qJ>y.qJ; }); qe<F>alt; zV<(F)stage.qF()&&alt.qF()<size_t(W)z1{
X qk&x=stage zw;qg skip=M; zZ:alt){ X qk&y=stage zE; zv x.qJ==y.qJ&&x.qH==y.qH&&x.qq==y.qq&&y.fee<=x.fee&&y.g>=x.g&&y.e<=x.e){skip=qt;qj;} } z6 skip)alt.qf(i); } lvl=d; zu i:alt){ zv z9 Leaf x=stage zw; zv d){ zb.qf({x.qI,x.Y,{x.tail[0],x.tail[1],x.tail[2],x.tail[3]}});x.qI=zb.qF()-1; } zv d==n){ Plan p;F j=n,f=x.qI; qc(f>=0){qk y=zb[f]z4 h=y.ct-1;h>=0;--h)p.a[j--]=y.tail[h];f=y.qI;} zv j zG p.assess()zB done; zv p.c!=x.fee||p.g!=x.g||p.e!=x.e||!legal(p)){++abstained;J;} zv p.qh()>fit){fit=p.qh zN res=p zB zl;} J; } X F t=d+1,cl=gate(t,x.qq); z6 cl)J; F ps[7]={-1,-1,-1,-1,-1,-1,-1};I val[7]; xq val,val+7,-1e90); F urgent=-1,oldA=-1,oldB=-1,cheaper=-1,bridge=-1,bridgeTo=-1;ll cmin=1LL<<62;I bmax=-1e90; F pA=after0[x.qH],pB=after1[x.qH]; z6 x.qH){pA=a.a z7;pB=b.a z7;} U rem; zu q zA q<8 zB q)zv rem=x.qq.b[q]&Release z7.b[q]&Deadline[cl].b[q]){ qc(rem zU id=q*64+qb(rem);rem&=rem-1; zv x.qq.need(Anc[id]))J; F k=job[id];qk e=E[x.qH]zO; zv urgent<0||ddl[id]<ddl[urgent])urgent=id; zv k==pA)oldA=id zY k==pB)oldB=id; qk ttl=massBefore(x,id); ll del=ll(V zO.o)*F(ttl>>32)-ll(V zO.p)*F(ttl)-qP[id]; zv del>B-x.fee)J; zv del<cmin){cmin=del;cheaper=id;} I v=e.g-gamma*e.e-gRef*invB*del-(mode&1?.22:.40)*port[id]; v+=(mode&1?-95.:-70.)*(zC abs(at0 zO-t),abs(at1 zO-t))); zv(mode&4)&&t<n){ BM rem2=x.qq;rem2.del(id); zu y:seek zO)zv y&&rem2 xa rank0 zJ)&&z2 l<=t+1&&t+1<=z2 r&&!rem2.need(Anc[rank0 zJ])){ qk ee=E zO zJ;I q=v+.68*(ee.g-gamma*ee.e-.46*port[rank0 zJ]);
zv q>bmax){bmax=q;bridge=id;bridgeTo=y;} qj; } } zu z zA z<7 zB z)zv v>val[z]){ zZ=6;j>z;--j)val zE=val[j xg,ps zE=ps[j xg;val[z]=v;ps[z]=id;qj; } } } F picks[12];copy_n(ps,7,picks);picks[7]=urgent;picks[8]=oldA;picks[9]=oldB;picks[10]=cheaper;picks[11]=bridge; zX 12 xd{ F k=picks zE zY k<0||find(picks,picks+j,k)!=picks+j)J; Leaf z=x;z.Y zA z6 take(z,k,t,cl,gRef,gamma,mode))J; ++expanded;qB z7.qf(z); z6(mode&2)||(j>=3&&k!=bridge)||t>=n)J; F sy=z.qH,sx=scaled[sy],a0=after0[sy],a1=after1[sy],cands[4]={a0,a1,sx,k==bridge?bridgeTo:0}; zu ip zA ip<4 zB ip){ z6 cands[ip]||find(cands,cands+ip,cands[ip])!=cands+ip)J; Leaf m=z;F y=cands[ip]; zu ii=t+1;ii<=zC n,t+2)zB ii){ z6 y||!take(m,rank0 zJ,ii,gate(ii,m.qq),gRef,gamma,mode))qj; ++expanded zB splice;qB[ii].qf(m); y=ip==0?after0 zJ:ip==1?after1 zJ:scaled zJ; } } } } qe<Leaf>().swap(stage); } spent+=zK-qC; G done&&fit>-1e80; } } F main(){read zN qw.c=1LL<<62;construct(0. xs n>1){zV<65536 z1 logt zw=log((i+.5)/65536.); zV<8&&(!qz||i<2)z1 construct(uni()*.25 xs!qz){Density::compute zN construct(0.,qt); z6 qz){qi=qw;tiled(LIMIT*.8 zI z6 qz)Frame::qY(LIMIT*.81 xs!qz)Peel::run(LIMIT*.26); z6 qz)Fray::find(LIMIT*.68 zI qi=qw;za zN z6 qz)anneal(zK,LIMIT,qt); zv qz&&zK+.002<LIMIT){Trim::run zN qi=qL;za zN lists(Q+n*85000.);I fr=.09;

initSpan zN I now=zK,mid=now+(LIMIT-now)*fr;
#ifndef NO_KITE
X I qv xh now+.106,mid-.041); zv n>=32&&now+.027<qv){ Plan v;X qk&cheap0=Kite::legal(qw)?qw:qL; F width=n<290?14:11;
#ifdef NO_SPLICE
qr F arm zQ
#else
qr F arm=7;
#endif
zv Kite::build(v,qL,cheap0,width,arm,qv)){ qi=v;zt zN za zN } }
#endif
anneal(zK,mid,M);chained(LIMIT zI}qk&res=qz?qL:qw;
#ifdef TRACE_KITE
fprintf(stderr,"KITE build %d expanded %d splice %d final %d legal %d paid %.7f\n",Kite::K,Kite::expanded,Kite::splice,Kite::lvl,Kite::zl,Kite::spent);
#endif

zW printf("%d%c",res xb," \n"[i==n]zI
