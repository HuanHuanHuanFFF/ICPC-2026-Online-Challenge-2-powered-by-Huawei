from assemble import raw,auto,header,replace
from radialbuild import build
import sys

def mix():
    s=build(False,True)
    v=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V11.cpp').read_text(encoding='utf8')
    ports=v[v.index('template<bool rev>\ninline int selectPorts'):v.index('bool reachPorts;')]
    s=replace(s,'constexpr int maxNodes=36;',ports+header('core13/spare.hpp')+'constexpr int maxNodes=36;')
    s=replace(s,'if(style==1&&rnd(6)==0)style=0,radius=11;','''if(style==1&&dispatch<=1&&rnd(6)==0)style=0,radius=11;''')
    s=replace(s,'        if(style==1)lens::radial(node.h,take);','''        if(style==1){
            if(dispatch==1)lens::radial(node.h,take);
            else{
                int policy=dispatch;
                if(policy==9)policy=at==0?2:6;
                if(policy==8)policy=at==0?4:6;
                if(policy==2){
                    if(extent<0)extent=7;
                    neighbors(node.h,extent,take);
                    spokes<false>(node.h,3,extent,take);
                    spokes<true>(node.h,3,extent,take);
                }else{
                    int bound=policy==3?n:policy==4?16:policy==5?8:policy==6?9:5;
                    int quota=policy<=4?0:policy==5?5:policy==6?10:7;
                    int degree=policy==3?3:policy==7?3:5;
                    int reach=extent<0?6:min(12,extent);
                    neighbors(node.h,reach,take);
                    fillPorts(node.h,take,degree,bound,quota);
                }
            }
        }''')
    return s

def driver():
    s=mix()
    s=replace(s,'int dispatch;','int dispatch;\nlong long probes;')
    s=replace(s,'int style=lens::style;','int style=lens::style;\n    ++probes;')
    return s[:s.index('void optimizeRoute() {')]+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        defect::lens::style=m!=0;defect::dispatch=m;
        defect::probes=0;
        defect::campaign(elapsed()+dur,0);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.quality!=best.quality||q.cost!=best.cost||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<defect::probes<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(driver())
