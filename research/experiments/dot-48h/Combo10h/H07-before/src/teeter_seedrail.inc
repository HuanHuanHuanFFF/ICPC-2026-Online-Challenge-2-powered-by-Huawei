namespace SeedRail {
int calls,standalone,fragile,led,changed,combined;double startGap,endGap,comboGap;
void spin(double end){
 const double start=cpu();if(start+.027>=end||n<29||!feasible)return;
 ++calls;Plan donor;
 const bool found=TeeterRoot::run(donor,3,1,min(end-.018,start+.060));
 if(!found){cur=best;reset();anneal(cpu(),end,false);return;}
 ++standalone;
 const double now=cpu(),share=(end-now)*.53;const Plan initial=best;
 startGap=donor.value()-initial.value();
 // A legal alternate gets its own continuation, without having to beat the incumbent first.
 cur=best;reset();anneal(now,now+share,false);Plan a=best;
 best=donor;bestVal=donor.value();cur=donor;reset();
 anneal(cpu(),end-.023,false);Plan b=best;
 endGap=b.value()-a.value();if(endGap>1.e-13)++led;
 for(int i=1;i<=n;++i)changed+=a.a[i]!=b.a[i];
 if(a.value()>bestVal){best=a;bestVal=a.value();}
 const double before=bestVal;Plan q;
 if(CycleQuotient::run(q,a,b,end)){
    ++combined;comboGap=q.value()-before;
#ifndef SEEDRAIL_NO_COMBO
    if(q.value()>bestVal+1.e-13){best=q;bestVal=q.value();}
#endif
 }
 cur=best;reset();
}
}
