"""Hold the paid signed-prefix generation fixed; cheaply salvage only its distinct interior."""
from pathlib import Path
import re
p=Path('src')
s=(p/'SignaturePlane-live.cpp').read_text()
j=s.index('namespace SignatureIdeal {')
k=s.index('void place(double start,double baseEnd)',j)
s=s[:k]+'}\n'+(p/'prefix_salvage.inc').read_text()+'\nnamespace SignatureIdeal {\n'+s[k:]
original=''' const Bset newSet=members(seed,cut);
 cur=best=seed;bestVal=seed.value();reset();'''
assert s.count(original)==1
s=s.replace(original,r''' const Bset newSet=members(seed,cut);
 Plan middle;const double shift=cpu();bool bridge=PrefixSalvage::recover(middle,ordinary,seed,cut,min(finish-.026,shift+.006));
#ifdef SALVAGE_HOLD
 (void)bridge;
#else
 if(bridge&&middle.value()>seed.value()+1.e-13)seed=middle;
#endif
 cur=best=seed;bestVal=seed.value();reset();''')
s=s.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SALVAGE attempts %d pairs %d legal %d overRoot %d lessDonor %d overBudgetDonor %d lift %.8f lost %.8f\n",PrefixSalvage::scan,PrefixSalvage::states,PrefixSalvage::vetted,PrefixSalvage::adopted,PrefixSalvage::nonbest,PrefixSalvage::overtouched,PrefixSalvage::lift,PrefixSalvage::worstGap);
''')
(p/'PrefixSalvage-live.cpp').write_text(s)
t,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',s,flags=re.M|re.S);assert c==1
(p/'PrefixSalvage-clean.cpp').write_text(t)
u=s.split('int main(){',1)[0]+r'''
int main(){read();Plan a,d,out;
for(auto*u:{&a,&d}){for(int i=1;i<=n;++i)u->a[i]=Input::read();u->assess();}
int p=Input::read();bool ok=PrefixSalvage::recover(out,a,d,p,cpu()+.25);
const auto&use=ok?out:a;for(int i=1;i<=n;++i)printf("%d%c",use.a[i]," \n"[i==n]);
fprintf(stderr,"SALVAGECASE %d %d %d %d\n",ok,PrefixSalvage::states,PrefixSalvage::adopted,PrefixSalvage::nonbest);
}
'''
(p/'PrefixSalvage-replay.cpp').write_text(u)
