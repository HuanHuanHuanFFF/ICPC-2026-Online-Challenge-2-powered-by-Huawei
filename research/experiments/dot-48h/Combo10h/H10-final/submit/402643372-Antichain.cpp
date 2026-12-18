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
#define R continue
#define X edgeScale
#define Y namespace
#define Z inline
#define qa count
#define qb const
#define qc value
#define qd while
#define qe bool
#define qf Ledger
#define qg vector
#define qh __builtin_ctzll
#define qi cur
#define qj auto
#define qk pivot
#define ql push_back
#define qm void
#define qn break
#define qo next
#define qp reroute
#define qq struct
#define qr true
#define qs end
#define qt choices
#define qu __builtin_ctz
#define qv else
#define qw bestVal
#define qx feasible
#define qy mandatory
#define qz cheap
#define qA constexpr
#define qB second
#define qC price
#define qD start
#define qE highest
#define qF include
#define qG slot
#define qH before
#define qI size
#define qJ best
#define qK progress
#define qL rest
#define qM begin
#define qN Recourse
#define qO active
#define qP cost
#define qQ last
#define qR rank
#define qS release
#define qT root
#define qU sizeof
#define qV states
#define qW first
#define qX limit
#define qY backwards
#define qZ bits
#define ea scanned
#define eb support
#define ec prev
#define ed reset
#define ee weak
#define ef hash
#define eg rescue
#define eh alternate
#define ei __builtin_popcount
#define ej arcHistory
#define ek live
#define em memcpy
#define en stamp
#define eo unsigned
#define ep desc
#define eq nth_element
#define er retain
#define es Plan
#define et clamp
#define eu ready
#define ev using
#define ew assess
#define ex intersects
#define ey memset
#define ez parent
#define eA pick
#define eB seen
#define za for(F
#define zb if(
#define zc <=n;++
#define zd [i]
#define ze V[x].
#define zf [x]
#define zg min(
#define zh ;++
#define zi =0;
#define zj [N]
#define zk )G J;
#define zl [j]
#define zm max(
#define zn [y]
#define zo cpu()
#define zp );}
#define zq qi.a[
#define zr i=1;i
#define zs =1;
#define zt ();
#define zu F x=
#define zv qi.a
#define zw ;}}
#define zx [t]
#define zy ){F
#define zz [k]
#define zA i){
#define zB za i zi i
#define zC za j zi j
#define zD ;zb
#define zE za zr zc
#define zF za t zs t zc t){
#define zG za x zs x zc x
#define zH V zn.
#define zI za j
#define zJ zj,
#define zK ;za
#define zL za y:ze pre)
#define zM ){zb
#define zN zj={}
#define zO zf zn
#define zP zd zl
#define zQ +1]
#define zR .a zd
#define zS =zg
#define zT [u]
#define zU zh zA
#define zV zh j)
#define zW .set(
#define zX .has(
#define zY -1]
#define zZ V zd.
#define z1 [zv zd]
#define z2 [0]
#define z3 zo>=qs zk
#define z4 ze r
#define z5 qf::
#define z6 +1)
#define z7 oldW z1=W z1[zq i zQ]
#define z8 zI zs j
#define z9 )zD
#line 15 "Antichain.cpp"
ev Y std;ev ll=long long;qA F N=508;I LIMIT=4.52; Z I zo{G clock()*(1./CLOCKS_PER_SEC zp Y Input{char buf[1<<16];zu 0,y zi Z F qo(zM x>=y){x zi y=(F)fread(buf,1,qU buf,stdin z9!y)G 0;}G buf[x++];} ll read(qe f=J zy c=qo zt qd(c<=32&&c)c=qo zt ll a zi qd(c>='0'&&c<='9'){a=a*10+c-'0';c=qo(zp zb f zy k=1000;a*=k zD c=='.'){c=qo zt qd(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qo(zp}}G a zw uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G(uint32_t)seed;} Z F eA(F n){G F((uint64_t(rng())*n)>>32 zp Z I uni(){G(rng()+.5)*0x1p-32;} qq Edge{F g,e;};Z Edge operator+(Edge a,Edge b){G{a.g+b.g,a.e+b.e};} Z Edge operator-(Edge a,Edge b){G{a.g-b.g,a.e-b.e};}qq Node{F l,r,o,p;qg<F>pre,suc;}; F n,m;ll B,Cbase;I invB;Node V zj;F Q;Edge E zj zj;F top zJ nt;bitset<N>anc zJ ep zj;F dl zj; qq es{F a zN;ll c zi F g=0,e zi qm ew(){c=Cbase;g=Q;e zi ll o zi zE zA zu a zd;c+=o*ze p;o+=ze o;Edge s=E[a[i zY]zf;g+=s.g;e+=s.e zw I qc()qb{G(g==0&&n>1?-60.:log((I)zm g,1)))-c*invB-.000002*e zw qi,qJ,qz; I qw=-1e60;qe qx=J;qm read(){ev Input::read;n=read zt ll L=read zt B=read zt invB=1./B; zE zA Q+=read(1);Node&h=V zd;h.o=read zt h.p=read zt Cbase+=L*h.p+read()*h.o;} zE i)z8 zc j)E zP.g=read(1); zE i)z8 zc j)E zP.e=read(1);m=read zt za zr<=m zh i zy u=read(),v=read zt V zT.suc.ql(v);V[v].pre.ql(u zp F cnt zj; zE zA zZ l=read zt zZ r=read zt zb!(cnt zd=(F)zZ pre.qI()))top[nt++]=i;}zB<n zU zu top zd;ze l=zm ze l,1+(F)anc zf.qa());
za y:ze suc){zH l=zm zH l,ze l z6;anc zn|=anc zf;anc zn zf=qr zD!--cnt zn)top[nt++]=y zw za i=n-1;i>=0;--zA zu top zd;z4 zS z4,n-(F)ep zf.qa()); zL{zH r zS zH r,z4-1);ep zn|=ep zf;ep zn zf=qr;}++dl[z4]zw qm er(){ zb qi.c<qz.c)qz=qi zD qi.c<=B){I v=qi.qc zt zb v>qw){qx=qr;qJ=qi;qw=v zw} Y Density{qq Arc{F u,rev;ll flow;};qq Cut{qg<Arc>adj[N+2];F lev[N+2],pos[N+2],q[N+2]; static qA F S=0,T=N;qm add(F x,F y,ll cap){ adj zf.ql({y,F(adj zn.qI()),cap});adj zn.ql({x,F(adj zf.qI())-1,0}zp qe bfs(){ ey(lev,0,qU lev);lev z2 zs q z2 zi F h=0,t zs qd(h<t){zu q[h++]; for(qj&a:adj zf)zb a.flow>0&&!lev[a.u])lev[a.u]=lev zf+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll cap){ zb x==T)G cap zK&k=pos zf;k<(F)adj zf.qI()zh k){Arc&a=adj zf zz zD a.flow>0&&lev[a.u]==lev zf z6{ ll z=push(a.u,zg cap,a.flow)z9 z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z zw}lev zf zi G 0;}qm run(){ qd(bfs()){ey(pos,0,qU pos);qd(push(S,1LL<<60)>0){}}}};Cut net;F mark zJ version;I pr zj; qm split(qb qg<F>&s){ll O=0,P=0 zh version; za x:s)O+=ze o,P+=ze p,mark zf=version,net.adj zf.clear zt zb s.qI()>1){ net.adj z2.clear zt net.adj zj.clear zt za x:s){ll z=ze p*O-ze o*P; zb z>0)net.add(0,x,z);qv zb z<0)net.add(x,N,-z)zK y:ze pre)zb mark zn==version)net.add(x,y,1LL<<58 zp net.run zt qg<F>a,b zK x:s)(net.lev zf?a:b).ql(x); zb!a.empty()&&!b.empty()){split(a);split(b);G zw I f=5.*P/(O+5.*P)zK x:s)pr zf=f;} qm compute(){qg<F>all(n);iota(all.qM(),all.qs(),1);split(all zp}qe tile(F l,F r,I qs){
F k=r-l+1 zD k<2||k>20 zk F id zN,pr[21]={},ok[21]={};F a[21]; zB<k zU zu zq l+i];a zd=x;id zf=1<<i;}zB<k zU zu a zd zK y:ze pre)pr zd|=id zn;zC<k zV zb l+j>=ze l&&l+j<=z4)ok zl|=1<<i;} qb F L=1<<k;qA ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static eo char from[1<<20]; fill(f+1,f+L,inf);f z2 zi poff z2 zi za s zi s<L-1 zh s)zb f[s]!=inf zM(s&8191)==0&&zo>qs zk F v=ok[ei(s)]&~s;qd(v zy j=qu(v);v&=v-1 zD pr zl&~s)R; F t=s|(1<<j);Node&h=V[a zl];ll g=f[s]+ll(poff[s])*h.p zD g<f zx){f zx=g;poff zx=poff[s]+h.o;from zx=j zw} zb f[L zY==inf zk F z=L-1 zK i=r;i>=l;--i zy j=from[z];z^=1<<j;zv zd=a zl;}G qr;} qm tiled(I qs zy rmax=0,l zs za zr<=n&&zo<qs zU rmax=zm rmax,V z1.r); zb rmax==zA tile(l,i,qs);l=i+1 zw qi.ew zt er(zp Y Block{ev Bits=bitset<N>;ev U=uint64_t; qq Lot{U free[8]{},ek zi F qo zJ ec zJ high=0,cursor=0,qR zi qm open(){qo z2 zs zF qo zx=t+1;ec zx=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);ek|=U(1)<<q;}ec[n zQ=n;}qm put(F x){ F q=x>>6;U qZ=free[q]&(~U(0)<<(x&63)z9!qZ){U mask=ek&(~U(0)<<(q z6 z9!mask){high=n+1;G;} q=qh(mask);qZ=free[q];}F j=q*64+qh(qZ);free[q]^=qZ&-qZ zD!free[q])ek^=U(1)<<q; high=zm high,j z9 j<=cursor){--qR zD j==cursor)cursor=ec zl;}qo[ec zl]=qo zl;ec[qo zl]=ec zl;} F qD(F d zM d<=0)G 1;qd(qR<d)++qR,cursor=qo[cursor];qd(qR>d)--qR,cursor=ec[cursor]; G cursor+1 zw;Bits eb(qb F*jobs,F k zM k<1||k>n)G{};F l=1,r=n+1-k;Bits pin,pre,post; zB<k zU zu jobs zd zD pin zf||pre zf)G{};l=zm l,ze l-i);r zS r,z4-i z9 l>r)G{};
pin zW x);pre|=anc zf;post|=ep zf;}pre&=~pin;post&=~pin zD(pre&post).any())G{};F head zj{},link zj{}; zE i)zb!pin zd zM pre zd)l=zm l,zZ l z6 zD post zd)r zS r,zZ r-k);F d=pre zd?1:zZ r; link zd=head[d];head[d]=i;}zb l>r)G{};Lot p;p.open zt F m=0,delta zj{}zK b zs b zc b){ zI=head[b];j;j=link zl){p.put(post zl?n+1:V zl.l)zh m;}F h=b-k+1 zD!m||p.high<h)R;
#line 76 "Antichain.cpp"
F lo=p.qD(h-m),hi zS b+1,p.high);assert(lo>=1&&lo<=hi)zh delta[lo];--delta[hi zQ;}Bits ans;
za t=1,v zi t<=r zh t){v+=delta zx zD!v&&t>=l)ans zW t zp G ans zw Y Frame{qA F K=20; ev U=eo;F left zJ right zJ regret zj zJ order zj[K],pred zj[K],qG zJ drop zj; ll qV,arcs,cuts;F width;qe tighten(I qs){zE zA zb!(i&31)&&zo>qs zk qj eb=Block::eb(&i,1 z9 eb.none()zk F a=1,b=n;qd(!eb[a])++a; qd(!eb[b])--b;left zd=a;right zd=b;}fill(dl,dl+n+1,0);zE zA zZ l=left zd;zZ r=right zd zh dl[right zd];}G qr;}ll tab[K][2][1024]; Z ll at(F s,F c,F j){G regret[order[s][c]][order[s]zl];}qe solve(I qs){width zi F id zN,base zN,used zi fill(qG,qG+n+1,0);fill(drop,drop+n+1,0);zF zG)zb ze l==t zy h=qu(~U(used)z9 h==K){width=K+1;G J;} width=zm width,h z6;id zf=h;used|=1<<h;zI=t;j<=z4 zV order zl[h]=x;drop[z4]|=1<<h;} qG zx=used;used^=drop zx;}zb zo>qs||!width zk ll lower=Cbase;zE i)z8<i zV{ F u=zZ o*V zl.p,v=V zl.o*zZ p;F qJ=(ep zP||zZ r<=V zl.l)?u:(ep zl zd||V zl.r<=zZ l)?v:zg u,v); lower+=qJ;regret zP=zm 0,u-qJ);regret zl zd=zm 0,v-qJ zp zb lower>B zk qb F qI=1<<width,qZ=width/2,lo=1<<qZ,hi=qI>>qZ;F frequency[K zQ={},total=0,done zi qg<F>key(qI);zC<qI zV key zl=frequency[ei(j)]++;zF done+=ei(drop zx);base zx=total;total+=frequency[t-done];}zb zo>qs zk qA ll inf=1LL<<61;qg<eo char>history(total); qg<ll>qP[]={qg<ll>(qI,inf),qg<ll>(qI,inf)};qg<F>ek[2]; qP z2 z2=lower;ek z2.ql(0);zF zb zo>qs zk F a=(t-1)&1,b=1-a;ek[b].clear zt ll constant[K]zK h zi h<width zh h)zb qG zx>>h&1){zu order zx[h],q zi
zL zb zH r>=t)q|=1<<id zn;pred zx[h]=q;ll z zi z8 zc j)zb V zl.r>=t)z+=regret zf zl; constant[h]=z;z8<lo zV tab[h]z2 zl=tab[h]z2[j&(j-1)]+at(t,h,qu(j)); z8<hi zV tab[h][1]zl=tab[h][1][j&(j-1)]+at(t,h,qZ+qu(j)zp za s:ek[a]){ zb!(++qV&8191)&&zo>qs zk ll qc=qP[a][s];qP[a][s]=inf; F qt=qG zx&~s,must=qt&drop zx zD must zM must&(must-1))R;qt=must;}qd(qt){ F h=qu(qt);qt&=qt-1 zD pred zx[h]&~s)R;F qo=(s|(1<<h))&~drop zx zh arcs; ll v=qc+constant[h]-tab[h]z2[s&(lo-1)]-tab[h][1][s>>qZ]zD v>B){++cuts;R;}zb v>=qP[b][qo])R; zb qP[b][qo]==inf)ek[b].ql(qo);qP[b][qo]=v;history[base zx+key[qo]]=h zw zb ek[b].empty()zk}es q=qi;F s zi za i=n;i;--i zy h=history[base zd+key[s]]; q zR=order zd[h];s=(s|drop zd)^(1<<h zp q.ew zt zb s||q.c!=qP[n&1]z2||q.c>B zk F qR zN; zE zA zu q zR zD!x||x>n||qR zf||ze l>i||z4<i zk zL zb!qR zn zk qR zf=i;}qi=q;er zt G qr;}qm eg(I qs){ zb!tighten(qs))G;qi=qz;tiled(qs z9!qx)solve(qs zp}I priority zj; qm construct(I noise,qe iso=J zy cnt zJ rem zN;I pri zj;ll O zJ P zj zK i=n-1;i>=0;--zA zu top zd;O zf=ze o;P zf=ze p;cnt zf=ze pre.qI zt qj&s=ze suc; zb s.qI()>1)sort(s.qM(),s.qs(),[&](F i,F j){G O zd*P zl<O zl*P zd;}); za y:s)zb zH pre.qI()==1&&O zf*P zn>O zn*P zf){O zf+=O zn;P zf+=P zn;} priority zf=pri zf=5.*P zf/(O zf+5.*P zf)+noise*(uni()-.5 z9 iso)pri zf=Density::pr zf+noise*(uni()-.5);rem zf=dl zf;} za t zs t zc t zy qX=t,q zi qd(qX<n&&(q+=rem[qX])<qX-t z6++qX;I key=-1.e80;F x zi
z8 zc j)zb!cnt zl&&V zl.l<=t&&V zl.r<=qX&&pri zl>key){x=j;key=pri zl;}
#line 117 "Antichain.cpp"
assert(x);zq t]=x;cnt zf=-1;--rem[z4]zK y:ze suc)--cnt zn;}qi.ew zt er(zp
F ix zJ po zJ pp zJ leftEnd zJ rightEnd zj;F sl zJ sr zj;Edge lost zj;F tmp zj;Z F le(F x){ F v=leftEnd zf zD v)G v;v=ze l zK y:ze pre)v=zm v,ix zn z6;G leftEnd zf=v;}Z F ri(F x){ F v=rightEnd zf zD v)G v;v=z4 zK y:ze suc)v zS v,ix zn-1);G rightEnd zf=v;} Z qm rebuild(F l,F r,qe ed=J zy*a=zv zK i=l;i<=r zU zu a zd;Node&h=V zf;ix zf=i;po zd=po[i zY+h.o;pp zd=pp[i zY+h.p;sl zd=i-h.l;sr zd=h.r-i;lost[i zY=E[a[i zY]zf; zb!ed){za u:h.pre)rightEnd zT zi za u:h.suc)leftEnd zT zi}}lost[r]=E[a[r]][a[r zQ];}qm ed(){ ey(leftEnd,0,qU leftEnd);ey(rightEnd,0,qU rightEnd);rebuild(1,n,qr zp Z qe shift(F b,F c,F d zM!d)G qr;F*z=d>0?sr:sl;F h=abs(d); zI=b+1;j<=c zV zb z zl<h zk G qr;}Z qe fwd(F a,F b,F d){ zb b==a z6 G ri(zq b])>=d zK i=b;i>a;--zA zb sr zd<d-b zk zI:V z1.suc)zb ix zl>b&&ix zl<=d zk}G qr;}Z qe rev(F a,F c,F d){ zb c+1==d)G le(zq d])<=a+1 zK i=c+1;i<=d zU zb sl zd<c-a zk zI:V z1.pre)zb ix zl>a&&ix zl<=c zk}G qr;}qq Move{F a,b,c,d;ll dc;Edge dx; Z qe ok()qb{zb b==c zM b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c zp G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a)zp Z qm eval(zy*p=zv zD b==c){ dx=E[p[a]][p[b zQ]+E[p[b]][p[d zQ]+E[p[d]][p[a zQ]-lost[a]-lost[b]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]zp qv{ dx=E[p[a]][p[c zQ]+E[p[d]][p[b zQ]+E[p[c]][p[a zQ]+E[p[b]][p[d zQ]-lost[a]-lost[b]-lost[c]-lost[d]; dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]zp}Z qm apply(zy*p=zv;zu b-a,y=c-b,z=d-c; zb!y zM x<=z){em(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);em(p+a+z+1,tmp,x*4 zp qv{em(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);em(p+a+1,tmp,z*4 zp}qv zb x==z){ za zr<=x zh i)swap(p[a+i],p[c+i]zp qv{ em(tmp,p+a+1,x*4);em(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4); em(p+a+1,tmp+x,z*4);em(p+c+z-x+1,tmp,x*4 zp qi.g+=dx.g;qi.e+=dx.e;qi.c+=dc zD y&&x==z){ F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v zK k=b+1;k<=c zh k){po zz+=u;pp zz+=v;}rebuild(c+1,d); }qv rebuild(a+1,d zp};I X zs F topK zJ nbr zj zj;qm lists(I qC){I s=0,s2 zi F qa zi zE zA qj h=[&](F j){G E zP.g-qC*.000002*E zP.e;};F t zi z8 zc j)zb i!=j&&!anc zP&&zZ l+1<=V zl.r&&V zl.l<=zZ r z6{ zb ep zP&&(ep zd&anc zl).any())R;nbr zd[t++]=j;s+=h(j);s2+=h(j)*h(j)zh qa;} sort(nbr zd,nbr zd+t,[&](F x,F y){G h(x)>h(y zp);topK zd=t;} zb qa)X=zm 50.,sqrt(zm 0.,s2/qa-(s/qa)*(s/qa)))zp Z F span(F h zy t=rng()&7; zb t<2)G h zD t<5)G zg h,12 z9 t==5)G zg h,4);G 1+eA(h zp Z F length(){G 1+qu((rng()&0x3fff)|0x4000 zp Z qe suggest(Move&u,F kind){ F i=1+eA(n),x=zv zd zD kind<4){qe dir=rng()&1;F h=dir?ri(x)-i:i-le(x z9 h<1 zk F j=1+eA(span(h)z9 dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}qv{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}zb kind>=2&&j>1){ zb dir)u.c=u.d-1;qv u.b=u.a+1 zw qv zb kind<8 zM i==n zk F j=i+1+eA(span(n-i));u.a=i-1;u.d=j; zb kind<6 zM rng()&1)u.c=u.b zS i+length()-1,j-1);qv u.b=u.c=zm i,j-length()zp qv{
F l=length(),r=(rng()&1)?l:length zt zb l+r>j-i+1 zk u.b=u.a+l;u.c=u.d-r zw qv{ F k=topK zf zD!k zk F v=nbr zf[eA(zg k,8+eA(48)))];F j=ix[v]zD i+1==j zk F t=length zt zb i+1<j zM rng()&1){u.a=i;u.b=u.c=j-1;u.d zS n,j+t-1 zp qv{u.a=zm 0,i-t);u.b=u.c=i;u.d=j-1 zw qv{ u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?zg i-1,j+t-1):zm j,i-t zp}G qr;}ll tries=0,legal=0,applied zi I logt[65536];qm anneal(I qD,I stop,qe qP zM!(stop>qD))G; I initial=qP?2.5e8:X*.65;I terminal=qP?4e4:X*.038 zK batch zi zh batch){ I f=(zo-qD)/(stop-qD z9!(f<1.))qn;I T=initial*pow(terminal/initial,f)zK k zi k<4096 zh k){ Move v zh tries zD!suggest(v,eA(qP?8:12))||!v.ok())R zh legal;v.eval zt zb!qP&&qi.c+v.dc>B)R; I diff=qP?-I(v.dc):v.dx.g-zm qi.g,1000)*(.000002*v.dx.e+v.dc*invB); zb diff<0&&diff<T*logt[rng()&65535])R;v.apply()zh applied;er zt zb qP&&qx)G zw} alignas(64)F W zj zJ oldW zj;I qC;Y Mast{F lo zJ hi zJ k0 zJ delta zj zj;ll y0 zj zj;qm load(){ za x zs x<=n;x++zy a=0,b zi ll z zi za zr<=n;i++)zb i!=x zy c=zZ o*ze p,d=ze o*zZ p; zb anc zf zd||zZ r<=ze l){++a;}qv zb!ep zf zd&&z4>zZ l){delta zf[b++]=c-d;z+=zm 0,d-c zp} k0 zf=a;lo zf=zm a,ze l-1);hi zf zS a+b,z4-1);sort(delta zf,delta zf+b);y0 zf[a]=z; za t zi t<b;t++)y0 zf[a+t zQ=y0 zf[a+t]+delta zf zx zw ll cone(F x,F y){ F a=zm lo zf,lo zn-1),b zS hi zf,hi zn-1 z9 a>b)G 1LL<<55;qd(a<b zy t=(a+b)/2; zb delta zf[t-k0 zf]+delta zn[t+1-k0 zn]<0)a=t+1;qv b=t;} F d=ep zO||z4<=zH l?0:zm 0,ze o*zH p-zH o*ze p);G max<ll>(d,y0 zf[a]+y0 zn[a zQ-d zp}
F wk zj zj;qm initW(){qC=zm qi.g,1);F u zN,v zN;static qe good zj zj; zG)za t zi t<topK zf zh t)good zf[nbr zf zx]=qr; za x zi x zc x)za y zi y zc y)W zO=E zO.g-lround(.000002*qC*E zO.e);Mast::load zt za x zs x<=n;x++)zC<topK zf;j++zy y=nbr zf zl; wk zO=lround(zg X*.47,Mast::cone(x,y)*(qC*invB*.22)));W zO-=wk zO;}za it zi it<3 zh it){ zG zy a zJ t zi za y zs y zc y)zb good zO)a[t++]=W zO-v zn; zb t zy h zS 3,(t-1)/5);eq(a,a+h,a+t,greater<F>());u zf=a[h]zw za y zs y zc y zy a zJ t zi zG)zb good zO)a[t++]=W zO-u zf; zb t zy h zS 3,(t-1)/5);eq(a,a+h,a+t,greater<F>());v zn=a[h]zw}u z2=-accumulate(v+1,v+n+1,0)/n; v z2=-accumulate(u+1,u+n+1,0)/n zK x zi x zc x)za y zi y zc y)W zO-=u zf+v zn-wk zO;} alignas(64)float noise[8192];Z I jitter(){uint32_t u=rng(),j=u&4095 zD j==4095)j=4096+((u>>12)&4095); G noise zl;}long long chains,steps,imps,ea;F spanCap[11]zJ maxspan=760,swapprob=97,full zs
#define Ck(a) oldW[p[a]]
qm initSpan(){za h zi h<=10 zh h)zG)spanCap[h]zf=h==10?n:zg n,2+F(maxspan*(.22+h*.17)/x)zp F arcMode=1,arcGate=645,ej=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould zi qq Arm{F floor zJ qo zJ mid zJ ok zj;}armF,armR;Y Pend{F mode=7,span=99,capacity=3; I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;qq Hold{ F qa=0,x[3],y[3];F pos(F j=0)qb{G j>=qa?-1:ix[x zl];} F debt(F j=0)qb{G j>=qa?0:zm 0,-W[x zl][y zl]zp I rebate()qb{ qj v=[&](F zA G et(debt(i)-minimum*X,0.,ceiling*X zp;G weight*v(0 zp qe apply(qb Move&q,F&p zy*a=zv;F r[7],m=0,ec=-1;qj key=[&](F j){G oldW[a zl];}; zB<qa zh i zy z=ix[x zd]zD a[z zQ==y zd){++held;r[m++]=z zD ec<0)ec=z;}qv++cut;} qe changed=ec>=0&&key(ec)+margin*X<zg 0,key(p)z9 changed){++promoted;p=ec;} r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zD q.b!=q.c)r[m++]=q.a+q.d-q.c;qa zi zB<m zU F z=r zd,v=key(z z9 z==p||v>=-minimum*X)R;F j=qa zD j==capacity&&oldW[x[j zY]<=v)R; zb j==capacity)--j;qv++qa;qd(j&&oldW[x[j zY]>v){x zl=x[j zY;y zl=y[j zY;--j;}x zl=a[z];y zl=a[z zQ zh enqueued; }G changed zw;}Y qf{qA F S=1<<23;F now,quota[2]={51,51},balance[2]; I toll[2]={.30,.08};Z F code(F x){G(S/2-x)>>23;}Z F age(F zA G i!=now;} Z F lift(F&a,F&b,F&c,F&d,F m zy r=code(m),qG=age(r z9!balance[qG])G-1; zb m==a)a+=r*S;qv zb m==b)b+=r*S;qv zb m==c)c+=r*S;qv d+=r*S;G qG;}qq Entry{F*where,qH;}; qq Book{Entry a[512];F used zi qm mark(F&x,F d){a[used++]={&x,x};x+=d;}qm undo(F b=0){
qd(used>b){qj[p,v]=a[--used];*p=v zw qm post(F&x zM x<-S/2 zy r=code(x),k=age(r); mark(x,r*S);mark(balance zz,-1 zp}};}qq Repair{F f[3],g[3],owed;I extra=0.,discount=0.,low,cap;qe qO; qm prepare(qb Pend::Hold&wait,qe two,F k=0){ owed=wait.qa;zB<3 zU f zd=wait.pos(i);g zd zS 250000,wait.debt(i)zp qO=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.; low=Pend::minimum*X;cap=Pend::ceiling*X; extra=beta*zm g z2+discount*et(g[1]-low,0.,cap),discount*cap)+.01;} Z I add(F a,F b,F c,F d,F x,F y,F z,F t=0 zy ec[2]={},s zi zB<owed&&s<2 zU F h=f zd zD h!=a&&h!=b&&h!=c&&h!=d)ec[s++]=g zd;}F j zS x,y),k zS z,t),l=zm j,k),m zS zm x,y),zm z,t)); F one=et(-zg j,k),0,250000),two=et(-zg l,m),0,250000);F p=zm{two,zg ec z2,one),ec[1]}); G beta*(zm 0,ec z2-one)+discount*et(p-low,0.,cap)zp F qk;I beta,temp,coeff; I qE,qB;Move move,backup;F qo,eh;Z qm offer(I h,F a,F b,F c,F d,F nx){ zb h>qE){qB=qE;backup=move;eh=qo;qE=h;move.a=a;move.b=b;move.c=c;move.d=d;qo=nx;}qv{ qB=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;eh=nx zw template<qe reverse>Z qm tryIt(F a,F b,F d){++ea;F*p=zv; zu W[p[a]][p[b zQ],y=W[p[b]][p[d zQ],z=W[p[d]][p[a zQ];F ee zS x,zg y,z)),paid=-1 zD ee<-z5 S/2){ F zero zi paid=z5 lift(x,y,z,zero,ee);ee zS x,zg y,z)z9 paid<0||ee<-z5 S/2)G;} ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]z9 qi.c+dc>B)G; I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*zm-250000,zg 0,ee))-coeff*dc+temp*jitter zt
zb paid>=0)h-=z5 toll[paid]*X zD qO&&h>qB-extra)h+=add(a,b,b,d,x,y,z); zb h>qB)offer(h,a,b,b,d,ee==x?a:ee==y?d:a+d-b zp template<qe reverse>Z qm doSwap(F i,F j){ ++ea;F*p=zv;zu W[p[i zY][p zl],y=W[p zl][p[i zQ];F z=W[p[j zY][p zd],t=W[p zd][p[j zQ]; F ee zS zg x,y),zg z,t)),paid=-1 zD ee<-z5 S/2){paid=z5 lift(x,y,z,t,ee); ee zS zg x,y),zg z,t)z9 paid<0||ee<-z5 S/2)G;} ll dc=ll(po zl-po zd)*(pp zd-pp[i zY)-ll(po zd-po[i zY)*(pp zl-pp zd) +ll(po zl-po[j zY)*(pp[j zY-pp zd)-ll(po[j zY-po zd)*(pp zl-pp[j zY z9 qi.c+dc>B)G; I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*zm-250000,zg 0,ee))-coeff*dc+temp*jitter zt zb paid>=0)h-=z5 toll[paid]*X zD qO&&h>qB-extra)h+=add(i-1,i,j-1,j,x,y,z,t); zb h>qB)offer(h,i-1,i,j-1,j,ee==x?i-1:ee==y?i:ee==z?j-1:j zp template<F side>Z F flank(Arm&f,qb F*qX,F tau){ qb zu side>0?qk:n-qk,qQ=n-x;F*p=zv;F room zJ block zJ stack zJ in zj;F troom=n,flat=n,mid=n; za t zs t<=qQ zh t zy i=x+t,j=side>0?i:n+1-i;F a=side>0?i:n-i,b=qk; F tail=side>0?W[p[b]][p[a zQ]:W[p[a]][p[b zQ];F head=side>0?W[p[a]][p[b zQ]:W[p[b]][p[a zQ]; f.ok zx=tail-(oldW[p[a]]/2)>=tau;in zx=head-(oldW[p[a]]/2)>=tau;F left=side>0?sl zl:sr zl,right=side>0?sr zl:sl zl; room zx=troom zS troom,right);f.floor zx=flat zS flat,left);F z=left zK y:(side>0?V[p zl].pre:V[p zl].suc)){ F s=(side>0?ix zn:n+1-ix zn)-x zD s>0)z zS z,s-1);qv zb side<0)mid zS mid,-s zp block zx=z; zb side<0)f.mid zx zS mid,flat zp F top=0,take=qQ+1,qo=qQ+1,qa zi F follow zj zK t=qQ;t>=1;--t){
f.qo zx=qo zD f.ok zx)qo=t;follow zx=take zD in zx)take=t;}f.qo z2=qo zK t=qQ-1;t>=1;--t){ zb block[t zQ<t)stack[top++]=t+1;qd(top&&block[stack[top zY]>=t)--top; F qs zS t+zg room zx,qX zx),top?stack[top zY-1:qQ);qa+=qs-t zD f.ok zx){ zb side>0)za u=t+1;u<=qs zh u)tryIt<J>(qk,qk+t,qk+u); qv za u=t+1;u<=qs zh u)tryIt<qr>(qk-u,qk-t,qk zp qv{ zb side>0)za u=follow zx;u<=qs;u=follow zT)tryIt<J>(qk,qk+t,qk+u); qv za u=follow zx;u<=qs;u=follow zT)tryIt<qr>(qk-u,qk-t,qk zp}G qa;} Z qm filtered(qb F*qX zy tau=F(-X*(arcMin+uni()*(arcMax-arcMin))); ++arcCalls;ll qH=ea;F qa=flank<1>(armF,qX,tau);qa+=flank<-1>(armR,qX,tau);F cap=n-qk; za t zs t<=qk zh t){cap zS cap,armR.mid zx);qd(cap&&armF.floor[cap]<t)--cap zD!cap)qn; F qs zS qX zx,cap);qa+=qs zD armR.ok zx){za u zs u<=qs zh u)tryIt<J>(qk-t,qk,qk+u zp qv za u=armF.qo z2;u<=qs;u=armF.qo zT)tryIt<J>(qk-t,qk,qk+u zp ej=(ej*15+qa)/16;arcPairs+=ea-qH;arcWould+=qa;}qm scan(){qB=qE=-1e100; qb F*qX=spanCap[eA(1000)<full?10:eA(10)];qb zu qk;F*p=zv zD eA(100)<swapprob){ za i=zm 1,x);i<=zg x+1,n)zh i zy l=le(p zd),r=ri(p zd);zI=l;j<=r zV{ zb j<i-1 zM ri(p zl)<i)R;doSwap<qr>(j,i zp zb j>i+1 zM le(p zl)>i)R;doSwap<J>(i,j zp}}} zb arcMode==2||(arcMode&&ej>=arcGate&&eA(100)>=arcExact)){filtered(qX);G;}ll from=ea;F cap=n; za b=x+1;b<n zh b){cap zS cap,sr[b]z9!cap)qn;F qs zS b+zg cap,qX[b-x]),n); zb le(p[b zQ)>x z6 R;tryIt<J>(x,b,b z6 zK d=b+2;d<=qs zh d zM sl[d]<b-x)qn;qe bad=J;
zI:V[p[d]].pre)zb ix zl>x&&ix zl<=b){bad=qr;qn;}zb bad)qn;tryIt<J>(x,b,d zp}cap=n; za b=x-1;b>0;--b){cap zS cap,sl[b zQ z9!cap)qn;F beg=zm b-zg cap,qX[x-b]),0 z9 ri(p[b])<x)R; tryIt<qr>(b-1,b,x)zK a=b-2;a>=beg;--a zM sr[a zQ<x-b)qn;qe bad=J; zI:V[p[a zQ].suc)zb ix zl>b&&ix zl<=x){bad=qr;qn;}zb bad)qn;tryIt<qr>(a,b,x zp}cap=n; za a=x-1;a>=0;--a){cap zS cap,sr[a zQ);zI:V[p[a zQ].suc)zb ix zl>x)cap zS cap,ix zl-x-1 z9!cap)qn; F qs zS n,x+zg cap,qX[x-a]))zK d=x+1;d<=qs zh d zM sl[d]<x-a)qn;tryIt<J>(a,x,d zp} ej=(15*ej+F(ea-from))/16 zw;F widthChord=36,probChord=9,topChord=6; ll chordWins=0,chordReps=0,chordPairs zi F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok; template<F D>qe cross(Repair&f,qb Move*eg=nullptr){qb zu D>0?f.qk:n-f.qk;F*p=zv; qj qG=[](F zA G D>0?i:n+1-i;};qj node=[&](F zA G p[qG(i)];}; qj qC=[&](F i,F j){G D>0?W[p zd][p[j zQ]:W[p[n-j]][p[n-i zQ];}; qj rm=[](F zA G D>0?sr zd:sl[n+1-i];};qj lm=[](F zA G D>0?sl zd:sr[n+1-i];}; qq Chord{F a,c,v,w;I key;};Chord list[10];F qa zi qj top=[&](F a,F c zM!rm(a z6)G; zb D>0?le(p[c zQ)>a+1:ri(p[n-c])<n-a)G;F v=qC(a,c),w=qC(c,a z9 eg zy ee zS v,w); zb ee>=-z5 S/2||z5 code(ee)!=z5 now||!z5 balance z2)G; ee==v?v+=z5 now*z5 S:w+=z5 now*z5 S zD zg v,w)<-z5 S/2)G; list[qa++]={a,c,v,w,0.};G;}zb zg v,w)<-z5 S/2)G; I key=v+w-qC(a,a)-qC(c,c)-f.beta*zg 0,zg v,w))*.83+f.temp*jitter zt zb qa==topChord&&key<=list[qa zY.key)G;F idx=qa<topChord?qa++:qa-1;
qd(idx&&list[idx zY.key<key){list[idx]=list[idx zY;--idx;}list[idx]={a,c,v,w,key};}zD eg){++ropen; F h[]={eg->a,eg->a+eg->d-eg->b,eg->d};zC<3 zV za k=j+1;k<3 zh k){ F a=D>0?h zl:n-h zz,c=D>0?h zz:n-h zl zD(rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c zp}qv zb x<n){ za c=x+2;c<n zh c)top(x,c)zK a zi a<x-1 zh a)top(a,x zp F ml zJ mr zj;qe won=J zK u zi u<qa zh u){ ++chordReps;qj[a,c,v,w,ignore]=list zT;F len=c-a,umax=a,hi=c zK d=c+1;d<=zg n,c+widthChord)zh d){ zb lm(d)<len)qn;qe bad=J zD d>c z6 za y:(D>0?V[node(d)].pre:V[node(d)].suc)){ F t=qG(ix zn z9 t>a&&t<=c){bad=qr;qn zw zb bad)qn;hi=d;}zb hi==c)R;ml[c]=mr[c]=n; za i=c-1;i>a;--zA ml zd zS ml[i zQ,lm(i z6);mr zd zS mr[i zQ,rm(i z6 zp F lim=n; F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]; za b=a+1;b<=zg c-1,a+widthChord)zh b){lim zS lim,rm(b)z9!lim)qn; za y:(D>0?V[node(b)].suc:V[node(b)].pre)zy t=qG(ix zn z9 t<=c)umax=zm umax,t zp zb umax>b)R; F qs zS{hi,b+lim,b+len+mr[b]})zK d=zm c+1,b+len-ml[b]);d<=qs zh d zM b==a+1&&d==c z6 R; ++chordPairs;rpairs+=eg!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d]; ll dc=D*(ll(px)*oy-ll(ox)*py z9 qi.c+dc>B)R;F m=qC(b,d),t=qC(d,b); F ee zS zg v,w),zg m,t)z9 ee<-z5 S/2)R; I z=v+w+m+t-qC(a,a)-qC(b,b)-qC(c,c)-qC(d,d)-f.coeff*dc-f.beta*zm-250000,zg ee,0))+f.temp*jitter zt zb eg){++rok;z-=z5 toll z2*X;} zb f.qO&&z>f.qE-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t z9 z>f.qE){
f.backup=f.move;f.eh=f.qo;f.qB=f.qE;f.qE=z;won=qr; zb D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}qv{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;} F where=ee==v?a:ee==w?a+d-b:ee==m?d:a+d-c;f.qo=D>0?where:n-where zw}}zb eg&&won)++rhits;G won;} Y Learn{I out zJ in zJ err zi ll samples=0,refreshed zi qq Note{F x,y,w;I qc;}; Note notes[128];F qa=0,every=2100,qQ zi F prior zj zJ blend zs I rho=.039,eB=.1,debt=.25,ridge=.03; qm init(){zB zc i)em(prior zd,W zd,qU W zd zp qm sample(F k,I qc){ zu zq k],y=zq k zQ;notes[qa++]={x,y,prior zO,qc};}qm finish(qe truncated){ I future=notes[qa zY.qc zK i=qa-1;i>=0;--zA qj[x,y,w,qc]=notes zd zD i+1<qa||!truncated){ I gap=(future-qc)*qC;I estimate=(-w+out zf+in zn z9 estimate>eB*X){ I e=et(gap-estimate,-X,X)zh samples;err+=abs(e); out zf=et((1.-rho*ridge)*out zf+rho*e,-debt*X,debt*X); in zn=et((1.-rho*ridge)*in zn+rho*e,-debt*X,debt*X zp}future=zm future,qc zp qa zi} qm sync(zM steps-qQ<every)G zh refreshed;qQ=steps; F x zJ y zj;zB zc i)x zd=F(out zd),y zd=F(in zd); zB zc i)zC zc j)W zP=prior zP-x zd-y zl; F*p=zv;zB zc i)oldW[p zd]=W[p zd][p[i zQ]zw Y Flux{ qA F CAP=4096,ITEM=CAP*4,HASH=8192;ev U=uint64_t;qq Mask{U a[8]{}; qm set(F zA a[i>>6]|=U(1)<<(i&63 zp qm del(F zA a[i>>6]&=~(U(1)<<(i&63)zp qe has(F i)qb{G(a[i>>6]>>(i&63))&1;}qe ex(qb Mask&b)qb{ U v zi zC<8 zV v|=a zl&b.a zl;G v!=0 zw;qq Group{Mask qL,eu;U pre[16],ef;F d,head,alt;
qe anchor;};qq Label{ll dc;I val;float qR;F ec,group,k,qo;};Group GA[CAP],GB[CAP]; Label pool[ITEM],ek[CAP];F links zj[CAP],qG[HASH],items,groups;Mask need zJ qS zJ due zJ cand zj; F succ zj zJ cnt zj;U token zJ op zJ table[64][256]; I w zj zJ arc zJ mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;qe rev; F rounds=7,sequence zi I mobility=0,freedom=89;I used=0.,late=.862; F beam=640,radius=120,qX=12,preserve zs Z F rk(F x){G rev&&x?n+1-x:x;} ll trials=0,joined=0,scans=0,survive=0,completed=0,wins zi I tangent,gain;es ez; F atB zJ rankB zJ preB zJ sucB zj;qe weighted=J;I share=.285,shift=0.,bval zj;qm eh(){shift=0.; zF zu ez.a[rk(t)],k=rk(ix zf);atB zx=k;rankB zz=t;preB zz=atB[t zY;sucB[atB[t zY]=k;} sucB[atB[n]]zi zB zc zA I v=zm mean,w zd[sucB zd]);bval zd=v;shift+=share*(v-arc zd zp} Z I credit(F k,qb Mask&r){zu sucB zz;I a=k==n||r zX k z6?arc zz:mean; I b=!x||r zX x)?bval zz:mean;G a+share*(b-a zp Z F diffB(qb Group&z,F t,F k){ G z.alt+z.qL zX atB zx)-(rankB zz<=t zp qm prepare(zy*p=zv; Group&qT=GA z2;qT={};qT.anchor=qr;qT.head zi ek z2={0,0.,0.f,0,0,0,-1};groups zs I q=.000002*zm qi.g,1);coef=zm qi.g,1)*invB;mean=0.;U x=1399123439;zB zc zA qS zd={};due zd={};need zd={};cand zd={};cnt zd zi F u=p[rk(i)]; op zd=rev?(U(V zT.o)<<32)+V zT.p:(U(V zT.p)<<32)+V zT.o;x^=x<<13;x^=x>>7;x^=x<<17;token zd=x;zC zc j){ F v=p[rk(j)];F r=rev?E[v]zT.e:E zT[v].e;w zP=(rev?W[v]zT:W zT[v])+lround(.000002*qC*r)-q*r;
zb w zP>=X*gate||j==i z6 cand zd zW j zp arc zd=w zd[i==n?0:i zQ;mean+=arc zd;} mean=mean/(n z6+impair*X;eh zt zE i zy u=p[rk(i)];qb Node&h=V zT; due[rev?n+1-h.l:h.r]zW i);qS[zm rev?n+1-h.r:h.l,i-radius)]zW i);qb qj&pred=rev?h.suc:h.pre; zb pred.empty())qT.eu zW i)zK v:pred){ F j=rk(ix[v]z9!need zd zX j)){need zd zW j);succ zl[cnt zl++]=i zw qT.qL zW i);qT.ef^=token zd;} ek z2.val=shift-credit(0,qT.qL)zK t=2;t zc t)za q zi q<8 zh q)qS zx.a[q]|=qS[t zY.a[q]; U total zi z8 zc j zM!(j&31))qT.pre[j/32]=total;total+=op zl;} zC<=n/8 zV za k zs k<256 zh k zy i=j*8+qu(k);table zl zz=table zl[k&(k-1)]+(i<=n?op zd:0 zp }Z U qH(qb Group&g,F k zy i=k>>5,b=i*4;eo r=eo(g.qL.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1); G g.pre zd+table[b][r&255]+table[b zQ[(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}Y Fare{ I share=.41,cap=1.25;float future zj zj;qm init(){zE zA zu zq rk(i)],r=rev?n+1-ze l:z4;ll qJ zi za t=n;t>=i;--t zM t<r&&!need[t zQ zX i)){ qJ+=ll(F(op zd))*F(op[t zQ>>32)-ll(F(op zd>>32))*F(op[t zQ);qJ=zm qJ,0LL zp qv qJ zi future zx zd=float(share*zg cap*X,coef*qJ)zp}}Z I subtotal(qb Group&g,F t,F qW){ zb qW>t)G 0.;I q=0. zK i=qW>>6;i<=(t>>6)zU U qZ=g.qL zR zD i==t>>6)qZ&=~U(0)>>(63-(t&63)); qd(qZ){q+=future zx[64*i+qh(qZ)];qZ&=qZ-1 zw G q zw Z float trim(){ zb items<=beam)G-1e30f; eq(pool,pool+beam,pool+items,[](qb Label&a,qb Label&b){G a.qR>b.qR;});items=beam; G pool[beam].qR;}qe optimize(I qs){I old=qw;prepare zt Fare::init zt Group*qO=GA,*qo=GB;
zF zb z3 items zi float worst=-1e30f zK g zi g<groups zh g){ zb!(g&255)&&z3 Group&z=qO[g]zh scans;F f=0,qy zi zB<8 zU U qZ=z.qL zR zD!f&&qZ)f=i*64+qh(qZ);U d=qZ&due zx zR zD d){ zb qy||(d&(d-1))){qy=-1;qn;}qy=i*64+qh(d zp}zb qy<0)R; zb t-f>radius zM qy&&qy!=f)R;qy=f;}I fare=Fare::subtotal(z,t,f); F d=z.d+z.qL zX t);qj add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k z9 zg nd,bd)>qX)G; U a=qH(z,k);ll diff=ll(F(op zz))*F(a>>32)-ll(F(a))*F(op zz>>32);I val=-1e100;F sel=-1; za h=z.head;h>=0;h=ek[h].qo){++joined;I r=ek[h].val+w[ek[h].k]zz zD r>val)val=r,sel=h;} val-=coef*diff zD z.qL zX k-1))val+=(1.-share)*(mean-arc[k zY); F b=preB zz zD z.qL zX b))val+=share*(mean-bval[b]z9 t==n)val+=w zz z2-credit(k,z.qL); I env=weighted?nd+share*(bd-nd):I(zg nd,bd)); float priority=val+fare-(k<=t?Fare::future zx zz:0.f)+X*env*(gamma+quad*env); zb preserve&&((k==t&&z.anchor)||(k==atB zx&&!z.alt)))priority=1e30f zD priority<worst)G; pool[items++]={ek[sel].dc+diff,val,priority,sel,g,k,nd}zD items==ITEM)worst=trim(zp zD qy){ zb z.eu zX qy)&&qS zx zX qy))add(qy zp qv{zB<8 zU U qZ=z.eu zR&qS zx zR zD!qZ)R zD gate>-9.){U can zi za h=z.head;h>=0;h=ek[h].qo)can|=cand[ek[h].k]zR zD i==f/64)can|=U(1)<<(f&63);qZ&=can;} qd(qZ zy k=i*64+qh(qZ);qZ&=qZ-1;add(k zp}}}zb!items zk trim zt survive+=items; zb t==n)qn;ey(qG,0,qU qG);groups zi za h zi h<items zh h){qj u=pool[h];F k=u.k; links zx[h]=(u.ec<<9)+k;qb Group&z=qO[u.group];Mask r=z.qL;r.del(k);
U ef=z.ef^token zz;F idx=ef&(HASH-1);qd(qG[idx]){qj&old=qo[qG[idx]zY; zb old.ef==ef&&!memcmp(&old.qL,&r,qU r))qn;idx=(idx z6&(HASH-1 zp zb!qG[idx]){ Group&y=qo[groups];qG[idx]=++groups;y=z;y.ef=ef;y.qL=r;y.alt=diffB(z,t,k); y.d=u.qo;y.head=-1;y.anchor=!y.d;y.eu.del(k);zB<cnt zz zU F v=succ zz zd zD!r.ex(need[v]))y.eu zW v zp za i=(k>>5)+1;i<=n/32 zh i)y.pre zd-=op zz;} Group&y=qo[qG[idx]zY;u.qo=y.head;y.head=h;u.val-=credit(k,r);ek[h]=u;}swap(qO,qo zp ++completed;tangent=-1e90;F at=-1; zB<items zh i)zb pool zd.val>tangent&&qi.c+pool zd.dc<=B)tangent=pool zd.val,at=i zD at<0 zk es trial=qi;trial.a[rk(n)]=zq rk(pool[at].k)]; za i=n-1,h=pool[at].ec;i;--i zy z=links zd[h];trial.a[rk(i)]=zq rk(z&511)];h=z>>9;}trial.ew zt zb trial.qc()>qw+1e-14){++wins;qJ=trial;qw=trial.qc zt gain+=100.*(exp(qw)-exp(old))/(Q+100000*(n-1)zp G qr;}qe recorded=J;qm capture(I qK){ zb!recorded&&qK>=.25){ez=qJ;recorded=qr zw qm final(I qs){I qM=zo; zb qM+.004>=qs)G;qi=qJ;ed zt mobility=0. zD!recorded)ez=qi;zE zA zu zv zd; mobility+=zg i-le(x),120)+zg ri(x)-i,120 zp mobility*=.5/n zD mobility>freedom)G; I stop=qM+(qs-qM)*(mobility>53?.55:.92);I factor=sqrt(480./n)*et(sqrt((stop-qM)/.49),.25,1.1); F base=et(F(beam*factor),64,1800),miss zi I pace=0.;zB<rounds zU I a=zo,left=stop-a; zb left<.004||miss>=3)qn;rev=(i+sequence)&1;qi=qJ;ed zt weighted=i>=3;beam=base zD i>=2){ beam=et(F(base*(.72+uni()*.93)),64,2048);radius=43+eA(137);gate=-.95-.55*uni zt
gamma=-.038-.14*uni zt impair=-.095-.215*uni zt quad=-.004-.018*uni(zp zb pace>0 zM left<pace*74)qn; beam zS beam,F(zg 3000.,left*.82/pace))zp I mark=qw zD!optimize(stop))qn;I speed=(zo-a)/beam; pace=pace?.4*pace+.6*speed:speed zD qw>mark+1e-14)miss zi qv++miss;}used+=zo-qM zw Y Site{ I qc zJ avg;I bonus(F t){G et(.83*qc zx,-.65*X,.65*X zp qm note(F t,I qo){I y=zm 0.,qo)-zm 0,-W[zq t]][zq t zQ]); I a=et(y,-2.*X,2.*X);avg+=.0017*(a-avg);qc zx+=.116*(a-avg-qc zx zp}Y qN{ F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended; qq Pending{Move original,other;F otherPivot,base,qa;I paid,alt;qe valid; qm reverse(z5 Book&book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d; Move m{a,a+d-c,a+d-b,d,0,{}};m.eval zt m.apply zt za i:{a,b,c,d})z7; --Learn::qa zw;}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32; I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;Y Cup{ qA F K=4;F owner zJ eB zJ en,nxt zJ target zj zJ degree zj;F q,task[K]zJ qI[K]; qe augment(F zA za k zi k<degree zd zh k zy j=target zd zz zD eB zl==en)R; zb!owner zl){owner zl=i;G qr zw za k zi k<degree zd zh k zy j=target zd zz zD eB zl==en)R; eB zl=en zD augment(owner zl)){owner zl=i;G qr zw G J;}qe cover(qe){zE zA owner zd=nxt zd=degree zd zi zI=i+1;j zc j){ zu zv zd,y=zv zl zD ep zO||z4<=zH l)target zd[degree zd++]=j zw
za i=n;i;--zA++en;augment(i zp q zi zE i)zb owner zd)nxt[owner zd]=i;qv++q; zb q>K||q<2 zk q zi zE i)zb!owner zd){qI[q]zi zI=i;j;j=nxt zl)task[q][++qI[q]]=zv zl zh q;}G qr zw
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
#undef em
#undef en
#undef eo
#undef ep
#undef eq
#undef er
#undef es
#undef et
#undef eu
#undef ev
#undef ew
#undef ex
#undef ey
#undef ez
#undef eA
#undef eB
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
#include <memory>
#define F int
#define G return
#define I double
#define J false
#define R continue
#define X edgeScale
#define Y namespace
#define Z inline
#define qa count
#define qb const
#define qc value
#define qd while
#define qe bool
#define qf Ledger
#define qg vector
#define qh __builtin_ctzll
#define qi cur
#define qj auto
#define qk pivot
#define ql push_back
#define qm void
#define qn break
#define qo next
#define qp reroute
#define qq struct
#define qr true
#define qs end
#define qt choices
#define qu __builtin_ctz
#define qv else
#define qw bestVal
#define qx feasible
#define qy mandatory
#define qz cheap
#define qA constexpr
#define qB second
#define qC price
#define qD start
#define qE highest
#define qF include
#define qG slot
#define qH before
#define qI size
#define qJ best
#define qK progress
#define qL rest
#define qM begin
#define qN Recourse
#define qO active
#define qP cost
#define qQ last
#define qR rank
#define qS release
#define qT root
#define qU sizeof
#define qV states
#define qW first
#define qX limit
#define qY backwards
#define qZ bits
#define ea scanned
#define eb support
#define ec prev
#define ed reset
#define ee weak
#define ef hash
#define eg rescue
#define eh alternate
#define ei __builtin_popcount
#define ej arcHistory
#define ek live
#define em memcpy
#define en stamp
#define eo unsigned
#define ep desc
#define eq nth_element
#define er retain
#define es Plan
#define et clamp
#define eu ready
#define ev using
#define ew assess
#define ex intersects
#define ey memset
#define ez parent
#define eA pick
#define eB seen
#define za for(F
#define zb if(
#define zc <=n;++
#define zd [i]
#define ze V[x].
#define zf [x]
#define zg min(
#define zh ;++
#define zi =0;
#define zj [N]
#define zk )G J;
#define zl [j]
#define zm max(
#define zn [y]
#define zo cpu()
#define zp );}
#define zq qi.a[
#define zr i=1;i
#define zs =1;
#define zt ();
#define zu F x=
#define zv qi.a
#define zw ;}}
#define zx [t]
#define zy ){F
#define zz [k]
#define zA i){
#define zB za i zi i
#define zC za j zi j
#define zD ;zb
#define zE za zr zc
#define zF za t zs t zc t){
#define zG za x zs x zc x
#define zH V zn.
#define zI za j
#define zJ zj,
#define zK ;za
#define zL za y:ze pre)
#define zM ){zb
#define zN zj={}
#define zO zf zn
#define zP zd zl
#define zQ +1]
#define zR .a zd
#define zS =zg
#define zT [u]
#define zU zh zA
#define zV zh j)
#define zW .set(
#define zX .has(
#define zY -1]
#define zZ V zd.
#define z1 [zv zd]
#define z2 [0]
#define z3 zo>=qs zk
#define z4 ze r
#define z5 qf::
#define z6 +1)
#define z7 oldW z1=W z1[zq i zQ]
#define z8 zI zs j
#define z9 )zD
#line 417 "Antichain.cpp"
Y Loom{ev Byte=eo char;qA I neg=-1e90;qA F cap=80000000; F d[4],x[4]zJ ch zJ r zJ O[4]zJ P[4]zJ lo[4]zJ hi[4]zj; F dep[4][4]zJ qD[4]zJ finish[4]zJ beg zJ L zJ H zj; F bot zj zJ top zj zJ en zj zJ rank0 zJ left[4][4]zJ right[4][4]zj;qq Arena{F r=0,m=0,c zi unique_ptr<I[]>buf;unique_ptr<F[]>addr;unique_ptr<Byte[]>trace;qm reserve(F a,F b,F t){ zb r<a)buf.ed(),buf.ed(new I[r=a]z9 m<b)addr.ed(),addr.ed(new F[m=b]); zb c<t)trace.ed(),trace.ed(new Byte[c=t]zp}arena;I a zj zJ b zj zJ z zj zJ w zj zJ co; F why,qV,rows,used;Z I fee(F i,F k,F y){ G co*(ll(O zd[d zd]-O zd zz)*zH p-ll(P zd[d zd]-P zd zz)*zH o zp qm setup(F rad zy id[]={0,1,2,3}; zB<Cup::q zh i)zC<i zV zb Cup::qI[id zd]>Cup::qI[id zl])swap(id zd,id zl); zB<4 zU d zd=i<Cup::q?Cup::qI[id zd]:0 zK u zs u<=d zd zh u){ F y=x zd zT=Cup::task[id zd]zT;ch zn=i;r zn=u;O zd zT=O zd[u zY+zH o;P zd zT=P zd[u zY+zH p zw zB<4 zU za u zs u<=d zd zh u zy y=x zd zT;lo zd zT=zm zH l,lo zd[u zY z6; zC<4 zV dep zP zT=dep zP[u zY zK p:zH pre)dep zd[ch[p]]zT=zm dep zd[ch[p]]zT,r[p]zp hi zd[d zd]=n zK u=d zd;u;--u)hi zd[u zY zS V[x zd zT].r,hi zd zT)-1;}F m zi zE zA F y=zv zd;rank0 zn=i zD ch zn)beg[++m]=i;}beg[m zQ=n+1;z8<4 zh j zy k zi za u zi u<=d zl zh u){ zb u>rad)lo zl zT=zm lo zl zT,rank0[x zl[u-rad]]z9 u+rad<d zl)hi zl zT zS hi zl zT,rank0[x zl[u+rad zQ]-1); qd(k<d z2&&dep z2 zl[k zQ<=u)++k;qD zl zT=dep zl z2 zT;finish zl zT=k zw za zr<4 zh i)z8<4 zV zb i!=j zy a=0,b zi za u zi u<=d zd zh u){
qd(a<=d zl&&(hi zl[a]<lo zd zT||a<dep zP zT))++a;qd(b<d zl&&lo zl[b zQ<=hi zd zT&&dep zl zd[b zQ<=u)++b; left zP zT=a;right zP zT=b zw F l=0,h zi zB<=m zU qd(h<d z2&&lo z2[h zQ-h-1<=i)++h; qd(l<d z2&&hi z2[l]-l<i)++l;L zd=zm l,beg[zm 0,i-rad)]-i);H zd zS h,beg[zg m,i+rad)zQ-1-i zp I g=zm 1,qi.g);co=g*invB;qj qP=[&](F u,F v){G E zT[v].g-.000002*g*E zT[v].e;}; za v zs v zc v){I base=qP(x[ch[v]][r[v]zY,v)zK u zi u zc u)w zT[v]=qP(u,v)-base;} za u zi u zc u)za k zi k<=d z2 zh k){a zT zz=w[x z2 zz]zT;b zT zz=w zT[x z2 zz];z zT zz=fee(0,k,u zp} ev D2[[gnu::vector_size(16)]]=I;ev I2[[gnu::vector_size(16)]]=long long; Z D2 load(qb I*p){D2 v;em(&v,p,16);G v;} Z I2 readTag(qb ll*p){I2 v;em(&v,p,16);G v;} Z qm store(qm*p,qb qj&v){em(p,&v,16 zp Z D2 mx(D2 x,D2 y){G x>y?x:y;} I solve(F rad,es&out,I qs){qV=rows=used=why zi zb!Cup::cover(J)||Cup::q>4){why=2;G neg;} setup(rad);F K=d z2+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,zg cap,A*sz)); I*buf=arena.buf.get zt F*addr=arena.addr.get zt Byte*trace=arena.trace.get zt ey(en,-1,qU en); F v[4]={},step[]={0,0,C,1}zK&u=v[1];u<A zh u) za v2=left[1][2]zT;v2<=right[1][2]zT zh v2){v[2]=v2; za v3=zm left[1][3]zT,left[2][3][v2]),e zS right[1][3]zT,right[2][3][v2]);v3<=e zh v3){ zb!(rows++&1023)&&zo>=qs){why zs G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3; za zr<4 zh i zy j=v zd;l=zm l,zm qD zP,lo zP-h));p zS p,zg finish zP,hi zP-h)zp
zb l>p)R zD qV+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=qV-l;Byte*path=trace+qV; qV+=p-l+1;ll tag zj;ey(tag+l,0,(p-l z6*qU(ll));I*dst=buf+id*K; F qQ[]={0,x[1]zT,x[2][v2],x[3][v3]}zK zr<4 zU I*row=dst+i*sz zD!v zd){ fill(row+l,row+p+1,neg z9!h)row z2 zi R;}F j=v2-(i==2),k=v3-(i==3); zb en zl zz!=u-(i==1)){fill(row+l,row+p+1,neg);R;}F ll=zm l,bot zl zz),rr zS p,top zl zz); zb ll>rr){fill(row+l,row+p+1,neg);R;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);F y=qQ zd;I f zi za c zs c<i zh c)f+=fee(c,v[c],y);I d1=i==1?0:w[qQ[1]]zn,d2=i==2?0:w[qQ[2]]zn,d3=i==3?0:w[qQ[3]]zn; I*src=dst-step zd*K;F k0=ll;for(;k0<rr;k0+=2 zy k=k0; D2 e0=load(src+k)+load(a zn+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3; D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z zn+k)+f); store(tag+k,readTag(tag+k)|(t<<(i*2))zp za k=k0;k<=rr zh k){ I e0=src zz+a zn zz,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;I p0=zm e0,e1),p1=zm e2,e3); F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row zz=zm p0,p1)+z zn zz+f;tag zz|=t<<(i*2 zp} dst[l]=h?neg:0.;path z2=tag[l]zK k=l+1;k<=p zh k){ I e0=dst[k zY,e1=dst[sz+k zY+b[qQ[1]]zz,e2=dst[2*sz+k zY+b[qQ[2]]zz,e3=dst[3*sz+k zY+b[qQ[3]]zz; I p0=zm e0,e1),p1=zm e2,e3);path[k-l]=tag zz|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)); dst zz=zm p0,p1 zp++used;en[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p zw I qJ=neg;F h=-1;
zB<4 zh i)zb buf[(i z6*sz zY>qJ)qJ=buf[(i z6*sz zY,h=i zD h<0){why=4;G neg;} zB<4 zh i)v zd=d zd;out=qi zK t=n;t;--t zy where=addr[(v[1]*B+v[2])*C+v[3]]+v z2;
#line 473 "Antichain.cpp"
F ec=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a zx=x[h][v[h]--];h=ec;}out.ew zt
I g=zm 1,qi.g),real=out.g-qi.g-co*(out.c-qi.c)-g*.000002*(out.e-qi.e);G real zw Y Loom{ F radius=8,passes,wins,all;I spent,saved;qe small(zy stack[4],c zi zE zA zu qJ zR,j zi for(;j<c zh j zy z=stack zl zD ep[z]zf||V[z].r<=ze l)qn;}zb j==c zM c==4 zk stack[c++]=x zw G qr;}qm run(I qs){I qD=zo zD qD+.01>=qs||!small())G;qi=qJ; zb!Cup::cover(J))G;F qV zs zB<Cup::q zh i)qV*=Cup::qI zd+1; F rad=qV<(qs-qD)*25.e6?n:zg n,radius);F miss zi zB<20&&miss<2&&zo+.005<qs zU es out; I gain=solve(rad,out,qs-.003 z9 why)qn zh passes;all+=rad==n; zb gain>1.e-8&&out.c<=B&&out.qc()>qw+1.e-13){I old=qw;qi=out;er()zh wins;miss zi saved+=100.*(exp(qw)-exp(old))/(Q+100000.*(n-1)zp qv{zb rad==n)qn;rad zS n,rad*2)zh miss zw spent=zo-qD zw qm chained(I qs zM zo>=qs)G;qi=qJ;ed zt initW zt Learn::init zt zB<4096 zU noise zd=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.)zp I qD=zo,blockT=heat*X;zB zc i)z7; F accepted=0,attempt zi ll improves=0,turn=0,stuck=0,same=0,en zi I now=qD;qd(qr){ zb(chains&15)==0||ea-en>=250000){now=zo;en=ea;}zb now>=qs)G; I qK=(now-qD)/(qs-qD);Flux::capture(qK z9 Flux::rounds&&qK>=Flux::late){ es current=qi;I old=qw;Loom::run(qs);Flux::final(qs);qi=qw>old+1e-12?qJ:current;ed zt zB zc i)z7;Flux::rounds zi now=zo zD now>=qs)G; qK=(now-qD)/(qs-qD zp Repair r{};r.qk=eA(n z6;F tour=(ctrl&2)?eA(tourMax):3; zC<tour zh j zy d=eA(n z6;qj w=[](F k){G W[zq k]][zq k zQ];}zD w(d)<w(r.qk))r.qk=d;
}++chains;F lo=n,hi zi F depth=(ctrl&2)?dmin+eA(dband):4+eA(14);Move trail[64]; z5 Book book;copy_n(z5 quota,2,z5 balance);qj forbid=[&](F e){ zu zq e],y=zq e zQ;F*p=&W zO;book.mark(*p,-z5 S*(1+z5 now)zp; I T=(ctrl&1)?blockT:X*(heat*(1.-qK)+.006*qK);es keep,origin=qi; I orig=qi.qc(),record=qw;I kbest=-1e100;F changed zi qN::Pending qp{}; Pend::Hold wait{},saved{};qe switched=J,armed=J,had=J,waiting=J,contains=J; qe visited=J,pickedBackup=J zK k zi k<depth zh k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide); r.temp=X*gumb*(1.-roll*qK)*uni zt r.coeff=qi.g*invB;z5 now=k;r.prepare(wait,k+2<depth,k);r.scan zt zb k&&rescueMode&&trail[k zY.b==trail[k zY.c&&z5 balance z2&&eA(100)<rescueProb){qj p=&trail[k zY; zb rescueMode>1){cross<1>(r,p);cross<-1>(r,p zp qv zb rng()&1)cross<1>(r,p);qv cross<-1>(r,p zp zb eA(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins zD k)Site::note(r.qk,r.qE); zb qp.valid){ev Y qN zh offered;I continuation=qp.paid+zm 0.,r.qE); qe back=continuation+margin*X<qp.alt+Site::bonus(qp.otherPivot z9 mode==2)back=back&&k<=2; zb mode==3)back=back&&qK>.42 zD back){ ++rewound;qp.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=qr; r.move=qp.other;r.qo=qp.otherPivot;r.qE=qp.alt;r.qB=-1.e100 zh qp.qa;} qp.valid=J;}zb r.qE<-1e10)qn;I qH=qi.qc zt F oldSize=book.used;z5 now=k; saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail zz=q;q.eval zt
forbid(q.a);forbid(q.b);forbid(q.d z9 q.b!=q.c)forbid(q.c);lo zS lo,q.a);hi=zm hi,q.d);q.apply()zh steps; qj update=[&](F i zy&w=W z1[zq i zQ];book.post(w);oldW z1=w;}; update(q.a);update(q.d);update(q.a+q.d-q.c z9 q.b!=q.c)update(q.a+q.d-q.b);er zt r.qk=r.qo; zb(Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.qk);I val=qi.qc zt Learn::sample(r.qk,val); zb val>kbest){keep=qi;kbest=val;changed=k+1;pickedBackup=visited;contains=switched zD visited)++qN::won;} zb qN::mode&&qp.qa<qN::maxBack&&r.qE-r.qB<qN::spread*X&&k+1<depth){ I paid=(val-qH)*qC zD paid<r.qB-qN::trigger*X){ qp.original=q;qp.other=r.backup;qp.base=oldSize;qp.paid=paid;qp.otherPivot=r.eh; qp.alt=r.qB-qN::faith*r.temp*3.;qp.valid=qr zw zb(steps&63)==0||ea-en>=250000){now=zo;en=ea zD now>=qs)qn;}zb ctrl&4){ I residual=(val-orig)*qC-zg 0,W[zq r.qk]][zq r.qk zQ]); zb(Pend::mode&4)&&k+1<depth)residual+=wait.rebate zt zb residual<-(cut*X+branchTax*T)&&!qp.valid)qn zw book.undo zt zb Learn::qa)Learn::finish(Learn::qa>=depth)zh attempt; zb changed&&kbest>orig+T/qC*logt[rng()&65535]){qi=keep zD kbest!=orig){++accepted;turn+=changed;}qv++same; zb qw>record){++improves zD contains)++Pend::records zD pickedBackup)++qN::descended zw qv{++stuck; qi=origin;}zb(ctrl&1)&&attempt>=cperiod){I target=goal*pow(1.-qK,coolPow)+targetEnd; blockT=et(blockT*exp(speed*(target-I(accepted)/attempt)),.004*X,tmax*X);accepted=attempt zi} zb(ctrl&8)&&qi.qc()<qw-24.*T/qC){qi=qJ;lo zi hi=n;}zb hi>lo zM(hi-lo)*12>n)ed zt
qv rebuild(lo+1,hi)zK i=lo;i<=hi zh i)z7;}Learn::sync(zp}Y Fray{ ev Y Flux;F task zJ bound zJ slack zJ qW zj zJ ht[CAP*8];ll must zJ passes,qV,arcs,trims; Mask by zj;qq Pick{ll qc;U ef;F ez,k;}qt[CAP*2];F cutoff(F t,qb Mask&qL zy d=t-1; for(;;zy b=qW zx[d],unselected zi zB<8 zh i)unselected+=__builtin_popcountll(qL zR&by[b]zR); F qa=t-1-(b-slack[b])+unselected zD qa==slack[b])G b zD qa<0||qa>=d)G 0;d=qa zw qe solve(I qs,F cap,qe qY,ll ceiling){++passes;Group*qO=GA,*qo=GB; Group&qT=qO z2;qT={};F qR zJ l zJ o zJ p zJ freq zN;zE zA task zd=i; o zd=qY?zZ p:zZ o;p zd=qY?zZ o:zZ p;}sort(task+1,task+n+1,[&](F x,F y){ F z=o zf*p zn-o zn*p zf;G z?z<0:x<y;});zB zc zA cnt zd zi need zd={};qS zd={};by zd={};} U total=0,seed0=479811351;ll low=Cbase;op z2 zi zE zA zu task zd;qR zf=i; bound zd=qY?n+1-ze l:z4;l zd=qY?n+1-z4:ze l; ++freq[bound zd];qS[l zd]zW i);by[bound zd]zW i z9!(i&31))qT.pre[i/32]=total; op zd=(U(p zf)<<32)+o zf;low+=ll(F(total))*p zf;total+=op zd;seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17; token zd=seed0;qT.qL zW i);qT.ef^=token zd;}zE zA zu task zd;must zd zi z8<i zh j zy y=task zl zD bound zd<=l zl||(qY?anc zO:ep zO)) must zd+=o zf*p zn-o zn*p zf;}low+=must zd;qb qj&ec=qY?ze suc:ze pre; zb ec.empty())qT.eu zW i)zK y:ec){ F j=qR zn zD!need zd zX j)){need zd zW j);succ zl[cnt zl++]=i zw freq zd+=freq[i zY;slack zd=i-freq zd; zC<8 zV{qS zd.a zl|=qS[i zY.a zl;by zd.a zl|=by[i zY.a zl zw zb low>ceiling zk
za t=n;t;--t)za d zi d zc d)qW zx[d]=slack zx<=d?t:qW[t zQ[d]; zC<=n/8 zV za k zs k<256 zh k zy i=j*8+qu(k);table zl zz=table zl[k&(k-1)]+(i<=n?op zd:0 zp F qa=1,sz=8;qd(sz<8*cap)sz*=2;ek z2.dc=low;zF zb z3 F num zi ll worst=ceiling;ey(ht,0,sz*qU(F));qj prune=[&](){++trims; eq(qt,qt+cap,qt+num,[](qb Pick&a,qb Pick&b){ G a.qc==b.qc?a.ef<b.ef:a.qc<b.qc;});worst=qt[cap].qc;num=cap;ey(ht,0,sz*qU(F)); zC<num zh j zy u=qt zl.ef&(sz-1);qd(ht zT)u=(u z6&(sz-1);ht zT=j+1 zw zK g zi g<qa zh g){ zb!(g&63)&&z3 qj&z=qO[g];F b=cutoff(t,z.qL)zh qV;zB<8 zU U mask=z.eu zR&qS zx zR&by[b]zR;qd(mask zy k=i*64+qh(mask);mask&=mask-1 zh arcs; U a=qH(z,k);ll extra=ll(F(op zz))*F(a>>32)-ll(F(a))*F(op zz>>32)-must zz; ll v=ek[g].dc+extra zD v>worst)R;U ef=z.ef^token zz;F u=ef&(sz-1);qd(ht zT){ qj&old=qt[ht zT zY zD old.ef==ef){Mask x=z.qL,y=qO[old.ez].qL;x.del(k);y.del(old.k); zb!memcmp(&x,&y,qU x))qn;}u=(u z6&(sz-1 zp zb!ht zT){ht zT=++num;qt[num zY={v,ef,g,k};} qv zb v<qt[ht zT zY.qc)qt[ht zT zY={v,ef,g,k}zD num==cap*2)prune(zp}}zb!num zk zb num>cap)prune zt qa=num;zC<num zV{qj u=qt zl;F k=u.k; links zx zl=(u.ez<<9)|k;ek zl.dc=u.qc; qj&y=qo zl;y=qO[u.ez];y.ef=u.ef;y.qL.del(k);y.eu.del(k)zK d zi d<cnt zz zh d){ F v=succ zz[d]zD!y.qL.ex(need[v]))y.eu zW v zp za d=(k>>5)+1;d<=n/32 zh d)y.pre[d]-=op zz;} swap(qO,qo zp es q=qi zK i=n,h zi i;--i zy z=links zd[h];q.a[qY?n+1-i:i]=task[z&511];h=z>>9;} q.ew zt zb q.c!=ek z2.dc||q.c>ceiling zk qe eB zN;zE zA
zu q zR zD!x||x>n||eB zf||ze l>i||z4<i zk zL zb!eB zn zk eB zf=qr;}qi=q;er zt G qr;}qm find(I qs){za cap:{128,1024,4096})za r zi r<2 zh r){ zb qx||zo>=qs)G;solve(qs,cap,r,cap==128?qz.c:B zp}}Y Peel{ev Y Flux; qe pilot(qb qg<F>&p,F*qH,F*after,I qs,es&res){qA F Q=11; F n0=p.qI(),q=0,l[Q]={},a[Q]zJ o[Q]zN,band zN,qG zN,need0 zj[Q]={};U weight[Q],prod zs{ ev Y Cup zK zr<=n0;i++){owner zd=nxt zd=degree zd zi zI=i+1;j<=n0;j++)zb ep[qz.a[p[i zY]][qz.a[p[j zY]])target zd[degree zd++]=j;} za i=n0;i;--i)++en,augment(i)zK zr<=n0;i++)zb owner zd)nxt[owner zd]=i; za zr<=n0;i++)zb!owner zd zM q==Q zk zI=i;j;j=nxt zl zy y=qz.a[p[j zY]; o[q][l[q]zQ=o[q][l[q]]+zH o;a[q][l[q]++]=y;}q++zw F qW zN,low zJ high zj zK k zi k<n0;k++){ zb k)band zz=band[k zY+(p zz!=p[k zY z6 zD k&&band zz!=band[k zY)qW[band zz]=k;qG[band zz]=k; zu qz.a[p zz];low zf zi high zf=n0-1;qd(low zf<n0&&!cand[low zf]zX x))low zf++; qd(high zf>=0&&!cand[high zf]zX x))high zf--;}zb q<2 zk F m=band[n0 zY,D=0,off[Q][Q]; zB<q;i++){weight zd=prod zD prod>(~U(0))/(l zd z6 zk prod*=l zd+1; zC<i;j++)off zP=D,D+=(l zd z6*(l zl z6; za k:p)za y zi y<l zd;y++)zb anc[qz.a zz][a zd zn])need0[qz.a zz]zd=y+1;}qb ll INF=1LL<<60; zb ll(D)*(m z6>1300000||m>12||ll(n0 z6*D>4500000 zk F base[Q],span zi zB<q;i++)base zd=span,span+=l zd+1;qg<ll>d((m z6*D),f((m z6*D),qP(m*span*q),mu(qP.qI()); ll tilt zN;qj pos=[&](F b,F i,F s,F j){G((b*span+base zd+s)*q+j zp; qj step=[&](F k,F i,F s,F j,F t zy y=a zd[s];qj&x=V zn;
qe fail=need0 zn zl>t||zm{s+t,low zn,qW[band zz]})>zg{s+t+n0-l zd-l zl,high zn,k}); G 4000000000LL*fail+ll(o zd[s]+qH zz+(q-1)*o zl zx)*x.p+ll(after zz)*x.o;}zK b zi b<m;b++){ F v=qG[b];F gp=after[v]-after[v zQ,go=qH[v zQ-qH[v];zB<q;i++){ll x zi za z zs z<=l zd;z++){ qj&u=V[a zd[z zY];x+=ll(gp)*u.o-ll(go)*u.p;zC<q;j++)zb i!=j)qP[pos(b,i,z,j)]=-x zw}F rounds=m?20:0; za it zi it<=rounds;it++){fill(d.qM(),d.qs(),INF);fill(f.qM(),f.qs(),INF);fill(mu.qM(),mu.qs(),INF); za zr<q;i++)zC<i;j++zy w=l zl+1,h=off zP;d[h+D*m+l zd*w+l zl]=f[h]zi za b=m;b>=0;b--)za s=l zd;s>=0;s--)za t=l zl;t>=0;t--zy r=h+D*b+s*w+t,k=qG[b];ll&v=d[r]; zb b<m)v=d[r+D]+qP[pos(b,i,s,j)]+qP[pos(b,j,t,i)]zD s<l zd)v zS v,d[r+w]+step(k,i,s,j,t)); zb t<l zl)v zS v,d[r zQ+step(k,j,t,i,s)zp zb it<rounds)za b zi b<m;b++)za s zi s<=l zd;s++)za t zi t<=l zl;t++){ F r=h+D*b+s*w+t,k=qG[b],u=pos(b,i,s,j),v=pos(b,j,t,i z9 s<l zd)f[r+w]zS f[r+w],f[r]+step(k,i,s,j,t)); zb t<l zl)f[r zQ zS f[r zQ,f[r]+step(k,j,t,i,s));ll z=f[r]+qP zT+qP[v];f[r+D]zS f[r+D],z);z+=d[r+D]-d[h]; mu zT zS mu zT,z);mu[v]zS mu[v],z zp zb z3}za b=m-1;b>=0;b--zy lim=qG[b]+1; qg<ll>u(span),pref((q z6*(lim z6,INF),suf(pref);zB<q;i++)za s zi s<=l zd;s++){ zC<q;j++)zb j!=i)u[base zd+s]-=qP[pos(b,i,s,j)];}F W=lim+1;pref z2=suf[q*W]zi za k zi k<q;k++)za y zi y<=lim;y++zy a=k*W+y,z=(q-k)*W+y zD pref[a]!=INF)za s zi s<=zg l zz,lim-y);s++) pref[a+W+s]zS pref[a+W+s],pref[a]+u[base zz+s]z9 suf[z]!=INF)za s zi s<=zg l[q-1-k],lim-y);s++)
suf[z-W+s]zS suf[z-W+s],suf[z]+u[base[q-1-k]+s]zp tilt[b]=tilt[b zQ+pref[q*W+lim]zD it==rounds)R; zB<q;i++)za s zi s<=l zd;s++){ll h=INF; za v zi v+s<=lim;v++)zb pref[i*W+v]!=INF&&suf[(i z6*W+lim-s-v]!=INF) h zS h,pref[i*W+v]+suf[(i z6*W+lim-s-v]z9 h==INF)R;ll avg=h+u[base zd+s]-pref[q*W+lim]; zC<q;j++)zb i!=j)avg+=mu[pos(b,i,s,j)];zC<q;j++)zb i!=j){ F k=pos(b,i,s,j);ll z=(avg/q-mu zz)/(m z6;qP zz+=z zD abs(qP zz)>(1LL<<45)zk}}}} qg<ll>().swap(f);qg<ll>().swap(d);qg<ll>cal((n0 z6*D)zK zr<q;i++)zC<i;j++){ F w=l zl+1,h=off zP zK k=n0-1;k>=0;k--zy b=band zz,hole=qG[b]==k&&b<m; za s=l zd;s>=0;s--)za t=l zl;t>=0;t--zy r=h+D*k+s*w+t;qj get=[&](F x,F y){ G cal[D*(k z6+h+x*w+y]+(hole?qP[pos(b,i,x,j)]+qP[pos(b,j,y,i)]:0LL zp;ll z=get(s,t); zb k==s+t+n0-l zd-l zl)z+=4000000000000LL; zb s<l zd&&cand zz zX a zd[s])&&need0[a zd[s]]zl<=t)z zS z,get(s+1,t)+step(k,i,s,j,t)); zb t<l zl&&cand zz zX a zl zx)&&need0[a zl zx]zd<=s)z zS z,get(s,t z6+step(k,j,t,i,s));cal[r]=z zw zb z3}qq Item{ll paid;U key;F qQ,ez;};qg<Item>row={{0,0,0,-1}}; F ht zS n0+2,19);qg<F>index(1<<ht);qg<pair<ll,F>>heap={{0,0}};F num zi qd(!heap.empty()){ pop_heap(heap.qM(),heap.qs());qj[f,g]=heap.back zt heap.pop_back zt zb row[g].qQ<0)R; row[g].qQ=~row[g].qQ zD!(++num&255)&&z3 Item qi=row[g];F x[Q],k=0,mass zi zB<q;i++)x zd=qi.key/weight zd%(l zd z6,k+=x zd,mass+=o zd[x zd]zD k==n0){res=qz; qd(k)res.a[p[--k]]=~row[g].qQ,g=row[g].ez;G qr;}zB<q;i++)zb x zd<l zd){
F y=a zd[x zd]zD!cand zz zX y))R;qe ok=qr;zC<q;j++)zb x zl<need0 zn zl)ok=J; zb!ok)R;U key=qi.key+weight zd;F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht); qd(index[h]&&row[index[h]].key!=key)h=(h z6&((1<<ht)-1); ll fee=qi.paid+ll(mass+qH zz)*zH p+ll(after zz)*zH o zD!index[h]zM row.qI()>=200000){G J;} index[h]=row.qI zt row.ql({1LL<<60,key,0,0}zp F id=index[h];qj&u=row[id]zD u.qQ<0||u.paid<=fee)R; u={fee,key,y,g};F z0=k+1==n0?m:band[k zQ,h0=D*(k z6;ll key0=fee*(q-1)+tilt[z0]zh x zd; za z zs z<q;z++)zC<z;j++)key0+=cal[h0+off[z]zl+x[z]*(l zl z6+x zl];--x zd; zb heap.qI()>=450000 zk heap.emplace_back(-key0,id);push_heap(heap.qM(),heap.qs()zp}G J;} ll qV,arcs;F parts,done;qe leaf(qb qg<F>&p,I qs zy m=p.qI zt zb m<=1)G qr; F qR zJ qH zJ after zJ lo zJ hi zj;Mask all;zE i)qR[qz zR]=i; za i:p)all zW qz zR);U ef=0,random=37499816439ULL;zC<m zV{ zu qz.a[p zl],l=ze l,r=z4;need zf={}; zL zb all zX y))need zf zW y);qv l=zm l,qR zn z6; za y:ze suc)zb!all zX y))r zS r,qR zn-1); lo zf=l;hi zf=r zK t zi t<m zh t)zb l<=p zx&&p zx<=r)cand zx zW x); random^=random<<13;random^=random>>7;random^=random<<17;token zf=random;ef^=random;}F o=0,w zi zE i)zb!all zX qz zR))w+=V[qz zR].p zK i=1,t zi i zc zA zu qz zR; zb all zX x)){qH zx=o;after[t++]=w;}qv o+=ze o,w-=ze p;}es q zD pilot(p,qH,after,qs,q))goto publish;{ Mask dom zN zK z:p zy y=qz.a[z]zK h:p){zu qz.a[h]; zb y==x||hi zf>hi zn||anc zO||anc zn zf)R;qe ok=qr; za a:zH suc)zb all zX a)&&!ep zf[a]&&lo[a]<=hi zf){ok=J;qn;}zb!ok)R;
F a=zH o-ze o,b=ze p-zH p;ll d=ll(zH o)*ze p-ll(ze o)*zH p zD a<0||b<0 zM d<=0||m>96)R; za t zs t<=n&&d>=0 zh t)zb t!=x&&t!=y zy bottom=all zX t)?lo zx:qR zx,top=all zX t)?hi zx:qR zx; zb top>zm lo zf,lo zn)&&bottom<hi zf) d+=zg 0LL,ll(a)*V zx.p+ll(b)*V zx.o zp}zb d>0||(d==0&&x<y))dom zn zW x zp zb z3} qq State{Mask qL;U h;F head;ll val;};qg<State>a,b;qg<eo>trace; static F tab[1<<17];F qD zj;a.assign(1,State{all,ef,0,0});trace.clear zt za t zi t<m zh t){ qD zx=trace.qI zt zb qD zx>12000000 zk ey(tab,0,qU tab);b.clear zt zC<(F)a.qI()zh j zM!(++qV&63)&&z3 qj&u=a zl;Mask eu; za z zi z<8 zh z){U f=u.qL.a[z]&cand zx.a[z];qd(f zy y=z*64+qh(f);f&=f-1; zb!u.qL.ex(need zn))eu zW y zp}za z zi z<8 zh z){U f=eu.a[z];qd(f){ F y=z*64+qh(f);f&=f-1 zD eu.ex(dom zn))R zh arcs; ll qc=u.val+ll(u.head+qH zx)*zH p+ll(after zx)*zH o;Mask qL=u.qL;qL.del(y);U h=u.h^token zn; F id=h&131071;qd(tab[id]){qj&v=b[tab[id]zY zD h==v.h&&!memcmp(&v.qL,&qL,qU qL))qn; id=(id z6&131071;}zb!tab[id]zM b.qI()==65536 zk b.ql({qL,h,u.head+zH o,1LL<<61}); tab[id]=b.qI zt trace.ql(0 zp F k=tab[id]-1 zD qc<b zz.val)b zz.val=qc,trace[qD zx+k]=(j<<9)|y zw} zb b.empty()zk a.swap(b zp q=qz; za i=m-1,k zi i>=0;--zA eo h=trace[qD zd+k];q.a[p zd]=h&511;k=h>>9 zw publish: q.ew zt F eB zN;zE zA zu q zR zD x<1||x>n||eB zf||ze l>i||z4<i zk zL zb!eB zn zk eB zf zs}zb q.c<qz.c){qi=q;er(zp G qr;} qm run(I qs){qg<qg<F>>pending(1);zE i)pending z2.ql(i);
qd(!pending.empty()&&zo<qs){qj p=move(pending.back());pending.pop_back zt F m=p.qI(),a=0,b=0,qJ zi zB<m zh i zy lo=n,hi zi zI=i;j<m zV{qj&v=V[qz.a[p zl]];lo zS lo,v.l);hi=zm hi,v.r); zb i&&lo<=p[i zY)qn zD j+1<m&&hi>=p[j zQ)R;F d zS j+1-i,m-j-1+i z9 d>qJ)qJ=d,a=i,b=j+1 zw zb qJ){ pending.emplace_back(p.qM()+a,p.qM()+b);p.erase(p.qM()+a,p.qM()+b);pending.ql(move(p)zp qv{ ++parts;zC<m zV cand zl={};done+=leaf(p,qs zp}}}Y Trim{F dropped zi qe extra(F x,F y){ G z4<zH l||(ep zf&anc zn).any(zp qm run(){zG){ dropped+=erase_if(ze suc,[&](F y){G extra(x,y zp);erase_if(ze pre,[&](F y){G extra(y,x zp zp}} Y Basin{ ll f zj zJ debt zJ flo; F g zJ cnt zJ qR zJ par zJ profile; qq Link{float w;F a,b;}; F own(F x){qd(g zf!=x)x=g zf;G x;} qe groups(I qs,I rr,F lim,qe randomize){ qg<Link>edge;edge.reserve(6*n); zG){g zf=x;cnt zf zs zb!(x&15)&&zo>qs zk pair<float,F>near[6];F k zi za y zs y zc y)zb y!=x){ F gap=zm ze l,zH l)-zg z4,zH r); zb gap>n/4)R; I a=E zO.g-rr*E zO.e,b=E zn zf.g-rr*E zn zf.e; zb ep zn zf)a=-1e5 zD ep zO)b=-1e5; float w=randomize?float((x*9127u+y*8329u)^(x*y*371u)):float(zm a,b)+.28*zg a,b)-390*zm 0,gap)); zb profile==1){ qb qj&u=V zf,&v=V zn; ll ca=ll(u.o)*v.p,cb=ll(v.o)*u.p; I fee=zm 1,qJ.g)*invB;   a-=5.7*fee*zm 0LL,ca-cb)+.48*rr*E zO.e; b-=5.7*fee*zm 0LL,cb-ca)+.48*rr*E zn zf.e; qb F span=abs((u.l+u.r)-(v.l+v.r)); w=zm a,b)+.05*zg a,b)+18*zg n,span)-210*zm 0,gap); } zb k==6&&near[5].qW>=w)R;
F i zS k,5);qd(i&&near[i zY.qW<w)near zd=near[i zY,--i;near zd={w,y};k zS k+1,6); } zB<k zh i)edge.ql({near zd.qW,x,near zd.qB}); } sort(edge.qM(),edge.qs(),[](qb Link&u,qb Link&v){G u.w>v.w;}); for(qj a:edge){zu own(a.a),y=own(a.b z9 x!=y&&cnt zf+cnt zn<=lim zM cnt zf<cnt zn)swap(x,y);g zn=x;cnt zf+=cnt zn zw zG)qR zf=own(x); G qr; } qe decode(es&q,I qs,F arm,I key,qe clustered){ ll dt zj;F due zN,eB zN,remain zN,M zN;copy_n(debt,n+1,dt); F p=0,qQ zi ll low=flo;I ref=zm 1,qJ.g),rr=ref*.000002,cf=ref*invB*key; zG){++due[z4];p+=ze p;eB zf=ze pre.qI()zh remain[qR zf];} zF zb!(t&7)&&zo>qs zk F c=0,b=n;zI=t;j zc j){c+=due zl zD c==j-t z6{b=j;qn zw F x zi ll pay zi I v=-1e99; za y zs y zc y)zb eB zn==0&&zH l<=t&&zH r<=b){ ll advance=ll(zH o)*(p-zH p)-dt zn zD low+advance>B)R; I h=E[qQ]zn.g-rr*E[qQ]zn.e-cf*advance; zb clustered){ qb F a=qR zn,z=qR[qQ]; zb qQ&&a==z)h+=35000;  zb remain[a]>0)h+=arm*1300.*zg 14,remain[a]-1); h+=3600.*M[a]/zm 1,remain[a]); } zb h>v)v=h,x=y,pay=advance; } zb!x zk q.a zx=qQ=x;--due[z4];low+=pay;p-=ze p;eB zf=-1;--remain[qR zf]; za y:ze suc zM!--eB zn)++M[qR zn];} za y zs y zc y)zb eB zn>=0)dt zn-=f zO; } q.ew zt zb q.c!=low||q.c>B zk F seen0 zN; zF zu q.a zx zD!x||seen0 zf||ze l>t||z4<t zk zL zb!seen0 zn zk seen0 zf=t;} G qr; } qe pairStart(I qs,es*out,qe*ok){ flo=Cbase;fill_n(debt,n+1,0); zG)za y=x+1;y zc y){ ll a=ll(ze o)*zH p,b=ll(zH o)*ze p; ll k=ep zO||z4<=zH l?a:ep zn zf||zH r<=ze l?b:zg a,b);
f zO=f zn zf=k;debt zf+=k;debt zn+=k;flo+=k; } za arm zi arm<2 zh arm){ profile=arm; I left=zo,stop=arm?qs:left+(qs-left)*.48; ok[arm]=J; I score=-1e99; zb!groups(stop,zm 1,qJ.g)*.000002,arm?30:10,J))R; za z zi z<2&&zo+.006<stop zh z){ es q; zb decode(q,stop,1+z,arm?(.87+.5*z):(.35+.4*z),qr)&&q.qc()>score){out[arm]=q;score=q.qc zt ok[arm]=qr;} } }
#ifdef TRACE_TWIN
zb ok z2&&ok[1]){ F pos zN,succ zN;F far=0,adj zi zF pos[out z2.a zx]=t zD t<n)succ[out z2.a zx]=out z2.a[t zQ;} zF far+=abs(t-pos[out[1].a zx])>=zm 1,n/6 z9 t<n)adj+=succ[out[1].a zx]!=out[1].a[t zQ;} fprintf(stderr,"TWIN far %d new %d charge %lld %lld risk %d %d score %.9f %.9f\n",far,adj,out z2.c,out[1].c,out z2.e,out[1].e,out z2.qc(),out[1].qc()); }
#endif
G ok z2||ok[1]; } }

