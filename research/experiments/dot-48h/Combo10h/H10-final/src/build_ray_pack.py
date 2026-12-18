"""Add budgeted sparse paired closures to the same unmodified 4.52s parent."""
from pathlib import Path
import re
s=Path('src')
a=(s/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(s/'ray_pack.inc').read_text()+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool RayOnce=false;
 if(!RayOnce&&progress>.49&&n>=40&&end-now>.27){
    RayOnce=true;Plan q;bool got=RayPack::run(q,best,min(end-.18,now+.066));
#ifndef RAY_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++RayPack::adopted;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"RAYPACK offers %d windows %d rays %d menus %d empty %d decode %d complete %d max %d wins %d adopt %d states %lld gain %.9f cpu %.8f\n",
 RayPack::offers,RayPack::windows,RayPack::bands,RayPack::menus,RayPack::zeroMenus,
 RayPack::decode,RayPack::passed,RayPack::maxSlots,RayPack::positives,RayPack::adopted,
 RayPack::states,RayPack::gain,RayPack::paid);''')
(s/'RayPack-live.cpp').write_text(a)
c,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert k==1
(s/'RayPack-clean.cpp').write_text(c)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int k=Input::read();bool ok=false;if(k){
    vector<RayPack::Move> list;RayPack::Engine e(a);
    for(int i=0;i<k;++i){
       int l=Input::read(),r=Input::read();if(l>=r||l<1||r>n)return 2;
       RayPack::Move x;if(e.gen(l,r,x))list.push_back(x);
    }
    if((int)list.size()==k)ok=e.solve(list,q,cpu()+.53);
 }else ok=RayPack::run(q,a,cpu()+.3);
 if(!ok)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"RAYCASE %d %d %d %d %d %d %d %d %lld %.9f %.8f\n",ok,RayPack::offers,RayPack::bands,
 RayPack::menus,RayPack::decode,RayPack::passed,RayPack::maxSlots,RayPack::positives,
 RayPack::states,q.value()-a.value(),RayPack::paid);
}'''
(s/'RayPack-replay.cpp').write_text(r)
