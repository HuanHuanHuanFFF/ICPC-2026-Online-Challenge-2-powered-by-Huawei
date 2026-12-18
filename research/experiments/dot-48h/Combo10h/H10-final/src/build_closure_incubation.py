"""Offline-only warm seeds and work-matched continuation with an optional weaker closed shape."""
from pathlib import Path
p=Path('src')
raw=(p/'CycleWeirFlex-live.cpp').read_text()
warms=raw.replace('int main(){read();cheap.c=', 'int main(){read();LIMIT=Input::read()*0.001;cheap.c=',1)
(p/'ClosureShortRoot.cpp').write_text(warms)
head=raw.split('int main(){',1)[0]
replay=head+r'''
int main(){
 read();
 Plan q;
 for(int t=1;t<=n;++t)q.a[t]=Input::read();
 int slot=Input::read();
 LIMIT=cpu()+slot*.001;
 q.assess();
 cur=q;cheap=q;retain();
 if(n>1&&feasible){
   for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
   cur=best;reset();lists(Q+n*85000.);
   initSpan();double t=cpu();
   anneal(t,t+(LIMIT-t)*.10,false);
   chained(LIMIT);
 }
 auto& res=feasible?best:cheap;
 for(int t=1;t<=n;++t)printf("%d%c",res.a[t]," \n"[t==n]);
}'''
(p/'ClosureCapsule.cpp').write_text(replay)
# Stop comparing against the old incumbent only in this offline probe. Keep all hard
# physical checks, and require the selected word to be a nonempty closed switch.
weak=(p/'QuotientClosure-replay.cpp').read_text()
for q in ('double high=a.value()','double high=winning?exactRoot.value():a.value()'):
 assert q in weak
 weak=weak.replace(q,q.replace('a.value()','-1.e80'))
(p/'ClosureWeakProbe.cpp').write_text(weak)
