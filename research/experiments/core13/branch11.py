import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed
from portorder import candidate
import argparse

def make(gated):
    s=candidate()
    if gated:
        s=replace(s,'if(!width && (!at||reachPorts)){','if(!width && reachPorts){')
        s=replace(s,'int degree=reachPorts?3:5;','int degree=3;')
    # Remove probe policies; keep the same order and number of random draws.
    a=s.index('constexpr int orderPolicy=4;')
    b=s.index('template<bool rev>',a)
    s=s[:a]+s[b:]
    a=s.index('    if(!orderPolicy){')
    b=s.index('    float cost[16];',a)
    s=s[:a]+s[b:]
    s=replace(s,'int half=orderPolicy==6?degree/2:0;','int half=0;')
    s=replace(s,'int nlook=orderPolicy==7?8:orderPolicy==8?36:18;','int nlook=18;')
    a=s.index('        if(orderPolicy==2)')
    b=s.index('        key+=.13f',a)
    s=s[:a]+'''        key-=.0024f*shift;
'''+s[b:]
    s=replace(s,'        if(k<half){list[k++]=y;continue;}\n','')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--all',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=make(not a.all)
    name=a.name
    s='// CF2291A - '+name.upper()+' - auction-priced line search on seams\n'+s.split('\n',1)[1]
    dest=(auto/'solvers'/(source_name(name)) if a.compete else raw/(name+'.cpp'))
    with dest.open('xb') as f:f.write(s.encode())
    t=packed(s,name)
    print(dest.name,len(t)+t.count(b'\n'))
