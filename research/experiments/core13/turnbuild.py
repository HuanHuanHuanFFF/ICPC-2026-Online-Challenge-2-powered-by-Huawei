"""In a burst, a physical route is reachable as a search state even if
previous closures to it are ineligible for a second payment."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import raw,auto,replace
from pack import packed,shorten
from concert import edit
import argparse

def turn(s,k):
    s=replace(s,'struct Selector {',r'''
// Path keys are used to avoid exact revisits only. No feasibility decision
// depends on the key. Adding a common constant to all keys has no effect.
uint64_t pathTag,currentTag,lastTag[4096];
int turnID,marked[4096];
bool noEcho;
uint64_t flip(int p,int q,int r){
    const auto &h=globalSearch::fingerprint;
    const auto &a=cur.a;
    auto tag=[&](int i,int j){return (h[a[i]]>>1)*(h[a[j+1]]-h[a[i+1]]);};
    return tag(p,q)+tag(q,r)+tag(r,p);
}
bool allow(int p,int q,int r){
    if(!noEcho)return true;
    uint64_t z=currentTag+flip(p,q,r);
    int i=z%4096;
    return lastTag[i]!=z||turnID-marked[i]>'''+str(k)+r''';
}
void mark(uint64_t z){
    pathTag=z;
    marked[z%4096]=++turnID;
    lastTag[z%4096]=z;
}
struct Selector {''')
    s=replace(s,'        if(gain>close.rank)close={gain,p,q,r,0};',
                 '        if(gain>close.rank&&allow(p,q,r))close={gain,p,q,r,0};')
    s=replace(s,'    Pending live[4*maxNodes];',
                 '    uint64_t lineage[maxNodes];lineage[0]=pathTag;\n    Pending live[4*maxNodes];')
    s=replace(s,'        const Node &node=tree[at];',
                 '        const Node &node=tree[at];\n        if(noEcho)currentTag=lineage[at];')
    s=replace(s,'        if(!m.apply()) break;',
                 '        if(noEcho)lineage[at+1]=lineage[from]+flip(m.p,m.q,m.r);\n        if(!m.apply()) break;')
    s=replace(s,'        if(finish.apply()) {',
                 '        if(noEcho)mark(lineage[tail]+flip(finish.p,finish.q,finish.r));\n        if(finish.apply()) {')
    s=replace(s,'        int target=36;',r'''        noEcho=!width;turnID+=1024;mark(0);
        int target=36;''')
    s=replace(s,'        slice::join(anchor,cur);','        noEcho=false;\n        slice::join(anchor,cur);')
    return s

def gibbs(s):
    s=edit(s)
    s=replace(s,'int mode,draws,spins,both;','constexpr int mode=2;')
    s=replace(s,'    ++draws;\n','')
    s=replace(s,'    ++spins;both+=ai&&bi;\n','')
    s=replace(s,'    int circuit=0;',r'''    for(int i=0;i<=4096;++i)lookup[i]=log1p(exp(-i/256.));
    int circuit=0;''')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--turn',type=int,default=0)
    p.add_argument('--gibbs',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=(auto/'solvers'/source_name(a.base)).read_text(encoding='utf8')
    if a.turn:s=turn(s,a.turn)
    if a.gibbs:s=gibbs(s)
    s='// CF2291A - '+a.name.upper()+' - search dynamics\n'+s.split('\n',1)[1]
    dest=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dest.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name));print(len(data)+data.count(b'\n'))
