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
#define A return
#define C int
#define F double
#define G false
#define H continue
#define I edgeScale
#define J const
#define M count
#define R namespace
#define X vector
#define Y bool
#define Z inline
#define qa cur
#define qb Ledger
#define qc __builtin_ctzll
#define qd while
#define qe auto
#define qf break
#define qg pivot
#define qh value
#define qi void
#define qj bestVal
#define qk end
#define ql before
#define qm constexpr
#define qn right
#define qo scanned
#define qp unsigned
#define qq Plan
#define za for(C
#define zb if(
#define zc V[x].
#define zd <=n;++
#define ze [x]
#define zf [i]
#define zg )A G;
#define zh =0;
#define zi ;++
#define zj min(
#define zk [j]
#define zl [N]
#define zm cpu()
#define zn true;
#define zo .size()
#define zp .push_back(
#define zq i=1;i
#define zr qa.a[
#define zs );}
#define zt C x=
#define zu [y]
#define zv ();
#define zw max(
#define zx reroute.
#define zy qa.a
#define zz =1;
#define zA za zq zd i)
#define zB za j zh j
#define zC za i zh i
#define zD ;zb
#define zE za x zz x zd x
#define zF za t zz t zd t){
#define zG za y:zc pre)
#define zH zi i)
#define zI zi j)
#define zJ ;za
#define zK zb!
#define zL V zu.
#define zM __builtin_ctz(
#define zN .begin()
#define zO ){zb
#define zP [t]
#define zQ zl,
#define zR .a zf
#define zS live[
#define zT cheap.
#define zU .000002*
#define zV zm>=qk zg
#define zW zc r
#define zX ze zu
#define zY zl={}
#define zZ owner zf
#define z1 .rest
#define z2 .has(
#define z3 +1]
#define z4 [k]
#define z5 .assess zv
#define z6 ){C
#define z7 za j zz j
#define z8 degree zf
#define z9 V zf.
#define xa =zj
#define xb zc l
#define xc [zy zf]
#define xd .set(
#define xe ++]=
#define xf pick(
#define xg qb::
#define xh feasible)
#define xi Recourse::
#define xj A zn
#define xk >=stop zg
#define xl [&](C
#define xm Cup::
#define xn -1]
#define xo zC zd i)
#define xp oldW xc=W xc[zr i z3]
#define xq )zD
#line 15 "DryDock-guard.cpp"
using R std;using ll=long long;qm C N=508;F LIMIT=4.52; Z F zm{A clock()*(1./CLOCKS_PER_SEC zs R Input{char buf[1<<16];zt 0,y zh Z C next(zO x>=y){x zh y=(C)fread(buf,1,sizeof buf,stdin xq!y)A 0;}A buf[x++];} ll read(Y f=G z6 c=next zv qd(c<=32&&c)c=next zv ll a zh qd(c>='0'&&c<='9'){a=a*10+c-'0';c=next(zs zb f z6 k=1000;a*=k zD c=='.'){c=next zv qd(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next(zs}}A a;}} uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;A(uint32_t)seed;} Z C xf C n){A C((uint64_t(rng())*n)>>32 zs Z F uni(){A(rng()+.5)*0x1p-32;} struct Edge{C g,e;};Z Edge operator+(Edge a,Edge b){A{a.g+b.g,a.e+b.e};} Z Edge operator-(Edge a,Edge b){A{a.g-b.g,a.e-b.e};}struct Node{C l,r,o,p;X<C>pre,suc;}; C n,m;ll B,Cbase;F invB;Node V zl;C Q;Edge E zl zl;C top zQ nt;bitset<N>anc zQ desc zl;C dl zl; struct qq{C a zY;ll c zh C g=0,e zh qi assess(){c=Cbase;g=Q;e zh ll o zh zA{ zt a zf;c+=o*zc p;o+=zc o;Edge s=E[a[i xn]ze;g+=s.g;e+=s.e;}} F qh()J{A(g==0&&n>1?-60.:log((F)zw g,1)))-c*invB-zU e;}}qa,best,cheap; F qj=-1e60;Y feasible=G;qi read(){using Input::read;n=read zv ll L=read zv B=read zv invB=1./B; zA{Q+=read(1);Node&h=V zf;h.o=read zv h.p=read zv Cbase+=L*h.p+read()*h.o;} zA z7 zd j)E zf zk.g=read(1); zA z7 zd j)E zf zk.e=read(1);m=read zv za zq<=m zH{C u=read(),v=read zv V[u].suc zp v);V[v].pre zp u zs C cnt zl; zA{z9 l=read zv z9 r=read zv zK(cnt zf=(C)z9 pre zo))top[nt xe i;}zC<n zH{ zt top zf;xb=zw xb,1+(C)anc ze.M());
za y:zc suc){zL l=zw zL l,xb+1);anc zu|=anc ze;anc zu ze=zn zK--cnt zu)top[nt xe y;}} za i=n-1;i>=0;--i){zt top zf;zW xa zW,n-(C)desc ze.M()); zG{zL r xa zL r,zW-1);desc zu|=desc ze;desc zu ze=zn}++dl[zW];}}qi retain(){ zb qa.c<zT c)cheap=qa zD qa.c<=B){F v=qa.qh zv zb v>qj){feasible=zn best=qa;qj=v;}}} R Density{struct Arc{C u,rev;ll flow;};struct Cut{X<Arc>adj[N+2];C lev[N+2],pos[N+2],q[N+2]; static qm C S=0,T=N;qi add(C x,C y,ll cap){ adj ze zp{y,C(adj zu zo),cap});adj zu zp{x,C(adj ze zo)-1,0}zs Y bfs(){ memset(lev,0,sizeof lev);lev[0]zz q[0]zh C h=0,t zz qd(h<t){zt q[h++]; for(qe&a:adj ze)zb a.flow>0&&!lev[a.u])lev[a.u]=lev ze+1,q[t xe a.u;}A lev[T];}ll push(C x,ll cap){ zb x==T)A cap zJ&k=pos ze;k<(C)adj ze zo zi k){Arc&a=adj ze z4 zD a.flow>0&&lev[a.u]==lev ze+1){ ll z=push(a.u,zj cap,a.flow)xq z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;A z;}}}lev ze zh A 0;}qi run(){ qd(bfs()){memset(pos,0,sizeof pos);qd(push(S,1LL<<60)>0){}}}};Cut net;C mark zQ version;F pr zl; qi split(J X<C>&s){ll O=0,P zh++version; za x:s)O+=zc o,P+=zc p,mark ze=version,net.adj ze.clear zv zb s zo>1){ net.adj[0].clear zv net.adj zl.clear zv za x:s){ll z=zc p*O-zc o*P; zb z>0)net.add(0,x,z);else zb z<0)net.add(x,N,-z);zG zb mark zu==version)net.add(x,y,1LL<<58 zs net.run zv X<C>a,b zJ x:s)(net.lev ze?a:b)zp x); zK a.empty()&&!b.empty()){split(a);split(b);A;}}F f=5.*P/(O+5.*P)zJ x:s)pr ze=f;} qi compute(){X<C>all(n);iota(all zN,all.qk(),1);split(all zs}Y tile(C l,C r,F qk){
C k=r-l+1 zD k<2||k>20 zg C id zY,pr[21]={},ok[21]={};C a[21]; zC<k zH{zt zr l+i];a zf=x;id ze=1<<i;}zC<k zH{ zt a zf;zG pr zf|=id zu;zB<k zI zb l+j>=xb&&l+j<=zW)ok zk|=1<<i;} J C L=1<<k;qm ll inf=1LL<<61;static ll f[1<<20];static C poff[1<<20];static qp char from[1<<20]; fill(f+1,f+L,inf);f[0]zh poff[0]zh za s zh s<L-1 zi s)zb f[s]!=inf zO(s&8191)==0&&zm>qk zg C v=ok[__builtin_popcount(s)]&~s;qd(v z6 j=zM v);v&=v-1 zD pr zk&~s)H; C t=s|(1<<j);Node&h=V[a zk];ll g=f[s]+ll(poff[s])*h.p zD g<f zP){f zP=g;poff zP=poff[s]+h.o;from zP=j;}}} zb f[L xn==inf zg C z=L-1 zJ i=r;i>=l;--i z6 j=from[z];z^=1<<j;zy zf=a zk;}xj} qi tiled(F qk z6 rmax=0,l zz za zq<=n&&zm<qk zH{rmax=zw rmax,V xc.r); zb rmax==i){tile(l,i,qk);l=i+1;}}qa z5 retain(zs R Block{using Bits=bitset<N>;using U=uint64_t; struct Lot{U free[8]{},live zh C next zQ prev zQ high=0,cursor=0,rank zh qi open(){next[0]zz zF next zP=t+1;prev zP=t-1;C q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n z3=n;}qi put(C x){ C q=x>>6;U bits=free[q]&(~U(0)<<(x&63)xq!bits){U mask=live&(~U(0)<<(q+1)xq!mask){high=n+1;A;} q=qc(mask);bits=free[q];}C j=q*64+qc(bits);free[q]^=bits&-bits zD!free[q])live^=U(1)<<q; high=zw high,j xq j<=cursor){--rank zD j==cursor)cursor=prev zk;}next[prev zk]=next zk;prev[next zk]=prev zk;} C start(C d zO d<=0)A 1;qd(rank<d)++rank,cursor=next[cursor];qd(rank>d)--rank,cursor=prev[cursor]; A cursor+1;}};Bits support(J C*jobs,C k zO k<1||k>n)A{};C l=1,r=n+1-k;Bits pin,pre,post;
zC<k zH{zt jobs zf zD pin ze||pre ze)A{};l=zw l,xb-i);r xa r,zW-i xq l>r)A{}; pin xd x);pre|=anc ze;post|=desc ze;}pre&=~pin;post&=~pin zD(pre&post).any())A{};C head zl{},link zl{}; zA zK pin zf zO pre zf)l=zw l,z9 l+1 xq post zf)r xa r,z9 r-k);C d=pre zf?1:z9 r; link zf=head[d];head[d]=i;}zb l>r)A{};Lot p;p.open zv C m=0,delta zl{}zJ b zz b zd b){ za j=head[b];j;j=link zk){p.put(post zk?n+1:V zk.l)zi m;}C h=b-k+1 zD!m||p.high<h)H;
#line 76 "DryDock-guard.cpp"
C lo=p.start(h-m),hi xa b+1,p.high);assert(lo>=1&&lo<=hi)zi delta[lo];--delta[hi z3;}Bits ans;
za t=1,v zh t<=r zi t){v+=delta zP zD!v&&t>=l)ans xd t zs A ans;}}R Frame{qm C K=20; using U=qp;C left zQ qn zQ regret zl zQ order zl[K],pred zl[K],slot zQ drop zl; ll states,arcs,cuts;C width;Y tighten(F qk){zA{zK(i&31)&&zm>qk zg qe support=Block::support(&i,1 xq support.none()zg C a=1,b=n;qd(!support[a])++a; qd(!support[b])--b;left zf=a;qn zf=b;}fill(dl,dl+n+1,0);zA{ z9 l=left zf;z9 r=qn zf zi dl[qn zf];}xj}ll tab[K][2][1024]; Z ll at(C s,C c,C j){A regret[order[s][c]][order[s]zk];}Y solve(F qk){width zh C id zY,base zY,used zh fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);zF zE)zb xb==t z6 h=zM~U(used)xq h==K){width=K+1;A G;} width=zw width,h+1);id ze=h;used|=1<<h zJ j=t;j<=zW zI order zk[h]=x;drop[zW]|=1<<h;} slot zP=used;used^=drop zP;}zb zm>qk||!width zg ll lower=Cbase;zA z7<i zI{ C u=z9 o*V zk.p,v=V zk.o*z9 p;C best=(desc zf zk||z9 r<=V zk.l)?u:(desc zk zf||V zk.r<=z9 l)?v:zj u,v); lower+=best;regret zf zk=zw 0,u-best);regret zk zf=zw 0,v-best zs zb lower>B zg J C size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;C frequency[K z3={},total=0,done zh X<C>key(size);zB<size zI key zk=frequency[__builtin_popcount(j)]++;zF done+=__builtin_popcount(drop zP);base zP=total;total+=frequency[t-done];}zb zm>qk zg qm ll inf=1LL<<61;X<qp char>history(total); X<ll>cost[]={X<ll>(size,inf),X<ll>(size,inf)};X<C>zS 2]; cost[0][0]=lower;zS 0]zp 0);zF zb zm>qk zg C a=(t-1)&1,b=1-a;zS b].clear zv ll constant[K]zJ h zh h<width zi h)zb slot zP>>h&1){zt order zP[h],q zh
zG zb zL r>=t)q|=1<<id zu;pred zP[h]=q;ll z zh z7 zd j)zb V zk.r>=t)z+=regret ze zk; constant[h]=z zJ j zz j<lo zI tab[h][0]zk=tab[h][0][j&(j-1)]+at(t,h,zM j)); z7<hi zI tab[h][1]zk=tab[h][1][j&(j-1)]+at(t,h,bits+zM j)zs za s:zS a]){ zK(++states&8191)&&zm>qk zg ll qh=cost[a][s];cost[a][s]=inf; C choices=slot zP&~s,must=choices&drop zP zD must zO must&(must-1))H;choices=must;}qd(choices){ C h=zM choices);choices&=choices-1 zD pred zP[h]&~s)H;C next=(s|(1<<h))&~drop zP zi arcs; ll v=qh+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits]zD v>B){++cuts;H;}zb v>=cost[b][next])H; zb cost[b][next]==inf)zS b]zp next);cost[b][next]=v;history[base zP+key[next]]=h;}} zb zS b].empty()zg}qq q=qa;C s zh za i=n;i;--i z6 h=history[base zf+key[s]]; q zR=order zf[h];s=(s|drop zf)^(1<<h zs q z5 zb s||q.c!=cost[n&1][0]||q.c>B zg C rank zY; zA{zt q zR zD!x||x>n||rank ze||xb>i||zW<i zg zG zK rank zu zg rank ze=i;}qa=q;retain zv xj}qi rescue(F qk){ zK tighten(qk))A;qa=cheap;tiled(qk xq!xh solve(qk zs}F priority zl; qi construct(F noise,Y iso=G z6 cnt zQ rem zY;F pri zl;ll O zQ P zl zJ i=n-1;i>=0;--i){ zt top zf;O ze=zc o;P ze=zc p;cnt ze=zc pre zo;qe&s=zc suc; zb s zo>1)sort(s zN,s.qk(),xl i,C j){A O zf*P zk<O zk*P zf;}); za y:s)zb zL pre zo==1&&O ze*P zu>O zu*P ze){O ze+=O zu;P ze+=P zu;} priority ze=pri ze=5.*P ze/(O ze+5.*P ze)+noise*(uni()-.5 xq iso)pri ze=Density::pr ze+noise*(uni()-.5);rem ze=dl ze;}
zF C limit=t,q zh qd(limit<n&&(q+=rem[limit])<limit-t+1)++limit;F key=-1.e80;C x zh z7 zd j)zK cnt zk&&V zk.l<=t&&V zk.r<=limit&&pri zk>key){x=j;key=pri zk;}
#line 117 "DryDock-guard.cpp"
assert(x);zr t]=x;cnt ze=-1;--rem[zW]zJ y:zc suc)--cnt zu;}qa z5 retain(zs
C ix zQ po zQ pp zQ leftEnd zQ rightEnd zl;C sl zQ sr zl;Edge lost zl;C tmp zl;Z C le(C x){ C v=leftEnd ze zD v)A v;v=xb;zG v=zw v,ix zu+1);A leftEnd ze=v;}Z C ri(C x){ C v=rightEnd ze zD v)A v;v=zW zJ y:zc suc)v xa v,ix zu-1);A rightEnd ze=v;} Z qi rebuild(C l,C r,Y reset=G z6*a=zy zJ i=l;i<=r zH{ zt a zf;Node&h=V ze;ix ze=i;po zf=po[i xn+h.o;pp zf=pp[i xn+h.p;sl zf=i-h.l;sr zf=h.r-i;lost[i xn=E[a[i xn]ze; zK reset){za u:h.pre)rightEnd[u]zh za u:h.suc)leftEnd[u]zh}}lost[r]=E[a[r]][a[r z3];}qi reset(){ memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true zs Z Y shift(C b,C c,C d){zK d)xj C*z=d>0?sr:sl;C h=abs(d); za j=b+1;j<=c zI zb z zk<h zg xj}Z Y fwd(C a,C b,C d){ zb b==a+1)A ri(zr b])>=d zJ i=b;i>a;--i zO sr zf<d-b zg za j:V xc.suc)zb ix zk>b&&ix zk<=d zg}xj}Z Y rev(C a,C c,C d){ zb c+1==d)A le(zr d])<=a+1 zJ i=c+1;i<=d zH{zb sl zf<c-a zg za j:V xc.pre)zb ix zk>a&&ix zk<=c zg}xj}struct Move{C a,b,c,d;ll dc;Edge dx; Z Y ok()J{zb b==c zO b-a<=d-c)A fwd(a,b,d)&&shift(c,d,a-b);A rev(a,c,d)&&shift(a,b,d-c zs A fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zs Z qi eval(z6*p=zy zD b==c){ dx=E[p[a]][p[b z3]+E[p[b]][p[d z3]+E[p[d]][p[a z3]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zs else{ dx=E[p[a]][p[c z3]+E[p[d]][p[b z3]+E[p[c]][p[a z3]+E[p[b]][p[d z3]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zs}Z qi apply(z6*p=zy;zt b-a,y=c-b,z=d-c; zK y zO x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4 zs else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4 zs}else zb x==z){ za zq<=x zH swap(p[a+i],p[c+i]zs else{ memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4); memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4 zs qa.g+=dx.g;qa.e+=dx.e;qa.c+=dc zD y&&x==z){ C u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v zJ k=b+1;k<=c zi k){po z4+=u;pp z4+=v;}rebuild(c+1,d); }else rebuild(a+1,d zs};F I zz C topK zQ nbr zl zl;qi lists(F price){F s=0,s2 zh C M zh zA{qe h=xl j){A E zf zk.g-price*zU E zf zk.e;};C t zh z7 zd j)zb i!=j&&!anc zf zk&&z9 l+1<=V zk.r&&V zk.l<=z9 r+1){ zb desc zf zk&&(desc zf&anc zk).any())H;nbr zf[t xe j;s+=h(j);s2+=h(j)*h(j)zi M;} sort(nbr zf,nbr zf+t,xl x,C y){A h(x)>h(y zs);topK zf=t;} zb M)I=zw 50.,sqrt(zw 0.,s2/M-(s/M)*(s/M)))zs Z C span(C h z6 t=rng()&7; zb t<2)A h zD t<5)A zj h,12 xq t==5)A zj h,4);A 1+xf h zs Z C length(){A 1+zM(rng()&0x3fff)|0x4000 zs Z Y suggest(Move&u,C kind){ C i=1+xf n),x=zy zf zD kind<4){Y dir=rng()&1;C h=dir?ri(x)-i:i-le(x xq h<1 zg C j=1+xf span(h)xq dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zb kind>=2&&j>1){ zb dir)u.c=u.d-1;else u.b=u.a+1;}}else zb kind<8 zO i==n zg C j=i+1+xf span(n-i));u.a=i-1;u.d=j;
zb kind<6 zO rng()&1)u.c=u.b xa i+length()-1,j-1);else u.b=u.c=zw i,j-length()zs else{ C l=length(),r=(rng()&1)?l:length zv zb l+r>j-i+1 zg u.b=u.a+l;u.c=u.d-r;}}else{ C k=topK ze zD!k zg C v=nbr ze[xf zj k,8+xf 48)))];C j=ix[v]zD i+1==j zg C t=length zv zb i+1<j zO rng()&1){u.a=i;u.b=u.c=j-1;u.d xa n,j+t-1 zs else{u.a=zw 0,i-t);u.b=u.c=i;u.d=j-1;}}else{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zj i-1,j+t-1):zw j,i-t zs}xj}ll tries=0,legal=0,applied zh F logt[65536];qi anneal(F start,F stop,Y cost){zK(stop>start))A; F initial=cost?2.5e8:I*.65;F terminal=cost?4e4:I*.038 zJ batch zh zi batch){ F f=(zm-start)/(stop-start xq!(f<1.))qf;F T=initial*pow(terminal/initial,f)zJ k zh k<4096 zi k){ Move v zi tries zD!suggest(v,xf cost?8:12))||!v.ok())H zi legal;v.eval zv zK cost&&qa.c+v.dc>B)H; F diff=cost?-F(v.dc):v.dx.g-zw qa.g,1000)*(zU v.dx.e+v.dc*invB); zb diff<0&&diff<T*logt[rng()&65535])H;v.apply()zi applied;retain zv zb cost&&xh A;}}} alignas(64)C W zl zQ oldW zl;F price;R Mast{C lo zQ hi zQ k0 zQ delta zl zl;ll y0 zl zl;qi load(){ za x zz x<=n;x++z6 a=0,b zh ll z zh za zq<=n;i++)zb i!=x z6 c=z9 o*zc p,d=zc o*z9 p; zb anc ze zf||z9 r<=xb){++a;}else zK desc ze zf&&zW>z9 l){delta ze[b xe c-d;z+=zw 0,d-c zs} k0 ze=a;lo ze=zw a,xb-1);hi ze xa a+b,zW-1);sort(delta ze,delta ze+b);y0 ze[a]=z; za t zh t<b;t++)y0 ze[a+t z3=y0 ze[a+t]+delta ze zP;}}ll cone(C x,C y){ C a=zw lo ze,lo zu-1),b xa hi ze,hi zu-1 xq a>b)A 1LL<<55;qd(a<b z6 t=(a+b)/2;
zb delta ze[t-k0 ze]+delta zu[t+1-k0 zu]<0)a=t+1;else b=t;} C d=desc zX||zW<=zL l?0:zw 0,zc o*zL p-zL o*zc p);A max<ll>(d,y0 ze[a]+y0 zu[a z3-d zs} C wk zl zl;qi initW(){price=zw qa.g,1);C u zY,v zY;static Y good zl zl; zE)za t zh t<topK ze zi t)good ze[nbr ze zP]=zn za x zh x zd x)za y zh y zd y)W zX=E zX.g-lround(zU price*E zX.e);Mast::load zv za x zz x<=n;x++)zB<topK ze;j++z6 y=nbr ze zk; wk zX=lround(zj I*.47,Mast::cone(x,y)*(price*invB*.22)));W zX-=wk zX;}za it zh it<3 zi it){ zE z6 a zQ t zh za y zz y zd y)zb good zX)a[t xe W zX-v zu; zb t z6 h xa 3,(t-1)/5);nth_element(a,a+h,a+t,greater<C>());u ze=a[h];}}za y zz y zd y z6 a zQ t zh zE)zb good zX)a[t xe W zX-u ze; zb t z6 h xa 3,(t-1)/5);nth_element(a,a+h,a+t,greater<C>());v zu=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n; v[0]=-accumulate(u+1,u+n+1,0)/n zJ x zh x zd x)za y zh y zd y)W zX-=u ze+v zu-wk zX;} alignas(64)float noise[8192];Z F jitter(){uint32_t u=rng(),j=u&4095 zD j==4095)j=4096+((u>>12)&4095); A noise zk;}long long chains,steps,imps,qo;C spanCap[11]zQ maxspan=760,swapprob=97,full zz
#define Ck(a) oldW[p[a]]
qi initSpan(){za h zh h<=10 zi h)zE)spanCap[h]ze=h==10?n:zj n,2+C(maxspan*(.22+h*.17)/x)zs C arcMode=1,arcGate=645,arcHistory=0,arcExact=5;F arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould zh struct Arm{C floor zQ next zQ mid zQ ok zl;}armF,armR;R Pend{C mode=7,span=99,capacity=3; F weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{ C M=0,x[3],y[3];C pos(C j=0)J{A j>=M?-1:ix[x zk];} C debt(C j=0)J{A j>=M?0:zw 0,-W[x zk][y zk]zs F rebate()J{ qe v=xl i){A clamp(debt(i)-minimum*I,0.,ceiling*I zs;A weight*v(0 zs Y apply(J Move&q,C&p z6*a=zy;C r[7],m=0,prev=-1;qe key=xl j){A oldW[a zk];}; zC<M zH{C z=ix[x zf]zD a[z z3==y zf){++held;r[m xe z zD prev<0)prev=z;}else++cut;} Y changed=prev>=0&&key(prev)+margin*I<zj 0,key(p)xq changed){++promoted;p=prev;} r[m xe q.a;r[m xe q.d;r[m xe q.a+q.d-q.b zD q.b!=q.c)r[m xe q.a+q.d-q.c;M zh zC<m zH{ C z=r zf,v=key(z xq z==p||v>=-minimum*I)H;C j=M zD j==capacity&&oldW[x[j xn]<=v)H; zb j==capacity)--j;else++M;qd(j&&oldW[x[j xn]>v){x zk=x[j xn;y zk=y[j xn;--j;}x zk=a[z];y zk=a[z z3 zi enqueued; }A changed;}};}R qb{qm C S=1<<23;C now,quota[2]={51,51},balance[2]; F toll[2]={.30,.08};Z C code(C x){A(S/2-x)>>23;}Z C age(C i){A i!=now;} Z C lift(C&a,C&b,C&c,C&d,C m z6 r=code(m),slot=age(r xq!balance[slot])A-1; zb m==a)a+=r*S;else zb m==b)b+=r*S;else zb m==c)c+=r*S;else d+=r*S;A slot;}struct Entry{C*where,ql;};
struct Book{Entry a[512];C used zh qi mark(C&x,C d){a[used xe{&x,x};x+=d;}qi undo(C b=0){ qd(used>b){qe[p,v]=a[--used];*p=v;}}qi post(C&x zO x<-S/2 z6 r=code(x),k=age(r); mark(x,r*S);mark(balance z4,-1 zs}};}struct Repair{C f[3],g[3],owed;F extra=0.,discount=0.,low,cap;Y active; qi prepare(J Pend::Hold&wait,Y two,C k=0){ owed=wait.M;zC<3 zH{f zf=wait.pos(i);g zf xa 250000,wait.debt(i)zs active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*I;cap=Pend::ceiling*I; extra=beta*zw g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;} Z F add(C a,C b,C c,C d,C x,C y,C z,C t=0 z6 prev[2]={},s zh zC<owed&&s<2 zH{ C h=f zf zD h!=a&&h!=b&&h!=c&&h!=d)prev[s xe g zf;}C j xa x,y),k xa z,t),l=zw j,k),m xa zw x,y),zw z,t)); C one=clamp(-zj j,k),0,250000),two=clamp(-zj l,m),0,250000);C p=zw{two,zj prev[0],one),prev[1]}); A beta*(zw 0,prev[0]-one)+discount*clamp(p-low,0.,cap)zs C qg;F beta,temp,coeff; F highest,second;Move move,backup;C next,alternate;Z qi offer(F h,C a,C b,C c,C d,C nx){ zb h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{ second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}} template<Y reverse>Z qi tryIt(C a,C b,C d){++qo;C*p=zy; zt W[p[a]][p[b z3],y=W[p[b]][p[d z3],z=W[p[d]][p[a z3];C weak xa x,zj y,z)),paid=-1 zD weak<-xg S/2){
C zero zh paid=xg lift(x,y,z,zero,weak);weak xa x,zj y,z)xq paid<0||weak<-xg S/2)A;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]xq qa.c+dc>B)A; F h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*zw-250000,zj 0,weak))-coeff*dc+temp*jitter zv zb paid>=0)h-=xg toll[paid]*I zD active&&h>second-extra)h+=add(a,b,b,d,x,y,z); zb h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b zs template<Y reverse>Z qi doSwap(C i,C j){ ++qo;C*p=zy;zt W[p[i xn][p zk],y=W[p zk][p[i z3];C z=W[p[j xn][p zf],t=W[p zf][p[j z3]; C weak xa zj x,y),zj z,t)),paid=-1 zD weak<-xg S/2){paid=xg lift(x,y,z,t,weak); weak xa zj x,y),zj z,t)xq paid<0||weak<-xg S/2)A;} ll dc=ll(po zk-po zf)*(pp zf-pp[i xn)-ll(po zf-po[i xn)*(pp zk-pp zf) +ll(po zk-po[j xn)*(pp[j xn-pp zf)-ll(po[j xn-po zf)*(pp zk-pp[j xn xq qa.c+dc>B)A; F h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*zw-250000,zj 0,weak))-coeff*dc+temp*jitter zv zb paid>=0)h-=xg toll[paid]*I zD active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zb h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j zs template<C side>Z C flank(Arm&f,J C*limit,C tau){ J zt side>0?qg:n-qg,last=n-x;C*p=zy;C room zQ block zQ stack zQ in zl;C troom=n,flat=n,mid=n; za t zz t<=last zi t z6 i=x+t,j=side>0?i:n+1-i;C a=side>0?i:n-i,b=qg; C tail=side>0?W[p[b]][p[a z3]:W[p[a]][p[b z3];C head=side>0?W[p[a]][p[b z3]:W[p[b]][p[a z3]; f.ok zP=tail-(oldW[p[a]]/2)>=tau;in zP=head-(oldW[p[a]]/2)>=tau;C left=side>0?sl zk:sr zk,qn=side>0?sr zk:sl zk;
room zP=troom xa troom,qn);f.floor zP=flat xa flat,left);C z=left zJ y:(side>0?V[p zk].pre:V[p zk].suc)){ C s=(side>0?ix zu:n+1-ix zu)-x zD s>0)z xa z,s-1);else zb side<0)mid xa mid,-s zs block zP=z; zb side<0)f.mid zP xa mid,flat zs C top=0,take=last+1,next=last+1,M zh C follow zl zJ t=last;t>=1;--t){ f.next zP=next zD f.ok zP)next=t;follow zP=take zD in zP)take=t;}f.next[0]=next zJ t=last-1;t>=1;--t){ zb block[t z3<t)stack[top xe t+1;qd(top&&block[stack[top xn]>=t)--top; C qk xa t+zj room zP,limit zP),top?stack[top xn-1:last);M+=qk-t zD f.ok zP){ zb side>0)za u=t+1;u<=qk zi u)tryIt<G>(qg,qg+t,qg+u); else za u=t+1;u<=qk zi u)tryIt<true>(qg-u,qg-t,qg zs else{ zb side>0)za u=follow zP;u<=qk;u=follow[u])tryIt<G>(qg,qg+t,qg+u); else za u=follow zP;u<=qk;u=follow[u])tryIt<true>(qg-u,qg-t,qg zs}A M;} Z qi filtered(J C*limit z6 tau=C(-I*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll ql=qo;C M=flank<1>(armF,limit,tau);M+=flank<-1>(armR,limit,tau);C cap=n-qg; za t zz t<=qg zi t){cap xa cap,armR.mid zP);qd(cap&&armF.floor[cap]<t)--cap zD!cap)qf; C qk xa limit zP,cap);M+=qk zD armR.ok zP){za u zz u<=qk zi u)tryIt<G>(qg-t,qg,qg+u zs else za u=armF.next[0];u<=qk;u=armF.next[u])tryIt<G>(qg-t,qg,qg+u zs arcHistory=(arcHistory*15+M)/16;arcPairs+=qo-ql;arcWould+=M;}qi scan(){second=highest=-1e100; J C*limit=spanCap[xf 1000)<full?10:xf 10)];J zt qg;C*p=zy zD xf 100)<swapprob){ za i=zw 1,x);i<=zj x+1,n)zH{C l=le(p zf),r=ri(p zf)zJ j=l;j<=r zI{
zb j<i-1 zO ri(p zk)<i)H;doSwap<true>(j,i zs zb j>i+1 zO le(p zk)>i)H;doSwap<G>(i,j zs}}} zb arcMode==2||(arcMode&&arcHistory>=arcGate&&xf 100)>=arcExact)){filtered(limit);A;}ll from=qo;C cap=n; za b=x+1;b<n zi b){cap xa cap,sr[b]xq!cap)qf;C qk xa b+zj cap,limit[b-x]),n); zb le(p[b z3)>x+1)H;tryIt<G>(x,b,b+1)zJ d=b+2;d<=qk zi d zO sl[d]<b-x)qf;Y bad=G; za j:V[p[d]].pre)zb ix zk>x&&ix zk<=b){bad=zn qf;}zb bad)qf;tryIt<G>(x,b,d zs}cap=n; za b=x-1;b>0;--b){cap xa cap,sl[b z3 xq!cap)qf;C beg=zw b-zj cap,limit[x-b]),0 xq ri(p[b])<x)H; tryIt<true>(b-1,b,x)zJ a=b-2;a>=beg;--a zO sr[a z3<x-b)qf;Y bad=G; za j:V[p[a z3].suc)zb ix zk>b&&ix zk<=x){bad=zn qf;}zb bad)qf;tryIt<true>(a,b,x zs}cap=n; za a=x-1;a>=0;--a){cap xa cap,sr[a z3)zJ j:V[p[a z3].suc)zb ix zk>x)cap xa cap,ix zk-x-1 xq!cap)qf; C qk xa n,x+zj cap,limit[x-a]))zJ d=x+1;d<=qk zi d zO sl[d]<x-a)qf;tryIt<G>(a,x,d zs} arcHistory=(15*arcHistory+C(qo-from))/16;}};C widthChord=36,probChord=9,topChord=6; ll chordWins=0,chordReps=0,chordPairs zh C rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<C D>Y cross(Repair&f,J Move*rescue=nullptr){J zt D>0?f.qg:n-f.qg;C*p=zy; qe slot=[](C i){A D>0?i:n+1-i;};qe node=xl i){A p[slot(i)];}; qe price=xl i,C j){A D>0?W[p zf][p[j z3]:W[p[n-j]][p[n-i z3];}; qe rm=[](C i){A D>0?sr zf:sl[n+1-i];};qe lm=[](C i){A D>0?sl zf:sr[n+1-i];}; struct Chord{C a,c,v,w;F key;};Chord list[10];C M zh qe top=xl a,C c){zK rm(a+1))A;
zb D>0?le(p[c z3)>a+1:ri(p[n-c])<n-a)A;C v=price(a,c),w=price(c,a xq rescue z6 weak xa v,w); zb weak>=-xg S/2||xg code(weak)!=xg now||!xg balance[0])A; weak==v?v+=xg now*xg S:w+=xg now*xg S zD zj v,w)<-xg S/2)A; list[M xe{a,c,v,w,0.};A;}zb zj v,w)<-xg S/2)A; F key=v+w-price(a,a)-price(c,c)-f.beta*zj 0,zj v,w))*.83+f.temp*jitter zv zb M==topChord&&key<=list[M xn.key)A;C idx=M<topChord?M++:M-1; qd(idx&&list[idx xn.key<key){list[idx]=list[idx xn;--idx;}list[idx]={a,c,v,w,key};}zD rescue){++ropen; C h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};zB<3 zI za k=j+1;k<3 zi k){ C a=D>0?h zk:n-h z4,c=D>0?h z4:n-h zk zD(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zs}else zb x<n){ za c=x+2;c<n zi c)top(x,c)zJ a zh a<x-1 zi a)top(a,x zs C ml zQ mr zl;Y won=G zJ u zh u<M zi u){ ++chordReps;qe[a,c,v,w,ignore]=list[u];C len=c-a,umax=a,hi=c zJ d=c+1;d<=zj n,c+widthChord)zi d){ zb lm(d)<len)qf;Y bad=G zD d>c+1)za y:(D>0?V[node(d)].pre:V[node(d)].suc)){ C t=slot(ix zu xq t>a&&t<=c){bad=zn qf;}}zb bad)qf;hi=d;}zb hi==c)H;ml[c]=mr[c]=n; za i=c-1;i>a;--i){ml zf xa ml[i z3,lm(i+1));mr zf xa mr[i z3,rm(i+1)zs C lim=n; C ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];C px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; za b=a+1;b<=zj c-1,a+widthChord)zi b){lim xa lim,rm(b)xq!lim)qf; za y:(D>0?V[node(b)].suc:V[node(b)].pre)z6 t=slot(ix zu xq t<=c)umax=zw umax,t zs zb umax>b)H; C qk xa{hi,b+lim,b+len+mr[b]})zJ d=zw c+1,b+len-ml[b]);d<=qk zi d zO b==a+1&&d==c+1)H;
++chordPairs;rpairs+=rescue!=nullptr;C oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];C py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py xq qa.c+dc>B)H;C m=price(b,d),t=price(d,b); C weak xa zj v,w),zj m,t)xq weak<-xg S/2)H; F z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*zw-250000,zj weak,0))+f.temp*jitter zv zb rescue){++rok;z-=xg toll[0]*I;} zb f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t xq z>f.highest){ f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=zn zb D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;} C where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}zb rescue&&won)++rhits;A won;} R Learn{F out zQ in zQ err zh ll samples=0,refreshed zh struct Note{C x,y,w;F qh;}; Note notes[128];C M=0,every=2100,last zh C prior zl zQ blend zz F rho=.039,seen=.1,debt=.25,ridge=.03; qi init(){xo memcpy(prior zf,W zf,sizeof W zf zs qi sample(C k,F qh){ zt zr k],y=zr k z3;notes[M xe{x,y,prior zX,qh};}qi finish(Y truncated){ F future=notes[M xn.qh zJ i=M-1;i>=0;--i){qe[x,y,w,qh]=notes zf zD i+1<M||!truncated){ F gap=(future-qh)*price;F estimate=(-w+out ze+in zu xq estimate>seen*I){ F e=clamp(gap-estimate,-I,I)zi samples;err+=abs(e); out ze=clamp((1.-rho*ridge)*out ze+rho*e,-debt*I,debt*I); in zu=clamp((1.-rho*ridge)*in zu+rho*e,-debt*I,debt*I zs}future=zw future,qh zs M zh}
qi sync(zO steps-last<every)A zi refreshed;last=steps; C x zQ y zl;xo x zf=C(out zf),y zf=C(in zf); xo zB zd j)W zf zk=prior zf zk-x zf-y zk; C*p=zy;xo oldW[p zf]=W[p zf][p[i z3];}}R Flux{ qm C CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{}; qi set(C i){a[i>>6]|=U(1)<<(i&63 zs qi del(C i){a[i>>6]&=~(U(1)<<(i&63)zs Y has(C i)J{A(a[i>>6]>>(i&63))&1;}Y intersects(J Mask&b)J{ U v zh zB<8 zI v|=a zk&b.a zk;A v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;C d,head,alt; Y anchor;};struct Label{ll dc;F val;float rank;C prev,group,k,next;};Group GA[CAP],GB[CAP]; Label pool[ITEM],zS CAP];C links zl[CAP],slot[HASH],items,groups;Mask need zQ release zQ due zQ cand zl; C succ zl zQ cnt zl;U token zQ op zQ table[64][256]; F w zl zQ arc zQ mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Y rev; C rounds=7,sequence zh F mobility=0,freedom=89;F used=0.,late=.862; C beam=640,radius=120,limit=12,preserve zz Z C rk(C x){A rev&&x?n+1-x:x;} ll trials=0,joined=0,scans=0,survive=0,completed=0,wins zh F tangent,gain;qq parent; C atB zQ rankB zQ preB zQ sucB zl;Y weighted=G;F share=.285,shift=0.,bval zl;qi alternate(){shift=0.; zF zt parent.a[rk(t)],k=rk(ix ze);atB zP=k;rankB z4=t;preB z4=atB[t xn;sucB[atB[t xn]=k;} sucB[atB[n]]zh xo{F v=zw mean,w zf[sucB zf]);bval zf=v;shift+=share*(v-arc zf zs} Z F credit(C k,J Mask&r){zt sucB z4;F a=k==n||r z2 k+1)?arc z4:mean; F b=!x||r z2 x)?bval z4:mean;A a+share*(b-a zs Z C diffB(J Group&z,C t,C k){
A z.alt+z z1 z2 atB zP)-(rankB z4<=t zs qi prepare(z6*p=zy; Group&root=GA[0];root={};root.anchor=zn root.head zh zS 0]={0,0.,0.f,0,0,0,-1};groups zz F q=zU zw qa.g,1);coef=zw qa.g,1)*invB;mean=0.;U x=1399123439;xo{ release zf={};due zf={};need zf={};cand zf={};cnt zf zh C u=p[rk(i)]; op zf=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token zf=x;zB zd j){ C v=p[rk(j)];C r=rev?E[v][u].e:E[u][v].e;w zf zk=(rev?W[v][u]:W[u][v])+lround(zU price*r)-q*r; zb w zf zk>=I*gate||j==i+1)cand zf xd j zs arc zf=w zf[i==n?0:i z3;mean+=arc zf;} mean=mean/(n+1)+impair*I;alternate zv zA{C u=p[rk(i)];J Node&h=V[u]; due[rev?n+1-h.l:h.r]xd i);release[zw rev?n+1-h.r:h.l,i-radius)]xd i);J qe&pred=rev?h.suc:h.pre; zb pred.empty())root.ready xd i)zJ v:pred){ C j=rk(ix[v]xq!need zf z2 j)){need zf xd j);succ zk[cnt zk xe i;}}root z1 xd i);root.hash^=token zf;} zS 0].val=shift-credit(0,root z1)zJ t=2;t zd t)za q zh q<8 zi q)release zP.a[q]|=release[t xn.a[q]; U total zh z7 zd j){zK(j&31))root.pre[j/32]=total;total+=op zk;} zB<=n/8 zI za k zz k<256 zi k z6 i=j*8+zM k);table zk z4=table zk[k&(k-1)]+(i<=n?op zf:0 zs }Z U ql(J Group&g,C k z6 i=k>>5,b=i*4;qp r=qp(g z1.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); A g.pre zf+table[b][r&255]+table[b z3[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}R Fare{ F share=.41,cap=1.25;float future zl zl;qi init(){zA{ zt zr rk(i)],r=rev?n+1-xb:zW;ll best zh za t=n;t>=i;--t zO t<r&&!need[t z3 z2 i)){
best+=ll(C(op zf))*C(op[t z3>>32)-ll(C(op zf>>32))*C(op[t z3);best=zw best,0LL zs else best zh future zP zf=float(share*zj cap*I,coef*best)zs}}Z F subtotal(J Group&g,C t,C first){ zb first>t)A 0.;F q=0. zJ i=first>>6;i<=(t>>6)zH{ U bits=g z1 zR zD i==t>>6)bits&=~U(0)>>(63-(t&63)); qd(bits){q+=future zP[64*i+qc(bits)];bits&=bits-1;}}A q;}}Z float trim(){ zb items<=beam)A-1e30f; nth_element(pool,pool+beam,pool+items,[](J Label&a,J Label&b){A a.rank>b.rank;});items=beam; A pool[beam].rank;}Y optimize(F qk){F old=qj;prepare zv Fare::init zv Group*active=GA,*next=GB; zF zb zV items zh float worst=-1e30f zJ g zh g<groups zi g){ zK(g&255)&&zV Group&z=active[g]zi scans;C f=0,mandatory zh zC<8 zH{ U bits=z z1 zR zD!f&&bits)f=i*64+qc(bits);U d=bits&due zP zR zD d){ zb mandatory||(d&(d-1))){mandatory=-1;qf;}mandatory=i*64+qc(d zs}zb mandatory<0)H; zb t-f>radius zO mandatory&&mandatory!=f)H;mandatory=f;}F fare=Fare::subtotal(z,t,f); C d=z.d+z z1 z2 t);qe add=xl k){++trials;C nd=d-(k<=t),bd=diffB(z,t,k xq zj nd,bd)>limit)A; U a=ql(z,k);ll diff=ll(C(op z4))*C(a>>32)-ll(C(a))*C(op z4>>32);F val=-1e100;C sel=-1; za h=z.head;h>=0;h=zS h].next){++joined;F r=zS h].val+w[zS h].k]z4 zD r>val)val=r,sel=h;} val-=coef*diff zD z z1 z2 k-1))val+=(1.-share)*(mean-arc[k xn); C b=preB z4 zD z z1 z2 b))val+=share*(mean-bval[b]xq t==n)val+=w z4[0]-credit(k,z z1); F env=weighted?nd+share*(bd-nd):F(zj nd,bd)); float priority=val+fare-(k<=t?Fare::future zP z4:0.f)+I*env*(gamma+quad*env);
zb preserve&&((k==t&&z.anchor)||(k==atB zP&&!z.alt)))priority=1e30f zD priority<worst)A; pool[items xe{zS sel].dc+diff,val,priority,sel,g,k,nd}zD items==ITEM)worst=trim(zs zD mandatory){ zb z.ready z2 mandatory)&&release zP z2 mandatory))add(mandatory zs else{zC<8 zH{ U bits=z.ready zR&release zP zR zD!bits)H zD gate>-9.){U can zh za h=z.head;h>=0;h=zS h].next)can|=cand[zS h].k]zR zD i==f/64)can|=U(1)<<(f&63);bits&=can;} qd(bits z6 k=i*64+qc(bits);bits&=bits-1;add(k zs}}}zK items zg trim zv survive+=items; zb t==n)qf;memset(slot,0,sizeof slot);groups zh za h zh h<items zi h){qe u=pool[h];C k=u.k; links zP[h]=(u.prev<<9)+k;J Group&z=active[u.group];Mask r=z z1;r.del(k); U hash=z.hash^token z4;C idx=hash&(HASH-1);qd(slot[idx]){qe&old=next[slot[idx]xn; zb old.hash==hash&&!memcmp(&old z1,&r,sizeof r))qf;idx=(idx+1)&(HASH-1 zs zK slot[idx]){ Group&y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y z1=r;y.alt=diffB(z,t,k); y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);zC<cnt z4 zH{ C v=succ z4 zf zD!r.intersects(need[v]))y.ready xd v zs za i=(k>>5)+1;i<=n/32 zH y.pre zf-=op z4;} Group&y=next[slot[idx]xn;u.next=y.head;y.head=h;u.val-=credit(k,r);zS h]=u;}swap(active,next zs ++completed;tangent=-1e90;C at=-1; zC<items zH zb pool zf.val>tangent&&qa.c+pool zf.dc<=B)tangent=pool zf.val,at=i zD at<0 zg qq trial=qa;trial.a[rk(n)]=zr rk(pool[at].k)]; za i=n-1,h=pool[at].prev;i;--i z6 z=links zf[h];trial.a[rk(i)]=zr rk(z&511)];h=z>>9;}trial z5
zb trial.qh()>qj+1e-14){++wins;best=trial;qj=trial.qh zv gain+=100.*(exp(qj)-exp(old))/(Q+100000*(n-1)zs xj}Y recorded=G;qi capture(F progress){ zK recorded&&progress>=.25){parent=best;recorded=zn}}qi final(F qk){F begin=zm; zb begin+.004>=qk)A;qa=best;reset zv mobility=0. zD!recorded)parent=qa;zA{zt zy zf; mobility+=zj i-le(x),120)+zj ri(x)-i,120 zs mobility*=.5/n zD mobility>freedom)A; F stop=begin+(qk-begin)*(mobility>53?.55:.92);F factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1); C base=clamp(C(beam*factor),64,1800),miss zh F pace=0.;zC<rounds zH{F a=zm,left=stop-a; zb left<.004||miss>=3)qf;rev=(i+sequence)&1;qa=best;reset zv weighted=i>=3;beam=base zD i>=2){ beam=clamp(C(base*(.72+uni()*.93)),64,2048);radius=43+xf 137);gate=-.95-.55*uni zv gamma=-.038-.14*uni zv impair=-.095-.215*uni zv quad=-.004-.018*uni(zs zb pace>0 zO left<pace*74)qf; beam xa beam,C(zj 3000.,left*.82/pace))zs F mark=qj zD!optimize(stop))qf;F speed=(zm-a)/beam; pace=pace?.4*pace+.6*speed:speed zD qj>mark+1e-14)miss zh else++miss;}used+=zm-begin;}}R Site{ F qh zQ avg;F bonus(C t){A clamp(.83*qh zP,-.65*I,.65*I zs qi note(C t,F next){F y=zw 0.,next)-zw 0,-W[zr t]][zr t z3]); F a=clamp(y,-2.*I,2.*I);avg+=.0017*(a-avg);qh zP+=.116*(a-avg-qh zP zs}R Recourse{ C mode=1,maxBack=5;F margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; struct Pending{Move original,other;C otherPivot,base,M;F paid,alt;Y valid;
qi reverse(xg Book&book){book.undo(base);C a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zv m.apply zv za i:{a,b,c,d})xp; --Learn::M;}};}C ctrl=7;F heat=.275,gumb=.067,wide=.94;F goal=.47,tmax=.59,targetEnd=.024,cut=.32; F coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;C dmin=9,dband=43,cperiod=40,tourMax=3;R Cup{ qm C K=4;C owner zQ seen zQ stamp,nxt zQ target zl zQ degree zl;C q,task[K]zQ size[K]; Y augment(C i){za k zh k<z8 zi k z6 j=target zf z4 zD seen zk==stamp)H; zK owner zk){owner zk=i;xj}}za k zh k<z8 zi k z6 j=target zf z4 zD seen zk==stamp)H; seen zk=stamp zD augment(owner zk)){owner zk=i;xj}}A G;}Y cover(Y){zA{ zZ=nxt zf=z8 zh za j=i+1;j zd j){ zt zy zf,y=zy zk zD desc zX||zW<=zL l)target zf[z8 xe j;}} za i=n;i;--i){++stamp;augment(i zs q zh zA zb zZ)nxt[zZ]=i;else++q; zb q>K||q<2 zg q zh zA zK zZ){size[q]zh za j=i;j;j=nxt zk)task[q][++size[q]]=zy zk zi q;}xj}}
#undef A
#undef C
#undef F
#undef G
#undef H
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
#include <memory>

