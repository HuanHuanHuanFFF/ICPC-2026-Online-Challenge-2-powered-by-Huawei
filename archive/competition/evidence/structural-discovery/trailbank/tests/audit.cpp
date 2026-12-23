#include "../src/TrailMaker.hpp"
#include "../src/ExactFiber.hpp"
using namespace tb;
struct Raw {i64 c=0;int g=0,r=0,dag=0,w=0,wd=0;};
Raw raw(const Graph &d,const vector<int>&w){
 Raw z;z.c=d.C0;z.g=d.Q;vector<int> pos(d.n+1);for(int i=1;i<=d.n;i++){int x=w[i];pos[x]=i;for(int j=1;j<i;j++)z.c+=i64(d.j[w[j]].o)*d.j[x].p;
  z.g+=d.arc(w[i-1],x).s;z.r+=d.arc(w[i-1],x).r;int v=viol(i,d.j[x]);z.w+=v>0;z.wd+=v;}
 for(int x=1;x<=d.n;x++)for(int y:d.j[x].pre)z.dag+=pos[y]>=pos[x];return z;
}
Graph gen(std::mt19937&r,int n){
 Graph d;d.n=n;d.j.resize(n+1);d.e.resize((n+1)*(n+1));d.B=2000000000000ll;d.C0=100;d.Q=2048;
 for(int i=1;i<=n;i++){auto&v=d.j[i];v.o=r()%50001;v.p=1+r()%10000;v.l=(r()%3?1+int(r()%i):1);v.r=(r()%3?i+int(r()%(n+1-i)):n);
  for(int j=i+1;j<=n;j++)if(r()%11<2){v.suc.push_back(j);d.j[j].pre.push_back(i);++d.m;}
  for(int j=1;j<=n;j++){auto&e=d.e[i*(n+1)+j];e.s=r()%100001;e.r=r()%1001;}}
 d.close();return d;
}
bool represented(const vector<vector<int>>&a,const vector<int>&base,const vector<int>&c){
 vector<int>f(c.size(),0),v(base.size());for(auto &b:a){
  int s=std::find(c.begin()+1,c.end(),b.front())-c.begin();if(s+b.size()>c.size()||!std::equal(b.begin(),b.end(),c.begin()+s))return false;
  for(int x:b)f[x]=1;}
 vector<int>p,q;for(int x:base)if(!f[x])p.push_back(x);for(int x:c)if(!f[x])q.push_back(x);return p==q;
}
int main(int argc,char**argv){
 int loops=argc>1?std::stoi(argv[1]):120;std::mt19937 rng(713151u);int fees=0,domains=0,perms=0,prices=0,witness=0,ie=0,nonimp=0,truth=0,dead=0;
 for(int it=0;it<loops;it++){int n=3+rng()%6;auto d=gen(rng,n);vector<int>p(n+1);std::iota(p.begin(),p.end(),0);Root r(d,p);auto orig=raw(d,p);PriceTable t(d,r);
  trailhist::Collector<12>b;b.init(n);vector<vector<int>>good;auto q=p;
  do{auto v=raw(d,q);if(!v.dag&&!v.w)good.push_back(q);}while(std::next_permutation(q.begin()+1,q.end()));
  if(good.empty())return 1;for(int h=0;h<14;h++){auto&l=good[rng()%good.size()];b.observe(p.data(),l.data());}
  for(int x=1;x<=n;x++)for(int y=1;y<=n;y++)if(t.ok[t.id(x,y)]){
   vector<int> rem{0};for(int j=1;j<=n;j++)if(j!=x&&j!=y)rem.push_back(j);
   for(int g=0;g<n-1;g++){auto qq=rem;qq.insert(qq.begin()+g+1,{x,y});auto met=raw(d,qq);auto z=t.sample(x,y,g);
     assert(z.dc==met.c-orig.c&&z.clash==met.dag);++fees;}}
  Maker m(t,b);auto ss=seedPool(t,b,3);
  for(auto seed:ss)for(int c=0;c<2;c++){auto a=m.place(seed,c);if(!a.possible)continue;int K=2+rng()%3;
   for(int step=0;step<K;step++){Raw z=raw(d,a.proto);assert(a.dag==z.dag&&a.wc==z.w&&a.wd==z.wd);++prices;
     m.grow(a,std::min<int>(K,a.atoms.size()+1),it%3,171+step,1e90);}
   std::vector<vector<int>>atoms=a.atoms;Fiber f(d,r,atoms);double alpha=10000+rng()%200000,mu=.87+(rng()%16)*.05;auto z=f.solve(alpha,mu);double best=neg;
   for(const auto &g:good){if(!represented(atoms,p,g))continue;auto j=raw(d,g);double s=(j.g-d.Q)-.000002*alpha*j.r-alpha/d.B*mu*(j.c-d.C0);best=std::max(best,s);perms++;}
   if(best>neg/2){assert(z.st.terminal&&z.met.legal&&represented(atoms,p,z.word));assert(std::abs(best-z.st.optimum)<1e-6*(1+std::abs(best)*1e-7));auto chk=raw(d,z.word);assert(chk.c==z.met.c&&chk.g==z.met.g&&chk.r==z.met.r&&!chk.dag&&!chk.w);witness++;}
   else assert(!z.st.terminal);domains++;
   auto save=d.B;d.B=orig.c+(it%2?0:10000);auto old=d.assess(p);auto rec=certify(f,old,5);
   if(f.valid){I vmax=-(I(1)<<125);double vb=neg;bool ok=false;
    auto ex=exact(f,old.g);for(auto &g:good)if(represented(atoms,p,g)){auto q=raw(d,g);I vl=ex.sw*(q.g-d.Q)-ex.rw*q.r-ex.cw*(q.c-d.C0);if(vl>vmax)vmax=vl;
      if(q.c<=d.B){ok=true;double vv=std::log(double(q.g))-double(q.c)/d.B-.000002*q.r;vb=std::max(vb,vv);}}
    if(ex.terminal)assert(ex.h==vmax);else assert(vmax==-(I(1)<<125));
    if(rec.noGain){assert(!ok||vb<=old.val+1e-11);nonimp++;}
    if(rec.optimal){assert(ok&&rec.best.legal&&std::fabs(vb-rec.best.val)<1e-11);truth++;}
    if(rec.budgetImpossible){assert(!ok);dead++;}ie++;}
   d.B=save;
  }}
 std::cout<<"{\"graphs\":"<<loops<<",\"exact_pair_fee_and_dag\":"<<fees<<",\"step_violation_rechecks\":"<<prices<<",\"fiber_domains\":"<<domains<<",\"feasible_domain_words\":"<<perms<<",\"nonempty_verified\":"<<witness<<",\"integer_domains\":"<<ie<<",\"no_gain_certificates\":"<<nonimp<<",\"nonlinear_optimum_certificates\":"<<truth<<",\"budget_impossibility_certificates\":"<<dead<<"}\n";
}
