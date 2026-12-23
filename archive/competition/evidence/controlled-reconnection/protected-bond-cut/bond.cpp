#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
#include <bitset>
#include <queue>
#include <cassert>
#include <set>
#include <map>
#include <tuple>
using namespace std;using ll=long long;constexpr int N=505;using BS=bitset<N>;
struct Flow{struct E{int v,back;ll cap;};vector<vector<E>> gr;int n,S,T;vector<int>lev,it;Flow(int n):gr(n+2),n(n),S(n),T(n+1),lev(n+2),it(n+2){}
 void edge(int u,int v,ll c){int a=gr[v].size(),b=gr[u].size();gr[u].push_back({v,a,c});gr[v].push_back({u,b,0});}
 bool bfs(){fill(lev.begin(),lev.end(),-1);vector<int>q={S};lev[S]=0;for(size_t j=0;j<q.size();j++)for(auto &e:gr[q[j]])if(e.cap&&lev[e.v]<0){lev[e.v]=lev[q[j]]+1;q.push_back(e.v);}return lev[T]>=0;}
 ll push(int u,ll b){if(u==T)return b;for(int&j=it[u];j<(int)gr[u].size();j++){auto&e=gr[u][j];if(e.cap&&lev[e.v]==lev[u]+1){ll z=push(e.v,min(b,e.cap));if(z){e.cap-=z;gr[e.v][e.back].cap+=z;return z;}}}return 0;}
 ll cut(ll cap){ll v=0;while(v<cap&&bfs()){fill(it.begin(),it.end(),0);while(v<cap){ll d=push(S,cap-v);if(!d)break;v+=d;}}return v;}
};
struct Res{bool ok=false;ll exterior=0,upper=0,actual=0;int broken=0,extbroken=0,start=-1,moved=0,iv=0,violW=0;Raw z;vector<int>a;};
struct Bcut{Graph g;int n;vector<int>a,rank;Raw base;BS anc[N],desc[N];ll price[N];
 Bcut(istream&f,istream&r):g(f),n(g.n),a(n),rank(n){for(int j=0;j<n;j++){r>>a[j];--a[j];rank[a[j]]=j;}base=g.literal(a);assert(base.ok);
  for(int x:a)for(int y:g.in[x])anc[x]|=anc[y],anc[x].set(y);for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(anc[x][y])desc[y].set(x);}
 void prices(int mode){for(int i=0;i+1<n;i++){int u=a[i],v=a[i+1];price[i]=mode?1+500000LL*g.G[u*n+v]+(g.Q+base.g)*(1000LL-g.R[u*n+v]):1;}}
 Res get(vector<int> w,int hint,bool datepin){
  Res r;BS m,le,ri;vector<int>pos(n,-1);for(int j=0;j<(int)w.size();j++){int x=w[j];if(m[x]||(desc[x]&m).any())return r;m.set(x);pos[x]=j;le|=anc[x];ri|=desc[x];}
  le&=~m;ri&=~m;if(datepin){for(int x=0;x<n;x++)if(!m[x]){if(g.hi[x]<hint)le.set(x);if(g.lo[x]>=hint+(int)w.size())ri.set(x);}}
  if((le&ri).any())return r;Flow d(n);ll scale=n+1,H=n+2;for(int j=0;j+1<n;j++)H+=price[j]*scale;
  for(int x=0;x<n;x++)if(!m[x]){if(le[x])d.edge(x,d.T,H);if(ri[x])d.edge(d.S,x,H);for(int y:g.out[x])if(!m[y])d.edge(x,y,H);if(rank[x]<hint)d.edge(x,d.T,1);else d.edge(d.S,x,1);}
  ll insideLoss=0;for(int j=0;j+1<n;j++){int x=a[j],y=a[j+1];if(!m[x]&&!m[y]){d.edge(x,y,price[j]*scale);d.edge(y,x,price[j]*scale);}else if(pos[x]<0||pos[y]!=pos[x]+1)insideLoss+=price[j];}
  ll flow=d.cut(H);if(flow>=H)return r;r.ok=true;r.exterior=flow/scale;r.upper=insideLoss+r.exterior;
  for(int x:a)if(!m[x]&&d.lev[x]<0)r.a.push_back(x);r.start=r.a.size();for(int x:w)r.a.push_back(x);for(int x:a)if(!m[x]&&d.lev[x]>=0)r.a.push_back(x);
  vector<int>rp(n);for(int j=0;j<n;j++)rp[r.a[j]]=j;r.z=g.literal(r.a);ll check=0;for(int x=0;x<n;x++){for(int y:g.out[x])assert(rp[x]<rp[y]);r.violW+=(rp[x]<g.lo[x]||rp[x]>g.hi[x]);r.moved+=rank[x]!=rp[x];}
  for(int j=0;j+1<n;j++){int x=a[j],y=a[j+1];if(rp[y]!=rp[x]+1){r.actual+=price[j];r.broken++;if(!m[x]&&!m[y]){r.extbroken++;check+=price[j];}}}
  assert(check==r.exterior&&r.actual<=r.upper);int ft[N]{};for(int x:r.a){int i=rank[x]+1,old=0;for(int j=i;j;j-=j&-j)old+=ft[j];for(int j=i;j<=n;j+=j&-j)ft[j]++;r.iv+=rp[x]-old;}
  return r;
 }
 vector<int> expanded(const vector<int>&w,int l,int r){
  int u=rank[w.front()],v=rank[w.back()];if(u<l||v+r>=n)return {};vector<int>z;for(int j=u-l;j<u;j++)z.push_back(a[j]);z.insert(z.end(),w.begin(),w.end());for(int j=v+1;j<=v+r;j++)z.push_back(a[j]);BS q;for(int x:z){if(q[x])return {};q.set(x);}return z;
 }
 void run(string dest){vector<tuple<ll,int,int>>cand;ll X=g.Q+base.g;auto val=[&](int x,int y)->ll{return x<0||y<0?0:500000LL*g.G[x*n+y]-X*g.R[x*n+y];};
  for(int u=0;u<n;u++)for(int v=0;v<n;v++){if(u==v||rank[v]==rank[u]+1||anc[u][v]||(desc[u]&anc[v]).any()||max(g.lo[u],g.lo[v]-1)>min(g.hi[u],g.hi[v]-1))continue;
   int i=rank[u],j=rank[v];ll quote=2*val(u,v)-val(u,i==n-1?-1:a[i+1])-val(j?a[j-1]:-1,v);cand.emplace_back(-quote,u,v);}
  sort(cand.begin(),cand.end());if(cand.size()>64)cand.resize(64);
  ofstream f(dest+".tsv"),wout(dest+".words");f<<setprecision(17)<<"idx\tu\tv\tweight\tleft\tright\thint\tdatepin\tavailable\tstart\tmoved\tflips\textbroken\tbroken\textprice\tupper\tactualprice\tdate_failures\tbudget_ok\tC\tG\tR\troot\tscore\n";
  int ct=0;for(auto [neg,u,v]:cand){ct++;for(auto [el,er]:vector<pair<int,int>>{{0,0},{1,0},{0,1},{1,1},{4,0},{0,4},{4,4}}){auto w=expanded({u,v},el,er);if(w.empty())continue;set<int>hints;for(int x:{rank[u],rank[v]-1,(rank[u]+rank[v]-1)/2})hints.insert(clamp(x-el,0,n-int(w.size())));
   for(int mode:{0,1}){prices(mode);for(int hint:hints)for(bool dp:{false,true}){auto r=get(w,hint,dp);auto score=r.ok&&r.z.ok&&r.z.c<=g.B?g.score(r.z):-1;f<<ct<<'\t'<<u+1<<'\t'<<v+1<<'\t'<<mode<<'\t'<<el<<'\t'<<er<<'\t'<<hint<<'\t'<<dp<<'\t'<<r.ok<<'\t'<<r.start<<'\t'<<r.moved<<'\t'<<r.iv<<'\t'<<r.extbroken<<'\t'<<r.broken<<'\t'<<r.exterior<<'\t'<<r.upper<<'\t'<<r.actual<<'\t'<<r.violW<<'\t'<<(r.ok&&r.z.c<=g.B)<<'\t'<<r.z.c<<'\t'<<r.z.g<<'\t'<<r.z.r<<'\t'<<g.score(base)<<'\t'<<score<<'\n';
    if(score>0){wout<<ct<<' '<<mode<<' '<<el<<' '<<er<<' '<<hint<<' '<<dp;for(int x:r.a)wout<<' '<<x+1;wout<<'\n';}}}}
  }
 }
};
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),p(argv[2]);Bcut b(f,p);string op=argv[3];if(op=="--query"){int k,mode;while(cin>>k>>mode){vector<int>w(k);for(int&x:w){cin>>x;--x;}b.prices(mode);auto r=b.get(w,b.rank[w[0]],false);ll best=(1LL<<62),actual=(1LL<<62);int tries=0;
 if(r.ok)for(int l=0;l<=b.rank[w[0]];l++)for(int h=0;h+b.rank[w.back()]<b.n;h++){auto z=b.expanded(w,l,h);if(z.empty())continue;auto x=b.get(z,b.rank[w[0]],false);if(x.ok){best=min(best,x.upper);actual=min(actual,x.actual);tries++;}}
 if(r.ok)assert(best==actual);cout<<r.ok<<' '<<(r.ok?r.exterior:-1)<<' '<<(r.ok?best:-1)<<' '<<tries<<'\n';}}
 else b.run(op);}
