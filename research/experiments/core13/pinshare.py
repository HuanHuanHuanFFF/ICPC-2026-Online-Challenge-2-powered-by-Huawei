"""Specialize F to the common price arrays and exact incumbent.
Keep the old relinking tail when no internal fixed slot is present."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from portalbuild import layer
from pack import packed,shorten
import argparse

def slim():
    a=layer()
    a=a[a.index('struct Portals {'):a.index('    Stats run(){')]
    a=a[:a.index('    struct Fwd')]+'''    int *seed;
    double until;
'''+a[a.index('    vector<Node>'):]
    a=a[:a.index('    vector<Fwd>')]+a[a.index('    vector<Mask>'):]
    a=a[:a.index('    Portals(const Problem')]+a[a.index('    void init()'):]
    a=a[:a.index('    // Sum signed inversions')]+a[a.index('    void propose'):]
    a=a[:a.index('        if(bridge&&step>0)')]+a[a.index('        Mask orig{};'):]
    a=a[:a.index('        ++stats.tried;')]+'''        if(!finish)return 0;
        Route candidate=::best;
        for(int t=finish;t>=1;--t){
            candidate.a[step==1?t:n+1-t]=job[last];
            if(t>1){
                auto h=hist[width*(t-2)+par];
                par=h.par;last=h.j;
            }
        }
        if(!rescue13::valid(candidate))return 0;
        candidate.measure();
        record(candidate);
        return 1;
    }
    void run(double stop){
        seed=::best.a.data();
        until=stop;
        for(int i=0;elapsed()<until;++i){
            step=i&1?-1:1;
            width=min(8000,512*(1+i/2));
            bool mild=chainPath::chains.size()<=.12*n;
            float bias=mild?14.f:24.f,lag=mild?5.5f:9.f;
            if(i%4>=2)bias*=.7f,lag*=.7f;
            pass(bias,lag);
        }
    }
};
void retry(double end){
    if(elapsed()>=end)return;
    auto p=new Portals;
    p->run(end);
    delete p;
}
}
'''
    for src,dst in [
        ('    int step,width,Kout,cap;','    int step,width;\n    static constexpr int cap=H,Kout=10;'),
        ('val.d','::best.quality'),('z.budget','budget'),('        total=0;\n',''),
        ('            id[step<0&&bridge?n+1-j:j]=rnd();','            id[j]=rnd();'),
        ('            total^=id[step<0&&bridge?n+1-j:j];pre[j]={};','            pre[j]={};'),
        ('if(cfg.flags&1){','{'),('if(cfg.flags&1) key','key'),
        ('&&(!(cfg.flags&16)||latest[x]<=t||latest[x]==j)',''),
        ('||((cfg.flags&16)&&latest[j]>=t&&latest[j]!=last)',''),
        ('Clock::now()','elapsed()'),
        ('                ++stats.groups;\n',''),(',frontId=-1;',';'),
        ('                    if(cfg.flags&2) key+=.45f*h*h;\n',''),
        ('            stats.children+=nc;\n',''),
        ('z.r[job[i]][job[j]]','::edge[job[i]][job[j]].risk'),
        ('z.s[job[i]][job[j]]','::edge[job[i]][job[j]].gain')]:
        a=replace(a,src,dst)
    for x,y in [('z.o[','len['),('z.p[','price['),('z.l[','(::lo)['),('z.h[','(::hi)['),('z.pre[','direct[')]:
        a=a.replace(x,y)
    a=replace(a,'    int *seed;','    bitset<N> direct[N];\n    int *seed;')
    a=replace(a,'        seed=::best.a.data();','''        for(int x=1;x<=n;++x)for(int y:pred[x])direct[x].set(y);
        seed=::best.a.data();''')
    assert 'cfg.' not in a and 'stats.' not in a and 'z.' not in a
    return '''namespace pinDP {
using I=ll;
using M=uint64_t;
inline M bit(int i){return 1ULL<<i;}
inline int first(M x){return __builtin_ctzll(x);}
'''+a

def graft(s,active=False):
    s=replace(s,'inline void tail(double until) {','''}
'''+slim()+'''
namespace slot13 {
inline void tail(double until) {''')
    s=replace(s,'    relink::search(now+frac*max(0.,end-now));',r'''    int pins=0;
    for(int x=1;x<=n;++x)pins+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;
    if(pins){
        pinDP::retry(end);
        if(elapsed()<until&&probe(best).sparse())run(until);
        return;
    }
    relink::search(now+frac*max(0.,end-now));''')
    if active:
        s=replace(s,'    if(!tight)defect::orbit(until(width?.876:.948),width);',
                  '    if(!tight)defect::orbit(until(width?.79:.948),width);')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--compete',action='store_true')
    p.add_argument('--early',action='store_true')
    a=p.parse_args()
    s=graft((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'),a.early)
    s='// CF2291A - '+a.name.upper()+' - sparse buffer across fixed positions\n'+s.split('\n',1)[1]
    file=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with file.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
