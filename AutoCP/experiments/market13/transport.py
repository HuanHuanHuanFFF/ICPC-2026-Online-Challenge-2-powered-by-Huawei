"""Standalone V11 delta for the two endpoint transports; analytical diagnostics."""
from full import *
def transport(t,check=False):
    body=file('transport.hpp').rstrip()
    if check:
        body=patch(body,'        if(h<i){','''        costOnly=clamp(min(du,dv),-.7,1.8);
        if(h<i){''')
    return patch(t,'        key-=.0024f*shift;',body)

def candidate():
    gen('transport',transport(code()))
    build('transport')
    duel('full_transport',['v11','transport'],'012',4,cases[:2])

def diagnostics():
    t=transport(code(),True)
    a=t.index('template<bool rev>\ninline int selectPorts')
    b=t.index('// Inspect the third cut',a)
    v=t[a:b]
    v=v[:v.index('        key+=.13f')]+'''        list[k]=y;
        float raw=current.credit-link.credit;
        auto &r=offers[k++];
        r={};
        r.x[0]=raw-.0024f*shift;
        r.x[1]=key;
        r.x[2]=raw-.0011f*shift;
        r.x[3]=raw-.0011f*shift-.40f*costOnly;
        r.x[4]=key-current.credit;
    }
    return k;
}
'''
    v=v.replace('    float cost[16];','    double costOnly=0;')
    v=v.replace('int nlook=18','int nlook=18')
    t=t[:a]+file('lineprobe.hpp')+'\n'+v+t[b:]
    t=patch(t,'    int candidates[16];','    int candidates[24];')
    t=patch(t,'    for(int t0=0;t0<k;++t0){','    offerCount=k;\n    for(int t0=0;t0<k;++t0){\n        active=t0;')
    t=t[:t.index('bool reachPorts;')]+file('lineprobe.cpp')
    gen('lineprobe',t)
    build('lineprobe')
    with (out/'lineprobe.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name stage mode auctions bids viable work hit beam close break even'.split())
        for inp in inputs('01',cases[:2]):
            for label,route in [('warm',out/(inp.stem+'.warm'))]+([('final',out/'full_field'/(inp.stem+'.0.v11.out'))] if inp.stem.startswith('bench0') else []):
                y=out/'lineprobe.result'
                run('lineprobe',inp,y,route)
                for line in y.read_text().splitlines():
                    w.writerow([inp.stem,label,*line.split()])
    report()
def report():
    data=list(csv.DictReader((out/'lineprobe.csv').open()))
    for k in range(5):
        d=[x for x in data if int(x['mode'])==k]
        def s(field):return sum(float(x[field]) for x in d)
        print(k, 'queries',s('auctions'),'bids',s('bids'),'eligible',round(s('viable')/s('bids'),4),'checked',round(s('work')/s('auctions'),1),
              'hit',round(s('hit')/s('auctions'),5),'beam',round(s('beam')/s('auctions'),5),'close',round(s('close')/s('auctions'),5),
              'live',round(s('break')/s('auctions'),5),'close+%',round(s('even')/s('auctions'),5))
if __name__=='__main__':
    if len(sys.argv)==1:
        from checktransport import audit
        audit()
        diagnostics()
        candidate()
    elif sys.argv[1]=='report':report()
    elif sys.argv[1]=='generate':gen('transport',transport(code()))
    else: candidate()