#define A return
#define C int
#define F double
#define G false
#define H continue
#define I edgeScale
#define J const
#define M count
#define R namespace
#define X vector
#define Y bool
#define Z inline
#define qa cur
#define qb Ledger
#define qc __builtin_ctzll
#define qd while
#define qe auto
#define qf break
#define qg pivot
#define qh value
#define qi void
#define qj bestVal
#define qk end
#define ql before
#define qm constexpr
#define qn right
#define qo scanned
#define qp unsigned
#define qq Plan
#define za for(C
#define zb if(
#define zc V[x].
#define zd <=n;++
#define ze [x]
#define zf [i]
#define zg )A G;
#define zh =0;
#define zi ;++
#define zj min(
#define zk [j]
#define zl [N]
#define zm cpu()
#define zn true;
#define zo .size()
#define zp .push_back(
#define zq i=1;i
#define zr qa.a[
#define zs );}
#define zt C x=
#define zu [y]
#define zv ();
#define zw max(
#define zx reroute.
#define zy qa.a
#define zz =1;
#define zA za zq zd i)
#define zB za j zh j
#define zC za i zh i
#define zD ;zb
#define zE za x zz x zd x
#define zF za t zz t zd t){
#define zG za y:zc pre)
#define zH zi i)
#define zI zi j)
#define zJ ;za
#define zK zb!
#define zL V zu.
#define zM __builtin_ctz(
#define zN .begin()
#define zO ){zb
#define zP [t]
#define zQ zl,
#define zR .a zf
#define zS live[
#define zT cheap.
#define zU .000002*
#define zV zm>=qk zg
#define zW zc r
#define zX ze zu
#define zY zl={}
#define zZ owner zf
#define z1 .rest
#define z2 .has(
#define z3 +1]
#define z4 [k]
#define z5 .assess zv
#define z6 ){C
#define z7 za j zz j
#define z8 degree zf
#define z9 V zf.
#define xa =zj
#define xb zc l
#define xc [zy zf]
#define xd .set(
#define xe ++]=
#define xf pick(
#define xg qb::
#define xh feasible)
#define xi Recourse::
#define xj A zn
#define xk >=stop zg
#define xl [&](C
#define xm Cup::
#define xn -1]
#define xo zC zd i)
#define xp oldW xc=W xc[zr i z3]
#define xq )zD
#line 418 "DryDock-guard.cpp"
R Cargo{ using U8=qp char; qm ll huge=1LL<<60; C k,Ns,d[4],st[4],w[4]zQ need zl[4],num zQ ch zQ mass[4]zQ dead[4]zl; ll tested,blocked,solved,took,vis,minimum=-1; C status;F elapsed; Y valid(J qq&u){ Y seen zY; zA{zt u zR zD x<1||x>n||seen ze||xb>i||zW<i zg zG zK seen zu zg seen ze=zn} xj } Y adopt(J qq&u){ zK valid(u)zg J F old=qj;qq store=qa;qa=u;retain zv qa=store; zb qj>old+1e-13){++took;xj}A G; }

