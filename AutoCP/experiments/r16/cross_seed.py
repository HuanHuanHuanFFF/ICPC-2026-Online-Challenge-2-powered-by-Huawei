"""Pair conditional chain construction with counterfactual jumps. Preserve production indentation using tabs."""
from prepare import a,r,source
import re
s=source('131.1').read_text(encoding='utf8')
t=source(133).read_text(encoding='utf8')
body=t[t.index('namespace Prefix {'):t.index('/** 先确保费用可行')]
assert s.count('int run() {')==1
s=s.replace('int run() {',body+'\nint run() {')
x='if(record>=0 && seconds()+.03<end) solve(end);'
assert s.count(x)==1
s=s.replace(x,'Prefix::run(end);\n            '+x)
p=r/'main'
(p/'CrossSeedFull.cpp').write_text(s,encoding='utf8',newline='\n')
trim=re.sub(r'(?m)^(?:    )+',lambda m:'\t'*(len(m[0])//4),s)
print(len(s.encode()),len(trim.encode()),len(trim))
assert len(trim.encode())<65000
(p/'CrossSeed.cpp').write_text(trim,encoding='utf8',newline='\n')

