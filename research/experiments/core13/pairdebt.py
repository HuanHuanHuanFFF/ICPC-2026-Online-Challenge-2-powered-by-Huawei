"""Carry the runner-up open edge by its tail identity even if it moves in a fragment."""
from assemble import replace,auto,raw
from pathlib import Path
import sys

def pair(src,weight):
    src=replace(src,'    Move next,close;','''    Move next,close;
    int held=-1,primary=-1,reserve=-1;
    float reserveWeight=0;''')
    a=src.index('        float credit=max({left.credit,mid.credit,right.credit});')
    b=src.index('    // 隔着固定窗',a)
    src=src[:a]+'''        // Save two unpaid links, identified by their tail vertices rather
        // than cut positions. A retained link inside either block survives.
        float hi1=left.credit,hi2=mid.credit;
        int u=x,v=z;
        if(hi1<hi2)swap(hi1,hi2),swap(u,v);
        if(right.credit>hi2){
            hi2=right.credit;v=y;
            if(hi1<hi2)swap(hi1,hi2),swap(u,v);
        }
        if(held>=0 && held!=p && held!=q && held!=r){
            int t=a[held];
            float w=tab[t][a[held+1]].credit;
            if(w>hi2){
                hi2=w;v=t;
                if(hi1<hi2)swap(hi1,hi2),swap(u,v);
            }
        }
        double priority=gain+discount*hi1+reserveWeight*hi2
                       +temperature*globalSearch::gumbel[rnd(16384)];
        if(priority>next.rank) {
            primary=u;
            reserve=v;
            next={priority,p,q,r,0};
        }
    }
'''+src[b:]
    src=replace(src,'            next={priority,p,q,s,h,r-q};','''            primary=reserve=-1;
            next={priority,p,q,s,h,r-q};''')
    src=replace(src,'    int steps=0;\n    for(int d=0;d<min(depth,maxDepth);++d) {',
        '''    int steps=0,held=-1;
    float secondWeight='''+weight+''';
    for(int d=0;d<min(depth,maxDepth);++d) {''')
    src=replace(src,'        neighbors(h,radius,pick);','''        pick.held=held;
        pick.reserveWeight=secondWeight;
        neighbors(h,radius,pick);''')
    src=replace(src,'        h=m.h;','''        h=pick.primary<0?m.h:pos[pick.primary];
        held=pick.reserve<0?-1:pos[pick.reserve];''')
    return src

if __name__=='__main__':
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V8.2.cpp').read_text(encoding='utf-8')
    result=pair(s,sys.argv[2])
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf-8') as out:out.write(result)
