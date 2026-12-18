"""Compile mutually enabled legal composites, including infeasible-single controls."""
from pathlib import Path
import re
s=Path('src')
a=(s/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(s/'dependent_swap.inc').read_text()+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool dependOnce=false;
 if(!dependOnce&&progress>.54&&n>=42&&m>0&&end-now>.30){
    dependOnce=true;Plan q;DependentSwap::Finder f(best);
    bool got=f.solve(q,min(end-.18,now+.079));
#ifndef DEPENDENT_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++DependentSwap::applied;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"DEPSWAP generated %d blocked %d incompatible_multiples %d complete %d oneWin %d bothWin %d adopt %d tested %lld joint %lld over %lld adjacent %lld cross %lld gain %.9f cpu %.8f\n",
 DependentSwap::generated,DependentSwap::missing,DependentSwap::large,DependentSwap::finishes,
 DependentSwap::oneDebt,DependentSwap::bothDebt,DependentSwap::applied,DependentSwap::tried,DependentSwap::feasiblePairs,
 DependentSwap::over,DependentSwap::adjacent,DependentSwap::nonzero,DependentSwap::gain,DependentSwap::used);''')
(s/'DependentSwap-live.cpp').write_text(a)
c,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert k==1
(s/'DependentSwap-clean.cpp').write_text(c)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 DependentSwap::Finder f(a);bool ok=f.solve(q,cpu()+.56);if(!ok)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"DEPCASE %d %d %d %d %d %d %d %lld %lld %lld %lld %lld %.9f %.8f\n",
 ok,DependentSwap::generated,DependentSwap::missing,DependentSwap::large,DependentSwap::finishes,
 DependentSwap::oneDebt,DependentSwap::bothDebt,DependentSwap::tried,DependentSwap::feasiblePairs,
 DependentSwap::over,DependentSwap::adjacent,DependentSwap::nonzero,DependentSwap::gain,DependentSwap::used);
}
'''
(s/'DependentSwap-replay.cpp').write_text(r)