Y FarAntichain{ F pos zJ lo zJ hi zJ qG zJ member zj; I el zj zj; qq Jump{F to;I g;}; qe apply(qb es&qT,qb F*cycle,F k,es&out){ out=qT; zC<k zV{ zu member[cycle zl],t=qG[cycle[(j z6%k]]; zb t<lo zf||t>hi zf zk out.a zx=x; } out.ew zt zb out.c>B zk F ptr zN; zE zA zu out zR zD!x||ptr zf||i<ze l||i>z4 zk za p:ze pre)zb!ptr[p]zk ptr zf=i;} G qr; } qe search(qb es&qT,es&out,I stop,F rep){ zE i)pos[qT zR]=i; qg<pair<I,F>>eb; zG){ lo zf=ze l;hi zf=z4; za u:ze pre)lo zf=zm lo zf,pos zT z6; za u:ze suc)hi zf zS hi zf,pos zT-1); zb hi zf-lo zf<zm 2,n/12))R; I len=hi zf-lo zf; I shape=rep==0?len:rep==1?zg pos zf-lo zf,hi zf-pos zf)*2.:zm pos zf-lo zf,hi zf-pos zf); eb.emplace_back(shape,x); } sort(eb.rbegin(),eb.rend()); bitset<N>ban; F k zi for(qj[w,x]:eb)zb!ban zf){ ban|=anc zf|ep zf;ban zW x); F t=pos zf zD t>1)ban zW qT.a[t zY z9 t<n)ban zW qT.a[t zQ); qG zz=t;member[k++]=x zD k==72)qn; } zb k<3 zk qg<Jump>jump[72]; zB<k&&zo<stop zU zu member zd,from=qG zd;ll fee zN; ll p=0,o zi zF fee zx=ll(ze o)*p-o*ze p; F y=qT.a zx;p+=zH p;o+=zH o; } qb I risk=zm 1,qT.g)*.000002,qC=zm 1,qT.g)*invB; zC<k zV zb i!=j&&lo zf<=qG zl&&qG zl<=hi zf){ F to=qG zl,y=member zl,u=qT.a[to zY,v=to==n?0:qT.a[to zQ; qj a=E zT zf+E zf[v],b=E zT zn+E zn[v]; I z=a.g-b.g-risk*(a.e-b.e)+qC*(fee[to]-fee[from]); el zP=z;jump zd.ql({j,z}); } sort(jump zd.qM(),jump zd.qs(),[](qj a,qj b){G a.g>b.g;}); } I val=qT.qc zt qq Beam{F a[9]={},n zi I v zi bitset<72>used;}; qg<Beam>A,Bb;
za z zi z<k&&zo+.001<stop zh z){ Beam s;s.a z2=z;s.n zs s.used[z]=qr; A.assign(1,s); za depth zs depth<=7&&!A.empty()&&zo<stop zh depth){ Bb.clear zt for(qj st:A){ F u=st.a[st.n zY,visited zi for(qj[v,g]:jump zT){ zb v==z&&st.n>=3){ es cand; zb apply(qT,st.a,st.n,cand)&&cand.qc()>val){ val=cand.qc zt out=cand;
#ifdef TRACE_FAR
fprintf(stderr,"FAR win len %d gain %.9f\n",st.n,val-qT.qc());
#endif
} } zb st.used[v]||visited++>=7)R; qj q=st;q.a[q.n++]=v;q.used[v]=qr;q.v+=g; Bb.ql(q); } } zb Bb.qI()>12){ eq(Bb.qM(),Bb.qM()+12,Bb.qs(),[](qj a,qj b){G a.v>b.v;}); Bb.resize(12); } A.swap(Bb); } } G val>qT.qc()+1e-12; } }

