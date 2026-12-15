"""Protect previously purchased arcs inside the current open branch.
Keep temporary score changes scoped to a single expansion."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
from pinshare import graft
import argparse

def apply(s):
    s=replace(s,'struct Removed { Arc *edge; float credit; };',r'''struct Removed { Arc *edge; float credit; };
bool reservePaid;''')
    s=replace(s,'        Removed history[4*maxNodes];',r'''        Removed keep[2*maxNodes];
        int paid=0;
        Removed history[4*maxNodes];''')
    s=replace(s,'            if(e.gap) ban(e.q+e.gap);',r'''            if(e.gap) ban(e.q+e.gap);
            if(reservePaid&&!e.gap){
                const auto &w=tree[p].s.a;
                for(int j:{e.p,e.p+e.r-e.q,e.r})if(j!=e.h){
                    int x=w[j],y=w[j+1];
                    if(cur.a[(x?pos[x]:0)+1]==y){
                        Arc &u=tab[x][y];
                        keep[paid++]={&u,u.value};
                        u.value+=.06;
                    }
                }
            }''')
    s=replace(s,'        while(size) {',r'''        while(paid){
            auto z=keep[--paid];
            z.edge->value=z.credit;
        }
        while(size) {''')
    s=replace(s,'    Arc backup[N];','    reservePaid=!width;\n    Arc backup[N];')
    s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];\n    }\n}',
              '''        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
    }
    reservePaid=false;
}''')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--pins',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=apply((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'))
    if a.pins:s=graft(s)
    s='// CF2291A - '+a.name.upper()+' - live arc premiums\n'+s.split('\n',1)[1]
    file=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with file.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
