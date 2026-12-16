namespace Opportunity {
using namespace rotation_frontier;
int mode,mark[8],use[8];
double value[8],when[8],cost[8],last,record,enter;
Table table;
Wide edgeValue(const Plan& q){
    return Wide(B)*(500000LL*(q.g-best.g)-1LL*best.g*(q.e-best.e))-Wide(500000)*best.g*(q.c-best.c);
}
bool once(int code,double now,bool arm){
    if(mark[code]||!feasible||best.g<=0)return false;
    mark[code]=1;when[code]=now;
    auto begin=chrono::steady_clock::now();
    int o[N]={},p[N]={};
    for(int j=1;j<=n;j++){
        int x=best.a[j];o[j]=o[j-1]+V[x].o;p[j]=p[j-1]+V[x].p;
    }
    table.build(n,best.a,V);
    auto edge=[](int i,int j){
        auto h=E[best.a[i]][best.a[j]];
        return Wide(B)*(500000LL*h.g-1LL*best.g*h.e);
    };
    auto z=tile(n,table,o,p,500000LL*best.g,edge);
    Plan q=best;
    for(int j=1;j<=n;j++)q.a[j]=best.a[z.ranks[j]];
    q.assess();
    if(z.value!=edgeValue(q))abort();
    bool valid=q.c<=B&&q.value()>bestVal+1e-14;
    if(valid){
        double normal=100./(Q+100000.*(n-1));
        value[code]=(exp(q.value())-exp(bestVal))*normal;
        if(arm){best=q;bestVal=q.value();cur=best;reset();use[code]=1;}
    }
    cost[code]=chrono::duration<double>(chrono::steady_clock::now()-begin).count();
    return arm&&valid;
}
void hot(double start,double stop,double f){
    if((mode==3||mode==99)&&!mark[0]&&f>=.26)once(0,start+(stop-start)*f,mode==3);
}
void front(double t){
    enter=last=t;
    if(mode==1||mode==4||mode==5||mode==99)once(1,t,mode==1||mode==4);
    record=bestVal;
}
bool gap(double progress,double t){
    if((mode!=2&&mode!=4&&mode!=99)||mark[2]||mark[3])return false;
    if(record!=bestVal){last=t;record=bestVal;}
    if(t-last>=.06)return once(2,t,mode!=99);
    if(progress>=.42)return once(3,t,mode!=99);
    return false;
}
void output(){
    for(int i=0;i<4;i++)fprintf(stderr,"%d %d %.8f %.9f %.9f ",mark[i],use[i],when[i],value[i],cost[i]);
    fprintf(stderr,"\n");
}
}
