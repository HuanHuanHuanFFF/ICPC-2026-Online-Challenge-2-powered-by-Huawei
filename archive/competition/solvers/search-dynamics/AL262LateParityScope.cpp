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
#define X false
#define Y inline
#define Z continue
#define aa count
#define ab namespace
#define ac next
#define ad const
#define ae void
#define af Ledger
#define ag min
#define ah pivot
#define ai mandatory
#define aj bool
#define ak struct
#define al __builtin_ctz
#define am __builtin_ctzll
#define an else
#define ao while
#define ap break
#define aq cur
#define ar true
#define as price
#define av limit
#define aw bits
#define ax weak
#define ay constexpr
#define az value
#define aA rescue
#define aB max
#define aC push_back
#define aD prev
#define aE vector
#define aF slot
#define aG highest
#define aH bestVal
#define aI arcHistory
#define aJ end
#define aK live
#define aL clamp
#define aM cap
#define aN auto
#define aO alternate
#define aP tryIt
#define aQ size
#define aR second
#define aS read
#define aT memcpy
#define aU cursor
#define aV active
#define aW __builtin_popcount
#define aX scanned
#define aY rightEnd
#define aZ release
#define a0 priority
#define a1 mobility
#define a2 items
#define a3 delta
#define a4 choices
#define a5 best
#define a6 Group
#define a7 sizeof
#define a8 pre
#define a9 move
#define ba future
#define bb cost
#define bc side
#define be rest
#define bf rank
#define bg AL262LateParity
#define bh support
#define bi leftEnd
#line 15
using ab std;using ll=long long;ay F N=508;I LIMIT=4.52;
Y I cpu(){G clock()*(1./CLOCKS_PER_SEC);}ab Input {char buf[1<<16];F x=0,y=0;
Y F ac(){M(x>=y){x=0;y=(F)fread(buf,1,a7 buf,stdin);M(!y)G 0;}G buf[x++];}
ll aS(aj f=X){F c=ac();ao(c<=32&&c)c=ac();ll a=0;ao(c>='0'&&c<='9'){a=a*10+c-'0'; c=ac();}
M(f){F k=1000;a*=k;M(c=='.'){c=ac();ao(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=ac();}}}G a;}}
uint64_t seed=14536031621304249141ULL;Y uint32_t rng(){seed^=seed<<7;seed^=seed>>9;G (uint32_t)seed;}
Y F pick(F n){G F((uint64_t(rng())*n)>>32);}Y I uni(){G (rng()+.5)*0x1p-32;}
ak Edge{F g,e;};Y Edge operator+(Edge a, Edge b){G {a.g+b.g,a.e+b.e};}
Y Edge operator-(Edge a, Edge b){G {a.g-b.g,a.e-b.e};}ak Node{F l,r,o,p;aE<F> a8,suc;};
ab bg{static F low[N],high[N];}
F n,m;ll B,Cbase;I invB;Node V[N];F Q; Edge E[N][N];F top[N],nt;bitset<N> anc[N],desc[N];F dl[N];
ak Plan {F a[N]={};ll c=0; F g=0,e=0;ae assess(){c=Cbase;g=Q;e=0;ll o=0;J(F i=1;i<=n;++i){
F x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
I az()ad{G (g==0&&n>1?-60.:log((I)aB(g,1)))-c*invB-.000002*e;}} aq,a5,cheap;
I aH=-1e60;aj feasible=X;ae aS(){using Input::aS;n=aS();ll L=aS(); B=aS();invB=1./B;
J(F i=1;i<=n;++i){Q+=aS(1);Node& h=V[i];h.o=aS();h.p=aS(); Cbase+=L*h.p+aS()*h.o;}
J(F i=1;i<=n;++i)J(F j=1;j<=n;++j)E[i][j].g=aS(1);
J(F i=1;i<=n;++i)J(F j=1;j<=n;++j)E[i][j].e=aS(1);m=aS();
J(F i=1;i<=m;++i){F u=aS(),v=aS();V[u].suc.aC(v);V[v].a8.aC(u);}F cnt[N];
J(F i=1;i<=n;++i){bg::low[i]=V[i].l=aS();bg::high[i]=V[i].r=aS();M(!(cnt[i]=(F)V[i].a8.aQ()))top[nt++]=i;}J(F i=0;i<n;++i){
F x=top[i];V[x].l=aB(V[x].l,1+(F)anc[x].aa());
J(F y:V[x].suc){V[y].l=aB(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=ar;M(!--cnt[y])top[nt++]=y;}}
J(F i=n-1;i>=0;--i){F x=top[i];V[x].r=ag(V[x].r,n-(F)desc[x].aa());
J(F y:V[x].a8){V[y].r=ag(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=ar;}++dl[V[x].r];}}ae retain(){
M(aq.c<cheap.c) cheap=aq;M(aq.c<=B){I v=aq.az();M(v>aH){feasible=ar;a5=aq;aH=v;}}}
ab Density {ak Arc{F u,rev;ll flow;};ak Cut{aE<Arc> adj[N+2];F lev[N+2],pos[N+2],q[N+2];
static ay F S=0,T=N;ae add(F x,F y,ll aM){
adj[x].aC({y,F(adj[y].aQ()),aM});adj[y].aC({x,F(adj[x].aQ())-1,0});}aj bfs(){
memset(lev,0,a7 lev);lev[0]=1;q[0]=0;F h=0,t=1;ao(h<t){F x=q[h++];
J(aN &a:adj[x])M(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}G lev[T];}ll push(F x,ll aM){
M(x==T)G aM;J(F& k=pos[x];k<(F)adj[x].aQ();++k){Arc& a=adj[x][k];M(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,ag(aM,a.flow));M(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;G z;}}}lev[x]=0;G 0;}ae run(){
ao(bfs()){memset(pos,0,a7 pos);ao(push(S,1LL<<60)>0){}}}};Cut net;F mark[N],version;I pr[N];
ae split(ad aE<F>& s){ll O=0,P=0;++version;
J(F x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();M(s.aQ()>1){
net.adj[0].clear();net.adj[N].clear();J(F x:s){ll z=V[x].p*O-V[x].o*P;
M(z>0)net.add(0,x,z);an M(z<0)net.add(x,N,-z);J(F y:V[x].a8)M(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();aE<F> a,b;J(F x:s)(net.lev[x]?a:b).aC(x);
M(!a.empty()&&!b.empty()){split(a);split(b);G;}}I f=5.*P/(O+5.*P);J(F x:s)pr[x]=f;}
ae compute(){aE<F> all(n);iota(all.begin(),all.aJ(),1);split(all);}}aj tile(F l,F r,I aJ){
F k=r-l+1;M(k<2||k>20)G X;F id[N]={},pr[21]={},ok[21]={};F a[21];
J(F i=0;i<k;++i){F x=aq.a[l+i];a[i]=x;id[x]=1<<i;}J(F i=0;i<k;++i){
F x=a[i];J(F y:V[x].a8)pr[i]|=id[y];J(F j=0;j<k;++j)M(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
ad F L=1<<k;ay ll inf=1LL<<61;static ll f[1<<20];static F poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;J(F s=0;s<L-1;++s)M(f[s]!=inf){M((s&8191)==0&&cpu()>aJ)G X;
F v=ok[aW(s)]&~s;ao(v){F j=al(v);v&=v-1;M(pr[j]&~s)Z;
F t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;M(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
M(f[L-1]==inf)G X;F z=L-1;J(F i=r;i>=l;--i){F j=from[z];z^=1<<j;aq.a[i]=a[j];}G ar;}
ae tiled(I aJ){F rmax=0,l=1;J(F i=1;i<=n&&cpu()<aJ;++i){rmax=aB(rmax,V[aq.a[i]].r);
M(rmax==i){tile(l,i,aJ);l=i+1;}}aq.assess();retain();}ab Block {using Bits=bitset<N>;using U=uint64_t;
ak Lot{U free[8]{},aK=0;F ac[N],aD[N],high=0,aU=0,bf=0;ae open(){ac[0]=1;J(F t=1;t<=n;++t){
ac[t]=t+1;aD[t]=t-1;F q=t>>6;free[q]|=U(1)<<(t&63);aK|=U(1)<<q;}aD[n+1]=n;}ae put(F x){
F q=x>>6;U aw=free[q]&(~U(0)<<(x&63));M(!aw){U mask=aK&(~U(0)<<(q+1));M(!mask){high=n+1;G;}
q=am(mask);aw=free[q];}F j=q*64+am(aw);free[q]^=aw&-aw;M(!free[q])aK^=U(1)<<q;
high=aB(high,j);M(j<=aU){--bf;M(j==aU)aU=aD[j];}ac[aD[j]]=ac[j];aD[ac[j]]=aD[j];}
F start(F d){M(d<=0)G 1;ao(bf<d)++bf,aU=ac[aU];ao(bf>d)--bf,aU=aD[aU];
G aU+1;}};Bits bh(ad F* jobs,F k){M(k<1||k>n)G {};F l=1,r=n+1-k;Bits pin,a8,post;
J(F i=0;i<k;++i){F x=jobs[i];M(pin[x]||a8[x])G {};l=aB(l,V[x].l-i);r=ag(r,V[x].r-i);M(l>r)G {};
pin.set(x);a8|=anc[x];post|=desc[x];}a8&=~pin;post&=~pin;M((a8&post).any())G {};F head[N]{},link[N]{};
J(F i=1;i<=n;++i)M(!pin[i]){M(a8[i])l=aB(l,V[i].l+1);M(post[i])r=ag(r,V[i].r-k);F d=a8[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}M(l>r)G {};Lot p;p.open();F m=0,a3[N]{};J(F b=1;b<=n;++b){
J(F j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}F h=b-k+1;M(!m||p.high<h)Z;
F lo=p.start(h-m),hi=ag(b+1,p.high);assert(lo>=1&&lo<=hi);++a3[lo];--a3[hi+1];}Bits ans;
J(F t=1,v=0;t<=r;++t){v+=a3[t];M(!v&&t>=l)ans.set(t);}G ans;}}ab Frame {ay F K=20;
using U=unsigned;F left[N],right[N],regret[N][N],order[N][K],pred[N][K],aF[N],drop[N];
ll states,arcs,cuts;F width;aj tighten(I aJ){J(F i=1;i<=n;++i){M(!(i&31)&&cpu()>aJ)G X;
aN bh=Block::bh(&i,1);M(bh.none())G X;F a=1,b=n;ao(!bh[a])++a;
ao(!bh[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);J(F i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}G ar;}ll tab[K][2][1024];
Y ll at(F s,F c,F j){G regret[order[s][c]][order[s][j]];}aj solve(I aJ){width=0;
F id[N]={},base[N]={},used=0;fill(aF,aF+n+1,0);fill(drop,drop+n+1,0);J(F t=1;t<=n;++t){
J(F x=1;x<=n;++x)M(V[x].l==t){F h=al(~U(used));M(h==K){width=K+1;G X;}
width=aB(width,h+1);id[x]=h;used|=1<<h;J(F j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
aF[t]=used;used^=drop[t];}M(cpu()>aJ||!width)G X;ll lower=Cbase;J(F i=1;i<=n;++i)J(F j=1;j<i;++j){
F u=V[i].o*V[j].p,v=V[j].o*V[i].p;F a5=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:ag(u,v);
lower+=a5;regret[i][j]=aB(0,u-a5);regret[j][i]=aB(0,v-a5);}M(lower>B)G X;
ad F aQ=1<<width,aw=width/2,lo=1<<aw,hi=aQ>>aw;F frequency[K+1]={},total=0,done=0;
aE<F> key(aQ);J(F j=0;j<aQ;++j)key[j]=frequency[aW(j)]++;J(F t=1;t<=n;++t){
done+=aW(drop[t]);base[t]=total;total+=frequency[t-done];}M(cpu()>aJ)G X;
ay ll inf=1LL<<61;aE<unsigned char> history(total);
aE<ll> bb[]={aE<ll>(aQ,inf),aE<ll>(aQ,inf)};aE<F> aK[2];
bb[0][0]=lower;aK[0].aC(0);J(F t=1;t<=n;++t){M(cpu()>aJ)G X;
F a=(t-1)&1,b=1-a;aK[b].clear();ll constant[K];J(F h=0;h<width;++h)M(aF[t]>>h&1){F x=order[t][h],q=0;
J(F y:V[x].a8)M(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;J(F j=1;j<=n;++j)M(V[j].r>=t)z+=regret[x][j];
constant[h]=z;J(F j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,al(j));
J(F j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,aw+al(j));}J(F s:aK[a]){
M(!(++states&8191)&&cpu()>aJ)G X;ll az=bb[a][s];bb[a][s]=inf;
F a4=aF[t]&~s,must=a4&drop[t];M(must){M(must&(must-1))Z;a4=must;}ao(a4){
F h=al(a4);a4&=a4-1;M(pred[t][h]&~s)Z;F ac=(s|(1<<h))&~drop[t];++arcs;
ll v=az+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>aw];M(v>B){++cuts;Z;}M(v>=bb[b][ac])Z;
M(bb[b][ac]==inf)aK[b].aC(ac);bb[b][ac]=v;history[base[t]+key[ac]]=h;}}
M(aK[b].empty())G X;}Plan q=aq;F s=0;J(F i=n;i;--i){F h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();M(s||q.c!=bb[n&1][0]||q.c>B)G X;F bf[N]={};
J(F i=1;i<=n;++i){F x=q.a[i];M(!x||x>n||bf[x]||V[x].l>i||V[x].r<i)G X;
J(F y:V[x].a8)M(!bf[y])G X;bf[x]=i;}aq=q;retain();G ar;}ae aA(I aJ){
M(!tighten(aJ))G;aq=cheap;tiled(aJ);M(!feasible)solve(aJ);}}I a0[N];
ae construct(I noise,aj iso=X){F cnt[N],rem[N]={};I pri[N];ll O[N],P[N];J(F i=n-1;i>=0;--i){
F x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].a8.aQ();aN& s=V[x].suc;
M(s.aQ()>1)sort(s.begin(),s.aJ(),[&](F i,F j){G O[i]*P[j]<O[j]*P[i];});
J(F y:s)M(V[y].a8.aQ()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
a0[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);M(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
J(F t=1;t<=n;++t){F av=t,q=0;ao(av<n&&(q+=rem[av])<av-t+1)++av;I key=-1.e80;F x=0;
J(F j=1;j<=n;++j)M(!cnt[j]&&V[j].l<=t&&V[j].r<=av&&pri[j]>key){x=j;key=pri[j];}
assert(x);aq.a[t]=x;cnt[x]=-1;--rem[V[x].r];J(F y:V[x].suc)--cnt[y];}aq.assess(); retain();}
F ix[N],po[N],pp[N],bi[N],aY[N];F sl[N],sr[N];Edge lost[N];F tmp[N];Y F le(F x){
F v=bi[x];M(v)G v;v=V[x].l;J(F y:V[x].a8)v=aB(v,ix[y]+1);G bi[x]=v;}Y F ri(F x){
F v=aY[x];M(v)G v;v=V[x].r;J(F y:V[x].suc)v=ag(v,ix[y]-1);G aY[x]=v;}
Y ae rebuild(F l,F r,aj reset=X){F* a=aq.a;J(F i=l;i<=r;++i){
F x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
M(!reset){J(F u:h.a8)aY[u]=0;J(F u:h.suc)bi[u]=0;}}lost[r]=E[a[r]][a[r+1]];}ae reset(){
memset(bi,0,a7 bi);memset(aY,0,a7 aY);rebuild(1,n,ar);}
Y aj shift(F b,F c,F d){M(!d)G ar;F* z=d>0?sr:sl;F h=abs(d);
J(F j=b+1;j<=c;++j)M(z[j]<h)G X;G ar;}Y aj fwd(F a,F b,F d){
M(b==a+1)G ri(aq.a[b])>=d;J(F i=b;i>a;--i){M(sr[i]<d-b)G X;
J(F j:V[aq.a[i]].suc)M(ix[j]>b&&ix[j]<=d)G X;}G ar;}Y aj rev(F a,F c,F d){
M(c+1==d)G le(aq.a[d])<=a+1;J(F i=c+1;i<=d;++i){M(sl[i]<c-a)G X;
J(F j:V[aq.a[i]].a8)M(ix[j]>a&&ix[j]<=c)G X;}G ar;}ak Move {F a,b,c,d;ll dc;Edge dx;
Y aj ok() ad {M(b==c){M(b-a<=d-c)G fwd(a,b,d)&&shift(c,d,a-b);G rev(a,c,d)&&shift(a,b,d-c);}
G fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}Y ae eval(){F* p=aq.a;M(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}an{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}Y ae apply(){F* p=aq.a;F x=b-a,y=c-b,z=d-c;
M(!y){M(x<=z){aT(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);aT(p+a+z+1,tmp,x*4);}
an{aT(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);aT(p+a+1,tmp,z*4);}}an M(x==z){
J(F i=1;i<=x;++i)swap(p[a+i],p[c+i]);}an{
aT(tmp,p+a+1,x*4);aT(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
aT(p+a+1,tmp+x,z*4);aT(p+c+z-x+1,tmp,x*4);}aq.g+=dx.g;aq.e+=dx.e;aq.c+=dc;M(y&&x==z){
F u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;J(F k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}an rebuild(a+1,d);}};I R=1;F topK[N],nbr[N][N];ae lists(I as){I s=0,s2=0;F aa=0;
J(F i=1;i<=n;++i){aN h=[&](F j){G E[i][j].g-as*.000002*E[i][j].e;};F t=0;
J(F j=1;j<=n;++j)M(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
M(desc[i][j]&&(desc[i]&anc[j]).any()) Z;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++aa;}
sort(nbr[i],nbr[i]+t,[&](F x,F y){G h(x)>h(y);});topK[i]=t;}
M(aa)R=aB(50.,sqrt(aB(0.,s2/aa-(s/aa)*(s/aa))));}Y F span(F h){F t=rng()&7;
M(t<2)G h;M(t<5)G ag(h,12);M(t==5)G ag(h,4);G 1+pick(h);}
Y F length(){G 1+al((rng()&0x3fff)|0x4000);}Y aj suggest(Move& u,F kind){
F i=1+pick(n),x=aq.a[i];M(kind<4){aj dir=rng()&1;F h=dir?ri(x)-i:i-le(x);M(h<1)G X;
F j=1+pick(span(h));M(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}an{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}M(kind>=2&&j>1){
M(dir)u.c=u.d-1;an u.b=u.a+1;}}an M(kind<8){M(i==n)G X;F j=i+1+pick(span(n-i));u.a=i-1;u.d=j;
M(kind<6){M(rng()&1)u.c=u.b=ag(i+length()-1,j-1);an u.b=u.c=aB(i,j-length());}an{
F l=length(),r=(rng()&1)?l:length();M(l+r>j-i+1)G X;u.b=u.a+l;u.c=u.d-r;}}an{
F k=topK[x];M(!k)G X;F v=nbr[x][pick(ag(k,8+pick(48)))];F j=ix[v];M(i+1==j)G X;
F t=length();M(i+1<j){M(rng()&1){u.a=i;u.b=u.c=j-1;u.d=ag(n,j+t-1);}an{u.a=aB(0,i-t);u.b=u.c=i;u.d=j-1;}}an{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?ag(i-1,j+t-1):aB(j,i-t);}}G ar;}ll tries=0,legal=0,applied=0;
I logt[65536];ae anneal(I start,I stop,aj bb){M(!(stop>start))G;
I initial=bb?2.5e8:R*.65;I terminal=bb?4e4:R*.038;J(F batch=0;;++batch){
I f=(cpu()-start)/(stop-start);M(!(f<1.))ap;I T=initial*pow(terminal/initial,f);J(F k=0;k<4096;++k){
Move v;++tries;M(!suggest(v,pick(bb?8:12))||!v.ok())Z;++legal;v.eval();M(!bb&&aq.c+v.dc>B)Z;
I diff=bb?-I(v.dc):v.dx.g-aB(aq.g,1000)*(.000002*v.dx.e+v.dc*invB);
M(diff<0&&diff<T*logt[rng()&65535])Z;v.apply();++applied;retain();M(bb&&feasible)G;}}}
alignas(64) F W[N][N],oldW[N];I as;ab Mast {F lo[N],hi[N],k0[N],a3[N][N];ll y0[N][N];ae load(){
J(F x=1;x<=n;x++){F a=0,b=0;ll z=0;J(F i=1;i<=n;i++)M(i!=x){F c=V[i].o*V[x].p,d=V[x].o*V[i].p;
M(anc[x][i]||V[i].r<=V[x].l){++a;}an M(!desc[x][i]&&V[x].r>V[i].l){a3[x][b++]=c-d;z+=aB(0,d-c);}}
k0[x]=a;lo[x]=aB(a,V[x].l-1);hi[x]=ag(a+b,V[x].r-1);sort(a3[x],a3[x]+b);y0[x][a]=z;
J(F t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+a3[x][t];}}ll cone(F x,F y){
F a=aB(lo[x],lo[y]-1),b=ag(hi[x],hi[y]-1);M(a>b)G 1LL<<55;ao(a<b){F t=(a+b)/2;
M(a3[x][t-k0[x]]+a3[y][t+1-k0[y]]<0)a=t+1;an b=t;}
F d=desc[x][y]||V[x].r<=V[y].l?0:aB(0,V[x].o*V[y].p-V[y].o*V[x].p);G aB<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
F wk[N][N];ae initW(){as=aB(aq.g,1);F u[N]={},v[N]={};static aj good[N][N];
J(F x=1;x<=n;++x)J(F t=0;t<topK[x];++t)good[x][nbr[x][t]]=ar;
J(F x=0;x<=n;++x)J(F y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*as*E[x][y].e);Mast::load();
J(F x=1;x<=n;x++)J(F j=0;j<topK[x];j++){F y=nbr[x][j];
wk[x][y]=lround(ag(R*.47,Mast::cone(x,y)*(as*invB*.22)));W[x][y]-=wk[x][y];}J(F it=0;it<3;++it){
J(F x=1;x<=n;++x){F a[N],t=0;J(F y=1;y<=n;++y)M(good[x][y])a[t++]=W[x][y]-v[y];
M(t){F h=ag(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());u[x]=a[h];}}J(F y=1;y<=n;++y){F a[N],t=0;
J(F x=1;x<=n;++x)M(good[x][y])a[t++]=W[x][y]-u[x];
M(t){F h=ag(3,(t-1)/5);nth_element(a,a+h,a+t,greater<F>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;J(F x=0;x<=n;++x)J(F y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];Y I jitter(){uint32_t u=rng(),j=u&4095;M(j==4095)j=4096+((u>>12)&4095);
G noise[j];}long long chains,steps,imps,aX;F spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
ae initSpan(){J(F h=0;h<=10;++h)J(F x=1;x<=n;++x) spanCap[h][x]=h==10?n:ag(n,2+F(maxspan*(.22+h*.17)/x));}
F arcMode=1,arcGate=645,aI=0,arcExact=5;I arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
ak Arm {F floor[N],ac[N],mid[N],ok[N];} armF,armR;ab Pend {F mode=7,span=99,capacity=3;
I weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;ak Hold{
F aa=0,x[3],y[3];F pos(F j=0)ad{G j>=aa?-1:ix[x[j]];}
F debt(F j=0)ad{G j>=aa?0:aB(0,-W[x[j]][y[j]]);}I rebate()ad{
aN v=[&](F i){G aL(debt(i)-minimum*R,0.,ceiling*R);};G weight*v(0);}
aj apply(ad Move& q,F& p){F* a=aq.a;F r[7],m=0,aD=-1;aN key=[&](F j){G oldW[a[j]];};
J(F i=0;i<aa;++i){F z=ix[x[i]];M(a[z+1]==y[i]){++held;r[m++]=z;M(aD<0)aD=z;}an ++cut;}
aj changed=aD>=0&&key(aD)+margin*R<ag(0,key(p));M(changed){++promoted;p=aD;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;M(q.b!=q.c)r[m++]=q.a+q.d-q.c;aa=0;J(F i=0;i<m;++i){
F z=r[i],v=key(z);M(z==p||v>= -minimum*R)Z;F j=aa;M(j==capacity&&oldW[x[j-1]]<=v)Z;
M(j==capacity)--j;an ++aa;ao(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}G changed;}};}ab af {ay F S=1<<23;F now,quota[2]={51,51},balance[2];
I toll[2]={.30,.08};Y F code(F x){G (S/2-x)>>23;}Y F age(F i){G i!=now;}
Y F lift(F& a,F& b,F& c,F& d,F m){F r=code(m),aF=age(r);M(!balance[aF])G -1;
M(m==a)a+=r*S;an M(m==b)b+=r*S;an M(m==c)c+=r*S;an d+=r*S;G aF;}ak Entry{F *where,before;};
ak Book{Entry a[512];F used=0;ae mark(F& x,F d){a[used++]={&x,x};x+=d;}ae undo(F b=0){
ao(used>b){aN [p,v]=a[--used];*p=v;}}ae post(F& x){M(x< -S/2){F r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}ak Repair {F f[3],g[3],owed;I extra=0.,discount=0.,low,aM;aj aV;
ae prepare(ad Pend::Hold& wait,aj two,F k=0){
owed=wait.aa;J(F i=0;i<3;++i){f[i]=wait.pos(i);g[i]=ag(250000,wait.debt(i));}
aV=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*R;aM=Pend::ceiling*R;
extra=beta*aB(g[0]+discount*aL(g[1]-low,0.,aM),discount*aM)+.01;}
Y I add(F a,F b,F c,F d,F x,F y,F z,F t=0){F aD[2]={},s=0;J(F i=0;i<owed&&s<2;++i){
F h=f[i];M(h!=a&&h!=b&&h!=c&&h!=d)aD[s++]=g[i];}F j=ag(x,y),k=ag(z,t),l=aB(j,k),m=ag(aB(x,y),aB(z,t));
F one=aL(-ag(j,k),0,250000),two=aL(-ag(l,m),0,250000);F p=aB({two,ag(aD[0],one),aD[1]});
G beta*(aB(0,aD[0]-one)+discount*aL(p-low,0.,aM));}F ah; I beta,temp,coeff;
I aG,aR;Move a9,backup;F ac,aO;Y ae offer(I h,F a,F b,F c,F d,F nx){
M(h>aG){aR=aG;backup=a9;aO=ac;aG=h;a9.a=a;a9.b=b;a9.c=c;a9.d=d;ac=nx;}an{
aR=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;aO=nx;}}
template<aj reverse>Y ae aP(F a,F b,F d){++aX;F* p=aq.a;
F x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];F ax=ag(x,ag(y,z)),paid=-1;M(ax< -af::S/2){
F zero=0;paid=af::lift(x,y,z,zero,ax);ax=ag(x,ag(y,z));M(paid<0||ax< -af::S/2)G;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);M(aq.c+dc>B)G;
I h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*aB(-250000,ag(0,ax))-coeff*dc+temp*jitter();
M(paid>=0)h-=af::toll[paid]*R;M(aV&&h>aR-extra)h+=add(a,b,b,d,x,y,z);
M(h>aR)offer(h,a,b,b,d,ax==x?a:ax==y?d:a+d-b);}template<aj reverse>Y ae doSwap(F i,F j){
++aX;F* p=aq.a;F x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];F z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
F ax=ag(ag(x,y),ag(z,t)),paid=-1;M(ax< -af::S/2){paid=af::lift(x,y,z,t,ax);
ax=ag(ag(x,y),ag(z,t));M(paid<0||ax< -af::S/2)G;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);M(aq.c+dc>B)G;
I h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*aB(-250000,ag(0,ax))-coeff*dc+temp*jitter();
M(paid>=0)h-=af::toll[paid]*R;M(aV&&h>aR-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
M(h>aR)offer(h,i-1,i,j-1,j,ax==x?i-1:ax==y?i:ax==z?j-1:j);}
template<F bc>Y F flank(Arm& f,ad F *av,F tau){
ad F x=bc>0?ah:n-ah,last=n-x;F *p=aq.a;F room[N],block[N],stack[N],in[N];F troom=n,flat=n,mid=n;
J(F t=1;t<=last;++t){F i=x+t,j=bc>0?i:n+1-i;F a=bc>0?i:n-i,b=ah;
F tail=bc>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];F head=bc>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;F left=bc>0?sl[j]:sr[j],right=bc>0?sr[j]:sl[j];
room[t]=troom=ag(troom,right);f.floor[t]=flat=ag(flat,left);F z=left;J(F y:(bc>0?V[p[j]].a8:V[p[j]].suc)){
F s=(bc>0?ix[y]:n+1-ix[y])-x;M(s>0)z=ag(z,s-1);an M(bc<0)mid=ag(mid,-s);}block[t]=z;
M(bc<0)f.mid[t]=ag(mid,flat);}F top=0,take=last+1,ac=last+1,aa=0;F follow[N];J(F t=last;t>=1;--t){
f.ac[t]=ac;M(f.ok[t])ac=t;follow[t]=take;M(in[t])take=t;}f.ac[0]=ac;J(F t=last-1;t>=1;--t){
M(block[t+1]<t)stack[top++]=t+1;ao(top&&block[stack[top-1]]>=t)--top;
F aJ=ag(t+ag(room[t],av[t]),top?stack[top-1]-1:last);aa+=aJ-t;M(f.ok[t]){
M(bc>0)J(F u=t+1;u<=aJ;++u)aP<X>(ah,ah+t,ah+u);
an J(F u=t+1;u<=aJ;++u)aP<ar>(ah-u,ah-t,ah);}an{
M(bc>0)J(F u=follow[t];u<=aJ;u=follow[u])aP<X>(ah,ah+t,ah+u);
an J(F u=follow[t];u<=aJ;u=follow[u])aP<ar>(ah-u,ah-t,ah);}}G aa;}
Y ae filtered(ad F* av){F tau=F(-R*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=aX;F aa=flank<1>(armF,av,tau); aa+=flank<-1>(armR,av,tau);F aM=n-ah;
J(F t=1;t<=ah;++t){aM=ag(aM,armR.mid[t]);ao(aM&&armF.floor[aM]<t)--aM;M(!aM)ap;
F aJ=ag(av[t],aM);aa+=aJ;M(armR.ok[t]){J(F u=1;u<=aJ;++u)aP<X>(ah-t,ah,ah+u);}
an J(F u=armF.ac[0];u<=aJ;u=armF.ac[u])aP<X>(ah-t,ah,ah+u);}
aI=(aI*15+aa)/16;arcPairs+=aX-before;arcWould+=aa;}ae scan(){aR=aG=-1e100;
ad F* av=spanCap[pick(1000)<full?10:pick(10)];ad F x=ah;F* p=aq.a;M(pick(100)<swapprob){
J(F i=aB(1,x);i<=ag(x+1,n);++i){F l=le(p[i]),r=ri(p[i]);J(F j=l;j<=r;++j){
M(j<i-1){M(ri(p[j])<i)Z;doSwap<ar>(j,i);}M(j>i+1){M(le(p[j])>i)Z;doSwap<X>(i,j);}}}}
M(arcMode==2||(arcMode&&aI>=arcGate&&pick(100)>=arcExact)){filtered(av);G;}ll from=aX;F aM=n;
J(F b=x+1;b<n;++b){aM=ag(aM,sr[b]);M(!aM)ap;F aJ=ag(b+ag(aM,av[b-x]),n);
M(le(p[b+1])>x+1)Z;aP<X>(x,b,b+1);J(F d=b+2;d<=aJ;++d){M(sl[d]<b-x)ap;aj bad=X;
J(F j:V[p[d]].a8)M(ix[j]>x&&ix[j]<=b){bad=ar;ap;}M(bad)ap;aP<X>(x,b,d);}}aM=n;
J(F b=x-1;b>0;--b){aM=ag(aM,sl[b+1]);M(!aM)ap;F beg=aB(b-ag(aM,av[x-b]),0);M(ri(p[b])<x)Z;
aP<ar>(b-1,b,x);J(F a=b-2;a>=beg;--a){M(sr[a+1]<x-b)ap;aj bad=X;
J(F j:V[p[a+1]].suc)M(ix[j]>b&&ix[j]<=x){bad=ar;ap;}M(bad)ap;aP<ar>(a,b,x);}}aM=n;
J(F a=x-1;a>=0;--a){aM=ag(aM,sr[a+1]);J(F j:V[p[a+1]].suc)M(ix[j]>x)aM=ag(aM,ix[j]-x-1);M(!aM)ap;
F aJ=ag(n,x+ag(aM,av[x-a]));J(F d=x+1;d<=aJ;++d){M(sl[d]<x-a)ap;aP<X>(a,x,d);}}
aI=(15*aI+F(aX-from))/16;}};F widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;F rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<F D>aj cross(Repair& f,ad Move* aA=nullptr){ad F x=D>0?f.ah:n-f.ah;F *p=aq.a;
aN aF=[](F i){G D>0?i:n+1-i;};aN node=[&](F i){G p[aF(i)];};
aN as=[&](F i,F j){G D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
aN rm=[](F i){G D>0?sr[i]:sl[n+1-i];};aN lm=[](F i){G D>0?sl[i]:sr[n+1-i];};
ak Chord {F a,c,v,w;I key;};Chord list[10];F aa=0;aN top=[&](F a,F c){M(!rm(a+1))G;
M(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)G;F v=as(a,c),w=as(c,a);M(aA){F ax=ag(v,w);
M(ax>= -af::S/2||af::code(ax)!=af::now||!af::balance[0])G;
ax==v?v+=af::now*af::S:w+=af::now*af::S;M(ag(v,w)< -af::S/2)G;
list[aa++]={a,c,v,w,0.};G;}M(ag(v,w)< -af::S/2)G;
I key=v+w-as(a,a)-as(c,c)-f.beta*ag(0,ag(v,w))*.83+f.temp*jitter();
M(aa==topChord&&key<=list[aa-1].key)G;F idx=aa<topChord?aa++:aa-1;
ao(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};M(aA){++ropen;
F h[]={aA->a,aA->a+aA->d-aA->b,aA->d};J(F j=0;j<3;++j)J(F k=j+1;k<3;++k){
F a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];M((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}an M(x<n){
J(F c=x+2;c<n;++c)top(x,c);J(F a=0;a<x-1;++a)top(a,x);}F ml[N],mr[N];aj won=X;J(F u=0;u<aa;++u){
++chordReps;aN [a,c,v,w,ignore]=list[u];F len=c-a,umax=a,hi=c;J(F d=c+1;d<=ag(n,c+widthChord);++d){
M(lm(d)<len)ap;aj bad=X;M(d>c+1)J(F y:(D>0?V[node(d)].a8:V[node(d)].suc)){
F t=aF(ix[y]);M(t>a&&t<=c){bad=ar;ap;}}M(bad)ap;hi=d;}M(hi==c)Z;ml[c]=mr[c]=n;
J(F i=c-1;i>a;--i){ml[i]=ag(ml[i+1],lm(i+1));mr[i]=ag(mr[i+1],rm(i+1));}F lim=n;
F ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];F px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
J(F b=a+1;b<=ag(c-1,a+widthChord);++b){lim=ag(lim,rm(b));M(!lim)ap;
J(F y:(D>0?V[node(b)].suc:V[node(b)].a8)){F t=aF(ix[y]);M(t<=c)umax=aB(umax,t);}M(umax>b)Z;
F aJ=ag({hi,b+lim,b+len+mr[b]});J(F d=aB(c+1,b+len-ml[b]);d<=aJ;++d){M(b==a+1&&d==c+1)Z;
++chordPairs;rpairs+=aA!=nullptr;F oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];F py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);M(aq.c+dc>B)Z;F m=as(b,d),t=as(d,b);
F ax=ag(ag(v,w),ag(m,t));M(ax< -af::S/2)Z;
I z=v+w+m+t-as(a,a)-as(b,b)-as(c,c)-as(d,d)-f.coeff*dc-f.beta*aB(-250000,ag(ax,0))+f.temp*jitter();
M(aA){++rok;z-=af::toll[0]*R;}
M(f.aV&&z>f.aG-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);M(z>f.aG){
f.backup=f.a9;f.aO=f.ac;f.aR=f.aG;f.aG=z;won=ar;
M(D>0){f.a9.a=a;f.a9.b=b;f.a9.c=c;f.a9.d=d;}an{f.a9.a=n-d;f.a9.b=n-c;f.a9.c=n-b;f.a9.d=n-a;}
F where=ax==v?a:ax==w?a+d-b:ax==m?d:a+d-c;f.ac=D>0?where:n-where;}}}}M(aA&&won)++rhits;G won;}
ab Learn {I out[N],in[N],err=0;ll samples=0,refreshed=0;ak Note{F x,y,w;I az;};
Note notes[128];F aa=0,every=2100,last=0;F prior[N][N],blend=1;I rho=.039,seen=.1,debt=.25,ridge=.03;
ae init(){J(F i=0;i<=n;++i)aT(prior[i],W[i],a7 W[i]);}ae sample(F k,I az){
F x=aq.a[k],y=aq.a[k+1];notes[aa++]={x,y,prior[x][y],az};}ae finish(aj truncated){
I ba=notes[aa-1].az;J(F i=aa-1;i>=0;--i){aN [x,y,w,az]=notes[i];M(i+1<aa||!truncated){
I gap=(ba-az)*as;I estimate=(-w+out[x]+in[y]);M(estimate>seen*R){
I e=aL(gap-estimate,-R,R);++samples;err+=abs(e);
out[x]=aL((1.-rho*ridge)*out[x]+rho*e,-debt*R,debt*R);
in[y]=aL((1.-rho*ridge)*in[y]+rho*e,-debt*R,debt*R);}}ba=aB(ba,az);}aa=0;}
ae sync(){M(steps-last<every)G;++refreshed;last=steps;
F x[N],y[N];J(F i=0;i<=n;++i)x[i]=F(out[i]),y[i]=F(in[i]);
J(F i=0;i<=n;++i)J(F j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
F* p=aq.a;J(F i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}ab Flux {
ay F CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;ak Mask{U a[8]{};
ae set(F i){a[i>>6]|=U(1)<<(i&63);}ae del(F i){a[i>>6]&=~(U(1)<<(i&63));}
aj has(F i)ad{G (a[i>>6]>>(i&63))&1;}aj intersects(ad Mask& b)ad{
U v=0;J(F j=0;j<8;++j)v|=a[j]&b.a[j];G v!=0;}};ak a6{Mask be,ready;U a8[16],hash;F d,head,alt;
aj anchor;};ak Label{ll dc;I val;float bf;F aD,group,k,ac;};a6 GA[CAP],GB[CAP];
Label pool[ITEM],aK[CAP];F links[N][CAP],aF[HASH],a2,groups;Mask need[N],aZ[N],due[N],cand[N];
F succ[N][N],cnt[N];U token[N],op[N],table[64][256];
I w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;aj rev;
F rounds=7,sequence=0;I a1=0,freedom=89;I used=0.,late=.862;
F beam=640,radius=120,av=12,preserve=1;Y F rk(F x){G rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;I tangent,gain;Plan parent;
F atB[N],rankB[N],preB[N],sucB[N];aj weighted=X;I share=.285,shift=0.,bval[N];ae aO(){shift=0.;
J(F t=1;t<=n;++t){F x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;J(F i=0;i<=n;++i){I v=aB(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
Y I credit(F k,ad Mask& r){F x=sucB[k];I a=k==n||r.has(k+1)?arc[k]:mean;
I b=!x||r.has(x)?bval[k]:mean;G a+share*(b-a);}Y F diffB(ad a6& z,F t,F k){
G z.alt+z.be.has(atB[t])-(rankB[k]<=t);}ae prepare(){F* p=aq.a;
a6& root=GA[0];root={};root.anchor=ar;root.head=0;aK[0]={0,0.,0.f,0,0,0,-1};groups=1;
I q=.000002*aB(aq.g,1);coef=aB(aq.g,1)*invB;mean=0.;U x=1399123439;J(F i=0;i<=n;++i){
aZ[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;F u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;J(F j=0;j<=n;++j){
F v=p[rk(j)];F r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*as*r)-q*r;
M(w[i][j]>=R*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*R;aO();J(F i=1;i<=n;++i){F u=p[rk(i)];ad Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);aZ[aB(rev?n+1-h.r:h.l,i-radius)].set(i);ad aN& pred=rev?h.suc:h.a8;
M(pred.empty())root.ready.set(i);J(F v:pred){
F j=rk(ix[v]);M(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.be.set(i);root.hash^=token[i];}
aK[0].val=shift-credit(0,root.be);J(F t=2;t<=n;++t)J(F q=0;q<8;++q)aZ[t].a[q]|=aZ[t-1].a[q];
U total=0;J(F j=1;j<=n;++j){M(!(j&31))root.a8[j/32]=total;total+=op[j];}
J(F j=0;j<=n/8;++j)J(F k=1;k<256;++k){F i=j*8+al(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}Y U before(ad a6& g,F k){F i=k>>5,b=i*4;unsigned r=unsigned(g.be.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
G g.a8[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}ab Fare {
I share=.41,aM=1.25;float ba[N][N];ae init(){J(F i=1;i<=n;++i){
F x=aq.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll a5=0;J(F t=n;t>=i;--t){M(t<r&&!need[t+1].has(i)){
a5+=ll(F(op[i]))*F(op[t+1]>>32)-ll(F(op[i]>>32))*F(op[t+1]);a5=aB(a5,0LL);}an a5=0;
ba[t][i]=float(share*ag(aM*R,coef*a5));}}}Y I subtotal(ad a6& g,F t,F first){
M(first>t)G 0.;I q=0.;J(F i=first>>6;i<=(t>>6);++i){
U aw=g.be.a[i];M(i==t>>6)aw&=~U(0)>>(63-(t&63));
ao(aw){q+=ba[t][64*i+am(aw)];aw&=aw-1;}}G q;}}Y float trim(){
M(a2<=beam)G -1e30f;
nth_element(pool,pool+beam,pool+a2,[](ad Label& a,ad Label& b){G a.bf>b.bf;});a2=beam;
G pool[beam].bf;}aj optimize(I aJ){I old=aH;prepare();Fare::init();a6* aV=GA,*ac=GB;
J(F t=1;t<=n;++t){M(cpu()>=aJ)G X;a2=0;float worst=-1e30f;J(F g=0;g<groups;++g){
M(!(g&255)&&cpu()>=aJ)G X;a6& z=aV[g];++scans;F f=0,ai=0;J(F i=0;i<8;++i){
U aw=z.be.a[i];M(!f&&aw)f=i*64+am(aw);U d=aw&due[t].a[i];M(d){
M(ai||(d&(d-1))){ai=-1;ap;}ai=i*64+am(d);}}M(ai<0)Z;
M(t-f>radius){M(ai&&ai!=f)Z;ai=f;}I fare=Fare::subtotal(z,t,f);
F d=z.d+z.be.has(t);aN add=[&](F k){++trials;F nd=d-(k<=t),bd=diffB(z,t,k);M(ag(nd,bd)>av)G;
U a=before(z,k);ll diff=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32);I val=-1e100;F sel=-1;
J(F h=z.head;h>=0;h=aK[h].ac){++joined;I r=aK[h].val+w[aK[h].k][k];M(r>val)val=r,sel=h;}
val-=coef*diff;M(z.be.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
F b=preB[k];M(z.be.has(b))val+=share*(mean-bval[b]);M(t==n)val+=w[k][0]-credit(k,z.be);
I env=weighted?nd+share*(bd-nd):I(ag(nd,bd));
float a0=val+fare-(k<=t?Fare::ba[t][k]:0.f)+R*env*(gamma+quad*env);
M(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))a0=1e30f;M(a0<worst)G;
pool[a2++]={aK[sel].dc+diff,val,a0,sel,g,k,nd};M(a2==ITEM)worst=trim();};M(ai){
M(z.ready.has(ai)&&aZ[t].has(ai))add(ai);}an{J(F i=0;i<8;++i){
U aw=z.ready.a[i]&aZ[t].a[i];M(!aw)Z;M(gate>-9.){U can=0;
J(F h=z.head;h>=0;h=aK[h].ac)can|=cand[aK[h].k].a[i];M(i==f/64)can|=U(1)<<(f&63);aw&=can;}
ao(aw){F k=i*64+am(aw);aw&=aw-1;add(k);}}}}M(!a2)G X;trim();survive+=a2;
M(t==n)ap;memset(aF,0,a7 aF);groups=0;J(F h=0;h<a2;++h){aN u=pool[h];F k=u.k;
links[t][h]=(u.aD<<9)+k;ad a6& z=aV[u.group];Mask r=z.be;r.del(k);
U hash=z.hash^token[k];F idx=hash&(HASH-1);ao(aF[idx]){aN& old=ac[aF[idx]-1];
M(old.hash==hash&&!memcmp(&old.be,&r,a7 r))ap;idx=(idx+1)&(HASH-1);}M(!aF[idx]){
a6& y=ac[groups];aF[idx]=++groups;y=z;y.hash=hash;y.be=r;y.alt=diffB(z,t,k);
y.d=u.ac;y.head=-1;y.anchor=!y.d;y.ready.del(k);J(F i=0;i<cnt[k];++i){
F v=succ[k][i];M(!r.intersects(need[v]))y.ready.set(v);}J(F i=(k>>5)+1;i<=n/32;++i)y.a8[i]-=op[k];}
a6& y=ac[aF[idx]-1];u.ac=y.head;y.head=h;u.val-=credit(k,r);aK[h]=u;}swap(aV,ac);}
++completed;tangent=-1e90;F at=-1;
J(F i=0;i<a2;++i)M(pool[i].val>tangent&&aq.c+pool[i].dc<=B)tangent=pool[i].val,at=i;M(at<0)G X;
Plan trial=aq;trial.a[rk(n)]=aq.a[rk(pool[at].k)];
J(F i=n-1,h=pool[at].aD;i;--i){F z=links[i][h];trial.a[rk(i)]=aq.a[rk(z&511)];h=z>>9;}trial.assess();
M(trial.az()>aH+1e-14){++wins;a5=trial;aH=trial.az();
gain+=100.*(exp(aH)-exp(old))/(Q+100000*(n-1));}G ar;}aj recorded=X;ae capture(I progress){
M(!recorded&&progress>=.25){parent=a5;recorded=ar;}}ae final(I aJ){I begin=cpu();
M(begin+.004>=aJ)G;aq=a5;reset();a1=0.;M(!recorded)parent=aq;J(F i=1;i<=n;++i){F x=aq.a[i];
a1+=ag(i-le(x),120)+ag(ri(x)-i,120);}a1*=.5/n;M(a1>freedom)G;
I stop=begin+(aJ-begin)*(a1>53?.55:.92);I factor=sqrt(480./n)*aL(sqrt((stop-begin)/.49),.25,1.1);
F base=aL(F(beam*factor),64,1800),miss=0;I pace=0.;J(F i=0;i<rounds;++i){I a=cpu(),left=stop-a;
M(left<.004||miss>=3)ap;rev=(i+sequence)&1;aq=a5;reset();weighted=i>=3;beam=base;M(i>=2){
beam=aL(F(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}M(pace>0){M(left<pace*74)ap;
beam=ag(beam,F(ag(3000.,left*.82/pace)));}I mark=aH;M(!optimize(stop))ap;I speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;M(aH>mark+1e-14)miss=0;an ++miss;}used+=cpu()-begin;}}ab Site{
I az[N],avg;I bonus(F t){G aL(.83*az[t],-.65*R,.65*R);}
ae note(F t,I ac){I y=aB(0.,ac)-aB(0,-W[aq.a[t]][aq.a[t+1]]);
I a=aL(y,-2.*R,2.*R);avg+=.0017*(a-avg);az[t]+=.116*(a-avg-az[t]);}}ab Recourse{
F mode=1,maxBack=5;I margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
ak Pending{Move original,other;F otherPivot,base,aa;I paid,alt;aj valid;
ae reverse(af::Book& book){book.undo(base);F a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();J(F i:{a,b,c,d})oldW[aq.a[i]]=W[aq.a[i]][aq.a[i+1]];
--Learn::aa;}};}F ctrl=7;I heat=.275,gumb=.067,wide=.94;I goal=.47,tmax=.59,targetEnd=.024,cut=.32;
I coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;F dmin=9,dband=43,cperiod=40,tourMax=3;ab Cup {
ay F K=4;F owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];F q,task[K][N],aQ[K];
aj augment(F i){J(F k=0;k<degree[i];++k){F j=target[i][k];M(seen[j]==stamp)Z;
M(!owner[j]){owner[j]=i;G ar;}}J(F k=0;k<degree[i];++k){F j=target[i][k];M(seen[j]==stamp)Z;
seen[j]=stamp;M(augment(owner[j])){owner[j]=i;G ar;}}G X;}aj cover(aj){J(F i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;J(F j=i+1;j<=n;++j){
F x=aq.a[i],y=aq.a[j];M(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
J(F i=n;i;--i){++stamp;augment(i);}q=0;J(F i=1;i<=n;++i)M(owner[i])nxt[owner[i]]=i;an ++q;
M(q>K||q<2)G X;q=0;J(F i=1;i<=n;++i)M(!owner[i]){aQ[q]=0;
J(F j=i;j;j=nxt[j])task[q][++aQ[q]]=aq.a[j];++q;}G ar;}}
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
#line 417
#include <memory>
#define F int
#define G return
#define I for
#define J double
#define M false
#define R if
#define X continue
#define Y reroute
#define Z cur
#define aa vector
#define ab push_back
#define ac namespace
#define ad cheap
#define ae while
#define af feasible
#define ag edgeScale
#define ah start
#define ai choices
#define aj auto
#define ak backwards
#define al states
#define am progress
#define an Recourse
#define ao AL262RescueCut
#define ap value
#define aq before
#define ar end
#define as true
#define av trace
#define aw size
#define ax first
#define ay const
#define az min
#define aA bestVal
#define aB rest
#define aC bool
#define aD count
#define aE sizeof
#define aF random
#define aG hash
#define aH base
#define aI stamp
#define aJ reset
#define aK pending
#define aL cost
#define aM Ledger
#define aN price
#define aO break
#define aP last
#define aQ best
#define aR __builtin_ctzll
#define aS stopped
#define aT row
#define aU cpu
#line 418
ac Loom {using Byte=unsigned char;constexpr J neg=-1e90;constexpr F cap=80000000;
F d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
F dep[4][4][N],ah[4][N],finish[4][N],beg[N],L[N],H[N];
F bot[N][N],top[N][N],aI[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{F r=0,m=0,c=0;
unique_ptr<J[]> buf;unique_ptr<F[]> addr;unique_ptr<Byte[]> av;void reserve(F a,F b,F t){
R(r<a)buf.aJ(),buf.aJ(new J[r=a]);R(m<b)addr.aJ(),addr.aJ(new F[m=b]);
R(c<t)av.aJ(),av.aJ(new Byte[c=t]);}} arena;J a[N][N],b[N][N],z[N][N],w[N][N],co;
F why,al,rows,used;inline J fee(F i,F k,F y){
G co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}void setup(F rad){F id[]={0,1,2,3};
I(F i=0;i<Cup::q;++i)I(F j=0;j<i;++j)R(Cup::aw[id[i]]>Cup::aw[id[j]])swap(id[i],id[j]);
I(F i=0;i<4;++i){d[i]=i<Cup::q?Cup::aw[id[i]]:0;I(F u=1;u<=d[i];++u){
F y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
I(F i=0;i<4;++i){I(F u=1;u<=d[i];++u){F y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
I(F j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];I(F p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;I(F u=d[i];u;--u)hi[i][u-1]=az(V[x[i][u]].r,hi[i][u])-1;}F m=0;I(F i=1;i<=n;++i){
F y=Z.a[i];rank0[y]=i;R(ch[y])beg[++m]=i;}beg[m+1]=n+1;I(F j=1;j<4;++j){F k=0;I(F u=0;u<=d[j];++u){
R(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);R(u+rad<d[j])hi[j][u]=az(hi[j][u],rank0[x[j][u+rad+1]]-1);
ae(k<d[0]&&dep[0][j][k+1]<=u)++k;ah[j][u]=dep[j][0][u];finish[j][u]=k;}}
I(F i=1;i<4;++i)I(F j=1;j<4;++j)R(i!=j){F a=0,b=0;I(F u=0;u<=d[i];++u){
ae(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;ae(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}F l=0,h=0;I(F i=0;i<=m;++i){ae(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
ae(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=az(h,beg[az(m,i+rad)+1]-1-i);}
J g=max(1,Z.g);co=g*invB;aj aL=[&](F u,F v){G E[u][v].g-.000002*g*E[u][v].e;};
I(F v=1;v<=n;++v){J aH=aL(x[ch[v]][r[v]-1],v);I(F u=0;u<=n;++u)w[u][v]=aL(u,v)-aH;}
I(F u=0;u<=n;++u)I(F k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=J;using I2 [[gnu::vector_size(16)]]=long long;
inline D2 load(ay J *p){D2 v;memcpy(&v,p,16);G v;}
inline I2 readTag(ay ll *p){I2 v;memcpy(&v,p,16);G v;}
inline void store(void *p,ay aj &v){memcpy(p,&v,16);}inline D2 mx(D2 x,D2 y){G x>y?x:y;}
J solve(F rad,Plan& out,J ar){al=rows=used=why=0;R(!Cup::cover(M)||Cup::q>4){why=2;G neg;}
setup(rad);F K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,az(cap,A*sz));
J *buf=arena.buf.get();F *addr=arena.addr.get();Byte *av=arena.av.get();memset(aI,-1,aE aI);
F v[4]={},step[]={0,0,C,1};I(F &u=v[1];u<A;++u)
I(F v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
I(F v3=max(left[1][3][u],left[2][3][v2]),e=az(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
R(!(rows++&1023)&&aU()>=ar){why=1;G neg;}v[3]=v3;F h=u+v2+v3;F l=L[h],p=H[h],id=v2*C+v3;
I(F i=1;i<4;++i){F j=v[i];l=max(l,max(ah[i][j],lo[i][j]-h));p=az(p,az(finish[i][j],hi[i][j]-h));}
R(l>p)X;R(al+p-l+1>cap){why=3;G neg;}addr[u*B*C+id]=al-l;Byte *path=av+al;
al+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*aE(ll));J *dst=buf+id*K;
F aP[]={0,x[1][u],x[2][v2],x[3][v3]};I(F i=1;i<4;++i){J *aT=dst+i*sz;R(!v[i]){
fill(aT+l,aT+p+1,neg);R(!h)aT[0]=0;X;}F j=v2-(i==2),k=v3-(i==3);
R(aI[j][k]!=u-(i==1)){fill(aT+l,aT+p+1,neg);X;}F ll=max(l,bot[j][k]),rr=az(p,top[j][k]);
R(ll>rr){fill(aT+l,aT+p+1,neg);X;}fill(aT+l,aT+ll,neg);fill(aT+rr+1,aT+p+1,neg);F y=aP[i];J f=0;
I(F c=1;c<i;++c)f+=fee(c,v[c],y);J d1=i==1?0:w[aP[1]][y],d2=i==2?0:w[aP[2]][y],d3=i==3?0:w[aP[3]][y];
J *src=dst-step[i]*K;F k0=ll;I(;k0<rr;k0+=2){F k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(aT+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}I(F k=k0;k<=rr;++k){
J e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;J p0=max(e0,e1),p1=max(e2,e3);
F t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));aT[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];I(F k=l+1;k<=p;++k){
J e0=dst[k-1],e1=dst[sz+k-1]+b[aP[1]][k],e2=dst[2*sz+k-1]+b[aP[2]][k],e3=dst[3*sz+k-1]+b[aP[3]][k];
J p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;aI[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}J aQ=neg;F h=-1;
I(F i=0;i<4;++i)R(buf[(i+1)*sz-1]>aQ)aQ=buf[(i+1)*sz-1],h=i;R(h<0){why=4;G neg;}
I(F i=0;i<4;++i)v[i]=d[i];out=Z;I(F t=n;t;--t){F where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
F prev=(av[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g=max(1,Z.g),real=out.g-Z.g-co*(out.c-Z.c)-g*.000002*(out.e-Z.e);G real;}}ac Loom {
F radius=8,passes,wins,all;J spent,saved;aC small(){F stack[4],c=0;I(F i=1;i<=n;++i){
F x=aQ.a[i],j=0;I(;j<c;++j){F z=stack[j];R(desc[z][x]||V[z].r<=V[x].l)aO;}R(j==c){R(c==4)G M;
stack[c++]=x;}}G as;}void run(J ar){J ah=aU();R(ah+.01>=ar||!small())G;Z=aQ;
R(!Cup::cover(M))G;F al=1;I(F i=0;i<Cup::q;++i)al*=Cup::aw[i]+1;
F rad=al<(ar-ah)*25.e6?n:az(n,radius);F miss=0;I(F i=0;i<20&&miss<2&&aU()+.005<ar;++i){Plan out;
J gain=solve(rad,out,ar-.003);R(why)aO;++passes;all+=rad==n;
R(gain>1.e-8&&out.c<=B&&out.ap()>aA+1.e-13){J old=aA;Z=out;retain();++wins;miss=0;
saved+=100.*(exp(aA)-exp(old))/(Q+100000.*(n-1));}else{R(rad==n)aO;rad=az(n,rad*2);++miss;}}
spent=aU()-ah;}}void chained(J ar){R(aU()>=ar)G;Z=aQ;aJ();initW();Learn::init();
I(F i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J ah=aU(),blockT=heat*ag;I(F i=0;i<=n;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];
F accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,aI=0;J now=ah;ae(as){
R((chains&15)==0||scanned-aI>=250000){now=aU();aI=scanned;}R(now>=ar)G;
J am=(now-ah)/(ar-ah);Flux::capture(am);R(Flux::rounds&&am>=Flux::late){
Plan current=Z;J old=aA;Loom::run(ar);Flux::final(ar);Z=aA>old+1e-12?aQ:current;aJ();
I(F i=0;i<=n;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];Flux::rounds=0;now=aU();R(now>=ar)G;
am=(now-ah)/(ar-ah);}Repair r{};r.pivot=pick(n+1);F tour=(ctrl&2)?pick(tourMax):3;
I(F j=0;j<tour;++j){F d=pick(n+1);aj w=[](F k){G W[Z.a[k]][Z.a[k+1]];};R(w(d)<w(r.pivot))r.pivot=d;
}++chains;F lo=n,hi=0;F depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
aM::Book book;copy_n(aM::quota,2,aM::balance);aj forbid=[&](F e){
F x=Z.a[e],y=Z.a[e+1];F* p=&W[x][y];book.mark(*p,-aM::S*(1+aM::now));};
J T=(ctrl&1)?blockT:ag*(heat*(1.-am)+.006*am);Plan keep,origin=Z;
J orig=Z.ap(),record=aA;J kbest=-1e100;F changed=0;an::Pending Y{};
Pend::Hold wait{},saved{};aC switched=M,armed=M,had=M,waiting=M,contains=M;
aC visited=M,pickedBackup=M;I(F k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=ag*gumb*(1.-roll*am)*uni();r.coeff=Z.g*invB;aM::now=k;r.prepare(wait,k+2<depth,k);r.scan();
R(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&aM::balance[0]&&pick(100)<rescueProb){aj p=&trail[k-1];
R(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else R(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
R(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;R(k)Site::note(r.pivot,r.highest);
R(Y.valid){using ac an;++offered;J continuation=Y.paid+max(0.,r.highest);
aC back=continuation+margin*ag<Y.alt+Site::bonus(Y.otherPivot);R(mode==2)back=back&&k<=2;
R(mode==3)back=back&&am>.42;R(back){
++rewound;Y.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=as;
r.move=Y.other;r.next=Y.otherPivot;r.highest=Y.alt;r.second=-1.e100;++Y.aD;}
Y.valid=M;}R(r.highest< -1e10)aO;J aq=Z.ap();F oldSize=book.used;aM::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);R(q.b!=q.c)forbid(q.c);lo=az(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
aj update=[&](F i){F& w=W[Z.a[i]][Z.a[i+1]];book.post(w);oldW[Z.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);R(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;
R((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);J val=Z.ap();Learn::sample(r.pivot,val);
R(val>kbest){keep=Z;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;R(visited)++an::won;}
R(an::mode&&Y.aD<an::maxBack&&r.highest-r.second<an::spread*ag&&k+1<depth){
J paid=(val-aq)*aN;R(paid<r.second-an::trigger*ag){
Y.original=q;Y.other=r.backup;Y.aH=oldSize;Y.paid=paid;Y.otherPivot=r.alternate;
Y.alt=r.second-an::faith*r.temp*3.;Y.valid=as;}}
R((steps&63)==0||scanned-aI>=250000){now=aU();aI=scanned;R(now>=ar)aO;}R(ctrl&4){
J residual=(val-orig)*aN-az(0,W[Z.a[r.pivot]][Z.a[r.pivot+1]]);
R((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();R(residual<-(cut*ag+branchTax*T)&&!Y.valid)aO;}}
book.undo();R(Learn::aD)Learn::finish(Learn::aD>=depth);++attempt;
R(changed&&kbest>orig+T/aN*logt[rng()&65535]){Z=keep;R(kbest!=orig){++accepted;turn+=changed;}else ++same;
R(aA>record){++improves;R(contains)++Pend::records;R(pickedBackup)++an::descended;}}else{++stuck;
Z=origin;}R((ctrl&1)&&attempt>=cperiod){J target=goal*pow(1.-am,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-J(accepted)/attempt)),.004*ag,tmax*ag);accepted=attempt=0;}
R((ctrl&8)&&Z.ap()<aA-24.*T/aN){Z=aQ;lo=0;hi=n;}R(hi>lo){R((hi-lo)*12>n)aJ();
else rebuild(lo+1,hi);I(F i=lo;i<=hi;++i)oldW[Z.a[i]]=W[Z.a[i]][Z.a[i+1]];}Learn::sync();}}ac Fray {
using ac Flux;F task[N],bound[N],slack[N],ax[N][N],ht[CAP*8];ll must[N],passes,al,arcs,trims;
Mask by[N];struct Pick{ll ap;U aG;F parent,k;} ai[CAP*2];F cutoff(F t,ay Mask& aB){F d=t-1;
I(;;){F b=ax[t][d],unselected=0;I(F i=0;i<8;++i)unselected+=__builtin_popcountll(aB.a[i]&by[b].a[i]);
F aD=t-1-(b-slack[b])+unselected;R(aD==slack[b])G b;R(aD<0||aD>=d)G 0;d=aD;}}
aC solve(J ar,F cap,aC ak,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};F rank[N],l[N],o[N],p[N],freq[N]={};I(F i=1;i<=n;++i){task[i]=i;
o[i]=ak?V[i].p:V[i].o;p[i]=ak?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](F x,F y){
F z=o[x]*p[y]-o[y]*p[x];G z?z<0:x<y;});I(F i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;I(F i=1;i<=n;++i){F x=task[i];rank[x]=i;
bound[i]=ak?n+1-V[x].l:V[x].r;l[i]=ak?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);R(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(F(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.aB.set(i);root.aG^=token[i];}I(F i=1;i<=n;++i){F x=task[i];must[i]=0;
I(F j=1;j<i;++j){F y=task[j];R(bound[i]<=l[j]||(ak?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];ay aj& prev=ak?V[x].suc:V[x].pre;
R(prev.empty())root.ready.set(i);I(F y:prev){
F j=rank[y];R(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
I(F j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}R(low>ceiling)G M;
I(F t=n;t;--t)I(F d=0;d<=n;++d)ax[t][d]=slack[t]<=d?t:ax[t+1][d];
I(F j=0;j<=n/8;++j)I(F k=1;k<256;++k){F i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
F aD=1,sz=8;ae(sz<8*cap)sz*=2;live[0].dc=low;I(F t=1;t<=n;++t){R(aU()>=ar)G M;
F num=0;ll worst=ceiling;memset(ht,0,sz*aE(F));aj prune=[&](){++trims;
nth_element(ai,ai+cap,ai+num,[](ay Pick& a,ay Pick& b){
G a.ap==b.ap?a.aG<b.aG:a.ap<b.ap;});worst=ai[cap].ap;num=cap;memset(ht,0,sz*aE(F));
I(F j=0;j<num;++j){F u=ai[j].aG&(sz-1);ae(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};I(F g=0;g<aD;++g){
R(!(g&63)&&aU()>=ar)G M;aj& z=active[g];F b=cutoff(t,z.aB);++al;I(F i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];ae(mask){F k=i*64+aR(mask);mask&=mask-1;++arcs;
U a=aq(z,k);ll extra=ll(F(op[k]))*F(a>>32)-ll(F(a))*F(op[k]>>32)-must[k];
ll v=live[g].dc+extra;R(v>worst)X;U aG=z.aG^token[k];F u=aG&(sz-1);ae(ht[u]){
aj& old=ai[ht[u]-1];R(old.aG==aG){Mask x=z.aB,y=active[old.parent].aB;x.del(k);y.del(old.k);
R(!memcmp(&x,&y,aE x))aO;}u=(u+1)&(sz-1);}R(!ht[u]){ht[u]=++num;ai[num-1]={v,aG,g,k};}
else R(v<ai[ht[u]-1].ap)ai[ht[u]-1]={v,aG,g,k};R(num==cap*2)prune();}}}R(!num)G M;
R(num>cap)prune();aD=num;I(F j=0;j<num;++j){aj u=ai[j];F k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.ap;
aj& y=next[j];y=active[u.parent];y.aG=u.aG;y.aB.del(k);y.ready.del(k);I(F d=0;d<cnt[k];++d){
F v=succ[k][d];R(!y.aB.intersects(need[v]))y.ready.set(v);}I(F d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=Z;I(F i=n,h=0;i;--i){F z=links[i][h];q.a[ak?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();R(q.c!=live[0].dc||q.c>ceiling)G M;aC seen[N]={};I(F i=1;i<=n;++i){
F x=q.a[i];R(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)G M;I(F y:V[x].pre)R(!seen[y])G M;
seen[x]=as;}Z=q;retain();G as;}void find(J ar){I(F cap:{128,1024,4096})I(F r=0;r<2;++r){
R(af||aU()>=ar)G;solve(ar,cap,r,cap==128?ad.c:B);}}}ac Peel {using ac Flux;
aC pilot(ay aa<F>& p,F*aq,F*after,J ar,Plan&res){constexpr F Q=11;
F n0=p.aw(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using ac Cup;I(F i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
I(F j=i+1;j<=n0;j++)R(desc[ad.a[p[i-1]]][ad.a[p[j-1]]])target[i][degree[i]++]=j;}
I(F i=n0;i;--i)++aI,augment(i);I(F i=1;i<=n0;i++)R(owner[i])nxt[owner[i]]=i;
I(F i=1;i<=n0;i++)R(!owner[i]){R(q==Q)G M;I(F j=i;j;j=nxt[j]){F y=ad.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}F ax[N]={},low[N],high[N];I(F k=0;k<n0;k++){
R(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);R(k&&band[k]!=band[k-1])ax[band[k]]=k;slot[band[k]]=k;
F x=ad.a[p[k]];low[x]=0;high[x]=n0-1;ae(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
ae(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}R(q<2)G M;F m=band[n0-1],D=0,off[Q][Q];
I(F i=0;i<q;i++){weight[i]=prod;R(prod>(~U(0))/(l[i]+1))G M;prod*=l[i]+1;
I(F j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
I(F k:p)I(F y=0;y<l[i];y++)R(anc[ad.a[k]][a[i][y]])need0[ad.a[k]][i]=y+1;}ay ll INF=1LL<<60;
R(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)G M;F aH[Q],span=0;
I(F i=0;i<q;i++)aH[i]=span,span+=l[i]+1;aa<ll>d((m+1)*D),f((m+1)*D),aL(m*span*q),mu(aL.aw());
ll tilt[N]={};aj pos=[&](F b,F i,F s,F j){G ((b*span+aH[i]+s)*q+j);};
aj step=[&](F k,F i,F s,F j,F t){F y=a[i][s];aj&x=V[y];
aC fail=need0[y][j]>t||max({s+t,low[y],ax[band[k]]})>az({s+t+n0-l[i]-l[j],high[y],k});
G 4000000000LL*fail+ll(o[i][s]+aq[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};I(F b=0;b<m;b++){
F v=slot[b];F gp=after[v]-after[v+1],go=aq[v+1]-aq[v];I(F i=0;i<q;i++){ll x=0;I(F z=1;z<=l[i];z++){
aj& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;I(F j=0;j<q;j++)R(i!=j)aL[pos(b,i,z,j)]=-x;}}}F rounds=m?20:0;
I(F it=0;it<=rounds;it++){fill(d.begin(),d.ar(),INF);fill(f.begin(),f.ar(),INF);fill(mu.begin(),mu.ar(),INF);
I(F i=1;i<q;i++)I(F j=0;j<i;j++){F w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
I(F b=m;b>=0;b--)I(F s=l[i];s>=0;s--)I(F t=l[j];t>=0;t--){F r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
R(b<m)v=d[r+D]+aL[pos(b,i,s,j)]+aL[pos(b,j,t,i)];R(s<l[i])v=az(v,d[r+w]+step(k,i,s,j,t));
R(t<l[j])v=az(v,d[r+1]+step(k,j,t,i,s));}
R(it<rounds)I(F b=0;b<m;b++)I(F s=0;s<=l[i];s++)I(F t=0;t<=l[j];t++){
F r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);R(s<l[i])f[r+w]=az(f[r+w],f[r]+step(k,i,s,j,t));
R(t<l[j])f[r+1]=az(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+aL[u]+aL[v];f[r+D]=az(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=az(mu[u],z);mu[v]=az(mu[v],z);}R(aU()>=ar)G M;}I(F b=m-1;b>=0;b--){F lim=slot[b]+1;
aa<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);I(F i=0;i<q;i++)I(F s=0;s<=l[i];s++){
I(F j=0;j<q;j++)R(j!=i)u[aH[i]+s]-=aL[pos(b,i,s,j)];}F W=lim+1;pref[0]=suf[q*W]=0;
I(F k=0;k<q;k++)I(F y=0;y<=lim;y++){F a=k*W+y,z=(q-k)*W+y;R(pref[a]!=INF)I(F s=0;s<=az(l[k],lim-y);s++)
pref[a+W+s]=az(pref[a+W+s],pref[a]+u[aH[k]+s]);R(suf[z]!=INF)I(F s=0;s<=az(l[q-1-k],lim-y);s++)
suf[z-W+s]=az(suf[z-W+s],suf[z]+u[aH[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];R(it==rounds)X;
I(F i=0;i<q;i++)I(F s=0;s<=l[i];s++){ll h=INF;
I(F v=0;v+s<=lim;v++)R(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=az(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);R(h==INF)X;ll avg=h+u[aH[i]+s]-pref[q*W+lim];
I(F j=0;j<q;j++)R(i!=j)avg+=mu[pos(b,i,s,j)];I(F j=0;j<q;j++)R(i!=j){
F k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);aL[k]+=z;R(abs(aL[k])>(1LL<<45))G M;}}}}
aa<ll>().swap(f);aa<ll>().swap(d);aa<ll>cal((n0+1)*D);I(F i=1;i<q;i++)I(F j=0;j<i;j++){
F w=l[j]+1,h=off[i][j];I(F k=n0-1;k>=0;k--){F b=band[k],hole=slot[b]==k&&b<m;
I(F s=l[i];s>=0;s--)I(F t=l[j];t>=0;t--){F r=h+D*k+s*w+t;aj get=[&](F x,F y){
G cal[D*(k+1)+h+x*w+y]+(hole?aL[pos(b,i,x,j)]+aL[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
R(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
R(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=az(z,get(s+1,t)+step(k,i,s,j,t));
R(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=az(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
R(aU()>=ar)G M;}struct Item{ll paid;U key;F aP,parent;};aa<Item> aT={{0,0,0,-1}};
F ht=az(n0+2,19);aa<F>index(1<<ht);aa<pair<ll,F>> heap={{0,0}};F num=0;ae(!heap.empty()){
pop_heap(heap.begin(),heap.ar());aj [f,g]=heap.back();heap.pop_back();R(aT[g].aP<0)X;
aT[g].aP=~aT[g].aP;R(!(++num&255)&&aU()>=ar)G M;Item Z=aT[g];F x[Q],k=0,mass=0;
I(F i=0;i<q;i++)x[i]=Z.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];R(k==n0){res=ad;
ae(k)res.a[p[--k]]=~aT[g].aP,g=aT[g].parent;G as;}I(F i=0;i<q;i++)R(x[i]<l[i]){
F y=a[i][x[i]];R(!cand[k].has(y))X;aC ok=as;I(F j=0;j<q;j++)R(x[j]<need0[y][j])ok=M;
R(!ok)X;U key=Z.key+weight[i];F h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
ae(index[h]&&aT[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=Z.paid+ll(mass+aq[k])*V[y].p+ll(after[k])*V[y].o;R(!index[h]){R(aT.aw()>=200000){G M;}
index[h]=aT.aw();aT.ab({1LL<<60,key,0,0});}F id=index[h];aj&u=aT[id];R(u.aP<0||u.paid<=fee)X;
u={fee,key,y,g};F z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
I(F z=1;z<q;z++)I(F j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
R(heap.aw()>=450000)G M;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.ar());}}G M;}
ll al,arcs;F parts,done;aC leaf(ay aa<F>& p,J ar){F m=p.aw();R(m<=1)G as;
F rank[N],aq[N],after[N],lo[N],hi[N];Mask all;I(F i=1;i<=n;++i)rank[ad.a[i]]=i;
I(F i:p)all.set(ad.a[i]);U aG=0,aF=37499816439ULL;I(F j=0;j<m;++j){
F x=ad.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
I(F y:V[x].pre)R(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
I(F y:V[x].suc)R(!all.has(y))r=az(r,rank[y]-1);
lo[x]=l;hi[x]=r;I(F t=0;t<m;++t)R(l<=p[t]&&p[t]<=r)cand[t].set(x);
aF^=aF<<13;aF^=aF>>7;aF^=aF<<17;token[x]=aF;aG^=aF;}F o=0,w=0;
I(F i=1;i<=n;++i)R(!all.has(ad.a[i]))w+=V[ad.a[i]].p;I(F i=1,t=0;i<=n;++i){F x=ad.a[i];
R(all.has(x)){aq[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;R(pilot(p,aq,after,ar,q))goto publish;{
Mask dom[N]={};I(F z:p){F y=ad.a[z];I(F h:p){F x=ad.a[h];
R(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])X;aC ok=as;
I(F a:V[y].suc)R(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=M;aO;}R(!ok)X;
F a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;R(a<0||b<0){R(d<=0||m>96)X;
I(F t=1;t<=n&&d>=0;++t)R(t!=x&&t!=y){F bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
R(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=az(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}R(d>0||(d==0&&x<y))dom[y].set(x);}R(aU()>=ar)G M;}
struct State{Mask aB;U h;F head;ll val;};aa<State> a,b;aa<unsigned> av;
static F tab[1<<17];F ah[N];a.assign(1,State{all,aG,0,0});av.clear();I(F t=0;t<m;++t){
ah[t]=av.aw();R(ah[t]>12000000)G M;memset(tab,0,aE tab);b.clear();
I(F j=0;j<(F)a.aw();++j){R(!(++al&63)&&aU()>=ar)G M;aj& u=a[j];Mask ready;
I(F z=0;z<8;++z){U f=u.aB.a[z]&cand[t].a[z];ae(f){F y=z*64+aR(f);f&=f-1;
R(!u.aB.intersects(need[y]))ready.set(y);}}I(F z=0;z<8;++z){U f=ready.a[z];ae(f){
F y=z*64+aR(f);f&=f-1;R(ready.intersects(dom[y]))X;++arcs;
ll ap=u.val+ll(u.head+aq[t])*V[y].p+ll(after[t])*V[y].o;Mask aB=u.aB;aB.del(y);U h=u.h^token[y];
F id=h&131071;ae(tab[id]){aj& v=b[tab[id]-1];R(h==v.h&&!memcmp(&v.aB,&aB,aE aB))aO;
id=(id+1)&131071;}R(!tab[id]){R(b.aw()==65536)G M;b.ab({aB,h,u.head+V[y].o,1LL<<61});
tab[id]=b.aw();av.ab(0);}F k=tab[id]-1;R(ap<b[k].val)b[k].val=ap,av[ah[t]+k]=(j<<9)|y;}}}
R(b.empty())G M;a.swap(b);}q=ad;
I(F i=m-1,k=0;i>=0;--i){unsigned h=av[ah[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();F seen[N]={};I(F i=1;i<=n;++i){F x=q.a[i];R(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)G M;
I(F y:V[x].pre)R(!seen[y])G M;seen[x]=1;}R(q.c<ad.c){Z=q;retain();}G as;}
void run(J ar){aa<aa<F>> aK(1);I(F i=1;i<=n;++i)aK[0].ab(i);
ae(!aK.empty()&&aU()<ar){aj p=move(aK.back());aK.pop_back();F m=p.aw(),a=0,b=0,aQ=0;
I(F i=0;i<m;++i){F lo=n,hi=0;I(F j=i;j<m;++j){aj& v=V[ad.a[p[j]]];lo=az(lo,v.l);hi=max(hi,v.r);
R(i&&lo<=p[i-1])aO;R(j+1<m&&hi>=p[j+1])X;F d=az(j+1-i,m-j-1+i);R(d>aQ)aQ=d,a=i,b=j+1;}}R(aQ){
aK.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);aK.ab(move(p));}else{
++parts;I(F j=0;j<m;++j)cand[j]={};done+=leaf(p,ar);}}}}ac Trim {F dropped=0;aC extra(F x,F y){
G V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){I(F x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](F y){G extra(x,y);});erase_if(V[x].pre,[&](F y){G extra(y,x);});}}}
#pragma GCC push_options
#pragma GCC optimize("O1,no-unroll-loops")
ac ao{J until;struct hE{F u,ej ;ll fh;};struct Cut{aa< hE>dU[N+2];F fm[N+2],bA[N+2],q[N+2];static constexpr F zF =0, Xf=N;aC aS=M;unsigned calls=0;void du(F x,F y,ll au){dU [x].ab({y,F(dU [y] .aw()),au});dU [y].ab({x,F(dU [x] .aw())-1,0});} aC bfs(){R(aU()>=until){aS=as;G M;}memset(fm,0,aE fm);fm [0] =1; q [0] =0; F h =0, t =1; ae(h<t){F x= q[h++];I(aj& a:dU [x])R( a.fh>0&&!fm[a.u])fm[a.u]=fm [x] +1, q[t ++]= a.u;}G fm[Xf];}ll push(F x,ll au ){R(aS)G 0;R(!(++calls&1023)&&aU()>=until){aS=as;G 0;}R( x==Xf)G au ;I(F&k=bA [x];k<(F)dU [x] .aw() ;++ k){hE&a=dU [x] [k] ;R( a.fh>0&&fm[a.u]==fm [x]+1){ll z=push(a.u,au<a.fh?au:a.fh); R( z>0){a.fh-=z;dU[a.u][a.ej].fh+=z;G z ;}}}fm [x] =0; G 0;}void fB(){ae(!aS&&bfs()){memset(bA,0,aE bA);ae(push(zF,1LL<< 60)>0){}}}};}
// Contest-only proposal. Recognize a native cash-isolated paired calendar, then certify the original log objective by a tangent and signed min-cut. No historical or target word.
ac AL262LateParity{
static F why,passes,unitprice;static ll escape;
struct Sheet{F k;aa<ll> h,c;Sheet(F k):k(k),h(k+1),c((k+1)*(k+1)){}
 void put(F a,F b,ay ll*p){R(a==b){R(a)h[a]+=p[3]-p[0];G;}R(a)h[a]+=p[2]-p[0];R(b)h[b]+=p[1]-p[0];R(a&&b){R(a>b)swap(a,b);c[a*(k+1)+b]+=p[0]+p[3]-p[1]-p[2];}}
 aC cut(F*bits){aa<F> f(k+1,-1),queue;I(F s=1;s<=k;s++)R(f[s]<0){f[s]=0;queue={s};I(size_t t=0;t<queue.aw();t++){F i=queue[t];I(F j=1;j<=k;j++){ll w=c[az(i,j)*(k+1)+max(i,j)];R(!w)X;F want=f[i]^(w<0);R(f[j]<0){f[j]=want;queue.ab(j);}else R(f[j]!=want)G M;}}}
 ao::Cut net;aa<ll>v=h;I(F i=1;i<=k;i++)I(F j=i+1;j<=k;j++){ll w=c[i*(k+1)+j];v[i]+=w*f[j];v[j]+=w*f[i];}I(F i=1;i<=k;i++)R(f[i])v[i]=-v[i];
 I(F i=1;i<=k;i++)I(F j=i+1;j<=k;j++)R(ll w=c[i*(k+1)+j]){R(w<0)w=-w;v[i]+=w;net.du(i,j,w);}I(F i=1;i<=k;i++){R(v[i]>0)net.du(0,i,v[i]);R(v[i]<0)net.du(i,N,-v[i]);}net.fB();R(net.aS)G M;I(F i=1;i<=k;i++)bits[i]=(net.fm[i]!=0)^f[i];G as;}
};
static aC solve(Plan&out){why=1;F oc=V[1].o;R(!oc)G M;I(F i=1;i<=n;i++)R(V[i].o!=oc)G M;
 aC used[N]{};F named[N]{},date[N]{},wh[N][2]{},at[N][2]{},k=0,sz0=0,p0=0,dx=0,dy=0;aa<F>ls,rs,prices;Plan aH{};
 I(F u=1;u<=n;u++)R(!used[u]){F l=low[u],r=high[u];R(wh[l][0]||wh[r][0])G M;used[u]=as;
 R(l==r){wh[l][0]=wh[l][1]=u;at[u][0]=at[u][1]=l;X;}F v=0;I(F j=u+1;j<=n;j++)R(!used[j]&&low[j]==l&&high[j]==r){R(v)G M;v=j;}R(!v||V[u].p!=V[v].p)G M;used[v]=as;k++;date[l]=date[r]=named[u]=named[v]=k;wh[l][0]=wh[r][1]=u;wh[l][1]=wh[r][0]=v;at[u][0]=at[v][1]=l;at[u][1]=at[v][0]=r;ls.ab(l);rs.ab(r);prices.ab(V[u].p);
 R(k==1){sz0=l+r;p0=V[u].p;}else R(!dx&&l+r!=sz0){dx=l+r-sz0;dy=V[u].p-p0;R(dx<0)dx=-dx,dy=-dy;R(dy<=0)G M;}}
 R(!k)G M;R(!dx){dx=dy=1;}I(F i=0;i<k;i++)R(ll(prices[i]-p0)*dx!=ll(ls[i]+rs[i]-sz0)*dy)G M;
 I(F t=1;t<=n;t++){R(wh[t][0]<=0||wh[t][1]<=0)G M;aH.a[t]=wh[t][0];}aH.assess();R(aH.c>B)G M;why=2;escape=0;
 R(aH.c<B){ay F inf=1<<28;aa<F>d(k*k,inf);I(F i=0;i<k;i++)I(F j=0;j<k;j++)R(i!=j)I(F t:{ls[j],rs[j]})R(ls[i]<t&&t<rs[i])d[i*k+j]=az(d[i*k+j],(t-ls[i])*(rs[i]-t));I(F h=0;h<k;h++){R(aU()>=ao::until)G M;I(F i=0;i<k;i++)R(d[i*k+h]<inf)I(F j=0;j<k;j++){F v=d[i*k+h]+d[h*k+j];R(v<d[i*k+j])d[i*k+j]=v;}}F ax=inf;I(F i=0;i<k;i++)ax=az(ax,d[i*k+i]);escape=ax==inf?-1:ll(ax)*dy*oc;R(ax<inf&&(B-aH.c)*dx>=escape)G M;}
 why=3;F aN=Q,old=-1;I(F pass=0;pass<6;pass++){R(aU()>=ao::until)G M;passes=pass+1;unitprice=aN;Sheet z(k);ll a[4];I(F t=1;t<n;t++){I(F x=0;x<2;x++)I(F y=0;y<2;y++){aj edge=E[wh[t][x]][wh[t+1][y]];a[2*x+y]=500000LL*edge.g-ll(aN)*edge.e;}z.put(date[t],date[t+1],a);}
 ay ll huge=100000000000000LL;
 I(F u=1;u<=n;u++)I(F v:V[u].suc){I(F x=0;x<2;x++)I(F y=0;y<2;y++)a[2*x+y]=at[u][x]<at[v][y]?0:-huge;z.put(named[u],named[v],a);}
 F bits[N]{};R(!z.cut(bits))G M;F pos[N]{};I(F t=1;t<=n;t++){out.a[t]=wh[t][bits[date[t]]];R(out.a[t]<=0||out.a[t]>n||pos[out.a[t]])G M;pos[out.a[t]]=t;}I(F u=1;u<=n;u++){R(pos[u]<low[u]||pos[u]>high[u])G M;I(F v:V[u].suc)R(pos[u]>=pos[v])G M;}
 out.assess();R(out.c!=aH.c)G M;R(out.g==aN){why=4;G as;}R(out.g==old)G M;old=aN;aN=out.g;}G M;}
}

#pragma GCC pop_options
F main(){read();ad.c=1LL<<62;construct(0.);R(n>1){I(F i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
I(F i=0;i<8&&(!af||i<2);++i)construct(uni()*.25);R(!af){Density::compute();construct(0.,as);
R(!af){Z=ad;tiled(LIMIT*.8);}R(!af)Frame::rescue(LIMIT*.81);R(!af)Peel::run(LIMIT*.26);
R(!af)Fray::find(LIMIT*.68);}Z=ad;aJ();R(!af)anneal(aU(),LIMIT,as);
R(af&&aU()+.002<LIMIT){Trim::run();Z=aQ;aJ();lists(Q+n*85000.);J fr=.09;
initSpan();J now=aU();anneal(now,now+(LIMIT-now)*fr,M);chained(LIMIT);}}
 R(!af&&n>1&&aU()<4.79){
  ao::until=4.82;Plan cert{};
  R(AL262LateParity::solve(cert)){Z=cert;retain();}
 }
 aj& res=af?aQ:ad;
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
