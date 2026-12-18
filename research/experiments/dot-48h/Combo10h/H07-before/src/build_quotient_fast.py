from pathlib import Path
p=Path('src')
a=p.joinpath('cycle_quotient.inc').read_text()
x=a.index('bool build(');y=a.index('bool run(',x)
b=a[:x]+p.joinpath('quotient_fast.inc').read_text()+a[y:]
cover=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]
pair=cover+a+b.replace('namespace CycleQuotient {','namespace FastQuotient {')
pair+=r'''
int main(){
 read();Plan a,b,ro,rn;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();
 int loops=Input::read();a.assess();b.assess();
 const double end=cpu()+120.;
 bool dio=false,din=false;
 double old=0,fresh=0;
 for(int z=0;z<max(1,loops);++z){
  CycleQuotient::Map qo{};FastQuotient::Map qn{};double t=cpu();
  if(z&1){din=FastQuotient::build(qn,a,b,end);fresh+=cpu()-t;t=cpu();dio=CycleQuotient::build(qo,a,b,end);old+=cpu()-t;}
  else{dio=CycleQuotient::build(qo,a,b,end);old+=cpu()-t;t=cpu();din=FastQuotient::build(qn,a,b,end);fresh+=cpu()-t;}
  if(dio!=din)return 30;
  if(!dio)continue;
  if(qo.m!=qn.m||qo.raw!=qn.raw||!equal(qo.need,qo.need+qo.m,qn.need)||!equal(qo.who,qo.who+qo.m,qn.who))return 31;
  for(int i=1;i<=n;++i)if(qo.ids[i]!=qn.ids[i])return 32;
  auto same=[](auto a,auto b){return a.cost==b.cost&&a.g==b.g&&a.r==b.r;};
  for(int i=0;i<qo.m;++i){
     if(!same(qo.gain[i],qn.gain[i])||!same(qo.lower[i],qn.lower[i]))return 33;
     for(int j=0;j<qo.m;++j)if(!same(qo.mix[i][j],qn.mix[i][j])||!same(qo.loCross[i][j],qn.loCross[i][j]))return 34;
  }
 }
 bool o=CycleQuotient::run(ro,a,b,end,true),h=FastQuotient::run(rn,a,b,end,true);
 if(o!=h)return 35;
 if(o&&!equal(ro.a+1,ro.a+n+1,rn.a+1))return 36;
 if(!o)rn=a;
 printf("%d %.9f %.9f %d %d ",int(dio),old,fresh,FastQuotient::parts/(max(1,loops)+(dio?1:0)),FastQuotient::raw/(max(1,loops)+1));
 for(int i=1;i<=n;++i)printf("%d%c",rn.a[i]," \n"[i==n]);
}
'''
p.joinpath('QuotientFast-replay.cpp').write_text(pair)
for old,name in [('WeirBundle','WeirFlywheel'),('SeedRail','SeedRailFast')]:
 s=p.joinpath(old+'-live.cpp').read_text()
 assert s.count(a)==1
 s=s.replace(a,b)
 p.joinpath(name+'-live.cpp').write_text(s)
