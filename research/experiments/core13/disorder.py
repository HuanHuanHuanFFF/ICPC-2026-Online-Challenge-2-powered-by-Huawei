"""Quenched edge field. Hold *arc* incentives across whole groups of moves.
Draw only at the start of an excursion, remove before the unbiased quench.
"""
from assemble import replace,raw
from pathprobe import prefix
import sys

def make():
    s=prefix('v16')
    s=replace(s,'void orbit(double until,int width) {',r'''
int env;
struct Binding{Arc *ref;Arc prior;float pay;};
static Binding pushed[N*N];
long long changedField,acquired,recordF,farF,loopsF,treesF;
double spentF;
void orbit(double until,int width) {''')
    s=replace(s,'        Route anchor=cur;\n        int target=36;',r'''        Route anchor=cur;
        double entry=bestValue;
        ++loopsF;
        int count=0,mode=env;
        double began=elapsed();
        if(mode){
            int w=mode==1?6:mode==2||mode==3?23:mode==4?1000:mode==9?9:mode==10?15:mode==11?20:35;
            float scale=mode==2?.065f:mode==5?.23f:mode==6?.37f:mode==7?.23f:mode==8?.29f:
                        mode==9?.32f:mode==10?.42f:mode==11?.31f:.13f;
            uint64_t z=seed;
            for(int x=1;x<=n;++x){
                int cnt=0;
                for(int y:goodNext[x]){
                    if(++cnt>w)break;
                    z^=z<<7;z^=z>>9;
                    if(mode>=9&&int(z>>61)<(mode==9?6:mode==10?7:5))continue;
                    Arc &e=tab[x][y];
                    bool seen=anchor.a[pos[x]+1]==y;
                    if((mode==7||mode>=9)&&seen)continue;
                    if(mode==8&&abs(pos[x]+1-pos[y])<14)continue;
                    double draw=mode>=9?1.:clamp(double(rolls[z&16383])-.57,-2.,2.5);
                    float v=scale*draw;
                    pushed[count++]={&e,e,v};
                    e={e.value+v,max(.0f,e.credit-v)};
                }
            }
            changedField+=count;
            spentF+=elapsed()-began;
        }
        int target=36;''')
    s=replace(s,'        double integral=.05;',r'''        auto reset=[&](){
            if(!count)return;
            double start=elapsed();
            while(count>0){
                auto &p=pushed[--count];*p.ref=p.prior;
            }
            spentF+=elapsed()-start;
        };
        double integral=.05;''')
    s=replace(s,'            double error=(target-num)/double(target);',r'''
            if(count&&t>=zone){
                for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
                reset();
                for(int x=0;x<=n;++x)backup[x]=tab[x][old[x]];
            }
            double error=(target-num)/double(target);''')
    s=replace(s,'                int h=findRoot(t);','                ++treesF;\n                int h=findRoot(t);')
    s=replace(s,'                num=0;\n                for(int q=0;q<=n;++q)','                ++acquired;\n                num=0;\n                for(int q=0;q<=n;++q)')
    s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];\n    }\n}',
             '''        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        reset();
        if(bestValue>entry+1.e-10){
            ++recordF;int delta=0;
            for(int x=0;x<=n;++x)delta+=old[best.a[x]]!=best.a[x+1];
            farF+=delta>=10;
        }
    }
}''')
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
    for(env=0;env<12;++env)if(mask>>env&1){
        cur=best=start;bestValue=start.value();seed=0x42d3941b23a5be43ULL;
        loopsF=acquired=recordF=farF=treesF=changedField=0;spentF=0.;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<env<<" "<<loopsF<<" "<<treesF<<" "<<acquired<<" "<<recordF<<" "<<farF<<" "<<changedField<<" "<<spentF<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
