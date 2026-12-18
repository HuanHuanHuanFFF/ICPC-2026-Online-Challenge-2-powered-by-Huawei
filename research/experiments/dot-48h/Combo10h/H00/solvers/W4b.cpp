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
#define M edgeScale
#define R false
#define X const
#define Y namespace
#define Z inline
#define qa count
#define qb while
#define qc cur
#define qd Ledger
#define qe void
#define qf __builtin_ctzll
#define qg bool
#define qh vector
#define qi bestVal
#define qj break
#define qk pivot
#define ql value
#define qm auto
#define qn constexpr
#define qo end
#define qp before
#define qq scanned
#define qr changed
#define qs unsigned
#define qt Plan
#define za for(F
#define zb if(
#define zc [i]
#define zd ;i<=n;++i)
#define ze <=n;++
#define zf V[x].
#define zg ;++i)
#define zh [x]
#define zi min(
#define zj =0;
#define zk ;++
#define zl [N],
#define zm [N]
#define zn [j]
#define zo )G R;
#define zp cpu()
#define zq max(
#define zr qc.a[
#define zs );}
#define zt [y]
#define zu .push_back(
#define zv ();
#define zw qc.a
#define zx reroute.
#define zy F x=
#define zz =1;
#define zA true;
#define zB .size()
#define zC ;}}
#define zD za i zj i<
#define zE za i
#define zF za j zj j
#define zG ;zb
#define zH za y:zf pre)
#define zI za j
#define zJ za t zz t ze t){
#define zK V zt.
#define zL zk j)
#define zM __builtin_ctz(
#define zN =1 zd
#define zO cheap.
#define zP [k]
#define zQ [t]
#define zR .a zc
#define zS ){zb
#define zT +1]
#define zU za x zz x ze x
#define zV .begin()
#define zW qc=best;reset zv
#define zX [zw zc]
#define zY zc zn
#define zZ [&](F
#define z1 =zi
#define z2 -1]
#define z3 zm={}
#define z4 .000002*
#define z5 .rest
#define z6 .has(
#define z7 ){F
#define z8 V zc.
#define z9 [u]
#define xa =0,
#define xb zh zt
#define xc pick(
#define xd ++]=
#define xe .set(
#define xf zp>=qo zo
#define xg qd::
#define xh Recourse::
#define xi )qj;
#define xj memcpy(
#define xk ,sizeof
#define xl +1,
#define xm move.
#define xn live[
#define xo zE zN
#define xq oldW zX=W zX[zr i zT]
#define xr zE zz i
#define xs zI zz j
#define xt zE=0 zd
#define xu )zG
#line 15 "W4b.cpp"
using Y std;using ll=long long;qn F N=508;I LIMIT=4.52; Z I zp{G clock()*(1./CLOCKS_PER_SEC zs Y Input{char buf[1<<16];zy 0,y zj Z F next(zS x>=y){x zj y=(F)fread(buf,1 xk buf,stdin xu!y)G 0;}G buf[x++];} ll read(qg f=R z7 c=next zv qb(c<=32&&c)c=next zv ll a zj qb(c>='0'&&c<='9'){a=a*10+c-'0';c=next(zs zb f z7 k=1000;a*=k zG c=='.'){c=next zv qb(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next(zs}}G a zC uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} Z F xc F n){G F((uint64_t(rng())*n)>>32 zs Z I uni(){G(rng()+.5)*0x1p-32;} struct Edge{F g,e;};Z Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} Z Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}struct Node{F l,r,o,p;qh<F>pre,suc;}; F n,m;ll B,Cbase;I invB;Node V zm;F Q;Edge E zm zm;F top zl nt;bitset<N>anc zl desc zm;F dl zm; struct qt{F a z3;ll c zj F g xa e zj qe assess(){c=Cbase;g=Q;e zj ll o zj xo{ zy a zc;c+=o*zf p;o+=zf o;Edge s=E[a[i z2]zh;g+=s.g;e+=s.e zC I ql()X{G(g==0&&n>1?-60.:log((I)zq g,1)))-c*invB-z4 e zC qc,best,cheap; I qi=-1e60;qg feasible=R;qe read(){using Input::read;n=read zv ll L=read zv B=read zv invB=1./B; xo{Q+=read(1);Node&h=V zc;h.o=read zv h.p=read zv Cbase+=L*h.p+read()*h.o;} xo xs ze j)E zY.g=read(1); xo xs ze j)E zY.e=read(1);m=read zv xr<=m zg{F u=read(),v=read zv V z9.suc zu v);V[v].pre zu u zs F cnt zm; xo{z8 l=read zv z8 r=read zv zb!(cnt zc=(F)z8 pre zB))top[nt xd i;}zD n zg{ zy top zc;zf l=zq zf l,1+(F)anc zh.qa());
za y:zf suc){zK l=zq zK l,zf l+1);anc zt|=anc zh;anc zt zh=zA zb!--cnt zt)top[nt xd y zC zE=n-1;i>=0;--i){zy top zc;zf r z1 zf r,n-(F)desc zh.qa()); zH{zK r z1 zK r,zf r-1);desc zt|=desc zh;desc zt zh=zA}++dl[zf r]zC qe retain(){ zb qc.c<zO c)cheap=qc zG qc.c<=B){I v=qc.ql zv zb v>qi){feasible=zA best=qc;qi=v zC} Y Density{struct Arc{F u,rev;ll flow;};struct Cut{qh<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qn F S xa T=N;qe add(F x,F y,ll cap){ adj zh zu{y,F(adj zt zB),cap});adj zt zu{x,F(adj zh zB)-1,0}zs qg bfs(){ memset(lev,0 xk lev);lev[0]zz q[0]zj F h xa t zz qb(h<t){zy q[h++]; for(qm&a:adj zh)zb a.flow>0&&!lev[a.u])lev[a.u]=lev zh xl q[t xd a.u;}G lev[T];}ll push(F x,ll cap){ zb x==T)G cap;za&k=pos zh;k<(F)adj zh zB zk k){Arc&a=adj zh zP zG a.flow>0&&lev[a.u]==lev zh+1){ ll z=push(a.u,zi cap,a.flow)xu z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z zC}lev zh zj G 0;}qe run(){ qb(bfs()){memset(pos,0 xk pos);qb(push(S,1LL<<60)>0){}}}};Cut net;F mark zl version;I pr zm; qe split(X qh<F>&s){ll O xa P zj++version; za x:s)O+=zf o,P+=zf p,mark zh=version,net.adj zh.clear zv zb s zB>1){ net.adj[0].clear zv net.adj zm.clear zv za x:s){ll z=zf p*O-zf o*P; zb z>0)net.add(0,x,z);else zb z<0)net.add(x,N,-z);zH zb mark zt==version)net.add(x,y,1LL<<58 zs net.run zv qh<F>a,b;za x:s)(net.lev zh?a:b)zu x); zb!a.empty()&&!b.empty()){split(a);split(b);G zC I f=5.*P/(O+5.*P);za x:s)pr zh=f;}
qe compute(){qh<F>all(n);iota(all zV,all.qo(),1);split(all zs}qg tile(F l,F r,I qo){ F k=r-l+1 zG k<2||k>20 zo F id z3,pr[21]={},ok[21]={};F a[21]; zD k zg{zy zr l+i];a zc=x;id zh=1<<i;}zD k zg{ zy a zc;zH pr zc|=id zt;zF<k zL zb l+j>=zf l&&l+j<=zf r)ok zn|=1<<i;} X F L=1<<k;qn ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static qs char from[1<<20]; fill(f xl f+L,inf);f[0]zj poff[0]zj za s zj s<L-1 zk s)zb f[s]!=inf zS(s&8191)==0&&zp>qo zo F v=ok[__builtin_popcount(s)]&~s;qb(v z7 j=zM v);v&=v-1 zG pr zn&~s)J; F t=s|(1<<j);Node&h=V[a zn];ll g=f[s]+ll(poff[s])*h.p zG g<f zQ){f zQ=g;poff zQ=poff[s]+h.o;from zQ=j zC} zb f[L z2==inf zo F z=L-1;zE=r;i>=l;--i z7 j=from[z];z^=1<<j;zw zc=a zn;}G zA} qe tiled(I qo z7 rmax xa l zz xr<=n&&zp<qo zg{rmax=zq rmax,V zX.r); zb rmax==i){tile(l,i,qo);l=i+1 zC qc.assess zv retain(zs Y Block{using Bits=bitset<N>;using U=uint64_t; struct Lot{U free[8]{},live zj F next zl prev zl high xa cursor xa rank zj qe open(){next[0]zz zJ next zQ=t+1;prev zQ=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n zT=n;}qe put(F x){ F q=x>>6;U bits=free[q]&(~U(0)<<(x&63)xu!bits){U mask=live&(~U(0)<<(q+1)xu!mask){high=n+1;G;} q=qf(mask);bits=free[q];}F j=q*64+qf(bits);free[q]^=bits&-bits zG!free[q])live^=U(1)<<q; high=zq high,j xu j<=cursor){--rank zG j==cursor)cursor=prev zn;}next[prev zn]=next zn;prev[next zn]=prev zn;} F start(F d zS d<=0)G 1;qb(rank<d)++rank,cursor=next[cursor];qb(rank>d)--rank,cursor=prev[cursor];
G cursor+1 zC;Bits support(X F*jobs,F k zS k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post; zD k zg{zy jobs zc zG pin zh||pre zh)G{};l=zq l,zf l-i);r z1 r,zf r-i xu l>r)G{}; pin xe x);pre|=anc zh;post|=desc zh;}pre&=~pin;post&=~pin zG(pre&post).any())G{};F head zm{},link zm{}; xo zb!pin zc zS pre zc)l=zq l,z8 l+1 xu post zc)r z1 r,z8 r-k);F d=pre zc?1:z8 r; link zc=head[d];head[d]=i;}zb l>r)G{};Lot p;p.open zv F m xa delta zm{};za b zz b ze b){ zI=head[b];j;j=link zn){p.put(post zn?n+1:V zn.l)zk m;}F h=b-k+1 zG!m||p.high<h)J;
#line 76 "W4b.cpp"
F lo=p.start(h-m),hi z1 b xl p.high);assert(lo>=1&&lo<=hi)zk delta[lo];--delta[hi zT;}Bits ans;
za t=1,v zj t<=r zk t){v+=delta zQ zG!v&&t>=l)ans xe t zs G ans zC Y Frame{qn F K=20; using U=qs;F left zl right zl regret zm zl order zm[K],pred zm[K],slot zl drop zm; ll states,arcs,cuts;F width;qg tighten(I qo){xo{zb!(i&31)&&zp>qo zo qm support=Block::support(&i,1 xu support.none()zo F a=1,b=n;qb(!support[a])++a; qb(!support[b])--b;left zc=a;right zc=b;}fill(dl,dl+n xl 0);xo{ z8 l=left zc;z8 r=right zc zk dl[right zc];}G zA}ll tab[K][2][1024]; Z ll at(F s,F c,F j){G regret[order[s][c]][order[s]zn];}qg solve(I qo){width zj F id z3,base z3,used zj fill(slot,slot+n xl 0);fill(drop,drop+n xl 0);zJ zU)zb zf l==t z7 h=zM~U(used)xu h==K){width=K+1;G R;} width=zq width,h+1);id zh=h;used|=1<<h;zI=t;j<=zf r zL order zn[h]=x;drop[zf r]|=1<<h;} slot zQ=used;used^=drop zQ;}zb zp>qo||!width zo ll lower=Cbase;xo xs<i zL{ F u=z8 o*V zn.p,v=V zn.o*z8 p;F best=(desc zY||z8 r<=V zn.l)?u:(desc zn zc||V zn.r<=z8 l)?v:zi u,v); lower+=best;regret zY=zq 0,u-best);regret zn zc=zq 0,v-best zs zb lower>B zo X F size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;F frequency[K zT={},total xa done zj qh<F>key(size);zF<size zL key zn=frequency[__builtin_popcount(j)]++;zJ done+=__builtin_popcount(drop zQ);base zQ=total;total+=frequency[t-done];}zb zp>qo zo qn ll inf=1LL<<61;qh<qs char>history(total); qh<ll>cost[]={qh<ll>(size,inf),qh<ll>(size,inf)};qh<F>xn 2]; cost[0][0]=lower;xn 0]zu 0);zJ zb zp>qo zo
F a=(t-1)&1,b=1-a;xn b].clear zv ll constant[K];za h zj h<width zk h)zb slot zQ>>h&1){zy order zQ[h],q zj zH zb zK r>=t)q|=1<<id zt;pred zQ[h]=q;ll z zj xs ze j)zb V zn.r>=t)z+=regret zh zn; constant[h]=z;xs<lo zL tab[h][0]zn=tab[h][0][j&(j-1)]+at(t,h,zM j)); xs<hi zL tab[h][1]zn=tab[h][1][j&(j-1)]+at(t,h,bits+zM j)zs za s:xn a]){ zb!(++states&8191)&&zp>qo zo ll ql=cost[a][s];cost[a][s]=inf; F choices=slot zQ&~s,must=choices&drop zQ zG must zS must&(must-1))J;choices=must;}qb(choices){ F h=zM choices);choices&=choices-1 zG pred zQ[h]&~s)J;F next=(s|(1<<h))&~drop zQ zk arcs; ll v=ql+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits]zG v>B){++cuts;J;}zb v>=cost[b][next])J; zb cost[b][next]==inf)xn b]zu next);cost[b][next]=v;history[base zQ+key[next]]=h zC zb xn b].empty()zo}qt q=qc;F s zj zE=n;i;--i z7 h=history[base zc+key[s]]; q zR=order zc[h];s=(s|drop zc)^(1<<h zs q.assess zv zb s||q.c!=cost[n&1][0]||q.c>B zo F rank z3; xo{zy q zR zG!x||x>n||rank zh||zf l>i||zf r<i zo zH zb!rank zt zo rank zh=i;}qc=q;retain zv G zA}qe rescue(I qo){ zb!tighten(qo))G;qc=cheap;tiled(qo xu!feasible)solve(qo zs}I priority zm; qe construct(I noise,qg iso=R z7 cnt zl rem z3;I pri zm;ll O zl P zm;zE=n-1;i>=0;--i){ zy top zc;O zh=zf o;P zh=zf p;cnt zh=zf pre.size zv qm&s=zf suc; zb s zB>1)sort(s zV,s.qo(),zZ i,F j){G O zc*P zn<O zn*P zc;}); za y:s)zb zK pre zB==1&&O zh*P zt>O zt*P zh){O zh+=O zt;P zh+=P zt;}
priority zh=pri zh=5.*P zh/(O zh+5.*P zh)+noise*(uni()-.5 xu iso)pri zh=Density::pr zh+noise*(uni()-.5);rem zh=dl zh;} zJ F limit=t,q zj qb(limit<n&&(q+=rem[limit])<limit-t+1)++limit;I key=-1.e80;F x zj xs ze j)zb!cnt zn&&V zn.l<=t&&V zn.r<=limit&&pri zn>key){x=j;key=pri zn;}
#line 117 "W4b.cpp"
assert(x);zr t]=x;cnt zh=-1;--rem[zf r];za y:zf suc)--cnt zt;}qc.assess zv retain(zs
F ix zl po zl pp zl leftEnd zl rightEnd zm;F sl zl sr zm;Edge lost zm;F tmp zm;Z F le(F x){ F v=leftEnd zh zG v)G v;v=zf l;zH v=zq v,ix zt+1);G leftEnd zh=v;}Z F ri(F x){ F v=rightEnd zh zG v)G v;v=zf r;za y:zf suc)v z1 v,ix zt-1);G rightEnd zh=v;} Z qe rebuild(F l,F r,qg reset=R z7*a=zw;zE=l;i<=r zg{ zy a zc;Node&h=V zh;ix zh=i;po zc=po[i z2+h.o;pp zc=pp[i z2+h.p;sl zc=i-h.l;sr zc=h.r-i;lost[i z2=E[a[i z2]zh; zb!reset){za u:h.pre)rightEnd z9 zj za u:h.suc)leftEnd z9 zj}}lost[r]=E[a[r]][a[r zT];}qe reset(){ memset(leftEnd,0 xk leftEnd);memset(rightEnd,0 xk rightEnd);rebuild(1,n,true zs Z qg shift(F b,F c,F d zS!d)G zA F*z=d>0?sr:sl;F h=abs(d); zI=b+1;j<=c zL zb z zn<h zo G zA}Z qg fwd(F a,F b,F d){ zb b==a+1)G ri(zr b])>=d;zE=b;i>a;--i zS sr zc<d-b zo zI:V zX.suc)zb ix zn>b&&ix zn<=d zo}G zA}Z qg rev(F a,F c,F d){ zb c+1==d)G le(zr d])<=a+1;zE=c+1;i<=d zg{zb sl zc<c-a zo zI:V zX.pre)zb ix zn>a&&ix zn<=c zo}G zA}struct Move{F a,b,c,d;ll dc;Edge dx; Z qg ok()X{zb b==c zS b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c zs G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zs Z qe eval(z7*p=zw zG b==c){ dx=E[p[a]][p[b zT]+E[p[b]][p[d zT]+E[p[d]][p[a zT]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zs else{ dx=E[p[a]][p[c zT]+E[p[d]][p[b zT]+E[p[c]][p[a zT]+E[p[b]][p[d zT]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zs}Z qe apply(z7*p=zw;zy b-a,y=c-b,z=d-c; zb!y zS x<=z){xj tmp,p+a xl x*4);memmove(p+a xl p+b xl z*4);xj p+a+z xl tmp,x*4 zs else{xj tmp,p+b xl z*4);memmove(p+a+z xl p+a xl x*4);xj p+a xl tmp,z*4 zs}else zb x==z){ xr<=x zg swap(p[a+i],p[c+i]zs else{ xj tmp,p+a xl x*4);xj tmp+x,p+c xl z*4);memmove(p+a+z xl p+b xl y*4); xj p+a xl tmp+x,z*4);xj p+c+z-x xl tmp,x*4 zs qc.g+=dx.g;qc.e+=dx.e;qc.c+=dc zG y&&x==z){ F u=po[b],v=pp[b];rebuild(a xl b);u=po[b]-u;v=pp[b]-v;za k=b+1;k<=c zk k){po zP+=u;pp zP+=v;}rebuild(c xl d); }else rebuild(a xl d zs};I M zz F topK zl nbr zm zm;qe lists(I price){I s xa s2 zj F qa zj xo{qm h=zZ j){G E zY.g-price*z4 E zY.e;};F t zj xs ze j)zb i!=j&&!anc zY&&z8 l+1<=V zn.r&&V zn.l<=z8 r+1){ zb desc zY&&(desc zc&anc zn).any())J;nbr zc[t xd j;s+=h(j);s2+=h(j)*h(j)zk qa;} sort(nbr zc,nbr zc+t,zZ x,F y){G h(x)>h(y zs);topK zc=t;} zb qa)M=zq 50.,sqrt(zq 0.,s2/qa-(s/qa)*(s/qa)))zs Z F span(F h z7 t=rng()&7; zb t<2)G h zG t<5)G zi h,12 xu t==5)G zi h,4);G 1+xc h zs Z F length(){G 1+zM(rng()&0x3fff)|0x4000 zs Z qg suggest(Move&u,F kind){ F i=1+xc n),x=zw zc zG kind<4){qg dir=rng()&1;F h=dir?ri(x)-i:i-le(x xu h<1 zo F j=1+xc span(h)xu dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zb kind>=2&&j>1){ zb dir)u.c=u.d-1;else u.b=u.a+1 zC else zb kind<8 zS i==n zo F j=i+1+xc span(n-i));u.a=i-1;u.d=j;
zb kind<6 zS rng()&1)u.c=u.b z1 i+length()-1,j-1);else u.b=u.c=zq i,j-length()zs else{ F l=length(),r=(rng()&1)?l:length zv zb l+r>j-i+1 zo u.b=u.a+l;u.c=u.d-r zC else{ F k=topK zh zG!k zo F v=nbr zh[xc zi k,8+xc 48)))];F j=ix[v]zG i+1==j zo F t=length zv zb i+1<j zS rng()&1){u.a=i;u.b=u.c=j-1;u.d z1 n,j+t-1 zs else{u.a=zq 0,i-t);u.b=u.c=i;u.d=j-1 zC else{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zi i-1,j+t-1):zq j,i-t zs}G zA}ll tries xa legal xa applied zj I logt[65536];qe anneal(I start,I stop,qg cost zS!(stop>start))G; I initial=cost?2.5e8:M*.65;I terminal=cost?4e4:M*.038;za batch zj zk batch){ I f=(zp-start)/(stop-start xu!(f<1.)xi I T=initial*pow(terminal/initial,f);za k zj k<4096 zk k){ Move v zk tries zG!suggest(v,xc cost?8:12))||!v.ok())J zk legal;v.eval zv zb!cost&&qc.c+v.dc>B)J; I diff=cost?-I(v.dc):v.dx.g-zq qc.g,1000)*(z4 v.dx.e+v.dc*invB); zb diff<0&&diff<T*logt[rng()&65535])J;v.apply()zk applied;retain zv zb cost&&feasible)G zC} alignas(64)F W zm zl oldW zm;I price;Y Mast{F lo zl hi zl k0 zl delta zm zm;ll y0 zm zm;qe load(){ za x zz x<=n;x++z7 a xa b zj ll z zj xr<=n;i++)zb i!=x z7 c=z8 o*zf p,d=zf o*z8 p; zb anc zh zc||z8 r<=zf l){++a;}else zb!desc zh zc&&zf r>z8 l){delta zh[b xd c-d;z+=zq 0,d-c zs} k0 zh=a;lo zh=zq a,zf l-1);hi zh z1 a+b,zf r-1);sort(delta zh,delta zh+b);y0 zh[a]=z; za t zj t<b;t++)y0 zh[a+t zT=y0 zh[a+t]+delta zh zQ zC ll cone(F x,F y){ F a=zq lo zh,lo zt-1),b z1 hi zh,hi zt-1 xu a>b)G 1LL<<55;qb(a<b z7 t=(a+b)/2;
zb delta zh[t-k0 zh]+delta zt[t+1-k0 zt]<0)a=t+1;else b=t;} F d=desc xb||zf r<=zK l?0:zq 0,zf o*zK p-zK o*zf p);G max<ll>(d,y0 zh[a]+y0 zt[a zT-d zs} F wk zm zm;qe initW(){price=zq qc.g,1);F u z3,v z3;static qg good zm zm; zU)za t zj t<topK zh zk t)good zh[nbr zh zQ]=zA za x zj x ze x)za y zj y ze y)W xb=E xb.g-lround(z4 price*E xb.e);Mast::load zv za x zz x<=n;x++)zF<topK zh;j++z7 y=nbr zh zn; wk xb=lround(zi M*.47,Mast::cone(x,y)*(price*invB*.22)));W xb-=wk xb;}za it zj it<3 zk it){ zU z7 a zl t zj za y zz y ze y)zb good xb)a[t xd W xb-v zt; zb t z7 h z1 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u zh=a[h]zC za y zz y ze y z7 a zl t zj zU)zb good xb)a[t xd W xb-u zh; zb t z7 h z1 3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v zt=a[h]zC}u[0]=-accumulate(v xl v+n xl 0)/n; v[0]=-accumulate(u xl u+n xl 0)/n;za x zj x ze x)za y zj y ze y)W xb-=u zh+v zt-wk xb;} alignas(64)float noise[8192];Z I jitter(){uint32_t u=rng(),j=u&4095 zG j==4095)j=4096+((u>>12)&4095); G noise zn;}long long chains,steps,imps,qq;F spanCap[11]zl maxspan=760,swapprob=97,full zz
#define Ck(a) oldW[p[a]]
qe initSpan(){za h zj h<=10 zk h)zU)spanCap[h]zh=h==10?n:zi n,2+F(maxspan*(.22+h*.17)/x)zs F arcMode=1,arcGate=645,arcHistory xa arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls xa arcPairs xa arcWould zj struct Arm{F floor zl next zl mid zl ok zm;}armF,armR;Y Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{ F qa xa x[3],y[3];F pos(F j=0)X{G j>=qa?-1:ix[x zn];} F debt(F j=0)X{G j>=qa?0:zq 0,-W[x zn][y zn]zs I rebate()X{ qm v=zZ i){G clamp(debt(i)-minimum*M,0.,ceiling*M zs;G weight*v(0 zs qg apply(X Move&q,F&p z7*a=zw;F r[7],m xa prev=-1;qm key=zZ j){G oldW[a zn];}; zD qa zg{F z=ix[x zc]zG a[z zT==y zc){++held;r[m xd z zG prev<0)prev=z;}else++cut;} qg qr=prev>=0&&key(prev)+margin*M<zi 0,key(p)xu qr){++promoted;p=prev;} r[m xd q.a;r[m xd q.d;r[m xd q.a+q.d-q.b zG q.b!=q.c)r[m xd q.a+q.d-q.c;qa zj zD m zg{ F z=r zc,v=key(z xu z==p||v>=-minimum*M)J;F j=qa zG j==capacity&&oldW[x[j z2]<=v)J; zb j==capacity)--j;else++qa;qb(j&&oldW[x[j z2]>v){x zn=x[j z2;y zn=y[j z2;--j;}x zn=a[z];y zn=a[z zT zk enqueued; }G qr zC;}Y qd{qn F S=1<<23;F now,quota[2]={51,51},balance[2]; I toll[2]={.30,.08};Z F code(F x){G(S/2-x)>>23;}Z F age(F i){G i!=now;} Z F lift(F&a,F&b,F&c,F&d,F m z7 r=code(m),slot=age(r xu!balance[slot])G-1; zb m==a)a+=r*S;else zb m==b)b+=r*S;else zb m==c)c+=r*S;else d+=r*S;G slot;}struct Entry{F*where,qp;};
struct Book{Entry a[512];F used zj qe mark(F&x,F d){a[used xd{&x,x};x+=d;}qe undo(F b=0){ qb(used>b){qm[p,v]=a[--used];*p=v zC qe post(F&x zS x<-S/2 z7 r=code(x),k=age(r); mark(x,r*S);mark(balance zP,-1 zs}};}struct Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qg active; qe prepare(X Pend::Hold&wait,qg two,F k=0){ owed=wait.qa;zD 3 zg{f zc=wait.pos(i);g zc z1 250000,wait.debt(i)zs active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*M;cap=Pend::ceiling*M; extra=beta*zq g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;} Z I add(F a,F b,F c,F d,F x,F y,F z,F t=0 z7 prev[2]={},s zj zD owed&&s<2 zg{ F h=f zc zG h!=a&&h!=b&&h!=c&&h!=d)prev[s xd g zc;}F j z1 x,y),k z1 z,t),l=zq j,k),m z1 zq x,y),zq z,t)); F one=clamp(-zi j,k),0,250000),two=clamp(-zi l,m),0,250000);F p=zq{two,zi prev[0],one),prev[1]}); G beta*(zq 0,prev[0]-one)+discount*clamp(p-low,0.,cap)zs F qk;I beta,temp,coeff; I highest,second;Move move,backup;F next,alternate;Z qe offer(I h,F a,F b,F c,F d,F nx){ zb h>highest){second=highest;backup=move;alternate=next;highest=h;xm a=a;xm b=b;xm c=c;xm d=d;next=nx;}else{ second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx zC template<qg reverse>Z qe tryIt(F a,F b,F d){++qq;F*p=zw; zy W[p[a]][p[b zT],y=W[p[b]][p[d zT],z=W[p[d]][p[a zT];F weak z1 x,zi y,z)),paid=-1 zG weak<-xg S/2){
F zero zj paid=xg lift(x,y,z,zero,weak);weak z1 x,zi y,z)xu paid<0||weak<-xg S/2)G;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]xu qc.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*zq-250000,zi 0,weak))-coeff*dc+temp*jitter zv zb paid>=0)h-=xg toll[paid]*M zG active&&h>second-extra)h+=add(a,b,b,d,x,y,z); zb h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b zs template<qg reverse>Z qe doSwap(F i,F j){ ++qq;F*p=zw;zy W[p[i z2][p zn],y=W[p zn][p[i zT];F z=W[p[j z2][p zc],t=W[p zc][p[j zT]; F weak z1 zi x,y),zi z,t)),paid=-1 zG weak<-xg S/2){paid=xg lift(x,y,z,t,weak); weak z1 zi x,y),zi z,t)xu paid<0||weak<-xg S/2)G;} ll dc=ll(po zn-po zc)*(pp zc-pp[i z2)-ll(po zc-po[i z2)*(pp zn-pp zc) +ll(po zn-po[j z2)*(pp[j z2-pp zc)-ll(po[j z2-po zc)*(pp zn-pp[j z2 xu qc.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*zq-250000,zi 0,weak))-coeff*dc+temp*jitter zv zb paid>=0)h-=xg toll[paid]*M zG active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zb h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j zs template<F side>Z F flank(Arm&f,X F*limit,F tau){ X zy side>0?qk:n-qk,last=n-x;F*p=zw;F room zl block zl stack zl in zm;F troom=n,flat=n,mid=n; za t zz t<=last zk t z7 i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qk; F tail=side>0?W[p[b]][p[a zT]:W[p[a]][p[b zT];F head=side>0?W[p[a]][p[b zT]:W[p[b]][p[a zT]; f.ok zQ=tail-(oldW[p[a]]/2)>=tau;in zQ=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl zn:sr zn,right=side>0?sr zn:sl zn;
room zQ=troom z1 troom,right);f.floor zQ=flat z1 flat,left);F z=left;za y:(side>0?V[p zn].pre:V[p zn].suc)){ F s=(side>0?ix zt:n+1-ix zt)-x zG s>0)z z1 z,s-1);else zb side<0)mid z1 mid,-s zs block zQ=z; zb side<0)f.mid zQ z1 mid,flat zs F top xa take=last xl next=last xl qa zj F follow zm;za t=last;t>=1;--t){ f.next zQ=next zG f.ok zQ)next=t;follow zQ=take zG in zQ)take=t;}f.next[0]=next;za t=last-1;t>=1;--t){ zb block[t zT<t)stack[top xd t+1;qb(top&&block[stack[top z2]>=t)--top; F qo z1 t+zi room zQ,limit zQ),top?stack[top z2-1:last);qa+=qo-t zG f.ok zQ){ zb side>0)za u=t+1;u<=qo zk u)tryIt<R>(qk,qk+t,qk+u); else za u=t+1;u<=qo zk u)tryIt<true>(qk-u,qk-t,qk zs else{ zb side>0)za u=follow zQ;u<=qo;u=follow z9)tryIt<R>(qk,qk+t,qk+u); else za u=follow zQ;u<=qo;u=follow z9)tryIt<true>(qk-u,qk-t,qk zs}G qa;} Z qe filtered(X F*limit z7 tau=F(-M*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qp=qq;F qa=flank<1>(armF,limit,tau);qa+=flank<-1>(armR,limit,tau);F cap=n-qk; za t zz t<=qk zk t){cap z1 cap,armR.mid zQ);qb(cap&&armF.floor[cap]<t)--cap zG!cap xi F qo z1 limit zQ,cap);qa+=qo zG armR.ok zQ){za u zz u<=qo zk u)tryIt<R>(qk-t,qk,qk+u zs else za u=armF.next[0];u<=qo;u=armF.next z9)tryIt<R>(qk-t,qk,qk+u zs arcHistory=(arcHistory*15+qa)/16;arcPairs+=qq-qp;arcWould+=qa;}qe scan(){second=highest=-1e100; X F*limit=spanCap[xc 1000)<full?10:xc 10)];X zy qk;F*p=zw zG xc 100)<swapprob){ zE=zq 1,x);i<=zi x xl n)zg{F l=le(p zc),r=ri(p zc);zI=l;j<=r zL{
zb j<i-1 zS ri(p zn)<i)J;doSwap<true>(j,i zs zb j>i+1 zS le(p zn)>i)J;doSwap<R>(i,j zs}}} zb arcMode==2||(arcMode&&arcHistory>=arcGate&&xc 100)>=arcExact)){filtered(limit);G;}ll from=qq;F cap=n; za b=x+1;b<n zk b){cap z1 cap,sr[b]xu!cap xi F qo z1 b+zi cap,limit[b-x]),n); zb le(p[b zT)>x+1)J;tryIt<R>(x,b,b+1);za d=b+2;d<=qo zk d zS sl[d]<b-x xi qg bad=R; zI:V[p[d]].pre)zb ix zn>x&&ix zn<=b){bad=zA qj;}zb bad xi tryIt<R>(x,b,d zs}cap=n; za b=x-1;b>0;--b){cap z1 cap,sl[b zT xu!cap xi F beg=zq b-zi cap,limit[x-b]),0 xu ri(p[b])<x)J; tryIt<true>(b-1,b,x);za a=b-2;a>=beg;--a zS sr[a zT<x-b xi qg bad=R; zI:V[p[a zT].suc)zb ix zn>b&&ix zn<=x){bad=zA qj;}zb bad xi tryIt<true>(a,b,x zs}cap=n; za a=x-1;a>=0;--a){cap z1 cap,sr[a zT);zI:V[p[a zT].suc)zb ix zn>x)cap z1 cap,ix zn-x-1 xu!cap xi F qo z1 n,x+zi cap,limit[x-a]));za d=x+1;d<=qo zk d zS sl[d]<x-a xi tryIt<R>(a,x,d zs} arcHistory=(15*arcHistory+F(qq-from))/16 zC;F widthChord=36,probChord=9,topChord=6; ll chordWins xa chordReps xa chordPairs zj F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qg cross(Repair&f,X Move*rescue=nullptr){X zy D>0?f.qk:n-f.qk;F*p=zw; qm slot=[](F i){G D>0?i:n+1-i;};qm node=zZ i){G p[slot(i)];}; qm price=zZ i,F j){G D>0?W[p zc][p[j zT]:W[p[n-j]][p[n-i zT];}; qm rm=[](F i){G D>0?sr zc:sl[n+1-i];};qm lm=[](F i){G D>0?sl zc:sr[n+1-i];}; struct Chord{F a,c,v,w;I key;};Chord list[10];F qa zj qm top=zZ a,F c zS!rm(a+1))G;
zb D>0?le(p[c zT)>a+1:ri(p[n-c])<n-a)G;F v=price(a,c),w=price(c,a xu rescue z7 weak z1 v,w); zb weak>=-xg S/2||xg code(weak)!=xg now||!xg balance[0])G; weak==v?v+=xg now*xg S:w+=xg now*xg S zG zi v,w)<-xg S/2)G; list[qa xd{a,c,v,w,0.};G;}zb zi v,w)<-xg S/2)G; I key=v+w-price(a,a)-price(c,c)-f.beta*zi 0,zi v,w))*.83+f.temp*jitter zv zb qa==topChord&&key<=list[qa z2.key)G;F idx=qa<topChord?qa++:qa-1; qb(idx&&list[idx z2.key<key){list[idx]=list[idx z2;--idx;}list[idx]={a,c,v,w,key};}zG rescue){++ropen; F h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};zF<3 zL za k=j+1;k<3 zk k){ F a=D>0?h zn:n-h zP,c=D>0?h zP:n-h zn zG(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zs}else zb x<n){ za c=x+2;c<n zk c)top(x,c);za a zj a<x-1 zk a)top(a,x zs F ml zl mr zm;qg won=R;za u zj u<qa zk u){ ++chordReps;qm[a,c,v,w,ignore]=list z9;F len=c-a,umax=a,hi=c;za d=c+1;d<=zi n,c+widthChord)zk d){ zb lm(d)<len xi qg bad=R zG d>c+1)za y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=slot(ix zt xu t>a&&t<=c){bad=zA qj zC zb bad xi hi=d;}zb hi==c)J;ml[c]=mr[c]=n; zE=c-1;i>a;--i){ml zc z1 ml[i zT,lm(i+1));mr zc z1 mr[i zT,rm(i+1)zs F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; za b=a+1;b<=zi c-1,a+widthChord)zk b){lim z1 lim,rm(b)xu!lim xi za y:(D>0?V[node(b)].suc:V[node(b)].pre)z7 t=slot(ix zt xu t<=c)umax=zq umax,t zs zb umax>b)J; F qo z1{hi,b+lim,b+len+mr[b]});za d=zq c xl b+len-ml[b]);d<=qo zk d zS b==a+1&&d==c+1)J;
++chordPairs;rpairs+=rescue!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py xu qc.c+dc>B)J;F m=price(b,d),t=price(d,b); F weak z1 zi v,w),zi m,t)xu weak<-xg S/2)J; I z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*zq-250000,zi weak,0))+f.temp*jitter zv zb rescue){++rok;z-=xg toll[0]*M;} zb f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t xu z>f.highest){ f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=zA zb D>0){f.xm a=a;f.xm b=b;f.xm c=c;f.xm d=d;}else{f.xm a=n-d;f.xm b=n-c;f.xm c=n-b;f.xm d=n-a;} F where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where zC}}zb rescue&&won)++rhits;G won;} Y Learn{I out zl in zl err zj ll samples xa refreshed zj struct Note{F x,y,w;I ql;}; Note notes[128];F qa xa every=2100,last zj F prior zm zl blend zz I rho=.039,seen=.1,debt=.25,ridge=.03; qe init(){xt xj prior zc,W zc xk W zc zs qe sample(F k,I ql){ zy zr k],y=zr k zT;notes[qa xd{x,y,prior xb,ql};}qe finish(qg truncated){ I future=notes[qa z2.ql;zE=qa-1;i>=0;--i){qm[x,y,w,ql]=notes zc zG i+1<qa||!truncated){ I gap=(future-ql)*price;I estimate=(-w+out zh+in zt xu estimate>seen*M){ I e=clamp(gap-estimate,-M,M)zk samples;err+=abs(e); out zh=clamp((1.-rho*ridge)*out zh+rho*e,-debt*M,debt*M); in zt=clamp((1.-rho*ridge)*in zt+rho*e,-debt*M,debt*M zs}future=zq future,ql zs qa zj}
qe sync(zS steps-last<every)G zk refreshed;last=steps; F x zl y zm;xt x zc=F(out zc),y zc=F(in zc); xt zF ze j)W zY=prior zY-x zc-y zn; F*p=zw;xt oldW[p zc]=W[p zc][p[i zT]zC Y Flux{ qn F CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{}; qe set(F i){a[i>>6]|=U(1)<<(i&63 zs qe del(F i){a[i>>6]&=~(U(1)<<(i&63)zs qg has(F i)X{G(a[i>>6]>>(i&63))&1;}qg intersects(X Mask&b)X{ U v zj zF<8 zL v|=a zn&b.a zn;G v!=0 zC;struct Group{Mask rest,ready;U pre[16],hash;F d,head,alt; qg anchor;};struct Label{ll dc;I val;float rank;F prev,group,k,next;};Group GA[CAP],GB[CAP]; Label pool[ITEM],xn CAP];F links zm[CAP],slot[HASH],items,groups;Mask need zl release zl due zl cand zm; F succ zm zl cnt zm;U token zl op zl table[64][256]; I w zm zl arc zl mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qg rev; F rounds=7,sequence zj I mobility xa freedom=89;I used=0.,late=.862; F beam=640,radius=120,limit=12,preserve zz Z F rk(F x){G rev&&x?n+1-x:x;} ll trials xa joined xa scans xa survive xa completed xa wins zj I tangent,gain;qt parent; F atB zl rankB zl preB zl sucB zm;qg weighted=R;I share=.285,shift=0.,bval zm;qe alternate(){shift=0.; zJ zy parent.a[rk(t)],k=rk(ix zh);atB zQ=k;rankB zP=t;preB zP=atB[t z2;sucB[atB[t z2]=k;} sucB[atB[n]]zj xt{I v=zq mean,w zc[sucB zc]);bval zc=v;shift+=share*(v-arc zc zs} Z I credit(F k,X Mask&r){zy sucB zP;I a=k==n||r z6 k+1)?arc zP:mean; I b=!x||r z6 x)?bval zP:mean;G a+share*(b-a zs Z F diffB(X Group&z,F t,F k){
G z.alt+z z5 z6 atB zQ)-(rankB zP<=t zs qe prepare(z7*p=zw; Group&root=GA[0];root={};root.anchor=zA root.head zj xn 0]={0,0.,0.f,0,0,0,-1};groups zz I q=z4 zq qc.g,1);coef=zq qc.g,1)*invB;mean=0.;U x=1399123439;xt{ release zc={};due zc={};need zc={};cand zc={};cnt zc zj F u=p[rk(i)]; op zc=rev?(U(V z9.o)<<32)+V z9.p:(U(V z9.p)<<32)+V z9.o;x^=x<<13;x^=x>>7;x^=x<<17;token zc=x;zF ze j){ F v=p[rk(j)];F r=rev?E[v]z9.e:E z9[v].e;w zY=(rev?W[v]z9:W z9[v])+lround(z4 price*r)-q*r; zb w zY>=M*gate||j==i+1)cand zc xe j zs arc zc=w zc[i==n?0:i zT;mean+=arc zc;} mean=mean/(n+1)+impair*M;alternate zv xo{F u=p[rk(i)];X Node&h=V z9; due[rev?n+1-h.l:h.r]xe i);release[zq rev?n+1-h.r:h.l,i-radius)]xe i);X qm&pred=rev?h.suc:h.pre; zb pred.empty())root.ready xe i);za v:pred){ F j=rk(ix[v]xu!need zc z6 j)){need zc xe j);succ zn[cnt zn xd i zC root z5 xe i);root.hash^=token zc;} xn 0].val=shift-credit(0,root z5);za t=2;t ze t)za q zj q<8 zk q)release zQ.a[q]|=release[t z2.a[q]; U total zj xs ze j zS!(j&31))root.pre[j/32]=total;total+=op zn;} zF<=n/8 zL za k zz k<256 zk k z7 i=j*8+zM k);table zn zP=table zn[k&(k-1)]+(i<=n?op zc:0 zs }Z U qp(X Group&g,F k z7 i=k>>5,b=i*4;qs r=qs(g z5.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre zc+table[b][r&255]+table[b zT[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Y Fare{ I share=.41,cap=1.25;float future zm zm;qe init(){xo{ zy zr rk(i)],r=rev?n+1-zf l:zf r;ll best zj za t=n;t>=i;--t zS t<r&&!need[t zT z6 i)){
best+=ll(F(op zc))*F(op[t zT>>32)-ll(F(op zc>>32))*F(op[t zT);best=zq best,0LL zs else best zj future zQ zc=float(share*zi cap*M,coef*best)zs}}Z I subtotal(X Group&g,F t,F first){ zb first>t)G 0.;I q=0.;zE=first>>6;i<=(t>>6)zg{ U bits=g z5 zR zG i==t>>6)bits&=~U(0)>>(63-(t&63)); qb(bits){q+=future zQ[64*i+qf(bits)];bits&=bits-1 zC G q zC Z float trim(){ zb items<=beam)G-1e30f; nth_element(pool,pool+beam,pool+items,[](X Label&a,X Label&b){G a.rank>b.rank;});items=beam; G pool[beam].rank;}qg optimize(I qo){I old=qi;prepare zv Fare::init zv Group*active=GA,*next=GB; zJ zb xf items zj float worst=-1e30f;za g zj g<groups zk g){ zb!(g&255)&&xf Group&z=active[g]zk scans;F f xa mandatory zj zD 8 zg{ U bits=z z5 zR zG!f&&bits)f=i*64+qf(bits);U d=bits&due zQ zR zG d){ zb mandatory||(d&(d-1))){mandatory=-1;qj;}mandatory=i*64+qf(d zs}zb mandatory<0)J; zb t-f>radius zS mandatory&&mandatory!=f)J;mandatory=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z z5 z6 t);qm add=zZ k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k xu zi nd,bd)>limit)G; U a=qp(z,k);ll diff=ll(F(op zP))*F(a>>32)-ll(F(a))*F(op zP>>32);I val=-1e100;F sel=-1; za h=z.head;h>=0;h=xn h].next){++joined;I r=xn h].val+w[xn h].k]zP zG r>val)val=r,sel=h;} val-=coef*diff zG z z5 z6 k-1))val+=(1.-share)*(mean-arc[k z2); F b=preB zP zG z z5 z6 b))val+=share*(mean-bval[b]xu t==n)val+=w zP[0]-credit(k,z z5); I env=weighted?nd+share*(bd-nd):I(zi nd,bd)); float priority=val+fare-(k<=t?Fare::future zQ zP:0.f)+M*env*(gamma+quad*env);
zb preserve&&((k==t&&z.anchor)||(k==atB zQ&&!z.alt)))priority=1e30f zG priority<worst)G; pool[items xd{xn sel].dc+diff,val,priority,sel,g,k,nd}zG items==ITEM)worst=trim(zs zG mandatory){ zb z.ready z6 mandatory)&&release zQ z6 mandatory))add(mandatory zs else{zD 8 zg{ U bits=z.ready zR&release zQ zR zG!bits)J zG gate>-9.){U can zj za h=z.head;h>=0;h=xn h].next)can|=cand[xn h].k]zR zG i==f/64)can|=U(1)<<(f&63);bits&=can;} qb(bits z7 k=i*64+qf(bits);bits&=bits-1;add(k zs}}}zb!items zo trim zv survive+=items; zb t==n xi memset(slot,0 xk slot);groups zj za h zj h<items zk h){qm u=pool[h];F k=u.k; links zQ[h]=(u.prev<<9)+k;X Group&z=active[u.group];Mask r=z z5;r.del(k); U hash=z.hash^token zP;F idx=hash&(HASH-1);qb(slot[idx]){qm&old=next[slot[idx]z2; zb old.hash==hash&&!memcmp(&old z5,&r xk r)xi idx=(idx+1)&(HASH-1 zs zb!slot[idx]){ Group&y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y z5=r;y.alt=diffB(z,t,k); y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);zD cnt zP zg{ F v=succ zP zc zG!r.intersects(need[v]))y.ready xe v zs zE=(k>>5)+1;i<=n/32 zg y.pre zc-=op zP;} Group&y=next[slot[idx]z2;u.next=y.head;y.head=h;u.val-=credit(k,r);xn h]=u;}swap(active,next zs ++completed;tangent=-1e90;F at=-1; zD items zg zb pool zc.val>tangent&&qc.c+pool zc.dc<=B)tangent=pool zc.val,at=i zG at<0 zo qt trial=qc;trial.a[rk(n)]=zr rk(pool[at].k)]; zE=n-1,h=pool[at].prev;i;--i z7 z=links zc[h];trial.a[rk(i)]=zr rk(z&511)];h=z>>9;}trial.assess zv
zb trial.ql()>qi+1e-14){++wins;best=trial;qi=trial.ql zv gain+=100.*(exp(qi)-exp(old))/(Q+100000*(n-1)zs G zA}qg recorded=R;qe capture(I progress){ zb!recorded&&progress>=.25){parent=best;recorded=zA}}qe final(I qo){I begin=zp; zb begin+.004>=qo)G;zW mobility=0. zG!recorded)parent=qc;xo{zy zw zc; mobility+=zi i-le(x),120)+zi ri(x)-i,120 zs mobility*=.5/n zG mobility>freedom)G; I stop=begin+(qo-begin)*(mobility>53?.55:.92);I factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1); F base=clamp(F(beam*factor),64,1800),miss zj I pace=0.;zD rounds zg{I a=zp,left=stop-a; zb left<.004||miss>=3 xi rev=(i+sequence)&1;zW weighted=i>=3;beam=base zG i>=2){ beam=clamp(F(base*(.72+uni()*.93)),64,2048);radius=43+xc 137);gate=-.95-.55*uni zv gamma=-.038-.14*uni zv impair=-.095-.215*uni zv quad=-.004-.018*uni(zs zb pace>0 zS left<pace*74 xi beam z1 beam,F(zi 3000.,left*.82/pace))zs I mark=qi zG!optimize(stop)xi I speed=(zp-a)/beam; pace=pace?.4*pace+.6*speed:speed zG qi>mark+1e-14)miss zj else++miss;}used+=zp-begin zC Y Site{ I ql zl avg;I bonus(F t){G clamp(.83*ql zQ,-.65*M,.65*M zs qe note(F t,I next){I y=zq 0.,next)-zq 0,-W[zr t]][zr t zT]); I a=clamp(y,-2.*M,2.*M);avg+=.0017*(a-avg);ql zQ+=.116*(a-avg-ql zQ zs}Y Recourse{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; struct Pending{Move original,other;F otherPivot,base,qa;I paid,alt;qg valid;
qe reverse(xg Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zv m.apply zv zE:{a,b,c,d})xq; --Learn::qa zC;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Y Cup{ qn F K=4;F owner zl seen zl stamp,nxt zl target zm zl degree zm;F q,task[K]zl size[K]; qg augment(F i){za k zj k<degree zc zk k z7 j=target zc zP zG seen zn==stamp)J; zb!owner zn){owner zn=i;G zA}}za k zj k<degree zc zk k z7 j=target zc zP zG seen zn==stamp)J; seen zn=stamp zG augment(owner zn)){owner zn=i;G zA}}G R;}qg cover(qg){xo{ owner zc=nxt zc=degree zc zj zI=i+1;j ze j){ zy zw zc,y=zw zn zG desc xb||zf r<=zK l)target zc[degree zc xd j zC zE=n;i;--i){++stamp;augment(i zs q zj xo zb owner zc)nxt[owner zc]=i;else++q; zb q>K||q<2 zo q zj xo zb!owner zc){size[q]zj zI=i;j;j=nxt zn)task[q][++size[q]]=zw zn zk q;}G zA}}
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
#undef xq
#undef xr
#undef xs
#undef xt
#undef xu
#include <memory>
#define F int
#define G return
#define I double
#define J continue
#define M edgeScale
#define R false
#define X const
#define Y namespace
#define Z inline
#define qa count
#define qb while
#define qc cur
#define qd Ledger
#define qe void
#define qf __builtin_ctzll
#define qg bool
#define qh vector
#define qi bestVal
#define qj break
#define qk pivot
#define ql value
#define qm auto
#define qn constexpr
#define qo end
#define qp before
#define qq scanned
#define qr changed
#define qs unsigned
#define qt Plan
#define za for(F
#define zb if(
#define zc [i]
#define zd ;i<=n;++i)
#define ze <=n;++
#define zf V[x].
#define zg ;++i)
#define zh [x]
#define zi min(
#define zj =0;
#define zk ;++
#define zl [N],
#define zm [N]
#define zn [j]
#define zo )G R;
#define zp cpu()
#define zq max(
#define zr qc.a[
#define zs );}
#define zt [y]
#define zu .push_back(
#define zv ();
#define zw qc.a
#define zx reroute.
#define zy F x=
#define zz =1;
#define zA true;
#define zB .size()
#define zC ;}}
#define zD za i zj i<
#define zE za i
#define zF za j zj j
#define zG ;zb
#define zH za y:zf pre)
#define zI za j
#define zJ za t zz t ze t){
#define zK V zt.
#define zL zk j)
#define zM __builtin_ctz(
#define zN =1 zd
#define zO cheap.
#define zP [k]
#define zQ [t]
#define zR .a zc
#define zS ){zb
#define zT +1]
#define zU za x zz x ze x
#define zV .begin()
#define zW qc=best;reset zv
#define zX [zw zc]
#define zY zc zn
#define zZ [&](F
#define z1 =zi
#define z2 -1]
#define z3 zm={}
#define z4 .000002*
#define z5 .rest
#define z6 .has(
#define z7 ){F
#define z8 V zc.
#define z9 [u]
#define xa =0,
#define xb zh zt
#define xc pick(
#define xd ++]=
#define xe .set(
#define xf zp>=qo zo
#define xg qd::
#define xh Recourse::
#define xi )qj;
#define xj memcpy(
#define xk ,sizeof
#define xl +1,
#define xm move.
#define xn live[
#define xo zE zN
#define xq oldW zX=W zX[zr i zT]
#define xr zE zz i
#define xs zI zz j
#define xt zE=0 zd
#define xu )zG
#line 417 "W4b.cpp"
Y Loom{using Byte=qs char;qn I neg=-1e90;qn F cap=80000000; F d[4],x[4]zl ch zl r zl O[4]zl P[4]zl lo[4]zl hi[4]zm; F dep[4][4]zl start[4]zl finish[4]zl beg zl L zl H zm; F bot zm zl top zm zl stamp zm zl rank0 zl left[4][4]zl right[4][4]zm;struct Arena{F r xa m xa c zj unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qe reserve(F a,F b,F t){ zb r<a)buf.reset(),buf.reset(new I[r=a]xu m<b)addr.reset(),addr.reset(new F[m=b]); zb c<t)trace.reset(),trace.reset(new Byte[c=t]zs}arena;I a zm zl b zm zl z zm zl w zm zl co; F why,states,rows,used;Z I fee(F i,F k,F y){ G co*(ll(O zc[d zc]-O zc zP)*zK p-ll(P zc[d zc]-P zc zP)*zK o zs qe setup(F rad z7 id[]={0,1,2,3}; zD Cup::q zg zF<i zL zb Cup::size[id zc]>Cup::size[id zn])swap(id zc,id zn); zD 4 zg{d zc=i<Cup::q?Cup::size[id zc]:0;za u zz u<=d zc zk u){ F y=x zc z9=Cup::task[id zc]z9;ch zt=i;r zt=u;O zc z9=O zc[u z2+zK o;P zc z9=P zc[u z2+zK p zC zD 4 zg{za u zz u<=d zc zk u z7 y=x zc z9;lo zc z9=zq zK l,lo zc[u z2+1); zF<4 zL dep zY z9=dep zY[u z2;za p:zK pre)dep zc[ch[p]]z9=zq dep zc[ch[p]]z9,r[p]zs hi zc[d zc]=n;za u=d zc;u;--u)hi zc[u z2 z1 V[x zc z9].r,hi zc z9)-1;}F m zj xo{ F y=zw zc;rank0 zt=i zG ch zt)beg[++m]=i;}beg[m zT=n+1;xs<4 zL{F k zj za u zj u<=d zn zk u){ zb u>rad)lo zn z9=zq lo zn z9,rank0[x zn[u-rad]]xu u+rad<d zn)hi zn z9 z1 hi zn z9,rank0[x zn[u+rad zT]-1); qb(k<d[0]&&dep[0]zn[k zT<=u)++k;start zn z9=dep zn[0]z9;finish zn z9=k zC
xr<4 zg xs<4 zL zb i!=j z7 a xa b zj za u zj u<=d zc zk u){ qb(a<=d zn&&(hi zn[a]<lo zc z9||a<dep zY z9))++a;qb(b<d zn&&lo zn[b zT<=hi zc z9&&dep zn zc[b zT<=u)++b; left zY z9=a;right zY z9=b zC F l xa h zj zE zj i<=m zg{qb(h<d[0]&&lo[0][h zT-h-1<=i)++h; qb(l<d[0]&&hi[0][l]-l<i)++l;L zc=zq l,beg[zq 0,i-rad)]-i);H zc z1 h,beg[zi m,i+rad)zT-1-i zs I g=zq 1,qc.g);co=g*invB;qm cost=zZ u,F v){G E z9[v].g-z4 g*E z9[v].e;}; za v zz v ze v){I base=cost(x[ch[v]][r[v]z2,v);za u zj u ze u)w z9[v]=cost(u,v)-base;} za u zj u ze u)za k zj k<=d[0]zk k){a z9 zP=w[x[0]zP]z9;b z9 zP=w z9[x[0]zP];z z9 zP=fee(0,k,u zs} using D2[[gnu::vector_size(16)]]=I;using I2[[gnu::vector_size(16)]]=long long; Z D2 load(X I*p){D2 v;xj&v,p,16);G v;} Z I2 readTag(X ll*p){I2 v;xj&v,p,16);G v;} Z qe store(qe*p,X qm&v){xj p,&v,16 zs Z D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,qt&out,I qo){states=rows=used=why zj zb!Cup::cover(R)||Cup::q>4){why=2;G neg;} setup(rad);F K=d[0]xl A=d[1]xl B=d[2]xl C=d[3]xl sz=B*C*K;arena.reserve(4*sz,A*B*C,zi cap,A*sz)); I*buf=arena.buf.get zv F*addr=arena.addr.get zv Byte*trace=arena.trace.get zv memset(stamp,-1 xk stamp); F v[4]={},step[]={0,0,C,1};za&u=v[1];u<A zk u) za v2=left[1][2]z9;v2<=right[1][2]z9 zk v2){v[2]=v2; za v3=zq left[1][3]z9,left[2][3][v2]),e z1 right[1][3]z9,right[2][3][v2]);v3<=e zk v3){ zb!(rows++&1023)&&zp>=qo){why zz G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
xr<4 zg{F j=v zc;l=zq l,zq start zY,lo zY-h));p z1 p,zi finish zY,hi zY-h)zs zb l>p)J zG states+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=states-l;Byte*path=trace+states; states+=p-l+1;ll tag zm;memset(tag+l,0,(p-l+1)*sizeof(ll));I*dst=buf+id*K; F last[]={0,x[1]z9,x[2][v2],x[3][v3]};xr<4 zg{I*row=dst+i*sz zG!v zc){ fill(row+l,row+p xl neg xu!h)row[0]zj J;}F j=v2-(i==2),k=v3-(i==3); zb stamp zn zP!=u-(i==1)){fill(row+l,row+p xl neg);J;}F ll=zq l,bot zn zP),rr z1 p,top zn zP); zb ll>rr){fill(row+l,row+p xl neg);J;}fill(row+l,row+ll,neg);fill(row+rr xl row+p xl neg);F y=last zc;I f zj za c zz c<i zk c)f+=fee(c,v[c],y);I d1=i==1?0:w[last[1]]zt,d2=i==2?0:w[last[2]]zt,d3=i==3?0:w[last[3]]zt; I*src=dst-step zc*K;F k0=ll;for(;k0<rr;k0+=2 z7 k=k0; D2 e0=load(src+k)+load(a zt+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z zt+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))zs za k=k0;k<=rr zk k){ I e0=src zP+a zt zP,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0=zq e0,e1),p1=zq e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row zP=zq p0,p1)+z zt zP+f;tag zP|=t<<(i*2 zs} dst[l]=h?neg:0.;path[0]=tag[l];za k=l+1;k<=p zk k){ I e0=dst[k z2,e1=dst[sz+k z2+b[last[1]]zP,e2=dst[2*sz+k z2+b[last[2]]zP,e3=dst[3*sz+k z2+b[last[3]]zP; I p0=zq e0,e1),p1=zq e2,e3);path[k-l]=tag zP|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst zP=zq p0,p1 zs++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p zC I best=neg;F h=-1; zD 4 zg zb buf[(i+1)*sz z2>best)best=buf[(i+1)*sz z2,h=i zG h<0){why=4;G neg;} zD 4 zg v zc=d zc;out=qc;za t=n;t;--t z7 where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "W4b.cpp"
F prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a zQ=x[h][v[h]--];h=prev;}out.assess zv
I g=zq 1,qc.g),real=out.g-qc.g-co*(out.c-qc.c)-g*z4(out.e-qc.e);G real zC Y Loom{ F radius=8,passes,wins,all;I spent,saved;qg small(z7 stack[4],c zj xo{ zy best zR,j zj for(;j<c zL{F z=stack zn zG desc[z]zh||V[z].r<=zf l xi}zb j==c zS c==4 zo stack[c xd x zC G zA}qe run(I qo){I start=zp zG start+.01>=qo||!small())G;qc=best; zb!Cup::cover(R))G;F states zz zD Cup::q zg states*=Cup::size zc+1; F rad=states<(qo-start)*25.e6?n:zi n,radius);F miss zj zD 20&&miss<2&&zp+.005<qo zg{qt out; I gain=solve(rad,out,qo-.003 xu why)qj zk passes;all+=rad==n; zb gain>1.e-8&&out.c<=B&&out.ql()>qi+1.e-13){I old=qi;qc=out;retain()zk wins;miss zj saved+=100.*(exp(qi)-exp(old))/(Q+100000.*(n-1)zs else{zb rad==n xi rad z1 n,rad*2)zk miss zC spent=zp-start zC Y Alt{ F cc zl co zl si zl u zl v zl pos zl diff zl which zm; F rounds xa saved zj qt archive[8]; qt over[3];I overrank[3]={-1e99,-1e99,-1e99}; F storedOver xa triedOver zj qe overspend(X qt&p){ X I excess=(p.c-B)*invB; zb excess<=0.||excess>.028)G; X F i=excess<.0013?0:excess<.006?1:2; X I rank=log((I)zq 1,p.g))-z4 p.e-.45*excess; zb rank>overrank zc+.000001){overrank zc=rank;over zc=p zk storedOver;} } qe donor(I stop){ zb(B-best.c)*invB>.040||zp>=stop)G; X qt hold=qc;X uint64_t rng0=seed; seed^=UINT64_C(0x6a09e667f3bcc909)+rounds; zW zD 8192 zg{ zb!(i&31)&&zp>=stop xi Move move; zb!suggest(move,xc 12))||!xm ok())J; xm eval zv X ll c=qc.c+xm dc; zb c>B&&(c-B)*invB>.028)J;
X I gain=xm dx.g-zq qc.g,1000)*(z4 xm dx.e+.42*xm dc*invB); zb gain<M*(.14-.10*(i/8192.))*logt[rng()&65535])J; xm apply zv overspend(qc); } qc=hold;reset zv seed=rng0; } I spent=0.;ll words xa one xa two xa other xa checks xa legal2 xa strict zj I cutoffs[]={.06,.16,.28,.43,.58,.73,.84,.96}; qg ok(X qt&a){ F at z3; xo{ zy a zR; zb x<1||x>n||at zh||i<zf l||i>zf r zo zH zb!at zt zo at zh=i; } G zA } I score(F g,F e,ll c){G(g==0&&n>1?-60.:log((I)zq 1,g)))-invB*c-z4 e;} qe take(qt&p){ p.assess()zk checks; zb p.c<=B&&p.ql()>qi+1e-13&&ok(p)){best=p;qi=p.ql()zk strict;} } qe record(I phase){ zb saved>=8||phase<cutoffs[saved])G; archive[saved xd best; } qn F maxWord=57; struct Word{I price;F x,len,phase;}; qg higher(X Word&a,X Word&b){ zb a.price!=b.price)G a.price>b.price; zb a.x!=b.x)G a.x<b.x; G a.len<b.len; } qg adjacent(F x,F y){ G x!=y&&(!x||!y||(!anc xb&&zq zf l,zK l-1)<=zi zf r,zK r-1))); } qe evaluate(X F*s,I stop){ F nc zj fill(which,which+n xl-1); F len[3]={}; xt zb which zc<0){ zb nc>=2){++other;G;} F at=i; do{which[at]=nc;pos[at]=len[nc];co[len[nc]xd at;at=s[at];}qb(at!=i); copy_n(co,len[nc],nc==0?u:v); ++nc; } zb nc==1){ ++one; qt p;copy_n(u,n xl p.a);take(p);G; } ++two; F k=len[0]-1,l=len[1]; fill(diff,diff+l xl 0); F lo xa hi=k; qm forbid=zZ a,F b){ zb a<=b){++diff[a];--diff[b zT;} }; zU){ X F xp=pos zh; zb which zh==0)zH{ zb which zt==0 zS pos zt>=xp)G;} else hi z1 hi,xp-1); } else zH{ zb which zt==0)lo=zq lo,pos zt); else{X F yp=pos zt;
zb yp<xp)forbid(yp xl xp); else{forbid(0,xp);forbid(yp xl l-1 zs } } } zb lo>hi)G; F lb=k,hb zj xr<=k zg{ zy u zc zG i<zf l||i>zf r)lb z1 lb,i-1); zb i+l<zf l||i+l>zf r)hb=zq hb,i); } lo=zq lo,hb);hi z1 hi,lb xu lo>hi)G; ll O z3,P z3; ll cost1=Cbase,cost2 xa o2 xa p2 zj Edge base{Q,0},ring{0,0}; xr<=k zg{ X zy u zc;cost1+=O[i z2*zf p; O zc=O[i z2+zf o;P zc=P[i z2+zf p; base=base+E[u[i z2]zh; } u[k zT zj zD l zg{ X zy v zc;cost2+=o2*zf p;o2+=zf o;p2+=zf p;ring=ring+E zh[s zh]; }  F vmax[2*N],vmin[2*N],h1 xa t1 xa h2 xa t2 zj qm lower=zZ t){G V[v[t%l]].l-t;}; qm upper=zZ t){G V[v[t%l]].r-t;}; qm put=zZ q){ qb(t1>h1&&lower(vmax[t1 z2)<=lower(q))--t1; qb(t2>h2&&upper(vmin[t2 z2)>=upper(q))--t2; vmax[t1 xd q;vmin[t2 xd q; }; zD l zg put(i); F dt xa bi=-1,bj=-1;I good=qi+1e-13; za t zj t<l zk t){ zb!(t&7)&&zp>=stop xi X zy v zQ,y=v[t?t-1:l z2;dt+=diff zQ; zb dt==0){ X F a=zq lo,lower(vmax[h1])+t-1),b z1 hi,upper(vmin[h2])+t-1); X Edge add=base+ring-E zt zh; zI=a;j<=b zL{ X ll fee=cost1+cost2+O zn*p2+o2*(P zP-P zn); zb fee>B)J; ++legal2; X Edge g=add-E[u zn][u[j zT]+E[u zn]zh+E zt[u[j zT]; X I rank=score(g.g,g.e,fee); zb rank>good){good=rank;bi=t;bj=j;} } } cost2+=(o2-zf o)*zf p-ll(zf o)*(p2-zf p); zb vmax[h1]==t)++h1 zG vmin[h2]==t)++h2; put(t+l); } zb bi>=0){ qt p;copy_n(u xl bj,p.a+1); za t zj t<l zk t)p.a[bj+1+t]=v[(bi+t)%l]; copy_n(u+bj xl k-bj,p.a+bj+l+1); take(p); } } qe combine(X qt&a,X qt&b,I stop){ F an zl bn zl ap zl f zl sz z3,q zl sc z3;
qg seen z3;qh<F>proper; xt{ an[a zR]=i<n?a.a[i zT:0;bn[b zR]=i<n?b.a[i zT:0;ap[an[a zR]]=a zR; } F qr zj X I rho=z4 zq 1,best.g);X qm val=zZ x,F y){qm g=E xb;G g.g-rho*g.e;}; za x zj x ze x)f zh=ap[bn zh],qr+=f zh!=x; zb qr<4)G; qh<Word>hints;F s zm;  za x zj x ze x)zb f zh!=x&&!seen zh){ F y=x,h zj do{seen zt=zA q[h xd y;y=f zt;}qb(y!=x); zb h>1)proper zu x),sz zh=h; zb h<4)J; zF<h zL{ zb!(j&7)&&zp>=stop xi X F w=q zn;F p=w; I gain=0.,local=-1e99;Word bestWord{}; za d=2;d<=zi maxWord,h-1)zk d){ gain+=val(p,bn[p])-val(p,an[p]);p=f[p]; zb d<=2||!adjacent(p,an[w]))J; I price=gain+val(p,an[w])-val(p,an[p]); zb price>local){local=price;bestWord={price,w,d,j};} } zb bestWord.len)hints zu bestWord); } } zb proper zB>1){ sort(proper zV,proper.qo(),zZ x,F y){G sz zh<sz zt;}); za x:proper)zb zp<stop){ copy_n(an,n xl s);F p=x; do{s[p]=bn[p];p=f[p];}qb(p!=x); evaluate(s,stop); } } sort(hints zV,hints.qo(),higher); F cap zj for(X qm&w:hints){ zb cap>=52||zp>=stop xi zb sc[w.x])J;sc[w.x]zz zb w.phase%5==0)sc[f[w.x]]zz copy_n(an,n xl s);zy w.x; xs<w.len zL{s zh=bn zh;x=f zh;} s zh=an[w.x]zk words zk cap;evaluate(s,stop); } } qg run(I stop){ X I mark=qi,t0=zp zk rounds; zb n<8||!saved zo qt base=best; donor(zi stop,t0+.011)); X I os z1 stop,t0+.022); zD 3&&zp<os zg{ zb overrank zc<=-1e90)J; ++triedOver; combine(base,over zc,os); zb zp<os&&zO c<base.c&&zO c<=B)combine(over zc,cheap,os); } za k=saved-1;k>=0&&zp<stop;--k){ X I left=stop-zp; X I sub=zp+left/zi k xl 3);
combine(base,archive zP,sub); zb k==2&&zp+.003<stop)combine(archive zP,base,zi stop,zp+.009)); } spent+=zp-t0; G qi>mark+1e-13; } qe report(){ fprintf(stderr,"ALT used %.7f round %d archives %d words %lld 1c %lld 2c %lld multi %lld fullcheck %lld legal2 %lld gains %lld\n",spent,rounds,saved,words,one,two,other,checks,legal2,strict); fprintf(stderr,"ALT_OVER %d attempts %d\n",storedOver,triedOver); } }

