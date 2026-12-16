"""T06. A paid first run and a restart with a coarse directional hint."""
from bench10 import *
import motion
def source():
    s=motion.add_motion(al(),r'''
namespace Motion{
int mode,guide[N],pref[N];
double scale,split,prior,hold;
bool first;
inline double tilt(int a,int b,int c,int d){
    if(!scale)return 0.;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(scale*t,-.95*edgeScale,.95*edgeScale);
}
inline void tick(double f){
    if(first||!mode||mode==4)return;
    double end=mode==8?.32:.78;
    scale=.0006*edgeScale*clamp((end-f)*4.,0.,1.);
}
}
''')
    s=one(s,'void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();',
        'void chained(double end){if(cpu()>=end)return;if(!Motion::mode||Motion::first)cur=best;reset();initW();Learn::init();')
    s=one(s,'Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){',
        'if(!Motion::first)Flux::capture(progress);if(!Motion::first&&Flux::rounds&&progress>=Flux::late){')
    s=one(s,'double progress=(now-start)/(end-start);','double progress=(now-start)/(end-start);if(Motion::first)progress*=.96;')
    s=one(s,'initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);',r'''
    initSpan();double now=cpu();
    using namespace Motion;
    if(!mode||LIMIT-now<.40){mode=0;anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);}
    else{
        Plan cheap0=cur;
        first=true;split=mode==1?.17:mode==3?.59:.36;
        double at=now+(LIMIT-now)*split;
        anneal(now,now+(at-now)*fr,false);
        Plan warm=best;
        chained(at);first=false;
        prior=bestVal;
        for(int i=1;i<=n;++i)guide[best.a[i]]=mode==5?i:(i-1)/32*32+16;
        cur=mode==6?best:warm;
        if(mode==7){
            cur=cheap0;reset();Plan saved=best;double v=bestVal;best=cur;bestVal=cur.value();
            anneal(at,at+(LIMIT-at)*fr,false);cur=best;
            if(bestVal<v){best=saved;bestVal=v;}
        }
        hold=cur.value();
        if(mode==9){Flux::parent=warm;Flux::recorded=true;}
        chained(LIMIT);
    }''')
    return harness(s,'Motion',stats=r'''fprintf(stderr,"Pilot %.10f %.10f %.10f\n",Motion::prior,Motion::hold,bestVal);''')
def main():
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--label',default='t06')
    arg.add_argument('--dev',default='2');arg.add_argument('--variants',default='0,1,2,3,4,5,6,7,8')
    arg.add_argument('--seconds',type=float,default=4.52)
    opt=arg.parse_args()
    if opt.make:modes('T06',source(),range(10))
    if opt.run:
        group=dev(*map(int,opt.dev.split(',')))
        jobs=panel(['T06_'+v for v in opt.variants.split(',')],group,opt.seconds,[272384251,639299293])
        execute(opt.label,jobs,opt.slots)
        report(opt.label,'T06_0',True)
if __name__=='__main__':main()
