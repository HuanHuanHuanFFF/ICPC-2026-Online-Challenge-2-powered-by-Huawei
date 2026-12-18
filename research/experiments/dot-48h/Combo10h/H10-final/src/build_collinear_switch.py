"""Decode a full 250-switch chain under exact collinear fee differences, not enumerating 2^250."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(p/'collinear_switch.inc').read_text()+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool chainSwitch=false;
 if(!chainSwitch&&progress>.55&&n>=50&&end-now>.31){
    chainSwitch=true;Plan q;bool got=CollinearSwitch::run(q,best,min(end-.20,now+.120));
#ifndef COLLINEAR_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++CollinearSwitch::visited;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''.replace('oldW[cur.a[j]]=W[cur.a[j+1]];','oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];')+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"COLLINEAR offered %d complete %d switches %d direct %d all %d applied %d supporting %lld nonlocal %d gain %.9f cpu %.8f\n",
 CollinearSwitch::offered,CollinearSwitch::complete,CollinearSwitch::changed,CollinearSwitch::fired,CollinearSwitch::closed,
 CollinearSwitch::visited,CollinearSwitch::states,CollinearSwitch::extraEdges,CollinearSwitch::gain,CollinearSwitch::paid);''')
(p/'CollinearSwitch-live.cpp').write_text(a)
s,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'CollinearSwitch-clean.cpp').write_text(s)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();
 int l=Input::read(),r=Input::read(),k=Input::read(),m=Input::read();
 bool ok;
 if(l){if(k<1||m<1||m>250||r<l+k*m||r+k*m-1>n)return 2;
    CollinearSwitch::Game t(a,{l,r,k,m,0.});ok=t.solve(q,cpu()+.54);
 }else ok=CollinearSwitch::run(q,a,cpu()+.3);
 if(!ok)q=a;
 for(int j=1;j<=n;++j)printf("%d%c",q.a[j]," \n"[j==n]);
 fprintf(stderr,"COLLINEARCASE %d %d %d %d %d %lld %d %.9f %.8f\n",ok,CollinearSwitch::offered,
 CollinearSwitch::complete,CollinearSwitch::changed,CollinearSwitch::closed,CollinearSwitch::states,
 CollinearSwitch::extraEdges,q.value()-a.value(),CollinearSwitch::paid);
}
'''
(p/'CollinearSwitch-replay.cpp').write_text(r)
