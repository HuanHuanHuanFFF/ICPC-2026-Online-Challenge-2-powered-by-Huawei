// tb_graph.hpp
#include <bits/stdc++.h>
namespace tb {
using std::vector;using i64=long long; constexpr int MAXN=504;constexpr double neg=-1e100,eps=1e-12;
struct Arc { int s=0,r=0; };
struct Job {int o=0,p=0,l=1,r=1;vector<int>pre,suc;};
struct Meter {bool legal=false; i64 c=0,g=0,r=0;double val=neg,score=0;};
struct Graph {
 int n=0,m=0,Q=0; i64 C0=0,B=1; vector<Job> j;vector<Arc> e;vector<std::bitset<MAXN>> anc,desc;vector<int>top;
 const Arc& arc(int x,int y) const {return e[(size_t)x*(n+1)+y];}
 bool possible(int x,int y) const {
  if(x==y||!x||!y||anc[x][y]||std::max(j[x].l,j[y].l-1)>std::min(j[x].r,j[y].r-1))return false;
  return !desc[x][y] || (desc[x]&anc[y]).none();
 }
 void close() {
  int k=n;anc.assign(k+1,{});desc.assign(k+1,{});top.clear(); vector<int>d(k+1);
  for(int x=1;x<=k;x++)if((d[x]=j[x].pre.size())==0)top.push_back(x);
  for(int a=0;a<(int)top.size();a++){int x=top[a];j[x].l=std::max(j[x].l,1+(int)anc[x].count());
   for(int y:j[x].suc){anc[y]|=anc[x];anc[y][x]=1;j[y].l=std::max(j[y].l,j[x].l+1);if(!--d[y])top.push_back(y);}}
  if((int)top.size()!=k)throw std::runtime_error("DAG cycle");
  for(int a=k-1;a>=0;a--){int x=top[a];j[x].r=std::min(j[x].r,k-(int)desc[x].count());
   for(int y:j[x].pre){desc[y]|=desc[x];desc[y][x]=1;j[y].r=std::min(j[y].r,j[x].r-1);}}
 }
 Meter assess(const vector<int>&p)const{
  Meter z;if((int)p.size()!=n+1)return z;vector<int>pos(n+1);i64 o=0;z.c=C0;z.g=Q;
  for(int i=1;i<=n;i++){int x=p[i];if(x<1||x>n||pos[x]||j[x].l>i||j[x].r<i)return z;
   for(int y:j[x].pre)if(!pos[y])return z;
   pos[x]=i;z.c+=o*j[x].p;o+=j[x].o;z.g+=arc(p[i-1],x).s;z.r+=arc(p[i-1],x).r;}
  if(z.c>B)return z;z.legal=true;z.val=(z.g?std::log(double(z.g)):-1e10)-double(z.c)/B-z.r*.000002;
  const double den=double(Q)+100000.*(n-1);
  z.score=100.*(den?z.g/den:1.)*std::exp(-(double)z.c/B-.000002*z.r);return z;
 }
 static int milli(const std::string&s){size_t k=s.find('.');int x=0;
  for(char c:s.substr(0,k)){if(c<'0'||c>'9')throw std::invalid_argument("number");x=10*x+c-'0';}
  int f=0,b=100;if(k!=s.npos)for(size_t i=k+1;i<s.size();i++){if((s[i]<'0'||s[i]>'9')||!b)throw std::invalid_argument("fraction");f+=(s[i]-'0')*b;b/=10;}
  return 1000*x+f;}
 static Graph read(std::istream&in){
  Graph z;int L;in>>z.n>>L>>z.B;int n=z.n;if(n<1||n>=MAXN||z.B<=0)throw std::invalid_argument("header");
  z.j.resize(n+1);z.e.resize((n+1)*(n+1));std::string q;
  for(int x=1;x<=n;x++){int v;in>>q>>z.j[x].o>>z.j[x].p>>v;z.Q+=milli(q);z.C0+=i64(L)*z.j[x].p+i64(v)*z.j[x].o;}
  for(int kind=0;kind<2;kind++)for(int x=1;x<=n;x++)for(int y=1;y<=n;y++){in>>q;int v=milli(q);auto &w=z.e[x*(n+1)+y];(kind?w.r:w.s)=v;}
  in>>z.m;for(int i=0;i<z.m;i++){int a,b;in>>a>>b;if(a<1||b<1||a>n||b>n)throw std::invalid_argument("edge");z.j[a].suc.push_back(b);z.j[b].pre.push_back(a);}
  for(int x=1;x<=n;x++)in>>z.j[x].l>>z.j[x].r;if(!in)throw std::invalid_argument("truncated");
  z.close();return z;
 }
};
struct Root{
 vector<int>w,pos,suc,pred;vector<i64>O,P;
 Root(){} Root(const Graph&d,const vector<int>&r):w(r),pos(d.n+1),suc(d.n+1),pred(d.n+1),O(d.n+1),P(d.n+1){
  if((int)r.size()!=d.n+1||r[0])throw std::invalid_argument("0 sentinel root");
  for(int q=1;q<=d.n;q++){int x=r[q];if(x<=0||x>d.n||pos[x])throw std::invalid_argument("word");pos[x]=q;suc[r[q-1]]=x;pred[x]=r[q-1];O[q]=O[q-1]+d.j[x].o;P[q]=P[q-1]+d.j[x].p;}
  pred[0]=r.back();}
};
}
// TrailCollector.hpp
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>
namespace trailhist {
// Low-memory chronological synopsis. Do not pass a target or any later history.
// Arrays a[0..n], q[0..n] are incumbent / sampled low at the same time; [0]=0.
// K banks per tail, evicted by (episode count, recency, count), using dense only when K=n.
struct Note { uint16_t y=0,tot=0,ep=0,last=0,loc=0,left=0,right=0,preleft=0,postright=0;uint32_t lsig=0,rsig=0;};
inline uint32_t seqHash(const int* a,int k){uint32_t h=2166136261u;for(int i=0;i<k;i++)h=(h^uint32_t(a[i]))*16777619u;return h;}
inline void sat(uint16_t &v){if(v<65535)++v;}
template<int K>struct Collector{
 using R=std::array<Note,K>;int n=0;uint16_t step=0;
 std::vector<R> bank;std::vector<int>prev,prevInc,lastword,ix,oldnext,left,right;
 void init(int nn){if(nn>500||nn<1)throw std::invalid_argument("bad n");n=nn;step=0;bank.assign(n+1,{});
  prev.assign(n+1,-1);prevInc.assign(n+1,-1);lastword.assign(n+1,0);ix.resize(n+1);oldnext.resize(n+1);left.resize(n+1);right.resize(n+2);}
 const Note* get(int u,int v)const{if(u<=0||u>n||v<=0||v>n)return nullptr;for(const auto&e:bank[u]){if(e.y==v)return &e;if(!e.y)break;}return nullptr;}
 // Exact per-edge counts when K >= number of distinct low deviations from each tail in the sample;
 // otherwise a bounded sketch, not a count-min guarantee.
 void observe(const int *a,const int*q){if(!step&&!n)throw std::logic_error("init first");if(step==65535)return;++step;
  for(int i=0;i<n;i++)oldnext[a[i]]=a[i+1];oldnext[a[n]]=0;
  for(int i=1;i<=n;i++){ix[a[i]]=i;lastword[q[i-1]]=q[i];}lastword[q[n]]=0;
  left[1]=1;for(int i=2;i<=n;i++)left[i]=ix[q[i-1]]+1==ix[q[i]]?left[i-1]+1:1;
  right[n]=1;for(int i=n-1;i>=1;i--)right[i]=ix[q[i]]+1==ix[q[i+1]]?right[i+1]+1:1;
  for(int i=1;i<=n;i++){int u=q[i],v=(i<n?q[i+1]:0);if(v&&oldnext[u]!=v){
    auto& row=bank[u];int k=0;for(;k<K && row[k].y && row[k].y!=v;k++){}
    if(k==K){k=0;for(int h=1;h<K;h++)if(std::array<int,3>{row[h].ep,row[h].last,row[h].tot}<std::array<int,3>{row[k].ep,row[k].last,row[k].tot})k=h;row[k]={};}
    auto& e=row[k];if(!e.y)e.y=v;sat(e.tot);if(prev[u]!=v||prevInc[u]==v)sat(e.ep);
    e.last=step;e.loc=i;e.left=std::min(12,left[i]);e.right=std::min(12,right[i+1]);
    e.preleft=i>1?q[i-1]:0;e.postright=i+1<n?q[i+2]:0;e.lsig=seqHash(q+i-e.left+1,e.left);e.rsig=seqHash(q+i+1,e.right);
   }
   prev[u]=v;prevInc[u]=oldnext[u];
  }}
};
}
// TrailPrice.hpp
namespace tb {
struct PriceTimeout {};
struct PairHint {int g=0,clash=0; i64 dc=0;double pr=neg;};
struct PriceTable {
 const Graph &d; const Root &r;int n;double alpha,sd,lam,limit=1e99;
 vector<short>pc,sc;vector<unsigned char>adj,ok;
 vector<double>edge,dist,price;vector<PairHint>hints;
 size_t id(int x,int y)const{return (size_t)x*(n+1)+y;}
 PriceTable(const Graph&D,const Root&R,bool makePrice=true,double until=1e99):d(D),r(R),n(d.n),limit(until){
  size_t m=(n+1)*(n+1);pc.assign(m,0);sc.assign(m,0);adj.assign(m,0);ok.assign(m,0);edge.assign(m,neg);dist=edge;price=edge;hints.resize(m);
  auto met=d.assess(r.w);if(!met.legal)throw std::invalid_argument("root not feasible");alpha=std::max<double>(met.g,1.);double s=0,s2=0;int cnt=0;
  for(int x=1;x<=n;x++){if(!(x&15)&&double(std::clock())/CLOCKS_PER_SEC>=limit)throw PriceTimeout{};
   if(makePrice){for(int a:d.j[x].pre)pc[id(x,r.pos[a])]++;
    for(int a:d.j[x].suc)sc[id(x,r.pos[a])]++,adj[id(x,a)]=1;
    for(int i=1;i<=n;i++)pc[id(x,i)]+=pc[id(x,i-1)],sc[id(x,i)]+=sc[id(x,i-1)];}
   for(int y=1;y<=n;y++)if(r.suc[x]!=y&&d.possible(x,y)){ok[id(x,y)]=1;
    auto a=d.arc(x,y);double v=a.s-.000002*alpha*a.r;edge[id(x,y)]=v;s+=v;s2+=v*v;cnt++;}}
  sd=cnt?std::max(50.,std::sqrt(std::max(0.,s2/cnt-(s/cnt)*(s/cnt)))):50.;lam=sd*.25;
  for(int x=1;x<=n;x++){if(!(x&7)&&double(std::clock())/CLOCKS_PER_SEC>=limit)throw PriceTimeout{};for(int y=1;y<=n;y++)if(ok[id(x,y)]){
   dist[id(x,y)]=edge[id(x,y)]-lam*.02*std::abs(r.pos[x]+1-r.pos[y]);
   if(makePrice){hints[id(x,y)]=hint(x,y);price[id(x,y)]=edge[id(x,y)]+hints[id(x,y)].pr;}}}
  dual(edge);dual(dist);if(makePrice)dual(price);
 }
 void dual(vector<double>&a){vector<double>u(n+1),v(n+1),tmp(n);for(int it=0;it<2;it++)for(int col=0;col<2;col++)for(int x=1;x<=n;x++){
  if(!(x&15)&&double(std::clock())/CLOCKS_PER_SEC>=limit)throw PriceTimeout{};
  int z=0;for(int y=1;y<=n;y++){const size_t ij=col?id(y,x):id(x,y);if(ok[ij])tmp[z++]=a[ij]-(col?u[y]:v[y]);}
  if(z){int t=std::min(3,(z-1)/5);std::nth_element(tmp.begin(),tmp.begin()+t,tmp.begin()+z,std::greater<double>());(col?v:u)[x]=tmp[t];}}
  for(int x=1;x<=n;x++)for(int y=1;y<=n;y++)if(ok[id(x,y)])a[id(x,y)]-=u[x]+v[y];}
 PairHint sample(int a,int b,int g)const{
  const int u=r.pos[a],v=r.pos[b];int t=g;int l=std::min(u,v),h=std::max(u,v);if(l<=t)++t;if(h<=t)++t;
  auto T=[&](int x){int p=r.pos[x];return r.O[p-1]*d.j[x].p+(r.P[n]-r.P[p])*d.j[x].o;};
  i64 old=T(a)+T(b)-(u<v?i64(d.j[a].o)*d.j[b].p:i64(d.j[b].o)*d.j[a].p);
  i64 op=r.O[t]-(u<=t?d.j[a].o:0)-(v<=t?d.j[b].o:0);
  i64 pa=r.P[n]-r.P[t]-(u>t?d.j[a].p:0)-(v>t?d.j[b].p:0);
  i64 dc=op*(d.j[a].p+d.j[b].p)+pa*(d.j[a].o+d.j[b].o)+i64(d.j[a].o)*d.j[b].p-old;
  int cc=d.j[a].pre.size()+d.j[b].pre.size()-pc[id(a,t)]-pc[id(b,t)]+sc[id(a,t)]+sc[id(b,t)]-adj[id(a,b)]*((u>t)+(v<=t));
  return {g,cc,dc,-alpha/d.B*dc-lam*cc-.02*lam*(std::abs(g+1-u)+std::abs(g+2-v))};
 }
 PairHint hint(int a,int b)const{int l=std::max(d.j[a].l,d.j[b].l-1)-1,h=std::min(d.j[a].r,d.j[b].r-1)-1;PairHint best;
  for(int p:{l,h,r.pos[a]-1,r.pos[b]-2,(r.pos[a]+r.pos[b]-3)/2}){auto x=sample(a,b,std::clamp(p,l,h));if(x.pr>best.pr)best=x;}
  return best;}
};
constexpr int NM=8;
inline const char*name(int k){static const char*raw[]={"edge","distance","latest","count","price","countprice","episode","hybrid"};return raw[k];}
struct Pick {int y=0;double value=neg;};using Picks=std::array<vector<Pick>,NM>;
template<int K> Picks rankRow(const PriceTable &t,const trailhist::Collector<K>&b,int x,int cap){
 int n=t.n;Picks z;vector<int> rp(n+1,n+1),re(n+1,n+1); vector<trailhist::Note> hn(n+1);
 for(const auto &e:b.bank[x])if(e.y)hn[e.y]=e;
 for(int y=1;y<=n;y++)if(t.ok[t.id(x,y)]){
  size_t k=t.id(x,y);const auto&e=hn[y];double v0=t.edge[k],vd=t.dist[k],vp=t.price[k];
  double v[NM]={v0,vd,1e12*(b.lastword[x]==y)+vd,1e12*e.tot+vd,vp,1e12*e.tot+vp,1e12*e.ep+vp,0.};
  for(int i=0;i<NM-1;i++)z[i].push_back({y,v[i]});}
 auto cmp=[](const Pick&a,const Pick&b){return a.value!=b.value?a.value>b.value:a.y<b.y;};
 for(int i=0;i<NM-1;i++)std::sort(z[i].begin(),z[i].end(),cmp);
 for(int i=0;i<(int)z[4].size();i++){rp[z[4][i].y]=i+1;re[z[6][i].y]=i+1;}
 for(const auto &v:z[4]){int y=v.y;double sc=1./(3+rp[y])+(hn[y].ep?1./(3+re[y]):0.);z[7].push_back({y,sc});}
 std::sort(z[7].begin(),z[7].end(),cmp);auto pool=std::move(z[7]);z[7].clear();vector<char>take(n+1);
 for(int h=0,cur=0,po=0;h<std::min(cap,(int)pool.size());h++){Pick q;
  if(h%4==3){while(po<(int)z[4].size()&&(take[z[4][po].y]||hn[z[4][po].y].tot))++po;if(po<(int)z[4].size())q={z[4][po++].y,0.};}
  if(!q.y){while(take[pool[cur].y])++cur;q=pool[cur++];}take[q.y]=1;z[7].push_back(q);}
 for(auto&row:z)if((int)row.size()>cap)row.resize(cap);return z;
}
}
// TrailFiber.hpp
namespace tb {
struct Atom{vector<int>w;int first=0,last=0,l=1,h=0; unsigned mask=0;int pre=0,sz=0; i64 o=0,p=0,ci=0;int g=0,r=0;};
struct FiberStats{uint64_t states=0,proposals=0;bool deadline=false,valid_domain=true,terminal=false,feasible_out=false;double optimum=neg;};
struct FiberResult {vector<int>word;Meter met;FiberStats st;};
inline double cpu(){return double(std::clock())/CLOCKS_PER_SEC;}
struct Fiber{
 const Graph&d;const Root&root;vector<Atom>a;vector<int> b,who,off,fix,need;
 bool valid=true;int h=0,m=0; vector<i64>Oo,Po;int K;
 Fiber(const Graph&D,const Root&R,vector<vector<int>> slots):d(D),root(R),K(slots.size()){
  int n=d.n;who.assign(n+1,0);off.assign(n+1,-1);fix.assign(n+1,0);a.resize(K+1);b.push_back(0);
  if(K<1||K>8){valid=false;return;}
  for(int t=1;t<=K;t++){Atom&q=a[t];q.w=std::move(slots[t-1]);q.h=n;q.sz=q.w.size();
   if(q.sz<1){valid=false;return;}q.first=q.w.front();q.last=q.w.back();
   for(int z=0,prev=0;z<q.sz;z++){const int x=q.w[z];if(x<1||x>n||who[x]){valid=false;return;}who[x]=t;off[x]=z;q.l=std::max(q.l,d.j[x].l-z);q.h=std::min(q.h,d.j[x].r-z);q.ci+=q.o*d.j[x].p;q.o+=d.j[x].o;q.p+=d.j[x].p;
    q.g+=d.arc(prev,x).s;q.r+=d.arc(prev,x).r;prev=x;}
   if(q.h<q.l){valid=false;return;}}
  for(int i=1;i<=n;i++){int x=root.w[i];if(!who[x]){fix[x]=b.size();b.push_back(x);}}
  m=b.size()-1;h=(1<<K);need.assign(m+1,0);Oo.assign(m+1,0);Po.assign(m+1,0);
  for(int j=1;j<=m;j++){int x=b[j];Oo[j]=Oo[j-1]+d.j[x].o;Po[j]=Po[j-1]+d.j[x].p;}
  for(int x=1;x<=n;x++)for(int z:d.j[x].pre){int tx=who[x],tz=who[z];
   if(!tx){if(tz)need[fix[x]]|=1<<(tz-1);else if(fix[z]>=fix[x])valid=false;}
   else if(tx==tz){if(off[z]>=off[x])valid=false;}
   else if(tz)a[tx].mask|=1<<(tz-1);else a[tx].pre=std::max(a[tx].pre,fix[z]);}
 }
 // For fixed weights and without the final hard budget, returns a linear-tangent maximizing
 // complete schedule in the domain, if uncapped. The nonlinear checked incumbent is separate.
 FiberResult solve(double alpha,double feeweight,double deadline=1e99)const{
  FiberResult res;if(!valid){res.st.valid_domain=false;return res;}const int n=d.n,H=h,M=m,S=K+1;auto&stat=res.st;
  vector<i64>O(H);vector<int>L(H),lastset(H);
  for(int s=1;s<H;s++){int v=__builtin_ctz((unsigned)s)+1,p=s&(s-1);O[s]=O[p]+a[v].o;L[s]=L[p]+a[v].sz;}
  size_t layer=(size_t)H*S;vector<double>val[2]={vector<double>(layer,neg),vector<double>(layer,neg)};
  vector<unsigned char>pa((size_t)(M+1)*layer,255);val[0][0]=0;
  auto eg=[&](int u,int v){const auto&e=d.arc(u,v);return e.s-.000002*alpha*e.r;};
  for(int j=0;j<=M;j++){if(cpu()>deadline){stat.deadline=true;return res;}
   auto&cur=val[j&1];auto&nxt=val[(j^1)&1];if(j<M)std::fill(nxt.begin(),nxt.end(),neg);
   for(int s=0;s<H;s++){int pos=j+L[s]+1; i64 orio=Oo[j]+O[s];int v=~s&(H-1);unsigned allowed=0;
    while(v){int bit=v&-v;v-=bit;int k=__builtin_ctz((unsigned)bit)+1;const auto&t=a[k];if((t.mask&~(unsigned)s)||t.pre>j||pos<t.l||pos>t.h)continue;allowed|=bit;}
    int nx=j<M?b[j+1]:0;bool canB=nx&&!(need[j+1]&~s)&&d.j[nx].l<=pos&&pos<=d.j[nx].r;
    size_t base=(size_t)s*S;
    double costB=canB?-(alpha/d.B*feeweight)*(orio*d.j[nx].p):0.;
    double wa[10]={};for(unsigned v2=allowed;v2;v2&=v2-1){int t=__builtin_ctz(v2)+1;auto&q=a[t];wa[t]=q.g-.000002*alpha*q.r-(alpha/d.B*feeweight)*(q.ci+orio*q.p);}
    for(int last=0;last<S;last++){double old=cur[base+last];if(old<neg/2)continue;++stat.states;int u=last?a[last].last:b[j];
     if(canB){double z=old+eg(u,nx)+costB;if(z>nxt[base]){nxt[base]=z;pa[(j+1)*layer+base]=last;}++stat.proposals;}
     for(unsigned v2=allowed;v2;v2&=v2-1){int t=__builtin_ctz(v2)+1,s2=s|(1<<(t-1));size_t id=(size_t)s2*S+t;double z=old+eg(u,a[t].first)+wa[t];if(z>cur[id]){cur[id]=z;pa[j*layer+id]=last;}++stat.proposals;}
    }}
   if(j==M){size_t base=(size_t)(H-1)*S;int last=-1;for(int k=0;k<=K;k++)if(cur[base+k]>stat.optimum){stat.optimum=cur[base+k];last=k;}
    if(last<0||stat.optimum<neg/2)break;stat.terminal=true;int jc=M,s=H-1;vector<vector<int>> chunks;
    while(jc||s){size_t idx=jc*layer+(size_t)s*S+last;int prev=pa[idx];if(prev==255)throw std::logic_error("missing pointer");
     if(last){chunks.push_back(a[last].w);s^=1<<(last-1);}else{if(!jc)throw std::logic_error("bad fixed");chunks.push_back({b[jc--]});}last=prev;}
    res.word={0};for(auto it=chunks.rbegin();it!=chunks.rend();++it)res.word.insert(res.word.end(),it->begin(),it->end());
    res.met=d.assess(res.word);stat.feasible_out=res.met.legal;}}
  return res;
 }
};
}
// TrailMaker.hpp
namespace tb {
struct SeedArc {int u=0,v=0;double pledge=neg;bool known=false;int row=0;};
template<int K>vector<SeedArc> seedPool(const PriceTable&t,const trailhist::Collector<K>&b,int count){
 vector<SeedArc> pool[2];const int n=t.n;auto cmp=[](const SeedArc&a,const SeedArc&b){if(a.pledge!=b.pledge)return a.pledge>b.pledge;return a.u!=b.u?a.u<b.u:a.v<b.v;};
 for(int x=1;x<=n;x++){SeedArc row[2];row[0].pledge=row[1].pledge=neg;
  for(int y=1;y<=n;y++)if(t.ok[t.id(x,y)]){
   auto h=b.get(x,y);bool seen=h!=nullptr;double p=t.price[t.id(x,y)]/t.sd+.43*std::log1p(h?h->ep:0)+.09*std::log1p(h?h->tot:0)
    -.03*t.hints[t.id(x,y)].clash;
   SeedArc s{x,y,p,seen,x};if(!row[seen].u||cmp(s,row[seen]))row[seen]=s;}
  for(int i=0;i<2;i++)if(row[i].u)pool[i].push_back(row[i]);}
 for(auto&g:pool)std::sort(g.begin(),g.end(),cmp);vector<SeedArc>res;int p[2]={};
 for(int k=0;k<count;k++){int a=(k%3!=2);if(p[a]==(int)pool[a].size())a^=1;if(p[a]==(int)pool[a].size())break;res.push_back(pool[a][p[a]++]);}return res;
}
inline int viol(int i,const Job&u){return std::max({u.l-i,i-u.r,0});}
struct Draft{
 SeedArc seed;vector<vector<int>> atoms;vector<int> proto;int g=0,dag=0,wc=0,wd=0,iniDag=0,iniWc=0;double merit=neg;bool possible=false,expired=false;
};
template<int K>struct Maker{
 const PriceTable&t;const trailhist::Collector<K>&bank;const Graph&d;const Root&r;int n;
 Maker(const PriceTable&T,const trailhist::Collector<K>&B):t(T),bank(B),d(t.d),r(t.r),n(t.n){}
 double EV(int x,int y)const{const auto&e=d.arc(x,y);return e.s-.000002*t.alpha*e.r;}
 std::vector<int> wordFor(SeedArc seed,bool context)const{
  int u=seed.u,v=seed.v,p=r.pos[u],q=r.pos[v];int L=1,R=1;auto h=bank.get(u,v);
  if(context&&h){if(h->left<=p&&trailhist::seqHash(r.w.data()+p-h->left+1,h->left)==h->lsig)L=h->left;
   else if(p>1&&r.w[p-1]==h->preleft)L=2;
   if(q+h->right-1<=n&&trailhist::seqHash(r.w.data()+q,h->right)==h->rsig)R=h->right;
   else if(q<n&&r.w[q+1]==h->postright)R=2;}
  // Restrict overlap between the source / destination root runs; retain both witness endpoints.
  if(q<=p){L=std::min(L,p-q);R=std::min(R,p-L+1-q);if(R<1)R=1;}
  vector<int>a;for(int j=p-L+1;j<=p;j++)a.push_back(r.w[j]);for(int j=q;j<q+R;j++)a.push_back(r.w[j]);return a;
 }
 Draft place(SeedArc seed,bool context)const{
  Draft z;z.seed=seed;vector<int>atom=wordFor(seed,context);int len=atom.size();vector<int>inside(n+1,-1),rem(1);
  int lo=1,hi=n-len+1;double ae=0; i64 oi=0,pi=0,ci=0;int prev=0;
  for(int k=0;k<len;k++){int x=atom[k];if(inside[x]>=0)return z;inside[x]=k;lo=std::max(lo,d.j[x].l-k);hi=std::min(hi,d.j[x].r-k);
   ae+=EV(prev,x);ci+=oi*d.j[x].p;oi+=d.j[x].o;pi+=d.j[x].p;prev=x;}
  if(lo>hi)return z;
  auto h=bank.get(seed.u,seed.v);int loc=h?h->loc:r.pos[seed.u];
  for(int x:atom)for(int y:d.j[x].pre)if(inside[y]>=inside[x])return z;
  for(int j=1;j<=n;j++)if(inside[r.w[j]]<0)rem.push_back(r.w[j]);const int m=rem.size()-1;
  vector<int>pc(m+1),sc(m+1),ld(m+1),rd(m+2),lc(m+1),rc(m+2);vector<i64>O(m+1),P(m+1);i64 c0=d.C0+ci;double base=ae;prev=0;
  for(int j=1;j<=m;j++){int x=rem[j];int left=0,right=0;for(int y:d.j[x].suc)left+=inside[y]>=0;for(int y:d.j[x].pre)right+=inside[y]>=0;
   pc[j]=pc[j-1]+left;sc[j]=sc[j-1]+right;ld[j]=ld[j-1]+viol(j,d.j[x]);lc[j]=lc[j-1]+(viol(j,d.j[x])!=0);
   c0+=O[j-1]*d.j[x].p;O[j]=O[j-1]+d.j[x].o;P[j]=P[j-1]+d.j[x].p;
   base+=EV(prev,x);prev=x;}
  for(int j=m;j>=1;j--){int h=viol(j+len,d.j[rem[j]]);rd[j]=rd[j+1]+h;rc[j]=rc[j+1]+(h!=0);}
  for(int g=lo-1;g<=hi-1;g++){int u=rem[g],v=g==m?0:rem[g+1];i64 c=c0+O[g]*pi+oi*(P[m]-P[g]);
   double score=base-EV(u,v)+EV(u,atom.front())+EV(atom.back(),v)-t.alpha/d.B*c;
   int dag=pc[m]-pc[g]+sc[g],wd=ld[g]+rd[g+1],wc=lc[g]+rc[g+1];
   double merit=score-t.sd*(3.*dag+1.25*wc+.22*wd+.007*std::abs(g+1+inside[seed.u]-loc))-2.*t.alpha/d.B*std::max<i64>(c-d.B,0);
   if(merit>z.merit){z.g=g;z.dag=dag;z.wc=wc;z.wd=wd;z.merit=merit;}}
  if(z.merit<neg/2)return z;z.iniDag=z.dag;z.iniWc=z.wc;z.possible=true;z.atoms={atom};z.proto={0};
  z.proto.insert(z.proto.end(),rem.begin()+1,rem.begin()+z.g+1);z.proto.insert(z.proto.end(),atom.begin(),atom.end());z.proto.insert(z.proto.end(),rem.begin()+z.g+1,rem.end());return z;
 }
 // mode 0=conflict/price, 1=same restrictions but history-covered addition first, 2=deterministic random variable set.
 void grow(Draft&z,int wanted,int mode,uint64_t seed,double deadline) const{
  if(!z.possible)return;vector<char>used(n+1);for(auto&a:z.atoms)for(int x:a)used[x]=1;
  auto salt=[&](){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return seed;};
  while(int(z.atoms.size())<wanted){
   if(cpu()>deadline){z.expired=true;return;}Root p(d,z.proto);const auto &w=z.proto;const int al=p.pos[z.atoms[0].front()],ar=p.pos[z.atoms[0].back()];
   vector<int>up(n+1),dn(n+1),cu(n+1),cd(n+1);
   for(int i=1;i<=n;i++){auto&j=d.j[w[i]];int h=viol(i,j),hu=viol(i+1,j),hd=viol(i-1,j);
    up[i]=up[i-1]+hu-h;dn[i]=dn[i-1]+hd-h;cu[i]=cu[i-1]+(hu!=0)-(h!=0);cd[i]=cd[i-1]+(hd!=0)-(h!=0);}
   std::vector<int> src;for(int a=1;a<=n;a++)if(!used[w[a]])src.push_back(a);
   if(src.empty())break;
   if(mode==2){int j=salt()%src.size();src={src[j]};}
   double best=neg;int from=0,to=0,bd=0,bw=0,bc=0;bool anyH=false;
   auto id=[&](int x,int y){return(size_t)x*(n+1)+y;};
   for(int a:src){if((a&31)==0&&cpu()>deadline){z.expired=true;return;}int x=w[a];const Job&j=d.j[x];int pr=w[a-1],nx=a<n?w[a+1]:0;
    int ox=viol(a,j);double remove=EV(pr,nx)-EV(pr,x)-EV(x,nx);
    for(int dir:{-1,1}){
     int dg=0;for(int b=a+dir;b>=1&&b<=n;b+=dir){
      int y=w[b];int rel=int(t.adj[id(x,y)])-int(t.adj[id(y,x)]);dg+=dir*rel;int gap=(dir>0?b:b-1);
      if(gap>=al&&gap<ar)continue;
      int l=w[gap],rr=gap<n?w[gap+1]:0;
      int dw=(dir>0?dn[b]-dn[a]:up[a-1]-up[b-1])+viol(b,j)-ox;
      int wc=(dir>0?cd[b]-cd[a]:cu[a-1]-cu[b-1])+(viol(b,j)!=0)-(ox!=0);
      i64 dc=dir>0?(p.O[b]-p.O[a])*j.p-i64(j.o)*(p.P[b]-p.P[a]):i64(j.o)*(p.P[a-1]-p.P[b-1])-(p.O[a-1]-p.O[b-1])*j.p;
      double de=remove+EV(l,x)+EV(x,rr)-EV(l,rr);
      bool has=false;if(mode==1)has=bank.get(l,x)||bank.get(x,rr);
      if(mode==1&&anyH&&!has)continue;
      double merit=de-t.alpha/d.B*dc-t.sd*(3.*dg+1.25*wc+.22*dw);
      if((mode==1&&has&&!anyH)||merit>best){best=merit;from=a;to=b;bd=dg;bw=dw;bc=wc;anyH=has;}
     }}}
   if(!from)break;int x=w[from];used[x]=1;z.atoms.push_back({x});
   z.proto.erase(z.proto.begin()+from);z.proto.insert(z.proto.begin()+to,x);z.dag+=bd;z.wd+=bw;z.wc+=bc;
  }}
};
}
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
#include <memory>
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
#define Ck(a) oldW[p[a]]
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
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {int f[3],g[3],owed;double extra=0.,discount=0.,low,cap;bool active;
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
double h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<bool reverse>inline void doSwap(int i,int j){
++scanned;int* p=cur.a;int x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];int z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
int weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -Ledger::S/2){paid=Ledger::lift(x,y,z,t,weak);
weak=min(min(x,y),min(z,t));if(paid<0||weak< -Ledger::S/2)return;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)return;
double h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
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
arcHistory=(15*arcHistory+int(scanned-from))/16;}};int widthChord=36,probChord=9,topChord=6;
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
int* p=cur.a;for(int i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}namespace Flux {
constexpr int CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
void set(int i){a[i>>6]|=U(1)<<(i&63);}void del(int i){a[i>>6]&=~(U(1)<<(i&63));}
bool has(int i)const{return (a[i>>6]>>(i&63))&1;}bool intersects(const Mask& b)const{
U v=0;for(int j=0;j<8;++j)v|=a[j]&b.a[j];return v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;int d,head,alt;
bool anchor;};struct Label{ll dc;double val;float rank;int prev,group,k,next;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];int links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
int succ[N][N],cnt[N];U token[N],op[N],table[64][256];
double w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;bool rev;
int rounds=7,sequence=0;double mobility=0,freedom=89;double used=0.,late=.862;
int beam=640,radius=120,limit=12,preserve=1;inline int rk(int x){return rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;double tangent,gain;Plan parent;
int atB[N],rankB[N],preB[N],sucB[N];bool weighted=false;double share=.285,shift=0.,bval[N];void alternate(){shift=0.;
for(int t=1;t<=n;++t){int x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;for(int i=0;i<=n;++i){double v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
inline double credit(int k,const Mask& r){int x=sucB[k];double a=k==n||r.has(k+1)?arc[k]:mean;
double b=!x||r.has(x)?bval[k]:mean;return a+share*(b-a);}inline int diffB(const Group& z,int t,int k){
return z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}void prepare(){int* p=cur.a;
Group& root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
double q=.000002*max(cur.g,1);coef=max(cur.g,1)*invB;mean=0.;U x=1399123439;for(int i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;int u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(int j=0;j<=n;++j){
int v=p[rk(j)];int r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=edgeScale*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*edgeScale;alternate();for(int i=1;i<=n;++i){int u=p[rk(i)];const Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);const auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);for(int v:pred){
int j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);for(int t=2;t<=n;++t)for(int q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;for(int j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
for(int j=0;j<=n/8;++j)for(int k=1;k<256;++k){int i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}inline U before(const Group& g,int k){int i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
return g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}namespace Fare {
double share=.41,cap=1.25;float future[N][N];void init(){for(int i=1;i<=n;++i){
int x=cur.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;for(int t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(int(op[i]))*int(op[t+1]>>32)-ll(int(op[i]>>32))*int(op[t+1]);best=max(best,0LL);}else best=0;
future[t][i]=float(share*min(cap*edgeScale,coef*best));}}}inline double subtotal(const Group& g,int t,int first){
if(first>t)return 0.;double q=0.;for(int i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
while(bits){q+=future[t][64*i+__builtin_ctzll(bits)];bits&=bits-1;}}return q;}}inline float trim(){
if(items<=beam)return -1e30f;
nth_element(pool,pool+beam,pool+items,[](const Label& a,const Label& b){return a.rank>b.rank;});items=beam;
return pool[beam].rank;}bool optimize(double end){double old=bestVal;prepare();Fare::init();Group* active=GA,*next=GB;
for(int t=1;t<=n;++t){if(cpu()>=end)return false;items=0;float worst=-1e30f;for(int g=0;g<groups;++g){
if(!(g&255)&&cpu()>=end)return false;Group& z=active[g];++scans;int f=0,mandatory=0;for(int i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+__builtin_ctzll(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;break;}mandatory=i*64+__builtin_ctzll(d);}}if(mandatory<0)continue;
if(t-f>radius){if(mandatory&&mandatory!=f)continue;mandatory=f;}double fare=Fare::subtotal(z,t,f);
int d=z.d+z.rest.has(t);auto add=[&](int k){++trials;int nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)return;
U a=before(z,k);ll diff=ll(int(op[k]))*int(a>>32)-ll(int(a))*int(op[k]>>32);double val=-1e100;int sel=-1;
for(int h=z.head;h>=0;h=live[h].next){++joined;double r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
int b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
double env=weighted?nd+share*(bd-nd):double(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+edgeScale*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)return;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{for(int i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)continue;if(gate>-9.){U can=0;
for(int h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
while(bits){int k=i*64+__builtin_ctzll(bits);bits&=bits-1;add(k);}}}}if(!items)return false;trim();survive+=items;
if(t==n)break;memset(slot,0,sizeof slot);groups=0;for(int h=0;h<items;++h){auto u=pool[h];int k=u.k;
links[t][h]=(u.prev<<9)+k;const Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];int idx=hash&(HASH-1);while(slot[idx]){auto& old=next[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))break;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group& y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);for(int i=0;i<cnt[k];++i){
int v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}for(int i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group& y=next[slot[idx]-1];u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}
++completed;tangent=-1e90;int at=-1;
for(int i=0;i<items;++i)if(pool[i].val>tangent&&cur.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)return false;
Plan trial=cur;trial.a[rk(n)]=cur.a[rk(pool[at].k)];
for(int i=n-1,h=pool[at].prev;i;--i){int z=links[i][h];trial.a[rk(i)]=cur.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.value()>bestVal+1e-14){++wins;best=trial;bestVal=trial.value();
gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));}return true;}bool recorded=false;void capture(double progress){
if(!recorded&&progress>=.25){parent=best;recorded=true;}}void final(double end){double begin=cpu();
if(begin+.004>=end)return;cur=best;reset();mobility=0.;if(!recorded)parent=cur;for(int i=1;i<=n;++i){int x=cur.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)return;
double stop=begin+(end-begin)*(mobility>53?.55:.92);double factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
int base=clamp(int(beam*factor),64,1800),miss=0;double pace=0.;for(int i=0;i<rounds;++i){double a=cpu(),left=stop-a;
if(left<.004||miss>=3)break;rev=(i+sequence)&1;cur=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(int(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)break;
beam=min(beam,int(min(3000.,left*.82/pace)));}double mark=bestVal;if(!optimize(stop))break;double speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(bestVal>mark+1e-14)miss=0;else ++miss;}used+=cpu()-begin;}}namespace Site{
double value[N],avg;double bonus(int t){return clamp(.83*value[t],-.65*edgeScale,.65*edgeScale);}
void note(int t,double next){double y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);
double a=clamp(y,-2.*edgeScale,2.*edgeScale);avg+=.0017*(a-avg);value[t]+=.116*(a-avg-value[t]);}}namespace Recourse{
int mode=1,maxBack=5;double margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;int otherPivot,base,count;double paid,alt;bool valid;
void reverse(Ledger::Book& book){book.undo(base);int a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(int i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
--Learn::count;}};}int ctrl=7;double heat=.275,gumb=.067,wide=.94;double goal=.47,tmax=.59,targetEnd=.024,cut=.32;
double coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;int dmin=9,dband=43,cperiod=40,tourMax=3;namespace Cup {
constexpr int K=4;int owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];int q,task[K][N],size[K];
bool augment(int i){for(int k=0;k<degree[i];++k){int j=target[i][k];if(seen[j]==stamp)continue;
if(!owner[j]){owner[j]=i;return true;}}for(int k=0;k<degree[i];++k){int j=target[i][k];if(seen[j]==stamp)continue;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;return true;}}return false;}bool cover(bool){for(int i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;for(int j=i+1;j<=n;++j){
int x=cur.a[i],y=cur.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
for(int i=n;i;--i){++stamp;augment(i);}q=0;for(int i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else ++q;
if(q>K||q<2)return false;q=0;for(int i=1;i<=n;++i)if(!owner[i]){size[q]=0;
for(int j=i;j;j=nxt[j])task[q][++size[q]]=cur.a[j];++q;}return true;}}
namespace Loom {using Byte=unsigned char;constexpr double neg=-1e90;constexpr int cap=80000000;
int d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
int dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
int bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{int r=0,m=0,c=0;
unique_ptr<double[]> buf;unique_ptr<int[]> addr;unique_ptr<Byte[]> trace;void reserve(int a,int b,int t){
if(r<a)buf.reset(),buf.reset(new double[r=a]);if(m<b)addr.reset(),addr.reset(new int[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;double a[N][N],b[N][N],z[N][N],w[N][N],co;
int why,states,rows,used;inline double fee(int i,int k,int y){
return co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}void setup(int rad){int id[]={0,1,2,3};
for(int i=0;i<Cup::q;++i)for(int j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);
for(int i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;for(int u=1;u<=d[i];++u){
int y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
for(int i=0;i<4;++i){for(int u=1;u<=d[i];++u){int y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
for(int j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];for(int p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;for(int u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}int m=0;for(int i=1;i<=n;++i){
int y=cur.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(int j=1;j<4;++j){int k=0;for(int u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
while(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
for(int i=1;i<4;++i)for(int j=1;j<4;++j)if(i!=j){int a=0,b=0;for(int u=0;u<=d[i];++u){
while(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;while(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}int l=0,h=0;for(int i=0;i<=m;++i){while(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
while(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
double g=max(1,cur.g);co=g*invB;auto cost=[&](int u,int v){return E[u][v].g-.000002*g*E[u][v].e;};
for(int v=1;v<=n;++v){double base=cost(x[ch[v]][r[v]-1],v);for(int u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
for(int u=0;u<=n;++u)for(int k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=double;using I2 [[gnu::vector_size(16)]]=long long;
inline D2 load(const double *p){D2 v;memcpy(&v,p,16);return v;}
inline I2 readTag(const ll *p){I2 v;memcpy(&v,p,16);return v;}
inline void store(void *p,const auto &v){memcpy(p,&v,16);}inline D2 mx(D2 x,D2 y){return x>y?x:y;}
double solve(int rad,Plan& out,double end){states=rows=used=why=0;if(!Cup::cover(false)||Cup::q>4){why=2;return neg;}
setup(rad);int K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
double *buf=arena.buf.get();int *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
int v[4]={},step[]={0,0,C,1};for(int &u=v[1];u<A;++u)
for(int v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
for(int v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;return neg;}v[3]=v3;int h=u+v2+v3;int l=L[h],p=H[h],id=v2*C+v3;
for(int i=1;i<4;++i){int j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)continue;if(states+p-l+1>cap){why=3;return neg;}addr[u*B*C+id]=states-l;Byte *path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));double *dst=buf+id*K;
int last[]={0,x[1][u],x[2][v2],x[3][v3]};for(int i=1;i<4;++i){double *row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;continue;}int j=v2-(i==2),k=v3-(i==3);
if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);continue;}int ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);continue;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);int y=last[i];double f=0;
for(int c=1;c<i;++c)f+=fee(c,v[c],y);double d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];
double *src=dst-step[i]*K;int k0=ll;for(;k0<rr;k0+=2){int k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(int k=k0;k<=rr;++k){
double e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;double p0=max(e0,e1),p1=max(e2,e3);
int t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];for(int k=l+1;k<=p;++k){
double e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
double p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}double best=neg;int h=-1;
for(int i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;return neg;}
for(int i=0;i<4;++i)v[i]=d[i];out=cur;for(int t=n;t;--t){int where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
double g=max(1,cur.g),real=out.g-cur.g-co*(out.c-cur.c)-g*.000002*(out.e-cur.e);return real;}}namespace Loom {
int radius=8,passes,wins,all;double spent,saved;bool small(){int stack[4],c=0;for(int i=1;i<=n;++i){
int x=best.a[i],j=0;for(;j<c;++j){int z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)break;}if(j==c){if(c==4)return false;
stack[c++]=x;}}return true;}void run(double end){double start=cpu();if(start+.01>=end||!small())return;cur=best;
if(!Cup::cover(false))return;int states=1;for(int i=0;i<Cup::q;++i)states*=Cup::size[i]+1;
int rad=states<(end-start)*25.e6?n:min(n,radius);int miss=0;for(int i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;
double gain=solve(rad,out,end-.003);if(why)break;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.value()>bestVal+1.e-13){double old=bestVal;cur=out;retain();++wins;miss=0;
saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)break;rad=min(n,rad*2);++miss;}}
spent=cpu()-start;}}namespace DimerEngine {
using Bits=bitset<N>;
double value(ll c,int g,int r){return (g==0&&n>1?-60.:log((double)max(1,g)))-c*invB-.000002*r;}
bool verified(Plan& p){
 Bits used;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||used[x]||V[x].l>i||V[x].r<i||(anc[x]&~used).any())return false;used.set(x);}
 return p.c<=B;
}
}
namespace PairIsland {
constexpr int M=10,T=1<<M;
struct Part{int a,b,o,p,start,l,r;};
struct Item{ll c;int g,r,from;};
struct Trail{int from,v;};
struct Data{
 int m=0,L[M],R[M],need[M],touch[M];Part q[M];Edge gain[M][M];
 ll fixedFee,unary[M][M];int restG,restR,floorG[M+1];
 ll O[T],P[T],floorC[T],allP;
 int allowed[M],mask[M+1];
};
int scopes,finished,dpSlots,trans,dropped,won,caps;double paid,peak;
bool shape(Data&d,const Plan&a,const vector<int>&places,int span){
 const int m=d.m=places.size();if(m<2||m>M)return false;
 int owners[N],rank[N],prefO[N]={},prefP[N]={};fill(owners,owners+N,-1);
 for(int i=0;i<m;++i){
    int t=places[i];if(t<1||t+span-1>n||(i&&places[i-1]+span>t))return false;
    int x=a.a[t],y=a.a[t+span-1];owners[x]=owners[y]=i;
    d.q[i]={x,y,V[x].o+(span>1?V[y].o:0),V[x].p+(span>1?V[y].p:0),t,max(V[x].l,V[y].l-span+1),min(V[x].r,V[y].r-span+1)};
    d.touch[i]=i&&places[i-1]+span==t;
 }
 for(int j=1;j<=n;++j){int z=a.a[j];rank[z]=j;bool fixed=owners[z]<0;
    prefO[j]=prefO[j-1]+(fixed?V[z].o:0);prefP[j]=prefP[j-1]+(fixed?V[z].p:0);
 }
 d.fixedFee=a.c;d.restG=a.g;d.restR=a.e;d.allP=0;
 for(int x=0;x<m;++x){
    auto&u=d.q[x];int l=u.l,r=u.r,req=0;
    for(int z=1;z<=n;++z)if(owners[z]<0){
       if(anc[u.a][z]||anc[u.b][z])l=max(l,rank[z]+1);
       if(desc[u.a][z]||desc[u.b][z])r=min(r,rank[z]-span);
    }else if(owners[z]!=x&&(anc[u.a][z]||anc[u.b][z]))req|=1<<owners[z];
    d.need[x]=req;d.L[x]=l;d.R[x]=r;d.allP+=u.p;
    for(int k=0;k<m;++k){
       const int t=places[k];d.unary[k][x]=ll(prefO[t-1])*u.p+ll(prefP[n]-prefP[t+span-1])*u.o;
       d.gain[k][x]={0,0};
       if(!d.touch[k])d.gain[k][x]=d.gain[k][x]+E[a.a[t-1]][u.a];
       if(k+1==m||!d.touch[k+1])d.gain[k][x]=d.gain[k][x]+E[u.b][a.a[t+span]];
       if(l<=t&&t<=r)d.allowed[k]|=1<<x;
    }
    d.fixedFee-=d.unary[x][x];d.restG-=d.gain[x][x].g;d.restR-=d.gain[x][x].e;
    if(d.touch[x]){auto e=E[d.q[x-1].b][u.a];d.restG-=e.g;d.restR-=e.e;}
    for(int y=0;y<x;++y)d.fixedFee-=ll(d.q[y].o)*u.p;
 }
 d.O[0]=d.P[0]=d.floorC[0]=0;const int ALL=(1<<m)-1;
 for(int mask=1;mask<=ALL;++mask){
    int x=__builtin_ctz((unsigned)mask),k=mask^(1<<x);auto&u=d.q[x];
    d.O[mask]=d.O[k]+u.o;d.P[mask]=d.P[k]+u.p;d.floorC[mask]=d.floorC[k];
    for(int v=k;v;v&=v-1){const auto&y=d.q[__builtin_ctz((unsigned)v)];d.floorC[mask]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
 }
 return d.fixedFee>=0&&d.restG>=0&&d.restR>=0;
}
bool dominates(const Item&a,const Item&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool add(vector<Item>&v,Item a,int cap){
 for(const auto&b:v)if(dominates(b,a)){++dropped;return false;}
 size_t n=0;for(const auto&b:v)if(!dominates(a,b))v[n++]=b;v.resize(n);
 if(cap>0&&n>=size_t(cap)){
   auto key=[](const Item&q)->double{return .000015*q.g-.000002*q.r-q.c*invB;};
   auto it=min_element(v.begin(),v.end(),[&](auto x,auto y){return key(x)<key(y);});
   if(key(*it)>=key(a)){++caps;return false;}*it=v.back();v.pop_back();++caps;
 }
 return true;
}
bool solve(Plan&out,const Plan&a,const vector<int>&places,double end,int cap,int span=2){
 const double start=cpu();if(end-start<.003)return false;
 Data d{};if(!shape(d,a,places,span))return false;++scopes;
 const int m=d.m,ALL=(1<<m)-1;vector<vector<Item>> h((1<<m)*m);
 vector<Trail> trail{{0,-1}};trail.reserve(4096);
 double base=a.value(),best=base;int answer=0;Item chosen{};
 auto push=[&](int mask,int x,Item q){
   if(mask==ALL){double score=DimerEngine::value(q.c,q.g,q.r);if(score<=best+1.e-13)return;
      best=score;answer=trail.size();trail.push_back({q.from,x});chosen=q;
   }else{
      auto&cell=h[mask*m+x];if(!add(cell,q,cap))return;
      trail.push_back({q.from,x});q.from=int(trail.size())-1;cell.push_back(q);
   }
 };
 ll least[M][M+1]={};
 for(int j=0;j<m;++j){
   least[j][m]=1LL<<55;for(int k=m-1;k>=0;--k)least[j][k]=(d.allowed[k]&(1<<j))?min(d.unary[k][j],least[j][k+1]):least[j][k+1];
 }
 auto extend=[&](int mask,int k,int y,int x,int rem,Item v){
   auto e=d.gain[k][x];if(k&&d.touch[k])e=e+E[d.q[y].b][d.q[x].a];
   v.c+=d.unary[k][x]+d.O[mask]*d.q[x].p;v.g+=e.g;v.r+=e.e;
   ll lower=d.floorC[rem]+(d.O[mask]+d.q[x].o)*d.P[rem];
   for(int d0=rem;d0;d0&=d0-1){lower+=least[__builtin_ctz((unsigned)d0)][k+1];if(v.c+lower>B)return;}
   if(v.c+lower<=B){++trans;push(ALL^rem,x,v);}
 };
 for(int x=0;x<m;++x)if((d.allowed[0]&(1<<x))&&!d.need[x])extend(0,0,0,x,ALL^(1<<x),{d.fixedFee,d.restG,d.restR,0});
 bool worked=true;
 for(int mask=1;mask<ALL;++mask){
   if(cpu()>=end||trail.size()>195000){worked=false;break;}
   int left=d.allowed[__builtin_popcount((unsigned)mask)]&~mask,k=__builtin_popcount((unsigned)mask);if(!left)continue;
   ++dpSlots;
   for(int i=left;i;i&=i-1){
      int x=__builtin_ctz((unsigned)i);if(d.need[x]&~mask)continue;
      const int rem=ALL^(mask|(1<<x));
      for(int b=mask;b;b&=b-1){
        int y=__builtin_ctz((unsigned)b);
        for(auto v:h[mask*m+y])extend(mask,k,y,x,rem,v);
      }
   }
 }
 finished+=worked;paid+=cpu()-start;
 if(!answer)return false;
 out=a;
 for(int i=m-1;i>=0;--i){if(!answer)return false;const auto z=trail[answer];const auto q=d.q[z.v];out.a[places[i]]=q.a;if(span>1)out.a[places[i]+1]=q.b;answer=z.from;}
 out.assess();if(answer||out.c!=chosen.c||out.g!=chosen.g||out.e!=chosen.r||!DimerEngine::verified(out))return false;
 ++won;peak=max(peak,best-base);return true;
}
}
namespace CycleWeir {
constexpr int Jump=11;
struct Arc{int to;float merit;};
struct Beam{int n;int a[9];double v;};
struct SetMark{vector<int> at;double merit;};
int calls,readiness,expanded,cycles,newSets,tried,adopted;double paid,peak;
double value(double G,ll fee,const Edge&e){return e.g-G*(invB*fee+.000002*e.e);}
vector<SetMark> choose(const Plan&a,int flavor,double stop){
 const double G=max(1,a.g),fund=flavor==0?.88:flavor==1?.23:1.41;
 int P[N]={},O[N]={};
 for(int k=1;k<=n;++k){int x=a.a[k];P[k]=P[k-1]+V[x].p;O[k]=O[k-1]+V[x].o;}
 vector<pair<float,int>> high;
 array<vector<Arc>,N> adj;
 auto cross=[&](int i,int j){
    const int x=a.a[i],y=a.a[j];ll o=O[j-1],p=P[n]-P[j];
    if(i<j)o-=V[x].o;else p-=V[x].p;
    ll actual=ll(O[i-1])*V[x].p+ll(P[n]-P[i])*V[x].o;
    return o*V[x].p+p*V[x].o-actual;
 };
 for(int i=1;i<=n;++i){
    if(!(i&7)&&cpu()>=stop)break;
    const int x=a.a[i];const auto old=E[a.a[i-1]][x]+E[x][a.a[i+1]];
    vector<Arc> v;
    for(int j=V[x].l;j<=V[x].r;++j)if(abs(i-j)>1){
       const int l=a.a[j-1],r=a.a[j+1],y=a.a[j];
       const bool a0=l&&desc[x][l],b0=r&&anc[x][r];
       if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j)-14500.*(a0+b0);
       merit+=flavor==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
       if(merit>-45000.)v.push_back({j,float(merit)});
    }
    auto better=[](auto a,auto b){return a.merit>b.merit;};
    if(v.size()>Jump){nth_element(v.begin(),v.begin()+Jump,v.end(),better);v.resize(Jump);}
    if(!v.empty()){sort(v.begin(),v.end(),better);high.emplace_back(-v[0].merit,i);adj[i]=move(v);}
 }
 int focus=min(27,int(high.size()));if(int(high.size())>focus)nth_element(high.begin(),high.begin()+focus,high.end());high.resize(focus);sort(high.begin(),high.end());
 vector<SetMark> out,old;
 auto add=[&](const Beam&b,double score){
    vector<int> at(b.a,b.a+b.n);sort(at.begin(),at.end());score+=480.*b.n;
    for(auto&u:old)if(u.at==at){u.merit=max(u.merit,score);return;}
    old.push_back({move(at),score});
 };
 auto cmp=[](auto a,auto b){return a.v>b.v;};
 for(auto [_,u]:high)if(cpu()<stop){
    vector<Beam> now{{1,{u},0.}},next;float safe=-95000.f;
    for(int d=1;d<=7&&!now.empty()&&cpu()<stop;++d){
       next.clear();
       for(const auto& b:now)for(auto [j,merit]:adj[b.a[d-1]]){
          if(j==u&&d>=3){++cycles;add(b,b.v+merit);continue;}
          if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+merit<safe)continue;
          Beam v=b;v.a[d]=j;v.n=d+1;v.v+=merit;next.push_back(v);++expanded;
       }
       if(next.size()>11){nth_element(next.begin(),next.begin()+11,next.end(),cmp);next.resize(11);}
       now.swap(next);
    }
 }
 auto rank=[](const auto&a,const auto&b){return a.merit>b.merit;};
 sort(old.begin(),old.end(),rank);const int top=min<int>(17,old.size());
 newSets+=old.size();
 for(int i=0;i<top;++i){
    if(cpu()>=stop)break;
    if(i<8)out.push_back(old[i]);
    for(int j=i+1;j<top;++j){
       vector<int> v;set_union(old[i].at.begin(),old[i].at.end(),old[j].at.begin(),old[j].at.end(),back_inserter(v));
       if(v.size()<5||v.size()>PairIsland::M||v==old[i].at||v==old[j].at)continue;
       bool dup=false;for(const auto& z:out)if(z.at==v){dup=true;break;}
       if(!dup)out.push_back({move(v),.56*(old[i].merit+old[j].merit)+2500.});
       if(out.size()>=27)break;
    }
    if(out.size()>=27)break;
 }
 sort(out.begin(),out.end(),rank);return out;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 const double start=cpu();if(n<31||end-start<.025)return false;
 ++calls;auto groups=choose(a,flavor,min(end-.010,start+.047));if(groups.empty())return false;++readiness;
 Plan best=a;bool good=false;int k=0;
 for(auto& [v,r]:groups){
   if(cpu()+.004>=end||k>=10)break;++k;++tried;
   Plan p;if(PairIsland::solve(p,a,v,min(end,cpu()+.018),19,1)&&p.value()>best.value()+1.e-13){
      best=p;good=true;++adopted;
   }
 }
 paid+=cpu()-start;
 if(!good)return false;
 out=best;peak=max(peak,best.value()-a.value());return true;
}
}
namespace SeamBlocks {
constexpr int Max=6;
struct Swap{int i=0,j=0,k=0,deltaO=0,deltaP=0;ll cost=0;Edge g{};double rank=-1e90;};
struct Bag{Swap a[Max];int n=0;};
int polls,finished,winners,taken,proofPairs,overPair,peak,moved;
long long tried,links,rej;
double gain,paid;
void include(Bag& b,Swap x){
 int k=min(b.n,Max-1);if(b.n==Max&&x.rank<=b.a[k].rank)return;
 while(k&&x.rank>b.a[k-1].rank)b.a[k]=b.a[k-1],--k;
 b.a[k]=x;b.n=min(Max,b.n+1);
}
Edge left(const Plan&a,int i,int j){return E[a.a[i-1]][a.a[j]]-E[a.a[i-1]][a.a[i]];}
Edge right(const Plan&a,int i,int j,int w){return E[a.a[j+w-1]][a.a[i+w]]-E[a.a[i+w-1]][a.a[i+w]];}
Swap changes(const Plan&a,const ll*O,const ll*P,int i,int j,int w){
 ll q=O[i+w-1]-O[i-1],r=O[j+w-1]-O[j-1],p=P[i+w-1]-P[i-1],s=P[j+w-1]-P[j-1];
 ll fee=(r-q)*(P[j-1]-P[i+w-1])+(p-s)*(O[j-1]-O[i+w-1])+r*p-q*s;
 Edge e=left(a,i,j)+right(a,i,j,w)+left(a,j,i)+right(a,j,i,w);
 return {i,j,w,int(r-q),int(s-p),fee,e};
}
bool collide(Swap a,Swap b){
 for(int i:{a.i,a.j})for(int j:{b.i,b.j})if(i<j+b.k&&j<i+a.k)return true;
 return false;
}
pair<ll,Edge> mixed(const Plan&a,Swap x,Swap y){
 ll c=x.cost+y.cost;Edge e=x.g+y.g;int L[2]={x.i,x.j},R[2]={y.i,y.j};
 auto edge=[&](int a0,int a1,int b0,int b1){return E[a.a[a1]][a.a[b1]]-E[a.a[a1]][a.a[b0]]
                                                -E[a.a[a0]][a.a[b1]]+E[a.a[a0]][a.a[b0]];};
 for(int p=0;p<2;++p)for(int q=0;q<2;++q){
    const int i=L[p],j=R[q],sign=(p==q?1:-1);
    if(i<j){
       c+=ll(sign*x.deltaO)*y.deltaP;
       if(i+x.k==j)e=e+edge(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]);
    }else{
       c+=ll(sign*y.deltaO)*x.deltaP;
       if(j+y.k==i)e=e+edge(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]);
    }
 }
 return {c,e};
}
double merit(ll t,int g,int r){return (g?log(double(g)):-60.)-t*invB-.000002*r;}
bool run(Plan&out,const Plan&a,double stop){
 if(n<24||cpu()+.009>=stop)return false;
 ++polls;const double t=cpu(),until=t+.70*(stop-t),mass=max(1,a.g),rho=.000002*mass,pay=mass*invB;
 auto L=make_unique<array<array<Bag,2>,N>>(),R=make_unique<array<array<Bag,2>,N>>();
 ll O[N]{},P[N]{};
 for(int i=1;i<=n;++i){O[i]=O[i-1]+V[a.a[i]].o;P[i]=P[i-1]+V[a.a[i]].p;}
 auto quality=[&](Edge e){return e.g-rho*e.e;};
 for(int w:{7,1,13,3,21,5,34,9}){
    if(w*2+1>n||cpu()>=until)continue;
    int l[N],r[N];bitset<N> members[N],pred[N];
    for(int i=1;i+w-1<=n;++i){
       l[i]=1;r[i]=n-w+1;
       for(int j=0;j<w;++j){
          int x=a.a[i+j];l[i]=max(l[i],V[x].l-j);r[i]=min(r[i],V[x].r-j);
          members[i].set(x);pred[i]|=anc[x];
       }
    }
    for(int i=1;i+w*2<=n;++i){
       if((i&7)==0&&cpu()>=until)break;
       int z=w>=5?1:0;
       for(int j=max(i+w+1,l[i]);j<=r[i];++j){
          if(i<l[j]||i>r[j]||(pred[j]&members[i]).any())continue;
          ++tried;
          Swap q=changes(a,O,P,i,j,w);
          double v=quality(q.g)-pay*q.cost;
          q.rank=v-quality(left(a,i,j));include((*L)[i][z],q);
          q.rank=v-quality(left(a,j,i));include((*L)[j][z],q);
          q.rank=v-quality(right(a,i,j,w));include((*R)[i+w-1][z],q);
          q.rank=v-quality(right(a,j,i,w));include((*R)[j+w-1][z],q);
       }
    }
 }
 double old=a.value(),best=old+1.e-13;bool won=false;
 for(int k=1;k<n;++k){
    if((k&7)==0&&cpu()+.0007>=stop)break;
    for(auto& a0:(*R)[k])for(auto& a1:(*L)[k+1])for(int i=0;i<a0.n;++i)for(int j=0;j<a1.n;++j){
       Swap x=a0.a[i],y=a1.a[j];
       if(collide(x,y))continue;
       ++links;
       auto [fee,e]=mixed(a,x,y);const ll c=a.c+fee;
       if(c>B)continue;
       const bool m0=a.c+x.cost>B||merit(a.c+x.cost,a.g+x.g.g,a.e+x.g.e)<old+1.e-13;
       const bool m1=a.c+y.cost>B||merit(a.c+y.cost,a.g+y.g.g,a.e+y.g.e)<old+1.e-13;
       if(!m0&&!m1)continue;
       const double v=merit(c,a.g+e.g,a.e+e.e);if(v<=best)continue;
       Plan q=a;auto tack=[&](Swap z){for(int i=0;i<z.k;++i)swap(q.a[z.i+i],q.a[z.j+i]);};
       tack(x);tack(y);q.assess();
       if(q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;continue;}
       bitset<N> seen;bool valid=true;
       for(int i=1;i<=n;++i){
          int x=q.a[i];if(V[x].l>i||V[x].r<i||(anc[x]&~seen).any()){valid=false;break;}seen.set(x);
       }
       if(!valid)continue;
       const int width=max(x.k,y.k);peak=max(peak,width);
       moved=max(moved,2*(x.k+y.k));proofPairs+=m0&&m1;
       overPair+=a.c+x.cost>B||a.c+y.cost>B;
       best=v;out=q;won=true;
    }
 }
 ++finished;
 if(won){++winners;gain=max(gain,best-old);}
 paid+=cpu()-t;return won;
}
}

namespace TrailOnline{
// The original kernel owns the elapsed time/RNG, incumbent and legality fallback.
trailhist::Collector<12> bank;
bool active=false,did=false,forked=false;Plan archival;int arm=0,qual=0,mark=0;double shield=0;bool trace=false;uint64_t key=0x9e3779b97f4a7c15ull;
std::unique_ptr<tb::Graph> graph;
void init(){
 const char*s=getenv("TB_ARM");arm=s?atoi(s):2;trace=getenv("TB_TRACE")!=nullptr;
 active=arm==1||arm==2||arm==3;
 if(const char*q=getenv("TB_RNG")){char*z=nullptr;unsigned long long a=strtoull(q,&z,10);if(z!=q&&!*z&&a)seed=a;}
}
void collect(double progress,int changed,double score,double record,const Plan&keep){
 if(active&&!did&&!bank.n)bank.init(n);
 if(active&&!did&&progress>.06&&changed&&score<record-1.e-13&&bestVal==record&&++qual%11==0&&bank.step<320)bank.observe(best.a,keep.a);
}
std::unique_ptr<tb::Graph> copygraph(){
 auto g=std::make_unique<tb::Graph>();g->n=n;g->m=m;g->Q=Q;g->C0=Cbase;g->B=B;
 g->j.resize(n+1);g->e.resize((n+1)*(n+1));
 for(int x=1;x<=n;x++){auto&y=g->j[x];y.o=V[x].o;y.p=V[x].p;y.l=V[x].l;y.r=V[x].r;y.pre=V[x].pre;y.suc=V[x].suc;
  for(int v=1;v<=n;v++){auto&e=g->e[x*(n+1)+v];e.s=E[x][v].g;e.r=E[x][v].e;}}
 g->close();return g;
}
double raw(const Plan&p){double den=Q+100000.*(n-1);return 100.*(den?p.g/den:1.)*exp(-p.c*invB-.000002*p.e);}
void merge(){if(forked&&archival.value()>bestVal){best=archival;bestVal=best.value();}}
void consider(double progress,double end){
 if(trace&&mark<5){static double at[]={.38,.53,.68,.83,.96};if(progress>=at[mark]){fprintf(stderr,"TB_TRACE stage %d cpu %.6f best %.10f cur %.10f\n",mark,cpu(),raw(best),raw(cur));++mark;}}
 if(!active||did||progress<.403||n<8||!feasible)return;
 did=true;double st=cpu(),stop=std::min(end-.12,st+.185);if(st+.02>stop||!bank.step)return;
 int ns=0,nt=0,nv=0,kn=0,source=0;Plan chosen;double cv=-1e100,ray0=raw(best);double spentmax=0.;
 if(!graph)graph=copygraph();auto &d=*graph;std::vector<int>w(best.a,best.a+n+1);
 try{
 tb::Root r(d,w);tb::PriceTable pt(d,r,true,stop);auto ss=tb::seedPool(pt,bank,32);tb::Maker mk(pt,bank);
 for(const auto&s:ss){if(cpu()+.002>=stop)break;bool context=(ns++%3==1);auto a=mk.place(s,context);if(!a.possible)continue;
  mk.grow(a,5,arm==3?2:0,key+ns*5489531ull,stop-.001);if(a.expired||cpu()>=stop)break;
  tb::Fiber f(d,r,a.atoms);auto z=f.solve(pt.alpha,1.,stop);nt+=z.st.terminal;if(!z.met.legal||z.word==w)continue;++nv;
  Plan cand{};for(int j=1;j<=n;j++)cand.a[j]=z.word[j];cand.assess();
  const double value=cand.value();if(cand.c<=B&&value>cv){cv=value;chosen=cand;kn=s.known;source=ns;}
 }
 }catch(const tb::PriceTimeout&){}
 double gen=cpu()-st;shield=0; // Usual strong-kernel restart policy; a forced branch has its own incumbent (archive is output-only).
 bool apply=(arm==2||arm==3)&&nv;
 if(apply){archival=best;forked=true;best=cur=chosen;bestVal=chosen.value();retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
 if(trace)fprintf(stderr,"TB_GEN samples %u seed %d terminal %d legal %d chosen %d known %d adopted %d delta %.10f paid %.6f shield %.6f\n",unsigned(bank.step),ns,nt,nv,source,kn,apply,nv?raw(chosen)-ray0:0.,gen,shield);
}
}

void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();
for(int i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
double start=cpu(),blockT=heat*edgeScale;for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
int accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;double now=start;while(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)return;
double progress=(now-start)/(end-start);TrailOnline::consider(progress,end);static bool weave=false;
 if(!weave&&progress>.38&&n>=39&&end-now>.27){
   weave=true;Plan q;
   if(CycleWeir::run(q,best,0,min(end-.084,now+.164))&&q.value()>bestVal+1.e-13){
     cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 static bool paired=false;
 if(!paired&&progress>.60&&n>=31&&end-now>.29){
    paired=true;Plan q;bool got=SeamBlocks::run(q,best,min(end-.14,now+.107));
#ifndef SEAM_BLOCKS_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++SeamBlocks::taken;reset();
       for(int k=0;k<=n;++k)oldW[cur.a[k]]=W[cur.a[k]][cur.a[k+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
Plan current=cur;double old=bestVal;Loom::run(end);Flux::final(end);cur=bestVal>old+1e-12?best:current;reset();
for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)return;
progress=(now-start)/(end-start);}Repair r{};r.pivot=pick(n+1);int tour=(ctrl&2)?pick(tourMax):3;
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
TrailOnline::collect(progress,changed,kbest,record,keep);book.undo();if(Learn::count)Learn::finish(Learn::count>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;
cur=origin;}if((ctrl&1)&&attempt>=cperiod){double target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-double(accepted)/attempt)),.004*edgeScale,tmax*edgeScale);accepted=attempt=0;}
if((ctrl&8)&&now>=TrailOnline::shield&&cur.value()<bestVal-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
else rebuild(lo+1,hi);for(int i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}Learn::sync();}}namespace Fray {
using namespace Flux;int task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;
Mask by[N];struct Pick{ll value;U hash;int parent,k;} choices[CAP*2];int cutoff(int t,const Mask& rest){int d=t-1;
for(;;){int b=first[t][d],unselected=0;for(int i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
int count=t-1-(b-slack[b])+unselected;if(count==slack[b])return b;if(count<0||count>=d)return 0;d=count;}}
bool solve(double end,int cap,bool backwards,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};int rank[N],l[N],o[N],p[N],freq[N]={};for(int i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](int x,int y){
int z=o[x]*p[y]-o[y]*p[x];return z?z<0:x<y;});for(int i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(int i=1;i<=n;++i){int x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(int(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}for(int i=1;i<=n;++i){int x=task[i];must[i]=0;
for(int j=1;j<i;++j){int y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];const auto& prev=backwards?V[x].suc:V[x].pre;
if(prev.empty())root.ready.set(i);for(int y:prev){
int j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
for(int j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)return false;
for(int t=n;t;--t)for(int d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(int j=0;j<=n/8;++j)for(int k=1;k<256;++k){int i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
int count=1,sz=8;while(sz<8*cap)sz*=2;live[0].dc=low;for(int t=1;t<=n;++t){if(cpu()>=end)return false;
int num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(int));auto prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](const Pick& a,const Pick& b){
return a.value==b.value?a.hash<b.hash:a.value<b.value;});worst=choices[cap].value;num=cap;memset(ht,0,sz*sizeof(int));
for(int j=0;j<num;++j){int u=choices[j].hash&(sz-1);while(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(int g=0;g<count;++g){
if(!(g&63)&&cpu()>=end)return false;auto& z=active[g];int b=cutoff(t,z.rest);++states;for(int i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];while(mask){int k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;
U a=before(z,k);ll extra=ll(int(op[k]))*int(a>>32)-ll(int(a))*int(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)continue;U hash=z.hash^token[k];int u=hash&(sz-1);while(ht[u]){
auto& old=choices[ht[u]-1];if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,sizeof x))break;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;choices[num-1]={v,hash,g,k};}
else if(v<choices[ht[u]-1].value)choices[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)return false;
if(num>cap)prune();count=num;for(int j=0;j<num;++j){auto u=choices[j];int k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.value;
auto& y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);for(int d=0;d<cnt[k];++d){
int v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}for(int d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=cur;for(int i=n,h=0;i;--i){int z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)return false;bool seen[N]={};for(int i=1;i<=n;++i){
int x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)return false;for(int y:V[x].pre)if(!seen[y])return false;
seen[x]=true;}cur=q;retain();return true;}void find(double end){for(int cap:{128,1024,4096})for(int r=0;r<2;++r){
if(feasible||cpu()>=end)return;solve(end,cap,r,cap==128?cheap.c:B);}}}namespace Peel {using namespace Flux;
bool pilot(const vector<int>& p,int*before,int*after,double end,Plan&res){constexpr int Q=11;
int n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using namespace Cup;for(int i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
for(int j=i+1;j<=n0;j++)if(desc[cheap.a[p[i-1]]][cheap.a[p[j-1]]])target[i][degree[i]++]=j;}
for(int i=n0;i;--i)++stamp,augment(i);for(int i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
for(int i=1;i<=n0;i++)if(!owner[i]){if(q==Q)return false;for(int j=i;j;j=nxt[j]){int y=cheap.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}int first[N]={},low[N],high[N];for(int k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
int x=cheap.a[p[k]];low[x]=0;high[x]=n0-1;while(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
while(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)return false;int m=band[n0-1],D=0,off[Q][Q];
for(int i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))return false;prod*=l[i]+1;
for(int j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(int k:p)for(int y=0;y<l[i];y++)if(anc[cheap.a[k]][a[i][y]])need0[cheap.a[k]][i]=y+1;}const ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)return false;int base[Q],span=0;
for(int i=0;i<q;i++)base[i]=span,span+=l[i]+1;vector<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());
ll tilt[N]={};auto pos=[&](int b,int i,int s,int j){return ((b*span+base[i]+s)*q+j);};
auto step=[&](int k,int i,int s,int j,int t){int y=a[i][s];auto&x=V[y];
bool fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
return 4000000000LL*fail+ll(o[i][s]+before[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(int b=0;b<m;b++){
int v=slot[b];int gp=after[v]-after[v+1],go=before[v+1]-before[v];for(int i=0;i<q;i++){ll x=0;for(int z=1;z<=l[i];z++){
auto& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;for(int j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}int rounds=m?20:0;
for(int it=0;it<=rounds;it++){fill(d.begin(),d.end(),INF);fill(f.begin(),f.end(),INF);fill(mu.begin(),mu.end(),INF);
for(int i=1;i<q;i++)for(int j=0;j<i;j++){int w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(int b=m;b>=0;b--)for(int s=l[i];s>=0;s--)for(int t=l[j];t>=0;t--){int r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)for(int b=0;b<m;b++)for(int s=0;s<=l[i];s++)for(int t=0;t<=l[j];t++){
int r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=end)return false;}for(int b=m-1;b>=0;b--){int lim=slot[b]+1;
vector<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);for(int i=0;i<q;i++)for(int s=0;s<=l[i];s++){
for(int j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}int W=lim+1;pref[0]=suf[q*W]=0;
for(int k=0;k<q;k++)for(int y=0;y<=lim;y++){int a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)for(int s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)for(int s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)continue;
for(int i=0;i<q;i++)for(int s=0;s<=l[i];s++){ll h=INF;
for(int v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)continue;ll avg=h+u[base[i]+s]-pref[q*W+lim];
for(int j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];for(int j=0;j<q;j++)if(i!=j){
int k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))return false;}}}}
vector<ll>().swap(f);vector<ll>().swap(d);vector<ll>cal((n0+1)*D);for(int i=1;i<q;i++)for(int j=0;j<i;j++){
int w=l[j]+1,h=off[i][j];for(int k=n0-1;k>=0;k--){int b=band[k],hole=slot[b]==k&&b<m;
for(int s=l[i];s>=0;s--)for(int t=l[j];t>=0;t--){int r=h+D*k+s*w+t;auto get=[&](int x,int y){
return cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=end)return false;}struct Item{ll paid;U key;int last,parent;};vector<Item> row={{0,0,0,-1}};
int ht=min(n0+2,19);vector<int>index(1<<ht);vector<pair<ll,int>> heap={{0,0}};int num=0;while(!heap.empty()){
pop_heap(heap.begin(),heap.end());auto [f,g]=heap.back();heap.pop_back();if(row[g].last<0)continue;
row[g].last=~row[g].last;if(!(++num&255)&&cpu()>=end)return false;Item cur=row[g];int x[Q],k=0,mass=0;
for(int i=0;i<q;i++)x[i]=cur.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=cheap;
while(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;return true;}for(int i=0;i<q;i++)if(x[i]<l[i]){
int y=a[i][x[i]];if(!cand[k].has(y))continue;bool ok=true;for(int j=0;j<q;j++)if(x[j]<need0[y][j])ok=false;
if(!ok)continue;U key=cur.key+weight[i];int h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
while(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=cur.paid+ll(mass+before[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.size()>=200000){return false;}
index[h]=row.size();row.push_back({1LL<<60,key,0,0});}int id=index[h];auto&u=row[id];if(u.last<0||u.paid<=fee)continue;
u={fee,key,y,g};int z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(int z=1;z<q;z++)for(int j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.size()>=450000)return false;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.end());}}return false;}
ll states,arcs;int parts,done;bool leaf(const vector<int>& p,double end){int m=p.size();if(m<=1)return true;
int rank[N],before[N],after[N],lo[N],hi[N];Mask all;for(int i=1;i<=n;++i)rank[cheap.a[i]]=i;
for(int i:p)all.set(cheap.a[i]);U hash=0,random=37499816439ULL;for(int j=0;j<m;++j){
int x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(int y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
for(int y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);
lo[x]=l;hi[x]=r;for(int t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}int o=0,w=0;
for(int i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;for(int i=1,t=0;i<=n;++i){int x=cheap.a[i];
if(all.has(x)){before[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,before,after,end,q))goto publish;{
Mask dom[N]={};for(int z:p){int y=cheap.a[z];for(int h:p){int x=cheap.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])continue;bool ok=true;
for(int a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=false;break;}if(!ok)continue;
int a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)continue;
for(int t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){int bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=end)return false;}
struct State{Mask rest;U h;int head;ll val;};vector<State> a,b;vector<unsigned> trace;
static int tab[1<<17];int start[N];a.assign(1,State{all,hash,0,0});trace.clear();for(int t=0;t<m;++t){
start[t]=trace.size();if(start[t]>12000000)return false;memset(tab,0,sizeof tab);b.clear();
for(int j=0;j<(int)a.size();++j){if(!(++states&63)&&cpu()>=end)return false;auto& u=a[j];Mask ready;
for(int z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];while(f){int y=z*64+__builtin_ctzll(f);f&=f-1;
if(!u.rest.intersects(need[y]))ready.set(y);}}for(int z=0;z<8;++z){U f=ready.a[z];while(f){
int y=z*64+__builtin_ctzll(f);f&=f-1;if(ready.intersects(dom[y]))continue;++arcs;
ll value=u.val+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.h^token[y];
int id=h&131071;while(tab[id]){auto& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))break;
id=(id+1)&131071;}if(!tab[id]){if(b.size()==65536)return false;b.push_back({rest,h,u.head+V[y].o,1LL<<61});
tab[id]=b.size();trace.push_back(0);}int k=tab[id]-1;if(value<b[k].val)b[k].val=value,trace[start[t]+k]=(j<<9)|y;}}}
if(b.empty())return false;a.swap(b);}q=cheap;
for(int i=m-1,k=0;i>=0;--i){unsigned h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();int seen[N]={};for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)return false;
for(int y:V[x].pre)if(!seen[y])return false;seen[x]=1;}if(q.c<cheap.c){cur=q;retain();}return true;}
void run(double end){vector<vector<int>> pending(1);for(int i=1;i<=n;++i)pending[0].push_back(i);
while(!pending.empty()&&cpu()<end){auto p=move(pending.back());pending.pop_back();int m=p.size(),a=0,b=0,best=0;
for(int i=0;i<m;++i){int lo=n,hi=0;for(int j=i;j<m;++j){auto& v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])break;if(j+1<m&&hi>=p[j+1])continue;int d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{
++parts;for(int j=0;j<m;++j)cand[j]={};done+=leaf(p,end);}}}}namespace Trim {int dropped=0;bool extra(int x,int y){
return V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){for(int x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](int y){return extra(x,y);});erase_if(V[x].pre,[&](int y){return extra(y,x);});}}}
namespace SP {
struct Block{int O,P;vector<int> v;};
int para,seri,recursed;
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
bool solve(const vector<int>& jobs,vector<Block>& out,double end){
 if(cpu()>=end)return false;
 ++recursed;if(jobs.size()==1){int x=jobs[0];out.push_back({V[x].o,V[x].p,{x}});return true;}
 bitset<N> mask;for(int x:jobs)mask.set(x);
 auto z=components(mask,true);bool parallel=z.size()>1;
 if(!parallel){
  z=components(mask,false);if(z.size()==1)return false;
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
bool make(Plan& q,double end){
 for(int x=1;x<=n;++x)if(V[x].l>1+(int)anc[x].count()||V[x].r<n-(int)desc[x].count())return false;
 vector<int> z(n);iota(z.begin(),z.end(),1);vector<Block> blocks;
 if(!solve(z,blocks,end))return false;
 int p=0,at[N]={};for(const auto& b:blocks)for(int x:b.v){at[x]=++p;q.a[p]=x;}
 if(p!=n)return false;
 for(int x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)return false;for(int y:V[x].suc)if(at[x]>=at[y])return false;}
 q.assess();return true;
}
void seed(){if(n<20)return;Plan z;if(make(z,cpu()+.014)&&z.c<=B){cur=z;retain();}}
}

int main(){read();TrailOnline::init();cheap.c=1LL<<62;construct(0.);if(n>1){for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(int i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible)SP::seed();if(!feasible){Density::compute();construct(0.,true);
if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);
if(!feasible)Fray::find(LIMIT*.68);}cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
if(feasible&&cpu()+.002<LIMIT){Trim::run();cur=best;reset();lists(Q+n*85000.);double fr=.09;
initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);}}TrailOnline::merge();auto& res=feasible?best:cheap;
#ifdef TRACE_CWEIR
fprintf(stderr,"SEAM_BLOCKS start %d raw %lld links %lld finish %d wins %d adoption %d twoBad %d loan %d size %d moved %d gain %.9f time %.8f\n",
 SeamBlocks::polls,SeamBlocks::tried,SeamBlocks::links,SeamBlocks::finished,SeamBlocks::winners,SeamBlocks::taken,
 SeamBlocks::proofPairs,SeamBlocks::overPair,SeamBlocks::peak,SeamBlocks::moved,SeamBlocks::gain,SeamBlocks::paid);
fprintf(stderr,"WEIR flows %d nonempty %d paths %d cycle %d newSet %d paidSet %d win %d completed %d arcs %d gain %.8f paid %.8f\n",CycleWeir::calls,CycleWeir::readiness,CycleWeir::expanded,CycleWeir::cycles,CycleWeir::newSets,CycleWeir::tried,CycleWeir::adopted,PairIsland::finished,PairIsland::trans,CycleWeir::peak,CycleWeir::paid);
#endif

for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
