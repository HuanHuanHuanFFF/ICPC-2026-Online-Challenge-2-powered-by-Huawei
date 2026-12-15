"""Direct comparison from an identical post-construction order.
All forks get the same total warmup, campaign and surge time, including repricing.
"""
from hotmix import inject
from pathprobe import prefix
from assemble import replace,raw
import sys

def build():
    s=inject(prefix())
    s=replace(s,'void campaign(double until,int width) {','double heatScale;\nvoid campaign(double until,int width) {')
    s=replace(s,'double temp=.43*exp(log(.052/.43)*progress);',
             'double temp=.43*heatScale*exp(log(.052/(.43*heatScale))*progress);')
    s=replace(s,'double temp=.45*exp(log(.042/.45)*t);',
             'double temp=.45*heatScale*exp(log(.042/(.45*heatScale))*t);')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=false;chainPath::cover();
    double freedom=double(globalSearch::numArcs)/n/(n-1);
    double open=clamp((freedom-.40)/.54,0.,1.);
    bool broad=open>.85&&chainPath::chains.size()>.55*n;
    auto settings=defect::schedule();
    int width=settings.bridgeWidth;
    defect::lens::style=broad&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    using namespace twin;
    uint64_t root=0xb96ec894dc581eedULL;
    for(int i=1;i<=n;++i)root^=(uint64_t(start.a[i])*(i+1)*0x6c4d534fd3cfe093ULL);
    vector<int> ids;
    for(int m=0;m<24;++m)if(mask>>m&1)ids.push_back(m);
    int size=int(ids.size());
    Route sols[24];string metrics[24];
    for(int j=0;j<size;++j){
        int m=ids[(j+root%size)%size];
        best=cur=start;bestValue=best.value();seed=root;
        double first=.81-open*.07;
        double warm=first*settings.pivotShare;
        strategy=m?5:0;
        if(m==1)warm=0;
        if(m==2)warm=.40;
        if(m==3)warm=first;
        if(m==4||m==8||m==11)strategy=9;
        if(m==6)strategy=4;
        if(m==7)strategy=10;
        if(m==8||m==9)warm=first=.93;
        if(m==11)warm=.60;
        if(m==13)warm=.22;
        if(m==14)warm=.58;
        if(m==15)warm=.31;
        if(m==16)warm=.46;
        if(m==17)warm=.12;
        if(m==18)strategy=0;
        if(m==19)warm=.26,strategy=0;
        defect::heatScale=m==10||m==11||m>=14?.49:m==12?.24:1.;
        pivotAt=-1;attempts=active=changes=0;
        double begin=elapsed();
        auto clock=[&](double frac){return begin+dur*frac/.948;};
        if(warm)run(clock(warm));
        double hot=bestValue;
        if(width||broad)defect::campaign(clock(first),width);
        else defect::tide(clock(first),width);
        double mid=bestValue;
        defect::surge(clock(.948),width);
        Route check=best;check.measure();
        if(!rescue13::valid(best)||check.cost!=best.cost||
           check.quality!=best.quality||check.risk!=best.risk||best.cost>budget)return 4;
        sols[m]=best;
        metrics[m]=to_string(attempts)+" "+to_string(active)+" "+to_string(changes)
                  +" "+to_string(hot-start.value())+" "+to_string(mid-start.value());
    }
    for(int m:ids){
        cerr<<m<<" "<<metrics[m]<<"\n";
        for(int i=1;i<=n;++i)cout<<sols[m].a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(build())
