"""Force a bounded exact interpolated ideal from two plans, then really decode full order."""
from pathlib import Path
import re
p=Path('src');a=(p/'ShadowBudget-live.cpp').read_text()
start=a.index('namespace ShadowFrontier {');last=a.index('void chained(double end)')
a=a[:start]+a[last:]
a,count=re.subn(r'fprintf\(stderr,"SHADOW calls .*?ShadowFrontier::paid\);\n','',a,flags=re.S);assert count==1
i=a.index('void chained(double end)')
a=a[:i]+(p/'companion_ideals.inc').read_text()+'\n'+a[i:]
start=a.index(' static bool gate=false;');end=a.index(' Flux::capture(progress);',start)
a=a[:start]+r''' static bool gate=false;
 if(!gate&&progress>.51&&n>=33&&end-now>.33){
    gate=true;CompanionIdeals::take(min(end-.18,now+.153));
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+a[end:]
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"COMPANION offered %d ideals %d full %d wins %d distance %d repairs %d gain %.9f cpu %.8f\n",CompanionIdeals::offered,CompanionIdeals::coherent,
 CompanionIdeals::complete,CompanionIdeals::promote,CompanionIdeals::peak,CompanionIdeals::wide,CompanionIdeals::scoreGain,CompanionIdeals::paid);''')
(p/'CompanionIdeals-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'CompanionIdeals-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 for(int i=1;i<=n;++i){int x=Input::read();b.a[i]=x?x:a.a[i];}
 a.assess();b.assess();CompanionIdeals::Deal d;
 bool got=CompanionIdeals::tryAll(q,d,a,b,cpu()+.42);if(!got)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"COMPCASE %d %d %d %d %d %d %d %.9f %.8f\n",got,CompanionIdeals::offered,CompanionIdeals::coherent,
 CompanionIdeals::complete,d.cut,d.k,d.shift,q.value()-a.value(),CompanionIdeals::paid);
}
'''
(p/'CompanionIdeals-replay.cpp').write_text(r)
