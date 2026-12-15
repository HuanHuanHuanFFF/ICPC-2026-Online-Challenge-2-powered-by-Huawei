"""Change exploration law but keep the core move engine. Per-root meter."""
from pathprobe import test,prefix,add_meter
from assemble import replace,raw
import sys

def inject(s):
    s=replace(s,'namespace defect {','''namespace defect {
struct Reservoir {
    double trail[256];
    double excess,fixed;
    int index,capacity;
    void begin(double start,int size){
        fill(trail,trail+size,start);
        index=0;capacity=size;fixed=start;excess=0;
    }
    double next(double start,double target,double temp,int mode){
        // Scores are divided by edgeScale, so a temperature of ~0.3
        // pays for a fraction of one ordinary seam.
        double was=trail[index];
        trail[index++]=start;
        if(index==capacity)index=0;
        if(mode<=3){
            double bath=mode==1?4.:mode==2?11.:(.055*n);
            double delta=bath*temp;
            return min(0.,(target-start)/edgeScale-delta);
        }
        if(mode<=6){
            double threshold=(target-start)/edgeScale;
            double scale=mode==4?1.9:mode==5?5.:12.;
            return -temp*exp(-threshold/scale)*noise[rnd(16384)];
        }
        if(mode<=9){
            double wait=clamp((was-start)/edgeScale,-4.,0.);
            return mode==9?min(wait,-temp*noise[rnd(16384)]):wait;
        }
        if(mode==10)return -temp;
        if(mode==11)return -1.6*temp;
        if(mode==12)return -temp*noise[rnd(16384)]*1.45;
        if(mode==13)return -temp*noise[rnd(16384)]*.66;
        if(mode==14)return -temp*noise[rnd(16384)]*(temp<.12?1.85:.75);
        if(mode==15)return -temp*noise[rnd(16384)]*(temp<.16?.52:1.42);
        return -temp*noise[rnd(16384)];
    }
} reservoir;''')
    s=replace(s,'    double initial=cur.value(),cutoff=-temp*noise[rnd(16384)];',
              '''    double initial=cur.value(),cutoff=reservoir.next(initial,bestValue,temp,profile);''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    s=replace(s,'        profile=m;meter={};','''        profile=m;meter={};
        reservoir.begin(bestValue,m==7?18:m==8?128:48);''')
    s=replace(s,'        if(w||broad)campaign(end,w);','        if(w||broad)campaign(end,w);')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
