from pathlib import Path
import re

p=Path('src');s=p.joinpath('BandTrellis-live.cpp').read_text()
a=s.index('namespace BudgetSCC {');b=s.index('namespace WindowTrellis {',a);s=s[:a]+s[b:]
a=s.index(' BudgetSCC::Domain d;');b=s.index('\n}\n}\nvoid chained',a);s=s[:a]+' return false;'+s[b:]
s='\n#define SLOT_ARENA 1\n'+s
s,n=re.subn(r'#ifdef TRACE_WTSCC\n.*?#endif\n','',s,flags=re.S);assert n==1,n
p.joinpath('BandArena-normalized.cpp').write_text(s)
a=p.joinpath('WindowTrellis-replay.cpp').read_text();assert 'path.size()>235000&&!collect' in a
a='#define SLOT_ARENA 1\n'+a.replace('path.size()>235000&&!collect','path.size()>500&&!collect')
a=a.replace('SlotTrellis::contexts,SlotTrellis::extraDrop);','SlotTrellis::contexts,SlotTrellis::extraDrop);\n fprintf(stderr,"GC audit peak=%d collection=%d\\n",SlotTrellis::arenaMax,SlotTrellis::arenaCollect);')
p.joinpath('BandArena-forcedgc.cpp').write_text(a)
