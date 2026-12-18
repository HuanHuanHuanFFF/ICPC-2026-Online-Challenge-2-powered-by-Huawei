#pragma once
#include <array>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <stdexcept>
namespace portdp{
using P=std::pair<int,int>;using U=std::uint64_t;constexpr int N=501,K=60;constexpr double BAD=-1e80;
struct Best{bool ok=false;double value=BAD;U red=0,blue=0;};
struct Coupled{
 int n=0,rn=0,bn=0;std::array<int,N> base{},ri{},bi{},rhop{};std::vector<P> R,B;
 bool init(int nn,const int* p,const std::vector<P>& r,const std::vector<P>&b){
  if(nn<1||nn>=N||r.size()>K||b.size()>K)return false;n=nn;rn=r.size();bn=b.size();R=r;B=b;
  bool seen[N]{};for(int x=0;x<=n;++x){if(p[x]<0||p[x]>n||seen[p[x]])return false;seen[p[x]]=true;base[x]=p[x];ri[x]=bi[x]=-1;rhop[x]=x;}
  auto valid=[&](int x){return 0<=x&&x<=n;};
  for(int i=0;i<rn;++i){auto[x,y]=R[i];if(!valid(x)||!valid(y)||x==y||ri[x]>=0||ri[y]>=0)return false;ri[x]=ri[y]=i;rhop[x]=y;rhop[y]=x;}
  for(int i=0;i<bn;++i){auto[x,y]=B[i];if(!valid(x)||!valid(y)||x==y||bi[x]>=0||bi[y]>=0)return false;bi[x]=bi[y]=i;}
  return true;
 }
 int h(int x,int s)const{return base[s?rhop[x]:x];}
 template<class W>Best solve(W w,U ron=0,U roff=0,U bon=0,U boff=0)const{
  Best ans{};if(ron&roff||bon&boff||((ron|roff)>>rn)||((bon|boff)>>bn))return ans;
  struct Edge{int a,b;double f[2][2]{};};
  std::array<std::array<double,2>,K> unary{};std::array<std::array<int,2>,K> edges{};int deg[K]{};std::vector<Edge> ed;ed.reserve(rn+1);
  auto incident=[&](int x,int y){for(int j=0;j<deg[x];++j){int h=edges[x][j];if(ed[h].a==y||ed[h].b==y)return h;}return -1;};
  for(int x=0;x<=n;++x)if(bi[x]<0&&ri[x]>=0)for(int s=0;s<2;++s)unary[ri[x]][s]+=w(x,h(x,s));
  auto fact=[&](int j,int sx,int sy){auto [x,y]=B[j];int u=h(x,sx),v=h(y,sy);double off=(bon>>j&1)?BAD:w(x,u)+w(y,v),on=(boff>>j&1)?BAD:w(x,v)+w(y,u);return std::max(on,off);};
  for(int j=0;j<bn;++j){auto [u,v]=B[j];int x=ri[u],y=ri[v];if(x<0&&y<0)continue;
   if(x<0||y<0||x==y){int i=std::max(x,y);for(int s=0;s<2;++s)unary[i][s]+=fact(j,x<0?0:s,y<0?0:s);continue;}
   int t=incident(x,y);if(t<0){t=ed.size();ed.push_back({x,y,{}});edges[x][deg[x]++]=edges[y][deg[y]++]=t;}
   auto &e=ed[t];for(int a=0;a<2;a++)for(int b=0;b<2;b++)e.f[a][b]+=e.a==x?fact(j,a,b):fact(j,b,a);
  }
  auto val=[&](int i,int x,int s,int t){return ed[i].a==x?ed[i].f[s][t]:ed[i].f[t][s];};
  for(int x=0;x<rn;++x){if(ron>>x&1)unary[x][0]=BAD;if(roff>>x&1)unary[x][1]=BAD;}
  bool vis[K]{};U red=0;
  for(int pass=0;pass<2;++pass)for(int start=0;start<rn;++start){if(vis[start]||(!pass&&deg[start]==2))continue;
   int id[K],link[K],len=0,x=start,prev=-1,close=-1;
   while(!vis[x]){vis[x]=true;id[len++]=x;int nxt=-1;
    for(int j=0;j<deg[x];++j)if(edges[x][j]!=prev){nxt=edges[x][j];break;}
    if(nxt<0)break;int y=ed[nxt].a^ed[nxt].b^x;
    if(vis[y]){if(y!=start)return ans;close=nxt;break;}link[len-1]=nxt;prev=nxt;x=y;
   }
   double best=BAD;U sel=0;
   for(int seed=0;seed<=1;++seed){double dp[2]={BAD,BAD};U words[2]{};dp[seed]=unary[id[0]][seed];words[seed]=U(seed)<<id[0];
    for(int h=1;h<len;++h){double nd[2]={BAD,BAD};U nw[2]{};
     for(int t=0;t<2;++t)for(int s=0;s<2;++s){double q=dp[s]+val(link[h-1],id[h-1],s,t)+unary[id[h]][t];if(q>nd[t])nd[t]=q,nw[t]=words[s]|(U(t)<<id[h]);}
     for(int i=0;i<2;++i)dp[i]=nd[i],words[i]=nw[i];}
    for(int t=0;t<2;++t){double z=dp[t]+(close>=0?val(close,id[len-1],t,seed):0.);if(z>best)best=z,sel=words[t];}}
   if(best<BAD/2)return ans;red|=sel;
  }
  auto succ=[&](int x){return h(x,ri[x]>=0&&((red>>ri[x])&1));};ans.ok=true;ans.red=red;ans.value=0;
  for(int x=0;x<=n;++x)if(bi[x]<0)ans.value+=w(x,succ(x));
  for(int j=0;j<bn;++j){auto [x,y]=B[j];int u=succ(x),v=succ(y);double off=w(x,u)+w(y,v),on=w(x,v)+w(y,u);if((bon>>j&1)||(!(boff>>j&1)&&on>off)){ans.blue|=U(1)<<j;ans.value+=on;}else ans.value+=off;}
  return ans;
 }
 void build(U red,U blue,int* q)const{
  for(int x=0;x<=n;++x)q[x]=h(x,ri[x]>=0&&((red>>ri[x])&1));for(U t=blue;t;t&=t-1){int j=__builtin_ctzll(t);std::swap(q[B[j].first],q[B[j].second]);}
 }
};
}
