"""Gauge-invariant control and opportunity-rate ablations on the twin kernel."""
from assemble import raw, auto, replace
import sys

def thermal(s,mode):
    if mode=='base':return s
    s=replace(s,'int hits;', 'int hits,eligible;')
    s=replace(s,'if(A+B==2)return;','if(A+B==2)return;\n    ++eligible;')
    s=replace(s,'    hits=0;\n    int samples=0;', '''    hits=eligible=0;
    // Sample alternating 2x2 contrasts to remove additive row and column terms.
    // A swap costs sqrt(4) single-edge standard deviations on independent data.
    uint64_t saved=seed;
    double variance=0;
    for(int it=0;it<4096;++it) {
        int i=1+rnd(n-1), j=clamp(i+rnd(41)-20,1,n-1);
        int x=cur.a[i],y=cur.a[j],u=cur.a[i+1],v=cur.a[j+1];
        if(x==v || y==u || i==j)continue;
        double z=tile[x][u]+tile[y][v]-tile[x][v]-tile[y][u];
        variance+=z*z;
    }
    seed=saved;
    double baseT=clamp(.195*sqrt(variance/4096.),.02,45.);
    int samples=0;''')
    s=replace(s,'double target=(.28+.20*openness)*exp(-3.8*t);',
              '''double target=(.28+.20*openness)*exp(-3.8*t);''')
    s=replace(s,'offset=clamp(offset*.975+clamp(log(target*samples/(hits+.1))*.11,-.11,.11),-1.3,1.);',
              '''int denom=eligible;
            if(denom>=80)
                offset=clamp(offset*.992+clamp(log(target*denom/(hits+.1))*.19,-.2,.2),-3.,1.5);
            eligible=0;''')
    s=replace(s,'temperature=float(12.5*exp(-1.9*t+offset));',
              'temperature=float(baseT*exp(-1.9*t+offset-5*max(0.,t-.9)));')
    if mode=='fast':
        s=replace(s,'if(samples>=4096)','if(samples>=1024)')
        s=replace(s,'(.28+.20*openness)*exp(-3.8*t)','(.23+.17*openness)*exp(-4.1*t)')
    elif mode=='cold':
        s=replace(s,'(.28+.20*openness)*exp(-3.8*t)','(.13+.12*openness)*exp(-3.7*t)')
    elif mode=='flat':
        s=replace(s,'(.28+.20*openness)*exp(-3.8*t)','(.12+.08*openness)*exp(-1.5*t-9*max(0.,t-.7))')
    elif mode!='thermal':raise ValueError(mode)
    return s

if __name__=='__main__':
    s=thermal((auto/'solvers'/'CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf-8'),sys.argv[1])
    dest=raw/(sys.argv[2]+'.cpp')
    with dest.open('x',encoding='utf-8') as f:f.write(s)
