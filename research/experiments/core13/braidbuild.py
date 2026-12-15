"""Fused chains and arm updates, without the shared-start test driver."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,replace,raw
from pack import packed
import argparse

def build(mode=5,ratio=None,scope='all',reheat=False):
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V12.2.cpp').read_text(encoding='utf8')
    gate='''    bool broad=open>.85 && chainPath::chains.size()>.55*n;
    // Keep the cross-island bridges live if many positions are pinned.
    defect::lens::style=broad&&!policy.bridgeWidth;
'''
    s=replace(s,gate,'')
    s=replace(s,'    if(!tight && !pins) twin::run(end);',gate+'    if(!tight && !pins) twin::run(end);')
    active={'all':'true','open':'defect::lens::style!=0','rest':'defect::lens::style==0',
            'mobile':'chainPath::chains.size()>.15*n'}[scope]
    s=replace(s,'    int spread=0;',f'''    bool combine={active};
    if(combine)defect::priceEdges(cur.quality);
    int circuit=0;
    int spread=0;''')
    port=mode==9
    gain='1.4' if mode==5 else '.65'
    reps={1:'2',2:'6',4:'26',5:'8',9:'14',10:'int(1+24*t*t)'}[mode]
    if port:
        s=replace(s,'namespace twin {','namespace twin {\nint hot=-1;')
        s=replace(s,'    ++hits;\n#ifdef TWIN_VERIFY','''    ++hits;
    int choice=rnd(ai&&bi?4:2)+(ai?0:2);
    hot=choice==0?l:choice==1?l+t-b:choice==2?h+t-c:h;
#ifdef TWIN_VERIFY''')
    a='''                if(hot>=0&&(s==0||rnd(3)))h=hot;
''' if port else ''
    b='''                hot=-1;
                if(d)hot=defect::choose(max(0,h-8),min(n,h+8));
''' if port else ''
    extra='double discount=.70+.03*rnd(11);'
    if reheat:
        extra+='''\n                if(!rnd(4))heat*=2;'''
    s=replace(s,'        samples+=128;',f'''        samples+=128;
        // Alternate arm updates and variable-depth repair at a common
        // temperature, converting milli-gain units to edge standard deviations.
        if(combine){{
            if((++circuit&511)==0)defect::priceEdges(cur.quality);
            double temp=clamp(temperature/(.001*ref*edgeScale),.025,.62);
            for(int s=0;s<{reps};++s){{
                int h=defect::choose(0,n);
{a}                int v=rnd(12),radius=v<4?-1-rnd(4):v<6?19:9;
                double heat=temp*{gain};
                {extra}
                {"int d=" if port else ""}defect::descend(h,3+int(8*t),radius,discount,.03+.14*heat,heat,0);
{b}            }}
        }}''')
    if ratio is not None:
        s=replace(s,'    double end = until(mix);',
         f'    if(!tight && !policy.bridgeWidth)mix={ratio};\n    double end = until(mix);')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--mode',type=int,default=5)
    p.add_argument('--ratio',type=float)
    p.add_argument('--scope',choices=['all','open','rest','mobile'],default='all')
    p.add_argument('--reheat',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=build(a.mode,a.ratio,a.scope,a.reheat)
    s='// CF2291A - '+a.name.upper()+' - alternating hot seam chains and arm rotations\n'+s.split('\n',1)[1]
    dest=(auto/'solvers'/(source_name(a.name)) if a.compete else raw/(a.name+'.cpp'))
    with dest.open('xb') as f:f.write(s.encode())
    t=packed(s,a.name)
    print(dest.name,len(t)+t.count(b'\n'))
