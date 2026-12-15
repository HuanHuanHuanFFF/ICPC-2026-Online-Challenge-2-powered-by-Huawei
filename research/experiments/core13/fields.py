"""Generate variants that steer an excursion by a coherent objective change.
The altered price, gain and risk derivatives are held across many trees,
then completely removed. All terminal scoring uses the true integer data.
"""
from pathprobe import prefix
from assemble import replace,raw
import sys

def make():
    s=prefix('v14')
    s=replace(s,'void orbit(double until,int width) {',r'''
int field;
long long excursions,big,hitsF,overlap,costSum;
double gross;
void orbit(double until,int width) {''')
    s=replace(s,'    Arc backup[N];\n    while(elapsed()<until){',r'''
    Arc backup[N];
    double refCost=1./(budget*edgeScale);
    double weight[N];
    int stuck[N]{};
    while(elapsed()<until){''')
    s=replace(s,'        int target=36;',r'''        int target=36;
        ++excursions;
        double start=bestValue;
        double direction=rnd(2)?1:-1;
        double shift=field==1?.40:field==2?.78:field==3?1.35:field==4?.64:field==5?.76:
                     field==6?.65:field==7?.52:field==8?.58:0.;
        if(field==4)direction=1;
        if(field==5)direction=-1;
        double tiltCost=direction*shift;
        if(field==8||field==7||field==6){
            double slope=.001*cur.quality*edgeScale;
            double ratio=exp(direction*shift);
            double risk=2.e-6/edgeScale*ratio;
            double gain=1./(cur.quality*edgeScale);
            if(field==6)tiltCost=0.;
            if(field==7)tiltCost=1.45*shift*(rnd(2)?1:-1);
            if(field==8)tiltCost=-.55*tiltCost;
            for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)if(tab[x][y].credit<1.e6){
                double v=gain*edge[x][y].gain-risk*edge[x][y].risk;
                double delta=v-tab[x][y].value;
                tab[x][y]={float(v),max(0.f,float(tab[x][y].credit-delta))};
            }
        }''')
    s=replace(s,'            backup[x]=tab[x][old[x]];',r'''            backup[x]=tab[x][old[x]];
            double c=backup[x].credit;
            if(field==9)weight[x]=.2+.20*rnd(9);
            else if(field==10)weight[x]=clamp(.30+2*c,.3,2.);
            else if(field==11)weight[x]=clamp(2.0-2*c,.18,1.7);
            else if(field==12)weight[x]=clamp(.5+.15*stuck[x],.5,2.3);
            else if(field==13)weight[x]=rnd(4)?0:3.4;
            else weight[x]=1.;''')
    s=replace(s,'        double integral=.05;',r'''        double integral=.05;
        bool altered=field>=6&&field<=8;
        int widest=0;''')
    s=replace(s,'            double error=(target-num)/double(target);',r'''
            if(altered&&t>=zone){
                priceEdges(best.quality);
                for(int x=0;x<=n;++x)backup[x]=tab[x][old[x]];
                altered=false;
            }
            unitCost=refCost*(t<zone?exp(tiltCost*min(1.,(.59-t)*5)):1.);
            double error=(target-num)/double(target);''')
    s=replace(s,'float(backup[x].value-force),max(0.f,float(backup[x].credit+force))',
            'float(backup[x].value-force*weight[x]),max(0.f,float(backup[x].credit+force*weight[x]))')
    s=replace(s,'            if(!num&&t>zone)break;',r'''            widest=max(widest,num);
            if(!num&&t>zone)break;''')
    s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];',r'''
        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        int total=0;
        for(int i=0;i<=n;++i){
            int x=best.a[i];
            if(old[x]!=best.a[i+1])++total,stuck[x]=0;
            else if(bestValue>start+1.e-12)++stuck[x];
        }
        overlap+=widest;costSum+=total;
        if(bestValue>start+1.e-12)++hitsF,big+=total>=10,gross+=(bestValue-start)/edgeScale;
        unitCost=refCost;''')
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
    for(field=0;field<14;++field)if(mask>>field&1){
        cur=best=start;bestValue=start.value();seed=0x17f754e629ec0571ULL;
        excursions=big=hitsF=overlap=costSum=0;gross=0;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<field<<" "<<excursions<<" "<<overlap<<" "<<costSum<<" "<<hitsF<<" "<<big<<" "<<gross<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
