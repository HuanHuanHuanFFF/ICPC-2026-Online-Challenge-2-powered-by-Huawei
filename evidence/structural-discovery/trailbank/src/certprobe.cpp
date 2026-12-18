#include "benchutil.hpp"
#include "TrailMaker.hpp"
#include "ExactFiber.hpp"
using namespace tb;
int main(int argc,char**argv){
 if(argc!=7)return 2;std::ios_base::sync_with_stdio(false);std::ifstream in(argv[1]);Graph d=Graph::read(in);Prefix p(d.n,argv[2]);int count=std::stoi(argv[3]),K=std::stoi(argv[4]),mode=std::stoi(argv[5]);double end=cpu()+std::stod(argv[6]);
 trailhist::Collector<12>b;p.fill(b);Root r(d,p.inc.back());auto old=d.assess(r.w);PriceTable pt(d,r,true,end);Maker mk(pt,b);
 std::cout<<"step,u,v,seen,ctx,required,reachable,budget_infeasible,no_gain_cert,global_domain_opt,positive,delta,gap_log,residual_int,passes,expired\n";
 int k=0;for(auto s:seedPool(pt,b,count))for(int ctx:{0,1}){if(cpu()>end)return 0;++k;auto a=mk.place(s,ctx);if(a.possible)mk.grow(a,K,mode,19571421ull+k*47911ull,end);
  Cert c;if(a.possible&&!a.expired){Fiber f(d,r,a.atoms);c=certify(f,old,5,end);}
  std::cout<<k<<','<<s.u<<','<<s.v<<','<<s.known<<','<<ctx<<','<<a.atoms.size()<<','<<c.reachable<<','<<c.budgetImpossible<<','<<c.noGain<<','<<c.optimal<<','<<(c.best.legal&&c.best.score>old.score+1e-10)<<','<<std::setprecision(12)<<(c.best.legal?c.best.score-old.score:-1e80)<<','<<c.gap<<','<<decimal(c.margin)<<','<<c.passes<<','<<(c.expired||a.expired)<<'\n';
 }}
