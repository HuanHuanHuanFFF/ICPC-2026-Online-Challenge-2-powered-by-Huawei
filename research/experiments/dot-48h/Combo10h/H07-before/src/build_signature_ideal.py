"""Add a signed archive-complement construction to the unchanged Flex late engine."""
from pathlib import Path
import re
p=Path('src')
a=(p/'CycleWeirFlex-live.cpp').read_text();i=a.index('int main(){')
src=(p/'ideal_interleave.inc').read_text()
needle='CycleQuotient::measure({c,g,r})'
assert src.count(needle)==1
src=src.replace(needle,'(g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r')
src+=(p/'signature_ideal.inc').read_text()
a=a[:i]+src+a[i:]
needle='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(needle)==1
a=a.replace(needle,'initSpan();double now=cpu();SignatureIdeal::place(now,now+(LIMIT-now)*fr);chained(LIMIT);')
quote=r'''
fprintf(stderr,"SIGNATURE offers %d signed %d protected %d filled %d decoded %d chosen %d held %d absent %d time %.8f\n",
SignatureIdeal::gates,SignatureIdeal::signedPairs,SignatureIdeal::compoundOnly,SignatureIdeal::returned,SignatureIdeal::geometric,
SignatureIdeal::selectedMulti,SignatureIdeal::kept,SignatureIdeal::nobranch,SignatureIdeal::epoch);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+quote)
a,ct=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert ct==1
a,ct=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert ct==7
(p/'SignaturePlane-live.cpp').write_text(a)
b,ct=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert ct==1
(p/'SignaturePlane-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a[3],out;
for(auto&u:a){for(int i=1;i<=n;++i)u.a[i]=Input::read();u.assess();}
int fixed=Input::read(), p=0,k=0;
bool ok=SignatureIdeal::draw(out,p,k,a[0],a[1],a[2],cpu()+.180,fixed);
const auto& use=ok?out:a[0];
for(int i=1;i<=n;++i)printf("%d%c",use.a[i]," \n"[i==n]);
fprintf(stderr,"SIGNATURECASE %d %d %d %d %d\n",ok,p,k,SignatureIdeal::signedPairs,SignatureIdeal::compoundOnly);
}
'''
(p/'SignaturePlane-replay.cpp').write_text(r)
