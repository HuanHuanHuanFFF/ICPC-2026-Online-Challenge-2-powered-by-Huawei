#include "benchutil.hpp"
#include "TrailMaker.hpp"
using namespace tb;
int main(int argc,char**argv){
 if(argc<8||argc>9){std::cerr<<"graph prefix anchors atoms mode0conf/1hist/2rnd/3alone deadline_duration words [seed]\n";return 2;}
 std::ios_base::sync_with_stdio(false);std::ifstream in(argv[1]);Graph d=Graph::read(in);Prefix p(d.n,argv[2]);int cnt=std::stoi(argv[3]),K=std::stoi(argv[4]),mode=std::stoi(argv[5]);
 double bgt=std::stod(argv[6]);std::ofstream words(argv[7]);if(!words)return 2;uint64_t seed=argc==9?std::stoull(argv[8]):19571421u;
 if(K<1||K>8)throw std::invalid_argument("atoms expected 1..8");Root r(d,p.inc.back());auto old=d.assess(r.w);double begin=cpu(),deadline=begin+bgt;
 trailhist::Collector<12>bank;p.fill(bank);PriceTable pt(d,r);auto seeds=seedPool(pt,bank,cnt);Maker maker(pt,bank);int step=0;
 std::cout<<"step,u,v,known,context,anchors,jobs,startDag,startWin,endDag,endWin,domain,terminal,legal,strict,delta,states,transitions,deadline,status,ms\n";
 for(auto s:seeds){if(cpu()>deadline)break;for(int ctx=0;ctx<2;ctx++){++step;double t0=cpu();auto draft=maker.place(s,ctx);
  if(draft.possible)maker.grow(draft,mode==3?1:K,mode,seed+step*47911u,deadline);
  int nJobs=0;for(auto &q:draft.atoms)nJobs+=q.size();
  FiberResult z;std::string state="no_macro";if(draft.possible&&!draft.expired){Fiber f(d,r,draft.atoms);z=f.solve(pt.alpha,1.,deadline);state=z.st.terminal?(z.met.legal?"ok":"overbudget"):(z.st.deadline?"timeout":"no_path");}
  if(draft.expired)state="timeout";
  double delta=z.met.legal?z.met.score-old.score:-1e80;
  if(z.met.legal){words<<step;for(int i=1;i<=d.n;i++)words<<' '<<z.word[i];words<<'\n';}
  std::cout<<step<<','<<s.u<<','<<s.v<<','<<s.known<<','<<ctx<<','<<draft.atoms.size()<<','<<nJobs<<','<<draft.iniDag<<','<<draft.iniWc<<','<<draft.dag<<','<<draft.wc<<','<<(draft.possible&&z.st.valid_domain)<<','<<z.st.terminal<<','<<z.met.legal<<','<<(delta>1e-10)<<','<<std::setprecision(12)<<delta<<','<<z.st.states<<','<<z.st.proposals<<','<<(z.st.deadline||draft.expired)<<','<<state<<','<<1000*(cpu()-t0)<<'\n';
  if(cpu()>deadline)break;}}
 std::cerr<<"{\"paid_process_cpu\":"<<cpu()-begin<<",\"limit\":"<<bgt<<",\"root_score\":"<<std::setprecision(14)<<old.score<<"}\n";
}