qe chained(I qo zS zp>=qo)G;zW initW zv Learn::init zv zD 4096 zg{noise zc=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zs I start=zp,blockT=heat*M;xt xq; F accepted xa attempt zj ll improves xa turn xa stuck xa same xa stamp zj I now=start;qb(true){ zb(chains&15)==0||qq-stamp>=250000){now=zp;stamp=qq;}zb now>=qo)G; I progress=(now-start)/(qo-start);Flux::capture(progress);Alt::record(progress);I ticks[]={.62,.90,.033,.043};F stage=Alt::rounds; zb stage<2&&progress>=ticks[stage]){ qg won=Alt::run(zi qo-.005,now+ticks[stage+2])); zb won){zW xt xq;} now=zp zG now>=qo)G;progress=(now-start)/(qo-start); } zb Flux::rounds&&progress>=Flux::late){ qt current=qc;I old=qi;Loom::run(qo);Flux::final(qo);qc=qi>old+1e-12?best:current;reset zv xt xq;Flux::rounds zj now=zp zG now>=qo)G; progress=(now-start)/(qo-start zs Repair r{};r.qk=xc n+1);F tour=(ctrl&2)?xc tourMax):3; zF<tour zL{F d=xc n+1);qm w=[](F k){G W[zr k]][zr k zT];}zG w(d)<w(r.qk))r.qk=d; }++chains;F lo=n,hi zj F depth=(ctrl&2)?dmin+xc dband):4+xc 14);Move trail[64]; xg Book book;copy_n(xg quota,2,xg balance);qm forbid=zZ e){ zy zr e],y=zr e zT;F*p=&W xb;book.mark(*p,-xg S*(1+xg now)zs; I T=(ctrl&1)?blockT:M*(heat*(1.-progress)+.006*progress);qt keep,origin=qc; I orig=qc.ql(),record=qi;I kbest=-1e100;F qr zj xh Pending reroute{}; Pend::Hold wait{},saved{};qg switched=R,armed=R,had=R,waiting=R,contains=R;
qg visited=R,pickedBackup=R;za k zj k<depth zk k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=M*gumb*(1.-roll*progress)*uni zv r.coeff=qc.g*invB;xg now=k;r.prepare(wait,k+2<depth,k);r.scan zv zb k&&rescueMode&&trail[k z2.b==trail[k z2.c&&xg balance[0]&&xc 100)<rescueProb){qm p=&trail[k z2; zb rescueMode>1){cross<1>(r,p);cross<-1>(r,p zs else zb rng()&1)cross<1>(r,p);else cross<-1>(r,p zs zb xc 100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zG k)Site::note(r.qk,r.highest); zb zx valid){using Y Recourse zk offered;I continuation=zx paid+zq 0.,r.highest); qg back=continuation+margin*M<zx alt+Site::bonus(zx otherPivot xu mode==2)back=back&&k<=2; zb mode==3)back=back&&progress>.42 zG back){ ++rewound;zx reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=zA r.move=zx other;r.next=zx otherPivot;r.highest=zx alt;r.second=-1.e100 zk zx qa;} zx valid=R;}zb r.highest<-1e10 xi I qp=qc.ql zv F oldSize=book.used;xg now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail zP=q;q.eval zv forbid(q.a);forbid(q.b);forbid(q.d xu q.b!=q.c)forbid(q.c);lo z1 lo,q.a);hi=zq hi,q.d);q.apply()zk steps; qm update=zZ i z7&w=W zX[zr i zT];book.post(w);oldW zX=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c xu q.b!=q.c)update(q.a+q.d-q.b);retain zv r.qk=r.next; zb(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qk);I val=qc.ql zv Learn::sample(r.qk,val);
zb val>kbest){keep=qc;kbest=val;qr=k+1;pickedBackup=visited;contains=switched zG visited)++xh won;} zb xh mode&&zx qa<xh maxBack&&r.highest-r.second<xh spread*M&&k+1<depth){ I paid=(val-qp)*price zG paid<r.second-xh trigger*M){ zx original=q;zx other=r.backup;zx base=oldSize;zx paid=paid;zx otherPivot=r.alternate; zx alt=r.second-xh faith*r.temp*3.;zx valid=zA}} zb(steps&63)==0||qq-stamp>=250000){now=zp;stamp=qq zG now>=qo xi}zb ctrl&4){ I residual=(val-orig)*price-zi 0,W[zr r.qk]][zr r.qk zT]); zb(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zv zb residual<-(cut*M+branchTax*T)&&!zx valid)qj zC book.undo zv zb Learn::qa)Learn::finish(Learn::qa>=depth)zk attempt; zb qr&&kbest>orig+T/price*logt[rng()&65535]){qc=keep zG kbest!=orig){++accepted;turn+=qr;}else++same; zb qi>record){++improves zG contains)++Pend::records zG pickedBackup)++xh descended zC else{++stuck; qc=origin;}zb(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-progress,coolPow)+targetEnd; blockT=clamp(blockT*exp(speed*(target-I(accepted)/attempt)),.004*M,tmax*M);accepted=attempt zj} zb(ctrl&8)&&qc.ql()<qi-24.*T/price){qc=best;lo zj hi=n;}zb hi>lo zS(hi-lo)*12>n)reset zv else rebuild(lo xl hi);zE=lo;i<=hi zg xq;}Learn::sync(zs}Y Fray{ using Y Flux;F task zl bound zl slack zl first zm zl ht[CAP*8];ll must zl passes,states,arcs,trims; Mask by zm;struct Pick{ll ql;U hash;F parent,k;}choices[CAP*2];F cutoff(F t,X Mask&rest z7 d=t-1;
for(;;z7 b=first zQ[d],unselected zj zD 8 zg unselected+=__builtin_popcountll(rest zR&by[b]zR); F qa=t-1-(b-slack[b])+unselected zG qa==slack[b])G b zG qa<0||qa>=d)G 0;d=qa zC qg solve(I qo,F cap,qg backwards,ll ceiling){++passes;Group*active=GA,*next=GB; Group&root=active[0];root={};F rank zl l zl o zl p zl freq z3;xo{task zc=i; o zc=backwards?z8 p:z8 o;p zc=backwards?z8 o:z8 p;}sort(task xl task+n xl zZ x,F y){ F z=o zh*p zt-o zt*p zh;G z?z<0:x<y;});xt{cnt zc zj need zc={};release zc={};by zc={};} U total xa seed0=479811351;ll low=Cbase;op[0]zj xo{zy task zc;rank zh=i; bound zc=backwards?n+1-zf l:zf r;l zc=backwards?n+1-zf r:zf l; ++freq[bound zc];release[l zc]xe i);by[bound zc]xe i xu!(i&31))root.pre[i/32]=total; op zc=(U(p zh)<<32)+o zh;low+=ll(F(total))*p zh;total+=op zc;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zc=seed0;root z5 xe i);root.hash^=token zc;}xo{zy task zc;must zc zj xs<i zL{F y=task zn zG bound zc<=l zn||(backwards?anc xb:desc xb)) must zc+=o zh*p zt-o zt*p zh;}low+=must zc;X qm&prev=backwards?zf suc:zf pre; zb prev.empty())root.ready xe i);za y:prev){ F j=rank zt zG!need zc z6 j)){need zc xe j);succ zn[cnt zn xd i zC freq zc+=freq[i z2;slack zc=i-freq zc; zF<8 zL{release zc.a zn|=release[i z2.a zn;by zc.a zn|=by[i z2.a zn zC zb low>ceiling zo za t=n;t;--t)za d zj d ze d)first zQ[d]=slack zQ<=d?t:first[t zT[d]; zF<=n/8 zL za k zz k<256 zk k z7 i=j*8+zM k);table zn zP=table zn[k&(k-1)]+(i<=n?op zc:0 zs
F qa=1,sz=8;qb(sz<8*cap)sz*=2;xn 0].dc=low;zJ zb xf F num zj ll worst=ceiling;memset(ht,0,sz*sizeof(F));qm prune=[&](){++trims; nth_element(choices,choices+cap,choices+num,[](X Pick&a,X Pick&b){ G a.ql==b.ql?a.hash<b.hash:a.ql<b.ql;});worst=choices[cap].ql;num=cap;memset(ht,0,sz*sizeof(F)); zF<num zL{F u=choices zn.hash&(sz-1);qb(ht z9)u=(u+1)&(sz-1);ht z9=j+1 zC;za g zj g<qa zk g){ zb!(g&63)&&xf qm&z=active[g];F b=cutoff(t,z z5)zk states;zD 8 zg{ U mask=z.ready zR&release zQ zR&by[b]zR;qb(mask z7 k=i*64+qf(mask);mask&=mask-1 zk arcs; U a=qp(z,k);ll extra=ll(F(op zP))*F(a>>32)-ll(F(a))*F(op zP>>32)-must zP; ll v=xn g].dc+extra zG v>worst)J;U hash=z.hash^token zP;F u=hash&(sz-1);qb(ht z9){ qm&old=choices[ht z9 z2 zG old.hash==hash){Mask x=z z5,y=active[old.parent]z5;x.del(k);y.del(old.k); zb!memcmp(&x,&y xk x)xi}u=(u+1)&(sz-1 zs zb!ht z9){ht z9=++num;choices[num z2={v,hash,g,k};} else zb v<choices[ht z9 z2.ql)choices[ht z9 z2={v,hash,g,k}zG num==cap*2)prune(zs}}zb!num zo zb num>cap)prune zv qa=num;zF<num zL{qm u=choices zn;F k=u.k; links zQ zn=(u.parent<<9)|k;live zn.dc=u.ql; qm&y=next zn;y=active[u.parent];y.hash=u.hash;y z5.del(k);y.ready.del(k);za d zj d<cnt zP zk d){ F v=succ zP[d]zG!y z5.intersects(need[v]))y.ready xe v zs za d=(k>>5)+1;d<=n/32 zk d)y.pre[d]-=op zP;} swap(active,next zs qt q=qc;zE=n,h zj i;--i z7 z=links zc[h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;} q.assess zv zb q.c!=xn 0].dc||q.c>ceiling zo qg seen z3;xo{
zy q zR zG!x||x>n||seen zh||zf l>i||zf r<i zo zH zb!seen zt zo seen zh=zA}qc=q;retain zv G zA}qe find(I qo){za cap:{128,1024,4096})za r zj r<2 zk r){ zb feasible||zp>=qo)G;solve(qo,cap,r,cap==128?zO c:B zs}}Y Peel{using Y Flux; qg pilot(X qh<F>&p,F*qp,F*after,I qo,qt&res){qn F Q=11; F n0=p zB,q xa l[Q]={},a[Q]zl o[Q]z3,band z3,slot z3,need0 zm[Q]={};U weight[Q],prod zz{ using Y Cup;xr<=n0;i++){owner zc=nxt zc=degree zc zj zI=i+1;j<=n0;j++)zb desc[zO a[p[i z2]][zO a[p[j z2]])target zc[degree zc xd j;} zE=n0;i;--i)++stamp,augment(i);xr<=n0;i++)zb owner zc)nxt[owner zc]=i; xr<=n0;i++)zb!owner zc zS q==Q zo zI=i;j;j=nxt zn z7 y=zO a[p[j z2]; o[q][l[q]zT=o[q][l[q]]+zK o;a[q][l[q]xd y;}q++zC F first z3,low zl high zm;za k zj k<n0;k++){ zb k)band zP=band[k z2+(p zP!=p[k z2+1 xu k&&band zP!=band[k z2)first[band zP]=k;slot[band zP]=k; zy zO a[p zP];low zh zj high zh=n0-1;qb(low zh<n0&&!cand[low zh]z6 x))low zh++; qb(high zh>=0&&!cand[high zh]z6 x))high zh--;}zb q<2 zo F m=band[n0 z2,D xa off[Q][Q]; zD q;i++){weight zc=prod zG prod>(~U(0))/(l zc+1)zo prod*=l zc+1; zF<i;j++)off zY=D,D+=(l zc+1)*(l zn+1); za k:p)za y zj y<l zc;y++)zb anc[zO a zP][a zc zt])need0[zO a zP]zc=y+1;}X ll INF=1LL<<60; zb ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zo F base[Q],span zj zD q;i++)base zc=span,span+=l zc+1;qh<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost zB); ll tilt z3;qm pos=zZ b,F i,F s,F j){G((b*span+base zc+s)*q+j zs; qm step=zZ k,F i,F s,F j,F t z7 y=a zc[s];qm&x=V zt;
qg fail=need0 zt zn>t||zq{s+t,low zt,first[band zP]})>zi{s+t+n0-l zc-l zn,high zt,k}); G 4000000000LL*fail+ll(o zc[s]+qp zP+(q-1)*o zn zQ)*x.p+ll(after zP)*x.o;};za b zj b<m;b++){ F v=slot[b];F gp=after[v]-after[v zT,go=qp[v zT-qp[v];zD q;i++){ll x zj za z zz z<=l zc;z++){ qm&u=V[a zc[z z2];x+=ll(gp)*u.o-ll(go)*u.p;zF<q;j++)zb i!=j)cost[pos(b,i,z,j)]=-x zC}F rounds=m?20:0; za it zj it<=rounds;it++){fill(d zV,d.qo(),INF);fill(f zV,f.qo(),INF);fill(mu zV,mu.qo(),INF); xr<q;i++)zF<i;j++z7 w=l zn xl h=off zY;d[h+D*m+l zc*w+l zn]=f[h]zj za b=m;b>=0;b--)za s=l zc;s>=0;s--)za t=l zn;t>=0;t--z7 r=h+D*b+s*w+t,k=slot[b];ll&v=d[r]; zb b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)]zG s<l zc)v z1 v,d[r+w]+step(k,i,s,j,t)); zb t<l zn)v z1 v,d[r zT+step(k,j,t,i,s)zs zb it<rounds)za b zj b<m;b++)za s zj s<=l zc;s++)za t zj t<=l zn;t++){ F r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i xu s<l zc)f[r+w]z1 f[r+w],f[r]+step(k,i,s,j,t)); zb t<l zn)f[r zT z1 f[r zT,f[r]+step(k,j,t,i,s));ll z=f[r]+cost z9+cost[v];f[r+D]z1 f[r+D],z);z+=d[r+D]-d[h]; mu z9 z1 mu z9,z);mu[v]z1 mu[v],z zs zb xf}za b=m-1;b>=0;b--z7 lim=slot[b]+1; qh<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);zD q;i++)za s zj s<=l zc;s++){ zF<q;j++)zb j!=i)u[base zc+s]-=cost[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]zj za k zj k<q;k++)za y zj y<=lim;y++z7 a=k*W+y,z=(q-k)*W+y zG pref[a]!=INF)za s zj s<=zi l zP,lim-y);s++)
pref[a+W+s]z1 pref[a+W+s],pref[a]+u[base zP+s]xu suf[z]!=INF)za s zj s<=zi l[q-1-k],lim-y);s++) suf[z-W+s]z1 suf[z-W+s],suf[z]+u[base[q-1-k]+s]zs tilt[b]=tilt[b zT+pref[q*W+lim]zG it==rounds)J; zD q;i++)za s zj s<=l zc;s++){ll h=INF; za v zj v+s<=lim;v++)zb pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF) h z1 h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]xu h==INF)J;ll avg=h+u[base zc+s]-pref[q*W+lim]; zF<q;j++)zb i!=j)avg+=mu[pos(b,i,s,j)];zF<q;j++)zb i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu zP)/(m+1);cost zP+=z zG abs(cost zP)>(1LL<<45)zo}}}} qh<ll>().swap(f);qh<ll>().swap(d);qh<ll>cal((n0+1)*D);xr<q;i++)zF<i;j++){ F w=l zn xl h=off zY;za k=n0-1;k>=0;k--z7 b=band zP,hole=slot[b]==k&&b<m; za s=l zc;s>=0;s--)za t=l zn;t>=0;t--z7 r=h+D*k+s*w+t;qm get=zZ x,F y){ G cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL zs;ll z=get(s,t); zb k==s+t+n0-l zc-l zn)z+=4000000000000LL; zb s<l zc&&cand zP z6 a zc[s])&&need0[a zc[s]]zn<=t)z z1 z,get(s xl t)+step(k,i,s,j,t)); zb t<l zn&&cand zP z6 a zn zQ)&&need0[a zn zQ]zc<=s)z z1 z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z zC zb xf}struct Item{ll paid;U key;F last,parent;};qh<Item>row={{0,0,0,-1}}; F ht z1 n0+2,19);qh<F>index(1<<ht);qh<pair<ll,F>>heap={{0,0}};F num zj qb(!heap.empty()){ pop_heap(heap zV,heap.qo());qm[f,g]=heap.back zv heap.pop_back zv zb row[g].last<0)J; row[g].last=~row[g].last zG!(++num&255)&&xf Item qc=row[g];F x[Q],k xa mass zj
zD q;i++)x zc=qc.key/weight zc%(l zc+1),k+=x zc,mass+=o zc[x zc]zG k==n0){res=cheap; qb(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;G zA}zD q;i++)zb x zc<l zc){ F y=a zc[x zc]zG!cand zP z6 y))J;qg ok=zA zF<q;j++)zb x zn<need0 zt zn)ok=R; zb!ok)J;U key=qc.key+weight zc;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qb(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1); ll fee=qc.paid+ll(mass+qp zP)*zK p+ll(after zP)*zK o zG!index[h]zS row zB>=200000){G R;} index[h]=row.size zv row zu{1LL<<60,key,0,0}zs F id=index[h];qm&u=row[id]zG u.last<0||u.paid<=fee)J; u={fee,key,y,g};F z0=k+1==n0?m:band[k zT,h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0]zk x zc; za z zz z<q;z++)zF<z;j++)key0+=cal[h0+off[z]zn+x[z]*(l zn+1)+x zn];--x zc; zb heap zB>=450000 zo heap.emplace_back(-key0,id);push_heap(heap zV,heap.qo()zs}G R;} ll states,arcs;F parts,done;qg leaf(X qh<F>&p,I qo z7 m=p.size zv zb m<=1)G zA F rank zl qp zl after zl lo zl hi zm;Mask all;xo rank[zO a zc]=i; zE:p)all xe zO a zc);U hash xa random=37499816439ULL;zF<m zL{ zy zO a[p zn],l=zf l,r=zf r;need zh={}; zH zb all z6 y))need zh xe y);else l=zq l,rank zt+1); za y:zf suc)zb!all z6 y))r z1 r,rank zt-1); lo zh=l;hi zh=r;za t zj t<m zk t)zb l<=p zQ&&p zQ<=r)cand zQ xe x); random^=random<<13;random^=random>>7;random^=random<<17;token zh=random;hash^=random;}F o xa w zj xo zb!all z6 zO a zc))w+=V[zO a zc].p;zE=1,t=0 zd{zy zO a zc;
zb all z6 x)){qp zQ=o;after[t xd w;}else o+=zf o,w-=zf p;}qt q zG pilot(p,qp,after,qo,q))goto publish;{ Mask dom z3;za z:p z7 y=zO a[z];za h:p){zy zO a[h]; zb y==x||hi zh>hi zt||anc xb||anc zt zh)J;qg ok=zA za a:zK suc)zb all z6 a)&&!desc zh[a]&&lo[a]<=hi zh){ok=R;qj;}zb!ok)J; F a=zK o-zf o,b=zf p-zK p;ll d=ll(zK o)*zf p-ll(zf o)*zK p zG a<0||b<0 zS d<=0||m>96)J; za t zz t<=n&&d>=0 zk t)zb t!=x&&t!=y z7 bottom=all z6 t)?lo zQ:rank zQ,top=all z6 t)?hi zQ:rank zQ; zb top>zq lo zh,lo zt)&&bottom<hi zh) d+=zi 0LL,ll(a)*V zQ.p+ll(b)*V zQ.o zs}zb d>0||(d==0&&x<y))dom zt xe x zs zb xf} struct State{Mask rest;U h;F head;ll val;};qh<State>a,b;qh<qs>trace; static F tab[1<<17];F start zm;a.assign(1,State{all,hash,0,0});trace.clear zv za t zj t<m zk t){ start zQ=trace.size zv zb start zQ>12000000 zo memset(tab,0 xk tab);b.clear zv zF<(F)a zB zL{zb!(++states&63)&&xf qm&u=a zn;Mask ready; za z zj z<8 zk z){U f=u z5.a[z]&cand zQ.a[z];qb(f z7 y=z*64+qf(f);f&=f-1; zb!u z5.intersects(need zt))ready xe y zs}za z zj z<8 zk z){U f=ready.a[z];qb(f){ F y=z*64+qf(f);f&=f-1 zG ready.intersects(dom zt))J zk arcs; ll ql=u.val+ll(u.head+qp zQ)*zK p+ll(after zQ)*zK o;Mask rest=u z5;rest.del(y);U h=u.h^token zt; F id=h&131071;qb(tab[id]){qm&v=b[tab[id]z2 zG h==v.h&&!memcmp(&v z5,&rest xk rest)xi id=(id+1)&131071;}zb!tab[id]zS b zB==65536 zo b zu{rest,h,u.head+zK o,1LL<<61}); tab[id]=b.size zv trace zu 0 zs F k=tab[id]-1 zG ql<b zP.val)b zP.val=ql,trace[start zQ+k]=(j<<9)|y zC}
zb b.empty()zo a.swap(b zs q=cheap; zE=m-1,k zj i>=0;--i){qs h=trace[start zc+k];q.a[p zc]=h&511;k=h>>9 zC publish: q.assess zv F seen z3;xo{zy q zR zG x<1||x>n||seen zh||zf l>i||zf r<i zo zH zb!seen zt zo seen zh zz}zb q.c<zO c){qc=q;retain(zs G zA} qe run(I qo){qh<qh<F>>pending(1);xo pending[0]zu i); qb(!pending.empty()&&zp<qo){qm p=move(pending.back());pending.pop_back zv F m=p zB,a xa b xa best zj zD m zg{F lo=n,hi zj zI=i;j<m zL{qm&v=V[zO a[p zn]];lo z1 lo,v.l);hi=zq hi,v.r); zb i&&lo<=p[i z2)qj zG j+1<m&&hi>=p[j zT)J;F d z1 j+1-i,m-j-1+i xu d>best)best=d,a=i,b=j+1 zC zb best){ pending.emplace_back(p zV+a,p zV+b);p.erase(p zV+a,p zV+b);pending zu move(p)zs else{ ++parts;zF<m zL cand zn={};done+=leaf(p,qo zs}}}Y Trim{F dropped zj qg extra(F x,F y){ G zf r<zK l||(desc zh&anc zt).any(zs qe run(){zU){ dropped+=erase_if(zf suc,zZ y){G extra(x,y zs);erase_if(zf pre,zZ y){G extra(y,x zs zs}} F main(){read zv zO c=1LL<<62;construct(0. xu n>1){zD 65536 zg logt zc=log((i+.5)/65536.); zD 8&&(!feasible||i<2)zg construct(uni()*.25 xu!feasible){Density::compute zv construct(0.,true); zb!feasible){qc=cheap;tiled(LIMIT*.8 zs zb!feasible)Frame::rescue(LIMIT*.81 xu!feasible)Peel::run(LIMIT*.26); zb!feasible)Fray::find(LIMIT*.68 zs qc=cheap;reset zv zb!feasible)anneal(zp,LIMIT,true); zb feasible&&zp+.002<LIMIT){Trim::run zv zW lists(Q+n*85000.);I fr=.09; initSpan zv I now=zp;anneal(now,now+(LIMIT-now)*fr,R);chained(LIMIT zs}qm&res=feasible?best:cheap;
#ifdef TRACE_ALT
Alt::report zv
#endif

xo printf("%d%c",res zR," \n"[i==n]zs
