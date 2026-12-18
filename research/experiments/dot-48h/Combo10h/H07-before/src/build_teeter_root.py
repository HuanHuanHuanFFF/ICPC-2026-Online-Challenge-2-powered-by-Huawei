from pathlib import Path
import re
p=Path('src');c=p.joinpath('teeter_root.inc').read_text()
status=r'''fprintf(stderr,"TEETER domains %d tried %d done %d geoFail %d budgetFail %d timeFail %d L %d R %d totalCPU %.8f runCPU %.8f\n",
TeeterRoot::prepared,TeeterRoot::started,TeeterRoot::constructed,TeeterRoot::failedGate,TeeterRoot::failedBudget,TeeterRoot::timeout,
TeeterRoot::leftSteps,TeeterRoot::rightSteps,TeeterRoot::spent,TeeterRoot::constructCPU);'''
r=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+c
p.joinpath('TeeterRoot-replay.cpp').write_text(r+r'''
int main(){read();int trials=Input::read(),mode=Input::read(),ms=Input::read();Plan out;
 bool ok=TeeterRoot::run(out,trials,mode,cpu()+.001*ms);'''+status+r'''
 if(ok)for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text()
i=s.index('void chained(double end){');s=s[:i]+c+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);static bool pal=false;
 if(!pal&&progress>.25&&n>=33&&end-now>.55){
    pal=true;Plan t;const double q=cpu(),stop=min(end-.22,q+.161);
    int style=1;
#ifdef TEETER_ONE
    style=0;
#endif
    if(TeeterRoot::run(t,4,style,min(q+.077,stop-.065))){
       const auto seed0=seed;cur=t;retain();reset();
       anneal(cpu(),stop,false);
       seed=seed0;cur=best;reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+'\n#ifdef TRACE_TEETER\n'+status+'\n#endif\n')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('TeeterRoot-live.cpp').write_text(s)
