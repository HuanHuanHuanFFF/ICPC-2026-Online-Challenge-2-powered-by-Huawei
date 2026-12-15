from assemble import replace,raw,auto,header
import sys

def build():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V13.cpp').read_text(encoding='utf8')
    s=replace(s,'constexpr int maxNodes=36;',header('core13/coarse.hpp')+'\nconstexpr int maxNodes=36;')
    s=replace(s,'        if(style==1){','''        if(coarseMode&&markAt[cur.a[node.h]]==markTime){
            sparseCuts(node.h,extent,take);
        }else if(style==1){''')
    s=s[:s.index('void optimizeRoute() {')]
    return s+r'''
void climb(double until,int m){
    using namespace defect;
    cur=best;refresh(1,n);priceEdges(best.quality);
    tree[0].edit={};pos[0]=0;
    while(elapsed()<until){
        cur=best;refresh(1,n);
        coarseMode=m;
        coarsen();
        int limit=clamp(5*pooled,90,600);
        for(int t=0;t<limit;t+=8){
            if(elapsed()>=until)return;
            double u=t/double(limit);
            double heat=.33*exp(-2.7*u);
            if(m>=8&&u>.6)coarseMode=0;
            for(int k=0;k<8;++k){
                ++totalC;
                int h=coarseRoot(),p=rnd(10);
                int r=p<3?-1-rnd(3):p==9?35:p<7?11:22;
                descend(h,int(6+13*u),r,.74+.03*rnd(9),.04+.14*heat,heat,0);
            }
        }
        coarseMode=0;
    }
}
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<11;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xf72d79baf9823163ULL;
        coarseMode=0;stepsC=activeC=totalC=0;
        if(m)climb(elapsed()+dur,m);
        else surge(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||best.cost>budget||q.quality!=best.quality||q.cost!=best.cost||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<stepsC<<" "<<activeC<<" "<<totalC<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(build())
