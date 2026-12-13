// CF2291A | https://codeforces.com/contest/2291/problem/A | v21_perf20
#include <bits/stdc++.h>
static_assert(sizeof(long long)>=8 && sizeof(int)>=4);
using namespace std;using ll=long long;using Timer=chrono::steady_clock;constexpr int N=505;constexpr double INF=1e100;const auto startTime=Timer::now();double elapsed(){return chrono::duration<double>(Timer::now()-startTime).count();}uint64_t seed=0x7fe32b81491a35d9ULL;int rnd(int range){seed^=seed<<7;seed^=seed>>9;return int(((seed>>32)*range)>>32);}struct Edge{int gain,risk;}edge[N][N];int n,qsum,lo[N],hi[N];ll budget,fixedCost,len[N],price[N];
vector<int>pred[N],succ[N],goodNext[N],goodPrev[N];bitset<N>before[N],after[N];double timeLimit,edgeScale,costScale,noise[16384];struct Route{array<int,N>a{};ll cost=LLONG_MAX;int quality=0,risk=0;void measure(){cost=fixedCost;quality=qsum;risk=0;ll prefix=0;for(int i=1;i<=n;++i){int x=a[i];cost+=prefix*price[x];prefix+=len[x];Edge e=edge[a[i-1]][x];quality+=e.gain;risk+=e.risk;}}double value()const{if(quality==0)return-1e50;
return log(double(quality))-cost/double(budget)-2e-6*risk;}}cheapest,best,cur;double bestValue=-INF;void record(const Route&s){if(s.cost<cheapest.cost)cheapest=s;if(s.cost<=budget&&s.value()>bestValue){bestValue=s.value();best=s;}}namespace input{constexpr int bufferSize=65536;unsigned char buf[bufferSize];int position,available;inline int get(){if(position==available){available=int(fread(buf,1,bufferSize,stdin));position=0;if(!available)return-1;}return buf[position++];}
template<bool decimal=false>
ll number(){int c;do c=get();while(c>=0&&c<=32);ll x=0;while (c >= '0' && c <= '9') {x = 10 * x + c - '0';c=get();}if constexpr(decimal){int scale=1000;if (c == '.') {for (c = get(); c >= '0' && c <= '9'; c = get()) {x = 10 * x + c - '0';scale/=10;}}x*=scale;}return x;}}void readInput(){using input::number;n=int(number());ll initial=number();budget=number();for(int x=1;x<=n;++x){qsum+=int(number<true>());len[x]=number();price[x]=number();
fixedCost+=initial*price[x]+number()*len[x];}for(int x=1;x<=n;++x)
for(int y=1;y<=n;++y)edge[x][y].gain=int(number<true>());for(int x=1;x<=n;++x)
for(int y=1;y<=n;++y)edge[x][y].risk=int(number<true>());int m=int(number());for(int i=0;i<m;++i){int x=int(number()),y=int(number());succ[x].push_back(y);pred[y].push_back(x);}for(int x=1;x<=n;++x){lo[x]=int(number());hi[x]=int(number());}}void enumerate(int i,int used,ll prefix,ll cost,ll remainingPrice){if(cost+prefix*remainingPrice>budget)return;if(i>n){cur.measure();record(cur);return;}for(int x=1;x<=n;++x){if((used>>x&1)||i<lo[x]||i>hi[x])continue;bool ready=true;
for(int y:pred[x])if(!(used>>y&1))ready=false;if(!ready)continue;cur.a[i]=x;enumerate(i+1,used|(1<<x),prefix+len[x],cost+prefix*price[x],remainingPrice-price[x]);}}bool unrestricted;void prepare(){unrestricted=true;for(int x=1;x<=n;++x)unrestricted&=lo[x]==1&&hi[x]==n;vector<int>topo;int deg[N];for(int x=1;x<=n;++x){deg[x]=int(pred[x].size());if(!deg[x])topo.push_back(x);}for(int i=0;i<n;++i){int x=topo[i];for(int y:succ[x]){before[y]|=before[x];before[y].set(x);
if(!--deg[y])topo.push_back(y);}}for(int i=n-1;i>=0;--i){int x=topo[i];for(int y:succ[x]){after[x]|=after[y];after[x].set(y);}}for(int rev:{0,1}){for(int x:topo){vector<int>releases;const auto&required=rev?after[x]:before[x];for(int y=1;y<=n;++y)
if(required[y])releases.push_back(rev?n+1-hi[y]:lo[y]);sort(releases.begin(),releases.end());int slot=1;for(int t:releases)slot=max(slot,t)+1;if(rev)hi[x]=min(hi[x],n+1-slot);else lo[x]=max(lo[x],slot);}reverse(topo.begin(),topo.end());}double base=qsum+80000.0*(n-1);auto weight=[base](int x,int y){return edge[x][y].gain/base-2e-6*edge[x][y].risk;};double s=0,ss=0,c=0;int count=0;for(int x=1;x<=n;++x){for(int y=1;y<=n;++y){
if(x==y||before[x][y]||hi[x]+1<lo[y]||lo[x]+1>hi[y])continue;if((after[x]&before[y]).any())continue;goodNext[x].push_back(y);goodPrev[y].push_back(x);double w=weight(x,y);s+=w;ss+=w*w;c+=abs(len[x]*price[y]-len[y]*price[x]);++count;}}for(int x=1;x<=n;++x){sort(goodNext[x].begin(),goodNext[x].end(),[&](int u,int v){return weight(x,u)>weight(x,v);});sort(goodPrev[x].begin(),goodPrev[x].end(),[&](int u,int v){return weight(u,x)>weight(v,x);});}count=max(1,count);
costScale=max(1e-15,c/count/budget);edgeScale=max(4*costScale,sqrt(max(0.0,ss/count-(s/count)*(s/count))));for(int i=0;i<16384;++i)noise[i]=-log((i+0.5)/16384);}void construct(bool rev,int mode){int deg[N],release[N],deadline[N],cnt[N]{};Route s;double base=qsum+80000.0*(n-1);for(int x=1;x<=n;++x){deg[x]=int((rev?succ[x]:pred[x]).size());release[x]=rev?n+1-hi[x]:lo[x];deadline[x]=rev?n+1-lo[x]:hi[x];++cnt[deadline[x]];}int last=0;for(int k=1;k<=n;++k){int t=k,slack=0;
for(;t<=n;++t){slack+=1-cnt[t];if(!slack)break;}int pick=0;double top=-INF;for(int x=1;x<=n;++x){if(deg[x]||release[x]>k||deadline[x]>t)continue;double ratio=len[x]/double(price[x]);double score=(rev?1:-1)*ratio/(5+ratio);if(mode==1)score=-deadline[x];if(mode==2)score=rev?x:-x;if(mode>=3){Edge e=rev?edge[x][last]:edge[last][x];score=score*(mode==3?0.0:edgeScale*1.8)
+e.gain/base-2e-6*e.risk;}if(score>top||(score==top&&deadline[x]<deadline[pick])){top=score;pick=x;}}if(!pick)return;s.a[rev?n+1-k:k]=last=pick;deg[pick]=-1;--cnt[deadline[pick]];for(int y:(rev?pred[pick]:succ[pick]))--deg[y];}s.measure();record(s);}void minimumCost(){int full=(1<<n)-1,need[N]{};vector<ll>dp(full+1,LLONG_MAX);vector<int>prefix(full+1);vector<unsigned char>last(full+1);for(int x=1;x<=n;++x)
for(int y:pred[x])need[x]|=1<<(y-1);dp[0]=fixedCost;for(int mask=0;mask<full;++mask){if(dp[mask]>budget)continue;int i=__builtin_popcount(mask)+1;for(int bits=full^mask;bits;bits&=bits-1){int x=__builtin_ctz(bits)+1;if(i<lo[x]||i>hi[x]||(need[x]&~mask))continue;int to=mask|(bits&-bits);ll cost=dp[mask]+price[x]*prefix[mask];if(cost<dp[to]){dp[to]=cost;prefix[to]=int(prefix[mask]+len[x]);last[to]=x;}}}if(dp[full]>budget)return;Route s;for(int i=n,mask=full;i;--i){
s.a[i]=last[mask];mask^=1<<(s.a[i]-1);}s.measure();record(s);}int pos[N];ll sumLen[N],sumPrice[N];void refresh(int l,int r){for(int i=l;i<=r;++i){int x=cur.a[i];pos[x]=i;sumLen[i]=sumLen[i-1]+len[x];sumPrice[i]=sumPrice[i-1]+price[x];}}void bandDP(Route s,int d,bool costOnly){if(elapsed()>=timeLimit)return;const int w=2*d+1,states=(1<<(2*d))*w;const int initial=(1<<d)-1;vector<int>masks;for(int m=0;m<(1<<(2*d));++m)
if(__builtin_popcount(m)==d)masks.push_back(m);vector<double>dp(states,-INF),ndp(states);vector<unsigned char>parent((n+1)*states);dp[initial*w+d]=0;cur=s;refresh(1,n);double unit=costOnly?0:double(budget)/max(1,s.quality);double riskUnit=costOnly?0:2e-6*budget;for(int i=1;i<=n;++i){if((i&15)==0&&elapsed()>=timeLimit)return;int l=i-d;int allowed=0,need[13]{};double bonus[13][13]{};ll lengths[13]{},prices[13]{};for(int t=0;t<w;++t){int j=l+t;if(j<1||j>n)continue;int x=s.a[j];
lengths[t]=len[x];prices[t]=price[x];if(i<lo[x]||i>hi[x])continue;allowed|=1<<t;for(int y:pred[x])if(pos[y]>=l)need[t]|=1<<(pos[y]-l);for(int h=0;h<w;++h){int k=l-1+h;if(k<0||k>n)continue;Edge e=edge[s.a[k]][x];bonus[t][h]=unit*e.gain-riskUnit*e.risk;}}fill(ndp.begin(),ndp.end(),-INF);for(int m:masks){int choices=allowed&~m;if(!(m&1))choices&=1;if(!choices)continue;ll prefix=sumLen[max(0,l-1)];for(int b=m;b;b&=b-1)prefix+=lengths[__builtin_ctz(b)];
for(;choices;choices&=choices-1){int t=__builtin_ctz(choices);if(need[t]&~m)continue;int to=((m|(1<<t))>>1)*w+t;double top=-INF;int from=0;for(int h=0;h<w;++h){double v=dp[m*w+h]+bonus[t][h];if(v>top)top=v,from=h;}if(top<=-INF/2)continue;ndp[to]=top-prefix*prices[t];parent[i*states+to]=(unsigned char)from;}}dp.swap(ndp);}int m=initial,h=0;for(int j=1;j<w;++j)
if(dp[m*w+j]>dp[m*w+h])h=j;if(dp[m*w+h]<=-INF/2)return;for(int i=n;i>=1;--i){int prev=parent[i*states+m*w+h];cur.a[i]=s.a[i-d+h];m=((m<<1)|1)^(1<<h);h=prev;}cur.measure();record(cur);}int moved;double softBudget;double savedPressure=1.;bool flex;bool exchangeBlocks(int l,int j,int k,int r,double temp,double penalty,bool costOnly){auto&a=cur.a;if(hi[a[j]]<r||lo[a[k]]>l)return false;int da=r-j,db=k-l,dm=(r-k)-(j-l);ll oa=sumLen[j]-sumLen[l-1],pa=sumPrice[j]-sumPrice[l-1];
ll ob=sumLen[r]-sumLen[k-1],pb=sumPrice[r]-sumPrice[k-1];ll om=sumLen[k-1]-sumLen[j],pm=sumPrice[k-1]-sumPrice[j];ll dc=ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;ll newCost=cur.cost+dc;if(penalty<0&&newCost>budget)return false;int dg=0,dr=0;auto change=[&](int x,int y,int u,int v){dg+=edge[u][v].gain-edge[x][y].gain;dr+=edge[u][v].risk-edge[x][y].risk;};change(a[l-1],a[l],a[l-1],a[k]);change(a[r],a[r+1],a[j],a[r+1]);if(k==j+1){change(a[j],a[k],a[r],a[l]);}else{
change(a[j],a[j+1],a[r],a[j+1]);change(a[k-1],a[k],a[k-1],a[l]);}double delta=-dc/softBudget;if(!costOnly){if(dg)delta+=log(double(max(1,cur.quality+dg))/max(1,cur.quality));delta-=2e-6*dr;if(penalty>0)
delta-=penalty*(max(0LL,newCost-budget)-max(0LL,cur.cost-budget))/softBudget;}if(delta<0&&delta<-temp*noise[rnd(16384)])return false;for(int i=l;i<=j;++i){int x=a[i];if(i+da>hi[x])return false;if(k>j+1||j-l<=r-k)
for(int y:succ[x])if(pos[y]>j&&pos[y]<=r)return false;}for(int i=k;i<=r;++i){int x=a[i];if(i-db<lo[x])return false;if(k>j+1||j-l>r-k)
for(int y:pred[x])if(pos[y]>=l&&pos[y]<k)return false;}if(dm!=0){for(int i=j+1;i<k;++i)
if(i+dm<lo[a[i]]||i+dm>hi[a[i]])return false;}int tmp[N];int*p=copy(a.begin()+k,a.begin()+r+1,tmp);p=copy(a.begin()+j+1,a.begin()+k,p);p=copy(a.begin()+l,a.begin()+j+1,p);copy(tmp,p,a.begin()+l);++moved;cur.cost=newCost;cur.quality+=dg;cur.risk+=dr;refresh(l,r);record(cur);return true;}void propose(double temp,double penalty,bool costOnly){const int i=1+rnd(n),x=cur.a[i];int l,r,j,k;if(!costOnly&&rnd(100)<42){bool forward=rnd(2);
const auto&list=forward?goodNext[x]:goodPrev[x];if(list.empty())return;int y=list[rnd(1+rnd(min(40,int(list.size()))))];int u=forward?i:pos[y],v=forward?pos[y]:i;if(v==u+1)return;int type=rnd(6);if(type<2&&u<n&&v>1){int a=type==0?u+1:v-1,b=type==0?v:u;l=j=min(a,b);k=r=max(a,b);}else if(u<v){int extra=type<4?0:rnd(6);if(rnd(2)){l=u+1;j=v-1;r=min(n,v+extra);}else{l=max(1,u-extra);j=u;r=v-1;}k=j+1;}else{l=v;r=u;j=type==2?l:type==3?r-1:l+rnd(r-l);k=j+1;}}else{int reach=rnd(4);
int radius=reach==0?4:reach==1?20:n;int a=max(lo[x],i-radius),b=min(hi[x],i+radius);if(b<=a)return;int y=a+rnd(b-a);if(y>=i)++y;l=min(i,y);r=max(i,y);int type=rnd(10);if(type<=2){j=l;k=r;}else if(type<=5){j=i==l?l:r-1;k=j+1;}else if(type<=7){j=l+rnd(r-l);k=j+1;}else{int cap=min(6,(r-l+1)/2);int size=1+rnd(cap);j=l+size-1;k=r+1-(type==8?size:1+rnd(cap));}}exchangeBlocks(l,j,k,r,temp,penalty,costOnly);}void anneal(Route s,double until,double heat,double penalty,bool costOnly){
cur=s;refresh(1,n);double begin=elapsed();for(double now=begin;now<until;now=elapsed()){double progress=(now-begin)/(until-begin);double temp=heat*exp(-3.7*progress);for(int it=0;it<4096;++it){propose(temp,penalty,costOnly);if(costOnly&&best.cost<=budget)return;}}}
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>
#define E int
#define F for
#define G double
#define J return
#define Q cur
#define R auto
#define S cost
#define T rnd
#define U const
#define V max
#define X min
#define Y until
#define Z size
#define Q0 continue
#define Q1 sumPrice
#define Q2 budget
#define Q3 elapsed
#define Q4 credit
#define Q5 width
#define Q6 float
#define Q7 globalSearch
#define Q8 radius
#define Q9 quality
#define Qa sumLen
#define Qb begin
#define Qc false
#define Qd left
#define Qe vector
#define Qf right
#define Qg start
#define Qh value
#define Qi struct
#define Qj count
#define Qk namespace
#define Ql best
#define Qm break
#define Qn last
#define Qo remaining
#define Qp void
#define Qq bool
#define Qr price
#define Qs penalty
#define Qt chainPath
#define Qu inline
#define Qv slots
#define Qw temperature
#define Qx edge
#define Qy cheapest
#define Qz constexpr
#define J0 temp
#define J1 clamp
#define J2 discount
#define J3 first
#define J4 priceEdges
#define J5 step
#define J6 edgeScale
#define J7 gain
#define J8 span
#define J9 slack
#define Ja while
#define Jb Mask
#define Jc chains
#define Jd priority
#define Je rank
#define Jf take
#define Jg true
#define Jh degree
#define Ji else
#define Jj live
#define Jk Route
#define Jl refresh
#define Jm reverseOrder
#define Jn score
#define Jo template
#define Jp risk
#define Jq end
#define Jr pos
#define Js prefix
#define Jt keep
#define Ju loss
#define Jv next
#define Jw owner
#define Jx chosen
#define Jy defect
#define Jz rev
#define X0 samples
#define X1 push_back
#define X2 timeLimit
#define X3 finish
#define X4 forced
#define X5 parent
#define X6 shift
#define X7 uint64_t
#define X8 pivot
#define X9 Change
#define Xa charge
#define Xb gumbel
#define Xc offset
#define Xd static
#define Xe target
#define Xf used
#define Xg weight
#define Xh pairCost
#define Xi possible
#define Xj test
#define Xk row
#define Xl choices
#define Xm high
#define Xn matched
#define Xo measure
#define Xp outsidePrice
#define Xq pool
#define Xr softBudget
#define Xs Visit
#define Xt close
#define Xu extra
#define Xv visit
#define Xw tab
#define Xx AssignmentDual
#define Xy diff
#define Xz dual
#define Z0 exchangeBlocks
#define Z1 extent
#define Z2 fill_n
#define Z3 from
#define Z4 goodNext
#define Z5 limit
#define Z6 part
#define Z7 pred
#define Z8 pressure
#define Z9 result
#define Za tree
#define Zb unitCost
#define Zc unsigned
#define Zd freeCol
#define Ze inversion
#define Zf succ
#define Zg savedPressure
#define Zh cuts
#define Zi latest
#define Zj line
#define Zk low
#define Zl states
#define Zm Slots
#define Zn avail
#define Zo descend
#define Zp dist
#define Zq distinct
#define Zr earliest
#define Zs endDate
#define Zt nextJob
#define Zu candidate
#define Zv cap
#define Zw choose
#define Zx cnt
#define Zy countdown
#define Zz jitter
#define K0 period
#define K1 record
#define K2 regret
#define K3 rem
#define K4 startDate
#define K5 check
#define K6 fee
#define K7 moves
#define K8 nth_element
#define K9 spent
#define Ka state
#define Kb fill
#define Kc keys
#define Kd blocked
#define Ke len
#define Kf old
#define Kg outside
#define Kh bound
#define Ki branch
#define Kj completion
#define Kk components
#define Kl correction
#define Km downstream
#define Kn ids
#define Ko improved
#define Kp lambda
#define Kq length
#define Kr outsideLen
#define Ks short
#define Kt stamp
#define Ku strength
#define Kv visits
#define Kw always_inline
#define Kx base
#define Ky minAssignment
#define Kz need
#define W0 room
#define W1 run
#define W2 stop
#define W3 class
#define W4 col
#define W5 deadlines
#define W6 epoch
#define W7 front
#define W8 lower
#define W9 scale
#define Wa style
#define Wb Arc
#define Wc answer
#define Wd atHome
#define We costly
#define Wf direct
#define Wg evaluateBand
#define Wh key
#define Wi numArcs
#define Wj pins
#define Wk resize
#define Wl revisit
#define Wm root
#define Wn rows
Qi Xx{std::Qe<G>u,v;};Jo<W3 Cost>
std::pair<G,std::Qe<E>>Ky(E Z,Cost S,Xx*Xz=nullptr){U G inf=std::numeric_limits<G>::infinity();U E Wm=Z;std::Qe<G>u(Z+1),v(Z+1),Zp(Z);std::Qe<E>Xk(Z+1,-1),Z3(Z);std::Qe<char>Xf(Z+1);F(E i=0;i<Z;++i){Xk[Wm]=i;E j=Wm;std::Kb(Zp.Qb(),Zp.Jq(),inf);std::Kb(Xf.Qb(),Xf.Jq(),Qc);do{E x=Xk[j],to=-1;G J5=inf;Xf[j]=Jg;
F(E y=0;y<Z;++y)if(!Xf[y]){G d=S(x,y)-u[x]-v[y];if(d<Zp[y])Zp[y]=d,Z3[y]=j;if(Zp[y]<J5)J5=Zp[y],to=y;}if (to == -1) throw std::runtime_error("no matching");F(E y=0;y<=Wm;++y){if(Xf[y])u[Xk[y]]+=J5,v[y]-=J5;Ji Zp[y]-=J5;}j=to;}Ja(Xk[j]!=-1);Ja(j!=Wm){Xk[j]=Xk[Z3[j]];j=Z3[j];}}Xk.pop_back();G Qh=-v[Wm];if(Xz){u.pop_back();v.pop_back();*Xz={std::move(u),std::move(v)};}J{Qh,std::move(Xk)};}
Qk Q7{G Ju[N][N],Xa[N][N],Xb[16384];E Wi;X7 fingerprint[N];Qp priceArcs(){Qe<E>Kn(n);iota(Kn.Qb(),Kn.Jq(),1);sort(Kn.Qb(),Kn.Jq(),[](E x,E y){J Ke[x]*Qr[y]<Ke[y]*Qr[x];});ll L[N]{},P[N]{},Wd[N]{};F(E k=1;k<=n;++k){E x=Kn[k-1];L[k]=L[k-1]+Ke[x];P[k]=P[k-1]+Qr[x];}R cut=[&](E x,E k){J Qr[x]*L[k]+Ke[x]*(P[n]-P[k]);};X7 Wh=3141592653ULL;F(E x=1;x<=n;++x){
Wd[Kn[x-1]]=cut(Kn[x-1],x);Wi+=E(Z4[x].Z());Wh+=0x9e3779b97f4a7c15ULL;X7 h=(Wh^(Wh>>30))*0xbf58476d1ce4e5b9ULL;h=(h^(h>>27))*0x94d049bb133111ebULL;fingerprint[x]=h^(h>>31);}G factor=0.25*sqrt(G(Wi)/n/(n-1))/Q2;G D=0.55*Ql.Q9+0.45*(qsum+90000.0*(n-1));F(E x=0;x<=n;++x)Kb(Ju[x],Ju[x]+n+1,INF);F(E x=1;x<=n;++x){if(lo[x]==1)Ju[0][x]=Xa[0][x]=factor*(cut(x,0)-Wd[x]);
if(hi[x]==n)Ju[x][0]=Xa[x][0]=factor*(cut(x,n)-Wd[x]);F(E y:Z4[x]){ll o=Ke[x]+Ke[y],p=Qr[x]+Qr[y];E Qd=0,Qf=n;Ja(Qd<Qf){E mid=(Qd+Qf)>>1,z=Kn[mid];if(Ke[z]*p<o*Qr[z])Qd=mid+1;Ji Qf=mid;}ll Wf=V(0LL,Ke[x]*Qr[y]-Ke[y]*Qr[x]);ll Xy=cut(x,Qd)-Wd[x]+cut(y,Qd)-Wd[y];Xa[x][y]=factor*(2*Wf+Xy);Ju[x][y]=Xa[x][y]+2e-6*Qx[x][y].Jp-Qx[x][y].J7/D;}}Xx Xz;
Ky(n+1,[&](E x,E y){J Ju[x][y];},&Xz);F(E x=0;x<=n;++x)
F(E y=0;y<=n;++y)
Ju[x][y]-=Xz.u[x]+Xz.v[y];R Xg=[&](E x,E y){J Ju[x][y]+0.30*(2e-6*Qx[x][y].Jp-Qx[x][y].J7/D);};F(E x=1;x<=n;++x){sort(Z4[x].Qb(),Z4[x].Jq(),[&](E u,E v){J Xg(x,u)<Xg(x,v);});sort(goodPrev[x].Qb(),goodPrev[x].Jq(),[&](E u,E v){J Xg(u,x)<Xg(v,x);});}F(E i=0;i<16384;++i)Xb[i]=-log(noise[i]);}Qp relocate(G J0,G Qs){R&a=Q.a;E l=1+T(n),Z=1;
E kind=T(10);if(kind<4)Z+=T(kind<2?4:13);if(kind==4&&l>1){U R&v=Z4[a[l-1]];if(!v.empty()){E y=Jr[v[T(X(12,E(v.Z())))]];if(y>l&&y-l<=45)Z=y-l;}}if(kind>=7){F(E i=0;i<3;++i){E y=1+T(n);if(Ju[a[y-1]][a[y]]+Ju[a[y]][a[y+1]]
>Ju[a[l-1]][a[l]]+Ju[a[l]][a[l+1]])l=y;}}E r=X(n,l+Z-1);Z=r-l+1;E Qd=1-l,Qf=n-r;F(E k=l;k<=r;++k){Qd=V(Qd,lo[a[k]]-k);Qf=X(Qf,hi[a[k]]-k);}if(!Qd&&!Qf)J;ll o=Qa[r]-Qa[l-1],p=Q1[r]-Q1[l-1];G invQ=1.0/V(1,Q.Q9);R w=[&](E u,E v){J Qx[u][v].J7*invQ-Qx[u][v].Jp*2e-6;};G common=w(a[l-1],a[r+1])-w(a[l-1],a[l])-w(a[r],a[r+1]);G top=J0*Xb[T(16384)];E gap=l-1;
R Xj=[&](E i,ll dc){if(Qs<0&&Q.S+dc>Q2)J;E x=a[i],y=a[i+1];G z=common+w(x,a[l])+w(a[r],y)-w(x,y)-dc/Xr;if(Qs>0)
z-=Qs*(V(0LL,Q.S+dc-Q2)-V(0LL,Q.S-Q2))/Xr;z+=J0*Xb[T(16384)];if(z>top)top=z,gap=i;};F(E i=r+1;i<=r+Qf;++i){if(i-Z<lo[a[i]])Qm;Qq Kd=Qc;F(E x:Z7[a[i]])if(l<=Jr[x]&&Jr[x]<=r){Kd=Jg;Qm;}if(Kd)Qm;Xj(i,(Qa[i]-Qa[r])*p-(Q1[i]-Q1[r])*o);}F(E i=l-1;i>=l+Qd;--i){if(i+Z>hi[a[i]])Qm;Qq Kd=Qc;
F(E x:Zf[a[i]])if(l<=Jr[x]&&Jr[x]<=r){Kd=Jg;Qm;}if(Kd)Qm;Xj(i-1,(Q1[l-1]-Q1[i-1])*o-(Qa[l-1]-Qa[i-1])*p);}if(gap<l-1)Z0(gap+1,l-1,l,r,INF,Qs,Qc);if(gap>r)Z0(l,r,r+1,gap,INF,Qs,Qc);}}Qk X8{Qp sample(E j,E Q8,G J0,G Qs){U R&a=Q.a;E u=a[j],v=a[j+1];if(hi[u]==j||lo[v]==j+1)J;G q=1.0/V(1,Q.Q9);U G rate=1.0/Xr;
R w=[&](E x,E y){U R&e=Qx[x][y];J e.J7*q-e.Jp*2e-6;};G top=w(u,v)+J0*Q7::Xb[T(16384)];E Qd=0,Qf=0;E Qn=X(n,j+Q8);G bonus[N];U ll free=Q2-Q.S;F(E l=j,W2=V(1,j-Q8+1);l>=W2;--l){E x=a[l];Qn=X(Qn,j+hi[x]-l);F(E y:Zf[x])if(Jr[y]>j)Qn=X(Qn,Jr[y]-1);if(Qn==j||l<lo[v])Qm;ll o=Qa[j]-Qa[l-1],p=Q1[j]-Q1[l-1];
G X6=w(a[l-1],v)-w(a[l-1],x);F(E r=j+1;r<=Qn;++r){E y=a[r];if(r-(j-l+1)<lo[y]){Qn=r-1;Qm;}if(l==j)bonus[r]=w(u,a[r+1])-w(y,a[r+1]);ll dc=(Qa[r]-Qa[j])*p-(Q1[r]-Q1[j])*o;if(dc>free&&Qs<0)Q0;G z=X6+bonus[r]+w(y,x)-dc*rate;if(Qs>0&&(free<0||dc>free))
z-=Qs*rate*(V(0LL,dc-free)-V(0LL,-free));z+=J0*Q7::Xb[T(16384)];if(z>top)top=z,Qd=l,Qf=r;}}if(Qd)Z0(Qd,j,j+1,Qf,INF,Qs,Qc);}Qp W1(G Y,E phase,G Qg,G Jq){Jl(1,n);Xd G Xc;Xd E X0;if(!phase){moved=X0=0;Xc=0;}E freq=3+X(11,Q7::Wi/(n*30));G Qb=Q3();F(G t=Qb;t<Y;t=Q3()){
G progress=(t-Qb)/(Y-Qb);G Qs=(progress>0.86||phase==2)?-1:8+12*phase;G t0=(t-Qg)/(Jq-Qg);if(X0>=12288){G Xe=0.055*exp(-4.4*t0);G measured=(moved+1.0)/X0;G J5=J1(0.14*log(Xe/measured),-0.11,0.11);Xc=J1(Xc*0.965+J5,-0.60,0.69);X0=moved=0;}Xd U Qq active=Ql.S>0.984*Q2||Qy.S>0.96*Q2;if(active){Xd E tick;
Xd G Z8=J1(0.08*Q2/V(1LL,Q2-Qy.S),1.,128.);if(t0<0.84){if((tick++&3)==0){G distance=(Q.S-Q2)/G(V(1LL,Q2-Qy.S));Z8=J1(Z8*exp(J1(0.42*distance,-0.12,0.12)),1.,512.);Zg=Z8;Xr=Q2/Z8;}Qs=0.35;}Ji{Xr=G(Q2);Qs=-1;if(Q.S>Q2){Q=Ql;Jl(1,n);}}}if(!active&&Qs<0&&Q.S>Q2){Q=Ql;Jl(1,n);}
X0+=256;G J0=J6*0.52*exp(Xc-1.65*t0-3.8*V(0.0,t0-0.89));F(E i=0;i<256;++i){if(!T(freq)){E j=1+T(n-1);E v=T(12);E r=v==0?64:v<5?26:11;sample(j,r,J0,Qs);}Ji if(!T(12))Q7::relocate(J0,Qs);Ji propose(J0,Qs,Qc);}}}}Qk slice{Qi Node{Ks x,l,r,via;ll K6;G val;};Node Zj[N][2*N];E Qn[N];Qp join(U Jk&A,U Jk&B){if(A.a==B.a)J;E pos0[N];F(E i=1;i<=n;++i){
E x=A.a[i];pos0[x]=i;Zj[i][Qn[i]=0]={Ks(x),0,0,0,0,0};}F(E i=1;i<=n;++i){E t=B.a[i];F(E j=pos0[t]-1;j>=i;--j){R a=Zj[j][Qn[j]],b=Zj[j+1][Qn[j+1]];E u=a.x;++a.r;++b.l;a.K6+=Ke[t]*Qr[u]-Ke[u]*Qr[t];a.x=t;b.x=u;pos0[u]=j+1;Zj[j][++Qn[j]]=a;Zj[j+1][++Qn[j+1]]=b;}}G W9=1./V(1,A.Q9),rate=1./Q2;F(E i=1;i<=n;++i){E l=0;F(E j=0;j<=Qn[i];++j){R&b=Zj[i][j];b.val=-INF;if(lo[b.x]>i||hi[b.x]<i)Q0;
Ja(l<=Qn[i-1]&&Zj[i-1][l].r<b.l)++l;F(E k=l;k<=Qn[i-1]&&Zj[i-1][k].r==b.l;++k){R&a=Zj[i-1][k];Edge e=Qx[a.x][b.x];G z=a.val+W9*e.J7-2.e-6*e.Jp;if(z>b.val)b.val=z,b.via=k;}b.val-=b.K6*rate;}}E j=0;F(E k=1;k<=Qn[n];++k)if(Zj[n][k].val>Zj[n][j].val)j=k;Jk s;F(E i=n;i;--i){R&p=Zj[i][j];s.a[i]=p.x;j=p.via;}s.Xo();K1(s);}}Qk Jy{Qi Wb{Q6 Qh,Q4;};Wb Xw[N][N];G Zb;
Q6 rolls[16384];Qp J4(E Q9){Zc u0=233;F(E i=0;i<16384;++i){u0=u0*1664525+1013904223;rolls[i]=Q6(Q7::Xb[u0>>18]);}Zb=1.0/(Q2*J6);G u=1.0/(V(1,Q9)*J6),v=2e-6/J6;Q6 Xk[N],W4[N];Kb(Xk,Xk+n+1,-1e30f);Kb(W4,W4+n+1,-1e30f);F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Q7::Ju[x][y]>1e20){Xw[x][y]={-1e12f,1e12f};Q0;}
Q6 z=Q6(Qx[x][y].J7*u-Qx[x][y].Jp*v);Xw[x][y].Qh=z;Xk[x]=V(Xk[x],z);W4[y]=V(W4[y],z);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Q7::Ju[x][y]>1e20)Q0;Q6 K2=(Xk[x]+W4[y])*0.5f-Xw[x][y].Qh;Q6 Xz=Q6(Q7::Ju[x][y]/J6);Xw[x][y].Q4=V(0.0f,0.75f*K2+0.25f*X(Xz,K2+0.7f));}}E hintOutside[2][N];Jo<Qq Jz,W3 Xs>
Qu Qp Kg(E h,E Q8,Xs&Xv){Qz E J5=Jz?-1:1;U R&a=Q.a;U E space=Jz?h:n-h;E thin=abs(Q8);E Z1=Q8<0?space:Q8;E Xm=X(space-1,Z1),W0=Z1,seen=1;E Zv[N];R&hint=hintOutside[Jz];F(E d=1;d<=Xm;++d){E j=h+J5*d,t=j+E(Jz),x=a[t];W0=X(W0,Jz?t-lo[x]:hi[x]-t);if(!W0)Qm;if(d>=seen){E y=a[t+J5];if(Jz?hi[y]<h:lo[y]>h+1)Q0;E z=hint[y];
if(z&&(Jz?Jr[z]<=h:Jr[z]>h))Q0;F(E k:(Jz?Zf[y]:Z7[y]))
if(Jz?Jr[k]<=h:Jr[k]>h){hint[y]=k;goto reject;}}Ji if(Zv[d+1]<d)Q0;{R Xk=Xv.Zj(Jz?j:h,Jz?h:j,Qc);Xk(j+J5);E Qn=X(W0,space-d);if(d>thin)Qn=X(Qn,thin);F(E k=2;k<=Qn;++k){E i=d+k,f=j+J5*k;if(i>seen){E s=f+E(Jz),y=a[s];E Z5=Jz?hi[y]-s:s-lo[y];F(E w:(Jz?Zf[y]:Z7[y])){E b=Jz?h-Jr[w]:Jr[w]-h-1;if(b>=0)Z5=X(Z5,b);}Zv[i]=Z5;seen=i;}if(Zv[i]<d)Qm;Xk(f);}}reject:;}}Jo<W3 Xs>
Qu Qp neighbors(E h,E Q8,Xs&Xv){Kg<Qc>(h,Q8,Xv);Kg<Jg>(h,Q8,Xv);U R&a=Q.a;E thin=abs(Q8);if(Q8<0)Q8=n;E Jq=X(n,h+Q8);F(E p=h-1;p>=V(0,h-Q8)&&Jq>h;--p){if(h-p>thin)Jq=X(Jq,h+thin);E x=a[p+1];Jq=X(Jq,h+hi[x]-p-1);F(E y:Zf[x])if(Jr[y]>h)Jq=X(Jq,Jr[y]-1);R Xk=Xv.Zj(p,h,Qc);F(E r=h+1;r<=Jq;++r){if(r-(h-p)<lo[a[r]]){Jq=r-1;Qm;}Xk(r);}}}
Qk lens{E Wa;Qu Qq legal(E p,E q,E r){U R&a=Q.a;if(unrestricted){if(q-p<=r-q){F(E i=q;i>p;--i)
F(E y:Zf[a[i]])if(Jr[y]>q&&Jr[y]<=r)J Qc;}Ji{F(E i=q+1;i<=r;++i)
F(E y:Z7[a[i]])if(Jr[y]>p&&Jr[y]<=q)J Qc;}J Jg;}if(hi[a[q]]<r||lo[a[q+1]]>p+1)J Qc;F(E i=q;i>p;--i){E x=a[i];if(i+r-q>hi[x])J Qc;if(q-p<=r-q)F(E y:Zf[x])if(Jr[y]>q&&Jr[y]<=r)J Qc;}F(E i=q+1;i<=r;++i){E x=a[i];if(i-q+p<lo[x])J Qc;if(q-p>r-q)F(E y:Z7[x])if(Jr[y]>p&&Jr[y]<=q)J Qc;}J Jg;}Jo<W3 Xs>
Qu Qp complete(E u,E v,E b,Xs&Jf){if(u<v){F(E i=v+1;i<=X(n,v+b);++i)Jf(i);F(E i=u-1;i>=V(0,u-b);--i)Jf(i);}Ji if(u>v){E W2=X(u-1,v+b);F(E i=v+1;i<=W2;++i)Jf(i);F(E i=V(W2+1,u-b);i<u;++i)Jf(i);}}}Qi Move{G Je=-INF;E p=0,q=0,r=0,h=0,gap=0;G plain=0;Qq apply()U{if(gap)J Z0(p+1,q,q+gap+1,r,INF,flex?0:-1,Qc);R&a=Q.a;R swapHead=[&](E i,E j){
R u=Qx[a[i]][a[i+1]],v=Qx[a[i]][a[j+1]];Q.Jp+=v.Jp-u.Jp;Q.Q9+=v.J7-u.J7;};Q.S+=(Qa[r]-Qa[q])*(Q1[q]-Q1[p])
-(Qa[q]-Qa[p])*(Q1[r]-Q1[q]);swapHead(p,q);swapHead(q,r);swapHead(r,p);E J0[N];E*b=copy(a.Qb()+q+1,a.Qb()+r+1,J0);copy(a.Qb()+p+1,a.Qb()+q+1,b);ll u=Qa[p],v=Q1[p];F(E i=p+1;i<=r;++i){E x=J0[i-p-1];a[i]=x;Jr[x]=i;Qa[i]=u+=Ke[x];Q1[i]=v+=Qr[x];}
#ifdef VERIFY_13
Jk K5=Q;K5.Xo();if(K5.Q9!=Q.Q9||K5.Jp!=Q.Jp||K5.S!=Q.S||(!flex&&Q.S>Q2))abort();F(E i=1;i<=n;++i){E x=a[i];if(Jr[x]!=i||lo[x]>i||hi[x]<i)abort();F(E w:Z7[x])if(Jr[w]>=i)abort();}
#endif
K1(Q);J Jg;}};Qi Selector{G J2,Qw,Js;Move Jv,Xt;Move Ki[4]{};Zc cursor=Zc(T(16384));Qu Qp Jt(Move e){E i=3;Ja(i>0&&e.Je>Ki[i-1].Je){Ki[i]=Ki[i-1];--i;}Ki[i]=e;Jv.Je=V(Jv.Je,Ki[3].Je);}__attribute__((Kw))Qu Qp submit(E p,E q,E r,G J7,G Jd,E h,Qq filter){if(filter&&!lens::legal(p,q,r))J;
if(J7>Xt.Je)Xt={J7,p,q,r,0};if(Jd>Jv.Je)Jt({Jd,p,q,r,h,0,J7});}__attribute__((noinline))
Qp finalist(E u,E v,E t,G J7,G Jd,Qq Xj){E p,q,r;if(u>v)p=v,q=t,r=u;Ji if(t<u)p=t,q=u,r=v;Ji p=u,q=v,r=t;U R&a=Q.a;Q6 A=Xw[a[p]][a[q+1]].Q4,B=Xw[a[r]][a[p+1]].Q4,C=Xw[a[q]][a[r+1]].Q4;Q6 Xm=V({A,B,C});if(X({A,B,C})<0){if(J7<=V(Xt.Je,1e-6)||Xm<0)J;Jd=-INF;}E h=Xm==A?p:Xm==B?p+r-q:r;submit(p,q,r,J7,Jd,h,Xj);}Qi Sweep{Selector&sel;E u,v,i,y;ll dL,dP,constant;
G Kx;Q6 Q4;Qq Xj;__attribute__((Kw))Qu Qp operator()(E t)U{U R&a=Q.a;ll dc=dP*Qa[t]-dL*Q1[t]+constant;if(!flex&&dc>Q2-Q.S)J;E x=a[t],j=a[t+1];Wb b=Xw[y][j],c=Xw[x][i];G J7=Kx-dc*Zb+b.Qh+(c.Qh-Xw[x][j].Qh);G Jd=J7+sel.J2*V(Q4,V(b.Q4,c.Q4))
+sel.Qw*rolls[(sel.cursor++)&16383];if(__builtin_expect((J7>sel.Xt.Je)|(Jd>sel.Jv.Je),Qc))
sel.finalist(u,v,t,J7,Jd,Xj);}};__attribute__((Kw))Qu Sweep Zj(E u,E v,Qq Xj){U R&a=Q.a;E x=a[u],i=a[u+1],y=a[v],j=a[v+1];ll dL=Qa[v]-Qa[u],dP=Q1[v]-Q1[u];Wb e=Xw[x][j];J{*this,u,v,i,y,dL,dP,dL*Q1[u]-dP*Qa[u],Js+(e.Qh-Xw[x][i].Qh)-Xw[y][j].Qh,e.Q4,Xj};}Qu Qp operator()(E p,E q,E r,E s){U R&a=Q.a;
ll la=Qa[q]-Qa[p],lb=Qa[s]-Qa[r],lm=Qa[r]-Qa[q];ll pa=Q1[q]-Q1[p],pb=Q1[s]-Q1[r],pm=Q1[r]-Q1[q];ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;if(!flex&&dc>Q2-Q.S)J;E x=a[p],y=a[q],z=a[r],w=a[s];E i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];Wb b=Xw[x][k],c=Xw[w][j],d=Xw[z][i],e=Xw[y][m];G J7=Js-dc*Zb+(b.Qh-Xw[x][i].Qh)
+(c.Qh-Xw[w][m].Qh)+(d.Qh-Xw[z][k].Qh)
+(e.Qh-Xw[y][j].Qh);Qq taboo=X({b.Q4,c.Q4,d.Q4,e.Q4})<0;if(J7>Xt.Je&&(!taboo||(J7>1e-6&&
V({b.Q4,c.Q4,d.Q4,e.Q4})>=0)))
Xt={J7,p,q,s,0,r-q};if(taboo)J;Q6 Q4=V({b.Q4,c.Q4,d.Q4,e.Q4});G Jd=J7+J2*Q4+Qw*Q7::Xb[T(16384)];if(Jd>Jv.Je){E h=Q4==b.Q4?p:Q4==c.Q4?p+s-r:Q4==d.Q4?p+s-q:s;Jt({Jd,p,q,s,h,r-q,J7});}}};Jo<W3 Xs>
Qu Qp bridges(E h,E Q8,E Q5,Xs&Xv){U R&a=Q.a;F(E d=1;d<=Q5;++d)F(E u:{h,h-d}){if(u<0||u+d>n)Q0;E Qd=V(0,u-Q8),Qf=X(n-d,u+Q8);F(E i=u+1;i<=u+d;++i){E x=a[i];Qd=V(Qd,u+lo[x]-i);Qf=X(Qf,u+hi[x]-i);F(E y:Z7[x])if(Jr[y]<=u)Qd=V(Qd,Jr[y]);F(E y:Zf[x])if(Jr[y]>u+d)Qf=X(Qf,Jr[y]-d-1);}F(E v=Qd;v<=u-d-1;++v){Qq ok=Jg;F(E i=v+1;i<=v+d&&ok;++i){
E x=a[i];if(hi[x]<i+u-v)ok=Qc;Ji F(E y:Zf[x])if(Jr[y]>v+d&&Jr[y]<=u){ok=Qc;Qm;}}if(ok)Xv(v,v+d,u,u+d);}F(E v=u+d+1;v<=Qf;++v){Qq ok=Jg;F(E i=v+1;i<=v+d&&ok;++i){E x=a[i];if(lo[x]>i+u-v)ok=Qc;Ji F(E y:Z7[x])if(Jr[y]>u+d&&Jr[y]<=v){ok=Qc;Qm;}}if(ok)Xv(u,u+d,v,v+d);}}}Jo<W3 Xs>
Qu Qp others(E h,E Q8,E Q5,Xs&Xv){if(Q8<0)Q8=n;if(Q5>0)bridges(h,Q8,Q5,Xv);}Qi Removed{Wb*Qx;Q6 Q4;};Qi Schedule{G pivotShare;E bridgeWidth;};Jo<Qq Jz>
Qu E selectPorts(E X8,E Jh,E*list){U R&a=Q.a;E x=Jz?a[X8+1]:a[X8],z=Jz?a[X8]:a[X8+1];U R&cand=Jz?goodPrev[x]:Z4[x];Q6 S[16];E k=0;E c=0;E half=0;Qz E nlook=18;F(E y:cand){if(y==z)Q0;if(++c>nlook)Qm;E q=Jr[y]-E(!Jz),Kf=Jz?a[q+1]:a[q];R link=Jz?Xw[y][x]:Xw[x][y];R current=Jz?Xw[y][Kf]:Xw[Kf][y];if(link.Q4<0)Q0;E X6=abs(X8-q);
Q6 Wh=current.Q4-link.Q4;Wh-=.0024f*X6;Wh+=.13f*Q6(Q7::Xb[T(16384)]);if(k==Jh&&Wh<=S[k-1])Q0;E j=X(k,Jh-1);Ja(j>half&&S[j-1]<Wh){S[j]=S[j-1];list[j]=list[j-1];--j;}list[j]=y;S[j]=Wh;k=X(Jh,k+1);}J k;}Jo<W3 Xs>
Qp chase(E u,E v,E Q5,E quota,Xs&Jf){R Xk=Jf.Zj(u,v,Jg);lens::complete(u,v,Q5,Xk);if(!quota)J;R&a=Q.a;R tryCut=[&](E t){if(u<v){if(t>v+Q5)Xk(t);Ji if(t<u-Q5)Xk(t);}Ji if(v+Q5<t&&t<u-Q5)Xk(t);};E Xf=0;F(E z:Z4[a[v]]){if(Xf++==quota)Qm;tryCut(Jr[z]-1);}Xf=0;F(E z:goodPrev[a[u+1]]){if(Xf++==quota)Qm;tryCut(Jr[z]);}}Jo<W3 Xs>
Qp fillPorts(E h,Xs&Jf,E Jh,E Q5,E quota){E t[16];E k=selectPorts<Qc>(h,Jh,t);F(E j=0;j<k;++j)chase(h,Jr[t[j]]-1,Q5,quota,Jf);k=selectPorts<Jg>(h,Jh,t);F(E j=0;j<k;++j)chase(Jr[t[j]],h,Q5,quota,Jf);}Qz E maxNodes=36;Qi Node{Jk s;E X5,depth,h;Move edit;};Qi Pending{Move m;E Z3;};Xd Node Za[maxNodes];Jo<Qq tilted=Qc>
E Zo(E h,E Z5,E Q8,G J2,G Zz,G J0,E Q5,E X6=0){E Wa=lens::Wa;Pending Jj[4*maxNodes];E Qj=0,l=n+1,r=0;G initial=Q.Qh(),cutoff=-J0*noise[T(16384)];Za[0].s=Q;Za[0].depth=0;Za[0].h=h;E tail=0;Move X3;F(E at=0;at<Z5;++at){U Node&node=Za[at];G Js=tilted?node.edit.plain:(Q.Qh()-initial)/J6;Removed history[4*maxNodes];E Z=0;
F(E p=at;p;p=Za[p].X5){U Move&e=Za[p].edit;U R&a=Za[Za[p].X5].s.a;R ban=[&](E j){Wb&x=Xw[a[j]][a[j+1]];history[Z++]={&x,x.Q4};x.Q4=-1;};ban(e.p);ban(e.q);ban(e.r);if(e.gap)ban(e.q+e.gap);}Selector Jf{J2,Zz,Js,{},{}};Jf.Xt.Je=V(cutoff,X3.Je);Jf.Jv.Je=Jf.Xt.Je-.3500000001;E Z1=Q8;if(at&&X6&&!T(2))Z1=Q8<0?(T(2)?22:11):-1-T(5);if(Wa==1){
neighbors(node.h,4,Jf);fillPorts(node.h,Jf,5,4,4);}Ji{if(!Q5&&Z1>0&&at%4)Z1=X(4,Z1);neighbors(node.h,Z1,Jf);if(Q5)others(node.h,Z1,Q5,Jf);}Ja(Z){R x=history[--Z];x.Qx->Q4=x.Q4;}if(Jf.Xt.Je>X3.Je){X3=Jf.Xt;tail=at;}if(X3.Je>1e-6||at+1==Z5)Qm;F(U Move&e:Jf.Ki){if(e.Je<V(cutoff,X3.Je)-0.35)Qm;Jj[Qj++]={e,at};}if(!Qj)Qm;E f=0;
F(E j=1;j<Qj;++j)if(Jj[j].m.Je>Jj[f].m.Je)f=j;R[m,Z3]=Jj[f];Jj[f]=Jj[--Qj];if(m.Je<V(cutoff,X3.Je)-0.35)Qm;if(Z3!=at){Q=Za[Z3].s;Jl(l,r);}if(!m.apply())Qm;l=X(l,m.p+1);r=V(r,m.r);Za[at+1]={Q,Z3,Za[Z3].depth+1,m.h,m};}if(X3.Je>cutoff){Q=Za[tail].s;Jl(l,r);if(X3.apply()){J Za[tail].depth+1;}}Q=Za[0].s;Jl(l,r);J 0;}Qp campaign(G Y,E Q5){
if(Q3()>=Y)J;Q=Ql;Jl(1,n);J4(Q.Q9);G Qb=Q3();F(G t=Qb;t<Y;t=Q3()){G progress=(t-Qb)/(Y-Qb);G J0=.43*exp(log(.052/.43)*progress);F(E bat=0;bat<8;++bat){E h=T(n+1);E tournament=T(6);R S=[](E j){J Xw[Q.a[j]][Q.a[j+1]].Q4;};F(E i=0;i<tournament;++i){E p=T(n+1);if(S(p)>S(h))h=p;}E v=T(12);E Q8=v==0?51:v<5?22:11;
if(!Q5&&v<4)Q8=-1-T(5);G J2=.70+.03*T(11);G Zz=.026+.019*T(6)+J0*.35;Zo(h,12,Q8,J2,.55*Zz,J0,Q5);}}}Qi Lease{Wb*at;Wb saved;G rent;Qp set(G Ku)U{at->Qh=saved.Qh-rent*Ku;at->Q4=saved.Q4+rent*Ku;}};E Zw(E l,E r){R Jn=[](E j){J Xw[Q.a[j]][Q.a[j+1]].Q4;};E h=l+T(r-l+1);F(E k=T(7);k;--k){E p=l+T(r-l+1);
if(Jn(p)>Jn(h))h=p;}J h;}Qp tide(G Y,E Q5){if(Q3()>=Y)J;Q=Ql;Jl(1,n);J4(Q.Q9);Za[0].edit={};E age[N]{},Jw[N];iota(Jw,Jw+n+1,0);G Qb=Q3();Lease Kf[N];Ja(Q3()<Y){F(E j=0;j<=n;++j){E x=Q.a[j],y=Q.a[j+1];if(Jw[x]!=y)Jw[x]=y,age[x]=0;++age[x];Wb&e=Xw[x][y];G f=(.30+.23*T(7))*J1(.70+.60*e.Q4,.6,1.9)*X(1.,.50+.25*age[x]);Kf[j]={&e,e,.18*f};}
Jk anchor=Q;E K0=2*n;F(E i=0;i<K0;i+=8){G now=Q3();if(now>=Y)Qm;G t=(now-Qb)/(Y-Qb);G J0=.45*exp(log(.042/.45)*t);G Ku=V(0.,1-1.6*i/K0)*(1.2-t);if(flex){G drift=G(Q.S-Q2)/V(1LL,Q2-Qy.S);Zg=J1(Zg*exp(J1(.145*drift,-.045,.045)),1.,1024.);Zb=Zg/(Q2*J6);}F(E j=0;j<=n;++j)Kf[j].set(Ku);F(E k=0;k<8;++k){
E h=Zw(0,n),v=T(12);E Q8=v==0?51:v<5?22:11;if(!Q5&&v<4)Q8=-1-T(5);G J2=.70+.03*T(11);G Zz=.026+.019*T(6)+J0*.35;Zo<Jg>(h,E(5+15*t),Q8,J2,.55*Zz,J0,Q5);}}if(!flex)slice::join(anchor,Q);F(E j=0;j<=n;++j)Kf[j].set(0);}}Qp rescale(E Wa){Xd Q6 a[N][N];G Xk[N],W4[N],mx[N];Z2(Xk,n+1,1.);Z2(W4,n+1,1.);G J0=.125;G inv=1./J0;G S=1.;
G local=Wa?.0016:.0065;F(E i=0;i<=n;++i){E x=Q.a[i];G z=-INF;F(E j=0;j<=n;++j){E y=Q.a[j+1];G w=Xw[x][y].Qh-local*abs(i-j);if(S&&i!=j&&x&&y){ll dl=Qa[j]-Qa[i],dp=Q1[j]-Q1[i];G b=Zb*X(dl*Qr[x]-dp*Ke[x],dp*Ke[y]-dl*Qr[y]);w-=S*J1(b,-.12,1.2);}z=V(z,w);a[x][y]=w;}mx[x]=z;F(E y=0;y<=n;++y){G v=(a[x][y]-z)*inv;a[x][y]=v<-22.?0:Q6(exp(v));}}F(E it=0;it<10;++it){
G Jv[N]{};F(E x=0;x<=n;++x){G sum=0.;F(E y=0;y<=n;++y)sum+=a[x][y]*W4[y];Xk[x]=1./V(1.e-28,sum);F(E y=0;y<=n;++y)Jv[y]+=a[x][y]*Xk[x];}F(E y=0;y<=n;++y)W4[y]=1./V(1.e-28,Jv[y]);}F(E x=0;x<=n;++x){Xk[x]=mx[x]-J0*log(Xk[x]);W4[x]=-J0*log(W4[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Wb&e=Xw[x][y];e.Q4=V(0.,Xk[x]+W4[y]-e.Qh);}}Qk market{Qi EdgeBid{E x,y;Q6 w;};Qz E Q8=54;
Qz Q6 J0=.11f;Xd EdgeBid bids[N*(2*Q8+1)];Qp quote(){J4(Q.Q9);U R&a=Q.a;E Zr[N]{},Zi[N]{};F(E x=1;x<=n;++x){Zr[x]=lo[x];Zi[x]=hi[x];F(E y:Z7[x])Zr[x]=V(Zr[x],Jr[y]+1);F(E y:Zf[x])Zi[x]=X(Zi[x],Jr[y]-1);}R X6=[&](E x,E i,E k){J Qr[x]*(Qa[k]-Qa[i])-Ke[x]*(Q1[k]-Q1[i]);};Q6 u[N],v[N],w[N];E Qj=0;Z2(u,n+1,-1.e30f);
Z2(v,n+1,-1.e30f);F(E i=0;i<=n;++i)F(E j=V(0,i-Q8);j<=X(i+Q8,n);++j){E x=a[i],y=a[j+1];if(Q7::Ju[x][y]>1.e20)Q0;Q6 Xa=0;if(x&&y&&i!=j){E Qd=X(i,j),Qf=V(i,j);E p=J1(i>j?Zr[x]:Zr[y]-1,Qd,Qf);E q=J1(i>j?Zi[y]-1:Zi[x],Qd,Qf);R meet=[&](E k){J X6(x,i,k)+X6(y,j,k);};ll Zk=X({meet(p),meet(q),meet((p+q)/2)});Xa=J1(Q6(Zk*Zb),-.8f,1.8f);
if(p>q)Xa+=.50f;}Q6 z=Xw[x][y].Qh-.60f*Xa;u[x]=V(u[x],z);v[y]=V(v[y],z);bids[Qj++]={x,y,z};}F(E x=0;x<=n;++x)u[x]*=.5f,v[x]*=.5f;E top=0;F(E i=0;i<Qj;++i){R[x,y,z]=bids[i];Q6 d=(z-u[x]-v[y])/J0;if(d>=-9)bids[top++]={x,y,expf(X(d,0.f))};}Q6 Xk[N],W4[N];Z2(W4,n+1,1.f);F(E it=0;it<5;++it){Z2(w,n+1,.0001f);F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[x]+=z*W4[y];}F(E x=0;x<=n;++x)Xk[x]=1.f/w[x];
Z2(w,n+1,.0001f);F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[y]+=z*Xk[x];}F(E y=0;y<=n;++y)W4[y]=1.f/w[y];}F(E x=0;x<=n;++x){u[x]-=J0*logf(Xk[x]);v[x]-=J0*logf(W4[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Wb&e=Xw[x][y];if(Q7::Ju[x][y]>1.e20)Q0;Q6 market=V(.0f,u[x]+v[y]-e.Qh-J0*.70f);e.Q4+=J1(.7f*(market-e.Q4),-.6f,.6f);}}}Qk stream{Qz E K0=4;Qi Mark{Wb Kx;E Qj;G rent;
Qp change(Wb&Qx,G amount,E delta){if(!Qj)Kx=Qx;Qj+=delta;if(Qj){rent+=amount;Qx={Kx.Qh-Q6(rent),Kx.Q4+Q6(rent)};}Ji{rent=0;Qx=Kx;}}};Mark mark[N][N];Qi Slot{E other[N];G Xg[N];Qp erase(){F(E x=0;x<=n;++x){E y=other[x];mark[x][y].change(Xw[x][y],-Xg[x],-1);}}Qp capture(G rate){F(E i=0;i<=n;++i){E x=Q.a[i],y=Q.a[i+1];Mark&memo=mark[x][y];Wb&e=Xw[x][y];
U Wb&original=memo.Qj?memo.Kx:e;other[x]=y;Xg[x]=rate*J1(.58+.85*original.Q4,.6,1.9);memo.change(e,Xg[x],1);}}};Qi History{Slot path[K0];E at=0,Z=0;Qp push(G t){if(Z==K0)path[at].erase();Ji++Z;path[at].capture(.12*(1-t)/K0);if(++at==K0)at=0;}Qp clear(){F(E i=0;i<Z;++i)path[i].erase();Z=at=0;}};}Qp streamSearch(G Y,E Q5){if(Q3()>=Y)J;Q=Ql;Jl(1,n);
J4(Q.Q9);Za[0].edit={};Xd stream::History memory;E Zy=0;G Jv=Q3();G Qb=Q3();F(G now=Qb;now<Y;now=Q3()){G t=(now-Qb)/(Y-Qb);if(now>=Jv){memory.clear();market::quote();Jv+=V(.052,(Y-Qb)/14);Zy=0;}if(Zy<=0){memory.push(t);Zy+=V(12,n/7);}Zy-=8;G J0=.45*exp(log(.042/.45)*t);F(E k=0;k<8;++k){E h=Zw(0,n),v=T(12);
E Q8=!Q5&&v<4?-1-T(5):11;G J2=.70+.03*T(11);G Zz=.026+.019*T(6)+J0*.35;Zo<Jg>(h,E(5+15*t),Q8,J2,.55*Zz,J0,Q5);}}memory.clear();}Qp orbit(G Y,E Q5){if(Q3()>=Y)J;J4(Ql.Q9);Za[0].edit={};E Kf[N],changed[N];E counter=0;Wb backup[N];Ja(Q3()<Y){Q=Ql;Jl(1,n);Jk anchor=Q;if(counter++%15==0)rescale(lens::Wa);E Xe=36;
E X8=Zw(0,n),num=0;F(E i=0;i<=n;++i){E x=Q.a[i];Kf[x]=Q.a[i+1];backup[x]=Xw[x][Kf[x]];}E duration=X(1152,Xe*15);R findRoot=[&](G time){if(!num)J X8;if(T(6)==0&&time<.48)J Zw(0,n);E h=changed[T(num)];if(!T(3))J h;E d=2+T(time>.6?8:18);J Zw(V(0,h-d),X(n,h+d));};G integral=.05;F(E i=0;i<duration;i+=6){if(Q3()>=Y)Qm;G t=G(i)/duration;G zone=0.59;
G error=(Xe-num)/G(Xe);integral=J1(integral+.045*error,-.17,.42);G force=t<zone?J1(integral+.18*error,-.19,.60):0.;F(E x=0;x<=n;++x)
Xw[x][Kf[x]]={Q6(backup[x].Qh-force),V(0.f,Q6(backup[x].Q4+force))};G J0=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));F(E j=0;j<6;++j){E h=findRoot(t);E p=T(12),r=p==0?43:p<6?18:10;if(!Q5&&p<4)r=-1-T(5);if(!Zo<Jg>(h,E(7+14*t),r,.70+.03*T(11),.035+.15*J0,J0,Q5))Q0;num=0;F(E q=0;q<=n;++q)
if(Kf[Q.a[q]]!=Q.a[q+1])changed[num++]=q;}if(!num&&t>zone)Qm;}slice::join(anchor,Q);F(E x=0;x<=n;++x)Xw[x][Kf[x]]=backup[x];}}Schedule schedule(){E Wj=0;G J9=0;F(E x=1;x<=n;++x)Wj+=hi[x]==lo[x];F(E j=0;j<=n;++j)
J9+=Q7::Ju[Ql.a[j]][Ql.a[j+1]];G Z8=(n*costScale/J6)*(J9/((n+1)*J6));G share=0.43+0.34*J1((Z8-4.3)/4.0,0.0,1.0);if(Wj*20>n)J{V(0.73,share),3};J{share,0};}}Qk relink{using Jb=X7;Qz E K=64;Qi Segment{E l,r,J3,Qn,Z,Zk,Xm;ll o,p;Jb Kz,We;};Segment Z6[K];E Jw[N],k,Kq,route[K],Wc[K];G mat[K][K],J9[K][K],W9,Zv;ll Ze[K][K];
Qi Wb{E to;G K2;};Wb K7[K][K];E Jh[K],work;Jb late[N],Xi[N];Jb partner[K];Qq Ko;Qp dfs(Jb Qo,E x,E at,E depth,G K9,ll Xu,ll Z5,Jb lost){if(Qo==0){G Ju=K9+J9[x][0];if(Ju+1e-13<Zv){Zv=Ju;copy(route,route+k,Wc);Ko=Jg;}J;}if(--work<0||(late[at]&Qo))J;G Kh=K9;F(Jb Wn=lost;Wn;Wn&=Wn-1){E i=__builtin_ctzll(Wn);
G Zk=J9[i][0];F(E p=0;p<Jh[i];++p){if(K7[i][p].K2>=Zk)Qm;if(Qo>>K7[i][p].to&1){Zk=K7[i][p].K2;Qm;}}Kh+=Zk;if(Kh>=Zv)J;}Jb Xl=Xi[at]&Qo;F(E h=0;h<Jh[x];++h){R[y,residual]=K7[x][h];G z=K9+residual;if(z>=Zv||work<0)Qm;if(!(Xl>>y&1))Q0;U R&b=Z6[y];if(b.Kz&Qo)Q0;Jb K3=Qo^(1ULL<<y);if(late[at+b.Z]&K3)Q0;ll K6=0;
F(Jb m=K3&b.We;m;m&=m-1)
K6+=Ze[y][__builtin_ctzll(m)];if(Xu+K6>Z5)Q0;z+=W9*K6;if(z>=Zv)Q0;route[depth]=y;dfs(K3,y,at+b.Z,depth+1,z,Xu+K6,Z5,(lost|partner[y])&Qo);}}Qk Kj{Qz E W=256;Qi State{Jb K3;G K9;ll Xu;E x,at,X5;};Qi Key{G Je;E index;Qq operator<(U Key&b)U{J Je<b.Je;}};State W7[W],nodes[W*K];Key Kc[W*K];E prevState[K][W],choice[K][W];
Zc char Wn[K][K],cols[K][K];G shadow=1;Qq splice=Jg;G stopAt=INF;Qu Jb bit(E x){J 1ULL<<x;}Qu E Zk(Jb x){J __builtin_ctzll(x);}Qp W1(ll Z5,E Q5){U Jb all=~0ULL>>(63-k);G tail[K]{};ll feeTail[K]{};tail[k]=J9[k][0];F(E y=k-1;y>0;--y){ll K6=0;F(Jb m=Z6[y].We&((~0ULL<<y)<<1);m;m&=m-1)
K6+=Ze[y][Zk(m)];tail[y]=tail[y+1]+W9*K6+J9[y][y+1];feeTail[y]=feeTail[y+1]+K6;}R Xt=[&](E d,E f,E y,G v){if(v+1e-13>=Zv)J;Zv=v;Ko=Jg;F(E i=d+1;i<k;++i)Wc[i]=i+1;Wc[d]=y;F(E h=d;h>0;--h){Wc[h-1]=choice[h][f];f=prevState[h][f];}};F(E i=0;i<=k;++i){E h=0;F(E j=0;j<=k;++j)if(j!=i)Wn[i][h]=cols[i][h]=j,++h;sort(Wn[i],Wn[i]+k,[i](E x,E y){J J9[i][x]<J9[i][y];});
sort(cols[i],cols[i]+k,[i](E x,E y){J J9[x][i]<J9[y][i];});}W7[0]={all^1,0,0,0,1,0};E Jj=1;F(E d=0;d<k;++d){if(!(d&3)&&Q3()>=stopAt)J;E Zx=0;Jb suffix=all&((~0ULL<<(d+1))<<1);F(E f=0;f<Jj;++f){U R&s=W7[f];Jb K3=s.K3;if(d==k-1){E y=Zk(K3);if(!(Xi[s.at]&K3))Q0;G v=s.K9+J9[s.x][y]+J9[y][0];Xt(d,f,y,v);Q0;}Jb ready=0,unlock[K]{};F(Jb z=K3;z;z&=z-1){E i=Zk(z);
Jb r=Z6[i].Kz&K3;if(!r)ready|=bit(i);Ji if(!(r&(r-1)))unlock[Zk(r)]|=bit(i);}Jb allowed=ready&Xi[s.at];if(!allowed)Q0;G ro=0,co=0,outgoing[K],incoming[K],debt[K]{};if(shadow>0){F(Jb z=K3;z;z&=z-1){E i=Zk(z);U R*p=Wn[i];Ja(!(bit(*p)&(K3|1)))++p;E j=*p++;G a=J9[i][j];ro+=a;outgoing[i]=a;if(allowed&bit(j)){Ja(!(bit(*p)&(K3|1)))++p;debt[j]+=J9[i][*p]-a;}}F(Jb z=K3|1;z;z&=z-1){E j=Zk(z);
U R*p=cols[j];Ja(!(bit(*p)&K3))++p;co+=incoming[j]=J9[*p][j];}if(s.K9+ro>=Zv)Q0;}F(Jb z=allowed;z;z&=z-1){E y=Zk(z);G v=s.K9+J9[s.x][y];if(v>=Zv)Q0;Jb r=K3^bit(y);E t=s.at+Z6[y].Z;if(late[t]&r)Q0;Jb nxt=(ready|unlock[y])&r&Xi[t];if(!nxt)Q0;ll K6=0;F(Jb m=Z6[y].We&r;m;m&=m-1)K6+=Ze[y][Zk(m)];if(s.Xu+K6>Z5)Q0;v+=W9*K6;
if(splice&&r==suffix&&s.Xu+K6+feeTail[d+2]<=Z5)
Xt(d,f,y,v+J9[y][d+2]+tail[d+2]);G Je=v;if(shadow>0){U R*p=Wn[y];Ja(!(bit(*p)&nxt))++p;G out=ro+debt[y]-outgoing[y]+J9[y][*p],in=co-incoming[y];if(v+V(in,out)>=Zv)Q0;Je+=shadow*(0.78*out+0.55*in);}Ji if(v>=Zv)Q0;if(splice&&r==suffix&&y==d+1)Je=-1;Kc[Zx]={Je,Zx};nodes[Zx++]={r,v,s.Xu+K6,y,t,f};}}if(!Zx)Qm;E Xe=X(Zx,Q5+Q5/2);if(Zx>Xe)K8(Kc,Kc+Xe,Kc+Zx);E id[W*4]{};
E Zq=0;F(E h=0;h<Xe;++h){U R&s=nodes[Kc[h].index];E p=E((s.K3^(s.x*0x9e3779b97f4a7c15ULL))*0xbf58476d1ce4e5b9ULL>>54);Ja(id[p]){R&a=Kc[id[p]-1];R&b=nodes[a.index];if(s.K3==b.K3&&s.x==b.x){if(s.K9<b.K9)a=Kc[h];Qm;}p=(p+1)&(W*4-1);}if(!id[p]){Kc[Zq]=Kc[h];id[p]=++Zq;}}if(Zq>Q5)K8(Kc,Kc+Q5,Kc+Zq);Jj=X(Q5,Zq);F(E h=0;h<Jj;++h){W7[h]=nodes[Kc[h].index];
prevState[d+1][h]=W7[h].X5;choice[d+1][h]=W7[h].x;}}}}Qp solveRegion(U Jk&s,E Qg,E Jq,U E*Zh,E Qj,Qq Jz,E Kv){Kq=Jq-Qg+1;k=Qj;U R&a=s.a;Z6[0]={};Z6[0].Qn=Jz?a[Jq+1]:a[Qg-1];Z6[0].J3=Jz?a[Qg-1]:a[Jq+1];Z6[0].Zk=Z6[0].Xm=0;Kb(Jw,Jw+n+1,0);Kb(late,late+Kq+2,0);Kb(Xi,Xi+Kq+2,0);F(E i=1;i<=k;++i){Segment&b=Z6[i];b={};E t=Jz?k-i:i-1;b.l=Zh[t];
b.r=Zh[t+1]-1;b.J3=a[Jz?b.r:b.l];b.Qn=a[Jz?b.l:b.r];b.Z=b.r-b.l+1;b.Zk=1;b.Xm=Kq+1-b.Z;F(E j=b.l;j<=b.r;++j){E x=a[j];E Xc=Jz?b.r-j:j-b.l;b.o+=Jz?Qr[x]:Ke[x];b.p+=Jz?Ke[x]:Qr[x];b.Zk=V(b.Zk,(Jz?Jq-hi[x]:lo[x]-Qg)+1-Xc);b.Xm=X(b.Xm,(Jz?Jq-lo[x]:hi[x]-Qg)+1-Xc);F(E y:(Jz?Zf[x]:Z7[x]))
if(Jw[y]&&Jw[y]!=i)b.Kz|=1ULL<<Jw[y];Jw[x]=i;}late[b.Xm+1]|=1ULL<<i;F(E j=b.Zk;j<=b.Xm;++j)Xi[j]|=1ULL<<i;}F(E j=1;j<=Kq+1;++j)late[j]|=late[j-1];ll Kf=0;F(E i=1;i<=k;++i){R&b=Z6[i];F(Jb m=b.Kz;m;m&=m-1)b.Kz|=Z6[__builtin_ctzll(m)].Kz;F(E j=1;j<i;++j){R&f=Z6[j];if((b.Kz>>j&1)||b.Zk+b.Z>f.Xm)Q0;ll Xy=f.o*b.p-b.o*f.p;if(Xy>0){f.We|=1ULL<<i;Ze[j][i]=Xy;Kf+=Xy;}Ji if(Xy<0){
b.We|=1ULL<<j;Ze[i][j]=-Xy;}}}Jb Km[K]{};if(Kv<0){F(E j=1;j<=k;++j)
F(Jb m=Z6[j].Kz;m;m&=m-1)
Km[__builtin_ctzll(m)]|=1ULL<<j;}U G invQ=1.0/V(1,s.Q9);F(E i=0;i<=k;++i){U R&b=Z6[i];F(E j=0;j<=k;++j){U R&c=Z6[j];mat[i][j]=10;if(i==j||(b.Kz>>j&1))Q0;if(Kv<0&&((!i&&c.Kz)||(!j&&Km[i])
||(Km[i]&c.Kz)))Q0;if(j&&(i?(b.Zk+b.Z>c.Xm||b.Xm+b.Z<c.Zk):c.Zk>1))Q0;if(!j&&b.Xm+b.Z<=Kq)Q0;Edge e=Jz?Qx[c.J3][b.Qn]:Qx[b.Qn][c.J3];mat[i][j]=2e-6*e.Jp-invQ*e.J7;}}Xx Xz;R assignment=Ky(k+1,[](E i,E j){J mat[i][j];},&Xz);F(E j=0;j<=k;++j){E i=assignment.second[j];partner[j]=1ULL<<i;G Xk=1,W4=1;F(E z=0;z<=k;++z){
if(z!=j)Xk=X(Xk,mat[i][z]-Xz.u[i]-Xz.v[z]);if(z!=i)W4=X(W4,mat[z][j]-Xz.u[z]-Xz.v[j]);}G X6=0.5*(Xk-W4);Xz.u[i]+=X6;Xz.v[j]-=X6;}W9=1.0/Q2;Zv=W9*Kf;F(E i=0;i<=k;++i){F(E j=0;j<=k;++j)
J9[i][j]=mat[i][j]-Xz.u[i]-Xz.v[j];Zv+=J9[i][i==k?0:i+1];}if(Zv<1e-12)J;if(Kv>=0)F(E i=0;i<=k;++i){Jh[i]=0;F(E j=1;j<=k;++j){if(mat[i][j]==10||J9[i][j]>=Zv)Q0;K7[i][Jh[i]++]={j,J9[i][j]};}sort(K7[i],K7[i]+Jh[i],[](Wb x,Wb y){J x.K2<y.K2;});}Ko=Qc;work=Kv;if(Kv<0)Kj::W1(Kf+(Q2-s.S),-Kv);Ji dfs((~0ULL>>(63-k))^1,0,1,0,0,0,Kf+(Q2-s.S),0);
if(!Ko)J;Jk trial=s;E dst=Qg;F(E i=0;i<k;++i){U R&b=Z6[Wc[Jz?k-1-i:i]];F(E j=b.l;j<=b.r;++j)trial.a[dst++]=s.a[j];}trial.Xo();K1(trial);}Qp search(G Y){F(E it=0;Q3()<Y;++it){E Zx=X(n,15+T(22));E J8=X(n,Zx+(T(2)?0:T(2*Zx)));E l=1+T(n-J8+1);E Zh[K+1];Zh[0]=l;Zh[Zx]=l+J8;if(J8==Zx){F(E j=1;j<Zx;++j)Zh[j]=l+j;}Ji{Qq Jx[N]{};R weak=[&](E i){
J Q7::Ju[Ql.a[i-1]][Ql.a[i]];};F(E j=1;j<Zx;++j){E t;do t=l+1+T(J8-1);Ja(Jx[t]);F(E h=0;h<3;++h){E v=l+1+T(J8-1);if(!Jx[v]&&weak(v)>weak(t))t=v;}Jx[t]=Jg;}E p=1;F(E j=l+1;j<l+J8;++j)if(Jx[j])Zh[p++]=j;}solveRegion(Ql,l,l+J8-1,Zh,Zx,T(2),2200);}}Qp polish(G Y,Qq narrow){Kj::stopAt=Y;E age[N]{},queue[N],centers=0;F(E p=1;p<=n;p+=10)queue[centers++]=p;E Wl=0;
F(E turn=0;Q3()<Y;++turn){E idx=turn%centers;swap(queue[idx],queue[idx+T(centers-idx)]);E X8=X(n,queue[idx]+T(10));if(Wl)X8=Wl,Wl=0;E level=age[X8]/4;E Q5=level>=4&&T(2)?144:level>=1&&T(3)?80:36;E kind=T(10);E Zx=X(n,17+T(17));if(kind<5||level>=2)Zx=X(n,25+T(20));if(kind==0&&level>0)Zx=X(n,38+T(19));E J8=Zx;if(kind>=3){E W0=kind>=8&&!narrow?Zx*2:Zx/2;J8=X(n,Zx+T(W0+1));}
E l=J1(X8-T(J8/2+1)-J8/4,1,n-J8+1);E Zh[K+1];Zh[0]=l;Zh[Zx]=l+J8;if(J8==Zx){F(E j=1;j<Zx;++j)Zh[j]=l+j;}Ji{R weak=[&](E p){J Q7::Ju[Ql.a[p-1]][Ql.a[p]];};E Xq[N],Qd=J8-1;iota(Xq,Xq+Qd,l+1);F(E j=1;j<Zx;++j){E t=T(Qd);F(E h=0;h<3;++h){E v=T(Qd);if(weak(Xq[v])>weak(Xq[t]))t=v;}Zh[j]=Xq[t];Xq[t]=Xq[--Qd];}sort(Zh+1,Zh+Zx);}Kj::shadow=T(6)==0?0.0:1.0;
G Kf=bestValue;solveRegion(Ql,l,l+J8-1,Zh,Zx,T(2),-Q5);if(bestValue>Kf){Kb(age+l,age+l+J8,0);if(T(2))Wl=T(2)?l:l+J8-1;}Ji F(E i=l;i<l+J8;++i)++age[i];}}}Qk Qt{using Qk Q7;Qz ll big=1LL<<55;Qe<Qe<E>>Jc;E Xn[N],Kt[N],Zt[N],Jw[N],head[N];E K4[N],Zs[N];ll K6[N][N],W8;bitset<N>X4[N];Qq Jm;Qq earlier(E x,E y){
J Jm?X4[x][y]:X4[y][x];}Qq augment(E x,E W6){F(E y=1;y<=n;++y){if(Kt[y]==W6||!earlier(x,y))Q0;Kt[y]=W6;if(!Xn[y]||augment(Xn[y],W6)){Xn[y]=x;J Jg;}}J Qc;}Qp cover(){F(E x=1;x<=n;++x){X4[x]=before[x];F(E y=1;y<=n;++y)
if(x!=y&&hi[y]<=lo[x])X4[x].set(y);}F(E k=1;k<=n;++k)
F(E x=1;x<=n;++x)
if(X4[x][k])X4[x]|=X4[k];Jc.clear();Kb(Xn,Xn+n+1,0);Kb(Kt,Kt+n+1,0);Kb(Zt,Zt+n+1,0);F(E x=1;x<=n;++x)augment(x,x);F(E y=1;y<=n;++y)if(Xn[y])Zt[Xn[y]]=y;F(E x=1;x<=n;++x)if(!Xn[x]){head[Jc.Z()]=x;Qe<E>chain;F(E y=x;y;y=Zt[y]){Jw[y]=E(Jc.Z());chain.X1(y);}Jc.X1(move(chain));}}ll O(E x){J Jm?Qr[x]:Ke[x];}
ll P(E x){J Jm?Ke[x]:Qr[x];}ll project(U Qe<E>&a,U Qe<E>&b){E h=E(a.Z()),w=E(b.Z());Xd ll d[N][N],l[N],r[N];l[0]=r[0]=0;F(E i=0;i<h;++i)l[i+1]=l[i]+O(a[i]);F(E j=0;j<w;++j)r[j+1]=r[j]+O(b[j]);d[h][w]=0;F(E i=h;i>=0;--i){F(E j=w;j>=0;--j){if(i==h&&j==w)Q0;E x=i==h?0:a[i],y=j==w?0:b[j];E at=i+j+1;E Kg=n-h-w;ll u=big,v=big;if(x&&!earlier(y,x)&&at<=Zs[x]&&at+Kg>=K4[x])
u=d[i+1][j]+r[j]*P(x);if(y&&!earlier(x,y)&&at<=Zs[y]&&at+Kg>=K4[y])
v=d[i][j+1]+l[i]*P(y);ll z=d[i][j]=X({big,u,v});if(x&&y){K6[x][y]=u>=big?0:u-z;K6[y][x]=v>=big?0:v-z;}}}J d[0][0];}Qp prepareChains(Qq Jz){Jm=Jz;cover();F(E x=1;x<=n;++x){Kb(K6[x],K6[x]+n+1,0);K4[x]=Jz?n+1-hi[x]:lo[x];Zs[x]=Jz?n+1-lo[x]:hi[x];}W8=fixedCost;F(E i=0;i<E(Jc.Z());++i){ll Js=0;F(E x:Jc[i]){W8+=Js*P(x);Js+=O(x);}F(E j=0;j<i;++j)W8+=project(Jc[i],Jc[j]);}}
ll trace(U Jk&s){E J3[N]{};copy(head,head+Jc.Z(),J3);ll S=W8;F(E i=1;i<=n;++i){E x=s.a[Jm?n+1-i:i];if(J3[Jw[x]]!=x)J-1;F(E j=0;j<E(Jc.Z());++j)S+=K6[x][J3[j]];J3[Jw[x]]=Zt[x];}J S;}Qi Walk{array<Ks,N>J3{},Jh{},W5{},order{};array<ll,N>pay{};X7 maskHash=0;ll Xu=0;G Jn=0;};Qi Option{E X5,x;G Jn;ll Xu;X7 hash;};
Qp solve(Qq Jz,E Q5,G Y){prepareChains(Jz);if(W8>Q2||trace(Ql)!=Ql.S||Q3()>=Y)J;E Qj=E(Jc.Z());Qe<Walk>layer(Q5),Jv(Q5);R&Wm=layer.W7();F(E i=0;i<Qj;++i){Wm.J3[i]=Ks(head[i]);F(E j=0;j<Qj;++j)Wm.pay[i]+=K6[head[i]][head[j]];}F(E x=1;x<=n;++x){++Wm.W5[Zs[x]];Wm.Jh[x]=Ks((Jz?Zf[x]:Z7[x]).Z());}Qe<Option>Xq;Xq.reserve(Q5*6);
E Jj=1;E W6[8192]{};X7 seen[8192]{};F(E t=1;t<=n;++t){if((t&7)==0&&Q3()>=Y)J;Xq.clear();F(E z=0;z<Jj;++z){R&Ka=layer[z];E W2=t,Qd=0;F(;W2<=n;++W2){Qd+=1-Ka.W5[W2];if(Qd==0)Qm;}E prev=Ka.order[t-1],Xf=0;Option Jt[7];F(E i=0;i<Qj;++i){E x=Ka.J3[i];if(!x||Ka.Jh[x]||t<K4[x]||Zs[x]>W2)Q0;E a=Jz?x:prev,b=Jz?prev:x;if(Ju[a][b]>=1e20)Q0;
G val=Ka.Jn+Ju[a][b]-Xa[a][b];if(Xf==6&&val>=Jt[5].Jn)Q0;ll more=Ka.pay[i];if(W8+Ka.Xu+more>Q2)Q0;val+=more/G(Q2);if(t==n)val+=Jz?Ju[0][x]-Xa[0][x]:Ju[x][0]-Xa[x][0];E r=Xf;Ja(r&&Jt[r-1].Jn>val){Jt[r]=Jt[r-1];--r;}Jt[r]={z,x,val,Ka.Xu+more,Ka.maskHash^fingerprint[x]};Xf=X(6,Xf+1);}Xq.insert(Xq.Jq(),Jt,Jt+Xf);}if(Xq.empty())J;
sort(Xq.Qb(),Xq.Jq(),[](U Option&a,U Option&b){J a.Jn<b.Jn;});Jj=0;F(U R&v:Xq){E x=v.x;X7 Wh=v.hash+x*0x94d049bb133111ebULL;E slot=E(Wh&8191);Ja(W6[slot]==t&&seen[slot]!=Wh)slot=(slot+1)&8191;if(W6[slot]==t)Q0;W6[slot]=t;seen[slot]=Wh;R&s=Jv[Jj++];s=layer[v.X5];E idx=Jw[x],u=Zt[x];s.J3[idx]=Ks(u);ll Qh=0;F(E j=0;j<Qj;++j){E h=s.J3[j];
s.pay[j]+=K6[h][u]-K6[h][x];Qh+=K6[u][h];}s.pay[idx]=Qh;s.order[t]=Ks(x);s.maskHash=v.hash;s.Jn=v.Jn;s.Xu=v.Xu;--s.W5[Zs[x]];F(E y:(Jz?Z7[x]:Zf[x]))--s.Jh[y];if(Jj==Q5)Qm;}layer.swap(Jv);}F(E i=0;i<Jj;++i){Jk s;F(E k=1;k<=n;++k)s.a[Jz?n+1-k:k]=layer[i].order[k];s.Xo();if(s.S==W8+layer[i].Xu)K1(s);}}}Qk rescue13{using Zm=Qe<E>;Qe<Zm>hard;Qq valid(U Jk&s){
E at[N]{};F(E i=1;i<=n;++i){E x=s.a[i];if(x<1||x>n||at[x]||i<lo[x]||i>hi[x])J Qc;F(E y:Z7[x])if(!at[y])J Qc;at[x]=i;}J Jg;}Qe<Zm>Kk(){bitset<N>reach[N],Xf;F(E i=1;i<=n;++i){E x=Qy.a[i];F(E j=lo[x];j<=hi[x];++j)reach[i].set(j);}F(E k=1;k<=n;++k)
F(E i=1;i<=n;++i)if(reach[i][k])reach[i]|=reach[k];Qe<Zm>Z9;F(E i=1;i<=n;++i)if(!Xf[i]){Zm block;F(E j=i;j<=n;++j)if(reach[i][j]&&reach[j][i]){block.X1(j);Xf.set(j);}if(block.Z()>1)Z9.X1(move(block));}sort(Z9.Qb(),Z9.Jq(),[](U Zm&a,U Zm&b){J a.Z()<b.Z();});J Z9;}Qq weave(U Zm&Qv,E bins,E Zv,G Y){if(Q3()>=Y)J Qc;U R&a=Qy.a;
E label[N]{},J5[N],at[N],Qd[N],Qf[N];E Qj=0,Zl=1;Qe<E>seq[N];bitset<N>Qo;F(E t:Qv){E x=a[t],&g=label[Qt::Jw[x]];if(!g)g=bins?1+T(bins):1+Qj++;seq[g].X1(x);Qo.set(x);}if(bins)Qj=bins;F(E j=1;j<=Qj;++j){E radix=1+E(seq[j].Z());if(Zl>Zv/radix)J Qc;J5[j]=Zl;Zl*=radix;}if(Zl==E(Qv.Z())+1)J Jg;ll Kr[N]{},Xp[N]{};F(E t=1;t<=n;++t){
E x=a[t];at[x]=t;Kr[t]=Kr[t-1]+(Qo[x]?0:Ke[x]);Xp[t]=Xp[t-1]+(Qo[x]?0:Qr[x]);}F(E t:Qv){E x=a[t];Qd[x]=lo[x];Qf[x]=hi[x];F(E y:Z7[x])if(!Qo[y])Qd[x]=V(Qd[x],at[y]+1);F(E y:Zf[x])if(!Qo[y])Qf[x]=X(Qf[x],at[y]-1);}Qe<ll>dp(Zl,LLONG_MAX);Qe<Ks>Qn(Zl);E digit[N]{},Xf=0;ll Js=0;dp[0]=0;F(E id=0;id+1<Zl;++id){
if(!(id&2047)&&Q3()>=Y)J Qc;if(dp[id]!=LLONG_MAX){E t=Qv[Xf];ll l=Js+Kr[t],p=Xp[n]-Xp[t];F(E j=1;j<=Qj;++j)if(digit[j]<E(seq[j].Z())){E x=seq[j][digit[j]];if(t<Qd[x]||t>Qf[x]||(before[x]&Qo).any())Q0;E Jv=id+J5[j];ll v=dp[id]+l*Qr[x]+p*Ke[x];if(v<dp[Jv])dp[Jv]=v,Qn[Jv]=Ks(x);}}F(E j=1;j<=Qj;++j){if(digit[j]<E(seq[j].Z())){E x=seq[j][digit[j]++];
Qo.reset(x);Js+=Ke[x];++Xf;Qm;}F(E x:seq[j]){Qo.set(x);Js-=Ke[x];--Xf;}digit[j]=0;}}if(dp.back()==LLONG_MAX)J Qc;Jk r=Qy;E id=Zl-1;F(R i=Qv.rbegin();i!=Qv.rend();++i){E x=r.a[*i]=Qn[id];id-=J5[label[Qt::Jw[x]]];}if(!valid(r))J Qc;r.Xo();if(r.S<Qy.S)K1(r);J Jg;}Qp W1(E pass,G Y){if(Ql.S<=Q2||Q3()>=Y)J;if(!pass){
if(!valid(Qy))J;Qt::Jm=Qc;Qt::cover();hard.clear();F(U Zm&v:Kk()){if(Ql.S<=Q2||Q3()>=Y)J;if(!weave(v,0,4800000,Y))hard.X1(v);}}Y=X(Y,Q3()+0.085);F(E it=0;it<8;++it){F(U Zm&v:hard){if(Ql.S<=Q2||Q3()>=Y)J;E m=E(v.Z());if(it%2==0){weave(v,m<=165?3:2,200000,Y);}Ji{E k=X(m,13);E l=T(m-k+1);
Zm block(v.Qb()+l,v.Qb()+l+k);weave(block,0,8192,Y);}}}}}Qk slot13{Qi Stats{E passes=0,active=0,Jj=0,J8=0,Kk=0,match=0,wins=0;E arcs=0,K7=0,cycles=0,maxCycle=0,far=0,wholeOver=0,subset=0;ll maxCross=0,maxError2=0;};enum Pick{Blind,Live,Structured};Qi Options{Pick pick=Structured;E maxRounds=4096;Qq blocks=Jg,subsets=Jg;Zc rng=0xa3d61c91u;};Qi Unit{E at,Qd,Qf;ll out,pin,Js,suffix;
Qq accepts(E t)U{J Qd<=t&&t<=Qf;}};Qi X9{E g=0,r=0;ll c=0;Qp add(X9 v,E sign=1){g+=sign*v.g;r+=sign*v.r;c+=sign*v.c;}};Qi Solver{Options opt;Stats st;Jk src;E d,Jr[N];ll lpre[N],ppre[N];Qe<Unit>Qv;Qe<E>Z3;G Kp=1;Zc roll(){R&x=opt.rng;x^=x<<13;x^=x>>17;x^=x<<5;J x;}Edge ports(U Unit&u,U Unit&v)U{R&a=src.a;Edge e=Qx[a[v.at-1]][a[u.at]],f=Qx[a[u.at+d-1]][a[v.at+d]];
J{e.J7+f.J7,e.Jp+f.Jp};}ll linear2(U Unit&u,U Unit&v)U{J(u.pin-v.pin)*(2*v.Js+v.out)+
(u.out-v.out)*(2*v.suffix+v.pin);}Qq select(E round){src=Ql;d=opt.blocks?(round%6==1?2:round%6==4?3:1):1;if(n<2*d+1)J Qc;R&a=src.a;lpre[0]=ppre[0]=0;F(E t=1;t<=n;++t){E x=a[t];Jr[x]=t;lpre[t]=lpre[t-1]+Ke[x];ppre[t]=ppre[t-1]+Qr[x];}E Qn=n-d+1;Qe<Unit>Xq(Qn+1);E Zn[N]{},Qg[N]{};F(E t=1;t<=Qn;++t){R&b=Xq[t];b={t,1,Qn,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],lpre[t-1],ppre[n]-ppre[t+d-1]};F(E j=0;j<d;++j){
E x=a[t+j];b.Qd=V(b.Qd,lo[x]-j);b.Qf=X(b.Qf,hi[x]-j);F(E y:Z7[x])if(Jr[y]<t)b.Qd=V(b.Qd,Jr[y]+1-j);F(E y:Zf[x])if(Jr[y]>=t+d)b.Qf=X(b.Qf,Jr[y]-1-j);}Qq ok=t-b.Qd>d||b.Qf-t>d;Zn[t]=Zn[t-1]+ok;if(ok){++Qg[b.Qd];--Qg[b.Qf+1];}}if(!round)st.active=Zn[Qn];if(Zn[Qn]<2)J Qc;E f[N]{},Jf[N]{},inside=0;F(E t=1;t<=Qn;++t){inside+=Qg[t];R&b=Xq[t];Qq Jj=Zn[t]!=Zn[t-1];
E other=Zn[b.Qf]-Zn[b.Qd-1]-Jj;Qq Jt=opt.pick==Blind||(Jj&&(opt.pick==Live||(inside>=2&&other>0)));E Xg=1+E(roll()%4096);if(opt.pick==Structured)Xg+=round?600:4096;E Jn=f[V(0,t-d-1)]+Xg;f[t]=f[t-1];if(Jt&&Jn>f[t]){f[t]=Jn;Jf[t]=1;}}Qv.clear();E id[N]{};F(E t=Qn;t>0;){if(!Jf[t]){--t;Q0;}if(Zn[t]!=Zn[t-1])Qv.X1(Xq[t]);t-=d+1;}reverse(Qv.Qb(),Qv.Jq());
if(Qv.Z()<2)J Qc;F(E i=0;i<(E)Qv.Z();++i)
F(E j=0;j<d;++j)id[a[Qv[i].at+j]]=i+1;F(R&u:Qv)F(E j=0;j<d;++j){E x=a[u.at+j];F(E y:Zf[x])if(id[y]&&id[y]!=id[x]){R&v=Qv[id[y]-1];E cut=Jr[x]+E(roll()%Zc(Jr[y]-Jr[x]));u.Qf=X(u.Qf,cut-j);v.Qd=V(v.Qd,cut+1-(Jr[y]-v.at));}}J Jg;}Qp assign(U Qe<E>&Kn){E m=(E)Kn.Z();++st.Kk;st.J8=V(st.J8,Qv[Kn.back()].at-Qv[Kn.W7()].at);Qe<G>w(m*m,1e30);
G inv=1./V(1,src.Q9);F(E j=0;j<m;++j){R&v=Qv[Kn[j]];R Kf=ports(v,v);F(E i=0;i<m;++i){R&u=Qv[Kn[i]];if(!u.accepts(v.at))Q0;st.arcs+=(i!=j);R e=ports(u,v);w[i*m+j]=(Kf.J7-e.J7)*inv+2e-6*(e.Jp-Kf.Jp)
+Kp*linear2(u,v)*(.5/Q2);}}G u[N]{},v[N]{},Zp[N];E mate[N],X5[N],Zd[N],visited[N];Z2(mate,m+1,-1);F(E r=0;r<m;++r){iota(Zd,Zd+m,0);Z2(Zp,m,1e31);E c=m,k=m;mate[c]=r;do{visited[m-k]=c;E x=mate[c],idx=0;U G*Xk=&w[x*m];G J5=1e32;F(E p=0;p<k;++p){E j=Zd[p];G z=Xk[j]-u[x]-v[j];if(z<Zp[j]){Zp[j]=z;X5[j]=c;}if(Zp[j]<J5||(Zp[j]==J5&&mate[j]<0))
J5=Zp[j],idx=p;}F(E p=0;p<=m-k;++p){E j=visited[p];u[mate[j]]+=J5;v[j]-=J5;}F(E p=0;p<k;++p)Zp[Zd[p]]-=J5;c=Zd[idx];Zd[idx]=Zd[--k];}Ja(mate[c]>=0);Ja(c!=m){mate[c]=mate[X5[c]];c=X5[c];}}F(E j=0;j<m;++j)Z3[Kn[j]]=Kn[mate[j]];}Qp match(){E k=(E)Qv.Z(),tin[N]{},Zk[N],stack[N],top=0,tick=0,total=0;Qq on[N]{};Z3.Wk(k);iota(Z3.Qb(),Z3.Jq(),0);R Xv=[&](R&&self,E i)->Qp{
stack[top++]=i;on[i]=Jg;Zk[i]=tin[i]=++tick;F(E j=0;j<k;++j)if(Qv[i].accepts(Qv[j].at)){if(!tin[j])self(self,j),Zk[i]=X(Zk[i],Zk[j]);Ji if(on[j])Zk[i]=X(Zk[i],tin[j]);}if(Zk[i]!=tin[i])J;Qe<E>Kn;do{E j=stack[--top];Kn.X1(j);on[j]=Qc;}Ja(Kn.back()!=i);if(Kn.Z()>1){sort(Kn.Qb(),Kn.Jq());total+=(E)Kn.Z();assign(Kn);}};F(E i=0;i<k;++i)if(!tin[i])Xv(Xv,i);st.Jj=V(st.Jj,total);++st.match;}
Qp evaluate(){E k=(E)Qv.Z(),id[N]{},c=0;F(E i=0;i<k;++i)if(Z3[i]!=i&&!id[i]){++c;E Z=0;F(E j=i;!id[j];j=Z3[j])id[j]=c,++Z;st.maxCycle=V(st.maxCycle,Z);}if(!c){Kp=1+(Kp-1)*.5;J;}st.cycles+=c;Qe<X9>own(c+1);Qe<ll>cross((c+1)*(c+1));R Xh=[&](E i,E j)->ll&{J cross[i*(c+1)+j];};ll dl[N]{},predicted=0;X9 all;F(E j=0;j<k;++j)if(E t=id[j]){R&v=Qv[j],&u=Qv[Z3[j]];
Edge x=ports(u,v),y=ports(v,v);dl[j]=u.out-v.out;ll dp=u.pin-v.pin;predicted+=linear2(u,v);own[t].add({x.J7-y.J7,x.Jp-y.Jp,dp*v.Js+dl[j]*v.suffix});F(E i=0;i<j;++i)if(E h=id[i]){ll dc=dl[i]*dp;if(h==t)own[t].c+=dc;Ji Xh(h,t)+=dc,Xh(t,h)+=dc;}}F(E i=1;i<=c;++i){all.add(own[i]);F(E j=1;j<i;++j){all.c+=Xh(i,j);st.maxCross=V(st.maxCross,abs(Xh(i,j)));}}st.maxError2=V(st.maxError2,abs(predicted-2*all.c));
Qq over=src.S+all.c>Q2;st.wholeOver+=over;Kp=over?X(256.,Kp*1.6):V(1.,Kp*.82);R Qh=[&](X9 z){if(src.S+z.c>Q2||src.Q9+z.g<=0)J-1e99;J log(G(src.Q9+z.g))-2e-6*(src.Jp+z.r)
-(src.S+z.c)/G(Q2);};G top=src.Qh();Qe<char>Jx(c+1,1),Jt;X9 Z9;R Xj=[&](X9 z){G Jn=Qh(z);if(Jn>top+1e-14){top=Jn;Jt=Jx;Z9=z;}};Xj(all);if(opt.subsets&&c>=2){if(c<=10){R walk=[&](R&&self,E i,X9 z)->Qp{if(i>c){Xj(z);J;}Jx[i]=0;self(self,i+1,z);Jx[i]=1;z.add(own[i]);F(E j=1;j<i;++j)if(Jx[j])z.c+=Xh(i,j);self(self,i+1,z);};walk(walk,1,X9{});}Ji{
F(E dir:{-1,1}){Kb(Jx.Qb(),Jx.Jq(),dir<0);X9 Q=dir<0?all:X9{};Qe<X9>inc=own;if(dir<0)F(E i=1;i<=c;++i)
F(E j=1;j<=c;++j)inc[i].c+=Xh(i,j);F(E J5=1;J5<c;++J5){E Jf=0;G mx=-1e100;F(E j=1;j<=c;++j)if(Qq(Jx[j])==(dir<0)){R z=inc[j];G S=z.c/G(Q2);G w=dir*(z.g/G(V(1,src.Q9+Q.g))-2e-6*z.r-S);if(src.S+Q.c+dir*z.c>Q2)w-=1+V(0.,dir*S);if(w>mx)mx=w,Jf=j;}Jx[Jf]^=1;Q.add(inc[Jf],dir);Xj(Q);F(E j=1;j<=c;++j)inc[j].c+=dir*Xh(j,Jf);}}}}if(Jt.empty())J;
Jk r=src;F(E j=0;j<k;++j)if(id[j]&&Jt[id[j]]){E t=Qv[j].at,b=Qv[Z3[j]].at;copy_n(src.a.Qb()+b,d,r.a.Qb()+t);++st.K7;st.far=V(st.far,abs(t-b));}r.Xo();if(r.S!=src.S+Z9.c||r.Q9!=src.Q9+Z9.g||r.Jp!=src.Jp+Z9.r)
J;if(r.S<=Q2&&r.Qh()>src.Qh()){K1(r);++st.wins;st.subset+=Qq(Qj(Jt.Qb()+1,Jt.Jq(),0));}}Stats W1(G Y){if(Ql.S>Q2)J st;F(E it=0;it<opt.maxRounds&&Q3()<Y;++it){++st.passes;if(!select(it))Q0;match();evaluate();}J st;}};Qu Stats W1(G Y,Options opt={}){Solver s;s.opt=opt;J s.W1(Y);}}Qk slot13{Qi Space{E movable=0,distant=0,J8=0;Qq sparse()U{
J 3*movable<=2*n&&distant>=2;}};Qu Space probe(U Jk&r){E where[N],Qd[N],Qf[N],Qj[N]{};F(E t=1;t<=n;++t)where[r.a[t]]=t;F(E t=1;t<=n;++t){E x=r.a[t];Qd[t]=lo[x];Qf[t]=hi[x];F(E y:Z7[x])Qd[t]=V(Qd[t],where[y]+1);F(E y:Zf[x])Qf[t]=X(Qf[t],where[y]-1);Qj[t]=Qj[t-1]+(t-Qd[t]>=2||Qf[t]-t>=2);}Space f;E J3=0,Q8=V(2,E(sqrt(n)*2));F(E t=1;t<=n;++t)if(Qj[t]!=Qj[t-1]){
E l=Qd[t],h=Qf[t];if(Qj[h]-Qj[l-1]<=1)Q0;++f.movable;if(!J3)J3=t;f.J8=t-J3;if((t-l>=Q8&&Qj[t-Q8]!=Qj[l-1])||
(h-t>=Q8&&Qj[h]!=Qj[t+Q8-1]))++f.distant;}J f;}}Qk pinDP{using I=ll;using M=X7;Qu M bit(E i){J 1ULL<<i;}Qu E J3(M x){J __builtin_ctzll(x);}Qi Portals{Xd Qz E H=16,L=24;Qi Jb{M a[8]{};Qp flip(E i){a[i>>6]^=bit(i&63);}Qq Xj(E i)U{J(a[i>>6]>>(i&63))&1;}Qq intersects(U Jb&b)U{M x=0;F(E i=0;i<8;++i)x|=a[i]&b.a[i];J x!=0;}};
Qi Node{M hash;Q6 g,Wh;E par;int16_t Qn,runs;};Qi Link{int16_t j;uint16_t par;};bitset<N>Wf[N];E*seed;G Y;Qe<Node>Q,Jv;Qe<Link>hist;Qe<Jb>K3,rem2;E J5,Q5;Xd Qz E Zv=H,Kout=10;E job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],Zi[N],np[N],list[N][L],Kt[N],seen[N]{},version=0;Jb pre[N];M id[N];Q6 Qx[N][N],X6[N][N],bonus[N],future[N][N];G mult;Qp init(){mt19937_64 T(7712345);
G den=V(1.,::Ql.Q9*.001);mult=den/Q2;job[0]=job[n+1]=0;po[0]=pp[0]=0;F(E j=1;j<=n;++j){id[j]=T();pre[j]={};E u=job[j]=seed[J5==1?j:n+1-j];o[j]=J5==1?Ke[u]:Qr[u];p[j]=J5==1?Qr[u]:Ke[u];lo[j]=J5==1?(::lo)[u]:n+1-(::hi)[u];hi[j]=J5==1?(::hi)[u]:n+1-(::lo)[u];po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];Zi[j]=0;F(E i=1;i<j;++i)if(J5==1?Wf[u][job[i]]:Wf[job[i]][u]){pre[j].flip(i);lo[j]=V(lo[j],lo[i]+1);Zi[j]=i;}}
F(E j=n;j>=1;--j)F(E i=1;i<j;++i)
if(pre[j].Xj(i))hi[i]=X(hi[i],hi[j]-1);Q6 Kx[N];R S=[&](E i,E j){if(J5<0)swap(i,j);J Q6(2e-6*den*::Qx[job[i]][job[j]].Jp-.001*::Qx[job[i]][job[j]].J7);};F(E i=0;i<=n;++i)Kx[i]=S(i,i+1);F(E i=0;i<=n;++i)F(E j=1;j<=n+1;++j){Qx[i][j]=S(i,j)-.5f*(Kx[i]+Kx[j-1]);if(i==j||pre[i].Xj(j))Qx[i][j]=1e6f;if(i>=1&&j<=n)X6[i][j]=j<=i?0.f:Q6(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));}{E Xl[N];
F(E j=1;j<=n;++j){E nc=0;F(E k=1;k<=n;++k)if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].Xj(k))
Xl[nc++]=k;E Jt=X(18,nc);if(Jt<nc)K8(Xl,Xl+Jt,Xl+nc,[&](E x,E y){J Qx[j][x]<Qx[j][y];});if(j!=n)Xl[Jt++]=j+1;F(E t=lo[j];t<=hi[j];++t){if(t==n){future[t][j]=Qx[j][n+1];Q0;}Q6 S=19;F(E i=0;i<Jt;++i){E x=Xl[i];if(x>t&&lo[x]<=t+1)
S=X(S,Qx[j][x]+V(-6.f,X6[t+1][x]));}future[t][j]=V(S,-19.f);}}}Z2(Kt,n+1,0);}Qp propose(E Qn,E t){if(Kt[Qn]==t)J;Kt[Qn]=t;Q6 Ql[L+1];E*dst=list[Qn],k=0;F(E j=t;j<=n;++j){if(lo[j]>t)Q0;Q6 Qh=Qx[Qn][j]+bonus[j];if(k==Kout&&Qh>=Ql[k-1])Q0;E b=X(k,Kout-1);Ja(b>0&&Qh<Ql[b-1]){Ql[b]=Ql[b-1];dst[b]=dst[b-1];--b;}dst[b]=j;Ql[b]=Qh;if(k<Kout)++k;}np[Qn]=k;}
E pass(Q6 bias,Q6 lag){init();Q.Wk(Q5);Jv.Wk(size_t(Q5)*(Kout+H+4));hist.Wk(size_t(n)*Q5);K3.Wk(Q5);rem2.Wk(Q5);Jb orig{};F(E i=1;i<=n;++i)orig.flip(i);K3[0]=orig;Q[0]={0,0,0,0,0,0};E Jj=1,X3=0,Qn=0,par=0;Q6 Ql=-1e-4f;F(E t=1;t<=n;++t){if(Q3()>=Y)Qm;E nc=0,Jt=-1;F(E j=t;j<=n;++j){Q6 Qr=X6[t][j];bonus[j]=V(-12.f,Qr)*.8f+Q6(j-t)*.025f;}
F(E i=0;i<Jj;++i)propose(Q[i].Qn,t);F(E Qg=0,Jq;Qg<Jj;Qg=Jq){Jq=Qg+1;Ja(Jq<Jj&&Q[Qg].hash==Q[Jq].hash&&
!memcmp(K3[Qg].a,K3[Jq].a,sizeof K3[Qg].a))++Jq;R&r=K3[Qg];E Xy[2*H+1],so[2*H+1],sp[2*H+1],num=0,X4=0;so[0]=sp[0]=0;F(E k=0;k<8;++k)F(M x=orig.a[k]^r.a[k];x;x&=x-1){if(num>=2*H)J 0;E j=64*k+J3(x);Xy[num]=j;E s=j<t?1:-1;so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;if(s>0&&hi[j]<=t)X4=j;++num;}if(hi[t]==t&&r.Xj(t))X4=t;E Kf=num/2,add=r.Xj(t);Xy[num]=n+2;++version;R emit=[&](E j){
if(seen[j]==version)J;seen[j]=version;if(!r.Xj(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r))J;E h=Kf+add-(j<=t);if(h>Zv)J;E k=Qg;Q6 g=Q[Qg].g+Qx[Q[Qg].Qn][j];F(E i=Qg+1;i<Jq;++i){Q6 v=Q[i].g+Qx[Q[i].Qn][j];if(v<g)g=v,k=i;}E at=0;Ja(Xy[at]<j)++at;g+=X6[t][j]+Q6(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));M code=Q[Qg].hash^id[j];if(h==0){Q6 f=g+Qx[j][t+1];if(f<Ql)Ql=f,X3=t,Qn=j,par=k;
if(j==t)Jt=nc;}E open=Q[Qg].runs+(j>1&&r.Xj(j-1));E W1=open-(j!=n&&!r.Xj(j+1));Q6 Wh=g+bias*open+lag*h;Wh+=.75f*future[t][j];Jv[nc++]={code,g,Wh,k,int16_t(j),int16_t(W1)};};if(X4){emit(X4);Q0;}F(E j=0;j<Kf;++j)emit(Xy[j]);emit(t);if(t<n)emit(t+1);F(E i=Qg;i<Jq;++i){E x=Q[i].Qn;if(x<n)emit(x+1);F(E b=0;b<np[x];++b)emit(list[x][b]);}}if(!nc)Qm;if(Jt>=0)Jv[Jt].Wh=-1e8f;Jj=X(Q5,nc);
if(Jj<nc)K8(Jv.Qb(),Jv.Qb()+Jj,Jv.Qb()+nc,[](R&a,R&b){J a.Wh<b.Wh;});copy_n(Jv.Qb(),Jj,Q.Qb());sort(Q.Qb(),Q.Qb()+Jj,[](R&a,R&b){J a.hash<b.hash;});F(E i=0;i<Jj;++i){R x=Q[i];hist[Q5*(t-1)+i]={x.Qn,uint16_t(x.par)};rem2[i]=K3[x.par];rem2[i].flip(x.Qn);}orig.flip(t);K3.swap(rem2);}if(!X3)J 0;Jk Zu=::Ql;F(E t=X3;t>=1;--t){
Zu.a[J5==1?t:n+1-t]=job[Qn];if(t>1){R h=hist[Q5*(t-2)+par];par=h.par;Qn=h.j;}}if(!rescue13::valid(Zu))J 0;Zu.Xo();K1(Zu);J 1;}Qp W1(G W2){F(E x=1;x<=n;++x)F(E y:Z7[x])Wf[x].set(y);seed=::Ql.a.data();Y=W2;F(E i=0;Q3()<Y;++i){J5=i&1?-1:1;Q5=X(8000,512*(1+i/2));Qq mild=Qt::Jc.Z()<=.12*n;Q6 bias=mild?14.f:24.f,lag=mild?5.5f:9.f;
if(i%4>=2)bias*=.7f,lag*=.7f;pass(bias,lag);}}};Qp retry(G Jq){if(Q3()>=Jq)J;R p=new Portals;p->W1(Jq);delete p;}}Qk slot13{Qu Qp tail(G Y){G now=Q3();if(now>=Y)J;G Q5=G(Qt::Jc.Z())/n;G frac=J1(0.14+1.8*V(0.,Q5-0.32),0.14,1.);G Jq=Y-(probe(Ql).sparse()?.045:0.);E Wj=0;F(E x=1;x<=n;++x)Wj+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;if(Wj){pinDP::retry(Jq);
if(Q3()<Y&&probe(Ql).sparse())W1(Y);J;}relink::search(now+frac*V(0.,Jq-now));if(frac<1)relink::polish(Jq,Q5<.17);if(Q3()<Y&&Ql.S<=Q2&&probe(Ql).sparse())
W1(Y);Ji relink::search(Y);}}Qk twin{Qi Arm{E cut,outer,x;Q6 Jn;};Arm J3[N],second[N];Q6 tile[N][N],jit[32768],Qw,beta;E blocker[N],ref;E hits;Qp Qr(){ref=V(1,Q.Q9);U Q6 Jp=ref*2.e-9f;F(E i=0;i<=n;++i)
F(E j=0;j<=n;++j)tile[i][j]=.001f*Qx[i][j].J7-Jp*Qx[i][j].Jp;beta=Q6(.001*ref/Q2);}Qu Q6 Xb(){J Qw*jit[T(32768)];}Jo<Qq Qd>
Qu E half(E t,E Q8,E Zv,Arm*out){U R&p=Q.a;R at=[&](E side){J Qd?t+1-side:t+side;};R arc=[&](E i,E j){J Qd?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];};E J8=X(Q8,Qd?t:n-t),W0=J8,scan=0,Qj=1;out[0]={t,t,p[at(1)],Xb()};F(E u=1;u<J8&&u<=Zv;++u){E j=at(u),x=p[j];W0=X(W0,Qd?j-lo[x]:hi[x]-j);if(W0==0)Qm;E split=Qd?t-u:t+u;
ll o=Qa[split]-Qa[t],h=Q1[split]-Q1[t];E Qn=X(J8,u+W0),Jf=0;Q6 Xm=-1.e30f;F(E k=u+1;k<=Qn;++k){E i=at(k),v=p[i];if(Qd?i+u>hi[v]:i-u<lo[v])Qm;if(k>scan){E Kh=k;if Qz(Qd){F(E y:Zf[v])if(Jr[y]<=t)Kh=X(Kh,t+1-Jr[y]);}Ji{F(E y:Z7[v])if(Jr[y]>t)Kh=X(Kh,Jr[y]-t);}blocker[k]=Kh;scan=k;}if(blocker[k]<=u)Qm;E Jq=Qd?i-1:i;
ll S=o*(Q1[Jq]-Q1[split])-h*(Qa[Jq]-Qa[split]);if(!Qd)S=-S;Q6 z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*S+Xb();if(z>Xm)Xm=z,Jf=k;}if(Jf)out[Qj++]={split,Qd?t-Jf:t+Jf,p[at(u+1)],Xm-arc(u,u+1)};}J Qj;}Qu Qp draw(E t,E r,E Zv){U R&a=Q.a;if(lo[a[t]]==t&&hi[a[t+1]]==t+1)J;E A=half<Jg>(t,r,Zv,J3);E B=half<Qc>(t,r,Zv,second);if(A+B==2)J;Q6 top=-1.e30f;E ai=0,bi=0;
F(E i=0;i<A;++i){U Arm&u=J3[i];F(E j=0;j<B;++j){
#ifdef TWIN_ONE
if(i&&j)Qm;
#endif
U Arm&v=second[j];Q6 z=u.Jn+v.Jn+tile[u.x][v.x];if(z>top)top=z,ai=i,bi=j;}}if(!ai&&!bi)J;R[b,l,x,lv]=J3[ai];R[c,h,y,rv]=second[bi];R rotation=[](E i,E j,E k){J(Qa[k]-Qa[j])*(Q1[j]-Q1[i])
-(Q1[k]-Q1[j])*(Qa[j]-Qa[i]);};ll dc=rotation(l,b,t)+rotation(t,c,h);if(Q.S+dc>Q2)J;E g=0,s=0;R Xy=[&](E u,E v,E i,E j){g+=Qx[a[i]][a[j]].J7-Qx[a[u]][a[v]].J7;s+=Qx[a[i]][a[j]].Jp-Qx[a[u]][a[v]].Jp;};Xy(t,t+1,b,c+1);if(ai){Xy(l,l+1,l,b+1);Xy(b,b+1,t,l+1);}if(bi){Xy(c,c+1,c,h+1);Xy(h,h+1,h,t+1);}E*p=Q.a.data()+1;if(ai)rotate(p+l,p+b,p+t);if(bi)rotate(p+t,p+c,p+h);Q.S+=dc;Q.Q9+=g;
Q.Jp+=s;Jl(l+1,h);++hits;
#ifdef TWIN_VERIFY
Jk K5=Q;K5.Xo();assert(K5.S==Q.S&&K5.Q9==Q.Q9&&K5.Jp==Q.Jp);F(E i=1;i<=n;++i){E u=a[i];assert(lo[u]<=i&&hi[u]>=i&&Jr[u]==i);F(E v:Z7[u])assert(Jr[v]<i);}
#endif
K1(Q);}Qp W1(G Y){Q=Ql;Jl(1,n);F(E i=0;i<32768;++i)jit[i]=Q6(-log(-log((i+.5)/32768.)));Qr();Qq combine=Qt::Jc.Z()>.15*n;if(combine)Jy::J4(Q.Q9);E circuit=0;E spread=0;F(E i=1;i<=n;++i)spread+=hi[i]-lo[i];U G openness=spread/G(n*n);G Qg=Q3(),Xc=0;hits=0;E X0=0;F(G now=Qg;now<Y;now=Q3()){G t=(now-Qg)/(Y-Qg);
if(abs(ref-Q.Q9)>.009*V(1,Q.Q9))Qr();if(X0>=4096){G Xe=(.28+.20*openness)*exp(-3.8*t);Xc=J1(Xc*.975+J1(log(Xe*X0/(hits+.1))*.11,-.11,.11),-1.3,1.);hits=X0=0;}Qw=Q6(12.5*exp(-1.9*t+Xc));F(E q=0;q<128;++q){E j=1+T(n-1),v=T(20);E r=v<5?5:v<11?11:v<16?22:v<19?40:85;draw(j,r,v>=16&&T(2)?5:r);}X0+=128;if(combine){if((++circuit&511)==0)Jy::J4(Q.Q9);
G J0=J1(Qw/(.001*ref*J6),.025,.62);F(E s=0;s<8;++s){E h=Jy::Zw(0,n);E v=T(12),Q8=v<4?-1-T(4):v<6?19:9;G heat=J0*1.4;G J2=.70+.03*T(11);Jy::Zo(h,3+E(8*t),Q8,J2,.03+.14*heat,heat,0);}}}}}Qk Jy{Qp warm(G Y){Q=Ql;Jl(1,n);Za[0].edit={};J4(Q.Q9);G Qb=Q3(),Kl=0.;E moved=0,done=0;Ja(Q3()<Y){Jk X5=Q;
if(abs(Q.Q9-Ql.Q9)>.008*Q.Q9||!T(8))J4(Q.Q9);F(E i=0;i<768;i+=8){G t=(Q3()-Qb)/(Y-Qb);if(t>=1)Qm;if(done>=256){G goal=(.58-.13*t)*exp(-2.75*t*t);G observed=(moved+.1)/done;Kl=J1(.95*Kl+J1(log(goal/observed)*.28,-.22,.22),-.8,1.2);done=moved=0;}G Qw=.36*exp(-1.93*t+Kl);F(E j=0;j<8;++j){E h=Zw(0,n);E r=Zo(h,5+E(14*t),0,.70+.03*T(11),
.035+.16*Qw,Qw,0);moved+=r>0;++done;}}slice::join(X5,Q);}}}Qp optimizeRoute(){G Qg=Q3(),J8=X2-Qg;if(J8<0.12)J;Q7::priceArcs();Qt::solve(Qc,76,Qg+0.080*J8);Qt::solve(Jg,76,Qg+0.160*J8);G freedom=G(Q7::Wi)/n/(n-1);G open=J1((freedom-0.40)/0.54,0.0,1.0);Qg=Q3();J8=X2-Qg;if(J8<=0)J;
R Y=[&](G f){J Qg+J8*f;};R policy=Jy::schedule();G routeEnd=0.81-open*0.07;Qq tight=Ql.S>.984*Q2||Qy.S>.96*Q2;G mix=(tight?.58:policy.pivotShare)*routeEnd;G Jq=Y(mix);Q=Ql;R Wg=[]{Jk trajectory=Q;bandDP(Ql,5,Qc);Q=trajectory;};E Wj=0;F(E i=1;i<=n;++i)Wj+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;Qq broad=open>.85&&Qt::Jc.Z()>.55*n;
Jy::lens::Wa=broad&&!policy.bridgeWidth;if(broad&&Qt::Jc.Z()>.75*n&&unrestricted&&!tight&&!Wj&&n>=96&&n*costScale<=11.5*J6){Jy::warm(Y(.3182));Jy::orbit(X2,0);J;}if(!tight&&!Wj)twin::W1(Jq);Ji{X8::W1(Y(0.49*mix),0,Qg,Jq);Wg();X8::W1(Y(0.81*mix),1,Qg,Jq);Wg();X8::W1(Jq,2,Qg,Jq);}E Q5=policy.bridgeWidth;
if(tight){flex=Jg;Jy::tide(Y(.956),Q5);flex=Qc;}Ji if(Wj||Qt::Jc.Z()<=.15*n){if(broad||Q5)Jy::campaign(Y(routeEnd),Q5);Ji Jy::streamSearch(Y(routeEnd),Q5);}if(!tight)Jy::orbit(Y(Q5?.876:.948),Q5);slot13::tail(X2);}Qp solve(){if(n<=10){enumerate(1,0,0,fixedCost,accumulate(Qr+1,Qr+n+1,0LL));J;}X2=X(4.20,0.40+0.034*n);Xr=G(Q2);prepare();
F(E mode=0;mode<5;++mode)
F(Qq Jz:{Qc,Jg})construct(Jz,mode);Qq fixed=Jg;F(E x=1;x<=n;++x)if(lo[x]<hi[x])fixed=Qc;if(fixed)J;if(Ql.S>Q2&&n<=20)minimumCost();if(Ql.S>Q2)bandDP(Qy,5,Jg);F(E W1=0;Ql.S>Q2&&Q3()<X2;++W1){anneal(Qy,X(X2,Q3()+0.20),costScale*(W1%2?9:2),0,Jg);if(Ql.S>Q2)bandDP(Qy,6,Jg);if(Ql.S>Q2)rescue13::W1(W1,X2);}if(Ql.S>Q2)J;
Jk fallback=Ql;optimizeRoute();Ql.Xo();if(Ql.S>Q2||!rescue13::valid(Ql)||Ql.Qh()<fallback.Qh())
Ql=fallback;}E main(){readInput();solve();U R&ans=Ql.S<=Q2?Ql:Qy;F (E i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');J 0;}
