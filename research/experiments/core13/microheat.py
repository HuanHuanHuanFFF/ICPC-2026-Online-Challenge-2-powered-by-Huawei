"""Do accepted changes see much less contrast than the full matrix?
Compare a robust scale for priced ejections to the matrix-wide scale.
"""
from pathprobe import prefix
from assemble import replace,raw
import sys

measure=r'''
double medianCredit[6],quant[4];
double fineScale(){
    priceEdges(best.quality);
    vector<float> values[6];
    auto median=[](vector<float> &v){
        if(v.empty())return 0.f;
        sort(v.begin(),v.end());
        return v[v.size()/2];
    };
    for(int i=1;i<=n;++i){
        int x=best.a[i],y=best.a[i+1];
        if(y)values[0].push_back(tab[x][y].credit);
        if(y)values[1].push_back(globalSearch::loss[x][y]/edgeScale);
        auto &ports=goodNext[x];
        if(ports.size()>12){
            float h[16];
            for(int k=0;k<12;++k)h[k]=tab[x][ports[k]].credit;
            sort(h,h+12);
            values[2].push_back(h[5]-h[0]);
            values[3].push_back(h[10]-h[1]);
        }
        if(i+10<n&&i>10){
            float gap[22];int b=0;
            for(int p=i-10;p<=i+10;++p)if(p!=i&&tab[x][best.a[p]].credit<100)
                gap[b++]=tab[x][best.a[p]].credit;
            if(b>=6){
                sort(gap,gap+b);
                values[4].push_back(gap[4]-gap[0]);
                values[5].push_back(gap[1]);
            }
        }
    }
    for(int k=0;k<6;++k)medianCredit[k]=median(values[k]);
    for(int k=0;k<4;++k)quant[k]=values[0][int(values[0].size()*(.2+.2*k))];
    return max(.05,medianCredit[0]);
}
'''

def make():
    s=prefix('v14')
    s=replace(s,'void orbit(double until,int width) {',measure+'\nvoid orbit(double until,int width) {')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    double coarse=edgeScale,med=fineScale();
    double ratio=clamp(med/.34,.08,1.6);
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x17f754e629ec0571ULL;
        double s=m==1?.2:m==2?.43:m==3?.70:m==4?1.4:m==5?ratio:
                 m==6?clamp(medianCredit[3]/.37,.1,1.3):m==7?clamp(quant[2]/.47,.08,1.3):
                 m==8?clamp(medianCredit[1]/.27,.1,1.5):m==9?sqrt(ratio):1.;
        edgeScale=coarse*s;
        if(dur>0)orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<s;
        for(auto x:medianCredit)cerr<<" "<<x;
        for(double x:quant)cerr<<" "<<x;
        cerr<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
