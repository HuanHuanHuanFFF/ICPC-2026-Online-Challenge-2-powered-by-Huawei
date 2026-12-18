from pathlib import Path
p=Path('src')
s=p.joinpath('CycleWeirFlex-live.cpp').read_text();i=s.index('void chained(double end){')
s=s[:i]+p.joinpath('cycle_quotient.inc').read_text()+p.joinpath('quotient_rack.inc').read_text()+s[i:]
a=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){';assert s.count(a)==1
import re
s=s.replace(a,r''' static int rackStage=0,splice=0;
 const double markers[]={.135,.256,.385,.51,.65,.755};
 if(rackStage<6&&progress>markers[rackStage]){
    ++rackStage;QuotientRack::capture(cur);
    if(rackStage%2==0)QuotientRack::capture(best);
 }
 if((splice==0?progress>.555:splice==1&&progress>.752)&&end-now>.29){
    ++splice;Plan q;
    if(QuotientRack::choose(q,best,min(end-.105,now+.061))&&q.value()>bestVal+1.e-13){
#ifndef QUOTIENT_RACK_CONTROL
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
#endif
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){''')
a='#ifdef TRACE_CWEIR'
s=s.replace(a,a+r'''
fprintf(stderr,"RACK refs %d trials %d promoted %d lift %.8f quotient %d SCCraw %d groups %d complete %d leaves %d paid %.8f\n",
QuotientRack::slots,QuotientRack::used,QuotientRack::taken,QuotientRack::lift,CycleQuotient::runs,CycleQuotient::raw,
CycleQuotient::parts,CycleQuotient::full,CycleQuotient::leaves,CycleQuotient::paid);
''')
p.joinpath('WeirBundle-live.cpp').write_text(s)
