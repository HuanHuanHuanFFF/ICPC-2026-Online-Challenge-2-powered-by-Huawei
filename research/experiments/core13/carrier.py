"""A lifted coordinate transported across multiple paid trees. On rejection
pass the impulse to a job blocking the same direction. The pressure has no
fixed endpoint target and is withdrawn before the final quench."""
from assemble import replace,raw
from pathprobe import prefix
from disorder import make as driver
import sys

def lift(s):
    s=replace(s,'struct Selector {',r'''int carrier,markAt,env;
double forcePerStep;
long long activeTrees,crossed,distance,against,passed,awards,large,loops;
struct Selector {''')
    s=replace(s,'        double base;\n        float credit;',r'''        double base;
        double slope,fee;
        float credit;''')
    s=replace(s,'            double gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);',r'''            double gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);
            gain+=slope*(t-u)-fee*((markAt<=t)-(markAt<=u));''')
    s=replace(s,'            prefix+(e.value-tab[x][i].value)-tab[y][j].value,e.credit,test};',r'''            prefix+(e.value-tab[x][i].value)-tab[y][j].value,
            forcePerStep*((markAt<=v)-(markAt<=u)),forcePerStep*(v-u),e.credit,test};''')
    s=replace(s,'        const Node &node=tree[at];',r'''        const Node &node=tree[at];
        markAt=pos[carrier];''')
    s=replace(s,'        int target=36;',r'''        int target=36;
        ++loops;
        int direction=0,life=0,rejects=0;
        double entry=bestValue;''')
    s=replace(s,'''                if(!descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*temp,temp,width))continue;''',r'''
                bool driven=env&&t<zone&&!width&&(env<7||rnd(5)<3);
                forcePerStep=0;
                if(driven){
                    ++activeTrees;
                    if(!life){
                        carrier=cur.a[clamp(h+int(rnd(2)),1,n)];
                        direction=rnd(2)?1:-1;
                        int s=pos[carrier];
                        if(env==4||env==5||env==7){
                            ll q=sumLen[n]*price[carrier]-sumPrice[n]*len[carrier];
                            direction=q>0?-1:1;
                        }
                        if((direction>0?s==hi[carrier]:s==lo[carrier]))direction*=-1;
                        rejects=0;
                        life=env==2?5:env==3?25:11;
                    }
                    --life;
                    double speed=env==1?.008:env==2?.04:env==3?.027:env==4?.022:env==5?.05:
                                 env==6?.0:env==7?.044:env==8?.013:env==9?.10:env==10?.008:.025;
                    forcePerStep=speed*direction;
                    h=pos[carrier]-rnd(2);
                    if(env==10||env==11)h=choose(max(0,h-5),min(n,h+5));
                }
                int before=pos[carrier];
                int depth=descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*temp,temp,width);
                if(driven){
                    int x=pos[carrier],delta=direction*(x-before);
                    if(delta>0)distance+=delta,++crossed,rejects=0;
                    if(delta<0)against-=delta;
                    if(delta<=0&&++rejects>=2){
                        ++passed;
                        int step=direction>0?n+1:0;
                        for(int u:direction>0?succ[carrier]:pred[carrier]){
                            int y=pos[u];
                            if(direction*(y-step)<0)step=y;
                        }
                        if((step<1||step>n||abs(step-x)>17)&&env!=3)step=x+direction*(1+rnd(4));
                        if(step>=1&&step<=n)carrier=cur.a[step];
                        else life=0;
                        rejects=0;
                    }
                }
                if(!depth)continue;''')
    s=replace(s,'        slice::join(anchor,cur);',r'''        slice::join(anchor,cur);
        forcePerStep=0.;
        if(bestValue>entry+1.e-10){
            ++awards;int count=0;
            for(int x=0;x<=n;++x)count+=old[best.a[x]]!=best.a[x+1];
            large+=count>=10;
        }''')
    return s
def make():
    s=lift(prefix('v17'))
    d=driver()
    extra=d[d.index('int main(int,char**argv)'):]
    extra=replace(extra,'loopsF=acquired=recordF=farF=treesF=changedField=0;spentF=0.;',
                  'activeTrees=crossed=defect::distance=against=passed=awards=large=loops=0;')
    extra=replace(extra,'loopsF<<" "<<treesF<<" "<<acquired<<" "<<recordF<<" "<<farF<<" "<<changedField<<" "<<spentF',
                  'loops<<" "<<activeTrees<<" "<<crossed<<" "<<defect::distance<<" "<<against<<" "<<passed<<" "<<awards<<" "<<large')
    return s+'\n'+extra
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
