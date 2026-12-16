namespace UseStrip{
int mode,mark[4],used[4];
double progress[4],gain[4],spent[4],last,record,called;
bool improve(int slot,double t,int width,bool apply,bool live){
    auto t0=chrono::steady_clock::now();
    mark[slot]++;progress[slot]=t;
    Plan q=live?cur:best;
    double b=q.value();
    bool ok=q.g&&Strip::apply(q,width)&&q.value()>b+1.e-14;
    if(ok){
        gain[slot]+=100.*(exp(q.value())-exp(b))/(Q+100000.*(n-1));
        if(apply){
            used[slot]++;cur=q;
            if(live){mark[3]++;if(q.value()>bestVal)used[3]++;}
            retain();reset();
        }
    }
    spent[slot]+=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    return ok&&apply;
}
void hot(double f){
    if((mode==2||mode==3)&&mark[0]<2&&f>=(mark[0]? .62:.26))improve(0,f,24,true,false);
}
void front(double t){
    if(mode==2||mode==3)improve(1,t,24,true,false);
    record=bestVal;last=called=t;
}
bool stall(double f,double t){
    if(mode<4||f>.78)return false;
    if(bestVal!=record){record=bestVal;last=t;}
    if((t-max(called,last))<LIMIT*(mode==5?.035:.013))return false;
    called=t;
    return improve(2,t,mode==5?32:16,mode!=6,true);
}
void output(){
    for(int j=0;j<4;j++)fprintf(stderr,"%d %d %.8f %.9f %.9f ",mark[j],used[j],progress[j],gain[j],spent[j]);
    fprintf(stderr,"\n");
}
}