Y aborted;long long scan; Y assign(C i,F stop){ zb aborted zg zb(++scan&127)==0&&zm>=stop){aborted=zn A G;} za z zh z<xm z8 zi z){ C j=xm target zf[z]zD xm seen zk==xm stamp)H; zK xm owner zk){xm owner zk=i;xj} } za z zh z<xm z8 zi z){ C j=xm target zf[z]zD xm seen zk==xm stamp)H; xm seen zk=xm stamp; zb assign(xm owner zk,stop)){xm owner zk=i;xj} zb aborted zg } A G; } Y cover(F stop){ using R Cup; zA{ zK(i&7)&&zm xk zZ=nxt zf=z8 zh za j=i+1;j zd j){ zt zy zf,y=zy zk; zb desc zX||zW<=zL l)target zf[z8 xe j; } } scan zh aborted=G; za i=n;i;--i){++stamp;assign(i,stop xq aborted zg} q zh zA zb zZ)nxt[zZ]=i;else++q; zb q>4||q<2 zg q zh zA zK zZ){ xm size[q]zh za j=i;j;j=nxt zk)task[q][++xm size[q]]=zy zk; ++q; } xj }

Y setup(F stop){ zK cover(stop)zg k=xm q;Ns zz zB<k zI{ C m=d zk=xm size zk;st zk=Ns; zb Ns>5500000/(m+1)zg Ns*=m+1; za zq<=m zH{zt w zk zf=xm task zk zf;ch ze=j;num ze=i;mass zk zf=mass zk[i xn+zc o;} dead zk[m]=n+1; za i=m;i>0;--i)dead zk[i xn xa dead zk zf,V[w zk zf].r); } zb ll(Ns)*k>16000000 zg zE){fill_n(need ze,k,0);zG need ze[ch zu]=zw need ze[ch zu],num zu zs xj } Y permit(C x,C t,J C*v){ zb t<xb||t>zW zg zB<k zI zb need ze zk>v zk zg xj } Y backward(X<ll>&z,F stop){ C v[4];C slot=n+1,o zh zB<k zI{v zk=d zk;o+=mass zk[v zk];} zb zm+.013 xk z.assign(Ns,huge xq zm xk z.back()zh za s=Ns-2;s>=0;--s){ zK(s&8191)&&zm xk zB<k zI{ zb v zk){--slot;o-=V[w zk[v zk--]].o;qf;} v zk=d zk;slot+=d zk;o+=mass zk[v zk]; } Y good=zn zB<k zI zb dead zk[v zk]<slot){good=G;qf;} zK good)H; ll best=huge; zB<k zI zb v zk<d zk&&z[s+st zk]<huge){ zt w zk[v zk z3; zb permit(x,slot,v))best xa best,z[s+st zk]+ll(o)*zc p); } z[s]=best; } xj } Y cheapest(J X<ll>&z,qq&out){ C v[4]={};ll mass0 zh C i=0,last zh zF C p=-1;F val=-1e100; zB<k zI zb v zk<d zk){ zt w zk[v zk z3; zb z[i+st zk]+mass0*zc p!=z zf||!permit(x,t,v))H; J qe a=E[last]ze;J F key=a.g-zw 1,best.g)*zU a.e; zb key>val){p=j;val=key;} } zb p<0 zg zt w[p][++v[p]];out.a zP=last=x;mass0+=zc o;i+=st[p]; } out z5 A out.c==Cbase+z[0]&&valid(out); } struct Lab{ll c;C g,r;}; Y forward(J X<ll>&z,F price,F ref,F stop){ J F wr=ref*.000002,wc=price*ref*invB; J Lab empty={huge,0,0};X<Lab>a(k,empty),b;a[0]={Cbase,Q,0}; zb zm+.016 xk
X<C>qa{0},next,addr(Ns,-1 xq zm xk X<U8>path(Ns*k,255 xq zm xk za t zh t<n zi t){ zb zm xk next.clear zv b.clear zv za q zh q<(C)qa zo zi q){ zK(q&1023)&&zm xk C s=qa[q],v[4],o=0,last[4]; zB<k zI{v zk=(s/st zk)%(d zk+1);o+=mass zk[v zk];last zk=w zk[v zk];} ++vis; zB<k zI zb v zk<d zk){ J C ns=s+st zk,x=w zk[v zk z3; zb z[ns]>=huge||!permit(x,t+1,v))H; J ll delta=ll(o)*zc p,bound=B-z[ns]-delta; za h zh h<k zi h){ Lab v=a[q*k+h]zD v.c==huge)H; zb v.c>bound){++blocked;H;} zb addr[ns]<0){addr[ns]=next zo;next zp ns);b.resize(b zo+k,empty zs J qe e=E[last[h]]ze;v.c+=delta;v.g+=e.g;v.r+=e.e; qe&p=b[addr[ns]*k+j]; F comp=(v.g-p.g)-wr*(v.r-p.r)-wc*(v.c-p.c); zb p.c==huge||comp>1.e-10||(comp>=-1.e-10&&v.c<p.c)){p=v;path[ns*k+j]=h;} } } } zb next.empty()zg qa.swap(next);a.swap(b); } ++solved; zb qa[0]!=Ns-1||qa zo!=1 zg C h=-1;F val=qj+1.e-13; zB<k zI zb a zk.c<=B){ J qe t=a zk;F z=(t.g==0&&n>1?-60.:log((F)zw 1,t.g)))-t.c*invB-zU t.r; zb z>val){h=j;val=z;} } zb h<0 zg J Lab want=a[h];qq u;C v[4];copy_n(d,k,v); za t=n,s=Ns-1;t;--t){ zb h>=k||!v[h]zg C g=path[s*k+h];s-=st[h];u.a zP=w[h][v[h]--];h=g; } u z5 A u.c==want.c&&u.g==want.g&&u.e==want.r&&adopt(u); } qi run(F stop,Y only=G){ F start=zm zD start+.025>=stop)A;qq hold=qa;qa=best;Y used=setup(stop-.014);qa=hold; zb used&&zm+.004<stop){ ++tested;status zz X<ll>z; zb backward(z,stop-(only?0.:.010))&&z[0]<huge){ minimum=Cbase+z[0];status=2;qq p; zb zm+.008<stop&&cheapest(z,p)&&p.c<=B){ status=3;adopt(p);
for(F price:{1.,2.15,.57,4.25}){ zb zm+.006>=stop)qf; forward(z,price,zw 1,best.g),stop-.003); } } } } elapsed=zm-start; }
#ifdef TRACE_CARGO
qi report(){ fprintf(stderr,"CARGO k %d cells %d status %d min %lld trials %lld paths %lld improved %lld visited %lld hard %lld time %.7f\n",k,Ns,status,minimum,tested,solved,took,vis,blocked,elapsed); }
#endif
} R Dock{Y small(z6 stack[4],c zh zA{ zt best zR,j zh for(;j<c zI{C z=stack zk zD desc[z]ze||V[z].r<=xb)qf;}zb j==c zO c==4 zg stack[c xe x;}}xj}} qi chained(F qk zO zm>=qk)A;qa=best;reset zv initW zv Learn::init zv zC<4096 zH{noise zf=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zs F start=zm,blockT=heat*I;xo xp; C accepted=0,attempt zh ll improves=0,turn=0,stuck=0,same=0,stamp zh F now=start;qd(true){ zb(chains&15)==0||qo-stamp>=250000){now=zm;stamp=qo;}zb now>=qk)A; F progress=(now-start)/(qk-start);Flux::capture(progress xq Flux::rounds&&progress>=Flux::late){ qq current=qa;F old=qj zD zm+.067<qk&&Dock::small())Cargo::run(zj qk-.041,zm+.105));Flux::final(qk);qa=qj>old+1e-12?best:current;reset zv xo xp;Flux::rounds zh now=zm zD now>=qk)A; progress=(now-start)/(qk-start zs Repair r{};r.qg=xf n+1);C tour=(ctrl&2)?xf tourMax):3; zB<tour zI{C d=xf n+1);qe w=[](C k){A W[zr k]][zr k z3];}zD w(d)<w(r.qg))r.qg=d; }++chains;C lo=n,hi zh C depth=(ctrl&2)?dmin+xf dband):4+xf 14);Move trail[64]; xg Book book;copy_n(xg quota,2,xg balance);qe forbid=xl e){ zt zr e],y=zr e z3;C*p=&W zX;book.mark(*p,-xg S*(1+xg now)zs; F T=(ctrl&1)?blockT:I*(heat*(1.-progress)+.006*progress);qq keep,origin=qa; F orig=qa.qh(),record=qj;F kbest=-1e100;C changed zh xi Pending reroute{}; Pend::Hold wait{},saved{};Y switched=G,armed=G,had=G,waiting=G,contains=G; Y visited=G,pickedBackup=G zJ k zh k<depth zi k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=I*gumb*(1.-roll*progress)*uni zv r.coeff=qa.g*invB;xg now=k;r.prepare(wait,k+2<depth,k);r.scan zv zb k&&rescueMode&&trail[k xn.b==trail[k xn.c&&xg balance[0]&&xf 100)<rescueProb){qe p=&trail[k xn; zb rescueMode>1){cross<1>(r,p);cross<-1>(r,p zs else zb rng()&1)cross<1>(r,p);else cross<-1>(r,p zs zb xf 100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zD k)Site::note(r.qg,r.highest); zb zx valid){using R Recourse zi offered;F continuation=zx paid+zw 0.,r.highest); Y back=continuation+margin*I<zx alt+Site::bonus(zx otherPivot xq mode==2)back=back&&k<=2; zb mode==3)back=back&&progress>.42 zD back){ ++rewound;zx reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=zn r.move=zx other;r.next=zx otherPivot;r.highest=zx alt;r.second=-1.e100 zi zx M;} zx valid=G;}zb r.highest<-1e10)qf;F ql=qa.qh zv C oldSize=book.used;xg now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail z4=q;q.eval zv forbid(q.a);forbid(q.b);forbid(q.d xq q.b!=q.c)forbid(q.c);lo xa lo,q.a);hi=zw hi,q.d);q.apply()zi steps; qe update=xl i z6&w=W xc[zr i z3];book.post(w);oldW xc=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c xq q.b!=q.c)update(q.a+q.d-q.b);retain zv r.qg=r.next; zb(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qg);F val=qa.qh zv Learn::sample(r.qg,val); zb val>kbest){keep=qa;kbest=val;changed=k+1;pickedBackup=visited;contains=switched zD visited)++xi won;}
zb xi mode&&zx M<xi maxBack&&r.highest-r.second<xi spread*I&&k+1<depth){ F paid=(val-ql)*price zD paid<r.second-xi trigger*I){ zx original=q;zx other=r.backup;zx base=oldSize;zx paid=paid;zx otherPivot=r.alternate; zx alt=r.second-xi faith*r.temp*3.;zx valid=zn}} zb(steps&63)==0||qo-stamp>=250000){now=zm;stamp=qo zD now>=qk)qf;}zb ctrl&4){ F residual=(val-orig)*price-zj 0,W[zr r.qg]][zr r.qg z3]); zb(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zv zb residual<-(cut*I+branchTax*T)&&!zx valid)qf;}} book.undo zv zb Learn::M)Learn::finish(Learn::M>=depth)zi attempt; zb changed&&kbest>orig+T/price*logt[rng()&65535]){qa=keep zD kbest!=orig){++accepted;turn+=changed;}else++same; zb qj>record){++improves zD contains)++Pend::records zD pickedBackup)++xi descended;}}else{++stuck; qa=origin;}zb(ctrl&1)&&attempt>=cperiod){F target=goal*pow(1.-progress,coolPow)+targetEnd; blockT=clamp(blockT*exp(speed*(target-F(accepted)/attempt)),.004*I,tmax*I);accepted=attempt zh} zb(ctrl&8)&&qa.qh()<qj-24.*T/price){qa=best;lo zh hi=n;}zb hi>lo zO(hi-lo)*12>n)reset zv else rebuild(lo+1,hi)zJ i=lo;i<=hi zH xp;}Learn::sync(zs}R Fray{ using R Flux;C task zQ bound zQ slack zQ first zl zQ ht[CAP*8];ll must zQ passes,states,arcs,trims; Mask by zl;struct Pick{ll qh;U hash;C parent,k;}choices[CAP*2];C cutoff(C t,J Mask&rest z6 d=t-1; for(;;z6 b=first zP[d],unselected zh zC<8 zH unselected+=__builtin_popcountll(rest zR&by[b]zR);
C M=t-1-(b-slack[b])+unselected zD M==slack[b])A b zD M<0||M>=d)A 0;d=M;}} Y solve(F qk,C cap,Y backwards,ll ceiling){++passes;Group*active=GA,*next=GB; Group&root=active[0];root={};C rank zQ l zQ o zQ p zQ freq zY;zA{task zf=i; o zf=backwards?z9 p:z9 o;p zf=backwards?z9 o:z9 p;}sort(task+1,task+n+1,xl x,C y){ C z=o ze*p zu-o zu*p ze;A z?z<0:x<y;});xo{cnt zf zh need zf={};release zf={};by zf={};} U total=0,seed0=479811351;ll low=Cbase;op[0]zh zA{zt task zf;rank ze=i; bound zf=backwards?n+1-xb:zW;l zf=backwards?n+1-zW:xb; ++freq[bound zf];release[l zf]xd i);by[bound zf]xd i xq!(i&31))root.pre[i/32]=total; op zf=(U(p ze)<<32)+o ze;low+=ll(C(total))*p ze;total+=op zf;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zf=seed0;root z1 xd i);root.hash^=token zf;}zA{zt task zf;must zf zh z7<i zI{C y=task zk zD bound zf<=l zk||(backwards?anc zX:desc zX)) must zf+=o ze*p zu-o zu*p ze;}low+=must zf;J qe&prev=backwards?zc suc:zc pre; zb prev.empty())root.ready xd i)zJ y:prev){ C j=rank zu zD!need zf z2 j)){need zf xd j);succ zk[cnt zk xe i;}}freq zf+=freq[i xn;slack zf=i-freq zf; zB<8 zI{release zf.a zk|=release[i xn.a zk;by zf.a zk|=by[i xn.a zk;}}zb low>ceiling zg za t=n;t;--t)za d zh d zd d)first zP[d]=slack zP<=d?t:first[t z3[d]; zB<=n/8 zI za k zz k<256 zi k z6 i=j*8+zM k);table zk z4=table zk[k&(k-1)]+(i<=n?op zf:0 zs C M=1,sz=8;qd(sz<8*cap)sz*=2;zS 0].dc=low;zF zb zV C num zh ll worst=ceiling;memset(ht,0,sz*sizeof(C));qe prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](J Pick&a,J Pick&b){ A a.qh==b.qh?a.hash<b.hash:a.qh<b.qh;});worst=choices[cap].qh;num=cap;memset(ht,0,sz*sizeof(C)); zB<num zI{C u=choices zk.hash&(sz-1);qd(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}}zJ g zh g<M zi g){ zK(g&63)&&zV qe&z=active[g];C b=cutoff(t,z z1)zi states;zC<8 zH{ U mask=z.ready zR&release zP zR&by[b]zR;qd(mask z6 k=i*64+qc(mask);mask&=mask-1 zi arcs; U a=ql(z,k);ll extra=ll(C(op z4))*C(a>>32)-ll(C(a))*C(op z4>>32)-must z4; ll v=zS g].dc+extra zD v>worst)H;U hash=z.hash^token z4;C u=hash&(sz-1);qd(ht[u]){ qe&old=choices[ht[u]xn zD old.hash==hash){Mask x=z z1,y=active[old.parent]z1;x.del(k);y.del(old.k); zK memcmp(&x,&y,sizeof x))qf;}u=(u+1)&(sz-1 zs zK ht[u]){ht[u]=++num;choices[num xn={v,hash,g,k};} else zb v<choices[ht[u]xn.qh)choices[ht[u]xn={v,hash,g,k}zD num==cap*2)prune(zs}}zK num zg zb num>cap)prune zv M=num;zB<num zI{qe u=choices zk;C k=u.k; links zP zk=(u.parent<<9)|k;live zk.dc=u.qh; qe&y=next zk;y=active[u.parent];y.hash=u.hash;y z1.del(k);y.ready.del(k)zJ d zh d<cnt z4 zi d){ C v=succ z4[d]zD!y z1.intersects(need[v]))y.ready xd v zs za d=(k>>5)+1;d<=n/32 zi d)y.pre[d]-=op z4;} swap(active,next zs qq q=qa zJ i=n,h zh i;--i z6 z=links zf[h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;} q z5 zb q.c!=zS 0].dc||q.c>ceiling zg Y seen zY;zA{ zt q zR zD!x||x>n||seen ze||xb>i||zW<i zg zG zK seen zu zg seen ze=zn}qa=q;retain zv xj}qi find(F qk){za cap:{128,1024,4096})za r zh r<2 zi r){
zb feasible||zm>=qk)A;solve(qk,cap,r,cap==128?zT c:B zs}}R Peel{using R Flux; Y pilot(J X<C>&p,C*ql,C*after,F qk,qq&res){qm C Q=11; C n0=p zo,q=0,l[Q]={},a[Q]zQ o[Q]zY,band zY,slot zY,need0 zl[Q]={};U weight[Q],prod zz{ using R Cup zJ zq<=n0;i++){zZ=nxt zf=z8 zh za j=i+1;j<=n0;j++)zb desc[zT a[p[i xn]][zT a[p[j xn]])target zf[z8 xe j;} za i=n0;i;--i)++stamp,augment(i)zJ zq<=n0;i++)zb zZ)nxt[zZ]=i; za zq<=n0;i++)zK zZ zO q==Q zg za j=i;j;j=nxt zk z6 y=zT a[p[j xn]; o[q][l[q]z3=o[q][l[q]]+zL o;a[q][l[q]xe y;}q++;}}C first zY,low zQ high zl zJ k zh k<n0;k++){ zb k)band z4=band[k xn+(p z4!=p[k xn+1 xq k&&band z4!=band[k xn)first[band z4]=k;slot[band z4]=k; zt zT a[p z4];low ze zh high ze=n0-1;qd(low ze<n0&&!cand[low ze]z2 x))low ze++; qd(high ze>=0&&!cand[high ze]z2 x))high ze--;}zb q<2 zg C m=band[n0 xn,D=0,off[Q][Q]; zC<q;i++){weight zf=prod zD prod>(~U(0))/(l zf+1)zg prod*=l zf+1; zB<i;j++)off zf zk=D,D+=(l zf+1)*(l zk+1); za k:p)za y zh y<l zf;y++)zb anc[zT a z4][a zf zu])need0[zT a z4]zf=y+1;}J ll INF=1LL<<60; zb ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zg C base[Q],span zh zC<q;i++)base zf=span,span+=l zf+1;X<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost zo); ll tilt zY;qe pos=xl b,C i,C s,C j){A((b*span+base zf+s)*q+j zs; qe step=xl k,C i,C s,C j,C t z6 y=a zf[s];qe&x=V zu; Y fail=need0 zu zk>t||zw{s+t,low zu,first[band z4]})>zj{s+t+n0-l zf-l zk,high zu,k});
A 4000000000LL*fail+ll(o zf[s]+ql z4+(q-1)*o zk zP)*x.p+ll(after z4)*x.o;}zJ b zh b<m;b++){ C v=slot[b];C gp=after[v]-after[v z3,go=ql[v z3-ql[v];zC<q;i++){ll x zh za z zz z<=l zf;z++){ qe&u=V[a zf[z xn];x+=ll(gp)*u.o-ll(go)*u.p;zB<q;j++)zb i!=j)cost[pos(b,i,z,j)]=-x;}}}C rounds=m?20:0; za it zh it<=rounds;it++){fill(d zN,d.qk(),INF);fill(f zN,f.qk(),INF);fill(mu zN,mu.qk(),INF); za zq<q;i++)zB<i;j++z6 w=l zk+1,h=off zf zk;d[h+D*m+l zf*w+l zk]=f[h]zh za b=m;b>=0;b--)za s=l zf;s>=0;s--)za t=l zk;t>=0;t--z6 r=h+D*b+s*w+t,k=slot[b];ll&v=d[r]; zb b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)]zD s<l zf)v xa v,d[r+w]+step(k,i,s,j,t)); zb t<l zk)v xa v,d[r z3+step(k,j,t,i,s)zs zb it<rounds)za b zh b<m;b++)za s zh s<=l zf;s++)za t zh t<=l zk;t++){ C r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i xq s<l zf)f[r+w]xa f[r+w],f[r]+step(k,i,s,j,t)); zb t<l zk)f[r z3 xa f[r z3,f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]xa f[r+D],z);z+=d[r+D]-d[h]; mu[u]xa mu[u],z);mu[v]xa mu[v],z zs zb zV}za b=m-1;b>=0;b--z6 lim=slot[b]+1; X<ll>u(span),pref((q+1)*(lim+1),INF),suf(pref);zC<q;i++)za s zh s<=l zf;s++){ zB<q;j++)zb j!=i)u[base zf+s]-=cost[pos(b,i,s,j)];}C W=lim+1;pref[0]=suf[q*W]zh za k zh k<q;k++)za y zh y<=lim;y++z6 a=k*W+y,z=(q-k)*W+y zD pref[a]!=INF)za s zh s<=zj l z4,lim-y);s++) pref[a+W+s]xa pref[a+W+s],pref[a]+u[base z4+s]xq suf[z]!=INF)za s zh s<=zj l[q-1-k],lim-y);s++)
suf[z-W+s]xa suf[z-W+s],suf[z]+u[base[q-1-k]+s]zs tilt[b]=tilt[b z3+pref[q*W+lim]zD it==rounds)H; zC<q;i++)za s zh s<=l zf;s++){ll h=INF; za v zh v+s<=lim;v++)zb pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF) h xa h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]xq h==INF)H;ll avg=h+u[base zf+s]-pref[q*W+lim]; zB<q;j++)zb i!=j)avg+=mu[pos(b,i,s,j)];zB<q;j++)zb i!=j){ C k=pos(b,i,s,j);ll z=(avg/q-mu z4)/(m+1);cost z4+=z zD abs(cost z4)>(1LL<<45)zg}}}} X<ll>().swap(f);X<ll>().swap(d);X<ll>cal((n0+1)*D)zJ zq<q;i++)zB<i;j++){ C w=l zk+1,h=off zf zk zJ k=n0-1;k>=0;k--z6 b=band z4,hole=slot[b]==k&&b<m; za s=l zf;s>=0;s--)za t=l zk;t>=0;t--z6 r=h+D*k+s*w+t;qe get=xl x,C y){ A cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL zs;ll z=get(s,t); zb k==s+t+n0-l zf-l zk)z+=4000000000000LL; zb s<l zf&&cand z4 z2 a zf[s])&&need0[a zf[s]]zk<=t)z xa z,get(s+1,t)+step(k,i,s,j,t)); zb t<l zk&&cand z4 z2 a zk zP)&&need0[a zk zP]zf<=s)z xa z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}} zb zV}struct Item{ll paid;U key;C last,parent;};X<Item>row={{0,0,0,-1}}; C ht xa n0+2,19);X<C>index(1<<ht);X<pair<ll,C>>heap={{0,0}};C num zh qd(!heap.empty()){ pop_heap(heap zN,heap.qk());qe[f,g]=heap.back zv heap.pop_back zv zb row[g].last<0)H; row[g].last=~row[g].last zD!(++num&255)&&zV Item qa=row[g];C x[Q],k=0,mass zh zC<q;i++)x zf=qa.key/weight zf%(l zf+1),k+=x zf,mass+=o zf[x zf]zD k==n0){res=cheap; qd(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;xj}zC<q;i++)zb x zf<l zf){
C y=a zf[x zf]zD!cand z4 z2 y))H;Y ok=zn zB<q;j++)zb x zk<need0 zu zk)ok=G; zK ok)H;U key=qa.key+weight zf;C h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qd(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1); ll fee=qa.paid+ll(mass+ql z4)*zL p+ll(after z4)*zL o zD!index[h]zO row zo>=200000){A G;} index[h]=row zo;row zp{1LL<<60,key,0,0}zs C id=index[h];qe&u=row[id]zD u.last<0||u.paid<=fee)H; u={fee,key,y,g};C z0=k+1==n0?m:band[k z3,h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0]zi x zf; za z zz z<q;z++)zB<z;j++)key0+=cal[h0+off[z]zk+x[z]*(l zk+1)+x zk];--x zf; zb heap zo>=450000 zg heap.emplace_back(-key0,id);push_heap(heap zN,heap.qk()zs}A G;} ll states,arcs;C parts,done;Y leaf(J X<C>&p,F qk z6 m=p zo zD m<=1)xj C rank zQ ql zQ after zQ lo zQ hi zl;Mask all;zA rank[cheap zR]=i; za i:p)all xd cheap zR);U hash=0,random=37499816439ULL;zB<m zI{ zt zT a[p zk],l=xb,r=zW;need ze={}; zG zb all z2 y))need ze xd y);else l=zw l,rank zu+1); za y:zc suc)zK all z2 y))r xa r,rank zu-1); lo ze=l;hi ze=r zJ t zh t<m zi t)zb l<=p zP&&p zP<=r)cand zP xd x); random^=random<<13;random^=random>>7;random^=random<<17;token ze=random;hash^=random;}C o=0,w zh zA zK all z2 cheap zR))w+=V[cheap zR].p zJ i=1,t zh i zd i){zt cheap zR; zb all z2 x)){ql zP=o;after[t xe w;}else o+=zc o,w-=zc p;}qq q zD pilot(p,ql,after,qk,q))goto publish;{ Mask dom zY zJ z:p z6 y=zT a[z]zJ h:p){zt zT a[h]; zb y==x||hi ze>hi zu||anc zX||anc zu ze)H;Y ok=zn
za a:zL suc)zb all z2 a)&&!desc ze[a]&&lo[a]<=hi ze){ok=G;qf;}zK ok)H; C a=zL o-zc o,b=zc p-zL p;ll d=ll(zL o)*zc p-ll(zc o)*zL p zD a<0||b<0 zO d<=0||m>96)H; za t zz t<=n&&d>=0 zi t)zb t!=x&&t!=y z6 bottom=all z2 t)?lo zP:rank zP,top=all z2 t)?hi zP:rank zP; zb top>zw lo ze,lo zu)&&bottom<hi ze) d+=zj 0LL,ll(a)*V zP.p+ll(b)*V zP.o zs}zb d>0||(d==0&&x<y))dom zu xd x zs zb zV} struct State{Mask rest;U h;C head;ll val;};X<State>a,b;X<qp>trace; static C tab[1<<17];C start zl;a.assign(1,State{all,hash,0,0});trace.clear zv za t zh t<m zi t){ start zP=trace zo zD start zP>12000000 zg memset(tab,0,sizeof tab);b.clear zv zB<(C)a zo zI{zK(++states&63)&&zV qe&u=a zk;Mask ready; za z zh z<8 zi z){U f=u z1.a[z]&cand zP.a[z];qd(f z6 y=z*64+qc(f);f&=f-1; zK u z1.intersects(need zu))ready xd y zs}za z zh z<8 zi z){U f=ready.a[z];qd(f){ C y=z*64+qc(f);f&=f-1 zD ready.intersects(dom zu))H zi arcs; ll qh=u.val+ll(u.head+ql zP)*zL p+ll(after zP)*zL o;Mask rest=u z1;rest.del(y);U h=u.h^token zu; C id=h&131071;qd(tab[id]){qe&v=b[tab[id]xn zD h==v.h&&!memcmp(&v z1,&rest,sizeof rest))qf; id=(id+1)&131071;}zK tab[id]zO b zo==65536 zg b zp{rest,h,u.head+zL o,1LL<<61}); tab[id]=b zo;trace zp 0 zs C k=tab[id]-1 zD qh<b z4.val)b z4.val=qh,trace[start zP+k]=(j<<9)|y;}}} zb b.empty()zg a.swap(b zs q=cheap; za i=m-1,k zh i>=0;--i){qp h=trace[start zf+k];q.a[p zf]=h&511;k=h>>9;}}publish: q z5 C seen zY;zA{zt q zR zD x<1||x>n||seen ze||xb>i||zW<i zg
zG zK seen zu zg seen ze zz}zb q.c<zT c){qa=q;retain(zs xj} qi run(F qk){X<X<C>>pending(1);zA pending[0]zp i); qd(!pending.empty()&&zm<qk){qe p=move(pending.back());pending.pop_back zv C m=p zo,a=0,b=0,best zh zC<m zH{C lo=n,hi zh za j=i;j<m zI{qe&v=V[zT a[p zk]];lo xa lo,v.l);hi=zw hi,v.r); zb i&&lo<=p[i xn)qf zD j+1<m&&hi>=p[j z3)H;C d xa j+1-i,m-j-1+i xq d>best)best=d,a=i,b=j+1;}}zb best){ pending.emplace_back(p zN+a,p zN+b);p.erase(p zN+a,p zN+b);pending zp move(p)zs else{ ++parts;zB<m zI cand zk={};done+=leaf(p,qk zs}}}R Trim{C dropped zh Y extra(C x,C y){ A zW<zL l||(desc ze&anc zu).any(zs qi run(){zE){ dropped+=erase_if(zc suc,xl y){A extra(x,y zs);erase_if(zc pre,xl y){A extra(y,x zs zs}} R Harbor{ qm C Wd=24; struct S{bitset<N>rem;uint64_t hash;ll floor;C O,P,l,r,a,b,g,e,par,t;F reserve,rank;}; S zS Wd],next[Wd],cand[Wd*16];ll pairLo zl zl;F out zQ in zQ rowRent zQ colRent zl;Y alt;C dualShared,dualCount;uint64_t tag zl;C father zl[Wd],placed zl[Wd];C stages,vis,complete;qq answer;ll checked; F estimate(J S&s,F wt){A s.g-wt*zU s.e-wt*invB*(s.floor-Cbase)+(alt?.73:.43)*s.reserve-75*abs(s.l-s.r zs Y legal(J qq&s){ C p zY;zA{zt s zR zD x<1||x>n||p ze||i<xb||i>zW zg p ze=i;} zE)za y:zc suc)zb p ze>=p zu zg xj } Y run(F qk,Y mode){ alt=mode;zA{in zf=out zf zh tag zf=uint64_t(i)*11995408973635179863ULL;tag zf^=tag zf>>31;tag zf*=3577261047291950181ULL;tag zf^=tag zf>>27;} F wt=zw 100000,n*65000); S q{};q.floor=Cbase;q.g=Q;q.b zh q.a zh zE){
q.rem ze zz q.hash^=tag ze;q.O+=zc o;q.P+=zc p; za y=x+1;y zd y){ ll a=ll(zc o)*zL p,b=ll(zL o)*zc p; ll z=desc zX||zW<=zL l?a:desc zu ze||zL r<=xb?b:zj a,b); q.floor+=z;pairLo zX=pairLo zu ze=z; } za y zz y zd y)zb x!=y&&!desc zu ze&&xb<zL r){ F z=E zX.g-wt*zU E zX.e;out ze=zw out ze,z);in zu=zw in zu,z); } } qe eok=[](C x,C y){A x==0||y==0||(x!=y&&!desc zu ze&&zw xb,zL l-1)<=zj zW,zL r-1)zs; qe scoreArc=xl i,C j){A E zf zk.g-wt*zU E zf zk.e;}; zb alt){fill_n(colRent,n+1,0.); za z zh z<2 zi z){ xo{F x=-1e100;zB zd j)zb eok(i,j))x=zw x,scoreArc(i,j)-colRent zk);rowRent zf=x;} zB zd j){F x=-1e100;xo zb eok(i,j))x=zw x,scoreArc(i,j)-rowRent zf);colRent zk=x;} } q.reserve zh za x zh x zd x)q.reserve+=rowRent ze+colRent ze;}else zE)q.reserve+=in ze+out ze; zb q.floor>B zg zS 0]=q;C m zz F chosen=-1e100; za d zh d<n zi d){ C nc zh za f zh f<m zi f){ zb zV ++vis;J S&s=zS f];C lo=s.l+1,hi=n-s.r,dc zY,rc zY,ol=0,orr zh C ids zQ ct zh zE)zb s.rem ze){ zb zW<lo||xb>hi){ct=-1;qf;} ids[ct xe x zi dc[zj hi,zW)]zi rc[zw lo,xb)];ol+=zW<=lo;orr+=xb>=hi; } zb ct<0||ol>1||orr>1)H; C a=0,b zh Y fail=G; za i=lo;i<=hi zH{a+=dc zf;b+=rc[hi+lo-i]zD a>i-lo+1||b>i-lo+1){fail=zn qf;}} zb fail)H; za qn zh qn<2 zi qn){ C pos=qn?hi:lo,qa=qn?s.b:s.a,low=-1;ll lowfee=1LL<<61; pair<F,C>top[7];C len zh za ix zh ix<ct zi ix){ zt ids[ix]zD pos<xb||pos>zW)H; zb qn?(orr&&xb<hi):(ol&&zW>lo))H; zb(s.rem&(qn?desc ze:anc ze)).any())H; Edge e=qn?E ze[qa]:E[qa]ze; F slack=qn?pos-xb:zW-pos;
F v=e.g-wt*zU e.e-(alt?.68*(qn?rowRent ze+colRent[qa]:rowRent[qa]+colRent ze):.25*(qn?out ze:in ze))+(alt?.12:.18)*(qn?in ze:out ze)+9500./(2+slack); ll fee=qn?ll(zc p)*(s.O-zc o):ll(zc o)*(s.P-zc p); zb fee<lowfee){lowfee=fee;low=x;} C k xa len,6 xq len==7&&v<top z4.first)H; qd(k&&v>top[k xn.first){top z4=top[k xn;--k;}top z4={v,x};len xa 7,len+1); } zb low<0)H; qe add=xl x){ S t=s;ll fee=qn?ll(zc p)*(s.O-zc o):ll(zc o)*(s.P-zc p); za h zh h<ct zi h)fee-=pairLo ze[ids[h]]; t.floor+=fee zD t.floor>B)A; t.rem ze zh t.hash^=tag ze;t.O-=zc o;t.P-=zc p;t.par=f;t.t=qn?-x:x; Edge e=qn?E ze[qa]:E[qa]ze;t.g+=e.g;t.e+=e.e;t.reserve-=alt?(qn?rowRent ze+colRent[qa]:rowRent[qa]+colRent ze):in ze+out ze; zb qn){t.b=x zi t.r;}else{t.a=x zi t.l;} zb d==n-1){Edge z=E[t.a][t.b];t.g+=z.g;t.e+=z.e;} t.rank=d==n-1?(t.g>0?log((F)t.g):-60.)-t.floor*invB-zU t.e:estimate(t,wt); cand[nc xe t; }; Y recv=G zJ k zh k<len zi k){zt top z4.second;recv|=x==low;add(x zs zK recv)add(low); } } zK nc zg sort(cand,cand+nc,[](J S&a,J S&b){A a.rank>b.rank;}); m zh za k zh k<nc&&m<13 zi k){ J qe&s=cand z4;Y dup=G; zB<m zI zb s.hash==next zk.hash&&s.l==next zk.l&&s.a==next zk.a&&s.b==next zk.b&&s.rem==next zk.rem){dup=zn qf;} zb dup)H; next[m]=s;father[d][m]=s.par;placed[d][m]=s.t zi m; } copy_n(next,m,live);stages=d+1; } za k zh k<m zi k){ C path zQ p=k zJ d=n-1;d>=0;--d){path[d]=placed[d][p];p=father[d][p];}
qq s;C lo=1,hi=n zJ d zh d<n zi d)zb path[d]>0)s.a[lo xe path[d];else s.a[hi--]=-path[d]; zK legal(s))H;s.assess()zi checked; zb s.c!=zS k].floor||s.g!=zS k].g||s.e!=zS k].e||s.c>B)H; zb s.qh()>chosen){chosen=s.qh zv answer=s;} } complete=chosen>-1e90;A complete; } }

