#include <bits/stdc++.h>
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
#pragma GCC optimize("Og,no-unroll-loops")
using namespace std;using ll=long long;constexpr int N=508;double LIMIT=4.52;
inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}namespace Input {char buf[1<<16];int x=0,y=0;
inline int next(){if(x>=y){x=0;y=(int)fread(buf,1,sizeof buf,stdin);if(!y)return 0;}return buf[x++];}
ll read(bool f=false){int c=next();while(c<=32&&c)c=next();ll a=0;while(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){int k=1000;a*=k;if(c=='.'){c=next();while(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}return a;}}
uint64_t seed=14536031621304249141ULL;inline uint32_t rng(){seed^=seed<<7;seed^=seed>>9;return (uint32_t)seed;}
inline int pick(int n){return int((uint64_t(rng())*n)>>32);}inline double uni(){return (rng()+.5)*0x1p-32;}
struct Edge{int g,e;};inline Edge operator+(Edge a, Edge b){return {a.g+b.g,a.e+b.e};}
inline Edge operator-(Edge a, Edge b){return {a.g-b.g,a.e-b.e};}struct Node{int l,r,o,p;vector<int> pre,suc;};
int n,m;ll B,Cbase;double invB;Node V[N];int Q; Edge E[N][N];int top[N],nt;bitset<N> anc[N],desc[N];int dl[N];
struct Plan {int a[N]={};ll c=0; int g=0,e=0;void assess(){c=Cbase;g=Q;e=0;ll o=0;for(int i=1;i<=n;++i){
int x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
double value()const{return (g==0&&n>1?-60.:log((double)max(g,1)))-c*invB-.000002*e;}} cur,best,cheap;
double bestVal=-1e60;bool feasible=false;void read(){using Input::read;n=read();ll L=read(); B=read();invB=1./B;
for(int i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].g=read(1);
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(int i=1;i<=m;++i){int u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}int cnt[N];
for(int i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(int)V[i].pre.size()))top[nt++]=i;}for(int i=0;i<n;++i){
int x=top[i];V[x].l=max(V[x].l,1+(int)anc[x].count());
for(int y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
for(int i=n-1;i>=0;--i){int x=top[i];V[x].r=min(V[x].r,n-(int)desc[x].count());
for(int y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}void retain(){
if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){double v=cur.value();if(v>bestVal){feasible=true;best=cur;bestVal=v;}}}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
namespace NativeTape{using I=long long;struct Raw{I c=0,g=0,r=0;bool ok=true;};struct Graph{int n=::n;I B=::B,Q=::Q;vector<int>o,p,lo,hi,G,R;vector<vector<int>>out;Graph():o(n),p(n),lo(n),hi(n),G(n*n),R(n*n),out(n){for(int i=0;i<n;i++){auto&v=V[i+1];o[i]=v.o;p[i]=v.p;lo[i]=v.l-1;hi[i]=v.r-1;for(int h:v.suc)out[i].push_back(h-1);for(int j=0;j<n;j++)G[i*n+j]=E[i+1][j+1].g,R[i*n+j]=E[i+1][j+1].e;}}int at(const vector<int>&v,int i,int j)const{return i<0||j<0?0:v[i*n+j];}Raw literal(const vector<int>&w)const{Raw z;z.c=Cbase;vector<int>pos(n,-1);I O=0;int last=-1;for(int i=0;i<n;i++){int u=w[i];if(u<0||u>=n||pos[u]>=0){z.ok=false;return z;}pos[u]=i;z.ok&=lo[u]<=i&&i<=hi[u];z.c+=O*p[u];O+=o[u];z.g+=at(G,last,u);z.r+=at(R,last,u);last=u;}for(int u=0;u<n;u++)for(int v:out[u])z.ok&=pos[u]<pos[v];return z;}long double score(const Raw&z)const{return!z.ok||z.c>B?0.L:100.L*(Q+100000LL*(n-1)?(long double)(Q+z.g)/(Q+100000.L*(n-1)):1.L)*std::exp(-(long double)z.c/B-z.r/500000.L);}};namespace Tape{using ll=long long;using wide=__int128_t;struct Atom{int p[2],u[2];ll dc,dg,dr;};struct Ledger{const Graph&g;vector<int>A,T,w,bestw;vector<vector<unsigned char>>D;vector<Atom>e;vector<vector<int>>dep;Raw a,z,best,linearBest;vector<int>prefixw;long long comparisons=0,arcs=0,skipped=0;int writes=0,cert=0,chosen=0,passes=0,nonprefix=0,loose=0;wide cashspan=0;int n;Ledger(const Graph&G,const vector<int>&x,const vector<int>&t):g(G),A(x),T(t),w(x),D(g.n,vector<unsigned char>(g.n)),n(g.n){a=z=best=linearBest=g.literal(x);bestw=prefixw=A;for(int i=0;i<n;i++)for(int j:g.out[i])D[i][j]=1;}void record(int i,int j){int u=w[i],v=w[j];ll O=0,P=0;for(int k=i+1;k<j;k++)O+=g.o[w[k]],P+=g.p[w[k]];ll c=ll(g.o[v])*g.p[u]-ll(g.o[u])*g.p[v]+(g.o[v]-g.o[u])*P+(g.p[u]-g.p[v])*O,G=0,R=0;auto get=[&](int k){return 0<=k&&k<n?w[k]:-1;};auto nxt=[&](int k){return k==i?v:k==j?u:get(k);};int last=-3;for(int k:{i-1,i,j-1,j}){if(last==k)continue;last=k;int x=get(k),y=get(k+1),a=nxt(k),b=nxt(k+1);G+=g.at(g.G,a,b)-g.at(g.G,x,y);R+=g.at(g.R,a,b)-g.at(g.R,x,y);}e.push_back({{i,j},{u,v},c,G,R});cashspan+=abs(c);swap(w[i],w[j]);z.c+=c;z.g+=G;z.r+=R;if(z.c<=g.B&&g.score(z)>g.score(linearBest)+1e-15)linearBest=z,prefixw=w;}void birth(int md,int cap=8000){vector<int>pos(n),rank(n);for(int i=0;i<n;i++)pos[w[i]]=i,rank[T[i]]=i;int l=0,r=n-1;while(e.size()<size_t(cap)){while(l<=r&&w[l]==T[l])l++;while(l<=r&&w[r]==T[r])r--;if(l>r)break;int i,j;bool right=md==1||(md==2&&(e.size()&1));if(right){i=pos[T[r]];j=i+1;while(rank[w[j]]>i)j++;}else{j=pos[T[l]];i=j-1;while(rank[w[i]]<j)i--;}record(i,j);pos[w[i]]=i;pos[w[j]]=j;}Raw bill=g.literal(w);assert(bill.ok&&bill.c==z.c&&bill.g==z.g&&bill.r==z.r);}int x0=0,offers=0;wide lastgap=0;wide lin(ll c,ll s,ll r,int x,wide p){return wide(g.B)*(500000LL*s-ll(x)*r)-(wide(500000)*x+p)*c;}};}namespace Desk{using namespace Tape;struct Paper:Ledger{using Ledger::Ledger;double stop=1e20;vector<vector<int>>ops,us,side;vector<int>orderit;vector<vector<int>>before,after;int width=0,cashwidth=0,improves=0,goodPaper=0,polish=0,most=0,exact=0;wide ub;double maxCP=0;set<vector<int>>visited;void setup(){int m=e.size();ops.resize(n);side.resize(n);us.resize(n);before.resize(m);after.resize(m);vector<int>last(n,-1),level(m);for(int i=0;i<n;i++)us[i]={A[i]};for(int j=0;j<m;j++){auto&z=e[j];for(int i=0;i<2;i++){int p=z.p[i];assert(us[p].back()==z.u[i]);ops[p].push_back(j);side[p].push_back(i);us[p].push_back(z.u[1-i]);if(last[p]>=0)before[j].push_back(last[p]),after[last[p]].push_back(j),level[j]=max(level[j],level[last[p]]+1);last[p]=j;}}vector<vector<int>>layers(m+1);for(int j=0;j<m;j++)layers[level[j]].push_back(j);auto cur=a;for(auto&v:layers){if(v.empty())continue;width=max(width,(int)v.size());ll upper=cur.c;for(int j:v)upper+=max(0LL,e[j].dc);if(upper<=g.B)cashwidth=max(cashwidth,(int)v.size());for(int j:v)cur.c+=e[j].dc;}assert(cur.c==z.c);}void adopt(vector<int>sel){if(!visited.insert(sel).second)return;int m=e.size();vector<int>w=A;ll money=a.c;for(int j=0;j<m;j++)if(sel[j]){auto&u=e[j];assert(w[u.p[0]]==u.u[0]&&w[u.p[1]]==u.u[1]);swap(w[u.p[0]],w[u.p[1]]);money+=u.dc;}auto q=g.literal(w);assert(q.ok&&q.c==money);if(q.c<=g.B){goodPaper++;if(g.score(q)>g.score(best)+1e-15)best=q,bestw=w,improves++;}if(q.c>g.B||++polish>16||cpu()>=stop)return;auto score=[&](const Raw&r){return log((long double)max(1LL,g.Q+r.g))-(long double)r.c/g.B-r.r/500000.L;};for(int run=0;run<32&&cpu()<stop;run++){long double high=score(q)+1e-15L;int id=-1;Raw winner=q;for(int j=0;j<m;j++){bool advance=!sel[j],ok=1;auto&deps=advance?before[j]:after[j];for(int k:deps)if(sel[k]!=int(advance))ok=false;if(!ok)continue;auto&u=e[j];int i=u.p[0],h=u.p[1];Raw p=q;p.c+=advance?u.dc:-u.dc;if(p.c>g.B)continue;int last=-3;auto at=[&](int k){return k<0||k>=n?-1:w[k];};auto alt=[&](int k){return k==i?w[h]:k==h?w[i]:at(k);};for(int k:{i-1,i,h-1,h}){if(k==last)continue;last=k;int a=at(k),b=at(k+1),x=alt(k),y=alt(k+1);p.g+=g.at(g.G,x,y)-g.at(g.G,a,b);p.r+=g.at(g.R,x,y)-g.at(g.R,a,b);}auto c=score(p);if(c>high){high=c;id=j;winner=p;}}if(id<0)break;auto&u=e[id];swap(w[u.p[0]],w[u.p[1]]);sel[id]^=1;q=winner;}auto l=g.literal(w);assert(l.ok&&l.c==q.c&&q.g==l.g&&q.r==l.r);if(g.score(q)>g.score(best)+1e-15)best=q,bestw=w,improves++;}void run4(int rounds){int m=e.size();setup();best=linearBest;bestw=prefixw;vector<wide>toll(m),U(m);int X=g.Q+best.g;x0=X;if(!X)return;wide K=wide(500000)*X;auto edge=[&](int u,int v){return wide(2)*g.B*(500000LL*g.at(g.G,u,v)-ll(X)*g.at(g.R,u,v));};wide anch=wide(2)*g.B*(500000*a.g-ll(X)*a.r);ub=(wide(1)<<124);vector<int>prior;for(int step=0;step<rounds&&(step==0||cpu()<stop);step++){vector<vector<int>>prev(n);vector<wide>f,next;for(int i=0;i<n;i++){auto&ws=us[i];int d=ws.size();next.resize(d);prev[i].assign(d,-1);wide extra=0;for(int s=0;s<d;s++){if(s){int j=ops[i][s-1];extra+=-K*e[j].dc+(side[i][s-1]?-toll[j]:toll[j]);}wide v=0;if(i){int p=0;v=f[0]+edge(us[i-1][0],ws[s]);for(int k=1;k<(int)f.size();k++){wide b=f[k]+edge(us[i-1][k],ws[s]);if(b>v)v=b,p=k;}prev[i][s]=p;}next[s]=v+extra;}f.swap(next);}int s=max_element(f.begin(),f.end())-f.begin();wide up=f[s]-anch;ub=min(up,ub);vector<int>cnt(m),imb(m);for(int i=n-1;i>=0;i--){for(int k=0;k<s;k++){int j=ops[i][k];cnt[j]++;imb[j]+=side[i][k]?-1:1;}s=prev[i][s];}int wrong=count_if(imb.begin(),imb.end(),[](int x){return x!=0;});most=max(most,wrong);for(int take:{1,2})for(int add:{0,1}){vector<int>sel(m);for(int j=0;j<m;j++)sel[j]=cnt[j]>=take;if(add){for(int j=m-1;j>=0;j--)if(sel[j])for(int k:before[j])sel[k]=1;}else for(int j=0;j<m;j++)for(int k:before[j])if(!sel[k])sel[j]=0;adopt(sel);}wide lb=2*lin(best.c-a.c,best.g-a.g,best.r-a.r,X,0);assert(lb<=ub);offers++;if(!wrong||lb==ub){exact=1;break;}wide rate=max(wide(1),(up-lb)*3/(2*wrong));if(step>10)rate=rate*3/4;if(step>30)rate/=2;for(int j=0;j<m;j++)toll[j]-=rate*imb[j];}lastgap=ub-2*lin(best.c-a.c,best.g-a.g,best.r-a.r,X,0);cert=!lastgap&&g.Q+best.g==X;}};}namespace Tracked{using namespace Desk;struct Roster:Paper{using Paper::Paper;vector<int>color,activePos,rankst,discord;vector<wide>toll;wide bestUB,initial;int paidbit=0,global=0;int exactDP=0,highmode=0;struct Q{int v,s;};wide scan(int X,int bits,int sweep){int m=e.size(),M=1<<bits;vector<vector<int>>parent(n);vector<wide>f,next;static const wide INF=-(wide(1)<<125);auto cost=[&](int u,int v){return wide(2)*g.B*(500000LL*g.at(g.G,u,v)-ll(X)*g.at(g.R,u,v));};wide K=wide(500000)*X;int nowmask=0;for(int p=0;p<n;p++){auto&u=us[p];vector<int>close,open;for(int q=0;q<(int)ops[p].size();q++){int id=ops[p][q];if(color[id]>=0)(side[p][q]?close:open).push_back(q);}int clear=0,nextM=nowmask;for(int k:close)clear|=1<<color[ops[p][k]];nextM&=~clear;for(int k:open)nextM|=1<<color[ops[p][k]];int d=u.size();next.assign(d*M,INF);parent[p].assign(d*M,-1);wide extra=0;for(int s=0;s<d;s++){if(s){int j=ops[p][s-1];extra+=-K*e[j].dc+(side[p][s-1]?-toll[j]:toll[j]);}int rmask=0,lmask=0;for(int k:close)if(k<s)rmask|=1<<color[ops[p][k]];for(int k:open)if(k<s)lmask|=1<<color[ops[p][k]];for(int mk=nowmask;;mk=(mk-1)&nowmask){if((mk&clear)==rmask){int to=(mk&~clear)|lmask;wide h=INF;int par=-1;if(!p)h=0;else for(int j=0;j<(int)us[p-1].size();j++){int idx=j*M+mk;if(f[idx]==INF)continue;wide b=f[idx]+cost(us[p-1][j],u[s]);if(b>h)h=b,par=idx;}if(h!=INF&&h+extra>next[s*M+to])next[s*M+to]=h+extra,parent[p][s*M+to]=par;}if(!mk)break;}}f.swap(next);nowmask=nextM;}int k=max_element(f.begin(),f.end())-f.begin();wide up=f[k]-wide(2)*g.B*(500000LL*a.g-ll(X)*a.r);vector<int>count(m),err(m);for(int p=n-1;p>=0;p--){int s=k/M;for(int r=0;r<s;r++){int id=ops[p][r];count[id]++;err[id]+=side[p][r]?-1:1;}k=parent[p][k];}int wt=0;for(int j=0;j<m;j++)if(err[j]){assert(color[j]<0);wt++;discord[j]++;}for(int h:{1,2})for(int grow:{0,1}){vector<int>sel(m);for(int j=0;j<m;j++)sel[j]=count[j]>=h;if(grow){for(int j=m-1;j>=0;j--)if(sel[j])for(int i:before[j])sel[i]=1;}else for(int j=0;j<m;j++)for(int i:before[j])if(!sel[i])sel[j]=0;adopt(sel);}wide lo=2*lin(best.c-a.c,best.g-a.g,best.r-a.r,X,0);assert(lo<=up);bestUB=min(bestUB,up);exactDP+=!wt;wide rate=wt?max(wide(1),(up-lo)*3/(2*wt)):0;for(int j=0;j<m;j++)toll[j]-=rate*err[j];offers++;return up;}void choose(int b){int m=e.size();vector<int>ids(m);iota(ids.begin(),ids.end(),0);stable_sort(ids.begin(),ids.end(),[&](int i,int j){return discord[i]!=discord[j]?discord[i]>discord[j]:e[i].p[1]-e[i].p[0]<e[j].p[1]-e[j].p[0];});vector<vector<int>>used(b,vector<int>(n));paidbit=0;for(int i:ids){int l=e[i].p[0],r=e[i].p[1];for(int k=0;k<b;k++){if(any_of(used[k].begin()+l,used[k].begin()+r+1,[](int x){return x>0;}))continue;fill(used[k].begin()+l,used[k].begin()+r+1,1);color[i]=k;paidbit++;break;}}}void solve2(int b,int stages){int m=e.size();setup();best=linearBest;bestw=prefixw;int X=x0=g.Q+best.g;if(!X)return;color.assign(m,-1);toll.resize(m);discord.resize(m);bestUB=(wide(1)<<125);for(int j=0;j<stages&&(j==0||cpu()<stop-.003);j++)scan(X,0,j);initial=bestUB;choose(b);for(int j=0;j<stages&&(j==0||cpu()<stop);j++){scan(X,b,j);if(bestUB==2*lin(best.c-a.c,best.g-a.g,best.r-a.r,X,0))break;}lastgap=bestUB-2*lin(best.c-a.c,best.g-a.g,best.r-a.r,X,0);cert=!lastgap&&X==g.Q+best.g;}};}static Graph*gg;static int visits,hot,write,calls;static double nextT=.47;static Plan lastA;static bool have;static void apply(const vector<int>&z){Plan q{};for(int j=0;j<n;j++)q.a[j+1]=z[j]+1;q.assess();if(q.c<=B&&q.value()>bestVal+1e-12){best=q;bestVal=q.value();feasible=true;write++;}}static void remember(const Plan&src,double end){double now=cpu();if(!feasible||now<nextT||now+.16>=end||visits>=6)return;nextT=now+.48;visits++;if(!have){lastA=best;have=true;return;}if(!gg)gg=new Graph;vector<int>a(n),b(n);for(int i=0;i<n;i++)a[i]=best.a[i+1]-1,b[i]=lastA.a[i+1]-1;if(a==b&&src.c<=B){for(int i=0;i<n;i++)b[i]=src.a[i+1]-1;}lastA=best;if(a==b||!gg->literal(b).ok)return;Tracked::Roster d(*gg,a,b);d.stop=std::min(end-.045,now+.025);d.birth(visits%3,900);d.solve2(2,16);calls++;int prev=write;apply(d.bestw);}static void opening(){}}
#pragma GCC pop_options
namespace Density {struct Arc{int u,rev;ll flow;};struct Cut{vector<Arc> adj[N+2];int lev[N+2],pos[N+2],q[N+2];
static constexpr int S=0,T=N;void add(int x,int y,ll cap){
adj[x].push_back({y,int(adj[y].size()),cap});adj[y].push_back({x,int(adj[x].size())-1,0});}bool bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;int h=0,t=1;while(h<t){int x=q[h++];
for(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}return lev[T];}ll push(int x,ll cap){
if(x==T)return cap;for(int& k=pos[x];k<(int)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;return z;}}}lev[x]=0;return 0;}void run(){
while(bfs()){memset(pos,0,sizeof pos);while(push(S,1LL<<60)>0){}}}};Cut net;int mark[N],version;double pr[N];
void split(const vector<int>& s){ll O=0,P=0;++version;
for(int x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();for(int x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);for(int y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();vector<int> a,b;for(int x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);return;}}double f=5.*P/(O+5.*P);for(int x:s)pr[x]=f;}
void compute(){vector<int> all(n);iota(all.begin(),all.end(),1);split(all);}}bool tile(int l,int r,double end){
int k=r-l+1;if(k<2||k>20)return false;int id[N]={},pr[21]={},ok[21]={};int a[21];
for(int i=0;i<k;++i){int x=cur.a[l+i];a[i]=x;id[x]=1<<i;}for(int i=0;i<k;++i){
int x=a[i];for(int y:V[x].pre)pr[i]|=id[y];for(int j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
const int L=1<<k;constexpr ll inf=1LL<<61;static ll f[1<<20];static int poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(int s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)return false;
int v=ok[__builtin_popcount(s)]&~s;while(v){int j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)continue;
int t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)return false;int z=L-1;for(int i=r;i>=l;--i){int j=from[z];z^=1<<j;cur.a[i]=a[j];}return true;}
void tiled(double end){int rmax=0,l=1;for(int i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[cur.a[i]].r);
if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}namespace Block {using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;int next[N],prev[N],high=0,cursor=0,rank=0;void open(){next[0]=1;for(int t=1;t<=n;++t){
next[t]=t+1;prev[t]=t-1;int q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}void put(int x){
int q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;return;}
q=__builtin_ctzll(mask);bits=free[q];}int j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}
int start(int d){if(d<=0)return 1;while(rank<d)++rank,cursor=next[cursor];while(rank>d)--rank,cursor=prev[cursor];
return cursor+1;}};Bits support(const int* jobs,int k){if(k<1||k>n)return {};int l=1,r=n+1-k;Bits pin,pre,post;
for(int i=0;i<k;++i){int x=jobs[i];if(pin[x]||pre[x])return {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)return {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())return {};int head[N]{},link[N]{};
for(int i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);int d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)return {};Lot p;p.open();int m=0,delta[N]{};for(int b=1;b<=n;++b){
for(int j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}int h=b-k+1;if(!m||p.high<h)continue;
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(int t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}return ans;}}namespace Frame {constexpr int K=20;
using U=unsigned;int left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;int width;bool tighten(double end){for(int i=1;i<=n;++i){if(!(i&31)&&cpu()>end)return false;
auto support=Block::support(&i,1);if(support.none())return false;int a=1,b=n;while(!support[a])++a;
while(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(int i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}return true;}ll tab[K][2][1024];
inline ll at(int s,int c,int j){return regret[order[s][c]][order[s][j]];}bool solve(double end){width=0;
int id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);for(int t=1;t<=n;++t){
for(int x=1;x<=n;++x)if(V[x].l==t){int h=__builtin_ctz(~U(used));if(h==K){width=K+1;return false;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(int j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)return false;ll lower=Cbase;for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
int u=V[i].o*V[j].p,v=V[j].o*V[i].p;int best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)return false;
const int size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;int frequency[K+1]={},total=0,done=0;
vector<int> key(size);for(int j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;for(int t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)return false;
constexpr ll inf=1LL<<61;vector<unsigned char> history(total);
vector<ll> cost[]={vector<ll>(size,inf),vector<ll>(size,inf)};vector<int> live[2];
cost[0][0]=lower;live[0].push_back(0);for(int t=1;t<=n;++t){if(cpu()>end)return false;
int a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];for(int h=0;h<width;++h)if(slot[t]>>h&1){int x=order[t][h],q=0;
for(int y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(int j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(int j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(int j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}for(int s:live[a]){
if(!(++states&8191)&&cpu()>end)return false;ll value=cost[a][s];cost[a][s]=inf;
int choices=slot[t]&~s,must=choices&drop[t];if(must){if(must&(must-1))continue;choices=must;}while(choices){
int h=__builtin_ctz(choices);choices&=choices-1;if(pred[t][h]&~s)continue;int next=(s|(1<<h))&~drop[t];++arcs;
ll v=value+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;continue;}if(v>=cost[b][next])continue;
if(cost[b][next]==inf)live[b].push_back(next);cost[b][next]=v;history[base[t]+key[next]]=h;}}
if(live[b].empty())return false;}Plan q=cur;int s=0;for(int i=n;i;--i){int h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)return false;int rank[N]={};
for(int i=1;i<=n;++i){int x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)return false;
for(int y:V[x].pre)if(!rank[y])return false;rank[x]=i;}cur=q;retain();return true;}void rescue(double end){
if(!tighten(end))return;cur=cheap;tiled(end);if(!feasible)solve(end);}}double priority[N];
void construct(double noise,bool iso=false){int cnt[N],rem[N]={};double pri[N];ll O[N],P[N];for(int i=n-1;i>=0;--i){
int x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](int i,int j){return O[i]*P[j]<O[j]*P[i];});
for(int y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(int t=1;t<=n;++t){int limit=t,q=0;while(limit<n&&(q+=rem[limit])<limit-t+1)++limit;double key=-1.e80;int x=0;
for(int j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
int ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];int sl[N],sr[N];Edge lost[N];int tmp[N];inline int le(int x){
int v=leftEnd[x];if(v)return v;v=V[x].l;for(int y:V[x].pre)v=max(v,ix[y]+1);return leftEnd[x]=v;}inline int ri(int x){
int v=rightEnd[x];if(v)return v;v=V[x].r;for(int y:V[x].suc)v=min(v,ix[y]-1);return rightEnd[x]=v;}
inline void rebuild(int l,int r,bool reset=false){int* a=cur.a;for(int i=l;i<=r;++i){
int x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){for(int u:h.pre)rightEnd[u]=0;for(int u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}void reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}
inline bool shift(int b,int c,int d){if(!d)return true;int* z=d>0?sr:sl;int h=abs(d);
for(int j=b+1;j<=c;++j)if(z[j]<h)return false;return true;}inline bool fwd(int a,int b,int d){
if(b==a+1)return ri(cur.a[b])>=d;for(int i=b;i>a;--i){if(sr[i]<d-b)return false;
for(int j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)return false;}return true;}inline bool rev(int a,int c,int d){
if(c+1==d)return le(cur.a[d])<=a+1;for(int i=c+1;i<=d;++i){if(sl[i]<c-a)return false;
for(int j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)return false;}return true;}struct Move {int a,b,c,d;ll dc;Edge dx;
inline bool ok() const {if(b==c){if(b-a<=d-c)return fwd(a,b,d)&&shift(c,d,a-b);return rev(a,c,d)&&shift(a,b,d-c);}
return fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}inline void eval(){int* p=cur.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}inline void apply(){int* p=cur.a;int x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
for(int i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){
int u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;for(int k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};double edgeScale=1;int topK[N],nbr[N][N];void lists(double price){double s=0,s2=0;int count=0;
for(int i=1;i<=n;++i){auto h=[&](int j){return E[i][j].g-price*.000002*E[i][j].e;};int t=0;
for(int j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) continue;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++count;}
sort(nbr[i],nbr[i]+t,[&](int x,int y){return h(x)>h(y);});topK[i]=t;}
if(count)edgeScale=max(50.,sqrt(max(0.,s2/count-(s/count)*(s/count))));}inline int drawSpan(int h){int t=rng()&7;
if(t<2)return h;if(t<5)return min(h,12);if(t==5)return min(h,4);return 1+pick(h);}
inline int length(){return 1+__builtin_ctz((rng()&0x3fff)|0x4000);}inline bool suggest(Move& u,int kind){
int i=1+pick(n),x=cur.a[i];if(kind<4){bool dir=rng()&1;int h=dir?ri(x)-i:i-le(x);if(h<1)return false;
int j=1+pick(drawSpan(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)return false;int j=i+1+pick(drawSpan(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
int l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)return false;u.b=u.a+l;u.c=u.d-r;}}else{
int k=topK[x];if(!k)return false;int v=nbr[x][pick(min(k,8+pick(48)))];int j=ix[v];if(i+1==j)return false;
int t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}return true;}ll tries=0,legal=0,applied=0;
double logt[65536];void anneal(double start,double stop,bool cost){if(!(stop>start))return;
double initial=cost?2.5e8:edgeScale*.65;double terminal=cost?4e4:edgeScale*.038;for(int batch=0;;++batch){
double f=(cpu()-start)/(stop-start);if(!(f<1.))break;double T=initial*pow(terminal/initial,f);for(int k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())continue;++legal;v.eval();if(!cost&&cur.c+v.dc>B)continue;
double diff=cost?-double(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])continue;v.apply();++applied;retain();if(cost&&feasible)return;}}}
alignas(64) int W[N][N],oldW[N];double price;namespace Mast {int lo[N],hi[N],k0[N],delta[N][N];ll y0[N][N];void load(){
for(int x=1;x<=n;x++){int a=0,b=0;ll z=0;for(int i=1;i<=n;i++)if(i!=x){int c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}else if(!desc[x][i]&&V[x].r>V[i].l){delta[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(delta[x],delta[x]+b);y0[x][a]=z;
for(int t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+delta[x][t];}}ll cone(int x,int y){
int a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)return 1LL<<55;while(a<b){int t=(a+b)/2;
if(delta[x][t-k0[x]]+delta[y][t+1-k0[y]]<0)a=t+1;else b=t;}
int d=desc[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);return max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
int wk[N][N];void initW(){price=max(cur.g,1);int u[N]={},v[N]={};static bool good[N][N];
for(int x=1;x<=n;++x)for(int t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Mast::load();
for(int x=1;x<=n;x++)for(int j=0;j<topK[x];j++){int y=nbr[x][j];
wk[x][y]=lround(min(edgeScale*.47,Mast::cone(x,y)*(price*invB*.22)));W[x][y]-=wk[x][y];}for(int it=0;it<3;++it){
for(int x=1;x<=n;++x){int a[N],t=0;for(int y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){int h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>());u[x]=a[h];}}for(int y=1;y<=n;++y){int a[N],t=0;
for(int x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){int h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];inline double jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
return noise[j];}long long chains,steps,imps,scanned;int spanCap[11][N],maxspan=760,swapprob=97,full=1;

void initSpan(){for(int h=0;h<=10;++h)for(int x=1;x<=n;++x) spanCap[h][x]=h==10?n:min(n,2+int(maxspan*(.22+h*.17)/x));}
int arcMode=1,arcGate=645,arcHistory=0,arcExact=5;double arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm {int floor[N],next[N],mid[N],ok[N];} armF,armR;namespace Pend {int mode=7,span=99,capacity=3;
double weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{
int count=0,x[3],y[3];int pos(int j=0)const{return j>=count?-1:ix[x[j]];}
int debt(int j=0)const{return j>=count?0:max(0,-W[x[j]][y[j]]);}double rebate()const{
auto v=[&](int i){return clamp(debt(i)-minimum*edgeScale,0.,ceiling*edgeScale);};return weight*v(0);}
bool apply(const Move& q,int& p){int* a=cur.a;int r[7],m=0,prev=-1;auto key=[&](int j){return oldW[a[j]];};
for(int i=0;i<count;++i){int z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else ++cut;}
bool changed=prev>=0&&key(prev)+margin*edgeScale<min(0,key(p));if(changed){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;count=0;for(int i=0;i<m;++i){
int z=r[i],v=key(z);if(z==p||v>= -minimum*edgeScale)continue;int j=count;if(j==capacity&&oldW[x[j-1]]<=v)continue;
if(j==capacity)--j;else ++count;while(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}return changed;}};}namespace Ledger {constexpr int S=1<<23;int now,quota[2]={51,51},balance[2];
double toll[2]={.30,.08};inline int code(int x){return (S/2-x)>>23;}inline int age(int i){return i!=now;}
inline int lift(int& a,int& b,int& c,int& d,int m){int r=code(m),slot=age(r);if(!balance[slot])return -1;
if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;return slot;}struct Entry{int *where,before;};
struct Book{Entry a[512];int used=0;void mark(int& x,int d){a[used++]={&x,x};x+=d;}void undo(int b=0){
while(used>b){auto [p,v]=a[--used];*p=v;}}void post(int& x){if(x< -S/2){int r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}
#pragma GCC push_options
#pragma GCC optimize("O2,no-unroll-loops")
struct Repair {int f[3],g[3],owed;double extra=0.,discount=0.,low,cap;bool active;
void prepare(const Pend::Hold& wait,bool two,int k=0){
owed=wait.count;for(int i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*edgeScale;cap=Pend::ceiling*edgeScale;
extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
inline double add(int a,int b,int c,int d,int x,int y,int z,int t=0){int prev[2]={},s=0;for(int i=0;i<owed&&s<2;++i){
int h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}int j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
int one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);int p=max({two,min(prev[0],one),prev[1]});
return beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}int pivot; double beta,temp,coeff;
double highest,second;Move move,backup;int next,alternate;inline void offer(double h,int a,int b,int c,int d,int nx){
if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<bool reverse>inline void tryIt(int a,int b,int d){++scanned;int* p=cur.a;
int x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];int weak=min(x,min(y,z)),paid=-1;if(weak< -Ledger::S/2){
int zero=0;paid=Ledger::lift(x,y,z,zero,weak);weak=min(x,min(y,z));if(paid<0||weak< -Ledger::S/2)return;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(cur.c+dc>B)return;
double h=x+y+z-oldW[p[a]]-oldW[p[b]]-oldW[p[d]]-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<bool reverse>inline void doSwap(int i,int j){
++scanned;int* p=cur.a;int x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];int z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
int weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -Ledger::S/2){paid=Ledger::lift(x,y,z,t,weak);
weak=min(min(x,y),min(z,t));if(paid<0||weak< -Ledger::S/2)return;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)return;
double h=x+y+z+t-oldW[p[i-1]]-oldW[p[i]]-oldW[p[j-1]]-oldW[p[j]]-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<int side>inline int flank(Arm& f,const int *limit,int tau){
const int x=side>0?pivot:n-pivot,last=n-x;int *p=cur.a;int room[N],block[N],stack[N],in[N];int troom=n,flat=n,mid=n;
for(int t=1;t<=last;++t){int i=x+t,j=side>0?i:n+1-i;int a=side>0?i:n-i,b=pivot;
int tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];int head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;int left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);int z=left;for(int y:(side>0?V[p[j]].pre:V[p[j]].suc)){
int s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}int top=0,take=last+1,next=last+1,count=0;int follow[N];for(int t=last;t>=1;--t){
f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;for(int t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;while(top&&block[stack[top-1]]>=t)--top;
int end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);count+=end-t;if(f.ok[t]){
if(side>0)for(int u=t+1;u<=end;++u)tryIt<false>(pivot,pivot+t,pivot+u);
else for(int u=t+1;u<=end;++u)tryIt<true>(pivot-u,pivot-t,pivot);}else{
if(side>0)for(int u=follow[t];u<=end;u=follow[u])tryIt<false>(pivot,pivot+t,pivot+u);
else for(int u=follow[t];u<=end;u=follow[u])tryIt<true>(pivot-u,pivot-t,pivot);}}return count;}
inline void filtered(const int* limit){int tau=int(-edgeScale*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=scanned;int count=flank<1>(armF,limit,tau); count+=flank<-1>(armR,limit,tau);int cap=n-pivot;
for(int t=1;t<=pivot;++t){cap=min(cap,armR.mid[t]);while(cap&&armF.floor[cap]<t)--cap;if(!cap)break;
int end=min(limit[t],cap);count+=end;if(armR.ok[t]){for(int u=1;u<=end;++u)tryIt<false>(pivot-t,pivot,pivot+u);}
else for(int u=armF.next[0];u<=end;u=armF.next[u])tryIt<false>(pivot-t,pivot,pivot+u);}
arcHistory=(arcHistory*15+count)/16;arcPairs+=scanned-before;arcWould+=count;}void scan(){second=highest=-1e100;
const int* limit=spanCap[pick(1000)<full?10:pick(10)];const int x=pivot;int* p=cur.a;if(pick(100)<swapprob){
for(int i=max(1,x);i<=min(x+1,n);++i){int l=le(p[i]),r=ri(p[i]);for(int j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)continue;doSwap<true>(j,i);}if(j>i+1){if(le(p[j])>i)continue;doSwap<false>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);return;}ll from=scanned;int cap=n;
for(int b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)break;int end=min(b+min(cap,limit[b-x]),n);
if(le(p[b+1])>x+1)continue;tryIt<false>(x,b,b+1);for(int d=b+2;d<=end;++d){if(sl[d]<b-x)break;bool bad=false;
for(int j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;break;}if(bad)break;tryIt<false>(x,b,d);}}cap=n;
for(int b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)break;int beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)continue;
tryIt<true>(b-1,b,x);for(int a=b-2;a>=beg;--a){if(sr[a+1]<x-b)break;bool bad=false;
for(int j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;break;}if(bad)break;tryIt<true>(a,b,x);}}cap=n;
for(int a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);for(int j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)break;
int end=min(n,x+min(cap,limit[x-a]));for(int d=x+1;d<=end;++d){if(sl[d]<x-a)break;tryIt<false>(a,x,d);}}
arcHistory=(15*arcHistory+int(scanned-from))/16;}};
#pragma GCC pop_options
int widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;int rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<int D>bool cross(Repair& f,const Move* rescue=nullptr){const int x=D>0?f.pivot:n-f.pivot;int *p=cur.a;
auto slot=[](int i){return D>0?i:n+1-i;};auto node=[&](int i){return p[slot(i)];};
auto price=[&](int i,int j){return D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
auto rm=[](int i){return D>0?sr[i]:sl[n+1-i];};auto lm=[](int i){return D>0?sl[i]:sr[n+1-i];};
struct Chord {int a,c,v,w;double key;};Chord list[10];int count=0;auto top=[&](int a,int c){if(!rm(a+1))return;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)return;int v=price(a,c),w=price(c,a);if(rescue){int weak=min(v,w);
if(weak>= -Ledger::S/2||Ledger::code(weak)!=Ledger::now||!Ledger::balance[0])return;
weak==v?v+=Ledger::now*Ledger::S:w+=Ledger::now*Ledger::S;if(min(v,w)< -Ledger::S/2)return;
list[count++]={a,c,v,w,0.};return;}if(min(v,w)< -Ledger::S/2)return;
double key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(count==topChord&&key<=list[count-1].key)return;int idx=count<topChord?count++:count-1;
while(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
int h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};for(int j=0;j<3;++j)for(int k=j+1;k<3;++k){
int a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
for(int c=x+2;c<n;++c)top(x,c);for(int a=0;a<x-1;++a)top(a,x);}int ml[N],mr[N];bool won=false;for(int u=0;u<count;++u){
++chordReps;auto [a,c,v,w,ignore]=list[u];int len=c-a,umax=a,hi=c;for(int d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)break;bool bad=false;if(d>c+1)for(int y:(D>0?V[node(d)].pre:V[node(d)].suc)){
int t=slot(ix[y]);if(t>a&&t<=c){bad=true;break;}}if(bad)break;hi=d;}if(hi==c)continue;ml[c]=mr[c]=n;
for(int i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}int lim=n;
int ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];int px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(int b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)break;
for(int y:(D>0?V[node(b)].suc:V[node(b)].pre)){int t=slot(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)continue;
int end=min({hi,b+lim,b+len+mr[b]});for(int d=max(c+1,b+len-ml[b]);d<=end;++d){if(b==a+1&&d==c+1)continue;
++chordPairs;rpairs+=rescue!=nullptr;int oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];int py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(cur.c+dc>B)continue;int m=price(b,d),t=price(d,b);
int weak=min(min(v,w),min(m,t));if(weak< -Ledger::S/2)continue;
double z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=Ledger::toll[0]*edgeScale;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
int where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;return won;}
namespace Learn {double out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{int x,y,w;double value;};
Note notes[128];int count=0,every=2100,last=0;int prior[N][N],blend=1;double rho=.039,seen=.1,debt=.25,ridge=.03;
void init(){for(int i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}void sample(int k,double value){
int x=cur.a[k],y=cur.a[k+1];notes[count++]={x,y,prior[x][y],value};}void finish(bool truncated){
double future=notes[count-1].value;for(int i=count-1;i>=0;--i){auto [x,y,w,value]=notes[i];if(i+1<count||!truncated){
double gap=(future-value)*price;double estimate=(-w+out[x]+in[y]);if(estimate>seen*edgeScale){
double e=clamp(gap-estimate,-edgeScale,edgeScale);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*edgeScale,debt*edgeScale);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*edgeScale,debt*edgeScale);}}future=max(future,value);}count=0;}
void sync(){if(steps-last<every)return;++refreshed;last=steps;
int x[N],y[N];for(int i=0;i<=n;++i)x[i]=int(out[i]),y[i]=int(in[i]);
for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
int* p=cur.a;for(int i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}namespace Site{
double value[N],avg;double bonus(int t){return clamp(.83*value[t],-.65*edgeScale,.65*edgeScale);}
void note(int t,double next){double y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);
double a=clamp(y,-2.*edgeScale,2.*edgeScale);avg+=.0017*(a-avg);value[t]+=.116*(a-avg-value[t]);}}namespace Recourse{
int mode=1,maxBack=5;double margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;int otherPivot,base,count;double paid,alt;bool valid;
void reverse(Ledger::Book& book){book.undo(base);int a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(int i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
--Learn::count;}};}int ctrl=7;double heat=.275,gumb=.067,wide=.94;double goal=.47,tmax=.59,targetEnd=.024,cut=.32;
double coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;int dmin=9,dband=43,cperiod=40,tourMax=3;namespace QuickSep {
using I=__int128_t;struct Z{int l,r,g,e;ll c;};
struct Stats{long long probes,atomic,tangent,states,valid,capped;};static Stats cnt;
static struct Cache{bool on;Plan a;int pos[N],o[N],p[N],g[N],e[N];ll c[N];}st;
bool eq(const Plan&a,const Plan&b){return memcmp(a.a+1,b.a+1,n*sizeof(int))==0;}
bool geometry(const Plan&a){int seen[N]{};for(int i=1;i<=n;++i){int x=a.a[i];if(x<1||x>n||seen[x]||i<V[x].l||i>V[x].r)return false;for(int v:V[x].pre)if(!seen[v])return false;seen[x]=1;}return true;}
bool load(const Plan&r){if(st.on&&r.c==st.a.c&&r.g==st.a.g&&r.e==st.a.e&&eq(r,st.a))return true;if(r.c>B||!geometry(r))return false;st.on=true;st.a=r;
 for(int j=1;j<=n;++j){int x=r.a[j];st.pos[x]=j;st.c[j]=st.c[j-1]+ll(st.o[j-1])*V[x].p;st.o[j]=st.o[j-1]+V[x].o;st.p[j]=st.p[j-1]+V[x].p;auto z=E[r.a[j-1]][x];st.g[j]=st.g[j-1]+z.g;st.e[j]=st.e[j-1]+z.e;}return true;}
I t(const Z&q,int mass){return I(500000)*B*q.g-I(mass)*(I(500000)*q.c+I(B)*q.e);}
bool offer(const Plan&r,const Plan&b,Plan&out,double threshold,double stop){++cnt.probes;if(!load(r)||cpu()>=stop)return false;int hi=0,last=0,k=0;Z v[N];unsigned char seen[N]{};
 for(int i=1;i<=n+1;++i){if(i<=n){int y=b.a[i];if(y<1||y>n||seen[y])return false;seen[y]=1;hi=max(hi,st.pos[y]);if(hi!=i||r.a[i]!=y)continue;}if(i-last>1)v[k++]={last+1,i-1,0,0,0};last=i;}
 if(k<2){++cnt.atomic;return false;}bool pos=false;for(int j=0;j<k;++j){auto&q=v[j];int l=q.l,R=q.r,oo=0;
  q.c=-(st.c[R]-st.c[l-1]-ll(st.o[l-1])*(st.p[R]-st.p[l-1]));q.g=st.g[l-1]-st.g[R];q.e=st.e[l-1]-st.e[R];
  for(int i=l;i<=R;++i){int x=b.a[i];q.c+=ll(oo)*V[x].p;oo+=V[x].o;auto e=E[b.a[i-1]][x];q.g+=e.g;q.e+=e.e;}auto e=E[b.a[R]][b.a[R+1]]-E[r.a[R]][r.a[R+1]];q.g+=e.g;q.e+=e.e;pos|=t(q,r.g)>0;}
 if(!pos){++cnt.tangent;return false;}int cap=min(12,k);cnt.capped+=cap<k;double mx=max(threshold,r.value());if(b.c<=B)mx=max(mx,b.value());bool got=false;for(int home=0;home<(k>cap?2:1);++home){int ix[N];iota(ix,ix+k,0);if(cap<k){auto rate=[&](int a){auto w=t(v[a],home?b.g:r.g);return home?-w:w;};sort(ix,ix+k,[&](int a,int b){I x=rate(a),y=rate(b);return x!=y?x>y:a<b;});}
  const Plan&a=home?b:r;const Plan&c=home?r:b;ll fee=a.c;int g=a.g,e=a.e;unsigned mask=0,bestmask=0;int eg=0,ee=0;ll ec=0;
  for(unsigned j=1;j<(1u<<cap);++j){if(!(j&511)&&cpu()>=stop)break;int d=__builtin_ctz(j);mask^=1u<<d;int sign=((mask>>d&1)^home)?1:-1;const auto&w=v[ix[d]];fee+=sign*w.c;g+=sign*w.g;e+=sign*w.e;++cnt.states;
   if(fee>B||g<=0)continue;++cnt.valid;double val=log(double(g))-fee*invB-.000002*e;if(val>mx+1.e-13){mx=val;bestmask=mask;ec=fee;eg=g;ee=e;}}
  if(bestmask){Plan q=a;for(int j=0;j<cap;++j)if(bestmask>>j&1){auto&w=v[ix[j]];copy(c.a+w.l,c.a+w.r+1,q.a+w.l);}q.assess();if(q.c==ec&&q.g==eg&&q.e==ee&&q.c<=B&&geometry(q)){out=q;got=true;}}if(cpu()>=stop)break;}
 return got;}
}

namespace QuickVault {
struct Bank{Plan v;double value=-1.e100,spent=0;int pokes=0,paid=0,quotes=0,writes=0,deep=0,depth=0,chain=0,second=0;};static Bank a;
bool due(long long h,double ph,double target){return !(h&7)&&ph<.985&&a.pokes<int(55+1024*ph)&&a.spent<.075*(.12+.88*ph)&&cpu()+.0025<target;}
void save(const Plan&w,int dep,long long h){if(w.value()<=a.value+1.e-13||w.g<=0)return;Plan q=w;q.assess();if(q.c!=w.c||q.g!=w.g||q.e!=w.e||q.c>B||!QuickSep::geometry(q))return;a.v=q;a.value=q.value();a.depth=dep;a.chain=h;++a.writes;}
void collect(const Plan&r,const Plan&t,const Plan&m,double end){++a.pokes;int h=chains;bool alt=(h/32+(h&31)/8+(h&7))&1;const Plan*b=alt?&t:&m;if(QuickSep::eq(r,*b))b=alt?&m:&t;if(QuickSep::eq(r,*b))return;
 double st=cpu(),stop=min(end-.0015,st+min(.0025,.075-a.spent));if(st+.00006>=stop)return;++a.paid;Plan p;
 bool hit=QuickSep::offer(r,*b,p,a.value,stop);if(hit)++a.quotes;
 if(a.writes&&cpu()+.00005<stop&&!QuickSep::eq(a.v,r)&&!QuickSep::eq(a.v,*b)){int level=a.depth;Plan z;++a.second;if(QuickSep::offer(a.v,*b,z,max(r.value(),a.value),stop)){++a.quotes;++a.deep;save(z,level+1,h);}}
 if(hit)save(p,1,h);a.spent+=cpu()-st;}
const Plan&choose(const Plan&r){return a.writes&&(r.c>B||a.value>r.value()+1e-13)?a.v:r;}
}
void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();
for(int i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
double start=cpu(),blockT=heat*edgeScale;for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
int accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;double now=start;while(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)return;
double progress=(now-start)/(end-start);Repair r{};r.pivot=pick(n+1);int tour=(ctrl&2)?pick(tourMax):3;
for(int j=0;j<tour;++j){int d=pick(n+1);auto w=[](int k){return W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.pivot))r.pivot=d;
}++chains;int lo=n,hi=0;int depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
Ledger::Book book;copy_n(Ledger::quota,2,Ledger::balance);auto forbid=[&](int e){
int x=cur.a[e],y=cur.a[e+1];int* p=&W[x][y];book.mark(*p,-Ledger::S*(1+Ledger::now));};
double T=(ctrl&1)?blockT:edgeScale*(heat*(1.-progress)+.006*progress);Plan keep,origin=cur;
double orig=cur.value(),record=bestVal;double kbest=-1e100;int changed=0;Recourse::Pending reroute{};
Pend::Hold wait{},saved{};bool switched=false,armed=false,had=false,waiting=false,contains=false;
bool visited=false,pickedBackup=false;for(int k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=edgeScale*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;Ledger::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&Ledger::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.pivot,r.highest);
if(reroute.valid){using namespace Recourse;++offered;double continuation=reroute.paid+max(0.,r.highest);
bool back=continuation+margin*edgeScale<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;r.second=-1.e100;++reroute.count;}
reroute.valid=false;}if(r.highest< -1e10)break;double before=cur.value();int oldSize=book.used;Ledger::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
auto update=[&](int i){int& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);double val=cur.value();Learn::sample(r.pivot,val);
if(val>kbest){keep=cur;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&reroute.count<Recourse::maxBack&&r.highest-r.second<Recourse::spread*edgeScale&&k+1<depth){
double paid=(val-before)*price;if(paid<r.second-Recourse::trigger*edgeScale){
reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;reroute.otherPivot=r.alternate;
reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}
if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}if(ctrl&4){
double residual=(val-orig)*price-min(0,W[cur.a[r.pivot]][cur.a[r.pivot+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;}}
bool wv=changed&&QuickVault::due(chains,progress,end);static Plan wvTerminal;if(wv)wvTerminal=cur;book.undo();if(Learn::count)Learn::finish(Learn::count>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;
cur=origin;}if((ctrl&1)&&attempt>=cperiod){double target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-double(accepted)/attempt)),.004*edgeScale,tmax*edgeScale);accepted=attempt=0;}
if((ctrl&8)&&cur.value()<bestVal-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
else rebuild(lo+1,hi);for(int i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}Learn::sync();if((chains&63)==0)NativeTape::remember(origin,end);if(wv)QuickVault::collect(best,wvTerminal,keep,end);}}namespace Trim {int dropped=0;bool extra(int x,int y){
return V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){for(int x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](int y){return extra(x,y);});erase_if(V[x].pre,[&](int y){return extra(y,x);});}}}
namespace SP {
struct Block{int O,P;vector<int> v;};
int para,seri,recursed,primes;
bool before(const Block&a,const Block&b){return ll(a.P)*b.O>ll(b.P)*a.O;}
vector<vector<int>> components(bitset<N> rest,bool compar){
 vector<vector<int>> z;
 while(rest.any()){
  size_t x=rest._Find_first();rest.reset(x);z.emplace_back(1,x);auto& v=z.back();
  for(size_t i=0;i<v.size();++i){
   int u=v[i];auto mask=anc[u]|desc[u];mask=(compar?mask:~mask)&rest;rest^=mask;
   for(size_t y=mask._Find_first();y<N;y=mask._Find_next(y))v.push_back(y);
  }
 }
 return z;
}

bool prime(const vector<int>& v,vector<Block>& out,double end){
 int n=v.size();if(n>14)return false;int endMask=1<<n;vector<int> O(endMask),P(endMask),req(endMask),who(endMask);vector<ll> val(endMask);int mask[N]={};
 for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(anc[v[i]][v[j]])mask[i]|=1<<j;
 for(int m=1;m<endMask;++m){int j=__builtin_ctz(m),r=m^(1<<j);O[m]=O[r]+V[v[j]].o;P[m]=P[r]+V[v[j]].p;req[m]=req[r]|mask[j];}
 for(int todo=endMask-1;todo;){
  if(cpu()>=end)return false;int ideal=0;
  for(int m=todo;m;m=(m-1)&todo)if(!(req[m]&todo&~m)){
   if(!ideal||ll(P[m])*O[ideal]>ll(P[ideal])*O[m]||(ll(P[m])*O[ideal]==ll(P[ideal])*O[m]&&__builtin_popcount((unsigned)m)<__builtin_popcount((unsigned)ideal)))ideal=m;
  }
  if(!ideal)return false;
  for(int m=1;m<=ideal;++m)if((m&~ideal)==0){
   ll w=1LL<<62;int take=-1;
   for(int x=m;x;x&=x-1){int j=__builtin_ctz(x);if(mask[j]&m)continue;int q=m^(1<<j);ll z=val[q]+ll(V[v[j]].o)*P[q];if(z<w){w=z;take=j;}}
   val[m]=w;who[m]=take;
  }
  Block a{O[ideal],P[ideal],{}};
  for(int m=ideal;m;){int j=who[m];if(j<0)return false;a.v.push_back(v[j]);m^=1<<j;}
  out.push_back(move(a));todo^=ideal;
 }
 ++primes;return true;
}
bool solve(const vector<int>& jobs,vector<Block>& out,double end){
 if(cpu()>=end)return false;
 ++recursed;if(jobs.size()==1){int x=jobs[0];out.push_back({V[x].o,V[x].p,{x}});return true;}
 bitset<N> mask;for(int x:jobs)mask.set(x);
 auto z=components(mask,true);bool parallel=z.size()>1;
 if(!parallel){
  z=components(mask,false);if(z.size()==1)return prime(jobs,out,end);
  sort(z.begin(),z.end(),[](const vector<int>&a,const vector<int>&b){return desc[a.front()][b.front()];});++seri;
 }else ++para;
 for(const auto& v:z){
  vector<Block> p;if(!solve(v,p,end))return false;
  for(auto& j:p){
    out.push_back(move(j));
    while(!parallel&&out.size()>=2&&before(out.back(),out[out.size()-2])){
      Block b=move(out.back());out.pop_back();auto& a=out.back();
      a.O+=b.O;a.P+=b.P;a.v.insert(a.v.end(),b.v.begin(),b.v.end());
    }
  }
 }
 if(parallel)stable_sort(out.begin(),out.end(),before);
 return true;
}

int rankCalls=0,rankWords=0,rankBudget=0,rankIdent=0;double rankWork=0;
bool replayRank(Plan& q,double end){
 ++rankCalls;double t0=cpu();int rank[N],cnt[N],rem[N]={};Plan t{};
 for(int i=1;i<=n;i++){int y=q.a[i];if(y<1||y>n)return false;rank[y]=i;}
 for(int x=1;x<=n;x++){cnt[x]=int(V[x].pre.size());++rem[V[x].r];}
 for(int t0=1;t0<=n;t0++){
  if((t0&31)==1&&cpu()>=end)return false;
  int L=t0,b=0;while(L<n&&(b+=rem[L])<L-t0+1)++L;
  int take=0;for(int j=1;j<=n;j++)if(cnt[j]==0&&V[j].l<=t0&&t0<=V[j].r&&V[j].r<=L&&(!take||rank[j]<rank[take]))take=j;
  if(!take)return false;t.a[t0]=take;cnt[take]=-1;--rem[V[take].r];for(int y:V[take].suc)--cnt[y];
 }
 int at[N]={};for(int i=1;i<=n;++i){int y=t.a[i];if(at[y]||i<V[y].l||i>V[y].r)return false;
  for(int v:V[y].pre)if(!at[v])return false;at[y]=i;}
 t.assess();++rankWords;rankWork+=cpu()-t0;rankIdent+=equal(t.a+1,t.a+n+1,q.a+1);if(t.c>B)return false;
 ++rankBudget;q=t;return true;
}

bool make(Plan& q,double end){
 // No a priori pure-poset requirement for a trial seed; the physical window/precedence check remains below.
 vector<int> z(n);iota(z.begin(),z.end(),1);vector<Block> blocks;
 if(!solve(z,blocks,end))return false;
 int p=0,at[N]={};for(const auto& b:blocks)for(int x:b.v){at[x]=++p;q.a[p]=x;}
 if(p!=n)return false;
 for(int x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)return replayRank(q,end);for(int y:V[x].suc)if(at[x]>=at[y])return false;}
 q.assess();return true;
}
void seed(){if(n<20)return;Plan z;if(make(z,cpu()+.028)&&z.c<=B){cur=z;retain();}}
}

int main(){read();cheap.c=1LL<<62;NativeTape::opening();construct(0.);if(n>1){for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(int i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible)SP::seed();if(!feasible){Density::compute();construct(0.,true);
if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);
}cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
if(feasible&&cpu()+.002<LIMIT){Trim::run();cur=best;reset();lists(Q+n*85000.);double fr=.09;
initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);}}const Plan&res=feasible?QuickVault::choose(best):cheap;

for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
