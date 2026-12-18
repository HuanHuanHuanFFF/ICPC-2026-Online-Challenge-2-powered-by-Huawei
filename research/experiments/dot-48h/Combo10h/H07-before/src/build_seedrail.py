from pathlib import Path
p=Path('src')
s=p.joinpath('CycleWeirFlex-live.cpp').read_text()
x=p.joinpath('teeter_root.inc').read_text()+p.joinpath('cycle_quotient.inc').read_text()+p.joinpath('teeter_seedrail.inc').read_text()
k=s.index('int main(){');s=s[:k]+x+s[k:]
a='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a in s
s=s.replace(a,r'''initSpan();double now=cpu();
if(n>=42)SeedRail::spin(min(LIMIT-.85,now+min(.63,(LIMIT-now)*.139)));
else anneal(now,now+(LIMIT-now)*fr,false);
chained(LIMIT);''')
s=s.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SEEDRAIL calls %d viable %d alternativeLed %d diff %d combination %d startGap %.8f endGap %.8f comboGap %.8f\n",
SeedRail::calls,SeedRail::standalone,SeedRail::led,SeedRail::changed,SeedRail::combined,SeedRail::startGap,SeedRail::endGap,SeedRail::comboGap);''')
p.joinpath('SeedRail-live.cpp').write_text(s)
