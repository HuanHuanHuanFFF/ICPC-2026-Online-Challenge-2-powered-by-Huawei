from pathlib import Path
import re
p=Path('src');a=(p/'ForcedProjection-live.cpp').read_text();i=a.index('int main(){')
a=a[:i]+(p/'joint_docks.inc').read_text()+a[i:]
needle='''Plan lease;if(MacroAffine::run(lease,best,min(LIMIT-.45,cpu()+.066))){
#ifndef MACRO_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,r'''Plan lease;if(JointDocks::run(lease,best,min(LIMIT-.45,cpu()+.065))){
#ifndef DOCKS_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"JOINT_DOCKS offered %d banks %d products %d injected %d legal %d new %d jointlyAbove %d selected %d over %d maxPairs %d gain %.8f fromSolo %.8f seconds %.8f\n",
 JointDocks::offered,JointDocks::banks,JointDocks::paired,JointDocks::forced,JointDocks::validPairs,JointDocks::newArcs,JointDocks::coupled,
 JointDocks::won,JointDocks::oversize,JointDocks::maxPairs,JointDocks::lift,JointDocks::fromSingle,JointDocks::paid);''')
(p/'JointDocks-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('vector<int> group(const Plan&a,const Cursor&C,int pass)');j=b.index('namespace MacroAffine {',i);b=b[:i]+'}\n'+b[j:]
i=b.index('namespace MacroAffine {');j=b.index('namespace ForcedProjection {',i);b=b[:i]+b[j:]
i=b.index('bool run(Plan&out,const Plan&a,const MacroAffine::Lease& slot');j=b.index('namespace JointDocks {',i);b=b[:i]+'}\n'+b[j:]
(p/'JointDocks-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read();bool ok=false;
if(k){
 vector<int> s(k);for(int&q:s)q=Input::read();JointDocks::Dock d;
 if(d.make(a,s))ok=d.run(out,a,cpu()+.16,a.value());
}else ok=JointDocks::run(out,a,cpu()+.18);
const auto&q=ok?out:a;
for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"DOCKCASE %d %d %d %d %d %d\n",ok,JointDocks::banks,JointDocks::paired,JointDocks::forced,JointDocks::newArcs,JointDocks::coupled);
}
'''
(p/'JointDocks-replay.cpp').write_text(r)
