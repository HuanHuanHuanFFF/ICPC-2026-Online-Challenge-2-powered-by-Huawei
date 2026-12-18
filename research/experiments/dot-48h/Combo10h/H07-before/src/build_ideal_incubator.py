from pathlib import Path
p=Path('src')
a=(p/'NestedIdeal-live.cpp').read_text()
find='void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();'
assert a.count(find)==1
s=r'''
namespace Incubator {
Plan challenger;
bool supplied=false;
int tried,early,entered,loser,finished,won,keptShape,swapAt1,swapAt2,external;
double started,elapsed,gap,payoff,reverse;
struct Saved{
 Plan champion,tip;
 bool holds=false;
 double value=-1.e90;
 ~Saved(){if(holds&&value>bestVal){best=champion;bestVal=value;}}
 void enter(){
    champion=best;tip=cur;value=bestVal;holds=true;++entered;started=cpu();swapAt1=steps;
    Plan root=challenger;
#ifdef INCUBATOR_CLONE
    root=champion;
#endif
    gap=root.value()-value;loser+=gap<0;
#ifndef INCUBATOR_GLOBAL_GUARD
    best=cur=root;bestVal=root.value();
#else
    cur=root;
#endif
    reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
 void leave(){
    if(!holds)return;
    ++finished;swapAt2=steps;elapsed=cpu()-started;payoff=bestVal-value;
    int delta=0,p=n/2;
    bitset<N>x,y;for(int i=1;i<=p;++i)x.set(champion.a[i]),y.set(best.a[i]);delta=(x^y).count();keptShape+=delta>0;
    if(bestVal>value+1.e-13){++won;cur=best;}
    else{best=champion;bestVal=value;cur=tip;}
    holds=false;reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
};
}
'''
a=a.replace(find,s+find+'Incubator::Saved parked;int lane=0;')
r='double progress=(now-start)/(end-start);static bool weave=false;'
assert a.count(r)==1
a=a.replace(r,r'''
double progress=(now-start)/(end-start);
if(Incubator::supplied&&lane==0&&progress>.115&&progress<.23&&end-now>.90){
    lane=1;parked.enter();
}
if(lane==1&&progress>.335){lane=2;parked.leave();}
static bool weave=false;''')
r='''if(n>=70){
 double until=min(LIMIT-.74,now+min(.72,(LIMIT-now)*.167));
 Plan base=best,alt;int p=0,q=0;
 if(NestedIdeal::generate(alt,base,cheap,min(until-.045,now+.074),p,q)){
   ++NestedIdeal::promoted;
   double t=cpu();anneal(t,t+(until-t)*.47,false);Plan guard=best;
   cur=best=alt;bestVal=alt.value();reset();
   anneal(cpu(),until,false);
   if(bestVal<guard.value()){best=guard;bestVal=guard.value();}
   else NestedIdeal::lift=max(NestedIdeal::lift,bestVal-guard.value());
   cur=best;reset();
 }else OrthogonalIdeal::run(until);
}else if(n>=42)OrthogonalIdeal::run(min(LIMIT-.72,now+min(.69,(LIMIT-now)*.16)));
else anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'''
assert a.count(r)==1
a=a.replace(r,r'''
if(n>=55){
   ++Incubator::tried;double end=min(LIMIT-.79,now+(LIMIT-now)*fr),prep=min(end-.02,now+.082);
   const Plan root=best;Plan seed;int p=0,q=0;
   if(NestedIdeal::generate(seed,root,cheap,min(prep,now+.038),p,q))Incubator::challenger=seed,Incubator::supplied=true;
   else{
     OrthogonalIdeal::Seed alt;
     if(OrthogonalIdeal::draw(alt,root,cheap,cur,prep,0))Incubator::challenger=alt.p,Incubator::supplied=true;
   }
   if(Incubator::supplied)++Incubator::early;
   cur=best;reset();anneal(cpu(),end,false);
}else anneal(now,now+(LIMIT-now)*fr,false);
chained(LIMIT);''')
stat=r'''
fprintf(stderr,"INCUBATOR tried %d legal %d entered %d beganLower %d finish %d passed %d keptDifferent %d steps %d initGap %.8f payoff %.8f seconds %.8f\n",
  Incubator::tried,Incubator::early,Incubator::entered,Incubator::loser,Incubator::finished,Incubator::won,Incubator::keptShape,
  Incubator::swapAt2-Incubator::swapAt1,Incubator::gap,Incubator::payoff,Incubator::elapsed);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'IdealIncubator-live.cpp').write_text(a)