R SP{ struct Block{C O,P;X<C>v;}; C para,seri,recursed; Y ql(J Block&a,J Block&b){A ll(a.P)*b.O>ll(b.P)*a.O;} X<X<C>>components(bitset<N>rest,Y compar){ X<X<C>>z; qd(rest.any()){ size_t x=rest._Find_first zv rest.reset(x);z.emplace_back(1,x);qe&v=z.back zv for(size_t i zh i<v zo zH{ C u=v zf;qe mask=anc[u]|desc[u];mask=(compar?mask:~mask)&rest;rest^=mask; for(size_t y=mask._Find_first zv y<N;y=mask._Find_next(y))v zp y); } } A z; } Y solve(J X<C>&jobs,X<Block>&out,F qk){ zb zV ++recursed zD jobs zo==1){zt jobs[0];out zp{zc o,zc p,{x}});xj} bitset<N>mask zJ x:jobs)mask xd x); qe z=components(mask,true);Y parallel=z zo>1; zK parallel){ z=components(mask,G xq z zo==1 zg sort(z zN,z.qk(),[](J X<C>&a,J X<C>&b){A desc[a.front()][b.front()];})zi seri; }else++para; for(J qe&v:z){ X<Block>p zD!solve(v,p,qk)zg for(qe&j:p){ out zp move(j)); qd(!parallel&&out zo>=2&&ql(out.back(),out[out zo-2])){ Block b=move(out.back());out.pop_back zv qe&a=out.back zv a.O+=b.O;a.P+=b.P;a.v.insert(a.v.qk(),b.v zN,b.v.qk()); } } } zb parallel)stable_sort(out zN,out.qk(),ql); xj } Y make(qq&q,F qk){ zE)zb xb>1+(C)anc ze.M()||zW<n-(C)desc ze.M()zg X<C>z(n);iota(z zN,z.qk(),1);X<Block>blocks; zK solve(z,blocks,qk)zg C p=0,at zY;for(J qe&b:blocks)za x:b.v){at ze=++p;q.a[p]=x;} zb p!=n zg zE zO at ze<xb||at ze>zW zg za y:zc suc)zb at ze>=at zu zg} q z5 xj } qi seed(zO n<20)A;qq z zD make(z,zm+.014)&&z.c<=B){qa=z;retain(zs} }

