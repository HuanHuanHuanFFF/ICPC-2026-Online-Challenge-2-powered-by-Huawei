// CF2291A | https://codeforces.com/contest/2291/problem/A | v19_1
#include <bits/stdc++.h>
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
#define Q0 int
#define Q1 double
#define Q2 return
#define Q3 for
#define Q4 continue
#define Q5 const
#define Q6 budget
#define Q7 auto
#define Q8 sumPrice
#define Q9 until
#define Qa width
#define Qb credit
#define Qc elapsed
#define Qd cost
#define Qe globalSearch
#define Qf radius
#define Qg float
#define Qh sumLen
#define Qi quality
#define Qj false
#define Qk size
#define Ql vector
#define Qm left
#define Qn start
#define Qo right
#define Qp value
#define Qq begin
#define Qr best
#define Qs last
#define Qt remaining
#define Qu break
#define Qv struct
#define Qw cur
#define Qx namespace
#define Qy count
#define Qz void
#define J0 bool
#define J1 price
#define J2 penalty
#define J3 inline
#define J4 slots
#define J5 cheapest
#define J6 chainPath
#define J7 rnd
#define J8 edge
#define J9 first
#define Ja step
#define Jb max
#define Jc gain
#define Jd span
#define Je slack
#define Jf Mask
#define Jg min
#define Jh priority
#define Ji rank
#define Jj take
#define Jk while
#define Jl chains
#define Jm degree
#define Jn live
#define Jo true
#define Jp edgeScale
#define Jq discount
#define Jr else
#define Js reverseOrder
#define Jt score
#define Ju template
#define Jv risk
#define Jw temp
#define Jx Route
#define Jy constexpr
#define Jz prefix
#define X0 end
#define X1 keep
#define X2 owner
#define X3 pos
#define X4 temperature
#define X5 chosen
#define X6 clamp
#define X7 rev
#define X8 loss
#define X9 refresh
#define Xa samples
#define Xb push_back
#define Xc finish
#define Xd forced
#define Xe next
#define Xf uint64_t
#define Xg pivot
#define Xh Change
#define Xi gumbel
#define Xj offset
#define Xk target
#define Xl used
#define Xm pairCost
#define Xn possible
#define Xo test
#define Xp timeLimit
#define Xq choices
#define Xr defect
#define Xs high
#define Xt matched
#define Xu measure
#define Xv outsidePrice
#define Xw parent
#define Xx pool
#define Xy priceEdges
#define Xz softBudget
#define Z0 Visit
#define Z1 close
Qv AssignmentDual{std::Ql<Q1>u,v;};Ju<class Cost>
std::pair<Q1,std::Ql<Q0>>minAssignment(Q0 Qk,Cost Qd,AssignmentDual*dual=nullptr){Q5 Q1 inf=std::numeric_limits<Q1>::infinity();Q5 Q0 root=Qk;std::Ql<Q1>u(Qk+1),v(Qk+1),dist(Qk);std::Ql<Q0>row(Qk+1,-1),from(Qk);std::Ql<char>Xl(Qk+1);Q3(Q0 i=0;i<Qk;++i){row[root]=i;Q0 j=root;std::fill(dist.Qq(),dist.X0(),inf);std::fill(Xl.Qq(),Xl.X0(),Qj);do{Q0 x=row[j],to=-1;Q1 Ja=inf;Xl[j]=Jo;
Q3(Q0 y=0;y<Qk;++y)if(!Xl[y]){Q1 d=Qd(x,y)-u[x]-v[y];if(d<dist[y])dist[y]=d,from[y]=j;if(dist[y]<Ja)Ja=dist[y],to=y;}if (to == -1) throw std::runtime_error("no matching");Q3(Q0 y=0;y<=root;++y){if(Xl[y])u[row[y]]+=Ja,v[y]-=Ja;Jr dist[y]-=Ja;}j=to;}Jk(row[j]!=-1);Jk(j!=root){row[j]=row[from[j]];j=from[j];}}row.pop_back();Q1 Qp=-v[root];if(dual){u.pop_back();v.pop_back();*dual={std::move(u),std::move(v)};}Q2{Qp,std::move(row)};}
Qx Qe{Q1 X8[N][N],charge[N][N],Xi[16384];Q0 numArcs;Xf fingerprint[N];Qz priceArcs(){Ql<Q0>ids(n);iota(ids.Qq(),ids.X0(),1);sort(ids.Qq(),ids.X0(),[](Q0 x,Q0 y){Q2 len[x]*J1[y]<len[y]*J1[x];});ll L[N]{},P[N]{},atHome[N]{};Q3(Q0 k=1;k<=n;++k){Q0 x=ids[k-1];L[k]=L[k-1]+len[x];P[k]=P[k-1]+J1[x];}Q7 cut=[&](Q0 x,Q0 k){Q2 J1[x]*L[k]+len[x]*(P[n]-P[k]);};Xf key=3141592653ULL;Q3(Q0 x=1;x<=n;++x){
atHome[ids[x-1]]=cut(ids[x-1],x);numArcs+=Q0(goodNext[x].Qk());key+=0x9e3779b97f4a7c15ULL;Xf h=(key^(key>>30))*0xbf58476d1ce4e5b9ULL;h=(h^(h>>27))*0x94d049bb133111ebULL;fingerprint[x]=h^(h>>31);}Q1 factor=0.25*sqrt(Q1(numArcs)/n/(n-1))/Q6;Q1 D=0.55*Qr.Qi+0.45*(qsum+90000.0*(n-1));Q3(Q0 x=0;x<=n;++x)fill(X8[x],X8[x]+n+1,INF);Q3(Q0 x=1;x<=n;++x){if(lo[x]==1)X8[0][x]=charge[0][x]=factor*(cut(x,0)-atHome[x]);
if(hi[x]==n)X8[x][0]=charge[x][0]=factor*(cut(x,n)-atHome[x]);Q3(Q0 y:goodNext[x]){ll o=len[x]+len[y],p=J1[x]+J1[y];Q0 Qm=0,Qo=n;Jk(Qm<Qo){Q0 mid=(Qm+Qo)>>1,z=ids[mid];if(len[z]*p<o*J1[z])Qm=mid+1;Jr Qo=mid;}ll direct=Jb(0LL,len[x]*J1[y]-len[y]*J1[x]);ll diff=cut(x,Qm)-atHome[x]+cut(y,Qm)-atHome[y];charge[x][y]=factor*(2*direct+diff);X8[x][y]=charge[x][y]+2e-6*J8[x][y].Jv-J8[x][y].Jc/D;}}AssignmentDual dual;
minAssignment(n+1,[&](Q0 x,Q0 y){Q2 X8[x][y];},&dual);Q3(Q0 x=0;x<=n;++x)
Q3(Q0 y=0;y<=n;++y)
X8[x][y]-=dual.u[x]+dual.v[y];Q7 weight=[&](Q0 x,Q0 y){Q2 X8[x][y]+0.30*(2e-6*J8[x][y].Jv-J8[x][y].Jc/D);};Q3(Q0 x=1;x<=n;++x){sort(goodNext[x].Qq(),goodNext[x].X0(),[&](Q0 u,Q0 v){Q2 weight(x,u)<weight(x,v);});sort(goodPrev[x].Qq(),goodPrev[x].X0(),[&](Q0 u,Q0 v){Q2 weight(u,x)<weight(v,x);});}Q3(Q0 i=0;i<16384;++i)Xi[i]=-log(noise[i]);}Qz relocate(Q1 Jw,Q1 J2){Q7&a=Qw.a;Q0 l=1+J7(n),Qk=1;
Q0 kind=J7(10);if(kind<4)Qk+=J7(kind<2?4:13);if(kind==4&&l>1){Q5 Q7&v=goodNext[a[l-1]];if(!v.empty()){Q0 y=X3[v[J7(Jg(12,Q0(v.Qk())))]];if(y>l&&y-l<=45)Qk=y-l;}}if(kind>=7){Q3(Q0 i=0;i<3;++i){Q0 y=1+J7(n);if(X8[a[y-1]][a[y]]+X8[a[y]][a[y+1]]
>X8[a[l-1]][a[l]]+X8[a[l]][a[l+1]])l=y;}}Q0 r=Jg(n,l+Qk-1);Qk=r-l+1;Q0 Qm=1-l,Qo=n-r;Q3(Q0 k=l;k<=r;++k){Qm=Jb(Qm,lo[a[k]]-k);Qo=Jg(Qo,hi[a[k]]-k);}if(!Qm&&!Qo)Q2;ll o=Qh[r]-Qh[l-1],p=Q8[r]-Q8[l-1];Q1 invQ=1.0/Jb(1,Qw.Qi);Q7 w=[&](Q0 u,Q0 v){Q2 J8[u][v].Jc*invQ-J8[u][v].Jv*2e-6;};Q1 common=w(a[l-1],a[r+1])-w(a[l-1],a[l])-w(a[r],a[r+1]);Q1 top=Jw*Xi[J7(16384)];Q0 gap=l-1;
Q7 Xo=[&](Q0 i,ll dc){if(J2<0&&Qw.Qd+dc>Q6)Q2;Q0 x=a[i],y=a[i+1];Q1 z=common+w(x,a[l])+w(a[r],y)-w(x,y)-dc/Xz;if(J2>0)
z-=J2*(Jb(0LL,Qw.Qd+dc-Q6)-Jb(0LL,Qw.Qd-Q6))/Xz;z+=Jw*Xi[J7(16384)];if(z>top)top=z,gap=i;};Q3(Q0 i=r+1;i<=r+Qo;++i){if(i-Qk<lo[a[i]])Qu;J0 blocked=Qj;Q3(Q0 x:pred[a[i]])if(l<=X3[x]&&X3[x]<=r){blocked=Jo;Qu;}if(blocked)Qu;Xo(i,(Qh[i]-Qh[r])*p-(Q8[i]-Q8[r])*o);}Q3(Q0 i=l-1;i>=l+Qm;--i){if(i+Qk>hi[a[i]])Qu;J0 blocked=Qj;
Q3(Q0 x:succ[a[i]])if(l<=X3[x]&&X3[x]<=r){blocked=Jo;Qu;}if(blocked)Qu;Xo(i-1,(Q8[l-1]-Q8[i-1])*o-(Qh[l-1]-Qh[i-1])*p);}if(gap<l-1)exchangeBlocks(gap+1,l-1,l,r,INF,J2,Qj);if(gap>r)exchangeBlocks(l,r,r+1,gap,INF,J2,Qj);}}Qx Xg{Qz sample(Q0 j,Q0 Qf,Q1 Jw,Q1 J2){Q5 Q7&a=Qw.a;Q0 u=a[j],v=a[j+1];if(hi[u]==j||lo[v]==j+1)Q2;Q1 q=1.0/Jb(1,Qw.Qi);Q5 Q1 rate=1.0/Xz;
Q7 w=[&](Q0 x,Q0 y){Q5 Q7&e=J8[x][y];Q2 e.Jc*q-e.Jv*2e-6;};Q1 top=w(u,v)+Jw*Qe::Xi[J7(16384)];Q0 Qm=0,Qo=0;Q0 Qs=Jg(n,j+Qf);Q1 bonus[N];Q5 ll free=Q6-Qw.Qd;Q3(Q0 l=j,stop=Jb(1,j-Qf+1);l>=stop;--l){Q0 x=a[l];Qs=Jg(Qs,j+hi[x]-l);Q3(Q0 y:succ[x])if(X3[y]>j)Qs=Jg(Qs,X3[y]-1);if(Qs==j||l<lo[v])Qu;ll o=Qh[j]-Qh[l-1],p=Q8[j]-Q8[l-1];
Q1 shift=w(a[l-1],v)-w(a[l-1],x);Q3(Q0 r=j+1;r<=Qs;++r){Q0 y=a[r];if(r-(j-l+1)<lo[y]){Qs=r-1;Qu;}if(l==j)bonus[r]=w(u,a[r+1])-w(y,a[r+1]);ll dc=(Qh[r]-Qh[j])*p-(Q8[r]-Q8[j])*o;if(dc>free&&J2<0)Q4;Q1 z=shift+bonus[r]+w(y,x)-dc*rate;if(J2>0&&(free<0||dc>free))
z-=J2*rate*(Jb(0LL,dc-free)-Jb(0LL,-free));z+=Jw*Qe::Xi[J7(16384)];if(z>top)top=z,Qm=l,Qo=r;}}if(Qm)exchangeBlocks(Qm,j,j+1,Qo,INF,J2,Qj);}Qz run(Q1 Q9,Q0 phase,Q1 Qn,Q1 X0){X9(1,n);static Q1 Xj;static Q0 Xa;if(!phase){moved=Xa=0;Xj=0;}Q0 freq=3+Jg(11,Qe::numArcs/(n*30));Q1 Qq=Qc();Q3(Q1 t=Qq;t<Q9;t=Qc()){
Q1 progress=(t-Qq)/(Q9-Qq);Q1 J2=(progress>0.86||phase==2)?-1:8+12*phase;Q1 t0=(t-Qn)/(X0-Qn);if(Xa>=12288){Q1 Xk=0.055*exp(-4.4*t0);Q1 measured=(moved+1.0)/Xa;Q1 Ja=X6(0.14*log(Xk/measured),-0.11,0.11);Xj=X6(Xj*0.965+Ja,-0.60,0.69);Xa=moved=0;}static Q5 J0 active=Qr.Qd>0.984*Q6||J5.Qd>0.96*Q6;if(active){static Q0 tick;
static Q1 pressure=X6(0.08*Q6/Jb(1LL,Q6-J5.Qd),1.,128.);if(t0<0.84){if((tick++&3)==0){Q1 distance=(Qw.Qd-Q6)/Q1(Jb(1LL,Q6-J5.Qd));pressure=X6(pressure*exp(X6(0.42*distance,-0.12,0.12)),1.,512.);savedPressure=pressure;Xz=Q6/pressure;}J2=0.35;}Jr{Xz=Q1(Q6);J2=-1;if(Qw.Qd>Q6){Qw=Qr;X9(1,n);}}}if(!active&&J2<0&&Qw.Qd>Q6){Qw=Qr;X9(1,n);}
Xa+=256;Q1 Jw=Jp*0.52*exp(Xj-1.65*t0-3.8*Jb(0.0,t0-0.89));Q3(Q0 i=0;i<256;++i){if(!J7(freq)){Q0 j=1+J7(n-1);Q0 v=J7(12);Q0 r=v==0?64:v<5?26:11;sample(j,r,Jw,J2);}Jr if(!J7(12))Qe::relocate(Jw,J2);Jr propose(Jw,J2,Qj);}}}}Qx slice{Qv Node{short x,l,r,via;ll fee;Q1 val;};Node line[N][2*N];Q0 Qs[N];Qz join(Q5 Jx&A,Q5 Jx&B){if(A.a==B.a)Q2;Q0 pos0[N];Q3(Q0 i=1;i<=n;++i){
Q0 x=A.a[i];pos0[x]=i;line[i][Qs[i]=0]={short(x),0,0,0,0,0};}Q3(Q0 i=1;i<=n;++i){Q0 t=B.a[i];Q3(Q0 j=pos0[t]-1;j>=i;--j){Q7 a=line[j][Qs[j]],b=line[j+1][Qs[j+1]];Q0 u=a.x;++a.r;++b.l;a.fee+=len[t]*J1[u]-len[u]*J1[t];a.x=t;b.x=u;pos0[u]=j+1;line[j][++Qs[j]]=a;line[j+1][++Qs[j+1]]=b;}}Q1 scale=1./Jb(1,A.Qi),rate=1./Q6;Q3(Q0 i=1;i<=n;++i){Q0 l=0;Q3(Q0 j=0;j<=Qs[i];++j){Q7&b=line[i][j];b.val=-INF;if(lo[b.x]>i||hi[b.x]<i)Q4;
Jk(l<=Qs[i-1]&&line[i-1][l].r<b.l)++l;Q3(Q0 k=l;k<=Qs[i-1]&&line[i-1][k].r==b.l;++k){Q7&a=line[i-1][k];Edge e=J8[a.x][b.x];Q1 z=a.val+scale*e.Jc-2.e-6*e.Jv;if(z>b.val)b.val=z,b.via=k;}b.val-=b.fee*rate;}}Q0 j=0;Q3(Q0 k=1;k<=Qs[n];++k)if(line[n][k].val>line[n][j].val)j=k;Jx s;Q3(Q0 i=n;i;--i){Q7&p=line[i][j];s.a[i]=p.x;j=p.via;}s.Xu();record(s);}}Qx Xr{Qv Arc{Qg Qp,Qb;};Arc tab[N][N];Q1 unitCost;
Qg rolls[16384];Qz Xy(Q0 Qi){unsigned u0=233;Q3(Q0 i=0;i<16384;++i){u0=u0*1664525+1013904223;rolls[i]=Qg(Qe::Xi[u0>>18]);}unitCost=1.0/(Q6*Jp);Q1 u=1.0/(Jb(1,Qi)*Jp),v=2e-6/Jp;Qg row[N],col[N];fill(row,row+n+1,-1e30f);fill(col,col+n+1,-1e30f);Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y){if(Qe::X8[x][y]>1e20){tab[x][y]={-1e12f,1e12f};Q4;}
Qg z=Qg(J8[x][y].Jc*u-J8[x][y].Jv*v);tab[x][y].Qp=z;row[x]=Jb(row[x],z);col[y]=Jb(col[y],z);}Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y){if(Qe::X8[x][y]>1e20)Q4;Qg regret=(row[x]+col[y])*0.5f-tab[x][y].Qp;Qg dual=Qg(Qe::X8[x][y]/Jp);tab[x][y].Qb=Jb(0.0f,0.75f*regret+0.25f*Jg(dual,regret+0.7f));}}Q0 hintOutside[2][N];Ju<J0 X7,class Z0>
J3 Qz outside(Q0 h,Q0 Qf,Z0&visit){Jy Q0 Ja=X7?-1:1;Q5 Q7&a=Qw.a;Q5 Q0 space=X7?h:n-h;Q0 thin=abs(Qf);Q0 extent=Qf<0?space:Qf;Q0 Xs=Jg(space-1,extent),room=extent,seen=1;Q0 cap[N];Q7&hint=hintOutside[X7];Q3(Q0 d=1;d<=Xs;++d){Q0 j=h+Ja*d,t=j+Q0(X7),x=a[t];room=Jg(room,X7?t-lo[x]:hi[x]-t);if(!room)Qu;if(d>=seen){Q0 y=a[t+Ja];if(X7?hi[y]<h:lo[y]>h+1)Q4;Q0 z=hint[y];
if(z&&(X7?X3[z]<=h:X3[z]>h))Q4;Q3(Q0 k:(X7?succ[y]:pred[y]))
if(X7?X3[k]<=h:X3[k]>h){hint[y]=k;goto reject;}}Jr if(cap[d+1]<d)Q4;{Q7 row=visit.line(X7?j:h,X7?h:j,Qj);row(j+Ja);Q0 Qs=Jg(room,space-d);if(d>thin)Qs=Jg(Qs,thin);Q3(Q0 k=2;k<=Qs;++k){Q0 i=d+k,f=j+Ja*k;if(i>seen){Q0 s=f+Q0(X7),y=a[s];Q0 limit=X7?hi[y]-s:s-lo[y];Q3(Q0 w:(X7?succ[y]:pred[y])){Q0 b=X7?h-X3[w]:X3[w]-h-1;if(b>=0)limit=Jg(limit,b);}cap[i]=limit;seen=i;}if(cap[i]<d)Qu;row(f);}}reject:;}}Ju<class Z0>
J3 Qz neighbors(Q0 h,Q0 Qf,Z0&visit){outside<Qj>(h,Qf,visit);outside<Jo>(h,Qf,visit);Q5 Q7&a=Qw.a;Q0 thin=abs(Qf);if(Qf<0)Qf=n;Q0 X0=Jg(n,h+Qf);Q3(Q0 p=h-1;p>=Jb(0,h-Qf)&&X0>h;--p){if(h-p>thin)X0=Jg(X0,h+thin);Q0 x=a[p+1];X0=Jg(X0,h+hi[x]-p-1);Q3(Q0 y:succ[x])if(X3[y]>h)X0=Jg(X0,X3[y]-1);Q7 row=visit.line(p,h,Qj);Q3(Q0 r=h+1;r<=X0;++r){if(r-(h-p)<lo[a[r]]){X0=r-1;Qu;}row(r);}}}
Qx lens{Q0 style;J3 J0 legal(Q0 p,Q0 q,Q0 r){Q5 Q7&a=Qw.a;if(unrestricted){if(q-p<=r-q){Q3(Q0 i=q;i>p;--i)
Q3(Q0 y:succ[a[i]])if(X3[y]>q&&X3[y]<=r)Q2 Qj;}Jr{Q3(Q0 i=q+1;i<=r;++i)
Q3(Q0 y:pred[a[i]])if(X3[y]>p&&X3[y]<=q)Q2 Qj;}Q2 Jo;}if(hi[a[q]]<r||lo[a[q+1]]>p+1)Q2 Qj;Q3(Q0 i=q;i>p;--i){Q0 x=a[i];if(i+r-q>hi[x])Q2 Qj;if(q-p<=r-q)Q3(Q0 y:succ[x])if(X3[y]>q&&X3[y]<=r)Q2 Qj;}Q3(Q0 i=q+1;i<=r;++i){Q0 x=a[i];if(i-q+p<lo[x])Q2 Qj;if(q-p>r-q)Q3(Q0 y:pred[x])if(X3[y]>p&&X3[y]<=q)Q2 Qj;}Q2 Jo;}Ju<class Z0>
J3 Qz complete(Q0 u,Q0 v,Q0 b,Z0&Jj){if(u<v){Q3(Q0 i=v+1;i<=Jg(n,v+b);++i)Jj(i);Q3(Q0 i=u-1;i>=Jb(0,u-b);--i)Jj(i);}Jr if(u>v){Q0 stop=Jg(u-1,v+b);Q3(Q0 i=v+1;i<=stop;++i)Jj(i);Q3(Q0 i=Jb(stop+1,u-b);i<u;++i)Jj(i);}}}Qv Move{Q1 Ji=-INF;Q0 p=0,q=0,r=0,h=0,gap=0;Q1 plain=0;J0 apply()Q5{if(gap)Q2 exchangeBlocks(p+1,q,q+gap+1,r,INF,flex?0:-1,Qj);Q7&a=Qw.a;Q7 swapHead=[&](Q0 i,Q0 j){
Q7 u=J8[a[i]][a[i+1]],v=J8[a[i]][a[j+1]];Qw.Jv+=v.Jv-u.Jv;Qw.Qi+=v.Jc-u.Jc;};Qw.Qd+=(Qh[r]-Qh[q])*(Q8[q]-Q8[p])
-(Qh[q]-Qh[p])*(Q8[r]-Q8[q]);swapHead(p,q);swapHead(q,r);swapHead(r,p);Q0 Jw[N];Q0*b=copy(a.Qq()+q+1,a.Qq()+r+1,Jw);copy(a.Qq()+p+1,a.Qq()+q+1,b);ll u=Qh[p],v=Q8[p];Q3(Q0 i=p+1;i<=r;++i){Q0 x=Jw[i-p-1];a[i]=x;X3[x]=i;Qh[i]=u+=len[x];Q8[i]=v+=J1[x];}
#ifdef VERIFY_13
Jx check=Qw;check.Xu();if(check.Qi!=Qw.Qi||check.Jv!=Qw.Jv||check.Qd!=Qw.Qd||(!flex&&Qw.Qd>Q6))abort();Q3(Q0 i=1;i<=n;++i){Q0 x=a[i];if(X3[x]!=i||lo[x]>i||hi[x]<i)abort();Q3(Q0 w:pred[x])if(X3[w]>=i)abort();}
#endif
record(Qw);Q2 Jo;}};Qv Selector{Q1 Jq,X4,Jz;Move Xe,Z1;Move branch[4]{};unsigned cursor=unsigned(J7(16384));J3 Qz X1(Move e){Q0 i=3;Jk(i>0&&e.Ji>branch[i-1].Ji){branch[i]=branch[i-1];--i;}branch[i]=e;Xe.Ji=Jb(Xe.Ji,branch[3].Ji);}__attribute__((always_inline))J3 Qz submit(Q0 p,Q0 q,Q0 r,Q1 Jc,Q1 Jh,Q0 h,J0 filter){if(filter&&!lens::legal(p,q,r))Q2;
if(Jc>Z1.Ji)Z1={Jc,p,q,r,0};if(Jh>Xe.Ji)X1({Jh,p,q,r,h,0,Jc});}__attribute__((noinline))
Qz finalist(Q0 u,Q0 v,Q0 t,Q1 Jc,Q1 Jh,J0 Xo){Q0 p,q,r;if(u>v)p=v,q=t,r=u;Jr if(t<u)p=t,q=u,r=v;Jr p=u,q=v,r=t;Q5 Q7&a=Qw.a;Qg A=tab[a[p]][a[q+1]].Qb,B=tab[a[r]][a[p+1]].Qb,C=tab[a[q]][a[r+1]].Qb;Qg Xs=Jb({A,B,C});if(Jg({A,B,C})<0){if(Jc<=Jb(Z1.Ji,1e-6)||Xs<0)Q2;Jh=-INF;}Q0 h=Xs==A?p:Xs==B?p+r-q:r;submit(p,q,r,Jc,Jh,h,Xo);}Qv Sweep{Selector&sel;Q0 u,v,i,y;ll dL,dP,constant;
Q1 base;Qg Qb;J0 Xo;__attribute__((always_inline))J3 Qz operator()(Q0 t)Q5{Q5 Q7&a=Qw.a;ll dc=dP*Qh[t]-dL*Q8[t]+constant;if(!flex&&dc>Q6-Qw.Qd)Q2;Q0 x=a[t],j=a[t+1];Arc b=tab[y][j],c=tab[x][i];Q1 Jc=base-dc*unitCost+b.Qp+(c.Qp-tab[x][j].Qp);Q1 Jh=Jc+sel.Jq*Jb(Qb,Jb(b.Qb,c.Qb))
+sel.X4*rolls[(sel.cursor++)&16383];if(__builtin_expect((Jc>sel.Z1.Ji)|(Jh>sel.Xe.Ji),Qj))
sel.finalist(u,v,t,Jc,Jh,Xo);}};__attribute__((always_inline))J3 Sweep line(Q0 u,Q0 v,J0 Xo){Q5 Q7&a=Qw.a;Q0 x=a[u],i=a[u+1],y=a[v],j=a[v+1];ll dL=Qh[v]-Qh[u],dP=Q8[v]-Q8[u];Arc e=tab[x][j];Q2{*this,u,v,i,y,dL,dP,dL*Q8[u]-dP*Qh[u],Jz+(e.Qp-tab[x][i].Qp)-tab[y][j].Qp,e.Qb,Xo};}J3 Qz operator()(Q0 p,Q0 q,Q0 r,Q0 s){Q5 Q7&a=Qw.a;
ll la=Qh[q]-Qh[p],lb=Qh[s]-Qh[r],lm=Qh[r]-Qh[q];ll pa=Q8[q]-Q8[p],pb=Q8[s]-Q8[r],pm=Q8[r]-Q8[q];ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;if(!flex&&dc>Q6-Qw.Qd)Q2;Q0 x=a[p],y=a[q],z=a[r],w=a[s];Q0 i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];Arc b=tab[x][k],c=tab[w][j],d=tab[z][i],e=tab[y][m];Q1 Jc=Jz-dc*unitCost+(b.Qp-tab[x][i].Qp)
+(c.Qp-tab[w][m].Qp)+(d.Qp-tab[z][k].Qp)
+(e.Qp-tab[y][j].Qp);J0 taboo=Jg({b.Qb,c.Qb,d.Qb,e.Qb})<0;if(Jc>Z1.Ji&&(!taboo||(Jc>1e-6&&
Jb({b.Qb,c.Qb,d.Qb,e.Qb})>=0)))
Z1={Jc,p,q,s,0,r-q};if(taboo)Q2;Qg Qb=Jb({b.Qb,c.Qb,d.Qb,e.Qb});Q1 Jh=Jc+Jq*Qb+X4*Qe::Xi[J7(16384)];if(Jh>Xe.Ji){Q0 h=Qb==b.Qb?p:Qb==c.Qb?p+s-r:Qb==d.Qb?p+s-q:s;X1({Jh,p,q,s,h,r-q,Jc});}}};Ju<class Z0>
J3 Qz bridges(Q0 h,Q0 Qf,Q0 Qa,Z0&visit){Q5 Q7&a=Qw.a;Q3(Q0 d=1;d<=Qa;++d)Q3(Q0 u:{h,h-d}){if(u<0||u+d>n)Q4;Q0 Qm=Jb(0,u-Qf),Qo=Jg(n-d,u+Qf);Q3(Q0 i=u+1;i<=u+d;++i){Q0 x=a[i];Qm=Jb(Qm,u+lo[x]-i);Qo=Jg(Qo,u+hi[x]-i);Q3(Q0 y:pred[x])if(X3[y]<=u)Qm=Jb(Qm,X3[y]);Q3(Q0 y:succ[x])if(X3[y]>u+d)Qo=Jg(Qo,X3[y]-d-1);}Q3(Q0 v=Qm;v<=u-d-1;++v){J0 ok=Jo;Q3(Q0 i=v+1;i<=v+d&&ok;++i){
Q0 x=a[i];if(hi[x]<i+u-v)ok=Qj;Jr Q3(Q0 y:succ[x])if(X3[y]>v+d&&X3[y]<=u){ok=Qj;Qu;}}if(ok)visit(v,v+d,u,u+d);}Q3(Q0 v=u+d+1;v<=Qo;++v){J0 ok=Jo;Q3(Q0 i=v+1;i<=v+d&&ok;++i){Q0 x=a[i];if(lo[x]>i+u-v)ok=Qj;Jr Q3(Q0 y:pred[x])if(X3[y]>u+d&&X3[y]<=v){ok=Qj;Qu;}}if(ok)visit(u,u+d,v,v+d);}}}Ju<class Z0>
J3 Qz others(Q0 h,Q0 Qf,Q0 Qa,Z0&visit){if(Qf<0)Qf=n;if(Qa>0)bridges(h,Qf,Qa,visit);}Qv Removed{Arc*J8;Qg Qb;};Qv Schedule{Q1 pivotShare;Q0 bridgeWidth;};Ju<J0 X7>
J3 Q0 selectPorts(Q0 Xg,Q0 Jm,Q0*list){Q5 Q7&a=Qw.a;Q0 x=X7?a[Xg+1]:a[Xg],z=X7?a[Xg]:a[Xg+1];Q5 Q7&cand=X7?goodPrev[x]:goodNext[x];Qg Qd[16];Q0 k=0;Q0 c=0;Q0 half=0;Jy Q0 nlook=18;Q3(Q0 y:cand){if(y==z)Q4;if(++c>nlook)Qu;Q0 q=X3[y]-Q0(!X7),old=X7?a[q+1]:a[q];Q7 link=X7?tab[y][x]:tab[x][y];Q7 current=X7?tab[y][old]:tab[old][y];if(link.Qb<0)Q4;Q0 shift=abs(Xg-q);
Qg key=current.Qb-link.Qb;key-=.0024f*shift;key+=.13f*Qg(Qe::Xi[J7(16384)]);if(k==Jm&&key<=Qd[k-1])Q4;Q0 j=Jg(k,Jm-1);Jk(j>half&&Qd[j-1]<key){Qd[j]=Qd[j-1];list[j]=list[j-1];--j;}list[j]=y;Qd[j]=key;k=Jg(Jm,k+1);}Q2 k;}Ju<class Z0>
Qz chase(Q0 u,Q0 v,Q0 Qa,Q0 quota,Z0&Jj){Q7 row=Jj.line(u,v,Jo);lens::complete(u,v,Qa,row);if(!quota)Q2;Q7&a=Qw.a;Q7 tryCut=[&](Q0 t){if(u<v){if(t>v+Qa)row(t);Jr if(t<u-Qa)row(t);}Jr if(v+Qa<t&&t<u-Qa)row(t);};Q0 Xl=0;Q3(Q0 z:goodNext[a[v]]){if(Xl++==quota)Qu;tryCut(X3[z]-1);}Xl=0;Q3(Q0 z:goodPrev[a[u+1]]){if(Xl++==quota)Qu;tryCut(X3[z]);}}Ju<class Z0>
Qz fillPorts(Q0 h,Z0&Jj,Q0 Jm,Q0 Qa,Q0 quota){Q0 t[16];Q0 k=selectPorts<Qj>(h,Jm,t);Q3(Q0 j=0;j<k;++j)chase(h,X3[t[j]]-1,Qa,quota,Jj);k=selectPorts<Jo>(h,Jm,t);Q3(Q0 j=0;j<k;++j)chase(X3[t[j]],h,Qa,quota,Jj);}Jy Q0 maxNodes=36;Qv Node{Jx s;Q0 Xw,depth,h;Move edit;};Qv Pending{Move m;Q0 from;};static Node tree[maxNodes];Ju<J0 tilted=Qj>
Q0 descend(Q0 h,Q0 limit,Q0 Qf,Q1 Jq,Q1 jitter,Q1 Jw,Q0 Qa,Q0 shift=0){Q0 style=lens::style;Pending Jn[4*maxNodes];Q0 Qy=0,l=n+1,r=0;Q1 initial=Qw.Qp(),cutoff=-Jw*noise[J7(16384)];tree[0].s=Qw;tree[0].depth=0;tree[0].h=h;Q0 tail=0;Move Xc;Q3(Q0 at=0;at<limit;++at){Q5 Node&node=tree[at];Q1 Jz=tilted?node.edit.plain:(Qw.Qp()-initial)/Jp;Removed history[4*maxNodes];Q0 Qk=0;
Q3(Q0 p=at;p;p=tree[p].Xw){Q5 Move&e=tree[p].edit;Q5 Q7&a=tree[tree[p].Xw].s.a;Q7 ban=[&](Q0 j){Arc&x=tab[a[j]][a[j+1]];history[Qk++]={&x,x.Qb};x.Qb=-1;};ban(e.p);ban(e.q);ban(e.r);if(e.gap)ban(e.q+e.gap);}Selector Jj{Jq,jitter,Jz,{},{}};Jj.Z1.Ji=Jb(cutoff,Xc.Ji);Jj.Xe.Ji=Jj.Z1.Ji-.3500000001;Q0 extent=Qf;if(at&&shift&&!J7(2))extent=Qf<0?(J7(2)?22:11):-1-J7(5);if(style==1){
neighbors(node.h,4,Jj);fillPorts(node.h,Jj,5,4,4);}Jr{if(!Qa&&extent>0&&at%4)extent=Jg(4,extent);neighbors(node.h,extent,Jj);if(Qa)others(node.h,extent,Qa,Jj);}Jk(Qk){Q7 x=history[--Qk];x.J8->Qb=x.Qb;}if(Jj.Z1.Ji>Xc.Ji){Xc=Jj.Z1;tail=at;}if(Xc.Ji>1e-6||at+1==limit)Qu;Q3(Q5 Move&e:Jj.branch){if(e.Ji<Jb(cutoff,Xc.Ji)-0.35)Qu;Jn[Qy++]={e,at};}if(!Qy)Qu;Q0 f=0;
Q3(Q0 j=1;j<Qy;++j)if(Jn[j].m.Ji>Jn[f].m.Ji)f=j;Q7[m,from]=Jn[f];Jn[f]=Jn[--Qy];if(m.Ji<Jb(cutoff,Xc.Ji)-0.35)Qu;if(from!=at){Qw=tree[from].s;X9(l,r);}if(!m.apply())Qu;l=Jg(l,m.p+1);r=Jb(r,m.r);tree[at+1]={Qw,from,tree[from].depth+1,m.h,m};}if(Xc.Ji>cutoff){Qw=tree[tail].s;X9(l,r);if(Xc.apply()){Q2 tree[tail].depth+1;}}Qw=tree[0].s;X9(l,r);Q2 0;}Qz campaign(Q1 Q9,Q0 Qa){
if(Qc()>=Q9)Q2;Qw=Qr;X9(1,n);Xy(Qw.Qi);Q1 Qq=Qc();Q3(Q1 t=Qq;t<Q9;t=Qc()){Q1 progress=(t-Qq)/(Q9-Qq);Q1 Jw=.43*exp(log(.052/.43)*progress);Q3(Q0 bat=0;bat<8;++bat){Q0 h=J7(n+1);Q0 tournament=J7(6);Q7 Qd=[](Q0 j){Q2 tab[Qw.a[j]][Qw.a[j+1]].Qb;};Q3(Q0 i=0;i<tournament;++i){Q0 p=J7(n+1);if(Qd(p)>Qd(h))h=p;}Q0 v=J7(12);Q0 Qf=v==0?51:v<5?22:11;
if(!Qa&&v<4)Qf=-1-J7(5);Q1 Jq=.70+.03*J7(11);Q1 jitter=.026+.019*J7(6)+Jw*.35;descend(h,12,Qf,Jq,.55*jitter,Jw,Qa);}}}Qv Lease{Arc*at;Arc saved;Q1 rent;Qz set(Q1 strength)Q5{at->Qp=saved.Qp-rent*strength;at->Qb=saved.Qb+rent*strength;}};Q0 choose(Q0 l,Q0 r){Q7 Jt=[](Q0 j){Q2 tab[Qw.a[j]][Qw.a[j+1]].Qb;};Q0 h=l+J7(r-l+1);Q3(Q0 k=J7(7);k;--k){Q0 p=l+J7(r-l+1);
if(Jt(p)>Jt(h))h=p;}Q2 h;}Qz tide(Q1 Q9,Q0 Qa){if(Qc()>=Q9)Q2;Qw=Qr;X9(1,n);Xy(Qw.Qi);tree[0].edit={};Q0 age[N]{},X2[N];iota(X2,X2+n+1,0);Q1 Qq=Qc();Lease old[N];Jk(Qc()<Q9){Q3(Q0 j=0;j<=n;++j){Q0 x=Qw.a[j],y=Qw.a[j+1];if(X2[x]!=y)X2[x]=y,age[x]=0;++age[x];Arc&e=tab[x][y];Q1 f=(.30+.23*J7(7))*X6(.70+.60*e.Qb,.6,1.9)*Jg(1.,.50+.25*age[x]);old[j]={&e,e,.18*f};}
Jx anchor=Qw;Q0 period=2*n;Q3(Q0 i=0;i<period;i+=8){Q1 now=Qc();if(now>=Q9)Qu;Q1 t=(now-Qq)/(Q9-Qq);Q1 Jw=.45*exp(log(.042/.45)*t);Q1 strength=Jb(0.,1-1.6*i/period)*(1.2-t);if(flex){Q1 drift=Q1(Qw.Qd-Q6)/Jb(1LL,Q6-J5.Qd);savedPressure=X6(savedPressure*exp(X6(.145*drift,-.045,.045)),1.,1024.);unitCost=savedPressure/(Q6*Jp);}Q3(Q0 j=0;j<=n;++j)old[j].set(strength);Q3(Q0 k=0;k<8;++k){
Q0 h=choose(0,n),v=J7(12);Q0 Qf=v==0?51:v<5?22:11;if(!Qa&&v<4)Qf=-1-J7(5);Q1 Jq=.70+.03*J7(11);Q1 jitter=.026+.019*J7(6)+Jw*.35;descend<Jo>(h,Q0(5+15*t),Qf,Jq,.55*jitter,Jw,Qa);}}if(!flex)slice::join(anchor,Qw);Q3(Q0 j=0;j<=n;++j)old[j].set(0);}}Qz rescale(Q0 style){static Qg a[N][N];Q1 row[N],col[N],mx[N];fill_n(row,n+1,1.);fill_n(col,n+1,1.);Q1 Jw=.125;Q1 inv=1./Jw;Q1 Qd=1.;
Q1 local=style?.0016:.0065;Q3(Q0 i=0;i<=n;++i){Q0 x=Qw.a[i];Q1 z=-INF;Q3(Q0 j=0;j<=n;++j){Q0 y=Qw.a[j+1];Q1 w=tab[x][y].Qp-local*abs(i-j);if(Qd&&i!=j&&x&&y){ll dl=Qh[j]-Qh[i],dp=Q8[j]-Q8[i];Q1 b=unitCost*Jg(dl*J1[x]-dp*len[x],dp*len[y]-dl*J1[y]);w-=Qd*X6(b,-.12,1.2);}z=Jb(z,w);a[x][y]=w;}mx[x]=z;Q3(Q0 y=0;y<=n;++y){Q1 v=(a[x][y]-z)*inv;a[x][y]=v<-22.?0:Qg(exp(v));}}Q3(Q0 it=0;it<10;++it){
Q1 Xe[N]{};Q3(Q0 x=0;x<=n;++x){Q1 sum=0.;Q3(Q0 y=0;y<=n;++y)sum+=a[x][y]*col[y];row[x]=1./Jb(1.e-28,sum);Q3(Q0 y=0;y<=n;++y)Xe[y]+=a[x][y]*row[x];}Q3(Q0 y=0;y<=n;++y)col[y]=1./Jb(1.e-28,Xe[y]);}Q3(Q0 x=0;x<=n;++x){row[x]=mx[x]-Jw*log(row[x]);col[x]=-Jw*log(col[x]);}Q3(Q0 x=0;x<=n;++x)Q3(Q0 y=0;y<=n;++y){Arc&e=tab[x][y];e.Qb=Jb(0.,row[x]+col[y]-e.Qp);}}Qz orbit(Q1 Q9,Q0 Qa){if(Qc()>=Q9)Q2;
Xy(Qr.Qi);tree[0].edit={};Q0 old[N],changed[N];Q0 counter=0;Arc backup[N];Jk(Qc()<Q9){Qw=Qr;X9(1,n);Jx anchor=Qw;if(counter++%15==0)rescale(lens::style);Q0 Xk=36;Q0 Xg=choose(0,n),num=0;Q3(Q0 i=0;i<=n;++i){Q0 x=Qw.a[i];old[x]=Qw.a[i+1];backup[x]=tab[x][old[x]];}Q0 duration=Jg(1152,Xk*15);Q7 findRoot=[&](Q1 time){if(!num)Q2 Xg;if(J7(6)==0&&time<.48)Q2 choose(0,n);Q0 h=changed[J7(num)];
if(!J7(3))Q2 h;Q0 d=2+J7(time>.6?8:18);Q2 choose(Jb(0,h-d),Jg(n,h+d));};Q1 integral=.05;Q3(Q0 i=0;i<duration;i+=6){if(Qc()>=Q9)Qu;Q1 t=Q1(i)/duration;Q1 zone=0.59;Q1 error=(Xk-num)/Q1(Xk);integral=X6(integral+.045*error,-.17,.42);Q1 force=t<zone?X6(integral+.18*error,-.19,.60):0.;Q3(Q0 x=0;x<=n;++x)
tab[x][old[x]]={Qg(backup[x].Qp-force),Jb(0.f,Qg(backup[x].Qb+force))};Q1 Jw=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));Q3(Q0 j=0;j<6;++j){Q0 h=findRoot(t);Q0 p=J7(12),r=p==0?43:p<6?18:10;if(!Qa&&p<4)r=-1-J7(5);if(!descend<Jo>(h,Q0(7+14*t),r,.70+.03*J7(11),.035+.15*Jw,Jw,Qa))Q4;num=0;Q3(Q0 q=0;q<=n;++q)
if(old[Qw.a[q]]!=Qw.a[q+1])changed[num++]=q;}if(!num&&t>zone)Qu;}slice::join(anchor,Qw);Q3(Q0 x=0;x<=n;++x)tab[x][old[x]]=backup[x];}}Schedule schedule(){Q0 pins=0;Q1 Je=0;Q3(Q0 x=1;x<=n;++x)pins+=hi[x]==lo[x];Q3(Q0 j=0;j<=n;++j)
Je+=Qe::X8[Qr.a[j]][Qr.a[j+1]];Q1 pressure=(n*costScale/Jp)*(Je/((n+1)*Jp));Q1 share=0.43+0.34*X6((pressure-4.3)/4.0,0.0,1.0);if(pins*20>n)Q2{Jb(0.73,share),3};Q2{share,0};}}Qx relink{using Jf=Xf;Jy Q0 K=64;Qv Segment{Q0 l,r,J9,Qs,Qk,low,Xs;ll o,p;Jf need,costly;};Segment part[K];Q0 X2[N],k,length,route[K],answer[K];Q1 mat[K][K],Je[K][K],scale,cap;ll inversion[K][K];
Qv Arc{Q0 to;Q1 regret;};Arc moves[K][K];Q0 Jm[K],work;Jf late[N],Xn[N];Jf partner[K];J0 improved;Qz dfs(Jf Qt,Q0 x,Q0 at,Q0 depth,Q1 spent,ll extra,ll limit,Jf lost){if(Qt==0){Q1 X8=spent+Je[x][0];if(X8+1e-13<cap){cap=X8;copy(route,route+k,answer);improved=Jo;}Q2;}if(--work<0||(late[at]&Qt))Q2;Q1 bound=spent;Q3(Jf rows=lost;rows;rows&=rows-1){Q0 i=__builtin_ctzll(rows);
Q1 low=Je[i][0];Q3(Q0 p=0;p<Jm[i];++p){if(moves[i][p].regret>=low)Qu;if(Qt>>moves[i][p].to&1){low=moves[i][p].regret;Qu;}}bound+=low;if(bound>=cap)Q2;}Jf Xq=Xn[at]&Qt;Q3(Q0 h=0;h<Jm[x];++h){Q7[y,residual]=moves[x][h];Q1 z=spent+residual;if(z>=cap||work<0)Qu;if(!(Xq>>y&1))Q4;Q5 Q7&b=part[y];if(b.need&Qt)Q4;Jf rem=Qt^(1ULL<<y);if(late[at+b.Qk]&rem)Q4;ll fee=0;
Q3(Jf m=rem&b.costly;m;m&=m-1)
fee+=inversion[y][__builtin_ctzll(m)];if(extra+fee>limit)Q4;z+=scale*fee;if(z>=cap)Q4;route[depth]=y;dfs(rem,y,at+b.Qk,depth+1,z,extra+fee,limit,(lost|partner[y])&Qt);}}Qx completion{Jy Q0 W=256;Qv State{Jf rem;Q1 spent;ll extra;Q0 x,at,Xw;};Qv Key{Q1 Ji;Q0 index;J0 operator<(Q5 Key&b)Q5{Q2 Ji<b.Ji;}};State front[W],nodes[W*K];Key keys[W*K];Q0 prevState[K][W],choice[K][W];
unsigned char rows[K][K],cols[K][K];Q1 shadow=1;J0 splice=Jo;Q1 stopAt=INF;J3 Jf bit(Q0 x){Q2 1ULL<<x;}J3 Q0 low(Jf x){Q2 __builtin_ctzll(x);}Qz run(ll limit,Q0 Qa){Q5 Jf all=~0ULL>>(63-k);Q1 tail[K]{};ll feeTail[K]{};tail[k]=Je[k][0];Q3(Q0 y=k-1;y>0;--y){ll fee=0;Q3(Jf m=part[y].costly&((~0ULL<<y)<<1);m;m&=m-1)
fee+=inversion[y][low(m)];tail[y]=tail[y+1]+scale*fee+Je[y][y+1];feeTail[y]=feeTail[y+1]+fee;}Q7 Z1=[&](Q0 d,Q0 f,Q0 y,Q1 v){if(v+1e-13>=cap)Q2;cap=v;improved=Jo;Q3(Q0 i=d+1;i<k;++i)answer[i]=i+1;answer[d]=y;Q3(Q0 h=d;h>0;--h){answer[h-1]=choice[h][f];f=prevState[h][f];}};Q3(Q0 i=0;i<=k;++i){Q0 h=0;Q3(Q0 j=0;j<=k;++j)if(j!=i)rows[i][h]=cols[i][h]=j,++h;sort(rows[i],rows[i]+k,[i](Q0 x,Q0 y){Q2 Je[i][x]<Je[i][y];});
sort(cols[i],cols[i]+k,[i](Q0 x,Q0 y){Q2 Je[x][i]<Je[y][i];});}front[0]={all^1,0,0,0,1,0};Q0 Jn=1;Q3(Q0 d=0;d<k;++d){if(!(d&3)&&Qc()>=stopAt)Q2;Q0 cnt=0;Jf suffix=all&((~0ULL<<(d+1))<<1);Q3(Q0 f=0;f<Jn;++f){Q5 Q7&s=front[f];Jf rem=s.rem;if(d==k-1){Q0 y=low(rem);if(!(Xn[s.at]&rem))Q4;Q1 v=s.spent+Je[s.x][y]+Je[y][0];Z1(d,f,y,v);Q4;}Jf ready=0,unlock[K]{};Q3(Jf z=rem;z;z&=z-1){Q0 i=low(z);
Jf r=part[i].need&rem;if(!r)ready|=bit(i);Jr if(!(r&(r-1)))unlock[low(r)]|=bit(i);}Jf allowed=ready&Xn[s.at];if(!allowed)Q4;Q1 ro=0,co=0,outgoing[K],incoming[K],debt[K]{};if(shadow>0){Q3(Jf z=rem;z;z&=z-1){Q0 i=low(z);Q5 Q7*p=rows[i];Jk(!(bit(*p)&(rem|1)))++p;Q0 j=*p++;Q1 a=Je[i][j];ro+=a;outgoing[i]=a;if(allowed&bit(j)){Jk(!(bit(*p)&(rem|1)))++p;debt[j]+=Je[i][*p]-a;}}Q3(Jf z=rem|1;z;z&=z-1){Q0 j=low(z);
Q5 Q7*p=cols[j];Jk(!(bit(*p)&rem))++p;co+=incoming[j]=Je[*p][j];}if(s.spent+ro>=cap)Q4;}Q3(Jf z=allowed;z;z&=z-1){Q0 y=low(z);Q1 v=s.spent+Je[s.x][y];if(v>=cap)Q4;Jf r=rem^bit(y);Q0 t=s.at+part[y].Qk;if(late[t]&r)Q4;Jf nxt=(ready|unlock[y])&r&Xn[t];if(!nxt)Q4;ll fee=0;Q3(Jf m=part[y].costly&r;m;m&=m-1)fee+=inversion[y][low(m)];if(s.extra+fee>limit)Q4;v+=scale*fee;
if(splice&&r==suffix&&s.extra+fee+feeTail[d+2]<=limit)
Z1(d,f,y,v+Je[y][d+2]+tail[d+2]);Q1 Ji=v;if(shadow>0){Q5 Q7*p=rows[y];Jk(!(bit(*p)&nxt))++p;Q1 out=ro+debt[y]-outgoing[y]+Je[y][*p],in=co-incoming[y];if(v+Jb(in,out)>=cap)Q4;Ji+=shadow*(0.78*out+0.55*in);}Jr if(v>=cap)Q4;if(splice&&r==suffix&&y==d+1)Ji=-1;keys[cnt]={Ji,cnt};nodes[cnt++]={r,v,s.extra+fee,y,t,f};}}if(!cnt)Qu;Q0 Xk=Jg(cnt,Qa+Qa/2);if(cnt>Xk)nth_element(keys,keys+Xk,keys+cnt);Q0 id[W*4]{};
Q0 distinct=0;Q3(Q0 h=0;h<Xk;++h){Q5 Q7&s=nodes[keys[h].index];Q0 p=Q0((s.rem^(s.x*0x9e3779b97f4a7c15ULL))*0xbf58476d1ce4e5b9ULL>>54);Jk(id[p]){Q7&a=keys[id[p]-1];Q7&b=nodes[a.index];if(s.rem==b.rem&&s.x==b.x){if(s.spent<b.spent)a=keys[h];Qu;}p=(p+1)&(W*4-1);}if(!id[p]){keys[distinct]=keys[h];id[p]=++distinct;}}if(distinct>Qa)nth_element(keys,keys+Qa,keys+distinct);Jn=Jg(Qa,distinct);Q3(Q0 h=0;h<Jn;++h){front[h]=nodes[keys[h].index];
prevState[d+1][h]=front[h].Xw;choice[d+1][h]=front[h].x;}}}}Qz solveRegion(Q5 Jx&s,Q0 Qn,Q0 X0,Q5 Q0*cuts,Q0 Qy,J0 X7,Q0 visits){length=X0-Qn+1;k=Qy;Q5 Q7&a=s.a;part[0]={};part[0].Qs=X7?a[X0+1]:a[Qn-1];part[0].J9=X7?a[Qn-1]:a[X0+1];part[0].low=part[0].Xs=0;fill(X2,X2+n+1,0);fill(late,late+length+2,0);fill(Xn,Xn+length+2,0);Q3(Q0 i=1;i<=k;++i){Segment&b=part[i];b={};Q0 t=X7?k-i:i-1;b.l=cuts[t];
b.r=cuts[t+1]-1;b.J9=a[X7?b.r:b.l];b.Qs=a[X7?b.l:b.r];b.Qk=b.r-b.l+1;b.low=1;b.Xs=length+1-b.Qk;Q3(Q0 j=b.l;j<=b.r;++j){Q0 x=a[j];Q0 Xj=X7?b.r-j:j-b.l;b.o+=X7?J1[x]:len[x];b.p+=X7?len[x]:J1[x];b.low=Jb(b.low,(X7?X0-hi[x]:lo[x]-Qn)+1-Xj);b.Xs=Jg(b.Xs,(X7?X0-lo[x]:hi[x]-Qn)+1-Xj);Q3(Q0 y:(X7?succ[x]:pred[x]))
if(X2[y]&&X2[y]!=i)b.need|=1ULL<<X2[y];X2[x]=i;}late[b.Xs+1]|=1ULL<<i;Q3(Q0 j=b.low;j<=b.Xs;++j)Xn[j]|=1ULL<<i;}Q3(Q0 j=1;j<=length+1;++j)late[j]|=late[j-1];ll old=0;Q3(Q0 i=1;i<=k;++i){Q7&b=part[i];Q3(Jf m=b.need;m;m&=m-1)b.need|=part[__builtin_ctzll(m)].need;Q3(Q0 j=1;j<i;++j){Q7&f=part[j];if((b.need>>j&1)||b.low+b.Qk>f.Xs)Q4;ll diff=f.o*b.p-b.o*f.p;if(diff>0){f.costly|=1ULL<<i;inversion[j][i]=diff;old+=diff;}Jr if(diff<0){
b.costly|=1ULL<<j;inversion[i][j]=-diff;}}}Jf downstream[K]{};if(visits<0){Q3(Q0 j=1;j<=k;++j)
Q3(Jf m=part[j].need;m;m&=m-1)
downstream[__builtin_ctzll(m)]|=1ULL<<j;}Q5 Q1 invQ=1.0/Jb(1,s.Qi);Q3(Q0 i=0;i<=k;++i){Q5 Q7&b=part[i];Q3(Q0 j=0;j<=k;++j){Q5 Q7&c=part[j];mat[i][j]=10;if(i==j||(b.need>>j&1))Q4;if(visits<0&&((!i&&c.need)||(!j&&downstream[i])
||(downstream[i]&c.need)))Q4;if(j&&(i?(b.low+b.Qk>c.Xs||b.Xs+b.Qk<c.low):c.low>1))Q4;if(!j&&b.Xs+b.Qk<=length)Q4;Edge e=X7?J8[c.J9][b.Qs]:J8[b.Qs][c.J9];mat[i][j]=2e-6*e.Jv-invQ*e.Jc;}}AssignmentDual dual;Q7 assignment=minAssignment(k+1,[](Q0 i,Q0 j){Q2 mat[i][j];},&dual);Q3(Q0 j=0;j<=k;++j){Q0 i=assignment.second[j];partner[j]=1ULL<<i;Q1 row=1,col=1;Q3(Q0 z=0;z<=k;++z){
if(z!=j)row=Jg(row,mat[i][z]-dual.u[i]-dual.v[z]);if(z!=i)col=Jg(col,mat[z][j]-dual.u[z]-dual.v[j]);}Q1 shift=0.5*(row-col);dual.u[i]+=shift;dual.v[j]-=shift;}scale=1.0/Q6;cap=scale*old;Q3(Q0 i=0;i<=k;++i){Q3(Q0 j=0;j<=k;++j)
Je[i][j]=mat[i][j]-dual.u[i]-dual.v[j];cap+=Je[i][i==k?0:i+1];}if(cap<1e-12)Q2;if(visits>=0)Q3(Q0 i=0;i<=k;++i){Jm[i]=0;Q3(Q0 j=1;j<=k;++j){if(mat[i][j]==10||Je[i][j]>=cap)Q4;moves[i][Jm[i]++]={j,Je[i][j]};}sort(moves[i],moves[i]+Jm[i],[](Arc x,Arc y){Q2 x.regret<y.regret;});}improved=Qj;work=visits;if(visits<0)completion::run(old+(Q6-s.Qd),-visits);Jr dfs((~0ULL>>(63-k))^1,0,1,0,0,0,old+(Q6-s.Qd),0);
if(!improved)Q2;Jx trial=s;Q0 dst=Qn;Q3(Q0 i=0;i<k;++i){Q5 Q7&b=part[answer[X7?k-1-i:i]];Q3(Q0 j=b.l;j<=b.r;++j)trial.a[dst++]=s.a[j];}trial.Xu();record(trial);}Qz search(Q1 Q9){Q3(Q0 it=0;Qc()<Q9;++it){Q0 cnt=Jg(n,15+J7(22));Q0 Jd=Jg(n,cnt+(J7(2)?0:J7(2*cnt)));Q0 l=1+J7(n-Jd+1);Q0 cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jd;if(Jd==cnt){Q3(Q0 j=1;j<cnt;++j)cuts[j]=l+j;}Jr{J0 X5[N]{};Q7 weak=[&](Q0 i){
Q2 Qe::X8[Qr.a[i-1]][Qr.a[i]];};Q3(Q0 j=1;j<cnt;++j){Q0 t;do t=l+1+J7(Jd-1);Jk(X5[t]);Q3(Q0 h=0;h<3;++h){Q0 v=l+1+J7(Jd-1);if(!X5[v]&&weak(v)>weak(t))t=v;}X5[t]=Jo;}Q0 p=1;Q3(Q0 j=l+1;j<l+Jd;++j)if(X5[j])cuts[p++]=j;}solveRegion(Qr,l,l+Jd-1,cuts,cnt,J7(2),2200);}}Qz polish(Q1 Q9,J0 narrow){completion::stopAt=Q9;Q0 age[N]{},queue[N],centers=0;Q3(Q0 p=1;p<=n;p+=10)queue[centers++]=p;Q0 revisit=0;
Q3(Q0 turn=0;Qc()<Q9;++turn){Q0 idx=turn%centers;swap(queue[idx],queue[idx+J7(centers-idx)]);Q0 Xg=Jg(n,queue[idx]+J7(10));if(revisit)Xg=revisit,revisit=0;Q0 level=age[Xg]/4;Q0 Qa=level>=4&&J7(2)?144:level>=1&&J7(3)?80:36;Q0 kind=J7(10);Q0 cnt=Jg(n,17+J7(17));if(kind<5||level>=2)cnt=Jg(n,25+J7(20));if(kind==0&&level>0)cnt=Jg(n,38+J7(19));Q0 Jd=cnt;if(kind>=3){Q0 room=kind>=8&&!narrow?cnt*2:cnt/2;Jd=Jg(n,cnt+J7(room+1));}
Q0 l=X6(Xg-J7(Jd/2+1)-Jd/4,1,n-Jd+1);Q0 cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jd;if(Jd==cnt){Q3(Q0 j=1;j<cnt;++j)cuts[j]=l+j;}Jr{Q7 weak=[&](Q0 p){Q2 Qe::X8[Qr.a[p-1]][Qr.a[p]];};Q0 Xx[N],Qm=Jd-1;iota(Xx,Xx+Qm,l+1);Q3(Q0 j=1;j<cnt;++j){Q0 t=J7(Qm);Q3(Q0 h=0;h<3;++h){Q0 v=J7(Qm);if(weak(Xx[v])>weak(Xx[t]))t=v;}cuts[j]=Xx[t];Xx[t]=Xx[--Qm];}sort(cuts+1,cuts+cnt);}completion::shadow=J7(6)==0?0.0:1.0;
Q1 old=bestValue;solveRegion(Qr,l,l+Jd-1,cuts,cnt,J7(2),-Qa);if(bestValue>old){fill(age+l,age+l+Jd,0);if(J7(2))revisit=J7(2)?l:l+Jd-1;}Jr Q3(Q0 i=l;i<l+Jd;++i)++age[i];}}}Qx J6{using Qx Qe;Jy ll big=1LL<<55;Ql<Ql<Q0>>Jl;Q0 Xt[N],stamp[N],nextJob[N],X2[N],head[N];Q0 startDate[N],endDate[N];ll fee[N][N],lower;bitset<N>Xd[N];J0 Js;J0 earlier(Q0 x,Q0 y){
Q2 Js?Xd[x][y]:Xd[y][x];}J0 augment(Q0 x,Q0 epoch){Q3(Q0 y=1;y<=n;++y){if(stamp[y]==epoch||!earlier(x,y))Q4;stamp[y]=epoch;if(!Xt[y]||augment(Xt[y],epoch)){Xt[y]=x;Q2 Jo;}}Q2 Qj;}Qz cover(){Q3(Q0 x=1;x<=n;++x){Xd[x]=before[x];Q3(Q0 y=1;y<=n;++y)
if(x!=y&&hi[y]<=lo[x])Xd[x].set(y);}Q3(Q0 k=1;k<=n;++k)
Q3(Q0 x=1;x<=n;++x)
if(Xd[x][k])Xd[x]|=Xd[k];Jl.clear();fill(Xt,Xt+n+1,0);fill(stamp,stamp+n+1,0);fill(nextJob,nextJob+n+1,0);Q3(Q0 x=1;x<=n;++x)augment(x,x);Q3(Q0 y=1;y<=n;++y)if(Xt[y])nextJob[Xt[y]]=y;Q3(Q0 x=1;x<=n;++x)if(!Xt[x]){head[Jl.Qk()]=x;Ql<Q0>chain;Q3(Q0 y=x;y;y=nextJob[y]){X2[y]=Q0(Jl.Qk());chain.Xb(y);}Jl.Xb(move(chain));}}ll O(Q0 x){Q2 Js?J1[x]:len[x];}
ll P(Q0 x){Q2 Js?len[x]:J1[x];}ll project(Q5 Ql<Q0>&a,Q5 Ql<Q0>&b){Q0 h=Q0(a.Qk()),w=Q0(b.Qk());static ll d[N][N],l[N],r[N];l[0]=r[0]=0;Q3(Q0 i=0;i<h;++i)l[i+1]=l[i]+O(a[i]);Q3(Q0 j=0;j<w;++j)r[j+1]=r[j]+O(b[j]);d[h][w]=0;Q3(Q0 i=h;i>=0;--i){Q3(Q0 j=w;j>=0;--j){if(i==h&&j==w)Q4;Q0 x=i==h?0:a[i],y=j==w?0:b[j];Q0 at=i+j+1;Q0 outside=n-h-w;ll u=big,v=big;if(x&&!earlier(y,x)&&at<=endDate[x]&&at+outside>=startDate[x])
u=d[i+1][j]+r[j]*P(x);if(y&&!earlier(x,y)&&at<=endDate[y]&&at+outside>=startDate[y])
v=d[i][j+1]+l[i]*P(y);ll z=d[i][j]=Jg({big,u,v});if(x&&y){fee[x][y]=u>=big?0:u-z;fee[y][x]=v>=big?0:v-z;}}}Q2 d[0][0];}Qz prepareChains(J0 X7){Js=X7;cover();Q3(Q0 x=1;x<=n;++x){fill(fee[x],fee[x]+n+1,0);startDate[x]=X7?n+1-hi[x]:lo[x];endDate[x]=X7?n+1-lo[x]:hi[x];}lower=fixedCost;Q3(Q0 i=0;i<Q0(Jl.Qk());++i){ll Jz=0;Q3(Q0 x:Jl[i]){lower+=Jz*P(x);Jz+=O(x);}Q3(Q0 j=0;j<i;++j)lower+=project(Jl[i],Jl[j]);}}
ll trace(Q5 Jx&s){Q0 J9[N]{};copy(head,head+Jl.Qk(),J9);ll Qd=lower;Q3(Q0 i=1;i<=n;++i){Q0 x=s.a[Js?n+1-i:i];if(J9[X2[x]]!=x)Q2-1;Q3(Q0 j=0;j<Q0(Jl.Qk());++j)Qd+=fee[x][J9[j]];J9[X2[x]]=nextJob[x];}Q2 Qd;}Qv Walk{array<short,N>J9{},Jm{},deadlines{},order{};array<ll,N>pay{};Xf maskHash=0;ll extra=0;Q1 Jt=0;};Qv Option{Q0 Xw,x;Q1 Jt;ll extra;Xf hash;};
Qz solve(J0 X7,Q0 Qa,Q1 Q9){prepareChains(X7);if(lower>Q6||trace(Qr)!=Qr.Qd||Qc()>=Q9)Q2;Q0 Qy=Q0(Jl.Qk());Ql<Walk>layer(Qa),Xe(Qa);Q7&root=layer.front();Q3(Q0 i=0;i<Qy;++i){root.J9[i]=short(head[i]);Q3(Q0 j=0;j<Qy;++j)root.pay[i]+=fee[head[i]][head[j]];}Q3(Q0 x=1;x<=n;++x){++root.deadlines[endDate[x]];root.Jm[x]=short((X7?succ[x]:pred[x]).Qk());}Ql<Option>Xx;Xx.reserve(Qa*6);
Q0 Jn=1;Q0 epoch[8192]{};Xf seen[8192]{};Q3(Q0 t=1;t<=n;++t){if((t&7)==0&&Qc()>=Q9)Q2;Xx.clear();Q3(Q0 z=0;z<Jn;++z){Q7&state=layer[z];Q0 stop=t,Qm=0;Q3(;stop<=n;++stop){Qm+=1-state.deadlines[stop];if(Qm==0)Qu;}Q0 prev=state.order[t-1],Xl=0;Option X1[7];Q3(Q0 i=0;i<Qy;++i){Q0 x=state.J9[i];if(!x||state.Jm[x]||t<startDate[x]||endDate[x]>stop)Q4;Q0 a=X7?x:prev,b=X7?prev:x;if(X8[a][b]>=1e20)Q4;
Q1 val=state.Jt+X8[a][b]-charge[a][b];if(Xl==6&&val>=X1[5].Jt)Q4;ll more=state.pay[i];if(lower+state.extra+more>Q6)Q4;val+=more/Q1(Q6);if(t==n)val+=X7?X8[0][x]-charge[0][x]:X8[x][0]-charge[x][0];Q0 r=Xl;Jk(r&&X1[r-1].Jt>val){X1[r]=X1[r-1];--r;}X1[r]={z,x,val,state.extra+more,state.maskHash^fingerprint[x]};Xl=Jg(6,Xl+1);}Xx.insert(Xx.X0(),X1,X1+Xl);}if(Xx.empty())Q2;
sort(Xx.Qq(),Xx.X0(),[](Q5 Option&a,Q5 Option&b){Q2 a.Jt<b.Jt;});Jn=0;Q3(Q5 Q7&v:Xx){Q0 x=v.x;Xf key=v.hash+x*0x94d049bb133111ebULL;Q0 slot=Q0(key&8191);Jk(epoch[slot]==t&&seen[slot]!=key)slot=(slot+1)&8191;if(epoch[slot]==t)Q4;epoch[slot]=t;seen[slot]=key;Q7&s=Xe[Jn++];s=layer[v.Xw];Q0 idx=X2[x],u=nextJob[x];s.J9[idx]=short(u);ll Qp=0;Q3(Q0 j=0;j<Qy;++j){Q0 h=s.J9[j];
s.pay[j]+=fee[h][u]-fee[h][x];Qp+=fee[u][h];}s.pay[idx]=Qp;s.order[t]=short(x);s.maskHash=v.hash;s.Jt=v.Jt;s.extra=v.extra;--s.deadlines[endDate[x]];Q3(Q0 y:(X7?pred[x]:succ[x]))--s.Jm[y];if(Jn==Qa)Qu;}layer.swap(Xe);}Q3(Q0 i=0;i<Jn;++i){Jx s;Q3(Q0 k=1;k<=n;++k)s.a[X7?n+1-k:k]=layer[i].order[k];s.Xu();if(s.Qd==lower+layer[i].extra)record(s);}}}Qx rescue13{using Slots=Ql<Q0>;Ql<Slots>hard;J0 valid(Q5 Jx&s){
Q0 at[N]{};Q3(Q0 i=1;i<=n;++i){Q0 x=s.a[i];if(x<1||x>n||at[x]||i<lo[x]||i>hi[x])Q2 Qj;Q3(Q0 y:pred[x])if(!at[y])Q2 Qj;at[x]=i;}Q2 Jo;}Ql<Slots>components(){bitset<N>reach[N],Xl;Q3(Q0 i=1;i<=n;++i){Q0 x=J5.a[i];Q3(Q0 j=lo[x];j<=hi[x];++j)reach[i].set(j);}Q3(Q0 k=1;k<=n;++k)
Q3(Q0 i=1;i<=n;++i)if(reach[i][k])reach[i]|=reach[k];Ql<Slots>result;Q3(Q0 i=1;i<=n;++i)if(!Xl[i]){Slots block;Q3(Q0 j=i;j<=n;++j)if(reach[i][j]&&reach[j][i]){block.Xb(j);Xl.set(j);}if(block.Qk()>1)result.Xb(move(block));}sort(result.Qq(),result.X0(),[](Q5 Slots&a,Q5 Slots&b){Q2 a.Qk()<b.Qk();});Q2 result;}J0 weave(Q5 Slots&J4,Q0 bins,Q0 cap,Q1 Q9){if(Qc()>=Q9)Q2 Qj;Q5 Q7&a=J5.a;
Q0 label[N]{},Ja[N],at[N],Qm[N],Qo[N];Q0 Qy=0,states=1;Ql<Q0>seq[N];bitset<N>Qt;Q3(Q0 t:J4){Q0 x=a[t],&g=label[J6::X2[x]];if(!g)g=bins?1+J7(bins):1+Qy++;seq[g].Xb(x);Qt.set(x);}if(bins)Qy=bins;Q3(Q0 j=1;j<=Qy;++j){Q0 radix=1+Q0(seq[j].Qk());if(states>cap/radix)Q2 Qj;Ja[j]=states;states*=radix;}if(states==Q0(J4.Qk())+1)Q2 Jo;ll outsideLen[N]{},Xv[N]{};Q3(Q0 t=1;t<=n;++t){
Q0 x=a[t];at[x]=t;outsideLen[t]=outsideLen[t-1]+(Qt[x]?0:len[x]);Xv[t]=Xv[t-1]+(Qt[x]?0:J1[x]);}Q3(Q0 t:J4){Q0 x=a[t];Qm[x]=lo[x];Qo[x]=hi[x];Q3(Q0 y:pred[x])if(!Qt[y])Qm[x]=Jb(Qm[x],at[y]+1);Q3(Q0 y:succ[x])if(!Qt[y])Qo[x]=Jg(Qo[x],at[y]-1);}Ql<ll>dp(states,LLONG_MAX);Ql<short>Qs(states);Q0 digit[N]{},Xl=0;ll Jz=0;dp[0]=0;Q3(Q0 id=0;id+1<states;++id){
if(!(id&2047)&&Qc()>=Q9)Q2 Qj;if(dp[id]!=LLONG_MAX){Q0 t=J4[Xl];ll l=Jz+outsideLen[t],p=Xv[n]-Xv[t];Q3(Q0 j=1;j<=Qy;++j)if(digit[j]<Q0(seq[j].Qk())){Q0 x=seq[j][digit[j]];if(t<Qm[x]||t>Qo[x]||(before[x]&Qt).any())Q4;Q0 Xe=id+Ja[j];ll v=dp[id]+l*J1[x]+p*len[x];if(v<dp[Xe])dp[Xe]=v,Qs[Xe]=short(x);}}Q3(Q0 j=1;j<=Qy;++j){if(digit[j]<Q0(seq[j].Qk())){Q0 x=seq[j][digit[j]++];
Qt.reset(x);Jz+=len[x];++Xl;Qu;}Q3(Q0 x:seq[j]){Qt.set(x);Jz-=len[x];--Xl;}digit[j]=0;}}if(dp.back()==LLONG_MAX)Q2 Qj;Jx r=J5;Q0 id=states-1;Q3(Q7 i=J4.rbegin();i!=J4.rend();++i){Q0 x=r.a[*i]=Qs[id];id-=Ja[label[J6::X2[x]]];}if(!valid(r))Q2 Qj;r.Xu();if(r.Qd<J5.Qd)record(r);Q2 Jo;}Qz run(Q0 pass,Q1 Q9){if(Qr.Qd<=Q6||Qc()>=Q9)Q2;if(!pass){
if(!valid(J5))Q2;J6::Js=Qj;J6::cover();hard.clear();Q3(Q5 Slots&v:components()){if(Qr.Qd<=Q6||Qc()>=Q9)Q2;if(!weave(v,0,4800000,Q9))hard.Xb(v);}}Q9=Jg(Q9,Qc()+0.085);Q3(Q0 it=0;it<8;++it){Q3(Q5 Slots&v:hard){if(Qr.Qd<=Q6||Qc()>=Q9)Q2;Q0 m=Q0(v.Qk());if(it%2==0){weave(v,m<=165?3:2,200000,Q9);}Jr{Q0 k=Jg(m,13);Q0 l=J7(m-k+1);
Slots block(v.Qq()+l,v.Qq()+l+k);weave(block,0,8192,Q9);}}}}}Qx slot13{Qv Stats{Q0 passes=0,active=0,Jn=0,Jd=0,components=0,match=0,wins=0;Q0 arcs=0,moves=0,cycles=0,maxCycle=0,far=0,wholeOver=0,subset=0;ll maxCross=0,maxError2=0;};enum Pick{Blind,Live,Structured};Qv Options{Pick pick=Structured;Q0 maxRounds=4096;J0 blocks=Jo,subsets=Jo;unsigned rng=0xa3d61c91u;};Qv Unit{Q0 at,Qm,Qo;ll out,pin,Jz,suffix;
J0 accepts(Q0 t)Q5{Q2 Qm<=t&&t<=Qo;}};Qv Xh{Q0 g=0,r=0;ll c=0;Qz add(Xh v,Q0 sign=1){g+=sign*v.g;r+=sign*v.r;c+=sign*v.c;}};Qv Solver{Options opt;Stats st;Jx src;Q0 d,X3[N];ll lpre[N],ppre[N];Ql<Unit>J4;Ql<Q0>from;Q1 lambda=1;unsigned roll(){Q7&x=opt.rng;x^=x<<13;x^=x>>17;x^=x<<5;Q2 x;}Edge ports(Q5 Unit&u,Q5 Unit&v)Q5{Q7&a=src.a;Edge e=J8[a[v.at-1]][a[u.at]],f=J8[a[u.at+d-1]][a[v.at+d]];
Q2{e.Jc+f.Jc,e.Jv+f.Jv};}ll linear2(Q5 Unit&u,Q5 Unit&v)Q5{Q2(u.pin-v.pin)*(2*v.Jz+v.out)+
(u.out-v.out)*(2*v.suffix+v.pin);}J0 select(Q0 round){src=Qr;d=opt.blocks?(round%6==1?2:round%6==4?3:1):1;if(n<2*d+1)Q2 Qj;Q7&a=src.a;lpre[0]=ppre[0]=0;Q3(Q0 t=1;t<=n;++t){Q0 x=a[t];X3[x]=t;lpre[t]=lpre[t-1]+len[x];ppre[t]=ppre[t-1]+J1[x];}Q0 Qs=n-d+1;Ql<Unit>Xx(Qs+1);Q0 avail[N]{},Qn[N]{};Q3(Q0 t=1;t<=Qs;++t){Q7&b=Xx[t];b={t,1,Qs,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],lpre[t-1],ppre[n]-ppre[t+d-1]};Q3(Q0 j=0;j<d;++j){
Q0 x=a[t+j];b.Qm=Jb(b.Qm,lo[x]-j);b.Qo=Jg(b.Qo,hi[x]-j);Q3(Q0 y:pred[x])if(X3[y]<t)b.Qm=Jb(b.Qm,X3[y]+1-j);Q3(Q0 y:succ[x])if(X3[y]>=t+d)b.Qo=Jg(b.Qo,X3[y]-1-j);}J0 ok=t-b.Qm>d||b.Qo-t>d;avail[t]=avail[t-1]+ok;if(ok){++Qn[b.Qm];--Qn[b.Qo+1];}}if(!round)st.active=avail[Qs];if(avail[Qs]<2)Q2 Qj;Q0 f[N]{},Jj[N]{},inside=0;Q3(Q0 t=1;t<=Qs;++t){inside+=Qn[t];Q7&b=Xx[t];J0 Jn=avail[t]!=avail[t-1];
Q0 other=avail[b.Qo]-avail[b.Qm-1]-Jn;J0 X1=opt.pick==Blind||(Jn&&(opt.pick==Live||(inside>=2&&other>0)));Q0 weight=1+Q0(roll()%4096);if(opt.pick==Structured)weight+=round?600:4096;Q0 Jt=f[Jb(0,t-d-1)]+weight;f[t]=f[t-1];if(X1&&Jt>f[t]){f[t]=Jt;Jj[t]=1;}}J4.clear();Q0 id[N]{};Q3(Q0 t=Qs;t>0;){if(!Jj[t]){--t;Q4;}if(avail[t]!=avail[t-1])J4.Xb(Xx[t]);t-=d+1;}reverse(J4.Qq(),J4.X0());
if(J4.Qk()<2)Q2 Qj;Q3(Q0 i=0;i<(Q0)J4.Qk();++i)
Q3(Q0 j=0;j<d;++j)id[a[J4[i].at+j]]=i+1;Q3(Q7&u:J4)Q3(Q0 j=0;j<d;++j){Q0 x=a[u.at+j];Q3(Q0 y:succ[x])if(id[y]&&id[y]!=id[x]){Q7&v=J4[id[y]-1];Q0 cut=X3[x]+Q0(roll()%unsigned(X3[y]-X3[x]));u.Qo=Jg(u.Qo,cut-j);v.Qm=Jb(v.Qm,cut+1-(X3[y]-v.at));}}Q2 Jo;}Qz assign(Q5 Ql<Q0>&ids){Q0 m=(Q0)ids.Qk();++st.components;st.Jd=Jb(st.Jd,J4[ids.back()].at-J4[ids.front()].at);Ql<Q1>w(m*m,1e30);
Q1 inv=1./Jb(1,src.Qi);Q3(Q0 j=0;j<m;++j){Q7&v=J4[ids[j]];Q7 old=ports(v,v);Q3(Q0 i=0;i<m;++i){Q7&u=J4[ids[i]];if(!u.accepts(v.at))Q4;st.arcs+=(i!=j);Q7 e=ports(u,v);w[i*m+j]=(old.Jc-e.Jc)*inv+2e-6*(e.Jv-old.Jv)
+lambda*linear2(u,v)*(.5/Q6);}}Q1 u[N]{},v[N]{},dist[N];Q0 mate[N],Xw[N],freeCol[N],visited[N];fill_n(mate,m+1,-1);Q3(Q0 r=0;r<m;++r){iota(freeCol,freeCol+m,0);fill_n(dist,m,1e31);Q0 c=m,k=m;mate[c]=r;do{visited[m-k]=c;Q0 x=mate[c],idx=0;Q5 Q1*row=&w[x*m];Q1 Ja=1e32;Q3(Q0 p=0;p<k;++p){Q0 j=freeCol[p];Q1 z=row[j]-u[x]-v[j];if(z<dist[j]){dist[j]=z;Xw[j]=c;}if(dist[j]<Ja||(dist[j]==Ja&&mate[j]<0))
Ja=dist[j],idx=p;}Q3(Q0 p=0;p<=m-k;++p){Q0 j=visited[p];u[mate[j]]+=Ja;v[j]-=Ja;}Q3(Q0 p=0;p<k;++p)dist[freeCol[p]]-=Ja;c=freeCol[idx];freeCol[idx]=freeCol[--k];}Jk(mate[c]>=0);Jk(c!=m){mate[c]=mate[Xw[c]];c=Xw[c];}}Q3(Q0 j=0;j<m;++j)from[ids[j]]=ids[mate[j]];}Qz match(){Q0 k=(Q0)J4.Qk(),tin[N]{},low[N],stack[N],top=0,tick=0,total=0;J0 on[N]{};from.resize(k);iota(from.Qq(),from.X0(),0);Q7 visit=[&](Q7&&self,Q0 i)->Qz{
stack[top++]=i;on[i]=Jo;low[i]=tin[i]=++tick;Q3(Q0 j=0;j<k;++j)if(J4[i].accepts(J4[j].at)){if(!tin[j])self(self,j),low[i]=Jg(low[i],low[j]);Jr if(on[j])low[i]=Jg(low[i],tin[j]);}if(low[i]!=tin[i])Q2;Ql<Q0>ids;do{Q0 j=stack[--top];ids.Xb(j);on[j]=Qj;}Jk(ids.back()!=i);if(ids.Qk()>1){sort(ids.Qq(),ids.X0());total+=(Q0)ids.Qk();assign(ids);}};Q3(Q0 i=0;i<k;++i)if(!tin[i])visit(visit,i);st.Jn=Jb(st.Jn,total);++st.match;}
Qz evaluate(){Q0 k=(Q0)J4.Qk(),id[N]{},c=0;Q3(Q0 i=0;i<k;++i)if(from[i]!=i&&!id[i]){++c;Q0 Qk=0;Q3(Q0 j=i;!id[j];j=from[j])id[j]=c,++Qk;st.maxCycle=Jb(st.maxCycle,Qk);}if(!c){lambda=1+(lambda-1)*.5;Q2;}st.cycles+=c;Ql<Xh>own(c+1);Ql<ll>cross((c+1)*(c+1));Q7 Xm=[&](Q0 i,Q0 j)->ll&{Q2 cross[i*(c+1)+j];};ll dl[N]{},predicted=0;Xh all;Q3(Q0 j=0;j<k;++j)if(Q0 t=id[j]){Q7&v=J4[j],&u=J4[from[j]];
Edge x=ports(u,v),y=ports(v,v);dl[j]=u.out-v.out;ll dp=u.pin-v.pin;predicted+=linear2(u,v);own[t].add({x.Jc-y.Jc,x.Jv-y.Jv,dp*v.Jz+dl[j]*v.suffix});Q3(Q0 i=0;i<j;++i)if(Q0 h=id[i]){ll dc=dl[i]*dp;if(h==t)own[t].c+=dc;Jr Xm(h,t)+=dc,Xm(t,h)+=dc;}}Q3(Q0 i=1;i<=c;++i){all.add(own[i]);Q3(Q0 j=1;j<i;++j){all.c+=Xm(i,j);st.maxCross=Jb(st.maxCross,abs(Xm(i,j)));}}st.maxError2=Jb(st.maxError2,abs(predicted-2*all.c));
J0 over=src.Qd+all.c>Q6;st.wholeOver+=over;lambda=over?Jg(256.,lambda*1.6):Jb(1.,lambda*.82);Q7 Qp=[&](Xh z){if(src.Qd+z.c>Q6||src.Qi+z.g<=0)Q2-1e99;Q2 log(Q1(src.Qi+z.g))-2e-6*(src.Jv+z.r)
-(src.Qd+z.c)/Q1(Q6);};Q1 top=src.Qp();Ql<char>X5(c+1,1),X1;Xh result;Q7 Xo=[&](Xh z){Q1 Jt=Qp(z);if(Jt>top+1e-14){top=Jt;X1=X5;result=z;}};Xo(all);if(opt.subsets&&c>=2){if(c<=10){Q7 walk=[&](Q7&&self,Q0 i,Xh z)->Qz{if(i>c){Xo(z);Q2;}X5[i]=0;self(self,i+1,z);X5[i]=1;z.add(own[i]);Q3(Q0 j=1;j<i;++j)if(X5[j])z.c+=Xm(i,j);self(self,i+1,z);};walk(walk,1,Xh{});}Jr{
Q3(Q0 dir:{-1,1}){fill(X5.Qq(),X5.X0(),dir<0);Xh Qw=dir<0?all:Xh{};Ql<Xh>inc=own;if(dir<0)Q3(Q0 i=1;i<=c;++i)
Q3(Q0 j=1;j<=c;++j)inc[i].c+=Xm(i,j);Q3(Q0 Ja=1;Ja<c;++Ja){Q0 Jj=0;Q1 mx=-1e100;Q3(Q0 j=1;j<=c;++j)if(J0(X5[j])==(dir<0)){Q7 z=inc[j];Q1 Qd=z.c/Q1(Q6);Q1 w=dir*(z.g/Q1(Jb(1,src.Qi+Qw.g))-2e-6*z.r-Qd);if(src.Qd+Qw.c+dir*z.c>Q6)w-=1+Jb(0.,dir*Qd);if(w>mx)mx=w,Jj=j;}X5[Jj]^=1;Qw.add(inc[Jj],dir);Xo(Qw);Q3(Q0 j=1;j<=c;++j)inc[j].c+=dir*Xm(j,Jj);}}}}if(X1.empty())Q2;
Jx r=src;Q3(Q0 j=0;j<k;++j)if(id[j]&&X1[id[j]]){Q0 t=J4[j].at,b=J4[from[j]].at;copy_n(src.a.Qq()+b,d,r.a.Qq()+t);++st.moves;st.far=Jb(st.far,abs(t-b));}r.Xu();if(r.Qd!=src.Qd+result.c||r.Qi!=src.Qi+result.g||r.Jv!=src.Jv+result.r)
Q2;if(r.Qd<=Q6&&r.Qp()>src.Qp()){record(r);++st.wins;st.subset+=J0(Qy(X1.Qq()+1,X1.X0(),0));}}Stats run(Q1 Q9){if(Qr.Qd>Q6)Q2 st;Q3(Q0 it=0;it<opt.maxRounds&&Qc()<Q9;++it){++st.passes;if(!select(it))Q4;match();evaluate();}Q2 st;}};J3 Stats run(Q1 Q9,Options opt={}){Solver s;s.opt=opt;Q2 s.run(Q9);}}Qx slot13{Qv Space{Q0 movable=0,distant=0,Jd=0;J0 sparse()Q5{
Q2 3*movable<=2*n&&distant>=2;}};J3 Space probe(Q5 Jx&r){Q0 where[N],Qm[N],Qo[N],Qy[N]{};Q3(Q0 t=1;t<=n;++t)where[r.a[t]]=t;Q3(Q0 t=1;t<=n;++t){Q0 x=r.a[t];Qm[t]=lo[x];Qo[t]=hi[x];Q3(Q0 y:pred[x])Qm[t]=Jb(Qm[t],where[y]+1);Q3(Q0 y:succ[x])Qo[t]=Jg(Qo[t],where[y]-1);Qy[t]=Qy[t-1]+(t-Qm[t]>=2||Qo[t]-t>=2);}Space f;Q0 J9=0,Qf=Jb(2,Q0(sqrt(n)*2));Q3(Q0 t=1;t<=n;++t)if(Qy[t]!=Qy[t-1]){
Q0 l=Qm[t],h=Qo[t];if(Qy[h]-Qy[l-1]<=1)Q4;++f.movable;if(!J9)J9=t;f.Jd=t-J9;if((t-l>=Qf&&Qy[t-Qf]!=Qy[l-1])||
(h-t>=Qf&&Qy[h]!=Qy[t+Qf-1]))++f.distant;}Q2 f;}}Qx pinDP{using I=ll;using M=Xf;J3 M bit(Q0 i){Q2 1ULL<<i;}J3 Q0 J9(M x){Q2 __builtin_ctzll(x);}Qv Portals{static Jy Q0 H=16,L=24;Qv Jf{M a[8]{};Qz flip(Q0 i){a[i>>6]^=bit(i&63);}J0 Xo(Q0 i)Q5{Q2(a[i>>6]>>(i&63))&1;}J0 intersects(Q5 Jf&b)Q5{M x=0;Q3(Q0 i=0;i<8;++i)x|=a[i]&b.a[i];Q2 x!=0;}};
Qv Node{M hash;Qg g,key;Q0 par;int16_t Qs,runs;};Qv Link{int16_t j;uint16_t par;};bitset<N>direct[N];Q0*seed;Q1 Q9;Ql<Node>Qw,Xe;Ql<Link>hist;Ql<Jf>rem,rem2;Q0 Ja,Qa;static Jy Q0 cap=H,Kout=10;Q0 job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],latest[N],np[N],list[N][L],stamp[N],seen[N]{},version=0;Jf pre[N];M id[N];Qg J8[N][N],shift[N][N],bonus[N],future[N][N];Q1 mult;Qz init(){mt19937_64 J7(7712345);
Q1 den=Jb(1.,::Qr.Qi*.001);mult=den/Q6;job[0]=job[n+1]=0;po[0]=pp[0]=0;Q3(Q0 j=1;j<=n;++j){id[j]=J7();pre[j]={};Q0 u=job[j]=seed[Ja==1?j:n+1-j];o[j]=Ja==1?len[u]:J1[u];p[j]=Ja==1?J1[u]:len[u];lo[j]=Ja==1?(::lo)[u]:n+1-(::hi)[u];hi[j]=Ja==1?(::hi)[u]:n+1-(::lo)[u];po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];latest[j]=0;Q3(Q0 i=1;i<j;++i)if(Ja==1?direct[u][job[i]]:direct[job[i]][u]){pre[j].flip(i);lo[j]=Jb(lo[j],lo[i]+1);latest[j]=i;}}
Q3(Q0 j=n;j>=1;--j)Q3(Q0 i=1;i<j;++i)
if(pre[j].Xo(i))hi[i]=Jg(hi[i],hi[j]-1);Qg base[N];Q7 Qd=[&](Q0 i,Q0 j){if(Ja<0)swap(i,j);Q2 Qg(2e-6*den*::J8[job[i]][job[j]].Jv-.001*::J8[job[i]][job[j]].Jc);};Q3(Q0 i=0;i<=n;++i)base[i]=Qd(i,i+1);Q3(Q0 i=0;i<=n;++i)Q3(Q0 j=1;j<=n+1;++j){J8[i][j]=Qd(i,j)-.5f*(base[i]+base[j-1]);if(i==j||pre[i].Xo(j))J8[i][j]=1e6f;if(i>=1&&j<=n)shift[i][j]=j<=i?0.f:Qg(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));}{Q0 Xq[N];
Q3(Q0 j=1;j<=n;++j){Q0 nc=0;Q3(Q0 k=1;k<=n;++k)if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].Xo(k))
Xq[nc++]=k;Q0 X1=Jg(18,nc);if(X1<nc)nth_element(Xq,Xq+X1,Xq+nc,[&](Q0 x,Q0 y){Q2 J8[j][x]<J8[j][y];});if(j!=n)Xq[X1++]=j+1;Q3(Q0 t=lo[j];t<=hi[j];++t){if(t==n){future[t][j]=J8[j][n+1];Q4;}Qg Qd=19;Q3(Q0 i=0;i<X1;++i){Q0 x=Xq[i];if(x>t&&lo[x]<=t+1)
Qd=Jg(Qd,J8[j][x]+Jb(-6.f,shift[t+1][x]));}future[t][j]=Jb(Qd,-19.f);}}}fill_n(stamp,n+1,0);}Qz propose(Q0 Qs,Q0 t){if(stamp[Qs]==t)Q2;stamp[Qs]=t;Qg Qr[L+1];Q0*dst=list[Qs],k=0;Q3(Q0 j=t;j<=n;++j){if(lo[j]>t)Q4;Qg Qp=J8[Qs][j]+bonus[j];if(k==Kout&&Qp>=Qr[k-1])Q4;Q0 b=Jg(k,Kout-1);Jk(b>0&&Qp<Qr[b-1]){Qr[b]=Qr[b-1];dst[b]=dst[b-1];--b;}dst[b]=j;Qr[b]=Qp;if(k<Kout)++k;}np[Qs]=k;}
Q0 pass(Qg bias,Qg lag){init();Qw.resize(Qa);Xe.resize(size_t(Qa)*(Kout+H+4));hist.resize(size_t(n)*Qa);rem.resize(Qa);rem2.resize(Qa);M hash=0;Jf orig{};Q3(Q0 i=1;i<=n;++i)orig.flip(i);rem[0]=orig;Qw[0]={0,0,0,0,0,0};Q0 Jn=1,Xc=0,Qs=0,par=0;Qg Qr=-1e-4f;Q3(Q0 t=1;t<=n;++t){if(Qc()>=Q9)Qu;Q0 nc=0,X1=-1;hash^=id[t];Q3(Q0 j=t;j<=n;++j){Qg J1=shift[t][j];bonus[j]=Jb(-12.f,J1)*.8f+Qg(j-t)*.025f;}
Q3(Q0 i=0;i<Jn;++i)propose(Qw[i].Qs,t);Q3(Q0 Qn=0,X0;Qn<Jn;Qn=X0){X0=Qn+1;Jk(X0<Jn&&Qw[Qn].hash==Qw[X0].hash)++X0;Q7&r=rem[Qn];Q0 diff[2*H+1],so[2*H+1],sp[2*H+1],num=0,Xd=0;so[0]=sp[0]=0;Q3(Q0 k=0;k<8;++k)Q3(M x=orig.a[k]^r.a[k];x;x&=x-1){Q0 j=64*k+J9(x);diff[num]=j;Q0 s=j<t?1:-1;so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;if(s>0&&hi[j]<=t)Xd=j;++num;}if(hi[t]==t&&r.Xo(t))Xd=t;
Q0 old=num/2,add=r.Xo(t);diff[num]=n+2;++version;Q7 emit=[&](Q0 j){if(seen[j]==version)Q2;seen[j]=version;if(!r.Xo(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r))Q2;Q0 h=old+add-(j<=t);if(h>cap)Q2;Q0 k=Qn;Qg g=Qw[Qn].g+J8[Qw[Qn].Qs][j];Q3(Q0 i=Qn+1;i<X0;++i){Qg v=Qw[i].g+J8[Qw[i].Qs][j];if(v<g)g=v,k=i;}Q0 at=0;Jk(diff[at]<j)++at;g+=shift[t][j]+Qg(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));M code=Qw[Qn].hash^id[j];
if(code==hash){Qg f=g+J8[j][t+1];if(f<Qr)Qr=f,Xc=t,Qs=j,par=k;if(j==t)X1=nc;}Q0 open=Qw[Qn].runs+(j>1&&r.Xo(j-1));Q0 run=open-(j!=n&&!r.Xo(j+1));Qg key=g+bias*open+lag*h;key+=.75f*future[t][j];Xe[nc++]={code,g,key,k,int16_t(j),int16_t(run)};};if(Xd){emit(Xd);Q4;}Q3(Q0 j=0;j<old;++j)emit(diff[j]);emit(t);if(t<n)emit(t+1);Q3(Q0 i=Qn;i<X0;++i){Q0 x=Qw[i].Qs;if(x<n)emit(x+1);Q3(Q0 b=0;b<np[x];++b)emit(list[x][b]);}}
if(!nc)Qu;if(X1>=0)Xe[X1].key=-1e8f;Jn=Jg(Qa,nc);if(Jn<nc)nth_element(Xe.Qq(),Xe.Qq()+Jn,Xe.Qq()+nc,[](Q7&a,Q7&b){Q2 a.key<b.key;});copy_n(Xe.Qq(),Jn,Qw.Qq());sort(Qw.Qq(),Qw.Qq()+Jn,[](Q7&a,Q7&b){Q2 a.hash<b.hash;});Q3(Q0 i=0;i<Jn;++i){Q7 x=Qw[i];hist[Qa*(t-1)+i]={x.Qs,uint16_t(x.par)};rem2[i]=rem[x.par];rem2[i].flip(x.Qs);}orig.flip(t);rem.swap(rem2);}if(!Xc)Q2 0;
Jx candidate=::Qr;Q3(Q0 t=Xc;t>=1;--t){candidate.a[Ja==1?t:n+1-t]=job[Qs];if(t>1){Q7 h=hist[Qa*(t-2)+par];par=h.par;Qs=h.j;}}if(!rescue13::valid(candidate))Q2 0;candidate.Xu();record(candidate);Q2 1;}Qz run(Q1 stop){Q3(Q0 x=1;x<=n;++x)Q3(Q0 y:pred[x])direct[x].set(y);seed=::Qr.a.data();Q9=stop;Q3(Q0 i=0;Qc()<Q9;++i){Ja=i&1?-1:1;Qa=Jg(8000,512*(1+i/2));J0 mild=J6::Jl.Qk()<=.12*n;
Qg bias=mild?14.f:24.f,lag=mild?5.5f:9.f;if(i%4>=2)bias*=.7f,lag*=.7f;pass(bias,lag);}}};Qz retry(Q1 X0){if(Qc()>=X0)Q2;Q7 p=new Portals;p->run(X0);delete p;}}Qx slot13{J3 Qz tail(Q1 Q9){Q1 now=Qc();if(now>=Q9)Q2;Q1 Qa=Q1(J6::Jl.Qk())/n;Q1 frac=X6(0.14+1.8*Jb(0.,Qa-0.32),0.14,1.);Q1 X0=Q9-(probe(Qr).sparse()?.045:0.);Q0 pins=0;
Q3(Q0 x=1;x<=n;++x)pins+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;if(pins){pinDP::retry(X0);if(Qc()<Q9&&probe(Qr).sparse())run(Q9);Q2;}relink::search(now+frac*Jb(0.,X0-now));if(frac<1)relink::polish(X0,Qa<.17);if(Qc()<Q9&&Qr.Qd<=Q6&&probe(Qr).sparse())
run(Q9);Jr relink::search(Q9);}}Qx twin{Qv Arm{Q0 cut,outer,x;Qg Jt;};Arm J9[N],second[N];Qg tile[N][N],jit[32768],X4,beta;Q0 blocker[N],ref;Q0 hits;Qz J1(){ref=Jb(1,Qw.Qi);Q5 Qg Jv=ref*2.e-9f;Q3(Q0 i=0;i<=n;++i)
Q3(Q0 j=0;j<=n;++j)tile[i][j]=.001f*J8[i][j].Jc-Jv*J8[i][j].Jv;beta=Qg(.001*ref/Q6);}J3 Qg Xi(){Q2 X4*jit[J7(32768)];}Ju<J0 Qm>
J3 Q0 half(Q0 t,Q0 Qf,Q0 cap,Arm*out){Q5 Q7&p=Qw.a;Q7 at=[&](Q0 side){Q2 Qm?t+1-side:t+side;};Q7 arc=[&](Q0 i,Q0 j){Q2 Qm?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];};Q0 Jd=Jg(Qf,Qm?t:n-t),room=Jd,scan=0,Qy=1;out[0]={t,t,p[at(1)],Xi()};Q3(Q0 u=1;u<Jd&&u<=cap;++u){Q0 j=at(u),x=p[j];room=Jg(room,Qm?j-lo[x]:hi[x]-j);if(room==0)Qu;Q0 split=Qm?t-u:t+u;
ll o=Qh[split]-Qh[t],h=Q8[split]-Q8[t];Q0 Qs=Jg(Jd,u+room),Jj=0;Qg Xs=-1.e30f;Q3(Q0 k=u+1;k<=Qs;++k){Q0 i=at(k),v=p[i];if(Qm?i+u>hi[v]:i-u<lo[v])Qu;if(k>scan){Q0 bound=k;if Jy(Qm){Q3(Q0 y:succ[v])if(X3[y]<=t)bound=Jg(bound,t+1-X3[y]);}Jr{Q3(Q0 y:pred[v])if(X3[y]>t)bound=Jg(bound,X3[y]-t);}blocker[k]=bound;scan=k;}if(blocker[k]<=u)Qu;Q0 X0=Qm?i-1:i;
ll Qd=o*(Q8[X0]-Q8[split])-h*(Qh[X0]-Qh[split]);if(!Qm)Qd=-Qd;Qg z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*Qd+Xi();if(z>Xs)Xs=z,Jj=k;}if(Jj)out[Qy++]={split,Qm?t-Jj:t+Jj,p[at(u+1)],Xs-arc(u,u+1)};}Q2 Qy;}J3 Qz draw(Q0 t,Q0 r,Q0 cap){Q5 Q7&a=Qw.a;if(lo[a[t]]==t&&hi[a[t+1]]==t+1)Q2;Q0 A=half<Jo>(t,r,cap,J9);Q0 B=half<Qj>(t,r,cap,second);if(A+B==2)Q2;Qg top=-1.e30f;Q0 ai=0,bi=0;
Q3(Q0 i=0;i<A;++i){Q5 Arm&u=J9[i];Q3(Q0 j=0;j<B;++j){
#ifdef TWIN_ONE
if(i&&j)Qu;
#endif
Q5 Arm&v=second[j];Qg z=u.Jt+v.Jt+tile[u.x][v.x];if(z>top)top=z,ai=i,bi=j;}}if(!ai&&!bi)Q2;Q7[b,l,x,lv]=J9[ai];Q7[c,h,y,rv]=second[bi];Q7 rotation=[](Q0 i,Q0 j,Q0 k){Q2(Qh[k]-Qh[j])*(Q8[j]-Q8[i])
-(Q8[k]-Q8[j])*(Qh[j]-Qh[i]);};ll dc=rotation(l,b,t)+rotation(t,c,h);if(Qw.Qd+dc>Q6)Q2;Q0 g=0,s=0;Q7 diff=[&](Q0 u,Q0 v,Q0 i,Q0 j){g+=J8[a[i]][a[j]].Jc-J8[a[u]][a[v]].Jc;s+=J8[a[i]][a[j]].Jv-J8[a[u]][a[v]].Jv;};diff(t,t+1,b,c+1);if(ai){diff(l,l+1,l,b+1);diff(b,b+1,t,l+1);}if(bi){diff(c,c+1,c,h+1);diff(h,h+1,h,t+1);}Q0*p=Qw.a.data()+1;if(ai)rotate(p+l,p+b,p+t);if(bi)rotate(p+t,p+c,p+h);Qw.Qd+=dc;Qw.Qi+=g;
Qw.Jv+=s;X9(l+1,h);++hits;
#ifdef TWIN_VERIFY
Jx check=Qw;check.Xu();assert(check.Qd==Qw.Qd&&check.Qi==Qw.Qi&&check.Jv==Qw.Jv);Q3(Q0 i=1;i<=n;++i){Q0 u=a[i];assert(lo[u]<=i&&hi[u]>=i&&X3[u]==i);Q3(Q0 v:pred[u])assert(X3[v]<i);}
#endif
record(Qw);}Qz run(Q1 Q9){Qw=Qr;X9(1,n);Q3(Q0 i=0;i<32768;++i)jit[i]=Qg(-log(-log((i+.5)/32768.)));J1();J0 combine=J6::Jl.Qk()>.15*n;if(combine)Xr::Xy(Qw.Qi);Q0 circuit=0;Q0 spread=0;Q3(Q0 i=1;i<=n;++i)spread+=hi[i]-lo[i];Q5 Q1 openness=spread/Q1(n*n);Q1 Qn=Qc(),Xj=0;hits=0;Q0 Xa=0;Q3(Q1 now=Qn;now<Q9;now=Qc()){Q1 t=(now-Qn)/(Q9-Qn);
if(abs(ref-Qw.Qi)>.009*Jb(1,Qw.Qi))J1();if(Xa>=4096){Q1 Xk=(.28+.20*openness)*exp(-3.8*t);Xj=X6(Xj*.975+X6(log(Xk*Xa/(hits+.1))*.11,-.11,.11),-1.3,1.);hits=Xa=0;}X4=Qg(12.5*exp(-1.9*t+Xj));Q3(Q0 q=0;q<128;++q){Q0 j=1+J7(n-1),v=J7(20);Q0 r=v<5?5:v<11?11:v<16?22:v<19?40:85;draw(j,r,v>=16&&J7(2)?5:r);}Xa+=128;if(combine){if((++circuit&511)==0)Xr::Xy(Qw.Qi);
Q1 Jw=X6(X4/(.001*ref*Jp),.025,.62);Q3(Q0 s=0;s<8;++s){Q0 h=Xr::choose(0,n);Q0 v=J7(12),Qf=v<4?-1-J7(4):v<6?19:9;Q1 heat=Jw*1.4;Q1 Jq=.70+.03*J7(11);Xr::descend(h,3+Q0(8*t),Qf,Jq,.03+.14*heat,heat,0);}}}}}Qz optimizeRoute(){Q1 Qn=Qc(),Jd=Xp-Qn;if(Jd<0.12)Q2;Qe::priceArcs();J6::solve(Qj,76,Qn+0.080*Jd);J6::solve(Jo,76,Qn+0.160*Jd);
Q1 freedom=Q1(Qe::numArcs)/n/(n-1);Q1 open=X6((freedom-0.40)/0.54,0.0,1.0);Qn=Qc();Jd=Xp-Qn;if(Jd<=0)Q2;Q7 Q9=[&](Q1 f){Q2 Qn+Jd*f;};Q7 policy=Xr::schedule();Q1 routeEnd=0.81-open*0.07;J0 tight=Qr.Qd>.984*Q6||J5.Qd>.96*Q6;Q1 mix=(tight?.58:policy.pivotShare)*routeEnd;Q1 X0=Q9(mix);Qw=Qr;Q7 evaluateBand=[]{Jx trajectory=Qw;bandDP(Qr,5,Qj);
Qw=trajectory;};Q0 pins=0;Q3(Q0 i=1;i<=n;++i)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;J0 broad=open>.85&&J6::Jl.Qk()>.55*n;Xr::lens::style=broad&&!policy.bridgeWidth;if(!tight&&!pins)twin::run(X0);Jr{Xg::run(Q9(0.49*mix),0,Qn,X0);evaluateBand();Xg::run(Q9(0.81*mix),1,Qn,X0);evaluateBand();Xg::run(X0,2,Qn,X0);}Q0 Qa=policy.bridgeWidth;if(tight){flex=Jo;Xr::tide(Q9(.956),Qa);flex=Qj;}
Jr if(pins||J6::Jl.Qk()<=.15*n){if(broad||Qa)Xr::campaign(Q9(routeEnd),Qa);Jr Xr::tide(Q9(routeEnd),Qa);}if(!tight)Xr::orbit(Q9(Qa?.876:.948),Qa);slot13::tail(Xp);}Qz solve(){if(n<=10){enumerate(1,0,0,fixedCost,accumulate(J1+1,J1+n+1,0LL));Q2;}Xp=Jg(4.20,0.40+0.034*n);Xz=Q1(Q6);prepare();Q3(Q0 mode=0;mode<5;++mode)
Q3(J0 X7:{Qj,Jo})construct(X7,mode);J0 fixed=Jo;Q3(Q0 x=1;x<=n;++x)if(lo[x]<hi[x])fixed=Qj;if(fixed)Q2;if(Qr.Qd>Q6&&n<=20)minimumCost();if(Qr.Qd>Q6)bandDP(J5,5,Jo);Q3(Q0 run=0;Qr.Qd>Q6&&Qc()<Xp;++run){anneal(J5,Jg(Xp,Qc()+0.20),costScale*(run%2?9:2),0,Jo);if(Qr.Qd>Q6)bandDP(J5,6,Jo);if(Qr.Qd>Q6)rescue13::run(run,Xp);}if(Qr.Qd>Q6)Q2;
Jx fallback=Qr;optimizeRoute();Qr.Xu();if(Qr.Qd>Q6||!rescue13::valid(Qr)||Qr.Qp()<fallback.Qp())
Qr=fallback;}Q0 main(){readInput();solve();Q5 Q7&ans=Qr.Qd<=Q6?Qr:J5;Q3 (Q0 i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');Q2 0;}
