"""Physically force paired cross-cut travelers, then give a lower-scoring region a matched local run."""
from pathlib import Path
import re
p=Path('src');a=(p/'ShadowBudget-live.cpp').read_text()
def edit(x,y):
 global a
 assert a.count(x)==1,x
 a=a.replace(x,y)
edit('''    if(hard&&!P.empty()){
       auto p=P[0];int x=p.x,mid=(p.from+p.to)/2;
       if(p.to<p.from)V[x].r=min(V[x].r,mid);
       if(p.to>p.from)V[x].l=max(V[x].l,mid+1);
    }''','''    if(hard)for(size_t j=0;j<min(size_t(2),P.size());++j){
       auto p=P[j];int x=p.x,mid=(p.from+p.to)/2;
       if(p.to<p.from)V[x].r=min(V[x].r,mid);
       if(p.to>p.from)V[x].l=max(V[x].l,mid+1);
    }''')
edit('bool run(Plan& q,const Plan& a,const Plan& scout,double stop,bool locked){',
     'bool run(Plan& q,const Plan& a,const Plan& scout,double stop,bool locked,vector<Proposal>*br=nullptr){')
edit('    Window hold(a,trace,3,locked);','    Window hold(a,trace,3,locked);\n    if(br)*br=trace;')
needle='void chained(double end)'
i=a.index(needle)
a=a[:i]+r'''
namespace ShadowIncubator {
int fresh,actual,below,won,witness,kept,forcedDelta,overspent;
double minLoss,isolated,beats,time;
struct Hold{
  int who[2]{},L[2]{},R[2]{};
  Hold(const vector<ShadowFrontier::Proposal>& p){
    for(size_t j=0;j<min(size_t(2),p.size());++j){
       auto z=p[j];int x=who[j]=z.x,mid=(z.from+z.to)/2;
       L[j]=V[x].l;R[j]=V[x].r;
       if(z.to<z.from)V[x].r=min(V[x].r,mid);
       else V[x].l=max(V[x].l,mid+1);
    }
  }
  ~Hold(){for(int j=0;j<2;++j)if(who[j]){V[who[j]].l=L[j];V[who[j]].r=R[j];}}
};
int measure(const Plan&q,const vector<ShadowFrontier::Proposal>& pr){
   int ix[N];for(int i=1;i<=n;++i)ix[q.a[i]]=i;
   int k=0;for(size_t j=0;j<min(size_t(2),pr.size());++j){
      auto v=pr[j];int m=(v.from+v.to)/2;
      k+=v.to<v.from?ix[v.x]<=m:ix[v.x]>m;
   }
   return k;
}
bool explore(Plan& seedPlan,vector<ShadowFrontier::Proposal>&pr,const Plan&a,const Plan&scout,double until){
 ++fresh;
 if(!ShadowFrontier::run(seedPlan,a,scout,until,true,&pr))return false;
 if(seedPlan.c>B){++overspent;return false;}
 if(pr.size()<2||measure(seedPlan,pr)!=2)return false;
 ++actual;
 below+=seedPlan.value()<a.value();minLoss=min(minLoss,seedPlan.value()-a.value());
 forcedDelta=max(forcedDelta,abs(pr[0].to-pr[0].from));return true;
}
void pay(const Plan& start,const vector<ShadowFrontier::Proposal>&pr,double s,bool shield){
 cur=best=start;bestVal=start.value();reset();const double t=cpu();
 if(shield&&s>.032){
    Hold lock(pr);reset();anneal(t,t+s*.37,false);
 }
 cur=best;reset();anneal(cpu(),t+s,false);
}
void use(double end){
 const double t=cpu();
 if(end-t<.43)return;
 Plan parked=best,scout=cur,next;
 vector<ShadowFrontier::Proposal> pr;
 if(!explore(next,pr,parked,scout,t+.102))return;
 double alloc=min(.086,.40*(end-cpu()-.12));
 if(alloc<.026)return;
 const uint64_t rng0=seed;
 pay(parked,pr,alloc,false);
 Plan control=best;const uint64_t rng1=seed;seed=rng0;
#ifdef INCUBATOR_HOLD
 pay(parked,pr,alloc,false);
#else
 pay(next,pr,alloc,true);
#endif
 const double v=bestVal,sc=bestVal-control.value();
 isolated=max(isolated,v-next.value());kept+=measure(best,pr)>0;
 if(sc>1.e-13){++won;witness+=measure(best,pr)>0;beats=max(beats,sc);}
 else best=control,bestVal=control.value(),seed=rng1;
 cur=best;reset();
 for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
 time+=cpu()-t;
}
}
'''+a[i:]
start=a.index(' static bool gate=false;');end=a.index(' Flux::capture(progress);',start)
a=a[:start]+r''' static bool gate=false;
 if(!gate&&progress>.47&&n>=33&&end-now>.48){
    gate=true;ShadowIncubator::use(end);
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+a[end:]
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"INCUBATOR tried %d built %d below %d win %d bridgeWin %d keeps %d span %d lost %.9f isolated %.9f net %.9f cpu %.8f\n",
 ShadowIncubator::fresh,ShadowIncubator::actual,ShadowIncubator::below,ShadowIncubator::won,ShadowIncubator::witness,
 ShadowIncubator::kept,ShadowIncubator::forcedDelta,ShadowIncubator::minLoss,ShadowIncubator::isolated,
 ShadowIncubator::beats,ShadowIncubator::time);''')
(p/'ShadowIncubator-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'ShadowIncubator-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,scout,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 for(int i=1;i<=n;++i){int x=Input::read();scout.a[i]=x?x:a.a[i];}
 a.assess();scout.assess();Plan parked=a;vector<ShadowFrontier::Proposal> rail;
 for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 lists(Q+n*85000.);initSpan();
 bool found=ShadowIncubator::explore(q,rail,a,scout,cpu()+.45);
 if(!found)q=parked;
 // Emit costs and all three snapshots for an independent same-root checker.
 printf("%d ",found);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 uint64_t x=seed;ShadowIncubator::pay(a,rail,.093,false);Plan ctl=best;
 for(int i=1;i<=n;++i)printf("%d%c",ctl.a[i]," \n"[i==n]);
 seed=x;ShadowIncubator::pay(q,rail,.093,found);Plan trial=best;
 for(int i=1;i<=n;++i)printf("%d%c",trial.a[i]," \n"[i==n]);
 fprintf(stderr,"INCUBCASE %d %d %d %d %d %.12f %.12f %.12f %.12f %d\n",found,
 ShadowIncubator::measure(q,rail),ShadowIncubator::measure(ctl,rail),ShadowIncubator::measure(trial,rail),ShadowIncubator::forcedDelta,
 a.value(),q.value(),ctl.value(),trial.value(),SlidingFees::prices);
}
'''
(p/'ShadowIncubator-replay.cpp').write_text(r)
