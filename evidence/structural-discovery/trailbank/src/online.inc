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