C main(){read zv zT c=1LL<<62;construct(0. xq n>1){zC<65536 zH logt zf=log((i+.5)/65536.); zC<8&&(!feasible||i<2)zH construct(uni()*.25 xq!xh SP::seed zv zK xh{Density::compute zv construct(0.,true); zK xh{qa=cheap;tiled(LIMIT*.8 zs zK xh Frame::rescue(LIMIT*.81 xq!xh Peel::run(LIMIT*.26); zK xh Fray::find(LIMIT*.68 zs qa=cheap;reset zv zK xh anneal(zm,LIMIT,true); zb feasible&&zm+.002<LIMIT){Trim::run zv qa=best;reset zv lists(Q+n*85000.);F fr=.09;qq white[2];C M zh F t0=zm; Y allow=zm+0.53<LIMIT zD allow&&Harbor::run(t0+.122,G))white[M xe Harbor::answer; zb allow&&Harbor::run(t0+.244,true))white[M xe Harbor::answer; zb M==2 z6 nx zY zJ zq<n zH nx[white[0]zR]=white[0].a[i z3; za zq<n zH Harbor::dualShared+=nx[white[1]zR]==white[1].a[i z3; zb Harbor::dualShared==n-1)M zz} Harbor::dualCount=M; zb M){qe saved=seed;zC<M zH{ qa=white zf;retain zv reset zv seed=saved^(i?15241094284759029579ULL:0); F t=zm;anneal(t,t+.19/M,G zs qa=best;reset(zs initSpan zv F now=zm;anneal(now,now+(LIMIT-now)*fr,G);chained(LIMIT zs}qe&res=feasible?best:cheap;
#ifdef TRACE_CARGO
Cargo::report zv
#endif

zA printf("%d%c",res zR," \n"[i==n]zs
