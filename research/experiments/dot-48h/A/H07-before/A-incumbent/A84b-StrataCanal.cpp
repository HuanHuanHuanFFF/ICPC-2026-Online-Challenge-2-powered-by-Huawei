#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#ifndef SEARCH_MS
#define SEARCH_MS 4460
#endif
namespace routing {using namespace std;using ll = long long;constexpr double deadline=SEARCH_MS*.001-.018;using Clock = chrono::steady_clock;auto startTime = Clock::now();
double seconds() {return chrono::duration<double>(Clock::now()-startTime).count();}constexpr int N=504;constexpr float neg=-1e20f;int n, m, Q, L[N], H[N], O[N], P[N], S[N][N], R[N][N];
ll B, c0;vector<int> out[N], in[N], topo;bitset<N> before[N], after[N];unsigned seed=172944199;inline unsigned rnd() {seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;return seed;}
inline int pick(int k) {return (uint64_t(rnd())*k)>>32;}inline float uniform01() { return (rnd()+1.)*2.3283064365386963e-10; }float noise[65536];unsigned short indexNoise;
inline float gumbel() {return noise[++indexNoise];}struct Input {char buf[1<<16];int k=0,s=0;inline int get() {if(k==s) k=0,s=fread(buf,1,sizeof buf,stdin);return k<s?buf[k++]:-1;}
ll read(bool real=false) {int c=get();while(c<=32 && c!=-1) c=get();ll v=0;while(c>='0' && c<='9') v=v*10+c-48,c=get();if(!real) return v;int d=1000;if(c=='.') {c=get();
while(c>='0' && c<='9') v=v*10+c-48,d/=10,c=get();}return v*d;}} io;struct Route {ll c;int g, e;int a[N], pos[N], u[N], v[N];void rebuild(int l,int r) {for(int i=l;i<=r;i++) {int x=a[i];
pos[x]=i;u[i]=u[i-1]+O[x];v[i]=v[i-1]+P[x];}}void count() {c=c0; g=Q; e=0;rebuild(1,n);for(int i=1;i<=n;i++) {int x=a[i-1], y=a[i];c+=1LL*u[i-1]*P[y]; g+=S[x][y]; e+=R[x][y];}}
double value() const {return g*exp(-double(c)/B-.000002*e);}} best, cheap, cur;double record=-1;void keep(const Route& t) {if(t.c<cheap.c) cheap=t;
if(t.c<=B && t.value()>record) best=t,record=t.value();}int fixedCount, openWindows;void input() {n=io.read();ll len=io.read(); B=io.read();for(int x=1;x<=n;x++) {Q+=io.read(true);
O[x]=io.read(); P[x]=io.read();c0+=len*P[x]+io.read()*O[x];}for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) S[i][j]=io.read(true);
for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) R[i][j]=io.read(true);m=io.read();for(int i=0;i<m;i++) {int x=io.read(),y=io.read();out[x].push_back(y);in[y].push_back(x);}int deg[N]={};
for(int i=1;i<=n;i++) {L[i]=io.read(); H[i]=io.read();openWindows+=H[i]-L[i]==n-1;deg[i]=in[i].size();if(!deg[i]) topo.push_back(i);}for(int i=0;i<n;i++) {int x=topo[i];vector<int> d;
for(int y:in[x]) before[x]|=before[y], before[x].set(y);for(int y=1;y<=n;y++) if(before[x][y]) d.push_back(L[y]);sort(d.begin(),d.end());int t=0;for(int j:d) t=max(t+1,j);L[x]=max(L[x],t+1);
for(int y:out[x]) if(!--deg[y]) topo.push_back(y);}for(int i=n-1;i>=0;i--) {int x=topo[i];vector<int> d;for(int y:out[x]) after[x]|=after[y], after[x].set(y);
for(int y=1;y<=n;y++) if(after[x][y]) d.push_back(H[y]);sort(d.rbegin(),d.rend());int t=n+1;for(int j:d) t=min(t-1,j);H[x]=min(H[x],t-1);fixedCount+=H[x]==L[x];}cheap.c=LLONG_MAX;
for(float& x:noise) x=-logf(-logf(min(uniform01(),.9999999f)));}double priorityPath[2][N];void pathPricing(bool rev) {for(int k=0;k<=512;k++) {double f[N]={};for(int i=0;i<n;i++) {
int x=topo[rev?i:n-1-i];double r=0;for(int y:rev?in[x]:out[x]) r=max(r,f[y]);double a=rev?O[x]:5.*P[x], b=rev?5.*P[x]:O[x];f[x]=r+512*a-k*(a+b);if(f[x]>=0) priorityPath[rev][x]=k/512.;}}}
void construct(bool rev,int mode) {int lb[N],ub[N],cnt[N]={},deg[N];bool used[N]={};Route t{};for(int i=1;i<=n;i++) {lb[i]=rev?n+1-H[i]:L[i]; ub[i]=rev?n+1-L[i]:H[i];++cnt[ub[i]];
deg[i]=rev?out[i].size():in[i].size();}int last=0;for(int k=1;k<=n;k++) {int end=k, space=1;while(end<n && (space-=cnt[end])>0) ++end, ++space;int x=0;double top=-1e100;
for(int y=1;y<=n;y++) if(!used[y] && !deg[y] && lb[y]<=k && ub[y]<=end) {int i=rev?y:last, j=rev?last:y;double ratio=double(P[y])/(P[y]+O[y]*.2)*(rev?-1:1);
double edge=(S[i][j]-.000002*(Q+85000.*n)*R[i][j])*1e-5;double val;if(mode==0) val=ratio;else if(mode==1) val=-ub[y]+.5*ratio;else if(mode==2) val=edge+ratio*1.45;else if(mode==3) val=edge;
else if(mode==4) val=rev?y:-y;else if(mode==5) val=priorityPath[rev][y]+.001*ratio;else val=priorityPath[rev][y]+edge*(mode==6?.075:.37);if(val>top) top=val,x=y;}if(!x) return;
t.a[rev?n+1-k:k]=last=x;used[x]=true; --cnt[ub[x]];for(int y:(rev?in[x]:out[x])) --deg[y];}t.count(); keep(t);}void exact(int k,ll c,int len,bitset<N> used) {static unsigned calls;
static bool expired;if(expired || c>B) return;if(!(++calls&4095) && seconds()>=deadline) {expired=true;return;}if(k>n) {cur.count(); keep(cur); return;}
for(int i=1;i<=n;i++) if(!used[i] && L[i]<=k && H[i]>=k && (before[i]&~used).none()) {cur.a[k]=i;used[i]=1;exact(k+1,c+1LL*len*P[i],len+O[i],used);used[i]=0;}}bool legal(const Route& s) {
int p[N]={};for(int i=1;i<=n;i++) {int x=s.a[i];if(x<1 || x>n || p[x] || i<L[x] || i>H[x]) return false;p[x]=i;}for(int i=1;i<=n;i++) for(int x:out[i]) if(p[i]>=p[x]) return false;Route t=s;
t.count();return s.c==t.c && s.g==t.g && s.e==t.e;}void rescueSlots(double until){constexpr int K=13;static ll dp[1<<K];static int sum[1<<K],from[1<<K];int place[N],cnt=0;
for(int i=1;i<=n;i++)if(L[cheap.a[i]]!=H[cheap.a[i]])place[cnt++]=i;for(int start=0;start<cnt && seconds()<until && record<0;start+=K/2){int m=min(K,cnt-start);if(m<2)break;
int id[N]={},x[K],need[K]={},allow[K]={};ll unary[K][K];auto slots=place+start;int pre=0,post=0;for(int i=0;i<m;i++){x[i]=cheap.a[slots[i]];id[x[i]]=1<<i;post+=P[x[i]];}for(int i=0;i<m;i++){
int v=x[i],l=L[v],r=H[v];for(int u:in[v]) {if(id[u])need[i]|=id[u];else l=max(l,cheap.pos[u]+1);}for(int u:out[v])if(!id[u])r=min(r,cheap.pos[u]-1);
for(int t=0;t<m;t++)if(l<=slots[t] && slots[t]<=r)allow[t]|=1<<i;}for(int i=0;i<m;i++){int p=slots[i];post-=P[x[i]];for(int j=0;j<m;j++)
unary[i][j]=1LL*P[x[j]]*(cheap.u[p-1]-pre)+1LL*O[x[j]]*(cheap.v[n]-cheap.v[p]-post);pre+=O[x[i]];}int full=(1<<m)-1;fill(dp+1,dp+full+1,LLONG_MAX);for(int s=0;s<full;s++)if(dp[s]!=LLONG_MAX){
int t=__builtin_popcount(s);for(int rem=allow[t]&~s;rem;rem&=rem-1){int j=__builtin_ctz(rem);if(need[j]&~s)continue;int u=s|(1<<j);ll cost=dp[s]+unary[t][j]+1LL*sum[s]*P[x[j]];if(cost<dp[u]){
dp[u]=cost;from[u]=j;sum[u]=sum[s]+O[x[j]];}}}if(dp[full]!=LLONG_MAX){Route t=cheap;int s=full;for(int i=m-1;i>=0;i--){int j=from[s];s^=1<<j;t.a[slots[i]]=x[j];}t.count();if(legal(t))keep(t);
}if(start+m==cnt)break;}}void minimumDP() {int size=1<<n;vector<ll> d(size,LLONG_MAX);vector<int> parent(size), sum(size);d[0]=c0;
for (int s=1; s<size; ++s) sum[s]=sum[s&(s-1)]+O[1+__builtin_ctz(s)];int need[N]{};for (int i=1; i<=n; ++i) need[i]=before[i].to_ulong()>>1;for (int s=0; s<size; ++s) {
if(!(s&4095) && seconds()>=deadline)break;if(d[s]>B)continue;int k=__builtin_popcount(s)+1;for (int rem=(size-1)^s; rem; rem&=rem-1) {int i=__builtin_ctz(rem)+1;
if ((need[i]&~s) || k<L[i] || k>H[i]) continue;int t=s|(1<<(i-1));ll z=d[s]+ll(sum[s])*P[i];if (z<d[t]) d[t]=z,parent[t]=i;}}if (d.back()<=B) {int t=size-1;
for (int i=n; i>0; --i) cur.a[i]=parent[t],t^=1<<(parent[t]-1);cur.count(); keep(cur);}}constexpr int K=24;struct List {int size,to[K];};List go[N], backTo[N];
float loss[N][N], original[N][N];double scale,slope,mult=1,price;bool wide, pinned;int quality;void market(const Route& t) {static float kernel[N][N], score[N][N];int cnt=0;double sum=0,sq=0;
quality=max(1,t.g);for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {bool ok=!i ? j && L[j]==1 : !j ? H[i]==n : i!=j && L[i]+1<=H[j] && H[i]+1>=L[j] && !before[i][j] && (after[i]&before[j]).none();
float w=S[i][j]-.000002*quality*R[i][j];score[i][j]=ok?w:neg;if(ok && i && j) ++cnt,sum+=w,sq+=double(w)*w;}cnt=max(1,cnt);double mean=double(t.u[n])*t.v[n]/n/n;
scale=max({10.,sqrt(max(0.,sq/cnt-pow(sum/cnt,2))),quality*mean*3/B});slope=quality/scale/B;float row[N]={},col[N]={},maxRow[N]={};for(int i=0;i<=n;i++) {float high=neg;
for(int j=0;j<=n;j++) if(score[i][j]>neg/2) {float cost=0;if(i && j) {int a=t.pos[i], b=t.pos[j], l=min(a,b),r=max(a,b)-1;auto delta=[&](int h) {ll u=t.u[h],v=t.v[h];
return (u-t.u[a])*P[i]-(v-t.v[a])*O[i]+(u-t.u[b])*P[j]-(v-t.v[b])*O[j];};ll d=min({delta(l),delta(r),delta((l+r)/2)});if(a>b) d+=1LL*O[i]*P[j]-1LL*O[j]*P[i];
cost=clamp(d*slope,-.18,1.65)+(wide?.0016f:.005f)*abs(b-a-1);}score[i][j]=score[i][j]/scale-cost;high=max(high,score[i][j]);}maxRow[i]=high;for(int j=0;j<=n;j++) {
float d=(score[i][j]-high)*8;kernel[i][j]=d<-30 ? 0:expf(d);}col[i]=1;}for(int k=0;k<10;k++) {float tmp[N]={};for(int i=0;i<=n;i++) {float z=0;for(int j=0;j<=n;j++) z+=kernel[i][j]*col[j];
row[i]=1/max(z,1e-19f);for(int j=0;j<=n;j++) tmp[j]+=kernel[i][j]*row[i];}for(int j=0;j<=n;j++) col[j]=1/max(tmp[j],1e-19f);}for(int i=0;i<=n;i++) {row[i]=maxRow[i]-.125f*logf(row[i]);
col[i]=-.125f*logf(col[i]);}for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {loss[i][j]=original[i][j]=row[i]+col[j]-(S[i][j]-.000002*quality*R[i][j])/scale;score[i][j]-=row[i]+col[j];}
for(int x=0;x<=n;x++) for(int rev=0;rev<2;rev++) {pair<float,int> rank[N];List& list=rev ? backTo[x] : go[x];int k=0;for(int y=0;y<=n;y++) {float z=rev?score[y][x]:score[x][y];
if(z>neg/2) rank[k++]={-z,y};}list.size=min(k,K);partial_sort(rank,rank+list.size,rank+k);for(int i=0;i<list.size;i++) list.to[i]=rank[i].second;}}
inline ll cross(const Route &s,int i,int j,int k) {return 1LL*(s.u[k]-s.u[j])*(s.v[j]-s.v[i])-1LL*(s.v[k]-s.v[j])*(s.u[j]-s.u[i]);}struct Move {int a,b,c,d;
inline ll charge(const Route& t) const {return cross(t,a,c,d)+(b==c?0:cross(t,a,b,c));}bool ok(const Route& t) const {if(b==c) {bool left=b-a<=d-c;if(left || openWindows!=n)
for(int i=a+1;i<=b;i++) {int x=t.a[i];if(H[x]<i+d-c) return false;if(left) for(int y:out[x]) if(t.pos[y]>b && t.pos[y]<=d) return false;}if(!left || openWindows!=n) for(int i=c+1;i<=d;i++) {
int x=t.a[i];if(L[x]>i-b+a) return false;if(!left) for(int y:in[x]) if(t.pos[y]>a && t.pos[y]<=c) return false;}} else {for(int i=a+1;i<=b;i++) {int x=t.a[i];if(H[x]<i+d-b) return false;
for(int y:out[x]) if(t.pos[y]>b && t.pos[y]<=d) return false;}for(int i=c+1;i<=d;i++) {int x=t.a[i];if(L[x]>i-c+a) return false;for(int y:in[x]) if(t.pos[y]>a && t.pos[y]<=c) return false;}}
return true;}template<class F> void arcs(F f) const {f(a,c); f(b,d); f(d,b==c?a:b);if(b!=c) f(c,a);}void play(Route& t) const {t.c+=charge(t);arcs([&](int i,int j) {
int x=t.a[i],y=t.a[i+1],z=t.a[j+1];t.g+=S[x][z]-S[x][y]; t.e+=R[x][z]-R[x][y];});if(b==c) rotate(t.a+a+1,t.a+b+1,t.a+d+1);else swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);t.rebuild(a+1,d);
#ifdef CHECK
if(!legal(t)) abort();
#endif
}};constexpr int Width=4,Limit=32;struct Arc {Move m;float key,gain;int port;};Route path;struct Node {Route& t=path;Move down;int paidG,paidE;ll paidC;void relocate(bool undo){
auto [a,b,c,d]=down;if(b==c) {if(undo)b=a+d-b;rotate(path.a+a+1,path.a+b+1,path.a+d+1);} else swap_ranges(path.a+a+1,path.a+b+1,path.a+c+1);path.rebuild(a+1,d);}void stash(){
paidG=t.g;paidE=t.e;paidC=t.c;}void restore(){t.g=paidG;t.e=paidE;t.c=paidC;}Arc next[Width];int root;float gain;} node[Limit];unsigned removed[N][N],lineage[Limit];
int previous[N], oldPos[N];float heat,credit;int radius,band,thin,cap,active;bool farStep, hot;float target;Arc answer;int winner;namespace Hull {
constexpr int fraction=93,factor=180,wideCap=68,off=73,fast=1,warm=0;
#define M19(...) do{}while(0)
int lengths[32][N],prob;unsigned salt=31174973;void setup(const Route& t){long wing=0;for(int i=1;i<=n;i++){int x=t.a[i],r=H[x],l=L[x];for(int y:out[x])r=min(r,t.pos[y]-1);
for(int y:in[x])l=max(l,t.pos[y]+1);int j=i;while(j<r && L[t.a[j+1]]<=j)++j;wing+=j-i;j=i;while(j>l && H[t.a[j-1]]>=j)--j;wing+=i-j;}int cap=wing>n*165?max(28,wideCap/2):wing>n*60?wideCap:n;
prob=clamp(fraction+(wing>n*165?-36:wing>n*60?-14:wing>n*30?0:18),0,100);
M19(cerr<<"wing "<<wing/double(n)<<" cap "<<cap<<" p "<<prob<<"\n");
for(int r=1;r<=25;r++)for(int q=1;q<=n;++q) lengths[r][q]=q<=cap?min(cap,max(r*r,r*r*factor/100)/q):0;}inline void shape(){if(hot&&!warm)return;salt^=salt<<13;salt^=salt>>17;salt^=salt<<5;
if(int(salt%100)>=prob)return;if(fast)radius=radius<=8?7:radius<=12?8:12;thin=-1;if(off>int((salt>>9)%100))farStep=false;}inline int reach(int q){
return thin<0?lengths[radius][q]:q<=thin?n:q<=radius?radius:thin;}inline int span(){return thin<0?lengths[radius][1]:thin?n:radius;}}struct Search {const Route& t;Node& state;int h;
Search(const Route& t,Node& state,int h):t(t),state(state),h(h) {}struct Side { float prev,to,from; int u,v; };Side side[N];int low,high;unsigned char ready[N];short lo[N],hi[N];int count=0;
float base,threshold=neg,amp=.033f+.58f*heat;unsigned mask;bool feasibleOnly=false;inline float old(int i) {return loss[t.a[i]][t.a[i+1]];}inline Side& use(int i) {if(!(ready[i]&1)) {
ready[i]|=1;side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]], t.u[i]-t.u[h],t.v[i]-t.v[h]};}return side[i];}inline const Side& nearby(int i) {if(i<low || i>high) {
if(i<low) low=i; else high=i;side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]], t.u[i]-t.u[h],t.v[i]-t.v[h]};}return side[i];}
float gate=hot?neg:nextafterf(target-.28f-3.f*heat,neg);inline void store(Move m,float key,float gain,int port) {if(key<=gate) {state.next[0]={m,key,gain,port};count=1;threshold=key;return;}
if(count==1 && state.next[0].key<=gate)count=0;threshold=max(threshold,gate);auto a=state.next;int k=min(count,Width-1);while(k && a[k-1].key<key) a[k]=a[k-1],--k;a[k]={m,key,gain,port};
if(count<Width) ++count;if(count==Width) threshold=a[Width-1].key;}template<bool checked> [[gnu::always_inline]] inline void triangle(int i,int j,const Side& u,const Side& v) {
float x=u.to,y=loss[t.a[i]][t.a[j+1]],z=v.from;ll dc=1LL*v.u*u.v-1LL*v.v*u.u;float gain=base+u.prev+v.prev-x-y-z-float(dc*price);float close=gain+(hot?heat*gumbel():0);
if(threshold>1e15f && close<=answer.key){++indexNoise;return;}float worst=max({0.f,x,y,z});float key=gain+credit*worst+amp*gumbel();if(close<=answer.key && key<=threshold) return;
int a=t.a[h],b=t.a[i],c=t.a[j];bool undo=mask && (removed[a][t.a[i+1]] | removed[b][t.a[j+1]] | removed[c][t.a[h+1]]) & mask;if(undo && (gain<=.00001f || close<=answer.key)) return;
Move m=h<i ? (i<j?Move{h,i,i,j}:Move{j,h,h,i}) : Move{i,j,j,h};if(!checked && !m.ok(t)) return;if(close>answer.key && (!feasibleOnly || t.c+m.charge(t)<=B)) {
winner=active; answer={m,close,gain,0};threshold=-neg;}if(!undo && key>threshold) store(m,key,gain,x==worst?a:y==worst?b:c);}void bridge(int a,int c,int len) {int b=a+len,d=c+len;
if(a<0 || d>n || b>=c) return;if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1 || (len>1&&(H[t.a[b]]<d || L[t.a[d]]>b))) {indexNoise+=1+hot;return;}int x=t.a[a], y=t.a[b], u=t.a[c], v=t.a[d];
float w[4]={loss[x][t.a[c+1]],loss[y][t.a[d+1]],loss[u][t.a[a+1]],loss[v][t.a[b+1]]};int z=max_element(w,w+4)-w;Move m{a,b,c,d};
float gain=state.gain+old(a)+old(b)+old(c)+old(d)-w[0]-w[1]-w[2]-w[3]-float(m.charge(t)*price);float close=gain+(hot?heat*gumbel():0);
float key=gain+credit*max(0.f,w[z])+(.033f+.58f*heat)*gumbel();if(close<=answer.key && key<=threshold) return;bool undo=false;
if(mask)m.arcs([&](int i,int j){undo|=bool(removed[t.a[i]][t.a[j+1]]&mask);});if((undo && (gain<=.00001f || close<=answer.key)) || !m.ok(t)) return;
if(close>answer.key && (!feasibleOnly || t.c+m.charge(t)<=B)) {winner=active; answer={m,close,gain,0};threshold=-neg;}if(!undo && key>threshold) {int p[]={x,y,u,v};store(m,key,gain,p[z]);}}
inline void centerScan() {int end=n;int maximum=min(h,Hull::span());for(int q=1;q<=maximum;q++){int i=h-q,x=t.a[i+1];end=min(end,h+H[x]-i-1);
for(int z:out[x])if(t.pos[z]>h)end=min(end,t.pos[z]-1);if(end<=h)break;int limit=min(end,h+(Hull::reach(q)));const auto& a=nearby(i);for(int j=h+1;j<=limit;j++){
if(L[t.a[j]]>j-q){end=j-1;break;}triangle<true>(j,i,nearby(j),a);}}}template<bool rev,bool center> void local() {static unsigned stamp,blocked[N];int bound=n;++stamp;
int size=(rev || center)?h:n-h;int maximum=min(size,Hull::span());for(int q=1;q<=maximum;q++) {int k=(rev || center)?h-q+1:h+q;int x=t.a[k];bound=min(bound,rev?k-L[x]:H[x]-k);
if(!bound) break;for(int y:rev?in[x]:out[x]) blocked[y]=stamp;int range=center?n-h:size-q;range=min({range,bound,Hull::reach(q)});int fixed=rev || center ? h-q:h+q;
const Side& e=nearby(fixed);for(int r=1;r<=range;r++) {int j=center?h+r:rev?h-q-r+1:h+q+r;int y=t.a[j];if((rev?H[y]-j:j-L[y])<q || blocked[y]==stamp) break;int other=rev?j-1:j;
const Side& f=nearby(other);if(rev || center) triangle<true>(other,fixed,f,e);else triangle<true>(fixed,other,e,f);}}}inline int cut(int y) const {return y ? t.pos[y]-1:n;}
inline void bounds(int b) {if(!(ready[b]&2)) {int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];for(int z:in[y]) l=max(l,t.pos[z]);for(int z:out[x]) r=min(r,t.pos[z]-1);lo[b]=l; hi[b]=r;ready[b]|=2;}}
inline bool possible(int a,int b,int c) {bounds(b);return a>=lo[b] && c<=hi[b];}template<bool rev> int wing(int *v,int k) {List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];pair<float,int> q[K];
int last=0;for(int j=0;j<p.size;j++) {int x=p.to[j],i=rev?t.pos[x]:cut(x);if(i==h) continue;Side &a=use(i);float d=(rev?a.from:a.to)-a.prev*.68f+.0018f*abs(i-h)+.01f*j;q[last++]={d,i};}
k=min(k,last);if(last>k) nth_element(q,q+k,q+last);for(int i=0;i<k;i++) v[i]=q[i].second;return k;}template<bool rev> inline void emitAt(int p,int q){int i=rev?n-q:p,j=rev?n-p:q;
triangle<false>(i,j,use(i),use(j));}template<bool rev> inline void fixedWing(int x,int *rhs,int nr){int h0=rev?n-h:h,p=rev?n-x:x;List& adj=rev?backTo[t.a[x+1]]:go[t.a[x]];
int k=min(9,adj.size),step=1+hot;auto other=[&](int i){int y=adj.to[i];return rev?n-t.pos[y]:cut(y);};if(p<h0){if(h0-p<=radius)return;auto inner=[&](int q){
if(m*3>=n && !possible(rev?h:p,rev?n-q:q,rev?x:h)){indexNoise+=step;return;}emitAt<rev>(p,q);};if(!rev)for(int a=0;a<nr;a++){int q=rhs[a];if(p<q && q<h0)inner(q);}
for(int a=0;a<k;a++){int q=other(a);if(p<q && q<h0)inner(q);}for(int z=1;z<=5;z++){inner(p+z);inner(h0-z);}return;}int last=p-h0>radius?h0-1:h0-radius-1;int first=max(p+1,h0+radius+1);
int low=0,high=n;if(m*3>=n){if(last>=0){bounds(h);low=rev?(x>=lo[h]?n-hi[h]:n+1):(x<=hi[h]?lo[h]:n+1);}if(first<=n){bounds(x);high=rev?(h<=hi[x]?n-lo[x]:-1):(h>=lo[x]?hi[x]:-1);}}
auto outer=[&](int q){if(q<=last){if(q<low){indexNoise+=step;return;}}else if(q>=first){if(q>high){indexNoise+=step;return;}}else return;emitAt<rev>(p,q);};
if(!rev)for(int a=0;a<nr;a++)outer(rhs[a]);for(int a=0;a<k;a++)outer(other(a));int head=max(1,first-p),end=min(5,n-p);int left=p-h0>radius?min(5,h0):0;
int goodR=min(end,high-p),goodL=min(left,h0-low);int stop=max(goodL,goodR);int debt=max(0,end-head+1)+left;for(int z=1;z<=stop;z++){if(head<=z && z<=end){
if(z<=goodR)emitAt<rev>(p,p+z);else indexNoise+=step;--debt;}if(z<=left){if(z<=goodL)emitAt<rev>(p,h0-z);else indexNoise+=step;--debt;}}indexNoise+=debt*step;}void remote(){
int l[K],r[K],k=active?5:7;int nl=wing<false>(l,k),nr=wing<true>(r,k);for(int a=0;a<nl;a++)fixedWing<false>(l[a],r,nr);for(int b=0;b<nr;b++)fixedWing<true>(r[b],nullptr,0);}void enumerate() {
for(Arc& a:state.next) a.key=neg;threshold=active+1<cap ? nextafterf(-.93f-heat*8,neg): -neg;if(!active)threshold=max(threshold,gate);low=high=h;mask=lineage[active];base=state.gain+old(h);
local<false,false>(); local<true,false>(); centerScan();if(farStep) {memset(ready,0,n+1);memset(ready+low,1,high-low+1);remote();}if(band) {int size=pinned && !active?3:2;
for(int i=max(0,h-band);i<=min(n,h+band);i++) {int a=min(h,i),c=max(h,i);for(int len=1;len<=size;len++) bridge(a,c,len),bridge(a-len,c-len,len);}List& p=go[t.a[h]];
for(int i=0;i<min(8,p.size);i++) {int j=cut(p.to[i]),a=min(h,j),c=max(h,j);bridge(a,c,1); bridge(a-1,c-1,1);}}}};namespace Roots {
struct Entry { unsigned long long tag; float debt; } cache[1<<15];inline unsigned long long key(int h) {unsigned long long x=cur.a[h]+(cur.a[h+1]<<9);
if(h)x|=(unsigned long long)cur.a[h-1]<<18;if(h+1<n)x|=(unsigned long long)cur.a[h+2]<<27;return x*0x9e3779b97f4a7c15ULL;}inline float get(unsigned long long x) {auto& e=cache[x>>49];
return e.tag==x?e.debt:0.f;}void note(unsigned long long x,bool success) {float d=get(x);cache[x>>49]={x,success?.18f*d:min(1.4f,.25f+.90f*d)};}}namespace Open {using U=unsigned long long;
struct Sample {U id;float cost;};Sample table[1<<17];inline Sample& find(U id) {return table[(id*0x9e3779b97f4a7c15ULL)>>(64-17)];}inline U code(const Route& t,const Arc& v) {U id=0;
v.m.arcs([&](int i,int j) {if(t.a[i]==v.port) id=1+v.port+(U(t.a[j+1])<<9)+(U(t.a[i+1])<<18)+(U(t.a[j])<<27);});return id;}U arrival[Limit];
inline void arrive(int idx,const Route& t,const Arc& v) {arrival[idx]=code(t,v);}inline void score(Node& u,int h,const Route& state) {if(active) {
if(active+1==cap && answer.key<=target)return;U id=arrival[active];Sample& e=find(id);float prior=e.id==id?e.cost:0;float offer=u.gain+credit*max(0.f,loss[u.root][u.t.a[h+1]]);
bool done=answer.key>target;float diff=done?0:clamp(u.next[0].key-offer,-1.0f,.55f);e={id,.48f*prior+.52f*diff};}if(active+1==cap || answer.key>target)return;
for(int i=0;i<Width && u.next[i].key>neg;i++) {Arc a=u.next[i];U id=code(state,a);Sample& e=find(id);if(e.id==id)a.key+=.94f*min(0.f,e.cost);int j=i;while(j && u.next[j-1].key<a.key)
u.next[j]=u.next[j-1],--j;u.next[j]=a;}}}namespace Pulse{constexpr int mid=54,challenge=44,finish=54,surcharge=0,deep=-50,maxD=30,borrow=0,chance=88;
#define M40(...) do{}while(0)
int id;float fee,elastic;bool on;inline void reset(bool burst,bool bond,float phase){id=bond||burst&&phase>.54f?2:burst?1:0;on=!hot&&int(Hull::salt%100)<chance;
fee=.01f*(id==2?finish:id==1?challenge:mid);elastic=id==2?.28f:1.f;}inline int count(int d){M40(if(!hot)++visits[id][0]);return on?min({30,maxD,d+borrow}):d;}
inline bool quit(float priority,int parent){if(!on)return false;int chain=__builtin_popcount(lineage[parent]);int discarded=active-chain;
float local=elastic*.001f*(surcharge*discarded+deep*chain);return priority<target-.28f-3.f*heat+max(0.f,fee+local);}}bool tree(int h,int depth) {cap=Pulse::count(depth);
auto context=Roots::key(h);node[0].root=cur.a[h];node[0].gain=0;target=heat*(hot?gumbel():logf(uniform01()));answer.key=target;indexNoise=rnd();int undoX[4*Limit],undoY[4*Limit],size=0;
for(active=0;active<cap;active++) {Node& u=node[active];M40(if(!hot)++Pulse::visits[Pulse::id][1]);const Route& here=active?path:cur;Search s{here,u,here.pos[u.root]};auto explore=[&]() {
auto beginNoise=indexNoise;s.enumerate();if(answer.key<=target || cur.c>B || here.c+answer.m.charge(here)<=B)return;Arc walk=answer;auto endNoise=indexNoise;indexNoise=beginNoise;
answer.key=target;Search retry{here,u,here.pos[u.root]};retry.feasibleOnly=true;retry.enumerate();if(answer.key>target) {Route alt=here;answer.m.play(alt);keep(alt);}answer=walk;
indexNoise=endNoise;};if(hot || !active)explore();else {auto id=Open::arrival[active];auto& e=Open::find(id);float past=id==e.id?min(0.f,e.cost):0.f;
float room=u.gain+credit*s.old(s.h)+past-target;int r=radius,b=band,q=thin;bool remote=farStep;if(room<-.06f && pick(5)) {radius=min(7,radius);band=thin=0; farStep=false;
} else if(past<-.29f && pick(3)) {int k=pick(5);if(k==0)farStep=true;else if(k==1 || pinned)band=16;else radius=max(radius,18);}explore();radius=r; band=b; thin=q; farStep=remote;}
if(!hot) Open::score(u,s.h,here);if(answer.key>target || active+1==cap) break;float priority=neg;int parent=-1;for(int i=0;i<=active;i++) if(node[i].next[0].key>priority)
priority=node[i].next[0].key,parent=i;if(parent<0 || priority<-.93f-heat*8) break;if(!hot && priority<target-.28f-3.f*heat)break;if(Pulse::quit(priority,parent)){
M40(++Pulse::visits[Pulse::id][2]);break;}if(!active){path=cur;node[0].stash();}else if(parent!=active){unsigned todo=lineage[active]&~lineage[parent];while(todo){
int j=31-__builtin_clz(todo);node[j].relocate(true);todo^=1u<<j;}todo=lineage[parent]&~lineage[active];while(todo){int j=__builtin_ctz(todo);node[j].relocate(false);todo&=todo-1;}
node[parent].restore();
#ifdef CHECK
if(!legal(path))abort();
#endif
}Node& p=node[parent];Arc v=p.next[0];if(!hot) Open::arrive(active+1,p.t,v);for(int i=1;i<Width;i++) p.next[i-1]=p.next[i];p.next[Width-1].key=neg;Node& child=node[active+1];
child.down=v.m; child.root=v.port; child.gain=v.gain;unsigned bit=1u<<(active+1);lineage[active+1]=lineage[parent]|bit;v.m.arcs([&](int i,int) {int x=p.t.a[i],y=p.t.a[i+1];removed[x][y]|=bit;
undoX[size]=x; undoY[size]=y; ++size;});v.m.play(child.t);child.stash();keep(child.t);}for(int i=0;i<size;i++) removed[undoX[i]][undoY[i]]=0;if(!hot) Roots::note(context,answer.key>target);
if(answer.key<=target) return false;M40(if(!hot){++Pulse::visits[Pulse::id][3];Pulse::visits[Pulse::id][4]+=active;Pulse::visits[Pulse::id][5]+=answer.gain>.00001f;});if(winner)cur=path;
answer.m.play(cur);keep(cur);return true;}bool joinPair(int root) {const int *a=cur.a;int bx=0,by=0,bh=0,port=0;float high=neg;auto d=[&](int x,int h) {int p=cur.pos[x];
return 1LL*(cur.u[h]-cur.u[p])*P[x]-1LL*(cur.v[h]-cur.v[p])*O[x];};auto trial=[&](int x,int y) {if(!x || !y)return;int i=cur.pos[x],j=cur.pos[y];if(abs(i-j)<2)return;
int l=a[i-1],r=a[i+1],u=a[j-1],v=a[j+1];float base=loss[l][x]+loss[x][r]+loss[u][y]+loss[y][v]-loss[l][r]-loss[u][v]-loss[x][y];ll fix=1LL*O[x]*P[y]-1LL*O[y]*P[x];auto insert=[&](int h) {
if(h==i || h==j || h+1==i || h+1==j)return;int q=h+1-(h>=i)-(h>=j);if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return;int b=a[h],c=a[h+1];ll dc=d(x,h)+d(y,h)+fix*(1+(i<j)-(h<j)-(h>=i));
float gain=base+loss[b][c]-loss[b][x]-loss[y][c]-float(dc*price);int p=l;float bad=loss[l][r];if(loss[u][v]>bad)p=u,bad=loss[u][v];if(loss[b][x]>bad)p=b,bad=loss[b][x];
if(loss[y][c]>bad)p=y,bad=loss[y][c];float key=gain+.82f*max(0.f,bad)+(.019f+.5f*heat)*gumbel();if(key<=high)return;auto where=[&](int z) {if(z==x)return q;if(z==y)return q+1;
int k=cur.pos[z];return k-(k>i)-(k>j)+2*(k>h);};for(int z:in[x])if(where(z)>=q)return;for(int z:out[x])if(where(z)<=q)return;for(int z:in[y])if(where(z)>=q+1)return;
for(int z:out[y])if(where(z)<=q+1)return;if(openWindows<n)for(int k=min({i,j,h+1});k<=max({i,j,h});k++){int z=a[k],t=where(z);if(t<L[z] || t>H[z])return;}high=key;bx=x;by=y;bh=h;port=p;};
for(int t=0;t<min(10,go[y].size);t++){int z=go[y].to[t];insert(z?cur.pos[z]-1:n);}for(int t=0;t<min(10,backTo[x].size);t++)insert(cur.pos[backTo[x].to[t]]);
for(int r=0;r<5;r++)insert(clamp((i+j)/2+pick(21)-10,0,n));};int x=a[root],y=a[root+1];for(int i=0;i<min(14,go[x].size);i++)trial(x,go[x].to[i]);
for(int i=0;i<min(14,backTo[y].size);i++)trial(backTo[y].to[i],y);if(!bx || high<-.65f-heat*8)return false;Route start=cur;auto costStart=start.c;double floor=heat*log(uniform01());
double prior=0;for(int i=0;i<=n;i++)prior-=loss[cur.a[i]][cur.a[i+1]];int count=0;for(int i=0;i<=n;i++){int z=start.a[i];if(i && z!=bx && z!=by)cur.a[++count]=z;
if(i==bh)cur.a[++count]=bx,cur.a[++count]=by;}cur.count();
#ifdef CHECK
if(count!=n || !legal(cur))abort();
#endif
keep(cur);tree(cur.pos[port],12);double value=(costStart-cur.c)*price;for(int i=0;i<=n;i++)value-=loss[cur.a[i]][cur.a[i+1]];if(value-prior<=floor){cur=start;return false;}return true;}
/*
链上反事实跳跃。把两个相隔很远的任务强制接成一条候选弧。 切口左边随首任务携带后继，右边随尾任务携带前驱。 扫描全部切口，同时决定两组非连续任务的迁移量。 记录优质解实际见过的相对次序，鼓励探索尚未出现的逆序。 新弧只在修复初段获得保护，所有次序最终均可重新改变。
*/
namespace Crossing {using Mask=bitset<N>;Mask witnessed[N];unsigned short attempts[N][N];float ceiling,remain;int family() {if(m*4<n || fixedCount*2>n)return 0;
int simple=0,inner=0,height=0,d[N]={};for(int x:topo) {int a=0,b=0;d[x]=1;for(int y:in[x]) {d[x]=max(d[x],d[y]+1);a+=(after[y]&before[x]).none();}
for(int y:out[x])b+=(after[x]&before[y]).none();simple+=a<=1 && b<=1 && a+b>0;inner+=a==1 && b==1;height=max(height,d[x]);}if(simple*3>=2*n && inner*6>=n)return 2;
return (simple*5>=2*n && inner*10>=n && height>=5) || (height>=14 && m<=3*n && inner*12>=n);}void observe(const Route& t) {Mask prefix;for(int i=1;i<=n;i++) {int x=t.a[i];
witnessed[x]|=prefix;prefix.set(x);}}struct Piece {ll fee;int u,v,x,y,len,l,h;float damage;int cuts;};inline Piece one(int x) {return {0,O[x],P[x],x,x,1,x?L[x]:-N,x?H[x]:N,0,0};}
inline Piece combine(const Piece& a,const Piece& b) {if(!a.len)return b;if(!b.len)return a;int x=a.y,y=b.x;bool changed=previous[x]!=y;float w=0;if(changed) {w=original[x][y];
w-=(1-remain)*max(0.f,w-ceiling);w-=original[x][previous[x]];}return {a.fee+b.fee+1LL*a.u*b.v,a.u+b.u,a.v+b.v, a.x,b.y,a.len+b.len,max(a.l,b.l-a.len),min(a.h,b.h-a.len),
a.damage+b.damage+w,a.cuts+b.cuts+int(changed)};}struct Jump {Mask push,pull;int l=0,r=0,k=0,x=0,y=0;double merit=-1e100;};void sweep(const Route& t,int l,int r,bool flip,bool fees,
float novelty,Jump& winner) {const int *a=t.a;int u=a[l],v=a[r],x=flip?v:u,y=flip?u:v;if(after[u][v] && (flip || (after[u]&before[v]).any()))return;Mask push=after[u],pull=before[v];
if(!pick(3)) {int span=min(r-l-1,1+pick(4));for(int i=l+1;i<=l+span;i++) {int z=a[i];if(pull[z])break;if(!fees && original[a[i-1]][z]>.48f && pick(3))break;push.set(z);push|=after[z];}}
if(!pick(3)) {int span=min(r-l-1,1+pick(4));for(int i=r-1;i>=r-span;i--) {int z=a[i];if(push[z])break;if(!fees && original[z][a[i+1]]>.48f && pick(3))break;pull.set(z);pull|=before[z];}}
static Piece stay[N],ride[N];int unseen[N];stay[l]=one(a[l-1]);ride[l]={};unseen[l]=flip && !witnessed[u][v];ll old=0;int sum=0;for(int i=l-1;i<=r+1;i++) {int z=a[i];
old+=1LL*sum*P[z];sum+=O[z];}for(int i=l+1;i<r;i++) {int z=a[i];stay[i]=stay[i-1];ride[i]=ride[i-1];if(push[z])ride[i]=combine(ride[i],one(z));else stay[i]=combine(stay[i],one(z));
unseen[i]=unseen[i-1]+int(push[z]?!witnessed[z][v]:!witnessed[u][z]);}Piece middle=combine(one(x),one(y));middle.damage=original[x][y]-original[x][previous[x]];Piece front{},tail=one(a[r+1]);
int fresh=0;float offset=fees?0.f:.115f*gumbel()-.16f*min(6,int(attempts[x][y]));for(int k=r-1;k>=l;k--) {if(k<r-1) {int z=a[k+1];if(pull[z])front=combine(one(z),front);
else tail=combine(one(z),tail);fresh+=pull[z]?!witnessed[u][z]:!witnessed[z][v];}int at=l-1+stay[k].len+front.len;if(at<middle.l || at>middle.h)continue;Piece left=combine(stay[k],front);
if(l-1<left.l || l-1>left.h)continue;Piece right=combine(ride[k],tail);if(at+2<right.l || at+2>right.h)continue;Piece all=combine(combine(left,middle),right);ll dc=all.fee-old;double key;
if(fees) {if(dc>=0)continue;key=-double(dc);} else {int count=fresh+unseen[k];float explore=novelty*count/(count+12.f);int carried=ride[k].len+front.len;key=offset+explore-all.damage-price*dc
+.19f*min(2,carried)-.033f*max(0,all.cuts-6);}if(key>winner.merit) winner={push,pull,l,r,k,x,y,key};}}int jump(Route& t,bool fees,double end) {float avg=0;for(int i=0;i<=n;i++) {int x=t.a[i];
previous[x]=t.a[i+1];avg+=original[x][previous[x]];}ceiling=avg/(n+1)+.035f+.22f*uniform01();remain=.055f+.115f*uniform01();float novelty=.38f+1.02f*uniform01();
int trials=fees?min(360,2*n):46+pick(36);Jump win;for(int z=0;z<trials;z++) {if(!(z&7) && seconds()>=end)return 0;int i=1+pick(n),j;if(fees || !pick(5)) {
int width=pick(3)?min(n,12+pick(84)):n;j=max(1,i-1-pick(width));if(!pick(2)) {j=min(n,i+1+pick(width));swap(i,j);}} else {bool rev=pick(2);int x=t.a[i];const List& list=rev?backTo[x]:go[x];
if(!list.size)continue;int rank=pick(min(list.size,pick(3)?12:K));int y=list.to[rank];if(!y)continue;j=t.pos[y];if(rev)swap(i,j);if(i<j && pick(3))continue;}if(abs(i-j)<3)continue;
sweep(t,min(i,j),max(i,j),i>j,fees,novelty,win);}if(!win.l)return 0;Route next=t;int p=win.l;auto emit=[&](int l,int r,const Mask& group,bool take) {for(int i=l;i<=r;i++)
if(group[t.a[i]]==take)next.a[p++]=t.a[i];};emit(win.l+1,win.k,win.push,false);emit(win.k+1,win.r-1,win.pull,true);next.a[p++]=win.x;next.a[p++]=win.y;emit(win.l+1,win.k,win.push,true);
emit(win.k+1,win.r-1,win.pull,false);if(p!=win.r+1)return 0;next.count();if((fees && next.c>=t.c) || !legal(next))return 0;if(!fees && attempts[win.x][win.y]<1000)++attempts[win.x][win.y];
t=next;keep(t);return win.x;}}namespace Fee {Route t;int *a=t.a,*u=t.u,*v=t.v,*p=t.pos;double table[65536];int freeCount, slot[N];void save() {if(t.c>=cheap.c) return;t.count();
#ifdef CHECK
if(!legal(t)) abort();
#endif
if(legal(t)) keep(t);}inline bool check(int l,int i,int j,int r) {for(int k=l;k<i;k++) {int x=a[k];if(H[x]-k<r-i+1) return false;for(int y:out[x]) if(p[y]<=r && p[y]>=i) return false;}
for(int k=j;k<=r;k++) {int x=a[k];if(k-L[x]<j-l) return false;for(int y:in[x]) if(p[y]>=l && p[y]<j) return false;}int diff=r-j+1-(i-l);if(diff>0) {
for(int k=i;k<j;k++) if(k+diff>H[a[k]]) return false;} else if(diff<0) {for(int k=i;k<j;k++) if(k+diff<L[a[k]]) return false;}return true;}inline ll delta(int l,int i,int j,int r) {
ll oa=u[i-1]-u[l-1], ob=u[j-1]-u[i-1], oc=u[r]-u[j-1];ll pa=v[i-1]-v[l-1], pb=v[j-1]-v[i-1], pc=v[r]-v[j-1];return pa*(ob+oc)-oa*(pb+pc)+oc*pb-ob*pc;}
inline void apply(int l,int i,int j,int r,ll d) {int b[40];int ka=i-l,kc=r-j+1;for(int k=0;k<ka;k++) b[k]=a[l+k];for(int k=0;k<kc;k++) b[ka+k]=a[j+k];
if(kc!=ka) memmove(a+l+kc,a+i,(j-i)*sizeof(int));for(int k=0;k<ka;k++) a[r-ka+1+k]=b[k];for(int k=0;k<kc;k++) a[l+k]=b[ka+k];t.rebuild(l,r); t.c+=d;
#ifdef CHECK
Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c) abort();
#endif
}int mark[N],shadow[N],where[N],tick;template<int d> void drag(int l,int len,double temp){constexpr int Max=7;int queue[Max]={a[l]},hole[Max]={0},k=1;mark[a[l]]=++tick;
int extra=pick(5)?0:1+pick(2);int jump=pick(4)?0:1+pick(3);int skip=pick(16);if(skip>5) skip=0;int end=0;for(int s=1;s<len;s++) {int p0=l+d*s, x=a[p0];int low=d==1 ? L[x]-l:l-H[x];
bool wait=s<=extra;for(int y:(d==1?in[x]:out[x])) {if(mark[y]==tick) {wait=true; break;}int pos=d*(p[y]-l);if(pos>=0) low=max(low,where[y]+1);}if(wait) {if(k==Max)break;
queue[k]=x;hole[k++]=s;mark[x]=tick;} else {int z=0;while(z<k && hole[z]<low) ++z;if(z<k && (!skip || pick(8)>=skip)){if(jump && z+1<k) z+=pick(k-z);where[x]=hole[z]; shadow[hole[z]]=x;
for(int h=z+1;h<k;h++) hole[h-1]=hole[h];hole[k-1]=s;} else where[x]=s,shadow[s]=x;}for(int h=0;h<k;h++){int q=l+d*hole[h];if(q<L[queue[h]] || q>H[queue[h]])return;}end=s;}
if(!hole[0]) return;for(int h=0;h<k;h++) shadow[hole[h]]=queue[h];int r=l+d*end,lo=min(l,r),hi=max(l,r);ll diff=0,sz=0;for(int i=lo;i<=hi;i++) {int x=shadow[(i-l)*d];
diff+=sz*P[x]-1LL*(u[i-1]-u[lo-1])*P[a[i]]; sz+=O[x];}if(diff>0 && diff>temp*table[rnd()&65535]) return;for(int h=0;h<=end;h++) a[l+d*h]=shadow[h];t.rebuild(lo,hi); t.c+=diff;
#ifdef CHECK
Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c)abort();
#endif
}template<int d> void path(int l) {int x=a[l],last=d==1?H[x]:L[x];for(int y:(d==1?out[x]:in[x])) if(d*(p[y]-last)<=0) last=p[y]-d;if(d*(last-l)<1)return;ll dist[N];int parent[N];dist[l]=0;
int best=l;for(int j=l+d;j!=last+d;j+=d) {int y=a[j],first=d==1?max(l,L[y]):min(l,H[y]);for(int z:(d==1?in[y]:out[y])) if(d*(p[z]-first)>0) first=p[z];ll dx=(P[x]-P[y]),dy=(O[y]-O[x]);
int io=d==1?j-1:j;ll base=dx*u[io]+dy*v[io]+d*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);ll value=1LL<<58;int at=l;for(int i=first;i!=j;i+=d){int k=d==1?i:i-1;ll z=dist[i]-dx*u[k]-dy*v[k];
if(z<value) value=z,at=i;}dist[j]=value+base;parent[j]=at;if(dist[j]<dist[best])best=j;}if(best==l)return;int y=x;for(int i=best;i!=l;i=parent[i])swap(a[i],y);a[l]=y;
t.rebuild(min(l,best),max(l,best));t.c+=dist[best];
#ifdef CHECK
Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
#endif
}void paths(double end){Route init=cheap;for(int run=0;run<4;run++){ll c=t.c;for(int i=1;i<=n;i++){
if(i%8==0 && seconds()>=end)break; // 中途到期时同样复算并保留已得到的更低费用。
if(run%2) path<-1>(i); else path<1>(n+1-i);}save();if(record>=0 || (run%2 && c==t.c))break;}}void merge4(int lo,int hi,int mode) {constexpr int D=4, W=2*D+1, stride[]={W*W,W,1,0},M=W*W*W;
static ll dp[2][M];static unsigned char from[N][M];int color[N],idx[N],len[4]={},q[4][N],s[4][N]={},req[N][4]={};int div=pick(8)+3,gap=pick(11)+2,slack=pick(4);for(int i=lo;i<=hi;i++) {
int x=a[i],c=pick(div);if(mode==0) c=c<2?c:min(i-L[x],H[x]-i)<=slack?2:3;if(mode==1) c=c<2?c:2+pick(2);if(mode==2) c=c<2?c:2+(L[x]+H[x]>2*i);if(mode==3) c=pick(4);
if(mode!=3) for(int y:in[x]) if(p[y]>=lo && i-p[y]<=gap && (color[y]<2 || !pick(2))) c=color[y];color[x]=c;idx[x]=++len[c];q[c][len[c]]=x;s[c][len[c]]=s[c][len[c]-1]+O[x];
for(int y:in[x])if(p[y]>=lo)req[x][color[y]]=max(req[x][color[y]],idx[y]);}int goal=M/2,at[4]={};fill(dp[0],dp[0]+M,LLONG_MAX);dp[0][goal]=0;for(int j=lo;j<=hi;j++) {
int t0=(j-lo)&1,ori=color[a[j]];auto old=dp[t0],cur=dp[t0^1];fill(cur,cur+M,LLONG_MAX);for(int z=0;z<M;z++)if(old[z]!=LLONG_MAX){int h[4]={z/(W*W)-D,z/W%W-D,z%W-D,0};
int count[4]={at[0]+h[0],at[1]+h[1],at[2]+h[2],at[3]-h[0]-h[1]-h[2]};int sum=s[0][count[0]]+s[1][count[1]]+s[2][count[2]]+s[3][count[3]];for(int c=0;c<4;c++){
if(count[c]==len[c] || (c!=ori&&(h[c]==D||h[ori]==-D)))continue;int x=q[c][count[c]+1];if(j<L[x] || j>H[x])continue;int *r=req[x];
if(r[0]>count[0]||r[1]>count[1]||r[2]>count[2]||r[3]>count[3])continue;int id=z+stride[c]-stride[ori];ll val=old[z]+1LL*sum*P[x];if(val<cur[id])cur[id]=val,from[j][id]=c;}}++at[ori];}
ll old=0;for(int j=lo;j<=hi;j++) old+=1LL*(u[j-1]-u[lo-1])*P[a[j]];ll newC=dp[(hi-lo+1)&1][goal];if(newC>=old)return;int z=goal;for(int j=hi;j>=lo;j--) {int c=from[j][z];
z+=stride[color[a[j]]]-stride[c];a[j]=q[c][at[c]--];}t.rebuild(lo,hi); t.c+=newC-old;
#ifdef CHECK
Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
#endif
save();}void localDP(int tries,double end) {for(int j=0;j<tries && record<0 && seconds()<end;j++) {int width=min(n,64+pick(168)),l=1+pick(n-width+1);int mode=pick(10);
merge4(l,l+width-1,mode<5?0:mode<7?1:mode<9?2:3);}}void fuse(const Route& x,const Route& y,double end) {constexpr int W=16, M=1<<W;static int list[2][M],sum[2][M],who[N][W],req[N][W];
static ll dp[2][M];static unsigned char way[N][M];int L0[N],H0[N],color[N],enter[N],leave[N];for(int ext=2;ext>=0;ext--) {int cnt[N]={};for(int i=1;i<=n;i++){
L0[i]=max(L[i],min(x.pos[i],y.pos[i])-ext);H0[i]=min(H[i],max(x.pos[i],y.pos[i])+ext);++cnt[L0[i]];--cnt[H0[i]+1];}int peak=0;for(int i=1;i<=n;i++) peak=max(peak,cnt[i]+=cnt[i-1]);
if(peak<=W)break;if(!ext)return;}fill(leave,leave+n+1,0);int free=M-1;for(int i=1;i<=n;i++){free|=leave[i-1];enter[i]=0;for(int j=1;j<=n;j++) if(L0[j]==i) {int c=color[j]=__builtin_ctz(free);
enter[i]|=1<<c;leave[H0[j]]|=1<<c;free^=1<<c;for(int k=i;k<=H0[j];k++) who[k][c]=j,req[k][c]=0;}}for(int i=1;i<=n;i++) for(int j:in[i])
for(int k=L0[i];k<=H0[j];k++)req[k][color[i]]|=1<<color[j];fill(dp[0],dp[0]+M,LLONG_MAX);fill(dp[1],dp[1]+M,LLONG_MAX);int size=1;dp[0][0]=c0; list[0][0]=sum[0][0]=0;for(int i=1;i<=n;i++){
if((i%4==0 || size>1000) && seconds()>=end)return;int a=(i-1)&1,b=a^1,ns=0;for(int k=0;k<size;k++) {int m=list[a][k],live=m|enter[i],due=live&leave[i];ll val=dp[a][m];dp[a][m]=LLONG_MAX;
if(due&(due-1))continue;for(int rem=due?due:live;rem;rem&=rem-1) {int c=__builtin_ctz(rem);if(live&req[i][c]) continue;int u=who[i][c],next=live^(1<<c);ll z=val+1LL*sum[a][m]*P[u];
if(z>=dp[b][next])continue;if(dp[b][next]==LLONG_MAX)list[b][ns++]=next;dp[b][next]=z;way[i][next]=c;sum[b][next]=sum[a][m]+O[u];}}size=ns;}if(dp[n&1][0]>=cheap.c)return;Route ans{};int m=0;
for(int i=n;i>0;i--){int c=way[i][m];ans.a[i]=who[i][c];m=(m|(1<<c))&~enter[i];}ans.count();
#ifdef CHECK
if(ans.c!=dp[n&1][0] || !legal(ans))abort();
#endif
if(legal(ans))keep(ans);}inline void step(double temp) {int f=pick(freeCount), e=pick(16);int k=e<4?2:e<9?7:e<13?24:e<15?67:freeCount-1;int g=f+1+pick(min(k,freeCount-1));
if(g>=freeCount) g-=freeCount;if(!pick(32)){int z=slot[f],hop=pick(2)?33:n;if(rnd()&1) drag<1>(z,1+pick(min(n-z,hop)+1),temp);else drag<-1>(z,1+pick(min(z-1,hop)+1),temp);return;}
if(f>g) swap(f,g);int l=slot[f],r=slot[g],len=r-l+1;int ka=1,kc=1,mode=pick(16);if(mode>=6) {int b=pick(10)<6?1:2+pick(5);if(mode<13) {b=min(b,len-1);if(rnd()&1) ka=b,kc=0; else kc=b,ka=0;
} else if(mode<15) {ka=kc=min(b+1,len/2);} else {ka=min(b,len/2);kc=min(1+pick(5),len-ka);}}int i=l+ka,j=r-kc+1;if((ka && H[a[l]]<l+len-ka) || (kc && L[a[r]]>r+kc-len))return;
ll d=delta(l,i,j,r);if(d>0 && d>temp*table[rnd()&65535]) return;if(!check(l,i,j,r))return;apply(l,i,j,r,d);}}void rescueRotations() {for(int l=1;l<=n;) {int x=cheap.a[l];
if(L[x]==H[x]) { ++l; continue; }int r=l;while(r<n && L[cheap.a[r+1]]!=H[cheap.a[r+1]]) ++r;for(int i=l;i<r;++i) {Move z{l-1,i,i,r};if(cheap.c+z.charge(cheap)>B || !z.ok(cheap)) continue;
Route t=cheap;z.play(t);if(t.c<=B && legal(t)) { keep(t); return; }}l=r+1;}}void rescueFanIn(double end) {if(record>=0 || !pinned || cheap.c==LLONG_MAX) return;int slot[N], k=0;
for(int j=1;j<=n;++j) {int x=cheap.a[j];if(L[x]!=H[x]) slot[k++]=j;}for(int i=0;i<k && record<0;++i) {int x=cheap.a[slot[i]];if(in[x].size()<2) continue;if(seconds()>=end) return;
Route t=cheap;int p=0;for(int j=0;j<i;++j) {int y=cheap.a[slot[j]];if(before[x][y]) t.a[slot[p++]]=y;}if(p==i || slot[p]<L[x]) continue;t.a[slot[p++]]=x;for(int j=0;j<i;++j) {
int y=cheap.a[slot[j]];if(!before[x][y]) t.a[slot[p++]]=y;}t.count();if(t.c<=B && legal(t)) keep(t);}}void cheapSearch(double end) {using namespace Fee; seed=487312721;
for(int i=1;i<=n;i++) if(L[cheap.a[i]]<H[cheap.a[i]]) slot[freeCount++]=i;if(freeCount<2) return;for(int i=0;i<65536;i++) table[i]=-log((i+.5)/65536.);
double mean=double(cheap.u[n])*cheap.v[n]/(n*n);Route init=cheap;for(int run=0;seconds()<end && record<0;run++){Route elite=cheap;bool fresh=run>=4 && run%3;if(fresh) cheap=init;t=cheap;
int batches=(run==0?14:fresh?18:6)*n;double high=run==0?5.5:fresh?4.5+uniform01()*9:.35+uniform01()*2;for(int z=0;z<batches;z++) {if(seconds()>=end) {keep(elite);return;}
double temp=high*mean*exp(-7.8*z/batches);for(int r=0;r<512;r++){step(temp);
if(t.c<=B)break; // 命中预算时立刻进入下方的合法性复核和存档。
if((r&127)==127 && seconds()>=end)break;}save();if(record>=0) return;}t=cheap;paths(end);if(record<0) rescueSlots(end);t=cheap;if(record<0 && m && seconds()<end) {
for(int k=0;k<3 && record<0;k++) if(!Crossing::jump(t,true,end))break;}localDP(run==0?160:72,end);Route local=cheap;keep(elite);if(record<0 && seconds()<end) {fuse(elite,local,end);t=cheap;
paths(end);}}}namespace Ideal {using Set=bitset<N>;using U=unsigned long long;struct Block {int start,x,y,len,lo,hi,o,p,rank; U salt;} b[N];constexpr int Max=3000, Hcap=8192, Width=11;
struct Choice {int item,next,side; double val;};struct State {Set used; Choice opt[Width]; int size;};State state[Max];int table[Hcap],stamp[Hcap],epoch,size,m;double mu,rho,stop;
bool expired;int visit(const Set& used,U key,int count,int taken,int sum) {int h=key&(Hcap-1);while(stamp[h]==epoch) {if(state[table[h]].used==used) return table[h];h=(h+1)&(Hcap-1);}
if(size==Max || (!(size&255) && seconds()>=stop)) {expired=true; return 0;}int id=size++;stamp[h]=epoch;table[h]=id;auto& z=state[id];z.used=used; z.size=0;int low=m,branches=0;
for(int i=0;i<m;i++) if(!used[i] && b[i].rank<low) {auto& v=b[i];low=v.rank;if(++branches>Width){expired=true;return 0;}if(taken<v.lo || taken>v.hi)continue;double cost=mu*sum*v.p;
if(count+1==m) {z.opt[z.size++]={i,-1,0,-cost};break;}Set path=used;path.set(i);int next=visit(path,key^v.salt,count+1,taken+v.len,sum+v.o);if(expired)return 0;auto& r=state[next];
double high=-1e100; int side=-1;for(int j=0;j<r.size;j++) {auto& c=r.opt[j];int x=b[c.item].x;double gain=c.val+S[v.y][x]-rho*R[v.y][x];if(gain>high) high=gain,side=j;}
if(side>=0) z.opt[z.size++]={i,next,side,high-cost};}return id;}void blend(double deadline) {m=0;int where[N],paths[N],ways=1;for(int i=1;i<=n;) {auto& v=b[m];
v={};v.start=i;v.x=best.a[i];v.hi=n;do {v.y=best.a[i++];++v.len; v.o+=O[v.y];v.p+=P[v.y];v.lo=max(v.lo,L[v.y]-v.len);v.hi=min(v.hi,H[v.y]-v.len);
} while(i<=n && cur.pos[best.a[i]]==cur.pos[v.y]+1);U a=v.x*0x9e3779b97f4a7c15ULL;v.salt=(a^(a>>29))*0xbf58476d1ce4e5b9ULL;where[v.x]=m++;}if(m<2)return;for(int i=0,p=1;i<m;i++) {
auto& v=b[where[cur.a[p]]];v.rank=i; p+=v.len;}for(int i=0;i<m;i++) {paths[i]=1;for(int j=0;j<i;j++) if(b[j].rank>b[i].rank) paths[i]+=paths[j];ways+=paths[i];if(ways>Max+1)return;}
stop=deadline; expired=false;size=0;++epoch;mu=double(max(best.g,1))/B;rho=max(best.g,1)*.000002;int id=visit({},0,0,0,0);if(expired || !state[id].size)return;int side=0;
for(int j=1;j<state[id].size;j++) if(state[id].opt[j].val>state[id].opt[side].val)side=j;Route r{};int p=0;while(id!=-1) {auto& c=state[id].opt[side];auto& v=b[c.item];
for(int j=0;j<v.len;j++)r.a[++p]=best.a[v.start+j];side=c.side;id=c.next;}r.count();if(p==n && r.c<=B && r.value()>record && legal(r)) keep(r);}}namespace Bath{struct Tape{
int m,x[N],u[N],need[N],lo[N],hi[N];void fit(int k){hi[m]=k;for(int i=1;i<=m;i++)lo[i]=max({lo[i-1],need[i],L[x[i]]-i});for(int i=m;i;i--)hi[i-1]=min(hi[i],H[x[i]]-i);}} t[2];
int label[N],rankIn[N];double Z[2][N][2],D[N][N][2];double draw(){return (rnd()+.5)*2.3283064365386963e-10;}bool color(){int op=pick(8);if(op==1){for(int x=1;x<=n;x++)label[x]=pick(2);
}else if(op==2){int rate=1+pick(5);for(int x=1;x<=n;x++)label[x]=!pick(1<<rate);}else if(op==3){double p=.17+.66*uniform01();for(int x=1;x<=n;x++)label[x]=O[x]>p*(O[x]+5.*P[x]);}else{
int par[N]={},chain[N],size[N]={};int bias=op==4||op==6?1:0;for(int x:topo){int best=0;unsigned key=0;for(int y:out[x])if(!par[y]){unsigned z=rnd()>>9;
if(bias)z+=(unsigned(min(510,(int)after[y].count()))<<23);if(!best||z>key)key=z,best=y;}if(best)par[best]=x;chain[x]=par[x]?chain[par[x]]:x;++size[chain[x]];}
int focus=chain[1+pick(n)];bool sparse=(op==6||op==7)&&size[focus]>2;for(int x:topo)label[x]=sparse?(chain[x]==focus):par[x]?label[par[x]]:pick(2);}
for(int x=2;x<=n;x++)if(label[x]!=label[1])return true;return false;}bool patch(double end){if(!color())return false;t[0].m=t[1].m=0;for(int j=1;j<=n;j++){int x=cur.a[j],c=label[x],v=0;
for(int y:in[x])if(label[y]!=c)v=max(v,rankIn[y]);auto &s=t[c];int i=++s.m;rankIn[x]=i;s.x[i]=x;s.need[i]=v;s.u[i]=s.u[i-1]+O[x];}auto &a=t[0],&b=t[1];a.fit(b.m);b.fit(a.m);
for(int i=0,u=0,v=0;i<=a.m;i++){while(u<=b.m&&b.hi[u]<i)++u;while(v<=b.m&&b.lo[v]<=i)++v;a.lo[i]=max(a.lo[i],u);a.hi[i]=min(a.hi[i],v-1);}double alpha=1./max(.005,1.*heat);
constexpr double m=-1.e100;for(int i=a.m;i>=0;i--){if(!(i&31)&&seconds()+.004>end)return false;for(int j=a.hi[i];j>=a.lo[i];j--){int p=1+i+j,w=a.u[i]+b.u[j];for(int c=0;c<2;c++){
double &h=Z[i&1][j][c];h=m;if((i||j)&&!(c?j:i))continue;int x=t[c].x[c?j:i];if(p>n){h=0.;continue;}double d[]={m,m};for(int z=0;z<2;z++){auto &v=t[z];int q=1+(z?j:i);
if(q>v.m||v.need[q]>(z?i:j))continue;int y=v.x[q];if(p<L[y]||p>H[y])continue;int r=i+!z,s=j+z;if(s<a.lo[r]||s>a.hi[r])continue;double e=Z[r&1][s][z];if(e<m*.5)continue;
double f=(S[x][y]-.000002*quality*R[x][y])*(alpha/scale)-alpha*price*w*P[y];if(i||j)f+=log(.5);d[z]=f+e;}D[i][j][c]=d[1]-d[0];if(d[0]<d[1])swap(d[0],d[1]);h=d[0];
if(d[1]>m*.5&&h-d[1]<=45.)h+=log1p(exp(d[1]-h));}}}double key[N];bool open=false;for(int p=1,i=0,j=0,c=0;p<=n;p++){int z=label[cur.a[p]];double d=D[i][j][c];key[p]=z?d:-d;open|=abs(d)<5.e99;
i+=!z;j+=z;c=z;}if(!open)return false;Route r=cur;bool changed=false;for(int p=1,i=0,j=0,c=0;p<=n;p++){double d=D[i][j][c];double s=key[p],u=draw();
double v=s>42.?log(u/(1.-u)):s< -42.?log(u)+s:log(u/(1.-u+exp(-s)));c=(label[cur.a[p]]?-v:v)<d;r.a[p]=t[c].x[c?++j:++i];changed|=cur.a[p]!=r.a[p];}if(!changed)return false;r.count();
double odds=alpha*(quality*log(double(max(1,r.g))/max(1,cur.g))-(r.g-cur.g))/scale;
#ifdef CHECK
if(!legal(r)||!isfinite(odds))abort();
#endif
keep(r);if(odds<0&&log(draw())>odds)return false;cur=r;return true;}}namespace Strata{constexpr int rate=384,count=11,baseN=21,mode=1,side=0,pace=1024;constexpr double gamma=.85;
#define M84(...) do{}while(0)
constexpr int K=13,M=1<<K;constexpr double low=-1.e90;int a,b,k,full,endp[K+1],xl[K+1],xr[K+1],req[K],lo[K],hi[K],len[K],sum[K],rank[K],owner[N];double edge[K+1][K+1],alpha,bias;bool rev;
int group[N],take[K];double pool[K];inline double weight(int x,int y){return exp(clamp(bias*original[x][y],-42.,42.));}
inline double old(int i){return rev?weight(cur.a[i-1],cur.a[i]):weight(cur.a[i],cur.a[i+1]);}void groups(){rev=side?side==2:pick(2);int p[N];for(int i=a;i<=b;i++)p[i]=i;
for(int i=b;i>a;i--)swap(p[i],p[a+pick(i-a+1)]);for(int i=a;i<=b;i++)group[cur.a[p[i]]]=(i-a)%k;}void cuts(){double tot[K]={};for(int i=a;i<=b;i++){int g=group[cur.a[i]];double w=old(i);
tot[g]+=w;if(Bath::draw()*tot[g]<w)take[g]=i;}int h=rev?a:b;take[group[cur.a[h]]]=h;}void boundaries(){double other[K]={};for(int i=a;i<=b;i++){int g=group[cur.a[i]];
if(i!=take[g])other[g]+=old(i);}int c=0;endp[0]=a-1;endp[k]=b;for(int i=a;i<=b;i++){int g=group[cur.a[i]];if(i==take[g])endp[c+!rev]=i-rev,pool[c++]=other[g];}}void prep(){full=(1<<k)-1;
xl[k]=cur.a[b+1];xr[k]=cur.a[a-1];for(int u=0;u<k;u++){int l=endp[u]+1,r=endp[u+1];rank[u]=u;xl[u]=cur.a[l];xr[u]=cur.a[r];len[u]=r-l+1;sum[u]=cur.u[r]-cur.u[l-1];lo[u]=1;hi[u]=n;req[u]=0;
for(int i=l;i<=r;i++){int x=cur.a[i];owner[x]=u;lo[u]=max(lo[u],L[x]-i+l);hi[u]=min(hi[u],H[x]-i+l);for(int y:in[x])if(cur.pos[y]>=a&&owner[y]!=u)req[u]|=1<<owner[y];}}
sort(rank,rank+k,[](int i,int j){return xl[i]<xl[j];});for(int i=0;i<=k;i++)for(int j=0;j<=k;j++){int x=xr[i],y=xl[j];double w=weight(x,y);double gain=(S[x][y]-.000002*quality*R[x][y])/scale;
edge[i][j]=alpha*gain-(max(i,j)==k?0.:log1p(pool[rev?j:i]/w));}}struct Table{unsigned mark;int ok;double d[K+1],base[K];} dp[M];unsigned pass;void solve(int m,int p,int o){auto &v=dp[m];
if(v.mark==pass)return;v.mark=pass;v.ok=0;M84(++masks);if(m==full){for(int j=0;j<k;j++)v.d[j]=edge[j][k];return;}int last=m?m:(1<<k);for(int s=full^m;s;s&=s-1){int i=__builtin_ctz(s);
if((req[i]&~m)||p<lo[i]||p>hi[i])continue;int g=m|(1<<i);solve(g,p+len[i],o+sum[i]);double r=dp[g].d[i];if(r<=low)continue;v.ok|=1<<i;
v.base[i]=r+alpha*price*(cur.u[endp[i]]-o)*(cur.v[endp[i+1]]-cur.v[endp[i]]);}for(;last;last&=last-1){int j=__builtin_ctz(last);double d=low;for(int s=v.ok;s;s&=s-1){int i=__builtin_ctz(s);
double u=edge[j][i]+v.base[i];if(d<u)swap(d,u);if(d-u<43.)d+=log1p(exp(u-d));M84(++options);}v.d[j]=d;}}double prob(int m,int x,int y){auto &v=dp[m];if(!(v.ok>>y&1))return 0.;
return exp(edge[x][y]+v.base[y]-v.d[x]);}int pickBlock(int m,int x,int i){double u=Bath::draw();if(mode){int t=(1<<i)-1,r=i?i-1:k;u*=prob(t,r,i);
for(int j=0;j<k;j++)if(xl[j]>xl[i])u+=prob(t,r,j);}int last=-1;for(int j=0;j<k;j++){int y=rank[j];if(!(dp[m].ok>>y&1))continue;if((u-=prob(m,x,y))<0.)return y;last=y;}return last;}
double correct(Route&r,int seq[]){int p=a;for(int i=0;i<k;i++){int y=seq[i];for(int j=endp[y]+1;j<=endp[y+1];j++)r.a[p++]=cur.a[j];}r.count();
return alpha*(quality*log(double(max(1,r.g))/max(1,cur.g))-(r.g-cur.g))/scale;}bool patch(){k=min({count,n,K});if(k<3)return false;int d=min(n,max(k,baseN+pick(baseN+1)));
a=1+pick(n-d+1);b=a+d-1;alpha=1./max(.005,1.*heat);bias=alpha*gamma;groups();cuts();boundaries();prep();++pass;solve(0,a,cur.u[a-1]);int seq[K],m=0,x=k,missing=0;for(int i=0;i<k;i++){
int j=pickBlock(m,x,i);if(j<0)return false;missing+=x+1!=j&&(i||j);seq[i]=x=j;m|=1<<j;}if(!missing)return false;missing+=x!=k-1;Route r=cur;double ratio=correct(r,seq);
#ifdef CHECK
if(!legal(r)||!isfinite(ratio))abort();
#endif
M84(++hits;odds+=ratio;rec+=r.c<=B&&r.value()>record);keep(r);if(ratio<0&&log(Bath::draw())>ratio)return false;
M84(++accepted;won+=r.value()>cur.value();multi+=missing>=5;changed+=missing;widths+=d;fee+=(r.c-cur.c)*price;for(int i=a;i<=b;i++)motion+=abs(r.pos[cur.a[i]]-i));cur=r;return true;}
bool run(){bool ok=patch();M84(spent+=seconds()-start);return ok;}}void solve(double end) {cur=best;market(cur);mult=1;int family=Crossing::family(); Hull::setup(cur);
double begin=seconds(),update=begin;int tries=0,ok=0,epoch=0;float bias=0;while(seconds()<end) {double f=(seconds()-begin)/(end-begin);hot=f<.225;
bool probe=family==2 && f>.32 && f<=.64 && epoch%12==11;bool burst=f>.64 || probe;if(burst || (f>.21 && epoch%12==0)) cur=best;if(family && f>.29)Crossing::observe(best);
if(seconds()-update>.16 && end-seconds()>.05) {market(cur); update=seconds();}++epoch;int rounds=hot?256:burst?320+pick(320):max(256,n*2);int root=pick(n+1),changed[N],nd=0;
int width=15+pick(64);float strength=.04f,amplitude=.10f+uniform01()*.16f;float goal=min(.35f*n,float(16+pick(44)));for(int i=0;i<=n;i++) {int x=cur.a[i];previous[x]=cur.a[i+1]; oldPos[x]=i;}
int bond=0,partner=0;unsigned char visits[N];if(family && burst && (probe || pick(10)<(family==2?7:3))) {price=mult*slope;bond=Crossing::jump(cur,false,end);if(bond) {
root=cur.pos[bond];partner=cur.a[root+1];rounds=124+pick(164);goal=min(.33f*n,float(12+pick(23)));memset(visits,0,n+1);}}for(int z=0;z<rounds;z++) {float phase=float(z)/rounds;if(!(z&7)) {
if(seconds()>end) return;nd=0;{double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);}price=mult*slope;
price*=1+2.1*clamp((.41-f)/.29,0.,1.);if(!hot) {for(int i=0;i<=n;i++) {int x=cur.a[i];if(previous[x]!=cur.a[i+1]) changed[nd++]=x;}float e=(goal-nd)/goal;
strength=clamp(strength+.056f*e,-.23f,.59f);float rent=burst?(phase<.54?clamp(strength+.21f*e,-.25f,.75f):0) :amplitude*max(0.f,1.f-1.58f*phase);if(bond) {
rent=phase<.43f?clamp(.11f+.12f*e,-.045f,.22f):0.f;loss[bond][partner]=original[bond][partner] -clamp(4.4f*(.64f-phase),0.f,1.85f);}for(int i=0;i<=n;i++) {int y=previous[i];
loss[i][y]=original[i][y]+rent;}}}int h=pick(n+1);if(!hot) {float top=neg;bool local=burst && nd && pick(10)<8;for(int i=0;i<5;i++) {
int a=local?clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n): burst && pick(3)?clamp(root+pick(2*width+1)-width,0,n):pick(n+1);float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
value-=Roots::get(Roots::key(a));if(value>top) top=value,h=a;}}if(bond && z<32 && nd) {float high=neg;for(int i=0;i<nd;i++) {int x=changed[i],p=cur.pos[x],y=cur.a[p+1];
if(previous[x]==y)continue;float w=loss[x][y]-.52f*visits[x]+.115f*gumbel();if(w>high)high=w,h=p;}++visits[cur.a[h]];}if(hot) heat=.42*exp(-12*f+bias);
else if(bond) heat=z<18?.042f:.117f*expf(-5.6f*max(0.f,phase-.39f));else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f)):.255f*expf(-4.5f*(f-.225f));int k=pick(10);
radius=hot?10+pick(9):k<5?8:k<9?12:20;thin=k==8 && !pinned?1+pick(3):0;farStep=m*3>=n ? k<(wide?2:1) : k<8;band=pinned?(k<5?13:0):k==9?14:0;Hull::shape();credit=.876f+.14f*uniform01();
int depth=hot?(k<3?5:1):burst?8+int(phase*15):9+int(f*14);if(bond && z<24) {farStep=k<5;radius=k<7?10:16;depth=11;if(k==7)band=18;}Pulse::reset(burst,bond,phase);
bool did=hot&&Strata::rate&&!pick(Strata::rate)&&seconds()+.04<end?Strata::run(): hot&&Strata::pace&&!pick(Strata::pace)&&seconds()+.04<end?Bath::patch(end):
(!hot && (!bond || z>=20) && !pick(9))?joinPair(h):tree(h,depth);if(hot) {ok+=did;if(++tries==256) {float rate=.69*exp(-10*f)+.025;bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);tries=ok=0;}
}}if(bond)loss[bond][partner]=original[bond][partner];for(int i=0;i<=n;i++) loss[i][previous[i]]=original[i][previous[i]];if(family && f>.29 && cur.c<=B && cur.value()>=record*.991)
Crossing::observe(cur);if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);}}namespace Canal{using Bits=bitset<N>;constexpr int rows=108000,bins=1<<18,mask=bins-1;
struct Cell{ Bits left; ll bill; unsigned long long hash; int mass; };vector<Cell> row,nextRow;vector<unsigned> trace,index;unsigned stamp=0;
#ifdef NESTCHECK
long probes=0,collisions=0,advanced=0,discard=0,pruned=0,forcedN=0,peak=0;
#define C43(...) do{__VA_ARGS__;}while(0)
#else
#define C43(...) do{}while(0)
#endif
Bits allowed[N],forced[N],ordered[N],better[N];unsigned long long salt[N];void setup(){if(!index.empty())return;index.assign(bins,0);trace.reserve(7900000);
row.reserve(rows);nextRow.reserve(rows);unsigned long long z=319244071;for(int i=1;i<N;i++){z^=z<<13;z^=z>>7;z^=z<<17;salt[i]=z;
#ifdef COLLIDE
salt[i]=0;
#endif
}}bool layer(Route&t,const vector<int>&p,const int*id,const int*x,const int*l,const int*h,double until){setup();int k=p.size();Bits all;int u[N],v[N];unsigned long long top=0;
for(int i=0;i<k;i++){allowed[i].reset();forced[i].reset();all.set(x[i]);top^=salt[x[i]];}for(int i=0,sa=0,sb=0;i<k;i++){int z=x[i];u[i]=t.u[p[i]-1]-sa;v[k-1-i]=t.v[n]-t.v[p[k-1-i]]-sb;
sa+=O[z];sb+=P[x[k-1-i]];for(int j=l[i];j<=h[i];j++)allowed[j].set(z);forced[h[i]].set(z);ordered[z]=before[z]&all;better[z].reset();}for(int j=0;j<k;j++){int b=x[j];
for(int i=0;i<k;i++)if(i!=j&&h[i]<=h[j]){int a=x[i];if(O[a]>O[b]||P[a]<P[b]||(O[a]==O[b]&&P[a]==P[b]&&a>b))continue;bool ok=true;for(int c:out[b])if(id[c]&&l[id[c]-1]<=h[i]&&!after[a][c]){
ok=false;break;}if(ok)better[b].set(a);}if(!(j&31)&&seconds()>=until)return false;}trace.clear();row.clear();row.push_back({all,0,top,0});int start[N];for(int t0=0;t0<k;t0++){
auto born=++stamp;if(born>=30000){fill(index.begin(),index.end(),0);born=stamp=1;}nextRow.clear();start[t0]=trace.size();for(int r=0;r<int(row.size());r++){
if(!(r&255)&&seconds()>=until)return false;auto& q=row[r];Bits due=forced[t0]&q.left;if(due.count()>1)continue; C43(forcedN+=due.any());Bits can=due.any()?due:allowed[t0]&q.left;
for(int a=can._Find_first();a<N;a=can._Find_next(a)) if((ordered[a]&q.left).any())can.reset(a);for(int a=can._Find_first();a<N;a=can._Find_next(a)){
if((better[a]&can).any()){C43(++pruned);continue;} C43(++probes);Bits m=q.left;m.reset(a);auto label=q.hash^salt[a];int slot=(label^(label>>23))&mask;int j;for(;;slot=(slot+1)&mask){
auto w=index[slot];if((w>>17)!=born){j=nextRow.size();if(j>=rows||trace.size()>=7900000){C43(++discard);return false;} C43(++advanced;peak=max(peak,long(j+1)));index[slot]=(born<<17)|j;
nextRow.push_back({m,LLONG_MAX,label,q.mass+O[a]});trace.push_back(0);break;}j=w&131071;if(nextRow[j].hash==label&&nextRow[j].left==m)break; C43(++collisions);}auto& q2=nextRow[j];
ll bill=q.bill+1LL*(q.mass+u[t0])*P[a]+1LL*O[a]*v[t0];if(bill<q2.bill){q2.bill=bill;trace[start[t0]+j]=(unsigned(r)<<9)|a;}}}if(nextRow.empty())return false;swap(row,nextRow);}
if(row.size()!=1||row[0].left.any())return false;int r=0;for(int j=k-1;j>=0;j--){unsigned s=trace[start[j]+r];t.a[p[j]]=s&511;r=s>>9;}return true;}}namespace Nest {
#ifdef NESTCHECK
int solved,split,nested,skipped,chain;
#define M25(...) do{__VA_ARGS__;}while(0)
#else
#define M25(...) do{}while(0)
#endif
void bundles(){int next[N]={},prev[N]={};for(int x=1;x<=n;x++)for(int y:out[x])if((after[x]&before[y]).none()){if((next[x]&&next[x]!=y)||(prev[y]&&prev[y]!=x))return;next[x]=y;prev[y]=x;}
struct Block{int u,v,l,r;};auto cmp=[](Block a,Block b){return 1LL*a.u*b.v<1LL*b.u*a.v;};vector<Block> q;for(int i=1;i<=n;i++)if(!prev[i]){int off=q.size();for(int j=i;j;j=next[j]){
Block z{O[j],P[j],j,j};while(int(q.size())>off&&cmp(z,q.back())){auto a=q.back();q.pop_back();z.l=a.l;z.u+=a.u;z.v+=a.v;}q.push_back(z);}}stable_sort(q.begin(),q.end(),cmp);Route t{};int p=0;
for(auto w:q)for(int x=w.l;;x=next[x]){t.a[++p]=x;if(x==w.r)break;}t.count();if(legal(t)){keep(t);M25(++chain);}}void run(double end){vector<vector<int>> queue(1);
for(int i=1;i<=n;i++)queue[0].push_back(i);while(!queue.empty()&&record<0&&seconds()<end){auto p=move(queue.back());queue.pop_back();int k=p.size();if(k<2)continue;Route t=cheap;
int id[N]={},l[N],h[N],x[N];for(int i=0;i<k;i++)x[i]=t.a[p[i]],id[x[i]]=i+1;for(int i=0;i<k;i++){int low=L[x[i]],high=H[x[i]];for(int y:in[x[i]])if(!id[y])low=max(low,t.pos[y]+1);
for(int y:out[x[i]])if(!id[y])high=min(high,t.pos[y]-1);l[i]=lower_bound(p.begin(),p.end(),low)-p.begin();h[i]=upper_bound(p.begin(),p.end(),high)-p.begin()-1;
for(int y:in[x[i]])if(id[y])l[i]=max(l[i],l[id[y]-1]+1);}for(int i=k-1;i>=0;i--)for(int y:out[x[i]])if(id[y])h[i]=min(h[i],h[id[y]-1]-1);int group[N]={},seen[N]={},nc=0;vector<int> seq;
auto dfs=[&](auto&& f,int i)->void{if(seen[i])return;seen[i]=1;for(int j=l[i];j<=h[i];j++)f(f,j);seq.push_back(i);};auto paint=[&](auto&& f,int i)->void{if(group[i])return;group[i]=nc;
for(int j=0;j<k;j++)if(l[j]<=i&&i<=h[j])f(f,j);};for(int i=0;i<k;i++)dfs(dfs,i);reverse(seq.begin(),seq.end());for(int i:seq)if(!group[i])++nc,paint(paint,i);if(nc>1){M25(++split);
int q=queue.size();queue.resize(q+nc);for(int i=0;i<k;i++)queue[q+group[i]-1].push_back(p[i]);continue;}
#ifdef FORCECANAL
if(k>1){
#else
if(k>17){
#endif
if(Canal::layer(t,p,id,x,l,h,end)){M25(++solved;nested+=p.back()-p.front()+1>k);t.count();if(t.c<cheap.c&&legal(t))keep(t);}else M25(++skipped);continue;}
M25(++solved;nested+=p.back()-p.front()+1>k);int beforeO[N],afterP[N],need[N]={},ok[N]={},due[N]={};for(int i=0,a=0,b=0;i<k;i++){beforeO[i]=t.u[p[i]-1]-a;afterP[k-1-i]=t.v[n]-t.v[p[k-1-i]]-b;
a+=O[x[i]];b+=P[x[k-1-i]];for(int j=l[i];j<=h[i];j++)ok[j]|=1<<i;due[h[i]]|=1<<i;for(int y:in[x[i]])if(id[y])need[i]|=1<<(id[y]-1);}int size=1<<k;
vector<ll> d(size,LLONG_MAX);vector<int> mass(size);vector<unsigned char> parent(size);d[0]=0;for(int s=0;s+1<size;s++){if(!(s&8191)&&seconds()>=end)return;if(d[s]==LLONG_MAX)continue;
int j=__builtin_popcount(s),forced=due[j]&~s;if(forced&(forced-1))continue;for(int r=forced?forced:ok[j]&~s;r;r&=r-1){int i=__builtin_ctz(r),v=x[i],q=s|(1<<i);if(need[i]&~s)continue;
ll w=d[s]+1LL*(mass[s]+beforeO[j])*P[v]+1LL*afterP[j]*O[v];if(w<d[q])d[q]=w,mass[q]=mass[s]+O[v],parent[q]=i;}}if(d.back()==LLONG_MAX)continue;int s=size-1;for(int j=k-1;j>=0;j--){
int i=parent[s];s^=1<<i;t.a[p[j]]=x[i];}t.count();if(t.c<cheap.c&&legal(t))keep(t);}}}int run() {input();if(n<=10) {construct(false,1);exact(1,c0,0,{});}else {
pathPricing(true); pathPricing(false);int freedom=0;for(int i=1;i<=n;i++) {freedom+=H[i]-L[i];pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;}wide=freedom>.43*n*n;
for(int i=0;i<8;i++) for(int r=0;r<2;r++) construct(r,i);if(record<0 && n<=20) minimumDP();if(fixedCount<n && cheap.c!=LLONG_MAX) {double end=deadline;if(record<0)Nest::bundles();
if(record<0)Nest::run(min(end,seconds()+1.27));if(record<0) rescueSlots(min(end,seconds()+.10));if(record<0 && seconds()<end) rescueRotations();
if(record<0) rescueFanIn(min(end,seconds()+.003));if(record<0) cheapSearch(end);if(record>=0 && seconds()+.03<end) solve(end);}}Route& ans=record<0 || !legal(best)?cheap:best;
for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
return 0;}}int main() {return routing::run();}
