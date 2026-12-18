"""Remove old fixed-island stage to isolate one measured replacement family."""
from pathlib import Path
import re,sys
p=Path('src')
for old,new in zip(sys.argv[1::2],sys.argv[2::2]):
 a=(p/(old+'-live.cpp')).read_text()
 s=a.index('namespace DimerEngine {')
 e=a.index('namespace CycleQuotient {',s)
 a=a[:s]+a[e:]
 s=a.index('static bool weave=false;')
 e=a.index('\n }',s)+3
 assert 'CycleWeir::run' in a[s:e]
 a=a[:s]+a[e:]
 a,count=re.subn('^fprintf\\(stderr,"WEIR[^\\n]*\\n','',a,flags=re.M);assert count==1,count
 assert not re.search(r'CycleWeir::|PairIsland::|DimerEngine::|\bweave\b',a)
 a,count=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert count==1
 a,count=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert count==7,count
 (p/(new+'-live.cpp')).write_text(a)
