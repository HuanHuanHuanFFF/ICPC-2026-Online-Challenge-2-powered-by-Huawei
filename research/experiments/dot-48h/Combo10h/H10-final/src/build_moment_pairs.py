from pathlib import Path
import re
p=Path('src');a=(p/'AffineLease-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'moment_pairs.inc').read_text()+a[i:]
needle='''Plan lease;if(AffineLease::run(lease,best,min(LIMIT-.45,cpu()+.033))){
#ifndef LEASE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,r'''Plan lease;if(MomentPairs::run(lease,best,min(LIMIT-.45,cpu()+.047))){
#ifndef MOMENT_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"MOMENT_PAIRS cuts %d raw %d exactMatch %d geometric %d feasible %d accepted %d discarded %d span %d both %d gain %.8f time %.8f\n",
 MomentPairs::windows,MomentPairs::candidates,MomentPairs::balanced,MomentPairs::geom,MomentPairs::feasible,
 MomentPairs::confirmed,MomentPairs::discarded,MomentPairs::sideShift,MomentPairs::coupled,MomentPairs::gain,MomentPairs::spend);''')
(p/'MomentPairs-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('constexpr int WIDE=34;');j=b.index('bool validate(const Plan&q){',i)
b=b[:i]+b[j:]
i=b.index('struct Problem {');j=b.index('namespace MomentPairs {',i);b=b[:i]+'}\n'+b[j:]
(p/'MomentPairs-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
const int trials=Input::read();
if(trials>0){MomentPairs::View x(a);
 for(int i=0;i<trials;++i){
    array<int,4>pos,next;
    for(int&p:pos)p=Input::read();for(int&q:next)q=Input::read();
    TrioLabel:
    auto d=x.delta(pos,next);
    printf("%lld %d %d\n",d.c,d.g,d.r);
 }
 return 0;
}
const bool ok=MomentPairs::run(out,a,cpu()+.16);
const auto&q=ok?out:a;
for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"MOMENTCASE %d %d %d %d %d\n",ok,MomentPairs::windows,MomentPairs::balanced,MomentPairs::accepted,MomentPairs::coupled);
}
'''
r=r.replace('    TrioLabel:\n','').replace('MomentPairs::accepted','MomentPairs::confirmed')
(p/'MomentPairs-replay.cpp').write_text(r)
