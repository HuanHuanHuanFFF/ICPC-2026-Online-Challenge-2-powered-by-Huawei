"""Enumerate the full compressed obligation vocabulary when the quotient is small."""
from pathlib import Path
import re
p=Path('src')
orig=(p/'ImplicationClosure-live.cpp').read_text()
content=orig.replace('ImplicationClosure','QuotientClosure').replace('IMPL_KEEP','QUOTIENT_KEEP')
point='int offered,complete,closures,confirmed,pairConfirmed,paired,applied,maxFlip,cycle,refused,examined;'
assert content.count(point)==1
content=content.replace(point,point+'\nint exactTried,exactComplete,exactWin,maxWidth;long long patterns,closureLegal;')
needle=' bool search(Plan& out,double end){\n    if(!prepare(end))return false;'
assert content.count(needle)==1
extra=(p/'quotient_closure.inc').read_text()
content=content.replace(needle,extra+needle+r'''
    Plan exactRoot;
    auto [closed,winning]=exact(exactRoot,min(end,cpu()+.015));
    if(closed){++complete;if(winning)out=exactRoot;return winning;}
''')
needle='    double high=a.value();bool got=false;\n    for(int i=0;i<b.m;++i){'
assert content.count(needle)==1
content=content.replace(needle,'    double high=winning?exactRoot.value():a.value();bool got=winning;if(winning)out=exactRoot;\n    for(int i=0;i<b.m;++i){')
needle='#ifdef TRACE_CWEIR'
assert content.count(needle)==1
content=content.replace(needle,r'''#ifdef TRACE_CWEIR
fprintf(stderr,"QUOTEXACT tried %d complete %d wins %d width %d masks %lld legal %lld\n",
 QuotientClosure::exactTried,QuotientClosure::exactComplete,QuotientClosure::exactWin,
 QuotientClosure::maxWidth,QuotientClosure::patterns,QuotientClosure::closureLegal);''')
(p/'QuotientClosure-live.cpp').write_text(content)
c,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',content,flags=re.M|re.S);assert k==1
(p/'QuotientClosure-clean.cpp').write_text(c)
r=(p/'ImplicationClosure-replay.cpp').read_text().split('int main(){',1)[1].replace('ImplicationClosure','QuotientClosure')
r=r.replace('fprintf(stderr,"IMPLCASE',r'''fprintf(stderr,"QUOTEXACT %d %d %d %d %lld %lld\n",QuotientClosure::exactTried,QuotientClosure::exactComplete,
 QuotientClosure::exactWin,QuotientClosure::maxWidth,QuotientClosure::patterns,QuotientClosure::closureLegal);
 fprintf(stderr,"QUOTCASE''')
(p/'QuotientClosure-replay.cpp').write_text(content.split('int main(){',1)[0]+'int main(){'+r)
