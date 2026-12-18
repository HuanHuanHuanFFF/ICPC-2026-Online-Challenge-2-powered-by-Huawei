"""Integrate one variable-cut, true-budget interval trellis into the exact 911.916 parent."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(p/'interval_spine.inc').read_text()+'\n'+a[i:]
s=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(s)==1
a=a.replace(s,r''' static bool ledger=false;
 if(!ledger&&progress>.54&&n>=29&&end-now>.31){
    ledger=true;Plan q;
    bool got=IntervalSpine::run(q,best,min(end-.22,now+.146),int(scanned%11));
#ifndef SPINE_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+s)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SPINE calls %d moves %lld links %lld cuts %lld clips %lld finish %d wins %d joins %lld compensated %lld changed %d maxPerStart %d gain %.12f cpu %.8f\n",
 IntervalSpine::attempted,IntervalSpine::created,IntervalSpine::work,IntervalSpine::uppers,IntervalSpine::clipped,
 IntervalSpine::done,IntervalSpine::changed,IntervalSpine::joined,IntervalSpine::bothComp,IntervalSpine::many,IntervalSpine::maxWidth,
 IntervalSpine::gain,IntervalSpine::duration);''')
(p/'IntervalSpine-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'IntervalSpine-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a;
 for(int t=1;t<=n;++t)if(scanf("%d",&a.a[t])!=1)a.a[t]=t;
 a.assess();Plan q;bool ok=IntervalSpine::run(q,a,cpu()+.40,1);
 if(!ok)q=a;
 for(int t=1;t<=n;++t)printf("%d%c",q.a[t]," \n"[t==n]);
 fprintf(stderr,"SPINECASE %d %d %lld %lld %lld %d %lld %lld %d %.12f %.8f\n",ok,IntervalSpine::done,
   IntervalSpine::created,IntervalSpine::work,IntervalSpine::clipped,IntervalSpine::changed,IntervalSpine::joined,
   IntervalSpine::bothComp,IntervalSpine::many,IntervalSpine::gain,IntervalSpine::duration);
}
'''
# Use the same buffered reader for anything following the input.
r=r.replace('if(scanf("%d",&a.a[t])!=1)a.a[t]=t;','{int s=Input::read();a.a[t]=s?s:t;}')
(p/'IntervalSpine-replay.cpp').write_text(r)
