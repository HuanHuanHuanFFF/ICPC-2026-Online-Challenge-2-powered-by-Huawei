"""Standalone nested-prefix stage on the original high-scoring late engine."""
from pathlib import Path
import re
p=Path('src')
a=(p/'CycleWeirFlex-live.cpp').read_text()
old=(p/'orthogonal_ideal.inc').read_text()
x=old.index('Bits prefix(');y=old.index('struct Window',x)
z=old.index('bool ideal(',y);w=old.index('bool draw(',z)
common='namespace OrthogonalIdeal { using Bits=bitset<N>;\n'+old[x:y]+old[z:w]+'\n}\n'
b=(p/'NestedEnvelope-live.cpp').read_text();i=b.index('namespace NestedIdeal {');j=b.index('int main(){',i)
stats=r'''
namespace NestFleet {
int offered,selected,below,confirmed,earlyPeak,shapeSaved;
double alternateGap,winningGain;
struct Guard{
 int l[N],r[N];
 Guard(const Plan&a,int p,int q){
   auto L=OrthogonalIdeal::prefix(a,p),H=OrthogonalIdeal::prefix(a,q);
   for(int i=1;i<=n;++i){l[i]=V[i].l;r[i]=V[i].r;
      if(L[i])V[i].r=min(V[i].r,p);
      else if(H[i])V[i].l=max(V[i].l,p+1),V[i].r=min(V[i].r,q);
      else V[i].l=max(V[i].l,q+1);
   }
 }
 ~Guard(){for(int i=1;i<=n;++i)V[i].l=l[i],V[i].r=r[i];}
};
void spin(double begin,double end,double fallback){
 if(n<53||begin+.075>=end){anneal(cpu(),fallback,false);return;}
 Plan seed,old=best;int p=0,q=0;++offered;
 if(!NestedIdeal::generate(seed,old,cheap,min(end-.09,begin+.078),p,q)){
    cur=best;reset();anneal(cpu(),fallback,false);return;
 }
 ++selected;double t=cpu();
 cur=best;reset();anneal(t,t+(end-t)*.47,false);Plan high=best;
 double diff=seed.value()-high.value();below+=diff<0;alternateGap=min(alternateGap,diff);
 cur=best=seed;bestVal=seed.value();
 if(cpu()+.085<end){
    Guard hold(seed,p,q);reset();t=cpu();anneal(t,min(end-.025,t+.048),false);
 }
 reset();anneal(cpu(),end,false);
 shapeSaved+=(OrthogonalIdeal::prefix(best,p)!=OrthogonalIdeal::prefix(high,p)&&OrthogonalIdeal::prefix(best,q)!=OrthogonalIdeal::prefix(high,q));
 if(bestVal>high.value()+1.e-13){++confirmed;winningGain=max(winningGain,bestVal-high.value());}
 else best=high,bestVal=high.value();
 cur=best;reset();
}
}
'''
x=a.index('int main(){');a=a[:x]+common+b[i:j]+stats+a[x:]
old='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(old)==1
a=a.replace(old,r'''initSpan();double now=cpu();NestFleet::spin(now,min(LIMIT-.70,now+min(.64,(LIMIT-now)*.151)),now+(LIMIT-now)*fr);chained(LIMIT);''')
s=r'''
fprintf(stderr,"NESTFLEET offered %d cold %d lower %d warmWins %d bothDifferent %d init %.8f gain %.8f bounds %d proved %d newChoices %d\n",NestFleet::offered,NestFleet::selected,NestFleet::below,NestFleet::confirmed,NestFleet::shapeSaved,NestFleet::alternateGap,NestFleet::winningGain,NestedIdeal::boundCuts,NestedIdeal::certified,NestedIdeal::upperImproved);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+s)
a,c=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert c==1
a,c=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert c==7
(p/'NestedSweep-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'NestedSweep-clean.cpp').write_text(b)
