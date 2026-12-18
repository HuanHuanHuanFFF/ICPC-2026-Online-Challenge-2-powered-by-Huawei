"""A different sparse proposal: disjoint/nested intervals admit even nonparallel true taxes."""
from pathlib import Path
import re
s=Path('src');module=(s/'ray_pack.inc').read_text()
i=module.index('bool run(Plan& out,const Plan&a,double stop){')
module=(module[:i]+(s/'laminar_pack.inc').read_text()+'\n}\n').replace('RayPack','LaminarPack')
a=(s/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+module+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool laminarOnce=false;
 if(!laminarOnce&&progress>.50&&n>=40&&end-now>.28){
    laminarOnce=true;Plan q;bool got=LaminarPack::run(q,best,min(end-.18,now+.077));
#ifndef LAMINAR_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++LaminarPack::adopted;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"LAMINAR offers %d windows %d pooled %d menus %d empty %d decode %d complete %d max %d wins %d adopt %d states %lld gain %.9f cpu %.8f\n",
 LaminarPack::offers,LaminarPack::windows,LaminarPack::bands,LaminarPack::menus,LaminarPack::zeroMenus,
 LaminarPack::decode,LaminarPack::passed,LaminarPack::maxSlots,LaminarPack::positives,LaminarPack::adopted,
 LaminarPack::states,LaminarPack::gain,LaminarPack::paid);''')
(s/'LaminarPack-live.cpp').write_text(a)
c,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert k==1
(s/'LaminarPack-clean.cpp').write_text(c)
r=(s/'RayPack-replay.cpp').read_text().split('int main(){',1)[1].replace('RayPack','LaminarPack').replace('RAYCASE','LAMINARCASE')
(s/'LaminarPack-replay.cpp').write_text(a.split('int main(){',1)[0]+'int main(){'+r)
