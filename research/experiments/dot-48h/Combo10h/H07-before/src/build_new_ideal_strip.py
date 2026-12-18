from pathlib import Path
p=Path('src');a=(p/'IdealInterleave-live.cpp').read_text()
i=a.index('namespace TeeterRoot {');j=a.index('namespace CycleQuotient {',i)
a=a[:i]+a[j:]
old='''    if(!ok&&cpu()+.007<end){
       Window retain(S,p);
       ok=TeeterRoot::run(w,2,1+used%3,min(end,cpu()+.018));
       if(ok&&prefix(w,p)!=S)ok=false;
    }
'''
assert a.count(old)==1;a=a.replace(old,'')
assert 'TeeterRoot::' not in a
import re
a,c=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert c==1
a,c=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert c==7
(p/'NewIdealStrip-live.cpp').write_text(a)
