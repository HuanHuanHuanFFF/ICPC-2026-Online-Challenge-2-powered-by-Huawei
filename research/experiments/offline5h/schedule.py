"""Paid split cooling and warm-budget interventions."""
from trial import *
def body():
    t=al()
    t=one(t,'void chained(double end){',r'''
namespace Stage{
int mode;
double duration,second;
bool resetDone;
double warm(){return mode==1?0.:mode==2?.025:mode==3?.20:.09;}
void setup(){
    if(mode>=4){
        duration=mode==4||mode==7?.19:mode==6||mode==9?.60:.36;
        second=mode==10?0.:mode==11?.58:.32;
    }
}
double at(double t){
    if(duration<=0)return t;
    if(t<duration)return .82*t/duration;
    if(!resetDone){
        if(mode>=7&&mode<=9){
            cur=best;reset();
            for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
        }
        resetDone=true;
    }
    return clamp(second+(1.-second)*(t-duration)/(1.-duration),0.,1.);
}
}
void chained(double end){Stage::setup();''')
    t=one(t,'double fr=.09;','double fr=Stage::warm();')
    t=t.replace('progress=(now-start)/(end-start);','progress=Stage::at((now-start)/(end-start));')
    t=one(t,'Flux::capture(progress);','if(!Stage::duration||Stage::resetDone)Flux::capture(progress);')
    return add_mode(t,'Stage')
def register():aliases('R28',body(),[*range(12),'00'])
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=48);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.3);p.add_argument('--slots',type=int,default=2)
    p.add_argument('--label',default='r28');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9,10,11');p.add_argument('--indices',default='1,7')
    o=p.parse_args()
    if o.make:register()
    if o.run:
        jobs=design(['R28_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
