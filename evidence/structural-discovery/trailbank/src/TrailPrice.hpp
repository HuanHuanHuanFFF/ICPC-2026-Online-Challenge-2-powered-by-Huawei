#pragma once
#include "tb_graph.hpp"
#include "TrailCollector.hpp"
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
