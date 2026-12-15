"""Insert endpoint snapshots into the recorded A0 and V44.3 programs for local diagnostics."""
from pathlib import Path
import sys

PROBE = r"""
namespace snapshots {
struct Frame {
    double ms;
    int count;
    int seq[504];
};
Frame frame[5];
int updates;
void capture(double ms, const int* order) {
    ++updates;
    constexpr double until[] = {0, 500, 1000, 2000, 4500};
    for (int k=0;k<5;k++) {
        if (k==0 ? frame[k].count!=0 : ms>until[k]) continue;
        frame[k].ms=ms;
        frame[k].count=updates;
        copy_n(order+1,n,frame[k].seq+1);
    }
}
void report() {
    for (const auto &s: frame) {
        fprintf(stderr,"%.5f %d",s.ms,s.count);
        if (s.count) for (int i=1;i<=n;i++) fprintf(stderr," %d",s.seq[i]);
        fprintf(stderr,"\n");
    }
}
}
"""

def instrument(source):
    if 'static inline void remember(const Order &order' in source:
        mark='static inline void remember(const Order &order'
        update='bestRoute = order;'
        call='snapshots::capture(elapsed(),bestRoute.data());'
        output='const Order &answer = hasFeasible ? bestRoute : cheapestRoute;'
    else:
        mark='void keep(const Route& t)'
        update='best=t,record=t.value();'
        call='snapshots::capture(1000*seconds(),best.a);'
        output='Route& ans=record<0 || !legal(best)?cheap:best;'
        source = '#define TIME_LIMIT 4.50\n'+source
    for token in (mark,update,output):
        if source.count(token)!=1:
            raise ValueError(token)
    return source.replace(mark,PROBE+mark).replace(update,'{'+update+call+'}').replace(output,'snapshots::report();\n    '+output)

if __name__=='__main__':
    src,dest=map(Path,sys.argv[1:3])
    with dest.open('x',encoding='utf8',newline='\n') as f:
        f.write(instrument(src.read_text(encoding='utf8')))
