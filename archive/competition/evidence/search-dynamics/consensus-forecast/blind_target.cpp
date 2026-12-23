// Component diagnostic. Arguments: raw owner-generated graph, two parent orders, output prefix.
#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
#include <bitset>
#include <cassert>
#include <set>
#include <random>
#include <functional>
#include <sstream>
using namespace std;constexpr int N=505;using Bits=bitset<N>;
struct Blind{
 Graph g;int n;array<vector<int>,2> parent,rank;int topo[N];Bits hr[N],hs[N],pr[N],ps[N];vector<vector<int>> pred,succ;
 int ft[N+1],L[N],H[N],dct[N];int probes=0;long long replay=0;
 struct Plan{int u,v;long double value;}; struct Cert{vector<int> both,left,right,random;int edge=0,mu=0;}; struct Stat{int probes=0,geometry=0,pieces=0,aff=0;Raw r;long double best=-1;vector<int> word;int start=-1;};
 Blind(istream&f,istream&a,istream&b):g(f),n(g.n),pred(g.in),succ(g.out){
  istream* roots[]={&a,&b};for(int j=0;j<2;j++){auto &p=parent[j],&r=rank[j];p.resize(n);r.resize(n);for(int k=0;k<n;k++){*roots[j]>>p[k];--p[k];r[p[k]]=k;}auto z=g.literal(p);if(!z.ok||z.c>g.B)throw runtime_error("parent not legal");}
  for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(rank[0][x]<rank[0][y]&&rank[1][x]<rank[1][y])pr[y].set(x),ps[x].set(y);
  for(int j=0;j<n;j++){int x=parent[0][j];for(int z:pred[x]){hr[x]|=hr[z];hr[x].set(z);}}
  for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(hr[x][y])hs[y].set(x);
 }
 struct Cover{vector<int> s;int k;};
 Cover cover(const vector<vector<int>>&ad){
  int owner[N],mate[N];fill_n(owner,n,-1);fill_n(mate,n,-1);int mu=0;
  for(int i=0;i<n;i++)if(!ad[i].empty()){Bits seen;auto f=[&](auto&self,int x)->bool{for(int y:ad[x])if(!seen[y]){seen.set(y);if(owner[y]<0||self(self,owner[y])){owner[y]=x;mate[x]=y;return true;}}return false;};mu+=int(f(f,i));}
  Bits l,r;vector<int>q;for(int i=0;i<n;i++)if(!ad[i].empty()&&mate[i]<0){l.set(i);q.push_back(i);}
  for(int t=0;t<(int)q.size();t++){int x=q[t];for(int y:ad[x])if(y!=mate[x]&&!r[y]){r.set(y);if(owner[y]>=0&&!l[owner[y]]){l.set(owner[y]);q.push_back(owner[y]);}}}
  vector<int> c;for(int i=0;i<n;i++)if((!ad[i].empty()&&!l[i])||r[i])c.push_back(i);assert((int)c.size()==mu);return {c,mu};
 }
 Cert cert(int u,int v){
  Bits B=(hr[u]|hr[v]),A=(hs[u]|hs[v]);A.reset(u);A.reset(v);B.reset(u);B.reset(v);assert((A&B).none());
  vector<vector<int>> ad(n),rev(n);Bits ep;Cert c;
  for(int x=0;x<n;x++)if(A[x]){auto t=ps[x]&B;for(auto y=t._Find_first();y<(size_t)n;y=t._Find_next(y)){ad[x].push_back(y);rev[y].push_back(x);ep.set(x);ep.set(y);c.edge++;}}
  if(!c.edge)return c;c.left=cover(ad).s;c.right=cover(rev).s;c.mu=c.left.size();for(int i=0;i<n;i++)if(ep[i])c.both.push_back(i);
  c.random=c.both;mt19937 r(22910001u+u*505+v);shuffle(c.random.begin(),c.random.end(),r);c.random.resize(c.mu);sort(c.random.begin(),c.random.end());return c;
 }
 void reset(){fill_n(ft,n+1,-1);}int query(int j){int b=-1;for(;j;j-=j&-j)b=max(b,ft[j]);return b;}void add(int j,int v){for(++j;j<=n;j+=j&-j)ft[j]=max(ft[j],v);}
 bool prep(int u,int v,int s,Bits drop){
  ++probes;int m=n-2;auto slot=[&](int x){return x-clamp(x-s,0,2);};if(g.lo[u]>s||g.hi[u]<s||g.lo[v]>s+1||g.hi[v]<s+1)return false;
  Bits before=hr[u]|hr[v],after=hs[u]|hs[v];
  for(int i=0;i<n;i++)if(i!=u&&i!=v){int lo=g.lo[i],hi=g.hi[i];if(before[i])hi=min(hi,s-1);if(after[i])lo=max(lo,s+2);if(lo>hi)return false;L[i]=slot(lo);H[i]=slot(hi+1)-1;if(L[i]>H[i])return false;}
  reset();for(int i:parent[0])if(i!=u&&i!=v){if(!drop[i])L[i]=max(L[i],query(rank[1][i])+1);for(int j:pred[i])if(j!=u&&j!=v)L[i]=max(L[i],L[j]+1);if(L[i]>H[i])return false;if(!drop[i])add(rank[1][i],L[i]);}
  reset();for(int z=n-1;z>=0;--z){int i=parent[0][z];if(i==u||i==v)continue;int idx=n-1-rank[1][i],w=m-1-H[i];if(!drop[i])w=max(w,query(idx)+1);for(int j:succ[i])if(j!=u&&j!=v)w=max(w,m-H[j]);H[i]=m-1-w;if(L[i]>H[i])return false;if(!drop[i])add(idx,w);}
  return true;
 }
 // At each slot j the first saturated remaining deadline theta identifies all choices preserving interval matching feasibility.
 // Choosing the smallest available parent rank among these also respects the hybrid poset because endpoints were propagated along it.
 bool rebuild(int u,int v,int s,int jparent,vector<int>&ans){
  int m=n-2;bool done[N]{};done[u]=done[v]=1;fill_n(dct,m,0);for(int i=0;i<n;i++)if(!done[i])dct[H[i]]++;
  ans.assign(n,-1);ans[s]=u;ans[s+1]=v;
  for(int t=0;t<m;t++){
   int cnt=0,theta=-1;for(int j=t;j<m;j++){cnt+=dct[j];if(cnt>j-t+1)return false;if(cnt==j-t+1){theta=j;break;}}if(theta<0)return false;
   int chosen=-1;for(int z:parent[jparent])if(!done[z]&&L[z]<=t&&H[z]<=theta){chosen=z;break;}if(chosen<0)return false;
   done[chosen]=true;--dct[H[chosen]];ans[t+(t>=s?2:0)]=chosen;
  }
  ++replay;return true;
 }
 bool verify(const vector<int>&q,int u,int v,const Bits&d){
  vector<int>r(n);for(int i=0;i<n;i++)r[q[i]]=i;if(r[v]!=r[u]+1)return false;
  Bits seen;for(int x:q){if(!d[x]&&(pr[x]&~d&~seen).any())return false;seen.set(x);}return true;
 }
 Stat test(int u,int v,const vector<int>&exc,bool check){
  int lo=max({0,g.lo[u],g.lo[v]-1}),hi=min({n-2,g.hi[u],g.hi[v]-1});
  Bits d;d.set(u);d.set(v);for(int i:exc)d.set(i);
  set<int> seats;int sum=0;for(auto&r:rank){int x=r[u],y=r[v]-1;seats.insert(clamp(x,lo,hi));seats.insert(clamp(y,lo,hi));seats.insert(clamp((x+y)/2,lo,hi));sum+=x+y;}
  int mid=clamp(sum/4,lo,hi);Stat best;
  auto run=[&](int t){best.probes++;if(!prep(u,v,t,d))return false;bool ok=false;for(int e=0;e<2;e++){vector<int>q;if(!rebuild(u,v,t,e,q))continue;ok=true;best.pieces++;Raw z=g.literal(q);if(!z.ok||(check&&!verify(q,u,v,d)))throw runtime_error("invalid reconstruction");if(z.c>g.B)continue;best.aff++;auto val=g.score(z);if(val>best.best){best.best=val;best.word=q;best.r=z;best.start=t;}}if(ok)best.geometry++;return ok;};
  for(int t:seats)run(t);
  if(!best.geometry){bool got=false;for(int dx=0;dx<max(n,1)&&!got;dx++)for(int t:{mid-dx,mid+dx})if(t>=lo&&t<=hi&&!seats.count(t)){seats.insert(t);if(run(t)){got=true;break;}}}
  return best;
 }
 void run(const string&prefix){
  int ebase=g.score(g.literal(parent[0]))>=g.score(g.literal(parent[1]))?0:1;auto root=g.literal(parent[ebase]);long double beta=(g.Q+root.g)/500000.L;
  auto weight=[&](int x,int y)->long double{return g.at(g.G,x,y)-beta*g.at(g.R,x,y);};
  vector<Plan> all;
  for(int u=0;u<n;u++)for(int v=0;v<n;v++)if(u!=v&&rank[0][v]!=rank[0][u]+1&&rank[1][v]!=rank[1][u]+1&&!hr[u][v]&&(hs[u]&hr[v]).none()){
   int lo=max({0,g.lo[u],g.lo[v]-1}),hi=min({n-2,g.hi[u],g.hi[v]-1});if(lo>hi)continue;long double m=weight(u,v);for(int j=0;j<2;j++){int s=rank[j][u],t=rank[j][v];m-=.25L*(weight(u,s+1==n?-1:parent[j][s+1])+weight(t==0?-1:parent[j][t-1],v));}all.push_back({u,v,m});}
  sort(all.begin(),all.end(),[](auto&x,auto&y){return x.value!=y.value?x.value>y.value:tie(x.u,x.v)<tie(y.u,y.v);});
  int n0=0,n1=0,idx=0;ofstream f(prefix+".tsv");f<<"idx\tu\tv\tclass\tmu\tke\tarm\trawmargin\tpaid_probes\tfeasible_clocks\tgeometry_words\taffordable_words\tbest\troot\tbest_clock\tC\tG\tR\n";f<<setprecision(15);ofstream win(prefix+".words");win<<setprecision(17);
  for(auto z:all){if(++idx>1024||(n0>=16&&n1>=16))break;int u=z.u,v=z.v;Cert c=cert(u,v);if((c.mu?n1++:n0++)>=16)continue;
   vector<pair<string,vector<int>>> arms={{"none",{}}};if(c.mu){arms.emplace_back("cover-left",c.left);if(c.right!=c.left)arms.emplace_back("cover-right",c.right);arms.emplace_back("sham",c.random);}
   for(auto &[nm,group]:arms){auto st=test(u,v,group,true);f<<idx<<'\t'<<u+1<<'\t'<<v+1<<'\t'<<(c.mu?"blocked":"open")<<'\t'<<c.mu<<'\t'<<c.edge<<'\t'<<nm<<'\t'<<z.value<<'\t'<<st.probes<<'\t'<<st.geometry<<'\t'<<st.pieces<<'\t'<<st.aff<<'\t'<<st.best<<'\t'<<g.score(root)<<'\t'<<st.start<<'\t'<<st.r.c<<'\t'<<st.r.g<<'\t'<<st.r.r<<'\n';
    if(!st.word.empty()){win<<idx<<' '<<nm<<' '<<u+1<<' '<<v+1<<' '<<st.best;for(int x:st.word)win<<' '<<x+1;win<<'\n';}}
  }
 }
};
int main(int argc,char**argv){if(argc!=5)return 2;ifstream f(argv[1]),a(argv[2]),b(argv[3]);Blind z(f,a,b);z.run(argv[4]);}
