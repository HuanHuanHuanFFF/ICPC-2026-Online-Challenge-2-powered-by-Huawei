"""Search jointly compensating remote swaps, not profitable individual seams."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)')
a=a[:i]+(p/'seam_couple.inc').read_text()+'\n'+a[i:]
x=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(x)==1
a=a.replace(x,r''' static bool paired=false;
 if(!paired&&progress>.61&&n>=31&&end-now>.25){
    paired=true;Plan q;
    bool got=SeamCouple::run(q,best,min(end-.14,now+.085));
#ifndef SEAM_COUPLE_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++SeamCouple::taken;reset();
       for(int k=0;k<=n;++k)oldW[cur.a[k]]=W[cur.a[k]][cur.a[k+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+x)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SEAM_COUPLE tries %d offers %lld combos %lld valid %d writes %d bothBad %d overspent %d span %d gain %.9f cpu %.8f\n",
 SeamCouple::tried,SeamCouple::offers,SeamCouple::combos,SeamCouple::valid,SeamCouple::taken,
 SeamCouple::behindBoth,SeamCouple::overspent,SeamCouple::largest,SeamCouple::gain,SeamCouple::spent);''')
(p/'SeamCouple-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'SeamCouple-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();bool got=SeamCouple::run(q,a,cpu()+.3);if(!got)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"SEAMCASE %d %lld %lld %d %d %d %d %.9f %.9f\n",got,
 SeamCouple::offers,SeamCouple::combos,SeamCouple::valid,SeamCouple::behindBoth,SeamCouple::overspent,
 SeamCouple::largest,SeamCouple::gain,SeamCouple::spent);
}
'''
(p/'SeamCouple-replay.cpp').write_text(r)
