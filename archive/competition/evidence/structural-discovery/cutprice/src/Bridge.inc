// This file is included after CF2291A BaseOwned's Plan/read/runner globals. See INTEGRATION.md.
// Equal-cost discard and active arms MUST call the same run function; it never advances owner's RNG.
namespace CutPriceBridge {
struct Outcome{int attempted=0,valid=0,secondary=0; long long nodes=0; double t=0,rootV=0,altV=0;};
bool run(Plan &out,const Plan& root,double end,Outcome& log,int companionMode=3,int primaryMode=2,
         int attempts=22,int width=18,int maxBand=140,uint64_t localSeed=0xfdfd84d52ULL) {
 if(n<7 || !feasible || cpu()+.014>=end)return false;
 double start=cpu();cutprice::Graph d(n);d.C0=Cbase;d.B=B;d.Q=Q;
 for(int x=1;x<=n;x++){d.O[x]=V[x].o;d.P[x]=V[x].p;d.lo[x]=V[x].l-1;d.hi[x]=V[x].r-1;
  for(int y:V[x].suc)d.arcs.emplace_back(x,y);for(int y=1;y<=n;y++){d.S[x*(n+1)+y]=E[x][y].g;d.R[x*(n+1)+y]=E[x][y].e;}}
 std::vector<int> old(root.a+1,root.a+n+1);cutprice::Router r(d,old);cutprice::Planner pl(r);cutprice::RNG gen(localSeed);cutprice::Options o;o.width=width;o.pad=5;o.maxBand=maxBand;
 auto ss=pl.seeds(attempts,primaryMode,maxBand-2*o.pad,gen);double hv=-1;bool found=false;log.rootV=root.value();
 for(auto &s:ss){if(cpu()+.002>=end)break;auto pp=pl.companion(s,companionMode,gen,maxBand-2*o.pad);++log.attempted;log.secondary+=pp.gg.size()>1;
  auto a=r.route(pp.gg,o);if(!a.ok)continue;++log.valid;if(a.best.e.score<=hv)continue;Plan q=root;std::bitset<N> used;bool ok=true;
  for(int j=1;j<=n;j++){int x=a.best.p[j-1];if(x<1||x>n||used[x]||V[x].l>j||V[x].r<j||(anc[x]&~used).any()){ok=false;break;}q.a[j]=x;used.set(x);}
  if(!ok)continue;q.assess();if(q.c>B||q.c!=a.best.e.C||q.g!=a.best.e.G||q.e!=a.best.e.R)continue;found=true;hv=a.best.e.score;out=q;log.altV=q.value();
 }
 log.nodes=r.stat.nodes;log.t=cpu()-start;return found;
}
}
