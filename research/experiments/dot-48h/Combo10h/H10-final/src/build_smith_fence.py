from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text();i=a.index('int main(){')
a=a[:i]+(p/'smith_fence.inc').read_text()+a[i:]
old='int main(){read();cheap.c=1LL<<62;construct(0.);'
assert a.count(old)==1
a=a.replace(old,r'''int main(){read();cheap.c=1LL<<62;
#if defined SMITH_HOLD
 SmithFence::run(cpu()+.026,false,false);
#elif defined SMITH_NOWIN
 SmithFence::run(cpu()+.026,true,false);
#else
 SmithFence::run(cpu()+.026,true,true);
#endif
construct(0.);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SMITH_FENCE checked %d minFee %lld charged %lld slack %lld exact %d forced %d tightened %d edf %d within %d rejected %d bad %d seeded %d gain %.8f cpu %.8f\n",SmithFence::checked,SmithFence::minCost,SmithFence::forcedCharge,SmithFence::allowance,
 SmithFence::exactSeen,SmithFence::forced,SmithFence::tightened,SmithFence::edfValid,SmithFence::scored,SmithFence::dropped,
 SmithFence::cycleBad,SmithFence::seeded,SmithFence::gain,SmithFence::spent);''')
a,k=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert k==1
a,k=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert k==7
(p/'SmithFence-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'SmithFence-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();SmithFence::Law law;Plan q,root;bool ok=law.init(cpu()+.15);double s=-1.e90;
if(ok)for(int k=0;k<4;++k)if(law.edf(q,k,cpu()+.15)&&q.c<=B&&q.value()>s)root=q,s=q.value();
ok=s>-1.e80;
if(ok)for(int i=1;i<=n;++i)printf("%d%c",root.a[i]," \n"[i==n]);
fprintf(stderr,"SMITHCASE %d %d %d %lld %lld %lld\n",ok,SmithFence::forced,SmithFence::cycleBad,SmithFence::minCost,SmithFence::forcedCharge,SmithFence::allowance);
}
'''
(p/'SmithFence-replay.cpp').write_text(r)
