#pragma GCC optimize("O3")
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>
#ifndef SEARCH_MS
#define SEARCH_MS 4460
#endif
namespace Routing{
using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;
constexpr int N = 505;
constexpr int GUIDE = 22;
constexpr double INF = 1e90;
const auto started = Clock::now();
double deadline;
u64 seed = 0x8b78952ca478bd31ULL;
double logarithms[16384];
inline double elapsed(){
return chrono::duration<double,milli>(Clock::now()- started).count();
}
inline uint32_t random32(){
seed ^= seed >> 12;
seed ^= seed << 25;
seed ^= seed >> 27;
return uint32_t((seed * 2685821657736338717ULL)>> 32);
}
inline int rnd(int bound){
return int((u64(random32())* unsigned(bound))>> 32);
}
inline double uniform(){
return(random32()+ 0.5)/ 4294967296.0;
}
inline int nextChar(){
static unsigned char buffer[65536];
static int at = 0,size = 0;
if(at == size){
size = int(fread(buffer,1,sizeof(buffer),stdin));
at = 0;
if(!size)return 0;
}
return buffer[at++];
}
i64 readNumber(bool decimal = false){
int c = nextChar();
while(c && c <= 32)c = nextChar();
i64 x = 0;
while (c >= '0' && c <= '9') {
x = x * 10 + c - '0';
c = nextChar();
}
if(decimal){
x *= 1000;
if (c == '.') {
int weight = 100;
c = nextChar();
while (c >= '0' && c <= '9') {
x += (c - '0') * weight;
weight /= 10;
c = nextChar();
}
}
}
return x;
}
struct Edge{
int gain = 0,risk = 0;
};
struct Route{
int v[N]{};
i64 cost = 0;
int gain = 0,risk = 0;
double value = -INF;
};
int n,initialLength,edgeCount,quality;
i64 budget,fixedCost;
int output[N],price[N],low[N],high[N];
int topo[N],smith[N],flexibleCount;
vector<int> pred[N],succ[N];
bitset<N> ancestors[N],descendants[N];
bool possible[N][N];
Edge edges[N][N],used[N];
Route cur,best,cheapest;
bool haveBest,haveCheap;
int pos[N],prefixO[N],prefixP[N],work[N];
double scale,costWeight,riskWeight,gainWeight,expectedGain;
double temperature,penalty = 1.0;
bool costOnly,probing;
vector<double> samples;
void readInput(){
n = int(readNumber());
initialLength = int(readNumber());
budget = readNumber();
for(int i = 1;i <= n;++i){
quality += int(readNumber(true));
output[i]= int(readNumber());
price[i]= int(readNumber());
int q = int(readNumber());
fixedCost += i64(initialLength)* price[i]+ i64(q)* output[i];
}
for(int i = 1;i <= n;++i)
for(int j = 1;j <= n;++j)
edges[i][j].gain = int(readNumber(true));
for(int i = 1;i <= n;++i)
for(int j = 1;j <= n;++j)
edges[i][j].risk = int(readNumber(true));
edgeCount = int(readNumber());
for(int i = 0;i < edgeCount;++i){
int a = int(readNumber()),b = int(readNumber());
succ[a].push_back(b);
pred[b].push_back(a);
}
for(int x = 1;x <= n;++x){
low[x]= int(readNumber());
high[x]= int(readNumber());
}
scale = 125.0 * n;
costWeight = scale / double(budget);
riskWeight = scale * 0.000002;
expectedGain = max(1.0,quality + 85000.0 *(n - 1));
}
void prepareConstraints(){
int degree[N]{},head = 0,tail = 0;
for(int x = 1;x <= n;++x){
degree[x]= int(pred[x].size());
if(!degree[x])topo[tail++]= x;
}
while(head < tail){
int x = topo[head++];
for(int y : succ[x]){
ancestors[y]|= ancestors[x];
ancestors[y].set(x);
if(--degree[y]== 0)topo[tail++]= y;
}
}
for(int t = n - 1;t >= 0;--t){
int x = topo[t];
for(int y : succ[x]){
descendants[x]|= descendants[y];
descendants[x].set(y);
}
}
int bounds[N];
for(int t = 0;t < n;++t){
int x = topo[t],count = 0;
for(int y = 1;y <= n;++y)
if(ancestors[x][y])bounds[count++]= low[y];
sort(bounds,bounds + count);
int last = 0;
for(int i = 0;i < count;++i)
last = max(last + 1,bounds[i]);
low[x]= max(low[x],last + 1);
}
for(int t = n - 1;t >= 0;--t){
int x = topo[t],count = 0;
for(int y = 1;y <= n;++y)
if(descendants[x][y])bounds[count++]= high[y];
sort(bounds,bounds + count,greater<int>());
int first = n + 1;
for(int i = 0;i < count;++i)
first = min(first - 1,bounds[i]);
high[x]= min(high[x],first - 1);
}
int ids[N];
for(int x = 1;x <= n;++x){
ids[x - 1]= x;
flexibleCount += low[x]< high[x];
}
sort(ids,ids + n,[](int a,int b){
i64 x = i64(output[a])* price[b];
i64 y = i64(output[b])* price[a];
return x != y ? x < y : a < b;
});
for(int i = 0;i < n;++i)smith[ids[i]]= i;
}
inline double objective(const Route& r){
return scale * log(max(1e-8,double(r.gain)))
- costWeight * r.cost - riskWeight * r.risk;
}
inline double link(int x,int y){
Edge e = edges[x][y];
return gainWeight * e.gain - riskWeight * e.risk;
}
inline i64 excess(i64 cost){
return max<i64>(0,cost - budget);
}
inline void remember(){
if(!haveCheap || cur.cost < cheapest.cost ||
(cur.cost == cheapest.cost && cur.value > cheapest.value)){
cheapest = cur;
haveCheap = true;
}
if(cur.cost <= budget &&(!haveBest || cur.value > best.value)){
best = cur;
haveBest = true;
}
}
namespace Lattice{
float loss[N][N],tariff[N];
bool online=false;
}
inline void synchronize(int l,int r){
for(int i = l;i <= r;++i){
int x = cur.v[i];
pos[x]= i;
prefixO[i]= prefixO[i - 1]+ output[x];
prefixP[i]= prefixP[i - 1]+ price[x];
}
for(int i = l - 1;i <= r;++i)
used[i]= edges[cur.v[i]][cur.v[i + 1]];
if(Lattice::online)for(int i=l-1;i<=r;i++)Lattice::tariff[i]=Lattice::loss[cur.v[i]][cur.v[i+1]];
gainWeight = scale / max(1e-8,double(cur.gain));
}
void rebuild(){
synchronize(1,n);
cur.cost = fixedCost;
cur.gain = quality;
cur.risk = 0;
for(int i = 1;i <= n;++i){
cur.cost += i64(prefixO[i - 1])* price[cur.v[i]];
cur.gain += used[i].gain;
cur.risk += used[i].risk;
}
cur.value = objective(cur);
gainWeight = scale / max(1e-8,double(cur.gain));
}
inline void restore(const Route& r){
cur = r;
synchronize(1,n);
}
namespace Tax{extern vector<pair<int,double>> rent[2][N];}
namespace Melt{
constexpr int MAXE = 12500;
struct Arc{int to,next;i64 cap;};
Arc e[MAXE];
int hd[N],curArc[N],dist[N],queueBuf[N],ec;
int st=0,en;
bool inside[N];
double density[N];
void edge(int a,int b,i64 c){
e[ec]={b,hd[a],c};hd[a]=ec++;
e[ec]={a,hd[b],0};hd[b]=ec++;
}
bool bfs(){
fill(dist,dist+n+2,-1);dist[st]=0;
int h=0,t=0;queueBuf[t++]=st;
while(h<t){
int x=queueBuf[h++];
curArc[x]=hd[x];
for(int k=hd[x];k!=-1;k=e[k].next){
int y=e[k].to;
if(e[k].cap&&dist[y]<0){dist[y]=dist[x]+1;queueBuf[t++]=y;}
}
}
return dist[en]>=0;
}
i64 push(int x,i64 need){
if(x==en)return need;
i64 sent=0;
for(int &k=curArc[x];k!=-1;k=e[k].next){
Arc &a=e[k];
if(!a.cap||dist[a.to]!=dist[x]+1)continue;
i64 d=push(a.to,min(need-sent,a.cap));
a.cap-=d;e[k^1].cap+=d;
if((sent+=d)==need)return sent;
}
return sent;
}
void partitionBlock(int *u,int *end){
if(u==end)return;
i64 O=0,P=0;
for(int *p=u;p!=end;p++){
int x=*p;
inside[x]=true;O+=output[x];P+=price[x];
hd[x]=-1;
}
ec=0;hd[st]=hd[en]=-1;
if(end-u>1){
for(int *p=u;p!=end;p++){
int x=*p;
i64 benefit=O*price[x]-P*output[x];
if(benefit>0)edge(st,x,benefit);
if(benefit<0)edge(x,en,-benefit);
for(int y:pred[x])if(inside[y])edge(x,y,1LL<<59);
}
while(bfs())push(st,1LL<<59);
}
for(int *p=u;p!=end;p++)inside[*p]=false;
if(end-u>1){
int *q=partition(u,end,[](int x){return dist[x]>=0;});
if(q>u&&q<end){partitionBlock(u,q);partitionBlock(q,end);return;}
}
for(int *p=u;p!=end;p++){
int x=*p;
for(int j=hd[x];j!=-1;j=e[j].next){
int y=e[j].to;
if((j&1)||!y||y>n||!e[j^1].cap)continue;
double w=e[j^1].cap/double(5*P+O);
Tax::rent[0][y].emplace_back(x,w);
Tax::rent[1][x].emplace_back(y,w);
}
}
double z=5.*P/(5.*P+O);
for(int *p=u;p!=end;p++)density[*p]=z;
}
void init(){
int u[N];en=n+1;
iota(u,u+n,1);partitionBlock(u,u+n);
}
}
namespace Tax{
int W[N];
vector<pair<int,double>> rent[2][N];
struct Ledger{
int m,ord[N],index[N],remain[N];
bool reversed;
double threshold[N],h[N],sum[N],mass[N];
bool before(int i,int j)const{
if(reversed)swap(i,j);
return ancestors[j][i]||high[i]<low[j];
}
void init(bool rev){
m=n;reversed=rev;
for(int i=1;i<=n;i++){
W[i]=output[i]+5*price[i];
h[i]=rev?.2-Melt::density[i]*.2:Melt::density[i]*.2;
remain[i-1]=i;
}
sort(remain,remain+m,[&](int a,int b){return h[a]>h[b];});
}
void prepare(){
copy_n(remain,m,ord);
sum[0]=mass[0]=0;
for(int i=0;i<m;i++){
int x=ord[i];threshold[i]=h[x];index[x]=i;
sum[i+1]=sum[i]+h[x]*W[x];mass[i+1]=mass[i]+W[x];
}
}
double positive(double t)const{
int lo=0,hi=m;
while(lo<hi){
int mid=(lo+hi)>>1;
if(threshold[mid]>t)lo=mid+1;else hi=mid;
}
return sum[lo]-mass[lo]*t;
}
double charge(int x)const{
int p=index[x];double t=h[x];
double v=W[x]*(sum[p]-mass[p]*t);
const auto &links=rent[reversed][x];
for(int l=0;l<int(links.size());l++){
auto[j,a]=links[l];
int k=index[j];double u=h[j],rise=a/W[j];
double extra=W[j]*(sum[k]-mass[k]*u-positive(u+rise));
extra-=W[x]*clamp(W[j]*(t-u),0.,a);
for(int s=0;s<l;s++){
auto[y,b]=links[s];
double delta=W[j]*(h[y]-u);
extra+=W[y]*(clamp(delta+b*W[j]/W[y],0.,a)-clamp(delta,0.,a));
}
v+=extra;
}
return v;
}
void take(int x){
--m;
int at=index[x];
for(int k=at;k<m;k++){
int y=remain[k]=remain[k+1];
index[y]=k;
}
for(auto[j,a]:rent[reversed][x]){
h[j]+=a/W[j];int k=index[j];
while(k>0&&h[remain[k-1]]<h[j]){
int y=remain[k]=remain[k-1];
index[y]=k;--k;
}
remain[k]=j;index[j]=k;
}
}
};
}
bool construct(int trial){
bool reverse = trial & 1;
int left[N],right[N],degree[N],count[N]{};
bool taken[N]{};
double priority[N];
for(int x = 1;x <= n;++x){
left[x]= reverse ? n + 1 - high[x]: low[x];
right[x]= reverse ? n + 1 - low[x]: high[x];
degree[x]= int(reverse ? succ[x].size(): pred[x].size());
++count[right[x]];
priority[x]= double(reverse ? smith[x]: n - smith[x])/ n;
}
if(trial >= 2 && trial % 4 < 2){
for(int i = 0;i < n;++i){
int x = topo[reverse ? i : n - 1 - i];
double base = priority[x];
for(int y :(reverse ? pred[x]: succ[x]))
priority[x]= max(priority[x],0.31 * base + 0.69 * priority[y]);
}
}
double affinity = trial < 4 ? 0.0 :(trial % 3 == 0 ? 1.8 : 0.48);
double noise = trial < 4 ? 0.0 : 0.04 + 0.18 * uniform();
if(trial>=4&&trial<16){
static const double weight[]={0.,.068,.19,.33,.81,1.9};
affinity=weight[(trial-4)/2];noise=(trial<8?0.:.007);
for(int x=1;x<=n;x++){
double t=Melt::density[x];
double h=5.*price[x]/(5.*price[x]+output[x]);
priority[x]=(reverse?-1.:1.)*(t+(trial<10?.000000001:.086)*(h-t));
}
}
bool taxation=(trial==8||trial==9||(trial>=16&&trial<=21));
Tax::Ledger tax;
if(taxation)tax.init(reverse);
int previous = 0;
bool choice = false;
for(int t = 1;t <= n;++t){
int limit = t,forced = 0;
for(;limit <= n;++limit){
forced += count[limit];
if(forced == limit - t + 1)break;
}
if(taxation)tax.prepare();
int selected = 0,options = 0;
double maximum = -INF;
for(int x = 1;x <= n;++x){
if(taken[x]|| degree[x]|| left[x]> t || right[x]> limit)
continue;
++options;
Edge e = reverse ? edges[x][previous]: edges[previous][x];
double w = priority[x]+ noise * uniform();
w += affinity *(e.gain - expectedGain * 0.000002 * e.risk)/ 100000.0;
if(trial == 2 || trial == 3)w -= 4.0 * right[x]/ n;
if(taxation){
static constexpr double fee[4]={.43,.78,1.29,.24};
double weight=scale/max(1.,quality+86500.*(n-1));
double edge=weight*e.gain-riskWeight*e.risk;
double rent=tax.charge(x);
double rate=fee[trial>=16?(trial-14)/2:0];
w=edge-costWeight*rent*rate+uniform()*1.1;
}
if(w > maximum){
maximum = w;
selected = x;
}
}
if(!selected)return false;
choice |= options > 1;
taken[selected]= true;
cur.v[reverse ? n + 1 - t : t]= selected;
if(taxation)tax.take(selected);
previous = selected;
--count[right[selected]];
for(int y :(reverse ? pred[selected]: succ[selected]))--degree[y];
}
rebuild();
remember();
return choice;
}
double rowBest[N],colBest[N];
double merit[N][N];
void prepareCandidates(){
double sumMax = 0;
for(int x = 1;x <= n;++x){
int maximum = 0;
for(int y = 1;y <= n;++y)
maximum = max(maximum,edges[x][y].gain);
sumMax += maximum;
}
expectedGain = haveBest && best.gain > 0
? double(best.gain): max(1.0,quality + sumMax * 0.89);
double weight = scale / expectedGain;
fill(rowBest,rowBest + N,-INF);
fill(colBest,colBest + N,-INF);
for(int x = 1;x <= n;++x){
for(int y = 1;y <= n;++y){
if(x == y || ancestors[x][y])continue;
if(low[x]>= high[y]|| high[x]+ 1 < low[y])continue;
if((descendants[x]& ancestors[y]).any())continue;
possible[x][y]= true;
Edge e = edges[x][y];
double w = weight * e.gain - riskWeight * e.risk;
merit[x][y]= w;
rowBest[x]= max(rowBest[x],w);
colBest[y]= max(colBest[y],w);
}
}
for(int x = 1;x <= n;++x){
if(rowBest[x]< -INF / 2)rowBest[x]= 0;
if(colBest[x]< -INF / 2)colBest[x]= 0;
}
}
inline i64 exchangeCost(int a,int b,int c,int d){
return i64(prefixO[d]- prefixO[b])*(prefixP[c]- prefixP[a])
- i64(prefixP[d]- prefixP[b])*(prefixO[c]- prefixO[a]);
}
inline bool legalExchange(int a,int b,int c,int d){
int sx = d - b,sz = c - a,sy = d - c -(b - a);
for(int i = a + 1;i <= b;++i)
if(i + sx > high[cur.v[i]])return false;
for(int i = c + 1;i <= d;++i)
if(i - sz < low[cur.v[i]])return false;
if(sy > 0){
for(int i = b + 1;i <= c;++i)
if(i + sy > high[cur.v[i]])return false;
}else if(sy < 0){
for(int i = b + 1;i <= c;++i)
if(i + sy < low[cur.v[i]])return false;
}
if(!edgeCount)return true;
if(b != c || b - a <= d - c){
for(int i = a + 1;i <= b;++i)
for(int y : succ[cur.v[i]])
if(pos[y]> b && pos[y]<= d)return false;
}
if(b != c || b - a > d - c){
for(int i = c + 1;i <= d;++i)
for(int y : pred[cur.v[i]])
if(pos[y]> a && pos[y]<= c)return false;
}
return true;
}
struct Change{
int a,b,c,d,dg,dr;
i64 dc;
};
inline bool inspect(Change& change,int a,int b,int c,int d){
const int* v = cur.v;
if(high[v[b]]< d || low[v[c + 1]]> a + 1)return false;
if(high[v[a + 1]]< a + 1 + d - b || low[v[d]]> d - c + a)
return false;
Edge e1 = edges[v[a]][v[c + 1]];
Edge e2 = edges[v[b]][v[d + 1]];
int dg = e1.gain + e2.gain - used[a].gain - used[d].gain;
int dr = e1.risk + e2.risk - used[a].risk - used[d].risk;
if(b == c){
Edge e = edges[v[d]][v[a + 1]];
dg += e.gain - used[b].gain;
dr += e.risk - used[b].risk;
}else{
Edge e3 = edges[v[d]][v[b + 1]];
Edge e4 = edges[v[c]][v[a + 1]];
dg += e3.gain + e4.gain - used[b].gain - used[c].gain;
dr += e3.risk + e4.risk - used[b].risk - used[c].risk;
}
change ={a,b,c,d,dg,dr,exchangeCost(a,b,c,d)};
return true;
}
inline void perform(const Change& change);
inline bool exchange(int a,int b,int c,int d){
Change change;
if(!inspect(change,a,b,c,d))return false;
int dg = change.dg,dr = change.dr;
i64 dc = change.dc;
double delta = -costWeight * dc;
double threshold = temperature > 0
? -temperature * logarithms[random32()& 16383]: 0.0;
if(!costOnly){
delta -= riskWeight * dr;
if(!probing &&(cur.cost > budget || cur.cost + dc > budget)){
if(!temperature && cur.cost <= budget)return false;
delta -= costWeight * penalty *
(excess(cur.cost + dc)- excess(cur.cost));
}
}
if(!probing && delta +(costOnly ? 0.0 : gainWeight * dg)< threshold)
return false;
if(!legalExchange(a,b,c,d))return false;
if(!costOnly && dg)
delta += scale * log(max(1e-8,double(cur.gain + dg))/
max(1e-8,double(cur.gain)));
if(probing){
if(abs(delta)> 1e-10)samples.push_back(abs(delta));
return false;
}
if(delta < threshold)return false;
if(delta == 0 &&(temperature == 0 || rnd(4)))return false;
perform(change);
return true;
}
inline void perform(const Change& change){
auto[a,b,c,d,dg,dr,dc]= change;
int* v = cur.v;
int x = b - a,y = c - b,z = d - c;
if(x == 1 && z == 1){
swap(v[b],v[d]);
}else if(!y && x == 1){
int t = v[b];
memmove(v + b,v + b + 1,sizeof(int)* z);
v[d]= t;
}else if(!y && z == 1){
int t = v[d];
memmove(v + a + 2,v + a + 1,sizeof(int)* x);
v[a + 1]= t;
}else{
memcpy(work,v + c + 1,sizeof(int)* z);
memcpy(work + z,v + b + 1,sizeof(int)* y);
memcpy(work + z + y,v + a + 1,sizeof(int)* x);
memcpy(v + a + 1,work,sizeof(int)*(d - a));
}
cur.cost += dc;
cur.gain += dg;
cur.risk += dr;
synchronize(a + 1,d);
cur.value = objective(cur);
remember();
}
struct Guide{
int count;
int v[GUIDE];
inline int pick(int rank = -1)const{
if(!count)return 0;
if(rank >= 0 && rank < count)return v[rank];
int k = rnd(10);
int bound = k < 4 ? 4 :(k < 8 ? 10 : GUIDE);
return v[rnd(min(count,bound))];
}
void build(pair<double,int>* list,int size){
count = min(size,GUIDE);
if(size > GUIDE)
nth_element(list,list + GUIDE,list + size);
sort(list,list + count);
for(int i = 0;i < count;++i)v[i]= list[i].second;
}
};
Guide outGuide[N],inGuide[N];
int regionL,regionR,active[N],activeCount;
inline double edgeLoss(int x,int y){
return x && y ? 0.5 *(rowBest[x]+ colBest[y])- merit[x][y]: 0.0;
}
inline double weakness(int cut){
return edgeLoss(cur.v[cut],cur.v[cut + 1]);
}
void setRegion(int l,int r,double typical = 100.0){
regionL = l;
regionR = r;
activeCount = 0;
pair<double,int> out[N],in[N];
double distanceWeight = typical *(0.00020 + 0.00078 * uniform());
double travelWeight = rnd(5)< 3 ? costWeight *(0.12 + 0.52 * uniform()): 0;
double credit[N]{};
double strength = rnd(3)? 0.12 + 0.35 * uniform(): 0;
if(!costOnly){
for(int i = l - 1;i <= r;++i)
credit[i]= strength * weakness(i);
}
for(int i = l;i <= r;++i){
int x = cur.v[i];
if(low[x]< high[x])active[activeCount++]= x;
if(costOnly)continue;
int no = 0,ni = 0;
for(int j = l;j <= r;++j){
int y = cur.v[j];
if(!possible[x][y]&& !possible[y][x])continue;
double distance = distanceWeight * min(160,abs(i - j));
if(travelWeight && abs(i - j)> 2){
int a = min(i,j),b = max(i,j);
i64 o = prefixO[b - 1]- prefixO[a];
i64 p = prefixP[b - 1]- prefixP[a];
int u = cur.v[a],v = cur.v[b];
i64 moveLeft = i64(output[v])* p - o * price[v];
i64 moveRight = o * price[u]- i64(output[u])* p;
distance += min(typical * 0.22,
travelWeight * max<i64>(0,min(moveLeft,moveRight)));
}
if(possible[x][y])
out[no++]={distance - merit[x][y]+ 0.46 * colBest[y]
- credit[j - 1],y};
if(possible[y][x])
in[ni++]={distance - merit[y][x]+ 0.46 * rowBest[y]
- credit[j],y};
}
outGuide[x].build(out,no);
inGuide[x].build(in,ni);
}
}
inline int mobility(int i,bool right){
int x = cur.v[i];
if(right){
int limit = min(regionR,high[x]);
for(int y : succ[x])limit = min(limit,pos[y]- 1);
return limit - i;
}
int limit = max(regionL,low[x]);
for(int y : pred[x])limit = max(limit,pos[y]+ 1);
return i - limit;
}
inline int distanceSample(int bound){
int type = rnd(9);
if(type < 3)bound = min(bound,6);
else if(type < 6)bound = min(bound,29);
return 1 + rnd(bound);
}
inline int blockSize(int bound){
if(bound <= 1)return 1;
if(!rnd(7))return 1 + rnd(bound);
return min(bound,2 + int(countr_zero(random32()|(1u << 12))));
}
inline bool scanRotation(int i,int j){
int left = regionL - 1,right = regionR;
int length = 2 + rnd(6);
bool reverse = random32()& 1;
if(i < j){
for(int side = 0;side < 2;++side){
if(reverse ^ bool(side)){
if(high[cur.v[i]]< j)continue;
int end = max(left,i - length);
for(int k = i - 1;k >= end;--k)
if(exchange(k,i,i,j))return true;
}else{
if(low[cur.v[j + 1]]> i + 1)continue;
int end = min(right,j + length);
for(int k = j + 1;k <= end;++k)
if(exchange(i,j,j,k))return true;
}
}
}else{
int bound = min(length,i - j - 1);
for(int t = 1;t <= bound;++t){
int k = reverse ? j + t : i - t;
if(exchange(j,k,k,i))return true;
k = reverse ? i - t : j + t;
if(2 * t < i - j && exchange(j,k,k,i))return true;
}
}
return false;
}
inline void guidedMove(){
bool forward = random32()& 1;
int x = active[rnd(activeCount)];
if(rnd(10)< 6){
double worst = weakness(pos[x]- int(!forward));
int trials = 1 + rnd(3);
for(int t = 0;t < trials;++t){
int y = active[rnd(activeCount)];
double w = weakness(pos[y]- int(!forward));
if(w > worst){
worst = w;
x = y;
}
}
}
int i,j;
if(forward){
int y = outGuide[x].pick();
if(!y)return;
i = pos[x];
j = pos[y]- 1;
}else{
int y = inGuide[x].pick();
if(!y)return;
i = pos[y];
j = pos[x]- 1;
}
if(i == j)return;
int left = regionL - 1,right = regionR;
int mode = rnd(12);
if(mode < 3){
scanRotation(i,j);
return;
}
if(mode < 10){
int k = -1;
if(mode < 5 && j > left){
int z = outGuide[cur.v[j]].pick();
if(z)k = pos[z]- 1;
}else if(mode < 7 && i < right){
int z = inGuide[cur.v[i + 1]].pick();
if(z)k = pos[z];
}
if(i < j){
if(k < left ||(k >= i && k <= j)){
if(i > left &&(j == right ||(random32()& 1)))
k = i -(rnd(3)? 1 : blockSize(i - left));
else if(j < right)
k = j +(rnd(3)? 1 : blockSize(right - j));
else return;
}
if(k < i)exchange(k,i,i,j);
else if(k > j)exchange(i,j,j,k);
}else{
if(i - j < 2)return;
if(k <= j || k >= i){
int length = distanceSample(i - j - 1);
k = random32()& 1 ? j + length : i - length;
}
exchange(j,k,k,i);
}
}else{
int a = min(i,j),c = max(i,j);
if(a == left ||(c < right &&(random32()& 1))){
if(c == right)return;
int xlen = rnd(3)? 1 : blockSize(c - a);
int zlen = rnd(3)? 1 : blockSize(right - c);
exchange(a,a + xlen,c,c + zlen);
}else{
int xlen = rnd(3)? 1 : blockSize(a - left);
int zlen = rnd(3)? 1 : blockSize(c - a);
exchange(a - xlen,a,c - zlen,c);
}
}
}
inline void propose(){
int type = rnd(100);
if(!costOnly && type < 33){
guidedMove();
return;
}
int i = pos[active[rnd(activeCount)]];
bool right = random32()& 1;
int limit = mobility(i,right);
if(limit <= 0){
right = !right;
limit = mobility(i,right);
if(limit <= 0)return;
}
int distance = distanceSample(limit);
if(type < 49){
int j = right ? i + distance : i - distance;
int l = min(i,j),r = max(i,j);
exchange(l - 1,l,r - 1,r);
return;
}
int a,b,c,d;
if(right){
b = i;
d = i + distance;
int x = type < 70 ? 1 : blockSize(i - regionL + 1);
a = b - x;
c = b;
if(type >= 85){
int z = rnd(3)? blockSize(distance): 1;
if(!rnd(3))z = min(x,distance);
c = d - z;
if(!rnd(4))a = b - 1;
}
}else{
a = i - distance - 1;
c = i - 1;
int z = type < 70 ? 1 : blockSize(regionR - i + 1);
d = c + z;
b = c;
if(type >= 85){
int x = rnd(3)? blockSize(distance): 1;
if(!rnd(3))x = min(z,distance);
b = a + x;
if(!rnd(4))d = c + 1;
}
}
exchange(a,b,c,d);
}
double calibrate(){
samples.clear();
temperature = 0;
probing = true;
for(int d = 1;d <= min(n - 1,9);++d){
for(int i = 1,j = i + d;j <= n;++i,++j){
exchange(i - 1,i,j - 1,j);
if(d > 1){
exchange(i - 1,i,i,j);
exchange(i - 1,j - 1,j - 1,j);
}
}
}
probing = false;
if(samples.empty())return costOnly ? 0.1 : 50.0;
auto mid = samples.begin()+ samples.size()/ 2;
nth_element(samples.begin(),mid,samples.end());
return max(1e-10,*mid);
}
void combineRegions(){
if(!haveBest || costOnly)return;
int farthest = 0,a = 0;
for(int d = 1;d <= n;++d){
farthest = max(farthest,pos[best.v[d]]);
if(farthest != d)continue;
if(d == a + 1){
a = d;
continue;
}
i64 dc = 0;
int dg = 0,dr = 0,oldOut = 0,newOut = 0;
int oldPrev = best.v[a],newPrev = best.v[a];
for(int i = a + 1;i <= d;++i){
int x = best.v[i],y = cur.v[i];
dc += i64(newOut)* price[y]- i64(oldOut)* price[x];
oldOut += output[x];
newOut += output[y];
Edge e = edges[newPrev][y],f = edges[oldPrev][x];
dg += e.gain - f.gain;
dr += e.risk - f.risk;
oldPrev = x;
newPrev = y;
}
int next = best.v[d + 1];
dg += edges[newPrev][next].gain - edges[oldPrev][next].gain;
dr += edges[newPrev][next].risk - edges[oldPrev][next].risk;
if(best.cost + dc <= budget){
double delta = scale * log(max(1e-8,double(best.gain + dg))/
max(1e-8,double(best.gain)))
- riskWeight * dr - costWeight * dc;
if(delta > 1e-8){
memcpy(best.v + a + 1,cur.v + a + 1,sizeof(int)*(d - a));
best.cost += dc;
best.gain += dg;
best.risk += dr;
best.value = objective(best);
if(best.cost < cheapest.cost)cheapest = best;
}
}
a = d;
}
}
namespace Chain{
unsigned locked[N],stamp;
inline int pivotCut(){
int offset = rnd(2);
int p = pos[active[rnd(activeCount)]]- offset;
double maximum = weakness(p);
int trials = rnd(7);
while(trials--){
int q = pos[active[rnd(activeCount)]]- offset;
double w = weakness(q);
if(w > maximum){
maximum = w;
p = q;
}
}
return p;
}
inline int outgoing(int p,int rank){
if(p >= regionL){
int x = outGuide[cur.v[p]].pick(rank);
if(x)return pos[x]- 1;
}
return regionL - 1 + rnd(regionR - regionL + 2);
}
inline int incoming(int p,int rank){
if(p < regionR){
int x = inGuide[cur.v[p + 1]].pick(rank);
if(x)return pos[x];
}
return regionL - 1 + rnd(regionR - regionL + 2);
}
void attempt(double typical){
int l = regionL - 1,r = regionR;
int pivot = pivotCut();
int depth = 2 + rnd(5);
if(!temperature && !rnd(4))depth += 2;
double target = cur.value - temperature * 0.63 *
logarithms[random32()& 16383]+ 1e-8;
double floorValue = target - typical *(0.015 + 0.090 * uniform());
double noise = typical *(0.004 + 0.032 * uniform());
double recovery = 0.86 + 0.24 * uniform();
Route original = cur;
int first = r,last = l;
++stamp;
for(int step = 0;step < depth;++step){
int* v = cur.v;
Change finish{},next{};
int open = 0;
double bestEnd = target,bestRank = floorValue;
auto consider =[&](int a,int b,int c,int d){
if(locked[v[a]]== stamp || locked[v[b]]== stamp ||
locked[v[c]]== stamp || locked[v[d]]== stamp)return;
Change m;
if(!inspect(m,a,b,c,d))return;
i64 nc = cur.cost + m.dc;
double upper = cur.value + gainWeight * m.dg
- riskWeight * m.dr - costWeight * m.dc;
bool checked = false;
if(nc <= budget && upper > bestEnd){
if(!legalExchange(a,b,c,d))return;
checked = true;
double exact = scale * log(max(1e-8,double(cur.gain + m.dg)))
- riskWeight *(cur.risk + m.dr)- costWeight * nc;
if(exact > bestEnd){
bestEnd = exact;
finish = m;
return;
}
}
if(finish.d || step + 1 == depth)return;
int broken = v[a];
double worst = edgeLoss(v[a],v[c + 1]);
auto inspectEdge =[&](int x,int y){
double w = edgeLoss(x,y);
if(w > worst){
worst = w;
broken = x;
}
};
inspectEdge(v[b],v[d + 1]);
if(b == c)inspectEdge(v[d],v[a + 1]);
else{
inspectEdge(v[d],v[b + 1]);
inspectEdge(v[c],v[a + 1]);
}
double rank = upper + recovery * worst
- costWeight * min(15.0,penalty)* excess(nc);
if(rank + noise <= bestRank)return;
rank += noise * uniform();
if(rank <= bestRank ||(!checked && !legalExchange(a,b,c,d)))
return;
bestRank = rank;
next = m;
open = broken;
};
auto rotate =[&](int j,int k){
if(pivot < j && j < k)consider(pivot,j,j,k);
else if(j < k && k < pivot)consider(j,k,k,pivot);
else if(k < pivot && pivot < j)consider(k,pivot,pivot,j);
};
int fan = 4 + rnd(4);
int out[8],in[8];
for(int h = 0;h < fan;++h){
out[h]= outgoing(pivot,h < 3 ? h : -1);
in[h]= incoming(pivot,h < 3 ? h : -1);
}
for(int h = 0;h < fan;++h){
int j = out[h],k = in[h];
if(j != pivot && locked[v[j]]!= stamp){
for(int t = 0;t < fan;++t)rotate(j,in[t]);
rotate(j,outgoing(j,0));
rotate(j,outgoing(j,-1));
if(pivot < j){
if(j < r)rotate(j,j + 1);
if(pivot > l)rotate(j,pivot - 1);
}else if(j + 1 < pivot){
rotate(j,j + 1);
rotate(j,pivot - 1);
}
int a = min(j,pivot),c = max(j,pivot);
if(c < r){
int len = min({1 + rnd(3),c - a,r - c});
consider(a,a + len,c,c + len);
}
if(a > l)consider(a - 1,a,c - 1,c);
}
if(k != pivot && locked[v[k]]!= stamp){
rotate(incoming(k,0),k);
rotate(incoming(k,-1),k);
if(k < pivot){
if(pivot < r)rotate(pivot + 1,k);
if(k > l)rotate(k - 1,k);
}else if(pivot + 1 < k){
rotate(pivot + 1,k);
rotate(k - 1,k);
}
}
}
if(finish.d){
perform(finish);
return;
}
if(!next.d)break;
first = min(first,next.a);
last = max(last,next.d);
locked[v[next.a]]= locked[v[next.b]]= stamp;
locked[v[next.c]]= locked[v[next.d]]= stamp;
locked[open]= 0;
perform(next);
pivot = pos[open];
}
if(first < last){
cur = original;
synchronize(first + 1,last);
}
}
}// namespace Chain
bool valid(const Route&);
namespace Stitch{
constexpr int V=65536,A=150000,S=1<<17;
struct Node{u64 key;int mass,sum,in,out,next,layer;}node[V];
struct Arc{double value;int x,from,to,previous,next,parent;}arc[A];
int loc[S],stamp[S],epoch,tail[N],len[N],path[N],nv,na,limit;
u64 salt[N];
void init(){
for(int x=1;x<=n;x++){
u64 k=x+0x9e3779b97f4a7c15ULL;
k=(k^(k>>30))*0xbf58476d1ce4e5b9ULL;
k=(k^(k>>27))*0x94d049bb133111ebULL;salt[x]=k^(k>>31);
}
}
inline int lookup(int i,u64 h,int m,int s,bool add){
unsigned a=h&(S-1);
for(;;a=(a+1)&(S-1)){
if(stamp[a]!=epoch){
if(!add)return 0;
int u=++nv;
stamp[a]=epoch;loc[a]=u;node[u]={h,m,s,0,0,tail[i],i};tail[i]=u;len[i]++;return u;
}
int u=loc[a];auto &q=node[u];
if(q.key==h&&q.mass==m&&q.sum==s&&q.layer==i)return u;
}
}
void start(){
++epoch;nv=na=limit=0;
fill(tail,tail+n+1,0);fill(len,len+n+1,0);
path[0]=lookup(0,0,0,0,true);
}
inline void edge(int u,int v,int x){
for(int k=node[u].out;k;k=arc[k].next)if(arc[k].x==x)return;
if(na+2>=A){limit=1;return;}
int k=++na;
arc[k]={-1.e100,x,u,v,node[v].in,node[u].out,0};
node[u].out=node[v].in=k;
}
template<class T> bool add(int l,int r,const T *order){
if(max(nv-V,na-A)+r-l+3>=0){limit=1;return false;}
int u=path[l-1];
for(int i=l;i<=r;i++){
int x=order[i-l];auto &z=node[u];
int v=lookup(i,z.key^salt[x],z.mass+output[x],z.sum+x,true);
edge(u,v,x);path[i]=v;u=v;
}
return true;
}
bool optimize(Route &champ,double guard){
double g=scale/max(1.,double(champ.gain));
double winner=-1.e100;int last=0;
int checked=0;
for(int i=0;i<n;i++)for(int u=tail[i];u;u=node[u].next){
const auto &s=node[u];
for(int q=s.out;q;q=arc[q].next){
auto &a=arc[q];int x=a.x,k=0;
double val=i?-1.e100:0.;
for(int j=s.in;j;j=arc[j].previous){
if(!((++checked)&32767)&&elapsed()>=guard)return false;
auto &b=arc[j];auto e=edges[b.x][x];
double here=b.value+g*e.gain-riskWeight*e.risk;
if(here>val){val=here;k=j;}
}
a.value=val-costWeight*i64(s.mass)*price[x];a.parent=k;
if(i==n-1&&a.value>winner){winner=a.value;last=q;}
}
}
if(!last)return false;
Route item;item.cost=fixedCost;item.gain=quality;
for(int i=n;i>0;i--){
if(!last)return false;
auto &a=arc[last];int x=a.x;item.v[i]=x;
auto e=edges[x][item.v[i+1]];
item.cost+=i64(node[a.from].mass)*price[x];item.gain+=e.gain;item.risk+=e.risk;last=a.parent;
}
item.value=objective(item);
if(last||item.cost>budget||item.value<=champ.value+1.e-7)return false;
if(!valid(item))return false;
champ=item;
if(cheapest.cost>champ.cost)cheapest=champ;
return true;
}
#define STITCH_FROM .24
#define STITCH_FEED 0
bool recording;
void begin(){
start();add(1,n,best.v+1);add(1,n,cur.v+1);recording=true;
}
void collect(int l,int r){
if(!recording)return;
if(!add(l+1,r,cur.v+l+1))begin();
}
bool flush(double guard){
if(!recording||elapsed()>=guard)return false;
add(1,n,best.v+1);
bool win=optimize(best,guard);
return win;
}
}
namespace Lattice{
#define AGGRESS 0
#define BID 0
#define ENERGY 0
#define FROZEN 0
float spread;
int pinned;
unsigned epoch,lockId[N];
int brokenNext[N];
unsigned brokenId[N];
int left,right;
double bias;
inline float w(int i){return tariff[i];}
float kernel[N][N],revLoss[N][N];
int freedom;
void pricing(){
double wg=scale/max(1.,double(best.gain));
double sum=0,sq=0,cnt=0;
int l[N],h[N];
int bars=0;
for(int i=1;i<=n;i++){
l[i]=low[i];h[i]=high[i];
for(int x:pred[i])l[i]=max(l[i],pos[x]+1);
for(int x:succ[i])h[i]=min(h[i],pos[x]-1);
bars+=h[i]-l[i];
for(int j=1;j<=n;j++){
if(!possible[i][j]){loss[i][j]=1.e20f;continue;}
float x=wg*edges[i][j].gain-riskWeight*edges[i][j].risk;
loss[i][j]=-x;
cnt++;sum+=x;sq+=double(x)*x;
}
}
freedom=bars/n;
spread=max(0.001,sqrt(max(0.,sq/max(1.,cnt)-pow(sum/max(1.,cnt),2))));
pinned=0;
float temp=.11f*spread;
double a[N]{},b[N]{},mx[N]{};
for(int i=0;i<=n;i++){
if(i&&low[i]==high[i])pinned++;
b[i]=1.;
double top=-1.e60;
for(int j=0;j<=n;j++){
bool legal=i?(j?possible[i][j]:high[i]==n&&succ[i].empty()):j&&low[j]==1&&pred[j].empty();
if(!legal){kernel[i][j]=-1.e30f;continue;}
if(!i||!j)loss[i][j]=0;
int diff=i&&j?abs(pos[i]+1-pos[j]):0;
int gap=i&&j?max({0,l[i]+1-h[j],l[j]-h[i]-1}):0;
float tax=spread*min(1.5f,.0021f*diff+.018f*gap);
kernel[i][j]=-loss[i][j]-tax;
top=max(top,double(kernel[i][j]));
}
mx[i]=top;
for(int j=0;j<=n;j++){
float &x=kernel[i][j];
x=x<-1.e25f?0.f:expf(max(-48.,(x-top)/temp));
}
}
for(int pass=0;pass<6;pass++){
double r[N]{};
for(int i=0;i<=n;i++){
double t=0;
for(int j=0;j<=n;j++)t+=kernel[i][j]*b[j];
a[i]=1./max(t,1.e-36);
for(int j=0;j<=n;j++)r[j]+=a[i]*kernel[i][j];
}
for(int j=0;j<=n;j++)b[j]=min(1.e32,1./max(r[j],1.e-36));
}
for(int j=0;j<=n;j++)b[j]=-temp*log(b[j]);
for(int i=0;i<=n;i++){
a[i]=mx[i]-temp*log(a[i]);
for(int j=0;j<=n;j++)revLoss[j][i]=(loss[i][j]+=a[i]+b[j]);
}
}
void activate(){
for(int i=0;i<=n;i++)tariff[i]=loss[cur.v[i]][cur.v[i+1]];
online=true;
}
struct Best{
int a=0,b=0,c=0,d=0,pivot=0;
float rank=-1.e25f;
};
struct Walk{
int touchL,touchR;
void commit(const Change &m){
touchL=min(touchL,m.a);touchR=max(touchR,m.d);perform(m);
}
int rad,arm,swapWidth,taboo;
float current,need,fee,eta,cover,noise;
Best closed,open;
bool end;
inline float bonus()const{
return noise*(float(int(random32()&65535))-32767.5f)*3.0517578125e-5f;
}
template<bool four,int direction=0> inline void inspectMove(int a,int b,int c,int d){
const int *v=cur.v;
int x=v[a],y=v[b],z=v[d],t=v[c];
int nx=v[c+1],ny=v[d+1],nz=v[four?b+1:a+1],nt=v[a+1];
if(taboo>=0){
if(four){
if(lockId[x]==epoch||lockId[y]==epoch||lockId[z]==epoch||lockId[t]==epoch)return;
if((brokenId[x]==epoch&&nx==taboo)||(brokenId[y]==epoch&&ny==taboo)||
(brokenId[z]==epoch&&nz==taboo)||(brokenId[t]==epoch&&nt==taboo))return;
}else if(direction==1){
if(lockId[x]==epoch||lockId[z]==epoch||ny==taboo)return;
}else if(direction==2){
if(lockId[x]==epoch||lockId[y]==epoch||nz==taboo)return;
}else{
if(lockId[y]==epoch||lockId[z]==epoch||nx==taboo)return;
}
}
float u=direction==2?revLoss[nx][x]:loss[x][nx],v1=loss[y][ny],
u2=direction==1||direction==3?revLoss[nz][z]:loss[z][nz],v2=four?loss[t][nt]:-1.e25f;
i64 dc=exchangeCost(a,b,c,d);
float value=current+w(a)+w(b)+w(d)-u-v1-u2-fee*dc;
if(four)value+=w(c)-v2;
i64 more=cur.cost+dc-budget;
if(more>0)value-=eta*more;
if(value>=need&&more<=0){
float score=value+.52f*bonus();
if(score>closed.rank){
if(four&&!legalExchange(a,b,c,d))return;
closed={a,b,c,d,0,score};
}
}
if(!end&&(AGGRESS||!closed.d||closed.rank<.65f*noise)){
float hole=max(max(u,v1),max(u2,v2));
float score=value+cover*hole;
if(score+noise<=open.rank)return;
score+=bonus();if(score<=open.rank)return;
if(four&&!legalExchange(a,b,c,d))return;
if(hole>1.e14f)return;
int root=hole==u?x:hole==v1?y:hole==u2?z:t;
open={a,b,c,d,root,score};
}
}
template<bool reverse> inline void line(int i,int j,int lo,int hi,int pivot){
if(lo>hi)return;
const int *v=cur.v;
int h=v[i],g=v[j];
if(lockId[h]==epoch||lockId[g]==epoch)return;
if(!reverse&&i==pivot&&v[j+1]==taboo)return;
float fixed=loss[h][v[j+1]];
const float *out=loss[g],*in=revLoss[v[i+1]];
int ban=j==pivot?taboo:-1;
i64 O=prefixO[j]-prefixO[i],P=prefixP[j]-prefixP[i];
for(int it=lo;it<=hi;it++){
int k=reverse?hi+lo-it:it;
int t=v[k];
if(lockId[t]==epoch||v[k+1]==ban)continue;
int a=reverse?k:i,b=reverse?i:j,d=reverse?j:k;
i64 dc=reverse?O*(prefixP[b]-prefixP[k])-P*(prefixO[b]-prefixO[k])
:P*(prefixO[k]-prefixO[b])-O*(prefixP[k]-prefixP[b]);
float e=out[v[k+1]],f=in[t];
float u=reverse?f:fixed,v1=reverse?fixed:e,u2=reverse?e:f;
float value=current+w(a)+w(b)+w(d)-u-v1-u2-fee*dc;
i64 more=cur.cost+dc-budget;
if(more>0)value-=eta*more;
if(value>=need&&more<=0){
float score=value+.52f*bonus();
if(score>closed.rank)closed={a,b,b,d,0,score};
}
if(!end&&(AGGRESS||!closed.d||closed.rank<.65f*noise)){
float hole=max(max(u,v1),u2);
float score=value+cover*hole;
if(score+noise<=open.rank)continue;
score+=bonus();if(score<=open.rank||hole>1.e14f)continue;
int root=hole==u?v[a]:hole==v1?v[b]:v[d];
open={a,b,b,d,root,score};
}
}
}
void sweep(int p){
const int *v=cur.v;
taboo=brokenId[v[p]]==epoch?brokenNext[v[p]]:-1;
int cap=min(arm,right-p),minLow[N];
minLow[0]=N;
for(int k=1;k<=cap;k++){
minLow[k]=min(minLow[k-1],p+k-low[v[p+k]]);
if(minLow[k]<1){cap=k-1;break;}
}
int maxH=min(arm,p-left);
for(int h=1;h<=maxH&&cap;h++){
int i=p-h+1,x=v[i];cap=min(cap,high[x]-i);
for(int y:succ[x])if(pos[y]>p)cap=min(cap,pos[y]-p-1);
while(cap&&minLow[cap]<h)--cap;
if(h>1)cap=min(cap,rad);
line<false>(p-h,p,p+1,p+min(cap,h>rad?1:arm),p);
}
int accepted[N],front=p;
int slack=arm;
for(int b=p+1;b<right&&b<=p+arm;b++){
int h=b-p;slack=min(slack,high[v[b]]-b);if(!slack)break;
int stop=min(right,b+min(slack,h==1?arm:h>rad?1:rad));
int d=b+1;
for(;d<=stop;d++){
int x=v[d];if(d-low[x]<h)break;
if(edgeCount){
if(d>front){
front=d;int ban=N;
for(int y:pred[x])if(pos[y]>p)ban=min(ban,pos[y]);
accepted[d]=ban;
}
if(accepted[d]<=b)break;
}
}
line<false>(p,b,b+1,d-1,p);
}
slack=arm;front=p;
for(int b=p-1;b>left&&b>=p-arm;b--){
int k=p-b;slack=min(slack,b+1-low[v[b+1]]);if(!slack)break;
int stop=max(left,b-min(slack,k==1?arm:k>rad?1:rad));
int a=b-1;
for(;a>=stop;a--){
int x=v[a+1];if(high[x]-(a+1)<k)break;
if(edgeCount){
if(a<front){
front=a;int ban=0;
for(int y:succ[x])if(pos[y]<=p)ban=max(ban,pos[y]);
accepted[a]=ban;
}
if(accepted[a]>b)break;
}
}
line<true>(b,p,a+1,b-1,p);
}
if(swapWidth){
int h=rnd(4)?1:2+rnd(2);
for(int a:{p,p-h}){
if(a<left||a+h>right)continue;
int smaller=max(left,a-swapWidth),larger=min(right-h,a+swapWidth);
for(int c=smaller;c<=larger;c++){
if(abs(a-c)<=h)continue;
int i=min(a,c),j=max(a,c);
if(high[v[i+h]]<j+h||low[v[j+1]]>i+1)continue;
inspectMove<true>(i,i+h,j,j+h);
}
}
}
}
bool attempt(float T,int depth,float scatter){
int p=pos[active[rnd(activeCount)]]-rnd(2);
int trials=freedom<30?rnd(4):2+rnd(5);
while(trials--){
int q=pos[active[rnd(activeCount)]]-rnd(2);
if(w(q)>w(p))p=q;
}
touchL=touchR=p;
++epoch;
int mode=rnd(10);
rad=mode<4?7:mode<8?11:mode<9?18:26;
if(FROZEN&&freedom>90)rad=mode<5?6:mode<9?9:14;
arm=mode<3?rad:mode<6?rad+12:mode<9?rad+35:rad+100;
swapWidth=(pinned?rnd(5):!rnd(6))?13+rnd(38):0;
Route base=cur,provisional;
int first=right,last=left;
need=1e-5-T*logarithms[random32()&16383];
noise=spread*scatter;
cover=BID?.953f+.083f*uniform():.866f+.160f*uniform();
fee=costWeight*bias;eta=costWeight*min(30.,penalty);
bool staged=false;
for(int k=0;k<depth;k++){
current=cur.value-base.value-(bias-1)*costWeight*(cur.cost-base.cost);
closed=Best{};open=Best{};open.rank=need-spread*.09f;
end=k+1==depth;
sweep(p);
if(closed.d){
const Best &b=closed;
Change m;
if(inspect(m,b.a,b.b,b.c,b.d)){
double value=scale*log(max(1.e-8,double(cur.gain+m.dg)))
-costWeight*(cur.cost+m.dc)-riskWeight*(cur.risk+m.dr)
-base.value-(bias-1)*costWeight*(cur.cost+m.dc-base.cost);
if(value>=1.e-7&&(!AGGRESS||!open.d||end||open.rank<value+.19f*spread)){
if(value>need+1.e-7){commit(m);return true;}
break;
}
if(value>need+1.e-7){
Route tmp=cur;
commit(m);
if(!open.d||end)return true;
staged=true;
provisional=cur;need=value;
cur=tmp;synchronize(m.a+1,m.d);
}
}
}
if(!open.d)break;
const Best &b=open;
Change m;if(!inspect(m,b.a,b.b,b.c,b.d))break;
for(int q:{b.a,b.b,b.c,b.d}){
int x=cur.v[q];lockId[x]=epoch;
if(brokenId[x]!=epoch){brokenId[x]=epoch;brokenNext[x]=cur.v[q+1];}
}
first=min(first,b.a);last=max(last,b.d);
commit(m);
lockId[b.pivot]=0;
p=pos[b.pivot];
}
if(staged){restore(provisional);return true;}
if(first<last){cur=base;synchronize(first+1,last);}
return false;
}
};
void run(double stop,double f0,double f1,double b0,double b1,int lo,int hi){
if(elapsed()>=stop||activeCount<2)return;
left=regionL-1;right=regionR;
double start=elapsed();
int stale=0,seen=0,yes=0;
double control=1;
Walk q;
Stitch::init();Stitch::recording=false;
int tick=1;double next=STITCH_FROM;
while(true){
double now=elapsed();if(now>=stop)break;
double t=(now-start)/(stop-start);
if(t>=next||(Stitch::recording&&(Stitch::nv>44000||Stitch::na>105000))){
if(Stitch::flush(stop)&&STITCH_FEED&&t>.55)restore(best);
Stitch::begin();next=t+(t<.72?.22:.13);
}
bias=b0+(b1-b0)*min(t*2.,1.);
float heat=spread*(f0>0?f0*pow(max(.008,f1/f0),t):0.)*control;
if(seen>=192){
double goal=ENERGY?.025+.65*pow(1.-t,1.16):.032+.54*(1.-t);
double rate=double(yes)/seen;
control=clamp(control*exp(.23*(goal-rate)/(.10+goal)),.23,2.9);
seen=yes=0;
}
if(t*16>tick){
if(t>.80&&cur.value<best.value-scale*.0001){restore(best);Stitch::collect(0,n);}
tick++;
}
for(int j=0;j<6;j++){
int depth=lo+int((hi-lo)*t);
if(q.attempt(heat,depth,.04f+.135f*(1.-t))){
stale=0;yes++;Stitch::collect(q.touchL,q.touchR);
}else stale++;
seen++;
}
if(stale>350&&cur.value<best.value&&cur.cost<=budget){
combineRegions();restore(best);Stitch::collect(0,n);stale=0;
}
}
Stitch::flush(min(deadline-2.,stop+8.));Stitch::recording=false;
combineRegions();
}
}
void anneal(double stop,double typical,double factor,double* adaptive = nullptr){
double begin = elapsed();
if(!activeCount || begin >= stop)return;
double endFactor = costOnly ? 0.004 : min(0.014,factor * 0.32);
double cooling = log(endFactor / factor);
double startT = typical * factor;
int initialNext[N]{};
if(adaptive)
for(int i = regionL - 1;i <= regionR;++i)
initialNext[cur.v[i]]= cur.v[i + 1];
int stranded = 0,batches = 0;
bool measured = false,recovered = false;
double now = begin,chainTime = 0;
while(now < stop){
double progress =(now - begin)/(stop - begin);
temperature = startT * exp(cooling * progress);
if(progress > 0.87)
temperature *= max(0.0,(1.0 - progress)/ 0.13);
if(adaptive && !measured && progress >= 0.23){
int changed = 0;
for(int i = regionL - 1;i <= regionR;++i)
changed += initialNext[cur.v[i]]!= cur.v[i + 1];
double ratio = double(changed)/(regionR - regionL + 2);
*adaptive = clamp(*adaptive * exp(0.35 *(0.40 - ratio)),
0.024,0.16);
measured = true;
}
if(!costOnly && !recovered && progress > 0.76){
recovered = true;
combineRegions();
if(cur.cost > budget || cur.value < best.value - typical * 0.72)
restore(best);
}
if(!costOnly && activeCount >= 6 && cur.cost <= budget &&
progress > 0.13){
double allocation =(progress - 0.13)*(stop - begin)
*(adaptive ? 0.25 : 0.34);
if(chainTime < allocation){
double mark = elapsed();
int count = progress < 0.43 ? 3 : 6;
for(int h = 0;h < count;++h){
if(h && elapsed()>= stop)break;
Chain::attempt(typical);
}
now = elapsed();
chainTime += now - mark;
if(now >= stop)break;
}
}
int over = 0;
for(int k = 0;k < 1024;++k){
propose();
over += cur.cost > budget;
if(costOnly && haveBest)return;
}
if(!costOnly){
if(over > 300)penalty = min(1e8,penalty * 1.20 + 0.018);
else if(over < 50)penalty = max(0.02,penalty * 0.962);
if(over == 1024){
if(++stranded >= 22){
restore(best);
stranded = 0;
}
}else stranded = 0;
if((++batches & 63)== 0 && !adaptive)
combineRegions();
}
now = elapsed();
}
if(!costOnly)combineRegions();
}
void polish(double stop,int radius){
temperature = 0;
for(int d = 1;d <= min(n - 1,radius);++d){
if(elapsed()>= stop)return;
for(int i = 1,j = i + d;j <= n;++i,++j){
exchange(i - 1,i,j - 1,j);
if(d > 1){
exchange(i - 1,i,i,j);
exchange(i - 1,j - 1,j - 1,j);
}
if(d >= 4 && d <= 60){
exchange(i - 1,i + 1,i + 1,j);
exchange(i - 1,j - 2,j - 2,j);
exchange(i - 1,i + 1,j - 2,j);
}
if(d >= 6 && d <= 24){
exchange(i - 1,i + 2,i + 2,j);
exchange(i - 1,j - 3,j - 3,j);
}
}
}
}
int chooseLeft(int length){
if(length >= n)return 1;
if(costOnly || rnd(10)< 4)return 1 + rnd(n - length + 1);
if(!rnd(9))return rnd(2)? 1 : n - length + 1;
int pivot = 1 + rnd(n - 1);
double worst = weakness(pivot);
int trials = 3 + rnd(8);
for(int i = 0;i < trials;++i){
int p = 1 + rnd(n - 1);
double w = weakness(p);
if(w > worst){
worst = w;
pivot = p;
}
}
return clamp(pivot - length / 4 - rnd(max(1,length / 2)),
1,n - length + 1);
}
namespace Local{
constexpr int K = 48;
constexpr int HASH_BITS = 18;
constexpr int HASH_SIZE = 1 << HASH_BITS;
constexpr double FORBIDDEN = 1e50;
struct Unit{
int l,r,head,tail,length;
int out,pay,oldOut,earliest,latest;
u64 required,after;
};
struct Memo{
u64 key;
double value;
i64 cost;
unsigned tag;
};
Unit unit[K + 2];
Memo memo[HASH_SIZE];
int m,leftEnd,rightEnd,span;
bool backwards;
double cw,stopTime;
int visits,visitLimit;
bool interrupted;
unsigned tag;
u64 full,late[N];
double reduced[K + 2][K + 2];
double floorCost[K + 2][K + 2];
double inversion[K + 2][K + 2];
u64 positive[K + 2];
int rowMatch[K + 2],colMatch[K + 2];
double rowSecond[K + 2],colSecond[K + 2];
int choices[K + 2][K + 2],choiceCount[K + 2];
int path[K + 2],answer[K + 2];
double improvement;
bool changed;
int arcGain[K + 2][K + 2],oldGain;
double repair[K + 2][K + 2];
inline u64 bit(int i){
return u64(1)<< i;
}
inline double connection(int i,int j){
if(costOnly)return 0;
int x = i == m ? cur.v[backwards ? rightEnd + 1 : leftEnd - 1]
: unit[i].tail;
int y = j == m ? cur.v[backwards ? leftEnd - 1 : rightEnd + 1]
: unit[j].head;
Edge e = backwards ? edges[y][x]: edges[x][y];
arcGain[i][j]= e.gain;
return gainWeight * e.gain - riskWeight * e.risk;
}
inline double orderLoss(int i,u64 remaining){
double value = 0;
u64 bits = positive[i]& remaining;
while(bits){
int j = int(countr_zero(bits));
bits &= bits - 1;
value += inversion[i][j];
}
return value;
}
void prepareUnits(int count,int length,double typical){
m = count;
span = length;
leftEnd = chooseLeft(span);
rightEnd = leftEnd + span - 1;
backwards = random32()& 1;
full = bit(m)- 1;
int cuts[K + 2];
cuts[0]= leftEnd - 1;
cuts[m]= rightEnd;
if(span == m){
for(int j = 1;j < m;++j)cuts[j]= cuts[0]+ j;
}else{
pair<double,int> rank[N];
double noise = max(1e-7,typical)*
(rnd(4)? 0.10 + 0.52 * uniform(): 0.022 + 0.085 * uniform());
for(int p = leftEnd;p < rightEnd;++p){
double w = costOnly ? 0.0 : -weakness(p);
rank[p - leftEnd]={w + noise * uniform(),p};
}
nth_element(rank,rank + m - 1,rank + span - 1);
for(int j = 1;j < m;++j)cuts[j]= rank[j - 1].second;
sort(cuts + 1,cuts + m);
}
int owner[N];
int accumulated = 0;
for(int j = 0;j < m;++j){
int k = backwards ? m - 1 - j : j;
Unit& u = unit[j];
u.l = cuts[k]+ 1;
u.r = cuts[k + 1];
u.length = u.r - u.l + 1;
u.head = cur.v[backwards ? u.r : u.l];
u.tail = cur.v[backwards ? u.l : u.r];
u.out = prefixO[u.r]- prefixO[u.l - 1];
u.pay = prefixP[u.r]- prefixP[u.l - 1];
if(backwards)swap(u.out,u.pay);
u.oldOut = accumulated;
accumulated += u.out;
u.earliest = 0;
u.latest = span - u.length;
u.required = u.after = 0;
for(int p = u.l;p <= u.r;++p)owner[p]= j;
}
for(int j = 0;j < m;++j){
Unit& u = unit[j];
for(int p = u.l;p <= u.r;++p){
int x = cur.v[p];
int offset = backwards ? u.r - p : p - u.l;
int lo = backwards ? rightEnd - high[x]: low[x]- leftEnd;
int hi = backwards ? rightEnd - low[x]: high[x]- leftEnd;
u.earliest = max(u.earliest,lo - offset);
u.latest = min(u.latest,hi - offset);
for(int y :(backwards ? succ[x]: pred[x])){
int q = pos[y];
if(q >= leftEnd && q <= rightEnd && owner[q]!= j)
u.required |= bit(owner[q]);
}
}
for(int i = 0;i < j;++i){
if(u.earliest + u.length > unit[i].latest)
u.required |= bit(i);
}
u64 req = u.required;
while(req){
int i = int(countr_zero(req));
req &= req - 1;
u.required |= unit[i].required;
u.earliest = max(u.earliest,unit[i].earliest + unit[i].length);
}
int total = 0;
req = u.required;
while(req){
int i = int(countr_zero(req));
req &= req - 1;
unit[i].after |= bit(j);
total += unit[i].length;
}
u.earliest = max(u.earliest,total);
}
fill(late,late + span + 1,u64(0));
for(int i = m - 1;i >= 0;--i){
Unit& u = unit[i];
int total = 0;
u64 after = u.after;
while(after){
int j = int(countr_zero(after));
after &= after - 1;
total += unit[j].length;
u.latest = min(u.latest,unit[j].latest - u.length);
}
u.latest = min(u.latest,span - u.length - total);
if(u.latest + 1 <= span)
late[max(0,u.latest + 1)]|= bit(i);
}
for(int t = 1;t <= span;++t)late[t]|= late[t - 1];
}
void assignmentBound(){
int size = m + 1;
double a[K + 3]{},b[K + 3]{},dist[K + 3];
int match[K + 3]{},from[K + 3];
bool seen[K + 3];
for(int root = 1;root <= size;++root){
match[0]= root;
int col = 0;
fill(dist,dist + size + 1,INF);
fill(seen,seen + size + 1,false);
do{
seen[col]= true;
int row = match[col],next = 0;
double delta = INF;
for(int j = 1;j <= size;++j){
if(seen[j])continue;
double value = reduced[row - 1][j - 1]- a[row]- b[j];
if(value < dist[j]){
dist[j]= value;
from[j]= col;
}
if(dist[j]< delta){
delta = dist[j];
next = j;
}
}
for(int j = 0;j <= size;++j){
if(seen[j]){
a[match[j]]+= delta;
b[j]-= delta;
}else dist[j]-= delta;
}
col = next;
}while(match[col]);
do{
int prev = from[col];
match[col]= match[prev];
col = prev;
}while(col);
}
for(int j = 0;j <= m;++j){
int i = match[j + 1]- 1;
rowMatch[i]= j;
colMatch[j]= i;
}
for(int i = 0;i <= m;++i)
for(int j = 0;j <= m;++j)
reduced[i][j]= max(0.0,reduced[i][j]- a[i + 1]- b[j + 1]);
for(int pass = 0;pass < 2;++pass){
for(int i = 0;i <= m;++i){
int j = rowMatch[i];
double r = INF,c = INF;
for(int k = 0;k <= m;++k){
if(k != j)r = min(r,reduced[i][k]);
if(k != i)c = min(c,reduced[k][j]);
}
if(r > 1e30 || c > 1e30)continue;
double shift =(r - c)* 0.5;
for(int k = 0;k <= m;++k){
if(k != j)reduced[i][k]-= shift;
if(k != i)reduced[k][j]+= shift;
}
}
}
for(int i = 0;i <= m;++i){
rowSecond[i]= colSecond[i]= INF;
for(int j = 0;j <= m;++j){
if(rowMatch[i]!= j)
rowSecond[i]= min(rowSecond[i],reduced[i][j]);
if(colMatch[i]!= j)
colSecond[i]= min(colSecond[i],reduced[j][i]);
}
rowSecond[i]= min(1e15,max(0.0,rowSecond[i]));
colSecond[i]= min(1e15,max(0.0,colSecond[i]));
}
for(int i = 0;i <= m;++i)
for(int j = 0;j <= m;++j)
repair[i][j]= i == j ? 0.0 : max(0.0,reduced[i][rowMatch[j]]);
for(int k = 0;k <= m;++k){
for(int i = 0;i <= m;++i){
double base = repair[i][k];
if(i == k || base > 1e30)continue;
for(int j = 0;j <= m;++j)
repair[i][j]= min(repair[i][j],base + repair[k][j]);
}
}
}
inline double repairBound(u64 broken,u64 rows){
u64 starts = broken & rows,ends = broken & ~rows;
if(!starts || !ends)return 0;
int a = int(countr_zero(starts)),b = int(countr_zero(ends));
u64 otherStarts = starts &(starts - 1);
u64 otherEnds = ends &(ends - 1);
if(!otherStarts || !otherEnds)return repair[a][b];
if(!(otherStarts &(otherStarts - 1))){
int c = int(countr_zero(otherStarts));
int d = int(countr_zero(otherEnds));
return min(repair[a][b]+ repair[c][d],
repair[a][d]+ repair[c][b]);
}
double total = 0;
while(starts){
int i = int(countr_zero(starts));
starts &= starts - 1;
double minimum = INF;
for(u64 q = ends;q;q &= q - 1)
minimum = min(minimum,repair[i][countr_zero(q)]);
total += minimum;
}
return total;
}
double prepareBound(){
cw = costWeight;
if(!costOnly && costWeight *(budget - cur.cost)< 18.0 && !rnd(3))
cw *= 1.0 + min(5.0,penalty)* uniform();
for(int i = 0;i <= m;++i){
positive[i]= 0;
for(int j = 0;j <= m;++j){
inversion[i][j]= 0;
if(i == m || j == m || i == j)continue;
if((unit[i].required | unit[i].after)& bit(j))continue;
i64 delta = i64(unit[i].out)* unit[j].pay
- i64(unit[j].out)* unit[i].pay;
if(delta > 0){
positive[i]|= bit(j);
inversion[i][j]= cw * double(delta);
}
}
}
for(int i = 0;i <= m;++i){
for(int j = 0;j <= m;++j){
bool legal = i != j;
if(i == m && j < m){
legal = !unit[j].required && unit[j].earliest == 0;
}else if(j == m && i < m){
legal = !unit[i].after &&
unit[i].latest >= span - unit[i].length;
}else if(i < m && j < m){
legal = legal && !(unit[i].required & bit(j))
&& !(unit[i].after & unit[j].required)
&& unit[i].earliest + unit[i].length <= unit[j].latest
&& unit[i].latest + unit[i].length >= unit[j].earliest;
}
double base = 0;
if(!costOnly && legal && i < m && j < m)
base = inversion[i][j]+ orderLoss(i,unit[j].after);
floorCost[i][j]= base;
reduced[i][j]= legal ? base - connection(i,j): FORBIDDEN;
}
}
if(!costOnly)assignmentBound();
for(int i = 0;i <= m;++i){
choiceCount[i]= 0;
for(int j = 0;j <= m;++j){
if(reduced[i][j]> 1e30)continue;
reduced[i][j]-= floorCost[i][j];
if(j < m)choices[i][choiceCount[i]++]= j;
}
sort(choices[i],choices[i]+ choiceCount[i],[&](int x,int y){
if(costOnly){
i64 a = i64(unit[x].out)* unit[y].pay;
i64 b = i64(unit[y].out)* unit[x].pay;
return a != b ? a < b : x < y;
}
return reduced[i][x]< reduced[i][y];
});
}
double allowance = reduced[m][0];
oldGain = costOnly ? 0 : arcGain[m][0];
u64 remaining = full;
for(int i = 0;i < m;++i){
remaining ^= bit(i);
allowance += orderLoss(i,remaining)+ reduced[i][i + 1];
if(!costOnly)oldGain += arcGain[i][i + 1];
}
allowance +=(cw - costWeight)* max<i64>(0,budget - cur.cost);
return max(0.0,allowance);
}
void dfs(int last,u64 remaining,int position,int accumulated,
i64 dc,double allowance,double rowDebt,double colDebt,
int depth,u64 broken){
if(++visits >= visitLimit ||
((visits & 511)== 0 && elapsed()>= stopTime)){
interrupted = true;
return;
}
if(!remaining){
i64 cost = cur.cost + dc;
if(!costOnly && cost > budget)return;
double delta = allowance - reduced[last][m];
if(!costOnly)delta -=(cw - costWeight)*(budget - cost);
if(delta <= improvement + 1e-8)return;
if(!costOnly){
int g = arcGain[m][path[0]]+ arcGain[last][m];
for(int t = 1;t < m;++t)
g += arcGain[path[t - 1]][path[t]];
int dg = g - oldGain;
delta += scale * log(max(1e-8,double(cur.gain + dg))/
max(1e-8,double(cur.gain)))- gainWeight * dg;
}
if(delta > improvement + 1e-8){
improvement = delta;
memcpy(answer,path,sizeof(int)* m);
changed = true;
if(costOnly && cost <= budget)interrupted = true;
}
return;
}
if((late[position]& remaining)||
allowance <= improvement + max(rowDebt,colDebt)+ 1e-9)return;
double available = allowance - orderLoss(last,remaining);
u64 key = remaining |(u64(costOnly ? 0 : last + 1)<< 50);
unsigned index = unsigned((key * 0x9e3779b97f4a7c15ULL)>>(64 - HASH_BITS));
Memo& cell = memo[index];
double stateValue = costOnly ? available : allowance;
if(cell.tag == tag && cell.key == key &&
cell.value >= stateValue - 1e-9 &&
(costOnly || cell.cost <= dc || cur.cost < budget * 0.95))
return;
cell ={key,stateValue,dc,tag};
u64 rows = remaining | bit(last);
u64 cols = remaining | bit(m);
if(!costOnly && broken &&
allowance <= improvement + repairBound(broken,rows)+ 1e-9)
return;
for(int h = 0;h < choiceCount[last];++h){
int j = choices[last][h];
double nextValue = available - reduced[last][j];
if(!costOnly && nextValue <= improvement + 1e-9)break;
if(!(remaining & bit(j)))continue;
const Unit& u = unit[j];
if(u.required & remaining)continue;
if(position < u.earliest || position > u.latest)continue;
u64 rest = remaining ^ bit(j);
if(late[position + u.length]& rest)continue;
double rd = rowDebt,cd = colDebt;
if(!costOnly && rowMatch[last]!= j){
int partnerCol = rowMatch[last];
int partnerRow = colMatch[j];
if(cols & bit(partnerCol))cd += colSecond[partnerCol];
else rd -= rowSecond[last];
if(rows & bit(partnerRow))rd += rowSecond[partnerRow];
else cd -= colSecond[j];
rd = max(0.0,rd);
cd = max(0.0,cd);
if(nextValue <= improvement + max(rd,cd)+ 1e-9)continue;
}
path[depth]= j;
i64 nextCost = dc + i64(accumulated - u.oldOut)* u.pay;
u64 nextBroken = costOnly ? 0 :
broken ^ bit(last)^ bit(colMatch[j]);
dfs(j,rest,position + u.length,accumulated + u.out,
nextCost,nextValue,rd,cd,depth + 1,nextBroken);
if(interrupted)return;
}
}
bool optimize(double stop,int count,int length,double typical,int limit){
if(elapsed()>= stop || count < 2)return false;
prepareUnits(count,length,typical);
double allowance = prepareBound();
if(elapsed()>= stop)return false;
visits = 0;
visitLimit = limit;
stopTime = stop;
interrupted = changed = false;
improvement = 0;
++tag;
if(allowance > 1e-8)
dfs(m,full,0,0,0,allowance,0,0,0,0);
if(changed){
Route old = cur;
int destination = leftEnd;
for(int t = 0;t < m;++t){
int j = answer[backwards ? m - 1 - t : t];
const Unit& u = unit[j];
memcpy(cur.v + destination,old.v + u.l,sizeof(int)* u.length);
destination += u.length;
}
rebuild();
remember();
if(costOnly ? cur.cost > old.cost
:(cur.cost > budget || cur.value < old.value))
restore(old);
}
return !interrupted;
}
void search(double stop,double typical,int round){
static int widths[2]={20,17};
int iteration = 0;
while(elapsed()+ 0.12 < stop){
int mode = rnd(10)< 4;
int count = min(n,clamp(widths[mode]+ rnd(5)- 2,8,K));
int length = count;
if(mode && n > count)
length += 1 + rnd(min(n - count,count * 2));
int limit = 9000 + rnd(19000);
if(!iteration && round % 3 == 0)limit *= 3;
if(costOnly)limit *= 2;
bool completed = optimize(stop,count,length,typical,limit);
if(costOnly && haveBest)return;
if(completed && visits < limit / 3)
widths[mode]= min(K,widths[mode]+ 2);
else if(!completed)
widths[mode]= max(10,widths[mode]- 2);
++iteration;
if(n <= 10 && completed && count == n)break;
}
}
}// namespace Local
namespace Rescue{
void chains(){
struct Block{int lo,hi,o,p;};
Block b[N];
int list[N],m=0,k=0;
for(int i=1;i<=n;i++)if(pred[i].size()>1||succ[i].size()>1)return;
for(int x=1;x<=n;x++)if(pred[x].empty()){
int start=k;
for(int y=x;y;y=succ[y].empty()?0:succ[y][0]){
list[m]=y;
b[k++]={m,m,output[y],price[y]};++m;
while(k>=start+2){
Block &u=b[k-2],&v=b[k-1];
if(i64(u.o)*v.p<i64(v.o)*u.p)break;
u.hi=v.hi;u.o+=v.o;u.p+=v.p;--k;
}
}
}
sort(b,b+k,[](const Block&a,const Block&b){
i64 d=i64(a.o)*b.p-i64(a.p)*b.o;
return d?d<0:a.lo<b.lo;
});
int t=0;
Route z;
for(int i=0;i<k;i++)for(int j=b[i].lo;j<=b[i].hi;j++){
int x=list[j];++t;if(t<low[x]||t>high[x])return;
z.v[t]=x;
}
if(t==n){cur=z;rebuild();remember();}
}
constexpr int width=20;
constexpr i64 inf=1LL<<60;
bool tile(int l,int r,double cap){
if(l>=r||r-l>=width)return false;
int m=r-l+1,K=1<<m;
int slots[width]{},req[width]{},p[width],o[width],v[width];
for(int j=0;j<m;j++){
int x=v[j]=cur.v[l+j];
p[j]=price[x];o[j]=output[x];
for(int y:pred[x])if(pos[y]>=l)req[j]|=1<<(pos[y]-l);
for(int t=0;t<m;t++)if(l+t>=low[x]&&l+t<=high[x])slots[t]|=1<<j;
}
static vector<i64> dp;
static vector<int> mass;
static vector<unsigned char> back;
dp.assign(K,inf);mass.resize(K);back.resize(K);
dp[0]=0;mass[0]=0;
for(int mask=0;mask<K-1;mask++){
if(!(mask&8191)&&elapsed()>=cap)return false;
if(dp[mask]>=inf)continue;
int opts=slots[popcount(unsigned(mask))]&~mask;
for(;opts;opts&=opts-1){
int j=countr_zero(unsigned(opts)),h=mask|(1<<j);
if(req[j]&~mask)continue;
i64 dc=dp[mask]+i64(mass[mask])*p[j];
if(dc<dp[h]){dp[h]=dc;mass[h]=mass[mask]+o[j];back[h]=j;}
}
}
if(dp[K-1]>=inf)return false;
int old=0;i64 cost=0;
for(int j=0;j<m;j++){cost+=i64(old)*p[j];old+=o[j];}
if(dp[K-1]>=cost)return false;
int mask=K-1;
for(int t=r;t>=l;t--){
int j=back[mask];mask^=1<<j;cur.v[t]=v[j];
}
rebuild();remember();return true;
}
void windows(double cap){
restore(cheapest);
int l=1,r=0;
for(int t=1;t<=n&&!haveBest&&elapsed()<cap;t++){
r=max(r,high[cur.v[t]]);
if(r>t)continue;
if(r-l<width)tile(l,r,cap);
else for(int i=l;i<=t&&!haveBest&&elapsed()<cap;i+=11)
tile(max(l,min(i,t-15)),min(t,i+15),cap);
l=t+1;
}
}
void weave(double cap){
static i64 dp[N][N];static bool take[N][N];
while(!haveBest&&elapsed()<cap){
restore(cheapest);
int a[N]{},b[N]{},ao[N]{},bo[N]{};
int cnt[N]{},need[N]{},color[N]{},x=0,y=0;
bool grouped=rnd(2);
for(int i=1;i<=n;i++){
int v=cur.v[i];
int c=grouped&&!pred[v].empty()&&rnd(6)?color[pred[v][rnd(pred[v].size())]]:rnd(2);
color[v]=c;
if(c){a[++x]=v;ao[x]=ao[x-1]+output[v];cnt[v]=x;}
else{b[++y]=v;bo[y]=bo[y-1]+output[v];cnt[v]=y;}
for(int z:pred[v])if(color[z]!=c)need[v]=max(need[v],cnt[z]);
}
dp[0][0]=0;
for(int i=0;i<=x;i++)for(int j=i?0:1;j<=y;j++){
int u=a[i],v=b[j],t=i+j;
i64 left=inf,right=inf;
if(i&&low[u]<=t&&high[u]>=t&&need[u]<=j)
left=dp[i-1][j]+i64(ao[i-1]+bo[j])*price[u];
if(j&&low[v]<=t&&high[v]>=t&&need[v]<=i)
right=dp[i][j-1]+i64(ao[i]+bo[j-1])*price[v];
take[i][j]=left<right;dp[i][j]=min(left,right);
}
if(dp[x][y]+fixedCost>=cur.cost)continue;
for(int i=n;i>0;i--)cur.v[i]=take[x][y]?a[x--]:b[y--];
rebuild();remember();
}
}
void apply(){
double start=elapsed(),part=deadline-start;
if(part<=0||!haveCheap||haveBest)return;
chains();if(haveBest)return;
windows(start+.18*part);
if(!haveBest)weave(start+.25*part);
}
}// namespace Rescue
void findFeasible(){
costOnly = true;
int round = 0;
while(!haveBest && elapsed()+ 0.5 < deadline){
restore(cheapest);
setRegion(1,n);
double begin = elapsed();
double duration = max(4.0,(deadline - begin)*(round ? 0.21 : 0.09));
double stop = min(deadline,begin + duration);
double length = stop - begin;
polish(begin + length * 0.08,n);
if(haveBest)break;
restore(cheapest);
double typical = calibrate();
anneal(begin + length * 0.70,typical,round % 2 ? 1.25 : 0.48);
if(haveBest)break;
restore(cheapest);
Local::search(stop,typical,round);
++round;
}
}
void search(){
if(n <= 1 || !flexibleCount || elapsed()>= deadline)return;
if(n <= 22){
costOnly = !haveBest;
restore(haveBest ? best : cheapest);
double stop = min(deadline,elapsed()+ 0.12 *(deadline - elapsed()));
Local::optimize(stop,n,n,100.0,1800000);
}
if(!haveBest)Rescue::apply();
if(!haveBest)findFeasible();
if(!haveBest || elapsed()>= deadline)return;
costOnly = false;
restore(best);
prepareCandidates();
setRegion(1,n);
double begin = elapsed();
double remaining = deadline - begin;
double initialEnd=begin+remaining*.093;
temperature=0;
for(int j=0;j<10000&&activeCount;j++)propose();
double typical=calibrate();
anneal(initialEnd,typical,.107);
restore(best);
prepareCandidates();
Lattice::pricing();Lattice::activate();
Lattice::run(begin+remaining*.947,.48,.046,2.9,1.,6,21);
restore(best);
polish(begin+remaining*.955,n);
restore(best);
Local::search(deadline,typical,1);
}
bool valid(const Route& route){
int where[N]{};
i64 total = fixedCost,length = 0;
for(int i = 1;i <= n;++i){
int x = route.v[i];
if(x < 1 || x > n || where[x])return false;
if(i < low[x]|| i > high[x])return false;
where[x]= i;
total += length * price[x];
length += output[x];
}
if(total > budget)return false;
for(int x = 1;x <= n;++x)
for(int y : succ[x])
if(where[x]>= where[y])return false;
return true;
}
int run(){
deadline = max(0.0,double(SEARCH_MS)- 12.0);
readInput();
prepareConstraints();
for(int i = 0;i < 16384;++i)
logarithms[i]= -log((i + 0.5)/ 16384.0);
Melt::init();
bool multiple = construct(0);
if(multiple && flexibleCount && elapsed()< deadline){
prepareCandidates();
int trials = n >= 300 ? 22 : 26;
for(int trial = 1;trial < trials;++trial){
if(elapsed()>= deadline * 0.12)break;
construct(trial);
}
search();
}
const Route& answer = haveBest && valid(best)? best : cheapest;
for(int i = 1;i <= n;++i)
printf("%d%c", answer.v[i], i == n ? '\n' : ' ');
return 0;
}
}// namespace Routing
int main(){
return Routing::run();
}
