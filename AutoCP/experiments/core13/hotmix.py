"""Can the warm phase explore further by fusing local and chained updates?
Hold construction and post-warm computation outside the probe.
"""
from pathprobe import prefix
from liftwarm import test
from assemble import raw,replace
import sys

def inject(s):
    s=replace(s,'namespace twin {','''namespace twin {
int strategy,pivotAt;
long long attempts,active,changes;''')
    s=replace(s,'    ++hits;\n#ifdef TWIN_VERIFY','''    ++hits;++changes;
    if(strategy>=7){
        int k=rnd(ai&&bi?4:2)+(ai?0:2);
        pivotAt=k==0?l:k==1?l+t-b:k==2?h+t-c:h;
    }
#ifdef TWIN_VERIFY''')
    s=replace(s,'    int spread=0;','''    int circuit=0;
    if(strategy){
        defect::priceEdges(cur.quality);
        defect::tree[0].edit={};
    }
    int spread=0;''')
    s=replace(s,'            draw(j,r,v>=16 && rnd(2)?5:r);','''            ++attempts;
            draw(j,r,v>=16 && rnd(2)?5:r);''')
    s=replace(s,'        samples+=128;', '''        samples+=128;
        if(strategy){
            if((++circuit&511)==0)defect::priceEdges(cur.quality);
            int reps=strategy==1||strategy==7?2:strategy==2||strategy==8?6:
                      strategy==3||strategy==9?14:strategy==4?26:8;
            if(strategy==10)reps=int(1+24*t*t);
            if(strategy==11)reps=int(1+20*(1-t)*(1-t));
            double temp=temperature/(.001*ref*edgeScale);
            temp=clamp(temp,.025,.62);
            for(int s=0;s<reps;++s){
                int h=defect::choose(0,n);
                if(pivotAt>=0&&(s==0||rnd(3)))h=pivotAt;
                int v=rnd(12);
                int radius=v<4?-1-rnd(4):v<6?19:9;
                int depth=strategy==6?1:3+int(8*t);
                double heat=temp*(strategy==5?1.4:strategy==8?.9:.65);
                double discount=.70+.03*rnd(11);
                int d=defect::descend(h,depth,radius,discount,.03+.14*heat,heat,0);
                ++active;
                pivotAt=-1;
                if(strategy>=7&&d){
                    int l=max(0,h-8),r=min(n,h+8);
                    pivotAt=defect::choose(l,r);
                }
            }
        }''')
    return s

if __name__=='__main__':
    s=test(inject(prefix()))
    s=replace(s,'    double dur=atof(argv[2]);int mask=atoi(argv[3]);','''    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    chainPath::reverseOrder=false;chainPath::cover();
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n;''')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
