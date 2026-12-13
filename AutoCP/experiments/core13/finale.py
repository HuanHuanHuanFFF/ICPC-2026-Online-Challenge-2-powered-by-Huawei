from portalbuild import layer
from assemble import replace,raw
from pathprobe import prefix
import sys

def make():
    s=prefix('v17')
    return s+'\n'+layer()+r'''
int main(int,char **argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    int width=defect::schedule().bridgeWidth;
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    Route out[3];double times[3];
    for(int j=0;j<3;++j){
        int i=(j+start.a[1])%3;
        if(!(mask>>i&1))continue;
        cur=best=cheapest=start;bestValue=start.value();seed=0x7b5aad291cd0ea81ULL;
        refresh(1,n);
        double begin=elapsed();
        if(!i)slot13::tail(begin+dur);
        if(i==1)blankf13::retry(begin+dur);
        if(i==2)defect::orbit(begin+dur,width);
        times[i]=elapsed()-begin;
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        out[i]=best;
    }
    for(int i=0;i<3;++i)if(mask>>i&1){
        int where[N]{},changed=0;
        for(int j=0;j<=n;++j)where[start.a[j]]=start.a[j+1];
        for(int j=0;j<=n;++j)changed+=where[out[i].a[j]]!=out[i].a[j+1];
        cerr<<i<<" "<<times[i]<<" "<<changed<<"\n";
        for(int j=1;j<=n;++j)cout<<out[i].a[j]<<(j==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
