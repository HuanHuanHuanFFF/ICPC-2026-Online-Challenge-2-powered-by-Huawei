"""True-fee/lattice DP over a sliding active-window frontier, independent of fixed membership cuts."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'sliding_fee_lattice.inc').read_text()+'\n'+a[i:]
old='int main(){read();cheap.c=1LL<<62;construct(0.);'
assert a.count(old)==1
new=r'''int main(){read();cheap.c=1LL<<62;construct(0.);
 if(n>13){
    Plan q;if(SlidingFees::compute(q,feasible?&best:nullptr,cpu()+.203)){
#ifndef FEEPATH_HOLD
       cur=q;retain();
#endif
    }
 }
'''
a=a.replace(old,new)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SLIDING_FEE offers %d graph %d width %d proof %d regular %d loose %d states %d floor %lld gcd %lld H %lld attempts %lld gain %.9f cpu %.8f\n",
 SlidingFees::tried,SlidingFees::bandsMade,SlidingFees::width,SlidingFees::anchored,SlidingFees::solved,SlidingFees::loose,
 SlidingFees::states,SlidingFees::baseCharge,SlidingFees::lattice,SlidingFees::budgetUnits,SlidingFees::edges,
 SlidingFees::lift,SlidingFees::duration);''')
(p/'SlidingFeeLattice-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'SlidingFeeLattice-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a;bool ok=SlidingFees::compute(a,nullptr,cpu()+.65);
 if(ok)for(int i=1;i<=n;++i)printf("%d%c",a.a[i]," \n"[i==n]);
 fprintf(stderr,"FRONTIER %d %d %d %d %d %d %lld %lld %lld %lld %.9f\n",ok,SlidingFees::width,SlidingFees::anchored,SlidingFees::solved,
 SlidingFees::loose,SlidingFees::states,SlidingFees::baseCharge,SlidingFees::lattice,SlidingFees::budgetUnits,SlidingFees::edges,SlidingFees::duration);
}
'''
(p/'SlidingFeeLattice-replay.cpp').write_text(r)
