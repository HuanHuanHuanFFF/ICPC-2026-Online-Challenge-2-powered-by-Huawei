"""Save the live record by scanning a reduced adjacent-transposition route
to the current search position. Optionally return along that contour."""
from assemble import raw,replace,header
from pathprobe import prefix
import sys

def build():
    s=prefix('v14')
    s=replace(s,'namespace defect {',header('core13/surface.hpp')+r'''
namespace shield {
int profile, since;
double spent;
void sweep(double t){
    if(!profile)return;
    int period=profile==1?12:profile==2?36:profile==3?120:profile==4?240:54;
    if((since+=6)<period)return;
    since=0;
    if(cur.a==best.a)return;
    double began=elapsed();
    if(profile==5||profile==7||profile==9){
        surface::init(cur);surface::reduce(best,1);
    }else{
        surface::init(best);surface::reduce(cur,profile==6?3:1);
    }
    surface::harvest();
    if(profile==8||(profile==9&&t>.7)){cur=best;refresh(1,n);}
    spent+=elapsed()-began;
}
}
namespace defect {''')
    s=replace(s,'            if(!num&&t>zone)break;',r'''
            shield::sweep(t);
            if(shield::profile>=8){
                num=0;
                for(int q=0;q<=n;++q)if(old[cur.a[q]]!=cur.a[q+1])changed[num++]=q;
            }
            if(!num&&t>zone)break;''')
    s=replace(s,'descend<true>(h,int(5+15*t),radius,discount,.55*jitter,temp,width);\n            }',
              'descend<true>(h,int(5+15*t),radius,discount,.55*jitter,temp,width);\n            }\n            shield::sweep(t);')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<20;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x0db3e6d543447f03ULL;
        shield::profile=m%10;shield::spent=0;shield::since=0;surface::ctr={};
        if(m<10)orbit(elapsed()+dur,width);
        else tide(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        auto &x=surface::ctr;
        cerr<<m<<" "<<x.passes<<" "<<x.events<<" "<<x.cells<<" "<<x.links<<" "<<x.mixed<<" "
            <<x.wins<<" "<<x.large<<" "<<x.dropped<<" "<<shield::spent<<" "<<x.gain<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(build())
