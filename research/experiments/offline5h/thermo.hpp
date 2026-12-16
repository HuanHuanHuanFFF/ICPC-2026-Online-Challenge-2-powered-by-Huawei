namespace Thermo {
int mode;
double Wt,acc,sl,gap;
double enter(double orig,double after,int turn,double T){
    if(!mode||mode==9)return after;
    double u=T/price;
    if(mode==6&&turn&&after<orig)after-=.4*max(0.,bestVal-after-7.*u);
    double y=turn?(after-orig)/u:-100.;
    double q=!turn||y==0?0.:y>0?1.:y< -17?0.:ceil(exp(y)*65536.-.5)*(1./65536);
    double w=mode==4?sqrt(double(max(1,turn))):mode==5?double(turn&&y<0):1.;
    Wt+=w;acc+=q*w;sl+=-min(0.,y)*q;gap+=min(40.,max(0.,(bestVal-orig)/u));
    return after;
}
double logstep(double f,double t,int accepted,int attempts){
    double r=(mode==0||mode==9||Wt<1.e-7)?double(accepted)/attempts:acc/Wt;
    if(mode==2||mode==9)t=goal*(1.-f)*(1.-f)+targetEnd;
    if(mode==3)t=goal*sqrt(1.-f)+targetEnd;
    if(mode==5)t=t/(2.-t);
    if(mode==7)t=clamp(t-.012*(gap/attempts-7),.6*t,1.18*t);
    double k=mode==8?clamp(.12/(.01+sl/attempts),.45,1.95):mode==5?1.16:speed;
    Wt=acc=sl=gap=0;
    return k*(t-r);
}
}
