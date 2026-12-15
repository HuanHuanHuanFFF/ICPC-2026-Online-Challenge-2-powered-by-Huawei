"""Prepare the V131 conditional ablation. No extra search time; remove only the score-phase crossing gate."""
import sys,csv,ctypes,json,time
from prepare import r,a,d,source
p=r/'main'
raw=source(131).read_text(encoding='utf8')
old='int family=Crossing::family();'
assert raw.count(old)==1
(p/'NoCross.cpp').write_text(raw.replace(old,'int family=0;'),encoding='utf8',newline='\n')
x='if(i%8==0 && seconds()>=end)return;'
assert raw.count(x)==1
safe=raw.replace(x,'if(i%8==0 && seconds()>=end)break; // 中途到期时同样复算并保留已得到的更低费用。')
# Tighten the unguarded time check in the last rescue sweep.
assert safe.count('step(temp);')==1
safe=safe.replace('for(int r=0;r<512;r++) step(temp);','''for(int r=0;r<512;r++){
                step(temp);
                if((r&127)==127 && seconds()>=end)break;
            }''')
assert safe.count('if((r&127)')>=1
(p/'Safe131.cpp').write_text(safe,encoding='utf8',newline='\n')
print('rescue',len(safe.encode()))

