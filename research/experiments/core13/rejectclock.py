"""Expose unaccepted near-closures to the spatial cut DP. All excursions
move forward to an actual reachable route and return before the paid path
continues. An ideal can pick only part of a forward/reverse pair.
"""
from surfprobe import make
from assemble import raw,replace
import sys

def build():
    s=make()
    s=replace(s,'void traceOrbit(int x){',r'''int look;
long long rejected,written;
void traceOrbit(int x){''')
    s=replace(s,'void projectOrbit(){',r'''
void goBack(int x){
    while(x){
        auto &v=tree[x];
        auto &e=v.edit;
        surface::exchange(e.p,e.p+e.r-e.q,e.r,v.s,tree[v.parent].s,e.gap?4:surface::mode);
        x=v.parent;
    }
}
void unaccepted(int tail,Move finish){
    ++rejected;
    double minScore=look==2||look==5?-.13:look==3||look==6?-.50:look==8?-100:-.29;
    if(finish.rank<minScore||finish.gap||(tail==0&&look!=8)||surface::entries>66000)return;
    ++written;
    traceOrbit(tail);
    const Route &from=tree[tail].s;
    Route dest=from;
    int p=finish.p,q=finish.q,r=finish.r;
    if(q<=p||r<=q)abort();
    rotate(dest.a.begin()+p+1,dest.a.begin()+q+1,dest.a.begin()+r+1);
    dest.measure();
    assert(dest.cost<=budget);
    surface::exchange(p,q,r,from,dest,surface::mode);
    surface::exchange(p,p+r-q,r,dest,from,surface::mode);
    goBack(tail);
}
void projectOrbit(){''')
    s=replace(s,'    cur=tree[0].s;\n    refresh(l,r);',r'''
    if(look>=2&&look<=8)unaccepted(tail,finish);
    cur=tree[0].s;
    refresh(l,r);''')
    s=replace(s,'            if(!num&&t>zone)break;',r'''
            if(surface::mode&&surface::entries>32000){
                projectOrbit();
                surface::init(cur);
            }
            if(!num&&t>zone)break;''')
    s=replace(s,'    for(int m=0;m<16;++m)','    for(int m=0;m<9;++m)')
    s=replace(s,'surface::mode=m%8;surface::ctr={};',r'''
        look=m;rejected=written=0;
        surface::mode=m==0?0:m==4||m==5||m==6?4:1;
        surface::ctr={};''')
    s=replace(s,'if(m<8)orbit(elapsed()+dur,width);\n        else tide(elapsed()+dur,width);',
              'orbit(elapsed()+dur,width);')
    s=replace(s,'<<x.elapsed<<" "<<x.gain','<<x.elapsed<<" "<<x.gain<<" "<<rejected<<" "<<written')
    return s
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(build())
