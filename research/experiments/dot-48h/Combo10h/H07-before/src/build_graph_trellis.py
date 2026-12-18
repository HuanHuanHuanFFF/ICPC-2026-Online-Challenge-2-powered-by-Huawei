from pathlib import Path
import re
p=Path('src')
c=p.joinpath('slot_trellis.inc').read_text();i=c.index('bool dominates(');c=c[:i]+p.joinpath('graph_ports.inc').read_text()+c[i:]
a='if(mutant&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));'
assert c.count(a)==1
c=c.replace(a,
'''if(mutant>=3&&cpu()+.017<end)graphPorts(f,base,w,min(end-.009,cpu()+.037),mutant==4);
 else if(mutant>0&&mutant<3&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));''')
stats=r'''fprintf(stderr,"GGRAPH seen %d fed %d loop %d extra %d width %d sinks %d labels %d gains %d paid %.8f\n",
 SlotTrellis::graph_cycles,SlotTrellis::graph_accepted,SlotTrellis::graph_max,SlotTrellis::countExtra,SlotTrellis::width,
 SlotTrellis::completed,SlotTrellis::expanded,SlotTrellis::accepts,SlotTrellis::paid);'''
a=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+c
p.joinpath('GraphTrellis-replay.cpp').write_text(a+r'''
int main(){read();Plan a;for(int j=1;j<=n;++j)a.a[j]=Input::read();a.assess();
 int w=Input::read(),m=Input::read(),ms=Input::read(),k=Input::read();Plan q;
 if(!SlotTrellis::run(q,a,a,a,w,m,cpu()+.001*ms,k))q=a;'''+stats+r'''
 for(int j=1;j<=n;++j)printf("%d%c",q.a[j]," \n"[j==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+c+s[i:]
k='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(k)==1
s=s.replace(k,r'''double progress=(now-start)/(end-start);static bool graph=false;
 if(!graph&&progress>.43&&n>=38&&end-now>.345){
    graph=true;Plan q;const double st=cpu();int mode=3;
#ifdef SLOT_GRAPH_RANDOM
    mode=2;
#elif defined(SLOT_GRAPH_PAIR)
    mode=1;
#endif
    if(SlotTrellis::run(q,best,best,best,11,19,min(end-.084,st+.143),mode)&&q.value()>bestVal+1.e-13){
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
k='auto& res=feasible?best:cheap;';s=s.replace(k,k+'\n#ifdef TRACE_SLOT_GRAPH\n'+stats+'\n#endif\n')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('GraphTrellis-live.cpp').write_text(s)
