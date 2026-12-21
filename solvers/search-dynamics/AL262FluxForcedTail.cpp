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
#pragma GCC optimize("O3,unroll-loops")
#define F int
#define G return
#define I double
#define J for
#define M if
#define R edgeScale
#define X continue
#define Y false
#define Z inline
#define aa count
#define ab const
#define ac namespace
#define ad next
#define ae void
#define af Ledger
#define ag min
#define ah pivot
#define ai bool
#define aj __builtin_ctzll
#define ak mandatory
#define al struct
#define am break
#define an cur
#define ao __builtin_ctz
#define ap else
#define aq while
#define ar true
#define as bestVal
#define au price
#define av limit
#define aw bits
#define ax weak
#define ay value
#define az constexpr
#define aA auto
#define aB rescue
#define aC prev
#define aD max
#define aE live
#define aF push_back
#define aG vector
#define aH slot
#define aI highest
#define aJ end
#define aK arcHistory
#define aL items
#define aM clamp
#define aN cap
#define aO active
#define aP alternate
#define aQ tryIt
#define aR Group
#define aS size
#define aT second
#define aU read
#define aV memcpy
#define aW cursor
#define aX __builtin_popcount
#define aY scanned
#define aZ rightEnd
#define a0 release
#define a1 priority
#define a2 mobility
#define a3 delta
#define a4 choices
#define a5 best
#define a6 val
#define a7 sizeof
#define a8 rest
#define a9 pre
#define ba move
#define bb last
#define bc future
#define be cost
#define bf side
#define bg rank
#define bh pool
#define bi head
#define bj support
#define bk leftEnd
#line 15
using ac std;using ll=long long;az F N=508;I LIMIT=4.52;
Z I cpu(){G clock()*(1./CLOCKS_PER_SEC);}ac Input {char buf[1<<16];F x=0,y=0;
Z F ad(){M(x>=y){x=0;y=(F)fread(buf,1,a7 buf,stdin);M(!y)G 0;}G buf[x++];}
ll aU(ai f=Y){F c=ad();aq(c<=32&&c)c=ad();ll a=0;aq(c>='0'&&c<='9'){a=a*10+c-'0'; c=ad();}
M(f){F k=1000;a*=k;M(c=='.'){c=ad();aq(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=ad();}}}G a;}}
uint64_t seed=14536031621304249141ULL;Z uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G (uint32_t)seed;}
Z F pick(F n){G F((uint64_t(rng())*n)>>32);}Z I uni(){G (rng()+.5)*0x1p-32;}
al Edge{F g,e;};Z Edge operator+(Edge a, Edge b){G {a.g+b.g,a.e+b.e};}
Z Edge operator-(Edge a, Edge b){G {a.g-b.g,a.e-b.e};}al Node{F l,r,o,p;aG<F> a9,suc;};
F n,m;ll B,Cbase;I invB;Node V[N];F Q; Edge E[N][N];F top[N],nt;bitset<N> anc[N],desc[N];F dl[N];
al Plan {F a[N]={};ll c=0; F g=0,e=0;ae assess(){c=Cbase;g=Q;e=0;ll o=0;J(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
I ay()ab{G (g==0&&n>1?-60.:log((I)aD(g,1)))-c*invB-.000002*e;}} an,a5,cheap;
I as=-1e60;ai feasible=Y;ae aU(){using Input::aU;n=aU();ll L=aU(); B=aU();invB=1./B;
J(F i=1;i<=n;++i){Q+=aU(1);Node& h=V[i];h.o=aU();h.p=aU(); Cbase+=L*h.p+aU()*h.o;}
J(F i=1;i<=n;++i)J(F j=1;j<=n;++j)E[i][j].g=aU(1);
J(F i=1;i<=n;++i)J(F j=1;j<=n;++j)E[i][j].e=aU(1);m=aU();
J(F i=1;i<=m;++i){F u=aU(),v=aU();V[u].suc.aF(v);V[v].a9.aF(u);}F cnt[N];
J(F i=1;i<=n;++i){V[i].l=aU();V[i].r=aU();M(!(cnt[i]=(F)V[i].a9.aS()))top[nt++]=i;}J(F i=0;i<n;++i){
F x=top[i];V[x].l=aD(V[x].l,1+(F)anc[x].aa());
J(F y:V[x].suc){V[y].l=aD(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=ar;M(!--cnt[y])top[nt++]=y;}}
J(F i=n-1;i>=0;--i){F x=top[i];V[x].r=ag(V[x].r,n-(F)desc[x].aa());
J(F y:V[x].a9){V[y].r=ag(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=ar;}++dl[V[x].r];}}ae retain(){
M(an.c<cheap.c) cheap=an;M(an.c<=B){I v=an.ay();M(v>as){feasible=ar;a5=an;as=v;}}}
ac Density {al Arc{F u,rev;ll flow;};al Cut{aG<Arc> adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static az F S=0,T=N;ae add(F x,F y,ll aN){
adj[x].aF({y,F(adj[y].aS()),aN});adj[y].aF({x,F(adj[x].aS())-1,0});}ai bfs(){
memset(lev,0,a7 lev);lev[0]=1;q[0]=0;F h=0,t=1;aq(h<t){F x=q[h++];
J(aA &a:adj[x])M(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll aN){
M(x==T)G aN;J(F& k=pos[x];k<(F)adj[x].aS();++k){Arc& a=adj[x][k];M(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,ag(aN,a.flow));M(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z;}}}lev[x]=0;G 0;}ae run(){
aq(bfs()){memset(pos,0,a7 pos);aq(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;I pr[N];
ae split(ab aG<F>& s){ll O=0,P=0;++version;
J(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();M(s.aS()>1){
net.adj[0].clear();net.adj[N].clear();J(F x:s){ll z=V[x].p*O-V[x].o*P;
M(z>0)net.add(0,x,z);ap M(z<0)net.add(x,N,-z);J(F y:V[x].a9)M(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();aG<F> a,b;J(F x:s)(net.lev[x]?a:b).aF(x);
M(!a.empty()&&!b.empty()){split(a);split(b);G;}}I f=5.*P/(O+5.*P);J(F x:s)pr[x]=f;}
ae compute(){aG<F> all(n);iota(all.begin(),all.aJ(),1);split(all);}}ai tile(F l,F r,I aJ){
F k=r-l+1;M(k<2||k>20)G Y;F id[N]={},pr[21]={},ok[21]={};F a[21];
J(F i=0;i<k;++i){F x=an.a[l+i];a[i]=x;id[x]=1<<i;}J(F i=0;i<k;++i){
F x=a[i];J(F y:V[x].a9)pr[i]|=id[y];J(F j=0;j<k;++j)M(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
ab F L=1<<k;az ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;J(F s=0;s<L-1;++s)M(f[s]!=inf){M((s&8191)==0&&cpu()>aJ)G Y;
F v=ok[aX(s)]&~s;aq(v){F j=ao(v);v&=v-1;M(pr[j]&~s)X;
F t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;M(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
M(f[L-1]==inf)G Y;F z=L-1;J(F i=r;i>=l;--i){F j=from[z];z^=1<<j;an.a[i]=a[j];}G ar;}
ae tiled(I aJ){F rmax=0,l=1;J(F i=1;i<=n&&cpu()<aJ;++i){rmax=aD(rmax,V[an.a[i]].r);
M(rmax==i){tile(l,i,aJ);l=i+1;}}an.assess();retain();}ac Block {using Bits=bitset<N>;using U=uint64_t;
al Lot{U free[8]{},aE=0;F ad[N],aC[N],high=0,aW=0,bg=0;ae open(){ad[0]=1;J(F t=1;t<=n;++t){
ad[t]=t+1;aC[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);aE|=U(1)<<q;}aC[n+1]=n;}ae put(F x){
F q=x>>6;U aw=free[q]&(~U(0)<<(x&63));M(!aw){U mask=aE&(~U(0)<<(q+1));M(!mask){high=n+1;G;}
q=aj(mask);aw=free[q];}F j=q*64+aj(aw);free[q]^=aw&-aw;M(!free[q])aE^=U(1)<<q;
high=aD(high,j);M(j<=aW){--bg;M(j==aW)aW=aC[j];}ad[aC[j]]=ad[j];aC[ad[j]]=aC[j];}
F start(F d){M(d<=0)G 1;aq(bg<d)++bg,aW=ad[aW];aq(bg>d)--bg,aW=aC[aW];
G aW+1;}};Bits bj(ab F* jobs,F k){M(k<1||k>n)G {};F l=1,r=n+1-k;Bits pin,a9,post;
J(F i=0;i<k;++i){F x=jobs[i];M(pin[x]||a9[x])G {};l=aD(l,V[x].l-i);r=ag(r,V[x].r-i);M(l>r)G {};
pin.set(x);a9|=anc[x];post|=desc[x];}a9&=~pin;post&=~pin;M((a9&post).any())G {};F bi[N]{},link[N]{};
J(F i=1;i<=n;++i)M(!pin[i]){M(a9[i])l=aD(l,V[i].l+1);M(post[i])r=ag(r,V[i].r-k);F d=a9[i]?1:V[i].r;
link[i]=bi[d];bi[d]=i;}M(l>r)G {};Lot p;p.open();F m=0,a3[N]{};J(F b=1;b<=n;++b){
J(F j=bi[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;M(!m||p.high<h)X;
F lo=p.start(h-m),hi=ag(b+1,p.high);assert(lo>=1&&lo<=hi);++a3[lo];--a3[hi+1];}Bits ans;
J(F t=1,v=0;t<=r;++t){v+=a3[t];M(!v&&t>=l)ans.set(t);}G ans;}}ac Frame {az F K=20;
using U=unsigned;F left[N],right[N],regret[N][N],order[N][K],pred[N][K],aH[N],drop[N];
ll states,arcs,cuts;F width;ai tighten(I aJ){J(F i=1;i<=n;++i){M(!(i&31)&&cpu()>aJ)G Y;
aA bj=Block::bj(&i,1);M(bj.none())G Y;F a=1,b=n;aq(!bj[a])++a;
aq(!bj[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);J(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}G ar;}ll tab[K][2][1024];
Z ll at(F s,F c,F j){G regret[order[s][c]][order[s][j]];}ai solve(I aJ){width=0;
F id[N]={},base[N]={},used=0;fill(aH,aH+n+1,0);fill(drop,drop+n+1,0);J(F t=1;t<=n;++t){
J(F x=1;x<=n;++x)M(V[x].l==t){F h=ao(~U(used));M(h==K){width=K+1;G Y;}
width=aD(width,h+1);id[x]=h;used|=1<<h;J(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
aH[t]=used;used^=drop[t];}M(cpu()>aJ||!width)G Y;ll lower=Cbase;J(F i=1;i<=n;++i)J(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F a5=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:ag(u,v);
lower+=a5;regret[i][j]=aD(0,u-a5);regret[j][i]=aD(0,v-a5);}M(lower>B)G Y;
ab F aS=1<<width,aw=width/2,lo=1<<aw,hi=aS>>aw;F frequency[K+1]={},total=0,done=0;
aG<F> key(aS);J(F j=0;j<aS;++j)key[j]=frequency[aX(j)]++;J(F t=1;t<=n;++t){
done+=aX(drop[t]);base[t]=total;total+=frequency[t-done];}M(cpu()>aJ)G Y;
az ll inf=1LL<<61;aG<unsigned char> history(total);
aG<ll> be[]={aG<ll>(aS,inf),aG<ll>(aS,inf)};aG<F> aE[2];
be[0][0]=lower;aE[0].aF(0);J(F t=1;t<=n;++t){M(cpu()>aJ)G Y;
F a=(t-1)&1,b=1-a;aE[b].clear();ll constant[K];J(F h=0;h<width;++h)M(aH[t]>>h&1){F x=order[t][h],q=0;
J(F y:V[x].a9)M(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;J(F j=1;j<=n;++j)M(V[j].r>=t)z+=regret[x][j];
constant[h]=z;J(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,ao(j));
J(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,aw+ao(j));}J(F s:aE[a]){
M(!(++states&8191)&&cpu()>aJ)G Y;ll ay=be[a][s];be[a][s]=inf;
F a4=aH[t]&~s,must=a4&drop[t];M(must){M(must&(must-1))X;a4=must;}aq(a4){
F h=ao(a4);a4&=a4-1;M(pred[t][h]&~s)X;F ad=(s|(1<<h))&~drop[t];++arcs;
ll v=ay+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>aw];M(v>B){++cuts;X;}M(v>=be[b][ad])X;
M(be[b][ad]==inf)aE[b].aF(ad);be[b][ad]=v;history[base[t]+key[ad]]=h;}}
M(aE[b].empty())G Y;}Plan q=an;F s=0;J(F i=n;i;--i){F h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();M(s||q.c!=be[n&1][0]||q.c>B)G Y;F bg[N]={};
J(F i=1;i<=n;++i){F x=q.a[i];M(!x||x>n||bg[x]||V[x].l>i||V[x].r<i)G Y;
J(F y:V[x].a9)M(!bg[y])G Y;bg[x]=i;}an=q;retain();G ar;}ae aB(I aJ){
M(!tighten(aJ))G;an=cheap;tiled(aJ);M(!feasible)solve(aJ);}}I a1[N];
ae construct(I noise,ai iso=Y){F cnt[N],rem[N]={};I pri[N];ll O[N],P[N];J(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].a9.aS();aA& s=V[x].suc;
M(s.aS()>1)sort(s.begin(),s.aJ(),[&](F i,F j){G O[i]*P[j]<O[j]*P[i];});
J(F y:s)M(V[y].a9.aS()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
a1[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);M(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
J(F t=1;t<=n;++t){F av=t,q=0;aq(av<n&&(q+=rem[av])<av-t+1)++av;I key=-1.e80;F x=0;
J(F j=1;j<=n;++j)M(!cnt[j]&&V[j].l<=t&&V[j].r<=av&&pri[j]>key){x=j;key=pri[j];}
assert(x);an.a[t]=x;cnt[x]=-1;--rem[V[x].r];J(F y:V[x].suc)--cnt[y];}an.assess(); retain();}
F ix[N],po[N],pp[N],bk[N],aZ[N];F sl[N],sr[N];Edge lost[N];F tmp[N];Z F le(F x){
F v=bk[x];M(v)G v;v=V[x].l;J(F y:V[x].a9)v=aD(v,ix[y]+1);G bk[x]=v;}Z F ri(F x){
F v=aZ[x];M(v)G v;v=V[x].r;J(F y:V[x].suc)v=ag(v,ix[y]-1);G aZ[x]=v;}
Z ae rebuild(F l,F r,ai reset=Y){F* a=an.a;J(F i=l;i<=r;++i){
F x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
M(!reset){J(F u:h.a9)aZ[u]=0;J(F u:h.suc)bk[u]=0;}}lost[r]=E[a[r]][a[r+1]];}ae reset(){
memset(bk,0,a7 bk);memset(aZ,0,a7 aZ);rebuild(1,n,ar);}
Z ai shift(F b,F c,F d){M(!d)G ar;F* z=d>0?sr:sl;F h=abs(d);
J(F j=b+1;j<=c;++j)M(z[j]<h)G Y;G ar;}Z ai fwd(F a,F b,F d){
M(b==a+1)G ri(an.a[b])>=d;J(F i=b;i>a;--i){M(sr[i]<d-b)G Y;
J(F j:V[an.a[i]].suc)M(ix[j]>b&&ix[j]<=d)G Y;}G ar;}Z ai rev(F a,F c,F d){
M(c+1==d)G le(an.a[d])<=a+1;J(F i=c+1;i<=d;++i){M(sl[i]<c-a)G Y;
J(F j:V[an.a[i]].a9)M(ix[j]>a&&ix[j]<=c)G Y;}G ar;}al Move {F a,b,c,d;ll dc;Edge dx;
Z ai ok() ab {M(b==c){M(b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c);}
G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}Z ae eval(){F* p=an.a;M(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}ap{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Z ae apply(){F* p=an.a;F x=b-a,y=c-b,z=d-c;
M(!y){M(x<=z){aV(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);aV(p+a+z+1,tmp,x*4);}
ap{aV(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);aV(p+a+1,tmp,z*4);}}ap M(x==z){
J(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}ap{
aV(tmp,p+a+1,x*4);aV(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
aV(p+a+1,tmp+x,z*4);aV(p+c+z-x+1,tmp,x*4);}an.g+=dx.g;an.e+=dx.e;an.c+=dc;M(y&&x==z){
F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;J(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}ap rebuild(a+1,d);}};I R=1;F topK[N],nbr[N][N];ae lists(I au){I s=0,s2=0;F aa=0;
J(F i=1;i<=n;++i){aA h=[&](F j){G E[i][j].g-au*.000002*E[i][j].e;};F t=0;
J(F j=1;j<=n;++j)M(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
M(desc[i][j]&&(desc[i]&anc[j]).any()) X;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++aa;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){G h(x)>h(y);});topK[i]=t;}
M(aa)R=aD(50.,sqrt(aD(0.,s2/aa-(s/aa)*(s/aa))));}Z F span(F h){F t=rng()&7;
M(t<2)G h;M(t<5)G ag(h,12);M(t==5)G ag(h,4);G 1+pick(h);}
Z F length(){G 1+ao((rng()&0x3fff)|0x4000);}Z ai suggest(Move& u,F kind){
F i=1+pick(n),x=an.a[i];M(kind<4){ai dir=rng()&1;F h=dir?ri(x)-i:i-le(x);M(h<1)G Y;
F j=1+pick(span(h));M(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}ap{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}M(kind>=2&&j>1){
M(dir)u.c=u.d-1;ap u.b=u.a+1;}}ap M(kind<8){M(i==n)G Y;F j=i+1+pick(span(n-i));u.a=i-1;u.d=j;
M(kind<6){M(rng()&1)u.c=u.b=ag(i+length()-1,j-1);ap u.b=u.c=aD(i,j-length());}ap{
F l=length(),r=(rng()&1)?l:length();M(l+r>j-i+1)G Y;u.b=u.a+l;u.c=u.d-r;}}ap{
F k=topK[x];M(!k)G Y;F v=nbr[x][pick(ag(k,8+pick(48)))];F j=ix[v];M(i+1==j)G Y;
F t=length();M(i+1<j){M(rng()&1){u.a=i;u.b=u.c=j-1;u.d=ag(n,j+t-1);}ap{u.a=aD(0,i-t);u.b=u.c=i;u.d=j-1;}}ap{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?ag(i-1,j+t-1):aD(j,i-t);}}G ar;}ll tries=0,legal=0,applied=0;
I logt[65536];ae anneal(I start,I stop,ai be){M(!(stop>start))G;
I initial=be?2.5e8:R*.65;I terminal=be?4e4:R*.038;J(F batch=0;;++batch){
I f=(cpu()-start)/(stop-start);M(!(f<1.))am;I T=initial*pow(terminal/initial,f);J(F k=0;k<4096;++k){
Move v;++tries;M(!suggest(v,pick(be?8:12))||!v.ok())X;++legal;v.eval();M(!be&&an.c+v.dc>B)X;
I diff=be?-I(v.dc):v.dx.g-aD(an.g,1000)*(.000002*v.dx.e+v.dc*invB);
M(diff<0&&diff<T*logt[rng()&65535])X;v.apply();++applied;retain();M(be&&feasible)G;}}}
alignas(64) F W[N][N],oldW[N];I au;ac Mast {F lo[N],hi[N],k0[N],a3[N][N];ll y0[N][N];ae load(){
J(F x=1;x<=n;x++){F a=0,b=0;ll z=0;J(F i=1;i<=n;i++)M(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
M(anc[x][i]||V[i].r<=V[x].l){++a;}ap M(!desc[x][i]&&V[x].r>V[i].l){a3[x][b++]=c-d;z+=aD(0,d-c);}}
k0[x]=a;lo[x]=aD(a,V[x].l-1);hi[x]=ag(a+b,V[x].r-1);sort(a3[x],a3[x]+b);y0[x][a]=z;
J(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+a3[x][t];}}ll cone(F x,F y){
F a=aD(lo[x],lo[y]-1),b=ag(hi[x],hi[y]-1);M(a>b)G 1LL<<55;aq(a<b){F t=(a+b)/2;
M(a3[x][t-k0[x]]+a3[y][t+1-k0[y]]<0)a=t+1;ap b=t;}
F d=desc[x][y]||V[x].r<=V[y].l?0:aD(0,V[x].o*V[y].p-V[y].o*V[x].p);G aD<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];ae initW(){au=aD(an.g,1);F u[N]={},v[N]={};static ai good[N][N];
J(F x=1;x<=n;++x)J(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=ar;
J(F x=0;x<=n;++x)J(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*au*E[x][y].e);Mast::load();
J(F x=1;x<=n;x++)J(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(ag(R*.47,Mast::cone(x,y)*(au*invB*.22)));W[x][y]-=wk[x][y];}J(F it=0;it<3;++it){
J(F x=1;x<=n;++x){F a[N],t=0;J(F y=1;y<=n;++y)M(good[x][y])a[t++]=W[x][y]-v[y];
M(t){F h=ag(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}J(F y=1;y<=n;++y){F a[N],t=0;
J(F x=1;x<=n;++x)M(good[x][y])a[t++]=W[x][y]-u[x];
M(t){F h=ag(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;J(F x=0;x<=n;++x)J(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];Z I jitter(){uint32_t u=rng(),j=u&4095;M(j==4095)j=4096+((u>>12)&4095);
G noise[j];}long long chains,steps,imps,aY;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
ae initSpan(){J(F h=0;h<=10;++h)J(F x=1;x<=n;++x) spanCap[h][x]=h==10?n:ag(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,aK=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
al Arm {F floor[N],ad[N],mid[N],ok[N];} armF,armR;ac Pend {F mode=7,span=99,capacity=3;
I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;al Hold{
F aa=0,x[3],y[3];F pos(F j=0)ab{G j>=aa?-1:ix[x[j]];}
F debt(F j=0)ab{G j>=aa?0:aD(0,-W[x[j]][y[j]]);}I rebate()ab{
aA v=[&](F i){G aM(debt(i)-minimum*R,0.,ceiling*R);};G weight*v(0);}
ai apply(ab Move& q,F& p){F* a=an.a;F r[7],m=0,aC=-1;aA key=[&](F j){G oldW[a[j]];};
J(F i=0;i<aa;++i){F z=ix[x[i]];M(a[z+1]==y[i]){++held;r[m++]=z;M(aC<0)aC=z;}ap ++cut;}
ai changed=aC>=0&&key(aC)+margin*R<ag(0,key(p));M(changed){++promoted;p=aC;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;M(q.b!=q.c)r[m++]=q.a+q.d-q.c;aa=0;J(F i=0;i<m;++i){
F z=r[i],v=key(z);M(z==p||v>= -minimum*R)X;F j=aa;M(j==capacity&&oldW[x[j-1]]<=v)X;
M(j==capacity)--j;ap ++aa;aq(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}G changed;}};}ac af {az F S=1<<23;F now,quota[2]={51,51},balance[2];
I toll[2]={.30,.08};Z F code(F x){G (S/2-x)>>23;}Z F age(F i){G i!=now;}
Z F lift(F& a,F& b,F& c,F& d,F m){F r=code(m),aH=age(r);M(!balance[aH])G -1;
M(m==a)a+=r*S;ap M(m==b)b+=r*S;ap M(m==c)c+=r*S;ap d+=r*S;G aH;}al Entry{F *where,before;};
al Book{Entry a[512];F used=0;ae mark(F& x,F d){a[used++]={&x,x};x+=d;}ae undo(F b=0){
aq(used>b){aA [p,v]=a[--used];*p=v;}}ae post(F& x){M(x< -S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}al Repair {F f[3],g[3],owed;I extra=0.,discount=0.,low,aN;ai aO;
ae prepare(ab Pend::Hold& wait,ai two,F k=0){
owed=wait.aa;J(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=ag(250000,wait.debt(i));}
aO=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*R;aN=Pend::ceiling*R;
extra=beta*aD(g[0]+discount*aM(g[1]-low,0.,aN),discount*aN)+.01;}
Z I add(F a,F b,F c,F d,F x,F y,F z,F t=0){F aC[2]={},s=0;J(F i=0;i<owed&&s<2;++i){
F h=f[i];M(h!=a&&h!=b&&h!=c&&h!=d)aC[s++]=g[i];}F j=ag(x,y),k=ag(z,t),l=aD(j,k),m=ag(aD(x,y),aD(z,t));
F one=aM(-ag(j,k),0,250000),two=aM(-ag(l,m),0,250000);F p=aD({two,ag(aC[0],one),aC[1]});
G beta*(aD(0,aC[0]-one)+discount*aM(p-low,0.,aN));}F ah; I beta,temp,coeff;
I aI,aT;Move ba,backup;F ad,aP;Z ae offer(I h,F a,F b,F c,F d,F nx){
M(h>aI){aT=aI;backup=ba;aP=ad;aI=h;ba.a=a;ba.b=b;ba.c=c;ba.d=d;ad=nx;}ap{
aT=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;aP=nx;}}
template<ai reverse>Z ae aQ(F a,F b,F d){++aY;F* p=an.a;
F x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];F ax=ag(x,ag(y,z)),paid=-1;M(ax< -af::S/2){
F zero=0;paid=af::lift(x,y,z,zero,ax);ax=ag(x,ag(y,z));M(paid<0||ax< -af::S/2)G;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);M(an.c+dc>B)G;
I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*aD(-250000,ag(0,ax))-coeff*dc+temp*jitter();
M(paid>=0)h-=af::toll[paid]*R;M(aO&&h>aT-extra)h+=add(a,b,b,d,x,y,z);
M(h>aT)offer(h,a,b,b,d,ax==x?a:ax==y?d:a+d-b);}template<ai reverse>Z ae doSwap(F i,F j){
++aY;F* p=an.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F ax=ag(ag(x,y),ag(z,t)),paid=-1;M(ax< -af::S/2){paid=af::lift(x,y,z,t,ax);
ax=ag(ag(x,y),ag(z,t));M(paid<0||ax< -af::S/2)G;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);M(an.c+dc>B)G;
I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*aD(-250000,ag(0,ax))-coeff*dc+temp*jitter();
M(paid>=0)h-=af::toll[paid]*R;M(aO&&h>aT-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
M(h>aT)offer(h,i-1,i,j-1,j,ax==x?i-1:ax==y?i:ax==z?j-1:j);}
template<F bf>Z F flank(Arm& f,ab F *av,F tau){
ab F x=bf>0?ah:n-ah,bb=n-x;F *p=an.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
J(F t=1;t<=bb;++t){F i=x+t,j=bf>0?i:n+1-i;F a=bf>0?i:n-i,b=ah;
F tail=bf>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F bi=bf>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=bi-(oldW[p[a]]/2)>=tau;F left=bf>0?sl[j]:sr[j],right=bf>0?sr[j]:sl[j];
room[t]=troom=ag(troom,right);f.floor[t]=flat=ag(flat,left);F z=left;J(F y:(bf>0?V[p[j]].a9:V[p[j]].suc)){
F s=(bf>0?ix[y]:n+1-ix[y])-x;M(s>0)z=ag(z,s-1);ap M(bf<0)mid=ag(mid,-s);}block[t]=z;
M(bf<0)f.mid[t]=ag(mid,flat);}F top=0,take=bb+1,ad=bb+1,aa=0;F follow[N];J(F t=bb;t>=1;--t){
f.ad[t]=ad;M(f.ok[t])ad=t;follow[t]=take;M(in[t])take=t;}f.ad[0]=ad;J(F t=bb-1;t>=1;--t){
M(block[t+1]<t)stack[top++]=t+1;aq(top&&block[stack[top-1]]>=t)--top;
F aJ=ag(t+ag(room[t],av[t]),top?stack[top-1]-1:bb);aa+=aJ-t;M(f.ok[t]){
M(bf>0)J(F u=t+1;u<=aJ;++u)aQ<Y>(ah,ah+t,ah+u);
ap J(F u=t+1;u<=aJ;++u)aQ<ar>(ah-u,ah-t,ah);}ap{
M(bf>0)J(F u=follow[t];u<=aJ;u=follow[u])aQ<Y>(ah,ah+t,ah+u);
ap J(F u=follow[t];u<=aJ;u=follow[u])aQ<ar>(ah-u,ah-t,ah);}}G aa;}
Z ae filtered(ab F* av){F tau=F(-R*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=aY;F aa=flank<1>(armF,av,tau); aa+=flank<-1>(armR,av,tau);F aN=n-ah;
J(F t=1;t<=ah;++t){aN=ag(aN,armR.mid[t]);aq(aN&&armF.floor[aN]<t)--aN;M(!aN)am;
F aJ=ag(av[t],aN);aa+=aJ;M(armR.ok[t]){J(F u=1;u<=aJ;++u)aQ<Y>(ah-t,ah,ah+u);}
ap J(F u=armF.ad[0];u<=aJ;u=armF.ad[u])aQ<Y>(ah-t,ah,ah+u);}
aK=(aK*15+aa)/16;arcPairs+=aY-before;arcWould+=aa;}ae scan(){aT=aI=-1e100;
ab F* av=spanCap[pick(1000)<full?10:pick(10)];ab F x=ah;F* p=an.a;M(pick(100)<swapprob){
J(F i=aD(1,x);i<=ag(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);J(F j=l;j<=r;++j){
M(j<i-1){M(ri(p[j])<i)X;doSwap<ar>(j,i);}M(j>i+1){M(le(p[j])>i)X;doSwap<Y>(i,j);}}}}
M(arcMode==2||(arcMode&&aK>=arcGate&&pick(100)>=arcExact)){filtered(av);G;}ll from=aY;F aN=n;
J(F b=x+1;b<n;++b){aN=ag(aN,sr[b]);M(!aN)am;F aJ=ag(b+ag(aN,av[b-x]),n);
M(le(p[b+1])>x+1)X;aQ<Y>(x,b,b+1);J(F d=b+2;d<=aJ;++d){M(sl[d]<b-x)am;ai bad=Y;
J(F j:V[p[d]].a9)M(ix[j]>x&&ix[j]<=b){bad=ar;am;}M(bad)am;aQ<Y>(x,b,d);}}aN=n;
J(F b=x-1;b>0;--b){aN=ag(aN,sl[b+1]);M(!aN)am;F beg=aD(b-ag(aN,av[x-b]),0);M(ri(p[b])<x)X;
aQ<ar>(b-1,b,x);J(F a=b-2;a>=beg;--a){M(sr[a+1]<x-b)am;ai bad=Y;
J(F j:V[p[a+1]].suc)M(ix[j]>b&&ix[j]<=x){bad=ar;am;}M(bad)am;aQ<ar>(a,b,x);}}aN=n;
J(F a=x-1;a>=0;--a){aN=ag(aN,sr[a+1]);J(F j:V[p[a+1]].suc)M(ix[j]>x)aN=ag(aN,ix[j]-x-1);M(!aN)am;
F aJ=ag(n,x+ag(aN,av[x-a]));J(F d=x+1;d<=aJ;++d){M(sl[d]<x-a)am;aQ<Y>(a,x,d);}}
aK=(15*aK+F(aY-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>ai cross(Repair& f,ab Move* aB=nullptr){ab F x=D>0?f.ah:n-f.ah;F *p=an.a;
aA aH=[](F i){G D>0?i:n+1-i;};aA node=[&](F i){G p[aH(i)];};
aA au=[&](F i,F j){G D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
aA rm=[](F i){G D>0?sr[i]:sl[n+1-i];};aA lm=[](F i){G D>0?sl[i]:sr[n+1-i];};
al Chord {F a,c,v,w;I key;};Chord list[10];F aa=0;aA top=[&](F a,F c){M(!rm(a+1))G;
M(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)G;F v=au(a,c),w=au(c,a);M(aB){F ax=ag(v,w);
M(ax>= -af::S/2||af::code(ax)!=af::now||!af::balance[0])G;
ax==v?v+=af::now*af::S:w+=af::now*af::S;M(ag(v,w)< -af::S/2)G;
list[aa++]={a,c,v,w,0.};G;}M(ag(v,w)< -af::S/2)G;
I key=v+w-au(a,a)-au(c,c)-f.beta*ag(0,ag(v,w))*.83+f.temp*jitter();
M(aa==topChord&&key<=list[aa-1].key)G;F idx=aa<topChord?aa++:aa-1;
aq(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};M(aB){++ropen;
F h[]={aB->a,aB->a+aB->d-aB->b,aB->d};J(F j=0;j<3;++j)J(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];M((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}ap M(x<n){
J(F c=x+2;c<n;++c)top(x,c);J(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];ai won=Y;J(F u=0;u<aa;++u){
++chordReps;aA [a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;J(F d=c+1;d<=ag(n,c+widthChord);++d){
M(lm(d)<len)am;ai bad=Y;M(d>c+1)J(F y:(D>0?V[node(d)].a9:V[node(d)].suc)){
F t=aH(ix[y]);M(t>a&&t<=c){bad=ar;am;}}M(bad)am;hi=d;}M(hi==c)X;ml[c]=mr[c]=n;
J(F i=c-1;i>a;--i){ml[i]=ag(ml[i+1],lm(i+1));mr[i]=ag(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
J(F b=a+1;b<=ag(c-1,a+widthChord);++b){lim=ag(lim,rm(b));M(!lim)am;
J(F y:(D>0?V[node(b)].suc:V[node(b)].a9)){F t=aH(ix[y]);M(t<=c)umax=aD(umax,t);}M(umax>b)X;
F aJ=ag({hi,b+lim,b+len+mr[b]});J(F d=aD(c+1,b+len-ml[b]);d<=aJ;++d){M(b==a+1&&d==c+1)X;
++chordPairs;rpairs+=aB!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);M(an.c+dc>B)X;F m=au(b,d),t=au(d,b);
F ax=ag(ag(v,w),ag(m,t));M(ax< -af::S/2)X;
I z=v+w+m+t-au(a,a)-au(b,b)-au(c,c)-au(d,d)-f.coeff*dc-f.beta*aD(-250000,ag(ax,0))+f.temp*jitter();
M(aB){++rok;z-=af::toll[0]*R;}
M(f.aO&&z>f.aI-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);M(z>f.aI){
f.backup=f.ba;f.aP=f.ad;f.aT=f.aI;f.aI=z;won=ar;
M(D>0){f.ba.a=a;f.ba.b=b;f.ba.c=c;f.ba.d=d;}ap{f.ba.a=n-d;f.ba.b=n-c;f.ba.c=n-b;f.ba.d=n-a;}
F where=ax==v?a:ax==w?a+d-b:ax==m?d:a+d-c;f.ad=D>0?where:n-where;}}}}M(aB&&won)++rhits;G won;}
ac Learn {I out[N],in[N],err=0;ll samples=0,refreshed=0;al Note{F x,y,w;I ay;};
Note notes[128];F aa=0,every=2100,bb=0;F prior[N][N],blend=1;I rho=.039,seen=.1,debt=.25,ridge=.03;
ae init(){J(F i=0;i<=n;++i)aV(prior[i],W[i],a7 W[i]);}ae sample(F k,I ay){
F x=an.a[k],y=an.a[k+1];notes[aa++]={x,y,prior[x][y],ay};}ae finish(ai truncated){
I bc=notes[aa-1].ay;J(F i=aa-1;i>=0;--i){aA [x,y,w,ay]=notes[i];M(i+1<aa||!truncated){
I gap=(bc-ay)*au;I estimate=(-w+out[x]+in[y]);M(estimate>seen*R){
I e=aM(gap-estimate,-R,R);++samples;err+=abs(e);
out[x]=aM((1.-rho*ridge)*out[x]+rho*e,-debt*R,debt*R);
in[y]=aM((1.-rho*ridge)*in[y]+rho*e,-debt*R,debt*R);}}bc=aD(bc,ay);}aa=0;}
ae sync(){M(steps-bb<every)G;++refreshed;bb=steps;
F x[N],y[N];J(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
J(F i=0;i<=n;++i)J(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F* p=an.a;J(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}ac Flux {
az F CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;al Mask{U a[8]{};
ae set(F i){a[i>>6]|=U(1)<<(i&63);}ae del(F i){a[i>>6]&=~(U(1)<<(i&63));}
ai has(F i)ab{G (a[i>>6]>>(i&63))&1;}ai intersects(ab Mask& b)ab{
U v=0;J(F j=0;j<8;++j)v|=a[j]&b.a[j];G v!=0;}};al aR{Mask a8,ready;U a9[16],hash;F d,bi,alt;
ai anchor;};al Label{ll dc;I a6;float bg;F aC,group,k,ad;};aR GA[CAP],GB[CAP];
Label bh[ITEM],aE[CAP];F links[N][CAP],aH[HASH],aL,groups;Mask need[N],a0[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
I w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;ai rev;
F rounds=7,sequence=0;I a2=0,freedom=89;I used=0.,late=.862;
F beam=640,radius=120,av=12,preserve=1;Z F rk(F x){G rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;I tangent,gain;Plan parent;
F atB[N],rankB[N],preB[N],sucB[N];ai weighted=Y;I share=.285,shift=0.,bval[N];ae aP(){shift=0.;
J(F t=1;t<=n;++t){F x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;J(F i=0;i<=n;++i){I v=aD(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
Z I credit(F k,ab Mask& r){F x=sucB[k];I a=k==n||r.has(k+1)?arc[k]:mean;
I b=!x||r.has(x)?bval[k]:mean;G a+share*(b-a);}Z F diffB(ab aR& z,F t,F k){
G z.alt+z.a8.has(atB[t])-(rankB[k]<=t);}ae prepare(){F* p=an.a;
aR& root=GA[0];root={};root.anchor=ar;root.bi=0;aE[0]={0,0.,0.f,0,0,0,-1};groups=1;
I q=.000002*aD(an.g,1);coef=aD(an.g,1)*invB;mean=0.;U x=1399123439;J(F i=0;i<=n;++i){
a0[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;J(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*au*r)-q*r;
M(w[i][j]>=R*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*R;aP();J(F i=1;i<=n;++i){F u=p[rk(i)];ab Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);a0[aD(rev?n+1-h.r:h.l,i-radius)].set(i);ab aA& pred=rev?h.suc:h.a9;
M(pred.empty())root.ready.set(i);J(F v:pred){
F j=rk(ix[v]);M(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.a8.set(i);root.hash^=token[i];}
aE[0].a6=shift-credit(0,root.a8);J(F t=2;t<=n;++t)J(F q=0;q<8;++q)a0[t].a[q]|=a0[t-1].a[q];
U total=0;J(F j=1;j<=n;++j){M(!(j&31))root.a9[j/32]=total;total+=op[j];}
J(F j=0;j<=n/8;++j)J(F k=1;k<256;++k){F i=j*8+ao(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}Z U before(ab aR& g,F k){F i=k>>5,b=i*4;unsigned r=unsigned(g.a8.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
G g.a9[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}ac Fare {
I share=.41,aN=1.25;float bc[N][N];ae init(){J(F i=1;i<=n;++i){
F x=an.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll a5=0;J(F t=n;t>=i;--t){M(t<r&&!need[t+1].has(i)){
a5+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);a5=aD(a5,0LL);}ap a5=0;
bc[t][i]=float(share*ag(aN*R,coef*a5));}}}Z I subtotal(ab aR& g,F t,F first){
M(first>t)G 0.;I q=0.;J(F i=first>>6;i<=(t>>6);++i){
U aw=g.a8.a[i];M(i==t>>6)aw&=~U(0)>>(63-(t&63));
aq(aw){q+=bc[t][64*i+aj(aw)];aw&=aw-1;}}G q;}}Z float trim(){
M(aL<=beam)G -1e30f;
nth_element(bh,bh+beam,bh+aL,[](ab Label& a,ab Label& b){G a.bg>b.bg;});aL=beam;
G bh[beam].bg;}ai optimize(I aJ){I old=as;prepare();Fare::init();aR* aO=GA,*ad=GB;
al Receipt{F k,h;I a6;};Receipt pending[N]{};
aA tail=[&](F x,F y,F h){Plan p=an;p.a[rk(n)]=an.a[rk(y)];p.a[rk(n-1)]=an.a[rk(x)];
J(F t=n-2;t;--t){F z=links[t][h];p.a[rk(t)]=an.a[rk(z&511)];h=z>>9;}p.assess();G p;};
J(F t=1;t<=n;++t){M(cpu()>=aJ)G Y;aL=0;float worst=-1e30f;J(F g=0;g<groups;++g){
M(!(g&255)&&cpu()>=aJ)G Y;aR& z=aO[g];++scans;F f=0,ak=0;J(F i=0;i<8;++i){
U aw=z.a8.a[i];M(!f&&aw)f=i*64+aj(aw);U d=aw&due[t].a[i];M(d){
M(ak||(d&(d-1))){ak=-1;am;}ak=i*64+aj(d);}}M(ak<0)X;
M(t-f>radius){M(ak&&ak!=f)X;ak=f;}I fare=Fare::subtotal(z,t,f);
F d=z.d+z.a8.has(t);aA add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);M(ag(nd,bd)>av)G;
U a=before(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);I a6=-1e100;F sel=-1;
J(F h=z.bi;h>=0;h=aE[h].ad){++joined;I r=aE[h].a6+w[aE[h].k][k];M(r>a6)a6=r,sel=h;}
a6-=coef*diff;M(z.a8.has(k-1))a6+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];M(z.a8.has(b))a6+=share*(mean-bval[b]);M(t==n)a6+=w[k][0]-credit(k,z.a8);
I env=weighted?nd+share*(bd-nd):I(ag(nd,bd));
float a1=a6+fare-(k<=t?Fare::bc[t][k]:0.f)+R*env*(gamma+quad*env);
M(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))a1=1e30f;M(a1<worst)G;
bh[aL++]={aE[sel].dc+diff,a6,a1,sel,g,k,nd};M(aL==ITEM)worst=trim();};M(ak){
M(z.ready.has(ak)&&a0[t].has(ak))add(ak);}ap{J(F i=0;i<8;++i){
U aw=z.ready.a[i]&a0[t].a[i];M(!aw)X;M(gate>-9.){U can=0;
J(F h=z.bi;h>=0;h=aE[h].ad)can|=cand[aE[h].k].a[i];M(i==f/64)can|=U(1)<<(f&63);aw&=can;}
aq(aw){F k=i*64+aj(aw);aw&=aw-1;add(k);}}}}M(!aL)G Y;trim();survive+=aL;
M(t==n)am;
M(t==n-1){F checks=0;ai stop=Y;
J(F i=0;i<aL&&!stop;++i){ab aA& u=bh[i];M(an.c+u.dc<=B)X;
ab aR& z=aO[u.group];ll diff=u.dc-aE[u.aC].dc;F bb=0;
J(F q=0;q<8;++q){U mask=z.a8.a[q];M(q==u.k/64)mask&=~(U(1)<<(u.k&63));
M(mask){bb=q*64+aj(mask);am;}}
M(!bb)X;aA& v=pending[bb];
J(F h=z.bi;h>=0;h=aE[h].ad){M(an.c+aE[h].dc+diff>B)X;
M(!(checks++&7)&&cpu()+.002>=aJ){stop=ar;am;}
Plan p=tail(u.k,bb,h);M(p.c>B)X;I a6=p.ay();
M(a6>as+1e-14&&(!v.k||a6>v.a6))v={u.k,h,a6};}}}
memset(aH,0,a7 aH);groups=0;J(F h=0;h<aL;++h){aA u=bh[h];F k=u.k;
links[t][h]=(u.aC<<9)+k;ab aR& z=aO[u.group];Mask r=z.a8;r.del(k);
U hash=z.hash^token[k];F idx=hash&(HASH-1);aq(aH[idx]){aA& old=ad[aH[idx]-1];
M(old.hash==hash&&!memcmp(&old.a8,&r,a7 r))am;idx=(idx+1)&(HASH-1);}M(!aH[idx]){
aR& y=ad[groups];aH[idx]=++groups;y=z;y.hash=hash;y.a8=r;y.alt=diffB(z,t,k);
y.d=u.ad;y.bi=-1;y.anchor=!y.d;y.ready.del(k);J(F i=0;i<cnt[k];++i){
F v=succ[k][i];M(!r.intersects(need[v]))y.ready.set(v);}J(F i=(k>>5)+1;i<=n/32;++i)y.a9[i]-=op[k];}
aR& y=ad[aH[idx]-1];u.ad=y.bi;y.bi=h;u.a6-=credit(k,r);aE[h]=u;}swap(aO,ad);}
++completed;tangent=-1e90;F at=-1;
J(F i=0;i<aL;++i)M(bh[i].a6>tangent&&an.c+bh[i].dc<=B)tangent=bh[i].a6,at=i;
Plan trial=an;I a6=-1e100;
M(at>=0){trial.a[rk(n)]=an.a[rk(bh[at].k)];
J(F i=n-1,h=bh[at].aC;i;--i){F z=links[i][h];trial.a[rk(i)]=an.a[rk(z&511)];h=z>>9;}trial.assess();a6=trial.ay();}
M(!(a6>as+1e-14)){F chose=0;
J(F i=0;i<aL;++i){F k=bh[i].k;ab aA &v=pending[k];
M(v.k&&v.a6>as+1e-14&&(!chose||v.a6>pending[chose].a6))chose=k;}
M(chose){aA u=pending[chose];Plan q=tail(u.k,chose,u.h);M(q.c<=B)trial=q,a6=q.ay();}}
M(a6>as+1e-14){++wins;a5=trial;as=a6;
gain+=100.*(exp(as)-exp(old))/(Q+100000*(n-1));G ar;}G at>=0;}ai recorded=Y;ae capture(I progress){
M(!recorded&&progress>=.25){parent=a5;recorded=ar;}}ae final(I aJ){I begin=cpu();
M(begin+.004>=aJ)G;an=a5;reset();a2=0.;M(!recorded)parent=an;J(F i=1;i<=n;++i){F x=an.a[i];
a2+=ag(i-le(x),120)+ag(ri(x)-i,120);}a2*=.5/n;M(a2>freedom)G;
I stop=begin+(aJ-begin)*(a2>53?.55:.92);I factor=sqrt(480./n)*aM(sqrt((stop-begin)/.49),.25,1.1);
F base=aM(F(beam*factor),64,1800),miss=0;I pace=0.;J(F i=0;i<rounds;++i){I a=cpu(),left=stop-a;
M(left<.004||miss>=3)am;rev=(i+sequence)&1;an=a5;reset();weighted=i>=3;beam=base;M(i>=2){
beam=aM(F(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}M(pace>0){M(left<pace*74)am;
beam=ag(beam,F(ag(3000.,left*.82/pace)));}I mark=as;M(!optimize(stop))am;I speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;M(as>mark+1e-14)miss=0;ap ++miss;}used+=cpu()-begin;}}ac Site{
I ay[N],avg;I bonus(F t){G aM(.83*ay[t],-.65*R,.65*R);}
ae note(F t,I ad){I y=aD(0.,ad)-aD(0,-W[an.a[t]][an.a[t+1]]);
I a=aM(y,-2.*R,2.*R);avg+=.0017*(a-avg);ay[t]+=.116*(a-avg-ay[t]);}}ac Recourse{
F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
al Pending{Move original,other;F otherPivot,base,aa;I paid,alt;ai valid;
ae reverse(af::Book& book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();J(F i:{a,b,c,d})oldW[an.a[i]]=W[an.a[i]][an.a[i+1]];
--Learn::aa;}};}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32;
I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;ac Cup {
az F K=4;F owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];F q,task[K][N],aS[K];
ai augment(F i){J(F k=0;k<degree[i];++k){F j=target[i][k];M(seen[j]==stamp)X;
M(!owner[j]){owner[j]=i;G ar;}}J(F k=0;k<degree[i];++k){F j=target[i][k];M(seen[j]==stamp)X;
seen[j]=stamp;M(augment(owner[j])){owner[j]=i;G ar;}}G Y;}ai cover(ai){J(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;J(F j=i+1;j<=n;++j){
F x=an.a[i],y=an.a[j];M(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
J(F i=n;i;--i){++stamp;augment(i);}q=0;J(F i=1;i<=n;++i)M(owner[i])nxt[owner[i]]=i;ap ++q;
M(q>K||q<2)G Y;q=0;J(F i=1;i<=n;++i)M(!owner[i]){aS[q]=0;
J(F j=i;j;j=nxt[j])task[q][++aS[q]]=an.a[j];++q;}G ar;}}
#undef F
#undef G
#undef I
#undef J
#undef M
#undef R
#undef X
#undef Y
#undef Z
#undef aa
#undef ab
#undef ac
#undef ad
#undef ae
#undef af
#undef ag
#undef ah
#undef ai
#undef aj
#undef ak
#undef al
#undef am
#undef an
#undef ao
#undef ap
#undef aq
#undef ar
#undef as
#undef au
#undef av
#undef aw
#undef ax
#undef ay
#undef az
#undef aA
#undef aB
#undef aC
#undef aD
#undef aE
#undef aF
#undef aG
#undef aH
#undef aI
#undef aJ
#undef aK
#undef aL
#undef aM
#undef aN
#undef aO
#undef aP
#undef aQ
#undef aR
#undef aS
#undef aT
#undef aU
#undef aV
#undef aW
#undef aX
#undef aY
#undef aZ
#undef a0
#undef a1
#undef a2
#undef a3
#undef a4
#undef a5
#undef a6
#undef a7
#undef a8
#undef a9
#undef ba
#undef bb
#undef bc
#undef be
#undef bf
#undef bg
#undef bh
#undef bi
#undef bj
#undef bk
#line 435
#include <memory>
#define F int
#define G return
#define I for
#define J double
#define M if
#define R false
#define X reroute
#define Y continue
#define Z cur
#define aa cheap
#define ab namespace
#define ac edgeScale
#define ad while
#define ae feasible
#define af vector
#define ag start
#define ah choices
#define ai backwards
#define aj states
#define ak progress
#define al Recourse
#define am auto
#define an value
#define ao before
#define ap end
#define aq trace
#define ar bestVal
#define as rest
#define au count
#define av random
#define aw min
#define ax hash
#define ay stamp
#define az reset
#define aA pending
#define aB size
#define aC push_back
#define aD cost
#define aE Ledger
#define aF const
#define aG break
#define aH last
#define aI best
#define aJ __builtin_ctzll
#define aK row
#line 436
ab Loom {using Byte=unsigned char;constexpr J neg=-1e90;constexpr F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],ag[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],ay[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{F r=0,m=0,c=0;
unique_ptr<J[]> buf;unique_ptr<F[]> addr;unique_ptr<Byte[]> aq;void reserve(F a,F b,F t){
M(r<a)buf.az(),buf.az(new J[r=a]);M(m<b)addr.az(),addr.az(new F[m=b]);
M(c<t)aq.az(),aq.az(new Byte[c=t]);}} arena;J a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,aj,rows,used;inline J fee(F i,F k,F y){
G co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}void setup(F rad){F id[]={0,1,2,3};
I(F i=0;i<Cup::q;++i)I(F j=0;j<i;++j)M(Cup::aB[id[i]]>Cup::aB[id[j]])swap(id[i],id[j]);
I(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::aB[id[i]]:0;I(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
I(F i=0;i<4;++i){I(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
I(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];I(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;I(F u=d[i];u;--u)hi[i][u-1]=aw(V[x[i][u]].r,hi[i][u])-1;}F m=0;I(F i=1;i<=n;++i){
F y=Z.a[i];rank0[y]=i;M(ch[y])beg[++m]=i;}beg[m+1]=n+1;I(F j=1;j<4;++j){F k=0;I(F u=0;u<=d[j];++u){
M(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);M(u+rad<d[j])hi[j][u]=aw(hi[j][u],rank0[x[j][u+rad+1]]-1);
ad(k<d[0]&&dep[0][j][k+1]<=u)++k;ag[j][u]=dep[j][0][u];finish[j][u]=k;}}
I(F i=1;i<4;++i)I(F j=1;j<4;++j)M(i!=j){F a=0,b=0;I(F u=0;u<=d[i];++u){
ad(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;ad(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}F l=0,h=0;I(F i=0;i<=m;++i){ad(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
ad(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=aw(h,beg[aw(m,i+rad)+1]-1-i);}
J g=max(1,Z.g);co=g*invB;am aD=[&](F u,F v){G E[u][v].g-.000002*g*E[u][v].e;};
I(F v=1;v<=n;++v){J base=aD(x[ch[v]][r[v]-1],v);I(F u=0;u<=n;++u)w[u][v]=aD(u,v)-base;}
I(F u=0;u<=n;++u)I(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=J;using I2 [[gnu::vector_size(16)]]=long long;
inline D2 load(aF J *p){D2 v;memcpy(&v,p,16);G v;}
inline I2 readTag(aF ll *p){I2 v;memcpy(&v,p,16);G v;}
inline void store(void *p,aF am &v){memcpy(p,&v,16);}inline D2 mx(D2 x,D2 y){G x>y?x:y;}
J solve(F rad,Plan& out,J ap){aj=rows=used=why=0;M(!Cup::cover(R)||Cup::q>4){why=2;G neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,aw(cap,A*sz));
J *buf=arena.buf.get();F *addr=arena.addr.get();Byte *aq=arena.aq.get();memset(ay,-1,sizeof ay);
F v[4]={},step[]={0,0,C,1};I(F &u=v[1];u<A;++u)
I(F v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
I(F v3=max(left[1][3][u],left[2][3][v2]),e=aw(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
M(!(rows++&1023)&&cpu()>=ap){why=1;G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
I(F i=1;i<4;++i){F j=v[i];l=max(l,max(ag[i][j],lo[i][j]-h));p=aw(p,aw(finish[i][j],hi[i][j]-h));}
M(l>p)Y;M(aj+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=aj-l;Byte *path=aq+aj;
aj+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));J *dst=buf+id*K;
F aH[]={0,x[1][u],x[2][v2],x[3][v3]};I(F i=1;i<4;++i){J *aK=dst+i*sz;M(!v[i]){
fill(aK+l,aK+p+1,neg);M(!h)aK[0]=0;Y;}F j=v2-(i==2),k=v3-(i==3);
M(ay[j][k]!=u-(i==1)){fill(aK+l,aK+p+1,neg);Y;}F ll=max(l,bot[j][k]),rr=aw(p,top[j][k]);
M(ll>rr){fill(aK+l,aK+p+1,neg);Y;}fill(aK+l,aK+ll,neg);fill(aK+rr+1,aK+p+1,neg);F y=aH[i];J f=0;
I(F c=1;c<i;++c)f+=fee(c,v[c],y);J d1=i==1?0:w[aH[1]][y],d2=i==2?0:w[aH[2]][y],d3=i==3?0:w[aH[3]][y];
J *src=dst-step[i]*K;F k0=ll;I(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(aK+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}I(F k=k0;k<=rr;++k){
J e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));aK[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];I(F k=l+1;k<=p;++k){
J e0=dst[k-1],e1=dst[sz+k-1]+b[aH[1]][k],e2=dst[2*sz+k-1]+b[aH[2]][k],e3=dst[3*sz+k-1]+b[aH[3]][k];
J p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;ay[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}J aI=neg;F h=-1;
I(F i=0;i<4;++i)M(buf[(i+1)*sz-1]>aI)aI=buf[(i+1)*sz-1],h=i;M(h<0){why=4;G neg;}
I(F i=0;i<4;++i)v[i]=d[i];out=Z;I(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
F prev=(aq[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g=max(1,Z.g),real=out.g-Z.g-co*(out.c-Z.c)-g*.000002*(out.e-Z.e);G real;}}ab Loom {
F radius=8,passes,wins,all;J spent,saved;bool small(){F stack[4],c=0;I(F i=1;i<=n;++i){
F x=aI.a[i],j=0;I(;j<c;++j){F z=stack[j];M(desc[z][x]||V[z].r<=V[x].l)aG;}M(j==c){M(c==4)G R;
stack[c++]=x;}}G true;}void run(J ap){J ag=cpu();M(ag+.01>=ap||!small())G;Z=aI;
M(!Cup::cover(R))G;F aj=1;I(F i=0;i<Cup::q;++i)aj*=Cup::aB[i]+1;
F rad=aj<(ap-ag)*25.e6?n:aw(n,radius);F miss=0;I(F i=0;i<20&&miss<2&&cpu()+.005<ap;++i){Plan out;
J gain=solve(rad,out,ap-.003);M(why)aG;++passes;all+=rad==n;
M(gain>1.e-8&&out.c<=B&&out.an()>ar+1.e-13){J old=ar;Z=out;retain();++wins;miss=0;
saved+=100.*(exp(ar)-exp(old))/(Q+100000.*(n-1));}else{M(rad==n)aG;rad=aw(n,rad*2);++miss;}}
spent=cpu()-ag;}}void chained(J ap){M(cpu()>=ap)G;Z=aI;az();initW();Learn::init();
I(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J ag=cpu(),blockT=heat*ac;I(F i=0;i<=n;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,ay=0;J now=ag;ad(true){
M((chains&15)==0||scanned-ay>=250000){now=cpu();ay=scanned;}M(now>=ap)G;
J ak=(now-ag)/(ap-ag);Flux::capture(ak);M(Flux::rounds&&ak>=Flux::late){
Plan current=Z;J old=ar;Loom::run(ap);Flux::final(ap);Z=ar>old+1e-12?aI:current;az();
I(F i=0;i<=n;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];Flux::rounds=0;now=cpu();M(now>=ap)G;
ak=(now-ag)/(ap-ag);}Repair r{};r.pivot=pick(n+1);F tour=(ctrl&2)?pick(tourMax):3;
I(F j=0;j<tour;++j){F d=pick(n+1);am w=[](F k){G W[Z.a[k]][Z.a[k+1]];};M(w(d)<w(r.pivot))r.pivot=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
aE::Book book;copy_n(aE::quota,2,aE::balance);am forbid=[&](F e){
F x=Z.a[e],y=Z.a[e+1];F* p=&W[x][y];book.mark(*p,-aE::S*(1+aE::now));};
J T=(ctrl&1)?blockT:ac*(heat*(1.-ak)+.006*ak);Plan keep,origin=Z;
J orig=Z.an(),record=ar;J kbest=-1e100;F changed=0;al::Pending X{};
Pend::Hold wait{},saved{};bool switched=R,armed=R,had=R,waiting=R,contains=R;
bool visited=R,pickedBackup=R;I(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=ac*gumb*(1.-roll*ak)*uni();r.coeff=Z.g*invB;aE::now=k;r.prepare(wait,k+2<depth,k);r.scan();
M(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&aE::balance[0]&&pick(100)<rescueProb){am p=&trail[k-1];
M(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else M(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
M(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;M(k)Site::note(r.pivot,r.highest);
M(X.valid){using ab al;++offered;J continuation=X.paid+max(0.,r.highest);
bool back=continuation+margin*ac<X.alt+Site::bonus(X.otherPivot);M(mode==2)back=back&&k<=2;
M(mode==3)back=back&&ak>.42;M(back){
++rewound;X.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=X.other;r.next=X.otherPivot;r.highest=X.alt;r.second=-1.e100;++X.au;}
X.valid=R;}M(r.highest< -1e10)aG;J ao=Z.an();F oldSize=book.used;aE::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);M(q.b!=q.c)forbid(q.c);lo=aw(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
am update=[&](F i){F& w=W[Z.a[i]][Z.a[i+1]];book.post(w);oldW[Z.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);M(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;
M((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);J val=Z.an();Learn::sample(r.pivot,val);
M(val>kbest){keep=Z;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;M(visited)++al::won;}
M(al::mode&&X.au<al::maxBack&&r.highest-r.second<al::spread*ac&&k+1<depth){
J paid=(val-ao)*price;M(paid<r.second-al::trigger*ac){
X.original=q;X.other=r.backup;X.base=oldSize;X.paid=paid;X.otherPivot=r.alternate;
X.alt=r.second-al::faith*r.temp*3.;X.valid=true;}}
M((steps&63)==0||scanned-ay>=250000){now=cpu();ay=scanned;M(now>=ap)aG;}M(ctrl&4){
J residual=(val-orig)*price-aw(0,W[Z.a[r.pivot]][Z.a[r.pivot+1]]);
M((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();M(residual<-(cut*ac+branchTax*T)&&!X.valid)aG;}}
book.undo();M(Learn::au)Learn::finish(Learn::au>=depth);++attempt;
M(changed&&kbest>orig+T/price*logt[rng()&65535]){Z=keep;M(kbest!=orig){++accepted;turn+=changed;}else ++same;
M(ar>record){++improves;M(contains)++Pend::records;M(pickedBackup)++al::descended;}}else{++stuck;
Z=origin;}M((ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-ak,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-J(accepted)/attempt)),.004*ac,tmax*ac);accepted=attempt=0;}
M((ctrl&8)&&Z.an()<ar-24.*T/price){Z=aI;lo=0;hi=n;}M(hi>lo){M((hi-lo)*12>n)az();
else rebuild(lo+1,hi);I(F i=lo;i<=hi;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];}Learn::sync();}}ab Fray {
using ab Flux;F task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,aj,arcs,trims;
Mask by[N];struct Pick{ll an;U ax;F parent,k;} ah[CAP*2];F cutoff(F t,aF Mask& as){F d=t-1;
I(;;){F b=first[t][d],unselected=0;I(F i=0;i<8;++i)unselected+=__builtin_popcountll(as.a[i]&by[b].a[i]);
F au=t-1-(b-slack[b])+unselected;M(au==slack[b])G b;M(au<0||au>=d)G 0;d=au;}}
bool solve(J ap,F cap,bool ai,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};F rank[N],l[N],o[N],p[N],freq[N]={};I(F i=1;i<=n;++i){task[i]=i;
o[i]=ai?V[i].p:V[i].o;p[i]=ai?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];G z?z<0:x<y;});I(F i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;I(F i=1;i<=n;++i){F x=task[i];rank[x]=i;
bound[i]=ai?n+1-V[x].l:V[x].r;l[i]=ai?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);M(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.as.set(i);root.ax^=token[i];}I(F i=1;i<=n;++i){F x=task[i];must[i]=0;
I(F j=1;j<i;++j){F y=task[j];M(bound[i]<=l[j]||(ai?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];aF am& prev=ai?V[x].suc:V[x].pre;
M(prev.empty())root.ready.set(i);I(F y:prev){
F j=rank[y];M(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
I(F j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}M(low>ceiling)G R;
I(F t=n;t;--t)I(F d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
I(F j=0;j<=n/8;++j)I(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F au=1,sz=8;ad(sz<8*cap)sz*=2;live[0].dc=low;I(F t=1;t<=n;++t){M(cpu()>=ap)G R;
F num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(F));am prune=[&](){++trims;
nth_element(ah,ah+cap,ah+num,[](aF Pick& a,aF Pick& b){
G a.an==b.an?a.ax<b.ax:a.an<b.an;});worst=ah[cap].an;num=cap;memset(ht,0,sz*sizeof(F));
I(F j=0;j<num;++j){F u=ah[j].ax&(sz-1);ad(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};I(F g=0;g<au;++g){
M(!(g&63)&&cpu()>=ap)G R;am& z=active[g];F b=cutoff(t,z.as);++aj;I(F i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];ad(mask){F k=i*64+aJ(mask);mask&=mask-1;++arcs;
U a=ao(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=live[g].dc+extra;M(v>worst)Y;U ax=z.ax^token[k];F u=ax&(sz-1);ad(ht[u]){
am& old=ah[ht[u]-1];M(old.ax==ax){Mask x=z.as,y=active[old.parent].as;x.del(k);y.del(old.k);
M(!memcmp(&x,&y,sizeof x))aG;}u=(u+1)&(sz-1);}M(!ht[u]){ht[u]=++num;ah[num-1]={v,ax,g,k};}
else M(v<ah[ht[u]-1].an)ah[ht[u]-1]={v,ax,g,k};M(num==cap*2)prune();}}}M(!num)G R;
M(num>cap)prune();au=num;I(F j=0;j<num;++j){am u=ah[j];F k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.an;
am& y=next[j];y=active[u.parent];y.ax=u.ax;y.as.del(k);y.ready.del(k);I(F d=0;d<cnt[k];++d){
F v=succ[k][d];M(!y.as.intersects(need[v]))y.ready.set(v);}I(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=Z;I(F i=n,h=0;i;--i){F z=links[i][h];q.a[ai?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();M(q.c!=live[0].dc||q.c>ceiling)G R;bool seen[N]={};I(F i=1;i<=n;++i){
F x=q.a[i];M(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)G R;I(F y:V[x].pre)M(!seen[y])G R;
seen[x]=true;}Z=q;retain();G true;}void find(J ap){I(F cap:{128,1024,4096})I(F r=0;r<2;++r){
M(ae||cpu()>=ap)G;solve(ap,cap,r,cap==128?aa.c:B);}}}ab Peel {using ab Flux;
bool pilot(aF af<F>& p,F*ao,F*after,J ap,Plan&res){constexpr F Q=11;
F n0=p.aB(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using ab Cup;I(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
I(F j=i+1;j<=n0;j++)M(desc[aa.a[p[i-1]]][aa.a[p[j-1]]])target[i][degree[i]++]=j;}
I(F i=n0;i;--i)++ay,augment(i);I(F i=1;i<=n0;i++)M(owner[i])nxt[owner[i]]=i;
I(F i=1;i<=n0;i++)M(!owner[i]){M(q==Q)G R;I(F j=i;j;j=nxt[j]){F y=aa.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F first[N]={},low[N],high[N];I(F k=0;k<n0;k++){
M(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);M(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
F x=aa.a[p[k]];low[x]=0;high[x]=n0-1;ad(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
ad(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}M(q<2)G R;F m=band[n0-1],D=0,off[Q][Q];
I(F i=0;i<q;i++){weight[i]=prod;M(prod>(~U(0))/(l[i]+1))G R;prod*=l[i]+1;
I(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
I(F k:p)I(F y=0;y<l[i];y++)M(anc[aa.a[k]][a[i][y]])need0[aa.a[k]][i]=y+1;}aF ll INF=1LL<<60;
M(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)G R;F base[Q],span=0;
I(F i=0;i<q;i++)base[i]=span,span+=l[i]+1;af<ll>d((m+1)*D),f((m+1)*D),aD(m*span*q),mu(aD.aB());
ll tilt[N]={};am pos=[&](F b,F i,F s,F j){G ((b*span+base[i]+s)*q+j);};
am step=[&](F k,F i,F s,F j,F t){F y=a[i][s];am&x=V[y];
bool fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>aw({s+t+n0-l[i]-l[j],high[y],k});
G 4000000000LL*fail+ll(o[i][s]+ao[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};I(F b=0;b<m;b++){
F v=slot[b];F gp=after[v]-after[v+1],go=ao[v+1]-ao[v];I(F i=0;i<q;i++){ll x=0;I(F z=1;z<=l[i];z++){
am& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;I(F j=0;j<q;j++)M(i!=j)aD[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
I(F it=0;it<=rounds;it++){fill(d.begin(),d.ap(),INF);fill(f.begin(),f.ap(),INF);fill(mu.begin(),mu.ap(),INF);
I(F i=1;i<q;i++)I(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
I(F b=m;b>=0;b--)I(F s=l[i];s>=0;s--)I(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
M(b<m)v=d[r+D]+aD[pos(b,i,s,j)]+aD[pos(b,j,t,i)];M(s<l[i])v=aw(v,d[r+w]+step(k,i,s,j,t));
M(t<l[j])v=aw(v,d[r+1]+step(k,j,t,i,s));}
M(it<rounds)I(F b=0;b<m;b++)I(F s=0;s<=l[i];s++)I(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);M(s<l[i])f[r+w]=aw(f[r+w],f[r]+step(k,i,s,j,t));
M(t<l[j])f[r+1]=aw(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+aD[u]+aD[v];f[r+D]=aw(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=aw(mu[u],z);mu[v]=aw(mu[v],z);}M(cpu()>=ap)G R;}I(F b=m-1;b>=0;b--){F lim=slot[b]+1;
af<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);I(F i=0;i<q;i++)I(F s=0;s<=l[i];s++){
I(F j=0;j<q;j++)M(j!=i)u[base[i]+s]-=aD[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
I(F k=0;k<q;k++)I(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;M(pref[a]!=INF)I(F s=0;s<=aw(l[k],lim-y);s++)
pref[a+W+s]=aw(pref[a+W+s],pref[a]+u[base[k]+s]);M(suf[z]!=INF)I(F s=0;s<=aw(l[q-1-k],lim-y);s++)
suf[z-W+s]=aw(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];M(it==rounds)Y;
I(F i=0;i<q;i++)I(F s=0;s<=l[i];s++){ll h=INF;
I(F v=0;v+s<=lim;v++)M(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=aw(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);M(h==INF)Y;ll avg=h+u[base[i]+s]-pref[q*W+lim];
I(F j=0;j<q;j++)M(i!=j)avg+=mu[pos(b,i,s,j)];I(F j=0;j<q;j++)M(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);aD[k]+=z;M(abs(aD[k])>(1LL<<45))G R;}}}}
af<ll>().swap(f);af<ll>().swap(d);af<ll>cal((n0+1)*D);I(F i=1;i<q;i++)I(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];I(F k=n0-1;k>=0;k--){F b=band[k],hole=slot[b]==k&&b<m;
I(F s=l[i];s>=0;s--)I(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;am get=[&](F x,F y){
G cal[D*(k+1)+h+x*w+y]+(hole?aD[pos(b,i,x,j)]+aD[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
M(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
M(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=aw(z,get(s+1,t)+step(k,i,s,j,t));
M(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=aw(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
M(cpu()>=ap)G R;}struct Item{ll paid;U key;F aH,parent;};af<Item> aK={{0,0,0,-1}};
F ht=aw(n0+2,19);af<F>index(1<<ht);af<pair<ll,F>> heap={{0,0}};F num=0;ad(!heap.empty()){
pop_heap(heap.begin(),heap.ap());am [f,g]=heap.back();heap.pop_back();M(aK[g].aH<0)Y;
aK[g].aH=~aK[g].aH;M(!(++num&255)&&cpu()>=ap)G R;Item Z=aK[g];F x[Q],k=0,mass=0;
I(F i=0;i<q;i++)x[i]=Z.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];M(k==n0){res=aa;
ad(k)res.a[p[--k]]=~aK[g].aH,g=aK[g].parent;G true;}I(F i=0;i<q;i++)M(x[i]<l[i]){
F y=a[i][x[i]];M(!cand[k].has(y))Y;bool ok=true;I(F j=0;j<q;j++)M(x[j]<need0[y][j])ok=R;
M(!ok)Y;U key=Z.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
ad(index[h]&&aK[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=Z.paid+ll(mass+ao[k])*V[y].p+ll(after[k])*V[y].o;M(!index[h]){M(aK.aB()>=200000){G R;}
index[h]=aK.aB();aK.aC({1LL<<60,key,0,0});}F id=index[h];am&u=aK[id];M(u.aH<0||u.paid<=fee)Y;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
I(F z=1;z<q;z++)I(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
M(heap.aB()>=450000)G R;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.ap());}}G R;}
ll aj,arcs;F parts,done;bool leaf(aF af<F>& p,J ap){F m=p.aB();M(m<=1)G true;
F rank[N],ao[N],after[N],lo[N],hi[N];Mask all;I(F i=1;i<=n;++i)rank[aa.a[i]]=i;
I(F i:p)all.set(aa.a[i]);U ax=0,av=37499816439ULL;I(F j=0;j<m;++j){
F x=aa.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
I(F y:V[x].pre)M(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
I(F y:V[x].suc)M(!all.has(y))r=aw(r,rank[y]-1);
lo[x]=l;hi[x]=r;I(F t=0;t<m;++t)M(l<=p[t]&&p[t]<=r)cand[t].set(x);
av^=av<<13;av^=av>>7;av^=av<<17;token[x]=av;ax^=av;}F o=0,w=0;
I(F i=1;i<=n;++i)M(!all.has(aa.a[i]))w+=V[aa.a[i]].p;I(F i=1,t=0;i<=n;++i){F x=aa.a[i];
M(all.has(x)){ao[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;M(pilot(p,ao,after,ap,q))goto publish;{
Mask dom[N]={};I(F z:p){F y=aa.a[z];I(F h:p){F x=aa.a[h];
M(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])Y;bool ok=true;
I(F a:V[y].suc)M(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=R;aG;}M(!ok)Y;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;M(a<0||b<0){M(d<=0||m>96)Y;
I(F t=1;t<=n&&d>=0;++t)M(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
M(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=aw(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}M(d>0||(d==0&&x<y))dom[y].set(x);}M(cpu()>=ap)G R;}
struct State{Mask as;U h;F head;ll val;};af<State> a,b;af<unsigned> aq;
static F tab[1<<17];F ag[N];a.assign(1,State{all,ax,0,0});aq.clear();I(F t=0;t<m;++t){
ag[t]=aq.aB();M(ag[t]>12000000)G R;memset(tab,0,sizeof tab);b.clear();
I(F j=0;j<(F)a.aB();++j){M(!(++aj&63)&&cpu()>=ap)G R;am& u=a[j];Mask ready;
I(F z=0;z<8;++z){U f=u.as.a[z]&cand[t].a[z];ad(f){F y=z*64+aJ(f);f&=f-1;
M(!u.as.intersects(need[y]))ready.set(y);}}I(F z=0;z<8;++z){U f=ready.a[z];ad(f){
F y=z*64+aJ(f);f&=f-1;M(ready.intersects(dom[y]))Y;++arcs;
ll an=u.val+ll(u.head+ao[t])*V[y].p+ll(after[t])*V[y].o;Mask as=u.as;as.del(y);U h=u.h^token[y];
F id=h&131071;ad(tab[id]){am& v=b[tab[id]-1];M(h==v.h&&!memcmp(&v.as,&as,sizeof as))aG;
id=(id+1)&131071;}M(!tab[id]){M(b.aB()==65536)G R;b.aC({as,h,u.head+V[y].o,1LL<<61});
tab[id]=b.aB();aq.aC(0);}F k=tab[id]-1;M(an<b[k].val)b[k].val=an,aq[ag[t]+k]=(j<<9)|y;}}}
M(b.empty())G R;a.swap(b);}q=aa;
I(F i=m-1,k=0;i>=0;--i){unsigned h=aq[ag[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();F seen[N]={};I(F i=1;i<=n;++i){F x=q.a[i];M(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)G R;
I(F y:V[x].pre)M(!seen[y])G R;seen[x]=1;}M(q.c<aa.c){Z=q;retain();}G true;}
void run(J ap){af<af<F>> aA(1);I(F i=1;i<=n;++i)aA[0].aC(i);
ad(!aA.empty()&&cpu()<ap){am p=move(aA.back());aA.pop_back();F m=p.aB(),a=0,b=0,aI=0;
I(F i=0;i<m;++i){F lo=n,hi=0;I(F j=i;j<m;++j){am& v=V[aa.a[p[j]]];lo=aw(lo,v.l);hi=max(hi,v.r);
M(i&&lo<=p[i-1])aG;M(j+1<m&&hi>=p[j+1])Y;F d=aw(j+1-i,m-j-1+i);M(d>aI)aI=d,a=i,b=j+1;}}M(aI){
aA.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);aA.aC(move(p));}else{
++parts;I(F j=0;j<m;++j)cand[j]={};done+=leaf(p,ap);}}}}ab Trim {F dropped=0;bool extra(F x,F y){
G V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){I(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){G extra(x,y);});erase_if(V[x].pre,[&](F y){G extra(y,x);});}}}
F main(){read();aa.c=1LL<<62;construct(0.);M(n>1){I(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
I(F i=0;i<8&&(!ae||i<2);++i)construct(uni()*.25);M(!ae){Density::compute();construct(0.,true);
M(!ae){Z=aa;tiled(LIMIT*.8);}M(!ae)Frame::rescue(LIMIT*.81);M(!ae)Peel::run(LIMIT*.26);
M(!ae)Fray::find(LIMIT*.68);}Z=aa;az();M(!ae)anneal(cpu(),LIMIT,true);
M(ae&&cpu()+.002<LIMIT){Trim::run();Z=aI;az();lists(Q+n*85000.);J fr=.09;
initSpan();J now=cpu();anneal(now,now+(LIMIT-now)*fr,R);chained(LIMIT);}}am& res=ae?aI:aa;
I(F i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
#undef F
#undef G
#undef I
#undef J
#undef M
#undef R
#undef X
#undef Y
#undef Z
#undef aa
#undef ab
#undef ac
#undef ad
#undef ae
#undef af
#undef ag
#undef ah
#undef ai
#undef aj
#undef ak
#undef al
#undef am
#undef an
#undef ao
#undef ap
#undef aq
#undef ar
#undef as
#undef au
#undef av
#undef aw
#undef ax
#undef ay
#undef az
#undef aA
#undef aB
#undef aC
#undef aD
#undef aE
#undef aF
#undef aG
#undef aH
#undef aI
#undef aJ
#undef aK
