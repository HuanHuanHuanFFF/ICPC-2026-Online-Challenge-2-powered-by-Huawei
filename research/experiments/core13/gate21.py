"""Estimate combined policy activation from a fresh prefix replay.
Keep direct independent generalization, pin stress and sanity tests separate."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw
from gate16 import rows
import statistics,random,subprocess as sp
from collections import defaultdict

def classify(tag):
    s=(auto/'solvers'/source_name(tag)).read_text(encoding='utf8')
    a=s.index('    if(broad && chainPath::chains.size()>.75*n')
    test=s[a:s.index('{',a)].strip()[2:]
    s=s[:a]+'''    string g='''+test+r'''?"warm":
        (!tight&&!broad&&!policy.bridgeWidth&&(pins||chainPath::chains.size()<=.15*n))?"stream":"same";
    if(pins)g=g=="same"?"pins":"pins+"+g;
    cerr<<g<<" "<<pins<<" "<<freedom<<" "<<double(chainPath::chains.size())/n<<" "<<double(best.cost)/budget<<"\n";
    return;
'''+s[a:]
    path=raw/f'meter-{tag}.cpp';exe=path.with_suffix('.exe')
    path.write_text(s,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',path,'-o',exe],check=True)
    return exe

def main():
    exe=classify('v21')
    groups=defaultdict(list);seen=set()
    for name in sys.argv[1:]:
        for key,gate,x,desc in rows(raw/name,exe):
            if key in seen:raise ValueError('duplicate '+key)
            seen.add(key)
            print(name,key,gate,'%+.5f'%x,*desc)
            family='target' if name.startswith('pinDuel') else 'general'
            for g in ['all',gate,'active' if gate not in ('same','other')else 'off']:
                groups[family,g].append(x)
            if gate.startswith('pins'):groups[family,'all-fixed'].append(x)
    for k,x in groups.items():
        rng=random.Random(42)
        v=sorted(sum(rng.choices(x,k=len(x)))for _ in range(5000))
        print(*k,len(x),'sum %.5f'%sum(x),'w/l',sum(a>1e-8 for a in x),sum(a<-1e-8 for a in x),
              'trim %.5f sd %.5f bootstrap %.5f..%.5f'%(sum(x)-max(x),statistics.pstdev(x),v[125],v[-126]))

if __name__=='__main__':main()
