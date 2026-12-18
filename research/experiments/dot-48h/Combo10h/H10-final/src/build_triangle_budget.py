from pathlib import Path
import re
p=Path('src');a=(p/'SmithFence-live.cpp').read_text()
i=a.index('int main(){')
a=a[:i]+(p/'triangle_budget.inc').read_text()+a[i:]
old='''#if defined SMITH_HOLD
 SmithFence::run(cpu()+.026,false,false);
#elif defined SMITH_NOWIN
 SmithFence::run(cpu()+.026,true,false);
#else
 SmithFence::run(cpu()+.026,true,true);
#endif'''
assert a.count(old)==1
a=a.replace(old,r'''#ifdef TRIANGLE_KEEP
 TriangleBudget::run(cpu()+.076,false);
#else
 TriangleBudget::run(cpu()+.076,true);
#endif''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"TRIANGLE_FENCE cases %d applied %d cycles %d edges %d rank %d edf %d tight %d base %lld mandatory %lld packed %lld residual %lld gain %.8f cpu %.8f\n",
 TriangleBudget::tested,TriangleBudget::applied,TriangleBudget::tupleCount,TriangleBudget::newEdges,TriangleBudget::extraBounds,
 TriangleBudget::edfWithin,TriangleBudget::certShrink,TriangleBudget::baseFee,TriangleBudget::mandatoryFee,TriangleBudget::packedFee,
 TriangleBudget::remaining,TriangleBudget::gain,TriangleBudget::cpuUsed);''')
(p/'TriangleBudget-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'TriangleBudget-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();auto q=make_unique<TriangleBudget::Model>();bool ok=q->build(cpu()+.2);
SmithFence::Law e;bool found=ok&&q->constraints(e,cpu()+.21);
Plan v;bool best=false;
if(found)for(int i=0;i<3;++i){Plan a;if(e.edf(a,i,cpu()+.2)&&a.c<=B&&(!best||a.value()>v.value()))v=a,best=true;}
if(best)for(int i=1;i<=n;++i)printf("%d%c",v.a[i]," \n"[i==n]);
fprintf(stderr,"TRICASE %d %d %d %lld %lld %lld %lld %d %d\n",ok,found,best,q->original,q->strained,q->pack,q->left,
 TriangleBudget::newEdges,TriangleBudget::extraBounds);
}
'''
(p/'TriangleBudget-replay.cpp').write_text(r)
