from assemble import replace,header,auto,raw
import sys

def make():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V14.cpp').read_text(encoding='utf8')
    s=replace(s,'constexpr int maxNodes=36;',header('core13/rays.hpp')+'\nconstexpr int maxNodes=36;')
    s=replace(s,'        if(style==1){','''        ++raySeen;
        if(ray&&((style==1&&ray!=7)||extent<0||ray==8||ray==9)){
            ++rayUsed;
            int r=ray==3?4:ray==4?10:ray==9?3:7;
            neighbors(node.h,r,take);
            int w=ray==3||ray==5?3:ray==4?10:ray==9?2:6;
            int d=ray==3?5:ray==4?10:ray==5?12:ray==9?4:7;
            shine(node.h,take,d,w,ray==9?6:10,ray==1?0:ray==6?1.33f:.55f,ray==2||ray==5);
        }else if(style==1){''')
    s=replace(s,'            return tree[tail].depth+1;','''            ++rayHit;rayDepth+=tree[tail].depth+1;
            return tree[tail].depth+1;''')
    s=s[:s.index('void optimizeRoute() {')]
    return s+r'''
int main(int,char **argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(ray=0;ray<10;++ray)if(mask>>ray&1){
        cur=best=start;bestValue=start.value();seed=0x7844f67a2fbb8ee1ULL;
        rayUsed=raySeen=rayDepth=rayHit=0;
        orbit(elapsed()+dur,width);
        Route s=best;s.measure();
        if(!rescue13::valid(best)||best.cost>budget||s.cost!=best.cost||s.quality!=best.quality||s.risk!=best.risk)return 3;
        cerr<<ray<<" "<<rayUsed<<" "<<raySeen<<" "<<rayDepth<<" "<<rayHit<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
