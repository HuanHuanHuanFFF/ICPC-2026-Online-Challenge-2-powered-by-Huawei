#include "benchutil.hpp"
#include "TrailMaker.hpp"
#include "TrailFrames.hpp"
using namespace tb;
struct Candidate {int u,v,ne,nf,nco,read;double score;};
int main(int argc,char**argv){
 if(argc!=3)return 2;std::ios_base::sync_with_stdio(false);std::ifstream in(argv[1]);auto d=Graph::read(in);Prefix p(d.n,argv[2]);
 trailhist::Collector<500> bank;p.fill(bank);trailhist::Frames<32>f;f.init(d.n);for(int i=0;i<(int)p.t.size();i++)f.observe(p.inc[i].data(),p.low[i].data());
 auto frames=f.chronological();Root r(d,p.inc.back());PriceTable pt(d,r);int n=d.n,L=frames.size();if(!L)return 0;
 std::vector<uint32_t>bits((n+1)*(n+1));for(int i=0;i<L;i++)for(int u=1;u<=n;u++){int v=frames[i]->to[u];if(v)bits[pt.id(u,v)]|=1u<<i;}
 std::vector<int>obs;for(int u=1;u<=n;u++)for(int v=1;v<=n;v++)if(bits[pt.id(u,v)]&&pt.ok[pt.id(u,v)])obs.push_back(int(pt.id(u,v)));
 std::vector<SeedArc>seeds;for(auto s:seedPool(pt,bank,2*n))if(s.known&&bits[pt.id(s.u,s.v)]&&seeds.size()<32)seeds.push_back(s);
 std::cout<<"a,b,method,rank,u,v,support_a,support_f,co,latest,frames\n";
 for(auto s:seeds){uint32_t mb=bits[pt.id(s.u,s.v)];int ne=__builtin_popcount(mb),newest=31-__builtin_clz(mb);
  for(int model=0;model<4;model++){vector<Candidate>c;for(int key:obs){int u=key/(n+1),v=key%(n+1);if(u==s.u||u==s.v||v==s.u||v==s.v)continue;
    uint32_t bp=bits[key],tmp=bp;if(model==3){int q=7%L;if(q)tmp=((bp<<q)|(bp>>(L-q)))&(L==32?0xffffffffu:(1u<<L)-1);}
    int nf=__builtin_popcount(bp),co=__builtin_popcount(mb&tmp),last=(bp>>newest)&1u;auto he=bank.get(u,v);
    double back=pt.price[key]/pt.sd+.30*std::log1p(nf)+.10*std::log1p(he?he->ep:0);double val=back;
    if(model==1)val+=last*1e4;
    if(model>=2){double lift=std::max(0.,std::log((co+.5)*(L+1.)/((ne+1.)*(nf+.5))));
      val+=2.*std::log1p(co)*lift;}
    c.push_back({u,v,ne,nf,co,last,val});}
   std::sort(c.begin(),c.end(),[](auto&a,auto&b){return a.score!=b.score?a.score>b.score:(a.u!=b.u?a.u<b.u:a.v<b.v);});
   int g=0;std::vector<bool>ut(n+1),vt(n+1);for(auto&x:c){if(ut[x.u]||vt[x.v])continue;ut[x.u]=vt[x.v]=true;
    std::cout<<s.u<<','<<s.v<<','<<model<<','<<(++g)<<','<<x.u<<','<<x.v<<','<<x.ne<<','<<x.nf<<','<<x.nco<<','<<x.read<<','<<L<<'\n';if(g==3)break;}
  }}
}
