"""Replay both V18 routing decisions on verified duel inputs."""
from gate16 import rows
from assemble import auto,replace,raw
import sys,subprocess as sp,statistics as st
from collections import defaultdict

def main():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V18.cpp').read_text(encoding='utf8')
    a=s.index('    if(broad && chainPath::chains.size()>.75*n')
    b=s.index('{',a)
    test=s[a:b].strip()[2:]
    s=s[:a]+'''    const char *tag='''+test+r'''?"warm":
        (!tight&&!broad&&!policy.bridgeWidth&&(pins||chainPath::chains.size()<=.15*n))?"stream":"other";
    cerr<<tag<<" "<<pins<<" "<<freedom<<" "<<double(chainPath::chains.size())/n<<" "<<double(best.cost)/budget<<"\n";
    return;
'''+s[a:]
    path=raw/'meter18.cpp';exe=raw/'meter18.exe'
    path.write_text(s,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',path,'-o',exe],check=True)
    groups=defaultdict(list);items=set()
    for name in sys.argv[1:]:
        for key,gate,d,desc in rows(raw/name,exe):
            assert key not in items
            items.add(key)
            print(f'{key:24} {gate:6} {d:+.5f}',*desc)
            groups[gate].append(d);groups['total'].append(d)
            if gate in ('warm','stream'):groups['on'].append(d)
    for key,x in groups.items():
        print(key,len(x),'sum',round(sum(x),6),'w/l',sum(v>1e-8 for v in x),
              sum(v< -1e-8 for v in x),'trim',round(sum(x)-max(x),6),'mean',round(st.mean(x),6))
if __name__=='__main__':main()
