// CF2291A only: retain one complete incumbent's exterior order, release word plus <=4 collateral jobs.
#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
#include <bitset>
#include <cassert>
#include <set>
#include <random>
#include <tuple>
#include <map>
using namespace std;constexpr int NN=505;using II=__int128_t;using BB=bitset<NN>; const II LOW=-(II(1)<<124);
string dec(II x){if(x<0)return "-"+dec(-x); if(x<10)return string(1,char('0'+x));return dec(x/10)+char('0'+x%10);}
struct Opt{bool geom=false;II rel=LOW;vector<int>word;Raw z;int visits=0;};
struct AN{
 Graph g;int n;vector<int>a,ix;Raw root;long long X;BB pred[NN],suc[NN];vector<II> e;II rootEdges=0;long long rootFee=0;
 AN(istream&f,istream&s):g(f),n(g.n),a(n),ix(n),e(n*n){for(int j=0;j<n;j++){s>>a[j];--a[j];ix[a[j]]=j;}root=g.literal(a);assert(root.ok&&root.c<=g.B);X=g.Q+root.g;
  for(int x:a)for(int y:g.in[x]){pred[x]|=pred[y];pred[x].set(y);}for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(pred[x][y])suc[y].set(x);
  for(int x=0;x<n;x++)for(int y=0;y<n;y++)e[x*n+y]=II(g.B)*(500000LL*g.G[x*n+y]-X*g.R[x*n+y]);long long O=0;for(int j=0;j<n;j++){int x=a[j];if(j)rootEdges+=e[a[j-1]*n+x];rootFee+=O*g.p[x];O+=g.o[x];}
 }
 II arc(int l,int r){return l<0?0:e[l*n+r];}
 struct CC{int h=999,edges=0;vector<int>left,right,rand;};
 CC cover(int u,int v){
  BB A=suc[u]|suc[v],B=pred[u]|pred[v];A.reset(u);A.reset(v);B.reset(u);B.reset(v);CC c;if((A&B).any()||pred[u][v])return c;
  vector<int>seq;for(int x:a)if(x!=u&&x!=v)seq.push_back(x);int bad=B.count(),t0=0,t1=0;c.h=bad;
  for(int i=0;i<(int)seq.size();i++){int x=seq[i];bad+=int(A[x])-int(B[x]);if(bad<c.h){t0=t1=i+1;c.h=bad;}else if(bad==c.h)t1=i+1;}
  auto names=[&](int cut){vector<int>out;for(int i=0;i<(int)seq.size();i++)if(i<cut?A[seq[i]]:B[seq[i]])out.push_back(seq[i]);sort(out.begin(),out.end());return out;};
  c.left=names(t0);c.right=names(t1);assert(c.h==(int)c.left.size()&&c.h==(int)c.right.size());
  int bc=B.count(),ac=0;for(int x:seq){if(A[x]){if(bc)c.rand.push_back(x);c.edges+=bc;++ac;}if(B[x]){if(ac)c.rand.push_back(x);--bc;}}
  mt19937 rng(959107u+u*503+v);shuffle(c.rand.begin(),c.rand.end(),rng);c.rand.resize(c.h);sort(c.rand.begin(),c.rand.end());return c;
 }
 // fee=1 is true root tangent, fee>=2 is a price diagnostic, fee=0 is minimum cost (quality proxy tie-broken only by traversal).
 Opt optimize(int u,int v,const vector<int>&freeNames,int fee=1){
  Opt out;if(freeNames.size()>4||u==v)return out;
  vector<vector<int>>tok={{u,v}};for(int x:freeNames)tok.push_back({x});int nk=tok.size(),M=1<<nk,W=n-2-freeNames.size();
  int ri[NN],bi[NN];fill_n(ri,n,-1);fill_n(bi,n,-1);for(int j=0;j<nk;j++)for(int x:tok[j]){if(ri[x]>=0)return out;ri[x]=j;}
  vector<int>fixed;for(int x:a)if(ri[x]<0){bi[x]=fixed.size();fixed.push_back(x);}
  struct Item{int first,last,len,mb=0,req=0,l=0,h;long long O=0,P=0,inside=0;II ea=0;};
  vector<Item>units;auto make=[&](const vector<int>&word){Item s{word.front(),word.back(),(int)word.size(),0,0,0,n-1};for(int j=0;j<(int)word.size();j++){int x=word[j];
     for(int y:g.in[x]){if(ri[x]>=0&&ri[y]==ri[x]){if(find(word.begin(),word.begin()+j,y)==word.begin()+j){s.l=n+1;}}else if(ri[y]>=0)s.req|=(1<<ri[y]);else s.mb=max(s.mb,bi[y]+1);}
     s.l=max(s.l,g.lo[x]-j);s.h=min(s.h,g.hi[x]-j);s.inside+=s.O*g.p[x];s.O+=g.o[x];s.P+=g.p[x];if(j)s.ea+=arc(word[j-1],x);
   }return s;};
  for(auto&t:tok)units.push_back(make(t));for(int x:fixed)units.push_back(make({x}));
  vector<long long>pref(W+1),maskO(M);vector<int>lens(M);for(int i=0;i<W;i++)pref[i+1]=pref[i]+g.o[fixed[i]];
  for(int m=1;m<M;m++){int j=__builtin_ctz((unsigned)m);lens[m]=lens[m&(m-1)]+units[j].len;maskO[m]=maskO[m&(m-1)]+units[j].O;}
  int K=nk+1,cells=(W+1)*M*K;vector<II>dp(cells,LOW);vector<signed char>prev(cells,-1);auto id=[&](int i,int m,int q){return (i*M+m)*K+q;};dp[0]=0;
  II wf=fee?II(fee)*500000*X:1;
  for(int i=0;i<=W;i++)for(int m=0;m<M;m++){int t=i+lens[m];long long totalO=pref[i]+maskO[m];for(int q=0;q<K;q++){
   int at=id(i,m,q);if(dp[at]==LOW)continue;out.visits++;
   int end=q?units[q-1].last:(i?fixed[i-1]:-1);
   auto relax=[&](int unit,int ni,int nm,int nq){auto&z=units[unit];if(z.mb>i||(z.req&~m)||t<z.l||t>z.h)return;II c=dp[at]-(II(totalO)*z.P+z.inside)*wf;if(fee)c+=arc(end,z.first)+z.ea;int to=id(ni,nm,nq);if(c>dp[to]){dp[to]=c;prev[to]=(signed char)q;}};
   if(i<W)relax(nk+i,i+1,m,0);int rem=(M-1)^m;while(rem){int j=__builtin_ctz((unsigned)rem);rem&=rem-1;relax(j,i,m|(1<<j),j+1);}
  }}
  int im=M-1,ii=W,q=0;for(int j=1;j<K;j++)if(dp[id(ii,im,j)]>dp[id(ii,im,q)])q=j;
  II best=dp[id(ii,im,q)];if(best==LOW)return out;out.geom=true;out.rel=best-(fee?rootEdges-II(rootFee)*wf:-II(rootFee));
  while(ii||im){int j=prev[id(ii,im,q)];assert(j>=0);if(q==0)out.word.push_back(fixed[--ii]);else{int z=q-1;for(auto it=tok[z].rbegin();it!=tok[z].rend();++it)out.word.push_back(*it);im^=1<<z;}q=j;}
  reverse(out.word.begin(),out.word.end());out.z=g.literal(out.word);assert(out.z.ok);
  II diff=(fee?II(g.B)*(500000*(out.z.g-root.g)-X*(out.z.r-root.r)):0)-(out.z.c-root.c)*wf;assert(diff==out.rel);return out;
 }
 void run(string dest){
  struct P{int u,v;II vlu;};vector<P>cand;
  for(int u=0;u<n;u++)for(int v=0;v<n;v++){if(u==v||ix[v]==ix[u]+1||pred[u][v]||(suc[u]&pred[v]).any()||max(g.lo[u],g.lo[v]-1)>min(g.hi[u],g.hi[v]-1))continue;
   int i=ix[u],j=ix[v];II mu=2*arc(u,v)-(i==n-1?0:arc(u,a[i+1]))-(j==0?0:arc(a[j-1],v));cand.push_back({u,v,mu});}
  sort(cand.begin(),cand.end(),[](auto&x,auto&y){if(x.vlu!=y.vlu)return x.vlu>y.vlu;return tie(x.u,x.v)<tie(y.u,y.v);});
  ofstream f(dest+".tsv"),words(dest+".words");f<<setprecision(17)<<"rank\tu\tv\tmu\tcross\tarm\tfee\tgeom\tstates\taff\ttrue_score\troot\tsign\tinteger_delta\tC\tG\tR\n";int n0=0,n1=0,idx=0;for(auto z:cand){if(++idx>1024||(n0>=12&&n1>=12))break;auto c=cover(z.u,z.v);if(c.h>4)continue;if((c.h?n1++:n0++)>=12)continue;vector<pair<string,vector<int>>>arms={{"none",{}}};if(c.h){arms.emplace_back("left",c.left);if(c.right!=c.left)arms.emplace_back("right",c.right);arms.emplace_back("sham",c.rand);}
   for(auto &[nm,names]:arms){for(int fee:{1,2,0}){auto r=optimize(z.u,z.v,names,fee);bool aff=r.geom&&r.z.c<=g.B;
     f<<idx<<'\t'<<z.u+1<<'\t'<<z.v+1<<'\t'<<c.h<<'\t'<<c.edges<<'\t'<<nm<<'\t'<<fee<<'\t'<<r.geom<<'\t'<<r.visits<<'\t'<<aff<<'\t'<<(aff?g.score(r.z):-1)<<'\t'<<g.score(root)<<'\t'<<(r.geom?((r.rel>0)-(r.rel<0)):-2)<<'\t'<<(r.geom?dec(r.rel):"NA")<<'\t'<<r.z.c<<'\t'<<r.z.g<<'\t'<<r.z.r<<'\n';
     if(aff){words<<idx<<' '<<nm<<' '<<fee;for(int x:r.word)words<<' '<<x+1;words<<'\n';break;}if(!r.geom)break;}
   }
  }
 }
};
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),p(argv[2]);AN a(f,p);string op=argv[3];if(op=="--query"){int u,v,r,fee;while(cin>>u>>v>>r>>fee){vector<int>ns(r);for(auto &x:ns){cin>>x;x--;}auto o=a.optimize(u-1,v-1,ns,fee);cout<<o.geom<<" "<<(o.geom?dec(o.rel):"NA");for(int x:o.word)cout<<' '<<x+1;cout<<'\n';}}else a.run(op);}
