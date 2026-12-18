"""Never lose the known feasible completion while opening a different direction from either endpoint."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'escort_front_v2.inc').read_text()+'\n'+a[i:]
q='anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(q)==1;a=a.replace(q,'anneal(now,now+(LIMIT-now)*fr,false);EscortFront::use(LIMIT);chained(LIMIT);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"ESCORT calls %d plans %d moves %d bestSpan %d seeded %d above %d paidWin %d choices %d shift %d swaps %d denied %d loss %.9f gain %.9f cpu %.8f\n",
 EscortFront::calls,EscortFront::plans,EscortFront::changed,EscortFront::farLift,EscortFront::seeded,EscortFront::above,EscortFront::paidWin,
 EscortFront::choices,EscortFront::shifted,EscortFront::swapped,EscortFront::denied,EscortFront::seedGap,EscortFront::gain,EscortFront::seconds);''')
(p/'EscortFrontV2-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'EscortFrontV2-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();bool got=EscortFront::draw(q,a,cpu()+.3);
 if(!got)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"ESCORTCASE %d %d %d %d %d %d %d %.9f\n",got,EscortFront::plans,EscortFront::changed,
 EscortFront::farLift,EscortFront::shifted,EscortFront::swapped,EscortFront::denied,q.value()-a.value());
}
'''
(p/'EscortFrontV2-replay.cpp').write_text(r)