F main(){read zt qz.c=1LL<<62;construct(0. z9 n>1){zB<65536 zh i)logt zd=log((i+.5)/65536.); zB<8&&(!qx||i<2)zh i)construct(uni()*.25 z9!qx){Density::compute zt construct(0.,qr); zb!qx){qi=qz;tiled(LIMIT*.8 zp zb!qx)Frame::eg(LIMIT*.81 z9!qx)Peel::run(LIMIT*.26); zb!qx)Fray::find(LIMIT*.68 zp qi=qz;ed zt zb!qx)anneal(zo,LIMIT,qr); zb qx&&zo+.002<LIMIT){Trim::run zt qi=qJ;ed zt lists(Q+n*85000.);I fr=.09; initSpan zt I now=zo,qs=now+(LIMIT-now)*.115; qe warmed=J; zb LIMIT-now>3.5){ es q[2];qe ok[2]; zb Basin::pairStart(zg now+.105,qs-.20),q,ok)){ F qW=ok z2?0:1,qB=ok[1]?1:0;
#if defined(BEST_ONLY)
zb ok z2&&ok[1]&&q[1].qc()>q z2.qc())qW zs qB=qW;
#elif defined(SINGLE)
qB=qW;
#endif
#ifndef WITHOUT_EXCHANGE
I lim zS zo+.083,qs-.18); zb zo+.008<lim){ es challenger; za r zi r<2&&zo+.005<lim zh r){ F i=r?qB:qW;I part=r?lim:zo+(lim-zo)*.48; zb FarAntichain::search(q zd,challenger,part,r)){
#ifndef SHADOW_EXCHANGE
q zd=challenger;
#endif
} } }
#endif
I t=zo,mid=t+(qs-t)/2.; uint64_t z=seed; qi=q[qW];er zt ed zt anneal(t,mid,J); seed=z^0x9E3779B97F4A7C15ULL; qi=q[qB];er zt ed zt anneal(zo,qs,J); warmed=qr; } } zb!warmed)anneal(zo,qs,J); chained(LIMIT zp}qj&res=qx?qJ:qz; zE i)printf("%d%c",res zR," \n"[i==n]zp
