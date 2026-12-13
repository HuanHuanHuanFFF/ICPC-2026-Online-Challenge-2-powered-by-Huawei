// Early annealing on the residual graph. Normalize heat by the replacement
// costs seen at the current solution. Total movement feedback includes how
// far successful closes actually travelled in the ejection chain.
namespace defect {
void warm(double until,int mode){
    cur=best;refresh(1,n);
    tree[0].edit={};
    priceEdges(cur.quality);
    double begin=elapsed(),correction=0.;
    int moved=0,steps=0,done=0;
    while(elapsed()<until){
        Route parent=cur;
        if(abs(cur.quality-best.quality)>.008*cur.quality || !rnd(8))priceEdges(cur.quality);
        for(int i=0;i<768;i+=8){
            double t=(elapsed()-begin)/(until-begin);
            if(t>=1)break;
            if(done>=256){
                double goal=(.58-.13*t)*exp(-2.75*t*t);
                double observed=(moved+.1)/done;
                if(mode%10>=3)observed=(steps+.3)/(3*done);
                correction=clamp(.95*correction+clamp(log(goal/observed)*.28,-.22,.22),-.8,1.2);
                done=steps=moved=0;
            }
            double temperature=.36*exp(-1.93*t+correction);
            rayMode=mode%2==0?53:0;
            for(int j=0;j<8;++j){
                int h=choose(0,n);
                int r=descend(h,5+int(14*t),0,.70+.03*rnd(11),
                        .035+.16*temperature,temperature,0);
                moved+=r>0;
                steps+=r;
                ++done;
            }
        }
        slice::join(parent,cur);
    }
}
}
