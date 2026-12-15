"""Try F's sparse out-of-order buffer *instead of* the old relinking tail.
The main controller still measures and records the exact candidate itself."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace,header
from pack import packed,shorten
import argparse

def layer():
    def part(path):
        h=header('blankF13/'+path+'.hpp')
        return h[h.index('namespace blankf13 {'):]
    b=replace(part('base'),'I c=0,d=qsum,z=0,len=l0;','I c=::fixedCost,d=qsum,z=0,len=0;')
    s=part('portals')
    # The unselected front-to-back bridge is deliberately absent here.
    s=s[:s.index('            if(bridge&&step>0){')]+s[s.index('        }\n        ++stats.tried;'):]
    s=s[:s.index('        if(frontId>=0){')]+s[s.index('        auto v=z.eval(ans);'):]
    s=replace(s,'bridge=cfg.flags&2048;','bridge=false;')
    return b+'\n'+s+r'''
namespace blankf13 {
void retry(double t){
    if(::elapsed()>=t)return;
    static Problem q;
    q.n=::n;q.qsum=::qsum;q.budget=::budget;
    for(int i=1;i<=q.n;++i){
        q.o[i]=len[i];q.p[i]=price[i];q.l[i]=lo[i];q.h[i]=hi[i];
        for(int j:pred[i])q.pre[i].set(j);
        for(int j=1;j<=q.n;++j){
            q.s[i][j]=edge[i][j].gain;
            q.r[i][j]=edge[i][j].risk;
        }
    }
    Route a=best;
    auto until=startTime+chrono::duration_cast<Timer::duration>(chrono::duration<double>(t));
    bool mild=chainPath::chains.size()<=.12*q.n;
    portals(q,a.a.data(),until,{10,512,1025,mild?5.5f:9.f,mild?14.f:24.f,false});
    a.measure();
    if(a.cost<=budget&&rescue13::valid(a))record(a);
}
}
'''
def graft(s):
    s=s[:s.index('namespace relink {')]+s[s.index('namespace chainPath {'):]
    a=s.index('inline void tail(double until)')
    b=s.index('} // namespace slot13',a)
    s=s[:a]+'}\n'+layer()+'''
namespace slot13 {
inline void tail(double until){
    bool active=probe(best).sparse();
    blankf13::retry(until-(active?.045:0.));
    if(active&&elapsed()<until)run(until);
}
'''+s[b:]
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=graft((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'))
    s='// CF2291A - '+a.name.upper()+' - buffer-based reconstruction\n'+s.split('\n',1)[1]
    file=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with file.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
