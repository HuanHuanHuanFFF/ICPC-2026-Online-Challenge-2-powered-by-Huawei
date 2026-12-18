from pathlib import Path
import re
p=Path('src')
c=p.joinpath('slot_trellis.inc').read_text();i=c.index('bool dominates(');c=c[:i]+p.joinpath('long_relay_ports.inc').read_text()+c[i:]
a='if(mutant&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));';assert c.count(a)==1
c=c.replace(a,'''if(mutant>=3&&cpu()+.030<end)longRelayPorts(f,base,w,min(end-.014,cpu()+.064),mutant>=4);
 else if(mutant>0&&mutant<3&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));''')
r=r'''fprintf(stderr,"ARBRELAY raw %d proposedPair %d put %d joined %d span %d lost %d width %d sinks %d forks %d gain %d cpu %.8f\n",
SlotTrellis::relay_proposals,SlotTrellis::relay_pairs,SlotTrellis::relay_installed,SlotTrellis::relay_dual,
SlotTrellis::relay_length,SlotTrellis::relay_partial,SlotTrellis::width,SlotTrellis::completed,SlotTrellis::expanded,SlotTrellis::accepts,SlotTrellis::paid);'''
a=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+c
p.joinpath('LongRelay-replay.cpp').write_text(a+r'''
int main(){read();Plan a,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int w=Input::read(),cap=Input::read(),ms=Input::read(),mode=Input::read();if(!SlotTrellis::run(q,a,a,a,w,cap,cpu()+.001*ms,mode))q=a;'''+r+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+c+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);static bool relay=false;
 if(!relay&&progress>.39&&n>=50&&end-now>.38){
    relay=true;Plan q;const double st=cpu();int width=10;
    if(SlotTrellis::run(q,best,best,best,width,19,min(end-.106,st+.214),3)&&q.value()>bestVal+1.e-13){
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+'\n#ifdef TRACE_RELAY\n'+r+'\n#endif\n')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('LongRelay-live.cpp').write_text(s)
