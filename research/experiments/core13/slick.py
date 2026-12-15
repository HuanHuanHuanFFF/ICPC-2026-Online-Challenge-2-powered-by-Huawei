"""Exploit proof obligations the enumerators already paid for.
Every proposed edit has exact delta and legality. Repricing the same exchange on
application costs a second pass over all crossing arcs. The test build checks
the optimized application on every visited (not just accepted) route.
"""
from assemble import replace,auto,raw
from pathprobe import test,add_meter
import sys

def speed(s):
    s=replace(s,'namespace defect {','namespace defect {\nint acceleration;')
    s=replace(s,'        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);','''        if(!(acceleration&1)||gap)
            return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);
        auto &a=cur.a;
        int x=a[p],y=a[q],z=a[r],i=a[p+1],j=a[q+1],k=a[r+1];
        ll dc=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
             -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
        cur.cost+=dc;
        cur.quality+=edge[x][j].gain-edge[x][i].gain+edge[y][k].gain-edge[y][j].gain
                    +edge[z][i].gain-edge[z][k].gain;
        cur.risk+=edge[x][j].risk-edge[x][i].risk+edge[y][k].risk-edge[y][j].risk
                    +edge[z][i].risk-edge[z][k].risk;
        int tmp[N];
        int *b=copy(a.begin()+q+1,a.begin()+r+1,tmp);
        copy(a.begin()+p+1,a.begin()+q+1,b);
        ll u=sumLen[p],v=sumPrice[p];
        for(int a0=p+1;a0<=r;++a0){
            int t=tmp[a0-p-1];
            a[a0]=t;pos[t]=a0;
            sumLen[a0]=u+=len[t];sumPrice[a0]=v+=price[t];
        }
#ifdef SLICK_CHECK
        Route check=cur;check.measure();
        assert(check.cost==cur.cost&&check.quality==cur.quality&&check.risk==cur.risk);
        assert(cur.cost<=budget);
        for(int t=1;t<=n;++t){
            int z0=a[t];assert(pos[z0]==t&&lo[z0]<=t&&hi[z0]>=t);
            for(int y0:pred[z0])assert(pos[y0]<t);
        }
#endif
        record(cur);return true;''')
    s=replace(s,'        double priority=gain+discount*credit+temperature*globalSearch::gumbel[rnd(16384)];\n        if(filter&&',
        '''        double deterministic=gain+discount*credit;
        if(acceleration&2){
            double gate=next.rank-(acceleration&8?4.5:10.5)*temperature;
            if(deterministic<=gate){
                if(update&&(!filter||lens::legal(p,q,r)))close={gain,p,q,r,0};
                return;
            }
        }
        double priority=deterministic+temperature*globalSearch::gumbel[rnd(16384)];
        if(filter&&''')
    s=replace(s,'        int extent=radius;', '''        if(acceleration&4)take.next.rank=max(cutoff,finish.rank)-.35;
        int extent=radius;''')
    return s

if __name__=='__main__':
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V12.cpp').read_text(encoding='utf8')
    s=s[:s.index('void optimizeRoute() {')]
    s=test(add_meter(speed(s)))
    s=replace(s,'        profile=m;meter={};','        profile=acceleration=m;meter={};')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
