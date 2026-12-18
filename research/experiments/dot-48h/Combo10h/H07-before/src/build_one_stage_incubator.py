from pathlib import Path
import re
p=Path('src');a=(p/'IdealIncubator-live.cpp').read_text()
i=a.index('namespace NestedIdeal {');j=a.index('int main(){',i)
a=a[:i]+a[j:]
src='''   const Plan root=best;Plan seed;int p=0,q=0;
   if(NestedIdeal::generate(seed,root,cheap,min(prep,now+.038),p,q))Incubator::challenger=seed,Incubator::supplied=true;
   else{
     OrthogonalIdeal::Seed alt;
     if(OrthogonalIdeal::draw(alt,root,cheap,cur,prep,0))Incubator::challenger=alt.p,Incubator::supplied=true;
   }'''
assert a.count(src)==1
a=a.replace(src,r'''   const Plan root=best;
   OrthogonalIdeal::Seed alt;
   if(OrthogonalIdeal::draw(alt,root,cheap,cur,prep,0))Incubator::challenger=alt.p,Incubator::supplied=true;''')
a,k=re.subn(r'^fprintf\(stderr,"NESTED[^\n]*\n','',a,flags=re.M);assert k==1
assert 'NestedIdeal::' not in a
(p/'OneStageIncubator-live.cpp').write_text(a)
b,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert k==1
(p/'OneStageIncubator-clean.cpp').write_text(b)
