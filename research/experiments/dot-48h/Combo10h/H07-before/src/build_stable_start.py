from pathlib import Path
import re
p=Path('src')
a=(p/'StableIdeal-live.cpp').read_text()
i=a.index('namespace CycleQuotient {');j=a.index('namespace IdealInterleave {',i)
a=a[:i]+a[j:]
a,k=re.subn(r' const double z=CycleQuotient::measure\(\{c,g,r\}\);',' const double z=(g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;',a);assert k==1
i=a.index(' Plan q;\n if(CycleQuotient::run(q,a,b,end)')
j=a.index(' if(bank.c<cheap.c)',i)
a=a[:i]+a[j:];assert 'CycleQuotient::' not in a
(p/'StableStart-live.cpp').write_text(a)
s,n=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert n==1,n
(p/'StableStart-release-text.cpp').write_text(s)
